% [Alien pure view (erlang) | 217 fns, 0 structs | 22 effectful]
-module(alien_mod).
-export([xa_air_m4b_unpack_fused_loop/10, xa_air_m4b_select_rt_raw/6, xa_air_m4b_select_rt_raw_indexed/7, xa_air_m4b_select_rt_raw_prep/9, xa_air_m4b_select_rt_tmpl/6, xa_air_m4b_stage2_rt_from_refs/7, xa_air_m4b_stage2_rt_prep/8, xa_air_m4b_par_vhl_chunk/1, xa_air_m4b_stage1_user/5, xa_air_m4b_stage1_user_mt/6, xa_air_m4b_stage1_user_mt_opts/7, xa_air_m4b_stage1_user_mt_fpc/8, xa_air_m4b_verify_user/1, xa_air_m4b_require_verified/1, xa_air_m4b_stage2_rt_opts/5, xa_air_m4b_jit_note_p/2, xa_air_m4b_stage3_compile/6, xa_compile_air_m4b_elf_full_prof/8, xa_air_m4b_elf_from_prep/4, xa_air_m4b_verified_cmod_elf/2, xa_air_m4b_overlap_elf/4, xa_air_m4b_jit_bi_name_p/1, xa_air_m4b_sexp_has_jit_bi_p/1, xa_air_m4b_push_elems/2, xa_air_m4b_scan_let_bnds/2, xa_air_m4b_scan_match_arms/2, xa_air_m4b_push_cond_cls/2, xa_air_m4b_push_case_cls/2, xa_air_m4b_expr_jit_scan/2, xa_air_m4b_defuns_jit_call_p/2, xa_air_m4b_pre_jit_p/1, xa_air_m4b_ops_jit_p/1, xa_air_m4b_insts_jit_p/3, xa_air_m4b_blks_jit_p/3, xa_air_m4b_hfuncs_jit_p/1, xa_air_m4b_par_fused_hfunc_chunk/1, xa_comp_rt_par_full_worker/1, xa_air_m4b_unified_worker/1, xa_air_m4b_mk_def_tasks/10, xa_air_m4b_mk_hfn_tasks/11, xa_air_m4b_chk_wave_worker/1, xa_air_m4b_rt_prep/1, xa_air_m4b_rt_prep_index/2, xa_air_m4b_static_pal_labels/1, xa_air_vec_from_loop/4, xa_air_m4b_pmap_fused/4, xa_air_m4b_tag_tasks_loop/4, xa_air_m4b_finish_unified_jit/7, xa_air_m4b_finish_hmod_par/6, xa_air_m4b_o2_inline_single_pass/3, xa_air_m4b_o2_inline_pick/3, xa_compile_air_m4b_cmod_elf/2, xa_air_m4b_o1_opt_single_pass/3, xa_air_m4b_o1_opt_pick/3, xa_compile_air_m4b_cmod_elf_chk/3, xa_compile_air_m4b_cmod_elf_plan/3, xa_air_m4b_finish_hmod/6, xa_air_m4b_finish_hmod_ir/7, xa_compile_air_elf_verified/10, xa_compile_air_m4b_elf_full/5, xa_compile_air_m4b_elf_o0/1, xa_compile_air_m4b_elf_packed/1, xa_compile_air_m4b_elf_o2/1, xa_compile_air_m4b_elf_contracts/1, xa_compile_air_m4b_elf_contracts_o2/1, xa_compile_air_m4b_elf_eval/1, xa_compile_air_m4b_elf/1, xa_daemon_prefix/0, xa_daemon_compile/2, xa_dump_air_m4b_image_to/4, xa_air_opt_l_match_and_shl3/6, xa_air_opt_l_match_cmp_and_shl3/6, xa_air_opt_l_op_const_i64_x/4, xa_air_opt_l_sr_overflow/25, xa_air_opt_l_diff_blk_p/3, xa_air_opt_l_sar_sel_arm_p/4, xa_air_opt_l_fixword_tag0/3, xa_air_opt_l_range_singleton/1, xa_air_opt_l_hconst_fix/3, xa_air_opt_loop_b0_lp/5, xa_air_opt_loop_pre_b0_imm/3, xa_air_ptw_collect_leafs/2, xa_air_pwf_ptw_scan_cargs/3, xa_air_pwf_ptw_esc_data/2, xa_air_pwf_ptw_apply_cargs/5, xa_air_pwf_ptw_par_prep/4, xa_air_opt_loop_fold_cks_sar/6, xa_air_opt_l_idx_safe_track/5, xa_air_opt_l_idx_sar3_entry/3, xa_air_opt_l_idx_fold_sar3/7, xa_air_opt_l_sink_cmp_sel/5, xa_air_opt_l_idx_sar3_probe/1, xa_air_pwf_ptw_esc_data_probe/2, xa_air_m4b_kd_scan_only/2]).

%% Convert total static quote image cell count `qs-cells` into exact `xa_qs_*` prefault helper roots.
% local
xa_air_m4b_qs_roots(QsCells) ->
    case (QsCells =< 0) of
        true -> nil;
        false -> case (QsCells >= 65536) of
            true -> ["rt_w2s_qs_prefault", "rt_w2s_qs_pf_kick"];
            false -> ["rt_w2s_qs_pf_kick"]
        end
    end.

%% Unpack parallel fused M4b worker results into chunks while merging JIT flags, static quote cell totals, and
%% deduplicated runtime refs (including exact bigint/quote initializer roots discovered per chunk).
xa_air_m4b_unpack_fused_loop(RawVec, Idx, N, ChunksRev, JitP, Bseen, Bacc, Rseen, Racc, QsCells) ->
    case (Idx >= N) of
        true -> [xa_air_list_to_vec(lists:reverse(ChunksRev)), JitP, lists:reverse(Bacc), Racc, QsCells];
        false ->
            It = al_at(RawVec, Idx),
            Pch = al_nth(0, It),
            Cjit = al_nth(1, It),
            Cbclos = al_nth(2, It),
            Crefs = al_nth(3, It),
            Njit = case JitP of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Cjit end,
            Cquos = al_nth(9, Pch),
            Nqs = case al_truthy(Njit) of
                true -> QsCells;
                false -> xa_air_m4b_qs_cells_sum(Cquos, QsCells)
            end,
            Qrefs0 = case (al_truthy(Njit) orelse al_null(al_nth(8, Pch))) of
                true -> nil;
                false -> ["rt_cstr_to_num"]
            end,
            Qrefs = case al_truthy(Njit) of
                true -> nil;
                false -> xa_air_rt_scan_quos_roots(Cquos, nil, Qrefs0)
            end,
            Crefs1 = case (Qrefs =:= nil orelse Qrefs =:= []) of
                true -> Crefs;
                false -> xa_rev_prepend(Qrefs, Crefs)
            end,
            Br = case al_truthy(Njit) of
                true -> al_cons(Bseen, Bacc);
                false -> xa_air_m4b_dedup_refs_loop(Cbclos, Bseen, Bacc)
            end,
            Rr = case al_truthy(Njit) of
                true -> al_cons(Rseen, Racc);
                false -> xa_air_m4b_dedup_refs_loop(Crefs1, Rseen, Racc)
            end,
            xa_air_m4b_unpack_fused_loop(
                RawVec,
                al_wrap((Idx + 1)),
                N,
                al_cons(Pch, ChunksRev),
                Njit,
                al_car(Br),
                al_cdr(Br),
                al_car(Rr),
                al_cdr(Rr),
                Nqs
            )
    end.

%% Select the raw (unlowered) portable runtime for an air-m4b x86-64 compile: (data rforms sigs lbl-map), the full
%% runtime when the program can JIT (using single-pass fast loading when templates exist), else shaken routines plus kept-name set.
xa_air_m4b_select_rt_raw(URefs, Cmod0b, UsesJitP, BcloRefs0, HasQuosP, BcloTbl) ->
    xa_air_m4b_select_rt_raw_indexed(URefs, Cmod0b, UsesJitP, BcloRefs0, HasQuosP, BcloTbl, nil).

%% Use dependency prefixes from the same index used by the linker, falling back to the raw graph for missing records.
%% With a complete index (every shard has its link line and every reached routine a record) a non-sandbox compile
%% selects, orders and filters the runtime from the tables alone (`xa-air-m4b-select-rt-tmpl`).
xa_air_m4b_select_rt_raw_indexed(URefs, Cmod0b, UsesJitP, BcloRefs0, HasQuosP, BcloTbl, Index) ->
    xa_air_m4b_select_rt_raw_prep(
        URefs,
        Cmod0b,
        UsesJitP,
        BcloRefs0,
        HasQuosP,
        BcloTbl,
        Index,
        nil,
        true
    ).

%% Select the runtime using the fused wave's preparation `prep` when available.
xa_air_m4b_select_rt_raw_prep(URefs, Cmod0b, UsesJitP, BcloRefs0, HasQuosP, BcloTbl, Index, Prep, CompactP) ->
    case al_truthy(UsesJitP) of
        true ->
            case al_truthy(xa_air_m4b_tmpl_have_p()) of
                true -> xa_comp_rt_full_fast();
                false -> xa_air_rt_full_raw_and_lbl_map()
            end;
        false ->
            CliMainP = xa_air_m4b_main_export_p(Cmod0b),
            DdP = case xa_air_rt_in_list_p("rt_b_cli_args", URefs) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_rt_in_list_p("rt_clo_cli_args", BcloRefs0)
            end,
            BcloFns = xa_air_m4b_bclo_target_fns(BcloRefs0, BcloTbl, nil),
            InitQ = xa_air_rt_scan_quos_roots(
                xa_cmod_xcmquos(Cmod0b),
                nil,
                case al_null(xa_cmod_xcmbigord(Cmod0b)) of
                    true -> nil;
                    false -> ["rt_cstr_to_num"]
                end
            ),
            QExtra = case (is_list(HasQuosP) andalso HasQuosP =/= []) of
                true -> HasQuosP;
                false -> case (HasQuosP =:= nil orelse HasQuosP =:= []) of
                    true -> nil;
                    false -> [
                        "rt_w2s_qs_prefault",
                        "rt_w2s_qs_pf_kick",
                        "rt_w2p_alloc_vec_nil",
                        "rt_b_cons",
                        "rt_b_map_from_pairs",
                        "rt_f64_box",
                        "rt_cstr_to_num"
                    ]
                end
            end,
            UAll = xa_append_fast(BcloFns, xa_append_fast(InitQ, QExtra)),
            Er0 = case al_truthy(CompactP) of
                true ->
                    Sb = xa_air_m4b_static_rt_roots_compact(DdP),
                    S1 = case al_truthy(CliMainP) of
                        true -> Sb;
                        false -> xa_rev_prepend(xa_air_m4b_generic_cli_roots(), Sb)
                    end,
                    xa_rev_prepend(UAll, S1);
                false ->
                    xa_rev_prepend(
                        QExtra,
                        ["rt_cstr_to_num" | ["rt_f64_box" | al_cons("rt_w2p_alloc_vec_nil", xa_air_m4b_extra_roots_opts(Cmod0b, BcloRefs0, BcloTbl, nil))]]
                    )
            end,
            Roots = case al_truthy(CliMainP) of
                true -> Er0;
                false -> xa_air_m4b_unbacked_jit_roots(URefs, BcloRefs0, Er0, CompactP)
            end,
            DaemonP = xa_air_m4b_daemon_export_p(Cmod0b),
            AllZeroP = case (not al_truthy(CliMainP)) of
                true ->
                    xa_air_m4b_exports_all_zero_p(Cmod0b);
                false -> nil
            end,
            HasReplP = case (not al_truthy(CliMainP)) of
                true ->
                    xa_air_m4b_exports_has_repl_step_p(Cmod0b);
                false -> nil
            end,
            Alts = case al_truthy(CompactP) of
                true -> xa_air_rt_compact_elf_alts_ext(URefs, UAll, Roots, DaemonP, Cmod0b, CliMainP, AllZeroP, HasReplP);
                false -> nil
            end,
            ParP = case xa_air_rt_refs_use_par_p(URefs) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_air_rt_refs_use_par_p(Roots)
            end,
            LinkMode = case al_truthy(CompactP) of
                true -> al_cons(compact, Alts);
                false -> true
            end,
            Fast = case ((Index =:= nil orelse Index =:= []) orelse al_truthy(xa_cmod_sandbox_p(Cmod0b))) of
                true -> nil;
                false -> xa_air_m4b_select_rt_tmpl_alts(Index, URefs, Roots, BcloTbl, Prep, CompactP, Alts, ParP)
            end,
            case (not (Fast =:= nil orelse Fast =:= [])) of
                true -> Fast;
                false ->
                    R1 = xa_air_rt_shaken_raw_from_refs_opts("x86-64", URefs, Roots, LinkMode, Index),
                    V1 = al_nth(4, R1),
                    case (al_truthy(xa_sb_has_p("rt_b_xa_jit_sandbox_isolated", V1)) andalso
                        (not al_truthy(xa_sb_has_p("rt_sandbox_worker_main", V1)))) of
                        true ->
                            xa_air_rt_shaken_raw_from_refs_opts(
                                "x86-64",
                                URefs,
                                al_cons("rt_sandbox_worker_main", Roots),
                                LinkMode,
                                Index
                            );
                        false -> R1
                    end
            end
    end.

%% Template-only runtime selection for a static x86-64 compile with explicit compact alias list `alts`.
% local
xa_air_m4b_select_rt_tmpl_alts(Index, URefs, Roots, BcloTbl, Prep, CompactP, Alts, ParP) ->
    Li = xa_air_m4b_tmpl_standalone_link_info_alts(Index, Alts),
    case (Li =:= nil orelse Li =:= []) of
        true -> nil;
        false ->
            Rnames = al_car(Li),
            Recs = al_nth(2, Li),
            Wl0 = case al_truthy(CompactP) of
                true -> xa_rev_prepend(xa_air_rt_compact_core_roots(), xa_rev_prepend(Roots, URefs));
                false ->
                    xa_air_m4b_tmpl_err_roots(
                        Rnames,
                        xa_rev_prepend(xa_air_rt_shake_core_roots(), xa_rev_prepend(Roots, URefs))
                    )
            end,
            Seed = case ((not al_truthy(CompactP)) andalso
                (not (Prep =:= nil orelse Prep =:= [])) andalso
                (not al_null(al_at(Prep, 4))) andalso
                (CompactP =:= al_at(Prep, 7)) andalso
                (not al_truthy(ParP))) of
                true -> al_at(Prep, 4);
                false -> #{}
            end,
            V0 = xa_air_m4b_tmpl_reach(Wl0, Seed, Recs, al_car(al_cdr(Li)), BcloTbl, Index),
            V1 = case ((not (V0 =:= nil orelse V0 =:= [])) andalso
                al_truthy(xa_sb_has_p("rt_b_xa_jit_sandbox_isolated", V0)) andalso
                (not al_truthy(xa_sb_has_p("rt_sandbox_worker_main", V0)))) of
                true -> xa_air_m4b_tmpl_reach(["rt_sandbox_worker_main"], V0, Recs, al_car(al_cdr(Li)), BcloTbl, Index);
                false -> V0
            end,
            Kept = case (V1 =:= nil orelse V1 =:= []) of
                true -> nil;
                false -> xa_air_m4b_tmpl_kept(Rnames, V1, Recs, nil)
            end,
            case (xa_list_len(Kept) < 2) of
                true -> nil;
                false -> case (Prep =:= nil orelse Prep =:= []) of
                    true -> [xa_comp_rt_live_data_select(V1), Kept, nil, nil, V1];
                    false -> Live = xa_air_rt_live_data_items(al_at(Prep, 1), V1, nil, nil),
                    [al_car(Live), Kept, nil, nil, V1, [al_cdr(Live)]]
                end
            end
    end.

%% Template-only runtime selection for a static x86-64 compile using the default standalone JIT alias set.
xa_air_m4b_select_rt_tmpl(Index, URefs, Roots, BcloTbl, Prep, CompactP) ->
    xa_air_m4b_select_rt_tmpl_alts(
        Index,
        URefs,
        Roots,
        BcloTbl,
        Prep,
        CompactP,
        case al_truthy(CompactP) of
            true -> xa_air_rt_standalone_jit_alts();
            false -> nil
        end,
        true
    ).

%% M4b Stage 2 from pre-scanned user runtime refs: shake (or keep whole for JIT hosts) and lower-compile the runtime,
%% stream trampolines + compat/stubs from offset 176 (or 272 when `jit-note-p` reserves the AIR JIT ELF note), and
%% collect `rt_jit_symtab` entries; returns (cmod sst bclo-refs jit-syms cli-main-p rt-kept).
xa_air_m4b_stage2_rt_from_refs(URefs, Cmod0b, UsesJitP, BcloRefs0, HasQuosP, JitNoteP, CompactP) ->
    xa_air_m4b_stage2_rt_prep_tbl(
        URefs,
        Cmod0b,
        UsesJitP,
        BcloRefs0,
        HasQuosP,
        JitNoteP,
        nil,
        CompactP,
        nil
    ).

%% Link the selected runtime, reusing the fused wave's prepared index, trampolines, roots and data when available.
%% A JIT ELF note moves the code offset, so its link must rebuild the trampoline stream.
xa_air_m4b_stage2_rt_prep(URefs, Cmod0b, UsesJitP, BcloRefs0, HasQuosP, JitNoteP, Prep, CompactP) ->
    xa_air_m4b_stage2_rt_prep_tbl(
        URefs,
        Cmod0b,
        UsesJitP,
        BcloRefs0,
        HasQuosP,
        JitNoteP,
        Prep,
        CompactP,
        nil
    ).

%% `xa-air-m4b-stage2-rt-prep` reusing a hoisted `bclo-tbl0` and lazily indexing only the needed template variant/pieces.
% local
xa_air_m4b_stage2_rt_prep_tbl(URefs, Cmod0b, UsesJitP, BcloRefs0, HasQuosP, JitNoteP, Prep, CompactP, BcloTbl0) ->
    BcloTbl = case (BcloTbl0 =:= nil orelse BcloTbl0 =:= []) of
        true -> xa_air_rt_bclo_table();
        false -> BcloTbl0
    end,
    Index = case (Prep =:= nil orelse Prep =:= []) of
        true -> xa_comp_tmpl_index_fast(xa_air_m4b_tmpl_texts(), xa_cmod_o2_p(Cmod0b));
        false -> al_at(Prep, 5)
    end,
    Raw = xa_air_m4b_select_rt_raw_prep(
        URefs,
        Cmod0b,
        UsesJitP,
        BcloRefs0,
        HasQuosP,
        BcloTbl,
        Index,
        Prep,
        CompactP
    ),
    RtData = al_nth(0, Raw),
    RtRforms = al_nth(1, Raw),
    RtFnLblMap = al_nth(3, Raw),
    RtKept = case al_truthy(UsesJitP) of
        true -> nil;
        false -> al_nth(4, Raw)
    end,
    CliMainP = case (not al_truthy(UsesJitP)) of true -> xa_air_m4b_main_export_p(Cmod0b); false -> nil end,
    TrampIr = case (al_truthy(CompactP) andalso (not al_truthy(UsesJitP))) of
        true ->
            xa_air_m4b_trampoline_ir_mask(
                (xa_air_m4b_tramp_mask_from_kept(CliMainP, RtKept, URefs, BcloRefs0) bor case al_truthy(xa_cmod_o2_p(Cmod0b)) of
                    true -> 8192;
                    false -> 0
                end)
            );
        false -> xa_air_m4b_trampoline_ir_opts(CliMainP)
    end,
    Sst1a = xa_stream_add_ir(
        TrampIr,
        4194304,
        xa_stream_new(
            case al_truthy(JitNoteP) of
                true -> xa_elf_air_jit_code_off();
                false -> xa_elf_code_off()
            end,
            nil
        )
    ),
    Sst1 = case al_truthy(UsesJitP) of
        true -> xa_stream_add_ir(xa_air_m4b_jit_compat_ir(), 4194304, Sst1a);
        false ->
            Stubs = xa_air_m4b_nonjit_stubs_ir(RtKept),
            case (Stubs =:= nil orelse Stubs =:= []) of
                true -> Sst1a;
                false -> xa_stream_add_ir(Stubs, 4194304, Sst1a)
            end
    end,
    Rpr = xa_air_par_lower_compile_rt(
        RtRforms,
        "x86-64",
        al_nth(2, Raw),
        case al_truthy(UsesJitP) of
            true -> nil;
            false -> BcloTbl
        end,
        RtData,
        RtFnLblMap,
        nil,
        Cmod0b,
        Sst1,
        Index
    ),
    Cmod0d = al_nth(0, Rpr),
    Sst2a = al_nth(1, Rpr),
    Sst2 = case al_truthy(UsesJitP) of
        true -> Sst2a;
        false ->
            [
                al_car(Sst2a),
                xa_m4b_apply_zero_stub_lbls(xa_air_rt_zero_stub_alts(), al_nth(1, Sst2a)),
                al_nth(2, Sst2a)
            ]
    end,
    BcloRefs = case al_truthy(UsesJitP) of
        true -> maps:keys(BcloTbl);
        false -> case al_pairp(al_nth(5, Raw)) of
            true -> xa_air_m4b_merge_bclos(
                BcloRefs0,
                xa_air_rt_bclo_refs_from_lists(al_nth(2, Rpr), al_car(al_nth(5, Raw)))
            );
            false -> xa_air_m4b_merge_bclos(
                BcloRefs0,
                xa_air_rt_bclo_refs_from_fn_lists(al_nth(2, Rpr), RtData, nil, BcloTbl)
            )
        end
    end,
    JitSyms = case al_truthy(UsesJitP) of
        true ->
            RtData0 = xa_air_m4b_rt_data_opts_tbl(BcloRefs, nil, BcloTbl),
            DefLbls = xa_air_m4b_collect_data_lbls(RtData0, xa_lbl_put("xa_bss_base", true, al_nth(1, Sst2))),
            xa_air_rt_filter_defined_syms(
                xa_air_rt_jit_syms_x64(RtFnLblMap, xa_be_x64_fpx_user_table()),
                DefLbls,
                nil
            );
        false -> nil
    end,
    [Cmod0d, Sst2, BcloRefs, JitSyms, CliMainP, RtKept].

