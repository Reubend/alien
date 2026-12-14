% [Alien pure view (erlang) | 229 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_r5_sub_blks/5, xa_air_r5_uc_blks/4, xa_air_r5ca_def_blks/4, xa_air_opt_r5_cast_addr_fn/1, xa_air_r5ua_param_alias_of/7, xa_air_r5ua_scan_rpo/7, xa_air_opt_r5_untag_affine_fn/1, xa_air_opt_r5_i32_range_fuse_fn/1, xa_air_opt_r5_stride_bce_fn/1, xa_air_opt_r5_unbox_bits_lh_fn/1, xa_air_opt_r5_unbox_affine_iv_fn/1, xa_air_opt_r5_sink_cold_use_fn/1, xa_air_opt_r6_vec_len_opt_fn_ex/2, xa_air_opt_r6_vec_len_opt_fn/1, xa_air_opt_r6_untag_shl_fn/1, xa_air_opt_r5_post_fn/1, xa_air_r6m_kind_fact/1, xa_air_r6_r3lp_add_mod8_hi/5, xa_air_r3lp_pvk_of/2, xa_air_r3lp_nn_edge/8, xa_air_r3lp_nn_add_ps/11, xa_air_r6_r3lp_l1_in_base_p/3, xa_air_r6_r3lp_collect_m8/4, xa_air_r6_r3lp_storex_off_ok/7, xa_air_r6_r3lp_sole_pred_ult/6, xa_air_r6_r3lp_add_const_param/11, xa_air_r6_r3lp_add_wg_ult/5, xa_air_r6_r3lp_add_const_ult/9, xa_air_r6_r3lp_add_key/2, xa_air_r6_r3lp_ult_min_len/3, xa_air_r7m_ref_fns/2, xa_air_r7m_ptw_wrappers/3, xa_air_r7m_dead_wrappers/4, xa_air_r6m_rounds_data/6, xa_air_r6m_rounds/5, xa_air_opt_nonuser_trap_p/2, xa_air_opt_lv_int_mm_sel/4]).

%% Transitive operand lookup in `sub-m` (prevents multi-hop chains to deleted SSA defs).
% local
% -spec xa_air_r5_resolve_sub(any(), any(), integer()) -> any().
xa_air_r5_resolve_sub(Op, SubM, Fuel) ->
    case ((Fuel =< 0) orelse (not (xa_air_v_op_tag(Op) =:= var))) of
        true -> Op;
        false ->
            V = xa_air_v_op_arg1(Op),
            case maps:is_key(V, SubM) of
                true -> xa_air_r5_resolve_sub(maps:get(V, SubM, nil), SubM, al_wrap((Fuel - 1)));
                false -> Op
            end
    end.

%% Apply `sub-m` across all instructions and terminators of `blocks`.
% -spec xa_air_r5_sub_blks(list(), integer(), integer(), any(), any()) -> any().
xa_air_r5_sub_blks(Blocks, B, Nb, SubM, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            Iv1 = xa_air_r2rl_sub_insts(xa_air_blk_insts(Blk), SubM),
            Tm1 = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false ->
                    xa_air_mk_term(
                        xa_air_term_op(Tm),
                        xa_air_opt_subst_ops(xa_air_term_args(Tm), SubM, nil),
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    )
            end,
            xa_air_r5_sub_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                SubM,
                al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), xa_air_blk_params(Blk), Iv1, Tm1, xa_air_blk_attrs(Blk)), Acc)
            )
    end.

% local
xa_air_r5ca_i32_op_p(O, I32vM) ->
    Tg = xa_air_v_op_tag(O),
    case (Tg =:= var) of
        true -> maps:is_key(xa_air_v_op_arg1(O), I32vM);
        false -> case (Tg =:= 'imm-i') of
            true -> K = xa_air_v_op_arg1(O),
            case al_truthy(xa_air_s3_fixnum_p(K)) of
                true ->
                    ((K >= -2147483648) andalso (K =< 2147483647));
                false -> nil
            end;
            false -> nil
        end
    end.

% local
xa_air_r5ca_i32fix_p(Fs) ->
    Rg = xa_air_opt_bw_range_fact(Fs),
    case al_truthy(xa_air_r5sb_has_fix_p(Fs)) of
        true ->
            case (not (Rg =:= nil orelse Rg =:= [])) of
                true ->
                    case al_truthy(xa_air_s3_fixnum_p(al_car(Rg))) of
                        true ->
                            case al_truthy(xa_air_s3_fixnum_p(al_cdr(Rg))) of
                                true ->
                                    ((al_car(Rg) >= -2147483648) andalso (al_cdr(Rg) =< 2147483647));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

% local
% -spec xa_air_r5ca_scan_iv(any(), list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ca_scan_iv(Vt, Iv, I, N, SxM, TrM, AcM, I32vM, Vb32M) ->
    case (I >= N) of
        true -> [SxM, TrM, AcM, I32vM, Vb32M];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case (D =:= nil orelse D =:= []) of
                true -> xa_air_r5ca_scan_iv(Vt, Iv, al_wrap((I + 1)), N, SxM, TrM, AcM, I32vM, Vb32M);
                false ->
                    IsSx = ((Op =:= "l.sext") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                        (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                        (al_str(xa_air_v_op_type(al_nth(1, As), Vt)) =:= "i32")),
                    Sx1 = case al_truthy(IsSx) of
                        true -> al_put(SxM, D, xa_air_v_op_arg1(al_nth(1, As)));
                        false -> SxM
                    end,
                    Vb1 = case ((Op =:= "l.val.bits") andalso
                        (xa_list_len(As) =:= 1) andalso
                        (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                        al_truthy(xa_air_r5ca_i32fix_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_car(As)), Vt)))) of
                        true -> al_put(Vb32M, D, true);
                        false -> Vb32M
                    end,
                    IsI32v = case IsSx of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case case (Op =:= "l.select") of
                                true ->
                                    case (xa_list_len(As) =:= 3) of
                                        true ->
                                            case al_truthy(xa_air_r5ca_i32_op_p(al_nth(1, As), I32vM)) of
                                                true ->
                                                    xa_air_r5ca_i32_op_p(al_nth(2, As), I32vM);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case (Op =:= "l.sar") of
                                        true ->
                                            case (xa_list_len(As) =:= 2) of
                                                true ->
                                                    case (xa_air_v_op_tag(al_nth(0, As)) =:= var) of
                                                        true ->
                                                            case (maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), Vb32M) orelse
                                                                al_truthy(xa_air_r5ca_i32fix_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_nth(0, As)), Vt)))) of
                                                                true ->
                                                                    ((xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso (xa_air_v_op_arg1(al_nth(1, As)) =:= 3));
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end
                    end,
                    Iv1 = case al_truthy(IsI32v) of
                        true -> al_put(I32vM, D, true);
                        false -> I32vM
                    end,
                    Tr1 = case ((Op =:= "l.trunc") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                        (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                        (al_str(xa_air_v_op_type(al_nth(1, As), Vt)) =:= "i64")) of
                        true -> al_put(TrM, D, xa_air_v_op_arg1(al_nth(1, As)));
                        false -> TrM
                    end,
                    Ac1 = case ((Op =:= "l.add") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (al_str(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins)))) =:= "i64")) of
                        true ->
                            P0 = al_nth(0, As),
                            P1 = al_nth(1, As),
                            case ((xa_air_v_op_tag(P0) =:= var) andalso
                                (xa_air_v_op_tag(P1) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(P1))) andalso
                                (xa_air_v_op_arg1(P1) >= -262144) andalso
                                (xa_air_v_op_arg1(P1) =< 262144)) of
                                true -> al_put(AcM, D, al_cons(xa_air_v_op_arg1(P0), xa_air_v_op_arg1(P1)));
                                false -> case ((xa_air_v_op_tag(P1) =:= var) andalso
                                    (xa_air_v_op_tag(P0) =:= 'imm-i') andalso
                                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(P0))) andalso
                                    (xa_air_v_op_arg1(P0) >= -262144) andalso
                                    (xa_air_v_op_arg1(P0) =< 262144)) of
                                    true -> al_put(AcM, D, al_cons(xa_air_v_op_arg1(P1), xa_air_v_op_arg1(P0)));
                                    false -> AcM
                                end
                            end;
                        false -> AcM
                    end,
                    xa_air_r5ca_scan_iv(Vt, Iv, al_wrap((I + 1)), N, Sx1, Tr1, Ac1, Iv1, Vb1)
            end
    end.

% local
% -spec xa_air_r5ca_scan_rpo(any(), list(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ca_scan_rpo(Rpo, Blocks, Vt, SxM, TrM, AcM, I32vM, Vb32M) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [SxM, TrM, AcM, I32vM, Vb32M];
        false ->
            Iv = xa_air_blk_insts(al_at(Blocks, al_car(Rpo))),
            R = xa_air_r5ca_scan_iv(Vt, Iv, 0, al_len(Iv), SxM, TrM, AcM, I32vM, Vb32M),
            xa_air_r5ca_scan_rpo(
                al_cdr(Rpo),
                Blocks,
                Vt,
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R),
                al_nth(4, R)
            )
    end.

%% Count uses of every SSA var across `blocks`.
% -spec xa_air_r5_uc_blks(list(), integer(), integer(), any()) -> any().
xa_air_r5_uc_blks(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            M1 = xa_air_r5_uc_iv(Iv, 0, al_len(Iv), M),
            M2 = case (Tm =:= nil orelse Tm =:= []) of
                true -> M1;
                false -> xa_air_r4sc_count_ops(xa_air_term_args(Tm), M1)
            end,
            xa_air_r5_uc_blks(Blks, al_wrap((B + 1)), Nb, M2)
    end.

% local
% -spec xa_air_r5_uc_iv(list(), integer(), integer(), any()) -> any().
xa_air_r5_uc_iv(Iv, I, N, M) ->
    case (I >= N) of
        true -> M;
        false -> xa_air_r5_uc_iv(Iv, al_wrap((I + 1)), N, xa_air_r4sc_count_ops(xa_air_inst_args(al_at(Iv, I)), M))
    end.

%% Reverse-unfold `(l.storex ty b s 4 (11+4*C) v)` -> `(l.storex ty b a 4 11 v)` when `a = (l.add s (i C))`
%% dominates and `s` has ONLY 2 uses (`a` and this `l.storex`), killing `s` at `a` so `add $C` runs in-place!
% local
% -spec xa_air_r5ca_addc_by_base(list(), integer(), integer(), any()) -> any().
xa_air_r5ca_addc_by_base(Iv, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso (Op =:= "l.add") andalso (xa_list_len(As) =:= 2)) of
                true ->
                    P0 = al_nth(0, As),
                    P1 = al_nth(1, As),
                    case ((xa_air_v_op_tag(P0) =:= var) andalso
                        (xa_air_v_op_tag(P1) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(P1))) andalso
                        (xa_air_v_op_arg1(P1) > 0) andalso
                        (xa_air_v_op_arg1(P1) =< 1024)) of
                        true -> xa_air_r5ca_addc_by_base(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            al_put(M, (xa_air_v_op_arg1(P0) ++ ":" ++ al_str(xa_air_v_op_arg1(P1))), al_cons(D, xa_air_v_op_arg1(P0)))
                        );
                        false -> case ((xa_air_v_op_tag(P1) =:= var) andalso
                            (xa_air_v_op_tag(P0) =:= 'imm-i') andalso
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(P0))) andalso
                            (xa_air_v_op_arg1(P0) > 0) andalso
                            (xa_air_v_op_arg1(P0) =< 1024)) of
                            true -> xa_air_r5ca_addc_by_base(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                al_put(M, (xa_air_v_op_arg1(P1) ++ ":" ++ al_str(xa_air_v_op_arg1(P0))), al_cons(D, xa_air_v_op_arg1(P1)))
                            );
                            false -> xa_air_r5ca_addc_by_base(Iv, al_wrap((I + 1)), N, M)
                        end
                    end;
                false -> xa_air_r5ca_addc_by_base(Iv, al_wrap((I + 1)), N, M)
            end
    end.

% local
% -spec xa_air_r5ca_db_ps(any(), integer(), any()) -> any().
xa_air_r5ca_db_ps(Ps, B, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false -> xa_air_r5ca_db_ps(al_cdr(Ps), B, al_put(M, xa_air_v_param_name(al_car(Ps)), B))
    end.

% -spec xa_air_r5ca_def_blks(list(), integer(), integer(), any()) -> any().
xa_air_r5ca_def_blks(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blks, B),
            M1 = xa_air_r5ca_db_ps(xa_air_blk_params(Blk), B, M),
            xa_air_r5ca_def_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                xa_air_r5ca_db_iv(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), B, M1)
            )
    end.

% local
% -spec xa_air_r5ca_db_iv(list(), integer(), integer(), integer(), any()) -> any().
xa_air_r5ca_db_iv(Iv, I, N, B, M) ->
    case (I >= N) of
        true -> M;
        false ->
            D = xa_air_r4_one_dst(al_at(Iv, I)),
            xa_air_r5ca_db_iv(
                Iv,
                al_wrap((I + 1)),
                N,
                B,
                case (D =:= nil orelse D =:= []) of
                    true -> M;
                    false -> al_put(M, D, B)
                end
            )
    end.

% local
% -spec xa_air_r5ca_scan_addb(any(), list(), any()) -> any().
xa_air_r5ca_scan_addb(Rpo, Blks, M) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> M;
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, al_car(Rpo))),
            xa_air_r5ca_scan_addb(al_cdr(Rpo), Blks, xa_air_r5ca_addc_by_base(Iv, 0, al_len(Iv), M))
    end.

%% Rewrite block `iv` in RPO:
%%  (1) `d = l.trunc i32 (l.sext i64 x32)` -> sub `d -> x32`
%%  (2) `d = l.sext i64 (l.trunc i32 (l.sext i64 x32))` -> sub `d -> sext`
%%  (3) `l.loadx / l.storex ty b (l.add base c) scale off` -> `base, off + scale*c` ONLY when `uc[idx] == 1`
%%  (4) `l.storex i32 b s 4 (11 + 4*c) v` -> `l.storex i32 b a 4 11 v` when dominating `a = (l.add s c)` exists and `uc[s] == 2`!
% local
% -spec xa_air_r5ca_rw_iv(list(), integer(), integer(), integer(), any(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ca_rw_iv(Iv, I, N, B, Idom, Nb, SxM, I32vM, TrM, AcM, AbM, DbM, UcM, SubM, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Iv
                end,
                SubM,
                Chg
            ];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((Op =:= "l.trunc") andalso
                (not (D =:= nil orelse D =:= [])) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), SxM)) of
                true -> Rep = xa_air_r5_resolve_sub([var, maps:get(xa_air_v_op_arg1(al_nth(1, As)), SxM, nil)], SubM, 16),
                xa_air_r5ca_rw_iv(
                    Iv,
                    al_wrap((I + 1)),
                    N,
                    B,
                    Idom,
                    Nb,
                    SxM,
                    I32vM,
                    TrM,
                    AcM,
                    AbM,
                    DbM,
                    UcM,
                    al_put(SubM, D, Rep),
                    Acc,
                    true
                );
                false -> case ((Op =:= "l.sext") andalso
                    (not (D =:= nil orelse D =:= [])) andalso
                    al_null(xa_air_inst_facts(Ins)) andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                    (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                    maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), TrM) andalso
                    maps:is_key(maps:get(xa_air_v_op_arg1(al_nth(1, As)), TrM, nil), I32vM)) of
                    true -> Rep_1 = xa_air_r5_resolve_sub([var, maps:get(xa_air_v_op_arg1(al_nth(1, As)), TrM, nil)], SubM, 16),
                    xa_air_r5ca_rw_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        B,
                        Idom,
                        Nb,
                        SxM,
                        I32vM,
                        TrM,
                        AcM,
                        AbM,
                        DbM,
                        UcM,
                        al_put(SubM, D, Rep_1),
                        Acc,
                        true
                    );
                    false -> case ((Op =:= "l.storex") andalso
                        al_null(xa_air_inst_attrs(Ins)) andalso
                        (xa_list_len(As) =:= 6) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                        (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                        (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                        (maps:get(xa_air_v_op_arg1(al_nth(2, As)), UcM, nil) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(3, As)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(3, As)) =:= 4) andalso
                        (xa_air_v_op_tag(al_nth(4, As)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(4, As)))) andalso
                        (xa_air_v_op_arg1(al_nth(4, As)) > 11) andalso
                        ((al_wrap((xa_air_v_op_arg1(al_nth(4, As)) - 11)) band 3) =:= 0) andalso
                        al_truthy(begin
                            Sv = xa_air_v_op_arg1(al_nth(2, As)),
                            C = al_div(al_wrap((xa_air_v_op_arg1(al_nth(4, As)) - 11)), 4),
                            Hit = maps:get((Sv ++ ":" ++ al_str(C)), AbM, nil),
                            case (not (Hit =:= nil orelse Hit =:= [])) of
                                true ->
                                    begin
                                        Adb = maps:get(al_car(Hit), DbM, nil),
                                        case (not (Adb =:= nil orelse Adb =:= [])) of
                                            true ->
                                                case (not (Adb =:= B)) of true -> xa_air_r1_dom_p(Adb, B, Idom, Nb); false -> nil end;
                                            false -> nil
                                        end
                                    end;
                                false -> nil
                            end
                        end)) of
                        true -> Sv_1 = xa_air_v_op_arg1(al_nth(2, As)),
                        C_1 = al_div(al_wrap((xa_air_v_op_arg1(al_nth(4, As)) - 11)), 4),
                        Anm = al_car(maps:get((Sv_1 ++ ":" ++ al_str(C_1)), AbM, nil)),
                        Ni = xa_air_mk_inst(
                            nil,
                            "l.storex",
                            [al_nth(0, As), al_nth(1, As), [var, Anm], al_nth(3, As), ['imm-i', 11], al_nth(5, As)],
                            nil,
                            xa_air_inst_src(Ins),
                            nil
                        ),
                        xa_air_r5ca_rw_iv(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            B,
                            Idom,
                            Nb,
                            SxM,
                            I32vM,
                            TrM,
                            AcM,
                            AbM,
                            DbM,
                            UcM,
                            SubM,
                            al_cons(Ni, Acc),
                            true
                        );
                        false -> case (((Op =:= "l.loadx") orelse (Op =:= "l.storex")) andalso
                            al_null(xa_air_inst_attrs(Ins)) andalso
                            (xa_list_len(As) >= 5) andalso
                            (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                            maps:is_key(xa_air_v_op_arg1(al_nth(2, As)), AcM) andalso
                            (maps:get(xa_air_v_op_arg1(al_nth(2, As)), UcM, nil) =:= 1) andalso
                            (xa_air_v_op_tag(al_nth(3, As)) =:= 'imm-i') andalso
                            (xa_air_v_op_tag(al_nth(4, As)) =:= 'imm-i') andalso
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(3, As)))) andalso
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(4, As))))) of
                            true -> Sc = xa_air_v_op_arg1(al_nth(3, As)),
                            Off = xa_air_v_op_arg1(al_nth(4, As)),
                            Pr = maps:get(xa_air_v_op_arg1(al_nth(2, As)), AcM, nil),
                            C_2 = al_cdr(Pr),
                            ScOk = ((Sc =:= 1) orelse (Sc =:= 2) orelse (Sc =:= 4) orelse (Sc =:= 8)),
                            Off2 = case (al_truthy(ScOk) andalso (Off >= -1048576) andalso (Off =< 1048576)) of
                                true -> al_wrap((Off + al_wrap((Sc * C_2))));
                                false -> -1
                            end,
                            case (al_truthy(ScOk) andalso (Off2 >= 11) andalso (Off2 =< 1048576)) of
                                true ->
                                    As1 = case (Op =:= "l.loadx") of
                                        true -> [al_nth(0, As), al_nth(1, As), [var, al_car(Pr)], al_nth(3, As), ['imm-i', Off2]];
                                        false -> [al_nth(0, As), al_nth(1, As), [var, al_car(Pr)], al_nth(3, As), ['imm-i', Off2], al_nth(5, As)]
                                    end,
                                    Ni_1 = xa_air_mk_inst(
                                        xa_air_inst_dsts(Ins),
                                        Op,
                                        As1,
                                        xa_air_inst_facts(Ins),
                                        xa_air_inst_src(Ins),
                                        xa_air_inst_attrs(Ins)
                                    ),
                                    xa_air_r5ca_rw_iv(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        B,
                                        Idom,
                                        Nb,
                                        SxM,
                                        I32vM,
                                        TrM,
                                        AcM,
                                        AbM,
                                        DbM,
                                        UcM,
                                        SubM,
                                        al_cons(Ni_1, Acc),
                                        true
                                    );
                                false ->
                                    xa_air_r5ca_rw_iv(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        B,
                                        Idom,
                                        Nb,
                                        SxM,
                                        I32vM,
                                        TrM,
                                        AcM,
                                        AbM,
                                        DbM,
                                        UcM,
                                        SubM,
                                        al_cons(Ins, Acc),
                                        Chg
                                    )
                            end;
                            false -> xa_air_r5ca_rw_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                B,
                                Idom,
                                Nb,
                                SxM,
                                I32vM,
                                TrM,
                                AcM,
                                AbM,
                                DbM,
                                UcM,
                                SubM,
                                al_cons(Ins, Acc),
                                Chg
                            )
                        end
                    end
                end
            end
    end.

% local
% -spec xa_air_r5ca_rpo_loop(any(), list(), any(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ca_rpo_loop(Rpo, Blocks, Idom, Nb, SxM, I32vM, TrM, AcM, AbM, DbM, UcM, SubM, Edits, Chg) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [Edits, SubM, Chg];
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_r5ca_rw_iv(
                Iv,
                0,
                al_len(Iv),
                B,
                Idom,
                Nb,
                SxM,
                I32vM,
                TrM,
                AcM,
                AbM,
                DbM,
                UcM,
                SubM,
                nil,
                nil
            ),
            Ed1 = case al_truthy(al_nth(2, R)) of
                true ->
                    al_put(Edits, B, xa_air_mk_blk(
    B,
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    al_nth(0, R),
    xa_air_blk_term(Blk),
    xa_air_blk_attrs(Blk)
));
                false -> Edits
            end,
            xa_air_r5ca_rpo_loop(
                al_cdr(Rpo),
                Blocks,
                Idom,
                Nb,
                SxM,
                I32vM,
                TrM,
                AcM,
                AbM,
                DbM,
                UcM,
                al_nth(1, R),
                Ed1,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(2, R) end
            )
    end.

xa_air_opt_r5_cast_addr_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case ((Nb < 1) orelse (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
                true -> Fn;
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    Vt = xa_air_fn_valtbl(Fn),
                    Pri = xa_air_opt_blks_pri(Blks, Bi),
                    Rpo = al_nth(1, Pri),
                    Idom = al_nth(2, Pri),
                    case (not (xa_list_len(Rpo) =:= Nb)) of
                        true -> Fn;
                        false ->
                            Sc = xa_air_r5ca_scan_rpo(Rpo, Blks, Vt, #{}, #{}, #{}, #{}, #{}),
                            AbM = xa_air_r5ca_scan_addb(Rpo, Blks, #{}),
                            DbM = xa_air_r5ca_def_blks(Blks, 0, Nb, #{}),
                            UcM = xa_air_r5_uc_blks(Blks, 0, Nb, #{}),
                            Rw = xa_air_r5ca_rpo_loop(
                                Rpo,
                                Blks,
                                Idom,
                                Nb,
                                al_nth(0, Sc),
                                al_nth(3, Sc),
                                al_nth(1, Sc),
                                al_nth(2, Sc),
                                AbM,
                                DbM,
                                UcM,
                                #{},
                                #{},
                                nil
                            ),
                            case (not al_truthy(al_nth(2, Rw))) of
                                true -> Fn;
                                false ->
                                    SubM = al_nth(1, Rw),
                                    case ((al_len(SubM) > 0) andalso (not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, SubM)))) of
                                        true -> Fn;
                                        false ->
                                            B1 = xa_air_r2_apply_edits(Blks, 0, Nb, al_nth(0, Rw), nil),
                                            B2 = case (al_len(SubM) =:= 0) of
                                                true -> B1;
                                                false -> xa_air_r5_sub_blks(B1, 0, Nb, SubM, nil)
                                            end,
                                            xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, B2))
                                    end
                            end
                    end
            end
    end.

%% True when param `p` carries `(fix)` and `(range lo hi)` with `|lo|, |hi| <= 2^45`.
% local
xa_air_r5ua_ranged_fix_p(P) ->
    case ((not (al_str(xa_air_v_param_type(P)) =:= "val")) orelse (xa_list_len(P) < 3)) of
        true -> nil;
        false -> xa_air_r5ua_rf_facts(al_nth(2, P), nil, nil)
    end.

% local
xa_air_r5ua_rf_facts(Fs, Hf, Hr) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> case al_truthy(Hf) of true -> Hr; false -> nil end;
        false -> case (al_str(al_car(Fs)) =:= "fix") of
            true -> xa_air_r5ua_rf_facts(al_cdr(Fs), true, Hr);
            false -> case (al_pairp(al_car(Fs)) andalso
                (al_str(al_car(al_car(Fs))) =:= "range") andalso
                (xa_list_len(al_car(Fs)) =:= 3) andalso
                al_truthy(xa_air_s3_fixnum_p(al_nth(1, al_car(Fs)))) andalso
                al_truthy(xa_air_s3_fixnum_p(al_nth(2, al_car(Fs)))) andalso
                (al_nth(1, al_car(Fs)) >= -35184372088832) andalso
                (al_nth(2, al_car(Fs)) =< 35184372088832)) of
                true -> xa_air_r5ua_rf_facts(al_cdr(Fs), Hf, true);
                false -> xa_air_r5ua_rf_facts(al_cdr(Fs), Hf, Hr)
            end
        end
    end.

%% True when block `tbid`'s param `pnm` at index `pidx` is passed ONLY `init-var` or `pnm` itself on every edge into `tbid`!
% -spec xa_air_r5ua_param_alias_of(list(), integer(), integer(), any(), integer(), any(), any()) -> any().
xa_air_r5ua_param_alias_of(Blks, B, Nb, Tnm, Pidx, Pnm, InitVar) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Tm = xa_air_blk_term(al_at(Blks, B)),
            case ((Tm =:= nil orelse Tm =:= []) orelse
                al_truthy(xa_air_r5ua_ops_alias_p(xa_air_term_args(Tm), Tnm, Pidx, Pnm, InitVar))) of
                true -> xa_air_r5ua_param_alias_of(Blks, al_wrap((B + 1)), Nb, Tnm, Pidx, Pnm, InitVar);
                false -> nil
            end
    end.

% local
% -spec xa_air_r5ua_ops_alias_p(any(), any(), integer(), any(), any()) -> any().
xa_air_r5ua_ops_alias_p(Ops, Tnm, Pidx, Pnm, InitVar) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(A)) =:= Tnm)) of
                true -> As = xa_air_v_op_arg2(A),
                case ((Pidx < xa_list_len(As)) andalso
                    (xa_air_v_op_tag(al_nth(Pidx, As)) =:= var) andalso
                    ((xa_air_v_op_arg1(al_nth(Pidx, As)) =:= Pnm) orelse
                        (xa_air_v_op_arg1(al_nth(Pidx, As)) =:= InitVar))) of
                    true -> xa_air_r5ua_ops_alias_p(al_cdr(Ops), Tnm, Pidx, Pnm, InitVar);
                    false -> nil
                end;
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_r5ua_ops_alias_p(al_cons(al_nth(2, A), al_cdr(Ops)), Tnm, Pidx, Pnm, InitVar);
                    false -> xa_air_r5ua_ops_alias_p(al_cdr(Ops), Tnm, Pidx, Pnm, InitVar)
                end
            end
    end.

%% Collect map `inv-rf`: `vnm -> entry-param-name` for every loop-invariant ranged-fix entry param AND every
%% loop-header block param proven identical to a loop-invariant ranged-fix entry param!
% local
% -spec xa_air_r5ua_collect_inv(list(), integer(), any(), any()) -> any().
xa_air_r5ua_collect_inv(Blks, Nb, PredsM, It) ->
    B0 = al_at(Blks, 0),
    B0nm = al_str(xa_air_blk_name(B0)),
    B0Np = al_null(maps:get(0, PredsM, nil)),
    M0 = xa_air_r5ua_b0_inv(xa_air_blk_params(B0), 0, Blks, Nb, B0nm, B0Np, #{}),
    xa_air_r5ua_lh_inv(Blks, 1, Nb, It, M0).

% local
% -spec xa_air_r5ua_b0_inv(any(), integer(), list(), integer(), any(), any(), any()) -> any().
xa_air_r5ua_b0_inv(Ps, Idx, Blks, Nb, B0nm, B0Np, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            P = al_car(Ps),
            Pnm = xa_air_v_param_name(P),
            M1 = case (al_truthy(xa_air_r5ua_ranged_fix_p(P)) andalso
                (al_truthy(B0Np) orelse al_truthy(xa_air_r5ua_param_alias_of(Blks, 0, Nb, B0nm, Idx, Pnm, Pnm)))) of
                true -> al_put(M, Pnm, Pnm);
                false -> M
            end,
            xa_air_r5ua_b0_inv(al_cdr(Ps), al_wrap((Idx + 1)), Blks, Nb, B0nm, B0Np, M1)
    end.

% local
% -spec xa_air_r5ua_lh_inv(list(), integer(), integer(), any(), any()) -> any().
xa_air_r5ua_lh_inv(Blks, B, Nb, It, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blks, B),
            Bnm = al_str(xa_air_blk_name(Blk)),
            case (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) orelse maps:is_key(Bnm, It)) of
                true -> xa_air_r5ua_lh_inv(Blks, al_wrap((B + 1)), Nb, It, M);
                false ->
                    xa_air_r5ua_lh_inv(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        It,
                        xa_air_r5ua_lh_ps(xa_air_blk_params(Blk), 0, Blks, Nb, Bnm, M)
                    )
            end
    end.

%% Check whether block param `pnm` at `pidx` of `bnm` has all incoming args either `pnm` or one `ep` in `m`.
% local
% -spec xa_air_r5ua_find_ep(list(), integer(), integer(), any(), integer(), any(), any(), any()) -> any().
xa_air_r5ua_find_ep(Blks, B, Nb, Bnm, Pidx, Pnm, M, Found) ->
    case (B >= Nb) of
        true -> Found;
        false ->
            Tm = xa_air_blk_term(al_at(Blks, B)),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> xa_air_r5ua_find_ep(Blks, al_wrap((B + 1)), Nb, Bnm, Pidx, Pnm, M, Found);
                false ->
                    R = xa_air_r5ua_fep_ops(xa_air_term_args(Tm), Bnm, Pidx, Pnm, M, Found),
                    case (R =:= bad) of
                        true -> bad;
                        false -> xa_air_r5ua_find_ep(Blks, al_wrap((B + 1)), Nb, Bnm, Pidx, Pnm, M, R)
                    end
            end
    end.

% local
% -spec xa_air_r5ua_fep_ops(any(), any(), integer(), any(), any(), any()) -> any().
xa_air_r5ua_fep_ops(Ops, Bnm, Pidx, Pnm, M, Found) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Found;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(A)) =:= Bnm)) of
                true -> As = xa_air_v_op_arg2(A),
                case ((Pidx >= xa_list_len(As)) orelse (not (xa_air_v_op_tag(al_nth(Pidx, As)) =:= var))) of
                    true -> bad;
                    false ->
                        Vn = xa_air_v_op_arg1(al_nth(Pidx, As)),
                        case (Vn =:= Pnm) of
                            true -> xa_air_r5ua_fep_ops(al_cdr(Ops), Bnm, Pidx, Pnm, M, Found);
                            false -> case maps:is_key(Vn, M) of
                                true -> Ep = maps:get(Vn, M, nil),
                                case ((Found =:= nil orelse Found =:= []) orelse (Found =:= Ep)) of
                                    true -> xa_air_r5ua_fep_ops(al_cdr(Ops), Bnm, Pidx, Pnm, M, Ep);
                                    false -> bad
                                end;
                                false -> bad
                            end
                        end
                end;
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_r5ua_fep_ops(al_cons(al_nth(2, A), al_cdr(Ops)), Bnm, Pidx, Pnm, M, Found);
                    false -> xa_air_r5ua_fep_ops(al_cdr(Ops), Bnm, Pidx, Pnm, M, Found)
                end
            end
    end.

% local
% -spec xa_air_r5ua_lh_ps(any(), integer(), list(), integer(), any(), any()) -> any().
xa_air_r5ua_lh_ps(Ps, Idx, Blks, Nb, Bnm, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            P = al_car(Ps),
            Pnm = xa_air_v_param_name(P),
            Ep = case (al_str(xa_air_v_param_type(P)) =:= "val") of
                true -> xa_air_r5ua_find_ep(Blks, 0, Nb, Bnm, Idx, Pnm, M, nil);
                false -> nil
            end,
            M1 = case ((not (Ep =:= nil orelse Ep =:= [])) andalso (not (Ep =:= bad))) of
                true -> al_put(M, Pnm, Ep);
                false -> M
            end,
            xa_air_r5ua_lh_ps(al_cdr(Ps), al_wrap((Idx + 1)), Blks, Nb, Bnm, M1)
    end.

%% Collect unboxed `i64` block params whose EVERY incoming arg is either `pnm`, `sext(i32)`, `sar (l.val.bits ranged-fix) 3`,
%% or an `i32`-range immediate -> proven signed width `<= 49` (or `<= 32` if `[-2^31, 2^31-1]`)!
% local
% -spec xa_air_r5ua_i32_bparams(list(), integer(), any(), any()) -> any().
xa_air_r5ua_i32_bparams(Blks, Nb, It, SwM) ->
    xa_air_r5ua_ibp_loop(Blks, 1, Nb, It, SwM).

% local
% -spec xa_air_r5ua_ibp_loop(list(), integer(), integer(), any(), any()) -> any().
xa_air_r5ua_ibp_loop(Blks, B, Nb, It, SwM) ->
    case (B >= Nb) of
        true -> SwM;
        false ->
            Blk = al_at(Blks, B),
            Bnm = al_str(xa_air_blk_name(Blk)),
            case (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) orelse maps:is_key(Bnm, It)) of
                true -> xa_air_r5ua_ibp_loop(Blks, al_wrap((B + 1)), Nb, It, SwM);
                false ->
                    xa_air_r5ua_ibp_loop(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        It,
                        xa_air_r5ua_ibp_ps(xa_air_blk_params(Blk), 0, Blks, Nb, Bnm, SwM)
                    )
            end
    end.

% local
% -spec xa_air_r5ua_ibp_ps(any(), integer(), list(), integer(), any(), any()) -> any().
xa_air_r5ua_ibp_ps(Ps, Idx, Blks, Nb, Bnm, SwM) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> SwM;
        false ->
            P = al_car(Ps),
            Pnm = xa_air_v_param_name(P),
            W = case (al_str(xa_air_v_param_type(P)) =:= "i64") of
                true -> xa_air_r5ua_ibp_width(Blks, 0, Nb, Bnm, Idx, Pnm, SwM, 0);
                false -> -1
            end,
            Sw1 = case ((W > 0) andalso (W =< 36)) of
                true -> al_put(SwM, Pnm, W);
                false -> SwM
            end,
            xa_air_r5ua_ibp_ps(al_cdr(Ps), al_wrap((Idx + 1)), Blks, Nb, Bnm, Sw1)
    end.

% local
% -spec xa_air_r5ua_ibp_width(list(), integer(), integer(), any(), integer(), any(), any(), integer()) -> any().
xa_air_r5ua_ibp_width(Blks, B, Nb, Bnm, Pidx, Pnm, SwM, Mx) ->
    case ((Mx < 0) orelse (B >= Nb)) of
        true -> Mx;
        false ->
            Tm = xa_air_blk_term(al_at(Blks, B)),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> xa_air_r5ua_ibp_width(Blks, al_wrap((B + 1)), Nb, Bnm, Pidx, Pnm, SwM, Mx);
                false ->
                    R = xa_air_r5ua_ibp_ops(xa_air_term_args(Tm), Bnm, Pidx, Pnm, SwM, Mx),
                    xa_air_r5ua_ibp_width(Blks, al_wrap((B + 1)), Nb, Bnm, Pidx, Pnm, SwM, R)
            end
    end.

% local
% -spec xa_air_r5ua_ibp_ops(any(), any(), integer(), any(), any(), integer()) -> any().
xa_air_r5ua_ibp_ops(Ops, Bnm, Pidx, Pnm, SwM, Mx) ->
    case ((Mx < 0) orelse (Ops =:= nil orelse Ops =:= [])) of
        true -> Mx;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(A)) =:= Bnm)) of
                true -> As = xa_air_v_op_arg2(A),
                case (Pidx >= xa_list_len(As)) of
                    true -> -1;
                    false ->
                        Op = al_nth(Pidx, As),
                        Otg = xa_air_v_op_tag(Op),
                        W = case ((Otg =:= var) andalso (xa_air_v_op_arg1(Op) =:= Pnm)) of
                            true -> 1;
                            false -> case (Otg =:= var) of
                                true -> Vw = maps:get(xa_air_v_op_arg1(Op), SwM, nil),
                                case (Vw =:= nil orelse Vw =:= []) of
                                    true -> -1;
                                    false -> Vw
                                end;
                                false -> case (Otg =:= 'imm-i') of
                                    true -> V = xa_air_v_op_arg1(Op),
                                    case (al_truthy(xa_air_s3_fixnum_p(V)) andalso (V >= -2147483648) andalso (V =< 2147483647)) of
                                        true -> 32;
                                        false -> -1
                                    end;
                                    false -> -1
                                end
                            end
                        end,
                        case (W < 0) of
                            true -> -1;
                            false ->
                                xa_air_r5ua_ibp_ops(
                                    al_cdr(Ops),
                                    Bnm,
                                    Pidx,
                                    Pnm,
                                    SwM,
                                    case (W > Mx) of
                                        true -> W;
                                        false -> Mx
                                    end
                                )
                        end
                end;
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_r5ua_ibp_ops(al_cons(al_nth(2, A), al_cdr(Ops)), Bnm, Pidx, Pnm, SwM, Mx);
                    false -> xa_air_r5ua_ibp_ops(al_cdr(Ops), Bnm, Pidx, Pnm, SwM, Mx)
                end
            end
    end.

%% Check whether an operand `op` has a ZERO-COST / HOISTED untagged representation in `ut-m` (`'imm`, `'shl`, `'vb-inv`, `'bin`)!
% local
xa_air_r5ua_op_ut(Op, SwM, UtM) ->
    Tg = xa_air_v_op_tag(Op),
    case (Tg =:= var) of
        true -> V = xa_air_v_op_arg1(Op),
        case maps:is_key(V, UtM) of
            true -> al_cons(maps:get(V, SwM, nil), maps:get(V, UtM, nil));
            false -> nil
        end;
        false -> case (Tg =:= 'imm-i') of
            true -> C = xa_air_v_op_arg1(Op),
            case (al_truthy(xa_air_s3_fixnum_p(C)) andalso
                (C >= -1073741824) andalso
                (C =< 1073741824) andalso
                ((C band 7) =:= 0)) of
                true -> [32 | [imm, al_div(C, 8)]];
                false -> nil
            end;
            false -> nil
        end
    end.

%% True when param `p` carries `(fix)` and `(range lo hi)` with `-2^31 <= lo <= hi <= 2^31-1`.
% local
xa_air_r5ua_i32_fix_p(P) ->
    case ((not (al_str(xa_air_v_param_type(P)) =:= "val")) orelse (xa_list_len(P) < 3)) of
        true -> nil;
        false -> xa_air_r5ua_i32f_facts(al_nth(2, P), nil, nil)
    end.

