% [Alien pure view (erlang) | 163 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_a64_blk_has_fp_get_p/3, xa_be_a64_fn_has_jtbl_or_fp_p/5, xa_be_a64_ins_fp_below_p/2, xa_be_a64_ir_uses_fp_below_p/2, xa_be_a64_patch_prologue_sub_sp/5, xa_be_a64_trim_frame/2, xa_be_a64_call_use_put/3, xa_be_a64_count_gpr_args_fast/3, xa_be_a64_args_gpr_mask/2, xa_be_a64_scan_blk_all/10, xa_be_a64_scan_fn_all/11, xa_be_a64_dss_scan/5, xa_be_a64_dss_any_dead_p/2, xa_be_a64_dss_filter/5, xa_be_a64_dead_slot_stores/4, xa_be_a64_rcs_build_saved/4, xa_be_a64_rcs_known_op_p/1, xa_be_a64_rcs_check/3, xa_be_a64_rcs_mask_sr/3, xa_be_a64_rcs_split_blks_ex/12, xa_be_a64_rcs_split_blks/11, xa_be_a64_rcs_blk_live_out/8, xa_be_a64_rcs_live_sweep/6, xa_be_a64_rcs_live_solve/6, xa_be_a64_rcs_ban_entry_live/3, xa_be_a64_rcs_upd_interf/7, xa_be_a64_rcs_interf_blk/5, xa_be_a64_rcs_interf_blks/7, xa_be_a64_rcs_pick_free/2, xa_be_a64_rcs_assign/5, xa_be_a64_rcs_r/2, xa_be_a64_rcs_subst_ins/2, xa_be_a64_rcs_rewrite/4, xa_be_a64_rcs_uses_fp_sp_lr_p/1, xa_be_a64_rcs_skip_subsp/1, xa_be_a64_rcs_can_strip_frame_p/2, xa_be_a64_rcs_strip_frame/3, xa_be_a64_tc_ovf_leaf_fwd/1, xa_be_a64_strip_sv_nomv/2, xa_air_fn_no_sv_clear_p/1, xa_be_x64_strip_sv_nomv/2, xa_air_ipa_mark_sv_nomv/1, xa_be_a64_remap_callee_saved_ex/6, xa_be_a64_remap_callee_saved/5, xa_be_a64_sw_nil_quad_p/1, xa_be_a64_sw_x16_pro_store_p/1, xa_be_a64_sw_take_nil_quads/2, xa_be_a64_sw_split_pro/8, xa_be_a64_sw_pure_info/1, xa_be_a64_sw_in_fn_lbl_p/1, xa_be_a64_sw_br_info/1, xa_be_a64_sw_map_src/3, xa_be_a64_sw_subst_r6/4, xa_be_a64_sw_cs_reads_ok_r6/4, xa_be_a64_sw_cs_reads_ok_p/3, xa_be_a64_sw_pick_ren/2, xa_be_a64_sw_ren_restores/3, xa_be_a64_sw_prefix_cands/8, xa_be_a64_sw_parse_epi/5, xa_be_a64_sw_collect_epi_lbls/2, xa_be_a64_sw_parse_exit_body/4, xa_be_a64_sw_scratch_dead_bl_p/3, xa_be_a64_sw_lbl_scratch_dead_p/3, xa_be_a64_sw_parse_split_exit/5, xa_be_a64_sw_collect_all_exits/3, xa_be_a64_sw_parse_exit2/7, xa_be_a64_sw_collect_exit2s/4, xa_be_a64_sw_parse_inv_split/7, xa_be_a64_sw_scan_exits/12, xa_be_a64_sw_srcs_unclob_r6/5, xa_be_a64_sw_ren_tr_mask/3, xa_be_a64_sw_exit_ren_restores/4, xa_be_a64_sw_ren_del_dst/3, xa_be_a64_sw_subst_body_r6/7, xa_be_a64_sw_subst_body_ex/6, xa_be_a64_sw_subst_exit_body/5, xa_be_a64_sw_cs_srcs_unclob_p/4, xa_be_a64_sw_build_direct_stub/5, xa_be_a64_sw_build_flat_steps/5, xa_be_a64_sw_build_steps/5, xa_be_a64_sw_build_stub_r6/6, xa_be_a64_sw_build_stub/5, xa_be_a64_sw_scratch_dead_p/3, xa_be_a64_sw_scan_prefix_r6/15, xa_be_a64_sw_emit_flat_steps/4, xa_be_a64_sw_emit_steps/6, xa_be_a64_sw_retarget_br/2, xa_be_a64_neon_w256_fn/1, xa_be_a64_neon_f32_quiet_fn/1]).

%% Emit prologue, entry parameter setup, and lowered hot+cold blocks into one AArch64 IR list.
xa_be_a64_blk_has_fp_get_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            Op = xa_air_inst_op(xa_air_v_inst_at(Insts, I)),
            ((Op =:= 'l.fp.get') orelse (Op =:= "l.fp.get"))
        end) of
            true -> true;
            false -> xa_be_a64_blk_has_fp_get_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% Scan all blocks of a function to report `(has-switch-p . has-fp-get-p)`.
xa_be_a64_fn_has_jtbl_or_fp_p(Blks, I, N, HasSw, HasFp) ->
    case (I >= N) of
        true -> al_cons(HasSw, HasFp);
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Tm = xa_air_blk_term(Blk),
            Sw1 = case HasSw of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((not (Tm =:= nil orelse Tm =:= [])) andalso
                        (xa_be_a64_op_str(xa_air_term_op(Tm)) =:= "switch"))
            end,
            Insts = xa_air_blk_insts(Blk),
            Fp1 = case HasFp of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_be_a64_blk_has_fp_get_p(Insts, 0, xa_air_v_ninsts(Insts))
            end,
            xa_be_a64_fn_has_jtbl_or_fp_p(Blks, al_wrap((I + 1)), N, Sw1, Fp1)
    end.

%% Check whether an AArch64 IR instruction accesses frame-pointer (`x29`) offsets below `limit` (or computes dynamic `x29` offsets).
xa_be_a64_ins_fp_below_p(Ins, Limit) ->
    case (not (is_list(Ins) andalso Ins =/= [])) of
        true -> nil;
        false ->
            Op = al_car(Ins),
            case ((Op =:= 'ldur-x') orelse
                (Op =:= 'stur-x') orelse
                (Op =:= 'ldur-w') orelse
                (Op =:= 'stur-w') orelse
                (Op =:= 'ldursw-x') orelse
                (Op =:= 'ldur-h') orelse
                (Op =:= 'stur-h') orelse
                (Op =:= 'ldursh-x') orelse
                (Op =:= 'ldur-b') orelse
                (Op =:= 'stur-b') orelse
                (Op =:= 'ldursb-x') orelse
                (Op =:= 'ldur-d') orelse
                (Op =:= 'stur-d') orelse
                (Op =:= 'ldur-s') orelse
                (Op =:= 'stur-s') orelse
                (Op =:= 'ldur-q') orelse
                (Op =:= 'stur-q')) of
                true -> case (al_nth(2, Ins) =:= 29) of
                    true ->
                        case al_truthy(xa_be_a64_chk_fx_p(al_nth(3, Ins))) of
                            true ->
                                (al_nth(3, Ins) < Limit);
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case ((Op =:= 'stp-off') orelse
                    (Op =:= 'ldp-off') orelse
                    (Op =:= 'stp-d-off') orelse
                    (Op =:= 'ldp-d-off')) of
                    true -> case (al_nth(3, Ins) =:= 29) of
                        true ->
                            case al_truthy(xa_be_a64_chk_fx_p(al_nth(4, Ins))) of
                                true ->
                                    (al_wrap((al_nth(4, Ins) * 8)) < Limit);
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case ((Op =:= 'stp-q-off') orelse (Op =:= 'ldp-q-off')) of
                        true -> case (al_nth(3, Ins) =:= 29) of
                            true ->
                                case al_truthy(xa_be_a64_chk_fx_p(al_nth(4, Ins))) of
                                    true ->
                                        (al_wrap((al_nth(4, Ins) * 16)) < Limit);
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case (Op =:= 'sub-i') of
                            true -> case (al_nth(2, Ins) =:= 29) of
                                true ->
                                    case al_truthy(xa_be_a64_chk_fx_p(al_nth(3, Ins))) of
                                        true ->
                                            (al_wrap((0 - al_nth(3, Ins))) < Limit);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                            false -> case (Op =:= 'sub-i12') of
                                true -> (al_nth(2, Ins) =:= 29);
                                false -> case ((Op =:= 'sub-r') orelse
                                    (Op =:= 'add-r') orelse
                                    (Op =:= 'add-r-lsl') orelse
                                    (Op =:= 'add-r-lsr') orelse
                                    (Op =:= 'add-r-asr') orelse
                                    (Op =:= 'sub-r-lsl') orelse
                                    (Op =:= 'sub-r-lsr') orelse
                                    (Op =:= 'sub-r-asr') orelse
                                    (Op =:= 'ldr-rx') orelse
                                    (Op =:= 'ldr-rw') orelse
                                    (Op =:= 'ldrsw-rx') orelse
                                    (Op =:= 'ldr-rh') orelse
                                    (Op =:= 'ldrsh-rx') orelse
                                    (Op =:= 'ldr-rb') orelse
                                    (Op =:= 'ldrsb-rx') orelse
                                    (Op =:= 'str-rx') orelse
                                    (Op =:= 'str-rw') orelse
                                    (Op =:= 'str-rh') orelse
                                    (Op =:= 'str-rb') orelse
                                    (Op =:= 'ldr-rd') orelse
                                    (Op =:= 'ldr-rs') orelse
                                    (Op =:= 'ldr-rq') orelse
                                    (Op =:= 'str-rd') orelse
                                    (Op =:= 'str-rs') orelse
                                    (Op =:= 'str-rq')) of
                                    true -> ((al_nth(2, Ins) =:= 29) orelse (al_nth(3, Ins) =:= 29));
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Return true if any instruction in an AArch64 IR list accesses frame-pointer (`x29`) offsets below `limit`.
xa_be_a64_ir_uses_fp_below_p(Ir, Limit) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_a64_ins_fp_below_p(al_car(Ir), Limit)) of
            true -> true;
            false -> xa_be_a64_ir_uses_fp_below_p(al_cdr(Ir), Limit)
        end
    end.

%% Rewrite (or drop when 0) the prologue `sub sp, sp, old-tot` instruction before the first body block label.
xa_be_a64_patch_prologue_sub_sp(Xs, OldTot, NewTot, SeenFp, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (al_truthy(SeenFp) andalso
                (Op =:= 'sub-i') andalso
                (al_nth(1, Ins) =:= 31) andalso
                (al_nth(2, Ins) =:= 31) andalso
                (al_nth(3, Ins) =:= OldTot)) of
                true -> case (NewTot > 0) of
                    true -> xa_rev_prepend(Acc, al_cons(['sub-i', 31, 31, NewTot], al_cdr(Xs)));
                    false -> xa_rev_prepend(Acc, al_cdr(Xs))
                end;
                false -> case (al_truthy(SeenFp) andalso (Op =:= lbl)) of
                    true -> xa_rev_prepend(Acc, Xs);
                    false -> xa_be_a64_patch_prologue_sub_sp(
                        al_cdr(Xs),
                        OldTot,
                        NewTot,
                        case SeenFp of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                ((Op =:= 'mov-rr') andalso (al_nth(1, Ins) =:= 29) andalso (al_nth(2, Ins) =:= 31))
                        end,
                        al_cons(Ins, Acc)
                    )
                end
            end
    end.

%% Shrink a framed function's prologue `sub sp` when scratch slots below `pos-after-prof` were never referenced.
xa_be_a64_trim_frame(IrList, Fr) ->
    PosProf = xa_be_a64_fr_pos_after_prof(Fr),
    OldTot = xa_be_a64_fr_tot_below(Fr),
    case (al_truthy(xa_be_a64_fr_frameless_p(Fr)) orelse
        (xa_be_a64_fr_alloca_base(Fr) < 0) orelse
        (xa_be_a64_fr_tier2_out_bytes(Fr) > 0) orelse
        (PosProf =:= nil orelse PosProf =:= []) orelse
        (OldTot > 4095)) of
        true -> IrList;
        false ->
            NewTot = xa_be_a64_align_up(PosProf, 16),
            case ((NewTot >= 16) andalso
                (NewTot < OldTot) andalso
                (not al_truthy(xa_be_a64_ir_uses_fp_below_p(IrList, al_wrap((0 - PosProf)))))) of
                true -> xa_be_a64_patch_prologue_sub_sp(IrList, OldTot, NewTot, nil, nil);
                false -> IrList
            end
    end.

%% Merge a callee's 8-bit GPR argument mask into `call-use-m` via bitwise OR.
xa_be_a64_call_use_put(Cm, Lbl, Mask) ->
    Old = maps:get(Lbl, Cm, nil),
    al_put(Cm, Lbl, case (Old =:= nil orelse Old =:= []) of
    true -> Mask;
    false -> (Old bor Mask)
end).

%% Fast GPR argument counter avoiding `norm-rep`/`rep-kind` on common `"val"`/`"i64"`/`"ptr"` operands.
xa_be_a64_count_gpr_args_fast(Args, G, Valtbl) ->
    case ((Args =:= nil orelse Args =:= []) orelse (G >= 8)) of
        true -> G;
        false ->
            Oty = xa_air_v_op_type(al_car(Args), Valtbl),
            case ((Oty =:= nil orelse Oty =:= []) orelse
                (Oty =:= "val") orelse
                (Oty =:= "i64") orelse
                (Oty =:= "ptr") orelse
                (not al_truthy(xa_be_a64_rep_fp_simd_p(xa_air_ra_norm_rep(Oty))))) of
                true -> xa_be_a64_count_gpr_args_fast(al_cdr(Args), al_wrap((G + 1)), Valtbl);
                false -> xa_be_a64_count_gpr_args_fast(al_cdr(Args), G, Valtbl)
            end
    end.

%% Compute the 8-bit GPR argument register mask `((1 << min(g, 8)) - 1)` for a call's argument operands.
xa_be_a64_args_gpr_mask(Args, Valtbl) ->
    al_wrap((al_wrap((1 bsl (xa_be_a64_count_gpr_args_fast(Args, 0, Valtbl) band 63))) - 1)).

%% Single-pass per-block scanner collecting vreg use counts, frame staging/call/fp flags, and exact callee GPR masks.
xa_be_a64_scan_blk_all(Insts, I, N, Valtbl, FnLblMap, Mx, Hc, Hfp, Umap, Cmap) ->
    case (I >= N) of
        true -> [Mx, Hc, Hfp, Umap, Cmap];
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Args = xa_air_inst_args(Ins),
            Umap1 = xa_be_a64_count_ops_wl(Args, Umap),
            Op = xa_be_a64_op_str(xa_air_inst_op(Ins)),
            C0 = case (al_len(Op) > 0) of
                true -> al_at(Op, 0);
                false -> 0
            end,
            case (C0 =:= 108) of
                true -> C2 = case (al_len(Op) > 2) of
                    true -> al_at(Op, 2);
                    false -> 0
                end,
                case ((C2 =:= 97) andalso (Op =:= "l.alloc")) of
                    true -> xa_be_a64_scan_blk_all(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Valtbl,
                        FnLblMap,
                        Mx,
                        true,
                        Hfp,
                        Umap1,
                        xa_be_a64_call_use_put(Cmap, "rt_alloc", 1)
                    );
                    false -> case ((C2 =:= 97) andalso (Op =:= "l.alloc.fill")) of
                        true -> Cm1 = xa_be_a64_call_use_put(xa_be_a64_call_use_put(Cmap, "rt_alloc", 1), "rt_rem_slot", 3),
                        xa_be_a64_scan_blk_all(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Valtbl,
                            FnLblMap,
                            xa_be_a64_max2(Mx, 1),
                            true,
                            Hfp,
                            Umap1,
                            Cm1
                        );
                        false -> case ((C2 =:= 115) andalso (Op =:= "l.store.wb")) of
                            true -> xa_be_a64_scan_blk_all(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Valtbl,
                                FnLblMap,
                                Mx,
                                true,
                                Hfp,
                                Umap1,
                                xa_be_a64_call_use_put(Cmap, "rt_rem_slot", 3)
                            );
                            false -> case ((C2 =:= 109) andalso (Op =:= "l.memset")) of
                                true -> xa_be_a64_scan_blk_all(Insts, al_wrap((I + 1)), N, Valtbl, FnLblMap, Mx, true, Hfp, Umap1, Cmap);
                                false -> case ((C2 =:= 102) andalso (Op =:= "l.fp.get")) of
                                    true -> xa_be_a64_scan_blk_all(Insts, al_wrap((I + 1)), N, Valtbl, FnLblMap, Mx, Hc, true, Umap1, Cmap);
                                    false -> xa_be_a64_scan_blk_all(Insts, al_wrap((I + 1)), N, Valtbl, FnLblMap, Mx, Hc, Hfp, Umap1, Cmap)
                                end
                            end
                        end
                    end
                end;
                false -> case (C0 =:= 99) of
                    true -> case ((Op =:= "call") orelse (Op =:= "call.u")) of
                        true -> Flbl = xa_be_a64_fn_lbl(xa_air_v_callee_name(Args), FnLblMap),
                        Cm1_1 = xa_be_a64_call_use_put(Cmap, Flbl, xa_be_a64_args_gpr_mask(al_cdr(Args), Valtbl)),
                        xa_be_a64_scan_blk_all(Insts, al_wrap((I + 1)), N, Valtbl, FnLblMap, Mx, true, Hfp, Umap1, Cm1_1);
                        false -> case ((Op =:= "call.ext") orelse (Op =:= "call.ext.raw")) of
                            true -> xa_be_a64_scan_blk_all(Insts, al_wrap((I + 1)), N, Valtbl, FnLblMap, Mx, true, Hfp, Umap1, Cmap);
                            false -> case (Op =:= "call.rt") of
                                true -> RtName = xa_air_v_callee_name(Args),
                                VarP = case is_list(RtName) of true -> xa_be_a64_rt_variadic_p(RtName); false -> nil end,
                                Need = case al_truthy(VarP) of
                                    true -> xa_be_a64_max2(0, al_wrap((xa_list_len(Args) - 1)));
                                    false -> 0
                                end,
                                Cm1_2 = case is_list(RtName) of
                                    true ->
                                        xa_be_a64_call_use_put(
                                            Cmap,
                                            RtName,
                                            case al_truthy(VarP) of
                                                true -> 3;
                                                false -> xa_be_a64_args_gpr_mask(al_cdr(Args), Valtbl)
                                            end
                                        );
                                    false -> Cmap
                                end,
                                xa_be_a64_scan_blk_all(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Valtbl,
                                    FnLblMap,
                                    xa_be_a64_max2(Mx, Need),
                                    true,
                                    Hfp,
                                    Umap1,
                                    Cm1_2
                                );
                                false -> case (Op =:= "call.clo") of
                                    true -> Need_1 = xa_be_a64_max2(0, al_wrap((xa_list_len(Args) - 1))),
                                    Cm1_3 = xa_be_a64_call_use_put(Cmap, "rt_call_clo", 7),
                                    xa_be_a64_scan_blk_all(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        Valtbl,
                                        FnLblMap,
                                        xa_be_a64_max2(Mx, Need_1),
                                        true,
                                        Hfp,
                                        Umap1,
                                        Cm1_3
                                    );
                                    false -> xa_be_a64_scan_blk_all(Insts, al_wrap((I + 1)), N, Valtbl, FnLblMap, Mx, Hc, Hfp, Umap1, Cmap)
                                end
                            end
                        end
                    end;
                    false -> case (C0 =:= 104) of
                        true -> case (Op =:= "h.mv.call") of
                            true -> Need_2 = xa_be_a64_max2(0, al_wrap((xa_list_len(Args) - 1))),
                            Cm1_4 = xa_be_a64_call_use_put(Cmap, "rt_call_clo", 7),
                            xa_be_a64_scan_blk_all(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Valtbl,
                                FnLblMap,
                                xa_be_a64_max2(Mx, Need_2),
                                true,
                                Hfp,
                                Umap1,
                                Cm1_4
                            );
                            false -> case (Op =:= "h.arena.enter") of
                                true -> xa_be_a64_scan_blk_all(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Valtbl,
                                    FnLblMap,
                                    Mx,
                                    true,
                                    Hfp,
                                    Umap1,
                                    xa_be_a64_call_use_put(Cmap, "rt_arena_enter", 0)
                                );
                                false -> case (Op =:= "h.arena.exit") of
                                    true -> MvP = (xa_list_len(xa_air_inst_dsts(Ins)) > 1),
                                    Need_3 = case al_truthy(MvP) of
                                        true -> xa_list_len(Args);
                                        false -> 0
                                    end,
                                    Cm1_5 = xa_be_a64_call_use_put(
                                        Cmap,
                                        case al_truthy(MvP) of
                                            true -> "rt_arena_exit_mv";
                                            false -> "rt_arena_exit"
                                        end,
                                        case al_truthy(MvP) of
                                            true -> 0;
                                            false -> 1
                                        end
                                    ),
                                    xa_be_a64_scan_blk_all(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        Valtbl,
                                        FnLblMap,
                                        xa_be_a64_max2(Mx, Need_3),
                                        true,
                                        Hfp,
                                        Umap1,
                                        Cm1_5
                                    );
                                    false -> case (Op =:= "h.clo.new") of
                                        true -> Na = xa_list_len(Args),
                                        case (Na > 1) of
                                            true ->
                                                Cm1_6 = xa_be_a64_call_use_put(xa_be_a64_call_use_put(Cmap, "rt_alloc_clo", 15), "rt_rem_slot", 3),
                                                xa_be_a64_scan_blk_all(
                                                    Insts,
                                                    al_wrap((I + 1)),
                                                    N,
                                                    Valtbl,
                                                    FnLblMap,
                                                    xa_be_a64_max2(Mx, Na),
                                                    true,
                                                    Hfp,
                                                    Umap1,
                                                    Cm1_6
                                                );
                                            false -> xa_be_a64_scan_blk_all(Insts, al_wrap((I + 1)), N, Valtbl, FnLblMap, Mx, Hc, Hfp, Umap1, Cmap)
                                        end;
                                        false -> case (Op =:= "h.catch.enter") of
                                            true -> xa_be_a64_scan_blk_all(Insts, al_wrap((I + 1)), N, Valtbl, FnLblMap, Mx, true, Hfp, Umap1, Cmap);
                                            false -> xa_be_a64_scan_blk_all(Insts, al_wrap((I + 1)), N, Valtbl, FnLblMap, Mx, Hc, Hfp, Umap1, Cmap)
                                        end
                                    end
                                end
                            end
                        end;
                        false -> xa_be_a64_scan_blk_all(Insts, al_wrap((I + 1)), N, Valtbl, FnLblMap, Mx, Hc, Hfp, Umap1, Cmap)
                    end
                end
            end
    end.

%% Single-pass function scanner returning `(list (list max-stage has-call has-sw has-fp) use-cnt-m call-use-m)`.
xa_be_a64_scan_fn_all(Blks, I, N, Valtbl, FnLblMap, Mx, Hc, Hsw, Hfp, Umap, Cmap) ->
    case (I >= N) of
        true -> [[Mx, Hc, Hsw, Hfp], Umap, Cmap];
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(Blk),
            R1 = xa_be_a64_scan_blk_all(Insts, 0, xa_air_v_ninsts(Insts), Valtbl, FnLblMap, Mx, Hc, Hfp, Umap, Cmap),
            Mx1 = al_nth(0, R1),
            Hc1 = al_nth(1, R1),
            Hfp1 = al_nth(2, R1),
            Um1 = al_nth(3, R1),
            Cm1 = al_nth(4, R1),
            Term = xa_air_blk_term(Blk),
            case (Term =:= nil orelse Term =:= []) of
                true -> xa_be_a64_scan_fn_all(Blks, al_wrap((I + 1)), N, Valtbl, FnLblMap, Mx1, Hc1, Hsw, Hfp1, Um1, Cm1);
                false ->
                    Targs = xa_air_term_args(Term),
                    Um2 = xa_be_a64_count_ops_wl(Targs, Um1),
                    TmOp = xa_be_a64_op_str(xa_air_term_op(Term)),
                    Tc0 = case (al_len(TmOp) > 0) of
                        true -> al_at(TmOp, 0);
                        false -> 0
                    end,
                    case (Tc0 =:= 116) of
                        true -> case ((TmOp =:= "tailcall") orelse (TmOp =:= "tailcall.u")) of
                            true -> Flbl = xa_be_a64_fn_lbl(xa_air_v_callee_name(Targs), FnLblMap),
                            Cm2 = xa_be_a64_call_use_put(Cm1, Flbl, xa_be_a64_args_gpr_mask(al_cdr(Targs), Valtbl)),
                            xa_be_a64_scan_fn_all(Blks, al_wrap((I + 1)), N, Valtbl, FnLblMap, Mx1, Hc1, Hsw, Hfp1, Um2, Cm2);
                            false -> case (TmOp =:= "tailcall.clo") of
                                true -> Tneed = xa_be_a64_max2(0, al_wrap((xa_list_len(Targs) - 1))),
                                Cm2_1 = xa_be_a64_call_use_put(Cm1, "rt_call_clo", 7),
                                xa_be_a64_scan_fn_all(
                                    Blks,
                                    al_wrap((I + 1)),
                                    N,
                                    Valtbl,
                                    FnLblMap,
                                    xa_be_a64_max2(Mx1, Tneed),
                                    true,
                                    Hsw,
                                    Hfp1,
                                    Um2,
                                    Cm2_1
                                );
                                false -> case (TmOp =:= "tailcall.rt") of
                                    true -> RtName = xa_air_v_callee_name(Targs),
                                    VarP = case is_list(RtName) of true -> xa_be_a64_rt_variadic_p(RtName); false -> nil end,
                                    Tneed_1 = case al_truthy(VarP) of
                                        true -> xa_be_a64_max2(0, al_wrap((xa_list_len(Targs) - 1)));
                                        false -> 0
                                    end,
                                    Cm2_2 = case is_list(RtName) of
                                        true ->
                                            xa_be_a64_call_use_put(
                                                Cm1,
                                                RtName,
                                                case al_truthy(VarP) of
                                                    true -> 3;
                                                    false -> xa_be_a64_args_gpr_mask(al_cdr(Targs), Valtbl)
                                                end
                                            );
                                        false -> Cm1
                                    end,
                                    xa_be_a64_scan_fn_all(
                                        Blks,
                                        al_wrap((I + 1)),
                                        N,
                                        Valtbl,
                                        FnLblMap,
                                        xa_be_a64_max2(Mx1, Tneed_1),
                                        true,
                                        Hsw,
                                        Hfp1,
                                        Um2,
                                        Cm2_2
                                    );
                                    false -> case (TmOp =:= "trap") of
                                        true -> UserP = ((is_list(Targs) andalso Targs =/= []) andalso
                                            (xa_be_a64_op_str(xa_air_v_op_arg1(al_car(Targs))) =:= "user")),
                                        Tneed_2 = case al_truthy(UserP) of
                                            true -> xa_be_a64_max2(0, al_wrap((xa_list_len(Targs) - 1)));
                                            false -> 0
                                        end,
                                        Cm2_3 = case al_truthy(UserP) of
                                            true -> xa_be_a64_call_use_put(Cm1, "rt_b_error", 3);
                                            false -> Cm1
                                        end,
                                        xa_be_a64_scan_fn_all(
                                            Blks,
                                            al_wrap((I + 1)),
                                            N,
                                            Valtbl,
                                            FnLblMap,
                                            xa_be_a64_max2(Mx1, Tneed_2),
                                            case Hc1 of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> UserP end,
                                            Hsw,
                                            Hfp1,
                                            Um2,
                                            Cm2_3
                                        );
                                        false -> xa_be_a64_scan_fn_all(Blks, al_wrap((I + 1)), N, Valtbl, FnLblMap, Mx1, Hc1, Hsw, Hfp1, Um2, Cm1)
                                    end
                                end
                            end
                        end;
                        false -> case ((Tc0 =:= 115) andalso (TmOp =:= "switch")) of
                            true -> xa_be_a64_scan_fn_all(Blks, al_wrap((I + 1)), N, Valtbl, FnLblMap, Mx1, Hc1, true, Hfp1, Um2, Cm1);
                            false -> case ((Tc0 =:= 104) andalso (TmOp =:= "h.catch-ret")) of
                                true -> xa_be_a64_scan_fn_all(
                                    Blks,
                                    al_wrap((I + 1)),
                                    N,
                                    Valtbl,
                                    FnLblMap,
                                    Mx1,
                                    true,
                                    Hsw,
                                    Hfp1,
                                    Um2,
                                    xa_be_a64_call_use_put(Cm1, "rt_arena_unwind_to", 3)
                                );
                                false -> xa_be_a64_scan_fn_all(Blks, al_wrap((I + 1)), N, Valtbl, FnLblMap, Mx1, Hc1, Hsw, Hfp1, Um2, Cm1)
                            end
                        end
                    end
            end
    end.

%% Scan `ir` for every `[x29, #off]` stack slot read and candidate non-GC store offsets; returns `'bail` if `x29` escapes.
xa_be_a64_dss_scan(Xs, GcFloor, SafeSlotMin, UsedM, Cands) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(UsedM, Cands);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case Op of
                AlCase_1 when AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldur-w'; AlCase_1 =:= 'ldursw-x'; AlCase_1 =:= 'ldur-h'; AlCase_1 =:= 'ldursh-x'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'ldursb-x'; AlCase_1 =:= 'ldur-d'; AlCase_1 =:= 'ldur-s' -> case (al_nth(2, Ins) =:= 29) of
                    true ->
                        Off = al_nth(3, Ins),
                        xa_be_a64_dss_scan(
                            al_cdr(Xs),
                            GcFloor,
                            SafeSlotMin,
                            al_put(al_put(UsedM, Off, true), (Off band -8), true),
                            Cands
                        );
                    false -> xa_be_a64_dss_scan(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM, Cands)
                end;
                'ldur-q' -> case (al_nth(2, Ins) =:= 29) of
                    true ->
                        Off_1 = al_nth(3, Ins),
                        xa_be_a64_dss_scan(
                            al_cdr(Xs),
                            GcFloor,
                            SafeSlotMin,
                            al_put(al_put(UsedM, Off_1, true), al_wrap((Off_1 + 8)), true),
                            Cands
                        );
                    false -> xa_be_a64_dss_scan(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM, Cands)
                end;
                AlCase_2 when AlCase_2 =:= 'ldp-off'; AlCase_2 =:= 'ldp-d-off' -> case (al_nth(3, Ins) =:= 29) of
                    true ->
                        Off_2 = al_wrap((al_nth(4, Ins) * 8)),
                        xa_be_a64_dss_scan(
                            al_cdr(Xs),
                            GcFloor,
                            SafeSlotMin,
                            al_put(al_put(UsedM, Off_2, true), al_wrap((Off_2 + 8)), true),
                            Cands
                        );
                    false -> xa_be_a64_dss_scan(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM, Cands)
                end;
                'ldp-q-off' -> case (al_nth(3, Ins) =:= 29) of
                    true ->
                        Off_3 = al_wrap((al_nth(4, Ins) * 16)),
                        xa_be_a64_dss_scan(
                            al_cdr(Xs),
                            GcFloor,
                            SafeSlotMin,
                            al_put(al_put(al_put(al_put(UsedM, Off_3, true), al_wrap((Off_3 + 8)), true), al_wrap((Off_3 + 16)), true), al_wrap((Off_3 + 24)), true),
                            Cands
                        );
                    false -> xa_be_a64_dss_scan(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM, Cands)
                end;
                AlCase_3 when AlCase_3 =:= 'stur-x'; AlCase_3 =:= 'stur-w'; AlCase_3 =:= 'stur-h'; AlCase_3 =:= 'stur-b'; AlCase_3 =:= 'stur-d'; AlCase_3 =:= 'stur-s' -> case ((al_nth(2, Ins) =:= 29) andalso
                    (al_nth(3, Ins) < GcFloor) andalso
                    (al_nth(3, Ins) >= SafeSlotMin)) of
                    true -> xa_be_a64_dss_scan(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM, al_cons(al_nth(3, Ins), Cands));
                    false -> xa_be_a64_dss_scan(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM, Cands)
                end;
                'stur-q' -> case ((al_nth(2, Ins) =:= 29) andalso
                    (al_wrap((al_nth(3, Ins) + 8)) < GcFloor) andalso
                    (al_nth(3, Ins) >= SafeSlotMin)) of
                    true ->
                        xa_be_a64_dss_scan(
                            al_cdr(Xs),
                            GcFloor,
                            SafeSlotMin,
                            UsedM,
                            al_cons(al_cons(q, al_nth(3, Ins)), Cands)
                        );
                    false -> xa_be_a64_dss_scan(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM, Cands)
                end;
                AlCase_4 when AlCase_4 =:= 'add-i'; AlCase_4 =:= 'sub-i'; AlCase_4 =:= 'add-i12'; AlCase_4 =:= 'sub-i12'; AlCase_4 =:= 'adds-i'; AlCase_4 =:= 'subs-i'; AlCase_4 =:= 'adds-i12'; AlCase_4 =:= 'subs-i12' -> case (al_nth(2, Ins) =:= 29) of
                    true -> bail;
                    false -> xa_be_a64_dss_scan(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM, Cands)
                end;
                AlCase_5 when AlCase_5 =:= 'add-r'; AlCase_5 =:= 'sub-r'; AlCase_5 =:= 'adds-r'; AlCase_5 =:= 'subs-r'; AlCase_5 =:= 'add-ext'; AlCase_5 =:= 'sub-ext'; AlCase_5 =:= 'add-r-lsl'; AlCase_5 =:= 'add-r-lsr'; AlCase_5 =:= 'add-r-asr'; AlCase_5 =:= 'sub-r-lsl'; AlCase_5 =:= 'sub-r-lsr'; AlCase_5 =:= 'sub-r-asr'; AlCase_5 =:= 'ldr-rx'; AlCase_5 =:= 'ldr-rw'; AlCase_5 =:= 'ldrsw-rx'; AlCase_5 =:= 'ldr-rh'; AlCase_5 =:= 'ldrsh-rx'; AlCase_5 =:= 'ldr-rb'; AlCase_5 =:= 'ldrsb-rx'; AlCase_5 =:= 'ldr-rd'; AlCase_5 =:= 'ldr-rs'; AlCase_5 =:= 'ldr-rq'; AlCase_5 =:= 'str-rx'; AlCase_5 =:= 'str-rw'; AlCase_5 =:= 'str-rh'; AlCase_5 =:= 'str-rb'; AlCase_5 =:= 'str-rd'; AlCase_5 =:= 'str-rs'; AlCase_5 =:= 'str-rq' -> case ((al_nth(2, Ins) =:= 29) orelse (al_nth(3, Ins) =:= 29)) of
                    true -> bail;
                    false -> xa_be_a64_dss_scan(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM, Cands)
                end;
                'mov-rr' -> case ((al_nth(2, Ins) =:= 29) andalso (not (al_nth(1, Ins) =:= 31))) of
                    true -> bail;
                    false -> xa_be_a64_dss_scan(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM, Cands)
                end;
                _ -> xa_be_a64_dss_scan(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM, Cands)
            end
    end.

%% Check whether any candidate non-GC store offset recorded by `dss-scan` is absent from `used-m`.
xa_be_a64_dss_any_dead_p(Cands, UsedM) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> nil;
        false ->
            C = al_car(Cands),
            case (is_list(C) andalso C =/= []) of
                true -> Off = al_cdr(C),
                case ((not maps:is_key(Off, UsedM)) andalso (not maps:is_key(al_wrap((Off + 8)), UsedM))) of
                    true -> true;
                    false -> xa_be_a64_dss_any_dead_p(al_cdr(Cands), UsedM)
                end;
                false -> case ((not maps:is_key(C, UsedM)) andalso (not maps:is_key((C band -8), UsedM))) of
                    true -> true;
                    false -> xa_be_a64_dss_any_dead_p(al_cdr(Cands), UsedM)
                end
            end
    end.

%% Filter out single-slot stores to non-GC raw/scratch stack slots (`off < gc-floor`, `off >= safe-slot-min`) with zero reads.
xa_be_a64_dss_filter(Xs, GcFloor, SafeSlotMin, UsedM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (((Op =:= 'stur-x') orelse
                    (Op =:= 'stur-w') orelse
                    (Op =:= 'stur-h') orelse
                    (Op =:= 'stur-b') orelse
                    (Op =:= 'stur-d') orelse
                    (Op =:= 'stur-s')) andalso
                (al_nth(2, Ins) =:= 29)) of
                true -> Off = al_nth(3, Ins),
                case ((Off < GcFloor) andalso
                    (Off >= SafeSlotMin) andalso
                    (not maps:is_key(Off, UsedM)) andalso
                    (not maps:is_key((Off band -8), UsedM))) of
                    true -> xa_be_a64_dss_filter(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM, Acc);
                    false -> xa_be_a64_dss_filter(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM, al_cons(Ins, Acc))
                end;
                false -> case ((Op =:= 'stur-q') andalso (al_nth(2, Ins) =:= 29)) of
                    true -> Off_1 = al_nth(3, Ins),
                    case ((Off_1 < GcFloor) andalso
                        (al_wrap((Off_1 + 8)) < GcFloor) andalso
                        (Off_1 >= SafeSlotMin) andalso
                        (not maps:is_key(Off_1, UsedM)) andalso
                        (not maps:is_key(al_wrap((Off_1 + 8)), UsedM))) of
                        true -> xa_be_a64_dss_filter(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM, Acc);
                        false -> xa_be_a64_dss_filter(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM, al_cons(Ins, Acc))
                    end;
                    false -> xa_be_a64_dss_filter(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM, al_cons(Ins, Acc))
                end
            end
    end.

%% Eliminate dead writes to unread non-GC raw/scratch stack slots below `gc-floor` (zero IR allocation when none exist).
xa_be_a64_dead_slot_stores(Ir, Fr, SafeSlotMin, HasFpGetP) ->
    GcFloor = case al_truthy(xa_be_a64_fr_counted_p(Fr)) of
        true -> al_wrap((-8 - al_wrap((8 * xa_be_a64_fr_n_tot(Fr)))));
        false -> -8
    end,
    case ((Ir =:= nil orelse Ir =:= []) orelse
        al_truthy(HasFpGetP) orelse
        al_truthy(xa_be_a64_fr_frameless_p(Fr)) orelse
        (SafeSlotMin >= GcFloor) orelse
        (al_wrap((0 - xa_be_a64_fr_tot_below(Fr))) >= GcFloor)) of
        true -> Ir;
        false ->
            Sc = xa_be_a64_dss_scan(Ir, GcFloor, SafeSlotMin, #{}, nil),
            case ((Sc =:= bail) orelse
                al_null(al_cdr(Sc)) orelse
                (not al_truthy(xa_be_a64_dss_any_dead_p(al_cdr(Sc), al_car(Sc))))) of
                true -> Ir;
                false -> xa_be_a64_dss_filter(Ir, GcFloor, SafeSlotMin, al_car(Sc), nil)
            end
    end.

%% Build `(list cs-pairs cs-off-m cs-mask)` for callee-saved GPRs in `x19..x25` with canonical offsets in `[-248, -8]`.
xa_be_a64_rcs_build_saved(RawOffs, Pairs, OffM, Mask) ->
    case (RawOffs =:= nil orelse RawOffs =:= []) of
        true -> [lists:reverse(Pairs), OffM, Mask];
        false ->
            P = al_car(RawOffs),
            Gid = xa_be_a64_gpr_id(al_car(P)),
            Off = al_cdr(P),
            case ((Gid >= 19) andalso
                (Gid =< 25) andalso
                (Off >= -248) andalso
                (Off =< -8) andalso
                ((Off band 7) =:= 0)) of
                true ->
                    xa_be_a64_rcs_build_saved(
                        al_cdr(RawOffs),
                        al_cons(al_cons(Gid, Off), Pairs),
                        al_put(OffM, Off, Gid),
                        (Mask bor al_wrap((1 bsl (Gid band 63))))
                    );
                false -> xa_be_a64_rcs_build_saved(al_cdr(RawOffs), Pairs, OffM, Mask)
            end
    end.

%% Verify `op` is handled by `xa-be-a64-rcs-subst-ins` so remapping never misses a GPR operand.
xa_be_a64_rcs_known_op_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= br; AlCase_1 =:= ret; AlCase_1 =:= nop; AlCase_1 =:= brk; AlCase_1 =:= 'dmb-oshld'; AlCase_1 =:= 'dmb-osh'; AlCase_1 =:= 'dmb-ishld'; AlCase_1 =:= 'dmb-ish'; AlCase_1 =:= 'dsb-ish'; AlCase_1 =:= 'dsb-ishst'; AlCase_1 =:= 'dsb-sy'; AlCase_1 =:= isb; AlCase_1 =:= wfi; AlCase_1 =:= yield; AlCase_1 =:= clrex; AlCase_1 =:= movz; AlCase_1 =:= movk; AlCase_1 =:= movn; AlCase_1 =:= 'mov-rr'; AlCase_1 =:= 'mvn-r'; AlCase_1 =:= 'neg-r'; AlCase_1 =:= clz; AlCase_1 =:= rbit; AlCase_1 =:= rev; AlCase_1 =:= rev32; AlCase_1 =:= 'ror-i32'; AlCase_1 =:= 'ror-i64'; AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'add-i12'; AlCase_1 =:= 'sub-i12'; AlCase_1 =:= 'adds-i'; AlCase_1 =:= 'subs-i'; AlCase_1 =:= 'adds-i12'; AlCase_1 =:= 'subs-i12'; AlCase_1 =:= 'add-r'; AlCase_1 =:= 'sub-r'; AlCase_1 =:= 'adds-r'; AlCase_1 =:= 'subs-r'; AlCase_1 =:= 'add-ext'; AlCase_1 =:= 'sub-ext'; AlCase_1 =:= 'add-r-lsl'; AlCase_1 =:= 'add-r-lsr'; AlCase_1 =:= 'add-r-asr'; AlCase_1 =:= 'sub-r-lsl'; AlCase_1 =:= 'sub-r-lsr'; AlCase_1 =:= 'sub-r-asr'; AlCase_1 =:= 'and-r'; AlCase_1 =:= 'bic-r'; AlCase_1 =:= 'orr-r'; AlCase_1 =:= 'eor-r'; AlCase_1 =:= 'orn-r'; AlCase_1 =:= 'and-r-lsl'; AlCase_1 =:= 'and-r-lsr'; AlCase_1 =:= 'and-r-asr'; AlCase_1 =:= 'orr-r-lsl'; AlCase_1 =:= 'orr-r-lsr'; AlCase_1 =:= 'orr-r-asr'; AlCase_1 =:= 'eor-r-lsl'; AlCase_1 =:= 'eor-r-lsr'; AlCase_1 =:= 'eor-r-asr'; AlCase_1 =:= 'and-bm'; AlCase_1 =:= 'and-bm0'; AlCase_1 =:= 'orr-bm'; AlCase_1 =:= 'orr-bm0'; AlCase_1 =:= 'eor-bm'; AlCase_1 =:= 'eor-bm0'; AlCase_1 =:= ubfm; AlCase_1 =:= sbfm; AlCase_1 =:= mul; AlCase_1 =:= smulh; AlCase_1 =:= umulh; AlCase_1 =:= sdiv; AlCase_1 =:= udiv; AlCase_1 =:= udiv32; AlCase_1 =:= madd; AlCase_1 =:= msub; AlCase_1 =:= lslv; AlCase_1 =:= lsrv; AlCase_1 =:= asrv; AlCase_1 =:= rorv; AlCase_1 =:= rorv32; AlCase_1 =:= 'cmp-i'; AlCase_1 =:= 'cmn-i'; AlCase_1 =:= 'cmp-i12'; AlCase_1 =:= 'cmn-i12'; AlCase_1 =:= 'ccmp-i'; AlCase_1 =:= 'cmp-r'; AlCase_1 =:= 'cmp-sp'; AlCase_1 =:= 'cmp-r-asr63'; AlCase_1 =:= 'cmp-r-lsl'; AlCase_1 =:= 'cmp-r-lsr'; AlCase_1 =:= 'cmp-r-asr'; AlCase_1 =:= 'tst-bm'; AlCase_1 =:= 'tst-bm0'; AlCase_1 =:= 'tst-r'; AlCase_1 =:= 'tst-r-lsl'; AlCase_1 =:= 'tst-r-lsr'; AlCase_1 =:= 'tst-r-asr'; AlCase_1 =:= cbz; AlCase_1 =:= cbnz; AlCase_1 =:= 'cbz-far'; AlCase_1 =:= 'cbnz-far'; AlCase_1 =:= tbz; AlCase_1 =:= tbnz; AlCase_1 =:= 'tbz-far'; AlCase_1 =:= 'tbnz-far'; AlCase_1 =:= cset; AlCase_1 =:= csel; AlCase_1 =:= csinc; AlCase_1 =:= csinv; AlCase_1 =:= csneg; AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-lbl-add'; AlCase_1 =:= 'adr-ldr-x'; AlCase_1 =:= 'adr-str-x'; AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldr-w'; AlCase_1 =:= 'ldur-w'; AlCase_1 =:= 'ldrsw-x'; AlCase_1 =:= 'ldursw-x'; AlCase_1 =:= 'ldr-h'; AlCase_1 =:= 'ldur-h'; AlCase_1 =:= 'ldrsh-x'; AlCase_1 =:= 'ldursh-x'; AlCase_1 =:= 'ldr-b'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'ldrsb-x'; AlCase_1 =:= 'ldursb-x'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'stur-b'; AlCase_1 =:= 'ldr-rx'; AlCase_1 =:= 'ldr-rw'; AlCase_1 =:= 'ldrsw-rx'; AlCase_1 =:= 'ldr-rh'; AlCase_1 =:= 'ldrsh-rx'; AlCase_1 =:= 'ldr-rb'; AlCase_1 =:= 'ldrsb-rx'; AlCase_1 =:= 'str-rx'; AlCase_1 =:= 'str-rw'; AlCase_1 =:= 'str-rh'; AlCase_1 =:= 'str-rb'; AlCase_1 =:= 'ldr-d'; AlCase_1 =:= 'ldur-d'; AlCase_1 =:= 'ldr-s'; AlCase_1 =:= 'ldur-s'; AlCase_1 =:= 'ldr-q'; AlCase_1 =:= 'ldur-q'; AlCase_1 =:= 'str-d'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'str-s'; AlCase_1 =:= 'stur-s'; AlCase_1 =:= 'str-q'; AlCase_1 =:= 'stur-q'; AlCase_1 =:= 'ldr-rd'; AlCase_1 =:= 'ldr-rs'; AlCase_1 =:= 'ldr-rq'; AlCase_1 =:= 'str-rd'; AlCase_1 =:= 'str-rs'; AlCase_1 =:= 'str-rq'; AlCase_1 =:= 'stp-pre'; AlCase_1 =:= 'ldp-post'; AlCase_1 =:= 'stp-off'; AlCase_1 =:= 'ldp-off'; AlCase_1 =:= 'stp-d-off'; AlCase_1 =:= 'ldp-d-off'; AlCase_1 =:= 'stp-q-off'; AlCase_1 =:= 'ldp-q-off'; AlCase_1 =:= 'ldar-x'; AlCase_1 =:= 'stlr-x'; AlCase_1 =:= 'ldar-w'; AlCase_1 =:= 'stlr-w'; AlCase_1 =:= 'ldar-h'; AlCase_1 =:= 'stlr-h'; AlCase_1 =:= 'ldar-b'; AlCase_1 =:= 'stlr-b'; AlCase_1 =:= 'ldaxr-x'; AlCase_1 =:= 'stlxr-x'; AlCase_1 =:= 'ldaxr-w'; AlCase_1 =:= 'stlxr-w'; AlCase_1 =:= 'ldaxr-h'; AlCase_1 =:= 'stlxr-h'; AlCase_1 =:= 'ldaxr-b'; AlCase_1 =:= 'stlxr-b'; AlCase_1 =:= 'casal-x'; AlCase_1 =:= 'casal-w'; AlCase_1 =:= 'casal-h'; AlCase_1 =:= 'casal-b'; AlCase_1 =:= 'ldaddal-x'; AlCase_1 =:= 'ldaddal-w'; AlCase_1 =:= 'ldaddal-h'; AlCase_1 =:= 'ldaddal-b'; AlCase_1 =:= 'swpal-x'; AlCase_1 =:= 'swpal-w'; AlCase_1 =:= 'swpal-h'; AlCase_1 =:= 'swpal-b'; AlCase_1 =:= 'ldsetal-x'; AlCase_1 =:= 'ldsetal-w'; AlCase_1 =:= 'ldclral-x'; AlCase_1 =:= 'ldclral-w'; AlCase_1 =:= 'fadd-d'; AlCase_1 =:= 'fsub-d'; AlCase_1 =:= 'fmul-d'; AlCase_1 =:= 'fdiv-d'; AlCase_1 =:= 'fsqrt-d'; AlCase_1 =:= 'frintm-d'; AlCase_1 =:= 'frintp-d'; AlCase_1 =:= 'frintz-d'; AlCase_1 =:= 'fmadd-d'; AlCase_1 =:= 'fmsub-d'; AlCase_1 =:= 'fcmp-d'; AlCase_1 =:= 'fcsel-d'; AlCase_1 =:= 'fmov-dd'; AlCase_1 =:= 'fmov-dx'; AlCase_1 =:= 'fmov-xd'; AlCase_1 =:= 'scvtf-dx'; AlCase_1 =:= 'fcvtzs-xd'; AlCase_1 =:= 'fadd-s'; AlCase_1 =:= 'fsub-s'; AlCase_1 =:= 'fmul-s'; AlCase_1 =:= 'fdiv-s'; AlCase_1 =:= 'fsqrt-s'; AlCase_1 =:= 'fmadd-s'; AlCase_1 =:= 'fmsub-s'; AlCase_1 =:= 'fcmp-s'; AlCase_1 =:= 'fmov-ss'; AlCase_1 =:= 'fmov-sx'; AlCase_1 =:= 'fmov-xs'; AlCase_1 =:= 'fcvt-ds'; AlCase_1 =:= 'fcvt-sd'; AlCase_1 =:= 'fcvt-sh'; AlCase_1 =:= 'fcvt-hs'; AlCase_1 =:= 'v-fcvtl-h'; AlCase_1 =:= 'v-fcvtl2-h'; AlCase_1 =:= 'v-fcvtn-h'; AlCase_1 =:= 'v-fcvtn2-h'; AlCase_1 =:= 'cnt-8b'; AlCase_1 =:= 'addv-8b'; AlCase_1 =:= 'v-mov'; AlCase_1 =:= 'v-fcvtl'; AlCase_1 =:= 'v-fcvtl2'; AlCase_1 =:= 'v-sxtl'; AlCase_1 =:= 'v-addp-d'; AlCase_1 =:= 'v-faddp-d'; AlCase_1 =:= 'v-dup-s'; AlCase_1 =:= 'v-dup-d'; AlCase_1 =:= 'v-movi0'; AlCase_1 =:= 'fmov-di'; AlCase_1 =:= 'v-add'; AlCase_1 =:= 'v-sub'; AlCase_1 =:= 'v-mul'; AlCase_1 =:= 'v-mla'; AlCase_1 =:= 'v-smin'; AlCase_1 =:= 'v-smax'; AlCase_1 =:= 'v-cmeq'; AlCase_1 =:= 'v-cmgt'; AlCase_1 =:= 'v-fadd'; AlCase_1 =:= 'v-fsub'; AlCase_1 =:= 'v-fmul'; AlCase_1 =:= 'v-fdiv'; AlCase_1 =:= 'v-fsqrt'; AlCase_1 =:= 'v-fmla'; AlCase_1 =:= 'v-fmls'; AlCase_1 =:= 'v-fcmeq'; AlCase_1 =:= 'v-fcmgt'; AlCase_1 =:= 'v-orr'; AlCase_1 =:= 'v-and'; AlCase_1 =:= 'v-eor'; AlCase_1 =:= 'v-bsl'; AlCase_1 =:= 'v-rev32'; AlCase_1 =:= 'v-sha1c'; AlCase_1 =:= 'v-sha1p'; AlCase_1 =:= 'v-sha1m'; AlCase_1 =:= 'v-sha1su0'; AlCase_1 =:= 'v-sha1h'; AlCase_1 =:= 'v-sha1su1'; AlCase_1 =:= 'v-sha256h'; AlCase_1 =:= 'v-sha256h2'; AlCase_1 =:= 'v-sha256su0'; AlCase_1 =:= 'v-sha256su1'; AlCase_1 =:= crc32cb; AlCase_1 =:= crc32ch; AlCase_1 =:= crc32cw; AlCase_1 =:= crc32cx; AlCase_1 =:= 'v-smull-h8'; AlCase_1 =:= 'v-smull2-h8'; AlCase_1 =:= 'v-smull-s4'; AlCase_1 =:= 'v-smull2-s4'; AlCase_1 =:= 'v-addp-s4'; AlCase_1 =:= 'v-saddlp-s4'; AlCase_1 =:= 'v-sdot-s4'; AlCase_1 =:= 'v-ushr'; AlCase_1 =:= 'v-usra'; AlCase_1 =:= 'v-addv'; AlCase_1 =:= 'v-sminv'; AlCase_1 =:= 'v-smaxv'; AlCase_1 =:= 'v-dup-gpr'; AlCase_1 =:= 'v-dup-elt'; AlCase_1 =:= 'v-umov-b'; AlCase_1 =:= 'v-umov-h'; AlCase_1 =:= 'v-umov-s'; AlCase_1 =:= 'v-umov-d'; AlCase_1 =:= 'v-smov-b'; AlCase_1 =:= 'v-smov-h'; AlCase_1 =:= 'v-smov-s' -> true;
        _ -> nil
    end.

%% Verify every reference to a candidate callee-saved slot is strictly its canonical save/restore and check for
%% catch-handler `adr-lbl`, escaping `x29`, syscalls, or unknown ops; returns `(cons ok-p has-real-call-p)`.
xa_be_a64_rcs_check(Xs, CsOffM, HasCall) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, HasCall);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (not al_truthy(xa_be_a64_rcs_known_op_p(Op))) of
                true -> [nil];
                false ->
                    case Op of
                        'adr-lbl' -> case al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(2, Ins))) of
                            true -> [nil];
                            false -> xa_be_a64_rcs_check(al_cdr(Xs), CsOffM, HasCall)
                        end;
                        blr -> xa_be_a64_rcs_check(al_cdr(Xs), CsOffM, true);
                        bl -> IsTrap = case al_truthy(xa_be_a64_peep_noreturn_trap_p(al_nth(1, Ins))) of
                            true ->
                                (al_pairp(al_cdr(Xs)) andalso (al_car(al_car(al_cdr(Xs))) =:= brk));
                            false -> nil
                        end,
                        xa_be_a64_rcs_check(
                            al_cdr(Xs),
                            CsOffM,
                            case HasCall of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    (not al_truthy(IsTrap))
                            end
                        );
                        'stp-pre' -> case (Ins =:= ['stp-pre', 29, 30, 31, -2]) of
                            true -> xa_be_a64_rcs_check(al_cdr(Xs), CsOffM, HasCall);
                            false -> [nil]
                        end;
                        'ldp-post' -> case (Ins =:= ['ldp-post', 29, 30, 31, 2]) of
                            true -> xa_be_a64_rcs_check(al_cdr(Xs), CsOffM, HasCall);
                            false -> [nil]
                        end;
                        AlCase_1 when AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'ldur-x' -> case ((al_nth(2, Ins) =:= 29) andalso maps:is_key(al_nth(3, Ins), CsOffM)) of
                            true ->
                                case (al_nth(1, Ins) =:= maps:get(al_nth(3, Ins), CsOffM, nil)) of
                                    true -> xa_be_a64_rcs_check(al_cdr(Xs), CsOffM, HasCall);
                                    false -> [nil]
                                end;
                            false -> xa_be_a64_rcs_check(al_cdr(Xs), CsOffM, HasCall)
                        end;
                        AlCase_2 when AlCase_2 =:= 'stp-off'; AlCase_2 =:= 'ldp-off' -> case (al_nth(3, Ins) =:= 29) of
                            true ->
                                O1 = al_wrap((al_nth(4, Ins) * 8)),
                                O2 = al_wrap((O1 + 8)),
                                Ok1 = ((not maps:is_key(O1, CsOffM)) orelse (al_nth(1, Ins) =:= maps:get(O1, CsOffM, nil))),
                                Ok2 = ((not maps:is_key(O2, CsOffM)) orelse (al_nth(2, Ins) =:= maps:get(O2, CsOffM, nil))),
                                case (al_truthy(Ok1) andalso al_truthy(Ok2)) of
                                    true -> xa_be_a64_rcs_check(al_cdr(Xs), CsOffM, HasCall);
                                    false -> [nil]
                                end;
                            false -> xa_be_a64_rcs_check(al_cdr(Xs), CsOffM, HasCall)
                        end;
                        AlCase_3 when AlCase_3 =:= 'ldur-w'; AlCase_3 =:= 'ldursw-x'; AlCase_3 =:= 'ldur-h'; AlCase_3 =:= 'ldursh-x'; AlCase_3 =:= 'ldur-b'; AlCase_3 =:= 'ldursb-x'; AlCase_3 =:= 'ldur-d'; AlCase_3 =:= 'ldur-s'; AlCase_3 =:= 'stur-w'; AlCase_3 =:= 'stur-h'; AlCase_3 =:= 'stur-b'; AlCase_3 =:= 'stur-d'; AlCase_3 =:= 'stur-s' -> case ((al_nth(2, Ins) =:= 29) andalso maps:is_key((al_nth(3, Ins) band -8), CsOffM)) of
                            true -> [nil];
                            false -> xa_be_a64_rcs_check(al_cdr(Xs), CsOffM, HasCall)
                        end;
                        AlCase_4 when AlCase_4 =:= 'ldur-q'; AlCase_4 =:= 'stur-q' -> case ((al_nth(2, Ins) =:= 29) andalso
                            (maps:is_key(al_nth(3, Ins), CsOffM) orelse maps:is_key(al_wrap((al_nth(3, Ins) + 8)), CsOffM))) of
                            true -> [nil];
                            false -> xa_be_a64_rcs_check(al_cdr(Xs), CsOffM, HasCall)
                        end;
                        AlCase_5 when AlCase_5 =:= 'stp-d-off'; AlCase_5 =:= 'ldp-d-off' -> case ((al_nth(3, Ins) =:= 29) andalso
                            al_truthy(begin
                                O1_1 = al_wrap((al_nth(4, Ins) * 8)),
                                (maps:is_key(O1_1, CsOffM) orelse maps:is_key(al_wrap((O1_1 + 8)), CsOffM))
                            end)) of
                            true -> [nil];
                            false -> xa_be_a64_rcs_check(al_cdr(Xs), CsOffM, HasCall)
                        end;
                        AlCase_6 when AlCase_6 =:= 'stp-q-off'; AlCase_6 =:= 'ldp-q-off' -> case ((al_nth(3, Ins) =:= 29) andalso
                            al_truthy(begin
                                O1_2 = al_wrap((al_nth(4, Ins) * 16)),
                                (maps:is_key(O1_2, CsOffM) orelse
                                    maps:is_key(al_wrap((O1_2 + 8)), CsOffM) orelse
                                    maps:is_key(al_wrap((O1_2 + 16)), CsOffM) orelse
                                    maps:is_key(al_wrap((O1_2 + 24)), CsOffM))
                            end)) of
                            true -> [nil];
                            false -> xa_be_a64_rcs_check(al_cdr(Xs), CsOffM, HasCall)
                        end;
                        AlCase_7 when AlCase_7 =:= 'add-i'; AlCase_7 =:= 'sub-i'; AlCase_7 =:= 'add-i12'; AlCase_7 =:= 'sub-i12'; AlCase_7 =:= 'adds-i'; AlCase_7 =:= 'subs-i'; AlCase_7 =:= 'adds-i12'; AlCase_7 =:= 'subs-i12' -> case (al_nth(2, Ins) =:= 29) of
                            true -> [nil];
                            false -> xa_be_a64_rcs_check(al_cdr(Xs), CsOffM, HasCall)
                        end;
                        AlCase_8 when AlCase_8 =:= 'add-r'; AlCase_8 =:= 'sub-r'; AlCase_8 =:= 'adds-r'; AlCase_8 =:= 'subs-r'; AlCase_8 =:= 'add-ext'; AlCase_8 =:= 'sub-ext'; AlCase_8 =:= 'add-r-lsl'; AlCase_8 =:= 'add-r-lsr'; AlCase_8 =:= 'add-r-asr'; AlCase_8 =:= 'sub-r-lsl'; AlCase_8 =:= 'sub-r-lsr'; AlCase_8 =:= 'sub-r-asr'; AlCase_8 =:= 'ldr-rx'; AlCase_8 =:= 'ldr-rw'; AlCase_8 =:= 'ldrsw-rx'; AlCase_8 =:= 'ldr-rh'; AlCase_8 =:= 'ldrsh-rx'; AlCase_8 =:= 'ldr-rb'; AlCase_8 =:= 'ldrsb-rx'; AlCase_8 =:= 'ldr-rd'; AlCase_8 =:= 'ldr-rs'; AlCase_8 =:= 'ldr-rq'; AlCase_8 =:= 'str-rx'; AlCase_8 =:= 'str-rw'; AlCase_8 =:= 'str-rh'; AlCase_8 =:= 'str-rb'; AlCase_8 =:= 'str-rd'; AlCase_8 =:= 'str-rs'; AlCase_8 =:= 'str-rq' -> case ((al_nth(2, Ins) =:= 29) orelse (al_nth(3, Ins) =:= 29)) of
                            true -> [nil];
                            false -> xa_be_a64_rcs_check(al_cdr(Xs), CsOffM, HasCall)
                        end;
                        'mov-rr' -> case ((al_nth(2, Ins) =:= 29) andalso (not (al_nth(1, Ins) =:= 31))) of
                            true -> [nil];
                            false -> xa_be_a64_rcs_check(al_cdr(Xs), CsOffM, HasCall)
                        end;
                        _ -> xa_be_a64_rcs_check(al_cdr(Xs), CsOffM, HasCall)
                    end
            end
    end.

%% Strip canonical saves/restores for candidate slots in `off-m`, splitting mixed `stp-off`/`ldp-off` pairs.
xa_be_a64_rcs_mask_sr(Xs, OffM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (((Op =:= 'stur-x') orelse (Op =:= 'ldur-x')) andalso
                (al_nth(2, Ins) =:= 29) andalso
                maps:is_key(al_nth(3, Ins), OffM)) of
                true -> xa_be_a64_rcs_mask_sr(al_cdr(Xs), OffM, Acc);
                false -> case (((Op =:= 'stp-off') orelse (Op =:= 'ldp-off')) andalso (al_nth(3, Ins) =:= 29)) of
                    true -> O1 = al_wrap((al_nth(4, Ins) * 8)),
                    O2 = al_wrap((O1 + 8)),
                    H1 = maps:is_key(O1, OffM),
                    H2 = maps:is_key(O2, OffM),
                    Sop = case (Op =:= 'stp-off') of
                        true -> 'stur-x';
                        false -> 'ldur-x'
                    end,
                    case (al_truthy(H1) andalso al_truthy(H2)) of
                        true -> xa_be_a64_rcs_mask_sr(al_cdr(Xs), OffM, Acc);
                        false -> case al_truthy(H1) of
                            true -> xa_be_a64_rcs_mask_sr(al_cdr(Xs), OffM, al_cons([Sop, al_nth(2, Ins), 29, O2], Acc));
                            false -> case al_truthy(H2) of
                                true -> xa_be_a64_rcs_mask_sr(al_cdr(Xs), OffM, al_cons([Sop, al_nth(1, Ins), 29, O1], Acc));
                                false -> xa_be_a64_rcs_mask_sr(al_cdr(Xs), OffM, al_cons(Ins, Acc))
                            end
                        end
                    end;
                    false -> xa_be_a64_rcs_mask_sr(al_cdr(Xs), OffM, al_cons(Ins, Acc))
                end
            end
    end.

%% Partition masked IR into basic blocks for callee-saved interference liveness (excluding `cs-mask` from `ret` exits).
%% When `raw-mv-p` is true, `(ret)` keeps `x1..x7` live even after `(str-x 31 28 224)`.
xa_be_a64_rcs_split_blks_ex(Xs, Bid, CurRev, CurNonlbl, SeenClr, Buse, Bdef, CsMask, CallUseM, RawMvP, LblM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            Acc1 = case (CurRev =:= nil orelse CurRev =:= []) of
                true -> Acc;
                false -> al_cons([Bid, CurRev, Buse, Bdef, nil, 536870911, nil], Acc)
            end,
            al_cons(Acc1, LblM);
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            Op = al_car(Ins),
            case Op of
                lbl -> L = al_nth(1, Ins),
                case al_truthy(CurNonlbl) of
                    true ->
                        Nbid = al_wrap((Bid + 1)),
                        xa_be_a64_rcs_split_blks_ex(
                            R1,
                            Nbid,
                            [Ins],
                            nil,
                            nil,
                            0,
                            0,
                            CsMask,
                            CallUseM,
                            RawMvP,
                            al_put(LblM, L, Nbid),
                            al_cons([Bid, CurRev, Buse, Bdef, nil, 0, true], Acc)
                        );
                    false ->
                        xa_be_a64_rcs_split_blks_ex(
                            R1,
                            Bid,
                            al_cons(Ins, CurRev),
                            nil,
                            SeenClr,
                            Buse,
                            Bdef,
                            CsMask,
                            CallUseM,
                            RawMvP,
                            al_put(LblM, L, Bid),
                            Acc
                        )
                end;
                AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far' -> xa_be_a64_rcs_split_blks_ex(
                    R1,
                    al_wrap((Bid + 1)),
                    nil,
                    nil,
                    nil,
                    0,
                    0,
                    CsMask,
                    CallUseM,
                    RawMvP,
                    LblM,
                    al_cons([Bid, al_cons(Ins, CurRev), Buse, Bdef, [al_nth(1, Ins)], 0, nil], Acc)
                );
                AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= 'bcond-far'; AlCase_2 =:= cbz; AlCase_2 =:= 'cbz-far'; AlCase_2 =:= cbnz; AlCase_2 =:= 'cbnz-far'; AlCase_2 =:= tbz; AlCase_2 =:= 'tbz-far'; AlCase_2 =:= tbnz; AlCase_2 =:= 'tbnz-far' -> Ud = xa_be_a64_peep_live_ud(Ins, 469766143, 469762049, CallUseM),
                Buse1 = (Buse bor ((Ud band 536870911) band (536870911 bxor Bdef))),
                Tgt = case ((Op =:= tbz) orelse (Op =:= 'tbz-far') orelse (Op =:= tbnz) orelse (Op =:= 'tbnz-far')) of
                    true -> al_nth(3, Ins);
                    false -> al_nth(2, Ins)
                end,
                xa_be_a64_rcs_split_blks_ex(
                    R1,
                    al_wrap((Bid + 1)),
                    nil,
                    nil,
                    nil,
                    0,
                    0,
                    CsMask,
                    CallUseM,
                    RawMvP,
                    LblM,
                    al_cons([Bid, al_cons(Ins, CurRev), Buse1, Bdef, [Tgt], 0, true], Acc)
                );
                ret -> Ex = (case (al_truthy(SeenClr) andalso (not al_truthy(RawMvP))) of
    true -> 536346625;
    false -> 536346879
end band (536870911 bxor CsMask)),
                xa_be_a64_rcs_split_blks_ex(
                    R1,
                    al_wrap((Bid + 1)),
                    nil,
                    nil,
                    nil,
                    0,
                    0,
                    CsMask,
                    CallUseM,
                    RawMvP,
                    LblM,
                    al_cons([Bid, al_cons(Ins, CurRev), Buse, Bdef, nil, Ex, nil], Acc)
                );
                brk -> xa_be_a64_rcs_split_blks_ex(
                    R1,
                    al_wrap((Bid + 1)),
                    nil,
                    nil,
                    nil,
                    0,
                    0,
                    CsMask,
                    CallUseM,
                    RawMvP,
                    LblM,
                    al_cons([Bid, al_cons(Ins, CurRev), Buse, Bdef, nil, 0, nil], Acc)
                );
                br -> U = xa_be_a64_peep_gbit(al_nth(1, Ins)),
                Buse1_1 = (Buse bor (U band (536870911 bxor Bdef))),
                xa_be_a64_rcs_split_blks_ex(
                    R1,
                    al_wrap((Bid + 1)),
                    nil,
                    nil,
                    nil,
                    0,
                    0,
                    CsMask,
                    CallUseM,
                    RawMvP,
                    LblM,
                    al_cons([Bid, al_cons(Ins, CurRev), Buse1_1, Bdef, nil, 536870911, nil], Acc)
                );
                _ -> Ud_1 = xa_be_a64_peep_live_ud(Ins, 469766143, 469762049, CallUseM),
                U_1 = (Ud_1 band 536870911),
                D = (Ud_1 bsr 29),
                Buse1_2 = (Buse bor (U_1 band (536870911 bxor Bdef))),
                Bdef1 = (Bdef bor D),
                Sc1 = case ((Op =:= 'str-x') andalso (al_nth(2, Ins) =:= 28) andalso (al_nth(3, Ins) =:= 224)) of
                    true -> (al_nth(1, Ins) =:= 31);
                    false -> case ((Op =:= bl) orelse (Op =:= blr)) of
                        true -> nil;
                        false -> SeenClr
                    end
                end,
                xa_be_a64_rcs_split_blks_ex(
                    R1,
                    Bid,
                    al_cons(Ins, CurRev),
                    true,
                    Sc1,
                    Buse1_2,
                    Bdef1,
                    CsMask,
                    CallUseM,
                    RawMvP,
                    LblM,
                    Acc
                )
            end
    end.

%% Legacy wrapper for `xa-be-a64-rcs-split-blks-ex` (`raw-mv-p = nil`).
xa_be_a64_rcs_split_blks(Xs, Bid, CurRev, CurNonlbl, SeenClr, Buse, Bdef, CsMask, CallUseM, LblM, Acc) ->
    xa_be_a64_rcs_split_blks_ex(
        Xs,
        Bid,
        CurRev,
        CurNonlbl,
        SeenClr,
        Buse,
        Bdef,
        CsMask,
        CallUseM,
        nil,
        LblM,
        Acc
    ).

%% Compute block `live-out` for callee-saved interference (masking out `cs-mask` on external tailcall exits).
xa_be_a64_rcs_blk_live_out(SuccLbls, ExitLive, FtP, NextBid, LblM, LinM, CsMask, CallUseM) ->
    M0 = case al_truthy(FtP) of
        true ->
            V = maps:get(NextBid, LinM, nil),
            (ExitLive bor case (V =:= nil orelse V =:= []) of
    true -> 0;
    false -> V
end);
        false -> ExitLive
    end,
    case (SuccLbls =:= nil orelse SuccLbls =:= []) of
        true -> M0;
        false ->
            L = al_car(SuccLbls),
            Tbid = maps:get(L, LblM, nil),
            case (not (Tbid =:= nil orelse Tbid =:= [])) of
                true -> V_1 = maps:get(Tbid, LinM, nil),
                (M0 bor case (V_1 =:= nil orelse V_1 =:= []) of
    true -> 0;
    false -> V_1
end);
                false -> case al_truthy(xa_be_a64_peep_noreturn_trap_p(L)) of
                    true -> (M0 bor 469762049);
                    false -> case ((not (CallUseM =:= nil orelse CallUseM =:= [])) andalso maps:is_key(L, CallUseM)) of
                        true -> V_2 = maps:get(L, CallUseM, nil),
                        (M0 bor ((536346624 bor case (is_list(V_2) andalso V_2 =/= []) of
    true -> al_car(V_2);
    false -> V_2
end) band (536870911 bxor CsMask)));
                        false -> (M0 bor (536870911 band (536870911 bxor CsMask)))
                    end
                end
            end
    end.

%% Perform one backward sweep updating `lin-m` for callee-saved interference liveness.
xa_be_a64_rcs_live_sweep(RevBlks, LblM, LinM, CsMask, CallUseM, Changed) ->
    case (RevBlks =:= nil orelse RevBlks =:= []) of
        true -> al_cons(Changed, LinM);
        false ->
            Blk = al_car(RevBlks),
            Bid = al_nth(0, Blk),
            Bu = al_nth(2, Blk),
            Bd = al_nth(3, Blk),
            Lout = xa_be_a64_rcs_blk_live_out(
                al_nth(4, Blk),
                al_nth(5, Blk),
                al_nth(6, Blk),
                al_wrap((Bid + 1)),
                LblM,
                LinM,
                CsMask,
                CallUseM
            ),
            Nlin = ((Lout band (536870911 bxor Bd)) bor Bu),
            Old = maps:get(Bid, LinM, nil),
            case ((not (Old =:= nil orelse Old =:= [])) andalso (Old =:= Nlin)) of
                true -> xa_be_a64_rcs_live_sweep(al_cdr(RevBlks), LblM, LinM, CsMask, CallUseM, Changed);
                false -> xa_be_a64_rcs_live_sweep(al_cdr(RevBlks), LblM, al_put(LinM, Bid, Nlin), CsMask, CallUseM, true)
            end
    end.

%% Solve exact 29-bit liveness for callee-saved remapping; returns nil if fixed point exceeds `iters`.
xa_be_a64_rcs_live_solve(RevBlks, LblM, LinM, CsMask, CallUseM, Iters) ->
    case (Iters =< 0) of
        true -> nil;
        false ->
            R = xa_be_a64_rcs_live_sweep(RevBlks, LblM, LinM, CsMask, CallUseM, nil),
            case (not al_truthy(al_car(R))) of
                true -> al_cdr(R);
                false -> xa_be_a64_rcs_live_solve(RevBlks, LblM, al_cdr(R), CsMask, CallUseM, al_wrap((Iters - 1)))
            end
    end.

%% Mark any callee-saved GPR unexpectedly live at function entry as non-remappable (`536870911`).
xa_be_a64_rcs_ban_entry_live(CsList, EntryIn, Interf) ->
    case (CsList =:= nil orelse CsList =:= []) of
        true -> Interf;
        false ->
            Cs = al_car(al_car(CsList)),
            xa_be_a64_rcs_ban_entry_live(
                al_cdr(CsList),
                EntryIn,
                case (not ((EntryIn band al_wrap((1 bsl (Cs band 63)))) =:= 0)) of
                    true -> al_put(Interf, Cs, 536870911);
                    false -> Interf
                end
            )
    end.

%% Update 29-bit GPR interference masks for each candidate `cs` at one instruction (allowing clean `mov-rr` coalescing).
xa_be_a64_rcs_upd_interf(CsList, Ins, DefM, UseM, Live, Nlive, Interf) ->
    case (CsList =:= nil orelse CsList =:= []) of
        true -> Interf;
        false ->
            Cs = al_car(al_car(CsList)),
            Csb = al_wrap((1 bsl (Cs band 63))),
            CoalP = ((al_car(Ins) =:= 'mov-rr') andalso
                (al_nth(1, Ins) =:= Cs) andalso
                (not (al_nth(2, Ins) =:= Cs)) andalso
                ((Live band xa_be_a64_peep_gbit(al_nth(2, Ins))) =:= 0)),
            AddM = case al_truthy(CoalP) of
                true -> (DefM bor Live);
                false -> case (not (((DefM bor (Live bor Nlive)) band Csb) =:= 0)) of
                    true -> (DefM bor (UseM bor (Live bor Nlive)));
                    false -> 0
                end
            end,
            xa_be_a64_rcs_upd_interf(
                al_cdr(CsList),
                Ins,
                DefM,
                UseM,
                Live,
                Nlive,
                case (AddM =:= 0) of
                    true -> Interf;
                    false ->
                        Cur = maps:get(Cs, Interf, nil),
                        al_put(Interf, Cs, (case (Cur =:= nil orelse Cur =:= []) of
                    true -> 0;
                    false -> Cur
                end bor AddM))
                end
            )
    end.

%% Walk one block's reversed instructions backward accumulating exact 29-bit GPR interference for `cs-list`.
xa_be_a64_rcs_interf_blk(RevInsns, Live, CsList, CallUseM, Interf) ->
    case (RevInsns =:= nil orelse RevInsns =:= []) of
        true -> Interf;
        false ->
            Ins = al_car(RevInsns),
            Ud = xa_be_a64_peep_live_ud(Ins, 469766143, 469762049, CallUseM),
            UseM = (Ud band 536870911),
            DefM0 = (Ud bsr 29),
            DefM = case (al_car(Ins) =:= movk) of
                true -> (DefM0 bor xa_be_a64_peep_gbit(al_nth(1, Ins)));
                false -> DefM0
            end,
            Nlive = ((Live band (536870911 bxor DefM0)) bor UseM),
            I1 = xa_be_a64_rcs_upd_interf(CsList, Ins, DefM, UseM, Live, Nlive, Interf),
            xa_be_a64_rcs_interf_blk(al_cdr(RevInsns), Nlive, CsList, CallUseM, I1)
    end.

%% Accumulate exact 29-bit GPR interference across all blocks in `rev-blks`.
xa_be_a64_rcs_interf_blks(RevBlks, LblM, LinM, CsList, CsMask, CallUseM, Interf) ->
    case (RevBlks =:= nil orelse RevBlks =:= []) of
        true -> Interf;
        false ->
            Blk = al_car(RevBlks),
            Bid = al_nth(0, Blk),
            Lout = xa_be_a64_rcs_blk_live_out(
                al_nth(4, Blk),
                al_nth(5, Blk),
                al_nth(6, Blk),
                al_wrap((Bid + 1)),
                LblM,
                LinM,
                CsMask,
                CallUseM
            ),
            I1 = xa_be_a64_rcs_interf_blk(al_nth(1, Blk), Lout, CsList, CallUseM, Interf),
            xa_be_a64_rcs_interf_blks(al_cdr(RevBlks), LblM, LinM, CsList, CsMask, CallUseM, I1)
    end.

%% Pick the first candidate caller-saved GPR whose bit is clear in interference mask `im`, or -1.
xa_be_a64_rcs_pick_free(Im, Cands) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> -1;
        false -> case ((Im band al_wrap((1 bsl (al_car(Cands) band 63)))) =:= 0) of
            true -> al_car(Cands);
            false -> xa_be_a64_rcs_pick_free(Im, al_cdr(Cands))
        end
    end.

%% Greedily assign distinct free caller-saved GPRs from `x9..x15, x8..x0` to non-interfering callee-saved GPRs.
xa_be_a64_rcs_assign(CsList, Interf, UsedT, RemapM, DropOffM) ->
    case (CsList =:= nil orelse CsList =:= []) of
        true -> al_cons(RemapM, DropOffM);
        false ->
            P = al_car(CsList),
            Cs = al_car(P),
            Off = al_cdr(P),
            Im0 = maps:get(Cs, Interf, nil),
            Im = (case (Im0 =:= nil orelse Im0 =:= []) of
    true -> 0;
    false -> Im0
end bor UsedT),
            TReg = xa_be_a64_rcs_pick_free(Im, [9, 10, 11, 12, 13, 14, 15, 8, 7, 6, 5, 4, 3, 2, 1, 0]),
            case (TReg < 0) of
                true -> xa_be_a64_rcs_assign(al_cdr(CsList), Interf, UsedT, RemapM, DropOffM);
                false ->
                    xa_be_a64_rcs_assign(
                        al_cdr(CsList),
                        Interf,
                        (UsedT bor al_wrap((1 bsl (TReg band 63)))),
                        al_put(RemapM, Cs, TReg),
                        al_put(DropOffM, Off, Cs)
                    )
            end
    end.

%% Lookup remapped GPR id for `r` in `remap-m`, returning `r` unchanged when unmapped.
xa_be_a64_rcs_r(R, RemapM) ->
    H = maps:get(R, RemapM, nil),
    case (H =:= nil orelse H =:= []) of
        true -> R;
        false -> H
    end.

%% Substitute every GPR operand of `ins` according to `remap-m` (returns `'drop` on self-move `(mov-rr r r)`).
xa_be_a64_rcs_subst_ins(Ins, RemapM) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= bl; AlCase_1 =:= ret; AlCase_1 =:= nop; AlCase_1 =:= brk; AlCase_1 =:= 'dmb-oshld'; AlCase_1 =:= 'dmb-osh'; AlCase_1 =:= 'dmb-ishld'; AlCase_1 =:= 'dmb-ish'; AlCase_1 =:= 'dsb-ish'; AlCase_1 =:= 'dsb-sy'; AlCase_1 =:= isb; AlCase_1 =:= yield; AlCase_1 =:= clrex; AlCase_1 =:= 'fadd-d'; AlCase_1 =:= 'fsub-d'; AlCase_1 =:= 'fmul-d'; AlCase_1 =:= 'fdiv-d'; AlCase_1 =:= 'fsqrt-d'; AlCase_1 =:= 'frintm-d'; AlCase_1 =:= 'frintp-d'; AlCase_1 =:= 'frintz-d'; AlCase_1 =:= 'fmadd-d'; AlCase_1 =:= 'fmsub-d'; AlCase_1 =:= 'fcmp-d'; AlCase_1 =:= 'fcsel-d'; AlCase_1 =:= 'fmov-dd'; AlCase_1 =:= 'fadd-s'; AlCase_1 =:= 'fsub-s'; AlCase_1 =:= 'fmul-s'; AlCase_1 =:= 'fdiv-s'; AlCase_1 =:= 'fsqrt-s'; AlCase_1 =:= 'fmadd-s'; AlCase_1 =:= 'fmsub-s'; AlCase_1 =:= 'fcmp-s'; AlCase_1 =:= 'fmov-ss'; AlCase_1 =:= 'fcvt-ds'; AlCase_1 =:= 'fcvt-sd'; AlCase_1 =:= 'fcvt-sh'; AlCase_1 =:= 'fcvt-hs'; AlCase_1 =:= 'v-fcvtl-h'; AlCase_1 =:= 'v-fcvtl2-h'; AlCase_1 =:= 'v-fcvtn-h'; AlCase_1 =:= 'v-fcvtn2-h'; AlCase_1 =:= 'cnt-8b'; AlCase_1 =:= 'addv-8b'; AlCase_1 =:= 'v-mov'; AlCase_1 =:= 'v-fcvtl'; AlCase_1 =:= 'v-fcvtl2'; AlCase_1 =:= 'v-sxtl'; AlCase_1 =:= 'v-addp-d'; AlCase_1 =:= 'v-faddp-d'; AlCase_1 =:= 'v-dup-s'; AlCase_1 =:= 'v-dup-d'; AlCase_1 =:= 'v-movi0'; AlCase_1 =:= 'fmov-di'; AlCase_1 =:= 'v-add'; AlCase_1 =:= 'v-sub'; AlCase_1 =:= 'v-mul'; AlCase_1 =:= 'v-mla'; AlCase_1 =:= 'v-smin'; AlCase_1 =:= 'v-smax'; AlCase_1 =:= 'v-cmeq'; AlCase_1 =:= 'v-cmgt'; AlCase_1 =:= 'v-fadd'; AlCase_1 =:= 'v-fsub'; AlCase_1 =:= 'v-fmul'; AlCase_1 =:= 'v-fdiv'; AlCase_1 =:= 'v-fsqrt'; AlCase_1 =:= 'v-fmla'; AlCase_1 =:= 'v-fmls'; AlCase_1 =:= 'v-fcmeq'; AlCase_1 =:= 'v-fcmgt'; AlCase_1 =:= 'v-orr'; AlCase_1 =:= 'v-and'; AlCase_1 =:= 'v-eor'; AlCase_1 =:= 'v-bsl'; AlCase_1 =:= 'v-rev32'; AlCase_1 =:= 'v-sha1c'; AlCase_1 =:= 'v-sha1p'; AlCase_1 =:= 'v-sha1m'; AlCase_1 =:= 'v-sha1su0'; AlCase_1 =:= 'v-sha1h'; AlCase_1 =:= 'v-sha1su1'; AlCase_1 =:= 'v-sha256h'; AlCase_1 =:= 'v-sha256h2'; AlCase_1 =:= 'v-sha256su0'; AlCase_1 =:= 'v-sha256su1'; AlCase_1 =:= 'v-smull-h8'; AlCase_1 =:= 'v-smull2-h8'; AlCase_1 =:= 'v-smull-s4'; AlCase_1 =:= 'v-smull2-s4'; AlCase_1 =:= 'v-addp-s4'; AlCase_1 =:= 'v-saddlp-s4'; AlCase_1 =:= 'v-sdot-s4'; AlCase_1 =:= 'v-ushr'; AlCase_1 =:= 'v-usra'; AlCase_1 =:= 'v-addv'; AlCase_1 =:= 'v-sminv'; AlCase_1 =:= 'v-smaxv'; AlCase_1 =:= 'v-dup-elt' -> Ins;
        'mov-rr' -> D = xa_be_a64_rcs_r(al_nth(1, Ins), RemapM),
        S = xa_be_a64_rcs_r(al_nth(2, Ins), RemapM),
        case (D =:= S) of
            true -> drop;
            false -> ['mov-rr', D, S]
        end;
        AlCase_2 when AlCase_2 =:= blr; AlCase_2 =:= br -> [Op, xa_be_a64_rcs_r(al_nth(1, Ins), RemapM)];
        AlCase_3 when AlCase_3 =:= 'cmp-i'; AlCase_3 =:= 'cmn-i'; AlCase_3 =:= 'cmp-i12'; AlCase_3 =:= 'cmn-i12'; AlCase_3 =:= cbz; AlCase_3 =:= cbnz; AlCase_3 =:= 'cbz-far'; AlCase_3 =:= 'cbnz-far'; AlCase_3 =:= cset; AlCase_3 =:= 'adr-lbl'; AlCase_3 =:= 'fmov-xd'; AlCase_3 =:= 'fmov-xs'; AlCase_3 =:= 'fcvtzs-xd' -> [Op, xa_be_a64_rcs_r(al_nth(1, Ins), RemapM), al_nth(2, Ins)];
        'ccmp-i' -> ['ccmp-i', xa_be_a64_rcs_r(al_nth(1, Ins), RemapM), al_nth(2, Ins), al_nth(3, Ins), al_nth(4, Ins)];
        AlCase_4 when AlCase_4 =:= movz; AlCase_4 =:= movk; AlCase_4 =:= movn; AlCase_4 =:= 'tst-bm'; AlCase_4 =:= 'tst-bm0'; AlCase_4 =:= tbz; AlCase_4 =:= tbnz; AlCase_4 =:= 'tbz-far'; AlCase_4 =:= 'tbnz-far'; AlCase_4 =:= 'adr-lbl-add'; AlCase_4 =:= 'v-umov-b'; AlCase_4 =:= 'v-umov-h'; AlCase_4 =:= 'v-umov-s'; AlCase_4 =:= 'v-umov-d'; AlCase_4 =:= 'v-smov-b'; AlCase_4 =:= 'v-smov-h'; AlCase_4 =:= 'v-smov-s' -> [Op, xa_be_a64_rcs_r(al_nth(1, Ins), RemapM), al_nth(2, Ins), al_nth(3, Ins)];
        'adr-ldr-x' -> ['adr-ldr-x', xa_be_a64_rcs_r(al_nth(1, Ins), RemapM), al_nth(2, Ins)];
        'adr-str-x' -> [
            'adr-str-x',
            xa_be_a64_rcs_r(al_nth(1, Ins), RemapM),
            xa_be_a64_rcs_r(al_nth(2, Ins), RemapM),
            al_nth(3, Ins)
        ];
        AlCase_5 when AlCase_5 =:= 'mvn-r'; AlCase_5 =:= 'neg-r'; AlCase_5 =:= clz; AlCase_5 =:= rbit; AlCase_5 =:= rev; AlCase_5 =:= rev32; AlCase_5 =:= 'cmp-r'; AlCase_5 =:= 'cmp-sp'; AlCase_5 =:= 'cmp-r-asr63'; AlCase_5 =:= 'tst-r'; AlCase_5 =:= 'ldar-x'; AlCase_5 =:= 'stlr-x'; AlCase_5 =:= 'ldar-w'; AlCase_5 =:= 'stlr-w'; AlCase_5 =:= 'ldar-h'; AlCase_5 =:= 'stlr-h'; AlCase_5 =:= 'ldar-b'; AlCase_5 =:= 'stlr-b'; AlCase_5 =:= 'ldaxr-x'; AlCase_5 =:= 'ldaxr-w'; AlCase_5 =:= 'ldaxr-h'; AlCase_5 =:= 'ldaxr-b' -> [Op, xa_be_a64_rcs_r(al_nth(1, Ins), RemapM), xa_be_a64_rcs_r(al_nth(2, Ins), RemapM)];
        AlCase_6 when AlCase_6 =:= 'fmov-dx'; AlCase_6 =:= 'fmov-sx'; AlCase_6 =:= 'scvtf-dx' -> [Op, al_nth(1, Ins), xa_be_a64_rcs_r(al_nth(2, Ins), RemapM)];
        AlCase_7 when AlCase_7 =:= 'add-i'; AlCase_7 =:= 'sub-i'; AlCase_7 =:= 'add-i12'; AlCase_7 =:= 'sub-i12'; AlCase_7 =:= 'adds-i'; AlCase_7 =:= 'subs-i'; AlCase_7 =:= 'adds-i12'; AlCase_7 =:= 'subs-i12'; AlCase_7 =:= 'ror-i32'; AlCase_7 =:= 'ror-i64'; AlCase_7 =:= 'cmp-r-lsl'; AlCase_7 =:= 'cmp-r-lsr'; AlCase_7 =:= 'cmp-r-asr'; AlCase_7 =:= 'tst-r-lsl'; AlCase_7 =:= 'tst-r-lsr'; AlCase_7 =:= 'tst-r-asr'; AlCase_7 =:= 'ldr-x'; AlCase_7 =:= 'ldur-x'; AlCase_7 =:= 'ldr-w'; AlCase_7 =:= 'ldur-w'; AlCase_7 =:= 'ldrsw-x'; AlCase_7 =:= 'ldursw-x'; AlCase_7 =:= 'ldr-h'; AlCase_7 =:= 'ldur-h'; AlCase_7 =:= 'ldrsh-x'; AlCase_7 =:= 'ldursh-x'; AlCase_7 =:= 'ldr-b'; AlCase_7 =:= 'ldur-b'; AlCase_7 =:= 'ldrsb-x'; AlCase_7 =:= 'ldursb-x'; AlCase_7 =:= 'str-x'; AlCase_7 =:= 'stur-x'; AlCase_7 =:= 'str-w'; AlCase_7 =:= 'stur-w'; AlCase_7 =:= 'str-h'; AlCase_7 =:= 'stur-h'; AlCase_7 =:= 'str-b'; AlCase_7 =:= 'stur-b' -> [
            Op,
            xa_be_a64_rcs_r(al_nth(1, Ins), RemapM),
            xa_be_a64_rcs_r(al_nth(2, Ins), RemapM),
            al_nth(3, Ins)
        ];
        AlCase_8 when AlCase_8 =:= 'ldr-d'; AlCase_8 =:= 'ldur-d'; AlCase_8 =:= 'ldr-s'; AlCase_8 =:= 'ldur-s'; AlCase_8 =:= 'ldr-q'; AlCase_8 =:= 'ldur-q'; AlCase_8 =:= 'str-d'; AlCase_8 =:= 'stur-d'; AlCase_8 =:= 'str-s'; AlCase_8 =:= 'stur-s'; AlCase_8 =:= 'str-q'; AlCase_8 =:= 'stur-q' -> [Op, al_nth(1, Ins), xa_be_a64_rcs_r(al_nth(2, Ins), RemapM), al_nth(3, Ins)];
        AlCase_9 when AlCase_9 =:= 'and-bm'; AlCase_9 =:= 'and-bm0'; AlCase_9 =:= 'orr-bm'; AlCase_9 =:= 'orr-bm0'; AlCase_9 =:= 'eor-bm'; AlCase_9 =:= 'eor-bm0'; AlCase_9 =:= ubfm; AlCase_9 =:= sbfm -> [
            Op,
            xa_be_a64_rcs_r(al_nth(1, Ins), RemapM),
            xa_be_a64_rcs_r(al_nth(2, Ins), RemapM),
            al_nth(3, Ins),
            al_nth(4, Ins)
        ];
        AlCase_10 when AlCase_10 =:= 'add-r'; AlCase_10 =:= 'sub-r'; AlCase_10 =:= 'adds-r'; AlCase_10 =:= 'subs-r'; AlCase_10 =:= 'add-ext'; AlCase_10 =:= 'sub-ext'; AlCase_10 =:= 'and-r'; AlCase_10 =:= 'bic-r'; AlCase_10 =:= 'orr-r'; AlCase_10 =:= 'eor-r'; AlCase_10 =:= 'orn-r'; AlCase_10 =:= mul; AlCase_10 =:= smulh; AlCase_10 =:= umulh; AlCase_10 =:= sdiv; AlCase_10 =:= udiv; AlCase_10 =:= udiv32; AlCase_10 =:= lslv; AlCase_10 =:= lsrv; AlCase_10 =:= asrv; AlCase_10 =:= rorv; AlCase_10 =:= rorv32; AlCase_10 =:= crc32cb; AlCase_10 =:= crc32ch; AlCase_10 =:= crc32cw; AlCase_10 =:= crc32cx; AlCase_10 =:= 'stlxr-x'; AlCase_10 =:= 'stlxr-w'; AlCase_10 =:= 'stlxr-h'; AlCase_10 =:= 'stlxr-b'; AlCase_10 =:= 'casal-x'; AlCase_10 =:= 'casal-w'; AlCase_10 =:= 'casal-h'; AlCase_10 =:= 'casal-b'; AlCase_10 =:= 'ldaddal-x'; AlCase_10 =:= 'ldaddal-w'; AlCase_10 =:= 'ldaddal-h'; AlCase_10 =:= 'ldaddal-b'; AlCase_10 =:= 'swpal-x'; AlCase_10 =:= 'swpal-w'; AlCase_10 =:= 'swpal-h'; AlCase_10 =:= 'swpal-b'; AlCase_10 =:= 'ldsetal-x'; AlCase_10 =:= 'ldsetal-w'; AlCase_10 =:= 'ldclral-x'; AlCase_10 =:= 'ldclral-w' -> [
            Op,
            xa_be_a64_rcs_r(al_nth(1, Ins), RemapM),
            xa_be_a64_rcs_r(al_nth(2, Ins), RemapM),
            xa_be_a64_rcs_r(al_nth(3, Ins), RemapM)
        ];
        AlCase_11 when AlCase_11 =:= 'add-r-lsl'; AlCase_11 =:= 'add-r-lsr'; AlCase_11 =:= 'add-r-asr'; AlCase_11 =:= 'sub-r-lsl'; AlCase_11 =:= 'sub-r-lsr'; AlCase_11 =:= 'sub-r-asr'; AlCase_11 =:= 'and-r-lsl'; AlCase_11 =:= 'and-r-lsr'; AlCase_11 =:= 'and-r-asr'; AlCase_11 =:= 'orr-r-lsl'; AlCase_11 =:= 'orr-r-lsr'; AlCase_11 =:= 'orr-r-asr'; AlCase_11 =:= 'eor-r-lsl'; AlCase_11 =:= 'eor-r-lsr'; AlCase_11 =:= 'eor-r-asr'; AlCase_11 =:= csel; AlCase_11 =:= csinc; AlCase_11 =:= csinv; AlCase_11 =:= csneg; AlCase_11 =:= 'ldr-rx'; AlCase_11 =:= 'ldr-rw'; AlCase_11 =:= 'ldrsw-rx'; AlCase_11 =:= 'ldr-rh'; AlCase_11 =:= 'ldrsh-rx'; AlCase_11 =:= 'ldr-rb'; AlCase_11 =:= 'ldrsb-rx'; AlCase_11 =:= 'str-rx'; AlCase_11 =:= 'str-rw'; AlCase_11 =:= 'str-rh'; AlCase_11 =:= 'str-rb'; AlCase_11 =:= 'stp-pre'; AlCase_11 =:= 'ldp-post'; AlCase_11 =:= 'stp-off'; AlCase_11 =:= 'ldp-off' -> [
            Op,
            xa_be_a64_rcs_r(al_nth(1, Ins), RemapM),
            xa_be_a64_rcs_r(al_nth(2, Ins), RemapM),
            xa_be_a64_rcs_r(al_nth(3, Ins), RemapM),
            al_nth(4, Ins)
        ];
        AlCase_12 when AlCase_12 =:= 'ldr-rd'; AlCase_12 =:= 'ldr-rs'; AlCase_12 =:= 'ldr-rq'; AlCase_12 =:= 'str-rd'; AlCase_12 =:= 'str-rs'; AlCase_12 =:= 'str-rq' -> [
            Op,
            al_nth(1, Ins),
            xa_be_a64_rcs_r(al_nth(2, Ins), RemapM),
            xa_be_a64_rcs_r(al_nth(3, Ins), RemapM),
            al_nth(4, Ins)
        ];
        AlCase_13 when AlCase_13 =:= 'stp-d-off'; AlCase_13 =:= 'ldp-d-off'; AlCase_13 =:= 'stp-q-off'; AlCase_13 =:= 'ldp-q-off' -> [Op, al_nth(1, Ins), al_nth(2, Ins), xa_be_a64_rcs_r(al_nth(3, Ins), RemapM), al_nth(4, Ins)];
        'v-dup-gpr' -> ['v-dup-gpr', al_nth(1, Ins), al_nth(2, Ins), xa_be_a64_rcs_r(al_nth(3, Ins), RemapM)];
        AlCase_14 when AlCase_14 =:= madd; AlCase_14 =:= msub -> [
            Op,
            xa_be_a64_rcs_r(al_nth(1, Ins), RemapM),
            xa_be_a64_rcs_r(al_nth(2, Ins), RemapM),
            xa_be_a64_rcs_r(al_nth(3, Ins), RemapM),
            xa_be_a64_rcs_r(al_nth(4, Ins), RemapM)
        ];
        _ -> Ins
    end.

%% Rewrite IR applying `remap-m`, dropping saves/restores in `drop-off-m`, and splitting mixed `stp-off`/`ldp-off` pairs.
xa_be_a64_rcs_rewrite(Xs, RemapM, DropOffM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (((Op =:= 'stur-x') orelse (Op =:= 'ldur-x')) andalso
                (al_nth(2, Ins) =:= 29) andalso
                maps:is_key(al_nth(3, Ins), DropOffM)) of
                true -> xa_be_a64_rcs_rewrite(al_cdr(Xs), RemapM, DropOffM, Acc);
                false -> case (((Op =:= 'stp-off') orelse (Op =:= 'ldp-off')) andalso (al_nth(3, Ins) =:= 29)) of
                    true -> O1 = al_wrap((al_nth(4, Ins) * 8)),
                    O2 = al_wrap((O1 + 8)),
                    H1 = maps:is_key(O1, DropOffM),
                    H2 = maps:is_key(O2, DropOffM),
                    Sop = case (Op =:= 'stp-off') of
                        true -> 'stur-x';
                        false -> 'ldur-x'
                    end,
                    case (al_truthy(H1) andalso al_truthy(H2)) of
                        true -> xa_be_a64_rcs_rewrite(al_cdr(Xs), RemapM, DropOffM, Acc);
                        false -> case al_truthy(H1) of
                            true -> xa_be_a64_rcs_rewrite(
                                al_cdr(Xs),
                                RemapM,
                                DropOffM,
                                al_cons(xa_be_a64_rcs_subst_ins([Sop, al_nth(2, Ins), 29, O2], RemapM), Acc)
                            );
                            false -> case al_truthy(H2) of
                                true -> xa_be_a64_rcs_rewrite(
                                    al_cdr(Xs),
                                    RemapM,
                                    DropOffM,
                                    al_cons(xa_be_a64_rcs_subst_ins([Sop, al_nth(1, Ins), 29, O1], RemapM), Acc)
                                );
                                false -> xa_be_a64_rcs_rewrite(
                                    al_cdr(Xs),
                                    RemapM,
                                    DropOffM,
                                    al_cons(xa_be_a64_rcs_subst_ins(Ins, RemapM), Acc)
                                )
                            end
                        end
                    end;
                    false -> Rw = xa_be_a64_rcs_subst_ins(Ins, RemapM),
                    xa_be_a64_rcs_rewrite(
                        al_cdr(Xs),
                        RemapM,
                        DropOffM,
                        case (Rw =:= drop) of
                            true -> Acc;
                            false -> al_cons(Rw, Acc)
                        end
                    )
                end
            end
    end.

%% Return true if `ins` touches `x29`, `x30`, or `sp` (31 in a stack-pointer slot, allowing `xzr` in value slots).
xa_be_a64_rcs_uses_fp_sp_lr_p(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= bl; AlCase_1 =:= ret; AlCase_1 =:= nop; AlCase_1 =:= brk; AlCase_1 =:= 'dmb-oshld'; AlCase_1 =:= 'dmb-osh'; AlCase_1 =:= 'dmb-ishld'; AlCase_1 =:= 'dmb-ish'; AlCase_1 =:= 'dsb-ish'; AlCase_1 =:= 'dsb-sy'; AlCase_1 =:= isb; AlCase_1 =:= yield; AlCase_1 =:= clrex; AlCase_1 =:= 'fadd-d'; AlCase_1 =:= 'fsub-d'; AlCase_1 =:= 'fmul-d'; AlCase_1 =:= 'fdiv-d'; AlCase_1 =:= 'fsqrt-d'; AlCase_1 =:= 'frintm-d'; AlCase_1 =:= 'frintp-d'; AlCase_1 =:= 'frintz-d'; AlCase_1 =:= 'fmadd-d'; AlCase_1 =:= 'fmsub-d'; AlCase_1 =:= 'fcmp-d'; AlCase_1 =:= 'fcsel-d'; AlCase_1 =:= 'fmov-dd'; AlCase_1 =:= 'fadd-s'; AlCase_1 =:= 'fsub-s'; AlCase_1 =:= 'fmul-s'; AlCase_1 =:= 'fdiv-s'; AlCase_1 =:= 'fsqrt-s'; AlCase_1 =:= 'fmadd-s'; AlCase_1 =:= 'fmsub-s'; AlCase_1 =:= 'fcmp-s'; AlCase_1 =:= 'fmov-ss'; AlCase_1 =:= 'fcvt-ds'; AlCase_1 =:= 'fcvt-sd'; AlCase_1 =:= 'fcvt-sh'; AlCase_1 =:= 'fcvt-hs'; AlCase_1 =:= 'v-fcvtl-h'; AlCase_1 =:= 'v-fcvtl2-h'; AlCase_1 =:= 'v-fcvtn-h'; AlCase_1 =:= 'v-fcvtn2-h'; AlCase_1 =:= 'cnt-8b'; AlCase_1 =:= 'addv-8b'; AlCase_1 =:= 'v-mov'; AlCase_1 =:= 'v-fcvtl'; AlCase_1 =:= 'v-fcvtl2'; AlCase_1 =:= 'v-sxtl'; AlCase_1 =:= 'v-addp-d'; AlCase_1 =:= 'v-faddp-d'; AlCase_1 =:= 'v-dup-s'; AlCase_1 =:= 'v-dup-d'; AlCase_1 =:= 'v-movi0'; AlCase_1 =:= 'fmov-di'; AlCase_1 =:= 'v-add'; AlCase_1 =:= 'v-sub'; AlCase_1 =:= 'v-mul'; AlCase_1 =:= 'v-mla'; AlCase_1 =:= 'v-smin'; AlCase_1 =:= 'v-smax'; AlCase_1 =:= 'v-cmeq'; AlCase_1 =:= 'v-cmgt'; AlCase_1 =:= 'v-fadd'; AlCase_1 =:= 'v-fsub'; AlCase_1 =:= 'v-fmul'; AlCase_1 =:= 'v-fdiv'; AlCase_1 =:= 'v-fsqrt'; AlCase_1 =:= 'v-fmla'; AlCase_1 =:= 'v-fmls'; AlCase_1 =:= 'v-fcmeq'; AlCase_1 =:= 'v-fcmgt'; AlCase_1 =:= 'v-orr'; AlCase_1 =:= 'v-and'; AlCase_1 =:= 'v-eor'; AlCase_1 =:= 'v-bsl'; AlCase_1 =:= 'v-rev32'; AlCase_1 =:= 'v-sha1c'; AlCase_1 =:= 'v-sha1p'; AlCase_1 =:= 'v-sha1m'; AlCase_1 =:= 'v-sha1su0'; AlCase_1 =:= 'v-sha1h'; AlCase_1 =:= 'v-sha1su1'; AlCase_1 =:= 'v-sha256h'; AlCase_1 =:= 'v-sha256h2'; AlCase_1 =:= 'v-sha256su0'; AlCase_1 =:= 'v-sha256su1'; AlCase_1 =:= 'v-smull-h8'; AlCase_1 =:= 'v-smull2-h8'; AlCase_1 =:= 'v-smull-s4'; AlCase_1 =:= 'v-smull2-s4'; AlCase_1 =:= 'v-addp-s4'; AlCase_1 =:= 'v-saddlp-s4'; AlCase_1 =:= 'v-sdot-s4'; AlCase_1 =:= 'v-ushr'; AlCase_1 =:= 'v-usra'; AlCase_1 =:= 'v-addv'; AlCase_1 =:= 'v-sminv'; AlCase_1 =:= 'v-smaxv'; AlCase_1 =:= 'v-dup-elt' -> nil;
        AlCase_2 when AlCase_2 =:= 'mov-rr'; AlCase_2 =:= 'add-i'; AlCase_2 =:= 'sub-i'; AlCase_2 =:= 'add-i12'; AlCase_2 =:= 'sub-i12'; AlCase_2 =:= 'adds-i'; AlCase_2 =:= 'subs-i'; AlCase_2 =:= 'adds-i12'; AlCase_2 =:= 'subs-i12' -> ((al_nth(1, Ins) >= 29) orelse (al_nth(2, Ins) >= 29));
        AlCase_3 when AlCase_3 =:= 'add-ext'; AlCase_3 =:= 'sub-ext' -> ((al_nth(1, Ins) >= 29) orelse
            (al_nth(2, Ins) >= 29) orelse
            (al_nth(3, Ins) =:= 29) orelse
            (al_nth(3, Ins) =:= 30));
        AlCase_4 when AlCase_4 =:= 'cmp-sp'; AlCase_4 =:= 'stp-pre'; AlCase_4 =:= 'ldp-post' -> true;
        AlCase_5 when AlCase_5 =:= 'ldr-x'; AlCase_5 =:= 'ldur-x'; AlCase_5 =:= 'ldr-w'; AlCase_5 =:= 'ldur-w'; AlCase_5 =:= 'ldrsw-x'; AlCase_5 =:= 'ldursw-x'; AlCase_5 =:= 'ldr-h'; AlCase_5 =:= 'ldur-h'; AlCase_5 =:= 'ldrsh-x'; AlCase_5 =:= 'ldursh-x'; AlCase_5 =:= 'ldr-b'; AlCase_5 =:= 'ldur-b'; AlCase_5 =:= 'ldrsb-x'; AlCase_5 =:= 'ldursb-x'; AlCase_5 =:= 'str-x'; AlCase_5 =:= 'stur-x'; AlCase_5 =:= 'str-w'; AlCase_5 =:= 'stur-w'; AlCase_5 =:= 'str-h'; AlCase_5 =:= 'stur-h'; AlCase_5 =:= 'str-b'; AlCase_5 =:= 'stur-b'; AlCase_5 =:= 'ldar-x'; AlCase_5 =:= 'stlr-x'; AlCase_5 =:= 'ldar-w'; AlCase_5 =:= 'stlr-w'; AlCase_5 =:= 'ldar-h'; AlCase_5 =:= 'stlr-h'; AlCase_5 =:= 'ldar-b'; AlCase_5 =:= 'stlr-b'; AlCase_5 =:= 'ldaxr-x'; AlCase_5 =:= 'ldaxr-w'; AlCase_5 =:= 'ldaxr-h'; AlCase_5 =:= 'ldaxr-b' -> ((al_nth(1, Ins) =:= 29) orelse (al_nth(1, Ins) =:= 30) orelse (al_nth(2, Ins) >= 29));
        AlCase_6 when AlCase_6 =:= 'ldr-d'; AlCase_6 =:= 'ldur-d'; AlCase_6 =:= 'ldr-s'; AlCase_6 =:= 'ldur-s'; AlCase_6 =:= 'ldr-q'; AlCase_6 =:= 'ldur-q'; AlCase_6 =:= 'str-d'; AlCase_6 =:= 'stur-d'; AlCase_6 =:= 'str-s'; AlCase_6 =:= 'stur-s'; AlCase_6 =:= 'str-q'; AlCase_6 =:= 'stur-q' -> (al_nth(2, Ins) >= 29);
        AlCase_7 when AlCase_7 =:= 'ldr-rx'; AlCase_7 =:= 'ldr-rw'; AlCase_7 =:= 'ldrsw-rx'; AlCase_7 =:= 'ldr-rh'; AlCase_7 =:= 'ldrsh-rx'; AlCase_7 =:= 'ldr-rb'; AlCase_7 =:= 'ldrsb-rx'; AlCase_7 =:= 'str-rx'; AlCase_7 =:= 'str-rw'; AlCase_7 =:= 'str-rh'; AlCase_7 =:= 'str-rb' -> ((al_nth(1, Ins) =:= 29) orelse
            (al_nth(1, Ins) =:= 30) orelse
            (al_nth(2, Ins) >= 29) orelse
            (al_nth(3, Ins) >= 29));
        AlCase_8 when AlCase_8 =:= 'ldr-rd'; AlCase_8 =:= 'ldr-rs'; AlCase_8 =:= 'ldr-rq'; AlCase_8 =:= 'str-rd'; AlCase_8 =:= 'str-rs'; AlCase_8 =:= 'str-rq' -> ((al_nth(2, Ins) >= 29) orelse (al_nth(3, Ins) >= 29));
        AlCase_9 when AlCase_9 =:= 'stp-off'; AlCase_9 =:= 'ldp-off'; AlCase_9 =:= 'casal-x'; AlCase_9 =:= 'casal-w'; AlCase_9 =:= 'casal-h'; AlCase_9 =:= 'casal-b'; AlCase_9 =:= 'ldaddal-x'; AlCase_9 =:= 'ldaddal-w'; AlCase_9 =:= 'ldaddal-h'; AlCase_9 =:= 'ldaddal-b'; AlCase_9 =:= 'swpal-x'; AlCase_9 =:= 'swpal-w'; AlCase_9 =:= 'swpal-h'; AlCase_9 =:= 'swpal-b'; AlCase_9 =:= 'ldsetal-x'; AlCase_9 =:= 'ldsetal-w'; AlCase_9 =:= 'ldclral-x'; AlCase_9 =:= 'ldclral-w' -> ((al_nth(1, Ins) =:= 29) orelse
            (al_nth(1, Ins) =:= 30) orelse
            (al_nth(2, Ins) =:= 29) orelse
            (al_nth(2, Ins) =:= 30) orelse
            (al_nth(3, Ins) >= 29));
        AlCase_10 when AlCase_10 =:= 'stp-d-off'; AlCase_10 =:= 'ldp-d-off'; AlCase_10 =:= 'stp-q-off'; AlCase_10 =:= 'ldp-q-off' -> (al_nth(3, Ins) >= 29);
        AlCase_11 when AlCase_11 =:= movz; AlCase_11 =:= movk; AlCase_11 =:= movn; AlCase_11 =:= 'adr-lbl'; AlCase_11 =:= 'adr-lbl-add'; AlCase_11 =:= 'adr-ldr-x'; AlCase_11 =:= cset; AlCase_11 =:= cbz; AlCase_11 =:= cbnz; AlCase_11 =:= 'cbz-far'; AlCase_11 =:= 'cbnz-far'; AlCase_11 =:= tbz; AlCase_11 =:= tbnz; AlCase_11 =:= 'tbz-far'; AlCase_11 =:= 'tbnz-far'; AlCase_11 =:= 'cmp-i'; AlCase_11 =:= 'cmn-i'; AlCase_11 =:= 'cmp-i12'; AlCase_11 =:= 'cmn-i12'; AlCase_11 =:= 'ccmp-i'; AlCase_11 =:= 'tst-bm'; AlCase_11 =:= 'tst-bm0'; AlCase_11 =:= br; AlCase_11 =:= 'fmov-xd'; AlCase_11 =:= 'fmov-xs'; AlCase_11 =:= 'fcvtzs-xd'; AlCase_11 =:= 'v-umov-b'; AlCase_11 =:= 'v-umov-h'; AlCase_11 =:= 'v-umov-s'; AlCase_11 =:= 'v-umov-d'; AlCase_11 =:= 'v-smov-b'; AlCase_11 =:= 'v-smov-h'; AlCase_11 =:= 'v-smov-s' -> ((al_nth(1, Ins) =:= 29) orelse (al_nth(1, Ins) =:= 30));
        blr -> true;
        AlCase_12 when AlCase_12 =:= 'mvn-r'; AlCase_12 =:= 'neg-r'; AlCase_12 =:= clz; AlCase_12 =:= rbit; AlCase_12 =:= rev; AlCase_12 =:= rev32; AlCase_12 =:= 'ror-i32'; AlCase_12 =:= 'ror-i64'; AlCase_12 =:= 'and-bm'; AlCase_12 =:= 'and-bm0'; AlCase_12 =:= 'orr-bm'; AlCase_12 =:= 'orr-bm0'; AlCase_12 =:= 'eor-bm'; AlCase_12 =:= 'eor-bm0'; AlCase_12 =:= ubfm; AlCase_12 =:= sbfm; AlCase_12 =:= 'cmp-r'; AlCase_12 =:= 'cmp-r-asr63'; AlCase_12 =:= 'cmp-r-lsl'; AlCase_12 =:= 'cmp-r-lsr'; AlCase_12 =:= 'cmp-r-asr'; AlCase_12 =:= 'tst-r'; AlCase_12 =:= 'tst-r-lsl'; AlCase_12 =:= 'tst-r-lsr'; AlCase_12 =:= 'tst-r-asr'; AlCase_12 =:= 'adr-str-x' -> ((al_nth(1, Ins) =:= 29) orelse
            (al_nth(1, Ins) =:= 30) orelse
            (al_nth(2, Ins) =:= 29) orelse
            (al_nth(2, Ins) =:= 30));
        AlCase_13 when AlCase_13 =:= 'fmov-dx'; AlCase_13 =:= 'fmov-sx'; AlCase_13 =:= 'scvtf-dx' -> ((al_nth(2, Ins) =:= 29) orelse (al_nth(2, Ins) =:= 30));
        'v-dup-gpr' -> ((al_nth(3, Ins) =:= 29) orelse (al_nth(3, Ins) =:= 30));
        AlCase_14 when AlCase_14 =:= 'add-r'; AlCase_14 =:= 'sub-r'; AlCase_14 =:= 'adds-r'; AlCase_14 =:= 'subs-r'; AlCase_14 =:= 'add-r-lsl'; AlCase_14 =:= 'add-r-lsr'; AlCase_14 =:= 'add-r-asr'; AlCase_14 =:= 'sub-r-lsl'; AlCase_14 =:= 'sub-r-lsr'; AlCase_14 =:= 'sub-r-asr'; AlCase_14 =:= 'and-r'; AlCase_14 =:= 'bic-r'; AlCase_14 =:= 'orr-r'; AlCase_14 =:= 'eor-r'; AlCase_14 =:= 'orn-r'; AlCase_14 =:= 'and-r-lsl'; AlCase_14 =:= 'and-r-lsr'; AlCase_14 =:= 'and-r-asr'; AlCase_14 =:= 'orr-r-lsl'; AlCase_14 =:= 'orr-r-lsr'; AlCase_14 =:= 'orr-r-asr'; AlCase_14 =:= 'eor-r-lsl'; AlCase_14 =:= 'eor-r-lsr'; AlCase_14 =:= 'eor-r-asr'; AlCase_14 =:= mul; AlCase_14 =:= smulh; AlCase_14 =:= umulh; AlCase_14 =:= sdiv; AlCase_14 =:= udiv; AlCase_14 =:= udiv32; AlCase_14 =:= lslv; AlCase_14 =:= lsrv; AlCase_14 =:= asrv; AlCase_14 =:= rorv; AlCase_14 =:= rorv32; AlCase_14 =:= csel; AlCase_14 =:= csinc; AlCase_14 =:= csinv; AlCase_14 =:= csneg; AlCase_14 =:= 'stlxr-x'; AlCase_14 =:= 'stlxr-w'; AlCase_14 =:= 'stlxr-h'; AlCase_14 =:= 'stlxr-b' -> ((al_nth(1, Ins) =:= 29) orelse
            (al_nth(1, Ins) =:= 30) orelse
            (al_nth(2, Ins) =:= 29) orelse
            (al_nth(2, Ins) =:= 30) orelse
            (al_nth(3, Ins) =:= 29) orelse
            (al_nth(3, Ins) =:= 30));
        AlCase_15 when AlCase_15 =:= madd; AlCase_15 =:= msub -> ((al_nth(1, Ins) =:= 29) orelse
            (al_nth(1, Ins) =:= 30) orelse
            (al_nth(2, Ins) =:= 29) orelse
            (al_nth(2, Ins) =:= 30) orelse
            (al_nth(3, Ins) =:= 29) orelse
            (al_nth(3, Ins) =:= 30) orelse
            (al_nth(4, Ins) =:= 29) orelse
            (al_nth(4, Ins) =:= 30));
        _ -> true
    end.

%% Advance past optional canonical `sub sp` instructions `(sub-i|sub-i12 31 31 _)` right after `(mov-rr 29 31)`.
xa_be_a64_rcs_skip_subsp(Xs) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        (al_car(al_car(Xs)) =:= 'sub-i12') andalso
        (al_nth(1, al_car(Xs)) =:= 31) andalso
        (al_nth(2, al_car(Xs)) =:= 31)) of
        true -> R1 = al_cdr(Xs),
        case ((is_list(R1) andalso R1 =/= []) andalso
            (al_car(al_car(R1)) =:= 'sub-i') andalso
            (al_nth(1, al_car(R1)) =:= 31) andalso
            (al_nth(2, al_car(R1)) =:= 31)) of
            true -> al_cdr(R1);
            false -> R1
        end;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            (al_car(al_car(Xs)) =:= 'sub-i') andalso
            (al_nth(1, al_car(Xs)) =:= 31) andalso
            (al_nth(2, al_car(Xs)) =:= 31)) of
            true -> al_cdr(Xs);
            false -> Xs
        end
    end.

%% Check whether an uncounted leaf IR list uses `x29`/`x30`/`sp` ONLY in canonical prologue/epilogue and entry stack guard.
xa_be_a64_rcs_can_strip_frame_p(Xs, SeenPro) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> SeenPro;
        false ->
            Ins = al_car(Xs),
            case ((not al_truthy(SeenPro)) andalso al_truthy(xa_be_a64_tier2_in_p(Xs))) of
                true -> nil;
                false -> case (Ins =:= ['cmp-sp', 31, 16]) of
                    true -> xa_be_a64_rcs_can_strip_frame_p(al_cdr(Xs), SeenPro);
                    false -> case ((not al_truthy(SeenPro)) andalso
                        (Ins =:= ['stp-pre', 29, 30, 31, -2]) andalso
                        al_pairp(al_cdr(Xs)) andalso
                        (al_nth(1, Xs) =:= ['mov-rr', 29, 31])) of
                        true -> AfterSp = xa_be_a64_rcs_skip_subsp(al_cdr(al_cdr(Xs))),
                        case ((is_list(AfterSp) andalso AfterSp =/= []) andalso (al_car(AfterSp) =:= ['stur-x', 31, 29, -8])) of
                            true -> xa_be_a64_rcs_can_strip_frame_p(al_cdr(AfterSp), true);
                            false -> nil
                        end;
                        false -> case (al_truthy(SeenPro) andalso
                            (Ins =:= ['mov-rr', 31, 29]) andalso
                            al_pairp(al_cdr(Xs)) andalso
                            (al_nth(1, Xs) =:= ['ldp-post', 29, 30, 31, 2])) of
                            true -> xa_be_a64_rcs_can_strip_frame_p(al_cdr(al_cdr(Xs)), true);
                            false -> case (al_car(Ins) =:= bl) of
                                true -> case (al_truthy(xa_be_a64_peep_noreturn_trap_p(al_nth(1, Ins))) andalso
                                    al_pairp(al_cdr(Xs)) andalso
                                    (al_car(al_car(al_cdr(Xs))) =:= brk)) of
                                    true -> xa_be_a64_rcs_can_strip_frame_p(al_cdr(Xs), SeenPro);
                                    false -> nil
                                end;
                                false -> case al_truthy(xa_be_a64_rcs_uses_fp_sp_lr_p(Ins)) of
                                    true -> nil;
                                    false -> xa_be_a64_rcs_can_strip_frame_p(al_cdr(Xs), SeenPro)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Strip canonical uncounted prologue/epilogues, adding minimal `(stp-pre 29 30 31 -2) (mov-rr 29 31)` before any cold trap `bl`.
xa_be_a64_rcs_strip_frame(Xs, SeenPro, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            case ((not al_truthy(SeenPro)) andalso
                (Ins =:= ['stp-pre', 29, 30, 31, -2]) andalso
                al_pairp(al_cdr(Xs)) andalso
                (al_nth(1, Xs) =:= ['mov-rr', 29, 31])) of
                true -> AfterSp = xa_be_a64_rcs_skip_subsp(al_cdr(al_cdr(Xs))),
                xa_be_a64_rcs_strip_frame(al_cdr(AfterSp), true, Acc);
                false -> case (al_truthy(SeenPro) andalso
                    (Ins =:= ['mov-rr', 31, 29]) andalso
                    al_pairp(al_cdr(Xs)) andalso
                    (al_nth(1, Xs) =:= ['ldp-post', 29, 30, 31, 2])) of
                    true -> xa_be_a64_rcs_strip_frame(al_cdr(al_cdr(Xs)), true, Acc);
                    false -> case (al_car(Ins) =:= bl) of
                        true -> xa_be_a64_rcs_strip_frame(
                            al_cdr(Xs),
                            SeenPro,
                            [Ins | [['mov-rr', 29, 31] | al_cons(['stp-pre', 29, 30, 31, -2], Acc)]]
                        );
                        false -> xa_be_a64_rcs_strip_frame(al_cdr(Xs), SeenPro, al_cons(Ins, Acc))
                    end
                end
            end
    end.

%% True when `lbl` is a known noreturn runtime error/trap target that never returns to clobber `[x28 + 512..]`.
% local
xa_be_a64_tc_ovf_noreturn_p(Lbl) ->
    (is_list(Lbl) andalso
        (not (Lbl =:= "rt_err_i64_msg")) andalso
        (((al_len(Lbl) > 7) andalso (al_sub(Lbl, 0, 7) =:= "rt_err_")) orelse
            (Lbl =:= "rt_prim_oob") orelse
            (Lbl =:= "rt_prim_oob_val") orelse
            (Lbl =:= "rt_div_zero") orelse
            (Lbl =:= "rt_fx_ovf") orelse
            (Lbl =:= "rt_sb_cap_err") orelse
            (Lbl =:= "rt_sb_stack_err") orelse
            (Lbl =:= "rt_sandbox_fuel_err") orelse
            (Lbl =:= "rt_gc_oom") orelse
            (Lbl =:= "rt_fatal_str") orelse
            (Lbl =:= "rt_b_error"))).

%% True when `ins` touches `x28` (reg 28) outside safe `[x28 + off]` loads, `[x28 + off<512]` stores, or noreturn `bl`.
% local
xa_be_a64_tc_ovf_bad_x28_p(Op, Ins) ->
    case (Op =:= bl) of
        true -> nil;
        false -> case (Op =:= 'ldr-x') of
            true -> (al_nth(1, Ins) =:= 28);
            false -> case (Op =:= 'str-x') of
                true -> ((al_nth(1, Ins) =:= 28) orelse ((al_nth(2, Ins) =:= 28) andalso (al_nth(3, Ins) >= 512)));
                false -> Ud = xa_be_a64_peep_live_ud(Ins, 469766143, 469762049, nil),
                U = (Ud band 536870911),
                D = (Ud bsr 29),
                ((not ((U band 268435456) =:= 0)) orelse (not ((D band 268435456) =:= 0)))
            end
        end
    end.

%% Build local CFG adjacency map `lbl -> succ-lbls` for AArch64 IR acyclicity checking.
% local
xa_be_a64_tc_ovf_cfg_build(Xs, CurLbl, Defs, SuccsM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> SuccsM;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case Op of
                lbl -> Nlbl = al_nth(1, Ins),
                Sm1 = case (CurLbl =:= nil orelse CurLbl =:= []) of
                    true -> SuccsM;
                    false -> al_put(SuccsM, CurLbl, al_cons(Nlbl, maps:get(CurLbl, SuccsM, nil)))
                end,
                xa_be_a64_tc_ovf_cfg_build(R1, Nlbl, Defs, Sm1);
                AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far' -> Tgt = al_nth(1, Ins),
                Sm1_1 = case ((not (CurLbl =:= nil orelse CurLbl =:= [])) andalso maps:is_key(Tgt, Defs)) of
                    true -> al_put(SuccsM, CurLbl, al_cons(Tgt, maps:get(CurLbl, SuccsM, nil)));
                    false -> SuccsM
                end,
                xa_be_a64_tc_ovf_cfg_build(R1, nil, Defs, Sm1_1);
                AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= 'bcond-far'; AlCase_2 =:= cbz; AlCase_2 =:= 'cbz-far'; AlCase_2 =:= cbnz; AlCase_2 =:= 'cbnz-far'; AlCase_2 =:= tbz; AlCase_2 =:= 'tbz-far'; AlCase_2 =:= tbnz; AlCase_2 =:= 'tbnz-far' -> Tgt_1 = case ((Op =:= tbz) orelse (Op =:= 'tbz-far') orelse (Op =:= tbnz) orelse (Op =:= 'tbnz-far')) of
                    true -> al_nth(3, Ins);
                    false -> al_nth(2, Ins)
                end,
                Sm1_2 = case ((not (CurLbl =:= nil orelse CurLbl =:= [])) andalso maps:is_key(Tgt_1, Defs)) of
                    true -> al_put(SuccsM, CurLbl, al_cons(Tgt_1, maps:get(CurLbl, SuccsM, nil)));
                    false -> SuccsM
                end,
                xa_be_a64_tc_ovf_cfg_build(R1, CurLbl, Defs, Sm1_2);
                AlCase_3 when AlCase_3 =:= ret; AlCase_3 =:= brk; AlCase_3 =:= bl -> xa_be_a64_tc_ovf_cfg_build(R1, nil, Defs, SuccsM);
                _ -> xa_be_a64_tc_ovf_cfg_build(R1, CurLbl, Defs, SuccsM)
            end
    end.

%% Whole-function fail-closed safety scan for AArch64 acyclic call-free direct-TC overflow-arg reads.
% local
xa_be_a64_tc_ovf_scan(Xs, Defs, RefLbls, WrCnt, BadSlot, HasOvf) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case al_truthy(HasOvf) of
                true -> [Defs, RefLbls, WrCnt, BadSlot];
                false -> nil
            end;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= blr) orelse (Op =:= br) orelse (Op =:= svc)) of
                true -> nil;
                false -> case ((Op =:= bl) andalso (not al_truthy(xa_be_a64_tc_ovf_noreturn_p(al_nth(1, Ins))))) of
                    true -> nil;
                    false -> case al_truthy(xa_be_a64_tc_ovf_bad_x28_p(Op, Ins)) of
                        true -> nil;
                        false -> case (Op =:= lbl) of
                            true -> xa_be_a64_tc_ovf_scan(R1, al_put(Defs, al_nth(1, Ins), true), RefLbls, WrCnt, BadSlot, HasOvf);
                            false -> case ((Op =:= b) orelse (Op =:= 'b-far')) of
                                true -> Tgt = al_nth(1, Ins),
                                case ((not is_list(Tgt)) orelse
                                    al_truthy(xa_be_a64_tc_ovf_noreturn_p(Tgt)) orelse
                                    ((al_len(Tgt) > 0) andalso (al_sub(Tgt, 0, 1) =:= "."))) of
                                    true -> xa_be_a64_tc_ovf_scan(R1, Defs, al_put(RefLbls, Tgt, true), WrCnt, BadSlot, HasOvf);
                                    false -> nil
                                end;
                                false -> case ((Op =:= bcond) orelse
                                    (Op =:= 'bcond-far') orelse
                                    (Op =:= cbz) orelse
                                    (Op =:= 'cbz-far') orelse
                                    (Op =:= cbnz) orelse
                                    (Op =:= 'cbnz-far') orelse
                                    (Op =:= tbz) orelse
                                    (Op =:= 'tbz-far') orelse
                                    (Op =:= tbnz) orelse
                                    (Op =:= 'tbnz-far')) of
                                    true -> Tgt_1 = case ((Op =:= tbz) orelse (Op =:= 'tbz-far') orelse (Op =:= tbnz) orelse (Op =:= 'tbnz-far')) of
                                        true -> al_nth(3, Ins);
                                        false -> al_nth(2, Ins)
                                    end,
                                    xa_be_a64_tc_ovf_scan(R1, Defs, al_put(RefLbls, Tgt_1, true), WrCnt, BadSlot, HasOvf);
                                    false -> case ((Op =:= 'ldr-x') andalso (al_nth(2, Ins) =:= 28) andalso (al_nth(3, Ins) >= 512)) of
                                        true -> xa_be_a64_tc_ovf_scan(R1, Defs, RefLbls, WrCnt, BadSlot, true);
                                        false -> case ((Ins =:= ['stp-pre', 29, 30, 31, -2]) orelse
                                            (Ins =:= ['mov-rr', 29, 31]) orelse
                                            (Ins =:= ['mov-rr', 31, 29]) orelse
                                            (Ins =:= ['ldp-post', 29, 30, 31, 2]) orelse
                                            (Ins =:= ['cmp-sp', 31, 16]) orelse
                                            (((Op =:= 'sub-i') orelse (Op =:= 'sub-i12')) andalso
                                                (al_nth(1, Ins) =:= 31) andalso
                                                (al_nth(2, Ins) =:= 31))) of
                                            true -> xa_be_a64_tc_ovf_scan(R1, Defs, RefLbls, WrCnt, BadSlot, HasOvf);
                                            false -> case (((Op =:= 'stp-off') orelse (Op =:= 'ldp-off')) andalso
                                                (al_nth(3, Ins) =:= 29) andalso
                                                (al_nth(4, Ins) < 0)) of
                                                true -> D0 = al_wrap((al_nth(4, Ins) * 8)),
                                                Bs1 = al_put(al_put(BadSlot, D0, true), al_wrap((D0 + 8)), true),
                                                xa_be_a64_tc_ovf_scan(R1, Defs, RefLbls, WrCnt, Bs1, HasOvf);
                                                false -> case ((Op =:= 'stur-x') andalso (al_nth(2, Ins) =:= 29) andalso (al_nth(3, Ins) < 0)) of
                                                    true -> Disp = al_nth(3, Ins),
                                                    case ((al_nth(1, Ins) =:= 29) orelse (not ((Disp band 7) =:= 0))) of
                                                        true -> nil;
                                                        false ->
                                                            Prev = maps:get(Disp, WrCnt, nil),
                                                            xa_be_a64_tc_ovf_scan(
                                                                R1,
                                                                Defs,
                                                                RefLbls,
                                                                al_put(WrCnt, Disp, case (Prev =:= nil orelse Prev =:= []) of
                                                                    true -> 1;
                                                                    false -> al_wrap((Prev + 1))
                                                                end),
                                                                BadSlot,
                                                                HasOvf
                                                            )
                                                    end;
                                                    false -> case ((Op =:= 'ldur-x') andalso (al_nth(2, Ins) =:= 29) andalso (al_nth(3, Ins) < 0)) of
                                                        true -> case ((al_nth(1, Ins) =:= 29) orelse (not ((al_nth(3, Ins) band 7) =:= 0))) of
                                                            true -> nil;
                                                            false -> xa_be_a64_tc_ovf_scan(R1, Defs, RefLbls, WrCnt, BadSlot, HasOvf)
                                                        end;
                                                        false -> case ((Op =:= 'sub-i') andalso
                                                            (al_nth(2, Ins) =:= 29) andalso
                                                            (al_nth(3, Ins) > 256) andalso
                                                            (al_nth(3, Ins) =< 4095) andalso
                                                            ((al_nth(3, Ins) band 7) =:= 0) andalso
                                                            (not (al_nth(1, Ins) =:= 29)) andalso
                                                            (is_list(R1) andalso R1 =/= [])) of
                                                            true -> Areg = al_nth(1, Ins),
                                                            Disp_1 = al_wrap((0 - al_nth(3, Ins))),
                                                            Nx = al_car(R1),
                                                            Nop = al_car(Nx),
                                                            case ((Nop =:= 'str-x') andalso
                                                                (Areg =:= 17) andalso
                                                                (al_nth(2, Nx) =:= 17) andalso
                                                                (al_nth(3, Nx) =:= 0) andalso
                                                                (not (al_nth(1, Nx) =:= 17)) andalso
                                                                (not (al_nth(1, Nx) =:= 29)) andalso
                                                                (not (al_nth(1, Nx) =:= 28))) of
                                                                true -> Prev_1 = maps:get(Disp_1, WrCnt, nil),
                                                                xa_be_a64_tc_ovf_scan(
                                                                    al_cdr(R1),
                                                                    Defs,
                                                                    RefLbls,
                                                                    al_put(WrCnt, Disp_1, case (Prev_1 =:= nil orelse Prev_1 =:= []) of
                                                                        true -> 1;
                                                                        false -> al_wrap((Prev_1 + 1))
                                                                    end),
                                                                    BadSlot,
                                                                    HasOvf
                                                                );
                                                                false -> case ((Nop =:= 'ldr-x') andalso
                                                                    (al_nth(2, Nx) =:= Areg) andalso
                                                                    (al_nth(3, Nx) =:= 0) andalso
                                                                    ((Areg =:= 17) orelse (Areg =:= al_nth(1, Nx))) andalso
                                                                    (not (al_nth(1, Nx) =:= 29)) andalso
                                                                    (not (al_nth(1, Nx) =:= 28))) of
                                                                    true -> xa_be_a64_tc_ovf_scan(al_cdr(R1), Defs, RefLbls, WrCnt, BadSlot, HasOvf);
                                                                    false -> nil
                                                                end
                                                            end;
                                                            false -> case al_truthy(xa_be_a64_rcs_uses_fp_sp_lr_p(Ins)) of
                                                                true -> nil;
                                                                false -> xa_be_a64_tc_ovf_scan(R1, Defs, RefLbls, WrCnt, BadSlot, HasOvf)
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
                end
            end
    end.

%% Walk the straight-line entry dominator prefix to map single-write `[x29+disp]` overflow spill slots to `[x28+off]`.
% local
xa_be_a64_tc_ovf_find_slots(Xs, RefLbls, WrCnt, BadSlot, RegM, SlotM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> SlotM;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= b) orelse (Op =:= 'b-far') orelse (Op =:= bl) orelse (Op =:= ret) orelse (Op =:= brk)) of
                true -> SlotM;
                false -> case ((Op =:= lbl) andalso maps:is_key(al_nth(1, Ins), RefLbls)) of
                    true -> SlotM;
                    false -> case ((Op =:= 'ldr-x') andalso (al_nth(2, Ins) =:= 28) andalso (al_nth(3, Ins) >= 512)) of
                        true -> xa_be_a64_tc_ovf_find_slots(
                            R1,
                            RefLbls,
                            WrCnt,
                            BadSlot,
                            al_put(RegM, al_nth(1, Ins), al_nth(3, Ins)),
                            SlotM
                        );
                        false -> case ((Op =:= 'ldur-x') andalso (al_nth(2, Ins) =:= 29) andalso maps:is_key(al_nth(3, Ins), SlotM)) of
                            true -> xa_be_a64_tc_ovf_find_slots(
                                R1,
                                RefLbls,
                                WrCnt,
                                BadSlot,
                                al_put(RegM, al_nth(1, Ins), maps:get(al_nth(3, Ins), SlotM, nil)),
                                SlotM
                            );
                            false -> case (Op =:= 'mov-rr') of
                                true -> Dst = al_nth(1, Ins),
                                Src = al_nth(2, Ins),
                                Rm1 = case maps:is_key(Src, RegM) of
                                    true -> al_put(RegM, Dst, maps:get(Src, RegM, nil));
                                    false -> maps:remove(Dst, RegM)
                                end,
                                xa_be_a64_tc_ovf_find_slots(R1, RefLbls, WrCnt, BadSlot, Rm1, SlotM);
                                false -> case ((Op =:= 'stur-x') andalso (al_nth(2, Ins) =:= 29) andalso (al_nth(3, Ins) < 0)) of
                                    true -> Disp = al_nth(3, Ins),
                                    Src_1 = al_nth(1, Ins),
                                    Sm1 = case ((not maps:is_key(Disp, BadSlot)) andalso
                                        (maps:get(Disp, WrCnt, nil) =:= 1) andalso
                                        maps:is_key(Src_1, RegM)) of
                                        true -> al_put(SlotM, Disp, maps:get(Src_1, RegM, nil));
                                        false -> SlotM
                                    end,
                                    xa_be_a64_tc_ovf_find_slots(R1, RefLbls, WrCnt, BadSlot, RegM, Sm1);
                                    false -> case ((Op =:= 'sub-i') andalso
                                        (al_nth(1, Ins) =:= 17) andalso
                                        (al_nth(2, Ins) =:= 29) andalso
                                        (al_nth(3, Ins) > 256) andalso
                                        (is_list(R1) andalso R1 =/= []) andalso
                                        (al_car(al_car(R1)) =:= 'str-x') andalso
                                        (al_nth(2, al_car(R1)) =:= 17) andalso
                                        (al_nth(3, al_car(R1)) =:= 0)) of
                                        true -> Disp_1 = al_wrap((0 - al_nth(3, Ins))),
                                        Src_2 = al_nth(1, al_car(R1)),
                                        Sm1_1 = case ((not maps:is_key(Disp_1, BadSlot)) andalso
                                            (maps:get(Disp_1, WrCnt, nil) =:= 1) andalso
                                            maps:is_key(Src_2, RegM)) of
                                            true -> al_put(SlotM, Disp_1, maps:get(Src_2, RegM, nil));
                                            false -> SlotM
                                        end,
                                        xa_be_a64_tc_ovf_find_slots(al_cdr(R1), RefLbls, WrCnt, BadSlot, maps:remove(17, RegM), Sm1_1);
                                        false -> Ud = xa_be_a64_peep_live_ud(Ins, 469766143, 469762049, nil),
                                        D = (Ud bsr 29),
                                        case (D =:= 0) of
                                            true -> xa_be_a64_tc_ovf_find_slots(R1, RefLbls, WrCnt, BadSlot, RegM, SlotM);
                                            false ->
                                                Rm1_1 = case (is_number(al_nth(1, Ins)) andalso
                                                    (al_nth(1, Ins) >= 0) andalso
                                                    (al_nth(1, Ins) =< 30) andalso
                                                    (D =:= al_wrap((1 bsl (al_nth(1, Ins) band 63))))) of
                                                    true -> maps:remove(al_nth(1, Ins), RegM);
                                                    false -> #{}
                                                end,
                                                xa_be_a64_tc_ovf_find_slots(R1, RefLbls, WrCnt, BadSlot, Rm1_1, SlotM)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% True when scratch `x16` is overwritten or dead before any read in `xs` (straight-line check).
% local
xa_be_a64_x16_dead_at_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= ret) orelse (Op =:= brk) orelse (Op =:= b) orelse (Op =:= 'b-far')) of
                true -> true;
                false -> case ((Op =:= 'ldr-x') andalso (al_nth(1, Ins) =:= 16) andalso (not (al_nth(2, Ins) =:= 16))) of
                    true -> true;
                    false -> case ((Op =:= 'str-x') andalso (al_nth(1, Ins) =:= 31) andalso (al_nth(2, Ins) =:= 28)) of
                        true -> xa_be_a64_x16_dead_at_p(al_cdr(Xs));
                        false -> case ((Op =:= lbl) orelse
                            (Op =:= bcond) orelse
                            (Op =:= 'bcond-far') orelse
                            (Op =:= cbz) orelse
                            (Op =:= 'cbz-far') orelse
                            (Op =:= cbnz) orelse
                            (Op =:= 'cbnz-far') orelse
                            (Op =:= tbz) orelse
                            (Op =:= 'tbz-far') orelse
                            (Op =:= tbnz) orelse
                            (Op =:= 'tbnz-far') orelse
                            (Op =:= bl)) of
                            true -> nil;
                            false -> Ud = xa_be_a64_peep_live_ud(Ins, 469766143, 469762049, nil),
                            U = (Ud band 536870911),
                            D = (Ud bsr 29),
                            case (not ((U band 65536) =:= 0)) of
                                true -> nil;
                                false -> case (not ((D band 65536) =:= 0)) of
                                    true -> true;
                                    false -> xa_be_a64_x16_dead_at_p(al_cdr(Xs))
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Drop single-write `[x28+512..] -> [x29+disp]` entry copies and rewrite every `[x29+disp]` read directly to `ldr-x rd, [x28, #off]`.
% local
xa_be_a64_tc_ovf_rewrite(Xs, SlotM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= 'ldr-x') andalso
                (al_nth(1, Ins) =:= 16) andalso
                (al_nth(2, Ins) =:= 28) andalso
                (al_nth(3, Ins) >= 512) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                al_truthy(begin
                    N1 = al_car(R1),
                    ((al_car(N1) =:= 'stur-x') andalso
                        (al_nth(1, N1) =:= 16) andalso
                        (al_nth(2, N1) =:= 29) andalso
                        maps:is_key(al_nth(3, N1), SlotM))
                end) andalso
                al_truthy(xa_be_a64_x16_dead_at_p(al_cdr(R1)))) of
                true -> xa_be_a64_tc_ovf_rewrite(al_cdr(R1), SlotM, Acc);
                false -> case ((Op =:= 'ldr-x') andalso
                    (al_nth(1, Ins) =:= 16) andalso
                    (al_nth(2, Ins) =:= 28) andalso
                    (al_nth(3, Ins) >= 512) andalso
                    (is_list(R1) andalso R1 =/= []) andalso
                    al_pairp(al_cdr(R1)) andalso
                    al_truthy(begin
                        N1_1 = al_car(R1),
                        N2 = al_car(al_cdr(R1)),
                        ((al_car(N1_1) =:= 'sub-i') andalso
                            (al_nth(1, N1_1) =:= 17) andalso
                            (al_nth(2, N1_1) =:= 29) andalso
                            maps:is_key(al_wrap((0 - al_nth(3, N1_1))), SlotM) andalso
                            (al_car(N2) =:= 'str-x') andalso
                            (al_nth(1, N2) =:= 16) andalso
                            (al_nth(2, N2) =:= 17) andalso
                            (al_nth(3, N2) =:= 0))
                    end) andalso
                    al_truthy(xa_be_a64_x16_dead_at_p(al_cdr(al_cdr(R1))))) of
                    true -> xa_be_a64_tc_ovf_rewrite(al_cdr(al_cdr(R1)), SlotM, Acc);
                    false -> case ((Op =:= 'stur-x') andalso (al_nth(2, Ins) =:= 29) andalso maps:is_key(al_nth(3, Ins), SlotM)) of
                        true -> xa_be_a64_tc_ovf_rewrite(R1, SlotM, Acc);
                        false -> case ((Op =:= 'sub-i') andalso
                            (al_nth(1, Ins) =:= 17) andalso
                            (al_nth(2, Ins) =:= 29) andalso
                            maps:is_key(al_wrap((0 - al_nth(3, Ins))), SlotM) andalso
                            (is_list(R1) andalso R1 =/= []) andalso
                            (al_car(al_car(R1)) =:= 'str-x') andalso
                            (al_nth(2, al_car(R1)) =:= 17) andalso
                            (al_nth(3, al_car(R1)) =:= 0)) of
                            true -> xa_be_a64_tc_ovf_rewrite(al_cdr(R1), SlotM, Acc);
                            false -> case ((Op =:= 'ldur-x') andalso (al_nth(2, Ins) =:= 29) andalso maps:is_key(al_nth(3, Ins), SlotM)) of
                                true -> xa_be_a64_tc_ovf_rewrite(
                                    R1,
                                    SlotM,
                                    al_cons(['ldr-x', al_nth(1, Ins), 28, maps:get(al_nth(3, Ins), SlotM, nil)], Acc)
                                );
                                false -> case ((Op =:= 'sub-i') andalso
                                    (al_nth(2, Ins) =:= 29) andalso
                                    maps:is_key(al_wrap((0 - al_nth(3, Ins))), SlotM) andalso
                                    (is_list(R1) andalso R1 =/= []) andalso
                                    (al_car(al_car(R1)) =:= 'ldr-x') andalso
                                    (al_nth(2, al_car(R1)) =:= al_nth(1, Ins)) andalso
                                    (al_nth(3, al_car(R1)) =:= 0)) of
                                    true -> xa_be_a64_tc_ovf_rewrite(
                                        al_cdr(R1),
                                        SlotM,
                                        al_cons(['ldr-x', al_nth(1, al_car(R1)), 28, maps:get(al_wrap((0 - al_nth(3, Ins))), SlotM, nil)], Acc)
                                    );
                                    false -> xa_be_a64_tc_ovf_rewrite(R1, SlotM, al_cons(Ins, Acc))
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Eliminate eager `[x28+512..] -> [x29-k]` prologue copies in acyclic call-free uncounted AArch64 leaves.
xa_be_a64_tc_ovf_leaf_fwd(Ir) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> Ir;
        false ->
            Sc = xa_be_a64_tc_ovf_scan(Ir, #{}, #{}, #{}, #{}, nil),
            case (Sc =:= nil orelse Sc =:= []) of
                true -> Ir;
                false ->
                    Defs = al_nth(0, Sc),
                    SuccsM = xa_be_a64_tc_ovf_cfg_build(Ir, nil, Defs, #{}),
                    case (not al_truthy(xa_be_x64_tc_ovf_acyclic_p(maps:keys(Defs), #{}, SuccsM))) of
                        true -> Ir;
                        false ->
                            SlotM = xa_be_a64_tc_ovf_find_slots(Ir, al_nth(1, Sc), al_nth(2, Sc), al_nth(3, Sc), #{}, #{}),
                            case (al_len(SlotM) =:= 0) of
                                true -> Ir;
                                false -> xa_be_a64_tc_ovf_rewrite(Ir, SlotM, nil)
                            end
                    end
            end
    end.

%% True when AArch64 IR `xs` has no `[x28+224]` loads or non-xzr stores, so `sv-nomv` stripping is 100% safe.
% local
xa_be_a64_sv_nomv_safe_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (((Op =:= 'ldr-x') orelse (Op =:= 'ldur-x')) andalso
                (al_nth(2, Ins) =:= 28) andalso
                (al_nth(3, Ins) =:= 224)) of
                true -> nil;
                false -> case (((Op =:= 'ldp-off') orelse (Op =:= 'stp-off')) andalso
                    (al_nth(3, Ins) =:= 28) andalso
                    ((al_nth(4, Ins) =:= 27) orelse (al_nth(4, Ins) =:= 28))) of
                    true -> nil;
                    false -> case (((Op =:= 'str-x') orelse (Op =:= 'stur-x')) andalso
                        (al_nth(2, Ins) =:= 28) andalso
                        (al_nth(3, Ins) =:= 224) andalso
                        (not (al_nth(1, Ins) =:= 31))) of
                        true -> nil;
                        false -> xa_be_a64_sv_nomv_safe_p(al_cdr(Xs))
                    end
                end
            end
    end.

%% Drop `(str-x 31 28 224)` clears from a verified `"sv-nomv"` AArch64 function.
% local
xa_be_a64_sv_nomv_drop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Xs) =:= ['str-x', 31, 28, 224]) of
            true -> xa_be_a64_sv_nomv_drop(al_cdr(Xs), Acc);
            false -> xa_be_a64_sv_nomv_drop(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Fail-closed elision of `(str-x 31 28 224)` on AArch64 functions tagged `"sv-nomv"` or `"sv-nomv-a64"`.
xa_be_a64_strip_sv_nomv(Ir, AirFn) ->
    Attrs = xa_air_fn_attrs(AirFn),
    case ((is_list(Ir) andalso Ir =/= []) andalso
        (al_truthy(xa_air_v_has_attr_p(Attrs, "sv-nomv")) orelse
            al_truthy(xa_air_v_has_attr_p(Attrs, "sv-nomv-a64"))) andalso
        al_truthy(xa_be_a64_sv_nomv_safe_p(Ir))) of
        true -> xa_be_a64_sv_nomv_drop(Ir, nil);
        false -> Ir
    end.

%% True when `fn` omits return `mv_count = 0` clears (`raw-mv`, `sv-nomv`, or `sv-nomv-a64`), so it must not enter `sv-m`.
xa_air_fn_no_sv_clear_p(Fn) ->
    Attrs = xa_air_fn_attrs(Fn),
    case xa_air_int_fn_raw_mv_p(Fn) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_v_has_attr_p(Attrs, "sv-nomv") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_air_v_has_attr_p(Attrs, "sv-nomv-a64")
            end
    end.

%% True when x86-64 IR `xs` has no `gs:[224]` reads/writes, `h.catch.enter`, or raw TC-base loads.
% local
xa_be_x64_sv_nomv_safe_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 70) andalso ((al_nth(2, Ins) =:= 224) orelse (al_nth(2, Ins) =:= 0))) of
                true -> nil;
                false -> case ((Op =:= 71) andalso ((al_nth(1, Ins) =:= 224) orelse (al_nth(1, Ins) =:= 208))) of
                    true -> nil;
                    false -> xa_be_x64_sv_nomv_safe_p(al_cdr(Xs))
                end
            end
    end.

%% Drop `(150 224 0)` clears from a verified `"sv-nomv"` x86-64 function.
% local
xa_be_x64_sv_nomv_drop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Xs) =:= [150, 224, 0]) of
            true -> xa_be_x64_sv_nomv_drop(al_cdr(Xs), Acc);
            false -> xa_be_x64_sv_nomv_drop(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Fail-closed elision of `(150 224 0)` on x86-64 functions tagged `"sv-nomv"`.
xa_be_x64_strip_sv_nomv(Ir, AirFn) ->
    case ((is_list(Ir) andalso Ir =/= []) andalso
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(AirFn), "sv-nomv")) andalso
        al_truthy(xa_be_x64_sv_nomv_safe_p(Ir))) of
        true -> xa_be_x64_sv_nomv_drop(Ir, nil);
        false -> Ir
    end.

%% Mark every `'imm-sym` operand inside `ops` (recursing into `blk-ref`/`sw-arm`) as escaped in `bad-m`.
% local
xa_air_ipa_svnm_esc_ops(Ops, BadM) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> BadM;
        false ->
            Op = al_car(Ops),
            Tag = case (is_list(Op) andalso Op =/= []) of
                true -> al_car(Op);
                false -> nil
            end,
            case (Tag =:= 'imm-sym') of
                true -> xa_air_ipa_svnm_esc_ops(al_cdr(Ops), al_put(BadM, al_str(al_nth(1, Op)), true));
                false -> case (Tag =:= 'blk-ref') of
                    true -> xa_air_ipa_svnm_esc_ops(xa_append_fast(al_nth(2, Op), al_cdr(Ops)), BadM);
                    false -> case (Tag =:= 'sw-arm') of
                        true -> xa_air_ipa_svnm_esc_ops(al_cons(al_nth(2, Op), al_cdr(Ops)), BadM);
                        false -> xa_air_ipa_svnm_esc_ops(al_cdr(Ops), BadM)
                    end
                end
            end
    end.

%% True when `blks[i..n)` contains zero `h.catch.enter` ops and only single-value `ret` / direct `tailcall` exits.
% local
% -spec xa_air_ipa_svnm_body_ok_p(any(), integer(), integer()) -> any().
xa_air_ipa_svnm_body_ok_p(Blks, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Blk = al_at(Blks, I),
            Insts = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            case (not al_truthy(xa_air_ipa_svnm_insts_ok_p(Insts, 0, al_len(Insts)))) of
                true -> nil;
                false ->
                    Top = case (Tm =:= nil orelse Tm =:= []) of
                        true -> "";
                        false -> al_str(xa_air_term_op(Tm))
                    end,
                    case ((Top =:= "tailcall.clo") orelse (Top =:= "tailcall.rt") orelse (Top =:= "h.catch-ret")) of
                        true -> nil;
                        false -> case ((Top =:= "ret") andalso (xa_list_len(xa_air_term_args(Tm)) > 1)) of
                            true -> nil;
                            false -> xa_air_ipa_svnm_body_ok_p(Blks, al_wrap((I + 1)), N)
                        end
                    end
            end
    end.

%% True when `insts[i..n)` contains no `h.catch.enter` instruction.
% local
% -spec xa_air_ipa_svnm_insts_ok_p(any(), integer(), integer()) -> any().
xa_air_ipa_svnm_insts_ok_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case (al_str(xa_air_inst_op(al_at(Insts, I))) =:= "h.catch.enter") of
            true -> nil;
            false -> xa_air_ipa_svnm_insts_ok_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% True when `fn` is a strictly module-private single-value candidate for `"sv-nomv"` elision.
% local
xa_air_ipa_svnm_cand_p(Fn) ->
    Attrs = xa_air_fn_attrs(Fn),
    Blks = xa_air_fn_blocks(Fn),
    case (al_truthy(xa_air_v_has_attr_p(Attrs, "mod-local")) orelse
        (not al_null(xa_air_v_get_attr(Attrs, "ipa-owner")))) of
        true ->
            case (not al_truthy(xa_air_v_has_attr_p(Attrs, "entry"))) of
                true ->
                    case (not al_truthy(xa_air_v_has_attr_p(Attrs, "ffi-export"))) of
                        true ->
                            case (not al_truthy(xa_air_v_has_attr_p(Attrs, "no-tc"))) of
                                true ->
                                    case (not al_truthy(xa_air_v_has_attr_p(Attrs, "raw-mv"))) of
                                        true ->
                                            case (not al_truthy(xa_air_v_has_attr_p(Attrs, "var-results"))) of
                                                true ->
                                                    case (not al_truthy(xa_air_v_has_attr_p(Attrs, "isr"))) of
                                                        true ->
                                                            case (not al_truthy(xa_air_v_has_attr_p(Attrs, "noguard"))) of
                                                                true ->
                                                                    case (not al_truthy(xa_air_v_has_attr_p(Attrs, "sv-nomv"))) of
                                                                        true ->
                                                                            case (not al_truthy(xa_air_v_has_attr_p(Attrs, "sv-nomv-a64"))) of
                                                                                true ->
                                                                                    case (xa_list_len(xa_air_fn_rets(Fn)) =< 1) of
                                                                                        true ->
                                                                                            xa_air_ipa_svnm_body_ok_p(Blks, 0, al_len(Blks));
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
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Scan instructions of one block for direct calls, MV call sites, and non-callee symbol escapes.
% local
% -spec xa_air_ipa_svnm_scan_insts(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_ipa_svnm_scan_insts(Insts, I, N, Cnm, BadM, AllC) ->
    case (I >= N) of
        true -> al_cons(BadM, AllC);
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Attrs = xa_air_inst_attrs(Ins),
            case (((Op =:= "call") orelse (Op =:= "call.u")) andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                true ->
                    Tgt = al_str(xa_air_v_op_arg1(al_car(Args))),
                    MvP = case (xa_list_len(xa_air_inst_dsts(Ins)) > 1) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case xa_air_v_has_attr_p(Attrs, "ret-guard") of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xa_air_v_has_attr_p(Attrs, "abi")
                            end
                    end,
                    Bm1 = xa_air_ipa_svnm_esc_ops(
                        al_cdr(Args),
                        case al_truthy(MvP) of
                            true -> al_put(BadM, Tgt, true);
                            false -> BadM
                        end
                    ),
                    Ac1 = al_put(AllC, Tgt, al_cons(Cnm, maps:get(Tgt, AllC, nil))),
                    xa_air_ipa_svnm_scan_insts(Insts, al_wrap((I + 1)), N, Cnm, Bm1, Ac1);
                false ->
                    xa_air_ipa_svnm_scan_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Cnm,
                        xa_air_ipa_svnm_esc_ops(Args, BadM),
                        AllC
                    )
            end
    end.

%% Scan all blocks of `caller` recording escapes/MV sites in `bad-m`, all callers in `all-c`, and tail-callers in `tc-c`.
% local
% -spec xa_air_ipa_svnm_scan_blks(any(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_ipa_svnm_scan_blks(Blks, I, N, Cnm, BadM, AllC, TcC) ->
    case (I >= N) of
        true -> [BadM, AllC, TcC];
        false ->
            Blk = al_at(Blks, I),
            Insts = xa_air_blk_insts(Blk),
            Ir = xa_air_ipa_svnm_scan_insts(Insts, 0, al_len(Insts), Cnm, BadM, AllC),
            Bm1 = al_car(Ir),
            Ac1 = al_cdr(Ir),
            Tm = xa_air_blk_term(Blk),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> xa_air_ipa_svnm_scan_blks(Blks, al_wrap((I + 1)), N, Cnm, Bm1, Ac1, TcC);
                false ->
                    Top = al_str(xa_air_term_op(Tm)),
                    Targs = xa_air_term_args(Tm),
                    Tattrs = xa_air_term_attrs(Tm),
                    case (((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) andalso
                        (is_list(Targs) andalso Targs =/= []) andalso
                        (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym')) of
                        true ->
                            Tgt = al_str(xa_air_v_op_arg1(al_car(Targs))),
                            BadTc = case xa_air_v_has_attr_p(Tattrs, "ret-guard") of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_air_v_has_attr_p(Tattrs, "abi")
                            end,
                            Bm2 = xa_air_ipa_svnm_esc_ops(
                                al_cdr(Targs),
                                case al_truthy(BadTc) of
                                    true -> al_put(Bm1, Tgt, true);
                                    false -> Bm1
                                end
                            ),
                            Ac2 = al_put(Ac1, Tgt, al_cons(Cnm, maps:get(Tgt, Ac1, nil))),
                            Tc2 = al_put(TcC, Tgt, al_cons(Cnm, maps:get(Tgt, TcC, nil))),
                            xa_air_ipa_svnm_scan_blks(Blks, al_wrap((I + 1)), N, Cnm, Bm2, Ac2, Tc2);
                        false ->
                            xa_air_ipa_svnm_scan_blks(
                                Blks,
                                al_wrap((I + 1)),
                                N,
                                Cnm,
                                xa_air_ipa_svnm_esc_ops(Targs, Bm1),
                                Ac1,
                                TcC
                            )
                    end
            end
    end.

%% Scan all module functions to collect `(bad-m all-c tc-c)` for `"sv-nomv"` analysis.
% local
xa_air_ipa_svnm_scan_fns(Fns, BadM, AllC, TcC) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> [BadM, AllC, TcC];
        false ->
            Fn = al_car(Fns),
            Blks = xa_air_fn_blocks(Fn),
            R = xa_air_ipa_svnm_scan_blks(Blks, 0, al_len(Blks), xa_air_fn_name(Fn), BadM, AllC, TcC),
            xa_air_ipa_svnm_scan_fns(al_cdr(Fns), al_nth(0, R), al_nth(1, R), al_nth(2, R))
    end.

%% True when every caller name in `cs` is present in `ok-m`.
% local
xa_air_ipa_svnm_all_in_p(Cs, OkM) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> true;
        false -> case (not maps:is_key(al_car(Cs), OkM)) of
            true -> nil;
            false -> xa_air_ipa_svnm_all_in_p(al_cdr(Cs), OkM)
        end
    end.

%% One greatest-fixpoint pruning sweep over candidate names `ks` (`x64-p` enforces caller closure for non-IPA fns).
% local
xa_air_ipa_svnm_prune_pass(Ks, OkM, IpaM, AllC, TcC, X64P, Keep, Chg) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> [OkM, Keep, Chg];
        false ->
            Nm = al_car(Ks),
            case (al_truthy(xa_air_ipa_svnm_all_in_p(maps:get(Nm, TcC, nil), OkM)) andalso
                ((not al_truthy(X64P)) orelse
                    maps:is_key(Nm, IpaM) orelse
                    al_truthy(xa_air_ipa_svnm_all_in_p(maps:get(Nm, AllC, nil), OkM)))) of
                true -> xa_air_ipa_svnm_prune_pass(al_cdr(Ks), OkM, IpaM, AllC, TcC, X64P, al_cons(Nm, Keep), Chg);
                false -> xa_air_ipa_svnm_prune_pass(al_cdr(Ks), maps:remove(Nm, OkM), IpaM, AllC, TcC, X64P, Keep, true)
            end
    end.

%% Iterate greatest-fixpoint pruning until `ok-m` stabilizes.
% local
xa_air_ipa_svnm_fixpoint(Ks, OkM, IpaM, AllC, TcC, X64P) ->
    R = xa_air_ipa_svnm_prune_pass(Ks, OkM, IpaM, AllC, TcC, X64P, nil, nil),
    case al_truthy(al_nth(2, R)) of
        true -> xa_air_ipa_svnm_fixpoint(al_nth(1, R), al_nth(0, R), IpaM, AllC, TcC, X64P);
        false -> al_nth(0, R)
    end.

%% Seed initial `(ok-m ipa-m ks)` from candidate functions not in `bad-m`.
% local
xa_air_ipa_svnm_seed(Fns, BadM, OkM, IpaM, Ks) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> [OkM, IpaM, Ks];
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            case ((not maps:is_key(Nm, BadM)) andalso al_truthy(xa_air_ipa_svnm_cand_p(Fn))) of
                true ->
                    IsIpa = (not al_null(xa_air_v_get_attr(xa_air_fn_attrs(Fn), "ipa-owner"))),
                    xa_air_ipa_svnm_seed(
                        al_cdr(Fns),
                        BadM,
                        al_put(OkM, Nm, true),
                        case al_truthy(IsIpa) of
                            true -> al_put(IpaM, Nm, true);
                            false -> IpaM
                        end,
                        al_cons(Nm, Ks)
                    );
                false -> xa_air_ipa_svnm_seed(al_cdr(Fns), BadM, OkM, IpaM, Ks)
            end
    end.

%% Attach `"sv-nomv"` (both backends) or `"sv-nomv-a64"` (AArch64 only) to functions surviving in `ok-m` / `a64-m`.
% local
xa_air_ipa_svnm_apply(Fns, OkM, A64M, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            Tag = case maps:is_key(Nm, OkM) of
                true -> "sv-nomv";
                false -> case maps:is_key(Nm, A64M) of
                    true -> "sv-nomv-a64";
                    false -> nil
                end
            end,
            case (not (Tag =:= nil orelse Tag =:= [])) of
                true ->
                    xa_air_ipa_svnm_apply(
                        al_cdr(Fns),
                        OkM,
                        A64M,
                        al_cons(xa_air_mk_fn(
                            Nm,
                            xa_air_fn_params(Fn),
                            xa_air_fn_rets(Fn),
                            xa_air_fn_effects(Fn),
                            xa_air_fn_caps(Fn),
                            xa_air_fn_blocks(Fn),
                            xa_air_fn_valtbl(Fn),
                            xa_air_fn_valord(Fn),
                            xa_air_fn_blkidx(Fn),
                            al_cons(Tag, xa_air_fn_attrs(Fn))
                        ), Acc)
                    );
                false -> xa_air_ipa_svnm_apply(al_cdr(Fns), OkM, A64M, al_cons(Fn, Acc))
            end
    end.

%% Whole-program conservative `"sv-nomv"` tagging: marks module-private non-escaping single-value functions
%% provably never observed by any multi-value call site so backends may elide return `mv_count = 0` clears.
xa_air_ipa_mark_sv_nomv(Funcs) ->
    Sc = xa_air_ipa_svnm_scan_fns(Funcs, #{}, #{}, #{}),
    Sd = xa_air_ipa_svnm_seed(Funcs, al_nth(0, Sc), #{}, #{}, nil),
    case al_null(al_nth(2, Sd)) of
        true -> Funcs;
        false ->
            A64M = xa_air_ipa_svnm_fixpoint(
                al_nth(2, Sd),
                al_nth(0, Sd),
                al_nth(1, Sd),
                al_nth(1, Sc),
                al_nth(2, Sc),
                nil
            ),
            Ok0 = xa_air_ipa_svnm_fixpoint(
                al_nth(2, Sd),
                al_nth(0, Sd),
                al_nth(1, Sd),
                al_nth(1, Sc),
                al_nth(2, Sc),
                true
            ),
            OkM = xa_air_ipa_svnm_x64_clean(Funcs, A64M, Ok0),
            case ((al_len(OkM) =:= 0) andalso (al_len(A64M) =:= 0)) of
                true -> Funcs;
                false -> xa_air_ipa_svnm_apply(Funcs, OkM, A64M, nil)
            end
    end.

%% Post-liveness AArch64 callee-saved GPR remapper (`x19..x25` in uncounted frames, `x23..x25` raw saves in counted frames):
%% remaps non-interfering callee-saved GPRs into free caller-saved `x9..x15`/`x8..x0`, drops their saves/restores,
%% and recovers a 100% frameless leaf when all callee saves, calls, and frame accesses are eliminated.
%% When `raw-mv-p` is true, keeps `x1..x7` interfering with `(ret)` even after `(str-x 31 28 224)`.
xa_be_a64_remap_callee_saved_ex(Ir0, Fr, CloSelfVids, HasFpGetP, CallUseM, RawMvP) ->
    case ((Ir0 =:= nil orelse Ir0 =:= []) orelse
        al_truthy(xa_be_a64_fr_frameless_p(Fr)) orelse
        (not al_null(xa_be_a64_fr_prof_fid(Fr))) orelse
        al_truthy(xa_be_a64_fr_has_simd(Fr)) orelse
        (xa_be_a64_fr_alloca_base(Fr) < 0) orelse
        al_truthy(HasFpGetP)) of
        true -> Ir0;
        false ->
            CountedP = xa_be_a64_fr_counted_p(Fr),
            Ir = case al_truthy(CountedP) of
                true -> Ir0;
                false -> xa_be_a64_tc_ovf_leaf_fwd(Ir0)
            end,
            Cands = case al_truthy(CountedP) of
                true -> xa_be_a64_fr_saved_rawsave(Fr);
                false -> xa_append_fast(xa_be_a64_fr_saved_raw_offs(Fr), xa_be_a64_fr_saved_rawsave(Fr))
            end,
            case (Cands =:= nil orelse Cands =:= []) of
                true ->
                    case ((not al_truthy(CountedP)) andalso
                        al_null(xa_be_a64_fr_saved_fpsave(Fr)) andalso
                        al_truthy(xa_be_a64_rcs_can_strip_frame_p(Ir, nil))) of
                        true -> xa_be_a64_rcs_strip_frame(Ir, nil, nil);
                        false -> Ir
                    end;
                false ->
                    Sb = xa_be_a64_rcs_build_saved(Cands, nil, #{}, 0),
                    CsList = al_nth(0, Sb),
                    CsOffM = al_nth(1, Sb),
                    CsMask = al_nth(2, Sb),
                    case (CsList =:= nil orelse CsList =:= []) of
                        true -> Ir;
                        false ->
                            Chk = xa_be_a64_rcs_check(Ir, CsOffM, nil),
                            case (not al_truthy(al_car(Chk))) of
                                true -> Ir;
                                false ->
                                    HasCall = al_cdr(Chk),
                                    IrM = xa_be_a64_rcs_mask_sr(Ir, CsOffM, nil),
                                    Sp = xa_be_a64_rcs_split_blks_ex(IrM, 0, nil, nil, nil, 0, 0, CsMask, CallUseM, RawMvP, #{}, nil),
                                    RevBlks = al_car(Sp),
                                    LblM = al_cdr(Sp),
                                    case (RevBlks =:= nil orelse RevBlks =:= []) of
                                        true -> Ir;
                                        false ->
                                            LinM = xa_be_a64_rcs_live_solve(RevBlks, LblM, #{}, CsMask, CallUseM, 12),
                                            case (LinM =:= nil orelse LinM =:= []) of
                                                true -> Ir;
                                                false ->
                                                    EntryIn0 = maps:get(0, LinM, nil),
                                                    EntryIn = (case (EntryIn0 =:= nil orelse EntryIn0 =:= []) of
    true -> 0;
    false -> EntryIn0
end bor case (is_list(CloSelfVids) andalso CloSelfVids =/= []) of
    true -> 512;
    false -> 0
end),
                                                    InitI = xa_be_a64_rcs_ban_entry_live(CsList, EntryIn, #{}),
                                                    I0 = xa_be_a64_rcs_interf_blks(RevBlks, LblM, LinM, CsList, CsMask, CallUseM, InitI),
                                                    Asgn = xa_be_a64_rcs_assign(
                                                        CsList,
                                                        I0,
                                                        case (is_list(CloSelfVids) andalso CloSelfVids =/= []) of
                                                            true -> 512;
                                                            false -> 0
                                                        end,
                                                        #{},
                                                        #{}
                                                    ),
                                                    RemapM = al_car(Asgn),
                                                    DropOffM = al_cdr(Asgn),
                                                    case (al_len(RemapM) =:= 0) of
                                                        true -> Ir;
                                                        false ->
                                                            IrRw = xa_be_a64_rcs_rewrite(Ir, RemapM, DropOffM, nil),
                                                            case ((not al_truthy(CountedP)) andalso
                                                                al_null(xa_be_a64_fr_saved_fpsave(Fr)) andalso
                                                                (not al_truthy(HasCall)) andalso
                                                                (al_len(DropOffM) =:= xa_list_len(CsList)) andalso
                                                                al_truthy(xa_be_a64_rcs_can_strip_frame_p(IrRw, nil))) of
                                                                true -> xa_be_a64_rcs_strip_frame(IrRw, nil, nil);
                                                                false -> IrRw
                                                            end
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Legacy wrapper for `xa-be-a64-remap-callee-saved-ex` (`raw-mv-p = nil`).
xa_be_a64_remap_callee_saved(Ir, Fr, CloSelfVids, HasFpGetP, CallUseM) ->
    xa_be_a64_remap_callee_saved_ex(Ir, Fr, CloSelfVids, HasFpGetP, CallUseM, nil).

%% Recognize a v31 pair store used only immediately after the canonical prologue's nil broadcast.
xa_be_a64_sw_nil_quad_p(Ins) ->
    ((al_car(Ins) =:= 'stp-q-off') andalso
        (al_nth(1, Ins) =:= 31) andalso
        (al_nth(2, Ins) =:= 31) andalso
        (al_nth(3, Ins) =:= 29) andalso
        (al_nth(4, Ins) < 0)).

%% Verify a contiguous `(movk 16 ...)` tail terminates in a prologue `[x29, #-off]` store of `x16`.
%% Verify that a prologue `movz`/`movk x16` (or `movz x17, #7`) feeds an immediate frame store or vector nil broadcast.
xa_be_a64_sw_x16_pro_store_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Nx = al_car(Xs),
            Nop = al_car(Nx),
            case ((Nop =:= movk) andalso (al_nth(1, Nx) =:= 16)) of
                true -> xa_be_a64_sw_x16_pro_store_p(al_cdr(Xs));
                false -> case ((Nop =:= movz) andalso
                    (al_nth(1, Nx) =:= 17) andalso
                    (al_nth(2, Nx) =:= 7) andalso
                    (al_nth(3, Nx) =:= 0)) of
                    true -> xa_be_a64_sw_x16_pro_store_p(al_cdr(Xs));
                    false -> case ((Nop =:= 'stur-x') andalso
                        ((al_nth(1, Nx) =:= 16) orelse (al_nth(1, Nx) =:= 17)) andalso
                        (al_nth(2, Nx) =:= 29) andalso
                        (al_nth(3, Nx) < 0)) of
                        true -> true;
                        false -> case ((Nop =:= 'stp-off') andalso
                            (al_nth(3, Nx) =:= 29) andalso
                            (al_nth(4, Nx) < 0) andalso
                            ((al_nth(1, Nx) =:= 16) orelse
                                (al_nth(2, Nx) =:= 16) orelse
                                (al_nth(1, Nx) =:= 17) orelse
                                (al_nth(2, Nx) =:= 17))) of
                            true -> true;
                            false -> case (((Nx =:= ['v-dup-gpr', d2, 31, 16]) orelse (Nx =:= ['v-dup-gpr', d2, 31, 17])) andalso
                                al_pairp(al_cdr(Xs)) andalso
                                al_truthy(xa_be_a64_sw_nil_quad_p(al_nth(1, Xs)))) of
                                true -> true;
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Absorb a contiguous run of vector nil stores into the same prologue as its broadcast.
xa_be_a64_sw_take_nil_quads(Xs, Acc) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso al_truthy(xa_be_a64_sw_nil_quad_p(al_car(Xs)))) of
        true -> xa_be_a64_sw_take_nil_quads(al_cdr(Xs), al_cons(al_car(Xs), Acc));
        false -> al_cons(Acc, Xs)
    end.

%% Split a framed AArch64 function into `(list pre-pro pro rest spill-m)` for early-exit prologue shrink-wrapping,
%% absorbing canonical `stp/mov x29, sp/sub sp/header/callee saves/nil inits` and up to 4 initial entry-param spills.
xa_be_a64_sw_split_pro(Xs, Phase, PreAcc, ProAcc, SeenHdr, ProHas16, Nsp, SpillM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case Phase of
                0 -> case ((Op =:= lbl) orelse
                    (Ins =:= ['ldr-x', 16, 28, 504]) orelse
                    (Ins =:= ['cmp-sp', 31, 16]) orelse
                    (Ins =:= [bcond, "ls", "rt_sb_stack_err"])) of
                    true -> xa_be_a64_sw_split_pro(al_cdr(Xs), 0, al_cons(Ins, PreAcc), ProAcc, SeenHdr, nil, Nsp, SpillM);
                    false -> case (Ins =:= ['stp-pre', 29, 30, 31, -2]) of
                        true -> xa_be_a64_sw_split_pro(al_cdr(Xs), 1, PreAcc, al_cons(Ins, ProAcc), SeenHdr, nil, Nsp, SpillM);
                        false -> nil
                    end
                end;
                1 -> case (Ins =:= ['mov-rr', 29, 31]) of
                    true -> xa_be_a64_sw_split_pro(al_cdr(Xs), 2, PreAcc, al_cons(Ins, ProAcc), SeenHdr, nil, Nsp, SpillM);
                    false -> nil
                end;
                2 -> case ((Op =:= 'sub-i') andalso (al_nth(1, Ins) =:= 31) andalso (al_nth(2, Ins) =:= 31)) of
                    true -> xa_be_a64_sw_split_pro(al_cdr(Xs), 3, PreAcc, al_cons(Ins, ProAcc), SeenHdr, nil, Nsp, SpillM);
                    false -> case ((Op =:= 'sub-i12') andalso (al_nth(1, Ins) =:= 31) andalso (al_nth(2, Ins) =:= 31)) of
                        true -> R1 = al_cdr(Xs),
                        case ((is_list(R1) andalso R1 =/= []) andalso
                            (al_car(al_car(R1)) =:= 'sub-i') andalso
                            (al_nth(1, al_car(R1)) =:= 31) andalso
                            (al_nth(2, al_car(R1)) =:= 31)) of
                            true ->
                                xa_be_a64_sw_split_pro(
                                    al_cdr(R1),
                                    3,
                                    PreAcc,
                                    [al_car(R1) | al_cons(Ins, ProAcc)],
                                    SeenHdr,
                                    nil,
                                    Nsp,
                                    SpillM
                                );
                            false -> xa_be_a64_sw_split_pro(R1, 3, PreAcc, al_cons(Ins, ProAcc), SeenHdr, nil, Nsp, SpillM)
                        end;
                        false -> case ((Op =:= movz) andalso
                            (al_nth(1, Ins) =:= 16) andalso
                            al_pairp(al_cdr(Xs)) andalso
                            (al_car(al_cdr(Xs)) =:= ['sub-ext', 31, 31, 16])) of
                            true -> xa_be_a64_sw_split_pro(
                                al_cdr(al_cdr(Xs)),
                                3,
                                PreAcc,
                                [al_car(al_cdr(Xs)) | al_cons(Ins, ProAcc)],
                                SeenHdr,
                                true,
                                Nsp,
                                SpillM
                            );
                            false -> xa_be_a64_sw_split_pro(Xs, 3, PreAcc, ProAcc, SeenHdr, nil, Nsp, SpillM)
                        end
                    end
                end;
                3 -> case ((Op =:= 'stur-x') andalso
                    (al_nth(2, Ins) =:= 29) andalso
                    (al_nth(3, Ins) < 0) andalso
                    al_truthy(begin
                        R = al_nth(1, Ins),
                        case (R =:= 31) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case case al_truthy(ProHas16) of true -> ((R =:= 16) orelse (R =:= 17)); false -> nil end of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        ((R >= 19) andalso (R =< 25))
                                end
                        end
                    end)) of
                    true -> xa_be_a64_sw_split_pro(
                        al_cdr(Xs),
                        3,
                        PreAcc,
                        al_cons(Ins, ProAcc),
                        case SeenHdr of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                (al_nth(3, Ins) =:= -8)
                        end,
                        ProHas16,
                        Nsp,
                        SpillM
                    );
                    false -> case ((Op =:= 'stp-off') andalso
                        (al_nth(3, Ins) =:= 29) andalso
                        (al_nth(4, Ins) < 0) andalso
                        al_truthy(begin
                            R1_1 = al_nth(1, Ins),
                            R2 = al_nth(2, Ins),
                            case ((R1_1 =:= 31) orelse
                                (al_truthy(ProHas16) andalso ((R1_1 =:= 16) orelse (R1_1 =:= 17))) orelse
                                ((R1_1 >= 19) andalso (R1_1 =< 25))) of
                                true ->
                                    case (R2 =:= 31) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case case al_truthy(ProHas16) of true -> ((R2 =:= 16) orelse (R2 =:= 17)); false -> nil end of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    ((R2 >= 19) andalso (R2 =< 25))
                                            end
                                    end;
                                false -> nil
                            end
                        end)) of
                        true -> xa_be_a64_sw_split_pro(
                            al_cdr(Xs),
                            3,
                            PreAcc,
                            al_cons(Ins, ProAcc),
                            case SeenHdr of
                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                _ ->
                                    (al_nth(4, Ins) =:= -2)
                            end,
                            ProHas16,
                            Nsp,
                            SpillM
                        );
                        false -> case ((Op =:= 'stur-d') andalso
                            (al_nth(2, Ins) =:= 29) andalso
                            (al_nth(3, Ins) < 0) andalso
                            (al_nth(1, Ins) >= 8) andalso
                            (al_nth(1, Ins) =< 15)) of
                            true -> xa_be_a64_sw_split_pro(al_cdr(Xs), 3, PreAcc, al_cons(Ins, ProAcc), SeenHdr, ProHas16, Nsp, SpillM);
                            false -> case ((Op =:= 'stp-d-off') andalso
                                (al_nth(3, Ins) =:= 29) andalso
                                (al_nth(4, Ins) < 0) andalso
                                (al_nth(1, Ins) >= 8) andalso
                                (al_nth(1, Ins) =< 15) andalso
                                (al_nth(2, Ins) >= 8) andalso
                                (al_nth(2, Ins) =< 15)) of
                                true -> xa_be_a64_sw_split_pro(al_cdr(Xs), 3, PreAcc, al_cons(Ins, ProAcc), SeenHdr, ProHas16, Nsp, SpillM);
                                false -> case (al_truthy(SeenHdr) andalso
                                    al_truthy(ProHas16) andalso
                                    ((Ins =:= ['v-dup-gpr', d2, 31, 16]) orelse (Ins =:= ['v-dup-gpr', d2, 31, 17])) andalso
                                    al_pairp(al_cdr(Xs)) andalso
                                    al_truthy(xa_be_a64_sw_nil_quad_p(al_nth(1, Xs)))) of
                                    true -> Run = xa_be_a64_sw_take_nil_quads(al_cdr(Xs), al_cons(Ins, ProAcc)),
                                    xa_be_a64_sw_split_pro(al_cdr(Run), 3, PreAcc, al_car(Run), SeenHdr, ProHas16, Nsp, SpillM);
                                    false -> case ((((al_nth(1, Ins) =:= 16) andalso
                                                ((Op =:= movz) orelse
                                                    ((Op =:= movk) andalso
                                                        (is_list(ProAcc) andalso ProAcc =/= []) andalso
                                                        ((al_car(al_car(ProAcc)) =:= movz) orelse (al_car(al_car(ProAcc)) =:= movk)) andalso
                                                        (al_nth(1, al_car(ProAcc)) =:= 16)))) orelse
                                            ((not al_truthy(SeenHdr)) andalso
                                                al_truthy(ProHas16) andalso
                                                (Op =:= movz) andalso
                                                (al_nth(1, Ins) =:= 17) andalso
                                                (al_nth(2, Ins) =:= 7) andalso
                                                (al_nth(3, Ins) =:= 0))) andalso
                                        al_truthy(xa_be_a64_sw_x16_pro_store_p(al_cdr(Xs)))) of
                                        true -> xa_be_a64_sw_split_pro(al_cdr(Xs), 3, PreAcc, al_cons(Ins, ProAcc), SeenHdr, true, Nsp, SpillM);
                                        false -> case al_truthy(SeenHdr) of
                                            true -> xa_be_a64_sw_split_pro(Xs, 4, PreAcc, ProAcc, SeenHdr, ProHas16, Nsp, SpillM);
                                            false -> nil
                                        end
                                    end
                                end
                            end
                        end
                    end
                end;
                4 -> case ((Nsp < 4) andalso
                    (Op =:= 'stur-x') andalso
                    (al_nth(2, Ins) =:= 29) andalso
                    (al_nth(3, Ins) < -8) andalso
                    (al_nth(1, Ins) >= 0) andalso
                    (al_nth(1, Ins) =< 8)) of
                    true ->
                        xa_be_a64_sw_split_pro(
                            al_cdr(Xs),
                            4,
                            PreAcc,
                            al_cons(Ins, ProAcc),
                            SeenHdr,
                            ProHas16,
                            al_wrap((Nsp + 1)),
                            (SpillM bor al_wrap((1 bsl (al_nth(1, Ins) band 63))))
                        );
                    false -> [lists:reverse(PreAcc), lists:reverse(ProAcc), Xs, SpillM]
                end;
                _ -> nil
            end
    end.

%% Return `(cons rmask wmask)` for a pure GPR/load/cmp instruction safe to hoist before prologue or run in an exit stub,
%% else nil (rejecting calls, stores, branches, labels, FP ops, and any `x29`/`x30`/`sp` use).
xa_be_a64_sw_pure_info(Ins) ->
    case al_truthy(xa_be_a64_rcs_uses_fp_sp_lr_p(Ins)) of
        true -> nil;
        false ->
            Op = al_car(Ins),
            case Op of
                AlCase_1 when AlCase_1 =:= movz; AlCase_1 =:= movn; AlCase_1 =:= cset; AlCase_1 =:= 'adr-ldr-x' -> al_cons(0, xa_be_a64_peep_gbit(al_nth(1, Ins)));
                AlCase_2 when AlCase_2 =:= 'adr-lbl'; AlCase_2 =:= 'adr-lbl-add' -> case al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(2, Ins))) of
                    true -> nil;
                    false -> al_cons(0, xa_be_a64_peep_gbit(al_nth(1, Ins)))
                end;
                movk -> B = xa_be_a64_peep_gbit(al_nth(1, Ins)),
                al_cons(B, B);
                AlCase_3 when AlCase_3 =:= 'mov-rr'; AlCase_3 =:= 'mvn-r'; AlCase_3 =:= 'neg-r'; AlCase_3 =:= clz; AlCase_3 =:= rbit; AlCase_3 =:= rev; AlCase_3 =:= rev32; AlCase_3 =:= 'ror-i32'; AlCase_3 =:= 'ror-i64'; AlCase_3 =:= 'add-i'; AlCase_3 =:= 'sub-i'; AlCase_3 =:= 'add-i12'; AlCase_3 =:= 'sub-i12'; AlCase_3 =:= 'adds-i'; AlCase_3 =:= 'subs-i'; AlCase_3 =:= 'adds-i12'; AlCase_3 =:= 'subs-i12'; AlCase_3 =:= 'and-bm'; AlCase_3 =:= 'and-bm0'; AlCase_3 =:= 'orr-bm'; AlCase_3 =:= 'orr-bm0'; AlCase_3 =:= 'eor-bm'; AlCase_3 =:= 'eor-bm0'; AlCase_3 =:= ubfm; AlCase_3 =:= sbfm; AlCase_3 =:= 'ldr-x'; AlCase_3 =:= 'ldur-x'; AlCase_3 =:= 'ldr-w'; AlCase_3 =:= 'ldur-w'; AlCase_3 =:= 'ldrsw-x'; AlCase_3 =:= 'ldursw-x'; AlCase_3 =:= 'ldr-h'; AlCase_3 =:= 'ldur-h'; AlCase_3 =:= 'ldrsh-x'; AlCase_3 =:= 'ldursh-x'; AlCase_3 =:= 'ldr-b'; AlCase_3 =:= 'ldur-b'; AlCase_3 =:= 'ldrsb-x'; AlCase_3 =:= 'ldursb-x' -> al_cons(xa_be_a64_peep_gbit(al_nth(2, Ins)), xa_be_a64_peep_gbit(al_nth(1, Ins)));
                AlCase_4 when AlCase_4 =:= 'add-r'; AlCase_4 =:= 'sub-r'; AlCase_4 =:= 'adds-r'; AlCase_4 =:= 'subs-r'; AlCase_4 =:= 'add-r-lsl'; AlCase_4 =:= 'add-r-lsr'; AlCase_4 =:= 'add-r-asr'; AlCase_4 =:= 'sub-r-lsl'; AlCase_4 =:= 'sub-r-lsr'; AlCase_4 =:= 'sub-r-asr'; AlCase_4 =:= 'and-r'; AlCase_4 =:= 'bic-r'; AlCase_4 =:= 'orr-r'; AlCase_4 =:= 'eor-r'; AlCase_4 =:= 'orn-r'; AlCase_4 =:= 'and-r-lsl'; AlCase_4 =:= 'and-r-lsr'; AlCase_4 =:= 'and-r-asr'; AlCase_4 =:= 'orr-r-lsl'; AlCase_4 =:= 'orr-r-lsr'; AlCase_4 =:= 'orr-r-asr'; AlCase_4 =:= 'eor-r-lsl'; AlCase_4 =:= 'eor-r-lsr'; AlCase_4 =:= 'eor-r-asr'; AlCase_4 =:= mul; AlCase_4 =:= smulh; AlCase_4 =:= umulh; AlCase_4 =:= lslv; AlCase_4 =:= lsrv; AlCase_4 =:= asrv; AlCase_4 =:= rorv; AlCase_4 =:= rorv32; AlCase_4 =:= csel; AlCase_4 =:= csinc; AlCase_4 =:= csinv; AlCase_4 =:= csneg; AlCase_4 =:= 'ldr-rx'; AlCase_4 =:= 'ldr-rw'; AlCase_4 =:= 'ldrsw-rx'; AlCase_4 =:= 'ldr-rh'; AlCase_4 =:= 'ldrsh-rx'; AlCase_4 =:= 'ldr-rb'; AlCase_4 =:= 'ldrsb-rx' -> al_cons((xa_be_a64_peep_gbit(al_nth(2, Ins)) bor xa_be_a64_peep_gbit(al_nth(3, Ins))), xa_be_a64_peep_gbit(al_nth(1, Ins)));
                AlCase_5 when AlCase_5 =:= madd; AlCase_5 =:= msub -> al_cons((xa_be_a64_peep_gbit(al_nth(2, Ins)) bor (xa_be_a64_peep_gbit(al_nth(3, Ins)) bor xa_be_a64_peep_gbit(al_nth(4, Ins)))), xa_be_a64_peep_gbit(al_nth(1, Ins)));
                AlCase_6 when AlCase_6 =:= 'cmp-i'; AlCase_6 =:= 'cmn-i'; AlCase_6 =:= 'cmp-i12'; AlCase_6 =:= 'cmn-i12'; AlCase_6 =:= 'ccmp-i'; AlCase_6 =:= 'tst-bm'; AlCase_6 =:= 'tst-bm0' -> al_cons(xa_be_a64_peep_gbit(al_nth(1, Ins)), 0);
                AlCase_7 when AlCase_7 =:= 'cmp-r'; AlCase_7 =:= 'cmp-r-asr63'; AlCase_7 =:= 'cmp-r-lsl'; AlCase_7 =:= 'cmp-r-lsr'; AlCase_7 =:= 'cmp-r-asr'; AlCase_7 =:= 'tst-r'; AlCase_7 =:= 'tst-r-lsl'; AlCase_7 =:= 'tst-r-lsr'; AlCase_7 =:= 'tst-r-asr' -> al_cons((xa_be_a64_peep_gbit(al_nth(1, Ins)) bor xa_be_a64_peep_gbit(al_nth(2, Ins))), 0);
                'ldp-off' -> al_cons(xa_be_a64_peep_gbit(al_nth(3, Ins)), (xa_be_a64_peep_gbit(al_nth(1, Ins)) bor xa_be_a64_peep_gbit(al_nth(2, Ins))));
                _ -> nil
            end
    end.

%% Return true for integer local labels or in-function jump-table target labels (`xjtb_*`).
xa_be_a64_sw_in_fn_lbl_p(L) ->
    case xa_be_a64_peep_local_lbl_p(L) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (is_list(L) andalso (al_len(L) >= 5) andalso (al_sub(L, 0, 5) =:= "xjtb_"))
    end.

%% Extract `(list op read-reg tgt)` for an in-function conditional branch (`bcond`/`cbz`/`cbnz`/`tbz`/`tbnz`), else nil.
xa_be_a64_sw_br_info(Ins) ->
    Op = al_car(Ins),
    case Op of
        bcond -> T1 = al_nth(2, Ins),
        case al_truthy(xa_be_a64_sw_in_fn_lbl_p(T1)) of
            true -> [Op, -1, T1];
            false -> nil
        end;
        AlCase_1 when AlCase_1 =:= cbz; AlCase_1 =:= cbnz -> R = al_nth(1, Ins),
        T1_1 = al_nth(2, Ins),
        case ((R >= 0) andalso (R < 29) andalso al_truthy(xa_be_a64_sw_in_fn_lbl_p(T1_1))) of
            true -> [Op, R, T1_1];
            false -> nil
        end;
        AlCase_2 when AlCase_2 =:= tbz; AlCase_2 =:= tbnz -> R_1 = al_nth(1, Ins),
        T1_2 = al_nth(3, Ins),
        case ((R_1 >= 0) andalso (R_1 < 29) andalso al_truthy(xa_be_a64_sw_in_fn_lbl_p(T1_2))) of
            true -> [Op, R_1, T1_2];
            false -> nil
        end;
        _ -> nil
    end.

%% Map source GPR `r` through active shrink-wrap rename map `ren-m`, falling back to `cs-copy-m`, else unchanged.
xa_be_a64_sw_map_src(R, CsCopyM, RenM) ->
    case ((not (RenM =:= nil orelse RenM =:= [])) andalso maps:is_key(R, RenM)) of
        true -> maps:get(R, RenM, nil);
        false -> case ((not (CsCopyM =:= nil orelse CsCopyM =:= [])) andalso maps:is_key(R, CsCopyM)) of
            true -> maps:get(R, CsCopyM, nil);
            false -> R
        end
    end.

%% Substitute source GPRs in a pure or conditional-branch instruction via `(cs-copy-m, ren-m)` and optionally override
%% its destination GPR with `dst-ov` (`>= 0`). Returns `'drop` for a no-op `mov-rr d d`.
xa_be_a64_sw_subst_r6(Ins, CsCopyM, RenM, DstOv) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= movz; AlCase_1 =:= movn; AlCase_1 =:= cset; AlCase_1 =:= 'adr-ldr-x'; AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-lbl-add' -> case (DstOv >= 0) of
            true -> [Op | al_cons(DstOv, al_cdr(al_cdr(Ins)))];
            false -> Ins
        end;
        'mov-rr' -> D = case (DstOv >= 0) of
            true -> DstOv;
            false -> al_nth(1, Ins)
        end,
        S = xa_be_a64_sw_map_src(al_nth(2, Ins), CsCopyM, RenM),
        case (D =:= S) of
            true -> drop;
            false -> ['mov-rr', D, S]
        end;
        AlCase_2 when AlCase_2 =:= 'mvn-r'; AlCase_2 =:= 'neg-r'; AlCase_2 =:= clz; AlCase_2 =:= rbit; AlCase_2 =:= rev; AlCase_2 =:= rev32; AlCase_2 =:= 'ror-i32'; AlCase_2 =:= 'ror-i64'; AlCase_2 =:= 'add-i'; AlCase_2 =:= 'sub-i'; AlCase_2 =:= 'add-i12'; AlCase_2 =:= 'sub-i12'; AlCase_2 =:= 'adds-i'; AlCase_2 =:= 'subs-i'; AlCase_2 =:= 'adds-i12'; AlCase_2 =:= 'subs-i12'; AlCase_2 =:= 'and-bm'; AlCase_2 =:= 'and-bm0'; AlCase_2 =:= 'orr-bm'; AlCase_2 =:= 'orr-bm0'; AlCase_2 =:= 'eor-bm'; AlCase_2 =:= 'eor-bm0'; AlCase_2 =:= ubfm; AlCase_2 =:= sbfm; AlCase_2 =:= 'ldr-x'; AlCase_2 =:= 'ldur-x'; AlCase_2 =:= 'ldr-w'; AlCase_2 =:= 'ldur-w'; AlCase_2 =:= 'ldrsw-x'; AlCase_2 =:= 'ldursw-x'; AlCase_2 =:= 'ldr-h'; AlCase_2 =:= 'ldur-h'; AlCase_2 =:= 'ldrsh-x'; AlCase_2 =:= 'ldursh-x'; AlCase_2 =:= 'ldr-b'; AlCase_2 =:= 'ldur-b'; AlCase_2 =:= 'ldrsb-x'; AlCase_2 =:= 'ldursb-x' -> [Op | [case (DstOv >= 0) of
    true -> DstOv;
    false -> al_nth(1, Ins)
end | al_cons(xa_be_a64_sw_map_src(al_nth(2, Ins), CsCopyM, RenM), al_cdr(al_cdr(al_cdr(Ins))))]];
        AlCase_3 when AlCase_3 =:= 'add-r'; AlCase_3 =:= 'sub-r'; AlCase_3 =:= 'adds-r'; AlCase_3 =:= 'subs-r'; AlCase_3 =:= 'add-r-lsl'; AlCase_3 =:= 'add-r-lsr'; AlCase_3 =:= 'add-r-asr'; AlCase_3 =:= 'sub-r-lsl'; AlCase_3 =:= 'sub-r-lsr'; AlCase_3 =:= 'sub-r-asr'; AlCase_3 =:= 'and-r'; AlCase_3 =:= 'bic-r'; AlCase_3 =:= 'orr-r'; AlCase_3 =:= 'eor-r'; AlCase_3 =:= 'orn-r'; AlCase_3 =:= 'and-r-lsl'; AlCase_3 =:= 'and-r-lsr'; AlCase_3 =:= 'and-r-asr'; AlCase_3 =:= 'orr-r-lsl'; AlCase_3 =:= 'orr-r-lsr'; AlCase_3 =:= 'orr-r-asr'; AlCase_3 =:= 'eor-r-lsl'; AlCase_3 =:= 'eor-r-lsr'; AlCase_3 =:= 'eor-r-asr'; AlCase_3 =:= mul; AlCase_3 =:= smulh; AlCase_3 =:= umulh; AlCase_3 =:= lslv; AlCase_3 =:= lsrv; AlCase_3 =:= asrv; AlCase_3 =:= rorv; AlCase_3 =:= rorv32; AlCase_3 =:= csel; AlCase_3 =:= csinc; AlCase_3 =:= csinv; AlCase_3 =:= csneg; AlCase_3 =:= 'ldr-rx'; AlCase_3 =:= 'ldr-rw'; AlCase_3 =:= 'ldrsw-rx'; AlCase_3 =:= 'ldr-rh'; AlCase_3 =:= 'ldrsh-rx'; AlCase_3 =:= 'ldr-rb'; AlCase_3 =:= 'ldrsb-rx' -> [Op | [case (DstOv >= 0) of
    true -> DstOv;
    false -> al_nth(1, Ins)
end | [xa_be_a64_sw_map_src(al_nth(2, Ins), CsCopyM, RenM) | al_cons(xa_be_a64_sw_map_src(al_nth(3, Ins), CsCopyM, RenM), al_cdr(al_cdr(al_cdr(al_cdr(Ins)))))]]];
        AlCase_4 when AlCase_4 =:= madd; AlCase_4 =:= msub -> [
            Op,
            case (DstOv >= 0) of
                true -> DstOv;
                false -> al_nth(1, Ins)
            end,
            xa_be_a64_sw_map_src(al_nth(2, Ins), CsCopyM, RenM),
            xa_be_a64_sw_map_src(al_nth(3, Ins), CsCopyM, RenM),
            xa_be_a64_sw_map_src(al_nth(4, Ins), CsCopyM, RenM)
        ];
        AlCase_5 when AlCase_5 =:= 'cmp-i'; AlCase_5 =:= 'cmn-i'; AlCase_5 =:= 'cmp-i12'; AlCase_5 =:= 'cmn-i12'; AlCase_5 =:= 'ccmp-i'; AlCase_5 =:= 'tst-bm'; AlCase_5 =:= 'tst-bm0'; AlCase_5 =:= cbz; AlCase_5 =:= cbnz; AlCase_5 =:= tbz; AlCase_5 =:= tbnz -> [Op | al_cons(xa_be_a64_sw_map_src(al_nth(1, Ins), CsCopyM, RenM), al_cdr(al_cdr(Ins)))];
        AlCase_6 when AlCase_6 =:= 'cmp-r'; AlCase_6 =:= 'cmp-r-asr63'; AlCase_6 =:= 'cmp-r-lsl'; AlCase_6 =:= 'cmp-r-lsr'; AlCase_6 =:= 'cmp-r-asr'; AlCase_6 =:= 'tst-r'; AlCase_6 =:= 'tst-r-lsl'; AlCase_6 =:= 'tst-r-lsr'; AlCase_6 =:= 'tst-r-asr' -> [Op | [xa_be_a64_sw_map_src(al_nth(1, Ins), CsCopyM, RenM) | al_cons(xa_be_a64_sw_map_src(al_nth(2, Ins), CsCopyM, RenM), al_cdr(al_cdr(al_cdr(Ins))))]];
        'ldp-off' -> [
            'ldp-off',
            al_nth(1, Ins),
            al_nth(2, Ins),
            xa_be_a64_sw_map_src(al_nth(3, Ins), CsCopyM, RenM),
            al_nth(4, Ins)
        ];
        _ -> Ins
    end.

%% Check that every bit set in `rmask` within `x19..x25` (`66584576`) has a mapping in `cs-copy-m` or `ren-m`.
xa_be_a64_sw_cs_reads_ok_r6(Rmask, CsCopyM, RenM, R) ->
    case (R > 25) of
        true -> true;
        false -> case ((not ((Rmask band al_wrap((1 bsl (R band 63)))) =:= 0)) andalso
            (not maps:is_key(R, CsCopyM)) andalso
            ((RenM =:= nil orelse RenM =:= []) orelse (not maps:is_key(R, RenM)))) of
            true -> nil;
            false -> xa_be_a64_sw_cs_reads_ok_r6(Rmask, CsCopyM, RenM, al_wrap((R + 1)))
        end
    end.

%% Check that every bit set in `rmask` within `x19..x25` (`66584576`) has a sunk copy in `cs-copy-m`.
xa_be_a64_sw_cs_reads_ok_p(Rmask, CsCopyM, R) ->
    xa_be_a64_sw_cs_reads_ok_r6(Rmask, CsCopyM, nil, R).

%% Pick the first free guaranteed-dead entry scratch GPR from `pool` (`10..15, 8`) not set in `used-m`.
xa_be_a64_sw_pick_ren(Pool, UsedM) ->
    case (Pool =:= nil orelse Pool =:= []) of
        true -> -1;
        false -> case ((UsedM band al_wrap((1 bsl (al_car(Pool) band 63)))) =:= 0) of
            true -> al_car(Pool);
            false -> xa_be_a64_sw_pick_ren(al_cdr(Pool), UsedM)
        end
    end.

%% Build `(mov-rr orig-d temp-r)` restore moves for every renamed entry in `ren-m` (for framed transitions after `sunk-movs`).
xa_be_a64_sw_ren_restores(Ks, RenM, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Ks),
            xa_be_a64_sw_ren_restores(al_cdr(Ks), RenM, al_cons(['mov-rr', D, maps:get(D, RenM, nil)], Acc))
    end.

%% Normalize a shrink-wrap `def1617` state (`nil` -> 0, `t` -> 1, or 2-bit mask `0..3`: bit 0 = `x16`, bit 1 = `x17`).
% local
xa_be_a64_sw_d1617(D) ->
    case is_number(D) of
        true -> D;
        false -> case (D =:= nil orelse D =:= []) of
            true -> 0;
            false -> 1
        end
    end.

%% Check whether an instruction with read mask `rm` reads `x16` or `x17` before it has been defined in `d1617`.
% local
xa_be_a64_sw_raw1617_p(Rm, D1617) ->
    Dm = xa_be_a64_sw_d1617(D1617),
    ((((Dm band 1) =:= 0) andalso (not ((Rm band 65536) =:= 0))) orelse
        (((Dm band 2) =:= 0) andalso (not ((Rm band 131072) =:= 0)))).

%% Check whether branch read register `rr` reads `x16` or `x17` before it has been defined in `d1617`.
% local
xa_be_a64_sw_br_raw1617_p(Rr, D1617) ->
    Dm = xa_be_a64_sw_d1617(D1617),
    ((((Dm band 1) =:= 0) andalso (Rr =:= 16)) orelse (((Dm band 2) =:= 0) andalso (Rr =:= 17))).

%% Advance 2-bit `def1617` mask after a pure instruction reading `rm` and writing `wm`.
% local
xa_be_a64_sw_next_d1617(D1617, Rm, Wm) ->
    Dm = xa_be_a64_sw_d1617(D1617),
    B16 = case (((Rm band 65536) =:= 0) andalso (not ((Wm band 65536) =:= 0))) of
        true -> 1;
        false -> 0
    end,
    B17 = case (((Rm band 131072) =:= 0) andalso (not ((Wm band 131072) =:= 0))) of
        true -> 2;
        false -> 0
    end,
    (Dm bor (B16 bor B17)).

%% Fast O(1) prefix scan collecting candidate local early-exit branch targets (including across renamable pure ops
%% and at most one post-branch join label), stopping on any `pro -> pfx` RAW read of `x16` or `x17`.
xa_be_a64_sw_prefix_cands(Xs, CsCopyM, DefCsM, ForbidWm, Def1617, SeenBr, SeenJoin, CandM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> CandM;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            Bi = xa_be_a64_sw_br_info(Ins),
            case ((not al_truthy(SeenJoin)) andalso
                (Op =:= lbl) andalso
                al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(1, Ins)))) of
                true -> xa_be_a64_sw_prefix_cands(al_cdr(Xs), CsCopyM, DefCsM, ForbidWm, Def1617, SeenBr, true, CandM);
                false -> case (not (Bi =:= nil orelse Bi =:= [])) of
                    true -> Rr = al_nth(1, Bi),
                    case (al_truthy(xa_be_a64_sw_br_raw1617_p(Rr, Def1617)) orelse
                        ((Rr >= 19) andalso
                            (Rr =< 25) andalso
                            (not maps:is_key(Rr, CsCopyM)) andalso
                            (not maps:is_key(Rr, DefCsM)))) of
                        true -> CandM;
                        false ->
                            xa_be_a64_sw_prefix_cands(
                                al_cdr(Xs),
                                CsCopyM,
                                DefCsM,
                                ForbidWm,
                                Def1617,
                                true,
                                SeenJoin,
                                al_put(case (CandM =:= nil orelse CandM =:= []) of
                                    true -> #{};
                                    false -> CandM
                                end, al_nth(2, Bi), true)
                            )
                    end;
                    false -> case ((not al_truthy(SeenBr)) andalso
                        (not al_truthy(SeenJoin)) andalso
                        (Op =:= 'mov-rr') andalso
                        (al_nth(1, Ins) >= 19) andalso
                        (al_nth(1, Ins) =< 25) andalso
                        (al_nth(2, Ins) >= 0) andalso
                        (al_nth(2, Ins) =< 7) andalso
                        (not maps:is_key(al_nth(1, Ins), CsCopyM))) of
                        true -> xa_be_a64_sw_prefix_cands(
                            al_cdr(Xs),
                            al_put(CsCopyM, al_nth(1, Ins), al_nth(2, Ins)),
                            DefCsM,
                            (ForbidWm bor al_wrap((1 bsl (al_nth(2, Ins) band 63)))),
                            Def1617,
                            nil,
                            nil,
                            CandM
                        );
                        false -> Pi = xa_be_a64_sw_pure_info(Ins),
                        case ((not (Pi =:= nil orelse Pi =:= [])) andalso
                            (not al_truthy(xa_be_a64_sw_raw1617_p(al_car(Pi), Def1617))) andalso
                            al_truthy(xa_be_a64_sw_cs_reads_ok_r6(al_car(Pi), CsCopyM, DefCsM, 19))) of
                            true ->
                                Wm = al_cdr(Pi),
                                D1617 = xa_be_a64_sw_next_d1617(Def1617, al_car(Pi), Wm),
                                OkW = (((Wm band ForbidWm) =:= 0) orelse
                                    ((not (Op =:= movk)) andalso
                                        (not (Op =:= 'ldp-off')) andalso
                                        (al_nth(1, Ins) >= 0) andalso
                                        (al_nth(1, Ins) =< 25) andalso
                                        (not maps:is_key(al_nth(1, Ins), CsCopyM)))),
                                Dcs1 = case (al_truthy(OkW) andalso
                                    (not (Wm =:= 0)) andalso
                                    (al_nth(1, Ins) >= 19) andalso
                                    (al_nth(1, Ins) =< 25)) of
                                    true -> al_put(DefCsM, al_nth(1, Ins), true);
                                    false -> DefCsM
                                end,
                                case al_truthy(OkW) of
                                    true -> xa_be_a64_sw_prefix_cands(al_cdr(Xs), CsCopyM, Dcs1, ForbidWm, D1617, SeenBr, SeenJoin, CandM);
                                    false -> CandM
                                end;
                            false -> CandM
                        end
                    end
                end
            end
    end.

%% Parse a clean framed epilogue tail (optional inner `lbl`, optional `str xzr, [x28,#224]`, 0..8 callee restores,
%% `mov sp, x29; ldp x29, x30; ret | b ext`, or 1-hop `b L_epi`); returns `(list kind arg mvclr has-inner)` or nil.
xa_be_a64_sw_parse_epi(Xs, Nrest, Mvclr, HasInner, EpiLblM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= lbl) of
                true -> xa_be_a64_sw_parse_epi(al_cdr(Xs), Nrest, Mvclr, true, EpiLblM);
                false -> case ((not al_truthy(Mvclr)) andalso (Nrest =:= 0) andalso (Ins =:= ['str-x', 31, 28, 224])) of
                    true -> xa_be_a64_sw_parse_epi(al_cdr(Xs), Nrest, true, HasInner, EpiLblM);
                    false -> case ((Nrest < 8) andalso
                        (Op =:= 'ldur-x') andalso
                        (al_nth(2, Ins) =:= 29) andalso
                        (al_nth(3, Ins) < 0) andalso
                        (al_nth(1, Ins) >= 19) andalso
                        (al_nth(1, Ins) =< 25)) of
                        true -> xa_be_a64_sw_parse_epi(al_cdr(Xs), al_wrap((Nrest + 1)), Mvclr, HasInner, EpiLblM);
                        false -> case ((Nrest < 8) andalso
                            (Op =:= 'ldp-off') andalso
                            (al_nth(3, Ins) =:= 29) andalso
                            (al_nth(4, Ins) < 0) andalso
                            (al_nth(1, Ins) >= 19) andalso
                            (al_nth(1, Ins) =< 25) andalso
                            (al_nth(2, Ins) >= 19) andalso
                            (al_nth(2, Ins) =< 25)) of
                            true -> xa_be_a64_sw_parse_epi(al_cdr(Xs), al_wrap((Nrest + 1)), Mvclr, HasInner, EpiLblM);
                            false -> case ((Nrest < 8) andalso
                                (Op =:= 'ldur-d') andalso
                                (al_nth(2, Ins) =:= 29) andalso
                                (al_nth(3, Ins) < 0) andalso
                                (al_nth(1, Ins) >= 8) andalso
                                (al_nth(1, Ins) =< 15)) of
                                true -> xa_be_a64_sw_parse_epi(al_cdr(Xs), al_wrap((Nrest + 1)), Mvclr, HasInner, EpiLblM);
                                false -> case ((Nrest < 8) andalso
                                    (Op =:= 'ldp-d-off') andalso
                                    (al_nth(3, Ins) =:= 29) andalso
                                    (al_nth(4, Ins) < 0) andalso
                                    (al_nth(1, Ins) >= 8) andalso
                                    (al_nth(1, Ins) =< 15) andalso
                                    (al_nth(2, Ins) >= 8) andalso
                                    (al_nth(2, Ins) =< 15)) of
                                    true -> xa_be_a64_sw_parse_epi(al_cdr(Xs), al_wrap((Nrest + 1)), Mvclr, HasInner, EpiLblM);
                                    false -> case ((Ins =:= ['mov-rr', 31, 29]) andalso
                                        al_pairp(al_cdr(Xs)) andalso
                                        (al_nth(1, Xs) =:= ['ldp-post', 29, 30, 31, 2]) andalso
                                        al_pairp(al_cdr(al_cdr(Xs)))) of
                                        true -> Tm = al_nth(2, Xs),
                                        Top = al_car(Tm),
                                        case (Top =:= ret) of
                                            true -> [ret, nil, Mvclr, HasInner];
                                            false -> case ((Top =:= b) andalso
                                                (not al_truthy(Mvclr)) andalso
                                                (not al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(1, Tm))))) of
                                                true -> [tail, al_nth(1, Tm), nil, HasInner];
                                                false -> nil
                                            end
                                        end;
                                        false -> case ((Nrest =:= 0) andalso
                                            (Op =:= b) andalso
                                            (not (EpiLblM =:= nil orelse EpiLblM =:= [])) andalso
                                            maps:is_key(al_nth(1, Ins), EpiLblM)) of
                                            true -> [
                                                ret,
                                                nil,
                                                case Mvclr of
                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                    _ ->
                                                        maps:get(al_nth(1, Ins), EpiLblM, nil)
                                                end,
                                                HasInner
                                            ];
                                            false -> nil
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Collect local shared-epilogue labels (`L -> mvclr-p`) starting immediately with a canonical framed `ret` epilogue.
xa_be_a64_sw_collect_epi_lbls(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= lbl) andalso al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(1, Ins)))) of
                true ->
                    Ep = xa_be_a64_sw_parse_epi(al_cdr(Xs), 0, nil, nil, nil),
                    xa_be_a64_sw_collect_epi_lbls(
                        al_cdr(Xs),
                        case ((not (Ep =:= nil orelse Ep =:= [])) andalso (al_nth(0, Ep) =:= ret)) of
                            true -> al_put(M, al_nth(1, Ins), al_nth(2, Ep));
                            false -> M
                        end
                    );
                false -> xa_be_a64_sw_collect_epi_lbls(al_cdr(Xs), M)
            end
    end.

%% Parse a clean early-exit block body (0..6 pure ops + epilogue `ret`/`tail`, or 0..3 pure ops + noreturn trap `bl; brk`).
%% Returns `(list kind body arg mvclr has-inner)` or nil.
xa_be_a64_sw_parse_exit_body(Xs, K, Acc, EpiLblM) ->
    Epi = xa_be_a64_sw_parse_epi(Xs, 0, nil, nil, EpiLblM),
    case (not (Epi =:= nil orelse Epi =:= [])) of
        true -> [al_nth(0, Epi), lists:reverse(Acc), al_nth(1, Epi), al_nth(2, Epi), al_nth(3, Epi)];
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> nil;
            false -> case ((K =< 3) andalso
                (al_car(al_car(Xs)) =:= bl) andalso
                al_truthy(xa_be_a64_peep_noreturn_trap_p(al_nth(1, al_car(Xs)))) andalso
                al_pairp(al_cdr(Xs)) andalso
                (al_car(al_car(al_cdr(Xs))) =:= brk)) of
                true -> [trap, lists:reverse(Acc), al_nth(1, al_car(Xs)), nil, nil];
                false -> case (K >= 6) of
                    true -> nil;
                    false -> Ins = al_car(Xs),
                    Pi = xa_be_a64_sw_pure_info(Ins),
                    case ((not (Pi =:= nil orelse Pi =:= [])) andalso ((al_cdr(Pi) band 536608768) =:= 0)) of
                        true -> xa_be_a64_sw_parse_exit_body(al_cdr(Xs), al_wrap((K + 1)), al_cons(Ins, Acc), EpiLblM);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Strictly single-block proof that scratch `r` (`x16`/`x17`) is overwritten before being read in `xs` (direct `bl` never reads `x16`/`x17`).
xa_be_a64_sw_scratch_dead_bl_p(Xs, R, Fuel) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false -> Ins = al_car(Xs),
        Op = al_car(Ins),
        case al_truthy(xa_be_a64_peep_kills_gpr_p(Ins, R)) of
            true -> true;
            false -> case ((Op =:= ret) orelse (Op =:= bl)) of
                true -> true;
                false -> case ((Op =:= lbl) orelse
                    (Op =:= b) orelse
                    (Op =:= 'b-far') orelse
                    (Op =:= bcond) orelse
                    (Op =:= 'bcond-far') orelse
                    (Op =:= cbz) orelse
                    (Op =:= cbnz) orelse
                    (Op =:= tbz) orelse
                    (Op =:= tbnz) orelse
                    (Op =:= br) orelse
                    (Op =:= blr)) of
                    true -> nil;
                    false -> case al_truthy(xa_be_a64_peep_not_reads_gpr_p(Ins, R)) of
                        true -> xa_be_a64_sw_scratch_dead_bl_p(al_cdr(Xs), R, al_wrap((Fuel - 1)));
                        false -> nil
                    end
                end
            end
        end
    end.

%% Verify local label `tgt` appears in `xs` and scratch `r` (`x16`/`x17`) is dead immediately after `(lbl tgt)`.
xa_be_a64_sw_lbl_scratch_dead_p(Xs, Tgt, R) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Xs)) =:= lbl) andalso (al_nth(1, al_car(Xs)) =:= Tgt)) of
            true -> xa_be_a64_sw_scratch_dead_bl_p(al_cdr(Xs), R, 12);
            false -> xa_be_a64_sw_lbl_scratch_dead_p(al_cdr(Xs), Tgt, R)
        end
    end.

%% Parse a 1-hop split early-exit block (`0..3` pure ops + conditional branch to local `L_framed` where `x16`/`x17` are
%% dead + clean `ret`/`tail` exit), returning `(list 'split chk-body br-ins lfrm eb)` or nil.
xa_be_a64_sw_parse_split_exit(Xs, K, Acc, EpiLblM, FullRest) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Bi = xa_be_a64_sw_br_info(Ins),
            case (not (Bi =:= nil orelse Bi =:= [])) of
                true -> Lfrm = al_nth(2, Bi),
                case (al_truthy(xa_be_a64_peep_local_lbl_p(Lfrm)) andalso
                    al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(FullRest, Lfrm, 16)) andalso
                    al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(FullRest, Lfrm, 17))) of
                    true ->
                        Eb = xa_be_a64_sw_parse_exit_body(al_cdr(Xs), 0, nil, EpiLblM),
                        case ((not (Eb =:= nil orelse Eb =:= [])) andalso
                            ((al_nth(0, Eb) =:= ret) orelse (al_nth(0, Eb) =:= tail))) of
                            true -> [split, lists:reverse(Acc), Ins, Lfrm, Eb];
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case (K >= 3) of
                    true -> nil;
                    false -> Pi = xa_be_a64_sw_pure_info(Ins),
                    case ((not (Pi =:= nil orelse Pi =:= [])) andalso ((al_cdr(Pi) band 536608768) =:= 0)) of
                        true -> xa_be_a64_sw_parse_split_exit(al_cdr(Xs), al_wrap((K + 1)), al_cons(Ins, Acc), EpiLblM, FullRest);
                        false -> nil
                    end
                end
            end
    end.

%% Collect all clean direct `'ret`/`'tail` exit blocks across `xs` into map `lbl -> eb` for 2-way/inverted split matching.
xa_be_a64_sw_collect_all_exits(Xs, EpiLblM, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= lbl) andalso al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(1, Ins)))) of
                true ->
                    Eb = xa_be_a64_sw_parse_exit_body(al_cdr(Xs), 0, nil, EpiLblM),
                    xa_be_a64_sw_collect_all_exits(
                        al_cdr(Xs),
                        EpiLblM,
                        case ((not (Eb =:= nil orelse Eb =:= [])) andalso
                            ((al_nth(0, Eb) =:= ret) orelse (al_nth(0, Eb) =:= tail))) of
                            true -> al_put(M, al_nth(1, Ins), Eb);
                            false -> M
                        end
                    );
                false -> xa_be_a64_sw_collect_all_exits(al_cdr(Xs), EpiLblM, M)
            end
    end.

%% Parse a pure 2-way all-exit block (`1..2` pure guard-and-branch steps targeting clean `'ret`/`'tail` exits in
%% `all-exit-m`, followed by a clean `'ret`/`'tail` fallthrough, tolerating a leading label before the fallthrough).
xa_be_a64_sw_parse_exit2(Xs, K, CurAcc, Steps, Nsteps, AllExitM, EpiLblM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            XsFt = case ((Nsteps > 0) andalso (al_car(al_car(Xs)) =:= lbl)) of
                true -> al_cdr(Xs);
                false -> Xs
            end,
            Ft = case (Nsteps > 0) of
                true -> xa_be_a64_sw_parse_exit_body(XsFt, 0, nil, EpiLblM);
                false -> nil
            end,
            case ((not (Ft =:= nil orelse Ft =:= [])) andalso
                ((al_nth(0, Ft) =:= ret) orelse (al_nth(0, Ft) =:= tail))) of
                true -> [exit2, lists:reverse(Steps), Ft];
                false ->
                    Ins = al_car(Xs),
                    Bi = xa_be_a64_sw_br_info(Ins),
                    case ((not (Bi =:= nil orelse Bi =:= [])) andalso
                        (Nsteps < 2) andalso
                        maps:is_key(al_nth(2, Bi), AllExitM)) of
                        true -> xa_be_a64_sw_parse_exit2(
                            al_cdr(Xs),
                            0,
                            nil,
                            al_cons([lists:reverse(CurAcc), Ins, maps:get(al_nth(2, Bi), AllExitM, nil)], Steps),
                            al_wrap((Nsteps + 1)),
                            AllExitM,
                            EpiLblM
                        );
                        false -> case (K >= 2) of
                            true -> nil;
                            false -> Pi = xa_be_a64_sw_pure_info(Ins),
                            case ((not (Pi =:= nil orelse Pi =:= [])) andalso (al_cdr(Pi) =:= 0)) of
                                true ->
                                    xa_be_a64_sw_parse_exit2(
                                        al_cdr(Xs),
                                        al_wrap((K + 1)),
                                        al_cons(Ins, CurAcc),
                                        Steps,
                                        Nsteps,
                                        AllExitM,
                                        EpiLblM
                                    );
                                false -> nil
                            end
                        end
                    end
            end
    end.

%% Collect pure 2-way all-exit blocks into `all-exit-m` (second pass after direct exits).
xa_be_a64_sw_collect_exit2s(Xs, AllExitM, EpiLblM, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= lbl) andalso
                al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(1, Ins))) andalso
                (not maps:is_key(al_nth(1, Ins), AllExitM))) of
                true ->
                    E2 = xa_be_a64_sw_parse_exit2(al_cdr(Xs), 0, nil, nil, 0, AllExitM, EpiLblM),
                    xa_be_a64_sw_collect_exit2s(
                        al_cdr(Xs),
                        AllExitM,
                        EpiLblM,
                        case (E2 =:= nil orelse E2 =:= []) of
                            true -> M;
                            false -> al_put(M, al_nth(1, Ins), E2)
                        end
                    );
                false -> xa_be_a64_sw_collect_exit2s(al_cdr(Xs), AllExitM, EpiLblM, M)
            end
    end.

%% Parse an inverted split early-exit block at local `lbl` (where `x16`/`x17` and NZCV flags are dead at `lbl`):
%% `1..3` flag-only (`wm == 0`) guard checks branching to clean exits in `ex2-m`, with fallthrough entering `<pro>; b lbl`.
xa_be_a64_sw_parse_inv_split(Lbl, Xs, K, CurAcc, Steps, Nsteps, Ex2M) ->
    case ((Nsteps =:= 0) andalso
        (K =:= 0) andalso
        (not al_truthy(xa_be_a64_peep_flags_dead_blk_p(Xs, nil, 8)))) of
        true -> nil;
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> case ((Nsteps > 0) andalso (CurAcc =:= nil orelse CurAcc =:= [])) of
                true -> ['inv-split', Lbl, lists:reverse(Steps)];
                false -> nil
            end;
            false -> case (Nsteps >= 3) of
                true -> ['inv-split', Lbl, lists:reverse(Steps)];
                false -> Ins = al_car(Xs),
                Bi = xa_be_a64_sw_br_info(Ins),
                case ((not (Bi =:= nil orelse Bi =:= [])) andalso maps:is_key(al_nth(2, Bi), Ex2M)) of
                    true -> xa_be_a64_sw_parse_inv_split(
                        Lbl,
                        al_cdr(Xs),
                        0,
                        nil,
                        al_cons([lists:reverse(CurAcc), Ins, maps:get(al_nth(2, Bi), Ex2M, nil)], Steps),
                        al_wrap((Nsteps + 1)),
                        Ex2M
                    );
                    false -> case ((K < 2) andalso
                        al_truthy(begin
                            Pi = xa_be_a64_sw_pure_info(Ins),
                            ((not (Pi =:= nil orelse Pi =:= [])) andalso (al_cdr(Pi) =:= 0))
                        end)) of
                        true -> xa_be_a64_sw_parse_inv_split(
                            Lbl,
                            al_cdr(Xs),
                            al_wrap((K + 1)),
                            al_cons(Ins, CurAcc),
                            Steps,
                            Nsteps,
                            Ex2M
                        );
                        false -> case (Nsteps > 0) of
                            true -> ['inv-split', Lbl, lists:reverse(Steps)];
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Single-pass scan over `rest` collecting clean direct, 1-hop split, 2-way, or inverted-split exit specs for `cand-m`.
xa_be_a64_sw_scan_exits(Xs, FullRest, CandM, EpiLblM, Ex2M, AllowSplitP, X16Ok, X17Ok, PrevTerm, CleanM, RefM, FallM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [CleanM, RefM, FallM];
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            RefLbl = case Op of
                AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= 'u64-lbl'; AlCase_1 =:= addr -> al_nth(1, Ins);
                AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= 'bcond-far'; AlCase_2 =:= cbz; AlCase_2 =:= 'cbz-far'; AlCase_2 =:= cbnz; AlCase_2 =:= 'cbnz-far'; AlCase_2 =:= 'adr-lbl'; AlCase_2 =:= 'adr-lbl-add'; AlCase_2 =:= 'adr-ldr-x' -> al_nth(2, Ins);
                AlCase_3 when AlCase_3 =:= tbz; AlCase_3 =:= 'tbz-far'; AlCase_3 =:= tbnz; AlCase_3 =:= 'tbnz-far'; AlCase_3 =:= 'adr-str-x' -> al_nth(3, Ins);
                _ -> nil
            end,
            RefM1 = case ((not (RefLbl =:= nil orelse RefLbl =:= [])) andalso maps:is_key(RefLbl, CandM)) of
                true ->
                    C = maps:get(RefLbl, RefM, nil),
                    al_put(RefM, RefLbl, case (C =:= nil orelse C =:= []) of
    true -> 1;
    false -> al_wrap((C + 1))
end);
                false -> RefM
            end,
            IsTerm = ((Op =:= b) orelse (Op =:= 'b-far') orelse (Op =:= ret) orelse (Op =:= brk) orelse (Op =:= br)),
            case ((Op =:= lbl) andalso maps:is_key(al_nth(1, Ins), CandM)) of
                true ->
                    L = al_nth(1, Ins),
                    Eb0 = xa_be_a64_sw_parse_exit_body(al_cdr(Xs), 0, nil, EpiLblM),
                    Eb = case (not (Eb0 =:= nil orelse Eb0 =:= [])) of
                        true -> Eb0;
                        false -> case (al_truthy(AllowSplitP) andalso maps:is_key(L, Ex2M)) of
                            true -> maps:get(L, Ex2M, nil);
                            false -> case al_truthy(AllowSplitP) of
                                true -> Sp1 = xa_be_a64_sw_parse_split_exit(al_cdr(Xs), 0, nil, EpiLblM, FullRest),
                                case (not (Sp1 =:= nil orelse Sp1 =:= [])) of
                                    true -> Sp1;
                                    false -> case (al_truthy(xa_be_a64_peep_local_lbl_p(L)) andalso
                                        (al_truthy(X16Ok) orelse al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(FullRest, L, 16))) andalso
                                        (al_truthy(X17Ok) orelse al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(FullRest, L, 17)))) of
                                        true -> xa_be_a64_sw_parse_inv_split(L, al_cdr(Xs), 0, nil, nil, 0, Ex2M);
                                        false -> nil
                                    end
                                end;
                                false -> nil
                            end
                        end
                    end,
                    Cm1 = case (Eb =:= nil orelse Eb =:= []) of
                        true -> CleanM;
                        false -> al_put(CleanM, L, Eb)
                    end,
                    Fm1 = case al_truthy(PrevTerm) of
                        true -> FallM;
                        false -> al_put(FallM, L, true)
                    end,
                    xa_be_a64_sw_scan_exits(
                        al_cdr(Xs),
                        FullRest,
                        CandM,
                        EpiLblM,
                        Ex2M,
                        AllowSplitP,
                        X16Ok,
                        X17Ok,
                        nil,
                        Cm1,
                        RefM1,
                        Fm1
                    );
                false ->
                    xa_be_a64_sw_scan_exits(
                        al_cdr(Xs),
                        FullRest,
                        CandM,
                        EpiLblM,
                        Ex2M,
                        AllowSplitP,
                        X16Ok,
                        X17Ok,
                        case (Op =:= lbl) of
                            true -> nil;
                            false -> IsTerm
                        end,
                        CleanM,
                        RefM1,
                        FallM
                    )
            end
    end.

%% Verify no register read by `rmask` maps through `(cs-copy-m, ren-m)` to a physical register already overwritten in `written`.
xa_be_a64_sw_srcs_unclob_r6(Rmask, CsCopyM, RenM, Written, R) ->
    case (R > 25) of
        true -> true;
        false -> case (not ((Rmask band al_wrap((1 bsl (R band 63)))) =:= 0)) of
            true -> Pr = xa_be_a64_sw_map_src(R, CsCopyM, RenM),
            case ((not (Pr =:= R)) andalso (not ((Written band al_wrap((1 bsl (Pr band 63)))) =:= 0))) of
                true -> nil;
                false -> xa_be_a64_sw_srcs_unclob_r6(Rmask, CsCopyM, RenM, Written, al_wrap((R + 1)))
            end;
            false -> xa_be_a64_sw_srcs_unclob_r6(Rmask, CsCopyM, RenM, Written, al_wrap((R + 1)))
        end
    end.

%% Compute the 29-bit mask of all active physical scratch temp registers (`tr`) currently held in `ren-m`.
xa_be_a64_sw_ren_tr_mask(Ks, RenM, Mask) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Mask;
        false ->
            xa_be_a64_sw_ren_tr_mask(
                al_cdr(Ks),
                RenM,
                (Mask bor al_wrap((1 bsl (maps:get(al_car(Ks), RenM, nil) band 63))))
            )
    end.

%% Emit `(mov-rr d tr)` restores for every remaining renamed ABI arg/return reg (`x0` when `only-x0-p`, else `x0..x7`).
xa_be_a64_sw_exit_ren_restores(Ks, RenM, OnlyX0P, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Ks),
            case al_truthy(case al_truthy(OnlyX0P) of
                true -> (D =:= 0);
                false -> ((D >= 0) andalso (D =< 7))
            end) of
                true ->
                    xa_be_a64_sw_exit_ren_restores(
                        al_cdr(Ks),
                        RenM,
                        OnlyX0P,
                        al_cons(['mov-rr', D, maps:get(D, RenM, nil)], Acc)
                    );
                false -> xa_be_a64_sw_exit_ren_restores(al_cdr(Ks), RenM, OnlyX0P, Acc)
            end
    end.

%% Remove overwritten destination register(s) of `ins` from `ren-m` when `wm != 0`.
xa_be_a64_sw_ren_del_dst(Ins, Wm, RenM) ->
    case ((Wm =:= 0) orelse (RenM =:= nil orelse RenM =:= []) orelse (al_len(RenM) =:= 0)) of
        true -> RenM;
        false -> case (al_car(Ins) =:= 'ldp-off') of
            true -> R0 = case maps:is_key(al_nth(1, Ins), RenM) of
                true -> maps:remove(al_nth(1, Ins), RenM);
                false -> RenM
            end,
            case maps:is_key(al_nth(2, Ins), R0) of
                true -> maps:remove(al_nth(2, Ins), R0);
                false -> R0
            end;
            false -> case maps:is_key(al_nth(1, Ins), RenM) of
                true -> maps:remove(al_nth(1, Ins), RenM);
                false -> RenM
            end
        end
    end.

%% Forward-substitute `(cs-copy-m, ren-m)` into a pure body while enforcing `forbid-wm` and `def1617`,
%% returning `(list ok-p rewritten-body written-mask def1617-out ren-m-out)`.
xa_be_a64_sw_subst_body_r6(Body, CsCopyM, RenM, Written, ForbidWm, Def1617, Acc) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> [true, lists:reverse(Acc), Written, xa_be_a64_sw_d1617(Def1617), RenM];
        false ->
            Ins = al_car(Body),
            Pi = xa_be_a64_sw_pure_info(Ins),
            case (Pi =:= nil orelse Pi =:= []) of
                true -> [nil, nil, 0, 0, RenM];
                false ->
                    Rm = al_car(Pi),
                    Wm = al_cdr(Pi),
                    case (not ((Wm band ForbidWm) =:= 0)) of
                        true -> [nil, nil, 0, 0, RenM];
                        false -> case ((al_car(Ins) =:= movk) andalso
                            (not (RenM =:= nil orelse RenM =:= [])) andalso
                            maps:is_key(al_nth(1, Ins), RenM)) of
                            true -> [nil, nil, 0, 0, RenM];
                            false -> case al_truthy(xa_be_a64_sw_raw1617_p(Rm, Def1617)) of
                                true -> [nil, nil, 0, 0, RenM];
                                false -> case (not al_truthy(xa_be_a64_sw_cs_reads_ok_r6(Rm, CsCopyM, RenM, 19))) of
                                    true -> [nil, nil, 0, 0, RenM];
                                    false -> case (not al_truthy(xa_be_a64_sw_srcs_unclob_r6(Rm, CsCopyM, RenM, Written, 0))) of
                                        true -> [nil, nil, 0, 0, RenM];
                                        false -> Rw = xa_be_a64_sw_subst_r6(Ins, CsCopyM, RenM, -1),
                                        Rm1 = xa_be_a64_sw_ren_del_dst(Ins, Wm, RenM),
                                        D1617 = xa_be_a64_sw_next_d1617(Def1617, Rm, Wm),
                                        case (Rw =:= drop) of
                                            true -> xa_be_a64_sw_subst_body_r6(al_cdr(Body), CsCopyM, Rm1, Written, ForbidWm, D1617, Acc);
                                            false ->
                                                xa_be_a64_sw_subst_body_r6(
                                                    al_cdr(Body),
                                                    CsCopyM,
                                                    Rm1,
                                                    (Written bor Wm),
                                                    ForbidWm,
                                                    D1617,
                                                    al_cons(Rw, Acc)
                                                )
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Forward-substitute `cs-copy-m` into a pure body while enforcing `forbid-wm` and `def1617` (compatibility wrapper).
xa_be_a64_sw_subst_body_ex(Body, CsCopyM, Written, ForbidWm, Def1617, Acc) ->
    R = xa_be_a64_sw_subst_body_r6(Body, CsCopyM, nil, Written, ForbidWm, Def1617, Acc),
    [al_nth(0, R), al_nth(1, R), al_nth(2, R), al_nth(3, R)].

%% Forward-substitute `(cs-copy-m, ren-m)` into a clean exit body.
xa_be_a64_sw_subst_exit_body(Body, CsCopyM, Written, Def1617, Acc) ->
    R = xa_be_a64_sw_subst_body_r6(Body, CsCopyM, nil, Written, 536608768, Def1617, Acc),
    al_cons(al_nth(0, R), al_nth(1, R)).

%% Verify no `cs` register in `19..25` read by `rmask` maps to a source register already overwritten in `written`.
xa_be_a64_sw_cs_srcs_unclob_p(Rmask, CsCopyM, Written, R) ->
    xa_be_a64_sw_srcs_unclob_r6(Rmask, CsCopyM, nil, Written, R).

%% Build a flat direct exit stub instruction list for `'ret`/`'tail`/`'trap` under `(cs-copy-m, ren-m, written, def1617)`.
%% Protects live renamed temp registers in `ren-m` and restores any remaining renamed `x0..x7` before exiting.
xa_be_a64_sw_build_direct_stub(Eb, CsCopyM, RenM, Written, Def1617) ->
    TrMask = case ((RenM =:= nil orelse RenM =:= []) orelse (al_len(RenM) =:= 0)) of
        true -> 0;
        false -> xa_be_a64_sw_ren_tr_mask(maps:keys(RenM), RenM, 0)
    end,
    Sb = xa_be_a64_sw_subst_body_r6(
        al_nth(1, Eb),
        CsCopyM,
        RenM,
        Written,
        (536608768 bor TrMask),
        Def1617,
        nil
    ),
    case (not al_truthy(al_nth(0, Sb))) of
        true -> nil;
        false ->
            Kind = al_nth(0, Eb),
            Arg = al_nth(2, Eb),
            Mvclr = al_nth(3, Eb),
            RmAfter = al_nth(4, Sb),
            ExRest = case ((RmAfter =:= nil orelse RmAfter =:= []) orelse (al_len(RmAfter) =:= 0)) of
                true -> nil;
                false ->
                    xa_be_a64_sw_exit_ren_restores(
                        maps:keys(RmAfter),
                        RmAfter,
                        case (Kind =:= ret) of true -> Mvclr; false -> nil end,
                        nil
                    )
            end,
            Body = case (ExRest =:= nil orelse ExRest =:= []) of
                true -> al_nth(1, Sb);
                false -> xa_append_fast(al_nth(1, Sb), ExRest)
            end,
            case Kind of
                ret -> xa_append_fast(
                    Body,
                    case al_truthy(Mvclr) of
                        true -> [['str-x', 31, 28, 224], [ret]];
                        false -> [[ret]]
                    end
                );
                tail -> xa_append_fast(Body, [[b, Arg]]);
                trap -> xa_append_fast(Body, [['stp-pre', 29, 30, 31, -2], ['mov-rr', 29, 31], [bl, Arg], [brk, 0]]);
                _ -> nil
            end
    end.

%% Validate and substitute flat `steps` (each targeting a direct exit) under `(cs-copy-m, ren-m, def1617)`.
xa_be_a64_sw_build_flat_steps(Steps, CsCopyM, RenM, Def1617, Acc) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            St = al_car(Steps),
            Chk = al_nth(0, St),
            BrIns = al_nth(1, St),
            Teb = al_nth(2, St),
            Sb = xa_be_a64_sw_subst_body_r6(Chk, CsCopyM, RenM, 0, 536870911, Def1617, nil),
            case (not al_truthy(al_nth(0, Sb))) of
                true -> nil;
                false ->
                    Bi = xa_be_a64_sw_br_info(BrIns),
                    Rr = al_nth(1, Bi),
                    BrOk = case (Rr < 0) of
                        true -> true;
                        false -> case al_truthy(xa_be_a64_sw_br_raw1617_p(Rr, Def1617)) of
                            true -> nil;
                            false -> case ((Rr >= 19) andalso (Rr =< 25)) of
                                true -> (maps:is_key(Rr, CsCopyM) orelse maps:is_key(Rr, RenM));
                                false -> true
                            end
                        end
                    end,
                    case (not al_truthy(BrOk)) of
                        true -> nil;
                        false ->
                            BrRw = xa_be_a64_sw_subst_r6(BrIns, CsCopyM, RenM, -1),
                            Tstub = xa_be_a64_sw_build_direct_stub(Teb, CsCopyM, RenM, 0, Def1617),
                            case (Tstub =:= nil orelse Tstub =:= []) of
                                true -> nil;
                                false ->
                                    xa_be_a64_sw_build_flat_steps(
                                        al_cdr(Steps),
                                        CsCopyM,
                                        RenM,
                                        Def1617,
                                        al_cons([al_nth(1, Sb), BrRw, Tstub], Acc)
                                    )
                            end
                    end
            end
    end.

%% Validate and substitute `steps` of an `'inv-split` spec (targeting direct or `'exit2` exits) under `(cs-copy-m, ren-m, def1617)`.
xa_be_a64_sw_build_steps(Steps, CsCopyM, RenM, Def1617, Acc) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            St = al_car(Steps),
            Chk = al_nth(0, St),
            BrIns = al_nth(1, St),
            Teb = al_nth(2, St),
            Sb = xa_be_a64_sw_subst_body_r6(Chk, CsCopyM, RenM, 0, 536870911, Def1617, nil),
            case (not al_truthy(al_nth(0, Sb))) of
                true -> nil;
                false ->
                    Bi = xa_be_a64_sw_br_info(BrIns),
                    Rr = al_nth(1, Bi),
                    BrOk = case (Rr < 0) of
                        true -> true;
                        false -> case al_truthy(xa_be_a64_sw_br_raw1617_p(Rr, Def1617)) of
                            true -> nil;
                            false -> case ((Rr >= 19) andalso (Rr =< 25)) of
                                true -> (maps:is_key(Rr, CsCopyM) orelse maps:is_key(Rr, RenM));
                                false -> true
                            end
                        end
                    end,
                    case (not al_truthy(BrOk)) of
                        true -> nil;
                        false ->
                            BrRw = xa_be_a64_sw_subst_r6(BrIns, CsCopyM, RenM, -1),
                            Tstub = case (al_nth(0, Teb) =:= exit2) of
                                true ->
                                    S2 = xa_be_a64_sw_build_flat_steps(al_nth(1, Teb), CsCopyM, RenM, Def1617, nil),
                                    F2 = xa_be_a64_sw_build_direct_stub(al_nth(2, Teb), CsCopyM, RenM, 0, Def1617),
                                    case ((S2 =:= nil orelse S2 =:= []) orelse (F2 =:= nil orelse F2 =:= [])) of
                                        true -> nil;
                                        false -> [exit2, S2, F2]
                                    end;
                                false -> xa_be_a64_sw_build_direct_stub(Teb, CsCopyM, RenM, 0, Def1617)
                            end,
                            case (Tstub =:= nil orelse Tstub =:= []) of
                                true -> nil;
                                false ->
                                    xa_be_a64_sw_build_steps(
                                        al_cdr(Steps),
                                        CsCopyM,
                                        RenM,
                                        Def1617,
                                        al_cons([al_nth(1, Sb), BrRw, Tstub], Acc)
                                    )
                            end
                    end
            end
    end.

%% Materialize a frameless exit stub (flat list, `'split`, `'exit2`, or `'inv-split`) under `(cs-copy-m, ren-m, forbid-wm, restore-movs, def1617)`.
xa_be_a64_sw_build_stub_r6(Eb, CsCopyM, RenM, ForbidWm, RestoreMovs, Def1617) ->
    Kind = al_nth(0, Eb),
    case (Kind =:= split) of
        true -> ChkBody = al_nth(1, Eb),
        BrIns = al_nth(2, Eb),
        Lfrm = al_nth(3, Eb),
        InnerEb = al_nth(4, Eb),
        Sb1 = xa_be_a64_sw_subst_body_r6(ChkBody, CsCopyM, RenM, 0, ForbidWm, Def1617, nil),
        case (not al_truthy(al_nth(0, Sb1))) of
            true -> nil;
            false ->
                ChkRw = al_nth(1, Sb1),
                W1 = al_nth(2, Sb1),
                D1617 = al_nth(3, Sb1),
                Rm1 = al_nth(4, Sb1),
                Bi = xa_be_a64_sw_br_info(BrIns),
                Rr = al_nth(1, Bi),
                BrOk = case (Rr < 0) of
                    true -> true;
                    false -> case al_truthy(xa_be_a64_sw_br_raw1617_p(Rr, D1617)) of
                        true -> nil;
                        false -> case ((Rr >= 19) andalso (Rr =< 25)) of
                            true -> ((maps:is_key(Rr, CsCopyM) orelse maps:is_key(Rr, Rm1)) andalso
                                ((W1 band al_wrap((1 bsl (xa_be_a64_sw_map_src(Rr, CsCopyM, Rm1) band 63)))) =:= 0));
                            false -> true
                        end
                    end
                end,
                case (not al_truthy(BrOk)) of
                    true -> nil;
                    false ->
                        BrRw = xa_be_a64_sw_subst_r6(BrIns, CsCopyM, Rm1, -1),
                        Istub = xa_be_a64_sw_build_direct_stub(InnerEb, CsCopyM, Rm1, W1, D1617),
                        case (Istub =:= nil orelse Istub =:= []) of
                            true -> nil;
                            false -> [split, ChkRw, BrRw, Lfrm, Istub, RestoreMovs]
                        end
                end
        end;
        false -> case (Kind =:= exit2) of
            true -> Sts = xa_be_a64_sw_build_flat_steps(al_nth(1, Eb), CsCopyM, RenM, Def1617, nil),
            Ft = xa_be_a64_sw_build_direct_stub(al_nth(2, Eb), CsCopyM, RenM, 0, Def1617),
            case ((Sts =:= nil orelse Sts =:= []) orelse (Ft =:= nil orelse Ft =:= [])) of
                true -> nil;
                false -> [exit2, Sts, Ft]
            end;
            false -> case (Kind =:= 'inv-split') of
                true -> Sts_1 = xa_be_a64_sw_build_steps(al_nth(2, Eb), CsCopyM, RenM, Def1617, nil),
                case (Sts_1 =:= nil orelse Sts_1 =:= []) of
                    true -> nil;
                    false -> ['inv-split', al_nth(1, Eb), Sts_1, RestoreMovs]
                end;
                false -> xa_be_a64_sw_build_direct_stub(Eb, CsCopyM, RenM, 0, Def1617)
            end
        end
    end.

%% Materialize a frameless exit stub (compatibility wrapper without rename map).
xa_be_a64_sw_build_stub(Eb, CsCopyM, ForbidWm, SunkMovs, Def1617) ->
    xa_be_a64_sw_build_stub_r6(Eb, CsCopyM, nil, ForbidWm, lists:reverse(SunkMovs), Def1617).

%% Strictly single-block proof that scratch `r` (`x16`/`x17`) is overwritten before being read in `xs` (never crosses labels/branches).
xa_be_a64_sw_scratch_dead_p(Xs, R, Fuel) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false -> Ins = al_car(Xs),
        Op = al_car(Ins),
        case al_truthy(xa_be_a64_peep_kills_gpr_p(Ins, R)) of
            true -> true;
            false -> case (Op =:= ret) of
                true -> true;
                false -> case ((Op =:= lbl) orelse
                    (Op =:= b) orelse
                    (Op =:= 'b-far') orelse
                    (Op =:= bcond) orelse
                    (Op =:= 'bcond-far') orelse
                    (Op =:= cbz) orelse
                    (Op =:= cbnz) orelse
                    (Op =:= tbz) orelse
                    (Op =:= tbnz) orelse
                    (Op =:= br) orelse
                    (Op =:= bl) orelse
                    (Op =:= blr)) of
                    true -> nil;
                    false -> case al_truthy(xa_be_a64_peep_not_reads_gpr_p(Ins, R)) of
                        true -> xa_be_a64_sw_scratch_dead_p(al_cdr(Xs), R, al_wrap((Fuel - 1)));
                        false -> nil
                    end
                end
            end
        end
    end.

%% Scan the entry prefix of `rest` for the longest hoistable cut with at least one `'ret`/`'tail`/`'split`/`'exit2`/`'inv-split`
%% exit, supporting guaranteed-dead scratch temp renaming (`x10..x15, x8`), up to 2 framed-target prefix branches,
%% and crossing at most one cold-branch join `(lbl L_join)` after `nfr >= 1` (keeping `(lbl L_join)` intact in framed body).
%% `st` is `(vec full-rest clean-m allow-fr x16-ok x17-ok pro-len)`.
xa_be_a64_sw_scan_prefix_r6(Xs, St, CsCopyM, RenM, SunkMovs, ForbidWm, Written, Dirty1617, Def1617, Nfr, JoinLbl, JoinRev, PfxAcc, HasReal, Best) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Best;
        false ->
            FullRest = al_at(St, 0),
            CleanM = al_at(St, 1),
            AllowFr = al_at(St, 2),
            X16Ok = al_at(St, 3),
            X17Ok = al_at(St, 4),
            ProLen = al_at(St, 5),
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            Op = al_car(Ins),
            Bi = xa_be_a64_sw_br_info(Ins),
            Jrev1 = case (JoinLbl =:= nil orelse JoinLbl =:= []) of
                true -> nil;
                false -> al_cons(Ins, JoinRev)
            end,
            case (((Nfr >= 1) orelse (al_truthy(AllowFr) andalso (ProLen >= 6))) andalso
                (JoinLbl =:= nil orelse JoinLbl =:= []) andalso
                (Op =:= lbl) andalso
                al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(1, Ins)))) of
                true -> xa_be_a64_sw_scan_prefix_r6(
                    R1,
                    St,
                    CsCopyM,
                    RenM,
                    SunkMovs,
                    ForbidWm,
                    Written,
                    Dirty1617,
                    Def1617,
                    Nfr,
                    al_nth(1, Ins),
                    [Ins],
                    PfxAcc,
                    HasReal,
                    Best
                );
                false -> case (not (Bi =:= nil orelse Bi =:= [])) of
                    true -> Rr = al_nth(1, Bi),
                    Tgt = al_nth(2, Bi),
                    Eb = maps:get(Tgt, CleanM, nil),
                    RrOk = ((not al_truthy(xa_be_a64_sw_br_raw1617_p(Rr, Def1617))) andalso
                        ((Rr < 19) orelse (Rr > 25) orelse maps:is_key(Rr, CsCopyM) orelse maps:is_key(Rr, RenM))),
                    RenMovs = case (al_len(RenM) =:= 0) of
                        true -> nil;
                        false -> xa_be_a64_sw_ren_restores(maps:keys(RenM), RenM, nil)
                    end,
                    Restores = xa_append_fast(lists:reverse(SunkMovs), RenMovs),
                    case (not al_truthy(RrOk)) of
                        true -> Best;
                        false -> case ((not (Eb =:= nil orelse Eb =:= [])) andalso
                            ((ProLen >= 6) orelse ((Nfr =:= 0) andalso (al_len(RenM) =:= 0)))) of
                            true -> Stub = xa_be_a64_sw_build_stub_r6(Eb, CsCopyM, RenM, ForbidWm, Restores, Def1617),
                            case (Stub =:= nil orelse Stub =:= []) of
                                true -> Best;
                                false ->
                                    BrRw = xa_be_a64_sw_subst_r6(Ins, CsCopyM, RenM, -1),
                                    Pfx1 = al_cons(['sw-br', BrRw, Tgt, Stub], PfxAcc),
                                    Hr1 = case HasReal of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            (not (al_nth(0, Eb) =:= trap))
                                    end,
                                    Ok1617 = case (((Dirty1617 band 1) =:= 0) orelse
                                        al_truthy(xa_be_a64_sw_scratch_dead_p(R1, 16, 10)) orelse
                                        al_truthy(xa_be_a64_peep_x16_dead_tail_p(R1, X16Ok, 12))) of
                                        true ->
                                            case ((Dirty1617 band 2) =:= 0) of
                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                _ ->
                                                    xa_be_a64_sw_scratch_dead_p(R1, 17, 10)
                                            end;
                                        false -> nil
                                    end,
                                    Nbest = case (al_truthy(Hr1) andalso
                                        al_truthy(Ok1617) andalso
                                        ((JoinLbl =:= nil orelse JoinLbl =:= []) orelse (Nfr >= 1) orelse (xa_list_len(Jrev1) =< 12))) of
                                        true ->
                                            [
                                                Pfx1,
                                                Restores,
                                                R1,
                                                JoinLbl,
                                                case (JoinLbl =:= nil orelse JoinLbl =:= []) of
                                                    true -> nil;
                                                    false -> lists:reverse(Jrev1)
                                                end
                                            ];
                                        false -> Best
                                    end,
                                    xa_be_a64_sw_scan_prefix_r6(
                                        R1,
                                        St,
                                        CsCopyM,
                                        RenM,
                                        SunkMovs,
                                        ForbidWm,
                                        Written,
                                        Dirty1617,
                                        Def1617,
                                        Nfr,
                                        JoinLbl,
                                        Jrev1,
                                        Pfx1,
                                        Hr1,
                                        Nbest
                                    )
                            end;
                            false -> case (al_truthy(AllowFr) andalso
                                (ProLen >= 6) andalso
                                (Nfr < 2) andalso
                                al_truthy(xa_be_a64_peep_local_lbl_p(Tgt)) andalso
                                (al_truthy(X16Ok) orelse al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(FullRest, Tgt, 16))) andalso
                                (al_truthy(X17Ok) orelse al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(FullRest, Tgt, 17)))) of
                                true -> BrRw_1 = xa_be_a64_sw_subst_r6(Ins, CsCopyM, RenM, -1),
                                Pfx1_1 = al_cons(['sw-br', BrRw_1, Tgt, [framed, Tgt, Restores]], PfxAcc),
                                xa_be_a64_sw_scan_prefix_r6(
                                    R1,
                                    St,
                                    CsCopyM,
                                    RenM,
                                    SunkMovs,
                                    ForbidWm,
                                    Written,
                                    Dirty1617,
                                    Def1617,
                                    al_wrap((Nfr + 1)),
                                    JoinLbl,
                                    Jrev1,
                                    Pfx1_1,
                                    HasReal,
                                    Best
                                );
                                false -> Best
                            end
                        end
                    end;
                    false -> case ((Nfr =:= 0) andalso
                        (JoinLbl =:= nil orelse JoinLbl =:= []) andalso
                        (Op =:= 'mov-rr') andalso
                        (al_nth(1, Ins) >= 19) andalso
                        (al_nth(1, Ins) =< 25) andalso
                        (al_nth(2, Ins) >= 0) andalso
                        (al_nth(2, Ins) =< 7) andalso
                        (not maps:is_key(al_nth(1, Ins), CsCopyM)) andalso
                        (not maps:is_key(al_nth(1, Ins), RenM)) andalso
                        (not maps:is_key(al_nth(2, Ins), RenM)) andalso
                        ((Written band al_wrap((1 bsl (al_nth(2, Ins) band 63)))) =:= 0)) of
                        true -> xa_be_a64_sw_scan_prefix_r6(
                            R1,
                            St,
                            al_put(CsCopyM, al_nth(1, Ins), al_nth(2, Ins)),
                            RenM,
                            al_cons(Ins, SunkMovs),
                            (ForbidWm bor al_wrap((1 bsl (al_nth(2, Ins) band 63)))),
                            Written,
                            Dirty1617,
                            Def1617,
                            Nfr,
                            JoinLbl,
                            Jrev1,
                            PfxAcc,
                            HasReal,
                            Best
                        );
                        false -> Pi = xa_be_a64_sw_pure_info(Ins),
                        case ((Pi =:= nil orelse Pi =:= []) orelse
                            al_truthy(xa_be_a64_sw_raw1617_p(al_car(Pi), Def1617)) orelse
                            (not ((al_car(Pi) band (64768 band (536870911 bxor Written))) =:= 0)) orelse
                            (not al_truthy(xa_be_a64_sw_cs_reads_ok_r6(al_car(Pi), CsCopyM, RenM, 19)))) of
                            true -> Best;
                            false ->
                                Rm = al_car(Pi),
                                Wm = al_cdr(Pi),
                                case ((Wm band ForbidWm) =:= 0) of
                                    true -> Rw = xa_be_a64_sw_subst_r6(Ins, CsCopyM, RenM, -1),
                                    Rm1 = xa_be_a64_sw_ren_del_dst(Ins, Wm, RenM),
                                    D16 = case (not ((Wm band 65536) =:= 0)) of
                                        true -> 1;
                                        false -> 0
                                    end,
                                    D17 = case (not ((Wm band 131072) =:= 0)) of
                                        true -> 2;
                                        false -> 0
                                    end,
                                    Nd = (Dirty1617 bor (D16 bor D17)),
                                    Def1617n = xa_be_a64_sw_next_d1617(Def1617, Rm, Wm),
                                    xa_be_a64_sw_scan_prefix_r6(
                                        R1,
                                        St,
                                        CsCopyM,
                                        Rm1,
                                        SunkMovs,
                                        ForbidWm,
                                        (Written bor Wm),
                                        Nd,
                                        Def1617n,
                                        Nfr,
                                        JoinLbl,
                                        Jrev1,
                                        case (Rw =:= drop) of
                                            true -> PfxAcc;
                                            false -> al_cons(Rw, PfxAcc)
                                        end,
                                        HasReal,
                                        Best
                                    );
                                    false -> case ((ProLen >= 6) andalso
                                        (not (Op =:= movk)) andalso
                                        (not (Op =:= 'ldp-off')) andalso
                                        al_truthy(begin
                                            D = al_nth(1, Ins),
                                            ((((D >= 0) andalso (D =< 7)) orelse ((D >= 19) andalso (D =< 25))) andalso
                                                (not maps:is_key(D, CsCopyM)))
                                        end)) of
                                        true -> D_1 = al_nth(1, Ins),
                                        Tr = case maps:is_key(D_1, RenM) of
                                            true -> maps:get(D_1, RenM, nil);
                                            false -> xa_be_a64_sw_pick_ren([10, 11, 12, 13, 14, 15, 8], (Written bor ForbidWm))
                                        end,
                                        case (Tr < 0) of
                                            true -> Best;
                                            false ->
                                                Rw_1 = xa_be_a64_sw_subst_r6(Ins, CsCopyM, RenM, Tr),
                                                Tbit = al_wrap((1 bsl (Tr band 63))),
                                                xa_be_a64_sw_scan_prefix_r6(
                                                    R1,
                                                    St,
                                                    CsCopyM,
                                                    al_put(RenM, D_1, Tr),
                                                    SunkMovs,
                                                    (ForbidWm bor Tbit),
                                                    (Written bor Tbit),
                                                    Dirty1617,
                                                    Def1617,
                                                    Nfr,
                                                    JoinLbl,
                                                    Jrev1,
                                                    case (Rw_1 =:= drop) of
                                                        true -> PfxAcc;
                                                        false -> al_cons(Rw_1, PfxAcc)
                                                    end,
                                                    HasReal,
                                                    Best
                                                )
                                        end;
                                        false -> Best
                                    end
                                end
                        end
                    end
                end
            end
    end.

%% Emit flat guard-branch steps `(list chk-rw br-rw direct-stub)` for an `'exit2` block (strictly tail-recursive).
xa_be_a64_sw_emit_flat_steps(Steps, Cmod, BodyAcc, StubsAcc) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> [BodyAcc, StubsAcc, Cmod];
        false ->
            St = al_car(Steps),
            Lp = xa_cmod_label(".Lsw_", Cmod),
            Tlbl = al_car(Lp),
            Sa1 = xa_rev_prepend(al_nth(2, St), al_cons([lbl, Tlbl], StubsAcc)),
            xa_be_a64_sw_emit_flat_steps(
                al_cdr(Steps),
                al_cdr(Lp),
                al_cons(xa_be_a64_sw_retarget_br(al_nth(1, St), Tlbl), xa_rev_prepend(al_nth(0, St), BodyAcc)),
                Sa1
            )
    end.

%% Emit guard-branch steps `(list chk-rw br-rw target-stub)` for `'exit2` / `'inv-split` with stub deduplication.
xa_be_a64_sw_emit_steps(Steps, Pro, Cmod, SeenM, BodyAcc, StubsAcc) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> [BodyAcc, StubsAcc, Cmod];
        false ->
            St = al_car(Steps),
            Chk = al_nth(0, St),
            BrIns = al_nth(1, St),
            Tstub = al_nth(2, St),
            case maps:is_key(Tstub, SeenM) of
                true ->
                    xa_be_a64_sw_emit_steps(
                        al_cdr(Steps),
                        Pro,
                        Cmod,
                        SeenM,
                        al_cons(xa_be_a64_sw_retarget_br(BrIns, maps:get(Tstub, SeenM, nil)), xa_rev_prepend(Chk, BodyAcc)),
                        StubsAcc
                    );
                false ->
                    Lp = xa_cmod_label(".Lsw_", Cmod),
                    Tlbl = al_car(Lp),
                    Cmod1 = al_cdr(Lp),
                    Seen1 = al_put(SeenM, Tstub, Tlbl),
                    case ((is_list(Tstub) andalso Tstub =/= []) andalso (al_car(Tstub) =:= exit2)) of
                        true ->
                            Sub = xa_be_a64_sw_emit_flat_steps(al_nth(1, Tstub), Cmod1, [[lbl, Tlbl]], StubsAcc),
                            St1 = xa_rev_prepend(al_nth(2, Tstub), al_nth(0, Sub)),
                            Sa1 = xa_append_fast(St1, al_nth(1, Sub)),
                            xa_be_a64_sw_emit_steps(
                                al_cdr(Steps),
                                Pro,
                                al_nth(2, Sub),
                                Seen1,
                                al_cons(xa_be_a64_sw_retarget_br(BrIns, Tlbl), xa_rev_prepend(Chk, BodyAcc)),
                                Sa1
                            );
                        false ->
                            Sa1_1 = xa_rev_prepend(Tstub, al_cons([lbl, Tlbl], StubsAcc)),
                            xa_be_a64_sw_emit_steps(
                                al_cdr(Steps),
                                Pro,
                                Cmod1,
                                Seen1,
                                al_cons(xa_be_a64_sw_retarget_br(BrIns, Tlbl), xa_rev_prepend(Chk, BodyAcc)),
                                Sa1_1
                            )
                    end
            end
    end.

%% Replace the branch target label in a conditional branch instruction (`bcond`/`cbz`/`cbnz`/`tbz`/`tbnz`).
xa_be_a64_sw_retarget_br(BrIns, NewLbl) ->
    case al_car(BrIns) of
        AlCase_1 when AlCase_1 =:= bcond; AlCase_1 =:= cbz; AlCase_1 =:= cbnz -> [al_car(BrIns), al_nth(1, BrIns), NewLbl];
        AlCase_2 when AlCase_2 =:= tbz; AlCase_2 =:= tbnz -> [al_car(BrIns), al_nth(1, BrIns), al_nth(2, BrIns), NewLbl];
        _ -> BrIns
    end.

%% Return the 128-bit half vector type for a 32-byte vector type `(vec E 2*N)`, or nil for any other type.
% local
xa_be_a64_w256_half_ty(Ty) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso (al_car(Ty) =:= vec)) of
        true ->
            Vi = xa_be_a64_vec_info(Ty),
            N = al_nth(1, Vi),
            case ((al_nth(3, Vi) =:= 32) andalso (N >= 2) andalso ((N band 1) =:= 0)) of
                true -> [vec, al_nth(0, Vi), (N bsr 1)];
                false -> nil
            end;
        false -> nil
    end.

%% True when `op` is a binary vector opcode legalized lane-wise by splitting into two 128-bit NEON ops.
% local
xa_be_a64_w256_bin_p(Op) ->
    ((Op =:= "v.add") orelse
        (Op =:= "v.sub") orelse
        (Op =:= "v.mul") orelse
        (Op =:= "v.div") orelse
        (Op =:= "v.xor") orelse
        (Op =:= "v.or") orelse
        (Op =:= "v.and") orelse
        (Op =:= "v.min") orelse
        (Op =:= "v.max")).

%% True when no block parameter in `ps` carries a vector type wider than 16 bytes.
% local
xa_be_a64_w256_params_ok_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_a64_v_wide_ty_p(al_nth(1, al_car(Ps)))) of
            true -> nil;
            false -> xa_be_a64_w256_params_ok_p(al_cdr(Ps))
        end
    end.

%% True when all operands `ops` (flattened through `blk-ref` and `sw-arm`) are non-wide (`<= 16B` type).
% local
xa_be_a64_w256_ops_narrow_p(Ops, Valtbl) ->
    case (not (is_list(Ops) andalso Ops =/= [])) of
        true -> true;
        false ->
            Op = al_car(Ops),
            Tag = case (is_list(Op) andalso Op =/= []) of
                true -> xa_air_v_op_tag(Op);
                false -> nil
            end,
            case ((Tag =:= 'imm-type') andalso al_truthy(xa_be_a64_v_wide_ty_p(xa_air_v_op_arg1(Op)))) of
                true -> nil;
                false -> case ((Tag =:= var) andalso al_truthy(xa_be_a64_v_wide_ty_p(xa_air_v_op_type(Op, Valtbl)))) of
                    true -> nil;
                    false -> case (Tag =:= 'blk-ref') of
                        true -> xa_be_a64_w256_ops_narrow_p((al_nth(2, Op) ++ al_cdr(Ops)), Valtbl);
                        false -> case (Tag =:= 'sw-arm') of
                            true -> xa_be_a64_w256_ops_narrow_p(al_cons(al_nth(2, Op), al_cdr(Ops)), Valtbl);
                            false -> xa_be_a64_w256_ops_narrow_p(al_cdr(Ops), Valtbl)
                        end
                    end
                end
            end
    end.

%% True when operand `op` is a variable whose declared type in `valtbl` equals `ty`.
% local
xa_be_a64_w256_var_ty_p(Op, Ty, Valtbl) ->
    case (is_list(Op) andalso Op =/= []) of
        true ->
            case (xa_air_v_op_tag(Op) =:= var) of
                true ->
                    xa_air_type_eq_p(xa_air_v_op_type(Op, Valtbl), Ty);
                false -> nil
            end;
        false -> nil
    end.

%% True when instruction `ins` either uses no wide vector or is a legalizable 32-byte vector instruction.
% local
xa_be_a64_w256_inst_ok_p(Ins, Valtbl) ->
    Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
    Ds = xa_air_inst_dsts(Ins),
    Args = xa_air_inst_args(Ins),
    D0 = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
        true -> al_car(Ds);
        false -> nil
    end,
    Dty = case (D0 =:= nil orelse D0 =:= []) of
        true -> nil;
        false -> xa_air_v_dst_type(D0)
    end,
    HasW = case xa_be_a64_v_wide_ty_p(Dty) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_be_a64_v_wide_ops_p(Args, Valtbl)
    end,
    case (Op =:= "v.zeroupper") of
        true -> ((Ds =:= nil orelse Ds =:= []) andalso (Args =:= nil orelse Args =:= []));
        false -> case (not al_truthy(HasW)) of
            true -> true;
            false -> case (Op =:= "v.broadcast") of
                true -> Hty = xa_be_a64_w256_half_ty(Dty),
                HasT = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                Rem = case al_truthy(HasT) of
                    true -> al_cdr(Args);
                    false -> Args
                end,
                ((not (Hty =:= nil orelse Hty =:= [])) andalso
                    (xa_list_len(Rem) =:= 1) andalso
                    (not al_truthy(xa_be_a64_v_wide_ops_p(Rem, Valtbl))));
                false -> case (Op =:= "v.load") of
                    true -> Hty_1 = xa_be_a64_w256_half_ty(Dty),
                    HasT_1 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                    Rem_1 = case al_truthy(HasT_1) of
                        true -> al_cdr(Args);
                        false -> Args
                    end,
                    ((not (Hty_1 =:= nil orelse Hty_1 =:= [])) andalso
                        (xa_list_len(Rem_1) =:= 2) andalso
                        (not al_truthy(xa_be_a64_v_wide_ops_p(Rem_1, Valtbl))));
                    false -> case (Op =:= "v.store") of
                        true -> HasT_2 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                        Rem_2 = case al_truthy(HasT_2) of
                            true -> al_cdr(Args);
                            false -> Args
                        end,
                        Vty = case al_truthy(HasT_2) of
                            true -> xa_air_v_op_arg1(al_car(Args));
                            false -> case (xa_list_len(Rem_2) >= 3) of
                                true -> xa_air_v_op_type(al_nth(2, Rem_2), Valtbl);
                                false -> nil
                            end
                        end,
                        case (Ds =:= nil orelse Ds =:= []) of
                            true ->
                                case (not al_null(xa_be_a64_w256_half_ty(Vty))) of
                                    true ->
                                        case (xa_list_len(Rem_2) =:= 3) of
                                            true ->
                                                case al_truthy(xa_be_a64_w256_var_ty_p(al_nth(2, Rem_2), Vty, Valtbl)) of
                                                    true ->
                                                        (not al_truthy(xa_be_a64_v_wide_ops_p([al_nth(0, Rem_2), al_nth(1, Rem_2)], Valtbl)));
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case (Op =:= "v.sqrt") of
                            true -> case (not al_null(xa_be_a64_w256_half_ty(Dty))) of
                                true ->
                                    case (xa_list_len(Args) =:= 1) of
                                        true ->
                                            xa_be_a64_w256_var_ty_p(al_nth(0, Args), Dty, Valtbl);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                            false -> case al_truthy(xa_be_a64_w256_bin_p(Op)) of
                                true -> case (not al_null(xa_be_a64_w256_half_ty(Dty))) of
                                    true ->
                                        case (xa_list_len(Args) =:= 2) of
                                            true ->
                                                case al_truthy(xa_be_a64_w256_var_ty_p(al_nth(0, Args), Dty, Valtbl)) of
                                                    true ->
                                                        xa_be_a64_w256_var_ty_p(al_nth(1, Args), Dty, Valtbl);
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                                false -> case (Op =:= "v.fma") of
                                    true -> case (not al_null(xa_be_a64_w256_half_ty(Dty))) of
                                        true ->
                                            case (xa_list_len(Args) =:= 3) of
                                                true ->
                                                    case al_truthy(xa_be_a64_w256_var_ty_p(al_nth(0, Args), Dty, Valtbl)) of
                                                        true ->
                                                            case al_truthy(xa_be_a64_w256_var_ty_p(al_nth(1, Args), Dty, Valtbl)) of
                                                                true ->
                                                                    xa_be_a64_w256_var_ty_p(al_nth(2, Args), Dty, Valtbl);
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
                            end
                        end
                    end
                end
            end
        end
    end.

%% Validate instructions `insts[i..n)` of one block for 256->2x128 legalization.
% local
% -spec xa_be_a64_w256_insts_ok_p(any(), integer(), integer(), any()) -> any().
xa_be_a64_w256_insts_ok_p(Insts, I, N, Valtbl) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(xa_be_a64_w256_inst_ok_p(al_at(Insts, I), Valtbl)) of
            true -> xa_be_a64_w256_insts_ok_p(Insts, al_wrap((I + 1)), N, Valtbl);
            false -> nil
        end
    end.

%% Validate all blocks `blocks[b..nb)` have narrow params/terminators and only legalizable 32-byte vector ops.
% local
% -spec xa_be_a64_w256_blks_ok_p(any(), integer(), integer(), any()) -> any().
xa_be_a64_w256_blks_ok_p(Blocks, B, Nb, Valtbl) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            case (al_truthy(xa_be_a64_w256_params_ok_p(xa_air_blk_params(Blk))) andalso
                al_truthy(xa_be_a64_w256_insts_ok_p(Insts, 0, al_len(Insts), Valtbl)) andalso
                ((Term =:= nil orelse Term =:= []) orelse
                    al_truthy(xa_be_a64_w256_ops_narrow_p(xa_air_term_args(Term), Valtbl)))) of
                true -> xa_be_a64_w256_blks_ok_p(Blocks, al_wrap((B + 1)), Nb, Valtbl);
                false -> nil
            end
    end.

%% Return the upper-bound operand `lim` of the last `l.le` comparison in vector header `blk`, or nil.
% local
% -spec xa_be_a64_w256_hdr_lim(any(), integer(), integer(), any()) -> any().
xa_be_a64_w256_hdr_lim(Insts, I, N, Found) ->
    case (I >= N) of
        true -> Found;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            xa_be_a64_w256_hdr_lim(
                Insts,
                al_wrap((I + 1)),
                N,
                case ((Op =:= "l.le") andalso (xa_list_len(Args) =:= 2)) of
                    true -> al_nth(1, Args);
                    false -> Found
                end
            )
    end.

%% True when two parameter lists have the exact same length and element-wise types.
% local
xa_be_a64_w256_ptys_eq_p(P1, P2) ->
    case ((P1 =:= nil orelse P1 =:= []) andalso (P2 =:= nil orelse P2 =:= [])) of
        true -> true;
        false -> case ((P1 =:= nil orelse P1 =:= []) orelse (P2 =:= nil orelse P2 =:= [])) of
            true -> nil;
            false -> case al_truthy(xa_air_type_eq_p(al_nth(1, al_car(P1)), al_nth(1, al_car(P2)))) of
                true -> xa_be_a64_w256_ptys_eq_p(al_cdr(P1), al_cdr(P2));
                false -> nil
            end
        end
    end.

%% True when `vz` holds at most one `v.zeroupper` instruction and no other instruction.
% local
xa_be_a64_w256_vz_insts_p(Insts) ->
    N = al_len(Insts),
    ((N =:= 0) orelse
        ((N =:= 1) andalso (xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Insts, 0))) =:= "v.zeroupper"))).

%% Extract the single target `(name . args)` of a `jump` terminator, or nil.
% local
xa_be_a64_w256_jmp_ref(Blk) ->
    Term = xa_air_blk_term(Blk),
    Args = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    case ((not (Term =:= nil orelse Term =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "jump") andalso
        (xa_list_len(Args) =:= 1) andalso
        al_truthy(xa_air_opt_loop_ref_p(al_car(Args)))) of
        true -> al_cons(al_nth(1, al_car(Args)), al_nth(2, al_car(Args)));
        false -> nil
    end.

%% True when `h2i`'s predecessors in `preds-m` are strictly `b` and at most `h2`'s single loop body `b2i`.
% local
% -spec xa_be_a64_w256_h2_preds_ok_p(integer(), integer(), any(), any(), any()) -> any().
xa_be_a64_w256_h2_preds_ok_p(H2i, B, Blocks, Blkidx, PredsM) ->
    H2 = al_at(Blocks, H2i),
    T2 = xa_air_blk_term(H2),
    A2 = case (T2 =:= nil orelse T2 =:= []) of
        true -> nil;
        false -> xa_air_term_args(T2)
    end,
    B2i = case ((not (T2 =:= nil orelse T2 =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(T2)) =:= "br") andalso
        (xa_list_len(A2) =:= 3) andalso
        al_truthy(xa_air_opt_loop_ref_p(al_nth(1, A2)))) of
        true -> maps:get(al_nth(1, al_nth(1, A2)), Blkidx, nil);
        false -> nil
    end,
    Ps = maps:get(H2i, PredsM, nil),
    ((Ps =:= [B]) orelse (is_number(B2i) andalso ((Ps =:= [B, B2i]) orelse (Ps =:= [B2i, B])))).

%% Position index of operand `op` in header-parameter variable list `vars`, or -1 when absent.
% local
% -spec xa_be_a64_w256_var_idx(any(), any(), integer()) -> any().
xa_be_a64_w256_var_idx(Op, Vars, K) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> -1;
        false -> case (Op =:= al_car(Vars)) of
            true -> K;
            false -> xa_be_a64_w256_var_idx(Op, al_cdr(Vars), al_wrap((K + 1)))
        end
    end.

%% True when exit argument lists `as4` and `as2` pass the same header-parameter slots (position-by-position)
%% or the same outside invariant operands to their shared remainder block.
% local
xa_be_a64_w256_exits_match_p(As4, As2, H4vs, H2vs) ->
    case ((As4 =:= nil orelse As4 =:= []) andalso (As2 =:= nil orelse As2 =:= [])) of
        true -> true;
        false -> case ((As4 =:= nil orelse As4 =:= []) orelse (As2 =:= nil orelse As2 =:= [])) of
            true -> nil;
            false -> P4 = xa_be_a64_w256_var_idx(al_car(As4), H4vs, 0),
            P2 = xa_be_a64_w256_var_idx(al_car(As2), H2vs, 0),
            case al_truthy(case ((P4 >= 0) orelse (P2 >= 0)) of
                true -> (P4 =:= P2);
                false -> (al_car(As4) =:= al_car(As2))
            end) of
                true -> xa_be_a64_w256_exits_match_p(al_cdr(As4), al_cdr(As2), H4vs, H2vs);
                false -> nil
            end
        end
    end.

%% Build renaming map `old-param-name -> (var new-param-name)` across parallel parameter lists `ps1` and `ps2`.
% local
xa_be_a64_w256_param_vren(Ps1, Ps2, M) ->
    case ((Ps1 =:= nil orelse Ps1 =:= []) orelse (Ps2 =:= nil orelse Ps2 =:= [])) of
        true -> M;
        false ->
            xa_be_a64_w256_param_vren(
                al_cdr(Ps1),
                al_cdr(Ps2),
                al_put(M, xa_air_v_param_name(al_car(Ps1)), [var, xa_air_v_param_name(al_car(Ps2))])
            )
    end.

%% True when `h4`'s parameter facts cover `h2`'s parameter facts (modulo `h2 -> h4` parameter renaming).
% local
xa_be_a64_w256_pfacts_ok_p(P4s, P2s, Vren) ->
    case ((P4s =:= nil orelse P4s =:= []) andalso (P2s =:= nil orelse P2s =:= [])) of
        true -> true;
        false -> case ((P4s =:= nil orelse P4s =:= []) orelse (P2s =:= nil orelse P2s =:= [])) of
            true -> nil;
            false -> F4 = xa_air_v_param_facts(al_car(P4s)),
            F2 = xa_air_opt_bw_ren_facts(xa_air_v_param_facts(al_car(P2s)), Vren, nil),
            case al_truthy(xa_air_opt_licm_facts_sub_p(F2, F4)) of
                true -> xa_be_a64_w256_pfacts_ok_p(al_cdr(P4s), al_cdr(P2s), Vren);
                false -> nil
            end
        end
    end.

%% Remove `"lv-avx2"` from block attribute list `attrs`, preserving any other attributes.
% local
xa_be_a64_w256_drop_avx2_attr(Attrs, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Attrs) =:= "lv-avx2") of
            true -> xa_be_a64_w256_drop_avx2_attr(al_cdr(Attrs), Acc);
            false -> xa_be_a64_w256_drop_avx2_attr(al_cdr(Attrs), al_cons(al_car(Attrs), Acc))
        end
    end.

%% Validate one `lv-avx2` select block `b` (either preheader-based `p4`/`p2` or CFG-threaded directly to `h4`/`h2`):
%% returns `(list b ent4 p2i h2i vzi h0nm hv h4vars mode)` (`mode`: `'direct`, `'pre2`, or `'hdr2`) or nil.
% local
% -spec xa_be_a64_w256_one_sel(integer(), any(), any(), any()) -> any().
xa_be_a64_w256_one_sel(B, Blocks, Blkidx, PredsM) ->
    Blk = al_at(Blocks, B),
    Term = xa_air_blk_term(Blk),
    Targs = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    Ok0 = case (not (Term =:= nil orelse Term =:= [])) of
        true ->
            case (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "br") of
                true ->
                    case (xa_list_len(Targs) =:= 3) of
                        true ->
                            case al_truthy(xa_air_opt_loop_ref_p(al_nth(1, Targs))) of
                                true ->
                                    xa_air_opt_loop_ref_p(al_nth(2, Targs));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    T1i = case al_truthy(Ok0) of
        true -> maps:get(al_nth(1, al_nth(1, Targs)), Blkidx, nil);
        false -> nil
    end,
    T2i = case al_truthy(Ok0) of
        true -> maps:get(al_nth(1, al_nth(2, Targs)), Blkidx, nil);
        false -> nil
    end,
    case (not (is_number(T1i) andalso is_number(T2i) andalso (not (T1i =:= T2i)))) of
        true -> nil;
        false ->
            A1 = al_nth(2, al_nth(1, Targs)),
            A2 = al_nth(2, al_nth(2, Targs)),
            B1 = al_at(Blocks, T1i),
            B2 = al_at(Blocks, T2i),
            PreP = ((A1 =:= nil orelse A1 =:= []) andalso
                (A2 =:= nil orelse A2 =:= []) andalso
                al_null(xa_air_blk_params(B1)) andalso
                al_null(xa_air_blk_params(B2)) andalso
                (maps:get(T2i, PredsM, nil) =:= [B])),
            J4 = case al_truthy(PreP) of
                true -> xa_be_a64_w256_jmp_ref(B1);
                false -> nil
            end,
            J2 = case al_truthy(PreP) of
                true -> xa_be_a64_w256_jmp_ref(B2);
                false -> nil
            end,
            ThrP = case (not al_truthy(PreP)) of
                true ->
                    case al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(B1), "loop-header")) of
                        true ->
                            case al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(B2), "loop-header")) of
                                true ->
                                    xa_be_a64_w256_h2_preds_ok_p(T2i, B, Blocks, Blkidx, PredsM);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            H4i = case (not (J4 =:= nil orelse J4 =:= [])) of
                true -> maps:get(al_car(J4), Blkidx, nil);
                false -> case al_truthy(ThrP) of
                    true -> T1i;
                    false -> nil
                end
            end,
            H2i = case (not (J2 =:= nil orelse J2 =:= [])) of
                true -> maps:get(al_car(J2), Blkidx, nil);
                false -> case al_truthy(ThrP) of
                    true -> T2i;
                    false -> nil
                end
            end,
            E4 = case (not (J4 =:= nil orelse J4 =:= [])) of
                true -> al_cdr(J4);
                false -> case al_truthy(ThrP) of
                    true -> A1;
                    false -> nil
                end
            end,
            E2 = case (not (J2 =:= nil orelse J2 =:= [])) of
                true -> al_cdr(J2);
                false -> case al_truthy(ThrP) of
                    true -> A2;
                    false -> nil
                end
            end,
            H4 = case (is_number(H4i) andalso is_number(H2i) andalso (not (H4i =:= H2i))) of
                true -> al_at(Blocks, H4i);
                false -> nil
            end,
            H2 = case (H4 =:= nil orelse H4 =:= []) of
                true -> nil;
                false -> al_at(Blocks, H2i)
            end,
            Ht = case (H4 =:= nil orelse H4 =:= []) of
                true -> nil;
                false -> xa_air_blk_term(H4)
            end,
            Ha = case (Ht =:= nil orelse Ht =:= []) of
                true -> nil;
                false -> xa_air_term_args(Ht)
            end,
            Ht2 = case (H2 =:= nil orelse H2 =:= []) of
                true -> nil;
                false -> xa_air_blk_term(H2)
            end,
            Ha2 = case (Ht2 =:= nil orelse Ht2 =:= []) of
                true -> nil;
                false -> xa_air_term_args(Ht2)
            end,
            Ex2 = case ((not (Ht2 =:= nil orelse Ht2 =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_term_op(Ht2)) =:= "br") andalso
                (xa_list_len(Ha2) =:= 3) andalso
                al_truthy(xa_air_opt_loop_ref_p(al_nth(2, Ha2)))) of
                true -> al_nth(2, Ha2);
                false -> nil
            end,
            Vzi = case ((not (Ht =:= nil orelse Ht =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_term_op(Ht)) =:= "br") andalso
                (xa_list_len(Ha) =:= 3) andalso
                al_truthy(xa_air_opt_loop_ref_p(al_nth(2, Ha))) andalso
                al_null(al_nth(2, al_nth(2, Ha)))) of
                true -> maps:get(al_nth(1, al_nth(2, Ha)), Blkidx, nil);
                false -> nil
            end,
            Vz = case (is_number(Vzi) andalso (maps:get(Vzi, PredsM, nil) =:= [H4i])) of
                true -> al_at(Blocks, Vzi);
                false -> nil
            end,
            Jvz = case ((not (Vz =:= nil orelse Vz =:= [])) andalso
                al_null(xa_air_blk_params(Vz)) andalso
                al_truthy(xa_be_a64_w256_vz_insts_p(xa_air_blk_insts(Vz)))) of
                true -> xa_be_a64_w256_jmp_ref(Vz);
                false -> nil
            end,
            case ((H2 =:= nil orelse H2 =:= []) orelse (Jvz =:= nil orelse Jvz =:= [])) of
                true -> nil;
                false ->
                    Lim4 = xa_be_a64_w256_hdr_lim(xa_air_blk_insts(H4), 0, al_len(xa_air_blk_insts(H4)), nil),
                    Lim2 = xa_be_a64_w256_hdr_lim(xa_air_blk_insts(H2), 0, al_len(xa_air_blk_insts(H2)), nil),
                    SameLim = ((not (Lim4 =:= nil orelse Lim4 =:= [])) andalso (Lim4 =:= Lim2)),
                    H4ps = xa_air_blk_params(H4),
                    H2ps = xa_air_blk_params(H2),
                    H4vs = xa_air_opt_loop_param_vars(H4ps, nil),
                    H2vs = xa_air_opt_loop_param_vars(H2ps, nil),
                    ExOk = case (not (Ex2 =:= nil orelse Ex2 =:= [])) of
                        true ->
                            case (al_car(Jvz) =:= al_nth(1, Ex2)) of
                                true ->
                                    xa_be_a64_w256_exits_match_p(al_cdr(Jvz), al_nth(2, Ex2), H4vs, H2vs);
                                false -> nil
                            end;
                        false -> nil
                    end,
                    ChainOk = case al_truthy(ExOk) of
                        true ->
                            case (E4 =:= E2) of
                                true ->
                                    case al_truthy(xa_be_a64_w256_ptys_eq_p(H4ps, H2ps)) of
                                        true ->
                                            xa_be_a64_w256_pfacts_ok_p(H4ps, H2ps, xa_be_a64_w256_param_vren(H2ps, H4ps, #{}));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Ent4 = al_nth(1, Targs),
                    case al_truthy(SameLim) of
                        true -> [
                            B,
                            Ent4,
                            case al_truthy(PreP) of
                                true -> T2i;
                                false -> -1
                            end,
                            H2i,
                            Vzi,
                            al_car(Jvz),
                            al_cdr(Jvz),
                            H4vs,
                            direct
                        ];
                        false -> case al_truthy(ChainOk) of
                            true -> [
                                B,
                                Ent4,
                                case al_truthy(PreP) of
                                    true -> T2i;
                                    false -> -1
                                end,
                                H2i,
                                Vzi,
                                al_car(Jvz),
                                al_cdr(Jvz),
                                H4vs,
                                case al_truthy(PreP) of
                                    true -> pre2;
                                    false -> hdr2
                                end
                            ];
                            false -> nil
                        end
                    end
            end
    end.

%% Collect validated `lv-avx2` select plans across `blocks[b..nb)`, returning `'bad` on any malformed select.
% local
% -spec xa_be_a64_w256_sels(any(), any(), any(), integer(), integer(), any()) -> any().
xa_be_a64_w256_sels(Blocks, Blkidx, PredsM, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_at(Blocks, B)), "lv-avx2")) of
            true -> S = xa_be_a64_w256_one_sel(B, Blocks, Blkidx, PredsM),
            case (S =:= nil orelse S =:= []) of
                true -> bad;
                false -> xa_be_a64_w256_sels(Blocks, Blkidx, PredsM, al_wrap((B + 1)), Nb, al_cons(S, Acc))
            end;
            false -> xa_be_a64_w256_sels(Blocks, Blkidx, PredsM, al_wrap((B + 1)), Nb, Acc)
        end
    end.

%% Apply the CFG updates for each validated select plan into `bmap` (id -> blk), returning `(bmap . taken)`.
% local
xa_be_a64_w256_apply_cfg(Sels, Blocks, Valtbl, Bmap, Taken) ->
    case (Sels =:= nil orelse Sels =:= []) of
        true -> al_cons(Bmap, Taken);
        false ->
            S = al_car(Sels),
            B = al_nth(0, S),
            Ent4 = al_nth(1, S),
            P2i = al_nth(2, S),
            H2i = al_nth(3, S),
            Vzi = al_nth(4, S),
            H0nm = al_nth(5, S),
            Hv = al_nth(6, S),
            H4vs = al_nth(7, S),
            Mode = al_nth(8, S),
            Sblk = al_at(Blocks, B),
            H2blk = al_at(Blocks, H2i),
            H2nm = xa_air_blk_name(H2blk),
            Vzblk = al_at(Blocks, Vzi),
            Nsblk = xa_air_mk_blk(
                xa_air_blk_id(Sblk),
                xa_air_blk_name(Sblk),
                xa_air_blk_params(Sblk),
                xa_air_blk_insts(Sblk),
                xa_air_opt_loop_jump(Ent4),
                xa_be_a64_w256_drop_avx2_attr(xa_air_blk_attrs(Sblk), nil)
            ),
            Vref = case (Mode =:= pre2) of
                true -> ['blk-ref', xa_air_blk_name(al_at(Blocks, P2i)), H4vs];
                false -> case (Mode =:= hdr2) of
                    true -> ['blk-ref', H2nm, H4vs];
                    false -> ['blk-ref', H0nm, Hv]
                end
            end,
            Nvz = xa_air_mk_blk(
                xa_air_blk_id(Vzblk),
                xa_air_blk_name(Vzblk),
                nil,
                al_vec([]),
                xa_air_opt_loop_jump(Vref),
                xa_air_blk_attrs(Vzblk)
            ),
            Bm1 = al_put(al_put(Bmap, B, Nsblk), Vzi, Nvz),
            case (not (Mode =:= pre2)) of
                true -> xa_be_a64_w256_apply_cfg(al_cdr(Sels), Blocks, Valtbl, Bm1, Taken);
                false ->
                    P2blk = al_at(Blocks, P2i),
                    H2ps = xa_air_blk_params(H2blk),
                    Rn = xa_be_a64_w256_fresh_params(H2ps, Valtbl, Taken, nil),
                    P2ps = al_car(Rn),
                    P2vs = xa_air_opt_loop_param_vars(P2ps, nil),
                    Np2 = xa_air_mk_blk(
                        xa_air_blk_id(P2blk),
                        xa_air_blk_name(P2blk),
                        P2ps,
                        xa_air_blk_insts(P2blk),
                        xa_air_opt_loop_jump(['blk-ref', H2nm, P2vs]),
                        xa_air_blk_attrs(P2blk)
                    ),
                    xa_be_a64_w256_apply_cfg(al_cdr(Sels), Blocks, Valtbl, al_put(Bm1, P2i, Np2), al_cdr(Rn))
            end
    end.

%% Allocate fresh parameter names matching parameter list `ps`, renaming intra-list `len-of` facts: returns `(new-params . taken)`.
% local
xa_be_a64_w256_fresh_params(Ps, Valtbl, Taken, Acc) ->
    R = xa_be_a64_w256_fresh_names(Ps, Valtbl, Taken, #{}, nil),
    Vren = al_nth(0, R),
    Rps = xa_air_opt_bw_ren_defs(Ps, Vren, nil),
    al_cons(Rps, al_nth(1, R)).

%% Allocate one fresh `a64w_p_*` name per param in `ps`, populating `vren` (`old -> (var new)`): returns `(vren taken)`.
% local
xa_be_a64_w256_fresh_names(Ps, Valtbl, Taken, Vren, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [Vren, Taken];
        false ->
            P = al_car(Ps),
            Nm = xa_air_opt_licm_fresh("a64w_p", "_", 0, Valtbl, Taken),
            xa_be_a64_w256_fresh_names(
                al_cdr(Ps),
                Valtbl,
                al_put(Taken, Nm, true),
                al_put(Vren, xa_air_v_param_name(P), [var, Nm]),
                al_cons(Nm, Acc)
            )
    end.

%% Emit or reuse `off + 16` for a paired 128-bit load/store: returns `(list off2 insts-rev offm taken)`.
% local
xa_be_a64_w256_off16(Off, Valtbl, InstsRev, Offm, Taken) ->
    case ((is_list(Off) andalso Off =/= []) andalso (xa_air_v_op_tag(Off) =:= 'imm-i')) of
        true -> [['imm-i', al_wrap((xa_air_v_op_arg1(Off) + 16))], InstsRev, Offm, Taken];
        false -> case maps:is_key(al_str(Off), Offm) of
            true -> [maps:get(al_str(Off), Offm, nil), InstsRev, Offm, Taken];
            false -> Nm = xa_air_opt_licm_fresh("a64w_o", "_", 0, Valtbl, Taken),
            Op = [var, Nm],
            Ins = xa_air_mk_inst([[Nm, "i64"]], "l.add", [Off, ['imm-i', 16]], nil, nil, nil),
            [Op, al_cons(Ins, InstsRev), al_put(Offm, al_str(Off), Op), al_put(Taken, Nm, true)]
        end
    end.

%% Lookup wide variable pair `(lo . hi)` in `wmap` for operand `op`, or nil if missing.
% local
xa_be_a64_w256_get(Op, Wmap) ->
    case ((is_list(Op) andalso Op =/= []) andalso
        (xa_air_v_op_tag(Op) =:= var) andalso
        maps:is_key(xa_air_v_op_arg1(Op), Wmap)) of
        true -> maps:get(xa_air_v_op_arg1(Op), Wmap, nil);
        false -> nil
    end.

%% Split one instruction `ins` into 128-bit NEON equivalents: returns `(list insts-rev wmap offm taken)` or nil.
% local
xa_be_a64_w256_split_one(Ins, Valtbl, InstsRev, Wmap, Offm, Taken) ->
    Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
    Ds = xa_air_inst_dsts(Ins),
    Args = xa_air_inst_args(Ins),
    D0 = case (is_list(Ds) andalso Ds =/= []) of
        true -> al_car(Ds);
        false -> nil
    end,
    Dnm = case (D0 =:= nil orelse D0 =:= []) of
        true -> "";
        false -> xa_air_v_dst_name(D0)
    end,
    Dty = case (D0 =:= nil orelse D0 =:= []) of
        true -> nil;
        false -> xa_air_v_dst_type(D0)
    end,
    HasW = case xa_be_a64_v_wide_ty_p(Dty) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_be_a64_v_wide_ops_p(Args, Valtbl)
    end,
    case (Op =:= "v.zeroupper") of
        true -> [InstsRev, Wmap, Offm, Taken];
        false -> case (not al_truthy(HasW)) of
            true -> [al_cons(Ins, InstsRev), Wmap, Offm, Taken];
            false -> case (Op =:= "v.broadcast") of
                true -> Hty = xa_be_a64_w256_half_ty(Dty),
                HasT = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                Src = case al_truthy(HasT) of
                    true -> al_nth(1, Args);
                    false -> al_car(Args)
                end,
                N0 = xa_air_opt_licm_fresh("a64w_b", "_", 0, Valtbl, Taken),
                I0 = xa_air_mk_inst([[N0, Hty]], "v.broadcast", [['imm-type', Hty], Src], nil, nil, nil),
                V0 = [var, N0],
                [al_cons(I0, InstsRev), al_put(Wmap, Dnm, al_cons(V0, V0)), Offm, al_put(Taken, N0, true)];
                false -> case (Op =:= "v.load") of
                    true -> Hty_1 = xa_be_a64_w256_half_ty(Dty),
                    HasT_1 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                    Rem = case al_truthy(HasT_1) of
                        true -> al_cdr(Args);
                        false -> Args
                    end,
                    Base = al_nth(0, Rem),
                    Off = al_nth(1, Rem),
                    O16 = xa_be_a64_w256_off16(Off, Valtbl, InstsRev, Offm, Taken),
                    N0_1 = xa_air_opt_licm_fresh("a64w_l", "_", 0, Valtbl, al_nth(3, O16)),
                    T1 = al_put(al_nth(3, O16), N0_1, true),
                    N1 = xa_air_opt_licm_fresh("a64w_h", "_", 0, Valtbl, T1),
                    I0_1 = xa_air_mk_inst([[N0_1, Hty_1]], "v.load", [['imm-type', Hty_1], Base, Off], nil, nil, nil),
                    I1 = xa_air_mk_inst([[N1, Hty_1]], "v.load", [['imm-type', Hty_1], Base, al_nth(0, O16)], nil, nil, nil),
                    [
                        [I1 | al_cons(I0_1, al_nth(1, O16))],
                        al_put(Wmap, Dnm, [[var, N0_1] | [var, N1]]),
                        al_nth(2, O16),
                        al_put(T1, N1, true)
                    ];
                    false -> case (Op =:= "v.store") of
                        true -> HasT_2 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                        Rem_1 = case al_truthy(HasT_2) of
                            true -> al_cdr(Args);
                            false -> Args
                        end,
                        Vty = case al_truthy(HasT_2) of
                            true -> xa_air_v_op_arg1(al_car(Args));
                            false -> xa_air_v_op_type(al_nth(2, Rem_1), Valtbl)
                        end,
                        Hty_2 = xa_be_a64_w256_half_ty(Vty),
                        Vh = xa_be_a64_w256_get(al_nth(2, Rem_1), Wmap),
                        case (Vh =:= nil orelse Vh =:= []) of
                            true -> nil;
                            false ->
                                Base_1 = al_nth(0, Rem_1),
                                Off_1 = al_nth(1, Rem_1),
                                O16_1 = xa_be_a64_w256_off16(Off_1, Valtbl, InstsRev, Offm, Taken),
                                I0_2 = xa_air_mk_inst(nil, "v.store", [['imm-type', Hty_2], Base_1, Off_1, al_car(Vh)], nil, nil, nil),
                                I1_1 = xa_air_mk_inst(
                                    nil,
                                    "v.store",
                                    [['imm-type', Hty_2], Base_1, al_nth(0, O16_1), al_cdr(Vh)],
                                    nil,
                                    nil,
                                    nil
                                ),
                                [[I1_1 | al_cons(I0_2, al_nth(1, O16_1))], Wmap, al_nth(2, O16_1), al_nth(3, O16_1)]
                        end;
                        false -> xa_be_a64_w256_split_alu(Op, Dnm, Dty, Args, Valtbl, InstsRev, Wmap, Offm, Taken)
                    end
                end
            end
        end
    end.

%% Split a wide unary (`v.sqrt`), binary (`v.add`..`v.max`), or ternary (`v.fma`) op into two 128-bit NEON ops.
% local
xa_be_a64_w256_split_alu(Op, Dnm, Dty, Args, Valtbl, InstsRev, Wmap, Offm, Taken) ->
    Hty = xa_be_a64_w256_half_ty(Dty),
    A = xa_be_a64_w256_get(al_nth(0, Args), Wmap),
    B = case (xa_list_len(Args) >= 2) of
        true -> xa_be_a64_w256_get(al_nth(1, Args), Wmap);
        false -> nil
    end,
    C = case (xa_list_len(Args) >= 3) of
        true -> xa_be_a64_w256_get(al_nth(2, Args), Wmap);
        false -> nil
    end,
    Ok = case (Op =:= "v.sqrt") of
        true -> (not (A =:= nil orelse A =:= []));
        false -> case (Op =:= "v.fma") of
            true -> ((not (A =:= nil orelse A =:= [])) andalso
                (not (B =:= nil orelse B =:= [])) andalso
                (not (C =:= nil orelse C =:= [])));
            false -> ((not (A =:= nil orelse A =:= [])) andalso (not (B =:= nil orelse B =:= [])))
        end
    end,
    case ((Hty =:= nil orelse Hty =:= []) orelse (not al_truthy(Ok))) of
        true -> nil;
        false ->
            N0 = xa_air_opt_licm_fresh("a64w_l", "_", 0, Valtbl, Taken),
            T1 = al_put(Taken, N0, true),
            N1 = xa_air_opt_licm_fresh("a64w_h", "_", 0, Valtbl, T1),
            A0 = case (Op =:= "v.sqrt") of
                true -> [al_car(A)];
                false -> case (Op =:= "v.fma") of
                    true -> [al_car(A), al_car(B), al_car(C)];
                    false -> [al_car(A), al_car(B)]
                end
            end,
            A1 = case (Op =:= "v.sqrt") of
                true -> [al_cdr(A)];
                false -> case (Op =:= "v.fma") of
                    true -> [al_cdr(A), al_cdr(B), al_cdr(C)];
                    false -> [al_cdr(A), al_cdr(B)]
                end
            end,
            I0 = xa_air_mk_inst([[N0, Hty]], Op, A0, nil, nil, nil),
            I1 = xa_air_mk_inst([[N1, Hty]], Op, A1, nil, nil, nil),
            [
                [I1 | al_cons(I0, InstsRev)],
                al_put(Wmap, Dnm, [[var, N0] | [var, N1]]),
                Offm,
                al_put(T1, N1, true)
            ]
    end.

%% Split instructions `insts[i..n)` of one block: returns `(list new-insts-vec wmap taken)` or nil.
% local
% -spec xa_be_a64_w256_split_insts(any(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_be_a64_w256_split_insts(Insts, I, N, Valtbl, Acc, Wmap, Offm, Taken) ->
    case (I >= N) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), Wmap, Taken];
        false ->
            R = xa_be_a64_w256_split_one(al_at(Insts, I), Valtbl, Acc, Wmap, Offm, Taken),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false ->
                    xa_be_a64_w256_split_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Valtbl,
                        al_nth(0, R),
                        al_nth(1, R),
                        al_nth(2, R),
                        al_nth(3, R)
                    )
            end
    end.

%% Walk RPO block ids `rpo`, splitting all 256-bit instructions in each block into `bmap`: returns `bmap` or nil.
% local
xa_be_a64_w256_walk_rpo(Rpo, Blocks, Valtbl, Bmap, Wmap, Taken) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Bmap;
        false ->
            Bid = al_car(Rpo),
            Blk = case maps:is_key(Bid, Bmap) of
                true -> maps:get(Bid, Bmap, nil);
                false -> al_at(Blocks, Bid)
            end,
            Insts = xa_air_blk_insts(Blk),
            Sr = xa_be_a64_w256_split_insts(Insts, 0, al_len(Insts), Valtbl, nil, Wmap, #{}, Taken),
            case (Sr =:= nil orelse Sr =:= []) of
                true -> nil;
                false ->
                    Nb = xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        al_nth(0, Sr),
                        xa_air_blk_term(Blk),
                        xa_air_blk_attrs(Blk)
                    ),
                    xa_be_a64_w256_walk_rpo(
                        al_cdr(Rpo),
                        Blocks,
                        Valtbl,
                        al_put(Bmap, Bid, Nb),
                        al_nth(1, Sr),
                        al_nth(2, Sr)
                    )
            end
    end.

%% Materialize updated blocks `0..nb-1` from `bmap` (falling back to original `blocks`) as a list.
% local
% -spec xa_be_a64_w256_out_blks(any(), any(), integer(), integer(), any()) -> any().
xa_be_a64_w256_out_blks(Blocks, Bmap, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_a64_w256_out_blks(
                Blocks,
                Bmap,
                al_wrap((B + 1)),
                Nb,
                al_cons(case maps:is_key(B, Bmap) of
                    true -> maps:get(B, Bmap, nil);
                    false -> al_at(Blocks, B)
                end, Acc)
            )
    end.

%% True when any block in `blocks[b..nb)` still defines or uses a vector type wider than 16 bytes.
% local
% -spec xa_be_a64_w256_any_wide_p(any(), integer(), integer(), any()) -> any().
xa_be_a64_w256_any_wide_p(Blocks, B, Nb, Valtbl) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            case ((not al_truthy(xa_be_a64_w256_params_ok_p(xa_air_blk_params(Blk)))) orelse
                al_truthy(xa_be_a64_w256_insts_any_wide_p(Insts, 0, al_len(Insts), Valtbl))) of
                true -> true;
                false -> xa_be_a64_w256_any_wide_p(Blocks, al_wrap((B + 1)), Nb, Valtbl)
            end
    end.

%% True when any instruction in `insts[i..n)` still defines or uses a vector type wider than 16 bytes.
% local
% -spec xa_be_a64_w256_insts_any_wide_p(any(), integer(), integer(), any()) -> any().
xa_be_a64_w256_insts_any_wide_p(Insts, I, N, Valtbl) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            Dty = case (is_list(Ds) andalso Ds =/= []) of
                true -> xa_air_v_dst_type(al_car(Ds));
                false -> nil
            end,
            case (al_truthy(xa_be_a64_v_wide_ty_p(Dty)) orelse
                al_truthy(xa_be_a64_v_wide_ops_p(xa_air_inst_args(Ins), Valtbl))) of
                true -> true;
                false -> xa_be_a64_w256_insts_any_wide_p(Insts, al_wrap((I + 1)), N, Valtbl)
            end
    end.

%% Legalize dual-width `lv-avx2` 256-bit vector arms in `fn` into unconditional 2x128-bit NEON loops (chaining to the
%% 128-bit tail arm when `lim4 < lim2`), or fall back to `xa-air-opt-lv-avx2-strip-fn` on any unsupported shape.
xa_be_a64_neon_w256_fn(Fn) ->
    case (not al_truthy(xa_air_opt_lv_avx2_p(Fn))) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Blkidx = xa_air_fn_blkidx(Fn),
            Valtbl = xa_air_fn_valtbl(Fn),
            Pri = case (Blkidx =:= nil orelse Blkidx =:= []) of
                true -> nil;
                false -> xa_air_opt_blks_pri(Blocks, Blkidx)
            end,
            Sels = case ((not (Pri =:= nil orelse Pri =:= [])) andalso
                al_truthy(xa_be_a64_w256_blks_ok_p(Blocks, 0, Nb, Valtbl))) of
                true -> xa_be_a64_w256_sels(Blocks, Blkidx, al_nth(0, Pri), 0, Nb, nil);
                false -> bad
            end,
            case ((Sels =:= bad) orelse (Sels =:= nil orelse Sels =:= [])) of
                true -> xa_air_opt_lv_avx2_strip_fn(Fn);
                false ->
                    Rw = xa_air_opt_lv_avx2_names(Blocks, 0, Nb, #{}),
                    Cfg = xa_be_a64_w256_apply_cfg(Sels, Blocks, Valtbl, #{}, #{}),
                    Bm2 = xa_be_a64_w256_walk_rpo(al_nth(1, Pri), Blocks, Valtbl, al_car(Cfg), #{}, al_cdr(Cfg)),
                    case (Bm2 =:= nil orelse Bm2 =:= []) of
                        true -> xa_air_opt_lv_avx2_strip_fn(Fn);
                        false ->
                            F1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, xa_air_list_to_vec(xa_be_a64_w256_out_blks(Blocks, Bm2, 0, Nb, nil)))),
                            B1 = xa_air_fn_blocks(F1),
                            N1 = al_len(B1),
                            F2 = xa_air_opt_rebuild_fn(
                                F1,
                                xa_air_list_to_vec(xa_air_opt_loop_dce_blks(B1, 0, N1, Rw, xa_air_pwf_uses(B1, 0, N1, #{}), nil))
                            ),
                            B2 = xa_air_fn_blocks(F2),
                            case (al_truthy(xa_air_opt_loop_attr_any_p(B2, 0, al_len(B2), "lv-avx2")) orelse
                                al_truthy(xa_be_a64_w256_any_wide_p(B2, 0, al_len(B2), xa_air_fn_valtbl(F2)))) of
                                true -> xa_air_opt_lv_avx2_strip_fn(Fn);
                                false -> F2
                            end
                    end
            end
    end.

%% True when `ty` is `(vec f32 4)`.
% local
xa_be_a64_fq_vf32_p(Ty) ->
    ((is_list(Ty) andalso Ty =/= []) andalso
        (al_car(Ty) =:= vec) andalso
        (al_str(al_nth(1, Ty)) =:= "f32") andalso
        (al_nth(2, Ty) =:= 4)).

%% True when `op` is a scalar `f32` producer whose result cannot be an unquieted sNaN.
% local
xa_be_a64_fq_sf32_quiet_p(Op) ->
    ((Op =:= "l.cvt.f32.f64") orelse
        (Op =:= "l.fadd") orelse
        (Op =:= "l.fsub") orelse
        (Op =:= "l.fmul") orelse
        (Op =:= "l.fdiv") orelse
        (Op =:= "l.fsqrt") orelse
        (Op =:= "l.ffloor") orelse
        (Op =:= "l.fceil") orelse
        (Op =:= "l.ftrunc") orelse
        (Op =:= "l.fma")).

%% True when `op` is a `(vec f32 4)` op whose result cannot hold an unquieted sNaN.
% local
xa_be_a64_fq_vf32_quiet_p(Op) ->
    ((Op =:= "v.add") orelse
        (Op =:= "v.sub") orelse
        (Op =:= "v.mul") orelse
        (Op =:= "v.div") orelse
        (Op =:= "v.sqrt") orelse
        (Op =:= "v.fma")).

%% True when `op` is a `(vec f32 4)` binary op whose 2nd operand must be quieted for ARMv8 sNaN-priority parity.
% local
xa_be_a64_fq_bin_p(Op) ->
    ((Op =:= "v.add") orelse
        (Op =:= "v.sub") orelse
        (Op =:= "v.mul") orelse
        (Op =:= "v.div") orelse
        (Op =:= "v.min") orelse
        (Op =:= "v.max")).

%% Scan `insts[i..n)` collecting quiet scalar `f32` names in `sqm` and quiet `(vec f32 4)` names in `vqm`.
% local
% -spec xa_be_a64_fq_scan_insts(any(), integer(), integer(), any(), any()) -> any().
xa_be_a64_fq_scan_insts(Insts, I, N, Sqm, Vqm) ->
    case (I >= N) of
        true -> al_cons(Sqm, Vqm);
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            D0 = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> al_car(Ds);
                false -> nil
            end,
            Op = case (D0 =:= nil orelse D0 =:= []) of
                true -> "";
                false -> xa_air_opt_licm_opstr(xa_air_inst_op(Ins))
            end,
            Dnm = case (D0 =:= nil orelse D0 =:= []) of
                true -> "";
                false -> al_nth(0, D0)
            end,
            Dty = case (D0 =:= nil orelse D0 =:= []) of
                true -> nil;
                false -> xa_air_v_dst_type(D0)
            end,
            Args = xa_air_inst_args(Ins),
            S1 = case ((Dty =:= "f32") andalso al_truthy(xa_be_a64_fq_sf32_quiet_p(Op))) of
                true -> al_put(Sqm, Dnm, true);
                false -> Sqm
            end,
            V1 = case (not al_truthy(xa_be_a64_fq_vf32_p(Dty))) of
                true -> Vqm;
                false -> case al_truthy(xa_be_a64_fq_vf32_quiet_p(Op)) of
                    true -> al_put(Vqm, Dnm, true);
                    false -> case ((Op =:= "v.broadcast") andalso (is_list(Args) andalso Args =/= [])) of
                        true -> Src = case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type') of
                            true -> al_nth(1, Args);
                            false -> al_car(Args)
                        end,
                        case ((is_list(Src) andalso Src =/= []) andalso
                            ((xa_air_v_op_tag(Src) =:= 'imm-f') orelse
                                ((xa_air_v_op_tag(Src) =:= var) andalso maps:is_key(al_nth(1, Src), S1)))) of
                            true -> al_put(Vqm, Dnm, true);
                            false -> Vqm
                        end;
                        false -> Vqm
                    end
                end
            end,
            xa_be_a64_fq_scan_insts(Insts, al_wrap((I + 1)), N, S1, V1)
    end.

%% Scan all blocks `blocks[b..nb)` in order to build `(sqm . vqm)` of guaranteed-quiet `f32`/`(vec f32 4)` defs.
% local
% -spec xa_be_a64_fq_scan_blks(any(), integer(), integer(), any(), any()) -> any().
xa_be_a64_fq_scan_blks(Blocks, B, Nb, Sqm, Vqm) ->
    case (B >= Nb) of
        true -> Vqm;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            R = xa_be_a64_fq_scan_insts(Insts, 0, al_len(Insts), Sqm, Vqm),
            xa_be_a64_fq_scan_blks(Blocks, al_wrap((B + 1)), Nb, al_car(R), al_cdr(R))
    end.

%% True when operand `a` is already guaranteed quiet in `vqm`.
% local
xa_be_a64_fq_op_quiet_p(A, Vqm) ->
    ((is_list(A) andalso A =/= []) andalso
        (xa_air_v_op_tag(A) =:= var) andalso
        maps:is_key(al_nth(1, A), Vqm)).

%% True when any instruction in `insts[i..n)` needs an `f32` operand quieted under `vqm`.
% local
% -spec xa_be_a64_fq_need_insts_p(any(), integer(), integer(), any()) -> any().
xa_be_a64_fq_need_insts_p(Insts, I, N, Vqm) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            Dty = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_type(al_car(Ds));
                false -> nil
            end,
            Op = case al_truthy(xa_be_a64_fq_vf32_p(Dty)) of
                true -> xa_air_opt_licm_opstr(xa_air_inst_op(Ins));
                false -> ""
            end,
            Args = xa_air_inst_args(Ins),
            Hit = case case al_truthy(xa_be_a64_fq_bin_p(Op)) of
                true ->
                    ((xa_list_len(Args) =:= 2) andalso
                        (not al_truthy(xa_be_a64_fq_op_quiet_p(al_nth(1, Args), Vqm))));
                false -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((Op =:= "v.fma") andalso
                        (xa_list_len(Args) =:= 3) andalso
                        ((not al_truthy(xa_be_a64_fq_op_quiet_p(al_nth(1, Args), Vqm))) orelse
                            (not al_truthy(xa_be_a64_fq_op_quiet_p(al_nth(2, Args), Vqm)))))
            end,
            case al_truthy(Hit) of
                true -> true;
                false -> xa_be_a64_fq_need_insts_p(Insts, al_wrap((I + 1)), N, Vqm)
            end
    end.

%% Collect block ids in `blocks[b..nb)` that need `f32` operand quieting under `vqm`.
% local
% -spec xa_be_a64_fq_need_blks(any(), integer(), integer(), any(), any()) -> any().
xa_be_a64_fq_need_blks(Blocks, B, Nb, Vqm, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_be_a64_fq_need_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Vqm,
                case al_truthy(xa_be_a64_fq_need_insts_p(Insts, 0, al_len(Insts), Vqm)) of
                    true -> al_cons(B, Acc);
                    false -> Acc
                end
            )
    end.

%% Filter predecessor id `drop` out of predecessor list `ps`.
% local
% -spec xa_be_a64_fq_drop_pred(any(), integer(), any()) -> any().
xa_be_a64_fq_drop_pred(Ps, Drop, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Ps) =:= Drop) of
            true -> xa_be_a64_fq_drop_pred(al_cdr(Ps), Drop, Acc);
            false -> xa_be_a64_fq_drop_pred(al_cdr(Ps), Drop, al_cons(al_car(Ps), Acc))
        end
    end.

%% Dominating call-free preheader id for loop body `b`, or `b` itself when `b` has no unique outside preheader.
% local
% -spec xa_be_a64_fq_pre_id(integer(), any()) -> any().
xa_be_a64_fq_pre_id(B, PredsM) ->
    Ps = maps:get(B, PredsM, nil),
    case ((is_list(Ps) andalso Ps =/= []) andalso
        al_null(al_cdr(Ps)) andalso
        (not (al_car(Ps) =:= B)) andalso
        (not (al_car(Ps) =:= 0))) of
        true ->
            Out = xa_be_a64_fq_drop_pred(maps:get(al_car(Ps), PredsM, nil), B, nil),
            case ((is_list(Out) andalso Out =/= []) andalso
                al_null(al_cdr(Out)) andalso
                (not (al_car(Out) =:= B)) andalso
                (not (al_car(Out) =:= al_car(Ps)))) of
                true -> al_car(Out);
                false -> B
            end;
        false -> B
    end.

%% Build the 3 instructions materializing `(vec f32 4)` `-0.0f` broadcast: returns `(list var-op insts-list taken)`.
% local
xa_be_a64_fq_mk_nz(Valtbl, Taken) ->
    N0 = xa_air_opt_licm_fresh("fq_nz", "_", 0, Valtbl, Taken),
    T0 = al_put(Taken, N0, true),
    N1 = xa_air_opt_licm_fresh("fq_nf", "_", 0, Valtbl, T0),
    T1 = al_put(T0, N1, true),
    N2 = xa_air_opt_licm_fresh("fq_vnz", "_", 0, Valtbl, T1),
    T2 = al_put(T1, N2, true),
    Vty = [vec, "f32", 4],
    I0 = xa_air_mk_inst(
        [[N0, "f64"]],
        "l.bitcast",
        [['imm-type', "f64"], ['imm-i', -9223372036854775808]],
        nil,
        nil,
        nil
    ),
    I1 = xa_air_mk_inst([[N1, "f32"]], "l.cvt.f32.f64", [[var, N0]], nil, nil, nil),
    I2 = xa_air_mk_inst([[N2, Vty]], "v.broadcast", [['imm-type', Vty], [var, N1]], nil, nil, nil),
    [[var, N2], [I0, I1, I2], T2].

%% Quiet one `(vec f32 4)` operand `a` via `(v.add a vnz)` memoized in `bqm`: returns `(list opnd insts-rev bqm taken)`.
% local
xa_be_a64_fq_quiet_one(A, Vnz, Vqm, Valtbl, Acc, Bqm, Taken) ->
    case al_truthy(xa_be_a64_fq_op_quiet_p(A, Vqm)) of
        true -> [A, Acc, Bqm, Taken];
        false -> case ((is_list(A) andalso A =/= []) andalso
            (xa_air_v_op_tag(A) =:= var) andalso
            maps:is_key(al_nth(1, A), Bqm)) of
            true -> [maps:get(al_nth(1, A), Bqm, nil), Acc, Bqm, Taken];
            false -> Nm = xa_air_opt_licm_fresh("fq_v", "_", 0, Valtbl, Taken),
            Vo = [var, Nm],
            Ins = xa_air_mk_inst([[Nm, [vec, "f32", 4]]], "v.add", [A, Vnz], nil, nil, nil),
            Bqm1 = case ((is_list(A) andalso A =/= []) andalso (xa_air_v_op_tag(A) =:= var)) of
                true -> al_put(Bqm, al_nth(1, A), Vo);
                false -> Bqm
            end,
            [Vo, al_cons(Ins, Acc), Bqm1, al_put(Taken, Nm, true)]
        end
    end.

%% Rewrite instructions `insts[i..n)` of one block using `-0.0f` vector `vnz`: returns `(list new-insts-list taken)`.
% local
% -spec xa_be_a64_fq_rw_insts(any(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_be_a64_fq_rw_insts(Insts, I, N, Vnz, Vqm, Valtbl, Acc, Bqm, Taken) ->
    case (I >= N) of
        true -> [lists:reverse(Acc), Taken];
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            Dty = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_type(al_car(Ds));
                false -> nil
            end,
            Op = case al_truthy(xa_be_a64_fq_vf32_p(Dty)) of
                true -> xa_air_opt_licm_opstr(xa_air_inst_op(Ins));
                false -> ""
            end,
            Args = xa_air_inst_args(Ins),
            case (al_truthy(xa_be_a64_fq_bin_p(Op)) andalso
                (xa_list_len(Args) =:= 2) andalso
                (not al_truthy(xa_be_a64_fq_op_quiet_p(al_nth(1, Args), Vqm)))) of
                true -> Q1 = xa_be_a64_fq_quiet_one(al_nth(1, Args), Vnz, Vqm, Valtbl, Acc, Bqm, Taken),
                Ni = xa_air_mk_inst(
                    Ds,
                    Op,
                    [al_nth(0, Args), al_nth(0, Q1)],
                    xa_air_inst_facts(Ins),
                    xa_air_inst_src(Ins),
                    xa_air_inst_attrs(Ins)
                ),
                xa_be_a64_fq_rw_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    Vnz,
                    Vqm,
                    Valtbl,
                    al_cons(Ni, al_nth(1, Q1)),
                    al_nth(2, Q1),
                    al_nth(3, Q1)
                );
                false -> case ((Op =:= "v.fma") andalso
                    (xa_list_len(Args) =:= 3) andalso
                    ((not al_truthy(xa_be_a64_fq_op_quiet_p(al_nth(1, Args), Vqm))) orelse
                        (not al_truthy(xa_be_a64_fq_op_quiet_p(al_nth(2, Args), Vqm))))) of
                    true -> Q1_1 = xa_be_a64_fq_quiet_one(al_nth(1, Args), Vnz, Vqm, Valtbl, Acc, Bqm, Taken),
                    Q2 = xa_be_a64_fq_quiet_one(
                        al_nth(2, Args),
                        Vnz,
                        Vqm,
                        Valtbl,
                        al_nth(1, Q1_1),
                        al_nth(2, Q1_1),
                        al_nth(3, Q1_1)
                    ),
                    Ni_1 = xa_air_mk_inst(
                        Ds,
                        Op,
                        [al_nth(0, Args), al_nth(0, Q1_1), al_nth(0, Q2)],
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    ),
                    xa_be_a64_fq_rw_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Vnz,
                        Vqm,
                        Valtbl,
                        al_cons(Ni_1, al_nth(1, Q2)),
                        al_nth(2, Q2),
                        al_nth(3, Q2)
                    );
                    false -> xa_be_a64_fq_rw_insts(Insts, al_wrap((I + 1)), N, Vnz, Vqm, Valtbl, al_cons(Ins, Acc), Bqm, Taken)
                end
            end
    end.

%% Apply `f32` operand quieting across all needed block ids `bids`, hoisting `-0.0f` into preheaders when possible.
% local
xa_be_a64_fq_apply(Bids, Blocks, PredsM, Vqm, Valtbl, Bmap, Pnz, Taken) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Bmap;
        false ->
            Bid = al_car(Bids),
            Pid = xa_be_a64_fq_pre_id(Bid, PredsM),
            Have = maps:is_key(Pid, Pnz),
            Mk = case al_truthy(Have) of
                true -> nil;
                false -> xa_be_a64_fq_mk_nz(Valtbl, Taken)
            end,
            Vnz = case al_truthy(Have) of
                true -> maps:get(Pid, Pnz, nil);
                false -> al_nth(0, Mk)
            end,
            T1 = case al_truthy(Have) of
                true -> Taken;
                false -> al_nth(2, Mk)
            end,
            Pnz1 = case al_truthy(Have) of
                true -> Pnz;
                false -> al_put(Pnz, Pid, Vnz)
            end,
            Bm1 = case (al_truthy(Have) orelse (Pid =:= Bid)) of
                true -> Bmap;
                false ->
                    Pb = case maps:is_key(Pid, Bmap) of
                        true -> maps:get(Pid, Bmap, nil);
                        false -> al_at(Blocks, Pid)
                    end,
                    Pis = xa_air_opt_vec_to_rev_list(xa_air_blk_insts(Pb), 0, al_len(xa_air_blk_insts(Pb)), nil),
                    Npi = xa_air_list_to_vec((lists:reverse(Pis) ++ al_nth(1, Mk))),
                    al_put(Bmap, Pid, xa_air_mk_blk(
    xa_air_blk_id(Pb),
    xa_air_blk_name(Pb),
    xa_air_blk_params(Pb),
    Npi,
    xa_air_blk_term(Pb),
    xa_air_blk_attrs(Pb)
))
            end,
            Blk = case maps:is_key(Bid, Bm1) of
                true -> maps:get(Bid, Bm1, nil);
                false -> al_at(Blocks, Bid)
            end,
            Insts = xa_air_blk_insts(Blk),
            Rw = xa_be_a64_fq_rw_insts(Insts, 0, al_len(Insts), Vnz, Vqm, Valtbl, nil, #{}, T1),
            OutL = case ((not al_truthy(Have)) andalso (Pid =:= Bid)) of
                true -> (al_nth(1, Mk) ++ al_nth(0, Rw));
                false -> al_nth(0, Rw)
            end,
            Nb = xa_air_mk_blk(
                xa_air_blk_id(Blk),
                xa_air_blk_name(Blk),
                xa_air_blk_params(Blk),
                xa_air_list_to_vec(OutL),
                xa_air_blk_term(Blk),
                xa_air_blk_attrs(Blk)
            ),
            xa_be_a64_fq_apply(
                al_cdr(Bids),
                Blocks,
                PredsM,
                Vqm,
                Valtbl,
                al_put(Bm1, Bid, Nb),
                Pnz1,
                al_nth(1, Rw)
            )
    end.

%% AArch64-only pre-RA pass quieting non-quiet `(vec f32 4)` second/third operands (`v.add`/`v.sub`/`v.mul`/`v.min`/
%% `v.max`/`v.fma`) so `(qNaN, sNaN)` matches scalar widened `fcvt d, s` NaN priority bit-for-bit.
xa_be_a64_neon_f32_quiet_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Vqm = xa_be_a64_fq_scan_blks(Blocks, 0, Nb, #{}, #{}),
    Bids = xa_be_a64_fq_need_blks(Blocks, 0, Nb, Vqm, nil),
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Fn;
        false ->
            Blkidx = xa_air_fn_blkidx(Fn),
            Pri = case (Blkidx =:= nil orelse Blkidx =:= []) of
                true -> nil;
                false -> xa_air_opt_blks_pri(Blocks, Blkidx)
            end,
            PredsM = case (Pri =:= nil orelse Pri =:= []) of
                true -> #{};
                false -> al_nth(0, Pri)
            end,
            Bmap = xa_be_a64_fq_apply(Bids, Blocks, PredsM, Vqm, xa_air_fn_valtbl(Fn), #{}, #{}, #{}),
            xa_air_opt_rebuild_fn(Fn, xa_air_list_to_vec(xa_be_a64_w256_out_blks(Blocks, Bmap, 0, Nb, nil)))
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

