% [Alien pure view (erlang) | 83 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_v_check_pack/9, xa_air_opt_r16_fixword_i32_p/3, xa_air_opt_r16_fixword_tag0_p/1, xa_air_opt_r16_inl_leaf_pwf_fns/2, xa_air_opt_r16_avx2_divsqrt_fn/1, xa_air_opt_r16_f64_divsqrt_slp_fn/1, xa_air_opt_r16_f64_divsqrt_slp_text/1]).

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
    case ((Rem =< 0) orelse (Budget =< 0) orelse (Nb > 2400)) of
        true -> Fn;
        false ->
            Hit = xa_air_opt_ll_find_site_ex(
                0,
                Nb,
                xa_air_fn_name(Fn),
                xa_air_fn_rets(Fn),
                Ceff,
                Blocks,
                xa_air_fn_valtbl(Fn),
                Cands,
                Budget,
                2600,
                nil
            ),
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

% local
xa_air_r16il_map(Fns, PtwM, Cands, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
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
                true -> xa_air_r16il_loop(Fn, Cands, 24, 1600);
                false -> Fn
            end,
            F2 = case (F1 =:= Fn) of
                true -> Fn;
                false -> xa_air_opt_l_cfg_dce(xa_air_opt_r5_stride_bce_fn(xa_air_opt_r6_vec_len_opt_fn(F1)))
            end,
            xa_air_r16il_map(al_cdr(Fns), PtwM, Cands, al_cons(F2, Acc))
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
        false ->
            case (not maps:is_key(K, Sl)) of
                true -> xa_air_r16ds_calc_move(Iv, al_wrap((K - 1)), I, J, Sl, Um, ExtM, MoveM);
                false ->
                    Ds = xa_air_inst_dsts(al_at(Iv, K)),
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
        false ->
            case (not maps:is_key(K, Sl)) of
                true -> xa_air_r16ds_emit_slice(Iv, al_wrap((K + 1)), J, Sl, MoveM, Vt, Taken, Csub, Acc);
                false ->
                    Ins0 = al_at(Iv, K),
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
        false ->
            case maps:is_key(al_car(Us), Mp) of
                true -> xa_air_r16ds_uses_in_map_p(al_cdr(Us), Mp);
                false -> nil
            end
    end.

% local
% -spec xa_air_r16ds_gcalc_move(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r16ds_gcalc_move(Iv, P, InsPos, Sl, ChM, Um, ExtM, MoveM) ->
    case (P < InsPos) of
        true -> MoveM;
        false ->
            case (not maps:is_key(P, Sl)) of
                true -> xa_air_r16ds_gcalc_move(Iv, al_wrap((P - 1)), InsPos, Sl, ChM, Um, ExtM, MoveM);
                false ->
                    Ds = xa_air_inst_dsts(al_at(Iv, P)),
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
        false ->
            case (not maps:is_key(P, ChM)) of
                true -> xa_air_r16ds_emit_chain_is(Iv, al_wrap((P + 1)), Hi, ChM, Csub, Acc);
                false ->
                    Ins0 = al_at(Iv, P),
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
        false ->
            case maps:is_key(I, DelM) of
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
        false ->
            case (al_car(Us) =< Lim) of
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

%% Collision-free fresh renaming of every SSA var defined in `ps`/`iv` via `xa-air-opt-loop-fresh-blk`!
% local
% -spec xa_air_r16a4_ren_ps(any(), string(), integer(), any(), any(), any(), any()) -> any().
xa_air_r16a4_ren_ps(Ps, Sfx, Idx, Vt, Taken, Sm, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [lists:reverse(Acc), Sm, Taken];
        false ->
            P = al_car(Ps),
            Nm = xa_air_v_param_name(P),
            Nn = xa_air_opt_loop_fresh_blk((Nm ++ Sfx), "", Idx, Vt, Taken),
            xa_air_r16a4_ren_ps(
                al_cdr(Ps),
                Sfx,
                al_wrap((Idx + 1)),
                Vt,
                al_put(Taken, Nn, true),
                al_put(Sm, Nm, [var, Nn]),
                al_cons([Nn, xa_air_v_param_type(P), xa_air_v_param_facts(P)], Acc)
            )
    end.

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
            As1 = xa_air_opt_subst_ops(xa_air_inst_args(Ins), Sm, nil),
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
                    xa_air_inst_facts(Ins),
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
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "opt-size")) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "wproof-body"))) of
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