% local
xa_air_r5ua_i32f_facts(Fs, Hf, Hr) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> case al_truthy(Hf) of true -> Hr; false -> nil end;
        false -> case (al_str(al_car(Fs)) =:= "fix") of
            true -> xa_air_r5ua_i32f_facts(al_cdr(Fs), true, Hr);
            false -> case (al_pairp(al_car(Fs)) andalso
                (al_str(al_car(al_car(Fs))) =:= "range") andalso
                (xa_list_len(al_car(Fs)) =:= 3) andalso
                al_truthy(xa_air_s3_fixnum_p(al_nth(1, al_car(Fs)))) andalso
                al_truthy(xa_air_s3_fixnum_p(al_nth(2, al_car(Fs)))) andalso
                (al_nth(1, al_car(Fs)) >= -2147483648) andalso
                (al_nth(2, al_car(Fs)) =< 2147483647)) of
                true -> xa_air_r5ua_i32f_facts(al_cdr(Fs), Hf, true);
                false -> xa_air_r5ua_i32f_facts(al_cdr(Fs), Hf, Hr)
            end
        end
    end.

% local
% -spec xa_air_r5ua_collect_i32f(list(), integer(), integer(), any()) -> any().
xa_air_r5ua_collect_i32f(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            xa_air_r5ua_collect_i32f(
                Blks,
                al_wrap((B + 1)),
                Nb,
                xa_air_r5ua_ci32_ps(xa_air_blk_params(al_at(Blks, B)), M)
            )
    end.

% local
xa_air_r5ua_ci32_ps(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            P = al_car(Ps),
            M1 = case al_truthy(xa_air_r5ua_i32_fix_p(P)) of
                true -> al_put(M, xa_air_v_param_name(P), true);
                false -> M
            end,
            xa_air_r5ua_ci32_ps(al_cdr(Ps), M1)
    end.

% local
% -spec xa_air_r5ua_scan_iv(any(), list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r5ua_scan_iv(Vt, Iv, I, N, InvRf, I32fM, SwM, UtM) ->
    case (I >= N) of
        true -> [SwM, UtM];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            IsI64 = ((not (D =:= nil orelse D =:= [])) andalso
                (al_str(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins)))) =:= "i64")),
            case (not al_truthy(IsI64)) of
                true -> xa_air_r5ua_scan_iv(Vt, Iv, al_wrap((I + 1)), N, InvRf, I32fM, SwM, UtM);
                false -> case ((Op =:= "l.sext") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                    (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                    al_truthy(begin
                        Sty = al_str(xa_air_v_op_type(al_nth(1, As), Vt)),
                        ((Sty =:= "i32") orelse (Sty =:= "i16") orelse (Sty =:= "i8") orelse (Sty =:= "b1"))
                    end)) of
                    true -> xa_air_r5ua_scan_iv(Vt, Iv, al_wrap((I + 1)), N, InvRf, I32fM, al_put(SwM, D, 32), UtM);
                    false -> case ((Op =:= "l.sar") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) =:= 3) andalso
                        al_truthy(begin
                            W0 = maps:get(xa_air_v_op_arg1(al_nth(0, As)), SwM, nil),
                            ((not (W0 =:= nil orelse W0 =:= [])) andalso (W0 > 3) andalso (W0 =< 39))
                        end)) of
                        true -> xa_air_r5ua_scan_iv(
                            Vt,
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            InvRf,
                            I32fM,
                            al_put(SwM, D, al_wrap((maps:get(xa_air_v_op_arg1(al_nth(0, As)), SwM, nil) - 3))),
                            UtM
                        );
                        false -> case ((Op =:= "l.val.bits") andalso
                            (xa_list_len(As) =:= 1) andalso
                            (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                            maps:is_key(xa_air_v_op_arg1(al_car(As)), InvRf)) of
                            true -> Vn = xa_air_v_op_arg1(al_car(As)),
                            Ep = maps:get(Vn, InvRf, nil),
                            W = case maps:is_key(Vn, I32fM) of
                                true -> 35;
                                false -> 49
                            end,
                            xa_air_r5ua_scan_iv(
                                Vt,
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                InvRf,
                                I32fM,
                                al_put(SwM, D, W),
                                al_put(UtM, D, [vb, Ep])
                            );
                            false -> case ((Op =:= "l.val.bits") andalso
                                (xa_list_len(As) =:= 1) andalso
                                (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(al_car(As)), I32fM)) of
                                true -> xa_air_r5ua_scan_iv(Vt, Iv, al_wrap((I + 1)), N, InvRf, I32fM, al_put(SwM, D, 35), UtM);
                                false -> case ((Op =:= "l.shl") andalso
                                    (xa_list_len(As) =:= 2) andalso
                                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
                                    true -> X = xa_air_v_op_arg1(al_nth(0, As)),
                                    K = xa_air_v_op_arg1(al_nth(1, As)),
                                    Wx = maps:get(X, SwM, nil),
                                    case ((not (Wx =:= nil orelse Wx =:= [])) andalso
                                        (Wx > 0) andalso
                                        (Wx =< 36) andalso
                                        (K >= 3) andalso
                                        (K =< 16)) of
                                        true ->
                                            xa_air_r5ua_scan_iv(
                                                Vt,
                                                Iv,
                                                al_wrap((I + 1)),
                                                N,
                                                InvRf,
                                                I32fM,
                                                al_put(SwM, D, al_wrap((Wx + K))),
                                                al_put(UtM, D, [shl, X, K])
                                            );
                                        false -> xa_air_r5ua_scan_iv(Vt, Iv, al_wrap((I + 1)), N, InvRf, I32fM, SwM, UtM)
                                    end;
                                    false -> case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso (xa_list_len(As) =:= 2)) of
                                        true -> U0 = xa_air_r5ua_op_ut(al_nth(0, As), SwM, UtM),
                                        U1 = xa_air_r5ua_op_ut(al_nth(1, As), SwM, UtM),
                                        case ((not (U0 =:= nil orelse U0 =:= [])) andalso
                                            (not (U1 =:= nil orelse U1 =:= [])) andalso
                                            (al_car(U0) =< 56) andalso
                                            (al_car(U1) =< 56)) of
                                            true ->
                                                Mx = case (al_car(U0) > al_car(U1)) of
                                                    true -> al_car(U0);
                                                    false -> al_car(U1)
                                                end,
                                                xa_air_r5ua_scan_iv(
                                                    Vt,
                                                    Iv,
                                                    al_wrap((I + 1)),
                                                    N,
                                                    InvRf,
                                                    I32fM,
                                                    al_put(SwM, D, al_wrap((Mx + 1))),
                                                    al_put(UtM, D, [bin, Op, al_cdr(U0), al_cdr(U1)])
                                                );
                                            false -> xa_air_r5ua_scan_iv(Vt, Iv, al_wrap((I + 1)), N, InvRf, I32fM, SwM, UtM)
                                        end;
                                        false -> xa_air_r5ua_scan_iv(Vt, Iv, al_wrap((I + 1)), N, InvRf, I32fM, SwM, UtM)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

% -spec xa_air_r5ua_scan_rpo(any(), list(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ua_scan_rpo(Rpo, Blocks, Vt, InvRf, I32fM, SwM, UtM) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [SwM, UtM];
        false ->
            Iv = xa_air_blk_insts(al_at(Blocks, al_car(Rpo))),
            R = xa_air_r5ua_scan_iv(Vt, Iv, 0, al_len(Iv), InvRf, I32fM, SwM, UtM),
            xa_air_r5ua_scan_rpo(al_cdr(Rpo), Blocks, Vt, InvRf, I32fM, al_nth(0, R), al_nth(1, R))
    end.

% local
xa_air_r5ua_emit_leaf(Node, Vt, Taken, HoistM) ->
    Tg = al_car(Node),
    case (Tg =:= imm) of
        true -> [['imm-i', al_nth(1, Node)], nil, Taken, HoistM];
        false -> case (Tg =:= shl) of
            true -> X = al_nth(1, Node),
            K = al_nth(2, Node),
            case (K =:= 3) of
                true -> [[var, X], nil, Taken, HoistM];
                false ->
                    Tn = xa_air_opt_loop_fresh_blk("_r5us_", "", al_len(Taken), Vt, Taken),
                    Ins = xa_air_mk_inst([[Tn, "i64"]], "l.shl", [[var, X], ['imm-i', al_wrap((K - 3))]], nil, nil, nil),
                    [[var, Tn], [Ins], al_put(Taken, Tn, true), HoistM]
            end;
            false -> case (Tg =:= vb) of
                true -> Ep = al_nth(1, Node),
                case maps:is_key(Ep, HoistM) of
                    true -> [[var, al_nth(1, maps:get(Ep, HoistM, nil))], nil, Taken, HoistM];
                    false ->
                        Hv = xa_air_opt_loop_fresh_blk("_r5hb_", "", al_len(Taken), Vt, Taken),
                        Tk1 = al_put(Taken, Hv, true),
                        Hs = xa_air_opt_loop_fresh_blk("_r5hs_", "", al_len(Tk1), Vt, Tk1),
                        Tk2 = al_put(Tk1, Hs, true),
                        [[var, Hs], nil, Tk2, al_put(HoistM, Ep, [Hv, Hs])]
                end;
                false -> nil
            end
        end
    end.

%% Depth-1 or depth-2 non-recursive untagged expression emitter (handles `base + (x<<k)` AND `(base + (x<<k)) + K8`!).
% local
xa_air_r5ua_emit_d1(Node, Vt, Taken, HoistM) ->
    case (not (al_car(Node) =:= bin)) of
        true -> xa_air_r5ua_emit_leaf(Node, Vt, Taken, HoistM);
        false ->
            R0 = xa_air_r5ua_emit_leaf(al_nth(2, Node), Vt, Taken, HoistM),
            case (R0 =:= nil orelse R0 =:= []) of
                true -> nil;
                false ->
                    R1 = xa_air_r5ua_emit_leaf(al_nth(3, Node), Vt, al_nth(2, R0), al_nth(3, R0)),
                    case (R1 =:= nil orelse R1 =:= []) of
                        true -> nil;
                        false ->
                            Tn = xa_air_opt_loop_fresh_blk("_r5ua_", "", al_len(al_nth(2, R1)), Vt, al_nth(2, R1)),
                            Ins = xa_air_mk_inst([[Tn, "i64"]], al_nth(1, Node), [al_nth(0, R0), al_nth(0, R1)], nil, nil, nil),
                            [
                                [var, Tn],
                                al_cons(Ins, xa_append_fast(al_nth(1, R1), al_nth(1, R0))),
                                al_put(al_nth(2, R1), Tn, true),
                                al_nth(3, R1)
                            ]
                    end
            end
    end.

% local
xa_air_r5ua_emit_sub(Node, Vt, Taken, HoistM) ->
    case (not (al_car(Node) =:= bin)) of
        true -> xa_air_r5ua_emit_leaf(Node, Vt, Taken, HoistM);
        false ->
            R0 = xa_air_r5ua_emit_d1(al_nth(2, Node), Vt, Taken, HoistM),
            case (R0 =:= nil orelse R0 =:= []) of
                true -> nil;
                false ->
                    R1 = xa_air_r5ua_emit_d1(al_nth(3, Node), Vt, al_nth(2, R0), al_nth(3, R0)),
                    case (R1 =:= nil orelse R1 =:= []) of
                        true -> nil;
                        false ->
                            Tn = xa_air_opt_loop_fresh_blk("_r5ua_", "", al_len(al_nth(2, R1)), Vt, al_nth(2, R1)),
                            Ins = xa_air_mk_inst([[Tn, "i64"]], al_nth(1, Node), [al_nth(0, R0), al_nth(0, R1)], nil, nil, nil),
                            [
                                [var, Tn],
                                al_cons(Ins, xa_append_fast(al_nth(1, R1), al_nth(1, R0))),
                                al_put(al_nth(2, R1), Tn, true),
                                al_nth(3, R1)
                            ]
                    end
            end
    end.

%% First pass on `blks`: fold `(l.ge (l.add d (i K)) (i 0))` (`0 <= K <= 1048576`) to TRUE when `d` is proven `sw <= 58`
%% and a dominating single-pred true-edge checked `(l.ult s L)` where `s = (l.sar d 3)` (`0 <= s < L <= 2^58 => d >= 0`)!
% local
% -spec xa_air_r5ua_collect_sar3(list(), integer(), integer(), any(), any()) -> any().
xa_air_r5ua_collect_sar3(Blks, B, Nb, SwM, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            xa_air_r5ua_collect_sar3(
                Blks,
                al_wrap((B + 1)),
                Nb,
                SwM,
                xa_air_r5ua_cs3_iv(
                    xa_air_blk_insts(al_at(Blks, B)),
                    0,
                    al_len(xa_air_blk_insts(al_at(Blks, B))),
                    SwM,
                    M
                )
            )
    end.

% local
% -spec xa_air_r5ua_cs3_iv(list(), integer(), integer(), any(), any()) -> any().
xa_air_r5ua_cs3_iv(Iv, I, N, SwM, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                (Op =:= "l.sar") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3) andalso
                al_truthy(begin
                    W = maps:get(xa_air_v_op_arg1(al_nth(0, As)), SwM, nil),
                    ((not (W =:= nil orelse W =:= [])) andalso (W =< 58))
                end)) of
                true -> xa_air_r5ua_cs3_iv(Iv, al_wrap((I + 1)), N, SwM, al_put(M, D, xa_air_v_op_arg1(al_nth(0, As))));
                false -> xa_air_r5ua_cs3_iv(Iv, al_wrap((I + 1)), N, SwM, M)
            end
    end.

%% Collect set of `i64` vars proven to be `0 <= L <= 2^60`: vector lengths `(l.load i64 i32vec 3)` and
%% `(l.select cond (l.sub len K) 0)` ONLY when `cond` is literally `(l.uge len (i K))` for the exact same `(len, K)`!
% local
% -spec xa_air_r5ua_collect_pos_lim(any(), any(), list(), any(), any()) -> any().
xa_air_r5ua_collect_pos_lim(Fn, Rpo, Blks, IvSet, Lset) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Lset;
        false ->
            xa_air_r5ua_collect_pos_lim(
                Fn,
                al_cdr(Rpo),
                Blks,
                IvSet,
                xa_air_r5ua_cpl_iv(
                    xa_air_blk_insts(al_at(Blks, al_car(Rpo))),
                    0,
                    al_len(xa_air_blk_insts(al_at(Blks, al_car(Rpo)))),
                    IvSet,
                    Lset,
                    #{},
                    #{}
                )
            )
    end.

% local
xa_air_r5ua_i32vec_params(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            P = al_car(Ps),
            Pnm = xa_air_v_param_name(P),
            Ok = case (xa_list_len(P) >= 3) of
                true ->
                    al_car(xa_air_r4_pvec_facts(al_nth(2, P), nil, -1));
                false -> nil
            end,
            xa_air_r5ua_i32vec_params(
                al_cdr(Ps),
                case al_truthy(Ok) of
                    true -> al_put(M, Pnm, true);
                    false -> M
                end
            )
    end.

% local
% -spec xa_air_r5ua_cpl_iv(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r5ua_cpl_iv(Iv, I, N, IvSet, Lset, SubM, UgeM) ->
    case (I >= N) of
        true -> Lset;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                (Op =:= "l.load") andalso
                (xa_list_len(As) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), IvSet) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, As)) =:= 3)) of
                true -> xa_air_r5ua_cpl_iv(Iv, al_wrap((I + 1)), N, IvSet, al_put(Lset, D, true), SubM, UgeM);
                false -> case ((not (D =:= nil orelse D =:= [])) andalso
                    (Op =:= "l.uge") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                    maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), Lset) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) >= 0) andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) =< 1048576)) of
                    true -> xa_air_r5ua_cpl_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        IvSet,
                        Lset,
                        SubM,
                        al_put(UgeM, D, al_cons(xa_air_v_op_arg1(al_nth(0, As)), xa_air_v_op_arg1(al_nth(1, As))))
                    );
                    false -> case ((not (D =:= nil orelse D =:= [])) andalso
                        (Op =:= "l.sub") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), Lset) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) >= 0) andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) =< 1048576)) of
                        true -> xa_air_r5ua_cpl_iv(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            IvSet,
                            Lset,
                            al_put(SubM, D, al_cons(xa_air_v_op_arg1(al_nth(0, As)), xa_air_v_op_arg1(al_nth(1, As)))),
                            UgeM
                        );
                        false -> case ((not (D =:= nil orelse D =:= [])) andalso
                            (Op =:= "l.select") andalso
                            (xa_list_len(As) =:= 3) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                            maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), UgeM) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                            maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), SubM) andalso
                            (maps:get(xa_air_v_op_arg1(al_nth(0, As)), UgeM, nil) =:= maps:get(xa_air_v_op_arg1(al_nth(1, As)), SubM, nil)) andalso
                            (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(al_nth(2, As)) =:= 0)) of
                            true -> xa_air_r5ua_cpl_iv(Iv, al_wrap((I + 1)), N, IvSet, al_put(Lset, D, true), SubM, UgeM);
                            false -> xa_air_r5ua_cpl_iv(Iv, al_wrap((I + 1)), N, IvSet, Lset, SubM, UgeM)
                        end
                    end
                end
            end
    end.

%% Collect `c -> d` for `(c = l.ult s L)` where `s = (l.sar d 3)`, `d` has `sw <= 58`, and `0 <= L < 2^63`!
% local
% -spec xa_air_r5ua_collect_ult_d(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r5ua_collect_ult_d(Blks, B, Nb, Sar3M, PosLim, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            xa_air_r5ua_collect_ult_d(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Sar3M,
                PosLim,
                xa_air_r5ua_cud_iv(
                    xa_air_blk_insts(al_at(Blks, B)),
                    0,
                    al_len(xa_air_blk_insts(al_at(Blks, B))),
                    Sar3M,
                    PosLim,
                    M
                )
            )
    end.

% local
% -spec xa_air_r5ua_cud_iv(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r5ua_cud_iv(Iv, I, N, Sar3M, PosLim, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                (Op =:= "l.ult") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), Sar3M) andalso
                al_truthy(begin
                    Op1 = al_nth(1, As),
                    case ((xa_air_v_op_tag(Op1) =:= var) andalso maps:is_key(xa_air_v_op_arg1(Op1), PosLim)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (xa_air_v_op_tag(Op1) =:= 'imm-i') of
                                true ->
                                    case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(Op1))) of
                                        true ->
                                            (xa_air_v_op_arg1(Op1) >= 0);
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end
                end)) of
                true ->
                    xa_air_r5ua_cud_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Sar3M,
                        PosLim,
                        al_put(M, D, maps:get(xa_air_v_op_arg1(al_nth(0, As)), Sar3M, nil))
                    );
                false -> xa_air_r5ua_cud_iv(Iv, al_wrap((I + 1)), N, Sar3M, PosLim, M)
            end
    end.

% local
% -spec xa_air_r5ua_dom_nonneg_p(integer(), list(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_r5ua_dom_nonneg_p(B, Blocks, Idom, Pc, It, UltD, Dnm, Fuel) ->
    case ((B =< 0) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            P = case (is_tuple(Idom) andalso element(1, Idom) =:= al_vec) of
                true -> al_at(Idom, B);
                false -> maps:get(B, Idom, nil)
            end,
            case ((P =:= nil orelse P =:= []) orelse (P < 0) orelse (P =:= B)) of
                true -> nil;
                false ->
                    Pblk = al_at(Blocks, P),
                    Ptm = xa_air_blk_term(Pblk),
                    Bnm = al_str(xa_air_blk_name(al_at(Blocks, B))),
                    Hit = ((maps:get(B, Pc, nil) =:= 1) andalso
                        (not maps:is_key(Bnm, It)) andalso
                        (not (Ptm =:= nil orelse Ptm =:= [])) andalso
                        (al_str(xa_air_term_op(Ptm)) =:= "br") andalso
                        (xa_list_len(xa_air_term_args(Ptm)) >= 3) andalso
                        (xa_air_v_op_tag(al_nth(0, xa_air_term_args(Ptm))) =:= var) andalso
                        (maps:get(xa_air_v_op_arg1(al_nth(0, xa_air_term_args(Ptm))), UltD, nil) =:= Dnm) andalso
                        (xa_air_v_op_tag(al_nth(1, xa_air_term_args(Ptm))) =:= 'blk-ref') andalso
                        (al_str(xa_air_v_op_arg1(al_nth(1, xa_air_term_args(Ptm)))) =:= Bnm) andalso
                        (xa_air_v_op_tag(al_nth(2, xa_air_term_args(Ptm))) =:= 'blk-ref') andalso
                        (not (al_str(xa_air_v_op_arg1(al_nth(2, xa_air_term_args(Ptm)))) =:= Bnm))),
                    case al_truthy(Hit) of
                        true -> true;
                        false -> xa_air_r5ua_dom_nonneg_p(P, Blocks, Idom, Pc, It, UltD, Dnm, al_wrap((Fuel - 1)))
                    end
            end
    end.

%% Fold `(l.ge (l.add d (i K)) (i 0))` (`0 <= K <= 1048576`) when `d` is proven `0 <= d <= 2^58` by dominating `l.ult (d>>3) L`!
% local
% -spec xa_air_r5ua_fold_ge0_iv(list(), integer(), integer(), integer(), list(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ua_fold_ge0_iv(Iv, I, N, B, Blocks, Idom, Pc, It, UltD, AddM, Acc, Chg) ->
    case (I >= N) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Iv
end, Chg);
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            Add1 = case ((not (D =:= nil orelse D =:= [])) andalso
                (Op =:= "l.add") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) >= 0) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =< 1048576)) of
                true -> al_put(AddM, D, xa_air_v_op_arg1(al_nth(0, As)));
                false -> AddM
            end,
            case ((not (D =:= nil orelse D =:= [])) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                (Op =:= "l.ge") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 0) andalso
                al_truthy(begin
                    A0 = xa_air_v_op_arg1(al_nth(0, As)),
                    Bd = case maps:is_key(A0, Add1) of
                        true -> maps:get(A0, Add1, nil);
                        false -> A0
                    end,
                    xa_air_r5ua_dom_nonneg_p(B, Blocks, Idom, Pc, It, UltD, Bd, 24)
                end)) of
                true ->
                    Ni = xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        "l.eq",
                        [['imm-i', 0], ['imm-i', 0]],
                        nil,
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    ),
                    xa_air_r5ua_fold_ge0_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        B,
                        Blocks,
                        Idom,
                        Pc,
                        It,
                        UltD,
                        Add1,
                        al_cons(Ni, Acc),
                        true
                    );
                false ->
                    xa_air_r5ua_fold_ge0_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        B,
                        Blocks,
                        Idom,
                        Pc,
                        It,
                        UltD,
                        Add1,
                        al_cons(Ins, Acc),
                        Chg
                    )
            end
    end.

% local
% -spec xa_air_r5ua_fold_ge0_blks(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ua_fold_ge0_blks(Blks, B, Nb, Idom, Pc, It, UltD, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blks
end, Chg);
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_r5ua_fold_ge0_iv(Iv, 0, al_len(Iv), B, Blks, Idom, Pc, It, UltD, #{}, nil, nil),
            case al_truthy(al_cdr(R)) of
                true ->
                    xa_air_r5ua_fold_ge0_blks(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Idom,
                        Pc,
                        It,
                        UltD,
                        al_cons(xa_air_mk_blk(
                            B,
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            al_car(R),
                            xa_air_blk_term(Blk),
                            xa_air_blk_attrs(Blk)
                        ), Acc),
                        true
                    );
                false -> xa_air_r5ua_fold_ge0_blks(Blks, al_wrap((B + 1)), Nb, Idom, Pc, It, UltD, al_cons(Blk, Acc), Chg)
            end
    end.

%% Count non-cold uses of every SSA var (and map `d -> s` for `s = l.sar d 3` so cold-block uses of `d` can be
%% rematerialized as `(l.shl s 3)` right inside the cold block, completely killing `d` on the hot path!).
% local
% -spec xa_air_r5ua_hot_uc(list(), integer(), integer(), any()) -> any().
xa_air_r5ua_hot_uc(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blks, B),
            case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold")) of
                true -> xa_air_r5ua_hot_uc(Blks, al_wrap((B + 1)), Nb, M);
                false ->
                    Iv = xa_air_blk_insts(Blk),
                    Tm = xa_air_blk_term(Blk),
                    M1 = xa_air_r5_uc_iv(Iv, 0, al_len(Iv), M),
                    M2 = case (Tm =:= nil orelse Tm =:= []) of
                        true -> M1;
                        false -> xa_air_r4sc_count_ops(xa_air_term_args(Tm), M1)
                    end,
                    xa_air_r5ua_hot_uc(Blks, al_wrap((B + 1)), Nb, M2)
            end
    end.

%% Verify every cold use of `d` lies in a block dominated by `s-blk` (so `(l.shl s 3)` is 100% SSA-valid!).
% local
% -spec xa_air_r5ua_cold_dom_ok(list(), integer(), integer(), integer(), any(), any()) -> any().
xa_air_r5ua_cold_dom_ok(Blks, B, Nb, SBlk, Idom, D) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blks, B),
            case (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold")) andalso
                al_truthy(xa_air_r4jp_uses_in_p([B], Blks, D)) andalso
                (not al_truthy(xa_air_r1_dom_p(SBlk, B, Idom, Nb)))) of
                true -> nil;
                false -> xa_air_r5ua_cold_dom_ok(Blks, al_wrap((B + 1)), Nb, SBlk, Idom, D)
            end
    end.

%% Rematerialize `d` as `(l.shl s 3)` at top of each cold block that uses `d` (for every `(d -> s)` in `remat-m`)!
% local
% -spec xa_air_r5ua_remat_cold(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r5ua_remat_cold(Blks, B, Nb, RematM, Vt, Taken, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blks, B),
            case (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold"))) of
                true -> xa_air_r5ua_remat_cold(Blks, al_wrap((B + 1)), Nb, RematM, Vt, Taken, al_cons(Blk, Acc));
                false ->
                    Rr = xa_air_r5ua_remat_one_blk(maps:keys(RematM), Blk, B, RematM, Vt, Taken, #{}, nil),
                    case al_null(al_nth(2, Rr)) of
                        true -> xa_air_r5ua_remat_cold(Blks, al_wrap((B + 1)), Nb, RematM, Vt, al_nth(0, Rr), al_cons(Blk, Acc));
                        false ->
                            Sm = al_nth(1, Rr),
                            Iv0 = xa_air_blk_insts(Blk),
                            Tm0 = xa_air_blk_term(Blk),
                            Iv1 = xa_air_r2rl_sub_insts(Iv0, Sm),
                            Tm1 = case (Tm0 =:= nil orelse Tm0 =:= []) of
                                true -> nil;
                                false ->
                                    xa_air_mk_term(
                                        xa_air_term_op(Tm0),
                                        xa_air_opt_subst_ops(xa_air_term_args(Tm0), Sm, nil),
                                        xa_air_term_src(Tm0),
                                        xa_air_term_attrs(Tm0)
                                    )
                            end,
                            Iv2 = xa_air_list_to_vec(
                                xa_append_fast(
                                    lists:reverse(al_nth(2, Rr)),
                                    lists:reverse(xa_air_opt_gvn_prefix(Iv1, 0, al_len(Iv1), nil))
                                )
                            ),
                            Nbk = xa_air_mk_blk(B, xa_air_blk_name(Blk), xa_air_blk_params(Blk), Iv2, Tm1, xa_air_blk_attrs(Blk)),
                            xa_air_r5ua_remat_cold(Blks, al_wrap((B + 1)), Nb, RematM, Vt, al_nth(0, Rr), al_cons(Nbk, Acc))
                    end
            end
    end.

% local
% -spec xa_air_r5ua_remat_one_blk(any(), any(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ua_remat_one_blk(Ks, Blk, B, RematM, Vt, Taken, Sm, InsAcc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> [Taken, Sm, InsAcc];
        false ->
            D = al_car(Ks),
            S = maps:get(D, RematM, nil),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Used = case xa_air_r4jp_iv_uses(Iv, 0, al_len(Iv), D) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((not (Tm =:= nil orelse Tm =:= [])) andalso
                        maps:is_key(D, xa_air_r4_collect_vars_ops(xa_air_term_args(Tm), #{})))
            end,
            case (not al_truthy(Used)) of
                true -> xa_air_r5ua_remat_one_blk(al_cdr(Ks), Blk, B, RematM, Vt, Taken, Sm, InsAcc);
                false ->
                    Tn = xa_air_opt_loop_fresh_blk("_r5rm_", "", al_wrap((B + al_len(Taken))), Vt, Taken),
                    Sh = xa_air_mk_inst([[Tn, "i64"]], "l.shl", [[var, S], ['imm-i', 3]], nil, nil, nil),
                    xa_air_r5ua_remat_one_blk(
                        al_cdr(Ks),
                        Blk,
                        B,
                        RematM,
                        Vt,
                        al_put(Taken, Tn, true),
                        al_put(Sm, D, [var, Tn]),
                        al_cons(Sh, InsAcc)
                    )
            end
    end.

%% Rewrite `(l.sar x 3)` when `x` is a `'bin` node in `ut-m` AND either `uc[x] == 1` OR `hot-uc[x] == 1` with all cold
%% uses dominated by `b` (rematerializing `x = s << 3` inside cold blocks so `x` dies 100% on the hot path!).
% local
% -spec xa_air_r5ua_rw_iv(list(), integer(), integer(), integer(), list(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ua_rw_iv(Iv, I, N, B, Blks, Nb, Idom, UtM, UcM, HucM, Vt, Taken, HoistM, RematM, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Iv
                end,
                Taken,
                HoistM,
                RematM,
                Chg
            ];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            X = case ((Op =:= "l.sar") andalso
                (not (D =:= nil orelse D =:= [])) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                (al_str(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins)))) =:= "i64") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3) andalso
                maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), UtM) andalso
                (al_car(maps:get(xa_air_v_op_arg1(al_nth(0, As)), UtM, nil)) =:= bin)) of
                true -> xa_air_v_op_arg1(al_nth(0, As));
                false -> nil
            end,
            AllOne = ((not (X =:= nil orelse X =:= [])) andalso (maps:get(X, UcM, nil) =:= 1)),
            ColdOk = case (not (X =:= nil orelse X =:= [])) of
                true ->
                    case (not al_truthy(AllOne)) of
                        true ->
                            case (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blks, B)), "cold"))) of
                                true ->
                                    case (maps:get(X, HucM, nil) =:= 1) of
                                        true ->
                                            case (not maps:is_key(X, RematM)) of
                                                true ->
                                                    xa_air_r5ua_cold_dom_ok(Blks, 0, Nb, B, Idom, X);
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
            case (not (al_truthy(AllOne) orelse al_truthy(ColdOk))) of
                true ->
                    xa_air_r5ua_rw_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        B,
                        Blks,
                        Nb,
                        Idom,
                        UtM,
                        UcM,
                        HucM,
                        Vt,
                        Taken,
                        HoistM,
                        RematM,
                        al_cons(Ins, Acc),
                        Chg
                    );
                false ->
                    Node = maps:get(X, UtM, nil),
                    R0 = xa_air_r5ua_emit_sub(al_nth(2, Node), Vt, Taken, HoistM),
                    R1 = case (R0 =:= nil orelse R0 =:= []) of
                        true -> nil;
                        false -> xa_air_r5ua_emit_sub(al_nth(3, Node), Vt, al_nth(2, R0), al_nth(3, R0))
                    end,
                    case (R1 =:= nil orelse R1 =:= []) of
                        true ->
                            xa_air_r5ua_rw_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                B,
                                Blks,
                                Nb,
                                Idom,
                                UtM,
                                UcM,
                                HucM,
                                Vt,
                                Taken,
                                HoistM,
                                RematM,
                                al_cons(Ins, Acc),
                                Chg
                            );
                        false ->
                            Ni = xa_air_mk_inst(
                                xa_air_inst_dsts(Ins),
                                al_nth(1, Node),
                                [al_nth(0, R0), al_nth(0, R1)],
                                nil,
                                xa_air_inst_src(Ins),
                                xa_air_inst_attrs(Ins)
                            ),
                            A1 = xa_append_fast(al_nth(1, R0), Acc),
                            A2 = xa_append_fast(al_nth(1, R1), A1),
                            Rm1 = case al_truthy(ColdOk) of
                                true -> al_put(RematM, X, D);
                                false -> RematM
                            end,
                            xa_air_r5ua_rw_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                B,
                                Blks,
                                Nb,
                                Idom,
                                UtM,
                                UcM,
                                HucM,
                                Vt,
                                al_nth(2, R1),
                                al_nth(3, R1),
                                Rm1,
                                al_cons(Ni, A2),
                                true
                            )
                    end
            end
    end.

