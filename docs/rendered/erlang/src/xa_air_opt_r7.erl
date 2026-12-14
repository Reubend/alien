% [Alien pure view (erlang) | 226 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_v_check_pack/9, xa_air_opt_r16_fixword_i32_p/3, xa_air_opt_r16_fixword_tag0_p/1, xa_air_opt_r16_inl_leaf_pwf_fns/2, xa_air_opt_r16_avx2_divsqrt_fn/1, xa_air_opt_r16_f64_divsqrt_slp_fn/1, xa_air_opt_r16_f64_divsqrt_slp_text/1, xa_air_opt_r17_hot_layout_fn/1, xa_air_r17sf_edge_ult_lim/9, xa_air_r17sf_dom_ub/5, xa_air_opt_r17_storex_fwd_fn/1, xa_air_r17sp_pure_op_p/1, xa_air_r17sp_find_pidx/3, xa_air_r17sp_stride_disj_p/6, xa_air_opt_r17_prom_entry_loop_fn/1, xa_air_r18lp_hdr_safe_p_ex/5, xa_air_r18lp_hdr_safe_p/4, xa_air_r18lp_collect/5, xa_air_opt_r18_prop_arg_len_fns_data/5, xa_air_opt_r18_post_r10_len_data/2, xa_air_opt_r18_range_fold_fn/1, xa_air_opt_r18_alg_sel_fn/1, xa_air_opt_r18_prop_len_text/1, xa_air_opt_r17_post_mod_text/1, xa_air_opt_r17_post_mod_fn/1]).

%% AIR-L verifier helper for `v.pack` / `v.packh` (hosted in `xa_air_opt_r7` to keep `xa_air_verify` under 3000 LOC).
% -spec xa_air_v_check_pack(string(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_v_check_pack(Opstr, Ndsts, D0ty, Args, Valtbl, FnName, BlkName, Src, Errs) ->
    HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
    Mty = case al_truthy(HasTy) of
        true -> xa_air_v_op_arg1(al_car(Args));
        false -> nil
    end,
    A0 = case (al_truthy(HasTy) andalso (xa_list_len(Args) =:= 3)) of
        true -> al_nth(1, Args);
        false -> nil
    end,
    A1 = case (al_truthy(HasTy) andalso (xa_list_len(Args) =:= 3)) of
        true -> al_nth(2, Args);
        false -> nil
    end,
    T0 = case (A0 =:= nil orelse A0 =:= []) of
        true -> nil;
        false -> xa_air_v_op_type(A0, Valtbl)
    end,
    T1 = case (A1 =:= nil orelse A1 =:= []) of
        true -> nil;
        false -> xa_air_v_op_type(A1, Valtbl)
    end,
    E1 = case ((Ndsts =:= 1) andalso
        al_truthy(HasTy) andalso
        al_truthy(xa_air_v_vec_type_p(D0ty)) andalso
        (al_str(al_nth(1, D0ty)) =:= "f64") andalso
        ((al_nth(2, D0ty) =:= 2) orelse ((Opstr =:= "v.pack") andalso (al_nth(2, D0ty) =:= 4))) andalso
        al_truthy(xa_air_type_eq_p(D0ty, Mty))) of
        true -> Errs;
        false ->
            xa_air_v_push_err(
                Errs,
                FnName,
                BlkName,
                Src,
                (Opstr ++ " must produce (vec f64 2|4) matching imm-type")
            )
    end,
    V2ty = [vec, "f64", 2],
    OkLanes = case (Opstr =:= "v.packh") of
        true -> case (not (T0 =:= nil orelse T0 =:= [])) of
            true ->
                case (not (T1 =:= nil orelse T1 =:= [])) of
                    true ->
                        case al_truthy(xa_air_type_eq_p(T0, V2ty)) of
                            true ->
                                xa_air_type_eq_p(T1, V2ty);
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end;
        false -> case (al_truthy(xa_air_v_vec_type_p(D0ty)) andalso (al_nth(2, D0ty) =:= 4)) of
            true -> case (not (T0 =:= nil orelse T0 =:= [])) of
                true ->
                    case (not (T1 =:= nil orelse T1 =:= [])) of
                        true ->
                            case al_truthy(xa_air_type_eq_p(T0, V2ty)) of
                                true ->
                                    xa_air_type_eq_p(T1, V2ty);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
            false -> case (not (T0 =:= nil orelse T0 =:= [])) of
                true ->
                    case (not (T1 =:= nil orelse T1 =:= [])) of
                        true ->
                            case ((al_str(T0) =:= "f64") andalso (al_str(T1) =:= "f64")) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_truthy(xa_air_type_eq_p(T0, V2ty)) of
                                        true ->
                                            xa_air_type_eq_p(T1, V2ty);
                                        false -> nil
                                    end
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end
    end,
    case al_truthy(OkLanes) of
        true -> E1;
        false -> xa_air_v_push_err(E1, FnName, BlkName, Src, (Opstr ++ " operand type mismatch"))
    end.

%% True when `vnm:i64` is directly defined by `(= (vnm i64) (l.sext (type i64) x:i32))` in `blocks`.
% local
% -spec xa_air_r16fw_sext32_p(string(), any(), list()) -> boolean().
xa_air_r16fw_sext32_p(Vnm, Valtbl, Blocks) ->
    Se = maps:get(Vnm, Valtbl, nil),
    Sb = case (Se =:= nil orelse Se =:= []) of
        true -> -1;
        false -> al_nth(3, Se)
    end,
    Si = case (Se =:= nil orelse Se =:= []) of
        true -> -1;
        false -> al_nth(4, Se)
    end,
    case is_number(Sb) of
        true ->
            case (Sb >= 0) of
                true ->
                    case is_number(Si) of
                        true ->
                            case (Si >= 0) of
                                true ->
                                    begin
                                        Sins = al_at(xa_air_blk_insts(al_at(Blocks, Sb)), Si),
                                        Sas = xa_air_inst_args(Sins),
                                        ((xa_air_opt_licm_opstr(xa_air_inst_op(Sins)) =:= "l.sext") andalso
                                            (xa_list_len(Sas) =:= 2) andalso
                                            (xa_air_v_op_tag(al_nth(0, Sas)) =:= 'imm-type') andalso
                                            (al_str(xa_air_v_op_arg1(al_nth(0, Sas))) =:= "i64") andalso
                                            (xa_air_v_op_tag(al_nth(1, Sas)) =:= var) andalso
                                            (al_str(xa_air_v_op_type(al_nth(1, Sas), Valtbl)) =:= "i32"))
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
% -spec xa_air_r16fw_op_i32_p(any(), any(), list()) -> boolean().
xa_air_r16fw_op_i32_p(Op, Valtbl, Blocks) ->
    Tg = xa_air_v_op_tag(Op),
    case (Tg =:= var) of
        true -> xa_air_r16fw_sext32_p(xa_air_v_op_arg1(Op), Valtbl, Blocks);
        false -> case ((Tg =:= 'imm-i') andalso al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(Op)))) of
            true -> ((xa_air_v_op_arg1(Op) >= -2147483648) andalso (xa_air_v_op_arg1(Op) =< 2147483647));
            false -> nil
        end
    end.

% local
% -spec xa_air_r16fw_pidx(any(), string(), integer()) -> integer().
xa_air_r16fw_pidx(Ps, Nm, I) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> -1;
        false -> case (xa_air_v_param_name(al_car(Ps)) =:= Nm) of
            true -> I;
            false -> xa_air_r16fw_pidx(al_cdr(Ps), Nm, al_wrap((I + 1)))
        end
    end.

% local
% -spec xa_air_r16fw_ops_ok(any(), string(), integer(), any(), list(), integer()) -> integer().
xa_air_r16fw_ops_ok(Ops, Bnm, Pidx, Valtbl, Blocks, Cnt) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Cnt;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(A)) =:= Bnm)) of
                true -> As = xa_air_v_op_arg2(A),
                case ((Pidx < xa_list_len(As)) andalso
                    al_truthy(xa_air_r16fw_op_i32_p(al_nth(Pidx, As), Valtbl, Blocks))) of
                    true -> xa_air_r16fw_ops_ok(al_cdr(Ops), Bnm, Pidx, Valtbl, Blocks, al_wrap((Cnt + 1)));
                    false -> -1
                end;
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_r16fw_ops_ok(al_cons(al_nth(2, A), al_cdr(Ops)), Bnm, Pidx, Valtbl, Blocks, Cnt);
                    false -> xa_air_r16fw_ops_ok(al_cdr(Ops), Bnm, Pidx, Valtbl, Blocks, Cnt)
                end
            end
    end.

% local
% -spec xa_air_r16fw_edges_ok(list(), integer(), integer(), string(), integer(), any(), integer()) -> integer().
xa_air_r16fw_edges_ok(Blocks, B, Nb, Bnm, Pidx, Valtbl, Cnt) ->
    case (B >= Nb) of
        true -> Cnt;
        false ->
            Tm = xa_air_blk_term(al_at(Blocks, B)),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> xa_air_r16fw_edges_ok(Blocks, al_wrap((B + 1)), Nb, Bnm, Pidx, Valtbl, Cnt);
                false ->
                    C1 = xa_air_r16fw_ops_ok(xa_air_term_args(Tm), Bnm, Pidx, Valtbl, Blocks, Cnt),
                    case (C1 < 0) of
                        true -> -1;
                        false -> xa_air_r16fw_edges_ok(Blocks, al_wrap((B + 1)), Nb, Bnm, Pidx, Valtbl, C1)
                    end
            end
    end.

%% True when `vnm:i64` is a non-entry, non-handler, non-inst-target block param whose EVERY incoming edge
%% passes a direct `sext32` var or `i32`-range immediate (`[-2^31, 2^31-1]`, zero cyclic self-refs).
% local
% -spec xa_air_r16fw_bp_i32_p(string(), any(), list()) -> boolean().
xa_air_r16fw_bp_i32_p(Vnm, Valtbl, Blocks) ->
    Se = maps:get(Vnm, Valtbl, nil),
    Sb = case (Se =:= nil orelse Se =:= []) of
        true -> -1;
        false -> al_nth(3, Se)
    end,
    Si = case (Se =:= nil orelse Se =:= []) of
        true -> -1;
        false -> al_nth(4, Se)
    end,
    Nb = al_len(Blocks),
    case (not (is_number(Sb) andalso (Sb > 0) andalso (Sb < Nb) andalso ((not is_number(Si)) orelse (Si < 0)))) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, Sb),
            Bnm = al_str(xa_air_blk_name(Blk)),
            Ps = xa_air_blk_params(Blk),
            Pidx = xa_air_r16fw_pidx(Ps, Vnm, 0),
            ((Pidx >= 0) andalso
                (al_str(xa_air_v_param_type(al_nth(Pidx, Ps))) =:= "i64") andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) andalso
                (not maps:is_key(Bnm, xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}))) andalso
                (xa_air_r16fw_edges_ok(Blocks, 0, Nb, Bnm, Pidx, Valtbl, 0) >= 1))
    end.

%% True when `w-nm` (operand of `l.fix.word`) is `(= (w-nm i64) (l.shl sx (i 3)))` where `sx:i64` is provably in `[-2^31, 2^31-1]`.
% -spec xa_air_opt_r16_fixword_i32_p(string(), any(), list()) -> boolean().
xa_air_opt_r16_fixword_i32_p(WNm, Valtbl, Blocks) ->
    We = maps:get(WNm, Valtbl, nil),
    Wb = case (We =:= nil orelse We =:= []) of
        true -> -1;
        false -> al_nth(3, We)
    end,
    Wi = case (We =:= nil orelse We =:= []) of
        true -> -1;
        false -> al_nth(4, We)
    end,
    case is_number(Wb) of
        true ->
            case (Wb >= 0) of
                true ->
                    case is_number(Wi) of
                        true ->
                            case (Wi >= 0) of
                                true ->
                                    begin
                                        Wins = al_at(xa_air_blk_insts(al_at(Blocks, Wb)), Wi),
                                        Wds = xa_air_inst_dsts(Wins),
                                        Was = xa_air_inst_args(Wins),
                                        case (xa_air_opt_licm_opstr(xa_air_inst_op(Wins)) =:= "l.shl") of
                                            true ->
                                                case (is_list(Wds) andalso Wds =/= []) of
                                                    true ->
                                                        case al_null(al_cdr(Wds)) of
                                                            true ->
                                                                case (al_str(xa_air_v_dst_type(al_car(Wds))) =:= "i64") of
                                                                    true ->
                                                                        case (xa_list_len(Was) =:= 2) of
                                                                            true ->
                                                                                case (xa_air_v_op_tag(al_nth(0, Was)) =:= var) of
                                                                                    true ->
                                                                                        case (xa_air_v_op_tag(al_nth(1, Was)) =:= 'imm-i') of
                                                                                            true ->
                                                                                                case (xa_air_v_op_arg1(al_nth(1, Was)) =:= 3) of
                                                                                                    true ->
                                                                                                        begin
                                                                                                            Sx = xa_air_v_op_arg1(al_nth(0, Was)),
                                                                                                            case xa_air_r16fw_sext32_p(Sx, Valtbl, Blocks) of
                                                                                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                                                _ ->
                                                                                                                    xa_air_r16fw_bp_i32_p(Sx, Valtbl, Blocks)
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
                                        end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when `ins` is `(l.fix.word w)` with explicit `(attr tag0 t)` (proves low 3 bits == 0, i.e., `"fix"`).
% -spec xa_air_opt_r16_fixword_tag0_p(any()) -> boolean().
xa_air_opt_r16_fixword_tag0_p(Ins) ->
    case (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.fix.word") of
        true ->
            xa_air_r5ub_tag0_true_p(xa_air_inst_attrs(Ins));
        false -> nil
    end.

% local
xa_air_r16il_small_cands(Fns, PtwM, BadM, Acc) ->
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
                                        (xa_list_len(xa_air_blk_params(al_at(Blocks, 0))) =:= xa_list_len(xa_air_fn_params(Fn))));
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
            xa_air_r16il_small_cands(
                al_cdr(Fns),
                PtwM,
                BadM,
                case ((Ni >= 0) andalso (Ni =< 80)) of
                    true -> al_put(Acc, Nm, al_cons(Fn, Ni));
                    false -> Acc
                end
            )
    end.

% local
% -spec xa_air_r16il_loop(any(), any(), integer(), integer()) -> any().
xa_air_r16il_loop(Fn, Cands, Rem, Budget) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Ceff = begin
        V = xa_air_fn_effects(Fn),
        case is_number(V) of
            true -> V;
            false -> 0
        end
    end,
    case ((Rem =< 0) orelse (Budget =< 0) orelse (Nb > 4800)) of
        true -> Fn;
        false ->
            H1 = xa_air_opt_ll_find_site_ex(
                0,
                Nb,
                xa_air_fn_name(Fn),
                xa_air_fn_rets(Fn),
                Ceff,
                Blocks,
                xa_air_fn_valtbl(Fn),
                Cands,
                Budget,
                5200,
                true
            ),
            Hit = case (not (H1 =:= nil orelse H1 =:= [])) of
                true -> H1;
                false ->
                    xa_air_opt_ll_find_site_ex(
                        0,
                        Nb,
                        xa_air_fn_name(Fn),
                        xa_air_fn_rets(Fn),
                        Ceff,
                        Blocks,
                        xa_air_fn_valtbl(Fn),
                        Cands,
                        Budget,
                        5200,
                        nil
                    )
            end,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> Fn;
                false ->
                    xa_air_r16il_loop(
                        xa_air_opt_ll_apply_pub(Fn, Hit),
                        Cands,
                        al_wrap((Rem - 1)),
                        al_wrap((Budget - al_nth(4, Hit)))
                    )
            end
    end.

%% Per-function R16 leaf-pwf inline task (order-preserving `pmap-vec` worker for >= 8 fns).
% local
xa_air_r16il_one(Fn, PtwM, Cands) ->
    Nm = xa_air_fn_name(Fn),
    At = xa_air_fn_attrs(Fn),
    Blocks = xa_air_fn_blocks(Fn),
    Ok = case maps:is_key(Nm, PtwM) of
        true ->
            case al_truthy(xa_air_opt_licm_tag_p(At, "loop-opt")) of
                true ->
                    ((not al_truthy(xa_air_v_has_attr_p(At, "opt-size"))) andalso
                        (not al_truthy(xa_air_v_has_attr_p(At, "wproof-body"))) andalso
                        (not al_truthy(xa_air_v_has_attr_p(At, "acr-preempt"))) andalso
                        (not al_truthy(xa_air_v_has_attr_p(At, "pure"))) andalso
                        (not al_truthy(xa_air_v_has_attr_p(At, "noalloc"))) andalso
                        (not al_truthy(xa_air_v_has_attr_p(At, "total"))) andalso
                        (not al_truthy(xa_air_opt_has_handler_p(Blocks, 0, al_len(Blocks)))));
                false -> nil
            end;
        false -> nil
    end,
    F1 = case al_truthy(Ok) of
        true -> xa_air_r16il_loop(Fn, Cands, 64, 4800);
        false -> Fn
    end,
    case (F1 =:= Fn) of
        true -> Fn;
        false -> xa_air_opt_l_cfg_dce(xa_air_opt_r5_stride_bce_fn(xa_air_opt_r6_vec_len_opt_fn(F1)))
    end.

% local
xa_air_r16il_par_task(T0) ->
    xa_air_r16il_one(al_nth(0, T0), al_nth(1, T0), al_nth(2, T0)).

