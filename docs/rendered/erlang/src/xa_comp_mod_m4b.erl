% [Alien pure view (erlang) | 221 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_qs_min_cells/0, xa_qs_prefault_p/1, xa_qs_cells_loop/2, xa_qs_static_p/1, xa_qs_new_lbls/4, xa_qs_lbl_in_p/2, xa_qs_ins_has_p/2, xa_qs_rewrite_ir/3, xa_qs_word_bytes/1, xa_qs_images_loop/3, xa_qs_static_quos/2, xa_qs_qid_set/2, xa_qs_eager_quos/3, xa_qs_src_items/2, xa_qs_data/6, xa_qs_fix_field_ir/4, xa_qs_routines_ir/0, xa_qs_fix_ir/1, xa_qs_prefault_ir/0, xa_air_m4b_compile_init_program_qs/3, xa_air_m4b_user_data_qs/2, xa_air_m4b_compile_init_program/3, xa_air_m4b_init_program_core/5, xa_air_m4b_bclo_target_fns/3, xa_air_m4b_merge_bclos_loop/3, xa_air_m4b_merge_bclos/2, xa_air_m4b_static_rt_roots/0, xa_air_m4b_static_rt_roots_compact/1, xa_air_m4b_generic_cli_roots/0, xa_air_m4b_exports_all_zero_p/1, xa_air_m4b_exports_has_repl_step_p/1, xa_air_m4b_tramp_mask_from_kept/4, xa_air_m4b_export_p/2, xa_air_m4b_main_export_p/1, xa_air_m4b_daemon_export_p/1, xa_air_m4b_extra_roots_opts/4, xa_air_m4b_nonjit_stubs_ir/1, xa_air_m4b_jit_err_i64_stubs/2, xa_air_m4b_jit_compat_ir/0, xa_air_m4b_dedup_refs_loop/3, xa_air_m4b_par_fused_chunk_loop_meta/18, xa_air_m4b_par_fused_chunk_loop_ex/17, xa_air_m4b_par_fused_chunk_loop/16, xa_air_m4b_no_inline_p/2, xa_air_m4b_inline_candidates/5, xa_air_m4b_inline_plan/1, xa_air_m4b_inline_private/4, xa_air_m4b_inline_safe_insts/5, xa_air_m4b_inline_returning_block/6, xa_air_m4b_inline_results/4, xa_air_m4b_inline_result_ops/2, xa_air_m4b_inline_callee_blocks/10, xa_air_m4b_inline_air_candidates/6, xa_air_m4b_inline_call_candidate/3, xa_air_m4b_inline_block/11, xa_air_m4b_inline_clones/4, xa_air_m4b_inline_post_params/3, xa_air_m4b_inline_blocks/6, xa_air_m4b_inline_air_one/3, xa_air_m4b_inline_air_fns/4, xa_air_expr_weight_loop/3, xa_air_def_weight/1, xa_air_hfn_blks_weight/4, xa_air_hfn_weight/1, xa_air_m4b_count_fns_insts/2, xa_air_wmerge_desc/3, xa_air_wmerge_pass_desc/2, xa_air_wruns_desc/3, xa_air_wmsort_runs_desc/1, xa_air_wsort_desc/1, xa_air_weight_defs_loop/2, xa_air_weight_hfns_loop/2, xa_air_lpt_min_idx/5, xa_air_lpt_assign/4, xa_air_lpt_collect/5, xa_air_lpt_strip_loads/2, xa_air_lpt_partition/2, xa_air_choose_nchunks/2, xa_air_m4b_lower_defs_par/4, xa_air_mk_lower_tasks/6, xa_air_m4b_inline_live_name/4, xa_air_m4b_inline_live_insts/5, xa_air_m4b_inline_live_blocks/5, xa_air_m4b_inline_live_fns/3, xa_air_m4b_inline_shake_fns/5, xa_air_m4b_inline_keep_ord/3, xa_air_m4b_worker_cmod/2, xa_air_m4b_par_fused_chunk/1, xa_air_m4b_f64_clean/2, xa_air_m4b_rmv_any_p/1, xa_air_m4b_any_raw_mv_p/1, xa_air_m4b_o1_has_rmv_p/1, xa_air_m4b_o1_unbox_rmv_fns_allow/3, xa_air_m4b_o1_unbox_rmv_fns/2, xa_air_m4b_o1_inline_plan/1, xa_air_m4b_o1_leaf_cands/5, xa_air_m4b_name_set/2, xa_air_m4b_f64_clean_changed/4, xa_air_m4b_filter_defs/3, xa_air_m4b_o1_par_prep/7, xa_air_m4b_o1_chunk_opt/3, xa_air_m4b_scan_sexp_bclos/4, xa_air_m4b_collect_blks_bclos/5, xa_air_m4b_filter_bclos/3, xa_air_m4b_base_nm/1, xa_air_m4b_mod_local_ok_p/1, xa_air_m4b_blks_has_cycle_p/2, xa_air_m4b_opt_l_fn_pre/1, xa_air_m4b_opt_l_fn_post_ro/2, xa_air_m4b_opt_l_fn/1]).

%% Smallest cons-cell count shipped as a global-DAG static image; 16 packs medium quoted lists off the startup heap.
xa_qs_min_cells() ->
    16.

%% Whether the global static quote DAG totals 64Ki+ cells, the compiler-sized case `xa-qs-prefault-ir` serves.
xa_qs_prefault_p(Ncells) ->
    (Ncells >= 65536).

%% Direct-spine cons-cell counter for static quote eligibility: walks `x` with work stack `stk`, returning total cons
%% cells or -1 at the first vector/map/other non-encodable value without pushing nil/atom tails onto `stk`.
% local
% -spec xa_qs_cells_walk(any(), any(), integer()) -> integer().
xa_qs_cells_walk(X, Stk, N) ->
    case (is_list(X) andalso X =/= []) of
        true -> Hd = al_car(X),
        Tl = al_cdr(X),
        case al_truthy(xa_qs_marker_p(Hd)) of
            true -> -1;
            false -> case (is_list(Hd) andalso Hd =/= []) of
                true -> case (is_list(Tl) andalso Tl =/= []) of
                    true -> xa_qs_cells_walk(Hd, al_cons(Tl, Stk), al_wrap((N + 1)));
                    false -> case ((Tl =:= nil orelse Tl =:= []) orelse
                        is_number(Tl) orelse
                        is_float(Tl) orelse
                        is_list(Tl) orelse
                        is_atom(Tl)) of
                        true -> xa_qs_cells_walk(Hd, Stk, al_wrap((N + 1)));
                        false -> -1
                    end
                end;
                false -> case ((Hd =:= nil orelse Hd =:= []) orelse
                    is_number(Hd) orelse
                    is_float(Hd) orelse
                    is_list(Hd) orelse
                    is_atom(Hd)) of
                    true -> case (is_list(Tl) andalso Tl =/= []) of
                        true -> xa_qs_cells_walk(Tl, Stk, al_wrap((N + 1)));
                        false -> case ((Tl =:= nil orelse Tl =:= []) orelse
                            is_number(Tl) orelse
                            is_float(Tl) orelse
                            is_list(Tl) orelse
                            is_atom(Tl)) of
                            true -> case (Stk =:= nil orelse Stk =:= []) of
                                true -> al_wrap((N + 1));
                                false -> xa_qs_cells_walk(al_car(Stk), al_cdr(Stk), al_wrap((N + 1)))
                            end;
                            false -> -1
                        end
                    end;
                    false -> -1
                end
            end
        end;
        false -> case ((X =:= nil orelse X =:= []) orelse
            is_number(X) orelse
            is_float(X) orelse
            is_list(X) orelse
            is_atom(X)) of
            true -> case (Stk =:= nil orelse Stk =:= []) of
                true -> N;
                false -> xa_qs_cells_walk(al_car(Stk), al_cdr(Stk), N)
            end;
            false -> -1
        end
    end.