% local
% -spec xa_air_r5ua_rw_blks(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ua_rw_blks(Blks, B, Nb, Idom, UtM, UcM, HucM, Vt, Taken, HoistM, RematM, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Blks
                end,
                HoistM,
                RematM,
                Chg
            ];
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_r5ua_rw_iv(
                Iv,
                0,
                al_len(Iv),
                B,
                Blks,
                Nb,
                Idom,
                UtM,
                UcM,
                HucM,
                Vt,
                Taken,
                HoistM,
                RematM,
                nil,
                nil
            ),
            case al_truthy(al_nth(4, R)) of
                true ->
                    xa_air_r5ua_rw_blks(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Idom,
                        UtM,
                        UcM,
                        HucM,
                        Vt,
                        al_nth(1, R),
                        al_nth(2, R),
                        al_nth(3, R),
                        al_cons(xa_air_mk_blk(
                            B,
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            al_nth(0, R),
                            xa_air_blk_term(Blk),
                            xa_air_blk_attrs(Blk)
                        ), Acc),
                        true
                    );
                false ->
                    xa_air_r5ua_rw_blks(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Idom,
                        UtM,
                        UcM,
                        HucM,
                        Vt,
                        al_nth(1, R),
                        al_nth(2, R),
                        al_nth(3, R),
                        al_cons(Blk, Acc),
                        Chg
                    )
            end
    end.

% local
xa_air_r5ua_hoist_insts(Ks, HoistM, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Pnm = al_car(Ks),
            Pr = maps:get(Pnm, HoistM, nil),
            Hv = al_nth(0, Pr),
            Hs = al_nth(1, Pr),
            I1 = xa_air_mk_inst([[Hv, "i64"]], "l.val.bits", [[var, Pnm]], nil, nil, nil),
            I2 = xa_air_mk_inst([[Hs, "i64"]], "l.sar", [[var, Hv], ['imm-i', 3]], nil, nil, nil),
            xa_air_r5ua_hoist_insts(al_cdr(Ks), HoistM, [I2 | al_cons(I1, Acc)])
    end.

% local
% -spec xa_air_r5ua_prefix_end(list(), integer(), integer()) -> any().
xa_air_r5ua_prefix_end(Iv, I, N) ->
    case (I >= N) of
        true -> I;
        false ->
            Op = al_str(xa_air_inst_op(al_at(Iv, I))),
            case ((Op =:= "h.refine") orelse (Op =:= "h.arena.enter") orelse (Op =:= "h.arena.exit")) of
                true -> xa_air_r5ua_prefix_end(Iv, al_wrap((I + 1)), N);
                false -> I
            end
    end.

% local
% -spec xa_air_r8ua_dist_iv(list(), integer(), integer(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r8ua_dist_iv(Iv, I, N, B, Nb, Idom, SdM, OffM, Acc, Chg) ->
    case (I >= N) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Iv
end, Chg);
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            Ent = case ((not (D =:= nil orelse D =:= [])) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                (Op =:= "l.sar") andalso
                (xa_list_len(As) =:= 2) andalso
                (al_str(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins)))) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                true -> maps:get(xa_air_v_op_arg1(al_nth(0, As)), OffM, nil);
                false -> nil
            end,
            Sd = case (Ent =:= nil orelse Ent =:= []) of
                true -> nil;
                false -> maps:get(al_nth(1, Ent), SdM, nil)
            end,
            DomOk = case (not (Sd =:= nil orelse Sd =:= [])) of
                true ->
                    begin
                        Bs = al_nth(1, Sd),
                        Is = al_nth(2, Sd),
                        case (Bs =:= B) of
                            true -> (Is < I);
                            false -> xa_air_r1_dom_p(Bs, B, Idom, Nb)
                        end
                    end;
                false -> nil
            end,
            case (not al_truthy(DomOk)) of
                true -> xa_air_r8ua_dist_iv(Iv, al_wrap((I + 1)), N, B, Nb, Idom, SdM, OffM, al_cons(Ins, Acc), Chg);
                false ->
                    Ni = xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        al_nth(0, Ent),
                        [[var, al_nth(0, Sd)], ['imm-i', al_nth(2, Ent)]],
                        nil,
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    ),
                    xa_air_r8ua_dist_iv(Iv, al_wrap((I + 1)), N, B, Nb, Idom, SdM, OffM, al_cons(Ni, Acc), true)
            end
    end.

% local
% -spec xa_air_r8ua_dist_blks(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r8ua_dist_blks(Blks, B, Nb, Idom, SdM, OffM, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blks
end, Chg);
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_r8ua_dist_iv(Iv, 0, al_len(Iv), B, Nb, Idom, SdM, OffM, nil, nil),
            case al_truthy(al_cdr(R)) of
                true ->
                    xa_air_r8ua_dist_blks(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Idom,
                        SdM,
                        OffM,
                        al_cons(xa_air_mk_blk(
                            B,
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            al_car(R),
                            xa_air_blk_term(Blk),
                            xa_air_blk_attrs(Blk)
                        ), Acc),
                        true
                    );
                false -> xa_air_r8ua_dist_blks(Blks, al_wrap((B + 1)), Nb, Idom, SdM, OffM, al_cons(Blk, Acc), Chg)
            end
    end.

% local
% -spec xa_air_r8ua_dist_pass(any(), list(), integer(), any(), any(), any()) -> any().
xa_air_r8ua_dist_pass(Rpo, Blks, Nb, Idom, Vt, UtM) ->
    OffM = xa_air_r8ua_scan_off_blks(Blks, 0, Nb, UtM, #{}),
    case (al_len(OffM) =:= 0) of
        true -> [Blks];
        false ->
            Sd0 = xa_air_r8ua_scan_sars_rpo(Rpo, Blks, UtM, #{}),
            Cm = xa_air_r8ua_cnt_uses_blks(Blks, 0, Nb, Idom, Sd0, OffM, #{}),
            SynM = xa_air_r8ua_mk_syn(maps:keys(Cm), Cm, Sd0, Vt, #{}, #{}),
            B1 = case (al_len(SynM) =:= 0) of
                true -> Blks;
                false -> xa_air_r8ua_ins_syn_blks(Blks, 0, Nb, SynM, nil)
            end,
            Sd1 = case (al_len(SynM) =:= 0) of
                true -> Sd0;
                false -> xa_air_r8ua_scan_sars_rpo(Rpo, B1, UtM, #{})
            end,
            case (al_len(Sd1) =:= 0) of
                true -> [Blks];
                false ->
                    R = xa_air_r8ua_dist_blks(B1, 0, Nb, Idom, Sd1, OffM, nil, nil),
                    case al_truthy(al_cdr(R)) of
                        true -> R;
                        false -> [Blks]
                    end
            end
    end.

% local
% -spec xa_air_r5ua_round(any(), integer()) -> any().
xa_air_r5ua_round(Fn, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case ((Nb < 1) orelse (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
                true -> Fn;
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    Vt = xa_air_fn_valtbl(Fn),
                    Pri = xa_air_opt_blks_pri(Blks, Bi),
                    PredsM = al_nth(0, Pri),
                    Rpo = al_nth(1, Pri),
                    Idom = al_nth(2, Pri),
                    case (not (xa_list_len(Rpo) =:= Nb)) of
                        true -> Fn;
                        false ->
                            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                            Pc = xa_air_opt_l_dp_pred_counts(Blks, 0, Nb, Bi, #{}),
                            InvRf = xa_air_r5ua_collect_inv(Blks, Nb, PredsM, It),
                            I32fM = xa_air_r5ua_collect_i32f(Blks, 0, Nb, #{}),
                            Sc0 = xa_air_r5ua_scan_rpo(Rpo, Blks, Vt, InvRf, I32fM, #{}, #{}),
                            Sw1 = xa_air_r5ua_i32_bparams(Blks, Nb, It, al_nth(0, Sc0)),
                            Sc1 = xa_air_r5ua_scan_rpo(Rpo, Blks, Vt, InvRf, I32fM, Sw1, #{}),
                            IvSet = xa_air_r5ua_i32vec_params(xa_air_fn_params(Fn), #{}),
                            PosLim = xa_air_r5ua_collect_pos_lim(Fn, Rpo, Blks, IvSet, #{}),
                            Sar3M = xa_air_r5ua_collect_sar3(Blks, 0, Nb, al_nth(0, Sc1), #{}),
                            UltD = xa_air_r5ua_collect_ult_d(Blks, 0, Nb, Sar3M, PosLim, #{}),
                            Gr = xa_air_r5ua_fold_ge0_blks(Blks, 0, Nb, Idom, Pc, It, UltD, nil, nil),
                            FMid = case al_truthy(al_cdr(Gr)) of
                                true -> xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, al_car(Gr))));
                                false -> Fn
                            end,
                            Blks1 = case al_truthy(al_cdr(Gr)) of
                                true -> xa_air_fn_blocks(FMid);
                                false -> Blks
                            end,
                            Nb1 = al_len(Blks1),
                            Bi1 = case al_truthy(al_cdr(Gr)) of
                                true -> xa_air_fn_blkidx(FMid);
                                false -> Bi
                            end,
                            Vt1 = case al_truthy(al_cdr(Gr)) of
                                true -> xa_air_fn_valtbl(FMid);
                                false -> Vt
                            end,
                            Pri1 = case al_truthy(al_cdr(Gr)) of
                                true -> xa_air_opt_blks_pri(Blks1, Bi1);
                                false -> Pri
                            end,
                            Preds1 = al_nth(0, Pri1),
                            Rpo1 = al_nth(1, Pri1),
                            Idom1 = al_nth(2, Pri1),
                            case (not (xa_list_len(Rpo1) =:= Nb1)) of
                                true -> FMid;
                                false ->
                                    Sc3 = case (not al_truthy(al_cdr(Gr))) of
                                        true -> Sc1;
                                        false ->
                                            It1 = xa_air_dbp_inst_tgts_blks(Blks1, 0, Nb1, #{}),
                                            Inv1 = xa_air_r5ua_collect_inv(Blks1, Nb1, Preds1, It1),
                                            I32f1 = xa_air_r5ua_collect_i32f(Blks1, 0, Nb1, #{}),
                                            Sc2 = xa_air_r5ua_scan_rpo(Rpo1, Blks1, Vt1, Inv1, I32f1, #{}, #{}),
                                            Sw2 = xa_air_r5ua_i32_bparams(Blks1, Nb1, It1, al_nth(0, Sc2)),
                                            xa_air_r5ua_scan_rpo(Rpo1, Blks1, Vt1, Inv1, I32f1, Sw2, #{})
                                    end,
                                    case (al_len(al_nth(1, Sc3)) =:= 0) of
                                        true -> FMid;
                                        false ->
                                            Dr = xa_air_r8ua_dist_pass(Rpo1, Blks1, Nb1, Idom1, Vt1, al_nth(1, Sc3)),
                                            case al_truthy(al_cdr(Dr)) of
                                                true ->
                                                    xa_air_r5ua_round(
                                                        xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(FMid, al_car(Dr)))),
                                                        al_wrap((Rem - 1))
                                                    );
                                                false ->
                                                    UcM = xa_air_r5_uc_blks(Blks1, 0, Nb1, #{}),
                                                    HucM = xa_air_r5ua_hot_uc(Blks1, 0, Nb1, #{}),
                                                    Rw = xa_air_r5ua_rw_blks(Blks1, 0, Nb1, Idom1, al_nth(1, Sc3), UcM, HucM, Vt1, #{}, #{}, #{}, nil, nil),
                                                    case (not al_truthy(al_nth(3, Rw))) of
                                                        true -> FMid;
                                                        false ->
                                                            B1 = al_nth(0, Rw),
                                                            Hm = al_nth(1, Rw),
                                                            Rm = al_nth(2, Rw),
                                                            B1b = case (al_len(Rm) =:= 0) of
                                                                true -> B1;
                                                                false -> xa_air_r5ua_remat_cold(B1, 0, Nb1, Rm, Vt1, #{}, nil)
                                                            end,
                                                            B2 = case (al_len(Hm) =:= 0) of
                                                                true -> B1b;
                                                                false ->
                                                                    E0 = al_at(B1b, 0),
                                                                    Iv0 = xa_air_blk_insts(E0),
                                                                    N0 = al_len(Iv0),
                                                                    Pe = xa_air_r5ua_prefix_end(Iv0, 0, N0),
                                                                    Pre = lists:reverse(xa_air_opt_gvn_prefix(Iv0, 0, Pe, nil)),
                                                                    His = xa_air_r5ua_hoist_insts(maps:keys(Hm), Hm, nil),
                                                                    Tail = lists:reverse(xa_air_opt_gvn_prefix(Iv0, Pe, N0, nil)),
                                                                    Iv1 = xa_air_list_to_vec(xa_append_fast(Pre, xa_append_fast(His, Tail))),
                                                                    Ne0 = xa_air_mk_blk(
                                                                        0,
                                                                        xa_air_blk_name(E0),
                                                                        xa_air_blk_params(E0),
                                                                        Iv1,
                                                                        xa_air_blk_term(E0),
                                                                        xa_air_blk_attrs(E0)
                                                                    ),
                                                                    xa_air_r2_apply_edits(B1b, 0, Nb1, al_put(#{}, 0, Ne0), nil)
                                                            end,
                                                            FNext = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(FMid, B2))),
                                                            xa_air_r5ua_round(FNext, al_wrap((Rem - 1)))
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

xa_air_opt_r5_untag_affine_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false -> xa_air_r5ua_round(Fn, 4)
    end.

% local
% -spec xa_air_r5rf_match(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r5rf_match(Blks, B, Nb, Bi, Pc, It, Fn, Vt) ->
    Blk = al_at(Blks, B),
    Iv = xa_air_blk_insts(Blk),
    N = al_len(Iv),
    Tm = xa_air_blk_term(Blk),
    case ((N < 1) orelse
        (Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
        (not al_null(xa_air_term_attrs(Tm)))) of
        true -> nil;
        false ->
            Ci = al_at(Iv, al_wrap((N - 1))),
            Cd = xa_air_r4_one_dst(Ci),
            Cas = xa_air_inst_args(Ci),
            Tas = xa_air_term_args(Tm),
            case (not ((not (Cd =:= nil orelse Cd =:= [])) andalso
                al_null(xa_air_inst_facts(Ci)) andalso
                (al_str(xa_air_inst_op(Ci)) =:= "l.ge") andalso
                (xa_list_len(Cas) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                (al_str(xa_air_v_op_type(al_nth(0, Cas), Vt)) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, Cas)) =:= -2147483648) andalso
                (xa_list_len(Tas) >= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Tas)) =:= Cd) andalso
                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(al_nth(1, Tas))) andalso
                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref'))) of
                true -> nil;
                false ->
                    X = xa_air_v_op_arg1(al_nth(0, Cas)),
                    B2id = maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil),
                    FailRef = al_nth(2, Tas),
                    case ((B2id =:= nil orelse B2id =:= []) orelse
                        (B2id =:= B) orelse
                        (B2id =:= 0) orelse
                        (not (maps:get(B2id, Pc, nil) =:= 1)) orelse
                        maps:is_key(al_str(xa_air_blk_name(al_at(Blks, B2id))), It)) of
                        true -> nil;
                        false ->
                            B2 = al_at(Blks, B2id),
                            Iv2 = xa_air_blk_insts(B2),
                            Tm2 = xa_air_blk_term(B2),
                            case (al_pairp(xa_air_blk_params(B2)) orelse
                                (not (al_len(Iv2) =:= 1)) orelse
                                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(B2), "handler")) orelse
                                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(B2), "loop-header")) orelse
                                (Tm2 =:= nil orelse Tm2 =:= []) orelse
                                (not (al_str(xa_air_term_op(Tm2)) =:= "br")) orelse
                                (not al_null(xa_air_term_attrs(Tm2)))) of
                                true -> nil;
                                false ->
                                    Ci2 = al_at(Iv2, 0),
                                    Cd2 = xa_air_r4_one_dst(Ci2),
                                    Cas2 = xa_air_inst_args(Ci2),
                                    Tas2 = xa_air_term_args(Tm2),
                                    case ((not (Cd2 =:= nil orelse Cd2 =:= [])) andalso
                                        al_null(xa_air_inst_facts(Ci2)) andalso
                                        (al_str(xa_air_inst_op(Ci2)) =:= "l.le") andalso
                                        (xa_list_len(Cas2) =:= 2) andalso
                                        (xa_air_v_op_tag(al_nth(0, Cas2)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(0, Cas2)) =:= X) andalso
                                        (xa_air_v_op_tag(al_nth(1, Cas2)) =:= 'imm-i') andalso
                                        (xa_air_v_op_arg1(al_nth(1, Cas2)) =:= 2147483647) andalso
                                        (xa_list_len(Tas2) >= 3) andalso
                                        (xa_air_v_op_tag(al_nth(0, Tas2)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(0, Tas2)) =:= Cd2) andalso
                                        (xa_air_v_op_tag(al_nth(1, Tas2)) =:= 'blk-ref') andalso
                                        (al_nth(2, Tas2) =:= FailRef) andalso
                                        (not maps:is_key(Cd2, xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(al_nth(1, Tas2)), #{}))) andalso
                                        (not maps:is_key(Cd2, xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(al_nth(2, Tas2)), #{}))) andalso
                                        (not maps:is_key(Cd, xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(FailRef), #{}))) andalso
                                        al_truthy(xa_air_r4jt_no_esc(Blks, 0, Nb, B, al_put(#{}, Cd, true))) andalso
                                        al_truthy(xa_air_r4jt_no_esc(Blks, 0, Nb, B2id, al_put(#{}, Cd2, true))) andalso
                                        al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_put(al_put(#{}, Cd, true), Cd2, true)))) of
                                        true -> [X, al_nth(1, Tas2), FailRef];
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

% local
% -spec xa_air_r5rf_scan(any(), list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r5rf_scan(Fn, Blks, B, Nb, Bi, Pc, It, Vt, Taken, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blks
end, Chg);
        false ->
            Hit = xa_air_r5rf_match(Blks, B, Nb, Bi, Pc, It, Fn, Vt),
            case (Hit =:= nil orelse Hit =:= []) of
                true ->
                    xa_air_r5rf_scan(
                        Fn,
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Bi,
                        Pc,
                        It,
                        Vt,
                        Taken,
                        al_cons(al_at(Blks, B), Acc),
                        Chg
                    );
                false ->
                    Blk = al_at(Blks, B),
                    Iv = xa_air_blk_insts(Blk),
                    N = al_len(Iv),
                    X = al_nth(0, Hit),
                    OkRef = al_nth(1, Hit),
                    FailRef = al_nth(2, Hit),
                    Tn = xa_air_opt_loop_fresh_blk("_r5rt_", "", B, Vt, Taken),
                    Tk1 = al_put(Taken, Tn, true),
                    Sn = xa_air_opt_loop_fresh_blk("_r5rs_", "", B, Vt, Tk1),
                    Tk2 = al_put(Tk1, Sn, true),
                    Cn = xa_air_opt_loop_fresh_blk("_r5rc_", "", B, Vt, Tk2),
                    Tk3 = al_put(Tk2, Cn, true),
                    Pre = lists:reverse(xa_air_opt_gvn_prefix(Iv, 0, al_wrap((N - 1)), nil)),
                    ITr = xa_air_mk_inst([[Tn, "i32"]], "l.trunc", [['imm-type', "i32"], [var, X]], nil, nil, nil),
                    ISx = xa_air_mk_inst([[Sn, "i64"]], "l.sext", [['imm-type', "i64"], [var, Tn]], nil, nil, nil),
                    IEq = xa_air_mk_inst([[Cn, "b1"]], "l.eq", [[var, Sn], [var, X]], nil, nil, nil),
                    Iv1 = xa_air_list_to_vec(xa_append_fast(Pre, [ITr, ISx, IEq])),
                    Tm1 = xa_air_mk_term("br", [[var, Cn], OkRef, FailRef], xa_air_term_src(xa_air_blk_term(Blk)), nil),
                    Nbk = xa_air_mk_blk(B, xa_air_blk_name(Blk), xa_air_blk_params(Blk), Iv1, Tm1, xa_air_blk_attrs(Blk)),
                    xa_air_r5rf_scan(Fn, Blks, al_wrap((B + 1)), Nb, Bi, Pc, It, Vt, Tk3, al_cons(Nbk, Acc), true)
            end
    end.

xa_air_opt_r5_i32_range_fuse_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case ((Nb < 3) orelse (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
                true -> Fn;
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    Vt = xa_air_fn_valtbl(Fn),
                    Pc = xa_air_opt_l_dp_pred_counts(Blks, 0, Nb, Bi, #{}),
                    It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                    R = xa_air_r5rf_scan(Fn, Blks, 0, Nb, Bi, Pc, It, Vt, #{}, nil, nil),
                    case al_truthy(al_cdr(R)) of
                        true -> xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, al_car(R)));
                        false -> Fn
                    end
            end
    end.

%% Scan `blocks` for:
%%  - `sh-m`: `s -> M` (`M = 2^k`) for `s = (l.shl x k)` (`1 <= k <= 6`) OR `s = (l.val.bits p)` where `p` has `(fix)` (`M = 8`)!
%%  - `ac-m`: `a -> (cons s c)` for `a = (l.add s (i c))` (`s in sh-m`, `0 <= c <= 1048576`)
%%  - `ul-m`: `cd -> (list s c L)` for `cd = (l.ult (l.add s c) (i L))`
%%  - `ne-m`: `cd -> (cons s K)` for `cd = (l.eq s (i K))` / `(l.ne s (i K))` (`('eq s K)` / `('ne s K)`)
% local
% -spec xa_air_r5sb_fix_params(list(), integer(), integer(), any()) -> any().
xa_air_r5sb_fix_params(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            xa_air_r5sb_fix_params(
                Blks,
                al_wrap((B + 1)),
                Nb,
                xa_air_r5sb_fp_ps(xa_air_blk_params(al_at(Blks, B)), M)
            )
    end.

% local
xa_air_r5sb_fp_ps(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            P = al_car(Ps),
            Pnm = xa_air_v_param_name(P),
            IsFix = case (al_str(xa_air_v_param_type(P)) =:= "val") of
                true ->
                    case (xa_list_len(P) >= 3) of true -> xa_air_r5sb_has_fix_p(al_nth(2, P)); false -> nil end;
                false -> nil
            end,
            xa_air_r5sb_fp_ps(
                al_cdr(Ps),
                case al_truthy(IsFix) of
                    true -> al_put(M, Pnm, true);
                    false -> M
                end
            )
    end.

% local
xa_air_r5sb_has_fix_p(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_str(al_car(Fs)) =:= "fix") of
            true -> true;
            false -> xa_air_r5sb_has_fix_p(al_cdr(Fs))
        end
    end.

% local
% -spec xa_air_r5sb_scan_iv(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r5sb_scan_iv(Iv, I, N, FixM, ShM, AcM, UlM, EqM) ->
    case (I >= N) of
        true -> [ShM, AcM, UlM, EqM];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case (D =:= nil orelse D =:= []) of
                true -> xa_air_r5sb_scan_iv(Iv, al_wrap((I + 1)), N, FixM, ShM, AcM, UlM, EqM);
                false -> case ((Op =:= "l.val.bits") andalso
                    (xa_list_len(As) =:= 1) andalso
                    (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                    maps:is_key(xa_air_v_op_arg1(al_car(As)), FixM)) of
                    true -> xa_air_r5sb_scan_iv(Iv, al_wrap((I + 1)), N, FixM, al_put(ShM, D, 8), AcM, UlM, EqM);
                    false -> case ((Op =:= "l.shl") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) >= 1) andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) =< 6)) of
                        true -> xa_air_r5sb_scan_iv(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            FixM,
                            al_put(ShM, D, al_wrap((1 bsl (xa_air_v_op_arg1(al_nth(1, As)) band 63)))),
                            AcM,
                            UlM,
                            EqM
                        );
                        false -> case ((Op =:= "l.add") andalso (xa_list_len(As) =:= 2)) of
                            true -> P0 = al_nth(0, As),
                            P1 = al_nth(1, As),
                            case ((xa_air_v_op_tag(P0) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(P0), ShM) andalso
                                (xa_air_v_op_tag(P1) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(P1))) andalso
                                (xa_air_v_op_arg1(P1) >= 0) andalso
                                (xa_air_v_op_arg1(P1) =< 1048576)) of
                                true -> xa_air_r5sb_scan_iv(
                                    Iv,
                                    al_wrap((I + 1)),
                                    N,
                                    FixM,
                                    ShM,
                                    al_put(AcM, D, al_cons(xa_air_v_op_arg1(P0), xa_air_v_op_arg1(P1))),
                                    UlM,
                                    EqM
                                );
                                false -> case ((xa_air_v_op_tag(P1) =:= var) andalso
                                    maps:is_key(xa_air_v_op_arg1(P1), ShM) andalso
                                    (xa_air_v_op_tag(P0) =:= 'imm-i') andalso
                                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(P0))) andalso
                                    (xa_air_v_op_arg1(P0) >= 0) andalso
                                    (xa_air_v_op_arg1(P0) =< 1048576)) of
                                    true -> xa_air_r5sb_scan_iv(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        FixM,
                                        ShM,
                                        al_put(AcM, D, al_cons(xa_air_v_op_arg1(P1), xa_air_v_op_arg1(P0))),
                                        UlM,
                                        EqM
                                    );
                                    false -> xa_air_r5sb_scan_iv(Iv, al_wrap((I + 1)), N, FixM, ShM, AcM, UlM, EqM)
                                end
                            end;
                            false -> case ((Op =:= "l.ult") andalso
                                (xa_list_len(As) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                                (xa_air_v_op_arg1(al_nth(1, As)) > 0) andalso
                                (xa_air_v_op_arg1(al_nth(1, As)) =< 1048576)) of
                                true -> V0 = xa_air_v_op_arg1(al_nth(0, As)),
                                Lv = xa_air_v_op_arg1(al_nth(1, As)),
                                Pr = maps:get(V0, AcM, nil),
                                case ((not (Pr =:= nil orelse Pr =:= [])) andalso (al_cdr(Pr) < Lv)) of
                                    true -> xa_air_r5sb_scan_iv(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        FixM,
                                        ShM,
                                        AcM,
                                        al_put(UlM, D, [al_car(Pr), al_cdr(Pr), Lv]),
                                        EqM
                                    );
                                    false -> case (Pr =:= nil orelse Pr =:= []) of
                                        true -> xa_air_r5sb_scan_iv(Iv, al_wrap((I + 1)), N, FixM, ShM, AcM, al_put(UlM, D, [V0, 0, Lv]), EqM);
                                        false -> xa_air_r5sb_scan_iv(Iv, al_wrap((I + 1)), N, FixM, ShM, AcM, UlM, EqM)
                                    end
                                end;
                                false -> case (((Op =:= "l.eq") orelse (Op =:= "l.ne")) andalso
                                    (xa_list_len(As) =:= 2) andalso
                                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
                                    true -> xa_air_r5sb_scan_iv(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        FixM,
                                        ShM,
                                        AcM,
                                        UlM,
                                        al_put(EqM, D, [(Op =:= "l.eq"), xa_air_v_op_arg1(al_nth(0, As)), xa_air_v_op_arg1(al_nth(1, As))])
                                    );
                                    false -> xa_air_r5sb_scan_iv(Iv, al_wrap((I + 1)), N, FixM, ShM, AcM, UlM, EqM)
                                end
                            end
                        end
                    end
                end
            end
    end.

% local
% -spec xa_air_r5sb_scan_rpo(any(), list(), any(), any(), any(), any(), any()) -> any().
xa_air_r5sb_scan_rpo(Rpo, Blocks, FixM, ShM, AcM, UlM, EqM) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [ShM, AcM, UlM, EqM];
        false ->
            Iv = xa_air_blk_insts(al_at(Blocks, al_car(Rpo))),
            R = xa_air_r5sb_scan_iv(Iv, 0, al_len(Iv), FixM, ShM, AcM, UlM, EqM),
            xa_air_r5sb_scan_rpo(
                al_cdr(Rpo),
                Blocks,
                FixM,
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R)
            )
    end.

% local
% -spec xa_air_r5sb_dom_covered_p(integer(), list(), any(), any(), any(), any(), any(), integer(), integer(), integer(), integer()) -> any().
xa_air_r5sb_dom_covered_p(B, Blocks, Idom, Pc, It, UlM, S, C2, Lv, M, Fuel) ->
    case ((B =< 0) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            P = case (is_tuple(Idom) andalso element(1, Idom) =:= al_vec) of
                true -> al_at(Idom, B);
                false -> maps:get(B, Idom, nil)
            end,
            case ((P =:= nil orelse P =:= []) orelse (P < 0) orelse (P =:= B)) of
                true -> nil;
                false ->
                    Pblk = al_at(Blocks, P),
                    Ptm = xa_air_blk_term(Pblk),
                    Bnm = al_str(xa_air_blk_name(al_at(Blocks, B))),
                    Hit = case (maps:get(B, Pc, nil) =:= 1) of
                        true ->
                            case (not maps:is_key(Bnm, It)) of
                                true ->
                                    case (not (Ptm =:= nil orelse Ptm =:= [])) of
                                        true ->
                                            case (al_str(xa_air_term_op(Ptm)) =:= "br") of
                                                true ->
                                                    case (xa_list_len(xa_air_term_args(Ptm)) >= 3) of
                                                        true ->
                                                            case (xa_air_v_op_tag(al_nth(0, xa_air_term_args(Ptm))) =:= var) of
                                                                true ->
                                                                    case (xa_air_v_op_tag(al_nth(1, xa_air_term_args(Ptm))) =:= 'blk-ref') of
                                                                        true ->
                                                                            case (al_str(xa_air_v_op_arg1(al_nth(1, xa_air_term_args(Ptm)))) =:= Bnm) of
                                                                                true ->
                                                                                    case (xa_air_v_op_tag(al_nth(2, xa_air_term_args(Ptm))) =:= 'blk-ref') of
                                                                                        true ->
                                                                                            case (not (al_str(xa_air_v_op_arg1(al_nth(2, xa_air_term_args(Ptm)))) =:= Bnm)) of
                                                                                                true ->
                                                                                                    begin
                                                                                                        U = maps:get(xa_air_v_op_arg1(al_nth(0, xa_air_term_args(Ptm))), UlM, nil),
                                                                                                        case (not (U =:= nil orelse U =:= [])) of
                                                                                                            true ->
                                                                                                                case (al_nth(0, U) =:= S) of
                                                                                                                    true ->
                                                                                                                        begin
                                                                                                                            C1 = al_nth(1, U),
                                                                                                                            L1 = al_nth(2, U),
                                                                                                                            ((C1 >= 0) andalso
                                                                                                                                (C2 >= 0) andalso
                                                                                                                                (C1 < L1) andalso
                                                                                                                                (C2 < Lv) andalso
                                                                                                                                (((C1 =:= 0) andalso (al_wrap((L1 + C2)) =< Lv)) orelse
                                                                                                                                    ((C1 =:= C2) andalso (L1 =< Lv)) orelse
                                                                                                                                    ((M > 0) andalso
                                                                                                                                        (L1 =< Lv) andalso
                                                                                                                                        (C1 =< C2) andalso
                                                                                                                                        (al_div(al_wrap((al_wrap((L1 - 1)) - C1)), M) =< al_div(al_wrap((al_wrap((Lv - 1)) - C2)), M))) orelse
                                                                                                                                    ((M > 0) andalso (L1 =< Lv) andalso (C2 =< C1) andalso (al_div(C2, M) =:= al_div(C1, M)))))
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
                    case al_truthy(Hit) of
                        true -> true;
                        false -> xa_air_r5sb_dom_covered_p(P, Blocks, Idom, Pc, It, UlM, S, C2, Lv, M, al_wrap((Fuel - 1)))
                    end
            end
    end.

%% True when a dominating single-pred branch proves `s != kval`!
% local
% -spec xa_air_r5sb_dom_ne_p(integer(), list(), any(), any(), any(), any(), any(), integer(), integer()) -> any().
xa_air_r5sb_dom_ne_p(B, Blocks, Idom, Pc, It, EqM, S, Kval, Fuel) ->
    case ((B =< 0) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            P = case (is_tuple(Idom) andalso element(1, Idom) =:= al_vec) of
                true -> al_at(Idom, B);
                false -> maps:get(B, Idom, nil)
            end,
            case ((P =:= nil orelse P =:= []) orelse (P < 0) orelse (P =:= B)) of
                true -> nil;
                false ->
                    Pblk = al_at(Blocks, P),
                    Ptm = xa_air_blk_term(Pblk),
                    Bnm = al_str(xa_air_blk_name(al_at(Blocks, B))),
                    Hit = case (maps:get(B, Pc, nil) =:= 1) of
                        true ->
                            case (not maps:is_key(Bnm, It)) of
                                true ->
                                    case (not (Ptm =:= nil orelse Ptm =:= [])) of
                                        true ->
                                            case (al_str(xa_air_term_op(Ptm)) =:= "br") of
                                                true ->
                                                    case (xa_list_len(xa_air_term_args(Ptm)) >= 3) of
                                                        true ->
                                                            case (xa_air_v_op_tag(al_nth(0, xa_air_term_args(Ptm))) =:= var) of
                                                                true ->
                                                                    case (xa_air_v_op_tag(al_nth(1, xa_air_term_args(Ptm))) =:= 'blk-ref') of
                                                                        true ->
                                                                            case (xa_air_v_op_tag(al_nth(2, xa_air_term_args(Ptm))) =:= 'blk-ref') of
                                                                                true ->
                                                                                    begin
                                                                                        TNm = al_str(xa_air_v_op_arg1(al_nth(1, xa_air_term_args(Ptm)))),
                                                                                        FNm = al_str(xa_air_v_op_arg1(al_nth(2, xa_air_term_args(Ptm)))),
                                                                                        IsT = ((TNm =:= Bnm) andalso (not (FNm =:= Bnm))),
                                                                                        IsF = ((FNm =:= Bnm) andalso (not (TNm =:= Bnm))),
                                                                                        Eqi = maps:get(xa_air_v_op_arg1(al_nth(0, xa_air_term_args(Ptm))), EqM, nil),
                                                                                        case (not (Eqi =:= nil orelse Eqi =:= [])) of
                                                                                            true ->
                                                                                                case (al_nth(1, Eqi) =:= S) of
                                                                                                    true ->
                                                                                                        case (al_nth(2, Eqi) =:= Kval) of
                                                                                                            true ->
                                                                                                                case case al_truthy(al_nth(0, Eqi)) of true -> IsF; false -> nil end of
                                                                                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                                                    _ ->
                                                                                                                        case (not al_truthy(al_nth(0, Eqi))) of true -> IsT; false -> nil end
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
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    case al_truthy(Hit) of
                        true -> true;
                        false -> xa_air_r5sb_dom_ne_p(P, Blocks, Idom, Pc, It, EqM, S, Kval, al_wrap((Fuel - 1)))
                    end
            end
    end.

%% Rewrite `(l.ult (l.add s c) (i L))`:
%%   (R5-5) dominated same-bucket stride BCE -> `(l.eq (i 0) (i 0))` (TRUE)
%%   (R5-6) `0 < c <= M` and (`c < M` or `s != -M` dominates) -> `(l.ult s (i (L - c)))` (drops `lea c(s)`!)
% local
% -spec xa_air_r5sb_rw_iv(list(), integer(), integer(), integer(), list(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r5sb_rw_iv(Iv, I, N, B, Blocks, Idom, Pc, It, ShM, UlM, EqM, Acc, Chg) ->
    case (I >= N) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Iv
end, Chg);
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            U = case (D =:= nil orelse D =:= []) of
                true -> nil;
                false -> maps:get(D, UlM, nil)
            end,
            case ((U =:= nil orelse U =:= []) orelse (not al_null(xa_air_inst_facts(Ins)))) of
                true ->
                    xa_air_r5sb_rw_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        B,
                        Blocks,
                        Idom,
                        Pc,
                        It,
                        ShM,
                        UlM,
                        EqM,
                        al_cons(Ins, Acc),
                        Chg
                    );
                false ->
                    S = al_nth(0, U),
                    C = al_nth(1, U),
                    Lv = al_nth(2, U),
                    M0 = maps:get(S, ShM, nil),
                    M = case (M0 =:= nil orelse M0 =:= []) of
                        true -> 0;
                        false -> M0
                    end,
                    case al_truthy(xa_air_r5sb_dom_covered_p(B, Blocks, Idom, Pc, It, UlM, S, C, Lv, M, 48)) of
                        true -> Ni = xa_air_mk_inst(
                            xa_air_inst_dsts(Ins),
                            "l.eq",
                            [['imm-i', 0], ['imm-i', 0]],
                            nil,
                            xa_air_inst_src(Ins),
                            xa_air_inst_attrs(Ins)
                        ),
                        xa_air_r5sb_rw_iv(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            B,
                            Blocks,
                            Idom,
                            Pc,
                            It,
                            ShM,
                            UlM,
                            EqM,
                            al_cons(Ni, Acc),
                            true
                        );
                        false -> case ((M > 0) andalso
                            (C > 0) andalso
                            (C =< M) andalso
                            (C < Lv) andalso
                            ((C < M) orelse
                                al_truthy(xa_air_r5sb_dom_ne_p(B, Blocks, Idom, Pc, It, EqM, S, al_wrap((0 - M)), 24)))) of
                            true -> Ni_1 = xa_air_mk_inst(
                                xa_air_inst_dsts(Ins),
                                "l.ult",
                                [[var, S], ['imm-i', al_wrap((Lv - C))]],
                                nil,
                                xa_air_inst_src(Ins),
                                xa_air_inst_attrs(Ins)
                            ),
                            xa_air_r5sb_rw_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                B,
                                Blocks,
                                Idom,
                                Pc,
                                It,
                                ShM,
                                UlM,
                                EqM,
                                al_cons(Ni_1, Acc),
                                true
                            );
                            false -> xa_air_r5sb_rw_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                B,
                                Blocks,
                                Idom,
                                Pc,
                                It,
                                ShM,
                                UlM,
                                EqM,
                                al_cons(Ins, Acc),
                                Chg
                            )
                        end
                    end
            end
    end.

% local
% -spec xa_air_r5sb_rw_blks(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r5sb_rw_blks(Blks, B, Nb, Idom, Pc, It, ShM, UlM, EqM, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blks
end, Chg);
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_r5sb_rw_iv(Iv, 0, al_len(Iv), B, Blks, Idom, Pc, It, ShM, UlM, EqM, nil, nil),
            case al_truthy(al_cdr(R)) of
                true ->
                    xa_air_r5sb_rw_blks(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Idom,
                        Pc,
                        It,
                        ShM,
                        UlM,
                        EqM,
                        al_cons(xa_air_mk_blk(
                            B,
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            al_car(R),
                            xa_air_blk_term(Blk),
                            xa_air_blk_attrs(Blk)
                        ), Acc),
                        true
                    );
                false -> xa_air_r5sb_rw_blks(Blks, al_wrap((B + 1)), Nb, Idom, Pc, It, ShM, UlM, EqM, al_cons(Blk, Acc), Chg)
            end
    end.

xa_air_opt_r5_stride_bce_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case ((Nb < 3) orelse (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
                true -> Fn;
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    Pri = xa_air_opt_blks_pri(Blks, Bi),
                    Rpo = al_nth(1, Pri),
                    Idom = al_nth(2, Pri),
                    case (not (xa_list_len(Rpo) =:= Nb)) of
                        true -> Fn;
                        false ->
                            Pc = xa_air_opt_l_dp_pred_counts(Blks, 0, Nb, Bi, #{}),
                            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                            FixM = xa_air_r5sb_fix_params(Blks, 0, Nb, #{}),
                            Sc = xa_air_r5sb_scan_rpo(Rpo, Blks, FixM, #{}, #{}, #{}, #{}),
                            R = xa_air_r5sb_rw_blks(
                                Blks,
                                0,
                                Nb,
                                Idom,
                                Pc,
                                It,
                                al_nth(0, Sc),
                                al_nth(2, Sc),
                                al_nth(3, Sc),
                                nil,
                                nil
                            ),
                            case al_truthy(al_cdr(R)) of
                                true -> xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, al_car(R))));
                                false -> Fn
                            end
                    end
            end
    end.

%% Collect `v -> w` for every `v = (l.fix.word w)` carrying `(attr tag0 t)` (where `l.val.bits(v) == w` identically!).
% local
% -spec xa_air_r5ub_tag0_fws(list(), integer(), integer(), any()) -> any().
xa_air_r5ub_tag0_fws(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            xa_air_r5ub_tag0_fws(
                Blks,
                al_wrap((B + 1)),
                Nb,
                xa_air_r5ub_t0_iv(xa_air_blk_insts(al_at(Blks, B)), 0, al_len(xa_air_blk_insts(al_at(Blks, B))), M)
            )
    end.

%% Verify `(attr tag0 t)` explicitly (reject `(attr tag0 nil)`!).
% local
xa_air_r5ub_tag0_true_p(Attrs) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Attrs)) andalso
            (al_str(al_car(al_car(Attrs))) =:= "tag0") andalso
            al_pairp(al_cdr(al_car(Attrs))) andalso
            (al_car(al_cdr(al_car(Attrs))) =:= true)) of
            true -> true;
            false -> xa_air_r5ub_tag0_true_p(al_cdr(Attrs))
        end
    end.

% local
% -spec xa_air_r5ub_t0_iv(list(), integer(), integer(), any()) -> any().
xa_air_r5ub_t0_iv(Iv, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            As = xa_air_inst_args(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                (al_str(xa_air_inst_op(Ins)) =:= "l.fix.word") andalso
                (xa_list_len(As) =:= 1) andalso
                (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                al_truthy(xa_air_r5ub_tag0_true_p(xa_air_inst_attrs(Ins)))) of
                true -> xa_air_r5ub_t0_iv(Iv, al_wrap((I + 1)), N, al_put(M, D, xa_air_v_op_arg1(al_car(As))));
                false -> xa_air_r5ub_t0_iv(Iv, al_wrap((I + 1)), N, M)
            end
    end.

%% Check every edge targeting `hnm` at param index `k`: every arg must be a `var`; backedges (dominated by `hbid`)
%% MUST pass a `tag0` `l.fix.word` var (so zero `l.val.bits` is ever inserted inside the loop!).
% local
% -spec xa_air_r5ub_edges_ok(list(), integer(), integer(), integer(), any(), integer(), any(), any()) -> any().
xa_air_r5ub_edges_ok(Blks, B, Nb, Hbid, Hnm, K, Idom, T0M) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Tm = xa_air_blk_term(al_at(Blks, B)),
            case ((Tm =:= nil orelse Tm =:= []) orelse
                al_truthy(xa_air_r5ub_ops_ok(xa_air_term_args(Tm), B, Hbid, Hnm, K, Idom, Nb, T0M))) of
                true -> xa_air_r5ub_edges_ok(Blks, al_wrap((B + 1)), Nb, Hbid, Hnm, K, Idom, T0M);
                false -> nil
            end
    end.

% local
% -spec xa_air_r5ub_ops_ok(any(), integer(), integer(), any(), integer(), any(), integer(), any()) -> any().
xa_air_r5ub_ops_ok(Ops, B, Hbid, Hnm, K, Idom, Nb, T0M) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(A)) =:= Hnm)) of
                true -> As = xa_air_v_op_arg2(A),
                case ((K >= xa_list_len(As)) orelse (not (xa_air_v_op_tag(al_nth(K, As)) =:= var))) of
                    true -> nil;
                    false ->
                        Vn = xa_air_v_op_arg1(al_nth(K, As)),
                        case (al_truthy(xa_air_r1_dom_p(Hbid, B, Idom, Nb)) andalso (not maps:is_key(Vn, T0M))) of
                            true -> nil;
                            false -> xa_air_r5ub_ops_ok(al_cdr(Ops), B, Hbid, Hnm, K, Idom, Nb, T0M)
                        end
                end;
                false -> case (Tg =:= 'sw-arm') of
                    true -> nil;
                    false -> xa_air_r5ub_ops_ok(al_cdr(Ops), B, Hbid, Hnm, K, Idom, Nb, T0M)
                end
            end
    end.

%% Find `(list vb-idx vb-nm)` if `iv` of `H` contains `vb = (l.val.bits pnm)` with `null facts/attrs`, else nil.
% local
% -spec xa_air_r5ub_find_vb(list(), integer(), integer(), any()) -> any().
xa_air_r5ub_find_vb(Iv, I, N, Pnm) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            As = xa_air_inst_args(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                (al_str(xa_air_inst_op(Ins)) =:= "l.val.bits") andalso
                (xa_list_len(As) =:= 1) andalso
                (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                (xa_air_v_op_arg1(al_car(As)) =:= Pnm)) of
                true -> [I, D];
                false -> xa_air_r5ub_find_vb(Iv, al_wrap((I + 1)), N, Pnm)
            end
    end.

%% Check if `hbid`'s `k`-th param `pnm` is loop-invariant: every backedge passes `pnm` itself, and a single non-backedge
%% preheader `pre-id` passes a `var` `init-var` (so `pnm` can be dropped from `H` and `vbnm = (l.val.bits init-var)`
%% hoisted directly into `pre-id`, eliminating loop-header parallel copies and exposing `vbnm` to `R5-8B`!).
% local
% -spec xa_air_r5ub_inv_pre(list(), integer(), integer(), integer(), any(), integer(), any(), any(), any()) -> any().
xa_air_r5ub_inv_pre(Blks, B, Nb, Hbid, Hnm, K, Pnm, Idom, Found) ->
    case (B >= Nb) of
        true -> Found;
        false ->
            Tm = xa_air_blk_term(al_at(Blks, B)),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> xa_air_r5ub_inv_pre(Blks, al_wrap((B + 1)), Nb, Hbid, Hnm, K, Pnm, Idom, Found);
                false ->
                    R = xa_air_r5ub_ip_ops(xa_air_term_args(Tm), B, Hbid, Hnm, K, Pnm, Idom, Nb, Found),
                    case (R =:= bad) of
                        true -> bad;
                        false -> xa_air_r5ub_inv_pre(Blks, al_wrap((B + 1)), Nb, Hbid, Hnm, K, Pnm, Idom, R)
                    end
            end
    end.

% local
% -spec xa_air_r5ub_ip_ops(any(), integer(), integer(), any(), integer(), any(), any(), integer(), any()) -> any().
xa_air_r5ub_ip_ops(Ops, B, Hbid, Hnm, K, Pnm, Idom, Nb, Found) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Found;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(A)) =:= Hnm)) of
                true -> As = xa_air_v_op_arg2(A),
                case ((K >= xa_list_len(As)) orelse (not (xa_air_v_op_tag(al_nth(K, As)) =:= var))) of
                    true -> bad;
                    false ->
                        Vn = xa_air_v_op_arg1(al_nth(K, As)),
                        case al_truthy(xa_air_r1_dom_p(Hbid, B, Idom, Nb)) of
                            true -> case (Vn =:= Pnm) of
                                true -> xa_air_r5ub_ip_ops(al_cdr(Ops), B, Hbid, Hnm, K, Pnm, Idom, Nb, Found);
                                false -> bad
                            end;
                            false -> case (not (Found =:= nil orelse Found =:= [])) of
                                true -> bad;
                                false -> xa_air_r5ub_ip_ops(al_cdr(Ops), B, Hbid, Hnm, K, Pnm, Idom, Nb, al_cons(B, Vn))
                            end
                        end
                end;
                false -> case (Tg =:= 'sw-arm') of
                    true -> bad;
                    false -> xa_air_r5ub_ip_ops(al_cdr(Ops), B, Hbid, Hnm, K, Pnm, Idom, Nb, Found)
                end
            end
    end.

%% Drop `k`-th arg on every `blk-ref` targeting `hnm`.
% local
% -spec xa_air_r5ub_drop_k_ops(any(), any(), integer(), any()) -> any().
xa_air_r5ub_drop_k_ops(Ops, Hnm, K, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(A)) =:= Hnm)) of
                true ->
                    xa_air_r5ub_drop_k_ops(
                        al_cdr(Ops),
                        Hnm,
                        K,
                        al_cons(['blk-ref', Hnm, xa_air_r4d2_drop_nth(xa_air_v_op_arg2(A), K, 0, nil)], Acc)
                    );
                false -> xa_air_r5ub_drop_k_ops(al_cdr(Ops), Hnm, K, al_cons(A, Acc))
            end
    end.

% local
% -spec xa_air_r5ub_hoist_inv_blks(list(), integer(), integer(), integer(), any(), integer(), integer(), integer(), any(), any()) -> any().
xa_air_r5ub_hoist_inv_blks(Blks, B, Nb, Hbid, Hnm, K, VbI, PreId, PreIns, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blks, B),
            Iv0 = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Iv1 = case (B =:= Hbid) of
                true -> xa_air_r5ub_drop_idx(Iv0, 0, al_len(Iv0), VbI, nil);
                false -> case (B =:= PreId) of
                    true -> xa_air_list_to_vec(xa_append_fast(lists:reverse(xa_air_opt_gvn_prefix(Iv0, 0, al_len(Iv0), nil)), [PreIns]));
                    false -> Iv0
                end
            end,
            Ps1 = case (B =:= Hbid) of
                true -> xa_air_r4d2_drop_nth(xa_air_blk_params(Blk), K, 0, nil);
                false -> xa_air_blk_params(Blk)
            end,
            Tm1 = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false ->
                    xa_air_mk_term(
                        xa_air_term_op(Tm),
                        xa_air_r5ub_drop_k_ops(xa_air_term_args(Tm), Hnm, K, nil),
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    )
            end,
            xa_air_r5ub_hoist_inv_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Hbid,
                Hnm,
                K,
                VbI,
                PreId,
                PreIns,
                al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), Ps1, Iv1, Tm1, xa_air_blk_attrs(Blk)), Acc)
            )
    end.

%% Find a qualifying `(list hbid k pnm vb-idx vb-nm inv-pre-or-nil)` on a loop-header block!
%% Matches BOTH:
%%  (a) loop-invariant `val` param (`hbid > 0`, `pre-id` dominates `hbid`, `pnm` passed unchanged on all backedges -> hoisted!), AND
%%  (b) `tag0` `l.fix.word` loop-varying `val` param (unboxed in-place to `i64`!).
% local
% -spec xa_air_r5ub_find(any(), list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r5ub_find(Fn, Blks, B, Nb, Idom, It, UcM, T0M) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blks, B),
            At = xa_air_blk_attrs(Blk),
            Bnm = al_str(xa_air_blk_name(Blk)),
            case (((B =:= 0) andalso al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "raw-mv"))) orelse
                (not al_truthy(xa_air_v_has_attr_p(At, "loop-header"))) orelse
                al_truthy(xa_air_v_has_attr_p(At, "handler")) orelse
                maps:is_key(Bnm, It)) of
                true -> xa_air_r5ub_find(Fn, Blks, al_wrap((B + 1)), Nb, Idom, It, UcM, T0M);
                false ->
                    Hit = xa_air_r5ub_find_ps(
                        Fn,
                        Blks,
                        B,
                        Nb,
                        Bnm,
                        xa_air_blk_params(Blk),
                        0,
                        xa_air_blk_insts(Blk),
                        Idom,
                        UcM,
                        T0M
                    ),
                    case (not (Hit =:= nil orelse Hit =:= [])) of
                        true -> Hit;
                        false -> xa_air_r5ub_find(Fn, Blks, al_wrap((B + 1)), Nb, Idom, It, UcM, T0M)
                    end
            end
    end.

%% True when any backedge to `hnm` at param `k` passes a `l.fix.word` wrapping `(l.add ...)` (counting IV at `b0`
%% belongs to x86-64's AVX2 u64 loop vectorizer, so `R5-8A` leaves `b0` counting IVs intact while unboxing pointer/list IVs!).
% local
% -spec xa_air_r5ub_is_add_var_p(list(), integer(), integer(), any()) -> any().
xa_air_r5ub_is_add_var_p(Blks, B, Nb, Vnm) ->
    case (B >= Nb) of
        true -> nil;
        false -> case al_truthy(xa_air_r5ub_iv_is_add(
            xa_air_blk_insts(al_at(Blks, B)),
            0,
            al_len(xa_air_blk_insts(al_at(Blks, B))),
            Vnm
        )) of
            true -> true;
            false -> xa_air_r5ub_is_add_var_p(Blks, al_wrap((B + 1)), Nb, Vnm)
        end
    end.

% local
% -spec xa_air_r5ub_iv_is_add(list(), integer(), integer(), any()) -> any().
xa_air_r5ub_iv_is_add(Iv, I, N, Vnm) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            case ((D =:= Vnm) andalso
                ((al_str(xa_air_inst_op(Ins)) =:= "l.add") orelse (al_str(xa_air_inst_op(Ins)) =:= "l.sub"))) of
                true -> true;
                false -> xa_air_r5ub_iv_is_add(Iv, al_wrap((I + 1)), N, Vnm)
            end
    end.

% local
% -spec xa_air_r5ub_b0_counting_p(list(), integer(), integer(), any(), integer(), any()) -> any().
xa_air_r5ub_b0_counting_p(Blks, B, Nb, Hnm, K, T0M) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Tm = xa_air_blk_term(al_at(Blks, B)),
            case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                al_truthy(xa_air_r5ub_ops_cnt_p(xa_air_term_args(Tm), Blks, Nb, Hnm, K, T0M))) of
                true -> true;
                false -> xa_air_r5ub_b0_counting_p(Blks, al_wrap((B + 1)), Nb, Hnm, K, T0M)
            end
    end.

% local
% -spec xa_air_r5ub_ops_cnt_p(any(), list(), integer(), any(), integer(), any()) -> any().
xa_air_r5ub_ops_cnt_p(Ops, Blks, Nb, Hnm, K, T0M) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(A)) =:= Hnm)) of
                true ->
                    As = xa_air_v_op_arg2(A),
                    Vn = xa_air_v_op_arg1(al_nth(K, As)),
                    case (maps:is_key(Vn, T0M) andalso
                        al_truthy(xa_air_r5ub_is_add_var_p(Blks, 0, Nb, maps:get(Vn, T0M, nil)))) of
                        true -> true;
                        false -> xa_air_r5ub_ops_cnt_p(al_cdr(Ops), Blks, Nb, Hnm, K, T0M)
                    end;
                false -> xa_air_r5ub_ops_cnt_p(al_cdr(Ops), Blks, Nb, Hnm, K, T0M)
            end
    end.

%% True when `fn` contains `l.shr` (unsigned 64-bit shift used by x86-64 AVX2 u64 loop vectorizer Mode 1/2,
%% which expects its counting `val (fix)` IV at `+8` to stay intact for `add $0xc0, jo` lowering).
% local
% -spec xa_air_r5ub_has_ushr_p(list(), integer(), integer()) -> any().
xa_air_r5ub_has_ushr_p(Blks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            case al_truthy(xa_air_r5ub_iv_has_ushr(Iv, 0, al_len(Iv))) of
                true -> true;
                false -> xa_air_r5ub_has_ushr_p(Blks, al_wrap((B + 1)), Nb)
            end
    end.

% local
% -spec xa_air_r5ub_iv_has_ushr(list(), integer(), integer()) -> any().
xa_air_r5ub_iv_has_ushr(Iv, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case (al_str(xa_air_inst_op(al_at(Iv, I))) =:= "l.shr") of
            true -> true;
            false -> xa_air_r5ub_iv_has_ushr(Iv, al_wrap((I + 1)), N)
        end
    end.

%% Verify EVERY use of `pnm` across ALL instructions & terminators in `blks` is ONLY:
%%  (1) instruction `vb-i` in `hbid` (`vb = (l.val.bits pnm)`), OR
%%  (2) arg index `k` of a `(blk-ref hnm ...)` targeting `hnm` (never any other inst, arg index, or non-`hnm` target!).
% local
% -spec xa_air_r5ub_inv_uses_ok(list(), integer(), integer(), integer(), any(), integer(), integer(), any()) -> any().
xa_air_r5ub_inv_uses_ok(Blks, B, Nb, Hbid, Hnm, K, VbI, Pnm) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            case (al_truthy(xa_air_r5ub_iu_iv(Iv, 0, al_len(Iv), (B =:= Hbid), VbI, Pnm)) andalso
                ((Tm =:= nil orelse Tm =:= []) orelse
                    al_truthy(xa_air_r5ub_iu_ops(xa_air_term_args(Tm), Hnm, K, Pnm)))) of
                true -> xa_air_r5ub_inv_uses_ok(Blks, al_wrap((B + 1)), Nb, Hbid, Hnm, K, VbI, Pnm);
                false -> nil
            end
    end.

% local
% -spec xa_air_r5ub_iu_iv(list(), integer(), integer(), any(), integer(), any()) -> any().
xa_air_r5ub_iu_iv(Iv, I, N, IsH, VbI, Pnm) ->
    case (I >= N) of
        true -> true;
        false -> case (al_truthy(IsH) andalso (I =:= VbI)) of
            true -> xa_air_r5ub_iu_iv(Iv, al_wrap((I + 1)), N, IsH, VbI, Pnm);
            false -> case al_truthy(xa_air_r5ub_ops_has_var(xa_air_inst_args(al_at(Iv, I)), Pnm)) of
                true -> nil;
                false -> xa_air_r5ub_iu_iv(Iv, al_wrap((I + 1)), N, IsH, VbI, Pnm)
            end
        end
    end.

% local
% -spec xa_air_r5ub_iu_ops(any(), any(), integer(), any()) -> any().
xa_air_r5ub_iu_ops(Ops, Hnm, K, Pnm) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= var) andalso (xa_air_v_op_arg1(A) =:= Pnm)) of
                true -> nil;
                false -> case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(A)) =:= Hnm)) of
                    true -> case al_truthy(xa_air_r5ub_iu_bargs(xa_air_v_op_arg2(A), 0, K, Pnm)) of
                        true -> xa_air_r5ub_iu_ops(al_cdr(Ops), Hnm, K, Pnm);
                        false -> nil
                    end;
                    false -> case (Tg =:= 'blk-ref') of
                        true -> case al_truthy(xa_air_r5ub_ops_has_var(xa_air_v_op_arg2(A), Pnm)) of
                            true -> nil;
                            false -> xa_air_r5ub_iu_ops(al_cdr(Ops), Hnm, K, Pnm)
                        end;
                        false -> case (Tg =:= 'sw-arm') of
                            true -> nil;
                            false -> xa_air_r5ub_iu_ops(al_cdr(Ops), Hnm, K, Pnm)
                        end
                    end
                end
            end
    end.

% local
% -spec xa_air_r5ub_iu_bargs(any(), integer(), integer(), any()) -> any().
xa_air_r5ub_iu_bargs(As, I, K, Pnm) ->
    case (As =:= nil orelse As =:= []) of
        true -> true;
        false -> case ((not (I =:= K)) andalso
            (xa_air_v_op_tag(al_car(As)) =:= var) andalso
            (xa_air_v_op_arg1(al_car(As)) =:= Pnm)) of
            true -> nil;
            false -> xa_air_r5ub_iu_bargs(al_cdr(As), al_wrap((I + 1)), K, Pnm)
        end
    end.

% local
% -spec xa_air_r5ub_find_ps(any(), list(), integer(), integer(), any(), any(), integer(), list(), any(), any(), any()) -> any().
xa_air_r5ub_find_ps(Fn, Blks, B, Nb, Bnm, Ps, K, Iv, Idom, UcM, T0M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false ->
            P = al_car(Ps),
            Pnm = xa_air_v_param_name(P),
            Ty = al_str(xa_air_v_param_type(P)),
            IsFix = case (Ty =:= "val") of
                true ->
                    case (xa_list_len(P) >= 3) of true -> xa_air_r5sb_has_fix_p(al_nth(2, P)); false -> nil end;
                false -> nil
            end,
            Vb = case al_truthy(IsFix) of
                true -> xa_air_r5ub_find_vb(Iv, 0, al_len(Iv), Pnm);
                false -> nil
            end,
            case ((not (Vb =:= nil orelse Vb =:= [])) andalso
                al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_put(#{}, Pnm, true)))) of
                true ->
                    Ip = case ((B > 0) andalso al_truthy(xa_air_r5ub_inv_uses_ok(Blks, 0, Nb, B, Bnm, K, al_nth(0, Vb), Pnm))) of
                        true -> xa_air_r5ub_inv_pre(Blks, 0, Nb, B, Bnm, K, Pnm, Idom, nil);
                        false -> bad
                    end,
                    case ((not (Ip =:= nil orelse Ip =:= [])) andalso
                        (not (Ip =:= bad)) andalso
                        al_truthy(xa_air_r1_dom_p(al_car(Ip), B, Idom, Nb))) of
                        true -> [B, K, Pnm, al_nth(0, Vb), al_nth(1, Vb), Ip];
                        false -> case ((maps:get(Pnm, UcM, nil) =:= 1) andalso
                            al_truthy(xa_air_r5ub_edges_ok(Blks, 0, Nb, B, Bnm, K, Idom, T0M)) andalso
                            ((not al_truthy(xa_air_r5ub_b0_counting_p(Blks, 0, Nb, Bnm, K, T0M))) orelse
                                ((B > 0) andalso (not al_truthy(xa_air_r5ub_has_ushr_p(Blks, 0, Nb)))))) of
                            true -> [B, K, Pnm, al_nth(0, Vb), al_nth(1, Vb), nil];
                            false -> xa_air_r5ub_find_ps(Fn, Blks, B, Nb, Bnm, al_cdr(Ps), al_wrap((K + 1)), Iv, Idom, UcM, T0M)
                        end
                    end;
                false -> xa_air_r5ub_find_ps(Fn, Blks, B, Nb, Bnm, al_cdr(Ps), al_wrap((K + 1)), Iv, Idom, UcM, T0M)
            end
    end.

%% Rewrite edges targeting `hnm` at param `k`: `tag0` `l.fix.word` passes `w` directly; preheader `val` inserts `l.val.bits`!
% local
% -spec xa_air_r5ub_rw_ops(any(), any(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ub_rw_ops(Ops, Hnm, K, T0M, Vt, Taken, InsAcc, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> [lists:reverse(Acc), lists:reverse(InsAcc), Taken];
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(A)) =:= Hnm)) of
                true -> As = xa_air_v_op_arg2(A),
                Vn = xa_air_v_op_arg1(al_nth(K, As)),
                case maps:is_key(Vn, T0M) of
                    true ->
                        xa_air_r5ub_rw_ops(
                            al_cdr(Ops),
                            Hnm,
                            K,
                            T0M,
                            Vt,
                            Taken,
                            InsAcc,
                            al_cons(['blk-ref', Hnm, xa_air_r4uf_set_nth(As, K, [var, maps:get(Vn, T0M, nil)], 0, nil)], Acc)
                        );
                    false ->
                        Bn = xa_air_opt_loop_fresh_blk("_r5ub_", "", al_len(Taken), Vt, Taken),
                        Bi = xa_air_mk_inst([[Bn, "i64"]], "l.val.bits", [[var, Vn]], nil, nil, nil),
                        xa_air_r5ub_rw_ops(
                            al_cdr(Ops),
                            Hnm,
                            K,
                            T0M,
                            Vt,
                            al_put(Taken, Bn, true),
                            al_cons(Bi, InsAcc),
                            al_cons(['blk-ref', Hnm, xa_air_r4uf_set_nth(As, K, [var, Bn], 0, nil)], Acc)
                        )
                end;
                false -> xa_air_r5ub_rw_ops(al_cdr(Ops), Hnm, K, T0M, Vt, Taken, InsAcc, al_cons(A, Acc))
            end
    end.

% local
% -spec xa_air_r5ub_drop_idx(list(), integer(), integer(), integer(), any()) -> any().
xa_air_r5ub_drop_idx(Iv, I, N, DropI, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_air_r5ub_drop_idx(
                Iv,
                al_wrap((I + 1)),
                N,
                DropI,
                case (I =:= DropI) of
                    true -> Acc;
                    false -> al_cons(al_at(Iv, I), Acc)
                end
            )
    end.

% local
% -spec xa_air_r5ub_rw_blks(list(), integer(), integer(), integer(), any(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ub_rw_blks(Blks, B, Nb, Hbid, Hnm, K, VbI, Vbnm, T0M, Vt, Taken, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blks, B),
            Iv0 = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Iv1 = case (B =:= Hbid) of
                true -> xa_air_r5ub_drop_idx(Iv0, 0, al_len(Iv0), VbI, nil);
                false -> Iv0
            end,
            Ps1 = case (B =:= Hbid) of
                true -> xa_air_r4uf_set_nth(xa_air_blk_params(Blk), K, [Vbnm, "i64"], 0, nil);
                false -> xa_air_blk_params(Blk)
            end,
            Rr = case (Tm =:= nil orelse Tm =:= []) of
                true -> [nil, nil, Taken];
                false -> xa_air_r5ub_rw_ops(xa_air_term_args(Tm), Hnm, K, T0M, Vt, Taken, nil, nil)
            end,
            Iv2 = case al_null(al_nth(1, Rr)) of
                true -> Iv1;
                false -> xa_air_list_to_vec(xa_append_fast(lists:reverse(xa_air_opt_gvn_prefix(Iv1, 0, al_len(Iv1), nil)), al_nth(1, Rr)))
            end,
            Tm1 = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_mk_term(xa_air_term_op(Tm), al_nth(0, Rr), xa_air_term_src(Tm), xa_air_term_attrs(Tm))
            end,
            Nbk = xa_air_mk_blk(B, xa_air_blk_name(Blk), Ps1, Iv2, Tm1, xa_air_blk_attrs(Blk)),
            xa_air_r5ub_rw_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Hbid,
                Hnm,
                K,
                VbI,
                Vbnm,
                T0M,
                Vt,
                al_nth(2, Rr),
                al_cons(Nbk, Acc)
            )
    end.

% local
% -spec xa_air_r5ub_param_vars(any(), integer(), integer(), any(), any()) -> any().
xa_air_r5ub_param_vars(Ps, K, I, RepOp, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_r5ub_param_vars(
                al_cdr(Ps),
                K,
                al_wrap((I + 1)),
                RepOp,
                al_cons(case (I =:= K) of
                    true -> RepOp;
                    false -> [var, xa_air_v_param_name(al_car(Ps))]
                end, Acc)
            )
    end.

% local
% -spec xa_air_r5ub_fresh_ps(any(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ub_fresh_ps(Ps, K, I, Vbnm, Vt, Taken, PsAcc, SubM) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [lists:reverse(PsAcc), SubM, Taken];
        false ->
            P = al_car(Ps),
            Nm = xa_air_v_param_name(P),
            case (I =:= K) of
                true ->
                    xa_air_r5ub_fresh_ps(
                        al_cdr(Ps),
                        K,
                        al_wrap((I + 1)),
                        Vbnm,
                        Vt,
                        Taken,
                        al_cons([Vbnm, "i64"], PsAcc),
                        SubM
                    );
                false ->
                    Nn = xa_air_opt_loop_fresh_blk("_r5lp_", "", I, Vt, Taken),
                    Np = case (xa_list_len(P) >= 3) of
                        true -> [Nn, al_nth(1, P), al_nth(2, P)];
                        false -> [Nn, al_nth(1, P)]
                    end,
                    xa_air_r5ub_fresh_ps(
                        al_cdr(Ps),
                        K,
                        al_wrap((I + 1)),
                        Vbnm,
                        Vt,
                        al_put(Taken, Nn, true),
                        al_cons(Np, PsAcc),
                        al_put(SubM, Nm, [var, Nn])
                    )
            end
    end.

%% If `hbid == 0`, split a tiny entry preheader `pre0(fn-params) -> jump loop0(..., l.val.bits(p_k), ...)` and give
%% `loop0` fresh block-param names (updating all uses in `loop0..end` via `sub-m`, zero duplicate SSA defs!).
% local
% -spec xa_air_r5ub_apply(any(), list(), integer(), any(), any()) -> any().
xa_air_r5ub_apply(Fn, Blks, Nb, Hit, T0M) ->
    Hbid = al_nth(0, Hit),
    K = al_nth(1, Hit),
    Pnm = al_nth(2, Hit),
    VbI = al_nth(3, Hit),
    Vbnm = al_nth(4, Hit),
    Ip = al_nth(5, Hit),
    Vt = xa_air_fn_valtbl(Fn),
    Bi = xa_air_fn_blkidx(Fn),
    Hnm = al_str(xa_air_blk_name(al_at(Blks, Hbid))),
    case (not (Ip =:= nil orelse Ip =:= [])) of
        true -> PreIns = xa_air_mk_inst([[Vbnm, "i64"]], "l.val.bits", [[var, al_cdr(Ip)]], nil, nil, nil),
        xa_air_opt_l_cfg_dce(
            xa_air_opt_rebuild_fn(
                Fn,
                xa_air_r5ub_hoist_inv_blks(Blks, 0, Nb, Hbid, Hnm, K, VbI, al_car(Ip), PreIns, nil)
            )
        );
        false -> case (Hbid > 0) of
            true -> xa_air_opt_l_cfg_dce(
                xa_air_opt_rebuild_fn(
                    Fn,
                    xa_air_r5ub_rw_blks(Blks, 0, Nb, Hbid, Hnm, K, VbI, Vbnm, T0M, Vt, #{}, nil)
                )
            );
            false -> B0 = al_at(Blks, 0),
            Ps0 = xa_air_blk_params(B0),
            Fp = xa_air_r5ub_fresh_ps(Ps0, K, 0, Vbnm, Vt, #{}, nil, #{}),
            LpPs = al_nth(0, Fp),
            SubM = al_nth(1, Fp),
            Tk0 = al_nth(2, Fp),
            case ((al_len(SubM) > 0) andalso (not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, SubM)))) of
                true -> Fn;
                false ->
                    PreNm = xa_air_opt_loop_fresh_blk("_r5pre_", "", 0, Bi, #{}),
                    PbNm = xa_air_opt_loop_fresh_blk("_r5pb_", "", 0, Vt, Tk0),
                    PreI = xa_air_mk_inst([[PbNm, "i64"]], "l.val.bits", [[var, Pnm]], nil, nil, nil),
                    PreArgs = xa_air_r5ub_param_vars(Ps0, K, 0, [var, PbNm], nil),
                    PreBlk = xa_air_mk_blk(
                        0,
                        PreNm,
                        Ps0,
                        xa_air_list_to_vec([PreI]),
                        xa_air_mk_term("jump", [['blk-ref', Hnm, PreArgs]], nil, nil),
                        nil
                    ),
                    B1 = xa_air_r5ub_rw_blks(Blks, 0, Nb, 0, Hnm, K, VbI, Vbnm, T0M, Vt, al_put(Tk0, PbNm, true), nil),
                    B1s = case (al_len(SubM) =:= 0) of
                        true -> B1;
                        false -> xa_air_r5_sub_blks(B1, 0, Nb, SubM, nil)
                    end,
                    H0 = al_at(B1s, 0),
                    Nh0 = xa_air_mk_blk(
                        0,
                        xa_air_blk_name(H0),
                        LpPs,
                        xa_air_blk_insts(H0),
                        xa_air_blk_term(H0),
                        xa_air_blk_attrs(H0)
                    ),
                    B2 = xa_air_r2_apply_edits(B1s, 0, Nb, al_put(#{}, 0, Nh0), nil),
                    All = xa_air_list_to_vec(al_cons(PreBlk, lists:reverse(xa_air_opt_gvn_prefix(B2, 0, Nb, nil)))),
                    xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, All))
            end
        end
    end.

% local
% -spec xa_air_r5ub_rounds(any(), integer()) -> any().
xa_air_r5ub_rounds(Fn, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case ((Nb < 2) orelse
                (not al_truthy(xa_air_r5_has_lh_p(Blks, 0, Nb))) orelse
                (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
                true -> Fn;
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    Pri = xa_air_opt_blks_pri(Blks, Bi),
                    Rpo = al_nth(1, Pri),
                    Idom = al_nth(2, Pri),
                    case (not (xa_list_len(Rpo) =:= Nb)) of
                        true -> Fn;
                        false ->
                            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                            UcM = xa_air_r5_uc_blks(Blks, 0, Nb, #{}),
                            T0M = xa_air_r5ub_tag0_fws(Blks, 0, Nb, #{}),
                            Hit = xa_air_r5ub_find(Fn, Blks, 0, Nb, Idom, It, UcM, T0M),
                            case (Hit =:= nil orelse Hit =:= []) of
                                true -> Fn;
                                false ->
                                    F1 = xa_air_r5ub_apply(Fn, Blks, Nb, Hit, T0M),
                                    case (F1 =:= Fn) of
                                        true -> Fn;
                                        false -> xa_air_r5ub_rounds(F1, al_wrap((Rem - 1)))
                                    end
                            end
                    end
            end
    end.

xa_air_opt_r5_unbox_bits_lh_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            F1 = xa_air_r5ub_rounds(Fn, 4),
            case (F1 =:= Fn) of
                true -> Fn;
                false -> xa_air_opt_l_fn_core(F1)
            end
    end.

% local
% -spec xa_air_r5ai_find_uses(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ai_find_uses(Blks, B, Nb, Ivnm, AddM, CmpM, IncM, Bad) ->
    case (al_truthy(Bad) orelse (B >= Nb)) of
        true -> [(not al_truthy(Bad)), AddM, CmpM, IncM];
        false ->
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            Tbad = ((not (Tm =:= nil orelse Tm =:= [])) andalso
                maps:is_key(Ivnm, xa_air_r4_collect_vars_ops(xa_air_term_args(Tm), #{}))),
            case al_truthy(Tbad) of
                true -> [nil, AddM, CmpM, IncM];
                false ->
                    R = xa_air_r5ai_iv_uses(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), Ivnm, AddM, CmpM, IncM),
                    xa_air_r5ai_find_uses(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Ivnm,
                        al_nth(1, R),
                        al_nth(2, R),
                        al_nth(3, R),
                        (not al_truthy(al_nth(0, R)))
                    )
            end
    end.

% local
% -spec xa_air_r5ai_iv_uses(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r5ai_iv_uses(Iv, I, N, Ivnm, AddM, CmpM, IncM) ->
    case (I >= N) of
        true -> [true, AddM, CmpM, IncM];
        false ->
            Ins = al_at(Iv, I),
            Vs = xa_air_r4_inst_vars(Ins, #{}),
            case (not maps:is_key(Ivnm, Vs)) of
                true -> xa_air_r5ai_iv_uses(Iv, al_wrap((I + 1)), N, Ivnm, AddM, CmpM, IncM);
                false ->
                    Op = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    D = xa_air_r4_one_dst(Ins),
                    case ((Op =:= "l.ge") andalso
                        (not (D =:= nil orelse D =:= [])) andalso
                        al_null(xa_air_inst_facts(Ins)) andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, As)) =:= Ivnm) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                        true -> xa_air_r5ai_iv_uses(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            Ivnm,
                            AddM,
                            al_put(CmpM, D, xa_air_v_op_arg1(al_nth(1, As))),
                            IncM
                        );
                        false -> case ((Op =:= "l.add") andalso
                            (not (D =:= nil orelse D =:= [])) andalso
                            al_null(xa_air_inst_facts(Ins)) andalso
                            (xa_list_len(As) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                            (xa_air_v_op_arg1(al_nth(0, As)) =:= Ivnm) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(al_nth(1, As)) =:= 8)) of
                            true -> xa_air_r5ai_iv_uses(Iv, al_wrap((I + 1)), N, Ivnm, AddM, CmpM, al_put(IncM, D, true));
                            false -> case ((Op =:= "l.add") andalso
                                (not (D =:= nil orelse D =:= [])) andalso
                                al_null(xa_air_inst_facts(Ins)) andalso
                                (xa_list_len(As) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                                ((xa_air_v_op_arg1(al_nth(0, As)) =:= Ivnm) orelse (xa_air_v_op_arg1(al_nth(1, As)) =:= Ivnm))) of
                                true -> Other = case (xa_air_v_op_arg1(al_nth(0, As)) =:= Ivnm) of
                                    true -> xa_air_v_op_arg1(al_nth(1, As));
                                    false -> xa_air_v_op_arg1(al_nth(0, As))
                                end,
                                xa_air_r5ai_iv_uses(Iv, al_wrap((I + 1)), N, Ivnm, al_put(AddM, D, Other), CmpM, IncM);
                                false -> [nil, AddM, CmpM, IncM]
                            end
                        end
                    end
            end
    end.

%% Verify every var `a` in `add-m` has `uc[a] == 1` and its sole use is `(l.sar a 3)` (collecting `sar-m: sar-dst -> a`),
%% AND every var in `inc-m` is ONLY passed as backedge arg `k` to `H`, AND all `add-m` share one `base-vb`, all `cmp-m` share one `lim-vb`!
% local
xa_air_r5ai_same_val(Ks, M, Val) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Val;
        false -> case (Val =:= nil orelse Val =:= []) of
            true -> xa_air_r5ai_same_val(al_cdr(Ks), M, maps:get(al_car(Ks), M, nil));
            false -> case (maps:get(al_car(Ks), M, nil) =:= Val) of
                true -> xa_air_r5ai_same_val(al_cdr(Ks), M, Val);
                false -> nil
            end
        end
    end.

% local
% -spec xa_air_r5ai_scan_sars(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r5ai_scan_sars(Blks, B, Nb, AddM, UcM, Sars) ->
    case (B >= Nb) of
        true -> Sars;
        false ->
            xa_air_r5ai_scan_sars(
                Blks,
                al_wrap((B + 1)),
                Nb,
                AddM,
                UcM,
                xa_air_r5ai_ss_iv(
                    xa_air_blk_insts(al_at(Blks, B)),
                    0,
                    al_len(xa_air_blk_insts(al_at(Blks, B))),
                    AddM,
                    UcM,
                    Sars
                )
            )
    end.

% local
% -spec xa_air_r5ai_ss_iv(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r5ai_ss_iv(Iv, I, N, AddM, UcM, Sars) ->
    case (I >= N) of
        true -> Sars;
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            As = xa_air_inst_args(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                (al_str(xa_air_inst_op(Ins)) =:= "l.sar") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), AddM) andalso
                (maps:get(xa_air_v_op_arg1(al_nth(0, As)), UcM, nil) =:= 1) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                true ->
                    xa_air_r5ai_ss_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        AddM,
                        UcM,
                        al_put(Sars, D, xa_air_v_op_arg1(al_nth(0, As)))
                    );
                false -> xa_air_r5ai_ss_iv(Iv, al_wrap((I + 1)), N, AddM, UcM, Sars)
            end
    end.

%% Verify EVERY edge into `H` is either: (a) a backedge (dominated by `H`) passing a var in `inc-m` (with `uc == 1`),
%% OR (b) the single non-backedge preheader `pre` passing a `var` `init-vb` (proven ranged-fix `l.val.bits`)!
%% Also collects `be-incs` (the exact subset of `inc-m` consumed by backedges) so callers verify EVERY `(l.add iv 8)`
%% in `inc-m` is exclusively a backedge increment and never escapes to an early exit or side computation!
% local
% -spec xa_air_r5ai_check_edges(list(), integer(), integer(), integer(), any(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ai_check_edges(Blks, B, Nb, Hbid, Hnm, K, Idom, IncM, UcM, PreAcc, BeIncs) ->
    case (B >= Nb) of
        true -> al_cons(PreAcc, BeIncs);
        false ->
            Tm = xa_air_blk_term(al_at(Blks, B)),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> xa_air_r5ai_check_edges(Blks, al_wrap((B + 1)), Nb, Hbid, Hnm, K, Idom, IncM, UcM, PreAcc, BeIncs);
                false ->
                    R = xa_air_r5ai_ce_ops(xa_air_term_args(Tm), B, Hbid, Hnm, K, Idom, Nb, IncM, UcM, PreAcc, BeIncs),
                    case (R =:= bad) of
                        true -> bad;
                        false ->
                            xa_air_r5ai_check_edges(
                                Blks,
                                al_wrap((B + 1)),
                                Nb,
                                Hbid,
                                Hnm,
                                K,
                                Idom,
                                IncM,
                                UcM,
                                al_car(R),
                                al_cdr(R)
                            )
                    end
            end
    end.

% local
% -spec xa_air_r5ai_ce_ops(any(), integer(), integer(), any(), integer(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_r5ai_ce_ops(Ops, B, Hbid, Hnm, K, Idom, Nb, IncM, UcM, PreAcc, BeIncs) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> al_cons(PreAcc, BeIncs);
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(A)) =:= Hnm)) of
                true -> As = xa_air_v_op_arg2(A),
                case (K >= xa_list_len(As)) of
                    true -> bad;
                    false ->
                        Op = al_nth(K, As),
                        Otg = xa_air_v_op_tag(Op),
                        case al_truthy(xa_air_r1_dom_p(Hbid, B, Idom, Nb)) of
                            true -> case ((Otg =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(Op), IncM) andalso
                                (maps:get(xa_air_v_op_arg1(Op), UcM, nil) =:= 1)) of
                                true ->
                                    xa_air_r5ai_ce_ops(
                                        al_cdr(Ops),
                                        B,
                                        Hbid,
                                        Hnm,
                                        K,
                                        Idom,
                                        Nb,
                                        IncM,
                                        UcM,
                                        PreAcc,
                                        al_put(BeIncs, xa_air_v_op_arg1(Op), true)
                                    );
                                false -> bad
                            end;
                            false -> case ((not (PreAcc =:= nil orelse PreAcc =:= [])) orelse
                                (not ((Otg =:= var) orelse
                                    ((Otg =:= 'imm-i') andalso
                                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(Op))) andalso
                                        (xa_air_v_op_arg1(Op) >= -17179869184) andalso
                                        (xa_air_v_op_arg1(Op) =< 17179869184) andalso
                                        ((xa_air_v_op_arg1(Op) band 7) =:= 0))))) of
                                true -> bad;
                                false -> xa_air_r5ai_ce_ops(al_cdr(Ops), B, Hbid, Hnm, K, Idom, Nb, IncM, UcM, al_cons(B, Op), BeIncs)
                            end
                        end
                end;
                false -> case (Tg =:= 'sw-arm') of
                    true -> bad;
                    false -> xa_air_r5ai_ce_ops(al_cdr(Ops), B, Hbid, Hnm, K, Idom, Nb, IncM, UcM, PreAcc, BeIncs)
                end
            end
    end.

%% Map `vb -> t` for every `vb = (l.val.bits p)` where `p` is a ranged-fix `[-2^31, 2^31-1]` param (in `i32f-m`)!
%% Collect `i64` vars proven to be multiples of 8 (`low3 == 0`) strictly within `[-2^48, 2^48]` (so `base + lim`
%% and `iv + 8` NEVER wrap signed 64-bit!):
%%  (1) `(l.val.bits p)` for `ranged-fix` `p` in `[-2^45, 2^45]` (`[-2^48, 2^48]`),
%%  (2) `(l.shl x 3)` for `x` proven `sext/zext(i32)` (`[-2^31, 2^32-1]` -> `[-2^34, 2^35-8]`),
%%  (3) `(l.add/sub a b)` of two `s32x8` vars or `s32x8` + small mult-of-8 imm `|K8| <= 1048576` (`[-2^36, 2^36]`),
%%  (4) `(l.val.bits fw)` where `fw = (l.fix.word w) (attr tag0 t)` and `w` is already in `rfv-m`!
% local
% -spec xa_air_r5ai_rfix_rpo(any(), list(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ai_rfix_rpo(Rpo, Blks, Vt, I32fM, S32M, Sx8M, FwM, M) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> M;
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, al_car(Rpo))),
            R = xa_air_r5ai_rfv_iv(Iv, 0, al_len(Iv), Vt, I32fM, S32M, Sx8M, FwM, M),
            xa_air_r5ai_rfix_rpo(
                al_cdr(Rpo),
                Blks,
                Vt,
                I32fM,
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R)
            )
    end.

% local
% -spec xa_air_r5ai_rfv_iv(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ai_rfv_iv(Iv, I, N, Vt, I32fM, S32M, Sx8M, FwM, M) ->
    case (I >= N) of
        true -> [S32M, Sx8M, FwM, M];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            D = xa_air_r4_one_dst(Ins),
            As = xa_air_inst_args(Ins),
            case (D =:= nil orelse D =:= []) of
                true -> xa_air_r5ai_rfv_iv(Iv, al_wrap((I + 1)), N, Vt, I32fM, S32M, Sx8M, FwM, M);
                false -> case (((Op =:= "l.sext") orelse (Op =:= "l.zext")) andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                    (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                    (al_str(xa_air_v_op_type(al_nth(1, As), Vt)) =:= "i32")) of
                    true -> xa_air_r5ai_rfv_iv(Iv, al_wrap((I + 1)), N, Vt, I32fM, al_put(S32M, D, true), Sx8M, FwM, M);
                    false -> case ((Op =:= "l.shl") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), S32M) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                        true -> xa_air_r5ai_rfv_iv(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            Vt,
                            I32fM,
                            S32M,
                            al_put(Sx8M, D, true),
                            FwM,
                            al_put(M, D, true)
                        );
                        false -> case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                            (xa_list_len(As) =:= 2) andalso
                            al_truthy(begin
                                A0 = al_nth(0, As),
                                A1 = al_nth(1, As),
                                case ((xa_air_v_op_tag(A0) =:= var) andalso
                                    maps:is_key(xa_air_v_op_arg1(A0), Sx8M) andalso
                                    (xa_air_v_op_tag(A1) =:= var) andalso
                                    maps:is_key(xa_air_v_op_arg1(A1), Sx8M)) of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        case case (xa_air_v_op_tag(A0) =:= var) of
                                            true ->
                                                case maps:is_key(xa_air_v_op_arg1(A0), Sx8M) of
                                                    true ->
                                                        case (xa_air_v_op_tag(A1) =:= 'imm-i') of
                                                            true ->
                                                                case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A1))) of
                                                                    true ->
                                                                        ((xa_air_v_op_arg1(A1) >= -1048576) andalso
                                                                            (xa_air_v_op_arg1(A1) =< 1048576) andalso
                                                                            ((xa_air_v_op_arg1(A1) band 7) =:= 0));
                                                                    false -> nil
                                                                end;
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end of
                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                            _ ->
                                                case (xa_air_v_op_tag(A1) =:= var) of
                                                    true ->
                                                        case maps:is_key(xa_air_v_op_arg1(A1), Sx8M) of
                                                            true ->
                                                                case (xa_air_v_op_tag(A0) =:= 'imm-i') of
                                                                    true ->
                                                                        case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A0))) of
                                                                            true ->
                                                                                ((xa_air_v_op_arg1(A0) >= -1048576) andalso
                                                                                    (xa_air_v_op_arg1(A0) =< 1048576) andalso
                                                                                    ((xa_air_v_op_arg1(A0) band 7) =:= 0));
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
                            end)) of
                            true -> xa_air_r5ai_rfv_iv(Iv, al_wrap((I + 1)), N, Vt, I32fM, S32M, Sx8M, FwM, al_put(M, D, true));
                            false -> case ((Op =:= "l.fix.word") andalso
                                (xa_list_len(As) =:= 1) andalso
                                (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(al_car(As)), M) andalso
                                al_truthy(xa_air_r5ub_tag0_true_p(xa_air_inst_attrs(Ins)))) of
                                true -> xa_air_r5ai_rfv_iv(Iv, al_wrap((I + 1)), N, Vt, I32fM, S32M, Sx8M, al_put(FwM, D, true), M);
                                false -> case ((Op =:= "l.val.bits") andalso
                                    (xa_list_len(As) =:= 1) andalso
                                    (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                                    (maps:is_key(xa_air_v_op_arg1(al_car(As)), I32fM) orelse
                                        maps:is_key(xa_air_v_op_arg1(al_car(As)), FwM))) of
                                    true -> xa_air_r5ai_rfv_iv(Iv, al_wrap((I + 1)), N, Vt, I32fM, S32M, Sx8M, FwM, al_put(M, D, true));
                                    false -> xa_air_r5ai_rfv_iv(Iv, al_wrap((I + 1)), N, Vt, I32fM, S32M, Sx8M, FwM, M)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Verify `hblk` exits on `(l.ge ivnm lim-vb)` and its false successor `body-id` (sole pred `hbid`, `body != exit`)
%% dominates EVERY block defining an increment in `inc-m` (proves `ivnm < lim-vb <= 2^48` before EVERY `ivnm + 8`,
%% so `ivnm + 8` can NEVER wrap signed 64-bit on any reachable backedge!).
% local
% -spec xa_air_r5ai_incs_dom_by(any(), any(), integer(), any(), integer()) -> any().
xa_air_r5ai_incs_dom_by(Ks, DbM, BodyId, Idom, Nb) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> Db = maps:get(al_car(Ks), DbM, nil),
        case ((not (Db =:= nil orelse Db =:= [])) andalso al_truthy(xa_air_r1_dom_p(BodyId, Db, Idom, Nb))) of
            true -> xa_air_r5ai_incs_dom_by(al_cdr(Ks), DbM, BodyId, Idom, Nb);
            false -> nil
        end
    end.

% local
% -spec xa_air_r5ai_guard_ok(any(), integer(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_r5ai_guard_ok(Hblk, Hbid, CmpM, IncM, Bi, Pc, It, DbM, Idom, Nb) ->
    Tm = xa_air_blk_term(Hblk),
    case ((Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
        (not al_null(xa_air_term_attrs(Tm)))) of
        true -> nil;
        false ->
            Tas = xa_air_term_args(Tm),
            COk = ((xa_list_len(Tas) >= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_nth(0, Tas)), CmpM) andalso
                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')),
            Eid = case al_truthy(COk) of
                true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil);
                false -> nil
            end,
            Bid = case al_truthy(COk) of
                true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil);
                false -> nil
            end,
            case (not (Eid =:= nil orelse Eid =:= [])) of
                true ->
                    case (not (Bid =:= nil orelse Bid =:= [])) of
                        true ->
                            case (not (Bid =:= Eid)) of
                                true ->
                                    case (not (Bid =:= Hbid)) of
                                        true ->
                                            case (maps:get(Bid, Pc, nil) =:= 1) of
                                                true ->
                                                    case (not maps:is_key(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), It)) of
                                                        true ->
                                                            xa_air_r5ai_incs_dom_by(maps:keys(IncM), DbM, Bid, Idom, Nb);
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
            end
    end.

%% Verify an `lv-bce-fh` preheader `pblk` (branching on `lv_ok -> hnm`) explicitly checks at runtime:
%%  (1) `lim_vb + 8 > lim_vb` (so `lim_vb <= INT64_MAX - 8`, `iv + 8` can NEVER wrap while `iv < lim_vb`),
%%  (2) `(base_vb >> 3) >= 0` (so `0 <= base_vb >> 3 <= 2^60 - 1`, and `(base_vb >> 3) + (lim_vb >> 3) in [-2^60, 2^61-2]`),
%%  (3) `l.add.ovf (lim_vb - 1 - ((lim_vb - 1) & 7)) base_vb` has `ovf == 0` (so `base_vb + iv` NEVER overflows for any `0 <= iv < lim_vb`)!
%% When `init == 0` and both `base_vb, lim_vb` are `(l.val.bits fix)` (`low3 == 0`), this proves 100% wrap-free scaling!
% local
xa_air_r5ai_pre_ovf_ok(Pblk, Hnm, BaseVb, LimVb, Iop) ->
    Tm = xa_air_blk_term(Pblk),
    case ((Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
        (not (xa_air_v_op_tag(Iop) =:= 'imm-i')) orelse
        (not (xa_air_v_op_arg1(Iop) =:= 0))) of
        true -> nil;
        false ->
            Tas = xa_air_term_args(Tm),
            OkT = ((xa_list_len(Tas) >= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                (al_str(xa_air_v_op_arg1(al_nth(1, Tas))) =:= Hnm) andalso
                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref') andalso
                (not (al_str(xa_air_v_op_arg1(al_nth(2, Tas))) =:= Hnm))),
            case (not al_truthy(OkT)) of
                true -> nil;
                false ->
                    Iv = xa_air_blk_insts(Pblk),
                    St = xa_air_r5ai_pre_scan(Iv, 0, al_len(Iv), BaseVb, LimVb, #{}, nil, nil, nil, nil, nil, nil, nil, nil),
                    xa_air_r5ai_pre_conj_ok(xa_air_v_op_arg1(al_nth(0, Tas)), St)
            end
    end.

% local
% -spec xa_air_r5ai_pre_scan(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ai_pre_scan(Iv, I, N, Bvb, Lvb, Dm, Lc, Lm1, Rm, Xh, OvfZ, CGt, CGe, CNov) ->
    case (I >= N) of
        true -> [Dm, CGt, CGe, CNov];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            D = xa_air_r4_one_dst(Ins),
            Dm1 = case (D =:= nil orelse D =:= []) of
                true -> Dm;
                false -> al_put(Dm, D, Ins)
            end,
            case ((not (D =:= nil orelse D =:= [])) andalso
                (Op =:= "l.add") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, As)) =:= Lvb) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 8)) of
                true -> xa_air_r5ai_pre_scan(Iv, al_wrap((I + 1)), N, Bvb, Lvb, Dm1, D, Lm1, Rm, Xh, OvfZ, CGt, CGe, CNov);
                false -> case ((not (D =:= nil orelse D =:= [])) andalso
                    (Op =:= "l.gt") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (not (Lc =:= nil orelse Lc =:= [])) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                    (xa_air_v_op_arg1(al_nth(0, As)) =:= Lc) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) =:= Lvb)) of
                    true -> xa_air_r5ai_pre_scan(Iv, al_wrap((I + 1)), N, Bvb, Lvb, Dm1, Lc, Lm1, Rm, Xh, OvfZ, D, CGe, CNov);
                    false -> case ((not (D =:= nil orelse D =:= [])) andalso
                        (Op =:= "l.sub") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, As)) =:= Lvb) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) =:= 1)) of
                        true -> xa_air_r5ai_pre_scan(Iv, al_wrap((I + 1)), N, Bvb, Lvb, Dm1, Lc, D, Rm, Xh, OvfZ, CGt, CGe, CNov);
                        false -> case ((not (D =:= nil orelse D =:= [])) andalso
                            (Op =:= "l.and") andalso
                            (xa_list_len(As) =:= 2) andalso
                            (not (Lm1 =:= nil orelse Lm1 =:= [])) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                            (xa_air_v_op_arg1(al_nth(0, As)) =:= Lm1) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(al_nth(1, As)) =:= 7)) of
                            true -> xa_air_r5ai_pre_scan(Iv, al_wrap((I + 1)), N, Bvb, Lvb, Dm1, Lc, Lm1, D, Xh, OvfZ, CGt, CGe, CNov);
                            false -> case ((not (D =:= nil orelse D =:= [])) andalso
                                (Op =:= "l.sub") andalso
                                (xa_list_len(As) =:= 2) andalso
                                (not (Lm1 =:= nil orelse Lm1 =:= [])) andalso
                                (not (Rm =:= nil orelse Rm =:= [])) andalso
                                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(0, As)) =:= Lm1) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(1, As)) =:= Rm)) of
                                true -> xa_air_r5ai_pre_scan(Iv, al_wrap((I + 1)), N, Bvb, Lvb, Dm1, Lc, Lm1, Rm, D, OvfZ, CGt, CGe, CNov);
                                false -> case ((Op =:= "l.add.ovf") andalso
                                    (xa_list_len(Ds) =:= 2) andalso
                                    (xa_list_len(As) =:= 2) andalso
                                    (not (Xh =:= nil orelse Xh =:= [])) andalso
                                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                                    (((xa_air_v_op_arg1(al_nth(0, As)) =:= Xh) andalso (xa_air_v_op_arg1(al_nth(1, As)) =:= Bvb)) orelse
                                        ((xa_air_v_op_arg1(al_nth(0, As)) =:= Bvb) andalso (xa_air_v_op_arg1(al_nth(1, As)) =:= Xh)))) of
                                    true -> xa_air_r5ai_pre_scan(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        Bvb,
                                        Lvb,
                                        Dm1,
                                        Lc,
                                        Lm1,
                                        Rm,
                                        Xh,
                                        xa_air_v_param_name(al_nth(1, Ds)),
                                        CGt,
                                        CGe,
                                        CNov
                                    );
                                    false -> case ((not (D =:= nil orelse D =:= [])) andalso
                                        (Op =:= "l.zext") andalso
                                        (xa_list_len(As) =:= 2) andalso
                                        (not (OvfZ =:= nil orelse OvfZ =:= [])) andalso
                                        (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(1, As)) =:= OvfZ)) of
                                        true -> xa_air_r5ai_pre_scan(Iv, al_wrap((I + 1)), N, Bvb, Lvb, Dm1, Lc, Lm1, Rm, Xh, D, CGt, CGe, CNov);
                                        false -> case ((not (D =:= nil orelse D =:= [])) andalso
                                            (Op =:= "l.eq") andalso
                                            (xa_list_len(As) =:= 2) andalso
                                            (not (OvfZ =:= nil orelse OvfZ =:= [])) andalso
                                            (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                            (xa_air_v_op_arg1(al_nth(0, As)) =:= OvfZ) andalso
                                            (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                            (xa_air_v_op_arg1(al_nth(1, As)) =:= 0)) of
                                            true -> xa_air_r5ai_pre_scan(Iv, al_wrap((I + 1)), N, Bvb, Lvb, Dm1, Lc, Lm1, Rm, Xh, OvfZ, CGt, CGe, D);
                                            false -> case ((not (D =:= nil orelse D =:= [])) andalso
                                                (Op =:= "l.ge") andalso
                                                (xa_list_len(As) =:= 2) andalso
                                                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                                (xa_air_v_op_arg1(al_nth(1, As)) =:= 0) andalso
                                                al_truthy(begin
                                                    Si = maps:get(xa_air_v_op_arg1(al_nth(0, As)), Dm, nil),
                                                    ((not (Si =:= nil orelse Si =:= [])) andalso
                                                        (al_str(xa_air_inst_op(Si)) =:= "l.sar") andalso
                                                        (xa_list_len(xa_air_inst_args(Si)) =:= 2) andalso
                                                        (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(Si))) =:= var) andalso
                                                        (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Si))) =:= Bvb) andalso
                                                        (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Si))) =:= 'imm-i') andalso
                                                        (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Si))) =:= 3))
                                                end)) of
                                                true -> xa_air_r5ai_pre_scan(Iv, al_wrap((I + 1)), N, Bvb, Lvb, Dm1, Lc, Lm1, Rm, Xh, OvfZ, CGt, D, CNov);
                                                false -> xa_air_r5ai_pre_scan(Iv, al_wrap((I + 1)), N, Bvb, Lvb, Dm1, Lc, Lm1, Rm, Xh, OvfZ, CGt, CGe, CNov)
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

%% Collect all boolean atoms conjoined via `l.ne _ 0` / `l.and` / `l.zext` into `cond-v` (tail-recursive worklist).
% local
% -spec xa_air_r5ai_conj_wl(any(), any(), any(), integer()) -> any().
xa_air_r5ai_conj_wl(Wl, Dm, Seen, Fuel) ->
    case ((Wl =:= nil orelse Wl =:= []) orelse (Fuel =< 0)) of
        true -> Seen;
        false -> V = al_car(Wl),
        Rest = al_cdr(Wl),
        case maps:is_key(V, Seen) of
            true -> xa_air_r5ai_conj_wl(Rest, Dm, Seen, al_wrap((Fuel - 1)));
            false ->
                S1 = al_put(Seen, V, true),
                Ins = maps:get(V, Dm, nil),
                case (Ins =:= nil orelse Ins =:= []) of
                    true -> xa_air_r5ai_conj_wl(Rest, Dm, S1, al_wrap((Fuel - 1)));
                    false ->
                        Op = al_str(xa_air_inst_op(Ins)),
                        As = xa_air_inst_args(Ins),
                        case ((Op =:= "l.ne") andalso
                            (xa_list_len(As) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(al_nth(1, As)) =:= 0)) of
                            true -> xa_air_r5ai_conj_wl(al_cons(xa_air_v_op_arg1(al_nth(0, As)), Rest), Dm, S1, al_wrap((Fuel - 1)));
                            false -> case ((Op =:= "l.zext") andalso
                                (xa_list_len(As) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                                true -> xa_air_r5ai_conj_wl(al_cons(xa_air_v_op_arg1(al_nth(1, As)), Rest), Dm, S1, al_wrap((Fuel - 1)));
                                false -> case ((Op =:= "l.and") andalso
                                    (xa_list_len(As) =:= 2) andalso
                                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                    (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                                    true -> xa_air_r5ai_conj_wl(
                                        [xa_air_v_op_arg1(al_nth(0, As)) | al_cons(xa_air_v_op_arg1(al_nth(1, As)), Rest)],
                                        Dm,
                                        S1,
                                        al_wrap((Fuel - 1))
                                    );
                                    false -> xa_air_r5ai_conj_wl(Rest, Dm, S1, al_wrap((Fuel - 1)))
                                end
                            end
                        end
                end
        end
    end.

% local
xa_air_r5ai_pre_conj_ok(CondV, St) ->
    Dm = al_nth(0, St),
    CGt = al_nth(1, St),
    CGe = al_nth(2, St),
    CNov = al_nth(3, St),
    case ((CGt =:= nil orelse CGt =:= []) orelse
        (CGe =:= nil orelse CGe =:= []) orelse
        (CNov =:= nil orelse CNov =:= [])) of
        true -> nil;
        false ->
            Atoms = xa_air_r5ai_conj_wl([CondV], Dm, #{}, 24),
            (maps:is_key(CGt, Atoms) andalso maps:is_key(CGe, Atoms) andalso maps:is_key(CNov, Atoms))
    end.

%% Require EITHER strict `ranged-fix` (`[-2^48, 2^48]`) for `base-vb`, `lim-vb`, `init-vb`, OR an explicit
%% `lv-bce-fh` preheader checking `lim+8 > lim && base>>3 >= 0 && ovf(base + last_iv) == 0` with `init == 0`
%% and both `base-vb, lim-vb` proven `(l.val.bits fix)` (`low3 == 0`)!
% local
% -spec xa_air_r5ai_find(any(), list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ai_find(Fn, Blks, B, Nb, Bi, Pc, Idom, It, UcM, DbM, RfvM, FixvM) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blks, B),
            At = xa_air_blk_attrs(Blk),
            Bnm = al_str(xa_air_blk_name(Blk)),
            case ((B =:= 0) orelse
                (not al_truthy(xa_air_v_has_attr_p(At, "loop-header"))) orelse
                al_truthy(xa_air_v_has_attr_p(At, "handler")) orelse
                maps:is_key(Bnm, It)) of
                true -> xa_air_r5ai_find(Fn, Blks, al_wrap((B + 1)), Nb, Bi, Pc, Idom, It, UcM, DbM, RfvM, FixvM);
                false ->
                    Hit = xa_air_r5ai_try_ps(
                        Fn,
                        Blks,
                        B,
                        Nb,
                        Bnm,
                        xa_air_blk_params(Blk),
                        0,
                        Bi,
                        Pc,
                        Idom,
                        It,
                        UcM,
                        DbM,
                        RfvM,
                        FixvM
                    ),
                    case (not (Hit =:= nil orelse Hit =:= [])) of
                        true -> Hit;
                        false -> xa_air_r5ai_find(Fn, Blks, al_wrap((B + 1)), Nb, Bi, Pc, Idom, It, UcM, DbM, RfvM, FixvM)
                    end
            end
    end.

% local
% -spec xa_air_r5ai_try_ps(any(), list(), integer(), integer(), any(), any(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ai_try_ps(Fn, Blks, B, Nb, Bnm, Ps, K, Bi, Pc, Idom, It, UcM, DbM, RfvM, FixvM) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false ->
            P = al_car(Ps),
            Pnm = xa_air_v_param_name(P),
            Ty = al_str(xa_air_v_param_type(P)),
            case ((not (Ty =:= "i64")) orelse (xa_list_len(P) >= 3)) of
                true ->
                    xa_air_r5ai_try_ps(
                        Fn,
                        Blks,
                        B,
                        Nb,
                        Bnm,
                        al_cdr(Ps),
                        al_wrap((K + 1)),
                        Bi,
                        Pc,
                        Idom,
                        It,
                        UcM,
                        DbM,
                        RfvM,
                        FixvM
                    );
                false ->
                    Us = xa_air_r5ai_find_uses(Blks, 0, Nb, Pnm, #{}, #{}, #{}, nil),
                    AddM = al_nth(1, Us),
                    CmpM = al_nth(2, Us),
                    IncM = al_nth(3, Us),
                    BaseVb = case (al_truthy(al_nth(0, Us)) andalso
                        (al_len(AddM) > 0) andalso
                        (al_len(CmpM) > 0) andalso
                        (al_len(IncM) > 0)) of
                        true -> xa_air_r5ai_same_val(maps:keys(AddM), AddM, nil);
                        false -> nil
                    end,
                    LimVb = case (BaseVb =:= nil orelse BaseVb =:= []) of
                        true -> nil;
                        false -> xa_air_r5ai_same_val(maps:keys(CmpM), CmpM, nil)
                    end,
                    Sars = case (LimVb =:= nil orelse LimVb =:= []) of
                        true -> #{};
                        false -> xa_air_r5ai_scan_sars(Blks, 0, Nb, AddM, UcM, #{})
                    end,
                    ROk = ((not (LimVb =:= nil orelse LimVb =:= [])) andalso
                        maps:is_key(BaseVb, RfvM) andalso
                        maps:is_key(LimVb, RfvM)),
                    FOk = ((not (LimVb =:= nil orelse LimVb =:= [])) andalso
                        maps:is_key(BaseVb, FixvM) andalso
                        maps:is_key(LimVb, FixvM)),
                    Cer = case ((not (LimVb =:= nil orelse LimVb =:= [])) andalso
                        (al_len(Sars) =:= al_len(AddM)) andalso
                        (al_truthy(ROk) orelse al_truthy(FOk))) of
                        true -> xa_air_r5ai_check_edges(Blks, 0, Nb, B, Bnm, K, Idom, IncM, UcM, nil, #{});
                        false -> bad
                    end,
                    Pre = case ((Cer =:= bad) orelse (not (al_len(al_cdr(Cer)) =:= al_len(IncM)))) of
                        true -> bad;
                        false -> al_car(Cer)
                    end,
                    case ((not (Pre =:= nil orelse Pre =:= [])) andalso
                        (not (Pre =:= bad)) andalso
                        al_truthy(begin
                            Iop = al_cdr(Pre),
                            case case al_truthy(ROk) of
                                true ->
                                    ((xa_air_v_op_tag(Iop) =:= 'imm-i') orelse maps:is_key(xa_air_v_op_arg1(Iop), RfvM));
                                false -> nil
                            end of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_truthy(FOk) of
                                        true ->
                                            xa_air_r5ai_pre_ovf_ok(al_at(Blks, al_car(Pre)), Bnm, BaseVb, LimVb, Iop);
                                        false -> nil
                                    end
                            end
                        end) andalso
                        al_truthy(begin
                            Bdb = maps:get(BaseVb, DbM, nil),
                            Ldb = maps:get(LimVb, DbM, nil),
                            case (not (Bdb =:= nil orelse Bdb =:= [])) of
                                true ->
                                    case (not (Ldb =:= nil orelse Ldb =:= [])) of
                                        true ->
                                            case al_truthy(xa_air_r1_dom_p(Bdb, al_car(Pre), Idom, Nb)) of
                                                true ->
                                                    xa_air_r1_dom_p(Ldb, al_car(Pre), Idom, Nb);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                        end) andalso
                        al_truthy(xa_air_r5ai_guard_ok(al_at(Blks, B), B, CmpM, IncM, Bi, Pc, It, DbM, Idom, Nb)) andalso
                        al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_put(#{}, Pnm, true))) andalso
                        al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, IncM)) andalso
                        al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, Sars)) andalso
                        al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, AddM))) of
                        true -> [B, K, Pnm, al_car(Pre), al_cdr(Pre), BaseVb, LimVb, AddM, CmpM, IncM, Sars];
                        false ->
                            xa_air_r5ai_try_ps(
                                Fn,
                                Blks,
                                B,
                                Nb,
                                Bnm,
                                al_cdr(Ps),
                                al_wrap((K + 1)),
                                Bi,
                                Pc,
                                Idom,
                                It,
                                UcM,
                                DbM,
                                RfvM,
                                FixvM
                            )
                    end
            end
    end.

% local
% -spec xa_air_r5ai_rw_iv(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ai_rw_iv(Iv, I, N, Ivnm, LimNew, AddM, CmpM, IncM, Sars, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso (maps:is_key(D, AddM) orelse maps:is_key(D, Sars))) of
                true -> xa_air_r5ai_rw_iv(Iv, al_wrap((I + 1)), N, Ivnm, LimNew, AddM, CmpM, IncM, Sars, Acc);
                false -> case ((not (D =:= nil orelse D =:= [])) andalso maps:is_key(D, IncM)) of
                    true -> Ni = xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        "l.add",
                        [[var, Ivnm], ['imm-i', 1]],
                        nil,
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    ),
                    xa_air_r5ai_rw_iv(Iv, al_wrap((I + 1)), N, Ivnm, LimNew, AddM, CmpM, IncM, Sars, al_cons(Ni, Acc));
                    false -> case ((not (D =:= nil orelse D =:= [])) andalso maps:is_key(D, CmpM)) of
                        true -> Ni_1 = xa_air_mk_inst(
                            xa_air_inst_dsts(Ins),
                            xa_air_inst_op(Ins),
                            [[var, Ivnm], [var, LimNew]],
                            nil,
                            xa_air_inst_src(Ins),
                            nil
                        ),
                        xa_air_r5ai_rw_iv(Iv, al_wrap((I + 1)), N, Ivnm, LimNew, AddM, CmpM, IncM, Sars, al_cons(Ni_1, Acc));
                        false -> xa_air_r5ai_rw_iv(Iv, al_wrap((I + 1)), N, Ivnm, LimNew, AddM, CmpM, IncM, Sars, al_cons(Ins, Acc))
                    end
                end
            end
    end.

% local
% -spec xa_air_r5ai_rw_pre_ops(any(), any(), integer(), any(), any()) -> any().
xa_air_r5ai_rw_pre_ops(Ops, Hnm, K, InitNew, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(A)) =:= Hnm)) of
                true ->
                    xa_air_r5ai_rw_pre_ops(
                        al_cdr(Ops),
                        Hnm,
                        K,
                        InitNew,
                        al_cons(['blk-ref', Hnm, xa_air_r4uf_set_nth(xa_air_v_op_arg2(A), K, [var, InitNew], 0, nil)], Acc)
                    );
                false -> xa_air_r5ai_rw_pre_ops(al_cdr(Ops), Hnm, K, InitNew, al_cons(A, Acc))
            end
    end.

% local
xa_air_r5ai_build_sub(Ks, Ivnm, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false -> xa_air_r5ai_build_sub(al_cdr(Ks), Ivnm, al_put(M, al_car(Ks), [var, Ivnm]))
    end.

% local
% -spec xa_air_r5ai_apply(any(), list(), integer(), any()) -> any().
xa_air_r5ai_apply(Fn, Blks, Nb, Hit) ->
    Hbid = al_nth(0, Hit),
    K = al_nth(1, Hit),
    Ivnm = al_nth(2, Hit),
    PreId = al_nth(3, Hit),
    InitVb = al_nth(4, Hit),
    BaseVb = al_nth(5, Hit),
    LimVb = al_nth(6, Hit),
    AddM = al_nth(7, Hit),
    CmpM = al_nth(8, Hit),
    IncM = al_nth(9, Hit),
    Sars = al_nth(10, Hit),
    Vt = xa_air_fn_valtbl(Fn),
    Hnm = al_str(xa_air_blk_name(al_at(Blks, Hbid))),
    Bs = xa_air_opt_loop_fresh_blk("_r5ab_", "", 0, Vt, #{}),
    Tk1 = al_put(#{}, Bs, true),
    Is = xa_air_opt_loop_fresh_blk("_r5ai_", "", 0, Vt, Tk1),
    Tk2 = al_put(Tk1, Is, true),
    Ls = xa_air_opt_loop_fresh_blk("_r5al_", "", 0, Vt, Tk2),
    Tk3 = al_put(Tk2, Ls, true),
    In = xa_air_opt_loop_fresh_blk("_r5a0_", "", 0, Vt, Tk3),
    Tk4 = al_put(Tk3, In, true),
    Ln = xa_air_opt_loop_fresh_blk("_r5an_", "", 0, Vt, Tk4),
    PreIs = case (xa_air_v_op_tag(InitVb) =:= 'imm-i') of
        true ->
            [
                xa_air_mk_inst([[Bs, "i64"]], "l.sar", [[var, BaseVb], ['imm-i', 3]], nil, nil, nil),
                xa_air_mk_inst([[Ls, "i64"]], "l.sar", [[var, LimVb], ['imm-i', 3]], nil, nil, nil),
                xa_air_mk_inst(
                    [[In, "i64"]],
                    "l.add",
                    [[var, Bs], ['imm-i', al_div(xa_air_v_op_arg1(InitVb), 8)]],
                    nil,
                    nil,
                    nil
                ),
                xa_air_mk_inst([[Ln, "i64"]], "l.add", [[var, Bs], [var, Ls]], nil, nil, nil)
            ];
        false ->
            [
                xa_air_mk_inst([[Bs, "i64"]], "l.sar", [[var, BaseVb], ['imm-i', 3]], nil, nil, nil),
                xa_air_mk_inst([[Is, "i64"]], "l.sar", [InitVb, ['imm-i', 3]], nil, nil, nil),
                xa_air_mk_inst([[Ls, "i64"]], "l.sar", [[var, LimVb], ['imm-i', 3]], nil, nil, nil),
                xa_air_mk_inst([[In, "i64"]], "l.add", [[var, Bs], [var, Is]], nil, nil, nil),
                xa_air_mk_inst([[Ln, "i64"]], "l.add", [[var, Bs], [var, Ls]], nil, nil, nil)
            ]
    end,
    B1 = xa_air_r5ai_rw_blks(Blks, 0, Nb, PreId, Hnm, K, Ivnm, In, Ln, PreIs, AddM, CmpM, IncM, Sars, nil),
    SubM = xa_air_r5ai_build_sub(maps:keys(Sars), Ivnm, #{}),
    B2 = xa_air_r5_sub_blks(B1, 0, Nb, SubM, nil),
    xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, B2)).

% local
% -spec xa_air_r5ai_rw_blks(list(), integer(), integer(), integer(), any(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ai_rw_blks(Blks, B, Nb, PreId, Hnm, K, Ivnm, In, Ln, PreIs, AddM, CmpM, IncM, Sars, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            Iv1 = xa_air_r5ai_rw_iv(
                xa_air_blk_insts(Blk),
                0,
                al_len(xa_air_blk_insts(Blk)),
                Ivnm,
                Ln,
                AddM,
                CmpM,
                IncM,
                Sars,
                nil
            ),
            Iv2 = case (B =:= PreId) of
                true -> xa_air_list_to_vec(xa_append_fast(lists:reverse(xa_air_opt_gvn_prefix(Iv1, 0, al_len(Iv1), nil)), PreIs));
                false -> Iv1
            end,
            Tm1 = case ((B =:= PreId) andalso (not (Tm =:= nil orelse Tm =:= []))) of
                true ->
                    xa_air_mk_term(
                        xa_air_term_op(Tm),
                        xa_air_r5ai_rw_pre_ops(xa_air_term_args(Tm), Hnm, K, In, nil),
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    );
                false -> Tm
            end,
            xa_air_r5ai_rw_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                PreId,
                Hnm,
                K,
                Ivnm,
                In,
                Ln,
                PreIs,
                AddM,
                CmpM,
                IncM,
                Sars,
                al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), xa_air_blk_params(Blk), Iv2, Tm1, xa_air_blk_attrs(Blk)), Acc)
            )
    end.

%% Collect all entry & block params carrying `(fix)` + `(range lo hi)` within `[-2^45, 2^45]` (safe under `8*(base+lim)`!).
% local
% -spec xa_air_r5ai_collect_rfix(list(), integer(), integer(), any()) -> any().
xa_air_r5ai_collect_rfix(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            xa_air_r5ai_collect_rfix(
                Blks,
                al_wrap((B + 1)),
                Nb,
                xa_air_r5ai_crf_ps(xa_air_blk_params(al_at(Blks, B)), M)
            )
    end.

% local
xa_air_r5ai_crf_ps(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            P = al_car(Ps),
            M1 = case al_truthy(xa_air_r5ua_ranged_fix_p(P)) of
                true -> al_put(M, xa_air_v_param_name(P), true);
                false -> M
            end,
            xa_air_r5ai_crf_ps(al_cdr(Ps), M1)
    end.

% local
% -spec xa_air_r5ai_rounds(any(), integer()) -> any().
xa_air_r5ai_rounds(Fn, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case ((Nb < 3) orelse
                (not al_truthy(xa_air_r5_has_lh_p(Blks, 0, Nb))) orelse
                (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
                true -> Fn;
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    Pri = xa_air_opt_blks_pri(Blks, Bi),
                    Rpo = al_nth(1, Pri),
                    Idom = al_nth(2, Pri),
                    case (not (xa_list_len(Rpo) =:= Nb)) of
                        true -> Fn;
                        false ->
                            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                            Pc = xa_air_opt_l_dp_pred_counts(Blks, 0, Nb, Bi, #{}),
                            UcM = xa_air_r5_uc_blks(Blks, 0, Nb, #{}),
                            DbM = xa_air_r5ca_def_blks(Blks, 0, Nb, #{}),
                            RfixM = xa_air_r5ai_collect_rfix(Blks, 0, Nb, #{}),
                            RfvM = xa_air_r5ai_rfix_rpo(Rpo, Blks, xa_air_fn_valtbl(Fn), RfixM, #{}, #{}, #{}, #{}),
                            FixM = xa_air_r5sb_fix_params(Blks, 0, Nb, #{}),
                            FixvM = xa_air_r5ai_rfix_rpo(Rpo, Blks, xa_air_fn_valtbl(Fn), FixM, #{}, #{}, #{}, #{}),
                            Hit = xa_air_r5ai_find(Fn, Blks, 0, Nb, Bi, Pc, Idom, It, UcM, DbM, RfvM, FixvM),
                            case (Hit =:= nil orelse Hit =:= []) of
                                true -> Fn;
                                false -> xa_air_r5ai_rounds(xa_air_r5ai_apply(Fn, Blks, Nb, Hit), al_wrap((Rem - 1)))
                            end
                    end
            end
    end.

%% Hoist loop-invariant `i64` (factless) or `val` (non-owning, facts covered by `init`!) loop-header params:
%% requires `init != pnm`, `idb != b` (strictly defined outside `H`), `dom(idb, pre-id)`, `dom(pre-id, b)`, and `r2u-facts-clean-p`.
% local
xa_air_r5ai_inv_val_safe_p(P, Init, Vt) ->
    Pfs = xa_air_v_param_facts(P),
    Ifs = xa_air_v_val_facts(Init, Vt),
    case al_truthy(xa_air_opt_ll_params_ok_p([P])) of
        true ->
            case al_truthy(xa_air_opt_ll_params_ok_p([[Init, "val", Ifs]])) of
                true ->
                    xa_air_opt_ll_facts_cover_p(Pfs, Ifs);
                false -> nil
            end;
        false -> nil
    end.

% local
% -spec xa_air_r5ai_inv_find_ps(any(), list(), integer(), integer(), any(), any(), integer(), any(), any()) -> any().
xa_air_r5ai_inv_find_ps(Fn, Blks, B, Nb, Bnm, Ps, K, Idom, DbM) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false ->
            P = al_car(Ps),
            Pnm = xa_air_v_param_name(P),
            Ty = al_str(xa_air_v_param_type(P)),
            Vt = xa_air_fn_valtbl(Fn),
            TyOk = (((Ty =:= "i64") andalso (xa_list_len(P) < 3)) orelse (Ty =:= "val")),
            case (al_truthy(TyOk) andalso al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_put(#{}, Pnm, true)))) of
                true ->
                    Ip = xa_air_r5ub_inv_pre(Blks, 0, Nb, B, Bnm, K, Pnm, Idom, nil),
                    case ((not (Ip =:= nil orelse Ip =:= [])) andalso
                        (not (Ip =:= bad)) andalso
                        (not (al_cdr(Ip) =:= Pnm)) andalso
                        (al_str(xa_air_v_op_type([var, al_cdr(Ip)], Vt)) =:= Ty) andalso
                        ((Ty =:= "i64") orelse al_truthy(xa_air_r5ai_inv_val_safe_p(P, al_cdr(Ip), Vt))) andalso
                        al_truthy(xa_air_r1_dom_p(al_car(Ip), B, Idom, Nb)) andalso
                        al_truthy(begin
                            Idb = maps:get(al_cdr(Ip), DbM, nil),
                            case (not (Idb =:= nil orelse Idb =:= [])) of
                                true ->
                                    case (not (Idb =:= B)) of true -> xa_air_r1_dom_p(Idb, al_car(Ip), Idom, Nb); false -> nil end;
                                false -> nil
                            end
                        end)) of
                        true -> [B, K, Pnm, al_cdr(Ip)];
                        false -> xa_air_r5ai_inv_find_ps(Fn, Blks, B, Nb, Bnm, al_cdr(Ps), al_wrap((K + 1)), Idom, DbM)
                    end;
                false -> xa_air_r5ai_inv_find_ps(Fn, Blks, B, Nb, Bnm, al_cdr(Ps), al_wrap((K + 1)), Idom, DbM)
            end
    end.

% local
% -spec xa_air_r5ai_inv_find(any(), list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r5ai_inv_find(Fn, Blks, B, Nb, Idom, It, DbM) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blks, B),
            At = xa_air_blk_attrs(Blk),
            Bnm = al_str(xa_air_blk_name(Blk)),
            case ((B =:= 0) orelse
                (not al_truthy(xa_air_v_has_attr_p(At, "loop-header"))) orelse
                al_truthy(xa_air_v_has_attr_p(At, "handler")) orelse
                maps:is_key(Bnm, It)) of
                true -> xa_air_r5ai_inv_find(Fn, Blks, al_wrap((B + 1)), Nb, Idom, It, DbM);
                false ->
                    Hit = xa_air_r5ai_inv_find_ps(Fn, Blks, B, Nb, Bnm, xa_air_blk_params(Blk), 0, Idom, DbM),
                    case (not (Hit =:= nil orelse Hit =:= [])) of
                        true -> Hit;
                        false -> xa_air_r5ai_inv_find(Fn, Blks, al_wrap((B + 1)), Nb, Idom, It, DbM)
                    end
            end
    end.

% local
% -spec xa_air_r5ai_inv_drop_blks(list(), integer(), integer(), integer(), any(), integer(), any()) -> any().
xa_air_r5ai_inv_drop_blks(Blks, B, Nb, Hbid, Hnm, K, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            Nps = case (B =:= Hbid) of
                true -> xa_air_r4d2_drop_nth(xa_air_blk_params(Blk), K, 0, nil);
                false -> xa_air_blk_params(Blk)
            end,
            Ntm = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false ->
                    xa_air_mk_term(
                        xa_air_term_op(Tm),
                        xa_air_r5ub_drop_k_ops(xa_air_term_args(Tm), Hnm, K, nil),
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    )
            end,
            xa_air_r5ai_inv_drop_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Hbid,
                Hnm,
                K,
                al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), Nps, xa_air_blk_insts(Blk), Ntm, xa_air_blk_attrs(Blk)), Acc)
            )
    end.

% local
% -spec xa_air_r5ai_inv_rounds(any(), integer()) -> any().
xa_air_r5ai_inv_rounds(Fn, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case ((Nb < 2) orelse
                (not al_truthy(xa_air_r5_has_lh_p(Blks, 1, Nb))) orelse
                (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
                true -> Fn;
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    Pri = xa_air_opt_blks_pri(Blks, Bi),
                    Rpo = al_nth(1, Pri),
                    Idom = al_nth(2, Pri),
                    case (not (xa_list_len(Rpo) =:= Nb)) of
                        true -> Fn;
                        false ->
                            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                            DbM = xa_air_r5ca_def_blks(Blks, 0, Nb, #{}),
                            Hit = xa_air_r5ai_inv_find(Fn, Blks, 0, Nb, Idom, It, DbM),
                            case (Hit =:= nil orelse Hit =:= []) of
                                true -> Fn;
                                false ->
                                    Hbid = al_nth(0, Hit),
                                    Hnm = al_str(xa_air_blk_name(al_at(Blks, Hbid))),
                                    B1 = xa_air_r5ai_inv_drop_blks(Blks, 0, Nb, Hbid, Hnm, al_nth(1, Hit), nil),
                                    B2 = xa_air_r5_sub_blks(B1, 0, Nb, al_put(#{}, al_nth(2, Hit), [var, al_nth(3, Hit)]), nil),
                                    xa_air_r5ai_inv_rounds(xa_air_opt_rebuild_fn(Fn, B2), al_wrap((Rem - 1)))
                            end
                    end
            end
    end.

%% Hoist & CSE `(l.val.bits p)` for `(fix)` entry params `p` (`b0` params with 0 backedges to `b0`!) into `b0`
%% (100% GC-safe because `(fix)` is a non-heap immediate!), guaranteeing identical SSA `base-vb`/`lim-vb` across preheader & loop!
% local
xa_air_r5ai_eb_fix_ps(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            P = al_car(Ps),
            Pnm = xa_air_v_param_name(P),
            Ty = al_str(xa_air_v_param_type(P)),
            Ok = case (Ty =:= "val") of
                true ->
                    case (xa_list_len(P) >= 3) of true -> xa_air_r5sb_has_fix_p(al_nth(2, P)); false -> nil end;
                false -> nil
            end,
            xa_air_r5ai_eb_fix_ps(
                al_cdr(Ps),
                case al_truthy(Ok) of
                    true -> al_put(M, Pnm, true);
                    false -> M
                end
            )
    end.

% local
% -spec xa_air_r5ai_eb_scan_iv(list(), integer(), integer(), integer(), any(), any(), list(), any(), any(), any(), any()) -> any().
xa_air_r5ai_eb_scan_iv(Iv, I, N, B, FpM, Fn, Blks, B0M, SubM, DropM, NeedM) ->
    case (I >= N) of
        true -> [B0M, SubM, DropM, NeedM];
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            As = xa_air_inst_args(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                (al_str(xa_air_inst_op(Ins)) =:= "l.val.bits") andalso
                (xa_list_len(As) =:= 1) andalso
                (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_car(As)), FpM)) of
                true ->
                    Pnm = xa_air_v_op_arg1(al_car(As)),
                    B0d = maps:get(Pnm, B0M, nil),
                    case ((B =:= 0) andalso (B0d =:= nil orelse B0d =:= [])) of
                        true -> xa_air_r5ai_eb_scan_iv(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            B,
                            FpM,
                            Fn,
                            Blks,
                            al_put(B0M, Pnm, D),
                            SubM,
                            DropM,
                            NeedM
                        );
                        false -> case ((not (B0d =:= nil orelse B0d =:= [])) andalso
                            al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_put(#{}, D, true)))) of
                            true -> xa_air_r5ai_eb_scan_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                B,
                                FpM,
                                Fn,
                                Blks,
                                B0M,
                                al_put(SubM, D, [var, B0d]),
                                al_put(DropM, D, true),
                                NeedM
                            );
                            false -> case ((B0d =:= nil orelse B0d =:= []) andalso
                                (B > 0) andalso
                                al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_put(#{}, D, true)))) of
                                true -> xa_air_r5ai_eb_scan_iv(
                                    Iv,
                                    al_wrap((I + 1)),
                                    N,
                                    B,
                                    FpM,
                                    Fn,
                                    Blks,
                                    B0M,
                                    SubM,
                                    DropM,
                                    al_put(NeedM, Pnm, al_cons(D, maps:get(Pnm, NeedM, nil)))
                                );
                                false -> xa_air_r5ai_eb_scan_iv(Iv, al_wrap((I + 1)), N, B, FpM, Fn, Blks, B0M, SubM, DropM, NeedM)
                            end
                        end
                    end;
                false -> xa_air_r5ai_eb_scan_iv(Iv, al_wrap((I + 1)), N, B, FpM, Fn, Blks, B0M, SubM, DropM, NeedM)
            end
    end.

% local
% -spec xa_air_r5ai_eb_scan_blks(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r5ai_eb_scan_blks(Blks, B, Nb, FpM, Fn, B0M, SubM, DropM, NeedM) ->
    case (B >= Nb) of
        true -> [SubM, DropM, NeedM];
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            R = xa_air_r5ai_eb_scan_iv(Iv, 0, al_len(Iv), B, FpM, Fn, Blks, B0M, SubM, DropM, NeedM),
            xa_air_r5ai_eb_scan_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                FpM,
                Fn,
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R)
            )
    end.

% local
xa_air_r5ai_eb_bind_ds(Ds, Nv, SubM, DropM) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> al_cons(SubM, DropM);
        false ->
            xa_air_r5ai_eb_bind_ds(
                al_cdr(Ds),
                Nv,
                al_put(SubM, al_car(Ds), [var, Nv]),
                al_put(DropM, al_car(Ds), true)
            )
    end.

% local
xa_air_r5ai_eb_add_need(Ks, NeedM, Vt, Tk, SubM, DropM, HIs) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> [SubM, DropM, lists:reverse(HIs)];
        false ->
            Pnm = al_car(Ks),
            Ds = maps:get(Pnm, NeedM, nil),
            case ((Ds =:= nil orelse Ds =:= []) orelse al_null(al_cdr(Ds))) of
                true -> xa_air_r5ai_eb_add_need(al_cdr(Ks), NeedM, Vt, Tk, SubM, DropM, HIs);
                false ->
                    Nv = xa_air_opt_loop_fresh_blk("_r6ev_", "", 0, Vt, Tk),
                    Ni = xa_air_mk_inst([[Nv, "i64"]], "l.val.bits", [[var, Pnm]], nil, nil, nil),
                    R = xa_air_r5ai_eb_bind_ds(Ds, Nv, SubM, DropM),
                    xa_air_r5ai_eb_add_need(
                        al_cdr(Ks),
                        NeedM,
                        Vt,
                        al_put(Tk, Nv, true),
                        al_car(R),
                        al_cdr(R),
                        al_cons(Ni, HIs)
                    )
            end
    end.

% local
xa_air_r5ai_hoist_eb_fn(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    case ((Nb < 2) orelse (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
        true -> Fn;
        false ->
            B0 = al_at(Blks, 0),
            B0nm = al_str(xa_air_blk_name(B0)),
            Pc = xa_air_opt_l_dp_pred_counts(Blks, 0, Nb, xa_air_fn_blkidx(Fn), #{}),
            FpM = case (begin
                C = maps:get(0, Pc, nil),
                case (C =:= nil orelse C =:= []) of
                    true -> 0;
                    false -> C
                end
            end > 2) of
                true -> #{};
                false -> xa_air_r5ai_eb_fix_ps(xa_air_blk_params(B0), #{})
            end,
            case (al_len(FpM) =:= 0) of
                true -> Fn;
                false ->
                    Sc = xa_air_r5ai_eb_scan_blks(Blks, 0, Nb, FpM, Fn, #{}, #{}, #{}, #{}),
                    Ad = xa_air_r5ai_eb_add_need(
                        maps:keys(al_nth(2, Sc)),
                        al_nth(2, Sc),
                        xa_air_fn_valtbl(Fn),
                        #{},
                        al_nth(0, Sc),
                        al_nth(1, Sc),
                        nil
                    ),
                    SubM = al_nth(0, Ad),
                    DropM = al_nth(1, Ad),
                    HIs = al_nth(2, Ad),
                    case (al_len(DropM) =:= 0) of
                        true -> Fn;
                        false ->
                            B1 = xa_air_r6vl_rw_blks(Blks, 0, Nb, SubM, DropM, nil),
                            Nb0 = al_at(B1, 0),
                            Iv0 = xa_air_blk_insts(Nb0),
                            Pe = xa_air_r5ua_prefix_end(Iv0, 0, al_len(Iv0)),
                            Niv0 = case (HIs =:= nil orelse HIs =:= []) of
                                true -> Iv0;
                                false ->
                                    xa_air_list_to_vec(
                                        xa_append_fast(
                                            lists:reverse(xa_air_opt_gvn_prefix(Iv0, 0, Pe, nil)),
                                            xa_append_fast(HIs, lists:reverse(xa_air_opt_gvn_prefix(Iv0, Pe, al_len(Iv0), nil)))
                                        )
                                    )
                            end,
                            B2 = case (HIs =:= nil orelse HIs =:= []) of
                                true -> B1;
                                false ->
                                    xa_air_r2_apply_edits(
                                        B1,
                                        0,
                                        Nb,
                                        al_put(#{}, 0, xa_air_mk_blk(0, B0nm, xa_air_blk_params(Nb0), Niv0, xa_air_blk_term(Nb0), xa_air_blk_attrs(Nb0))),
                                        nil
                                    )
                            end,
                            xa_air_opt_rebuild_fn(Fn, B2)
                    end
            end
    end.

xa_air_opt_r5_unbox_affine_iv_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false -> xa_air_r5ai_rounds(xa_air_r5ai_hoist_eb_fn(xa_air_r5ai_inv_rounds(Fn, 6)), 2)
    end.

% local
% -spec xa_air_r5scu_pure_op_p(string()) -> any().
xa_air_r5scu_pure_op_p(Op) ->
    ((Op =:= "l.shl") orelse
        (Op =:= "l.shr") orelse
        (Op =:= "l.sar") orelse
        (Op =:= "l.add") orelse
        (Op =:= "l.sub") orelse
        (Op =:= "l.and") orelse
        (Op =:= "l.or") orelse
        (Op =:= "l.xor") orelse
        (Op =:= "l.sext") orelse
        (Op =:= "l.zext") orelse
        (Op =:= "l.trunc") orelse
        (Op =:= "l.select") orelse
        (Op =:= "h.const")).

%% Collect `v -> blk-id` (or `'multi` if used in > 1 block) across all blocks & terminators.
% local
% -spec xa_air_r5scu_use_blks(list(), integer(), integer(), any()) -> any().
xa_air_r5scu_use_blks(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Vs = xa_air_r4jt_blk_vars(
                Iv,
                0,
                al_len(Iv),
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> #{};
                    false -> xa_air_r4_collect_vars_ops(xa_air_term_args(Tm), #{})
                end
            ),
            xa_air_r5scu_use_blks(Blks, al_wrap((B + 1)), Nb, xa_air_r5scu_mark_vs(maps:keys(Vs), B, M))
    end.

%% Collect `v -> list of blk-ids` (up to 4) where `v` is used across all blocks & terminators (or `'many`).
% local
% -spec xa_air_r5scu_mark_vs(any(), integer(), any()) -> any().
xa_air_r5scu_mark_vs(Ks, B, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            V = al_car(Ks),
            Old = maps:get(V, M, nil),
            Nw = case (Old =:= many) of
                true -> many;
                false -> case (Old =:= nil orelse Old =:= []) of
                    true -> [B];
                    false -> case (xa_list_len(Old) >= 4) of
                        true -> many;
                        false -> al_cons(B, Old)
                    end
                end
            end,
            xa_air_r5scu_mark_vs(al_cdr(Ks), B, al_put(M, V, Nw))
    end.

% local
% -spec xa_air_r5scu_all_cold_dom(any(), integer(), list(), integer(), any()) -> any().
xa_air_r5scu_all_cold_dom(Tbs, B, Blks, Nb, Idom) ->
    case (Tbs =:= nil orelse Tbs =:= []) of
        true -> true;
        false -> Tb = al_car(Tbs),
        Tblk = al_at(Blks, Tb),
        Tiv = xa_air_blk_insts(Tblk),
        case ((not (Tb =:= B)) andalso
            al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Tblk), "cold")) andalso
            (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Tblk), "handler"))) andalso
            (xa_air_r5ua_prefix_end(Tiv, 0, al_len(Tiv)) =:= 0) andalso
            al_truthy(xa_air_r1_dom_p(B, Tb, Idom, Nb))) of
            true -> xa_air_r5scu_all_cold_dom(al_cdr(Tbs), B, Blks, Nb, Idom);
            false -> nil
        end
    end.

%% Add `(cons orig-dst ins)` into `sink-m[tb]` for every cold block `tb` in `tbs`.
% local
xa_air_r5scu_add_sinks(Tbs, Ins, D, SinkM) ->
    case (Tbs =:= nil orelse Tbs =:= []) of
        true -> SinkM;
        false ->
            Tb = al_car(Tbs),
            Prev = maps:get(Tb, SinkM, nil),
            xa_air_r5scu_add_sinks(
                al_cdr(Tbs),
                Ins,
                D,
                al_put(SinkM, Tb, al_cons(al_cons(D, Ins), case (Prev =:= nil orelse Prev =:= []) of
                    true -> nil;
                    false -> Prev
                end))
            )
    end.

% local
% -spec xa_air_r5scu_scan_iv(list(), integer(), integer(), integer(), list(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r5scu_scan_iv(Iv, I, N, B, Blks, Nb, Idom, UbM, Fn, SinkM, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Iv
                end,
                SinkM,
                Chg
            ];
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            Tbs = case ((not (D =:= nil orelse D =:= [])) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                al_truthy(xa_air_r5scu_pure_op_p(al_str(xa_air_inst_op(Ins))))) of
                true -> maps:get(D, UbM, nil);
                false -> nil
            end,
            Ok = case (is_list(Tbs) andalso Tbs =/= []) of
                true ->
                    case (not (Tbs =:= many)) of
                        true ->
                            case al_truthy(xa_air_r5scu_all_cold_dom(Tbs, B, Blks, Nb, Idom)) of
                                true ->
                                    xa_air_r2u_facts_clean_p(Fn, Blks, al_put(#{}, D, true));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case (not al_truthy(Ok)) of
                true ->
                    xa_air_r5scu_scan_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        B,
                        Blks,
                        Nb,
                        Idom,
                        UbM,
                        Fn,
                        SinkM,
                        al_cons(Ins, Acc),
                        Chg
                    );
                false ->
                    xa_air_r5scu_scan_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        B,
                        Blks,
                        Nb,
                        Idom,
                        UbM,
                        Fn,
                        xa_air_r5scu_add_sinks(Tbs, Ins, D, SinkM),
                        Acc,
                        true
                    )
            end
    end.

% local
% -spec xa_air_r5scu_rpo(any(), list(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r5scu_rpo(Rpo, Blks, Nb, Idom, UbM, Fn, Edits, SinkM, Chg) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [Edits, SinkM, Chg];
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blks, B),
            case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold")) of
                true -> xa_air_r5scu_rpo(al_cdr(Rpo), Blks, Nb, Idom, UbM, Fn, Edits, SinkM, Chg);
                false ->
                    Iv = xa_air_blk_insts(Blk),
                    R = xa_air_r5scu_scan_iv(Iv, 0, al_len(Iv), B, Blks, Nb, Idom, UbM, Fn, SinkM, nil, nil),
                    Ed1 = case al_truthy(al_nth(2, R)) of
                        true ->
                            al_put(Edits, B, xa_air_mk_blk(
    B,
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    al_nth(0, R),
    xa_air_blk_term(Blk),
    xa_air_blk_attrs(Blk)
));
                        false -> Edits
                    end,
                    xa_air_r5scu_rpo(
                        al_cdr(Rpo),
                        Blks,
                        Nb,
                        Idom,
                        UbM,
                        Fn,
                        Ed1,
                        al_nth(1, R),
                        case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(2, R) end
                    )
            end
    end.

%% Instantiate sunk instructions into cold block `b` with fresh SSA destination names (zero duplicate SSA defs across blocks!).
% local
% -spec xa_air_r5scu_inst_sinks(any(), integer(), any(), any(), any(), any()) -> any().
xa_air_r5scu_inst_sinks(Sk, B, Vt, Taken, Sm, Acc) ->
    case (Sk =:= nil orelse Sk =:= []) of
        true -> [lists:reverse(Acc), Sm, Taken];
        false ->
            Pr = al_car(Sk),
            Od = al_car(Pr),
            Ins = al_cdr(Pr),
            Dty = xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins))),
            Nd = xa_air_opt_loop_fresh_blk("_r5sc_", "", al_wrap((al_wrap((B * 64)) + al_len(Taken))), Vt, Taken),
            As1 = xa_air_opt_subst_ops(xa_air_inst_args(Ins), Sm, nil),
            Ni = xa_air_mk_inst([[Nd, Dty]], xa_air_inst_op(Ins), As1, nil, xa_air_inst_src(Ins), nil),
            xa_air_r5scu_inst_sinks(
                al_cdr(Sk),
                B,
                Vt,
                al_put(Taken, Nd, true),
                al_put(Sm, Od, [var, Nd]),
                al_cons(Ni, Acc)
            )
    end.

% local
% -spec xa_air_r5scu_apply_sinks(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r5scu_apply_sinks(Blks, B, Nb, SinkM, Vt, Taken, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blks, B),
            Sk = maps:get(B, SinkM, nil),
            case (Sk =:= nil orelse Sk =:= []) of
                true -> xa_air_r5scu_apply_sinks(Blks, al_wrap((B + 1)), Nb, SinkM, Vt, Taken, al_cons(Blk, Acc));
                false ->
                    Ir = xa_air_r5scu_inst_sinks(lists:reverse(Sk), B, Vt, Taken, #{}, nil),
                    Sis = al_nth(0, Ir),
                    Sm = al_nth(1, Ir),
                    Tk1 = al_nth(2, Ir),
                    Iv0 = xa_air_r2rl_sub_insts(xa_air_blk_insts(Blk), Sm),
                    N0 = al_len(Iv0),
                    Tm0 = xa_air_blk_term(Blk),
                    Tm1 = case (Tm0 =:= nil orelse Tm0 =:= []) of
                        true -> nil;
                        false ->
                            xa_air_mk_term(
                                xa_air_term_op(Tm0),
                                xa_air_opt_subst_ops(xa_air_term_args(Tm0), Sm, nil),
                                xa_air_term_src(Tm0),
                                xa_air_term_attrs(Tm0)
                            )
                    end,
                    Pe = xa_air_r5ua_prefix_end(Iv0, 0, N0),
                    Pre = lists:reverse(xa_air_opt_gvn_prefix(Iv0, 0, Pe, nil)),
                    Tail = lists:reverse(xa_air_opt_gvn_prefix(Iv0, Pe, N0, nil)),
                    Iv1 = xa_air_list_to_vec(xa_append_fast(Pre, xa_append_fast(Sis, Tail))),
                    Nbk = xa_air_mk_blk(B, xa_air_blk_name(Blk), xa_air_blk_params(Blk), Iv1, Tm1, xa_air_blk_attrs(Blk)),
                    xa_air_r5scu_apply_sinks(Blks, al_wrap((B + 1)), Nb, SinkM, Vt, Tk1, al_cons(Nbk, Acc))
            end
    end.

% local
% -spec xa_air_r5scu_rounds(any(), integer()) -> any().
xa_air_r5scu_rounds(Fn, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case ((Nb < 2) orelse (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
                true -> Fn;
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    Vt = xa_air_fn_valtbl(Fn),
                    Pri = xa_air_opt_blks_pri(Blks, Bi),
                    Rpo = al_nth(1, Pri),
                    Idom = al_nth(2, Pri),
                    case (not (xa_list_len(Rpo) =:= Nb)) of
                        true -> Fn;
                        false ->
                            UbM = xa_air_r5scu_use_blks(Blks, 0, Nb, #{}),
                            R = xa_air_r5scu_rpo(Rpo, Blks, Nb, Idom, UbM, Fn, #{}, #{}, nil),
                            case (not al_truthy(al_nth(2, R))) of
                                true -> Fn;
                                false ->
                                    B1 = xa_air_r2_apply_edits(Blks, 0, Nb, al_nth(0, R), nil),
                                    B2 = xa_air_r5scu_apply_sinks(B1, 0, Nb, al_nth(1, R), Vt, #{}, nil),
                                    xa_air_r5scu_rounds(xa_air_opt_rebuild_fn(Fn, B2), al_wrap((Rem - 1)))
                            end
                    end
            end
    end.

xa_air_opt_r5_sink_cold_use_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false -> xa_air_r5scu_rounds(Fn, 3)
    end.

% local
xa_air_r6vl_fixed_vec_p(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Fs)) andalso
            (al_str(al_car(al_car(Fs))) =:= "kind") andalso
            al_pairp(al_cdr(al_car(Fs))) andalso
            al_truthy(begin
                K = al_str(al_nth(1, al_car(Fs))),
                ((K =:= "i64-vec") orelse (K =:= "i32-vec") orelse (K =:= "f64-vec") orelse (K =:= "f32-vec"))
            end)) of
            true -> true;
            false -> xa_air_r6vl_fixed_vec_p(al_cdr(Fs))
        end
    end.

% local
xa_air_r6vl_len_k(Fs) ->
    Lf = xa_air_r3lp_len_fact(Fs),
    case ((is_list(Lf) andalso Lf =/= []) andalso
        al_pairp(al_cdr(Lf)) andalso
        al_truthy(xa_air_s3_fixnum_p(al_car(al_cdr(Lf)))) andalso
        (al_car(al_cdr(Lf)) >= 0)) of
        true -> al_car(al_cdr(Lf));
        false -> nil
    end.

% local
% -spec xa_air_r6vl_scan_iv(list(), integer(), integer(), integer(), any(), any(), list(), integer(), any(), any(), any(), any()) -> any().
xa_air_r6vl_scan_iv(Iv, I, N, B, Vt, Fn, Blks, Nb, Idom, LenM, SubM, DropM) ->
    case (I >= N) of
        true -> [LenM, SubM, DropM];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                (Op =:= "l.load") andalso
                (xa_list_len(As) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, As)) =:= 3)) of
                true ->
                    V = xa_air_v_op_arg1(al_nth(1, As)),
                    Fs = xa_air_v_val_facts(V, Vt),
                    Lk = case al_truthy(xa_air_dp_packed_vec_kind_p(Fs)) of
                        true -> xa_air_r6vl_len_k(Fs);
                        false -> nil
                    end,
                    Prev = case al_truthy(xa_air_r6vl_fixed_vec_p(Fs)) of
                        true -> maps:get(V, LenM, nil);
                        false -> nil
                    end,
                    case ((not (Lk =:= nil orelse Lk =:= [])) andalso
                        al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_put(#{}, D, true)))) of
                        true -> xa_air_r6vl_scan_iv(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            B,
                            Vt,
                            Fn,
                            Blks,
                            Nb,
                            Idom,
                            LenM,
                            al_put(SubM, D, ['imm-i', Lk]),
                            al_put(DropM, D, true)
                        );
                        false -> case ((not (Prev =:= nil orelse Prev =:= [])) andalso
                            al_truthy(xa_air_r1_dom_p(al_car(Prev), B, Idom, Nb)) andalso
                            al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_put(#{}, D, true)))) of
                            true -> xa_air_r6vl_scan_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                B,
                                Vt,
                                Fn,
                                Blks,
                                Nb,
                                Idom,
                                LenM,
                                al_put(SubM, D, [var, al_cdr(Prev)]),
                                al_put(DropM, D, true)
                            );
                            false -> case ((Prev =:= nil orelse Prev =:= []) andalso al_truthy(xa_air_r6vl_fixed_vec_p(Fs))) of
                                true -> xa_air_r6vl_scan_iv(
                                    Iv,
                                    al_wrap((I + 1)),
                                    N,
                                    B,
                                    Vt,
                                    Fn,
                                    Blks,
                                    Nb,
                                    Idom,
                                    al_put(LenM, V, al_cons(B, D)),
                                    SubM,
                                    DropM
                                );
                                false -> xa_air_r6vl_scan_iv(Iv, al_wrap((I + 1)), N, B, Vt, Fn, Blks, Nb, Idom, LenM, SubM, DropM)
                            end
                        end
                    end;
                false -> xa_air_r6vl_scan_iv(Iv, al_wrap((I + 1)), N, B, Vt, Fn, Blks, Nb, Idom, LenM, SubM, DropM)
            end
    end.

% local
% -spec xa_air_r6vl_scan_rpo(any(), list(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r6vl_scan_rpo(Rpo, Blks, Nb, Vt, Fn, Idom, LenM, SubM, DropM) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> al_cons(SubM, DropM);
        false ->
            B = al_car(Rpo),
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            R = xa_air_r6vl_scan_iv(Iv, 0, al_len(Iv), B, Vt, Fn, Blks, Nb, Idom, LenM, SubM, DropM),
            xa_air_r6vl_scan_rpo(al_cdr(Rpo), Blks, Nb, Vt, Fn, Idom, al_nth(0, R), al_nth(1, R), al_nth(2, R))
    end.

% local
xa_air_r6vl_sub_op(O, SubM) ->
    Tg = xa_air_v_op_tag(O),
    case ((Tg =:= var) andalso maps:is_key(xa_air_v_op_arg1(O), SubM)) of
        true -> maps:get(xa_air_v_op_arg1(O), SubM, nil);
        false -> case (Tg =:= 'blk-ref') of
            true -> ['blk-ref', xa_air_v_op_arg1(O), xa_air_r6vl_sub_ops(xa_air_v_op_arg2(O), SubM, nil)];
            false -> case (Tg =:= 'sw-arm') of
                true -> A2 = xa_air_v_op_arg2(O),
                [
                    'sw-arm',
                    xa_air_v_op_arg1(O),
                    case (xa_air_v_op_tag(A2) =:= 'blk-ref') of
                        true -> ['blk-ref', xa_air_v_op_arg1(A2), xa_air_r6vl_sub_ops(xa_air_v_op_arg2(A2), SubM, nil)];
                        false -> A2
                    end
                ];
                false -> O
            end
        end
    end.

% local
xa_air_r6vl_sub_ops(Ops, SubM, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_r6vl_sub_ops(al_cdr(Ops), SubM, al_cons(xa_air_r6vl_sub_op(al_car(Ops), SubM), Acc))
    end.

% local
xa_air_r6vl_fold_ins(Ins) ->
    Op = al_str(xa_air_inst_op(Ins)),
    As = xa_air_inst_args(Ins),
    Ds = xa_air_inst_dsts(Ins),
    D = xa_air_r4_one_dst(Ins),
    case ((D =:= nil orelse D =:= []) orelse
        (not al_null(xa_air_inst_facts(Ins))) orelse
        (not (xa_list_len(As) =:= 2)) orelse
        (not (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-i')) orelse
        (not (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) orelse
        (not al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(0, As))))) orelse
        (not al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))))) of
        true -> Ins;
        false -> case ((Op =:= "l.ult") andalso
            (xa_air_v_op_arg1(al_nth(0, As)) >= 0) andalso
            (xa_air_v_op_arg1(al_nth(1, As)) >= 0)) of
            true -> Ok = (xa_air_v_op_arg1(al_nth(0, As)) < xa_air_v_op_arg1(al_nth(1, As))),
            xa_air_mk_inst(
                Ds,
                "l.eq",
                [
                    [
                        'imm-i',
                        case al_truthy(Ok) of
                            true -> 0;
                            false -> 1
                        end
                    ],
                    ['imm-i', 0]
                ],
                nil,
                xa_air_inst_src(Ins),
                xa_air_inst_attrs(Ins)
            );
            false -> case ((Op =:= "l.uge") andalso
                (xa_air_v_op_arg1(al_nth(0, As)) >= 0) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) >= 0)) of
                true -> Ok_1 = (xa_air_v_op_arg1(al_nth(0, As)) >= xa_air_v_op_arg1(al_nth(1, As))),
                xa_air_mk_inst(
                    Ds,
                    "l.eq",
                    [
                        [
                            'imm-i',
                            case al_truthy(Ok_1) of
                                true -> 0;
                                false -> 1
                            end
                        ],
                        ['imm-i', 0]
                    ],
                    nil,
                    xa_air_inst_src(Ins),
                    xa_air_inst_attrs(Ins)
                );
                false -> Ins
            end
        end
    end.

% local
% -spec xa_air_r6vl_rw_iv(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r6vl_rw_iv(Iv, I, N, SubM, DropM, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso maps:is_key(D, DropM)) of
                true -> xa_air_r6vl_rw_iv(Iv, al_wrap((I + 1)), N, SubM, DropM, Acc);
                false ->
                    Ni = xa_air_r6vl_fold_ins(
                        xa_air_mk_inst(
                            xa_air_inst_dsts(Ins),
                            xa_air_inst_op(Ins),
                            xa_air_r6vl_sub_ops(xa_air_inst_args(Ins), SubM, nil),
                            xa_air_inst_facts(Ins),
                            xa_air_inst_src(Ins),
                            xa_air_inst_attrs(Ins)
                        )
                    ),
                    xa_air_r6vl_rw_iv(Iv, al_wrap((I + 1)), N, SubM, DropM, al_cons(Ni, Acc))
            end
    end.

% local
% -spec xa_air_r6vl_rw_blks(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r6vl_rw_blks(Blks, B, Nb, SubM, DropM, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Niv = xa_air_r6vl_rw_iv(Iv, 0, al_len(Iv), SubM, DropM, nil),
            Ntm = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false ->
                    xa_air_mk_term(
                        xa_air_term_op(Tm),
                        xa_air_r6vl_sub_ops(xa_air_term_args(Tm), SubM, nil),
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    )
            end,
            xa_air_r6vl_rw_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                SubM,
                DropM,
                al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), xa_air_blk_params(Blk), Niv, Ntm, xa_air_blk_attrs(Blk)), Acc)
            )
    end.

xa_air_opt_r6_vec_len_opt_fn_ex(Fn, LpM) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case ((Nb < 1) orelse
                (not al_truthy(xa_air_r5_has_lenload_p(Blks, 0, Nb))) orelse
                (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb))) orelse
                (not al_truthy(xa_air_r3lp_fn_hdr_safe_p(Fn, Blks, Nb, LpM)))) of
                true -> Fn;
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    Vt = xa_air_fn_valtbl(Fn),
                    Pri = xa_air_opt_blks_pri(Blks, Bi),
                    Rpo = al_nth(1, Pri),
                    Idom = al_nth(2, Pri),
                    case (not (xa_list_len(Rpo) =:= Nb)) of
                        true -> Fn;
                        false ->
                            R = xa_air_r6vl_scan_rpo(Rpo, Blks, Nb, Vt, Fn, Idom, #{}, #{}, #{}),
                            case (al_len(al_cdr(R)) =:= 0) of
                                true -> Fn;
                                false ->
                                    xa_air_r2j_loop(
                                        xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, xa_air_r6vl_rw_blks(Blks, 0, Nb, al_car(R), al_cdr(R), nil))),
                                        16
                                    )
                            end
                    end
            end
    end.

xa_air_opt_r6_vec_len_opt_fn(Fn) ->
    xa_air_opt_r6_vec_len_opt_fn_ex(Fn, #{}).

% local
% -spec xa_air_r6us_scan_iv(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r6us_scan_iv(Iv, I, N, Vt, S32M, Sh3M, Sh6M, Add6M, Sub3M, Sub3kM) ->
    case (I >= N) of
        true -> [S32M, Sh3M, Sh6M, Add6M, Sub3M, Sub3kM];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case (D =:= nil orelse D =:= []) of
                true -> xa_air_r6us_scan_iv(Iv, al_wrap((I + 1)), N, Vt, S32M, Sh3M, Sh6M, Add6M, Sub3M, Sub3kM);
                false -> case (((Op =:= "l.sext") orelse (Op =:= "l.zext")) andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                    (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                    (al_str(xa_air_v_op_type(al_nth(1, As), Vt)) =:= "i32")) of
                    true -> xa_air_r6us_scan_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Vt,
                        al_put(S32M, D, true),
                        Sh3M,
                        Sh6M,
                        Add6M,
                        Sub3M,
                        Sub3kM
                    );
                    false -> case ((Op =:= "l.shl") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), S32M) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) of
                        true -> X = xa_air_v_op_arg1(al_nth(0, As)),
                        K = xa_air_v_op_arg1(al_nth(1, As)),
                        case (K =:= 3) of
                            true -> xa_air_r6us_scan_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                Vt,
                                S32M,
                                al_put(Sh3M, D, X),
                                Sh6M,
                                Add6M,
                                Sub3M,
                                Sub3kM
                            );
                            false -> case (K =:= 6) of
                                true -> xa_air_r6us_scan_iv(
                                    Iv,
                                    al_wrap((I + 1)),
                                    N,
                                    Vt,
                                    S32M,
                                    Sh3M,
                                    al_put(Sh6M, D, X),
                                    Add6M,
                                    Sub3M,
                                    Sub3kM
                                );
                                false -> xa_air_r6us_scan_iv(Iv, al_wrap((I + 1)), N, Vt, S32M, Sh3M, Sh6M, Add6M, Sub3M, Sub3kM)
                            end
                        end;
                        false -> case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso (xa_list_len(As) =:= 2)) of
                            true -> A0 = al_nth(0, As),
                            A1 = al_nth(1, As),
                            case ((Op =:= "l.add") andalso
                                (xa_air_v_op_tag(A0) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(A0), Sh6M) andalso
                                (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A1))) andalso
                                (xa_air_v_op_arg1(A1) >= -8388608) andalso
                                (xa_air_v_op_arg1(A1) =< 8388608) andalso
                                ((xa_air_v_op_arg1(A1) band 7) =:= 0)) of
                                true -> xa_air_r6us_scan_iv(
                                    Iv,
                                    al_wrap((I + 1)),
                                    N,
                                    Vt,
                                    S32M,
                                    Sh3M,
                                    Sh6M,
                                    al_put(Add6M, D, al_cons(maps:get(xa_air_v_op_arg1(A0), Sh6M, nil), al_div(xa_air_v_op_arg1(A1), 8))),
                                    Sub3M,
                                    Sub3kM
                                );
                                false -> case ((Op =:= "l.add") andalso
                                    (xa_air_v_op_tag(A1) =:= var) andalso
                                    maps:is_key(xa_air_v_op_arg1(A1), Sh6M) andalso
                                    (xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A0))) andalso
                                    (xa_air_v_op_arg1(A0) >= -8388608) andalso
                                    (xa_air_v_op_arg1(A0) =< 8388608) andalso
                                    ((xa_air_v_op_arg1(A0) band 7) =:= 0)) of
                                    true -> xa_air_r6us_scan_iv(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        Vt,
                                        S32M,
                                        Sh3M,
                                        Sh6M,
                                        al_put(Add6M, D, al_cons(maps:get(xa_air_v_op_arg1(A1), Sh6M, nil), al_div(xa_air_v_op_arg1(A0), 8))),
                                        Sub3M,
                                        Sub3kM
                                    );
                                    false -> case ((xa_air_v_op_tag(A0) =:= var) andalso
                                        maps:is_key(xa_air_v_op_arg1(A0), Sh3M) andalso
                                        (xa_air_v_op_tag(A1) =:= var) andalso
                                        maps:is_key(xa_air_v_op_arg1(A1), Sh3M)) of
                                        true -> xa_air_r6us_scan_iv(
                                            Iv,
                                            al_wrap((I + 1)),
                                            N,
                                            Vt,
                                            S32M,
                                            Sh3M,
                                            Sh6M,
                                            Add6M,
                                            al_put(Sub3M, D, [Op, maps:get(xa_air_v_op_arg1(A0), Sh3M, nil), maps:get(xa_air_v_op_arg1(A1), Sh3M, nil)]),
                                            Sub3kM
                                        );
                                        false -> case ((xa_air_v_op_tag(A0) =:= var) andalso
                                            maps:is_key(xa_air_v_op_arg1(A0), Sh3M) andalso
                                            (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A1))) andalso
                                            (xa_air_v_op_arg1(A1) >= -8388608) andalso
                                            (xa_air_v_op_arg1(A1) =< 8388608) andalso
                                            ((xa_air_v_op_arg1(A1) band 7) =:= 0)) of
                                            true -> K_1 = al_div(xa_air_v_op_arg1(A1), 8),
                                            xa_air_r6us_scan_iv(
                                                Iv,
                                                al_wrap((I + 1)),
                                                N,
                                                Vt,
                                                S32M,
                                                Sh3M,
                                                Sh6M,
                                                Add6M,
                                                Sub3M,
                                                al_put(Sub3kM, D, al_cons(maps:get(xa_air_v_op_arg1(A0), Sh3M, nil), case (Op =:= "l.sub") of
                                                    true -> K_1;
                                                    false -> al_wrap((0 - K_1))
                                                end))
                                            );
                                            false -> case ((Op =:= "l.add") andalso
                                                (xa_air_v_op_tag(A1) =:= var) andalso
                                                maps:is_key(xa_air_v_op_arg1(A1), Sh3M) andalso
                                                (xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A0))) andalso
                                                (xa_air_v_op_arg1(A0) >= -8388608) andalso
                                                (xa_air_v_op_arg1(A0) =< 8388608) andalso
                                                ((xa_air_v_op_arg1(A0) band 7) =:= 0)) of
                                                true -> xa_air_r6us_scan_iv(
                                                    Iv,
                                                    al_wrap((I + 1)),
                                                    N,
                                                    Vt,
                                                    S32M,
                                                    Sh3M,
                                                    Sh6M,
                                                    Add6M,
                                                    Sub3M,
                                                    al_put(Sub3kM, D, al_cons(maps:get(xa_air_v_op_arg1(A1), Sh3M, nil), al_wrap((0 - al_div(xa_air_v_op_arg1(A0), 8)))))
                                                );
                                                false -> xa_air_r6us_scan_iv(Iv, al_wrap((I + 1)), N, Vt, S32M, Sh3M, Sh6M, Add6M, Sub3M, Sub3kM)
                                            end
                                        end
                                    end
                                end
                            end;
                            false -> xa_air_r6us_scan_iv(Iv, al_wrap((I + 1)), N, Vt, S32M, Sh3M, Sh6M, Add6M, Sub3M, Sub3kM)
                        end
                    end
                end
            end
    end.

% local
% -spec xa_air_r6us_scan_rpo(any(), list(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r6us_scan_rpo(Rpo, Blks, Vt, S32M, Sh3M, Sh6M, Add6M, Sub3M, Sub3kM) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [Add6M, Sub3M, Sub3kM];
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, al_car(Rpo))),
            R = xa_air_r6us_scan_iv(Iv, 0, al_len(Iv), Vt, S32M, Sh3M, Sh6M, Add6M, Sub3M, Sub3kM),
            xa_air_r6us_scan_rpo(
                al_cdr(Rpo),
                Blks,
                Vt,
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R),
                al_nth(4, R),
                al_nth(5, R)
            )
    end.

% local
% -spec xa_air_r6us_rw_iv(list(), integer(), integer(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r6us_rw_iv(Iv, I, N, B, Nb, Idom, DbM, Vt, Add6M, Sub3M, Sub3kM, Tk, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Iv
                end,
                Tk,
                Chg
            ];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((D =:= nil orelse D =:= []) orelse
                (not al_null(xa_air_inst_facts(Ins))) orelse
                (not (xa_list_len(As) =:= 2))) of
                true -> xa_air_r6us_rw_iv(
                    Iv,
                    al_wrap((I + 1)),
                    N,
                    B,
                    Nb,
                    Idom,
                    DbM,
                    Vt,
                    Add6M,
                    Sub3M,
                    Sub3kM,
                    Tk,
                    al_cons(Ins, Acc),
                    Chg
                );
                false -> case ((Op =:= "l.sar") andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) =:= 3) andalso
                    maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), Add6M) andalso
                    al_truthy(begin
                        Pr = maps:get(xa_air_v_op_arg1(al_nth(0, As)), Add6M, nil),
                        Xdb = maps:get(al_car(Pr), DbM, nil),
                        case (not (Xdb =:= nil orelse Xdb =:= [])) of
                            true ->
                                xa_air_r1_dom_p(Xdb, B, Idom, Nb);
                            false -> nil
                        end
                    end)) of
                    true -> Pr_1 = maps:get(xa_air_v_op_arg1(al_nth(0, As)), Add6M, nil),
                    Snm = xa_air_opt_loop_fresh_blk("_r6s3_", "", 0, Vt, Tk),
                    Si = xa_air_mk_inst([[Snm, "i64"]], "l.shl", [[var, al_car(Pr_1)], ['imm-i', 3]], nil, nil, nil),
                    Ai = xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        "l.add",
                        [[var, Snm], ['imm-i', al_cdr(Pr_1)]],
                        nil,
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    ),
                    xa_air_r6us_rw_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        B,
                        Nb,
                        Idom,
                        DbM,
                        Vt,
                        Add6M,
                        Sub3M,
                        Sub3kM,
                        al_put(Tk, Snm, true),
                        [Ai | al_cons(Si, Acc)],
                        true
                    );
                    false -> case ((Op =:= "l.sar") andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) =:= 3) andalso
                        maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), Sub3M) andalso
                        al_truthy(begin
                            Tr = maps:get(xa_air_v_op_arg1(al_nth(0, As)), Sub3M, nil),
                            Da = maps:get(al_nth(1, Tr), DbM, nil),
                            Db = maps:get(al_nth(2, Tr), DbM, nil),
                            case (not (Da =:= nil orelse Da =:= [])) of
                                true ->
                                    case (not (Db =:= nil orelse Db =:= [])) of
                                        true ->
                                            case al_truthy(xa_air_r1_dom_p(Da, B, Idom, Nb)) of
                                                true ->
                                                    xa_air_r1_dom_p(Db, B, Idom, Nb);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                        end)) of
                        true -> Tr_1 = maps:get(xa_air_v_op_arg1(al_nth(0, As)), Sub3M, nil),
                        Ni = xa_air_mk_inst(
                            xa_air_inst_dsts(Ins),
                            al_nth(0, Tr_1),
                            [[var, al_nth(1, Tr_1)], [var, al_nth(2, Tr_1)]],
                            nil,
                            xa_air_inst_src(Ins),
                            xa_air_inst_attrs(Ins)
                        ),
                        xa_air_r6us_rw_iv(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            B,
                            Nb,
                            Idom,
                            DbM,
                            Vt,
                            Add6M,
                            Sub3M,
                            Sub3kM,
                            Tk,
                            al_cons(Ni, Acc),
                            true
                        );
                        false -> case (((Op =:= "l.eq") orelse (Op =:= "l.ne")) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(al_nth(1, As)) =:= 0) andalso
                            maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), Sub3kM) andalso
                            al_truthy(begin
                                Pr_2 = maps:get(xa_air_v_op_arg1(al_nth(0, As)), Sub3kM, nil),
                                Xdb_1 = maps:get(al_car(Pr_2), DbM, nil),
                                case (not (Xdb_1 =:= nil orelse Xdb_1 =:= [])) of
                                    true ->
                                        xa_air_r1_dom_p(Xdb_1, B, Idom, Nb);
                                    false -> nil
                                end
                            end)) of
                            true -> Pr_3 = maps:get(xa_air_v_op_arg1(al_nth(0, As)), Sub3kM, nil),
                            Ni_1 = xa_air_mk_inst(
                                xa_air_inst_dsts(Ins),
                                Op,
                                [[var, al_car(Pr_3)], ['imm-i', al_cdr(Pr_3)]],
                                nil,
                                xa_air_inst_src(Ins),
                                xa_air_inst_attrs(Ins)
                            ),
                            xa_air_r6us_rw_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                B,
                                Nb,
                                Idom,
                                DbM,
                                Vt,
                                Add6M,
                                Sub3M,
                                Sub3kM,
                                Tk,
                                al_cons(Ni_1, Acc),
                                true
                            );
                            false -> xa_air_r6us_rw_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                B,
                                Nb,
                                Idom,
                                DbM,
                                Vt,
                                Add6M,
                                Sub3M,
                                Sub3kM,
                                Tk,
                                al_cons(Ins, Acc),
                                Chg
                            )
                        end
                    end
                end
            end
    end.

% local
% -spec xa_air_r6us_rw_blks(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r6us_rw_blks(Blks, B, Nb, Idom, DbM, Vt, Add6M, Sub3M, Sub3kM, Tk, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blks
end, Chg);
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_r6us_rw_iv(Iv, 0, al_len(Iv), B, Nb, Idom, DbM, Vt, Add6M, Sub3M, Sub3kM, Tk, nil, nil),
            Nb1 = case al_truthy(al_nth(2, R)) of
                true ->
                    xa_air_mk_blk(
                        B,
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        al_nth(0, R),
                        xa_air_blk_term(Blk),
                        xa_air_blk_attrs(Blk)
                    );
                false -> Blk
            end,
            xa_air_r6us_rw_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Idom,
                DbM,
                Vt,
                Add6M,
                Sub3M,
                Sub3kM,
                al_nth(1, R),
                al_cons(Nb1, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(2, R) end
            )
    end.

xa_air_opt_r6_untag_shl_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case ((Nb < 1) orelse (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
                true -> Fn;
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    Vt = xa_air_fn_valtbl(Fn),
                    Pri = xa_air_opt_blks_pri(Blks, Bi),
                    Rpo = al_nth(1, Pri),
                    Idom = al_nth(2, Pri),
                    case (not (xa_list_len(Rpo) =:= Nb)) of
                        true -> Fn;
                        false ->
                            DbM = xa_air_r5ca_def_blks(Blks, 0, Nb, #{}),
                            Sc = xa_air_r6us_scan_rpo(Rpo, Blks, Vt, #{}, #{}, #{}, #{}, #{}, #{}),
                            R = xa_air_r6us_rw_blks(
                                Blks,
                                0,
                                Nb,
                                Idom,
                                DbM,
                                Vt,
                                al_nth(0, Sc),
                                al_nth(1, Sc),
                                al_nth(2, Sc),
                                #{},
                                nil,
                                nil
                            ),
                            case (not al_truthy(al_cdr(R))) of
                                true -> Fn;
                                false -> xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, al_car(R)))
                            end
                    end
            end
    end.

xa_air_opt_r5_post_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Fn0 = xa_air_r5ai_inv_rounds(xa_air_opt_l_cfg_dce(Fn), 6),
            Blks = xa_air_fn_blocks(Fn0),
            Nb = al_len(Blks),
            Fl = xa_air_r5_scan_flags(Blks, 0, Nb, 0),
            F0 = case (not ((Fl band 2) =:= 0)) of
                true -> xa_air_opt_r6_vec_len_opt_fn(Fn0);
                false -> Fn0
            end,
            F1 = case ((not (F0 =:= Fn0)) orelse (not ((Fl band 4) =:= 0))) of
                true -> xa_air_opt_r5_untag_affine_fn(F0);
                false -> F0
            end,
            F1b = case (F1 =:= F0) of
                true -> F1;
                false -> xa_air_opt_l_cfg_dce(xa_air_opt_r3_win_guard_fn(xa_air_opt_r4_i32_sar3_fn(xa_air_r2j_loop(F1, 16))))
            end,
            F1c = case ((not (F1b =:= Fn0)) orelse (not ((Fl band 8) =:= 0))) of
                true -> xa_air_opt_r6_untag_shl_fn(F1b);
                false -> F1b
            end,
            F2 = case ((not (F1c =:= Fn0)) orelse (not ((Fl band 16) =:= 0))) of
                true -> xa_air_opt_l_cfg_dce(xa_air_opt_r5_stride_bce_fn(F1c));
                false -> F1c
            end,
            F3 = case ((not (F2 =:= Fn0)) orelse (not ((Fl band 1) =:= 0))) of
                true -> xa_air_opt_r5_unbox_bits_lh_fn(F2);
                false -> F2
            end,
            F4 = xa_air_opt_r5_unbox_affine_iv_fn(F3),
            F4b = case ((F4 =:= F3) andalso (F3 =:= F2)) of
                true -> F4;
                false ->
                    U = xa_air_opt_r5_untag_affine_fn(F4),
                    case (U =:= F4) of
                        true -> F4;
                        false -> xa_air_opt_l_cfg_dce(xa_air_opt_r3_win_guard_fn(xa_air_opt_r4_i32_sar3_fn(xa_air_r2j_loop(U, 16))))
                    end
            end,
            F5 = case ((not (F4b =:= Fn0)) orelse (not ((Fl band 32) =:= 0))) of
                true -> xa_air_opt_r5_i32_range_fuse_fn(F4b);
                false -> F4b
            end,
            F6 = case ((not (F5 =:= Fn0)) orelse (not ((Fl band 64) =:= 0))) of
                true -> xa_air_opt_r5_cast_addr_fn(F5);
                false -> F5
            end,
            F7 = case ((not (F6 =:= Fn0)) orelse (not ((Fl band 128) =:= 0))) of
                true -> xa_air_opt_r5_sink_cold_use_fn(F6);
                false -> F6
            end,
            F8 = xa_air_opt_r7_fuse_bitmask_or_fn(F7),
            F9 = xa_air_opt_r6_post_fn(F8),
            F9
    end.

%% R6-4M: Post-inline module-wide fixed-typed-vector `(kind K)` & `(len-is N)` return-0 propagation!
%% Propagates `(kind i32-vec/i64-vec/f64-vec/f32-vec)` + `(len-is N)` across direct calls to proven
%% header-safe `ret0` module-local functions (`lp-m` from `xa-air-r3lp-collect`) AND across join-block phis
%% (fixing tailcall-inlined call dsts like `_tc_r44` and join phis like `mr_82` that lost `(kind i32-vec)` + `(len-is 128)`!),
%% then re-runs `vec-len-opt` + `stride-bce` on any updated function!
xa_air_r6m_kind_fact(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Fs)) andalso
            (al_str(al_car(al_car(Fs))) =:= "kind") andalso
            al_pairp(al_cdr(al_car(Fs))) andalso
            al_truthy(begin
                K = al_str(al_nth(1, al_car(Fs))),
                ((K =:= "i64-vec") orelse (K =:= "i32-vec") orelse (K =:= "f64-vec") orelse (K =:= "f32-vec"))
            end)) of
            true -> al_car(Fs);
            false -> xa_air_r6m_kind_fact(al_cdr(Fs))
        end
    end.

% local
xa_air_r6m_init_ps(Ps, Km) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Km;
        false ->
            P = al_car(Ps),
            Kf = xa_air_r6m_kind_fact(xa_air_v_param_facts(P)),
            xa_air_r6m_init_ps(
                al_cdr(Ps),
                case (Kf =:= nil orelse Kf =:= []) of
                    true -> Km;
                    false -> al_put(Km, xa_air_v_param_name(P), Kf)
                end
            )
    end.

% local
% -spec xa_air_r6m_init_is(list(), integer(), integer(), any()) -> any().
xa_air_r6m_init_is(Iv, I, N, Km) ->
    case (I >= N) of
        true -> Km;
        false ->
            Ins = al_at(Iv, I),
            Ds = xa_air_inst_dsts(Ins),
            Kf = xa_air_r6m_kind_fact(xa_air_inst_facts(Ins)),
            xa_air_r6m_init_is(
                Iv,
                al_wrap((I + 1)),
                N,
                case ((is_list(Ds) andalso Ds =/= []) andalso
                    al_null(al_cdr(Ds)) andalso
                    (not (Kf =:= nil orelse Kf =:= []))) of
                    true -> al_put(Km, xa_air_v_param_name(al_car(Ds)), Kf);
                    false -> Km
                end
            )
    end.

% local
% -spec xa_air_r6m_init_blks(list(), integer(), integer(), any()) -> any().
xa_air_r6m_init_blks(Blks, B, Nb, Km) ->
    case (B >= Nb) of
        true -> Km;
        false ->
            Blk = al_at(Blks, B),
            K1 = xa_air_r6m_init_ps(xa_air_blk_params(Blk), Km),
            xa_air_r6m_init_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                xa_air_r6m_init_is(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), K1)
            )
    end.

% local
xa_air_r6m_rw_ps(Ps, Km, Acc, Chg) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(lists:reverse(Acc), Chg);
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            Kf = maps:get(Pn, Km, nil),
            case ((Kf =:= nil orelse Kf =:= []) orelse
                (not al_null(xa_air_r6m_kind_fact(xa_air_v_param_facts(P))))) of
                true -> xa_air_r6m_rw_ps(al_cdr(Ps), Km, al_cons(P, Acc), Chg);
                false ->
                    xa_air_r6m_rw_ps(
                        al_cdr(Ps),
                        Km,
                        al_cons([Pn, xa_air_v_param_type(P), al_cons(Kf, xa_air_v_param_facts(P))], Acc),
                        true
                    )
            end
    end.

% local
% -spec xa_air_r6m_rw_is(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r6m_rw_is(Iv, I, N, Km, Acc, Chg) ->
    case (I >= N) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Iv
end, Chg);
        false ->
            Ins = al_at(Iv, I),
            Ds = xa_air_inst_dsts(Ins),
            Dnm = case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                al_null(xa_air_r6m_kind_fact(xa_air_inst_facts(Ins)))) of
                true -> xa_air_v_param_name(al_car(Ds));
                false -> nil
            end,
            Kf = case (Dnm =:= nil orelse Dnm =:= []) of
                true -> nil;
                false -> maps:get(Dnm, Km, nil)
            end,
            case (Kf =:= nil orelse Kf =:= []) of
                true -> xa_air_r6m_rw_is(Iv, al_wrap((I + 1)), N, Km, al_cons(Ins, Acc), Chg);
                false ->
                    xa_air_r6m_rw_is(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Km,
                        al_cons(xa_air_mk_inst(
                            Ds,
                            xa_air_inst_op(Ins),
                            xa_air_inst_args(Ins),
                            al_cons(Kf, xa_air_inst_facts(Ins)),
                            xa_air_inst_src(Ins),
                            xa_air_inst_attrs(Ins)
                        ), Acc),
                        true
                    )
            end
    end.

% local
% -spec xa_air_r6m_rw_blks(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r6m_rw_blks(Blks, B, Nb, Km, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blks
end, Chg);
        false ->
            Blk = al_at(Blks, B),
            Rp = case (B =:= 0) of
                true -> [xa_air_blk_params(Blk)];
                false -> xa_air_r6m_rw_ps(xa_air_blk_params(Blk), Km, nil, nil)
            end,
            Ri = xa_air_r6m_rw_is(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), Km, nil, nil),
            C1 = case al_cdr(Rp) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(Ri) end,
            Nbk = case al_truthy(C1) of
                true ->
                    xa_air_mk_blk(
                        B,
                        xa_air_blk_name(Blk),
                        case al_truthy(al_cdr(Rp)) of
                            true -> al_car(Rp);
                            false -> xa_air_blk_params(Blk)
                        end,
                        al_car(Ri),
                        xa_air_blk_term(Blk),
                        xa_air_blk_attrs(Blk)
                    );
                false -> Blk
            end,
            xa_air_r6m_rw_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Km,
                al_cons(Nbk, Acc),
                case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> C1 end
            )
    end.

% local
% -spec xa_air_r6m_sync_fn(any(), list()) -> any().
xa_air_r6m_sync_fn(Fn, Nblks) ->
    Ps0 = xa_air_blk_params(al_at(Nblks, 0)),
    Fn1 = xa_air_mk_fn(
        xa_air_fn_name(Fn),
        Ps0,
        xa_air_fn_rets(Fn),
        xa_air_fn_effects(Fn),
        xa_air_fn_caps(Fn),
        Nblks,
        xa_air_fn_valtbl(Fn),
        xa_air_fn_valord(Fn),
        xa_air_fn_blkidx(Fn),
        xa_air_fn_attrs(Fn)
    ),
    xa_air_opt_rebuild_fn(Fn1, Nblks).

% local
xa_air_r6m_prop_kind_fn(Fn, LpM) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            K0 = xa_air_r6m_init_blks(Blks, 0, Nb, #{}),
            case (al_len(K0) =:= 0) of
                true -> Fn;
                false ->
                    Pm = xa_air_r3lp_scan_blks(Blks, 0, Nb, xa_air_fn_blkidx(Fn), #{}),
                    K1 = xa_air_r3lp_fix(Blks, Nb, LpM, Pm, maps:keys(Pm), K0, 8),
                    R = xa_air_r6m_rw_blks(Blks, 0, Nb, K1, nil, nil),
                    case al_truthy(al_cdr(R)) of
                        true -> xa_air_r6m_sync_fn(Fn, al_car(R));
                        false -> Fn
                    end
            end
    end.

% local
xa_air_r6m_prop_len_fn(Fn, LpM) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Fn0 = xa_air_opt_l_cfg_dce(Fn),
            Blks = xa_air_fn_blocks(Fn0),
            Nb = al_len(Blks),
            L0 = xa_air_r3lp_init_blks(Blks, 0, Nb, #{}),
            case (al_len(L0) =:= 0) of
                true -> Fn;
                false ->
                    Pm = xa_air_r3lp_scan_blks(Blks, 0, Nb, xa_air_fn_blkidx(Fn0), #{}),
                    L1 = xa_air_r3lp_fix(Blks, Nb, LpM, Pm, maps:keys(Pm), L0, 8),
                    case (not al_truthy(xa_air_r3lp_fn_hdr_safe_p_ex(Fn0, Blks, Nb, LpM, L1))) of
                        true -> Fn;
                        false ->
                            R = xa_air_r3lp_rw_blks(Blks, 0, Nb, L1, nil, nil),
                            case al_truthy(al_cdr(R)) of
                                true ->
                                    Sf = xa_air_r6m_sync_fn(Fn0, al_car(R)),
                                    case al_truthy(xa_air_ptw_cold_wrap_p(Sf)) of
                                        true -> Sf;
                                        false -> xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_post_ro(xa_air_r2j_loop(xa_air_opt_l_fn_core(Sf), 16), nil))
                                    end;
                                false -> Fn
                            end
                    end
            end
    end.

% local
xa_air_r6m_map_one(F0, LpM) ->
    F1 = xa_air_r6m_prop_kind_fn(F0, LpM),
    F2 = xa_air_r6m_prop_len_fn(F1, LpM),
    case (((F1 =:= F0) andalso (F2 =:= F1)) orelse al_truthy(xa_air_ptw_cold_wrap_p(F2))) of
        true -> al_cons(F2, (not (F2 =:= F0)));
        false ->
            F3 = xa_air_r2j_loop(
                xa_air_opt_r5_cast_addr_fn(xa_air_opt_r5_stride_bce_fn(xa_air_opt_r6_vec_len_opt_fn_ex(xa_air_opt_r3_win_guard_fn(F2), LpM))),
                16
            ),
            al_cons(F3, (not (F3 =:= F0)))
    end.

% local
xa_air_r6m_par_task(T0) ->
    xa_air_r6m_map_one(al_car(T0), al_cdr(T0)).

% local
xa_air_r6m_par_mk(Fns, LpM, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> xa_air_r6m_par_mk(al_cdr(Fns), LpM, al_cons(al_cons(al_car(Fns), LpM), Acc))
    end.

% local
% -spec xa_air_r6m_par_unp(list(), integer(), integer(), any(), any()) -> any().
xa_air_r6m_par_unp(V, I, N, Acc, Chg) ->
    case (I >= N) of
        true -> al_cons(lists:reverse(Acc), Chg);
        false ->
            P = al_at(V, I),
            xa_air_r6m_par_unp(
                V,
                al_wrap((I + 1)),
                N,
                al_cons(al_car(P), Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(P) end
            )
    end.

% local
xa_air_r6m_map_fns(Fns, LpM, Acc, Chg) ->
    case ((Acc =:= nil orelse Acc =:= []) andalso (xa_list_len(Fns) >= 8)) of
        true ->
            Rv = pmap_vec(fun xa_air_r6m_par_task/1, xa_air_r6m_par_mk(Fns, LpM, nil)),
            xa_air_r6m_par_unp(Rv, 0, al_len(Rv), nil, nil);
        false ->
            case (Fns =:= nil orelse Fns =:= []) of
                true -> al_cons(lists:reverse(Acc), Chg);
                false ->
                    R = xa_air_r6m_map_one(al_car(Fns), LpM),
                    xa_air_r6m_map_fns(
                        al_cdr(Fns),
                        LpM,
                        al_cons(al_car(R), Acc),
                        case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(R) end
                    )
            end
    end.

%% Extract `(cons base-var c0)` from `a0 = (var v)` where `v = (l.add base-var (i c0))` (`c0 > 0`) or `(cons v 0)`!
% local
xa_air_r6_r3lp_add_base_c(V, DefM) ->
    Di = maps:get(V, DefM, nil),
    case ((Di =:= nil orelse Di =:= []) orelse
        (not (al_str(xa_air_inst_op(Di)) =:= "l.add")) orelse
        (not (xa_list_len(xa_air_inst_args(Di)) =:= 2))) of
        true -> al_cons(V, 0);
        false ->
            P0 = al_nth(0, xa_air_inst_args(Di)),
            P1 = al_nth(1, xa_air_inst_args(Di)),
            case ((xa_air_v_op_tag(P0) =:= var) andalso
                (xa_air_v_op_tag(P1) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(P1))) andalso
                (xa_air_v_op_arg1(P1) > 0) andalso
                (xa_air_v_op_arg1(P1) =< 1048576)) of
                true -> al_cons(xa_air_v_op_arg1(P0), xa_air_v_op_arg1(P1));
                false -> case ((xa_air_v_op_tag(P1) =:= var) andalso
                    (xa_air_v_op_tag(P0) =:= 'imm-i') andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(P0))) andalso
                    (xa_air_v_op_arg1(P0) > 0) andalso
                    (xa_air_v_op_arg1(P0) =< 1048576)) of
                    true -> al_cons(xa_air_v_op_arg1(P1), xa_air_v_op_arg1(P0));
                    false -> al_cons(V, 0)
                end
            end
    end.

%% Record downward mod-8 bucket max `d:<len>:<vn>:<c1/8> -> c1` when `v = (l.add vn c1)` (`c1 >= 0`) and `vn` is
%% provably a multiple of 8 (`l.shl _ k` with `k >= 3` or `l.val.bits (fix)`): since `vn % 8 == 0`, `(u64)(vn + c1) < len`
%% proves `0 <= vn + c <= vn + c1 < len` for EVERY `0 <= c <= c1` with `floor(c/8) == floor(c1/8)`!
xa_air_r6_r3lp_add_mod8_hi(Base, V, DefM, Vt, NnM) ->
    Bc = xa_air_r6_r3lp_add_base_c(V, DefM),
    Vn = al_car(Bc),
    C1 = al_cdr(Bc),
    case (C1 =< 0) of
        true -> NnM;
        false ->
            Si = maps:get(Vn, DefM, nil),
            M8 = case (not (Si =:= nil orelse Si =:= [])) of
                true ->
                    case case (al_str(xa_air_inst_op(Si)) =:= "l.shl") of
                        true ->
                            case (xa_list_len(xa_air_inst_args(Si)) =:= 2) of
                                true ->
                                    case (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Si))) =:= 'imm-i') of
                                        true ->
                                            case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Si))))) of
                                                true ->
                                                    ((xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Si))) >= 3) andalso
                                                        (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Si))) =< 6));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (al_str(xa_air_inst_op(Si)) =:= "l.val.bits") of
                                true ->
                                    case (xa_list_len(xa_air_inst_args(Si)) =:= 1) of
                                        true ->
                                            case (xa_air_v_op_tag(al_car(xa_air_inst_args(Si))) =:= var) of
                                                true ->
                                                    xa_air_r5sb_has_fix_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_car(xa_air_inst_args(Si))), Vt));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end;
                false -> nil
            end,
            case (not al_truthy(M8)) of
                true -> NnM;
                false ->
                    Dk = xa_air_r3lp_pair_key(
                        Base,
                        ("d:" ++ al_str(al_len(Vn)) ++ ":" ++ Vn ++ ":" ++ al_str(al_div(C1, 8)))
                    ),
                    Od = maps:get(Dk, NnM, nil),
                    case ((Od =:= nil orelse Od =:= []) orelse (C1 > Od)) of
                        true -> al_put(NnM, Dk, C1);
                        false -> NnM
                    end
            end
    end.

