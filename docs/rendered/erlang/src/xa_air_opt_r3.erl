% [Alien pure view (erlang) | 305 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_opt_r3_unbox_cbound_iv_fn/1, xa_air_r3sd_ops_in_p/2, xa_air_r3sd_raw_blks/4, xa_air_opt_r3_order_latch_fn/1, xa_air_r3_ptw_twins_map/1, xa_air_r3ip_pwf_name_p/1, xa_air_r3ip_blks_ok/6, xa_air_opt_r3_inl_pwf_fns/1, xa_air_opt_r2_post_fn/1, xa_air_opt_r2_post_mod_data/2, xa_air_opt_r2_post_mod/1, xa_air_opt_r3_sink_dom_fn/1, xa_air_opt_r3_split_dom_ule_fn/1, xa_air_r3lp_fn_hdr_safe_p_ex/5, xa_air_opt_r3_prop_len_ret_fns_data/2, xa_air_opt_r3_prop_len_ret_fns/1, xa_air_opt_r3_dead_storex_fn/1, xa_air_opt_r3_fold_i32_cmp_fn/1, xa_air_opt_r3_pred_st_fwd_fn/1, xa_air_opt_r3_dom_sar3_fn/1, xa_air_opt_r3_wrap_cse_fn/1, xa_air_r2v_f64_lim_scan/3, xa_air_r2v_build_ld_maps/7, xa_air_opt_r3_fix_i32_param_fn/1, xa_air_r1_shl_imm_add_p/3, xa_air_opt_r3_ipa_i32_pwf_fns_data/2, xa_air_opt_r3_ipa_i32_pwf_fns/1, xa_air_opt_r3_win_guard_fn/1, xa_air_opt_r3_ml_unbox_iv_fn/1, xa_air_opt_r3_state_split_fn/1, xa_air_opt_r3_ml_bce_fn/1, xa_air_opt_r3_hoist_len_sub_fn/1, xa_air_opt_r3_ml_loop_fn/1, xa_air_opt_r3_drop_dup_bce_fn/1]).

% local
xa_air_r3u_const_fix(Op, DefM, Vt) ->
    case (not (xa_air_v_op_tag(Op) =:= var)) of
        true -> nil;
        false ->
            Vn = xa_air_v_op_arg1(Op),
            Ins = maps:get(Vn, DefM, nil),
            case ((not (Ins =:= nil orelse Ins =:= [])) andalso
                (al_str(xa_air_inst_op(Ins)) =:= "h.const") andalso
                al_pairp(xa_air_inst_args(Ins)) andalso
                (xa_air_v_op_tag(al_car(xa_air_inst_args(Ins))) =:= 'imm-i')) of
                true ->
                    K = xa_air_v_op_arg1(al_car(xa_air_inst_args(Ins))),
                    case (al_truthy(xa_air_s3_fixnum_p(K)) andalso (K >= -1000000000) andalso (K =< 1000000000)) of
                        true -> K;
                        false -> nil
                    end;
                false ->
                    Fs = xa_air_v_val_facts(Vn, Vt),
                    Rg = case al_truthy(xa_air_opt_tags_has_p(Fs, "fix")) of
                        true -> xa_air_opt_bw_range_fact(Fs);
                        false -> nil
                    end,
                    case ((not (Rg =:= nil orelse Rg =:= [])) andalso
                        al_truthy(xa_air_s3_fixnum_p(al_car(Rg))) andalso
                        (al_car(Rg) =:= al_cdr(Rg)) andalso
                        (al_car(Rg) >= -1000000000) andalso
                        (al_car(Rg) =< 1000000000)) of
                        true -> al_car(Rg);
                        false -> nil
                    end
            end
    end.

% local
% -spec xa_air_r3u_part_edges(any(), integer(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_r3u_part_edges(Eds, Hbid, Idom, Nb, DefM, Vt, Exts, Backs) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true ->
            case ((Exts =:= nil orelse Exts =:= []) orelse (Backs =:= nil orelse Backs =:= [])) of
                true -> nil;
                false -> al_cons(Exts, Backs)
            end;
        false ->
            E = al_car(Eds),
            Pb = al_car(E),
            Op = al_cdr(E),
            case al_truthy(xa_air_r1_dom_p(Hbid, Pb, Idom, Nb)) of
                true -> xa_air_r3u_part_edges(al_cdr(Eds), Hbid, Idom, Nb, DefM, Vt, Exts, al_cons(E, Backs));
                false ->
                    K = xa_air_r3u_const_fix(Op, DefM, Vt),
                    case (K =:= nil orelse K =:= []) of
                        true -> nil;
                        false -> xa_air_r3u_part_edges(al_cdr(Eds), Hbid, Idom, Nb, DefM, Vt, al_cons(al_cons(Pb, K), Exts), Backs)
                    end
            end
    end.

% local
xa_air_r3u_match_backs(Backs, IvBits, DefM, UcntM, FwM, AddM) ->
    case (Backs =:= nil orelse Backs =:= []) of
        true -> al_cons(FwM, AddM);
        false ->
            Op = al_cdr(al_car(Backs)),
            case (not (xa_air_v_op_tag(Op) =:= var)) of
                true -> nil;
                false ->
                    Bv = xa_air_v_op_arg1(Op),
                    Fi = maps:get(Bv, DefM, nil),
                    Fas = case ((not (Fi =:= nil orelse Fi =:= [])) andalso
                        (al_str(xa_air_inst_op(Fi)) =:= "l.fix.word") andalso
                        al_null(xa_air_inst_facts(Fi))) of
                        true -> xa_air_inst_args(Fi);
                        false -> nil
                    end,
                    Av = case ((is_list(Fas) andalso Fas =/= []) andalso
                        al_null(al_cdr(Fas)) andalso
                        (xa_air_v_op_tag(al_car(Fas)) =:= var)) of
                        true -> xa_air_v_op_arg1(al_car(Fas));
                        false -> nil
                    end,
                    Ai = case ((not (Av =:= nil orelse Av =:= [])) andalso (maps:get(Av, UcntM, nil) =:= 1)) of
                        true -> maps:get(Av, DefM, nil);
                        false -> nil
                    end,
                    Aas = case ((not (Ai =:= nil orelse Ai =:= [])) andalso
                        (al_str(xa_air_inst_op(Ai)) =:= "l.add") andalso
                        al_null(xa_air_inst_facts(Ai)) andalso
                        al_truthy(xa_air_r2jt_attrs_ok_p(xa_air_inst_attrs(Ai)))) of
                        true -> xa_air_inst_args(Ai);
                        false -> nil
                    end,
                    St8 = case ((xa_list_len(Aas) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, Aas)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, Aas)) =:= IvBits) andalso
                        (xa_air_v_op_tag(al_nth(1, Aas)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Aas))))) of
                        true -> xa_air_v_op_arg1(al_nth(1, Aas));
                        false -> -1
                    end,
                    Stp = case ((St8 > 0) andalso (St8 =< 8192) andalso ((St8 band 7) =:= 0)) of
                        true -> (St8 bsr 3);
                        false -> -1
                    end,
                    case (Stp =< 0) of
                        true -> nil;
                        false ->
                            xa_air_r3u_match_backs(
                                al_cdr(Backs),
                                IvBits,
                                DefM,
                                UcntM,
                                al_put(FwM, Bv, Av),
                                al_put(AddM, Av, Stp)
                            )
                    end
            end
    end.

% local
% -spec xa_air_r3u_hdr_bound_ok(any(), any(), integer(), any(), any(), any(), integer()) -> any().
xa_air_r3u_hdr_bound_ok(Hblk, IvBits, Hbid, Blocks, Blkidx, Idom, Nb) ->
    Tm = xa_air_blk_term(Hblk),
    Is = xa_air_blk_insts(Hblk),
    case ((Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
        (al_len(Is) < 2)) of
        true -> nil;
        false ->
            Tas = xa_air_term_args(Tm),
            Ci = al_at(Is, al_wrap((al_len(Is) - 1))),
            Cop = al_str(xa_air_inst_op(Ci)),
            Cas = xa_air_inst_args(Ci),
            Cds = xa_air_inst_dsts(Ci),
            Ok = case ((Cop =:= "l.gt") orelse (Cop =:= "l.ge")) of
                true ->
                    case (is_list(Cds) andalso Cds =/= []) of
                        true ->
                            case al_null(al_cdr(Cds)) of
                                true ->
                                    case (xa_list_len(Cas) =:= 2) of
                                        true ->
                                            case (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) of
                                                true ->
                                                    case (xa_air_v_op_arg1(al_nth(0, Cas)) =:= IvBits) of
                                                        true ->
                                                            case (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') of
                                                                true ->
                                                                    case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Cas)))) of
                                                                        true ->
                                                                            ((xa_air_v_op_arg1(al_nth(1, Cas)) >= 0) andalso
                                                                                (xa_air_v_op_arg1(al_nth(1, Cas)) =< 8000000000) andalso
                                                                                ((xa_air_v_op_arg1(al_nth(1, Cas)) band 7) =:= 0) andalso
                                                                                (xa_list_len(Tas) >= 3) andalso
                                                                                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                                                                                (xa_air_v_op_arg1(al_nth(0, Tas)) =:= xa_air_v_dst_name(al_car(Cds))) andalso
                                                                                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref'));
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
            Ebid = case al_truthy(Ok) of
                true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Blkidx, nil);
                false -> nil
            end,
            Etm = case (Ebid =:= nil orelse Ebid =:= []) of
                true -> nil;
                false -> xa_air_blk_term(al_at(Blocks, Ebid))
            end,
            ((not (Etm =:= nil orelse Etm =:= [])) andalso (al_str(xa_air_term_op(Etm)) =:= "ret"))
    end.

% local
% -spec xa_air_r3u_chk_insts(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3u_chk_insts(Insts, I, N, Iv, IvBits, FwM, AddM, UcntM, SarM, OffM, CmpM) ->
    case (I >= N) of
        true -> [SarM, OffM, CmpM];
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            One = ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))),
            Dn = case al_truthy(One) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> ""
            end,
            UseIv = (not al_truthy(xa_air_r2u_no_esc_ops(As, al_put(#{}, Iv, true)))),
            UseVb = (not al_truthy(xa_air_r2u_no_esc_ops(As, al_put(#{}, IvBits, true)))),
            UseFw = (not al_truthy(xa_air_r2u_no_esc_ops(As, FwM))),
            case al_truthy(UseFw) of
                true -> nil;
                false -> case al_truthy(UseIv) of
                    true -> case (al_truthy(One) andalso (Op =:= "l.val.bits") andalso (Dn =:= IvBits)) of
                        true -> xa_air_r3u_chk_insts(Insts, al_wrap((I + 1)), N, Iv, IvBits, FwM, AddM, UcntM, SarM, OffM, CmpM);
                        false -> nil
                    end;
                    false -> case (not al_truthy(UseVb)) of
                        true -> xa_air_r3u_chk_insts(Insts, al_wrap((I + 1)), N, Iv, IvBits, FwM, AddM, UcntM, SarM, OffM, CmpM);
                        false -> case maps:is_key(Dn, AddM) of
                            true -> xa_air_r3u_chk_insts(Insts, al_wrap((I + 1)), N, Iv, IvBits, FwM, AddM, UcntM, SarM, OffM, CmpM);
                            false -> case (al_truthy(One) andalso
                                (Op =:= "l.sar") andalso
                                al_null(xa_air_inst_facts(Ins)) andalso
                                al_null(xa_air_inst_attrs(Ins)) andalso
                                (xa_list_len(As) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(0, As)) =:= IvBits) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                                true -> xa_air_r3u_chk_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Iv,
                                    IvBits,
                                    FwM,
                                    AddM,
                                    UcntM,
                                    al_put(SarM, Dn, true),
                                    OffM,
                                    CmpM
                                );
                                false -> case (al_truthy(One) andalso
                                    ((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                                    al_null(xa_air_inst_facts(Ins)) andalso
                                    al_null(xa_air_inst_attrs(Ins)) andalso
                                    (maps:get(Dn, UcntM, nil) =:= 1) andalso
                                    (xa_list_len(As) =:= 2) andalso
                                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                    (xa_air_v_op_arg1(al_nth(0, As)) =:= IvBits) andalso
                                    (((xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                                            (xa_air_v_op_arg1(al_nth(1, As)) >= -8000000000) andalso
                                            (xa_air_v_op_arg1(al_nth(1, As)) =< 8000000000) andalso
                                            ((xa_air_v_op_arg1(al_nth(1, As)) band 7) =:= 0)) orelse
                                        ((Op =:= "l.add") andalso
                                            (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                                            (xa_air_v_op_arg1(al_nth(1, As)) =:= IvBits)))) of
                                    true -> Kind = case (xa_air_v_op_tag(al_nth(1, As)) =:= var) of
                                        true -> dbl;
                                        false -> al_cons(Op, al_div(xa_air_v_op_arg1(al_nth(1, As)), 8))
                                    end,
                                    xa_air_r3u_chk_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        Iv,
                                        IvBits,
                                        FwM,
                                        AddM,
                                        UcntM,
                                        SarM,
                                        al_put(OffM, Dn, Kind),
                                        CmpM
                                    );
                                    false -> case (al_truthy(One) andalso
                                        ((Op =:= "l.gt") orelse
                                            (Op =:= "l.ge") orelse
                                            (Op =:= "l.lt") orelse
                                            (Op =:= "l.le") orelse
                                            (Op =:= "l.eq") orelse
                                            (Op =:= "l.ne")) andalso
                                        al_null(xa_air_inst_facts(Ins)) andalso
                                        al_truthy(xa_air_r2jt_attrs_ok_p(xa_air_inst_attrs(Ins))) andalso
                                        (xa_list_len(As) =:= 2) andalso
                                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(0, As)) =:= IvBits) andalso
                                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                                        (xa_air_v_op_arg1(al_nth(1, As)) >= -8000000000) andalso
                                        (xa_air_v_op_arg1(al_nth(1, As)) =< 8000000000) andalso
                                        ((xa_air_v_op_arg1(al_nth(1, As)) band 7) =:= 0)) of
                                        true -> xa_air_r3u_chk_insts(
                                            Insts,
                                            al_wrap((I + 1)),
                                            N,
                                            Iv,
                                            IvBits,
                                            FwM,
                                            AddM,
                                            UcntM,
                                            SarM,
                                            OffM,
                                            al_put(CmpM, Dn, al_cons(Op, al_div(xa_air_v_op_arg1(al_nth(1, As)), 8)))
                                        );
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

% local
% -spec xa_air_r3u_chk_blks(list(), integer(), integer(), any(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3u_chk_blks(Blocks, B, Nb, Hname, Pos, Iv, IvBits, FwM, AddM, UcntM, SarM, OffM, CmpM) ->
    case (B >= Nb) of
        true -> [SarM, OffM, CmpM];
        false ->
            Blk = al_at(Blocks, B),
            Iv0 = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            R = xa_air_r3u_chk_insts(Iv0, 0, al_len(Iv0), Iv, IvBits, FwM, AddM, UcntM, SarM, OffM, CmpM),
            TmOk = case (not (R =:= nil orelse R =:= [])) of
                true ->
                    case (Tm =:= nil orelse Tm =:= []) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_air_r3u_term_ok(xa_air_term_args(Tm), Hname, Pos, Iv, IvBits, FwM)
                    end;
                false -> nil
            end,
            case (not al_truthy(TmOk)) of
                true -> nil;
                false ->
                    xa_air_r3u_chk_blks(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Hname,
                        Pos,
                        Iv,
                        IvBits,
                        FwM,
                        AddM,
                        UcntM,
                        al_nth(0, R),
                        al_nth(1, R),
                        al_nth(2, R)
                    )
            end
    end.

%% Verify every argument at index != `skip-pos` on a `blk-ref` to `hname` never references `iv`, `iv-bits`, or `fw-m`.
% local
% -spec xa_air_r3u_bref_other_ok(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3u_bref_other_ok(As, I, SkipPos, Iv, IvBits, FwM) ->
    case (As =:= nil orelse As =:= []) of
        true -> true;
        false -> case (I =:= SkipPos) of
            true -> xa_air_r3u_bref_other_ok(al_cdr(As), al_wrap((I + 1)), SkipPos, Iv, IvBits, FwM);
            false -> A = al_car(As),
            case ((xa_air_v_op_tag(A) =:= var) andalso
                al_truthy(begin
                    V = xa_air_v_op_arg1(A),
                    ((V =:= Iv) orelse (V =:= IvBits) orelse maps:is_key(V, FwM))
                end)) of
                true -> nil;
                false -> xa_air_r3u_bref_other_ok(al_cdr(As), al_wrap((I + 1)), SkipPos, Iv, IvBits, FwM)
            end
        end
    end.

% local
% -spec xa_air_r3u_term_ok(any(), any(), integer(), any(), any(), any()) -> any().
xa_air_r3u_term_ok(Ops, Hname, Pos, Iv, IvBits, FwM) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false ->
            O = al_car(Ops),
            Tg = xa_air_v_op_tag(O),
            case (Tg =:= var) of
                true -> V = xa_air_v_op_arg1(O),
                case ((V =:= Iv) orelse (V =:= IvBits) orelse maps:is_key(V, FwM)) of
                    true -> nil;
                    false -> xa_air_r3u_term_ok(al_cdr(Ops), Hname, Pos, Iv, IvBits, FwM)
                end;
                false -> case (Tg =:= 'blk-ref') of
                    true -> case (al_str(xa_air_v_op_arg1(O)) =:= Hname) of
                        true -> case al_truthy(xa_air_r3u_bref_other_ok(al_nth(2, O), 0, Pos, Iv, IvBits, FwM)) of
                            true -> xa_air_r3u_term_ok(al_cdr(Ops), Hname, Pos, Iv, IvBits, FwM);
                            false -> nil
                        end;
                        false -> case (al_truthy(xa_air_r2u_no_esc_ops(al_nth(2, O), al_put(al_put(#{}, Iv, true), IvBits, true))) andalso
                            al_truthy(xa_air_r2u_no_esc_ops(al_nth(2, O), FwM))) of
                            true -> xa_air_r3u_term_ok(al_cdr(Ops), Hname, Pos, Iv, IvBits, FwM);
                            false -> nil
                        end
                    end;
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_r3u_term_ok(al_cons(al_nth(2, O), al_cdr(Ops)), Hname, Pos, Iv, IvBits, FwM);
                        false -> xa_air_r3u_term_ok(al_cdr(Ops), Hname, Pos, Iv, IvBits, FwM)
                    end
                end
            end
    end.

% local
% -spec xa_air_r3u_chk_offs(list(), integer(), integer(), any(), any()) -> any().
xa_air_r3u_chk_offs(Blocks, B, Nb, OffM, OffSarM) ->
    case (B >= Nb) of
        true -> OffSarM;
        false ->
            Blk = al_at(Blocks, B),
            Iv0 = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            TmOk = case (Tm =:= nil orelse Tm =:= []) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_r2u_no_esc_ops(xa_air_term_args(Tm), OffM)
            end,
            case (not al_truthy(TmOk)) of
                true -> nil;
                false ->
                    R = xa_air_r3u_co_insts(Iv0, 0, al_len(Iv0), OffM, OffSarM),
                    case (R =:= nil orelse R =:= []) of
                        true -> nil;
                        false -> xa_air_r3u_chk_offs(Blocks, al_wrap((B + 1)), Nb, OffM, R)
                    end
            end
    end.

% local
% -spec xa_air_r3u_co_insts(list(), integer(), integer(), any(), any()) -> any().
xa_air_r3u_co_insts(Insts, I, N, OffM, OffSarM) ->
    case (I >= N) of
        true -> OffSarM;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            UsesO = (not al_truthy(xa_air_r2u_no_esc_ops(As, OffM))),
            case (not al_truthy(UsesO)) of
                true -> xa_air_r3u_co_insts(Insts, al_wrap((I + 1)), N, OffM, OffSarM);
                false -> case ((Op =:= "l.sar") andalso
                    (is_list(Ds) andalso Ds =/= []) andalso
                    al_null(al_cdr(Ds)) andalso
                    al_null(xa_air_inst_facts(Ins)) andalso
                    al_null(xa_air_inst_attrs(Ins)) andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                    maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), OffM) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                    true -> xa_air_r3u_co_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        OffM,
                        al_put(OffSarM, xa_air_v_dst_name(al_car(Ds)), xa_air_v_op_arg1(al_nth(0, As)))
                    );
                    false -> nil
                end
            end
    end.

% local
% -spec xa_air_r3u_rw_insts(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3u_rw_insts(Insts, I, N, IvBits, IvU, FwM, AddM, SarM, OffM, OffSarM, CmpM, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            One = ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))),
            Dn = case al_truthy(One) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> ""
            end,
            case ((Dn =:= IvBits) orelse
                maps:is_key(Dn, FwM) orelse
                maps:is_key(Dn, SarM) orelse
                maps:is_key(Dn, OffSarM)) of
                true -> xa_air_r3u_rw_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    IvBits,
                    IvU,
                    FwM,
                    AddM,
                    SarM,
                    OffM,
                    OffSarM,
                    CmpM,
                    Acc
                );
                false -> case maps:is_key(Dn, AddM) of
                    true -> Ni = xa_air_mk_inst(
                        Ds,
                        "l.add",
                        [[var, IvU], ['imm-i', maps:get(Dn, AddM, nil)]],
                        nil,
                        xa_air_inst_src(Ins),
                        nil
                    ),
                    xa_air_r3u_rw_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        IvBits,
                        IvU,
                        FwM,
                        AddM,
                        SarM,
                        OffM,
                        OffSarM,
                        CmpM,
                        al_cons(Ni, Acc)
                    );
                    false -> case maps:is_key(Dn, OffM) of
                        true -> K = maps:get(Dn, OffM, nil),
                        Ni_1 = case (K =:= dbl) of
                            true -> xa_air_mk_inst(Ds, "l.add", [[var, IvU], [var, IvU]], nil, xa_air_inst_src(Ins), nil);
                            false -> xa_air_mk_inst(Ds, al_car(K), [[var, IvU], ['imm-i', al_cdr(K)]], nil, xa_air_inst_src(Ins), nil)
                        end,
                        xa_air_r3u_rw_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            IvBits,
                            IvU,
                            FwM,
                            AddM,
                            SarM,
                            OffM,
                            OffSarM,
                            CmpM,
                            al_cons(Ni_1, Acc)
                        );
                        false -> case maps:is_key(Dn, CmpM) of
                            true -> C = maps:get(Dn, CmpM, nil),
                            Ni_2 = xa_air_mk_inst(Ds, al_car(C), [[var, IvU], ['imm-i', al_cdr(C)]], nil, xa_air_inst_src(Ins), nil),
                            xa_air_r3u_rw_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                IvBits,
                                IvU,
                                FwM,
                                AddM,
                                SarM,
                                OffM,
                                OffSarM,
                                CmpM,
                                al_cons(Ni_2, Acc)
                            );
                            false -> xa_air_r3u_rw_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                IvBits,
                                IvU,
                                FwM,
                                AddM,
                                SarM,
                                OffM,
                                OffSarM,
                                CmpM,
                                al_cons(Ins, Acc)
                            )
                        end
                    end
                end
            end
    end.

% local
% -spec xa_air_r3u_rw_term(any(), any(), integer(), integer(), any(), any()) -> any().
xa_air_r3u_rw_term(Tm, Hname, Pos, B, ExtM, FwM) ->
    case (Tm =:= nil orelse Tm =:= []) of
        true -> Tm;
        false ->
            xa_air_mk_term(
                xa_air_term_op(Tm),
                xa_air_r3u_rw_tops(xa_air_term_args(Tm), Hname, Pos, B, ExtM, FwM, nil),
                xa_air_term_src(Tm),
                xa_air_term_attrs(Tm)
            )
    end.

% local
% -spec xa_air_r3u_rw_bref(any(), any(), integer(), integer(), any(), any()) -> any().
xa_air_r3u_rw_bref(O, Hname, Pos, B, ExtM, FwM) ->
    case ((xa_air_v_op_tag(O) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(O)) =:= Hname)) of
        true ->
            As = al_nth(2, O),
            A = al_nth(Pos, As),
            Na = case maps:is_key(B, ExtM) of
                true -> ['imm-i', maps:get(B, ExtM, nil)];
                false -> case ((xa_air_v_op_tag(A) =:= var) andalso maps:is_key(xa_air_v_op_arg1(A), FwM)) of
                    true -> [var, maps:get(xa_air_v_op_arg1(A), FwM, nil)];
                    false -> A
                end
            end,
            ['blk-ref', xa_air_v_op_arg1(O), xa_air_uiv_set_nth(As, Pos, Na, nil)];
        false -> O
    end.

% local
% -spec xa_air_r3u_rw_tops(any(), any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3u_rw_tops(Ops, Hname, Pos, B, ExtM, FwM, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            O = al_car(Ops),
            Tg = xa_air_v_op_tag(O),
            No = case (Tg =:= 'blk-ref') of
                true -> xa_air_r3u_rw_bref(O, Hname, Pos, B, ExtM, FwM);
                false -> case (Tg =:= 'sw-arm') of
                    true -> ['sw-arm', al_nth(1, O), xa_air_r3u_rw_bref(al_nth(2, O), Hname, Pos, B, ExtM, FwM)];
                    false -> O
                end
            end,
            xa_air_r3u_rw_tops(al_cdr(Ops), Hname, Pos, B, ExtM, FwM, al_cons(No, Acc))
    end.

% local
xa_air_r3u_build_sm(Ks, IvU, OffSarM, Sm) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Sm;
        false ->
            xa_air_r3u_build_sm(
                al_cdr(Ks),
                IvU,
                OffSarM,
                al_put(Sm, al_car(Ks), [
                    var,
                    case (OffSarM =:= nil orelse OffSarM =:= []) of
                        true -> IvU;
                        false -> maps:get(al_car(Ks), OffSarM, nil)
                    end
                ])
            )
    end.

%% Returns nil if the same predecessor block `pb` carries two conflicting external init constants.
% local
xa_air_r3u_put_pairs(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            Pb = al_car(al_car(Ps)),
            Kv = al_cdr(al_car(Ps)),
            case (maps:is_key(Pb, M) andalso (not (maps:get(Pb, M, nil) =:= Kv))) of
                true -> nil;
                false -> xa_air_r3u_put_pairs(al_cdr(Ps), al_put(M, Pb, Kv))
            end
    end.

% local
% -spec xa_air_r3u_rw_blks(list(), integer(), integer(), integer(), any(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3u_rw_blks(Blocks, B, Nb, Hbid, Hname, Pos, IvBits, IvU, ExtM, FwM, AddM, SarM, OffM, OffSarM, CmpM, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Nps = case (B =:= Hbid) of
                true -> xa_air_uiv_set_nth(xa_air_blk_params(Blk), Pos, [IvU, "i64", nil], nil);
                false -> xa_air_blk_params(Blk)
            end,
            Nis = xa_air_r3u_rw_insts(
                xa_air_blk_insts(Blk),
                0,
                al_len(xa_air_blk_insts(Blk)),
                IvBits,
                IvU,
                FwM,
                AddM,
                SarM,
                OffM,
                OffSarM,
                CmpM,
                nil
            ),
            Ntm = xa_air_r3u_rw_term(xa_air_blk_term(Blk), Hname, Pos, B, ExtM, FwM),
            xa_air_r3u_rw_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Hbid,
                Hname,
                Pos,
                IvBits,
                IvU,
                ExtM,
                FwM,
                AddM,
                SarM,
                OffM,
                OffSarM,
                CmpM,
                al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), Nps, Nis, Ntm, xa_air_blk_attrs(Blk)), Acc)
            )
    end.

% local
% -spec xa_air_r3u_try_param(any(), list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r3u_try_param(Fn, Blocks, Hbid, Pos, Idom, Blkidx, Vt, DefM, UcntM) ->
    Nb = al_len(Blocks),
    Hblk = al_at(Blocks, Hbid),
    Hname = al_str(xa_air_blk_name(Hblk)),
    P = al_nth(Pos, xa_air_blk_params(Hblk)),
    Iv = xa_air_v_param_name(P),
    IvFs = xa_air_v_param_facts(P),
    case (not ((al_str(xa_air_v_param_type(P)) =:= "val") andalso al_truthy(xa_air_v_has_fact_p(IvFs, "fix")))) of
        true -> nil;
        false ->
            IvBits = xa_air_uiv_find_vbits(xa_air_blk_insts(Hblk), 0, al_len(xa_air_blk_insts(Hblk)), Iv),
            case ((IvBits =:= nil orelse IvBits =:= []) orelse
                (not al_truthy(xa_air_r3u_hdr_bound_ok(Hblk, IvBits, Hbid, Blocks, Blkidx, Idom, Nb)))) of
                true -> nil;
                false ->
                    Eds = xa_air_uiv_in_edges(Blocks, 0, Nb, Hname, Pos, nil),
                    Pe = case (xa_list_len(Eds) >= 2) of
                        true -> xa_air_r3u_part_edges(Eds, Hbid, Idom, Nb, DefM, Vt, nil, nil);
                        false -> nil
                    end,
                    case (Pe =:= nil orelse Pe =:= []) of
                        true -> nil;
                        false ->
                            ExtM0 = xa_air_r3u_put_pairs(al_car(Pe), #{}),
                            Bm = case (ExtM0 =:= nil orelse ExtM0 =:= []) of
                                true -> nil;
                                false -> xa_air_r3u_match_backs(al_cdr(Pe), IvBits, DefM, UcntM, #{}, #{})
                            end,
                            case (Bm =:= nil orelse Bm =:= []) of
                                true -> nil;
                                false ->
                                    FwM = al_car(Bm),
                                    AddM = al_cdr(Bm),
                                    Cr = xa_air_r3u_chk_blks(Blocks, 0, Nb, Hname, Pos, Iv, IvBits, FwM, AddM, UcntM, #{}, #{}, #{}),
                                    case (Cr =:= nil orelse Cr =:= []) of
                                        true -> nil;
                                        false ->
                                            SarM = al_nth(0, Cr),
                                            OffM = al_nth(1, Cr),
                                            CmpM = al_nth(2, Cr),
                                            OffSarM = case (al_len(OffM) =:= 0) of
                                                true -> #{};
                                                false -> xa_air_r3u_chk_offs(Blocks, 0, Nb, OffM, #{})
                                            end,
                                            case ((OffSarM =:= nil orelse OffSarM =:= []) orelse
                                                (not (al_len(OffSarM) =:= al_len(OffM))) orelse
                                                ((al_len(SarM) =:= 0) andalso (al_len(OffM) =:= 0))) of
                                                true -> nil;
                                                false ->
                                                    KillM = xa_air_r2m_merge_map(
                                                        maps:keys(OffM),
                                                        OffM,
                                                        xa_air_r2m_merge_map(
                                                            maps:keys(AddM),
                                                            AddM,
                                                            xa_air_r2m_merge_map(
                                                                maps:keys(OffSarM),
                                                                OffSarM,
                                                                xa_air_r2m_merge_map(
                                                                    maps:keys(SarM),
                                                                    SarM,
                                                                    xa_air_r2m_merge_map(maps:keys(FwM), FwM, al_put(al_put(#{}, Iv, true), IvBits, true))
                                                                )
                                                            )
                                                        )
                                                    ),
                                                    case (not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blocks, KillM))) of
                                                        true -> nil;
                                                        false ->
                                                            IvU = xa_air_opt_loop_fresh_blk(("_r3u_" ++ Iv), "", Hbid, Vt, #{}),
                                                            ExtM = ExtM0,
                                                            B1 = xa_air_r3u_rw_blks(
                                                                Blocks,
                                                                0,
                                                                Nb,
                                                                Hbid,
                                                                Hname,
                                                                Pos,
                                                                IvBits,
                                                                IvU,
                                                                ExtM,
                                                                FwM,
                                                                AddM,
                                                                SarM,
                                                                OffM,
                                                                OffSarM,
                                                                CmpM,
                                                                nil
                                                            ),
                                                            Sm0 = xa_air_r3u_build_sm(maps:keys(SarM), IvU, nil, #{}),
                                                            Sm = xa_air_r3u_build_sm(maps:keys(OffSarM), IvU, OffSarM, Sm0),
                                                            B2 = case (al_len(Sm) =:= 0) of
                                                                true -> B1;
                                                                false -> xa_air_opt_apply_subst_blks(B1, 0, Nb, Sm, nil)
                                                            end,
                                                            xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, B2))
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

% local
% -spec xa_air_r3u_scan_ps(any(), list(), integer(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r3u_scan_ps(Fn, Blocks, Hbid, P, Np, Idom, Blkidx, Vt, DefM, UcntM) ->
    case (P >= Np) of
        true -> nil;
        false ->
            R = xa_air_r3u_try_param(Fn, Blocks, Hbid, P, Idom, Blkidx, Vt, DefM, UcntM),
            case (not (R =:= nil orelse R =:= [])) of
                true -> R;
                false -> xa_air_r3u_scan_ps(Fn, Blocks, Hbid, al_wrap((P + 1)), Np, Idom, Blkidx, Vt, DefM, UcntM)
            end
    end.

% local
% -spec xa_air_r3u_scan_blks(any(), list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3u_scan_blks(Fn, Blocks, B, Nb, Idom, Blkidx, Vt, InstTgts, DefM, UcntM) ->
    case (B >= Nb) of
        true -> Fn;
        false ->
            Blk = al_at(Blocks, B),
            At = xa_air_blk_attrs(Blk),
            case (al_truthy(xa_air_v_has_attr_p(At, "loop-header")) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "handler"))) andalso
                (not maps:is_key(al_str(xa_air_blk_name(Blk)), InstTgts))) of
                true ->
                    R = xa_air_r3u_scan_ps(
                        Fn,
                        Blocks,
                        B,
                        0,
                        xa_list_len(xa_air_blk_params(Blk)),
                        Idom,
                        Blkidx,
                        Vt,
                        DefM,
                        UcntM
                    ),
                    case (not (R =:= nil orelse R =:= [])) of
                        true -> R;
                        false -> xa_air_r3u_scan_blks(Fn, Blocks, al_wrap((B + 1)), Nb, Idom, Blkidx, Vt, InstTgts, DefM, UcntM)
                    end;
                false -> xa_air_r3u_scan_blks(Fn, Blocks, al_wrap((B + 1)), Nb, Idom, Blkidx, Vt, InstTgts, DefM, UcntM)
            end
    end.

% local
% -spec xa_air_r3u_rounds(any(), integer()) -> any().
xa_air_r3u_rounds(Fn, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            case (Nb < 3) of
                true -> Fn;
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    Vt = xa_air_fn_valtbl(Fn),
                    Idom = al_nth(2, xa_air_opt_blks_pri(Blocks, Bi)),
                    It = xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}),
                    Sc = xa_air_r1_scan_blks(Blocks, 0, Nb, #{}, #{}, #{}, #{}),
                    Ur = xa_air_r1_ucnt_blks(Blocks, 0, Nb, #{}, #{}),
                    Fn1 = xa_air_r3u_scan_blks(Fn, Blocks, 1, Nb, Idom, Bi, Vt, It, al_nth(0, Sc), al_car(Ur)),
                    case (Fn1 =:= Fn) of
                        true -> Fn;
                        false -> xa_air_r3u_rounds(Fn1, al_wrap((Rem - 1)))
                    end
            end
    end.

%% Public R3-W1A entry: post-splice multi-backedge constant-bounded tagged-IV unboxer.
xa_air_opt_r3_unbox_cbound_iv_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false -> xa_air_r3u_rounds(Fn, 4)
    end.

%% Nearest Common Dominator (NCA) of blocks `a` and `b` in dominator tree `idom`.
% local
% -spec xa_air_r3sd_dom_anc(integer(), any(), any(), integer()) -> any().
xa_air_r3sd_dom_anc(X, Idom, M, Fuel) ->
    case ((X < 0) orelse (Fuel =< 0)) of
        true -> M;
        false ->
            P = maps:get(X, Idom, nil),
            case ((P =:= nil orelse P =:= []) orelse (P =:= X)) of
                true -> al_put(M, X, true);
                false -> xa_air_r3sd_dom_anc(P, Idom, al_put(M, X, true), al_wrap((Fuel - 1)))
            end
    end.

% local
% -spec xa_air_r3sd_climb(integer(), any(), any(), integer()) -> any().
xa_air_r3sd_climb(Y, Idom, Am, Fuel) ->
    case ((Y < 0) orelse (Fuel =< 0)) of
        true -> -1;
        false -> case maps:is_key(Y, Am) of
            true -> Y;
            false -> P = maps:get(Y, Idom, nil),
            case ((P =:= nil orelse P =:= []) orelse (P =:= Y)) of
                true -> -1;
                false -> xa_air_r3sd_climb(P, Idom, Am, al_wrap((Fuel - 1)))
            end
        end
    end.

% local
% -spec xa_air_r3sd_nca(integer(), integer(), any()) -> integer().
xa_air_r3sd_nca(A, B, Idom) ->
    case (A =:= B) of
        true -> A;
        false -> case ((A < 0) orelse (B < 0)) of
            true -> -1;
            false -> xa_air_r3sd_climb(B, Idom, xa_air_r3sd_dom_anc(A, Idom, #{}, 64), 64)
        end
    end.

% local
% -spec xa_air_r3sd_mark_ops(any(), integer(), any(), any()) -> any().
xa_air_r3sd_mark_ops(Ops, B, Idom, Um) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Um;
        false ->
            O = al_car(Ops),
            Tg = xa_air_v_op_tag(O),
            case (Tg =:= var) of
                true -> V = xa_air_v_op_arg1(O),
                Cur = maps:get(V, Um, nil),
                Nv = case (Cur =:= nil orelse Cur =:= []) of
                    true -> B;
                    false -> case (Cur =:= B) of
                        true -> B;
                        false -> xa_air_r3sd_nca(Cur, B, Idom)
                    end
                end,
                xa_air_r3sd_mark_ops(al_cdr(Ops), B, Idom, al_put(Um, V, Nv));
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_r3sd_mark_ops(xa_append_fast(al_nth(2, O), al_cdr(Ops)), B, Idom, Um);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_r3sd_mark_ops(al_cons(al_nth(2, O), al_cdr(Ops)), B, Idom, Um);
                        false -> xa_air_r3sd_mark_ops(al_cdr(Ops), B, Idom, Um)
                    end
                end
            end
    end.

% local
% -spec xa_air_r3sd_ublks(list(), integer(), integer(), any(), any()) -> any().
xa_air_r3sd_ublks(Blocks, B, Nb, Idom, Um) ->
    case (B >= Nb) of
        true -> Um;
        false ->
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            U1 = xa_air_r3sd_uinsts(Iv, 0, al_len(Iv), B, Idom, Um),
            U2 = case (Tm =:= nil orelse Tm =:= []) of
                true -> U1;
                false -> xa_air_r3sd_mark_ops(xa_air_term_args(Tm), B, Idom, U1)
            end,
            xa_air_r3sd_ublks(Blocks, al_wrap((B + 1)), Nb, Idom, U2)
    end.

%% Mark every SSA var referenced in a pinned op's operands or `imm-fact` payload as un-sinkable (`-1`).
% local
xa_air_r3sd_pin_fact(Stk, Um) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Um;
        false ->
            X = al_car(Stk),
            Tl = al_cdr(Stk),
            case (is_list(X) andalso X =/= []) of
                true -> xa_air_r3sd_pin_fact([al_car(X) | al_cons(al_cdr(X), Tl)], Um);
                false -> case is_list(X) of
                    true -> xa_air_r3sd_pin_fact(Tl, al_put(Um, X, -1));
                    false -> case is_atom(X) of
                        true -> xa_air_r3sd_pin_fact(Tl, al_put(Um, al_str(X), -1));
                        false -> xa_air_r3sd_pin_fact(Tl, Um)
                    end
                end
            end
    end.

%% Mark all operands of a pinned instruction (`h.refine`) as un-sinkable (`-1`) so defs never sink past it.
% local
xa_air_r3sd_pin_ops(Ops, Um) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Um;
        false ->
            O = al_car(Ops),
            Tg = xa_air_v_op_tag(O),
            case (Tg =:= var) of
                true -> xa_air_r3sd_pin_ops(al_cdr(Ops), al_put(Um, xa_air_v_op_arg1(O), -1));
                false -> case (Tg =:= 'imm-fact') of
                    true -> xa_air_r3sd_pin_ops(al_cdr(Ops), xa_air_r3sd_pin_fact([xa_air_v_op_arg1(O)], Um));
                    false -> xa_air_r3sd_pin_ops(al_cdr(Ops), Um)
                end
            end
    end.

% local
% -spec xa_air_r3sd_uinsts(list(), integer(), integer(), integer(), any(), any()) -> any().
xa_air_r3sd_uinsts(Iv, I, N, B, Idom, Um) ->
    case (I >= N) of
        true -> Um;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Info = xa_air_op_info(Op),
            Pinned = ((Op =:= "h.refine") orelse
                ((not (Info =:= nil orelse Info =:= [])) andalso (not ((al_nth(5, Info) band 4) =:= 0)))),
            U1 = case al_truthy(Pinned) of
                true -> xa_air_r3sd_pin_ops(xa_air_inst_args(Ins), Um);
                false -> xa_air_r3sd_mark_ops(xa_air_inst_args(Ins), B, Idom, Um)
            end,
            xa_air_r3sd_uinsts(Iv, al_wrap((I + 1)), N, B, Idom, U1)
    end.

% local
% -spec xa_air_r3sd_path_ok(integer(), integer(), any(), any(), any(), integer()) -> any().
xa_air_r3sd_path_ok(Cur, Src, Blocks, Idom, InstTgts, Fuel) ->
    case (Cur =:= Src) of
        true -> true;
        false -> case ((Cur =< 0) orelse (Fuel =< 0)) of
            true -> nil;
            false -> Blk = al_at(Blocks, Cur),
            At = xa_air_blk_attrs(Blk),
            case (al_truthy(xa_air_v_has_attr_p(At, "loop-header")) orelse
                al_truthy(xa_air_v_has_attr_p(At, "handler")) orelse
                maps:is_key(al_str(xa_air_blk_name(Blk)), InstTgts)) of
                true -> nil;
                false ->
                    P = maps:get(Cur, Idom, nil),
                    case ((P =:= nil orelse P =:= []) orelse (P =:= Cur)) of
                        true -> nil;
                        false -> xa_air_r3sd_path_ok(P, Src, Blocks, Idom, InstTgts, al_wrap((Fuel - 1)))
                    end
            end
        end
    end.

%% True when operand list `ops` references any variable present in map `m`.
xa_air_r3sd_ops_in_p(Ops, M) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= var) andalso maps:is_key(xa_air_v_op_arg1(al_car(Ops)), M)) of
            true -> true;
            false -> xa_air_r3sd_ops_in_p(al_cdr(Ops), M)
        end
    end.

%% Mark any block parameter of type `ptr` into `m`.
% local
xa_air_r3sd_raw_ps(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            P = al_car(Ps),
            xa_air_r3sd_raw_ps(
                al_cdr(Ps),
                case (al_str(xa_air_v_param_type(P)) =:= "ptr") of
                    true -> al_put(M, xa_air_v_param_name(P), true);
                    false -> M
                end
            )
    end.

%% Mark dsts of `iv[i..n)` that are `ptr`, `l.val.bits` of a non-fixnum `val`, or `i64` derived from `m`.
% local
% -spec xa_air_r3sd_raw_is(list(), integer(), integer(), any(), any()) -> any().
xa_air_r3sd_raw_is(Iv, I, N, Vt, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            One = ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))),
            Dn = case al_truthy(One) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            Dty = case al_truthy(One) of
                true -> al_str(xa_air_v_dst_type(al_car(Ds)));
                false -> ""
            end,
            Bad = case al_truthy(One) of
                true ->
                    case (Dty =:= "ptr") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case ((Op =:= "l.val.bits") andalso
                                (not ((is_list(As) andalso As =/= []) andalso
                                    (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                                    al_truthy(xa_air_opt_licm_tag_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_car(As)), Vt), "fix"))))) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case (Dty =:= "i64") of true -> xa_air_r3sd_ops_in_p(As, M); false -> nil end
                            end
                    end;
                false -> nil
            end,
            xa_air_r3sd_raw_is(
                Iv,
                al_wrap((I + 1)),
                N,
                Vt,
                case al_truthy(Bad) of
                    true -> al_put(M, Dn, true);
                    false -> M
                end
            )
    end.

%% Collect variables holding raw heap pointers or non-fixnum `l.val.bits` (never sink their consumers across safepoints).
% -spec xa_air_r3sd_raw_blks(any(), list(), any(), any()) -> any().
xa_air_r3sd_raw_blks(Rpo, Blocks, Vt, M) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> M;
        false ->
            Blk = al_at(Blocks, al_car(Rpo)),
            M1 = xa_air_r3sd_raw_ps(xa_air_blk_params(Blk), M),
            Iv = xa_air_blk_insts(Blk),
            xa_air_r3sd_raw_blks(al_cdr(Rpo), Blocks, Vt, xa_air_r3sd_raw_is(Iv, 0, al_len(Iv), Vt, M1))
    end.

% local
% -spec xa_air_r3sd_scan_blk(list(), integer(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3sd_scan_blk(Iv, I, N, Src, Blocks, Idom, InstTgts, Um, Frefs, RawM, Kept, MovedM) ->
    case (I >= N) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Kept)), MovedM);
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            One = ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))),
            Dn = case al_truthy(One) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> ""
            end,
            Dty = case al_truthy(One) of
                true -> al_str(xa_air_v_dst_type(al_car(Ds)));
                false -> ""
            end,
            Tgt = case al_truthy(One) of
                true -> maps:get(Dn, Um, nil);
                false -> nil
            end,
            Ok = case al_truthy(One) of
                true ->
                    case (not (Tgt =:= nil orelse Tgt =:= [])) of
                        true ->
                            case (Tgt >= 0) of
                                true ->
                                    case (not (Tgt =:= Src)) of
                                        true ->
                                            case al_truthy(xa_air_r2ss_pure_sink_p(Op, Dty)) of
                                                true ->
                                                    case al_null(xa_air_inst_facts(Ins)) of
                                                        true ->
                                                            case al_null(xa_air_inst_attrs(Ins)) of
                                                                true ->
                                                                    case (not maps:is_key(Dn, Frefs)) of
                                                                        true ->
                                                                            case (not al_truthy(xa_air_r1_blk_pinned_uses_p(Blocks, Tgt, Dn))) of
                                                                                true ->
                                                                                    case (not al_truthy(xa_air_r3sd_ops_in_p(xa_air_inst_args(Ins), RawM))) of
                                                                                        true ->
                                                                                            xa_air_r3sd_path_ok(Tgt, Src, Blocks, Idom, InstTgts, 16);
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
            case al_truthy(Ok) of
                true ->
                    xa_air_r3sd_scan_blk(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Src,
                        Blocks,
                        Idom,
                        InstTgts,
                        Um,
                        Frefs,
                        RawM,
                        Kept,
                        al_put(MovedM, Tgt, al_cons(Ins, maps:get(Tgt, MovedM, nil)))
                    );
                false ->
                    xa_air_r3sd_scan_blk(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Src,
                        Blocks,
                        Idom,
                        InstTgts,
                        Um,
                        Frefs,
                        RawM,
                        al_cons(Ins, Kept),
                        MovedM
                    )
            end
    end.

% local
% -spec xa_air_r3sd_pass(any(), list(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3sd_pass(Rpo, Blocks, Idom, InstTgts, Um, Frefs, RawM, StripM, MovedM, Chg) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [StripM, MovedM, Chg];
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            At = xa_air_blk_attrs(Blk),
            case (al_truthy(xa_air_v_has_attr_p(At, "handler")) orelse
                maps:is_key(al_str(xa_air_blk_name(Blk)), InstTgts)) of
                true -> xa_air_r3sd_pass(al_cdr(Rpo), Blocks, Idom, InstTgts, Um, Frefs, RawM, StripM, MovedM, Chg);
                false ->
                    Iv = xa_air_blk_insts(Blk),
                    R = xa_air_r3sd_scan_blk(Iv, 0, al_len(Iv), B, Blocks, Idom, InstTgts, Um, Frefs, RawM, nil, MovedM),
                    Bchg = (not (al_len(al_car(R)) =:= al_len(Iv))),
                    xa_air_r3sd_pass(
                        al_cdr(Rpo),
                        Blocks,
                        Idom,
                        InstTgts,
                        Um,
                        Frefs,
                        RawM,
                        case al_truthy(Bchg) of
                            true -> al_put(StripM, B, al_car(R));
                            false -> StripM
                        end,
                        al_cdr(R),
                        case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Bchg end
                    )
            end
    end.

%% True when no block in `blocks[b..nb)` contains an arena/catch region op (prevents sinking across `h.arena.exit`).
% local
% -spec xa_air_r3sd_no_reg_blks(list(), integer(), integer()) -> any().
xa_air_r3sd_no_reg_blks(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Iv = xa_air_blk_insts(al_at(Blocks, B)),
            case al_truthy(xa_air_r2rl_no_reg_p(Iv, 0, al_len(Iv))) of
                true -> xa_air_r3sd_no_reg_blks(Blocks, al_wrap((B + 1)), Nb);
                false -> nil
            end
    end.

% local
% -spec xa_air_r3sd_rebuild(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3sd_rebuild(Blocks, B, Nb, StripM, MovedM, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Iv0 = case maps:is_key(B, StripM) of
                true -> maps:get(B, StripM, nil);
                false -> xa_air_blk_insts(Blk)
            end,
            Mv = maps:get(B, MovedM, nil),
            Iv1 = case (Mv =:= nil orelse Mv =:= []) of
                true -> Iv0;
                false -> xa_air_r1_prepend_vec(lists:reverse(Mv), Iv0, 0, al_len(Iv0), nil)
            end,
            Nbk = case ((not maps:is_key(B, StripM)) andalso (Mv =:= nil orelse Mv =:= [])) of
                true -> Blk;
                false ->
                    xa_air_mk_blk(
                        B,
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        Iv1,
                        xa_air_blk_term(Blk),
                        xa_air_blk_attrs(Blk)
                    )
            end,
            xa_air_r3sd_rebuild(Blocks, al_wrap((B + 1)), Nb, StripM, MovedM, al_cons(Nbk, Acc))
    end.

%% Public R3-W1B entry (3 rounds in RPO order so chains `a -> b -> c` sink in exact topological dominance order!).
% local
% -spec xa_air_r3sd_rounds(any(), integer()) -> any().
xa_air_r3sd_rounds(Fn, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            case (Nb < 3) of
                true -> Fn;
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    Pri = xa_air_opt_blks_pri(Blocks, Bi),
                    Rpo = al_nth(1, Pri),
                    Idom = al_nth(2, Pri),
                    case (not (xa_list_len(Rpo) =:= Nb)) of
                        true -> Fn;
                        false ->
                            It = xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}),
                            Um = xa_air_r3sd_ublks(Blocks, 0, Nb, Idom, #{}),
                            Frefs = xa_air_uiv_fact_refs(Fn, Blocks, 0, Nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(Fn), #{})),
                            RawM = xa_air_r3sd_raw_blks(Rpo, Blocks, xa_air_fn_valtbl(Fn), #{}),
                            Pr = xa_air_r3sd_pass(Rpo, Blocks, Idom, It, Um, Frefs, RawM, #{}, #{}, nil),
                            case (not al_truthy(al_nth(2, Pr))) of
                                true -> Fn;
                                false ->
                                    xa_air_r3sd_rounds(
                                        xa_air_opt_rebuild_fn(Fn, xa_air_r3sd_rebuild(Blocks, 0, Nb, al_nth(0, Pr), al_nth(1, Pr), nil)),
                                        al_wrap((Rem - 1))
                                    )
                            end
                    end
            end
    end.

% local
xa_air_r3ol_tiny_latch_p(Blk, Blocks, Blkidx) ->
    Tm = xa_air_blk_term(Blk),
    At = xa_air_blk_attrs(Blk),
    case al_null(xa_air_blk_params(Blk)) of
        true ->
            case (al_len(xa_air_blk_insts(Blk)) =< 2) of
                true ->
                    case (not al_truthy(xa_air_v_has_attr_p(At, "handler"))) of
                        true ->
                            case (not al_truthy(xa_air_v_has_attr_p(At, "loop-header"))) of
                                true ->
                                    case (not (Tm =:= nil orelse Tm =:= [])) of
                                        true ->
                                            case (al_str(xa_air_term_op(Tm)) =:= "jump") of
                                                true ->
                                                    begin
                                                        As = xa_air_term_args(Tm),
                                                        Tid = case ((is_list(As) andalso As =/= []) andalso (xa_air_v_op_tag(al_car(As)) =:= 'blk-ref')) of
                                                            true -> maps:get(al_str(xa_air_v_op_arg1(al_car(As))), Blkidx, nil);
                                                            false -> nil
                                                        end,
                                                        case (not (Tid =:= nil orelse Tid =:= [])) of
                                                            true ->
                                                                xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, Tid)), "loop-header");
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
    end.

% local
% -spec xa_air_r3ol_find(list(), integer(), integer(), any(), any()) -> any().
xa_air_r3ol_find(Blocks, B, Nb, Blkidx, PredCnt) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            case ((Tm =:= nil orelse Tm =:= []) orelse (not (al_str(xa_air_term_op(Tm)) =:= "br"))) of
                true -> xa_air_r3ol_find(Blocks, al_wrap((B + 1)), Nb, Blkidx, PredCnt);
                false ->
                    Tas = xa_air_term_args(Tm),
                    Tid = case ((xa_list_len(Tas) >= 3) andalso (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref')) of
                        true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Blkidx, nil);
                        false -> nil
                    end,
                    Fid = case ((xa_list_len(Tas) >= 3) andalso (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')) of
                        true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Blkidx, nil);
                        false -> nil
                    end,
                    case ((not (Tid =:= nil orelse Tid =:= [])) andalso
                        (not (Fid =:= nil orelse Fid =:= [])) andalso
                        (not (Fid =:= al_wrap((B + 1)))) andalso
                        (Fid > 0) andalso
                        (maps:get(Fid, PredCnt, nil) =:= 1) andalso
                        al_truthy(xa_air_r3ol_tiny_latch_p(al_at(Blocks, Fid), Blocks, Blkidx)) andalso
                        (not al_truthy(xa_air_r3ol_tiny_latch_p(al_at(Blocks, Tid), Blocks, Blkidx)))) of
                        true -> al_cons(B, Fid);
                        false -> xa_air_r3ol_find(Blocks, al_wrap((B + 1)), Nb, Blkidx, PredCnt)
                    end
            end
    end.

% local
% -spec xa_air_r3ol_reorder(list(), integer(), integer(), integer(), integer(), any()) -> any().
xa_air_r3ol_reorder(Blocks, I, Nb, After, Mv, Acc) ->
    case (I >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> case (I =:= Mv) of
            true -> xa_air_r3ol_reorder(Blocks, al_wrap((I + 1)), Nb, After, Mv, Acc);
            false -> case (I =:= After) of
                true -> xa_air_r3ol_reorder(
                    Blocks,
                    al_wrap((I + 1)),
                    Nb,
                    After,
                    Mv,
                    [al_at(Blocks, Mv) | al_cons(al_at(Blocks, I), Acc)]
                );
                false -> xa_air_r3ol_reorder(Blocks, al_wrap((I + 1)), Nb, After, Mv, al_cons(al_at(Blocks, I), Acc))
            end
        end
    end.

xa_air_opt_r3_order_latch_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            case (Nb < 4) of
                true -> Fn;
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    Pc = xa_air_opt_l_dp_pred_counts(Blocks, 0, Nb, Bi, #{}),
                    Hit = xa_air_r3ol_find(Blocks, 1, Nb, Bi, Pc),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> Fn;
                        false -> xa_air_opt_rebuild_fn(Fn, xa_air_r3ol_reorder(Blocks, 0, Nb, al_car(Hit), al_cdr(Hit), nil))
                    end
            end
    end.

%% Collect compiler-generated PTW fast twins `<base>__pwf` in `fns`: a function `nm` is verified as a compiler-generated
%% PTW twin ONLY when either (a) it carries `(ipa-owner base)` or (b) the same module `fns` defines the matching wrapper
%% `base` whose entry block 0 is the compiler-reserved `ptw_sb` stub tailcalling `nm`. User functions named `*__pwf`
%% never have a matching `ptw_sb` wrapper, so name collisions are impossible.
% local
% -spec xa_air_r3_ptw_sb_targets(list(), any()) -> any().
xa_air_r3_ptw_sb_targets(Blks, TwinNm) ->
    case (al_len(Blks) < 1) of
        true -> nil;
        false ->
            B0 = al_at(Blks, 0),
            Tm = xa_air_blk_term(B0),
            case (al_str(xa_air_blk_name(B0)) =:= "ptw_sb") of
                true ->
                    case (not (Tm =:= nil orelse Tm =:= [])) of
                        true ->
                            begin
                                Top = al_str(xa_air_term_op(Tm)),
                                Tas = xa_air_term_args(Tm),
                                case (((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) andalso
                                    (is_list(Tas) andalso Tas =/= []) andalso
                                    (xa_air_v_op_tag(al_car(Tas)) =:= 'imm-sym') andalso
                                    (al_str(xa_air_v_op_arg1(al_car(Tas))) =:= TwinNm)) of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        xa_air_r3_ptw_blk_tc_p(Blks, 1, al_len(Blks), TwinNm)
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

% local
% -spec xa_air_r3_ptw_blk_tc_p(list(), integer(), integer(), any()) -> any().
xa_air_r3_ptw_blk_tc_p(Blks, B, Nb, TwinNm) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Tm = xa_air_blk_term(al_at(Blks, B)),
            Ok = ((not (Tm =:= nil orelse Tm =:= [])) andalso
                ((al_str(xa_air_term_op(Tm)) =:= "tailcall") orelse
                    (al_str(xa_air_term_op(Tm)) =:= "tailcall.u")) andalso
                al_pairp(xa_air_term_args(Tm)) andalso
                (xa_air_v_op_tag(al_car(xa_air_term_args(Tm))) =:= 'imm-sym') andalso
                (al_str(xa_air_v_op_arg1(al_car(xa_air_term_args(Tm)))) =:= TwinNm)),
            case al_truthy(Ok) of
                true -> true;
                false -> xa_air_r3_ptw_blk_tc_p(Blks, al_wrap((B + 1)), Nb, TwinNm)
            end
    end.

% local
xa_air_r3_ptw_wrap_map(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            Blks = xa_air_fn_blocks(Fn),
            xa_air_r3_ptw_wrap_map(
                al_cdr(Fns),
                case ((al_len(Blks) >= 1) andalso (al_str(xa_air_blk_name(al_at(Blks, 0))) =:= "ptw_sb")) of
                    true -> al_put(Acc, xa_air_fn_name(Fn), Blks);
                    false -> Acc
                end
            )
    end.

%% Collect compiler-generated PTW fast twins `<base>__pwf` in `fns`: a function `nm` is admitted ONLY when:
%% 1) it carries verifier-backed module-private visibility (`mod-local` or `closed-world`, non-`entry`, non-`ffi-export`), AND
%% 2) the same module `fns` defines the matching `ptw_sb` wrapper `<base>` tailcalling `nm`.
%% Because `xa-air-ptw-twin-attrs` stamps `mod-local` on every compiler-generated twin (never externally exported),
%% no externally linkable XAO/`--lib` function can spoof visibility even with a crafted `ptw_sb` block.
% local
xa_air_r3_ptw_twins_loop(Fns, Wm, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            At = xa_air_fn_attrs(Fn),
            N = al_len(Nm),
            VisOk = case (al_truthy(xa_air_v_has_attr_p(At, "mod-local")) orelse
                al_truthy(xa_air_v_has_attr_p(At, "closed-world"))) of
                true ->
                    ((not al_truthy(xa_air_v_has_attr_p(At, "entry"))) andalso
                        (not al_truthy(xa_air_v_has_attr_p(At, "ffi-export"))));
                false -> nil
            end,
            Ok = case al_truthy(VisOk) of
                true ->
                    case (N > 5) of
                        true ->
                            case al_truthy(string_eq_at(Nm, al_wrap((N - 5)), "__pwf")) of
                                true ->
                                    begin
                                        Wblks = maps:get(al_sub(Nm, 0, al_wrap((N - 5))), Wm, nil),
                                        case (not (Wblks =:= nil orelse Wblks =:= [])) of
                                            true ->
                                                xa_air_r3_ptw_sb_targets(Wblks, Nm);
                                            false -> nil
                                        end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_r3_ptw_twins_loop(
                al_cdr(Fns),
                Wm,
                case al_truthy(Ok) of
                    true -> al_put(Acc, Nm, true);
                    false -> Acc
                end
            )
    end.

xa_air_r3_ptw_twins_map(Fns) ->
    xa_air_r3_ptw_twins_loop(Fns, xa_air_r3_ptw_wrap_map(Fns, #{}), #{}).

xa_air_r3ip_pwf_name_p(Nm) ->
    N = al_len(Nm),
    case (N >= 5) of true -> string_eq_at(Nm, al_wrap((N - 5)), "__pwf"); false -> nil end.

% local
% -spec xa_air_r3ip_insts_ok(list(), integer(), integer(), string()) -> any().
xa_air_r3ip_insts_ok(Iv, I, N, Top) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Info = xa_air_op_info(Op),
            As = xa_air_inst_args(Ins),
            case (((Op =:= "call.rt") andalso
                    (I =:= al_wrap((N - 1))) andalso
                    (Top =:= "unreachable") andalso
                    al_null(xa_air_inst_dsts(Ins)) andalso
                    (xa_list_len(As) =:= 1) andalso
                    (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                    al_truthy(begin
                        Sn = al_str(xa_air_v_op_arg1(al_car(As))),
                        ((Sn =:= "rt_err_i32_rng") orelse
                            (Sn =:= "rt_err_u8_rng") orelse
                            (Sn =:= "rt_prim_oob") orelse
                            (Sn =:= "rt_div_zero"))
                    end)) orelse
                ((not (Info =:= nil orelse Info =:= [])) andalso
                    (not al_truthy(xa_air_v_any_call_op_p(Op))) andalso
                    (not (Op =:= "l.alloc")) andalso
                    (not (Op =:= "h.alloc")) andalso
                    ((al_nth(4, Info) band 156) =:= 0))) of
                true -> xa_air_r3ip_insts_ok(Iv, al_wrap((I + 1)), N, Top);
                false -> nil
            end
    end.

% -spec xa_air_r3ip_blks_ok(list(), integer(), integer(), any(), any(), integer()) -> integer().
xa_air_r3ip_blks_ok(Blocks, B, Nb, Vt, Blkidx, Ni) ->
    case (B >= Nb) of
        true -> Ni;
        false ->
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            K = al_len(Iv),
            Ni1 = al_wrap((Ni + K)),
            At = xa_air_blk_attrs(Blk),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            TmOk = case (not (Tm =:= nil orelse Tm =:= [])) of
                true ->
                    case al_null(xa_air_term_attrs(Tm)) of
                        true ->
                            case al_truthy(xa_air_opt_h_inline_term_refs_valid_p(Tas, Blkidx)) of
                                true ->
                                    case (Top =:= "jump") of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case (Top =:= "br") of
                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                _ ->
                                                    case (Top =:= "unreachable") of
                                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                        _ ->
                                                            case xa_air_opt_nonuser_trap_p(Top, Tas) of
                                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                                _ ->
                                                                    case (Top =:= "ret") of
                                                                        true ->
                                                                            case (xa_list_len(Tas) =:= 1) of true -> xa_air_opt_licm_var_p(al_car(Tas)); false -> nil end;
                                                                        false -> nil
                                                                    end
                                                            end
                                                    end
                                            end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case ((Ni1 =< 480) andalso
                al_truthy(TmOk) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "handler"))) andalso
                al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(Blk), Vt)) andalso
                al_truthy(xa_air_opt_ll_params_ok_p(xa_air_blk_params(Blk))) andalso
                al_truthy(xa_air_r3ip_insts_ok(Iv, 0, K, Top))) of
                true -> xa_air_r3ip_blks_ok(Blocks, al_wrap((B + 1)), Nb, Vt, Blkidx, Ni1);
                false -> -1
            end
    end.

% local
xa_air_r3ip_cands(Fns, PtwM, BadM, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            At = xa_air_fn_attrs(Fn),
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Ok0 = case maps:is_key(Nm, PtwM) of
                true ->
                    case (not maps:is_key(Nm, BadM)) of
                        true ->
                            case al_truthy(xa_air_opt_licm_tag_p(At, "loop-opt")) of
                                true ->
                                    ((not al_truthy(xa_air_v_has_attr_p(At, "opt-size"))) andalso
                                        (not al_truthy(xa_air_v_has_attr_p(At, "wproof-body"))) andalso
                                        (not al_truthy(xa_air_v_has_attr_p(At, "acr-preempt"))) andalso
                                        (not al_truthy(xa_air_v_has_attr_p(At, "ffi-export"))) andalso
                                        (not al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(Fn))) andalso
                                        (xa_list_len(xa_air_fn_rets(Fn)) =:= 1) andalso
                                        (Nb >= 1) andalso
                                        (Nb =< 24) andalso
                                        (xa_list_len(xa_air_blk_params(al_at(Blocks, 0))) =:= xa_air_fn_params_len(Fn)));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Ni = case al_truthy(Ok0) of
                true -> xa_air_r3ip_blks_ok(Blocks, 0, Nb, xa_air_fn_valtbl(Fn), xa_air_fn_blkidx(Fn), 0);
                false -> -1
            end,
            xa_air_r3ip_cands(
                al_cdr(Fns),
                PtwM,
                BadM,
                case (Ni >= 0) of
                    true -> al_put(Acc, Nm, al_cons(Fn, Ni));
                    false -> Acc
                end
            )
    end.

% local
% -spec xa_air_fn_params_len(any()) -> integer().
xa_air_fn_params_len(Fn) ->
    xa_list_len(xa_air_fn_params(Fn)).

% local
xa_air_r3ip_map(Fns, PtwM, Cands, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            At = xa_air_fn_attrs(Fn),
            Blocks = xa_air_fn_blocks(Fn),
            Nfn = case (maps:is_key(Nm, PtwM) andalso
                al_truthy(xa_air_opt_licm_tag_p(At, "loop-opt")) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "wproof-body"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "acr-preempt"))) andalso
                (not al_truthy(xa_air_opt_has_handler_p(Blocks, 0, al_len(Blocks))))) of
                true -> xa_air_opt_ll_fn_loop(Fn, Cands, 8, 600);
                false -> Fn
            end,
            xa_air_r3ip_map(al_cdr(Fns), PtwM, Cands, al_cons(Nfn, Acc))
    end.

% local
xa_air_r3_unroll_mod(Fns, PtwM, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fns),
            IsP = case al_truthy(xa_air_opt_loop_enabled_p(F)) of
                true ->
                    maps:is_key(xa_air_fn_name(F), PtwM);
                false -> nil
            end,
            Fj = case al_truthy(IsP) of
                true -> xa_air_r2j_loop(F, 64);
                false -> F
            end,
            F0 = case (Fj =:= F) of
                true -> F;
                false -> xa_air_opt_l_fn_core(Fj)
            end,
            F1 = case al_truthy(IsP) of
                true -> xa_air_r2u_rounds(F0, 10);
                false -> F0
            end,
            F2 = case (F1 =:= F0) of
                true -> F0;
                false -> xa_air_opt_l_fn_core(xa_air_r2j_loop(F1, 64))
            end,
            xa_air_r3_unroll_mod(al_cdr(Fns), PtwM, al_cons(F2, Acc))
    end.

xa_air_opt_r3_inl_pwf_fns(Fns) ->
    PtwM = xa_air_r3_ptw_twins_map(Fns),
    F0 = case (al_len(PtwM) =:= 0) of
        true -> Fns;
        false -> xa_air_r3_unroll_mod(Fns, PtwM, nil)
    end,
    Bad0 = case (al_len(PtwM) =:= 0) of
        true -> #{};
        false -> al_cdr(xa_air_r3lp_scan_c_fns(F0, #{}, #{}))
    end,
    C1 = case (al_len(PtwM) =:= 0) of
        true -> #{};
        false -> xa_air_r3ip_cands(F0, PtwM, Bad0, #{})
    end,
    F1 = case (al_len(C1) =:= 0) of
        true -> F0;
        false -> xa_air_r3ip_map(F0, PtwM, C1, nil)
    end,
    F1u = case (F1 =:= F0) of
        true -> F1;
        false -> xa_air_r3_unroll_mod(F1, PtwM, nil)
    end,
    Bad1 = case (F1u =:= F0) of
        true -> Bad0;
        false -> al_cdr(xa_air_r3lp_scan_c_fns(F1u, #{}, #{}))
    end,
    C2 = case (F1u =:= F0) of
        true -> #{};
        false -> xa_air_r3ip_cands(F1u, PtwM, Bad1, #{})
    end,
    F2 = case (al_len(C2) =:= 0) of
        true -> F1u;
        false -> xa_air_r3ip_map(F1u, PtwM, C2, nil)
    end,
    case (F2 =:= F1u) of
        true -> F2;
        false -> xa_air_r3_unroll_mod(F2, PtwM, nil)
    end.

%% Public R2/R3 post-splice module pass driver (relocated from `xa_air_fmt` to keep it < 3000 LOC).
xa_air_opt_r2_post_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            F0a = xa_air_opt_r2_rec_tc_peel_fn(Fn),
            F0b = xa_air_opt_r2_rec_leaf_fn(F0a),
            F0c = xa_air_opt_r2_split_dom_eq_fn(F0b),
            F0 = xa_air_opt_r3_split_dom_ule_fn(F0c),
            F1 = xa_air_r2u_rounds(F0, 10),
            F1b0 = case (F1 =:= F0) of
                true -> F1;
                false -> xa_air_r2j_loop(F1, 64)
            end,
            F1b = xa_air_opt_r3_fix_i32_param_fn(F1b0),
            F1s = xa_air_opt_r1_sar3_fn_ex(F1b, true),
            F1c0 = case ((F1b =:= F0) andalso (F1s =:= F1b)) of
                true -> F1s;
                false -> xa_air_opt_l_fn_core(F1s)
            end,
            F1d = xa_air_opt_r3_dom_sar3_fn(F1c0),
            F1c = xa_air_opt_r3_win_guard_fn(
                case (F1b =:= F0) of
                    true -> F1d;
                    false -> xa_air_opt_bw_fn(F1d)
                end
            ),
            F2a = xa_air_opt_r3_drop_dup_bce_fn(xa_air_opt_r3_wrap_cse_fn(xa_air_opt_r3_fold_i32_cmp_fn(xa_air_opt_r2_post_dom_fn(F1c)))),
            F2m = xa_air_opt_r3_pred_st_fwd_fn(F2a),
            F2 = xa_air_opt_r16_f64_divsqrt_slp_fn(xa_air_opt_r3_dead_storex_fn(xa_air_opt_r2_memfwd_fn(xa_air_opt_r2_slp2_fn(F2m)))),
            F2u = xa_air_opt_r2_unswitch_leaf_fn(F2),
            F2u2 = case (F2u =:= F2) of
                true -> F2u;
                false -> xa_air_r2u_rounds(F2u, 4)
            end,
            F2j = xa_air_opt_r2_jthread_fn(F2u2),
            F2s = xa_air_opt_r3_sink_dom_fn(F2j),
            F2b = xa_air_opt_r2_sched_sel_fn(F2s),
            F3 = xa_air_opt_r2_const_hoist_fn(F2b),
            F3u0 = xa_air_opt_unbox_tag_iv_fn(F3),
            F3u = xa_air_opt_r3_unbox_cbound_iv_fn(F3u0),
            F4 = xa_air_opt_r2_unroll2_strided_fn(F3u),
            F4s = case (F4 =:= F3u) of
                true -> F4;
                false -> xa_air_opt_r1_sar3_fn_ex(F4, true)
            end,
            F5 = xa_air_opt_r3_ml_loop_fn(F4s),
            F5b = xa_air_opt_r4_post_fn(F5),
            F6 = xa_air_opt_r3_order_latch_fn(F5b),
            case (F6 =:= Fn) of
                true -> Fn;
                false -> xa_air_opt_l_cse_imm64_fn(xa_air_opt_l_hoist_imm64_fn(F6))
            end
    end.

%% Run R2/R3/R4/R5/R9/R10 post-splice module passes with `mod-data` escape tracking.
xa_air_opt_r2_post_mod_data(Fns, ModData) ->
    F1 = xa_air_opt_r3_inl_pwf_fns(Fns),
    F2 = xa_air_opt_r3_prop_len_ret_fns_data(xa_air_opt_r3_ipa_i32_pwf_fns_data(F1, ModData), ModData),
    xa_air_opt_r4_post_mod_data(xa_air_opt_r2_post_mod_loop(F2, nil), ModData).

%% Legacy 1-arg wrapper forwarding `nil` `mod-data`.
xa_air_opt_r2_post_mod(Fns) ->
    xa_air_opt_r2_post_mod_data(Fns, nil).

% local
xa_air_opt_r2_post_mod_loop(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_r2_post_mod_loop(al_cdr(Fns), al_cons(xa_air_opt_r2_post_fn(al_car(Fns)), Acc))
    end.

xa_air_opt_r3_sink_dom_fn(Fn) ->
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "ffi-export")) orelse
        al_truthy(begin
            Blks = xa_air_fn_blocks(Fn),
            (not al_truthy(xa_air_r3sd_no_reg_blks(Blks, 0, al_len(Blks))))
        end)) of
        true -> Fn;
        false -> xa_air_r3sd_rounds(Fn, 3)
    end.

%% R3-W5A: Dominating `l.ule x K` Short-Circuit Join Splitting (`and_5 -> els_3` where `0 <= x <= K` is proven!).
%% When `P` ends in `br (l.ule x (i K)) A J` and `A` (1-pred) branches to `J` (`pred-cnt[J] == 2`, `<= 14` non-loop
%% reachable blocks in `J`'s region containing `(l.gt x K)` or `(l.lt x 0)`), clone `J`'s region for `A -> J`
%% folding `(l.gt x K) -> 0` and `(l.lt x 0) -> 0` (100% sound: `x <=u K` implies `0 <= x <= K`!).
% local
% -spec xa_air_r3ul_has_cmp(list(), integer(), integer(), any(), integer()) -> any().
xa_air_r3ul_has_cmp(Iv, I, N, X, K) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case ((xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, As)) =:= X) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (((Op =:= "l.gt") andalso (xa_air_v_op_arg1(al_nth(1, As)) =:= K)) orelse
                    ((Op =:= "l.lt") andalso (xa_air_v_op_arg1(al_nth(1, As)) =:= 0)))) of
                true -> true;
                false -> xa_air_r3ul_has_cmp(Iv, al_wrap((I + 1)), N, X, K)
            end
    end.

% local
% -spec xa_air_r3ul_fold_is(list(), integer(), integer(), any(), integer(), any()) -> any().
xa_air_r3ul_fold_is(Iv, I, N, X, K, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Hit = ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, As)) =:= X) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (((Op =:= "l.gt") andalso (xa_air_v_op_arg1(al_nth(1, As)) =:= K)) orelse
                    ((Op =:= "l.lt") andalso (xa_air_v_op_arg1(al_nth(1, As)) =:= 0)))),
            Nins = case al_truthy(Hit) of
                true ->
                    xa_air_mk_inst(
                        Ds,
                        "l.eq",
                        [['imm-i', 0], ['imm-i', 1]],
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    );
                false -> Ins
            end,
            xa_air_r3ul_fold_is(Iv, al_wrap((I + 1)), N, X, K, al_cons(Nins, Acc))
    end.

% local
% -spec xa_air_r3ul_reach(any(), any(), any(), integer(), any(), integer()) -> any().
xa_air_r3ul_reach(Wl, Blocks, Bi, Jbid, Seen, Lim) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Seen;
        false -> case (Lim =< 0) of
            true -> nil;
            false -> B = al_car(Wl),
            case maps:is_key(B, Seen) of
                true -> xa_air_r3ul_reach(al_cdr(Wl), Blocks, Bi, Jbid, Seen, Lim);
                false ->
                    Blk = al_at(Blocks, B),
                    At = xa_air_blk_attrs(Blk),
                    case (al_truthy(xa_air_v_has_attr_p(At, "handler")) orelse
                        al_truthy(xa_air_v_has_attr_p(At, "loop-header"))) of
                        true ->
                            case (B =:= Jbid) of
                                true -> nil;
                                false -> xa_air_r3ul_reach(al_cdr(Wl), Blocks, Bi, Jbid, Seen, Lim)
                            end;
                        false ->
                            Tm = xa_air_blk_term(Blk),
                            Nx = case (Tm =:= nil orelse Tm =:= []) of
                                true -> nil;
                                false -> xa_air_r2eq_targs(xa_air_term_args(Tm), Bi, nil)
                            end,
                            xa_air_r3ul_reach(
                                xa_rev_prepend(Nx, al_cdr(Wl)),
                                Blocks,
                                Bi,
                                Jbid,
                                al_put(Seen, B, true),
                                al_wrap((Lim - 1))
                            )
                    end
            end
        end
    end.

% local
% -spec xa_air_r3ul_clone(any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_r3ul_clone(Bids, Blocks, Vren, BsetN, Sfx, X, K, Acc) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Blocks, al_car(Bids)),
            Bn = (al_str(xa_air_blk_name(Blk)) ++ Sfx),
            Nps = xa_air_r2u_ren_dsts(xa_air_blk_params(Blk), Vren, nil),
            Iv0 = xa_air_r3ul_fold_is(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), X, K, nil),
            Nis = xa_air_r2u_ren_insts(Iv0, 0, al_len(Iv0), Vren, BsetN, "", "", Sfx, nil),
            Tm = xa_air_blk_term(Blk),
            Ntm = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false ->
                    xa_air_mk_term(
                        xa_air_term_op(Tm),
                        xa_air_r2u_ren_ops(xa_air_term_args(Tm), Vren, BsetN, "", "", Sfx, nil),
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    )
            end,
            xa_air_r3ul_clone(
                al_cdr(Bids),
                Blocks,
                Vren,
                BsetN,
                Sfx,
                X,
                K,
                al_cons(xa_air_mk_blk(-1, Bn, Nps, Nis, Ntm, xa_air_blk_attrs(Blk)), Acc)
            )
    end.

% local
% -spec xa_air_r3ul_scan(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3ul_scan(Blocks, B, Nb, Bi, PredCnt, DefM) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            case ((Tm =:= nil orelse Tm =:= []) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
                (not al_null(xa_air_term_attrs(Tm)))) of
                true -> xa_air_r3ul_scan(Blocks, al_wrap((B + 1)), Nb, Bi, PredCnt, DefM);
                false ->
                    Tas = xa_air_term_args(Tm),
                    Ci = case ((xa_list_len(Tas) >= 3) andalso (xa_air_v_op_tag(al_nth(0, Tas)) =:= var)) of
                        true -> maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), DefM, nil);
                        false -> nil
                    end,
                    Cas = case ((not (Ci =:= nil orelse Ci =:= [])) andalso (al_str(xa_air_inst_op(Ci)) =:= "l.ule")) of
                        true -> xa_air_inst_args(Ci);
                        false -> nil
                    end,
                    Abid = case ((xa_list_len(Cas) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Cas)))) andalso
                        (xa_air_v_op_arg1(al_nth(1, Cas)) >= 0) andalso
                        (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                        al_null(al_nth(2, al_nth(1, Tas))) andalso
                        (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref') andalso
                        al_null(al_nth(2, al_nth(2, Tas)))) of
                        true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil);
                        false -> nil
                    end,
                    Jbid = case (Abid =:= nil orelse Abid =:= []) of
                        true -> nil;
                        false -> maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil)
                    end,
                    Ablk = case ((not (Abid =:= nil orelse Abid =:= [])) andalso
                        (not (Jbid =:= nil orelse Jbid =:= [])) andalso
                        (not (Abid =:= Jbid)) andalso
                        (maps:get(Abid, PredCnt, nil) =:= 1) andalso
                        (maps:get(Jbid, PredCnt, nil) =:= 2)) of
                        true -> al_at(Blocks, Abid);
                        false -> nil
                    end,
                    Atm = case (Ablk =:= nil orelse Ablk =:= []) of
                        true -> nil;
                        false -> xa_air_blk_term(Ablk)
                    end,
                    Atas = case ((not (Atm =:= nil orelse Atm =:= [])) andalso
                        (al_str(xa_air_term_op(Atm)) =:= "br") andalso
                        al_null(xa_air_term_attrs(Atm))) of
                        true -> xa_air_term_args(Atm);
                        false -> nil
                    end,
                    Jnm = case (Jbid =:= nil orelse Jbid =:= []) of
                        true -> "";
                        false -> al_str(xa_air_blk_name(al_at(Blocks, Jbid)))
                    end,
                    AToJ = ((xa_list_len(Atas) >= 3) andalso
                        (xa_air_v_op_tag(al_nth(2, Atas)) =:= 'blk-ref') andalso
                        (al_str(xa_air_v_op_arg1(al_nth(2, Atas))) =:= Jnm) andalso
                        al_null(al_nth(2, al_nth(2, Atas)))),
                    X = case al_truthy(AToJ) of
                        true -> xa_air_v_op_arg1(al_nth(0, Cas));
                        false -> nil
                    end,
                    K = case al_truthy(AToJ) of
                        true -> xa_air_v_op_arg1(al_nth(1, Cas));
                        false -> 0
                    end,
                    Rset = case (al_truthy(AToJ) andalso
                        al_truthy(xa_air_r3ul_has_cmp(
                            xa_air_blk_insts(al_at(Blocks, Jbid)),
                            0,
                            al_len(xa_air_blk_insts(al_at(Blocks, Jbid))),
                            X,
                            K
                        ))) of
                        true -> xa_air_r3ul_reach([Jbid], Blocks, Bi, Jbid, #{}, 18);
                        false -> nil
                    end,
                    case (not (Rset =:= nil orelse Rset =:= [])) of
                        true -> [Abid, Jbid, X, K, Rset, maps:keys(Rset)];
                        false -> xa_air_r3ul_scan(Blocks, al_wrap((B + 1)), Nb, Bi, PredCnt, DefM)
                    end
            end
    end.

% local
% -spec xa_air_r3ul_find_clamp(list(), integer(), integer(), any(), any(), integer(), any(), any()) -> any().
xa_air_r3ul_find_clamp(Iv, I, N, GtM, LtM, Nsel, B0Dset, SkipX) ->
    case (I >= N) of
        true ->
            case (Nsel < 4) of
                true -> nil;
                false -> xa_air_r3ul_match_clamp(maps:keys(GtM), GtM, LtM)
            end;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ns1 = case (Op =:= "l.select") of
                true -> al_wrap((Nsel + 1));
                false -> Nsel
            end,
            Two = ((xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')),
            X = case al_truthy(Two) of
                true -> xa_air_v_op_arg1(al_nth(0, As));
                false -> nil
            end,
            K = case al_truthy(Two) of
                true -> xa_air_v_op_arg1(al_nth(1, As));
                false -> 0
            end,
            Okx = case al_truthy(Two) of
                true ->
                    case (not (X =:= SkipX)) of
                        true ->
                            case (not maps:is_key(X, B0Dset)) of true -> xa_air_s3_fixnum_p(K); false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end,
            Gm1 = case (al_truthy(Okx) andalso (Op =:= "l.gt") andalso (K > 0)) of
                true -> al_put(GtM, X, K);
                false -> GtM
            end,
            Lm1 = case (al_truthy(Okx) andalso (Op =:= "l.lt") andalso (K =:= 0)) of
                true -> al_put(LtM, X, true);
                false -> LtM
            end,
            xa_air_r3ul_find_clamp(Iv, al_wrap((I + 1)), N, Gm1, Lm1, Ns1, B0Dset, SkipX)
    end.

% local
xa_air_r3ul_match_clamp(Ks, GtM, LtM) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case maps:is_key(al_car(Ks), LtM) of
            true -> al_cons(al_car(Ks), maps:get(al_car(Ks), GtM, nil));
            false -> xa_air_r3ul_match_clamp(al_cdr(Ks), GtM, LtM)
        end
    end.

% local
xa_air_r3ul_add_dsts(Ds, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Acc;
        false -> xa_air_r3ul_add_dsts(al_cdr(Ds), al_put(Acc, xa_air_v_param_name(al_car(Ds)), true))
    end.

% local
% -spec xa_air_r3ul_blk_dset(list(), integer(), integer(), any()) -> any().
xa_air_r3ul_blk_dset(Iv, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_r3ul_blk_dset(
                Iv,
                al_wrap((I + 1)),
                N,
                xa_air_r3ul_add_dsts(xa_air_inst_dsts(al_at(Iv, I)), Acc)
            )
    end.

% local
% -spec xa_air_r3ul_guard_scan(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r3ul_guard_scan(Blocks, B, Nb, Bi, Pc, SkipX, OrigJnm) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            At = xa_air_blk_attrs(Blk),
            Iv = xa_air_blk_insts(Blk),
            Ok0 = ((B > 0) andalso
                (al_str(xa_air_blk_name(Blk)) =:= OrigJnm) andalso
                al_null(xa_air_blk_params(Blk)) andalso
                (maps:get(B, Pc, nil) =:= 1) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "handler"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "loop-header"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "cold"))) andalso
                (al_len(Iv) >= 8)),
            Bd = case al_truthy(Ok0) of
                true -> xa_air_r3ul_blk_dset(Iv, 0, al_len(Iv), #{});
                false -> nil
            end,
            Cl = case al_truthy(Ok0) of
                true -> xa_air_r3ul_find_clamp(Iv, 0, al_len(Iv), #{}, #{}, 0, Bd, SkipX);
                false -> nil
            end,
            Rset = case (not (Cl =:= nil orelse Cl =:= [])) of
                true -> xa_air_r3ul_reach([B], Blocks, Bi, B, #{}, 18);
                false -> nil
            end,
            case (not (Rset =:= nil orelse Rset =:= [])) of
                true -> [B, al_car(Cl), al_cdr(Cl), Rset, maps:keys(Rset)];
                false -> xa_air_r3ul_guard_scan(Blocks, al_wrap((B + 1)), Nb, Bi, Pc, SkipX, OrigJnm)
            end
    end.

% local
% -spec xa_air_r3ul_pick_vnm(any(), any(), integer()) -> any().
xa_air_r3ul_pick_vnm(Pfx, Vt, K) ->
    C = (Pfx ++ al_str(K)),
    case maps:is_key(C, Vt) of
        true -> xa_air_r3ul_pick_vnm(Pfx, Vt, al_wrap((K + 1)));
        false -> C
    end.

% local
% -spec xa_air_r3ul_pick_bnm(any(), any(), integer()) -> any().
xa_air_r3ul_pick_bnm(Pfx, Bi, K) ->
    C = (Pfx ++ al_str(K)),
    case maps:is_key(C, Bi) of
        true -> xa_air_r3ul_pick_bnm(Pfx, Bi, al_wrap((K + 1)));
        false -> C
    end.

%% On the FALSE branch of `l.ule x K` (`K >= 0`), `x` is NOT in `[0, K]`, so `(l.gt x K)` is equivalent to `(l.ge x 0)`
%% and `(l.select (l.lt x 0) a (l.select (l.gt x K) b c))` becomes `(l.select (l.lt x 0) a b)` (`c` dead!).
% local
% -spec xa_air_r3ul_fold_oob_is(list(), integer(), integer(), any(), integer(), any(), any(), any()) -> any().
xa_air_r3ul_fold_oob_is(Iv, I, N, X, K, LtV, GtV, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Dnm = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_param_name(al_car(Ds));
                false -> nil
            end,
            IsGt = ((not (Dnm =:= nil orelse Dnm =:= [])) andalso
                (Op =:= "l.gt") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, As)) =:= X) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= K)),
            IsLt = ((not (Dnm =:= nil orelse Dnm =:= [])) andalso
                (Op =:= "l.lt") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, As)) =:= X) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 0)),
            Gt1 = case al_truthy(IsGt) of
                true -> Dnm;
                false -> GtV
            end,
            Lt1 = case al_truthy(IsLt) of
                true -> Dnm;
                false -> LtV
            end,
            Nins = case al_truthy(IsGt) of
                true ->
                    xa_air_mk_inst(
                        Ds,
                        "l.ge",
                        [[var, X], ['imm-i', 0]],
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    );
                false -> Ins
            end,
            xa_air_r3ul_fold_oob_is(Iv, al_wrap((I + 1)), N, X, K, Lt1, Gt1, al_cons(Nins, Acc))
    end.

% local
% -spec xa_air_r3ul_simp_oob_sel(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r3ul_simp_oob_sel(Iv, I, N, LtV, GtV, LtSel, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Dnm = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_param_name(al_car(Ds));
                false -> nil
            end,
            IsLs = ((not (LtV =:= nil orelse LtV =:= [])) andalso
                (not (Dnm =:= nil orelse Dnm =:= [])) andalso
                (Op =:= "l.select") andalso
                (xa_list_len(As) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, As)) =:= LtV)),
            Ls1 = case al_truthy(IsLs) of
                true -> al_put(LtSel, Dnm, al_nth(1, As));
                false -> LtSel
            end,
            IsGs = ((not (GtV =:= nil orelse GtV =:= [])) andalso
                (Op =:= "l.select") andalso
                (xa_list_len(As) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, As)) =:= GtV) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_nth(2, As)), Ls1)),
            Nins = case al_truthy(IsGs) of
                true ->
                    xa_air_mk_inst(
                        Ds,
                        "l.select",
                        [al_nth(0, As), al_nth(1, As), maps:get(xa_air_v_op_arg1(al_nth(2, As)), Ls1, nil)],
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    );
                false -> Ins
            end,
            xa_air_r3ul_simp_oob_sel(Iv, al_wrap((I + 1)), N, LtV, GtV, Ls1, al_cons(Nins, Acc))
    end.

% local
% -spec xa_air_r3ul_find_v(list(), integer(), integer(), any(), any(), integer()) -> any().
xa_air_r3ul_find_v(Iv, I, N, OpS, X, K) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (Op =:= OpS) andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, As)) =:= X) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= K)) of
                true -> xa_air_v_param_name(al_car(Ds));
                false -> xa_air_r3ul_find_v(Iv, al_wrap((I + 1)), N, OpS, X, K)
            end
    end.

% local
% -spec xa_air_r3ul_oob_blk(any(), any(), integer()) -> any().
xa_air_r3ul_oob_blk(Blk, X, K) ->
    Iv = xa_air_blk_insts(Blk),
    N = al_len(Iv),
    LtV = xa_air_r3ul_find_v(Iv, 0, N, "l.lt", X, 0),
    GtV = xa_air_r3ul_find_v(Iv, 0, N, "l.gt", X, K),
    case ((LtV =:= nil orelse LtV =:= []) orelse (GtV =:= nil orelse GtV =:= [])) of
        true -> Blk;
        false ->
            Iv1 = xa_air_r3ul_fold_oob_is(Iv, 0, N, X, K, nil, nil, nil),
            Iv2 = xa_air_r3ul_simp_oob_sel(Iv1, 0, al_len(Iv1), LtV, GtV, #{}, nil),
            xa_air_mk_blk(
                xa_air_blk_id(Blk),
                xa_air_blk_name(Blk),
                xa_air_blk_params(Blk),
                Iv2,
                xa_air_blk_term(Blk),
                xa_air_blk_attrs(Blk)
            )
    end.

% local
% -spec xa_air_r3ul_guard_fn(any(), any(), integer(), any()) -> any().
xa_air_r3ul_guard_fn(Fn, SkipX, SkipK, OrigJnm) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    At = xa_air_fn_attrs(Fn),
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        al_truthy(xa_air_v_has_attr_p(At, "opt-size")) orelse
        al_truthy(xa_air_v_has_attr_p(At, "wproof-body")) orelse
        (Nb < 4) orelse
        (Nb > 64) orelse
        al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb))) of
        true -> Fn;
        false ->
            Bi = xa_air_fn_blkidx(Fn),
            Vt = xa_air_fn_valtbl(Fn),
            Pc = xa_air_opt_l_dp_pred_counts(Blocks, 0, Nb, Bi, #{}),
            It = xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}),
            Hit = xa_air_r3ul_guard_scan(Blocks, 0, Nb, Bi, Pc, SkipX, OrigJnm),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> Fn;
                false ->
                    Jbid = al_nth(0, Hit),
                    X = al_nth(1, Hit),
                    K = al_nth(2, Hit),
                    Rset = al_nth(3, Hit),
                    Rbids = al_nth(4, Hit),
                    Db = xa_air_r2eq_dset(Rbids, Blocks, #{}, #{}),
                    case ((not al_truthy(xa_air_r2eq_no_tgts_p(maps:keys(al_cdr(Db)), It))) orelse
                        (not al_truthy(xa_air_r2u_no_esc(Blocks, 0, Nb, Rset, al_car(Db)))) orelse
                        (not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blocks, al_put(al_car(Db), X, true))))) of
                        true -> Fn;
                        false ->
                            Sfx = xa_air_r2_pick_sfx("_ug", maps:keys(al_car(Db)), maps:keys(al_cdr(Db)), Vt, Bi, 1),
                            Cnm = xa_air_r3ul_pick_vnm("_ugc", Vt, 1),
                            Onm = xa_air_r3ul_pick_bnm((al_str(xa_air_blk_name(al_at(Blocks, Jbid))) ++ "_uo"), Bi, 1),
                            Vren = xa_air_r2u_build_vren(maps:keys(al_car(Db)), Sfx, #{}),
                            Jblk0 = xa_air_r3ul_oob_blk(al_at(Blocks, Jbid), SkipX, SkipK),
                            Blks0 = xa_air_r2_apply_edits(Blocks, 0, Nb, al_put(#{}, Jbid, Jblk0), nil),
                            Clones = xa_air_r3ul_clone(Rbids, Blks0, Vren, al_cdr(Db), Sfx, X, K, nil),
                            Jnm = al_str(xa_air_blk_name(Jblk0)),
                            InNm = (Jnm ++ Sfx),
                            Gblk = xa_air_mk_blk(
                                Jbid,
                                Jnm,
                                nil,
                                xa_air_list_to_vec([xa_air_mk_inst([[Cnm, "b1"]], "l.ule", [[var, X], ['imm-i', K]], nil, nil, nil)]),
                                xa_air_mk_term("br", [[var, Cnm], ['blk-ref', InNm, nil], ['blk-ref', Onm, nil]], nil, nil),
                                xa_air_blk_attrs(Jblk0)
                            ),
                            Oblk = xa_air_mk_blk(
                                -1,
                                Onm,
                                nil,
                                xa_air_blk_insts(Jblk0),
                                xa_air_blk_term(Jblk0),
                                al_cons("cold", xa_air_blk_attrs(Jblk0))
                            ),
                            Blks1 = xa_air_r2_apply_edits(Blks0, 0, Nb, al_put(#{}, Jbid, Gblk), nil),
                            xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, xa_air_opt_l_append_blks(Blks1, 0, Nb, al_cons(Oblk, Clones), nil)))
                    end
            end
    end.

% local
% -spec xa_air_r3ul_map_oob(any(), any(), any(), integer(), any()) -> any().
xa_air_r3ul_map_oob(Blks, Jcnm, X, K, Acc) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Blks),
            xa_air_r3ul_map_oob(
                al_cdr(Blks),
                Jcnm,
                X,
                K,
                al_cons(case (al_str(xa_air_blk_name(B)) =:= Jcnm) of
                    true -> xa_air_r3ul_oob_blk(B, X, K);
                    false -> B
                end, Acc)
            )
    end.

xa_air_opt_r3_split_dom_ule_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    At = xa_air_fn_attrs(Fn),
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        al_truthy(xa_air_v_has_attr_p(At, "opt-size")) orelse
        al_truthy(xa_air_v_has_attr_p(At, "wproof-body")) orelse
        (Nb < 5) orelse
        (Nb > 48) orelse
        al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb))) of
        true -> Fn;
        false ->
            Bi = xa_air_fn_blkidx(Fn),
            Vt = xa_air_fn_valtbl(Fn),
            Pc = xa_air_opt_l_dp_pred_counts(Blocks, 0, Nb, Bi, #{}),
            DefM = al_nth(0, xa_air_r1_scan_blks(Blocks, 0, Nb, #{}, #{}, #{}, #{})),
            It = xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}),
            Hit = xa_air_r3ul_scan(Blocks, 0, Nb, Bi, Pc, DefM),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> Fn;
                false ->
                    Abid = al_nth(0, Hit),
                    Jbid = al_nth(1, Hit),
                    X = al_nth(2, Hit),
                    K = al_nth(3, Hit),
                    Rset = al_nth(4, Hit),
                    Rbids = al_nth(5, Hit),
                    Db = xa_air_r2eq_dset(Rbids, Blocks, #{}, #{}),
                    case ((not al_truthy(xa_air_r2eq_no_tgts_p(maps:keys(al_cdr(Db)), It))) orelse
                        (not al_truthy(xa_air_r2u_no_esc(Blocks, 0, Nb, Rset, al_car(Db)))) orelse
                        (not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blocks, al_put(al_car(Db), X, true))))) of
                        true -> Fn;
                        false ->
                            Sfx = xa_air_r2_pick_sfx("_ul", maps:keys(al_car(Db)), maps:keys(al_cdr(Db)), Vt, Bi, 1),
                            Vren = xa_air_r2u_build_vren(maps:keys(al_car(Db)), Sfx, #{}),
                            Ablk = al_at(Blocks, Abid),
                            Atm = xa_air_blk_term(Ablk),
                            Atas = xa_air_term_args(Atm),
                            Aci = case (xa_air_v_op_tag(al_nth(0, Atas)) =:= var) of
                                true -> maps:get(xa_air_v_op_arg1(al_nth(0, Atas)), DefM, nil);
                                false -> nil
                            end,
                            Acas = case ((not (Aci =:= nil orelse Aci =:= [])) andalso (al_str(xa_air_inst_op(Aci)) =:= "l.ule")) of
                                true -> xa_air_inst_args(Aci);
                                false -> nil
                            end,
                            HasY = case (xa_list_len(Acas) =:= 2) of
                                true ->
                                    case (xa_air_v_op_tag(al_nth(0, Acas)) =:= var) of
                                        true ->
                                            case (xa_air_v_op_tag(al_nth(1, Acas)) =:= 'imm-i') of
                                                true ->
                                                    case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Acas)))) of
                                                        true ->
                                                            (xa_air_v_op_arg1(al_nth(1, Acas)) >= 0);
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            Clones0 = xa_air_r3ul_clone(Rbids, Blocks, Vren, al_cdr(Db), Sfx, X, K, nil),
                            Jcnm = (al_str(xa_air_blk_name(al_at(Blocks, Jbid))) ++ Sfx),
                            Clones = case al_truthy(HasY) of
                                true ->
                                    xa_air_r3ul_map_oob(
                                        Clones0,
                                        Jcnm,
                                        xa_air_v_op_arg1(al_nth(0, Acas)),
                                        xa_air_v_op_arg1(al_nth(1, Acas)),
                                        nil
                                    );
                                false -> Clones0
                            end,
                            Jref = al_nth(2, Atas),
                            Nablk = xa_air_mk_blk(
                                Abid,
                                xa_air_blk_name(Ablk),
                                xa_air_blk_params(Ablk),
                                xa_air_blk_insts(Ablk),
                                xa_air_mk_term(
                                    "br",
                                    [
                                        al_nth(0, Atas),
                                        al_nth(1, Atas),
                                        ['blk-ref', (al_str(xa_air_v_op_arg1(Jref)) ++ Sfx), al_nth(2, Jref)]
                                    ],
                                    xa_air_term_src(Atm),
                                    nil
                                ),
                                xa_air_blk_attrs(Ablk)
                            ),
                            Blks1 = xa_air_r2_apply_edits(Blocks, 0, Nb, al_put(#{}, Abid, Nablk), nil),
                            xa_air_r3ul_guard_fn(
                                xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, xa_air_opt_l_append_blks(Blks1, 0, Nb, Clones, nil))),
                                X,
                                K,
                                al_str(xa_air_blk_name(al_at(Blocks, Jbid)))
                            )
                    end
            end
    end.

%% Collect block params that only ever receive `p0nm` (directly or across loop-header phis).
% local
xa_air_r3lp_rec_args(Ps, As, Pm) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (As =:= nil orelse As =:= [])) of
        true -> Pm;
        false ->
            Pn = xa_air_v_param_name(al_car(Ps)),
            A = al_car(As),
            V = case (xa_air_v_op_tag(A) =:= var) of
                true -> xa_air_v_op_arg1(A);
                false -> nil
            end,
            Cur = maps:get(Pn, Pm, nil),
            xa_air_r3lp_rec_args(
                al_cdr(Ps),
                al_cdr(As),
                al_put(Pm, Pn, case (V =:= nil orelse V =:= []) of
                    true -> bad;
                    false -> case (Cur =:= bad) of
                        true -> bad;
                        false -> al_cons(V, Cur)
                    end
                end)
            )
    end.

%% Scan terminator block-ref arguments for non-entry, non-handler, non-inst-target blocks into `pm`.
% local
xa_air_r3lp_scan_targs(Tas, Bi, Blks, It, Pm) ->
    case (Tas =:= nil orelse Tas =:= []) of
        true -> Pm;
        false ->
            Op = al_car(Tas),
            Tg = xa_air_v_op_tag(Op),
            case (Tg =:= 'blk-ref') of
                true -> Bnm = al_str(xa_air_v_op_arg1(Op)),
                Bid = maps:get(Bnm, Bi, nil),
                Blk = case ((not (Bid =:= nil orelse Bid =:= [])) andalso (Bid > 0) andalso (not maps:is_key(Bnm, It))) of
                    true -> al_at(Blks, Bid);
                    false -> nil
                end,
                Ok = ((not (Blk =:= nil orelse Blk =:= [])) andalso
                    (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")))),
                xa_air_r3lp_scan_targs(
                    al_cdr(Tas),
                    Bi,
                    Blks,
                    It,
                    case al_truthy(Ok) of
                        true -> xa_air_r3lp_rec_args(xa_air_blk_params(Blk), al_nth(2, Op), Pm);
                        false -> Pm
                    end
                );
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_r3lp_scan_targs(al_cons(al_nth(2, Op), al_cdr(Tas)), Bi, Blks, It, Pm);
                    false -> xa_air_r3lp_scan_targs(al_cdr(Tas), Bi, Blks, It, Pm)
                end
            end
    end.

%% Accumulate incoming terminator arguments per non-entry block param using precomputed `it` inst-target set.
% local
% -spec xa_air_r3lp_scan_blks_it(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3lp_scan_blks_it(Blks, B, Nb, Bi, It, Pm) ->
    case (B >= Nb) of
        true -> Pm;
        false ->
            Tm = xa_air_blk_term(al_at(Blks, B)),
            xa_air_r3lp_scan_blks_it(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Bi,
                It,
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> Pm;
                    false -> xa_air_r3lp_scan_targs(xa_air_term_args(Tm), Bi, Blks, It, Pm)
                end
            )
    end.

%% Collect incoming terminator args for non-entry, non-handler, non-inst-target block params across `blks`.
% local
% -spec xa_air_r3lp_scan_blks(list(), integer(), integer(), any(), any()) -> any().
xa_air_r3lp_scan_blks(Blks, B, Nb, Bi, Pm) ->
    xa_air_r3lp_scan_blks_it(Blks, B, Nb, Bi, xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}), Pm).

% local
xa_air_r3lp_in_eq_p(Vs, Eqm, Pn) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> true;
        false -> case ((al_car(Vs) =:= Pn) orelse maps:is_key(al_car(Vs), Eqm)) of
            true -> xa_air_r3lp_in_eq_p(al_cdr(Vs), Eqm, Pn);
            false -> nil
        end
    end.

% local
xa_air_r3lp_eq_step(Ks, Pm, Eqm, Chg) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Eqm, Chg);
        false ->
            K = al_car(Ks),
            Vs = maps:get(K, Pm, nil),
            case (maps:is_key(K, Eqm) orelse
                (Vs =:= bad) orelse
                (Vs =:= nil orelse Vs =:= []) orelse
                (not al_truthy(xa_air_r3lp_in_eq_p(Vs, Eqm, K)))) of
                true -> xa_air_r3lp_eq_step(al_cdr(Ks), Pm, Eqm, Chg);
                false -> xa_air_r3lp_eq_step(al_cdr(Ks), Pm, al_put(Eqm, K, true), true)
            end
    end.

%% Injective length-prefixed pair key `(base, idx)`: collision-free for all SSA identifier strings.
% local
xa_air_r3lp_pair_key(A, B) ->
    (al_str(al_len(A)) ++ ":" ++ A ++ ":" ++ B).

%% Resolve the canonical vector base whose length is represented by `len-op`:
%% `(l.load (type i64) base (i 3))` where `base` has `(kind *-vec)` -> `base`; or nil.
% local
xa_air_r3lp_len_base(LenOp, DefM, Vt) ->
    case (not (xa_air_v_op_tag(LenOp) =:= var)) of
        true -> nil;
        false ->
            Ins = maps:get(xa_air_v_op_arg1(LenOp), DefM, nil),
            case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false ->
                    Iop = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    case ((Iop =:= "l.load") andalso
                        (xa_list_len(As) =:= 3) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                        (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                        al_truthy(xa_air_dp_vec_kind_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_nth(1, As)), Vt))) andalso
                        (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(2, As)) =:= 3)) of
                        true -> xa_air_v_op_arg1(al_nth(1, As));
                        false -> nil
                    end
            end
    end.

%% True when `base` has `(len-is L)` (`L > 0`) and constant `k` satisfies `0 <= k < L`.
% local
% -spec xa_air_r3lp_const_in_base_p(any(), integer(), any()) -> any().
xa_air_r3lp_const_in_base_p(Base, K, Vt) ->
    Lf = xa_air_r3lp_len_fact(xa_air_v_val_facts(Base, Vt)),
    case (is_list(Lf) andalso Lf =/= []) of
        true ->
            case al_pairp(al_cdr(Lf)) of
                true ->
                    case al_truthy(xa_air_s3_fixnum_p(al_car(al_cdr(Lf)))) of
                        true ->
                            ((K >= 0) andalso (K < al_car(al_cdr(Lf))));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when `(base, idx-op)` is proven strictly in-bounds of `base`'s own element payload `[0, len(base))`!
% local
xa_air_r3lp_idx_safe_p(Base, IdxOp, Vt, NnM) ->
    Tg = xa_air_v_op_tag(IdxOp),
    case (Tg =:= 'imm-i') of
        true -> K = xa_air_v_op_arg1(IdxOp),
        case al_truthy(xa_air_s3_fixnum_p(K)) of
            true ->
                xa_air_r3lp_const_in_base_p(Base, K, Vt);
            false -> nil
        end;
        false -> case (Tg =:= var) of
            true -> V = xa_air_v_op_arg1(IdxOp),
            Rg = xa_air_opt_bw_range_fact(xa_air_v_val_facts(V, Vt)),
            Lf = xa_air_r3lp_len_fact(xa_air_v_val_facts(Base, Vt)),
            case maps:is_key(xa_air_r3lp_pair_key(Base, ("v:" ++ V)), NnM) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (not (Rg =:= nil orelse Rg =:= [])) of
                        true ->
                            case (is_list(Lf) andalso Lf =/= []) of
                                true ->
                                    case al_pairp(al_cdr(Lf)) of
                                        true ->
                                            case al_truthy(xa_air_s3_fixnum_p(al_car(Rg))) of
                                                true ->
                                                    case al_truthy(xa_air_s3_fixnum_p(al_cdr(Rg))) of
                                                        true ->
                                                            case al_truthy(xa_air_s3_fixnum_p(al_car(al_cdr(Lf)))) of
                                                                true ->
                                                                    ((al_car(Rg) >= 0) andalso (al_cdr(Rg) < al_car(al_cdr(Lf))));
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
            end;
            false -> nil
        end
    end.

% local
xa_air_r3lp_kind_is_p(Fs, K) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Fs)) andalso
            (al_str(al_car(al_car(Fs))) =:= "kind") andalso
            al_pairp(al_cdr(al_car(Fs))) andalso
            (al_str(al_car(al_cdr(al_car(Fs)))) =:= K)) of
            true -> true;
            false -> xa_air_r3lp_kind_is_p(al_cdr(Fs), K)
        end
    end.

% local
% -spec xa_air_r3lp_elem_sz(any(), any()) -> integer().
xa_air_r3lp_elem_sz(Fs, TyS) ->
    case ((TyS =:= "i32") andalso al_truthy(xa_air_r3lp_kind_is_p(Fs, "i32-vec"))) of
        true -> 4;
        false -> case ((TyS =:= "i64") andalso al_truthy(xa_air_r3lp_kind_is_p(Fs, "i64-vec"))) of
            true -> 8;
            false -> case ((TyS =:= "f64") andalso al_truthy(xa_air_r3lp_kind_is_p(Fs, "f64-vec"))) of
                true -> 8;
                false -> case ((TyS =:= "i8") andalso al_truthy(xa_air_r3lp_kind_is_p(Fs, "u8-vec"))) of
                    true -> 1;
                    false -> case ((TyS =:= "val") andalso al_truthy(xa_air_r3lp_kind_is_p(Fs, "vec"))) of
                        true -> 8;
                        false -> -1
                    end
                end
            end
        end
    end.

%% Optional inductive `l1` map (`var -> (len-is L)`) proven solely via entry facts + header-safe `lp-m` ret0 calls + phis.
%% By strong induction on execution step `t`, verifying every store in `fn` lies strictly in `[11, 11+L*esz)` under `l1`
%% proves zero headers are ever mutated, establishing `len(v) == L` for all `v in l1` at every step `t`!
% local
xa_air_r3lp_hdr_safe_op_p(Op, As, Vt, NnM, L1, M8) ->
    case (al_truthy(xa_air_r3ds_pure_op_p(Op)) orelse
        (Op =:= "l.fadd") orelse
        (Op =:= "l.fsub") orelse
        (Op =:= "l.fmul") orelse
        (Op =:= "l.fdiv") orelse
        (Op =:= "l.fsqrt") orelse
        (Op =:= "l.ffloor") orelse
        (Op =:= "l.fceil") orelse
        (Op =:= "l.ftrunc") orelse
        (Op =:= "l.bitcast") orelse
        (Op =:= "l.tag") orelse
        (Op =:= "l.sdiv") orelse
        (Op =:= "l.srem") orelse
        (Op =:= "l.udiv") orelse
        (Op =:= "l.urem") orelse
        (Op =:= "l.umulh") orelse
        (Op =:= "l.shr") orelse
        (Op =:= "l.lshr") orelse
        (Op =:= "l.fneg") orelse
        (Op =:= "l.fabs") orelse
        (Op =:= "l.i2f") orelse
        (Op =:= "l.f2i") orelse
        (Op =:= "l.feq") orelse
        (Op =:= "l.flt") orelse
        (Op =:= "l.fle") orelse
        (Op =:= "l.fgt") orelse
        (Op =:= "l.fge") orelse
        (Op =:= "v.load") orelse
        (Op =:= "v.add") orelse
        (Op =:= "v.sub") orelse
        (Op =:= "v.mul") orelse
        (Op =:= "v.div") orelse
        (Op =:= "v.sqrt") orelse
        (Op =:= "v.broadcast") orelse
        (Op =:= "v.pack") orelse
        (Op =:= "v.packh") orelse
        (Op =:= "v.extract")) of
        true -> true;
        false -> case ((Op =:= "l.store") andalso
            (xa_list_len(As) >= 3) andalso
            (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
            (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
            (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(2, As))))) of
            true -> Base = xa_air_v_op_arg1(al_nth(1, As)),
            Fs = xa_air_v_val_facts(Base, Vt),
            Esz = xa_air_r3lp_elem_sz(Fs, al_str(xa_air_v_op_arg1(al_nth(0, As)))),
            D = xa_air_v_op_arg1(al_nth(2, As)),
            case (Esz > 0) of
                true ->
                    case (D >= 11) of
                        true ->
                            case (al_wrap((D - 11)) =:= al_wrap((al_div(al_wrap((D - 11)), Esz) * Esz))) of
                                true ->
                                    begin
                                        K = al_div(al_wrap((D - 11)), Esz),
                                        case xa_air_r3lp_const_in_base_p(Base, K, Vt) of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                case xa_air_r6_r3lp_l1_in_base_p(Base, K, L1) of
                                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                    _ ->
                                                        case maps:is_key(xa_air_r3lp_pair_key(Base, ("i:" ++ al_str(K))), NnM) of
                                                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                            _ ->
                                                                begin
                                                                    Ml = maps:get(("ml:" ++ Base), NnM, nil),
                                                                    ((not (Ml =:= nil orelse Ml =:= [])) andalso (K < Ml))
                                                                end
                                                        end
                                                end
                                        end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
            false -> case ((Op =:= "l.storex") andalso
                (xa_list_len(As) >= 5) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(3, As)) =:= 'imm-i') andalso
                (xa_air_v_op_tag(al_nth(4, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(4, As))))) of
                true -> Base_1 = xa_air_v_op_arg1(al_nth(1, As)),
                Fs_1 = xa_air_v_val_facts(Base_1, Vt),
                Esz_1 = xa_air_r3lp_elem_sz(Fs_1, al_str(xa_air_v_op_arg1(al_nth(0, As)))),
                Disp = xa_air_v_op_arg1(al_nth(4, As)),
                case (Esz_1 > 0) of
                    true ->
                        case (xa_air_v_op_arg1(al_nth(3, As)) =:= Esz_1) of
                            true ->
                                case (Disp >= 11) of
                                    true ->
                                        case (al_wrap((Disp - 11)) =:= al_wrap((al_div(al_wrap((Disp - 11)), Esz_1) * Esz_1))) of
                                            true ->
                                                begin
                                                    C = al_div(al_wrap((Disp - 11)), Esz_1),
                                                    case (C =:= 0) of
                                                        true -> xa_air_r3lp_idx_safe_p(Base_1, al_nth(2, As), Vt, NnM);
                                                        false -> xa_air_r6_r3lp_storex_off_ok(Base_1, al_nth(2, As), C, Fs_1, NnM, L1, M8)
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
            end
        end
    end.

% local
% -spec xa_air_r3lp_insts_len_safe_p(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r3lp_insts_len_safe_p(Iv, I, N, LpM, Vt, NnM, L1, M8) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case ((Op =:= "call") orelse (Op =:= "call.u")) of
                true -> case ((xa_list_len(As) >= 2) andalso
                    (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                    maps:is_key(al_str(xa_air_v_op_arg1(al_car(As))), LpM)) of
                    true -> xa_air_r3lp_insts_len_safe_p(Iv, al_wrap((I + 1)), N, LpM, Vt, NnM, L1, M8);
                    false -> nil
                end;
                false -> case ((Op =:= "call.rt") andalso
                    (is_list(As) andalso As =/= []) andalso
                    (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                    al_truthy(xa_be_x64_noreturn_rt_p(al_str(xa_air_v_op_arg1(al_car(As)))))) of
                    true -> xa_air_r3lp_insts_len_safe_p(Iv, al_wrap((I + 1)), N, LpM, Vt, NnM, L1, M8);
                    false -> case al_truthy(xa_air_r3lp_hdr_safe_op_p(Op, As, Vt, NnM, L1, M8)) of
                        true -> xa_air_r3lp_insts_len_safe_p(Iv, al_wrap((I + 1)), N, LpM, Vt, NnM, L1, M8);
                        false -> nil
                    end
                end
            end
    end.

%% Extract list of `(base . idx-key)` facts from `(l.ult idx len_base)`:
% local
xa_air_r3lp_br_ult_pair(COp, DefM, Vt) ->
    case (not (xa_air_v_op_tag(COp) =:= var)) of
        true -> nil;
        false ->
            Ci = maps:get(xa_air_v_op_arg1(COp), DefM, nil),
            Cas = case ((not (Ci =:= nil orelse Ci =:= [])) andalso (al_str(xa_air_inst_op(Ci)) =:= "l.ult")) of
                true -> xa_air_inst_args(Ci);
                false -> nil
            end,
            Base = case (xa_list_len(Cas) =:= 2) of
                true -> xa_air_r3lp_len_base(al_nth(1, Cas), DefM, Vt);
                false -> nil
            end,
            case (Base =:= nil orelse Base =:= []) of
                true -> nil;
                false ->
                    A0 = al_nth(0, Cas),
                    case (xa_air_v_op_tag(A0) =:= var) of
                        true -> al_cons(Base, ("v:" ++ xa_air_v_op_arg1(A0)));
                        false -> case ((xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A0))) andalso
                            (xa_air_v_op_arg1(A0) >= 0)) of
                            true -> al_cons(Base, ("i:" ++ al_str(xa_air_v_op_arg1(A0))));
                            false -> nil
                        end
                    end
            end
    end.

%% `xa-air-r3lp-nn-edge` and `xa-air-r3lp-nn-add-ps` live in `src/xa_air_opt_r5.aln` (keeps `r3.aln` <= 3,000 LOC).
% local
% -spec xa_air_r3lp_hdr_dfs(any(), list(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3lp_hdr_dfs(Wl, Blks, Nb, Kids, Idom, Pc, DefM, LpM, Vt, L1, M8) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false ->
            E = al_car(Wl),
            B = al_car(E),
            Nn0 = al_cdr(E),
            Blk = al_at(Blks, B),
            Nn1 = case (B > 0) of
                true ->
                    xa_air_r3lp_nn_add_ps(
                        xa_air_blk_params(Blk),
                        0,
                        Blks,
                        Nb,
                        al_str(xa_air_blk_name(Blk)),
                        Idom,
                        Pc,
                        DefM,
                        Vt,
                        Nn0,
                        L1
                    );
                false -> Nn0
            end,
            Iv = xa_air_blk_insts(Blk),
            case (not al_truthy(xa_air_r3lp_insts_len_safe_p(Iv, 0, al_len(Iv), LpM, Vt, Nn1, L1, M8))) of
                true -> nil;
                false ->
                    xa_air_r3lp_hdr_dfs(
                        xa_air_r3lp_hdr_push(maps:get(B, Kids, nil), B, Blks, Pc, DefM, Vt, Nn1, L1, al_cdr(Wl)),
                        Blks,
                        Nb,
                        Kids,
                        Idom,
                        Pc,
                        DefM,
                        LpM,
                        Vt,
                        L1,
                        M8
                    )
            end
    end.

% local
% -spec xa_air_r3lp_hdr_push(any(), integer(), list(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3lp_hdr_push(Ks, P, Blks, Pc, DefM, Vt, NnM, L1, Wl) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Wl;
        false ->
            K = al_car(Ks),
            Nn1 = xa_air_r3lp_nn_edge(P, K, Blks, Pc, DefM, Vt, NnM, L1),
            xa_air_r3lp_hdr_push(al_cdr(Ks), P, Blks, Pc, DefM, Vt, NnM, L1, al_cons(al_cons(K, Nn1), Wl))
    end.

% -spec xa_air_r3lp_fn_hdr_safe_p_ex(any(), list(), integer(), any(), any()) -> any().
xa_air_r3lp_fn_hdr_safe_p_ex(Fn, Blks, Nb, LpM, L1) ->
    Bi = xa_air_fn_blkidx(Fn),
    Vt = xa_air_fn_valtbl(Fn),
    Pri = xa_air_opt_blks_pri(Blks, Bi),
    Rpo = al_nth(1, Pri),
    Idom = al_nth(2, Pri),
    case (not (xa_list_len(Rpo) =:= Nb)) of
        true -> nil;
        false ->
            Pc = xa_air_opt_l_dp_pred_counts(Blks, 0, Nb, Bi, #{}),
            Kids = xa_air_r3ic_build_kids(1, Nb, Idom, #{}),
            DefM = al_nth(0, xa_air_r1_scan_blks(Blks, 0, Nb, #{}, #{}, #{}, #{})),
            M8M = xa_air_r6_r3lp_collect_m8(Blks, Nb, DefM, Vt),
            xa_air_r3lp_hdr_dfs([al_cons(0, #{})], Blks, Nb, Kids, Idom, Pc, DefM, LpM, Vt, L1, M8M)
    end.

% local
% -spec xa_air_r3lp_fn_hdr_safe_p(any(), list(), integer(), any()) -> any().
xa_air_r3lp_fn_hdr_safe_p(Fn, Blks, Nb, LpM) ->
    xa_air_r3lp_fn_hdr_safe_p_ex(Fn, Blks, Nb, LpM, nil).

%% Seed `eqm` with `p0nm` + dsts of direct calls to `lp-m` functions whose arg 0 is in `eqm`, plus phis of `eqm`.
% local
% -spec xa_air_r3lp_eq_calls(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3lp_eq_calls(Blks, B, Nb, LpM, Eqm, Chg) ->
    case (B >= Nb) of
        true -> al_cons(Eqm, Chg);
        false ->
            R = xa_air_r3lp_eq_cis(
                xa_air_blk_insts(al_at(Blks, B)),
                0,
                al_len(xa_air_blk_insts(al_at(Blks, B))),
                LpM,
                Eqm,
                Chg
            ),
            xa_air_r3lp_eq_calls(Blks, al_wrap((B + 1)), Nb, LpM, al_car(R), al_cdr(R))
    end.

% local
% -spec xa_air_r3lp_eq_cis(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3lp_eq_cis(Iv, I, N, LpM, Eqm, Chg) ->
    case (I >= N) of
        true -> al_cons(Eqm, Chg);
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Dnm = case (((Op =:= "call") orelse (Op =:= "call.u")) andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_list_len(As) >= 2) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                maps:is_key(al_str(xa_air_v_op_arg1(al_car(As))), LpM) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), Eqm)) of
                true -> xa_air_v_param_name(al_car(Ds));
                false -> nil
            end,
            case ((Dnm =:= nil orelse Dnm =:= []) orelse maps:is_key(Dnm, Eqm)) of
                true -> xa_air_r3lp_eq_cis(Iv, al_wrap((I + 1)), N, LpM, Eqm, Chg);
                false -> xa_air_r3lp_eq_cis(Iv, al_wrap((I + 1)), N, LpM, al_put(Eqm, Dnm, true), true)
            end
    end.

% local
% -spec xa_air_r3lp_eq_fix(any(), integer(), any(), any(), any(), any(), integer()) -> any().
xa_air_r3lp_eq_fix(Blks, Nb, LpM, Ks, Pm, Eqm, Rem) ->
    case (Rem =< 0) of
        true -> Eqm;
        false ->
            R1 = xa_air_r3lp_eq_calls(Blks, 0, Nb, LpM, Eqm, nil),
            R2 = xa_air_r3lp_eq_step(Ks, Pm, al_car(R1), al_cdr(R1)),
            case al_truthy(al_cdr(R2)) of
                true -> xa_air_r3lp_eq_fix(Blks, Nb, LpM, Ks, Pm, al_car(R2), al_wrap((Rem - 1)));
                false -> al_car(R2)
            end
    end.

%% True when every `ret` returns a value in `eqm` and every `tailcall` targets `self-nm` or a callee in `lp-m` with arg 0 in `eqm`.
% local
% -spec xa_air_r3lp_blks_ret0_p(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3lp_blks_ret0_p(Blocks, B, Nb, SelfNm, LpM, Eqm) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            case (Top =:= "ret") of
                true -> As = xa_air_term_args(Tm),
                case ((is_list(As) andalso As =/= []) andalso
                    al_null(al_cdr(As)) andalso
                    (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                    maps:is_key(xa_air_v_op_arg1(al_car(As)), Eqm)) of
                    true -> xa_air_r3lp_blks_ret0_p(Blocks, al_wrap((B + 1)), Nb, SelfNm, LpM, Eqm);
                    false -> nil
                end;
                false -> case ((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) of
                    true -> As_1 = xa_air_term_args(Tm),
                    case ((xa_list_len(As_1) >= 2) andalso
                        (xa_air_v_op_tag(al_car(As_1)) =:= 'imm-sym') andalso
                        al_truthy(begin
                            Cnm = al_str(xa_air_v_op_arg1(al_car(As_1))),
                            ((Cnm =:= SelfNm) orelse maps:is_key(Cnm, LpM))
                        end) andalso
                        (xa_air_v_op_tag(al_nth(1, As_1)) =:= var) andalso
                        maps:is_key(xa_air_v_op_arg1(al_nth(1, As_1)), Eqm)) of
                        true -> xa_air_r3lp_blks_ret0_p(Blocks, al_wrap((B + 1)), Nb, SelfNm, LpM, Eqm);
                        false -> nil
                    end;
                    false -> case ((Top =:= "tailcall.ind") orelse (Top =:= "tailcall.rt")) of
                        true -> nil;
                        false -> xa_air_r3lp_blks_ret0_p(Blocks, al_wrap((B + 1)), Nb, SelfNm, LpM, Eqm)
                    end
                end
            end
    end.

% local
xa_air_r3lp_collect_step(Fns, PtwM, BadM, LpM, Chg) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(LpM, Chg);
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            At = xa_air_fn_attrs(Fn),
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            Ps0 = case (Nb >= 1) of
                true -> xa_air_blk_params(al_at(Blks, 0));
                false -> nil
            end,
            P0nm = case (is_list(Ps0) andalso Ps0 =/= []) of
                true -> xa_air_v_param_name(al_car(Ps0));
                false -> nil
            end,
            VisOk = case (not maps:is_key(Nm, BadM)) of
                true ->
                    case (not al_truthy(xa_air_v_has_attr_p(At, "ffi-export"))) of
                        true ->
                            case maps:is_key(Nm, PtwM) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case xa_air_v_has_attr_p(At, "mod-local") of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            xa_air_v_has_attr_p(At, "closed-world")
                                    end
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Ok0 = case al_truthy(VisOk) of
                true ->
                    case (not maps:is_key(Nm, LpM)) of
                        true ->
                            case (xa_list_len(xa_air_fn_rets(Fn)) =:= 1) of
                                true ->
                                    case (not (P0nm =:= nil orelse P0nm =:= [])) of
                                        true ->
                                            xa_air_r3lp_fn_hdr_safe_p(Fn, Blks, Nb, LpM);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Pm = case al_truthy(Ok0) of
                true -> xa_air_r3lp_scan_blks(Blks, 0, Nb, xa_air_fn_blkidx(Fn), #{});
                false -> nil
            end,
            Eqm = case al_truthy(Ok0) of
                true -> xa_air_r3lp_eq_fix(Blks, Nb, LpM, maps:keys(Pm), Pm, al_put(#{}, P0nm, true), 8);
                false -> nil
            end,
            P0Eds = case al_truthy(Ok0) of
                true -> xa_air_uiv_in_edges(Blks, 0, Nb, al_str(xa_air_blk_name(al_at(Blks, 0))), 0, nil);
                false -> nil
            end,
            B0Ok = case (P0Eds =:= nil orelse P0Eds =:= []) of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    xa_air_r3lp_eds_in_eqm_p(P0Eds, Eqm)
            end,
            Ok = case al_truthy(Ok0) of
                true ->
                    case al_truthy(B0Ok) of
                        true ->
                            xa_air_r3lp_blks_ret0_p(Blks, 0, Nb, Nm, LpM, Eqm);
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_r3lp_collect_step(
                al_cdr(Fns),
                PtwM,
                BadM,
                case al_truthy(Ok) of
                    true -> al_put(LpM, Nm, true);
                    false -> LpM
                end,
                case Chg of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> Ok end
            )
    end.

% local
% -spec xa_air_r3lp_collect(any(), any(), any(), any(), integer()) -> any().
xa_air_r3lp_collect(Fns, PtwM, BadM, LpM, Rem) ->
    case (Rem =< 0) of
        true -> LpM;
        false ->
            R = xa_air_r3lp_collect_step(Fns, PtwM, BadM, LpM, nil),
            case al_truthy(al_cdr(R)) of
                true -> xa_air_r3lp_collect(Fns, PtwM, BadM, al_car(R), al_wrap((Rem - 1)));
                false -> al_car(R)
            end
    end.

% local
xa_air_r3lp_len_fact(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Fs)) andalso (al_str(al_car(al_car(Fs))) =:= "len-is")) of
            true -> al_car(Fs);
            false -> xa_air_r3lp_len_fact(al_cdr(Fs))
        end
    end.

% local
xa_air_r3lp_add_facts(Vs, Fs) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Fs;
        false ->
            V = al_car(Vs),
            Vfs = xa_air_v_param_facts(V),
            Lf = case al_truthy(xa_air_dp_vec_kind_p(Vfs)) of
                true -> xa_air_r3lp_len_fact(Vfs);
                false -> nil
            end,
            xa_air_r3lp_add_facts(
                al_cdr(Vs),
                case (Lf =:= nil orelse Lf =:= []) of
                    true -> Fs;
                    false -> al_put(Fs, xa_air_v_param_name(V), Lf)
                end
            )
    end.

% local
% -spec xa_air_r3lp_init_blks(list(), integer(), integer(), any()) -> any().
xa_air_r3lp_init_blks(Blks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = al_at(Blks, B),
            A1 = xa_air_r3lp_add_facts(xa_air_blk_params(Blk), Acc),
            xa_air_r3lp_init_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                xa_air_r3lp_init_is(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), A1)
            )
    end.

% local
% -spec xa_air_r3lp_init_is(list(), integer(), integer(), any()) -> any().
xa_air_r3lp_init_is(Iv, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Iv, I),
            Ds = xa_air_inst_dsts(Ins),
            Ifs = xa_air_inst_facts(Ins),
            Lf = case al_truthy(xa_air_dp_vec_kind_p(Ifs)) of
                true -> xa_air_r3lp_len_fact(Ifs);
                false -> nil
            end,
            xa_air_r3lp_init_is(
                Iv,
                al_wrap((I + 1)),
                N,
                case ((is_list(Ds) andalso Ds =/= []) andalso
                    al_null(al_cdr(Ds)) andalso
                    (not (Lf =:= nil orelse Lf =:= []))) of
                    true -> al_put(Acc, xa_air_v_param_name(al_car(Ds)), Lf);
                    false -> Acc
                end
            )
    end.

% local
xa_air_r3lp_edge_len(Vs, Lmap, Pn, Cur) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Cur;
        false -> case (al_car(Vs) =:= Pn) of
            true -> xa_air_r3lp_edge_len(al_cdr(Vs), Lmap, Pn, Cur);
            false -> Lf = maps:get(al_car(Vs), Lmap, nil),
            case (Lf =:= nil orelse Lf =:= []) of
                true -> nil;
                false -> case (Cur =:= nil orelse Cur =:= []) of
                    true -> xa_air_r3lp_edge_len(al_cdr(Vs), Lmap, Pn, Lf);
                    false -> case (Cur =:= Lf) of
                        true -> xa_air_r3lp_edge_len(al_cdr(Vs), Lmap, Pn, Cur);
                        false -> nil
                    end
                end
            end
        end
    end.

% local
% -spec xa_air_r3lp_prop_calls(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3lp_prop_calls(Blks, B, Nb, LpM, Lmap, Chg) ->
    case (B >= Nb) of
        true -> al_cons(Lmap, Chg);
        false ->
            R = xa_air_r3lp_prop_cis(
                xa_air_blk_insts(al_at(Blks, B)),
                0,
                al_len(xa_air_blk_insts(al_at(Blks, B))),
                LpM,
                Lmap,
                Chg
            ),
            xa_air_r3lp_prop_calls(Blks, al_wrap((B + 1)), Nb, LpM, al_car(R), al_cdr(R))
    end.

% local
% -spec xa_air_r3lp_prop_cis(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3lp_prop_cis(Iv, I, N, LpM, Lmap, Chg) ->
    case (I >= N) of
        true -> al_cons(Lmap, Chg);
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Dnm = case (((Op =:= "call") orelse (Op =:= "call.u")) andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_list_len(As) >= 2) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                maps:is_key(al_str(xa_air_v_op_arg1(al_car(As))), LpM) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                true -> xa_air_v_param_name(al_car(Ds));
                false -> nil
            end,
            Lf = case ((not (Dnm =:= nil orelse Dnm =:= [])) andalso (not maps:is_key(Dnm, Lmap))) of
                true -> maps:get(xa_air_v_op_arg1(al_nth(1, As)), Lmap, nil);
                false -> nil
            end,
            case (Lf =:= nil orelse Lf =:= []) of
                true -> xa_air_r3lp_prop_cis(Iv, al_wrap((I + 1)), N, LpM, Lmap, Chg);
                false -> xa_air_r3lp_prop_cis(Iv, al_wrap((I + 1)), N, LpM, al_put(Lmap, Dnm, Lf), true)
            end
    end.

% local
xa_air_r3lp_prop_ps(Ks, Pm, Lmap, Chg) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Lmap, Chg);
        false ->
            K = al_car(Ks),
            Vs = maps:get(K, Pm, nil),
            case (maps:is_key(K, Lmap) orelse (Vs =:= bad) orelse (Vs =:= nil orelse Vs =:= [])) of
                true -> xa_air_r3lp_prop_ps(al_cdr(Ks), Pm, Lmap, Chg);
                false ->
                    Lf = xa_air_r3lp_edge_len(Vs, Lmap, K, nil),
                    case (Lf =:= nil orelse Lf =:= []) of
                        true -> xa_air_r3lp_prop_ps(al_cdr(Ks), Pm, Lmap, Chg);
                        false -> xa_air_r3lp_prop_ps(al_cdr(Ks), Pm, al_put(Lmap, K, Lf), true)
                    end
            end
    end.

%% Mark every parameter in `ps` as `'bad` in `pm` so intraprocedural CFG-edge propagation never stamps them.
% local
xa_air_r3lp_mark_ps_bad(Ps, Pm) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Pm;
        false -> xa_air_r3lp_mark_ps_bad(al_cdr(Ps), al_put(Pm, xa_air_v_param_name(al_car(Ps)), bad))
    end.

%% Exclude block-0 entry parameters (which receive caller arguments) and `handler` parameters from phi fact inference.
% local
% -spec xa_air_r3lp_mask_unsafe_pm(list(), integer(), integer(), any()) -> any().
xa_air_r3lp_mask_unsafe_pm(Blks, B, Nb, Pm) ->
    case (B >= Nb) of
        true -> Pm;
        false ->
            Blk = al_at(Blks, B),
            Pm1 = case ((B =:= 0) orelse al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) of
                true -> xa_air_r3lp_mark_ps_bad(xa_air_blk_params(Blk), Pm);
                false -> Pm
            end,
            xa_air_r3lp_mask_unsafe_pm(Blks, al_wrap((B + 1)), Nb, Pm1)
    end.

%% Bounded fixpoint loop propagating `(len-is K)` / `(kind K)` across `lp-m` call sites and non-entry CFG phis.
% local
% -spec xa_air_r3lp_fix_loop(any(), integer(), any(), any(), any(), any(), integer()) -> any().
xa_air_r3lp_fix_loop(Blks, Nb, LpM, Pm, Ks, Lmap, Rem) ->
    case (Rem =< 0) of
        true -> Lmap;
        false ->
            R1 = xa_air_r3lp_prop_calls(Blks, 0, Nb, LpM, Lmap, nil),
            R2 = xa_air_r3lp_prop_ps(Ks, Pm, al_car(R1), al_cdr(R1)),
            case al_truthy(al_cdr(R2)) of
                true -> xa_air_r3lp_fix_loop(Blks, Nb, LpM, Pm, Ks, al_car(R2), al_wrap((Rem - 1)));
                false -> al_car(R2)
            end
    end.

%% Run bounded intraprocedural fact fixpoint after masking entry and handler parameters in `pm`.
% local
% -spec xa_air_r3lp_fix(any(), integer(), any(), any(), any(), any(), integer()) -> any().
xa_air_r3lp_fix(Blks, Nb, LpM, Pm, Ks, Lmap, Rem) ->
    xa_air_r3lp_fix_loop(Blks, Nb, LpM, xa_air_r3lp_mask_unsafe_pm(Blks, 0, Nb, Pm), Ks, Lmap, Rem).

% local
xa_air_r3lp_rw_ps(Ps, Lmap, Acc, Chg) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(lists:reverse(Acc), Chg);
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            Lf = maps:get(Pn, Lmap, nil),
            case ((Lf =:= nil orelse Lf =:= []) orelse
                (not al_null(xa_air_r3lp_len_fact(xa_air_v_param_facts(P))))) of
                true -> xa_air_r3lp_rw_ps(al_cdr(Ps), Lmap, al_cons(P, Acc), Chg);
                false ->
                    xa_air_r3lp_rw_ps(
                        al_cdr(Ps),
                        Lmap,
                        al_cons([Pn, xa_air_v_param_type(P), al_cons(Lf, xa_air_v_param_facts(P))], Acc),
                        true
                    )
            end
    end.

% local
% -spec xa_air_r3lp_rw_is(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3lp_rw_is(Iv, I, N, Lmap, Acc, Chg) ->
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
            Ds = xa_air_inst_dsts(Ins),
            IsLl = ((Op =:= "l.load") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_list_len(As) =:= 3) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, As)) =:= 3)),
            Llf = case al_truthy(IsLl) of
                true -> maps:get(xa_air_v_op_arg1(al_nth(1, As)), Lmap, nil);
                false -> nil
            end,
            Llk = case ((is_list(Llf) andalso Llf =/= []) andalso
                al_pairp(al_cdr(Llf)) andalso
                al_truthy(xa_air_s3_fixnum_p(al_car(al_cdr(Llf))))) of
                true -> al_car(al_cdr(Llf));
                false -> nil
            end,
            case (not (Llk =:= nil orelse Llk =:= [])) of
                true ->
                    xa_air_r3lp_rw_is(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Lmap,
                        al_cons(xa_air_mk_inst(Ds, "l.add", [['imm-i', Llk], ['imm-i', 0]], nil, xa_air_inst_src(Ins), nil), Acc),
                        true
                    );
                false ->
                    Dnm = case ((is_list(Ds) andalso Ds =/= []) andalso
                        al_null(al_cdr(Ds)) andalso
                        al_null(xa_air_r3lp_len_fact(xa_air_inst_facts(Ins)))) of
                        true -> xa_air_v_param_name(al_car(Ds));
                        false -> nil
                    end,
                    Lf = case (Dnm =:= nil orelse Dnm =:= []) of
                        true -> nil;
                        false -> maps:get(Dnm, Lmap, nil)
                    end,
                    case (Lf =:= nil orelse Lf =:= []) of
                        true -> xa_air_r3lp_rw_is(Iv, al_wrap((I + 1)), N, Lmap, al_cons(Ins, Acc), Chg);
                        false ->
                            xa_air_r3lp_rw_is(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                Lmap,
                                al_cons(xa_air_mk_inst(
                                    Ds,
                                    xa_air_inst_op(Ins),
                                    As,
                                    al_cons(Lf, xa_air_inst_facts(Ins)),
                                    xa_air_inst_src(Ins),
                                    xa_air_inst_attrs(Ins)
                                ), Acc),
                                true
                            )
                    end
            end
    end.

% local
xa_air_r3lp_rw_fn(Fn, LpM) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            L0 = xa_air_r3lp_init_blks(Blks, 0, Nb, #{}),
            case ((al_len(L0) =:= 0) orelse (not al_truthy(xa_air_r3lp_fn_hdr_safe_p(Fn, Blks, Nb, LpM)))) of
                true -> Fn;
                false ->
                    Pm = xa_air_r3lp_scan_blks(Blks, 0, Nb, xa_air_fn_blkidx(Fn), #{}),
                    L1 = xa_air_r3lp_fix(Blks, Nb, LpM, Pm, maps:keys(Pm), L0, 8),
                    R = xa_air_r3lp_rw_blks(Blks, 0, Nb, L1, nil, nil),
                    case al_truthy(al_cdr(R)) of
                        true -> xa_air_opt_l_fn_post_ro(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, al_car(R))), nil);
                        false -> Fn
                    end
            end
    end.

% local
% -spec xa_air_r3lp_rw_blks(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3lp_rw_blks(Blks, B, Nb, Lmap, Acc, Chg) ->
    case (B >= Nb) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), Chg);
        false ->
            Blk = al_at(Blks, B),
            Rp = case (B =:= 0) of
                true -> [xa_air_blk_params(Blk)];
                false -> xa_air_r3lp_rw_ps(xa_air_blk_params(Blk), Lmap, nil, nil)
            end,
            Ri = xa_air_r3lp_rw_is(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), Lmap, nil, nil),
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
            xa_air_r3lp_rw_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Lmap,
                al_cons(Nbk, Acc),
                case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> C1 end
            )
    end.

% local
xa_air_r3lp_mark_syms(Ops, BadM) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> BadM;
        false ->
            O = al_car(Ops),
            Tg = xa_air_v_op_tag(O),
            case (Tg =:= 'imm-sym') of
                true -> xa_air_r3lp_mark_syms(al_cdr(Ops), al_put(BadM, al_str(xa_air_v_op_arg1(O)), true));
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_r3lp_mark_syms(xa_append_fast(al_nth(2, O), al_cdr(Ops)), BadM);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_r3lp_mark_syms(al_cons(al_nth(2, O), al_cdr(Ops)), BadM);
                        false -> xa_air_r3lp_mark_syms(al_cdr(Ops), BadM)
                    end
                end
            end
    end.

% local
xa_air_r3lp_call_len_add(Cnm, As, SelfNm, P0nm, Vt, CsM) ->
    case ((As =:= nil orelse As =:= []) orelse (not (xa_air_v_op_tag(al_car(As)) =:= var))) of
        true -> al_put(CsM, Cnm, bad);
        false ->
            Anm = xa_air_v_op_arg1(al_car(As)),
            case ((Cnm =:= SelfNm) andalso (Anm =:= P0nm)) of
                true -> CsM;
                false ->
                    Lf = xa_air_r3lp_len_fact(xa_air_v_val_facts(Anm, Vt)),
                    Cur = maps:get(Cnm, CsM, nil),
                    case (Lf =:= nil orelse Lf =:= []) of
                        true -> al_put(CsM, Cnm, bad);
                        false -> case (Cur =:= bad) of
                            true -> CsM;
                            false -> case (Cur =:= nil orelse Cur =:= []) of
                                true -> al_put(CsM, Cnm, Lf);
                                false -> case (Cur =:= Lf) of
                                    true -> CsM;
                                    false -> al_put(CsM, Cnm, bad)
                                end
                            end
                        end
                    end
            end
    end.

% local
% -spec xa_air_r3lp_scan_c_is(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r3lp_scan_c_is(Iv, I, N, SelfNm, P0nm, Vt, CsM, BadM) ->
    case (I >= N) of
        true -> al_cons(CsM, BadM);
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            IsC = (((Op =:= "call") orelse (Op =:= "call.u")) andalso
                (is_list(As) andalso As =/= []) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym')),
            Cs1 = case al_truthy(IsC) of
                true -> xa_air_r3lp_call_len_add(al_str(xa_air_v_op_arg1(al_car(As))), al_cdr(As), SelfNm, P0nm, Vt, CsM);
                false -> CsM
            end,
            Bm1 = xa_air_r3lp_mark_syms(
                case al_truthy(IsC) of
                    true -> al_cdr(As);
                    false -> As
                end,
                BadM
            ),
            xa_air_r3lp_scan_c_is(Iv, al_wrap((I + 1)), N, SelfNm, P0nm, Vt, Cs1, Bm1)
    end.

% local
% -spec xa_air_r3lp_scan_c_blks(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r3lp_scan_c_blks(Blks, B, Nb, SelfNm, P0nm, Vt, CsM, BadM) ->
    case (B >= Nb) of
        true -> al_cons(CsM, BadM);
        false ->
            Blk = al_at(Blks, B),
            R = xa_air_r3lp_scan_c_is(
                xa_air_blk_insts(Blk),
                0,
                al_len(xa_air_blk_insts(Blk)),
                SelfNm,
                P0nm,
                Vt,
                CsM,
                BadM
            ),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            IsTc = (((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) andalso
                (is_list(Tas) andalso Tas =/= []) andalso
                (xa_air_v_op_tag(al_car(Tas)) =:= 'imm-sym')),
            Cs1 = case al_truthy(IsTc) of
                true ->
                    xa_air_r3lp_call_len_add(
                        al_str(xa_air_v_op_arg1(al_car(Tas))),
                        al_cdr(Tas),
                        SelfNm,
                        P0nm,
                        Vt,
                        al_car(R)
                    );
                false -> al_car(R)
            end,
            Bm1 = xa_air_r3lp_mark_syms(
                case al_truthy(IsTc) of
                    true -> al_cdr(Tas);
                    false -> Tas
                end,
                al_cdr(R)
            ),
            xa_air_r3lp_scan_c_blks(Blks, al_wrap((B + 1)), Nb, SelfNm, P0nm, Vt, Cs1, Bm1)
    end.

% local
xa_air_r3lp_scan_c_fns(Fns, CsM, BadM) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(CsM, BadM);
        false ->
            Fn = al_car(Fns),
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
            R = xa_air_r3lp_scan_c_blks(Blks, 0, Nb, xa_air_fn_name(Fn), P0nm, xa_air_fn_valtbl(Fn), CsM, BadM),
            xa_air_r3lp_scan_c_fns(al_cdr(Fns), al_car(R), al_cdr(R))
    end.

%% Verify every internal back-edge targeting `b0` passes a value proven equivalent in length to `p0nm` (in `eqm`).
% local
% -spec xa_air_r3lp_b0_in_ok_p(any(), list(), integer(), any(), any(), any(), any()) -> any().
xa_air_r3lp_b0_in_ok_p(Fn, Blks, Nb, Bi, B0nm, P0nm, LpM) ->
    Eds = xa_air_uiv_in_edges(Blks, 0, Nb, B0nm, 0, nil),
    case (Eds =:= nil orelse Eds =:= []) of
        true -> true;
        false -> case (not al_truthy(xa_air_r3lp_fn_hdr_safe_p(Fn, Blks, Nb, LpM))) of
            true -> nil;
            false -> Pm = xa_air_r3lp_scan_blks(Blks, 0, Nb, Bi, #{}),
            Eqm = xa_air_r3lp_eq_fix(Blks, Nb, LpM, maps:keys(Pm), Pm, al_put(#{}, P0nm, true), 8),
            xa_air_r3lp_eds_in_eqm_p(Eds, Eqm)
        end
    end.

% local
xa_air_r3lp_eds_in_eqm_p(Eds, Eqm) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true -> true;
        false ->
            O = al_cdr(al_car(Eds)),
            case ((xa_air_v_op_tag(O) =:= var) andalso maps:is_key(xa_air_v_op_arg1(O), Eqm)) of
                true -> xa_air_r3lp_eds_in_eqm_p(al_cdr(Eds), Eqm);
                false -> nil
            end
    end.

% local
xa_air_r3lp_add_p0_fns(Fns, PtwM, CsM, BadM, LpM, Acc, Chg) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> lists:reverse(Acc);
    false -> nil
end, Chg);
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            At = xa_air_fn_attrs(Fn),
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            Lf = maps:get(Nm, CsM, nil),
            Ps0 = case (Nb >= 1) of
                true -> xa_air_blk_params(al_at(Blks, 0));
                false -> nil
            end,
            Ok = case (not (Lf =:= nil orelse Lf =:= [])) of
                true ->
                    case (not (Lf =:= bad)) of
                        true ->
                            case (not maps:is_key(Nm, BadM)) of
                                true ->
                                    case (maps:is_key(Nm, PtwM) orelse
                                        al_truthy(xa_air_v_has_attr_p(At, "mod-local")) orelse
                                        al_truthy(xa_air_v_has_attr_p(At, "closed-world"))) of
                                        true ->
                                            case al_truthy(xa_air_opt_loop_enabled_p(Fn)) of
                                                true ->
                                                    case (is_list(Ps0) andalso Ps0 =/= []) of
                                                        true ->
                                                            case (not al_truthy(xa_air_v_has_attr_p(At, "entry"))) of
                                                                true ->
                                                                    case (not al_truthy(xa_air_v_has_attr_p(At, "ffi-export"))) of
                                                                        true ->
                                                                            case (not al_truthy(xa_air_v_has_attr_p(At, "wproof-body"))) of
                                                                                true ->
                                                                                    case al_truthy(xa_air_dp_vec_kind_p(xa_air_v_param_facts(al_car(Ps0)))) of
                                                                                        true ->
                                                                                            case al_null(xa_air_r3lp_len_fact(xa_air_v_param_facts(al_car(Ps0)))) of
                                                                                                true ->
                                                                                                    xa_air_r3lp_b0_in_ok_p(
                                                                                                        Fn,
                                                                                                        Blks,
                                                                                                        Nb,
                                                                                                        xa_air_fn_blkidx(Fn),
                                                                                                        al_str(xa_air_blk_name(al_at(Blks, 0))),
                                                                                                        xa_air_v_param_name(al_car(Ps0)),
                                                                                                        LpM
                                                                                                    );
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
            case (not al_truthy(Ok)) of
                true -> xa_air_r3lp_add_p0_fns(al_cdr(Fns), PtwM, CsM, BadM, LpM, al_cons(Fn, Acc), Chg);
                false ->
                    B0 = al_at(Blks, 0),
                    P0 = al_car(Ps0),
                    Np0 = [xa_air_v_param_name(P0), xa_air_v_param_type(P0), al_cons(Lf, xa_air_v_param_facts(P0))],
                    Nps0 = al_cons(Np0, al_cdr(Ps0)),
                    Nb0 = xa_air_mk_blk(
                        0,
                        xa_air_blk_name(B0),
                        Nps0,
                        xa_air_blk_insts(B0),
                        xa_air_blk_term(B0),
                        xa_air_blk_attrs(B0)
                    ),
                    Nblks = xa_air_r2_apply_edits(Blks, 0, Nb, al_put(#{}, 0, Nb0), nil),
                    Fn1 = xa_air_mk_fn(
                        Nm,
                        Nps0,
                        xa_air_fn_rets(Fn),
                        xa_air_fn_effects(Fn),
                        xa_air_fn_caps(Fn),
                        Nblks,
                        xa_air_fn_valtbl(Fn),
                        xa_air_fn_valord(Fn),
                        xa_air_fn_blkidx(Fn),
                        At
                    ),
                    Nfn = xa_air_opt_l_fn_post_ro(xa_air_opt_rebuild_fn(Fn1, Nblks), nil),
                    xa_air_r3lp_add_p0_fns(al_cdr(Fns), PtwM, CsM, BadM, LpM, al_cons(Nfn, Acc), true)
            end
    end.

% local
% -spec xa_air_r3lp_rounds(any(), any(), any(), any(), integer()) -> any().
xa_air_r3lp_rounds(Fns, PtwM, LpM, Dref, Rem) ->
    case (Rem =< 0) of
        true -> Fns;
        false ->
            Sc = xa_air_r3lp_scan_c_fns(Fns, #{}, Dref),
            R1 = xa_air_r3lp_add_p0_fns(Fns, PtwM, al_car(Sc), al_cdr(Sc), LpM, nil, nil),
            F1 = case al_truthy(al_cdr(R1)) of
                true -> al_car(R1);
                false -> Fns
            end,
            R2 = case (al_len(LpM) =:= 0) of
                true -> [F1];
                false -> xa_air_r3lp_map_fns(F1, LpM, nil, nil)
            end,
            case ((not al_truthy(al_cdr(R1))) andalso (not al_truthy(al_cdr(R2)))) of
                true -> F1;
                false ->
                    xa_air_r3lp_rounds(
                        case al_truthy(al_cdr(R2)) of
                            true -> al_car(R2);
                            false -> F1
                        end,
                        PtwM,
                        LpM,
                        Dref,
                        al_wrap((Rem - 1))
                    )
            end
    end.

xa_air_opt_r3_prop_len_ret_fns_data(Fns, ModData) ->
    Dref = case (ModData =:= nil orelse ModData =:= []) of
        true -> #{};
        false -> xa_air_ipa2_scan_data(ModData, #{})
    end,
    PtwM = xa_air_r3_ptw_twins_map(Fns),
    Bad0 = al_cdr(xa_air_r3lp_scan_c_fns(Fns, #{}, Dref)),
    xa_air_r3lp_rounds(Fns, PtwM, xa_air_r3lp_collect(Fns, PtwM, Bad0, #{}, 6), Dref, 6).

xa_air_opt_r3_prop_len_ret_fns(Fns) ->
    xa_air_opt_r3_prop_len_ret_fns_data(Fns, nil).

% local
xa_air_r3lp_map_fns(Fns, LpM, Acc, Chg) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> lists:reverse(Acc);
    false -> nil
end, Chg);
        false ->
            F0 = al_car(Fns),
            F1 = xa_air_r3lp_rw_fn(F0, LpM),
            xa_air_r3lp_map_fns(
                al_cdr(Fns),
                LpM,
                al_cons(F1, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (F1 =:= F0)) end
            )
    end.

%% R3-W5C: Intra-block & dominating redundant `l.storex` elimination: when `(l.storex (type i32) base idx 4 off v)`
%% stores back the exact `i32` value already loaded from `(base, idx, 4, off)` with zero intervening aliasing writes,
%% drop the no-op store (e.g. `Bounce` `x`-only bounce storing unchanged `yv` back to `b[idx+3]`).
%% Uses injective length-prefixed keys `(len(base):base:len(idx):idx:off)` and stores `(list base idx off dnm)`.
% local
% -spec xa_air_r3ds_key(any(), any(), integer()) -> any().
xa_air_r3ds_key(Base, Idx, Off) ->
    (al_str(al_len(Base)) ++ ":" ++ Base ++ ":" ++ al_str(al_len(Idx)) ++ ":" ++ Idx ++ ":" ++ al_str(Off)).

%% Retain ONLY entries with the EXACT same SSA `base` AND EXACT same SSA `idx` AND disjoint offset (`|e.off - off| >= 4`);
%% ALL entries with any different SSA base, any different SSA index, or overlapping offset are conservatively dropped!
% local
% -spec xa_air_r3ds_kill_base(any(), any(), any(), integer(), any()) -> any().
xa_air_r3ds_kill_base(Lm, Base, Idx, Off, SameIdxP) ->
    case (not al_truthy(SameIdxP)) of
        true -> #{};
        false -> xa_air_r3ds_kill_k(maps:keys(Lm), Lm, Base, Idx, Off, #{})
    end.

% local
% -spec xa_air_r3ds_kill_k(any(), any(), any(), any(), integer(), any()) -> any().
xa_air_r3ds_kill_k(Ks, Lm, Base, Idx, Off, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            E = maps:get(K, Lm, nil),
            Keep = ((al_nth(0, E) =:= Base) andalso
                (al_nth(1, E) =:= Idx) andalso
                ((al_wrap((al_nth(2, E) - Off)) >= 4) orelse (al_wrap((Off - al_nth(2, E))) >= 4))),
            xa_air_r3ds_kill_k(
                al_cdr(Ks),
                Lm,
                Base,
                Idx,
                Off,
                case al_truthy(Keep) of
                    true -> al_put(Acc, K, E);
                    false -> Acc
                end
            )
    end.

% local
xa_air_r3ds_pure_op_p(Op) ->
    ((Op =:= "l.load") orelse
        (Op =:= "l.loadx") orelse
        (Op =:= "l.val.bits") orelse
        (Op =:= "l.fix.word") orelse
        (Op =:= "l.add") orelse
        (Op =:= "l.sub") orelse
        (Op =:= "l.mul") orelse
        (Op =:= "l.sar") orelse
        (Op =:= "l.shl") orelse
        (Op =:= "l.sext") orelse
        (Op =:= "l.zext") orelse
        (Op =:= "l.trunc") orelse
        (Op =:= "l.and") orelse
        (Op =:= "l.or") orelse
        (Op =:= "l.xor") orelse
        (Op =:= "l.eq") orelse
        (Op =:= "l.ne") orelse
        (Op =:= "l.lt") orelse
        (Op =:= "l.le") orelse
        (Op =:= "l.gt") orelse
        (Op =:= "l.ge") orelse
        (Op =:= "l.ult") orelse
        (Op =:= "l.ule") orelse
        (Op =:= "l.ugt") orelse
        (Op =:= "l.uge") orelse
        (Op =:= "l.select") orelse
        (Op =:= "h.const")).

% local
% -spec xa_air_r3ds_scan_is(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r3ds_scan_is(Iv, I, N, Lm, SxM, TrM, Acc, Chg) ->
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
            Ds = xa_air_inst_dsts(Ins),
            Dnm = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_param_name(al_car(Ds));
                false -> nil
            end,
            case ((Op =:= "l.loadx") andalso
                (not (Dnm =:= nil orelse Dnm =:= [])) andalso
                (xa_list_len(As) =:= 5) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(3, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(3, As)) =:= 4) andalso
                (xa_air_v_op_tag(al_nth(4, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(4, As))))) of
                true -> B = xa_air_v_op_arg1(al_nth(1, As)),
                Idx = xa_air_v_op_arg1(al_nth(2, As)),
                Off = xa_air_v_op_arg1(al_nth(4, As)),
                K = xa_air_r3ds_key(B, Idx, Off),
                xa_air_r3ds_scan_is(
                    Iv,
                    al_wrap((I + 1)),
                    N,
                    al_put(Lm, K, [B, Idx, Off, Dnm]),
                    SxM,
                    TrM,
                    al_cons(Ins, Acc),
                    Chg
                );
                false -> case ((Op =:= "l.sext") andalso
                    (not (Dnm =:= nil orelse Dnm =:= [])) andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                    true -> xa_air_r3ds_scan_is(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Lm,
                        al_put(SxM, Dnm, xa_air_v_op_arg1(al_nth(1, As))),
                        TrM,
                        al_cons(Ins, Acc),
                        Chg
                    );
                    false -> case ((Op =:= "l.trunc") andalso
                        (not (Dnm =:= nil orelse Dnm =:= [])) andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                        (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                        true -> Src = xa_air_v_op_arg1(al_nth(1, As)),
                        Orig = maps:get(Src, SxM, nil),
                        xa_air_r3ds_scan_is(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            Lm,
                            SxM,
                            case (Orig =:= nil orelse Orig =:= []) of
                                true -> TrM;
                                false -> al_put(TrM, Dnm, Orig)
                            end,
                            al_cons(Ins, Acc),
                            Chg
                        );
                        false -> case ((Op =:= "l.storex") andalso
                            (xa_list_len(As) =:= 6) andalso
                            al_null(xa_air_inst_attrs(Ins)) andalso
                            al_null(xa_air_inst_facts(Ins)) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                            (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                            (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                            (xa_air_v_op_tag(al_nth(3, As)) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(al_nth(3, As)) =:= 4) andalso
                            (xa_air_v_op_tag(al_nth(4, As)) =:= 'imm-i') andalso
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(4, As)))) andalso
                            (xa_air_v_op_tag(al_nth(5, As)) =:= var)) of
                            true -> B_1 = xa_air_v_op_arg1(al_nth(1, As)),
                            Idx_1 = xa_air_v_op_arg1(al_nth(2, As)),
                            Off_1 = xa_air_v_op_arg1(al_nth(4, As)),
                            V = xa_air_v_op_arg1(al_nth(5, As)),
                            Orig_1 = begin
                                T0 = maps:get(V, TrM, nil),
                                case (T0 =:= nil orelse T0 =:= []) of
                                    true -> V;
                                    false -> T0
                                end
                            end,
                            E = maps:get(xa_air_r3ds_key(B_1, Idx_1, Off_1), Lm, nil),
                            case ((not (E =:= nil orelse E =:= [])) andalso (al_nth(3, E) =:= Orig_1)) of
                                true -> xa_air_r3ds_scan_is(Iv, al_wrap((I + 1)), N, Lm, SxM, TrM, Acc, true);
                                false ->
                                    xa_air_r3ds_scan_is(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        xa_air_r3ds_kill_base(Lm, B_1, Idx_1, Off_1, true),
                                        SxM,
                                        TrM,
                                        al_cons(Ins, Acc),
                                        Chg
                                    )
                            end;
                            false -> case al_truthy(xa_air_r3ds_pure_op_p(Op)) of
                                true -> xa_air_r3ds_scan_is(Iv, al_wrap((I + 1)), N, Lm, SxM, TrM, al_cons(Ins, Acc), Chg);
                                false -> xa_air_r3ds_scan_is(Iv, al_wrap((I + 1)), N, #{}, SxM, TrM, al_cons(Ins, Acc), Chg)
                            end
                        end
                    end
                end
            end
    end.

% local
% -spec xa_air_r3ds_dom_chain(integer(), any(), any(), integer(), any()) -> any().
xa_air_r3ds_dom_chain(B, Idom, PredCnt, Rem, Acc) ->
    P = maps:get(B, Idom, nil),
    case ((Rem =< 0) orelse (P =:= nil orelse P =:= []) orelse (P < 0) orelse (P =:= B)) of
        true -> Acc;
        false ->
            A1 = al_cons(P, Acc),
            case (maps:get(P, PredCnt, nil) =:= 1) of
                true -> xa_air_r3ds_dom_chain(P, Idom, PredCnt, al_wrap((Rem - 1)), A1);
                false -> A1
            end
    end.

% local
% -spec xa_air_r3ds_dom_fold(any(), list(), any(), any(), any()) -> any().
xa_air_r3ds_dom_fold(Ps, Blks, Lm, SxM, TrM) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [Lm, SxM, TrM];
        false ->
            Piv = xa_air_blk_insts(al_at(Blks, al_car(Ps))),
            St = xa_air_r3ds_collect_blk(Piv, 0, al_len(Piv), Lm, SxM, TrM),
            xa_air_r3ds_dom_fold(al_cdr(Ps), Blks, al_nth(0, St), al_nth(1, St), al_nth(2, St))
    end.

% local
% -spec xa_air_r3ds_dom_in(list(), integer(), any(), any()) -> any().
xa_air_r3ds_dom_in(Blks, B, Idom, PredCnt) ->
    xa_air_r3ds_dom_fold(xa_air_r3ds_dom_chain(B, Idom, PredCnt, 4, nil), Blks, #{}, #{}, #{}).

% local
% -spec xa_air_r3ds_collect_blk(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3ds_collect_blk(Iv, I, N, Lm, SxM, TrM) ->
    case (I >= N) of
        true -> [Lm, SxM, TrM];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Dnm = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_param_name(al_car(Ds));
                false -> nil
            end,
            case ((Op =:= "l.loadx") andalso
                (not (Dnm =:= nil orelse Dnm =:= [])) andalso
                (xa_list_len(As) =:= 5) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(3, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(3, As)) =:= 4) andalso
                (xa_air_v_op_tag(al_nth(4, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(4, As))))) of
                true -> B = xa_air_v_op_arg1(al_nth(1, As)),
                Idx = xa_air_v_op_arg1(al_nth(2, As)),
                Off = xa_air_v_op_arg1(al_nth(4, As)),
                K = xa_air_r3ds_key(B, Idx, Off),
                xa_air_r3ds_collect_blk(Iv, al_wrap((I + 1)), N, al_put(Lm, K, [B, Idx, Off, Dnm]), SxM, TrM);
                false -> case ((Op =:= "l.sext") andalso
                    (not (Dnm =:= nil orelse Dnm =:= [])) andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                    true -> xa_air_r3ds_collect_blk(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Lm,
                        al_put(SxM, Dnm, xa_air_v_op_arg1(al_nth(1, As))),
                        TrM
                    );
                    false -> case al_truthy(xa_air_r3ds_pure_op_p(Op)) of
                        true -> xa_air_r3ds_collect_blk(Iv, al_wrap((I + 1)), N, Lm, SxM, TrM);
                        false -> xa_air_r3ds_collect_blk(Iv, al_wrap((I + 1)), N, #{}, SxM, TrM)
                    end
                end
            end
    end.

% local
% -spec xa_air_r3ds_blks(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r3ds_blks(Blks, B, Nb, Idom, PredCnt, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blks
end, Chg);
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            St = case ((B > 0) andalso (maps:get(B, PredCnt, nil) =:= 1)) of
                true -> xa_air_r3ds_dom_in(Blks, B, Idom, PredCnt);
                false -> [#{}, #{}, #{}]
            end,
            R = xa_air_r3ds_scan_is(Iv, 0, al_len(Iv), al_nth(0, St), al_nth(1, St), al_nth(2, St), nil, nil),
            Nbk = case al_truthy(al_cdr(R)) of
                true ->
                    xa_air_mk_blk(
                        B,
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        al_car(R),
                        xa_air_blk_term(Blk),
                        xa_air_blk_attrs(Blk)
                    );
                false -> Blk
            end,
            xa_air_r3ds_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Idom,
                PredCnt,
                al_cons(Nbk, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(R) end
            )
    end.

xa_air_opt_r3_dead_storex_fn(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        (Nb < 2) orelse
        (Nb > 128) orelse
        al_truthy(xa_air_opt_has_handler_p(Blks, 0, Nb))) of
        true -> Fn;
        false ->
            Bi = xa_air_fn_blkidx(Fn),
            Pc = xa_air_opt_l_dp_pred_counts(Blks, 0, Nb, Bi, #{}),
            Idom = al_nth(2, xa_air_opt_blks_pri(Blks, Bi)),
            R = xa_air_r3ds_blks(Blks, 0, Nb, Idom, Pc, nil, nil),
            case al_truthy(al_cdr(R)) of
                true -> xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, al_car(R)));
                false -> Fn
            end
    end.

%% R3-W5D: Dominator-tree exact `i32`-range closure (`[-2^31, 2^31-1]`): folds `l.ge x -2^31`, `l.le x 2^31-1`,
%% `l.lt x -2^31`, `l.gt x 2^31-1` for sign-extended `i32`/`i16`/`i8`, zero-extended `i16`/`i8`/`b1`, `l.sar`,
%% bitwise `l.and`/`l.or`/`l.xor` of `i32` operands, and `l.select` of `i32` operands (eliminates ~180 overflow checks in Richards!).
% local
xa_air_r3ic_op_ok_p(Op, I32m) ->
    T0 = xa_air_v_op_tag(Op),
    case (T0 =:= var) of
        true -> maps:is_key(xa_air_v_op_arg1(Op), I32m);
        false -> case (T0 =:= 'imm-i') of
            true -> K = xa_air_v_op_arg1(Op),
            case al_truthy(xa_air_s3_fixnum_p(K)) of
                true ->
                    ((K >= -2147483648) andalso (K =< 2147483647));
                false -> nil
            end;
            false -> nil
        end
    end.

% local
xa_air_r3ic_dst_ok_p(Op, As, Vt, I32m) ->
    case ((Op =:= "l.sext") andalso
        (xa_list_len(As) =:= 2) andalso
        (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
        true -> St = al_str(xa_air_v_val_type(xa_air_v_op_arg1(al_nth(1, As)), Vt)),
        ((St =:= "i32") orelse (St =:= "i16") orelse (St =:= "i8"));
        false -> case ((Op =:= "l.zext") andalso
            (xa_list_len(As) =:= 2) andalso
            (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
            true -> St_1 = al_str(xa_air_v_val_type(xa_air_v_op_arg1(al_nth(1, As)), Vt)),
            ((St_1 =:= "i16") orelse (St_1 =:= "i8") orelse (St_1 =:= "b1"));
            false -> case ((Op =:= "l.sar") andalso
                (xa_list_len(As) =:= 2) andalso
                al_truthy(xa_air_r3ic_op_ok_p(al_nth(0, As), I32m)) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) >= 0) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =< 63)) of
                true -> true;
                false -> case (((Op =:= "l.or") orelse (Op =:= "l.and") orelse (Op =:= "l.xor")) andalso
                    (xa_list_len(As) =:= 2)) of
                    true -> case al_truthy(xa_air_r3ic_op_ok_p(al_nth(0, As), I32m)) of
                        true ->
                            xa_air_r3ic_op_ok_p(al_nth(1, As), I32m);
                        false -> nil
                    end;
                    false -> case ((Op =:= "l.select") andalso (xa_list_len(As) =:= 3)) of
                        true -> case al_truthy(xa_air_r3ic_op_ok_p(al_nth(1, As), I32m)) of
                            true ->
                                xa_air_r3ic_op_ok_p(al_nth(2, As), I32m);
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

% local
xa_air_r3ic_fold_cmp(Op, As, I32m) ->
    case ((xa_list_len(As) =:= 2) andalso
        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
        maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), I32m) andalso
        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
        true ->
            K = xa_air_v_op_arg1(al_nth(1, As)),
            case ((Op =:= "l.ge") andalso (K =< -2147483648)) of
                true -> 1;
                false -> case ((Op =:= "l.le") andalso (K >= 2147483647)) of
                    true -> 1;
                    false -> case ((Op =:= "l.lt") andalso (K =< -2147483648)) of
                        true -> 0;
                        false -> case ((Op =:= "l.gt") andalso (K >= 2147483647)) of
                            true -> 0;
                            false -> -1
                        end
                    end
                end
            end;
        false -> -1
    end.

% local
% -spec xa_air_r3ic_insts(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r3ic_insts(Iv, I, N, I32m, Vt, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Iv
                end,
                Chg,
                I32m
            ];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Dnm = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_param_name(al_car(Ds));
                false -> nil
            end,
            I32m1 = case ((not (Dnm =:= nil orelse Dnm =:= [])) andalso
                al_truthy(xa_air_r3ic_dst_ok_p(Op, As, Vt, I32m))) of
                true -> al_put(I32m, Dnm, true);
                false -> I32m
            end,
            Fv = case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                al_null(xa_air_inst_facts(Ins))) of
                true -> xa_air_r3ic_fold_cmp(Op, As, I32m1);
                false -> -1
            end,
            case (Fv >= 0) of
                true ->
                    Ni = xa_air_mk_inst(
                        Ds,
                        "l.eq",
                        [
                            ['imm-i', 0],
                            [
                                'imm-i',
                                case (Fv =:= 1) of
                                    true -> 0;
                                    false -> 1
                                end
                            ]
                        ],
                        nil,
                        xa_air_inst_src(Ins),
                        nil
                    ),
                    xa_air_r3ic_insts(Iv, al_wrap((I + 1)), N, I32m1, Vt, al_cons(Ni, Acc), true);
                false -> xa_air_r3ic_insts(Iv, al_wrap((I + 1)), N, I32m1, Vt, al_cons(Ins, Acc), Chg)
            end
    end.

% local
% -spec xa_air_r3ic_build_kids(integer(), integer(), any(), any()) -> any().
xa_air_r3ic_build_kids(B, Nb, Idom, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            P = maps:get(B, Idom, nil),
            xa_air_r3ic_build_kids(
                al_wrap((B + 1)),
                Nb,
                Idom,
                case ((not (P =:= nil orelse P =:= [])) andalso (not (P =:= B))) of
                    true -> al_put(Acc, P, al_cons(B, maps:get(P, Acc, nil)));
                    false -> Acc
                end
            )
    end.

% local
xa_air_r3ic_push(Ks, I32m, Wl) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Wl;
        false -> xa_air_r3ic_push(al_cdr(Ks), I32m, al_cons(al_cons(al_car(Ks), I32m), Wl))
    end.

% local
% -spec xa_air_r3ic_dfs(any(), list(), any(), any(), any(), any()) -> any().
xa_air_r3ic_dfs(Wl, Blks, Kids, Vt, Edits, Chg) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> al_cons(Edits, Chg);
        false ->
            E = al_car(Wl),
            B = al_car(E),
            I32m0 = al_cdr(E),
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_r3ic_insts(Iv, 0, al_len(Iv), I32m0, Vt, nil, nil),
            Chg1 = case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(1, R) end,
            Ed1 = case al_truthy(al_nth(1, R)) of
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
            xa_air_r3ic_dfs(
                xa_air_r3ic_push(maps:get(B, Kids, nil), al_nth(2, R), al_cdr(Wl)),
                Blks,
                Kids,
                Vt,
                Ed1,
                Chg1
            )
    end.

xa_air_opt_r3_fold_i32_cmp_fn(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    At = xa_air_fn_attrs(Fn),
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        al_truthy(xa_air_v_has_attr_p(At, "wproof-body")) orelse
        (Nb < 2)) of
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
                    Kids = xa_air_r3ic_build_kids(1, Nb, Idom, #{}),
                    R = xa_air_r3ic_dfs([al_cons(0, #{})], Blks, Kids, Vt, #{}, nil),
                    case (not al_truthy(al_cdr(R))) of
                        true -> Fn;
                        false -> xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, xa_air_r2_apply_edits(Blks, 0, Nb, al_car(R), nil)))
                    end
            end
    end.

%% R3-W5E: Predecessor-Store -> Merge-Block-Load Phi Forwarding (partial `jump` fallback, up to 4 rounds).
%% When merge block `M` (`pred-cnt >= 2`, non-loop-header, non-handler, non-inst-tgt) starts with
%% `(= (d i32) (l.load (type i32) base (i off)))`, every predecessor `P` ending in `(l.store (type i32) base_P (i off) v_P)`
%% (zero intervening memory writes) passes `v_P` directly as a new `i32` block param on `M`; any remaining unconditional
%% `jump` predecessor `Q` materializes the exact same `l.load` right before `(jump M ...)` (0 speculative loads!).
% local
% -spec xa_air_r3pf_param_idx(any(), any(), integer()) -> any().
xa_air_r3pf_param_idx(Ps, Nm, Idx) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> -1;
        false -> case (xa_air_v_param_name(al_car(Ps)) =:= Nm) of
            true -> Idx;
            false -> xa_air_r3pf_param_idx(al_cdr(Ps), Nm, al_wrap((Idx + 1)))
        end
    end.

% local
% -spec xa_air_r3pf_find_st(list(), integer(), any(), integer()) -> any().
xa_air_r3pf_find_st(Iv, I, Bnm, Off) ->
    case (I < 0) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case ((Op =:= "l.store") andalso
                (xa_list_len(As) =:= 4) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= Bnm) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, As)) =:= Off)) of
                true -> al_nth(3, As);
                false -> case al_truthy(xa_air_r3ds_pure_op_p(Op)) of
                    true -> xa_air_r3pf_find_st(Iv, al_wrap((I - 1)), Bnm, Off);
                    false -> nil
                end
            end
    end.

% local
% -spec xa_air_r3pf_edge_base(any(), integer(), any()) -> any().
xa_air_r3pf_edge_base(As, Pidx, Bnm) ->
    case (Pidx >= 0) of
        true ->
            case ((Pidx < xa_list_len(As)) andalso (xa_air_v_op_tag(al_nth(Pidx, As)) =:= var)) of
                true -> xa_air_v_op_arg1(al_nth(Pidx, As));
                false -> nil
            end;
        false -> Bnm
    end.

% local
% -spec xa_air_r3pf_edge_val(list(), any(), integer(), any(), integer(), any()) -> any().
xa_air_r3pf_edge_val(Blk, As, Pidx, Bnm, Off, Vt) ->
    Eb = xa_air_r3pf_edge_base(As, Pidx, Bnm),
    V = case (Eb =:= nil orelse Eb =:= []) of
        true -> nil;
        false -> xa_air_r3pf_find_st(Blk, al_wrap((al_len(Blk) - 1)), Eb, Off)
    end,
    case ((not (V =:= nil orelse V =:= [])) andalso
        (((xa_air_v_op_tag(V) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(V))) andalso
                (xa_air_v_op_arg1(V) >= -2147483648) andalso
                (xa_air_v_op_arg1(V) =< 2147483647)) orelse
            (al_str(xa_air_v_op_type(V, Vt)) =:= "i32"))) of
        true -> V;
        false -> nil
    end.

%% Returns `(cons hits misses)` or `nil` if any predecessor targeting `mnm` cannot safely supply the value.
% local
% -spec xa_air_r3pf_check_preds(list(), integer(), integer(), integer(), any(), integer(), any(), integer(), any(), integer(), integer()) -> any().
xa_air_r3pf_check_preds(Blks, B, Nb, Mbid, Mnm, Pidx, Bnm, Off, Vt, Hits, Miss) ->
    case (B >= Nb) of
        true ->
            case ((Hits >= 2) andalso (Hits >= Miss)) of
                true -> al_cons(Hits, Miss);
                false -> nil
            end;
        false ->
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> xa_air_r3pf_check_preds(Blks, al_wrap((B + 1)), Nb, Mbid, Mnm, Pidx, Bnm, Off, Vt, Hits, Miss);
                false ->
                    R = xa_air_r3pf_check_targs(
                        xa_air_term_args(Tm),
                        al_str(xa_air_term_op(Tm)),
                        (B =:= Mbid),
                        Mnm,
                        xa_air_blk_insts(Blk),
                        Pidx,
                        Bnm,
                        Off,
                        Vt,
                        Hits,
                        Miss
                    ),
                    case (R =:= nil orelse R =:= []) of
                        true -> nil;
                        false ->
                            xa_air_r3pf_check_preds(
                                Blks,
                                al_wrap((B + 1)),
                                Nb,
                                Mbid,
                                Mnm,
                                Pidx,
                                Bnm,
                                Off,
                                Vt,
                                al_car(R),
                                al_cdr(R)
                            )
                    end
            end
    end.

% local
% -spec xa_air_r3pf_check_targs(any(), any(), any(), any(), list(), integer(), any(), integer(), any(), integer(), integer()) -> any().
xa_air_r3pf_check_targs(Tas, Top, SelfP, Mnm, Iv, Pidx, Bnm, Off, Vt, Hits, Miss) ->
    case (Tas =:= nil orelse Tas =:= []) of
        true -> al_cons(Hits, Miss);
        false ->
            O = al_car(Tas),
            Tg = xa_air_v_op_tag(O),
            case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(O)) =:= Mnm)) of
                true -> case al_truthy(SelfP) of
                    true -> nil;
                    false ->
                        V = xa_air_r3pf_edge_val(Iv, al_nth(2, O), Pidx, Bnm, Off, Vt),
                        case (not (V =:= nil orelse V =:= [])) of
                            true -> xa_air_r3pf_check_targs(
                                al_cdr(Tas),
                                Top,
                                SelfP,
                                Mnm,
                                Iv,
                                Pidx,
                                Bnm,
                                Off,
                                Vt,
                                al_wrap((Hits + 1)),
                                Miss
                            );
                            false -> case ((Top =:= "jump") andalso (not al_null(xa_air_r3pf_edge_base(al_nth(2, O), Pidx, Bnm)))) of
                                true -> xa_air_r3pf_check_targs(
                                    al_cdr(Tas),
                                    Top,
                                    SelfP,
                                    Mnm,
                                    Iv,
                                    Pidx,
                                    Bnm,
                                    Off,
                                    Vt,
                                    Hits,
                                    al_wrap((Miss + 1))
                                );
                                false -> nil
                            end
                        end
                end;
                false -> case ((Tg =:= 'sw-arm') andalso
                    al_truthy(begin
                        Br = al_nth(2, O),
                        ((xa_air_v_op_tag(Br) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(Br)) =:= Mnm))
                    end)) of
                    true -> nil;
                    false -> xa_air_r3pf_check_targs(al_cdr(Tas), Top, SelfP, Mnm, Iv, Pidx, Bnm, Off, Vt, Hits, Miss)
                end
            end
    end.

% local
% -spec xa_air_r3pf_scan(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3pf_scan(Blks, B, Nb, Pc, It, Vt) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blks, B),
            At = xa_air_blk_attrs(Blk),
            Iv = xa_air_blk_insts(Blk),
            Mnm = al_str(xa_air_blk_name(Blk)),
            Ok0 = ((B > 0) andalso
                (begin
                    C = maps:get(B, Pc, nil),
                    case (C =:= nil orelse C =:= []) of
                        true -> 0;
                        false -> C
                    end
                end >= 2) andalso
                (not maps:is_key(Mnm, It)) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "loop-header"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "handler"))) andalso
                (al_len(Iv) >= 1)),
            case (not al_truthy(Ok0)) of
                true -> xa_air_r3pf_scan(Blks, al_wrap((B + 1)), Nb, Pc, It, Vt);
                false ->
                    Ins0 = al_at(Iv, 0),
                    Op = al_str(xa_air_inst_op(Ins0)),
                    As = xa_air_inst_args(Ins0),
                    Ds = xa_air_inst_dsts(Ins0),
                    Ok1 = case (Op =:= "l.load") of
                        true ->
                            case (is_list(Ds) andalso Ds =/= []) of
                                true ->
                                    case al_null(al_cdr(Ds)) of
                                        true ->
                                            case (xa_list_len(As) =:= 3) of
                                                true ->
                                                    case al_null(xa_air_inst_attrs(Ins0)) of
                                                        true ->
                                                            case al_null(xa_air_inst_facts(Ins0)) of
                                                                true ->
                                                                    case (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') of
                                                                        true ->
                                                                            case (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") of
                                                                                true ->
                                                                                    case (xa_air_v_op_tag(al_nth(1, As)) =:= var) of
                                                                                        true ->
                                                                                            case (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') of
                                                                                                true ->
                                                                                                    xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(2, As)));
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
                    case (not al_truthy(Ok1)) of
                        true -> xa_air_r3pf_scan(Blks, al_wrap((B + 1)), Nb, Pc, It, Vt);
                        false ->
                            Bnm = xa_air_v_op_arg1(al_nth(1, As)),
                            Off = xa_air_v_op_arg1(al_nth(2, As)),
                            Pidx = xa_air_r3pf_param_idx(xa_air_blk_params(Blk), Bnm, 0),
                            case (not al_null(xa_air_r3pf_check_preds(Blks, 0, Nb, B, Mnm, Pidx, Bnm, Off, Vt, 0, 0))) of
                                true -> [B, Mnm, Pidx, Bnm, Off, al_car(Ds), xa_air_inst_src(Ins0)];
                                false -> xa_air_r3pf_scan(Blks, al_wrap((B + 1)), Nb, Pc, It, Vt)
                            end
                    end
            end
    end.

% local
% -spec xa_air_r3pf_rw_targs(any(), any(), list(), integer(), any(), integer(), any(), any(), integer(), any(), any(), any()) -> any().
xa_air_r3pf_rw_targs(Tas, Mnm, Iv, Pidx, Bnm, Off, Vt, Lsrc, B, Acc, Chg, Extra) ->
    case (Tas =:= nil orelse Tas =:= []) of
        true -> [lists:reverse(Acc), Chg, Extra];
        false ->
            O = al_car(Tas),
            case ((xa_air_v_op_tag(O) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(O)) =:= Mnm)) of
                true ->
                    V = xa_air_r3pf_edge_val(Iv, al_nth(2, O), Pidx, Bnm, Off, Vt),
                    case (not (V =:= nil orelse V =:= [])) of
                        true ->
                            xa_air_r3pf_rw_targs(
                                al_cdr(Tas),
                                Mnm,
                                Iv,
                                Pidx,
                                Bnm,
                                Off,
                                Vt,
                                Lsrc,
                                B,
                                al_cons(['blk-ref', xa_air_v_op_arg1(O), xa_append_fast(al_nth(2, O), [V])], Acc),
                                true,
                                Extra
                            );
                        false ->
                            Eb = xa_air_r3pf_edge_base(al_nth(2, O), Pidx, Bnm),
                            Ldn = xa_air_r3ul_pick_vnm(("_pf" ++ al_str(B) ++ "_"), Vt, 1),
                            Ldi = xa_air_mk_inst(
                                [[Ldn, "i32"]],
                                "l.load",
                                [['imm-type', "i32"], [var, Eb], ['imm-i', Off]],
                                nil,
                                Lsrc,
                                nil
                            ),
                            xa_air_r3pf_rw_targs(
                                al_cdr(Tas),
                                Mnm,
                                Iv,
                                Pidx,
                                Bnm,
                                Off,
                                Vt,
                                Lsrc,
                                B,
                                al_cons(['blk-ref', xa_air_v_op_arg1(O), xa_append_fast(al_nth(2, O), [[var, Ldn]])], Acc),
                                true,
                                al_cons(Ldi, Extra)
                            )
                    end;
                false -> xa_air_r3pf_rw_targs(al_cdr(Tas), Mnm, Iv, Pidx, Bnm, Off, Vt, Lsrc, B, al_cons(O, Acc), Chg, Extra)
            end
    end.

% local
% -spec xa_air_r3pf_apply_blks(list(), integer(), integer(), integer(), any(), integer(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_r3pf_apply_blks(Blks, B, Nb, Mbid, Mnm, Pidx, Bnm, Off, Ndst, Lsrc, Vt, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Rt = case (Tm =:= nil orelse Tm =:= []) of
                true -> [nil, nil, nil];
                false -> xa_air_r3pf_rw_targs(xa_air_term_args(Tm), Mnm, Iv, Pidx, Bnm, Off, Vt, Lsrc, B, nil, nil, nil)
            end,
            Ntm = case al_truthy(al_nth(1, Rt)) of
                true -> xa_air_mk_term(xa_air_term_op(Tm), al_nth(0, Rt), xa_air_term_src(Tm), xa_air_term_attrs(Tm));
                false -> Tm
            end,
            Niv = case al_null(al_nth(2, Rt)) of
                true -> Iv;
                false -> xa_air_opt_licm_vec_append(Iv, 0, al_len(Iv), lists:reverse(al_nth(2, Rt)), nil)
            end,
            Nbk = case (B =:= Mbid) of
                true -> xa_air_mk_blk(
                    B,
                    xa_air_blk_name(Blk),
                    xa_append_fast(xa_air_blk_params(Blk), [Ndst]),
                    xa_air_r1_vec_slice(Iv, 1, al_len(Iv), nil),
                    Ntm,
                    xa_air_blk_attrs(Blk)
                );
                false -> case al_truthy(al_nth(1, Rt)) of
                    true -> xa_air_mk_blk(B, xa_air_blk_name(Blk), xa_air_blk_params(Blk), Niv, Ntm, xa_air_blk_attrs(Blk));
                    false -> Blk
                end
            end,
            xa_air_r3pf_apply_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Mbid,
                Mnm,
                Pidx,
                Bnm,
                Off,
                Ndst,
                Lsrc,
                Vt,
                al_cons(Nbk, Acc)
            )
    end.

% local
% -spec xa_air_r3pf_rounds(any(), integer()) -> any().
xa_air_r3pf_rounds(Fn, Rem) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    At = xa_air_fn_attrs(Fn),
    case ((Rem =< 0) orelse
        (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        al_truthy(xa_air_v_has_attr_p(At, "wproof-body")) orelse
        (Nb < 3) orelse
        al_truthy(xa_air_opt_has_handler_p(Blks, 0, Nb))) of
        true -> Fn;
        false ->
            Bi = xa_air_fn_blkidx(Fn),
            Vt = xa_air_fn_valtbl(Fn),
            Rpo = al_nth(1, xa_air_opt_blks_pri(Blks, Bi)),
            case (not (xa_list_len(Rpo) =:= Nb)) of
                true -> Fn;
                false ->
                    Pc = xa_air_opt_l_dp_pred_counts(Blks, 0, Nb, Bi, #{}),
                    It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                    H = xa_air_r3pf_scan(Blks, 0, Nb, Pc, It, Vt),
                    case (H =:= nil orelse H =:= []) of
                        true -> Fn;
                        false ->
                            Nblks = xa_air_r3pf_apply_blks(
                                Blks,
                                0,
                                Nb,
                                al_nth(0, H),
                                al_nth(1, H),
                                al_nth(2, H),
                                al_nth(3, H),
                                al_nth(4, H),
                                al_nth(5, H),
                                al_nth(6, H),
                                Vt,
                                nil
                            ),
                            Fn1 = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, Nblks)),
                            xa_air_r3pf_rounds(Fn1, al_wrap((Rem - 1)))
                    end
            end
    end.

xa_air_opt_r3_pred_st_fwd_fn(Fn) ->
    xa_air_r3pf_rounds(Fn, 12).

%% R3-W6A: Dominated-`l.ult` Exact `sar 3` Distribution (`DeltaBlue` 98% of runtime!).
%% When `s = (l.sar x (i 3))` is guarded by a dominating `(br (l.ult s len) T F)` (where `len` is a vector header length
%% `< 2^56` or non-negative `imm-i < 2^56`) and `x` is provably divisible by 8 (`x & 7 == 0`), then on every block
%% dominated by `T`, `0 <= x < 2^59`, so `(l.sar (l.add x (i 8*K)) (i 3))` (`|K| <= 128`) cannot overflow 64-bit signed
%% and equals `(l.add s (i K))` bit-for-bit, immediately unlocking `bw-fn` and `r3-win-guard` across all struct fields!
% local
% -spec xa_air_r3ds3_mul8_p(any(), any(), any(), integer()) -> any().
xa_air_r3ds3_mul8_p(V, DefM, Vt, Fuel) ->
    case (Fuel =< 0) of
        true -> nil;
        false ->
            Ins = maps:get(V, DefM, nil),
            case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false ->
                    Op = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    case ((Op =:= "l.val.bits") andalso
                        (xa_list_len(As) =:= 1) andalso
                        (xa_air_v_op_tag(al_car(As)) =:= var)) of
                        true -> xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_car(As)), Vt), "fix");
                        false -> case ((Op =:= "l.shl") andalso
                            (xa_list_len(As) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                            (xa_air_v_op_arg1(al_nth(1, As)) >= 3)) of
                            true -> true;
                            false -> case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso (xa_list_len(As) =:= 2)) of
                                true -> case al_truthy(xa_air_r3ds3_op_mul8_p(al_nth(0, As), DefM, Vt, al_wrap((Fuel - 1)))) of
                                    true ->
                                        xa_air_r3ds3_op_mul8_p(al_nth(1, As), DefM, Vt, al_wrap((Fuel - 1)));
                                    false -> nil
                                end;
                                false -> nil
                            end
                        end
                    end
            end
    end.

% local
% -spec xa_air_r3ds3_op_mul8_p(any(), any(), any(), integer()) -> any().
xa_air_r3ds3_op_mul8_p(Op, DefM, Vt, Fuel) ->
    T0 = xa_air_v_op_tag(Op),
    case (T0 =:= var) of
        true -> xa_air_r3ds3_mul8_p(xa_air_v_op_arg1(Op), DefM, Vt, Fuel);
        false -> case (T0 =:= 'imm-i') of
            true -> case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(Op))) of
                true ->
                    ((xa_air_v_op_arg1(Op) band 7) =:= 0);
                false -> nil
            end;
            false -> nil
        end
    end.

% local
xa_air_r3ds3_len_ok_p(Op, DefM, Vt) ->
    T0 = xa_air_v_op_tag(Op),
    case (T0 =:= 'imm-i') of
        true -> case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(Op))) of
            true ->
                ((xa_air_v_op_arg1(Op) >= 0) andalso (xa_air_v_op_arg1(Op) < 72057594037927936));
            false -> nil
        end;
        false -> case (T0 =:= var) of
            true -> Ins = maps:get(xa_air_v_op_arg1(Op), DefM, nil),
            case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false ->
                    Iop = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    case (Iop =:= "l.load") of
                        true ->
                            case (xa_list_len(As) =:= 3) of
                                true ->
                                    case (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') of
                                        true ->
                                            case (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") of
                                                true ->
                                                    case (xa_air_v_op_tag(al_nth(1, As)) =:= var) of
                                                        true ->
                                                            case al_truthy(xa_air_dp_vec_kind_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_nth(1, As)), Vt))) of
                                                                true ->
                                                                    ((xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso (xa_air_v_op_arg1(al_nth(2, As)) =:= 3));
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
            end;
            false -> nil
        end
    end.

%% True when `wbid` is a single-pred wrap-check block `(br (l.ult (l.add s len) len) k _)` proving `-len <= s < 0` on `wbid -> k`.
% local
% -spec xa_air_r3ds3_wrap_ok_p(integer(), any(), any(), any(), list(), any(), any()) -> any().
xa_air_r3ds3_wrap_ok_p(Wbid, Knm, S, LenOp, Blks, DefM, Pc) ->
    case (not (maps:get(Wbid, Pc, nil) =:= 1)) of
        true -> nil;
        false ->
            Wblk = al_at(Blks, Wbid),
            Tm = xa_air_blk_term(Wblk),
            case ((Tm =:= nil orelse Tm =:= []) orelse (not (al_str(xa_air_term_op(Tm)) =:= "br"))) of
                true -> nil;
                false ->
                    Tas = xa_air_term_args(Tm),
                    IsT = ((xa_list_len(Tas) >= 3) andalso
                        (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                        (al_str(xa_air_v_op_arg1(al_nth(1, Tas))) =:= Knm) andalso
                        ((not (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')) orelse
                            (not (al_str(xa_air_v_op_arg1(al_nth(2, Tas))) =:= Knm)))),
                    Ci = case (al_truthy(IsT) andalso (xa_air_v_op_tag(al_nth(0, Tas)) =:= var)) of
                        true -> maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), DefM, nil);
                        false -> nil
                    end,
                    Cas = case ((not (Ci =:= nil orelse Ci =:= [])) andalso (al_str(xa_air_inst_op(Ci)) =:= "l.ult")) of
                        true -> xa_air_inst_args(Ci);
                        false -> nil
                    end,
                    Ai = case ((xa_list_len(Cas) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                        (al_nth(1, Cas) =:= LenOp)) of
                        true -> maps:get(xa_air_v_op_arg1(al_nth(0, Cas)), DefM, nil);
                        false -> nil
                    end,
                    Aas = case ((not (Ai =:= nil orelse Ai =:= [])) andalso (al_str(xa_air_inst_op(Ai)) =:= "l.add")) of
                        true -> xa_air_inst_args(Ai);
                        false -> nil
                    end,
                    ((xa_list_len(Aas) =:= 2) andalso
                        (((xa_air_v_op_tag(al_nth(0, Aas)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(0, Aas)) =:= S) andalso
                                (al_nth(1, Aas) =:= LenOp)) orelse
                            ((xa_air_v_op_tag(al_nth(1, Aas)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(1, Aas)) =:= S) andalso
                                (al_nth(0, Aas) =:= LenOp))))
            end
    end.

% local
% -spec xa_air_r3ds3_edge_add(integer(), integer(), list(), any(), any(), any(), any(), any()) -> any().
xa_air_r3ds3_edge_add(P, K, Blks, Bi, Pc, DefM, Vt, X2s) ->
    Pblk = al_at(Blks, P),
    Tm = xa_air_blk_term(Pblk),
    Knm = al_str(xa_air_blk_name(al_at(Blks, K))),
    Kpc = maps:get(K, Pc, nil),
    case ((Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
        (not ((Kpc =:= 1) orelse (Kpc =:= 2)))) of
        true -> X2s;
        false ->
            Tas = xa_air_term_args(Tm),
            IsT = ((xa_list_len(Tas) >= 3) andalso
                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                (al_str(xa_air_v_op_arg1(al_nth(1, Tas))) =:= Knm) andalso
                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref') andalso
                (not (al_str(xa_air_v_op_arg1(al_nth(2, Tas))) =:= Knm))),
            Ci = case (al_truthy(IsT) andalso (xa_air_v_op_tag(al_nth(0, Tas)) =:= var)) of
                true -> maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), DefM, nil);
                false -> nil
            end,
            Cas = case ((not (Ci =:= nil orelse Ci =:= [])) andalso (al_str(xa_air_inst_op(Ci)) =:= "l.ult")) of
                true -> xa_air_inst_args(Ci);
                false -> nil
            end,
            S = case ((xa_list_len(Cas) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                al_truthy(xa_air_r3ds3_len_ok_p(al_nth(1, Cas), DefM, Vt))) of
                true -> xa_air_v_op_arg1(al_nth(0, Cas));
                false -> nil
            end,
            Fbid = case ((not (S =:= nil orelse S =:= [])) andalso (Kpc =:= 2)) of
                true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil);
                false -> nil
            end,
            EdgeOk = case (not (S =:= nil orelse S =:= [])) of
                true ->
                    case (Kpc =:= 1) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (not (Fbid =:= nil orelse Fbid =:= [])) of
                                true ->
                                    xa_air_r3ds3_wrap_ok_p(Fbid, Knm, S, al_nth(1, Cas), Blks, DefM, Pc);
                                false -> nil
                            end
                    end;
                false -> nil
            end,
            Si = case al_truthy(EdgeOk) of
                true -> maps:get(S, DefM, nil);
                false -> nil
            end,
            Sas = case ((not (Si =:= nil orelse Si =:= [])) andalso (al_str(xa_air_inst_op(Si)) =:= "l.sar")) of
                true -> xa_air_inst_args(Si);
                false -> nil
            end,
            X = case ((xa_list_len(Sas) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, Sas)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Sas)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, Sas)) =:= 3) andalso
                al_truthy(xa_air_r3ds3_mul8_p(xa_air_v_op_arg1(al_nth(0, Sas)), DefM, Vt, 5))) of
                true -> xa_air_v_op_arg1(al_nth(0, Sas));
                false -> nil
            end,
            case (X =:= nil orelse X =:= []) of
                true -> X2s;
                false -> al_put(X2s, X, S)
            end
    end.

% local
% -spec xa_air_r3ds3_rw_is(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r3ds3_rw_is(Iv, I, N, X2s, DefM, Acc, Chg) ->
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
            Ds = xa_air_inst_dsts(Ins),
            Ai = case ((Op =:= "l.sar") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                true -> maps:get(xa_air_v_op_arg1(al_nth(0, As)), DefM, nil);
                false -> nil
            end,
            Aas = case ((not (Ai =:= nil orelse Ai =:= [])) andalso
                (al_str(xa_air_inst_op(Ai)) =:= "l.add") andalso
                (xa_list_len(xa_air_inst_args(Ai)) =:= 2)) of
                true -> xa_air_inst_args(Ai);
                false -> nil
            end,
            Hit = case (Aas =:= nil orelse Aas =:= []) of
                true -> nil;
                false -> case ((xa_air_v_op_tag(al_nth(0, Aas)) =:= var) andalso
                    (xa_air_v_op_tag(al_nth(1, Aas)) =:= 'imm-i') andalso
                    maps:is_key(xa_air_v_op_arg1(al_nth(0, Aas)), X2s) andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Aas)))) andalso
                    ((xa_air_v_op_arg1(al_nth(1, Aas)) band 7) =:= 0) andalso
                    (xa_air_v_op_arg1(al_nth(1, Aas)) >= -1024) andalso
                    (xa_air_v_op_arg1(al_nth(1, Aas)) =< 1024)) of
                    true -> al_cons(maps:get(xa_air_v_op_arg1(al_nth(0, Aas)), X2s, nil), al_div(xa_air_v_op_arg1(al_nth(1, Aas)), 8));
                    false -> case ((xa_air_v_op_tag(al_nth(1, Aas)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(0, Aas)) =:= 'imm-i') andalso
                        maps:is_key(xa_air_v_op_arg1(al_nth(1, Aas)), X2s) andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(0, Aas)))) andalso
                        ((xa_air_v_op_arg1(al_nth(0, Aas)) band 7) =:= 0) andalso
                        (xa_air_v_op_arg1(al_nth(0, Aas)) >= -1024) andalso
                        (xa_air_v_op_arg1(al_nth(0, Aas)) =< 1024)) of
                        true -> al_cons(maps:get(xa_air_v_op_arg1(al_nth(1, Aas)), X2s, nil), al_div(xa_air_v_op_arg1(al_nth(0, Aas)), 8));
                        false -> nil
                    end
                end
            end,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_air_r3ds3_rw_is(Iv, al_wrap((I + 1)), N, X2s, DefM, al_cons(Ins, Acc), Chg);
                false ->
                    xa_air_r3ds3_rw_is(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        X2s,
                        DefM,
                        al_cons(xa_air_mk_inst(
                            Ds,
                            "l.add",
                            [[var, al_car(Hit)], ['imm-i', al_cdr(Hit)]],
                            nil,
                            xa_air_inst_src(Ins),
                            xa_air_inst_attrs(Ins)
                        ), Acc),
                        true
                    )
            end
    end.

% local
% -spec xa_air_r3ds3_push(any(), integer(), list(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3ds3_push(Ks, P, Blks, Bi, Pc, DefM, Vt, X2s, Wl) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Wl;
        false ->
            K = al_car(Ks),
            M1 = xa_air_r3ds3_edge_add(P, K, Blks, Bi, Pc, DefM, Vt, X2s),
            xa_air_r3ds3_push(al_cdr(Ks), P, Blks, Bi, Pc, DefM, Vt, X2s, al_cons(al_cons(K, M1), Wl))
    end.

% local
% -spec xa_air_r3ds3_dfs(any(), list(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3ds3_dfs(Wl, Blks, Kids, Bi, Pc, DefM, Vt, Edits, Chg) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> al_cons(Edits, Chg);
        false ->
            E = al_car(Wl),
            B = al_car(E),
            X2s = al_cdr(E),
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            R = case (al_len(X2s) =:= 0) of
                true -> [Iv];
                false -> xa_air_r3ds3_rw_is(Iv, 0, al_len(Iv), X2s, DefM, nil, nil)
            end,
            Ed1 = case al_truthy(al_cdr(R)) of
                true ->
                    al_put(Edits, B, xa_air_mk_blk(
    B,
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    al_car(R),
    xa_air_blk_term(Blk),
    xa_air_blk_attrs(Blk)
));
                false -> Edits
            end,
            xa_air_r3ds3_dfs(
                xa_air_r3ds3_push(maps:get(B, Kids, nil), B, Blks, Bi, Pc, DefM, Vt, X2s, al_cdr(Wl)),
                Blks,
                Kids,
                Bi,
                Pc,
                DefM,
                Vt,
                Ed1,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(R) end
            )
    end.

% local
% -spec xa_air_r3ds3_no_calls_is(list(), integer(), integer()) -> any().
xa_air_r3ds3_no_calls_is(Iv, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Op = al_str(xa_air_inst_op(al_at(Iv, I))),
            case ((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.ind")) of
                true -> nil;
                false -> xa_air_r3ds3_no_calls_is(Iv, al_wrap((I + 1)), N)
            end
    end.

% local
% -spec xa_air_r3ds3_no_calls_blks(list(), integer(), integer()) -> any().
xa_air_r3ds3_no_calls_blks(Blks, B, Nb) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            case al_truthy(xa_air_r3ds3_no_calls_is(Iv, 0, al_len(Iv))) of
                true -> xa_air_r3ds3_no_calls_blks(Blks, al_wrap((B + 1)), Nb);
                false -> nil
            end
    end.

xa_air_opt_r3_dom_sar3_fn(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    At = xa_air_fn_attrs(Fn),
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        al_truthy(xa_air_v_has_attr_p(At, "wproof-body")) orelse
        (Nb < 3) orelse
        (not al_truthy(xa_air_r3ds3_no_calls_blks(Blks, 0, Nb)))) of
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
                    Pc = xa_air_opt_l_dp_pred_counts(Blks, 0, Nb, Bi, #{}),
                    Kids = xa_air_r3ic_build_kids(1, Nb, Idom, #{}),
                    DefM = al_nth(0, xa_air_r1_scan_blks(Blks, 0, Nb, #{}, #{}, #{}, #{})),
                    R = xa_air_r3ds3_dfs([al_cons(0, #{})], Blks, Kids, Bi, Pc, DefM, Vt, #{}, nil),
                    case (not al_truthy(al_cdr(R))) of
                        true -> Fn;
                        false -> xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, xa_air_r2_apply_edits(Blks, 0, Nb, al_car(R), nil)))
                    end
            end
    end.

% local
xa_air_r3wc_lim_key(Lim, LenM) ->
    case ((xa_air_v_op_tag(Lim) =:= var) andalso maps:is_key(xa_air_v_op_arg1(Lim), LenM)) of
        true -> ("v:" ++ xa_air_v_op_arg1(Lim));
        false -> case ((xa_air_v_op_tag(Lim) =:= 'imm-i') andalso
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(Lim))) andalso
            (xa_air_v_op_arg1(Lim) > 0) andalso
            (xa_air_v_op_arg1(Lim) < 72057594037927936)) of
            true -> ("i:" ++ al_str(xa_air_v_op_arg1(Lim)));
            false -> nil
        end
    end.

%% Match wrap-diamond starting at block `b`: returns `(list key jid jnm p0 wid)` or nil.
% local
% -spec xa_air_r3wc_match(integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3wc_match(B, Blocks, Blkidx, PredCnt, DefM, LenM, InstTgts) ->
    Blk = al_at(Blocks, B),
    Tm = xa_air_blk_term(Blk),
    case ((Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
        (not al_null(xa_air_term_attrs(Tm)))) of
        true -> nil;
        false ->
            Tas = xa_air_term_args(Tm),
            case ((xa_list_len(Tas) < 3) orelse
                (not (xa_air_v_op_tag(al_nth(0, Tas)) =:= var)) orelse
                (not (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref')) orelse
                (not (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')) orelse
                (not al_null(al_nth(2, al_nth(2, Tas))))) of
                true -> nil;
                false ->
                    Ci = maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), DefM, nil),
                    Cas = case ((not (Ci =:= nil orelse Ci =:= [])) andalso (al_str(xa_air_inst_op(Ci)) =:= "l.ult")) of
                        true -> xa_air_inst_args(Ci);
                        false -> nil
                    end,
                    Jnm = al_str(xa_air_v_op_arg1(al_nth(1, Tas))),
                    Wnm = al_str(xa_air_v_op_arg1(al_nth(2, Tas))),
                    Jid = maps:get(Jnm, Blkidx, nil),
                    Wid = maps:get(Wnm, Blkidx, nil),
                    Jas = al_nth(2, al_nth(1, Tas)),
                    case ((Jid =:= nil orelse Jid =:= []) orelse
                        (Wid =:= nil orelse Wid =:= []) orelse
                        (Jid =:= B) orelse
                        (Wid =:= B) orelse
                        (Jid =:= Wid) orelse
                        (not (xa_list_len(Cas) =:= 2)) orelse
                        (not (xa_air_v_op_tag(al_nth(0, Cas)) =:= var)) orelse
                        (not (is_list(Jas) andalso Jas =/= [])) orelse
                        al_pairp(al_cdr(Jas)) orelse
                        (not (al_car(Jas) =:= al_nth(0, Cas))) orelse
                        (not (maps:get(Wid, PredCnt, nil) =:= 1)) orelse
                        maps:is_key(Wnm, InstTgts) orelse
                        maps:is_key(Jnm, InstTgts)) of
                        true -> nil;
                        false ->
                            Idx = xa_air_v_op_arg1(al_nth(0, Cas)),
                            Lim = al_nth(1, Cas),
                            Lk = xa_air_r3wc_lim_key(Lim, LenM),
                            Wblk = al_at(Blocks, Wid),
                            Wis = xa_air_blk_insts(Wblk),
                            Wtm = xa_air_blk_term(Wblk),
                            Jblk = al_at(Blocks, Jid),
                            Jps = xa_air_blk_params(Jblk),
                            Jat = xa_air_blk_attrs(Jblk),
                            Wat = xa_air_blk_attrs(Wblk),
                            case ((Lk =:= nil orelse Lk =:= []) orelse
                                (Jid =:= 0) orelse
                                al_truthy(xa_air_v_has_attr_p(Wat, "handler")) orelse
                                al_truthy(xa_air_v_has_attr_p(Wat, "loop-header")) orelse
                                al_truthy(xa_air_v_has_attr_p(Jat, "handler")) orelse
                                al_truthy(xa_air_v_has_attr_p(Jat, "loop-header")) orelse
                                (not al_null(xa_air_blk_params(Wblk))) orelse
                                (not (al_len(Wis) =:= 2)) orelse
                                (Wtm =:= nil orelse Wtm =:= []) orelse
                                (not (al_str(xa_air_term_op(Wtm)) =:= "br")) orelse
                                (not al_null(xa_air_term_attrs(Wtm))) orelse
                                (not (is_list(Jps) andalso Jps =/= [])) orelse
                                al_pairp(al_cdr(Jps)) orelse
                                (not (al_str(xa_air_v_param_type(al_car(Jps))) =:= "i64"))) of
                                true -> nil;
                                false ->
                                    Wi0 = al_at(Wis, 0),
                                    Wi1 = al_at(Wis, 1),
                                    Wa0 = xa_air_inst_args(Wi0),
                                    Wa1 = xa_air_inst_args(Wi1),
                                    Wd0 = xa_air_inst_dsts(Wi0),
                                    Wd1 = xa_air_inst_dsts(Wi1),
                                    Wtas = xa_air_term_args(Wtm),
                                    WOk = case (al_str(xa_air_inst_op(Wi0)) =:= "l.add") of
                                        true ->
                                            case (is_list(Wd0) andalso Wd0 =/= []) of
                                                true ->
                                                    case al_null(al_cdr(Wd0)) of
                                                        true ->
                                                            case (xa_list_len(Wa0) =:= 2) of
                                                                true ->
                                                                    case (((al_nth(0, Wa0) =:= al_nth(0, Cas)) andalso (al_nth(1, Wa0) =:= Lim)) orelse
                                                                        ((al_nth(1, Wa0) =:= al_nth(0, Cas)) andalso (al_nth(0, Wa0) =:= Lim))) of
                                                                        true ->
                                                                            case (al_str(xa_air_inst_op(Wi1)) =:= "l.ult") of
                                                                                true ->
                                                                                    case (is_list(Wd1) andalso Wd1 =/= []) of
                                                                                        true ->
                                                                                            case al_null(al_cdr(Wd1)) of
                                                                                                true ->
                                                                                                    case (xa_list_len(Wa1) =:= 2) of
                                                                                                        true ->
                                                                                                            case (xa_air_v_op_tag(al_nth(0, Wa1)) =:= var) of
                                                                                                                true ->
                                                                                                                    case (xa_air_v_op_arg1(al_nth(0, Wa1)) =:= xa_air_v_dst_name(al_car(Wd0))) of
                                                                                                                        true ->
                                                                                                                            case (al_nth(1, Wa1) =:= Lim) of
                                                                                                                                true ->
                                                                                                                                    case (xa_list_len(Wtas) >= 3) of
                                                                                                                                        true ->
                                                                                                                                            case (xa_air_v_op_tag(al_nth(0, Wtas)) =:= var) of
                                                                                                                                                true ->
                                                                                                                                                    case (xa_air_v_op_arg1(al_nth(0, Wtas)) =:= xa_air_v_dst_name(al_car(Wd1))) of
                                                                                                                                                        true ->
                                                                                                                                                            case (xa_air_v_op_tag(al_nth(1, Wtas)) =:= 'blk-ref') of
                                                                                                                                                                true ->
                                                                                                                                                                    case (al_str(xa_air_v_op_arg1(al_nth(1, Wtas))) =:= Jnm) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case al_pairp(al_nth(2, al_nth(1, Wtas))) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case al_null(al_cdr(al_nth(2, al_nth(1, Wtas)))) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case (xa_air_v_op_tag(al_car(al_nth(2, al_nth(1, Wtas)))) =:= var) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    case (xa_air_v_op_arg1(al_car(al_nth(2, al_nth(1, Wtas)))) =:= xa_air_v_dst_name(al_car(Wd0))) of
                                                                                                                                                                                                        true ->
                                                                                                                                                                                                            case (xa_air_v_op_tag(al_nth(2, Wtas)) =:= 'blk-ref') of
                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                    begin
                                                                                                                                                                                                                        Tbid = maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Wtas))), Blkidx, nil),
                                                                                                                                                                                                                        case (not (Tbid =:= nil orelse Tbid =:= [])) of
                                                                                                                                                                                                                            true ->
                                                                                                                                                                                                                                xa_air_r2rl_cold_trap_p(al_at(Blocks, Tbid));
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
                                            end;
                                        false -> nil
                                    end,
                                    case al_truthy(WOk) of
                                        true -> [xa_air_r3lp_pair_key(Idx, Lk), Jid, Jnm, xa_air_v_param_name(al_car(Jps)), Wid];
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

%% RPO dominator walk recording `key -> p0` at `J` and rewriting any dominated duplicate wrap diamond `B2` to `(jump (J2 p0))`!
% local
xa_air_r3wc_walk(Rpo, Blocks, Blkidx, Idom, PredCnt, DefM, LenM, InstTgts, JInM, ExM, Edits, Chg) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> al_cons(Edits, Chg);
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            IsH = case xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    maps:is_key(al_str(xa_air_blk_name(Blk)), InstTgts)
            end,
            Pid = case ((B =:= 0) orelse al_truthy(IsH)) of
                true -> nil;
                false -> maps:get(B, Idom, nil)
            end,
            Wm0 = case (Pid =:= nil orelse Pid =:= []) of
                true -> #{};
                false ->
                    S = maps:get(Pid, ExM, nil),
                    case (S =:= nil orelse S =:= []) of
                        true -> #{};
                        false -> S
                    end
            end,
            Jadd = maps:get(B, JInM, nil),
            Wm = case (Jadd =:= nil orelse Jadd =:= []) of
                true -> Wm0;
                false -> al_put(Wm0, al_car(Jadd), al_cdr(Jadd))
            end,
            M = case al_truthy(IsH) of
                true -> nil;
                false -> xa_air_r3wc_match(B, Blocks, Blkidx, PredCnt, DefM, LenM, InstTgts)
            end,
            case (M =:= nil orelse M =:= []) of
                true -> xa_air_r3wc_walk(
                    al_cdr(Rpo),
                    Blocks,
                    Blkidx,
                    Idom,
                    PredCnt,
                    DefM,
                    LenM,
                    InstTgts,
                    JInM,
                    al_put(ExM, B, Wm),
                    Edits,
                    Chg
                );
                false -> case maps:is_key(al_nth(0, M), Wm) of
                    true -> P0 = maps:get(al_nth(0, M), Wm, nil),
                    Jnm = al_nth(2, M),
                    Tm = xa_air_blk_term(Blk),
                    Nbk = xa_air_mk_blk(
                        B,
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        xa_air_blk_insts(Blk),
                        xa_air_mk_term("jump", [['blk-ref', Jnm, [[var, P0]]]], xa_air_term_src(Tm), nil),
                        xa_air_blk_attrs(Blk)
                    ),
                    xa_air_r3wc_walk(
                        al_cdr(Rpo),
                        Blocks,
                        Blkidx,
                        Idom,
                        PredCnt,
                        DefM,
                        LenM,
                        InstTgts,
                        JInM,
                        al_put(ExM, B, Wm),
                        al_put(Edits, B, Nbk),
                        true
                    );
                    false -> J1 = case (maps:get(al_nth(1, M), PredCnt, nil) =:= 2) of
                        true -> al_put(JInM, al_nth(1, M), al_cons(al_nth(0, M), al_nth(3, M)));
                        false -> JInM
                    end,
                    xa_air_r3wc_walk(
                        al_cdr(Rpo),
                        Blocks,
                        Blkidx,
                        Idom,
                        PredCnt,
                        DefM,
                        LenM,
                        InstTgts,
                        J1,
                        al_put(ExM, B, Wm),
                        Edits,
                        Chg
                    )
                end
            end
    end.

xa_air_opt_r3_wrap_cse_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            case (Nb < 5) of
                true -> Fn;
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    Vt = xa_air_fn_valtbl(Fn),
                    Pri = xa_air_opt_blks_pri(Blocks, Bi),
                    case (not (xa_list_len(al_nth(1, Pri)) =:= Nb)) of
                        true -> Fn;
                        false ->
                            LenM = xa_air_bp_objlen_def_blk(Blocks, 0, Nb, Vt, #{}),
                            DefM = al_nth(0, xa_air_r1_scan_blks(Blocks, 0, Nb, #{}, #{}, #{}, #{})),
                            Pc = xa_air_opt_l_dp_pred_counts(Blocks, 0, Nb, Bi, #{}),
                            It = xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}),
                            Wr = xa_air_r3wc_walk(al_nth(1, Pri), Blocks, Bi, al_nth(2, Pri), Pc, DefM, LenM, It, #{}, #{}, #{}, nil),
                            case (not al_truthy(al_cdr(Wr))) of
                                true -> Fn;
                                false -> xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, xa_air_r2_apply_edits(Blocks, 0, Nb, al_car(Wr), nil)))
                            end
                    end
            end
    end.

%% SLP load-pairing helpers (relocated from `xa_air_lower_h2l` to keep it < 3000 LOC).
% -spec xa_air_r2v_f64_lim_scan(any(), integer(), any()) -> integer().
xa_air_r2v_f64_lim_scan(Fs, Ln, HasK) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true ->
            case (al_truthy(HasK) andalso (Ln > 0)) of
                true -> al_wrap((11 + al_wrap((8 * Ln))));
                false -> -1
            end;
        false ->
            F = al_car(Fs),
            case ((is_list(F) andalso F =/= []) andalso
                (al_str(al_car(F)) =:= "len-is") andalso
                al_pairp(al_cdr(F)) andalso
                is_number(al_car(al_cdr(F))) andalso
                al_truthy(xa_air_s3_fixnum_p(al_car(al_cdr(F))))) of
                true -> xa_air_r2v_f64_lim_scan(al_cdr(Fs), al_car(al_cdr(F)), HasK);
                false -> case ((is_list(F) andalso F =/= []) andalso
                    (al_str(al_car(F)) =:= "kind") andalso
                    al_pairp(al_cdr(F)) andalso
                    (al_str(al_car(al_cdr(F))) =:= "f64-vec")) of
                    true -> xa_air_r2v_f64_lim_scan(al_cdr(Fs), Ln, true);
                    false -> xa_air_r2v_f64_lim_scan(al_cdr(Fs), Ln, HasK)
                end
            end
    end.

% local
% -spec xa_air_r2v_no_store_p(list(), integer(), integer(), any(), integer()) -> any().
xa_air_r2v_no_store_p(Insts, I, End, Base, Blim) ->
    case (I >= End) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ok = case xa_air_r2v_ro_pure_p(Op) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (Blim > 0) of
                        true ->
                            case (Op =:= "l.load") of
                                true ->
                                    case (xa_list_len(As) =:= 3) of
                                        true ->
                                            case (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') of
                                                true ->
                                                    case (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "f64") of
                                                        true ->
                                                            case (xa_air_v_op_tag(al_nth(1, As)) =:= var) of
                                                                true ->
                                                                    case (xa_air_v_op_arg1(al_nth(1, As)) =:= Base) of
                                                                        true ->
                                                                            case (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') of
                                                                                true ->
                                                                                    case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(2, As)))) of
                                                                                        true ->
                                                                                            ((xa_air_v_op_arg1(al_nth(2, As)) >= 11) andalso
                                                                                                (al_wrap((xa_air_v_op_arg1(al_nth(2, As)) + 8)) =< Blim));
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
                    end
            end,
            case al_truthy(Ok) of
                true -> xa_air_r2v_no_store_p(Insts, al_wrap((I + 1)), End, Base, Blim);
                false -> nil
            end
    end.

xa_air_r2v_build_ld_maps(Ks, WantLd, PosM, Insts, Vt, P0M, P1M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(P0M, P1M);
        false ->
            Pr = maps:get(al_car(Ks), WantLd, nil),
            P0 = al_car(Pr),
            P1 = al_cdr(Pr),
            I0 = maps:get(P0, PosM, nil),
            I1 = maps:get(P1, PosM, nil),
            A0 = case (I0 =:= nil orelse I0 =:= []) of
                true -> nil;
                false -> xa_air_inst_args(al_at(Insts, I0))
            end,
            Base = case (A0 =:= nil orelse A0 =:= []) of
                true -> "";
                false -> xa_air_v_op_arg1(al_nth(1, A0))
            end,
            D0 = case (A0 =:= nil orelse A0 =:= []) of
                true -> -1;
                false -> xa_air_v_op_arg1(al_nth(2, A0))
            end,
            Blim0 = case (A0 =:= nil orelse A0 =:= []) of
                true -> -1;
                false -> xa_air_r2v_f64_lim_scan(xa_air_v_val_facts(Base, Vt), -1, nil)
            end,
            Blim = case ((Blim0 > 0) andalso (D0 >= 11) andalso (al_wrap((D0 + 16)) =< Blim0)) of
                true -> Blim0;
                false -> -1
            end,
            Ok = case (not (I0 =:= nil orelse I0 =:= [])) of
                true ->
                    case (not (I1 =:= nil orelse I1 =:= [])) of
                        true ->
                            case (I0 < I1) of
                                true ->
                                    case (not maps:is_key(P0, P0M)) of
                                        true ->
                                            case (not maps:is_key(P0, P1M)) of
                                                true ->
                                                    case (not maps:is_key(P1, P0M)) of
                                                        true ->
                                                            case (not maps:is_key(P1, P1M)) of
                                                                true ->
                                                                    xa_air_r2v_no_store_p(Insts, al_wrap((I0 + 1)), I1, Base, Blim);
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
            xa_air_r2v_build_ld_maps(
                al_cdr(Ks),
                WantLd,
                PosM,
                Insts,
                Vt,
                case al_truthy(Ok) of
                    true -> al_put(P0M, P0, P1);
                    false -> P0M
                end,
                case al_truthy(Ok) of
                    true -> al_put(P1M, P1, true);
                    false -> P1M
                end
            )
    end.

% local
xa_air_r3i32_op_ok_p(Op, Pnm, DefM, Vt) ->
    case (not (xa_air_v_op_tag(Op) =:= var)) of
        true -> nil;
        false -> case (xa_air_v_op_arg1(Op) =:= Pnm) of
            true -> true;
            false -> Vn = xa_air_v_op_arg1(Op),
            Fs = xa_air_v_val_facts(Vn, Vt),
            Rg = case al_truthy(xa_air_opt_tags_has_p(Fs, "fix")) of
                true -> xa_air_opt_bw_range_fact(Fs);
                false -> nil
            end,
            case ((not (Rg =:= nil orelse Rg =:= [])) andalso
                al_truthy(xa_air_s3_fixnum_p(al_car(Rg))) andalso
                al_truthy(xa_air_s3_fixnum_p(al_cdr(Rg))) andalso
                (al_car(Rg) >= -2147483648) andalso
                (al_cdr(Rg) =< 2147483647)) of
                true -> true;
                false ->
                    Ins = maps:get(Vn, DefM, nil),
                    case (Ins =:= nil orelse Ins =:= []) of
                        true -> nil;
                        false ->
                            Iop = al_str(xa_air_inst_op(Ins)),
                            Ias = xa_air_inst_args(Ins),
                            case ((Iop =:= "h.const") andalso
                                (is_list(Ias) andalso Ias =/= []) andalso
                                (xa_air_v_op_tag(al_car(Ias)) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_car(Ias)))) andalso
                                (xa_air_v_op_arg1(al_car(Ias)) >= -2147483648) andalso
                                (xa_air_v_op_arg1(al_car(Ias)) =< 2147483647)) of
                                true -> true;
                                false -> case ((Iop =:= "l.fix.word") andalso
                                    (is_list(Ias) andalso Ias =/= []) andalso
                                    (xa_air_v_op_tag(al_car(Ias)) =:= 'imm-i') andalso
                                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_car(Ias)))) andalso
                                    ((xa_air_v_op_arg1(al_car(Ias)) band 7) =:= 0) andalso
                                    (al_div(xa_air_v_op_arg1(al_car(Ias)), 8) >= -2147483648) andalso
                                    (al_div(xa_air_v_op_arg1(al_car(Ias)), 8) =< 2147483647)) of
                                    true -> true;
                                    false -> case ((Iop =:= "l.fix.word") andalso
                                        (is_list(Ias) andalso Ias =/= []) andalso
                                        (xa_air_v_op_tag(al_car(Ias)) =:= var)) of
                                        true -> Sins = maps:get(xa_air_v_op_arg1(al_car(Ias)), DefM, nil),
                                        Sas = case ((not (Sins =:= nil orelse Sins =:= [])) andalso (al_str(xa_air_inst_op(Sins)) =:= "l.shl")) of
                                            true -> xa_air_inst_args(Sins);
                                            false -> nil
                                        end,
                                        Xins = case ((xa_list_len(Sas) =:= 2) andalso
                                            (xa_air_v_op_tag(al_nth(0, Sas)) =:= var) andalso
                                            (xa_air_v_op_tag(al_nth(1, Sas)) =:= 'imm-i') andalso
                                            (xa_air_v_op_arg1(al_nth(1, Sas)) =:= 3)) of
                                            true -> maps:get(xa_air_v_op_arg1(al_nth(0, Sas)), DefM, nil);
                                            false -> nil
                                        end,
                                        case (not (Xins =:= nil orelse Xins =:= [])) of
                                            true ->
                                                case (al_str(xa_air_inst_op(Xins)) =:= "l.sext") of
                                                    true ->
                                                        case (xa_list_len(xa_air_inst_args(Xins)) =:= 2) of
                                                            true ->
                                                                case (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Xins))) =:= var) of
                                                                    true ->
                                                                        begin
                                                                            St = al_str(xa_air_v_val_type(xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Xins))), Vt)),
                                                                            ((St =:= "i32") orelse (St =:= "i16") orelse (St =:= "i8"))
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
                                end
                            end
                    end
            end
        end
    end.

% local
xa_air_r3i32_all_eds_ok(Eds, Pnm, DefM, Vt) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_r3i32_op_ok_p(al_cdr(al_car(Eds)), Pnm, DefM, Vt)) of
            true -> xa_air_r3i32_all_eds_ok(al_cdr(Eds), Pnm, DefM, Vt);
            false -> nil
        end
    end.

% local
% -spec xa_air_r3i32_rw_params(any(), integer(), any(), list(), any(), any(), any(), any()) -> any().
xa_air_r3i32_rw_params(Ps, Pos, Hname, Blocks, DefM, Vt, Acc, Chg) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(lists:reverse(Acc), Chg);
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            Pt = al_str(xa_air_v_param_type(P)),
            Fs = xa_air_v_param_facts(P),
            Need = case (Pt =:= "val") of
                true ->
                    case al_truthy(xa_air_v_has_fact_p(Fs, "fix")) of
                        true ->
                            al_null(xa_air_opt_bw_range_fact(Fs));
                        false -> nil
                    end;
                false -> nil
            end,
            Eds = case al_truthy(Need) of
                true -> xa_air_uiv_in_edges(Blocks, 0, al_len(Blocks), Hname, Pos, nil);
                false -> nil
            end,
            Ok = case al_truthy(Need) of
                true ->
                    case (is_list(Eds) andalso Eds =/= []) of
                        true ->
                            xa_air_r3i32_all_eds_ok(Eds, Pn, DefM, Vt);
                        false -> nil
                    end;
                false -> nil
            end,
            Np = case al_truthy(Ok) of
                true -> [Pn, xa_air_v_param_type(P), al_cons(["range", -2147483648, 2147483647], Fs)];
                false -> P
            end,
            xa_air_r3i32_rw_params(
                al_cdr(Ps),
                al_wrap((Pos + 1)),
                Hname,
                Blocks,
                DefM,
                Vt,
                al_cons(Np, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Ok end
            )
    end.

% local
% -spec xa_air_r3i32_blks(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r3i32_blks(Blocks, B, Nb, InstTgts, DefM, Vt, Acc, Chg) ->
    case (B >= Nb) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), Chg);
        false ->
            Blk = al_at(Blocks, B),
            At = xa_air_blk_attrs(Blk),
            Bn = al_str(xa_air_blk_name(Blk)),
            case ((B > 0) andalso
                al_truthy(xa_air_v_has_attr_p(At, "loop-header")) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "handler"))) andalso
                (not maps:is_key(Bn, InstTgts)) andalso
                al_pairp(xa_air_blk_params(Blk))) of
                true ->
                    Pr = xa_air_r3i32_rw_params(xa_air_blk_params(Blk), 0, Bn, Blocks, DefM, Vt, nil, nil),
                    Nbk = case al_truthy(al_cdr(Pr)) of
                        true -> xa_air_mk_blk(B, xa_air_blk_name(Blk), al_car(Pr), xa_air_blk_insts(Blk), xa_air_blk_term(Blk), At);
                        false -> Blk
                    end,
                    xa_air_r3i32_blks(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        InstTgts,
                        DefM,
                        Vt,
                        al_cons(Nbk, Acc),
                        case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(Pr) end
                    );
                false -> xa_air_r3i32_blks(Blocks, al_wrap((B + 1)), Nb, InstTgts, DefM, Vt, al_cons(Blk, Acc), Chg)
            end
    end.

xa_air_opt_r3_fix_i32_param_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            case (Nb < 2) of
                true -> Fn;
                false ->
                    Vt = xa_air_fn_valtbl(Fn),
                    It = xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}),
                    DefM = al_nth(0, xa_air_r1_scan_blks(Blocks, 0, Nb, #{}, #{}, #{}, #{})),
                    R = xa_air_r3i32_blks(Blocks, 0, Nb, It, DefM, Vt, nil, nil),
                    case al_truthy(al_cdr(R)) of
                        true -> xa_air_opt_rebuild_fn(Fn, al_car(R));
                        false -> Fn
                    end
            end
    end.

%% Relocated from `xa_comp_rec_ty` to keep it < 3000 LOC.
xa_air_r1_shl_imm_add_p(Op, As, Ctx) ->
    case ((Op =:= "l.add") orelse (Op =:= "l.sub")) of
        true ->
            case (xa_list_len(As) =:= 2) of
                true ->
                    begin
                        A0 = al_nth(0, As),
                        A1 = al_nth(1, As),
                        Swp = ((Op =:= "l.add") andalso
                            (xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                            (xa_air_v_op_tag(A1) =:= var)),
                        Vo = case al_truthy(Swp) of
                            true -> A1;
                            false -> A0
                        end,
                        Io = case al_truthy(Swp) of
                            true -> A0;
                            false -> A1
                        end,
                        case (xa_air_v_op_tag(Vo) =:= var) of
                            true ->
                                case (xa_air_v_op_tag(Io) =:= 'imm-i') of
                                    true ->
                                        case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(Io))) of
                                            true ->
                                                case ((xa_air_v_op_arg1(Io) band 7) =:= 0) of
                                                    true ->
                                                        begin
                                                            Di = maps:get(xa_air_v_op_arg1(Vo), al_at(Ctx, 0), nil),
                                                            case (not (Di =:= nil orelse Di =:= [])) of
                                                                true ->
                                                                    case (al_str(xa_air_inst_op(Di)) =:= "l.shl") of
                                                                        true ->
                                                                            case (xa_list_len(xa_air_inst_args(Di)) =:= 2) of
                                                                                true ->
                                                                                    case (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(Di))) =:= var) of
                                                                                        true ->
                                                                                            case (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Di))) =:= 'imm-i') of
                                                                                                true ->
                                                                                                    case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Di))))) of
                                                                                                        true ->
                                                                                                            begin
                                                                                                                S = xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Di))),
                                                                                                                Wx = xa_air_r1_op_sw(al_nth(0, xa_air_inst_args(Di)), al_at(Ctx, 1)),
                                                                                                                ((S >= 3) andalso (S =< 12) andalso (al_wrap((Wx + S)) =< 62))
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
                                                            end
                                                        end;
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
    end.

%% Recursively mark any `imm-sym` (including inside `blk-ref` args and `sw-arm` targets) as address-taken.
% local
xa_air_r3ip32_collect_ops(Ops, Fnm, BadM) ->
    xa_air_r3lp_mark_syms(Ops, BadM).

% local
% -spec xa_air_r3ip32_scan_insts(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r3ip32_scan_insts(Iv, I, N, DefM, Vt, CallsM, BadM) ->
    case (I >= N) of
        true -> al_cons(CallsM, BadM);
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case (((Op =:= "call") orelse (Op =:= "call.u")) andalso
                (is_list(As) andalso As =/= []) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym')) of
                true ->
                    Cnm = al_str(xa_air_v_op_arg1(al_car(As))),
                    B1 = xa_air_r3ip32_collect_ops(al_cdr(As), Cnm, BadM),
                    C1 = al_put(CallsM, Cnm, al_cons([al_cdr(As), DefM, Vt], maps:get(Cnm, CallsM, nil))),
                    xa_air_r3ip32_scan_insts(Iv, al_wrap((I + 1)), N, DefM, Vt, C1, B1);
                false ->
                    xa_air_r3ip32_scan_insts(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        DefM,
                        Vt,
                        CallsM,
                        xa_air_r3ip32_collect_ops(As, "", BadM)
                    )
            end
    end.

% local
% -spec xa_air_r3ip32_scan_blks(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r3ip32_scan_blks(Blocks, B, Nb, DefM, Vt, CallsM, BadM) ->
    case (B >= Nb) of
        true -> al_cons(CallsM, BadM);
        false ->
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            R1 = xa_air_r3ip32_scan_insts(Iv, 0, al_len(Iv), DefM, Vt, CallsM, BadM),
            Cm1 = al_car(R1),
            Bm1 = al_cdr(R1),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> xa_air_r3ip32_scan_blks(Blocks, al_wrap((B + 1)), Nb, DefM, Vt, Cm1, Bm1);
                false ->
                    Top = al_str(xa_air_term_op(Tm)),
                    Tas = xa_air_term_args(Tm),
                    case (((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) andalso
                        (is_list(Tas) andalso Tas =/= []) andalso
                        (xa_air_v_op_tag(al_car(Tas)) =:= 'imm-sym')) of
                        true ->
                            Cnm = al_str(xa_air_v_op_arg1(al_car(Tas))),
                            Bm2 = xa_air_r3ip32_collect_ops(al_cdr(Tas), Cnm, Bm1),
                            Cm2 = al_put(Cm1, Cnm, al_cons([al_cdr(Tas), DefM, Vt], maps:get(Cnm, Cm1, nil))),
                            xa_air_r3ip32_scan_blks(Blocks, al_wrap((B + 1)), Nb, DefM, Vt, Cm2, Bm2);
                        false ->
                            xa_air_r3ip32_scan_blks(
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                DefM,
                                Vt,
                                Cm1,
                                xa_air_r3ip32_collect_ops(Tas, "", Bm1)
                            )
                    end
            end
    end.

% local
xa_air_r3ip32_scan_fns(Fns, DeadM, CallsM, BadM) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(CallsM, BadM);
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            case maps:is_key(Nm, DeadM) of
                true -> xa_air_r3ip32_scan_fns(al_cdr(Fns), DeadM, CallsM, BadM);
                false ->
                    Blocks = xa_air_fn_blocks(Fn),
                    Nb = al_len(Blocks),
                    DefM = al_nth(0, xa_air_r1_scan_blks(Blocks, 0, Nb, #{}, #{}, #{}, #{})),
                    R = xa_air_r3ip32_scan_blks(Blocks, 0, Nb, DefM, xa_air_fn_valtbl(Fn), CallsM, BadM),
                    xa_air_r3ip32_scan_fns(al_cdr(Fns), DeadM, al_car(R), al_cdr(R))
            end
    end.

% local
% -spec xa_air_r3ip32_sites_ok(any(), integer(), integer()) -> any().
xa_air_r3ip32_sites_ok(Sites, Pos, Np) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> true;
        false ->
            S = al_car(Sites),
            Cargs = al_nth(0, S),
            case ((xa_list_len(Cargs) =:= Np) andalso
                al_truthy(xa_air_r3i32_op_ok_p(al_nth(Pos, Cargs), "", al_nth(1, S), al_nth(2, S)))) of
                true -> xa_air_r3ip32_sites_ok(al_cdr(Sites), Pos, Np);
                false -> nil
            end
    end.

% local
% -spec xa_air_r3ip32_rw_ps(any(), integer(), integer(), any(), list(), any(), any(), any(), any(), any()) -> any().
xa_air_r3ip32_rw_ps(Ps, Pos, Np, B0name, Blocks, Sites, DefM, Vt, Acc, Chg) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(lists:reverse(Acc), Chg);
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            Pt = al_str(xa_air_v_param_type(P)),
            Fs = xa_air_v_param_facts(P),
            Need = case (Pt =:= "val") of
                true ->
                    case al_truthy(xa_air_v_has_fact_p(Fs, "fix")) of
                        true ->
                            al_null(xa_air_opt_bw_range_fact(Fs));
                        false -> nil
                    end;
                false -> nil
            end,
            Eds = case al_truthy(Need) of
                true -> xa_air_uiv_in_edges(Blocks, 0, al_len(Blocks), B0name, Pos, nil);
                false -> nil
            end,
            Ok = case al_truthy(Need) of
                true ->
                    case al_truthy(xa_air_r3ip32_sites_ok(Sites, Pos, Np)) of
                        true ->
                            case (Eds =:= nil orelse Eds =:= []) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_air_r3i32_all_eds_ok(Eds, Pn, DefM, Vt)
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Np1 = case al_truthy(Ok) of
                true -> [Pn, xa_air_v_param_type(P), al_cons(["range", -2147483648, 2147483647], Fs)];
                false -> P
            end,
            xa_air_r3ip32_rw_ps(
                al_cdr(Ps),
                al_wrap((Pos + 1)),
                Np,
                B0name,
                Blocks,
                Sites,
                DefM,
                Vt,
                al_cons(Np1, Acc),
                case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Ok end
            )
    end.

% local
xa_air_r3ip32_apply_fns(Fns, PtwM, CallsM, BadM, Acc, Chg) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(lists:reverse(Acc), Chg);
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            At = xa_air_fn_attrs(Fn),
            Sites = maps:get(Nm, CallsM, nil),
            Ok0 = case maps:is_key(Nm, PtwM) of
                true ->
                    case al_truthy(xa_air_opt_loop_enabled_p(Fn)) of
                        true ->
                            ((is_list(Sites) andalso Sites =/= []) andalso
                                (not maps:is_key(Nm, BadM)) andalso
                                (not al_truthy(xa_air_v_has_attr_p(At, "entry"))) andalso
                                (not al_truthy(xa_air_v_has_attr_p(At, "ffi-export"))) andalso
                                (not al_truthy(xa_air_v_has_attr_p(At, "wproof-body"))));
                        false -> nil
                    end;
                false -> nil
            end,
            Nfn = case (not al_truthy(Ok0)) of
                true -> Fn;
                false ->
                    Blocks = xa_air_fn_blocks(Fn),
                    Nb = al_len(Blocks),
                    case (Nb < 1) of
                        true -> Fn;
                        false ->
                            B0 = al_at(Blocks, 0),
                            Fps = xa_air_fn_params(Fn),
                            Bps = xa_air_blk_params(B0),
                            case (not (xa_list_len(Fps) =:= xa_list_len(Bps))) of
                                true -> Fn;
                                false ->
                                    DefM = al_nth(0, xa_air_r1_scan_blks(Blocks, 0, Nb, #{}, #{}, #{}, #{})),
                                    Pr = xa_air_r3ip32_rw_ps(
                                        Bps,
                                        0,
                                        xa_list_len(Bps),
                                        al_str(xa_air_blk_name(B0)),
                                        Blocks,
                                        Sites,
                                        DefM,
                                        xa_air_fn_valtbl(Fn),
                                        nil,
                                        nil
                                    ),
                                    case (not al_truthy(al_cdr(Pr))) of
                                        true -> Fn;
                                        false ->
                                            Nb0 = xa_air_mk_blk(
                                                0,
                                                xa_air_blk_name(B0),
                                                al_car(Pr),
                                                xa_air_blk_insts(B0),
                                                xa_air_blk_term(B0),
                                                xa_air_blk_attrs(B0)
                                            ),
                                            Nblks = xa_air_r2_apply_edits(Blocks, 0, Nb, al_put(#{}, 0, Nb0), nil),
                                            Fn1 = xa_air_mk_fn(
                                                Nm,
                                                al_car(Pr),
                                                xa_air_fn_rets(Fn),
                                                xa_air_fn_effects(Fn),
                                                xa_air_fn_caps(Fn),
                                                Nblks,
                                                xa_air_fn_valtbl(Fn),
                                                xa_air_fn_valord(Fn),
                                                xa_air_fn_blkidx(Fn),
                                                xa_air_fn_attrs(Fn)
                                            ),
                                            xa_air_opt_rebuild_fn(Fn1, Nblks)
                                    end
                            end
                    end
            end,
            xa_air_r3ip32_apply_fns(
                al_cdr(Fns),
                PtwM,
                CallsM,
                BadM,
                al_cons(Nfn, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (Nfn =:= Fn)) end
            )
    end.

% local
% -spec xa_air_r3ip32_rounds(any(), any(), any(), integer()) -> any().
xa_air_r3ip32_rounds(Fns, PtwM, DeadM, Rem) ->
    case ((Rem =< 0) orelse (al_len(PtwM) =:= 0)) of
        true -> Fns;
        false ->
            Sr = xa_air_r3ip32_scan_fns(Fns, DeadM, #{}, #{}),
            case (al_len(al_car(Sr)) =:= 0) of
                true -> Fns;
                false ->
                    R = xa_air_r3ip32_apply_fns(Fns, PtwM, al_car(Sr), al_cdr(Sr), nil, nil),
                    case (not al_truthy(al_cdr(R))) of
                        true -> Fns;
                        false -> xa_air_r3ip32_rounds(al_car(R), PtwM, DeadM, al_wrap((Rem - 1)))
                    end
            end
    end.

xa_air_opt_r3_ipa_i32_pwf_fns_data(Fns, ModData) ->
    PtwM = xa_air_r3_ptw_twins_map(Fns),
    DeadM = xa_air_r7m_dead_ptw_map_data(Fns, PtwM, ModData),
    xa_air_r3ip32_rounds(Fns, PtwM, DeadM, 4).

xa_air_opt_r3_ipa_i32_pwf_fns(Fns) ->
    xa_air_opt_r3_ipa_i32_pwf_fns_data(Fns, nil).

%% R3-W4D: Struct-in-Array Bounds-Check Window Fast-Path Guarding (`(base+k_min) <u (L-span)` ==> `(base+k) <u L` in Z/2^64Z).
% local
xa_air_r3wg_base_off(V, DefM) ->
    Ins = maps:get(V, DefM, nil),
    case ((not (Ins =:= nil orelse Ins =:= [])) andalso (al_str(xa_air_inst_op(Ins)) =:= "l.add")) of
        true ->
            As = xa_air_inst_args(Ins),
            case ((xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) >= 0) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =< 64)) of
                true -> al_cons(xa_air_v_op_arg1(al_nth(0, As)), xa_air_v_op_arg1(al_nth(1, As)));
                false -> case ((xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-i') andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(0, As)))) andalso
                    (xa_air_v_op_arg1(al_nth(0, As)) >= 0) andalso
                    (xa_air_v_op_arg1(al_nth(0, As)) =< 64)) of
                    true -> al_cons(xa_air_v_op_arg1(al_nth(1, As)), xa_air_v_op_arg1(al_nth(0, As)));
                    false -> al_cons(V, 0)
                end
            end;
        false -> al_cons(V, 0)
    end.

%% Scan all `l.ult` sites in `blocks[b..nb)` belonging to `dset` matching `(base, lk)`; returns `(list cnt kmin kmax)`.
% local
% -spec xa_air_r3wg_scan_dom(list(), integer(), integer(), any(), any(), any(), any(), any(), integer(), integer(), integer()) -> any().
xa_air_r3wg_scan_dom(Blocks, B, Nb, Dset, Base, Lk, DefM, LenM, Cnt, Kmin, Kmax) ->
    case (B >= Nb) of
        true -> [Cnt, Kmin, Kmax];
        false -> case ((not maps:is_key(B, Dset)) orelse
            al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, B)), "cold"))) of
            true -> xa_air_r3wg_scan_dom(Blocks, al_wrap((B + 1)), Nb, Dset, Base, Lk, DefM, LenM, Cnt, Kmin, Kmax);
            false -> Iv = xa_air_blk_insts(al_at(Blocks, B)),
            R = xa_air_r3wg_scan_is(Iv, 0, al_len(Iv), Base, Lk, DefM, LenM, Cnt, Kmin, Kmax),
            xa_air_r3wg_scan_dom(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Dset,
                Base,
                Lk,
                DefM,
                LenM,
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R)
            )
        end
    end.

% local
% -spec xa_air_r3wg_scan_is(list(), integer(), integer(), any(), any(), any(), any(), integer(), integer(), integer()) -> any().
xa_air_r3wg_scan_is(Iv, I, N, Base, Lk, DefM, LenM, Cnt, Kmin, Kmax) ->
    case (I >= N) of
        true -> [Cnt, Kmin, Kmax];
        false ->
            Ins = al_at(Iv, I),
            As = xa_air_inst_args(Ins),
            Hit = ((al_str(xa_air_inst_op(Ins)) =:= "l.ult") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_r3wc_lim_key(al_nth(1, As), LenM) =:= Lk)),
            Bo = case al_truthy(Hit) of
                true -> xa_air_r3wg_base_off(xa_air_v_op_arg1(al_nth(0, As)), DefM);
                false -> nil
            end,
            case (al_truthy(Hit) andalso (al_car(Bo) =:= Base)) of
                true ->
                    K = al_cdr(Bo),
                    xa_air_r3wg_scan_is(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Base,
                        Lk,
                        DefM,
                        LenM,
                        al_wrap((Cnt + 1)),
                        case ((Cnt =:= 0) orelse (K < Kmin)) of
                            true -> K;
                            false -> Kmin
                        end,
                        case ((Cnt =:= 0) orelse (K > Kmax)) of
                            true -> K;
                            false -> Kmax
                        end
                    );
                false -> xa_air_r3wg_scan_is(Iv, al_wrap((I + 1)), N, Base, Lk, DefM, LenM, Cnt, Kmin, Kmax)
            end
    end.

%% Collect `dset` (all blocks dominated by `b0`) and verify no handler/inst-tgts inside `dset` and <= 900 blocks.
%% Inner `loop-header`s strictly dominated by `b0` have all their back-edges inside `dset` and rename cleanly in `bset-n`.
% local
% -spec xa_air_r3wg_dom_set(list(), integer(), integer(), integer(), any(), any(), any(), integer()) -> any().
xa_air_r3wg_dom_set(Blocks, B, Nb, B0, Idom, InstTgts, Acc, N) ->
    case (N > 1500) of
        true -> nil;
        false -> case (B >= Nb) of
            true -> al_cons(Acc, N);
            false -> case (not al_truthy(xa_air_r1_dom_p(B0, B, Idom, Nb))) of
                true -> xa_air_r3wg_dom_set(Blocks, al_wrap((B + 1)), Nb, B0, Idom, InstTgts, Acc, N);
                false -> Blk = al_at(Blocks, B),
                At = xa_air_blk_attrs(Blk),
                case (al_truthy(xa_air_v_has_attr_p(At, "handler")) orelse
                    maps:is_key(al_str(xa_air_blk_name(Blk)), InstTgts)) of
                    true -> nil;
                    false ->
                        xa_air_r3wg_dom_set(
                            Blocks,
                            al_wrap((B + 1)),
                            Nb,
                            B0,
                            Idom,
                            InstTgts,
                            al_put(Acc, B, true),
                            al_wrap((N + 1))
                        )
                end
            end
        end
    end.

%% Collect all SSA defs & block names in `bids`, excluding `b0`'s prefix `0..split-idx-1` and `b0`'s params.
% local
% -spec xa_air_r3wg_dset(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3wg_dset(Bids, B0, Sp, Blocks, Dset, BsetN) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> al_cons(Dset, BsetN);
        false ->
            B = al_car(Bids),
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            D1 = case (B =:= B0) of
                true -> xa_air_opt_loop_dset_insts(Iv, Sp, al_len(Iv), Dset);
                false -> xa_air_opt_loop_dset(xa_air_blk_params(Blk), xa_air_opt_loop_dset_insts(Iv, 0, al_len(Iv), Dset))
            end,
            xa_air_r3wg_dset(
                al_cdr(Bids),
                B0,
                Sp,
                Blocks,
                D1,
                al_put(BsetN, al_str(xa_air_blk_name(Blk)), true)
            )
    end.

%% Find first `l.ult` in `b0` on `(base, lim)` where `base` & `lim` are defined strictly before `idx` (or in strict dominator of `b0`).
% local
% -spec xa_air_r3wg_b0_ult(list(), integer(), integer(), integer(), any(), any(), integer(), any(), any()) -> any().
xa_air_r3wg_b0_ult(Iv, I, N, B0, DposM, Idom, Nb, DefM, LenM) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            As = xa_air_inst_args(Ins),
            Ok = ((al_str(xa_air_inst_op(Ins)) =:= "l.ult") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var)),
            Lk = case al_truthy(Ok) of
                true -> xa_air_r3wc_lim_key(al_nth(1, As), LenM);
                false -> nil
            end,
            case (Lk =:= nil orelse Lk =:= []) of
                true -> xa_air_r3wg_b0_ult(Iv, al_wrap((I + 1)), N, B0, DposM, Idom, Nb, DefM, LenM);
                false ->
                    Bo = xa_air_r3wg_base_off(xa_air_v_op_arg1(al_nth(0, As)), DefM),
                    Base = al_car(Bo),
                    Lim = al_nth(1, As),
                    Bp = maps:get(Base, DposM, nil),
                    BAvail = case (Bp =:= nil orelse Bp =:= []) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case ((al_car(Bp) =:= B0) andalso (al_cdr(Bp) < I)) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case (not (al_car(Bp) =:= B0)) of
                                        true ->
                                            xa_air_r1_dom_p(al_car(Bp), B0, Idom, Nb);
                                        false -> nil
                                    end
                            end
                    end,
                    Lp = case (xa_air_v_op_tag(Lim) =:= var) of
                        true -> maps:get(xa_air_v_op_arg1(Lim), DposM, nil);
                        false -> nil
                    end,
                    LAvail = case (not (xa_air_v_op_tag(Lim) =:= var)) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Lp =:= nil orelse Lp =:= []) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case ((al_car(Lp) =:= B0) andalso (al_cdr(Lp) < I)) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (not (al_car(Lp) =:= B0)) of
                                                true ->
                                                    xa_air_r1_dom_p(al_car(Lp), B0, Idom, Nb);
                                                false -> nil
                                            end
                                    end
                            end
                    end,
                    case (al_truthy(BAvail) andalso al_truthy(LAvail)) of
                        true ->
                            BDom = case (Bp =:= nil orelse Bp =:= []) of
                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                _ ->
                                    case (not (al_car(Bp) =:= B0)) of
                                        true ->
                                            xa_air_r1_dom_p(al_car(Bp), B0, Idom, Nb);
                                        false -> nil
                                    end
                            end,
                            LDom = case (not (xa_air_v_op_tag(Lim) =:= var)) of
                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                _ ->
                                    case (Lp =:= nil orelse Lp =:= []) of
                                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                        _ ->
                                            case (not (al_car(Lp) =:= B0)) of
                                                true ->
                                                    xa_air_r1_dom_p(al_car(Lp), B0, Idom, Nb);
                                                false -> nil
                                            end
                                    end
                            end,
                            Pfx = xa_air_opt_licm_sink_pfx(Iv, 0, N),
                            [
                                case (al_truthy(BDom) andalso al_truthy(LDom)) of
                                    true -> Pfx;
                                    false -> I
                                end,
                                Base,
                                Lim,
                                Lk
                            ];
                        false -> xa_air_r3wg_b0_ult(Iv, al_wrap((I + 1)), N, B0, DposM, Idom, Nb, DefM, LenM)
                    end
            end
    end.

%% Find best candidate `(list b0 sp base lim lk kmin kmax dset cnt)` in RPO order (`cnt >= 3`, or `cnt >= 2` for const `L` / `span <= 8`).
% local
xa_air_r3wg_pick(Rpo, Fn, Blocks, Idom, InstTgts, DposM, DefM, LenM, Best) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Best;
        false ->
            B0 = al_car(Rpo),
            Blk = al_at(Blocks, B0),
            At = xa_air_blk_attrs(Blk),
            Nb = al_len(Blocks),
            case ((B0 =:= 0) orelse
                al_truthy(xa_air_v_has_attr_p(At, "loop-header")) orelse
                al_truthy(xa_air_v_has_attr_p(At, "handler")) orelse
                al_truthy(xa_air_v_has_attr_p(At, "cold")) orelse
                al_truthy(xa_air_v_has_attr_p(At, "r3wg-done")) orelse
                maps:is_key(al_str(xa_air_blk_name(Blk)), InstTgts)) of
                true -> xa_air_r3wg_pick(al_cdr(Rpo), Fn, Blocks, Idom, InstTgts, DposM, DefM, LenM, Best);
                false ->
                    Iv = xa_air_blk_insts(Blk),
                    U = xa_air_r3wg_b0_ult(Iv, 0, al_len(Iv), B0, DposM, Idom, Nb, DefM, LenM),
                    case (U =:= nil orelse U =:= []) of
                        true -> xa_air_r3wg_pick(al_cdr(Rpo), Fn, Blocks, Idom, InstTgts, DposM, DefM, LenM, Best);
                        false ->
                            Sp = al_nth(0, U),
                            Base = al_nth(1, U),
                            Lim = al_nth(2, U),
                            Lk = al_nth(3, U),
                            Dsr = xa_air_r3wg_dom_set(Blocks, 0, Nb, B0, Idom, InstTgts, #{}, 0),
                            Sc = case (Dsr =:= nil orelse Dsr =:= []) of
                                true -> nil;
                                false -> xa_air_r3wg_scan_dom(Blocks, 0, Nb, al_car(Dsr), Base, Lk, DefM, LenM, 0, 0, 0)
                            end,
                            Cnt = case (Sc =:= nil orelse Sc =:= []) of
                                true -> 0;
                                false -> al_nth(0, Sc)
                            end,
                            Kmin = case (Sc =:= nil orelse Sc =:= []) of
                                true -> 0;
                                false -> al_nth(1, Sc)
                            end,
                            Kmax = case (Sc =:= nil orelse Sc =:= []) of
                                true -> 0;
                                false -> al_nth(2, Sc)
                            end,
                            Span = al_wrap((Kmax - Kmin)),
                            LimOk = ((not (xa_air_v_op_tag(Lim) =:= 'imm-i')) orelse (xa_air_v_op_arg1(Lim) > Span)),
                            MinCnt = case ((not (Dsr =:= nil orelse Dsr =:= [])) andalso (al_cdr(Dsr) > 400)) of
                                true -> 8;
                                false -> case ((not (Dsr =:= nil orelse Dsr =:= [])) andalso (al_cdr(Dsr) > 120)) of
                                    true -> 4;
                                    false -> 3
                                end
                            end,
                            Db = case (al_truthy(LimOk) andalso (Cnt >= MinCnt) andalso (Span =< 32)) of
                                true -> xa_air_r3wg_dset(maps:keys(al_car(Dsr)), B0, Sp, Blocks, #{}, #{});
                                false -> nil
                            end,
                            Ok = case (not (Db =:= nil orelse Db =:= [])) of
                                true ->
                                    case al_truthy(xa_air_r2u_no_esc(Blocks, 0, Nb, al_car(Dsr), al_car(Db))) of
                                        true ->
                                            xa_air_r2u_facts_clean_p(Fn, Blocks, al_car(Db));
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            Nbest = case (al_truthy(Ok) andalso ((Best =:= nil orelse Best =:= []) orelse (Cnt > al_nth(8, Best)))) of
                                true -> [B0, Sp, Base, Lim, Lk, Kmin, Kmax, al_car(Dsr), Cnt, al_car(Db), al_cdr(Db)];
                                false -> Best
                            end,
                            xa_air_r3wg_pick(al_cdr(Rpo), Fn, Blocks, Idom, InstTgts, DposM, DefM, LenM, Nbest)
                    end
            end
    end.

%% Rewrite instructions in a cloned fast block: fold any `(l.ult (base + k) L)` with `kmin <= k <= kmax` to `(l.eq 0 0)`!
% local
% -spec xa_air_r3wg_fold_is(list(), integer(), integer(), any(), any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3wg_fold_is(Iv, I, N, Base, Lk, Kmin, Kmax, DefM, LenM, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Iv, I),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Hit = ((al_str(xa_air_inst_op(Ins)) =:= "l.ult") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_r3wc_lim_key(al_nth(1, As), LenM) =:= Lk)),
            Bo = case al_truthy(Hit) of
                true -> xa_air_r3wg_base_off(xa_air_v_op_arg1(al_nth(0, As)), DefM);
                false -> nil
            end,
            Fold = case al_truthy(Hit) of
                true ->
                    ((al_car(Bo) =:= Base) andalso (al_cdr(Bo) >= Kmin) andalso (al_cdr(Bo) =< Kmax));
                false -> nil
            end,
            Nins = case al_truthy(Fold) of
                true ->
                    xa_air_mk_inst(
                        Ds,
                        "l.eq",
                        [['imm-i', 0], ['imm-i', 0]],
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    );
                false -> Ins
            end,
            xa_air_r3wg_fold_is(Iv, al_wrap((I + 1)), N, Base, Lk, Kmin, Kmax, DefM, LenM, al_cons(Nins, Acc))
    end.

% local
% -spec xa_air_r3wg_clone_blks(any(), integer(), integer(), any(), any(), any(), any(), any(), any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3wg_clone_blks(Bids, B0, Sp, Blocks, Vren, BsetN, Sfx, Base, Lk, Kmin, Kmax, DefM, LenM, Acc) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Bids),
            Blk = al_at(Blocks, B),
            Iv0 = xa_air_blk_insts(Blk),
            Iv1 = case (B =:= B0) of
                true -> xa_air_r1_vec_slice(Iv0, Sp, al_len(Iv0), nil);
                false -> Iv0
            end,
            Iv2 = xa_air_r3wg_fold_is(Iv1, 0, al_len(Iv1), Base, Lk, Kmin, Kmax, DefM, LenM, nil),
            Nis = xa_air_r2u_ren_insts(Iv2, 0, al_len(Iv2), Vren, BsetN, "", "", Sfx, nil),
            Nps = case (B =:= B0) of
                true -> nil;
                false -> xa_air_r2u_ren_dsts(xa_air_blk_params(Blk), Vren, nil)
            end,
            Tm = xa_air_blk_term(Blk),
            Ntm = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false ->
                    xa_air_mk_term(
                        xa_air_term_op(Tm),
                        xa_air_r2u_ren_ops(xa_air_term_args(Tm), Vren, BsetN, "", "", Sfx, nil),
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    )
            end,
            Nat = case (B =:= B0) of
                true -> al_cons("r3wg-done", xa_air_blk_attrs(Blk));
                false -> xa_air_blk_attrs(Blk)
            end,
            xa_air_r3wg_clone_blks(
                al_cdr(Bids),
                B0,
                Sp,
                Blocks,
                Vren,
                BsetN,
                Sfx,
                Base,
                Lk,
                Kmin,
                Kmax,
                DefM,
                LenM,
                al_cons(xa_air_mk_blk(-1, (al_str(xa_air_blk_name(Blk)) ++ Sfx), Nps, Nis, Ntm, Nat), Acc)
            )
    end.

% local
% -spec xa_air_r3wg_mark_cold(list(), integer(), integer(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r3wg_mark_cold(Blocks, B, Nb, B0, Hb, HIs, Dset, Nb0, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Nblk = case (B =:= B0) of
                true -> Nb0;
                false -> case (B =:= Hb) of
                    true -> Iv = xa_air_blk_insts(Blk),
                    xa_air_mk_blk(
                        B,
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        xa_air_opt_licm_vec_append(Iv, 0, al_len(Iv), HIs, nil),
                        xa_air_blk_term(Blk),
                        xa_air_blk_attrs(Blk)
                    );
                    false -> case maps:is_key(B, Dset) of
                        true -> At = xa_air_blk_attrs(Blk),
                        xa_air_mk_blk(
                            B,
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            xa_air_blk_insts(Blk),
                            xa_air_blk_term(Blk),
                            case al_truthy(xa_air_v_has_attr_p(At, "cold")) of
                                true -> At;
                                false -> al_cons("cold", At)
                            end
                        );
                        false -> Blk
                    end
                end
            end,
            xa_air_r3wg_mark_cold(Blocks, al_wrap((B + 1)), Nb, B0, Hb, HIs, Dset, Nb0, al_cons(Nblk, Acc))
    end.

% local
xa_air_r3wg_once(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    At = xa_air_fn_attrs(Fn),
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        al_truthy(xa_air_v_has_attr_p(At, "opt-size")) orelse
        al_truthy(xa_air_v_has_attr_p(At, "wproof-body")) orelse
        (Nb < 6) orelse
        (Nb > 2400) orelse
        al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb))) of
        true -> Fn;
        false ->
            Bi = xa_air_fn_blkidx(Fn),
            Vt = xa_air_fn_valtbl(Fn),
            Pri = xa_air_opt_blks_pri(Blocks, Bi),
            Rpo = al_nth(1, Pri),
            Idom = al_nth(2, Pri),
            case (not (xa_list_len(Rpo) =:= Nb)) of
                true -> Fn;
                false ->
                    It = xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}),
                    Sc = xa_air_r1_scan_blks(Blocks, 0, Nb, #{}, #{}, #{}, #{}),
                    LenM = xa_air_bp_objlen_def_blk(Blocks, 0, Nb, Vt, #{}),
                    Hit = xa_air_r3wg_pick(Rpo, Fn, Blocks, Idom, It, al_nth(1, Sc), al_nth(0, Sc), LenM, nil),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> Fn;
                        false ->
                            B0 = al_nth(0, Hit),
                            Sp = al_nth(1, Hit),
                            Base = al_nth(2, Hit),
                            Lim = al_nth(3, Hit),
                            Lk = al_nth(4, Hit),
                            Kmin = al_nth(5, Hit),
                            Kmax = al_nth(6, Hit),
                            Dset = al_nth(7, Hit),
                            Defset = al_nth(9, Hit),
                            BsetN = al_nth(10, Hit),
                            Span = al_wrap((Kmax - Kmin)),
                            Blk0 = al_at(Blocks, B0),
                            B0nm = al_str(xa_air_blk_name(Blk0)),
                            Iv0 = xa_air_blk_insts(Blk0),
                            Snm = xa_air_opt_loop_fresh_blk((B0nm ++ "_wgs"), "", B0, Bi, #{}),
                            Anm = xa_air_opt_loop_fresh_blk("_wg_a", "", B0, Vt, #{}),
                            Gnm = xa_air_opt_loop_fresh_blk("_wg_g", "", B0, Vt, al_put(#{}, Anm, true)),
                            Dnm = xa_air_opt_loop_fresh_blk("_wg_d", "", B0, Vt, al_put(al_put(#{}, Anm, true), Gnm, true)),
                            Lnm = xa_air_opt_loop_fresh_blk(
                                "_wg_l",
                                "",
                                B0,
                                Vt,
                                al_put(al_put(al_put(#{}, Anm, true), Gnm, true), Dnm, true)
                            ),
                            Cnm = xa_air_opt_loop_fresh_blk(
                                "_wg_c",
                                "",
                                B0,
                                Vt,
                                al_put(al_put(al_put(al_put(#{}, Anm, true), Gnm, true), Dnm, true), Lnm, true)
                            ),
                            Vt1 = al_put(al_put(al_put(al_put(al_put(Vt, Anm, true), Gnm, true), Dnm, true), Lnm, true), Cnm, true),
                            Bi1 = al_put(Bi, Snm, true),
                            Sfx = xa_air_r2_pick_sfx("_wgf", maps:keys(Defset), maps:keys(BsetN), Vt1, Bi1, 0),
                            Vren = xa_air_r2u_build_vren(maps:keys(Defset), Sfx, #{}),
                            Fnm = (B0nm ++ Sfx),
                            AOp = case (Kmin =:= 0) of
                                true -> [var, Base];
                                false -> [var, Anm]
                            end,
                            AIs = case (Kmin =:= 0) of
                                true -> nil;
                                false -> [xa_air_mk_inst([[Anm, "i64"]], "l.add", [[var, Base], ['imm-i', Kmin]], nil, nil, nil)]
                            end,
                            IsImm = (xa_air_v_op_tag(Lim) =:= 'imm-i'),
                            LOp = case al_truthy(IsImm) of
                                true -> [
                                    'imm-i',
                                    case (xa_air_v_op_arg1(Lim) >= Span) of
                                        true -> al_wrap((xa_air_v_op_arg1(Lim) - Span));
                                        false -> 0
                                    end
                                ];
                                false -> case (Span =:= 0) of
                                    true -> Lim;
                                    false -> [var, Lnm]
                                end
                            end,
                            LIs = case (al_truthy(IsImm) orelse (Span =:= 0)) of
                                true -> nil;
                                false ->
                                    [
                                        xa_air_mk_inst([[Gnm, "b1"]], "l.uge", [Lim, ['imm-i', Span]], nil, nil, nil),
                                        xa_air_mk_inst([[Dnm, "i64"]], "l.sub", [Lim, ['imm-i', Span]], nil, nil, nil),
                                        xa_air_mk_inst([[Lnm, "i64"]], "l.select", [[var, Gnm], [var, Dnm], ['imm-i', 0]], nil, nil, nil)
                                    ]
                            end,
                            Lp = case ((not (LIs =:= nil orelse LIs =:= [])) andalso (xa_air_v_op_tag(Lim) =:= var)) of
                                true -> maps:get(xa_air_v_op_arg1(Lim), al_nth(1, Sc), nil);
                                false -> nil
                            end,
                            Hb = case ((not (Lp =:= nil orelse Lp =:= [])) andalso
                                (not (al_car(Lp) =:= B0)) andalso
                                (not maps:is_key(al_car(Lp), Dset)) andalso
                                al_truthy(xa_air_r1_dom_p(al_car(Lp), B0, Idom, Nb))) of
                                true -> al_car(Lp);
                                false -> -1
                            end,
                            B0Lis = case (Hb >= 0) of
                                true -> nil;
                                false -> LIs
                            end,
                            CIs = [xa_air_mk_inst([[Cnm, "b1"]], "l.ult", [AOp, LOp], nil, nil, nil)],
                            PreIs = lists:reverse(xa_air_opt_gvn_prefix(Iv0, 0, Sp, nil)),
                            Nb0 = xa_air_mk_blk(
                                B0,
                                xa_air_blk_name(Blk0),
                                xa_air_blk_params(Blk0),
                                xa_air_list_to_vec(xa_append_fast(PreIs, xa_append_fast(AIs, xa_append_fast(B0Lis, CIs)))),
                                xa_air_mk_term("br", [[var, Cnm], ['blk-ref', Fnm, nil], ['blk-ref', Snm, nil]], nil, nil),
                                al_cons("r3wg-done", xa_air_blk_attrs(Blk0))
                            ),
                            Sblk = xa_air_mk_blk(
                                -1,
                                Snm,
                                nil,
                                xa_air_r1_vec_slice(Iv0, Sp, al_len(Iv0), nil),
                                xa_air_blk_term(Blk0),
                                ["cold" | al_cons("r3wg-done", xa_air_blk_attrs(Blk0))]
                            ),
                            Fblks = xa_air_r3wg_clone_blks(
                                maps:keys(Dset),
                                B0,
                                Sp,
                                Blocks,
                                Vren,
                                BsetN,
                                Sfx,
                                Base,
                                Lk,
                                Kmin,
                                Kmax,
                                al_nth(0, Sc),
                                LenM,
                                nil
                            ),
                            Blks1 = xa_air_r3wg_mark_cold(Blocks, 0, Nb, B0, Hb, LIs, Dset, Nb0, nil),
                            Blks2 = xa_air_opt_l_append_blks(Blks1, 0, Nb, al_cons(Sblk, Fblks), nil),
                            xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, Blks2))
                    end
            end
    end.

% local
% -spec xa_air_r3wg_rounds(any(), integer()) -> any().
xa_air_r3wg_rounds(Fn, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            F1 = xa_air_r3wg_once(Fn),
            case (F1 =:= Fn) of
                true -> Fn;
                false -> xa_air_r3wg_rounds(F1, al_wrap((Rem - 1)))
            end
    end.

xa_air_opt_r3_win_guard_fn(Fn) ->
    xa_air_r3wg_rounds(Fn, 8).

%% Multi-latch fixnum unbox, state-split, monotone-IV/arena BCE, and len-sub hoist.
%% Collect `var -> (dom-bid ...)` where dominating `l.ult`/`l.ule` on `len-m` proves `|var| < 2^56`.
% local
% -spec xa_air_r3us_domw(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r3us_domw(Blocks, B, Nb, Bi, Pc, DefM, LenM, Dm) ->
    case (B >= Nb) of
        true -> Dm;
        false ->
            Tm = xa_air_blk_term(al_at(Blocks, B)),
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            Okb = ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (al_str(xa_air_term_op(Tm)) =:= "br") andalso
                (xa_list_len(Tas) >= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')),
            Ci = case al_truthy(Okb) of
                true -> maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), DefM, nil);
                false -> nil
            end,
            Cop = case (Ci =:= nil orelse Ci =:= []) of
                true -> "";
                false -> al_str(xa_air_inst_op(Ci))
            end,
            Cas = case ((Cop =:= "l.ult") orelse (Cop =:= "l.ule")) of
                true -> xa_air_inst_args(Ci);
                false -> nil
            end,
            Ok = ((xa_list_len(Cas) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Cas)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_nth(1, Cas)), LenM)),
            Tid = case al_truthy(Ok) of
                true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil);
                false -> nil
            end,
            Xv = case al_truthy(Ok) of
                true -> xa_air_v_op_arg1(al_nth(0, Cas));
                false -> ""
            end,
            Tpc = case (Tid =:= nil orelse Tid =:= []) of
                true -> 0;
                false -> maps:get(Tid, Pc, nil)
            end,
            Hit = case al_truthy(Ok) of
                true ->
                    ((not (Tid =:= nil orelse Tid =:= [])) andalso
                        ((Tpc =:= 1) orelse
                            ((Cop =:= "l.ult") andalso
                                (Tpc =:= 2) andalso
                                (not al_null(xa_air_r3wc_match(B, Blocks, Bi, Pc, DefM, LenM, #{}))))));
                false -> nil
            end,
            xa_air_r3us_domw(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Bi,
                Pc,
                DefM,
                LenM,
                case al_truthy(Hit) of
                    true -> al_put(Dm, Xv, al_cons(Tid, maps:get(Xv, Dm, nil)));
                    false -> Dm
                end
            )
    end.

%% Propagate `dom-w` backward from `l.add/l.sub x (imm-i c)` (`|c| <= 1024`) and `(l.sar (l.add/l.sub b0_fix (l.shl x 3)) 3)` (only when `sw0[x] <= 61`).
% local
xa_air_r3us_domw_add(Ks, Dm0, DefM, ShlM, Sw0, Vt, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            Ins = maps:get(K, DefM, nil),
            Op = case (Ins =:= nil orelse Ins =:= []) of
                true -> "";
                false -> al_str(xa_air_inst_op(Ins))
            end,
            As = case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false -> xa_air_inst_args(Ins)
            end,
            X0 = case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) >= -1024) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =< 1024)) of
                true -> xa_air_v_op_arg1(al_nth(0, As));
                false -> case ((Op =:= "l.sar") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (al_nth(1, As) =:= ['imm-i', 3]) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var)) of
                    true -> Ai = maps:get(xa_air_v_op_arg1(al_nth(0, As)), DefM, nil),
                    Aop = case (Ai =:= nil orelse Ai =:= []) of
                        true -> "";
                        false -> al_str(xa_air_inst_op(Ai))
                    end,
                    Aas = case (Ai =:= nil orelse Ai =:= []) of
                        true -> nil;
                        false -> xa_air_inst_args(Ai)
                    end,
                    case (not (((Aop =:= "l.add") orelse (Aop =:= "l.sub")) andalso
                        (xa_list_len(Aas) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, Aas)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, Aas)) =:= var))) of
                        true -> nil;
                        false ->
                            V0 = xa_air_v_op_arg1(al_nth(0, Aas)),
                            V1 = xa_air_v_op_arg1(al_nth(1, Aas)),
                            S0 = maps:get(V0, ShlM, nil),
                            S1 = maps:get(V1, ShlM, nil),
                            Cand = case ((not (S1 =:= nil orelse S1 =:= [])) andalso al_truthy(xa_air_r3us_b54_p(V0, DefM, Vt))) of
                                true -> S1;
                                false -> case ((not (S0 =:= nil orelse S0 =:= [])) andalso al_truthy(xa_air_r3us_b54_p(V1, DefM, Vt))) of
                                    true -> S0;
                                    false -> nil
                                end
                            end,
                            Cw = case (Cand =:= nil orelse Cand =:= []) of
                                true -> nil;
                                false -> maps:get(Cand, Sw0, nil)
                            end,
                            case ((not (Cw =:= nil orelse Cw =:= [])) andalso (Cw =< 61)) of
                                true -> Cand;
                                false -> nil
                            end
                    end;
                    false -> nil
                end
            end,
            xa_air_r3us_domw_add(
                al_cdr(Ks),
                Dm0,
                DefM,
                ShlM,
                Sw0,
                Vt,
                case (not (X0 =:= nil orelse X0 =:= [])) of
                    true -> al_put(Acc, X0, xa_append_fast(maps:get(K, Dm0, nil), maps:get(X0, Acc, nil)));
                    false -> Acc
                end
            )
    end.

%% True when `v` is `(l.val.bits p)` for a fixnum `p` with range in `[-2^54, 2^54 - 1]`.
% local
xa_air_r3us_b54_p(V, DefM, Vt) ->
    Ins = maps:get(V, DefM, nil),
    As = case ((not (Ins =:= nil orelse Ins =:= [])) andalso (al_str(xa_air_inst_op(Ins)) =:= "l.val.bits")) of
        true -> xa_air_inst_args(Ins);
        false -> nil
    end,
    case (xa_list_len(As) =:= 1) of
        true ->
            case (xa_air_v_op_tag(al_car(As)) =:= var) of
                true ->
                    begin
                        Fs = xa_air_v_val_facts(xa_air_v_op_arg1(al_car(As)), Vt),
                        Rg = case al_truthy(xa_air_v_has_fact_p(Fs, "fix")) of
                            true -> xa_air_opt_bw_range_fact(Fs);
                            false -> nil
                        end,
                        ((is_list(Rg) andalso Rg =/= []) andalso
                            (al_car(Rg) >= -18014398509481984) andalso
                            (al_cdr(Rg) =< 18014398509481983))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True if any block id in `bs` dominates `b`.
% local
% -spec xa_air_r3us_any_dom_p(any(), integer(), any(), integer()) -> any().
xa_air_r3us_any_dom_p(Bs, B, Idom, Nb) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_r1_dom_p(al_car(Bs), B, Idom, Nb)) of
            true -> true;
            false -> xa_air_r3us_any_dom_p(al_cdr(Bs), B, Idom, Nb)
        end
    end.

%% Signed bit-width of operand `op` at block `b` (`<= 58` means `|op| < 2^57`).
% local
% -spec xa_air_r3us_sw_at(any(), integer(), any(), any(), any(), integer()) -> integer().
xa_air_r3us_sw_at(Op, B, SwM, DomW, Idom, Nb) ->
    Tg = xa_air_v_op_tag(Op),
    case (Tg =:= 'imm-i') of
        true -> K = xa_air_v_op_arg1(Op),
        case (not (is_number(K) andalso (not is_float(K)))) of
            true -> 64;
            false -> case ((K >= -2147483648) andalso (K =< 2147483647)) of
                true -> 32;
                false -> case ((K >= -72057594037927936) andalso (K =< 72057594037927935)) of
                    true -> 57;
                    false -> case ((K >= -576460752303423488) andalso (K =< 576460752303423487)) of
                        true -> 61;
                        false -> 64
                    end
                end
            end
        end;
        false -> case (Tg =:= var) of
            true -> Vn = xa_air_v_op_arg1(Op),
            W0 = maps:get(Vn, SwM, nil),
            W1 = case (W0 =:= nil orelse W0 =:= []) of
                true -> 64;
                false -> W0
            end,
            case ((W1 > 57) andalso al_truthy(xa_air_r3us_any_dom_p(maps:get(Vn, DomW, nil), B, Idom, Nb))) of
                true -> 57;
                false -> W1
            end;
            false -> 64
        end
    end.

%% Signed bit-width of instruction `ins` at block `b`.
% local
% -spec xa_air_r3us_inst_sw(any(), integer(), any(), any(), any(), integer(), any(), any(), any()) -> integer().
xa_air_r3us_inst_sw(Ins, B, SwM, DomW, Idom, Nb, DefM, LenM, Vt) ->
    Op = al_str(xa_air_inst_op(Ins)),
    As = xa_air_inst_args(Ins),
    Ds = xa_air_inst_dsts(Ins),
    case ((is_list(Ds) andalso Ds =/= []) andalso maps:is_key(xa_air_v_dst_name(al_car(Ds)), LenM)) of
        true -> 57;
        false -> case ((Op =:= "l.sext") andalso
            (xa_list_len(As) =:= 2) andalso
            (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
            true -> St = al_str(xa_air_v_val_type(xa_air_v_op_arg1(al_nth(1, As)), Vt)),
            case ((St =:= "i32") orelse (St =:= "i16") orelse (St =:= "i8")) of
                true -> 32;
                false -> 64
            end;
            false -> case ((Op =:= "l.zext") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                true -> St_1 = al_str(xa_air_v_val_type(xa_air_v_op_arg1(al_nth(1, As)), Vt)),
                case ((St_1 =:= "i16") orelse (St_1 =:= "i8")) of
                    true -> 17;
                    false -> 64
                end;
                false -> case ((Op =:= "l.sar") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) of
                    true -> S = xa_air_v_op_arg1(al_nth(1, As)),
                    case ((S =:= 3) andalso (xa_air_v_op_tag(al_nth(0, As)) =:= var)) of
                        true -> Vi = maps:get(xa_air_v_op_arg1(al_nth(0, As)), DefM, nil),
                        Vop = case (Vi =:= nil orelse Vi =:= []) of
                            true -> "";
                            false -> al_str(xa_air_inst_op(Vi))
                        end,
                        Vas = case (Vi =:= nil orelse Vi =:= []) of
                            true -> nil;
                            false -> xa_air_inst_args(Vi)
                        end,
                        case ((Vop =:= "l.val.bits") andalso
                            (is_list(Vas) andalso Vas =/= []) andalso
                            (xa_air_v_op_tag(al_car(Vas)) =:= var)) of
                            true -> Rg = xa_air_opt_bw_range_fact(xa_air_v_val_facts(xa_air_v_op_arg1(al_car(Vas)), Vt)),
                            case ((is_list(Rg) andalso Rg =/= []) andalso
                                (al_car(Rg) >= -18014398509481984) andalso
                                (al_cdr(Rg) =< 18014398509481983)) of
                                true -> 55;
                                false -> 61
                            end;
                            false -> case (((Vop =:= "l.add") orelse (Vop =:= "l.sub")) andalso
                                (xa_list_len(Vas) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, Vas)) =:= var) andalso
                                (xa_air_v_op_tag(al_nth(1, Vas)) =:= 'imm-i')) of
                                true -> Si = maps:get(xa_air_v_op_arg1(al_nth(0, Vas)), DefM, nil),
                                Sas = case ((not (Si =:= nil orelse Si =:= [])) andalso (al_str(xa_air_inst_op(Si)) =:= "l.shl")) of
                                    true -> xa_air_inst_args(Si);
                                    false -> nil
                                end,
                                C8 = xa_air_v_op_arg1(al_nth(1, Vas)),
                                case ((xa_list_len(Sas) =:= 2) andalso
                                    (al_nth(1, Sas) =:= ['imm-i', 3]) andalso
                                    al_truthy(xa_air_s3_fixnum_p(C8)) andalso
                                    (C8 >= -8192) andalso
                                    (C8 =< 8192) andalso
                                    (xa_air_r3us_sw_at(al_nth(0, Sas), B, SwM, DomW, Idom, Nb) =< 57)) of
                                    true -> 58;
                                    false -> 61
                                end;
                                false -> 61
                            end
                        end;
                        false -> case (al_truthy(xa_air_s3_fixnum_p(S)) andalso (S >= 3) andalso (S =< 60)) of
                            true -> al_wrap((64 - S));
                            false -> case (al_truthy(xa_air_s3_fixnum_p(S)) andalso (S >= 1) andalso (S =< 2)) of
                                true -> W0 = xa_air_r3us_sw_at(al_nth(0, As), B, SwM, DomW, Idom, Nb),
                                case (W0 =< S) of
                                    true -> 1;
                                    false -> al_wrap((W0 - S))
                                end;
                                false -> 64
                            end
                        end
                    end;
                    false -> case ((Op =:= "l.and") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) of
                        true -> M = xa_air_v_op_arg1(al_nth(1, As)),
                        case (is_number(M) andalso (not is_float(M)) andalso (M >= 0) andalso (M =< 2147483647)) of
                            true -> 32;
                            false -> case (is_number(M) andalso (not is_float(M)) andalso (M >= 0) andalso (M =< 1152921504606846975)) of
                                true -> 61;
                                false -> case (M =:= -8) of
                                    true -> xa_air_r3us_sw_at(al_nth(0, As), B, SwM, DomW, Idom, Nb);
                                    false -> 64
                                end
                            end
                        end;
                        false -> case (((Op =:= "l.xor") orelse (Op =:= "l.or")) andalso (xa_list_len(As) =:= 2)) of
                            true -> W0_1 = xa_air_r3us_sw_at(al_nth(0, As), B, SwM, DomW, Idom, Nb),
                            W1 = xa_air_r3us_sw_at(al_nth(1, As), B, SwM, DomW, Idom, Nb),
                            case (W0_1 > W1) of
                                true -> W0_1;
                                false -> W1
                            end;
                            false -> case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso (xa_list_len(As) =:= 2)) of
                                true -> W0_2 = xa_air_r3us_sw_at(al_nth(0, As), B, SwM, DomW, Idom, Nb),
                                W1_1 = xa_air_r3us_sw_at(al_nth(1, As), B, SwM, DomW, Idom, Nb),
                                Wm = case (W0_2 > W1_1) of
                                    true -> W0_2;
                                    false -> W1_1
                                end,
                                case (Wm >= 63) of
                                    true -> 64;
                                    false -> al_wrap((Wm + 1))
                                end;
                                false -> case ((Op =:= "l.shl") andalso
                                    (xa_list_len(As) =:= 2) andalso
                                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                                    (xa_air_v_op_arg1(al_nth(1, As)) >= 0) andalso
                                    (xa_air_v_op_arg1(al_nth(1, As)) =< 60)) of
                                    true -> W = al_wrap((xa_air_r3us_sw_at(al_nth(0, As), B, SwM, DomW, Idom, Nb) + xa_air_v_op_arg1(al_nth(1, As)))),
                                    case (W > 64) of
                                        true -> 64;
                                        false -> W
                                    end;
                                    false -> 64
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Propagate signed bit-widths across all block params and instructions.
% local
% -spec xa_air_r3us_sw_pass(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3us_sw_pass(Blocks, B, Nb, SwM, DomW, Idom, DefM, LenM, Vt) ->
    case (B >= Nb) of
        true -> SwM;
        false ->
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            S1 = case (B =:= 0) of
                true -> SwM;
                false ->
                    xa_air_r3us_sw_ps(
                        xa_air_blk_params(Blk),
                        0,
                        al_str(xa_air_blk_name(Blk)),
                        Blocks,
                        Nb,
                        SwM,
                        DomW,
                        Idom
                    )
            end,
            xa_air_r3us_sw_pass(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_r3us_sw_is(Iv, 0, al_len(Iv), B, S1, DomW, Idom, Nb, DefM, LenM, Vt),
                DomW,
                Idom,
                DefM,
                LenM,
                Vt
            )
    end.

%% Update `sw-m` for `i64` block params of `bname`.
% local
% -spec xa_air_r3us_sw_ps(any(), integer(), any(), list(), integer(), any(), any(), any()) -> any().
xa_air_r3us_sw_ps(Ps, J, Bname, Blocks, Nb, SwM, DomW, Idom) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> SwM;
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            W = case (al_str(xa_air_v_param_type(P)) =:= "i64") of
                true ->
                    xa_air_r3us_eds_maxw(
                        xa_air_uiv2_edges(Blocks, 0, Nb, Bname, J, nil),
                        Pn,
                        SwM,
                        DomW,
                        Idom,
                        Nb,
                        1,
                        nil
                    );
                false -> 64
            end,
            xa_air_r3us_sw_ps(
                al_cdr(Ps),
                al_wrap((J + 1)),
                Bname,
                Blocks,
                Nb,
                case (W < 64) of
                    true -> al_put(SwM, Pn, W);
                    false -> SwM
                end,
                DomW,
                Idom
            )
    end.

%% Max signed width across non-self incoming edges to `pn`.
% local
% -spec xa_air_r3us_eds_maxw(any(), any(), any(), any(), any(), integer(), integer(), any()) -> any().
xa_air_r3us_eds_maxw(Eds, Pn, SwM, DomW, Idom, Nb, Mw, Got) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true -> case al_truthy(Got) of
            true -> Mw;
            false -> 64
        end;
        false -> case ((xa_air_v_op_tag(al_cdr(al_car(Eds))) =:= var) andalso
            (xa_air_v_op_arg1(al_cdr(al_car(Eds))) =:= Pn)) of
            true -> xa_air_r3us_eds_maxw(al_cdr(Eds), Pn, SwM, DomW, Idom, Nb, Mw, Got);
            false -> W = xa_air_r3us_sw_at(al_cdr(al_car(Eds)), al_car(al_car(Eds)), SwM, DomW, Idom, Nb),
            xa_air_r3us_eds_maxw(
                al_cdr(Eds),
                Pn,
                SwM,
                DomW,
                Idom,
                Nb,
                case (W > Mw) of
                    true -> W;
                    false -> Mw
                end,
                true
            )
        end
    end.

%% Update `sw-m` for `i64` instructions in block `b`.
% local
% -spec xa_air_r3us_sw_is(list(), integer(), integer(), integer(), any(), any(), any(), integer(), any(), any(), any()) -> any().
xa_air_r3us_sw_is(Iv, I, N, B, SwM, DomW, Idom, Nb, DefM, LenM, Vt) ->
    case (I >= N) of
        true -> SwM;
        false ->
            Ins = al_at(Iv, I),
            Ds = xa_air_inst_dsts(Ins),
            W = case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "i64")) of
                true -> xa_air_r3us_inst_sw(Ins, B, SwM, DomW, Idom, Nb, DefM, LenM, Vt);
                false -> 64
            end,
            xa_air_r3us_sw_is(
                Iv,
                al_wrap((I + 1)),
                N,
                B,
                case (W < 64) of
                    true -> al_put(SwM, xa_air_v_dst_name(al_car(Ds)), W);
                    false -> SwM
                end,
                DomW,
                Idom,
                Nb,
                DefM,
                LenM,
                Vt
            )
    end.

%% Collect `d -> x` for every `(= d (l.shl (var x) (i 3)))` across `blocks`.
% local
% -spec xa_air_r3us_shl3(list(), integer(), integer(), any()) -> any().
xa_air_r3us_shl3(Blocks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            xa_air_r3us_shl3(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_r3us_shl3_is(
                    xa_air_blk_insts(al_at(Blocks, B)),
                    0,
                    al_len(xa_air_blk_insts(al_at(Blocks, B))),
                    "l.shl",
                    nil,
                    M
                )
            )
    end.

%% Scan `iv[i..n)` for `(want (var x) (i 3))` (`rev` maps `x -> d`, else `d -> x`).
% local
% -spec xa_air_r3us_shl3_is(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3us_shl3_is(Iv, I, N, Want, Rev, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Iv, I),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            Ok = ((al_str(xa_air_inst_op(Ins)) =:= Want) andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (al_nth(1, As) =:= ['imm-i', 3])),
            xa_air_r3us_shl3_is(
                Iv,
                al_wrap((I + 1)),
                N,
                Want,
                Rev,
                case al_truthy(Ok) of
                    true ->
                        case al_truthy(Rev) of
                            true -> al_put(M, xa_air_v_op_arg1(al_nth(0, As)), xa_air_v_dst_name(al_car(Ds)));
                            false -> al_put(M, xa_air_v_dst_name(al_car(Ds)), xa_air_v_op_arg1(al_nth(0, As)))
                        end;
                    false -> M
                end
            )
    end.

%% Seed entry-invariant `(l.sar v (i 3))` right after `v` in non-loop block 0 (reusing only an immediately adjacent `l.sar`).
% local
% -spec xa_air_r3us_b0_seed(list(), integer(), integer(), any(), any(), integer(), any(), any(), any()) -> any().
xa_air_r3us_b0_seed(Iv, I, N, DefM, Vt, Tid, ShlM, SwM, Acc) ->
    case (I >= N) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), ShlM, SwM, Tid];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            One = ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))),
            Dn = case al_truthy(One) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> ""
            end,
            W = case (not al_truthy(One)) of
                true -> 64;
                false -> case ((Op =:= "l.and") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) of
                    true -> M = xa_air_v_op_arg1(al_nth(1, As)),
                    case (is_number(M) andalso
                        (not is_float(M)) andalso
                        (M >= 0) andalso
                        (M =< 2147483640) andalso
                        (al_mod(M, 8) == 0)) of
                        true -> 29;
                        false -> case ((M =:= -8) andalso (xa_air_v_op_tag(al_nth(0, As)) =:= var)) of
                            true -> Ai = maps:get(xa_air_v_op_arg1(al_nth(0, As)), DefM, nil),
                            Aas = case ((not (Ai =:= nil orelse Ai =:= [])) andalso (al_str(xa_air_inst_op(Ai)) =:= "l.sar")) of
                                true -> xa_air_inst_args(Ai);
                                false -> nil
                            end,
                            S = case ((xa_list_len(Aas) =:= 2) andalso (xa_air_v_op_tag(al_nth(1, Aas)) =:= 'imm-i')) of
                                true -> xa_air_v_op_arg1(al_nth(1, Aas));
                                false -> 0
                            end,
                            case (al_truthy(xa_air_s3_fixnum_p(S)) andalso (S >= 10) andalso (S =< 56)) of
                                true -> al_wrap((61 - S));
                                false -> 64
                            end;
                            false -> 64
                        end
                    end;
                    false -> case ((Op =:= "l.val.bits") andalso
                        (xa_list_len(As) =:= 1) andalso
                        (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                        al_truthy(xa_air_r3us_b54_p(Dn, DefM, Vt))) of
                        true -> 55;
                        false -> 64
                    end
                end
            end,
            Nx = case ((W =< 55) andalso (al_wrap((I + 1)) < N)) of
                true -> al_at(Iv, al_wrap((I + 1)));
                false -> nil
            end,
            NxDs = case (Nx =:= nil orelse Nx =:= []) of
                true -> nil;
                false -> xa_air_inst_dsts(Nx)
            end,
            Adj = case ((not (Nx =:= nil orelse Nx =:= [])) andalso
                (al_str(xa_air_inst_op(Nx)) =:= "l.sar") andalso
                (is_list(NxDs) andalso NxDs =/= []) andalso
                al_null(al_cdr(NxDs)) andalso
                (xa_air_inst_args(Nx) =:= [[var, Dn], ['imm-i', 3]])) of
                true -> xa_air_v_dst_name(al_car(NxDs));
                false -> nil
            end,
            case (W > 55) of
                true -> xa_air_r3us_b0_seed(Iv, al_wrap((I + 1)), N, DefM, Vt, Tid, ShlM, SwM, al_cons(Ins, Acc));
                false -> case (not (Adj =:= nil orelse Adj =:= [])) of
                    true -> xa_air_r3us_b0_seed(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        DefM,
                        Vt,
                        Tid,
                        al_put(ShlM, Dn, Adj),
                        al_put(SwM, Adj, W),
                        al_cons(Ins, Acc)
                    );
                    false -> Fv = xa_air_opt_fresh_var("_us0_", Tid, Vt),
                    Un = al_car(Fv),
                    xa_air_r3us_b0_seed(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        DefM,
                        al_put(Vt, Un, true),
                        al_cdr(Fv),
                        al_put(ShlM, Dn, Un),
                        al_put(SwM, Un, W),
                        [xa_air_mk_inst([[Un, "i64"]], "l.sar", [[var, Dn], ['imm-i', 3]], nil, xa_air_inst_src(Ins), nil) | al_cons(Ins, Acc)]
                    )
                end
            end
    end.

%% Unwrap `shl3`-tagged operand `op` to `(untagged-op . is-shl3-var)` when signed width at `b` is `<= maxw`.
% local
% -spec xa_air_r3us_unwrap(any(), integer(), integer(), any(), any(), any(), any(), integer()) -> any().
xa_air_r3us_unwrap(Op, B, Maxw, Shl3M, SwM, DomW, Idom, Nb) ->
    Tg = xa_air_v_op_tag(Op),
    case (Tg =:= var) of
        true -> X = maps:get(xa_air_v_op_arg1(Op), Shl3M, nil),
        case ((not (X =:= nil orelse X =:= [])) andalso
            (xa_air_r3us_sw_at([var, X], B, SwM, DomW, Idom, Nb) =< Maxw)) of
            true -> al_cons([var, X], true);
            false -> nil
        end;
        false -> case (Tg =:= 'imm-i') of
            true -> K8 = xa_air_v_op_arg1(Op),
            case (is_number(K8) andalso
                (not is_float(K8)) andalso
                (al_mod(K8, 8) == 0) andalso
                (K8 >= -4611686018427387904) andalso
                (K8 =< 4611686018427387903)) of
                true ->
                    K = al_div(K8, 8),
                    case ((Maxw >= 61) orelse ((K >= -72057594037927936) andalso (K =< 72057594037927935))) of
                        true -> [['imm-i', K]];
                        false -> nil
                    end;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Rewrite `shl3`-wrapped `l.sar 3`, singleton `(range k k)` unbox, `l.and`, and compares (never emitting new `l.shl 3`).
% local
% -spec xa_air_r3us_rw_is(list(), integer(), integer(), integer(), any(), any(), any(), any(), any(), integer(), any(), integer(), any(), any(), any()) -> any().
xa_air_r3us_rw_is(Iv, I, N, B, Shl3M, DefM, SwM, DomW, Idom, Nb, Vt, Tid, Sm, Acc, Chg) ->
    case (I >= N) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), Sm, Tid, Chg];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            One = ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                al_null(xa_air_inst_facts(Ins))),
            Dn = case al_truthy(One) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> ""
            end,
            Src = xa_air_inst_src(Ins),
            case (al_truthy(One) andalso
                (Op =:= "l.sar") andalso
                (xa_list_len(As) =:= 2) andalso
                (al_nth(1, As) =:= ['imm-i', 3]) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var)) of
                true -> V = xa_air_v_op_arg1(al_nth(0, As)),
                Ux = xa_air_r3us_unwrap(al_nth(0, As), B, 61, Shl3M, SwM, DomW, Idom, Nb),
                case ((not (Ux =:= nil orelse Ux =:= [])) andalso
                    al_truthy(al_cdr(Ux)) andalso
                    (not (xa_air_v_op_arg1(al_car(Ux)) =:= Dn))) of
                    true ->
                        xa_air_r3us_rw_is(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            B,
                            Shl3M,
                            DefM,
                            SwM,
                            DomW,
                            Idom,
                            Nb,
                            Vt,
                            Tid,
                            al_put(Sm, Dn, al_car(Ux)),
                            Acc,
                            true
                        );
                    false ->
                        Di = maps:get(V, DefM, nil),
                        Dop = case (Di =:= nil orelse Di =:= []) of
                            true -> "";
                            false -> al_str(xa_air_inst_op(Di))
                        end,
                        Das = case (Di =:= nil orelse Di =:= []) of
                            true -> nil;
                            false -> xa_air_inst_args(Di)
                        end,
                        case ((Dop =:= "l.val.bits") andalso
                            (is_list(Das) andalso Das =/= []) andalso
                            (xa_air_v_op_tag(al_car(Das)) =:= var) andalso
                            al_truthy(begin
                                Fs = xa_air_v_val_facts(xa_air_v_op_arg1(al_car(Das)), Vt),
                                Rg = case al_truthy(xa_air_v_has_fact_p(Fs, "fix")) of
                                    true -> xa_air_opt_bw_range_fact(Fs);
                                    false -> nil
                                end,
                                case (is_list(Rg) andalso Rg =/= []) of
                                    true ->
                                        case (al_car(Rg) =:= al_cdr(Rg)) of true -> xa_air_s3_fixnum_p(al_car(Rg)); false -> nil end;
                                    false -> nil
                                end
                            end)) of
                            true -> xa_air_r3us_rw_is(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                B,
                                Shl3M,
                                DefM,
                                SwM,
                                DomW,
                                Idom,
                                Nb,
                                Vt,
                                Tid,
                                al_put(Sm, Dn, ['imm-i', al_car(xa_air_opt_bw_range_fact(xa_air_v_val_facts(xa_air_v_op_arg1(al_car(Das)), Vt)))]),
                                Acc,
                                true
                            );
                            false -> case ((Dop =:= "l.and") andalso
                                (xa_list_len(Das) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, Das)) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(al_nth(0, Das)), Shl3M) andalso
                                (xa_air_v_op_tag(al_nth(1, Das)) =:= 'imm-i') andalso
                                al_truthy(begin
                                    M = xa_air_v_op_arg1(al_nth(1, Das)),
                                    (is_number(M) andalso
                                        (not is_float(M)) andalso
                                        (M >= 0) andalso
                                        (M =< 1152921504606846975) andalso
                                        (al_mod(M, 8) == 0))
                                end)) of
                                true -> xa_air_r3us_rw_is(
                                    Iv,
                                    al_wrap((I + 1)),
                                    N,
                                    B,
                                    Shl3M,
                                    DefM,
                                    SwM,
                                    DomW,
                                    Idom,
                                    Nb,
                                    Vt,
                                    Tid,
                                    Sm,
                                    al_cons(xa_air_mk_inst(
                                        Ds,
                                        "l.and",
                                        [
                                            [var, maps:get(xa_air_v_op_arg1(al_nth(0, Das)), Shl3M, nil)],
                                            ['imm-i', al_div(xa_air_v_op_arg1(al_nth(1, Das)), 8)]
                                        ],
                                        nil,
                                        Src,
                                        nil
                                    ), Acc),
                                    true
                                );
                                false -> case (((Dop =:= "l.add") orelse (Dop =:= "l.sub")) andalso (xa_list_len(Das) =:= 2)) of
                                    true -> U0 = xa_air_r3us_unwrap(al_nth(0, Das), B, 58, Shl3M, SwM, DomW, Idom, Nb),
                                    U1 = xa_air_r3us_unwrap(al_nth(1, Das), B, 58, Shl3M, SwM, DomW, Idom, Nb),
                                    case ((not (U0 =:= nil orelse U0 =:= [])) andalso
                                        (not (U1 =:= nil orelse U1 =:= [])) andalso
                                        (al_truthy(al_cdr(U0)) orelse al_truthy(al_cdr(U1)))) of
                                        true ->
                                            xa_air_r3us_rw_is(
                                                Iv,
                                                al_wrap((I + 1)),
                                                N,
                                                B,
                                                Shl3M,
                                                DefM,
                                                SwM,
                                                DomW,
                                                Idom,
                                                Nb,
                                                Vt,
                                                Tid,
                                                Sm,
                                                al_cons(xa_air_mk_inst(Ds, Dop, [al_car(U0), al_car(U1)], nil, Src, nil), Acc),
                                                true
                                            );
                                        false ->
                                            xa_air_r3us_rw_is(
                                                Iv,
                                                al_wrap((I + 1)),
                                                N,
                                                B,
                                                Shl3M,
                                                DefM,
                                                SwM,
                                                DomW,
                                                Idom,
                                                Nb,
                                                Vt,
                                                Tid,
                                                Sm,
                                                al_cons(Ins, Acc),
                                                Chg
                                            )
                                    end;
                                    false -> xa_air_r3us_rw_is(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        B,
                                        Shl3M,
                                        DefM,
                                        SwM,
                                        DomW,
                                        Idom,
                                        Nb,
                                        Vt,
                                        Tid,
                                        Sm,
                                        al_cons(Ins, Acc),
                                        Chg
                                    )
                                end
                            end
                        end
                end;
                false -> case (al_truthy(One) andalso
                    ((Op =:= "l.eq") orelse
                        (Op =:= "l.ne") orelse
                        (Op =:= "l.lt") orelse
                        (Op =:= "l.le") orelse
                        (Op =:= "l.gt") orelse
                        (Op =:= "l.ge")) andalso
                    (xa_list_len(As) =:= 2)) of
                    true -> U0_1 = xa_air_r3us_unwrap(al_nth(0, As), B, 61, Shl3M, SwM, DomW, Idom, Nb),
                    U1_1 = xa_air_r3us_unwrap(al_nth(1, As), B, 61, Shl3M, SwM, DomW, Idom, Nb),
                    case ((not (U0_1 =:= nil orelse U0_1 =:= [])) andalso
                        (not (U1_1 =:= nil orelse U1_1 =:= [])) andalso
                        (al_truthy(al_cdr(U0_1)) orelse al_truthy(al_cdr(U1_1)))) of
                        true ->
                            xa_air_r3us_rw_is(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                B,
                                Shl3M,
                                DefM,
                                SwM,
                                DomW,
                                Idom,
                                Nb,
                                Vt,
                                Tid,
                                Sm,
                                al_cons(xa_air_mk_inst(Ds, Op, [al_car(U0_1), al_car(U1_1)], nil, Src, nil), Acc),
                                true
                            );
                        false ->
                            Di_1 = case ((not (U1_1 =:= nil orelse U1_1 =:= [])) andalso (xa_air_v_op_tag(al_nth(0, As)) =:= var)) of
                                true -> maps:get(xa_air_v_op_arg1(al_nth(0, As)), DefM, nil);
                                false -> nil
                            end,
                            Dop_1 = case (Di_1 =:= nil orelse Di_1 =:= []) of
                                true -> "";
                                false -> al_str(xa_air_inst_op(Di_1))
                            end,
                            Das_1 = case (Di_1 =:= nil orelse Di_1 =:= []) of
                                true -> nil;
                                false -> xa_air_inst_args(Di_1)
                            end,
                            A0u = case (((Dop_1 =:= "l.add") orelse (Dop_1 =:= "l.sub")) andalso (xa_list_len(Das_1) =:= 2)) of
                                true -> xa_air_r3us_unwrap(al_nth(0, Das_1), B, 58, Shl3M, SwM, DomW, Idom, Nb);
                                false -> nil
                            end,
                            A1u = case (not (A0u =:= nil orelse A0u =:= [])) of
                                true -> xa_air_r3us_unwrap(al_nth(1, Das_1), B, 58, Shl3M, SwM, DomW, Idom, Nb);
                                false -> nil
                            end,
                            case ((not (A0u =:= nil orelse A0u =:= [])) andalso
                                (not (A1u =:= nil orelse A1u =:= [])) andalso
                                (al_truthy(al_cdr(A0u)) orelse al_truthy(al_cdr(A1u)))) of
                                true ->
                                    F1 = xa_air_opt_fresh_var("_us_", Tid, Vt),
                                    Tn = al_car(F1),
                                    xa_air_r3us_rw_is(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        B,
                                        Shl3M,
                                        DefM,
                                        SwM,
                                        DomW,
                                        Idom,
                                        Nb,
                                        al_put(Vt, Tn, true),
                                        al_cdr(F1),
                                        Sm,
                                        [xa_air_mk_inst(Ds, Op, [[var, Tn], al_car(U1_1)], nil, Src, nil) | al_cons(xa_air_mk_inst([[Tn, "i64"]], Dop_1, [al_car(A0u), al_car(A1u)], nil, Src, nil), Acc)],
                                        true
                                    );
                                false ->
                                    xa_air_r3us_rw_is(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        B,
                                        Shl3M,
                                        DefM,
                                        SwM,
                                        DomW,
                                        Idom,
                                        Nb,
                                        Vt,
                                        Tid,
                                        Sm,
                                        al_cons(Ins, Acc),
                                        Chg
                                    )
                            end
                    end;
                    false -> xa_air_r3us_rw_is(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        B,
                        Shl3M,
                        DefM,
                        SwM,
                        DomW,
                        Idom,
                        Nb,
                        Vt,
                        Tid,
                        Sm,
                        al_cons(Ins, Acc),
                        Chg
                    )
                end
            end
    end.

%% Apply `xa-air-r3us-rw-is` across all blocks of `fn`.
% local
% -spec xa_air_r3us_rw_blks(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), integer(), any(), any(), any()) -> any().
xa_air_r3us_rw_blks(Blocks, B, Nb, Shl3M, DefM, SwM, DomW, Idom, Vt, Tid, Sm, Acc, Chg) ->
    case (B >= Nb) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), Sm, Chg];
        false ->
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_r3us_rw_is(Iv, 0, al_len(Iv), B, Shl3M, DefM, SwM, DomW, Idom, Nb, Vt, Tid, Sm, nil, nil),
            xa_air_r3us_rw_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Shl3M,
                DefM,
                SwM,
                DomW,
                Idom,
                Vt,
                al_nth(2, R),
                al_nth(1, R),
                al_cons(case al_truthy(al_nth(3, R)) of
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
                end, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(3, R) end
            )
    end.

%% Run `rem` rounds of 61-bit signed-width-aware `shl3` unwrapping.
% local
% -spec xa_air_r3us_rounds(any(), integer()) -> any().
xa_air_r3us_rounds(Fn, Rem) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Vt = xa_air_fn_valtbl(Fn),
    case ((Rem =< 0) orelse (Nb < 2)) of
        true -> Fn;
        false ->
            Bi = xa_air_fn_blkidx(Fn),
            Idom = al_nth(2, xa_air_opt_blks_pri(Blocks, Bi)),
            Pc = xa_air_opt_l_dp_pred_counts(Blocks, 0, Nb, Bi, #{}),
            DefM = al_nth(0, xa_air_r1_scan_blks(Blocks, 0, Nb, #{}, #{}, #{}, #{})),
            LenM = xa_air_bp_objlen_def_blk(Blocks, 0, Nb, Vt, #{}),
            Shl0 = xa_air_r3us_shl3(Blocks, 0, Nb, #{}),
            Dm0 = xa_air_r3us_domw(Blocks, 0, Nb, Bi, Pc, DefM, LenM, #{}),
            Sw0 = xa_air_r3us_sw_pass(
                Blocks,
                0,
                Nb,
                xa_air_r3us_sw_pass(Blocks, 0, Nb, #{}, Dm0, Idom, DefM, LenM, Vt),
                Dm0,
                Idom,
                DefM,
                LenM,
                Vt
            ),
            Dm1 = xa_air_r3us_domw_add(maps:keys(Dm0), Dm0, DefM, Shl0, Sw0, Vt, Dm0),
            Sw1 = xa_air_r3us_sw_pass(Blocks, 0, Nb, #{}, Dm1, Idom, DefM, LenM, Vt),
            Sw3 = xa_air_r3us_sw_pass(
                Blocks,
                0,
                Nb,
                xa_air_r3us_sw_pass(Blocks, 0, Nb, Sw1, Dm1, Idom, DefM, LenM, Vt),
                Dm1,
                Idom,
                DefM,
                LenM,
                Vt
            ),
            B0 = al_at(Blocks, 0),
            B0iv = xa_air_blk_insts(B0),
            B0sr = case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(B0), "loop-header")) of
                true -> [B0iv, Shl0, Sw3, 0];
                false -> xa_air_r3us_b0_seed(B0iv, 0, al_len(B0iv), DefM, Vt, 0, Shl0, Sw3, nil)
            end,
            Blocks0 = case (al_len(al_nth(0, B0sr)) =:= al_len(B0iv)) of
                true -> Blocks;
                false ->
                    xa_air_r2_apply_edits(
                        Blocks,
                        0,
                        Nb,
                        al_put(#{}, 0, xa_air_mk_blk(
                            0,
                            xa_air_blk_name(B0),
                            xa_air_blk_params(B0),
                            al_nth(0, B0sr),
                            xa_air_blk_term(B0),
                            xa_air_blk_attrs(B0)
                        )),
                        nil
                    )
            end,
            R = xa_air_r3us_rw_blks(
                Blocks0,
                0,
                Nb,
                al_nth(1, B0sr),
                DefM,
                al_nth(2, B0sr),
                Dm1,
                Idom,
                Vt,
                al_nth(3, B0sr),
                #{},
                nil,
                nil
            ),
            case (not al_truthy(al_nth(2, R))) of
                true -> Fn;
                false ->
                    B1 = al_nth(0, R),
                    Sm = al_nth(1, R),
                    F1 = xa_air_opt_l_cfg_dce(
                        xa_air_opt_rebuild_fn(
                            Fn,
                            case (al_len(Sm) =:= 0) of
                                true -> B1;
                                false -> xa_air_opt_apply_subst_blks(B1, 0, Nb, Sm, nil)
                            end
                        )
                    ),
                    case al_truthy(xa_air_opt_loop_fn_ok_p(F1)) of
                        true -> xa_air_r3us_rounds(F1, al_wrap((Rem - 1)));
                        false -> Fn
                    end
            end
    end.

%% Hoist/CSE `(l.val.bits p)` strictly inside pure loop bodies `body` (never across exit calls or safepoints).
% local
xa_air_r3us_hoist_vb_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Bi = xa_air_fn_blkidx(Fn),
    case ((Nb < 3) orelse al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb))) of
        true -> Fn;
        false ->
            Pri = xa_air_opt_blks_pri(Blocks, Bi),
            PredsM = al_nth(0, Pri),
            Rpo = al_nth(1, Pri),
            Idom = al_nth(2, Pri),
            case ((not (xa_list_len(Rpo) =:= Nb)) orelse al_truthy(xa_air_opt_rpo_has_hcase_p(Rpo, Blocks))) of
                true -> Fn;
                false ->
                    Hm = xa_air_opt_licm_backedges(Rpo, Blocks, Bi, Idom, #{}),
                    Rn = xa_air_opt_build_rpo_num(Rpo, 0, #{}),
                    It = xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}),
                    R = xa_air_r3us_hvb_blks(Blocks, 0, Nb, PredsM, Hm, Idom, Rn, It, #{}, #{}, #{}, nil),
                    case (not al_truthy(al_nth(3, R))) of
                        true -> Fn;
                        false ->
                            Nfn = xa_air_opt_rebuild_fn(
                                Fn,
                                xa_air_opt_apply_subst_blks(
                                    xa_air_r3us_hvb_apply(Blocks, 0, Nb, al_nth(0, R), al_nth(1, R), al_nth(2, R), nil),
                                    0,
                                    Nb,
                                    al_nth(1, R),
                                    nil
                                )
                            ),
                            case al_truthy(xa_air_opt_loop_fn_ok_p(Nfn)) of
                                true -> Nfn;
                                false -> Fn
                            end
                    end
            end
    end.

%% Scan pure `loop-header` blocks and collect safepoint-free hoisted/CSE'd `(l.val.bits p)` defs.
% local
% -spec xa_air_r3us_hvb_blks(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3us_hvb_blks(Blocks, H, Nb, PredsM, Hm, Idom, Rn, It, PrepM, SubM, DropM, Chg) ->
    case (H >= Nb) of
        true -> [PrepM, SubM, DropM, Chg];
        false ->
            Blk = al_at(Blocks, H),
            At = xa_air_blk_attrs(Blk),
            Backs = maps:get(H, Hm, nil),
            Body = case ((H > 0) andalso
                (is_list(Backs) andalso Backs =/= []) andalso
                al_truthy(xa_air_v_has_attr_p(At, "loop-header")) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "handler"))) andalso
                (not maps:is_key(al_str(xa_air_blk_name(Blk)), It)) andalso
                al_pairp(xa_air_blk_params(Blk))) of
                true -> xa_air_opt_licm_body_wl(Backs, al_put(#{}, H, true), PredsM, Rn);
                false -> nil
            end,
            case ((Body =:= nil orelse Body =:= []) orelse
                (not al_truthy(xa_air_r3mb_pure_body_p(maps:keys(Body), Blocks)))) of
                true ->
                    xa_air_r3us_hvb_blks(
                        Blocks,
                        al_wrap((H + 1)),
                        Nb,
                        PredsM,
                        Hm,
                        Idom,
                        Rn,
                        It,
                        PrepM,
                        SubM,
                        DropM,
                        Chg
                    );
                false ->
                    R = xa_air_r3us_hvb_ps(xa_air_blk_params(Blk), H, Body, Blocks, Nb, Idom, PrepM, SubM, DropM, Chg),
                    xa_air_r3us_hvb_blks(
                        Blocks,
                        al_wrap((H + 1)),
                        Nb,
                        PredsM,
                        Hm,
                        Idom,
                        Rn,
                        It,
                        al_nth(0, R),
                        al_nth(1, R),
                        al_nth(2, R),
                        al_nth(3, R)
                    )
            end
    end.

%% Collect hoist/CSE entries for each `val (fix)` param of pure header `h` (requires `>= 1` occurrence in `body`).
% local
% -spec xa_air_r3us_hvb_ps(any(), integer(), any(), list(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r3us_hvb_ps(Ps, H, Body, Blocks, Nb, Idom, PrepM, SubM, DropM, Chg) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [PrepM, SubM, DropM, Chg];
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            Ok = case (al_str(xa_air_v_param_type(P)) =:= "val") of
                true ->
                    xa_air_v_has_fact_p(xa_air_v_param_facts(P), "fix");
                false -> nil
            end,
            Dr = case al_truthy(Ok) of
                true -> xa_air_r3us_hvb_find(Blocks, 0, Nb, H, Body, Pn, Idom, nil, nil);
                false -> nil
            end,
            Ds = case (Dr =:= nil orelse Dr =:= []) of
                true -> nil;
                false -> al_car(Dr)
            end,
            case ((Ds =:= nil orelse Ds =:= []) orelse
                (not al_truthy(al_cdr(Dr))) orelse
                (al_null(al_cdr(Ds)) andalso (al_car(al_car(Ds)) =:= H))) of
                true -> xa_air_r3us_hvb_ps(al_cdr(Ps), H, Body, Blocks, Nb, Idom, PrepM, SubM, DropM, Chg);
                false ->
                    Hn = xa_air_r3us_hvb_pick(Ds, H, al_car(Ds)),
                    Kn = al_car(al_cdr(Hn)),
                    Hoist = (not (al_car(Hn) =:= H)),
                    xa_air_r3us_hvb_ps(
                        al_cdr(Ps),
                        H,
                        Body,
                        Blocks,
                        Nb,
                        Idom,
                        case al_truthy(Hoist) of
                            true -> al_put(PrepM, H, al_cons(al_cdr(al_cdr(Hn)), maps:get(H, PrepM, nil)));
                            false -> PrepM
                        end,
                        xa_air_r3us_hvb_subs(Ds, Kn, SubM),
                        case al_truthy(Hoist) of
                            true -> al_put(DropM, Kn, true);
                            false -> DropM
                        end,
                        true
                    )
            end
    end.

%% Find `(l.val.bits pn)` defs strictly inside pure loop `body` blocks dominated by `h`, returning `(defs . any-in-body)`.
% local
% -spec xa_air_r3us_hvb_find(list(), integer(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r3us_hvb_find(Blocks, B, Nb, H, Body, Pn, Idom, Acc, InB) ->
    case (B >= Nb) of
        true -> al_cons(Acc, InB);
        false ->
            Ok = case maps:is_key(B, Body) of true -> xa_air_r1_dom_p(H, B, Idom, Nb); false -> nil end,
            A1 = case al_truthy(Ok) of
                true ->
                    xa_air_r3us_hvb_is(
                        xa_air_blk_insts(al_at(Blocks, B)),
                        0,
                        al_len(xa_air_blk_insts(al_at(Blocks, B))),
                        B,
                        Pn,
                        Acc
                    );
                false -> Acc
            end,
            xa_air_r3us_hvb_find(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                H,
                Body,
                Pn,
                Idom,
                A1,
                case InB of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (A1 =:= Acc)) end
            )
    end.

%% Scan instructions for metadata-free `(l.val.bits pn)`.
% local
% -spec xa_air_r3us_hvb_is(list(), integer(), integer(), integer(), any(), any()) -> any().
xa_air_r3us_hvb_is(Iv, I, N, B, Pn, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Iv, I),
            Ds = xa_air_inst_dsts(Ins),
            Hit = ((al_str(xa_air_inst_op(Ins)) =:= "l.val.bits") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                (xa_air_inst_args(Ins) =:= [[var, Pn]])),
            xa_air_r3us_hvb_is(
                Iv,
                al_wrap((I + 1)),
                N,
                B,
                Pn,
                case al_truthy(Hit) of
                    true -> al_cons([B | al_cons(xa_air_v_dst_name(al_car(Ds)), Ins)], Acc);
                    false -> Acc
                end
            )
    end.

%% Pick `h`'s earliest `(l.val.bits p)` def if present (last match in `ds` since `hvb-is` prepends), else `best`.
% local
% -spec xa_air_r3us_hvb_pick(any(), integer(), any()) -> any().
xa_air_r3us_hvb_pick(Ds, H, Best) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Best;
        false -> case (al_car(al_car(Ds)) =:= H) of
            true -> xa_air_r3us_hvb_pick(al_cdr(Ds), H, al_car(Ds));
            false -> xa_air_r3us_hvb_pick(al_cdr(Ds), H, Best)
        end
    end.

%% Map redundant `(l.val.bits p)` dsts in `ds` to `kn`.
% local
xa_air_r3us_hvb_subs(Ds, Kn, SubM) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> SubM;
        false ->
            Dn = al_car(al_cdr(al_car(Ds))),
            xa_air_r3us_hvb_subs(
                al_cdr(Ds),
                Kn,
                case (Dn =:= Kn) of
                    true -> SubM;
                    false -> al_put(SubM, Dn, [var, Kn])
                end
            )
    end.

%% Apply hoisted/CSE'd `(l.val.bits p)` edits across `blocks`.
% local
% -spec xa_air_r3us_hvb_apply(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r3us_hvb_apply(Blocks, B, Nb, PrepM, SubM, DropM, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            Pr = maps:get(B, PrepM, nil),
            Kept = xa_air_r3us_hvb_flt(Iv, 0, al_len(Iv), SubM, DropM, nil),
            xa_air_r3us_hvb_apply(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                PrepM,
                SubM,
                DropM,
                al_cons(xa_air_mk_blk(
                    B,
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    xa_air_list_to_vec(
                        case (Pr =:= nil orelse Pr =:= []) of
                            true -> Kept;
                            false -> xa_append_fast(lists:reverse(Pr), Kept)
                        end
                    ),
                    xa_air_blk_term(Blk),
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
    end.

%% Filter out hoisted or CSE'd `(l.val.bits p)` instructions.
% local
% -spec xa_air_r3us_hvb_flt(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3us_hvb_flt(Iv, I, N, SubM, DropM, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_at(Iv, I),
            Ds = xa_air_inst_dsts(Ins),
            Dn = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> ""
            end,
            xa_air_r3us_hvb_flt(
                Iv,
                al_wrap((I + 1)),
                N,
                SubM,
                DropM,
                case (maps:is_key(Dn, SubM) orelse maps:is_key(Dn, DropM)) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end
            )
    end.

%% Public Pass 1 entry: safepoint-free `l.val.bits` hoist, multi-latch `uiv2` (skipping `call.rt` rebox `uiv2xv_`), and `shl3` unwrap.
xa_air_opt_r3_ml_unbox_iv_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            F1 = xa_air_r3us_hoist_vb_fn(Fn),
            F2a = al_car(xa_air_opt_uiv2_fn_ex(F1)),
            F2 = case ((F2a =:= F1) orelse
                (xa_air_r3ml_scan_blks(xa_air_fn_blocks(F2a), 0, al_len(xa_air_fn_blocks(F2a)), uivx, 0) > 0)) of
                true -> F1;
                false -> F2a
            end,
            xa_air_r3us_rounds(
                case (F2 =:= F1) of
                    true -> F1;
                    false -> xa_air_opt_l_fn_core(F2)
                end,
                3
            )
    end.

%% Shared cold-marker + preheader replacement for `r3ss-peel-entry` and `r3mb-ver`.
% local
% -spec xa_air_r3ml_mark_cold(list(), integer(), integer(), integer(), any(), integer(), any(), any(), any()) -> any().
xa_air_r3ml_mark_cold(Blocks, B, Nb, H, Flag, Pre, Npre, Dset, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            At = xa_air_blk_attrs(Blk),
            Cat1 = case al_truthy(xa_air_v_has_attr_p(At, "cold")) of
                true -> At;
                false -> al_cons("cold", At)
            end,
            Nbk = case (B =:= Pre) of
                true -> Npre;
                false -> case (B =:= H) of
                    true -> xa_air_mk_blk(
                        B,
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        xa_air_blk_insts(Blk),
                        xa_air_blk_term(Blk),
                        al_cons(Flag, Cat1)
                    );
                    false -> case maps:is_key(B, Dset) of
                        true -> xa_air_mk_blk(
                            B,
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            xa_air_blk_insts(Blk),
                            xa_air_blk_term(Blk),
                            Cat1
                        );
                        false -> Blk
                    end
                end
            end,
            xa_air_r3ml_mark_cold(Blocks, al_wrap((B + 1)), Nb, H, Flag, Pre, Npre, Dset, al_cons(Nbk, Acc))
    end.

%% Shared `dset` cloner for `r3ss-peel-entry` (`sp = nil`) and `r3mb-ver` (folds strictly inside `body`).
% local
% -spec xa_air_r3ml_clone(any(), integer(), any(), list(), any(), any(), any(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_r3ml_clone(Bids, H, Flag, Blocks, Vren, BsetN, Sfx, Sp, Body, Idom, Nb, DefM, Acc) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Bids),
            Blk = al_at(Blocks, B),
            Iv0 = xa_air_blk_insts(Blk),
            Iv1 = case ((not (Sp =:= nil orelse Sp =:= [])) andalso maps:is_key(B, Body)) of
                true -> xa_air_r3mb_fold_is(Iv0, 0, al_len(Iv0), B, Sp, Idom, Nb, DefM, nil);
                false -> Iv0
            end,
            Nis = xa_air_r2u_ren_insts(Iv1, 0, al_len(Iv1), Vren, BsetN, "", "", Sfx, nil),
            Nps = xa_air_r2u_ren_dsts(xa_air_blk_params(Blk), Vren, nil),
            Tm = xa_air_blk_term(Blk),
            Ntm = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false ->
                    xa_air_mk_term(
                        xa_air_term_op(Tm),
                        xa_air_r2u_ren_ops(xa_air_term_args(Tm), Vren, BsetN, "", "", Sfx, nil),
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    )
            end,
            Nat = case (B =:= H) of
                true -> al_cons(Flag, xa_air_blk_attrs(Blk));
                false -> xa_air_blk_attrs(Blk)
            end,
            xa_air_r3ml_clone(
                al_cdr(Bids),
                H,
                Flag,
                Blocks,
                Vren,
                BsetN,
                Sfx,
                Sp,
                Body,
                Idom,
                Nb,
                DefM,
                al_cons(xa_air_mk_blk(-1, (al_str(xa_air_blk_name(Blk)) ++ Sfx), Nps, Nis, Ntm, Nat), Acc)
            )
    end.

%% Drop block params whose non-self incoming edges all carry the same dominating operand.
% local
% -spec xa_air_r3ss_elim_inv(any(), integer()) -> any().
xa_air_r3ss_elim_inv(Fn, Rem) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Bi = xa_air_fn_blkidx(Fn),
    Vt = xa_air_fn_valtbl(Fn),
    case ((Rem =< 0) orelse (Nb < 3)) of
        true -> Fn;
        false ->
            Idom = al_nth(2, xa_air_opt_blks_pri(Blocks, Bi)),
            It = xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}),
            Frefs = xa_air_uiv_fact_refs(Fn, Blocks, 0, Nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(Fn), #{})),
            F1 = xa_air_r3ss_ei_scan(Fn, Blocks, 1, Nb, Idom, It, Frefs, Vt),
            case (F1 =:= Fn) of
                true -> Fn;
                false -> xa_air_r3ss_elim_inv(F1, al_wrap((Rem - 1)))
            end
    end.

%% Scan blocks `b..nb-1` for invariant block params and substitute them out.
% local
% -spec xa_air_r3ss_ei_scan(any(), list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r3ss_ei_scan(Fn, Blocks, B, Nb, Idom, It, Frefs, Vt) ->
    case (B >= Nb) of
        true -> Fn;
        false ->
            Blk = al_at(Blocks, B),
            Bn = al_str(xa_air_blk_name(Blk)),
            Ps = xa_air_blk_params(Blk),
            At = xa_air_blk_attrs(Blk),
            case ((Ps =:= nil orelse Ps =:= []) orelse
                al_truthy(xa_air_v_has_attr_p(At, "handler")) orelse
                maps:is_key(Bn, It)) of
                true -> xa_air_r3ss_ei_scan(Fn, Blocks, al_wrap((B + 1)), Nb, Idom, It, Frefs, Vt);
                false ->
                    R = xa_air_r3ss_ei_part(Ps, 0, B, Bn, Blocks, Nb, Idom, Frefs, Vt, #{}, #{}, nil),
                    case (al_len(al_nth(0, R)) =:= 0) of
                        true -> xa_air_r3ss_ei_scan(Fn, Blocks, al_wrap((B + 1)), Nb, Idom, It, Frefs, Vt);
                        false ->
                            Nbk = xa_air_mk_blk(
                                B,
                                xa_air_blk_name(Blk),
                                al_nth(2, R),
                                xa_air_blk_insts(Blk),
                                xa_air_blk_term(Blk),
                                At
                            ),
                            B1 = xa_air_r3ss_drop_edges(
                                xa_air_r2_apply_edits(Blocks, 0, Nb, al_put(#{}, B, Nbk), nil),
                                0,
                                Nb,
                                Bn,
                                al_nth(0, R),
                                nil
                            ),
                            Nfn = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, xa_air_opt_apply_subst_blks(B1, 0, Nb, al_nth(1, R), nil))),
                            case al_truthy(xa_air_opt_loop_fn_ok_p(Nfn)) of
                                true -> Nfn;
                                false -> xa_air_r3ss_ei_scan(Fn, Blocks, al_wrap((B + 1)), Nb, Idom, It, Frefs, Vt)
                            end
                    end
            end
    end.

%% Partition `ps` into `(list drop-idx-m sub-m kept-ps)`.
% local
% -spec xa_air_r3ss_ei_part(any(), integer(), integer(), any(), list(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3ss_ei_part(Ps, J, B, Bn, Blocks, Nb, Idom, Frefs, Vt, Dm, Sm, Kept) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [Dm, Sm, lists:reverse(Kept)];
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            V = case maps:is_key(Pn, Frefs) of
                true -> nil;
                false -> xa_air_r3ss_ei_same(xa_air_uiv2_edges(Blocks, 0, Nb, Bn, J, nil), Pn, nil)
            end,
            Ok = case (not (V =:= nil orelse V =:= [])) of
                true ->
                    case (xa_air_v_op_tag(V) =:= 'imm-i') of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (xa_air_v_op_tag(V) =:= var) of
                                true ->
                                    begin
                                        Db = al_nth(3, xa_air_v_val_entry(xa_air_v_op_arg1(V), Vt)),
                                        case (not (Db =:= nil orelse Db =:= [])) of
                                            true ->
                                                case (Db < 0) of
                                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                    _ ->
                                                        case (not (Db =:= B)) of true -> xa_air_r1_dom_p(Db, B, Idom, Nb); false -> nil end
                                                end;
                                            false -> nil
                                        end
                                    end;
                                false -> nil
                            end
                    end;
                false -> nil
            end,
            xa_air_r3ss_ei_part(
                al_cdr(Ps),
                al_wrap((J + 1)),
                B,
                Bn,
                Blocks,
                Nb,
                Idom,
                Frefs,
                Vt,
                case al_truthy(Ok) of
                    true -> al_put(Dm, J, true);
                    false -> Dm
                end,
                case al_truthy(Ok) of
                    true -> al_put(Sm, Pn, V);
                    false -> Sm
                end,
                case al_truthy(Ok) of
                    true -> Kept;
                    false -> al_cons(P, Kept)
                end
            )
    end.

%% Return the single non-self operand shared by all edges in `eds`, or nil.
% local
xa_air_r3ss_ei_same(Eds, Pn, Cur) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true -> Cur;
        false ->
            A = al_cdr(al_car(Eds)),
            case ((xa_air_v_op_tag(A) =:= var) andalso (xa_air_v_op_arg1(A) =:= Pn)) of
                true -> xa_air_r3ss_ei_same(al_cdr(Eds), Pn, Cur);
                false -> case ((Cur =:= nil orelse Cur =:= []) orelse (A =:= Cur)) of
                    true -> xa_air_r3ss_ei_same(al_cdr(Eds), Pn, A);
                    false -> nil
                end
            end
    end.

%% Drop arg indices in `dm` from every `blk-ref` to `bn`.
% local
% -spec xa_air_r3ss_drop_edges(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3ss_drop_edges(Blocks, B, Nb, Bn, Dm, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            Ntm = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false ->
                    xa_air_mk_term(
                        xa_air_term_op(Tm),
                        xa_air_r3ss_drop_ops(xa_air_term_args(Tm), Bn, Dm, nil),
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    )
            end,
            xa_air_r3ss_drop_edges(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Bn,
                Dm,
                al_cons(xa_air_mk_blk(
                    B,
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    xa_air_blk_insts(Blk),
                    Ntm,
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
    end.

%% Rewrite `blk-ref`/`sw-arm` args targeting `bn` by dropping indices in `dm`.
% local
xa_air_r3ss_drop_ops(Ops, Bn, Dm, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            O = al_car(Ops),
            Tg = xa_air_v_op_tag(O),
            No = case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(O)) =:= Bn)) of
                true -> ['blk-ref', xa_air_v_op_arg1(O), xa_air_r3ss_flt(al_nth(2, O), 0, Dm, true, nil)];
                false -> case ((Tg =:= 'sw-arm') andalso (al_str(xa_air_v_op_arg1(al_nth(2, O))) =:= Bn)) of
                    true -> [
                        'sw-arm',
                        al_nth(1, O),
                        [
                            'blk-ref',
                            xa_air_v_op_arg1(al_nth(2, O)),
                            xa_air_r3ss_flt(al_nth(2, al_nth(2, O)), 0, Dm, true, nil)
                        ]
                    ];
                    false -> O
                end
            end,
            xa_air_r3ss_drop_ops(al_cdr(Ops), Bn, Dm, al_cons(No, Acc))
    end.

%% Keep elements of `xs` where `(has m j)` matches `(not neg)`.
% local
% -spec xa_air_r3ss_flt(any(), integer(), any(), any(), any()) -> any().
xa_air_r3ss_flt(Xs, J, M, Neg, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_r3ss_flt(
                al_cdr(Xs),
                al_wrap((J + 1)),
                M,
                Neg,
                case al_truthy(case al_truthy(Neg) of
                    true -> (not maps:is_key(J, M));
                    false -> maps:is_key(J, M)
                end) of
                    true -> al_cons(al_car(Xs), Acc);
                    false -> Acc
                end
            )
    end.

%% Map `H`'s param names to indices (nil if any param is referenced in a fact).
% local
% -spec xa_air_r3ss_pidx(any(), integer(), any(), any()) -> any().
xa_air_r3ss_pidx(Ps, J, Frefs, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            Pn = xa_air_v_param_name(al_car(Ps)),
            case maps:is_key(Pn, Frefs) of
                true -> nil;
                false -> xa_air_r3ss_pidx(al_cdr(Ps), al_wrap((J + 1)), Frefs, al_put(M, Pn, J))
            end
    end.

%% Verify every use of `p-idx` keys outside `h` lies in `dom_t` or `dom_f`, returning `(lt-m . lf-m)` or nil.
% local
% -spec xa_air_r3ss_chk_uses(list(), integer(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r3ss_chk_uses(Blocks, B, Nb, H, PIdx, Dt, Df, Lt, Lf) ->
    case (B >= Nb) of
        true -> al_cons(Lt, Lf);
        false -> case (B =:= H) of
            true -> xa_air_r3ss_chk_uses(Blocks, al_wrap((B + 1)), Nb, H, PIdx, Dt, Df, Lt, Lf);
            false -> Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            R1 = xa_air_r3ss_cu_is(Iv, 0, al_len(Iv), PIdx, maps:is_key(B, Dt), maps:is_key(B, Df), Lt, Lf),
            R2 = case ((R1 =:= nil orelse R1 =:= []) orelse (Tm =:= nil orelse Tm =:= [])) of
                true -> R1;
                false ->
                    xa_air_r3ss_cu_ops(
                        xa_air_term_args(Tm),
                        PIdx,
                        maps:is_key(B, Dt),
                        maps:is_key(B, Df),
                        al_car(R1),
                        al_cdr(R1)
                    )
            end,
            case (R2 =:= nil orelse R2 =:= []) of
                true -> nil;
                false -> xa_air_r3ss_chk_uses(Blocks, al_wrap((B + 1)), Nb, H, PIdx, Dt, Df, al_car(R2), al_cdr(R2))
            end
        end
    end.

%% Check instruction args in one block for `xa-air-r3ss-chk-uses`.
% local
% -spec xa_air_r3ss_cu_is(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r3ss_cu_is(Iv, I, N, PIdx, InT, InF, Lt, Lf) ->
    case (I >= N) of
        true -> al_cons(Lt, Lf);
        false ->
            R = xa_air_r3ss_cu_ops(xa_air_inst_args(al_at(Iv, I)), PIdx, InT, InF, Lt, Lf),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> xa_air_r3ss_cu_is(Iv, al_wrap((I + 1)), N, PIdx, InT, InF, al_car(R), al_cdr(R))
            end
    end.

%% Record `lt`/`lf` liveness of `p-idx` keys across operand list `ops`.
% local
xa_air_r3ss_cu_ops(Ops, PIdx, InT, InF, Lt, Lf) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> al_cons(Lt, Lf);
        false ->
            O = al_car(Ops),
            Tg = xa_air_v_op_tag(O),
            case (Tg =:= var) of
                true -> Idx = maps:get(xa_air_v_op_arg1(O), PIdx, nil),
                case ((Idx =:= nil orelse Idx =:= []) orelse (Idx < 0)) of
                    true -> case ((not (Idx =:= nil orelse Idx =:= [])) andalso
                        (not al_truthy(InT)) andalso
                        (not al_truthy(InF))) of
                        true -> nil;
                        false -> xa_air_r3ss_cu_ops(al_cdr(Ops), PIdx, InT, InF, Lt, Lf)
                    end;
                    false -> case ((not al_truthy(InT)) andalso (not al_truthy(InF))) of
                        true -> nil;
                        false -> xa_air_r3ss_cu_ops(
                            al_cdr(Ops),
                            PIdx,
                            InT,
                            InF,
                            case al_truthy(InT) of
                                true -> al_put(Lt, Idx, true);
                                false -> Lt
                            end,
                            case al_truthy(InF) of
                                true -> al_put(Lf, Idx, true);
                                false -> Lf
                            end
                        )
                    end
                end;
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_r3ss_cu_ops(xa_append_fast(al_nth(2, O), al_cdr(Ops)), PIdx, InT, InF, Lt, Lf);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_r3ss_cu_ops(al_cons(al_nth(2, O), al_cdr(Ops)), PIdx, InT, InF, Lt, Lf);
                        false -> xa_air_r3ss_cu_ops(al_cdr(Ops), PIdx, InT, InF, Lt, Lf)
                    end
                end
            end
    end.

%% Build renamed params + subst-map for one split arm (`lm`).
% local
% -spec xa_air_r3ss_mk_arm_ps(any(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r3ss_mk_arm_ps(Hps, J, Lm, Sfx, Vt, Ps, Sm) ->
    case (Hps =:= nil orelse Hps =:= []) of
        true -> al_cons(lists:reverse(Ps), Sm);
        false -> case (not maps:is_key(J, Lm)) of
            true -> xa_air_r3ss_mk_arm_ps(al_cdr(Hps), al_wrap((J + 1)), Lm, Sfx, Vt, Ps, Sm);
            false -> P = al_car(Hps),
            Pn = xa_air_v_param_name(P),
            Nn = xa_air_opt_loop_fresh_blk((Pn ++ Sfx), "", J, Vt, #{}),
            xa_air_r3ss_mk_arm_ps(
                al_cdr(Hps),
                al_wrap((J + 1)),
                Lm,
                Sfx,
                al_put(Vt, Nn, true),
                al_cons([Nn, xa_air_v_param_type(P), xa_air_v_param_facts(P)], Ps),
                al_put(Sm, Pn, [var, Nn])
            )
        end
    end.

%% Static arm `'t`, `'f`, or `'u` for edge from `pb` passing `arg` to dispatch `(cmp pd k)`.
% local
% -spec xa_air_r3ss_edge_dir(any(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_r3ss_edge_dir(Arg, Pb, Cmp, Pd, K, Dt, Df, DefM, SwM, Dm, Idom, Nb) ->
    case ((xa_air_v_op_tag(Arg) =:= 'imm-i') andalso
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(Arg)))) of
        true -> V = xa_air_v_op_arg1(Arg),
        case al_truthy(case (Cmp =:= "l.eq") of
            true -> (V =:= K);
            false -> case (Cmp =:= "l.ne") of
                true -> (not (V =:= K));
                false -> case (Cmp =:= "l.lt") of
                    true -> (V < K);
                    false -> case (Cmp =:= "l.le") of
                        true -> (V =< K);
                        false -> case (Cmp =:= "l.gt") of
                            true -> (V > K);
                            false -> case (Cmp =:= "l.ge") of
                                true -> (V >= K);
                                false -> nil
                            end
                        end
                    end
                end
            end
        end) of
            true -> true;
            false -> f
        end;
        false -> case ((xa_air_v_op_tag(Arg) =:= var) andalso (xa_air_v_op_arg1(Arg) =:= Pd)) of
            true -> case maps:is_key(Pb, Dt) of
                true -> true;
                false -> case maps:is_key(Pb, Df) of
                    true -> f;
                    false -> u
                end
            end;
            false -> case ((xa_air_v_op_tag(Arg) =:= var) andalso
                (xa_air_r3us_sw_at([var, Pd], Pb, SwM, Dm, Idom, Nb) =< 61)) of
                true -> Ins = maps:get(xa_air_v_op_arg1(Arg), DefM, nil),
                Iop = case (Ins =:= nil orelse Ins =:= []) of
                    true -> "";
                    false -> al_str(xa_air_inst_op(Ins))
                end,
                As = case (Ins =:= nil orelse Ins =:= []) of
                    true -> nil;
                    false -> xa_air_inst_args(Ins)
                end,
                D = case (((Iop =:= "l.add") orelse (Iop =:= "l.sub")) andalso
                    (xa_list_len(As) =:= 2) andalso
                    (al_nth(0, As) =:= [var, Pd]) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) >= -16) andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) =< 16)) of
                    true ->
                        case (Iop =:= "l.sub") of
                            true -> al_wrap((0 - xa_air_v_op_arg1(al_nth(1, As))));
                            false -> xa_air_v_op_arg1(al_nth(1, As))
                        end;
                    false -> 0
                end,
                case ((D > 0) andalso maps:is_key(Pb, Dt) andalso ((Cmp =:= "l.gt") orelse (Cmp =:= "l.ge"))) of
                    true -> true;
                    false -> case ((D > 0) andalso maps:is_key(Pb, Df) andalso ((Cmp =:= "l.lt") orelse (Cmp =:= "l.le"))) of
                        true -> f;
                        false -> case ((D < 0) andalso maps:is_key(Pb, Dt) andalso ((Cmp =:= "l.lt") orelse (Cmp =:= "l.le"))) of
                            true -> true;
                            false -> case ((D < 0) andalso maps:is_key(Pb, Df) andalso ((Cmp =:= "l.gt") orelse (Cmp =:= "l.ge"))) of
                                true -> f;
                                false -> u
                            end
                        end
                    end
                end;
                false -> u
            end
        end
    end.

%% Redirect one `blk-ref` targeting `H` in block `pb`, returning `(list new-op ht-ed hf-ed)`.
% local
% -spec xa_air_r3ss_rw_one(any(), integer(), any(), any(), any()) -> any().
xa_air_r3ss_rw_one(O, Pb, St, HtEd, HfEd) ->
    case ((xa_air_v_op_tag(O) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(O)) =:= al_at(St, 1))) of
        true ->
            As = al_nth(2, O),
            Dir = xa_air_r3ss_edge_dir(
                al_nth(al_at(St, 6), As),
                Pb,
                al_at(St, 7),
                al_at(St, 8),
                al_at(St, 9),
                al_at(St, 10),
                al_at(St, 11),
                al_at(St, 18),
                al_at(St, 19),
                al_at(St, 20),
                al_at(St, 21),
                al_at(St, 22)
            ),
            case (Dir =:= true) of
                true -> [['blk-ref', al_at(St, 3), xa_air_r3ss_flt(As, 0, al_at(St, 12), nil, nil)], true, HfEd];
                false -> case (Dir =:= f) of
                    true -> [['blk-ref', al_at(St, 5), xa_air_r3ss_flt(As, 0, al_at(St, 13), nil, nil)], HtEd, true];
                    false -> [O, HtEd, HfEd]
                end
            end;
        false -> [O, HtEd, HfEd]
    end.

%% Redirect `blk-ref` edges to `H` in block `pb`, returning `(list ops ht-ed hf-ed)`.
% local
% -spec xa_air_r3ss_rw_ops(any(), integer(), any(), any(), any(), any()) -> any().
xa_air_r3ss_rw_ops(Ops, Pb, St, HtEd, HfEd, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> [lists:reverse(Acc), HtEd, HfEd];
        false ->
            O = al_car(Ops),
            R = case (xa_air_v_op_tag(O) =:= 'sw-arm') of
                true ->
                    R1 = xa_air_r3ss_rw_one(al_nth(2, O), Pb, St, HtEd, HfEd),
                    [['sw-arm', al_nth(1, O), al_nth(0, R1)], al_nth(1, R1), al_nth(2, R1)];
                false -> xa_air_r3ss_rw_one(O, Pb, St, HtEd, HfEd)
            end,
            xa_air_r3ss_rw_ops(al_cdr(Ops), Pb, St, al_nth(1, R), al_nth(2, R), al_cons(al_nth(0, R), Acc))
    end.

%% True when prefix insts `iv[i..end)` are pure metadata-free scalar ops not in `frefs`/`skip`.
% local
% -spec xa_air_r3ss_pfx_ok(list(), integer(), integer(), any(), any()) -> any().
xa_air_r3ss_pfx_ok(Iv, I, End, Frefs, Skip) ->
    case (I >= End) of
        true -> true;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                (not maps:is_key(xa_air_v_dst_name(al_car(Ds)), Frefs)) andalso
                (not (xa_air_v_dst_name(al_car(Ds)) =:= Skip)) andalso
                ((Op =:= "l.shl") orelse
                    (Op =:= "l.sar") orelse
                    (Op =:= "l.and") orelse
                    (Op =:= "l.or") orelse
                    (Op =:= "l.xor") orelse
                    (Op =:= "l.add") orelse
                    (Op =:= "l.sub") orelse
                    (Op =:= "l.val.bits"))) of
                true -> xa_air_r3ss_pfx_ok(Iv, al_wrap((I + 1)), End, Frefs, Skip);
                false -> nil
            end
    end.

%% Clone prefix insts `iv[i..end)` with fresh dsts for one split arm, updating `sm`.
% local
% -spec xa_air_r3ss_clone_pfx(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r3ss_clone_pfx(Iv, I, End, Sfx, Vt, Sm, Acc) ->
    case (I >= End) of
        true -> al_cons(lists:reverse(Acc), Sm);
        false ->
            Ins = al_at(Iv, I),
            D0 = al_car(xa_air_inst_dsts(Ins)),
            Dn = xa_air_v_dst_name(D0),
            Ndn = xa_air_opt_loop_fresh_blk((Dn ++ Sfx), "", I, Vt, #{}),
            xa_air_r3ss_clone_pfx(
                Iv,
                al_wrap((I + 1)),
                End,
                Sfx,
                al_put(Vt, Ndn, true),
                al_put(Sm, Dn, [var, Ndn]),
                al_cons(xa_air_mk_inst(
                    [[Ndn, xa_air_v_dst_type(D0)]],
                    xa_air_inst_op(Ins),
                    xa_air_opt_subst_ops(xa_air_inst_args(Ins), Sm, nil),
                    nil,
                    xa_air_inst_src(Ins),
                    nil
                ), Acc)
            )
    end.

%% Add prefix dsts (`-1`) into `p-idx` or mark prefix-referenced header params live in `m`.
% local
% -spec xa_air_r3ss_pfx_scan(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3ss_pfx_scan(Iv, I, End, PIdx, Mode, M) ->
    case (I >= End) of
        true -> M;
        false ->
            xa_air_r3ss_pfx_scan(
                Iv,
                al_wrap((I + 1)),
                End,
                PIdx,
                Mode,
                case (Mode =:= idx) of
                    true -> al_put(M, xa_air_v_dst_name(al_car(xa_air_inst_dsts(al_at(Iv, I)))), -1);
                    false -> al_car(xa_air_r3ss_cu_ops(xa_air_inst_args(al_at(Iv, I)), PIdx, true, nil, M, M))
                end
            )
    end.

%% Rewrite all blocks for one dispatch state-split of header `h`.
% local
% -spec xa_air_r3ss_rw_blks(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r3ss_rw_blks(Blocks, B, Nb, St, HtEd, HfEd, Acc) ->
    case (B >= Nb) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), HtEd, HfEd];
        false ->
            Blk = al_at(Blocks, B),
            Iv0 = xa_air_blk_insts(Blk),
            Tm0 = xa_air_blk_term(Blk),
            H = al_at(St, 0),
            Bt = al_at(St, 2),
            Bf = al_at(St, 4),
            Lsm = case maps:is_key(B, al_at(St, 10)) of
                true -> al_at(St, 16);
                false -> case maps:is_key(B, al_at(St, 11)) of
                    true -> al_at(St, 17);
                    false -> nil
                end
            end,
            Iv0b = case (B =:= H) of
                true -> xa_air_list_to_vec([al_at(Iv0, al_wrap((al_len(Iv0) - 1)))]);
                false -> case ((B =:= Bt) andalso al_pairp(al_at(St, 23))) of
                    true -> xa_air_list_to_vec(xa_append_fast(al_at(St, 23), lists:reverse(xa_air_opt_gvn_prefix(Iv0, 0, al_len(Iv0), nil))));
                    false -> case ((B =:= Bf) andalso al_pairp(al_at(St, 24))) of
                        true -> xa_air_list_to_vec(xa_append_fast(al_at(St, 24), lists:reverse(xa_air_opt_gvn_prefix(Iv0, 0, al_len(Iv0), nil))));
                        false -> Iv0
                    end
                end
            end,
            Iv1 = case (Lsm =:= nil orelse Lsm =:= []) of
                true -> Iv0b;
                false -> xa_air_opt_subst_insts_if_changed(Iv0b, 0, al_len(Iv0b), Lsm)
            end,
            Tm1 = case ((Tm0 =:= nil orelse Tm0 =:= []) orelse (Lsm =:= nil orelse Lsm =:= [])) of
                true -> Tm0;
                false -> xa_air_opt_subst_term(Tm0, Lsm)
            end,
            Tr = case (B =:= H) of
                true -> Hvs = xa_air_opt_loop_param_vars(xa_air_blk_params(Blk), nil),
                [
                    xa_air_mk_term(
                        "br",
                        [
                            al_car(xa_air_term_args(Tm0)),
                            ['blk-ref', al_at(St, 3), xa_air_r3ss_flt(Hvs, 0, al_at(St, 12), nil, nil)],
                            ['blk-ref', al_at(St, 5), xa_air_r3ss_flt(Hvs, 0, al_at(St, 13), nil, nil)]
                        ],
                        xa_air_term_src(Tm0),
                        xa_air_term_attrs(Tm0)
                    ),
                    HtEd,
                    HfEd
                ];
                false -> case (Tm1 =:= nil orelse Tm1 =:= []) of
                    true -> [nil, HtEd, HfEd];
                    false -> Rr = xa_air_r3ss_rw_ops(xa_air_term_args(Tm1), B, St, HtEd, HfEd, nil),
                    [
                        xa_air_mk_term(xa_air_term_op(Tm1), al_nth(0, Rr), xa_air_term_src(Tm1), xa_air_term_attrs(Tm1)),
                        al_nth(1, Rr),
                        al_nth(2, Rr)
                    ]
                end
            end,
            Nps = case (B =:= Bt) of
                true -> al_at(St, 14);
                false -> case (B =:= Bf) of
                    true -> al_at(St, 15);
                    false -> xa_air_blk_params(Blk)
                end
            end,
            At0 = xa_air_blk_attrs(Blk),
            Nat = case (((B =:= Bt) orelse (B =:= Bf)) andalso
                (not al_truthy(xa_air_v_has_attr_p(At0, "loop-header")))) of
                true -> al_cons("loop-header", At0);
                false -> At0
            end,
            xa_air_r3ss_rw_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                St,
                al_nth(1, Tr),
                al_nth(2, Tr),
                al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), Nps, Iv1, al_nth(0, Tr), Nat), Acc)
            )
    end.

%% Strip `"loop-header"` from split arms that received zero redirected edges.
% local
% -spec xa_air_r3ss_fix_lh(list(), integer(), any(), integer(), any()) -> any().
xa_air_r3ss_fix_lh(Blocks, Bt, HtEd, Bf, HfEd) ->
    E0 = case al_truthy(HtEd) of
        true -> #{};
        false ->
            Bk = al_at(Blocks, Bt),
            al_put(#{}, Bt, xa_air_mk_blk(
    Bt,
    xa_air_blk_name(Bk),
    xa_air_blk_params(Bk),
    xa_air_blk_insts(Bk),
    xa_air_blk_term(Bk),
    xa_air_r3ss_rm_lh(xa_air_blk_attrs(Bk), nil)
))
    end,
    E1 = case al_truthy(HfEd) of
        true -> E0;
        false ->
            Bk_1 = al_at(Blocks, Bf),
            al_put(E0, Bf, xa_air_mk_blk(
    Bf,
    xa_air_blk_name(Bk_1),
    xa_air_blk_params(Bk_1),
    xa_air_blk_insts(Bk_1),
    xa_air_blk_term(Bk_1),
    xa_air_r3ss_rm_lh(xa_air_blk_attrs(Bk_1), nil)
))
    end,
    case (al_len(E1) =:= 0) of
        true -> Blocks;
        false -> xa_air_r2_apply_edits(Blocks, 0, al_len(Blocks), E1, nil)
    end.

%% Remove `"loop-header"` from an attribute list.
% local
xa_air_r3ss_rm_lh(At, Acc) ->
    case (At =:= nil orelse At =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(At) =:= "loop-header") of
            true -> xa_air_r3ss_rm_lh(al_cdr(At), Acc);
            false -> xa_air_r3ss_rm_lh(al_cdr(At), al_cons(al_car(At), Acc))
        end
    end.

%% Count back-edges in `eds` passing constant `(i k)`.
% local
% -spec xa_air_r3ss_cnt_eq_t(any(), any(), any(), integer()) -> integer().
xa_air_r3ss_cnt_eq_t(Eds, Body, K, Nt) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true -> Nt;
        false ->
            E = al_car(Eds),
            xa_air_r3ss_cnt_eq_t(
                al_cdr(Eds),
                Body,
                K,
                case (maps:is_key(al_car(E), Body) andalso
                    (xa_air_v_op_tag(al_cdr(E)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_cdr(E)) =:= K)) of
                    true -> al_wrap((Nt + 1));
                    false -> Nt
                end
            )
    end.

%% Preheader dispatch specialization for unknown-entry `pre -> H` when `>= 2` back-edges pass `(i k)`.
% local
% -spec xa_air_r3ss_peel_entry(any(), list(), integer(), integer(), any(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3ss_peel_entry(Fn, Blocks, Nb, H, Hnm, Dp, K, PredsM, Hm, Bi, Idom, Rn, It, Vt) ->
    Hb = al_at(Blocks, H),
    Hat = xa_air_blk_attrs(Hb),
    Fat = xa_air_fn_attrs(Fn),
    Body = xa_air_opt_licm_body_wl(maps:get(H, Hm, nil), al_put(#{}, H, true), PredsM, Rn),
    Outs = xa_air_opt_licm_outside_preds(maps:get(H, PredsM, nil), Body, nil),
    Pre = case ((is_list(Outs) andalso Outs =/= []) andalso
        al_null(al_cdr(Outs)) andalso
        (not (al_car(Outs) =:= H)) andalso
        (not al_truthy(xa_air_v_has_attr_p(Hat, "r3ss-peeled"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(Hat, "cold"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(Fat, "opt-size"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(Fat, "wproof-body"))) andalso
        (Nb =< 800)) of
        true -> al_car(Outs);
        false -> -1
    end,
    PreEa = case (Pre >= 0) of
        true -> xa_air_opt_loop_edge_args(al_at(Blocks, Pre), Hnm);
        false -> no
    end,
    Need = ((Pre >= 0) andalso
        (is_list(PreEa) andalso PreEa =/= []) andalso
        (not al_null(al_nth(Dp, PreEa))) andalso
        (not (xa_air_v_op_tag(al_nth(Dp, PreEa)) =:= 'imm-i')) andalso
        (xa_air_r3ss_cnt_eq_t(xa_air_uiv2_edges(Blocks, 0, Nb, Hnm, Dp, nil), Body, K, 0) >= 2)),
    Dsr = case al_truthy(Need) of
        true -> xa_air_r3wg_dom_set(Blocks, 0, Nb, H, Idom, It, #{}, 0);
        false -> nil
    end,
    Dset = case ((not (Dsr =:= nil orelse Dsr =:= [])) andalso (al_cdr(Dsr) =< 500)) of
        true -> al_car(Dsr);
        false -> nil
    end,
    Dks = case (Dset =:= nil orelse Dset =:= []) of
        true -> nil;
        false -> maps:keys(Dset)
    end,
    Db = case (Dset =:= nil orelse Dset =:= []) of
        true -> nil;
        false -> xa_air_r3wg_dset(Dks, -1, 0, Blocks, #{}, #{})
    end,
    Ok = case (not (Db =:= nil orelse Db =:= [])) of
        true ->
            case al_truthy(xa_air_r2u_no_esc(Blocks, 0, Nb, Dset, al_car(Db))) of
                true ->
                    xa_air_r2u_facts_clean_p(Fn, Blocks, al_car(Db));
                false -> nil
            end;
        false -> nil
    end,
    case (not al_truthy(Ok)) of
        true -> nil;
        false ->
            Sfx = xa_air_r2_pick_sfx("_sp", maps:keys(al_car(Db)), maps:keys(al_cdr(Db)), Vt, Bi, 0),
            Vren = xa_air_r2u_build_vren(maps:keys(al_car(Db)), Sfx, #{}),
            DpNm = xa_air_opt_loop_fresh_blk((Hnm ++ "_spd"), "", H, Bi, #{}),
            Dps = al_car(xa_air_r3ss_mk_arm_ps(
    xa_air_blk_params(Hb),
    0,
    xa_air_r3mb_all_slots(xa_air_blk_params(Hb), 0, #{}),
    "_sdp",
    Vt,
    nil,
    #{}
)),
            Dpvs = xa_air_opt_loop_param_vars(Dps, nil),
            Cnm = al_car(xa_air_opt_fresh_var("_spc_", 0, Vt)),
            Dblk = xa_air_mk_blk(
                -1,
                DpNm,
                Dps,
                xa_air_list_to_vec([xa_air_mk_inst([[Cnm, "b1"]], "l.eq", [al_nth(Dp, Dpvs), ['imm-i', K]], nil, nil, nil)]),
                xa_air_mk_term(
                    "br",
                    [
                        [var, Cnm],
                        ['blk-ref', (Hnm ++ Sfx), xa_air_uiv_set_nth(Dpvs, Dp, ['imm-i', K], nil)],
                        ['blk-ref', Hnm, Dpvs]
                    ],
                    nil,
                    nil
                ),
                nil
            ),
            Fblks = xa_air_r3ml_clone(Dks, H, "r3ss-peeled", Blocks, Vren, al_cdr(Db), Sfx, nil, nil, nil, Nb, nil, nil),
            Npre = xa_air_opt_loop_retarget(al_at(Blocks, Pre), al_put(#{}, Hnm, DpNm), nil, nil),
            F1 = xa_air_opt_l_fn_core(
                xa_air_opt_rebuild_fn(
                    Fn,
                    xa_air_opt_l_append_blks(
                        xa_air_r3ml_mark_cold(Blocks, 0, Nb, H, "r3ss-peeled", Pre, Npre, Dset, nil),
                        0,
                        Nb,
                        al_cons(Dblk, Fblks),
                        nil
                    )
                )
            ),
            case al_truthy(xa_air_opt_loop_fn_ok_p(F1)) of
                true -> F1;
                false -> nil
            end
    end.

%% Try state-splitting the first eligible dispatch loop-header in `hdrs`.
% local
% -spec xa_air_r3ss_scan(any(), any(), list(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3ss_scan(Hdrs, Fn, Blocks, Nb, PredsM, Hm, Bi, Idom, Pc, Rn, It, Frefs, DefM, UcntM, SwM, Dm, Vt) ->
    case (Hdrs =:= nil orelse Hdrs =:= []) of
        true -> nil;
        false ->
            H = al_car(Hdrs),
            Hb = al_at(Blocks, H),
            Hat = xa_air_blk_attrs(Hb),
            Hnm = al_str(xa_air_blk_name(Hb)),
            His = xa_air_blk_insts(Hb),
            Ni = al_len(His),
            Htm = xa_air_blk_term(Hb),
            Hps = xa_air_blk_params(Hb),
            Ok0 = case (H > 0) of
                true ->
                    case al_truthy(xa_air_v_has_attr_p(Hat, "loop-header")) of
                        true ->
                            ((not al_truthy(xa_air_v_has_attr_p(Hat, "lv-bce-fh"))) andalso
                                (not al_truthy(xa_air_v_has_attr_p(Hat, "handler"))) andalso
                                (not al_truthy(xa_air_v_has_attr_p(Hat, "cold"))) andalso
                                (not maps:is_key(Hnm, It)) andalso
                                (Ni >= 1) andalso
                                (Ni =< 5) andalso
                                (is_list(Hps) andalso Hps =/= []) andalso
                                (not (Htm =:= nil orelse Htm =:= [])) andalso
                                (al_str(xa_air_term_op(Htm)) =:= "br") andalso
                                al_null(xa_air_term_attrs(Htm)));
                        false -> nil
                    end;
                false -> nil
            end,
            case (not al_truthy(Ok0)) of
                true ->
                    xa_air_r3ss_scan(
                        al_cdr(Hdrs),
                        Fn,
                        Blocks,
                        Nb,
                        PredsM,
                        Hm,
                        Bi,
                        Idom,
                        Pc,
                        Rn,
                        It,
                        Frefs,
                        DefM,
                        UcntM,
                        SwM,
                        Dm,
                        Vt
                    );
                false ->
                    Ci = al_at(His, al_wrap((Ni - 1))),
                    Cmp = al_str(xa_air_inst_op(Ci)),
                    Cas = xa_air_inst_args(Ci),
                    Cds = xa_air_inst_dsts(Ci),
                    Tas = xa_air_term_args(Htm),
                    PIdx0 = xa_air_r3ss_pidx(Hps, 0, Frefs, #{}),
                    Ok1 = case (not (PIdx0 =:= nil orelse PIdx0 =:= [])) of
                        true ->
                            case (is_list(Cds) andalso Cds =/= []) of
                                true ->
                                    case al_null(al_cdr(Cds)) of
                                        true ->
                                            case (maps:get(xa_air_v_dst_name(al_car(Cds)), UcntM, nil) =:= 1) of
                                                true ->
                                                    case ((Cmp =:= "l.eq") orelse
                                                        (Cmp =:= "l.ne") orelse
                                                        (Cmp =:= "l.lt") orelse
                                                        (Cmp =:= "l.le") orelse
                                                        (Cmp =:= "l.gt") orelse
                                                        (Cmp =:= "l.ge")) of
                                                        true ->
                                                            case (xa_list_len(Cas) =:= 2) of
                                                                true ->
                                                                    case (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) of
                                                                        true ->
                                                                            case maps:is_key(xa_air_v_op_arg1(al_nth(0, Cas)), PIdx0) of
                                                                                true ->
                                                                                    case (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') of
                                                                                        true ->
                                                                                            case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Cas)))) of
                                                                                                true ->
                                                                                                    case al_truthy(xa_air_r3ss_pfx_ok(His, 0, al_wrap((Ni - 1)), Frefs, xa_air_v_op_arg1(al_nth(0, Cas)))) of
                                                                                                        true ->
                                                                                                            ((xa_list_len(Tas) =:= 3) andalso
                                                                                                                (al_nth(0, Tas) =:= [var, xa_air_v_dst_name(al_car(Cds))]) andalso
                                                                                                                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                                                                                                                al_null(al_nth(2, al_nth(1, Tas))) andalso
                                                                                                                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref') andalso
                                                                                                                al_null(al_nth(2, al_nth(2, Tas))));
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
                    Btnm = case al_truthy(Ok1) of
                        true -> al_str(xa_air_v_op_arg1(al_nth(1, Tas)));
                        false -> ""
                    end,
                    Bfnm = case al_truthy(Ok1) of
                        true -> al_str(xa_air_v_op_arg1(al_nth(2, Tas)));
                        false -> ""
                    end,
                    Bt = case al_truthy(Ok1) of
                        true -> maps:get(Btnm, Bi, nil);
                        false -> nil
                    end,
                    Bf = case al_truthy(Ok1) of
                        true -> maps:get(Bfnm, Bi, nil);
                        false -> nil
                    end,
                    Ok2 = case al_truthy(Ok1) of
                        true ->
                            ((not (Bt =:= nil orelse Bt =:= [])) andalso
                                (not (Bf =:= nil orelse Bf =:= [])) andalso
                                (not (Bt =:= H)) andalso
                                (not (Bf =:= H)) andalso
                                (not (Bt =:= Bf)) andalso
                                (maps:get(Bt, Pc, nil) =:= 1) andalso
                                (maps:get(Bf, Pc, nil) =:= 1) andalso
                                al_null(xa_air_blk_params(al_at(Blocks, Bt))) andalso
                                al_null(xa_air_blk_params(al_at(Blocks, Bf))) andalso
                                (not maps:is_key(Btnm, It)) andalso
                                (not maps:is_key(Bfnm, It)) andalso
                                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, Bt)), "handler"))) andalso
                                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, Bf)), "handler"))) andalso
                                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, Bt)), "loop-header"))) andalso
                                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, Bf)), "loop-header"))));
                        false -> nil
                    end,
                    Dt = case al_truthy(Ok2) of
                        true -> al_car(xa_air_r3wg_dom_set(Blocks, 0, Nb, Bt, Idom, It, #{}, 0));
                        false -> nil
                    end,
                    Df = case al_truthy(Ok2) of
                        true -> al_car(xa_air_r3wg_dom_set(Blocks, 0, Nb, Bf, Idom, It, #{}, 0));
                        false -> nil
                    end,
                    Cu = case ((not (Dt =:= nil orelse Dt =:= [])) andalso (not (Df =:= nil orelse Df =:= []))) of
                        true ->
                            xa_air_r3ss_chk_uses(
                                Blocks,
                                0,
                                Nb,
                                H,
                                xa_air_r3ss_pfx_scan(His, 0, al_wrap((Ni - 1)), PIdx0, idx, PIdx0),
                                Dt,
                                Df,
                                #{},
                                #{}
                            );
                        false -> nil
                    end,
                    case (Cu =:= nil orelse Cu =:= []) of
                        true ->
                            xa_air_r3ss_scan(
                                al_cdr(Hdrs),
                                Fn,
                                Blocks,
                                Nb,
                                PredsM,
                                Hm,
                                Bi,
                                Idom,
                                Pc,
                                Rn,
                                It,
                                Frefs,
                                DefM,
                                UcntM,
                                SwM,
                                Dm,
                                Vt
                            );
                        false ->
                            Pd = xa_air_v_op_arg1(al_nth(0, Cas)),
                            Dp = maps:get(Pd, PIdx0, nil),
                            Kv = xa_air_v_op_arg1(al_nth(1, Cas)),
                            Peeled = case (Cmp =:= "l.eq") of
                                true -> xa_air_r3ss_peel_entry(Fn, Blocks, Nb, H, Hnm, Dp, Kv, PredsM, Hm, Bi, Idom, Rn, It, Vt);
                                false -> nil
                            end,
                            case (not (Peeled =:= nil orelse Peeled =:= [])) of
                                true -> Peeled;
                                false ->
                                    Lt = xa_air_r3ss_pfx_scan(His, 0, al_wrap((Ni - 1)), PIdx0, live, al_car(Cu)),
                                    Lf = xa_air_r3ss_pfx_scan(His, 0, al_wrap((Ni - 1)), PIdx0, live, al_cdr(Cu)),
                                    Tp = xa_air_r3ss_mk_arm_ps(Hps, 0, Lt, "_st", Vt, nil, #{}),
                                    Fp = xa_air_r3ss_mk_arm_ps(Hps, 0, Lf, "_sf", Vt, nil, #{}),
                                    Pt = xa_air_r3ss_clone_pfx(His, 0, al_wrap((Ni - 1)), "_pst", Vt, al_cdr(Tp), nil),
                                    Pf = xa_air_r3ss_clone_pfx(His, 0, al_wrap((Ni - 1)), "_psf", Vt, al_cdr(Fp), nil),
                                    Rw = xa_air_r3ss_rw_blks(
                                        Blocks,
                                        0,
                                        Nb,
                                        al_vec([
                                            H,
                                            Hnm,
                                            Bt,
                                            Btnm,
                                            Bf,
                                            Bfnm,
                                            Dp,
                                            Cmp,
                                            Pd,
                                            Kv,
                                            Dt,
                                            Df,
                                            Lt,
                                            Lf,
                                            al_car(Tp),
                                            al_car(Fp),
                                            al_cdr(Pt),
                                            al_cdr(Pf),
                                            DefM,
                                            SwM,
                                            Dm,
                                            Idom,
                                            Nb,
                                            al_car(Pt),
                                            al_car(Pf)
                                        ]),
                                        nil,
                                        nil,
                                        nil
                                    ),
                                    case ((not al_truthy(al_nth(1, Rw))) andalso (not al_truthy(al_nth(2, Rw)))) of
                                        true ->
                                            xa_air_r3ss_scan(
                                                al_cdr(Hdrs),
                                                Fn,
                                                Blocks,
                                                Nb,
                                                PredsM,
                                                Hm,
                                                Bi,
                                                Idom,
                                                Pc,
                                                Rn,
                                                It,
                                                Frefs,
                                                DefM,
                                                UcntM,
                                                SwM,
                                                Dm,
                                                Vt
                                            );
                                        false ->
                                            F1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, xa_air_r3ss_fix_lh(al_nth(0, Rw), Bt, al_nth(1, Rw), Bf, al_nth(2, Rw)))),
                                            case al_truthy(xa_air_opt_loop_fn_ok_p(F1)) of
                                                true -> F1;
                                                false ->
                                                    xa_air_r3ss_scan(
                                                        al_cdr(Hdrs),
                                                        Fn,
                                                        Blocks,
                                                        Nb,
                                                        PredsM,
                                                        Hm,
                                                        Bi,
                                                        Idom,
                                                        Pc,
                                                        Rn,
                                                        It,
                                                        Frefs,
                                                        DefM,
                                                        UcntM,
                                                        SwM,
                                                        Dm,
                                                        Vt
                                                    )
                                            end
                                    end
                            end
                    end
            end
    end.

%% Run `rem` rounds of state-machine loop-header splitting + invariant param elimination.
% local
% -spec xa_air_r3ss_rounds(any(), integer()) -> any().
xa_air_r3ss_rounds(Fn, Rem) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    case ((Rem =< 0) orelse (Nb < 4) orelse al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb))) of
        true -> Fn;
        false ->
            Bi = xa_air_fn_blkidx(Fn),
            Vt = xa_air_fn_valtbl(Fn),
            Pri = xa_air_opt_blks_pri(Blocks, Bi),
            PredsM = al_nth(0, Pri),
            Rpo = al_nth(1, Pri),
            Idom = al_nth(2, Pri),
            case ((not (xa_list_len(Rpo) =:= Nb)) orelse al_truthy(xa_air_opt_rpo_has_hcase_p(Rpo, Blocks))) of
                true -> Fn;
                false ->
                    Hm = xa_air_opt_licm_backedges(Rpo, Blocks, Bi, Idom, #{}),
                    Hdrs = xa_air_opt_licm_headers(Rpo, Hm, nil),
                    Pc = xa_air_opt_l_dp_pred_counts(Blocks, 0, Nb, Bi, #{}),
                    Rn = xa_air_opt_build_rpo_num(Rpo, 0, #{}),
                    It = xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}),
                    Frefs = xa_air_uiv_fact_refs(Fn, Blocks, 0, Nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(Fn), #{})),
                    DefM = al_nth(0, xa_air_r1_scan_blks(Blocks, 0, Nb, #{}, #{}, #{}, #{})),
                    UcntM = al_car(xa_air_r1_ucnt_blks(Blocks, 0, Nb, #{}, #{})),
                    LenM = xa_air_bp_objlen_def_blk(Blocks, 0, Nb, Vt, #{}),
                    Dm = xa_air_r3us_domw(Blocks, 0, Nb, Bi, Pc, DefM, LenM, #{}),
                    Sw2 = xa_air_r3us_sw_pass(
                        Blocks,
                        0,
                        Nb,
                        xa_air_r3us_sw_pass(Blocks, 0, Nb, #{}, Dm, Idom, DefM, LenM, Vt),
                        Dm,
                        Idom,
                        DefM,
                        LenM,
                        Vt
                    ),
                    Hit = xa_air_r3ss_scan(
                        Hdrs,
                        Fn,
                        Blocks,
                        Nb,
                        PredsM,
                        Hm,
                        Bi,
                        Idom,
                        Pc,
                        Rn,
                        It,
                        Frefs,
                        DefM,
                        UcntM,
                        Sw2,
                        Dm,
                        Vt
                    ),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> Fn;
                        false -> xa_air_r3ss_rounds(xa_air_r3ss_elim_inv(Hit, 4), al_wrap((Rem - 1)))
                    end
            end
    end.

%% Public Pass 2 entry: state-machine loop-header dispatch splitting.
xa_air_opt_r3_state_split_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false -> xa_air_r3ss_rounds(xa_air_r3ss_elim_inv(Fn, 4), 4)
    end.

%% True when every block in `bids` has zero calls, allocs, resizes, or `< 11`-offset stores.
% local
% -spec xa_air_r3mb_pure_body_p(any(), list()) -> any().
xa_air_r3mb_pure_body_p(Bids, Blocks) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_r3mb_pure_iv_p(
            xa_air_blk_insts(al_at(Blocks, al_car(Bids))),
            0,
            al_len(xa_air_blk_insts(al_at(Blocks, al_car(Bids))))
        )) of
            true -> xa_air_r3mb_pure_body_p(al_cdr(Bids), Blocks);
            false -> nil
        end
    end.

%% True when `iv[i..n)` contains no call, alloc, safepoint, barrier, volatile/atomic op, or `< 11`-offset store.
% local
% -spec xa_air_r3mb_pure_iv_p(list(), integer(), integer()) -> any().
xa_air_r3mb_pure_iv_p(Iv, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Info = xa_air_op_info(Op),
            Rem = case ((is_list(As) andalso As =/= []) andalso (xa_air_v_op_tag(al_car(As)) =:= 'imm-type')) of
                true -> al_cdr(As);
                false -> As
            end,
            Bad = case (Info =:= nil orelse Info =:= []) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xa_air_v_any_call_op_p(Op) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            ((not ((al_nth(5, Info) band 481) =:= 0)) orelse
                                (not ((al_nth(4, Info) band 156) =:= 0)) orelse
                                (Op =:= "l.memcpy") orelse
                                (Op =:= "l.memset") orelse
                                (Op =:= "l.tc.store") orelse
                                (Op =:= "l.store.wb") orelse
                                (((Op =:= "l.store") orelse (Op =:= "v.store")) andalso
                                    ((xa_list_len(Rem) < 2) orelse
                                        (not (xa_air_v_op_tag(al_nth(1, Rem)) =:= 'imm-i')) orelse
                                        (not al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Rem))))) orelse
                                        (xa_air_v_op_arg1(al_nth(1, Rem)) < 11))) orelse
                                ((Op =:= "l.storex") andalso
                                    ((xa_list_len(Rem) < 5) orelse
                                        (not (xa_air_v_op_tag(al_nth(3, Rem)) =:= 'imm-i')) orelse
                                        (not al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(3, Rem))))) orelse
                                        (xa_air_v_op_arg1(al_nth(3, Rem)) < 11))))
                    end
            end,
            case al_truthy(Bad) of
                true -> nil;
                false -> xa_air_r3mb_pure_iv_p(Iv, al_wrap((I + 1)), N)
            end
    end.

%% Mode 3A: collect dominating `L >= kmin` facts for `len-m` vars.
% local
% -spec xa_air_r3mb_da_scan(list(), integer(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3mb_da_scan(Blocks, B, Nb, H, Bi, Idom, Pc, DefM, LenM, Km) ->
    case (B >= Nb) of
        true -> Km;
        false ->
            Tm = xa_air_blk_term(al_at(Blocks, B)),
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            Okb = ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (al_str(xa_air_term_op(Tm)) =:= "br") andalso
                (xa_list_len(Tas) >= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')),
            Ci = case al_truthy(Okb) of
                true -> maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), DefM, nil);
                false -> nil
            end,
            Cop = case (Ci =:= nil orelse Ci =:= []) of
                true -> "";
                false -> al_str(xa_air_inst_op(Ci))
            end,
            Cas = case (Ci =:= nil orelse Ci =:= []) of
                true -> nil;
                false -> xa_air_inst_args(Ci)
            end,
            Tid = case al_truthy(Okb) of
                true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil);
                false -> nil
            end,
            Fid = case al_truthy(Okb) of
                true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil);
                false -> nil
            end,
            K1 = case ((not (Tid =:= nil orelse Tid =:= [])) andalso
                (maps:get(Tid, Pc, nil) =:= 1) andalso
                al_truthy(xa_air_r1_dom_p(Tid, H, Idom, Nb))) of
                true -> xa_air_r3mb_da_add(Cop, Cas, true, LenM, Km);
                false -> Km
            end,
            K2 = case ((not (Fid =:= nil orelse Fid =:= [])) andalso
                (maps:get(Fid, Pc, nil) =:= 1) andalso
                al_truthy(xa_air_r1_dom_p(Fid, H, Idom, Nb))) of
                true -> xa_air_r3mb_da_add(Cop, Cas, nil, LenM, K1);
                false -> K1
            end,
            xa_air_r3mb_da_scan(Blocks, al_wrap((B + 1)), Nb, H, Bi, Idom, Pc, DefM, LenM, K2)
    end.

%% Record a dominating `L >= lo` bound from one comparison edge.
% local
xa_air_r3mb_da_add(Cop, Cas, OnT, LenM, Km) ->
    case (not ((xa_list_len(Cas) =:= 2) andalso
        (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
        maps:is_key(xa_air_v_op_arg1(al_nth(0, Cas)), LenM) andalso
        (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') andalso
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Cas)))))) of
        true -> Km;
        false ->
            Lv = xa_air_v_op_arg1(al_nth(0, Cas)),
            K = xa_air_v_op_arg1(al_nth(1, Cas)),
            Old = maps:get(Lv, Km, nil),
            Lo = case (al_truthy(OnT) andalso ((Cop =:= "l.gt") orelse (Cop =:= "l.ugt")) andalso (K >= 0)) of
                true -> al_wrap((K + 1));
                false -> case (al_truthy(OnT) andalso ((Cop =:= "l.ge") orelse (Cop =:= "l.uge")) andalso (K >= 1)) of
                    true -> K;
                    false -> case ((not al_truthy(OnT)) andalso ((Cop =:= "l.lt") orelse (Cop =:= "l.ult")) andalso (K >= 1)) of
                        true -> K;
                        false -> case ((not al_truthy(OnT)) andalso ((Cop =:= "l.le") orelse (Cop =:= "l.ule")) andalso (K >= 0)) of
                            true -> al_wrap((K + 1));
                            false -> 0
                        end
                    end
                end
            end,
            case ((Lo > 0) andalso ((Old =:= nil orelse Old =:= []) orelse (Lo > Old))) of
                true -> al_put(Km, Lv, Lo);
                false -> Km
            end
    end.

%% Fold proven constant/masked `l.ult` checks across pure loop blocks (Mode 3A).
% local
% -spec xa_air_r3mb_da_blks(any(), list(), any(), any(), any(), any()) -> any().
xa_air_r3mb_da_blks(Bids, Blocks, Km, DefM, Edits, Chg) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> al_cons(Edits, Chg);
        false ->
            B = al_car(Bids),
            Blk = case maps:is_key(B, Edits) of
                true -> maps:get(B, Edits, nil);
                false -> al_at(Blocks, B)
            end,
            R = xa_air_r3mb_da_fold_is(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), Km, DefM, nil, nil),
            xa_air_r3mb_da_blks(
                al_cdr(Bids),
                Blocks,
                Km,
                DefM,
                case al_truthy(al_cdr(R)) of
                    true ->
                        al_put(Edits, B, xa_air_mk_blk(
                    B,
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    al_car(R),
                    xa_air_blk_term(Blk),
                    xa_air_blk_attrs(Blk)
                ));
                    false -> Edits
                end,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(R) end
            )
    end.

%% Fold `(l.ult C L)`, `(l.ult (l.and _ M) L)`, `(l.ult (l.sar (l.and _ M8) 3) L)`, and `(l.ult (l.add (l.and _ M) O) L)`.
% local
% -spec xa_air_r3mb_da_fold_is(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r3mb_da_fold_is(Iv, I, N, Km, DefM, Acc, Chg) ->
    case (I >= N) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), Chg);
        false ->
            Ins = al_at(Iv, I),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Lo = case ((al_str(xa_air_inst_op(Ins)) =:= "l.ult") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                true -> maps:get(xa_air_v_op_arg1(al_nth(1, As)), Km, nil);
                false -> nil
            end,
            Hit = case (Lo =:= nil orelse Lo =:= []) of
                true -> nil;
                false ->
                    A0 = al_nth(0, As),
                    case ((xa_air_v_op_tag(A0) =:= 'imm-i') andalso al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A0)))) of
                        true -> ((xa_air_v_op_arg1(A0) >= 0) andalso (xa_air_v_op_arg1(A0) < Lo));
                        false -> case (xa_air_v_op_tag(A0) =:= var) of
                            true -> Di = maps:get(xa_air_v_op_arg1(A0), DefM, nil),
                            Dop = case (Di =:= nil orelse Di =:= []) of
                                true -> "";
                                false -> al_str(xa_air_inst_op(Di))
                            end,
                            Das = case (Di =:= nil orelse Di =:= []) of
                                true -> nil;
                                false -> xa_air_inst_args(Di)
                            end,
                            case ((Dop =:= "l.and") andalso
                                (xa_list_len(Das) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(1, Das)) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Das))))) of
                                true -> ((xa_air_v_op_arg1(al_nth(1, Das)) >= 0) andalso (xa_air_v_op_arg1(al_nth(1, Das)) < Lo));
                                false -> case ((Dop =:= "l.sar") andalso
                                    (xa_list_len(Das) =:= 2) andalso
                                    (xa_air_v_op_tag(al_nth(0, Das)) =:= var) andalso
                                    (al_nth(1, Das) =:= ['imm-i', 3])) of
                                    true -> Ai = maps:get(xa_air_v_op_arg1(al_nth(0, Das)), DefM, nil),
                                    Aas = case ((not (Ai =:= nil orelse Ai =:= [])) andalso (al_str(xa_air_inst_op(Ai)) =:= "l.and")) of
                                        true -> xa_air_inst_args(Ai);
                                        false -> nil
                                    end,
                                    case (xa_list_len(Aas) =:= 2) of
                                        true ->
                                            case (xa_air_v_op_tag(al_nth(1, Aas)) =:= 'imm-i') of
                                                true ->
                                                    case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Aas)))) of
                                                        true ->
                                                            ((xa_air_v_op_arg1(al_nth(1, Aas)) >= 0) andalso
                                                                ((xa_air_v_op_arg1(al_nth(1, Aas)) bsr 3) < Lo));
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                    false -> case ((Dop =:= "l.add") andalso
                                        (xa_list_len(Das) =:= 2) andalso
                                        (xa_air_v_op_tag(al_nth(0, Das)) =:= var) andalso
                                        (xa_air_v_op_tag(al_nth(1, Das)) =:= 'imm-i') andalso
                                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Das)))) andalso
                                        (xa_air_v_op_arg1(al_nth(1, Das)) >= 0) andalso
                                        (xa_air_v_op_arg1(al_nth(1, Das)) =< 1024)) of
                                        true -> Ai_1 = maps:get(xa_air_v_op_arg1(al_nth(0, Das)), DefM, nil),
                                        Aas_1 = case ((not (Ai_1 =:= nil orelse Ai_1 =:= [])) andalso (al_str(xa_air_inst_op(Ai_1)) =:= "l.and")) of
                                            true -> xa_air_inst_args(Ai_1);
                                            false -> nil
                                        end,
                                        case (xa_list_len(Aas_1) =:= 2) of
                                            true ->
                                                case (xa_air_v_op_tag(al_nth(1, Aas_1)) =:= 'imm-i') of
                                                    true ->
                                                        case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Aas_1)))) of
                                                            true ->
                                                                begin
                                                                    M = xa_air_v_op_arg1(al_nth(1, Aas_1)),
                                                                    O = xa_air_v_op_arg1(al_nth(1, Das)),
                                                                    ((M >= 0) andalso (M < Lo) andalso (O < al_wrap((Lo - M))))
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
                            end;
                            false -> nil
                        end
                    end
            end,
            xa_air_r3mb_da_fold_is(
                Iv,
                al_wrap((I + 1)),
                N,
                Km,
                DefM,
                al_cons(case al_truthy(Hit) of
                    true ->
                        xa_air_mk_inst(
                            Ds,
                            "l.eq",
                            [['imm-i', 0], ['imm-i', 0]],
                            xa_air_inst_facts(Ins),
                            xa_air_inst_src(Ins),
                            xa_air_inst_attrs(Ins)
                        );
                    false -> Ins
                end, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Hit end
            )
    end.

%% Mode 3A driver: zero-cloning dominating-fact arena BCE across pure loops.
% local
xa_air_r3mb_dom_arena(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Bi = xa_air_fn_blkidx(Fn),
    Vt = xa_air_fn_valtbl(Fn),
    case ((Nb < 3) orelse al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb))) of
        true -> Fn;
        false ->
            Pri = xa_air_opt_blks_pri(Blocks, Bi),
            PredsM = al_nth(0, Pri),
            Rpo = al_nth(1, Pri),
            Idom = al_nth(2, Pri),
            case ((not (xa_list_len(Rpo) =:= Nb)) orelse al_truthy(xa_air_opt_rpo_has_hcase_p(Rpo, Blocks))) of
                true -> Fn;
                false ->
                    Hm = xa_air_opt_licm_backedges(Rpo, Blocks, Bi, Idom, #{}),
                    Hdrs = xa_air_opt_licm_headers(Rpo, Hm, nil),
                    Pc = xa_air_opt_l_dp_pred_counts(Blocks, 0, Nb, Bi, #{}),
                    Rn = xa_air_opt_build_rpo_num(Rpo, 0, #{}),
                    DefM = al_nth(0, xa_air_r1_scan_blks(Blocks, 0, Nb, #{}, #{}, #{}, #{})),
                    LenM = xa_air_bp_objlen_def_blk(Blocks, 0, Nb, Vt, #{}),
                    R = xa_air_r3mb_da_hdrs(Hdrs, Blocks, Nb, PredsM, Hm, Bi, Idom, Pc, Rn, DefM, LenM, #{}, nil),
                    case (not al_truthy(al_cdr(R))) of
                        true -> Fn;
                        false ->
                            F1 = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, xa_air_r2_apply_edits(Blocks, 0, Nb, al_car(R), nil))),
                            case al_truthy(xa_air_opt_loop_fn_ok_p(F1)) of
                                true -> F1;
                                false -> Fn
                            end
                    end
            end
    end.

%% Walk loop headers for Mode 3A dominating-arena BCE.
% local
% -spec xa_air_r3mb_da_hdrs(any(), list(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3mb_da_hdrs(Hdrs, Blocks, Nb, PredsM, Hm, Bi, Idom, Pc, Rn, DefM, LenM, Edits, Chg) ->
    case (Hdrs =:= nil orelse Hdrs =:= []) of
        true -> al_cons(Edits, Chg);
        false ->
            H = al_car(Hdrs),
            Km = xa_air_r3mb_da_scan(Blocks, 0, Nb, H, Bi, Idom, Pc, DefM, LenM, #{}),
            Bks = case (al_len(Km) =:= 0) of
                true -> nil;
                false -> maps:keys(xa_air_opt_licm_body_wl(maps:get(H, Hm, nil), al_put(#{}, H, true), PredsM, Rn))
            end,
            case ((Bks =:= nil orelse Bks =:= []) orelse (not al_truthy(xa_air_r3mb_pure_body_p(Bks, Blocks)))) of
                true -> xa_air_r3mb_da_hdrs(al_cdr(Hdrs), Blocks, Nb, PredsM, Hm, Bi, Idom, Pc, Rn, DefM, LenM, Edits, Chg);
                false ->
                    R = xa_air_r3mb_da_blks(Bks, Blocks, Km, DefM, Edits, Chg),
                    xa_air_r3mb_da_hdrs(
                        al_cdr(Hdrs),
                        Blocks,
                        Nb,
                        PredsM,
                        Hm,
                        Bi,
                        Idom,
                        Pc,
                        Rn,
                        DefM,
                        LenM,
                        al_car(R),
                        al_cdr(R)
                    )
            end
    end.

%% Constant step `k` (`-2..2`) if `op` is `p`, `p +/- k`, or `(l.sar (l.add/sub (l.shl p 3) 8*k) 3)`, else `99`.
% local
% -spec xa_air_r3mb_step(any(), any(), any()) -> integer().
xa_air_r3mb_step(Op, P, DefM) ->
    case (not (xa_air_v_op_tag(Op) =:= var)) of
        true -> 99;
        false -> case (xa_air_v_op_arg1(Op) =:= P) of
            true -> 0;
            false -> Ins = maps:get(xa_air_v_op_arg1(Op), DefM, nil),
            Iop = case (Ins =:= nil orelse Ins =:= []) of
                true -> "";
                false -> al_str(xa_air_inst_op(Ins))
            end,
            As = case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false -> xa_air_inst_args(Ins)
            end,
            case (((Iop =:= "l.add") orelse (Iop =:= "l.sub")) andalso
                (xa_list_len(As) =:= 2) andalso
                (al_nth(0, As) =:= [var, P]) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) >= -2) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =< 2)) of
                true -> case (Iop =:= "l.sub") of
                    true -> al_wrap((0 - xa_air_v_op_arg1(al_nth(1, As))));
                    false -> xa_air_v_op_arg1(al_nth(1, As))
                end;
                false -> case ((Iop =:= "l.sar") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (al_nth(1, As) =:= ['imm-i', 3]) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var)) of
                    true -> Ai = maps:get(xa_air_v_op_arg1(al_nth(0, As)), DefM, nil),
                    Aop = case (Ai =:= nil orelse Ai =:= []) of
                        true -> "";
                        false -> al_str(xa_air_inst_op(Ai))
                    end,
                    Aas = case (Ai =:= nil orelse Ai =:= []) of
                        true -> nil;
                        false -> xa_air_inst_args(Ai)
                    end,
                    case (((Aop =:= "l.add") orelse (Aop =:= "l.sub")) andalso
                        (xa_list_len(Aas) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, Aas)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, Aas)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Aas)))) andalso
                        ((xa_air_v_op_arg1(al_nth(1, Aas)) band 7) =:= 0) andalso
                        (xa_air_v_op_arg1(al_nth(1, Aas)) >= -16) andalso
                        (xa_air_v_op_arg1(al_nth(1, Aas)) =< 16) andalso
                        al_truthy(begin
                            Si = maps:get(xa_air_v_op_arg1(al_nth(0, Aas)), DefM, nil),
                            ((not (Si =:= nil orelse Si =:= [])) andalso
                                (al_str(xa_air_inst_op(Si)) =:= "l.shl") andalso
                                (xa_air_inst_args(Si) =:= [[var, P], ['imm-i', 3]]))
                        end)) of
                        true ->
                            K = (xa_air_v_op_arg1(al_nth(1, Aas)) bsr 3),
                            case (Aop =:= "l.sub") of
                                true -> al_wrap((0 - K));
                                false -> K
                            end;
                        false -> 99
                    end;
                    false -> 99
                end
            end
        end
    end.

%% Match header `h` guard on `i64` param `idx` (`'up` or `'down`), accepting `nz-d` (`idx == 0`) strictly on `'up` for `idx`.
% local
% -spec xa_air_r3mb_hdr_guard(integer(), list(), any(), any(), any()) -> any().
xa_air_r3mb_hdr_guard(H, Blocks, Bi, Body, DefM) ->
    Hb = al_at(Blocks, H),
    His = xa_air_blk_insts(Hb),
    Tm = xa_air_blk_term(Hb),
    Hps = xa_air_blk_params(Hb),
    case ((Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
        (Hps =:= nil orelse Hps =:= []) orelse
        (al_len(His) =:= 0)) of
        true -> nil;
        false ->
            Tas = xa_air_term_args(Tm),
            C0 = case ((xa_list_len(Tas) >= 3) andalso (xa_air_v_op_tag(al_nth(0, Tas)) =:= var)) of
                true -> xa_air_v_op_arg1(al_nth(0, Tas));
                false -> ""
            end,
            Ci = maps:get(C0, DefM, nil),
            Cop = case (Ci =:= nil orelse Ci =:= []) of
                true -> "";
                false -> al_str(xa_air_inst_op(Ci))
            end,
            Cas = case (Ci =:= nil orelse Ci =:= []) of
                true -> nil;
                false -> xa_air_inst_args(Ci)
            end,
            F0 = case ((xa_list_len(Tas) >= 3) andalso (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')) of
                true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil);
                false -> nil
            end,
            case ((Cop =:= "l.eq") andalso
                (xa_list_len(Cas) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                (al_nth(1, Cas) =:= ['imm-i', 0]) andalso
                (not (F0 =:= nil orelse F0 =:= [])) andalso
                (not (F0 =:= H)) andalso
                al_null(xa_air_blk_params(al_at(Blocks, F0)))) of
                true ->
                    G = xa_air_r3mb_cmp_blk(F0, Hps, Blocks, Bi, Body, DefM),
                    case ((G =:= nil orelse G =:= []) orelse
                        (not (al_car(G) =:= up)) orelse
                        (not (al_nth(0, Cas) =:= [var, al_nth(1, G)]))) of
                        true -> nil;
                        false -> xa_append_fast(G, [C0])
                    end;
                false ->
                    G_1 = xa_air_r3mb_cmp_blk(H, Hps, Blocks, Bi, Body, DefM),
                    case (G_1 =:= nil orelse G_1 =:= []) of
                        true -> nil;
                        false -> xa_append_fast(G_1, [nil])
                    end
            end
    end.

%% Index of `i64` param `pn` in `ps`, or `-1`.
% local
% -spec xa_air_r3mb_ppos(any(), any(), integer()) -> integer().
xa_air_r3mb_ppos(Ps, Pn, J) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> -1;
        false -> case ((xa_air_v_param_name(al_car(Ps)) =:= Pn) andalso
            (al_str(xa_air_v_param_type(al_car(Ps))) =:= "i64")) of
            true -> J;
            false -> xa_air_r3mb_ppos(al_cdr(Ps), Pn, al_wrap((J + 1)))
        end
    end.

%% Match `'up` (`idx [+1] < lim`) or `'down` (`idx >= lo`) loop exit compare in block `b` using `body` membership.
% local
% -spec xa_air_r3mb_cmp_blk(integer(), any(), list(), any(), any(), any()) -> any().
xa_air_r3mb_cmp_blk(B, Hps, Blocks, Bi, Body, DefM) ->
    Tm = xa_air_blk_term(al_at(Blocks, B)),
    Tas = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm)
    end,
    case ((Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
        (xa_list_len(Tas) < 3) orelse
        (not (xa_air_v_op_tag(al_nth(0, Tas)) =:= var)) orelse
        (not (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref')) orelse
        (not (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref'))) of
        true -> nil;
        false ->
            Ci = maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), DefM, nil),
            Cop = case (Ci =:= nil orelse Ci =:= []) of
                true -> "";
                false -> al_str(xa_air_inst_op(Ci))
            end,
            Cas = case (Ci =:= nil orelse Ci =:= []) of
                true -> nil;
                false -> xa_air_inst_args(Ci)
            end,
            Tid = maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil),
            Fid = maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil),
            case ((Tid =:= nil orelse Tid =:= []) orelse
                (Fid =:= nil orelse Fid =:= []) orelse
                (not (xa_list_len(Cas) =:= 2))) of
                true -> nil;
                false ->
                    A0 = al_nth(0, Cas),
                    A1 = al_nth(1, Cas),
                    TIn = maps:is_key(Tid, Body),
                    FIn = maps:is_key(Fid, Body),
                    Iv0 = case (not (xa_air_v_op_tag(A0) =:= var)) of
                        true -> nil;
                        false -> case (xa_air_r3mb_ppos(Hps, xa_air_v_op_arg1(A0), 0) >= 0) of
                            true -> al_cons(xa_air_v_op_arg1(A0), 0);
                            false -> Ai = maps:get(xa_air_v_op_arg1(A0), DefM, nil),
                            Aas = case ((not (Ai =:= nil orelse Ai =:= [])) andalso (al_str(xa_air_inst_op(Ai)) =:= "l.add")) of
                                true -> xa_air_inst_args(Ai);
                                false -> nil
                            end,
                            case ((xa_list_len(Aas) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, Aas)) =:= var) andalso
                                (al_nth(1, Aas) =:= ['imm-i', 1]) andalso
                                (xa_air_r3mb_ppos(Hps, xa_air_v_op_arg1(al_nth(0, Aas)), 0) >= 0)) of
                                true -> al_cons(xa_air_v_op_arg1(al_nth(0, Aas)), 1);
                                false -> nil
                            end
                        end
                    end,
                    case (Iv0 =:= nil orelse Iv0 =:= []) of
                        true -> nil;
                        false ->
                            Idx = al_car(Iv0),
                            Off = al_cdr(Iv0),
                            Ip = xa_air_r3mb_ppos(Hps, Idx, 0),
                            Lp = case (xa_air_v_op_tag(A1) =:= var) of
                                true -> xa_air_r3mb_ppos(Hps, xa_air_v_op_arg1(A1), 0);
                                false -> -1
                            end,
                            LoOk = case (xa_air_v_op_tag(A1) =:= var) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case (xa_air_v_op_tag(A1) =:= 'imm-i') of
                                        true ->
                                            case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A1))) of
                                                true ->
                                                    (xa_air_v_op_arg1(A1) >= 0);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end,
                            case ((Cop =:= "l.ge") andalso
                                (Off =:= 0) andalso
                                al_truthy(FIn) andalso
                                ((Lp >= 0) orelse (xa_air_v_op_tag(A1) =:= var))) of
                                true -> [up, Idx, Ip, A1, Lp, 0, Fid];
                                false -> case ((Cop =:= "l.lt") andalso
                                    al_truthy(TIn) andalso
                                    ((Lp >= 0) orelse (xa_air_v_op_tag(A1) =:= var))) of
                                    true -> [up, Idx, Ip, A1, Lp, Off, Tid];
                                    false -> case ((Cop =:= "l.lt") andalso (Off =:= 0) andalso al_truthy(FIn) andalso al_truthy(LoOk)) of
                                        true -> [down, Idx, Ip, A1, Lp, 0, Fid];
                                        false -> case ((Cop =:= "l.ge") andalso (Off =:= 0) andalso al_truthy(TIn) andalso al_truthy(LoOk)) of
                                            true -> [down, Idx, Ip, A1, Lp, 0, Tid];
                                            false -> nil
                                        end
                                    end
                                end
                            end
                    end
            end
    end.

%% Verify every back-edge advances `idx` (and optional `lim`) monotonically inside `tbid` (never both `ks > 0` and `ls < 0`).
% local
% -spec xa_air_r3mb_all_backs(any(), integer(), any(), any(), any(), integer(), any(), integer(), integer(), list(), any(), integer(), any(), integer(), integer()) -> any().
xa_air_r3mb_all_backs(Backs, H, Hnm, Dir, Idx, Ip, Lim, Lp, Tbid, Blocks, Idom, Nb, DefM, S, Ld) ->
    case (Backs =:= nil orelse Backs =:= []) of
        true ->
            case (S =:= 0) of
                true -> nil;
                false -> al_cons(S, Ld)
            end;
        false ->
            Pb = al_car(Backs),
            Ea = xa_air_opt_loop_edge_args(al_at(Blocks, Pb), Hnm),
            case (not (is_list(Ea) andalso Ea =/= [])) of
                true -> nil;
                false ->
                    Ks = xa_air_r3mb_step(al_nth(Ip, Ea), Idx, DefM),
                    Ls = case (Lp >= 0) of
                        true -> xa_air_r3mb_step(al_nth(Lp, Ea), xa_air_v_op_arg1(Lim), DefM);
                        false -> 0
                    end,
                    InT = xa_air_r1_dom_p(Tbid, Pb, Idom, Nb),
                    Ok = case (Dir =:= up) of
                        true -> case ((Ks =:= 0) orelse (al_truthy(InT) andalso ((Ks =:= 1) orelse (Ks =:= 2)))) of
                            true ->
                                case ((Ls =:= 0) orelse (al_truthy(InT) andalso (Ls =:= -2))) of
                                    true ->
                                        ((not ((Ks > 0) andalso (Ls < 0))) andalso ((Ks =:= 0) orelse (S =:= 0) orelse (Ks =:= S)));
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case (Dir =:= down) of
                            true -> case ((Ks =:= 0) orelse (al_truthy(InT) andalso (Ks =:= -1))) of
                                true ->
                                    (Ls =:= 0);
                                false -> nil
                            end;
                            false -> nil
                        end
                    end,
                    case (not al_truthy(Ok)) of
                        true -> nil;
                        false ->
                            xa_air_r3mb_all_backs(
                                al_cdr(Backs),
                                H,
                                Hnm,
                                Dir,
                                Idx,
                                Ip,
                                Lim,
                                Lp,
                                Tbid,
                                Blocks,
                                Idom,
                                Nb,
                                DefM,
                                case (Ks =:= 0) of
                                    true -> S;
                                    false -> Ks
                                end,
                                case (Ls =:= 0) of
                                    true -> Ld;
                                    false -> Ls
                                end
                            )
                    end
            end
    end.

%% True when `a0` of `(l.ult a0 L)` inside `tbid` is guaranteed `<u L` by Mode-3B spec `sp` (`lim - 2` requires `s == 2` or `off == 1`).
% local
% -spec xa_air_r3mb_ult_hit_p(any(), integer(), any(), any(), integer(), any()) -> any().
xa_air_r3mb_ult_hit_p(A0, B, Sp, Idom, Nb, DefM) ->
    case (not al_truthy(xa_air_r1_dom_p(al_at(Sp, 6), B, Idom, Nb))) of
        true -> nil;
        false ->
            Dir = al_at(Sp, 0),
            Idx = al_at(Sp, 1),
            Lim = al_at(Sp, 2),
            S = al_at(Sp, 3),
            Ld = al_at(Sp, 4),
            Base = al_at(Sp, 7),
            case (Dir =:= up) of
                true -> Ki = xa_air_r3mb_step(A0, Idx, DefM),
                Kl = case (xa_air_v_op_tag(Lim) =:= var) of
                    true -> xa_air_r3mb_step(A0, xa_air_v_op_arg1(Lim), DefM);
                    false -> 99
                end,
                ((Ki =:= 0) orelse
                    ((S =:= 2) andalso (Ki =:= 1)) orelse
                    ((Ld =:= -2) andalso
                        ((Kl =:= -1) orelse ((Kl =:= -2) andalso ((S =:= 2) orelse (al_at(Sp, 5) =:= 1))))));
                false -> case (Dir =:= down) of
                    true -> case (Base =:= nil orelse Base =:= []) of
                        true -> (xa_air_r3mb_step(A0, Idx, DefM) =:= 0);
                        false ->
                            case (xa_air_v_op_tag(A0) =:= var) of
                                true ->
                                    begin
                                        Di = maps:get(xa_air_v_op_arg1(A0), DefM, nil),
                                        As = case ((not (Di =:= nil orelse Di =:= [])) andalso (al_str(xa_air_inst_op(Di)) =:= "l.add")) of
                                            true -> xa_air_inst_args(Di);
                                            false -> nil
                                        end,
                                        ((xa_list_len(As) =:= 2) andalso
                                            (((al_nth(0, As) =:= [var, Base]) andalso (al_nth(1, As) =:= [var, Idx])) orelse
                                                ((al_nth(1, As) =:= [var, Base]) andalso (al_nth(0, As) =:= [var, Idx]))))
                                    end;
                                false -> nil
                            end
                    end;
                    false -> nil
                end
            end
    end.

%% Count foldable `l.ult` sites in `bids` (or locate optional `'down` invariant `base` when `sp` is nil).
% local
% -spec xa_air_r3mb_scan_hits(any(), list(), any(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_r3mb_scan_hits(Bids, Blocks, Sp, Idx, Lv, Idom, Nb, DefM, Acc) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Acc;
        false ->
            B = al_car(Bids),
            Iv = xa_air_blk_insts(al_at(Blocks, B)),
            R = xa_air_r3mb_scan_is(Iv, 0, al_len(Iv), B, Sp, Idx, Lv, Idom, Nb, DefM, Acc),
            case ((Sp =:= nil orelse Sp =:= []) andalso (not (R =:= nil orelse R =:= []))) of
                true -> R;
                false -> xa_air_r3mb_scan_hits(al_cdr(Bids), Blocks, Sp, Idx, Lv, Idom, Nb, DefM, R)
            end
    end.

%% Instruction scan helper for `xa-air-r3mb-scan-hits`.
% local
% -spec xa_air_r3mb_scan_is(list(), integer(), integer(), integer(), any(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_r3mb_scan_is(Iv, I, N, B, Sp, Idx, Lv, Idom, Nb, DefM, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Iv, I),
            As = xa_air_inst_args(Ins),
            Ok = ((al_str(xa_air_inst_op(Ins)) =:= "l.ult") andalso
                (xa_list_len(As) =:= 2) andalso
                (al_nth(1, As) =:= [
                    var,
                    case (Sp =:= nil orelse Sp =:= []) of
                        true -> Lv;
                        false -> al_at(Sp, 8)
                    end
                ])),
            case (not (Sp =:= nil orelse Sp =:= [])) of
                true ->
                    xa_air_r3mb_scan_is(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        B,
                        Sp,
                        Idx,
                        Lv,
                        Idom,
                        Nb,
                        DefM,
                        case (al_truthy(Ok) andalso al_truthy(xa_air_r3mb_ult_hit_p(al_nth(0, As), B, Sp, Idom, Nb, DefM))) of
                            true -> al_wrap((Acc + 1));
                            false -> Acc
                        end
                    );
                false ->
                    Di = case (al_truthy(Ok) andalso (xa_air_v_op_tag(al_nth(0, As)) =:= var)) of
                        true -> maps:get(xa_air_v_op_arg1(al_nth(0, As)), DefM, nil);
                        false -> nil
                    end,
                    Das = case ((not (Di =:= nil orelse Di =:= [])) andalso (al_str(xa_air_inst_op(Di)) =:= "l.add")) of
                        true -> xa_air_inst_args(Di);
                        false -> nil
                    end,
                    B0 = case ((xa_list_len(Das) =:= 2) andalso
                        (al_nth(1, Das) =:= [var, Idx]) andalso
                        (xa_air_v_op_tag(al_nth(0, Das)) =:= var)) of
                        true -> xa_air_v_op_arg1(al_nth(0, Das));
                        false -> case ((xa_list_len(Das) =:= 2) andalso
                            (al_nth(0, Das) =:= [var, Idx]) andalso
                            (xa_air_v_op_tag(al_nth(1, Das)) =:= var)) of
                            true -> xa_air_v_op_arg1(al_nth(1, Das));
                            false -> nil
                        end
                    end,
                    case (not (B0 =:= nil orelse B0 =:= [])) of
                        true -> B0;
                        false -> xa_air_r3mb_scan_is(Iv, al_wrap((I + 1)), N, B, Sp, Idx, Lv, Idom, Nb, DefM, Acc)
                    end
            end
    end.

%% Pick first dominating `len-m` var `L` with `>= 1` foldable `l.ult` site in `bks`.
% local
% -spec xa_air_r3mb_pick_len(any(), any(), integer(), list(), any(), any(), any(), integer(), integer(), integer(), integer(), any(), any(), integer(), any(), any(), any()) -> any().
xa_air_r3mb_pick_len(Lks, Bks, H, Blocks, Dir, Idx, Lim, S, Ld, Off, Tbid, NzD, Idom, Nb, DefM, LenM, Vt) ->
    case (Lks =:= nil orelse Lks =:= []) of
        true -> nil;
        false ->
            Lv = al_car(Lks),
            Lb = maps:get(Lv, LenM, nil),
            case ((Lb =:= nil orelse Lb =:= []) orelse
                (Lb =:= H) orelse
                (not al_truthy(xa_air_r1_dom_p(Lb, H, Idom, Nb)))) of
                true ->
                    xa_air_r3mb_pick_len(
                        al_cdr(Lks),
                        Bks,
                        H,
                        Blocks,
                        Dir,
                        Idx,
                        Lim,
                        S,
                        Ld,
                        Off,
                        Tbid,
                        NzD,
                        Idom,
                        Nb,
                        DefM,
                        LenM,
                        Vt
                    );
                false ->
                    Sp0 = al_vec([Dir, Idx, Lim, S, Ld, Off, Tbid, nil, Lv, NzD]),
                    case (xa_air_r3mb_scan_hits(Bks, Blocks, Sp0, Idx, Lv, Idom, Nb, DefM, 0) > 0) of
                        true -> Sp0;
                        false ->
                            Bs = case (Dir =:= down) of
                                true -> xa_air_r3mb_scan_hits(Bks, Blocks, nil, Idx, Lv, Idom, Nb, DefM, nil);
                                false -> nil
                            end,
                            Bdb = case (Bs =:= nil orelse Bs =:= []) of
                                true -> nil;
                                false -> al_nth(3, xa_air_v_val_entry(Bs, Vt))
                            end,
                            Sp1 = case ((not (Bs =:= nil orelse Bs =:= [])) andalso
                                (not (Bdb =:= nil orelse Bdb =:= [])) andalso
                                ((Bdb < 0) orelse ((not (Bdb =:= H)) andalso al_truthy(xa_air_r1_dom_p(Bdb, H, Idom, Nb))))) of
                                true -> al_vec([Dir, Idx, Lim, S, Ld, Off, Tbid, Bs, Lv, NzD]);
                                false -> nil
                            end,
                            case ((not (Sp1 =:= nil orelse Sp1 =:= [])) andalso
                                (xa_air_r3mb_scan_hits(Bks, Blocks, Sp1, Idx, Lv, Idom, Nb, DefM, 0) > 0)) of
                                true -> Sp1;
                                false ->
                                    xa_air_r3mb_pick_len(
                                        al_cdr(Lks),
                                        Bks,
                                        H,
                                        Blocks,
                                        Dir,
                                        Idx,
                                        Lim,
                                        S,
                                        Ld,
                                        Off,
                                        Tbid,
                                        NzD,
                                        Idom,
                                        Nb,
                                        DefM,
                                        LenM,
                                        Vt
                                    )
                            end
                    end
            end
    end.

%% Fold proven `l.ult`, `nz-d`, and nowrap `shl3`-step `l.sar 3` on `idx` (and `'up` `lim`) inside cloned fast `body` blocks.
% local
% -spec xa_air_r3mb_fold_is(list(), integer(), integer(), integer(), any(), any(), integer(), any(), any()) -> any().
xa_air_r3mb_fold_is(Iv, I, N, B, Sp, Idom, Nb, DefM, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            One = ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))),
            Dn = case al_truthy(One) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> ""
            end,
            NzD = al_at(Sp, 9),
            Idx = al_at(Sp, 1),
            IsS3 = case al_truthy(One) of
                true ->
                    ((Op =:= "l.sar") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (al_nth(1, As) =:= ['imm-i', 3]) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var));
                false -> nil
            end,
            Ki = case al_truthy(IsS3) of
                true -> xa_air_r3mb_step([var, Dn], Idx, DefM);
                false -> 99
            end,
            Kl = case ((al_at(Sp, 0) =:= up) andalso
                al_truthy(IsS3) andalso
                (Ki =:= 99) andalso
                (xa_air_v_op_tag(al_at(Sp, 2)) =:= var)) of
                true -> xa_air_r3mb_step([var, Dn], xa_air_v_op_arg1(al_at(Sp, 2)), DefM);
                false -> 99
            end,
            Ni = case ((not (NzD =:= nil orelse NzD =:= [])) andalso (Dn =:= NzD)) of
                true -> xa_air_mk_inst(
                    Ds,
                    "l.eq",
                    [['imm-i', 0], ['imm-i', 1]],
                    xa_air_inst_facts(Ins),
                    xa_air_inst_src(Ins),
                    xa_air_inst_attrs(Ins)
                );
                false -> case (al_truthy(One) andalso
                    (Op =:= "l.ult") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (al_nth(1, As) =:= [var, al_at(Sp, 8)]) andalso
                    al_truthy(xa_air_r3mb_ult_hit_p(al_nth(0, As), B, Sp, Idom, Nb, DefM))) of
                    true -> xa_air_mk_inst(
                        Ds,
                        "l.eq",
                        [['imm-i', 0], ['imm-i', 0]],
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    );
                    false -> case ((Ki >= -2) andalso (Ki =< 2) andalso (not (Ki =:= 0))) of
                        true -> xa_air_mk_inst(Ds, "l.add", [[var, Idx], ['imm-i', Ki]], nil, xa_air_inst_src(Ins), nil);
                        false -> case ((Kl >= -2) andalso (Kl =< 2) andalso (not (Kl =:= 0))) of
                            true -> xa_air_mk_inst(Ds, "l.add", [al_at(Sp, 2), ['imm-i', Kl]], nil, xa_air_inst_src(Ins), nil);
                            false -> Ins
                        end
                    end
                end
            end,
            xa_air_r3mb_fold_is(Iv, al_wrap((I + 1)), N, B, Sp, Idom, Nb, DefM, al_cons(Ni, Acc))
    end.

%% Chain dispatch guard clauses (`(insts . b1-var)`) into `br` blocks targeting `fast-ref` or `slow-ref`.
% local
% -spec xa_air_r3mb_chain(any(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r3mb_chain(Cls, K, DpNm, Dps, SlowRef, FastRef, Acc) ->
    Cl = al_car(Cls),
    Nm = case (K =:= 0) of
        true -> DpNm;
        false -> (DpNm ++ "_d" ++ al_str(K))
    end,
    Tref = case al_null(al_cdr(Cls)) of
        true -> FastRef;
        false -> ['blk-ref', (DpNm ++ "_d" ++ al_str(al_wrap((K + 1)))), nil]
    end,
    Blk = xa_air_mk_blk(
        -1,
        Nm,
        case (K =:= 0) of
            true -> Dps;
            false -> nil
        end,
        xa_air_list_to_vec(al_car(Cl)),
        xa_air_mk_term("br", [[var, al_cdr(Cl)], Tref, SlowRef], nil, nil),
        nil
    ),
    case al_null(al_cdr(Cls)) of
        true -> lists:reverse(al_cons(Blk, Acc));
        false -> xa_air_r3mb_chain(al_cdr(Cls), al_wrap((K + 1)), DpNm, Dps, SlowRef, FastRef, al_cons(Blk, Acc))
    end.

%% Build Mode-3B preheader dispatch blocks checking all overflow-free entry bounds.
% local
% -spec xa_air_r3mb_disp(any(), any(), any(), any(), integer(), integer(), any(), any()) -> any().
xa_air_r3mb_disp(DpNm, Hnm, Fnm, Hps, Ip, Lp, Sp, Vt) ->
    Dps = al_car(xa_air_r3ss_mk_arm_ps(Hps, 0, xa_air_r3mb_all_slots(Hps, 0, #{}), "_mbd", Vt, nil, #{})),
    Dpvs = xa_air_opt_loop_param_vars(Dps, nil),
    Io = al_nth(Ip, Dpvs),
    Lo = case (Lp >= 0) of
        true -> al_nth(Lp, Dpvs);
        false -> al_at(Sp, 2)
    end,
    Lv = [var, al_at(Sp, 8)],
    F0 = xa_air_opt_fresh_var("_mbc_", 0, Vt),
    F1 = xa_air_opt_fresh_var("_mbc_", al_cdr(F0), Vt),
    F2 = xa_air_opt_fresh_var("_mbc_", al_cdr(F1), Vt),
    F3 = xa_air_opt_fresh_var("_mbc_", al_cdr(F2), Vt),
    F4 = xa_air_opt_fresh_var("_mbc_", al_cdr(F3), Vt),
    F5 = xa_air_opt_fresh_var("_mbc_", al_cdr(F4), Vt),
    C0 = al_car(F0),
    C1 = al_car(F1),
    C2 = al_car(F2),
    C3 = al_car(F3),
    C4 = al_car(F4),
    C5 = al_car(F5),
    Cls = case (al_at(Sp, 0) =:= up) of
        true ->
            Cl0 = [
                al_cons([
                    xa_air_mk_inst(
                        [[C0, "b1"]],
                        "l.ge",
                        [
                            Io,
                            [
                                'imm-i',
                                case al_null(al_at(Sp, 9)) of
                                    true -> 0;
                                    false -> 1
                                end
                            ]
                        ],
                        nil,
                        nil,
                        nil
                    )
                ], C0),
                al_cons([xa_air_mk_inst([[C1, "b1"]], "l.ule", [Io, Lo], nil, nil, nil)], C1),
                al_cons([xa_air_mk_inst([[C2, "b1"]], "l.ule", [Lo, Lv], nil, nil, nil)], C2)
            ],
            case ((al_at(Sp, 3) =:= 2) andalso (al_at(Sp, 5) =:= 0)) of
                true ->
                    xa_append_fast(
                        Cl0,
                        [
                            al_cons([
                                xa_air_mk_inst([[C3, "i64"]], "l.xor", [Io, Lo], nil, nil, nil),
                                xa_air_mk_inst([[C4, "i64"]], "l.and", [[var, C3], ['imm-i', 1]], nil, nil, nil),
                                xa_air_mk_inst([[C5, "b1"]], "l.eq", [[var, C4], ['imm-i', 0]], nil, nil, nil)
                            ], C5)
                        ]
                    );
                false -> Cl0
            end;
        false ->
            Bs = al_at(Sp, 7),
            Cl0_1 = case (xa_air_v_op_tag(Lo) =:= 'imm-i') of
                true -> nil;
                false -> [al_cons([xa_air_mk_inst([[C0, "b1"]], "l.ge", [Lo, ['imm-i', 0]], nil, nil, nil)], C0)]
            end,
            case (Bs =:= nil orelse Bs =:= []) of
                true ->
                    xa_append_fast(
                        Cl0_1,
                        [al_cons([xa_air_mk_inst([[C1, "b1"]], "l.ult", [Io, Lv], nil, nil, nil)], C1)]
                    );
                false ->
                    xa_append_fast(
                        Cl0_1,
                        [
                            al_cons([xa_air_mk_inst([[C1, "b1"]], "l.ge", [Io, ['imm-i', 0]], nil, nil, nil)], C1),
                            al_cons([xa_air_mk_inst([[C2, "b1"]], "l.ult", [[var, Bs], Lv], nil, nil, nil)], C2),
                            al_cons([
                                xa_air_mk_inst([[C3, "i64"]], "l.add", [[var, Bs], Io], nil, nil, nil),
                                xa_air_mk_inst([[C4, "b1"]], "l.ult", [[var, C3], Lv], nil, nil, nil)
                            ], C4)
                        ]
                    )
            end
    end,
    xa_air_r3mb_chain(Cls, 0, DpNm, Dps, ['blk-ref', Hnm, Dpvs], ['blk-ref', Fnm, Dpvs], nil).

%% Build a full index map `0..len(ps)-1 -> t`.
% local
% -spec xa_air_r3mb_all_slots(any(), integer(), any()) -> any().
xa_air_r3mb_all_slots(Ps, J, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false -> xa_air_r3mb_all_slots(al_cdr(Ps), al_wrap((J + 1)), al_put(M, J, true))
    end.

%% Try Mode-3B preheader-versioned multi-latch BCE on the first eligible loop header in `hdrs` (`ml-only` prioritizes outer/multi-latch).
% local
% -spec xa_air_r3mb_ver_hdrs(any(), any(), list(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3mb_ver_hdrs(Hdrs, Fn, Blocks, Nb, PredsM, Hm, Bi, Idom, Pc, Rn, It, DefM, LenM, Lks, Vt, MlOnly) ->
    case (Hdrs =:= nil orelse Hdrs =:= []) of
        true -> nil;
        false ->
            H = al_car(Hdrs),
            Hb = al_at(Blocks, H),
            Hnm = al_str(xa_air_blk_name(Hb)),
            Hat = xa_air_blk_attrs(Hb),
            Backs = maps:get(H, Hm, nil),
            Body = xa_air_opt_licm_body_wl(Backs, al_put(#{}, H, true), PredsM, Rn),
            Bks = maps:keys(Body),
            Outs = xa_air_opt_licm_outside_preds(maps:get(H, PredsM, nil), Body, nil),
            Pre = case ((H > 0) andalso
                ((not al_truthy(MlOnly)) orelse al_pairp(al_cdr(Backs))) andalso
                (is_list(Outs) andalso Outs =/= []) andalso
                al_null(al_cdr(Outs)) andalso
                (not (al_car(Outs) =:= H)) andalso
                al_truthy(xa_air_v_has_attr_p(Hat, "loop-header")) andalso
                (not al_truthy(xa_air_v_has_attr_p(Hat, "r3mlb-done"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(Hat, "cold"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(Hat, "handler"))) andalso
                (not maps:is_key(Hnm, It)) andalso
                al_truthy(xa_air_r3mb_pure_body_p(Bks, Blocks))) of
                true -> al_car(Outs);
                false -> -1
            end,
            Gd = case (Pre >= 0) of
                true -> xa_air_r3mb_hdr_guard(H, Blocks, Bi, Body, DefM);
                false -> nil
            end,
            Br = case (Gd =:= nil orelse Gd =:= []) of
                true -> nil;
                false ->
                    xa_air_r3mb_all_backs(
                        Backs,
                        H,
                        Hnm,
                        al_nth(0, Gd),
                        al_nth(1, Gd),
                        al_nth(2, Gd),
                        al_nth(3, Gd),
                        al_nth(4, Gd),
                        al_nth(6, Gd),
                        Blocks,
                        Idom,
                        Nb,
                        DefM,
                        0,
                        0
                    )
            end,
            LimOk = case (not (Br =:= nil orelse Br =:= [])) of
                true ->
                    case (al_nth(4, Gd) >= 0) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (xa_air_v_op_tag(al_nth(3, Gd)) =:= 'imm-i') of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    begin
                                        Ldb = al_nth(3, xa_air_v_val_entry(xa_air_v_op_arg1(al_nth(3, Gd)), Vt)),
                                        case (not (Ldb =:= nil orelse Ldb =:= [])) of
                                            true ->
                                                case (Ldb < 0) of
                                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                    _ ->
                                                        case (not (Ldb =:= H)) of true -> xa_air_r1_dom_p(Ldb, H, Idom, Nb); false -> nil end
                                                end;
                                            false -> nil
                                        end
                                    end
                            end
                    end;
                false -> nil
            end,
            Sp = case al_truthy(LimOk) of
                true ->
                    xa_air_r3mb_pick_len(
                        Lks,
                        Bks,
                        H,
                        Blocks,
                        al_nth(0, Gd),
                        al_nth(1, Gd),
                        al_nth(3, Gd),
                        al_car(Br),
                        al_cdr(Br),
                        al_nth(5, Gd),
                        al_nth(6, Gd),
                        al_nth(7, Gd),
                        Idom,
                        Nb,
                        DefM,
                        LenM,
                        Vt
                    );
                false -> nil
            end,
            Dsr = case (Sp =:= nil orelse Sp =:= []) of
                true -> nil;
                false -> xa_air_r3wg_dom_set(Blocks, 0, Nb, H, Idom, It, #{}, 0)
            end,
            Dset = case ((not (Dsr =:= nil orelse Dsr =:= [])) andalso (al_cdr(Dsr) =< 900)) of
                true -> al_car(Dsr);
                false -> nil
            end,
            Dks = case (Dset =:= nil orelse Dset =:= []) of
                true -> nil;
                false -> maps:keys(Dset)
            end,
            Db = case (Dset =:= nil orelse Dset =:= []) of
                true -> nil;
                false -> xa_air_r3wg_dset(Dks, -1, 0, Blocks, #{}, #{})
            end,
            Ok = case (not (Db =:= nil orelse Db =:= [])) of
                true ->
                    case al_truthy(xa_air_r2u_no_esc(Blocks, 0, Nb, Dset, al_car(Db))) of
                        true ->
                            xa_air_r2u_facts_clean_p(Fn, Blocks, al_car(Db));
                        false -> nil
                    end;
                false -> nil
            end,
            case (not al_truthy(Ok)) of
                true ->
                    xa_air_r3mb_ver_hdrs(
                        al_cdr(Hdrs),
                        Fn,
                        Blocks,
                        Nb,
                        PredsM,
                        Hm,
                        Bi,
                        Idom,
                        Pc,
                        Rn,
                        It,
                        DefM,
                        LenM,
                        Lks,
                        Vt,
                        MlOnly
                    );
                false ->
                    Sfx = xa_air_r2_pick_sfx("_mlf", maps:keys(al_car(Db)), maps:keys(al_cdr(Db)), Vt, Bi, 0),
                    Vren = xa_air_r2u_build_vren(maps:keys(al_car(Db)), Sfx, #{}),
                    DpNm = xa_air_opt_loop_fresh_blk((Hnm ++ "_mld"), "", H, Bi, #{}),
                    Dblks = xa_air_r3mb_disp(
                        DpNm,
                        Hnm,
                        (Hnm ++ Sfx),
                        xa_air_blk_params(Hb),
                        al_nth(2, Gd),
                        al_nth(4, Gd),
                        Sp,
                        Vt
                    ),
                    Fblks = xa_air_r3ml_clone(
                        Dks,
                        H,
                        "r3mlb-done",
                        Blocks,
                        Vren,
                        al_cdr(Db),
                        Sfx,
                        Sp,
                        Body,
                        Idom,
                        Nb,
                        DefM,
                        nil
                    ),
                    Npre = xa_air_opt_loop_retarget(al_at(Blocks, Pre), al_put(#{}, Hnm, DpNm), nil, nil),
                    F1 = xa_air_opt_l_fn_core(
                        xa_air_opt_rebuild_fn(
                            Fn,
                            xa_air_opt_l_append_blks(
                                xa_air_r3ml_mark_cold(Blocks, 0, Nb, H, "r3mlb-done", Pre, Npre, Dset, nil),
                                0,
                                Nb,
                                xa_append_fast(Dblks, Fblks),
                                nil
                            )
                        )
                    ),
                    case al_truthy(xa_air_opt_loop_fn_ok_p(F1)) of
                        true -> F1;
                        false ->
                            xa_air_r3mb_ver_hdrs(
                                al_cdr(Hdrs),
                                Fn,
                                Blocks,
                                Nb,
                                PredsM,
                                Hm,
                                Bi,
                                Idom,
                                Pc,
                                Rn,
                                It,
                                DefM,
                                LenM,
                                Lks,
                                Vt,
                                MlOnly
                            )
                    end
            end
    end.

%% Run `rem` rounds of Mode-3B preheader-versioned multi-latch BCE (multi-latch headers before inner single-latch).
% local
% -spec xa_air_r3mb_ver_rounds(any(), integer()) -> any().
xa_air_r3mb_ver_rounds(Fn, Rem) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    At = xa_air_fn_attrs(Fn),
    case ((Rem =< 0) orelse
        (Nb < 4) orelse
        (Nb > 1600) orelse
        al_truthy(xa_air_v_has_attr_p(At, "opt-size")) orelse
        al_truthy(xa_air_v_has_attr_p(At, "wproof-body")) orelse
        al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb))) of
        true -> Fn;
        false ->
            Bi = xa_air_fn_blkidx(Fn),
            Vt = xa_air_fn_valtbl(Fn),
            Pri = xa_air_opt_blks_pri(Blocks, Bi),
            PredsM = al_nth(0, Pri),
            Rpo = al_nth(1, Pri),
            Idom = al_nth(2, Pri),
            case ((not (xa_list_len(Rpo) =:= Nb)) orelse al_truthy(xa_air_opt_rpo_has_hcase_p(Rpo, Blocks))) of
                true -> Fn;
                false ->
                    Hm = xa_air_opt_licm_backedges(Rpo, Blocks, Bi, Idom, #{}),
                    Hdrs = xa_air_opt_licm_headers(Rpo, Hm, nil),
                    Pc = xa_air_opt_l_dp_pred_counts(Blocks, 0, Nb, Bi, #{}),
                    Rn = xa_air_opt_build_rpo_num(Rpo, 0, #{}),
                    It = xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}),
                    DefM = al_nth(0, xa_air_r1_scan_blks(Blocks, 0, Nb, #{}, #{}, #{}, #{})),
                    LenM = xa_air_bp_objlen_def_blk(Blocks, 0, Nb, Vt, #{}),
                    Lks = maps:keys(LenM),
                    Hit = begin
                        H0 = xa_air_r3mb_ver_hdrs(
                            Hdrs,
                            Fn,
                            Blocks,
                            Nb,
                            PredsM,
                            Hm,
                            Bi,
                            Idom,
                            Pc,
                            Rn,
                            It,
                            DefM,
                            LenM,
                            Lks,
                            Vt,
                            true
                        ),
                        case (not (H0 =:= nil orelse H0 =:= [])) of
                            true -> H0;
                            false ->
                                xa_air_r3mb_ver_hdrs(
                                    Hdrs,
                                    Fn,
                                    Blocks,
                                    Nb,
                                    PredsM,
                                    Hm,
                                    Bi,
                                    Idom,
                                    Pc,
                                    Rn,
                                    It,
                                    DefM,
                                    LenM,
                                    Lks,
                                    Vt,
                                    nil
                                )
                        end
                    end,
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> Fn;
                        false -> xa_air_r3mb_ver_rounds(Hit, al_wrap((Rem - 1)))
                    end
            end
    end.

%% Public Pass 3 entry: dominating-arena BCE (Mode 3A) + multi-latch monotone-IV BCE (Mode 3B).
xa_air_opt_r3_ml_bce_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false -> xa_air_r3mb_ver_rounds(xa_air_r3mb_dom_arena(Fn), 6)
    end.

%% Pass 4: scan instructions for invariant `(l.uge L k); (l.sub L k); (l.select g d 0)` triples to hoist/CSE.
% local
% -spec xa_air_r3hl_scan(list(), integer(), integer(), integer(), any(), any(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3hl_scan(Iv, I, N, B, LenM, Idom, Nb, UcntM, Seen, Hm, Sm, Acc, Chg) ->
    case (I >= N) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), Seen, Hm, Sm, Chg];
        false ->
            I0 = al_at(Iv, I),
            As0 = xa_air_inst_args(I0),
            Ds0 = xa_air_inst_dsts(I0),
            Ok0 = case (al_wrap((I + 3)) =< N) of
                true ->
                    case (al_str(xa_air_inst_op(I0)) =:= "l.uge") of
                        true ->
                            case (is_list(Ds0) andalso Ds0 =/= []) of
                                true ->
                                    case al_null(al_cdr(Ds0)) of
                                        true ->
                                            case (xa_list_len(As0) =:= 2) of
                                                true ->
                                                    case (xa_air_v_op_tag(al_nth(0, As0)) =:= var) of
                                                        true ->
                                                            case (xa_air_v_op_tag(al_nth(1, As0)) =:= 'imm-i') of
                                                                true ->
                                                                    case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As0)))) of
                                                                        true ->
                                                                            begin
                                                                                Lb = maps:get(xa_air_v_op_arg1(al_nth(0, As0)), LenM, nil),
                                                                                case (not (Lb =:= nil orelse Lb =:= [])) of
                                                                                    true ->
                                                                                        case (not (Lb =:= B)) of true -> xa_air_r1_dom_p(Lb, B, Idom, Nb); false -> nil end;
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
            I1 = case al_truthy(Ok0) of
                true -> al_at(Iv, al_wrap((I + 1)));
                false -> nil
            end,
            I2 = case al_truthy(Ok0) of
                true -> al_at(Iv, al_wrap((I + 2)));
                false -> nil
            end,
            Gn = case al_truthy(Ok0) of
                true -> xa_air_v_dst_name(al_car(Ds0));
                false -> ""
            end,
            Dn = case (al_truthy(Ok0) andalso al_pairp(xa_air_inst_dsts(I1))) of
                true -> xa_air_v_dst_name(al_car(xa_air_inst_dsts(I1)));
                false -> ""
            end,
            Ok = case al_truthy(Ok0) of
                true ->
                    ((al_str(xa_air_inst_op(I1)) =:= "l.sub") andalso
                        (xa_air_inst_args(I1) =:= As0) andalso
                        (al_str(xa_air_inst_op(I2)) =:= "l.select") andalso
                        al_pairp(xa_air_inst_dsts(I2)) andalso
                        (xa_air_inst_args(I2) =:= [[var, Gn], [var, Dn], ['imm-i', 0]]) andalso
                        (maps:get(Gn, UcntM, nil) =:= 1) andalso
                        (maps:get(Dn, UcntM, nil) =:= 1));
                false -> nil
            end,
            case (not al_truthy(Ok)) of
                true ->
                    xa_air_r3hl_scan(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        B,
                        LenM,
                        Idom,
                        Nb,
                        UcntM,
                        Seen,
                        Hm,
                        Sm,
                        al_cons(I0, Acc),
                        Chg
                    );
                false ->
                    Lv = xa_air_v_op_arg1(al_nth(0, As0)),
                    Lb_1 = maps:get(Lv, LenM, nil),
                    Key = (Lv ++ ":" ++ al_str(xa_air_v_op_arg1(al_nth(1, As0)))),
                    Ln = xa_air_v_dst_name(al_car(xa_air_inst_dsts(I2))),
                    Ex = maps:get(Key, Seen, nil),
                    case (not (Ex =:= nil orelse Ex =:= [])) of
                        true ->
                            xa_air_r3hl_scan(
                                Iv,
                                al_wrap((I + 3)),
                                N,
                                B,
                                LenM,
                                Idom,
                                Nb,
                                UcntM,
                                Seen,
                                Hm,
                                al_put(Sm, Ln, [var, Ex]),
                                Acc,
                                true
                            );
                        false ->
                            xa_air_r3hl_scan(
                                Iv,
                                al_wrap((I + 3)),
                                N,
                                B,
                                LenM,
                                Idom,
                                Nb,
                                UcntM,
                                al_put(Seen, Key, Ln),
                                al_put(Hm, Lb_1, [I2 | [I1 | al_cons(I0, maps:get(Lb_1, Hm, nil))]]),
                                Sm,
                                Acc,
                                true
                            )
                    end
            end
    end.

%% Scan all blocks for `xa-air-opt-r3-hoist-len-sub-fn`.
% local
% -spec xa_air_r3hl_blks(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r3hl_blks(Blocks, B, Nb, LenM, Idom, UcntM, Seen, Hm, Sm, Acc, Chg) ->
    case (B >= Nb) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), Hm, Sm, Chg];
        false ->
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_r3hl_scan(Iv, 0, al_len(Iv), B, LenM, Idom, Nb, UcntM, Seen, Hm, Sm, nil, nil),
            xa_air_r3hl_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                LenM,
                Idom,
                UcntM,
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R),
                al_cons(case al_truthy(al_nth(4, R)) of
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
                end, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(4, R) end
            )
    end.

%% Append hoisted `(l.uge; l.sub; l.select)` triples into their dominating defining blocks.
% local
% -spec xa_air_r3hl_ins(list(), integer(), integer(), any(), any()) -> any().
xa_air_r3hl_ins(Blocks, B, Nb, Hm, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Hi = maps:get(B, Hm, nil),
            Iv = xa_air_blk_insts(Blk),
            xa_air_r3hl_ins(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Hm,
                al_cons(case (Hi =:= nil orelse Hi =:= []) of
                    true -> Blk;
                    false ->
                        xa_air_mk_blk(
                            B,
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            xa_air_opt_licm_vec_append(Iv, 0, al_len(Iv), lists:reverse(Hi), nil),
                            xa_air_blk_term(Blk),
                            xa_air_blk_attrs(Blk)
                        )
                end, Acc)
            )
    end.

%% Public Pass 4 entry: hoist & CSE loop-invariant clamped `L - k` window-guard triples.
xa_air_opt_r3_hoist_len_sub_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Vt = xa_air_fn_valtbl(Fn),
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        (Nb < 3) orelse
        al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb))) of
        true -> Fn;
        false ->
            Idom = al_nth(2, xa_air_opt_blks_pri(Blocks, xa_air_fn_blkidx(Fn))),
            LenM = xa_air_bp_objlen_def_blk(Blocks, 0, Nb, Vt, #{}),
            R = case (al_len(LenM) =:= 0) of
                true -> [Blocks, #{}, #{}, nil];
                false ->
                    xa_air_r3hl_blks(
                        Blocks,
                        0,
                        Nb,
                        LenM,
                        Idom,
                        al_car(xa_air_r1_ucnt_blks(Blocks, 0, Nb, #{}, #{})),
                        #{},
                        #{},
                        #{},
                        nil,
                        nil
                    )
            end,
            case (not al_truthy(al_nth(3, R))) of
                true -> Fn;
                false ->
                    Nfn = xa_air_opt_rebuild_fn(
                        Fn,
                        xa_air_opt_apply_subst_blks(
                            xa_air_r3hl_ins(al_nth(0, R), 0, Nb, al_nth(1, R), nil),
                            0,
                            Nb,
                            al_nth(2, R),
                            nil
                        )
                    ),
                    case al_truthy(xa_air_opt_loop_fn_ok_p(Nfn)) of
                        true -> Nfn;
                        false -> Fn
                    end
            end
    end.

%% True when operand list `as` references any `uiv2xv_` reboxed exit var.
% local
xa_air_r3ml_ops_uivx_p(As) ->
    case (As =:= nil orelse As =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(As)) =:= var) andalso
            al_truthy(begin
                S = xa_air_v_op_arg1(al_car(As)),
                ((al_len(S) >= 7) andalso (al_sub(S, 0, 7) =:= "uiv2xv_"))
            end)) of
            true -> true;
            false -> xa_air_r3ml_ops_uivx_p(al_cdr(As))
        end
    end.

%% Scan `blocks` for pre-PTW `rt_fbip_*` (`'fbip`), `call.rt` `uiv2xv_` (`'uivx`), hot `(l.shl _ (i 3))` (`'shl3`), or hot `l.ult` (`'ult`).
% local
% -spec xa_air_r3ml_scan_blks(list(), integer(), integer(), any(), integer()) -> integer().
xa_air_r3ml_scan_blks(Blocks, B, Nb, Mode, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, B),
            At = xa_air_blk_attrs(Blk),
            Iv = xa_air_blk_insts(Blk),
            Hot = ((Mode =:= shl3) orelse (Mode =:= ult)),
            N1 = case (al_truthy(Hot) andalso
                (al_truthy(xa_air_v_has_attr_p(At, "cold")) orelse
                    al_truthy(xa_air_v_has_attr_p(At, "pwf-cold")))) of
                true -> Acc;
                false -> xa_air_r3ml_scan_iv(Iv, 0, al_len(Iv), Mode, Acc)
            end,
            case ((not al_truthy(Hot)) andalso (N1 > 0)) of
                true -> 1;
                false -> xa_air_r3ml_scan_blks(Blocks, al_wrap((B + 1)), Nb, Mode, N1)
            end
    end.

%% Instruction scan helper for `xa-air-r3ml-scan-blks`.
% local
% -spec xa_air_r3ml_scan_iv(list(), integer(), integer(), any(), integer()) -> integer().
xa_air_r3ml_scan_iv(Iv, I, N, Mode, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Hit = case (Mode =:= fbip) of
                true -> case (Op =:= "call.rt") of
                    true ->
                        case (is_list(As) andalso As =/= []) of
                            true ->
                                case (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') of
                                    true ->
                                        begin
                                            S = al_str(xa_air_v_op_arg1(al_car(As))),
                                            ((al_len(S) >= 8) andalso (al_sub(S, 0, 8) =:= "rt_fbip_"))
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case (Mode =:= uivx) of
                    true -> case (Op =:= "call.rt") of
                        true ->
                            case (is_list(As) andalso As =/= []) of
                                true ->
                                    xa_air_r3ml_ops_uivx_p(al_cdr(As));
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case (Mode =:= ult) of
                        true -> (Op =:= "l.ult");
                        false -> ((Op =:= "l.shl") andalso (xa_list_len(As) =:= 2) andalso (al_nth(1, As) =:= ['imm-i', 3]))
                    end
                end
            end,
            xa_air_r3ml_scan_iv(
                Iv,
                al_wrap((I + 1)),
                N,
                Mode,
                case al_truthy(Hit) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% True when `hs` contains a pure (call/alloc/safepoint-free) multi-latch loop header (`>= 2` back-edges).
% local
% -spec xa_air_r3ml_any_ml_p(any(), any(), any(), any(), list()) -> any().
xa_air_r3ml_any_ml_p(Hs, Hm, PredsM, Rn, Blocks) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> nil;
        false ->
            H = al_car(Hs),
            Backs = maps:get(H, Hm, nil),
            Ok = case al_pairp(al_cdr(Backs)) of
                true ->
                    xa_air_r3mb_pure_body_p(
                        maps:keys(xa_air_opt_licm_body_wl(Backs, al_put(#{}, H, true), PredsM, Rn)),
                        Blocks
                    );
                false -> nil
            end,
            case al_truthy(Ok) of
                true -> true;
                false -> xa_air_r3ml_any_ml_p(al_cdr(Hs), Hm, PredsM, Rn, Blocks)
            end
    end.

%% True when `fn` contains a pure multi-latch loop header (avoids perturbing single-latch AVX2 and call-containing loops).
% local
% -spec xa_air_r3ml_has_ml_p(any(), list(), integer()) -> any().
xa_air_r3ml_has_ml_p(Fn, Blocks, Nb) ->
    Bi = xa_air_fn_blkidx(Fn),
    Pri = xa_air_opt_blks_pri(Blocks, Bi),
    Rpo = al_nth(1, Pri),
    case (not (xa_list_len(Rpo) =:= Nb)) of
        true -> nil;
        false ->
            Hm = xa_air_opt_licm_backedges(Rpo, Blocks, Bi, al_nth(2, Pri), #{}),
            xa_air_r3ml_any_ml_p(
                maps:keys(Hm),
                Hm,
                al_nth(0, Pri),
                xa_air_opt_build_rpo_num(Rpo, 0, #{}),
                Blocks
            )
    end.

%% Public combined multi-latch loop driver called from `xa-air-opt-loop-fn` (`m4b` + all targets) and `xa-air-opt-r2-post-fn`.
xa_air_opt_r3_ml_loop_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        (Nb < 3) orelse
        (xa_air_r3ml_scan_blks(Blocks, 0, Nb, fbip, 0) > 0)) of
        true -> Fn;
        false -> case (not al_truthy(xa_air_r3ml_has_ml_p(Fn, Blocks, Nb))) of
            true -> F1 = xa_air_opt_r3_hoist_len_sub_fn(xa_air_r3mb_dom_arena(Fn)),
            case (F1 =:= Fn) of
                true -> Fn;
                false -> xa_air_opt_l_fn_core(F1)
            end;
            false -> F0 = xa_air_opt_r3_ml_unbox_iv_fn(Fn),
            F1_1 = case (F0 =:= Fn) of
                true -> Fn;
                false -> xa_air_opt_r3_sink_dom_fn(F0)
            end,
            F2 = xa_air_opt_r3_state_split_fn(F1_1),
            F2b = case (F2 =:= F1_1) of
                true -> F2;
                false -> xa_air_opt_r3_sink_dom_fn(xa_air_r3us_rounds(xa_air_opt_l_fn_core(F2), 3))
            end,
            F3 = xa_air_opt_r3_ml_bce_fn(F2b),
            F3b = case (F3 =:= F2b) of
                true -> F3;
                false -> xa_air_r3us_rounds(F3, 3)
            end,
            F4 = xa_air_opt_r3_hoist_len_sub_fn(F3b),
            case (F4 =:= Fn) of
                true -> Fn;
                false ->
                    DidBce = (not (F3 =:= F2b)),
                    DidBig = case DidBce of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            ((not (F2 =:= F1_1)) orelse (not (F4 =:= F3b)))
                    end,
                    F5 = case (not al_truthy(DidBig)) of
                        true -> F4;
                        false -> xa_air_opt_r3_dead_storex_fn(xa_air_opt_r2_memfwd_fn(xa_air_opt_r3_wrap_cse_fn(xa_air_opt_r3_fold_i32_cmp_fn(xa_air_opt_r3_dom_sar3_fn(F4)))))
                    end,
                    Out = xa_air_opt_r3_sink_dom_fn(xa_air_opt_r1_sar3_fn_ex(xa_air_r2j_loop(xa_air_opt_l_fn_core(F5), 64), true)),
                    Ob = xa_air_fn_blocks(Out),
                    Onb = al_len(Ob),
                    case (al_truthy(DidBce) orelse
                        (xa_air_r3ml_scan_blks(Ob, 0, Onb, ult, 0) < xa_air_r3ml_scan_blks(Blocks, 0, Nb, ult, 0)) orelse
                        (xa_air_r3ml_scan_blks(Ob, 0, Onb, shl3, 0) =< xa_air_r3ml_scan_blks(Blocks, 0, Nb, shl3, 0))) of
                        true -> Out;
                        false -> Fn
                    end
            end
        end
    end.

%% Checks `iv[i..n)` for redundant-BCE collapse: `'slow` requires read-only pure non-trapping non-`l.ult` non-SIMD ops; `'fast` forbids `v.*` ops.
% local
% -spec xa_air_r3db_iv_ok_p(list(), integer(), integer(), any()) -> boolean().
xa_air_r3db_iv_ok_p(Iv, I, N, Mode) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            case ((al_len(Op) >= 2) andalso (al_sub(Op, 0, 2) =:= "v.")) of
                true -> nil;
                false -> case (Mode =:= fast) of
                    true -> xa_air_r3db_iv_ok_p(Iv, al_wrap((I + 1)), N, Mode);
                    false -> Info = xa_air_op_info(Op),
                    case ((Info =:= nil orelse Info =:= []) orelse
                        al_truthy(xa_air_v_any_call_op_p(Op)) orelse
                        (Op =:= "l.ult") orelse
                        (not ((al_nth(4, Info) band 510) =:= 0)) orelse
                        (not ((al_nth(5, Info) band 2031) =:= 0))) of
                        true -> nil;
                        false -> xa_air_r3db_iv_ok_p(Iv, al_wrap((I + 1)), N, Mode)
                    end
                end
            end
    end.

%% Pushes target block indices from terminator operand list `as` onto `wl`.
% local
xa_air_r3db_targs(As, Bi, Wl) ->
    case (As =:= nil orelse As =:= []) of
        true -> Wl;
        false -> case (al_pairp(al_car(As)) andalso (al_car(al_car(As)) =:= 'blk-ref')) of
            true -> Ti = maps:get(al_nth(1, al_car(As)), Bi, nil),
            xa_air_r3db_targs(
                al_cdr(As),
                Bi,
                case (Ti =:= nil orelse Ti =:= []) of
                    true -> Wl;
                    false -> al_cons(Ti, Wl)
                end
            );
            false -> case (al_pairp(al_car(As)) andalso (al_car(al_car(As)) =:= 'sw-arm')) of
                true -> xa_air_r3db_targs(al_cons(al_nth(2, al_car(As)), al_cdr(As)), Bi, Wl);
                false -> xa_air_r3db_targs(al_cdr(As), Bi, Wl)
            end
        end
    end.

%% Verifies every block reachable from `wl` satisfies `mode` (`'slow` forbids traps/calls/side-effects/`l.ult`/SIMD; `'fast` forbids SIMD).
% local
% -spec xa_air_r3db_reach_ok_p(any(), any(), list(), any(), any()) -> boolean().
xa_air_r3db_reach_ok_p(Wl, Seen, Blocks, Bi, Mode) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Wl), Seen) of
            true -> xa_air_r3db_reach_ok_p(al_cdr(Wl), Seen, Blocks, Bi, Mode);
            false -> B = al_car(Wl),
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            case (not al_truthy(xa_air_r3db_iv_ok_p(Iv, 0, al_len(Iv), Mode))) of
                true -> nil;
                false -> case ((Top =:= "jump") orelse (Top =:= "br") orelse (Top =:= "switch")) of
                    true -> xa_air_r3db_reach_ok_p(
                        xa_air_r3db_targs(xa_air_term_args(Tm), Bi, al_cdr(Wl)),
                        al_put(Seen, B, true),
                        Blocks,
                        Bi,
                        Mode
                    );
                    false -> case ((Top =:= "ret") orelse
                        (Top =:= "tailcall") orelse
                        (Top =:= "tailcall.u") orelse
                        ((Mode =:= fast) andalso ((Top =:= "trap") orelse (Top =:= "unreachable")))) of
                        true -> xa_air_r3db_reach_ok_p(al_cdr(Wl), al_put(Seen, B, true), Blocks, Bi, Mode);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Collapses redundant BCE-versioning dispatches whose slow fallback loop is already trap-free and `l.ult`-free.
% local
% -spec xa_air_r3db_scan(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3db_scan(Blocks, D, Nb, Bi, Acc, Chg) ->
    case (D >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blocks
end, Chg);
        false ->
            Blk = al_at(Blocks, D),
            Tm = xa_air_blk_term(Blk),
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            R1 = case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (al_str(xa_air_term_op(Tm)) =:= "br") andalso
                (xa_list_len(Tas) =:= 3) andalso
                al_null(xa_air_term_attrs(Tm))) of
                true -> al_nth(1, Tas);
                false -> nil
            end,
            R2 = case (R1 =:= nil orelse R1 =:= []) of
                true -> nil;
                false -> al_nth(2, Tas)
            end,
            Si = case ((is_list(R1) andalso R1 =/= []) andalso (al_car(R1) =:= 'blk-ref')) of
                true -> maps:get(al_nth(1, R1), Bi, nil);
                false -> nil
            end,
            Ti = case ((is_list(R2) andalso R2 =/= []) andalso
                (al_car(R2) =:= 'blk-ref') andalso
                al_null(al_nth(2, R2))) of
                true -> maps:get(al_nth(1, R2), Bi, nil);
                false -> nil
            end,
            Tb = case ((not (Si =:= nil orelse Si =:= [])) andalso
                (not (Ti =:= nil orelse Ti =:= [])) andalso
                (not (Ti =:= D)) andalso
                (not (Si =:= D)) andalso
                (not (Ti =:= Si))) of
                true -> al_at(Blocks, Ti);
                false -> nil
            end,
            Ttm = case ((not (Tb =:= nil orelse Tb =:= [])) andalso
                al_null(xa_air_blk_params(Tb)) andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Tb), "lv-wdisp"))) andalso
                al_truthy(xa_air_r3db_iv_ok_p(xa_air_blk_insts(Tb), 0, al_len(xa_air_blk_insts(Tb)), slow))) of
                true -> xa_air_blk_term(Tb);
                false -> nil
            end,
            Ttas = case ((not (Ttm =:= nil orelse Ttm =:= [])) andalso
                (al_str(xa_air_term_op(Ttm)) =:= "br") andalso
                (xa_list_len(xa_air_term_args(Ttm)) =:= 3) andalso
                al_null(xa_air_term_attrs(Ttm))) of
                true -> xa_air_term_args(Ttm);
                false -> nil
            end,
            Fr = case (Ttas =:= nil orelse Ttas =:= []) of
                true -> nil;
                false -> al_nth(1, Ttas)
            end,
            Sr2 = case (Ttas =:= nil orelse Ttas =:= []) of
                true -> nil;
                false -> al_nth(2, Ttas)
            end,
            Fi = case ((is_list(Fr) andalso Fr =/= []) andalso
                (al_car(Fr) =:= 'blk-ref') andalso
                (is_list(Sr2) andalso Sr2 =/= []) andalso
                (al_car(Sr2) =:= 'blk-ref') andalso
                (al_nth(1, Sr2) =:= al_nth(1, R1)) andalso
                (al_nth(2, Sr2) =:= al_nth(2, R1)) andalso
                (al_nth(2, Fr) =:= al_nth(2, R1))) of
                true -> maps:get(al_nth(1, Fr), Bi, nil);
                false -> nil
            end,
            Fb = case ((not (Fi =:= nil orelse Fi =:= [])) andalso
                (not (Fi =:= Si)) andalso
                (not (Fi =:= Ti)) andalso
                (not (Fi =:= D))) of
                true -> al_at(Blocks, Fi);
                false -> nil
            end,
            Hit = case (not (Fb =:= nil orelse Fb =:= [])) of
                true ->
                    case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Fb), "lv-bce-fh")) of
                        true ->
                            case (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Fb), "lv-wfh"))) of
                                true ->
                                    case al_truthy(xa_air_r3db_reach_ok_p([Si], #{}, Blocks, Bi, slow)) of
                                        true ->
                                            xa_air_r3db_reach_ok_p([Fi], #{}, Blocks, Bi, fast);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Nbk = case al_truthy(Hit) of
                true ->
                    xa_air_mk_blk(
                        D,
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        xa_air_blk_insts(Blk),
                        xa_air_mk_term("jump", [R1], xa_air_term_src(Tm), nil),
                        xa_air_blk_attrs(Blk)
                    );
                false -> Blk
            end,
            xa_air_r3db_scan(
                Blocks,
                al_wrap((D + 1)),
                Nb,
                Bi,
                al_cons(Nbk, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Hit end
            )
    end.

%% Public entry: drop duplicate BCE-free loop clones left behind when post-IPA dominator propagation clears the fallback loop.
xa_air_opt_r3_drop_dup_bce_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        (Nb < 4) orelse
        al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb))) of
        true -> Fn;
        false ->
            R = xa_air_r3db_scan(Blocks, 0, Nb, xa_air_fn_blkidx(Fn), nil, nil),
            case (not al_truthy(al_cdr(R))) of
                true -> Fn;
                false ->
                    Out = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, al_car(R))),
                    case al_truthy(xa_air_opt_loop_fn_ok_p(Out)) of
                        true -> Out;
                        false -> Fn
                    end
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