%% Count the cons cells of the quoted data on the work stack `stk` while every atom has a static encoding (nil,
%% numbers, strings, symbols); -1 at the first vector or map literal or other value.
xa_qs_cells_loop(Stk, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> N;
        false -> xa_qs_cells_walk(al_car(Stk), al_cdr(Stk), N)
    end.

%% True when quoted datum `qv` ships as a lazily unpacked static image: an encodable pair of at least
%% `xa-qs-min-cells` cells.
xa_qs_static_p(Qv) ->
    ((is_list(Qv) andalso Qv =/= []) andalso (xa_qs_cells_loop([Qv], 0) >= xa_qs_min_cells())).

%% Static quote slot labels added to the quote list `qs` in front of the pre-compile list `old`.
xa_qs_new_lbls(Qs, Old, Mod, Acc) ->
    case ((Qs =:= nil orelse Qs =:= []) orelse (Qs =:= Old)) of
        true -> Acc;
        false ->
            Ent = al_car(Qs),
            xa_qs_new_lbls(
                al_cdr(Qs),
                Old,
                Mod,
                case al_truthy(xa_qs_static_p(al_cdr(Ent))) of
                    true -> al_cons(xa_obj_sym("xq_", al_car(Ent), Mod), Acc);
                    false -> Acc
                end
            )
    end.

%% True when slot label `s` appears in `lbls`.
xa_qs_lbl_in_p(S, Lbls) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> nil;
        false -> case (S =:= al_car(Lbls)) of
            true -> true;
            false -> xa_qs_lbl_in_p(S, al_cdr(Lbls))
        end
    end.

%% True when an instruction's operand list `ops` references any static quote slot in `lbls`.
xa_qs_ins_has_p(Ops, Lbls) ->
    case (not (is_list(Ops) andalso Ops =/= [])) of
        true -> nil;
        false -> case (is_list(al_car(Ops)) andalso al_truthy(xa_qs_lbl_in_p(al_car(Ops), Lbls))) of
            true -> true;
            false -> xa_qs_ins_has_p(al_cdr(Ops), Lbls)
        end
    end.

%% Rewrite one function's final IR so every instruction touching a static quote slot first runs `call xa_qs_chk`,
%% which leaves the flags and all registers intact.
xa_qs_rewrite_ir(Ir, Lbls, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Ir),
            Hit = case (is_list(Ins) andalso Ins =/= []) of
                true ->
                    xa_qs_ins_has_p(al_cdr(Ins), Lbls);
                false -> nil
            end,
            xa_qs_rewrite_ir(
                al_cdr(Ir),
                Lbls,
                al_cons(Ins, case al_truthy(Hit) of
                    true -> al_cons([9, "xa_qs_chk"], Acc);
                    false -> Acc
                end)
            )
    end.

%% Resolve non-pair, non-nil, non-small-fixnum atom `x` to `(list lbl tag qmod1 wide-m1 wide-rev1 nwide1)` for `xa-qs-hc-u`.
% local
xa_qs_atom_info(X, Qmod, WideM, WideRev, Nwide) ->
    case is_float(X) of
        true -> Pr = xa_cmod_add_quote(X, Qmod),
        [xa_obj_sym("xq_", al_car(Pr), al_cdr(Pr)), 2, al_cdr(Pr), WideM, WideRev, Nwide];
        false -> case is_number(X) of
            true -> case al_truthy(xa_fixnum_fits(X)) of
                true ->
                    Hit = maps:get(X, WideM, nil),
                    case (not (Hit =:= nil orelse Hit =:= [])) of
                        true -> [Hit, 2, Qmod, WideM, WideRev, Nwide];
                        false ->
                            Lbl = xa_obj_sym("xqw_", Nwide, Qmod),
                            [Lbl, 2, Qmod, al_put(WideM, X, Lbl), al_cons(al_cons(Lbl, (X * 8)), WideRev), al_wrap((Nwide + 1))]
                    end;
                false ->
                    Pr_1 = xa_cmod_intern_big(al_str(X), Qmod),
                    [xa_obj_sym("xbig_", al_car(Pr_1), al_cdr(Pr_1)), 2, al_cdr(Pr_1), WideM, WideRev, Nwide]
            end;
            false -> case is_list(X) of
                true -> case (al_len(X) =:= 0) of
                    true -> ["rt_val_empty_str", 2, Qmod, WideM, WideRev, Nwide];
                    false ->
                        Pr_2 = xa_cmod_intern_str(X, Qmod),
                        [xa_obj_sym("xstr_", al_car(Pr_2), al_cdr(Pr_2)), 4, al_cdr(Pr_2), WideM, WideRev, Nwide]
                end;
                false -> Low = string:lowercase(al_str(X)),
                case (Low =:= "t") of
                    true -> ["rt_val_t", 2, Qmod, WideM, WideRev, Nwide];
                    false ->
                        Pr_3 = xa_cmod_intern_sym(Low, Qmod),
                        [xa_obj_sym("xsym_", al_car(Pr_3), al_cdr(Pr_3)), 2, al_cdr(Pr_3), WideM, WideRev, Nwide]
                end
            end
        end
    end.

%% Little-endian 8-byte image word for wide fixnum `w` (may exceed fixnum range, split into two 32-bit halves).
xa_qs_word_bytes(W) ->
    case ((W >= -1152921504606846976) andalso (W =< 1152921504606846975)) of
        true -> bytes_u64(W);
        false ->
            Lo = al_mod(W, 4294967296),
            Hi = al_mod(al_div((W - Lo), 4294967296), 4294967296),
            bytes_concat([bytes_u32(Lo), bytes_u32(Hi)])
    end.

%% Append packed 8-byte little-endian `[car-w LE32][cdr-w LE32]` onto reversed chunk list `acc`.
% local
xa_qs_push_cell(CarW, CdrW, Acc) ->
    case (CdrW < 268435456) of
        true -> al_cons(bytes_u64((CarW bor al_wrap((CdrW bsl 32)))), Acc);
        false -> [bytes_u32(CdrW) | al_cons(bytes_u32(CarW), Acc)]
    end.

%% Fused in-place `!map`/`!vec` bottom-up DAG hash-conser for static quotes using unique `(vec)` sentinel `mark`
%% (collision-free since `xa-qs-static-p` rejects vectors), eliminating per-pair vector/HAMT copies and tag conses.
% local
% !unique: SrcM: !map, HcF: !map, HcS: !map, Misc: !vec
% -spec xa_qs_hc_u(any(), any(), any(), any(), any(), any(), map(), map(), map(), list(), any(), integer()) -> any().
xa_qs_hc_u(Sq, RootsRev, Qid, Stk, WStk, Mark, SrcM, HcF, HcS, Misc, BytesRev, Ncells) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true ->
            Roots1 = al_cons(al_cons(Qid, (al_car(WStk) bsr 3)), RootsRev),
            case (Sq =:= nil orelse Sq =:= []) of
                true ->
                    al_vec([
                        lists:reverse(Roots1),
                        al_vec([
                            al_at(Misc, 0),
                            SrcM,
                            al_at(Misc, 1),
                            al_at(Misc, 2),
                            al_at(Misc, 3),
                            al_at(Misc, 4),
                            al_at(Misc, 5),
                            HcF,
                            HcS,
                            BytesRev,
                            Ncells
                        ])
                    ]);
                false ->
                    Ent = al_car(Sq),
                    xa_qs_hc_u(
                        al_cdr(Sq),
                        Roots1,
                        al_car(Ent),
                        [al_cdr(Ent)],
                        nil,
                        Mark,
                        SrcM,
                        HcF,
                        HcS,
                        Misc,
                        BytesRev,
                        Ncells
                    )
            end;
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            case (Top =:= Mark) of
                true -> CdrW = al_car(WStk),
                W1 = al_cdr(WStk),
                CarW = al_car(W1),
                W2 = al_cdr(W1),
                FastP = ((CarW < 1073741824) andalso (CdrW < 1073741824)),
                K = case al_truthy(FastP) of
                    true -> (al_wrap((CarW bsl 30)) bor CdrW);
                    false -> ((CarW * 4294967296) + CdrW)
                end,
                Hit = case al_truthy(FastP) of
                    true -> maps:get(K, HcF, nil);
                    false -> maps:get(K, HcS, nil)
                end,
                case (not (Hit =:= nil orelse Hit =:= [])) of
                    true ->
                        xa_qs_hc_u(
                            Sq,
                            RootsRev,
                            Qid,
                            Rem,
                            al_cons((al_wrap((Hit bsl 3)) bor 1), W2),
                            Mark,
                            SrcM,
                            HcF,
                            HcS,
                            Misc,
                            BytesRev,
                            Ncells
                        );
                    false ->
                        _Chk = case (Ncells >= 536870912) of
                            true -> error("xa-qs-intern-pair: DAG cell index overflow");
                            false -> nil
                        end,
                        xa_qs_hc_u(
                            Sq,
                            RootsRev,
                            Qid,
                            Rem,
                            al_cons((al_wrap((Ncells bsl 3)) bor 1), W2),
                            Mark,
                            SrcM,
                            case al_truthy(FastP) of
                                true -> al_put(HcF, K, Ncells);
                                false -> HcF
                            end,
                            case al_truthy(FastP) of
                                true -> HcS;
                                false -> al_put(HcS, K, Ncells)
                            end,
                            Misc,
                            xa_qs_push_cell(CarW, CdrW, BytesRev),
                            al_wrap((Ncells + 1))
                        )
                end;
                false -> case (is_list(Top) andalso Top =/= []) of
                    true -> xa_qs_hc_u(
                        Sq,
                        RootsRev,
                        Qid,
                        [al_car(Top) | [al_cdr(Top) | al_cons(Mark, Rem)]],
                        WStk,
                        Mark,
                        SrcM,
                        HcF,
                        HcS,
                        Misc,
                        BytesRev,
                        Ncells
                    );
                    false -> case (Top =:= nil orelse Top =:= []) of
                        true -> xa_qs_hc_u(Sq, RootsRev, Qid, Rem, al_cons(7, WStk), Mark, SrcM, HcF, HcS, Misc, BytesRev, Ncells);
                        false -> case (is_number(Top) andalso
                            (not is_float(Top)) andalso
                            (Top >= -268435456) andalso
                            (Top =< 268435455)) of
                            true -> W0 = al_wrap((Top * 8)),
                            xa_qs_hc_u(
                                Sq,
                                RootsRev,
                                Qid,
                                Rem,
                                al_cons(case (W0 < 0) of
                                    true -> (W0 + 4294967296);
                                    false -> W0
                                end, WStk),
                                Mark,
                                SrcM,
                                HcF,
                                HcS,
                                Misc,
                                BytesRev,
                                Ncells
                            );
                            false -> Info = xa_qs_atom_info(Top, al_at(Misc, 0), al_at(Misc, 3), al_at(Misc, 4), al_at(Misc, 5)),
                            Lbl = al_nth(0, Info),
                            Tag = al_nth(1, Info),
                            M1 = vec_set(
                                vec_set(vec_set(vec_set(Misc, 0, al_nth(2, Info)), 3, al_nth(3, Info)), 4, al_nth(4, Info)),
                                5,
                                al_nth(5, Info)
                            ),
                            Hit_1 = maps:get(Lbl, SrcM, nil),
                            case (not (Hit_1 =:= nil orelse Hit_1 =:= [])) of
                                true ->
                                    xa_qs_hc_u(
                                        Sq,
                                        RootsRev,
                                        Qid,
                                        Rem,
                                        al_cons((al_wrap((Hit_1 bsl 3)) bor Tag), WStk),
                                        Mark,
                                        SrcM,
                                        HcF,
                                        HcS,
                                        M1,
                                        BytesRev,
                                        Ncells
                                    );
                                false ->
                                    Idx = al_at(M1, 2),
                                    _Chk_1 = case (Idx >= 536870912) of
                                        true -> error("xa-qs-src-word: source table index overflow");
                                        false -> nil
                                    end,
                                    M2 = vec_set(vec_set(M1, 1, al_cons(Lbl, al_at(M1, 1))), 2, al_wrap((Idx + 1))),
                                    xa_qs_hc_u(
                                        Sq,
                                        RootsRev,
                                        Qid,
                                        Rem,
                                        al_cons((al_wrap((Idx bsl 3)) bor Tag), WStk),
                                        Mark,
                                        al_put(SrcM, Lbl, Idx),
                                        HcF,
                                        HcS,
                                        M2,
                                        BytesRev,
                                        Ncells
                                    )
                            end
                        end
                    end
                end
            end
    end.

%% Hash-cons every static quote of `sq` (`(qid . datum)` entries) into one shared DAG; returns `#(roots-fwd st)`.
xa_qs_images_loop(Sq, RootsRev, St) ->
    case (Sq =:= nil orelse Sq =:= []) of
        true -> al_vec([lists:reverse(RootsRev), St]);
        false ->
            Ent = al_car(Sq),
            S1 = al_at(St, 1),
            S7 = al_at(St, 7),
            S8 = al_at(St, 8),
            SrcM = case (al_len(S1) =:= 0) of
                true -> #{};
                false -> xa_air_copy_to_umap(maps:keys(S1), S1, #{})
            end,
            HcF = case (al_len(S7) =:= 0) of
                true -> #{};
                false -> xa_air_copy_to_umap(maps:keys(S7), S7, #{})
            end,
            HcS = case (al_len(S8) =:= 0) of
                true -> #{};
                false -> xa_air_copy_to_umap(maps:keys(S8), S8, #{})
            end,
            Misc = al_vec([al_at(St, 0), al_at(St, 2), al_at(St, 3), al_at(St, 4), al_at(St, 5), al_at(St, 6)]),
            xa_qs_hc_u(
                al_cdr(Sq),
                RootsRev,
                al_car(Ent),
                [al_cdr(Ent)],
                nil,
                al_vec([]),
                SrcM,
                HcF,
                HcS,
                Misc,
                al_at(St, 9),
                al_at(St, 10)
            )
    end.

%% Static quote entries of the emission-ordered quote list `rquos`, kept in order.
xa_qs_static_quos(Rquos, Acc) ->
    case (Rquos =:= nil orelse Rquos =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_qs_static_p(al_cdr(al_car(Rquos)))) of
            true -> xa_qs_static_quos(al_cdr(Rquos), al_cons(al_car(Rquos), Acc));
            false -> xa_qs_static_quos(al_cdr(Rquos), Acc)
        end
    end.

%% Build a map of static quote IDs for O(1) filtering in `xa-qs-eager-quos`.
xa_qs_qid_set(Sq, M) ->
    case (Sq =:= nil orelse Sq =:= []) of
        true -> M;
        false -> xa_qs_qid_set(al_cdr(Sq), al_put(M, al_car(al_car(Sq)), true))
    end.

%% The emission-ordered quote list `rquos` without the static entries in `sq-m`: the quotes `xa_init_program` builds.
xa_qs_eager_quos(Rquos, SqM, Acc) ->
    case (Rquos =:= nil orelse Rquos =:= []) of
        true -> lists:reverse(Acc);
        false -> case maps:is_key(al_car(al_car(Rquos)), SqM) of
            true -> xa_qs_eager_quos(al_cdr(Rquos), SqM, Acc);
            false -> xa_qs_eager_quos(al_cdr(Rquos), SqM, al_cons(al_car(Rquos), Acc))
        end
    end.

%% Prepend wide-fixnum 8-byte data slots onto reversed data accumulator `acc`.
% local
xa_qs_wide_items(Ws, Acc) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> Acc;
        false ->
            W = al_car(Ws),
            xa_qs_wide_items(al_cdr(Ws), [[48, xa_qs_word_bytes(al_cdr(W))] | al_cons([0, al_car(W)], Acc)])
    end.

%% Prepend `(root-byte-off+1, &xq_<qid>)` pairs for each static quote onto reversed data accumulator `acc`.
% local
xa_qs_root_items(Roots, Mod, Acc) ->
    case (Roots =:= nil orelse Roots =:= []) of
        true -> Acc;
        false ->
            R = al_car(Roots),
            xa_qs_root_items(
                al_cdr(Roots),
                Mod,
                [[47, xa_obj_sym("xq_", al_car(R), Mod)] | al_cons([46, al_wrap((al_wrap((al_cdr(R) * 24)) + 1))], Acc)]
            )
    end.

%% Prepend the source table entries (labels in index order) onto `acc`.
xa_qs_src_items(Lbls, Acc) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> Acc;
        false -> xa_qs_src_items(al_cdr(Lbls), al_cons([47, al_car(Lbls)], Acc))
    end.

%% User-data records for the compact global DAG (`xa_qs_state`, wide fixnums, `xa_qs_src`, `xa_qs_roots`, `xqp_all`)
%% followed by the 16-aligned `.bss` target buffer `xa_qs_cells` (moved to NOBITS by `xa-rt-bss-split`).
xa_qs_data(Roots, WideRev, Srcs, PackedBytes, Ncells, Mod) ->
    BssBytes = (al_wrap((al_wrap((Ncells * 24)) + 15)) band -16),
    lists:reverse(begin
    _Th1 = [
        [46, BssBytes],
        [46, xa_list_len(Roots)],
        [46, Ncells],
        [46, 0],
        [46, 0],
        [46, 0],
        [0, "xa_qs_state"],
        [50]
    ],
    _Th2 = xa_qs_wide_items(lists:reverse(WideRev), _Th1),
    _Th3 = al_cons([0, "xa_qs_src"], _Th2),
    _Th4 = xa_qs_src_items(Srcs, _Th3),
    _Th5 = al_cons([0, "xa_qs_roots"], _Th4),
    _Th6 = xa_qs_root_items(Roots, Mod, _Th5),
    _Th7 = al_cons([0, "xqp_all"], _Th6),
    _Th8 = al_cons([48, PackedBytes], _Th7),
    _Th9 = al_cons([51], _Th8),
    _Th10 = al_cons([0, "xa_qs_cells"], _Th9),
    al_cons([49, BssBytes], _Th10)
end).

%% Append one field unpack of `xa_qs_fix`: load u32 `[rdi+src-off]`, decode tag 1 (DAG cell), 2 (source slot),
%% 4 (static string), or sign-extended small fixnum / nil (7), and store the 64-bit value at `[rdx+dst-off]`.
xa_qs_fix_field_ir(SrcOff, DstOff, Sfx, Acc) ->
    La = (".Lxa_qs_fa" ++ Sfx),
    Lb = (".Lxa_qs_fb" ++ Sfx),
    Lc = (".Lxa_qs_fc" ++ Sfx),
    Le = (".Lxa_qs_fe" ++ Sfx),
    xa_asm(
        Acc,
        mov_rm32(0, 7, SrcOff),
        mov_rr(9, 0),
        and_ri(9, 7),
        cmp_ri(9, 1),
        jcc("ne", La),
        shr_ri(0, 3),
        imul_rri(0, 0, 24),
        add_rr(0, 6),
        add_ri(0, 1),
        jmp(Le),
        label(La),
        cmp_ri(9, 2),
        jcc("ne", Lb),
        shr_ri(0, 3),
        mov_rx64(0, 8, 0),
        mov_rm(0, 0, 0),
        jmp(Le),
        label(Lb),
        cmp_ri(9, 4),
        jcc("ne", Lc),
        shr_ri(0, 3),
        mov_rx64(0, 8, 0),
        add_ri(0, 2),
        jmp(Le),
        label(Lc),
        shl_ri(0, 32),
        sar_ri(0, 32),
        label(Le),
        mov_mr(2, DstOff, 0)
    ).

%% Raw `xa_qs_chk` / `xa_qs_fix` routines (forward IR). `xa_qs_chk` returns immediately when `[xa_qs_state]` is set;
%% otherwise it takes the spin lock at `[xa_qs_state+8]`, optionally kicks `rt_w2s_qs_pf_kick` on `xa_qs_cells`,
%% runs `xa_qs_fix` to unpack `xqp_all` into `.bss` `xa_qs_cells` and populate all `xq_*` root slots, publishes the
%% flag and unlocks while preserving flags and every register.
xa_qs_routines_ir() ->
    Pushfq = bytes_byte(156),
    Popfq = bytes_byte(157),
    A0 = xa_asm(
        nil,
        label("xa_qs_chk"),
        ascii(Pushfq),
        push(0),
        mov_rrip(0, "xa_qs_state"),
        test_rr(0, 0),
        jcc("e", ".Lxa_qs_slow"),
        pop(0),
        ascii(Popfq),
        ret(),
        label(".Lxa_qs_slow"),
        push(3),
        push(1),
        push(2),
        push(6),
        push(7),
        push(8),
        push(9),
        push(10),
        push(11),
        lea_rip(3, "xa_qs_state"),
        mov_rm(0, 3, 16),
        cmp_ri(0, 1),
        jcc("ne", ".Lxa_qs_retry"),
        mov_rgs(0, 224),
        push(0),
        mov_rr(3, 4),
        and_ri(4, -16),
        lea_rip(7, "xa_qs_state"),
        add_ri(7, 16),
        lea_rip(6, "xa_qs_cells"),
        mov_rm(2, 7, 24),
        add_rr(2, 6),
        call("rt_w2s_qs_pf_kick"),
        mov_rr(4, 3),
        pop(0),
        mov_gsr(224, 0),
        lea_rip(3, "xa_qs_state"),
        label(".Lxa_qs_retry"),
        mov_rm(0, 3, 0),
        test_rr(0, 0),
        jcc("ne", ".Lxa_qs_out"),
        mov_ri(0, 0),
        mov_ri(1, 1),
        lock_cmpxchg_mr(3, 8, 1),
        jcc("ne", ".Lxa_qs_spin"),
        mov_rm(0, 3, 0),
        test_rr(0, 0),
        jcc("ne", ".Lxa_qs_unlock"),
        call("xa_qs_fix"),
        mov_ri(0, 1),
        mov_mr(3, 0, 0),
        label(".Lxa_qs_unlock"),
        mov_ri(0, 0),
        mov_mr(3, 8, 0),
        jmp(".Lxa_qs_out"),
        label(".Lxa_qs_spin"),
        pause(),
        jmp(".Lxa_qs_retry"),
        label(".Lxa_qs_out"),
        pop(11),
        pop(10),
        pop(9),
        pop(8),
        pop(7),
        pop(6),
        pop(2),
        pop(1),
        pop(3),
        pop(0),
        ascii(Popfq),
        ret()
    ),
    xa_qs_fix_ir(A0).

%% Append leaf `xa_qs_fix` IR onto reversed accumulator `a0` and return the combined forward IR list.
%% Unpacks `xqp_all` into `.bss` `xa_qs_cells` and populates `xa_qs_roots` without touching `rsp`/`rbp`/XMM.
xa_qs_fix_ir(A0) ->
    A1 = xa_asm(
        A0,
        label("xa_qs_fix"),
        lea_rip(6, "xa_qs_cells"),
        mov_rr(2, 6),
        lea_rip(7, "xqp_all"),
        mov_rm(1, 3, 24),
        lea_rip(8, "xa_qs_src"),
        mov_ri(11, 6152),
        label(".Lxa_qs_cell"),
        test_rr(1, 1),
        jcc("e", ".Lxa_qs_roots"),
        mov_mr(2, 0, 11)
    ),
    A2 = xa_qs_fix_field_ir(4, 16, "d", xa_qs_fix_field_ir(0, 8, "a", A1)),
    lists:reverse(xa_asm(
    A2,
    add_ri(7, 8),
    add_ri(2, 24),
    sub_ri(1, 1),
    jmp(".Lxa_qs_cell"),
    label(".Lxa_qs_roots"),
    lea_rip(7, "xa_qs_roots"),
    mov_rm(1, 3, 32),
    label(".Lxa_qs_rloop"),
    test_rr(1, 1),
    jcc("e", ".Lxa_qs_done"),
    mov_rm(0, 7, 0),
    add_rr(0, 6),
    mov_rm(9, 7, 8),
    mov_mr(9, 0, 0),
    add_ri(7, 16),
    sub_ri(1, 1),
    jmp(".Lxa_qs_rloop"),
    label(".Lxa_qs_done"),
    ret()
)).

%% Startup IR run first in `xa_init_program` when the global DAG has 64Ki+ cells: it calls `rt_w2s_qs_prefault`
%% over the `.bss` cell buffer `[xa_qs_cells, xa_qs_cells + bss_bytes)`.
xa_qs_prefault_ir() ->
    lists:reverse(xa_asm(
    nil,
    lea_rip(7, "xa_qs_state"),
    add_ri(7, 16),
    lea_rip(6, "xa_qs_cells"),
    mov_rm(2, 7, 24),
    add_rr(2, 6),
    call("rt_w2s_qs_prefault")
)).

%% `xa-air-m4b-compile-init-program` for the par-fused M4b paths, whose workers rewrote every static quote slot load
%% (`xa-qs-rewrite-ir`). Returns `((cmod . sst) . qs-data)`: static quotes are hash-consed into one compact global
%% DAG unpacked lazily into `.bss` `xa_qs_cells`, while small quotes stay in `xa_init_program`.
xa_air_m4b_compile_init_program_qs(Cmod, TopFn, Sst) ->
    Qmod0 = xa_cmod_upd(Cmod, ':code', nil, ':cold', nil),
    Sq = xa_qs_static_quos(lists:reverse(xa_cmod_xcmquos(Qmod0)), nil),
    case (Sq =:= nil orelse Sq =:= []) of
        true -> [xa_air_m4b_init_program_core(Qmod0, lists:reverse(xa_cmod_xcmquos(Qmod0)), TopFn, Sst, nil)];
        false ->
            St0 = al_vec([Qmod0, #{}, nil, 0, #{}, nil, 0, #{}, #{}, nil, 0]),
            Ir = xa_qs_images_loop(Sq, nil, St0),
            St1 = al_at(Ir, 1),
            Qmod1 = al_at(St1, 0),
            Ncells = al_at(St1, 10),
            PreIr = case al_truthy(xa_qs_prefault_p(Ncells)) of
                true -> xa_qs_prefault_ir();
                false -> nil
            end,
            Eager = xa_qs_eager_quos(lists:reverse(xa_cmod_xcmquos(Qmod1)), xa_qs_qid_set(Sq, #{}), nil),
            Ipr = xa_air_m4b_init_program_core(Qmod1, Eager, TopFn, Sst, PreIr),
            Sst2 = xa_stream_add_ir(xa_qs_routines_ir(), 4194304, al_cdr(Ipr)),
            Packed = bytes_concat(lists:reverse(al_at(St1, 9))),
            al_cons(al_cons(al_car(Ipr), Sst2), xa_qs_data(al_at(Ir, 0), al_at(St1, 5), lists:reverse(al_at(St1, 2)), Packed, Ncells, Qmod1))
    end.

%% Build pooled AOT data, then append the separately laid-out static quote images when present.
xa_air_m4b_user_data_qs(Mod, Qsd) ->
    Data = xa_build_user_data_pooled(Mod),
    case (Qsd =:= nil orelse Qsd =:= []) of
        true -> Data;
        false -> xa_append_fast(Data, Qsd)
    end.

%% Compile `xa_init_program` for M4b ELF binaries, honoring `rt_opt_sbworker` skip and 16-byte stack alignment.
xa_air_m4b_compile_init_program(Cmod, TopFn, Sst) ->
    Qmod0 = xa_cmod_upd(Cmod, ':code', nil, ':cold', nil),
    xa_air_m4b_init_program_core(Qmod0, lists:reverse(xa_cmod_xcmquos(Qmod0)), TopFn, Sst, nil).

%% Init program body over the code-reset module `qmod0`, building the emission-ordered quotes `rquos`; the forward
%% IR `pre-ir` runs right after the prologue, before symbol interning.
xa_air_m4b_init_program_core(Qmod0, Rquos, TopFn, Sst, PreIr) ->
    Initregs = [3, 14, 15],
    Ctx0 = make_xa_fnctx("", "", nil, nil, 0, 0, nil, nil, nil, nil, nil, Initregs, 0, nil),
    case (xa_list_len(Rquos) >= 16) of
        true ->
            Pi = xa_init_preintern_quotes(Rquos, 0, 0, 0, nil, Qmod0),
            Maxs = al_nth(0, Pi),
            Totw = al_nth(1, Pi),
            Wquos = al_nth(2, Pi),
            Smod2 = al_nth(3, Pi),
            Nslots0 = (3 + Maxs),
            Nslots = case ((Nslots0 band 1) =:= 0) of
                true -> al_wrap((Nslots0 + 1));
                false -> Nslots0
            end,
            Objpfx = xa_cmod_xcmobjpfx(Smod2),
            Pbuf0 = xa_asm(nil, label("xa_init_program")),
            Pbuf1 = xa_rt_pro_with(Nslots, 0, Pbuf0),
            Pbuf2 = xa_init_syms_buf(lists:reverse(xa_cmod_xcmsymord(Smod2)), Objpfx, xa_rev_prepend(PreIr, Pbuf1)),
            Pbuf3 = xa_init_bigs_buf(lists:reverse(xa_cmod_xcmbigord(Smod2)), Objpfx, Pbuf2),
            Sst1 = xa_stream_add_ir(xa_peephole_for_mod(lists:reverse(Pbuf3), Smod2), 4194304, Sst),
            Sst2 = xa_init_stream_par_quotes(Wquos, Rquos, Totw, 0, xa_cmod_o2_p(Smod2), Smod2, 4194304, Sst1),
            Fbuf = xa_asm(nil, call("rt_freeze_const_globals")),
            Topcode = case al_null(xa_cmod_xcmtops(Smod2)) of
                true -> nil;
                false -> xa_asm(nil, call(("xfn_" ++ TopFn)))
            end,
            Tpr = xa_emit_init_topcode(Topcode, true, Smod2, Fbuf),
            Smod2b = al_cdr(Tpr),
            Tbuf = xa_rt_epi_onto(al_car(Tpr)),
            Sst3 = xa_stream_add_ir(xa_peephole_for_mod(lists:reverse(Tbuf), Smod2b), 4194304, Sst2),
            Smod3 = xa_cmod_upd(Smod2b, ':code', nil),
            al_cons(Smod3, Sst3);
        false ->
            Rq = xa_init_quotes_loop(Rquos, Ctx0, Qmod0),
            Ctx2 = al_car(Rq),
            Qmod1 = al_cdr(Rq),
            Quocode = lists:reverse(xa_cmod_xcmcode(Qmod1)),
            Smod2_1 = xa_cmod_upd(Qmod1, ':code', nil),
            Objpfx_1 = xa_cmod_xcmobjpfx(Smod2_1),
            Nslots0_1 = (3 + xa_fnctx_xfcmaxslot(Ctx2)),
            Nslots_1 = case ((Nslots0_1 band 1) =:= 0) of
                true -> al_wrap((Nslots0_1 + 1));
                false -> Nslots0_1
            end,
            Buf = xa_asm(nil, label("xa_init_program")),
            Buf_1 = xa_rt_pro_with(Nslots_1, 0, Buf),
            Buf_2 = xa_init_syms_buf(lists:reverse(xa_cmod_xcmsymord(Smod2_1)), Objpfx_1, xa_rev_prepend(PreIr, Buf_1)),
            Buf_3 = xa_init_bigs_buf(lists:reverse(xa_cmod_xcmbigord(Smod2_1)), Objpfx_1, Buf_2),
            Buf_4 = xa_rev_prepend(Quocode, Buf_3),
            Buf_5 = xa_asm(Buf_4, call("rt_freeze_const_globals")),
            Topcode_1 = case al_null(xa_cmod_xcmtops(Smod2_1)) of
                true -> nil;
                false -> xa_asm(nil, call(("xfn_" ++ TopFn)))
            end,
            Tpr_1 = xa_emit_init_topcode(Topcode_1, true, Smod2_1, Buf_5),
            Smod2b_1 = al_cdr(Tpr_1),
            Buf_6 = xa_rt_epi_onto(al_car(Tpr_1)),
            Opt = xa_peephole_for_mod(lists:reverse(Buf_6), Smod2b_1),
            Sst2_1 = xa_stream_add_ir(Opt, 4194304, Sst),
            Smod3_1 = xa_cmod_upd(Smod2b_1, ':code', nil),
            al_cons(Smod3_1, Sst2_1)
    end.

%% Resolve referenced builtin closure labels (`rt_clo_*`) to their underlying runtime function names as tree-shaking roots.
xa_air_m4b_bclo_target_fns(Refs, Tbl, Acc) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> Acc;
        false ->
            Hit = xa_sb_get(al_car(Refs), Tbl),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_air_m4b_bclo_target_fns(al_cdr(Refs), Tbl, Acc);
                false -> xa_air_m4b_bclo_target_fns(al_cdr(Refs), Tbl, al_cons(al_nth(0, al_cdr(Hit)), Acc))
            end
    end.

%% Deduplicate a concatenated list of builtin closure label names while preserving first-seen order.
xa_air_m4b_merge_bclos_loop(Xs, Seen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(Xs),
            case al_null(xa_sb_get(X, Seen)) of
                true -> xa_air_m4b_merge_bclos_loop(al_cdr(Xs), xa_sb_put(X, true, Seen), al_cons(X, Acc));
                false -> xa_air_m4b_merge_bclos_loop(al_cdr(Xs), Seen, Acc)
            end
    end.

%% Merge two builtin-closure reference lists without duplicates.
xa_air_m4b_merge_bclos(A, B) ->
    xa_air_m4b_merge_bclos_loop(xa_append_fast(A, B), #{}, nil).

%% Runtime functions the fixed M4b trampolines, startup and CLI paths call in every static ELF, whatever the program.
xa_air_m4b_static_rt_roots() ->
    [
        "rt_gc_run",
        "rt_intern_buf",
        "rt_err_notfn",
        "rt_err_arity",
        "rt_err_arity_clo",
        "rt_err_type",
        "rt_err_i64_val",
        "rt_err_catch_depth",
        "rt_fatal_str",
        "rt_b_vec",
        "rt_arena_unwind_to",
        "rt_arena_unwind_to_depth",
        "rt_sigaction_ign_pipe",
        "rt_init_main_stk",
        "rt_w1s_init_heap",
        "rt_freeze_const_globals",
        "rt_find_export",
        "rt_write_cstr",
        "rt_write_all",
        "rt_w1s_str_from_cstr",
        "rt_b_cons",
        "rt_b_reverse",
        "rt_prim_oob",
        "rt_sb_stack_err",
        "rt_alloc",
        "rt_alloc_slow",
        "rt_rem_slot",
        "rt_cli_env_telemetry",
        "rt_print_profile"
    ].

%% Minimal startup roots for compact shaken static ELFs (`dd-p` adds `m4b_parse_cli_dashdash` deps when `cli-args` is live).
xa_air_m4b_static_rt_roots_compact(DdP) ->
    Base = [
        "rt_intern_buf",
        "rt_freeze_const_globals",
        "rt_sigaction_ign_pipe",
        "rt_init_main_stk",
        "rt_w1s_init_heap",
        "rt_find_export",
        "rt_write_cstr",
        "rt_write_all",
        "rt_cli_env_telemetry",
        "rt_print_profile",
        "rt_fatal_str",
        "rt_call_clo"
    ],
    case al_truthy(DdP) of
        true -> ["rt_w1s_str_from_cstr" | al_cons("rt_b_cons", Base)];
        false -> Base
    end.

%% Runtime calls only the generic startup dispatcher emits; an exported xa-cli-main already owns argument handling.
xa_air_m4b_generic_cli_roots() ->
    [
        "rt_cstr_to_num",
        "rt_b_parse_lisp",
        "rt_cli_args_list",
        "rt_apply_list",
        "rt_w1s_str_from_cstr",
        "rt_b_cons",
        "rt_b_reverse",
        "rt_cli_file_arg",
        "rt_cli_aln_file_arg",
        "rt_cli_aln_manifest",
        "rt_cli_validate_flags",
        "rt_cli_run_repl",
        "rt_cli_run_comp_daemon",
        "rt_cli_emit_result"
    ].

%% Check every exported function in `names` against `funs`: mode `'zero` requires arity == 0, `'repl` checks arity == 2 or -1.
% local
xa_air_m4b_exports_arity_loop(Names, Cmod, Funs, Mode) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> (Mode =:= zero);
        false ->
            Nm = al_car(Names),
            case (not al_truthy(xa_air_m4b_export_p(Cmod, Nm))) of
                true -> xa_air_m4b_exports_arity_loop(al_cdr(Names), Cmod, Funs, Mode);
                false ->
                    Rec = xa_sb_get_val(Nm, Funs),
                    Ar = case (is_list(Rec) andalso Rec =/= []) of
                        true -> al_nth(1, Rec);
                        false -> -1
                    end,
                    case (Mode =:= zero) of
                        true -> case (is_number(Ar) andalso (Ar =:= 0)) of
                            true -> xa_air_m4b_exports_arity_loop(al_cdr(Names), Cmod, Funs, Mode);
                            false -> nil
                        end;
                        false -> case (is_number(Ar) andalso ((Ar =:= 2) orelse (Ar =:= -1))) of
                            true -> true;
                            false -> xa_air_m4b_exports_arity_loop(al_cdr(Names), Cmod, Funs, Mode)
                        end
                    end
            end
    end.

%% True when every exported function in `cmod` has fixed arity 0 (so CLI argument flags cannot invoke any export).
xa_air_m4b_exports_all_zero_p(Cmod) ->
    case (not (Cmod =:= nil orelse Cmod =:= [])) of
        true ->
            xa_air_m4b_exports_arity_loop(xa_cmod_xcmfunord(Cmod), Cmod, xa_cmod_xcmfuns(Cmod), zero);
        false -> nil
    end.

%% True when at least one exported function in `cmod` can serve as a 2-arg `--repl-step` handler (arity 2 or variadic).
xa_air_m4b_exports_has_repl_step_p(Cmod) ->
    case (not (Cmod =:= nil orelse Cmod =:= [])) of
        true ->
            xa_air_m4b_exports_arity_loop(xa_cmod_xcmfunord(Cmod), Cmod, xa_cmod_xcmfuns(Cmod), repl);
        false -> nil
    end.

%% Compute the shaken x86-64 trampoline bitmask from `cli-main-p`, kept runtime set `rt-kept`, `u-refs`, and `bclo-refs0`.
xa_air_m4b_tramp_mask_from_kept(CliMainP, RtKept, URefs, BcloRefs0) ->
    M0 = case al_truthy(CliMainP) of
        true -> 1;
        false -> 0
    end,
    M1 = case al_truthy(xa_sb_has_p("rt_gc_run", RtKept)) of
        true -> (M0 bor 2);
        false -> M0
    end,
    TryP = case xa_sb_has_p("rt_b_xa_try", RtKept) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_rt_refs_use_try_p(URefs) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_sb_has_p("rt_w2p_try_fresh_arena", RtKept) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xa_sb_has_p("rt_w2p_exec_future_inline_try", RtKept)
                    end
            end
    end,
    CatchP = case (not al_truthy(TryP)) of
        true ->
            case xa_sb_has_p("rt_catch_barrier", RtKept) of
                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                _ ->
                    case xa_sb_has_p("rt_unwind_return", RtKept) of
                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                        _ ->
                            case xa_sb_has_p("rt_bad_ret", RtKept) of
                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                _ ->
                                    case xa_sb_has_p("rt_w2p_call_clo_barrier", RtKept) of
                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                        _ ->
                                            case xa_air_rt_in_list_p("rt_catch_barrier", URefs) of
                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                _ ->
                                                    xa_air_rt_in_list_p("rt_unwind_return", URefs)
                                            end
                                    end
                            end
                    end
            end;
        false -> nil
    end,
    M2 = case al_truthy(TryP) of
        true -> (M1 bor 4);
        false -> case al_truthy(CatchP) of
            true -> (M1 bor 1024);
            false -> M1
        end
    end,
    M3 = case (al_truthy(xa_sb_has_p("rt_clone_thread", RtKept)) orelse
        al_truthy(xa_sb_has_p("rt_pal_spawn_thread", RtKept)) orelse
        al_truthy(xa_sb_has_p("rt_pal_thread_spawn", RtKept))) of
        true -> (M2 bor 8);
        false -> M2
    end,
    M4 = case (al_truthy(xa_sb_has_p("rt_tail_guard", RtKept)) orelse
        al_truthy(xa_sb_has_p("rt_tail_guard_chk", RtKept)) orelse
        al_truthy(xa_air_rt_in_list_p("rt_tail_guard", URefs))) of
        true -> (M3 bor 32);
        false -> M3
    end,
    M5 = case (al_truthy(xa_sb_has_p("rt_call_clo_vec", RtKept)) orelse
        al_truthy(xa_sb_has_p("rt_b_apply", RtKept)) orelse
        al_truthy(xa_sb_has_p("rt_w1s_apply", RtKept)) orelse
        al_truthy(xa_sb_has_p("rt_apply_list", RtKept)) orelse
        al_truthy(xa_sb_has_p("rt_apply_list_plain", RtKept)) orelse
        al_truthy(xa_sb_has_p("rt_w2p_task_vec_entry", RtKept)) orelse
        al_truthy(xa_sb_has_p("rt_call_clo_task_vec", RtKept))) of
        true -> (M4 bor 64);
        false -> M4
    end,
    M6 = case (al_truthy(xa_sb_has_p("rt_b_cli_args", RtKept)) orelse
        al_truthy(xa_air_rt_in_list_p("rt_b_cli_args", URefs)) orelse
        al_truthy(xa_air_rt_in_list_p("rt_clo_cli_args", BcloRefs0))) of
        true -> (M5 bor 128);
        false -> M5
    end,
    SbljP = case TryP of
        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
        _ ->
            case xa_sb_has_p("rt_fatal_str", RtKept) of
                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                _ ->
                    case xa_sb_has_p("rt_b_error", RtKept) of
                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                        _ ->
                            case xa_sb_has_p("rt_w2s_error_uncaught", RtKept) of
                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                _ ->
                                    case xa_sb_has_p("rt_sb_longjmp", RtKept) of
                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                        _ ->
                                            case xa_sb_has_p("rt_jit_invoke_tramp", RtKept) of
                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                _ ->
                                                    xa_sb_has_p("rt_w2p_actor_catch", RtKept)
                                            end
                                    end
                            end
                    end
            end
    end,
    M7 = case al_truthy(SbljP) of
        true -> (M6 bor 256);
        false -> M6
    end,
    M8 = case (al_truthy(xa_sb_has_p("rt_crc32c_raw", RtKept)) orelse
        al_truthy(xa_sb_has_p("rt_crc32c_hw", RtKept))) of
        true -> (M7 bor 512);
        false -> M7
    end,
    M9 = case (al_truthy(xa_sb_has_p("rt_w1d_vec_writable", RtKept)) orelse
        al_truthy(xa_sb_has_p("rt_x64_wr_slow", RtKept)) orelse
        al_truthy(xa_air_rt_in_list_p("rt_w1d_vec_writable", URefs))) of
        true -> (M8 bor 2048);
        false -> M8
    end,
    M10 = case (al_truthy(xa_sb_has_p("rt_soft_f64_floor", RtKept)) orelse
        al_truthy(xa_sb_has_p("rt_soft_f64_ceil", RtKept)) orelse
        al_truthy(xa_sb_has_p("rt_soft_f64_trunc", RtKept)) orelse
        al_truthy(xa_sb_has_p("rt_soft_f64_round", RtKept)) orelse
        al_truthy(xa_sb_has_p("rt_b_f64_floor", RtKept)) orelse
        al_truthy(xa_sb_has_p("rt_b_f64_ceil", RtKept)) orelse
        al_truthy(xa_sb_has_p("rt_b_f64_trunc", RtKept)) orelse
        al_truthy(xa_air_rt_in_list_p("rt_soft_f64_floor", URefs)) orelse
        al_truthy(xa_air_rt_in_list_p("rt_soft_f64_ceil", URefs)) orelse
        al_truthy(xa_air_rt_in_list_p("rt_soft_f64_trunc", URefs)) orelse
        al_truthy(xa_air_rt_in_list_p("rt_has_sse41", URefs))) of
        true -> (M9 bor 4096);
        false -> M9
    end,
    case al_truthy(xa_air_rt_in_list_p("rt_has_avx512vl_dq", URefs)) of
        true -> (M10 bor 8192);
        false -> M10
    end.

%% Prove the startup lookup for export name `nm` succeeds using the exact export rules of `xa-build-user-data`.
xa_air_m4b_export_p(Cmod, Nm) ->
    case al_truthy(xa_sb_has_p(Nm, xa_cmod_xcmfuns(Cmod))) of
        true ->
            case al_truthy(xa_str_in_list_p(Nm, xa_cmod_xcmfunord(Cmod))) of
                true ->
                    begin
                        Exps = xa_cmod_xcmexports(Cmod),
                        case (Exps =:= nil orelse Exps =:= []) of
                            true -> al_null(xa_sb_get_val(Nm, xa_cmod_xcmlocals(Cmod)));
                            false -> xa_str_in_list_p(Nm, Exps)
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Prove the startup lookup succeeds using the same export rules as xa-build-user-data, not mere name presence.
xa_air_m4b_main_export_p(Cmod) ->
    xa_air_m4b_export_p(Cmod, "xa-cli-main").

%% True when `cmod` exports both `--compile-daemon` hooks (`xa-daemon-prefix` and `xa-daemon-compile`).
xa_air_m4b_daemon_export_p(Cmod) ->
    case al_truthy(xa_air_m4b_export_p(Cmod, "xa-daemon-prefix")) of
        true ->
            xa_air_m4b_export_p(Cmod, "xa-daemon-compile");
        false -> nil
    end.

%% Build the set of runtime functions directly called by M4b trampolines, quote/bignum init, and builtin closures for RT tree-shaking.
xa_air_m4b_extra_roots_opts(Cmod, BcloRefs, BcloTbl, UsesJitP) ->
    Base = xa_air_m4b_static_rt_roots(),
    R0a = case al_truthy(xa_air_m4b_main_export_p(Cmod)) of
        true -> Base;
        false -> xa_rev_prepend(xa_air_m4b_generic_cli_roots(), Base)
    end,
    R0 = case al_truthy(UsesJitP) of
        true -> ["rt_sandbox_worker_main" | ["rt_w2s_jit_cli_exec" | al_cons("rt_w2s_jit_cli_cleanup", R0a)]];
        false -> R0a
    end,
    _Th1 = case al_null(xa_cmod_xcmbigord(Cmod)) of
        true -> R0;
        false -> al_cons("rt_cstr_to_num", R0)
    end,
    _Th2 = xa_air_rt_scan_quos_roots(xa_cmod_xcmquos(Cmod), nil, _Th1),
    xa_air_m4b_bclo_target_fns(BcloRefs, BcloTbl, _Th2).

%% True when the shaken runtime retains any SHA-256 routine that calls `rt_sha256_blocks_shani`.
% local
xa_rt_shani_needed_p(RtNames) ->
    xa_air_m4b_rt_shani_needed_p(RtNames).

%% Emit minimal fallback stubs for shaken-out JIT/sandbox CLI entrypoints (`rt_sandbox_worker_main`, `rt_w2s_jit_cli_*`) in non-JIT M4b builds.
%% `rt-names` is the name -> t membership map of the kept runtime routines.
xa_air_m4b_nonjit_stubs_ir(RtNames) ->
    A0 = nil,
    A1 = case al_null(xa_sb_has_p("rt_sandbox_worker_main", RtNames)) of
        true -> xa_asm(A0, label("rt_sandbox_worker_main"), mov_ri(7, 1), mov_ri(0, 231), syscall());
        false -> A0
    end,
    A2 = case (not (al_truthy(xa_sb_has_p("rt_w2s_jit_cli_exec", RtNames)) orelse
        al_truthy(xa_sb_has_p("rt_aot_jit_cli_exec", RtNames)))) of
        true -> xa_asm(A1, label("rt_w2s_jit_cli_exec"), mov_ri(7, 1), mov_ri(0, 231), syscall());
        false -> A1
    end,
    A3 = case al_null(xa_sb_has_p("rt_w2s_jit_cli_cleanup", RtNames)) of
        true -> xa_asm(A2, label("rt_w2s_jit_cli_cleanup"), ret());
        false -> A2
    end,
    Base = lists:reverse(xa_air_m4b_standalone_jit_stubs(xa_air_rt_standalone_jit_alts(), RtNames, A3)),
    WithShani = case al_truthy(xa_rt_shani_needed_p(RtNames)) of
        true -> xa_append_fast(Base, lists:reverse(xa_air_m4b_tramp_shani_only_ir(nil)));
        false -> Base
    end,
    WithAead = case al_truthy(xa_rt_aead_needed_p(RtNames)) of
        true -> xa_append_fast(WithShani, xa_rt_aead_x64_ir());
        false -> WithShani
    end,
    WithEcc = case al_truthy(xa_rt_ecc_needed_p(RtNames)) of
        true -> xa_append_fast(WithAead, xa_rt_ecc_x64_ir());
        false -> WithAead
    end,
    WithModexp = case al_truthy(xa_rt_modexp_needed_p(RtNames)) of
        true -> xa_append_fast(WithEcc, xa_rt_modexp_x64_ir());
        false -> WithEcc
    end,
    case al_truthy(xa_rt_ffi_bmi2_needed_p(RtNames)) of
        true -> xa_append_fast(WithModexp, xa_rt_ffi_bmi2_x64_ir());
        false -> WithModexp
    end.

%% Emit the 16 `rt_err_i64_r0..15` compatibility stubs jumping to `rt_err_not_num` for JIT-emitted code in M4b binaries.
xa_air_m4b_jit_err_i64_stubs(I, Acc) ->
    case (I > 15) of
        true -> Acc;
        false ->
            xa_air_m4b_jit_err_i64_stubs(
                (I + 1),
                xa_asm(Acc, label(("rt_err_i64_r" ++ al_str(I))), jmp("rt_err_not_num"))
            )
    end.

%% Emit JIT runtime compatibility bridges (`rt_bytes_notstr`, `rt_cons_slow`, `rt_f64_xmm0_to_int`, `rt_err_i64_r*`) and AEAD + ECC HW leaves for M4b.
xa_air_m4b_jit_compat_ir() ->
    xa_append_fast(
        lists:reverse(xa_air_m4b_jit_err_i64_stubs(
            0,
            xa_asm(
                nil,
                label("rt_bytes_notstr"),
                jmp("rt_err_not_str"),
                label("rt_f64_xmm0_to_int"),
                movq_rx(1, 0),
                shr_ri(1, 52),
                and_ri(1, 2047),
                cmp_ri(1, 2047),
                jcc("e", "rt_err_type"),
                cvttsd2si_rx(7, 0),
                mov_ri(1, 1),
                shl_ri(1, 63),
                cmp_rr(7, 1),
                jcc("ne", "rt_i64_to_val"),
                movq_rx(1, 0),
                mov_ri(2, 50144),
                shl_ri(2, 48),
                cmp_rr(1, 2),
                jcc("ne", "rt_err_type"),
                jmp("rt_i64_to_val")
            )
        )),
        xa_append_fast(
            lists:reverse(xa_air_m4b_tramp_shani_only_ir(nil)),
            xa_append_fast(
                xa_rt_aead_x64_ir(),
                xa_append_fast(xa_rt_ecc_x64_ir(), xa_append_fast(xa_rt_modexp_x64_ir(), xa_rt_ffi_bmi2_x64_ir()))
            )
        )
    ).

%% Append unseen string references from `xs` into `acc` while updating the deduplication map `seen`.
xa_air_m4b_dedup_refs_loop(Xs, Seen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Seen, Acc);
        false ->
            X = al_car(Xs),
            case (is_list(X) andalso al_null(xa_sb_get(X, Seen))) of
                true -> xa_air_m4b_dedup_refs_loop(al_cdr(Xs), xa_sb_put(X, true, Seen), al_cons(X, Acc));
                false -> xa_air_m4b_dedup_refs_loop(al_cdr(Xs), Seen, Acc)
            end
    end.

%% Scan newly prepended prefix `[cur .. stop)` of a bclo accumulator for full-runtime references in O(delta).
% local
xa_air_m4b_any_full_rt_until_p(Cur, Stop) ->
    case ((Cur =:= nil orelse Cur =:= []) orelse (Cur =:= Stop)) of
        true -> nil;
        false -> case al_truthy(xa_air_m4b_full_runtime_ref_p(al_car(Cur))) of
            true -> true;
            false -> xa_air_m4b_any_full_rt_until_p(al_cdr(Cur), Stop)
        end
    end.

%% Lower one fused worker chunk `hfuncs` through H-opt -> H2L -> L-opt -> optional `--profile` fid tag,
%% collecting runtime-shaker refs, builtin-closure refs (or raw `"rt_clo_*"` candidates when `bclo-tbl` is `'raw`),
%% optional `hrel` param metadata (`meta`), and JIT usage. Returns `(list lfuncs jit bseen bacc rt-acc meta)`.
% local
xa_air_m4b_par_fused_lower_loop(Hfuncs, DataKinds, BcloTbl, JitP, BcloSeen, BcloAcc, RtSeen, RtAcc, Pctx, KdCtx, Meta, Acc) ->
    case (Hfuncs =:= nil orelse Hfuncs =:= []) of
        true -> [lists:reverse(Acc), JitP, BcloSeen, BcloAcc, RtAcc, Meta];
        false ->
            It = al_car(Hfuncs),
            Afn2 = case (al_car(It) =:= 'ptw-l') of
                true -> xa_air_opt_kd_apply_one(al_cdr(It), KdCtx);
                false ->
                    xa_air_opt_kd_apply_one(
                        xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(It, DataKinds), DataKinds),
                        KdCtx
                    )
            end,
            Meta1 = case (Meta =:= nil orelse Meta =:= []) of
                true -> nil;
                false -> xa_air_m4b_hrel_meta_push(Afn2, KdCtx, Meta)
            end,
            Afn3 = case (al_car(It) =:= 'ptw-l') of
                true -> xa_air_m4b_opt_l_fn_post_ro(Afn2, nil);
                false -> xa_air_m4b_opt_l_fn(Afn2)
            end,
            Afn4 = case (Pctx =:= nil orelse Pctx =:= []) of
                true -> Afn3;
                false -> xa_air_attach_prof_fid_one(Afn3, al_car(Pctx), al_cdr(Pctx))
            end,
            Blks = xa_air_fn_blocks(Afn3),
            Nb = xa_air_v_nblks(Blks),
            FnRefs = case al_truthy(JitP) of
                true -> nil;
                false -> xa_air_rt_shake_scan_blks(Blks, 0, Nb, nil)
            end,
            Br = case al_truthy(JitP) of
                true -> al_cons(BcloSeen, BcloAcc);
                false -> xa_air_m4b_collect_blks_bclos(Blks, Nb, BcloTbl, BcloSeen, BcloAcc)
            end,
            NbSeen = al_car(Br),
            NbAcc = al_cdr(Br),
            Jit1 = case JitP of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xa_air_rt_jit_fn_name_p(xa_air_fn_name(Afn3)) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xa_air_m4b_any_full_runtime_ref_p(FnRefs) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    xa_air_m4b_any_full_rt_until_p(NbAcc, BcloAcc)
                            end
                    end
            end,
            Rr = case al_truthy(Jit1) of
                true -> al_cons(RtSeen, RtAcc);
                false -> xa_air_m4b_dedup_refs_loop(FnRefs, RtSeen, RtAcc)
            end,
            xa_air_m4b_par_fused_lower_loop(
                al_cdr(Hfuncs),
                DataKinds,
                BcloTbl,
                Jit1,
                NbSeen,
                NbAcc,
                al_car(Rr),
                al_cdr(Rr),
                Pctx,
                KdCtx,
                Meta1,
                al_cons(Afn4, Acc)
            )
    end.

%% Compile and stream already-lowered chunk `lfuncs` with chunk-wide GC and no-heap-regs facts.
% local
xa_air_m4b_par_fused_be_loop(Lfuncs, FnLblMap, DataMap, Mod, Sst, Sdefs, Target, NogcFns, NhrCtx) ->
    case (Lfuncs =:= nil orelse Lfuncs =:= []) of
        true -> [Mod, Sst, Sdefs];
        false ->
            Res = xa_be_x64_compile_fn_with_facts_nhr(
                al_car(Lfuncs),
                FnLblMap,
                DataMap,
                Mod,
                nil,
                nil,
                Target,
                nil,
                NogcFns,
                NhrCtx
            ),
            case al_truthy(xa_air_err_p(Res)) of
                true -> error(al_cdr(Res));
                false ->
                    Payload = al_cdr(Res),
                    IrList = al_nth(0, Payload),
                    NewMod = al_nth(1, Payload),
                    Opt0 = xa_peephole_o2(IrList),
                    Nq = xa_cmod_xcmquos(NewMod),
                    Qsl = case (Nq =:= xa_cmod_xcmquos(Mod)) of
                        true -> nil;
                        false -> xa_qs_new_lbls(Nq, xa_cmod_xcmquos(Mod), NewMod, nil)
                    end,
                    Opt = case (Qsl =:= nil orelse Qsl =:= []) of
                        true -> Opt0;
                        false -> xa_qs_rewrite_ir(Opt0, Qsl, nil)
                    end,
                    Streamed = xa_par_stream_fn(Opt, Sst, Sdefs),
                    Nsst = al_car(Streamed),
                    Nsdefs = al_cdr(Streamed),
                    xa_air_m4b_par_fused_be_loop(
                        al_cdr(Lfuncs),
                        FnLblMap,
                        DataMap,
                        xa_par_reset_code(NewMod),
                        Nsst,
                        Nsdefs,
                        Target,
                        NogcFns,
                        NhrCtx
                    )
            end
    end.

%% Fast 1-pass streaming fused M4b worker loop for known full-JIT builds (`jit-p` already true, `meta` nil), skipping dead
%% runtime-shaker and builtin-closure scans per function while preserving exact output code and quote rewrites.
% local
xa_air_m4b_par_fused_stream_jit_loop(Hfuncs, DataKinds, FnLblMap, DataMap, Mod, Sst, Sdefs, Target, PtwNogc, NhrCtx, BcloSeen, BcloAcc, RtAcc, Pctx, KdCtx) ->
    case (Hfuncs =:= nil orelse Hfuncs =:= []) of
        true -> [Mod, Sst, Sdefs, true, BcloSeen, BcloAcc, RtAcc, nil];
        false ->
            It = al_car(Hfuncs),
            Afn2 = case (al_car(It) =:= 'ptw-l') of
                true ->
                    case (KdCtx =:= nil orelse KdCtx =:= []) of
                        true -> al_cdr(It);
                        false -> xa_air_opt_kd_apply_one(al_cdr(It), KdCtx)
                    end;
                false ->
                    L0 = xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(It, DataKinds), DataKinds),
                    case (KdCtx =:= nil orelse KdCtx =:= []) of
                        true -> L0;
                        false -> xa_air_opt_kd_apply_one(L0, KdCtx)
                    end
            end,
            Afn3 = case (al_car(It) =:= 'ptw-l') of
                true -> xa_air_m4b_opt_l_fn_post_ro(Afn2, nil);
                false -> xa_air_m4b_opt_l_fn(Afn2)
            end,
            Afn4 = case (Pctx =:= nil orelse Pctx =:= []) of
                true -> Afn3;
                false -> xa_air_attach_prof_fid_one(Afn3, al_car(Pctx), al_cdr(Pctx))
            end,
            Res = xa_be_x64_compile_fn_with_facts_nhr(
                Afn4,
                FnLblMap,
                DataMap,
                Mod,
                nil,
                nil,
                Target,
                nil,
                PtwNogc,
                NhrCtx
            ),
            case al_truthy(xa_air_err_p(Res)) of
                true -> error(al_cdr(Res));
                false ->
                    Payload = al_cdr(Res),
                    IrList = al_nth(0, Payload),
                    NewMod = al_nth(1, Payload),
                    Opt0 = xa_peephole_o2(IrList),
                    Nq = xa_cmod_xcmquos(NewMod),
                    Qsl = case (Nq =:= xa_cmod_xcmquos(Mod)) of
                        true -> nil;
                        false -> xa_qs_new_lbls(Nq, xa_cmod_xcmquos(Mod), NewMod, nil)
                    end,
                    Opt = case (Qsl =:= nil orelse Qsl =:= []) of
                        true -> Opt0;
                        false -> xa_qs_rewrite_ir(Opt0, Qsl, nil)
                    end,
                    Streamed = xa_par_stream_fn(Opt, Sst, Sdefs),
                    xa_air_m4b_par_fused_stream_jit_loop(
                        al_cdr(Hfuncs),
                        DataKinds,
                        FnLblMap,
                        DataMap,
                        xa_par_reset_code(NewMod),
                        al_car(Streamed),
                        al_cdr(Streamed),
                        Target,
                        PtwNogc,
                        NhrCtx,
                        BcloSeen,
                        BcloAcc,
                        RtAcc,
                        Pctx,
                        KdCtx
                    )
            end
    end.

%% Streaming 1-pass fused M4b worker loop for large chunks (>128 fns): drops each AIR-L function immediately after
%% codegen so nursery/GC pressure stays O(1), while forwarding whole-PTW `ptw-nogc` + `nhr-ctx` facts.
% local
xa_air_m4b_par_fused_stream_loop(Hfuncs, DataKinds, FnLblMap, DataMap, BcloTbl, Mod, Sst, Sdefs, Target, PtwNogc, NhrCtx, JitP, BcloSeen, BcloAcc, RtSeen, RtAcc, Pctx, KdCtx, Meta) ->
    case (Hfuncs =:= nil orelse Hfuncs =:= []) of
        true -> [Mod, Sst, Sdefs, JitP, BcloSeen, BcloAcc, RtAcc, Meta];
        false -> case (al_truthy(JitP) andalso (Meta =:= nil orelse Meta =:= [])) of
            true -> xa_air_m4b_par_fused_stream_jit_loop(
                Hfuncs,
                DataKinds,
                FnLblMap,
                DataMap,
                Mod,
                Sst,
                Sdefs,
                Target,
                PtwNogc,
                NhrCtx,
                BcloSeen,
                BcloAcc,
                RtAcc,
                Pctx,
                KdCtx
            );
            false -> It = al_car(Hfuncs),
            Afn2 = case (al_car(It) =:= 'ptw-l') of
                true -> xa_air_opt_kd_apply_one(al_cdr(It), KdCtx);
                false ->
                    xa_air_opt_kd_apply_one(
                        xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(It, DataKinds), DataKinds),
                        KdCtx
                    )
            end,
            Meta1 = case (Meta =:= nil orelse Meta =:= []) of
                true -> nil;
                false -> xa_air_m4b_hrel_meta_push(Afn2, KdCtx, Meta)
            end,
            Afn3 = case (al_car(It) =:= 'ptw-l') of
                true -> xa_air_m4b_opt_l_fn_post_ro(Afn2, nil);
                false -> xa_air_m4b_opt_l_fn(Afn2)
            end,
            Afn4 = case (Pctx =:= nil orelse Pctx =:= []) of
                true -> Afn3;
                false -> xa_air_attach_prof_fid_one(Afn3, al_car(Pctx), al_cdr(Pctx))
            end,
            Blks = xa_air_fn_blocks(Afn3),
            Nb = xa_air_v_nblks(Blks),
            FnRefs = case al_truthy(JitP) of
                true -> nil;
                false -> xa_air_rt_shake_scan_blks(Blks, 0, Nb, nil)
            end,
            Br = case al_truthy(JitP) of
                true -> al_cons(BcloSeen, BcloAcc);
                false -> xa_air_m4b_collect_blks_bclos(Blks, Nb, BcloTbl, BcloSeen, BcloAcc)
            end,
            NbSeen = al_car(Br),
            NbAcc = al_cdr(Br),
            Jit1 = case JitP of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xa_air_rt_jit_fn_name_p(xa_air_fn_name(Afn3)) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xa_air_m4b_any_full_runtime_ref_p(FnRefs) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    xa_air_m4b_any_full_rt_until_p(NbAcc, BcloAcc)
                            end
                    end
            end,
            Rr = case al_truthy(Jit1) of
                true -> al_cons(RtSeen, RtAcc);
                false -> xa_air_m4b_dedup_refs_loop(FnRefs, RtSeen, RtAcc)
            end,
            Afn4b = case ((not al_truthy(JitP)) andalso
                (not al_truthy(Jit1)) andalso
                (not (KdCtx =:= nil orelse KdCtx =:= [])) andalso
                al_null(xa_cmod_sandbox_p(Mod))) of
                true -> xa_air_opt_no_sb2_fn(Afn4);
                false -> Afn4
            end,
            Res = xa_be_x64_compile_fn_with_facts_nhr(
                Afn4b,
                FnLblMap,
                DataMap,
                Mod,
                nil,
                nil,
                Target,
                nil,
                PtwNogc,
                NhrCtx
            ),
            case al_truthy(xa_air_err_p(Res)) of
                true -> error(al_cdr(Res));
                false ->
                    Payload = al_cdr(Res),
                    IrList = al_nth(0, Payload),
                    NewMod = al_nth(1, Payload),
                    Opt0 = xa_peephole_o2(IrList),
                    Nq = xa_cmod_xcmquos(NewMod),
                    Qsl = case (Nq =:= xa_cmod_xcmquos(Mod)) of
                        true -> nil;
                        false -> xa_qs_new_lbls(Nq, xa_cmod_xcmquos(Mod), NewMod, nil)
                    end,
                    Opt = case (Qsl =:= nil orelse Qsl =:= []) of
                        true -> Opt0;
                        false -> xa_qs_rewrite_ir(Opt0, Qsl, nil)
                    end,
                    Streamed = xa_par_stream_fn(Opt, Sst, Sdefs),
                    xa_air_m4b_par_fused_stream_loop(
                        al_cdr(Hfuncs),
                        DataKinds,
                        FnLblMap,
                        DataMap,
                        BcloTbl,
                        xa_par_reset_code(NewMod),
                        al_car(Streamed),
                        al_cdr(Streamed),
                        Target,
                        PtwNogc,
                        NhrCtx,
                        Jit1,
                        NbSeen,
                        NbAcc,
                        al_car(Rr),
                        al_cdr(Rr),
                        Pctx,
                        KdCtx,
                        Meta1
                    )
            end
        end
    end.

%% Union two optional string-set maps (`a` and `b`), returning nil when both are empty.
% local
xa_air_m4b_union_sets(A, B) ->
    case (A =:= nil orelse A =:= []) of
        true -> B;
        false -> case (B =:= nil orelse B =:= []) of
            true -> A;
            false -> xa_air_m4b_union_keys(maps:keys(B), A)
        end
    end.

% local
xa_air_m4b_union_keys(Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> xa_air_m4b_union_keys(al_cdr(Ks), al_put(Acc, al_car(Ks), true))
    end.

%% Merge chunk-local `nhr-ctx` with precomputed whole-PTW `nhr-m` (`nil` or map).
% local
xa_air_m4b_merge_nhr_ctx(NhrCtx, PtwNhr, Target) ->
    case (PtwNhr =:= nil orelse PtwNhr =:= []) of
        true -> NhrCtx;
        false -> case ((is_list(NhrCtx) andalso NhrCtx =/= []) andalso al_truthy(xa_cmod_map_p(al_car(NhrCtx)))) of
            true -> al_cons(xa_air_m4b_union_sets(al_car(NhrCtx), PtwNhr), al_cdr(NhrCtx));
            false -> al_cons(PtwNhr, xa_air_ra_target_x64_for_nhr(Target))
        end
    end.

%% Fused M4b worker inner loop with optional precomputed whole-PTW facts and optional `hrel` metadata capture (`want-meta`).
xa_air_m4b_par_fused_chunk_loop_meta(Hfuncs, DataKinds, FnLblMap, DataMap, BcloTbl, Mod, Sst, Sdefs, Target, JitP, BcloSeen, BcloAcc, RtSeen, RtAcc, Pctx, KdCtx, PtwFacts, WantMeta) ->
    PtwNogc = case (is_list(PtwFacts) andalso PtwFacts =/= []) of
        true -> al_car(PtwFacts);
        false -> nil
    end,
    PtwNhr = case (is_list(PtwFacts) andalso PtwFacts =/= []) of
        true -> al_cdr(PtwFacts);
        false -> nil
    end,
    Meta0 = case al_truthy(WantMeta) of
        true -> [meta];
        false -> nil
    end,
    case (xa_list_len(Hfuncs) > 128) of
        true ->
            xa_air_m4b_par_fused_stream_loop(
                Hfuncs,
                DataKinds,
                FnLblMap,
                DataMap,
                BcloTbl,
                Mod,
                Sst,
                Sdefs,
                Target,
                PtwNogc,
                case (PtwNhr =:= nil orelse PtwNhr =:= []) of
                    true -> al_cons(local, xa_air_ra_target_x64_for_nhr(Target));
                    false -> al_cons(PtwNhr, xa_air_ra_target_x64_for_nhr(Target))
                end,
                JitP,
                BcloSeen,
                BcloAcc,
                RtSeen,
                RtAcc,
                Pctx,
                KdCtx,
                Meta0
            );
        false ->
            Lr = xa_air_m4b_par_fused_lower_loop(
                Hfuncs,
                DataKinds,
                BcloTbl,
                JitP,
                BcloSeen,
                BcloAcc,
                RtSeen,
                RtAcc,
                Pctx,
                KdCtx,
                Meta0,
                nil
            ),
            Lfuncs0 = al_nth(0, Lr),
            Lfuncs = case ((not al_truthy(JitP)) andalso
                (not al_truthy(al_nth(1, Lr))) andalso
                (not (KdCtx =:= nil orelse KdCtx =:= [])) andalso
                al_null(xa_cmod_sandbox_p(Mod))) of
                true -> xa_air_opt_no_sb2_fns(Lfuncs0, nil);
                false -> Lfuncs0
            end,
            NogcFns = xa_air_m4b_union_sets(xa_be_x64_compute_nogc_fns(Lfuncs), PtwNogc),
            NhrCtx = xa_air_m4b_merge_nhr_ctx(xa_be_x64_mk_nhr_ctx(Lfuncs, Target), PtwNhr, Target),
            Br = xa_air_m4b_par_fused_be_loop(Lfuncs, FnLblMap, DataMap, Mod, Sst, Sdefs, Target, NogcFns, NhrCtx),
            [
                al_nth(0, Br),
                al_nth(1, Br),
                al_nth(2, Br),
                al_nth(1, Lr),
                al_nth(2, Lr),
                al_nth(3, Lr),
                al_nth(4, Lr),
                al_nth(5, Lr)
            ]
    end.

%% Fused M4b worker inner loop with optional precomputed whole-PTW `(ptw-nogc . ptw-nhr)` facts.
xa_air_m4b_par_fused_chunk_loop_ex(Hfuncs, DataKinds, FnLblMap, DataMap, BcloTbl, Mod, Sst, Sdefs, Target, JitP, BcloSeen, BcloAcc, RtSeen, RtAcc, Pctx, KdCtx, PtwFacts) ->
    xa_air_m4b_par_fused_chunk_loop_meta(
        Hfuncs,
        DataKinds,
        FnLblMap,
        DataMap,
        BcloTbl,
        Mod,
        Sst,
        Sdefs,
        Target,
        JitP,
        BcloSeen,
        BcloAcc,
        RtSeen,
        RtAcc,
        Pctx,
        KdCtx,
        PtwFacts,
        nil
    ).

%% Fused M4b worker inner loop (wrapper without precomputed PTW facts).
xa_air_m4b_par_fused_chunk_loop(Hfuncs, DataKinds, FnLblMap, DataMap, BcloTbl, Mod, Sst, Sdefs, Target, JitP, BcloSeen, BcloAcc, RtSeen, RtAcc, Pctx, KdCtx) ->
    xa_air_m4b_par_fused_chunk_loop_ex(
        Hfuncs,
        DataKinds,
        FnLblMap,
        DataMap,
        BcloTbl,
        Mod,
        Sst,
        Sdefs,
        Target,
        JitP,
        BcloSeen,
        BcloAcc,
        RtSeen,
        RtAcc,
        Pctx,
        KdCtx,
        nil
    ).

%% Whether source-level instrumentation requires preserving M4b calls as written.
xa_air_m4b_no_inline_p(Cmod, Prof) ->
    case Prof of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_cmod_trace_fn(Cmod) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_cmod_contracts_p(Cmod)
            end
    end.

%% Find private inlinees using the -O2 inliner's 95-node AST screen, without admitting a self-recursive peel.
xa_air_m4b_inline_candidates(Names, Funs, Counts, Utbl, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Name = al_car(Names),
            Count = xa_o2_cc_get(Name, Counts),
            Rec = xa_sb_get_val(Name, Funs),
            Body = al_nth(3, Rec),
            Uniq = al_cdr(xa_uq_utbl_get(Name, Utbl)),
            Cost = case ((Count > 0) andalso
                (Count =< 3) andalso
                (al_nth(1, Rec) =< 6) andalso
                (is_list(Body) andalso Body =/= []) andalso
                al_null(al_cdr(Body)) andalso
                (Uniq =:= nil orelse Uniq =:= [])) of
                true -> xa_o2_inline_ast_loop(Body, Name, Funs, 0, 0, 0);
                false -> nil
            end,
            xa_air_m4b_inline_candidates(
                al_cdr(Names),
                Funs,
                Counts,
                Utbl,
                case (al_truthy(Cost) andalso
                    (al_nth(1, Cost) =:= 0) andalso
                    ((Count =:= 1) orelse (al_car(Cost) =< 35))) of
                    true -> al_put(Acc, Name, Count);
                    false -> Acc
                end
            )
    end.

%% Thin inlinee screen over every definition the private screen did not pick: called at least once, non-recursive, at
%% most 8 parameters, none unique, and a single-form body of at most 16 AST nodes (accessor-style getters and the thin
%% wrappers a module exports over its private kernels). Maps a private name to 0 and any other name to -1; the lowered
%% body must still fit the thin AIR budget (`xa-air-m4b-thin-fits-p`).
% local
xa_air_m4b_inline_thin_cands(Names, Funs, Counts, Utbl, Privs, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Name = al_car(Names),
            Rec = xa_sb_get_val(Name, Funs),
            Body = al_nth(3, Rec),
            Cost = case ((not maps:is_key(Name, Acc)) andalso
                (xa_o2_cc_get(Name, Counts) > 0) andalso
                is_number(al_nth(1, Rec)) andalso
                (al_nth(1, Rec) =< 8) andalso
                (is_list(Body) andalso Body =/= []) andalso
                al_null(al_cdr(Body)) andalso
                al_null(al_cdr(xa_uq_utbl_get(Name, Utbl)))) of
                true -> xa_o2_inline_ast_loop(Body, Name, Funs, 0, 0, 0);
                false -> nil
            end,
            xa_air_m4b_inline_thin_cands(
                al_cdr(Names),
                Funs,
                Counts,
                Utbl,
                Privs,
                case (al_truthy(Cost) andalso
                    (al_nth(1, Cost) =:= 0) andalso
                    (al_car(Cost) =< case al_truthy(xa_sb_has_p(Name, Privs)) of
                        true -> 28;
                        false -> 16
                    end)) of
                    true ->
                        al_put(Acc, Name, case al_truthy(xa_sb_has_p(Name, Privs)) of
                    true -> 0;
                    false -> -1
                end);
                    false -> Acc
                end
            )
    end.

%% Reuse the -O2 inliner's call-site cost estimate for private callees (count >= 1) and add the thin screen's entries
%% (0 for private, -1 for exported names). Dead-definition removal separately proves there are no references.
xa_air_m4b_inline_plan(Cmod) ->
    Locals = xa_cmod_xcmlocals(Cmod),
    Names = xa_cmod_xcmfunord(Cmod),
    Exports = xa_build_name_set(xa_cmod_xcmexports(Cmod), nil),
    Private = xa_air_m4b_inline_private(Names, Locals, Exports, nil),
    Funs = xa_cmod_xcmfuns(Cmod),
    Utbl = xa_cmod_utbl(Cmod),
    Counts = xa_o2_cc_defuns(Names, Funs, xa_o2_cc_scan(xa_cmod_xcmtops(Cmod), "", Funs, #{})),
    xa_air_m4b_inline_thin_cands(
        Names,
        Funs,
        Counts,
        Utbl,
        xa_build_name_set(Private, nil),
        case (Private =:= nil orelse Private =:= []) of
            true -> #{};
            false -> xa_air_m4b_inline_candidates(Private, Funs, Counts, Utbl, #{})
        end
    ).

%% Collect only private definitions which are not named in an explicit export list.
xa_air_m4b_inline_private(Names, Locals, Exports, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Name = al_car(Names),
            xa_air_m4b_inline_private(
                al_cdr(Names),
                Locals,
                Exports,
                case (al_truthy(xa_sb_get_val(Name, Locals)) andalso (not al_truthy(xa_sb_has_p(Name, Exports)))) of
                    true -> al_cons(Name, Acc);
                    false -> Acc
                end
            )
    end.

%% Reject context-sensitive ops and ownership facts before reusing the AIR-H instruction cloner.
xa_air_m4b_inline_safe_insts(Insts, I, N, Vt, Kinds) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_inst_op(Ins),
            case (not ((Op =:= "h.catch.enter") orelse
                (Op =:= "h.catch.exit") orelse
                (Op =:= "h.arena.enter") orelse
                (Op =:= "h.arena.exit") orelse
                (Op =:= "h.clo.new") orelse
                (Op =:= "h.case") orelse
                (Op =:= "call.clo") orelse
                (Op =:= "h.mv.call") orelse
                ((Op =:= "call.rt") andalso
                    al_truthy(xa_air_v_fbip_rt_p(xa_air_v_callee_name(xa_air_inst_args(Ins))))))) of
                true ->
                    case (not al_truthy(xa_air_v_is_consuming_p(Ins))) of
                        true ->
                            case (not al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(Ins), "unique"))) of
                                true ->
                                    case (not al_truthy(xa_air_opt_h_inline_dsts_unique_p(xa_air_inst_dsts(Ins), Vt))) of
                                        true ->
                                            case al_truthy(xa_air_m4b_inline_data_ok_p(xa_air_inst_args(Ins), Kinds)) of
                                                true ->
                                                    xa_air_m4b_inline_safe_insts(Insts, al_wrap((I + 1)), N, Vt, Kinds);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% `xa-air-opt-h-inline-data-ok-p` that also admits a boxed `f64` literal (immutable shared data, as the single M4b data
%% list makes every label module-wide), so an `f64` kernel comparing against `0.0` stays inlinable.
% local
xa_air_m4b_inline_data_ok_p(Args, Kinds) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false -> case ((xa_air_v_op_tag(al_car(Args)) =:= 'imm-data') andalso
            (maps:get(al_str(xa_air_v_op_arg1(al_car(Args))), Kinds, nil) =:= "f64")) of
            true -> xa_air_m4b_inline_data_ok_p(al_cdr(Args), Kinds);
            false -> case al_truthy(xa_air_opt_h_inline_data_ok_p([al_car(Args)], Kinds)) of
                true -> xa_air_m4b_inline_data_ok_p(al_cdr(Args), Kinds);
                false -> nil
            end
        end
    end.

%% Normalize a fixed-width forwarding tail call so each cloned exit can jump to the caller's continuation.
xa_air_m4b_inline_returning_block(Blk, Sigs, Nrets, Rets, Used, Next) ->
    Term = xa_air_blk_term(Blk),
    Args = xa_air_term_args(Term),
    Op = xa_air_term_op(Term),
    Sig = case (Op =:= "tailcall") of
        true -> xa_sb_get_val(xa_air_v_callee_name(Args), Sigs);
        false -> nil
    end,
    Tret = case (al_truthy(Sig) andalso (xa_list_len(Sig) > 5) andalso al_pairp(al_nth(5, Sig))) of
        true -> al_cdr(al_nth(5, Sig));
        false -> "val"
    end,
    case (not al_truthy(xa_air_v_tailcall_op_p(Op))) of
        true -> al_cons(Blk, Next);
        false -> case (al_truthy(Sig) andalso
            al_null(xa_air_term_attrs(Term)) andalso
            (al_nth(1, Sig) =:= Nrets) andalso
            (((Nrets =:= 1) andalso (Tret =:= al_car(Rets))) orelse
                ((Nrets > 1) andalso al_truthy(al_nth(4, Sig))))) of
            true -> Fr = xa_air_m4b_inline_results(Rets, Used, Next, nil),
            Dsts = al_car(Fr),
            C = xa_air_mk_inst(
                Dsts,
                "call",
                Args,
                xa_air_m4b_inline_call_facts(Sig, Nrets, Tret),
                xa_air_term_src(Term),
                case (Nrets > 1) of
                    true -> [["mv-exact", true]];
                    false -> nil
                end
            ),
            Insts = xa_air_blk_insts(Blk),
            Ni = xa_air_list_to_vec(lists:reverse(al_cons(C, xa_air_opt_vec_to_rev_list(Insts, 0, al_len(Insts), nil)))),
            Ret = xa_air_mk_term("ret", xa_air_m4b_inline_result_ops(Dsts, nil), xa_air_term_src(Term), nil),
            al_cons(xa_air_mk_blk(
    xa_air_blk_id(Blk),
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    Ni,
    Ret,
    xa_air_blk_attrs(Blk)
), al_cdr(Fr));
            false -> nil
        end
    end.

%% The fact a normalized single-value `val` tail call's result carries: the one its target's single return guard proves
%% (as `xa-air-l-emit-call1` gives every direct call), so a join of an inlined chain keeps the result's `f64` kind.
% local
xa_air_m4b_inline_call_facts(Sig, Nrets, Tret) ->
    Rg = case ((Nrets =:= 1) andalso (Tret =:= "val")) of
        true -> al_nth(3, Sig);
        false -> nil
    end,
    F = case ((is_list(Rg) andalso Rg =/= []) andalso al_null(al_cdr(Rg))) of
        true -> xa_air_l_retguard_fact(al_car(Rg));
        false -> nil
    end,
    case (F =:= nil orelse F =:= []) of
        true -> nil;
        false -> [F]
    end.

%% Make collision-free AIR destinations preserving exact return types for a fixed-width tail call.
xa_air_m4b_inline_results(Rets, Used, Next, Acc) ->
    case (Rets =:= nil orelse Rets =:= []) of
        true -> al_cons(lists:reverse(Acc), Next);
        false ->
            Fr = xa_air_opt_fresh_var("inlret", Next, Used),
            xa_air_m4b_inline_results(al_cdr(Rets), Used, al_cdr(Fr), al_cons([al_car(Fr), al_car(Rets)], Acc))
    end.

%% Project SSA variables from a fixed-width result list.
xa_air_m4b_inline_result_ops(Dsts, Acc) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_m4b_inline_result_ops(al_cdr(Dsts), al_cons([var, al_car(al_car(Dsts))], Acc))
    end.

%% Validate an acyclic lowered body and normalize its fixed-width exits for the existing AIR cloner.
xa_air_m4b_inline_callee_blocks(Blocks, I, N, Vt, Kinds, Sigs, Nrets, Rets, Next, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Blocks, I),
            Ins = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            Op = xa_air_term_op(Term),
            case ((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) andalso
                al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(Blk), Vt)) andalso
                al_truthy(xa_air_m4b_inline_safe_insts(Ins, 0, al_len(Ins), Vt, Kinds)) andalso
                al_truthy(case (Op =:= "ret") of
                    true -> (al_null(xa_air_term_attrs(Term)) andalso (xa_list_len(xa_air_term_args(Term)) =:= Nrets));
                    false ->
                        case (Op =:= "jump") of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case (Op =:= "br") of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        case (Op =:= "switch") of
                                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                            _ ->
                                                case (Op =:= "trap") of
                                                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                    _ ->
                                                        xa_air_v_tailcall_op_p(Op)
                                                end
                                        end
                                end
                        end
                end)) of
                true ->
                    R = xa_air_m4b_inline_returning_block(Blk, Sigs, Nrets, Rets, Vt, Next),
                    case al_truthy(R) of
                        true ->
                            xa_air_m4b_inline_callee_blocks(
                                Blocks,
                                al_wrap((I + 1)),
                                N,
                                Vt,
                                Kinds,
                                Sigs,
                                Nrets,
                                Rets,
                                al_cdr(R),
                                al_cons(al_car(R), Acc)
                            );
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Index private fixed-width callees with bounded, acyclic AIR bodies; keep all of their lowered type checks. A callee
%% must also pass xa-air-m4b-inline-capfree-p (`fmap` maps names to functions), so a clone never moves a capability.
xa_air_m4b_inline_air_candidates(Fns, Plan, Sigs, Kinds, Fmap, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            Name = xa_air_fn_name(Fn),
            Sig = case maps:is_key(Name, Plan) of
                true -> xa_sb_get_val(Name, Sigs);
                false -> nil
            end,
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Rets = xa_air_fn_rets(Fn),
            Nrets = case al_truthy(Sig) of
                true -> al_nth(1, Sig);
                false -> 0
            end,
            New = case (al_truthy(Sig) andalso
                (Nrets > 0) andalso
                (xa_list_len(Rets) =:= Nrets) andalso
                ((Nrets =:= 1) orelse al_truthy(al_nth(4, Sig))) andalso
                (Nb =< 16) andalso
                (xa_air_fn_caps(Fn) =:= 0) andalso
                (not al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(Fn))) andalso
                al_truthy(xa_air_opt_h_inline_acyclic_p(Blocks, xa_air_fn_blkidx(Fn))) andalso
                al_truthy(xa_air_m4b_inline_capfree_p(Fn, Fmap))) of
                true ->
                    xa_air_m4b_inline_callee_blocks(
                        Blocks,
                        0,
                        Nb,
                        xa_air_fn_valtbl(Fn),
                        Kinds,
                        Sigs,
                        Nrets,
                        Rets,
                        0,
                        nil
                    );
                false -> nil
            end,
            xa_air_m4b_inline_air_candidates(
                al_cdr(Fns),
                Plan,
                Sigs,
                Kinds,
                Fmap,
                case al_truthy(New) of
                    true -> al_put(Acc, Name, xa_air_opt_rebuild_fn(Fn, xa_air_list_to_vec(New)));
                    false -> Acc
                end
            )
    end.

%% True when `fn` is pure under an empty capability grant: the AIR verifier's capability walk (xa-air-v-caps-eff-blks,
%% zero caps, unprivileged) finds no `(cap ...)` / `(caps ...)` attribute, privileged op, unproven-pure dynamic call or
%% call of a function holding a capability (`fmap` maps names to functions). Inlining such a body into any caller,
%% under any `--caps` grant, adds no capability use to it.
% local
xa_air_m4b_inline_capfree_p(Fn, Fmap) ->
    Bs = xa_air_fn_blocks(Fn),
    al_null(al_cdr(xa_air_v_caps_eff_blks(Bs, 0, al_len(Bs), nil, 0, Fmap, xa_air_fn_name(Fn), 0, nil))).

%% The inline plan `acc` with the raw worker of each dual-entry function among `names` (the xa-air-l-dual-target of its
%% signature in `sigs`) given its wrapper's plan entry: every direct call of the function enters the worker, so the
%% inliner takes the worker there, and a call site it skips still passes `f64` arguments unboxed.
% local
xa_air_m4b_inline_plan_duals(Names, Sigs, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            W = xa_air_l_dual_target(xa_sb_get_val(al_car(Names), Sigs)),
            xa_air_m4b_inline_plan_duals(
                al_cdr(Names),
                Sigs,
                case is_list(W) of
                    true -> al_put(Acc, W, maps:get(al_car(Names), Acc, nil));
                    false -> Acc
                end
            )
    end.

%% Thin AIR budget: a normalized private `def-` inlinee of at most 20 instructions over at most 10 blocks (or an
%% exported cross-module thin callee of at most 8 instructions over at most 8 blocks).
% local
xa_air_m4b_thin_fits_p(Fn, PrivP) ->
    Blocks = xa_air_fn_blocks(Fn),
    ((al_len(Blocks) =< case al_truthy(PrivP) of
            true -> 10;
            false -> 8
        end) andalso
        (xa_air_opt_h_inline_count_insts_blks(Blocks, 0, al_len(Blocks), 0) =< case al_truthy(PrivP) of
            true -> 20;
            false -> 8
        end)).

%% Split the normalized candidates `cands` (names `names`): thin ones join the thin set and inline under the per-caller
%% thin cap, other ones stay only when the private screen picked them (plan count >= 1). Returns `(cands . thin)`.
% local
xa_air_m4b_inline_thin_split(Names, Cands, Plan, Acc, Thin) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Acc, Thin);
        false ->
            Nm = al_car(Names),
            Fn = maps:get(Nm, Cands, nil),
            Pv = maps:get(Nm, Plan, nil),
            Tp = xa_air_m4b_thin_fits_p(Fn, (is_number(Pv) andalso (Pv >= 0))),
            xa_air_m4b_inline_thin_split(
                al_cdr(Names),
                Cands,
                Plan,
                case (al_truthy(Tp) orelse (is_number(Pv) andalso (Pv > 0))) of
                    true -> al_put(Acc, Nm, Fn);
                    false -> Acc
                end,
                case al_truthy(Tp) of
                    true -> al_put(Thin, Nm, true);
                    false -> Thin
                end
            )
    end.

%% The entries of map `m` whose names `keep` holds.
% local
xa_air_m4b_inline_sub_map(Names, M, Keep, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> case maps:is_key(al_car(Names), Keep) of
            true -> xa_air_m4b_inline_sub_map(
                al_cdr(Names),
                M,
                Keep,
                al_put(Acc, al_car(Names), maps:get(al_car(Names), M, nil))
            );
            false -> xa_air_m4b_inline_sub_map(al_cdr(Names), M, Keep, Acc)
        end
    end.

%% Collapse thin-to-thin chains once, keeping an expanded body within the private (28/14) or exported (16/12) cap.
% local
xa_air_m4b_inline_thin_chain(Names, Cands, Thin, Tcands, Plan, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(Names),
            Fn = maps:get(Nm, Cands, nil),
            Pv = maps:get(Nm, Plan, nil),
            PrivP = (is_number(Pv) andalso (Pv >= 0)),
            Nf = case maps:is_key(Nm, Thin) of
                true -> al_car(xa_air_m4b_inline_air_fns([Fn], Tcands, Thin, nil));
                false -> Fn
            end,
            Nbs = xa_air_fn_blocks(Nf),
            xa_air_m4b_inline_thin_chain(
                al_cdr(Names),
                Cands,
                Thin,
                Tcands,
                Plan,
                al_put(Acc, Nm, case ((not (Nf =:= Fn)) andalso
                    (al_len(Nbs) =< case al_truthy(PrivP) of
                        true -> 14;
                        false -> 12
                    end) andalso
                    (xa_air_opt_h_inline_count_insts_blks(Nbs, 0, al_len(Nbs), 0) =< case al_truthy(PrivP) of
                        true -> 28;
                        false -> 16
                    end)) of
                    true -> Nf;
                    false -> Fn
                end)
            )
    end.

%% Final candidate set for one compile: the private picks plus thin callees with their thin chains collapsed.
%% Returns `(cands . thin)`.
% local
xa_air_m4b_inline_final_cands(Cands0, Plan) ->
    Ct = xa_air_m4b_inline_thin_split(maps:keys(Cands0), Cands0, Plan, #{}, #{}),
    Cands = al_car(Ct),
    Thin = al_cdr(Ct),
    case (al_len(Thin) =:= 0) of
        true -> Ct;
        false ->
            al_cons(xa_air_m4b_inline_thin_chain(
    maps:keys(Cands),
    Cands,
    Thin,
    xa_air_m4b_inline_sub_map(maps:keys(Cands), Cands, Thin, #{}),
    Plan,
    #{}
), Thin)
    end.

%% Pick an ordinary direct call whose result ABI agrees exactly with the normalized inlinee.
xa_air_m4b_inline_call_candidate(Ins, Caller, Candidates) ->
    Args = xa_air_inst_args(Ins),
    Name = case (xa_air_inst_op(Ins) =:= "call") of
        true -> xa_air_v_callee_name(Args);
        false -> nil
    end,
    Cand = case (al_truthy(Name) andalso (not (Name =:= xa_air_fn_name(Caller)))) of
        true -> maps:get(Name, Candidates, nil);
        false -> nil
    end,
    Attrs = xa_air_inst_attrs(Ins),
    Dsts = xa_air_inst_dsts(Ins),
    Vt = xa_air_fn_valtbl(Caller),
    case (al_truthy(Cand) andalso
        ((Attrs =:= nil orelse Attrs =:= []) orelse (Attrs =:= [["mv-exact", true]])) andalso
        (not al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(Ins), "unique"))) andalso
        (not al_truthy(xa_air_opt_h_inline_dsts_unique_p(Dsts, Vt))) andalso
        al_truthy(xa_air_opt_h_inline_dsts_match_p(Dsts, xa_air_fn_rets(Cand))) andalso
        al_truthy(xa_air_opt_h_inline_args_match_p(al_cdr(Args), xa_air_fn_params(Cand), Vt))) of
        true -> Cand;
        false -> nil
    end.

%% Split the original block once per selected call. Never rescan a cloned body, including mutual recursion.
%% `ctx` is `(vt cnt used-bnames b-cnt out n-private thin n-thin cold)`: at most 3 private and 16 thin sites per caller,
%% and no thin site in a cold block (`cold` marks the original block being scanned), where inlining buys nothing.
xa_air_m4b_inline_block(Ins, I, N, CurName, Params, Attrs, Term, Caller, Candidates, Acc, Ctx) ->
    case (I >= N) of
        true ->
            [
                al_cons(xa_air_mk_blk(0, CurName, Params, xa_air_list_to_vec(lists:reverse(Acc)), Term, Attrs), al_nth(4, Ctx)),
                al_nth(0, Ctx),
                al_nth(1, Ctx),
                al_nth(2, Ctx),
                al_nth(3, Ctx),
                al_nth(5, Ctx),
                al_nth(7, Ctx)
            ];
        false ->
            Site = al_at(Ins, I),
            Cand0 = xa_air_m4b_inline_call_candidate(Site, Caller, Candidates),
            ThinP = case al_truthy(Cand0) of
                true ->
                    maps:is_key(xa_air_fn_name(Cand0), al_nth(6, Ctx));
                false -> nil
            end,
            Cand = case (Cand0 =:= nil orelse Cand0 =:= []) of
                true -> nil;
                false -> case al_truthy(ThinP) of
                    true -> case ((al_nth(7, Ctx) < 16) andalso (not al_truthy(al_nth(8, Ctx)))) of
                        true -> Cand0;
                        false -> nil
                    end;
                    false -> case (al_nth(5, Ctx) < 3) of
                        true -> Cand0;
                        false -> nil
                    end
                end
            end,
            case (Cand =:= nil orelse Cand =:= []) of
                true ->
                    xa_air_m4b_inline_block(
                        Ins,
                        al_wrap((I + 1)),
                        N,
                        CurName,
                        Params,
                        Attrs,
                        Term,
                        Caller,
                        Candidates,
                        al_cons(Site, Acc),
                        Ctx
                    );
                false ->
                    Blocks = xa_air_fn_blocks(Cand),
                    Src = xa_air_inst_src(Site),
                    Abn = xa_air_opt_h_inline_alloc_bnames(Blocks, 0, al_len(Blocks), al_nth(2, Ctx), al_nth(3, Ctx), #{}),
                    Bmap = al_nth(2, Abn),
                    Post = xa_air_opt_fresh_var("inljoin", al_nth(1, Abn), al_nth(0, Abn)),
                    Entry = maps:get(xa_air_blk_name(al_at(Blocks, 0)), Bmap, nil),
                    Args = al_cdr(xa_air_inst_args(Site)),
                    Bp = xa_air_opt_h_inline_bind_params(
                        xa_air_fn_params(Cand),
                        Args,
                        Src,
                        al_nth(0, Ctx),
                        xa_air_fn_valtbl(Caller),
                        al_nth(1, Ctx),
                        #{},
                        Acc,
                        0
                    ),
                    Jmp = xa_air_mk_term("jump", [['blk-ref', Entry, nil]], Src, nil),
                    Pre = xa_air_mk_blk(0, CurName, Params, xa_air_list_to_vec(lists:reverse(al_nth(4, Bp))), Jmp, Attrs),
                    Crpo = al_car(xa_air_opt_blks_rpo(Blocks, xa_air_fn_blkidx(Cand))),
                    Cl = xa_air_opt_h_inline_clone_blks_rpo(
                        Crpo,
                        Blocks,
                        Bmap,
                        al_car(Post),
                        xa_dws_inl_ctx(Src, xa_air_fn_name(Cand), al_car(Post)),
                        al_nth(0, Bp),
                        al_nth(1, Bp),
                        al_nth(2, Bp),
                        al_nth(3, Bp),
                        0,
                        #{}
                    ),
                    Out = xa_air_m4b_inline_clones(al_nth(5, Cl), 0, al_nth(4, Cl), al_cons(Pre, al_nth(4, Ctx))),
                    PostParams = xa_air_m4b_inline_post_params(xa_air_inst_dsts(Site), xa_air_inst_facts(Site), nil),
                    Next = [
                        al_nth(0, Cl),
                        al_nth(2, Cl),
                        al_put(al_nth(0, Abn), al_car(Post), true),
                        al_cdr(Post),
                        Out,
                        case al_truthy(ThinP) of
                            true -> al_nth(5, Ctx);
                            false -> al_wrap((al_nth(5, Ctx) + 1))
                        end,
                        al_nth(6, Ctx),
                        case al_truthy(ThinP) of
                            true -> al_wrap((al_nth(7, Ctx) + 1));
                            false -> al_nth(7, Ctx)
                        end,
                        al_nth(8, Ctx)
                    ],
                    xa_air_m4b_inline_block(
                        Ins,
                        al_wrap((I + 1)),
                        N,
                        al_car(Post),
                        PostParams,
                        nil,
                        Term,
                        Caller,
                        Candidates,
                        nil,
                        Next
                    )
            end
    end.

%% Append cloned CFG blocks in RPO to the reversed output; rebuild assigns the final block IDs.
xa_air_m4b_inline_clones(Blks, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> xa_air_m4b_inline_clones(Blks, al_wrap((I + 1)), N, al_cons(maps:get(I, Blks, nil), Acc))
    end.

%% Bind the original call result names, including all MV slots, on the continuation block.
xa_air_m4b_inline_post_params(Dsts, Facts, Acc) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Dsts),
            xa_air_m4b_inline_post_params(
                al_cdr(Dsts),
                Facts,
                al_cons([xa_air_v_dst_name(D), xa_air_v_dst_type(D), Facts], Acc)
            )
    end.

%% Walk only original blocks and preserve the original function when no call was changed.
xa_air_m4b_inline_blocks(Blocks, I, N, Caller, Candidates, Ctx) ->
    case (I >= N) of
        true ->
            case ((al_nth(5, Ctx) =:= 0) andalso (al_nth(7, Ctx) =:= 0)) of
                true -> Caller;
                false -> xa_air_opt_rebuild_fn(Caller, xa_air_list_to_vec(lists:reverse(al_nth(4, Ctx))))
            end;
        false ->
            Blk = al_at(Blocks, I),
            Ins = xa_air_blk_insts(Blk),
            R = xa_air_m4b_inline_block(
                Ins,
                0,
                al_len(Ins),
                xa_air_blk_name(Blk),
                xa_air_blk_params(Blk),
                xa_air_blk_attrs(Blk),
                xa_air_blk_term(Blk),
                Caller,
                Candidates,
                nil,
                Ctx
            ),
            xa_air_m4b_inline_blocks(
                Blocks,
                al_wrap((I + 1)),
                N,
                Caller,
                Candidates,
                [
                    al_nth(1, R),
                    al_nth(2, R),
                    al_nth(3, R),
                    al_nth(4, R),
                    al_nth(0, R),
                    al_nth(5, R),
                    al_nth(6, Ctx),
                    al_nth(6, R),
                    case (al_wrap((I + 1)) < N) of
                        true ->
                            xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, al_wrap((I + 1)))), "cold");
                        false -> nil
                    end
                ]
            )
    end.

%% Rewrite one caller with a small per-function expansion budget (`thin` names thin callees) and jump merging,
%% skipping callers with zero matching `call` sites before allocating block-name maps.
xa_air_m4b_inline_air_one(Fn, Candidates, Thin) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    case ((Nb =< 0) orelse
        (not al_truthy(xa_air_opt_h_inline_has_site_p(Blocks, 0, Nb, Candidates, xa_air_fn_name(Fn))))) of
        true -> Fn;
        false ->
            Nf = xa_air_m4b_inline_blocks(
                Blocks,
                0,
                Nb,
                Fn,
                Candidates,
                [
                    xa_air_fn_valtbl(Fn),
                    0,
                    xa_air_opt_h_inline_seed_bnames(Blocks, 0, Nb, #{}),
                    0,
                    nil,
                    0,
                    Thin,
                    0,
                    xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, 0)), "cold")
                ]
            ),
            case (Nf =:= Fn) of
                true -> Fn;
                false -> xa_air_m4b_merge_jumps(Nf)
            end
    end.

%% Rewrite callers with a small per-function expansion budget (`thin` names the thin callees), retaining original
%% exported definitions.
xa_air_m4b_inline_air_fns(Fns, Candidates, Thin, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_m4b_inline_air_fns(
                al_cdr(Fns),
                Candidates,
                Thin,
                al_cons(xa_air_m4b_inline_air_one(al_car(Fns), Candidates, Thin), Acc)
            )
    end.

%% Count each terminator edge into a block (`blk-ref`, also inside `sw-arm`) in `cnt`.
% local
xa_air_m4b_mj_count(Ops, Cnt) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Cnt;
        false -> case (al_pairp(al_car(Ops)) andalso (al_car(al_car(Ops)) =:= 'blk-ref')) of
            true -> O = maps:get(al_nth(1, al_car(Ops)), Cnt, nil),
            xa_air_m4b_mj_count(
                al_cdr(Ops),
                al_put(Cnt, al_nth(1, al_car(Ops)), case (O =:= nil orelse O =:= []) of
                    true -> 1;
                    false -> al_wrap((O + 1))
                end)
            );
            false -> case (al_pairp(al_car(Ops)) andalso (al_car(al_car(Ops)) =:= 'sw-arm')) of
                true -> xa_air_m4b_mj_count(al_cons(al_nth(2, al_car(Ops)), al_cdr(Ops)), Cnt);
                false -> xa_air_m4b_mj_count(al_cdr(Ops), Cnt)
            end
        end
    end.

%% True when an instruction of `insts` from `i` on opens or closes a catch or arena region or names a block (`h.case`).
% local
xa_air_m4b_mj_region_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            Op = al_str(xa_air_inst_op(al_at(Insts, I))),
            ((Op =:= "h.catch.enter") orelse
                (Op =:= "h.catch.exit") orelse
                (Op =:= "h.arena.enter") orelse
                (Op =:= "h.arena.exit") orelse
                (Op =:= "h.case"))
        end) of
            true -> true;
            false -> xa_air_m4b_mj_region_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% True when no instruction of `insts` from `i` on is pinned (`h.refine` or a flag-4 op): the AIR verifier keeps those
%% in the leading prefix of their own block, justified by its entry edge.
% local
xa_air_m4b_mj_unpinned_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(begin
            Op = xa_air_inst_op(al_at(Insts, I)),
            Info = xa_air_op_info(Op),
            ((Info =:= nil orelse Info =:= []) orelse
                (al_str(Op) =:= "h.refine") orelse
                (not ((xa_air_v_op_flags(Info) band 4) =:= 0)))
        end) of
            true -> nil;
            false -> xa_air_m4b_mj_unpinned_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% Predecessor-edge count of every block name, and whether some instruction opens a region or names a block (such a
%% function is left alone). Returns `(cnt . region)`.
% local
xa_air_m4b_mj_scan(Blocks, B, Nb, Cnt, Region) ->
    case (B >= Nb) of
        true -> al_cons(Cnt, Region);
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            Insts = xa_air_blk_insts(Blk),
            xa_air_m4b_mj_scan(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                case (Term =:= nil orelse Term =:= []) of
                    true -> Cnt;
                    false -> xa_air_m4b_mj_count(xa_air_term_args(Term), Cnt)
                end,
                case Region of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xa_air_m4b_mj_region_p(Insts, 0, al_len(Insts))
                end
            )
    end.

%% True when every fact of `pfs` (a block parameter's facts) is `equal` to one of `afs` (its argument's facts).
% local
xa_air_m4b_mj_facts_in_p(Pfs, Afs) ->
    case (Pfs =:= nil orelse Pfs =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_m4b_mj_mem_p(al_car(Pfs), Afs)) of
            true -> xa_air_m4b_mj_facts_in_p(al_cdr(Pfs), Afs);
            false -> nil
        end
    end.

%% True when `x` is `equal` to an element of `xs`.
% local
xa_air_m4b_mj_mem_p(X, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (X =:= al_car(Xs)) of
            true -> true;
            false -> xa_air_m4b_mj_mem_p(X, al_cdr(Xs))
        end
    end.

%% Facts value `nm` is known to carry: its value-table facts, plus the kind an `h.check` defining it proves (the check
%% traps otherwise), which AIR-H facts only record later.
% local
xa_air_m4b_mj_arg_facts(Nm, Vt, Blocks) ->
    Ve = xa_air_v_val_entry(Nm, Vt),
    Fs = al_nth(2, Ve),
    Ins = case ((is_list(Ve) andalso Ve =/= []) andalso
        (al_nth(5, Ve) =:= "h.check") andalso
        is_number(al_nth(3, Ve)) andalso
        is_number(al_nth(4, Ve))) of
        true -> al_at(xa_air_blk_insts(al_at(Blocks, al_nth(3, Ve))), al_nth(4, Ve));
        false -> nil
    end,
    A0 = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> al_car(xa_air_inst_args(Ins))
    end,
    K = case ((is_list(A0) andalso A0 =/= []) andalso (xa_air_v_op_tag(A0) =:= 'imm-kind')) of
        true -> al_str(xa_air_v_op_arg1(A0));
        false -> nil
    end,
    case (K =:= nil orelse K =:= []) of
        true -> Fs;
        false -> case (K =:= "fix") of
            true -> al_cons("fix", Fs);
            false -> al_cons(["kind", K], Fs)
        end
    end.

%% Bind the parameters `ps` of a block being absorbed to its edge arguments `args` (resolved through the substitution
%% built so far) in `subst`; nil when an argument is not a variable or is not known (`xa-air-m4b-mj-arg-facts`) to carry
%% a fact its parameter carries, so no fact is ever lost.
% local
xa_air_m4b_mj_bind(Ps, Args, Vt, Blocks, Subst) ->
    A = case (is_list(Args) andalso Args =/= []) of
        true -> xa_air_opt_subst_resolve(al_car(Args), Subst, 0);
        false -> nil
    end,
    case ((Ps =:= nil orelse Ps =:= []) andalso (Args =:= nil orelse Args =:= [])) of
        true -> Subst;
        false -> case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
            true -> nil;
            false -> case (not (xa_air_v_op_tag(A) =:= var)) of
                true -> nil;
                false -> case (not al_truthy(xa_air_m4b_mj_facts_in_p(
                    al_nth(2, al_car(Ps)),
                    xa_air_m4b_mj_arg_facts(xa_air_v_op_arg1(A), Vt, Blocks)
                ))) of
                    true -> nil;
                    false -> xa_air_m4b_mj_bind(al_cdr(Ps), al_cdr(Args), Vt, Blocks, al_put(Subst, al_nth(0, al_car(Ps)), A))
                end
            end
        end
    end.

%% Index of the block that terminator `term` of block `self` may absorb: the target of an unconditional `jump` that no
%% other edge enters, holding no pinned instruction, and neither the entry, a handler nor a loop header; else nil.
% local
xa_air_m4b_mj_target(Term, Self, Entry, Blocks, Blkidx, Cnt, Absorbed) ->
    Targs = case ((not (Term =:= nil orelse Term =:= [])) andalso (al_str(xa_air_term_op(Term)) =:= "jump")) of
        true -> xa_air_term_args(Term);
        false -> nil
    end,
    R = case ((is_list(Targs) andalso Targs =/= []) andalso
        al_null(al_cdr(Targs)) andalso
        al_pairp(al_car(Targs)) andalso
        (al_car(al_car(Targs)) =:= 'blk-ref')) of
        true -> al_car(Targs);
        false -> nil
    end,
    Nm = case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> al_nth(1, R)
    end,
    Ci = case (Nm =:= nil orelse Nm =:= []) of
        true -> nil;
        false -> maps:get(Nm, Blkidx, nil)
    end,
    C = case (Ci =:= nil orelse Ci =:= []) of
        true -> nil;
        false -> al_at(Blocks, Ci)
    end,
    case ((not (C =:= nil orelse C =:= [])) andalso
        (not (Nm =:= Self)) andalso
        (not (Nm =:= Entry)) andalso
        (maps:get(Nm, Cnt, nil) =:= 1) andalso
        (not maps:is_key(Ci, Absorbed)) andalso
        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(C), "handler"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(C), "loop-header"))) andalso
        al_truthy(xa_air_m4b_mj_unpinned_p(xa_air_blk_insts(C), 0, al_len(xa_air_blk_insts(C))))) of
        true -> Ci;
        false -> nil
    end.

%% Absorb the chain of single-entry jump targets that follows block `self` (reversed instructions `insts-rev`, current
%% terminator `term`), at most `fuel` blocks. Returns `(insts-rev term absorbed subst)`.
% local
xa_air_m4b_mj_chain(Self, InstsRev, Term, Blocks, Blkidx, Entry, Cnt, Vt, Absorbed, Subst, Fuel) ->
    Ci = case (Fuel =< 0) of
        true -> nil;
        false -> xa_air_m4b_mj_target(Term, Self, Entry, Blocks, Blkidx, Cnt, Absorbed)
    end,
    C = case (Ci =:= nil orelse Ci =:= []) of
        true -> nil;
        false -> al_at(Blocks, Ci)
    end,
    S2 = case (C =:= nil orelse C =:= []) of
        true -> nil;
        false ->
            xa_air_m4b_mj_bind(
                xa_air_blk_params(C),
                al_nth(2, al_car(xa_air_term_args(Term))),
                Vt,
                Blocks,
                Subst
            )
    end,
    case (S2 =:= nil orelse S2 =:= []) of
        true -> [InstsRev, Term, Absorbed, Subst];
        false ->
            xa_air_m4b_mj_chain(
                Self,
                xa_air_opt_vec_to_rev_list(xa_air_blk_insts(C), 0, al_len(xa_air_blk_insts(C)), InstsRev),
                xa_air_blk_term(C),
                Blocks,
                Blkidx,
                Entry,
                Cnt,
                Vt,
                al_put(Absorbed, Ci, true),
                S2,
                al_wrap((Fuel - 1))
            )
    end.

%% Visit the blocks of `rpo` in order, each absorbing its chain (absorbed blocks are skipped; a block's only
%% predecessor precedes it in RPO). Returns `(rewritten-map absorbed subst)`.
% local
xa_air_m4b_mj_loop(Rpo, Blocks, Blkidx, Entry, Cnt, Vt, Out, Absorbed, Subst) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [Out, Absorbed, Subst];
        false -> case maps:is_key(al_car(Rpo), Absorbed) of
            true -> xa_air_m4b_mj_loop(al_cdr(Rpo), Blocks, Blkidx, Entry, Cnt, Vt, Out, Absorbed, Subst);
            false -> B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            R = xa_air_m4b_mj_chain(
                xa_air_blk_name(Blk),
                xa_air_opt_vec_to_rev_list(Insts, 0, al_len(Insts), nil),
                xa_air_blk_term(Blk),
                Blocks,
                Blkidx,
                Entry,
                Cnt,
                Vt,
                Absorbed,
                Subst,
                64
            ),
            xa_air_m4b_mj_loop(
                al_cdr(Rpo),
                Blocks,
                Blkidx,
                Entry,
                Cnt,
                Vt,
                case (al_nth(1, R) =:= xa_air_blk_term(Blk)) of
                    true -> Out;
                    false ->
                        al_put(Out, B, xa_air_mk_blk(
                    B,
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    xa_air_list_to_vec(lists:reverse(al_nth(0, R))),
                    al_nth(1, R),
                    xa_air_blk_attrs(Blk)
                ))
                end,
                al_nth(2, R),
                al_nth(3, R)
            )
        end
    end.

%% Blocks `b`..`nb`-1 with the rewritten ones of `out`, dropping the absorbed ones.
% local
xa_air_m4b_mj_keep(Blocks, B, Nb, Out, Absorbed, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> case maps:is_key(B, Absorbed) of
            true -> xa_air_m4b_mj_keep(Blocks, al_wrap((B + 1)), Nb, Out, Absorbed, Acc);
            false -> xa_air_m4b_mj_keep(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Out,
                Absorbed,
                al_cons(begin
                    O = maps:get(B, Out, nil),
                    case (O =:= nil orelse O =:= []) of
                        true -> al_at(Blocks, B);
                        false -> O
                    end
                end, Acc)
            )
        end
    end.

%% In a function the M4b inliner rewrote, merge every block that a single unconditional `jump` enters into the block
%% ending in that jump, binding its parameters to the edge arguments. Inlining splits the caller around each clone; this
%% removes the split, the clone's entry-to-body hand-off and a single-return continuation, so the f64 join analysis
%% (`xa-air-h2l-fp-select`) sees no single-entry parameter that would keep an inlined helper's float boxed. A function
%% with a catch, arena or `h.case` region is left unchanged.
% local
xa_air_m4b_merge_jumps(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Blkidx = xa_air_fn_blkidx(Fn),
    Sc = xa_air_m4b_mj_scan(Blocks, 0, Nb, #{}, nil),
    R = case al_truthy(al_cdr(Sc)) of
        true -> [nil, #{}, nil];
        false ->
            xa_air_m4b_mj_loop(
                al_car(xa_air_opt_blks_rpo(Blocks, Blkidx)),
                Blocks,
                Blkidx,
                xa_air_blk_name(al_at(Blocks, 0)),
                al_car(Sc),
                xa_air_fn_valtbl(Fn),
                #{},
                #{},
                #{}
            )
    end,
    case (al_len(al_nth(1, R)) =:= 0) of
        true -> Fn;
        false ->
            Kept = xa_air_m4b_mj_keep(Blocks, 0, Nb, al_nth(0, R), al_nth(1, R), nil),
            xa_air_m4b_f64_clean(
                xa_air_opt_rebuild_fn(Fn, xa_air_opt_apply_subst_blks(Kept, 0, al_len(Kept), al_nth(2, R), nil)),
                nil
            )
    end.

%% Direct-spine AST node weight walker skipping atoms and single-tail pushes, capping at `lim`.
% local
% -spec xa_air_expr_weight_walk(any(), any(), integer(), integer()) -> integer().
xa_air_expr_weight_walk(X, Stk, W, Lim) ->
    case (W >= Lim) of
        true -> W;
        false -> case (is_list(X) andalso X =/= []) of
            true -> Hd = al_car(X),
            Tl = al_cdr(X),
            case (Hd =:= quote) of
                true -> W2 = al_wrap((W + 2)),
                case ((W2 >= Lim) orelse (Stk =:= nil orelse Stk =:= [])) of
                    true -> W2;
                    false -> xa_air_expr_weight_walk(al_car(Stk), al_cdr(Stk), W2, Lim)
                end;
                false -> case (is_list(Hd) andalso Hd =/= []) of
                    true -> xa_air_expr_weight_walk(
                        Hd,
                        case (is_list(Tl) andalso Tl =/= []) of
                            true -> al_cons(Tl, Stk);
                            false -> Stk
                        end,
                        al_wrap((W + 1)),
                        Lim
                    );
                    false -> case (is_list(Tl) andalso Tl =/= []) of
                        true -> xa_air_expr_weight_walk(Tl, Stk, al_wrap((W + 1)), Lim);
                        false -> case (Stk =:= nil orelse Stk =:= []) of
                            true -> al_wrap((W + 1));
                            false -> xa_air_expr_weight_walk(al_car(Stk), al_cdr(Stk), al_wrap((W + 1)), Lim)
                        end
                    end
                end
            end;
            false -> case (Stk =:= nil orelse Stk =:= []) of
                true -> W;
                false -> xa_air_expr_weight_walk(al_car(Stk), al_cdr(Stk), W, Lim)
            end
        end
    end.

%% Estimate unquoted AST node weight of an expression, skipping inside `(quote ...)` and capping at `lim`.
xa_air_expr_weight_loop(Stk, W, Lim) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (W >= Lim)) of
        true -> W;
        false -> xa_air_expr_weight_walk(al_car(Stk), al_cdr(Stk), W, Lim)
    end.

%% Compute unquoted AST compilation weight for a scanned definition record `(fname params retcnt caps body ...)`.
xa_air_def_weight(D) ->
    xa_air_expr_weight_loop([al_nth(4, D)], 1, 2500).

%% Sum AIR block instruction counts across a function's block vector to weight parallel compilation chunks.
xa_air_hfn_blks_weight(Blks, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_hfn_blks_weight(
                Blks,
                al_wrap((I + 1)),
                N,
                al_wrap((Acc + al_wrap((2 + al_len(xa_air_blk_insts(al_at(Blks, I)))))))
            )
    end.

%% Compute total AIR instruction weight for an already-lowered AIR-H function (or `'ptw-l` pre-lowered entry).
xa_air_hfn_weight(Afn) ->
    Blks = xa_air_fn_blocks(
        case (al_car(Afn) =:= 'ptw-l') of
            true -> al_cdr(Afn);
            false -> Afn
        end
    ),
    xa_air_hfn_blks_weight(Blks, 0, al_len(Blks), 1).

%% Sum total AIR-H instruction counts across a list of lowered functions for O(n) inline size guarding.
xa_air_m4b_count_fns_insts(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false -> xa_air_m4b_count_fns_insts(al_cdr(Fns), al_wrap((Acc + xa_air_hfn_weight(al_car(Fns)))))
    end.

%% Stable descending merge of two `(weight . item)` lists sorted by non-increasing fixnum weight.
xa_air_wmerge_desc(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_rev_prepend(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_rev_prepend(Acc, A);
            false -> case (al_car(al_car(A)) >= al_car(al_car(B))) of
                true -> xa_air_wmerge_desc(al_cdr(A), B, al_cons(al_car(A), Acc));
                false -> xa_air_wmerge_desc(A, al_cdr(B), al_cons(al_car(B), Acc))
            end
        end
    end.

%% Merge adjacent pairs of descending sorted runs into a single pass of bottom-up merge sort.
xa_air_wmerge_pass_desc(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Runs)) of
            true -> lists:reverse(al_cons(al_car(Runs), Acc));
            false -> xa_air_wmerge_pass_desc(
                al_cdr(al_cdr(Runs)),
                al_cons(xa_air_wmerge_desc(al_car(Runs), al_nth(1, Runs), nil), Acc)
            )
        end
    end.

%% Split `(weight . item)` pairs into maximal non-increasing runs for bottom-up natural merge sort.
xa_air_wruns_desc(Xs, CurRev, Runs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(case (CurRev =:= nil orelse CurRev =:= []) of
    true -> Runs;
    false -> al_cons(lists:reverse(CurRev), Runs)
end);
        false -> case ((CurRev =:= nil orelse CurRev =:= []) orelse (al_car(al_car(CurRev)) >= al_car(al_car(Xs)))) of
            true -> xa_air_wruns_desc(al_cdr(Xs), al_cons(al_car(Xs), CurRev), Runs);
            false -> xa_air_wruns_desc(al_cdr(Xs), [al_car(Xs)], al_cons(lists:reverse(CurRev), Runs))
        end
    end.

%% Repeatedly merge descending run lists until a single globally sorted list remains.
xa_air_wmsort_runs_desc(Runs) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_car(Runs);
            false -> xa_air_wmsort_runs_desc(xa_air_wmerge_pass_desc(Runs, nil))
        end
    end.

%% Deterministically sort `(weight . item)` pairs by non-increasing fixnum weight (preserving input order on ties).
xa_air_wsort_desc(Xs) ->
    xa_air_wmsort_runs_desc(xa_air_wruns_desc(Xs, nil, nil)).

%% Attach unquoted AST weights to scanned defs in module order.
xa_air_weight_defs_loop(Defs, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Defs),
            xa_air_weight_defs_loop(al_cdr(Defs), al_cons(al_cons(xa_air_def_weight(D), D), Acc))
    end.

%% Attach AIR instruction weights to lowered AIR-H functions in module order.
xa_air_weight_hfns_loop(Hfns, Acc) ->
    case (Hfns =:= nil orelse Hfns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Hfns),
            xa_air_weight_hfns_loop(al_cdr(Hfns), al_cons(al_cons(xa_air_hfn_weight(F), F), Acc))
    end.

%% Maps each pre-certification function name to its original weight so LPT chunking preserves exact baseline layout.
% local
% !unique: Acc: !map, -> !map
% -spec xa_air_hfn_weight_map(any(), map()) -> map().
xa_air_hfn_weight_map(Hfns, Acc) ->
    case (Hfns =:= nil orelse Hfns =:= []) of
        true -> Acc;
        false ->
            F = al_car(Hfns),
            xa_air_hfn_weight_map(al_cdr(Hfns), al_put(Acc, xa_air_fn_name(F), xa_air_hfn_weight(F)))
    end.

%% Pairs each function in `hfns` with its pre-certification weight from `wmap` (falling back to current weight).
% local
xa_air_weight_hfns_orig_loop(Hfns, Wmap, Acc) ->
    case (Hfns =:= nil orelse Hfns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Hfns),
            Af = case (al_car(F) =:= 'ptw-l') of
                true -> al_cdr(F);
                false -> F
            end,
            W0 = maps:get(xa_air_fn_name(Af), Wmap, nil),
            xa_air_weight_hfns_orig_loop(
                al_cdr(Hfns),
                Wmap,
                al_cons(al_cons(case (W0 =:= nil orelse W0 =:= []) of
                    true -> xa_air_hfn_weight(Af);
                    false -> W0
                end, F), Acc)
            )
    end.

%% Find the bucket index in `[0, k)` with minimum current load (breaking ties by smallest index).
xa_air_lpt_min_idx(Loads, I, K, BestI, BestV) ->
    case (I >= K) of
        true -> BestI;
        false ->
            V = al_at(Loads, I),
            case (V < BestV) of
                true -> xa_air_lpt_min_idx(Loads, al_wrap((I + 1)), K, I, V);
                false -> xa_air_lpt_min_idx(Loads, al_wrap((I + 1)), K, BestI, BestV)
            end
    end.

%% Greedily assign descending weighted items to the lightest of `k` buckets (deterministic LPT scheduling).
xa_air_lpt_assign(Witems, Loads, Bmap, K) ->
    case (Witems =:= nil orelse Witems =:= []) of
        true -> al_cons(Loads, Bmap);
        false ->
            Wi = al_car(Witems),
            W = al_car(Wi),
            It = al_cdr(Wi),
            Bi = xa_air_lpt_min_idx(Loads, 1, K, 0, al_at(Loads, 0)),
            Nloads = i64_vec_set(Loads, Bi, al_wrap((al_at(Loads, Bi) + W))),
            Cur = xa_sb_get_val(Bi, Bmap),
            Nbmap = xa_sb_put(Bi, al_cons(It, Cur), Bmap),
            xa_air_lpt_assign(al_cdr(Witems), Nloads, Nbmap, K)
    end.

%% Collect non-empty LPT buckets as `(load . forward-items)` pairs for heaviest-first work-stealing ordering.
xa_air_lpt_collect(Loads, Bmap, I, K, Acc) ->
    case (I >= K) of
        true -> lists:reverse(Acc);
        false ->
            Rev = xa_sb_get_val(I, Bmap),
            case (Rev =:= nil orelse Rev =:= []) of
                true -> xa_air_lpt_collect(Loads, Bmap, al_wrap((I + 1)), K, Acc);
                false ->
                    xa_air_lpt_collect(
                        Loads,
                        Bmap,
                        al_wrap((I + 1)),
                        K,
                        al_cons(al_cons(al_at(Loads, I), lists:reverse(Rev)), Acc)
                    )
            end
    end.

%% Strip total-load keys from sorted LPT buckets to produce the final chunk list (heaviest chunk first).
xa_air_lpt_strip_loads(Wbuckets, Acc) ->
    case (Wbuckets =:= nil orelse Wbuckets =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_lpt_strip_loads(al_cdr(Wbuckets), al_cons(al_cdr(al_car(Wbuckets)), Acc))
    end.

%% Scan `!i64-vec` `loads[i..k)` for the lightest bucket, update `loads` and `!map` `bmap` in place, and continue `xa-air-lpt-assign-u`.
% local
% !unique: Loads: !i64-vec, Bmap: !map
% -spec xa_air_lpt_scan_u(any(), list(integer()), map(), integer(), integer(), integer(), integer()) -> any().
xa_air_lpt_scan_u(Witems, Loads, Bmap, I, K, Bi, Bv) ->
    case (I >= K) of
        true ->
            Wi = al_car(Witems),
            Nw = al_wrap((Bv + al_car(Wi))),
            Cur = maps:get(Bi, Bmap, nil),
            xa_air_lpt_assign_u(
                al_cdr(Witems),
                i64_vec_set(Loads, Bi, Nw),
                al_put(Bmap, Bi, al_cons(al_cdr(Wi), Cur)),
                K
            );
        false ->
            V = al_at(Loads, I),
            case (V < Bv) of
                true -> xa_air_lpt_scan_u(Witems, Loads, Bmap, al_wrap((I + 1)), K, I, V);
                false -> xa_air_lpt_scan_u(Witems, Loads, Bmap, al_wrap((I + 1)), K, Bi, Bv)
            end
    end.

%% Greedily assign descending weighted items to the lightest of `k` buckets using in-place `!i64-vec` and `!map` updates.
% local
% !unique: Loads: !i64-vec, Bmap: !map
% -spec xa_air_lpt_assign_u(any(), list(integer()), map(), integer()) -> any().
xa_air_lpt_assign_u(Witems, Loads, Bmap, K) ->
    case (Witems =:= nil orelse Witems =:= []) of
        true -> al_cons(Loads, Bmap);
        false ->
            V0 = al_at(Loads, 0),
            xa_air_lpt_scan_u(Witems, Loads, Bmap, 1, K, 0, V0)
    end.

%% Partition weighted items into up to `nchunks` (clamped >= 1) deterministic LPT buckets ordered heaviest-first for `pmap-vec`.
xa_air_lpt_partition(Witems, Nchunks) ->
    case (Witems =:= nil orelse Witems =:= []) of
        true -> nil;
        false ->
            N = xa_list_len(Witems),
            Nc = case (Nchunks < 1) of
                true -> 1;
                false -> Nchunks
            end,
            K = case (N < Nc) of
                true -> N;
                false -> Nc
            end,
            Sorted = xa_air_wsort_desc(Witems),
            Loads = al_vec(lists:duplicate(K, 0)),
            Bmap = #{},
            Res = xa_air_lpt_assign_u(Sorted, Loads, Bmap, K),
            RawB = xa_air_lpt_collect(al_car(Res), al_cdr(Res), 0, K, nil),
            xa_air_lpt_strip_loads(xa_air_wsort_desc(RawB), nil)
    end.

%% Choose deterministic user chunk count: compiler-scale unified-JIT builds use 64 chunks so each chunk stays
%% L3-resident inside the 16 MiB worker nursery and avoids wave-tail stragglers; all non-JIT builds keep exact layout.
xa_air_choose_nchunks(N, UnifiedJitP) ->
    case (al_truthy(UnifiedJitP) andalso (N >= 4096)) of
        true -> 64;
        false -> case (N >= 256) of
            true -> 16;
            false -> case (N >= 48) of
                true -> case al_truthy(UnifiedJitP) of
                    true -> 11;
                    false -> 12
                end;
                false -> case al_truthy(UnifiedJitP) of
                    true -> 7;
                    false -> 8
                end
            end
        end
    end.

%% Lower a list of scanned definitions to AIR-H, using LPT-balanced parallel chunks from 64 defs on.
xa_air_m4b_lower_defs_par(Defs, Sigs, TopFn, PureClo) ->
    N = xa_list_len(Defs),
    case (N >= 64) of
        true ->
            K = case (N >= 160) of
                true -> 16;
                false -> 8
            end,
            Chunks = xa_air_lpt_partition(xa_air_weight_defs_loop(Defs, nil), K),
            Tasks = xa_air_mk_lower_tasks(Chunks, 0, Sigs, TopFn, PureClo, nil),
            xa_air_merge_lower_chunks(pmap_vec('xa-air-par-lower-chunk', Tasks), 0, nil, nil);
        false ->
            R = xa_air_par_lower_chunk([0, Defs, Sigs, TopFn, PureClo]),
            case al_truthy(xa_air_err_p(R)) of
                true -> error(al_cdr(R));
                false -> al_cdr(R)
            end
    end.

%% Pack LPT def chunks into a vector of `xa-air-par-lower-chunk` tasks with disjoint data-label base IDs.
xa_air_mk_lower_tasks(Chunks, Idx, Sigs, TopFn, PureClo, Acc) ->
    case (Chunks =:= nil orelse Chunks =:= []) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_air_mk_lower_tasks(
                al_cdr(Chunks),
                al_wrap((Idx + 1)),
                Sigs,
                TopFn,
                PureClo,
                al_cons([(al_wrap((Idx + 1)) * 1000000), al_car(Chunks), Sigs, TopFn, PureClo], Acc)
            )
    end.

%% Prove a private definition has no remaining direct call, tail call, or closure reference.
xa_air_m4b_inline_live_name(Op, Args, Candidates, Live) ->
    case (al_truthy(xa_air_v_call_op_p(Op)) orelse (Op =:= "h.clo.new")) of
        true ->
            Name = xa_air_v_callee_name(Args),
            case maps:is_key(Name, Candidates) of
                true -> al_put(Live, Name, true);
                false -> Live
            end;
        false -> Live
    end.

%% Accumulate candidate references in one lowered instruction vector.
xa_air_m4b_inline_live_insts(Ins, I, N, Candidates, Live) ->
    case (I >= N) of
        true -> Live;
        false ->
            In = al_at(Ins, I),
            xa_air_m4b_inline_live_insts(
                Ins,
                al_wrap((I + 1)),
                N,
                Candidates,
                xa_air_m4b_inline_live_name(xa_air_inst_op(In), xa_air_inst_args(In), Candidates, Live)
            )
    end.

%% Include terminators so a surviving tail call keeps its target and closure metadata.
xa_air_m4b_inline_live_blocks(Blocks, I, N, Candidates, Live) ->
    case (I >= N) of
        true -> Live;
        false ->
            B = al_at(Blocks, I),
            Ins = xa_air_blk_insts(B),
            Term = xa_air_blk_term(B),
            Next = xa_air_m4b_inline_live_name(xa_air_term_op(Term), xa_air_term_args(Term), Candidates, Live),
            xa_air_m4b_inline_live_blocks(
                Blocks,
                al_wrap((I + 1)),
                N,
                Candidates,
                xa_air_m4b_inline_live_insts(Ins, 0, al_len(Ins), Candidates, Next)
            )
    end.

%% Scan all rewritten functions, including top-level and lifted closures, before filtering any definitions.
xa_air_m4b_inline_live_fns(Fns, Candidates, Live) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Live;
        false ->
            Blocks = xa_air_fn_blocks(al_car(Fns)),
            xa_air_m4b_inline_live_fns(
                al_cdr(Fns),
                Candidates,
                xa_air_m4b_inline_live_blocks(Blocks, 0, al_len(Blocks), Candidates, Live)
            )
    end.

%% Keep emitted code in order; retain runtime hooks even when they have no source-level callers.
xa_air_m4b_inline_shake_fns(Fns, Candidates, Live, Dead, Kept) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(lists:reverse(Kept), Dead);
        false ->
            Fn = al_car(Fns),
            Name = xa_air_fn_name(Fn),
            case (maps:is_key(Name, Candidates) andalso
                (not maps:is_key(Name, Live)) andalso
                (not al_truthy(xa_fp_std_hook_p(Name))) andalso
                (not al_truthy(xa_air_rt_jit_fn_name_p(Name)))) of
                true -> xa_air_m4b_inline_shake_fns(al_cdr(Fns), Candidates, Live, al_put(Dead, Name, true), Kept);
                false -> xa_air_m4b_inline_shake_fns(al_cdr(Fns), Candidates, Live, Dead, al_cons(Fn, Kept))
            end
    end.

%% Drop closure and backtrace data for the private definitions removed from codegen.
xa_air_m4b_inline_keep_ord(Names, Dead, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_m4b_inline_keep_ord(
                al_cdr(Names),
                Dead,
                case maps:is_key(al_car(Names), Dead) of
                    true -> Acc;
                    false -> al_cons(al_car(Names), Acc)
                end
            )
    end.

%% Keep just the codegen flags and literal IDs that M4b fused workers consume; the parent retains analysis state.
xa_air_m4b_worker_cmod(Mod, Prof) ->
    make_xa_cmod(
        nil,
        nil,
        xa_cmod_xcmid(Mod),
        case al_truthy(Prof) of
            true -> xa_cmod_xcmfuns(Mod);
            false -> nil
        end,
        nil,
        nil,
        nil,
        nil,
        nil,
        xa_cmod_xcmsyms(Mod),
        nil,
        xa_cmod_xcmstrs(Mod),
        nil,
        xa_cmod_xcmbigs(Mod),
        nil,
        nil,
        nil,
        nil,
        nil,
        nil,
        nil,
        xa_cmod_xcmprof(Mod),
        xa_cmod_xcmobjpfx(Mod),
        xa_cmod_xcmpure(Mod),
        xa_cmod_o2_p(Mod),
        xa_cmod_xcmqlbls(Mod),
        xa_cmod_xcmdbg(Mod)
    ).

%% Fused M4b parallel worker: lowers a slice of defs to AIR, specializes known local closures when inline-p is set,
%% registers lifted lambdas, and compiles each function into a packed x86-64 chunk.
xa_air_m4b_par_fused_chunk(Task) ->
    K = al_nth(0, Task),
    BaseId = al_nth(1, Task),
    BaseDid = al_nth(2, Task),
    ChunkDefs = al_nth(3, Task),
    Cmodp = al_nth(4, Task),
    FnSigs = al_nth(5, Task),
    FlmIn = al_nth(6, Task),
    FnLblMap0 = case ((not (FlmIn =:= nil orelse FlmIn =:= [])) andalso maps:is_key('xa-fpx-preconditions', FlmIn)) of
        true -> FlmIn;
        false -> xa_be_x64_fpx_label_map(FlmIn)
    end,
    TopFn = al_nth(7, Task),
    Wopts = al_nth(8, Task),
    InitJitP = al_nth(0, Wopts),
    Prof = al_nth(1, Wopts),
    InlineP = al_nth(2, Wopts),
    PureClo = al_nth(3, Wopts),
    Wt4 = al_cdr(al_cdr(al_cdr(al_cdr(Wopts)))),
    HoistBclo = case (is_list(Wt4) andalso Wt4 =/= []) of
        true -> al_car(Wt4);
        false -> nil
    end,
    HoistTgt = case ((is_list(Wt4) andalso Wt4 =/= []) andalso al_pairp(al_cdr(Wt4))) of
        true -> al_car(al_cdr(Wt4));
        false -> nil
    end,
    O1Ctx = case ((is_list(Wt4) andalso Wt4 =/= []) andalso
        al_pairp(al_cdr(Wt4)) andalso
        al_pairp(al_cdr(al_cdr(Wt4)))) of
        true -> al_car(al_cdr(al_cdr(Wt4)));
        false -> nil
    end,
    St0 = xa_air_l_mk_st(FnSigs, #{}, nil, BaseDid),
    St0a = xa_air_l_st_set_opts(St0, PureClo, nil, nil, TopFn),
    Lr = xa_air_l_lower_defs_loop(ChunkDefs, St0a, nil),
    case al_truthy(xa_air_err_p(Lr)) of
        true -> error(al_cdr(Lr));
        false ->
            Hfuncs0 = al_car(al_cdr(Lr)),
            ChunkData = al_cdr(al_cdr(Lr)),
            LeafData = case (O1Ctx =:= nil orelse O1Ctx =:= []) of
                true -> nil;
                false -> al_nth(2, O1Ctx)
            end,
            Dm0 = xa_air_build_data_map_loop(ChunkData, #{}),
            DataMap = case (LeafData =:= nil orelse LeafData =:= []) of
                true -> Dm0;
                false -> xa_air_build_data_map_loop(LeafData, Dm0)
            end,
            Dk0 = xa_air_h2l_build_data_kinds(ChunkData, #{}),
            DataKinds = case (LeafData =:= nil orelse LeafData =:= []) of
                true -> Dk0;
                false -> xa_air_h2l_build_data_kinds(LeafData, Dk0)
            end,
            Hfuncs1 = case al_truthy(InlineP) of
                true -> xa_air_opt_h_known_clo_local(Hfuncs0);
                false -> case (not (O1Ctx =:= nil orelse O1Ctx =:= [])) of
                    true -> xa_air_m4b_o1_chunk_opt(Hfuncs0, O1Ctx, DataKinds);
                    false -> Hfuncs0
                end
            end,
            Objpfx = xa_cat3("_c", al_str(K), "_"),
            FnLblMap = xa_air_reg_lifted_lams_pfx_loop(Hfuncs1, FnLblMap0, Objpfx, 0),
            M0 = xa_cmod_upd(
                Cmodp,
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
                xa_air_emit_lam_clos_loop(Hfuncs1, FnLblMap, TopFn, FnLblMap0, nil),
                ':dbg',
                xa_dws_dbg_worker(xa_cmod_xcmdbg(Cmodp), BaseId)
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
            Res = xa_air_m4b_par_fused_chunk_loop(
                Hfuncs1,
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
                nil
            ),
            Mf = al_nth(0, Res),
            Csst = al_nth(1, Res),
            Sdefs = al_nth(2, Res),
            Jit0 = al_nth(3, Res),
            Bseen0 = al_nth(4, Res),
            Bacc0 = al_nth(5, Res),
            RtRefs = al_nth(6, Res),
            B1 = case (al_truthy(Jit0) orelse (ChunkData =:= nil orelse ChunkData =:= [])) of
                true -> al_cons(Bseen0, Bacc0);
                false -> xa_air_m4b_scan_sexp_bclos(ChunkData, BcloTbl, Bseen0, Bacc0)
            end,
            Mfd = xa_cmod_xcmdata(Mf),
            Mfq = xa_cmod_xcmquos(Mf),
            B2 = case (al_truthy(Jit0) orelse (Mfd =:= nil orelse Mfd =:= [])) of
                true -> B1;
                false -> xa_air_m4b_scan_sexp_bclos(Mfd, BcloTbl, al_car(B1), al_cdr(B1))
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

%% Sum cons-cell counts of all static quote images (`>= xa-qs-min-cells` cells) in `(qid . qv)` list `quos`.
% local
xa_air_m4b_qs_cells_sum(Quos, Acc) ->
    case (Quos =:= nil orelse Quos =:= []) of
        true -> Acc;
        false ->
            Qv = al_cdr(al_car(Quos)),
            N = case (is_list(Qv) andalso Qv =/= []) of
                true -> xa_qs_cells_loop([Qv], 0);
                false -> -1
            end,
            xa_air_m4b_qs_cells_sum(
                al_cdr(Quos),
                case (N >= xa_qs_min_cells()) of
                    true -> al_wrap((Acc + N));
                    false -> Acc
                end
            )
    end.

%% True when `call.rt` callee `rtn` always allocates and returns a fresh boxed `f64` value (`rt_b_f64` is excluded
%% because it returns an existing `f64` argument unchanged, preserving `eq` identity).
% local
xa_air_m4b_f64_rt_fresh_p(Op, Args) ->
    case (Op =:= "call.rt") of
        true ->
            case (is_list(Args) andalso Args =/= []) of
                true ->
                    case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') of
                        true ->
                            begin
                                Rtn = al_str(xa_air_v_op_arg1(al_car(Args))),
                                ((Rtn =:= "rt_b_f64_add") orelse
                                    (Rtn =:= "rt_b_f64_sub") orelse
                                    (Rtn =:= "rt_b_f64_mul") orelse
                                    (Rtn =:= "rt_b_f64_div") orelse
                                    (Rtn =:= "rt_b_f64_sqrt") orelse
                                    (Rtn =:= "rt_b_f64_floor") orelse
                                    (Rtn =:= "rt_b_f64_ceil") orelse
                                    (Rtn =:= "rt_b_f64_trunc") orelse
                                    (Rtn =:= "rt_b_f64_vec_ref") orelse
                                    (Rtn =:= "rt_b_f32_vec_ref"))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when `call.rt` callee `rtn` is guaranteed to return a boxed `f64` value (may alias its input, e.g. `rt_b_f64`).
% local
xa_air_m4b_f64_rt_known_p(Op, Args) ->
    case xa_air_m4b_f64_rt_fresh_p(Op, Args) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Op =:= "call.rt") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
                (al_str(xa_air_v_op_arg1(al_car(Args))) =:= "rt_b_f64"))
    end.

%% True when instruction `(op args)` consumes boxed `f64` operands without observing `eq` identity or escaping them.
%% When `allow-unbox-p` is nil, `h.f64.unbox` is treated as escaping so Rule 2(b) leaves box->unbox chains for Rule 1.
% local
xa_air_m4b_f64_rt_safe_use_p(Op, Args, AllowUnboxP) ->
    case case al_truthy(AllowUnboxP) of true -> (Op =:= "h.f64.unbox"); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Op =:= "call.rt") of
                true ->
                    case (is_list(Args) andalso Args =/= []) of
                        true ->
                            case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') of
                                true ->
                                    begin
                                        Rtn = al_str(xa_air_v_op_arg1(al_car(Args))),
                                        ((Rtn =:= "rt_b_f64_add") orelse
                                            (Rtn =:= "rt_b_f64_sub") orelse
                                            (Rtn =:= "rt_b_f64_mul") orelse
                                            (Rtn =:= "rt_b_f64_div") orelse
                                            (Rtn =:= "rt_b_f64_sqrt") orelse
                                            (Rtn =:= "rt_b_f64_floor") orelse
                                            (Rtn =:= "rt_b_f64_ceil") orelse
                                            (Rtn =:= "rt_b_f64_trunc") orelse
                                            (Rtn =:= "rt_b_f64_lt") orelse
                                            (Rtn =:= "rt_b_f64_gt") orelse
                                            (Rtn =:= "rt_b_f64_eq") orelse
                                            (Rtn =:= "rt_b_f64_to_int") orelse
                                            (Rtn =:= "rt_b_f64_vec_set") orelse
                                            (Rtn =:= "rt_b_f32_vec_set"))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Record every variable referenced in operand list `ops` (including inside `blk-ref` and `sw-arm`) into `esc`.
% local
xa_air_m4b_mark_ops(Ops, Esc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Esc;
        false ->
            O = al_car(Ops),
            Tg = xa_air_v_op_tag(O),
            case (Tg =:= var) of
                true -> xa_air_m4b_mark_ops(al_cdr(Ops), al_put(Esc, xa_air_v_op_arg1(O), true));
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_m4b_mark_ops(xa_append_fast(al_nth(2, O), al_cdr(Ops)), Esc);
                    false -> case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'sw-arm')) of
                        true -> xa_air_m4b_mark_ops(al_cons(al_nth(2, O), al_cdr(Ops)), Esc);
                        false -> xa_air_m4b_mark_ops(al_cdr(Ops), Esc)
                    end
                end
            end
    end.

%% Record operands of instructions that may escape or observe identity on a `val` into `esc`.
% local
xa_air_m4b_f64_esc_insts(Insts, I, N, AllowUnboxP, Esc) ->
    case (I >= N) of
        true -> Esc;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            xa_air_m4b_f64_esc_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                AllowUnboxP,
                case al_truthy(xa_air_m4b_f64_rt_safe_use_p(Op, Args, AllowUnboxP)) of
                    true -> Esc;
                    false -> xa_air_m4b_mark_ops(Args, Esc)
                end
            )
    end.

%% Collect all variables in `blocks` that reach a terminator or any non-f64-consumer instruction.
% local
xa_air_m4b_f64_esc_blks(Blocks, B, Nb, AllowUnboxP, Esc) ->
    case (B >= Nb) of
        true -> Esc;
        false ->
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            E1 = xa_air_m4b_f64_esc_insts(Iv, 0, al_len(Iv), AllowUnboxP, Esc),
            E2 = case (Term =:= nil orelse Term =:= []) of
                true -> E1;
                false -> xa_air_m4b_mark_ops(xa_air_term_args(Term), E1)
            end,
            xa_air_m4b_f64_esc_blks(Blocks, al_wrap((B + 1)), Nb, AllowUnboxP, E2)
    end.

%% Live use count of `nm` from incremental map `rem` (falling back to initial `uses`).
% local
xa_air_m4b_live_use(Nm, Uses, Rem) ->
    C0 = maps:get(Nm, Rem, nil),
    C = case (C0 =:= nil orelse C0 =:= []) of
        true -> maps:get(Nm, Uses, nil);
        false -> C0
    end,
    case is_number(C) of
        true -> C;
        false -> 0
    end.

%% Update live use counts `rem` when folding instruction `d0 -> tgt` that consumed operand `consumed`.
% local
xa_air_m4b_transfer_uses(D0, Consumed, Tgt, Uses, Rem) ->
    Dc = xa_air_m4b_live_use(D0, Uses, Rem),
    Cc = xa_air_m4b_live_use(Consumed, Uses, Rem),
    R1 = al_put(Rem, Consumed, al_wrap((Cc - 1))),
    Tc = xa_air_m4b_live_use(Tgt, Uses, R1),
    al_put(R1, Tgt, al_wrap((Tc + Dc))).

%% Fast check for whether any instruction in `blocks` is `h.f64.box` or `h.f64.unbox`.
% local
xa_air_m4b_has_f64_box_insts_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            Op = al_str(xa_air_inst_op(al_at(Insts, I))),
            ((Op =:= "h.f64.box") orelse (Op =:= "h.f64.unbox"))
        end) of
            true -> true;
            false -> xa_air_m4b_has_f64_box_insts_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% Fast scan across all blocks of a function to skip `xa-air-m4b-f64-clean` with zero allocations when absent.
% local
xa_air_m4b_has_f64_box_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Iv = xa_air_blk_insts(al_at(Blocks, B)),
            case al_truthy(xa_air_m4b_has_f64_box_insts_p(Iv, 0, al_len(Iv))) of
                true -> true;
                false -> xa_air_m4b_has_f64_box_p(Blocks, al_wrap((B + 1)), Nb)
            end
    end.

%% Fold same-block `(h.f64.unbox (h.f64.box raw))` and `(h.f64.box (h.f64.unbox x))` roundtrips in one block.
%% `st` is `(box-src unb-src fresh-f64 known-f64 rem cand-dead sub chg)`. Returns `(insts-vec rem cand-dead sub chg)`.
% local
xa_air_m4b_f64_clean_insts(Insts, I, N, Vt, Kinds, Uses, Esc, St, Acc) ->
    case (I >= N) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), al_nth(4, St), al_nth(5, St), al_nth(6, St), al_nth(7, St)];
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Sub = al_nth(6, St),
            Args0 = xa_air_inst_args(Ins),
            Args = case (al_len(Sub) =:= 0) of
                true -> Args0;
                false -> xa_air_opt_subst_ops(Args0, Sub, nil)
            end,
            Ins1 = case (Args =:= Args0) of
                true -> Ins;
                false ->
                    xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        xa_air_inst_op(Ins),
                        Args,
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    )
            end,
            Ds = xa_air_inst_dsts(Ins),
            D0 = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            Uq = case xa_air_v_has_fact_p(xa_air_inst_facts(Ins), "unique") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(D0) of true -> xa_air_opt_h_inline_dsts_unique_p(Ds, Vt); false -> nil end
            end,
            A0v = case ((is_list(Args) andalso Args =/= []) andalso
                al_null(al_cdr(Args)) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                true -> xa_air_v_op_arg1(al_car(Args));
                false -> nil
            end,
            case (al_truthy(D0) andalso
                (not al_truthy(Uq)) andalso
                al_truthy(A0v) andalso
                (Op =:= "h.f64.unbox") andalso
                maps:is_key(A0v, al_nth(0, St))) of
                true -> Raw = maps:get(A0v, al_nth(0, St), nil),
                Rem1 = xa_air_m4b_transfer_uses(D0, A0v, Raw, Uses, al_nth(4, St)),
                xa_air_m4b_f64_clean_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    Vt,
                    Kinds,
                    Uses,
                    Esc,
                    [
                        al_nth(0, St),
                        al_nth(1, St),
                        al_nth(2, St),
                        al_nth(3, St),
                        Rem1,
                        al_put(al_nth(5, St), A0v, true),
                        al_put(Sub, D0, [var, Raw]),
                        true
                    ],
                    Acc
                );
                false -> case (al_truthy(D0) andalso
                    (not al_truthy(Uq)) andalso
                    al_truthy(A0v) andalso
                    (Op =:= "h.f64.box") andalso
                    maps:is_key(A0v, al_nth(1, St)) andalso
                    al_truthy(begin
                        X = maps:get(A0v, al_nth(1, St), nil),
                        case (not al_truthy(xa_air_v_has_fact_p(xa_air_v_val_facts(X, Vt), "unique"))) of
                            true ->
                                case (maps:is_key(X, al_nth(2, St)) andalso
                                    (xa_air_m4b_live_use(X, Uses, al_nth(4, St)) =:= 1) andalso
                                    (xa_air_m4b_live_use(A0v, Uses, al_nth(4, St)) =:= 1)) of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        case (not maps:is_key(D0, Esc)) of
                                            true ->
                                                case maps:is_key(X, al_nth(3, St)) of
                                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                    _ ->
                                                        xa_air_opt_h_facts_satisfy_p(xa_air_v_val_facts(X, Vt), "f64")
                                                end;
                                            false -> nil
                                        end
                                end;
                            false -> nil
                        end
                    end)) of
                    true -> X_1 = maps:get(A0v, al_nth(1, St), nil),
                    Fr1 = case maps:is_key(X_1, al_nth(2, St)) of
                        true -> maps:remove(X_1, al_nth(2, St));
                        false -> al_nth(2, St)
                    end,
                    Rem1_1 = xa_air_m4b_transfer_uses(D0, A0v, X_1, Uses, al_nth(4, St)),
                    xa_air_m4b_f64_clean_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Vt,
                        Kinds,
                        Uses,
                        Esc,
                        [
                            al_nth(0, St),
                            al_nth(1, St),
                            Fr1,
                            al_nth(3, St),
                            Rem1_1,
                            al_put(al_nth(5, St), A0v, true),
                            al_put(Sub, D0, [var, X_1]),
                            true
                        ],
                        Acc
                    );
                    false -> Bs1 = case (al_truthy(D0) andalso (not al_truthy(Uq)) andalso al_truthy(A0v) andalso (Op =:= "h.f64.box")) of
                        true -> al_put(al_nth(0, St), D0, A0v);
                        false -> al_nth(0, St)
                    end,
                    Us1 = case (al_truthy(D0) andalso
                        (not al_truthy(Uq)) andalso
                        al_truthy(A0v) andalso
                        (Op =:= "h.f64.unbox")) of
                        true -> al_put(al_nth(1, St), D0, A0v);
                        false -> al_nth(1, St)
                    end,
                    IsFr = case al_truthy(D0) of
                        true ->
                            case (not al_truthy(Uq)) of
                                true ->
                                    case (Op =:= "h.f64.box") of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            xa_air_m4b_f64_rt_fresh_p(Op, Args)
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Fr1_1 = case al_truthy(IsFr) of
                        true -> al_put(al_nth(2, St), D0, true);
                        false -> al_nth(2, St)
                    end,
                    IsKn = case IsFr of
                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                        _ ->
                            case case al_truthy(D0) of
                                true ->
                                    case (not al_truthy(Uq)) of true -> xa_air_m4b_f64_rt_known_p(Op, Args); false -> nil end;
                                false -> nil
                            end of
                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                _ ->
                                    case al_truthy(D0) of
                                        true ->
                                            ((not (Kinds =:= nil orelse Kinds =:= [])) andalso
                                                (Op =:= "h.const") andalso
                                                (is_list(Args) andalso Args =/= []) andalso
                                                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-data') andalso
                                                (xa_sb_get_val(al_str(xa_air_v_op_arg1(al_car(Args))), Kinds) =:= "f64"));
                                        false -> nil
                                    end
                            end
                    end,
                    Kn1 = case al_truthy(IsKn) of
                        true -> al_put(al_nth(3, St), D0, true);
                        false -> al_nth(3, St)
                    end,
                    xa_air_m4b_f64_clean_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Vt,
                        Kinds,
                        Uses,
                        Esc,
                        [Bs1, Us1, Fr1_1, Kn1, al_nth(4, St), al_nth(5, St), Sub, al_nth(7, St)],
                        al_cons(Ins1, Acc)
                    )
                end
            end
    end.

%% Filter instructions of `iv` dropping any `cand-dead` def whose final post-substitution use count in `uses2` is 0.
% local
xa_air_m4b_prune_dead_insts(Iv, I, N, CandDead, Uses2, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Iv, I),
            Ds = xa_air_inst_dsts(Ins),
            D0 = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            Drop = case al_truthy(D0) of
                true ->
                    (maps:is_key(D0, CandDead) andalso al_null(maps:get(D0, Uses2, nil)));
                false -> nil
            end,
            xa_air_m4b_prune_dead_insts(
                Iv,
                al_wrap((I + 1)),
                N,
                CandDead,
                Uses2,
                case al_truthy(Drop) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end
            )
    end.

%% Drop truly dead `cand-dead` box/unbox instructions across all substituted blocks using exact post-subst `uses2`.
% local
xa_air_m4b_prune_dead_blks(Blocks, B, Nb, CandDead, Uses2, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            Niv = xa_air_m4b_prune_dead_insts(Iv, 0, al_len(Iv), CandDead, Uses2, nil),
            xa_air_m4b_prune_dead_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                CandDead,
                Uses2,
                al_cons(xa_air_mk_blk(
                    xa_air_blk_id(Blk),
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    Niv,
                    xa_air_blk_term(Blk),
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
    end.

%% Run same-block `h.f64.box`/`h.f64.unbox` cleanup over all blocks of a function.
% local
xa_air_m4b_f64_clean_blks(Blocks, B, Nb, Vt, Kinds, Uses, Esc, Rem, Cdead, Sub, Chg, Acc) ->
    case (B >= Nb) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), Cdead, Sub, Chg];
        false ->
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_m4b_f64_clean_insts(
                Iv,
                0,
                al_len(Iv),
                Vt,
                Kinds,
                Uses,
                Esc,
                [#{}, #{}, #{}, #{}, Rem, Cdead, Sub, Chg],
                nil
            ),
            Sub1 = al_nth(3, R),
            Term0 = xa_air_blk_term(Blk),
            Term1 = case (al_len(Sub1) =:= 0) of
                true -> Term0;
                false -> xa_air_opt_subst_term(Term0, Sub1)
            end,
            xa_air_m4b_f64_clean_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Vt,
                Kinds,
                Uses,
                Esc,
                al_nth(1, R),
                al_nth(2, R),
                Sub1,
                al_nth(4, R),
                al_cons(xa_air_mk_blk(
                    xa_air_blk_id(Blk),
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    al_nth(0, R),
                    Term1,
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
    end.

%% Eliminate redundant same-block `h.f64.box`/`h.f64.unbox` pairs left by M4b jump merging or -O1 `_rmv` unboxing.
xa_air_m4b_f64_clean(Fn, Kinds) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    case (not al_truthy(xa_air_m4b_has_f64_box_p(Blocks, 0, Nb))) of
        true -> Fn;
        false ->
            Vt = xa_air_fn_valtbl(Fn),
            Uses = xa_air_opt_count_uses_blks(Blocks, 0, Nb, #{}),
            Esc = xa_air_m4b_f64_esc_blks(Blocks, 0, Nb, nil, #{}),
            R = xa_air_m4b_f64_clean_blks(Blocks, 0, Nb, Vt, Kinds, Uses, Esc, #{}, #{}, #{}, nil, nil),
            case (not al_truthy(al_nth(3, R))) of
                true -> Fn;
                false ->
                    Bs1 = al_nth(0, R),
                    Cdead = al_nth(1, R),
                    Sub = al_nth(2, R),
                    Bs2 = case (al_len(Sub) =:= 0) of
                        true -> Bs1;
                        false -> xa_air_opt_apply_subst_blks(Bs1, 0, al_len(Bs1), Sub, nil)
                    end,
                    Bs3 = case (al_len(Cdead) =:= 0) of
                        true -> Bs2;
                        false ->
                            xa_air_m4b_prune_dead_blks(
                                Bs2,
                                0,
                                al_len(Bs2),
                                Cdead,
                                xa_air_opt_count_uses_blks(Bs2, 0, al_len(Bs2), #{}),
                                nil
                            )
                    end,
                    xa_air_opt_rebuild_fn(Fn, Bs3)
            end
    end.

%% True when `fn` is a closed-world `_rmv` / `_rmv6` multi-return worker eligible for in-place `f64` slot unboxing.
% local
xa_air_m4b_rmv_worker_p(Fn) ->
    Nm = xa_air_fn_name(Fn),
    Rets = xa_air_fn_rets(Fn),
    N = xa_list_len(Rets),
    case al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "closed-world")) of
        true ->
            case (al_truthy(xa_air_w13b_ends_with_p(Nm, "_rmv")) orelse
                al_truthy(xa_air_w13b_ends_with_p(Nm, "_rmv6"))) of
                true ->
                    case (N >= 2) of
                        true ->
                            case (N =< 8) of true -> xa_air_ipa_all_val_p(Rets); false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when `fns` contains at least one closed-world `_rmv` / `_rmv6` worker.
xa_air_m4b_rmv_any_p(Fns) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Nm = xa_air_fn_name(al_car(Fns)),
            case al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(al_car(Fns)), "closed-world")) of
                true ->
                    case xa_air_w13b_ends_with_p(Nm, "_rmv") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_air_w13b_ends_with_p(Nm, "_rmv6")
                    end;
                false -> nil
            end
        end) of
            true -> true;
            false -> xa_air_m4b_rmv_any_p(al_cdr(Fns))
        end
    end.

%% True when any function in `fns` already carries the `raw-mv` attribute (indicating `xa-air-w13b-promote-mod` ran).
xa_air_m4b_any_raw_mv_p(Fns) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(al_car(Fns)), "raw-mv")) of
            true -> true;
            false -> xa_air_m4b_any_raw_mv_p(al_cdr(Fns))
        end
    end.

%% True when S-expression worklist `stk` contains a `(values ...)` form anywhere outside quotes.
% local
xa_air_m4b_sexp_has_values_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(X) andalso X =/= [])) of
                true -> xa_air_m4b_sexp_has_values_p(Rem);
                false -> case (al_car(X) =:= quote) of
                    true -> xa_air_m4b_sexp_has_values_p(Rem);
                    false -> case (is_atom(al_car(X)) andalso
                        (al_str(al_car(X)) =:= "values") andalso
                        al_pairp(al_cdr(X)) andalso
                        al_pairp(al_cdr(al_cdr(X)))) of
                        true -> true;
                        false -> xa_air_m4b_sexp_has_values_p([al_car(X) | al_cons(al_cdr(X), Rem)])
                    end
                end
            end
    end.

%% True when any private `def-` in `names` contains a multi-value `(values ...)` form.
% local
xa_air_m4b_priv_has_values_p(Names, Funs) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Rec = xa_sb_get_val(al_car(Names), Funs),
            case (is_list(Rec) andalso Rec =/= []) of
                true ->
                    xa_air_m4b_sexp_has_values_p(al_nth(3, Rec));
                false -> nil
            end
        end) of
            true -> true;
            false -> xa_air_m4b_priv_has_values_p(al_cdr(Names), Funs)
        end
    end.

%% Fast AST check for whether `-O1` `cmod` can produce any closed-world `_rmv` workers.
xa_air_m4b_o1_has_rmv_p(Cmod) ->
    case al_truthy(xa_air_w13b_mode_on_p(Cmod)) of
        true ->
            begin
                Exports = xa_build_name_set(xa_cmod_xcmexports(Cmod), nil),
                Priv = xa_air_m4b_inline_private(xa_cmod_xcmfunord(Cmod), xa_cmod_xcmlocals(Cmod), Exports, nil),
                xa_air_m4b_priv_has_values_p(Priv, xa_cmod_xcmfuns(Cmod))
            end;
        false -> nil
    end.

%% Collect eligible closed-world `_rmv` workers into map `acc`.
% local
xa_air_m4b_rmv_collect_cands(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            xa_air_m4b_rmv_collect_cands(
                al_cdr(Fns),
                case al_truthy(xa_air_m4b_rmv_worker_p(Fn)) of
                    true -> al_put(Acc, xa_air_fn_name(Fn), Fn);
                    false -> Acc
                end
            )
    end.

%% Bitmask of destination indices `j` in `dsts` whose variable appears in `esc` (cannot unbox `'const` slots).
% local
xa_air_m4b_rmv_dst_esc_mask(Dsts, J, Esc, Mask) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> Mask;
        false ->
            Nm = xa_air_v_dst_name(al_car(Dsts)),
            xa_air_m4b_rmv_dst_esc_mask(
                al_cdr(Dsts),
                al_wrap((J + 1)),
                Esc,
                case maps:is_key(Nm, Esc) of
                    true -> (Mask bor al_wrap((1 bsl (J band 63))));
                    false -> Mask
                end
            )
    end.

%% Scan instructions of one caller block for calls targeting `_rmv` candidates `cands`, updating `(bad . ncm)`.
% local
xa_air_m4b_rmv_scan_insts(Insts, I, N, Vt, Esc, Cands, Bad, Ncm) ->
    case (I >= N) of
        true -> al_cons(Bad, Ncm);
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Cname = case (((Op =:= "call") orelse (Op =:= "call.u")) andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                false -> nil
            end,
            Cfn = case (Cname =:= nil orelse Cname =:= []) of
                true -> nil;
                false -> maps:get(Cname, Cands, nil)
            end,
            case (Cfn =:= nil orelse Cfn =:= []) of
                true -> xa_air_m4b_rmv_scan_insts(Insts, al_wrap((I + 1)), N, Vt, Esc, Cands, Bad, Ncm);
                false ->
                    Ok = case (Op =:= "call") of
                        true ->
                            case al_truthy(xa_air_ipa_call_ok_p(Ins, Vt)) of
                                true ->
                                    case al_null(xa_air_inst_facts(Ins)) of
                                        true ->
                                            case al_null(xa_air_v_get_attr(xa_air_inst_attrs(Ins), "abi")) of
                                                true ->
                                                    case al_truthy(xa_air_opt_h_inline_args_match_p(al_cdr(Args), xa_air_fn_params(Cfn), Vt)) of
                                                        true ->
                                                            xa_air_opt_h_inline_dsts_match_p(xa_air_inst_dsts(Ins), xa_air_fn_rets(Cfn));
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
                    Nbad = case al_truthy(Ok) of
                        true -> Bad;
                        false -> al_put(Bad, Cname, true)
                    end,
                    M0 = begin
                        V = maps:get(Cname, Ncm, nil),
                        case (V =:= nil orelse V =:= []) of
                            true -> 0;
                            false -> V
                        end
                    end,
                    M1 = xa_air_m4b_rmv_dst_esc_mask(xa_air_inst_dsts(Ins), 0, Esc, M0),
                    xa_air_m4b_rmv_scan_insts(Insts, al_wrap((I + 1)), N, Vt, Esc, Cands, Nbad, al_put(Ncm, Cname, M1))
            end
    end.

%% Scan blocks of one caller for `_rmv` call safety and non-plain `tailcall` / `tailcall.u` into candidates.
% local
xa_air_m4b_rmv_scan_blks(Blocks, B, Nb, Vt, Esc, Cands, Bad, Ncm) ->
    case (B >= Nb) of
        true -> al_cons(Bad, Ncm);
        false ->
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_m4b_rmv_scan_insts(Iv, 0, al_len(Iv), Vt, Esc, Cands, Bad, Ncm),
            Term = xa_air_blk_term(Blk),
            Top = case (Term =:= nil orelse Term =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Term))
            end,
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            Tc = case (((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) andalso
                (is_list(Targs) andalso Targs =/= []) andalso
                (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym')) of
                true -> al_str(xa_air_v_op_arg1(al_car(Targs)));
                false -> nil
            end,
            Nbad = case (al_truthy(Tc) andalso
                maps:is_key(Tc, Cands) andalso
                ((Top =:= "tailcall.u") orelse (not al_null(xa_air_term_attrs(Term))))) of
                true -> al_put(al_car(R), Tc, true);
                false -> al_car(R)
            end,
            xa_air_m4b_rmv_scan_blks(Blocks, al_wrap((B + 1)), Nb, Vt, Esc, Cands, Nbad, al_cdr(R))
    end.

%% Scan all callers in `fns` for unsafe `_rmv` sites and per-slot escape masks. Returns `(bad . ncm)`.
% local
xa_air_m4b_rmv_scan_callers(Fns, Cands, Bad, Ncm) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(Bad, Ncm);
        false ->
            Fn = al_car(Fns),
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            Esc = xa_air_m4b_f64_esc_blks(Blks, 0, Nb, true, #{}),
            R = xa_air_m4b_rmv_scan_blks(Blks, 0, Nb, xa_air_fn_valtbl(Fn), Esc, Cands, Bad, Ncm),
            xa_air_m4b_rmv_scan_callers(al_cdr(Fns), Cands, al_car(R), al_cdr(R))
    end.

%% True when operand `op` has exact use count 1 at every hop along single-edge params and checks back to a fresh
%% non-aliasing producer (rejecting `rt_b_f64` and any box that also escapes into a list, vec, or sibling slot).
% local
xa_air_m4b_rmv_unique_chain_p(Op, Vt, Blocks, Inc1, UseCnt, Fuel) ->
    case ((Fuel =< 0) orelse (not (xa_air_v_op_tag(Op) =:= var))) of
        true -> nil;
        false ->
            Nm = xa_air_v_op_arg1(Op),
            case (not (maps:get(Nm, UseCnt, nil) =:= 1)) of
                true -> nil;
                false ->
                    Ve = maps:get(Nm, Vt, nil),
                    Dop = case (Ve =:= nil orelse Ve =:= []) of
                        true -> "";
                        false -> al_nth(5, Ve)
                    end,
                    case (Dop =:= "param") of
                        true -> Blk = al_at(Blocks, al_nth(3, Ve)),
                        Args = maps:get(xa_air_blk_name(Blk), Inc1, nil),
                        J = case (Args =:= nil orelse Args =:= []) of
                            true -> -1;
                            false -> xa_air_ipa_param_idx(xa_air_blk_params(Blk), Nm, 0)
                        end,
                        case ((J < 0) orelse (J >= xa_list_len(Args))) of
                            true -> nil;
                            false -> xa_air_m4b_rmv_unique_chain_p(al_nth(J, Args), Vt, Blocks, Inc1, UseCnt, al_wrap((Fuel - 1)))
                        end;
                        false -> case ((Dop =:= "h.check") orelse (Dop =:= "h.refine")) of
                            true -> Ins = xa_air_ipa_def_inst(Nm, Vt, Blocks),
                            Args_1 = case (Ins =:= nil orelse Ins =:= []) of
                                true -> nil;
                                false -> xa_air_inst_args(Ins)
                            end,
                            Src = case (Dop =:= "h.check") of
                                true -> al_nth(1, Args_1);
                                false -> al_car(Args_1)
                            end,
                            case (Src =:= nil orelse Src =:= []) of
                                true -> nil;
                                false -> xa_air_m4b_rmv_unique_chain_p(Src, Vt, Blocks, Inc1, UseCnt, al_wrap((Fuel - 1)))
                            end;
                            false -> case (Dop =:= "call.rt") of
                                true -> Ins_1 = xa_air_ipa_def_inst(Nm, Vt, Blocks),
                                Args_2 = case (Ins_1 =:= nil orelse Ins_1 =:= []) of
                                    true -> nil;
                                    false -> xa_air_inst_args(Ins_1)
                                end,
                                (not ((is_list(Args_2) andalso Args_2 =/= []) andalso
    (xa_air_v_op_tag(al_car(Args_2)) =:= 'imm-sym') andalso
    (al_str(xa_air_v_op_arg1(al_car(Args_2))) =:= "rt_b_f64")));
                                false -> true
                            end
                        end
                    end
            end
    end.

%% Classify slot `j` across all return `sites`: `'f64` when every site is uniquely-used fresh (or fresh/const with >=1
%% uniquely-used fresh and `allow-const` true), else `'val`.
% local
xa_air_m4b_rmv_slot_cls(Sites, J, Ctx, UseCnt, AllowConst, HasFresh) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true ->
            case al_truthy(HasFresh) of
                true -> f64;
                false -> val
            end;
        false ->
            Op = al_nth(J, al_nth(1, al_car(Sites))),
            C = xa_air_ipa_f64_class(Op, Ctx),
            case ((C =:= fresh) andalso
                al_truthy(xa_air_m4b_rmv_unique_chain_p(Op, al_nth(0, Ctx), al_nth(1, Ctx), al_nth(2, Ctx), UseCnt, 16))) of
                true -> xa_air_m4b_rmv_slot_cls(al_cdr(Sites), J, Ctx, UseCnt, AllowConst, true);
                false -> case (al_truthy(AllowConst) andalso (C =:= const)) of
                    true -> xa_air_m4b_rmv_slot_cls(al_cdr(Sites), J, Ctx, UseCnt, AllowConst, HasFresh);
                    false -> val
                end
            end
    end.

%% Classify all `n` return slots of a candidate `_rmv` worker from `j` upward.
% local
xa_air_m4b_rmv_cls_loop(Sites, J, N, Ctx, UseCnt, Ncm, Acc) ->
    case (J >= N) of
        true -> lists:reverse(Acc);
        false ->
            AllowC = ((Ncm band al_wrap((1 bsl (J band 63)))) =:= 0),
            xa_air_m4b_rmv_cls_loop(
                Sites,
                al_wrap((J + 1)),
                N,
                Ctx,
                UseCnt,
                Ncm,
                al_cons(xa_air_m4b_rmv_slot_cls(Sites, J, Ctx, UseCnt, AllowC, nil), Acc)
            )
    end.

%% True when `cls` fits `raw-mv` hardware registers (`ng <= 4`, `nf <= fp-lim`, `ng + nf <= 8`).
% local
xa_air_m4b_rmv_lanes_ok_p(Cls, FpLim, Ng, Nf) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> ((Ng =< 4) andalso (Nf =< FpLim) andalso (al_wrap((Ng + Nf)) =< 8));
        false -> case (al_car(Cls) =:= f64) of
            true -> xa_air_m4b_rmv_lanes_ok_p(al_cdr(Cls), FpLim, Ng, al_wrap((Nf + 1)));
            false -> xa_air_m4b_rmv_lanes_ok_p(al_cdr(Cls), FpLim, al_wrap((Ng + 1)), Nf)
        end
    end.

%% Local multi-return `f64`-unboxing analysis of closed-world `_rmv` worker `fn` (`2..8` slots).
% local
xa_air_m4b_rmv_local(Fn, Dk, Ncm) ->
    Nm = xa_air_fn_name(Fn),
    Rets = xa_air_fn_rets(Fn),
    N = xa_list_len(Rets),
    FpLim = case al_truthy(xa_air_w13b_ends_with_p(Nm, "_rmv6")) of
        true -> 6;
        false -> 8
    end,
    case (not al_truthy(xa_air_ipa_callee_ok_p(Fn, 600))) of
        true -> nil;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Inc = xa_air_ipa_inc_blks(Blocks, 0, Nb, #{}),
            Rc = xa_air_ipa_rj_cands(Blocks, 0, Nb, N, Inc, #{}),
            Joins = xa_air_ipa_rj_keep(maps:keys(Rc), Rc, al_wrap((al_len(Rc) + 1)), #{}),
            Sf = xa_air_ipa_ret_sites(Blocks, 0, Nb, Joins, nil, nil),
            case ((Sf =:= nil orelse Sf =:= []) orelse (al_null(al_nth(0, Sf)) andalso al_null(al_nth(1, Sf)))) of
                true -> nil;
                false ->
                    Vt = xa_air_fn_valtbl(Fn),
                    UseCnt = xa_air_opt_count_uses_blks(Blocks, 0, Nb, #{}),
                    Ctx = [Vt, Blocks, xa_air_ipa_inc1(maps:keys(Inc), Inc, xa_air_blk_name(al_at(Blocks, 0)), #{}), Dk],
                    Cls = case al_null(al_nth(0, Sf)) of
                        true -> nil;
                        false -> xa_air_m4b_rmv_cls_loop(al_nth(0, Sf), 0, N, Ctx, UseCnt, Ncm, nil)
                    end,
                    Sp = case (al_truthy(Cls) andalso
                        al_truthy(xa_air_v_in_list_p(f64, Cls)) andalso
                        al_truthy(xa_air_m4b_rmv_lanes_ok_p(Cls, FpLim, 0, 0))) of
                        true -> [mv, Cls];
                        false -> nil
                    end,
                    [al_nth(0, Sf), al_nth(1, Sf), Joins, Sp, Ctx, UseCnt]
            end
    end.

%% Analyze all non-escaped, non-bad `_rmv` candidates in `names` into `(lcs . specs)`.
% local
xa_air_m4b_rmv_analyze(Names, Cands, Esc, BadMv, Bad, Nstail, Ncm, Dk, Lcs, Specs) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Lcs, Specs);
        false ->
            Nm = al_car(Names),
            Skip = (maps:is_key(Nm, Esc) orelse maps:is_key(Nm, BadMv) orelse maps:is_key(Nm, Bad)),
            Mask = case maps:is_key(Nm, Nstail) of
                true -> -1;
                false ->
                    V = maps:get(Nm, Ncm, nil),
                    case (V =:= nil orelse V =:= []) of
                        true -> 0;
                        false -> V
                    end
            end,
            Lc = case al_truthy(Skip) of
                true -> nil;
                false -> xa_air_m4b_rmv_local(maps:get(Nm, Cands, nil), Dk, Mask)
            end,
            Sp0 = case (Lc =:= nil orelse Lc =:= []) of
                true -> nil;
                false -> al_nth(3, Lc)
            end,
            xa_air_m4b_rmv_analyze(
                al_cdr(Names),
                Cands,
                Esc,
                BadMv,
                Bad,
                Nstail,
                Ncm,
                Dk,
                case (Lc =:= nil orelse Lc =:= []) of
                    true -> Lcs;
                    false -> al_put(Lcs, Nm, Lc)
                end,
                case (Lc =:= nil orelse Lc =:= []) of
                    true -> Specs;
                    false -> case (not (Sp0 =:= nil orelse Sp0 =:= [])) of
                        true -> al_put(Specs, Nm, Sp0);
                        false -> case (not al_null(al_nth(1, Lc))) of
                            true -> al_put(Specs, Nm, pending);
                            false -> Specs
                        end
                    end
                end
            )
    end.

%% Resolve forwarding `fwds` of candidate `nm` against `specs`: returns `cur`, `'pending`, or `nil` (reject).
% local
xa_air_m4b_rmv_fwds_ok(Fwds, Nm, Cur, Specs) ->
    case (Fwds =:= nil orelse Fwds =:= []) of
        true -> Cur;
        false ->
            Tgt = al_nth(1, al_car(Fwds)),
            Tsp = case (Tgt =:= Nm) of
                true -> Cur;
                false -> maps:get(Tgt, Specs, nil)
            end,
            case (Tgt =:= Nm) of
                true -> xa_air_m4b_rmv_fwds_ok(al_cdr(Fwds), Nm, Cur, Specs);
                false -> case (Tsp =:= nil orelse Tsp =:= []) of
                    true -> nil;
                    false -> case (Tsp =:= pending) of
                        true -> xa_air_m4b_rmv_fwds_ok(
                            al_cdr(Fwds),
                            Nm,
                            case (Cur =:= nil orelse Cur =:= []) of
                                true -> pending;
                                false -> Cur
                            end,
                            Specs
                        );
                        false -> case ((Cur =:= nil orelse Cur =:= []) orelse (Cur =:= pending)) of
                            true -> xa_air_m4b_rmv_fwds_ok(al_cdr(Fwds), Nm, Tsp, Specs);
                            false -> case (Cur =:= Tsp) of
                                true -> xa_air_m4b_rmv_fwds_ok(al_cdr(Fwds), Nm, Cur, Specs);
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% True when every tailcall target in `tgts` of caller `caller` agrees with `caller`'s spec in `specs`.
% local
xa_air_m4b_rmv_tedge_ok_p(Tgts, Caller, Csp, Specs) ->
    case (Tgts =:= nil orelse Tgts =:= []) of
        true -> true;
        false -> case al_truthy(begin
            Tgt = al_car(Tgts),
            Tsp = case is_atom(Tgt) of
                true -> nil;
                false -> maps:get(Tgt, Specs, nil)
            end,
            (((not (Csp =:= nil orelse Csp =:= [])) andalso (not (Csp =:= Tsp))) orelse
                ((not (Tsp =:= nil orelse Tsp =:= [])) andalso (not (Csp =:= Tsp))))
        end) of
            true -> nil;
            false -> xa_air_m4b_rmv_tedge_ok_p(al_cdr(Tgts), Caller, Csp, Specs)
        end
    end.

%% Demote any candidate in `specs` touched by an inconsistent tailcall edge in `tkeys` / `tedges`.
% local
xa_air_m4b_rmv_demote_tedges(Tkeys, Tedges, Specs, Chg) ->
    case (Tkeys =:= nil orelse Tkeys =:= []) of
        true -> al_cons(Specs, Chg);
        false ->
            Caller = al_car(Tkeys),
            Tgts = maps:get(Caller, Tedges, nil),
            Csp = maps:get(Caller, Specs, nil),
            case al_truthy(xa_air_m4b_rmv_tedge_ok_p(Tgts, Caller, Csp, Specs)) of
                true -> xa_air_m4b_rmv_demote_tedges(al_cdr(Tkeys), Tedges, Specs, Chg);
                false ->
                    S1 = case (Csp =:= nil orelse Csp =:= []) of
                        true -> Specs;
                        false -> maps:remove(Caller, Specs)
                    end,
                    S2 = xa_air_m4b_rmv_del_tgts(Tgts, S1),
                    xa_air_m4b_rmv_demote_tedges(al_cdr(Tkeys), Tedges, S2, true)
            end
    end.

%% Remove every string target in `tgts` present in `specs`.
% local
xa_air_m4b_rmv_del_tgts(Tgts, Specs) ->
    case (Tgts =:= nil orelse Tgts =:= []) of
        true -> Specs;
        false ->
            T0 = al_car(Tgts),
            xa_air_m4b_rmv_del_tgts(
                al_cdr(Tgts),
                case (is_list(T0) andalso maps:is_key(T0, Specs)) of
                    true -> maps:remove(T0, Specs);
                    false -> Specs
                end
            )
    end.

%% One pass resolving `fwds` and checking symmetric tailcall agreement across `lcs` and `tedges`.
% local
xa_air_m4b_rmv_fix_step(Names, Lcs, Specs, Acc, Chg) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Acc, Chg);
        false ->
            Nm = al_car(Names),
            Old = maps:get(Nm, Specs, nil),
            Lc = maps:get(Nm, Lcs, nil),
            Cur = case ((Old =:= nil orelse Old =:= []) orelse (Old =:= pending)) of
                true -> al_nth(3, Lc);
                false -> Old
            end,
            Nxt = case (Old =:= nil orelse Old =:= []) of
                true -> nil;
                false -> xa_air_m4b_rmv_fwds_ok(al_nth(1, Lc), Nm, Cur, Specs)
            end,
            xa_air_m4b_rmv_fix_step(
                al_cdr(Names),
                Lcs,
                Specs,
                case (Nxt =:= nil orelse Nxt =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, Nm, Nxt)
                end,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (Nxt =:= Old)) end
            )
    end.

%% Drop any unresolved `'pending` entries from `specs`.
% local
xa_air_m4b_rmv_drop_pending(Names, Specs, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Sp = maps:get(al_car(Names), Specs, nil),
            xa_air_m4b_rmv_drop_pending(
                al_cdr(Names),
                Specs,
                case ((is_list(Sp) andalso Sp =/= []) andalso (al_car(Sp) =:= mv)) of
                    true -> al_put(Acc, al_car(Names), Sp);
                    false -> Acc
                end
            )
    end.

%% Resolve forwarding `fwds` to fixpoint before dropping unresolved `'pending` entries.
% local
xa_air_m4b_rmv_resolve_loop(Names, Lcs, Specs, Fuel) ->
    case (Fuel =< 0) of
        true -> xa_air_m4b_rmv_drop_pending(maps:keys(Specs), Specs, #{});
        false ->
            R = xa_air_m4b_rmv_fix_step(Names, Lcs, Specs, #{}, nil),
            case (not al_truthy(al_cdr(R))) of
                true -> xa_air_m4b_rmv_drop_pending(maps:keys(al_car(R)), al_car(R), #{});
                false -> xa_air_m4b_rmv_resolve_loop(Names, Lcs, al_car(R), al_wrap((Fuel - 1)))
            end
    end.

%% Repeatedly demote any candidate in `specs` incident to an inconsistent tailcall edge until fixpoint.
% local
xa_air_m4b_rmv_demote_loop(Tkeys, Tedges, Specs, Fuel) ->
    case (Fuel =< 0) of
        true -> Specs;
        false ->
            R = xa_air_m4b_rmv_demote_tedges(Tkeys, Tedges, Specs, nil),
            case (not al_truthy(al_cdr(R))) of
                true -> al_car(R);
                false -> xa_air_m4b_rmv_demote_loop(Tkeys, Tedges, al_car(R), al_wrap((Fuel - 1)))
            end
    end.

%% Iterate `_rmv` spec resolution first, then symmetric tailcall demotion to fixpoint.
% local
xa_air_m4b_rmv_fix(Names, Tkeys, Lcs, Tedges, Specs, Fuel) ->
    Sp1 = xa_air_m4b_rmv_resolve_loop(Names, Lcs, Specs, Fuel),
    xa_air_m4b_rmv_demote_loop(Tkeys, Tedges, Sp1, Fuel).

%% Identity map `nm -> nm` for in-place `_rmv` rewrites.
% local
xa_air_m4b_id_map(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> xa_air_m4b_id_map(al_cdr(Names), al_put(Acc, al_car(Names), al_car(Names)))
    end.

%% Rewrite one surviving `_rmv` worker in place to return raw `f64` lanes for its unboxed slots.
% local
xa_air_m4b_rmv_rewrite_callee(Fn, Sp, Lc, Names, Dk) ->
    Blks = xa_air_fn_blocks(Fn),
    Sm = xa_air_ipa_by_blk(al_nth(0, Lc), #{}),
    Fwm = xa_air_ipa_by_blk(al_nth(1, Lc), #{}),
    Tys = xa_air_ipa_spec_rets(Sp),
    Nblks = xa_air_ipa_clone_blks(Blks, 0, al_len(Blks), Fn, Sp, Lc, Sm, Fwm, Names, Tys, #{}, nil),
    Eff = (begin
    E = xa_air_fn_effects(Fn),
    case is_number(E) of
        true -> E;
        false -> 0
    end
end bor xa_air_eff_bit("trap")),
    Nf0 = xa_air_mk_fn(
        xa_air_fn_name(Fn),
        xa_air_fn_params(Fn),
        Tys,
        Eff,
        xa_air_fn_caps(Fn),
        Nblks,
        nil,
        nil,
        nil,
        xa_air_fn_attrs(Fn)
    ),
    xa_air_m4b_f64_clean(xa_air_opt_rebuild_fn(Nf0, Nblks), Dk).

%% Rewrite direct `call` sites targeting in-place unboxed `_rmv` workers in one block's instructions.
% local
xa_air_m4b_rmv_rw_insts(Insts, I, N, Specs, Used, Cnt, Chg, Acc) ->
    case (I >= N) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), Used, Cnt, Chg];
        false ->
            Ins = al_at(Insts, I),
            Args = xa_air_inst_args(Ins),
            Cname = case ((al_str(xa_air_inst_op(Ins)) =:= "call") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                false -> nil
            end,
            Sp = case (Cname =:= nil orelse Cname =:= []) of
                true -> nil;
                false -> maps:get(Cname, Specs, nil)
            end,
            case (Sp =:= nil orelse Sp =:= []) of
                true -> xa_air_m4b_rmv_rw_insts(Insts, al_wrap((I + 1)), N, Specs, Used, Cnt, Chg, al_cons(Ins, Acc));
                false ->
                    Src = xa_air_inst_src(Ins),
                    Mr = xa_air_ipa_mv_dsts(al_nth(1, Sp), xa_air_inst_dsts(Ins), Src, Used, Cnt, nil, nil),
                    Attrs0 = xa_air_inst_attrs(Ins),
                    Attrs = case al_truthy(xa_air_v_has_attr_p(Attrs0, "mv-exact")) of
                        true -> Attrs0;
                        false -> al_cons(["mv-exact", true], Attrs0)
                    end,
                    Ncall = xa_air_mk_inst(al_nth(0, Mr), "call", Args, nil, Src, Attrs),
                    xa_air_m4b_rmv_rw_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Specs,
                        al_nth(2, Mr),
                        al_nth(3, Mr),
                        true,
                        xa_append_fast(al_nth(1, Mr), al_cons(Ncall, Acc))
                    )
            end
    end.

%% Rewrite all blocks of one caller for in-place unboxed `_rmv` callees in `specs`.
% local
xa_air_m4b_rmv_rw_blks(Blocks, B, Nb, Specs, Used, Cnt, Chg, Acc) ->
    case (B >= Nb) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), Chg);
        false ->
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_m4b_rmv_rw_insts(Iv, 0, al_len(Iv), Specs, Used, Cnt, Chg, nil),
            xa_air_m4b_rmv_rw_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Specs,
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R),
                al_cons(xa_air_mk_blk(
                    xa_air_blk_id(Blk),
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    al_nth(0, R),
                    xa_air_blk_term(Blk),
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
    end.

%% Rewrite one function in place: first its own return sites if in `specs`, then every direct call to `specs`.
% local
xa_air_m4b_rmv_rw_fn(Fn, Specs, Lcs, Names, Dk) ->
    Nm = xa_air_fn_name(Fn),
    Sp = maps:get(Nm, Specs, nil),
    F1 = case (Sp =:= nil orelse Sp =:= []) of
        true -> Fn;
        false -> xa_air_m4b_rmv_rewrite_callee(Fn, Sp, maps:get(Nm, Lcs, nil), Names, Dk)
    end,
    Blks = xa_air_fn_blocks(F1),
    Nb = al_len(Blks),
    R = xa_air_m4b_rmv_rw_blks(Blks, 0, Nb, Specs, xa_air_fn_valtbl(F1), 0, nil, nil),
    case (not al_truthy(al_cdr(R))) of
        true -> F1;
        false -> xa_air_m4b_f64_clean(xa_air_opt_rebuild_fn(F1, al_car(R)), Dk)
    end.

%% Apply in-place `_rmv` rewrites to all functions of `fns`.
% local
xa_air_m4b_rmv_rw_fns(Fns, Specs, Lcs, Names, Dk, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_m4b_rmv_rw_fns(
                al_cdr(Fns),
                Specs,
                Lcs,
                Names,
                Dk,
                al_cons(xa_air_m4b_rmv_rw_fn(al_car(Fns), Specs, Lcs, Names, Dk), Acc)
            )
    end.

%% Strip `"closed-world"` from `attrs` so an excluded `_rmv` worker stays on legacy multi-return.
% local
xa_air_m4b_drop_cw_attr(Attrs, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((al_car(Attrs) =:= "closed-world") orelse
            (is_atom(al_car(Attrs)) andalso (al_str(al_car(Attrs)) =:= "closed-world"))) of
            true -> xa_air_m4b_drop_cw_attr(al_cdr(Attrs), Acc);
            false -> xa_air_m4b_drop_cw_attr(al_cdr(Attrs), al_cons(al_car(Attrs), Acc))
        end
    end.

%% Strip `"closed-world"` from any function in `fns` not in `allow` so cross-chunk callers keep their legacy ABI.
% local
xa_air_m4b_rmv_keep_cw(Fns, Allow, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            xa_air_m4b_rmv_keep_cw(
                al_cdr(Fns),
                Allow,
                al_cons(case (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "closed-world")) andalso
                    (not maps:is_key(xa_air_fn_name(Fn), Allow))) of
                    true ->
                        xa_air_mk_fn(
                            xa_air_fn_name(Fn),
                            xa_air_fn_params(Fn),
                            xa_air_fn_rets(Fn),
                            xa_air_fn_effects(Fn),
                            xa_air_fn_caps(Fn),
                            xa_air_fn_blocks(Fn),
                            xa_air_fn_valtbl(Fn),
                            xa_air_fn_valord(Fn),
                            xa_air_fn_blkidx(Fn),
                            xa_air_m4b_drop_cw_attr(xa_air_fn_attrs(Fn), nil)
                        );
                    false -> Fn
                end, Acc)
            )
    end.

%% Run closed-world in-place `_rmv` `f64` slot unboxing followed by `xa-air-w13b-promote-mod`.
%% When `allow` is non-nil (chunk-0 parallel `-O1`), only workers in `allow` keep `"closed-world"` so non-co-located
%% workers (such as `raw-f64-v2` helpers called from other chunks) keep their legacy ABI.
xa_air_m4b_o1_unbox_rmv_fns_allow(Fns, DataKinds, Allow) ->
    Fns0 = case (Allow =:= nil orelse Allow =:= []) of
        true -> Fns;
        false -> xa_air_m4b_rmv_keep_cw(Fns, Allow, nil)
    end,
    case (not al_truthy(xa_air_m4b_rmv_any_p(Fns0))) of
        true ->
            case (Allow =:= nil orelse Allow =:= []) of
                true -> xa_air_w13b_promote_mod(Fns0, DataKinds);
                false -> Fns0
            end;
        false ->
            Cands = xa_air_m4b_rmv_collect_cands(Fns0, #{}),
            Fns1 = case (al_len(Cands) =:= 0) of
                true -> Fns0;
                false ->
                    Fm = xa_air_l_build_fn_map(Fns0, #{}),
                    Sc = xa_air_w13b_scan_mod(Fns0, Fm, [#{}, #{}, #{}, #{}]),
                    Cr = xa_air_m4b_rmv_scan_callers(Fns0, Cands, #{}, #{}),
                    An = xa_air_m4b_rmv_analyze(
                        maps:keys(Cands),
                        Cands,
                        al_nth(0, Sc),
                        al_nth(3, Sc),
                        al_car(Cr),
                        al_nth(1, Sc),
                        al_cdr(Cr),
                        DataKinds,
                        #{},
                        #{}
                    ),
                    Lcs = al_car(An),
                    Specs = xa_air_m4b_rmv_fix(
                        maps:keys(Lcs),
                        maps:keys(al_nth(2, Sc)),
                        Lcs,
                        al_nth(2, Sc),
                        al_cdr(An),
                        al_wrap((al_len(Lcs) + 4))
                    ),
                    case (al_len(Specs) =:= 0) of
                        true -> Fns0;
                        false -> xa_air_m4b_rmv_rw_fns(Fns0, Specs, Lcs, xa_air_m4b_id_map(maps:keys(Specs), #{}), DataKinds, nil)
                    end
            end,
            xa_air_w13b_promote_mod(Fns1, DataKinds)
    end.

%% Run closed-world in-place `_rmv` `f64` slot unboxing followed by `xa-air-w13b-promote-mod` (`raw-mv` + `(attr abi ...)`).
xa_air_m4b_o1_unbox_rmv_fns(Fns, DataKinds) ->
    xa_air_m4b_o1_unbox_rmv_fns_allow(Fns, DataKinds, nil).

%% Fast AST screen for `-O1` tiny trap-free leaf helpers (pre-gated by `xa-air-expr-weight-loop` so large functions exit
%% in <= 20 steps with zero full-AST walks): private `def-` (<= 6 args, <= 20 AST nodes) -> 0, exported (<= 4 args,
%% <= 12 AST nodes) -> -1.
% local
xa_air_m4b_o1_leaf_ast_loop(Names, Funs, Utbl, Privs, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Name = al_car(Names),
            PrivP = xa_sb_has_p(Name, Privs),
            Rec = xa_sb_get_val(Name, Funs),
            Body = al_nth(3, Rec),
            MaxAr = case al_truthy(PrivP) of
                true -> 6;
                false -> 4
            end,
            MaxNd = case al_truthy(PrivP) of
                true -> 20;
                false -> 12
            end,
            Cost = case (is_number(al_nth(1, Rec)) andalso
                (al_nth(1, Rec) =< MaxAr) andalso
                (is_list(Body) andalso Body =/= []) andalso
                al_null(al_cdr(Body)) andalso
                (xa_air_expr_weight_loop(Body, 0, al_wrap((MaxNd + 1))) =< MaxNd) andalso
                (not al_truthy(xa_uq_fn_has_uparam_p(Name, Utbl)))) of
                true -> xa_o2_inline_ast_loop(Body, Name, Funs, 0, 0, 0);
                false -> nil
            end,
            xa_air_m4b_o1_leaf_ast_loop(
                al_cdr(Names),
                Funs,
                Utbl,
                Privs,
                case (al_truthy(Cost) andalso
                    (al_nth(1, Cost) =:= 0) andalso
                    (al_nth(2, Cost) =:= 0) andalso
                    (al_car(Cost) =< MaxNd)) of
                    true ->
                        al_put(Acc, Name, case al_truthy(PrivP) of
                    true -> 0;
                    false -> -1
                end);
                    false -> Acc
                end
            )
    end.

%% Build the `-O1` tiny leaf inline plan without any whole-module call-count scan.
xa_air_m4b_o1_inline_plan(Cmod) ->
    Names = xa_cmod_xcmfunord(Cmod),
    Exports = xa_build_name_set(xa_cmod_xcmexports(Cmod), nil),
    Privs = xa_build_name_set(xa_air_m4b_inline_private(Names, xa_cmod_xcmlocals(Cmod), Exports, nil), nil),
    case (Names =:= nil orelse Names =:= []) of
        true -> #{};
        false -> xa_air_m4b_o1_leaf_ast_loop(Names, xa_cmod_xcmfuns(Cmod), xa_cmod_utbl(Cmod), Privs, #{})
    end.

%% True when every instruction in `insts` is strictly trap-free (never traps at runtime, so `-O1` backtraces never drop
%% a frame): pure arithmetic/compare on proven params, `h.const`, `h.f64.box`/`unbox`, and compiler struct `l.load`.
% local
xa_air_m4b_o1_trapfree_insts_p(Insts, I, N, Vt) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Ok = case ((Op =:= "h.const") orelse
                (Op =:= "h.f64.box") orelse
                (Op =:= "h.null?") orelse
                (Op =:= "h.truthy?") orelse
                (Op =:= "h.eq") orelse
                (Op =:= "h.fx.add") orelse
                (Op =:= "h.fx.sub") orelse
                (Op =:= "h.fx.mul") orelse
                (Op =:= "h.fx.and") orelse
                (Op =:= "h.fx.or") orelse
                (Op =:= "h.fx.xor") orelse
                (Op =:= "h.fx.shl") orelse
                (Op =:= "h.fx.shr") orelse
                (Op =:= "h.fx.lt") orelse
                (Op =:= "h.fx.le") orelse
                (Op =:= "h.fx.gt") orelse
                (Op =:= "h.fx.ge") orelse
                (Op =:= "h.fx.eq")) of
                true -> true;
                false -> case ((Op =:= "h.f64.unbox") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                    true -> V = xa_air_v_op_arg1(al_car(Args)),
                    Ve = maps:get(V, Vt, nil),
                    Dop = case (Ve =:= nil orelse Ve =:= []) of
                        true -> "";
                        false -> al_nth(5, Ve)
                    end,
                    case (Dop =:= "h.f64.box") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (Dop =:= "call.rt") of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xa_air_opt_h_facts_satisfy_p(
                                        case (Ve =:= nil orelse Ve =:= []) of
                                            true -> nil;
                                            false -> al_nth(2, Ve)
                                        end,
                                        "f64"
                                    )
                            end
                    end;
                    false -> case ((Op =:= "l.load") andalso
                        (xa_list_len(Args) =:= 3) andalso
                        (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(1, Args)) =:= "__xa_sv")) of
                        true -> true;
                        false -> case ((Op =:= "call.rt") andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                            true -> Rtn = al_str(xa_air_v_op_arg1(al_car(Args))),
                            ((Rtn =:= "rt_b_f64_add") orelse
                                (Rtn =:= "rt_b_f64_sub") orelse
                                (Rtn =:= "rt_b_f64_mul") orelse
                                (Rtn =:= "rt_b_f64_div") orelse
                                (Rtn =:= "rt_b_f64_sqrt") orelse
                                (Rtn =:= "rt_b_f64_floor") orelse
                                (Rtn =:= "rt_b_f64_ceil") orelse
                                (Rtn =:= "rt_b_f64_trunc") orelse
                                (Rtn =:= "rt_b_f64_lt") orelse
                                (Rtn =:= "rt_b_f64_gt") orelse
                                (Rtn =:= "rt_b_f64_eq") orelse
                                (Rtn =:= "rt_b_null") orelse
                                (Rtn =:= "rt_b_eq"));
                            false -> nil
                        end
                    end
                end
            end,
            case al_truthy(Ok) of
                true -> xa_air_m4b_o1_trapfree_insts_p(Insts, al_wrap((I + 1)), N, Vt);
                false -> nil
            end
    end.

%% True when all blocks of `fn` use only strictly trap-free ops and non-trapping terminators.
% local
xa_air_m4b_o1_leaf_blks_p(Blocks, B, Nb, Vt) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            Top = case (Term =:= nil orelse Term =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Term))
            end,
            case (((Top =:= "ret") orelse (Top =:= "jump") orelse (Top =:= "br") orelse (Top =:= "switch")) andalso
                al_truthy(xa_air_m4b_o1_trapfree_insts_p(Iv, 0, al_len(Iv), Vt))) of
                true -> xa_air_m4b_o1_leaf_blks_p(Blocks, al_wrap((B + 1)), Nb, Vt);
                false -> nil
            end
    end.

%% True when every parameter of a trap-free `-O1` leaf has a statically proven scalar/struct type (never trapping on entry).
% local
xa_air_m4b_o1_trapfree_params_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case (not al_pairp(al_car(Ps))) of
            true -> nil;
            false -> case al_truthy(begin
                Nm = xa_air_v_param_name(al_car(Ps)),
                Ty = al_str(xa_air_v_param_type(al_car(Ps))),
                Fs = xa_air_v_param_facts(al_car(Ps)),
                case (Ty =:= "f64") of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case (Ty =:= "i64") of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case (Ty =:= "b1") of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        case xa_air_v_has_fact_p(Fs, "fix") of
                                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                            _ ->
                                                case xa_air_opt_h_facts_satisfy_p(Fs, "f64") of
                                                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                    _ ->
                                                        case (Nm =:= "__xa_sv") of
                                                            true ->
                                                                case xa_air_opt_h_facts_satisfy_p(Fs, "vec") of
                                                                    AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                                    _ ->
                                                                        case xa_air_opt_h_facts_satisfy_p(Fs, "raw-f64-struct") of
                                                                            AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                            _ ->
                                                                                xa_air_opt_h_facts_satisfy_p(Fs, "raw-i64-struct")
                                                                        end
                                                                end;
                                                            false -> nil
                                                        end
                                                end
                                        end
                                end
                        end
                end
            end) of
                true -> xa_air_m4b_o1_trapfree_params_p(al_cdr(Ps));
                false -> nil
            end
        end
    end.

%% Filter normalized AIR-H inline candidates `cands` into `(all . micro)` for `-O1`: strictly trap-free single-return
%% leaves (`nb <= 2`, private `ni <= 10`, exported `ni <= 6`; `micro` holds size-neutral `ni <= 6` leaves).
xa_air_m4b_o1_leaf_cands(Names, Cands, Plan, All, Micro) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(All, Micro);
        false ->
            Nm = al_car(Names),
            Fn = maps:get(Nm, Cands, nil),
            Pv = maps:get(Nm, Plan, nil),
            PrivP = (is_number(Pv) andalso (Pv >= 0)),
            Bs = xa_air_fn_blocks(Fn),
            Nb = al_len(Bs),
            Ni = xa_air_opt_h_inline_count_insts_blks(Bs, 0, Nb, 0),
            Nrets = xa_list_len(xa_air_fn_rets(Fn)),
            Ok = case (Nrets =:= 1) of
                true ->
                    case (Nb =< 2) of
                        true ->
                            case (Ni =< case al_truthy(PrivP) of
                                true -> 10;
                                false -> 6
                            end) of
                                true ->
                                    case al_truthy(xa_air_m4b_o1_trapfree_params_p(xa_air_fn_params(Fn))) of
                                        true ->
                                            xa_air_m4b_o1_leaf_blks_p(Bs, 0, Nb, xa_air_fn_valtbl(Fn));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            MicP = case al_truthy(Ok) of true -> (Ni =< 6); false -> nil end,
            xa_air_m4b_o1_leaf_cands(
                al_cdr(Names),
                Cands,
                Plan,
                case al_truthy(Ok) of
                    true -> al_put(All, Nm, Fn);
                    false -> All
                end,
                case al_truthy(MicP) of
                    true -> al_put(Micro, Nm, Fn);
                    false -> Micro
                end
            )
    end.

%% Build a name -> t set from list `names`.
xa_air_m4b_name_set(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> xa_air_m4b_name_set(al_cdr(Names), al_put(Acc, al_car(Names), true))
    end.

%% Run `xa-air-m4b-f64-clean` with `kinds` on every function in `fns` whose identity changed during inlining.
xa_air_m4b_f64_clean_changed(Orig, Cur, Kinds, Acc) ->
    case (Cur =:= nil orelse Cur =:= []) of
        true -> lists:reverse(Acc);
        false ->
            O = al_car(Orig),
            C = al_car(Cur),
            xa_air_m4b_f64_clean_changed(
                al_cdr(Orig),
                al_cdr(Cur),
                Kinds,
                al_cons(case (O =:= C) of
                    true -> C;
                    false -> xa_air_m4b_f64_clean(C, Kinds)
                end, Acc)
            )
    end.

%% Keep only scanned `defs` in `plan` that are single-return, cap-free, and already pass `xa-air-m4b-o1-trapfree-params-p`
%% so untyped defs are never lowered unnecessarily on the parent thread.
xa_air_m4b_filter_defs(Defs, Plan, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Defs),
            xa_air_m4b_filter_defs(
                al_cdr(Defs),
                Plan,
                case (maps:is_key(al_nth(0, D), Plan) andalso
                    (al_nth(2, D) =:= 1) andalso
                    al_truthy(begin
                        C = al_nth(3, D),
                        ((C =:= nil orelse C =:= []) orelse (C =:= 0))
                    end) andalso
                    al_truthy(xa_air_m4b_o1_trapfree_params_p(al_nth(1, D)))) of
                    true -> al_cons(D, Acc);
                    false -> Acc
                end
            )
    end.

%% Collect `_rmv` / `_rmv6` worker names present in `defs` into map `acc`.
% local
xa_air_m4b_rmv_def_workers(Defs, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false ->
            Nm = al_nth(0, al_car(Defs)),
            xa_air_m4b_rmv_def_workers(
                al_cdr(Defs),
                case (al_truthy(xa_air_w13b_ends_with_p(Nm, "_rmv")) orelse
                    al_truthy(xa_air_w13b_ends_with_p(Nm, "_rmv6"))) of
                    true -> al_put(Acc, Nm, true);
                    false -> Acc
                end
            )
    end.

%% Map every `_rmv` worker and its dual-entry owner name (and lowercased spelling) to its worker name in `acc`.
% local
xa_air_m4b_rmv_owner_map(Keys, Sigs, RmvW, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            K = al_car(Keys),
            W = xa_air_l_dual_target(xa_sb_get_val(K, Sigs)),
            case (is_list(W) andalso maps:is_key(W, RmvW)) of
                true ->
                    xa_air_m4b_rmv_owner_map(
                        al_cdr(Keys),
                        Sigs,
                        RmvW,
                        al_put(al_put(al_put(al_put(Acc, K, W), string:lowercase(K), W), W, W), string:lowercase(W), W)
                    );
                false -> xa_air_m4b_rmv_owner_map(al_cdr(Keys), Sigs, RmvW, Acc)
            end
    end.

%% Collect every worker name in `omap` referenced by any symbol in S-expression worklist `stk`.
% local
xa_air_m4b_sexp_hit_omap(Stk, Omap, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> S = al_str(X),
                W0 = maps:get(S, Omap, nil),
                W = case (W0 =:= nil orelse W0 =:= []) of
                    true -> maps:get(string:lowercase(S), Omap, nil);
                    false -> W0
                end,
                xa_air_m4b_sexp_hit_omap(
                    Rem,
                    Omap,
                    case (W =:= nil orelse W =:= []) of
                        true -> Acc;
                        false -> al_put(Acc, W, true)
                    end
                );
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_air_m4b_sexp_hit_omap([al_car(X) | al_cons(al_cdr(X), Rem)], Omap, Acc);
                    false -> xa_air_m4b_sexp_hit_omap(Rem, Omap, Acc)
                end
            end
    end.

%% True when S-expression worklist `stk` contains any symbol present in `omap`.
% local
xa_air_m4b_sexp_any_omap_p(Stk, Omap) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> S = al_str(X),
                case (maps:is_key(S, Omap) orelse maps:is_key(string:lowercase(S), Omap)) of
                    true -> true;
                    false -> xa_air_m4b_sexp_any_omap_p(Rem, Omap)
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_air_m4b_sexp_any_omap_p([al_car(X) | al_cons(al_cdr(X), Rem)], Omap);
                    false -> xa_air_m4b_sexp_any_omap_p(Rem, Omap)
                end
            end
    end.

%% Partition `defs` into `(rmv-defs . rest-defs)`: any def naming or mentioning an `_rmv` worker/owner joins `rmv-defs`.
% local
xa_air_m4b_split_rmv_defs(Defs, Omap, RAcc, OAcc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_cons(lists:reverse(RAcc), lists:reverse(OAcc));
        false ->
            D = al_car(Defs),
            Nm = al_nth(0, D),
            Hit = case maps:is_key(Nm, Omap) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case maps:is_key(string:lowercase(Nm), Omap) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xa_air_m4b_sexp_any_omap_p([al_nth(4, D)], Omap)
                    end
            end,
            xa_air_m4b_split_rmv_defs(
                al_cdr(Defs),
                Omap,
                case al_truthy(Hit) of
                    true -> al_cons(D, RAcc);
                    false -> RAcc
                end,
                case al_truthy(Hit) of
                    true -> OAcc;
                    false -> al_cons(D, OAcc)
                end
            )
    end.

%% Collect any `_rmv` worker names mentioned by `top-defs` into `acc` (excluded from chunk-0 `_rmv` promotion).
% local
xa_air_m4b_top_rmv_excl(TopDefs, Omap, Acc) ->
    case (TopDefs =:= nil orelse TopDefs =:= []) of
        true -> Acc;
        false ->
            xa_air_m4b_top_rmv_excl(
                al_cdr(TopDefs),
                Omap,
                xa_air_m4b_sexp_hit_omap([al_nth(4, al_car(TopDefs))], Omap, Acc)
            )
    end.

%% Collect `_rmv` / `_rmv6` worker names present in `omap` and not excluded by `rmv-excl` (safe to promote in chunk 0).
% local
xa_air_m4b_rmv_allow_set(Keys, Omap, RmvExcl, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            W = maps:get(al_car(Keys), Omap, nil),
            xa_air_m4b_rmv_allow_set(
                al_cdr(Keys),
                Omap,
                RmvExcl,
                case (is_list(W) andalso (not maps:is_key(W, RmvExcl))) of
                    true -> al_put(Acc, W, true);
                    false -> Acc
                end
            )
    end.

%% Prepare `-O1` parallel fused-chunk metadata on the parent: lower only tiny trap-free leaf defs (with `base-did = 0`)
%% and co-locate any `_rmv` workers with all of their referencing defs in chunk 0.
%% Returns `(list u-chunks has-rmv-chunk o1-leaves o1-micro leaf-data rmv-allow)`.
xa_air_m4b_o1_par_prep(Cmod0, FnSigs, Defs, TopDefs, TopFn, PureClo, Nchunks) ->
    Plan0 = xa_air_m4b_o1_inline_plan(Cmod0),
    Plan = case (al_len(Plan0) =:= 0) of
        true -> Plan0;
        false -> xa_air_m4b_inline_plan_duals(maps:keys(Plan0), FnSigs, Plan0)
    end,
    Ldefs = case (al_len(Plan) =:= 0) of
        true -> nil;
        false -> xa_air_m4b_filter_defs(Defs, Plan, nil)
    end,
    Lres = case (Ldefs =:= nil orelse Ldefs =:= []) of
        true -> [#{}, #{}, nil];
        false ->
            Lr = xa_air_l_lower_defs_loop(
                Ldefs,
                xa_air_l_st_set_opts(xa_air_l_mk_st(FnSigs, #{}, nil, 0), PureClo, nil, nil, TopFn),
                nil
            ),
            case al_truthy(xa_air_err_p(Lr)) of
                true -> [#{}, #{}, nil];
                false ->
                    Lfns = al_car(al_cdr(Lr)),
                    Ldata = al_cdr(al_cdr(Lr)),
                    Ldk = xa_air_opt_h_inline_build_data_kinds(Ldata, #{}),
                    C0 = xa_air_m4b_inline_air_candidates(Lfns, Plan, FnSigs, Ldk, xa_air_l_build_fn_map(Lfns, #{}), #{}),
                    Cp = case (al_len(C0) =:= 0) of
                        true -> al_cons(#{}, #{});
                        false -> xa_air_m4b_o1_leaf_cands(maps:keys(C0), C0, Plan, #{}, #{})
                    end,
                    [
                        al_car(Cp),
                        al_cdr(Cp),
                        case (al_len(al_car(Cp)) =:= 0) of
                            true -> nil;
                            false -> Ldata
                        end
                    ]
            end
    end,
    RmvW = xa_air_m4b_rmv_def_workers(Defs, #{}),
    Omap = case (al_len(RmvW) =:= 0) of
        true -> #{};
        false -> xa_air_m4b_rmv_owner_map(maps:keys(FnSigs), FnSigs, RmvW, #{})
    end,
    RmvExcl = case (al_len(Omap) =:= 0) of
        true -> #{};
        false -> xa_air_m4b_top_rmv_excl(TopDefs, Omap, #{})
    end,
    RmvAllow = case (al_len(Omap) =:= 0) of
        true -> #{};
        false -> xa_air_m4b_rmv_allow_set(maps:keys(Omap), Omap, RmvExcl, #{})
    end,
    Sp = case (al_len(RmvAllow) =:= 0) of
        true -> nil;
        false -> xa_air_m4b_split_rmv_defs(Defs, Omap, nil, nil)
    end,
    UseRc = ((not (Sp =:= nil orelse Sp =:= [])) andalso
        (not al_null(al_car(Sp))) andalso
        (xa_list_len(al_car(Sp)) =< 128)),
    Chunks = case al_truthy(UseRc) of
        true ->
            Rc = case al_null(al_cdr(Sp)) of
                true -> nil;
                false ->
                    xa_air_lpt_partition(
                        xa_air_weight_defs_loop(al_cdr(Sp), nil),
                        case (Nchunks > 1) of
                            true -> al_wrap((Nchunks - 1));
                            false -> 1
                        end
                    )
            end,
            al_cons(al_car(Sp), Rc);
        false -> xa_air_lpt_partition(xa_air_weight_defs_loop(Defs, nil), Nchunks)
    end,
    [Chunks, UseRc, al_nth(0, Lres), al_nth(1, Lres), al_nth(2, Lres), RmvAllow].

%% Run per-chunk `-O1` bounded trap-free tiny leaf inlining and (on chunk 0) closed-world `_rmv` unboxing in parallel.
xa_air_m4b_o1_chunk_opt(Hfuncs, O1Ctx, DataKinds) ->
    Leaves = al_nth(0, O1Ctx),
    Micro = al_nth(1, O1Ctx),
    RmvP = al_nth(3, O1Ctx),
    RmvAllow = al_nth(4, O1Ctx),
    H1 = case (al_len(Leaves) =:= 0) of
        true -> Hfuncs;
        false ->
            Room = al_wrap(al_div(al_wrap((15 * al_wrap((xa_air_m4b_fns_insts(Hfuncs, 0) + 200)))), 1000)),
            P1 = xa_air_m4b_thin_pass(
                Hfuncs,
                Leaves,
                xa_air_m4b_name_set(maps:keys(Leaves), #{}),
                true,
                Room,
                nil,
                nil
            ),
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
                true -> xa_air_m4b_f64_clean_changed(Hfuncs, al_nth(0, P2), DataKinds, nil);
                false -> Hfuncs
            end
    end,
    case al_truthy(RmvP) of
        true -> xa_air_m4b_o1_unbox_rmv_fns_allow(H1, DataKinds, RmvAllow);
        false -> H1
    end.

%% True when `lbl` is an unseen `"rt_clo_*"` candidate string (zero `bclo-tbl` lookup inside parallel workers).
% local
xa_air_m4b_raw_bclo_p(Lbl, Seen) ->
    case (al_len(Lbl) >= 7) of
        true ->
            case (al_at(Lbl, 0) =:= 114) of
                true ->
                    case al_truthy(string_eq_at(Lbl, 0, "rt_clo_")) of
                        true ->
                            (not al_truthy(xa_sb_has_p(Lbl, Seen)));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Iteratively collect unseen `"rt_clo_*"` candidate strings from S-expression worklist `xs`/`stk` without `bclo-tbl`.
% local
xa_air_m4b_scan_list_raw_bclos(Xs, Stk, Seen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> case (Stk =:= nil orelse Stk =:= []) of
            true -> al_cons(Seen, Acc);
            false -> xa_air_m4b_scan_list_raw_bclos(al_car(Stk), al_cdr(Stk), Seen, Acc)
        end;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> Hd = al_car(Xs),
            Tl = al_cdr(Xs),
            case (is_list(Hd) andalso Hd =/= []) of
                true -> H1 = al_car(Hd),
                H2 = al_cdr(Hd),
                case ((is_list(H2) andalso H2 =/= []) andalso
                    al_null(al_cdr(H2)) andalso
                    is_atom(H1) andalso
                    al_truthy(xa_air_rt_air_tag_sym_p(H1))) of
                    true ->
                        V = al_car(H2),
                        case is_list(V) of
                            true -> case al_truthy(xa_air_m4b_raw_bclo_p(V, Seen)) of
                                true -> xa_air_m4b_scan_list_raw_bclos(Tl, Stk, xa_sb_put(V, true, Seen), al_cons(V, Acc));
                                false -> xa_air_m4b_scan_list_raw_bclos(Tl, Stk, Seen, Acc)
                            end;
                            false -> case (is_number(V) orelse (V =:= nil orelse V =:= []) orelse is_float(V)) of
                                true -> xa_air_m4b_scan_list_raw_bclos(Tl, Stk, Seen, Acc);
                                false -> xa_air_m4b_scan_list_raw_bclos(
                                    H2,
                                    case (Tl =:= nil orelse Tl =:= []) of
                                        true -> Stk;
                                        false -> al_cons(Tl, Stk)
                                    end,
                                    Seen,
                                    Acc
                                )
                            end
                        end;
                    false ->
                        xa_air_m4b_scan_list_raw_bclos(
                            Hd,
                            case (Tl =:= nil orelse Tl =:= []) of
                                true -> Stk;
                                false -> al_cons(Tl, Stk)
                            end,
                            Seen,
                            Acc
                        )
                end;
                false -> case is_list(Hd) of
                    true -> case al_truthy(xa_air_m4b_raw_bclo_p(Hd, Seen)) of
                        true -> xa_air_m4b_scan_list_raw_bclos(Tl, Stk, xa_sb_put(Hd, true, Seen), al_cons(Hd, Acc));
                        false -> xa_air_m4b_scan_list_raw_bclos(Tl, Stk, Seen, Acc)
                    end;
                    false -> case is_atom(Hd) of
                        true -> case al_truthy(xa_air_rt_air_tag_sym_p(Hd)) of
                            true -> xa_air_m4b_scan_list_raw_bclos(Tl, Stk, Seen, Acc);
                            false ->
                                S = al_str(Hd),
                                case al_truthy(xa_air_m4b_raw_bclo_p(S, Seen)) of
                                    true -> xa_air_m4b_scan_list_raw_bclos(Tl, Stk, xa_sb_put(S, true, Seen), al_cons(S, Acc));
                                    false -> xa_air_m4b_scan_list_raw_bclos(Tl, Stk, Seen, Acc)
                                end
                        end;
                        false -> case (is_tuple(Hd) andalso element(1, Hd) =:= al_vec) of
                            true -> xa_air_m4b_scan_list_raw_bclos(
                                xa_air_rt_push_vec_elems(Hd, 0, al_len(Hd), nil),
                                case (Tl =:= nil orelse Tl =:= []) of
                                    true -> Stk;
                                    false -> al_cons(Tl, Stk)
                                end,
                                Seen,
                                Acc
                            );
                            false -> xa_air_m4b_scan_list_raw_bclos(Tl, Stk, Seen, Acc)
                        end
                    end
                end
            end;
            false -> case (is_list(Xs) orelse is_atom(Xs) orelse (is_tuple(Xs) andalso element(1, Xs) =:= al_vec)) of
                true -> xa_air_m4b_scan_list_raw_bclos([Xs], Stk, Seen, Acc);
                false -> xa_air_m4b_scan_list_raw_bclos(nil, Stk, Seen, Acc)
            end
        end
    end.

%% Collect unseen `"rt_clo_*"` candidates from block instructions `insts[i..n)` (including `h.clo.new` callees).
% local
xa_air_m4b_collect_insts_raw_bclos(Insts, I, N, Seen, Acc) ->
    case (I >= N) of
        true -> al_cons(Seen, Acc);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Args = xa_air_inst_args(Ins),
            Res1 = case ((al_len(Op) =:= 9) andalso (Op =:= "h.clo.new")) of
                true ->
                    Lbl = xa_air_rt_resolve_clo_lbl(xa_air_v_callee_name(Args)),
                    case (is_list(Lbl) andalso al_truthy(xa_air_m4b_raw_bclo_p(Lbl, Seen))) of
                        true -> xa_air_m4b_scan_list_raw_bclos(Args, nil, xa_sb_put(Lbl, true, Seen), al_cons(Lbl, Acc));
                        false -> xa_air_m4b_scan_list_raw_bclos(Args, nil, Seen, Acc)
                    end;
                false -> xa_air_m4b_scan_list_raw_bclos(Args, nil, Seen, Acc)
            end,
            xa_air_m4b_collect_insts_raw_bclos(Insts, al_wrap((I + 1)), N, al_car(Res1), al_cdr(Res1))
    end.

%% Collect unseen `"rt_clo_*"` candidates across all blocks and terminators `blks[b..nb)` without `bclo-tbl`.
% local
xa_air_m4b_collect_blks_raw_bclos(Blks, B, Nb, Seen, Acc) ->
    case (B >= Nb) of
        true -> al_cons(Seen, Acc);
        false ->
            Blk = xa_air_v_blk_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            R0 = xa_air_m4b_collect_insts_raw_bclos(Insts, 0, xa_air_v_ninsts(Insts), Seen, Acc),
            Tm = xa_air_blk_term(Blk),
            R1 = case (Tm =:= nil orelse Tm =:= []) of
                true -> R0;
                false -> xa_air_m4b_scan_list_raw_bclos(xa_air_term_args(Tm), nil, al_car(R0), al_cdr(R0))
            end,
            xa_air_m4b_collect_blks_raw_bclos(Blks, al_wrap((B + 1)), Nb, al_car(R1), al_cdr(R1))
    end.

%% Dispatch S-expression bclo scanning to raw `"rt_clo_*"` collection when `tbl` is `'raw`, else `xa-air-rt-scan-sexp-bclos`.
xa_air_m4b_scan_sexp_bclos(Stk, Tbl, Seen, Acc) ->
    case (Tbl =:= raw) of
        true -> xa_air_m4b_scan_list_raw_bclos(Stk, nil, Seen, Acc);
        false -> xa_air_rt_scan_sexp_bclos(Stk, Tbl, Seen, Acc)
    end.

%% Dispatch AIR block bclo scanning to raw `"rt_clo_*"` collection when `tbl` is `'raw`, else `xa-air-rt-collect-blks-bclos`.
xa_air_m4b_collect_blks_bclos(Blks, Nb, Tbl, Seen, Acc) ->
    case (Tbl =:= raw) of
        true -> xa_air_m4b_collect_blks_raw_bclos(Blks, 0, Nb, Seen, Acc);
        false -> xa_air_rt_collect_blks_bclos(Blks, 0, Nb, Tbl, Seen, Acc)
    end.

%% Filter worker raw `"rt_clo_*"` candidate list `xs` against parent `bclo-tbl` while preserving order.
xa_air_m4b_filter_bclos(Xs, Tbl, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(Xs),
            xa_air_m4b_filter_bclos(
                al_cdr(Xs),
                Tbl,
                case al_truthy(xa_sb_has_p(X, Tbl)) of
                    true -> al_cons(X, Acc);
                    false -> Acc
                end
            )
    end.

%% Strip trailing `"__pwf"` suffix from a PTW twin function name to match its base function's closed-world key.
xa_air_m4b_base_nm(Nm) ->
    N = al_len(Nm),
    case ((N > 5) andalso al_truthy(string_eq_at(Nm, al_wrap((N - 5)), "__pwf"))) of
        true -> al_sub(Nm, 0, al_wrap((N - 5)));
        false -> Nm
    end.

%% True when `fn` is an eligible non-entry, non-FFI `mod-local` candidate for closed-world KD/`hrel` seeding.
xa_air_m4b_mod_local_ok_p(Fn) ->
    A = xa_air_fn_attrs(Fn),
    case al_truthy(xa_air_v_has_attr_p(A, "mod-local")) of
        true ->
            ((not al_truthy(xa_air_v_has_attr_p(A, "entry"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(A, "ffi-export"))));
        false -> nil
    end.

%% Capture minimal `(nm fn-params b0-params)` metadata for post-wave `hrel` hit validation when `fn` is eligible.
% local
xa_air_m4b_hrel_meta_push(Fn, KdCtx, Meta) ->
    Nm = al_str(xa_air_fn_name(Fn)),
    Bnm = xa_air_m4b_base_nm(Nm),
    Blks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blks) andalso element(1, Blks) =:= al_vec) of
        true -> al_len(Blks);
        false -> 0
    end,
    case ((Nb > 0) andalso
        al_truthy(xa_air_opt_loop_enabled_p(Fn)) andalso
        ((KdCtx =:= nil orelse KdCtx =:= []) orelse
            ((not maps:is_key(Nm, al_car(KdCtx))) andalso (not maps:is_key(Bnm, al_car(KdCtx))))) andalso
        (al_truthy(xa_air_m4b_mod_local_ok_p(Fn)) orelse (not (Nm =:= Bnm)))) of
        true -> al_cons([Nm, xa_air_fn_params(Fn), xa_air_blk_params(al_at(Blks, 0))], Meta);
        false -> Meta
    end.

%% Collect block-index successor list from terminator operands `args` (`blk-ref` and `sw-arm` targets).
% local
xa_air_m4b_term_succs(Args, Blkidx, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false ->
            A = al_car(Args),
            Tg = xa_air_v_op_tag(A),
            Bref = case (Tg =:= 'blk-ref') of
                true -> A;
                false -> case (Tg =:= 'sw-arm') of
                    true -> al_nth(2, A);
                    false -> nil
                end
            end,
            Tid = case ((is_list(Bref) andalso Bref =/= []) andalso (al_car(Bref) =:= 'blk-ref')) of
                true -> maps:get(xa_air_v_op_arg1(Bref), Blkidx, nil);
                false -> nil
            end,
            xa_air_m4b_term_succs(
                al_cdr(Args),
                Blkidx,
                case is_number(Tid) of
                    true -> al_cons(Tid, Acc);
                    false -> Acc
                end
            )
    end.

%% True when any instruction in `insts[i..n)` is `h.case` or references a block (`blk-ref`) via an abnormal edge.
% local
% -spec xa_air_m4b_insts_abn_p(list(), integer(), integer()) -> any().
xa_air_m4b_insts_abn_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            case ((Op =:= "h.case") orelse (Op =:= "h.catch.enter")) of
                true -> true;
                false -> xa_air_m4b_insts_abn_p(Insts, al_wrap((I + 1)), N)
            end
    end.

%% Iterative 3-color DFS over `!i64-vec` `color` (0=white, 1=gray, 2=black) detecting any cycle reachable from block 0.
% local
% !unique: Color: !i64-vec
% -spec xa_air_m4b_dfs_cycle(any(), list(integer()), list(), any()) -> any().
xa_air_m4b_dfs_cycle(Stk, Color, Blocks, Blkidx) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Top = al_car(Stk),
            U = al_car(Top),
            Ss = al_cdr(Top),
            case (Ss =:= nil orelse Ss =:= []) of
                true -> xa_air_m4b_dfs_cycle(al_cdr(Stk), i64_vec_set(Color, U, 2), Blocks, Blkidx);
                false ->
                    V = al_car(Ss),
                    Rem = al_cdr(Ss),
                    Cv = al_at(Color, V),
                    case (Cv =:= 1) of
                        true -> true;
                        false -> case (Cv =:= 2) of
                            true -> xa_air_m4b_dfs_cycle(al_cons(al_cons(U, Rem), al_cdr(Stk)), Color, Blocks, Blkidx);
                            false -> Vblk = al_at(Blocks, V),
                            Viv = xa_air_blk_insts(Vblk),
                            case al_truthy(xa_air_m4b_insts_abn_p(Viv, 0, al_len(Viv))) of
                                true -> true;
                                false ->
                                    Vtm = xa_air_blk_term(Vblk),
                                    Vss = case (Vtm =:= nil orelse Vtm =:= []) of
                                        true -> nil;
                                        false -> xa_air_m4b_term_succs(xa_air_term_args(Vtm), Blkidx, nil)
                                    end,
                                    xa_air_m4b_dfs_cycle(
                                        [al_cons(V, Vss) | al_cons(al_cons(U, Rem), al_cdr(Stk))],
                                        i64_vec_set(Color, V, 1),
                                        Blocks,
                                        Blkidx
                                    )
                            end
                        end
                    end
            end
    end.

%% True when `blocks` contains any reachable cycle or abnormal block-target op (`h.case`/`h.catch.enter`) from block 0.
%% Uses `xa-air-opt-licm-has-retreat-p` first so forward-ordered DAGs return `nil` with zero `!i64-vec` allocations.
% -spec xa_air_m4b_blks_has_cycle_p(list(), any()) -> any().
xa_air_m4b_blks_has_cycle_p(Blocks, Blkidx) ->
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    case ((Nb =< 0) orelse
        (Blkidx =:= nil orelse Blkidx =:= []) orelse
        (not al_truthy(xa_air_opt_licm_has_retreat_p(Blocks, 0, Nb, Blkidx)))) of
        true -> nil;
        false ->
            B0 = al_at(Blocks, 0),
            Iv0 = xa_air_blk_insts(B0),
            case al_truthy(xa_air_m4b_insts_abn_p(Iv0, 0, al_len(Iv0))) of
                true -> true;
                false ->
                    Tm0 = xa_air_blk_term(B0),
                    S0 = case (Tm0 =:= nil orelse Tm0 =:= []) of
                        true -> nil;
                        false -> xa_air_m4b_term_succs(xa_air_term_args(Tm0), Blkidx, nil)
                    end,
                    xa_air_m4b_dfs_cycle(
                        [al_cons(0, S0)],
                        i64_vec_set(al_vec(lists:duplicate(Nb, 0)), 0, 1),
                        Blocks,
                        Blkidx
                    )
            end
    end.

%% Scan instructions `insts[i..n)` setting feature bits: 4=l.sar, 8=l.ult, 16=l.loadx, 32=f64, 64=l.sdiv/udiv, 128=l.load, 256=or/xor/trunc.
% local
% -spec xa_air_m4b_l_op_mask_insts(list(), integer(), integer(), integer()) -> integer().
xa_air_m4b_l_op_mask_insts(Insts, I, N, M) ->
    case ((I >= N) orelse ((M band 508) =:= 508)) of
        true -> M;
        false ->
            Op = al_str(xa_air_inst_op(al_at(Insts, I))),
            Bit = case (Op =:= "l.sar") of
                true -> 4;
                false -> case (Op =:= "l.ult") of
                    true -> 8;
                    false -> case (Op =:= "l.loadx") of
                        true -> 16;
                        false -> case (Op =:= "l.load") of
                            true -> 128;
                            false -> case ((Op =:= "l.or") orelse (Op =:= "l.xor") orelse (Op =:= "l.trunc")) of
                                true -> 256;
                                false -> case ((Op =:= "l.sdiv") orelse (Op =:= "l.udiv")) of
                                    true -> 64;
                                    false -> case ((Op =:= "l.fcmp") orelse
                                        (Op =:= "l.fmin") orelse
                                        (Op =:= "l.fmax") orelse
                                        (Op =:= "l.fsub") orelse
                                        (Op =:= "l.fneg") orelse
                                        (Op =:= "l.fabs") orelse
                                        (Op =:= "l.fadd") orelse
                                        (Op =:= "l.fmul") orelse
                                        (Op =:= "l.fdiv") orelse
                                        (Op =:= "l.fsqrt") orelse
                                        (Op =:= "l.ffloor") orelse
                                        (Op =:= "l.fceil") orelse
                                        (Op =:= "l.ftrunc") orelse
                                        (Op =:= "h.f64.box") orelse
                                        (Op =:= "h.f64.unbox")) of
                                        true -> 32;
                                        false -> 0
                                    end
                                end
                            end
                        end
                    end
                end
            end,
            xa_air_m4b_l_op_mask_insts(Insts, al_wrap((I + 1)), N, (M bor Bit))
    end.

%% Single-pass O(insts) feature bitmask across `blocks[b..nb)` (bit 1=cold/pwf-cold, 2=loop-header, 4..256=opcodes).
% local
% -spec xa_air_m4b_l_scan_mask_loop(list(), integer(), integer(), integer()) -> integer().
xa_air_m4b_l_scan_mask_loop(Blocks, B, Nb, M) ->
    case ((B >= Nb) orelse (M =:= 511)) of
        true -> M;
        false ->
            Blk = al_at(Blocks, B),
            Ba = xa_air_blk_attrs(Blk),
            M1 = case (al_truthy(xa_air_v_has_attr_p(Ba, "cold")) orelse
                al_truthy(xa_air_v_has_attr_p(Ba, "pwf-cold"))) of
                true -> (M bor 1);
                false -> M
            end,
            M2 = case al_truthy(xa_air_v_has_attr_p(Ba, "loop-header")) of
                true -> (M1 bor 2);
                false -> M1
            end,
            Iv = xa_air_blk_insts(Blk),
            xa_air_m4b_l_scan_mask_loop(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_m4b_l_op_mask_insts(Iv, 0, al_len(Iv), M2)
            )
    end.

%% Prescanned bit-identical M4b twin of `xa-air-opt-l-fn-pre`: skips provably no-op loop/f64/bswap/str-bypass/O2 passes.
xa_air_m4b_opt_l_fn_pre(Fn0) ->
    F00 = xa_air_opt_l_fn_core(xa_air_wproof_peer_drop(Fn0)),
    B00 = xa_air_fn_blocks(F00),
    Nb0 = case (is_tuple(B00) andalso element(1, B00) =:= al_vec) of
        true -> al_len(B00);
        false -> 0
    end,
    LoopP = xa_air_opt_loop_enabled_p(F00),
    Pm = case (Nb0 >= case al_truthy(LoopP) of
        true -> 12;
        false -> 32
    end) of
        true -> xa_air_m4b_l_scan_mask_loop(B00, 0, Nb0, 0);
        false -> 511
    end,
    case (not al_truthy(LoopP)) of
        true ->
            Fa1 = case ((Pm band 260) =:= 0) of
                true -> F00;
                false -> xa_air_opt_l_bswap_fn(F00)
            end,
            Fa2 = xa_air_opt_l_unswitch_fn(Fa1),
            F0a = case ((Fa2 =:= F00) andalso ((Pm band 32) =:= 0)) of
                true -> Fa2;
                false -> xa_air_opt_l_fminmax_fn(Fa2)
            end,
            Cyc = xa_air_m4b_blks_has_cycle_p(xa_air_fn_blocks(F0a), xa_air_fn_blkidx(F0a)),
            F1 = case al_truthy(Cyc) of
                true -> xa_air_opt_licm_fn(xa_air_opt_licm_vsum_fn(F0a));
                false -> F0a
            end,
            Caps1 = xa_air_fn_caps(F1),
            F2 = case ((not (F1 =:= F0a)) andalso
                is_number(Caps1) andalso
                (not ((Caps1 band 512) =:= 0)) andalso
                (not (al_len(xa_air_fn_blocks(F1)) =:= al_len(xa_air_fn_blocks(F0a))))) of
                true -> xa_air_opt_l_fn_core(F1);
                false -> F1
            end,
            F2a = case al_truthy(Cyc) of
                true -> xa_air_opt_l_hoist_imm64_fn(xa_air_opt_l_unroll_scan_fn(F2));
                false -> F2
            end,
            xa_air_opt_l_cse_imm64_fn(F2a);
        false ->
            Fa1_1 = case ((Pm band 260) =:= 0) of
                true -> F00;
                false -> xa_air_opt_l_bswap_fn(F00)
            end,
            Fa2_1 = xa_air_opt_licm_sink_fn(Fa1_1),
            Fa3 = xa_air_opt_l_unswitch_fn(Fa2_1),
            Fa4 = case ((Fa3 =:= F00) andalso (((Pm band 8) =:= 0) orelse ((Pm band 128) =:= 0))) of
                true -> Fa3;
                false -> xa_air_opt_l_str_bypass_fn(Fa3)
            end,
            Fa5 = case ((Fa4 =:= F00) andalso ((Pm band 32) =:= 0)) of
                true -> Fa4;
                false -> xa_air_opt_l_fminmax_fn(Fa4)
            end,
            F0 = xa_air_opt_l_alg_fold_fn(xa_air_opt_l_ifconv_fn(Fa5)),
            Cyc_1 = xa_air_m4b_blks_has_cycle_p(xa_air_fn_blocks(F0), xa_air_fn_blkidx(F0)),
            F1_1 = case al_truthy(Cyc_1) of
                true -> xa_air_opt_licm_fn(xa_air_opt_licm_vsum_fn(F0));
                false -> F0
            end,
            Caps1_1 = xa_air_fn_caps(F1_1),
            F2_1 = case ((not (F1_1 =:= F0)) andalso
                is_number(Caps1_1) andalso
                (not ((Caps1_1 band 512) =:= 0)) andalso
                (not (al_len(xa_air_fn_blocks(F1_1)) =:= al_len(xa_air_fn_blocks(F0))))) of
                true -> xa_air_opt_l_fn_core(F1_1);
                false -> F1_1
            end,
            case al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(F2_1), "opt-size")) of
                true -> xa_air_opt_l_o2_post_pre(
                    xa_air_opt_l_cse_imm64_fn(
                        case al_truthy(Cyc_1) of
                            true -> xa_air_opt_l_hoist_imm64_fn(xa_air_opt_l_o2_pre(F2_1));
                            false -> xa_air_opt_l_o2_pre(F2_1)
                        end
                    )
                );
                false -> case al_truthy(Cyc_1) of
                    true -> xa_air_opt_l_o2_post_pre(xa_air_opt_l_cse_imm64_fn(xa_air_opt_l_hoist_imm64_fn(xa_air_opt_bw_fn(xa_air_opt_loop_fn(xa_air_opt_l_o2_pre(xa_air_opt_l_unroll_scan_fn(F2_1)))))));
                    false -> F2p = case ((F2_1 =:= F00) andalso ((Pm band 40) =:= 0)) of
                        true -> F2_1;
                        false -> xa_air_opt_l_o2_pre(F2_1)
                    end,
                    F2b = case ((F2p =:= F00) andalso ((Pm band 8) =:= 0)) of
                        true -> F2p;
                        false -> xa_air_opt_bw_fn(F2p)
                    end,
                    xa_air_opt_l_o2_post_pre(xa_air_opt_l_cse_imm64_fn(F2b))
                end
            end
    end.

%% Prescanned bit-identical M4b twin of `xa-air-opt-l-fn-post-ro`: skips provably no-op DAG `uiv2` rollback loops
%% (`c-base == 0`), `-O1`-only skips, and idempotent `r1-sar3` / `r1-sink-br` re-runs.
xa_air_m4b_opt_l_fn_post_ro(Fn, RoFns) ->
    Nm = al_str(xa_air_fn_name(Fn)),
    Bnm = xa_air_m4b_base_nm(Nm),
    case (not (Nm =:= Bnm)) of
        true -> xa_air_opt_l_fn_post_ro(Fn, RoFns);
        false ->
            LoopP = xa_air_opt_loop_enabled_p(Fn),
            Blks = xa_air_fn_blocks(Fn),
            Nb = case (is_tuple(Blks) andalso element(1, Blks) =:= al_vec) of
                true -> al_len(Blks);
                false -> 0
            end,
            ProbeP = case (Nb >= 4) of true -> xa_air_pwf_any_probe_p(Blks, 0, Nb); false -> nil end,
            Cyc = case (al_truthy(LoopP) andalso (not al_truthy(ProbeP))) of
                true -> xa_air_m4b_blks_has_cycle_p(Blks, xa_air_fn_blkidx(Fn));
                false -> true
            end,
            Q0 = case al_truthy(ProbeP) of
                true -> xa_air_opt_pwf_fn_ro(Fn, RoFns);
                false -> Fn
            end,
            Q1a = case (not al_truthy(LoopP)) of
                true -> Q0;
                false -> case (al_truthy(ProbeP) orelse al_truthy(Cyc)) of
                    true -> xa_air_opt_l_shl_factor_fn(Q0);
                    false -> Fb0 = xa_air_opt_l_shl_factor_core(Q0),
                    Fb1 = xa_air_opt_l_cold_sink_fn(Fb0),
                    case ((Fb0 =:= Q0) andalso (Fb1 =:= Fb0)) of
                        true -> Fb1;
                        false -> xa_air_opt_l_shl_factor_core(Fb1)
                    end
                end
            end,
            Q1 = case ((not al_truthy(LoopP)) orelse (Q1a =:= Q0)) of
                true -> Q1a;
                false -> xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_idx_disp_fn(xa_air_opt_l_ovf_cse_fn(Q1a)))
            end,
            case (not al_truthy(LoopP)) of
                true ->
                    Q5 = xa_air_opt_br_select_fn(xa_air_opt_sb_batch_fn(Q1)),
                    case al_null(xa_air_wproof_calls_of(Q5)) of
                        true -> Q5;
                        false -> xa_air_wproof_l_check(Q5)
                    end;
                false ->
                    Q6 = xa_air_opt_r1_dedup_phi_fn(xa_air_opt_br_select_fn(xa_air_opt_sb_batch_fn(xa_air_opt_lv_id_tramp_fn(Q1)))),
                    Qblks = xa_air_fn_blocks(Q6),
                    Qnb = al_len(Qblks),
                    Qm = case (Qnb >= 16) of
                        true -> xa_air_m4b_l_scan_mask_loop(Qblks, 0, Qnb, 0);
                        false -> 511
                    end,
                    Q7 = xa_air_opt_r1_sar3_fn(Q6),
                    S3f1 = (Q7 =:= Q6),
                    Q8 = case ((Qm band 2) =:= 0) of
                        true -> Q7;
                        false -> xa_air_opt_r1_unbox_lh_fn(Q7)
                    end,
                    Q9 = case ((Q8 =:= Q7) andalso (((Qm band 4) =:= 0) orelse ((Qm band 8) =:= 0))) of
                        true -> Q8;
                        false -> xa_air_opt_r1_ult_add_fn(Q8)
                    end,
                    Skip10 = case al_truthy(S3f1) of true -> ((Q8 =:= Q7) andalso (Q9 =:= Q8)); false -> nil end,
                    Q10 = case al_truthy(Skip10) of
                        true -> Q9;
                        false -> xa_air_opt_r1_sar3_fn(Q9)
                    end,
                    S3f2 = case al_truthy(Skip10) of
                        true -> true;
                        false -> (Q10 =:= Q9)
                    end,
                    Q11 = case ((Q10 =:= Q6) andalso ((Qm band 8) =:= 0)) of
                        true -> Q10;
                        false -> xa_air_opt_r1_bce_win_fn(Q10)
                    end,
                    Q12 = case ((Q11 =:= Q6) andalso ((Qm band 4) =:= 0)) of
                        true -> Q11;
                        false -> xa_air_opt_r1_untag_use_fn(Q11)
                    end,
                    Q13 = case (al_truthy(S3f2) andalso (Q11 =:= Q10) andalso (Q12 =:= Q11)) of
                        true -> Q12;
                        false -> xa_air_opt_r1_sar3_fn(Q12)
                    end,
                    Q14 = xa_air_opt_r2_post_dom_fn(Q13),
                    Q15 = xa_air_opt_r1_sink_br_fn(Q14),
                    Q16 = case ((Q15 =:= Q6) andalso ((Qm band 16) =:= 0)) of
                        true -> Q15;
                        false -> xa_air_opt_r1_load2_win_fn(Q15)
                    end,
                    Q17 = case ((Q15 =:= Q14) andalso (Q16 =:= Q15)) of
                        true -> Q16;
                        false -> xa_air_opt_r1_sink_br_fn(Q16)
                    end,
                    Q18 = xa_air_opt_r1_sink_cold_fn(Q17),
                    case al_null(xa_air_wproof_calls_of(Q18)) of
                        true -> Q18;
                        false -> xa_air_wproof_l_check(Q18)
                    end
            end
    end.

%% Prescanned bit-identical M4b twin of `xa-air-opt-l-fn`.
xa_air_m4b_opt_l_fn(Fn0) ->
    xa_air_m4b_opt_l_fn_post_ro(xa_air_m4b_opt_l_fn_pre(Fn0), nil).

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

al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};
al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