%% Relocated verbatim from `src/xa_air_opt_r3.aln` to keep `r3.aln` <= 3,000 LOC.
xa_air_r3lp_pvk_of(Vt, L1) ->
    al_cons(pvk, al_map_fold(fun(Acc, Base, Ent) -> Fs = al_nth(2, Ent),
    case (al_truthy(xa_air_dp_packed_vec_kind_p(Fs)) andalso
        (not al_null(xa_air_r6_r3lp_len_k_ex(Base, Fs, L1)))) of
        true -> al_cons(Base, Acc);
        false -> Acc
    end end, nil, Vt)).

% local
% -spec xa_air_r3lp_nn_const_ult(any(), integer(), any(), any(), any(), any()) -> any().
xa_air_r3lp_nn_const_ult(A0, Kv, DefM, Vt, NnM, L1) ->
    Pv = maps:get("x00pvk", NnM, nil),
    Ks = case (is_list(Pv) andalso Pv =/= []) of
        true -> al_cdr(Pv);
        false -> al_cdr(xa_air_r3lp_pvk_of(Vt, L1))
    end,
    case (Ks =:= nil orelse Ks =:= []) of
        true -> NnM;
        false ->
            xa_air_r6_r3lp_add_const_ult(
                Ks,
                A0,
                case (xa_air_v_op_tag(A0) =:= var) of
                    true -> xa_air_r6_r3lp_add_key(xa_air_v_op_arg1(A0), DefM);
                    false -> nil
                end,
                Kv,
                xa_air_r6_r3lp_ult_min_len(A0, DefM, Vt),
                DefM,
                Vt,
                NnM,
                L1
            )
    end.