% local
xa_air_r16il_mk_tasks(Fns, PtwM, Cands, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> xa_air_r16il_mk_tasks(al_cdr(Fns), PtwM, Cands, al_cons([al_car(Fns), PtwM, Cands], Acc))
    end.

% local
xa_air_r16il_map(Fns, PtwM, Cands, Acc) ->
    case ((Acc =:= nil orelse Acc =:= []) andalso (xa_list_len(Fns) >= 8)) of
        true -> xa_be_x64_vec_to_list(pmap_vec(fun xa_air_r16il_par_task/1, xa_air_r16il_mk_tasks(Fns, PtwM, Cands, nil)));
        false ->
            case (Fns =:= nil orelse Fns =:= []) of
                true -> lists:reverse(Acc);
                false -> xa_air_r16il_map(al_cdr(Fns), PtwM, Cands, al_cons(xa_air_r16il_one(al_car(Fns), PtwM, Cands), Acc))
            end
    end.

xa_air_opt_r16_inl_leaf_pwf_fns(Fns, PtwM) ->
    case (al_len(PtwM) =:= 0) of
        true -> Fns;
        false ->
            Bad0 = al_cdr(xa_air_r3lp_scan_c_fns(Fns, #{}, #{})),
            Cands = xa_air_r16il_small_cands(Fns, PtwM, Bad0, #{}),
            case (al_len(Cands) =:= 0) of
                true -> Fns;
                false -> xa_air_r16il_map(Fns, PtwM, Cands, nil)
            end
    end.

% local
% -spec xa_air_r16ds_pure_or_load_p(any()) -> boolean().
xa_air_r16ds_pure_or_load_p(Ins) ->
    case al_null(xa_air_inst_facts(Ins)) of
        true ->
            case al_null(xa_air_inst_attrs(Ins)) of
                true ->
                    begin
                        Op = al_str(xa_air_inst_op(Ins)),
                        ((Op =:= "l.fadd") orelse
                            (Op =:= "l.fsub") orelse
                            (Op =:= "l.fmul") orelse
                            (Op =:= "l.fdiv") orelse
                            (Op =:= "l.fsqrt") orelse
                            (Op =:= "l.fneg") orelse
                            (Op =:= "l.fabs") orelse
                            (Op =:= "l.bitcast") orelse
                            (Op =:= "l.load") orelse
                            (Op =:= "v.load") orelse
                            (Op =:= "v.add") orelse
                            (Op =:= "v.sub") orelse
                            (Op =:= "v.mul") orelse
                            (Op =:= "v.div") orelse
                            (Op =:= "v.sqrt") orelse
                            (Op =:= "v.broadcast") orelse
                            (Op =:= "v.pack") orelse
                            (Op =:= "v.packh") orelse
                            (Op =:= "v.extract") orelse
                            (Op =:= "l.add") orelse
                            (Op =:= "l.sub") orelse
                            (Op =:= "l.mul") orelse
                            (Op =:= "l.sext") orelse
                            (Op =:= "l.zext") orelse
                            (Op =:= "l.trunc") orelse
                            (Op =:= "h.const"))
                    end;
                false -> nil
            end;
        false -> nil
    end.

% local
% -spec xa_air_r16ds_nostore_range_p(list(), integer(), integer()) -> boolean().
xa_air_r16ds_nostore_range_p(Iv, Lo, Hi) ->
    case (Lo > Hi) of
        true -> true;
        false -> case (not al_truthy(xa_air_r16ds_pure_or_load_p(al_at(Iv, Lo)))) of
            true -> nil;
            false -> xa_air_r16ds_nostore_range_p(Iv, al_wrap((Lo + 1)), Hi)
        end
    end.

%% Recursively collect all SSA `var` names referenced anywhere in operand list `as`, descending into
%% composite CFG edge operands (`blk-ref` argument lists and `sw-arm` target refs) so `ext-m` never misses
%% a variable passed to a successor block parameter on `jump`, `br`, or `switch`!
% local
xa_air_r16ds_var_args(As, Acc) ->
    case (As =:= nil orelse As =:= []) of
        true -> Acc;
        false ->
            A = al_car(As),
            Tg = xa_air_v_op_tag(A),
            case (Tg =:= var) of
                true -> xa_air_r16ds_var_args(al_cdr(As), al_cons(xa_air_v_op_arg1(A), Acc));
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_r16ds_var_args(xa_append_fast(xa_air_v_op_arg2(A), al_cdr(As)), Acc);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_r16ds_var_args(al_cons(al_nth(2, A), al_cdr(As)), Acc);
                        false -> xa_air_r16ds_var_args(al_cdr(As), Acc)
                    end
                end
            end
    end.

% local
% -spec xa_air_r16ds_add_uses(any(), integer(), any()) -> any().
xa_air_r16ds_add_uses(Vs, Idx, Um) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Um;
        false ->
            V = al_car(Vs),
            Cur = maps:get(V, Um, nil),
            xa_air_r16ds_add_uses(al_cdr(Vs), Idx, al_put(Um, V, al_cons(Idx, Cur)))
    end.

% local
xa_air_r16ds_add_set(Vs, Sm) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Sm;
        false -> xa_air_r16ds_add_set(al_cdr(Vs), al_put(Sm, al_car(Vs), true))
    end.

% local
% -spec xa_air_r16ds_ext_blk(list(), integer(), integer(), any()) -> any().
xa_air_r16ds_ext_blk(Iv, I, N, Sm) ->
    case (I >= N) of
        true -> Sm;
        false ->
            xa_air_r16ds_ext_blk(
                Iv,
                al_wrap((I + 1)),
                N,
                xa_air_r16ds_add_set(xa_air_r16ds_var_args(xa_air_inst_args(al_at(Iv, I)), nil), Sm)
            )
    end.

% local
% -spec xa_air_r16ds_ext_uses(list(), integer(), integer(), integer(), any()) -> any().
xa_air_r16ds_ext_uses(Blks, K, Nb, Skip, Sm) ->
    case (K >= Nb) of
        true -> Sm;
        false ->
            Blk = al_at(Blks, K),
            Tm = xa_air_blk_term(Blk),
            S1 = case (Tm =:= nil orelse Tm =:= []) of
                true -> Sm;
                false -> xa_air_r16ds_add_set(xa_air_r16ds_var_args(xa_air_term_args(Tm), nil), Sm)
            end,
            S2 = case (K =:= Skip) of
                true -> S1;
                false ->
                    Iv = xa_air_blk_insts(Blk),
                    xa_air_r16ds_ext_blk(Iv, 0, al_len(Iv), S1)
            end,
            xa_air_r16ds_ext_uses(Blks, al_wrap((K + 1)), Nb, Skip, S2)
    end.

% local
% -spec xa_air_r16ds_scan_blk(list(), integer(), integer(), any(), any(), integer(), integer()) -> any().
xa_air_r16ds_scan_blk(Iv, I, N, Dm, Um, Nsq, Ndv) ->
    case (I >= N) of
        true -> [Dm, Um, Nsq, Ndv];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            Dm1 = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> al_put(Dm, xa_air_v_dst_name(al_car(Ds)), I);
                false -> Dm
            end,
            Um1 = xa_air_r16ds_add_uses(xa_air_r16ds_var_args(xa_air_inst_args(Ins), nil), I, Um),
            xa_air_r16ds_scan_blk(
                Iv,
                al_wrap((I + 1)),
                N,
                Dm1,
                Um1,
                case (Op =:= "l.fsqrt") of
                    true -> al_wrap((Nsq + 1));
                    false -> Nsq
                end,
                case (Op =:= "l.fdiv") of
                    true -> al_wrap((Ndv + 1));
                    false -> Ndv
                end
            )
    end.

% local
xa_air_r16ds_f64_dst_nm(Ins) ->
    Ds = xa_air_inst_dsts(Ins),
    case ((is_list(Ds) andalso Ds =/= []) andalso
        al_null(al_cdr(Ds)) andalso
        (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "f64") andalso
        al_null(xa_air_inst_facts(Ins)) andalso
        al_null(xa_air_inst_attrs(Ins))) of
        true -> xa_air_v_dst_name(al_car(Ds));
        false -> nil
    end.

% local
xa_air_r16ds_f64_var_nm(Opnd, Vt) ->
    case ((xa_air_v_op_tag(Opnd) =:= var) andalso (al_str(xa_air_v_op_type(Opnd, Vt)) =:= "f64")) of
        true -> xa_air_v_op_arg1(Opnd);
        false -> nil
    end.

%% Backward intra-block slice `S` in `[lo..j-1]` needed to compute worklist `wl`; returns `nil` if it hits `<= lo`
%% (depends on lane 1 at `lo`), exceeds `24` insts, or hits any non-hoistable instruction.
% local
% -spec xa_air_r16ds_slice(list(), integer(), any(), any(), any(), integer()) -> any().
xa_air_r16ds_slice(Iv, Lo, Dm, Wl, Sl, Cnt) ->
    case (Cnt > 24) of
        true -> nil;
        false -> case (Wl =:= nil orelse Wl =:= []) of
            true -> Sl;
            false -> V = al_car(Wl),
            D = maps:get(V, Dm, nil),
            case (D =:= nil orelse D =:= []) of
                true -> xa_air_r16ds_slice(Iv, Lo, Dm, al_cdr(Wl), Sl, Cnt);
                false -> case (D < Lo) of
                    true -> xa_air_r16ds_slice(Iv, Lo, Dm, al_cdr(Wl), Sl, Cnt);
                    false -> case (D =:= Lo) of
                        true -> nil;
                        false -> case maps:is_key(D, Sl) of
                            true -> xa_air_r16ds_slice(Iv, Lo, Dm, al_cdr(Wl), Sl, Cnt);
                            false -> case (not al_truthy(xa_air_r16ds_pure_or_load_p(al_at(Iv, D)))) of
                                true -> nil;
                                false -> xa_air_r16ds_slice(
                                    Iv,
                                    Lo,
                                    Dm,
                                    xa_air_r16ds_var_args(xa_air_inst_args(al_at(Iv, D)), al_cdr(Wl)),
                                    al_put(Sl, D, true),
                                    al_wrap((Cnt + 1))
                                )
                            end
                        end
                    end
                end
            end
        end
    end.

%% Return `(idx dst-nm)` if `v` has a single intra-block use (and zero external uses) matching `(l.fmul x v)` or `(l.fmul v x)`.
% local
% -spec xa_air_r16ds_match_mul(list(), string(), string(), any(), any(), any()) -> any().
xa_air_r16ds_match_mul(Iv, V, X, Um, ExtM, Vt) ->
    case maps:is_key(V, ExtM) of
        true -> nil;
        false ->
            Us = maps:get(V, Um, nil),
            case (not ((is_list(Us) andalso Us =/= []) andalso al_null(al_cdr(Us)))) of
                true -> nil;
                false ->
                    K = al_car(Us),
                    Ins = al_at(Iv, K),
                    Dnm = xa_air_r16ds_f64_dst_nm(Ins),
                    As = xa_air_inst_args(Ins),
                    case ((not (Dnm =:= nil orelse Dnm =:= [])) andalso
                        (al_str(xa_air_inst_op(Ins)) =:= "l.fmul") andalso
                        (xa_list_len(As) =:= 2)) of
                        true ->
                            A0 = xa_air_r16ds_f64_var_nm(al_nth(0, As), Vt),
                            A1 = xa_air_r16ds_f64_var_nm(al_nth(1, As), Vt),
                            case (((A0 =:= X) andalso (A1 =:= V)) orelse ((A0 =:= V) andalso (A1 =:= X))) of
                                true -> [K, Dnm];
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Return `(idx dst-nm num-nm)` if `v` has a single intra-block use (and zero external uses) matching `(l.fdiv num v)`.
% local
% -spec xa_air_r16ds_match_div(list(), string(), any(), any(), any()) -> any().
xa_air_r16ds_match_div(Iv, V, Um, ExtM, Vt) ->
    case maps:is_key(V, ExtM) of
        true -> nil;
        false ->
            Us = maps:get(V, Um, nil),
            case (not ((is_list(Us) andalso Us =/= []) andalso al_null(al_cdr(Us)))) of
                true -> nil;
                false ->
                    K = al_car(Us),
                    Ins = al_at(Iv, K),
                    Dnm = xa_air_r16ds_f64_dst_nm(Ins),
                    As = xa_air_inst_args(Ins),
                    case ((not (Dnm =:= nil orelse Dnm =:= [])) andalso
                        (al_str(xa_air_inst_op(Ins)) =:= "l.fdiv") andalso
                        (xa_list_len(As) =:= 2)) of
                        true ->
                            A0 = xa_air_r16ds_f64_var_nm(al_nth(0, As), Vt),
                            A1 = xa_air_r16ds_f64_var_nm(al_nth(1, As), Vt),
                            case ((not (A0 =:= nil orelse A0 =:= [])) andalso (A1 =:= V)) of
                                true -> [K, Dnm, A0];
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

% local
% -spec xa_air_r16ds_avail_p(string(), integer(), any(), any()) -> any().
xa_air_r16ds_avail_p(V, I, Dm, Sl) ->
    D = maps:get(V, Dm, nil),
    ((D =:= nil orelse D =:= []) orelse (D < I) orelse maps:is_key(D, Sl)).

% local
xa_air_r16ds_const_mem_info(Ins) ->
    Op = al_str(xa_air_inst_op(Ins)),
    As = xa_air_inst_args(Ins),
    case (((Op =:= "l.store") orelse (Op =:= "v.store")) andalso
        (xa_list_len(As) =:= 4) andalso
        al_null(xa_air_inst_facts(Ins)) andalso
        al_null(xa_air_inst_attrs(Ins)) andalso
        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
        (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
        (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(2, As))))) of
        true -> Sz = xa_air_r2m_ty_sz(xa_air_v_op_arg1(al_nth(0, As))),
        case (Sz > 0) of
            true -> [st, xa_air_v_op_arg1(al_nth(1, As)), xa_air_v_op_arg1(al_nth(2, As)), Sz];
            false -> nil
        end;
        false -> case (((Op =:= "l.load") orelse (Op =:= "v.load")) andalso
            (xa_list_len(As) =:= 3) andalso
            al_null(xa_air_inst_facts(Ins)) andalso
            al_null(xa_air_inst_attrs(Ins)) andalso
            (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
            (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
            (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(2, As))))) of
            true -> Sz_1 = xa_air_r2m_ty_sz(xa_air_v_op_arg1(al_nth(0, As))),
            case (Sz_1 > 0) of
                true -> [ld, xa_air_v_op_arg1(al_nth(1, As)), xa_air_v_op_arg1(al_nth(2, As)), Sz_1];
                false -> nil
            end;
            false -> nil
        end
    end.

% local
% -spec xa_air_r16ds_scan_range_stores(list(), integer(), integer(), any()) -> any().
xa_air_r16ds_scan_range_stores(Iv, Lo, Hi, Acc) ->
    case (Lo > Hi) of
        true -> al_cons(true, Acc);
        false ->
            Ins = al_at(Iv, Lo),
            case al_truthy(xa_air_r16ds_pure_or_load_p(Ins)) of
                true -> xa_air_r16ds_scan_range_stores(Iv, al_wrap((Lo + 1)), Hi, Acc);
                false -> Mi = xa_air_r16ds_const_mem_info(Ins),
                case ((is_list(Mi) andalso Mi =/= []) andalso (al_car(Mi) =:= st)) of
                    true -> xa_air_r16ds_scan_range_stores(Iv, al_wrap((Lo + 1)), Hi, al_cons(Mi, Acc));
                    false -> [nil]
                end
            end
    end.

%% Overflow-safe byte-interval disjointness: bounds offsets to `[0, 2^59]` (`<= 576460752303423488`)
%% and sizes to `(0, 64]` so `(fx+ off sz)` can never overflow Stage-0 fixnums (`[-2^60, 2^60-1]`).
% local
xa_air_r16ds_ld_disjoint_sts_p(LdMi, Sts) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> true;
        false ->
            St = al_car(Sts),
            Lb = al_nth(1, LdMi),
            Lo = al_nth(2, LdMi),
            Ls = al_nth(3, LdMi),
            Sb = al_nth(1, St),
            So = al_nth(2, St),
            Ss = al_nth(3, St),
            case ((Lb =:= Sb) andalso
                (Lo >= 0) andalso
                (Lo =< 576460752303423488) andalso
                (Ls > 0) andalso
                (Ls =< 64) andalso
                (So >= 0) andalso
                (So =< 576460752303423488) andalso
                (Ss > 0) andalso
                (Ss =< 64) andalso
                ((al_wrap((Lo + Ls)) =< So) orelse (al_wrap((So + Ss)) =< Lo))) of
                true -> xa_air_r16ds_ld_disjoint_sts_p(LdMi, al_cdr(Sts));
                false -> nil
            end
    end.

% local
% -spec xa_air_r16ds_slice_mem_ok_p(list(), any(), any()) -> any().
xa_air_r16ds_slice_mem_ok_p(Iv, Ks, Sts) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false ->
            Ins = al_at(Iv, al_car(Ks)),
            Op = al_str(xa_air_inst_op(Ins)),
            case ((Op =:= "l.load") orelse (Op =:= "v.load")) of
                true ->
                    Mi = xa_air_r16ds_const_mem_info(Ins),
                    case ((is_list(Mi) andalso Mi =/= []) andalso
                        (al_car(Mi) =:= ld) andalso
                        al_truthy(xa_air_r16ds_ld_disjoint_sts_p(Mi, Sts))) of
                        true -> xa_air_r16ds_slice_mem_ok_p(Iv, al_cdr(Ks), Sts);
                        false -> nil
                    end;
                false -> xa_air_r16ds_slice_mem_ok_p(Iv, al_cdr(Ks), Sts)
            end
    end.

% local
% -spec xa_air_r16ds_uses_in_set_p(any(), any(), integer()) -> boolean().
xa_air_r16ds_uses_in_set_p(Us, Sl, J) ->
    case (Us =:= nil orelse Us =:= []) of
        true -> true;
        false ->
            U = al_car(Us),
            case ((U =:= J) orelse maps:is_key(U, Sl)) of
                true -> xa_air_r16ds_uses_in_set_p(al_cdr(Us), Sl, J);
                false -> nil
            end
    end.

% local
% -spec xa_air_r16ds_try_sqrt_pair(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r16ds_try_sqrt_pair(Iv, I, J, Dm, Um, ExtM, Vt) ->
    Ins1 = al_at(Iv, I),
    Ins2 = al_at(Iv, J),
    S1 = xa_air_r16ds_f64_dst_nm(Ins1),
    S2 = xa_air_r16ds_f64_dst_nm(Ins2),
    As1 = xa_air_inst_args(Ins1),
    As2 = xa_air_inst_args(Ins2),
    X1 = case ((not (S1 =:= nil orelse S1 =:= [])) andalso (xa_list_len(As1) =:= 1)) of
        true -> xa_air_r16ds_f64_var_nm(al_car(As1), Vt);
        false -> nil
    end,
    X2 = case ((not (S2 =:= nil orelse S2 =:= [])) andalso (xa_list_len(As2) =:= 1)) of
        true -> xa_air_r16ds_f64_var_nm(al_car(As2), Vt);
        false -> nil
    end,
    Sr = case ((X1 =:= nil orelse X1 =:= []) orelse (X2 =:= nil orelse X2 =:= [])) of
        true -> [nil];
        false -> xa_air_r16ds_scan_range_stores(Iv, al_wrap((I + 1)), al_wrap((J - 1)), nil)
    end,
    case (not al_truthy(al_car(Sr))) of
        true -> nil;
        false ->
            Sl = xa_air_r16ds_slice(Iv, I, Dm, [X2], #{}, 0),
            case ((Sl =:= nil orelse Sl =:= []) orelse
                (al_pairp(al_cdr(Sr)) andalso
                    (not al_truthy(xa_air_r16ds_slice_mem_ok_p(Iv, maps:keys(Sl), al_cdr(Sr)))))) of
                true -> nil;
                false ->
                    M1 = xa_air_r16ds_match_mul(Iv, S1, X1, Um, ExtM, Vt),
                    M2 = case (M1 =:= nil orelse M1 =:= []) of
                        true -> nil;
                        false -> xa_air_r16ds_match_mul(Iv, S2, X2, Um, ExtM, Vt)
                    end,
                    UseMul = case (not (M1 =:= nil orelse M1 =:= [])) of
                        true ->
                            case (not (M2 =:= nil orelse M2 =:= [])) of
                                true ->
                                    al_car(xa_air_r16ds_scan_range_stores(
    Iv,
    al_wrap((I + 1)),
    case (al_car(M1) > al_car(M2)) of
        true -> al_car(M1);
        false -> al_car(M2)
    end,
    nil
));
                                false -> nil
                            end;
                        false -> nil
                    end,
                    D1 = case al_truthy(UseMul) of
                        true -> al_nth(1, M1);
                        false -> S1
                    end,
                    D2 = case al_truthy(UseMul) of
                        true -> al_nth(1, M2);
                        false -> S2
                    end,
                    Dv1 = xa_air_r16ds_match_div(Iv, D1, Um, ExtM, Vt),
                    Dv2 = case (Dv1 =:= nil orelse Dv1 =:= []) of
                        true -> nil;
                        false -> xa_air_r16ds_match_div(Iv, D2, Um, ExtM, Vt)
                    end,
                    UseDiv = case (not (Dv1 =:= nil orelse Dv1 =:= [])) of
                        true ->
                            case (not (Dv2 =:= nil orelse Dv2 =:= [])) of
                                true ->
                                    case al_truthy(xa_air_r16ds_avail_p(al_nth(2, Dv1), I, Dm, #{})) of
                                        true ->
                                            case al_truthy(xa_air_r16ds_avail_p(al_nth(2, Dv2), I, Dm, Sl)) of
                                                true ->
                                                    al_car(xa_air_r16ds_scan_range_stores(
    Iv,
    al_wrap((I + 1)),
    case (al_car(Dv1) > al_car(Dv2)) of
        true -> al_car(Dv1);
        false -> al_car(Dv2)
    end,
    nil
));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    [
                        sqrt,
                        I,
                        J,
                        Sl,
                        X1,
                        X2,
                        S1,
                        S2,
                        case al_truthy(UseMul) of
                            true -> M1;
                            false -> nil
                        end,
                        case al_truthy(UseMul) of
                            true -> M2;
                            false -> nil
                        end,
                        case al_truthy(UseDiv) of
                            true -> Dv1;
                            false -> nil
                        end,
                        case al_truthy(UseDiv) of
                            true -> Dv2;
                            false -> nil
                        end
                    ]
            end
    end.

% local
% -spec xa_air_r16ds_find_j(list(), integer(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r16ds_find_j(Iv, I, J, N, Dm, Um, ExtM, Vt) ->
    case (J >= N) of
        true -> nil;
        false -> case (al_str(xa_air_inst_op(al_at(Iv, J))) =:= "l.fsqrt") of
            true -> H = xa_air_r16ds_try_sqrt_pair(Iv, I, J, Dm, Um, ExtM, Vt),
            case (not (H =:= nil orelse H =:= [])) of
                true -> H;
                false -> xa_air_r16ds_find_j(Iv, I, al_wrap((J + 1)), N, Dm, Um, ExtM, Vt)
            end;
            false -> xa_air_r16ds_find_j(Iv, I, al_wrap((J + 1)), N, Dm, Um, ExtM, Vt)
        end
    end.

% local
% -spec xa_air_r16ds_find_pair(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r16ds_find_pair(Iv, I, N, Dm, Um, ExtM, Vt) ->
    case (I >= N) of
        true -> nil;
        false -> case (al_str(xa_air_inst_op(al_at(Iv, I))) =:= "l.fsqrt") of
            true -> H = xa_air_r16ds_find_j(Iv, I, al_wrap((I + 1)), N, Dm, Um, ExtM, Vt),
            case (not (H =:= nil orelse H =:= [])) of
                true -> H;
                false -> xa_air_r16ds_find_pair(Iv, al_wrap((I + 1)), N, Dm, Um, ExtM, Vt)
            end;
            false -> xa_air_r16ds_find_pair(Iv, al_wrap((I + 1)), N, Dm, Um, ExtM, Vt)
        end
    end.

%% Compute exact moved subset `move-m` backwards from `j-1` down to `i+1`: an instruction `k` in `sl`
%% can be moved (deleted at its original site) iff it has zero external uses AND every intra-block use
%% is either `j` or another instruction ALREADY in `move-m`. Otherwise it is cloned in the hoisted slice
%% and kept in place after `i` so its inputs do not stay live across lane-1's body!
% local
% -spec xa_air_r16ds_calc_move(list(), integer(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r16ds_calc_move(Iv, K, I, J, Sl, Um, ExtM, MoveM) ->
    case (K =< I) of
        true -> MoveM;
        false -> case (not maps:is_key(K, Sl)) of
            true -> xa_air_r16ds_calc_move(Iv, al_wrap((K - 1)), I, J, Sl, Um, ExtM, MoveM);
            false -> Ds = xa_air_inst_dsts(al_at(Iv, K)),
            Dnm = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> ""
            end,
            Mv = case (not (Dnm =:= "")) of
                true ->
                    case (not maps:is_key(Dnm, ExtM)) of
                        true ->
                            xa_air_r16ds_uses_in_set_p(maps:get(Dnm, Um, nil), MoveM, J);
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_r16ds_calc_move(
                Iv,
                al_wrap((K - 1)),
                I,
                J,
                Sl,
                Um,
                ExtM,
                case al_truthy(Mv) of
                    true -> al_put(MoveM, K, true);
                    false -> MoveM
                end
            )
        end
    end.

% local
% -spec xa_air_r16ds_emit_slice(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r16ds_emit_slice(Iv, K, J, Sl, MoveM, Vt, Taken, Csub, Acc) ->
    case (K >= J) of
        true -> [Acc, Csub, Taken];
        false -> case (not maps:is_key(K, Sl)) of
            true -> xa_air_r16ds_emit_slice(Iv, al_wrap((K + 1)), J, Sl, MoveM, Vt, Taken, Csub, Acc);
            false -> Ins0 = al_at(Iv, K),
            Ds = xa_air_inst_dsts(Ins0),
            D0 = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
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
            As1 = case (al_len(Csub) =:= 0) of
                true -> xa_air_inst_args(Ins0);
                false -> xa_air_opt_subst_ops(xa_air_inst_args(Ins0), Csub, nil)
            end,
            case maps:is_key(K, MoveM) of
                true ->
                    Ins1 = xa_air_mk_inst(Ds, xa_air_inst_op(Ins0), As1, nil, nil, nil),
                    xa_air_r16ds_emit_slice(Iv, al_wrap((K + 1)), J, Sl, MoveM, Vt, Taken, Csub, al_cons(Ins1, Acc));
                false ->
                    Cnm = xa_air_opt_loop_fresh_blk("_r16c_", "", K, Vt, Taken),
                    Ins1_1 = xa_air_mk_inst([[Cnm, Dty]], xa_air_inst_op(Ins0), As1, nil, nil, nil),
                    xa_air_r16ds_emit_slice(
                        Iv,
                        al_wrap((K + 1)),
                        J,
                        Sl,
                        MoveM,
                        Vt,
                        al_put(Taken, Cnm, true),
                        al_put(Csub, Dnm, [var, Cnm]),
                        al_cons(Ins1_1, Acc)
                    )
            end
        end
    end.

% local
% -spec xa_air_r16ds_copy_rest(list(), integer(), integer(), any(), any()) -> any().
xa_air_r16ds_copy_rest(Iv, K, N, SkipM, Acc) ->
    case (K >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_air_r16ds_copy_rest(
                Iv,
                al_wrap((K + 1)),
                N,
                SkipM,
                case maps:is_key(K, SkipM) of
                    true -> Acc;
                    false -> al_cons(al_at(Iv, K), Acc)
                end
            )
    end.

% local
% -spec xa_air_r16ds_copy_pre(list(), integer(), integer(), any()) -> any().
xa_air_r16ds_copy_pre(Iv, K, Hi, Acc) ->
    case (K >= Hi) of
        true -> Acc;
        false -> xa_air_r16ds_copy_pre(Iv, al_wrap((K + 1)), Hi, al_cons(al_at(Iv, K), Acc))
    end.

% local
% -spec xa_air_r16ds_subst_nm(string(), any()) -> any().
xa_air_r16ds_subst_nm(Nm, Csub) ->
    V = maps:get(Nm, Csub, nil),
    case (V =:= nil orelse V =:= []) of
        true -> Nm;
        false -> xa_air_v_op_arg1(V)
    end.

% local
% -spec xa_air_r16ds_apply(list(), any(), any(), any(), any(), any()) -> any().
xa_air_r16ds_apply(Iv, Hit, Um, ExtM, Vt, Taken) ->
    I = al_nth(1, Hit),
    J = al_nth(2, Hit),
    Sl = al_nth(3, Hit),
    X1 = al_nth(4, Hit),
    X20 = al_nth(5, Hit),
    S1 = al_nth(6, Hit),
    S2 = al_nth(7, Hit),
    M1 = al_nth(8, Hit),
    M2 = al_nth(9, Hit),
    Dv1 = al_nth(10, Hit),
    Dv2 = al_nth(11, Hit),
    Vty = [vec, "f64", 2],
    MoveM = xa_air_r16ds_calc_move(Iv, al_wrap((J - 1)), I, J, Sl, Um, ExtM, #{}),
    Sr = xa_air_r16ds_emit_slice(
        Iv,
        al_wrap((I + 1)),
        J,
        Sl,
        MoveM,
        Vt,
        Taken,
        #{},
        xa_air_r16ds_copy_pre(Iv, 0, I, nil)
    ),
    Pre = al_nth(0, Sr),
    Csub = al_nth(1, Sr),
    T0 = al_nth(2, Sr),
    X2 = xa_air_r16ds_subst_nm(X20, Csub),
    Vx = xa_air_opt_loop_fresh_blk("_r16px_", "", I, Vt, T0),
    T1 = al_put(T0, Vx, true),
    Vs = xa_air_opt_loop_fresh_blk("_r16sq_", "", I, Vt, T1),
    T2 = al_put(T1, Vs, true),
    IPk = xa_air_mk_inst([[Vx, Vty]], "v.pack", [['imm-type', Vty], [var, X1], [var, X2]], nil, nil, nil),
    ISq = xa_air_mk_inst([[Vs, Vty]], "v.sqrt", [[var, Vx]], nil, nil, nil),
    A0 = [ISq | al_cons(IPk, Pre)],
    Sk0 = al_put(al_put(MoveM, I, true), J, true),
    Mr = case (M1 =:= nil orelse M1 =:= []) of
        true -> [Vs, A0, Sk0, T2];
        false ->
            Vp = xa_air_opt_loop_fresh_blk("_r16mp_", "", I, Vt, T2),
            T3 = al_put(T2, Vp, true),
            IMp = xa_air_mk_inst([[Vp, Vty]], "v.mul", [[var, Vx], [var, Vs]], nil, nil, nil),
            [Vp, al_cons(IMp, A0), al_put(al_put(Sk0, al_car(M1), true), al_car(M2), true), T3]
    end,
    Vcur = al_nth(0, Mr),
    A1 = al_nth(1, Mr),
    Sk1 = al_nth(2, Mr),
    T4 = al_nth(3, Mr),
    Dr = case (Dv1 =:= nil orelse Dv1 =:= []) of
        true ->
            O1 = case (M1 =:= nil orelse M1 =:= []) of
                true -> S1;
                false -> al_nth(1, M1)
            end,
            O2 = case (M1 =:= nil orelse M1 =:= []) of
                true -> S2;
                false -> al_nth(1, M2)
            end,
            [Vcur, O1, O2, A1, Sk1, T4];
        false ->
            N1 = al_nth(2, Dv1),
            N2 = xa_air_r16ds_subst_nm(al_nth(2, Dv2), Csub),
            Vn = xa_air_opt_loop_fresh_blk("_r16dn_", "", I, Vt, T4),
            T5 = al_put(T4, Vn, true),
            Vm = xa_air_opt_loop_fresh_blk("_r16dv_", "", I, Vt, T5),
            T6 = al_put(T5, Vm, true),
            IN = case (N1 =:= N2) of
                true -> xa_air_mk_inst([[Vn, Vty]], "v.broadcast", [['imm-type', Vty], [var, N1]], nil, nil, nil);
                false -> xa_air_mk_inst([[Vn, Vty]], "v.pack", [['imm-type', Vty], [var, N1], [var, N2]], nil, nil, nil)
            end,
            IDv = xa_air_mk_inst([[Vm, Vty]], "v.div", [[var, Vn], [var, Vcur]], nil, nil, nil),
            [
                Vm,
                al_nth(1, Dv1),
                al_nth(1, Dv2),
                [IDv | al_cons(IN, A1)],
                al_put(al_put(Sk1, al_car(Dv1), true), al_car(Dv2), true),
                T6
            ]
    end,
    Vf = al_nth(0, Dr),
    O1_1 = al_nth(1, Dr),
    O2_1 = al_nth(2, Dr),
    A2 = al_nth(3, Dr),
    Sk2 = al_nth(4, Dr),
    T7 = al_nth(5, Dr),
    IE0 = xa_air_mk_inst(
        [[O1_1, "f64"]],
        "v.extract",
        [['imm-type', "f64"], [var, Vf], ['imm-i', 0]],
        nil,
        nil,
        nil
    ),
    IE1 = xa_air_mk_inst(
        [[O2_1, "f64"]],
        "v.extract",
        [['imm-type', "f64"], [var, Vf], ['imm-i', 1]],
        nil,
        nil,
        nil
    ),
    al_cons(xa_air_r16ds_copy_rest(Iv, al_wrap((I + 1)), al_len(Iv), Sk2, [IE1 | al_cons(IE0, A2)]), T7).

% local
% -spec xa_air_r16ds_blk_rounds(list(), any(), any(), any(), integer(), any()) -> any().
xa_air_r16ds_blk_rounds(Iv, ExtM, Vt, Taken, Rem, Chg) ->
    case (Rem =< 0) of
        true -> [Iv, Taken, Chg];
        false ->
            Sc = xa_air_r16ds_scan_blk(Iv, 0, al_len(Iv), #{}, #{}, 0, 0),
            Hit = case (al_nth(2, Sc) >= 2) of
                true -> xa_air_r16ds_find_pair(Iv, 0, al_len(Iv), al_nth(0, Sc), al_nth(1, Sc), ExtM, Vt);
                false -> nil
            end,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> [Iv, Taken, Chg];
                false ->
                    R = xa_air_r16ds_apply(Iv, Hit, al_nth(1, Sc), ExtM, Vt, Taken),
                    xa_air_r16ds_blk_rounds(al_car(R), ExtM, Vt, al_cdr(R), al_wrap((Rem - 1)), true)
            end
    end.

%% Phase 2 of R16-3: Critical-Path FP Divider/Sqrt Grouping (`xa-air-r16ds-group-vsqrt`).
%%   When a basic block contains multiple independent `(v.sqrt -> [v.mul] -> [v.div])` chains separated by
%%   intervening non-aliasing FP work (e.g. velocity updates between unrolled body pairs), hoists each
%%   subsequent chain (plus its minimal pure/load dependency slice, cloning any slice value also used
%%   after the chain) right after the previous chain's `v.div`/`v.sqrt` while keeping `v.extract`s in place.
%%   This packs all independent `sqrtpd`/`divpd` ops inside the CPU's FP register-file window so they
%%   overlap back-to-back on the non-pipelined FP divider instead of serializing across 100+ intervening ops!
% local
% -spec xa_air_r16ds_find_vsqrt(list(), integer(), integer()) -> integer().
xa_air_r16ds_find_vsqrt(Iv, I, N) ->
    case (I >= N) of
        true -> -1;
        false -> case (al_str(xa_air_inst_op(al_at(Iv, I))) =:= "v.sqrt") of
            true -> I;
            false -> xa_air_r16ds_find_vsqrt(Iv, al_wrap((I + 1)), N)
        end
    end.

%% Match a strictly dataflow-linked `(vec f64 2)` chain starting at `v.sqrt` index `k`:
%%   `k`: `sq = (v.sqrt vx)` -> optional `mp`: `p = (v.mul vx sq | sq vx)` -> optional `dn`+`dv`:
%%   `n = (v.broadcast|v.pack ...)`, `d = (v.div n dcur)` (or `dv` directly without `dn`).
%%   Never includes `dn` unless a matching `dv` consumes `dn`, and validates exact SSA linkage + types!
% local
xa_air_r16ds_v2f64_dst(Ins) ->
    Ds = xa_air_inst_dsts(Ins),
    case ((is_list(Ds) andalso Ds =/= []) andalso
        al_null(al_cdr(Ds)) andalso
        al_null(xa_air_inst_facts(Ins)) andalso
        al_null(xa_air_inst_attrs(Ins)) andalso
        al_truthy(xa_air_type_eq_p(xa_air_v_dst_type(al_car(Ds)), [vec, "f64", 2]))) of
        true -> xa_air_v_dst_name(al_car(Ds));
        false -> nil
    end.

% local
% -spec xa_air_r16ds_vchain(list(), integer(), integer(), any(), any()) -> any().
xa_air_r16ds_vchain(Iv, K, N, Um, ExtM) ->
    I0 = al_at(Iv, K),
    Sq = xa_air_r16ds_v2f64_dst(I0),
    A0 = xa_air_inst_args(I0),
    Vx = case ((not (Sq =:= nil orelse Sq =:= [])) andalso
        (xa_list_len(A0) =:= 1) andalso
        (xa_air_v_op_tag(al_car(A0)) =:= var)) of
        true -> xa_air_v_op_arg1(al_car(A0));
        false -> nil
    end,
    case (Vx =:= nil orelse Vx =:= []) of
        true -> nil;
        false ->
            K1 = al_wrap((K + 1)),
            Mp = case ((K1 < N) andalso al_truthy(xa_air_r16ds_one_use_p(Sq, Um, ExtM))) of
                true ->
                    I1 = al_at(Iv, K1),
                    M1 = xa_air_r16ds_v2f64_dst(I1),
                    A1 = xa_air_inst_args(I1),
                    case ((not (M1 =:= nil orelse M1 =:= [])) andalso
                        (al_str(xa_air_inst_op(I1)) =:= "v.mul") andalso
                        (xa_list_len(A1) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, A1)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, A1)) =:= var) andalso
                        (((xa_air_v_op_arg1(al_nth(0, A1)) =:= Vx) andalso (xa_air_v_op_arg1(al_nth(1, A1)) =:= Sq)) orelse
                            ((xa_air_v_op_arg1(al_nth(0, A1)) =:= Sq) andalso (xa_air_v_op_arg1(al_nth(1, A1)) =:= Vx)))) of
                        true -> K1;
                        false -> -1
                    end;
                false -> -1
            end,
            Dcur = case (Mp >= 0) of
                true -> xa_air_r16ds_v2f64_dst(al_at(Iv, Mp));
                false -> Sq
            end,
            K2 = case (Mp >= 0) of
                true -> al_wrap((Mp + 1));
                false -> K1
            end,
            CandDn = case ((K2 < N) andalso al_truthy(xa_air_r16ds_one_use_p(Dcur, Um, ExtM))) of
                true ->
                    I2 = al_at(Iv, K2),
                    Op2 = al_str(xa_air_inst_op(I2)),
                    Dn2 = xa_air_r16ds_v2f64_dst(I2),
                    case ((not (Dn2 =:= nil orelse Dn2 =:= [])) andalso
                        ((Op2 =:= "v.broadcast") orelse (Op2 =:= "v.pack")) andalso
                        al_truthy(xa_air_r16ds_one_use_p(Dn2, Um, ExtM))) of
                        true -> K2;
                        false -> -1
                    end;
                false -> -1
            end,
            K3 = case (CandDn >= 0) of
                true -> al_wrap((CandDn + 1));
                false -> K2
            end,
            Dv = case ((K3 < N) andalso al_truthy(xa_air_r16ds_one_use_p(Dcur, Um, ExtM))) of
                true ->
                    I3 = al_at(Iv, K3),
                    D3 = xa_air_r16ds_v2f64_dst(I3),
                    A3 = xa_air_inst_args(I3),
                    case ((not (D3 =:= nil orelse D3 =:= [])) andalso
                        (al_str(xa_air_inst_op(I3)) =:= "v.div") andalso
                        (xa_list_len(A3) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, A3)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, A3)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(1, A3)) =:= Dcur) andalso
                        ((CandDn < 0) orelse
                            (xa_air_v_op_arg1(al_nth(0, A3)) =:= xa_air_r16ds_v2f64_dst(al_at(Iv, CandDn))))) of
                        true -> K3;
                        false -> -1
                    end;
                false -> -1
            end,
            Dn = case (Dv >= 0) of
                true -> CandDn;
                false -> -1
            end,
            EndI = case (Dv >= 0) of
                true -> Dv;
                false -> case (Mp >= 0) of
                    true -> Mp;
                    false -> K
                end
            end,
            [K, Mp, Dn, Dv, EndI]
    end.

% local
xa_air_r16ds_filter_not_in(Vs, SkipM, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Acc;
        false ->
            xa_air_r16ds_filter_not_in(
                al_cdr(Vs),
                SkipM,
                case maps:is_key(al_car(Vs), SkipM) of
                    true -> Acc;
                    false -> al_cons(al_car(Vs), Acc)
                end
            )
    end.

%% Collect EVERY external (non-chain-defined) var operand of every instruction in `ch` (defense in depth!).
% local
% -spec xa_air_r16ds_chain_roots(list(), any()) -> any().
xa_air_r16ds_chain_roots(Iv, Ch) ->
    K = al_nth(0, Ch),
    Mp = al_nth(1, Ch),
    Dn = al_nth(2, Ch),
    Dv = al_nth(3, Ch),
    ChDefs = begin
        M0 = al_put(#{}, xa_air_v_dst_name(al_car(xa_air_inst_dsts(al_at(Iv, K)))), true),
        M1 = case (Mp >= 0) of
            true -> al_put(M0, xa_air_v_dst_name(al_car(xa_air_inst_dsts(al_at(Iv, Mp)))), true);
            false -> M0
        end,
        case (Dn >= 0) of
            true -> al_put(M1, xa_air_v_dst_name(al_car(xa_air_inst_dsts(al_at(Iv, Dn)))), true);
            false -> M1
        end
    end,
    R0 = xa_air_r16ds_var_args(xa_air_inst_args(al_at(Iv, K)), nil),
    R1 = case (Mp >= 0) of
        true -> xa_air_r16ds_var_args(xa_air_inst_args(al_at(Iv, Mp)), R0);
        false -> R0
    end,
    R2 = case (Dn >= 0) of
        true -> xa_air_r16ds_var_args(xa_air_inst_args(al_at(Iv, Dn)), R1);
        false -> R1
    end,
    R3 = case (Dv >= 0) of
        true -> xa_air_r16ds_var_args(xa_air_inst_args(al_at(Iv, Dv)), R2);
        false -> R2
    end,
    xa_air_r16ds_filter_not_in(R3, ChDefs, nil).

%% Slice backward from `wl` within `[ins-pos .. k-1]`; rejects if any dep hits `>= k`, exceeds 32 insts, or is non-hoistable.
% local
% -spec xa_air_r16ds_gslice(list(), integer(), integer(), any(), any(), any(), integer()) -> any().
xa_air_r16ds_gslice(Iv, InsPos, K, Dm, Wl, Sl, Cnt) ->
    case (Cnt > 32) of
        true -> nil;
        false -> case (Wl =:= nil orelse Wl =:= []) of
            true -> Sl;
            false -> V = al_car(Wl),
            D = maps:get(V, Dm, nil),
            case ((D =:= nil orelse D =:= []) orelse (D < InsPos)) of
                true -> xa_air_r16ds_gslice(Iv, InsPos, K, Dm, al_cdr(Wl), Sl, Cnt);
                false -> case (D >= K) of
                    true -> nil;
                    false -> case maps:is_key(D, Sl) of
                        true -> xa_air_r16ds_gslice(Iv, InsPos, K, Dm, al_cdr(Wl), Sl, Cnt);
                        false -> case (not al_truthy(xa_air_r16ds_pure_or_load_p(al_at(Iv, D)))) of
                            true -> nil;
                            false -> xa_air_r16ds_gslice(
                                Iv,
                                InsPos,
                                K,
                                Dm,
                                xa_air_r16ds_var_args(xa_air_inst_args(al_at(Iv, D)), al_cdr(Wl)),
                                al_put(Sl, D, true),
                                al_wrap((Cnt + 1))
                            )
                        end
                    end
                end
            end
        end
    end.

% local
xa_air_r16ds_ch_map(Ch, M) ->
    M0 = al_put(M, al_nth(0, Ch), true),
    M1 = case (al_nth(1, Ch) >= 0) of
        true -> al_put(M0, al_nth(1, Ch), true);
        false -> M0
    end,
    M2 = case (al_nth(2, Ch) >= 0) of
        true -> al_put(M1, al_nth(2, Ch), true);
        false -> M1
    end,
    case (al_nth(3, Ch) >= 0) of
        true -> al_put(M2, al_nth(3, Ch), true);
        false -> M2
    end.

% local
% -spec xa_air_r16ds_uses_in_map_p(any(), any()) -> boolean().
xa_air_r16ds_uses_in_map_p(Us, Mp) ->
    case (Us =:= nil orelse Us =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Us), Mp) of
            true -> xa_air_r16ds_uses_in_map_p(al_cdr(Us), Mp);
            false -> nil
        end
    end.

% local
% -spec xa_air_r16ds_gcalc_move(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r16ds_gcalc_move(Iv, P, InsPos, Sl, ChM, Um, ExtM, MoveM) ->
    case (P < InsPos) of
        true -> MoveM;
        false -> case (not maps:is_key(P, Sl)) of
            true -> xa_air_r16ds_gcalc_move(Iv, al_wrap((P - 1)), InsPos, Sl, ChM, Um, ExtM, MoveM);
            false -> Ds = xa_air_inst_dsts(al_at(Iv, P)),
            Dnm = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> ""
            end,
            Mv = case (not (Dnm =:= "")) of
                true ->
                    case (not maps:is_key(Dnm, ExtM)) of
                        true ->
                            xa_air_r16ds_uses_in_map_p(maps:get(Dnm, Um, nil), xa_air_r16ds_union_m(MoveM, ChM));
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_r16ds_gcalc_move(
                Iv,
                al_wrap((P - 1)),
                InsPos,
                Sl,
                ChM,
                Um,
                ExtM,
                case al_truthy(Mv) of
                    true -> al_put(MoveM, P, true);
                    false -> MoveM
                end
            )
        end
    end.

% local
xa_air_r16ds_union_m(A, B) ->
    xa_air_r16ds_add_set(maps:keys(A), B).

% local
% -spec xa_air_r16ds_emit_chain_is(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r16ds_emit_chain_is(Iv, P, Hi, ChM, Csub, Acc) ->
    case (P > Hi) of
        true -> Acc;
        false -> case (not maps:is_key(P, ChM)) of
            true -> xa_air_r16ds_emit_chain_is(Iv, al_wrap((P + 1)), Hi, ChM, Csub, Acc);
            false -> Ins0 = al_at(Iv, P),
            As1 = case (al_len(Csub) =:= 0) of
                true -> xa_air_inst_args(Ins0);
                false -> xa_air_opt_subst_ops(xa_air_inst_args(Ins0), Csub, nil)
            end,
            Ins1 = xa_air_mk_inst(
                xa_air_inst_dsts(Ins0),
                xa_air_inst_op(Ins0),
                As1,
                xa_air_inst_facts(Ins0),
                xa_air_inst_src(Ins0),
                xa_air_inst_attrs(Ins0)
            ),
            xa_air_r16ds_emit_chain_is(Iv, al_wrap((P + 1)), Hi, ChM, Csub, al_cons(Ins1, Acc))
        end
    end.

%% Phase 3 of R16-3: Pack paired 3D Euclidean norm-squared trees feeding `(= (vx (v f64 2)) (v.pack (type (v f64 2)) d2_1 d2_2))`:
%%   When each `d2_k` is `l.fadd (v.extract vxy2_k 0) (l.fadd (v.extract vxy2_k 1) (l.fmul dz_k dz_k))` with all
%%   five scalar intermediates dead outside `d2_k`, collapses the 11 scalar/extract/pack ops into 6 IEEE-754
%%   bit-exact `(vec f64 2)` ops: `v.pack vxy2_1 vxy2_2`, `v.packh vxy2_1 vxy2_2`, `v.pack dz_1 dz_2`,
%%   `v.mul vz vz`, `v.add vy2 vz2`, `v.add vx2 vsy`!
% local
% -spec xa_air_r16ds_one_use_p(string(), any(), any()) -> boolean().
xa_air_r16ds_one_use_p(Nm, Um, ExtM) ->
    case (not maps:is_key(Nm, ExtM)) of
        true ->
            begin
                Us = maps:get(Nm, Um, nil),
                ((is_list(Us) andalso Us =/= []) andalso al_null(al_cdr(Us)))
            end;
        false -> nil
    end.

%% Resolve SSA var type from current block `iv`/`dm` first (covers freshly cloned `_r16c_*` vars), then `vt`!
% local
% -spec xa_air_r16ds_var_ty(list(), any(), any(), any()) -> any().
xa_air_r16ds_var_ty(Iv, Opnd, Dm, Vt) ->
    case (not (xa_air_v_op_tag(Opnd) =:= var)) of
        true -> nil;
        false ->
            Nm = xa_air_v_op_arg1(Opnd),
            K = maps:get(Nm, Dm, nil),
            case (K =:= nil orelse K =:= []) of
                true -> xa_air_v_op_type(Opnd, Vt);
                false ->
                    Ds = xa_air_inst_dsts(al_at(Iv, K)),
                    case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                        true -> xa_air_v_dst_type(al_car(Ds));
                        false -> nil
                    end
            end
    end.

%% Strictly typed matchers for Phase 3 (`xa-air-r16ds-pack-d2`): require exact `f64` scalar types and `(vec f64 2)` vector types!
% local
% -spec xa_air_r16ds_match_ext(list(), string(), integer(), any(), any(), any(), any()) -> any().
xa_air_r16ds_match_ext(Iv, Nm, Lane, Dm, Um, ExtM, Vt) ->
    case (not al_truthy(xa_air_r16ds_one_use_p(Nm, Um, ExtM))) of
        true -> nil;
        false ->
            K = maps:get(Nm, Dm, nil),
            case (K =:= nil orelse K =:= []) of
                true -> nil;
                false ->
                    Ins = al_at(Iv, K),
                    As = xa_air_inst_args(Ins),
                    Dnm = xa_air_r16ds_f64_dst_nm(Ins),
                    case ((not (Dnm =:= nil orelse Dnm =:= [])) andalso
                        (al_str(xa_air_inst_op(Ins)) =:= "v.extract") andalso
                        (xa_list_len(As) =:= 3) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                        (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "f64") andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                        al_truthy(xa_air_type_eq_p(xa_air_r16ds_var_ty(Iv, al_nth(1, As), Dm, Vt), [vec, "f64", 2])) andalso
                        (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(2, As)) =:= Lane)) of
                        true -> al_cons(K, xa_air_v_op_arg1(al_nth(1, As)));
                        false -> nil
                    end
            end
    end.

% local
% -spec xa_air_r16ds_match_sq(list(), string(), any(), any(), any(), any()) -> any().
xa_air_r16ds_match_sq(Iv, Nm, Dm, Um, ExtM, Vt) ->
    case (not al_truthy(xa_air_r16ds_one_use_p(Nm, Um, ExtM))) of
        true -> nil;
        false ->
            K = maps:get(Nm, Dm, nil),
            case (K =:= nil orelse K =:= []) of
                true -> nil;
                false ->
                    Ins = al_at(Iv, K),
                    As = xa_air_inst_args(Ins),
                    Dnm = xa_air_r16ds_f64_dst_nm(Ins),
                    case ((not (Dnm =:= nil orelse Dnm =:= [])) andalso
                        (al_str(xa_air_inst_op(Ins)) =:= "l.fmul") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                        (al_str(xa_air_r16ds_var_ty(Iv, al_nth(0, As), Dm, Vt)) =:= "f64") andalso
                        (xa_air_v_op_arg1(al_nth(0, As)) =:= xa_air_v_op_arg1(al_nth(1, As)))) of
                        true -> al_cons(K, xa_air_v_op_arg1(al_nth(0, As)));
                        false -> nil
                    end
            end
    end.

%% Match `d2:f64 = l.fadd(v.extract(vxy2:(vec f64 2), 0), l.fadd(v.extract(vxy2, 1), l.fmul(dz:f64, dz)))`.
% local
% -spec xa_air_r16ds_match_d2(list(), string(), any(), any(), any(), any()) -> any().
xa_air_r16ds_match_d2(Iv, Nm, Dm, Um, ExtM, Vt) ->
    case (not al_truthy(xa_air_r16ds_one_use_p(Nm, Um, ExtM))) of
        true -> nil;
        false ->
            Kd = maps:get(Nm, Dm, nil),
            case (Kd =:= nil orelse Kd =:= []) of
                true -> nil;
                false ->
                    Ins = al_at(Iv, Kd),
                    As = xa_air_inst_args(Ins),
                    Dnm = xa_air_r16ds_f64_dst_nm(Ins),
                    case (not ((not (Dnm =:= nil orelse Dnm =:= [])) andalso
                        (al_str(xa_air_inst_op(Ins)) =:= "l.fadd") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var))) of
                        true -> nil;
                        false ->
                            E0 = xa_air_r16ds_match_ext(Iv, xa_air_v_op_arg1(al_nth(0, As)), 0, Dm, Um, ExtM, Vt),
                            Snm = xa_air_v_op_arg1(al_nth(1, As)),
                            Ks = case ((not (E0 =:= nil orelse E0 =:= [])) andalso al_truthy(xa_air_r16ds_one_use_p(Snm, Um, ExtM))) of
                                true -> maps:get(Snm, Dm, nil);
                                false -> nil
                            end,
                            case (Ks =:= nil orelse Ks =:= []) of
                                true -> nil;
                                false ->
                                    Sins = al_at(Iv, Ks),
                                    Sas = xa_air_inst_args(Sins),
                                    Sdnm = xa_air_r16ds_f64_dst_nm(Sins),
                                    case (not ((not (Sdnm =:= nil orelse Sdnm =:= [])) andalso
                                        (al_str(xa_air_inst_op(Sins)) =:= "l.fadd") andalso
                                        (xa_list_len(Sas) =:= 2) andalso
                                        (xa_air_v_op_tag(al_nth(0, Sas)) =:= var) andalso
                                        (xa_air_v_op_tag(al_nth(1, Sas)) =:= var))) of
                                        true -> nil;
                                        false ->
                                            E1 = xa_air_r16ds_match_ext(Iv, xa_air_v_op_arg1(al_nth(0, Sas)), 1, Dm, Um, ExtM, Vt),
                                            Sq = xa_air_r16ds_match_sq(Iv, xa_air_v_op_arg1(al_nth(1, Sas)), Dm, Um, ExtM, Vt),
                                            case ((not (E1 =:= nil orelse E1 =:= [])) andalso
                                                (not (Sq =:= nil orelse Sq =:= [])) andalso
                                                (al_cdr(E0) =:= al_cdr(E1))) of
                                                true -> [al_cdr(E0), al_cdr(Sq), [Kd, Ks, al_car(E0), al_car(E1), al_car(Sq)]];
                                                false -> nil
                                            end
                                    end
                            end
                    end
            end
    end.

% local
% -spec xa_air_r16ds_pack_d2_scan(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r16ds_pack_d2_scan(Iv, I, N, Dm, Um, ExtM, Vt, Taken, DelM, RepM, Chg) ->
    case (I >= N) of
        true -> [DelM, RepM, Taken, Chg];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            V2ty = [vec, "f64", 2],
            case ((Op =:= "v.pack") andalso
                (xa_list_len(As) =:= 3) andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                al_truthy(xa_air_type_eq_p(xa_air_v_dst_type(al_car(Ds)), V2ty)) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                al_truthy(xa_air_type_eq_p(xa_air_v_op_arg1(al_nth(0, As)), V2ty)) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                (not (xa_air_v_op_arg1(al_nth(1, As)) =:= xa_air_v_op_arg1(al_nth(2, As))))) of
                true ->
                    M1 = xa_air_r16ds_match_d2(Iv, xa_air_v_op_arg1(al_nth(1, As)), Dm, Um, ExtM, Vt),
                    M2 = case (M1 =:= nil orelse M1 =:= []) of
                        true -> nil;
                        false -> xa_air_r16ds_match_d2(Iv, xa_air_v_op_arg1(al_nth(2, As)), Dm, Um, ExtM, Vt)
                    end,
                    case ((M1 =:= nil orelse M1 =:= []) orelse (M2 =:= nil orelse M2 =:= [])) of
                        true -> xa_air_r16ds_pack_d2_scan(Iv, al_wrap((I + 1)), N, Dm, Um, ExtM, Vt, Taken, DelM, RepM, Chg);
                        false ->
                            Vx2 = xa_air_opt_loop_fresh_blk("_r16x2_", "", I, Vt, Taken),
                            T1 = al_put(Taken, Vx2, true),
                            Vy2 = xa_air_opt_loop_fresh_blk("_r16y2_", "", I, Vt, T1),
                            T2 = al_put(T1, Vy2, true),
                            Vz = xa_air_opt_loop_fresh_blk("_r16z_", "", I, Vt, T2),
                            T3 = al_put(T2, Vz, true),
                            Vz2 = xa_air_opt_loop_fresh_blk("_r16z2_", "", I, Vt, T3),
                            T4 = al_put(T3, Vz2, true),
                            Vsy = xa_air_opt_loop_fresh_blk("_r16sy_", "", I, Vt, T4),
                            T5 = al_put(T4, Vsy, true),
                            Is6 = [
                                xa_air_mk_inst(
                                    [[Vx2, V2ty]],
                                    "v.pack",
                                    [['imm-type', V2ty], [var, al_nth(0, M1)], [var, al_nth(0, M2)]],
                                    nil,
                                    nil,
                                    nil
                                ),
                                xa_air_mk_inst(
                                    [[Vy2, V2ty]],
                                    "v.packh",
                                    [['imm-type', V2ty], [var, al_nth(0, M1)], [var, al_nth(0, M2)]],
                                    nil,
                                    nil,
                                    nil
                                ),
                                xa_air_mk_inst(
                                    [[Vz, V2ty]],
                                    "v.pack",
                                    [['imm-type', V2ty], [var, al_nth(1, M1)], [var, al_nth(1, M2)]],
                                    nil,
                                    nil,
                                    nil
                                ),
                                xa_air_mk_inst([[Vz2, V2ty]], "v.mul", [[var, Vz], [var, Vz]], nil, nil, nil),
                                xa_air_mk_inst([[Vsy, V2ty]], "v.add", [[var, Vy2], [var, Vz2]], nil, nil, nil),
                                xa_air_mk_inst(Ds, "v.add", [[var, Vx2], [var, Vsy]], nil, nil, nil)
                            ],
                            Dm1 = xa_air_r16ds_add_set(al_nth(2, M1), xa_air_r16ds_add_set(al_nth(2, M2), DelM)),
                            xa_air_r16ds_pack_d2_scan(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                Dm,
                                Um,
                                ExtM,
                                Vt,
                                T5,
                                Dm1,
                                al_put(RepM, I, Is6),
                                true
                            )
                    end;
                false -> xa_air_r16ds_pack_d2_scan(Iv, al_wrap((I + 1)), N, Dm, Um, ExtM, Vt, Taken, DelM, RepM, Chg)
            end
    end.

% local
% -spec xa_air_r16ds_pack_d2_emit(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r16ds_pack_d2_emit(Iv, I, N, DelM, RepM, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> case maps:is_key(I, DelM) of
            true -> xa_air_r16ds_pack_d2_emit(Iv, al_wrap((I + 1)), N, DelM, RepM, Acc);
            false -> case maps:is_key(I, RepM) of
                true -> xa_air_r16ds_pack_d2_emit(
                    Iv,
                    al_wrap((I + 1)),
                    N,
                    DelM,
                    RepM,
                    xa_append_fast(lists:reverse(maps:get(I, RepM, nil)), Acc)
                );
                false -> xa_air_r16ds_pack_d2_emit(Iv, al_wrap((I + 1)), N, DelM, RepM, al_cons(al_at(Iv, I), Acc))
            end
        end
    end.

% local
% -spec xa_air_r16ds_pack_d2(list(), any(), any(), any()) -> any().
xa_air_r16ds_pack_d2(Iv, ExtM, Vt, Taken) ->
    N = al_len(Iv),
    Sc = xa_air_r16ds_scan_blk(Iv, 0, N, #{}, #{}, 0, 0),
    R = xa_air_r16ds_pack_d2_scan(Iv, 0, N, al_nth(0, Sc), al_nth(1, Sc), ExtM, Vt, Taken, #{}, #{}, nil),
    case (not al_truthy(al_nth(3, R))) of
        true -> [Iv, Taken, nil];
        false -> [xa_air_r16ds_pack_d2_emit(Iv, 0, N, al_nth(0, R), al_nth(1, R), nil), al_nth(2, R), true]
    end.

% local
% -spec xa_air_r16ds_group_loop(list(), integer(), any(), any(), any(), integer(), any()) -> any().
xa_air_r16ds_group_loop(Iv, InsPos, ExtM, Vt, Taken, Rem, Chg) ->
    N = al_len(Iv),
    case ((Rem =< 0) orelse (InsPos >= N)) of
        true -> [Iv, Taken, Chg, InsPos];
        false ->
            K = xa_air_r16ds_find_vsqrt(Iv, InsPos, N),
            case (K < 0) of
                true -> [Iv, Taken, Chg, InsPos];
                false ->
                    Sc = xa_air_r16ds_scan_blk(Iv, 0, N, #{}, #{}, 0, 0),
                    Dm = al_nth(0, Sc),
                    Um = al_nth(1, Sc),
                    Ch = xa_air_r16ds_vchain(Iv, K, N, Um, ExtM),
                    case (Ch =:= nil orelse Ch =:= []) of
                        true -> [Iv, Taken, Chg, InsPos];
                        false ->
                            EndI = al_nth(4, Ch),
                            Sr = xa_air_r16ds_scan_range_stores(Iv, InsPos, EndI, nil),
                            case (not al_truthy(al_car(Sr))) of
                                true -> [Iv, Taken, Chg, InsPos];
                                false ->
                                    Sl = xa_air_r16ds_gslice(Iv, InsPos, K, Dm, xa_air_r16ds_chain_roots(Iv, Ch), #{}, 0),
                                    case ((Sl =:= nil orelse Sl =:= []) orelse
                                        (al_pairp(al_cdr(Sr)) andalso
                                            (not al_truthy(xa_air_r16ds_slice_mem_ok_p(Iv, maps:keys(Sl), al_cdr(Sr)))))) of
                                        true -> [Iv, Taken, Chg, InsPos];
                                        false ->
                                            ChM = xa_air_r16ds_ch_map(Ch, #{}),
                                            MoveM = xa_air_r16ds_gcalc_move(Iv, al_wrap((K - 1)), InsPos, Sl, ChM, Um, ExtM, #{}),
                                            Er = xa_air_r16ds_emit_slice(
                                                Iv,
                                                InsPos,
                                                K,
                                                Sl,
                                                MoveM,
                                                Vt,
                                                Taken,
                                                #{},
                                                xa_air_r16ds_copy_pre(Iv, 0, InsPos, nil)
                                            ),
                                            A1 = xa_air_r16ds_emit_chain_is(Iv, K, EndI, ChM, al_nth(1, Er), al_nth(0, Er)),
                                            NewPos = xa_list_len(A1),
                                            SkipM = xa_air_r16ds_union_m(MoveM, ChM),
                                            Niv = xa_air_r16ds_copy_rest(Iv, InsPos, N, SkipM, A1),
                                            xa_air_r16ds_group_loop(Niv, NewPos, ExtM, Vt, al_nth(2, Er), al_wrap((Rem - 1)), true)
                                    end
                            end
                    end
            end
    end.

%% Phase 4 of R16-3: Sink pure `v.load`/`l.load` instructions in `[0 .. hi)` whose FIRST use is `>= hi` (strictly
%% after the grouped `v.sqrt`/`v.div` prefix!) right to `hi` whenever no aliasing store sits in `[0 .. hi)`.
%% Frees XMM registers that are only needed for post-divider updates so all grouped `sqrtpd`/`divpd` results stay in registers!
% local
% -spec xa_air_r16ds_first_use(any(), integer()) -> integer().
xa_air_r16ds_first_use(Us, Best) ->
    case (Us =:= nil orelse Us =:= []) of
        true -> Best;
        false ->
            U = al_car(Us),
            xa_air_r16ds_first_use(
                al_cdr(Us),
                case (U < Best) of
                    true -> U;
                    false -> Best
                end
            )
    end.

% local
% -spec xa_air_r16ds_sink_loads_scan(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r16ds_sink_loads_scan(Iv, I, Hi, Um, ExtM, Sts, SinkM) ->
    case (I >= Hi) of
        true -> SinkM;
        false ->
            Ins = al_at(Iv, I),
            Mi = xa_air_r16ds_const_mem_info(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Dnm = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            case ((not (Dnm =:= nil orelse Dnm =:= [])) andalso
                (is_list(Mi) andalso Mi =/= []) andalso
                (al_car(Mi) =:= ld) andalso
                ((Sts =:= nil orelse Sts =:= []) orelse al_truthy(xa_air_r16ds_ld_disjoint_sts_p(Mi, Sts))) andalso
                al_truthy(begin
                    Us = maps:get(Dnm, Um, nil),
                    ((is_list(Us) andalso Us =/= []) andalso (xa_air_r16ds_first_use(Us, 999999999) >= Hi))
                end)) of
                true -> xa_air_r16ds_sink_loads_scan(Iv, al_wrap((I + 1)), Hi, Um, ExtM, Sts, al_put(SinkM, I, true));
                false -> xa_air_r16ds_sink_loads_scan(Iv, al_wrap((I + 1)), Hi, Um, ExtM, Sts, SinkM)
            end
    end.

% local
% -spec xa_air_r16ds_sink_loads_emit(list(), integer(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r16ds_sink_loads_emit(Iv, I, Hi, N, SinkM, Sunk, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> case (I =:= Hi) of
            true -> xa_air_r16ds_sink_loads_emit(
                Iv,
                al_wrap((I + 1)),
                Hi,
                N,
                SinkM,
                nil,
                al_cons(al_at(Iv, I), xa_append_fast(Sunk, Acc))
            );
            false -> case ((I < Hi) andalso maps:is_key(I, SinkM)) of
                true -> xa_air_r16ds_sink_loads_emit(Iv, al_wrap((I + 1)), Hi, N, SinkM, al_cons(al_at(Iv, I), Sunk), Acc);
                false -> xa_air_r16ds_sink_loads_emit(Iv, al_wrap((I + 1)), Hi, N, SinkM, Sunk, al_cons(al_at(Iv, I), Acc))
            end
        end
    end.

% local
% -spec xa_air_r16ds_sink_prefix_loads(list(), integer(), any()) -> any().
xa_air_r16ds_sink_prefix_loads(Iv, Hi, ExtM) ->
    N = al_len(Iv),
    Sr = xa_air_r16ds_scan_range_stores(Iv, 0, al_wrap((Hi - 1)), nil),
    case ((Hi =< 1) orelse (Hi >= N) orelse (not al_truthy(al_car(Sr)))) of
        true -> [Iv];
        false ->
            Sc = xa_air_r16ds_scan_blk(Iv, 0, N, #{}, #{}, 0, 0),
            Sm = xa_air_r16ds_sink_loads_scan(Iv, 0, Hi, al_nth(1, Sc), ExtM, al_cdr(Sr), #{}),
            case (al_len(Sm) =:= 0) of
                true -> [Iv];
                false -> al_cons(xa_air_r16ds_sink_loads_emit(Iv, 0, Hi, N, Sm, nil, nil), true)
            end
    end.

% local
% -spec xa_air_r16ds_blks(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r16ds_blks(Blks, B, Nb, Vt, Taken, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blks
end, Chg);
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            Ni = al_len(Iv),
            Sc = case ((Ni >= 4) andalso (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")))) of
                true -> xa_air_r16ds_scan_blk(Iv, 0, Ni, #{}, #{}, 0, 0);
                false -> nil
            end,
            case ((Sc =:= nil orelse Sc =:= []) orelse (al_nth(2, Sc) < 2)) of
                true -> xa_air_r16ds_blks(Blks, al_wrap((B + 1)), Nb, Vt, Taken, al_cons(Blk, Acc), Chg);
                false ->
                    ExtM = xa_air_r16ds_ext_uses(Blks, 0, Nb, B, #{}),
                    R = xa_air_r16ds_blk_rounds(Iv, ExtM, Vt, Taken, 16, nil),
                    Iv1 = al_nth(0, R),
                    Tk1 = al_nth(1, R),
                    Ch1 = al_nth(2, R),
                    K0 = case al_truthy(Ch1) of
                        true -> xa_air_r16ds_find_vsqrt(Iv1, 0, al_len(Iv1));
                        false -> -1
                    end,
                    Gr = case (K0 >= 0) of
                        true ->
                            Sc0 = xa_air_r16ds_scan_blk(Iv1, 0, al_len(Iv1), #{}, #{}, 0, 0),
                            Ch0 = xa_air_r16ds_vchain(Iv1, K0, al_len(Iv1), al_nth(1, Sc0), ExtM),
                            case (Ch0 =:= nil orelse Ch0 =:= []) of
                                true -> [Iv1, Tk1, nil, 0];
                                false -> xa_air_r16ds_group_loop(Iv1, al_wrap((al_nth(4, Ch0) + 1)), ExtM, Vt, Tk1, 4, nil)
                            end;
                        false -> [Iv1, Tk1, nil, 0]
                    end,
                    Sk = case al_truthy(al_nth(2, Gr)) of
                        true -> xa_air_r16ds_sink_prefix_loads(al_nth(0, Gr), al_nth(3, Gr), ExtM);
                        false -> [al_nth(0, Gr)]
                    end,
                    Dr = case (al_truthy(Ch1) orelse al_truthy(al_nth(2, Gr))) of
                        true -> xa_air_r16ds_pack_d2(al_car(Sk), ExtM, Vt, al_nth(1, Gr));
                        false -> [al_car(Sk), al_nth(1, Gr), nil]
                    end,
                    Iv2 = al_nth(0, Dr),
                    Tk2 = al_nth(1, Dr),
                    Ch2 = case Ch1 of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_nth(2, Gr) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case al_cdr(Sk) of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            al_nth(2, Dr)
                                    end
                            end
                    end,
                    Nblk = case al_truthy(Ch2) of
                        true ->
                            xa_air_mk_blk(
                                B,
                                xa_air_blk_name(Blk),
                                xa_air_blk_params(Blk),
                                Iv2,
                                xa_air_blk_term(Blk),
                                xa_air_blk_attrs(Blk)
                            );
                        false -> Blk
                    end,
                    xa_air_r16ds_blks(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Vt,
                        Tk2,
                        al_cons(Nblk, Acc),
                        case Chg of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> Ch2 end
                    )
            end
    end.

%% Match a full 4-inst `(vec f64 2)` chain starting at `k`: `v.sqrt`, `v.mul`, `v.broadcast`, `v.div`.
%% Returns `(k end-i vx-nm num-nm dv-dst-nm)` or `nil`.
% local
% -spec xa_air_r16a4_match_ch(list(), integer(), integer(), any()) -> any().
xa_air_r16a4_match_ch(Iv, K, N, Vt) ->
    case (al_wrap((K + 3)) > al_wrap((N - 1))) of
        true -> nil;
        false ->
            I0 = al_at(Iv, K),
            I1 = al_at(Iv, al_wrap((K + 1))),
            I2 = al_at(Iv, al_wrap((K + 2))),
            I3 = al_at(Iv, al_wrap((K + 3))),
            V2ty = [vec, "f64", 2],
            Sq = xa_air_r16ds_v2f64_dst(I0),
            Mp = xa_air_r16ds_v2f64_dst(I1),
            Dn = xa_air_r16ds_v2f64_dst(I2),
            Dv = xa_air_r16ds_v2f64_dst(I3),
            A0 = xa_air_inst_args(I0),
            A1 = xa_air_inst_args(I1),
            A2 = xa_air_inst_args(I2),
            A3 = xa_air_inst_args(I3),
            case ((not (Sq =:= nil orelse Sq =:= [])) andalso
                (not (Mp =:= nil orelse Mp =:= [])) andalso
                (not (Dn =:= nil orelse Dn =:= [])) andalso
                (not (Dv =:= nil orelse Dv =:= [])) andalso
                (al_str(xa_air_inst_op(I0)) =:= "v.sqrt") andalso
                (al_str(xa_air_inst_op(I1)) =:= "v.mul") andalso
                (al_str(xa_air_inst_op(I2)) =:= "v.broadcast") andalso
                (al_str(xa_air_inst_op(I3)) =:= "v.div") andalso
                (xa_list_len(A0) =:= 1) andalso
                (xa_air_v_op_tag(al_car(A0)) =:= var) andalso
                (xa_list_len(A1) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A1)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, A1)) =:= var) andalso
                (xa_list_len(A2) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A2)) =:= 'imm-type') andalso
                al_truthy(xa_air_type_eq_p(xa_air_v_op_arg1(al_nth(0, A2)), V2ty)) andalso
                (xa_air_v_op_tag(al_nth(1, A2)) =:= var) andalso
                (al_str(xa_air_v_op_type(al_nth(1, A2), Vt)) =:= "f64") andalso
                (xa_list_len(A3) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A3)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, A3)) =:= var)) of
                true ->
                    Vx = xa_air_v_op_arg1(al_car(A0)),
                    Num = xa_air_v_op_arg1(al_nth(1, A2)),
                    case ((((xa_air_v_op_arg1(al_nth(0, A1)) =:= Vx) andalso (xa_air_v_op_arg1(al_nth(1, A1)) =:= Sq)) orelse
                            ((xa_air_v_op_arg1(al_nth(0, A1)) =:= Sq) andalso (xa_air_v_op_arg1(al_nth(1, A1)) =:= Vx))) andalso
                        (xa_air_v_op_arg1(al_nth(0, A3)) =:= Dn) andalso
                        (xa_air_v_op_arg1(al_nth(1, A3)) =:= Mp)) of
                        true -> [K, al_wrap((K + 3)), Vx, Num, Dv, Sq, Mp, Dn];
                        false -> nil
                    end;
                false -> nil
            end
    end.

% local
% -spec xa_air_r16a4_uses_before_p(any(), integer()) -> boolean().
xa_air_r16a4_uses_before_p(Us, Lim) ->
    case (Us =:= nil orelse Us =:= []) of
        true -> nil;
        false -> case (al_car(Us) =< Lim) of
            true -> true;
            false -> xa_air_r16a4_uses_before_p(al_cdr(Us), Lim)
        end
    end.

%% Find next pair of widenable adjacent 128-bit chains `(c1 c2)` in `iv` starting at `i`.
% local
% -spec xa_air_r16a4_find_pair(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r16a4_find_pair(Iv, I, N, Um, ExtM, Vt) ->
    case (I >= N) of
        true -> nil;
        false ->
            C1 = xa_air_r16a4_match_ch(Iv, I, N, Vt),
            case ((C1 =:= nil orelse C1 =:= []) orelse
                (not al_truthy(xa_air_r16ds_one_use_p(al_nth(5, C1), Um, ExtM))) orelse
                (not al_truthy(xa_air_r16ds_one_use_p(al_nth(6, C1), Um, ExtM))) orelse
                (not al_truthy(xa_air_r16ds_one_use_p(al_nth(7, C1), Um, ExtM)))) of
                true -> xa_air_r16a4_find_pair(Iv, al_wrap((I + 1)), N, Um, ExtM, Vt);
                false ->
                    K2 = xa_air_r16ds_find_vsqrt(Iv, al_wrap((al_nth(1, C1) + 1)), N),
                    case ((K2 < 0) orelse (al_wrap((K2 - al_nth(1, C1))) > 32)) of
                        true -> xa_air_r16a4_find_pair(Iv, al_wrap((al_nth(1, C1) + 1)), N, Um, ExtM, Vt);
                        false ->
                            C2 = xa_air_r16a4_match_ch(Iv, K2, N, Vt),
                            case ((not (C2 =:= nil orelse C2 =:= [])) andalso
                                (al_nth(3, C1) =:= al_nth(3, C2)) andalso
                                (not al_truthy(xa_air_r16a4_uses_before_p(maps:get(al_nth(4, C1), Um, nil), al_nth(1, C2)))) andalso
                                al_truthy(xa_air_r16ds_one_use_p(al_nth(5, C2), Um, ExtM)) andalso
                                al_truthy(xa_air_r16ds_one_use_p(al_nth(6, C2), Um, ExtM)) andalso
                                al_truthy(xa_air_r16ds_one_use_p(al_nth(7, C2), Um, ExtM))) of
                                true -> al_cons(C1, C2);
                                false -> xa_air_r16a4_find_pair(Iv, al_wrap((al_nth(1, C1) + 1)), N, Um, ExtM, Vt)
                            end
                    end
            end
    end.

% local
% -spec xa_air_r16a4_widen_one(list(), any(), any(), any(), any()) -> any().
xa_air_r16a4_widen_one(Iv, C1, C2, Vt, Taken) ->
    K1 = al_nth(0, C1),
    K2 = al_nth(0, C2),
    V4ty = [vec, "f64", 4],
    V2ty = [vec, "f64", 2],
    Ypk = xa_air_opt_loop_fresh_blk("_a4pk_", "", K2, Vt, Taken),
    T1 = al_put(Taken, Ypk, true),
    Ysq = xa_air_opt_loop_fresh_blk("_a4sq_", "", K2, Vt, T1),
    T2 = al_put(T1, Ysq, true),
    Ymp = xa_air_opt_loop_fresh_blk("_a4mp_", "", K2, Vt, T2),
    T3 = al_put(T2, Ymp, true),
    Ydn = xa_air_opt_loop_fresh_blk("_a4dn_", "", K2, Vt, T3),
    T4 = al_put(T3, Ydn, true),
    Ydv = xa_air_opt_loop_fresh_blk("_a4dv_", "", K2, Vt, T4),
    T5 = al_put(T4, Ydv, true),
    I8 = [
        xa_air_mk_inst(
            [[Ypk, V4ty]],
            "v.pack",
            [['imm-type', V4ty], [var, al_nth(2, C1)], [var, al_nth(2, C2)]],
            nil,
            nil,
            nil
        ),
        xa_air_mk_inst([[Ysq, V4ty]], "v.sqrt", [[var, Ypk]], nil, nil, nil),
        xa_air_mk_inst([[Ymp, V4ty]], "v.mul", [[var, Ypk], [var, Ysq]], nil, nil, nil),
        xa_air_mk_inst(
            [[Ydn, V4ty]],
            "v.broadcast",
            [['imm-type', V4ty], [var, al_nth(3, C1)]],
            nil,
            nil,
            nil
        ),
        xa_air_mk_inst([[Ydv, V4ty]], "v.div", [[var, Ydn], [var, Ymp]], nil, nil, nil),
        xa_air_mk_inst(
            [[al_nth(4, C1), V2ty]],
            "v.extract",
            [['imm-type', V2ty], [var, Ydv], ['imm-i', 0]],
            nil,
            nil,
            nil
        ),
        xa_air_mk_inst(
            [[al_nth(4, C2), V2ty]],
            "v.extract",
            [['imm-type', V2ty], [var, Ydv], ['imm-i', 1]],
            nil,
            nil,
            nil
        ),
        xa_air_mk_inst(nil, "v.zeroupper", nil, nil, nil, nil)
    ],
    DelM = al_put(al_put(al_put(al_put(al_put(al_put(al_put(#{}, K1, true), al_wrap((K1 + 1)), true), al_wrap((K1 + 2)), true), al_wrap((K1 + 3)), true), al_wrap((K2 + 1)), true), al_wrap((K2 + 2)), true), al_wrap((K2 + 3)), true),
    al_cons(xa_air_r16ds_pack_d2_emit(Iv, 0, al_len(Iv), DelM, al_put(#{}, K2, I8), nil), T5).

% local
% -spec xa_air_r16a4_widen_iv(list(), any(), any(), any(), integer(), integer()) -> any().
xa_air_r16a4_widen_iv(Iv, ExtM, Vt, Taken, Rem, Cnt) ->
    case (Rem =< 0) of
        true -> [Iv, Taken, Cnt];
        false ->
            Sc = xa_air_r16ds_scan_blk(Iv, 0, al_len(Iv), #{}, #{}, 0, 0),
            Pr = xa_air_r16a4_find_pair(Iv, 0, al_len(Iv), al_nth(1, Sc), ExtM, Vt),
            case (Pr =:= nil orelse Pr =:= []) of
                true -> [Iv, Taken, Cnt];
                false ->
                    R = xa_air_r16a4_widen_one(Iv, al_car(Pr), al_cdr(Pr), Vt, Taken),
                    xa_air_r16a4_widen_iv(al_car(R), ExtM, Vt, al_cdr(R), al_wrap((Rem - 1)), al_wrap((Cnt + 1)))
            end
    end.

%% Rewrite one `len-lin` peer term list `(c v) ...` through SSA renaming map `sm`.
% local
xa_air_r16a4_ren_ll_terms(Terms, Sm, Acc) ->
    case (Terms =:= nil orelse Terms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Tm = al_car(Terms),
            V = al_nth(1, Tm),
            R = maps:get(V, Sm, nil),
            V1 = case ((is_list(R) andalso R =/= []) andalso (al_car(R) =:= var)) of
                true -> al_car(al_cdr(R));
                false -> V
            end,
            xa_air_r16a4_ren_ll_terms(al_cdr(Terms), Sm, al_cons([al_nth(0, Tm), V1], Acc))
    end.

%% Rewrite peer-referencing facts (`len-of` and `len-lin`) through SSA renaming map `sm`.
% local
xa_air_r16a4_ren_fact(F, Sm) ->
    case (not (is_list(F) andalso F =/= [])) of
        true -> F;
        false -> case ((al_car(F) =:= "len-of") andalso al_pairp(al_cdr(F))) of
            true -> R = maps:get(al_nth(1, F), Sm, nil),
            case ((is_list(R) andalso R =/= []) andalso (al_car(R) =:= var)) of
                true -> ["len-of", al_car(al_cdr(R))];
                false -> F
            end;
            false -> case ((al_car(F) =:= "len-lin") andalso al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
                true -> ["len-lin" | al_cons(al_nth(1, F), xa_air_r16a4_ren_ll_terms(al_cdr(al_cdr(F)), Sm, nil))];
                false -> F
            end
        end
    end.

%% Rewrite every fact in `fs` through SSA renaming map `sm`.
% local
xa_air_r16a4_ren_facts(Fs, Sm, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_r16a4_ren_facts(al_cdr(Fs), Sm, al_cons(xa_air_r16a4_ren_fact(al_car(Fs), Sm), Acc))
    end.

%% Rewrite operands in `ops` through `sm`, including `imm-fact` payloads (`h.refine`).
% local
xa_air_r16a4_ren_ops(Ops, Sm, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Op = al_car(Ops),
            Op1 = case (xa_air_v_op_tag(Op) =:= 'imm-fact') of
                true -> ['imm-fact', xa_air_r16a4_ren_fact(xa_air_v_op_arg1(Op), Sm)];
                false -> xa_air_opt_subst_op(Op, Sm)
            end,
            xa_air_r16a4_ren_ops(al_cdr(Ops), Sm, al_cons(Op1, Acc))
    end.

%% Pass 1 of parameter renaming: allocate fresh names and populate `sm` for all parameters first.
% local
% -spec xa_air_r16a4_ren_ps_names(any(), string(), integer(), any(), any(), any(), any()) -> any().
xa_air_r16a4_ren_ps_names(Ps, Sfx, Idx, Vt, Taken, Sm, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [lists:reverse(Acc), Sm, Taken];
        false ->
            P = al_car(Ps),
            Nm = xa_air_v_param_name(P),
            Nn = xa_air_opt_loop_fresh_blk((Nm ++ Sfx), "", Idx, Vt, Taken),
            xa_air_r16a4_ren_ps_names(
                al_cdr(Ps),
                Sfx,
                al_wrap((Idx + 1)),
                Vt,
                al_put(Taken, Nn, true),
                al_put(Sm, Nm, [var, Nn]),
                al_cons([Nn, xa_air_v_param_type(P), xa_air_v_param_facts(P)], Acc)
            )
    end.

%% Pass 2 of parameter renaming: rewrite every parameter's relational facts through the complete `sm`.
% local
xa_air_r16a4_ren_ps_facts(Ps, Sm, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            Fs = al_nth(2, P),
            xa_air_r16a4_ren_ps_facts(
                al_cdr(Ps),
                Sm,
                al_cons([
                    al_nth(0, P),
                    al_nth(1, P),
                    case (Fs =:= nil orelse Fs =:= []) of
                        true -> nil;
                        false -> xa_air_r16a4_ren_facts(Fs, Sm, nil)
                    end
                ], Acc)
            )
    end.

%% Collision-free fresh renaming of every SSA var defined in `ps`/`iv` (including `len-of`/`len-lin` facts).
% local
% -spec xa_air_r16a4_ren_ps(any(), string(), integer(), any(), any(), any(), any()) -> any().
xa_air_r16a4_ren_ps(Ps, Sfx, Idx, Vt, Taken, Sm, Acc) ->
    R1 = xa_air_r16a4_ren_ps_names(Ps, Sfx, Idx, Vt, Taken, Sm, Acc),
    [xa_air_r16a4_ren_ps_facts(al_nth(0, R1), al_nth(1, R1), nil), al_nth(1, R1), al_nth(2, R1)].

% local
% -spec xa_air_r16a4_ren_ds(any(), string(), integer(), any(), any(), any(), any()) -> any().
xa_air_r16a4_ren_ds(Ds, Sfx, Idx, Vt, Taken, Sm, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> [lists:reverse(Acc), Sm, Taken];
        false ->
            D = al_car(Ds),
            Nm = xa_air_v_dst_name(D),
            Nn = xa_air_opt_loop_fresh_blk((Nm ++ Sfx), "", Idx, Vt, Taken),
            xa_air_r16a4_ren_ds(
                al_cdr(Ds),
                Sfx,
                al_wrap((Idx + 1)),
                Vt,
                al_put(Taken, Nn, true),
                al_put(Sm, Nm, [var, Nn]),
                al_cons([Nn, xa_air_v_dst_type(D)], Acc)
            )
    end.

% local
% -spec xa_air_r16a4_ren_iv(list(), integer(), integer(), string(), any(), any(), any(), any()) -> any().
xa_air_r16a4_ren_iv(Iv, I, N, Sfx, Vt, Taken, Sm, Acc) ->
    case (I >= N) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), Sm, Taken];
        false ->
            Ins = al_at(Iv, I),
            As1 = xa_air_r16a4_ren_ops(xa_air_inst_args(Ins), Sm, nil),
            Fs0 = xa_air_inst_facts(Ins),
            Fs1 = case (Fs0 =:= nil orelse Fs0 =:= []) of
                true -> nil;
                false -> xa_air_r16a4_ren_facts(Fs0, Sm, nil)
            end,
            Dr = xa_air_r16a4_ren_ds(xa_air_inst_dsts(Ins), Sfx, I, Vt, Taken, Sm, nil),
            xa_air_r16a4_ren_iv(
                Iv,
                al_wrap((I + 1)),
                N,
                Sfx,
                Vt,
                al_nth(2, Dr),
                al_nth(1, Dr),
                al_cons(xa_air_mk_inst(
                    al_nth(0, Dr),
                    xa_air_inst_op(Ins),
                    As1,
                    Fs1,
                    xa_air_inst_src(Ins),
                    xa_air_inst_attrs(Ins)
                ), Acc)
            )
    end.

% local
% -spec xa_air_r16a4_ren_ref(any(), string(), string(), any()) -> any().
xa_air_r16a4_ren_ref(Ref, OldNm, NewNm, Sm) ->
    Tnm = xa_air_r16_ref_nm(Ref),
    As1 = xa_air_opt_subst_ops(xa_air_r16_ref_args(Ref), Sm, nil),
    [
        'blk-ref',
        case (Tnm =:= OldNm) of
            true -> NewNm;
            false -> Tnm
        end,
        As1
    ].

% local
xa_air_r16a4_pvars(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_r16a4_pvars(al_cdr(Ps), al_cons([var, xa_air_v_param_name(al_car(Ps))], Acc))
    end.

%% Dual-dispatch 3-block tail-loop `(entry -> br exit body, body -> jump entry)` behind `lv-avx2`!
xa_air_opt_r16_avx2_divsqrt_fn(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    At = xa_air_fn_attrs(Fn),
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        (not (Nb =:= 3)) orelse
        al_truthy(xa_air_v_has_attr_p(At, "no-loop-vec")) orelse
        al_truthy(xa_air_v_has_attr_p(At, "opt-size")) orelse
        al_truthy(xa_air_v_has_attr_p(At, "wproof-body")) orelse
        al_truthy(xa_air_v_has_attr_p(At, "ffi-export")) orelse
        al_truthy(xa_air_opt_lv_avx2_p(Fn))) of
        true -> Fn;
        false ->
            B0 = al_at(Blks, 0),
            B1 = al_at(Blks, 1),
            B2 = al_at(Blks, 2),
            T0 = xa_air_blk_term(B0),
            T1 = xa_air_blk_term(B1),
            T2 = xa_air_blk_term(B2),
            case (not ((not (T0 =:= nil orelse T0 =:= [])) andalso
                (al_str(xa_air_term_op(T0)) =:= "br") andalso
                (xa_list_len(xa_air_term_args(T0)) =:= 3) andalso
                (not (T1 =:= nil orelse T1 =:= [])) andalso
                (al_str(xa_air_term_op(T1)) =:= "ret") andalso
                (al_len(xa_air_blk_insts(B1)) =:= 0) andalso
                (not (T2 =:= nil orelse T2 =:= [])) andalso
                (al_str(xa_air_term_op(T2)) =:= "jump") andalso
                (xa_list_len(xa_air_term_args(T2)) =:= 1) andalso
                (xa_air_r16_ref_nm(al_nth(1, xa_air_term_args(T0))) =:= al_str(xa_air_blk_name(B1))) andalso
                (xa_air_r16_ref_nm(al_nth(2, xa_air_term_args(T0))) =:= al_str(xa_air_blk_name(B2))) andalso
                al_null(xa_air_blk_params(B1)) andalso
                al_null(xa_air_blk_params(B2)) andalso
                (xa_air_r16_ref_nm(al_car(xa_air_term_args(T2))) =:= al_str(xa_air_blk_name(B0))))) of
                true -> Fn;
                false ->
                    Vt = xa_air_fn_valtbl(Fn),
                    Bi = xa_air_fn_blkidx(Fn),
                    ExtM = xa_air_r16ds_ext_uses(Blks, 0, Nb, 2, #{}),
                    Wr = xa_air_r16a4_widen_iv(xa_air_blk_insts(B2), ExtM, Vt, Bi, 8, 0),
                    case (al_nth(2, Wr) < 1) of
                        true -> Fn;
                        false ->
                            Tk0 = al_nth(1, Wr),
                            Hnm = al_str(xa_air_blk_name(B0)),
                            Hs2 = xa_air_opt_loop_fresh_blk("_a4s2_", "", 0, Vt, Tk0),
                            Tk1 = al_put(Tk0, Hs2, true),
                            Ha4 = xa_air_opt_loop_fresh_blk("_a4h_", "", 0, Vt, Tk1),
                            Tk2 = al_put(Tk1, Ha4, true),
                            Ba4 = xa_air_opt_loop_fresh_blk("_a4b_", "", 0, Vt, Tk2),
                            Tk3 = al_put(Tk2, Ba4, true),
                            Ea4 = xa_air_opt_loop_fresh_blk("_a4e_", "", 0, Vt, Tk3),
                            Tk4 = al_put(Tk3, Ea4, true),
                            Hx = xa_air_opt_loop_fresh_blk("_a4hx_", "", 0, Vt, Tk4),
                            Tk5 = al_put(Tk4, Hx, true),
                            Ps0 = xa_air_blk_params(B0),
                            Pv0 = xa_air_r16a4_pvars(Ps0, nil),
                            RH0 = xa_air_r16a4_ren_ps(Ps0, "_s2_", 0, Vt, Tk5, #{}, nil),
                            RH0i = xa_air_r16a4_ren_iv(
                                xa_air_blk_insts(B0),
                                0,
                                al_len(xa_air_blk_insts(B0)),
                                "_s2_",
                                Vt,
                                al_nth(2, RH0),
                                al_nth(1, RH0),
                                nil
                            ),
                            SmS2 = al_nth(1, RH0i),
                            Tk6 = al_nth(2, RH0i),
                            BHs2 = xa_air_mk_blk(
                                1,
                                Hs2,
                                al_nth(0, RH0),
                                al_nth(0, RH0i),
                                xa_air_mk_term(
                                    "br",
                                    [
                                        al_car(xa_air_opt_subst_ops([al_nth(0, xa_air_term_args(T0))], SmS2, nil)),
                                        al_nth(1, xa_air_term_args(T0)),
                                        al_nth(2, xa_air_term_args(T0))
                                    ],
                                    xa_air_term_src(T0),
                                    xa_air_term_attrs(T0)
                                ),
                                xa_air_blk_attrs(B0)
                            ),
                            BE1 = xa_air_mk_blk(
                                2,
                                xa_air_blk_name(B1),
                                nil,
                                xa_air_blk_insts(B1),
                                xa_air_mk_term(
                                    "ret",
                                    xa_air_opt_subst_ops(xa_air_term_args(T1), SmS2, nil),
                                    xa_air_term_src(T1),
                                    xa_air_term_attrs(T1)
                                ),
                                xa_air_blk_attrs(B1)
                            ),
                            RB2 = xa_air_r16a4_ren_iv(
                                xa_air_blk_insts(B2),
                                0,
                                al_len(xa_air_blk_insts(B2)),
                                "_s2_",
                                Vt,
                                Tk6,
                                SmS2,
                                nil
                            ),
                            Tk7 = al_nth(2, RB2),
                            BB2 = xa_air_mk_blk(
                                3,
                                xa_air_blk_name(B2),
                                nil,
                                al_nth(0, RB2),
                                xa_air_mk_term(
                                    "jump",
                                    [xa_air_r16a4_ren_ref(al_car(xa_air_term_args(T2)), Hnm, Hs2, al_nth(1, RB2))],
                                    xa_air_term_src(T2),
                                    xa_air_term_attrs(T2)
                                ),
                                xa_air_blk_attrs(B2)
                            ),
                            RHa = xa_air_r16a4_ren_ps(Ps0, "_a4_", 0, Vt, Tk7, #{}, nil),
                            RHai = xa_air_r16a4_ren_iv(
                                xa_air_blk_insts(B0),
                                0,
                                al_len(xa_air_blk_insts(B0)),
                                "_a4_",
                                Vt,
                                al_nth(2, RHa),
                                al_nth(1, RHa),
                                nil
                            ),
                            SmA4 = al_nth(1, RHai),
                            Tk8 = al_nth(2, RHai),
                            BHa4 = xa_air_mk_blk(
                                4,
                                Ha4,
                                al_nth(0, RHa),
                                al_nth(0, RHai),
                                xa_air_mk_term(
                                    "br",
                                    [
                                        al_car(xa_air_opt_subst_ops([al_nth(0, xa_air_term_args(T0))], SmA4, nil)),
                                        ['blk-ref', Ea4, nil],
                                        ['blk-ref', Ba4, nil]
                                    ],
                                    xa_air_term_src(T0),
                                    xa_air_term_attrs(T0)
                                ),
                                xa_air_blk_attrs(B0)
                            ),
                            BEa4 = xa_air_mk_blk(
                                5,
                                Ea4,
                                nil,
                                al_vec([xa_air_mk_inst(nil, "v.zeroupper", nil, nil, nil, nil)]),
                                xa_air_mk_term(
                                    "ret",
                                    xa_air_opt_subst_ops(xa_air_term_args(T1), SmA4, nil),
                                    xa_air_term_src(T1),
                                    xa_air_term_attrs(T1)
                                ),
                                nil
                            ),
                            RBa = xa_air_r16a4_ren_iv(al_nth(0, Wr), 0, al_len(al_nth(0, Wr)), "_a4_", Vt, Tk8, SmA4, nil),
                            BBa4 = xa_air_mk_blk(
                                6,
                                Ba4,
                                nil,
                                al_nth(0, RBa),
                                xa_air_mk_term(
                                    "jump",
                                    [xa_air_r16a4_ren_ref(al_car(xa_air_term_args(T2)), Hnm, Ha4, al_nth(1, RBa))],
                                    xa_air_term_src(T2),
                                    xa_air_term_attrs(T2)
                                ),
                                xa_air_blk_attrs(B2)
                            ),
                            BSel = xa_air_mk_blk(
                                0,
                                Hnm,
                                Ps0,
                                al_vec([xa_air_mk_inst([[Hx, "b1"]], "l.cpu.has", [['imm-sym', "avx2-fma"]], nil, nil, nil)]),
                                xa_air_mk_term("br", [[var, Hx], ['blk-ref', Ha4, Pv0], ['blk-ref', Hs2, Pv0]], nil, nil),
                                ["lv-avx2"]
                            ),
                            xa_air_opt_lv_avx2_eff(xa_air_opt_rebuild_fn(Fn, al_vec([BSel, BHs2, BE1, BB2, BHa4, BEa4, BBa4])))
                    end
            end
    end.

xa_air_opt_r16_f64_divsqrt_slp_fn(Fn) ->
    At = xa_air_fn_attrs(Fn),
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        al_truthy(xa_air_v_has_attr_p(At, "no-loop-vec")) orelse
        al_truthy(xa_air_v_has_attr_p(At, "opt-size")) orelse
        al_truthy(xa_air_v_has_attr_p(At, "wproof-body"))) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            R = xa_air_r16ds_blks(Blks, 0, Nb, xa_air_fn_valtbl(Fn), #{}, nil, nil),
            case (not al_truthy(al_cdr(R))) of
                true -> Fn;
                false -> xa_air_opt_r16_avx2_divsqrt_fn(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, al_car(R))))
            end
    end.

% local
xa_air_r16_ref_nm(Ref) ->
    case (xa_air_v_op_tag(Ref) =:= 'blk-ref') of
        true -> al_str(xa_air_v_op_arg1(Ref));
        false -> ""
    end.

% local
xa_air_r16_ref_args(Ref) ->
    case (xa_air_v_op_tag(Ref) =:= 'blk-ref') of
        true -> xa_air_v_op_arg2(Ref);
        false -> nil
    end.

%% Direct AIR-L text wrapper for `xa-air-opt-r16-f64-divsqrt-slp-fn` (used by unit tests).
% -spec xa_air_opt_r16_f64_divsqrt_slp_text(string()) -> string().
xa_air_opt_r16_f64_divsqrt_slp_text(Txt) ->
    Pr = xa_air_parse_str(Txt),
    case al_null(al_car(Pr)) of
        true -> error(al_cdr(Pr));
        false ->
            M = al_cdr(Pr),
            Fns = xa_air_mod_funcs(M),
            xa_air_print_mod(
                xa_air_mk_mod(
                    xa_air_mod_name(M),
                    xa_air_mod_data(M),
                    xa_air_r16ds_map_fns(Fns, nil),
                    xa_air_mod_attrs(M)
                )
            )
    end.

% local
xa_air_r16ds_map_fns(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_r16ds_map_fns(al_cdr(Fns), al_cons(xa_air_opt_r16_f64_divsqrt_slp_fn(al_car(Fns)), Acc))
    end.

%% True when `blk` has zero calls and is neither `handler` nor already `cold` nor a `loop-header`.
% local
% -spec xa_air_r17hl_plain_blk_p(any()) -> boolean().
xa_air_r17hl_plain_blk_p(Blk) ->
    At = xa_air_blk_attrs(Blk),
    ((not al_truthy(xa_air_v_has_attr_p(At, "handler"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(At, "cold"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(At, "loop-header")))).

% local
% -spec xa_air_r17hl_no_call_p(list(), integer(), integer()) -> boolean().
xa_air_r17hl_no_call_p(Iv, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(xa_air_v_any_call_op_p(al_str(xa_air_inst_op(al_at(Iv, I))))) of
            true -> nil;
            false -> xa_air_r17hl_no_call_p(Iv, al_wrap((I + 1)), N)
        end
    end.

%% Tail-recursive 1..3-hop hot-continuation cost check: returns total insts to `hbid` (`<= 10`) or -1.
% local
% -spec xa_air_r17hl_hot_cost_wl(any(), integer(), list(), any(), any()) -> integer().
xa_air_r17hl_hot_cost_wl(Wl, Hbid, Blks, Bi, Lset) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> -1;
        false ->
            It = al_car(Wl),
            Bid = al_nth(0, It),
            Hops = al_nth(1, It),
            Acc = al_nth(2, It),
            Rest = al_cdr(Wl),
            case (Bid =:= Hbid) of
                true -> Acc;
                false -> case ((Hops =< 0) orelse (Acc > 10) orelse (not maps:is_key(Bid, Lset))) of
                    true -> xa_air_r17hl_hot_cost_wl(Rest, Hbid, Blks, Bi, Lset);
                    false -> Blk = al_at(Blks, Bid),
                    Iv = xa_air_blk_insts(Blk),
                    Ni = al_len(Iv),
                    Tm = xa_air_blk_term(Blk),
                    Top = case (Tm =:= nil orelse Tm =:= []) of
                        true -> "";
                        false -> al_str(xa_air_term_op(Tm))
                    end,
                    Tas = case (Tm =:= nil orelse Tm =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Tm)
                    end,
                    case ((Ni > 6) orelse
                        (not al_truthy(xa_air_r17hl_plain_blk_p(Blk))) orelse
                        (not al_truthy(xa_air_r17hl_no_call_p(Iv, 0, Ni)))) of
                        true -> xa_air_r17hl_hot_cost_wl(Rest, Hbid, Blks, Bi, Lset);
                        false -> case ((Top =:= "jump") andalso
                            (xa_list_len(Tas) =:= 1) andalso
                            (xa_air_v_op_tag(al_car(Tas)) =:= 'blk-ref')) of
                            true -> Ti = maps:get(al_str(xa_air_v_op_arg1(al_car(Tas))), Bi, nil),
                            xa_air_r17hl_hot_cost_wl(
                                case (Ti =:= nil orelse Ti =:= []) of
                                    true -> Rest;
                                    false -> al_cons([Ti, al_wrap((Hops - 1)), al_wrap((Acc + Ni))], Rest)
                                end,
                                Hbid,
                                Blks,
                                Bi,
                                Lset
                            );
                            false -> case ((Top =:= "br") andalso
                                (xa_list_len(Tas) =:= 3) andalso
                                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')) of
                                true -> T1 = maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil),
                                T2 = maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil),
                                W1 = case (T2 =:= nil orelse T2 =:= []) of
                                    true -> Rest;
                                    false -> al_cons([T2, al_wrap((Hops - 1)), al_wrap((Acc + Ni))], Rest)
                                end,
                                W2 = case (T1 =:= nil orelse T1 =:= []) of
                                    true -> W1;
                                    false -> al_cons([T1, al_wrap((Hops - 1)), al_wrap((Acc + Ni))], W1)
                                end,
                                xa_air_r17hl_hot_cost_wl(W2, Hbid, Blks, Bi, Lset);
                                false -> xa_air_r17hl_hot_cost_wl(Rest, Hbid, Blks, Bi, Lset)
                            end
                        end
                    end
                end
            end
    end.

% local
% -spec xa_air_r17hl_hot_cost(integer(), integer(), list(), any(), any(), integer(), integer()) -> integer().
xa_air_r17hl_hot_cost(Bid, Hbid, Blks, Bi, Lset, Hops, Acc) ->
    xa_air_r17hl_hot_cost_wl([[Bid, Hops, Acc]], Hbid, Blks, Bi, Lset).

%% Collect total instructions reachable from `wl` inside `lset` (stopping at `hbid` and `hot-bid`), up to `fuel` blocks.
% local
% -spec xa_air_r17hl_cold_sub(any(), integer(), integer(), list(), any(), any(), any(), integer(), integer()) -> any().
xa_air_r17hl_cold_sub(Wl, Hbid, HotBid, Blks, Bi, Lset, Seen, Tot, Fuel) ->
    case ((Wl =:= nil orelse Wl =:= []) orelse (Fuel =< 0)) of
        true -> al_cons(Tot, Seen);
        false -> B = al_car(Wl),
        case ((B =:= Hbid) orelse
            (B =:= HotBid) orelse
            (not maps:is_key(B, Lset)) orelse
            maps:is_key(B, Seen)) of
            true -> xa_air_r17hl_cold_sub(al_cdr(Wl), Hbid, HotBid, Blks, Bi, Lset, Seen, Tot, Fuel);
            false -> Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Tgs = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_r3db_targs(xa_air_term_args(Tm), Bi, nil)
            end,
            xa_air_r17hl_cold_sub(
                xa_rev_prepend(Tgs, al_cdr(Wl)),
                Hbid,
                HotBid,
                Blks,
                Bi,
                Lset,
                al_put(Seen, B, true),
                al_wrap((Tot + al_len(Iv))),
                al_wrap((Fuel - 1))
            )
        end
    end.

%% True when every predecessor of `b` is inside `sub-m` (so marking `b` cold affects no hot path outside `cold-root`).
% local
xa_air_r17hl_all_in(Ps, SubM) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Ps), SubM) of
            true -> xa_air_r17hl_all_in(al_cdr(Ps), SubM);
            false -> nil
        end
    end.

%% Fixed-point filter of `sub-m`: keep `cold-root` plus every block in `sub-m` whose predecessors all lie in `owned-m`.
% local
xa_air_r17hl_grow_owned(Ks, PredsM, OwnedM, Chg) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(OwnedM, Chg);
        false ->
            B = al_car(Ks),
            case ((not maps:is_key(B, OwnedM)) andalso
                al_truthy(xa_air_r17hl_all_in(maps:get(B, PredsM, nil), OwnedM))) of
                true -> xa_air_r17hl_grow_owned(al_cdr(Ks), PredsM, al_put(OwnedM, B, true), true);
                false -> xa_air_r17hl_grow_owned(al_cdr(Ks), PredsM, OwnedM, Chg)
            end
    end.

% local
% -spec xa_air_r17hl_owned_fix(any(), any(), any(), integer()) -> any().
xa_air_r17hl_owned_fix(Ks, PredsM, OwnedM, Rem) ->
    case (Rem =< 0) of
        true -> OwnedM;
        false ->
            R = xa_air_r17hl_grow_owned(Ks, PredsM, OwnedM, nil),
            case (not al_truthy(al_cdr(R))) of
                true -> al_car(R);
                false -> xa_air_r17hl_owned_fix(Ks, PredsM, al_car(R), al_wrap((Rem - 1)))
            end
    end.

% local
% -spec xa_air_r17hl_mark_m(any(), list(), any()) -> any().
xa_air_r17hl_mark_m(Ks, Blks, ColdM) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> ColdM;
        false ->
            B = al_car(Ks),
            Blk = al_at(Blks, B),
            xa_air_r17hl_mark_m(
                al_cdr(Ks),
                Blks,
                case ((B > 0) andalso al_truthy(xa_air_r17hl_plain_blk_p(Blk))) of
                    true -> al_put(ColdM, B, true);
                    false -> ColdM
                end
            )
    end.

% local
% -spec xa_air_r17hl_try_arm(integer(), integer(), integer(), integer(), list(), any(), any(), any(), any(), any()) -> any().
xa_air_r17hl_try_arm(B, HotBid, ColdBid, Hbid, Blks, Bi, PredsM, Lset, Hm, ColdM) ->
    Ps = maps:get(ColdBid, PredsM, nil),
    Hc = case ((not (B =:= Hbid)) andalso
        (not maps:is_key(B, Hm)) andalso
        (not maps:is_key(ColdBid, Hm)) andalso
        (not maps:is_key(HotBid, Hm)) andalso
        maps:is_key(HotBid, Lset) andalso
        maps:is_key(ColdBid, Lset) andalso
        (is_list(Ps) andalso Ps =/= []) andalso
        al_null(al_cdr(Ps)) andalso
        (al_car(Ps) =:= B) andalso
        (not (ColdBid =:= Hbid)) andalso
        (not (ColdBid =:= B)) andalso
        al_truthy(xa_air_r17hl_plain_blk_p(al_at(Blks, ColdBid)))) of
        true -> xa_air_r17hl_hot_cost(HotBid, Hbid, Blks, Bi, Lset, 3, 0);
        false -> -1
    end,
    case ((Hc < 0) orelse (Hc > 10)) of
        true -> ColdM;
        false ->
            Sr = xa_air_r17hl_cold_sub([ColdBid], Hbid, HotBid, Blks, Bi, Lset, #{}, 0, 32),
            Ctot = al_car(Sr),
            SubM = al_cdr(Sr),
            case ((Ctot < 18) orelse (Ctot < al_wrap((al_wrap((Hc + 1)) * 2)))) of
                true -> ColdM;
                false ->
                    Owned = xa_air_r17hl_owned_fix(maps:keys(SubM), PredsM, al_put(#{}, ColdBid, true), 12),
                    xa_air_r17hl_mark_m(maps:keys(Owned), Blks, ColdM)
            end
    end.

% local
% -spec xa_air_r17hl_scan_loop(any(), integer(), list(), any(), any(), any(), any(), any()) -> any().
xa_air_r17hl_scan_loop(Bids, Hbid, Blks, Bi, PredsM, Lset, Hm, ColdM) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> ColdM;
        false ->
            B = al_car(Bids),
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            case ((Tm =:= nil orelse Tm =:= []) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
                (not (xa_list_len(Tas) =:= 3)) orelse
                (not (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref')) orelse
                (not (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')) orelse
                maps:is_key(B, ColdM)) of
                true -> xa_air_r17hl_scan_loop(al_cdr(Bids), Hbid, Blks, Bi, PredsM, Lset, Hm, ColdM);
                false ->
                    T1 = maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil),
                    T2 = maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil),
                    M1 = case ((T1 =:= nil orelse T1 =:= []) orelse (T2 =:= nil orelse T2 =:= []) orelse (T1 =:= T2)) of
                        true -> ColdM;
                        false -> xa_air_r17hl_try_arm(B, T1, T2, Hbid, Blks, Bi, PredsM, Lset, Hm, ColdM)
                    end,
                    M2 = case ((T1 =:= nil orelse T1 =:= []) orelse
                        (T2 =:= nil orelse T2 =:= []) orelse
                        (T1 =:= T2) orelse
                        (not (M1 =:= ColdM))) of
                        true -> M1;
                        false -> xa_air_r17hl_try_arm(B, T2, T1, Hbid, Blks, Bi, PredsM, Lset, Hm, M1)
                    end,
                    xa_air_r17hl_scan_loop(al_cdr(Bids), Hbid, Blks, Bi, PredsM, Lset, Hm, M2)
            end
    end.

% local
% -spec xa_air_r17hl_loops(any(), any(), list(), any(), any(), any(), any()) -> any().
xa_air_r17hl_loops(Hs, Hm, Blks, Bi, PredsM, Rn, ColdM) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> ColdM;
        false ->
            H = al_car(Hs),
            Backs = maps:get(H, Hm, nil),
            Lset = xa_air_opt_licm_body_wl(Backs, al_put(#{}, H, true), PredsM, Rn),
            Cm1 = case (al_len(Lset) > 80) of
                true -> ColdM;
                false -> xa_air_r17hl_scan_loop(maps:keys(Lset), H, Blks, Bi, PredsM, Lset, Hm, ColdM)
            end,
            xa_air_r17hl_loops(al_cdr(Hs), Hm, Blks, Bi, PredsM, Rn, Cm1)
    end.

% local
% -spec xa_air_r17hl_apply(list(), integer(), integer(), any(), any()) -> any().
xa_air_r17hl_apply(Blks, B, Nb, ColdM, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blks, B),
            Nblk = case (not maps:is_key(B, ColdM)) of
                true -> Blk;
                false ->
                    xa_air_mk_blk(
                        B,
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        xa_air_blk_insts(Blk),
                        xa_air_blk_term(Blk),
                        al_cons("cold", xa_air_blk_attrs(Blk))
                    )
            end,
            xa_air_r17hl_apply(Blks, al_wrap((B + 1)), Nb, ColdM, al_cons(Nblk, Acc))
    end.

xa_air_opt_r17_hot_layout_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case (Nb < 4) of
                true -> Fn;
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    Pri = xa_air_opt_blks_pri(Blks, Bi),
                    PredsM = al_nth(0, Pri),
                    Rpo = al_nth(1, Pri),
                    Idom = al_nth(2, Pri),
                    case (not (xa_list_len(Rpo) =:= Nb)) of
                        true -> Fn;
                        false ->
                            Hm = xa_air_opt_licm_backedges(Rpo, Blks, Bi, Idom, #{}),
                            Rn = xa_air_opt_build_rpo_num(Rpo, 0, #{}),
                            ColdM = xa_air_r17hl_loops(maps:keys(Hm), Hm, Blks, Bi, PredsM, Rn, #{}),
                            case (al_len(ColdM) =:= 0) of
                                true -> Fn;
                                false -> xa_air_opt_rebuild_fn(Fn, xa_air_r17hl_apply(Blks, 0, Nb, ColdM, nil))
                            end
                    end
            end
    end.

%% Build map of SSA names proven `>= 0` (either `(range lo hi)` param fact with `lo >= 0`, `l.ult v C` guard
%% true-edge, or `(l.shl nonneg k)` with `0 <= k <= 3` where `nonneg` has bounded range/ult).
% local
xa_air_r17sf_param_nn(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            P = al_car(Ps),
            Nm = xa_air_v_param_name(P),
            Fs = case (xa_list_len(P) >= 3) of
                true -> al_nth(2, P);
                false -> nil
            end,
            Ok = xa_air_r17sf_facts_nn_p(Fs),
            xa_air_r17sf_param_nn(
                al_cdr(Ps),
                case al_truthy(Ok) of
                    true -> al_put(M, Nm, true);
                    false -> M
                end
            )
    end.

%% True when `(range lo hi)` proves `0 <= x <= 2^26` (`67108864`), guaranteeing `((x << 3) + 1024) * 4 < 2^31`
%% with ZERO possibility of 64-bit scaled-index address wraparound!
% local
xa_air_r17sf_facts_nn_p(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Fs)) andalso
            (al_str(al_car(al_car(Fs))) =:= "range") andalso
            (xa_list_len(al_car(Fs)) =:= 3) andalso
            al_truthy(xa_air_s3_fixnum_p(al_nth(1, al_car(Fs)))) andalso
            al_truthy(xa_air_s3_fixnum_p(al_nth(2, al_car(Fs)))) andalso
            (al_nth(1, al_car(Fs)) >= 0) andalso
            (al_nth(2, al_car(Fs)) =< 67108864)) of
            true -> true;
            false -> xa_air_r17sf_facts_nn_p(al_cdr(Fs))
        end
    end.

%% True when `tgt` is strictly edge-dominated by `b -> tgt` (single predecessor `b`, `tgt != b`, `tgt != other`).
% local
% -spec xa_air_r17sf_sole_edge_p(integer(), any(), any(), any()) -> boolean().
xa_air_r17sf_sole_edge_p(B, Tgt, Other, PredsM) ->
    case (not (Tgt =:= nil orelse Tgt =:= [])) of
        true ->
            case (not (Tgt =:= B)) of
                true ->
                    case ((Other =:= nil orelse Other =:= []) orelse (not (Tgt =:= Other))) of
                        true ->
                            begin
                                Ps = maps:get(Tgt, PredsM, nil),
                                ((is_list(Ps) andalso Ps =/= []) andalso al_null(al_cdr(Ps)) andalso (al_car(Ps) =:= B))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Collect vars proven in `[0, C)` (`0 <= C <= 2^26`) -- CONVENTION: every `(cons blk C)` in `nn-m` stores an
%% EXCLUSIVE upper bound `C` (`0 <= v < C`, inclusive `[0, C-1]`). `dom-ub` returns inclusive `C-1`; `edge-ult-lim` converts back to `du+1`.
% -spec xa_air_r17sf_edge_ult_lim(integer(), integer(), string(), list(), any(), any(), any(), any(), integer()) -> integer().
xa_air_r17sf_edge_ult_lim(P, Tb, Xnm, Blks, Bi, DefM, M, Idom, Nb) ->
    Pblk = al_at(Blks, P),
    Tm = xa_air_blk_term(Pblk),
    Tas = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm)
    end,
    Direct = case ((not (Tm =:= nil orelse Tm =:= [])) andalso
        (al_str(xa_air_term_op(Tm)) =:= "br") andalso
        (xa_list_len(Tas) =:= 3) andalso
        (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
        (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
        (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref') andalso
        (maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil) =:= Tb) andalso
        (not (maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil) =:= Tb))) of
        true ->
            Ci = maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), DefM, nil),
            Cas = case ((not (Ci =:= nil orelse Ci =:= [])) andalso (al_str(xa_air_inst_op(Ci)) =:= "l.ult")) of
                true -> xa_air_inst_args(Ci);
                false -> nil
            end,
            case ((xa_list_len(Cas) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Cas)) =:= Xnm) andalso
                (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Cas)))) andalso
                (xa_air_v_op_arg1(al_nth(1, Cas)) >= 0) andalso
                (xa_air_v_op_arg1(al_nth(1, Cas)) =< 67108864)) of
                true -> xa_air_v_op_arg1(al_nth(1, Cas));
                false -> -1
            end;
        false -> -1
    end,
    case (Direct >= 0) of
        true -> Direct;
        false ->
            case maps:is_key(Xnm, M) of
                true ->
                    Du = xa_air_r17sf_dom_ub(maps:get(Xnm, M, nil), P, Idom, Nb, -1),
                    case ((Du >= 0) andalso (Du < 67108864)) of
                        true -> al_wrap((Du + 1));
                        false -> -1
                    end;
                false -> -1
            end
    end.

% local
% -spec xa_air_r17sf_all_preds_lim(any(), integer(), string(), list(), any(), any(), any(), any(), integer(), integer()) -> integer().
xa_air_r17sf_all_preds_lim(Ps, Tb, Xnm, Blks, Bi, DefM, M, Idom, Nb, Hi) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Hi;
        false ->
            Pl = xa_air_r17sf_edge_ult_lim(al_car(Ps), Tb, Xnm, Blks, Bi, DefM, M, Idom, Nb),
            case (Pl < 0) of
                true -> -1;
                false ->
                    xa_air_r17sf_all_preds_lim(
                        al_cdr(Ps),
                        Tb,
                        Xnm,
                        Blks,
                        Bi,
                        DefM,
                        M,
                        Idom,
                        Nb,
                        case (Pl > Hi) of
                            true -> Pl;
                            false -> Hi
                        end
                    )
            end
    end.

% local
% -spec xa_air_r17sf_scan_and_iv(list(), integer(), integer(), integer(), any()) -> any().
xa_air_r17sf_scan_and_iv(Iv, I, N, B, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            M1 = case ((Op =:= "l.and") andalso
                (xa_list_len(As) =:= 2) andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) >= 0) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) < 67108864)) of
                true ->
                    Dn = xa_air_v_dst_name(al_car(Ds)),
                    al_put(M, Dn, al_cons(al_cons(B, al_wrap((xa_air_v_op_arg1(al_nth(1, As)) + 1))), maps:get(Dn, M, nil)));
                false -> M
            end,
            xa_air_r17sf_scan_and_iv(Iv, al_wrap((I + 1)), N, B, M1)
    end.

% local
% -spec xa_air_r17sf_scan_nn(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r17sf_scan_nn(Blks, B, Nb, Bi, PredsM, DefM, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            M0 = xa_air_r17sf_param_nn(xa_air_blk_params(Blk), M),
            M1 = xa_air_r17sf_scan_and_iv(Iv, 0, al_len(Iv), B, M0),
            case ((Tm =:= nil orelse Tm =:= []) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
                (not (xa_list_len(Tas) =:= 3)) orelse
                (not (xa_air_v_op_tag(al_nth(0, Tas)) =:= var)) orelse
                (not (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref')) orelse
                (not (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref'))) of
                true -> xa_air_r17sf_scan_nn(Blks, al_wrap((B + 1)), Nb, Bi, PredsM, DefM, M1);
                false ->
                    Cins = maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), DefM, nil),
                    Cop = case (Cins =:= nil orelse Cins =:= []) of
                        true -> "";
                        false -> al_str(xa_air_inst_op(Cins))
                    end,
                    Cas = case (Cins =:= nil orelse Cins =:= []) of
                        true -> nil;
                        false -> xa_air_inst_args(Cins)
                    end,
                    Tb = maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil),
                    Fb = maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil),
                    M2 = case ((Cop =:= "l.ult") andalso
                        (xa_list_len(Cas) =:= 2) andalso
                        al_truthy(xa_air_r17sf_sole_edge_p(B, Tb, Fb, PredsM)) andalso
                        (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Cas)))) andalso
                        (xa_air_v_op_arg1(al_nth(1, Cas)) >= 0) andalso
                        (xa_air_v_op_arg1(al_nth(1, Cas)) =< 67108864)) of
                        true -> al_put(M1, xa_air_v_op_arg1(al_nth(0, Cas)), al_cons(al_cons(Tb, xa_air_v_op_arg1(al_nth(1, Cas))), maps:get(xa_air_v_op_arg1(al_nth(0, Cas)), M1, nil)));
                        false -> M1
                    end,
                    xa_air_r17sf_scan_nn(Blks, al_wrap((B + 1)), Nb, Bi, PredsM, DefM, M2)
            end
    end.

%% Second pass over multi-predecessor join blocks `b`: if EVERY predecessor of `b` proves `x in [0, C_p)` for some
%% `l.ult x C` targeting `b`, add `(cons b max(C_p))` to `nn-m`!
% local
% -spec xa_air_r17sf_scan_nn_joins(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r17sf_scan_nn_joins(Blks, B, Nb, Bi, PredsM, DefM, Idom, M) ->
    case (B >= Nb) of
        true -> xa_air_r19_nn_bparams(Blks, Nb, Bi, PredsM, DefM, Idom, M, 3);
        false ->
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            M1 = case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (al_str(xa_air_term_op(Tm)) =:= "br") andalso
                (xa_list_len(Tas) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')) of
                true ->
                    Cins = maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), DefM, nil),
                    Cas = case ((not (Cins =:= nil orelse Cins =:= [])) andalso (al_str(xa_air_inst_op(Cins)) =:= "l.ult")) of
                        true -> xa_air_inst_args(Cins);
                        false -> nil
                    end,
                    Tb = maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil),
                    Ps = case ((not (Tb =:= nil orelse Tb =:= [])) andalso (Tb > 0)) of
                        true -> maps:get(Tb, PredsM, nil);
                        false -> nil
                    end,
                    case ((xa_list_len(Cas) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                        (is_list(Ps) andalso Ps =/= []) andalso
                        al_pairp(al_cdr(Ps))) of
                        true ->
                            Xnm = xa_air_v_op_arg1(al_nth(0, Cas)),
                            Hl = xa_air_r17sf_all_preds_lim(Ps, Tb, Xnm, Blks, Bi, DefM, M, Idom, Nb, 0),
                            case (Hl > 0) of
                                true -> al_put(M, Xnm, al_cons(al_cons(Tb, Hl), maps:get(Xnm, M, nil)));
                                false -> M
                            end;
                        false -> M
                    end;
                false -> M
            end,
            xa_air_r17sf_scan_nn_joins(Blks, al_wrap((B + 1)), Nb, Bi, PredsM, DefM, Idom, M1)
    end.

%% Return tight proven upper bound `hi <= 67108864` (with `0 <= v <= hi`) at block `cur`, or `-1` if unproven!
% -spec xa_air_r17sf_dom_ub(any(), integer(), any(), integer(), integer()) -> integer().
xa_air_r17sf_dom_ub(Bs, Cur, Idom, Nb, Best) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Best;
        false -> case (Bs =:= true) of
            true -> 67108864;
            false -> Pr = al_car(Bs),
            Tb = al_car(Pr),
            Lim = al_wrap((al_cdr(Pr) - 1)),
            Nbest = case ((Lim >= 0) andalso
                al_truthy(xa_air_r1_dom_p(Tb, Cur, Idom, Nb)) andalso
                ((Best < 0) orelse (Lim < Best))) of
                true -> Lim;
                false -> Best
            end,
            xa_air_r17sf_dom_ub(al_cdr(Bs), Cur, Idom, Nb, Nbest)
        end
    end.

%% Return proven upper bound `ub >= 0` (`0 <= v <= ub < 2^30`) at block `cur`, or `-1` if unproven.
%% Tail-recursive upper bound for `i64` `v` at `cur` via `(u << sh) + add-c`: requires `i64` width on every link and
%% enforces `<= 2^30` (`1073741824`) so `4 * idx + d` can never wrap 32-bit or 64-bit address arithmetic.
%% Strict tail-recursive worklist computing proven inclusive upper bound `0 <= v <= ub` at block `cur`,
%% walking through `l.shl`, `l.sar`/`l.shr`/`l.lshr`, `l.add` by non-negative imm, `l.select`, and non-negative imms.
%% Each work item is `(list op sh-l sh-r add-c depth)` evaluating `(((ub(op) >> sh-r) << sh-l) + add-c)`.
% local
% -spec xa_air_r17sf_ub_wl(any(), integer(), any(), any(), any(), any(), integer(), integer()) -> integer().
xa_air_r17sf_ub_wl(Wl, Cur, Vt, NnM, DefM, Idom, Nb, Acc) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Acc;
        false ->
            It = al_car(Wl),
            Op = al_nth(0, It),
            Shl = al_nth(1, It),
            Shr = al_nth(2, It),
            Addc = al_nth(3, It),
            Dp = al_nth(4, It),
            Tg = xa_air_v_op_tag(Op),
            case ((Dp =< 0) orelse (Shl > 8) orelse (Shr > 16) orelse (Addc > 1048576)) of
                true -> -1;
                false -> case ((Tg =:= 'imm-i') andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(Op))) andalso
                    (xa_air_v_op_arg1(Op) >= 0) andalso
                    (xa_air_v_op_arg1(Op) =< 67108864)) of
                    true -> U0 = (xa_air_v_op_arg1(Op) bsr (Shr band 63)),
                    Res = al_wrap((al_wrap((U0 bsl (Shl band 63))) + Addc)),
                    case (Res > 1073741824) of
                        true -> -1;
                        false ->
                            xa_air_r17sf_ub_wl(
                                al_cdr(Wl),
                                Cur,
                                Vt,
                                NnM,
                                DefM,
                                Idom,
                                Nb,
                                case (Res > Acc) of
                                    true -> Res;
                                    false -> Acc
                                end
                            )
                    end;
                    false -> case (not (Tg =:= var)) of
                        true -> -1;
                        false -> V = xa_air_v_op_arg1(Op),
                        case (not (al_str(xa_air_v_op_type(Op, Vt)) =:= "i64")) of
                            true -> -1;
                            false -> case maps:is_key(V, NnM) of
                                true -> Ub = xa_air_r17sf_dom_ub(maps:get(V, NnM, nil), Cur, Idom, Nb, -1),
                                case ((Ub < 0) orelse (Ub > 67108864)) of
                                    true -> -1;
                                    false ->
                                        Res_1 = al_wrap((al_wrap(((Ub bsr (Shr band 63)) bsl (Shl band 63))) + Addc)),
                                        case (Res_1 > 1073741824) of
                                            true -> -1;
                                            false ->
                                                xa_air_r17sf_ub_wl(
                                                    al_cdr(Wl),
                                                    Cur,
                                                    Vt,
                                                    NnM,
                                                    DefM,
                                                    Idom,
                                                    Nb,
                                                    case (Res_1 > Acc) of
                                                        true -> Res_1;
                                                        false -> Acc
                                                    end
                                                )
                                        end
                                end;
                                false -> Ins = maps:get(V, DefM, nil),
                                Iop = case (Ins =:= nil orelse Ins =:= []) of
                                    true -> "";
                                    false -> al_str(xa_air_inst_op(Ins))
                                end,
                                As = case (Ins =:= nil orelse Ins =:= []) of
                                    true -> nil;
                                    false -> xa_air_inst_args(Ins)
                                end,
                                case ((Iop =:= "l.shl") andalso
                                    (Shr =:= 0) andalso
                                    (xa_list_len(As) =:= 2) andalso
                                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                                    (xa_air_v_op_arg1(al_nth(1, As)) >= 0) andalso
                                    (xa_air_v_op_arg1(al_nth(1, As)) =< 3)) of
                                    true -> xa_air_r17sf_ub_wl(
                                        al_cons([al_nth(0, As), al_wrap((Shl + xa_air_v_op_arg1(al_nth(1, As)))), 0, Addc, al_wrap((Dp - 1))], al_cdr(Wl)),
                                        Cur,
                                        Vt,
                                        NnM,
                                        DefM,
                                        Idom,
                                        Nb,
                                        Acc
                                    );
                                    false -> case (((Iop =:= "l.sar") orelse (Iop =:= "l.shr") orelse (Iop =:= "l.lshr")) andalso
                                        (xa_list_len(As) =:= 2) andalso
                                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                                        (xa_air_v_op_arg1(al_nth(1, As)) >= 0) andalso
                                        (xa_air_v_op_arg1(al_nth(1, As)) =< 16)) of
                                        true -> xa_air_r17sf_ub_wl(
                                            al_cons([al_nth(0, As), Shl, al_wrap((Shr + xa_air_v_op_arg1(al_nth(1, As)))), Addc, al_wrap((Dp - 1))], al_cdr(Wl)),
                                            Cur,
                                            Vt,
                                            NnM,
                                            DefM,
                                            Idom,
                                            Nb,
                                            Acc
                                        );
                                        false -> case ((Iop =:= "l.select") andalso (xa_list_len(As) =:= 3)) of
                                            true -> xa_air_r17sf_ub_wl(
                                                [[al_nth(1, As), Shl, Shr, Addc, al_wrap((Dp - 1))] | al_cons([al_nth(2, As), Shl, Shr, Addc, al_wrap((Dp - 1))], al_cdr(Wl))],
                                                Cur,
                                                Vt,
                                                NnM,
                                                DefM,
                                                Idom,
                                                Nb,
                                                Acc
                                            );
                                            false -> case ((Iop =:= "l.add") andalso
                                                (Shr =:= 0) andalso
                                                (xa_list_len(As) =:= 2) andalso
                                                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                                                (xa_air_v_op_arg1(al_nth(1, As)) >= 0) andalso
                                                (xa_air_v_op_arg1(al_nth(1, As)) =< 1024)) of
                                                true -> xa_air_r17sf_ub_wl(
                                                    al_cons([
                                                        al_nth(0, As),
                                                        Shl,
                                                        0,
                                                        al_wrap((Addc + al_wrap((xa_air_v_op_arg1(al_nth(1, As)) bsl (Shl band 63))))),
                                                        al_wrap((Dp - 1))
                                                    ], al_cdr(Wl)),
                                                    Cur,
                                                    Vt,
                                                    NnM,
                                                    DefM,
                                                    Idom,
                                                    Nb,
                                                    Acc
                                                );
                                                false -> -1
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

% local
% -spec xa_air_r17sf_ub_at(string(), integer(), any(), any(), any(), any(), integer(), integer(), integer(), integer()) -> integer().
xa_air_r17sf_ub_at(V, Cur, Vt, NnM, DefM, Idom, Nb, Depth, Sh, AddC) ->
    xa_air_r17sf_ub_wl([[[var, V], Sh, 0, AddC, Depth]], Cur, Vt, NnM, DefM, Idom, Nb, -1).

% local
% -spec xa_air_r17sf_nn_at_p(string(), integer(), any(), any(), any(), any(), integer(), integer()) -> boolean().
xa_air_r17sf_nn_at_p(V, Cur, Vt, NnM, DefM, Idom, Nb, Depth) ->
    (xa_air_r17sf_ub_at(V, Cur, Vt, NnM, DefM, Idom, Nb, Depth, 0, 0) >= 0).

%% Kill `ents` (`(list base idx d val)`) on a constant-offset `(l.store T base o _)` ONLY if it may overlap!
%% Contract (matches `xa_air_lower_tvec.aln:383`, `xa_air_verify.aln:943`, `xa_air_opt_r3.aln:1406`): in Alien AIR-L,
%% `l.store`/`l.storex` are non-volatile, non-trapping raw stores onto already-verified RW GC-heap objects (frozen/readonly
%% checks run via header bit tests or `call.rt` BEFORE lowering to `l.store`/`l.storex`, and `imm-data` is statically rejected).
% local
% -spec xa_air_r17sf_kill_st(any(), string(), integer(), integer(), integer(), any(), any(), any(), any(), list(), integer(), any()) -> any().
xa_air_r17sf_kill_st(Ents, Bstr, O, Sz, Cur, Vt, NnM, DefM, Idom, Blks, Nb, Acc) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(Ents),
            Eb = al_nth(0, E),
            Ei = al_nth(1, E),
            Ed = al_nth(2, E),
            Disj = case (Eb =:= Bstr) of
                true ->
                    case (Ei =:= nil orelse Ei =:= []) of
                        true ->
                            case (O >= 0) of
                                true ->
                                    case (Ed >= 0) of
                                        true ->
                                            case (O =< Ed) of
                                                true -> (al_wrap((Ed - O)) >= Sz);
                                                false -> (al_wrap((O - Ed)) >= 4)
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false ->
                            case case (O >= 0) of
                                true ->
                                    case (O =< Ed) of
                                        true ->
                                            case (al_wrap((Ed - O)) >= Sz) of
                                                true ->
                                                    xa_air_r17sf_nn_at_p(Ei, Cur, Vt, NnM, DefM, Idom, Nb, 4);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case (Sz =:= 4) of
                                        true ->
                                            xa_air_r17sp_stride_disj_p(Ei, Ed, O, DefM, Blks, Nb);
                                        false -> nil
                                    end
                            end
                    end;
                false -> nil
            end,
            xa_air_r17sf_kill_st(
                al_cdr(Ents),
                Bstr,
                O,
                Sz,
                Cur,
                Vt,
                NnM,
                DefM,
                Idom,
                Blks,
                Nb,
                case al_truthy(Disj) of
                    true -> al_cons(E, Acc);
                    false -> Acc
                end
            )
    end.

% local
% -spec xa_air_r17sf_find(any(), string(), any(), integer()) -> any().
xa_air_r17sf_find(Ents, Base, Idx, D) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> nil;
        false -> case ((al_nth(0, al_car(Ents)) =:= Base) andalso
            (al_nth(1, al_car(Ents)) =:= Idx) andalso
            (al_nth(2, al_car(Ents)) =:= D)) of
            true -> al_car(Ents);
            false -> xa_air_r17sf_find(al_cdr(Ents), Base, Idx, D)
        end
    end.

%% Keep `(base, idx, d)` entries disjoint from `(l.storex i32 base2 idx2 4 d2 _)`:
%% identical `base` & `idx` with `|d2 - d| >= 4` (overflow-safe ordered subtraction on non-negative fixnums!) cannot overlap.
% local
% -spec xa_air_r17sf_kill_stx(any(), string(), string(), integer(), integer(), any(), any(), any(), any(), list(), integer(), any()) -> any().
xa_air_r17sf_kill_stx(Ents, Bstr, Istr, D2, Cur, Vt, NnM, DefM, Idom, Blks, Nb, Acc) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(Ents),
            Eb = al_nth(0, E),
            Ei = al_nth(1, E),
            Ed = al_nth(2, E),
            Disj = case (Eb =:= Bstr) of
                true ->
                    case (Ei =:= nil orelse Ei =:= []) of
                        true ->
                            case case (Ed >= 0) of
                                true ->
                                    case (Ed =< D2) of
                                        true ->
                                            case (al_wrap((D2 - Ed)) >= 4) of
                                                true ->
                                                    xa_air_r17sf_nn_at_p(Istr, Cur, Vt, NnM, DefM, Idom, Nb, 4);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_air_r17sp_stride_disj_p(Istr, D2, Ed, DefM, Blks, Nb)
                            end;
                        false ->
                            case (Ei =:= Istr) of
                                true ->
                                    case (D2 >= 0) of
                                        true ->
                                            case (Ed >= 0) of
                                                true ->
                                                    case (D2 =< Ed) of
                                                        true -> (al_wrap((Ed - D2)) >= 4);
                                                        false -> (al_wrap((D2 - Ed)) >= 4)
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end;
                false -> nil
            end,
            xa_air_r17sf_kill_stx(
                al_cdr(Ents),
                Bstr,
                Istr,
                D2,
                Cur,
                Vt,
                NnM,
                DefM,
                Idom,
                Blks,
                Nb,
                case al_truthy(Disj) of
                    true -> al_cons(E, Acc);
                    false -> Acc
                end
            )
    end.

% local
% -spec xa_air_r17sf_fwd_iv(list(), integer(), integer(), integer(), any(), any(), any(), any(), list(), integer(), any(), any(), any(), any()) -> any().
xa_air_r17sf_fwd_iv(Iv, I, N, Cur, Vt, NnM, DefM, Idom, Blks, Nb, Ents, SubM, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Iv
                end,
                SubM,
                Chg,
                Ents
            ];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case ((Op =:= "l.loadx") andalso
                (xa_list_len(As) =:= 5) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                ((xa_air_v_op_tag(al_nth(2, As)) =:= var) orelse
                    ((xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(2, As)))) andalso
                        (xa_air_v_op_arg1(al_nth(2, As)) >= 0) andalso
                        (xa_air_v_op_arg1(al_nth(2, As)) =< 16777216))) andalso
                (xa_air_v_op_tag(al_nth(3, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(3, As)) =:= 4) andalso
                (xa_air_v_op_tag(al_nth(4, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(4, As)))) andalso
                (xa_air_v_op_arg1(al_nth(4, As)) >= 0) andalso
                al_pairp(xa_air_inst_dsts(Ins)) andalso
                al_null(al_cdr(xa_air_inst_dsts(Ins)))) of
                true -> Base = xa_air_v_op_arg1(al_nth(1, As)),
                IsC = (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i'),
                Idx = case al_truthy(IsC) of
                    true -> nil;
                    false -> xa_air_v_op_arg1(al_nth(2, As))
                end,
                D = case al_truthy(IsC) of
                    true -> al_wrap((xa_air_v_op_arg1(al_nth(4, As)) + al_wrap((4 * xa_air_v_op_arg1(al_nth(2, As))))));
                    false -> xa_air_v_op_arg1(al_nth(4, As))
                end,
                Dnm = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
                Hit = xa_air_r17sf_find(Ents, Base, Idx, D),
                case (not (Hit =:= nil orelse Hit =:= [])) of
                    true ->
                        xa_air_r17sf_fwd_iv(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            Cur,
                            Vt,
                            NnM,
                            DefM,
                            Idom,
                            Blks,
                            Nb,
                            Ents,
                            al_put(SubM, Dnm, al_nth(3, Hit)),
                            Acc,
                            true
                        );
                    false ->
                        Nins = case al_truthy(IsC) of
                            true ->
                                xa_air_mk_inst(
                                    xa_air_inst_dsts(Ins),
                                    "l.load",
                                    [['imm-type', "i32"], al_nth(1, As), ['imm-i', D]],
                                    nil,
                                    xa_air_inst_src(Ins),
                                    nil
                                );
                            false -> Ins
                        end,
                        xa_air_r17sf_fwd_iv(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            Cur,
                            Vt,
                            NnM,
                            DefM,
                            Idom,
                            Blks,
                            Nb,
                            al_cons([Base, Idx, D, [var, Dnm]], Ents),
                            SubM,
                            al_cons(Nins, Acc),
                            case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IsC end
                        )
                end;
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
                    (xa_air_v_op_arg1(al_nth(4, As)) >= 0) andalso
                    (xa_air_v_op_tag(al_nth(5, As)) =:= var) andalso
                    (al_str(xa_air_v_op_type(al_nth(5, As), Vt)) =:= "i32")) of
                    true -> Base_1 = xa_air_v_op_arg1(al_nth(1, As)),
                    Idx_1 = xa_air_v_op_arg1(al_nth(2, As)),
                    D_1 = xa_air_v_op_arg1(al_nth(4, As)),
                    Vop = al_nth(5, As),
                    Hit_1 = xa_air_r17sf_find(Ents, Base_1, Idx_1, D_1),
                    case ((not (Hit_1 =:= nil orelse Hit_1 =:= [])) andalso (al_nth(3, Hit_1) =:= Vop)) of
                        true ->
                            xa_air_r17sf_fwd_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                Cur,
                                Vt,
                                NnM,
                                DefM,
                                Idom,
                                Blks,
                                Nb,
                                Ents,
                                SubM,
                                Acc,
                                true
                            );
                        false ->
                            xa_air_r17sf_fwd_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                Cur,
                                Vt,
                                NnM,
                                DefM,
                                Idom,
                                Blks,
                                Nb,
                                al_cons([Base_1, Idx_1, D_1, Vop], xa_air_r17sf_kill_stx(Ents, Base_1, Idx_1, D_1, Cur, Vt, NnM, DefM, Idom, Blks, Nb, nil)),
                                SubM,
                                al_cons(Ins, Acc),
                                Chg
                            )
                    end;
                    false -> case ((Op =:= "l.store") andalso
                        (xa_list_len(As) =:= 4) andalso
                        al_null(xa_air_inst_attrs(Ins)) andalso
                        al_null(xa_air_inst_facts(Ins)) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(2, As))))) of
                        true -> Sz = xa_air_r2m_ty_sz(xa_air_v_op_arg1(al_nth(0, As))),
                        Bstr = xa_air_v_op_arg1(al_nth(1, As)),
                        Off = xa_air_v_op_arg1(al_nth(2, As)),
                        E1 = case (Sz > 0) of
                            true -> xa_air_r17sf_kill_st(Ents, Bstr, Off, Sz, Cur, Vt, NnM, DefM, Idom, Blks, Nb, nil);
                            false -> nil
                        end,
                        E2 = case ((al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                            (Off >= 0) andalso
                            (xa_air_v_op_tag(al_nth(3, As)) =:= var) andalso
                            (al_str(xa_air_v_op_type(al_nth(3, As), Vt)) =:= "i32")) of
                            true -> al_cons([Bstr, nil, Off, al_nth(3, As)], E1);
                            false -> E1
                        end,
                        xa_air_r17sf_fwd_iv(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            Cur,
                            Vt,
                            NnM,
                            DefM,
                            Idom,
                            Blks,
                            Nb,
                            E2,
                            SubM,
                            al_cons(Ins, Acc),
                            Chg
                        );
                        false -> case ((Op =:= "l.load") orelse
                            (Op =:= "l.val.bits") orelse
                            (Op =:= "l.fix.word") orelse
                            (Op =:= "l.bitcast") orelse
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
                            (Op =:= "l.select") orelse
                            (Op =:= "h.const")) of
                            true -> xa_air_r17sf_fwd_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                Cur,
                                Vt,
                                NnM,
                                DefM,
                                Idom,
                                Blks,
                                Nb,
                                Ents,
                                SubM,
                                al_cons(Ins, Acc),
                                Chg
                            );
                            false -> xa_air_r17sf_fwd_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                Cur,
                                Vt,
                                NnM,
                                DefM,
                                Idom,
                                Blks,
                                Nb,
                                nil,
                                SubM,
                                al_cons(Ins, Acc),
                                Chg
                            )
                        end
                    end
                end
            end
    end.

%% Intersect `ents` lists across all predecessors of `b`: keep `(base, idx, d, val)` iff every pred is in `out-m`
%% and carries that exact `(base, idx, d, val)` tuple!
% local
% -spec xa_air_r17sf_in_ents(any(), any()) -> boolean().
xa_air_r17sf_in_ents(E, Ents) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> nil;
        false -> case (al_car(Ents) =:= E) of
            true -> true;
            false -> xa_air_r17sf_in_ents(E, al_cdr(Ents))
        end
    end.

% local
xa_air_r17sf_inter2(E1, E2, Acc) ->
    case (E1 =:= nil orelse E1 =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_r17sf_inter2(
                al_cdr(E1),
                E2,
                case al_truthy(xa_air_r17sf_in_ents(al_car(E1), E2)) of
                    true -> al_cons(al_car(E1), Acc);
                    false -> Acc
                end
            )
    end.

% local
% -spec xa_air_r17sf_merge_preds(any(), list(), string(), any(), any(), any()) -> any().
xa_air_r17sf_merge_preds(Ps, Blks, Bnm, Bps, OutM, Cur) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Cur;
        false -> case (not maps:is_key(al_car(Ps), OutM)) of
            true -> nil;
            false -> Pe = xa_air_r17sf_pred_ents(al_car(Ps), Blks, Bnm, Bps, OutM),
            case (Pe =:= nil orelse Pe =:= []) of
                true -> nil;
                false -> xa_air_r17sf_merge_preds(al_cdr(Ps), Blks, Bnm, Bps, OutM, xa_air_r17sf_inter2(Cur, Pe, nil))
            end
        end
    end.

%% Extend R17-2 `l.storex`/`l.loadx` forwarding across RPO dominator/join paths (exact phi-translated pred intersection).
% local
% -spec xa_air_r17sf_blks_rpo(any(), list(), any(), any(), any(), any(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_r17sf_blks_rpo(Rpo, Blks, PredsM, Vt, NnM, DefM, Idom, Nb, OutM, SubM, Edits, Chg) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [xa_air_r2_apply_edits(Blks, 0, Nb, Edits, nil), SubM, Chg];
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            Bnm = al_str(xa_air_blk_name(Blk)),
            Bps = xa_air_blk_params(Blk),
            Ps = maps:get(B, PredsM, nil),
            InEnts = case ((B > 0) andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) andalso
                (is_list(Ps) andalso Ps =/= []) andalso
                maps:is_key(al_car(Ps), OutM)) of
                true ->
                    E0 = xa_air_r17sf_pred_ents(al_car(Ps), Blks, Bnm, Bps, OutM),
                    case al_null(al_cdr(Ps)) of
                        true -> E0;
                        false -> xa_air_r17sf_merge_preds(al_cdr(Ps), Blks, Bnm, Bps, OutM, E0)
                    end;
                false -> nil
            end,
            R = xa_air_r17sf_fwd_iv(Iv, 0, al_len(Iv), B, Vt, NnM, DefM, Idom, Blks, Nb, InEnts, #{}, nil, nil),
            Bchg = al_nth(2, R),
            Edits1 = case al_truthy(Bchg) of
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
            Sm1 = case (al_len(al_nth(1, R)) =:= 0) of
                true -> SubM;
                false -> xa_air_r2m_merge_map(maps:keys(al_nth(1, R)), al_nth(1, R), SubM)
            end,
            xa_air_r17sf_blks_rpo(
                al_cdr(Rpo),
                Blks,
                PredsM,
                Vt,
                NnM,
                DefM,
                Idom,
                Nb,
                al_put(OutM, B, al_nth(3, R)),
                Sm1,
                Edits1,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Bchg end
            )
    end.

xa_air_opt_r17_storex_fwd_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            Vt = xa_air_fn_valtbl(Fn),
            Bi = xa_air_fn_blkidx(Fn),
            Pri = xa_air_opt_blks_pri(Blks, Bi),
            PredsM = al_nth(0, Pri),
            Rpo = al_nth(1, Pri),
            Idom = al_nth(2, Pri),
            case (not (xa_list_len(Rpo) =:= Nb)) of
                true -> Fn;
                false ->
                    DefM = al_nth(0, xa_air_r1_scan_blks(Blks, 0, Nb, #{}, #{}, #{}, #{})),
                    Nn0 = xa_air_r17sf_scan_nn(
                        Blks,
                        0,
                        Nb,
                        Bi,
                        PredsM,
                        DefM,
                        xa_air_r17sf_param_nn(xa_air_fn_params(Fn), #{})
                    ),
                    NnM = xa_air_r17sf_scan_nn_joins(Blks, 0, Nb, Bi, PredsM, DefM, Idom, Nn0),
                    R = xa_air_r17sf_blks_rpo(Rpo, Blks, PredsM, Vt, NnM, DefM, Idom, Nb, #{}, #{}, #{}, nil),
                    case (not al_truthy(al_nth(2, R))) of
                        true -> Fn;
                        false ->
                            Sm0 = al_nth(1, R),
                            N0 = al_len(Sm0),
                            Sm = case (N0 =:= 0) of
                                true -> Sm0;
                                false -> xa_air_r2m_flatten(maps:keys(Sm0), Sm0, al_wrap((N0 + 2)), #{})
                            end,
                            case ((Sm =:= nil orelse Sm =:= []) orelse
                                ((al_len(Sm) > 0) andalso (not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, Sm))))) of
                                true -> Fn;
                                false ->
                                    B2 = case (al_len(Sm) =:= 0) of
                                        true -> al_nth(0, R);
                                        false -> xa_air_opt_apply_subst_blks(al_nth(0, R), 0, Nb, Sm, nil)
                                    end,
                                    xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, B2))
                            end
                    end
            end
    end.

%% True when `fn` param `nm` is an `i32-vec` with `(len-is L)` proving `[off, off + 4)` strictly inside `[11, 11+4*L)`.
% local
% -spec xa_air_r17sp_param_len(any(), string()) -> integer().
xa_air_r17sp_param_len(Ps, Nm) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> -1;
        false ->
            P = al_car(Ps),
            case (not (xa_air_v_param_name(P) =:= Nm)) of
                true -> xa_air_r17sp_param_len(al_cdr(Ps), Nm);
                false -> case (xa_list_len(P) < 3) of
                    true -> -1;
                    false -> xa_air_r17sp_facts_i32len(al_nth(2, P), nil, -1)
                end
            end
    end.

% local
% -spec xa_air_r17sp_facts_i32len(any(), any(), integer()) -> integer().
xa_air_r17sp_facts_i32len(Fs, KindOk, Ln) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true ->
            case al_truthy(KindOk) of
                true -> Ln;
                false -> -1
            end;
        false ->
            F = al_car(Fs),
            case ((is_list(F) andalso F =/= []) andalso
                (al_str(al_car(F)) =:= "kind") andalso
                (xa_list_len(F) =:= 2) andalso
                (al_str(al_nth(1, F)) =:= "i32-vec")) of
                true -> xa_air_r17sp_facts_i32len(al_cdr(Fs), true, Ln);
                false -> case ((is_list(F) andalso F =/= []) andalso
                    (al_str(al_car(F)) =:= "len-is") andalso
                    (xa_list_len(F) =:= 2) andalso
                    al_truthy(xa_air_s3_fixnum_p(al_nth(1, F))) andalso
                    (al_nth(1, F) > 0)) of
                    true -> xa_air_r17sp_facts_i32len(al_cdr(Fs), KindOk, al_nth(1, F));
                    false -> xa_air_r17sp_facts_i32len(al_cdr(Fs), KindOk, Ln)
                end
            end
    end.

%% Return proven `i32-vec` length of `base` if `base` is an `i32-vec` fn-param, block-param (at a block dominating
%% `hbid`), or inst with `(len-is L)` / `call.rt rt_b_i32_vec_make` strictly dominating `hbid` (`db != hbid`)!
% local
% -spec xa_air_r17sp_var_len(any(), list(), string(), integer(), any(), any(), any(), integer()) -> integer().
xa_air_r17sp_var_len(Fn, Blks, Base, Hbid, Vt, DefM, Idom, Nb) ->
    Pl = xa_air_r17sp_param_len(xa_air_fn_params(Fn), Base),
    case (Pl > 0) of
        true -> Pl;
        false ->
            Ve = maps:get(Base, Vt, nil),
            Db = case (Ve =:= nil orelse Ve =:= []) of
                true -> -1;
                false -> al_nth(3, Ve)
            end,
            case ((not is_number(Db)) orelse
                (Db < 0) orelse
                (not al_truthy(xa_air_r1_dom_p(Db, Hbid, Idom, Nb)))) of
                true -> -1;
                false ->
                    Bpl = xa_air_r17sp_param_len(xa_air_blk_params(al_at(Blks, Db)), Base),
                    case (Bpl > 0) of
                        true -> Bpl;
                        false -> case (Db =:= Hbid) of
                            true -> -1;
                            false -> Ins = maps:get(Base, DefM, nil),
                            case (Ins =:= nil orelse Ins =:= []) of
                                true -> -1;
                                false ->
                                    Fl = xa_air_r17sp_facts_i32len(xa_air_inst_facts(Ins), nil, -1),
                                    case (Fl > 0) of
                                        true -> Fl;
                                        false ->
                                            Op = al_str(xa_air_inst_op(Ins)),
                                            As = xa_air_inst_args(Ins),
                                            case ((Op =:= "call.rt") andalso
                                                (xa_list_len(As) >= 2) andalso
                                                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-sym') andalso
                                                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "rt_b_i32_vec_make") andalso
                                                (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                                                true ->
                                                    Ci = maps:get(xa_air_v_op_arg1(al_nth(1, As)), DefM, nil),
                                                    Cop = case (Ci =:= nil orelse Ci =:= []) of
                                                        true -> "";
                                                        false -> al_str(xa_air_inst_op(Ci))
                                                    end,
                                                    Cas = case (Ci =:= nil orelse Ci =:= []) of
                                                        true -> nil;
                                                        false -> xa_air_inst_args(Ci)
                                                    end,
                                                    case ((Cop =:= "h.const") andalso
                                                        (xa_list_len(Cas) =:= 1) andalso
                                                        (xa_air_v_op_tag(al_car(Cas)) =:= 'imm-i') andalso
                                                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_car(Cas)))) andalso
                                                        (xa_air_v_op_arg1(al_car(Cas)) > 0) andalso
                                                        ((xa_air_v_op_arg1(al_car(Cas)) band 7) =:= 0)) of
                                                        true -> (xa_air_v_op_arg1(al_car(Cas)) bsr 3);
                                                        false -> -1
                                                    end;
                                                false -> -1
                                            end
                                    end
                            end
                        end
                    end
            end
    end.

%% Overflow-safe byte-end (`11 + 4 * ln`) for `0 < ln <= 2^28` (`268435456`, so `end-b <= 2^30 + 11 << FIXNUM_MAX`).
% local
% -spec xa_air_r17sp_end_b(integer()) -> integer().
xa_air_r17sp_end_b(Ln) ->
    case ((Ln > 0) andalso (Ln =< 268435456)) of
        true -> al_wrap((11 + al_wrap((4 * Ln))));
        false -> -1
    end.

%% Overflow-safe ordered-subtraction range check: `[o, o + sz) subset [11, end-b)`.
% local
% -spec xa_air_r17sp_range_ok_p(integer(), integer(), integer()) -> boolean().
xa_air_r17sp_range_ok_p(O, Sz, EndB) ->
    ((EndB >= 15) andalso
        (Sz >= 1) andalso
        (O >= 11) andalso
        (O =< EndB) andalso
        (al_wrap((EndB - O)) >= Sz)).

% local
% -spec xa_air_r17sp_inbounds_at_p(any(), list(), string(), integer(), integer(), any(), any(), any(), integer()) -> boolean().
xa_air_r17sp_inbounds_at_p(Fn, Blks, Base, Off, Hbid, Vt, DefM, Idom, Nb) ->
    xa_air_r17sp_range_ok_p(
        Off,
        4,
        xa_air_r17sp_end_b(xa_air_r17sp_var_len(Fn, Blks, Base, Hbid, Vt, DefM, Idom, Nb))
    ).

%% Pure non-memory allowlist for `F` blocks (forbids calls, allocs, barriers, unknown side effects).
% -spec xa_air_r17sp_pure_op_p(string()) -> boolean().
xa_air_r17sp_pure_op_p(Op) ->
    ((Op =:= "l.val.bits") orelse
        (Op =:= "l.fix.word") orelse
        (Op =:= "l.bitcast") orelse
        (Op =:= "h.const") orelse
        (Op =:= "l.add") orelse
        (Op =:= "l.sub") orelse
        (Op =:= "l.mul") orelse
        (Op =:= "l.sar") orelse
        (Op =:= "l.shl") orelse
        (Op =:= "l.shr") orelse
        (Op =:= "l.lshr") orelse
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
        (Op =:= "l.fadd") orelse
        (Op =:= "l.fsub") orelse
        (Op =:= "l.fmul") orelse
        (Op =:= "l.fdiv") orelse
        (Op =:= "l.fsqrt") orelse
        (Op =:= "l.feq") orelse
        (Op =:= "l.flt") orelse
        (Op =:= "l.fle") orelse
        (Op =:= "l.fgt") orelse
        (Op =:= "l.fge") orelse
        (Op =:= "l.i2f") orelse
        (Op =:= "l.f2i") orelse
        (Op =:= "l.fneg") orelse
        (Op =:= "l.fabs")).

%% True when SSA var `v` is proven a multiple of `1 << k` (`1 <= k <= 4`): either directly `(l.shl _ (i k))`,
%% or a block param whose every incoming edge passes `(l.shl _ (i k))` or itself!
% local
% -spec xa_air_r17sp_shl_k(string(), any(), list(), integer()) -> integer().
xa_air_r17sp_shl_k(V, DefM, Blks, Nb) ->
    Ins = maps:get(V, DefM, nil),
    Op = case (Ins =:= nil orelse Ins =:= []) of
        true -> "";
        false -> al_str(xa_air_inst_op(Ins))
    end,
    As = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ins)
    end,
    case ((Op =:= "l.shl") andalso
        (xa_list_len(As) =:= 2) andalso
        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
        (xa_air_v_op_arg1(al_nth(1, As)) >= 1) andalso
        (xa_air_v_op_arg1(al_nth(1, As)) =< 4)) of
        true -> xa_air_v_op_arg1(al_nth(1, As));
        false -> xa_air_r17sp_param_shl_k(Blks, 0, Nb, V, DefM)
    end.

% -spec xa_air_r17sp_find_pidx(any(), string(), integer()) -> integer().
xa_air_r17sp_find_pidx(Ps, V, K) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> -1;
        false -> case (xa_air_v_param_name(al_car(Ps)) =:= V) of
            true -> K;
            false -> xa_air_r17sp_find_pidx(al_cdr(Ps), V, al_wrap((K + 1)))
        end
    end.

% local
% -spec xa_air_r17sp_edge_shl(any(), string(), integer(), string(), any(), integer()) -> integer().
xa_air_r17sp_edge_shl(Ops, Bnm, Pidx, V, DefM, K) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> K;
        false ->
            A = al_car(Ops),
            case ((xa_air_v_op_tag(A) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(A)) =:= Bnm)) of
                true -> Ea = xa_air_v_op_arg2(A),
                case (Pidx >= xa_list_len(Ea)) of
                    true -> -1;
                    false ->
                        Ev = al_nth(Pidx, Ea),
                        case (not (xa_air_v_op_tag(Ev) =:= var)) of
                            true -> -1;
                            false -> case (xa_air_v_op_arg1(Ev) =:= V) of
                                true -> xa_air_r17sp_edge_shl(al_cdr(Ops), Bnm, Pidx, V, DefM, K);
                                false -> Ins = maps:get(xa_air_v_op_arg1(Ev), DefM, nil),
                                Op = case (Ins =:= nil orelse Ins =:= []) of
                                    true -> "";
                                    false -> al_str(xa_air_inst_op(Ins))
                                end,
                                As = case (Ins =:= nil orelse Ins =:= []) of
                                    true -> nil;
                                    false -> xa_air_inst_args(Ins)
                                end,
                                case ((Op =:= "l.shl") andalso
                                    (xa_list_len(As) =:= 2) andalso
                                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                                    (xa_air_v_op_arg1(al_nth(1, As)) >= 1) andalso
                                    (xa_air_v_op_arg1(al_nth(1, As)) =< 4) andalso
                                    ((K =:= 0) orelse (K =:= xa_air_v_op_arg1(al_nth(1, As))))) of
                                    true -> xa_air_r17sp_edge_shl(al_cdr(Ops), Bnm, Pidx, V, DefM, xa_air_v_op_arg1(al_nth(1, As)));
                                    false -> -1
                                end
                            end
                        end
                end;
                false -> case (xa_air_v_op_tag(A) =:= 'sw-arm') of
                    true -> xa_air_r17sp_edge_shl(al_cons(al_nth(2, A), al_cdr(Ops)), Bnm, Pidx, V, DefM, K);
                    false -> xa_air_r17sp_edge_shl(al_cdr(Ops), Bnm, Pidx, V, DefM, K)
                end
            end
    end.

% local
% -spec xa_air_r17sp_all_edges_shl(list(), integer(), integer(), string(), integer(), string(), any(), integer()) -> integer().
xa_air_r17sp_all_edges_shl(Blks, B, Nb, Bnm, Pidx, V, DefM, K) ->
    case (B >= Nb) of
        true -> K;
        false ->
            Tm = xa_air_blk_term(al_at(Blks, B)),
            K1 = case (Tm =:= nil orelse Tm =:= []) of
                true -> K;
                false -> xa_air_r17sp_edge_shl(xa_air_term_args(Tm), Bnm, Pidx, V, DefM, K)
            end,
            case (K1 < 0) of
                true -> -1;
                false -> xa_air_r17sp_all_edges_shl(Blks, al_wrap((B + 1)), Nb, Bnm, Pidx, V, DefM, K1)
            end
    end.

% local
% -spec xa_air_r17sp_param_shl_k(list(), integer(), integer(), string(), any()) -> integer().
xa_air_r17sp_param_shl_k(Blks, B, Nb, V, DefM) ->
    case (B >= Nb) of
        true -> 0;
        false ->
            Blk = al_at(Blks, B),
            Pidx = xa_air_r17sp_find_pidx(xa_air_blk_params(Blk), V, 0),
            case (Pidx < 0) of
                true -> xa_air_r17sp_param_shl_k(Blks, al_wrap((B + 1)), Nb, V, DefM);
                false -> case (B =:= 0) of
                    true -> 0;
                    false -> K = xa_air_r17sp_all_edges_shl(Blks, 0, Nb, al_str(xa_air_blk_name(Blk)), Pidx, V, DefM, 0),
                    case (K > 0) of
                        true -> K;
                        false -> 0
                    end
                end
            end
    end.

%% Check if `idx` has a power-of-2 byte stride `4 << k` (`1 <= k <= 4`) proving `[xoff+4*idx, +4)` cannot overlap `[off, +4)`.
% -spec xa_air_r17sp_stride_disj_p(string(), integer(), integer(), any(), list(), integer()) -> boolean().
xa_air_r17sp_stride_disj_p(Idx, Xoff, Off, DefM, Blks, Nb) ->
    K = xa_air_r17sp_shl_k(Idx, DefM, Blks, Nb),
    case (K >= 1) of
        true ->
            case (K =< 4) of
                true ->
                    begin
                        S = al_wrap((4 bsl (K band 63))),
                        R = (al_wrap((Xoff - Off)) band al_wrap((S - 1))),
                        ((R >= 4) andalso (R =< al_wrap((S - 4))))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Check if `idx` is a counted inner-loop IV (`b > 0`, sole-edge guarded `gb`, `>= 1` `(i 0)` init edge, and every
%% `(l.add pnm st)` backedge dominated by `gb`) proving `0 <= idx <= max_iv < lim` with zero wraparound!
% local
% -spec xa_air_r17sp_iv_hi_map(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r17sp_iv_hi_map(Blks, B, Nb, Bi, PredsM, DefM, Idom, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blks, B),
            Ps = xa_air_blk_params(Blk),
            Tm = xa_air_blk_term(Blk),
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            case ((B =:= 0) orelse
                (Ps =:= nil orelse Ps =:= []) orelse
                (Tm =:= nil orelse Tm =:= []) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
                (not (xa_list_len(Tas) =:= 3)) orelse
                (not (xa_air_v_op_tag(al_nth(0, Tas)) =:= var)) orelse
                (not (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref')) orelse
                (not (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref'))) of
                true -> xa_air_r17sp_iv_hi_map(Blks, al_wrap((B + 1)), Nb, Bi, PredsM, DefM, Idom, M);
                false ->
                    P0 = al_car(Ps),
                    Pnm = xa_air_v_param_name(P0),
                    Cins = maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), DefM, nil),
                    Cop = case (Cins =:= nil orelse Cins =:= []) of
                        true -> "";
                        false -> al_str(xa_air_inst_op(Cins))
                    end,
                    Cas = case (Cins =:= nil orelse Cins =:= []) of
                        true -> nil;
                        false -> xa_air_inst_args(Cins)
                    end,
                    Tb = maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil),
                    Fb = maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil),
                    IsGe = case (Cop =:= "l.ge") of true -> xa_air_r17sf_sole_edge_p(B, Fb, Tb, PredsM); false -> nil end,
                    IsLt = case (Cop =:= "l.lt") of true -> xa_air_r17sf_sole_edge_p(B, Tb, Fb, PredsM); false -> nil end,
                    Gb = case al_truthy(IsGe) of
                        true -> Fb;
                        false -> case al_truthy(IsLt) of
                            true -> Tb;
                            false -> -1
                        end
                    end,
                    M1 = case ((al_truthy(IsGe) orelse al_truthy(IsLt)) andalso
                        (xa_list_len(Cas) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, Cas)) =:= Pnm) andalso
                        (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Cas)))) andalso
                        (xa_air_v_op_arg1(al_nth(1, Cas)) > 0) andalso
                        (xa_air_v_op_arg1(al_nth(1, Cas)) =< 1048576)) of
                        true ->
                            Sr = xa_air_r17sp_param_step(Blks, 0, Nb, al_str(xa_air_blk_name(Blk)), Pnm, Gb, DefM, Idom, 0, nil),
                            case ((al_car(Sr) > 0) andalso al_truthy(al_cdr(Sr))) of
                                true ->
                                    Mx = al_wrap((al_car(Sr) * al_div(al_wrap((xa_air_v_op_arg1(al_nth(1, Cas)) - 1)), al_car(Sr)))),
                                    al_put(M, Pnm, al_cons(Gb, Mx));
                                false -> M
                            end;
                        false -> M
                    end,
                    xa_air_r17sp_iv_hi_map(Blks, al_wrap((B + 1)), Nb, Bi, PredsM, DefM, Idom, M1)
            end
    end.

%% Verify every incoming edge to param 0 of `hnm` passes either `(i 0)` or `(l.add pnm (i st))` from a block `src`
%% dominated by the `< lim` target `gb` (preventing unguarded increment wraparound!), returning `(cons st has-init0)`.
% local
% -spec xa_air_r17sp_edge_step(any(), integer(), string(), string(), integer(), any(), any(), integer(), integer(), any()) -> any().
xa_air_r17sp_edge_step(Ops, Src, Hnm, Pnm, Gb, DefM, Idom, Nb, St, Hi0) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> al_cons(St, Hi0);
        false ->
            A = al_car(Ops),
            case ((xa_air_v_op_tag(A) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(A)) =:= Hnm)) of
                true -> Ea = xa_air_v_op_arg2(A),
                case (Ea =:= nil orelse Ea =:= []) of
                    true -> [-1];
                    false ->
                        V0 = al_car(Ea),
                        Tg = xa_air_v_op_tag(V0),
                        case ((Tg =:= 'imm-i') andalso (xa_air_v_op_arg1(V0) =:= 0)) of
                            true -> xa_air_r17sp_edge_step(al_cdr(Ops), Src, Hnm, Pnm, Gb, DefM, Idom, Nb, St, true);
                            false -> case ((Tg =:= var) andalso al_truthy(xa_air_r1_dom_p(Gb, Src, Idom, Nb))) of
                                true -> Ins = maps:get(xa_air_v_op_arg1(V0), DefM, nil),
                                Op = case (Ins =:= nil orelse Ins =:= []) of
                                    true -> "";
                                    false -> al_str(xa_air_inst_op(Ins))
                                end,
                                As = case (Ins =:= nil orelse Ins =:= []) of
                                    true -> nil;
                                    false -> xa_air_inst_args(Ins)
                                end,
                                case ((Op =:= "l.add") andalso
                                    (xa_list_len(As) =:= 2) andalso
                                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                    (xa_air_v_op_arg1(al_nth(0, As)) =:= Pnm) andalso
                                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                                    (xa_air_v_op_arg1(al_nth(1, As)) > 0) andalso
                                    (xa_air_v_op_arg1(al_nth(1, As)) =< 64) andalso
                                    ((St =:= 0) orelse (St =:= xa_air_v_op_arg1(al_nth(1, As))))) of
                                    true ->
                                        xa_air_r17sp_edge_step(
                                            al_cdr(Ops),
                                            Src,
                                            Hnm,
                                            Pnm,
                                            Gb,
                                            DefM,
                                            Idom,
                                            Nb,
                                            xa_air_v_op_arg1(al_nth(1, As)),
                                            Hi0
                                        );
                                    false -> [-1]
                                end;
                                false -> [-1]
                            end
                        end
                end;
                false -> case (xa_air_v_op_tag(A) =:= 'sw-arm') of
                    true -> xa_air_r17sp_edge_step(
                        al_cons(al_nth(2, A), al_cdr(Ops)),
                        Src,
                        Hnm,
                        Pnm,
                        Gb,
                        DefM,
                        Idom,
                        Nb,
                        St,
                        Hi0
                    );
                    false -> xa_air_r17sp_edge_step(al_cdr(Ops), Src, Hnm, Pnm, Gb, DefM, Idom, Nb, St, Hi0)
                end
            end
    end.

% local
% -spec xa_air_r17sp_param_step(list(), integer(), integer(), string(), string(), integer(), any(), any(), integer(), any()) -> any().
xa_air_r17sp_param_step(Blks, B, Nb, Hnm, Pnm, Gb, DefM, Idom, St, Hi0) ->
    case (B >= Nb) of
        true -> al_cons(St, Hi0);
        false ->
            Tm = xa_air_blk_term(al_at(Blks, B)),
            R1 = case (Tm =:= nil orelse Tm =:= []) of
                true -> al_cons(St, Hi0);
                false -> xa_air_r17sp_edge_step(xa_air_term_args(Tm), B, Hnm, Pnm, Gb, DefM, Idom, Nb, St, Hi0)
            end,
            case (al_car(R1) < 0) of
                true -> R1;
                false ->
                    xa_air_r17sp_param_step(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Hnm,
                        Pnm,
                        Gb,
                        DefM,
                        Idom,
                        al_car(R1),
                        al_cdr(R1)
                    )
            end
    end.

%% Unwrap affine constant offset `idx = (l.add idx0 (i c))` (or `(l.add (i c) idx0)`, `0 <= c <= 65536`)
%% into `(cons idx0 (+ xo (* 4 c)))` when `idx0` is non-negative or strided, so `(l.loadx i32 b (l.add p*8 56) 4 11)`
%% exposes its exact effective byte offset `11 + 4*56 = 235`!
% local
% -spec xa_air_r17sp_unwrap_idx(string(), integer(), any(), integer()) -> any().
xa_air_r17sp_unwrap_idx(Idx, Xo, DefM, Depth) ->
    case (Depth =< 0) of
        true -> al_cons(Idx, Xo);
        false ->
            Ins = maps:get(Idx, DefM, nil),
            Op = case (Ins =:= nil orelse Ins =:= []) of
                true -> "";
                false -> al_str(xa_air_inst_op(Ins))
            end,
            As = case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false -> xa_air_inst_args(Ins)
            end,
            case ((Op =:= "l.add") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) >= 0) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =< 65536)) of
                true -> xa_air_r17sp_unwrap_idx(
                    xa_air_v_op_arg1(al_nth(0, As)),
                    al_wrap((Xo + al_wrap((4 * xa_air_v_op_arg1(al_nth(1, As)))))),
                    DefM,
                    al_wrap((Depth - 1))
                );
                false -> case ((Op =:= "l.add") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-i') andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(0, As)))) andalso
                    (xa_air_v_op_arg1(al_nth(0, As)) >= 0) andalso
                    (xa_air_v_op_arg1(al_nth(0, As)) =< 65536)) of
                    true -> xa_air_r17sp_unwrap_idx(
                        xa_air_v_op_arg1(al_nth(1, As)),
                        al_wrap((Xo + al_wrap((4 * xa_air_v_op_arg1(al_nth(0, As)))))),
                        DefM,
                        al_wrap((Depth - 1))
                    );
                    false -> al_cons(Idx, Xo)
                end
            end
    end.

%% True when block `b` is eligible for hot region `F` of slot `(base, off)` with proven `base` length `blen`:
%% EVERY memory op inside `F` must be BOTH provably non-trapping (strictly within `[11, 11+4*blen)` or header
%% length `l.load i64 base 3`) AND provably disjoint from `[off, off+4)` (or exact `i32` access to `(base, off)`).
% local
% -spec xa_air_r17sp_blk_ok_iv(list(), integer(), integer(), integer(), string(), integer(), integer(), any(), any(), any(), any(), any(), any(), list(), integer(), integer()) -> integer().
xa_air_r17sp_blk_ok_iv(Iv, I, N, B, Base, Blen, Off, Vt, NnM, AddNnM, HiM, DefM, Idom, Blks, Nb, StCnt) ->
    case (I >= N) of
        true -> StCnt;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            EndB = xa_air_r17sp_end_b(Blen),
            case (not al_truthy(xa_air_r17sp_range_ok_p(Off, 4, EndB))) of
                true -> -1;
                false -> case al_truthy(xa_air_r17sp_pure_op_p(Op)) of
                    true -> xa_air_r17sp_blk_ok_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        B,
                        Base,
                        Blen,
                        Off,
                        Vt,
                        NnM,
                        AddNnM,
                        HiM,
                        DefM,
                        Idom,
                        Blks,
                        Nb,
                        StCnt
                    );
                    false -> case (((Op =:= "l.load") orelse (Op =:= "l.store")) andalso
                        al_null(xa_air_inst_attrs(Ins)) andalso
                        (xa_list_len(As) >= 3) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) =:= Base) andalso
                        (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(2, As))))) of
                        true -> Ty = al_str(xa_air_v_op_arg1(al_nth(0, As))),
                        O2 = xa_air_v_op_arg1(al_nth(2, As)),
                        Sz = xa_air_r2m_ty_sz(xa_air_v_op_arg1(al_nth(0, As))),
                        Ib = case ((Op =:= "l.load") andalso (O2 =:= 3) andalso (Sz =:= 8)) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xa_air_r17sp_range_ok_p(O2, Sz, EndB)
                        end,
                        case (not al_truthy(Ib)) of
                            true -> -1;
                            false -> case ((Ty =:= "i32") andalso (O2 =:= Off)) of
                                true -> case (Op =:= "l.load") of
                                    true -> case (al_null(xa_air_inst_facts(Ins)) andalso
                                        al_pairp(xa_air_inst_dsts(Ins)) andalso
                                        al_null(al_cdr(xa_air_inst_dsts(Ins)))) of
                                        true ->
                                            xa_air_r17sp_blk_ok_iv(
                                                Iv,
                                                al_wrap((I + 1)),
                                                N,
                                                B,
                                                Base,
                                                Blen,
                                                Off,
                                                Vt,
                                                NnM,
                                                AddNnM,
                                                HiM,
                                                DefM,
                                                Idom,
                                                Blks,
                                                Nb,
                                                StCnt
                                            );
                                        false -> -1
                                    end;
                                    false -> case ((xa_list_len(As) =:= 4) andalso
                                        (xa_air_v_op_tag(al_nth(3, As)) =:= var) andalso
                                        (al_str(xa_air_v_op_type(al_nth(3, As), Vt)) =:= "i32")) of
                                        true -> xa_air_r17sp_blk_ok_iv(
                                            Iv,
                                            al_wrap((I + 1)),
                                            N,
                                            B,
                                            Base,
                                            Blen,
                                            Off,
                                            Vt,
                                            NnM,
                                            AddNnM,
                                            HiM,
                                            DefM,
                                            Idom,
                                            Blks,
                                            Nb,
                                            al_wrap((StCnt + 1))
                                        );
                                        false -> -1
                                    end
                                end;
                                false -> case al_truthy(case (O2 =< Off) of
                                    true -> (al_wrap((Off - O2)) >= Sz);
                                    false -> (al_wrap((O2 - Off)) >= 4)
                                end) of
                                    true -> xa_air_r17sp_blk_ok_iv(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        B,
                                        Base,
                                        Blen,
                                        Off,
                                        Vt,
                                        NnM,
                                        AddNnM,
                                        HiM,
                                        DefM,
                                        Idom,
                                        Blks,
                                        Nb,
                                        StCnt
                                    );
                                    false -> -1
                                end
                            end
                        end;
                        false -> case (((Op =:= "l.loadx") orelse (Op =:= "l.storex")) andalso
                            al_null(xa_air_inst_attrs(Ins)) andalso
                            (xa_list_len(As) >= 5) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                            (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                            (xa_air_v_op_arg1(al_nth(1, As)) =:= Base) andalso
                            (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                            (xa_air_v_op_tag(al_nth(3, As)) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(al_nth(3, As)) =:= 4) andalso
                            (xa_air_v_op_tag(al_nth(4, As)) =:= 'imm-i') andalso
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(4, As)))) andalso
                            (xa_air_v_op_arg1(al_nth(4, As)) >= 11) andalso
                            (xa_air_v_op_arg1(al_nth(4, As)) =< 1048576)) of
                            true -> Idx0 = xa_air_v_op_arg1(al_nth(2, As)),
                            Xo0 = xa_air_v_op_arg1(al_nth(4, As)),
                            Uw = xa_air_r17sp_unwrap_idx(Idx0, Xo0, DefM, 2),
                            Idx = al_car(Uw),
                            Xo = al_cdr(Uw),
                            Ub = xa_air_r17sf_ub_at(Idx, B, Vt, NnM, DefM, Idom, Nb, 5, 0, 0),
                            SpanA = case ((Ub >= 0) andalso (Ub =< 268435456)) of
                                true -> al_wrap((al_wrap((4 * Ub)) + 4));
                                false -> -1
                            end,
                            OkA = case (SpanA > 0) of
                                true ->
                                    case al_truthy(xa_air_r17sp_range_ok_p(Xo, SpanA, EndB)) of
                                        true ->
                                            case ((Xo >= Off) andalso (al_wrap((Xo - Off)) >= 4)) of
                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                _ ->
                                                    case ((Xo =< Off) andalso (al_wrap((Off - Xo)) >= SpanA)) of
                                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                        _ ->
                                                            xa_air_r17sp_stride_disj_p(Idx, Xo, Off, DefM, Blks, Nb)
                                                    end
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            OkB = case (not al_truthy(OkA)) of
                                true ->
                                    case al_truthy(xa_air_r20_add_nn_inbounds_p(Idx0, Xo0, B, EndB, NnM, AddNnM, Idom, Nb)) of
                                        true ->
                                            xa_air_r17sp_stride_disj_p(Idx0, Xo0, Off, DefM, Blks, Nb);
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            OkC = case maps:is_key(Idx0, HiM) of
                                true ->
                                    begin
                                        Hp = maps:get(Idx0, HiM, nil),
                                        Hlim = al_cdr(Hp),
                                        SpanC = case ((Hlim >= 0) andalso (Hlim =< 268435456)) of
                                            true -> al_wrap((al_wrap((4 * Hlim)) + 4));
                                            false -> -1
                                        end,
                                        case al_truthy(xa_air_r1_dom_p(al_car(Hp), B, Idom, Nb)) of
                                            true ->
                                                case (SpanC > 0) of
                                                    true ->
                                                        case al_truthy(xa_air_r17sp_range_ok_p(Xo0, SpanC, EndB)) of
                                                            true ->
                                                                (((Xo0 =< Off) andalso (al_wrap((Off - Xo0)) >= SpanC)) orelse
                                                                    ((Xo0 >= Off) andalso (al_wrap((Xo0 - Off)) >= 4)));
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end
                                    end;
                                false -> nil
                            end,
                            case (al_truthy(OkA) orelse al_truthy(OkB) orelse al_truthy(OkC)) of
                                true ->
                                    xa_air_r17sp_blk_ok_iv(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        B,
                                        Base,
                                        Blen,
                                        Off,
                                        Vt,
                                        NnM,
                                        AddNnM,
                                        HiM,
                                        DefM,
                                        Idom,
                                        Blks,
                                        Nb,
                                        StCnt
                                    );
                                false -> -1
                            end;
                            false -> -1
                        end
                    end
                end
            end
    end.

% local
% -spec xa_air_r17sp_blk_term_ok_p(any()) -> boolean().
xa_air_r17sp_blk_term_ok_p(Blk) ->
    Tm = xa_air_blk_term(Blk),
    Top = case (Tm =:= nil orelse Tm =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Tm))
    end,
    ((not (Tm =:= nil orelse Tm =:= [])) andalso
        al_null(xa_air_term_attrs(Tm)) andalso
        ((Top =:= "jump") orelse (Top =:= "br") orelse (Top =:= "ret"))).

% local
% -spec xa_air_r17sp_grow_f(any(), list(), any(), string(), integer(), integer(), any(), any(), any(), any(), any(), any(), integer(), any(), any(), integer()) -> any().
xa_air_r17sp_grow_f(Wl, Blks, Bi, Base, Blen, Off, Vt, NnM, AddNnM, HiM, DefM, Idom, Nb, It, Fset, StTot) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> al_cons(Fset, StTot);
        false ->
            B = al_car(Wl),
            case maps:is_key(B, Fset) of
                true ->
                    xa_air_r17sp_grow_f(
                        al_cdr(Wl),
                        Blks,
                        Bi,
                        Base,
                        Blen,
                        Off,
                        Vt,
                        NnM,
                        AddNnM,
                        HiM,
                        DefM,
                        Idom,
                        Nb,
                        It,
                        Fset,
                        StTot
                    );
                false ->
                    Blk = al_at(Blks, B),
                    At = xa_air_blk_attrs(Blk),
                    Iv = xa_air_blk_insts(Blk),
                    OkH = case (not al_truthy(xa_air_v_has_attr_p(At, "handler"))) of
                        true ->
                            case (not maps:is_key(al_str(xa_air_blk_name(Blk)), It)) of
                                true ->
                                    xa_air_r17sp_blk_term_ok_p(Blk);
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Sc = case al_truthy(OkH) of
                        true ->
                            xa_air_r17sp_blk_ok_iv(
                                Iv,
                                0,
                                al_len(Iv),
                                B,
                                Base,
                                Blen,
                                Off,
                                Vt,
                                NnM,
                                AddNnM,
                                HiM,
                                DefM,
                                Idom,
                                Blks,
                                Nb,
                                0
                            );
                        false -> -1
                    end,
                    case (Sc < 0) of
                        true ->
                            xa_air_r17sp_grow_f(
                                al_cdr(Wl),
                                Blks,
                                Bi,
                                Base,
                                Blen,
                                Off,
                                Vt,
                                NnM,
                                AddNnM,
                                HiM,
                                DefM,
                                Idom,
                                Nb,
                                It,
                                Fset,
                                StTot
                            );
                        false ->
                            Tgs = xa_air_r3db_targs(xa_air_term_args(xa_air_blk_term(Blk)), Bi, nil),
                            xa_air_r17sp_grow_f(
                                xa_rev_prepend(Tgs, al_cdr(Wl)),
                                Blks,
                                Bi,
                                Base,
                                Blen,
                                Off,
                                Vt,
                                NnM,
                                AddNnM,
                                HiM,
                                DefM,
                                Idom,
                                Nb,
                                It,
                                al_put(Fset, B, true),
                                al_wrap((StTot + Sc))
                            )
                    end
            end
    end.

%% Unordered `map-fold` predecessor pruning (zero `map-keys` sort across up to 256 rounds!).
% local
% -spec xa_air_r17sp_prune_h_fix(integer(), any(), any(), integer()) -> any().
xa_air_r17sp_prune_h_fix(Hbid, PredsM, Fset, Rem) ->
    case (Rem =< 0) of
        true -> #{};
        false ->
            Nf = al_map_fold(fun(Acc, B, _V) -> case ((B =:= Hbid) orelse al_truthy(xa_air_r17hl_all_in(maps:get(B, PredsM, nil), Fset))) of
        true -> al_put(Acc, B, true);
        false -> Acc
    end end, #{}, Fset),
            case (al_len(Nf) =:= al_len(Fset)) of
                true -> Fset;
                false -> xa_air_r17sp_prune_h_fix(Hbid, PredsM, Nf, al_wrap((Rem - 1)))
            end
    end.

%% Verify `base` is loop-invariant on EVERY internal backedge to `hnm` inside `fset` when `bpidx >= 0`.
% local
% -spec xa_air_r17sp_be_base_ops(any(), string(), string(), integer()) -> boolean().
xa_air_r17sp_be_base_ops(Ops, Hnm, Base, Bpidx) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false ->
            A = al_car(Ops),
            case ((xa_air_v_op_tag(A) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(A)) =:= Hnm)) of
                true -> Ea = xa_air_v_op_arg2(A),
                case ((Bpidx < xa_list_len(Ea)) andalso (al_nth(Bpidx, Ea) =:= [var, Base])) of
                    true -> xa_air_r17sp_be_base_ops(al_cdr(Ops), Hnm, Base, Bpidx);
                    false -> nil
                end;
                false -> case (xa_air_v_op_tag(A) =:= 'sw-arm') of
                    true -> xa_air_r17sp_be_base_ops(al_cons(al_nth(2, A), al_cdr(Ops)), Hnm, Base, Bpidx);
                    false -> xa_air_r17sp_be_base_ops(al_cdr(Ops), Hnm, Base, Bpidx)
                end
            end
    end.

% local
% -spec xa_air_r17sp_base_inv_p(any(), list(), string(), string(), integer()) -> boolean().
xa_air_r17sp_base_inv_p(Ks, Blks, Hnm, Base, Bpidx) ->
    case ((Ks =:= nil orelse Ks =:= []) orelse (Bpidx < 0)) of
        true -> true;
        false -> Tm = xa_air_blk_term(al_at(Blks, al_car(Ks))),
        case ((Tm =:= nil orelse Tm =:= []) orelse
            al_truthy(xa_air_r17sp_be_base_ops(xa_air_term_args(Tm), Hnm, Base, Bpidx))) of
            true -> xa_air_r17sp_base_inv_p(al_cdr(Ks), Blks, Hnm, Base, Bpidx);
            false -> nil
        end
    end.

%% Count stores to `(base, off)` remaining inside pruned `fset` (excluding `ret` blocks) and verify a backedge to `hbid`!
% local
% -spec xa_air_r17sp_fset_stats(any(), integer(), list(), any(), string(), integer(), integer(), any()) -> any().
xa_air_r17sp_fset_stats(Ks, Hbid, Blks, Bi, Base, Off, StC, HasBe) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(StC, HasBe);
        false ->
            B = al_car(Ks),
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Tgs = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_r3db_targs(xa_air_term_args(Tm), Bi, nil)
            end,
            Be1 = case HasBe of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_r17sp_mem_i(Tgs, Hbid)
            end,
            Sc1 = case (Top =:= "ret") of
                true -> StC;
                false -> xa_air_r17sp_count_st(Iv, 0, al_len(Iv), Base, Off, StC)
            end,
            xa_air_r17sp_fset_stats(al_cdr(Ks), Hbid, Blks, Bi, Base, Off, Sc1, Be1)
    end.

% local
% -spec xa_air_r17sp_mem_i(any(), integer()) -> boolean().
xa_air_r17sp_mem_i(Xs, V) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= V) of
            true -> true;
            false -> xa_air_r17sp_mem_i(al_cdr(Xs), V)
        end
    end.

% local
% -spec xa_air_r17sp_count_st(list(), integer(), integer(), string(), integer(), integer()) -> integer().
xa_air_r17sp_count_st(Iv, I, N, Base, Off, C) ->
    case (I >= N) of
        true -> C;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Hit = ((Op =:= "l.store") andalso
                (xa_list_len(As) =:= 4) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= Base) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, As)) =:= Off)),
            xa_air_r17sp_count_st(
                Iv,
                al_wrap((I + 1)),
                N,
                Base,
                Off,
                case al_truthy(Hit) of
                    true -> al_wrap((C + 1));
                    false -> C
                end
            )
    end.

%% Collect candidate `(base . off)` pairs from all `(l.store i32 base (i off) v)` in non-ret blocks for header `hbid`.
% local
% -spec xa_air_r17sp_cands_iv(any(), list(), list(), integer(), integer(), integer(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_r17sp_cands_iv(Fn, Blks, Iv, I, N, Hbid, Vt, DefM, Idom, Nb, DoneM, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case ((Op =:= "l.store") andalso
                (xa_list_len(As) =:= 4) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(2, As))))) of
                true ->
                    Bstr = xa_air_v_op_arg1(al_nth(1, As)),
                    Off = xa_air_v_op_arg1(al_nth(2, As)),
                    K = (Bstr ++ (":" ++ al_str(Off))),
                    case ((not maps:is_key(K, DoneM)) andalso
                        al_truthy(xa_air_r17sp_inbounds_at_p(Fn, Blks, Bstr, Off, Hbid, Vt, DefM, Idom, Nb))) of
                        true ->
                            xa_air_r17sp_cands_iv(
                                Fn,
                                Blks,
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                Hbid,
                                Vt,
                                DefM,
                                Idom,
                                Nb,
                                DoneM,
                                al_put(M, K, al_cons(Bstr, Off))
                            );
                        false -> xa_air_r17sp_cands_iv(Fn, Blks, Iv, al_wrap((I + 1)), N, Hbid, Vt, DefM, Idom, Nb, DoneM, M)
                    end;
                false -> xa_air_r17sp_cands_iv(Fn, Blks, Iv, al_wrap((I + 1)), N, Hbid, Vt, DefM, Idom, Nb, DoneM, M)
            end
    end.

% local
% -spec xa_air_r17sp_cands(any(), list(), integer(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r17sp_cands(Fn, Blks, B, Nb, Hbid, Vt, DefM, Idom, DoneM, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            IsRet = ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "ret")),
            xa_air_r17sp_cands(
                Fn,
                Blks,
                al_wrap((B + 1)),
                Nb,
                Hbid,
                Vt,
                DefM,
                Idom,
                DoneM,
                case al_truthy(IsRet) of
                    true -> M;
                    false ->
                        xa_air_r17sp_cands_iv(
                            Fn,
                            Blks,
                            xa_air_blk_insts(Blk),
                            0,
                            al_len(xa_air_blk_insts(Blk)),
                            Hbid,
                            Vt,
                            DefM,
                            Idom,
                            Nb,
                            DoneM,
                            M
                        )
                end
            )
    end.

% local
% -spec xa_air_r17sp_fset_ok_p(any(), integer(), list(), any(), string(), string(), integer(), integer()) -> boolean().
xa_air_r17sp_fset_ok_p(Fset, Hbid, Blks, Bi, Hnm, Base, Bpidx, Off) ->
    case ((not maps:is_key(Hbid, Fset)) orelse (al_len(Fset) > 2400)) of
        true -> nil;
        false ->
            Ks = maps:keys(Fset),
            InvOk = xa_air_r17sp_base_inv_p(Ks, Blks, Hnm, Base, Bpidx),
            St = case al_truthy(InvOk) of
                true -> xa_air_r17sp_fset_stats(Ks, Hbid, Blks, Bi, Base, Off, 0, nil);
                false -> [0]
            end,
            case al_truthy(InvOk) of
                true ->
                    case al_truthy(al_cdr(St)) of true -> (al_car(St) >= 1); false -> nil end;
                false -> nil
            end
    end.

%% Pick first candidate `(base . off)` for loop header `hbid` whose pruned hot region `F` contains `hbid`,
%% keeps `base` loop-invariant across every backedge, has a backedge to `hbid`, and `>= 1` non-ret store!
% local
% -spec xa_air_r17sp_pick_h(any(), any(), any(), integer(), list(), any(), any(), any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_r17sp_pick_h(Fn, Ks, Cm, Hbid, Blks, Bi, PredsM, Vt, NnM, AddNnM, HiM, DefM, Idom, Nb, It) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false ->
            Pr = maps:get(al_car(Ks), Cm, nil),
            Base = al_car(Pr),
            Off = al_cdr(Pr),
            Blen = xa_air_r17sp_var_len(Fn, Blks, Base, Hbid, Vt, DefM, Idom, Nb),
            Gr = case (Blen > 0) of
                true ->
                    xa_air_r17sp_grow_f(
                        [Hbid],
                        Blks,
                        Bi,
                        Base,
                        Blen,
                        Off,
                        Vt,
                        NnM,
                        AddNnM,
                        HiM,
                        DefM,
                        Idom,
                        Nb,
                        It,
                        #{},
                        0
                    );
                false -> al_cons(#{}, 0)
            end,
            F0 = al_car(Gr),
            case ((not maps:is_key(Hbid, F0)) orelse (al_cdr(Gr) =< 0)) of
                true ->
                    xa_air_r17sp_pick_h(
                        Fn,
                        al_cdr(Ks),
                        Cm,
                        Hbid,
                        Blks,
                        Bi,
                        PredsM,
                        Vt,
                        NnM,
                        AddNnM,
                        HiM,
                        DefM,
                        Idom,
                        Nb,
                        It
                    );
                false ->
                    F1 = xa_air_r17sp_prune_h_fix(Hbid, PredsM, F0, 256),
                    Hblk = al_at(Blks, Hbid),
                    Hnm = al_str(xa_air_blk_name(Hblk)),
                    Bpidx = xa_air_r17sp_find_pidx(xa_air_blk_params(Hblk), Base, 0),
                    case al_truthy(xa_air_r17sp_fset_ok_p(F1, Hbid, Blks, Bi, Hnm, Base, Bpidx, Off)) of
                        true -> [Hbid, Base, Off, F1, al_car(Ks)];
                        false ->
                            xa_air_r17sp_pick_h(
                                Fn,
                                al_cdr(Ks),
                                Cm,
                                Hbid,
                                Blks,
                                Bi,
                                PredsM,
                                Vt,
                                NnM,
                                AddNnM,
                                HiM,
                                DefM,
                                Idom,
                                Nb,
                                It
                            )
                    end
            end
    end.

%% Scan candidate loop headers (`hbid = 0` or any block with `"loop-header"` attr having `>= 1` predecessor).
% local
% -spec xa_air_r17sp_find_hdr(any(), list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r17sp_find_hdr(Fn, Blks, H, Nb, Bi, PredsM, Vt, NnM, AddNnM, HiM, DefM, Idom, It, DoneM) ->
    case (H >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blks, H),
            IsHdr = case al_pairp(maps:get(H, PredsM, nil)) of
                true ->
                    case (H =:= 0) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "loop-header")
                    end;
                false -> nil
            end,
            case (not al_truthy(IsHdr)) of
                true ->
                    xa_air_r17sp_find_hdr(
                        Fn,
                        Blks,
                        al_wrap((H + 1)),
                        Nb,
                        Bi,
                        PredsM,
                        Vt,
                        NnM,
                        AddNnM,
                        HiM,
                        DefM,
                        Idom,
                        It,
                        DoneM
                    );
                false ->
                    Cm = xa_air_r17sp_cands(Fn, Blks, 0, Nb, H, Vt, DefM, Idom, DoneM, #{}),
                    Hit = case (al_len(Cm) =:= 0) of
                        true -> nil;
                        false ->
                            xa_air_r17sp_pick_h(
                                Fn,
                                maps:keys(Cm),
                                Cm,
                                H,
                                Blks,
                                Bi,
                                PredsM,
                                Vt,
                                NnM,
                                AddNnM,
                                HiM,
                                DefM,
                                Idom,
                                Nb,
                                It
                            )
                    end,
                    case (not (Hit =:= nil orelse Hit =:= [])) of
                        true -> Hit;
                        false ->
                            xa_air_r17sp_find_hdr(
                                Fn,
                                Blks,
                                al_wrap((H + 1)),
                                Nb,
                                Bi,
                                PredsM,
                                Vt,
                                NnM,
                                AddNnM,
                                HiM,
                                DefM,
                                Idom,
                                It,
                                DoneM
                            )
                    end
            end
    end.

%% Build fresh SSA param name for each block `b in F`.
% local
xa_air_r17sp_pnames(Ks, Vt, PnmM, Taken) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(PnmM, Taken);
        false ->
            B = al_car(Ks),
            Nm = xa_air_opt_loop_fresh_blk("_r17sp_", "", B, Vt, Taken),
            xa_air_r17sp_pnames(al_cdr(Ks), Vt, al_put(PnmM, B, Nm), al_put(Taken, Nm, true))
    end.

%% Rewrite instructions of one block `b in F`: replace `(l.load i32 base off)` with `cur`, drop `(l.store i32 base off v)`
%% updating `cur` to `v` (resolving transitively through `sub-m`).
% local
% -spec xa_air_r17sp_rw_iv(list(), integer(), integer(), string(), integer(), any(), any(), any()) -> any().
xa_air_r17sp_rw_iv(Iv, I, N, Base, Off, Cur, SubM, Acc) ->
    case (I >= N) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), Cur, SubM];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case ((Op =:= "l.load") andalso
                (xa_list_len(As) =:= 3) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= Base) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, As)) =:= Off) andalso
                al_pairp(xa_air_inst_dsts(Ins)) andalso
                al_null(al_cdr(xa_air_inst_dsts(Ins)))) of
                true -> Dnm = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
                xa_air_r17sp_rw_iv(Iv, al_wrap((I + 1)), N, Base, Off, Cur, al_put(SubM, Dnm, Cur), Acc);
                false -> case ((Op =:= "l.store") andalso
                    (xa_list_len(As) =:= 4) andalso
                    al_null(xa_air_inst_attrs(Ins)) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                    (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) =:= Base) andalso
                    (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(2, As)) =:= Off)) of
                    true -> Nv = xa_air_r17sp_res(al_nth(3, As), SubM, 16),
                    xa_air_r17sp_rw_iv(Iv, al_wrap((I + 1)), N, Base, Off, Nv, SubM, Acc);
                    false -> xa_air_r17sp_rw_iv(Iv, al_wrap((I + 1)), N, Base, Off, Cur, SubM, al_cons(Ins, Acc))
                end
            end
    end.

% local
% -spec xa_air_r17sp_res(any(), any(), integer()) -> any().
xa_air_r17sp_res(Op, SubM, Fuel) ->
    case ((Fuel =< 0) orelse (not (xa_air_v_op_tag(Op) =:= var))) of
        true -> Op;
        false ->
            V = xa_air_v_op_arg1(Op),
            case maps:is_key(V, SubM) of
                true -> xa_air_r17sp_res(maps:get(V, SubM, nil), SubM, al_wrap((Fuel - 1)));
                false -> Op
            end
    end.

%% Emit guarded writeback stub `(old = l.load i32 base off; br (l.ne cur old) wb_do orig)` so zero memory writes
%% ever occur on 0-trip / frozen / read-only paths where memory already holds `cur` (and `cur != old` implies
%% a store occurred in the loop, proving `base` writable; zero extra live register across the loop!).
% local
% -spec xa_air_r17sp_rw_ref(any(), integer(), any(), any(), string(), integer(), any(), any(), any(), any()) -> any().
xa_air_r17sp_rw_ref(Ref, B, Bi, Fset, Base, Off, Cur, Vt, Taken, Stubs) ->
    Tnm = al_str(xa_air_v_op_arg1(Ref)),
    Targs = xa_air_v_op_arg2(Ref),
    Ti = maps:get(Tnm, Bi, nil),
    case ((not (Ti =:= nil orelse Ti =:= [])) andalso maps:is_key(Ti, Fset)) of
        true -> [['blk-ref', Tnm, xa_append_fast(Targs, [Cur])], Taken, Stubs];
        false ->
            Cnm = xa_air_opt_loop_fresh_blk("_r17wc_", "", B, Vt, Taken),
            Tk1 = al_put(Taken, Cnm, true),
            Snm = xa_air_opt_loop_fresh_blk("_r17wb_", "", B, Vt, Tk1),
            Tk2 = al_put(Tk1, Snm, true),
            Onm = xa_air_opt_loop_fresh_blk("_r17wo_", "", B, Vt, Tk2),
            Tk3 = al_put(Tk2, Onm, true),
            Dnm = xa_air_opt_loop_fresh_blk("_r17wd_", "", B, Vt, Tk3),
            Tk4 = al_put(Tk3, Dnm, true),
            LdOld = xa_air_mk_inst(
                [[Onm, "i32"]],
                "l.load",
                [['imm-type', "i32"], [var, Base], ['imm-i', Off]],
                nil,
                nil,
                nil
            ),
            CmpIns = xa_air_mk_inst([[Dnm, "b1"]], "l.ne", [Cur, [var, Onm]], nil, nil, nil),
            StIns = xa_air_mk_inst(
                nil,
                "l.store",
                [['imm-type', "i32"], [var, Base], ['imm-i', Off], Cur],
                nil,
                nil,
                nil
            ),
            Cblk = xa_air_mk_blk(
                -1,
                Cnm,
                nil,
                xa_air_list_to_vec([LdOld, CmpIns]),
                xa_air_mk_term("br", [[var, Dnm], ['blk-ref', Snm, nil], Ref], nil, nil),
                ["cold"]
            ),
            Sblk = xa_air_mk_blk(
                -1,
                Snm,
                nil,
                xa_air_list_to_vec([StIns]),
                xa_air_mk_term("jump", [Ref], nil, nil),
                ["cold"]
            ),
            [['blk-ref', Cnm, nil], Tk4, [Sblk | al_cons(Cblk, Stubs)]]
    end.

%% Rewrite one `blk-ref` inside an external (outside-`F`) block `b`: if target is `hnm`, split edge with reload stub!
%% When `base-pidx >= 0` (`base` is param `base-pidx` of `hbid`), reload from `(nth base-pidx targs)` (valid in `b`!).
% local
% -spec xa_air_r17sp_rw_ext_ref(any(), integer(), string(), string(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r17sp_rw_ext_ref(Ref, B, Hnm, Base, BasePidx, Off, Vt, Taken, Stubs) ->
    case (not ((xa_air_v_op_tag(Ref) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(Ref)) =:= Hnm))) of
        true -> [Ref, Taken, Stubs];
        false ->
            Targs = xa_air_v_op_arg2(Ref),
            Bop = case ((BasePidx >= 0) andalso (BasePidx < xa_list_len(Targs))) of
                true -> al_nth(BasePidx, Targs);
                false -> [var, Base]
            end,
            Snm = xa_air_opt_loop_fresh_blk("_r17rl_", "", B, Vt, Taken),
            Vnm = xa_air_opt_loop_fresh_blk("_r17rv_", "", B, Vt, al_put(Taken, Snm, true)),
            LdIns = xa_air_mk_inst([[Vnm, "i32"]], "l.load", [['imm-type', "i32"], Bop, ['imm-i', Off]], nil, nil, nil),
            Sblk = xa_air_mk_blk(
                -1,
                Snm,
                nil,
                xa_air_list_to_vec([LdIns]),
                xa_air_mk_term("jump", [['blk-ref', Hnm, xa_append_fast(Targs, [[var, Vnm]])]], nil, nil),
                case (B =:= 0) of
                    true -> nil;
                    false -> ["cold"]
                end
            ),
            [['blk-ref', Snm, nil], al_put(al_put(Taken, Snm, true), Vnm, true), al_cons(Sblk, Stubs)]
    end.

% local
% -spec xa_air_r17sp_rw_ext_ops(any(), integer(), string(), string(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r17sp_rw_ext_ops(Ops, B, Hnm, Base, BasePidx, Off, Vt, Taken, Stubs, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> [lists:reverse(Acc), Taken, Stubs];
        false ->
            A = al_car(Ops),
            case (xa_air_v_op_tag(A) =:= 'blk-ref') of
                true -> R = xa_air_r17sp_rw_ext_ref(A, B, Hnm, Base, BasePidx, Off, Vt, Taken, Stubs),
                xa_air_r17sp_rw_ext_ops(
                    al_cdr(Ops),
                    B,
                    Hnm,
                    Base,
                    BasePidx,
                    Off,
                    Vt,
                    al_nth(1, R),
                    al_nth(2, R),
                    al_cons(al_nth(0, R), Acc)
                );
                false -> case (xa_air_v_op_tag(A) =:= 'sw-arm') of
                    true -> R_1 = xa_air_r17sp_rw_ext_ref(al_nth(2, A), B, Hnm, Base, BasePidx, Off, Vt, Taken, Stubs),
                    xa_air_r17sp_rw_ext_ops(
                        al_cdr(Ops),
                        B,
                        Hnm,
                        Base,
                        BasePidx,
                        Off,
                        Vt,
                        al_nth(1, R_1),
                        al_nth(2, R_1),
                        al_cons(['sw-arm', al_nth(1, A), al_nth(0, R_1)], Acc)
                    );
                    false -> xa_air_r17sp_rw_ext_ops(al_cdr(Ops), B, Hnm, Base, BasePidx, Off, Vt, Taken, Stubs, al_cons(A, Acc))
                end
            end
    end.

%% Rewrite all blocks `0..nb-1` for promoted slot `(base, off)` across hot region `fset`.
%% Guarded exit writeback compares `cur` against current memory `(l.load i32 base off)` so zero stores occur on frozen/0-trip paths!
% local
% -spec xa_air_r17sp_rw_blks(list(), integer(), integer(), any(), any(), string(), string(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r17sp_rw_blks(Blks, B, Nb, Bi, Fset, Hnm, Base, BasePidx, Off, PnmM, Vt, Taken, SubM, Stubs, Acc) ->
    case (B >= Nb) of
        true -> [lists:reverse(Acc), SubM, lists:reverse(Stubs), Taken];
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            case (not maps:is_key(B, Fset)) of
                true ->
                    case (Tm =:= nil orelse Tm =:= []) of
                        true ->
                            xa_air_r17sp_rw_blks(
                                Blks,
                                al_wrap((B + 1)),
                                Nb,
                                Bi,
                                Fset,
                                Hnm,
                                Base,
                                BasePidx,
                                Off,
                                PnmM,
                                Vt,
                                Taken,
                                SubM,
                                Stubs,
                                al_cons(Blk, Acc)
                            );
                        false ->
                            Er = xa_air_r17sp_rw_ext_ops(Tas, B, Hnm, Base, BasePidx, Off, Vt, Taken, Stubs, nil),
                            Ntm = xa_air_mk_term(Top, al_nth(0, Er), xa_air_term_src(Tm), xa_air_term_attrs(Tm)),
                            Nblk = xa_air_mk_blk(B, xa_air_blk_name(Blk), xa_air_blk_params(Blk), Iv, Ntm, xa_air_blk_attrs(Blk)),
                            xa_air_r17sp_rw_blks(
                                Blks,
                                al_wrap((B + 1)),
                                Nb,
                                Bi,
                                Fset,
                                Hnm,
                                Base,
                                BasePidx,
                                Off,
                                PnmM,
                                Vt,
                                al_nth(1, Er),
                                SubM,
                                al_nth(2, Er),
                                al_cons(Nblk, Acc)
                            )
                    end;
                false ->
                    Pnm = maps:get(B, PnmM, nil),
                    Nps = xa_append_fast(xa_air_blk_params(Blk), [[Pnm, "i32"]]),
                    Ir = xa_air_r17sp_rw_iv(Iv, 0, al_len(Iv), Base, Off, [var, Pnm], SubM, nil),
                    Niv0 = al_nth(0, Ir),
                    Cur = al_nth(1, Ir),
                    Sm1 = al_nth(2, Ir),
                    case (Top =:= "ret") of
                        true -> Wbnm = xa_air_opt_loop_fresh_blk("_r17rw_", "", B, Vt, Taken),
                        Tk1 = al_put(Taken, Wbnm, true),
                        Rtnm = xa_air_opt_loop_fresh_blk("_r17rt_", "", B, Vt, Tk1),
                        Tk2 = al_put(Tk1, Rtnm, true),
                        Onm = xa_air_opt_loop_fresh_blk("_r17ro_", "", B, Vt, Tk2),
                        Tk3 = al_put(Tk2, Onm, true),
                        Dnm = xa_air_opt_loop_fresh_blk("_r17rd_", "", B, Vt, Tk3),
                        Tk4 = al_put(Tk3, Dnm, true),
                        LdOld = xa_air_mk_inst(
                            [[Onm, "i32"]],
                            "l.load",
                            [['imm-type', "i32"], [var, Base], ['imm-i', Off]],
                            nil,
                            nil,
                            nil
                        ),
                        CmpIns = xa_air_mk_inst([[Dnm, "b1"]], "l.ne", [Cur, [var, Onm]], nil, nil, nil),
                        StIns = xa_air_mk_inst(
                            nil,
                            "l.store",
                            [['imm-type', "i32"], [var, Base], ['imm-i', Off], Cur],
                            nil,
                            nil,
                            nil
                        ),
                        Niv = xa_air_list_to_vec(xa_append_fast(lists:reverse(xa_air_opt_gvn_prefix(Niv0, 0, al_len(Niv0), nil)), [LdOld, CmpIns])),
                        Ntm_1 = xa_air_mk_term("br", [[var, Dnm], ['blk-ref', Wbnm, nil], ['blk-ref', Rtnm, nil]], nil, nil),
                        Nblk_1 = xa_air_mk_blk(B, xa_air_blk_name(Blk), Nps, Niv, Ntm_1, xa_air_blk_attrs(Blk)),
                        WbBlk = xa_air_mk_blk(
                            -1,
                            Wbnm,
                            nil,
                            xa_air_list_to_vec([StIns]),
                            xa_air_mk_term("jump", [['blk-ref', Rtnm, nil]], nil, nil),
                            nil
                        ),
                        RtBlk = xa_air_mk_blk(-1, Rtnm, nil, xa_air_list_to_vec(nil), Tm, nil),
                        xa_air_r17sp_rw_blks(
                            Blks,
                            al_wrap((B + 1)),
                            Nb,
                            Bi,
                            Fset,
                            Hnm,
                            Base,
                            BasePidx,
                            Off,
                            PnmM,
                            Vt,
                            Tk4,
                            Sm1,
                            [RtBlk | al_cons(WbBlk, Stubs)],
                            al_cons(Nblk_1, Acc)
                        );
                        false -> case (Top =:= "jump") of
                            true -> Rr = xa_air_r17sp_rw_ref(al_nth(0, Tas), B, Bi, Fset, Base, Off, Cur, Vt, Taken, Stubs),
                            Ntm_2 = xa_air_mk_term("jump", [al_nth(0, Rr)], xa_air_term_src(Tm), xa_air_term_attrs(Tm)),
                            Nblk_2 = xa_air_mk_blk(B, xa_air_blk_name(Blk), Nps, Niv0, Ntm_2, xa_air_blk_attrs(Blk)),
                            xa_air_r17sp_rw_blks(
                                Blks,
                                al_wrap((B + 1)),
                                Nb,
                                Bi,
                                Fset,
                                Hnm,
                                Base,
                                BasePidx,
                                Off,
                                PnmM,
                                Vt,
                                al_nth(1, Rr),
                                Sm1,
                                al_nth(2, Rr),
                                al_cons(Nblk_2, Acc)
                            );
                            false -> R1 = xa_air_r17sp_rw_ref(al_nth(1, Tas), B, Bi, Fset, Base, Off, Cur, Vt, Taken, Stubs),
                            R2 = xa_air_r17sp_rw_ref(al_nth(2, Tas), B, Bi, Fset, Base, Off, Cur, Vt, al_nth(1, R1), al_nth(2, R1)),
                            Ntm_3 = xa_air_mk_term(
                                "br",
                                [al_nth(0, Tas), al_nth(0, R1), al_nth(0, R2)],
                                xa_air_term_src(Tm),
                                xa_air_term_attrs(Tm)
                            ),
                            Nblk_3 = xa_air_mk_blk(B, xa_air_blk_name(Blk), Nps, Niv0, Ntm_3, xa_air_blk_attrs(Blk)),
                            xa_air_r17sp_rw_blks(
                                Blks,
                                al_wrap((B + 1)),
                                Nb,
                                Bi,
                                Fset,
                                Hnm,
                                Base,
                                BasePidx,
                                Off,
                                PnmM,
                                Vt,
                                al_nth(1, R2),
                                Sm1,
                                al_nth(2, R2),
                                al_cons(Nblk_3, Acc)
                            )
                        end
                    end
            end
    end.

% local
xa_air_r17sp_param_vars(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_r17sp_param_vars(al_cdr(Ps), al_cons([var, xa_air_v_param_name(al_car(Ps))], Acc))
    end.

%% Rewrite `len-of`/`len-lin` peer facts on renamed preheader params, keeping 2-element shape when facts are absent.
% local
xa_air_r17sp_pre_facts(Ps, Sm, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            Np = case ((xa_list_len(P) >= 3) andalso al_pairp(al_nth(2, P))) of
                true -> [al_nth(0, P), al_nth(1, P), xa_air_r16a4_ren_facts(al_nth(2, P), Sm, nil)];
                false -> P
            end,
            xa_air_r17sp_pre_facts(al_cdr(Ps), Sm, al_cons(Np, Acc))
    end.

%% Pass 1 of entry preheader param renaming: allocate fresh names and build old -> new `sm` map.
% local
xa_air_r17sp_pre_params_go(Ps, Vt, Taken, Sm, Pacc, Aacc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [xa_air_r17sp_pre_facts(lists:reverse(Pacc), Sm, nil), lists:reverse(Aacc), Taken];
        false ->
            P = al_car(Ps),
            Old = xa_air_v_param_name(P),
            Nm = xa_air_opt_loop_fresh_blk("_r17ep_", "", xa_list_len(Pacc), Vt, Taken),
            Np = case (xa_list_len(P) >= 3) of
                true -> [Nm, al_nth(1, P), al_nth(2, P)];
                false -> [Nm, al_nth(1, P)]
            end,
            xa_air_r17sp_pre_params_go(
                al_cdr(Ps),
                Vt,
                al_put(Taken, Nm, true),
                al_put(Sm, Old, [var, Nm]),
                al_cons(Np, Pacc),
                al_cons([var, Nm], Aacc)
            )
    end.

%% Freshly rename block 0 params and their `len-of`/`len-lin` facts for the new entry preheader `_r17pre_`.
% local
xa_air_r17sp_pre_params(Ps, Vt, Taken, Pacc, Aacc) ->
    xa_air_r17sp_pre_params_go(Ps, Vt, Taken, #{}, Pacc, Aacc).

% local
% -spec xa_air_r17sp_find_pre_base(any(), any(), string()) -> string().
xa_air_r17sp_find_pre_base(OrigPs, PrePs, Base) ->
    case (OrigPs =:= nil orelse OrigPs =:= []) of
        true -> Base;
        false -> case (xa_air_v_param_name(al_car(OrigPs)) =:= Base) of
            true -> xa_air_v_param_name(al_car(PrePs));
            false -> xa_air_r17sp_find_pre_base(al_cdr(OrigPs), al_cdr(PrePs), Base)
        end
    end.

%% Single round of R17-1 generalized loop-header (`hbid == 0` OR interior `hbid > 0`) region scalar promotion.
% local
xa_air_r17sp_prom_one(Fn, DoneM) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> al_cons(Fn, DoneM);
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case (Nb < 3) of
                true -> al_cons(Fn, DoneM);
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    Vt = xa_air_fn_valtbl(Fn),
                    Pri = xa_air_opt_blks_pri(Blks, Bi),
                    PredsM = al_nth(0, Pri),
                    Rpo = al_nth(1, Pri),
                    Idom = al_nth(2, Pri),
                    case (not (xa_list_len(Rpo) =:= Nb)) of
                        true -> al_cons(Fn, DoneM);
                        false ->
                            DefM = al_nth(0, xa_air_r1_scan_blks(Blks, 0, Nb, #{}, #{}, #{}, #{})),
                            Nn0 = xa_air_r17sf_scan_nn(
                                Blks,
                                0,
                                Nb,
                                Bi,
                                PredsM,
                                DefM,
                                xa_air_r17sf_param_nn(xa_air_fn_params(Fn), #{})
                            ),
                            NnM = xa_air_r17sf_scan_nn_joins(Blks, 0, Nb, Bi, PredsM, DefM, Idom, Nn0),
                            AddNnM = xa_air_r20_add_nn_map(NnM, DefM),
                            HiM = xa_air_r17sp_iv_hi_map(Blks, 0, Nb, Bi, PredsM, DefM, Idom, #{}),
                            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                            Hit = xa_air_r17sp_find_hdr(Fn, Blks, 0, Nb, Bi, PredsM, Vt, NnM, AddNnM, HiM, DefM, Idom, It, DoneM),
                            case (Hit =:= nil orelse Hit =:= []) of
                                true -> al_cons(Fn, DoneM);
                                false ->
                                    Hbid = al_nth(0, Hit),
                                    Base = al_nth(1, Hit),
                                    Off = al_nth(2, Hit),
                                    Fset = al_nth(3, Hit),
                                    Dkey = al_nth(4, Hit),
                                    Hblk = al_at(Blks, Hbid),
                                    Hnm = al_str(xa_air_blk_name(Hblk)),
                                    Bpidx = xa_air_r17sp_find_pidx(xa_air_blk_params(Hblk), Base, 0),
                                    Pnr = xa_air_r17sp_pnames(maps:keys(Fset), Vt, #{}, Bi),
                                    PnmM = al_car(Pnr),
                                    Tk0 = al_cdr(Pnr),
                                    Rr = xa_air_r17sp_rw_blks(Blks, 0, Nb, Bi, Fset, Hnm, Base, Bpidx, Off, PnmM, Vt, Tk0, #{}, nil, nil),
                                    Sm0 = al_nth(1, Rr),
                                    N0 = al_len(Sm0),
                                    Sm = case (N0 =:= 0) of
                                        true -> Sm0;
                                        false -> xa_air_r2m_flatten(maps:keys(Sm0), Sm0, al_wrap((N0 + 2)), #{})
                                    end,
                                    case ((Sm =:= nil orelse Sm =:= []) orelse
                                        ((al_len(Sm) > 0) andalso (not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, Sm))))) of
                                        true -> al_cons(Fn, DoneM);
                                        false -> case (Hbid > 0) of
                                            true -> AllBlks = xa_air_list_to_vec(xa_append_fast(al_nth(0, Rr), al_nth(2, Rr))),
                                            B2 = case (al_len(Sm) =:= 0) of
                                                true -> AllBlks;
                                                false -> xa_air_opt_apply_subst_blks(AllBlks, 0, al_len(AllBlks), Sm, nil)
                                            end,
                                            al_cons(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, B2)), al_put(DoneM, Dkey, true));
                                            false -> Tk1 = al_nth(3, Rr),
                                            PreNm = xa_air_opt_loop_fresh_blk("_r17pre_", "", 0, Vt, Tk1),
                                            Vinit = xa_air_opt_loop_fresh_blk("_r17iv_", "", 0, Vt, al_put(Tk1, PreNm, true)),
                                            Pp = xa_air_r17sp_pre_params(
                                                xa_air_fn_params(Fn),
                                                Vt,
                                                al_put(al_put(Tk1, PreNm, true), Vinit, true),
                                                nil,
                                                nil
                                            ),
                                            PrePs = al_nth(0, Pp),
                                            PreArgs = al_nth(1, Pp),
                                            PreBase = xa_air_r17sp_find_pre_base(xa_air_fn_params(Fn), PrePs, Base),
                                            LdInit = xa_air_mk_inst(
                                                [[Vinit, "i32"]],
                                                "l.load",
                                                [['imm-type', "i32"], [var, PreBase], ['imm-i', Off]],
                                                nil,
                                                nil,
                                                nil
                                            ),
                                            PreBlk = xa_air_mk_blk(
                                                0,
                                                PreNm,
                                                PrePs,
                                                xa_air_list_to_vec([LdInit]),
                                                xa_air_mk_term("jump", [['blk-ref', Hnm, xa_append_fast(PreArgs, [[var, Vinit]])]], nil, nil),
                                                nil
                                            ),
                                            AllBlks_1 = xa_air_list_to_vec(al_cons(PreBlk, xa_append_fast(al_nth(0, Rr), al_nth(2, Rr)))),
                                            B2_1 = case (al_len(Sm) =:= 0) of
                                                true -> AllBlks_1;
                                                false -> xa_air_opt_apply_subst_blks(AllBlks_1, 0, al_len(AllBlks_1), Sm, nil)
                                            end,
                                            al_cons(xa_air_opt_l_cfg_dce(
    xa_air_opt_rebuild_fn(
        xa_air_mk_fn(
            xa_air_fn_name(Fn),
            PrePs,
            xa_air_fn_rets(Fn),
            xa_air_fn_effects(Fn),
            xa_air_fn_caps(Fn),
            B2_1,
            xa_air_fn_valtbl(Fn),
            xa_air_fn_valord(Fn),
            xa_air_fn_blkidx(Fn),
            xa_air_fn_attrs(Fn)
        ),
        B2_1
    )
), al_put(DoneM, Dkey, true))
                                        end
                                    end
                            end
                    end
            end
    end.

% local
% -spec xa_air_r17sp_rounds(any(), any(), integer()) -> any().
xa_air_r17sp_rounds(Fn, DoneM, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            R = xa_air_r17sp_prom_one(Fn, DoneM),
            case (al_car(R) =:= Fn) of
                true -> Fn;
                false -> xa_air_r17sp_rounds(al_car(R), al_cdr(R), al_wrap((Rem - 1)))
            end
    end.

xa_air_opt_r17_prom_entry_loop_fn(Fn) ->
    xa_air_r17sp_rounds(Fn, #{}, 6).

%% Edge-specific `nn-m` enrichment along `p -> k` (sound for any `pc[k] >= 1` because callers intersect ALL preds!).
% local
% -spec xa_air_r18lp_edge_nn(integer(), integer(), list(), any(), any(), any(), any()) -> any().
xa_air_r18lp_edge_nn(P, K, Blks, DefM, Vt, NnM, L1) ->
    Pblk = al_at(Blks, P),
    Tm = xa_air_blk_term(Pblk),
    Knm = al_str(xa_air_blk_name(al_at(Blks, K))),
    case ((Tm =:= nil orelse Tm =:= []) orelse (not (al_str(xa_air_term_op(Tm)) =:= "br"))) of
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

%% Intersect two `nn-m` maps soundly via unordered `map-fold` over the smaller map (zero `map-keys` sort):
%% pointer-eq / exact equality for `t`/pair values, `min` for numeric `ml:`/`d:` bounds!
% local
xa_air_r18lp_inter_maps(M1, M2) ->
    Sw = (al_len(M1) > al_len(M2)),
    Sm = case al_truthy(Sw) of
        true -> M2;
        false -> M1
    end,
    Bg = case al_truthy(Sw) of
        true -> M1;
        false -> M2
    end,
    case (al_len(Sm) =:= 0) of
        true -> #{};
        false ->
            al_map_fold(fun(Acc, K, V1) -> V2 = maps:get(K, Bg, nil),
    case (V2 =:= nil orelse V2 =:= []) of
        true -> Acc;
        false -> case ((V1 =:= V2) orelse (V1 =:= V2)) of
            true -> al_put(Acc, K, V1);
            false -> case (al_truthy(xa_air_s3_fixnum_p(V1)) andalso al_truthy(xa_air_s3_fixnum_p(V2))) of
                true -> al_put(Acc, K, case (V1 < V2) of
    true -> V1;
    false -> V2
end);
                false -> Acc
            end
        end
    end end, #{}, Sm)
    end.

% local
% -spec xa_air_r18lp_merge_preds(any(), integer(), list(), any(), any(), any(), any(), any()) -> any().
xa_air_r18lp_merge_preds(Ps, B, Blks, DefM, Vt, OutM, L1, Cur) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Cur;
        false ->
            P = al_car(Ps),
            Po = maps:get(P, OutM, nil),
            case (Po =:= nil orelse Po =:= []) of
                true -> nil;
                false ->
                    Em = xa_air_r18lp_edge_nn(P, B, Blks, DefM, Vt, Po, L1),
                    xa_air_r18lp_merge_preds(
                        al_cdr(Ps),
                        B,
                        Blks,
                        DefM,
                        Vt,
                        OutM,
                        L1,
                        case (Cur =:= nil orelse Cur =:= []) of
                            true -> Em;
                            false -> xa_air_r18lp_inter_maps(Cur, Em)
                        end
                    )
            end
    end.

%% Extended header-safety check: when `allow-fbip-p` is true (ONLY for `lpres-m` length-preservation), also permits
%% fixed-length `rt_fbip_*_vec_set`, read-only `rt_w1d_vec_writable`, and `l.tc.load` -- strictly rejecting resizing ops!
% local
% -spec xa_air_r18lp_insts_safe_p(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> boolean().
xa_air_r18lp_insts_safe_p(Iv, I, N, LpM, Vt, NnM, L1, M8, AllowFbipP) ->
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
                    true -> xa_air_r18lp_insts_safe_p(Iv, al_wrap((I + 1)), N, LpM, Vt, NnM, L1, M8, AllowFbipP);
                    false -> nil
                end;
                false -> case ((Op =:= "call.rt") andalso
                    (is_list(As) andalso As =/= []) andalso
                    (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                    al_truthy(begin
                        Sn = al_str(xa_air_v_op_arg1(al_car(As))),
                        case xa_be_x64_noreturn_rt_p(Sn) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case al_truthy(AllowFbipP) of
                                    true ->
                                        case xa_air_r18al_fbip_set_rt_p(Sn) of
                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                            _ ->
                                                (Sn =:= "rt_w1d_vec_writable")
                                        end;
                                    false -> nil
                                end
                        end
                    end)) of
                    true -> xa_air_r18lp_insts_safe_p(Iv, al_wrap((I + 1)), N, LpM, Vt, NnM, L1, M8, AllowFbipP);
                    false -> case (al_truthy(AllowFbipP) andalso (Op =:= "l.tc.load")) of
                        true -> xa_air_r18lp_insts_safe_p(Iv, al_wrap((I + 1)), N, LpM, Vt, NnM, L1, M8, AllowFbipP);
                        false -> case al_truthy(xa_air_r3lp_hdr_safe_op_p(Op, As, Vt, NnM, L1, M8)) of
                            true -> xa_air_r18lp_insts_safe_p(Iv, al_wrap((I + 1)), N, LpM, Vt, NnM, L1, M8, AllowFbipP);
                            false -> nil
                        end
                    end
                end
            end
    end.

% local
% -spec xa_air_r18lp_rpo_safe_p(any(), list(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> boolean().
xa_air_r18lp_rpo_safe_p(Rpo, Blks, Nb, PredsM, Idom, Pc, DefM, LpM, Vt, L1, M8, AllowFbipP, PvkM0, OutM) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> true;
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blks, B),
            Ps = maps:get(B, PredsM, nil),
            Nn0 = case (B =:= 0) of
                true -> PvkM0;
                false -> case (is_list(Ps) andalso Ps =/= []) of
                    true -> Mg = xa_air_r18lp_merge_preds(Ps, B, Blks, DefM, Vt, OutM, L1, nil),
                    case (not (Mg =:= nil orelse Mg =:= [])) of
                        true -> Mg;
                        false ->
                            Id = case (is_tuple(Idom) andalso element(1, Idom) =:= al_vec) of
                                true -> al_at(Idom, B);
                                false -> maps:get(B, Idom, nil)
                            end,
                            Io = case ((not (Id =:= nil orelse Id =:= [])) andalso (Id >= 0)) of
                                true -> maps:get(Id, OutM, nil);
                                false -> nil
                            end,
                            case (Io =:= nil orelse Io =:= []) of
                                true -> PvkM0;
                                false -> Io
                            end
                    end;
                    false -> PvkM0
                end
            end,
            Nn1 = case (B > 0) of
                true ->
                    xa_air_r3lp_nn_add_ps(
                        xa_air_blk_params(Blk),
                        0,
                        Blks,
                        Ps,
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
            case (not al_truthy(xa_air_r18lp_insts_safe_p(Iv, 0, al_len(Iv), LpM, Vt, Nn1, L1, M8, AllowFbipP))) of
                true -> nil;
                false ->
                    xa_air_r18lp_rpo_safe_p(
                        al_cdr(Rpo),
                        Blks,
                        Nb,
                        PredsM,
                        Idom,
                        Pc,
                        DefM,
                        LpM,
                        Vt,
                        L1,
                        M8,
                        AllowFbipP,
                        PvkM0,
                        al_put(OutM, B, Nn1)
                    )
            end
    end.

% -spec xa_air_r18lp_hdr_safe_p_ex(any(), list(), integer(), any(), any()) -> boolean().
xa_air_r18lp_hdr_safe_p_ex(Fn, Blks, Nb, LpM, AllowFbipP) ->
    Bi = xa_air_fn_blkidx(Fn),
    Vt = xa_air_fn_valtbl(Fn),
    Pri = xa_air_opt_blks_pri(Blks, Bi),
    PredsM = al_nth(0, Pri),
    Rpo = al_nth(1, Pri),
    Idom = al_nth(2, Pri),
    case (not (xa_list_len(Rpo) =:= Nb)) of
        true -> nil;
        false ->
            Pc = xa_air_opt_l_dp_pred_counts(Blks, 0, Nb, Bi, #{}),
            DefM = al_nth(0, xa_air_r1_scan_blks(Blks, 0, Nb, #{}, #{}, #{}, #{})),
            M8M = xa_air_r6_r3lp_collect_m8(Blks, Nb, DefM, Vt),
            PvkM0 = al_put(#{}, "x00pvk", xa_air_r3lp_pvk_of(Vt, nil)),
            xa_air_r18lp_rpo_safe_p(
                Rpo,
                Blks,
                Nb,
                PredsM,
                Idom,
                Pc,
                DefM,
                LpM,
                Vt,
                nil,
                M8M,
                AllowFbipP,
                PvkM0,
                #{}
            )
    end.

% -spec xa_air_r18lp_hdr_safe_p(any(), list(), integer(), any()) -> boolean().
xa_air_r18lp_hdr_safe_p(Fn, Blks, Nb, LpM) ->
    xa_air_r18lp_hdr_safe_p_ex(Fn, Blks, Nb, LpM, nil).

%% Parallel Jacobi step for `xa-air-r18lp-collect` (monotone least fixed point; exact when `rem >= |fns|`).
% local
xa_air_r18lp_check_one(T0) ->
    Fn = al_nth(0, T0),
    PtwM = al_nth(1, T0),
    BadM = al_nth(2, T0),
    LpM = al_nth(3, T0),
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
                                    xa_air_r18lp_hdr_safe_p(Fn, Blks, Nb, LpM);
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
    case (al_truthy(Ok0) andalso
        al_truthy(B0Ok) andalso
        al_truthy(xa_air_r3lp_blks_ret0_p(Blks, 0, Nb, Nm, LpM, Eqm))) of
        true -> Nm;
        false -> nil
    end.

% local
xa_air_r18lp_collect_mk(Fns, PtwM, BadM, LpM, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> xa_air_r18lp_collect_mk(al_cdr(Fns), PtwM, BadM, LpM, al_cons([al_car(Fns), PtwM, BadM, LpM], Acc))
    end.

% local
% -spec xa_air_r18lp_collect_unp(list(), integer(), integer(), any(), any()) -> any().
xa_air_r18lp_collect_unp(V, I, N, LpM, Chg) ->
    case (I >= N) of
        true -> al_cons(LpM, Chg);
        false ->
            Nm = al_at(V, I),
            xa_air_r18lp_collect_unp(
                V,
                al_wrap((I + 1)),
                N,
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> LpM;
                    false -> al_put(LpM, Nm, true)
                end,
                case Chg of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (not (Nm =:= nil orelse Nm =:= []))
                end
            )
    end.

% local
xa_air_r18lp_collect_step(Fns, PtwM, BadM, LpM, Chg) ->
    case ((Chg =:= nil orelse Chg =:= []) andalso (xa_list_len(Fns) >= 8)) of
        true ->
            Rv = pmap_vec(fun xa_air_r18lp_check_one/1, xa_air_r18lp_collect_mk(Fns, PtwM, BadM, LpM, nil)),
            xa_air_r18lp_collect_unp(Rv, 0, al_len(Rv), LpM, nil);
        false ->
            case (Fns =:= nil orelse Fns =:= []) of
                true -> al_cons(LpM, Chg);
                false ->
                    Nm = xa_air_r18lp_check_one([al_car(Fns), PtwM, BadM, LpM]),
                    xa_air_r18lp_collect_step(
                        al_cdr(Fns),
                        PtwM,
                        BadM,
                        case (Nm =:= nil orelse Nm =:= []) of
                            true -> LpM;
                            false -> al_put(LpM, Nm, true)
                        end,
                        case Chg of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                (not (Nm =:= nil orelse Nm =:= []))
                        end
                    )
            end
    end.

% -spec xa_air_r18lp_collect(any(), any(), any(), any(), integer()) -> any().
xa_air_r18lp_collect(Fns, PtwM, BadM, LpM, Rem) ->
    case (Rem =< 0) of
        true -> LpM;
        false ->
            R = xa_air_r18lp_collect_step(Fns, PtwM, BadM, LpM, nil),
            case al_truthy(al_cdr(R)) of
                true -> xa_air_r18lp_collect(Fns, PtwM, BadM, al_car(R), al_wrap((Rem - 1)));
                false -> al_car(R)
            end
    end.

% local
% -spec xa_air_r18al_eqm(any(), list(), integer(), any()) -> any().
xa_air_r18al_eqm(Fn, Blks, Nb, LpM) ->
    Ps = xa_air_fn_params(Fn),
    case ((Nb < 1) orelse
        (Ps =:= nil orelse Ps =:= []) orelse
        (not al_truthy(xa_air_r18lp_hdr_safe_p(Fn, Blks, Nb, LpM)))) of
        true -> #{};
        false ->
            P0nm = xa_air_v_param_name(al_car(Ps)),
            Pm = xa_air_r3lp_scan_blks(Blks, 0, Nb, xa_air_fn_blkidx(Fn), #{}),
            xa_air_r3lp_eq_fix(Blks, Nb, LpM, maps:keys(Pm), Pm, al_put(#{}, P0nm, true), 8)
    end.

% local
% -spec xa_air_r18al_scan_call(string(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_r18al_scan_call(Caller, Eqm, P0lv, HdrOk, As, Vt, AccM) ->
    case ((As =:= nil orelse As =:= []) orelse
        (not (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym')) orelse
        al_null(al_cdr(As))) of
        true -> AccM;
        false ->
            Cnm = al_str(xa_air_v_op_arg1(al_car(As))),
            A0 = al_nth(1, As),
            case (al_truthy(HdrOk) andalso
                (Cnm =:= Caller) andalso
                (xa_air_v_op_tag(A0) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(A0), Eqm)) of
                true -> AccM;
                false ->
                    Anm = case (xa_air_v_op_tag(A0) =:= var) of
                        true -> xa_air_v_op_arg1(A0);
                        false -> ""
                    end,
                    Lv0 = case (al_truthy(HdrOk) andalso (al_len(Anm) > 0)) of
                        true -> xa_air_r9al_len_val(xa_air_v_val_facts(Anm, Vt));
                        false -> -1
                    end,
                    Lv = case (Lv0 >= 0) of
                        true -> Lv0;
                        false ->
                            case (al_truthy(HdrOk) andalso (P0lv >= 0) andalso maps:is_key(Anm, Eqm)) of
                                true -> P0lv;
                                false -> -1
                            end
                    end,
                    xa_air_r9al_merge(AccM, Cnm, Lv)
            end
    end.

% local
% -spec xa_air_r18al_scan_iv(list(), integer(), integer(), string(), any(), integer(), any(), any(), any()) -> any().
xa_air_r18al_scan_iv(Iv, I, N, Caller, Eqm, P0lv, HdrOk, Vt, AccM) ->
    case (I >= N) of
        true -> AccM;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            xa_air_r18al_scan_iv(
                Iv,
                al_wrap((I + 1)),
                N,
                Caller,
                Eqm,
                P0lv,
                HdrOk,
                Vt,
                case ((Op =:= "call") orelse (Op =:= "call.u")) of
                    true -> xa_air_r18al_scan_call(Caller, Eqm, P0lv, HdrOk, xa_air_inst_args(Ins), Vt, AccM);
                    false -> AccM
                end
            )
    end.

% local
% -spec xa_air_r18al_scan_blks(list(), integer(), integer(), string(), any(), integer(), any(), any(), any()) -> any().
xa_air_r18al_scan_blks(Blks, B, Nb, Caller, Eqm, P0lv, HdrOk, Vt, AccM) ->
    case (B >= Nb) of
        true -> AccM;
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            M1 = xa_air_r18al_scan_iv(Iv, 0, al_len(Iv), Caller, Eqm, P0lv, HdrOk, Vt, AccM),
            M2 = case ((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) of
                true -> xa_air_r18al_scan_call(Caller, Eqm, P0lv, HdrOk, xa_air_term_args(Tm), Vt, M1);
                false -> M1
            end,
            xa_air_r18al_scan_blks(Blks, al_wrap((B + 1)), Nb, Caller, Eqm, P0lv, HdrOk, Vt, M2)
    end.

%% True when runtime helper `sn` is a fixed-length typed-vector element mutator (`rt_fbip_*_vec_set`):
%% always returns a typed vector of the EXACT same runtime length and kind as its arg 0 (never resizes!).
% local
% -spec xa_air_r18al_fbip_set_rt_p(string()) -> boolean().
xa_air_r18al_fbip_set_rt_p(Sn) ->
    ((Sn =:= "rt_fbip_i32_vec_set") orelse
        (Sn =:= "rt_fbip_i64_vec_set") orelse
        (Sn =:= "rt_fbip_f64_vec_set") orelse
        (Sn =:= "rt_fbip_f32_vec_set") orelse
        (Sn =:= "rt_fbip_u8_vec_set")).

%% Extend `eqm` (vars proven same runtime length as `p0nm`) through `lp-m` calls, `rt_fbip_*_vec_set` calls,
%% `l.select`, and non-entry merge block params (used ONLY for `(len-is N)` call-argument propagation, never
%% to relax header-safety `xa-air-r18lp-hdr-safe-p`!).
% local
% -spec xa_air_r18al_leq_iv(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r18al_leq_iv(Iv, I, N, LpresM, Eqm, Chg) ->
    case (I >= N) of
        true -> al_cons(Eqm, Chg);
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Dnm = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            Hit = case (not (Dnm =:= nil orelse Dnm =:= [])) of
                true ->
                    case (not maps:is_key(Dnm, Eqm)) of
                        true ->
                            case (((Op =:= "call") orelse (Op =:= "call.u")) andalso
                                (xa_list_len(As) >= 2) andalso
                                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                                maps:is_key(al_str(xa_air_v_op_arg1(al_car(As))), LpresM) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), Eqm)) of
                                true -> true;
                                false -> case ((Op =:= "call.rt") andalso
                                    (xa_list_len(As) >= 2) andalso
                                    (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                                    al_truthy(xa_air_r18al_fbip_set_rt_p(al_str(xa_air_v_op_arg1(al_car(As))))) andalso
                                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                                    maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), Eqm)) of
                                    true -> true;
                                    false -> case ((Op =:= "l.select") andalso
                                        (xa_list_len(As) =:= 3) andalso
                                        (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                                        maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), Eqm) andalso
                                        (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                                        maps:is_key(xa_air_v_op_arg1(al_nth(2, As)), Eqm)) of
                                        true -> true;
                                        false -> nil
                                    end
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_r18al_leq_iv(
                Iv,
                al_wrap((I + 1)),
                N,
                LpresM,
                case al_truthy(Hit) of
                    true -> al_put(Eqm, Dnm, true);
                    false -> Eqm
                end,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Hit end
            )
    end.

% local
% -spec xa_air_r18al_leq_blks(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r18al_leq_blks(Blks, B, Nb, LpresM, Eqm, Chg) ->
    case (B >= Nb) of
        true -> al_cons(Eqm, Chg);
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            R = xa_air_r18al_leq_iv(Iv, 0, al_len(Iv), LpresM, Eqm, Chg),
            xa_air_r18al_leq_blks(Blks, al_wrap((B + 1)), Nb, LpresM, al_car(R), al_cdr(R))
    end.

% local
xa_air_r18al_pnames(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false -> xa_air_r18al_pnames(al_cdr(Ps), al_put(M, xa_air_v_param_name(al_car(Ps)), true))
    end.

%% Propagate `eqm` ONLY across NON-ENTRY merge block params (`(not (has b0-ps k))`): entry-block params receive
%% external caller arguments not represented in `pm` and must NEVER be equated to `p0nm` via backedges alone!
% local
xa_air_r18al_leq_phis(Pks, Pm, B0Ps, Eqm, Chg) ->
    case (Pks =:= nil orelse Pks =:= []) of
        true -> al_cons(Eqm, Chg);
        false ->
            K = al_car(Pks),
            Eds = maps:get(K, Pm, nil),
            Ok = case (not maps:is_key(K, B0Ps)) of
                true ->
                    case (not maps:is_key(K, Eqm)) of
                        true ->
                            case (is_list(Eds) andalso Eds =/= []) of
                                true ->
                                    xa_air_r18al_eds_ok_p(Eds, K, Eqm);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_r18al_leq_phis(
                al_cdr(Pks),
                Pm,
                B0Ps,
                case al_truthy(Ok) of
                    true -> al_put(Eqm, K, true);
                    false -> Eqm
                end,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Ok end
            )
    end.

% local
% -spec xa_air_r18al_eds_ok_p(any(), string(), any()) -> boolean().
xa_air_r18al_eds_ok_p(Eds, Self, Eqm) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true -> true;
        false -> case ((xa_air_v_op_tag(al_car(Eds)) =:= var) andalso
            al_truthy(begin
                Vn = xa_air_v_op_arg1(al_car(Eds)),
                ((Vn =:= Self) orelse maps:is_key(Vn, Eqm))
            end)) of
            true -> xa_air_r18al_eds_ok_p(al_cdr(Eds), Self, Eqm);
            false -> nil
        end
    end.

% local
% -spec xa_air_r18al_leq_fix(list(), integer(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_r18al_leq_fix(Blks, Nb, LpresM, Pks, Pm, B0Ps, Eqm, Rem) ->
    case (Rem =< 0) of
        true -> Eqm;
        false ->
            R1 = xa_air_r18al_leq_blks(Blks, 0, Nb, LpresM, Eqm, nil),
            R2 = xa_air_r18al_leq_phis(Pks, Pm, B0Ps, al_car(R1), al_cdr(R1)),
            case al_truthy(al_cdr(R2)) of
                true -> xa_air_r18al_leq_fix(Blks, Nb, LpresM, Pks, Pm, B0Ps, al_car(R2), al_wrap((Rem - 1)));
                false -> al_car(R2)
            end
    end.

%% Parallel Jacobi step for `xa-air-r18al-lpres-collect` (monotone least fixed point; exact when `rem >= |fns|`).
% local
xa_air_r18al_lpres_one(T0) ->
    Fn = al_nth(0, T0),
    PtwM = al_nth(1, T0),
    BadM = al_nth(2, T0),
    LpresM = al_nth(3, T0),
    Nm = al_str(xa_air_fn_name(Fn)),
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
            case (not maps:is_key(Nm, LpresM)) of
                true ->
                    case (xa_list_len(xa_air_fn_rets(Fn)) =:= 1) of
                        true ->
                            case (not (P0nm =:= nil orelse P0nm =:= [])) of
                                true ->
                                    xa_air_r18lp_hdr_safe_p_ex(Fn, Blks, Nb, LpresM, true);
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
        true ->
            xa_air_r18al_leq_fix(
                Blks,
                Nb,
                LpresM,
                maps:keys(Pm),
                Pm,
                xa_air_r18al_pnames(Ps0, #{}),
                al_put(#{}, P0nm, true),
                8
            );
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
    case (al_truthy(Ok0) andalso
        al_truthy(B0Ok) andalso
        al_truthy(xa_air_r3lp_blks_ret0_p(Blks, 0, Nb, Nm, LpresM, Eqm))) of
        true -> Nm;
        false -> nil
    end.

% local
xa_air_r18al_lpres_step(Fns, PtwM, BadM, LpresM, Chg) ->
    case ((Chg =:= nil orelse Chg =:= []) andalso (xa_list_len(Fns) >= 8)) of
        true ->
            Rv = pmap_vec(fun xa_air_r18al_lpres_one/1, xa_air_r18lp_collect_mk(Fns, PtwM, BadM, LpresM, nil)),
            xa_air_r18lp_collect_unp(Rv, 0, al_len(Rv), LpresM, nil);
        false ->
            case (Fns =:= nil orelse Fns =:= []) of
                true -> al_cons(LpresM, Chg);
                false ->
                    Nm = xa_air_r18al_lpres_one([al_car(Fns), PtwM, BadM, LpresM]),
                    xa_air_r18al_lpres_step(
                        al_cdr(Fns),
                        PtwM,
                        BadM,
                        case (Nm =:= nil orelse Nm =:= []) of
                            true -> LpresM;
                            false -> al_put(LpresM, Nm, true)
                        end,
                        case Chg of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                (not (Nm =:= nil orelse Nm =:= []))
                        end
                    )
            end
    end.

% local
% -spec xa_air_r18al_lpres_collect(any(), any(), any(), any(), integer()) -> any().
xa_air_r18al_lpres_collect(Fns, PtwM, BadM, LpresM, Rem) ->
    case (Rem =< 0) of
        true -> LpresM;
        false ->
            R = xa_air_r18al_lpres_step(Fns, PtwM, BadM, LpresM, nil),
            case al_truthy(al_cdr(R)) of
                true -> xa_air_r18al_lpres_collect(Fns, PtwM, BadM, al_car(R), al_wrap((Rem - 1)));
                false -> al_car(R)
            end
    end.

% local
xa_air_r18al_scan_fns(Fns, LpresM, DeadM, AccM) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> AccM;
        false ->
            Fn = al_car(Fns),
            Nm = al_str(xa_air_fn_name(Fn)),
            case maps:is_key(Nm, DeadM) of
                true -> xa_air_r18al_scan_fns(al_cdr(Fns), LpresM, DeadM, AccM);
                false ->
                    Ps = xa_air_fn_params(Fn),
                    Blks = xa_air_fn_blocks(Fn),
                    Nb = al_len(Blks),
                    P0lv = case (is_list(Ps) andalso Ps =/= []) of
                        true -> xa_air_r9al_len_val(xa_air_v_param_facts(al_car(Ps)));
                        false -> -1
                    end,
                    HdrOk = case (is_list(Ps) andalso Ps =/= []) of
                        true ->
                            case (Nb >= 1) of
                                true ->
                                    xa_air_r18lp_hdr_safe_p_ex(Fn, Blks, Nb, LpresM, true);
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Eqm = case al_truthy(HdrOk) of
                        true ->
                            P0nm = xa_air_v_param_name(al_car(Ps)),
                            B0Ps = xa_air_r18al_pnames(xa_air_blk_params(al_at(Blks, 0)), #{}),
                            Pm = xa_air_r3lp_scan_blks(Blks, 0, Nb, xa_air_fn_blkidx(Fn), #{}),
                            xa_air_r18al_leq_fix(Blks, Nb, LpresM, maps:keys(Pm), Pm, B0Ps, al_put(#{}, P0nm, true), 8);
                        false -> #{}
                    end,
                    xa_air_r18al_scan_fns(
                        al_cdr(Fns),
                        LpresM,
                        DeadM,
                        xa_air_r18al_scan_blks(
                            Blks,
                            0,
                            Nb,
                            Nm,
                            Eqm,
                            case al_truthy(HdrOk) of
                                true -> P0lv;
                                false -> -1
                            end,
                            HdrOk,
                            xa_air_fn_valtbl(Fn),
                            AccM
                        )
                    )
            end
    end.

%% Collect SSA variable names referenced as operand 0 of `h.refine` in `iv` (cannot be deleted via imm substitution).
% local
% -spec xa_air_r18_href_iv(list(), integer(), integer(), any()) -> any().
xa_air_r18_href_iv(Iv, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Iv, I),
            As = xa_air_inst_args(Ins),
            M1 = case ((al_str(xa_air_inst_op(Ins)) =:= "h.refine") andalso
                (is_list(As) andalso As =/= []) andalso
                (xa_air_v_op_tag(al_car(As)) =:= var)) of
                true -> al_put(M, xa_air_v_op_arg1(al_car(As)), true);
                false -> M
            end,
            xa_air_r18_href_iv(Iv, al_wrap((I + 1)), N, M1)
    end.

%% Collect SSA variable names referenced as operand 0 of `h.refine` across `blks`.
% local
% -spec xa_air_r18_href_blks(list(), integer(), integer(), any()) -> any().
xa_air_r18_href_blks(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            xa_air_r18_href_blks(Blks, al_wrap((B + 1)), Nb, xa_air_r18_href_iv(Iv, 0, al_len(Iv), M))
    end.

%% Fold `(l.load (type i64) v (i 3))` -> `(i lv)` across all `v` in `eqm` (safe under `xa-air-r18lp-hdr-safe-p`).
% local
% -spec xa_air_r18al_fold_iv(list(), integer(), integer(), any(), any(), integer(), any(), any(), any()) -> any().
xa_air_r18al_fold_iv(Iv, I, N, Eqm, HrefM, Lv, SubM, Acc, Chg) ->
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
            Ds = xa_air_inst_dsts(Ins),
            case ((Op =:= "l.load") andalso
                (xa_list_len(As) =:= 3) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (not maps:is_key(xa_air_v_dst_name(al_car(Ds)), HrefM)) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), Eqm) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, As)) =:= 3)) of
                true ->
                    xa_air_r18al_fold_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Eqm,
                        HrefM,
                        Lv,
                        al_put(SubM, xa_air_v_dst_name(al_car(Ds)), ['imm-i', Lv]),
                        Acc,
                        true
                    );
                false -> xa_air_r18al_fold_iv(Iv, al_wrap((I + 1)), N, Eqm, HrefM, Lv, SubM, al_cons(Ins, Acc), Chg)
            end
    end.

% local
% -spec xa_air_r18al_fold_blks(list(), integer(), integer(), any(), any(), integer(), any(), any(), any()) -> any().
xa_air_r18al_fold_blks(Blks, B, Nb, Eqm, HrefM, Lv, SubM, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            case (not al_truthy(Chg)) of
                true -> Blks;
                false ->
                    Bv = xa_air_list_to_vec(lists:reverse(Acc)),
                    xa_air_opt_apply_subst_blks(Bv, 0, Nb, SubM, nil)
            end;
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_r18al_fold_iv(Iv, 0, al_len(Iv), Eqm, HrefM, Lv, SubM, nil, nil),
            Nbk = case al_truthy(al_nth(2, R)) of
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
            xa_air_r18al_fold_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Eqm,
                HrefM,
                Lv,
                al_nth(1, R),
                al_cons(Nbk, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(2, R) end
            )
    end.

% local
% -spec xa_air_r18al_apply_fn(any(), integer(), any()) -> any().
xa_air_r18al_apply_fn(Fn, Lv, LpM) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    Ps = xa_air_fn_params(Fn),
    case ((Nb < 1) orelse (Ps =:= nil orelse Ps =:= [])) of
        true -> Fn;
        false ->
            P0 = al_car(Ps),
            P0fs = xa_air_v_param_facts(P0),
            B0 = al_at(Blks, 0),
            B0ps = xa_air_blk_params(B0),
            case ((B0ps =:= nil orelse B0ps =:= []) orelse
                (not (xa_air_v_param_name(al_car(B0ps)) =:= xa_air_v_param_name(P0)))) of
                true -> Fn;
                false ->
                    It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                    B0nm = al_str(xa_air_blk_name(B0)),
                    P0nm = xa_air_v_param_name(P0),
                    P0Eds = xa_air_uiv_in_edges(Blks, 0, Nb, B0nm, 0, nil),
                    HasBe = (is_list(P0Eds) andalso P0Eds =/= []),
                    Eqm = xa_air_r18al_eqm(Fn, Blks, Nb, LpM),
                    BeOk = case (not al_truthy(HasBe)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case xa_air_r5ua_param_alias_of(Blks, 0, Nb, B0nm, 0, P0nm, P0nm) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case (al_len(Eqm) > 0) of true -> xa_air_r3lp_eds_in_eqm_p(P0Eds, Eqm); false -> nil end
                            end
                    end,
                    case (maps:is_key(B0nm, It) orelse (not al_truthy(BeOk))) of
                        true -> Fn;
                        false ->
                            Lf = ["len-is", Lv],
                            Np0 = [P0nm, xa_air_v_param_type(P0), al_cons(Lf, P0fs)],
                            Nps = al_cons(Np0, al_cdr(Ps)),
                            Nb0p0 = [P0nm, xa_air_v_param_type(al_car(B0ps)), al_cons(Lf, xa_air_v_param_facts(al_car(B0ps)))],
                            Nb0 = xa_air_mk_blk(
                                0,
                                B0nm,
                                al_cons(Nb0p0, al_cdr(B0ps)),
                                xa_air_blk_insts(B0),
                                xa_air_blk_term(B0),
                                xa_air_blk_attrs(B0)
                            ),
                            Nblks0 = xa_air_r2_apply_edits(Blks, 0, Nb, al_put(#{}, 0, Nb0), nil),
                            Nblks = case (al_len(Eqm) > 0) of
                                true ->
                                    xa_air_r18al_fold_blks(
                                        Nblks0,
                                        0,
                                        Nb,
                                        Eqm,
                                        xa_air_r18_href_blks(Nblks0, 0, Nb, #{}),
                                        Lv,
                                        #{},
                                        nil,
                                        nil
                                    );
                                false -> Nblks0
                            end,
                            Nf0 = xa_air_mk_fn(
                                xa_air_fn_name(Fn),
                                Nps,
                                xa_air_fn_rets(Fn),
                                xa_air_fn_effects(Fn),
                                xa_air_fn_caps(Fn),
                                Nblks,
                                #{},
                                nil,
                                #{},
                                xa_air_fn_attrs(Fn)
                            ),
                            Nf1 = xa_air_opt_rebuild_fn(Nf0, Nblks),
                            case al_truthy(xa_air_ptw_cold_wrap_p(Nf1)) of
                                true -> Nf1;
                                false -> xa_air_opt_r17_post_mod_fn(xa_air_opt_l_cfg_dce(xa_air_opt_r5_stride_bce_fn(xa_air_opt_l_fn_core(xa_air_opt_r6_vec_len_opt_fn_ex(Nf1, LpM)))))
                            end
                    end
            end
    end.

% local
xa_air_r18al_map_fns(Fns, PwfM, LpM, EscM, LenM, Acc, Chg) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> lists:reverse(Acc);
    false -> Fns
end, Chg);
        false ->
            Fn = al_car(Fns),
            Nm = al_str(xa_air_fn_name(Fn)),
            Lv = maps:get(Nm, LenM, nil),
            Ps = xa_air_fn_params(Fn),
            Ok = case (not (Lv =:= nil orelse Lv =:= [])) of
                true ->
                    case (Lv >= 0) of
                        true ->
                            case (not maps:is_key(Nm, EscM)) of
                                true ->
                                    case (not (Nm =:= "main")) of
                                        true ->
                                            case al_truthy(xa_air_opt_loop_enabled_p(Fn)) of
                                                true ->
                                                    case al_truthy(xa_air_r9al_vis_ok_p(xa_air_fn_attrs(Fn), PwfM, Nm)) of
                                                        true ->
                                                            case (is_list(Ps) andalso Ps =/= []) of
                                                                true ->
                                                                    case (al_str(xa_air_v_param_type(al_car(Ps))) =:= "val") of
                                                                        true ->
                                                                            begin
                                                                                Pfs = xa_air_v_param_facts(al_car(Ps)),
                                                                                ((xa_air_r9al_len_val(Pfs) < 0) andalso (not al_null(xa_air_r6m_kind_fact(Pfs))))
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
            Nfn = case al_truthy(Ok) of
                true -> xa_air_r18al_apply_fn(Fn, Lv, LpM);
                false -> Fn
            end,
            xa_air_r18al_map_fns(
                al_cdr(Fns),
                PwfM,
                LpM,
                EscM,
                LenM,
                al_cons(Nfn, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (Nfn =:= Fn)) end
            )
    end.

% local
% -spec xa_air_r18al_rounds(any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_r18al_rounds(Fns, PwfM, LpM, LpresM, EscM, DeadM, Rem) ->
    case (Rem =< 0) of
        true -> Fns;
        false ->
            LenM = xa_air_r18al_scan_fns(Fns, LpresM, DeadM, #{}),
            case (al_len(LenM) =:= 0) of
                true -> Fns;
                false ->
                    R = xa_air_r18al_map_fns(Fns, PwfM, LpM, EscM, LenM, nil, nil),
                    case (not al_truthy(al_cdr(R))) of
                        true -> Fns;
                        false -> xa_air_r18al_rounds(al_car(R), PwfM, LpM, LpresM, EscM, DeadM, al_wrap((Rem - 1)))
                    end
            end
    end.

xa_air_opt_r18_prop_arg_len_fns_data(Fns, PtwM, LpM, DeadM, ModData) ->
    Dref = case (ModData =:= nil orelse ModData =:= []) of
        true -> #{};
        false -> xa_air_ipa2_scan_data(ModData, #{})
    end,
    EscM = xa_air_r9al_esc_fns(Fns, Dref),
    BadM = al_cdr(xa_air_r3lp_scan_c_fns(Fns, #{}, Dref)),
    LpresM = xa_air_r18al_lpres_collect(Fns, PtwM, BadM, LpM, xa_list_len(Fns)),
    Dead2 = xa_air_r9al_dead_priv(Fns, PtwM, xa_air_r7m_ref_fns(Fns, Dref), DeadM),
    xa_air_r18al_rounds(Fns, PtwM, LpM, LpresM, EscM, Dead2, 6).

%% Post-R10 interprocedural `(len-is N)` pass: re-runs `xa-air-r18lp-collect` + `xa-air-opt-r18-prop-arg-len-fns-data`
%% after `r10-thread-hot-ult` & `r13-scale-guard` simplify bounds guards, unlocking `(len-is N)` across mutually calling
%% header-safe `__pwf` functions and their PTW wrappers!
xa_air_opt_r18_post_r10_len_data(Fns, ModData) ->
    Dref = case (ModData =:= nil orelse ModData =:= []) of
        true -> #{};
        false -> xa_air_ipa2_scan_data(ModData, #{})
    end,
    PtwM = xa_air_r3_ptw_twins_map(Fns),
    Bad0 = al_cdr(xa_air_r3lp_scan_c_fns(Fns, #{}, Dref)),
    LpM = xa_air_r18lp_collect(Fns, PtwM, Bad0, #{}, xa_list_len(Fns)),
    DeadM = xa_air_r7m_dead_ptw_map_data(Fns, PtwM, ModData),
    xa_air_opt_r18_prop_arg_len_fns_data(Fns, PtwM, LpM, DeadM, ModData).

% local
xa_air_r18rf_op_rng(Op, Rm) ->
    case (xa_air_v_op_tag(Op) =:= 'imm-i') of
        true -> K = xa_air_v_op_arg1(Op),
        case al_truthy(xa_air_s3_fixnum_p(K)) of
            true -> al_cons(K, K);
            false -> nil
        end;
        false -> case (xa_air_v_op_tag(Op) =:= var) of
            true -> maps:get(xa_air_v_op_arg1(Op), Rm, nil);
            false -> nil
        end
    end.

% local
xa_air_r18rf_range_fact(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Fs)) andalso
            (al_str(al_car(al_car(Fs))) =:= "range") andalso
            (xa_list_len(al_car(Fs)) =:= 3) andalso
            al_truthy(xa_air_s3_fixnum_p(al_nth(1, al_car(Fs)))) andalso
            al_truthy(xa_air_s3_fixnum_p(al_nth(2, al_car(Fs)))) andalso
            (al_nth(1, al_car(Fs)) =< al_nth(2, al_car(Fs)))) of
            true -> al_cons(al_nth(1, al_car(Fs)), al_nth(2, al_car(Fs)));
            false -> xa_air_r18rf_range_fact(al_cdr(Fs))
        end
    end.

% local
xa_air_r18rf_seed_params(Ps, Rm) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Rm;
        false ->
            P = al_car(Ps),
            Pnm = xa_air_v_param_name(P),
            Pty = al_str(xa_air_v_param_type(P)),
            R = case (Pty =:= "i64") of
                true -> xa_air_r18rf_range_fact(xa_air_v_param_facts(P));
                false -> nil
            end,
            xa_air_r18rf_seed_params(
                al_cdr(Ps),
                case (is_list(R) andalso R =/= []) of
                    true -> al_put(Rm, Pnm, R);
                    false -> Rm
                end
            )
    end.

%% Recognize exact non-negative Granlund-Montgomery signed remainder `x - q * d` (`2 <= d <= 65536`, non-pow2):
%% verifies `(M, s) == (xa-air-opt-sdiv-magic d)` and `0 <= lo(x) <= hi(x) <= 2^50` -> exact range `[0, d - 1]`.
% local
% -spec xa_air_r18rf_srem_d(string(), string(), any(), any()) -> integer().
xa_air_r18rf_srem_d(Xnm, Qdnm, DefM, Rm) ->
    Xr = maps:get(Xnm, Rm, nil),
    Qdi = maps:get(Qdnm, DefM, nil),
    case ((Xr =:= nil orelse Xr =:= []) orelse
        (al_car(Xr) < 0) orelse
        (al_cdr(Xr) > 1125899906842624) orelse
        (Qdi =:= nil orelse Qdi =:= []) orelse
        (not (al_str(xa_air_inst_op(Qdi)) =:= "l.mul"))) of
        true -> -1;
        false ->
            Qas = xa_air_inst_args(Qdi),
            case (not ((xa_list_len(Qas) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, Qas)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Qas)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Qas)))))) of
                true -> -1;
                false ->
                    D = xa_air_v_op_arg1(al_nth(1, Qas)),
                    Qnm = xa_air_v_op_arg1(al_nth(0, Qas)),
                    case ((D < 2) orelse (D > 65536) orelse (xa_air_opt_u64_pow2_exp(D) >= 1)) of
                        true -> -1;
                        false ->
                            Mg = xa_air_opt_sdiv_magic(D),
                            S = al_car(Mg),
                            Ms = xa_air_opt_i64_wrap(al_cdr(Mg)),
                            Qi = maps:get(Qnm, DefM, nil),
                            V1nm = case (S =:= 0) of
                                true -> Qnm;
                                false -> case ((not (Qi =:= nil orelse Qi =:= [])) andalso
                                    (al_str(xa_air_inst_op(Qi)) =:= "l.sar") andalso
                                    (xa_list_len(xa_air_inst_args(Qi)) =:= 2) andalso
                                    (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(Qi))) =:= var) andalso
                                    (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Qi))) =:= 'imm-i') andalso
                                    (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Qi))) =:= S)) of
                                    true -> xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Qi)));
                                    false -> nil
                                end
                            end,
                            V1i = case (V1nm =:= nil orelse V1nm =:= []) of
                                true -> nil;
                                false -> maps:get(V1nm, DefM, nil)
                            end,
                            V0nm = case (V1nm =:= nil orelse V1nm =:= []) of
                                true -> nil;
                                false -> case (Ms >= 0) of
                                    true -> V1nm;
                                    false -> case ((not (V1i =:= nil orelse V1i =:= [])) andalso
                                        (al_str(xa_air_inst_op(V1i)) =:= "l.add") andalso
                                        (xa_list_len(xa_air_inst_args(V1i)) =:= 2) andalso
                                        (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(V1i))) =:= var) andalso
                                        (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(V1i))) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(V1i))) =:= Xnm)) of
                                        true -> xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(V1i)));
                                        false -> nil
                                    end
                                end
                            end,
                            V0i = case (V0nm =:= nil orelse V0nm =:= []) of
                                true -> nil;
                                false -> maps:get(V0nm, DefM, nil)
                            end,
                            case ((not (V0i =:= nil orelse V0i =:= [])) andalso
                                (al_str(xa_air_inst_op(V0i)) =:= "l.mulh") andalso
                                (xa_list_len(xa_air_inst_args(V0i)) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(V0i))) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(V0i))) =:= Xnm) andalso
                                (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(V0i))) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(V0i))) =:= Ms)) of
                                true -> D;
                                false -> -1
                            end
                    end
            end
    end.

% local
% -spec xa_air_r18rf_inst_rng(string(), any(), any(), any(), any()) -> any().
xa_air_r18rf_inst_rng(Op, As, Vt, DefM, Rm) ->
    case ((Op =:= "l.and") andalso
        (xa_list_len(As) =:= 2) andalso
        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
        (xa_air_v_op_arg1(al_nth(1, As)) >= 0)) of
        true -> al_cons(0, xa_air_v_op_arg1(al_nth(1, As)));
        false -> case ((Op =:= "l.sar") andalso
            (xa_list_len(As) =:= 2) andalso
            (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
            true -> R0 = xa_air_r18rf_op_rng(al_nth(0, As), Rm),
            S = xa_air_v_op_arg1(al_nth(1, As)),
            case ((is_list(R0) andalso R0 =/= []) andalso (S >= 0) andalso (S =< 63)) of
                true -> al_cons((al_car(R0) bsr (S band 63)), (al_cdr(R0) bsr (S band 63)));
                false -> nil
            end;
            false -> case ((Op =:= "l.shl") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
                true -> R0_1 = xa_air_r18rf_op_rng(al_nth(0, As), Rm),
                S_1 = xa_air_v_op_arg1(al_nth(1, As)),
                case ((is_list(R0_1) andalso R0_1 =/= []) andalso
                    (S_1 >= 0) andalso
                    (S_1 =< 3) andalso
                    (al_car(R0_1) >= -144115188075855872) andalso
                    (al_cdr(R0_1) =< 144115188075855871)) of
                    true -> al_cons(al_wrap((al_car(R0_1) bsl (S_1 band 63))), al_wrap((al_cdr(R0_1) bsl (S_1 band 63))));
                    false -> nil
                end;
                false -> case ((Op =:= "l.add") andalso (xa_list_len(As) =:= 2)) of
                    true -> R0_2 = xa_air_r18rf_op_rng(al_nth(0, As), Rm),
                    R1 = xa_air_r18rf_op_rng(al_nth(1, As), Rm),
                    case ((is_list(R0_2) andalso R0_2 =/= []) andalso
                        (is_list(R1) andalso R1 =/= []) andalso
                        (al_car(R0_2) >= -288230376151711744) andalso
                        (al_cdr(R0_2) =< 288230376151711743) andalso
                        (al_car(R1) >= -288230376151711744) andalso
                        (al_cdr(R1) =< 288230376151711743)) of
                        true -> al_cons(al_wrap((al_car(R0_2) + al_car(R1))), al_wrap((al_cdr(R0_2) + al_cdr(R1))));
                        false -> nil
                    end;
                    false -> case ((Op =:= "l.sub") andalso (xa_list_len(As) =:= 2)) of
                        true -> D = case ((xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                            true -> xa_air_r18rf_srem_d(xa_air_v_op_arg1(al_nth(0, As)), xa_air_v_op_arg1(al_nth(1, As)), DefM, Rm);
                            false -> -1
                        end,
                        case (D > 0) of
                            true -> al_cons(0, al_wrap((D - 1)));
                            false ->
                                R0_3 = xa_air_r18rf_op_rng(al_nth(0, As), Rm),
                                R1_1 = xa_air_r18rf_op_rng(al_nth(1, As), Rm),
                                case ((is_list(R0_3) andalso R0_3 =/= []) andalso
                                    (is_list(R1_1) andalso R1_1 =/= []) andalso
                                    (al_car(R0_3) >= -288230376151711744) andalso
                                    (al_cdr(R0_3) =< 288230376151711743) andalso
                                    (al_car(R1_1) >= -288230376151711744) andalso
                                    (al_cdr(R1_1) =< 288230376151711743)) of
                                    true -> al_cons(al_wrap((al_car(R0_3) - al_cdr(R1_1))), al_wrap((al_cdr(R0_3) - al_car(R1_1))));
                                    false -> nil
                                end
                        end;
                        false -> case ((Op =:= "l.sext") andalso
                            (xa_list_len(As) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                            (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                            (al_str(xa_air_v_op_type(al_nth(1, As), Vt)) =:= "i32")) of
                            true -> al_cons(-2147483648, 2147483647);
                            false -> case ((Op =:= "l.zext") andalso
                                (xa_list_len(As) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                                (al_str(xa_air_v_op_type(al_nth(1, As), Vt)) =:= "i32")) of
                                true -> al_cons(0, 4294967295);
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

% local
% -spec xa_air_r18rf_fold_iv(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r18rf_fold_iv(Iv, I, N, Vt, DefM, HrefM, Rm, SubM, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Iv
                end,
                Rm,
                SubM,
                Chg
            ];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            OneD = ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                al_null(xa_air_inst_facts(Ins))),
            Dnm = case al_truthy(OneD) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> ""
            end,
            Dty = case al_truthy(OneD) of
                true -> al_str(xa_air_v_dst_type(al_car(Ds)));
                false -> ""
            end,
            Repl = case (not al_truthy(OneD)) of
                true -> nil;
                false -> case ((Op =:= "l.sar") andalso
                    (Dty =:= "i64") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) of
                    true -> Xnm = xa_air_v_op_arg1(al_nth(0, As)),
                    S = xa_air_v_op_arg1(al_nth(1, As)),
                    Xr = maps:get(Xnm, Rm, nil),
                    Xi = maps:get(Xnm, DefM, nil),
                    case ((S =:= 63) andalso (is_list(Xr) andalso Xr =/= []) andalso (al_car(Xr) >= 0)) of
                        true -> ['imm-i', 0];
                        false -> case (al_truthy(xa_air_s3_fixnum_p(S)) andalso
                            (S >= 1) andalso
                            (S =< 3) andalso
                            (not (Xi =:= nil orelse Xi =:= [])) andalso
                            (al_str(xa_air_inst_op(Xi)) =:= "l.shl") andalso
                            (xa_list_len(xa_air_inst_args(Xi)) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(Xi))) =:= var) andalso
                            (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Xi))) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Xi))) =:= S)) of
                            true -> Wnm = xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Xi))),
                            Wr = maps:get(Wnm, Rm, nil),
                            case ((is_list(Wr) andalso Wr =/= []) andalso
                                (al_car(Wr) >= -144115188075855872) andalso
                                (al_cdr(Wr) =< 144115188075855871)) of
                                true -> [var, Wnm];
                                false -> nil
                            end;
                            false -> case (al_truthy(xa_air_s3_fixnum_p(S)) andalso
                                (S >= 1) andalso
                                (S =< 3) andalso
                                (not (Xi =:= nil orelse Xi =:= [])) andalso
                                ((al_str(xa_air_inst_op(Xi)) =:= "l.add") orelse (al_str(xa_air_inst_op(Xi)) =:= "l.sub")) andalso
                                (xa_list_len(xa_air_inst_args(Xi)) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(Xi))) =:= var) andalso
                                (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Xi))) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Xi)))))) of
                                true -> Aop = al_str(xa_air_inst_op(Xi)),
                                Shnm = xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Xi))),
                                K2 = xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Xi))),
                                Msk = al_wrap((al_wrap((1 bsl (S band 63))) - 1)),
                                Shi = maps:get(Shnm, DefM, nil),
                                case (((K2 band Msk) =:= 0) andalso
                                    (K2 >= -1152921504606846976) andalso
                                    (K2 =< 1152921504606846975) andalso
                                    (not (Shi =:= nil orelse Shi =:= [])) andalso
                                    (al_str(xa_air_inst_op(Shi)) =:= "l.shl") andalso
                                    (xa_list_len(xa_air_inst_args(Shi)) =:= 2) andalso
                                    (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(Shi))) =:= var) andalso
                                    (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Shi))) =:= 'imm-i') andalso
                                    (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Shi))) =:= S)) of
                                    true ->
                                        Wnm_1 = xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Shi))),
                                        Wr_1 = maps:get(Wnm_1, Rm, nil),
                                        K = (K2 bsr (S band 63)),
                                        case ((is_list(Wr_1) andalso Wr_1 =/= []) andalso
                                            (al_car(Wr_1) >= -72057594037927936) andalso
                                            (al_cdr(Wr_1) =< 72057594037927935) andalso
                                            (K >= -72057594037927936) andalso
                                            (K =< 72057594037927935)) of
                                            true -> [inst, Aop, [[var, Wnm_1], ['imm-i', K]]];
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                                false -> nil
                            end
                        end
                    end;
                    false -> case ((Op =:= "l.sext") andalso
                        (Dty =:= "i64") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                        (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                        true -> Ti = maps:get(xa_air_v_op_arg1(al_nth(1, As)), DefM, nil),
                        case ((not (Ti =:= nil orelse Ti =:= [])) andalso
                            (al_str(xa_air_inst_op(Ti)) =:= "l.trunc") andalso
                            (xa_list_len(xa_air_inst_args(Ti)) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(Ti))) =:= 'imm-type') andalso
                            (al_str(xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Ti)))) =:= "i32") andalso
                            (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Ti))) =:= var)) of
                            true ->
                                Xnm_1 = xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Ti))),
                                Xr_1 = maps:get(Xnm_1, Rm, nil),
                                case ((is_list(Xr_1) andalso Xr_1 =/= []) andalso
                                    (al_car(Xr_1) >= -2147483648) andalso
                                    (al_cdr(Xr_1) =< 2147483647)) of
                                    true -> [var, Xnm_1];
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case ((Op =:= "l.eq") andalso
                            (Dty =:= "b1") andalso
                            (xa_list_len(As) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                            true -> A0 = xa_air_v_op_arg1(al_nth(0, As)),
                            A1 = xa_air_v_op_arg1(al_nth(1, As)),
                            I0 = maps:get(A0, DefM, nil),
                            R1 = maps:get(A1, Rm, nil),
                            case ((is_list(R1) andalso R1 =/= []) andalso
                                (al_car(R1) >= -2147483648) andalso
                                (al_cdr(R1) =< 2147483647) andalso
                                (not (I0 =:= nil orelse I0 =:= [])) andalso
                                (al_str(xa_air_inst_op(I0)) =:= "l.sext") andalso
                                (xa_list_len(xa_air_inst_args(I0)) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(I0))) =:= var)) of
                                true ->
                                    Ti_1 = maps:get(xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(I0))), DefM, nil),
                                    case ((not (Ti_1 =:= nil orelse Ti_1 =:= [])) andalso
                                        (al_str(xa_air_inst_op(Ti_1)) =:= "l.trunc") andalso
                                        (xa_list_len(xa_air_inst_args(Ti_1)) =:= 2) andalso
                                        (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(Ti_1))) =:= 'imm-type') andalso
                                        (al_str(xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Ti_1)))) =:= "i32") andalso
                                        (al_nth(1, xa_air_inst_args(Ti_1)) =:= [var, A1])) of
                                        true -> 'b1-true';
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                            false -> case (((Op =:= "l.le") orelse (Op =:= "l.ge") orelse (Op =:= "l.lt") orelse (Op =:= "l.ult")) andalso
                                (Dty =:= "b1") andalso
                                (xa_list_len(As) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
                                true -> R0 = maps:get(xa_air_v_op_arg1(al_nth(0, As)), Rm, nil),
                                K_1 = xa_air_v_op_arg1(al_nth(1, As)),
                                case (R0 =:= nil orelse R0 =:= []) of
                                    true -> nil;
                                    false -> case ((Op =:= "l.le") andalso (al_cdr(R0) =< K_1)) of
                                        true -> 'b1-true';
                                        false -> case ((Op =:= "l.ge") andalso (al_car(R0) >= K_1)) of
                                            true -> 'b1-true';
                                            false -> case ((Op =:= "l.lt") andalso (al_car(R0) >= K_1)) of
                                                true -> 'b1-false';
                                                false -> case ((Op =:= "l.ult") andalso (K_1 >= 0) andalso (al_car(R0) >= 0) andalso (al_cdr(R0) < K_1)) of
                                                    true -> 'b1-true';
                                                    false -> nil
                                                end
                                            end
                                        end
                                    end
                                end;
                                false -> nil
                            end
                        end
                    end
                end
            end,
            case ((Repl =:= 'b1-true') orelse (Repl =:= 'b1-false')) of
                true -> Ni = xa_air_mk_inst(
                    Ds,
                    "l.eq",
                    case (Repl =:= 'b1-true') of
                        true -> [['imm-i', 0], ['imm-i', 0]];
                        false -> [['imm-i', 0], ['imm-i', 1]]
                    end,
                    nil,
                    xa_air_inst_src(Ins),
                    nil
                ),
                xa_air_r18rf_fold_iv(Iv, al_wrap((I + 1)), N, Vt, DefM, HrefM, Rm, SubM, al_cons(Ni, Acc), true);
                false -> case ((is_list(Repl) andalso Repl =/= []) andalso (al_car(Repl) =:= inst)) of
                    true -> Ni_1 = xa_air_mk_inst(Ds, al_nth(1, Repl), al_nth(2, Repl), nil, xa_air_inst_src(Ins), nil),
                    Nr = xa_air_r18rf_inst_rng(al_nth(1, Repl), al_nth(2, Repl), Vt, DefM, Rm),
                    xa_air_r18rf_fold_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Vt,
                        DefM,
                        HrefM,
                        case (is_list(Nr) andalso Nr =/= []) of
                            true -> al_put(Rm, Dnm, Nr);
                            false -> Rm
                        end,
                        SubM,
                        al_cons(Ni_1, Acc),
                        true
                    );
                    false -> case ((not (Repl =:= nil orelse Repl =:= [])) andalso
                        ((not maps:is_key(Dnm, HrefM)) orelse
                            (xa_air_v_op_tag(xa_air_opt_subst_resolve(Repl, SubM, 0)) =:= var))) of
                        true -> Nr_1 = xa_air_r18rf_op_rng(Repl, Rm),
                        xa_air_r18rf_fold_iv(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            Vt,
                            DefM,
                            HrefM,
                            case (is_list(Nr_1) andalso Nr_1 =/= []) of
                                true -> al_put(Rm, Dnm, Nr_1);
                                false -> Rm
                            end,
                            al_put(SubM, Dnm, Repl),
                            Acc,
                            true
                        );
                        false -> Nr_2 = case (al_truthy(OneD) andalso (Dty =:= "i64")) of
                            true -> xa_air_r18rf_inst_rng(Op, As, Vt, DefM, Rm);
                            false -> nil
                        end,
                        xa_air_r18rf_fold_iv(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            Vt,
                            DefM,
                            HrefM,
                            case (is_list(Nr_2) andalso Nr_2 =/= []) of
                                true -> al_put(Rm, Dnm, Nr_2);
                                false -> Rm
                            end,
                            SubM,
                            al_cons(Ins, Acc),
                            Chg
                        )
                    end
                end
            end
    end.

% local
% -spec xa_air_r18rf_rpo(any(), list(), any(), any(), any(), any(), any(), any(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r18rf_rpo(Rpo, Blks, Bi, PredsM, Idom, Vt, DefM, HrefM, Nb, RmEntry, OutRmM, SubM, Edits, Chg) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [xa_air_r2_apply_edits(Blks, 0, Nb, Edits, nil), SubM, Chg];
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            RmIn = case (B =:= 0) of
                true -> RmEntry;
                false -> xa_air_r20_rf_edge_rm(B, Blks, Bi, PredsM, DefM, Vt, OutRmM, Idom)
            end,
            Rm0 = xa_air_r18rf_seed_params(xa_air_blk_params(Blk), RmIn),
            R = xa_air_r18rf_fold_iv(Iv, 0, al_len(Iv), Vt, DefM, HrefM, Rm0, SubM, nil, nil),
            Bchg = al_nth(3, R),
            Edits1 = case al_truthy(Bchg) of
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
            xa_air_r18rf_rpo(
                al_cdr(Rpo),
                Blks,
                Bi,
                PredsM,
                Idom,
                Vt,
                DefM,
                HrefM,
                Nb,
                RmEntry,
                al_put(OutRmM, B, al_nth(1, R)),
                al_nth(2, R),
                Edits1,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Bchg end
            )
    end.

xa_air_opt_r18_range_fold_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            Vt = xa_air_fn_valtbl(Fn),
            Bi = xa_air_fn_blkidx(Fn),
            Pri = xa_air_opt_blks_pri(Blks, Bi),
            PredsM = al_nth(0, Pri),
            Rpo = al_nth(1, Pri),
            Idom = al_nth(2, Pri),
            case (not (xa_list_len(Rpo) =:= Nb)) of
                true -> Fn;
                false ->
                    DefM = al_nth(0, xa_air_r1_scan_blks(Blks, 0, Nb, #{}, #{}, #{}, #{})),
                    HrefM = xa_air_r18_href_blks(Blks, 0, Nb, #{}),
                    Rm0 = xa_air_r18rf_seed_params(xa_air_fn_params(Fn), #{}),
                    R = xa_air_r18rf_rpo(Rpo, Blks, Bi, PredsM, Idom, Vt, DefM, HrefM, Nb, Rm0, #{}, #{}, #{}, nil),
                    case (not al_truthy(al_nth(2, R))) of
                        true -> Fn;
                        false ->
                            B1 = xa_air_opt_apply_subst_blks(al_nth(0, R), 0, Nb, al_nth(1, R), nil),
                            Nf = xa_air_opt_rebuild_fn(Fn, B1),
                            xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(Nf))
                    end
            end
    end.

%% Match `abs_v = (l.select (l.lt v 0) (l.sub 0 v) v)` (or flipped `(l.ge v 0)`); returns `(cons v neg_v)` or nil.
% local
% -spec xa_air_r18as_match_abs(string(), any()) -> any().
xa_air_r18as_match_abs(Anm, DefM) ->
    Ai = maps:get(Anm, DefM, nil),
    case ((Ai =:= nil orelse Ai =:= []) orelse
        (not (al_str(xa_air_inst_op(Ai)) =:= "l.select")) orelse
        (not (xa_list_len(xa_air_inst_args(Ai)) =:= 3))) of
        true -> nil;
        false ->
            As = xa_air_inst_args(Ai),
            Co = al_nth(0, As),
            To = al_nth(1, As),
            Fo = al_nth(2, As),
            case (not ((xa_air_v_op_tag(Co) =:= var) andalso
                (xa_air_v_op_tag(To) =:= var) andalso
                (xa_air_v_op_tag(Fo) =:= var))) of
                true -> nil;
                false ->
                    Ci = maps:get(xa_air_v_op_arg1(Co), DefM, nil),
                    Cop = case (Ci =:= nil orelse Ci =:= []) of
                        true -> "";
                        false -> al_str(xa_air_inst_op(Ci))
                    end,
                    Cas = case (Ci =:= nil orelse Ci =:= []) of
                        true -> nil;
                        false -> xa_air_inst_args(Ci)
                    end,
                    Tnm = xa_air_v_op_arg1(To),
                    Fnm = xa_air_v_op_arg1(Fo),
                    case (not ((xa_list_len(Cas) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, Cas)) =:= 0))) of
                        true -> nil;
                        false ->
                            Vnm = xa_air_v_op_arg1(al_nth(0, Cas)),
                            Negnm = case ((Cop =:= "l.lt") andalso (Fnm =:= Vnm)) of
                                true -> Tnm;
                                false -> case ((Cop =:= "l.ge") andalso (Tnm =:= Vnm)) of
                                    true -> Fnm;
                                    false -> nil
                                end
                            end,
                            Ni = case (Negnm =:= nil orelse Negnm =:= []) of
                                true -> nil;
                                false -> maps:get(Negnm, DefM, nil)
                            end,
                            case ((not (Ni =:= nil orelse Ni =:= [])) andalso
                                (al_str(xa_air_inst_op(Ni)) =:= "l.sub") andalso
                                (xa_list_len(xa_air_inst_args(Ni)) =:= 2) andalso
                                (al_nth(0, xa_air_inst_args(Ni)) =:= ['imm-i', 0]) andalso
                                (al_nth(1, xa_air_inst_args(Ni)) =:= [var, Vnm])) of
                                true -> al_cons(Vnm, Negnm);
                                false -> nil
                            end
                    end
            end
    end.

% local
% -spec xa_air_r18as_is_neg_of(string(), string(), any()) -> boolean().
xa_air_r18as_is_neg_of(Nnm, Xnm, DefM) ->
    Ni = maps:get(Nnm, DefM, nil),
    ((not (Ni =:= nil orelse Ni =:= [])) andalso
        (al_str(xa_air_inst_op(Ni)) =:= "l.sub") andalso
        (xa_list_len(xa_air_inst_args(Ni)) =:= 2) andalso
        (al_nth(0, xa_air_inst_args(Ni)) =:= ['imm-i', 0]) andalso
        (al_nth(1, xa_air_inst_args(Ni)) =:= [var, Xnm])).

% local
% -spec xa_air_r18as_rw_iv(list(), integer(), integer(), any(), any(), integer(), any(), any()) -> any().
xa_air_r18as_rw_iv(Iv, I, N, DefM, Vt, Fid, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Iv
                end,
                Fid,
                Chg
            ];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            case (not ((Op =:= "l.select") andalso
                (xa_list_len(As) =:= 3) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= var))) of
                true -> xa_air_r18as_rw_iv(Iv, al_wrap((I + 1)), N, DefM, Vt, Fid, al_cons(Ins, Acc), Chg);
                false ->
                    Cnm = xa_air_v_op_arg1(al_nth(0, As)),
                    Tnm = xa_air_v_op_arg1(al_nth(1, As)),
                    Fnm = xa_air_v_op_arg1(al_nth(2, As)),
                    Ci = maps:get(Cnm, DefM, nil),
                    Cop = case (Ci =:= nil orelse Ci =:= []) of
                        true -> "";
                        false -> al_str(xa_air_inst_op(Ci))
                    end,
                    Cas = case (Ci =:= nil orelse Ci =:= []) of
                        true -> nil;
                        false -> xa_air_inst_args(Ci)
                    end,
                    COk = (((Cop =:= "l.ge") orelse (Cop =:= "l.lt")) andalso
                        (xa_list_len(Cas) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                        (al_str(xa_air_v_op_type(al_nth(0, Cas), Vt)) =:= "i64") andalso
                        (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, Cas)) =:= 0)),
                    M1 = case (al_truthy(COk) andalso al_truthy(xa_air_r18as_is_neg_of(Tnm, Fnm, DefM))) of
                        true -> xa_air_r18as_match_abs(Fnm, DefM);
                        false -> nil
                    end,
                    M2 = case (al_truthy(COk) andalso
                        (M1 =:= nil orelse M1 =:= []) andalso
                        al_truthy(xa_air_r18as_is_neg_of(Fnm, Tnm, DefM))) of
                        true -> xa_air_r18as_match_abs(Tnm, DefM);
                        false -> nil
                    end,
                    Mp = case (not (M1 =:= nil orelse M1 =:= [])) of
                        true -> M1;
                        false -> M2
                    end,
                    case (Mp =:= nil orelse Mp =:= []) of
                        true -> xa_air_r18as_rw_iv(Iv, al_wrap((I + 1)), N, DefM, Vt, Fid, al_cons(Ins, Acc), Chg);
                        false ->
                            Ynm = xa_air_v_op_arg1(al_nth(0, Cas)),
                            Vnm = al_car(Mp),
                            Negnm = al_cdr(Mp),
                            NegOnGe = case (not (M1 =:= nil orelse M1 =:= [])) of
                                true -> (Cop =:= "l.ge");
                                false -> (Cop =:= "l.lt")
                            end,
                            Src = xa_air_inst_src(Ins),
                            R1 = xa_air_opt_fresh_var("_r18sx_", Fid, Vt),
                            Xv = al_car(R1),
                            R2 = xa_air_opt_fresh_var("_r18sc_", al_cdr(R1), Vt),
                            Cv = al_car(R2),
                            Ix = xa_air_mk_inst([[Xv, "i64"]], "l.xor", [[var, Ynm], [var, Vnm]], nil, Src, nil),
                            Ic = xa_air_mk_inst(
                                [[Cv, "b1"]],
                                case al_truthy(NegOnGe) of
                                    true -> "l.ge";
                                    false -> "l.lt"
                                end,
                                [[var, Xv], ['imm-i', 0]],
                                nil,
                                Src,
                                nil
                            ),
                            Is = xa_air_mk_inst(Ds, "l.select", [[var, Cv], [var, Negnm], [var, Vnm]], nil, Src, nil),
                            xa_air_r18as_rw_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                DefM,
                                Vt,
                                al_cdr(R2),
                                [Is | [Ic | al_cons(Ix, Acc)]],
                                true
                            )
                    end
            end
    end.

% local
% -spec xa_air_r18as_blks(list(), integer(), integer(), any(), any(), integer(), any(), any()) -> any().
xa_air_r18as_blks(Blks, B, Nb, DefM, Vt, Fid, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blks
end, Chg);
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_r18as_rw_iv(Iv, 0, al_len(Iv), DefM, Vt, Fid, nil, nil),
            Nbk = case al_truthy(al_nth(2, R)) of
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
            xa_air_r18as_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                DefM,
                Vt,
                al_nth(1, R),
                al_cons(Nbk, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(2, R) end
            )
    end.

xa_air_opt_r18_alg_sel_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            Vt = xa_air_fn_valtbl(Fn),
            DefM = al_nth(0, xa_air_r1_scan_blks(Blks, 0, Nb, #{}, #{}, #{}, #{})),
            R = xa_air_r18as_blks(Blks, 0, Nb, DefM, Vt, 0, nil, nil),
            case (not al_truthy(al_cdr(R))) of
                true -> Fn;
                false -> xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, al_car(R)))
            end
    end.

%% Direct AIR-L text wrapper for `xa-air-opt-r18-post-r10-len-data` (tags functions `mod-local` like `xa-air-r7m-dead-ptw-text`).
% -spec xa_air_opt_r18_prop_len_text(string()) -> string().
xa_air_opt_r18_prop_len_text(Txt) ->
    Pr = xa_air_parse_str(Txt),
    case al_null(al_car(Pr)) of
        true -> error(al_cdr(Pr));
        false ->
            M = al_cdr(Pr),
            Fns = xa_air_r7m_tag_ml(xa_air_mod_funcs(M), nil),
            Out = xa_air_opt_r18_post_r10_len_data(Fns, xa_air_mod_data(M)),
            xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(M), xa_air_mod_data(M), Out, xa_air_mod_attrs(M)))
    end.