%% Parallel worker lowering one slice of user defs to AIR-H and running H-opt -> H2L -> L-opt for M4b Stage 1.
xa_air_m4b_par_vhl_chunk(Task) ->
    BaseDid = al_nth(0, Task),
    ChunkDefs = al_nth(1, Task),
    FnSigs = al_nth(2, Task),
    TopFn = al_nth(3, Task),
    PureClo = al_nth(4, Task),
    St0 = xa_air_l_mk_st(FnSigs, #{}, nil, BaseDid),
    St0a = xa_air_l_st_set_opts(St0, PureClo, nil, nil, TopFn),
    Lr = xa_air_l_lower_defs_loop(ChunkDefs, St0a, nil),
    case al_truthy(xa_air_err_p(Lr)) of
        true -> Lr;
        false ->
            Hfuncs = al_car(al_cdr(Lr)),
            ChunkData = al_cdr(al_cdr(Lr)),
            DataKinds = xa_air_h2l_build_data_kinds(ChunkData, #{}),
            Lfuncs = xa_air_par_vhl_list(Hfuncs, DataKinds, nil, nil),
            xa_air_ok(al_cons(Lfuncs, ChunkData))
    end.

%% M4b Stage 1: prepare user module, lower & optimize user functions to AIR-L (parallel when large), and detect JIT/bclo usage.
% !caps: (!jit !io !try)
xa_air_m4b_stage1_user(Forms, CapsStr, Shk, Pure, O2) ->
    xa_air_m4b_stage1_user_mt(Forms, CapsStr, Shk, Pure, O2, nil).

%% `xa-air-m4b-stage1-user` for a multi-target object build (`mt-opts` from xa-mt-opts-mk; nil = stock ELF64).
% !caps: (!jit !io !try)
xa_air_m4b_stage1_user_mt(Forms, CapsStr, Shk, Pure, O2, MtOpts) ->
    xa_air_m4b_stage1_user_mt_opts(Forms, CapsStr, Shk, Pure, O2, MtOpts, nil).

%% Prepare lowered user AIR for multi-target callers, checking it against unprivileged rules under sandboxing or a cap grant.
% !caps: (!jit !io !try)
xa_air_m4b_stage1_user_mt_opts(Forms, CapsStr, Shk, Pure, O2, MtOpts, PreemptP) ->
    xa_air_m4b_stage1_user_mt_fpc(Forms, CapsStr, Shk, Pure, O2, MtOpts, PreemptP, nil).

%% `xa-air-m4b-stage1-user-mt-opts` threading an explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for CLI fallback).
% !caps: (!jit !io !try)
xa_air_m4b_stage1_user_mt_fpc(Forms, CapsStr, Shk, Pure, O2, MtOpts, PreemptP, FpContract) ->
    Cmod00 = case (MtOpts =:= nil orelse MtOpts =:= []) of
        true ->
            xa_xao_cmod_fp_contract_mode(
                xa_air_prep_cmod_opts(Forms, CapsStr, Shk, nil, Pure, O2, nil, nil, true),
                FpContract
            );
        false ->
            xa_xao_cmod_fp_contract_mode(
                xa_air_prep_cmod_core(
                    Forms,
                    CapsStr,
                    Shk,
                    nil,
                    Pure,
                    O2,
                    nil,
                    nil,
                    true,
                    xa_air_cli_tc_mode(),
                    nil,
                    nil,
                    MtOpts
                ),
                FpContract
            )
    end,
    Cmod0 = case al_truthy(PreemptP) of
        true -> xa_cmod_with_acr_preempt(Cmod00);
        false -> Cmod00
    end,
    TopFn = xa_air_pick_top_fn(xa_cmod_xcmfuns(Cmod0), 0),
    NF0 = al_wrap((xa_list_len(xa_cmod_xcmfunord(Cmod0)) + xa_list_len(xa_cmod_xcmtops(Cmod0)))),
    FnLblMap0 = xa_air_build_fn_lbl_map(Cmod0, TopFn),
    Sb = xa_cmod_sandbox_p(Cmod0),
    VerifyP = case Sb of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (not al_null(xa_cmod_caps(Cmod0)))
    end,
    ParP = ((Sb =:= nil orelse Sb =:= []) andalso
        (VerifyP =:= nil orelse VerifyP =:= []) andalso
        (NF0 >= 160) andalso
        al_null(xa_air_wproof_module_proposals_p(Cmod0))),
    ResPr = case al_truthy(ParP) of
        true ->
            Sr = xa_air_l_scan_cmod(Cmod0, TopFn, nil),
            case al_truthy(xa_air_err_p(Sr)) of
                true -> error(al_cdr(Sr));
                false ->
                    FnSigs = al_nth(0, al_cdr(Sr)),
                    Defs = al_nth(1, al_cdr(Sr)),
                    PureClo = xa_air_l_cmod_pure_clo_p(Cmod0, true),
                    NDefs = xa_list_len(Defs),
                    Nworkers = 8,
                    Qd = al_div(NDefs, Nworkers),
                    Rd = al_mod(NDefs, Nworkers),
                    Tasks = xa_air_split_chunks_loop(
                        Defs,
                        0,
                        Nworkers,
                        Qd,
                        Rd,
                        0,
                        1000000,
                        FnSigs,
                        TopFn,
                        PureClo,
                        nil,
                        nil,
                        nil
                    ),
                    ResVec = pmap_vec(fun xa_air_m4b_par_vhl_chunk/1, Tasks),
                    Mpr = xa_air_merge_lower_chunks(ResVec, 0, nil, nil),
                    Lfuncs = al_car(Mpr),
                    ModData = al_cdr(Mpr),
                    FnLblMap = xa_air_reg_lifted_lams_loop(Lfuncs, FnLblMap0, 0),
                    Cmod0b = xa_air_preintern_data_loop(ModData, xa_air_emit_lam_clos(Lfuncs, FnLblMap, TopFn, Cmod0)),
                    DataMap = xa_air_build_data_map_loop(ModData, #{}),
                    Lmod = xa_air_mk_mod("module", ModData, Lfuncs, ["target-independent"]),
                    [FnLblMap, Cmod0b, DataMap, Lmod]
            end;
        false ->
            Lr = xa_air_l_lower_mod_cmod_opts(Cmod0, TopFn, ["module", true, nil]),
            Hmod = case al_truthy(xa_air_err_p(Lr)) of
                true -> error(al_cdr(Lr));
                false -> al_cdr(Lr)
            end,
            ModData_1 = xa_air_mod_data(Hmod),
            DataMap_1 = xa_air_build_data_map_loop(ModData_1, #{}),
            Lmod_1 = xa_air_opt_compile_hmod(nil, Hmod),
            Lfuncs_1 = xa_air_mod_funcs(Lmod_1),
            FnLblMap_1 = xa_air_reg_lifted_lams_loop(Lfuncs_1, FnLblMap0, 0),
            Cmod0b_1 = xa_air_preintern_data_loop(ModData_1, xa_air_emit_lam_clos(Lfuncs_1, FnLblMap_1, TopFn, Cmod0)),
            [FnLblMap_1, Cmod0b_1, DataMap_1, Lmod_1]
    end,
    FnLblMap_2 = al_nth(0, ResPr),
    Cmod0b_2 = al_nth(1, ResPr),
    DataMap_2 = al_nth(2, ResPr),
    Lmod0 = al_nth(3, ResPr),
    BcloRefs0 = xa_air_rt_collect_bclo_refs(Lmod0, Cmod0b_2),
    UsesJitP = xa_air_m4b_mod_uses_jit_p(Lmod0, BcloRefs0),
    Lmod_2 = case ((not al_truthy(UsesJitP)) andalso al_null(xa_cmod_sandbox_p(Cmod0b_2))) of
        true -> xa_air_opt_no_sb2_mod(Lmod0);
        false -> Lmod0
    end,
    _Verify = case al_truthy(VerifyP) of
        true -> xa_air_m4b_verify_user(Lmod_2);
        false -> true
    end,
    [TopFn, FnLblMap_2, Cmod0b_2, DataMap_2, Lmod_2, UsesJitP, BcloRefs0].

%% Abort before emission if user AIR violates the module verifier's unprivileged rules.
xa_air_m4b_verify_user(Lmod) ->
    xa_air_m4b_require_verified(xa_air_verify_mod_opts(Lmod, nil)).

%% Convert a verifier failure into a compiler diagnostic before any user code emission.
xa_air_m4b_require_verified(Res) ->
    case al_truthy(al_car(Res)) of
        true -> true;
        false -> error(xa_air_drv_join_errs(al_nth(1, Res), ""))
    end.

%% Collect exact x86-64 initializer runtime roots required by AIR functions `lfuncs` and module data `mod-data`.
% local
xa_air_m4b_mod_init_roots(Lfuncs, ModData) ->
    xa_air_rt_scan_mod_data_roots(
        ModData,
        true,
        case al_truthy(xa_air_rt_scan_fns_immf_p(Lfuncs)) of
            true -> ["rt_b_f64"];
            false -> nil
        end
    ).

%% Build M4b runtime `.data` shaken directly by all labels referenced by `sst` and `udata` using a pre-built `bclo-tbl`.
% local
xa_air_m4b_rt_data_for_live_tbl(BcloRefs, JitSyms, UsesJitP, Sst, Udata, BcloTbl) ->
    Live = case al_truthy(UsesJitP) of
        true -> nil;
        false -> xa_air_m4b_collect_udata_lbls(Udata, xa_air_m4b_collect_codeacc_lbls(al_nth(2, Sst), #{}))
    end,
    xa_air_m4b_rt_data_shaken_tbl(BcloRefs, JitSyms, Live, BcloTbl).

%% Build M4b runtime `.data` shaken directly by all labels referenced by `sst` and `udata` (full layout for JIT hosts).
% local
xa_air_m4b_rt_data_for_live(BcloRefs, JitSyms, UsesJitP, Sst, Udata) ->
    xa_air_m4b_rt_data_for_live_tbl(BcloRefs, JitSyms, UsesJitP, Sst, Udata, nil).

%% M4b Stage 2 (`jit-note-p` reserves the AIR JIT ELF note) reusing a hoisted `bclo-tbl`.
% local
xa_air_m4b_stage2_rt_opts_tbl(Lmod, Cmod0b, UsesJitP, BcloRefs0, JitNoteP, BcloTbl) ->
    Lfuncs = case (al_truthy(UsesJitP) orelse (Lmod =:= nil orelse Lmod =:= [])) of
        true -> nil;
        false -> xa_air_mod_funcs(Lmod)
    end,
    URefs = case (Lfuncs =:= nil orelse Lfuncs =:= []) of
        true -> nil;
        false -> xa_air_rt_shake_scan_mod_fns(Lfuncs, nil)
    end,
    QRoots = case (al_truthy(UsesJitP) orelse (Lmod =:= nil orelse Lmod =:= [])) of
        true -> nil;
        false -> xa_air_m4b_mod_init_roots(Lfuncs, xa_air_mod_data(Lmod))
    end,
    xa_air_m4b_stage2_rt_prep_tbl(
        URefs,
        Cmod0b,
        UsesJitP,
        BcloRefs0,
        QRoots,
        JitNoteP,
        nil,
        true,
        BcloTbl
    ).

%% M4b Stage 2 (`jit-note-p` reserves the AIR JIT ELF note): select full or shaken AIR runtime, emit trampolines +
%% compat/stubs, compile RT functions, and collect `rt_jit_symtab`.
xa_air_m4b_stage2_rt_opts(Lmod, Cmod0b, UsesJitP, BcloRefs0, JitNoteP) ->
    xa_air_m4b_stage2_rt_opts_tbl(Lmod, Cmod0b, UsesJitP, BcloRefs0, JitNoteP, nil).

%% True iff an M4b x86-64 binary is a JIT-capable compiler host (it links the JIT runtime and exports `xa-jit-compile`),
%% so it carries the `M4B_X64_JIT_V01` ELF note that `alien --jit-aln` requires.
%% Get the named export's membership without rebuilding the full ordered exports list.
xa_air_m4b_jit_note_p(UsesJitP, Cmod) ->
    case al_truthy(UsesJitP) of
        true ->
            case al_truthy(xa_sb_has_p("xa-jit-compile", xa_cmod_xcmfuns(Cmod))) of
                true ->
                    case al_truthy(xa_str_in_list_p("xa-jit-compile", xa_cmod_xcmfunord(Cmod))) of
                        true ->
                            begin
                                Exports = xa_cmod_xcmexports(Cmod),
                                case (Exports =:= nil orelse Exports =:= []) of
                                    true -> al_null(xa_sb_get_val("xa-jit-compile", xa_cmod_xcmlocals(Cmod)));
                                    false -> xa_str_in_list_p("xa-jit-compile", Exports)
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% M4b Stage 3: compile user AIR-L functions in parallel and append `xa_init_program`.
xa_air_m4b_stage3_compile(Lfuncs, FnLblMap, DataMap, Cmod0d, TopFn, Sst2) ->
    FSp = xa_air_split_top_fn(Lfuncs, TopFn, xa_cmod_xcmfuns(Cmod0d), nil, nil),
    Fpr = xa_air_par_compile_fns(al_car(FSp), nil, FnLblMap, DataMap, Cmod0d, nil, Sst2),
    Cmod1 = xa_cmod_upd(al_car(Fpr), ':code', nil),
    Sst3 = al_cdr(Fpr),
    Tpr = xa_air_compile_top_irs(al_cdr(FSp), FnLblMap, DataMap, Cmod1, nil, nil),
    Ipr = xa_air_m4b_compile_init_program(al_car(Tpr), TopFn, Sst3),
    Modf = al_car(Ipr),
    Sstf = xa_air_stream_irs(al_cdr(Tpr), al_cdr(Ipr)),
    al_cons(Modf, Sstf).

%% Compile forms into a full-featured M4b x86-64 ELF64 binary backed completely by the AIR-compiled runtime, honoring
%% `--profile` (per-function fids; the sequential path also disables inlining), `--check-contracts`, and `--trace`.
%% It first tries the overlapped pipeline (`xa-air-m4b-overlap-elf`). If that raises anything, the canonical sequential
%% pipeline runs instead, outside the trap, so every error (and which error wins) is exactly the canonical one.
% !caps: (!jit !io !try)
xa_compile_air_m4b_elf_full_prof(Forms, CapsStr, Shk, Prof, Pure, O2, Contracts, TraceFn) ->
    Hd = xa_air_prep_cmod_head(
        Forms,
        CapsStr,
        Shk,
        Prof,
        Pure,
        O2,
        Contracts,
        TraceFn,
        true,
        xa_air_cli_tc_mode(),
        nil,
        nil,
        nil
    ),
    xa_air_m4b_elf_from_prep(al_at(Hd, 0), al_at(Hd, 1), O2, Prof).

%% Verified builds materialize a whole user module and never retry with the unchecked fused pipeline.
% !caps: (!jit !io !try)
xa_air_m4b_elf_from_prep(Mod1c, Mres0, O2, Prof) ->
    Mod = xa_xao_cmod_fp_contract(Mod1c),
    case al_truthy(xa_cli_verify_ir_p()) of
        true -> xa_air_m4b_verified_cmod_elf(xa_air_prep_cmod_canon_tail(Mod, Mres0, O2), Prof);
        false ->
            R = al_try(fun() -> xa_air_m4b_overlap_elf(Mod, Mres0, O2, Prof) end),
            case (al_at(R, 0) =:= ok) of
                true -> al_at(R, 1);
                false -> xa_compile_air_m4b_cmod_elf(xa_air_prep_cmod_canon_tail(Mod, Mres0, O2), Prof)
            end
    end.

%% Checked twin of `xa-compile-air-m4b-cmod-elf-chk`: the same `-O2` or `-O1` plan and optimization decisions, then one
%% sequential finish that verifies the optimized user AIR and every function's backend IR before emission.
% !caps: (!jit !try)
xa_air_m4b_verified_cmod_elf(Cmod, Prof) ->
    TopFn = xa_air_pick_top_fn(xa_cmod_xcmfuns(Cmod), 0),
    O2 = xa_cmod_o2_p(Cmod),
    NoInl = xa_air_m4b_no_inline_p(Cmod, Prof),
    CanOpt = ((not al_truthy(xa_cmod_sandbox_p(Cmod))) andalso (NoInl =:= nil orelse NoInl =:= [])),
    InlineP = case al_truthy(O2) of true -> CanOpt; false -> nil end,
    O1OptP = case (not al_truthy(O2)) of
        true ->
            case al_truthy(CanOpt) of
                true ->
                    ((al_wrap((xa_list_len(xa_cmod_xcmfunord(Cmod)) + xa_list_len(xa_cmod_xcmtops(Cmod)))) =< 4096) andalso
                        (not al_truthy(xa_air_m4b_pre_jit_p(Cmod))));
                false -> nil
            end;
        false -> nil
    end,
    Plan = case al_truthy(InlineP) of
        true -> xa_air_m4b_inline_plan(Cmod);
        false -> case al_truthy(O1OptP) of
            true -> xa_air_m4b_o1_inline_plan(Cmod);
            false -> #{}
        end
    end,
    case (al_truthy(InlineP) andalso (al_len(Plan) > 0)) of
        true -> Pk = xa_air_m4b_o2_inline_pick(Cmod, Plan, TopFn),
        xa_air_m4b_finish_hmod_ir(
            al_nth(0, Pk),
            TopFn,
            nil,
            nil,
            true,
            xa_air_mk_mod("module", al_nth(2, Pk), al_nth(1, Pk), ["target-independent"]),
            true
        );
        false -> case (al_truthy(O1OptP) andalso ((al_len(Plan) > 0) orelse al_truthy(xa_air_m4b_o1_has_rmv_p(Cmod)))) of
            true -> Pk_1 = xa_air_m4b_o1_opt_pick(Cmod, Plan, TopFn),
            xa_air_m4b_finish_hmod_ir(
                al_nth(0, Pk_1),
                TopFn,
                nil,
                nil,
                true,
                xa_air_mk_mod("module", al_nth(2, Pk_1), al_nth(1, Pk_1), ["target-independent"]),
                true
            );
            false -> Lr = xa_air_l_lower_mod_cmod_opts(Cmod, TopFn, ["module", true, nil]),
            Hmod = case al_truthy(xa_air_err_p(Lr)) of
                true -> error(al_cdr(Lr));
                false -> al_cdr(Lr)
            end,
            xa_air_m4b_finish_hmod_ir(Cmod, TopFn, Prof, InlineP, NoInl, Hmod, true)
        end
    end.

%% Overlapped back half of `xa-compile-air-m4b-elf-full-prof`: the pure validating type check (the `-O2` declared-type
%% precheck when it applies, else the final pass's generic checker) is deferred into the parallel codegen wave as one
%% more task. Every path runs a pending check before returning, and deferring changes no module, so a returned ELF is
%% byte-identical to the canonical one; on any raise the caller falls back to the canonical pipeline.
% !caps: (!jit !try)
xa_air_m4b_overlap_elf(Mod1c, Mres0, O2, Prof) ->
    Chk0 = case (al_truthy(O2) andalso al_truthy(xa_o2_precheck_applies_p(Mod1c))) of
        true -> [o2pre, Mod1c, Mres0];
        false -> nil
    end,
    Tl = xa_air_prep_cmod_tail(
        Mod1c,
        Mres0,
        O2,
        (not (Chk0 =:= nil orelse Chk0 =:= [])),
        (Chk0 =:= nil orelse Chk0 =:= [])
    ),
    Chk = case (Chk0 =:= nil orelse Chk0 =:= []) of
        true -> al_cdr(Tl);
        false -> Chk0
    end,
    xa_compile_air_m4b_cmod_elf_chk(al_car(Tl), Prof, Chk).

%% Test whether a lowercased symbol name is one of the four JIT/sandbox builtins requiring the full runtime.
xa_air_m4b_jit_bi_name_p(Nm) ->
    ((Nm =:= "xa-jit-call") orelse
        (Nm =:= "xa-jit-sandbox") orelse
        (Nm =:= "xa-jit-sandbox-stats") orelse
        (Nm =:= "xa-jit-sandbox-isolated")).

%% Check whether any symbol inside an S-expression binder/pattern tree matches a JIT builtin name.
xa_air_m4b_sexp_has_jit_bi_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> case al_truthy(xa_air_m4b_jit_bi_name_p(al_str(X))) of
                    true -> true;
                    false -> xa_air_m4b_sexp_has_jit_bi_p(Rem)
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_air_m4b_sexp_has_jit_bi_p([al_car(X) | al_cons(al_cdr(X), Rem)]);
                    false -> xa_air_m4b_sexp_has_jit_bi_p(Rem)
                end
            end
    end.

%% Push each element of a proper or dotted expression list onto the scan worklist `stk`.
xa_air_m4b_push_elems(Xs, Stk) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_air_m4b_push_elems(al_cdr(Xs), al_cons(al_car(Xs), Stk));
        false -> Stk
    end.

%% Check whether any binder LHS in a `let`/`let*`/`par-let` binding list shadows a JIT builtin name, pushing RHS expressions onto `stk`.
xa_air_m4b_scan_let_bnds(Bnds, Stk) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> al_cons(nil, Stk);
        false -> case al_pairp(al_car(Bnds)) of
            true -> B = al_car(Bnds),
            case al_truthy(xa_air_m4b_sexp_has_jit_bi_p([al_car(B)])) of
                true -> [true];
                false -> xa_air_m4b_scan_let_bnds(al_cdr(Bnds), xa_air_m4b_push_elems(al_cdr(B), Stk))
            end;
            false -> xa_air_m4b_scan_let_bnds(al_cdr(Bnds), Stk)
        end
    end.

%% Check whether any `match` arm pattern shadows a JIT builtin name, pushing arm body expressions onto `stk`.
xa_air_m4b_scan_match_arms(Arms, Stk) ->
    case al_null((is_list(Arms) andalso Arms =/= [])) of
        true -> al_cons(nil, Stk);
        false -> case al_pairp(al_car(Arms)) of
            true -> Arm = al_car(Arms),
            case al_truthy(xa_air_m4b_sexp_has_jit_bi_p([al_car(Arm)])) of
                true -> [true];
                false -> xa_air_m4b_scan_match_arms(al_cdr(Arms), xa_air_m4b_push_elems(al_cdr(Arm), Stk))
            end;
            false -> xa_air_m4b_scan_match_arms(al_cdr(Arms), Stk)
        end
    end.

%% Push test and body expressions of every `cond` clause onto `stk` without treating clauses as call forms.
xa_air_m4b_push_cond_cls(Cls, Stk) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false -> case al_pairp(al_car(Cls)) of
            true -> xa_air_m4b_push_cond_cls(al_cdr(Cls), xa_air_m4b_push_elems(al_car(Cls), Stk));
            false -> xa_air_m4b_push_cond_cls(al_cdr(Cls), Stk)
        end
    end.

%% Push body expressions of every `case` clause onto `stk`, skipping quoted datum key heads.
xa_air_m4b_push_case_cls(Cls, Stk) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false -> case al_pairp(al_car(Cls)) of
            true -> xa_air_m4b_push_case_cls(al_cdr(Cls), xa_air_m4b_push_elems(al_cdr(al_car(Cls)), Stk));
            false -> xa_air_m4b_push_case_cls(al_cdr(Cls), Stk)
        end
    end.

%% Scan an unquoted expression worklist for unshadowed `(xa-jit-call ...)` / `(xa-jit-sandbox* ...)` calls.
xa_air_m4b_expr_jit_scan(Stk, Found) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Found;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(X) andalso X =/= [])) of
                true -> xa_air_m4b_expr_jit_scan(Rem, Found);
                false ->
                    Hd = al_car(X),
                    Tl = al_cdr(X),
                    case (not is_atom(Hd)) of
                        true -> xa_air_m4b_expr_jit_scan(al_cons(Hd, xa_air_m4b_push_elems(Tl, Rem)), Found);
                        false -> case (Hd =:= quote) of
                            true -> xa_air_m4b_expr_jit_scan(Rem, Found);
                            false -> case (((Hd =:= 'let') orelse (Hd =:= 'let*') orelse (Hd =:= 'par-let')) andalso
                                (is_list(Tl) andalso Tl =/= [])) of
                                true -> Br = xa_air_m4b_scan_let_bnds(al_car(Tl), xa_air_m4b_push_elems(al_cdr(Tl), Rem)),
                                case al_truthy(al_car(Br)) of
                                    true -> nil;
                                    false -> xa_air_m4b_expr_jit_scan(al_cdr(Br), Found)
                                end;
                                false -> case (((Hd =:= lambda) orelse (Hd =:= 'mv-let') orelse (Hd =:= bind)) andalso
                                    (is_list(Tl) andalso Tl =/= [])) of
                                    true -> case al_truthy(xa_air_m4b_sexp_has_jit_bi_p([al_car(Tl)])) of
                                        true -> nil;
                                        false -> xa_air_m4b_expr_jit_scan(xa_air_m4b_push_elems(al_cdr(Tl), Rem), Found)
                                    end;
                                    false -> case ((Hd =:= match) andalso (is_list(Tl) andalso Tl =/= [])) of
                                        true -> Mr = xa_air_m4b_scan_match_arms(al_cdr(Tl), al_cons(al_car(Tl), Rem)),
                                        case al_truthy(al_car(Mr)) of
                                            true -> nil;
                                            false -> xa_air_m4b_expr_jit_scan(al_cdr(Mr), Found)
                                        end;
                                        false -> case (Hd =:= 'cond') of
                                            true -> xa_air_m4b_expr_jit_scan(xa_air_m4b_push_cond_cls(Tl, Rem), Found);
                                            false -> case ((Hd =:= 'case') andalso (is_list(Tl) andalso Tl =/= [])) of
                                                true -> xa_air_m4b_expr_jit_scan(xa_air_m4b_push_case_cls(al_cdr(Tl), al_cons(al_car(Tl), Rem)), Found);
                                                false -> Hn = al_str(Hd),
                                                case (Hn =:= "__xa_vec_lit") of
                                                    true -> xa_air_m4b_expr_jit_scan(Rem, Found);
                                                    false -> case ((not (Hn =:= "xa-jit-call")) andalso al_truthy(xa_air_m4b_jit_bi_name_p(Hn))) of
                                                        true -> xa_air_m4b_expr_jit_scan(xa_air_m4b_push_elems(Tl, Rem), true);
                                                        false -> xa_air_m4b_expr_jit_scan(xa_air_m4b_push_elems(Tl, Rem), Found)
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Scan reachable module functions for any unshadowed call to a JIT builtin so full RT linking can overlap user codegen.
xa_air_m4b_defuns_jit_call_p(Names, Funs) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false ->
            Frec = al_cdr(xa_sb_get(al_car(Names), Funs)),
            Pnames = xa_param_names_list(al_nth(2, Frec), nil),
            case ((not al_truthy(xa_air_m4b_sexp_has_jit_bi_p(Pnames))) andalso
                al_truthy(xa_air_m4b_expr_jit_scan(al_nth(3, Frec), nil))) of
                true -> true;
                false -> xa_air_m4b_defuns_jit_call_p(al_cdr(Names), Funs)
            end
    end.

%% Conservative zero-false-positive pre-JIT check on `cmod0`: true if a JIT host entrypoint is defined or an unshadowed JIT builtin call exists.
xa_air_m4b_pre_jit_p(Cmod0) ->
    Funs0 = xa_cmod_xcmfuns(Cmod0),
    case ((not al_null(xa_sb_get("xa-jit-compile", Funs0))) orelse
        (not al_null(xa_sb_get("xa-jit-compile-sandbox", Funs0))) orelse
        (not al_null(xa_sb_get("xa_jit_compile", Funs0))) orelse
        (not al_null(xa_sb_get("xa_jit_compile_sandbox", Funs0)))) of
        true -> true;
        false -> case ((not al_null(xa_sb_get("xa-jit-call", Funs0))) orelse
            (not al_null(xa_sb_get("xa-jit-sandbox", Funs0))) orelse
            (not al_null(xa_sb_get("xa-jit-sandbox-stats", Funs0))) orelse
            (not al_null(xa_sb_get("xa-jit-sandbox-isolated", Funs0)))) of
            true -> nil;
            false -> case al_truthy(xa_air_m4b_expr_jit_scan(xa_cmod_xcmtops(Cmod0), nil)) of
                true -> true;
                false -> xa_air_m4b_defuns_jit_call_p(xa_cmod_xcmfunord(Cmod0), Funs0)
            end
        end
    end.

%% Check whether an AIR operand list contains an `imm-sym` (including nested `blk-ref`/`sw-arm` args) referencing any
%% JIT/sandbox runtime routine, closure, or AIR-H sandbox builtin name.
xa_air_m4b_ops_jit_p(Ops) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false ->
            O = al_car(Ops),
            Tg = case (is_list(O) andalso O =/= []) of
                true -> al_car(O);
                false -> nil
            end,
            case ((Tg =:= 'imm-sym') andalso
                al_truthy(begin
                    S = al_str(al_nth(1, O)),
                    case xa_air_m4b_full_runtime_ref_p(S) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            ((S =:= "xa-jit-sandbox") orelse
                                (S =:= "xa-jit-sandbox-stats") orelse
                                (S =:= "xa-jit-sandbox-isolated"))
                    end
                end)) of
                true -> true;
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_m4b_ops_jit_p(xa_append_fast(al_nth(2, O), al_cdr(Ops)));
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_m4b_ops_jit_p(al_cons(al_nth(2, O), al_cdr(Ops)));
                        false -> xa_air_m4b_ops_jit_p(al_cdr(Ops))
                    end
                end
            end
    end.

%% Check whether any instruction in a block instruction vector references a JIT runtime symbol.
xa_air_m4b_insts_jit_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_air_m4b_ops_jit_p(xa_air_inst_args(al_at(Insts, I)))) of
            true -> true;
            false -> xa_air_m4b_insts_jit_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% Check whether any block of a lowered AIR function references a JIT runtime symbol.
xa_air_m4b_blks_jit_p(Blks, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            B = al_at(Blks, I),
            Ins = xa_air_blk_insts(B),
            case (al_truthy(xa_air_m4b_insts_jit_p(Ins, 0, al_len(Ins))) orelse
                al_truthy(xa_air_m4b_ops_jit_p(xa_air_term_args(xa_air_blk_term(B))))) of
                true -> true;
                false -> xa_air_m4b_blks_jit_p(Blks, al_wrap((I + 1)), N)
            end
    end.

%% Exact JIT-requirement check over already-lowered AIR-H functions (exits on first JIT reference).
xa_air_m4b_hfuncs_jit_p(Fns) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false ->
            Fn = al_car(Fns),
            Blks = xa_air_fn_blocks(Fn),
            case (al_truthy(xa_air_rt_jit_fn_name_p(xa_air_fn_name(Fn))) orelse
                al_truthy(xa_air_m4b_blks_jit_p(Blks, 0, al_len(Blks)))) of
                true -> true;
                false -> xa_air_m4b_hfuncs_jit_p(al_cdr(Fns))
            end
    end.

%% Parallel fused worker compiling a slice of already-lowered AIR-H functions (H-opt -> H2L -> L-opt -> BE -> stream).
%% Supports `hoist-bclo = 'raw` (avoids cloning the 521-entry bclo HAMT across workers) and optional 7th `wopts` flag
%% `want-meta` returning `(nm fn-params b0-params)` for post-wave `hrel` validation.
xa_air_m4b_par_fused_hfunc_chunk(Task) ->
    BaseId = al_nth(0, Task),
    ChunkHfuncs = al_nth(1, Task),
    Cmodw = al_nth(2, Task),
    DataKinds = al_nth(3, Task),
    FlmIn = al_nth(4, Task),
    FnLblMap = case ((not (FlmIn =:= nil orelse FlmIn =:= [])) andalso maps:is_key('xa-fpx-preconditions', FlmIn)) of
        true -> FlmIn;
        false -> xa_be_x64_fpx_label_map(FlmIn)
    end,
    DataMap = al_nth(5, Task),
    TopFn = al_nth(6, Task),
    Wopts = al_nth(7, Task),
    InitJitP = al_nth(0, Wopts),
    Prof = al_nth(1, Wopts),
    Wt2 = al_cdr(al_cdr(Wopts)),
    HoistBclo = case (is_list(Wt2) andalso Wt2 =/= []) of
        true -> al_car(Wt2);
        false -> nil
    end,
    HoistTgt = case ((is_list(Wt2) andalso Wt2 =/= []) andalso al_pairp(al_cdr(Wt2))) of
        true -> al_car(al_cdr(Wt2));
        false -> nil
    end,
    KdCtx = case ((is_list(Wt2) andalso Wt2 =/= []) andalso
        al_pairp(al_cdr(Wt2)) andalso
        al_pairp(al_cdr(al_cdr(Wt2)))) of
        true -> al_car(al_cdr(al_cdr(Wt2)));
        false -> nil
    end,
    Wt5 = case ((is_list(Wt2) andalso Wt2 =/= []) andalso
        al_pairp(al_cdr(Wt2)) andalso
        al_pairp(al_cdr(al_cdr(Wt2)))) of
        true -> al_cdr(al_cdr(al_cdr(Wt2)));
        false -> nil
    end,
    PtwFacts = case (is_list(Wt5) andalso Wt5 =/= []) of
        true -> al_car(Wt5);
        false -> nil
    end,
    WantMeta = case (is_list(Wt5) andalso Wt5 =/= []) of
        true ->
            case al_pairp(al_cdr(Wt5)) of true -> al_car(al_cdr(Wt5)); false -> nil end;
        false -> nil
    end,
    M0 = xa_cmod_upd(
        Cmodw,
        ':code',
        nil,
        ':cold',
        nil,
        ':id',
        BaseId,
        ':lams',
        nil,
        ':symord',
        nil,
        ':strord',
        nil,
        ':bigord',
        nil,
        ':quos',
        nil,
        ':data',
        nil,
        ':dbg',
        xa_dws_dbg_worker(xa_cmod_xcmdbg(Cmodw), BaseId)
    ),
    BcloTbl = case al_truthy(InitJitP) of
        true -> #{};
        false -> case (not (HoistBclo =:= nil orelse HoistBclo =:= [])) of
            true -> HoistBclo;
            false -> xa_air_rt_bclo_table()
        end
    end,
    Target = case (HoistTgt =:= nil orelse HoistTgt =:= []) of
        true -> xa_air_ra_target_x64();
        false -> HoistTgt
    end,
    Pctx = case (Prof =:= nil orelse Prof =:= []) of
        true -> nil;
        false -> al_cons(xa_cmod_xcmfuns(M0), TopFn)
    end,
    Res = xa_air_m4b_par_fused_chunk_loop_meta(
        ChunkHfuncs,
        DataKinds,
        FnLblMap,
        DataMap,
        BcloTbl,
        M0,
        xa_stream_new(0, nil),
        nil,
        Target,
        InitJitP,
        #{},
        nil,
        #{},
        nil,
        Pctx,
        KdCtx,
        PtwFacts,
        WantMeta
    ),
    Mf = al_nth(0, Res),
    Csst = al_nth(1, Res),
    Sdefs = al_nth(2, Res),
    Jit0 = al_nth(3, Res),
    Bseen0 = al_nth(4, Res),
    Bacc0 = al_nth(5, Res),
    RtRefs = al_nth(6, Res),
    Hmeta = al_nth(7, Res),
    Mfd = xa_cmod_xcmdata(Mf),
    Mfq = xa_cmod_xcmquos(Mf),
    B2 = case (al_truthy(Jit0) orelse (Mfd =:= nil orelse Mfd =:= [])) of
        true -> al_cons(Bseen0, Bacc0);
        false -> xa_air_m4b_scan_sexp_bclos(Mfd, BcloTbl, Bseen0, Bacc0)
    end,
    B3 = case (al_truthy(Jit0) orelse (Mfq =:= nil orelse Mfq =:= [])) of
        true -> B2;
        false -> xa_air_m4b_scan_sexp_bclos(Mfq, BcloTbl, al_car(B2), al_cdr(B2))
    end,
    Bclos = case al_truthy(Jit0) of
        true -> nil;
        false -> lists:reverse(al_cdr(B3))
    end,
    JitF = case Jit0 of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_m4b_any_full_runtime_ref_p(Bclos)
    end,
    Cpos0 = al_car(Csst),
    Cpad = case al_truthy(xa_cmod_o2_p(Mf)) of
        true -> xa_align32_pad(Cpos0);
        false -> 0
    end,
    Cpos = al_wrap((Cpos0 + Cpad)),
    Cacc = xa_push_nops(Cpad, al_nth(2, Csst)),
    Packed = xa_par_pack_cacc(Cacc, 0, nil, nil),
    Pchunk = [
        Cpos,
        al_nth(0, Packed),
        al_nth(1, Packed),
        al_nth(2, Packed),
        Sdefs,
        xa_cmod_xcmcold(Mf),
        xa_cmod_xcmsymord(Mf),
        xa_cmod_xcmstrord(Mf),
        xa_cmod_xcmbigord(Mf),
        Mfq,
        Mfd,
        xa_cmod_xcmdbg(Mf)
    ],
    case al_truthy(WantMeta) of
        true ->
            [
                Pchunk,
                JitF,
                Bclos,
                case al_truthy(JitF) of
                    true -> nil;
                    false -> RtRefs
                end,
                Hmeta
            ];
        false ->
            [
                Pchunk,
                JitF,
                Bclos,
                case al_truthy(JitF) of
                    true -> nil;
                    false -> RtRefs
                end
            ]
    end.

%% Single-worker full-JIT RT compiler running inside the unified `pmap-vec` wave: loads raw RT forms, pre-interns
%% RT data, parses the template table, links all routines (with live fallback), packs bytes, and builds JIT sym candidates.
xa_comp_rt_par_full_worker(Task) ->
    BaseId = al_nth(0, Task),
    Mod1b = al_nth(1, Task),
    RtFast = xa_comp_rt_full_fast(),
    RtData = al_nth(0, RtFast),
    RtRforms = al_nth(1, RtFast),
    RtFnLblMap = al_nth(3, RtFast),
    M0a = xa_cmod_upd(
        Mod1b,
        ':code',
        nil,
        ':cold',
        nil,
        ':id',
        BaseId,
        ':lams',
        nil,
        ':symord',
        nil,
        ':strord',
        nil,
        ':bigord',
        nil,
        ':quos',
        nil,
        ':data',
        nil
    ),
    M0 = xa_air_preintern_data_loop(RtData, M0a),
    Tmpl = xa_comp_tmpl_index(xa_air_m4b_tmpl_texts()),
    Starts = xa_comp_rt_tmpl_starts(RtRforms, Tmpl, M0, nil),
    Res = case (not (Starts =:= nil orelse Starts =:= [])) of
        true -> xa_comp_rt_tmpl_chunk_loop(Starts, xa_cmod_xcmid(M0), M0, 0, nil, nil, nil, nil, Tmpl);
        false ->
            FullForms = xa_air_rt_full_merged_forms(),
            Sigs = xa_air_rt_scan_mod_sigs(FullForms, xa_air_rt_default_sigs()),
            FullLblMap = xa_air_rt_add_tramp_lbls(xa_air_rt_hdr_lbl_loop(FullForms, #{})),
            RtDm = xa_be_x64_build_data_map_loop(RtData, #{}),
            Target = xa_air_ra_target_x64(),
            xa_air_par_rt_lower_compile_loop(
                RtRforms,
                "x86-64",
                Sigs,
                nil,
                FullLblMap,
                RtDm,
                M0,
                xa_stream_new(0, nil),
                nil,
                Target,
                nil,
                Tmpl
            )
    end,
    Mf = al_nth(0, Res),
    Csst = al_nth(1, Res),
    Cpos0 = al_car(Csst),
    Cpad = xa_align32_pad(Cpos0),
    Cpos = al_wrap((Cpos0 + Cpad)),
    Cacc = xa_push_nops(Cpad, al_nth(2, Csst)),
    Packed = xa_par_pack_cacc(Cacc, 0, nil, nil),
    [
        Cpos,
        al_nth(0, Packed),
        al_nth(1, Packed),
        al_nth(2, Packed),
        al_nth(2, Res),
        xa_cmod_xcmcold(Mf),
        xa_cmod_xcmsymord(Mf),
        xa_cmod_xcmstrord(Mf),
        xa_cmod_xcmbigord(Mf),
        xa_cmod_xcmquos(Mf),
        xa_cmod_xcmdata(Mf),
        xa_air_rt_jit_syms_x64(RtFnLblMap, xa_be_x64_fpx_user_table())
    ].

%% Unified single-wave worker dispatching user def chunks, user AIR-H chunks, the full RT worker, and a deferred
%% frontend type check (`tychk`, see `xa-air-run-deferred-chk`) in one `pmap-vec`.
xa_air_m4b_unified_worker(Task) ->
    Tag = al_car(Task),
    case (Tag =:= tychk) of
        true -> xa_air_run_deferred_chk(al_cdr(Task));
        false -> case (Tag =:= 'rt-full') of
            true -> xa_comp_rt_par_full_worker(al_cdr(Task));
            false -> case (Tag =:= rt) of
                true -> xa_comp_rt_par_tmpl_chunk(al_cdr(Task));
                false -> case (Tag =:= hfn) of
                    true -> al_car(xa_air_m4b_par_fused_hfunc_chunk(al_cdr(Task)));
                    false -> al_car(xa_air_m4b_par_fused_chunk(al_cdr(Task)))
                end
            end
        end
    end.

%% Pack LPT def chunks into a list of `xa-air-m4b-par-fused-chunk` tasks (tagged with `tag` when non-nil).
xa_air_m4b_mk_def_tasks(Chunks, K, Id0, Cmodw, FnSigs, FnLblMap0, TopFn, Wopts, Tag, Acc) ->
    case (Chunks =:= nil orelse Chunks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Raw = [
                K,
                (Id0 + ((K + 1) * 10000000)),
                ((K + 1) * 1000000),
                al_car(Chunks),
                Cmodw,
                FnSigs,
                FnLblMap0,
                TopFn,
                Wopts
            ],
            Item = case (Tag =:= nil orelse Tag =:= []) of
                true -> Raw;
                false -> al_cons(Tag, Raw)
            end,
            xa_air_m4b_mk_def_tasks(
                al_cdr(Chunks),
                al_wrap((K + 1)),
                Id0,
                Cmodw,
                FnSigs,
                FnLblMap0,
                TopFn,
                Wopts,
                Tag,
                al_cons(Item, Acc)
            )
    end.

%% Pack LPT AIR-H function chunks into a list of `xa-air-m4b-par-fused-hfunc-chunk` tasks (tagged with `tag` when non-nil).
xa_air_m4b_mk_hfn_tasks(Chunks, K, Id0, Cmodw, DataKinds, FnLblMap, DataMap, TopFn, Wopts, Tag, Acc) ->
    case (Chunks =:= nil orelse Chunks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Raw = [(Id0 + ((K + 1) * 10000000)), al_car(Chunks), Cmodw, DataKinds, FnLblMap, DataMap, TopFn, Wopts],
            Item = case (Tag =:= nil orelse Tag =:= []) of
                true -> Raw;
                false -> al_cons(Tag, Raw)
            end,
            xa_air_m4b_mk_hfn_tasks(
                al_cdr(Chunks),
                al_wrap((K + 1)),
                Id0,
                Cmodw,
                DataKinds,
                FnLblMap,
                DataMap,
                TopFn,
                Wopts,
                Tag,
                al_cons(Item, Acc)
            )
    end.

%% `pmap-vec` worker for a non-JIT fused wave: dispatches deferred type check (`tychk`), runtime prep (`rtprep`),
%% `bclo-tbl` construction (`bclotbl`), `ipa-hrel`/`kd-seeds`, order-preserving small-module buckets, and fused chunks.
xa_air_m4b_chk_wave_worker(Task) ->
    Tag = al_car(Task),
    case (Tag =:= tychk) of
        true -> xa_air_run_deferred_chk(al_cdr(Task));
        false -> case (Tag =:= rtprep) of
            true -> xa_air_m4b_rt_prep(al_cdr(Task));
            false -> case (Tag =:= bclotbl) of
                true -> xa_air_rt_bclo_table();
                false -> case (Tag =:= hrel) of
                    true -> xa_air_ipa_hrel_mod(al_car(al_cdr(Task)), al_cdr(al_cdr(Task)));
                    false -> case (Tag =:= kdseeds) of
                        true -> xa_air_opt_kd_collect_seeds(al_car(al_cdr(Task)), al_cdr(al_cdr(Task)));
                        false -> case (Tag =:= kdscan) of
                            true -> xa_air_m4b_kd_scan_only(al_car(al_cdr(Task)), al_cdr(al_cdr(Task)));
                            false -> case (Tag =:= h2l) of
                                true -> xa_air_m4b_par_h2l_bucket(al_cdr(Task));
                                false -> case (Tag =:= hl1) of
                                    true -> xa_air_m4b_par_hl1_bucket(al_cdr(Task));
                                    false -> case (Tag =:= lpre) of
                                        true -> xa_air_m4b_par_lpre_bucket(al_cdr(Task));
                                        false -> case (Tag =:= lpost) of
                                            true -> xa_air_m4b_par_lpost_bucket(al_cdr(Task));
                                            false -> case (Tag =:= r2post) of
                                                true -> xa_air_m4b_par_r2post_bucket(al_cdr(Task));
                                                false -> case (Tag =:= hfn) of
                                                    true -> xa_air_m4b_par_fused_hfunc_chunk(al_cdr(Task));
                                                    false -> xa_air_m4b_par_fused_chunk(al_cdr(Task))
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Runtime work a shaken static M4b compile needs from no user runtime reference, run as one more task of the fused user
%% wave (a worker that finished its chunks takes it while the slowest chunk finishes) instead of on the critical path
%% after the wave: the trampoline stream at the static code offset, the parsed non-PAL portable data records with their
%% builtin closures, the builtin closures of a module's data and quotes and of AIR data, the template index and the
%% template reachability closure of the roots every static ELF keeps (nil without complete templates). Transferring
%% them back costs the main thread far less than building them. `task` is (cmodp-or-nil ir-data-or-nil cli-main-p o2-p).
%% Returns #(trampoline-sst data-items cmod-bclos data-bclos visited index cli-main-p compact-p).
xa_air_m4b_rt_prep(Task) ->
    xa_air_m4b_rt_prep_index(Task, xa_comp_tmpl_index(xa_air_m4b_tmpl_texts())).

%% `xa-air-m4b-rt-prep` over a given template index (the template generator checks freshly built tables with it).
xa_air_m4b_rt_prep_index(Task, Index) ->
    Cmodp = al_nth(0, Task),
    Md = al_nth(1, Task),
    CliMainP = al_nth(2, Task),
    BcloTbl = xa_air_rt_bclo_table(),
    Pal = xa_air_rt_pal_data(),
    CompactP = true,
    PrepAlts = al_cons(al_cons("rt_sb_unlock_locks", "rt_sb_unlock_locks_nopar"), xa_air_rt_standalone_jit_alts()),
    Li = xa_air_m4b_tmpl_standalone_link_info_alts(Index, PrepAlts),
    al_vec([
        xa_stream_add_ir(
            xa_air_m4b_trampoline_ir_opts(CliMainP),
            4194304,
            xa_stream_new(xa_elf_code_off(), nil)
        ),
        xa_air_rt_static_data_items(
            xa_air_rt_full_data_forms_pal(Pal),
            xa_air_m4b_static_pal_labels(Pal),
            BcloTbl,
            nil
        ),
        case (Cmodp =:= nil orelse Cmodp =:= []) of
            true -> nil;
            false -> xa_air_rt_collect_bclo_refs(nil, Cmodp)
        end,
        case (Md =:= nil orelse Md =:= []) of
            true -> nil;
            false -> lists:reverse(al_cdr(xa_air_rt_scan_sexp_bclos(Md, BcloTbl, #{}, nil)))
        end,
        case (Li =:= nil orelse Li =:= []) of
            true -> nil;
            false ->
                xa_air_m4b_tmpl_reach(
                    xa_air_m4b_tmpl_err_roots(
                        al_car(Li),
                        xa_rev_prepend(xa_air_rt_shake_core_roots(), xa_air_m4b_static_rt_roots())
                    ),
                    #{},
                    al_nth(2, Li),
                    al_car(al_cdr(Li)),
                    BcloTbl,
                    Index
                )
        end,
        Index,
        CliMainP,
        CompactP
    ]).

%% The PAL-only data labels a static x86-64 ELF drops unconditionally (keeping `rt_d_ffi_*` gated by `rt_ffi_trap_msg`).
xa_air_m4b_static_pal_labels(Pal) ->
    case al_truthy(xa_air_rt_static_target_p("x86-64")) of
        true -> xa_air_rt_pal_nonffi_label_set(Pal, #{});
        false -> #{}
    end.

%% Collect `v[i..k)` into a fresh vector, walking `k` down (used to drop the deferred-check slot from wave results).
xa_air_vec_from_loop(V, I, K, Acc) ->
    case (K =< I) of
        true -> xa_air_list_to_vec(Acc);
        false -> xa_air_vec_from_loop(V, I, al_wrap((K - 1)), al_cons(al_at(V, al_wrap((K - 1))), Acc))
    end.

%% Scan a `cmod`'s data and quote lists for builtin-closure references using a pre-built `bclo-tbl`.
% local
xa_air_m4b_cmod_bclos_tbl(Cmod, BcloTbl) ->
    D = xa_cmod_xcmdata(Cmod),
    Q = xa_cmod_xcmquos(Cmod),
    case ((D =:= nil orelse D =:= []) andalso (Q =:= nil orelse Q =:= [])) of
        true -> nil;
        false ->
            R0 = case (D =:= nil orelse D =:= []) of
                true -> [#{}];
                false -> xa_air_rt_scan_sexp_bclos(D, BcloTbl, #{}, nil)
            end,
            R1 = case (Q =:= nil orelse Q =:= []) of
                true -> R0;
                false -> xa_air_rt_scan_sexp_bclos(Q, BcloTbl, al_car(R0), al_cdr(R0))
            end,
            lists:reverse(al_cdr(R1))
    end.

%% Results of a fused wave `tasks` (`hfn` or `def` chunk tasks) plus optional runtime preparation task `prep`
%% and deferred type check `chk`. Places `tychk` (and `rtprep` when present) at the head of the task vector so
%% long validation runs overlap from t=0 instead of forming a wave-end straggler. Returns (chunk-results . preparation).
xa_air_m4b_pmap_fused(Tasks, Tag, Chk, Prep) ->
    N = al_len(Tasks),
    case ((Prep =:= nil orelse Prep =:= []) andalso (Chk =:= nil orelse Chk =:= [])) of
        true -> [pmap_vec(
    case (Tag =:= hfn) of
        true -> fun xa_air_m4b_par_fused_hfunc_chunk/1;
        false -> 'xa-air-m4b-par-fused-chunk'
    end,
    Tasks
)];
        false -> case (Prep =:= nil orelse Prep =:= []) of
            true -> Tlist = al_cons(al_cons(tychk, Chk), xa_air_m4b_tag_tasks_loop(Tasks, Tag, al_wrap((N - 1)), nil)),
            Rv = pmap_vec(fun xa_air_m4b_chk_wave_worker/1, xa_air_list_to_vec(Tlist)),
            [xa_air_vec_from_loop(Rv, 1, al_wrap((N + 1)), nil)];
            false -> case (Chk =:= nil orelse Chk =:= []) of
                true -> Tlist_1 = al_cons(al_cons(rtprep, Prep), xa_air_m4b_tag_tasks_loop(Tasks, Tag, al_wrap((N - 1)), nil)),
                Rv_1 = pmap_vec(fun xa_air_m4b_chk_wave_worker/1, xa_air_list_to_vec(Tlist_1)),
                al_cons(xa_air_vec_from_loop(Rv_1, 1, al_wrap((N + 1)), nil), al_at(Rv_1, 0));
                false -> Tlist_2 = [al_cons(tychk, Chk) | al_cons(al_cons(rtprep, Prep), xa_air_m4b_tag_tasks_loop(Tasks, Tag, al_wrap((N - 1)), nil))],
                Rv_2 = pmap_vec(fun xa_air_m4b_chk_wave_worker/1, xa_air_list_to_vec(Tlist_2)),
                al_cons(xa_air_vec_from_loop(Rv_2, 2, al_wrap((N + 2)), nil), al_at(Rv_2, 1))
            end
        end
    end.

%% Tag every task of `tasks[0..i]` with `tag`, preserving order.
xa_air_m4b_tag_tasks_loop(Tasks, Tag, I, Acc) ->
    case (I < 0) of
        true -> Acc;
        false -> xa_air_m4b_tag_tasks_loop(Tasks, Tag, al_wrap((I - 1)), al_cons(al_cons(Tag, al_at(Tasks, I)), Acc))
    end.

%% Execute User chunks, optional Top chunk, and the single full RT worker in ONE `pmap-vec` wave for full-JIT builds,
%% hiding all RT loading, template indexing, and linking completely behind user codegen, then emit the deterministic ELF64.
%% A pending deferred type check `chk` runs at task index 0 so it never becomes a tail straggler after user chunks.
xa_air_m4b_finish_unified_jit(Cmodp, TopFn, UserTasks, TopTask, KUser, IdBase, Chk) ->
    HasTop = (not (TopTask =:= nil orelse TopTask =:= [])),
    RtOff = case al_truthy(HasTop) of
        true -> al_wrap((KUser + 1));
        false -> KUser
    end,
    CmodwRt = xa_air_strip_cmod_worker(Cmodp, xa_cmod_xcmprof(Cmodp)),
    IdRt = (IdBase + ((RtOff + 3) * 10000000)),
    RtTask = ['rt-full' | [IdRt, CmodwRt]],
    TailTasks = case al_truthy(HasTop) of
        true -> [TopTask, RtTask];
        false -> [RtTask]
    end,
    AllList = xa_append_fast(UserTasks, TailTasks),
    ResVec = case (Chk =:= nil orelse Chk =:= []) of
        true -> pmap_vec(fun xa_air_m4b_unified_worker/1, xa_air_list_to_vec(AllList));
        false ->
            Rv = pmap_vec(fun xa_air_m4b_unified_worker/1, xa_air_list_to_vec(al_cons(al_cons(tychk, Chk), AllList))),
            xa_air_vec_from_loop(Rv, 1, al_len(Rv), nil)
    end,
    JitNoteP = xa_air_m4b_jit_note_p(true, Cmodp),
    Sst0 = xa_stream_new(
        case al_truthy(JitNoteP) of
            true -> xa_elf_air_jit_code_off();
            false -> xa_elf_code_off()
        end,
        nil
    ),
    Sst1a = xa_stream_add_ir(xa_air_m4b_trampoline_ir(), 4194304, Sst0),
    Sst1 = xa_stream_add_ir(xa_air_m4b_jit_compat_ir(), 4194304, Sst1a),
    Rpos0 = al_car(Sst1),
    Rpad0 = xa_align32_pad(Rpos0),
    Rpr = xa_par_merge_chunks_range(
        ResVec,
        RtOff,
        al_wrap((RtOff + 1)),
        Cmodp,
        4194304,
        al_wrap((Rpos0 + Rpad0)),
        al_nth(1, Sst1),
        xa_push_nops(Rpad0, al_nth(2, Sst1)),
        xa_cmod_xcmcold(Cmodp),
        xa_cmod_xcmsyms(Cmodp),
        xa_cmod_xcmsymord(Cmodp),
        xa_cmod_xcmstrs(Cmodp),
        xa_cmod_xcmstrord(Cmodp),
        xa_cmod_xcmbigs(Cmodp),
        xa_cmod_xcmbigord(Cmodp),
        xa_cmod_xcmquos(Cmodp),
        xa_cmod_xcmdata(Cmodp),
        true
    ),
    Cmod0d = al_car(Rpr),
    Sst2 = al_cdr(Rpr),
    RtJitCands = al_nth(11, al_at(ResVec, RtOff)),
    BcloRefs = maps:keys(xa_air_rt_bclo_table()),
    RtData0 = xa_air_m4b_rt_data_opts(BcloRefs, nil),
    DefLbls = xa_air_m4b_collect_data_lbls(RtData0, xa_lbl_put("xa_bss_base", true, al_nth(1, Sst2))),
    JitSyms = xa_air_rt_filter_defined_syms(RtJitCands, DefLbls, nil),
    Upos0 = al_car(Sst2),
    Upad0 = xa_align32_pad(Upos0),
    Fpr = xa_par_merge_chunks_range(
        ResVec,
        0,
        KUser,
        Cmod0d,
        4194304,
        al_wrap((Upos0 + Upad0)),
        al_nth(1, Sst2),
        xa_push_nops(Upad0, al_nth(2, Sst2)),
        xa_cmod_xcmcold(Cmod0d),
        xa_cmod_xcmsyms(Cmod0d),
        xa_cmod_xcmsymord(Cmod0d),
        xa_cmod_xcmstrs(Cmod0d),
        xa_cmod_xcmstrord(Cmod0d),
        xa_cmod_xcmbigs(Cmod0d),
        xa_cmod_xcmbigord(Cmod0d),
        xa_cmod_xcmquos(Cmod0d),
        xa_cmod_xcmdata(Cmod0d),
        true
    ),
    TopCres = case al_truthy(HasTop) of
        true -> al_at(ResVec, KUser);
        false -> nil
    end,
    Cmod1a = xa_cmod_upd(al_car(Fpr), ':code', nil),
    Cmod1b = case (TopCres =:= nil orelse TopCres =:= []) of
        true -> Cmod1a;
        false -> xa_air_merge_chunk_cmod(TopCres, Cmod1a)
    end,
    Cmod1 = xa_cmod_upd(Cmod1b, ':id', (IdBase + ((RtOff + 5) * 10000000))),
    Sst3 = al_cdr(Fpr),
    Iq = xa_air_m4b_compile_init_program_qs(Cmod1, TopFn, Sst3),
    Ipr = al_car(Iq),
    Modf = al_car(Ipr),
    Sstf0 = al_cdr(Ipr),
    Sstf = case (TopCres =:= nil orelse TopCres =:= []) of
        true -> Sstf0;
        false -> xa_air_append_chunk_code(TopCres, 4194304, Sstf0)
    end,
    Rtdata = xa_air_m4b_rt_data_opts(BcloRefs, JitSyms),
    Udata = xa_air_m4b_user_data_qs(Modf, al_cdr(Iq)),
    xa_dwarf_finish_elf(
        Modf,
        Sstf,
        Rtdata,
        Udata,
        case al_truthy(JitNoteP) of
            true -> ("M4B_X64_" ++ "JIT_V01");
            false -> nil
        end
    ).

%% Compile already-lowered AIR-H functions in a parallel fused pipeline (LPT chunks + single-wave RT overlap when JIT),
%% overlapping `bclo-tbl`, deferred `chk`, and (at `-O2`) `ipa-hrel` behind user codegen with exact hit recompilation.
xa_air_m4b_finish_hmod_par(Cmod0, TopFn, Prof, Hfuncs, ModData, Chk) ->
    FnLblMap0 = xa_air_build_fn_lbl_map(Cmod0, TopFn),
    Dk0 = xa_air_h2l_build_data_kinds(ModData, #{}),
    Hfuncs0 = case (al_truthy(xa_air_m4b_rmv_any_p(Hfuncs)) andalso
        (not al_truthy(xa_air_m4b_any_raw_mv_p(Hfuncs)))) of
        true -> xa_air_w13b_promote_mod(Hfuncs, Dk0);
        false -> Hfuncs
    end,
    Wcr = xa_air_wproof_certify_fns_opt(Hfuncs0, Dk0),
    DataKinds = al_cdr(Wcr),
    O2P = xa_cmod_o2_p(Cmod0),
    Hjit = xa_air_m4b_hfuncs_jit_p(Hfuncs0),
    CmodDSc = case al_truthy(Hjit) of
        true -> [#{}];
        false -> xa_air_m4b_scan_sexp_bclos(xa_cmod_xcmdata(Cmod0), raw, #{}, nil)
    end,
    CmodQSc = case al_truthy(Hjit) of
        true -> CmodDSc;
        false -> xa_air_m4b_scan_sexp_bclos(xa_cmod_xcmquos(Cmod0), raw, al_car(CmodDSc), al_cdr(CmodDSc))
    end,
    MdRawSc = case (al_truthy(Hjit) orelse (ModData =:= nil orelse ModData =:= [])) of
        true -> CmodQSc;
        false -> xa_air_m4b_scan_sexp_bclos(ModData, raw, al_car(CmodQSc), al_cdr(CmodQSc))
    end,
    PreJitP = case Hjit of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_m4b_any_full_runtime_ref_p(al_cdr(MdRawSc))
    end,
    SpecHrelP = nil,
    KdCtx = case al_truthy(SpecHrelP) of
        true -> xa_air_m4b_kd_scan_only(al_car(Wcr), ModData);
        false -> case al_truthy(O2P) of
            true -> xa_air_opt_kd_collect_seeds(al_car(Wcr), ModData);
            false -> xa_air_m4b_kd_scan_only(al_car(Wcr), ModData)
        end
    end,
    Ptw = case (al_truthy(O2P) andalso (Prof =:= nil orelse Prof =:= [])) of
        true -> xa_air_pwf_ptw_par_prep(al_car(Wcr), DataKinds, ModData, FnLblMap0);
        false -> [al_car(Wcr), nil, nil]
    end,
    RegFns = case al_null(al_nth(2, Ptw)) of
        true -> Hfuncs0;
        false -> xa_append_fast(Hfuncs0, al_nth(2, Ptw))
    end,
    FnLblMap1 = xa_air_reg_lifted_lams_loop(RegFns, FnLblMap0, 0),
    Cmod0b = xa_air_emit_lam_clos(RegFns, FnLblMap1, TopFn, Cmod0),
    FnLblMap = xa_be_x64_fpx_label_map(FnLblMap1),
    DataMap = xa_air_build_data_map_loop(ModData, #{}),
    Cmodp = xa_air_preintern_data_loop(ModData, Cmod0b),
    FSp = xa_air_split_top_fn(al_nth(0, Ptw), TopFn, xa_cmod_xcmfuns(Cmodp), nil, nil),
    LSp = case al_null(al_nth(1, Ptw)) of
        true -> [nil];
        false -> xa_air_split_top_fn(al_nth(1, Ptw), TopFn, xa_cmod_xcmfuns(Cmodp), nil, nil)
    end,
    UHfns = case al_null(al_car(LSp)) of
        true -> al_car(FSp);
        false -> xa_append_fast(al_car(FSp), xa_air_pwf_ptw_tag(al_car(LSp), nil))
    end,
    TopHfns = case al_null(al_cdr(LSp)) of
        true -> al_cdr(FSp);
        false -> xa_append_fast(al_cdr(FSp), xa_air_pwf_ptw_tag(al_cdr(LSp), nil))
    end,
    Cmodw = xa_air_m4b_worker_cmod(Cmodp, Prof),
    Id0 = xa_cmod_xcmid(Cmodp),
    NU = xa_list_len(UHfns),
    Nchunks = xa_air_choose_nchunks(NU, PreJitP),
    UWeighted = case al_truthy(xa_sb_has_p(xa_air_wproof_tbl_key(), DataKinds)) of
        true -> xa_air_weight_hfns_loop(UHfns, nil);
        false -> xa_air_weight_hfns_orig_loop(UHfns, xa_air_hfn_weight_map(Hfuncs0, #{}), nil)
    end,
    UChunks = xa_air_lpt_partition(UWeighted, Nchunks),
    KUser = xa_list_len(UChunks),
    Target = xa_air_ra_target_x64(),
    PtwFacts = case al_null(al_car(LSp)) of
        true -> nil;
        false -> al_cons(xa_be_x64_compute_nogc_fns(al_car(LSp)), xa_be_x64_compute_nhr_fns(al_car(LSp)))
    end,
    Wopts = case al_truthy(PreJitP) of
        true -> [PreJitP, Prof, nil, Target, KdCtx, PtwFacts];
        false -> [PreJitP, Prof, raw, Target, KdCtx, PtwFacts, SpecHrelP]
    end,
    case al_truthy(PreJitP) of
        true ->
            UTasks = xa_air_m4b_mk_hfn_tasks(
                UChunks,
                0,
                Id0,
                Cmodw,
                DataKinds,
                FnLblMap,
                DataMap,
                TopFn,
                Wopts,
                hfn,
                nil
            ),
            TopTask = case (TopHfns =:= nil orelse TopHfns =:= []) of
                true -> nil;
                false -> [hfn | [(Id0 + ((KUser + 1) * 10000000)), TopHfns, Cmodw, DataKinds, FnLblMap, DataMap, TopFn, Wopts]]
            end,
            xa_air_m4b_finish_unified_jit(Cmodp, TopFn, UTasks, TopTask, KUser, Id0, Chk);
        false ->
            UTasks_1 = xa_air_m4b_mk_hfn_tasks(
                UChunks,
                0,
                Id0,
                Cmodw,
                DataKinds,
                FnLblMap,
                DataMap,
                TopFn,
                Wopts,
                nil,
                nil
            ),
            HasTop = (not (TopHfns =:= nil orelse TopHfns =:= [])),
            AllTasks = xa_air_list_to_vec(
                case al_truthy(HasTop) of
                    true ->
                        xa_append_fast(
                            UTasks_1,
                            [[(Id0 + ((KUser + 1) * 10000000)), TopHfns, Cmodw, DataKinds, FnLblMap, DataMap, TopFn, Wopts]]
                        );
                    false -> UTasks_1
                end
            ),
            Wr = xa_air_m4b_pmap_hfn_spec(
                AllTasks,
                Chk,
                case al_truthy(SpecHrelP) of
                    true -> al_cons(al_car(Wcr), ModData);
                    false -> nil
                end,
                KdCtx
            ),
            RawVec = al_nth(0, Wr),
            BcloTbl = al_nth(1, Wr),
            TopRaw = case al_truthy(HasTop) of
                true -> al_at(RawVec, KUser);
                false -> nil
            end,
            Unp0 = xa_air_m4b_unpack_fused_loop(RawVec, 0, KUser, nil, PreJitP, #{}, nil, #{}, nil, 0),
            Unp = case (TopRaw =:= nil orelse TopRaw =:= []) of
                true -> Unp0;
                false ->
                    TUnp = xa_air_m4b_unpack_fused_loop(
                        al_vec([TopRaw]),
                        0,
                        1,
                        nil,
                        al_nth(1, Unp0),
                        #{},
                        nil,
                        #{},
                        nil,
                        al_nth(4, Unp0)
                    ),
                    Tj = al_nth(1, TUnp),
                    Tb = case al_truthy(Tj) of
                        true -> nil;
                        false -> xa_air_m4b_merge_bclos(al_nth(2, TUnp), al_nth(2, Unp0))
                    end,
                    Tr = case al_truthy(Tj) of
                        true -> nil;
                        false -> xa_append_fast(al_nth(3, TUnp), al_nth(3, Unp0))
                    end,
                    [al_nth(0, Unp0), Tj, Tb, Tr, al_nth(4, TUnp)]
            end,
            UserResVec = al_nth(0, Unp),
            TopCres = case (TopRaw =:= nil orelse TopRaw =:= []) of
                true -> nil;
                false -> al_nth(0, TopRaw)
            end,
            JitChunks = al_nth(1, Unp),
            ChunkBclos = case al_truthy(JitChunks) of
                true -> nil;
                false -> xa_air_m4b_filter_bclos(al_nth(2, Unp), BcloTbl, nil)
            end,
            URefs = al_nth(3, Unp),
            QsRoots = xa_air_m4b_qs_roots(al_nth(4, Unp)),
            MdBclos = case (al_truthy(JitChunks) orelse (ModData =:= nil orelse ModData =:= [])) of
                true -> nil;
                false -> lists:reverse(al_cdr(xa_air_rt_scan_sexp_bclos(ModData, BcloTbl, #{}, nil)))
            end,
            CmodBclos = case al_truthy(JitChunks) of
                true -> nil;
                false -> xa_air_m4b_cmod_bclos_tbl(Cmodp, BcloTbl)
            end,
            BcloRefs0 = case al_truthy(JitChunks) of
                true -> nil;
                false -> xa_air_m4b_merge_bclos(ChunkBclos, xa_air_m4b_merge_bclos(MdBclos, CmodBclos))
            end,
            UsesJitP = case JitChunks of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_air_m4b_any_full_runtime_ref_p(BcloRefs0)
            end,
            case ((not al_truthy(PreJitP)) andalso al_truthy(UsesJitP) andalso al_null(xa_cmod_sandbox_p(Cmodp))) of
                true ->
                    WoptsJ = [true, Prof, nil, Target, KdCtx, PtwFacts],
                    UTasksJ = xa_air_m4b_mk_hfn_tasks(
                        UChunks,
                        0,
                        Id0,
                        Cmodw,
                        DataKinds,
                        FnLblMap,
                        DataMap,
                        TopFn,
                        WoptsJ,
                        hfn,
                        nil
                    ),
                    TopTaskJ = case (TopHfns =:= nil orelse TopHfns =:= []) of
                        true -> nil;
                        false -> [hfn | [(Id0 + ((KUser + 1) * 10000000)), TopHfns, Cmodw, DataKinds, FnLblMap, DataMap, TopFn, WoptsJ]]
                    end,
                    xa_air_m4b_finish_unified_jit(Cmodp, TopFn, UTasksJ, TopTaskJ, KUser, Id0, nil);
                false ->
                    JitNoteP = xa_air_m4b_jit_note_p(UsesJitP, Cmodp),
                    CmodRt0 = xa_cmod_upd(Cmodp, ':id', (Id0 + ((KUser + 3) * 10000000))),
                    S2 = xa_air_m4b_stage2_rt_prep_tbl(
                        URefs,
                        CmodRt0,
                        UsesJitP,
                        BcloRefs0,
                        QsRoots,
                        JitNoteP,
                        nil,
                        true,
                        BcloTbl
                    ),
                    Cmod0d = al_nth(0, S2),
                    Sst2 = al_nth(1, S2),
                    BcloRefs = al_nth(2, S2),
                    JitSyms = al_nth(3, S2),
                    Pos0 = al_car(Sst2),
                    Pad0 = case al_truthy(xa_cmod_o2_p(Cmod0d)) of
                        true -> xa_align32_pad(Pos0);
                        false -> 0
                    end,
                    Pos0a = al_wrap((Pos0 + Pad0)),
                    Acc0a = xa_push_nops(Pad0, al_nth(2, Sst2)),
                    Fpr = xa_par_merge_chunks_opts(
                        UserResVec,
                        0,
                        Cmod0d,
                        4194304,
                        Pos0a,
                        al_nth(1, Sst2),
                        Acc0a,
                        xa_cmod_xcmcold(Cmod0d),
                        xa_cmod_xcmsyms(Cmod0d),
                        xa_cmod_xcmsymord(Cmod0d),
                        xa_cmod_xcmstrs(Cmod0d),
                        xa_cmod_xcmstrord(Cmod0d),
                        xa_cmod_xcmbigs(Cmod0d),
                        xa_cmod_xcmbigord(Cmod0d),
                        xa_cmod_xcmquos(Cmod0d),
                        xa_cmod_xcmdata(Cmod0d),
                        true
                    ),
                    Cmod1a = xa_cmod_upd(al_car(Fpr), ':code', nil),
                    Cmod1 = case (TopCres =:= nil orelse TopCres =:= []) of
                        true -> Cmod1a;
                        false -> xa_air_merge_chunk_cmod(TopCres, Cmod1a)
                    end,
                    Sst3 = al_cdr(Fpr),
                    Iq = xa_air_m4b_compile_init_program_qs(Cmod1, TopFn, Sst3),
                    Ipr = al_car(Iq),
                    Modf = al_car(Ipr),
                    Sstf0 = al_cdr(Ipr),
                    Sstf = case (TopCres =:= nil orelse TopCres =:= []) of
                        true -> Sstf0;
                        false -> xa_air_append_chunk_code(TopCres, 4194304, Sstf0)
                    end,
                    BcloRefsF = case al_truthy(UsesJitP) of
                        true -> BcloRefs;
                        false -> xa_air_m4b_merge_bclos(BcloRefs, xa_air_m4b_cmod_bclos_tbl(Modf, BcloTbl))
                    end,
                    Udata = xa_air_m4b_user_data_qs(Modf, al_cdr(Iq)),
                    Rtdata = xa_air_m4b_rt_data_for_live_tbl(BcloRefsF, JitSyms, UsesJitP, Sstf, Udata, BcloTbl),
                    xa_dwarf_finish_elf(
                        Modf,
                        Sstf,
                        Rtdata,
                        Udata,
                        case al_truthy(JitNoteP) of
                            true -> ("M4B_X64_" ++ "JIT_V01");
                            false -> nil
                        end
                    )
            end
    end.

%% The candidates of `cands` the private screen picked (plan count >= 1).
% local
xa_air_m4b_inline_private_cands(Names, Cands, Plan, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> case (maps:get(al_car(Names), Plan, nil) > 0) of
            true -> xa_air_m4b_inline_private_cands(
                al_cdr(Names),
                Cands,
                Plan,
                al_put(Acc, al_car(Names), maps:get(al_car(Names), Cands, nil))
            );
            false -> xa_air_m4b_inline_private_cands(al_cdr(Names), Cands, Plan, Acc)
        end
    end.

%% The private names (plan entry >= 0) among `names`: only those may be dropped once nothing references them.
% local
xa_air_m4b_inline_shakeable(Names, Plan, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> case (maps:get(al_car(Names), Plan, nil) >= 0) of
            true -> xa_air_m4b_inline_shakeable(al_cdr(Names), Plan, al_put(Acc, al_car(Names), true));
            false -> xa_air_m4b_inline_shakeable(al_cdr(Names), Plan, Acc)
        end
    end.

%% True when a block of `bs` from `i` on is a loop header.
% local
xa_air_m4b_blks_loop_p(Bs, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Bs, I)), "loop-header")) of
            true -> true;
            false -> xa_air_m4b_blks_loop_p(Bs, al_wrap((I + 1)), N)
        end
    end.

%% AIR-H instruction count of `fn`, the thin budget's size measure (blocks cost nothing there: the straight-line blocks
%% an inlined site leaves behind are merged or fall through after legalization).
% local
xa_air_m4b_fn_insts(Fn) ->
    Bs = xa_air_fn_blocks(Fn),
    xa_air_opt_h_inline_count_insts_blks(Bs, 0, al_len(Bs), 0).

%% Summed AIR-H instruction count of `fns`.
% local
xa_air_m4b_fns_insts(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false -> xa_air_m4b_fns_insts(al_cdr(Fns), al_wrap((Acc + xa_air_m4b_fn_insts(al_car(Fns)))))
    end.

%% One thin pass over `fns`: rewrite each function whose loop-carrying status equals `loops` with the thin callees `tc`,
%% keeping a rewrite only while the summed instruction growth fits `room`. Returns `(fns room changed)`.
% local
xa_air_m4b_thin_pass(Fns, Tc, Thin, Loops, Room, Changed, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> [lists:reverse(Acc), Room, Changed];
        false ->
            Fn = al_car(Fns),
            Bs = xa_air_fn_blocks(Fn),
            Take = ((Room > 0) andalso (Loops =:= xa_air_m4b_blks_loop_p(Bs, 0, al_len(Bs)))),
            Nf = case al_truthy(Take) of
                true -> al_car(xa_air_m4b_inline_air_fns([Fn], Tc, Thin, nil));
                false -> Fn
            end,
            D = case (Nf =:= Fn) of
                true -> 0;
                false -> al_wrap((xa_air_m4b_fn_insts(Nf) - xa_air_m4b_fn_insts(Fn)))
            end,
            Ok = ((not (Nf =:= Fn)) andalso (D =< Room)),
            xa_air_m4b_thin_pass(
                al_cdr(Fns),
                Tc,
                Thin,
                Loops,
                case al_truthy(Ok) of
                    true -> al_wrap((Room - D));
                    false -> Room
                end,
                case Changed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Ok end,
                al_cons(case al_truthy(Ok) of
                    true -> Nf;
                    false -> Fn
                end, Acc)
            )
    end.

%% Index each function name to its declared AIR return-type list (mirrors `xa-air-opt-h-inline-build-rets-map`).
% local
% !unique: Acc: !map, -> !map
% -spec xa_air_m4b_inl_rets_map(any(), map()) -> map().
xa_air_m4b_inl_rets_map(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            xa_air_m4b_inl_rets_map(al_cdr(Fns), al_put(Acc, xa_air_fn_name(Fn), xa_air_fn_rets(Fn)))
    end.

%% Post-inline fold + single-pred CFG simplification on one changed `-O2` `loop-opt` function.
% local
xa_air_m4b_inl_fold_one(Fn) ->
    F1 = xa_air_opt_h_fn_with_literals(Fn, nil),
    Bs = xa_air_fn_blocks(F1),
    Nb = al_len(Bs),
    case ((Nb =< 1) orelse al_truthy(xa_air_opt_has_handler_p(Bs, 0, Nb))) of
        true -> F1;
        false ->
            Sc = xa_air_opt_l_simp_cfg_core(Bs, Bs, xa_air_fn_blkidx(F1), xa_air_fn_valtbl(F1), nil, nil, true),
            case al_null(al_nth(2, Sc)) of
                true -> F1;
                false -> xa_air_opt_h_fn_with_literals(xa_air_opt_rebuild_fn_bi(F1, al_nth(0, Sc), al_nth(1, Sc)), nil)
            end
    end.

%% Tag each function of `fns` as `(weight . (idx . fn))` for LPT-balanced parallel local inlining.
% local
% -spec xa_air_m4b_inl_weight_idx(any(), integer(), any()) -> any().
xa_air_m4b_inl_weight_idx(Fns, Idx, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            xa_air_m4b_inl_weight_idx(
                al_cdr(Fns),
                al_wrap((Idx + 1)),
                al_cons([xa_air_hfn_weight(Fn) | al_cons(Idx, Fn)], Acc)
            )
    end.

%% Pack LPT buckets of `(idx . fn)` pairs into `pmap-vec` tasks sharing `cand-map`, `fix-m`, and `fold-p`.
% local
xa_air_m4b_inl_mk_tasks(Buckets, CandMap, FixM, FoldP, Acc) ->
    case (Buckets =:= nil orelse Buckets =:= []) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_air_m4b_inl_mk_tasks(
                al_cdr(Buckets),
                CandMap,
                FixM,
                FoldP,
                al_cons([al_car(Buckets), CandMap, FixM, FoldP], Acc)
            )
    end.

%% Worker inner loop running `xa-air-opt-h-inline-fn` and optional inter-pass `-O2` fold on one LPT bucket,
%% returning only `(idx . new-fn)` entries for functions that actually changed (zero transfer for unchanged functions).
% local
xa_air_m4b_inl_chunk_loop(Items, CandMap, FixM, FoldP, Edits) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Edits;
        false ->
            It = al_car(Items),
            Idx = al_car(It),
            Fn = al_cdr(It),
            F1 = xa_air_opt_h_inline_fn(Fn, CandMap, FixM),
            case (F1 =:= Fn) of
                true -> xa_air_m4b_inl_chunk_loop(al_cdr(Items), CandMap, FixM, FoldP, Edits);
                false ->
                    F2 = case (al_truthy(FoldP) andalso al_truthy(xa_air_ipa_loop_opt_p(F1))) of
                        true -> xa_air_m4b_inl_fold_one(F1);
                        false -> F1
                    end,
                    xa_air_m4b_inl_chunk_loop(al_cdr(Items), CandMap, FixM, FoldP, al_cons(al_cons(Idx, F2), Edits))
            end
    end.

%% `pmap-vec` worker for one parallel AIR-H local-inlining LPT bucket.
% local
xa_air_m4b_inl_chunk_worker(Task) ->
    xa_air_m4b_inl_chunk_loop(al_nth(0, Task), al_nth(1, Task), al_nth(2, Task), al_nth(3, Task), nil).

%% Insert one bucket's `(idx . new-fn)` edits into `!map` `emap`.
% local
% !unique: Emap: !map, -> !map
% -spec xa_air_m4b_inl_put_edits(any(), map()) -> map().
xa_air_m4b_inl_put_edits(Edits, Emap) ->
    case (Edits =:= nil orelse Edits =:= []) of
        true -> Emap;
        false ->
            E = al_car(Edits),
            xa_air_m4b_inl_put_edits(al_cdr(Edits), al_put(Emap, al_car(E), al_cdr(E)))
    end.

%% Merge all parallel local-inlining worker edit lists in `rv[i..n)` into one `!map`.
% local
% !unique: Emap: !map, -> !map
% -spec xa_air_m4b_inl_collect_edits(any(), integer(), integer(), map()) -> map().
xa_air_m4b_inl_collect_edits(Rv, I, N, Emap) ->
    case (I >= N) of
        true -> Emap;
        false -> xa_air_m4b_inl_collect_edits(Rv, al_wrap((I + 1)), N, xa_air_m4b_inl_put_edits(al_at(Rv, I), Emap))
    end.

%% Splice changed functions from `emap` back into `fns` in exact module order, keeping `eq` identity on unchanged entries.
% local
% -spec xa_air_m4b_inl_splice(any(), integer(), any(), any()) -> any().
xa_air_m4b_inl_splice(Fns, Idx, Emap, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Hit = maps:get(Idx, Emap, nil),
            xa_air_m4b_inl_splice(
                al_cdr(Fns),
                al_wrap((Idx + 1)),
                Emap,
                al_cons(case (Hit =:= nil orelse Hit =:= []) of
                    true -> al_car(Fns);
                    false -> Hit
                end, Acc)
            )
    end.

%% Parallel bit-identical round of `xa-air-opt-h-inline-local-fns` (fusing `inline-fn` and inter-pass `-O2` fold).
% local
% -spec xa_air_m4b_inl_pass_loop(any(), any(), any(), any(), integer()) -> any().
xa_air_m4b_inl_pass_loop(Funcs, DataKinds, RetsMap, CandMap, Rem) ->
    case ((Rem =< 0) orelse (al_len(CandMap) =:= 0)) of
        true -> Funcs;
        false ->
            DevirtFns = xa_air_opt_par_tc_devirt_fns(Funcs, Funcs, CandMap),
            CandMap2 = case (DevirtFns =:= Funcs) of
                true -> CandMap;
                false -> xa_air_opt_h_inline_update_cands(Funcs, DevirtFns, DataKinds, RetsMap, CandMap)
            end,
            FixM = case al_truthy(xa_air_opt_h_mv_cands_p(maps:keys(CandMap2), CandMap2)) of
                true -> xa_air_opt_h_fn_slot_fix_build(xa_air_opt_h_filter_mv_fns(DevirtFns, nil));
                false -> #{}
            end,
            FoldP = (Rem > 1),
            Bks = xa_air_lpt_partition(xa_air_m4b_inl_weight_idx(DevirtFns, 0, nil), 16),
            Rv = pmap_vec(
                fun xa_air_m4b_inl_chunk_worker/1,
                xa_air_m4b_inl_mk_tasks(Bks, CandMap2, FixM, FoldP, nil)
            ),
            Emap = xa_air_m4b_inl_collect_edits(Rv, 0, al_len(Rv), #{}),
            case (al_len(Emap) =:= 0) of
                true -> DevirtFns;
                false ->
                    Pass1b = xa_air_m4b_inl_splice(DevirtFns, 0, Emap, nil),
                    case (not al_truthy(FoldP)) of
                        true -> Pass1b;
                        false ->
                            CandNext = xa_air_opt_h_inline_update_cands(DevirtFns, Pass1b, DataKinds, RetsMap, CandMap2),
                            xa_air_m4b_inl_pass_loop(Pass1b, DataKinds, RetsMap, CandNext, al_wrap((Rem - 1)))
                    end
            end
    end.

%% Split `funcs` into `k` contiguous chunks of size `q` (+1 for the first `r`) for parallel candidate screening.
% local
% -spec xa_air_m4b_inl_cands_tasks(any(), integer(), integer(), integer(), integer(), any(), any(), any()) -> any().
xa_air_m4b_inl_cands_tasks(Funcs, I, K, Q, R, DataKinds, RetsMap, Acc) ->
    case (I >= K) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Sz = case (I < R) of
                true -> al_wrap((Q + 1));
                false -> Q
            end,
            Pr = xa_take_drop(Funcs, Sz, nil),
            xa_air_m4b_inl_cands_tasks(
                al_cdr(Pr),
                al_wrap((I + 1)),
                K,
                Q,
                R,
                DataKinds,
                RetsMap,
                al_cons([al_car(Pr), DataKinds, RetsMap], Acc)
            )
    end.

%% `pmap-vec` worker returning only the eligible `(name . fn)` pairs for one candidate-screening slice.
% local
xa_air_m4b_inl_cands_worker(Task) ->
    Cm = xa_air_opt_h_inline_build_cands_loop(al_nth(0, Task), al_nth(1, Task), al_nth(2, Task), #{}),
    xa_air_m4b_inl_map_to_pairs(maps:keys(Cm), Cm, nil).

%% Convert a small map `m` into `(key . val)` pairs for lightweight `pmap-vec` return.
% local
xa_air_m4b_inl_map_to_pairs(Ks, M, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xa_air_m4b_inl_map_to_pairs(
                al_cdr(Ks),
                M,
                al_cons(al_cons(al_car(Ks), maps:get(al_car(Ks), M, nil)), Acc)
            )
    end.

%% Merge worker candidate pair lists `rv[i..n)` into one `!map`.
% local
% !unique: Acc: !map, -> !map
% -spec xa_air_m4b_inl_merge_cands(any(), integer(), integer(), map()) -> map().
xa_air_m4b_inl_merge_cands(Rv, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> xa_air_m4b_inl_merge_cands(Rv, al_wrap((I + 1)), N, xa_air_m4b_inl_put_edits(al_at(Rv, I), Acc))
    end.

%% Parallel bit-identical twin of `xa-air-opt-h-inline-local-fns` for large M4b modules (`>= 64` functions).
% local
xa_air_m4b_inline_local_par(Funcs, DataKinds) ->
    N = xa_list_len(Funcs),
    case (N < 64) of
        true -> xa_air_opt_h_inline_local_fns(Funcs, DataKinds);
        false ->
            RetsMap = xa_air_m4b_inl_rets_map(Funcs, #{}),
            CandMap = case (N < 256) of
                true -> xa_air_opt_h_inline_build_cands_loop(Funcs, DataKinds, RetsMap, #{});
                false ->
                    K = 8,
                    Q = al_wrap(al_div(N, K)),
                    R = al_wrap((N - al_wrap((Q * K)))),
                    Rv = pmap_vec(
                        fun xa_air_m4b_inl_cands_worker/1,
                        xa_air_m4b_inl_cands_tasks(Funcs, 0, K, Q, R, DataKinds, RetsMap, nil)
                    ),
                    xa_air_m4b_inl_merge_cands(Rv, 0, al_len(Rv), #{})
            end,
            xa_air_m4b_inl_pass_loop(
                Funcs,
                DataKinds,
                RetsMap,
                CandMap,
                case al_truthy(xa_air_opt_par_any_loop_opt_p(Funcs)) of
                    true -> 4;
                    false -> 2
                end
            )
    end.

%% Worker rewriting one bucket of `(idx . fn)` pairs with `xa-air-m4b-inline-air-one`, returning only changed entries.
% local
xa_air_m4b_air_inl_chunk_loop(Items, Cands, Thin, Edits) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Edits;
        false ->
            It = al_car(Items),
            Fn = al_cdr(It),
            Nf = xa_air_m4b_inline_air_one(Fn, Cands, Thin),
            xa_air_m4b_air_inl_chunk_loop(
                al_cdr(Items),
                Cands,
                Thin,
                case (Nf =:= Fn) of
                    true -> Edits;
                    false -> al_cons(al_cons(al_car(It), Nf), Edits)
                end
            )
    end.

%% `pmap-vec` worker for parallel `xa-air-m4b-inline-air-fns`.
% local
xa_air_m4b_air_inl_worker(Task) ->
    xa_air_m4b_air_inl_chunk_loop(al_nth(0, Task), al_nth(1, Task), al_nth(2, Task), nil).

%% Pack LPT buckets for `xa-air-m4b-air-inl-worker`.
% local
xa_air_m4b_air_inl_tasks(Buckets, Cands, Thin, Acc) ->
    case (Buckets =:= nil orelse Buckets =:= []) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> xa_air_m4b_air_inl_tasks(al_cdr(Buckets), Cands, Thin, al_cons([al_car(Buckets), Cands, Thin], Acc))
    end.

%% Parallel bit-identical twin of `xa-air-m4b-inline-air-fns`, returning `fns` unchanged when no site matched.
% local
xa_air_m4b_inline_air_fns_par(Fns, Cands, Thin) ->
    case (xa_list_len(Fns) < 64) of
        true -> xa_air_m4b_inline_air_fns(Fns, Cands, Thin, nil);
        false ->
            Bks = xa_air_lpt_partition(xa_air_m4b_inl_weight_idx(Fns, 0, nil), 16),
            Rv = pmap_vec(fun xa_air_m4b_air_inl_worker/1, xa_air_m4b_air_inl_tasks(Bks, Cands, Thin, nil)),
            Emap = xa_air_m4b_inl_collect_edits(Rv, 0, al_len(Rv), #{}),
            case (al_len(Emap) =:= 0) of
                true -> Fns;
                false -> xa_air_m4b_inl_splice(Fns, 0, Emap, nil)
            end
    end.

%% Deterministic greedy thin-phase selector over precomputed per-function rewrites `emap`, preserving exact `room` order.
% local
% -spec xa_air_m4b_thin_pick(any(), integer(), any(), any(), integer(), any(), any()) -> any().
xa_air_m4b_thin_pick(Fns, Idx, Emap, Loops, Room, Changed, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> [lists:reverse(Acc), Room, Changed];
        false ->
            Fn = al_car(Fns),
            Nf = case (Room > 0) of
                true -> maps:get(Idx, Emap, nil);
                false -> nil
            end,
            Bs = case (Nf =:= nil orelse Nf =:= []) of
                true -> nil;
                false -> xa_air_fn_blocks(Fn)
            end,
            Take = ((not (Nf =:= nil orelse Nf =:= [])) andalso
                (Loops =:= xa_air_m4b_blks_loop_p(Bs, 0, al_len(Bs)))),
            D = case al_truthy(Take) of
                true -> al_wrap((xa_air_m4b_fn_insts(Nf) - xa_air_m4b_fn_insts(Fn)));
                false -> 0
            end,
            Ok = case al_truthy(Take) of true -> (D =< Room); false -> nil end,
            xa_air_m4b_thin_pick(
                al_cdr(Fns),
                al_wrap((Idx + 1)),
                Emap,
                Loops,
                case al_truthy(Ok) of
                    true -> al_wrap((Room - D));
                    false -> Room
                end,
                case Changed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Ok end,
                al_cons(case al_truthy(Ok) of
                    true -> Nf;
                    false -> Fn
                end, Acc)
            )
    end.

%% Thin phase: inline the thin callees `tc` (thin set `thin`) outside cold blocks, loop-carrying functions first, while the
%% summed AIR-H instruction growth stays within 6% of the module's instructions plus the runtime estimate (thin sites
%% mostly fold away: each replaces a call, and with it the boxes of its `f64` arguments and result). Returns the
%% rewritten functions, or nil when nothing changed.
% local
xa_air_m4b_inline_thin_phase(Fns, Tc, Thin, RtEst) ->
    case (al_len(Tc) =:= 0) of
        true -> nil;
        false ->
            Room = al_wrap(al_div(al_wrap((6 * al_wrap((xa_air_m4b_fns_insts(Fns, 0) + RtEst)))), 100)),
            case (Room =< 0) of
                true -> nil;
                false -> case (xa_list_len(Fns) < 64) of
                    true -> P1 = xa_air_m4b_thin_pass(Fns, Tc, Thin, true, Room, nil, nil),
                    P2 = xa_air_m4b_thin_pass(al_nth(0, P1), Tc, Thin, nil, al_nth(1, P1), al_nth(2, P1), nil),
                    case al_truthy(al_nth(2, P2)) of
                        true -> al_nth(0, P2);
                        false -> nil
                    end;
                    false -> Bks = xa_air_lpt_partition(xa_air_m4b_inl_weight_idx(Fns, 0, nil), 16),
                    Rv = pmap_vec(fun xa_air_m4b_air_inl_worker/1, xa_air_m4b_air_inl_tasks(Bks, Tc, Thin, nil)),
                    Emap = xa_air_m4b_inl_collect_edits(Rv, 0, al_len(Rv), #{}),
                    case (al_len(Emap) =:= 0) of
                        true -> nil;
                        false ->
                            P1_1 = xa_air_m4b_thin_pick(Fns, 0, Emap, true, Room, nil, nil),
                            P2_1 = xa_air_m4b_thin_pick(al_nth(0, P1_1), 0, Emap, nil, al_nth(1, P1_1), al_nth(2, P1_1), nil),
                            case al_truthy(al_nth(2, P2_1)) of
                                true -> al_nth(0, P2_1);
                                false -> nil
                            end
                    end
                end
            end
    end.

%% Pre-plist stages of `xa-air-opt-h-inline-m4b-fns` using parallel local inlining: everything through `mv-stamp`,
%% stopping before `xa-air-ipa-plist-mod` (which only stamps `(kind list)` facts and never changes AIR instruction count).
% local
xa_air_m4b_opt_h_pre_plist(Funcs, DataKinds) ->
    Pre = xa_air_ipa_spec_hof(xa_air_sroa_clo_fns(xa_air_opt_h_known_clo_local(Funcs), DataKinds), DataKinds),
    Loc = xa_air_m4b_inline_local_par(Pre, DataKinds),
    xa_air_opt_h_mv_stamp_fns_dk(
        xa_air_w13b_promote_mod(
            xa_air_ipa_ret_sroa(
                xa_air_opt_h_inline_leaf_loops_fns(xa_air_ipa_spec_fixnum(Loc), DataKinds),
                DataKinds
            ),
            DataKinds
        ),
        DataKinds
    ).

%% Rewrite `fns` with the private candidates `pc` (at most 3 sites per caller), drop unreferenced `shk` names, and run
%% the generic AIR-H inliner up through `mv-stamp` (deferring count-invariant `xa-air-ipa-plist-mod` to the winning branch).
% local
xa_air_m4b_inline_apply_pre_plist(Cmod, Fns, Pc, Shk, Kinds) ->
    Rw = case (al_len(Pc) =:= 0) of
        true -> Fns;
        false -> xa_air_m4b_inline_air_fns_par(Fns, Pc, #{})
    end,
    Shaken = xa_air_m4b_inline_shake_fns(Rw, Shk, xa_air_m4b_inline_live_fns(Rw, Shk, #{}), #{}, nil),
    al_cons(xa_cmod_upd(
    Cmod,
    ':funord',
    xa_air_m4b_inline_keep_ord(xa_cmod_xcmfunord(Cmod), al_cdr(Shaken), nil)
), xa_air_m4b_opt_h_pre_plist(al_car(Shaken), Kinds)).

%% Inline the candidates of `ct` `(cands . thin)` into `fns`: budgeted thin phase first, then private picks under the
%% exact 1% AIR-H size guard; `xa-air-ipa-plist-mod` (which only stamps `(kind list)` facts and never alters instruction
%% counts) runs once on the winning branch instead of redundantly on a rejected private-pick attempt. Returns `(cmod . fns)`.
% local
xa_air_m4b_inline_phases(Cmod, Fns, Ct, Plan, Kinds) ->
    Cands = al_car(Ct),
    Thin = al_cdr(Ct),
    RtEst = case al_truthy(xa_air_m4b_hfuncs_jit_p(Fns)) of
        true -> 18000;
        false -> 6000
    end,
    FnsT = xa_air_m4b_inline_thin_phase(
        Fns,
        xa_air_m4b_inline_sub_map(maps:keys(Cands), Cands, Thin, #{}),
        Thin,
        RtEst
    ),
    ThinOk = (not (FnsT =:= nil orelse FnsT =:= [])),
    Fns1 = case al_truthy(ThinOk) of
        true -> FnsT;
        false -> Fns
    end,
    Pc = xa_air_m4b_inline_private_cands(maps:keys(Cands), Cands, Plan, #{}),
    Tshk = case al_truthy(ThinOk) of
        true -> xa_air_m4b_inline_shakeable(maps:keys(Thin), Plan, #{});
        false -> #{}
    end,
    Shk = xa_air_m4b_inline_shakeable(maps:keys(Pc), Plan, Tshk),
    Base = xa_air_m4b_count_fns_insts(Fns1, 0),
    R = case (al_len(Pc) =:= 0) of
        true -> nil;
        false -> xa_air_m4b_inline_apply_pre_plist(Cmod, Fns1, Pc, Shk, Kinds)
    end,
    Delta = case (R =:= nil orelse R =:= []) of
        true -> 0;
        false -> al_wrap((xa_air_m4b_count_fns_insts(al_cdr(R), 0) - Base))
    end,
    Win = case ((not (R =:= nil orelse R =:= [])) andalso
        ((Delta =< 0) orelse ((Delta * 100) =< al_wrap((Base + RtEst))))) of
        true -> R;
        false -> case al_truthy(ThinOk) of
            true -> xa_air_m4b_inline_apply_pre_plist(Cmod, FnsT, #{}, Tshk, Kinds);
            false -> al_cons(Cmod, xa_air_m4b_opt_h_pre_plist(Fns, Kinds))
        end
    end,
    al_cons(al_car(Win), xa_air_ipa_plist_mod(al_cdr(Win), Kinds)).

%% Single-pass `-O2` inlining driver: lowers once, applies AIR-H private inlining + 1% AIR-H size guard, and compiles once
%% (a pending deferred type check `chk` rides zero-copy at index 0 of the parallel codegen wave, else runs before sequential codegen).
xa_air_m4b_o2_inline_single_pass(Cmod, Plan0, Chk) ->
    TopFn = xa_air_pick_top_fn(xa_cmod_xcmfuns(Cmod), 0),
    Pk = xa_air_m4b_o2_inline_pick(Cmod, Plan0, TopFn),
    FinalCmod = al_nth(0, Pk),
    FinalFns = al_nth(1, Pk),
    Data = al_nth(2, Pk),
    case (xa_list_len(FinalFns) >= 64) of
        true -> xa_air_m4b_finish_hmod_par(FinalCmod, TopFn, nil, FinalFns, Data, Chk);
        false ->
            xa_air_m4b_finish_hmod_chk(
                FinalCmod,
                TopFn,
                nil,
                nil,
                true,
                xa_air_mk_mod("module", Data, FinalFns, ["target-independent"]),
                nil,
                Chk
            )
    end.

%% Lower once and apply the `-O2` inline plan, returning `(cmod fns data)`; shared by the stock and checked builds so
%% both inline identically. The plan gains the raw worker of each dual-entry candidate (xa-air-m4b-inline-plan-duals).
xa_air_m4b_o2_inline_pick(Cmod, Plan0, TopFn) ->
    Sr = xa_air_l_scan_cmod(Cmod, TopFn, nil),
    Sigs = case al_truthy(xa_air_err_p(Sr)) of
        true -> error(al_cdr(Sr));
        false -> al_nth(0, al_cdr(Sr))
    end,
    Plan = xa_air_m4b_inline_plan_duals(maps:keys(Plan0), Sigs, Plan0),
    Defs = al_nth(1, al_cdr(Sr)),
    PureClo = xa_air_l_cmod_pure_clo_p(Cmod, true),
    Hd = xa_air_m4b_lower_defs_par(Defs, Sigs, TopFn, PureClo),
    Fns = xa_air_l_tag_mod_locals(al_car(Hd), Cmod, TopFn, nil),
    Data = al_cdr(Hd),
    Kinds = xa_air_opt_h_inline_build_data_kinds(Data, #{}),
    Ct = xa_air_m4b_inline_final_cands(
        xa_air_m4b_inline_air_candidates(Fns, Plan, Sigs, Kinds, xa_air_l_build_fn_map(Fns, #{}), #{}),
        Plan
    ),
    Picked = case (al_len(al_car(Ct)) =:= 0) of
        true -> al_cons(Cmod, xa_air_ipa_plist_mod(xa_air_m4b_opt_h_pre_plist(Fns, Kinds), Kinds));
        false -> xa_air_m4b_inline_phases(Cmod, Fns, Ct, Plan, Kinds)
    end,
    [al_car(Picked), al_cdr(Picked), Data].

%% Back end of `xa-compile-air-m4b-elf-full-prof` on an already prepared module `cmod0` (the warm compile daemon prepares
%% it with a per-request `--no-typecheck`), returning the packed ELF64; `prof` enables per-function profiler fids.
%% Uses single-pass AIR-H inlining + parallel fused codegen at `-O2` when private inline candidates exist.
% !caps: (!jit !try)
xa_compile_air_m4b_cmod_elf(Cmod, Prof) ->
    xa_compile_air_m4b_cmod_elf_chk(Cmod, Prof, nil).

%% Single-pass `-O1` optimizer driver: lowers once, applies bounded tiny leaf `def-` inlining and closed-world in-place
%% `_rmv` unboxing + `raw-mv` promotion, and compiles once (parallel LPT codegen for >= 64 functions, overlapped small path below).
xa_air_m4b_o1_opt_single_pass(Cmod, Plan0, Chk) ->
    TopFn = xa_air_pick_top_fn(xa_cmod_xcmfuns(Cmod), 0),
    Pk = xa_air_m4b_o1_opt_pick(Cmod, Plan0, TopFn),
    FinalCmod = al_nth(0, Pk),
    FinalFns = al_nth(1, Pk),
    Data = al_nth(2, Pk),
    case (xa_list_len(FinalFns) >= 64) of
        true -> xa_air_m4b_finish_hmod_par(FinalCmod, TopFn, nil, FinalFns, Data, Chk);
        false ->
            xa_air_m4b_finish_hmod_chk(
                FinalCmod,
                TopFn,
                nil,
                nil,
                true,
                xa_air_mk_mod("module", Data, FinalFns, ["target-independent"]),
                nil,
                Chk
            )
    end.

%% Lower once and apply `-O1` strictly trap-free tiny leaf inlining (without shaking helpers or cloning generic local
%% wrappers) plus closed-world in-place `_rmv` `f64` slot unboxing and `raw-mv` promotion. Returns `(cmod fns data)`.
xa_air_m4b_o1_opt_pick(Cmod, Plan0, TopFn) ->
    Sr = xa_air_l_scan_cmod(Cmod, TopFn, nil),
    Sigs = case al_truthy(xa_air_err_p(Sr)) of
        true -> error(al_cdr(Sr));
        false -> al_nth(0, al_cdr(Sr))
    end,
    Plan = case (al_len(Plan0) =:= 0) of
        true -> Plan0;
        false -> xa_air_m4b_inline_plan_duals(maps:keys(Plan0), Sigs, Plan0)
    end,
    Defs = al_nth(1, al_cdr(Sr)),
    PureClo = xa_air_l_cmod_pure_clo_p(Cmod, true),
    Hd = xa_air_m4b_lower_defs_par(Defs, Sigs, TopFn, PureClo),
    Fns0 = xa_air_l_tag_mod_locals(al_car(Hd), Cmod, TopFn, nil),
    Data = al_cdr(Hd),
    Kinds = xa_air_opt_h_inline_build_data_kinds(Data, #{}),
    Cands0 = case (al_len(Plan) =:= 0) of
        true -> #{};
        false -> xa_air_m4b_inline_air_candidates(Fns0, Plan, Sigs, Kinds, xa_air_l_build_fn_map(Fns0, #{}), #{})
    end,
    Cp = case (al_len(Cands0) =:= 0) of
        true -> al_cons(#{}, #{});
        false -> xa_air_m4b_o1_leaf_cands(maps:keys(Cands0), Cands0, Plan, #{}, #{})
    end,
    Cands = al_car(Cp),
    Micro = al_cdr(Cp),
    Fns1 = case (al_len(Cands) =:= 0) of
        true -> Fns0;
        false ->
            Thin = xa_air_m4b_name_set(maps:keys(Cands), #{}),
            Room = al_wrap(al_div(al_wrap((15 * al_wrap((xa_air_m4b_fns_insts(Fns0, 0) + 200)))), 1000)),
            P1 = xa_air_m4b_thin_pass(Fns0, Cands, Thin, true, Room, nil, nil),
            P2 = case (al_len(Micro) =:= 0) of
                true -> P1;
                false ->
                    xa_air_m4b_thin_pass(
                        al_nth(0, P1),
                        Micro,
                        xa_air_m4b_name_set(maps:keys(Micro), #{}),
                        nil,
                        al_nth(1, P1),
                        al_nth(2, P1),
                        nil
                    )
            end,
            case al_truthy(al_nth(2, P2)) of
                true -> xa_air_m4b_f64_clean_changed(Fns0, al_nth(0, P2), Kinds, nil);
                false -> Fns0
            end
    end,
    Fns1b = case (xa_list_len(Fns1) < 64) of
        true -> xa_air_opt_h_inline_local_fns(Fns1, al_put(Kinds, 'keep-frames', true));
        false -> Fns1
    end,
    Fns2 = xa_air_ipa_plist_mod(xa_air_m4b_o1_unbox_rmv_fns(Fns1b, Kinds), Kinds),
    [Cmod, Fns2, Data].

%% `xa-compile-air-m4b-cmod-elf` with a pending deferred frontend type check `chk` (or `nil`), which runs as a task of
%% the parallel codegen wave, or before codegen on the sequential paths. A `--caps` build inlines like any other: the
%% frontend has already checked the whole program against its grant, and every inlinee is capability-free
%% (xa-air-m4b-inline-capfree-p); only the sandbox (whose step budget counts calls) keeps its calls.
% !caps: (!jit !try)
xa_compile_air_m4b_cmod_elf_chk(Cmod, Prof, Chk) ->
    O2 = xa_cmod_o2_p(Cmod),
    CanOpt = ((not al_truthy(xa_cmod_sandbox_p(Cmod))) andalso
        (not al_truthy(xa_air_m4b_no_inline_p(Cmod, Prof)))),
    NF0 = al_wrap((xa_list_len(xa_cmod_xcmfunord(Cmod)) + xa_list_len(xa_cmod_xcmtops(Cmod)))),
    O1SmallP = case (not al_truthy(O2)) of
        true ->
            case al_truthy(CanOpt) of
                true ->
                    ((NF0 < 64) andalso (not al_truthy(xa_air_m4b_pre_jit_p(Cmod))));
                false -> nil
            end;
        false -> nil
    end,
    Plan = case (al_truthy(O2) andalso al_truthy(CanOpt)) of
        true -> xa_air_m4b_inline_plan(Cmod);
        false -> case al_truthy(O1SmallP) of
            true -> xa_air_m4b_o1_inline_plan(Cmod);
            false -> #{}
        end
    end,
    case (al_truthy(O2) andalso (al_len(Plan) > 0)) of
        true -> xa_air_m4b_o2_inline_single_pass(Cmod, Plan, Chk);
        false -> case (al_truthy(O1SmallP) andalso
            ((al_len(Plan) > 0) orelse al_truthy(xa_air_m4b_o1_has_rmv_p(Cmod)))) of
            true -> xa_air_m4b_o1_opt_single_pass(Cmod, Plan, Chk);
            false -> xa_compile_air_m4b_cmod_elf_plan(Cmod, Prof, Chk)
        end
    end.

%% Emit the M4b pipeline using LPT-balanced parallel fused chunks and single-wave RT overlap when JIT is detected; a
%% pending deferred type check `chk` rides at index 0 of the codegen wave, else runs before sequential codegen. Only
%% the sandbox selects the sequential uninlined path; a `--caps` grant changes no code generation.
% !caps: (!jit !try)
xa_compile_air_m4b_cmod_elf_plan(Cmod0, Prof, Chk) ->
    TopFn = xa_air_pick_top_fn(xa_cmod_xcmfuns(Cmod0), 0),
    NF0 = al_wrap((xa_list_len(xa_cmod_xcmfunord(Cmod0)) + xa_list_len(xa_cmod_xcmtops(Cmod0)))),
    Sb = xa_cmod_sandbox_p(Cmod0),
    NoInl = xa_air_m4b_no_inline_p(Cmod0, Prof),
    InlineP = case al_truthy(xa_cmod_o2_p(Cmod0)) of
        true ->
            ((NoInl =:= nil orelse NoInl =:= []) andalso (Sb =:= nil orelse Sb =:= []));
        false -> nil
    end,
    WpP = case (Sb =:= nil orelse Sb =:= []) of
        true ->
            case (NF0 >= 64) of
                true ->
                    case xa_air_wproof_module_proposals_p(Cmod0) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(xa_cmod_o2_p(Cmod0)) of
                                true ->
                                    case (Prof =:= nil orelse Prof =:= []) of
                                        true ->
                                            case (NF0 =< 2048) of true -> xa_air_pwf_utbl_pvec_p(xa_cmod_utbl(Cmod0)); false -> nil end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end,
    ParFusedP = ((Sb =:= nil orelse Sb =:= []) andalso (NF0 >= 64) andalso (WpP =:= nil orelse WpP =:= [])),
    case al_truthy(ParFusedP) of
        true -> Sr = xa_air_l_scan_cmod(Cmod0, TopFn, nil),
        FnLblMap0 = xa_be_x64_fpx_label_map(xa_air_add_scan_def_lbls(Sr, xa_air_build_fn_lbl_map(Cmod0, TopFn))),
        case al_truthy(xa_air_err_p(Sr)) of
            true -> error(al_cdr(Sr));
            false ->
                FnSigs = al_nth(0, al_cdr(Sr)),
                DSp = xa_air_split_top_defs(al_nth(1, al_cdr(Sr)), TopFn, nil, nil),
                Defs = al_car(DSp),
                TopDefs = al_cdr(DSp),
                PreJitP = xa_air_m4b_pre_jit_p(Cmod0),
                Cmodp = xa_par_preintern_loop(
                    xa_cmod_xcmtops(Cmod0),
                    xa_par_preintern_defuns(xa_cmod_xcmfunord(Cmod0), Cmod0)
                ),
                Cmodw = xa_air_m4b_worker_cmod(Cmodp, Prof),
                Id0 = xa_cmod_xcmid(Cmodp),
                BcloArg = case al_truthy(PreJitP) of
                    true -> nil;
                    false -> raw
                end,
                Target = xa_air_ra_target_x64(),
                PureClo = xa_air_l_cmod_pure_clo_p(Cmod0, true),
                Nchunks = xa_air_choose_nchunks(xa_list_len(Defs), PreJitP),
                O1ParP = ((not al_truthy(xa_cmod_o2_p(Cmod0))) andalso
                    (Sb =:= nil orelse Sb =:= []) andalso
                    (NoInl =:= nil orelse NoInl =:= []) andalso
                    (not al_truthy(PreJitP))),
                O1Prep = case al_truthy(O1ParP) of
                    true -> xa_air_m4b_o1_par_prep(Cmod0, FnSigs, Defs, TopDefs, TopFn, PureClo, Nchunks);
                    false -> nil
                end,
                UChunks = case (O1Prep =:= nil orelse O1Prep =:= []) of
                    true -> xa_air_lpt_partition(xa_air_weight_defs_loop(Defs, nil), Nchunks);
                    false -> al_nth(0, O1Prep)
                end,
                HasRc = case (not (O1Prep =:= nil orelse O1Prep =:= [])) of true -> al_nth(1, O1Prep); false -> nil end,
                O1StdCtx = case ((not (O1Prep =:= nil orelse O1Prep =:= [])) andalso (al_len(al_nth(2, O1Prep)) > 0)) of
                    true -> [al_nth(2, O1Prep), al_nth(3, O1Prep), al_nth(4, O1Prep), nil, nil];
                    false -> nil
                end,
                O1RmvCtx = case al_truthy(HasRc) of
                    true -> [al_nth(2, O1Prep), al_nth(3, O1Prep), al_nth(4, O1Prep), true, al_nth(5, O1Prep)];
                    false -> nil
                end,
                Wopts = case (O1StdCtx =:= nil orelse O1StdCtx =:= []) of
                    true -> [PreJitP, Prof, InlineP, PureClo, BcloArg, Target];
                    false -> [PreJitP, Prof, InlineP, PureClo, BcloArg, Target, O1StdCtx]
                end,
                WoptsRc = case (O1RmvCtx =:= nil orelse O1RmvCtx =:= []) of
                    true -> Wopts;
                    false -> [PreJitP, Prof, InlineP, PureClo, BcloArg, Target, O1RmvCtx]
                end,
                KUser = xa_list_len(UChunks),
                case al_truthy(PreJitP) of
                    true ->
                        UTasks = xa_air_m4b_mk_def_tasks(UChunks, 0, Id0, Cmodw, FnSigs, FnLblMap0, TopFn, Wopts, def, nil),
                        TopTask = case (TopDefs =:= nil orelse TopDefs =:= []) of
                            true -> nil;
                            false ->
                                [def | [
    KUser,
    (Id0 + ((KUser + 1) * 10000000)),
    ((KUser + 1) * 1000000),
    TopDefs,
    Cmodw,
    FnSigs,
    FnLblMap0,
    TopFn,
    Wopts
]]
                        end,
                        xa_air_m4b_finish_unified_jit(Cmodp, TopFn, UTasks, TopTask, KUser, Id0, Chk);
                    false ->
                        UTasks_1 = case al_truthy(HasRc) of
                            true -> al_cons([0, (Id0 + 10000000), 1000000, al_car(UChunks), Cmodw, FnSigs, FnLblMap0, TopFn, WoptsRc], xa_air_m4b_mk_def_tasks(al_cdr(UChunks), 1, Id0, Cmodw, FnSigs, FnLblMap0, TopFn, Wopts, nil, nil));
                            false -> xa_air_m4b_mk_def_tasks(UChunks, 0, Id0, Cmodw, FnSigs, FnLblMap0, TopFn, Wopts, nil, nil)
                        end,
                        HasTop = (not (TopDefs =:= nil orelse TopDefs =:= [])),
                        AllTasks = xa_air_list_to_vec(
                            case al_truthy(HasTop) of
                                true ->
                                    xa_append_fast(
                                        UTasks_1,
                                        [
                                            [
                                                KUser,
                                                (Id0 + ((KUser + 1) * 10000000)),
                                                ((KUser + 1) * 1000000),
                                                TopDefs,
                                                Cmodw,
                                                FnSigs,
                                                FnLblMap0,
                                                TopFn,
                                                Wopts
                                            ]
                                        ]
                                    );
                                false -> UTasks_1
                            end
                        ),
                        Wave = xa_air_m4b_pmap_def_bclo(AllTasks, Chk),
                        RawVec = al_car(Wave),
                        BcloTbl = al_cdr(Wave),
                        TopRaw = case al_truthy(HasTop) of
                            true -> al_at(RawVec, KUser);
                            false -> nil
                        end,
                        Unp0 = xa_air_m4b_unpack_fused_loop(RawVec, 0, KUser, nil, PreJitP, #{}, nil, #{}, nil, 0),
                        Unp = case (TopRaw =:= nil orelse TopRaw =:= []) of
                            true -> Unp0;
                            false ->
                                TUnp = xa_air_m4b_unpack_fused_loop(
                                    al_vec([TopRaw]),
                                    0,
                                    1,
                                    nil,
                                    al_nth(1, Unp0),
                                    #{},
                                    nil,
                                    #{},
                                    nil,
                                    al_nth(4, Unp0)
                                ),
                                Tj = al_nth(1, TUnp),
                                Tb = case al_truthy(Tj) of
                                    true -> nil;
                                    false -> xa_air_m4b_merge_bclos(al_nth(2, TUnp), al_nth(2, Unp0))
                                end,
                                Tr = case al_truthy(Tj) of
                                    true -> nil;
                                    false -> xa_append_fast(al_nth(3, TUnp), al_nth(3, Unp0))
                                end,
                                [al_nth(0, Unp0), Tj, Tb, Tr, al_nth(4, TUnp)]
                        end,
                        UserResVec = al_nth(0, Unp),
                        TopCres = case (TopRaw =:= nil orelse TopRaw =:= []) of
                            true -> nil;
                            false -> al_nth(0, TopRaw)
                        end,
                        JitChunks = al_nth(1, Unp),
                        ChunkBclos = case al_truthy(JitChunks) of
                            true -> nil;
                            false -> xa_air_m4b_filter_bclos(al_nth(2, Unp), BcloTbl, nil)
                        end,
                        URefs = al_nth(3, Unp),
                        QsRoots = xa_air_m4b_qs_roots(al_nth(4, Unp)),
                        CmodBclos = case al_truthy(JitChunks) of
                            true -> nil;
                            false -> xa_air_m4b_cmod_bclos_tbl(Cmodp, BcloTbl)
                        end,
                        BcloRefs0 = case al_truthy(JitChunks) of
                            true -> nil;
                            false -> xa_air_m4b_merge_bclos(ChunkBclos, CmodBclos)
                        end,
                        UsesJitP = case JitChunks of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                xa_air_m4b_any_full_runtime_ref_p(BcloRefs0)
                        end,
                        JitNoteP = xa_air_m4b_jit_note_p(UsesJitP, Cmodp),
                        CmodRt0 = xa_cmod_upd(Cmodp, ':id', (Id0 + ((KUser + 3) * 10000000))),
                        S2 = xa_air_m4b_stage2_rt_prep_tbl(
                            URefs,
                            CmodRt0,
                            UsesJitP,
                            BcloRefs0,
                            QsRoots,
                            JitNoteP,
                            nil,
                            true,
                            BcloTbl
                        ),
                        Cmod0d = al_nth(0, S2),
                        Sst2 = al_nth(1, S2),
                        BcloRefs = al_nth(2, S2),
                        JitSyms = al_nth(3, S2),
                        Pos0 = al_car(Sst2),
                        Pad0 = case al_truthy(xa_cmod_o2_p(Cmod0d)) of
                            true -> xa_align32_pad(Pos0);
                            false -> 0
                        end,
                        Pos0a = al_wrap((Pos0 + Pad0)),
                        Acc0a = xa_push_nops(Pad0, al_nth(2, Sst2)),
                        Fpr = xa_par_merge_chunks_opts(
                            UserResVec,
                            0,
                            Cmod0d,
                            4194304,
                            Pos0a,
                            al_nth(1, Sst2),
                            Acc0a,
                            xa_cmod_xcmcold(Cmod0d),
                            xa_cmod_xcmsyms(Cmod0d),
                            xa_cmod_xcmsymord(Cmod0d),
                            xa_cmod_xcmstrs(Cmod0d),
                            xa_cmod_xcmstrord(Cmod0d),
                            xa_cmod_xcmbigs(Cmod0d),
                            xa_cmod_xcmbigord(Cmod0d),
                            xa_cmod_xcmquos(Cmod0d),
                            xa_cmod_xcmdata(Cmod0d),
                            true
                        ),
                        Cmod1a = xa_cmod_upd(al_car(Fpr), ':code', nil),
                        Cmod1 = case (TopCres =:= nil orelse TopCres =:= []) of
                            true -> Cmod1a;
                            false -> xa_air_merge_chunk_cmod(TopCres, Cmod1a)
                        end,
                        Sst3 = al_cdr(Fpr),
                        Iq = xa_air_m4b_compile_init_program_qs(Cmod1, TopFn, Sst3),
                        Ipr = al_car(Iq),
                        Modf = al_car(Ipr),
                        Sstf0 = al_cdr(Ipr),
                        Sstf = case (TopCres =:= nil orelse TopCres =:= []) of
                            true -> Sstf0;
                            false -> xa_air_append_chunk_code(TopCres, 4194304, Sstf0)
                        end,
                        BcloRefsF = case al_truthy(UsesJitP) of
                            true -> BcloRefs;
                            false -> xa_air_m4b_merge_bclos(BcloRefs, xa_air_m4b_cmod_bclos_tbl(Modf, BcloTbl))
                        end,
                        Udata = xa_air_m4b_user_data_qs(Modf, al_cdr(Iq)),
                        Rtdata = xa_air_m4b_rt_data_for_live_tbl(BcloRefsF, JitSyms, UsesJitP, Sstf, Udata, BcloTbl),
                        xa_dwarf_finish_elf(
                            Modf,
                            Sstf,
                            Rtdata,
                            Udata,
                            case al_truthy(JitNoteP) of
                                true -> ("M4B_X64_" ++ "JIT_V01");
                                false -> nil
                            end
                        )
                end
        end;
        false -> case al_truthy(WpP) of
            true -> xa_air_m4b_wproof_route(Cmod0, TopFn, Prof, Chk);
            false -> Lr = xa_air_l_lower_mod_cmod_opts(Cmod0, TopFn, ["module", true, nil]),
            Hmod = case al_truthy(xa_air_err_p(Lr)) of
                true -> error(al_cdr(Lr));
                false -> al_cdr(Lr)
            end,
            xa_air_m4b_finish_hmod_chk(Cmod0, TopFn, Prof, InlineP, NoInl, Hmod, nil, Chk)
        end
    end.

%% Optimize the shared AIR-H module, then generate its runtime, user code, and ELF data.
xa_air_m4b_finish_hmod(Cmod0, TopFn, Prof, InlineP, NoInl, Hmod) ->
    xa_air_m4b_finish_hmod_chk(Cmod0, TopFn, Prof, InlineP, NoInl, Hmod, nil, nil).

%% Verify the fully optimized module before emission and request post-RA checks for every user function.
xa_air_m4b_finish_hmod_ir(Cmod0, TopFn, Prof, InlineP, NoInl, Hmod, VerifyIr) ->
    xa_air_m4b_finish_hmod_chk(Cmod0, TopFn, Prof, InlineP, NoInl, Hmod, VerifyIr, nil).

%% Order-preserving small-module M4b backend overlapping `chk`, `bclo-tbl`, `kd-seeds`, and per-function AIR opt waves.
% local
xa_air_m4b_finish_hmod_chk(Cmod0, TopFn, Prof, InlineP, NoInl, Hmod, VerifyIr, Chk) ->
    FnLblMap0 = xa_air_build_fn_lbl_map(Cmod0, TopFn),
    Hfuncs0 = xa_air_mod_funcs(Hmod),
    ModData = xa_air_mod_data(Hmod),
    DataMap = xa_air_build_data_map_loop(ModData, #{}),
    Hfuncs1 = case al_truthy(InlineP) of
        true -> xa_air_opt_h_inline_m4b_fns(Hfuncs0, xa_air_opt_h_inline_build_data_kinds(ModData, #{}));
        false -> Hfuncs0
    end,
    Hmod1 = case al_truthy(InlineP) of
        true -> xa_air_mk_mod(xa_air_mod_name(Hmod), ModData, Hfuncs1, xa_air_mod_attrs(Hmod));
        false -> Hmod
    end,
    O0P = (NoInl =:= o0),
    ParSmall = ((not al_truthy(O0P)) andalso
        (VerifyIr =:= nil orelse VerifyIr =:= []) andalso
        al_null(xa_cmod_sandbox_p(Cmod0)) andalso
        (xa_list_len(Hfuncs1) >= 4)),
    OptRes = case al_truthy(ParSmall) of
        true ->
            xa_air_m4b_opt_hmod_par_small(
                Hmod1,
                case InlineP of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> NoInl end,
                xa_cmod_o2_p(Cmod0),
                Chk
            );
        false ->
            _C = xa_air_run_deferred_chk(Chk),
            [xa_air_opt_compile_hmod_opts(
    O0P,
    Hmod1,
    case InlineP of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> NoInl end
)]
    end,
    Lmod0 = al_car(OptRes),
    Lfuncs0 = xa_air_mod_funcs(Lmod0),
    FnLblMap = xa_air_reg_lifted_lams_loop(Lfuncs0, FnLblMap0, 0),
    Cmod0b = xa_air_preintern_data_loop(ModData, xa_air_emit_lam_clos(Lfuncs0, FnLblMap, TopFn, Cmod0)),
    Lmod0b = case (Prof =:= nil orelse Prof =:= []) of
        true -> Lmod0;
        false ->
            xa_air_mk_mod(
                xa_air_mod_name(Lmod0),
                xa_air_mod_data(Lmod0),
                xa_air_attach_prof_fids_loop(Lfuncs0, xa_cmod_xcmfuns(Cmod0b), TopFn, nil),
                xa_air_mod_attrs(Lmod0)
            )
    end,
    BcloTbl = case al_null(al_cdr(OptRes)) of
        true -> xa_air_rt_bclo_table();
        false -> al_cdr(OptRes)
    end,
    BcloRefs0 = xa_air_m4b_collect_bclo_refs_tbl(Lmod0b, Cmod0b, BcloTbl),
    UsesJitP = xa_air_m4b_mod_uses_jit_p(Lmod0b, BcloRefs0),
    Lmod = case ((not al_truthy(UsesJitP)) andalso al_null(xa_cmod_sandbox_p(Cmod0b))) of
        true -> xa_air_opt_no_sb2_mod(Lmod0b);
        false -> Lmod0b
    end,
    _Verify = case al_truthy(VerifyIr) of
        true -> xa_air_m4b_verify_user(Lmod);
        false -> true
    end,
    JitNoteP = xa_air_m4b_jit_note_p(UsesJitP, Cmod0b),
    S2 = xa_air_m4b_stage2_rt_opts_tbl(Lmod, Cmod0b, UsesJitP, BcloRefs0, JitNoteP, BcloTbl),
    Cmod0d = al_nth(0, S2),
    Sst2 = al_nth(1, S2),
    BcloRefs = al_nth(2, S2),
    JitSyms = al_nth(3, S2),
    Ipr = case al_truthy(VerifyIr) of
        true -> xa_air_m4b_stage3_verified(xa_air_mod_funcs(Lmod), FnLblMap, DataMap, Cmod0d, TopFn, Sst2);
        false -> xa_air_m4b_stage3_compile(xa_air_mod_funcs(Lmod), FnLblMap, DataMap, Cmod0d, TopFn, Sst2)
    end,
    Modf = al_car(Ipr),
    Sstf = al_cdr(Ipr),
    BcloRefsF = case al_truthy(UsesJitP) of
        true -> BcloRefs;
        false -> xa_air_m4b_merge_bclos(BcloRefs, xa_air_m4b_cmod_bclos_tbl(Modf, BcloTbl))
    end,
    Udata = xa_build_user_data_pooled(Modf),
    Rtdata = xa_air_m4b_rt_data_for_live_tbl(BcloRefsF, JitSyms, UsesJitP, Sstf, Udata, BcloTbl),
    xa_dwarf_finish_elf(
        Modf,
        Sstf,
        Rtdata,
        Udata,
        case al_truthy(JitNoteP) of
            true -> ("M4B_X64_" ++ "JIT_V01");
            false -> nil
        end
    ).

%% Emit checked functions and top-level initialization in the same order as the stock ELF path.
%% Compile user AIR-L functions with the verified single-threaded IR pipeline, returning `(list modf sstf user-irs pre-init)`.
% local
xa_air_m4b_stage3_verified_irs(Funcs, FnLblMap, DataMap, Cmod, TopFn, Sst) ->
    Split = xa_air_split_top_fn(Funcs, TopFn, xa_cmod_xcmfuns(Cmod), nil, nil),
    Tgt = xa_air_ra_target_x64(),
    User = xa_obj_x64_compile_fns_td_ir(al_car(Split), FnLblMap, DataMap, Cmod, Tgt, nil, true, nil),
    Top = xa_obj_x64_compile_fns_td_ir(al_cdr(Split), FnLblMap, DataMap, al_car(User), Tgt, nil, true, nil),
    Init = xa_air_m4b_compile_init_program(al_car(Top), TopFn, xa_air_stream_irs(al_cdr(User), Sst)),
    [
        al_car(Init),
        xa_air_stream_irs(al_cdr(Top), al_cdr(Init)),
        xa_append_fast(al_cdr(User), al_cdr(Top)),
        al_car(Top)
    ].

% local
xa_air_m4b_stage3_verified(Funcs, FnLblMap, DataMap, Cmod, TopFn, Sst) ->
    R = xa_air_m4b_stage3_verified_irs(Funcs, FnLblMap, DataMap, Cmod, TopFn, Sst),
    al_cons(al_nth(0, R), al_nth(1, R)).

%% A distinct native ELF entry prevents older compilers from silently accepting a verified build request.
% !caps: (!jit !io !fs-ro !try)
xa_compile_air_elf_verified(Forms, CapsStr, Shk, Prof, Pure, O2, Contracts, TraceFn, A64, Dbg) ->
    case al_null(xa_cli_verify_ir_p()) of
        true -> error("Missing --verify-ir for the verified ELF entry");
        false -> case (al_truthy(A64) andalso al_truthy(Dbg)) of
            true -> xa_compile_air_a64_elf_dbg(Forms, CapsStr, Shk, Prof, Pure, O2, Contracts, TraceFn, Dbg);
            false -> case al_truthy(A64) of
                true -> xa_be_a64_build_elf_from_air_opts(Forms, CapsStr, Shk, Prof, Pure, O2, Contracts, TraceFn);
                false -> case al_truthy(Dbg) of
                    true -> xa_compile_air_m4b_elf_dbg(Forms, CapsStr, Shk, Prof, Pure, O2, Contracts, TraceFn, Dbg);
                    false -> xa_compile_air_m4b_elf_full_prof(Forms, CapsStr, Shk, Prof, Pure, O2, Contracts, TraceFn)
                end
            end
        end
    end.

%% Default-option M4b build (no profiling, contracts, or tracing).
% !caps: (!jit !io !try)
xa_compile_air_m4b_elf_full(Forms, CapsStr, Shk, Pure, O2) ->
    xa_compile_air_m4b_elf_full_prof(Forms, CapsStr, Shk, nil, Pure, O2, nil, nil).

%% Compile forms at `-O0` (fast dev compile: skips AIR-H/AIR-L optimization passes) into a packed M4b ELF64 binary.
% !caps: (!jit !io !try)
xa_compile_air_m4b_elf_o0(Forms) ->
    Cmod = xa_air_prep_cmod_opts(Forms, "all", true, nil, true, nil, nil, nil, true),
    TopFn = xa_air_pick_top_fn(xa_cmod_xcmfuns(Cmod), 0),
    Lr = xa_air_l_lower_mod_cmod_opts(Cmod, TopFn, ["module", true, nil]),
    Hmod = case al_truthy(xa_air_err_p(Lr)) of
        true -> error(al_cdr(Lr));
        false -> al_cdr(Lr)
    end,
    xa_air_m4b_finish_hmod_chk(Cmod, TopFn, nil, nil, o0, Hmod, xa_cli_verify_ir_p(), nil).

%% Compile forms into a packed shaken M4b AIR-runtime ELF64 binary.
% !caps: (!jit !io !try)
xa_compile_air_m4b_elf_packed(Forms) ->
    xa_compile_air_m4b_elf_full(Forms, "all", true, true, nil).

%% Compile forms at `-O2` into a packed shaken M4b AIR-runtime ELF64 binary (the `alien -O2` build).
% !caps: (!jit !io !try)
xa_compile_air_m4b_elf_o2(Forms) ->
    xa_compile_air_m4b_elf_full(Forms, "all", true, true, true).

%% Compile forms into a packed shaken M4b AIR-runtime ELF64 binary with runtime `requires`/`ensures` checks enabled.
% !caps: (!jit !io !try)
xa_compile_air_m4b_elf_contracts(Forms) ->
    xa_compile_air_m4b_elf_full_prof(Forms, "all", true, nil, true, nil, true, nil).

%% `-O2` twin of `xa-compile-air-m4b-elf-contracts` (runtime contract checks on the `-O2` build).
% !caps: (!jit !io !try)
xa_compile_air_m4b_elf_contracts_o2(Forms) ->
    xa_compile_air_m4b_elf_full_prof(Forms, "all", true, nil, true, true, true, nil).

%% Compile the trusted `tools/xa_eval_ext.aln` evaluator into a packed M4b ELF64 binary with the host actor stash ops
%% (`__xa_recv_stash_take` / `__xa_recv_stash_put`) admitted; every other source keeps rejecting them.
% !caps: (!jit !io !try)
xa_compile_air_m4b_elf_eval(Forms) ->
    TcMode = case al_truthy(xa_cli_no_typecheck_p()) of
        true -> true;
        false -> case al_truthy(xa_cli_strict_types_p()) of
            true -> strict;
            false -> nil
        end
    end,
    xa_compile_air_m4b_cmod_elf(
        xa_air_prep_cmod_core(Forms, "all", true, nil, true, nil, nil, nil, true, TcMode, nil, true, nil),
        nil
    ).

%% Compile forms into a hex-encoded M4b AIR-runtime ELF64 binary (string <= 32 MiB, or chunk list > 32 MiB).
% !caps: (!jit !io !try)
xa_compile_air_m4b_elf(Forms) ->
    Packed = xa_compile_air_m4b_elf_packed(Forms),
    xa_chunks_to_hex_safe(al_cdr(Packed)).

%% Portable `--compile-daemon` prefix hook (looked up by name by `rt_cli_run_comp_daemon`): M4b builds need
%% no prebuilt runtime prefix, so the cached per-daemon prefix is nil.
xa_daemon_prefix() ->
    nil.

%% Portable `--compile-daemon` compile hook: build one packed, shaken M4b x86-64 ELF64 per request (the
%% prefix is unused).
% !caps: (!jit !io !try)
xa_daemon_compile(Forms, _Pfx) ->
    xa_compile_air_m4b_elf_packed(Forms).

%% Resolve stub `(name . kind)` pairs against the final label table `tbl` into `(name kind start-va nil)`.
% local
xa_m4b_img_stubs(Pairs, Tbl, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(al_car(Pairs)),
            Va = xa_lbl_get_val(Nm, Tbl),
            xa_m4b_img_stubs(
                al_cdr(Pairs),
                Tbl,
                case is_number(Va) of
                    true -> al_cons([Nm, stub, Va, nil], Acc);
                    false -> Acc
                end
            )
    end.

%% Resolve linked runtime routine names in `[4194496, code-end-va)` against `tbl` and the whole-runtime `fpre` table.
% local
xa_m4b_img_rts(Rnames, Fpre, Tbl, CodeEndVa, Seen, Acc) ->
    case (Rnames =:= nil orelse Rnames =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(Rnames),
            Va = xa_lbl_get_val(Nm, Tbl),
            case (is_number(Va) andalso
                (Va >= 4194496) andalso
                (Va < CodeEndVa) andalso
                (not maps:is_key(Nm, Seen))) of
                true ->
                    xa_m4b_img_rts(
                        al_cdr(Rnames),
                        Fpre,
                        Tbl,
                        CodeEndVa,
                        al_put(Seen, Nm, true),
                        al_cons([Nm, rt, Va, (not al_null(xa_sb_get_val(Nm, Fpre)))], Acc)
                    );
                false -> xa_m4b_img_rts(al_cdr(Rnames), Fpre, Tbl, CodeEndVa, Seen, Acc)
            end
    end.

%% Resolve user AIR-L functions against `fn-lbl-map` and `tbl` into `(lbl 'user start-va air-name)`.
% local
xa_m4b_img_users(Lfuncs, FnLblMap, Tbl, Seen, Acc) ->
    case (Lfuncs =:= nil orelse Lfuncs =:= []) of
        true -> Acc;
        false ->
            Nm = xa_air_fn_name(al_car(Lfuncs)),
            Ent = maps:get(Nm, FnLblMap, nil),
            Lbl = case (is_list(Ent) andalso Ent =/= []) of
                true -> al_car(Ent);
                false -> nil
            end,
            Va = case is_list(Lbl) of
                true -> xa_lbl_get_val(Lbl, Tbl);
                false -> nil
            end,
            case (is_number(Va) andalso (not maps:is_key(Lbl, Seen))) of
                true ->
                    xa_m4b_img_users(
                        al_cdr(Lfuncs),
                        FnLblMap,
                        Tbl,
                        al_put(Seen, Lbl, true),
                        al_cons([Lbl, user, Va, Nm], Acc)
                    );
                false -> xa_m4b_img_users(al_cdr(Lfuncs), FnLblMap, Tbl, Seen, Acc)
            end
    end.

%% Collect all top-level tiled items (stubs, runtime routines, user functions, `xa_init_program`) for `(rt-air-v1 ...)`.
% local
xa_m4b_img_collect_items(TrampIr, StubIr, RtKeptMap, Lfuncs, FnLblMap, Fpre, Tbl, CodeEndVa) ->
    S0 = xa_m4b_ir_top_labels(TrampIr, stub, #{}, nil),
    S1 = xa_m4b_ir_top_labels(StubIr, stub, al_car(S0), al_cdr(S0)),
    S2 = case is_number(xa_lbl_get_val("xa_init_program", Tbl)) of
        true -> al_cons(al_cons("xa_init_program", stub), al_cdr(S1));
        false -> al_cdr(S1)
    end,
    Seen1 = al_put(al_car(S1), "xa_init_program", true),
    A0 = xa_m4b_img_stubs(S2, Tbl, nil),
    Rnames = case (RtKeptMap =:= nil orelse RtKeptMap =:= []) of
        true -> nil;
        false -> maps:keys(RtKeptMap)
    end,
    A1 = xa_m4b_img_rts(Rnames, Fpre, Tbl, CodeEndVa, Seen1, A0),
    xa_m4b_img_users(Lfuncs, FnLblMap, Tbl, Seen1, A1).

%% Compile `forms` to a verified production M4b x86-64 ELF at `elf-path` and write its matching `(rt-air-v1 ...)`
%% AIR-H/AIR-L/MIR verification dump to `dump-path` for offline `alien-ir-verify --image` verification.
% !caps: (!fs-rw !jit !io !try)
xa_dump_air_m4b_image_to(Forms, ElfPath, DumpPath, O2) ->
    Cmod0 = xa_xao_cmod_fp_contract(xa_air_prep_cmod_opts(Forms, "all", true, nil, true, O2, nil, nil, true)),
    TopFn = xa_air_pick_top_fn(xa_cmod_xcmfuns(Cmod0), 0),
    FnLblMap0 = xa_air_build_fn_lbl_map(Cmod0, TopFn),
    Lr = xa_air_l_lower_mod_cmod_opts(Cmod0, TopFn, ["module", true, nil]),
    Hmod = case al_truthy(xa_air_err_p(Lr)) of
        true -> error(al_cdr(Lr));
        false -> al_cdr(Lr)
    end,
    ModData = xa_air_mod_data(Hmod),
    DataMap = xa_air_build_data_map_loop(ModData, #{}),
    Lmod = xa_air_opt_compile_hmod(nil, Hmod),
    Lfuncs = xa_air_mod_funcs(Lmod),
    FnLblMap = xa_air_reg_lifted_lams_loop(Lfuncs, FnLblMap0, 0),
    Cmod0b = xa_air_preintern_data_loop(ModData, xa_air_emit_lam_clos(Lfuncs, FnLblMap, TopFn, Cmod0)),
    _Verify = xa_air_m4b_verify_user(Lmod),
    BcloRefs0 = xa_air_rt_collect_bclo_refs(Lmod, Cmod0b),
    BcloTbl = xa_air_rt_bclo_table(),
    Index = xa_comp_tmpl_index(xa_air_m4b_tmpl_texts()),
    URefs = xa_air_rt_shake_scan_mod_fns(Lfuncs, nil),
    QRoots = xa_air_m4b_mod_init_roots(Lfuncs, ModData),
    Raw = xa_air_m4b_select_rt_raw_prep(URefs, Cmod0b, nil, BcloRefs0, QRoots, BcloTbl, Index, nil, true),
    CliMainP = xa_air_m4b_main_export_p(Cmod0b),
    TrampIr = xa_air_m4b_trampoline_ir_mask(
        (xa_air_m4b_tramp_mask_from_kept(CliMainP, al_nth(4, Raw), URefs, BcloRefs0) bor case al_truthy(O2) of
            true -> 8192;
            false -> 0
        end)
    ),
    StubIr = xa_air_m4b_nonjit_stubs_ir(al_nth(4, Raw)),
    Sst1a = xa_stream_add_ir(TrampIr, 4194304, xa_stream_new(xa_elf_code_off(), nil)),
    Sst1 = case (StubIr =:= nil orelse StubIr =:= []) of
        true -> Sst1a;
        false -> xa_stream_add_ir(StubIr, 4194304, Sst1a)
    end,
    Rpr = xa_air_par_lower_compile_rt(
        al_nth(1, Raw),
        "x86-64",
        al_nth(2, Raw),
        BcloTbl,
        al_nth(0, Raw),
        al_nth(3, Raw),
        nil,
        Cmod0b,
        Sst1,
        Index
    ),
    Sst2a = al_nth(1, Rpr),
    Sst2 = [
        al_car(Sst2a),
        xa_m4b_apply_zero_stub_lbls(xa_air_rt_zero_stub_alts(), al_nth(1, Sst2a)),
        al_nth(2, Sst2a)
    ],
    BcloRefs = case al_pairp(al_nth(5, Raw)) of
        true ->
            xa_air_m4b_merge_bclos(
                BcloRefs0,
                xa_air_rt_bclo_refs_from_lists(al_nth(2, Rpr), al_car(al_nth(5, Raw)))
            );
        false ->
            xa_air_m4b_merge_bclos(
                BcloRefs0,
                xa_air_rt_bclo_refs_from_fn_lists(al_nth(2, Rpr), al_nth(0, Raw), nil, BcloTbl)
            )
    end,
    Ipr3 = xa_air_m4b_stage3_verified_irs(Lfuncs, FnLblMap, DataMap, al_nth(0, Rpr), TopFn, Sst2),
    Modf = al_nth(0, Ipr3),
    Sstf = al_nth(1, Ipr3),
    UserIrs = al_nth(2, Ipr3),
    PreInit = al_nth(3, Ipr3),
    InitQuos = lists:reverse(xa_cmod_xcmquos(PreInit)),
    InitArgs = [
        xa_cmod_xcmid(PreInit),
        TopFn,
        (not al_null(xa_cmod_xcmtops(PreInit))),
        lists:reverse(xa_cmod_xcmsymord(PreInit)),
        lists:reverse(xa_cmod_xcmbigord(PreInit)),
        case (InitQuos =:= nil orelse InitQuos =:= []) of
            true -> nil;
            false -> lists:reverse(xa_cmod_xcmstrord(PreInit))
        end,
        InitQuos
    ],
    JtblM = xa_m4b_jtbls_to_map(xa_dump_air_mir_extract_jtbls(xa_cmod_xcmdata(Modf), nil, nil, #{}, nil), #{}),
    BcloRefsF = xa_air_m4b_merge_bclos(BcloRefs, xa_air_rt_collect_bclo_refs(nil, Modf)),
    Udata = xa_build_user_data_pooled(Modf),
    Rtdata = xa_air_m4b_rt_data_for_live(BcloRefsF, nil, nil, Sstf, Udata),
    Bsssize = 0,
    Parts = xa_stream_finish_elf_parts(Sstf, Rtdata, Udata, Bsssize, nil),
    ElfBytes = xa_chunks_to_bytes(al_cdr(al_at(Parts, 0))),
    _Welf = xa_obj_write_file(ElfPath, ElfBytes),
    Tbl3 = al_at(Parts, 1),
    Fpre = xa_be_x64_fpx_user_table(),
    RawItems = xa_m4b_img_collect_items(
        TrampIr,
        StubIr,
        al_nth(4, Raw),
        Lfuncs,
        FnLblMap,
        Fpre,
        Tbl3,
        al_wrap((4194304 + al_at(Parts, 2)))
    ),
    CoreRoots = xa_air_rt_compact_core_roots(),
    ErrRoots = xa_air_m4b_tmpl_err_roots(CoreRoots, nil),
    Ctx = al_vec([
        'rt-air-ctx',
        ElfBytes,
        Tbl3,
        al_at(Parts, 2),
        al_at(Parts, 3),
        al_at(Parts, 4),
        al_at(Parts, 5),
        BcloRefsF,
        nil,
        Rtdata,
        Udata,
        Bsssize,
        RawItems,
        CoreRoots,
        ErrRoots,
        nil,
        al_nth(2, Sstf),
        UserIrs,
        InitArgs
    ]),
    Smir = xa_m4b_fmt_user_mir_irs(UserIrs, Lfuncs, FnLblMap, JtblM, xa_cmod_xcmdata(Modf), ["(\n"]),
    Dump = xa_cat5(
        xa_cat5(
            "(",
            xa_be_x64_mir_dump_root(),
            case al_truthy(O2) of
                true -> " \"air-m4b-o2\"";
                false -> " \"air-m4b\""
            end,
            "\n",
            xa_air_print_mod(Hmod)
        ),
        "\n",
        xa_air_print_mod(Lmod),
        "\n",
        xa_cat3(Smir, xa_be_x64_mir_dump_rt_air(Ctx), ")\n")
    ),
    write_file(DumpPath, Dump),
    "OK".

%% Match `(l.and (l.shl x 3) (i 8*m))` with `0 <= 8*m <= 0x7ffffff8` and `x : i64`, returning `(list 'and-shl3 x m)` or nil.
xa_air_opt_l_match_and_shl3(A0, A1, Ca, Cb, DefM, Valtbl) ->
    Vop = case ((not (Cb =:= nil orelse Cb =:= [])) andalso (xa_air_v_op_tag(A0) =:= var)) of
        true -> A0;
        false -> case ((not (Ca =:= nil orelse Ca =:= [])) andalso (xa_air_v_op_tag(A1) =:= var)) of
            true -> A1;
            false -> nil
        end
    end,
    Kv = case ((not (Cb =:= nil orelse Cb =:= [])) andalso (xa_air_v_op_tag(A0) =:= var)) of
        true -> al_cdr(Cb);
        false -> case ((not (Ca =:= nil orelse Ca =:= [])) andalso (xa_air_v_op_tag(A1) =:= var)) of
            true -> al_cdr(Ca);
            false -> nil
        end
    end,
    D = case (Vop =:= nil orelse Vop =:= []) of
        true -> nil;
        false -> maps:get(xa_air_v_op_arg1(Vop), DefM, nil)
    end,
    case ((is_list(D) andalso D =/= []) andalso
        (al_car(D) =:= shl) andalso
        (al_nth(2, D) =:= 3) andalso
        is_number(Kv) andalso
        (not is_float(Kv)) andalso
        (Kv >= 0) andalso
        (Kv =< 2147483640) andalso
        (al_mod(Kv, 8) == 0) andalso
        (al_str(xa_air_v_op_type(al_nth(1, D), Valtbl)) =:= "i64")) of
        true -> ['and-shl3', al_nth(1, D), (Kv bsr 3)];
        false -> nil
    end.

%% Match `(l.eq/l.ne v 0)` where `v` was defined by `(l.and (l.shl x 3) (i 8*m))`, returning `(list x m)` or nil.
xa_air_opt_l_match_cmp_and_shl3(Opstr, A0, A1, Ca, Cb, DefM) ->
    case ((Opstr =:= "l.eq") orelse (Opstr =:= "l.ne")) of
        true ->
            Vop = case ((not (Cb =:= nil orelse Cb =:= [])) andalso
                (al_cdr(Cb) == 0) andalso
                (xa_air_v_op_tag(A0) =:= var)) of
                true -> A0;
                false -> case ((not (Ca =:= nil orelse Ca =:= [])) andalso
                    (al_cdr(Ca) == 0) andalso
                    (xa_air_v_op_tag(A1) =:= var)) of
                    true -> A1;
                    false -> nil
                end
            end,
            D = case (Vop =:= nil orelse Vop =:= []) of
                true -> nil;
                false -> maps:get(xa_air_v_op_arg1(Vop), DefM, nil)
            end,
            case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= 'and-shl3')) of
                true -> [al_nth(1, D), al_nth(2, D)];
                false -> nil
            end;
        false -> nil
    end.

%% Resolves an AIR-L i64 operand to a known integer constant from `'imm-i`, intra-block `ci64-m`, or a cross-block
%% SSA `(l.add (imm-i k) (imm-i 0))` constant definition (valid everywhere in SSA scope).
xa_air_opt_l_op_const_i64_x(Opnd, Ci64M, Valtbl, Blocks) ->
    C0 = xa_air_opt_l_op_const_i64(Opnd, Ci64M),
    case (not (C0 =:= nil orelse C0 =:= [])) of
        true -> C0;
        false -> case ((xa_air_v_op_tag(Opnd) =:= var) andalso
            (not (Valtbl =:= nil orelse Valtbl =:= [])) andalso
            (not (Blocks =:= nil orelse Blocks =:= []))) of
            true -> Site = xa_air_opt_licm_site(xa_air_v_op_arg1(Opnd), Valtbl, Blocks),
            Dins = case (Site =:= nil orelse Site =:= []) of
                true -> nil;
                false -> al_nth(1, Site)
            end,
            case ((not (Dins =:= nil orelse Dins =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_inst_op(Dins)) =:= "l.add")) of
                true ->
                    Da = xa_air_inst_args(Dins),
                    case ((is_list(Da) andalso Da =/= []) andalso
                        al_pairp(al_cdr(Da)) andalso
                        al_null(al_cdr(al_cdr(Da))) andalso
                        (xa_air_v_op_tag(al_nth(0, Da)) =:= 'imm-i') andalso
                        (xa_air_v_op_tag(al_nth(1, Da)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, Da)) == 0)) of
                        true -> al_cons(true, xa_air_v_op_arg1(al_nth(0, Da)));
                        false -> nil
                    end;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Folds trivial zero-operand `l.{add,sub,mul}.ovf` identities (never overflows) and propagates `tag0`.
% -spec xa_air_opt_l_sr_overflow(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_sr_overflow(Insts, I, N, Valtbl, Blocks, Tag0M, Ci64M, Cb1M, NotB1M, DefM, Subst, Ext1, TmpId, Acc, Chg, AccKeep, NchgKeep, Opstr, Args, D0, Dsts, Ins, Fit61M, AllocM, Fstore1) ->
    A0 = al_nth(0, Args),
    A1 = al_nth(1, Args),
    Ca = xa_air_opt_l_op_const_i64_x(A0, Ci64M, Valtbl, Blocks),
    Cb = xa_air_opt_l_op_const_i64_x(A1, Ci64M, Valtbl, Blocks),
    D1 = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_pairp(al_cdr(Dsts))) of
        true -> xa_air_v_dst_name(al_nth(1, Dsts));
        false -> nil
    end,
    IsMul0 = ((not (D1 =:= nil orelse D1 =:= [])) andalso
        (Opstr =:= "l.mul.ovf") andalso
        (((not (Ca =:= nil orelse Ca =:= [])) andalso (al_cdr(Ca) == 0)) orelse
            ((not (Cb =:= nil orelse Cb =:= [])) andalso (al_cdr(Cb) == 0)))),
    Add0Op = case (D1 =:= nil orelse D1 =:= []) of
        true -> nil;
        false -> case ((Opstr =:= "l.add.ovf") andalso (not (Ca =:= nil orelse Ca =:= [])) andalso (al_cdr(Ca) == 0)) of
            true -> A1;
            false -> case (((Opstr =:= "l.add.ovf") orelse (Opstr =:= "l.sub.ovf")) andalso
                (not (Cb =:= nil orelse Cb =:= [])) andalso
                (al_cdr(Cb) == 0)) of
                true -> A0;
                false -> nil
            end
        end
    end,
    case al_truthy(IsMul0) of
        true -> xa_air_opt_l_sr_insts(
            Insts,
            al_wrap((I + 1)),
            N,
            Valtbl,
            Blocks,
            al_put(Tag0M, D0, true),
            al_put(Ci64M, D0, 0),
            al_put(Cb1M, D1, '$alien:sym:false'),
            NotB1M,
            DefM,
            al_put(Subst, D0, ['imm-i', 0]),
            [al_put(Fit61M, D0, true), AllocM, Fstore1],
            TmpId,
            xa_air_opt_l_sr_acc(Insts, I, Ins, Acc, Chg, true),
            true
        );
        false -> case (not (Add0Op =:= nil orelse Add0Op =:= [])) of
            true -> Cr = xa_air_opt_l_copy_to_op(D0, Add0Op, "i64", Valtbl, Tag0M, Ci64M, DefM, Fit61M, Subst),
            xa_air_opt_l_sr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Blocks,
                al_nth(1, Cr),
                al_nth(2, Cr),
                al_put(Cb1M, D1, '$alien:sym:false'),
                NotB1M,
                al_nth(3, Cr),
                al_nth(0, Cr),
                [al_nth(4, Cr), AllocM, Fstore1],
                TmpId,
                xa_air_opt_l_sr_acc(Insts, I, Ins, Acc, Chg, true),
                true
            );
            false -> T0A = xa_air_opt_l_op_tag0_p(A0, Tag0M),
            T0B = xa_air_opt_l_op_tag0_p(A1, Tag0M),
            IsT0 = case (Opstr =:= "l.mul.ovf") of
                true -> case T0A of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> T0B end;
                false -> case al_truthy(T0A) of true -> T0B; false -> nil end
            end,
            Ntag0 = case al_truthy(IsT0) of
                true -> al_put(Tag0M, D0, true);
                false -> Tag0M
            end,
            xa_air_opt_l_sr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Blocks,
                Ntag0,
                Ci64M,
                Cb1M,
                NotB1M,
                DefM,
                Subst,
                Ext1,
                TmpId,
                AccKeep,
                NchgKeep
            )
        end
    end.

%% True when operand `opnd` is an immediate or a variable defined in a different block than `dst-nm` (LICM candidate).
xa_air_opt_l_diff_blk_p(Opnd, DstNm, Valtbl) ->
    Tg = xa_air_v_op_tag(Opnd),
    case (Tg =:= 'imm-i') of
        true -> true;
        false -> case (not (Tg =:= var)) of
            true -> nil;
            false -> De = case (Valtbl =:= nil orelse Valtbl =:= []) of
                true -> nil;
                false -> maps:get(DstNm, Valtbl, nil)
            end,
            Oe = case (Valtbl =:= nil orelse Valtbl =:= []) of
                true -> nil;
                false -> maps:get(xa_air_v_op_arg1(Opnd), Valtbl, nil)
            end,
            ((is_list(De) andalso De =/= []) andalso
                (is_list(Oe) andalso Oe =/= []) andalso
                is_number(al_nth(3, De)) andalso
                is_number(al_nth(3, Oe)) andalso
                (not (al_nth(3, De) =:= al_nth(3, Oe))))
        end
    end.

%% True when `opnd` is an `l.sar(l.select)` arm eligible for shift distribution (immediate, outer-block var, or
%% `(l.val.bits x)` where `x` lives in an outer block, so CSE + LICM hoist the distributed shifts out of loops).
xa_air_opt_l_sar_sel_arm_p(Opnd, DstNm, DefM, Valtbl) ->
    case al_truthy(xa_air_opt_l_diff_blk_p(Opnd, DstNm, Valtbl)) of
        true -> true;
        false -> case (xa_air_v_op_tag(Opnd) =:= var) of
            true -> D = maps:get(xa_air_v_op_arg1(Opnd), DefM, nil),
            case (is_list(D) andalso D =/= []) of
                true ->
                    case (al_car(D) =:= 'val-bits') of
                        true ->
                            xa_air_opt_l_diff_blk_p(al_nth(1, D), DstNm, Valtbl);
                        false -> nil
                    end;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Extracts the unwrapped tag0 `i64` operand `w` when `opnd` is a var defined by `(l.fix.word w)` with `w` tag0, else nil.
xa_air_opt_l_fixword_tag0(Opnd, DefM, Tag0M) ->
    case (not (xa_air_v_op_tag(Opnd) =:= var)) of
        true -> nil;
        false ->
            D = maps:get(xa_air_v_op_arg1(Opnd), DefM, nil),
            case ((is_list(D) andalso D =/= []) andalso
                (al_car(D) =:= 'fix-word') andalso
                al_truthy(xa_air_opt_l_op_tag0_p(al_nth(1, D), Tag0M))) of
                true -> al_nth(1, D);
                false -> nil
            end
    end.

%% Extracts exact singleton integer `(range k k)` from a fact list when `k` fits a 61-bit fixnum, else nil.
xa_air_opt_l_range_singleton(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Fs)) andalso
            (al_str(al_car(al_car(Fs))) =:= "range") andalso
            al_pairp(al_cdr(al_car(Fs))) andalso
            al_pairp(al_cdr(al_cdr(al_car(Fs)))) andalso
            al_truthy(begin
                Lo = al_nth(1, al_car(Fs)),
                Hi = al_nth(2, al_car(Fs)),
                case is_number(Lo) of
                    true ->
                        case (not is_float(Lo)) of
                            true ->
                                case is_number(Hi) of
                                    true ->
                                        case (not is_float(Hi)) of
                                            true ->
                                                case (Lo == Hi) of true -> xa_air_l_fixnum_fits(Lo); false -> nil end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end
            end)) of
            true -> al_nth(1, al_car(Fs));
            false -> xa_air_opt_l_range_singleton(al_cdr(Fs))
        end
    end.

%% Extracts fixnum constant `k` when `opnd` is a `var` defined (possibly cross-block) by `(h.const (imm-i k))`, else nil.
xa_air_opt_l_hconst_fix(Opnd, Valtbl, Blocks) ->
    case (not ((xa_air_v_op_tag(Opnd) =:= var) andalso
        (not (Valtbl =:= nil orelse Valtbl =:= [])) andalso
        (not (Blocks =:= nil orelse Blocks =:= [])))) of
        true -> nil;
        false ->
            Site = xa_air_opt_licm_site(xa_air_v_op_arg1(Opnd), Valtbl, Blocks),
            Dins = case (Site =:= nil orelse Site =:= []) of
                true -> nil;
                false -> al_nth(1, Site)
            end,
            case ((not (Dins =:= nil orelse Dins =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_inst_op(Dins)) =:= "h.const")) of
                true ->
                    Da = xa_air_inst_args(Dins),
                    case ((is_list(Da) andalso Da =/= []) andalso
                        (xa_air_v_op_tag(al_car(Da)) =:= 'imm-i') andalso
                        al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_car(Da))))) of
                        true -> xa_air_v_op_arg1(al_car(Da));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Entry IV value B0 at the dispatch block: constant preheader fixnum word when known, else raw bits of entry operand.
xa_air_opt_loop_b0_lp(Lp, Iv, Dk, Ms, Fx) ->
    A0 = maps:get(al_at(Iv, 1), al_at(Dk, 2), nil),
    case al_truthy(al_at(Iv, 2)) of
        true ->
            Kw = xa_air_opt_loop_pre_b0_imm(Lp, Iv, Fx),
            case (Kw =:= nil orelse Kw =:= []) of
                true -> xa_air_opt_loop_emit(Ms, "lv_b0", "i64", "l.val.bits", [A0], Fx);
                false -> al_cons(['imm-i', Kw], Ms)
            end;
        false -> al_cons(A0, Ms)
    end.

%% Return the 0-based index of parameter named `pnm` in `ps`, or -1 if absent.
% local
% -spec xa_air_opt_loop_b0_pidx(any(), any(), integer()) -> any().
xa_air_opt_loop_b0_pidx(Ps, Pnm, Idx) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> -1;
        false -> case (xa_air_v_param_name(al_car(Ps)) =:= Pnm) of
            true -> Idx;
            false -> xa_air_opt_loop_b0_pidx(al_cdr(Ps), Pnm, al_wrap((Idx + 1)))
        end
    end.

%% Resolve constant tagged fixnum word `(* k 8)` from the loop preheader's edge argument for a tagged IV, else nil.
xa_air_opt_loop_pre_b0_imm(Lp, Iv, Fx) ->
    Hblk = al_at(al_at(Fx, 0), al_at(Lp, 0)),
    Pidx = xa_air_opt_loop_b0_pidx(xa_air_blk_params(Hblk), al_at(Iv, 1), 0),
    Pblk = al_at(al_at(Fx, 0), al_at(Lp, 4)),
    Term = xa_air_blk_term(Pblk),
    Targs = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    Hnm = al_at(Lp, 5),
    Eop = case (Pidx < 0) of
        true -> nil;
        false -> xa_air_opt_loop_find_edge_arg(Targs, Hnm, Pidx)
    end,
    case (Eop =:= nil orelse Eop =:= []) of
        true -> nil;
        false ->
            Kv0 = xa_air_opt_l_hconst_fix(Eop, al_at(Fx, 2), al_at(Fx, 0)),
            Kv = case (not (Kv0 =:= nil orelse Kv0 =:= [])) of
                true -> Kv0;
                false -> case ((xa_air_v_op_tag(Eop) =:= var) andalso
                    al_truthy(xa_air_opt_l_val_has_fix_p(Eop, al_at(Fx, 2), al_at(Fx, 0)))) of
                    true -> xa_air_opt_l_range_singleton(xa_air_v_val_facts(xa_air_v_op_arg1(Eop), al_at(Fx, 2)));
                    false -> nil
                end
            end,
            case (Kv =:= nil orelse Kv =:= []) of
                true -> nil;
                false -> (Kv * 8)
            end
    end.

%% Find the `idx`-th argument on the first `blk-ref` in `ops` targeting `hnm`, else nil.
% local
% -spec xa_air_opt_loop_find_edge_arg(any(), any(), integer()) -> any().
xa_air_opt_loop_find_edge_arg(Ops, Hnm, Idx) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ops)) andalso
            (al_car(al_car(Ops)) =:= 'blk-ref') andalso
            (al_nth(1, al_car(Ops)) =:= Hnm)) of
            true -> Ea = al_nth(2, al_car(Ops)),
            case (Idx < xa_list_len(Ea)) of
                true -> al_nth(Idx, Ea);
                false -> nil
            end;
            false -> case (al_pairp(al_car(Ops)) andalso (al_car(al_car(Ops)) =:= 'sw-arm')) of
                true -> xa_air_opt_loop_find_edge_arg(al_cons(al_nth(2, al_car(Ops)), al_cdr(Ops)), Hnm, Idx);
                false -> xa_air_opt_loop_find_edge_arg(al_cdr(Ops), Hnm, Idx)
            end
        end
    end.

%% True when AIR-L instruction `ins` is strictly read-only and no-alloc/no-GC/no-call (eligible for PTW pure leaf).
% local
xa_air_ptw_leaf_inst_ok_p(Ins) ->
    Op = xa_air_pwf_op(Ins),
    case ((Op =:= "l.store") orelse (Op =:= "l.storex")) of
        true -> nil;
        false -> case (al_truthy(xa_air_pwf_safe_inst_p(Ins)) orelse al_truthy(xa_air_ptw_ovf_alu_p(Op))) of
            true -> true;
            false -> case (Op =:= "call.rt") of
                true -> Rtn = xa_air_v_callee_name(xa_air_inst_args(Ins)),
                case xa_air_ptw_trap_rt_p(Rtn) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xa_air_ptw_ro_rt_p(Rtn)
                end;
                false -> nil
            end
        end
    end.

%% Scan AIR-L instructions `i..n-1` verifying every instruction satisfies `xa-air-ptw-leaf-inst-ok-p`.
% local
xa_air_ptw_leaf_insts_ok_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case (not al_truthy(xa_air_ptw_leaf_inst_ok_p(xa_air_v_inst_at(Insts, I)))) of
            true -> nil;
            false -> xa_air_ptw_leaf_insts_ok_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% Scan AIR-L blocks `b..nb-1` verifying zero handlers, zero calls/tailcalls, and strictly read-only leaf instructions.
% local
xa_air_ptw_leaf_blks_ok_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            Top = case (Term =:= nil orelse Term =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Term))
            end,
            case ((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) andalso
                ((Top =:= "jump") orelse
                    (Top =:= "br") orelse
                    (Top =:= "switch") orelse
                    (Top =:= "ret") orelse
                    (Top =:= "trap") orelse
                    (Top =:= "unreachable")) andalso
                al_truthy(xa_air_ptw_leaf_insts_ok_p(Insts, 0, xa_air_v_ninsts(Insts)))) of
                true -> xa_air_ptw_leaf_blks_ok_p(Blocks, al_wrap((B + 1)), Nb);
                false -> nil
            end
    end.

%% Collect finalized AIR-L pure read-only `nogc` leaf functions that PTW candidates may call without losing writability.
xa_air_ptw_collect_leafs(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            At = xa_air_fn_attrs(Fn),
            Blks = xa_air_fn_blocks(Fn),
            Nb = case (is_tuple(Blks) andalso element(1, Blks) =:= al_vec) of
                true -> al_len(Blks);
                false -> 0
            end,
            Ok = case (Nb >= 1) of
                true ->
                    case (not al_truthy(xa_air_v_has_attr_p(At, "entry"))) of
                        true ->
                            case (not al_truthy(xa_air_v_has_attr_p(At, "acr-preempt"))) of
                                true ->
                                    case (not al_truthy(xa_air_v_has_attr_p(At, "ffi-export"))) of
                                        true ->
                                            case (not al_truthy(xa_air_v_has_attr_p(At, "wproof-calls"))) of
                                                true ->
                                                    case (not al_truthy(xa_air_v_has_attr_p(At, "prof-id"))) of
                                                        true ->
                                                            case (not al_truthy(xa_air_v_has_attr_p(At, "prof-fid"))) of
                                                                true ->
                                                                    case (not al_truthy(xa_air_v_has_attr_p(At, "trace"))) of
                                                                        true ->
                                                                            xa_air_ptw_leaf_blks_ok_p(Blks, 0, Nb);
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_ptw_collect_leafs(
                al_cdr(Fns),
                case al_truthy(Ok) of
                    true -> al_put(Acc, Nm, true);
                    false -> Acc
                end
            )
    end.

%% Record constant-fixnum or `'vary` call arguments for non-self calls in AIR-H instructions `i..n-1`.
% local
xa_air_pwf_ptw_ca_args(Cn, Args, Idx, Cfix, Cam) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Cam;
        false ->
            A = al_car(Args),
            Tg = xa_air_v_op_tag(A),
            Kv = case ((Tg =:= 'imm-i') andalso al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(A)))) of
                true -> al_cons(true, xa_air_v_op_arg1(A));
                false -> case (Tg =:= var) of
                    true -> maps:get(xa_air_v_op_arg1(A), Cfix, nil);
                    false -> nil
                end
            end,
            Key = (Cn ++ ("#" ++ al_str(Idx))),
            Prev = maps:get(Key, Cam, nil),
            Nv = case (Prev =:= vary) of
                true -> vary;
                false -> case (Kv =:= nil orelse Kv =:= []) of
                    true -> vary;
                    false -> case (Prev =:= nil orelse Prev =:= []) of
                        true -> Kv;
                        false -> case ((is_list(Prev) andalso Prev =/= []) andalso (al_cdr(Prev) == al_cdr(Kv))) of
                            true -> Prev;
                            false -> vary
                        end
                    end
                end
            end,
            xa_air_pwf_ptw_ca_args(Cn, al_cdr(Args), al_wrap((Idx + 1)), Cfix, al_put(Cam, Key, Nv))
    end.

%% Mark any `imm-sym` appearing in operand list `ops` (including nested `blk-ref` / `sw-arm` operands) as escaped.
% local
xa_air_pwf_ptw_esc_ops(Ops, Esc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Esc;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case (Tg =:= 'imm-sym') of
                true -> xa_air_pwf_ptw_esc_ops(al_cdr(Ops), al_put(Esc, al_str(xa_air_v_op_arg1(A)), true));
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_pwf_ptw_esc_ops(xa_append_fast(al_nth(2, A), al_cdr(Ops)), Esc);
                    false -> case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= 'sw-arm')) of
                        true -> xa_air_pwf_ptw_esc_ops(al_cons(al_nth(2, A), al_cdr(Ops)), Esc);
                        false -> xa_air_pwf_ptw_esc_ops(al_cdr(Ops), Esc)
                    end
                end
            end
    end.

%% Scan AIR-H instructions `i..n-1` of `caller`, tracking same-block `h.const` fixnums, escaping sym refs, and call args.
% local
xa_air_pwf_ptw_ca_insts(Insts, I, N, Caller, Cfix, Esc, Cam) ->
    case (I >= N) of
        true -> [Cfix, Esc, Cam];
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = xa_air_pwf_op(Ins),
            Args = xa_air_inst_args(Ins),
            Dst = xa_air_pwf_dst(Ins),
            case ((Op =:= "h.const") andalso
                (not (Dst =:= nil orelse Dst =:= [])) andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-i') andalso
                al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_car(Args))))) of
                true -> xa_air_pwf_ptw_ca_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    Caller,
                    al_put(Cfix, Dst, al_cons(true, xa_air_v_op_arg1(al_car(Args)))),
                    Esc,
                    Cam
                );
                false -> case (Op =:= "h.clo.new") of
                    true -> xa_air_pwf_ptw_ca_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Caller,
                        Cfix,
                        xa_air_pwf_ptw_esc_ops(Args, Esc),
                        Cam
                    );
                    false -> case al_truthy(xa_air_v_call_op_p(Op)) of
                        true -> Cn = xa_air_v_callee_name(Args),
                        case is_list(Cn) of
                            true ->
                                E1 = xa_air_pwf_ptw_esc_ops(
                                    al_cdr(Args),
                                    case (Cn =:= Caller) of
                                        true -> al_put(Esc, Cn, true);
                                        false -> Esc
                                    end
                                ),
                                C1 = xa_air_pwf_ptw_ca_args(Cn, al_cdr(Args), 0, Cfix, Cam),
                                xa_air_pwf_ptw_ca_insts(Insts, al_wrap((I + 1)), N, Caller, Cfix, E1, C1);
                            false ->
                                xa_air_pwf_ptw_ca_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Caller,
                                    Cfix,
                                    xa_air_pwf_ptw_esc_ops(Args, Esc),
                                    Cam
                                )
                        end;
                        false -> xa_air_pwf_ptw_ca_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Caller,
                            Cfix,
                            xa_air_pwf_ptw_esc_ops(Args, Esc),
                            Cam
                        )
                    end
                end
            end
    end.

%% Scan AIR-H blocks `b..nb-1` of `caller` for escaping refs and constant-fixnum call arguments (ignoring self-tailcalls).
%% Threads SSA `cfix` across blocks so constant fixnums defined in dominating blocks resolve at downstream call sites.
% local
xa_air_pwf_ptw_ca_blks(Blks, B, Nb, Caller, Cfix, Esc, Cam) ->
    case (B >= Nb) of
        true -> al_cons(Esc, Cam);
        false ->
            Blk = al_at(Blks, B),
            Ins = xa_air_blk_insts(Blk),
            R = xa_air_pwf_ptw_ca_insts(Ins, 0, xa_air_v_ninsts(Ins), Caller, Cfix, Esc, Cam),
            Term = xa_air_blk_term(Blk),
            Top = case (Term =:= nil orelse Term =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Term))
            end,
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            IsTc = ((Top =:= "tailcall") andalso (is_list(Targs) andalso Targs =/= [])),
            Cn = case al_truthy(IsTc) of
                true -> xa_air_v_callee_name(Targs);
                false -> nil
            end,
            Esc1 = xa_air_pwf_ptw_esc_ops(
                case (al_truthy(IsTc) andalso is_list(Cn)) of
                    true -> al_cdr(Targs);
                    false -> Targs
                end,
                al_nth(1, R)
            ),
            Cam1 = case (is_list(Cn) andalso (not (Cn =:= Caller))) of
                true -> xa_air_pwf_ptw_ca_args(Cn, al_cdr(Targs), 0, al_nth(0, R), al_nth(2, R));
                false -> al_nth(2, R)
            end,
            xa_air_pwf_ptw_ca_blks(Blks, al_wrap((B + 1)), Nb, Caller, al_nth(0, R), Esc1, Cam1)
    end.

%% Pre-collect all `(h.const (imm-i k))` fixnum constants across all blocks of a function (SSA names are fn-unique).
% local
xa_air_pwf_ptw_cfix_insts(Insts, I, N, Cfix) ->
    case (I >= N) of
        true -> Cfix;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Dst = xa_air_pwf_dst(Ins),
            Args = xa_air_inst_args(Ins),
            xa_air_pwf_ptw_cfix_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case ((xa_air_pwf_op(Ins) =:= "h.const") andalso
                    (not (Dst =:= nil orelse Dst =:= [])) andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= 'imm-i') andalso
                    al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_car(Args))))) of
                    true -> al_put(Cfix, Dst, al_cons(true, xa_air_v_op_arg1(al_car(Args))));
                    false -> Cfix
                end
            )
    end.

%% Collect all `h.const` fixnum definitions across `blks[b..nb)`.
% local
xa_air_pwf_ptw_cfix_blks(Blks, B, Nb, Cfix) ->
    case (B >= Nb) of
        true -> Cfix;
        false ->
            Ins = xa_air_blk_insts(al_at(Blks, B)),
            xa_air_pwf_ptw_cfix_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                xa_air_pwf_ptw_cfix_insts(Ins, 0, xa_air_v_ninsts(Ins), Cfix)
            )
    end.

%% Scan all module `hfuncs` building `(esc-map . const-arg-map)` for sound whole-module PTW entry `(range k k)` facts.
%% Skips the redundant `cfix` pre-pass on single-block functions where forward SSA order already defines every `h.const` first.
xa_air_pwf_ptw_scan_cargs(Fns, Esc, Cam) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(Esc, Cam);
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            At = xa_air_fn_attrs(Fn),
            Bs = xa_air_fn_blocks(Fn),
            Nb = case (is_tuple(Bs) andalso element(1, Bs) =:= al_vec) of
                true -> al_len(Bs);
                false -> 0
            end,
            E0 = case ((not al_truthy(xa_air_v_has_attr_p(At, "mod-local"))) orelse
                al_truthy(xa_air_v_has_attr_p(At, "entry")) orelse
                al_truthy(xa_air_v_has_attr_p(At, "ffi-export"))) of
                true -> al_put(Esc, Nm, true);
                false -> Esc
            end,
            Cf0 = case (Nb =< 1) of
                true -> #{};
                false -> xa_air_pwf_ptw_cfix_blks(Bs, 0, Nb, #{})
            end,
            R = xa_air_pwf_ptw_ca_blks(Bs, 0, Nb, Nm, Cf0, E0, Cam),
            xa_air_pwf_ptw_scan_cargs(al_cdr(Fns), al_car(R), al_cdr(R))
    end.

%% True when no instruction or terminator in `blks` calls or tailcalls `nm` (self-tailcalls are loop jumps in AIR-L).
% local
xa_air_pwf_ptw_no_self_call_p(Blks, B, Nb, Nm) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blks, B),
            Ins = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            Top = case (Term =:= nil orelse Term =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Term))
            end,
            case (al_truthy(xa_air_pwf_ptw_insts_call_p(Ins, 0, xa_air_v_ninsts(Ins), Nm)) orelse
                ((Top =:= "tailcall") andalso (xa_air_v_callee_name(Targs) =:= Nm))) of
                true -> nil;
                false -> xa_air_pwf_ptw_no_self_call_p(Blks, al_wrap((B + 1)), Nb, Nm)
            end
    end.

%% True when any block in `blks` jumps to `b0n` (i.e., block 0 is a loop header needing a pre-entry block).
% local
xa_air_pwf_ptw_b0_reentered_p(Blks, B, Nb, B0n) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Term = xa_air_blk_term(al_at(Blks, B)),
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            case al_truthy(xa_air_pwf_ptw_ops_hit_blk_p(Targs, B0n)) of
                true -> true;
                false -> xa_air_pwf_ptw_b0_reentered_p(Blks, al_wrap((B + 1)), Nb, B0n)
            end
    end.

%% Build pre-entry params `ptwc_0..`, materialized `(h.const (i k))` insts for constant-fixnum entry args, and jump args.
%% Returns `(list params insts vars changed)` so `ptwc_pre0` is non-empty and passes literal `h.const` into block 0.
% local
xa_air_pwf_ptw_cpre_build(Ps, Idx, Orig, Cam, Pacc, Iacc, Vacc, Chg) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [lists:reverse(Pacc), lists:reverse(Iacc), lists:reverse(Vacc), Chg];
        false ->
            P = al_car(Ps),
            Pt = xa_air_v_param_type(P),
            Pf = xa_air_v_param_facts(P),
            Nn = ("ptwc_" ++ al_str(Idx)),
            Hit = case (al_str(Pt) =:= "val") of
                true -> maps:get((Orig ++ ("#" ++ al_str(Idx))), Cam, nil);
                false -> nil
            end,
            case ((is_list(Hit) andalso Hit =/= []) andalso (al_car(Hit) =:= true)) of
                true ->
                    K = al_cdr(Hit),
                    Cn = ("ptwc_k" ++ al_str(Idx)),
                    F1 = al_cons(["range", K, K], xa_air_opt_facts_add(Pf, "fix")),
                    Ins = xa_air_mk_inst([[Cn, "val"]], "h.const", [['imm-i', K]], F1, nil, nil),
                    xa_air_pwf_ptw_cpre_build(
                        al_cdr(Ps),
                        al_wrap((Idx + 1)),
                        Orig,
                        Cam,
                        al_cons([Nn, Pt, F1], Pacc),
                        al_cons(Ins, Iacc),
                        al_cons([var, Cn], Vacc),
                        true
                    );
                false ->
                    xa_air_pwf_ptw_cpre_build(
                        al_cdr(Ps),
                        al_wrap((Idx + 1)),
                        Orig,
                        Cam,
                        al_cons([Nn, Pt, Pf], Pacc),
                        Iacc,
                        al_cons([var, Nn], Vacc),
                        Chg
                    )
            end
    end.

%% Shift block IDs in `blks[i..nb)` by +1 onto `acc` (used when prepending a pre-entry block at index 0).
% local
xa_air_pwf_ptw_shift1(Blks, I, Nb, Acc) ->
    case (I >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            B = al_at(Blks, I),
            xa_air_pwf_ptw_shift1(
                Blks,
                al_wrap((I + 1)),
                Nb,
                al_cons(xa_air_mk_blk(
                    al_wrap((I + 1)),
                    xa_air_blk_name(B),
                    xa_air_blk_params(B),
                    xa_air_blk_insts(B),
                    xa_air_blk_term(B),
                    xa_air_blk_attrs(B)
                ), Acc)
            )
    end.

%% True when any key in `ks` starts with `"ptwc_"`.
% local
xa_air_pwf_ptw_has_ptwc_p(Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case ((al_len(al_car(Ks)) >= 5) andalso al_truthy(string_eq_at(al_car(Ks), 0, "ptwc_"))) of
            true -> true;
            false -> xa_air_pwf_ptw_has_ptwc_p(al_cdr(Ks))
        end
    end.

%% True when any instruction in `insts[i..n)` directly calls `nm`.
% local
xa_air_pwf_ptw_insts_call_p(Insts, I, N, Nm) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            Ins = xa_air_v_inst_at(Insts, I),
            ((xa_air_pwf_op(Ins) =:= "call") andalso (xa_air_v_callee_name(xa_air_inst_args(Ins)) =:= Nm))
        end) of
            true -> true;
            false -> xa_air_pwf_ptw_insts_call_p(Insts, al_wrap((I + 1)), N, Nm)
        end
    end.

%% True when any `blk-ref` in `ops` targets `b0n`.
% local
xa_air_pwf_ptw_ops_hit_blk_p(Ops, B0n) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ops)) andalso
            (al_car(al_car(Ops)) =:= 'blk-ref') andalso
            (al_nth(1, al_car(Ops)) =:= B0n)) of
            true -> true;
            false -> case (al_pairp(al_car(Ops)) andalso (al_car(al_car(Ops)) =:= 'sw-arm')) of
                true -> xa_air_pwf_ptw_ops_hit_blk_p(al_cons(al_nth(2, al_car(Ops)), al_cdr(Ops)), B0n);
                false -> xa_air_pwf_ptw_ops_hit_blk_p(al_cdr(Ops), B0n)
            end
        end
    end.

%% Push vector elements `i..n-1` of a static `mod-data` payload onto worklist `wl`.
% local
% -spec xa_air_pwf_ptw_esc_push_vec(any(), integer(), integer(), any()) -> any().
xa_air_pwf_ptw_esc_push_vec(V, I, N, Wl) ->
    case (I >= N) of
        true -> Wl;
        false -> xa_air_pwf_ptw_esc_push_vec(V, al_wrap((I + 1)), N, al_cons(al_at(V, I), Wl))
    end.

%% Tail-recursive worklist scan marking any symbol/string inside a static `mod-data` payload as escaped.
%% Fails closed by returning `'overflow` if `fuel` runs out while `wl` is still non-empty (never returns a partial map).
% local
% -spec xa_air_pwf_ptw_esc_wl(any(), any(), integer()) -> any().
xa_air_pwf_ptw_esc_wl(Wl, Esc, Fuel) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Esc;
        false -> case (Fuel =< 0) of
            true -> overflow;
            false -> V = al_car(Wl),
            Rest = al_cdr(Wl),
            case (V =:= nil orelse V =:= []) of
                true -> xa_air_pwf_ptw_esc_wl(Rest, Esc, al_wrap((Fuel - 1)));
                false -> case is_atom(V) of
                    true -> S = al_str(V),
                    xa_air_pwf_ptw_esc_wl(
                        Rest,
                        al_put(al_put(Esc, S, true), string:lowercase(S), true),
                        al_wrap((Fuel - 1))
                    );
                    false -> case is_list(V) of
                        true -> xa_air_pwf_ptw_esc_wl(Rest, al_put(Esc, V, true), al_wrap((Fuel - 1)));
                        false -> case (is_list(V) andalso V =/= []) of
                            true -> xa_air_pwf_ptw_esc_wl([al_car(V) | al_cons(al_cdr(V), Rest)], Esc, al_wrap((Fuel - 1)));
                            false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                                true -> xa_air_pwf_ptw_esc_wl(xa_air_pwf_ptw_esc_push_vec(V, 0, al_len(V), Rest), Esc, al_wrap((Fuel - 1)));
                                false -> xa_air_pwf_ptw_esc_wl(Rest, Esc, al_wrap((Fuel - 1)))
                            end
                        end
                    end
                end
            end
        end
    end.

%% Mark any function symbol potentially referenced by module `data` entries (e.g., closures or raw/quoted tables) as escaped.
%% Returns the populated escape map, or `'overflow` (fail-closed) if any non-scalar payload exceeds the traversal fuel.
xa_air_pwf_ptw_esc_data(Items, Esc) ->
    case ((Items =:= nil orelse Items =:= []) orelse (Esc =:= overflow)) of
        true -> Esc;
        false ->
            It = al_car(Items),
            Kind = al_nth(1, It),
            Pay = al_nth(2, It),
            case ((Kind =:= "string") orelse
                (Kind =:= "bytes") orelse
                (Kind =:= "bigint") orelse
                (Kind =:= "f64")) of
                true -> xa_air_pwf_ptw_esc_data(al_cdr(Items), Esc);
                false -> xa_air_pwf_ptw_esc_data(al_cdr(Items), xa_air_pwf_ptw_esc_wl([Pay], Esc, 4096))
            end
    end.

%% Annotate entry params `ps` of AIR-H function `orig` with `"fix"` + `(range k k)` from whole-module `cam`.
% local
xa_air_pwf_ptw_tag_cparams(Ps, Idx, Orig, Cam, Acc, Chg) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(lists:reverse(Acc), Chg);
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            Pt = xa_air_v_param_type(P),
            Pf = xa_air_v_param_facts(P),
            Hit = case (al_str(Pt) =:= "val") of
                true -> maps:get((Orig ++ ("#" ++ al_str(Idx))), Cam, nil);
                false -> nil
            end,
            case ((is_list(Hit) andalso Hit =/= []) andalso (al_car(Hit) =:= true)) of
                true ->
                    K = al_cdr(Hit),
                    F1 = xa_air_opt_facts_add(Pf, "fix"),
                    F2 = al_cons(["range", K, K], F1),
                    xa_air_pwf_ptw_tag_cparams(
                        al_cdr(Ps),
                        al_wrap((Idx + 1)),
                        Orig,
                        Cam,
                        al_cons([Pn, Pt, F2], Acc),
                        true
                    );
                false -> xa_air_pwf_ptw_tag_cparams(al_cdr(Ps), al_wrap((Idx + 1)), Orig, Cam, al_cons(P, Acc), Chg)
            end
    end.

%% Apply sound whole-module constant-fixnum entry facts to non-escaping `mod-local` AIR-H functions in `pfns`
%% BEFORE H-to-L + Loop BCE so `xa-air-opt-loop-b0-lp` folds `lv_b0` to `(imm-i (* k 8))` on the first pass.
%% When block 0 is a loop header, prepends `ptwc_pre0` materializing `(h.const (i k))` so backedges stay un-narrowed.
xa_air_pwf_ptw_apply_cargs(Fns, Esc, Cam, Wtbl, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            WpPin = case (not (Wtbl =:= nil orelse Wtbl =:= [])) of
                true ->
                    begin
                        We = xa_sb_get_val(Nm, Wtbl),
                        ((not (We =:= nil orelse We =:= [])) andalso is_list(al_at(We, 1)))
                    end;
                false -> nil
            end,
            Blks = case (maps:is_key(Nm, Esc) orelse al_truthy(WpPin)) of
                true -> nil;
                false -> xa_air_fn_blocks(Fn)
            end,
            Nb = case (is_tuple(Blks) andalso element(1, Blks) =:= al_vec) of
                true -> al_len(Blks);
                false -> 0
            end,
            Ok = case (Nb >= 1) of
                true ->
                    case (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "h-final"))) of
                        true ->
                            case al_truthy(xa_air_pwf_ptw_no_self_call_p(Blks, 0, Nb, Nm)) of
                                true ->
                                    ((not maps:is_key("ptwc_pre0", xa_air_fn_blkidx(Fn))) andalso
                                        (not al_truthy(xa_air_pwf_ptw_has_ptwc_p(maps:keys(xa_air_fn_valtbl(Fn))))));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case (not al_truthy(Ok)) of
                true -> xa_air_pwf_ptw_apply_cargs(al_cdr(Fns), Esc, Cam, Wtbl, al_cons(Fn, Acc));
                false ->
                    B0 = al_at(Blks, 0),
                    B0n = xa_air_blk_name(B0),
                    case (not al_truthy(xa_air_pwf_ptw_b0_reentered_p(Blks, 0, Nb, B0n))) of
                        true ->
                            Pr = xa_air_pwf_ptw_tag_cparams(xa_air_blk_params(B0), 0, Nm, Cam, nil, nil),
                            case (not al_truthy(al_cdr(Pr))) of
                                true -> xa_air_pwf_ptw_apply_cargs(al_cdr(Fns), Esc, Cam, Wtbl, al_cons(Fn, Acc));
                                false ->
                                    Nb0 = xa_air_mk_blk(
                                        xa_air_blk_id(B0),
                                        B0n,
                                        al_car(Pr),
                                        xa_air_blk_insts(B0),
                                        xa_air_blk_term(B0),
                                        xa_air_blk_attrs(B0)
                                    ),
                                    Nblks = vec_set(Blks, 0, Nb0),
                                    Fn1 = xa_air_mk_fn(
                                        Nm,
                                        al_car(Pr),
                                        xa_air_fn_rets(Fn),
                                        xa_air_fn_effects(Fn),
                                        xa_air_fn_caps(Fn),
                                        Nblks,
                                        #{},
                                        nil,
                                        #{},
                                        xa_air_fn_attrs(Fn)
                                    ),
                                    xa_air_pwf_ptw_apply_cargs(
                                        al_cdr(Fns),
                                        Esc,
                                        Cam,
                                        Wtbl,
                                        al_cons(xa_air_opt_rebuild_fn(Fn1, Nblks), Acc)
                                    )
                            end;
                        false ->
                            Cp = xa_air_pwf_ptw_cpre_build(xa_air_blk_params(B0), 0, Nm, Cam, nil, nil, nil, nil),
                            case (not al_truthy(al_nth(3, Cp))) of
                                true -> xa_air_pwf_ptw_apply_cargs(al_cdr(Fns), Esc, Cam, Wtbl, al_cons(Fn, Acc));
                                false ->
                                    Pre = xa_air_mk_blk(
                                        0,
                                        "ptwc_pre0",
                                        al_nth(0, Cp),
                                        xa_air_list_to_vec(al_nth(1, Cp)),
                                        xa_air_mk_term("jump", [['blk-ref', B0n, al_nth(2, Cp)]], nil, nil),
                                        nil
                                    ),
                                    Nblks_1 = xa_air_list_to_vec(al_cons(Pre, xa_air_pwf_ptw_shift1(Blks, 0, Nb, nil))),
                                    Fn1_1 = xa_air_mk_fn(
                                        Nm,
                                        al_nth(0, Cp),
                                        xa_air_fn_rets(Fn),
                                        xa_air_fn_effects(Fn),
                                        xa_air_fn_caps(Fn),
                                        Nblks_1,
                                        #{},
                                        nil,
                                        #{},
                                        xa_air_fn_attrs(Fn)
                                    ),
                                    xa_air_pwf_ptw_apply_cargs(
                                        al_cdr(Fns),
                                        Esc,
                                        Cam,
                                        Wtbl,
                                        al_cons(xa_air_opt_rebuild_fn(Fn1_1, Nblks_1), Acc)
                                    )
                            end
                    end
            end
    end.

%% Collect direct `call`/`tailcall` targets of AIR-H block instructions into list `acc`.
% local
xa_air_pwf_ptw_h_cs_insts(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = xa_air_pwf_op(Ins),
            Args = xa_air_inst_args(Ins),
            Cn = case ((Op =:= "call") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                false -> nil
            end,
            xa_air_pwf_ptw_h_cs_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case (Cn =:= nil orelse Cn =:= []) of
                    true -> Acc;
                    false -> al_cons(Cn, Acc)
                end
            )
    end.

%% Collect direct `call`/`tailcall` targets across all blocks of AIR-H function `fn`.
% local
xa_air_pwf_ptw_h_cs_blks(Blks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = al_at(Blks, B),
            Ins = xa_air_blk_insts(Blk),
            A1 = xa_air_pwf_ptw_h_cs_insts(Ins, 0, xa_air_v_ninsts(Ins), Acc),
            Term = xa_air_blk_term(Blk),
            Top = case (Term =:= nil orelse Term =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Term))
            end,
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            Cn = case ((Top =:= "tailcall") andalso
                (is_list(Targs) andalso Targs =/= []) andalso
                (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym')) of
                true -> al_str(xa_air_v_op_arg1(al_car(Targs)));
                false -> nil
            end,
            xa_air_pwf_ptw_h_cs_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                case (Cn =:= nil orelse Cn =:= []) of
                    true -> A1;
                    false -> al_cons(Cn, A1)
                end
            )
    end.

%% True when AIR-H block instructions have no obvious allocation/mutation ops.
% local
xa_air_pwf_ptw_h_ro_insts_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Op = xa_air_pwf_op(xa_air_v_inst_at(Insts, I)),
            case ((Op =:= "h.alloc") orelse
                (Op =:= "l.alloc") orelse
                (Op =:= "l.store") orelse
                (Op =:= "l.storex") orelse
                (Op =:= "l.store.wb") orelse
                (Op =:= "call.ind") orelse
                (Op =:= "call.clo") orelse
                (Op =:= "h.box") orelse
                (Op =:= "h.cons") orelse
                (Op =:= "h.make-vec")) of
                true -> nil;
                false -> xa_air_pwf_ptw_h_ro_insts_p(Insts, al_wrap((I + 1)), N)
            end
    end.

%% True when AIR-H function blocks have no handlers or obvious allocation/mutation ops.
% local
xa_air_pwf_ptw_h_ro_blks_p(Blks, B, Nb) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blks, B),
            Ins = xa_air_blk_insts(Blk),
            case (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) orelse
                (not al_truthy(xa_air_pwf_ptw_h_ro_insts_p(Ins, 0, xa_air_v_ninsts(Ins))))) of
                true -> nil;
                false -> xa_air_pwf_ptw_h_ro_blks_p(Blks, al_wrap((B + 1)), Nb)
            end
    end.

%% Index AIR-H functions by name in map `acc`.
% local
xa_air_pwf_ptw_h_map(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false -> xa_air_pwf_ptw_h_map(al_cdr(Fns), al_put(Acc, xa_air_fn_name(al_car(Fns)), al_car(Fns)))
    end.

%% Forward BFS adding pure read-only AIR-H callees to `sel` so PTW `ro-fns` sees them.
% local
xa_air_pwf_ptw_fwd_bfs(Wl, Fmap, Sel, Budget) ->
    case ((Wl =:= nil orelse Wl =:= []) orelse (Budget =< 0)) of
        true -> Sel;
        false ->
            Fn = maps:get(al_car(Wl), Fmap, nil),
            case (Fn =:= nil orelse Fn =:= []) of
                true -> xa_air_pwf_ptw_fwd_bfs(al_cdr(Wl), Fmap, Sel, Budget);
                false ->
                    Blks = xa_air_fn_blocks(Fn),
                    Cs = xa_air_pwf_ptw_h_cs_blks(Blks, 0, al_len(Blks), nil),
                    xa_air_pwf_ptw_fwd_push(Cs, al_cdr(Wl), Fmap, Sel, Budget)
            end
    end.

%% Enqueue unseen read-only candidate callees from `cs` into `sel` and `wl`.
% local
xa_air_pwf_ptw_fwd_push(Cs, Wl, Fmap, Sel, Budget) ->
    case ((Cs =:= nil orelse Cs =:= []) orelse (Budget =< 0)) of
        true -> xa_air_pwf_ptw_fwd_bfs(Wl, Fmap, Sel, Budget);
        false ->
            C = al_car(Cs),
            Cfn = case maps:is_key(C, Sel) of
                true -> nil;
                false -> maps:get(C, Fmap, nil)
            end,
            Ok = case (not (Cfn =:= nil orelse Cfn =:= [])) of
                true ->
                    case (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Cfn), "acr-preempt"))) of
                        true ->
                            begin
                                Bs = xa_air_fn_blocks(Cfn),
                                case (is_tuple(Bs) andalso element(1, Bs) =:= al_vec) of
                                    true ->
                                        case (al_len(Bs) > 0) of true -> xa_air_pwf_ptw_h_ro_blks_p(Bs, 0, al_len(Bs)); false -> nil end;
                                    false -> nil
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case al_truthy(Ok) of
                true ->
                    xa_air_pwf_ptw_fwd_push(
                        al_cdr(Cs),
                        al_cons(C, Wl),
                        Fmap,
                        al_put(Sel, C, true),
                        al_wrap((Budget - 1))
                    );
                false -> xa_air_pwf_ptw_fwd_push(al_cdr(Cs), Wl, Fmap, Sel, Budget)
            end
    end.

%% Selective module-wide PTW pre-pass for parallel M4b `-O2` builds: pre-screens AIR-H functions in O(insts), tags
%% closed-world constant-fixnum entry args before lowering, lowers only the packed-vector FBIP closure, runs
%% `xa-air-ptw-mod-pass-safe`, promotes `sv-nomv`, and returns `(list hfuncs nil nil)` when zero twins remain.
xa_air_pwf_ptw_par_prep(Hfuncs, DataKinds, ModData, Flm0) ->
    Sc = xa_air_pwf_ptw_scan_all(Hfuncs, #{}, #{}, nil),
    Seeds = al_nth(2, Sc),
    case (Seeds =:= nil orelse Seeds =:= []) of
        true -> [Hfuncs, nil, nil];
        false ->
            AllM = al_nth(0, Sc),
            Sel0 = xa_air_pwf_ptw_bfs(Seeds, al_nth(1, Sc), AllM, Flm0, #{}),
            Sel = case (al_len(Sel0) =:= 0) of
                true -> Sel0;
                false -> xa_air_pwf_ptw_fwd_bfs(maps:keys(Sel0), xa_air_pwf_ptw_h_map(Hfuncs, #{}), Sel0, 64)
            end,
            case (al_len(Sel) =:= 0) of
                true -> [Hfuncs, nil, nil];
                false ->
                    Pt = xa_air_pwf_ptw_part(Hfuncs, Sel, nil, nil),
                    Esc0 = xa_air_pwf_ptw_esc_data(ModData, #{}),
                    Pfns = case (Esc0 =:= overflow) of
                        true -> al_car(Pt);
                        false ->
                            Ca = xa_air_pwf_ptw_scan_cargs(Hfuncs, Esc0, #{}),
                            xa_air_pwf_ptw_apply_cargs(al_car(Pt), al_car(Ca), al_cdr(Ca), xa_air_wproof_tbl(DataKinds), nil)
                    end,
                    Tg = xa_air_opt_par_tag_all(Pfns, 0, nil, 0),
                    Pre = case ((al_nth(1, Tg) < 16) orelse (al_nth(2, Tg) < 200)) of
                        true -> xa_air_opt_hl_fns_loop(Pfns, DataKinds, nil, nil);
                        false ->
                            NBks = case (al_nth(1, Tg) >= 128) of
                                true -> 32;
                                false -> xa_air_choose_nchunks(al_nth(1, Tg), nil)
                            end,
                            Bks = xa_air_opt_par_lpt_buckets(al_nth(0, Tg), NBks),
                            Ts = xa_air_opt_par_mk_tasks(Bks, [DataKinds], nil),
                            M = xa_air_opt_par_merge_res(pmap_vec('xa-air-opt-hl-par-chunk', Ts)),
                            xa_air_opt_par_strip_idx(al_cdr(M), nil)
                    end,
                    Mid = xa_air_ptw_mod_pass_safe(Pre, ModData),
                    case (Mid =:= Pre) of
                        true -> [Hfuncs, nil, nil];
                        false ->
                            Keep = xa_air_pwf_ptw_chained(Mid, xa_air_pwf_ptw_twin_set(Mid, AllM, #{}), #{}),
                            case (al_len(Keep) =:= 0) of
                                true -> [Hfuncs, nil, nil];
                                false ->
                                    Mk = xa_air_pwf_ptw_filter_mark(Mid, AllM, Keep, xa_air_pwf_ptw_fn_map(Pre, #{}), nil, nil),
                                    Lfns1 = xa_air_ipa_svnm_promote_x64(al_car(Mk)),
                                    [al_cdr(Pt), Lfns1, al_cdr(Mk)]
                            end
                    end
            end
    end.

%% Collect cloned `l.sar(_, 3)` index names from BCE checks `cks` whose preheader proved `>= 0` and no overflow.
% local
xa_air_opt_l_cks_set(Cks, Vmap, Fx, Acc) ->
    case (Cks =:= nil orelse Cks =:= []) of
        true -> Acc;
        false ->
            Ck = al_car(Cks),
            Cn = al_nth(1, Ck),
            Sp = al_nth(3, Ck),
            Ok = case (al_nth(1, Sp) =:= x) of
                true ->
                    case al_truthy(al_nth(2, Sp)) of
                        true ->
                            (xa_air_opt_loop_def_op([var, Cn], Fx) =:= "l.ult");
                        false -> nil
                    end;
                false -> nil
            end,
            Ca = case al_truthy(Ok) of
                true -> xa_air_opt_loop_def_args([var, Cn], Fx);
                false -> nil
            end,
            Mv = case ((is_list(Ca) andalso Ca =/= []) andalso (xa_air_v_op_tag(al_car(Ca)) =:= var)) of
                true -> maps:get(xa_air_v_op_arg1(al_car(Ca)), Vmap, nil);
                false -> nil
            end,
            Iv = case is_list(Mv) of
                true -> Mv;
                false -> case ((is_list(Mv) andalso Mv =/= []) andalso (xa_air_v_op_tag(Mv) =:= var)) of
                    true -> xa_air_v_op_arg1(Mv);
                    false -> nil
                end
            end,
            xa_air_opt_l_cks_set(
                al_cdr(Cks),
                Vmap,
                Fx,
                case is_list(Iv) of
                    true -> al_put(Acc, Iv, true);
                    false -> Acc
                end
            )
    end.

%% Record constant multiple-of-8 `l.add`/`l.sub` offsets across cloned instructions `insts[i..n)` into `am`.
% local
% -spec xa_air_opt_l_cks_add_insts(list(), integer(), integer(), any()) -> any().
xa_air_opt_l_cks_add_insts(Insts, I, N, Am) ->
    case (I >= N) of
        true -> Am;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            Ok = (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "i64") andalso
                (is_list(As) andalso As =/= []) andalso
                al_pairp(al_cdr(As)) andalso
                al_null(al_cdr(al_cdr(As)))),
            Pair = case (not al_truthy(Ok)) of
                true -> nil;
                false ->
                    A0 = al_nth(0, As),
                    A1 = al_nth(1, As),
                    case ((Op =:= "l.add") andalso
                        (xa_air_v_op_tag(A0) =:= var) andalso
                        (xa_air_v_op_tag(A1) =:= 'imm-i')) of
                        true -> al_cons(xa_air_v_op_arg1(A0), xa_air_v_op_arg1(A1));
                        false -> case ((Op =:= "l.add") andalso
                            (xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                            (xa_air_v_op_tag(A1) =:= var)) of
                            true -> al_cons(xa_air_v_op_arg1(A1), xa_air_v_op_arg1(A0));
                            false -> case ((Op =:= "l.sub") andalso
                                (xa_air_v_op_tag(A0) =:= var) andalso
                                (xa_air_v_op_tag(A1) =:= 'imm-i')) of
                                true -> K = xa_air_v_op_arg1(A1),
                                case (is_number(K) andalso (not is_float(K)) andalso al_truthy(xa_air_l_fixnum_fits(K))) of
                                    true -> al_cons(xa_air_v_op_arg1(A0), (0 - K));
                                    false -> nil
                                end;
                                false -> nil
                            end
                        end
                    end
            end,
            xa_air_opt_l_cks_add_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case ((is_list(Pair) andalso Pair =/= []) andalso
                    is_number(al_cdr(Pair)) andalso
                    (not is_float(al_cdr(Pair))) andalso
                    al_truthy(xa_air_l_fixnum_fits(al_cdr(Pair))) andalso
                    (al_mod(al_cdr(Pair), 8) == 0) andalso
                    (al_cdr(Pair) >= -32768) andalso
                    (al_cdr(Pair) =< 32768)) of
                    true -> al_put(Am, xa_air_v_dst_name(al_car(Ds)), Pair);
                    false -> Am
                end
            )
    end.

%% Build block-name map and cloned `l.add`/`l.sub` offset map across `cblks`.
% local
xa_air_opt_l_cks_maps(Cblks, Bm, Am) ->
    case (Cblks =:= nil orelse Cblks =:= []) of
        true -> al_cons(Bm, Am);
        false ->
            Blk = al_car(Cblks),
            Ins = xa_air_blk_insts(Blk),
            xa_air_opt_l_cks_maps(
                al_cdr(Cblks),
                al_put(Bm, xa_air_blk_name(Blk), Blk),
                xa_air_opt_l_cks_add_insts(Ins, 0, al_len(Ins), Am)
            )
    end.

%% Resolve SSA variable `vn` through `am` up to `fuel` hops, returning `(root . k)` with `|8*k| <= 32768`.
% local
% -spec xa_air_opt_l_cks_resolve(any(), any(), integer(), integer()) -> any().
xa_air_opt_l_cks_resolve(Vn, Am, Off, Fuel) ->
    Hit = case (Fuel > 0) of
        true -> maps:get(Vn, Am, nil);
        false -> nil
    end,
    case (Hit =:= nil orelse Hit =:= []) of
        true -> al_cons(Vn, al_div(Off, 8));
        false ->
            Ns = (Off + al_cdr(Hit)),
            case ((Ns >= -32768) andalso (Ns =< 32768)) of
                true -> xa_air_opt_l_cks_resolve(al_car(Hit), Am, Ns, al_wrap((Fuel - 1)));
                false -> al_cons(Vn, al_div(Off, 8))
            end
    end.

%% Collect proven `(k_lo . k_hi)` intervals per `root` across `ck-set` `l.sar(_, 3)` defs in `insts[i..n)`.
% local
% -spec xa_air_opt_l_cks_bnds_insts(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_l_cks_bnds_insts(Insts, I, N, CkSet, Am, Bm) ->
    case (I >= N) of
        true -> Bm;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            Ok = ((Op =:= "l.sar") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "i64") andalso
                maps:is_key(xa_air_v_dst_name(al_car(Ds)), CkSet) andalso
                (is_list(As) andalso As =/= []) andalso
                al_pairp(al_cdr(As)) andalso
                al_null(al_cdr(al_cdr(As))) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)),
            case (not al_truthy(Ok)) of
                true -> xa_air_opt_l_cks_bnds_insts(Insts, al_wrap((I + 1)), N, CkSet, Am, Bm);
                false ->
                    Rk = xa_air_opt_l_cks_resolve(xa_air_v_op_arg1(al_nth(0, As)), Am, 0, 8),
                    Rt = al_car(Rk),
                    K = al_cdr(Rk),
                    Prev = maps:get(Rt, Bm, nil),
                    Nb = case (Prev =:= nil orelse Prev =:= []) of
                        true -> al_cons(K, K);
                        false ->
                            al_cons(case (K < al_car(Prev)) of
    true -> K;
    false -> al_car(Prev)
end, case (K > al_cdr(Prev)) of
    true -> K;
    false -> al_cdr(Prev)
end)
                    end,
                    xa_air_opt_l_cks_bnds_insts(Insts, al_wrap((I + 1)), N, CkSet, Am, al_put(Bm, Rt, Nb))
            end
    end.

%% Collect proven `(k_lo . k_hi)` intervals per `root` across all blocks of `cblks`.
% local
xa_air_opt_l_cks_bnds(Cblks, CkSet, Am, Bm) ->
    case (Cblks =:= nil orelse Cblks =:= []) of
        true -> Bm;
        false ->
            Ins = xa_air_blk_insts(al_car(Cblks)),
            xa_air_opt_l_cks_bnds(
                al_cdr(Cblks),
                CkSet,
                Am,
                xa_air_opt_l_cks_bnds_insts(Ins, 0, al_len(Ins), CkSet, Am, Bm)
            )
    end.

%% Rewrite any `(l.sar (l.add root 8*k) 3)` in `insts[i..n)` whose `k` lies inside a proven `[k_lo, k_hi]` interval
%% (`k_hi - k_lo <= 4096`) of `bnds` to `(l.add v0 (- k k0))`.
%% Soundness: `d1` proved `s_lo, s_hi in [0, INT64_MAX]` with `s_hi = s_lo + 8*(k_hi - k_lo)`, so every `k in [k_lo, k_hi]`
%% satisfies `0 <= s_lo <= root + 8*k <= s_hi <= INT64_MAX` with zero signed 64-bit wraparound possible.
% local
% -spec xa_air_opt_l_cks_rw_insts(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_cks_rw_insts(Insts, I, N, Bnds, Am, BaseM, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Insts
                end,
                BaseM,
                Chg
            ];
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            Ok = ((Op =:= "l.sar") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "i64") andalso
                (is_list(As) andalso As =/= []) andalso
                al_pairp(al_cdr(As)) andalso
                al_null(al_cdr(al_cdr(As))) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)),
            case (not al_truthy(Ok)) of
                true ->
                    xa_air_opt_l_cks_rw_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Bnds,
                        Am,
                        BaseM,
                        case al_truthy(Chg) of
                            true -> al_cons(Ins, Acc);
                            false -> Acc
                        end,
                        Chg
                    );
                false ->
                    Dn = xa_air_v_dst_name(al_car(Ds)),
                    Rk = xa_air_opt_l_cks_resolve(xa_air_v_op_arg1(al_nth(0, As)), Am, 0, 8),
                    Rt = al_car(Rk),
                    K = al_cdr(Rk),
                    Iv = maps:get(Rt, Bnds, nil),
                    InIv = ((is_list(Iv) andalso Iv =/= []) andalso
                        (al_car(Iv) < al_cdr(Iv)) andalso
                        ((al_cdr(Iv) - al_car(Iv)) =< 4096) andalso
                        (K >= al_car(Iv)) andalso
                        (K =< al_cdr(Iv))),
                    case (not al_truthy(InIv)) of
                        true ->
                            xa_air_opt_l_cks_rw_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Bnds,
                                Am,
                                BaseM,
                                case al_truthy(Chg) of
                                    true -> al_cons(Ins, Acc);
                                    false -> Acc
                                end,
                                Chg
                            );
                        false ->
                            Prev = maps:get(Rt, BaseM, nil),
                            case (Prev =:= nil orelse Prev =:= []) of
                                true ->
                                    xa_air_opt_l_cks_rw_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        Bnds,
                                        Am,
                                        al_put(BaseM, Rt, al_cons(Dn, K)),
                                        case al_truthy(Chg) of
                                            true -> al_cons(Ins, Acc);
                                            false -> Acc
                                        end,
                                        Chg
                                    );
                                false ->
                                    Diff = (K - al_cdr(Prev)),
                                    Nins = xa_air_mk_inst(
                                        Ds,
                                        "l.add",
                                        [[var, al_car(Prev)], ['imm-i', Diff]],
                                        xa_air_inst_facts(Ins),
                                        xa_air_inst_src(Ins),
                                        xa_air_inst_attrs(Ins)
                                    ),
                                    xa_air_opt_l_cks_rw_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        Bnds,
                                        Am,
                                        BaseM,
                                        al_cons(Nins, case al_truthy(Chg) of
                                            true -> Acc;
                                            false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                                        end),
                                        true
                                    )
                            end
                    end
            end
    end.

%% Partition `cblks` putting block named `fh` first so `xa-air-opt-blks-pri` roots dominators at `fh` (block 0).
% local
xa_air_opt_l_cks_fh0(Cblks, Fh, Fblk, Rest) ->
    case (Cblks =:= nil orelse Cblks =:= []) of
        true -> case (Fblk =:= nil orelse Fblk =:= []) of
            true -> nil;
            false -> al_cons(Fblk, lists:reverse(Rest))
        end;
        false -> case (xa_air_blk_name(al_car(Cblks)) =:= Fh) of
            true -> xa_air_opt_l_cks_fh0(al_cdr(Cblks), Fh, al_car(Cblks), Rest);
            false -> xa_air_opt_l_cks_fh0(al_cdr(Cblks), Fh, Fblk, al_cons(al_car(Cblks), Rest))
        end
    end.

%% Build block-index map `blk-name -> i` across vector `cvec[i..n)`.
% local
% -spec xa_air_opt_l_cks_bidx(list(), integer(), integer(), any()) -> any().
xa_air_opt_l_cks_bidx(Cvec, I, N, M) ->
    case (I >= N) of
        true -> M;
        false -> xa_air_opt_l_cks_bidx(Cvec, al_wrap((I + 1)), N, al_put(M, xa_air_blk_name(al_at(Cvec, I)), I))
    end.

%% Walk `rpo` inheriting dominating `base-m` from each block's immediate dominator (`idom`), rewriting ONLY blocks
%% dominated by the loop guard's continuing arm `cg` (never pre-guard header blocks where `iv == limit`).
% local
% -spec xa_air_opt_l_cks_rpo(any(), list(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_l_cks_rpo(Rpo, Cvec, Idom, Cg, Bnds, Am, Obm, Rwm) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Rwm;
        false ->
            B = al_car(Rpo),
            Blk = al_at(Cvec, B),
            Bn = xa_air_blk_name(Blk),
            Ins = xa_air_blk_insts(Blk),
            Par = case (B =:= 0) of
                true -> nil;
                false -> xa_sb_get_val(B, Idom)
            end,
            Ibm0 = case (Par =:= nil orelse Par =:= []) of
                true -> nil;
                false -> maps:get(Par, Obm, nil)
            end,
            Ibm = case (Ibm0 =:= nil orelse Ibm0 =:= []) of
                true -> #{};
                false -> Ibm0
            end,
            case (not al_truthy(xa_air_v_dom_p(Cg, B, Idom))) of
                true -> xa_air_opt_l_cks_rpo(al_cdr(Rpo), Cvec, Idom, Cg, Bnds, Am, al_put(Obm, B, Ibm), Rwm);
                false ->
                    R = xa_air_opt_l_cks_rw_insts(Ins, 0, al_len(Ins), Bnds, Am, Ibm, nil, nil),
                    Rwm1 = case al_truthy(al_nth(2, R)) of
                        true ->
                            al_put(Rwm, Bn, xa_air_mk_blk(
    xa_air_blk_id(Blk),
    Bn,
    xa_air_blk_params(Blk),
    al_nth(0, R),
    xa_air_blk_term(Blk),
    xa_air_blk_attrs(Blk)
));
                        false -> Rwm
                    end,
                    xa_air_opt_l_cks_rpo(al_cdr(Rpo), Cvec, Idom, Cg, Bnds, Am, al_put(Obm, B, al_nth(1, R)), Rwm1)
            end
    end.

%% Replace rewritten blocks in `cblks` preserving original block order.
% local
xa_air_opt_l_cks_apply(Cblks, Rwm, Acc) ->
    case (Cblks =:= nil orelse Cblks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_car(Cblks),
            Hit = maps:get(xa_air_blk_name(Blk), Rwm, nil),
            xa_air_opt_l_cks_apply(
                al_cdr(Cblks),
                Rwm,
                al_cons(case (Hit =:= nil orelse Hit =:= []) of
                    true -> Blk;
                    false -> Hit
                end, Acc)
            )
    end.

%% Inside a loop-versioned fast clone `cblks`, fold `(l.sar (l.add root 8*k) 3)` onto `(l.add v0 diff)` for `k`
%% inside proven `[k_lo, k_hi]` check intervals across blocks dominated by the guard's continuing arm `cgn`.
xa_air_opt_loop_fold_cks_sar(Cblks, Fh, Cgn, Cks, Vmap, Fx) ->
    CkSet = xa_air_opt_l_cks_set(Cks, Vmap, Fx, #{}),
    case ((al_len(CkSet) < 2) orelse (not is_list(Cgn))) of
        true -> Cblks;
        false ->
            Ms = xa_air_opt_l_cks_maps(Cblks, #{}, #{}),
            Am = al_cdr(Ms),
            Bnds = xa_air_opt_l_cks_bnds(Cblks, CkSet, Am, #{}),
            Ord = case (al_len(Bnds) =:= 0) of
                true -> nil;
                false -> xa_air_opt_l_cks_fh0(Cblks, Fh, nil, nil)
            end,
            case (Ord =:= nil orelse Ord =:= []) of
                true -> Cblks;
                false ->
                    Cvec = xa_air_list_to_vec(Ord),
                    Cidx = xa_air_opt_l_cks_bidx(Cvec, 0, al_len(Cvec), #{}),
                    Cg = maps:get(Cgn, Cidx, nil),
                    case (not is_number(Cg)) of
                        true -> Cblks;
                        false ->
                            Pri = xa_air_opt_blks_pri(Cvec, Cidx),
                            Rwm = xa_air_opt_l_cks_rpo(al_nth(1, Pri), Cvec, al_nth(2, Pri), Cg, Bnds, Am, #{}, #{}),
                            case (al_len(Rwm) =:= 0) of
                                true -> Cblks;
                                false -> xa_air_opt_l_cks_apply(Cblks, Rwm, nil)
                            end
                    end
            end
    end.

%% True when fact list `fs` contains a `(range lo hi)` proving `|lo|, |hi| <= lim`.
% local
xa_air_opt_l_range_within_p(Fs, Lim) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Fs)) andalso
            (al_str(al_car(al_car(Fs))) =:= "range") andalso
            al_pairp(al_cdr(al_car(Fs))) andalso
            al_pairp(al_cdr(al_cdr(al_car(Fs))))) of
            true -> Lo = al_nth(1, al_car(Fs)),
            Hi = al_nth(2, al_car(Fs)),
            case (is_number(Lo) andalso
                (not is_float(Lo)) andalso
                is_number(Hi) andalso
                (not is_float(Hi)) andalso
                (Lo >= (0 - Lim)) andalso
                (Hi =< Lim)) of
                true -> true;
                false -> xa_air_opt_l_range_within_p(al_cdr(Fs), Lim)
            end;
            false -> xa_air_opt_l_range_within_p(al_cdr(Fs), Lim)
        end
    end.

%% Record `i64` destination `dn` in `safe-m` when `ins` provably produces a value in `[-2^60, 2^60]` so `root + 8*k`
%% (`|8*k| <= 32768`) cannot overflow signed 64-bit `INT64_MAX`/`INT64_MIN`.
xa_air_opt_l_idx_safe_track(Op, Args, Dsts, SafeM, Valtbl) ->
    case (not ((is_list(Dsts) andalso Dsts =/= []) andalso
        al_null(al_cdr(Dsts)) andalso
        (xa_air_v_dst_type(al_car(Dsts)) =:= "i64"))) of
        true -> SafeM;
        false ->
            Dn = xa_air_v_dst_name(al_car(Dsts)),
            case ((Op =:= "l.zext") orelse (Op =:= "l.sext")) of
                true -> S = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')) of
                    true -> al_nth(1, Args);
                    false -> al_car(Args)
                end,
                Sty = case (S =:= nil orelse S =:= []) of
                    true -> "";
                    false -> al_str(xa_air_v_op_type(S, Valtbl))
                end,
                case ((Sty =:= "b1") orelse (Sty =:= "i8") orelse (Sty =:= "i16") orelse (Sty =:= "i32")) of
                    true -> al_put(SafeM, Dn, true);
                    false -> SafeM
                end;
                false -> case (((Op =:= "l.sar") orelse (Op =:= "l.shr")) andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    al_pairp(al_cdr(Args)) andalso
                    (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i')) of
                    true -> K = xa_air_v_op_arg1(al_nth(1, Args)),
                    case (is_number(K) andalso (not is_float(K)) andalso (K >= 3) andalso (K =< 63)) of
                        true -> al_put(SafeM, Dn, true);
                        false -> SafeM
                    end;
                    false -> case ((Op =:= "l.and") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                        true -> A0 = al_nth(0, Args),
                        A1 = al_nth(1, Args),
                        K_1 = case (xa_air_v_op_tag(A1) =:= 'imm-i') of
                            true -> xa_air_v_op_arg1(A1);
                            false -> case (xa_air_v_op_tag(A0) =:= 'imm-i') of
                                true -> xa_air_v_op_arg1(A0);
                                false -> nil
                            end
                        end,
                        case (is_number(K_1) andalso
                            (not is_float(K_1)) andalso
                            (K_1 >= 0) andalso
                            (K_1 =< 1125899906842624)) of
                            true -> al_put(SafeM, Dn, true);
                            false -> SafeM
                        end;
                        false -> case ((Op =:= "l.val.bits") andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                            true -> Fs = xa_air_v_val_facts(xa_air_v_op_arg1(al_car(Args)), Valtbl),
                            case (al_truthy(xa_air_opt_licm_tag_p(Fs, "fix")) andalso
                                al_truthy(xa_air_opt_l_range_within_p(Fs, 1125899906842624))) of
                                true -> al_put(SafeM, Dn, true);
                                false -> SafeM
                            end;
                            false -> SafeM
                        end
                    end
                end
            end
    end.

%% True when `root` is provably bounded away from `INT64_MAX`/`INT64_MIN` so `root + 8*k` (`|8*k| <= 32768`) cannot wrap.
% local
xa_air_opt_l_sar3_safe_root_p(Vn, SafeM, Valtbl) ->
    case maps:is_key(Vn, SafeM) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_opt_l_range_within_p(xa_air_v_val_facts(Vn, Valtbl), 1125899906842624)
    end.

%% Extracts `(root-var . k)` when `ins` is `(= (d i64) (l.sar (var s) (imm-i 3)))` with `s` in `add-m` (k8 mod 8 == 0)
%% or directly `(s . 0)`, enabling intra-block sibling `l.loadx`/`l.storex` index displacement folding.
xa_air_opt_l_idx_sar3_entry(Args, AddM, Valtbl) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_null(al_cdr(al_cdr(Args))) andalso
        (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
        (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
        (xa_air_v_op_arg1(al_nth(1, Args)) =:= 3))) of
        true -> nil;
        false ->
            Snm = xa_air_v_op_arg1(al_nth(0, Args)),
            Hit = maps:get(Snm, AddM, nil),
            case ((not (Hit =:= nil orelse Hit =:= [])) andalso
                (not (al_car(Hit) =:= shl)) andalso
                (al_mod(al_cdr(Hit), 8) == 0) andalso
                (al_cdr(Hit) >= -32768) andalso
                (al_cdr(Hit) =< 32768)) of
                true -> al_cons(al_car(Hit), al_div(al_cdr(Hit), 8));
                false -> case al_truthy(xa_air_v_type_is_p(xa_air_v_val_type(Snm, Valtbl), "i64")) of
                    true -> al_cons(Snm, 0);
                    false -> nil
                end
            end
    end.

%% Folds a sibling `l.loadx`/`l.storex` whose index is `l.sar(l.add(root, 8*k), 3)` onto an earlier in-block
%% access on `(base, root)` at `idx0 = l.sar(l.add(root, 8*k0), 3)` with `0 <= k - k0 <= 511` and `nd` in `0..4095`.
%% Soundness: `sc == 8` is exact mod 2^64 unconditionally; `sc in {1, 2, 4}` requires `root` provably non-overflowing.
%% Returns `(rewritten-or-nil . updated-bsar-m)`.
xa_air_opt_l_idx_fold_sar3(Ins, Op, Args, Sar3M, BsarM, SafeM, Valtbl) ->
    IsSt = (Op =:= "l.storex"),
    N = xa_list_len(Args),
    MinN = case al_truthy(IsSt) of
        true -> 5;
        false -> 4
    end,
    MaxN = case al_truthy(IsSt) of
        true -> 6;
        false -> 5
    end,
    case ((N < MinN) orelse
        (N > MaxN) orelse
        (not (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-type')) orelse
        (not (xa_air_v_op_tag(al_nth(1, Args)) =:= var)) orelse
        (not (xa_air_v_op_tag(al_nth(2, Args)) =:= var)) orelse
        (not (xa_air_v_op_tag(al_nth(3, Args)) =:= 'imm-i'))) of
        true -> al_cons(nil, BsarM);
        false ->
            IdxNm = xa_air_v_op_arg1(al_nth(2, Args)),
            Sh = maps:get(IdxNm, Sar3M, nil),
            Sc = xa_air_v_op_arg1(al_nth(3, Args)),
            D = case (N =:= MinN) of
                true -> 0;
                false -> case (xa_air_v_op_tag(al_nth(4, Args)) =:= 'imm-i') of
                    true -> xa_air_v_op_arg1(al_nth(4, Args));
                    false -> nil
                end
            end,
            case ((Sh =:= nil orelse Sh =:= []) orelse
                (D =:= nil orelse D =:= []) orelse
                (not is_number(Sc)) orelse
                is_float(Sc) orelse
                (not al_truthy(xa_air_l_fixnum_fits(Sc))) orelse
                (not is_number(D)) orelse
                is_float(D) orelse
                (not ((Sc =:= 1) orelse (Sc =:= 2) orelse (Sc =:= 4) orelse (Sc =:= 8))) orelse
                ((not (Sc =:= 8)) andalso
                    (not al_truthy(xa_air_opt_l_sar3_safe_root_p(al_car(Sh), SafeM, Valtbl))))) of
                true -> al_cons(nil, BsarM);
                false ->
                    Key = (xa_air_v_op_arg1(al_nth(1, Args)) ++ (" " ++ al_car(Sh))),
                    Prev = maps:get(Key, BsarM, nil),
                    case (Prev =:= nil orelse Prev =:= []) of
                        true -> al_cons(nil, al_put(BsarM, Key, al_cons(IdxNm, al_cdr(Sh))));
                        false ->
                            Diff = (al_cdr(Sh) - al_cdr(Prev)),
                            case ((Diff < 0) orelse (Diff > 511)) of
                                true -> al_cons(nil, BsarM);
                                false ->
                                    Nd = (D + (Diff * Sc)),
                                    case ((Nd >= 0) andalso (Nd =< 4095)) of
                                        true ->
                                            Nargs = case al_truthy(IsSt) of
                                                true ->
                                                    [
                                                        al_nth(0, Args),
                                                        al_nth(1, Args),
                                                        [var, al_car(Prev)],
                                                        al_nth(3, Args),
                                                        ['imm-i', Nd],
                                                        case (N =:= 6) of
                                                            true -> al_nth(5, Args);
                                                            false -> al_nth(4, Args)
                                                        end
                                                    ];
                                                false -> [al_nth(0, Args), al_nth(1, Args), [var, al_car(Prev)], al_nth(3, Args), ['imm-i', Nd]]
                                            end,
                                            al_cons(xa_air_mk_inst(
    case al_truthy(IsSt) of
        true -> nil;
        false -> xa_air_inst_dsts(Ins)
    end,
    Op,
    Nargs,
    xa_air_inst_facts(Ins),
    xa_air_inst_src(Ins),
    xa_air_inst_attrs(Ins)
), BsarM);
                                        false -> al_cons(nil, BsarM)
                                    end
                            end
                    end
            end
    end.

%% True when `op` is a pure single-result integer comparison that sets CPU flags for `l.select` fusion.
% local
xa_air_opt_l_scmp_op_p(Op) ->
    ((Op =:= "l.eq") orelse
        (Op =:= "l.ne") orelse
        (Op =:= "l.lt") orelse
        (Op =:= "l.le") orelse
        (Op =:= "l.gt") orelse
        (Op =:= "l.ge") orelse
        (Op =:= "l.ult") orelse
        (Op =:= "l.ule") orelse
        (Op =:= "l.ugt") orelse
        (Op =:= "l.uge")).

%% True when `op` is a pure non-trapping `i64` ALU op safe to hoist above a preceding comparison without changing semantics.
% local
xa_air_opt_l_pure_alu_p(Op) ->
    ((Op =:= "l.sar") orelse
        (Op =:= "l.shr") orelse
        (Op =:= "l.shl") orelse
        (Op =:= "l.add") orelse
        (Op =:= "l.sub") orelse
        (Op =:= "l.val.bits") orelse
        (Op =:= "l.zext") orelse
        (Op =:= "l.sext")).

%% True when operand list `args` mentions SSA variable `vn`.
% local
xa_air_opt_l_args_use_p(Args, Vn) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(Args)) =:= var) andalso (xa_air_v_op_arg1(al_car(Args)) =:= Vn)) of
            true -> true;
            false -> xa_air_opt_l_args_use_p(al_cdr(Args), Vn)
        end
    end.

%% True when `ins` is a single-result `l.select` reading boolean `cnm` as its condition.
% local
xa_air_opt_l_sel_uses_p(Ins, Cnm) ->
    Args = xa_air_inst_args(Ins),
    ((xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.select") andalso
        (is_list(Args) andalso Args =/= []) andalso
        (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
        (xa_air_v_op_arg1(al_car(Args)) =:= Cnm)).

%% Sink a single-result comparison (plus its immediately preceding `l.and` when fused into `test`) across one
%% intervening pure `i64` ALU instruction (`l.sar`/`l.add`/...) so x86-64/AArch64 fuses `test/cmp` + `cmov`.
% -spec xa_air_opt_l_sink_cmp_sel(list(), integer(), integer(), any(), any()) -> any().
xa_air_opt_l_sink_cmp_sel(Insts, I, N, Acc, Chg) ->
    case (I >= N) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Insts
end, Chg);
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            Dsts = xa_air_inst_dsts(Ins),
            CanSwap = case (al_wrap((I + 2)) < N) of
                true ->
                    case al_truthy(xa_air_opt_l_scmp_op_p(Op)) of
                        true ->
                            case (is_list(Dsts) andalso Dsts =/= []) of
                                true ->
                                    case al_null(al_cdr(Dsts)) of
                                        true ->
                                            case (xa_air_v_dst_type(al_car(Dsts)) =:= "b1") of
                                                true ->
                                                    begin
                                                        Cnm = xa_air_v_dst_name(al_car(Dsts)),
                                                        I1 = al_at(Insts, al_wrap((I + 1))),
                                                        Op1 = xa_air_opt_licm_opstr(xa_air_inst_op(I1)),
                                                        D1 = xa_air_inst_dsts(I1),
                                                        I2 = al_at(Insts, al_wrap((I + 2))),
                                                        case al_truthy(xa_air_opt_l_pure_alu_p(Op1)) of
                                                            true ->
                                                                case (is_list(D1) andalso D1 =/= []) of
                                                                    true ->
                                                                        case al_null(al_cdr(D1)) of
                                                                            true ->
                                                                                case al_truthy(xa_air_opt_l_sel_uses_p(I2, Cnm)) of
                                                                                    true ->
                                                                                        ((not al_truthy(xa_air_opt_l_args_use_p(xa_air_inst_args(I1), Cnm))) andalso
                                                                                            (not al_truthy(xa_air_opt_l_args_use_p(xa_air_inst_args(Ins), xa_air_v_dst_name(al_car(D1))))));
                                                                                    false -> nil
                                                                                end;
                                                                            false -> nil
                                                                        end;
                                                                    false -> nil
                                                                end;
                                                            false -> nil
                                                        end
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case (not al_truthy(CanSwap)) of
                true ->
                    xa_air_opt_l_sink_cmp_sel(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        case al_truthy(Chg) of
                            true -> al_cons(Ins, Acc);
                            false -> Acc
                        end,
                        Chg
                    );
                false ->
                    I1_1 = al_at(Insts, al_wrap((I + 1))),
                    T1 = xa_air_v_dst_name(al_car(xa_air_inst_dsts(I1_1))),
                    PrevAcc = case al_truthy(Chg) of
                        true -> Acc;
                        false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                    end,
                    PullAnd = case (is_list(PrevAcc) andalso PrevAcc =/= []) of
                        true ->
                            case ((Op =:= "l.eq") orelse (Op =:= "l.ne")) of
                                true ->
                                    begin
                                        Ip = al_car(PrevAcc),
                                        Dp = xa_air_inst_dsts(Ip),
                                        case (xa_air_opt_licm_opstr(xa_air_inst_op(Ip)) =:= "l.and") of
                                            true ->
                                                case (is_list(Dp) andalso Dp =/= []) of
                                                    true ->
                                                        case al_null(al_cdr(Dp)) of
                                                            true ->
                                                                begin
                                                                    Vp = xa_air_v_dst_name(al_car(Dp)),
                                                                    case al_truthy(xa_air_opt_l_args_use_p(xa_air_inst_args(Ins), Vp)) of
                                                                        true ->
                                                                            ((not al_truthy(xa_air_opt_l_args_use_p(xa_air_inst_args(I1_1), Vp))) andalso
                                                                                (not al_truthy(xa_air_opt_l_args_use_p(xa_air_inst_args(Ip), T1))));
                                                                        false -> nil
                                                                    end
                                                                end;
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    case al_truthy(PullAnd) of
                        true ->
                            xa_air_opt_l_sink_cmp_sel(
                                Insts,
                                al_wrap((I + 2)),
                                N,
                                [Ins | [al_car(PrevAcc) | al_cons(I1_1, al_cdr(PrevAcc))]],
                                true
                            );
                        false -> xa_air_opt_l_sink_cmp_sel(Insts, al_wrap((I + 2)), N, [Ins | al_cons(I1_1, PrevAcc)], true)
                    end
            end
    end.

%% Direct AIR-L regression probe for `xa-air-opt-l-idx-fold-sar3` overflow soundness: parses `src`, runs
%% `xa-air-opt-l-idx-disp-fn`, and returns the printed AIR-L of its first function.
xa_air_opt_l_idx_sar3_probe(Src) ->
    Pr = xa_air_parse_str(Src),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> ("PARSE-ERR:" ++ al_cdr(Pr));
        false ->
            _Th1 = Pr,
            _Th2 = al_cdr(_Th1),
            _Th3 = xa_air_mod_funcs(_Th2),
            _Th4 = al_car(_Th3),
            _Th5 = xa_air_opt_l_idx_disp_fn(_Th4),
            xa_air_print_fn(_Th5)
    end.

%% Build a list of `n` zeros prepended to `tail` for `xa-air-pwf-ptw-esc-data-probe`.
% local
% -spec xa_air_pwf_ptw_esc_mklist(integer(), any()) -> any().
xa_air_pwf_ptw_esc_mklist(N, Tail) ->
    case (N =< 0) of
        true -> Tail;
        false -> xa_air_pwf_ptw_esc_mklist(al_wrap((N - 1)), al_cons(0, Tail))
    end.

%% Direct regression probe for `xa-air-pwf-ptw-esc-data`: returns `'overflow` on a `n`-element quoted list or
%% whether symbol `target` is marked escaped in a small quoted table.
xa_air_pwf_ptw_esc_data_probe(N, Target) ->
    Xs = xa_air_pwf_ptw_esc_mklist(N, [Target]),
    R = xa_air_pwf_ptw_esc_data([["d0", "list", Xs]], #{}),
    case (R =:= overflow) of
        true -> overflow;
        false -> case maps:is_key(Target, R) of
            true -> escaped;
            false -> missed
        end
    end.

%% Collect deduplicated `rt_clo_*` references across `lmod` and `cmod` reusing an already-built `bclo-tbl`.
% local
xa_air_m4b_collect_bclo_refs_tbl(Lmod, Cmod, Tbl) ->
    R0 = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> [#{}];
        false -> xa_air_rt_collect_fns_bclos(xa_air_mod_funcs(Lmod), Tbl, #{}, nil)
    end,
    R1 = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> R0;
        false -> xa_air_rt_scan_sexp_bclos(xa_air_mod_data(Lmod), Tbl, al_car(R0), al_cdr(R0))
    end,
    R2 = case (Cmod =:= nil orelse Cmod =:= []) of
        true -> R1;
        false -> xa_air_rt_scan_sexp_bclos(xa_cmod_xcmdata(Cmod), Tbl, al_car(R1), al_cdr(R1))
    end,
    R3 = case (Cmod =:= nil orelse Cmod =:= []) of
        true -> R2;
        false -> xa_air_rt_scan_sexp_bclos(xa_cmod_xcmquos(Cmod), Tbl, al_car(R2), al_cdr(R2))
    end,
    lists:reverse(al_cdr(R3)).

%% Mark any `imm-sym` (and its checked wproof fallback partner) in operand worklist `stk` as escaped in `esc-m`.
% local
xa_air_m4b_kds_esc_ops(Stk, EscM) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> EscM;
        false ->
            A = al_car(Stk),
            R = al_cdr(Stk),
            Tg = xa_air_v_op_tag(A),
            case (Tg =:= 'imm-sym') of
                true -> S = al_str(xa_air_v_op_arg1(A)),
                Pt = xa_air_wproof_partner(S),
                E1 = al_put(EscM, S, true),
                xa_air_m4b_kds_esc_ops(
                    R,
                    case (Pt =:= nil orelse Pt =:= []) of
                        true -> E1;
                        false -> al_put(E1, Pt, true)
                    end
                );
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_m4b_kds_esc_ops(xa_append_fast(xa_air_v_op_arg2(A), R), EscM);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_m4b_kds_esc_ops(al_cons(al_nth(2, A), R), EscM);
                        false -> xa_air_m4b_kds_esc_ops(R, EscM)
                    end
                end
            end
    end.

%% Collect constant integer values defined locally in a caller block (exact mirror of `xa-air-opt-kd-caller-consts`).
% local
% -spec xa_air_m4b_kds_consts(list(), integer(), integer(), any()) -> any().
xa_air_m4b_kds_consts(Insts, I, N, Cm) ->
    case (I >= N) of
        true -> Cm;
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            Dn = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            Dty = case (Dn =:= nil orelse Dn =:= []) of
                true -> "";
                false -> al_str(xa_air_v_dst_type(al_car(Dsts)))
            end,
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Tag0P = xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(Ins), "tag0"),
            Ncm = case (Dn =:= nil orelse Dn =:= []) of
                true -> Cm;
                false -> case ((Op =:= "h.const") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= 'imm-i') andalso
                    al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_car(Args))))) of
                    true -> W = (8 * xa_air_v_op_arg1(al_car(Args))),
                    al_put(Cm, Dn, al_cons(W, W));
                    false -> case ((Op =:= "l.add") andalso
                        (Dty =:= "i64") andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        al_pairp(al_cdr(Args)) andalso
                        (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-i') andalso
                        (al_nth(1, Args) =:= ['imm-i', 0])) of
                        true -> W_1 = xa_air_opt_kb_wrap(xa_air_v_op_arg1(al_nth(0, Args))),
                        al_put(Cm, Dn, al_cons(W_1, W_1));
                        false -> case ((Op =:= "l.fix.word") andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            (xa_air_v_op_tag(al_car(Args)) =:= 'imm-i')) of
                            true -> W0 = xa_air_opt_kb_wrap(xa_air_v_op_arg1(al_car(Args))),
                            W_2 = case al_truthy(Tag0P) of
                                true -> W0;
                                false -> xa_air_opt_kb_and(W0, -8)
                            end,
                            al_put(Cm, Dn, al_cons(W_2, W_2));
                            false -> case ((Op =:= "l.fix.word") andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(al_car(Args)), Cm)) of
                                true -> R = maps:get(xa_air_v_op_arg1(al_car(Args)), Cm, nil),
                                case al_truthy(Tag0P) of
                                    true -> al_put(Cm, Dn, R);
                                    false -> case ((is_list(R) andalso R =/= []) andalso (al_car(R) == al_cdr(R))) of
                                        true -> W_3 = xa_air_opt_kb_and(al_car(R), -8),
                                        al_put(Cm, Dn, al_cons(W_3, W_3));
                                        false -> Cm
                                    end
                                end;
                                false -> case (((Op =:= "l.val.bits") orelse (Op =:= "h.refine")) andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                                    maps:is_key(xa_air_v_op_arg1(al_car(Args)), Cm)) of
                                    true -> al_put(Cm, Dn, maps:get(xa_air_v_op_arg1(al_car(Args)), Cm, nil));
                                    false -> case (Op =:= "call.rt") of
                                        true -> xa_word_kd_caller_u64_const(Dn, Args, Cm);
                                        false -> Cm
                                    end
                                end
                            end
                        end
                    end
                end
            end,
            xa_air_m4b_kds_consts(Insts, al_wrap((I + 1)), N, Ncm)
    end.

%% Resolve call argument operands under `cm` into interval tuples and join them into `seed-m`.
% local
xa_air_m4b_kds_cargs(Args, Cm, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Args),
            Tg = xa_air_v_op_tag(A),
            R = case (Tg =:= var) of
                true -> maps:get(xa_air_v_op_arg1(A), Cm, nil);
                false -> case (Tg =:= 'imm-i') of
                    true -> W = xa_air_opt_kb_wrap(xa_air_v_op_arg1(A)),
                    al_cons(W, W);
                    false -> nil
                end
            end,
            xa_air_m4b_kds_cargs(al_cdr(Args), Cm, al_cons(R, Acc))
    end.

%% Elementwise interval join of two call-site argument tuples `a` and `b`.
% local
xa_air_m4b_kds_join(A, B, Acc) ->
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(A),
            Y = al_car(B),
            J = case ((X =:= nil orelse X =:= []) orelse (Y =:= nil orelse Y =:= [])) of
                true -> nil;
                false ->
                    al_cons(case (al_car(X) < al_car(Y)) of
    true -> al_car(X);
    false -> al_car(Y)
end, case (al_cdr(X) > al_cdr(Y)) of
    true -> al_cdr(X);
    false -> al_cdr(Y)
end)
            end,
            xa_air_m4b_kds_join(al_cdr(A), al_cdr(B), al_cons(J, Acc))
    end.

%% Record one call-site argument interval tuple `tup` into `seed-m` under `tgt`.
% local
xa_air_m4b_kds_add1(Tgt, Tup, SeedM) ->
    case (not maps:is_key(Tgt, SeedM)) of
        true -> al_put(SeedM, Tgt, Tup);
        false ->
            Old = maps:get(Tgt, SeedM, nil),
            case ((not (Old =:= bad)) andalso (xa_list_len(Old) =:= xa_list_len(Tup))) of
                true -> al_put(SeedM, Tgt, xa_air_m4b_kds_join(Old, Tup, nil));
                false -> al_put(SeedM, Tgt, bad)
            end
    end.

%% Record `tup` for direct callee `tgt` and its checked wproof fallback partner when present.
% local
xa_air_m4b_kds_add(Tgt, Tup, SeedM) ->
    Sm1 = xa_air_m4b_kds_add1(Tgt, Tup, SeedM),
    Pt = xa_air_wproof_partner(Tgt),
    case (Pt =:= nil orelse Pt =:= []) of
        true -> Sm1;
        false -> xa_air_m4b_kds_add1(Pt, Tup, Sm1)
    end.

%% Scan caller instructions `insts[i..n)` for escapes and call-site constant seeds without running `ipa-hrel`.
% local
% -spec xa_air_m4b_kds_insts(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_m4b_kds_insts(Insts, I, N, Cm, EscM, SeedM) ->
    case (I >= N) of
        true -> al_cons(EscM, SeedM);
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            case ((Op =:= "call") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                true ->
                    xa_air_m4b_kds_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Cm,
                        xa_air_m4b_kds_esc_ops(al_cdr(Args), EscM),
                        xa_air_m4b_kds_add(
                            al_str(xa_air_v_op_arg1(al_car(Args))),
                            xa_air_m4b_kds_cargs(al_cdr(Args), Cm, nil),
                            SeedM
                        )
                    );
                false -> xa_air_m4b_kds_insts(Insts, al_wrap((I + 1)), N, Cm, xa_air_m4b_kds_esc_ops(Args, EscM), SeedM)
            end
    end.

%% Scan caller blocks `blocks[b..nb)` accumulating escaped symbols and direct call-site constant seeds.
% local
% -spec xa_air_m4b_kds_blks(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_m4b_kds_blks(Blocks, B, Nb, Cm, EscM, SeedM) ->
    case (B >= Nb) of
        true -> al_cons(EscM, SeedM);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Cm1 = xa_air_m4b_kds_consts(Insts, 0, al_len(Insts), Cm),
            Ir = xa_air_m4b_kds_insts(Insts, 0, al_len(Insts), Cm1, EscM, SeedM),
            Term = xa_air_blk_term(Blk),
            Top = case (Term =:= nil orelse Term =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Term))
            end,
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            case ((Top =:= "tailcall") andalso
                (is_list(Targs) andalso Targs =/= []) andalso
                (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym')) of
                true ->
                    xa_air_m4b_kds_blks(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Cm1,
                        xa_air_m4b_kds_esc_ops(al_cdr(Targs), al_car(Ir)),
                        xa_air_m4b_kds_add(
                            al_str(xa_air_v_op_arg1(al_car(Targs))),
                            xa_air_m4b_kds_cargs(al_cdr(Targs), Cm1, nil),
                            al_cdr(Ir)
                        )
                    );
                false ->
                    xa_air_m4b_kds_blks(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Cm1,
                        xa_air_m4b_kds_esc_ops(Targs, al_car(Ir)),
                        al_cdr(Ir)
                    )
            end
    end.

%% Mark any `(sym ...)` or `(imm-sym ...)` inside module data `stk` as escaped in `esc-m`.
% local
xa_air_m4b_kds_data(Stk, EscM) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> EscM;
        false ->
            X = al_car(Stk),
            R = al_cdr(Stk),
            case (not (is_list(X) andalso X =/= [])) of
                true -> xa_air_m4b_kds_data(R, EscM);
                false -> case (((al_car(X) =:= sym) orelse (al_car(X) =:= 'imm-sym')) andalso al_pairp(al_cdr(X))) of
                    true -> xa_air_m4b_kds_data(R, al_put(EscM, al_str(al_car(al_cdr(X))), true));
                    false -> xa_air_m4b_kds_data([al_car(X) | al_cons(al_cdr(X), R)], EscM)
                end
            end
    end.

%% Scan all module functions `fns` accumulating `(esc-m . seed-m)` without running `ipa-hrel`.
% local
xa_air_m4b_kds_fns(Fns, EscM, SeedM) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(EscM, SeedM);
        false ->
            Blks = xa_air_fn_blocks(al_car(Fns)),
            R = xa_air_m4b_kds_blks(Blks, 0, al_len(Blks), #{}, EscM, SeedM),
            xa_air_m4b_kds_fns(al_cdr(Fns), al_car(R), al_cdr(R))
    end.

%% Fast `(esc-m . seed-m)` collector mirroring `xa-air-opt-kd-collect-seeds` without `xa-air-ipa-hrel-mod`.
xa_air_m4b_kd_scan_only(Fns, Data) ->
    xa_air_m4b_kds_fns(Fns, xa_air_m4b_kds_data(Data, #{}), #{}).

%% Run fused `'def` tasks in parallel with `'bclotbl` and optional deferred type check `'tychk`, returning `(raw-vec . bclo-tbl)`.
% local
xa_air_m4b_pmap_def_bclo(Tasks, Chk) ->
    N = al_len(Tasks),
    Tail = al_cons([bclotbl], case (Chk =:= nil orelse Chk =:= []) of
    true -> nil;
    false -> [al_cons(tychk, Chk)]
end),
    Rv = pmap_vec(
        fun xa_air_m4b_chk_wave_worker/1,
        xa_air_list_to_vec(xa_air_m4b_tag_tasks_loop(Tasks, def, al_wrap((N - 1)), Tail))
    ),
    al_cons(xa_air_vec_from_loop(Rv, 0, N, nil), al_at(Rv, N)).

%% True when `hrel = (prng . rel-m)` would stamp any function in chunk metadata list `meta` (exact `hrel-apply-one` test).
% local
xa_air_m4b_meta_hrel_hit_p(Meta, Prng, RelM) ->
    case ((Meta =:= nil orelse Meta =:= []) orelse (al_car(Meta) =:= meta)) of
        true -> nil;
        false -> case al_truthy(begin
            Ent = al_car(Meta),
            Knm = xa_air_m4b_base_nm(al_nth(0, Ent)),
            FpR = xa_air_ipa_lr_stamp_ps(al_nth(1, Ent), Knm, 0, #{}, Prng, nil, nil),
            BpR = xa_air_ipa_lr_stamp_ps(al_nth(2, Ent), Knm, 0, #{}, Prng, nil, nil),
            Rseed = xa_air_ipa_lsub_seed_ps(Knm, al_car(BpR), 0, al_car(BpR), RelM, nil, #{}),
            case al_cdr(FpR) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_cdr(BpR) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            (al_len(Rseed) > 0)
                    end
            end
        end) of
            true -> true;
            false -> xa_air_m4b_meta_hrel_hit_p(al_cdr(Meta), Prng, RelM)
        end
    end.

%% Collect chunk indices `i..n-1` whose speculative metadata in `rv` received at least one `hrel` stamp.
% local
% -spec xa_air_m4b_find_hrel_hits(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_m4b_find_hrel_hits(Rv, I, N, Prng, RelM, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Res = al_at(Rv, I),
            Meta = al_nth(4, Res),
            xa_air_m4b_find_hrel_hits(
                Rv,
                al_wrap((I + 1)),
                N,
                Prng,
                RelM,
                case al_truthy(xa_air_m4b_meta_hrel_hit_p(Meta, Prng, RelM)) of
                    true -> al_cons(I, Acc);
                    false -> Acc
                end
            )
    end.

%% Rebuild one `hfn` task `tk` with updated `kd-full` and `want-meta = nil` for exact hit-chunk recompilation.
% local
xa_air_m4b_hfn_task_with_kd(Tk, KdFull) ->
    W = al_nth(7, Tk),
    [
        al_nth(0, Tk),
        al_nth(1, Tk),
        al_nth(2, Tk),
        al_nth(3, Tk),
        al_nth(4, Tk),
        al_nth(5, Tk),
        al_nth(6, Tk),
        [al_nth(0, W), al_nth(1, W), al_nth(2, W), al_nth(3, W), KdFull, al_nth(5, W), nil]
    ].

%% Build recompile task list for hit chunk indices `hits`.
% local
xa_air_m4b_mk_recomp_tasks(Hits, Tasks, KdFull, Acc) ->
    case (Hits =:= nil orelse Hits =:= []) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_air_m4b_mk_recomp_tasks(
                al_cdr(Hits),
                Tasks,
                KdFull,
                al_cons(xa_air_m4b_hfn_task_with_kd(al_at(Tasks, al_car(Hits)), KdFull), Acc)
            )
    end.

%% Splice recompiled hit chunk results `rvec` back into their exact slots in `out-v`.
% local
% -spec xa_air_m4b_splice_hits(any(), any(), integer(), any()) -> any().
xa_air_m4b_splice_hits(Hits, Rvec, J, OutV) ->
    case (Hits =:= nil orelse Hits =:= []) of
        true -> OutV;
        false ->
            xa_air_m4b_splice_hits(
                al_cdr(Hits),
                Rvec,
                al_wrap((J + 1)),
                vec_set(OutV, al_car(Hits), al_at(Rvec, J))
            )
    end.

%% Run fused `'hfn` tasks overlapped with `'bclotbl`, optional `'hrel` (`hrel-arg`), and optional `'tychk`;
%% recompile only chunks whose metadata actually received an `hrel` stamp. Returns `(list raw-vec bclo-tbl)`.
% local
xa_air_m4b_pmap_hfn_spec(Tasks, Chk, HrelArg, KdBase) ->
    N = al_len(Tasks),
    T0 = case (Chk =:= nil orelse Chk =:= []) of
        true -> nil;
        false -> [al_cons(tychk, Chk)]
    end,
    T1 = case (HrelArg =:= nil orelse HrelArg =:= []) of
        true -> T0;
        false -> al_cons(al_cons(hrel, HrelArg), T0)
    end,
    Tail = al_cons([bclotbl], T1),
    Rv = pmap_vec(
        fun xa_air_m4b_chk_wave_worker/1,
        xa_air_list_to_vec(xa_air_m4b_tag_tasks_loop(Tasks, hfn, al_wrap((N - 1)), Tail))
    ),
    Raw0 = xa_air_vec_from_loop(Rv, 0, N, nil),
    BcloTbl = al_at(Rv, N),
    Hrel = case (HrelArg =:= nil orelse HrelArg =:= []) of
        true -> nil;
        false -> al_at(Rv, al_wrap((N + 1)))
    end,
    case (Hrel =:= nil orelse Hrel =:= []) of
        true -> [Raw0, BcloTbl];
        false ->
            Hits = xa_air_m4b_find_hrel_hits(Raw0, 0, N, al_car(Hrel), al_cdr(Hrel), nil),
            case (Hits =:= nil orelse Hits =:= []) of
                true -> [Raw0, BcloTbl];
                false ->
                    KdFull = al_cons(al_put(al_car(KdBase), '__hrel_ipa__', Hrel), al_cdr(KdBase)),
                    Rvec = case al_null(al_cdr(Hits)) of
                        true -> al_vec([xa_air_m4b_par_fused_hfunc_chunk(xa_air_m4b_hfn_task_with_kd(al_at(Tasks, al_car(Hits)), KdFull))]);
                        false ->
                            pmap_vec(
                                fun xa_air_m4b_par_fused_hfunc_chunk/1,
                                xa_air_m4b_mk_recomp_tasks(Hits, Tasks, KdFull, nil)
                            )
                    end,
                    [xa_air_m4b_splice_hits(Hits, Rvec, 0, Raw0), BcloTbl]
            end
    end.

%% Lower one indexed AIR-H bucket through `xa-air-opt-h-fn-dk` and `xa-air-h2l-fn-with-data`.
% local
xa_air_m4b_par_h2l_loop(Items, Dk, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            It = al_car(Items),
            xa_air_m4b_par_h2l_loop(
                al_cdr(Items),
                Dk,
                al_cons(al_cons(al_car(It), xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(al_cdr(It), Dk), Dk)), Acc)
            )
    end.

%% Bucket worker entry for order-preserving parallel AIR-H to AIR-L lowering.
% local
xa_air_m4b_par_h2l_bucket(Task) ->
    xa_air_m4b_par_h2l_loop(al_car(Task), al_cdr(Task), nil).

%% Fused `-O1` bucket loop running H-opt -> H2L -> KD apply -> `xa-air-m4b-opt-l-fn-pre` in one wave.
% local
xa_air_m4b_par_hl1_loop(Items, Dk, KdCtx, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            It = al_car(Items),
            xa_air_m4b_par_hl1_loop(
                al_cdr(Items),
                Dk,
                KdCtx,
                al_cons(al_cons(al_car(It), xa_air_m4b_opt_l_fn_pre(xa_air_opt_kd_apply_one(xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(al_cdr(It), Dk), Dk), KdCtx))), Acc)
            )
    end.

%% Bucket worker entry for fused `-O1` order-preserving small-module lowering and pre-optimization.
% local
xa_air_m4b_par_hl1_bucket(Task) ->
    Sh = al_cdr(Task),
    xa_air_m4b_par_hl1_loop(al_car(Task), al_car(Sh), al_cdr(Sh), nil).

%% Apply KD seeds and `xa-air-m4b-opt-l-fn-pre` over one indexed AIR-L bucket.
% local
xa_air_m4b_par_lpre_loop(Items, KdCtx, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            It = al_car(Items),
            xa_air_m4b_par_lpre_loop(
                al_cdr(Items),
                KdCtx,
                al_cons(al_cons(al_car(It), xa_air_m4b_opt_l_fn_pre(xa_air_opt_kd_apply_one(al_cdr(It), KdCtx))), Acc)
            )
    end.

%% Bucket worker entry for order-preserving parallel AIR-L pre-optimization.
% local
xa_air_m4b_par_lpre_bucket(Task) ->
    xa_air_m4b_par_lpre_loop(al_car(Task), al_cdr(Task), nil).

%% Apply `xa-air-m4b-opt-l-fn-post-ro` over one indexed AIR-L bucket with shared `ro-fns`.
% local
xa_air_m4b_par_lpost_loop(Items, RoFns, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            It = al_car(Items),
            xa_air_m4b_par_lpost_loop(
                al_cdr(Items),
                RoFns,
                al_cons(al_cons(al_car(It), xa_air_m4b_opt_l_fn_post_ro(al_cdr(It), RoFns)), Acc)
            )
    end.

%% Bucket worker entry for order-preserving parallel AIR-L post-optimization.
% local
xa_air_m4b_par_lpost_bucket(Task) ->
    xa_air_m4b_par_lpost_loop(al_car(Task), al_cdr(Task), nil).

%% Apply `xa-air-opt-r2-post-fn` over one indexed `-O2` AIR-L bucket.
% local
xa_air_m4b_par_r2post_loop(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            It = al_car(Items),
            xa_air_m4b_par_r2post_loop(
                al_cdr(Items),
                al_cons(al_cons(al_car(It), xa_air_opt_r2_post_fn(al_cdr(It))), Acc)
            )
    end.

%% Bucket worker entry for order-preserving parallel `-O2` R2 post-optimization.
% local
xa_air_m4b_par_r2post_bucket(Task) ->
    xa_air_m4b_par_r2post_loop(al_car(Task), nil).

%% Sequential `xa-air-m4b-opt-l-fn-post-ro` over `fns` (avoids worker spawn overhead for tiny `-O1` post waves).
% local
xa_air_m4b_seq_lpost_loop(Fns, RoFns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_m4b_seq_lpost_loop(
                al_cdr(Fns),
                RoFns,
                al_cons(xa_air_m4b_opt_l_fn_post_ro(al_car(Fns), RoFns), Acc)
            )
    end.

%% Apply a pure bucket worker `tag` across `fns` in `k`-way LPT-balanced parallel buckets preserving exact order.
% local
% -spec xa_air_m4b_par_map_ord(any(), any(), any(), integer()) -> any().
xa_air_m4b_par_map_ord(Fns, Tag, Shared, MaxK) ->
    Tg = xa_air_opt_par_tag_all(Fns, 0, nil, 0),
    N = al_nth(1, Tg),
    K = case (N < MaxK) of
        true -> N;
        false -> MaxK
    end,
    Bks = xa_air_opt_par_lpt_buckets(al_nth(0, Tg), K),
    Ts = xa_air_opt_par_mk_tasks(Bks, Shared, nil),
    M = xa_air_opt_par_merge_res(
        pmap_vec(
            fun xa_air_m4b_chk_wave_worker/1,
            xa_air_list_to_vec(xa_air_m4b_tag_tasks_loop(Ts, Tag, al_wrap((al_len(Ts) - 1)), nil))
        )
    ),
    xa_air_opt_par_strip_idx(al_cdr(M), nil).

%% Revalidate or demote W13-C `wproof` sites only on functions carrying `(wproof-calls ...)`.
% local
xa_air_m4b_wproof_pre_ipa(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            xa_air_m4b_wproof_pre_ipa(
                al_cdr(Fns),
                al_cons(case al_null(xa_air_wproof_calls_of(Fn)) of
                    true -> Fn;
                    false -> xa_air_wproof_l_check(Fn)
                end, Acc)
            )
    end.

%% Order-preserving parallel small-module optimizer replacing sequential `xa-air-opt-compile-hmod-opts` on `< 64`-fn
%% builds (`bench/u64/u64_bench.aln` etc.): uses 1 fused wave at `-O1` (zero `ipa-hrel`, sequential `lpost`), and compact
%% `k <= 4` waves at `-O2` while preserving 100% identical function order and ELF bytes. Returns `(lmod . bclo-tbl)`.
% local
xa_air_m4b_opt_hmod_par_small(Hmod, NoInlineP, O2P, Chk) ->
    Hmod1 = case al_truthy(NoInlineP) of
        true -> Hmod;
        false -> xa_air_opt_h_inline_mod(Hmod)
    end,
    ModData = xa_air_mod_data(Hmod1),
    Dk0 = xa_air_h2l_build_data_kinds(ModData, #{}),
    Wcr = xa_air_wproof_certify_fns_opt(xa_air_mod_funcs(Hmod1), Dk0),
    Hfns = al_car(Wcr),
    Dk = al_cdr(Wcr),
    Tg = xa_air_opt_par_tag_all(Hfns, 0, nil, 0),
    N = al_nth(1, Tg),
    KLim = case (N =< 32) of
        true -> 4;
        false -> 8
    end,
    K = case (N < KLim) of
        true -> N;
        false -> KLim
    end,
    Bks = xa_air_opt_par_lpt_buckets(al_nth(0, Tg), K),
    T0 = case (Chk =:= nil orelse Chk =:= []) of
        true -> nil;
        false -> [al_cons(tychk, Chk)]
    end,
    PrePr = case (not al_truthy(O2P)) of
        true ->
            Kd1 = xa_air_m4b_kd_scan_only(Hfns, ModData),
            Ts = xa_air_opt_par_mk_tasks(Bks, al_cons(Dk, Kd1), nil),
            Nt = al_len(Ts),
            Tail = al_cons([bclotbl], T0),
            Rv = pmap_vec(
                fun xa_air_m4b_chk_wave_worker/1,
                xa_air_list_to_vec(xa_air_m4b_tag_tasks_loop(Ts, hl1, al_wrap((Nt - 1)), Tail))
            ),
            al_cons(xa_air_opt_par_strip_idx(
    al_cdr(xa_air_opt_par_merge_res(xa_air_vec_from_loop(Rv, 0, Nt, nil))),
    nil
), al_at(Rv, Nt));
        false ->
            Ts_1 = xa_air_opt_par_mk_tasks(Bks, Dk, nil),
            Nt_1 = al_len(Ts_1),
            Tail_1 = [[kdseeds | al_cons(Hfns, ModData)] | al_cons([bclotbl], T0)],
            Rv_1 = pmap_vec(
                fun xa_air_m4b_chk_wave_worker/1,
                xa_air_list_to_vec(xa_air_m4b_tag_tasks_loop(Ts_1, h2l, al_wrap((Nt_1 - 1)), Tail_1))
            ),
            H2lFns = xa_air_opt_par_strip_idx(
                al_cdr(xa_air_opt_par_merge_res(xa_air_vec_from_loop(Rv_1, 0, Nt_1, nil))),
                nil
            ),
            al_cons(xa_air_m4b_par_map_ord(H2lFns, lpre, al_at(Rv_1, Nt_1), KLim), al_at(Rv_1, al_wrap((Nt_1 + 1))))
    end,
    Pre = al_car(PrePr),
    BcloTbl = al_cdr(PrePr),
    Mid = xa_air_ptw_mod_pass_safe(Pre, ModData),
    F0 = xa_air_m4b_wproof_pre_ipa(Mid, nil),
    F1 = xa_air_ipa_len_range_l_mod(F0, ModData),
    F1b = xa_air_opt_l_inline_ro_loop_fns(F1),
    F2 = case al_truthy(O2P) of
        true -> xa_air_ipa_svnm_promote_x64(F1b);
        false -> F1b
    end,
    RoFns = xa_air_pwf_ro_fns(F2, #{}),
    F2p = case (al_truthy(O2P) andalso (xa_list_len(F2) >= 8)) of
        true -> xa_air_m4b_par_map_ord(F2, lpost, RoFns, 16);
        false -> xa_air_m4b_seq_lpost_loop(F2, RoFns, nil)
    end,
    F3 = xa_air_opt_l_inline_straight_mod(F2p),
    F4 = case ((not al_truthy(O2P)) orelse (not al_truthy(xa_air_any_o2_non_size_p(F3)))) of
        true -> F3;
        false -> case (xa_list_len(F3) >= 8) of
            true -> F3a = xa_air_opt_r3_prop_len_ret_fns_data(
                xa_air_opt_r3_ipa_i32_pwf_fns_data(xa_air_opt_r3_inl_pwf_fns(F3), ModData),
                ModData
            ),
            xa_air_opt_r4_post_mod_data(xa_air_m4b_par_map_ord(F3a, r2post, nil, 16), ModData);
            false -> xa_air_opt_r2_post_mod_data(F3, ModData)
        end
    end,
    F5 = xa_air_m4b_wproof_pre_ipa(F4, nil),
    PrivP = xa_air_v_has_attr_p(xa_air_mod_attrs(Hmod1), "privileged"),
    Lfns = xa_air_l_fix_effects_opts(F5, PrivP),
    al_cons(xa_air_mk_mod(xa_air_mod_name(Hmod1), ModData, Lfns, xa_air_mod_attrs(Hmod1)), BcloTbl).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_div(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    Q = A div B,
    case (A rem B =/= 0) andalso ((A < 0) =/= (B < 0)) of
        true -> Q - 1;
        false -> Q
    end;
al_div(A, B) when is_float(A), is_float(B) ->
    A / B.

al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    M = A rem B,
    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of
        true -> M + B;
        false -> M
    end.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_vec(Xs) -> {al_vec, Xs}.

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);
al_put({al_vec, L}, I, V) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    {Prefix, [_ | Suffix]} = lists:split(K, L),
    {al_vec, Prefix ++ [V | Suffix]}.

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

al_nth(I, L) when is_list(L), I >= 0 ->
    case I < length(L) of
        true -> lists:nth(I + 1, L);
        false -> nil
    end;
al_nth(_, _) -> nil.

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_str(X) when is_integer(X) -> integer_to_list(X);
al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);
al_str(X) when is_atom(X) -> atom_to_list(X);
al_str(X) when is_list(X) -> X;
al_str(X) -> lists:flatten(io_lib:format("~p", [X])).

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