% -spec xa_air_r3lp_nn_edge(integer(), integer(), list(), any(), any(), any(), any(), any()) -> any().
xa_air_r3lp_nn_edge(P, K, Blks, Pc, DefM, Vt, NnM, L1) ->
    Pblk = al_at(Blks, P),
    Tm = xa_air_blk_term(Pblk),
    Knm = al_str(xa_air_blk_name(al_at(Blks, K))),
    case ((Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
        (not (maps:get(K, Pc, nil) =:= 1))) of
        true -> NnM;
        false ->
            Tas = xa_air_term_args(Tm),
            IsT = ((xa_list_len(Tas) >= 3) andalso
                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                (al_str(xa_air_v_op_arg1(al_nth(1, Tas))) =:= Knm) andalso
                ((not (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')) orelse
                    (not (al_str(xa_air_v_op_arg1(al_nth(2, Tas))) =:= Knm)))),
            Pr = case al_truthy(IsT) of
                true -> xa_air_r3lp_br_ult_pair(al_nth(0, Tas), DefM, Vt);
                false -> nil
            end,
            case (not (Pr =:= nil orelse Pr =:= [])) of
                true -> Base = al_car(Pr),
                Nn1 = al_put(NnM, xa_air_r3lp_pair_key(Base, al_cdr(Pr)), true),
                Ci = maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), DefM, nil),
                A0 = case (not (Ci =:= nil orelse Ci =:= [])) of
                    true -> al_nth(0, xa_air_inst_args(Ci));
                    false -> nil
                end,
                Ak = case ((not (A0 =:= nil orelse A0 =:= [])) andalso (xa_air_v_op_tag(A0) =:= var)) of
                    true -> xa_air_r6_r3lp_add_key(xa_air_v_op_arg1(A0), DefM);
                    false -> nil
                end,
                Nn2 = case (Ak =:= nil orelse Ak =:= []) of
                    true -> Nn1;
                    false -> al_put(Nn1, xa_air_r3lp_pair_key(Base, Ak), true)
                end,
                Nn2b = case ((not (A0 =:= nil orelse A0 =:= [])) andalso (xa_air_v_op_tag(A0) =:= var)) of
                    true -> xa_air_r6_r3lp_add_mod8_hi(Base, xa_air_v_op_arg1(A0), DefM, Vt, Nn2);
                    false -> Nn2
                end,
                Ml = case (A0 =:= nil orelse A0 =:= []) of
                    true -> 0;
                    false -> xa_air_r6_r3lp_ult_min_len(A0, DefM, Vt)
                end,
                Oml = maps:get(("ml:" ++ Base), Nn2b, nil),
                case ((Ml > 0) andalso ((Oml =:= nil orelse Oml =:= []) orelse (Ml > Oml))) of
                    true -> al_put(Nn2b, ("ml:" ++ Base), Ml);
                    false -> Nn2b
                end;
                false -> case (al_truthy(IsT) andalso (xa_air_v_op_tag(al_nth(0, Tas)) =:= var)) of
                    true -> Ci_1 = maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), DefM, nil),
                    Cas = case ((not (Ci_1 =:= nil orelse Ci_1 =:= [])) andalso (al_str(xa_air_inst_op(Ci_1)) =:= "l.ult")) of
                        true -> xa_air_inst_args(Ci_1);
                        false -> nil
                    end,
                    case ((xa_list_len(Cas) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Cas)))) andalso
                        (xa_air_v_op_arg1(al_nth(1, Cas)) > 0)) of
                        true -> xa_air_r3lp_nn_const_ult(al_nth(0, Cas), xa_air_v_op_arg1(al_nth(1, Cas)), DefM, Vt, NnM, L1);
                        false -> case (xa_list_len(Cas) =:= 2) of
                            true -> xa_air_r6_r3lp_add_wg_ult(al_nth(0, Cas), al_nth(1, Cas), DefM, Vt, NnM);
                            false -> NnM
                        end
                    end;
                    false -> NnM
                end
            end
    end.