%% Direct AIR-L text wrapper for `xa-air-opt-r17-post-mod-fn` (used by R17/R18 unit tests).
% -spec xa_air_opt_r17_post_mod_text(string()) -> string().
xa_air_opt_r17_post_mod_text(Txt) ->
    Pr = xa_air_parse_str(Txt),
    case al_null(al_car(Pr)) of
        true -> error(al_cdr(Pr));
        false ->
            M = al_cdr(Pr),
            Fns = xa_air_mod_funcs(M),
            xa_air_print_mod(
                xa_air_mk_mod(
                    xa_air_mod_name(M),
                    xa_air_mod_data(M),
                    xa_air_r17_map_fns(Fns, nil),
                    xa_air_mod_attrs(M)
                )
            )
    end.

% local
xa_air_r17_map_fns(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_r17_map_fns(al_cdr(Fns), al_cons(xa_air_opt_r17_post_mod_fn(al_car(Fns)), Acc))
    end.

xa_air_opt_r17_post_mod_fn(Fn) ->
    case al_truthy(xa_air_ptw_cold_wrap_p(Fn)) of
        true -> Fn;
        false ->
            U0 = xa_air_opt_r17_unroll_const_fn(Fn),
            U1 = case (U0 =:= Fn) of
                true -> Fn;
                false -> xa_air_r2j_loop(U0, 16)
            end,
            U2 = xa_air_opt_r17_untag_select_fn(U1),
            U3 = case (U2 =:= Fn) of
                true -> Fn;
                false -> xa_air_opt_l_cfg_dce(xa_air_opt_r5_stride_bce_fn(xa_air_opt_r6_vec_len_opt_fn(U2)))
            end,
            Rf1 = xa_air_opt_r18_range_fold_fn(U3),
            Mid = xa_air_opt_r17_storex_fwd_fn(xa_air_opt_r22_fn(xa_air_opt_r20_dup_disp_fn(xa_air_opt_r18_alg_sel_fn(xa_air_opt_r17_prom_entry_loop_fn(xa_air_opt_r17_inv_bparam_fn(Rf1)))))),
            Rf2 = case (Mid =:= Rf1) of
                true -> Mid;
                false -> xa_air_opt_r18_range_fold_fn(Mid)
            end,
            xa_air_opt_r19_simd_early_exit_fn(xa_air_opt_r19_sentinel_bce_fn(xa_air_opt_r17_hot_layout_fn(xa_air_opt_r17_stlf_sink_fn(Rf2))))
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