% local
% -spec xa_air_r3lp_nn_param_base(any(), list(), any(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3lp_nn_param_base(Preds, Blks, Knm, Pi, Idom, Pc, DefM, Vt, NnM, CandB) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> CandB;
        false ->
            B = al_car(Preds),
            Tm = xa_air_blk_term(al_at(Blks, B)),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> xa_air_r3lp_nn_param_base(al_cdr(Preds), Blks, Knm, Pi, Idom, Pc, DefM, Vt, NnM, CandB);
                false ->
                    Top = al_str(xa_air_term_op(Tm)),
                    Tas = xa_air_term_args(Tm),
                    Bpr = case ((Top =:= "br") andalso (xa_list_len(Tas) >= 3)) of
                        true -> xa_air_r3lp_br_ult_pair(al_nth(0, Tas), DefM, Vt);
                        false -> nil
                    end,
                    Ppr = xa_air_r6_r3lp_sole_pred_ult(B, Blks, Idom, Pc, DefM, Vt),
                    Nb1 = xa_air_r3lp_nn_targs(Tas, Knm, Pi, Bpr, Ppr, true, Vt, NnM, CandB),
                    case (Nb1 =:= bad) of
                        true -> bad;
                        false -> xa_air_r3lp_nn_param_base(al_cdr(Preds), Blks, Knm, Pi, Idom, Pc, DefM, Vt, NnM, Nb1)
                    end
            end
    end.

% local
% -spec xa_air_r3lp_nn_targs(any(), any(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3lp_nn_targs(Tas, Knm, Pi, Bpr, Ppr, FirstBrP, Vt, NnM, CandB) ->
    case (Tas =:= nil orelse Tas =:= []) of
        true -> CandB;
        false ->
            O = al_car(Tas),
            Tg = xa_air_v_op_tag(O),
            case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(O)) =:= Knm)) of
                true -> As = al_nth(2, O),
                A = case (Pi < xa_list_len(As)) of
                    true -> al_nth(Pi, As);
                    false -> nil
                end,
                Eb = case (A =:= nil orelse A =:= []) of
                    true -> bad;
                    false -> case (al_truthy(FirstBrP) andalso
                        (not (Bpr =:= nil orelse Bpr =:= [])) andalso
                        (xa_air_v_op_tag(A) =:= var) andalso
                        (("v:" ++ xa_air_v_op_arg1(A)) =:= al_cdr(Bpr))) of
                        true -> al_car(Bpr);
                        false -> case ((not (Ppr =:= nil orelse Ppr =:= [])) andalso
                            (xa_air_v_op_tag(A) =:= var) andalso
                            (("v:" ++ xa_air_v_op_arg1(A)) =:= al_cdr(Ppr))) of
                            true -> al_car(Ppr);
                            false -> case ((not (CandB =:= nil orelse CandB =:= [])) andalso
                                al_truthy(xa_air_r3lp_idx_safe_p(CandB, A, Vt, NnM))) of
                                true -> CandB;
                                false -> bad
                            end
                        end
                    end
                end,
                case (Eb =:= bad) of
                    true -> bad;
                    false -> case ((not (CandB =:= nil orelse CandB =:= [])) andalso (not (CandB =:= Eb))) of
                        true -> bad;
                        false -> xa_air_r3lp_nn_targs(al_cdr(Tas), Knm, Pi, Bpr, Ppr, nil, Vt, NnM, Eb)
                    end
                end;
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_r3lp_nn_targs(al_cons(al_nth(2, O), al_cdr(Tas)), Knm, Pi, nil, Ppr, nil, Vt, NnM, CandB);
                    false -> xa_air_r3lp_nn_targs(
                        al_cdr(Tas),
                        Knm,
                        Pi,
                        Bpr,
                        Ppr,
                        case (Tg =:= 'blk-ref') of
                            true -> nil;
                            false -> FirstBrP
                        end,
                        Vt,
                        NnM,
                        CandB
                    )
                end
            end
    end.

% -spec xa_air_r3lp_nn_add_ps(any(), integer(), list(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3lp_nn_add_ps(Ps, Pi, Blks, Preds, Knm, Idom, Pc, DefM, Vt, NnM, L1) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Preds =:= nil orelse Preds =:= [])) of
        true -> NnM;
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            IsI64 = (al_str(xa_air_v_param_type(P)) =:= "i64"),
            Base = case al_truthy(IsI64) of
                true -> xa_air_r3lp_nn_param_base(Preds, Blks, Knm, Pi, Idom, Pc, DefM, Vt, NnM, nil);
                false -> bad
            end,
            Nn1 = case (is_list(Base) andalso (al_len(Base) > 0)) of
                true -> al_put(NnM, xa_air_r3lp_pair_key(Base, ("v:" ++ Pn)), true);
                false -> case al_truthy(IsI64) of
                    true -> xa_air_r6_r3lp_add_const_param(Pn, Pi, Preds, Blks, Knm, Idom, Pc, DefM, Vt, NnM, L1);
                    false -> NnM
                end
            end,
            xa_air_r3lp_nn_add_ps(al_cdr(Ps), al_wrap((Pi + 1)), Blks, Preds, Knm, Idom, Pc, DefM, Vt, Nn1, L1)
    end.

% local
xa_air_r6_r3lp_len_k_ex(Base, Fs, L1) ->
    K0 = xa_air_r6vl_len_k(Fs),
    case (not (K0 =:= nil orelse K0 =:= [])) of
        true -> K0;
        false -> case (L1 =:= nil orelse L1 =:= []) of
            true -> nil;
            false -> Lf = maps:get(Base, L1, nil),
            case ((is_list(Lf) andalso Lf =/= []) andalso
                al_pairp(al_cdr(Lf)) andalso
                al_truthy(xa_air_s3_fixnum_p(al_car(al_cdr(Lf)))) andalso
                (al_car(al_cdr(Lf)) >= 0)) of
                true -> al_car(al_cdr(Lf));
                false -> nil
            end
        end
    end.

% -spec xa_air_r6_r3lp_l1_in_base_p(any(), integer(), any()) -> any().
xa_air_r6_r3lp_l1_in_base_p(Base, K, L1) ->
    case ((L1 =:= nil orelse L1 =:= []) orelse (K < 0)) of
        true -> nil;
        false ->
            Lf = maps:get(Base, L1, nil),
            case (is_list(Lf) andalso Lf =/= []) of
                true ->
                    case al_pairp(al_cdr(Lf)) of
                        true ->
                            case al_truthy(xa_air_s3_fixnum_p(al_car(al_cdr(Lf)))) of
                                true ->
                                    (K < al_car(al_cdr(Lf)));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Collect `i64` vars provably multiples of 8 (`vn % 8 == 0`):
%%  (1) `(l.shl _ k)` (`3 <= k <= 6`), `(l.val.bits (fix))`, `(l.add/sub a b)` of two mult-of-8 ops,
%%  (2) block params whose EVERY incoming edge passes a var already in `m8` (or a mult-of-8 `imm-i` or self)!
% local
xa_air_r6_r3lp_m8_op_p(O, M8) ->
    Tg = xa_air_v_op_tag(O),
    case (Tg =:= var) of
        true -> maps:is_key(xa_air_v_op_arg1(O), M8);
        false -> case (Tg =:= 'imm-i') of
            true -> case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(O))) of
                true ->
                    ((xa_air_v_op_arg1(O) band 7) =:= 0);
                false -> nil
            end;
            false -> nil
        end
    end.

% local
% -spec xa_air_r6_r3lp_m8_iv(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r6_r3lp_m8_iv(Iv, I, N, Vt, M8, Chg) ->
    case (I >= N) of
        true -> al_cons(M8, Chg);
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((D =:= nil orelse D =:= []) orelse maps:is_key(D, M8)) of
                true -> xa_air_r6_r3lp_m8_iv(Iv, al_wrap((I + 1)), N, Vt, M8, Chg);
                false ->
                    Ok = case case (Op =:= "l.shl") of
                        true ->
                            case (xa_list_len(As) =:= 2) of
                                true ->
                                    case (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') of
                                        true ->
                                            case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) of
                                                true ->
                                                    ((xa_air_v_op_arg1(al_nth(1, As)) >= 3) andalso (xa_air_v_op_arg1(al_nth(1, As)) =< 6));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case case (Op =:= "l.val.bits") of
                                true ->
                                    case (xa_list_len(As) =:= 1) of
                                        true ->
                                            case (xa_air_v_op_tag(al_car(As)) =:= var) of
                                                true ->
                                                    xa_air_r5sb_has_fix_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_car(As)), Vt));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case ((Op =:= "l.add") orelse (Op =:= "l.sub")) of
                                        true ->
                                            case (xa_list_len(As) =:= 2) of
                                                true ->
                                                    case al_truthy(xa_air_r6_r3lp_m8_op_p(al_nth(0, As), M8)) of
                                                        true ->
                                                            xa_air_r6_r3lp_m8_op_p(al_nth(1, As), M8);
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end
                    end,
                    xa_air_r6_r3lp_m8_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Vt,
                        case al_truthy(Ok) of
                            true -> al_put(M8, D, true);
                            false -> M8
                        end,
                        case Chg of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> Ok end
                    )
            end
    end.

% local
% -spec xa_air_r6_r3lp_m8_blks(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r6_r3lp_m8_blks(Blks, B, Nb, Vt, M8, Chg) ->
    case (B >= Nb) of
        true -> al_cons(M8, Chg);
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            R = xa_air_r6_r3lp_m8_iv(Iv, 0, al_len(Iv), Vt, M8, Chg),
            xa_air_r6_r3lp_m8_blks(Blks, al_wrap((B + 1)), Nb, Vt, al_car(R), al_cdr(R))
    end.

% local
% -spec xa_air_r6_r3lp_m8_args_ok(any(), integer(), any(), any(), any()) -> any().
xa_air_r6_r3lp_m8_args_ok(Argss, Pi, Pn, M8, Seen) ->
    case (Argss =:= nil orelse Argss =:= []) of
        true -> Seen;
        false ->
            As = al_car(Argss),
            A = case (Pi < xa_list_len(As)) of
                true -> al_nth(Pi, As);
                false -> nil
            end,
            case (A =:= nil orelse A =:= []) of
                true -> nil;
                false -> case ((xa_air_v_op_tag(A) =:= var) andalso (xa_air_v_op_arg1(A) =:= Pn)) of
                    true -> xa_air_r6_r3lp_m8_args_ok(al_cdr(Argss), Pi, Pn, M8, Seen);
                    false -> case al_truthy(xa_air_r6_r3lp_m8_op_p(A, M8)) of
                        true -> xa_air_r6_r3lp_m8_args_ok(al_cdr(Argss), Pi, Pn, M8, true);
                        false -> nil
                    end
                end
            end
    end.

% local
% -spec xa_air_r6_r3lp_m8_ps(any(), integer(), any(), any(), any()) -> any().
xa_air_r6_r3lp_m8_ps(Ps, Pi, Argss, M8, Chg) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Argss =:= nil orelse Argss =:= [])) of
        true -> al_cons(M8, Chg);
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            case (maps:is_key(Pn, M8) orelse (not (al_str(xa_air_v_param_type(P)) =:= "i64"))) of
                true -> xa_air_r6_r3lp_m8_ps(al_cdr(Ps), al_wrap((Pi + 1)), Argss, M8, Chg);
                false ->
                    Ok = xa_air_r6_r3lp_m8_args_ok(Argss, Pi, Pn, M8, nil),
                    xa_air_r6_r3lp_m8_ps(
                        al_cdr(Ps),
                        al_wrap((Pi + 1)),
                        Argss,
                        case al_truthy(Ok) of
                            true -> al_put(M8, Pn, true);
                            false -> M8
                        end,
                        case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Ok end
                    )
            end
    end.

% local
% -spec xa_air_r6_r3lp_m8_pblks(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r6_r3lp_m8_pblks(Blks, B, Nb, It, IncM, M8, Chg) ->
    case (B >= Nb) of
        true -> al_cons(M8, Chg);
        false ->
            Blk = al_at(Blks, B),
            Knm = al_str(xa_air_blk_name(Blk)),
            case (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) orelse maps:is_key(Knm, It)) of
                true -> xa_air_r6_r3lp_m8_pblks(Blks, al_wrap((B + 1)), Nb, It, IncM, M8, Chg);
                false ->
                    R = xa_air_r6_r3lp_m8_ps(xa_air_blk_params(Blk), 0, maps:get(Knm, IncM, nil), M8, Chg),
                    xa_air_r6_r3lp_m8_pblks(Blks, al_wrap((B + 1)), Nb, It, IncM, al_car(R), al_cdr(R))
            end
    end.

% local
% -spec xa_air_r6_r3lp_m8_fix(list(), integer(), any(), any(), any(), any(), integer()) -> any().
xa_air_r6_r3lp_m8_fix(Blks, Nb, It, IncM, Vt, M8, Rem) ->
    case (Rem =< 0) of
        true -> M8;
        false ->
            R1 = xa_air_r6_r3lp_m8_blks(Blks, 0, Nb, Vt, M8, nil),
            R2 = xa_air_r6_r3lp_m8_pblks(Blks, 1, Nb, It, IncM, al_car(R1), al_cdr(R1)),
            case al_truthy(al_cdr(R2)) of
                true -> xa_air_r6_r3lp_m8_fix(Blks, Nb, It, IncM, Vt, al_car(R2), al_wrap((Rem - 1)));
                false -> al_car(R2)
            end
    end.

% -spec xa_air_r6_r3lp_collect_m8(list(), integer(), any(), any()) -> any().
xa_air_r6_r3lp_collect_m8(Blks, Nb, DefM, Vt) ->
    xa_air_r6_r3lp_m8_fix(
        Blks,
        Nb,
        xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
        xa_air_r5_collect_inc_args(Blks, 0, Nb, #{}),
        Vt,
        #{},
        4
    ).

%% Relocated from `xa_air_opt_r3.aln`: verify offset-folded `(l.storex ... base idx esz (11 + c*esz))` (`c > 0`)
%% is strictly in-bounds of `base` via exact `a:`, downward mod-8 `d:`, window-guard `w:`, or `(len-is L)` `b:`
%% (including exact upward mod-8 bucket `vn % 8 == 0 && floor((kv-1-c0)/8) <= floor((L-1-c)/8)`!).
% -spec xa_air_r6_r3lp_storex_off_ok(any(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_r6_r3lp_storex_off_ok(Base, IdxOp, C, Fs, NnM, L1, M8) ->
    case (xa_air_v_op_tag(IdxOp) =:= var) of
        true ->
            begin
                Vn = xa_air_v_op_arg1(IdxOp),
                case maps:is_key(xa_air_r3lp_pair_key(Base, ("a:" ++ al_str(al_len(Vn)) ++ ":" ++ Vn ++ ":" ++ al_str(C))), NnM) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case begin
                            Dc = maps:get(xa_air_r3lp_pair_key(Base, ("d:" ++ al_str(al_len(Vn)) ++ ":" ++ Vn ++ ":" ++ al_str(al_div(C, 8)))), NnM, nil),
                            ((not (Dc =:= nil orelse Dc =:= [])) andalso (C =< Dc))
                        end of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case begin
                                    Wk = maps:get(xa_air_r3lp_pair_key(Base, ("w:" ++ al_str(al_len(Vn)) ++ ":" ++ Vn)), NnM, nil),
                                    ((is_list(Wk) andalso Wk =/= []) andalso
                                        (al_car(Wk) >= 0) andalso
                                        (al_cdr(Wk) >= 0) andalso
                                        (C >= al_car(Wk)) andalso
                                        (al_wrap((C - al_car(Wk))) =< al_cdr(Wk)))
                                end of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        begin
                                            Bk = maps:get(xa_air_r3lp_pair_key(Base, ("b:" ++ al_str(al_len(Vn)) ++ ":" ++ Vn)), NnM, nil),
                                            Lk = xa_air_r6_r3lp_len_k_ex(Base, Fs, L1),
                                            ((is_list(Bk) andalso Bk =/= []) andalso
                                                (not (Lk =:= nil orelse Lk =:= [])) andalso
                                                (al_car(Bk) >= 0) andalso
                                                (al_cdr(Bk) > 0) andalso
                                                (al_car(Bk) < al_cdr(Bk)) andalso
                                                (C < Lk) andalso
                                                (((C >= al_car(Bk)) andalso
                                                        (al_cdr(Bk) =< Lk) andalso
                                                        (al_wrap((C - al_car(Bk))) =< al_wrap((Lk - al_cdr(Bk))))) orelse
                                                    ((not (M8 =:= nil orelse M8 =:= [])) andalso
                                                        maps:is_key(Vn, M8) andalso
                                                        (al_cdr(Bk) =< Lk) andalso
                                                        (C >= al_car(Bk)) andalso
                                                        (al_div(al_wrap((al_wrap((al_cdr(Bk) - 1)) - al_car(Bk))), 8) =< al_div(al_wrap((al_wrap((Lk - 1)) - C)), 8))) orelse
                                                    ((not (M8 =:= nil orelse M8 =:= [])) andalso
                                                        maps:is_key(Vn, M8) andalso
                                                        (al_cdr(Bk) =< Lk) andalso
                                                        (C =< al_car(Bk)) andalso
                                                        (al_div(C, 8) =:= al_div(al_car(Bk), 8)))))
                                        end
                                end
                        end
                end
            end;
        false -> nil
    end.

%% Extract dominating `(base . "v:x")` from `b`'s sole predecessor `p = idom[b]` when `pc[b] == 1` and `p` ends in
%% `(br (l.ult x len(base)) b other)` (`other != b`), proving `0 <= x < len(base)` on every exit of `b`!
% -spec xa_air_r6_r3lp_sole_pred_ult(integer(), list(), any(), any(), any(), any()) -> any().
xa_air_r6_r3lp_sole_pred_ult(B, Blks, Idom, Pc, DefM, Vt) ->
    case ((B =< 0) orelse (not (maps:get(B, Pc, nil) =:= 1))) of
        true -> nil;
        false ->
            P = case (is_tuple(Idom) andalso element(1, Idom) =:= al_vec) of
                true -> al_at(Idom, B);
                false -> maps:get(B, Idom, nil)
            end,
            case ((P =:= nil orelse P =:= []) orelse (P < 0) orelse (P =:= B)) of
                true -> nil;
                false ->
                    Ptm = xa_air_blk_term(al_at(Blks, P)),
                    Bnm = al_str(xa_air_blk_name(al_at(Blks, B))),
                    case ((Ptm =:= nil orelse Ptm =:= []) orelse (not (al_str(xa_air_term_op(Ptm)) =:= "br"))) of
                        true -> nil;
                        false ->
                            Tas = xa_air_term_args(Ptm),
                            case ((xa_list_len(Tas) >= 3) andalso
                                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                                (al_str(xa_air_v_op_arg1(al_nth(1, Tas))) =:= Bnm) andalso
                                ((not (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')) orelse
                                    (not (al_str(xa_air_v_op_arg1(al_nth(2, Tas))) =:= Bnm)))) of
                                true -> xa_air_r3lp_br_ult_pair(al_nth(0, Tas), DefM, Vt);
                                false -> nil
                            end
                    end
            end
    end.

%% Constant-limit analog of `xa-air-r3lp-br-ult-pair`: matches `(l.ult (var x) (imm-i K))` (`K > 0`) -> `(cons x K)`.
% local
xa_air_r6_r3lp_const_ult_pair(COp, DefM) ->
    case (not (xa_air_v_op_tag(COp) =:= var)) of
        true -> nil;
        false ->
            Ci = maps:get(xa_air_v_op_arg1(COp), DefM, nil),
            Cas = case ((not (Ci =:= nil orelse Ci =:= [])) andalso (al_str(xa_air_inst_op(Ci)) =:= "l.ult")) of
                true -> xa_air_inst_args(Ci);
                false -> nil
            end,
            case ((xa_list_len(Cas) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Cas)))) andalso
                (xa_air_v_op_arg1(al_nth(1, Cas)) > 0)) of
                true -> al_cons(xa_air_v_op_arg1(al_nth(0, Cas)), xa_air_v_op_arg1(al_nth(1, Cas)));
                false -> nil
            end
    end.

% local
% -spec xa_air_r6_r3lp_sole_pred_cult(integer(), list(), any(), any(), any()) -> any().
xa_air_r6_r3lp_sole_pred_cult(B, Blks, Idom, Pc, DefM) ->
    case ((B =< 0) orelse (not (maps:get(B, Pc, nil) =:= 1))) of
        true -> nil;
        false ->
            P = case (is_tuple(Idom) andalso element(1, Idom) =:= al_vec) of
                true -> al_at(Idom, B);
                false -> maps:get(B, Idom, nil)
            end,
            case ((P =:= nil orelse P =:= []) orelse (P < 0) orelse (P =:= B)) of
                true -> nil;
                false ->
                    Ptm = xa_air_blk_term(al_at(Blks, P)),
                    Bnm = al_str(xa_air_blk_name(al_at(Blks, B))),
                    case ((Ptm =:= nil orelse Ptm =:= []) orelse (not (al_str(xa_air_term_op(Ptm)) =:= "br"))) of
                        true -> nil;
                        false ->
                            Tas = xa_air_term_args(Ptm),
                            case ((xa_list_len(Tas) >= 3) andalso
                                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                                (al_str(xa_air_v_op_arg1(al_nth(1, Tas))) =:= Bnm) andalso
                                ((not (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')) orelse
                                    (not (al_str(xa_air_v_op_arg1(al_nth(2, Tas))) =:= Bnm)))) of
                                true -> xa_air_r6_r3lp_const_ult_pair(al_nth(0, Tas), DefM);
                                false -> nil
                            end
                    end
            end
    end.

%% Compute tight constant upper bound `kmax` (> 0, or -1 if any incoming edge is unproven) across EVERY incoming
%% edge to block `knm` for param index `pi` (handling `(l.ult a (i K))` on true edges or sole-pred true edges!).
% local
% -spec xa_air_r6_r3lp_cub_targs(any(), any(), integer(), any(), any(), any(), integer()) -> integer().
xa_air_r6_r3lp_cub_targs(Tas, Knm, Pi, Bpr, Ppr, FirstBrP, Kmax) ->
    case (Tas =:= nil orelse Tas =:= []) of
        true -> Kmax;
        false ->
            O = al_car(Tas),
            Tg = xa_air_v_op_tag(O),
            case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(O)) =:= Knm)) of
                true -> As = al_nth(2, O),
                A = case (Pi < xa_list_len(As)) of
                    true -> al_nth(Pi, As);
                    false -> nil
                end,
                Ek = case (A =:= nil orelse A =:= []) of
                    true -> -1;
                    false -> case (al_truthy(FirstBrP) andalso
                        (not (Bpr =:= nil orelse Bpr =:= [])) andalso
                        (xa_air_v_op_tag(A) =:= var) andalso
                        (xa_air_v_op_arg1(A) =:= al_car(Bpr))) of
                        true -> al_cdr(Bpr);
                        false -> case ((not (Ppr =:= nil orelse Ppr =:= [])) andalso
                            (xa_air_v_op_tag(A) =:= var) andalso
                            (xa_air_v_op_arg1(A) =:= al_car(Ppr))) of
                            true -> al_cdr(Ppr);
                            false -> case ((xa_air_v_op_tag(A) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A))) andalso
                                (xa_air_v_op_arg1(A) >= 0)) of
                                true -> al_wrap((xa_air_v_op_arg1(A) + 1));
                                false -> -1
                            end
                        end
                    end
                end,
                case (Ek =< 0) of
                    true -> -1;
                    false ->
                        xa_air_r6_r3lp_cub_targs(
                            al_cdr(Tas),
                            Knm,
                            Pi,
                            Bpr,
                            Ppr,
                            nil,
                            case (Ek > Kmax) of
                                true -> Ek;
                                false -> Kmax
                            end
                        )
                end;
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_r6_r3lp_cub_targs(al_cons(al_nth(2, O), al_cdr(Tas)), Knm, Pi, nil, Ppr, nil, Kmax);
                    false -> xa_air_r6_r3lp_cub_targs(
                        al_cdr(Tas),
                        Knm,
                        Pi,
                        Bpr,
                        Ppr,
                        case (Tg =:= 'blk-ref') of
                            true -> nil;
                            false -> FirstBrP
                        end,
                        Kmax
                    )
                end
            end
    end.

% local
% -spec xa_air_r6_r3lp_cub_blks(any(), list(), any(), integer(), any(), any(), any(), integer()) -> integer().
xa_air_r6_r3lp_cub_blks(Preds, Blks, Knm, Pi, Idom, Pc, DefM, Kmax) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> Kmax;
        false ->
            B = al_car(Preds),
            Tm = xa_air_blk_term(al_at(Blks, B)),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> xa_air_r6_r3lp_cub_blks(al_cdr(Preds), Blks, Knm, Pi, Idom, Pc, DefM, Kmax);
                false ->
                    Top = al_str(xa_air_term_op(Tm)),
                    Tas = xa_air_term_args(Tm),
                    Bpr = case ((Top =:= "br") andalso (xa_list_len(Tas) >= 3)) of
                        true -> xa_air_r6_r3lp_const_ult_pair(al_nth(0, Tas), DefM);
                        false -> nil
                    end,
                    Ppr = xa_air_r6_r3lp_sole_pred_cult(B, Blks, Idom, Pc, DefM),
                    K1 = xa_air_r6_r3lp_cub_targs(Tas, Knm, Pi, Bpr, Ppr, true, Kmax),
                    case (K1 < 0) of
                        true -> -1;
                        false -> xa_air_r6_r3lp_cub_blks(al_cdr(Preds), Blks, Knm, Pi, Idom, Pc, DefM, K1)
                    end
            end
    end.

% local
% -spec xa_air_r6_r3lp_mark_const_p(any(), any(), integer(), any(), any(), any()) -> any().
xa_air_r6_r3lp_mark_const_p(Ks, Pn, Kmax, Vt, NnM, L1) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> NnM;
        false ->
            Base = al_car(Ks),
            Fs = xa_air_v_val_facts(Base, Vt),
            Lk = case al_truthy(xa_air_dp_packed_vec_kind_p(Fs)) of
                true -> xa_air_r6_r3lp_len_k_ex(Base, Fs, L1);
                false -> nil
            end,
            xa_air_r6_r3lp_mark_const_p(
                al_cdr(Ks),
                Pn,
                Kmax,
                Vt,
                case ((not (Lk =:= nil orelse Lk =:= [])) andalso (Kmax =< Lk)) of
                    true -> al_put(NnM, xa_air_r3lp_pair_key(Base, ("v:" ++ Pn)), true);
                    false -> NnM
                end,
                L1
            )
    end.

% -spec xa_air_r6_r3lp_add_const_param(any(), integer(), any(), list(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r6_r3lp_add_const_param(Pn, Pi, Preds, Blks, Knm, Idom, Pc, DefM, Vt, NnM, L1) ->
    Pv = maps:get("x00pvk", NnM, nil),
    Ks = case (is_list(Pv) andalso Pv =/= []) of
        true -> al_cdr(Pv);
        false -> al_cdr(xa_air_r3lp_pvk_of(Vt, L1))
    end,
    Kmax = case (Ks =:= nil orelse Ks =:= []) of
        true -> 0;
        false -> xa_air_r6_r3lp_cub_blks(Preds, Blks, Knm, Pi, Idom, Pc, DefM, 0)
    end,
    case (Kmax =< 0) of
        true -> NnM;
        false -> xa_air_r6_r3lp_mark_const_p(Ks, Pn, Kmax, Vt, NnM, L1)
    end.

%% Match window-guard limit `wg = (l.select (l.uge len W) (l.sub len W) 0)` (`0 < W <= 1048576`) where
%% `len = (l.load i64 base 3)` (`base` packed-vec): on true branch of `(l.ult a0 wg)`, `len >= W` and
%% `0 <= a0 < len - W`, proving `0 <= v + c < len` for EVERY `c0 <= c <= c0 + W`!
xa_air_r6_r3lp_add_wg_ult(A0, LenOp, DefM, Vt, NnM) ->
    case (not (xa_air_v_op_tag(LenOp) =:= var)) of
        true -> NnM;
        false ->
            Si = maps:get(xa_air_v_op_arg1(LenOp), DefM, nil),
            case ((Si =:= nil orelse Si =:= []) orelse
                (not (al_str(xa_air_inst_op(Si)) =:= "l.select")) orelse
                (not (xa_list_len(xa_air_inst_args(Si)) =:= 3))) of
                true -> NnM;
                false ->
                    Sas = xa_air_inst_args(Si),
                    Ci = case (xa_air_v_op_tag(al_nth(0, Sas)) =:= var) of
                        true -> maps:get(xa_air_v_op_arg1(al_nth(0, Sas)), DefM, nil);
                        false -> nil
                    end,
                    Di = case (xa_air_v_op_tag(al_nth(1, Sas)) =:= var) of
                        true -> maps:get(xa_air_v_op_arg1(al_nth(1, Sas)), DefM, nil);
                        false -> nil
                    end,
                    Ok = case (not (Ci =:= nil orelse Ci =:= [])) of
                        true ->
                            case (not (Di =:= nil orelse Di =:= [])) of
                                true ->
                                    case (al_str(xa_air_inst_op(Ci)) =:= "l.uge") of
                                        true ->
                                            case (xa_list_len(xa_air_inst_args(Ci)) =:= 2) of
                                                true ->
                                                    case (al_str(xa_air_inst_op(Di)) =:= "l.sub") of
                                                        true ->
                                                            case (xa_list_len(xa_air_inst_args(Di)) =:= 2) of
                                                                true ->
                                                                    case (xa_air_v_op_tag(al_nth(2, Sas)) =:= 'imm-i') of
                                                                        true ->
                                                                            case (xa_air_v_op_arg1(al_nth(2, Sas)) =:= 0) of
                                                                                true ->
                                                                                    case (al_nth(0, xa_air_inst_args(Ci)) =:= al_nth(0, xa_air_inst_args(Di))) of
                                                                                        true ->
                                                                                            case (al_nth(1, xa_air_inst_args(Ci)) =:= al_nth(1, xa_air_inst_args(Di))) of
                                                                                                true ->
                                                                                                    case (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Ci))) =:= 'imm-i') of
                                                                                                        true ->
                                                                                                            case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Ci))))) of
                                                                                                                true ->
                                                                                                                    ((xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Ci))) > 0) andalso
                                                                                                                        (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Ci))) =< 1048576));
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
                            end;
                        false -> nil
                    end,
                    Base = case al_truthy(Ok) of
                        true -> xa_air_r3lp_len_base(al_nth(0, xa_air_inst_args(Ci)), DefM, Vt);
                        false -> nil
                    end,
                    case (Base =:= nil orelse Base =:= []) of
                        true -> NnM;
                        false ->
                            W = xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Ci))),
                            Ml = begin
                                M0 = xa_air_r6_r3lp_ult_min_len(A0, DefM, Vt),
                                case (W > M0) of
                                    true -> W;
                                    false -> M0
                                end
                            end,
                            Oml = maps:get(("ml:" ++ Base), NnM, nil),
                            N1 = case ((Oml =:= nil orelse Oml =:= []) orelse (Ml > Oml)) of
                                true -> al_put(NnM, ("ml:" ++ Base), Ml);
                                false -> NnM
                            end,
                            case (not (xa_air_v_op_tag(A0) =:= var)) of
                                true -> N1;
                                false ->
                                    V = xa_air_v_op_arg1(A0),
                                    N2 = al_put(N1, xa_air_r3lp_pair_key(Base, ("v:" ++ V)), true),
                                    Ak = xa_air_r6_r3lp_add_key(V, DefM),
                                    N3 = case (Ak =:= nil orelse Ak =:= []) of
                                        true -> N2;
                                        false -> al_put(N2, xa_air_r3lp_pair_key(Base, Ak), true)
                                    end,
                                    N4 = xa_air_r6_r3lp_add_mod8_hi(Base, V, DefM, Vt, N3),
                                    Bc = xa_air_r6_r3lp_add_base_c(V, DefM),
                                    Vn = al_car(Bc),
                                    C0 = al_cdr(Bc),
                                    al_put(N4, xa_air_r3lp_pair_key(Base, ("w:" ++ al_str(al_len(Vn)) ++ ":" ++ Vn)), al_cons(C0, W))
                            end
                    end
            end
    end.

%% Relocated helper for `xa-air-r3lp-nn-const-ult`: for every packed-vec var `base` in `vt` carrying `(len-is L)` with
%% `0 < kv <= L`, record `(l.ult a0 kv)` in `nn-m` (`v:<v>`, `a:<base>:<c>`, `i:<k>`, `ml:<base>`, and `b:<v> -> (c0 . kv)`
%% proving `0 <= v + c0 < kv <= L`, so any `c >= c0` with `kv + (c - c0) <= L` satisfies `0 <= v + c < L`!).
% -spec xa_air_r6_r3lp_add_const_ult(any(), any(), any(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r6_r3lp_add_const_ult(Ks, A0, Ak, Kv, Ml, DefM, Vt, NnM, L1) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> NnM;
        false ->
            Base = al_car(Ks),
            Fs = xa_air_v_val_facts(Base, Vt),
            Lk = case al_truthy(xa_air_dp_packed_vec_kind_p(Fs)) of
                true -> xa_air_r6_r3lp_len_k_ex(Base, Fs, L1);
                false -> nil
            end,
            case ((Lk =:= nil orelse Lk =:= []) orelse (Kv > Lk)) of
                true -> xa_air_r6_r3lp_add_const_ult(al_cdr(Ks), A0, Ak, Kv, Ml, DefM, Vt, NnM, L1);
                false ->
                    K1 = case (xa_air_v_op_tag(A0) =:= var) of
                        true -> ("v:" ++ xa_air_v_op_arg1(A0));
                        false -> case ((xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A0))) andalso
                            (xa_air_v_op_arg1(A0) >= 0)) of
                            true -> ("i:" ++ al_str(xa_air_v_op_arg1(A0)));
                            false -> nil
                        end
                    end,
                    N1 = case (K1 =:= nil orelse K1 =:= []) of
                        true -> NnM;
                        false -> al_put(NnM, xa_air_r3lp_pair_key(Base, K1), true)
                    end,
                    N2 = case (Ak =:= nil orelse Ak =:= []) of
                        true -> N1;
                        false -> al_put(N1, xa_air_r3lp_pair_key(Base, Ak), true)
                    end,
                    Oml = maps:get(("ml:" ++ Base), N2, nil),
                    N3 = case ((Ml > 0) andalso ((Oml =:= nil orelse Oml =:= []) orelse (Ml > Oml))) of
                        true -> al_put(N2, ("ml:" ++ Base), Ml);
                        false -> N2
                    end,
                    N3b = case (xa_air_v_op_tag(A0) =:= var) of
                        true -> xa_air_r6_r3lp_add_mod8_hi(Base, xa_air_v_op_arg1(A0), DefM, Vt, N3);
                        false -> N3
                    end,
                    N4 = case (xa_air_v_op_tag(A0) =:= var) of
                        true ->
                            Bc = xa_air_r6_r3lp_add_base_c(xa_air_v_op_arg1(A0), DefM),
                            Vn = al_car(Bc),
                            C0 = al_cdr(Bc),
                            Bk = xa_air_r3lp_pair_key(Base, ("b:" ++ al_str(al_len(Vn)) ++ ":" ++ Vn)),
                            Ob = maps:get(Bk, N3b, nil),
                            case ((Ob =:= nil orelse Ob =:= []) orelse
                                ((C0 =< al_car(Ob)) andalso (al_wrap((Kv - C0)) =< al_wrap((al_cdr(Ob) - al_car(Ob)))))) of
                                true -> al_put(N3b, Bk, al_cons(C0, Kv));
                                false -> N3b
                            end;
                        false -> N3b
                    end,
                    xa_air_r6_r3lp_add_const_ult(al_cdr(Ks), A0, Ak, Kv, Ml, DefM, Vt, N4, L1)
            end
    end.

%% Helpers relocated from `xa_air_opt_r3.aln` to keep it <= 3,000 LOC:
%% `xa-air-r6-r3lp-add-key`: extract injective offset-folded store key `"a:<len>:<base>:<c>"` from `v = (l.add base (i c))`.
%% `xa-air-r6-r3lp-ult-min-len`: extract proven minimum vector length `min-len > k` from `(l.ult a0 len(base))`.
xa_air_r6_r3lp_add_key(V, DefM) ->
    Di = maps:get(V, DefM, nil),
    case ((Di =:= nil orelse Di =:= []) orelse (not (al_str(xa_air_inst_op(Di)) =:= "l.add"))) of
        true -> nil;
        false ->
            Das = xa_air_inst_args(Di),
            case (not (xa_list_len(Das) =:= 2)) of
                true -> nil;
                false ->
                    P0 = al_nth(0, Das),
                    P1 = al_nth(1, Das),
                    case ((xa_air_v_op_tag(P0) =:= var) andalso
                        (xa_air_v_op_tag(P1) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(P1))) andalso
                        (xa_air_v_op_arg1(P1) > 0)) of
                        true -> Bn = xa_air_v_op_arg1(P0),
                        ("a:" ++ al_str(al_len(Bn)) ++ ":" ++ Bn ++ ":" ++ al_str(xa_air_v_op_arg1(P1)));
                        false -> case ((xa_air_v_op_tag(P1) =:= var) andalso
                            (xa_air_v_op_tag(P0) =:= 'imm-i') andalso
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(P0))) andalso
                            (xa_air_v_op_arg1(P0) > 0)) of
                            true -> Bn_1 = xa_air_v_op_arg1(P1),
                            ("a:" ++ al_str(al_len(Bn_1)) ++ ":" ++ Bn_1 ++ ":" ++ al_str(xa_air_v_op_arg1(P0)));
                            false -> nil
                        end
                    end
            end
    end.

% -spec xa_air_r6_r3lp_ult_min_len(any(), any(), any()) -> integer().
xa_air_r6_r3lp_ult_min_len(A0, DefM, Vt) ->
    case ((xa_air_v_op_tag(A0) =:= 'imm-i') andalso
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A0))) andalso
        (xa_air_v_op_arg1(A0) >= 0)) of
        true -> al_wrap((xa_air_v_op_arg1(A0) + 1));
        false -> case (xa_air_v_op_tag(A0) =:= var) of
            true -> Di = maps:get(xa_air_v_op_arg1(A0), DefM, nil),
            case ((Di =:= nil orelse Di =:= []) orelse
                (not (al_str(xa_air_inst_op(Di)) =:= "l.add")) orelse
                (not (xa_list_len(xa_air_inst_args(Di)) =:= 2))) of
                true -> 0;
                false ->
                    P0 = al_nth(0, xa_air_inst_args(Di)),
                    P1 = al_nth(1, xa_air_inst_args(Di)),
                    Vp = case ((xa_air_v_op_tag(P0) =:= var) andalso (xa_air_v_op_tag(P1) =:= 'imm-i')) of
                        true -> al_cons(xa_air_v_op_arg1(P0), xa_air_v_op_arg1(P1));
                        false -> case ((xa_air_v_op_tag(P1) =:= var) andalso (xa_air_v_op_tag(P0) =:= 'imm-i')) of
                            true -> al_cons(xa_air_v_op_arg1(P1), xa_air_v_op_arg1(P0));
                            false -> nil
                        end
                    end,
                    Si = case ((not (Vp =:= nil orelse Vp =:= [])) andalso
                        al_truthy(xa_air_s3_fixnum_p(al_cdr(Vp))) andalso
                        (al_cdr(Vp) >= 0)) of
                        true -> maps:get(al_car(Vp), DefM, nil);
                        false -> nil
                    end,
                    Sh = case ((not (Si =:= nil orelse Si =:= [])) andalso
                        (al_str(xa_air_inst_op(Si)) =:= "l.shl") andalso
                        (xa_list_len(xa_air_inst_args(Si)) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Si))) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Si))))) andalso
                        (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Si))) >= 1) andalso
                        (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Si))) =< 6)) of
                        true -> xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Si)));
                        false -> case ((not (Vp =:= nil orelse Vp =:= [])) andalso
                            (not (Si =:= nil orelse Si =:= [])) andalso
                            (al_str(xa_air_inst_op(Si)) =:= "l.val.bits") andalso
                            (xa_list_len(xa_air_inst_args(Si)) =:= 1) andalso
                            (xa_air_v_op_tag(al_car(xa_air_inst_args(Si))) =:= var) andalso
                            al_truthy(xa_air_r5sb_has_fix_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_car(xa_air_inst_args(Si))), Vt)))) of
                            true -> 3;
                            false -> case ((not (Vp =:= nil orelse Vp =:= [])) andalso
                                al_truthy(xa_air_r5sb_has_fix_p(xa_air_v_val_facts(al_car(Vp), Vt)))) of
                                true -> 3;
                                false -> 0
                            end
                        end
                    end,
                    case (Sh > 0) of
                        true -> al_wrap(((al_cdr(Vp) band al_wrap((al_wrap((1 bsl (Sh band 63))) - 1))) + 1));
                        false -> 0
                    end
            end;
            false -> 0
        end
    end.

%% Collect set of dead uncalled module-local PTW wrapper names (`w = ptw-m[twin]` with 0 references in `fns`
%% and no `entry`/`ffi-export`/`wproof-body` attr) so unreachable wrappers never poison `(len-is K)` on live `__pwf` twins!
% local
xa_air_r7m_ref_ops(Ops, M) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> M;
        false ->
            O = al_car(Ops),
            Tg = xa_air_v_op_tag(O),
            case (Tg =:= 'imm-sym') of
                true -> xa_air_r7m_ref_ops(al_cdr(Ops), al_put(M, al_str(xa_air_v_op_arg1(O)), true));
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_r7m_ref_ops(xa_append_fast(al_nth(2, O), al_cdr(Ops)), M);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_r7m_ref_ops(al_cons(al_nth(2, O), al_cdr(Ops)), M);
                        false -> xa_air_r7m_ref_ops(al_cdr(Ops), M)
                    end
                end
            end
    end.

% local
% -spec xa_air_r7m_ref_iv(list(), integer(), integer(), any()) -> any().
xa_air_r7m_ref_iv(Iv, I, N, M) ->
    case (I >= N) of
        true -> M;
        false -> xa_air_r7m_ref_iv(Iv, al_wrap((I + 1)), N, xa_air_r7m_ref_ops(xa_air_inst_args(al_at(Iv, I)), M))
    end.

% local
% -spec xa_air_r7m_ref_blks(list(), integer(), integer(), any()) -> any().
xa_air_r7m_ref_blks(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            M1 = xa_air_r7m_ref_iv(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), M),
            xa_air_r7m_ref_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> M1;
                    false -> xa_air_r7m_ref_ops(xa_air_term_args(Tm), M1)
                end
            )
    end.

xa_air_r7m_ref_fns(Fns, M) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> M;
        false ->
            Blks = xa_air_fn_blocks(al_car(Fns)),
            xa_air_r7m_ref_fns(al_cdr(Fns), xa_air_r7m_ref_blks(Blks, 0, al_len(Blks), M))
    end.

xa_air_r7m_ptw_wrappers(Ks, PtwM, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            K = al_car(Ks),
            V = maps:get(K, PtwM, nil),
            Wn = case is_list(V) of
                true -> V;
                false -> case (is_list(K) andalso
                    (al_len(K) > 5) andalso
                    al_truthy(string_eq_at(K, al_wrap((al_len(K) - 5)), "__pwf"))) of
                    true -> al_sub(K, 0, al_wrap((al_len(K) - 5)));
                    false -> nil
                end
            end,
            xa_air_r7m_ptw_wrappers(
                al_cdr(Ks),
                PtwM,
                case (Wn =:= nil orelse Wn =:= []) of
                    true -> M;
                    false -> al_put(M, Wn, true)
                end
            )
    end.

xa_air_r7m_dead_wrappers(Fns, WrM, RefM, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            At = xa_air_fn_attrs(Fn),
            IsDead = case maps:is_key(Nm, WrM) of
                true ->
                    case (not maps:is_key(Nm, RefM)) of
                        true ->
                            case (not (Nm =:= "main")) of
                                true ->
                                    case (al_truthy(xa_air_v_has_attr_p(At, "mod-local")) orelse
                                        al_truthy(xa_air_v_has_attr_p(At, "closed-world"))) of
                                        true ->
                                            ((not al_truthy(xa_air_v_has_attr_p(At, "entry"))) andalso
                                                (not al_truthy(xa_air_v_has_attr_p(At, "ffi-export"))) andalso
                                                (not al_truthy(xa_air_v_has_attr_p(At, "wproof-body"))) andalso
                                                (not al_truthy(xa_air_v_has_attr_p(At, "isr"))) andalso
                                                (not al_truthy(xa_air_v_has_attr_p(At, "no-tc"))) andalso
                                                (not al_truthy(xa_air_v_has_attr_p(At, "noguard"))));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_r7m_dead_wrappers(
                al_cdr(Fns),
                WrM,
                RefM,
                case al_truthy(IsDead) of
                    true -> al_put(Acc, Nm, true);
                    false -> Acc
                end
            )
    end.

% local
xa_air_r7m_scan_live_fns(Fns, DeadM, CsM, BadM) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(CsM, BadM);
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            case maps:is_key(Nm, DeadM) of
                true -> xa_air_r7m_scan_live_fns(al_cdr(Fns), DeadM, CsM, BadM);
                false ->
                    Blks = xa_air_fn_blocks(Fn),
                    Nb = al_len(Blks),
                    Ps0 = case (Nb >= 1) of
                        true -> xa_air_blk_params(al_at(Blks, 0));
                        false -> nil
                    end,
                    P0nm = case (is_list(Ps0) andalso Ps0 =/= []) of
                        true -> xa_air_v_param_name(al_car(Ps0));
                        false -> ""
                    end,
                    R = xa_air_r3lp_scan_c_blks(Blks, 0, Nb, Nm, P0nm, xa_air_fn_valtbl(Fn), CsM, BadM),
                    xa_air_r7m_scan_live_fns(al_cdr(Fns), DeadM, al_car(R), al_cdr(R))
            end
    end.

% -spec xa_air_r6m_rounds_data(any(), any(), any(), any(), any(), integer()) -> any().
xa_air_r6m_rounds_data(Fns, PtwM, LpM, DeadM, Dref, Rem) ->
    case (Rem =< 0) of
        true -> Fns;
        false ->
            Sc = xa_air_r7m_scan_live_fns(Fns, DeadM, #{}, Dref),
            R1 = xa_air_r3lp_add_p0_fns(Fns, PtwM, al_car(Sc), al_cdr(Sc), LpM, nil, nil),
            F1 = case al_truthy(al_cdr(R1)) of
                true -> al_car(R1);
                false -> Fns
            end,
            R2 = xa_air_r6m_map_fns(F1, LpM, nil, nil),
            case ((not al_truthy(al_cdr(R1))) andalso (not al_truthy(al_cdr(R2)))) of
                true -> F1;
                false ->
                    xa_air_r6m_rounds_data(
                        case al_truthy(al_cdr(R2)) of
                            true -> al_car(R2);
                            false -> F1
                        end,
                        PtwM,
                        LpM,
                        DeadM,
                        Dref,
                        al_wrap((Rem - 1))
                    )
            end
    end.

% -spec xa_air_r6m_rounds(any(), any(), any(), any(), integer()) -> any().
xa_air_r6m_rounds(Fns, PtwM, LpM, DeadM, Rem) ->
    xa_air_r6m_rounds_data(Fns, PtwM, LpM, DeadM, #{}, Rem).

%% True when terminator `(top tas)` is a non-user trap (runtime guard, not an explicit `(error ...)` backtrace site).
xa_air_opt_nonuser_trap_p(Top, Tas) ->
    ((Top =:= "trap") andalso
        (not ((is_list(Tas) andalso Tas =/= []) andalso (al_str(xa_air_v_op_arg1(al_car(Tas))) =:= "user")))).

% local
% -spec xa_air_opt_lv_imm_sel_aidx(any(), integer(), integer(), any(), integer()) -> integer().
xa_air_opt_lv_imm_sel_aidx(Hps, K, IvIdx, Largs, Found) ->
    case ((Hps =:= nil orelse Hps =:= []) orelse (Largs =:= nil orelse Largs =:= [])) of
        true -> Found;
        false -> case ((K =:= IvIdx) orelse (al_car(Largs) =:= [var, al_nth(0, al_car(Hps))])) of
            true -> xa_air_opt_lv_imm_sel_aidx(al_cdr(Hps), al_wrap((K + 1)), IvIdx, al_cdr(Largs), Found);
            false -> case (Found >= 0) of
                true -> -1;
                false -> xa_air_opt_lv_imm_sel_aidx(al_cdr(Hps), al_wrap((K + 1)), IvIdx, al_cdr(Largs), K)
            end
        end
    end.

%% Extracts integer compare `(cop c0 c1 x-val t-is-x acc-idx aval pn)` from an if-converted latch `l.select` in `cblk`.
xa_air_opt_lv_int_mm_sel(Cblk, Lp, Iv, Fx) ->
    Blocks = al_at(Fx, 0),
    Lblk = al_at(Blocks, al_at(Lp, 3)),
    Cterm = xa_air_blk_term(Cblk),
    Hps = xa_air_blk_params(al_at(Blocks, al_at(Lp, 0))),
    Aidx = case ((not (Cterm =:= nil orelse Cterm =:= [])) andalso
        (xa_air_blk_name(Cblk) =:= xa_air_blk_name(Lblk)) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Cterm)) =:= "jump")) of
        true -> xa_air_opt_lv_imm_sel_aidx(Hps, 0, al_at(Iv, 0), al_at(Lp, 6), -1);
        false -> -1
    end,
    case (Aidx < 0) of
        true -> nil;
        false ->
            P = al_nth(Aidx, Hps),
            Pn = al_nth(0, P),
            Pty = al_nth(1, P),
            Aval = (Pty =:= "val"),
            La = al_nth(Aidx, al_at(Lp, 6)),
            Sa = case (xa_air_opt_loop_def_op(La, Fx) =:= "l.select") of
                true -> xa_air_opt_loop_def_args(La, Fx);
                false -> nil
            end,
            Cop = case ((is_list(Sa) andalso Sa =/= []) andalso (xa_list_len(Sa) =:= 3)) of
                true -> xa_air_opt_loop_def_op(al_nth(0, Sa), Fx);
                false -> ""
            end,
            Ca = case (al_len(Cop) > 0) of
                true -> xa_air_opt_loop_def_args(al_nth(0, Sa), Fx);
                false -> nil
            end,
            Ta = case (is_list(Sa) andalso Sa =/= []) of
                true -> al_nth(1, Sa);
                false -> nil
            end,
            Fa = case ((is_list(Sa) andalso Sa =/= []) andalso (xa_list_len(Sa) =:= 3)) of
                true -> al_nth(2, Sa);
                false -> nil
            end,
            TIsA = (Ta =:= [var, Pn]),
            FIsA = (Fa =:= [var, Pn]),
            case (not ((xa_list_len(Ca) =:= 2) andalso
                ((Pty =:= "i64") orelse
                    (al_truthy(Aval) andalso al_truthy(xa_air_opt_loop_fix_param_p(Pn, Lp, Fx)))) andalso
                ((al_truthy(TIsA) andalso (not al_truthy(FIsA))) orelse
                    (al_truthy(FIsA) andalso (not al_truthy(TIsA)))))) of
                true -> nil;
                false ->
                    [
                        Cop,
                        al_nth(0, Ca),
                        al_nth(1, Ca),
                        case al_truthy(FIsA) of
                            true -> Ta;
                            false -> Fa
                        end,
                        FIsA,
                        Aidx,
                        Aval,
                        Pn
                    ]
            end
    end.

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

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

al_map_fold(Fn, Init, M) when is_function(Fn, 3), is_map(M) ->
    maps:fold(fun(K, V, Acc) -> Fn(Acc, K, V) end, Init, M);
al_map_fold(_, _, _) -> erlang:error(badarg).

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

