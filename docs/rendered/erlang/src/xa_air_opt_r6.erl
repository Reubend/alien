% [Alien pure view (erlang) | 218 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_r9bm_emit/4, xa_air_opt_r9_tail_dup_fn/1, xa_air_opt_r9_untag_mparam_fn/1, xa_air_opt_r9_loadx_fast_fn/1, xa_air_opt_r9_prop_arg_len_fns_data/4, xa_air_opt_r9_prop_arg_len_fns/3, xa_air_r7m_dead_ptw_map_data/3, xa_air_r7m_dead_ptw_map/2, xa_air_opt_r5_post_mod_data/2, xa_air_opt_r5_post_mod/1, xa_air_opt_r10_unbox_fix_mparam_fn/1, xa_air_opt_r10_thread_hot_ult_fn/1, xa_air_opt_r10_sink_edge_alu_fn/1, xa_air_opt_r11_untag_cmp_fn/1, xa_air_opt_r11_i32_sext_shl_fn/1, xa_air_opt_r12_unbox_fix_sel_fn/1, xa_air_opt_r12_unbox_nil_mparam_fn/1, xa_air_opt_r13_scale_guard_fn/1, xa_air_opt_r13_nonneg_ne_neg_fn/1, xa_air_opt_r13_nonneg_ne_neg_text/1, xa_air_opt_r14_dom_untag_fn/1, xa_air_opt_r14_dom_untag_text/1, xa_air_opt_r13_scale_guard_text/1, xa_air_opt_r6_post_fn/1, xa_air_opt_r10_post_mod_fns/2, xa_air_opt_r6_post_r4uf_fn/1, xa_air_opt_r6_post_air_str/1, xa_air_opt_r10_post_air_str/1]).

% local
% -spec xa_air_r9bm_chk(integer(), integer(), integer(), integer(), integer(), any()) -> any().
xa_air_r9bm_chk(R, M, Lut, C, Th, IsUge) ->
    case (R > M) of
        true -> true;
        false ->
            Want = (not (((Lut bsr (R band 63)) band 1) =:= 0)),
            U = (R bxor C),
            Got = case al_truthy(IsUge) of
                true -> (U >= Th);
                false -> (U < Th)
            end,
            case (Want =:= Got) of
                true -> xa_air_r9bm_chk(al_wrap((R + 1)), M, Lut, C, Th, IsUge);
                false -> nil
            end
    end.

% local
% -spec xa_air_r9bm_pop(integer(), integer(), integer(), integer()) -> integer().
xa_air_r9bm_pop(R, M, Lut, Acc) ->
    case (R > M) of
        true -> Acc;
        false ->
            xa_air_r9bm_pop(
                al_wrap((R + 1)),
                M,
                Lut,
                case (not (((Lut bsr (R band 63)) band 1) =:= 0)) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

% local
% -spec xa_air_r9bm_find_c(integer(), integer(), integer(), integer()) -> any().
xa_air_r9bm_find_c(C, M, Lut, Pop) ->
    case (C > M) of
        true -> nil;
        false ->
            ThGe = al_wrap((al_wrap((M + 1)) - Pop)),
            case ((ThGe >= 1) andalso (ThGe =< M) andalso al_truthy(xa_air_r9bm_chk(0, M, Lut, C, ThGe, true))) of
                true -> [C, ThGe, true];
                false -> case ((Pop >= 1) andalso (Pop =< M) andalso al_truthy(xa_air_r9bm_chk(0, M, Lut, C, Pop, nil))) of
                    true -> [C, Pop, nil];
                    false -> xa_air_r9bm_find_c(al_wrap((C + 1)), M, Lut, Pop)
                end
            end
    end.

%% Returns `(cons nc add-is)` emitting either XOR-threshold (2-3 insts) or general shift-LUT (4 insts).
% -spec xa_air_r9bm_emit(any(), integer(), integer(), any()) -> any().
xa_air_r9bm_emit(X, MAll, Lut, Vt) ->
    Pow2m1 = ((MAll >= 1) andalso (MAll =< 30) andalso ((MAll band al_wrap((MAll + 1))) =:= 0)),
    Pop = case al_truthy(Pow2m1) of
        true -> xa_air_r9bm_pop(0, MAll, Lut, 0);
        false -> 0
    end,
    Hit = case (al_truthy(Pow2m1) andalso (Pop >= 1) andalso (Pop =< MAll)) of
        true -> xa_air_r9bm_find_c(0, MAll, Lut, Pop);
        false -> nil
    end,
    N1 = xa_air_opt_loop_fresh_blk("_r7bm_i_", "", 0, Vt, #{}),
    Tk1 = al_put(#{}, N1, true),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true ->
            C = al_nth(0, Hit),
            Th = al_nth(1, Hit),
            IsUge = al_nth(2, Hit),
            Cop = case al_truthy(IsUge) of
                true -> "l.uge";
                false -> "l.ult"
            end,
            case (C =:= 0) of
                true ->
                    Nc = xa_air_opt_loop_fresh_blk("_r7bm_c_", "", 0, Vt, Tk1),
                    [Nc | [
    xa_air_mk_inst([[N1, "i64"]], "l.and", [[var, X], ['imm-i', MAll]], nil, nil, nil),
    xa_air_mk_inst([[Nc, "b1"]], Cop, [[var, N1], ['imm-i', Th]], nil, nil, nil)
]];
                false ->
                    Nx = xa_air_opt_loop_fresh_blk("_r7bm_x_", "", 0, Vt, Tk1),
                    Nc_1 = xa_air_opt_loop_fresh_blk("_r7bm_c_", "", 0, Vt, al_put(Tk1, Nx, true)),
                    [Nc_1 | [
    xa_air_mk_inst([[N1, "i64"]], "l.and", [[var, X], ['imm-i', MAll]], nil, nil, nil),
    xa_air_mk_inst([[Nx, "i64"]], "l.xor", [[var, N1], ['imm-i', C]], nil, nil, nil),
    xa_air_mk_inst([[Nc_1, "b1"]], Cop, [[var, Nx], ['imm-i', Th]], nil, nil, nil)
]]
            end;
        false ->
            N2 = xa_air_opt_loop_fresh_blk("_r7bm_s_", "", 0, Vt, Tk1),
            Tk2 = al_put(Tk1, N2, true),
            N3 = xa_air_opt_loop_fresh_blk("_r7bm_b_", "", 0, Vt, Tk2),
            Tk3 = al_put(Tk2, N3, true),
            Nc_2 = xa_air_opt_loop_fresh_blk("_r7bm_c_", "", 0, Vt, Tk3),
            [Nc_2 | [
    xa_air_mk_inst([[N1, "i64"]], "l.and", [[var, X], ['imm-i', MAll]], nil, nil, nil),
    xa_air_mk_inst([[N2, "i64"]], "l.shr", [['imm-i', Lut], [var, N1]], nil, nil, nil),
    xa_air_mk_inst([[N3, "i64"]], "l.and", [[var, N2], ['imm-i', 1]], nil, nil, nil),
    xa_air_mk_inst([[Nc_2, "b1"]], "l.ne", [[var, N3], ['imm-i', 0]], nil, nil, nil)
]]
    end.

% local
xa_air_r9td_pure_op_p(Op) ->
    ((Op =:= "l.add") orelse
        (Op =:= "l.sub") orelse
        (Op =:= "l.shl") orelse
        (Op =:= "l.shr") orelse
        (Op =:= "l.sar") orelse
        (Op =:= "l.and") orelse
        (Op =:= "l.or") orelse
        (Op =:= "l.xor") orelse
        (Op =:= "l.sext") orelse
        (Op =:= "l.zext") orelse
        (Op =:= "l.trunc") orelse
        (Op =:= "l.val.bits") orelse
        (Op =:= "l.fix.word") orelse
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
        (Op =:= "l.select")).

% local
% -spec xa_air_r9td_insts_ok_p(list(), integer(), integer()) -> any().
xa_air_r9td_insts_ok_p(Iv, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            case (al_truthy(xa_air_r9td_pure_op_p(Op)) andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds))) of
                true -> xa_air_r9td_insts_ok_p(Iv, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

% local
% -spec xa_air_r9td_mark_ext_args(any(), integer(), any(), any()) -> any().
xa_air_r9td_mark_ext_args(As, B, DbM, ExtM) ->
    case (As =:= nil orelse As =:= []) of
        true -> ExtM;
        false ->
            A = al_car(As),
            Tg = xa_air_v_op_tag(A),
            case (Tg =:= var) of
                true -> Db = maps:get(xa_air_v_op_arg1(A), DbM, nil),
                xa_air_r9td_mark_ext_args(
                    al_cdr(As),
                    B,
                    DbM,
                    case ((not (Db =:= nil orelse Db =:= [])) andalso (not (Db =:= B))) of
                        true -> al_put(ExtM, Db, true);
                        false -> ExtM
                    end
                );
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_r9td_mark_ext_args(xa_append_fast(xa_air_v_op_arg2(A), al_cdr(As)), B, DbM, ExtM);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_r9td_mark_ext_args(al_cons(al_nth(2, A), al_cdr(As)), B, DbM, ExtM);
                        false -> xa_air_r9td_mark_ext_args(al_cdr(As), B, DbM, ExtM)
                    end
                end
            end
    end.

%% Mark defining blocks of any SSA names referenced inside fact S-exprs (`len-of`, `len-lin`, etc.) when `db != b`.
% local
% -spec xa_air_r9td_mark_ext_facts(any(), integer(), any(), any()) -> any().
xa_air_r9td_mark_ext_facts(Stk, B, DbM, ExtM) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> ExtM;
        false ->
            X = al_car(Stk),
            R = al_cdr(Stk),
            case (is_list(X) orelse (is_atom(X) andalso (not (X =:= nil orelse X =:= [])))) of
                true -> Db = maps:get(case is_list(X) of
    true -> X;
    false -> al_str(X)
end, DbM, nil),
                xa_air_r9td_mark_ext_facts(
                    R,
                    B,
                    DbM,
                    case ((not (Db =:= nil orelse Db =:= [])) andalso (not (Db =:= B))) of
                        true -> al_put(ExtM, Db, true);
                        false -> ExtM
                    end
                );
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_air_r9td_mark_ext_facts([al_car(X) | al_cons(al_cdr(X), R)], B, DbM, ExtM);
                    false -> xa_air_r9td_mark_ext_facts(R, B, DbM, ExtM)
                end
            end
    end.

%% Mark defining blocks of any SSA names referenced inside block-parameter facts of block `b`.
% local
% -spec xa_air_r9td_mark_ext_pfacts(any(), integer(), any(), any()) -> any().
xa_air_r9td_mark_ext_pfacts(Ps, B, DbM, ExtM) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> ExtM;
        false ->
            xa_air_r9td_mark_ext_pfacts(
                al_cdr(Ps),
                B,
                DbM,
                xa_air_r9td_mark_ext_facts(xa_air_v_param_facts(al_car(Ps)), B, DbM, ExtM)
            )
    end.

% local
% -spec xa_air_r9td_mark_ext_iv(list(), integer(), integer(), integer(), any(), any()) -> any().
xa_air_r9td_mark_ext_iv(Iv, I, N, B, DbM, ExtM) ->
    case (I >= N) of
        true -> ExtM;
        false ->
            Ins = al_at(Iv, I),
            E1 = xa_air_r9td_mark_ext_args(xa_air_inst_args(Ins), B, DbM, ExtM),
            E2 = xa_air_r9td_mark_ext_facts(xa_air_inst_facts(Ins), B, DbM, E1),
            xa_air_r9td_mark_ext_iv(Iv, al_wrap((I + 1)), N, B, DbM, E2)
    end.

% local
% -spec xa_air_r9td_ext_blks(list(), integer(), integer(), any(), any()) -> any().
xa_air_r9td_ext_blks(Blks, B, Nb, DbM, ExtM) ->
    case (B >= Nb) of
        true -> ExtM;
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            E0 = xa_air_r9td_mark_ext_pfacts(xa_air_blk_params(Blk), B, DbM, ExtM),
            E1 = xa_air_r9td_mark_ext_iv(Iv, 0, al_len(Iv), B, DbM, E0),
            Tm = xa_air_blk_term(Blk),
            E2 = case (Tm =:= nil orelse Tm =:= []) of
                true -> E1;
                false -> xa_air_r9td_mark_ext_args(xa_air_term_args(Tm), B, DbM, E1)
            end,
            xa_air_r9td_ext_blks(Blks, al_wrap((B + 1)), Nb, DbM, E2)
    end.

% local
% -spec xa_air_r9td_rpo_pos(any(), integer(), any()) -> any().
xa_air_r9td_rpo_pos(Rpo, K, M) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> M;
        false -> xa_air_r9td_rpo_pos(al_cdr(Rpo), al_wrap((K + 1)), al_put(M, al_car(Rpo), K))
    end.

% local
% -spec xa_air_r9td_lh_ref_p(any(), integer(), any(), list(), any()) -> any().
xa_air_r9td_lh_ref_p(Ref, M, Bi, Blks, RpM) ->
    case (not (xa_air_v_op_tag(Ref) =:= 'blk-ref')) of
        true -> nil;
        false ->
            Ti = maps:get(al_str(xa_air_v_op_arg1(Ref)), Bi, nil),
            case (not (Ti =:= nil orelse Ti =:= [])) of
                true ->
                    case (not (Ti =:= M)) of
                        true ->
                            case xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blks, Ti)), "loop-header") of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    (maps:is_key(Ti, RpM) andalso
                                        maps:is_key(M, RpM) andalso
                                        (maps:get(Ti, RpM, nil) =< maps:get(M, RpM, nil)))
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

% local
% -spec xa_air_r9td_term_ok_p(any(), integer(), any(), list(), any()) -> any().
xa_air_r9td_term_ok_p(Tm, M, Bi, Blks, RpM) ->
    case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false ->
            Top = al_str(xa_air_term_op(Tm)),
            Tas = xa_air_term_args(Tm),
            case ((Top =:= "jump") andalso (xa_list_len(Tas) =:= 1)) of
                true -> xa_air_r9td_lh_ref_p(al_nth(0, Tas), M, Bi, Blks, RpM);
                false -> case ((Top =:= "br") andalso
                    (xa_list_len(Tas) =:= 3) andalso
                    (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                    (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')) of
                    true -> T1 = maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil),
                    T2 = maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil),
                    case (not (T1 =:= nil orelse T1 =:= [])) of
                        true ->
                            case (not (T2 =:= nil orelse T2 =:= [])) of
                                true ->
                                    case (not (T1 =:= M)) of
                                        true ->
                                            case (not (T2 =:= M)) of
                                                true ->
                                                    case xa_air_r9td_lh_ref_p(al_nth(1, Tas), M, Bi, Blks, RpM) of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            xa_air_r9td_lh_ref_p(al_nth(2, Tas), M, Bi, Blks, RpM)
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case (Top =:= "ret") of
                        true -> true;
                        false -> nil
                    end
                end
            end
    end.

%% True when no block parameter name in `ps` is referenced by any relational fact in `frefs`.
% local
xa_air_r9td_ps_clean_p(Ps, Frefs) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case maps:is_key(xa_air_v_param_name(al_car(Ps)), Frefs) of
            true -> nil;
            false -> xa_air_r9td_ps_clean_p(al_cdr(Ps), Frefs)
        end
    end.

%% True when no single-dst instruction in `iv[i..n-1]` is referenced by any relational fact in `frefs`.
% local
% -spec xa_air_r9td_iv_clean_p(list(), integer(), integer(), any()) -> any().
xa_air_r9td_iv_clean_p(Iv, I, N, Frefs) ->
    case (I >= N) of
        true -> true;
        false ->
            D = xa_air_r4_one_dst(al_at(Iv, I)),
            case ((not (D =:= nil orelse D =:= [])) andalso maps:is_key(D, Frefs)) of
                true -> nil;
                false -> xa_air_r9td_iv_clean_p(Iv, al_wrap((I + 1)), N, Frefs)
            end
    end.

% local
% -spec xa_air_r9td_blk_ok_p(list(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r9td_blk_ok_p(Blks, B, Bi, Pc, It, ExtM, RpM, Frefs) ->
    Blk = al_at(Blks, B),
    Ats = xa_air_blk_attrs(Blk),
    Iv = xa_air_blk_insts(Blk),
    Ni = al_len(Iv),
    Bnm = al_str(xa_air_blk_name(Blk)),
    Pv = maps:get(B, Pc, nil),
    case (B > 0) of
        true ->
            case (not (Pv =:= nil orelse Pv =:= [])) of
                true ->
                    case (Pv >= 2) of
                        true ->
                            case (not maps:is_key(Bnm, It)) of
                                true ->
                                    case (not maps:is_key(B, ExtM)) of
                                        true ->
                                            case (not al_truthy(xa_air_v_has_attr_p(Ats, "cold"))) of
                                                true ->
                                                    case (not al_truthy(xa_air_v_has_attr_p(Ats, "pwf-cold"))) of
                                                        true ->
                                                            case (not al_truthy(xa_air_v_has_attr_p(Ats, "handler"))) of
                                                                true ->
                                                                    case (not al_truthy(xa_air_v_has_attr_p(Ats, "loop-header"))) of
                                                                        true ->
                                                                            case (not al_truthy(xa_air_v_has_attr_p(Ats, "lv-avx2"))) of
                                                                                true ->
                                                                                    case (not al_truthy(xa_air_v_has_attr_p(Ats, "lv-wdisp"))) of
                                                                                        true ->
                                                                                            case (not al_truthy(xa_air_v_has_attr_p(Ats, "lv-wfh"))) of
                                                                                                true ->
                                                                                                    case (Ni =< 3) of
                                                                                                        true ->
                                                                                                            case al_truthy(xa_air_r9td_ps_clean_p(xa_air_blk_params(Blk), Frefs)) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xa_air_r9td_iv_clean_p(Iv, 0, Ni, Frefs)) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xa_air_r9td_insts_ok_p(Iv, 0, Ni)) of
                                                                                                                                true ->
                                                                                                                                    xa_air_r9td_term_ok_p(xa_air_blk_term(Blk), B, Bi, Blks, RpM);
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
    end.

% local
% -spec xa_air_r9td_collect_preds(list(), integer(), integer(), integer(), string(), integer(), any(), any()) -> any().
xa_air_r9td_collect_preds(Blks, P, Nb, M, Mnm, Np, Bi, Acc) ->
    case (P >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Blks, P),
            Ats = xa_air_blk_attrs(Blk),
            Tm = xa_air_blk_term(Blk),
            case ((not (P =:= M)) andalso
                (not (Tm =:= nil orelse Tm =:= [])) andalso
                (not al_truthy(xa_air_v_has_attr_p(Ats, "cold"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(Ats, "pwf-cold"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(Ats, "handler"))) andalso
                (al_str(xa_air_term_op(Tm)) =:= "jump") andalso
                (xa_list_len(xa_air_term_args(Tm)) =:= 1) andalso
                al_truthy(begin
                    Ref = al_car(xa_air_term_args(Tm)),
                    ((xa_air_v_op_tag(Ref) =:= 'blk-ref') andalso
                        (al_str(xa_air_v_op_arg1(Ref)) =:= Mnm) andalso
                        (xa_list_len(xa_air_v_op_arg2(Ref)) =:= Np))
                end)) of
                true -> xa_air_r9td_collect_preds(Blks, al_wrap((P + 1)), Nb, M, Mnm, Np, Bi, al_cons(P, Acc));
                false -> xa_air_r9td_collect_preds(Blks, al_wrap((P + 1)), Nb, M, Mnm, Np, Bi, Acc)
            end
    end.

% local
xa_air_r9td_bind_ps(Ps, Args, Sub) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> Sub;
        false ->
            xa_air_r9td_bind_ps(
                al_cdr(Ps),
                al_cdr(Args),
                al_put(Sub, xa_air_v_param_name(al_car(Ps)), al_car(Args))
            )
    end.

% local
% -spec xa_air_r9td_clone_iv(list(), integer(), integer(), string(), any(), any(), any(), any()) -> any().
xa_air_r9td_clone_iv(Iv, I, N, Pfx, Sub, Vt, Tk, Acc) ->
    case (I >= N) of
        true -> [lists:reverse(Acc), Sub, Tk];
        false ->
            Ins = al_at(Iv, I),
            D0 = al_car(xa_air_inst_dsts(Ins)),
            Dnm = xa_air_v_param_name(D0),
            Op = al_str(xa_air_inst_op(Ins)),
            Nnm = xa_air_opt_loop_fresh_blk(Pfx, Dnm, 0, Vt, Tk),
            Tk1 = al_put(Tk, Nnm, true),
            Nas = xa_air_opt_subst_ops(xa_air_inst_args(Ins), Sub, nil),
            Nats = case (Op =:= "l.fix.word") of
                true -> xa_air_inst_attrs(Ins);
                false -> nil
            end,
            Ni = xa_air_mk_inst([[Nnm, xa_air_v_dst_type(D0)]], Op, Nas, nil, xa_air_inst_src(Ins), Nats),
            xa_air_r9td_clone_iv(
                Iv,
                al_wrap((I + 1)),
                N,
                Pfx,
                al_put(Sub, Dnm, [var, Nnm]),
                Vt,
                Tk1,
                al_cons(Ni, Acc)
            )
    end.

% local
% -spec xa_air_r9td_dup_preds(any(), list(), any(), any(), any(), any()) -> any().
xa_air_r9td_dup_preds(Preds, Blks, Mblk, Vt, Tk, Edits) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> al_cons(Edits, Tk);
        false ->
            P = al_car(Preds),
            Pblk = al_at(Blks, P),
            Ptm = xa_air_blk_term(Pblk),
            Jargs = xa_air_v_op_arg2(al_car(xa_air_term_args(Ptm))),
            Sub0 = xa_air_r9td_bind_ps(xa_air_blk_params(Mblk), Jargs, #{}),
            Miv = xa_air_blk_insts(Mblk),
            Pfx = ("_r9td" ++ al_str(P) ++ "_"),
            Cl = xa_air_r9td_clone_iv(Miv, 0, al_len(Miv), Pfx, Sub0, Vt, Tk, nil),
            Cis = al_nth(0, Cl),
            Sub1 = al_nth(1, Cl),
            Tk1 = al_nth(2, Cl),
            Mtm = xa_air_blk_term(Mblk),
            Ntm = xa_air_mk_term(
                xa_air_term_op(Mtm),
                xa_air_opt_subst_ops(xa_air_term_args(Mtm), Sub1, nil),
                xa_air_term_src(Mtm),
                xa_air_term_attrs(Mtm)
            ),
            Piv = xa_air_blk_insts(Pblk),
            Niv = xa_air_list_to_vec(xa_append_fast(lists:reverse(xa_air_opt_gvn_prefix(Piv, 0, al_len(Piv), nil)), Cis)),
            Npblk = xa_air_mk_blk(P, xa_air_blk_name(Pblk), xa_air_blk_params(Pblk), Niv, Ntm, xa_air_blk_attrs(Pblk)),
            xa_air_r9td_dup_preds(al_cdr(Preds), Blks, Mblk, Vt, Tk1, al_put(Edits, P, Npblk))
    end.

% local
% -spec xa_air_r9td_find(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r9td_find(Blks, B, Nb, Bi, Pc, It, ExtM, RpM, Frefs) ->
    case (B >= Nb) of
        true -> nil;
        false -> case (not al_truthy(xa_air_r9td_blk_ok_p(Blks, B, Bi, Pc, It, ExtM, RpM, Frefs))) of
            true -> xa_air_r9td_find(Blks, al_wrap((B + 1)), Nb, Bi, Pc, It, ExtM, RpM, Frefs);
            false -> Mblk = al_at(Blks, B),
            Mnm = al_str(xa_air_blk_name(Mblk)),
            Np = xa_list_len(xa_air_blk_params(Mblk)),
            Preds = xa_air_r9td_collect_preds(Blks, 0, Nb, B, Mnm, Np, Bi, nil),
            K = xa_list_len(Preds),
            case ((K >= 2) andalso (K =< 36)) of
                true -> [B, Preds];
                false -> xa_air_r9td_find(Blks, al_wrap((B + 1)), Nb, Bi, Pc, It, ExtM, RpM, Frefs)
            end
        end
    end.

% local
% -spec xa_air_r9td_rounds(any(), integer()) -> any().
xa_air_r9td_rounds(Fn, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case ((Nb < 4) orelse (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
                true -> Fn;
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    Vt = xa_air_fn_valtbl(Fn),
                    Pri = xa_air_opt_blks_pri(Blks, Bi),
                    Rpo = al_nth(1, Pri),
                    RpM = xa_air_r9td_rpo_pos(Rpo, 0, #{}),
                    Pc = xa_air_opt_l_dp_pred_counts(Blks, 0, Nb, Bi, #{}),
                    It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                    DbM = xa_air_r5ca_def_blks(Blks, 0, Nb, #{}),
                    ExtM = xa_air_r9td_ext_blks(Blks, 0, Nb, DbM, #{}),
                    Frefs = xa_air_uiv_fact_refs(Fn, Blks, 0, Nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(Fn), #{})),
                    Hit = xa_air_r9td_find(Blks, 1, Nb, Bi, Pc, It, ExtM, RpM, Frefs),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> Fn;
                        false ->
                            M = al_nth(0, Hit),
                            Preds = al_nth(1, Hit),
                            Mblk = al_at(Blks, M),
                            Dr = xa_air_r9td_dup_preds(Preds, Blks, Mblk, Vt, #{}, #{}),
                            Nblks = xa_air_r2_apply_edits(Blks, 0, Nb, al_car(Dr), nil),
                            F1 = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, Nblks))),
                            xa_air_r9td_rounds(F1, al_wrap((Rem - 1)))
                    end
            end
    end.

xa_air_opt_r9_tail_dup_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            F1 = xa_air_r9td_rounds(Fn, 4),
            case (F1 =:= Fn) of
                true -> Fn;
                false ->
                    _Th1 = F1,
                    _Th2 = xa_air_opt_r5_untag_affine_fn(_Th1),
                    _Th3 = xa_air_opt_r4_i32_sar3_fn(_Th2),
                    _Th4 = xa_air_opt_r5_cast_addr_fn(_Th3),
                    xa_air_opt_l_cfg_dce(_Th4)
            end
    end.

% local
xa_air_r9um_simple_leaf_p(Node) ->
    ((al_car(Node) =:= imm) orelse (al_car(Node) =:= shl)).

% local
xa_air_r9um_simple_node_p(Node) ->
    case (al_car(Node) =:= imm) of
        true -> true;
        false -> case (al_car(Node) =:= shl) of
            true -> true;
            false -> case (al_car(Node) =:= bin) of
                true -> case al_truthy(xa_air_r9um_simple_leaf_p(al_nth(2, Node))) of
                    true ->
                        xa_air_r9um_simple_leaf_p(al_nth(3, Node));
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

% local
xa_air_r9um_arg_ok_p(A, SwM, UtM) ->
    Tg = xa_air_v_op_tag(A),
    case (Tg =:= 'imm-i') of
        true -> K = xa_air_v_op_arg1(A),
        case al_truthy(xa_air_s3_fixnum_p(K)) of true -> ((K band 7) =:= 0); false -> nil end;
        false -> case (Tg =:= var) of
            true -> V = xa_air_v_op_arg1(A),
            W = maps:get(V, SwM, nil),
            Nd = maps:get(V, UtM, nil),
            case (not (W =:= nil orelse W =:= [])) of
                true ->
                    case (W =< 56) of
                        true ->
                            case (not (Nd =:= nil orelse Nd =:= [])) of
                                true ->
                                    xa_air_r9um_simple_node_p(Nd);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
            false -> nil
        end
    end.

% local
xa_air_r9um_emit_leaf(Node, Vt, Tk) ->
    case (al_car(Node) =:= imm) of
        true -> [['imm-i', al_nth(1, Node)], nil, Tk];
        false ->
            X = al_nth(1, Node),
            K = al_nth(2, Node),
            case (K =:= 3) of
                true -> [[var, X], nil, Tk];
                false ->
                    Nv = xa_air_opt_loop_fresh_blk("_r9um_s_", "", 0, Vt, Tk),
                    Ins = xa_air_mk_inst([[Nv, "i64"]], "l.shl", [[var, X], ['imm-i', al_wrap((K - 3))]], nil, nil, nil),
                    [[var, Nv], [Ins], al_put(Tk, Nv, true)]
            end
    end.

% local
xa_air_r9um_emit_arg(A, UtM, Vt, Tk) ->
    case (xa_air_v_op_tag(A) =:= 'imm-i') of
        true -> [['imm-i', al_div(xa_air_v_op_arg1(A), 8)], nil, Tk];
        false ->
            Nd = maps:get(xa_air_v_op_arg1(A), UtM, nil),
            case (not (al_car(Nd) =:= bin)) of
                true -> xa_air_r9um_emit_leaf(Nd, Vt, Tk);
                false ->
                    E0 = xa_air_r9um_emit_leaf(al_nth(2, Nd), Vt, Tk),
                    E1 = xa_air_r9um_emit_leaf(al_nth(3, Nd), Vt, al_nth(2, E0)),
                    Nv = xa_air_opt_loop_fresh_blk("_r9um_b_", "", 0, Vt, al_nth(2, E1)),
                    Ins = xa_air_mk_inst([[Nv, "i64"]], al_nth(1, Nd), [al_nth(0, E0), al_nth(0, E1)], nil, nil, nil),
                    [
                        [var, Nv],
                        xa_append_fast(al_nth(1, E0), xa_append_fast(al_nth(1, E1), [Ins])),
                        al_put(al_nth(2, E1), Nv, true)
                    ]
            end
    end.

% local
% -spec xa_air_r9um_arg_uses_p(any(), string()) -> any().
xa_air_r9um_arg_uses_p(As, Pnm) ->
    case (As =:= nil orelse As =:= []) of
        true -> nil;
        false ->
            A = al_car(As),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= var) andalso (xa_air_v_op_arg1(A) =:= Pnm)) of
                true -> true;
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_r9um_arg_uses_p(xa_append_fast(xa_air_v_op_arg2(A), al_cdr(As)), Pnm);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_r9um_arg_uses_p(al_cons(al_nth(2, A), al_cdr(As)), Pnm);
                        false -> xa_air_r9um_arg_uses_p(al_cdr(As), Pnm)
                    end
                end
            end
    end.

%% Scan all uses of `pnm`: returns `(list ok sar-cnt cold-blks-map)`.
% local
% -spec xa_air_r9um_scan_uses_iv(list(), integer(), integer(), integer(), any(), string(), integer(), any(), any()) -> any().
xa_air_r9um_scan_uses_iv(Iv, I, N, B, ColdP, Pnm, Sc, CbM, Frefs) ->
    case (I >= N) of
        true -> [true, Sc, CbM];
        false ->
            Ins = al_at(Iv, I),
            As = xa_air_inst_args(Ins),
            case (not al_truthy(xa_air_r9um_arg_uses_p(As, Pnm))) of
                true -> xa_air_r9um_scan_uses_iv(Iv, al_wrap((I + 1)), N, B, ColdP, Pnm, Sc, CbM, Frefs);
                false ->
                    Op = al_str(xa_air_inst_op(Ins)),
                    D = xa_air_r4_one_dst(Ins),
                    case ((Op =:= "l.sar") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (not (D =:= nil orelse D =:= [])) andalso
                        al_null(xa_air_inst_facts(Ins)) andalso
                        (not maps:is_key(D, Frefs)) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, As)) =:= Pnm) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                        true -> xa_air_r9um_scan_uses_iv(Iv, al_wrap((I + 1)), N, B, ColdP, Pnm, al_wrap((Sc + 1)), CbM, Frefs);
                        false -> case (al_truthy(ColdP) andalso
                            (not ((Op =:= "l.sar") andalso
                                (xa_list_len(As) =:= 2) andalso
                                (not (D =:= nil orelse D =:= [])) andalso
                                al_null(xa_air_inst_facts(Ins)) andalso
                                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(0, As)) =:= Pnm) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)))) of
                            true -> xa_air_r9um_scan_uses_iv(Iv, al_wrap((I + 1)), N, B, ColdP, Pnm, Sc, al_put(CbM, B, true), Frefs);
                            false -> [nil, 0, CbM]
                        end
                    end
            end
    end.

% local
% -spec xa_air_r9um_scan_uses_blks(list(), integer(), integer(), string(), integer(), any(), any()) -> any().
xa_air_r9um_scan_uses_blks(Blks, B, Nb, Pnm, Sc, CbM, Frefs) ->
    case (B >= Nb) of
        true -> [true, Sc, CbM];
        false ->
            Blk = al_at(Blks, B),
            Ats = xa_air_blk_attrs(Blk),
            ColdP = case xa_air_v_has_attr_p(Ats, "cold") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_v_has_attr_p(Ats, "pwf-cold")
            end,
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_r9um_scan_uses_iv(Iv, 0, al_len(Iv), B, ColdP, Pnm, Sc, CbM, Frefs),
            case (not al_truthy(al_nth(0, R))) of
                true -> R;
                false ->
                    Tm = xa_air_blk_term(Blk),
                    THit = case (not (Tm =:= nil orelse Tm =:= [])) of
                        true ->
                            xa_air_r9um_arg_uses_p(xa_air_term_args(Tm), Pnm);
                        false -> nil
                    end,
                    case (al_truthy(THit) andalso (not al_truthy(ColdP))) of
                        true -> [nil, 0, CbM];
                        false ->
                            xa_air_r9um_scan_uses_blks(
                                Blks,
                                al_wrap((B + 1)),
                                Nb,
                                Pnm,
                                al_nth(1, R),
                                case al_truthy(THit) of
                                    true -> al_put(al_nth(2, R), B, true);
                                    false -> al_nth(2, R)
                                end,
                                Frefs
                            )
                    end
            end
    end.

% local
% -spec xa_air_r9um_check_ref(any(), string(), integer(), any(), any(), integer()) -> integer().
xa_air_r9um_check_ref(Ref, Mnm, Pidx, SwM, UtM, Ec) ->
    case ((xa_air_v_op_tag(Ref) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(Ref)) =:= Mnm)) of
        true ->
            Jargs = xa_air_v_op_arg2(Ref),
            case ((Pidx < xa_list_len(Jargs)) andalso
                al_truthy(xa_air_r9um_arg_ok_p(al_nth(Pidx, Jargs), SwM, UtM))) of
                true -> al_wrap((Ec + 1));
                false -> -1
            end;
        false -> Ec
    end.

% local
% -spec xa_air_r9um_refs_blk_p(any(), string()) -> any().
xa_air_r9um_refs_blk_p(As, Mnm) ->
    case (As =:= nil orelse As =:= []) of
        true -> nil;
        false ->
            A = al_car(As),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(A)) =:= Mnm)) of
                true -> true;
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_r9um_refs_blk_p(al_cons(al_nth(2, A), al_cdr(As)), Mnm);
                    false -> xa_air_r9um_refs_blk_p(al_cdr(As), Mnm)
                end
            end
    end.

%% Check ALL incoming edges to `mnm` across `blks`: returns edge count (> 0) if all OK, else -1.
%% Rejects self-edges (`b == mb`) and any non-jump/br terminator that mentions `mnm`.
% local
% -spec xa_air_r9um_check_edges(list(), integer(), integer(), integer(), string(), integer(), any(), any(), integer()) -> integer().
xa_air_r9um_check_edges(Blks, B, Nb, Mb, Mnm, Pidx, SwM, UtM, Ec) ->
    case (B >= Nb) of
        true -> Ec;
        false ->
            Tm = xa_air_blk_term(al_at(Blks, B)),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> xa_air_r9um_check_edges(Blks, al_wrap((B + 1)), Nb, Mb, Mnm, Pidx, SwM, UtM, Ec);
                false ->
                    Top = al_str(xa_air_term_op(Tm)),
                    Tas = xa_air_term_args(Tm),
                    case ((B =:= Mb) andalso al_truthy(xa_air_r9um_refs_blk_p(Tas, Mnm))) of
                        true -> -1;
                        false -> case ((Top =:= "jump") andalso (xa_list_len(Tas) =:= 1)) of
                            true -> E1 = xa_air_r9um_check_ref(al_nth(0, Tas), Mnm, Pidx, SwM, UtM, Ec),
                            case (E1 < 0) of
                                true -> -1;
                                false -> xa_air_r9um_check_edges(Blks, al_wrap((B + 1)), Nb, Mb, Mnm, Pidx, SwM, UtM, E1)
                            end;
                            false -> case ((Top =:= "br") andalso (xa_list_len(Tas) =:= 3)) of
                                true -> E1_1 = xa_air_r9um_check_ref(al_nth(1, Tas), Mnm, Pidx, SwM, UtM, Ec),
                                E2 = case (E1_1 < 0) of
                                    true -> -1;
                                    false -> xa_air_r9um_check_ref(al_nth(2, Tas), Mnm, Pidx, SwM, UtM, E1_1)
                                end,
                                case (E2 < 0) of
                                    true -> -1;
                                    false -> xa_air_r9um_check_edges(Blks, al_wrap((B + 1)), Nb, Mb, Mnm, Pidx, SwM, UtM, E2)
                                end;
                                false -> case al_truthy(xa_air_r9um_refs_blk_p(Tas, Mnm)) of
                                    true -> -1;
                                    false -> xa_air_r9um_check_edges(Blks, al_wrap((B + 1)), Nb, Mb, Mnm, Pidx, SwM, UtM, Ec)
                                end
                            end
                        end
                    end
            end
    end.

% local
% -spec xa_air_r9um_find_param(any(), integer(), integer(), string(), list(), integer(), any(), any(), any()) -> any().
xa_air_r9um_find_param(Ps, Idx, B, Mnm, Blks, Nb, SwM, UtM, Frefs) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false ->
            P = al_car(Ps),
            Pnm = xa_air_v_param_name(P),
            Pty = al_str(xa_air_v_param_type(P)),
            Pfs = xa_air_v_param_facts(P),
            case ((Pty =:= "i64") andalso (Pfs =:= nil orelse Pfs =:= []) andalso (not maps:is_key(Pnm, Frefs))) of
                true ->
                    Ec = xa_air_r9um_check_edges(Blks, 0, Nb, B, Mnm, Idx, SwM, UtM, 0),
                    case (Ec >= 2) of
                        true ->
                            Ur = xa_air_r9um_scan_uses_blks(Blks, 0, Nb, Pnm, 0, #{}, Frefs),
                            case (al_truthy(al_nth(0, Ur)) andalso (al_nth(1, Ur) >= 1)) of
                                true -> [B, Mnm, Idx, Pnm, al_nth(2, Ur)];
                                false -> xa_air_r9um_find_param(al_cdr(Ps), al_wrap((Idx + 1)), B, Mnm, Blks, Nb, SwM, UtM, Frefs)
                            end;
                        false -> xa_air_r9um_find_param(al_cdr(Ps), al_wrap((Idx + 1)), B, Mnm, Blks, Nb, SwM, UtM, Frefs)
                    end;
                false -> xa_air_r9um_find_param(al_cdr(Ps), al_wrap((Idx + 1)), B, Mnm, Blks, Nb, SwM, UtM, Frefs)
            end
    end.

% local
% -spec xa_air_r9um_find(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r9um_find(Blks, B, Nb, Pc, It, SwM, UtM, Frefs) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blks, B),
            Ats = xa_air_blk_attrs(Blk),
            Bnm = al_str(xa_air_blk_name(Blk)),
            Pv = maps:get(B, Pc, nil),
            case ((B > 0) andalso
                (not (Pv =:= nil orelse Pv =:= [])) andalso
                (Pv >= 2) andalso
                (not maps:is_key(Bnm, It)) andalso
                (not al_truthy(xa_air_v_has_attr_p(Ats, "handler"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(Ats, "loop-header"))) andalso
                al_pairp(xa_air_blk_params(Blk))) of
                true ->
                    Hit = xa_air_r9um_find_param(xa_air_blk_params(Blk), 0, B, Bnm, Blks, Nb, SwM, UtM, Frefs),
                    case (not (Hit =:= nil orelse Hit =:= [])) of
                        true -> Hit;
                        false -> xa_air_r9um_find(Blks, al_wrap((B + 1)), Nb, Pc, It, SwM, UtM, Frefs)
                    end;
                false -> xa_air_r9um_find(Blks, al_wrap((B + 1)), Nb, Pc, It, SwM, UtM, Frefs)
            end
    end.

% local
% -spec xa_air_r9um_set_nth(any(), integer(), any(), integer(), any()) -> any().
xa_air_r9um_set_nth(Xs, I, Nv, K, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_r9um_set_nth(
                al_cdr(Xs),
                I,
                Nv,
                al_wrap((K + 1)),
                al_cons(case (K =:= I) of
                    true -> Nv;
                    false -> al_car(Xs)
                end, Acc)
            )
    end.

% local
% -spec xa_air_r9um_rw_ref(any(), string(), integer(), any(), any(), any()) -> any().
xa_air_r9um_rw_ref(Ref, Mnm, Pidx, UtM, Vt, Tk) ->
    case ((xa_air_v_op_tag(Ref) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(Ref)) =:= Mnm)) of
        true ->
            Jargs = xa_air_v_op_arg2(Ref),
            Em = xa_air_r9um_emit_arg(al_nth(Pidx, Jargs), UtM, Vt, Tk),
            Nj = xa_air_r9um_set_nth(Jargs, Pidx, al_nth(0, Em), 0, nil),
            [['blk-ref', xa_air_v_op_arg1(Ref), Nj], al_nth(1, Em), al_nth(2, Em)];
        false -> [Ref, nil, Tk]
    end.

% local
% -spec xa_air_r9um_rw_sar_iv(list(), integer(), integer(), string(), any(), any()) -> any().
xa_air_r9um_rw_sar_iv(Iv, I, N, Pnm, SubM, Acc) ->
    case (I >= N) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), SubM);
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                (Op =:= "l.sar") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, As)) =:= Pnm) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                true -> xa_air_r9um_rw_sar_iv(Iv, al_wrap((I + 1)), N, Pnm, al_put(SubM, D, [var, Pnm]), Acc);
                false -> xa_air_r9um_rw_sar_iv(Iv, al_wrap((I + 1)), N, Pnm, SubM, al_cons(Ins, Acc))
            end
    end.

% local
% -spec xa_air_r9um_rw_blks(list(), integer(), integer(), string(), integer(), string(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r9um_rw_blks(Blks, B, Nb, Mnm, Pidx, Pnm, CbM, UtM, Vt, Tk, SubM, Acc) ->
    case (B >= Nb) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), SubM);
        false ->
            Blk = al_at(Blks, B),
            Iv0 = xa_air_blk_insts(Blk),
            Sr = xa_air_r9um_rw_sar_iv(Iv0, 0, al_len(Iv0), Pnm, SubM, nil),
            Iv1 = al_car(Sr),
            Sub1 = al_cdr(Sr),
            Tm0 = xa_air_blk_term(Blk),
            Er = case (Tm0 =:= nil orelse Tm0 =:= []) of
                true -> [Tm0, nil, Tk];
                false ->
                    Top = al_str(xa_air_term_op(Tm0)),
                    Tas = xa_air_term_args(Tm0),
                    case ((Top =:= "jump") andalso (xa_list_len(Tas) =:= 1)) of
                        true -> R0 = xa_air_r9um_rw_ref(al_nth(0, Tas), Mnm, Pidx, UtM, Vt, Tk),
                        [
                            xa_air_mk_term(Top, [al_nth(0, R0)], xa_air_term_src(Tm0), xa_air_term_attrs(Tm0)),
                            al_nth(1, R0),
                            al_nth(2, R0)
                        ];
                        false -> case ((Top =:= "br") andalso (xa_list_len(Tas) =:= 3)) of
                            true -> R1 = xa_air_r9um_rw_ref(al_nth(1, Tas), Mnm, Pidx, UtM, Vt, Tk),
                            R2 = xa_air_r9um_rw_ref(al_nth(2, Tas), Mnm, Pidx, UtM, Vt, al_nth(2, R1)),
                            [
                                xa_air_mk_term(
                                    Top,
                                    [al_nth(0, Tas), al_nth(0, R1), al_nth(0, R2)],
                                    xa_air_term_src(Tm0),
                                    xa_air_term_attrs(Tm0)
                                ),
                                xa_append_fast(al_nth(1, R1), al_nth(1, R2)),
                                al_nth(2, R2)
                            ];
                            false -> [Tm0, nil, Tk]
                        end
                    end
            end,
            Tm1 = al_nth(0, Er),
            AddEnd = al_nth(1, Er),
            Tk1 = al_nth(2, Er),
            Iv2 = case (AddEnd =:= nil orelse AddEnd =:= []) of
                true -> Iv1;
                false -> xa_air_list_to_vec(xa_append_fast(lists:reverse(xa_air_opt_gvn_prefix(Iv1, 0, al_len(Iv1), nil)), AddEnd))
            end,
            case (not maps:is_key(B, CbM)) of
                true ->
                    xa_air_r9um_rw_blks(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Mnm,
                        Pidx,
                        Pnm,
                        CbM,
                        UtM,
                        Vt,
                        Tk1,
                        Sub1,
                        al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), xa_air_blk_params(Blk), Iv2, Tm1, xa_air_blk_attrs(Blk)), Acc)
                    );
                false ->
                    Rt = xa_air_opt_loop_fresh_blk("_r9um_rt_", "", 0, Vt, Tk1),
                    Tk2 = al_put(Tk1, Rt, true),
                    Csub = al_put(#{}, Pnm, [var, Rt]),
                    Rti = xa_air_mk_inst([[Rt, "i64"]], "l.shl", [[var, Pnm], ['imm-i', 3]], nil, nil, nil),
                    Iv3 = xa_air_r2rl_sub_insts(Iv2, Csub),
                    Iv4 = xa_air_list_to_vec(al_cons(Rti, lists:reverse(xa_air_opt_gvn_prefix(Iv3, 0, al_len(Iv3), nil)))),
                    Tm2 = case (Tm1 =:= nil orelse Tm1 =:= []) of
                        true -> nil;
                        false ->
                            xa_air_mk_term(
                                xa_air_term_op(Tm1),
                                xa_air_opt_subst_ops(xa_air_term_args(Tm1), Csub, nil),
                                xa_air_term_src(Tm1),
                                xa_air_term_attrs(Tm1)
                            )
                    end,
                    xa_air_r9um_rw_blks(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Mnm,
                        Pidx,
                        Pnm,
                        CbM,
                        UtM,
                        Vt,
                        Tk2,
                        Sub1,
                        al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), xa_air_blk_params(Blk), Iv4, Tm2, xa_air_blk_attrs(Blk)), Acc)
                    )
            end
    end.

% local
% -spec xa_air_r9um_rounds(any(), integer()) -> any().
xa_air_r9um_rounds(Fn, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case ((Nb < 3) orelse (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
                true -> Fn;
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    Vt = xa_air_fn_valtbl(Fn),
                    Pri = xa_air_opt_blks_pri(Blks, Bi),
                    Rpo = al_nth(1, Pri),
                    case (not (xa_list_len(Rpo) =:= Nb)) of
                        true -> Fn;
                        false ->
                            Pc = xa_air_opt_l_dp_pred_counts(Blks, 0, Nb, Bi, #{}),
                            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                            Sc = xa_air_r5ua_scan_rpo(Rpo, Blks, Vt, #{}, #{}, #{}, #{}),
                            SwM = al_nth(0, Sc),
                            UtM = al_nth(1, Sc),
                            Frefs = xa_air_uiv_fact_refs(Fn, Blks, 0, Nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(Fn), #{})),
                            Hit = xa_air_r9um_find(Blks, 1, Nb, Pc, It, SwM, UtM, Frefs),
                            case (Hit =:= nil orelse Hit =:= []) of
                                true -> Fn;
                                false ->
                                    Mnm = al_nth(1, Hit),
                                    Pidx = al_nth(2, Hit),
                                    Pnm = al_nth(3, Hit),
                                    CbM = al_nth(4, Hit),
                                    Rr = xa_air_r9um_rw_blks(Blks, 0, Nb, Mnm, Pidx, Pnm, CbM, UtM, Vt, #{}, #{}, nil),
                                    B1 = al_car(Rr),
                                    SubM = al_cdr(Rr),
                                    B2 = case (al_len(SubM) =:= 0) of
                                        true -> B1;
                                        false -> xa_air_r5_sub_blks(B1, 0, Nb, SubM, nil)
                                    end,
                                    F1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, B2)),
                                    xa_air_r9um_rounds(F1, al_wrap((Rem - 1)))
                            end
                    end
            end
    end.

xa_air_opt_r9_untag_mparam_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            F1 = xa_air_r9um_rounds(Fn, 6),
            case (F1 =:= Fn) of
                true -> Fn;
                false -> xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(F1))
            end
    end.

% local
% -spec xa_air_r9lf_scan_add_iv(list(), integer(), integer(), any()) -> any().
xa_air_r9lf_scan_add_iv(Iv, I, N, Am) ->
    case (I >= N) of
        true -> Am;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso (Op =:= "l.add") andalso (xa_list_len(As) =:= 2)) of
                true ->
                    A0 = al_nth(0, As),
                    A1 = al_nth(1, As),
                    K = case ((xa_air_v_op_tag(A0) =:= var) andalso
                        (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A1)))) of
                        true -> xa_air_v_op_arg1(A1);
                        false -> case ((xa_air_v_op_tag(A1) =:= var) andalso
                            (xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A0)))) of
                            true -> xa_air_v_op_arg1(A0);
                            false -> 0
                        end
                    end,
                    xa_air_r9lf_scan_add_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        case ((not (K =:= 0)) andalso (K >= -268435456) andalso (K =< 268435455)) of
                            true -> al_put(Am, D, K);
                            false -> Am
                        end
                    );
                false -> xa_air_r9lf_scan_add_iv(Iv, al_wrap((I + 1)), N, Am)
            end
    end.

% local
% -spec xa_air_r9lf_scan_add_blks(list(), integer(), integer(), any()) -> any().
xa_air_r9lf_scan_add_blks(Blks, B, Nb, Am) ->
    case (B >= Nb) of
        true -> Am;
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            xa_air_r9lf_scan_add_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                xa_air_r9lf_scan_add_iv(Iv, 0, al_len(Iv), Am)
            )
    end.

% local
% -spec xa_air_r9lf_find(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r9lf_find(Blks, B, Nb, Bi, Pc, It, UcM, Am, Frefs) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blks, B),
            Bats = xa_air_blk_attrs(Blk),
            Tm = xa_air_blk_term(Blk),
            case ((Tm =:= nil orelse Tm =:= []) orelse
                al_truthy(xa_air_v_has_attr_p(Bats, "cold")) orelse
                al_truthy(xa_air_v_has_attr_p(Bats, "pwf-cold")) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
                (not (xa_list_len(xa_air_term_args(Tm)) =:= 3))) of
                true -> xa_air_r9lf_find(Blks, al_wrap((B + 1)), Nb, Bi, Pc, It, UcM, Am, Frefs);
                false ->
                    Tas = xa_air_term_args(Tm),
                    Tr = al_nth(1, Tas),
                    Fr = al_nth(2, Tas),
                    case (not ((xa_air_v_op_tag(Tr) =:= 'blk-ref') andalso
                        (xa_air_v_op_tag(Fr) =:= 'blk-ref') andalso
                        (xa_list_len(xa_air_v_op_arg2(Tr)) =:= 1) andalso
                        al_null(xa_air_v_op_arg2(Fr)))) of
                        true -> xa_air_r9lf_find(Blks, al_wrap((B + 1)), Nb, Bi, Pc, It, UcM, Am, Frefs);
                        false ->
                            IdxOp = al_car(xa_air_v_op_arg2(Tr)),
                            Fnm = al_str(xa_air_v_op_arg1(Tr)),
                            Snm = al_str(xa_air_v_op_arg1(Fr)),
                            Fi = maps:get(Fnm, Bi, nil),
                            Si = maps:get(Snm, Bi, nil),
                            case ((not (xa_air_v_op_tag(IdxOp) =:= var)) orelse
                                (not maps:is_key(xa_air_v_op_arg1(IdxOp), Am)) orelse
                                (Fi =:= nil orelse Fi =:= []) orelse
                                (Si =:= nil orelse Si =:= []) orelse
                                (not (Si =:= al_wrap((B + 1)))) orelse
                                (not (Fi =:= al_wrap((B + 2)))) orelse
                                (not (maps:get(Fi, Pc, nil) =:= 2)) orelse
                                (not (maps:get(Si, Pc, nil) =:= 1)) orelse
                                maps:is_key(Fnm, It) orelse
                                maps:is_key(Snm, It)) of
                                true -> xa_air_r9lf_find(Blks, al_wrap((B + 1)), Nb, Bi, Pc, It, UcM, Am, Frefs);
                                false ->
                                    Fblk = al_at(Blks, Fi),
                                    Sblk = al_at(Blks, Si),
                                    Fats = xa_air_blk_attrs(Fblk),
                                    Sats = xa_air_blk_attrs(Sblk),
                                    Fps = xa_air_blk_params(Fblk),
                                    Fiv = xa_air_blk_insts(Fblk),
                                    Stm = xa_air_blk_term(Sblk),
                                    case (al_truthy(xa_air_v_has_attr_p(Sats, "cold")) andalso
                                        (not al_truthy(xa_air_v_has_attr_p(Fats, "cold"))) andalso
                                        (not al_truthy(xa_air_v_has_attr_p(Fats, "pwf-cold"))) andalso
                                        (not al_truthy(xa_air_v_has_attr_p(Fats, "loop-header"))) andalso
                                        (not al_truthy(xa_air_v_has_attr_p(Fats, "handler"))) andalso
                                        (not al_truthy(xa_air_v_has_attr_p(Fats, "lv-avx2"))) andalso
                                        (not al_truthy(xa_air_v_has_attr_p(Fats, "lv-wdisp"))) andalso
                                        (not al_truthy(xa_air_v_has_attr_p(Fats, "lv-wfh"))) andalso
                                        (not al_truthy(xa_air_v_has_attr_p(Sats, "handler"))) andalso
                                        (xa_list_len(Fps) =:= 1) andalso
                                        (al_str(xa_air_v_param_type(al_car(Fps))) =:= "i64") andalso
                                        al_null(xa_air_v_param_facts(al_car(Fps))) andalso
                                        (not maps:is_key(xa_air_v_param_name(al_car(Fps)), Frefs)) andalso
                                        (al_len(Fiv) >= 1) andalso
                                        (not (Stm =:= nil orelse Stm =:= [])) andalso
                                        (al_str(xa_air_term_op(Stm)) =:= "br") andalso
                                        (xa_list_len(xa_air_term_args(Stm)) =:= 3) andalso
                                        al_truthy(begin
                                            Str1 = al_nth(1, xa_air_term_args(Stm)),
                                            Str2 = al_nth(2, xa_air_term_args(Stm)),
                                            ((xa_air_v_op_tag(Str1) =:= 'blk-ref') andalso
                                                (al_str(xa_air_v_op_arg1(Str1)) =:= Fnm) andalso
                                                (xa_list_len(xa_air_v_op_arg2(Str1)) =:= 1) andalso
                                                (not ((xa_air_v_op_tag(Str2) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(Str2)) =:= Fnm))))
                                        end) andalso
                                        al_truthy(begin
                                            Pnm = xa_air_v_param_name(al_car(Fps)),
                                            Ld = al_at(Fiv, 0),
                                            Las = xa_air_inst_args(Ld),
                                            Ldst = xa_air_r4_one_dst(Ld),
                                            case (not (Ldst =:= nil orelse Ldst =:= [])) of
                                                true ->
                                                    case al_null(xa_air_inst_facts(Ld)) of
                                                        true ->
                                                            case (al_str(xa_air_inst_op(Ld)) =:= "l.loadx") of
                                                                true ->
                                                                    case (xa_list_len(Las) =:= 5) of
                                                                        true ->
                                                                            case (maps:get(Pnm, UcM, nil) =:= 1) of
                                                                                true ->
                                                                                    case (xa_air_v_op_tag(al_nth(2, Las)) =:= var) of
                                                                                        true ->
                                                                                            case (xa_air_v_op_arg1(al_nth(2, Las)) =:= Pnm) of
                                                                                                true ->
                                                                                                    case (not ((xa_air_v_op_tag(al_nth(1, Las)) =:= var) andalso (xa_air_v_op_arg1(al_nth(1, Las)) =:= Pnm))) of
                                                                                                        true ->
                                                                                                            case (xa_air_v_op_tag(al_nth(3, Las)) =:= 'imm-i') of
                                                                                                                true ->
                                                                                                                    case (xa_air_v_op_tag(al_nth(4, Las)) =:= 'imm-i') of
                                                                                                                        true ->
                                                                                                                            begin
                                                                                                                                Sc = xa_air_v_op_arg1(al_nth(3, Las)),
                                                                                                                                D0 = xa_air_v_op_arg1(al_nth(4, Las)),
                                                                                                                                K = maps:get(xa_air_v_op_arg1(IdxOp), Am, nil),
                                                                                                                                D2 = al_wrap((D0 + al_wrap((K * Sc)))),
                                                                                                                                (((Sc =:= 1) orelse (Sc =:= 2) orelse (Sc =:= 4) orelse (Sc =:= 8)) andalso
                                                                                                                                    (D2 >= -2147483648) andalso
                                                                                                                                    (D2 =< 2147483647))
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
                                            end
                                        end)) of
                                        true ->
                                            Ld_1 = al_at(Fiv, 0),
                                            Ldst_1 = xa_air_r4_one_dst(Ld_1),
                                            HasSx = case (al_len(Fiv) >= 2) of
                                                true ->
                                                    case (maps:get(Ldst_1, UcM, nil) =:= 1) of
                                                        true ->
                                                            case (not maps:is_key(Ldst_1, Frefs)) of
                                                                true ->
                                                                    begin
                                                                        S1 = al_at(Fiv, 1),
                                                                        Sas = xa_air_inst_args(S1),
                                                                        ((not al_null(xa_air_r4_one_dst(S1))) andalso
                                                                            al_null(xa_air_inst_facts(S1)) andalso
                                                                            ((al_str(xa_air_inst_op(S1)) =:= "l.sext") orelse (al_str(xa_air_inst_op(S1)) =:= "l.zext")) andalso
                                                                            (xa_list_len(Sas) =:= 2) andalso
                                                                            (xa_air_v_op_tag(al_nth(1, Sas)) =:= var) andalso
                                                                            (xa_air_v_op_arg1(al_nth(1, Sas)) =:= Ldst_1))
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end,
                                            [B, Fi, Si, IdxOp, HasSx];
                                        false -> xa_air_r9lf_find(Blks, al_wrap((B + 1)), Nb, Bi, Pc, It, UcM, Am, Frefs)
                                    end
                            end
                    end
            end
    end.

% local
% -spec xa_air_r9lf_rounds(any(), integer()) -> any().
xa_air_r9lf_rounds(Fn, Rem) ->
    case (Rem =< 0) of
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
                    UcM = xa_air_r5_uc_blks(Blks, 0, Nb, #{}),
                    Am = xa_air_r9lf_scan_add_blks(Blks, 0, Nb, #{}),
                    Frefs = xa_air_uiv_fact_refs(Fn, Blks, 0, Nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(Fn), #{})),
                    Hit = xa_air_r9lf_find(Blks, 0, Nb, Bi, Pc, It, UcM, Am, Frefs),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> Fn;
                        false ->
                            B = al_nth(0, Hit),
                            Fi = al_nth(1, Hit),
                            Si = al_nth(2, Hit),
                            IdxOp = al_nth(3, Hit),
                            HasSx = al_nth(4, Hit),
                            Bblk = al_at(Blks, B),
                            Fblk = al_at(Blks, Fi),
                            Sblk = al_at(Blks, Si),
                            Fnm = al_str(xa_air_blk_name(Fblk)),
                            Fiv = xa_air_blk_insts(Fblk),
                            Ld = al_at(Fiv, 0),
                            Ld0 = al_car(xa_air_inst_dsts(Ld)),
                            Vty0 = xa_air_v_dst_type(Ld0),
                            Las = xa_air_inst_args(Ld),
                            Sx = case al_truthy(HasSx) of
                                true -> al_at(Fiv, 1);
                                false -> nil
                            end,
                            OutD0 = case al_truthy(HasSx) of
                                true -> al_car(xa_air_inst_dsts(Sx));
                                false -> Ld0
                            end,
                            OutNm = xa_air_v_param_name(OutD0),
                            OutTy = xa_air_v_dst_type(OutD0),
                            Stm = xa_air_blk_term(Sblk),
                            Stas = xa_air_term_args(Stm),
                            Idx2Op = al_car(xa_air_v_op_arg2(al_nth(1, Stas))),
                            Btm = xa_air_blk_term(Bblk),
                            Btas = xa_air_term_args(Btm),
                            Ffnm = xa_air_opt_loop_fresh_blk("_r9lf_f_", Fnm, 0, Bi, #{}),
                            Sonm = xa_air_opt_loop_fresh_blk("_r9lf_s_", Fnm, 0, Bi, al_put(#{}, Ffnm, true)),
                            Vf = xa_air_opt_loop_fresh_blk("_r9lv_f_", "", 0, Vt, #{}),
                            Tk1 = al_put(#{}, Vf, true),
                            Vs = xa_air_opt_loop_fresh_blk("_r9lv_s_", "", 0, Vt, Tk1),
                            Tk2 = al_put(Tk1, Vs, true),
                            Xf = case al_truthy(HasSx) of
                                true -> xa_air_opt_loop_fresh_blk("_r9lx_f_", "", 0, Vt, Tk2);
                                false -> Vf
                            end,
                            Tk3 = case al_truthy(HasSx) of
                                true -> al_put(Tk2, Xf, true);
                                false -> Tk2
                            end,
                            Xs = case al_truthy(HasSx) of
                                true -> xa_air_opt_loop_fresh_blk("_r9lx_s_", "", 0, Vt, Tk3);
                                false -> Vs
                            end,
                            Ldf = xa_air_mk_inst(
                                [[Vf, Vty0]],
                                "l.loadx",
                                [al_nth(0, Las), al_nth(1, Las), IdxOp, al_nth(3, Las), al_nth(4, Las)],
                                nil,
                                xa_air_inst_src(Ld),
                                xa_air_inst_attrs(Ld)
                            ),
                            Lds = xa_air_mk_inst(
                                [[Vs, Vty0]],
                                "l.loadx",
                                [al_nth(0, Las), al_nth(1, Las), Idx2Op, al_nth(3, Las), al_nth(4, Las)],
                                nil,
                                xa_air_inst_src(Ld),
                                xa_air_inst_attrs(Ld)
                            ),
                            FfIs = case al_truthy(HasSx) of
                                true ->
                                    [
                                        Ldf,
                                        xa_air_mk_inst(
                                            [[Xf, OutTy]],
                                            xa_air_inst_op(Sx),
                                            [al_nth(0, xa_air_inst_args(Sx)), [var, Vf]],
                                            nil,
                                            xa_air_inst_src(Sx),
                                            xa_air_inst_attrs(Sx)
                                        )
                                    ];
                                false -> [Ldf]
                            end,
                            SoIs = case al_truthy(HasSx) of
                                true ->
                                    [
                                        Lds,
                                        xa_air_mk_inst(
                                            [[Xs, OutTy]],
                                            xa_air_inst_op(Sx),
                                            [al_nth(0, xa_air_inst_args(Sx)), [var, Vs]],
                                            nil,
                                            xa_air_inst_src(Sx),
                                            xa_air_inst_attrs(Sx)
                                        )
                                    ];
                                false -> [Lds]
                            end,
                            Nbtm = xa_air_mk_term(
                                "br",
                                [al_nth(0, Btas), ['blk-ref', Ffnm, nil], al_nth(2, Btas)],
                                xa_air_term_src(Btm),
                                xa_air_term_attrs(Btm)
                            ),
                            Nstm = xa_air_mk_term(
                                "br",
                                [al_nth(0, Stas), ['blk-ref', Sonm, nil], al_nth(2, Stas)],
                                xa_air_term_src(Stm),
                                xa_air_term_attrs(Stm)
                            ),
                            Nbblk = xa_air_mk_blk(
                                B,
                                xa_air_blk_name(Bblk),
                                xa_air_blk_params(Bblk),
                                xa_air_blk_insts(Bblk),
                                Nbtm,
                                xa_air_blk_attrs(Bblk)
                            ),
                            Nsblk = xa_air_mk_blk(
                                Nb,
                                xa_air_blk_name(Sblk),
                                xa_air_blk_params(Sblk),
                                xa_air_blk_insts(Sblk),
                                Nstm,
                                xa_air_blk_attrs(Sblk)
                            ),
                            DropK = case al_truthy(HasSx) of
                                true -> 2;
                                false -> 1
                            end,
                            Nfiv = xa_air_list_to_vec(lists:reverse(xa_air_opt_gvn_prefix(Fiv, DropK, al_len(Fiv), nil))),
                            Nfblk = xa_air_mk_blk(
                                Fi,
                                xa_air_blk_name(Fblk),
                                [[OutNm, OutTy, nil]],
                                Nfiv,
                                xa_air_blk_term(Fblk),
                                xa_air_blk_attrs(Fblk)
                            ),
                            Ffblk = xa_air_mk_blk(
                                Si,
                                Ffnm,
                                nil,
                                xa_air_list_to_vec(FfIs),
                                xa_air_mk_term("jump", [['blk-ref', Fnm, [[var, Xf]]]], xa_air_inst_src(Ld), nil),
                                nil
                            ),
                            Soblk = xa_air_mk_blk(
                                al_wrap((Nb + 1)),
                                Sonm,
                                nil,
                                xa_air_list_to_vec(SoIs),
                                xa_air_mk_term("jump", [['blk-ref', Fnm, [[var, Xs]]]], xa_air_inst_src(Ld), nil),
                                xa_air_blk_attrs(Sblk)
                            ),
                            Eds = al_put(al_put(al_put(#{}, B, Nbblk), Fi, Nfblk), Si, Ffblk),
                            B1 = xa_air_r2_apply_edits(Blks, 0, Nb, Eds, nil),
                            B2 = xa_air_list_to_vec(xa_append_fast(lists:reverse(xa_air_opt_gvn_prefix(B1, 0, Nb, nil)), [Nsblk, Soblk])),
                            xa_air_r9lf_rounds(xa_air_opt_rebuild_fn(Fn, B2), al_wrap((Rem - 1)))
                    end
            end
    end.

xa_air_opt_r9_loadx_fast_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false -> xa_air_r9lf_rounds(Fn, 64)
    end.

% local
xa_air_r9al_esc_ops(Ops, Skip0, M) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> M;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case al_truthy(Skip0) of
                true -> xa_air_r9al_esc_ops(al_cdr(Ops), nil, M);
                false -> case (Tg =:= 'imm-sym') of
                    true -> S = al_str(xa_air_v_op_arg1(A)),
                    Pt = xa_air_wproof_partner(S),
                    M1 = al_put(M, S, true),
                    xa_air_r9al_esc_ops(
                        al_cdr(Ops),
                        nil,
                        case (Pt =:= nil orelse Pt =:= []) of
                            true -> M1;
                            false -> al_put(M1, Pt, true)
                        end
                    );
                    false -> case (Tg =:= 'blk-ref') of
                        true -> xa_air_r9al_esc_ops(xa_append_fast(xa_air_v_op_arg2(A), al_cdr(Ops)), nil, M);
                        false -> case (Tg =:= 'sw-arm') of
                            true -> xa_air_r9al_esc_ops(al_cons(al_nth(2, A), al_cdr(Ops)), nil, M);
                            false -> xa_air_r9al_esc_ops(al_cdr(Ops), nil, M)
                        end
                    end
                end
            end
    end.

% local
% -spec xa_air_r9al_esc_iv(list(), integer(), integer(), any()) -> any().
xa_air_r9al_esc_iv(Iv, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            IsDc = ((Op =:= "call") andalso
                (is_list(As) andalso As =/= []) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym')),
            xa_air_r9al_esc_iv(Iv, al_wrap((I + 1)), N, xa_air_r9al_esc_ops(As, IsDc, M))
    end.

% local
% -spec xa_air_r9al_esc_blks(list(), integer(), integer(), any()) -> any().
xa_air_r9al_esc_blks(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            M1 = xa_air_r9al_esc_iv(Iv, 0, al_len(Iv), M),
            M2 = case (Tm =:= nil orelse Tm =:= []) of
                true -> M1;
                false ->
                    Top = al_str(xa_air_term_op(Tm)),
                    Tas = xa_air_term_args(Tm),
                    IsDt = ((Top =:= "tailcall") andalso
                        (is_list(Tas) andalso Tas =/= []) andalso
                        (xa_air_v_op_tag(al_car(Tas)) =:= 'imm-sym')),
                    xa_air_r9al_esc_ops(Tas, IsDt, M1)
            end,
            xa_air_r9al_esc_blks(Blks, al_wrap((B + 1)), Nb, M2)
    end.

% local
xa_air_r9al_esc_fns(Fns, M) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> M;
        false ->
            Fn = al_car(Fns),
            Blks = xa_air_fn_blocks(Fn),
            xa_air_r9al_esc_fns(al_cdr(Fns), xa_air_r9al_esc_blks(Blks, 0, al_len(Blks), M))
    end.

%% Extract integer `N` (`0 <= N <= 1048576`) from `(len-is N)` in fact list `fs`, else `-1`.
% local
% -spec xa_air_r9al_len_val(any()) -> integer().
xa_air_r9al_len_val(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> -1;
        false -> case (al_pairp(al_car(Fs)) andalso
            (al_str(al_car(al_car(Fs))) =:= "len-is") andalso
            al_pairp(al_cdr(al_car(Fs))) andalso
            al_truthy(xa_air_s3_fixnum_p(al_nth(1, al_car(Fs)))) andalso
            (al_nth(1, al_car(Fs)) >= 0) andalso
            (al_nth(1, al_car(Fs)) =< 1048576)) of
            true -> al_nth(1, al_car(Fs));
            false -> xa_air_r9al_len_val(al_cdr(Fs))
        end
    end.

% local
% -spec xa_air_r9al_merge(any(), string(), integer()) -> any().
xa_air_r9al_merge(AccM, Cnm, Lv) ->
    Old = maps:get(Cnm, AccM, nil),
    case (Old =:= nil orelse Old =:= []) of
        true -> al_put(AccM, Cnm, case (Lv >= 0) of
    true -> Lv;
    false -> -2
end);
        false -> case (Old < 0) of
            true -> AccM;
            false -> case (Old =:= Lv) of
                true -> AccM;
                false -> al_put(AccM, Cnm, -2)
            end
        end
    end.

% local
% -spec xa_air_r9al_scan_call(string(), string(), any(), any(), any()) -> any().
xa_air_r9al_scan_call(Caller, P0nm, As, Vt, AccM) ->
    case ((As =:= nil orelse As =:= []) orelse
        (not (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym')) orelse
        al_null(al_cdr(As))) of
        true -> AccM;
        false ->
            Cnm = al_str(xa_air_v_op_arg1(al_car(As))),
            A0 = al_nth(1, As),
            case ((Cnm =:= Caller) andalso (xa_air_v_op_tag(A0) =:= var) andalso (xa_air_v_op_arg1(A0) =:= P0nm)) of
                true -> AccM;
                false ->
                    Lv = case (xa_air_v_op_tag(A0) =:= var) of
                        true -> xa_air_r9al_len_val(xa_air_v_val_facts(xa_air_v_op_arg1(A0), Vt));
                        false -> -1
                    end,
                    xa_air_r9al_merge(AccM, Cnm, Lv)
            end
    end.

% local
% -spec xa_air_r9al_scan_iv(list(), integer(), integer(), string(), string(), any(), any()) -> any().
xa_air_r9al_scan_iv(Iv, I, N, Caller, P0nm, Vt, AccM) ->
    case (I >= N) of
        true -> AccM;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            xa_air_r9al_scan_iv(
                Iv,
                al_wrap((I + 1)),
                N,
                Caller,
                P0nm,
                Vt,
                case (Op =:= "call") of
                    true -> xa_air_r9al_scan_call(Caller, P0nm, xa_air_inst_args(Ins), Vt, AccM);
                    false -> AccM
                end
            )
    end.

% local
% -spec xa_air_r9al_scan_blks(list(), integer(), integer(), string(), string(), any(), any()) -> any().
xa_air_r9al_scan_blks(Blks, B, Nb, Caller, P0nm, Vt, AccM) ->
    case (B >= Nb) of
        true -> AccM;
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            M1 = xa_air_r9al_scan_iv(Iv, 0, al_len(Iv), Caller, P0nm, Vt, AccM),
            M2 = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "tailcall")) of
                true -> xa_air_r9al_scan_call(Caller, P0nm, xa_air_term_args(Tm), Vt, M1);
                false -> M1
            end,
            xa_air_r9al_scan_blks(Blks, al_wrap((B + 1)), Nb, Caller, P0nm, Vt, M2)
    end.

% local
xa_air_r9al_scan_fns(Fns, DeadM, AccM) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> AccM;
        false ->
            Fn = al_car(Fns),
            Nm = al_str(xa_air_fn_name(Fn)),
            case maps:is_key(Nm, DeadM) of
                true -> xa_air_r9al_scan_fns(al_cdr(Fns), DeadM, AccM);
                false ->
                    Ps = xa_air_fn_params(Fn),
                    P0nm = case (is_list(Ps) andalso Ps =/= []) of
                        true -> xa_air_v_param_name(al_car(Ps));
                        false -> ""
                    end,
                    Blks = xa_air_fn_blocks(Fn),
                    xa_air_r9al_scan_fns(
                        al_cdr(Fns),
                        DeadM,
                        xa_air_r9al_scan_blks(Blks, 0, al_len(Blks), Nm, P0nm, xa_air_fn_valtbl(Fn), AccM)
                    )
            end
    end.

%% Eligible callee: `__pwf` twin in `ptw-m` (`xa-air-r3-ptw-twins-map` maps `<base>__pwf -> t` ONLY for
%% verifier-backed `mod-local`/`closed-world` non-`entry` non-`ffi-export` twins) OR `private`/`mod-local`/`closed-world`
%% non-`entry` non-`ffi-export`, NOT escaped, param 0 has typed-vec `kind` fact and no existing `len-is` fact, and `b0`
%% has 0 incoming CFG edges (`pc[0] <= 2`) or param 0 is unchanged across every backedge to `b0`.
% local
% -spec xa_air_r9al_apply_fn(any(), integer()) -> any().
xa_air_r9al_apply_fn(Fn, Lv) ->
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
                    Pc = xa_air_opt_l_dp_pred_counts(Blks, 0, Nb, xa_air_fn_blkidx(Fn), #{}),
                    It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                    B0nm = al_str(xa_air_blk_name(B0)),
                    P0nm = xa_air_v_param_name(P0),
                    case (maps:is_key(B0nm, It) orelse
                        ((begin
                                C = maps:get(0, Pc, nil),
                                case (C =:= nil orelse C =:= []) of
                                    true -> 0;
                                    false -> C
                                end
                            end > 2) andalso
                            (not al_truthy(xa_air_r5ua_param_alias_of(Blks, 0, Nb, B0nm, 0, P0nm, P0nm))))) of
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
                            Nblks = xa_air_r2_apply_edits(Blks, 0, Nb, al_put(#{}, 0, Nb0), nil),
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
                            xa_air_opt_l_cfg_dce(xa_air_opt_r5_stride_bce_fn(xa_air_opt_r6_vec_len_opt_fn(Nf1)))
                    end
            end
    end.

% local
% -spec xa_air_r9al_vis_ok_p(any(), any(), string()) -> any().
xa_air_r9al_vis_ok_p(At, PwfM, Nm) ->
    case (not al_truthy(xa_air_v_has_attr_p(At, "entry"))) of
        true ->
            case (not al_truthy(xa_air_v_has_attr_p(At, "ffi-export"))) of
                true ->
                    case (not al_truthy(xa_air_v_has_attr_p(At, "wproof-body"))) of
                        true ->
                            case (not al_truthy(xa_air_v_has_attr_p(At, "isr"))) of
                                true ->
                                    case (not al_truthy(xa_air_v_has_attr_p(At, "no-tc"))) of
                                        true ->
                                            case (not al_truthy(xa_air_v_has_attr_p(At, "noguard"))) of
                                                true ->
                                                    case maps:is_key(Nm, PwfM) of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            case xa_air_v_has_attr_p(At, "private") of
                                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                _ ->
                                                                    case xa_air_v_has_attr_p(At, "mod-local") of
                                                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                                        _ ->
                                                                            xa_air_v_has_attr_p(At, "closed-world")
                                                                    end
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
xa_air_r9al_map_fns(Fns, PwfM, EscM, LenM, Acc, Chg) ->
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
                true -> xa_air_r9al_apply_fn(Fn, Lv);
                false -> Fn
            end,
            xa_air_r9al_map_fns(
                al_cdr(Fns),
                PwfM,
                EscM,
                LenM,
                al_cons(Nfn, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (Nfn =:= Fn)) end
            )
    end.

% local
% -spec xa_air_r9al_rounds(any(), any(), any(), any(), integer()) -> any().
xa_air_r9al_rounds(Fns, PwfM, EscM, DeadM, Rem) ->
    case (Rem =< 0) of
        true -> Fns;
        false ->
            LenM = xa_air_r9al_scan_fns(Fns, DeadM, #{}),
            case (al_len(LenM) =:= 0) of
                true -> Fns;
                false ->
                    R = xa_air_r9al_map_fns(Fns, PwfM, EscM, LenM, nil, nil),
                    case (not al_truthy(al_cdr(R))) of
                        true -> Fns;
                        false -> xa_air_r9al_rounds(al_car(R), PwfM, EscM, DeadM, al_wrap((Rem - 1)))
                    end
            end
    end.

% local
xa_air_r9al_dead_priv(Fns, PwfM, RefM, DeadM) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> DeadM;
        false ->
            Fn = al_car(Fns),
            Nm = al_str(xa_air_fn_name(Fn)),
            D1 = case ((not maps:is_key(Nm, DeadM)) andalso
                (not maps:is_key(Nm, RefM)) andalso
                (not (Nm =:= "main")) andalso
                al_truthy(xa_air_r9al_vis_ok_p(xa_air_fn_attrs(Fn), PwfM, Nm))) of
                true -> al_put(DeadM, Nm, true);
                false -> DeadM
            end,
            xa_air_r9al_dead_priv(al_cdr(Fns), PwfM, RefM, D1)
    end.

%% Propagate uniform `(len-is N)` to non-escaped module-local callees, seeding escapes/refs from `mod-data`.
xa_air_opt_r9_prop_arg_len_fns_data(Fns, PtwM, DeadM, ModData) ->
    Dref = case (ModData =:= nil orelse ModData =:= []) of
        true -> #{};
        false -> xa_air_ipa2_scan_data(ModData, #{})
    end,
    EscM = xa_air_r9al_esc_fns(Fns, Dref),
    Dead2 = xa_air_r9al_dead_priv(Fns, PtwM, xa_air_r7m_ref_fns(Fns, Dref), DeadM),
    xa_air_r9al_rounds(Fns, PtwM, EscM, Dead2, 4).

%% Legacy 3-arg wrapper forwarding `nil` `mod-data` for callers without module data payloads.
xa_air_opt_r9_prop_arg_len_fns(Fns, PtwM, DeadM) ->
    xa_air_opt_r9_prop_arg_len_fns_data(Fns, PtwM, DeadM, nil).

%% Collect dead uncalled PTW wrapper names, seeding live references from `mod-data`.
xa_air_r7m_dead_ptw_map_data(Fns, PtwM, ModData) ->
    case (al_len(PtwM) =:= 0) of
        true -> #{};
        false ->
            WrM = xa_air_r7m_ptw_wrappers(maps:keys(PtwM), PtwM, #{}),
            Dref = case (ModData =:= nil orelse ModData =:= []) of
                true -> #{};
                false -> xa_air_ipa2_scan_data(ModData, #{})
            end,
            RefM = xa_air_r7m_ref_fns(Fns, Dref),
            xa_air_r7m_dead_wrappers(Fns, WrM, RefM, #{})
    end.

%% Legacy 2-arg wrapper forwarding `nil` `mod-data`.
xa_air_r7m_dead_ptw_map(Fns, PtwM) ->
    xa_air_r7m_dead_ptw_map_data(Fns, PtwM, nil).

%% Module-wide R5/R9/R10 post-pass pipeline honoring `mod-data` symbol escapes and references.
xa_air_opt_r5_post_mod_data(Fns, ModData) ->
    Dref = case (ModData =:= nil orelse ModData =:= []) of
        true -> #{};
        false -> xa_air_ipa2_scan_data(ModData, #{})
    end,
    PtwM0 = xa_air_r3_ptw_twins_map(Fns),
    Fns0 = xa_air_opt_r16_inl_leaf_pwf_fns(Fns, PtwM0),
    PtwM = case (Fns0 =:= Fns) of
        true -> PtwM0;
        false -> xa_air_r3_ptw_twins_map(Fns0)
    end,
    Bad0 = al_cdr(xa_air_r3lp_scan_c_fns(Fns0, #{}, Dref)),
    LpM = xa_air_r18lp_collect(Fns0, PtwM, Bad0, #{}, 8),
    DeadM = xa_air_r7m_dead_ptw_map_data(Fns0, PtwM, ModData),
    F1a = case (al_len(LpM) =:= 0) of
        true -> Fns0;
        false -> xa_air_r6m_rounds_data(Fns0, PtwM, LpM, DeadM, Dref, 4)
    end,
    Ptw1 = case (F1a =:= Fns0) of
        true -> PtwM;
        false -> xa_air_r3_ptw_twins_map(F1a)
    end,
    F1 = xa_air_opt_r16_inl_leaf_pwf_fns(F1a, Ptw1),
    F2 = xa_air_opt_r18_prop_arg_len_fns_data(
        F1,
        case (F1 =:= F1a) of
            true -> Ptw1;
            false -> xa_air_r3_ptw_twins_map(F1)
        end,
        LpM,
        DeadM,
        ModData
    ),
    xa_air_opt_r18_post_r10_len_data(
        xa_air_opt_r10_post_mod_fns(xa_air_opt_r17_ret_param_fns(F2), nil),
        ModData
    ).

%% Legacy 1-arg wrapper forwarding `nil` `mod-data`.
xa_air_opt_r5_post_mod(Fns) ->
    xa_air_opt_r5_post_mod_data(Fns, nil).

%% Map `v -> u` for every `v = (l.fix.word x)` (`tag0`) where `x = (l.shl u 3)` and `u` has `sw-m[u] <= 36`.
% local
% -spec xa_air_r10fm_scan_shl_iv(list(), integer(), integer(), any(), any()) -> any().
xa_air_r10fm_scan_shl_iv(Iv, I, N, SwM, Sm) ->
    case (I >= N) of
        true -> Sm;
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            As = xa_air_inst_args(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                (al_str(xa_air_inst_op(Ins)) =:= "l.shl") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                true ->
                    U = xa_air_v_op_arg1(al_nth(0, As)),
                    Wu = maps:get(U, SwM, nil),
                    xa_air_r10fm_scan_shl_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        SwM,
                        case ((not (Wu =:= nil orelse Wu =:= [])) andalso (Wu > 0) andalso (Wu =< 36)) of
                            true -> al_put(Sm, D, U);
                            false -> Sm
                        end
                    );
                false -> xa_air_r10fm_scan_shl_iv(Iv, al_wrap((I + 1)), N, SwM, Sm)
            end
    end.

% local
% -spec xa_air_r10fm_scan_shl_blks(list(), integer(), integer(), any(), any()) -> any().
xa_air_r10fm_scan_shl_blks(Blks, B, Nb, SwM, Sm) ->
    case (B >= Nb) of
        true -> Sm;
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            xa_air_r10fm_scan_shl_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                SwM,
                xa_air_r10fm_scan_shl_iv(Iv, 0, al_len(Iv), SwM, Sm)
            )
    end.

%% Map `v -> u` for every `v = (l.fix.word x)` (`tag0`) where `x = (l.shl u 3)` and `u` has `sw-m[u] <= 36`,
%% AND also map `v -> (imm K)` for every `v = (h.const (i K))` with `K` in signed `i32` (`[-2^31, 2^31-1]`).
% local
% -spec xa_air_r10fm_scan_fw_iv(list(), integer(), integer(), any(), any()) -> any().
xa_air_r10fm_scan_fw_iv(Iv, I, N, ShlM, Fm) ->
    case (I >= N) of
        true -> Fm;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            D = xa_air_r4_one_dst(Ins),
            As = xa_air_inst_args(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                (Op =:= "l.fix.word") andalso
                (xa_list_len(As) =:= 1) andalso
                (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                al_truthy(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(Ins), "tag0")) andalso
                maps:is_key(xa_air_v_op_arg1(al_car(As)), ShlM)) of
                true -> xa_air_r10fm_scan_fw_iv(
                    Iv,
                    al_wrap((I + 1)),
                    N,
                    ShlM,
                    al_put(Fm, D, [var, maps:get(xa_air_v_op_arg1(al_car(As)), ShlM, nil)])
                );
                false -> case ((not (D =:= nil orelse D =:= [])) andalso
                    (Op =:= "h.const") andalso
                    (xa_list_len(As) =:= 1) andalso
                    (xa_air_v_op_tag(al_car(As)) =:= 'imm-i') andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_car(As)))) andalso
                    (xa_air_v_op_arg1(al_car(As)) >= -2147483648) andalso
                    (xa_air_v_op_arg1(al_car(As)) =< 2147483647)) of
                    true -> xa_air_r10fm_scan_fw_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        ShlM,
                        al_put(Fm, D, ['imm-i', xa_air_v_op_arg1(al_car(As))])
                    );
                    false -> xa_air_r10fm_scan_fw_iv(Iv, al_wrap((I + 1)), N, ShlM, Fm)
                end
            end
    end.

% local
% -spec xa_air_r10fm_scan_fw_blks(list(), integer(), integer(), any(), any()) -> any().
xa_air_r10fm_scan_fw_blks(Blks, B, Nb, ShlM, Fm) ->
    case (B >= Nb) of
        true -> Fm;
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            xa_air_r10fm_scan_fw_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                ShlM,
                xa_air_r10fm_scan_fw_iv(Iv, 0, al_len(Iv), ShlM, Fm)
            )
    end.

% local
% -spec xa_air_r10fm_check_ref(any(), string(), integer(), any(), integer()) -> any().
xa_air_r10fm_check_ref(Ref, Mnm, Pidx, FwM, Cnt) ->
    case (not ((xa_air_v_op_tag(Ref) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(Ref)) =:= Mnm))) of
        true -> Cnt;
        false ->
            As = xa_air_v_op_arg2(Ref),
            case (Pidx >= xa_list_len(As)) of
                true -> -1;
                false ->
                    A = al_nth(Pidx, As),
                    case ((xa_air_v_op_tag(A) =:= var) andalso maps:is_key(xa_air_v_op_arg1(A), FwM)) of
                        true -> al_wrap((Cnt + 1));
                        false -> -1
                    end
            end
    end.

% local
% -spec xa_air_r10fm_check_edges(list(), integer(), integer(), integer(), string(), integer(), any(), integer()) -> any().
xa_air_r10fm_check_edges(Blks, B, Nb, Mb, Mnm, Pidx, FwM, Cnt) ->
    case (Cnt < 0) of
        true -> -1;
        false -> case (B >= Nb) of
            true -> Cnt;
            false -> Tm = xa_air_blk_term(al_at(Blks, B)),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> xa_air_r10fm_check_edges(Blks, al_wrap((B + 1)), Nb, Mb, Mnm, Pidx, FwM, Cnt);
                false ->
                    Top = al_str(xa_air_term_op(Tm)),
                    Tas = xa_air_term_args(Tm),
                    case ((Top =:= "jump") andalso (xa_list_len(Tas) =:= 1)) of
                        true -> R0 = al_nth(0, Tas),
                        Hits = ((xa_air_v_op_tag(R0) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(R0)) =:= Mnm)),
                        case (al_truthy(Hits) andalso (B =:= Mb)) of
                            true -> -1;
                            false ->
                                xa_air_r10fm_check_edges(
                                    Blks,
                                    al_wrap((B + 1)),
                                    Nb,
                                    Mb,
                                    Mnm,
                                    Pidx,
                                    FwM,
                                    xa_air_r10fm_check_ref(R0, Mnm, Pidx, FwM, Cnt)
                                )
                        end;
                        false -> case ((Top =:= "br") andalso (xa_list_len(Tas) =:= 3)) of
                            true -> R1 = al_nth(1, Tas),
                            R2 = al_nth(2, Tas),
                            H1 = ((xa_air_v_op_tag(R1) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(R1)) =:= Mnm)),
                            H2 = ((xa_air_v_op_tag(R2) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(R2)) =:= Mnm)),
                            case ((al_truthy(H1) orelse al_truthy(H2)) andalso (B =:= Mb)) of
                                true -> -1;
                                false ->
                                    C1 = xa_air_r10fm_check_ref(R1, Mnm, Pidx, FwM, Cnt),
                                    C2 = case (C1 < 0) of
                                        true -> -1;
                                        false -> xa_air_r10fm_check_ref(R2, Mnm, Pidx, FwM, C1)
                                    end,
                                    xa_air_r10fm_check_edges(Blks, al_wrap((B + 1)), Nb, Mb, Mnm, Pidx, FwM, C2)
                            end;
                            false -> case al_truthy(xa_air_r9um_refs_blk_p(Tas, Mnm)) of
                                true -> -1;
                                false -> xa_air_r10fm_check_edges(Blks, al_wrap((B + 1)), Nb, Mb, Mnm, Pidx, FwM, Cnt)
                            end
                        end
                    end
            end
        end
    end.

%% Check whether `pnm` has at least one facts-clean `(l.val.bits pnm)` use, and whether any OTHER use exists!
%% Returns `(cons has-vb has-other)`.
% local
% -spec xa_air_r10fm_uses_iv(any(), list(), list(), integer(), integer(), string(), any(), any()) -> any().
xa_air_r10fm_uses_iv(Fn, Blks, Iv, I, N, Pnm, Hvb, Hot) ->
    case (I >= N) of
        true -> al_cons(Hvb, Hot);
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                (Op =:= "l.val.bits") andalso
                (xa_list_len(As) =:= 1) andalso
                (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                (xa_air_v_op_arg1(al_car(As)) =:= Pnm) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_put(#{}, D, true)))) of
                true -> xa_air_r10fm_uses_iv(Fn, Blks, Iv, al_wrap((I + 1)), N, Pnm, true, Hot);
                false ->
                    U = maps:is_key(Pnm, xa_air_r4_collect_vars_ops(As, #{})),
                    xa_air_r10fm_uses_iv(
                        Fn,
                        Blks,
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Pnm,
                        Hvb,
                        case Hot of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> U end
                    )
            end
    end.

% local
% -spec xa_air_r10fm_uses_blks(any(), list(), integer(), integer(), string(), any(), any()) -> any().
xa_air_r10fm_uses_blks(Fn, Blks, B, Nb, Pnm, Hvb, Hot) ->
    case (B >= Nb) of
        true -> al_cons(Hvb, Hot);
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            R = xa_air_r10fm_uses_iv(Fn, Blks, Iv, 0, al_len(Iv), Pnm, Hvb, Hot),
            Tu = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> maps:is_key(Pnm, xa_air_r4_collect_vars_ops(xa_air_term_args(Tm), #{}))
            end,
            xa_air_r10fm_uses_blks(
                Fn,
                Blks,
                al_wrap((B + 1)),
                Nb,
                Pnm,
                al_car(R),
                case al_cdr(R) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Tu end
            )
    end.

% local
% -spec xa_air_r10fm_find_ps(any(), list(), integer(), integer(), string(), any(), integer(), any()) -> any().
xa_air_r10fm_find_ps(Fn, Blks, Nb, Mb, Mnm, Ps, Pidx, FwM) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false ->
            P = al_car(Ps),
            Pnm = xa_air_v_param_name(P),
            case ((al_str(xa_air_v_param_type(P)) =:= "val") andalso
                al_null(xa_air_v_param_facts(P)) andalso
                al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_put(#{}, Pnm, true))) andalso
                (xa_air_r10fm_check_edges(Blks, 0, Nb, Mb, Mnm, Pidx, FwM, 0) >= 2)) of
                true ->
                    Ur = xa_air_r10fm_uses_blks(Fn, Blks, 0, Nb, Pnm, nil, nil),
                    case al_truthy(al_car(Ur)) of
                        true -> [Mb, Mnm, Pidx, Pnm, al_cdr(Ur)];
                        false -> xa_air_r10fm_find_ps(Fn, Blks, Nb, Mb, Mnm, al_cdr(Ps), al_wrap((Pidx + 1)), FwM)
                    end;
                false -> xa_air_r10fm_find_ps(Fn, Blks, Nb, Mb, Mnm, al_cdr(Ps), al_wrap((Pidx + 1)), FwM)
            end
    end.

% local
% -spec xa_air_r10fm_find(any(), list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r10fm_find(Fn, Blks, B, Nb, Pc, It, FwM) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blks, B),
            Bnm = al_str(xa_air_blk_name(Blk)),
            At = xa_air_blk_attrs(Blk),
            Ps = xa_air_blk_params(Blk),
            K = begin
                C = maps:get(B, Pc, nil),
                case (C =:= nil orelse C =:= []) of
                    true -> 0;
                    false -> C
                end
            end,
            case ((Ps =:= nil orelse Ps =:= []) orelse
                (K < 2) orelse
                al_truthy(xa_air_v_has_attr_p(At, "loop-header")) orelse
                al_truthy(xa_air_v_has_attr_p(At, "handler")) orelse
                maps:is_key(Bnm, It)) of
                true -> xa_air_r10fm_find(Fn, Blks, al_wrap((B + 1)), Nb, Pc, It, FwM);
                false ->
                    Hit = xa_air_r10fm_find_ps(Fn, Blks, Nb, B, Bnm, Ps, 0, FwM),
                    case (not (Hit =:= nil orelse Hit =:= [])) of
                        true -> Hit;
                        false -> xa_air_r10fm_find(Fn, Blks, al_wrap((B + 1)), Nb, Pc, It, FwM)
                    end
            end
    end.

% local
% -spec xa_air_r10fm_rw_ref(any(), string(), integer(), any()) -> any().
xa_air_r10fm_rw_ref(Ref, Mnm, Pidx, FwM) ->
    case (not ((xa_air_v_op_tag(Ref) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(Ref)) =:= Mnm))) of
        true -> Ref;
        false ->
            As = xa_air_v_op_arg2(Ref),
            V = xa_air_v_op_arg1(al_nth(Pidx, As)),
            ['blk-ref', xa_air_v_op_arg1(Ref), xa_air_r9um_set_nth(As, Pidx, maps:get(V, FwM, nil), 0, nil)]
    end.

% local
% -spec xa_air_r10fm_rw_vb_iv(any(), list(), list(), integer(), integer(), string(), string(), any(), any()) -> any().
xa_air_r10fm_rw_vb_iv(Fn, Blks, Iv, I, N, Pnm, Psh, SubM, Acc) ->
    case (I >= N) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), SubM);
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                (Op =:= "l.val.bits") andalso
                (xa_list_len(As) =:= 1) andalso
                (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                (xa_air_v_op_arg1(al_car(As)) =:= Pnm) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_put(#{}, D, true)))) of
                true -> xa_air_r10fm_rw_vb_iv(Fn, Blks, Iv, al_wrap((I + 1)), N, Pnm, Psh, al_put(SubM, D, [var, Psh]), Acc);
                false -> xa_air_r10fm_rw_vb_iv(Fn, Blks, Iv, al_wrap((I + 1)), N, Pnm, Psh, SubM, al_cons(Ins, Acc))
            end
    end.

% local
% -spec xa_air_r10fm_rw_blks(any(), list(), integer(), integer(), integer(), string(), integer(), string(), string(), string(), any(), any(), any(), any()) -> any().
xa_air_r10fm_rw_blks(Fn, Blks, B, Nb, Mb, Mnm, Pidx, Pnm, Pu, Psh, NeedFw, FwM, SubM, Acc) ->
    case (B >= Nb) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), SubM);
        false ->
            Blk = al_at(Blks, B),
            Iv0 = xa_air_blk_insts(Blk),
            Vr = xa_air_r10fm_rw_vb_iv(Fn, Blks, Iv0, 0, al_len(Iv0), Pnm, Psh, SubM, nil),
            Iv1 = al_car(Vr),
            Sub1 = al_cdr(Vr),
            Nps = case (B =:= Mb) of
                true -> xa_air_r9um_set_nth(xa_air_blk_params(Blk), Pidx, [Pu, "i64"], 0, nil);
                false -> xa_air_blk_params(Blk)
            end,
            Iv2 = case (not (B =:= Mb)) of
                true -> Iv1;
                false ->
                    ShI = xa_air_mk_inst([[Psh, "i64"]], "l.shl", [[var, Pu], ['imm-i', 3]], nil, nil, nil),
                    Hdr = case al_truthy(NeedFw) of
                        true -> [ShI, xa_air_mk_inst([[Pnm, "val"]], "l.fix.word", [[var, Psh]], nil, nil, [["tag0", true]])];
                        false -> [ShI]
                    end,
                    xa_air_list_to_vec(xa_append_fast(Hdr, lists:reverse(xa_air_opt_gvn_prefix(Iv1, 0, al_len(Iv1), nil))))
            end,
            Tm0 = xa_air_blk_term(Blk),
            Tm1 = case (Tm0 =:= nil orelse Tm0 =:= []) of
                true -> nil;
                false ->
                    Top = al_str(xa_air_term_op(Tm0)),
                    Tas = xa_air_term_args(Tm0),
                    case ((Top =:= "jump") andalso (xa_list_len(Tas) =:= 1)) of
                        true -> xa_air_mk_term(
                            Top,
                            [xa_air_r10fm_rw_ref(al_nth(0, Tas), Mnm, Pidx, FwM)],
                            xa_air_term_src(Tm0),
                            xa_air_term_attrs(Tm0)
                        );
                        false -> case ((Top =:= "br") andalso (xa_list_len(Tas) =:= 3)) of
                            true -> xa_air_mk_term(
                                Top,
                                [
                                    al_nth(0, Tas),
                                    xa_air_r10fm_rw_ref(al_nth(1, Tas), Mnm, Pidx, FwM),
                                    xa_air_r10fm_rw_ref(al_nth(2, Tas), Mnm, Pidx, FwM)
                                ],
                                xa_air_term_src(Tm0),
                                xa_air_term_attrs(Tm0)
                            );
                            false -> Tm0
                        end
                    end
            end,
            xa_air_r10fm_rw_blks(
                Fn,
                Blks,
                al_wrap((B + 1)),
                Nb,
                Mb,
                Mnm,
                Pidx,
                Pnm,
                Pu,
                Psh,
                NeedFw,
                FwM,
                Sub1,
                al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), Nps, Iv2, Tm1, xa_air_blk_attrs(Blk)), Acc)
            )
    end.

% local
% -spec xa_air_r10fm_rounds(any(), integer(), any()) -> any().
xa_air_r10fm_rounds(Fn, Rem, Chg) ->
    case (Rem =< 0) of
        true -> al_cons(Fn, Chg);
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case ((Nb < 3) orelse (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
                true -> al_cons(Fn, Chg);
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    Vt = xa_air_fn_valtbl(Fn),
                    Pri = xa_air_opt_blks_pri(Blks, Bi),
                    Rpo = al_nth(1, Pri),
                    case (not (xa_list_len(Rpo) =:= Nb)) of
                        true -> al_cons(Fn, Chg);
                        false ->
                            Pc = xa_air_opt_l_dp_pred_counts(Blks, 0, Nb, Bi, #{}),
                            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                            SwM = al_nth(0, xa_air_r5ua_scan_rpo(Rpo, Blks, Vt, #{}, #{}, #{}, #{})),
                            I32fM = xa_air_r11ss_collect_i32f(Blks, 0, Nb, #{}),
                            I32M = al_car(xa_air_r11ss_fix(Blks, Nb, It, Vt, I32fM, #{}, #{}, 4)),
                            Sw2 = xa_air_r12fs_i32_to_sw(maps:keys(I32M), SwM),
                            ShlM = xa_air_r10fm_scan_shl_blks(Blks, 0, Nb, Sw2, #{}),
                            FwM = case (al_len(ShlM) =:= 0) of
                                true -> #{};
                                false -> xa_air_r10fm_scan_fw_blks(Blks, 0, Nb, ShlM, #{})
                            end,
                            Hit = case (al_len(FwM) =:= 0) of
                                true -> nil;
                                false -> xa_air_r10fm_find(Fn, Blks, 1, Nb, Pc, It, FwM)
                            end,
                            case (Hit =:= nil orelse Hit =:= []) of
                                true -> al_cons(Fn, Chg);
                                false ->
                                    Pu = xa_air_opt_loop_fresh_blk("_r10fm_u_", "", 0, Vt, #{}),
                                    Psh = xa_air_opt_loop_fresh_blk("_r10fm_s_", "", 0, Vt, al_put(#{}, Pu, true)),
                                    Rr = xa_air_r10fm_rw_blks(
                                        Fn,
                                        Blks,
                                        0,
                                        Nb,
                                        al_nth(0, Hit),
                                        al_nth(1, Hit),
                                        al_nth(2, Hit),
                                        al_nth(3, Hit),
                                        Pu,
                                        Psh,
                                        al_nth(4, Hit),
                                        FwM,
                                        #{},
                                        nil
                                    ),
                                    B1 = al_car(Rr),
                                    SubM = al_cdr(Rr),
                                    B2 = case (al_len(SubM) =:= 0) of
                                        true -> B1;
                                        false -> xa_air_r5_sub_blks(B1, 0, Nb, SubM, nil)
                                    end,
                                    F1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, B2)),
                                    xa_air_r10fm_rounds(F1, al_wrap((Rem - 1)), true)
                            end
                    end
            end
    end.

xa_air_opt_r10_unbox_fix_mparam_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            R = xa_air_r10fm_rounds(Fn, 8, nil),
            case (not al_truthy(al_cdr(R))) of
                true -> Fn;
                false -> xa_air_opt_l_cfg_dce(xa_air_opt_r5_cast_addr_fn(xa_air_opt_r4_i32_sar3_fn(xa_air_opt_r5_untag_affine_fn(xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(al_car(R)))))))
            end
    end.

% local
% -spec xa_air_r10tu_ult_iv(list(), integer(), integer(), any()) -> any().
xa_air_r10tu_ult_iv(Iv, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            As = xa_air_inst_args(Ins),
            xa_air_r10tu_ult_iv(
                Iv,
                al_wrap((I + 1)),
                N,
                case ((not (D =:= nil orelse D =:= [])) andalso
                    (al_str(xa_air_inst_op(Ins)) =:= "l.ult") andalso
                    (xa_list_len(As) =:= 2)) of
                    true -> al_put(M, D, As);
                    false -> M
                end
            )
    end.

% local
% -spec xa_air_r10tu_ult_blks(list(), integer(), integer(), any()) -> any().
xa_air_r10tu_ult_blks(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            xa_air_r10tu_ult_blks(Blks, al_wrap((B + 1)), Nb, xa_air_r10tu_ult_iv(Iv, 0, al_len(Iv), M))
    end.

%% True when none of `ps` parameter names appear in `frefs`.
% local
xa_air_r10tu_ps_fclean_p(Ps, Frefs) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case maps:is_key(xa_air_v_param_name(al_car(Ps)), Frefs) of
            true -> nil;
            false -> xa_air_r10tu_ps_fclean_p(al_cdr(Ps), Frefs)
        end
    end.

%% True when none of instruction destinations in `iv[i..n)` appear in `frefs`.
% local
% -spec xa_air_r10tu_iv_fclean_p(list(), integer(), integer(), any()) -> any().
xa_air_r10tu_iv_fclean_p(Iv, I, N, Frefs) ->
    case (I >= N) of
        true -> true;
        false ->
            D = xa_air_r4_one_dst(al_at(Iv, I)),
            case ((not (D =:= nil orelse D =:= [])) andalso maps:is_key(D, Frefs)) of
                true -> nil;
                false -> xa_air_r10tu_iv_fclean_p(Iv, al_wrap((I + 1)), N, Frefs)
            end
    end.

%% If block `ti` has `0` params, `pc[ti] == 1`, not handler/inst-tgt, and contains ONLY `c2 = (l.ult a0 a1)`
%% (`uc[c2] == 1`, facts-clean, exact same `(a0, a1)` as `ult-as`) followed by `(br c2 refT refF)`, return `refT` else `nil`.
% local
% -spec xa_air_r10tu_match_recheck(list(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r10tu_match_recheck(Blks, Ti, Pc, It, UcM, Frefs, UltAs) ->
    case ((Ti =< 0) orelse (not (maps:get(Ti, Pc, nil) =:= 1))) of
        true -> nil;
        false ->
            Blk = al_at(Blks, Ti),
            Bnm = al_str(xa_air_blk_name(Blk)),
            At = xa_air_blk_attrs(Blk),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            case (al_pairp(xa_air_blk_params(Blk)) orelse
                (not (al_len(Iv) =:= 1)) orelse
                (Tm =:= nil orelse Tm =:= []) orelse
                al_truthy(xa_air_v_has_attr_p(At, "handler")) orelse
                maps:is_key(Bnm, It) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
                (not (xa_list_len(xa_air_term_args(Tm)) =:= 3))) of
                true -> nil;
                false ->
                    Ins = al_at(Iv, 0),
                    D = xa_air_r4_one_dst(Ins),
                    Tas = xa_air_term_args(Tm),
                    case ((not (D =:= nil orelse D =:= [])) andalso
                        (maps:get(D, UcM, nil) =:= 1) andalso
                        (not maps:is_key(D, Frefs)) andalso
                        (al_str(xa_air_inst_op(Ins)) =:= "l.ult") andalso
                        (xa_air_inst_args(Ins) =:= UltAs) andalso
                        (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, Tas)) =:= D) andalso
                        (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                        al_null(xa_air_v_op_arg2(al_nth(1, Tas)))) of
                        true -> al_nth(1, Tas);
                        false -> nil
                    end
            end
    end.

% local
% -spec xa_air_r10tu_find(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r10tu_find(Blks, B, Nb, Bi, Pc, It, ExtM, DefM, UcM, Frefs) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blks, B),
            At = xa_air_blk_attrs(Blk),
            Tm = xa_air_blk_term(Blk),
            case ((Tm =:= nil orelse Tm =:= []) orelse
                al_truthy(xa_air_v_has_attr_p(At, "cold")) orelse
                al_truthy(xa_air_v_has_attr_p(At, "pwf-cold")) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
                (not (xa_list_len(xa_air_term_args(Tm)) =:= 3))) of
                true -> xa_air_r10tu_find(Blks, al_wrap((B + 1)), Nb, Bi, Pc, It, ExtM, DefM, UcM, Frefs);
                false ->
                    Tas = xa_air_term_args(Tm),
                    C0 = al_nth(0, Tas),
                    Rh = al_nth(1, Tas),
                    Rs = al_nth(2, Tas),
                    Uas = case (xa_air_v_op_tag(C0) =:= var) of
                        true -> maps:get(xa_air_v_op_arg1(C0), DefM, nil);
                        false -> nil
                    end,
                    Hi = case ((not (Uas =:= nil orelse Uas =:= [])) andalso
                        (xa_air_v_op_tag(Rh) =:= 'blk-ref') andalso
                        al_null(xa_air_v_op_arg2(Rh)) andalso
                        ((not (xa_air_v_op_tag(Rs) =:= 'blk-ref')) orelse
                            (not (al_str(xa_air_v_op_arg1(Rh)) =:= al_str(xa_air_v_op_arg1(Rs)))))) of
                        true -> maps:get(al_str(xa_air_v_op_arg1(Rh)), Bi, nil);
                        false -> nil
                    end,
                    case ((Hi =:= nil orelse Hi =:= []) orelse
                        (Hi =< 0) orelse
                        (Hi =:= B) orelse
                        (not (maps:get(Hi, Pc, nil) =:= 1))) of
                        true -> xa_air_r10tu_find(Blks, al_wrap((B + 1)), Nb, Bi, Pc, It, ExtM, DefM, UcM, Frefs);
                        false ->
                            Hblk = al_at(Blks, Hi),
                            Hat = xa_air_blk_attrs(Hblk),
                            Htm = xa_air_blk_term(Hblk),
                            Hnm = al_str(xa_air_blk_name(Hblk)),
                            Mref = case ((not (Htm =:= nil orelse Htm =:= [])) andalso
                                (not al_truthy(xa_air_v_has_attr_p(Hat, "cold"))) andalso
                                (not al_truthy(xa_air_v_has_attr_p(Hat, "handler"))) andalso
                                (not maps:is_key(Hnm, It)) andalso
                                (al_str(xa_air_term_op(Htm)) =:= "jump") andalso
                                (xa_list_len(xa_air_term_args(Htm)) =:= 1) andalso
                                (xa_air_v_op_tag(al_car(xa_air_term_args(Htm))) =:= 'blk-ref')) of
                                true -> al_car(xa_air_term_args(Htm));
                                false -> nil
                            end,
                            Mi = case (Mref =:= nil orelse Mref =:= []) of
                                true -> nil;
                                false -> maps:get(al_str(xa_air_v_op_arg1(Mref)), Bi, nil)
                            end,
                            case ((Mi =:= nil orelse Mi =:= []) orelse
                                (Mi =< 0) orelse
                                (Mi =:= Hi) orelse
                                (Mi =:= B) orelse
                                maps:is_key(Mi, ExtM)) of
                                true -> xa_air_r10tu_find(Blks, al_wrap((B + 1)), Nb, Bi, Pc, It, ExtM, DefM, UcM, Frefs);
                                false ->
                                    Mblk = al_at(Blks, Mi),
                                    Mat = xa_air_blk_attrs(Mblk),
                                    Miv = xa_air_blk_insts(Mblk),
                                    Mni = al_len(Miv),
                                    Mtm = xa_air_blk_term(Mblk),
                                    Mnm = al_str(xa_air_blk_name(Mblk)),
                                    Mpv = begin
                                        C = maps:get(Mi, Pc, nil),
                                        case (C =:= nil orelse C =:= []) of
                                            true -> 0;
                                            false -> C
                                        end
                                    end,
                                    case ((Mpv < 2) orelse
                                        (Mni > 3) orelse
                                        (Mtm =:= nil orelse Mtm =:= []) orelse
                                        maps:is_key(Mnm, It) orelse
                                        al_truthy(xa_air_v_has_attr_p(Mat, "cold")) orelse
                                        al_truthy(xa_air_v_has_attr_p(Mat, "handler")) orelse
                                        al_truthy(xa_air_v_has_attr_p(Mat, "loop-header")) orelse
                                        al_truthy(xa_air_v_has_attr_p(Mat, "lv-avx2")) orelse
                                        al_truthy(xa_air_v_has_attr_p(Mat, "lv-wdisp")) orelse
                                        al_truthy(xa_air_v_has_attr_p(Mat, "lv-wfh")) orelse
                                        (not (xa_list_len(xa_air_blk_params(Mblk)) =:= xa_list_len(xa_air_v_op_arg2(Mref)))) orelse
                                        (not al_truthy(xa_air_r10tu_ps_fclean_p(xa_air_blk_params(Mblk), Frefs))) orelse
                                        (not al_truthy(xa_air_r10tu_iv_fclean_p(Miv, 0, Mni, Frefs))) orelse
                                        (not al_truthy(xa_air_r9td_insts_ok_p(Miv, 0, Mni))) orelse
                                        (not (al_str(xa_air_term_op(Mtm)) =:= "br")) orelse
                                        (not (xa_list_len(xa_air_term_args(Mtm)) =:= 3))) of
                                        true -> xa_air_r10tu_find(Blks, al_wrap((B + 1)), Nb, Bi, Pc, It, ExtM, DefM, UcM, Frefs);
                                        false ->
                                            Mtas = xa_air_term_args(Mtm),
                                            Rt = al_nth(1, Mtas),
                                            Rf = al_nth(2, Mtas),
                                            Ti = case ((xa_air_v_op_tag(Rt) =:= 'blk-ref') andalso al_null(xa_air_v_op_arg2(Rt))) of
                                                true -> maps:get(al_str(xa_air_v_op_arg1(Rt)), Bi, nil);
                                                false -> -1
                                            end,
                                            Fi = case ((xa_air_v_op_tag(Rf) =:= 'blk-ref') andalso al_null(xa_air_v_op_arg2(Rf))) of
                                                true -> maps:get(al_str(xa_air_v_op_arg1(Rf)), Bi, nil);
                                                false -> -1
                                            end,
                                            T2 = case (Ti > 0) of
                                                true -> xa_air_r10tu_match_recheck(Blks, Ti, Pc, It, UcM, Frefs, Uas);
                                                false -> nil
                                            end,
                                            F2 = case ((T2 =:= nil orelse T2 =:= []) andalso (Fi > 0)) of
                                                true -> xa_air_r10tu_match_recheck(Blks, Fi, Pc, It, UcM, Frefs, Uas);
                                                false -> nil
                                            end,
                                            case (not (T2 =:= nil orelse T2 =:= [])) of
                                                true -> [Hi, Mi, xa_air_v_op_arg2(Mref), true, T2];
                                                false -> case (not (F2 =:= nil orelse F2 =:= [])) of
                                                    true -> [Hi, Mi, xa_air_v_op_arg2(Mref), nil, F2];
                                                    false -> xa_air_r10tu_find(Blks, al_wrap((B + 1)), Nb, Bi, Pc, It, ExtM, DefM, UcM, Frefs)
                                                end
                                            end
                                    end
                            end
                    end
            end
    end.

% local
% -spec xa_air_r10tu_rounds(any(), integer()) -> any().
xa_air_r10tu_rounds(Fn, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case ((Nb < 4) orelse (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
                true -> Fn;
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    Vt = xa_air_fn_valtbl(Fn),
                    Pc = xa_air_opt_l_dp_pred_counts(Blks, 0, Nb, Bi, #{}),
                    It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                    DbM = xa_air_r5ca_def_blks(Blks, 0, Nb, #{}),
                    ExtM = xa_air_r9td_ext_blks(Blks, 0, Nb, DbM, #{}),
                    DefM = xa_air_r10tu_ult_blks(Blks, 0, Nb, #{}),
                    UcM = xa_air_r5_uc_blks(Blks, 0, Nb, #{}),
                    Frefs = xa_air_uiv_fact_refs(Fn, Blks, 0, Nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(Fn), #{})),
                    Hit = xa_air_r10tu_find(Blks, 0, Nb, Bi, Pc, It, ExtM, DefM, UcM, Frefs),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> Fn;
                        false ->
                            Hi = al_nth(0, Hit),
                            Mi = al_nth(1, Hit),
                            Margs = al_nth(2, Hit),
                            IsT = al_nth(3, Hit),
                            Nref = al_nth(4, Hit),
                            Hblk = al_at(Blks, Hi),
                            Mblk = al_at(Blks, Mi),
                            Hiv = xa_air_blk_insts(Hblk),
                            Miv = xa_air_blk_insts(Mblk),
                            Mtm = xa_air_blk_term(Mblk),
                            Sub0 = xa_air_r9td_bind_ps(xa_air_blk_params(Mblk), Margs, #{}),
                            Cl = xa_air_r9td_clone_iv(Miv, 0, al_len(Miv), ("_r10tu_" ++ al_str(Hi) ++ "_"), Sub0, Vt, #{}, nil),
                            Sub1 = al_nth(1, Cl),
                            Mtas = xa_air_opt_subst_ops(xa_air_term_args(Mtm), Sub1, nil),
                            Nref1 = al_car(xa_air_opt_subst_ops([Nref], Sub1, nil)),
                            Ntas = case al_truthy(IsT) of
                                true -> [al_nth(0, Mtas), Nref1, al_nth(2, Mtas)];
                                false -> [al_nth(0, Mtas), al_nth(1, Mtas), Nref1]
                            end,
                            Ntm = xa_air_mk_term("br", Ntas, xa_air_term_src(Mtm), xa_air_term_attrs(Mtm)),
                            Niv = xa_air_list_to_vec(xa_append_fast(lists:reverse(xa_air_opt_gvn_prefix(Hiv, 0, al_len(Hiv), nil)), al_nth(0, Cl))),
                            Nhblk = xa_air_mk_blk(Hi, xa_air_blk_name(Hblk), xa_air_blk_params(Hblk), Niv, Ntm, xa_air_blk_attrs(Hblk)),
                            B1 = xa_air_r2_apply_edits(Blks, 0, Nb, al_put(#{}, Hi, Nhblk), nil),
                            F1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, B1)),
                            xa_air_r10tu_rounds(F1, al_wrap((Rem - 1)))
                    end
            end
    end.

xa_air_opt_r10_thread_hot_ult_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false -> xa_air_r10tu_rounds(Fn, 6)
    end.

% local
% -spec xa_air_r10se_find_inst(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r10se_find_inst(Iv, I, N, UcM, Frefs, CondNm, TVs, FVs) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            D = xa_air_r4_one_dst(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                (maps:get(D, UcM, nil) =:= 1) andalso
                (not maps:is_key(D, Frefs)) andalso
                ((Op =:= "l.shl") orelse (Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                (al_str(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins)))) =:= "i64") andalso
                (not (D =:= CondNm))) of
                true ->
                    InT = maps:is_key(D, TVs),
                    InF = maps:is_key(D, FVs),
                    case (al_truthy(InT) andalso (not al_truthy(InF))) of
                        true -> [I, D, true];
                        false -> case (al_truthy(InF) andalso (not al_truthy(InT))) of
                            true -> [I, D, nil];
                            false -> xa_air_r10se_find_inst(Iv, al_wrap((I + 1)), N, UcM, Frefs, CondNm, TVs, FVs)
                        end
                    end;
                false -> xa_air_r10se_find_inst(Iv, al_wrap((I + 1)), N, UcM, Frefs, CondNm, TVs, FVs)
            end
    end.

%% True when block `b` has at least one non-cold predecessor (so we never split cold-only blocks into hot code!).
% local
% -spec xa_air_r10se_has_hot_pred_p(list(), integer(), integer(), string()) -> any().
xa_air_r10se_has_hot_pred_p(Blks, P, Nb, Bnm) ->
    case (P >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blks, P),
            At = xa_air_blk_attrs(Blk),
            Tm = xa_air_blk_term(Blk),
            case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "cold"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "pwf-cold"))) andalso
                al_truthy(xa_air_r9um_refs_blk_p(xa_air_term_args(Tm), Bnm))) of
                true -> true;
                false -> xa_air_r10se_has_hot_pred_p(Blks, al_wrap((P + 1)), Nb, Bnm)
            end
    end.

% local
% -spec xa_air_r10se_find(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r10se_find(Blks, B, Nb, Bi, UcM, Frefs) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blks, B),
            At = xa_air_blk_attrs(Blk),
            Tm = xa_air_blk_term(Blk),
            Bnm = al_str(xa_air_blk_name(Blk)),
            case ((Tm =:= nil orelse Tm =:= []) orelse
                al_truthy(xa_air_v_has_attr_p(At, "cold")) orelse
                al_truthy(xa_air_v_has_attr_p(At, "pwf-cold")) orelse
                ((B > 0) andalso (not al_truthy(xa_air_r10se_has_hot_pred_p(Blks, 0, Nb, Bnm)))) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
                (not (xa_list_len(xa_air_term_args(Tm)) =:= 3))) of
                true -> xa_air_r10se_find(Blks, al_wrap((B + 1)), Nb, Bi, UcM, Frefs);
                false ->
                    Tas = xa_air_term_args(Tm),
                    C0 = al_nth(0, Tas),
                    Rt = al_nth(1, Tas),
                    Rf = al_nth(2, Tas),
                    case ((not (xa_air_v_op_tag(Rt) =:= 'blk-ref')) orelse
                        (not (xa_air_v_op_tag(Rf) =:= 'blk-ref')) orelse
                        (al_str(xa_air_v_op_arg1(Rt)) =:= al_str(xa_air_v_op_arg1(Rf)))) of
                        true -> xa_air_r10se_find(Blks, al_wrap((B + 1)), Nb, Bi, UcM, Frefs);
                        false ->
                            Cnm = case (xa_air_v_op_tag(C0) =:= var) of
                                true -> xa_air_v_op_arg1(C0);
                                false -> ""
                            end,
                            Tvs = xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(Rt), #{}),
                            Fvs = xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(Rf), #{}),
                            Iv = xa_air_blk_insts(Blk),
                            Ih = xa_air_r10se_find_inst(Iv, 0, al_len(Iv), UcM, Frefs, Cnm, Tvs, Fvs),
                            case (Ih =:= nil orelse Ih =:= []) of
                                true -> xa_air_r10se_find(Blks, al_wrap((B + 1)), Nb, Bi, UcM, Frefs);
                                false ->
                                    IsT = al_nth(2, Ih),
                                    TgtNm = al_str(xa_air_v_op_arg1(
    case al_truthy(IsT) of
        true -> Rt;
        false -> Rf
    end
)),
                                    Ti = maps:get(TgtNm, Bi, nil),
                                    case ((not (Ti =:= nil orelse Ti =:= [])) andalso
                                        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blks, Ti)), "loop-header"))) of
                                        true -> [B, al_nth(0, Ih), IsT];
                                        false -> xa_air_r10se_find(Blks, al_wrap((B + 1)), Nb, Bi, UcM, Frefs)
                                    end
                            end
                    end
            end
    end.

% local
% -spec xa_air_r10se_ins_after(list(), integer(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r10se_ins_after(Blks, I, Nb, At, Nb1, Nb2, Acc) ->
    case (I >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> case (I =:= At) of
            true -> xa_air_r10se_ins_after(Blks, al_wrap((I + 1)), Nb, At, Nb1, Nb2, [Nb2 | al_cons(Nb1, Acc)]);
            false -> xa_air_r10se_ins_after(Blks, al_wrap((I + 1)), Nb, At, Nb1, Nb2, al_cons(al_at(Blks, I), Acc))
        end
    end.

% local
% -spec xa_air_r10se_drop_i(list(), integer(), integer(), integer(), any()) -> any().
xa_air_r10se_drop_i(Iv, I, N, Di, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_air_r10se_drop_i(
                Iv,
                al_wrap((I + 1)),
                N,
                Di,
                case (I =:= Di) of
                    true -> Acc;
                    false -> al_cons(al_at(Iv, I), Acc)
                end
            )
    end.

% local
% -spec xa_air_r10se_rounds(any(), integer()) -> any().
xa_air_r10se_rounds(Fn, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case ((Nb < 2) orelse (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
                true -> Fn;
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    UcM = xa_air_r5_uc_blks(Blks, 0, Nb, #{}),
                    Frefs = xa_air_uiv_fact_refs(Fn, Blks, 0, Nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(Fn), #{})),
                    Hit = xa_air_r10se_find(Blks, 0, Nb, Bi, UcM, Frefs),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> Fn;
                        false ->
                            B = al_nth(0, Hit),
                            Di = al_nth(1, Hit),
                            IsT = al_nth(2, Hit),
                            Blk = al_at(Blks, B),
                            Iv = xa_air_blk_insts(Blk),
                            Tm = xa_air_blk_term(Blk),
                            Tas = xa_air_term_args(Tm),
                            Sins = al_at(Iv, Di),
                            Enm = xa_air_opt_loop_fresh_blk("_r10se_", al_str(B), 0, Bi, #{}),
                            Eref = ['blk-ref', Enm, nil],
                            Tref = case al_truthy(IsT) of
                                true -> al_nth(1, Tas);
                                false -> al_nth(2, Tas)
                            end,
                            Ntas = case al_truthy(IsT) of
                                true -> [al_nth(0, Tas), Eref, al_nth(2, Tas)];
                                false -> [al_nth(0, Tas), al_nth(1, Tas), Eref]
                            end,
                            Nb1 = xa_air_mk_blk(
                                B,
                                xa_air_blk_name(Blk),
                                xa_air_blk_params(Blk),
                                xa_air_r10se_drop_i(Iv, 0, al_len(Iv), Di, nil),
                                xa_air_mk_term("br", Ntas, xa_air_term_src(Tm), xa_air_term_attrs(Tm)),
                                xa_air_blk_attrs(Blk)
                            ),
                            Nb2 = xa_air_mk_blk(
                                -1,
                                Enm,
                                nil,
                                xa_air_list_to_vec([Sins]),
                                xa_air_mk_term("jump", [Tref], xa_air_term_src(Tm), nil),
                                nil
                            ),
                            B1 = xa_air_r10se_ins_after(Blks, 0, Nb, B, Nb1, Nb2, nil),
                            xa_air_r10se_rounds(xa_air_opt_rebuild_fn(Fn, B1), al_wrap((Rem - 1)))
                    end
            end
    end.

xa_air_opt_r10_sink_edge_alu_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false -> xa_air_r10se_rounds(Fn, 4)
    end.

% local
% -spec xa_air_r11uc_cmp_op_p(string()) -> any().
xa_air_r11uc_cmp_op_p(Op) ->
    ((Op =:= "l.eq") orelse
        (Op =:= "l.ne") orelse
        (Op =:= "l.lt") orelse
        (Op =:= "l.le") orelse
        (Op =:= "l.gt") orelse
        (Op =:= "l.ge")).

%% Collect entry-block `b0` params carrying `(fix)` that are unchanged across every backedge to `b0` (or `pc[0] <= 2`).
% local
% -spec xa_air_r11uc_inv_fix_ps(any(), integer(), list(), integer(), string(), any(), any()) -> any().
xa_air_r11uc_inv_fix_ps(Ps, Idx, Blks, Nb, B0nm, B0Np, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            P = al_car(Ps),
            Pnm = xa_air_v_param_name(P),
            Ok = case (al_str(xa_air_v_param_type(P)) =:= "val") of
                true ->
                    case (xa_list_len(P) >= 3) of
                        true ->
                            case al_truthy(xa_air_r5sb_has_fix_p(al_nth(2, P))) of
                                true ->
                                    case B0Np of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            xa_air_r5ua_param_alias_of(Blks, 0, Nb, B0nm, Idx, Pnm, Pnm)
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_r11uc_inv_fix_ps(
                al_cdr(Ps),
                al_wrap((Idx + 1)),
                Blks,
                Nb,
                B0nm,
                B0Np,
                case al_truthy(Ok) of
                    true -> al_put(M, Pnm, true);
                    false -> M
                end
            )
    end.

%% Scan `iv` for `i64` `d = (l.shl x 3)` (`x` also `i64` with `sw[x] <= 56`) -> `sh3-m[d] = x`,
%% and `d = (l.val.bits p)` (`p` in `inv-m`) -> `vb-m[d] = p`.
% local
% -spec xa_air_r11uc_scan_iv(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r11uc_scan_iv(Iv, I, N, Vt, SwM, InvM, Sh3M, VbM) ->
    case (I >= N) of
        true -> al_cons(Sh3M, VbM);
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                (Op =:= "l.shl") andalso
                (xa_list_len(As) =:= 2) andalso
                (al_str(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins)))) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (al_str(xa_air_v_op_type(al_nth(0, As), Vt)) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                true -> X = xa_air_v_op_arg1(al_nth(0, As)),
                Wx = maps:get(X, SwM, nil),
                xa_air_r11uc_scan_iv(
                    Iv,
                    al_wrap((I + 1)),
                    N,
                    Vt,
                    SwM,
                    InvM,
                    case ((not (Wx =:= nil orelse Wx =:= [])) andalso (Wx > 0) andalso (Wx =< 56)) of
                        true -> al_put(Sh3M, D, X);
                        false -> Sh3M
                    end,
                    VbM
                );
                false -> case ((not (D =:= nil orelse D =:= [])) andalso
                    (Op =:= "l.val.bits") andalso
                    (xa_list_len(As) =:= 1) andalso
                    (al_str(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins)))) =:= "i64") andalso
                    (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                    maps:is_key(xa_air_v_op_arg1(al_car(As)), InvM)) of
                    true -> xa_air_r11uc_scan_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Vt,
                        SwM,
                        InvM,
                        Sh3M,
                        al_put(VbM, D, xa_air_v_op_arg1(al_car(As)))
                    );
                    false -> xa_air_r11uc_scan_iv(Iv, al_wrap((I + 1)), N, Vt, SwM, InvM, Sh3M, VbM)
                end
            end
    end.

% local
% -spec xa_air_r11uc_scan_blks(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r11uc_scan_blks(Blks, B, Nb, Vt, SwM, InvM, Sh3M, VbM) ->
    case (B >= Nb) of
        true -> al_cons(Sh3M, VbM);
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            R = xa_air_r11uc_scan_iv(Iv, 0, al_len(Iv), Vt, SwM, InvM, Sh3M, VbM),
            xa_air_r11uc_scan_blks(Blks, al_wrap((B + 1)), Nb, Vt, SwM, InvM, al_car(R), al_cdr(R))
    end.

%% Reuse any existing `(l.sar (l.val.bits p) 3)` already in `b0`, storing `(cons s3-var def-idx)` so uses in `b0`
%% only reuse it strictly after `def-idx` (guaranteeing SSA dominance in `b0` and across all `b >= 1`!).
% local
% -spec xa_air_r11uc_b0_exist(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r11uc_b0_exist(Iv, I, N, InvM, Vb0M, ExM) ->
    case (I >= N) of
        true -> ExM;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                (Op =:= "l.val.bits") andalso
                (xa_list_len(As) =:= 1) andalso
                (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_car(As)), InvM)) of
                true -> xa_air_r11uc_b0_exist(
                    Iv,
                    al_wrap((I + 1)),
                    N,
                    InvM,
                    al_put(Vb0M, D, xa_air_v_op_arg1(al_car(As))),
                    ExM
                );
                false -> case ((not (D =:= nil orelse D =:= [])) andalso
                    (Op =:= "l.sar") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                    maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), Vb0M) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                    true -> P = maps:get(xa_air_v_op_arg1(al_nth(0, As)), Vb0M, nil),
                    xa_air_r11uc_b0_exist(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        InvM,
                        Vb0M,
                        case maps:is_key(P, ExM) of
                            true -> ExM;
                            false -> al_put(ExM, P, al_cons(D, I))
                        end
                    );
                    false -> xa_air_r11uc_b0_exist(Iv, al_wrap((I + 1)), N, InvM, Vb0M, ExM)
                end
            end
    end.

% local
% -spec xa_air_r11uc_get_s3(string(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r11uc_get_s3(P, B, CurI, ExM, HoistM, Vt, Tk) ->
    Ex = maps:get(P, ExM, nil),
    case ((not (Ex =:= nil orelse Ex =:= [])) andalso ((B > 0) orelse (al_cdr(Ex) < CurI))) of
        true -> [al_car(Ex), HoistM, Tk];
        false -> case maps:is_key(P, HoistM) of
            true -> [al_nth(1, maps:get(P, HoistM, nil)), HoistM, Tk];
            false -> Hv = xa_air_opt_loop_fresh_blk("_r11cb_", "", al_len(Tk), Vt, Tk),
            Tk1 = al_put(Tk, Hv, true),
            Hs = xa_air_opt_loop_fresh_blk("_r11cs_", "", al_len(Tk1), Vt, Tk1),
            Tk2 = al_put(Tk1, Hs, true),
            [Hs, al_put(HoistM, P, [Hv, Hs]), Tk2]
        end
    end.

% local
% -spec xa_air_r11uc_rw_iv(list(), integer(), integer(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r11uc_rw_iv(Iv, I, N, B, Pe0, Sh3M, VbM, ExM, HoistM, Vt, Tk, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Iv
                end,
                HoistM,
                Tk,
                Chg
            ];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case (not ((not (D =:= nil orelse D =:= [])) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                al_truthy(xa_air_r11uc_cmp_op_p(Op)) andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var))) of
                true ->
                    xa_air_r11uc_rw_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        B,
                        Pe0,
                        Sh3M,
                        VbM,
                        ExM,
                        HoistM,
                        Vt,
                        Tk,
                        al_cons(Ins, Acc),
                        Chg
                    );
                false ->
                    V0 = xa_air_v_op_arg1(al_nth(0, As)),
                    V1 = xa_air_v_op_arg1(al_nth(1, As)),
                    HoistOk = ((B > 0) orelse (I >= Pe0)),
                    case (maps:is_key(V0, Sh3M) andalso maps:is_key(V1, Sh3M)) of
                        true -> Ni = xa_air_mk_inst(
                            xa_air_inst_dsts(Ins),
                            Op,
                            [[var, maps:get(V0, Sh3M, nil)], [var, maps:get(V1, Sh3M, nil)]],
                            nil,
                            xa_air_inst_src(Ins),
                            nil
                        ),
                        xa_air_r11uc_rw_iv(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            B,
                            Pe0,
                            Sh3M,
                            VbM,
                            ExM,
                            HoistM,
                            Vt,
                            Tk,
                            al_cons(Ni, Acc),
                            true
                        );
                        false -> case (al_truthy(HoistOk) andalso maps:is_key(V0, Sh3M) andalso maps:is_key(V1, VbM)) of
                            true -> Sr = xa_air_r11uc_get_s3(maps:get(V1, VbM, nil), B, I, ExM, HoistM, Vt, Tk),
                            Ni_1 = xa_air_mk_inst(
                                xa_air_inst_dsts(Ins),
                                Op,
                                [[var, maps:get(V0, Sh3M, nil)], [var, al_nth(0, Sr)]],
                                nil,
                                xa_air_inst_src(Ins),
                                nil
                            ),
                            xa_air_r11uc_rw_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                B,
                                Pe0,
                                Sh3M,
                                VbM,
                                ExM,
                                al_nth(1, Sr),
                                Vt,
                                al_nth(2, Sr),
                                al_cons(Ni_1, Acc),
                                true
                            );
                            false -> case (al_truthy(HoistOk) andalso maps:is_key(V0, VbM) andalso maps:is_key(V1, Sh3M)) of
                                true -> Sr_1 = xa_air_r11uc_get_s3(maps:get(V0, VbM, nil), B, I, ExM, HoistM, Vt, Tk),
                                Ni_2 = xa_air_mk_inst(
                                    xa_air_inst_dsts(Ins),
                                    Op,
                                    [[var, al_nth(0, Sr_1)], [var, maps:get(V1, Sh3M, nil)]],
                                    nil,
                                    xa_air_inst_src(Ins),
                                    nil
                                ),
                                xa_air_r11uc_rw_iv(
                                    Iv,
                                    al_wrap((I + 1)),
                                    N,
                                    B,
                                    Pe0,
                                    Sh3M,
                                    VbM,
                                    ExM,
                                    al_nth(1, Sr_1),
                                    Vt,
                                    al_nth(2, Sr_1),
                                    al_cons(Ni_2, Acc),
                                    true
                                );
                                false -> xa_air_r11uc_rw_iv(
                                    Iv,
                                    al_wrap((I + 1)),
                                    N,
                                    B,
                                    Pe0,
                                    Sh3M,
                                    VbM,
                                    ExM,
                                    HoistM,
                                    Vt,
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
% -spec xa_air_r11uc_rw_blks(list(), integer(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r11uc_rw_blks(Blks, B, Nb, Pe0, Sh3M, VbM, ExM, HoistM, Vt, Tk, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Blks
                end,
                HoistM,
                Chg
            ];
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_r11uc_rw_iv(Iv, 0, al_len(Iv), B, Pe0, Sh3M, VbM, ExM, HoistM, Vt, Tk, nil, nil),
            case al_truthy(al_nth(3, R)) of
                true ->
                    xa_air_r11uc_rw_blks(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Pe0,
                        Sh3M,
                        VbM,
                        ExM,
                        al_nth(1, R),
                        Vt,
                        al_nth(2, R),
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
                    xa_air_r11uc_rw_blks(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Pe0,
                        Sh3M,
                        VbM,
                        ExM,
                        al_nth(1, R),
                        Vt,
                        al_nth(2, R),
                        al_cons(Blk, Acc),
                        Chg
                    )
            end
    end.

% local
xa_air_r11uc_hoist_is(Ks, HoistM, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Pnm = al_car(Ks),
            Pr = maps:get(Pnm, HoistM, nil),
            Hv = al_nth(0, Pr),
            Hs = al_nth(1, Pr),
            I1 = xa_air_mk_inst([[Hv, "i64"]], "l.val.bits", [[var, Pnm]], nil, nil, nil),
            I2 = xa_air_mk_inst([[Hs, "i64"]], "l.sar", [[var, Hv], ['imm-i', 3]], nil, nil, nil),
            xa_air_r11uc_hoist_is(al_cdr(Ks), HoistM, [I2 | al_cons(I1, Acc)])
    end.

% local
% -spec xa_air_r11uc_prefix_end(list(), integer(), integer()) -> any().
xa_air_r11uc_prefix_end(Iv, I, N) ->
    case (I >= N) of
        true -> I;
        false ->
            Op = al_str(xa_air_inst_op(al_at(Iv, I))),
            case ((Op =:= "h.refine") orelse (Op =:= "h.arena.enter") orelse (Op =:= "h.arena.exit")) of
                true -> xa_air_r11uc_prefix_end(Iv, al_wrap((I + 1)), N);
                false -> I
            end
    end.

xa_air_opt_r11_untag_cmp_fn(Fn) ->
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
                    case (not (xa_list_len(Rpo) =:= Nb)) of
                        true -> Fn;
                        false ->
                            Pc = xa_air_opt_l_dp_pred_counts(Blks, 0, Nb, Bi, #{}),
                            B0 = al_at(Blks, 0),
                            B0nm = al_str(xa_air_blk_name(B0)),
                            B0Np = (begin
    C = maps:get(0, Pc, nil),
    case (C =:= nil orelse C =:= []) of
        true -> 0;
        false -> C
    end
end =< 2),
                            InvM = case al_truthy(B0Np) of
                                true -> xa_air_r11uc_inv_fix_ps(xa_air_blk_params(B0), 0, Blks, Nb, B0nm, true, #{});
                                false -> #{}
                            end,
                            SwM = al_nth(0, xa_air_r5ua_scan_rpo(Rpo, Blks, Vt, #{}, #{}, #{}, #{})),
                            Sr = xa_air_r11uc_scan_blks(Blks, 0, Nb, Vt, SwM, InvM, #{}, #{}),
                            Sh3M = al_car(Sr),
                            VbM = al_cdr(Sr),
                            case (al_len(Sh3M) =:= 0) of
                                true -> Fn;
                                false ->
                                    Iv0 = xa_air_blk_insts(B0),
                                    Pe0 = xa_air_r11uc_prefix_end(Iv0, 0, al_len(Iv0)),
                                    ExM = xa_air_r11uc_b0_exist(Iv0, 0, al_len(Iv0), InvM, #{}, #{}),
                                    Rr = xa_air_r11uc_rw_blks(Blks, 0, Nb, Pe0, Sh3M, VbM, ExM, #{}, Vt, #{}, nil, nil),
                                    case (not al_truthy(al_nth(2, Rr))) of
                                        true -> Fn;
                                        false ->
                                            B1 = al_nth(0, Rr),
                                            Hm = al_nth(1, Rr),
                                            B2 = case (al_len(Hm) =:= 0) of
                                                true -> B1;
                                                false ->
                                                    Nb0 = al_at(B1, 0),
                                                    Niv0 = xa_air_blk_insts(Nb0),
                                                    Pe = xa_air_r11uc_prefix_end(Niv0, 0, al_len(Niv0)),
                                                    His = xa_air_r11uc_hoist_is(maps:keys(Hm), Hm, nil),
                                                    Fiv = xa_air_list_to_vec(
                                                        xa_append_fast(
                                                            lists:reverse(xa_air_opt_gvn_prefix(Niv0, 0, Pe, nil)),
                                                            xa_append_fast(His, lists:reverse(xa_air_opt_gvn_prefix(Niv0, Pe, al_len(Niv0), nil)))
                                                        )
                                                    ),
                                                    xa_air_r2_apply_edits(
                                                        B1,
                                                        0,
                                                        Nb,
                                                        al_put(#{}, 0, xa_air_mk_blk(0, B0nm, xa_air_blk_params(Nb0), Fiv, xa_air_blk_term(Nb0), xa_air_blk_attrs(Nb0))),
                                                        nil
                                                    )
                                            end,
                                            xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, B2))
                                    end
                            end
                    end
            end
    end.

% local
xa_air_r11ss_i32_op_p(Op, I32M) ->
    Tg = xa_air_v_op_tag(Op),
    case (Tg =:= var) of
        true -> maps:is_key(xa_air_v_op_arg1(Op), I32M);
        false -> case (Tg =:= 'imm-i') of
            true -> V = xa_air_v_op_arg1(Op),
            case al_truthy(xa_air_s3_fixnum_p(V)) of
                true ->
                    ((V >= -2147483648) andalso (V =< 2147483647));
                false -> nil
            end;
            false -> nil
        end
    end.

% local
xa_air_r11ss_x8_op_p(Op, X8M) ->
    Tg = xa_air_v_op_tag(Op),
    case (Tg =:= var) of
        true -> maps:is_key(xa_air_v_op_arg1(Op), X8M);
        false -> case (Tg =:= 'imm-i') of
            true -> V = xa_air_v_op_arg1(Op),
            case al_truthy(xa_air_s3_fixnum_p(V)) of
                true ->
                    (((V band 7) =:= 0) andalso (V >= -17179869184) andalso (V =< 17179869176));
                false -> nil
            end;
            false -> nil
        end
    end.

% local
xa_air_r11ss_i32f_param_p(P) ->
    case (al_str(xa_air_v_param_type(P)) =:= "val") of
        true ->
            case (xa_list_len(P) >= 3) of
                true ->
                    xa_air_r11ss_i32f_fs(al_nth(2, P), nil, nil);
                false -> nil
            end;
        false -> nil
    end.

% local
xa_air_r11ss_i32f_fs(Fs, Hf, Hr) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> case al_truthy(Hf) of true -> Hr; false -> nil end;
        false -> case (al_str(al_car(Fs)) =:= "fix") of
            true -> xa_air_r11ss_i32f_fs(al_cdr(Fs), true, Hr);
            false -> case (al_pairp(al_car(Fs)) andalso
                (al_str(al_car(al_car(Fs))) =:= "range") andalso
                (xa_list_len(al_car(Fs)) =:= 3) andalso
                al_truthy(xa_air_s3_fixnum_p(al_nth(1, al_car(Fs)))) andalso
                al_truthy(xa_air_s3_fixnum_p(al_nth(2, al_car(Fs)))) andalso
                (al_nth(1, al_car(Fs)) >= -2147483648) andalso
                (al_nth(2, al_car(Fs)) =< 2147483647)) of
                true -> xa_air_r11ss_i32f_fs(al_cdr(Fs), Hf, true);
                false -> xa_air_r11ss_i32f_fs(al_cdr(Fs), Hf, Hr)
            end
        end
    end.

% local
% -spec xa_air_r11ss_collect_i32f(list(), integer(), integer(), any()) -> any().
xa_air_r11ss_collect_i32f(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            xa_air_r11ss_collect_i32f(
                Blks,
                al_wrap((B + 1)),
                Nb,
                xa_air_r11ss_ci32f_ps(xa_air_blk_params(al_at(Blks, B)), M)
            )
    end.

% local
xa_air_r11ss_ci32f_ps(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            P = al_car(Ps),
            xa_air_r11ss_ci32f_ps(
                al_cdr(Ps),
                case al_truthy(xa_air_r11ss_i32f_param_p(P)) of
                    true -> al_put(M, xa_air_v_param_name(P), true);
                    false -> M
                end
            )
    end.

% local
% -spec xa_air_r11ss_scan_iv(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r11ss_scan_iv(Iv, I, N, Vt, I32fM, I32M, X8M, Chg) ->
    case (I >= N) of
        true -> [I32M, X8M, Chg];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((D =:= nil orelse D =:= []) orelse
                (not (al_str(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins)))) =:= "i64"))) of
                true -> xa_air_r11ss_scan_iv(Iv, al_wrap((I + 1)), N, Vt, I32fM, I32M, X8M, Chg);
                false -> case ((not maps:is_key(D, I32M)) andalso
                    (Op =:= "l.sext") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                    (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                    al_truthy(begin
                        Sty = al_str(xa_air_v_op_type(al_nth(1, As), Vt)),
                        ((Sty =:= "i32") orelse (Sty =:= "i16") orelse (Sty =:= "i8") orelse (Sty =:= "b1"))
                    end)) of
                    true -> xa_air_r11ss_scan_iv(Iv, al_wrap((I + 1)), N, Vt, I32fM, al_put(I32M, D, true), X8M, true);
                    false -> case ((not maps:is_key(D, I32M)) andalso
                        (Op =:= "l.zext") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                        (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                        al_truthy(begin
                            Sty_1 = al_str(xa_air_v_op_type(al_nth(1, As), Vt)),
                            ((Sty_1 =:= "i16") orelse (Sty_1 =:= "i8") orelse (Sty_1 =:= "b1"))
                        end)) of
                        true -> xa_air_r11ss_scan_iv(Iv, al_wrap((I + 1)), N, Vt, I32fM, al_put(I32M, D, true), X8M, true);
                        false -> case ((not maps:is_key(D, I32M)) andalso
                            (Op =:= "l.select") andalso
                            (xa_list_len(As) =:= 3) andalso
                            al_truthy(xa_air_r11ss_i32_op_p(al_nth(1, As), I32M)) andalso
                            al_truthy(xa_air_r11ss_i32_op_p(al_nth(2, As), I32M))) of
                            true -> xa_air_r11ss_scan_iv(Iv, al_wrap((I + 1)), N, Vt, I32fM, al_put(I32M, D, true), X8M, true);
                            false -> case ((not maps:is_key(D, I32M)) andalso
                                (Op =:= "l.sar") andalso
                                (xa_list_len(As) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), X8M) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                                true -> xa_air_r11ss_scan_iv(Iv, al_wrap((I + 1)), N, Vt, I32fM, al_put(I32M, D, true), X8M, true);
                                false -> case ((not maps:is_key(D, X8M)) andalso
                                    (Op =:= "l.val.bits") andalso
                                    (xa_list_len(As) =:= 1) andalso
                                    (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                                    maps:is_key(xa_air_v_op_arg1(al_car(As)), I32fM)) of
                                    true -> xa_air_r11ss_scan_iv(Iv, al_wrap((I + 1)), N, Vt, I32fM, I32M, al_put(X8M, D, true), true);
                                    false -> case ((not maps:is_key(D, X8M)) andalso
                                        (Op =:= "l.shl") andalso
                                        (xa_list_len(As) =:= 2) andalso
                                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                        maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), I32M) andalso
                                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                        (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                                        true -> xa_air_r11ss_scan_iv(Iv, al_wrap((I + 1)), N, Vt, I32fM, I32M, al_put(X8M, D, true), true);
                                        false -> xa_air_r11ss_scan_iv(Iv, al_wrap((I + 1)), N, Vt, I32fM, I32M, X8M, Chg)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

% local
% -spec xa_air_r11ss_scan_blks(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r11ss_scan_blks(Blks, B, Nb, Vt, I32fM, I32M, X8M, Chg) ->
    case (B >= Nb) of
        true -> [I32M, X8M, Chg];
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            R = xa_air_r11ss_scan_iv(Iv, 0, al_len(Iv), Vt, I32fM, I32M, X8M, Chg),
            xa_air_r11ss_scan_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Vt,
                I32fM,
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R)
            )
    end.

% local
% -spec xa_air_r11ss_args_ok(any(), integer(), string(), any(), any(), any()) -> any().
xa_air_r11ss_args_ok(Argss, Pi, Pn, M, IsX8, Seen) ->
    case (Argss =:= nil orelse Argss =:= []) of
        true -> Seen;
        false ->
            As = al_car(Argss),
            case (Pi >= xa_list_len(As)) of
                true -> bad;
                false ->
                    A = al_nth(Pi, As),
                    case ((xa_air_v_op_tag(A) =:= var) andalso (xa_air_v_op_arg1(A) =:= Pn)) of
                        true -> xa_air_r11ss_args_ok(al_cdr(Argss), Pi, Pn, M, IsX8, Seen);
                        false -> case al_truthy(case al_truthy(IsX8) of
                            true -> xa_air_r11ss_x8_op_p(A, M);
                            false -> xa_air_r11ss_i32_op_p(A, M)
                        end) of
                            true -> xa_air_r11ss_args_ok(al_cdr(Argss), Pi, Pn, M, IsX8, true);
                            false -> bad
                        end
                    end
            end
    end.

% local
% -spec xa_air_r11ss_scan_ps(any(), integer(), any(), any(), any(), any()) -> any().
xa_air_r11ss_scan_ps(Ps, Pi, Argss, I32M, X8M, Chg) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Argss =:= nil orelse Argss =:= [])) of
        true -> [I32M, X8M, Chg];
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            case (not (al_str(xa_air_v_param_type(P)) =:= "i64")) of
                true -> xa_air_r11ss_scan_ps(al_cdr(Ps), al_wrap((Pi + 1)), Argss, I32M, X8M, Chg);
                false ->
                    Ok32 = ((not maps:is_key(Pn, I32M)) andalso
                        (xa_air_r11ss_args_ok(Argss, Pi, Pn, I32M, nil, nil) =:= true)),
                    Okx8 = ((not maps:is_key(Pn, X8M)) andalso
                        (xa_air_r11ss_args_ok(Argss, Pi, Pn, X8M, true, nil) =:= true)),
                    xa_air_r11ss_scan_ps(
                        al_cdr(Ps),
                        al_wrap((Pi + 1)),
                        Argss,
                        case al_truthy(Ok32) of
                            true -> al_put(I32M, Pn, true);
                            false -> I32M
                        end,
                        case al_truthy(Okx8) of
                            true -> al_put(X8M, Pn, true);
                            false -> X8M
                        end,
                        case Chg of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case Ok32 of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Okx8 end
                        end
                    )
            end
    end.

% local
% -spec xa_air_r11ss_scan_pblks(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r11ss_scan_pblks(Blks, B, Nb, It, IncM, I32M, X8M, Chg) ->
    case (B >= Nb) of
        true -> [I32M, X8M, Chg];
        false ->
            Blk = al_at(Blks, B),
            Bnm = al_str(xa_air_blk_name(Blk)),
            case (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) orelse maps:is_key(Bnm, It)) of
                true -> xa_air_r11ss_scan_pblks(Blks, al_wrap((B + 1)), Nb, It, IncM, I32M, X8M, Chg);
                false ->
                    R = xa_air_r11ss_scan_ps(xa_air_blk_params(Blk), 0, maps:get(Bnm, IncM, nil), I32M, X8M, Chg),
                    xa_air_r11ss_scan_pblks(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        It,
                        IncM,
                        al_nth(0, R),
                        al_nth(1, R),
                        al_nth(2, R)
                    )
            end
    end.

% local
% -spec xa_air_r11ss_fix_inc(list(), integer(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_r11ss_fix_inc(Blks, Nb, It, IncM, Vt, I32fM, I32M, X8M, Rem) ->
    case (Rem =< 0) of
        true -> al_cons(I32M, X8M);
        false ->
            R1 = xa_air_r11ss_scan_blks(Blks, 0, Nb, Vt, I32fM, I32M, X8M, nil),
            R2 = xa_air_r11ss_scan_pblks(Blks, 1, Nb, It, IncM, al_nth(0, R1), al_nth(1, R1), al_nth(2, R1)),
            case al_truthy(al_nth(2, R2)) of
                true ->
                    xa_air_r11ss_fix_inc(
                        Blks,
                        Nb,
                        It,
                        IncM,
                        Vt,
                        I32fM,
                        al_nth(0, R2),
                        al_nth(1, R2),
                        al_wrap((Rem - 1))
                    );
                false -> al_cons(al_nth(0, R2), al_nth(1, R2))
            end
    end.

% local
% -spec xa_air_r11ss_fix(list(), integer(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_r11ss_fix(Blks, Nb, It, Vt, I32fM, I32M, X8M, Rem) ->
    xa_air_r11ss_fix_inc(
        Blks,
        Nb,
        It,
        xa_air_r5_collect_inc_args(Blks, 0, Nb, #{}),
        Vt,
        I32fM,
        I32M,
        X8M,
        Rem
    ).

% local
% -spec xa_air_r11ss_collect_maps(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r11ss_collect_maps(Blks, B, Nb, I32M, M8, TrM, SrM) ->
    case (B >= Nb) of
        true -> al_cons(TrM, SrM);
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            R = xa_air_r11ss_cm_iv(Iv, 0, al_len(Iv), I32M, M8, TrM, SrM),
            xa_air_r11ss_collect_maps(Blks, al_wrap((B + 1)), Nb, I32M, M8, al_car(R), al_cdr(R))
    end.

% local
% -spec xa_air_r11ss_cm_iv(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r11ss_cm_iv(Iv, I, N, I32M, M8, TrM, SrM) ->
    case (I >= N) of
        true -> al_cons(TrM, SrM);
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                (Op =:= "l.trunc") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), I32M)) of
                true -> xa_air_r11ss_cm_iv(
                    Iv,
                    al_wrap((I + 1)),
                    N,
                    I32M,
                    M8,
                    al_put(TrM, D, xa_air_v_op_arg1(al_nth(1, As))),
                    SrM
                );
                false -> case ((not (D =:= nil orelse D =:= [])) andalso
                    (Op =:= "l.sar") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                    maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), M8) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                    true -> xa_air_r11ss_cm_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        I32M,
                        M8,
                        TrM,
                        al_put(SrM, D, xa_air_v_op_arg1(al_nth(0, As)))
                    );
                    false -> xa_air_r11ss_cm_iv(Iv, al_wrap((I + 1)), N, I32M, M8, TrM, SrM)
                end
            end
    end.

%% Collect all rewrite candidates `d -> rep` without deleting yet, transitively resolve chains (`d2 -> d1 -> x`)
%% so NO surviving reference can ever name a deleted instruction, then drop only resolved keys and substitute!
% local
% -spec xa_air_r11ss_find_iv(any(), list(), list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r11ss_find_iv(Fn, Blks, Iv, I, N, TrM, SrM, SubM) ->
    case (I >= N) of
        true -> SubM;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            Rep = case ((not (D =:= nil orelse D =:= [])) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                (Op =:= "l.sext") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), TrM) andalso
                al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_put(#{}, D, true)))) of
                true -> maps:get(xa_air_v_op_arg1(al_nth(1, As)), TrM, nil);
                false -> case ((not (D =:= nil orelse D =:= [])) andalso
                    al_null(xa_air_inst_facts(Ins)) andalso
                    (Op =:= "l.shl") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                    maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), SrM) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) =:= 3) andalso
                    al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_put(#{}, D, true)))) of
                    true -> maps:get(xa_air_v_op_arg1(al_nth(0, As)), SrM, nil);
                    false -> nil
                end
            end,
            xa_air_r11ss_find_iv(
                Fn,
                Blks,
                Iv,
                al_wrap((I + 1)),
                N,
                TrM,
                SrM,
                case ((not (Rep =:= nil orelse Rep =:= [])) andalso (not (Rep =:= D))) of
                    true -> al_put(SubM, D, Rep);
                    false -> SubM
                end
            )
    end.

% local
% -spec xa_air_r11ss_find_blks(any(), list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r11ss_find_blks(Fn, Blks, B, Nb, TrM, SrM, SubM) ->
    case (B >= Nb) of
        true -> SubM;
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            xa_air_r11ss_find_blks(
                Fn,
                Blks,
                al_wrap((B + 1)),
                Nb,
                TrM,
                SrM,
                xa_air_r11ss_find_iv(Fn, Blks, Iv, 0, al_len(Iv), TrM, SrM, SubM)
            )
    end.

% local
% -spec xa_air_r11ss_chase(any(), any(), integer()) -> any().
xa_air_r11ss_chase(V, RawM, Fuel) ->
    case (Fuel =< 0) of
        true -> nil;
        false -> case maps:is_key(V, RawM) of
            true -> xa_air_r11ss_chase(maps:get(V, RawM, nil), RawM, al_wrap((Fuel - 1)));
            false -> V
        end
    end.

% local
xa_air_r11ss_resolve(Ks, RawM, OutM) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> OutM;
        false ->
            D = al_car(Ks),
            Fin = xa_air_r11ss_chase(maps:get(D, RawM, nil), RawM, 32),
            xa_air_r11ss_resolve(
                al_cdr(Ks),
                RawM,
                case ((not (Fin =:= nil orelse Fin =:= [])) andalso (not (Fin =:= D))) of
                    true -> al_put(OutM, D, [var, Fin]);
                    false -> OutM
                end
            )
    end.

% local
% -spec xa_air_r11ss_drop_iv(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r11ss_drop_iv(Iv, I, N, DropM, Acc, Chg) ->
    case (I >= N) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Iv
end, Chg);
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso maps:is_key(D, DropM)) of
                true -> xa_air_r11ss_drop_iv(Iv, al_wrap((I + 1)), N, DropM, Acc, true);
                false -> xa_air_r11ss_drop_iv(Iv, al_wrap((I + 1)), N, DropM, al_cons(Ins, Acc), Chg)
            end
    end.

% local
% -spec xa_air_r11ss_drop_blks(list(), integer(), integer(), any(), any()) -> any().
xa_air_r11ss_drop_blks(Blks, B, Nb, DropM, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_r11ss_drop_iv(Iv, 0, al_len(Iv), DropM, nil, nil),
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
            xa_air_r11ss_drop_blks(Blks, al_wrap((B + 1)), Nb, DropM, al_cons(Nbk, Acc))
    end.

% local
% -spec xa_air_r11ss_rounds(any(), integer()) -> any().
xa_air_r11ss_rounds(Fn, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case ((Nb < 1) orelse (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
                true -> Fn;
                false ->
                    Vt = xa_air_fn_valtbl(Fn),
                    It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                    I32fM = xa_air_r11ss_collect_i32f(Blks, 0, Nb, #{}),
                    Fx = xa_air_r11ss_fix(Blks, Nb, It, Vt, I32fM, #{}, #{}, 4),
                    M8 = xa_air_r6_r3lp_collect_m8(Blks, Nb, nil, Vt),
                    Cm = xa_air_r11ss_collect_maps(Blks, 0, Nb, al_car(Fx), M8, #{}, #{}),
                    case ((al_len(al_car(Cm)) =:= 0) andalso (al_len(al_cdr(Cm)) =:= 0)) of
                        true -> Fn;
                        false ->
                            RawM = xa_air_r11ss_find_blks(Fn, Blks, 0, Nb, al_car(Cm), al_cdr(Cm), #{}),
                            SubM = case (al_len(RawM) =:= 0) of
                                true -> #{};
                                false -> xa_air_r11ss_resolve(maps:keys(RawM), RawM, #{})
                            end,
                            case (al_len(SubM) =:= 0) of
                                true -> Fn;
                                false ->
                                    B0 = xa_air_r11ss_drop_blks(Blks, 0, Nb, SubM, nil),
                                    B1 = xa_air_r5_sub_blks(B0, 0, Nb, SubM, nil),
                                    F1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, B1)),
                                    xa_air_r11ss_rounds(F1, al_wrap((Rem - 1)))
                            end
                    end
            end
    end.

xa_air_opt_r11_i32_sext_shl_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            F1 = xa_air_r11ss_rounds(Fn, 3),
            case (F1 =:= Fn) of
                true -> Fn;
                false -> xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(F1))
            end
    end.

%% Map `v -> (untagged-i64-op)` for `(h.const (i K))` (`K` in `i32`) and `(l.fix.word (l.shl u 3)) (tag0)`.
% local
% -spec xa_air_r12fs_scan_iv(list(), integer(), integer(), any(), any()) -> any().
xa_air_r12fs_scan_iv(Iv, I, N, ShlM, Vm) ->
    case (I >= N) of
        true -> Vm;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            D = xa_air_r4_one_dst(Ins),
            As = xa_air_inst_args(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                (Op =:= "h.const") andalso
                (xa_list_len(As) =:= 1) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_car(As)))) andalso
                (xa_air_v_op_arg1(al_car(As)) >= -2147483648) andalso
                (xa_air_v_op_arg1(al_car(As)) =< 2147483647)) of
                true -> xa_air_r12fs_scan_iv(
                    Iv,
                    al_wrap((I + 1)),
                    N,
                    ShlM,
                    al_put(Vm, D, ['imm-i', xa_air_v_op_arg1(al_car(As))])
                );
                false -> case ((not (D =:= nil orelse D =:= [])) andalso
                    (Op =:= "l.fix.word") andalso
                    (xa_list_len(As) =:= 1) andalso
                    (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                    al_truthy(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(Ins), "tag0")) andalso
                    maps:is_key(xa_air_v_op_arg1(al_car(As)), ShlM)) of
                    true -> xa_air_r12fs_scan_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        ShlM,
                        al_put(Vm, D, [var, maps:get(xa_air_v_op_arg1(al_car(As)), ShlM, nil)])
                    );
                    false -> xa_air_r12fs_scan_iv(Iv, al_wrap((I + 1)), N, ShlM, Vm)
                end
            end
    end.

% local
% -spec xa_air_r12fs_scan_blks(list(), integer(), integer(), any(), any()) -> any().
xa_air_r12fs_scan_blks(Blks, B, Nb, ShlM, Vm) ->
    case (B >= Nb) of
        true -> Vm;
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            xa_air_r12fs_scan_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                ShlM,
                xa_air_r12fs_scan_iv(Iv, 0, al_len(Iv), ShlM, Vm)
            )
    end.

% local
xa_air_r12fs_facts_ok_p(Fs) ->
    ((Fs =:= nil orelse Fs =:= []) orelse
        ((is_list(Fs) andalso Fs =/= []) andalso
            al_null(al_cdr(Fs)) andalso
            (al_str(al_car(Fs)) =:= "fix"))).

% local
% -spec xa_air_r12fs_rw_iv(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r12fs_rw_iv(Iv, I, N, Vm, Vt, Tk, Acc, Chg) ->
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
            case ((not (D =:= nil orelse D =:= [])) andalso
                (Op =:= "l.select") andalso
                (xa_list_len(As) =:= 3) andalso
                (al_str(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins)))) =:= "val") andalso
                al_truthy(xa_air_r12fs_facts_ok_p(xa_air_inst_facts(Ins))) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), Vm) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_nth(2, As)), Vm)) of
                true ->
                    U0 = maps:get(xa_air_v_op_arg1(al_nth(1, As)), Vm, nil),
                    U1 = maps:get(xa_air_v_op_arg1(al_nth(2, As)), Vm, nil),
                    Du = xa_air_opt_loop_fresh_blk("_r12fs_u_", "", al_len(Tk), Vt, Tk),
                    Tk1 = al_put(Tk, Du, true),
                    Ds = xa_air_opt_loop_fresh_blk("_r12fs_s_", "", al_len(Tk1), Vt, Tk1),
                    Tk2 = al_put(Tk1, Ds, true),
                    ISel = xa_air_mk_inst([[Du, "i64"]], "l.select", [al_nth(0, As), U0, U1], nil, xa_air_inst_src(Ins), nil),
                    IShl = xa_air_mk_inst([[Ds, "i64"]], "l.shl", [[var, Du], ['imm-i', 3]], nil, xa_air_inst_src(Ins), nil),
                    IFw = xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        "l.fix.word",
                        [[var, Ds]],
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        [["tag0", true]]
                    ),
                    xa_air_r12fs_rw_iv(Iv, al_wrap((I + 1)), N, Vm, Vt, Tk2, [IFw | [IShl | al_cons(ISel, Acc)]], true);
                false -> xa_air_r12fs_rw_iv(Iv, al_wrap((I + 1)), N, Vm, Vt, Tk, al_cons(Ins, Acc), Chg)
            end
    end.

% local
% -spec xa_air_r12fs_rw_blks(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r12fs_rw_blks(Blks, B, Nb, Vm, Vt, Tk, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blks
end, Chg);
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_r12fs_rw_iv(Iv, 0, al_len(Iv), Vm, Vt, Tk, nil, nil),
            case al_truthy(al_nth(2, R)) of
                true ->
                    xa_air_r12fs_rw_blks(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Vm,
                        Vt,
                        al_nth(1, R),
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
                false -> xa_air_r12fs_rw_blks(Blks, al_wrap((B + 1)), Nb, Vm, Vt, al_nth(1, R), al_cons(Blk, Acc), Chg)
            end
    end.

% local
% -spec xa_air_r12fs_rounds(any(), integer(), any()) -> any().
xa_air_r12fs_rounds(Fn, Rem, Chg) ->
    case (Rem =< 0) of
        true -> al_cons(Fn, Chg);
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case ((Nb < 1) orelse (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
                true -> al_cons(Fn, Chg);
                false ->
                    Vt = xa_air_fn_valtbl(Fn),
                    It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                    I32fM = xa_air_r11ss_collect_i32f(Blks, 0, Nb, #{}),
                    I32M = al_car(xa_air_r11ss_fix(Blks, Nb, It, Vt, I32fM, #{}, #{}, 4)),
                    ShlM = xa_air_r10fm_scan_shl_blks(Blks, 0, Nb, xa_air_r12fs_i32_to_sw(maps:keys(I32M), #{}), #{}),
                    Vm = xa_air_r12fs_scan_blks(Blks, 0, Nb, ShlM, #{}),
                    case (al_len(Vm) =:= 0) of
                        true -> al_cons(Fn, Chg);
                        false ->
                            Rr = xa_air_r12fs_rw_blks(Blks, 0, Nb, Vm, Vt, #{}, nil, nil),
                            case (not al_truthy(al_cdr(Rr))) of
                                true -> al_cons(Fn, Chg);
                                false ->
                                    F1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, al_car(Rr))),
                                    xa_air_r12fs_rounds(F1, al_wrap((Rem - 1)), true)
                            end
                    end
            end
    end.

% local
xa_air_r12fs_i32_to_sw(Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false -> xa_air_r12fs_i32_to_sw(al_cdr(Ks), al_put(M, al_car(Ks), 32))
    end.

xa_air_opt_r12_unbox_fix_sel_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            R = xa_air_r12fs_rounds(Fn, 4, nil),
            case al_truthy(al_cdr(R)) of
                true -> xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(al_car(R)));
                false -> al_car(R)
            end
    end.

%% Classify `h.const` vars by truthiness: `nil -> 0`, `t` or `(i K)` -> `1`!
% local
% -spec xa_air_r12nm_scan_c_iv(list(), integer(), integer(), any()) -> any().
xa_air_r12nm_scan_c_iv(Iv, I, N, Cm) ->
    case (I >= N) of
        true -> Cm;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            D = xa_air_r4_one_dst(Ins),
            As = xa_air_inst_args(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso (Op =:= "h.const") andalso (xa_list_len(As) =:= 1)) of
                true ->
                    A = al_car(As),
                    Tg = xa_air_v_op_tag(A),
                    case (Tg =:= 'imm-nil') of
                        true -> xa_air_r12nm_scan_c_iv(Iv, al_wrap((I + 1)), N, al_put(Cm, D, 0));
                        false -> case ((Tg =:= 'imm-t') orelse (Tg =:= 'imm-i')) of
                            true -> xa_air_r12nm_scan_c_iv(Iv, al_wrap((I + 1)), N, al_put(Cm, D, 1));
                            false -> xa_air_r12nm_scan_c_iv(Iv, al_wrap((I + 1)), N, Cm)
                        end
                    end;
                false -> xa_air_r12nm_scan_c_iv(Iv, al_wrap((I + 1)), N, Cm)
            end
    end.

% local
% -spec xa_air_r12nm_scan_c_blks(list(), integer(), integer(), any()) -> any().
xa_air_r12nm_scan_c_blks(Blks, B, Nb, Cm) ->
    case (B >= Nb) of
        true -> Cm;
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            xa_air_r12nm_scan_c_blks(Blks, al_wrap((B + 1)), Nb, xa_air_r12nm_scan_c_iv(Iv, 0, al_len(Iv), Cm))
    end.

%% Also classify `(l.select cond a b)` where `a, b` are in `cm` with opposite nilness -> `(list cond a-nil b-nil)`!
% local
% -spec xa_air_r12nm_scan_s_iv(list(), integer(), integer(), any(), any()) -> any().
xa_air_r12nm_scan_s_iv(Iv, I, N, Cm, Sm) ->
    case (I >= N) of
        true -> Sm;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            D = xa_air_r4_one_dst(Ins),
            As = xa_air_inst_args(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                (Op =:= "l.select") andalso
                (xa_list_len(As) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), Cm) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_nth(2, As)), Cm)) of
                true ->
                    xa_air_r12nm_scan_s_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Cm,
                        al_put(Sm, D, [
                            al_nth(0, As),
                            maps:get(xa_air_v_op_arg1(al_nth(1, As)), Cm, nil),
                            maps:get(xa_air_v_op_arg1(al_nth(2, As)), Cm, nil)
                        ])
                    );
                false -> xa_air_r12nm_scan_s_iv(Iv, al_wrap((I + 1)), N, Cm, Sm)
            end
    end.

% local
% -spec xa_air_r12nm_scan_s_blks(list(), integer(), integer(), any(), any()) -> any().
xa_air_r12nm_scan_s_blks(Blks, B, Nb, Cm, Sm) ->
    case (B >= Nb) of
        true -> Sm;
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            xa_air_r12nm_scan_s_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Cm,
                xa_air_r12nm_scan_s_iv(Iv, 0, al_len(Iv), Cm, Sm)
            )
    end.

%% Verify `pnm` has `uc == 1` used ONLY in `vb = (l.val.bits pnm)` (`uc[vb] == 1`) used ONLY in `(l.eq|l.ne vb (i 7))`.
% local
% -spec xa_air_r12nm_find_vb(list(), integer(), integer(), string()) -> any().
xa_air_r12nm_find_vb(Blks, B, Nb, Pnm) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            R = xa_air_r12nm_fvb_iv(Iv, 0, al_len(Iv), Pnm),
            case (not (R =:= nil orelse R =:= [])) of
                true -> R;
                false -> xa_air_r12nm_find_vb(Blks, al_wrap((B + 1)), Nb, Pnm)
            end
    end.

% local
% -spec xa_air_r12nm_fvb_iv(list(), integer(), integer(), string()) -> any().
xa_air_r12nm_fvb_iv(Iv, I, N, Pnm) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            As = xa_air_inst_args(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                (al_str(xa_air_inst_op(Ins)) =:= "l.val.bits") andalso
                (xa_list_len(As) =:= 1) andalso
                (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                (xa_air_v_op_arg1(al_car(As)) =:= Pnm)) of
                true -> D;
                false -> xa_air_r12nm_fvb_iv(Iv, al_wrap((I + 1)), N, Pnm)
            end
    end.

% local
% -spec xa_air_r12nm_has_eq7_blks(list(), integer(), integer(), string()) -> any().
xa_air_r12nm_has_eq7_blks(Blks, B, Nb, Vb) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            case al_truthy(xa_air_r12nm_heq7_iv(Iv, 0, al_len(Iv), Vb)) of
                true -> true;
                false -> xa_air_r12nm_has_eq7_blks(Blks, al_wrap((B + 1)), Nb, Vb)
            end
    end.

% local
% -spec xa_air_r12nm_heq7_iv(list(), integer(), integer(), string()) -> any().
xa_air_r12nm_heq7_iv(Iv, I, N, Vb) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case (((Op =:= "l.eq") orelse (Op =:= "l.ne")) andalso
                (xa_list_len(As) =:= 2) andalso
                (((xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, As)) =:= Vb) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) =:= 7)) orelse
                    ((xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) =:= Vb) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(0, As)) =:= 7)))) of
                true -> true;
                false -> xa_air_r12nm_heq7_iv(Iv, al_wrap((I + 1)), N, Vb)
            end
    end.

% local
% -spec xa_air_r12nm_check_ref(any(), string(), integer(), any(), any(), integer()) -> any().
xa_air_r12nm_check_ref(Ref, Mnm, Pidx, Cm, Sm, Cnt) ->
    case (not ((xa_air_v_op_tag(Ref) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(Ref)) =:= Mnm))) of
        true -> Cnt;
        false ->
            As = xa_air_v_op_arg2(Ref),
            case (Pidx >= xa_list_len(As)) of
                true -> -1;
                false ->
                    A = al_nth(Pidx, As),
                    case ((xa_air_v_op_tag(A) =:= var) andalso
                        (maps:is_key(xa_air_v_op_arg1(A), Cm) orelse maps:is_key(xa_air_v_op_arg1(A), Sm))) of
                        true -> al_wrap((Cnt + 1));
                        false -> -1
                    end
            end
    end.

% local
% -spec xa_air_r12nm_check_edges(list(), integer(), integer(), integer(), string(), integer(), any(), any(), integer()) -> any().
xa_air_r12nm_check_edges(Blks, B, Nb, Mb, Mnm, Pidx, Cm, Sm, Cnt) ->
    case (Cnt < 0) of
        true -> -1;
        false -> case (B >= Nb) of
            true -> Cnt;
            false -> Tm = xa_air_blk_term(al_at(Blks, B)),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> xa_air_r12nm_check_edges(Blks, al_wrap((B + 1)), Nb, Mb, Mnm, Pidx, Cm, Sm, Cnt);
                false ->
                    Top = al_str(xa_air_term_op(Tm)),
                    Tas = xa_air_term_args(Tm),
                    case ((Top =:= "jump") andalso (xa_list_len(Tas) =:= 1)) of
                        true -> R0 = al_nth(0, Tas),
                        H = ((xa_air_v_op_tag(R0) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(R0)) =:= Mnm)),
                        case (al_truthy(H) andalso (B =:= Mb)) of
                            true -> -1;
                            false ->
                                xa_air_r12nm_check_edges(
                                    Blks,
                                    al_wrap((B + 1)),
                                    Nb,
                                    Mb,
                                    Mnm,
                                    Pidx,
                                    Cm,
                                    Sm,
                                    xa_air_r12nm_check_ref(R0, Mnm, Pidx, Cm, Sm, Cnt)
                                )
                        end;
                        false -> case ((Top =:= "br") andalso (xa_list_len(Tas) =:= 3)) of
                            true -> R1 = al_nth(1, Tas),
                            R2 = al_nth(2, Tas),
                            H1 = ((xa_air_v_op_tag(R1) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(R1)) =:= Mnm)),
                            H2 = ((xa_air_v_op_tag(R2) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(R2)) =:= Mnm)),
                            case ((al_truthy(H1) orelse al_truthy(H2)) andalso (B =:= Mb)) of
                                true -> -1;
                                false ->
                                    C1 = xa_air_r12nm_check_ref(R1, Mnm, Pidx, Cm, Sm, Cnt),
                                    C2 = case (C1 < 0) of
                                        true -> -1;
                                        false -> xa_air_r12nm_check_ref(R2, Mnm, Pidx, Cm, Sm, C1)
                                    end,
                                    xa_air_r12nm_check_edges(Blks, al_wrap((B + 1)), Nb, Mb, Mnm, Pidx, Cm, Sm, C2)
                            end;
                            false -> case al_truthy(xa_air_r9um_refs_blk_p(Tas, Mnm)) of
                                true -> -1;
                                false -> xa_air_r12nm_check_edges(Blks, al_wrap((B + 1)), Nb, Mb, Mnm, Pidx, Cm, Sm, Cnt)
                            end
                        end
                    end
            end
        end
    end.

% local
% -spec xa_air_r12nm_find_ps(any(), list(), integer(), integer(), string(), any(), integer(), any(), any(), any()) -> any().
xa_air_r12nm_find_ps(Fn, Blks, Nb, Mb, Mnm, Ps, Pidx, UcM, Cm, Sm) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false ->
            P = al_car(Ps),
            Pnm = xa_air_v_param_name(P),
            case ((al_str(xa_air_v_param_type(P)) =:= "val") andalso
                al_null(xa_air_v_param_facts(P)) andalso
                (maps:get(Pnm, UcM, nil) =:= 1) andalso
                al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_put(#{}, Pnm, true))) andalso
                (xa_air_r12nm_check_edges(Blks, 0, Nb, Mb, Mnm, Pidx, Cm, Sm, 0) >= 2)) of
                true ->
                    Vb = xa_air_r12nm_find_vb(Blks, 0, Nb, Pnm),
                    case ((not (Vb =:= nil orelse Vb =:= [])) andalso
                        (maps:get(Vb, UcM, nil) =:= 1) andalso
                        al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_put(#{}, Vb, true))) andalso
                        al_truthy(xa_air_r12nm_has_eq7_blks(Blks, 0, Nb, Vb))) of
                        true -> [Mb, Mnm, Pidx, Pnm, Vb];
                        false -> xa_air_r12nm_find_ps(Fn, Blks, Nb, Mb, Mnm, al_cdr(Ps), al_wrap((Pidx + 1)), UcM, Cm, Sm)
                    end;
                false -> xa_air_r12nm_find_ps(Fn, Blks, Nb, Mb, Mnm, al_cdr(Ps), al_wrap((Pidx + 1)), UcM, Cm, Sm)
            end
    end.

% local
% -spec xa_air_r12nm_find(any(), list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r12nm_find(Fn, Blks, B, Nb, Pc, It, UcM, Cm, Sm) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blks, B),
            Bnm = al_str(xa_air_blk_name(Blk)),
            At = xa_air_blk_attrs(Blk),
            Ps = xa_air_blk_params(Blk),
            K = begin
                C = maps:get(B, Pc, nil),
                case (C =:= nil orelse C =:= []) of
                    true -> 0;
                    false -> C
                end
            end,
            case ((Ps =:= nil orelse Ps =:= []) orelse
                (K < 2) orelse
                al_truthy(xa_air_v_has_attr_p(At, "loop-header")) orelse
                al_truthy(xa_air_v_has_attr_p(At, "handler")) orelse
                maps:is_key(Bnm, It)) of
                true -> xa_air_r12nm_find(Fn, Blks, al_wrap((B + 1)), Nb, Pc, It, UcM, Cm, Sm);
                false ->
                    Hit = xa_air_r12nm_find_ps(Fn, Blks, Nb, B, Bnm, Ps, 0, UcM, Cm, Sm),
                    case (not (Hit =:= nil orelse Hit =:= [])) of
                        true -> Hit;
                        false -> xa_air_r12nm_find(Fn, Blks, al_wrap((B + 1)), Nb, Pc, It, UcM, Cm, Sm)
                    end
            end
    end.

% local
% -spec xa_air_r12nm_rw_ref(any(), string(), integer(), any(), any(), any(), any()) -> any().
xa_air_r12nm_rw_ref(Ref, Mnm, Pidx, Cm, Sm, Vt, Tk) ->
    case (not ((xa_air_v_op_tag(Ref) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(Ref)) =:= Mnm))) of
        true -> [Ref, nil, Tk];
        false ->
            As = xa_air_v_op_arg2(Ref),
            V = xa_air_v_op_arg1(al_nth(Pidx, As)),
            case maps:is_key(V, Cm) of
                true ->
                    [
                        [
                            'blk-ref',
                            xa_air_v_op_arg1(Ref),
                            xa_air_r9um_set_nth(As, Pidx, ['imm-i', maps:get(V, Cm, nil)], 0, nil)
                        ],
                        nil,
                        Tk
                    ];
                false ->
                    Sp = maps:get(V, Sm, nil),
                    Dn = xa_air_opt_loop_fresh_blk("_r12nm_s_", "", al_len(Tk), Vt, Tk),
                    Si = xa_air_mk_inst(
                        [[Dn, "i64"]],
                        "l.select",
                        [al_nth(0, Sp), ['imm-i', al_nth(1, Sp)], ['imm-i', al_nth(2, Sp)]],
                        nil,
                        nil,
                        nil
                    ),
                    [
                        ['blk-ref', xa_air_v_op_arg1(Ref), xa_air_r9um_set_nth(As, Pidx, [var, Dn], 0, nil)],
                        [Si],
                        al_put(Tk, Dn, true)
                    ]
            end
    end.

% local
% -spec xa_air_r12nm_rw_iv(list(), integer(), integer(), string(), string(), any()) -> any().
xa_air_r12nm_rw_iv(Iv, I, N, Vb, Pn, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso (D =:= Vb)) of
                true -> xa_air_r12nm_rw_iv(Iv, al_wrap((I + 1)), N, Vb, Pn, Acc);
                false -> case (((Op =:= "l.eq") orelse (Op =:= "l.ne")) andalso
                    (xa_list_len(As) =:= 2) andalso
                    (((xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                            (xa_air_v_op_arg1(al_nth(0, As)) =:= Vb) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(al_nth(1, As)) =:= 7)) orelse
                        ((xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                            (xa_air_v_op_arg1(al_nth(1, As)) =:= Vb) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(al_nth(0, As)) =:= 7)))) of
                    true -> Ni = xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        Op,
                        [[var, Pn], ['imm-i', 0]],
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        nil
                    ),
                    xa_air_r12nm_rw_iv(Iv, al_wrap((I + 1)), N, Vb, Pn, al_cons(Ni, Acc));
                    false -> xa_air_r12nm_rw_iv(Iv, al_wrap((I + 1)), N, Vb, Pn, al_cons(Ins, Acc))
                end
            end
    end.

% local
% -spec xa_air_r12nm_rw_blks(list(), integer(), integer(), integer(), string(), integer(), string(), string(), any(), any(), any(), any(), any()) -> any().
xa_air_r12nm_rw_blks(Blks, B, Nb, Mb, Mnm, Pidx, Vb, Pn, Cm, Sm, Vt, Tk, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blks, B),
            Iv1 = xa_air_r12nm_rw_iv(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), Vb, Pn, nil),
            Nps = case (B =:= Mb) of
                true -> xa_air_r9um_set_nth(xa_air_blk_params(Blk), Pidx, [Pn, "i64"], 0, nil);
                false -> xa_air_blk_params(Blk)
            end,
            Tm0 = xa_air_blk_term(Blk),
            Er = case (Tm0 =:= nil orelse Tm0 =:= []) of
                true -> [Tm0, nil, Tk];
                false ->
                    Top = al_str(xa_air_term_op(Tm0)),
                    Tas = xa_air_term_args(Tm0),
                    case ((Top =:= "jump") andalso (xa_list_len(Tas) =:= 1)) of
                        true -> R0 = xa_air_r12nm_rw_ref(al_nth(0, Tas), Mnm, Pidx, Cm, Sm, Vt, Tk),
                        [
                            xa_air_mk_term(Top, [al_nth(0, R0)], xa_air_term_src(Tm0), xa_air_term_attrs(Tm0)),
                            al_nth(1, R0),
                            al_nth(2, R0)
                        ];
                        false -> case ((Top =:= "br") andalso (xa_list_len(Tas) =:= 3)) of
                            true -> R1 = xa_air_r12nm_rw_ref(al_nth(1, Tas), Mnm, Pidx, Cm, Sm, Vt, Tk),
                            R2 = xa_air_r12nm_rw_ref(al_nth(2, Tas), Mnm, Pidx, Cm, Sm, Vt, al_nth(2, R1)),
                            [
                                xa_air_mk_term(
                                    Top,
                                    [al_nth(0, Tas), al_nth(0, R1), al_nth(0, R2)],
                                    xa_air_term_src(Tm0),
                                    xa_air_term_attrs(Tm0)
                                ),
                                xa_append_fast(al_nth(1, R1), al_nth(1, R2)),
                                al_nth(2, R2)
                            ];
                            false -> [Tm0, nil, Tk]
                        end
                    end
            end,
            Iv2 = case al_null(al_nth(1, Er)) of
                true -> Iv1;
                false -> xa_air_list_to_vec(xa_append_fast(lists:reverse(xa_air_opt_gvn_prefix(Iv1, 0, al_len(Iv1), nil)), al_nth(1, Er)))
            end,
            xa_air_r12nm_rw_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Mb,
                Mnm,
                Pidx,
                Vb,
                Pn,
                Cm,
                Sm,
                Vt,
                al_nth(2, Er),
                al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), Nps, Iv2, al_nth(0, Er), xa_air_blk_attrs(Blk)), Acc)
            )
    end.

%% Simplify `(l.select (l.eq pn 0) 0 1)` -> `pn` (and `(l.select (l.ne pn 0) 1 0)` -> `pn`) when `pn` is known in `{0, 1}`!
% local
% -spec xa_air_r12nm_fold_sel_iv(any(), list(), list(), integer(), integer(), string(), any(), any(), any(), any(), any()) -> any().
xa_air_r12nm_fold_sel_iv(Fn, Blks, Iv, I, N, Pn, Eq0M, Ne0M, SubM, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Iv
                end,
                Eq0M,
                Ne0M,
                SubM,
                Chg
            ];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                (Op =:= "l.eq") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, As)) =:= Pn) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 0)) of
                true -> xa_air_r12nm_fold_sel_iv(
                    Fn,
                    Blks,
                    Iv,
                    al_wrap((I + 1)),
                    N,
                    Pn,
                    al_put(Eq0M, D, true),
                    Ne0M,
                    SubM,
                    al_cons(Ins, Acc),
                    Chg
                );
                false -> case ((not (D =:= nil orelse D =:= [])) andalso
                    (Op =:= "l.ne") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                    (xa_air_v_op_arg1(al_nth(0, As)) =:= Pn) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) =:= 0)) of
                    true -> xa_air_r12nm_fold_sel_iv(
                        Fn,
                        Blks,
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Pn,
                        Eq0M,
                        al_put(Ne0M, D, true),
                        SubM,
                        al_cons(Ins, Acc),
                        Chg
                    );
                    false -> case ((not (D =:= nil orelse D =:= [])) andalso
                        al_null(xa_air_inst_facts(Ins)) andalso
                        (Op =:= "l.select") andalso
                        (xa_list_len(As) =:= 3) andalso
                        (al_str(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins)))) =:= "i64") andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        ((maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), Eq0M) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(al_nth(1, As)) =:= 0) andalso
                                (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(al_nth(2, As)) =:= 1)) orelse
                            (maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), Ne0M) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(al_nth(1, As)) =:= 1) andalso
                                (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(al_nth(2, As)) =:= 0))) andalso
                        al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_put(#{}, D, true)))) of
                        true -> xa_air_r12nm_fold_sel_iv(
                            Fn,
                            Blks,
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            Pn,
                            Eq0M,
                            Ne0M,
                            al_put(SubM, D, [var, Pn]),
                            Acc,
                            true
                        );
                        false -> xa_air_r12nm_fold_sel_iv(
                            Fn,
                            Blks,
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            Pn,
                            Eq0M,
                            Ne0M,
                            SubM,
                            al_cons(Ins, Acc),
                            Chg
                        )
                    end
                end
            end
    end.

% local
% -spec xa_air_r12nm_fold_sel_blks(any(), list(), integer(), integer(), string(), any(), any(), any(), any(), any()) -> any().
xa_air_r12nm_fold_sel_blks(Fn, Blks, B, Nb, Pn, Eq0M, Ne0M, SubM, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Blks
                end,
                SubM,
                Chg
            ];
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_r12nm_fold_sel_iv(Fn, Blks, Iv, 0, al_len(Iv), Pn, Eq0M, Ne0M, SubM, nil, nil),
            Nbk = case al_truthy(al_nth(4, R)) of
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
            xa_air_r12nm_fold_sel_blks(
                Fn,
                Blks,
                al_wrap((B + 1)),
                Nb,
                Pn,
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R),
                al_cons(Nbk, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(4, R) end
            )
    end.

% local
% -spec xa_air_r12nm_rounds(any(), integer()) -> any().
xa_air_r12nm_rounds(Fn, Rem) ->
    case (Rem =< 0) of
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
                    UcM = xa_air_r5_uc_blks(Blks, 0, Nb, #{}),
                    Cm = xa_air_r12nm_scan_c_blks(Blks, 0, Nb, #{}),
                    Sm = case (al_len(Cm) =:= 0) of
                        true -> #{};
                        false -> xa_air_r12nm_scan_s_blks(Blks, 0, Nb, Cm, #{})
                    end,
                    Hit = case (al_len(Cm) =:= 0) of
                        true -> nil;
                        false -> xa_air_r12nm_find(Fn, Blks, 1, Nb, Pc, It, UcM, Cm, Sm)
                    end,
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> Fn;
                        false ->
                            Pn = xa_air_opt_loop_fresh_blk("_r12nm_p_", "", 0, Vt, #{}),
                            B1 = xa_air_r12nm_rw_blks(
                                Blks,
                                0,
                                Nb,
                                al_nth(0, Hit),
                                al_nth(1, Hit),
                                al_nth(2, Hit),
                                al_nth(4, Hit),
                                Pn,
                                Cm,
                                Sm,
                                Vt,
                                al_put(#{}, Pn, true),
                                nil
                            ),
                            F1 = xa_air_opt_rebuild_fn(Fn, B1),
                            B1v = xa_air_fn_blocks(F1),
                            Fr = xa_air_r12nm_fold_sel_blks(F1, B1v, 0, al_len(B1v), Pn, #{}, #{}, #{}, nil, nil),
                            B2 = case al_truthy(al_nth(2, Fr)) of
                                true -> xa_air_r5_sub_blks(al_nth(0, Fr), 0, al_len(B1v), al_nth(1, Fr), nil);
                                false -> B1v
                            end,
                            F2 = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(F1, B2))),
                            xa_air_r12nm_rounds(F2, al_wrap((Rem - 1)))
                    end
            end
    end.

xa_air_opt_r12_unbox_nil_mparam_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false -> xa_air_r12nm_rounds(Fn, 4)
    end.

% local
% -spec xa_air_r13_idom_get(any(), integer()) -> any().
xa_air_r13_idom_get(Idom, B) ->
    case (is_tuple(Idom) andalso element(1, Idom) =:= al_vec) of
        true -> al_at(Idom, B);
        false -> maps:get(B, Idom, nil)
    end.

% local
% -spec xa_air_r13_dom_p(any(), integer(), integer(), integer()) -> any().
xa_air_r13_dom_p(Idom, A, B, Fuel) ->
    case (A =:= B) of
        true -> true;
        false -> case ((B =< 0) orelse (Fuel =< 0)) of
            true -> nil;
            false -> P = xa_air_r13_idom_get(Idom, B),
            case ((P =:= nil orelse P =:= []) orelse (P < 0) orelse (P =:= B)) of
                true -> nil;
                false -> xa_air_r13_dom_p(Idom, A, P, al_wrap((Fuel - 1)))
            end
        end
    end.

%% Collect natural-loop body blocks by backward DFS from each backedge `p -> h` (`dom(h, p)`).
% local
% -spec xa_air_r13_loop_walk(any(), integer(), any(), any()) -> any().
xa_air_r13_loop_walk(Wl, H, PredsM, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Seen;
        false ->
            U = al_car(Wl),
            case ((U =:= H) orelse maps:is_key(U, Seen)) of
                true -> xa_air_r13_loop_walk(al_cdr(Wl), H, PredsM, al_put(Seen, U, true));
                false ->
                    xa_air_r13_loop_walk(
                        xa_append_fast(maps:get(U, PredsM, nil), al_cdr(Wl)),
                        H,
                        PredsM,
                        al_put(Seen, U, true)
                    )
            end
    end.

% local
% -spec xa_air_r13_loop_succs(any(), integer(), any(), any(), integer(), any(), any()) -> any().
xa_air_r13_loop_succs(Tas, B, Bi, Idom, Nb, PredsM, Lm) ->
    case (Tas =:= nil orelse Tas =:= []) of
        true -> Lm;
        false ->
            Op = al_car(Tas),
            Tg = xa_air_v_op_tag(Op),
            case (Tg =:= 'sw-arm') of
                true -> xa_air_r13_loop_succs(al_cons(al_nth(2, Op), al_cdr(Tas)), B, Bi, Idom, Nb, PredsM, Lm);
                false -> case (Tg =:= 'blk-ref') of
                    true -> H = maps:get(al_str(xa_air_v_op_arg1(Op)), Bi, nil),
                    xa_air_r13_loop_succs(
                        al_cdr(Tas),
                        B,
                        Bi,
                        Idom,
                        Nb,
                        PredsM,
                        case ((not (H =:= nil orelse H =:= [])) andalso al_truthy(xa_air_r13_dom_p(Idom, H, B, Nb))) of
                            true -> xa_air_r13_loop_walk([B], H, PredsM, al_put(Lm, H, true));
                            false -> Lm
                        end
                    );
                    false -> xa_air_r13_loop_succs(al_cdr(Tas), B, Bi, Idom, Nb, PredsM, Lm)
                end
            end
    end.

% local
% -spec xa_air_r13_in_loop_m(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r13_in_loop_m(Blks, B, Nb, Bi, Idom, PredsM, Lm) ->
    case (B >= Nb) of
        true -> Lm;
        false ->
            Tm = xa_air_blk_term(al_at(Blks, B)),
            xa_air_r13_in_loop_m(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Bi,
                Idom,
                PredsM,
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> Lm;
                    false -> xa_air_r13_loop_succs(xa_air_term_args(Tm), B, Bi, Idom, Nb, PredsM, Lm)
                end
            )
    end.

% local
% -spec xa_air_r13_ops_cnt(any(), string(), integer()) -> any().
xa_air_r13_ops_cnt(Ops, Nm, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            case ((Tg =:= var) andalso (xa_air_v_op_arg1(Op) =:= Nm)) of
                true -> xa_air_r13_ops_cnt(al_cdr(Ops), Nm, al_wrap((Acc + 1)));
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_r13_ops_cnt(xa_append_fast(xa_air_v_op_arg2(Op), al_cdr(Ops)), Nm, Acc);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_r13_ops_cnt(al_cons(al_nth(2, Op), al_cdr(Ops)), Nm, Acc);
                        false -> xa_air_r13_ops_cnt(al_cdr(Ops), Nm, Acc)
                    end
                end
            end
    end.

% local
% -spec xa_air_r13_blk_uc(list(), integer(), integer(), string(), integer()) -> any().
xa_air_r13_blk_uc(Iv, I, N, Nm, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_r13_blk_uc(
                Iv,
                al_wrap((I + 1)),
                N,
                Nm,
                xa_air_r13_ops_cnt(xa_air_inst_args(al_at(Iv, I)), Nm, Acc)
            )
    end.

% local
% -spec xa_air_r13_blk_uses_var_p(any(), string()) -> any().
xa_air_r13_blk_uses_var_p(Blk, Nm) ->
    Iv = xa_air_blk_insts(Blk),
    Tm = xa_air_blk_term(Blk),
    C1 = xa_air_r13_blk_uc(Iv, 0, al_len(Iv), Nm, 0),
    C2 = case (Tm =:= nil orelse Tm =:= []) of
        true -> C1;
        false -> xa_air_r13_ops_cnt(xa_air_term_args(Tm), Nm, C1)
    end,
    (C2 > 0).

% local
% -spec xa_air_r13_uses_dom_p(list(), integer(), integer(), integer(), integer(), string(), any()) -> any().
xa_air_r13_uses_dom_p(Blks, K, Nb, SkipB, DomB, Nm, Idom) ->
    case (K >= Nb) of
        true -> true;
        false -> case (K =:= SkipB) of
            true -> xa_air_r13_uses_dom_p(Blks, al_wrap((K + 1)), Nb, SkipB, DomB, Nm, Idom);
            false -> case (al_truthy(xa_air_r13_blk_uses_var_p(al_at(Blks, K), Nm)) andalso
                (not al_truthy(xa_air_r13_dom_p(Idom, DomB, K, Nb)))) of
                true -> nil;
                false -> xa_air_r13_uses_dom_p(Blks, al_wrap((K + 1)), Nb, SkipB, DomB, Nm, Idom)
            end
        end
    end.

% local
% -spec xa_air_r13sg_find_def(list(), integer(), integer(), string()) -> any().
xa_air_r13sg_find_def(Iv, I, N, Nm) ->
    case (I >= N) of
        true -> -1;
        false ->
            case (xa_air_r4_one_dst(al_at(Iv, I)) =:= Nm) of
                true -> I;
                false -> xa_air_r13sg_find_def(Iv, al_wrap((I + 1)), N, Nm)
            end
    end.

% local
% -spec xa_air_r13sg_match_chain(list(), integer(), string(), any()) -> any().
xa_air_r13sg_match_chain(Iv, N, Cnm, Vt) ->
    Ci = xa_air_r13sg_find_def(Iv, 0, N, Cnm),
    case (Ci < 0) of
        true -> nil;
        false ->
            Cins = al_at(Iv, Ci),
            Cas = xa_air_inst_args(Cins),
            case (not ((al_str(xa_air_inst_op(Cins)) =:= "l.ult") andalso
                al_null(xa_air_inst_facts(Cins)) andalso
                al_null(xa_air_inst_attrs(Cins)) andalso
                (xa_list_len(Cas) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, Cas)) =:= var))) of
                true -> nil;
                false ->
                    Anm = xa_air_v_op_arg1(al_nth(0, Cas)),
                    Nop = al_nth(1, Cas),
                    Ai = xa_air_r13sg_find_def(Iv, 0, Ci, Anm),
                    case (Ai < 0) of
                        true -> nil;
                        false ->
                            Ains = al_at(Iv, Ai),
                            Aas = xa_air_inst_args(Ains),
                            case (not ((al_str(xa_air_inst_op(Ains)) =:= "l.add") andalso
                                al_null(xa_air_inst_facts(Ains)) andalso
                                al_null(xa_air_inst_attrs(Ains)) andalso
                                (xa_list_len(Aas) =:= 2))) of
                                true -> nil;
                                false ->
                                    A0 = al_nth(0, Aas),
                                    A1 = al_nth(1, Aas),
                                    Kp = case ((xa_air_v_op_tag(A0) =:= 'imm-i') andalso (xa_air_v_op_tag(A1) =:= var)) of
                                        true -> al_cons(A0, A1);
                                        false -> case ((xa_air_v_op_tag(A1) =:= 'imm-i') andalso (xa_air_v_op_tag(A0) =:= var)) of
                                            true -> al_cons(A1, A0);
                                            false -> nil
                                        end
                                    end,
                                    case (Kp =:= nil orelse Kp =:= []) of
                                        true -> nil;
                                        false ->
                                            Kv = xa_air_v_op_arg1(al_car(Kp)),
                                            Snm = xa_air_v_op_arg1(al_cdr(Kp)),
                                            Si = case (al_truthy(xa_air_s3_fixnum_p(Kv)) andalso (Kv >= 1) andalso (Kv =< 1048576)) of
                                                true -> xa_air_r13sg_find_def(Iv, 0, Ai, Snm);
                                                false -> -1
                                            end,
                                            case (Si < 0) of
                                                true -> nil;
                                                false ->
                                                    Sins = al_at(Iv, Si),
                                                    Sas = xa_air_inst_args(Sins),
                                                    case ((al_str(xa_air_inst_op(Sins)) =:= "l.shl") andalso
                                                        al_null(xa_air_inst_facts(Sins)) andalso
                                                        al_null(xa_air_inst_attrs(Sins)) andalso
                                                        (xa_list_len(Sas) =:= 2) andalso
                                                        (xa_air_v_op_tag(al_nth(0, Sas)) =:= var) andalso
                                                        (al_str(xa_air_v_op_type(al_nth(0, Sas), Vt)) =:= "i64") andalso
                                                        (xa_air_v_op_tag(al_nth(1, Sas)) =:= 'imm-i') andalso
                                                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Sas)))) andalso
                                                        (xa_air_v_op_arg1(al_nth(1, Sas)) >= 1) andalso
                                                        (xa_air_v_op_arg1(al_nth(1, Sas)) =< 16)) of
                                                        true -> [Ci, Ai, Si, Anm, Snm, xa_air_v_op_arg1(al_nth(0, Sas)), xa_air_v_op_arg1(al_nth(1, Sas)), Kv, Nop];
                                                        false -> nil
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

% local
% -spec xa_air_r13sg_match_blk(any(), list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r13sg_match_blk(Fn, Blks, B, Nb, Bi, Vt, Pc, It, UcM, DbM, Idom, InLoopM, HoistM) ->
    Blk = al_at(Blks, B),
    At = xa_air_blk_attrs(Blk),
    Tm = xa_air_blk_term(Blk),
    Bnm = al_str(xa_air_blk_name(Blk)),
    case ((Tm =:= nil orelse Tm =:= []) orelse
        maps:is_key(Bnm, It) orelse
        al_truthy(xa_air_v_has_attr_p(At, "cold")) orelse
        al_truthy(xa_air_v_has_attr_p(At, "pwf-cold")) orelse
        ((B > 0) andalso (not al_truthy(xa_air_r10se_has_hot_pred_p(Blks, 0, Nb, Bnm)))) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
        (not (xa_list_len(xa_air_term_args(Tm)) =:= 3))) of
        true -> nil;
        false ->
            Tas = xa_air_term_args(Tm),
            C0 = al_nth(0, Tas),
            Rt = al_nth(1, Tas),
            Rf = al_nth(2, Tas),
            case ((not (xa_air_v_op_tag(C0) =:= var)) orelse
                (not (xa_air_v_op_tag(Rt) =:= 'blk-ref')) orelse
                (not (xa_air_v_op_tag(Rf) =:= 'blk-ref')) orelse
                (not al_null(xa_air_v_op_arg2(Rt))) orelse
                (not al_null(xa_air_v_op_arg2(Rf)))) of
                true -> nil;
                false ->
                    Tnm = al_str(xa_air_v_op_arg1(Rt)),
                    Fnm = al_str(xa_air_v_op_arg1(Rf)),
                    Tb = maps:get(Tnm, Bi, nil),
                    Fb = maps:get(Fnm, Bi, nil),
                    Cnm = xa_air_v_op_arg1(C0),
                    Iv = xa_air_blk_insts(Blk),
                    N = al_len(Iv),
                    case ((Tb =:= nil orelse Tb =:= []) orelse
                        (Fb =:= nil orelse Fb =:= []) orelse
                        (Tb =< 0) orelse
                        (Fb =< 0) orelse
                        (Tb =:= Fb) orelse
                        (Tb =:= B) orelse
                        (Fb =:= B) orelse
                        maps:is_key(Tnm, It) orelse
                        maps:is_key(Fnm, It) orelse
                        (not al_null(xa_air_blk_params(al_at(Blks, Tb)))) orelse
                        (not al_null(xa_air_blk_params(al_at(Blks, Fb)))) orelse
                        (not (maps:get(Cnm, UcM, nil) =:= 1))) of
                        true -> nil;
                        false ->
                            Ch = xa_air_r13sg_match_chain(Iv, N, Cnm, Vt),
                            case (Ch =:= nil orelse Ch =:= []) of
                                true -> nil;
                                false ->
                                    Ci = al_nth(0, Ch),
                                    Ai = al_nth(1, Ch),
                                    Si = al_nth(2, Ch),
                                    Anm = al_nth(3, Ch),
                                    Snm = al_nth(4, Ch),
                                    Vnm = al_nth(5, Ch),
                                    Sk = al_nth(6, Ch),
                                    Kv = al_nth(7, Ch),
                                    Nop = al_nth(8, Ch),
                                    AucB = xa_air_r13_blk_uc(Iv, 0, N, Anm, 0),
                                    AOk = case (AucB =:= 1) of
                                        true ->
                                            case al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_put(#{}, Anm, true))) of
                                                true ->
                                                    case (maps:get(Anm, UcM, nil) =:= 1) of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            case (maps:get(Fb, Pc, nil) =:= 1) of
                                                                true ->
                                                                    xa_air_r13_uses_dom_p(Blks, 0, Nb, B, Fb, Anm, Idom);
                                                                false -> nil
                                                            end
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end,
                                    SucB = xa_air_r13_blk_uc(Iv, 0, N, Snm, 0),
                                    SinkS = case (SucB =:= 1) of
                                        true ->
                                            case (maps:get(Tb, Pc, nil) =:= 1) of
                                                true ->
                                                    case al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_put(#{}, Snm, true))) of
                                                        true ->
                                                            xa_air_r13_uses_dom_p(Blks, 0, Nb, B, Tb, Snm, Idom);
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end,
                                    Ntag = xa_air_v_op_tag(Nop),
                                    case (not al_truthy(AOk)) of
                                        true -> nil;
                                        false -> case ((Ntag =:= 'imm-i') andalso
                                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(Nop))) andalso
                                            (xa_air_v_op_arg1(Nop) > Kv)) of
                                            true -> Lm = al_wrap(((al_wrap((al_wrap((xa_air_v_op_arg1(Nop) - Kv)) - 1)) bsr (Sk band 63)) + 1)),
                                            [B, Tb, Fb, Ci, Ai, Si, Vnm, Sk, Kv, Nop, ['imm-i', Lm], -1, SinkS];
                                            false -> case (Ntag =:= var) of
                                                true -> Nv = xa_air_v_op_arg1(Nop),
                                                Db = maps:get(Nv, DbM, nil),
                                                Hkey = (Nv ++ "#" ++ al_str(Kv) ++ "#" ++ al_str(Sk)),
                                                ExLm = maps:get(Hkey, HoistM, nil),
                                                case ((not (ExLm =:= nil orelse ExLm =:= [])) andalso
                                                    (not (Db =:= nil orelse Db =:= [])) andalso
                                                    (not (Db =:= B)) andalso
                                                    al_truthy(xa_air_r13_dom_p(Idom, Db, B, Nb))) of
                                                    true -> [B, Tb, Fb, Ci, Ai, Si, Vnm, Sk, Kv, Nop, [var, ExLm], -1, SinkS];
                                                    false -> case ((not (Db =:= nil orelse Db =:= [])) andalso
                                                        (not (Db =:= B)) andalso
                                                        (not maps:is_key(al_str(xa_air_blk_name(al_at(Blks, Db))), It)) andalso
                                                        (not maps:is_key(Db, InLoopM)) andalso
                                                        maps:is_key(B, InLoopM) andalso
                                                        al_truthy(xa_air_r13_dom_p(Idom, Db, B, Nb))) of
                                                        true -> [B, Tb, Fb, Ci, Ai, Si, Vnm, Sk, Kv, Nop, nil, Db, SinkS];
                                                        false -> nil
                                                    end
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
% -spec xa_air_r13sg_find(any(), list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r13sg_find(Fn, Blks, B, Nb, Bi, Vt, Pc, It, UcM, DbM, Idom, InLoopM, HoistM) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Hit = xa_air_r13sg_match_blk(Fn, Blks, B, Nb, Bi, Vt, Pc, It, UcM, DbM, Idom, InLoopM, HoistM),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> Hit;
                false -> xa_air_r13sg_find(Fn, Blks, al_wrap((B + 1)), Nb, Bi, Vt, Pc, It, UcM, DbM, Idom, InLoopM, HoistM)
            end
    end.

% local
% -spec xa_air_r13sg_rw_iv(list(), integer(), integer(), integer(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r13sg_rw_iv(Iv, I, N, Ci, Ai, Si, SinkS, Nc, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> case (I =:= Ai) of
            true -> xa_air_r13sg_rw_iv(Iv, al_wrap((I + 1)), N, Ci, Ai, Si, SinkS, Nc, Acc);
            false -> case (al_truthy(SinkS) andalso (I =:= Si)) of
                true -> xa_air_r13sg_rw_iv(Iv, al_wrap((I + 1)), N, Ci, Ai, Si, SinkS, Nc, Acc);
                false -> case (I =:= Ci) of
                    true -> xa_air_r13sg_rw_iv(Iv, al_wrap((I + 1)), N, Ci, Ai, Si, SinkS, Nc, al_cons(Nc, Acc));
                    false -> xa_air_r13sg_rw_iv(Iv, al_wrap((I + 1)), N, Ci, Ai, Si, SinkS, Nc, al_cons(al_at(Iv, I), Acc))
                end
            end
        end
    end.

%% Collect `d -> t` for every `(= (d i64) (l.sext (type i64) x:i32))` (`-2^31 <= d <= 2^31 - 1`).
% local
% -spec xa_air_r13sg_sx32_iv(list(), integer(), integer(), any(), any()) -> any().
xa_air_r13sg_sx32_iv(Iv, I, N, Vt, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            As = xa_air_inst_args(Ins),
            Ok = ((not (D =:= nil orelse D =:= [])) andalso
                (al_str(xa_air_inst_op(Ins)) =:= "l.sext") andalso
                (xa_list_len(As) =:= 2) andalso
                (al_str(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins)))) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (al_str(xa_air_v_op_type(al_nth(1, As), Vt)) =:= "i32")),
            xa_air_r13sg_sx32_iv(
                Iv,
                al_wrap((I + 1)),
                N,
                Vt,
                case al_truthy(Ok) of
                    true -> al_put(M, D, true);
                    false -> M
                end
            )
    end.

% local
% -spec xa_air_r13sg_sx32_blks(list(), integer(), integer(), any(), any()) -> any().
xa_air_r13sg_sx32_blks(Blks, B, Nb, Vt, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            xa_air_r13sg_sx32_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Vt,
                xa_air_r13sg_sx32_iv(Iv, 0, al_len(Iv), Vt, M)
            )
    end.

% local
% -spec xa_air_r13sg_rounds(any(), integer(), any()) -> any().
xa_air_r13sg_rounds(Fn, Rem, HoistM) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case ((Nb < 4) orelse (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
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
                            case (al_len(It) > 0) of
                                true -> Fn;
                                false ->
                                    Pc = xa_air_opt_l_dp_pred_counts(Blks, 0, Nb, Bi, #{}),
                                    UcM = xa_air_r5_uc_blks(Blks, 0, Nb, #{}),
                                    DbM = xa_air_r5ca_def_blks(Blks, 0, Nb, #{}),
                                    InLoopM = xa_air_r13_in_loop_m(Blks, 0, Nb, Bi, Idom, PredsM, #{}),
                                    Hit = xa_air_r13sg_find(Fn, Blks, 0, Nb, Bi, Vt, Pc, It, UcM, DbM, Idom, InLoopM, HoistM),
                                    case (Hit =:= nil orelse Hit =:= []) of
                                        true -> Fn;
                                        false ->
                                            B = al_nth(0, Hit),
                                            Tb = al_nth(1, Hit),
                                            Fb = al_nth(2, Hit),
                                            Ci = al_nth(3, Hit),
                                            Ai = al_nth(4, Hit),
                                            Si = al_nth(5, Hit),
                                            Vnm = al_nth(6, Hit),
                                            Sk = al_nth(7, Hit),
                                            Kv = al_nth(8, Hit),
                                            Nop = al_nth(9, Hit),
                                            LimOp0 = al_nth(10, Hit),
                                            Hdb = al_nth(11, Hit),
                                            SinkS = al_nth(12, Hit),
                                            Blk = al_at(Blks, B),
                                            Iv = xa_air_blk_insts(Blk),
                                            Tm = xa_air_blk_term(Blk),
                                            Cins = al_at(Iv, Ci),
                                            Ains = al_at(Iv, Ai),
                                            Sins = al_at(Iv, Si),
                                            Anm = xa_air_r4_one_dst(Ains),
                                            Sx32M = xa_air_r13sg_sx32_blks(Blks, 0, Nb, Vt, #{}),
                                            WgDf = xa_air_r13sg_wg_direct_p(Blks, B, Tb, Fb, Pc),
                                            SinkS_1 = case (al_truthy(WgDf) andalso (not (maps:get(Anm, UcM, nil) =:= 1))) of
                                                true -> nil;
                                                false -> al_nth(12, Hit)
                                            end,
                                            DirectF = case WgDf of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    case maps:is_key(Vnm, Sx32M) of
                                                        true ->
                                                            case (maps:get(Anm, UcM, nil) =:= 1) of
                                                                true ->
                                                                    case (Kv >= 1) of
                                                                        true ->
                                                                            case (Kv =< 1048576) of
                                                                                true ->
                                                                                    case (Sk >= 1) of
                                                                                        true ->
                                                                                            case (Sk =< 16) of
                                                                                                true ->
                                                                                                    begin
                                                                                                        Vlm = xa_air_r13nn_vlen_blks(Blks, 0, Nb, Vt, #{}),
                                                                                                        Cmpm = xa_air_r13nn_cmp_blks(Blks, 0, Nb, #{}),
                                                                                                        Nno = al_nth(2, xa_air_r13nn_rpo(Rpo, Blks, Vt, Idom, Pc, It, Cmpm, Vlm, #{}, #{}, #{}, nil)),
                                                                                                        Nnb = maps:get(B, Nno, nil),
                                                                                                        ((not (Nnb =:= nil orelse Nnb =:= [])) andalso maps:is_key(Vnm, Nnb))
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
                                            Src0 = xa_air_inst_src(Cins),
                                            Tk0 = #{},
                                            Hr = case (not (LimOp0 =:= nil orelse LimOp0 =:= [])) of
                                                true -> [LimOp0, nil, HoistM, Tk0];
                                                false ->
                                                    Nv = xa_air_v_op_arg1(Nop),
                                                    Gn = xa_air_opt_loop_fresh_blk("_r13sg_g_", "", 0, Vt, Tk0),
                                                    T1 = al_put(Tk0, Gn, true),
                                                    Dn = xa_air_opt_loop_fresh_blk("_r13sg_d_", "", 0, Vt, T1),
                                                    T2 = al_put(T1, Dn, true),
                                                    Qn = xa_air_opt_loop_fresh_blk("_r13sg_q_", "", 0, Vt, T2),
                                                    T3 = al_put(T2, Qn, true),
                                                    Pn = xa_air_opt_loop_fresh_blk("_r13sg_p_", "", 0, Vt, T3),
                                                    T4 = al_put(T3, Pn, true),
                                                    Ln = xa_air_opt_loop_fresh_blk("_r13sg_l_", "", 0, Vt, T4),
                                                    T5 = al_put(T4, Ln, true),
                                                    His = [
                                                        xa_air_mk_inst([[Gn, "b1"]], "l.ult", [['imm-i', Kv], Nop], nil, Src0, nil),
                                                        xa_air_mk_inst([[Dn, "i64"]], "l.sub", [Nop, ['imm-i', al_wrap((Kv + 1))]], nil, Src0, nil),
                                                        xa_air_mk_inst([[Qn, "i64"]], "l.shr", [[var, Dn], ['imm-i', Sk]], nil, Src0, nil),
                                                        xa_air_mk_inst([[Pn, "i64"]], "l.add", [[var, Qn], ['imm-i', 1]], nil, Src0, nil),
                                                        xa_air_mk_inst([[Ln, "i64"]], "l.select", [[var, Gn], [var, Pn], ['imm-i', 0]], nil, Src0, nil)
                                                    ],
                                                    Hkey = (Nv ++ "#" ++ al_str(Kv) ++ "#" ++ al_str(Sk)),
                                                    [[var, Ln], His, al_put(HoistM, Hkey, Ln), T5]
                                            end,
                                            LimOp = al_nth(0, Hr),
                                            His_1 = al_nth(1, Hr),
                                            Hm1 = al_nth(2, Hr),
                                            Tk1 = al_nth(3, Hr),
                                            Cnm = xa_air_opt_loop_fresh_blk("_r13sg_c_", "", 0, Bi, Tk1),
                                            Tk2 = al_put(Tk1, Cnm, true),
                                            Ccn = xa_air_opt_loop_fresh_blk("_r13sg_cc_", "", 0, Vt, Tk2),
                                            Tk3 = al_put(Tk2, Ccn, true),
                                            Scn = case al_truthy(SinkS_1) of
                                                true -> xa_air_opt_loop_fresh_blk("_r13sg_sc_", "", 0, Vt, Tk3);
                                                false -> nil
                                            end,
                                            Tas = xa_air_term_args(Tm),
                                            Rt = al_nth(1, Tas),
                                            Rf = al_nth(2, Tas),
                                            Nc = xa_air_mk_inst(xa_air_inst_dsts(Cins), "l.ult", [[var, Vnm], LimOp], nil, Src0, nil),
                                            Niv = xa_air_r13sg_rw_iv(Iv, 0, al_len(Iv), Ci, Ai, Si, SinkS_1, Nc, nil),
                                            Ntm = case al_truthy(DirectF) of
                                                true -> Tm;
                                                false ->
                                                    xa_air_mk_term(
                                                        "br",
                                                        [al_nth(0, Tas), Rt, ['blk-ref', Cnm, nil]],
                                                        xa_air_term_src(Tm),
                                                        xa_air_term_attrs(Tm)
                                                    )
                                            end,
                                            Nblk = xa_air_mk_blk(B, xa_air_blk_name(Blk), xa_air_blk_params(Blk), Niv, Ntm, xa_air_blk_attrs(Blk)),
                                            CbIs = case al_truthy(DirectF) of
                                                true -> nil;
                                                false ->
                                                    case al_truthy(SinkS_1) of
                                                        true ->
                                                            [
                                                                xa_air_mk_inst(
                                                                    [[Scn, "i64"]],
                                                                    "l.shl",
                                                                    [[var, Vnm], ['imm-i', Sk]],
                                                                    nil,
                                                                    xa_air_inst_src(Sins),
                                                                    nil
                                                                ),
                                                                xa_air_mk_inst(
                                                                    xa_air_inst_dsts(Ains),
                                                                    "l.add",
                                                                    [['imm-i', Kv], [var, Scn]],
                                                                    nil,
                                                                    xa_air_inst_src(Ains),
                                                                    nil
                                                                ),
                                                                xa_air_mk_inst([[Ccn, "b1"]], "l.ult", [[var, xa_air_r4_one_dst(Ains)], Nop], nil, Src0, nil)
                                                            ];
                                                        false ->
                                                            [
                                                                Ains,
                                                                xa_air_mk_inst([[Ccn, "b1"]], "l.ult", [[var, xa_air_r4_one_dst(Ains)], Nop], nil, Src0, nil)
                                                            ]
                                                    end
                                            end,
                                            Cblk = case al_truthy(DirectF) of
                                                true -> nil;
                                                false ->
                                                    xa_air_mk_blk(
                                                        Nb,
                                                        Cnm,
                                                        nil,
                                                        xa_air_list_to_vec(CbIs),
                                                        xa_air_mk_term("br", [[var, Ccn], Rt, Rf], Src0, nil),
                                                        ["cold"]
                                                    )
                                            end,
                                            Ed0 = case (al_truthy(DirectF) andalso (not (maps:get(Anm, UcM, nil) =:= 1))) of
                                                true -> xa_air_r13sg_sink_a_fb(al_put(#{}, B, Nblk), Blks, Fb, Ains);
                                                false -> al_put(#{}, B, Nblk)
                                            end,
                                            Ed1 = case (not al_truthy(SinkS_1)) of
                                                true -> Ed0;
                                                false ->
                                                    Tblk = al_at(Blks, Tb),
                                                    Tiv = xa_air_blk_insts(Tblk),
                                                    Ntiv = xa_air_list_to_vec(al_cons(Sins, lists:reverse(xa_air_opt_gvn_prefix(Tiv, 0, al_len(Tiv), nil)))),
                                                    al_put(Ed0, Tb, xa_air_mk_blk(
    Tb,
    xa_air_blk_name(Tblk),
    xa_air_blk_params(Tblk),
    Ntiv,
    xa_air_blk_term(Tblk),
    xa_air_blk_attrs(Tblk)
))
                                            end,
                                            Ed2 = case ((Hdb < 0) orelse (His_1 =:= nil orelse His_1 =:= [])) of
                                                true -> Ed1;
                                                false ->
                                                    Dblk = al_at(Blks, Hdb),
                                                    Div = xa_air_blk_insts(Dblk),
                                                    Ndiv = xa_air_list_to_vec(xa_append_fast(lists:reverse(xa_air_opt_gvn_prefix(Div, 0, al_len(Div), nil)), His_1)),
                                                    al_put(Ed1, Hdb, xa_air_mk_blk(
    Hdb,
    xa_air_blk_name(Dblk),
    xa_air_blk_params(Dblk),
    Ndiv,
    xa_air_blk_term(Dblk),
    xa_air_blk_attrs(Dblk)
))
                                            end,
                                            B1 = xa_air_r2_apply_edits(Blks, 0, Nb, Ed2, nil),
                                            B2 = case al_truthy(DirectF) of
                                                true -> B1;
                                                false -> xa_air_list_to_vec(xa_append_fast(lists:reverse(xa_air_opt_gvn_prefix(B1, 0, Nb, nil)), [Cblk]))
                                            end,
                                            xa_air_r13sg_rounds(xa_air_opt_rebuild_fn(Fn, B2), al_wrap((Rem - 1)), Hm1)
                                    end
                            end
                    end
            end
    end.

xa_air_opt_r13_scale_guard_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false -> xa_air_r13sg_rounds(Fn, 24, #{})
    end.

%% Record `d` in `vlen-m` ONLY when `d = (l.load (type i64) base (i 3))` and `base` is a tagged `val` carrying an explicit
%% typed-vector `(kind i32-vec|i64-vec|f32-vec|f64-vec)` fact in `vt` (so offset 3 is the non-negative length < 2^50).
% local
% -spec xa_air_r13nn_scan_vlen(list(), integer(), integer(), any(), any()) -> any().
xa_air_r13nn_scan_vlen(Iv, I, N, Vt, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            As = xa_air_inst_args(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                (al_str(xa_air_inst_op(Ins)) =:= "l.load") andalso
                (xa_list_len(As) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (al_str(xa_air_v_op_type(al_nth(1, As), Vt)) =:= "val") andalso
                al_truthy(begin
                    Kf = xa_air_r6m_kind_fact(xa_air_v_val_facts(xa_air_v_op_arg1(al_nth(1, As)), Vt)),
                    case (not (Kf =:= nil orelse Kf =:= [])) of
                        true ->
                            begin
                                Ks = al_str(al_nth(1, Kf)),
                                ((Ks =:= "i32-vec") orelse
                                    (Ks =:= "i64-vec") orelse
                                    (Ks =:= "f32-vec") orelse
                                    (Ks =:= "f64-vec"))
                            end;
                        false -> nil
                    end
                end) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, As)) =:= 3)) of
                true -> xa_air_r13nn_scan_vlen(Iv, al_wrap((I + 1)), N, Vt, al_put(M, D, true));
                false -> xa_air_r13nn_scan_vlen(Iv, al_wrap((I + 1)), N, Vt, M)
            end
    end.

% local
% -spec xa_air_r13nn_vlen_blks(list(), integer(), integer(), any(), any()) -> any().
xa_air_r13nn_vlen_blks(Blks, B, Nb, Vt, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            xa_air_r13nn_vlen_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Vt,
                xa_air_r13nn_scan_vlen(Iv, 0, al_len(Iv), Vt, M)
            )
    end.

% local
% -spec xa_air_r13nn_scan_cmps(list(), integer(), integer(), any()) -> any().
xa_air_r13nn_scan_cmps(Iv, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                (xa_list_len(As) =:= 2) andalso
                ((Op =:= "l.ult") orelse
                    (Op =:= "l.ule") orelse
                    (Op =:= "l.uge") orelse
                    (Op =:= "l.ge") orelse
                    (Op =:= "l.lt") orelse
                    (Op =:= "l.gt"))) of
                true -> xa_air_r13nn_scan_cmps(Iv, al_wrap((I + 1)), N, al_put(M, D, [Op, al_nth(0, As), al_nth(1, As)]));
                false -> xa_air_r13nn_scan_cmps(Iv, al_wrap((I + 1)), N, M)
            end
    end.

% local
% -spec xa_air_r13nn_cmp_blks(list(), integer(), integer(), any()) -> any().
xa_air_r13nn_cmp_blks(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            xa_air_r13nn_cmp_blks(Blks, al_wrap((B + 1)), Nb, xa_air_r13nn_scan_cmps(Iv, 0, al_len(Iv), M))
    end.

% local
% -spec xa_air_r13nn_edge_add(integer(), string(), list(), any(), any(), any(), any()) -> any().
xa_air_r13nn_edge_add(P, Bnm, Blks, Vt, CmpM, VlenM, Nn) ->
    Tm = xa_air_blk_term(al_at(Blks, P)),
    case ((Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
        (not (xa_list_len(xa_air_term_args(Tm)) =:= 3))) of
        true -> Nn;
        false ->
            Tas = xa_air_term_args(Tm),
            C0 = al_nth(0, Tas),
            Rt = al_nth(1, Tas),
            Rf = al_nth(2, Tas),
            case ((not (xa_air_v_op_tag(C0) =:= var)) orelse
                (not (xa_air_v_op_tag(Rt) =:= 'blk-ref')) orelse
                (not (xa_air_v_op_tag(Rf) =:= 'blk-ref')) orelse
                (al_str(xa_air_v_op_arg1(Rt)) =:= al_str(xa_air_v_op_arg1(Rf)))) of
                true -> Nn;
                false ->
                    Ci = maps:get(xa_air_v_op_arg1(C0), CmpM, nil),
                    IsT = (al_str(xa_air_v_op_arg1(Rt)) =:= Bnm),
                    IsF = (al_str(xa_air_v_op_arg1(Rf)) =:= Bnm),
                    case (Ci =:= nil orelse Ci =:= []) of
                        true -> Nn;
                        false ->
                            Cop = al_nth(0, Ci),
                            A0 = al_nth(1, Ci),
                            A1 = al_nth(2, Ci),
                            A0I64 = ((xa_air_v_op_tag(A0) =:= var) andalso (al_str(xa_air_v_op_type(A0, Vt)) =:= "i64")),
                            case (not al_truthy(A0I64)) of
                                true -> Nn;
                                false -> case ((al_truthy(IsT) andalso (Cop =:= "l.ult")) orelse (al_truthy(IsF) andalso (Cop =:= "l.uge"))) of
                                    true -> case ((xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A1))) andalso
                                        (xa_air_v_op_arg1(A1) > 0) andalso
                                        (xa_air_v_op_arg1(A1) =< 576460752303423488)) of
                                        true -> al_put(Nn, xa_air_v_op_arg1(A0), xa_air_v_op_arg1(A1));
                                        false -> case ((xa_air_v_op_tag(A1) =:= var) andalso maps:is_key(xa_air_v_op_arg1(A1), VlenM)) of
                                            true -> al_put(Nn, xa_air_v_op_arg1(A0), 1125899906842624);
                                            false -> Nn
                                        end
                                    end;
                                    false -> case (al_truthy(IsT) andalso
                                        (Cop =:= "l.ule") andalso
                                        (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A1))) andalso
                                        (xa_air_v_op_arg1(A1) >= 0) andalso
                                        (xa_air_v_op_arg1(A1) < 576460752303423488)) of
                                        true -> al_put(Nn, xa_air_v_op_arg1(A0), al_wrap((xa_air_v_op_arg1(A1) + 1)));
                                        false -> case (al_truthy(IsT) andalso
                                            (Cop =:= "l.ge") andalso
                                            (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                                            (xa_air_v_op_arg1(A1) =:= 0)) of
                                            true -> case maps:is_key(xa_air_v_op_arg1(A0), Nn) of
                                                true -> Nn;
                                                false -> al_put(Nn, xa_air_v_op_arg1(A0), 0)
                                            end;
                                            false -> case (al_truthy(IsF) andalso
                                                (Cop =:= "l.lt") andalso
                                                (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                                                (xa_air_v_op_arg1(A1) =:= 0)) of
                                                true -> case maps:is_key(xa_air_v_op_arg1(A0), Nn) of
                                                    true -> Nn;
                                                    false -> al_put(Nn, xa_air_v_op_arg1(A0), 0)
                                                end;
                                                false -> Nn
                                            end
                                        end
                                    end
                                end
                            end
                    end
            end
    end.

% local
xa_air_r13nn_op_ub(Op, Nn) ->
    Tg = xa_air_v_op_tag(Op),
    case (Tg =:= var) of
        true -> maps:get(xa_air_v_op_arg1(Op), Nn, nil);
        false -> case ((Tg =:= 'imm-i') andalso
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(Op))) andalso
            (xa_air_v_op_arg1(Op) >= 0)) of
            true -> case (xa_air_v_op_arg1(Op) < 576460752303423488) of
                true -> al_wrap((xa_air_v_op_arg1(Op) + 1));
                false -> 0
            end;
            false -> nil
        end
    end.

% local
% -spec xa_air_r13nn_step_iv(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r13nn_step_iv(Iv, I, N, Vt, Nn, TrM, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Iv
                end,
                Nn,
                TrM,
                Chg
            ];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            Dty = case (D =:= nil orelse D =:= []) of
                true -> "";
                false -> al_str(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins))))
            end,
            case ((not (D =:= nil orelse D =:= [])) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                ((Op =:= "l.ne") orelse (Op =:= "l.eq")) andalso
                (xa_list_len(As) =:= 2) andalso
                (((xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (al_str(xa_air_v_op_type(al_nth(0, As), Vt)) =:= "i64") andalso
                        maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), Nn) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) < 0)) orelse
                    ((xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                        (al_str(xa_air_v_op_type(al_nth(1, As), Vt)) =:= "i64") andalso
                        maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), Nn) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(0, As)))) andalso
                        (xa_air_v_op_arg1(al_nth(0, As)) < 0)))) of
                true -> Ni = xa_air_mk_inst(
                    xa_air_inst_dsts(Ins),
                    case (Op =:= "l.ne") of
                        true -> "l.eq";
                        false -> "l.ne"
                    end,
                    [['imm-i', 0], ['imm-i', 0]],
                    nil,
                    xa_air_inst_src(Ins),
                    nil
                ),
                xa_air_r13nn_step_iv(Iv, al_wrap((I + 1)), N, Vt, Nn, TrM, al_cons(Ni, Acc), true);
                false -> case ((not (D =:= nil orelse D =:= [])) andalso
                    ((Op =:= "l.fix.word") orelse (Op =:= "l.val.bits") orelse (Op =:= "h.refine")) andalso
                    ((Dty =:= "i64") orelse (Dty =:= "val")) andalso
                    (xa_list_len(As) =:= 1) andalso
                    (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                    al_truthy(begin
                        Sty = al_str(xa_air_v_op_type(al_car(As), Vt)),
                        ((Sty =:= "i64") orelse (Sty =:= "val"))
                    end) andalso
                    maps:is_key(xa_air_v_op_arg1(al_car(As)), Nn)) of
                    true -> xa_air_r13nn_step_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Vt,
                        al_put(Nn, D, maps:get(xa_air_v_op_arg1(al_car(As)), Nn, nil)),
                        TrM,
                        al_cons(Ins, Acc),
                        Chg
                    );
                    false -> case ((not (D =:= nil orelse D =:= [])) andalso
                        (Op =:= "l.trunc") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                        (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                        (al_str(xa_air_v_op_type(al_nth(1, As), Vt)) =:= "i64")) of
                        true -> Ux = maps:get(xa_air_v_op_arg1(al_nth(1, As)), Nn, nil),
                        xa_air_r13nn_step_iv(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            Vt,
                            Nn,
                            case ((not (Ux =:= nil orelse Ux =:= [])) andalso (Ux > 0) andalso (Ux =< 2147483648)) of
                                true -> al_put(TrM, D, Ux);
                                false -> TrM
                            end,
                            al_cons(Ins, Acc),
                            Chg
                        );
                        false -> case ((not (D =:= nil orelse D =:= [])) andalso
                            (Op =:= "l.sext") andalso
                            (Dty =:= "i64") andalso
                            (xa_list_len(As) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                            (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                            maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), TrM)) of
                            true -> xa_air_r13nn_step_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                Vt,
                                al_put(Nn, D, maps:get(xa_air_v_op_arg1(al_nth(1, As)), TrM, nil)),
                                TrM,
                                al_cons(Ins, Acc),
                                Chg
                            );
                            false -> case ((not (D =:= nil orelse D =:= [])) andalso
                                (Op =:= "l.sar") andalso
                                (Dty =:= "i64") andalso
                                (xa_list_len(As) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                (al_str(xa_air_v_op_type(al_nth(0, As), Vt)) =:= "i64") andalso
                                maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), Nn) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                                (xa_air_v_op_arg1(al_nth(1, As)) >= 0) andalso
                                (xa_air_v_op_arg1(al_nth(1, As)) =< 62)) of
                                true -> Ux_1 = maps:get(xa_air_v_op_arg1(al_nth(0, As)), Nn, nil),
                                K = xa_air_v_op_arg1(al_nth(1, As)),
                                U1 = case (Ux_1 > 0) of
                                    true -> al_wrap(((al_wrap((Ux_1 - 1)) bsr (K band 63)) + 1));
                                    false -> 0
                                end,
                                xa_air_r13nn_step_iv(Iv, al_wrap((I + 1)), N, Vt, al_put(Nn, D, U1), TrM, al_cons(Ins, Acc), Chg);
                                false -> case ((not (D =:= nil orelse D =:= [])) andalso
                                    (Op =:= "l.shr") andalso
                                    (Dty =:= "i64") andalso
                                    (xa_list_len(As) =:= 2) andalso
                                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                                    (xa_air_v_op_arg1(al_nth(1, As)) >= 1) andalso
                                    (xa_air_v_op_arg1(al_nth(1, As)) =< 63)) of
                                    true -> K_1 = xa_air_v_op_arg1(al_nth(1, As)),
                                    U1_1 = case (K_1 >= 5) of
                                        true -> al_wrap((1 bsl (al_wrap((64 - K_1)) band 63)));
                                        false -> 0
                                    end,
                                    xa_air_r13nn_step_iv(Iv, al_wrap((I + 1)), N, Vt, al_put(Nn, D, U1_1), TrM, al_cons(Ins, Acc), Chg);
                                    false -> case ((not (D =:= nil orelse D =:= [])) andalso
                                        (Op =:= "l.shl") andalso
                                        (Dty =:= "i64") andalso
                                        (xa_list_len(As) =:= 2) andalso
                                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                        (al_str(xa_air_v_op_type(al_nth(0, As), Vt)) =:= "i64") andalso
                                        maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), Nn) andalso
                                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                                        (xa_air_v_op_arg1(al_nth(1, As)) >= 0) andalso
                                        (xa_air_v_op_arg1(al_nth(1, As)) =< 16)) of
                                        true -> Ux_2 = maps:get(xa_air_v_op_arg1(al_nth(0, As)), Nn, nil),
                                        K_2 = xa_air_v_op_arg1(al_nth(1, As)),
                                        xa_air_r13nn_step_iv(
                                            Iv,
                                            al_wrap((I + 1)),
                                            N,
                                            Vt,
                                            case ((Ux_2 > 0) andalso (Ux_2 =< (576460752303423488 bsr (K_2 band 63)))) of
                                                true -> al_put(Nn, D, al_wrap((al_wrap((al_wrap((Ux_2 - 1)) bsl (K_2 band 63))) + 1)));
                                                false -> Nn
                                            end,
                                            TrM,
                                            al_cons(Ins, Acc),
                                            Chg
                                        );
                                        false -> case ((not (D =:= nil orelse D =:= [])) andalso
                                            (Op =:= "l.and") andalso
                                            (Dty =:= "i64") andalso
                                            (xa_list_len(As) =:= 2)) of
                                            true -> M0 = case ((xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                                                (xa_air_v_op_arg1(al_nth(1, As)) >= 0) andalso
                                                (xa_air_v_op_arg1(al_nth(1, As)) =< 1073741824)) of
                                                true -> xa_air_v_op_arg1(al_nth(1, As));
                                                false -> case ((xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-i') andalso
                                                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(0, As)))) andalso
                                                    (xa_air_v_op_arg1(al_nth(0, As)) >= 0) andalso
                                                    (xa_air_v_op_arg1(al_nth(0, As)) =< 1073741824)) of
                                                    true -> xa_air_v_op_arg1(al_nth(0, As));
                                                    false -> -1
                                                end
                                            end,
                                            xa_air_r13nn_step_iv(
                                                Iv,
                                                al_wrap((I + 1)),
                                                N,
                                                Vt,
                                                case (M0 >= 0) of
                                                    true -> al_put(Nn, D, al_wrap((M0 + 1)));
                                                    false -> Nn
                                                end,
                                                TrM,
                                                al_cons(Ins, Acc),
                                                Chg
                                            );
                                            false -> case ((not (D =:= nil orelse D =:= [])) andalso
                                                (Op =:= "l.select") andalso
                                                (Dty =:= "i64") andalso
                                                (xa_list_len(As) =:= 3)) of
                                                true -> Ua = xa_air_r13nn_op_ub(al_nth(1, As), Nn),
                                                Ub = xa_air_r13nn_op_ub(al_nth(2, As), Nn),
                                                case ((not (Ua =:= nil orelse Ua =:= [])) andalso (not (Ub =:= nil orelse Ub =:= []))) of
                                                    true ->
                                                        U1_2 = case ((Ua > 0) andalso (Ub > 0)) of
                                                            true ->
                                                                case (Ua > Ub) of
                                                                    true -> Ua;
                                                                    false -> Ub
                                                                end;
                                                            false -> 0
                                                        end,
                                                        xa_air_r13nn_step_iv(Iv, al_wrap((I + 1)), N, Vt, al_put(Nn, D, U1_2), TrM, al_cons(Ins, Acc), Chg);
                                                    false -> xa_air_r13nn_step_iv(Iv, al_wrap((I + 1)), N, Vt, Nn, TrM, al_cons(Ins, Acc), Chg)
                                                end;
                                                false -> xa_air_r13nn_step_iv(Iv, al_wrap((I + 1)), N, Vt, Nn, TrM, al_cons(Ins, Acc), Chg)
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
% -spec xa_air_r13nn_rpo(any(), list(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r13nn_rpo(Rpo, Blks, Vt, Idom, Pc, It, CmpM, VlenM, NnOut, TrOut, Ed, Chg) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [Ed, Chg, NnOut];
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blks, B),
            Bnm = al_str(xa_air_blk_name(Blk)),
            P = case (B =:= 0) of
                true -> -1;
                false -> xa_air_r13_idom_get(Idom, B)
            end,
            ItP = maps:is_key(Bnm, It),
            Nn0 = case (al_truthy(ItP) orelse (B =< 0) orelse (P =:= nil orelse P =:= []) orelse (P < 0)) of
                true -> #{};
                false ->
                    case maps:get(P, NnOut, nil) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            #{}
                    end
            end,
            Tr0 = case (al_truthy(ItP) orelse (B =< 0) orelse (P =:= nil orelse P =:= []) orelse (P < 0)) of
                true -> #{};
                false ->
                    case maps:get(P, TrOut, nil) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            #{}
                    end
            end,
            Nn1 = case ((not al_truthy(ItP)) andalso
                (B > 0) andalso
                (not (P =:= nil orelse P =:= [])) andalso
                (P >= 0) andalso
                (maps:get(B, Pc, nil) =:= 1)) of
                true -> xa_air_r13nn_edge_add(P, Bnm, Blks, Vt, CmpM, VlenM, Nn0);
                false -> Nn0
            end,
            Iv = xa_air_blk_insts(Blk),
            St = xa_air_r13nn_step_iv(Iv, 0, al_len(Iv), Vt, Nn1, Tr0, nil, nil),
            Bchg = al_nth(3, St),
            Ed1 = case al_truthy(Bchg) of
                true ->
                    al_put(Ed, B, xa_air_mk_blk(
    B,
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    al_nth(0, St),
    xa_air_blk_term(Blk),
    xa_air_blk_attrs(Blk)
));
                false -> Ed
            end,
            xa_air_r13nn_rpo(
                al_cdr(Rpo),
                Blks,
                Vt,
                Idom,
                Pc,
                It,
                CmpM,
                VlenM,
                al_put(NnOut, B, al_nth(1, St)),
                al_put(TrOut, B, al_nth(2, St)),
                Ed1,
                case Chg of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> Bchg end
            )
    end.

% local
% -spec xa_air_r13bp_param_idx(any(), string(), integer()) -> any().
xa_air_r13bp_param_idx(Ps, Nm, Idx) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> -1;
        false -> case (xa_air_v_param_name(al_car(Ps)) =:= Nm) of
            true -> Idx;
            false -> xa_air_r13bp_param_idx(al_cdr(Ps), Nm, al_wrap((Idx + 1)))
        end
    end.

% local
% -spec xa_air_r13bp_match_hdr(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r13bp_match_hdr(Blks, H, Nb, Bi, Pc, UcM, It) ->
    Blk = al_at(Blks, H),
    Hnm = al_str(xa_air_blk_name(Blk)),
    Ats = xa_air_blk_attrs(Blk),
    Ps = xa_air_blk_params(Blk),
    Iv = xa_air_blk_insts(Blk),
    Tm = xa_air_blk_term(Blk),
    case ((H =< 0) orelse
        (Ps =:= nil orelse Ps =:= []) orelse
        (not (al_len(Iv) =:= 1)) orelse
        (Tm =:= nil orelse Tm =:= []) orelse
        maps:is_key(Hnm, It) orelse
        al_truthy(xa_air_v_has_attr_p(Ats, "cold")) orelse
        al_truthy(xa_air_v_has_attr_p(Ats, "pwf-cold")) orelse
        al_truthy(xa_air_v_has_attr_p(Ats, "handler")) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
        (not (xa_list_len(xa_air_term_args(Tm)) =:= 3))) of
        true -> nil;
        false ->
            Ins = al_at(Iv, 0),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Cd = xa_air_r4_one_dst(Ins),
            Tas = xa_air_term_args(Tm),
            C0 = al_nth(0, Tas),
            Rt = al_nth(1, Tas),
            Rf = al_nth(2, Tas),
            case ((Cd =:= nil orelse Cd =:= []) orelse
                (not al_null(xa_air_inst_facts(Ins))) orelse
                (not (maps:get(Cd, UcM, nil) =:= 1)) orelse
                (not (xa_air_v_op_tag(C0) =:= var)) orelse
                (not (xa_air_v_op_arg1(C0) =:= Cd)) orelse
                (not (xa_air_v_op_tag(Rt) =:= 'blk-ref')) orelse
                (not (xa_air_v_op_tag(Rf) =:= 'blk-ref')) orelse
                (not al_null(xa_air_v_op_arg2(Rt))) orelse
                (not al_null(xa_air_v_op_arg2(Rf))) orelse
                (not (xa_list_len(As) =:= 2)) orelse
                (not (xa_air_v_op_tag(al_nth(0, As)) =:= var)) orelse
                (not (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) orelse
                (not al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))))) of
                true -> nil;
                false ->
                    Pidx = xa_air_r13bp_param_idx(Ps, xa_air_v_op_arg1(al_nth(0, As)), 0),
                    Kv = xa_air_v_op_arg1(al_nth(1, As)),
                    Tb = maps:get(al_str(xa_air_v_op_arg1(Rt)), Bi, nil),
                    Fb = maps:get(al_str(xa_air_v_op_arg1(Rf)), Bi, nil),
                    case ((Pidx < 0) orelse
                        (not (al_str(xa_air_v_param_type(al_nth(Pidx, Ps))) =:= "i64")) orelse
                        (Tb =:= nil orelse Tb =:= []) orelse
                        (Fb =:= nil orelse Fb =:= []) orelse
                        (Tb =< 0) orelse
                        (Fb =< 0) orelse
                        (Tb =:= Fb) orelse
                        (Tb =:= H) orelse
                        (Fb =:= H)) of
                        true -> nil;
                        false ->
                            Spec = case ((Op =:= "l.eq") andalso (Kv < 0)) of
                                true -> [nn, Fb, nil, 0];
                                false -> case ((Op =:= "l.ne") andalso (Kv < 0)) of
                                    true -> [nn, Tb, true, 0];
                                    false -> case ((Op =:= "l.ult") andalso (Kv > 0) andalso (Kv =< 576460752303423488)) of
                                        true -> [ult, Tb, true, Kv];
                                        false -> nil
                                    end
                                end
                            end,
                            case (Spec =:= nil orelse Spec =:= []) of
                                true -> nil;
                                false ->
                                    Bb = al_nth(1, Spec),
                                    Ob = case al_truthy(al_nth(2, Spec)) of
                                        true -> Fb;
                                        false -> Tb
                                    end,
                                    Bblk = al_at(Blks, Bb),
                                    Bbnm = al_str(xa_air_blk_name(Bblk)),
                                    Bats = xa_air_blk_attrs(Bblk),
                                    case ((maps:get(Bb, Pc, nil) =:= 1) andalso
                                        (not maps:is_key(Bbnm, It)) andalso
                                        al_null(xa_air_blk_params(Bblk)) andalso
                                        (not al_truthy(xa_air_v_has_attr_p(Bats, "handler"))) andalso
                                        (not al_truthy(xa_air_v_has_attr_p(Bats, "cold"))) andalso
                                        (not al_truthy(xa_air_v_has_attr_p(Bats, "pwf-cold")))) of
                                        true -> [H, Bb, al_nth(0, Spec), al_nth(2, Spec), al_nth(3, Spec), Pidx, Ob];
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

% local
% -spec xa_air_r13bp_edge_ok_p(any(), any(), integer(), any()) -> any().
xa_air_r13bp_edge_ok_p(Arg, Kind, Lim, Nn) ->
    Ub = xa_air_r13nn_op_ub(Arg, Nn),
    case (Ub =:= nil orelse Ub =:= []) of
        true -> nil;
        false -> case (Kind =:= nn) of
            true -> true;
            false -> ((Ub > 0) andalso (Ub =< Lim))
        end
    end.

%% Only collect loop-backedge predecessors `p` strictly dominated by `h` so `h` stays reachable and dominating.
% local
% -spec xa_air_r13bp_collect_preds(list(), integer(), integer(), integer(), string(), integer(), integer(), any(), integer(), any(), any(), any()) -> any().
xa_air_r13bp_collect_preds(Blks, P, Nb, H, Hnm, Np, Pidx, Kind, Lim, Idom, NnOut, Acc) ->
    case (P >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Blks, P),
            Tm = xa_air_blk_term(Blk),
            case ((not (P =:= H)) andalso
                al_truthy(xa_air_r13_dom_p(Idom, H, P, Nb)) andalso
                (not (Tm =:= nil orelse Tm =:= [])) andalso
                (al_str(xa_air_term_op(Tm)) =:= "jump") andalso
                (xa_list_len(xa_air_term_args(Tm)) =:= 1) andalso
                al_truthy(begin
                    Ref = al_car(xa_air_term_args(Tm)),
                    case (xa_air_v_op_tag(Ref) =:= 'blk-ref') of
                        true ->
                            case (al_str(xa_air_v_op_arg1(Ref)) =:= Hnm) of
                                true ->
                                    case (xa_list_len(xa_air_v_op_arg2(Ref)) =:= Np) of
                                        true ->
                                            xa_air_r13bp_edge_ok_p(
                                                al_nth(Pidx, xa_air_v_op_arg2(Ref)),
                                                Kind,
                                                Lim,
                                                case maps:get(P, NnOut, nil) of
                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                    _ ->
                                                        #{}
                                                end
                                            );
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
                end)) of
                true ->
                    xa_air_r13bp_collect_preds(
                        Blks,
                        al_wrap((P + 1)),
                        Nb,
                        H,
                        Hnm,
                        Np,
                        Pidx,
                        Kind,
                        Lim,
                        Idom,
                        NnOut,
                        al_cons(P, Acc)
                    );
                false ->
                    xa_air_r13bp_collect_preds(
                        Blks,
                        al_wrap((P + 1)),
                        Nb,
                        H,
                        Hnm,
                        Np,
                        Pidx,
                        Kind,
                        Lim,
                        Idom,
                        NnOut,
                        Acc
                    )
            end
    end.

%% Verify every use of `pnm` outside `h` is either dominated by `bb` (so renamed to `bb`'s fresh param) or dominated
%% by `ob` when `pc[ob] == 1` (sole pred `h`): since `ob` dominates `k` in the original CFG, no path from `bb` can
%% reach `k` without visiting `ob`, and `pc[ob] == 1` forces every visit to `ob` through `h` (binding fresh `h` params).
% local
% -spec xa_air_r13bp_var_uses_ok_p(list(), integer(), integer(), integer(), integer(), integer(), any(), string(), any()) -> any().
xa_air_r13bp_var_uses_ok_p(Blks, K, Nb, H, Bb, Ob, ObSpP, Pnm, Idom) ->
    case (K >= Nb) of
        true -> true;
        false -> case (K =:= H) of
            true -> xa_air_r13bp_var_uses_ok_p(Blks, al_wrap((K + 1)), Nb, H, Bb, Ob, ObSpP, Pnm, Idom);
            false -> case (not al_truthy(xa_air_r13_blk_uses_var_p(al_at(Blks, K), Pnm))) of
                true -> xa_air_r13bp_var_uses_ok_p(Blks, al_wrap((K + 1)), Nb, H, Bb, Ob, ObSpP, Pnm, Idom);
                false -> case (al_truthy(xa_air_r13_dom_p(Idom, Bb, K, Nb)) orelse
                    (al_truthy(ObSpP) andalso al_truthy(xa_air_r13_dom_p(Idom, Ob, K, Nb)))) of
                    true -> xa_air_r13bp_var_uses_ok_p(Blks, al_wrap((K + 1)), Nb, H, Bb, Ob, ObSpP, Pnm, Idom);
                    false -> nil
                end
            end
        end
    end.

% local
% -spec xa_air_r13bp_ps_uses_ok_p(any(), list(), integer(), integer(), integer(), integer(), any(), any()) -> any().
xa_air_r13bp_ps_uses_ok_p(Ps, Blks, Nb, H, Bb, Ob, ObSpP, Idom) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false ->
            case al_truthy(xa_air_r13bp_var_uses_ok_p(Blks, 0, Nb, H, Bb, Ob, ObSpP, xa_air_v_param_name(al_car(Ps)), Idom)) of
                true -> xa_air_r13bp_ps_uses_ok_p(al_cdr(Ps), Blks, Nb, H, Bb, Ob, ObSpP, Idom);
                false -> nil
            end
    end.

% local
% -spec xa_air_r13bp_mk_ps(any(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r13bp_mk_ps(Ps, Idx, Vt, Tk, Nps, SubM, Vops) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [lists:reverse(Nps), SubM, lists:reverse(Vops)];
        false ->
            P = al_car(Ps),
            Pnm = xa_air_v_param_name(P),
            Nnm = xa_air_opt_loop_fresh_blk("_r13bp_", (al_str(Idx) ++ "_"), 0, Vt, Tk),
            Np = case (xa_list_len(P) >= 3) of
                true -> [Nnm, xa_air_v_param_type(P), al_nth(2, P)];
                false -> [Nnm, xa_air_v_param_type(P)]
            end,
            xa_air_r13bp_mk_ps(
                al_cdr(Ps),
                al_wrap((Idx + 1)),
                Vt,
                al_put(Tk, Nnm, true),
                al_cons(Np, Nps),
                al_put(SubM, Pnm, [var, Nnm]),
                al_cons([var, Pnm], Vops)
            )
    end.

% local
% -spec xa_air_r13bp_dom_sub_blks(list(), integer(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r13bp_dom_sub_blks(Blks, B, Nb, Bb, Idom, SubM, Ed) ->
    case (B >= Nb) of
        true -> Ed;
        false ->
            case (not al_truthy(xa_air_r13_dom_p(Idom, Bb, B, Nb))) of
                true -> xa_air_r13bp_dom_sub_blks(Blks, al_wrap((B + 1)), Nb, Bb, Idom, SubM, Ed);
                false ->
                    Blk = case maps:is_key(B, Ed) of
                        true -> maps:get(B, Ed, nil);
                        false -> al_at(Blks, B)
                    end,
                    Iv = xa_air_blk_insts(Blk),
                    Tm = xa_air_blk_term(Blk),
                    Niv = xa_air_r2rl_sub_insts(Iv, SubM),
                    Ntm = case (Tm =:= nil orelse Tm =:= []) of
                        true -> nil;
                        false ->
                            xa_air_mk_term(
                                xa_air_term_op(Tm),
                                xa_air_opt_subst_ops(xa_air_term_args(Tm), SubM, nil),
                                xa_air_term_src(Tm),
                                xa_air_term_attrs(Tm)
                            )
                    end,
                    xa_air_r13bp_dom_sub_blks(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Bb,
                        Idom,
                        SubM,
                        al_put(Ed, B, xa_air_mk_blk(B, xa_air_blk_name(Blk), xa_air_blk_params(Blk), Niv, Ntm, xa_air_blk_attrs(Blk)))
                    )
            end
    end.

% local
% -spec xa_air_r13bp_rw_preds(any(), list(), string(), any()) -> any().
xa_air_r13bp_rw_preds(Preds, Blks, Bbnm, Ed) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> Ed;
        false ->
            P = al_car(Preds),
            Blk = case maps:is_key(P, Ed) of
                true -> maps:get(P, Ed, nil);
                false -> al_at(Blks, P)
            end,
            Tm = xa_air_blk_term(Blk),
            Args = xa_air_v_op_arg2(al_car(xa_air_term_args(Tm))),
            Ntm = xa_air_mk_term("jump", [['blk-ref', Bbnm, Args]], xa_air_term_src(Tm), xa_air_term_attrs(Tm)),
            xa_air_r13bp_rw_preds(
                al_cdr(Preds),
                Blks,
                Bbnm,
                al_put(Ed, P, xa_air_mk_blk(
                    P,
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    xa_air_blk_insts(Blk),
                    Ntm,
                    xa_air_blk_attrs(Blk)
                ))
            )
    end.

% local
% -spec xa_air_r13bp_find(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r13bp_find(Blks, H, Nb, Bi, Pc, UcM, It, Idom, NnOut) ->
    case (H >= Nb) of
        true -> nil;
        false ->
            Hm = xa_air_r13bp_match_hdr(Blks, H, Nb, Bi, Pc, UcM, It),
            case (Hm =:= nil orelse Hm =:= []) of
                true -> xa_air_r13bp_find(Blks, al_wrap((H + 1)), Nb, Bi, Pc, UcM, It, Idom, NnOut);
                false ->
                    Hblk = al_at(Blks, H),
                    Hnm = al_str(xa_air_blk_name(Hblk)),
                    Hps = xa_air_blk_params(Hblk),
                    Np = xa_list_len(Hps),
                    Bb = al_nth(1, Hm),
                    Ob = al_nth(6, Hm),
                    ObSpP = (maps:get(Ob, Pc, nil) =:= 1),
                    Preds = case al_truthy(xa_air_r13bp_ps_uses_ok_p(Hps, Blks, Nb, H, Bb, Ob, ObSpP, Idom)) of
                        true ->
                            xa_air_r13bp_collect_preds(
                                Blks,
                                0,
                                Nb,
                                H,
                                Hnm,
                                Np,
                                al_nth(5, Hm),
                                al_nth(2, Hm),
                                al_nth(4, Hm),
                                Idom,
                                NnOut,
                                nil
                            );
                        false -> nil
                    end,
                    case (Preds =:= nil orelse Preds =:= []) of
                        true -> xa_air_r13bp_find(Blks, al_wrap((H + 1)), Nb, Bi, Pc, UcM, It, Idom, NnOut);
                        false -> al_cons(Hm, Preds)
                    end
            end
    end.

% local
% -spec xa_air_r13bp_rounds(any(), integer()) -> any().
xa_air_r13bp_rounds(Fn, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            F0 = xa_air_opt_l_cfg_dce(Fn),
            Blks = xa_air_fn_blocks(F0),
            Nb = al_len(Blks),
            case ((Nb < 3) orelse (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
                true -> Fn;
                false ->
                    Bi = xa_air_fn_blkidx(F0),
                    Vt = xa_air_fn_valtbl(F0),
                    Pri = xa_air_opt_blks_pri(Blks, Bi),
                    Rpo = al_nth(1, Pri),
                    Idom = al_nth(2, Pri),
                    case (not (xa_list_len(Rpo) =:= Nb)) of
                        true -> Fn;
                        false ->
                            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                            case (al_len(It) > 0) of
                                true -> Fn;
                                false ->
                                    Pc = xa_air_opt_l_dp_pred_counts(Blks, 0, Nb, Bi, #{}),
                                    UcM = xa_air_r5_uc_blks(Blks, 0, Nb, #{}),
                                    VlenM = xa_air_r13nn_vlen_blks(Blks, 0, Nb, Vt, #{}),
                                    CmpM = xa_air_r13nn_cmp_blks(Blks, 0, Nb, #{}),
                                    R0 = xa_air_r13nn_rpo(Rpo, Blks, Vt, Idom, Pc, It, CmpM, VlenM, #{}, #{}, #{}, nil),
                                    NnOut = al_nth(2, R0),
                                    case al_truthy(al_nth(1, R0)) of
                                        true ->
                                            xa_air_r13bp_rounds(
                                                xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(F0, xa_air_r2_apply_edits(Blks, 0, Nb, al_nth(0, R0), nil))),
                                                al_wrap((Rem - 1))
                                            );
                                        false ->
                                            Hit = xa_air_r13bp_find(Blks, 1, Nb, Bi, Pc, UcM, It, Idom, NnOut),
                                            case (Hit =:= nil orelse Hit =:= []) of
                                                true -> Fn;
                                                false ->
                                                    Hm = al_car(Hit),
                                                    Preds = al_cdr(Hit),
                                                    H = al_nth(0, Hm),
                                                    Bb = al_nth(1, Hm),
                                                    IsT = al_nth(3, Hm),
                                                    Hblk = al_at(Blks, H),
                                                    Bblk = al_at(Blks, Bb),
                                                    Bbnm = al_str(xa_air_blk_name(Bblk)),
                                                    Hps = xa_air_blk_params(Hblk),
                                                    Pr = xa_air_r13bp_mk_ps(Hps, 0, Vt, #{}, nil, #{}, nil),
                                                    Nps = al_nth(0, Pr),
                                                    SubM = al_nth(1, Pr),
                                                    Vops = al_nth(2, Pr),
                                                    case (not al_truthy(xa_air_r2u_facts_clean_p(F0, Blks, SubM))) of
                                                        true -> Fn;
                                                        false ->
                                                            Htm = xa_air_blk_term(Hblk),
                                                            Htas = xa_air_term_args(Htm),
                                                            Bref = ['blk-ref', Bbnm, Vops],
                                                            Nhtas = case al_truthy(IsT) of
                                                                true -> [al_nth(0, Htas), Bref, al_nth(2, Htas)];
                                                                false -> [al_nth(0, Htas), al_nth(1, Htas), Bref]
                                                            end,
                                                            Nhtm = xa_air_mk_term("br", Nhtas, xa_air_term_src(Htm), xa_air_term_attrs(Htm)),
                                                            Nhblk = xa_air_mk_blk(H, xa_air_blk_name(Hblk), Hps, xa_air_blk_insts(Hblk), Nhtm, xa_air_blk_attrs(Hblk)),
                                                            Bats0 = xa_air_blk_attrs(Bblk),
                                                            Bats1 = case (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Hblk), "loop-header")) andalso
                                                                (not al_truthy(xa_air_v_has_attr_p(Bats0, "loop-header")))) of
                                                                true -> al_cons("loop-header", Bats0);
                                                                false -> Bats0
                                                            end,
                                                            Nbblk0 = xa_air_mk_blk(Bb, xa_air_blk_name(Bblk), Nps, xa_air_blk_insts(Bblk), xa_air_blk_term(Bblk), Bats1),
                                                            Ed0 = al_put(al_put(#{}, H, Nhblk), Bb, Nbblk0),
                                                            Ed1 = xa_air_r13bp_rw_preds(Preds, Blks, Bbnm, Ed0),
                                                            Ed2 = xa_air_r13bp_dom_sub_blks(Blks, 0, Nb, Bb, Idom, SubM, Ed1),
                                                            B1 = xa_air_r2_apply_edits(Blks, 0, Nb, Ed2, nil),
                                                            xa_air_r13bp_rounds(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(F0, B1)), al_wrap((Rem - 1)))
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

xa_air_opt_r13_nonneg_ne_neg_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false -> xa_air_r13bp_rounds(Fn, 4)
    end.

% -spec xa_air_opt_r13_nonneg_ne_neg_text(string()) -> any().
xa_air_opt_r13_nonneg_ne_neg_text(Src) ->
    Pr = xa_air_parse_str(Src),
    case al_null(al_car(Pr)) of
        true -> error(al_cdr(Pr));
        false ->
            M = al_cdr(Pr),
            F = al_car(xa_air_mod_funcs(M)),
            F1 = xa_air_opt_r13_nonneg_ne_neg_fn(F),
            xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(M), xa_air_mod_data(M), [F1], xa_air_mod_attrs(M)))
    end.

% local
xa_air_r14du_has_fix_p(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case ((not al_pairp(al_car(Fs))) andalso (al_str(al_car(Fs)) =:= "fix")) of
            true -> true;
            false -> xa_air_r14du_has_fix_p(al_cdr(Fs))
        end
    end.

% local
xa_air_r14du_m8_op_p(Op, M8M) ->
    Tg = xa_air_v_op_tag(Op),
    case ((Tg =:= var) andalso maps:is_key(xa_air_v_op_arg1(Op), M8M)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Tg =:= 'imm-i') of
                true ->
                    case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(Op))) of
                        true ->
                            ((xa_air_v_op_arg1(Op) band 7) =:= 0);
                        false -> nil
                    end;
                false -> nil
            end
    end.

% local
xa_air_r14du_lim_ok_p(Op, VlenM) ->
    Tg = xa_air_v_op_tag(Op),
    case ((Tg =:= var) andalso maps:is_key(xa_air_v_op_arg1(Op), VlenM)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Tg =:= 'imm-i') of
                true ->
                    case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(Op))) of
                        true ->
                            ((xa_air_v_op_arg1(Op) >= 0) andalso (xa_air_v_op_arg1(Op) =< 72057594037927936));
                        false -> nil
                    end;
                false -> nil
            end
    end.

% local
% -spec xa_air_r14du_scan_iv(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r14du_scan_iv(Iv, I, N, Vt, M8M, VlenM, UgeM, SubM, Sar3M, UltM, Add8M, AddlM, Ult2M) ->
    case (I >= N) of
        true -> [M8M, VlenM, UgeM, SubM, Sar3M, UltM, Add8M, AddlM, Ult2M];
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Dty = case (D =:= nil orelse D =:= []) of
                true -> "";
                false -> al_str(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins))))
            end,
            case (D =:= nil orelse D =:= []) of
                true -> xa_air_r14du_scan_iv(
                    Iv,
                    al_wrap((I + 1)),
                    N,
                    Vt,
                    M8M,
                    VlenM,
                    UgeM,
                    SubM,
                    Sar3M,
                    UltM,
                    Add8M,
                    AddlM,
                    Ult2M
                );
                false -> case ((Op =:= "l.val.bits") andalso
                    (Dty =:= "i64") andalso
                    (xa_list_len(As) =:= 1) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                    al_truthy(xa_air_r14du_has_fix_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_nth(0, As)), Vt)))) of
                    true -> xa_air_r14du_scan_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Vt,
                        al_put(M8M, D, true),
                        VlenM,
                        UgeM,
                        SubM,
                        Sar3M,
                        UltM,
                        Add8M,
                        AddlM,
                        Ult2M
                    );
                    false -> case ((Op =:= "l.shl") andalso
                        (Dty =:= "i64") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) >= 3) andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) =< 63)) of
                        true -> xa_air_r14du_scan_iv(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            Vt,
                            al_put(M8M, D, true),
                            VlenM,
                            UgeM,
                            SubM,
                            Sar3M,
                            UltM,
                            Add8M,
                            AddlM,
                            Ult2M
                        );
                        false -> case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                            (Dty =:= "i64") andalso
                            (xa_list_len(As) =:= 2)) of
                            true -> A0 = al_nth(0, As),
                            A1 = al_nth(1, As),
                            M81 = case (al_truthy(xa_air_r14du_m8_op_p(A0, M8M)) andalso al_truthy(xa_air_r14du_m8_op_p(A1, M8M))) of
                                true -> al_put(M8M, D, true);
                                false -> M8M
                            end,
                            Sub1 = case ((Op =:= "l.sub") andalso
                                (xa_air_v_op_tag(A0) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(A0), VlenM) andalso
                                (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A1))) andalso
                                (xa_air_v_op_arg1(A1) >= 0) andalso
                                (xa_air_v_op_arg1(A1) =< 1048576)) of
                                true -> al_put(SubM, D, al_cons(xa_air_v_op_arg1(A0), xa_air_v_op_arg1(A1)));
                                false -> SubM
                            end,
                            A81 = case (Op =:= "l.add") of
                                true ->
                                    case ((xa_air_v_op_tag(A0) =:= var) andalso
                                        maps:is_key(xa_air_v_op_arg1(A0), M8M) andalso
                                        (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A1))) andalso
                                        (xa_air_v_op_arg1(A1) >= 0) andalso
                                        (xa_air_v_op_arg1(A1) =< 8388608) andalso
                                        ((xa_air_v_op_arg1(A1) band 7) =:= 0)) of
                                        true -> al_put(Add8M, D, [xa_air_v_op_arg1(A0), (xa_air_v_op_arg1(A1) bsr 3)]);
                                        false -> case ((xa_air_v_op_tag(A1) =:= var) andalso
                                            maps:is_key(xa_air_v_op_arg1(A1), M8M) andalso
                                            (xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A0))) andalso
                                            (xa_air_v_op_arg1(A0) >= 0) andalso
                                            (xa_air_v_op_arg1(A0) =< 8388608) andalso
                                            ((xa_air_v_op_arg1(A0) band 7) =:= 0)) of
                                            true -> al_put(Add8M, D, [xa_air_v_op_arg1(A1), (xa_air_v_op_arg1(A0) bsr 3)]);
                                            false -> Add8M
                                        end
                                    end;
                                false -> Add8M
                            end,
                            Al1 = case (Op =:= "l.add") of
                                true ->
                                    case ((xa_air_v_op_tag(A0) =:= var) andalso
                                        maps:is_key(xa_air_v_op_arg1(A0), Sar3M) andalso
                                        al_truthy(xa_air_r14du_lim_ok_p(A1, VlenM))) of
                                        true -> al_put(AddlM, D, [xa_air_v_op_arg1(A0), A1]);
                                        false -> case ((xa_air_v_op_tag(A1) =:= var) andalso
                                            maps:is_key(xa_air_v_op_arg1(A1), Sar3M) andalso
                                            al_truthy(xa_air_r14du_lim_ok_p(A0, VlenM))) of
                                            true -> al_put(AddlM, D, [xa_air_v_op_arg1(A1), A0]);
                                            false -> AddlM
                                        end
                                    end;
                                false -> AddlM
                            end,
                            xa_air_r14du_scan_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                Vt,
                                M81,
                                VlenM,
                                UgeM,
                                Sub1,
                                Sar3M,
                                UltM,
                                A81,
                                Al1,
                                Ult2M
                            );
                            false -> case ((Op =:= "l.uge") andalso
                                (xa_list_len(As) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), VlenM) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                                (xa_air_v_op_arg1(al_nth(1, As)) >= 0) andalso
                                (xa_air_v_op_arg1(al_nth(1, As)) =< 1048576)) of
                                true -> xa_air_r14du_scan_iv(
                                    Iv,
                                    al_wrap((I + 1)),
                                    N,
                                    Vt,
                                    M8M,
                                    VlenM,
                                    al_put(UgeM, D, al_cons(xa_air_v_op_arg1(al_nth(0, As)), xa_air_v_op_arg1(al_nth(1, As)))),
                                    SubM,
                                    Sar3M,
                                    UltM,
                                    Add8M,
                                    AddlM,
                                    Ult2M
                                );
                                false -> case ((Op =:= "l.select") andalso
                                    (Dty =:= "i64") andalso
                                    (xa_list_len(As) =:= 3) andalso
                                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                    maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), UgeM) andalso
                                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                                    maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), SubM) andalso
                                    (maps:get(xa_air_v_op_arg1(al_nth(0, As)), UgeM, nil) =:= maps:get(xa_air_v_op_arg1(al_nth(1, As)), SubM, nil)) andalso
                                    (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                                    (xa_air_v_op_arg1(al_nth(2, As)) =:= 0)) of
                                    true -> xa_air_r14du_scan_iv(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        Vt,
                                        M8M,
                                        al_put(VlenM, D, true),
                                        UgeM,
                                        SubM,
                                        Sar3M,
                                        UltM,
                                        Add8M,
                                        AddlM,
                                        Ult2M
                                    );
                                    false -> case ((Op =:= "l.sar") andalso
                                        (Dty =:= "i64") andalso
                                        (xa_list_len(As) =:= 2) andalso
                                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                        maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), M8M) andalso
                                        (al_str(xa_air_v_op_type(al_nth(0, As), Vt)) =:= "i64") andalso
                                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                        (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                                        true -> xa_air_r14du_scan_iv(
                                            Iv,
                                            al_wrap((I + 1)),
                                            N,
                                            Vt,
                                            M8M,
                                            VlenM,
                                            UgeM,
                                            SubM,
                                            al_put(Sar3M, D, xa_air_v_op_arg1(al_nth(0, As))),
                                            UltM,
                                            Add8M,
                                            AddlM,
                                            Ult2M
                                        );
                                        false -> case ((Op =:= "l.ult") andalso
                                            (xa_list_len(As) =:= 2) andalso
                                            (xa_air_v_op_tag(al_nth(0, As)) =:= var)) of
                                            true -> A0nm = xa_air_v_op_arg1(al_nth(0, As)),
                                            O1 = al_nth(1, As),
                                            U1 = case (maps:is_key(A0nm, Sar3M) andalso al_truthy(xa_air_r14du_lim_ok_p(O1, VlenM))) of
                                                true -> al_put(UltM, D, [maps:get(A0nm, Sar3M, nil), A0nm, O1]);
                                                false -> UltM
                                            end,
                                            Al = maps:get(A0nm, AddlM, nil),
                                            U2 = case ((not (Al =:= nil orelse Al =:= [])) andalso (al_nth(1, Al) =:= O1)) of
                                                true -> al_put(Ult2M, D, Al);
                                                false -> Ult2M
                                            end,
                                            xa_air_r14du_scan_iv(
                                                Iv,
                                                al_wrap((I + 1)),
                                                N,
                                                Vt,
                                                M8M,
                                                VlenM,
                                                UgeM,
                                                SubM,
                                                Sar3M,
                                                U1,
                                                Add8M,
                                                AddlM,
                                                U2
                                            );
                                            false -> xa_air_r14du_scan_iv(
                                                Iv,
                                                al_wrap((I + 1)),
                                                N,
                                                Vt,
                                                M8M,
                                                VlenM,
                                                UgeM,
                                                SubM,
                                                Sar3M,
                                                UltM,
                                                Add8M,
                                                AddlM,
                                                Ult2M
                                            )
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
% -spec xa_air_r14du_scan_rpo(any(), list(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r14du_scan_rpo(Rpo, Blks, Vt, M8M, VlenM, UgeM, SubM, Sar3M, UltM, Add8M, AddlM, Ult2M) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [UltM, Add8M, Ult2M];
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, al_car(Rpo))),
            R = xa_air_r14du_scan_iv(
                Iv,
                0,
                al_len(Iv),
                Vt,
                M8M,
                VlenM,
                UgeM,
                SubM,
                Sar3M,
                UltM,
                Add8M,
                AddlM,
                Ult2M
            ),
            xa_air_r14du_scan_rpo(
                al_cdr(Rpo),
                Blks,
                Vt,
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R),
                al_nth(4, R),
                al_nth(5, R),
                al_nth(6, R),
                al_nth(7, R),
                al_nth(8, R)
            )
    end.

%% Verify 2-pred negative-wrap diamond `p -> b` + `p -> neg -> b` proving `-L <= s < L <= 2^56` at `b`!
% local
% -spec xa_air_r14du_neg_diamond_p(integer(), integer(), string(), any(), list(), any(), any(), any(), string(), any()) -> any().
xa_air_r14du_neg_diamond_p(P, B, Bnm, Rf, Blks, Bi, Pc, Ult2M, Snm, Nop) ->
    Nnm = al_str(xa_air_v_op_arg1(Rf)),
    Neg = maps:get(Nnm, Bi, nil),
    case ((Neg =:= nil orelse Neg =:= []) orelse
        (Neg =:= B) orelse
        (Neg =:= P) orelse
        (B =:= P) orelse
        (not (maps:get(Neg, Pc, nil) =:= 1)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blks, B)), "handler")) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blks, Neg)), "handler"))) of
        true -> nil;
        false ->
            Ntm = xa_air_blk_term(al_at(Blks, Neg)),
            case ((Ntm =:= nil orelse Ntm =:= []) orelse
                (not (al_str(xa_air_term_op(Ntm)) =:= "br")) orelse
                (not (xa_list_len(xa_air_term_args(Ntm)) =:= 3))) of
                true -> nil;
                false ->
                    Nas = xa_air_term_args(Ntm),
                    C2 = al_nth(0, Nas),
                    T2 = al_nth(1, Nas),
                    F2 = al_nth(2, Nas),
                    ((xa_air_v_op_tag(C2) =:= var) andalso
                        (xa_air_v_op_tag(T2) =:= 'blk-ref') andalso
                        (xa_air_v_op_tag(F2) =:= 'blk-ref') andalso
                        (al_str(xa_air_v_op_arg1(T2)) =:= Bnm) andalso
                        (not (al_str(xa_air_v_op_arg1(F2)) =:= Bnm)) andalso
                        (maps:get(xa_air_v_op_arg1(C2), Ult2M, nil) =:= [Snm, Nop]))
            end
    end.

% local
% -spec xa_air_r14du_add_dom(any(), string(), string(), any()) -> any().
xa_air_r14du_add_dom(Dm, Xnm, Snm, Add8M) ->
    D1 = al_put(Dm, Xnm, al_cons(Snm, 0)),
    Ent = maps:get(Xnm, Add8M, nil),
    case ((Ent =:= nil orelse Ent =:= []) orelse maps:is_key(al_nth(0, Ent), D1)) of
        true -> D1;
        false -> al_put(D1, al_nth(0, Ent), al_cons(Snm, al_nth(1, Ent)))
    end.

% local
% -spec xa_air_r14du_rw_iv(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r14du_rw_iv(Iv, I, N, Vt, NnM, BdM, Add8M, Frefs, Acc, Chg) ->
    case (I >= N) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Iv
end, Chg);
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Dty = case (D =:= nil orelse D =:= []) of
                true -> "";
                false -> al_str(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins))))
            end,
            Clean = ((not (D =:= nil orelse D =:= [])) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                (not maps:is_key(D, Frefs))),
            case (al_truthy(Clean) andalso
                (Op =:= "l.sar") andalso
                (Dty =:= "i64") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3) andalso
                al_truthy(begin
                    Ent = maps:get(xa_air_v_op_arg1(al_nth(0, As)), Add8M, nil),
                    ((not (Ent =:= nil orelse Ent =:= [])) andalso maps:is_key(al_nth(0, Ent), BdM))
                end)) of
                true -> Ent_1 = maps:get(xa_air_v_op_arg1(al_nth(0, As)), Add8M, nil),
                Pr = maps:get(al_nth(0, Ent_1), BdM, nil),
                S = al_car(Pr),
                Dk = al_wrap((al_nth(1, Ent_1) - al_cdr(Pr))),
                Ni = xa_air_mk_inst(
                    xa_air_inst_dsts(Ins),
                    "l.add",
                    [[var, S], ['imm-i', Dk]],
                    nil,
                    xa_air_inst_src(Ins),
                    nil
                ),
                xa_air_r14du_rw_iv(Iv, al_wrap((I + 1)), N, Vt, NnM, BdM, Add8M, Frefs, al_cons(Ni, Acc), true);
                false -> case (al_truthy(Clean) andalso
                    (Op =:= "l.ge") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                    (al_str(xa_air_v_op_type(al_nth(0, As), Vt)) =:= "i64") andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) =:= 0) andalso
                    al_truthy(begin
                        A = xa_air_v_op_arg1(al_nth(0, As)),
                        P0 = maps:get(A, NnM, nil),
                        Ent_2 = maps:get(A, Add8M, nil),
                        case ((not (P0 =:= nil orelse P0 =:= [])) andalso (al_cdr(P0) =:= 0)) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case (not (Ent_2 =:= nil orelse Ent_2 =:= [])) of
                                    true ->
                                        begin
                                            Px = maps:get(al_nth(0, Ent_2), NnM, nil),
                                            ((not (Px =:= nil orelse Px =:= [])) andalso (al_nth(1, Ent_2) >= al_cdr(Px)))
                                        end;
                                    false -> nil
                                end
                        end
                    end)) of
                    true -> Ni_1 = xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        "l.eq",
                        [['imm-i', 0], ['imm-i', 0]],
                        nil,
                        xa_air_inst_src(Ins),
                        nil
                    ),
                    xa_air_r14du_rw_iv(Iv, al_wrap((I + 1)), N, Vt, NnM, BdM, Add8M, Frefs, al_cons(Ni_1, Acc), true);
                    false -> xa_air_r14du_rw_iv(Iv, al_wrap((I + 1)), N, Vt, NnM, BdM, Add8M, Frefs, al_cons(Ins, Acc), Chg)
                end
            end
    end.

% local
% -spec xa_air_r14du_walk_rpo(any(), list(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r14du_walk_rpo(Rpo, Blks, Bi, Idom, Pc, Vt, UltM, Ult2M, Add8M, Frefs, NnMs, BdMs, Edits, Chg) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> al_cons(Edits, Chg);
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blks, B),
            Bnm = al_str(xa_air_blk_name(Blk)),
            P = case (B =:= 0) of
                true -> -1;
                false -> xa_air_r13_idom_get(Idom, B)
            end,
            Nn0 = case ((B =:= 0) orelse (P =:= nil orelse P =:= []) orelse (P < 0)) of
                true -> #{};
                false ->
                    M = maps:get(P, NnMs, nil),
                    case (M =:= nil orelse M =:= []) of
                        true -> #{};
                        false -> M
                    end
            end,
            Bd0 = case ((B =:= 0) orelse (P =:= nil orelse P =:= []) orelse (P < 0)) of
                true -> #{};
                false ->
                    M_1 = maps:get(P, BdMs, nil),
                    case (M_1 =:= nil orelse M_1 =:= []) of
                        true -> #{};
                        false -> M_1
                    end
            end,
            Pbv = maps:get(B, Pc, nil),
            Ptm = case ((B > 0) andalso
                (not (P =:= nil orelse P =:= [])) andalso
                (P >= 0) andalso
                ((Pbv =:= 1) orelse (Pbv =:= 2))) of
                true -> xa_air_blk_term(al_at(Blks, P));
                false -> nil
            end,
            Hit = case ((not (Ptm =:= nil orelse Ptm =:= [])) andalso
                (al_str(xa_air_term_op(Ptm)) =:= "br") andalso
                (xa_list_len(xa_air_term_args(Ptm)) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, xa_air_term_args(Ptm))) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, xa_air_term_args(Ptm))) =:= 'blk-ref') andalso
                (xa_air_v_op_tag(al_nth(2, xa_air_term_args(Ptm))) =:= 'blk-ref') andalso
                (al_str(xa_air_v_op_arg1(al_nth(1, xa_air_term_args(Ptm)))) =:= Bnm) andalso
                (not (al_str(xa_air_v_op_arg1(al_nth(2, xa_air_term_args(Ptm)))) =:= Bnm))) of
                true -> maps:get(xa_air_v_op_arg1(al_nth(0, xa_air_term_args(Ptm))), UltM, nil);
                false -> nil
            end,
            Nn1 = case ((not (Hit =:= nil orelse Hit =:= [])) andalso
                (Pbv =:= 1) andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")))) of
                true -> xa_air_r14du_add_dom(Nn0, al_nth(0, Hit), al_nth(1, Hit), Add8M);
                false -> Nn0
            end,
            Bd1 = case ((not (Hit =:= nil orelse Hit =:= [])) andalso
                (Pbv =:= 1) andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")))) of
                true -> xa_air_r14du_add_dom(Bd0, al_nth(0, Hit), al_nth(1, Hit), Add8M);
                false -> case ((not (Hit =:= nil orelse Hit =:= [])) andalso
                    (Pbv =:= 2) andalso
                    al_truthy(xa_air_r14du_neg_diamond_p(
                        P,
                        B,
                        Bnm,
                        al_nth(2, xa_air_term_args(Ptm)),
                        Blks,
                        Bi,
                        Pc,
                        Ult2M,
                        al_nth(1, Hit),
                        al_nth(2, Hit)
                    ))) of
                    true -> xa_air_r14du_add_dom(Bd0, al_nth(0, Hit), al_nth(1, Hit), Add8M);
                    false -> Bd0
                end
            end,
            Iv = xa_air_blk_insts(Blk),
            Rr = case ((al_len(Nn1) =:= 0) andalso (al_len(Bd1) =:= 0)) of
                true -> [Iv];
                false -> xa_air_r14du_rw_iv(Iv, 0, al_len(Iv), Vt, Nn1, Bd1, Add8M, Frefs, nil, nil)
            end,
            Ed1 = case al_truthy(al_cdr(Rr)) of
                true ->
                    al_put(Edits, B, xa_air_mk_blk(
    B,
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    al_car(Rr),
    xa_air_blk_term(Blk),
    xa_air_blk_attrs(Blk)
));
                false -> Edits
            end,
            xa_air_r14du_walk_rpo(
                al_cdr(Rpo),
                Blks,
                Bi,
                Idom,
                Pc,
                Vt,
                UltM,
                Ult2M,
                Add8M,
                Frefs,
                al_put(NnMs, B, Nn1),
                al_put(BdMs, B, Bd1),
                Ed1,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(Rr) end
            )
    end.

xa_air_opt_r14_dom_untag_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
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
                            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                            case (al_len(It) > 0) of
                                true -> Fn;
                                false ->
                                    Vl0 = xa_air_r13nn_vlen_blks(Blks, 0, Nb, Vt, #{}),
                                    Sc = xa_air_r14du_scan_rpo(Rpo, Blks, Vt, #{}, Vl0, #{}, #{}, #{}, #{}, #{}, #{}, #{}),
                                    UltM = al_nth(0, Sc),
                                    Add8M = al_nth(1, Sc),
                                    Ult2M = al_nth(2, Sc),
                                    case (al_len(UltM) =:= 0) of
                                        true -> Fn;
                                        false ->
                                            Pc = xa_air_opt_l_dp_pred_counts(Blks, 0, Nb, Bi, #{}),
                                            Frefs = xa_air_uiv_fact_refs(Fn, Blks, 0, Nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(Fn), #{})),
                                            Wr = xa_air_r14du_walk_rpo(Rpo, Blks, Bi, Idom, Pc, Vt, UltM, Ult2M, Add8M, Frefs, #{}, #{}, #{}, nil),
                                            case (not al_truthy(al_cdr(Wr))) of
                                                true -> Fn;
                                                false -> xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, xa_air_r2_apply_edits(Blks, 0, Nb, al_car(Wr), nil))))
                                            end
                                    end
                            end
                    end
            end
    end.

%% Direct AIR-L text harness for R14-2 soundness unit tests.
% -spec xa_air_opt_r14_dom_untag_text(string()) -> any().
xa_air_opt_r14_dom_untag_text(Src) ->
    Pr = xa_air_parse_str(Src),
    case al_null(al_car(Pr)) of
        true -> error(al_cdr(Pr));
        false ->
            M = al_cdr(Pr),
            F = al_car(xa_air_mod_funcs(M)),
            F1 = xa_air_opt_r14_dom_untag_fn(F),
            xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(M), xa_air_mod_data(M), [F1], xa_air_mod_attrs(M)))
    end.

%% Direct AIR-L text harness for R13-1/R15-A scale-guard soundness unit tests.
% -spec xa_air_opt_r13_scale_guard_text(string()) -> any().
xa_air_opt_r13_scale_guard_text(Src) ->
    Pr = xa_air_parse_str(Src),
    case al_null(al_car(Pr)) of
        true -> error(al_cdr(Pr));
        false ->
            M = al_cdr(Pr),
            F = al_car(xa_air_mod_funcs(M)),
            F1 = xa_air_opt_r13_scale_guard_fn(F),
            xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(M), xa_air_mod_data(M), [F1], xa_air_mod_attrs(M)))
    end.

xa_air_opt_r6_post_fn(Fn) ->
    At = xa_air_fn_attrs(Fn),
    WasmP = xa_air_v_has_attr_p(At, "tgt-wasm"),
    A64P = xa_air_v_has_attr_p(At, "tgt-a64"),
    Fdu0 = xa_air_opt_r14_dom_untag_fn(Fn),
    Fdu = case (Fdu0 =:= Fn) of
        true -> Fn;
        false ->
            U = xa_air_opt_r5_untag_affine_fn(Fdu0),
            xa_air_opt_l_cfg_dce(xa_air_opt_r3_win_guard_fn(xa_air_opt_r4_i32_sar3_fn(xa_air_r2j_loop(U, 16))))
    end,
    F0 = xa_air_opt_r11_untag_cmp_fn(xa_air_opt_r12_unbox_nil_mparam_fn(xa_air_opt_r12_unbox_fix_sel_fn(Fdu))),
    F2 = xa_air_opt_r9_untag_mparam_fn(xa_air_opt_r10_unbox_fix_mparam_fn(F0)),
    F3 = case al_truthy(WasmP) of
        true -> F2;
        false -> xa_air_opt_r9_tail_dup_fn(F2)
    end,
    F3b = case (al_truthy(WasmP) orelse al_truthy(A64P)) of
        true -> F3;
        false -> xa_air_opt_r11_i32_sext_shl_fn(F3)
    end,
    case (al_truthy(WasmP) orelse al_truthy(A64P)) of
        true -> F3b;
        false -> xa_air_opt_r9_loadx_fast_fn(F3b)
    end.

%% Portable native-ISA edge-ALU sinking (`r10-sink-edge-alu`, x86-64 & AArch64; skipped on Wasm32).
% local
xa_air_opt_r10_post_mod_one(Fn) ->
    WasmP = xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "tgt-wasm"),
    F0 = xa_air_opt_r10_thread_hot_ult_fn(Fn),
    F1 = case al_truthy(WasmP) of
        true -> F0;
        false -> xa_air_opt_r10_sink_edge_alu_fn(F0)
    end,
    F2 = xa_air_opt_r13_scale_guard_fn(xa_air_opt_r11_untag_cmp_fn(F1)),
    xa_air_opt_r17_post_mod_fn(xa_air_opt_r13_nonneg_ne_neg_fn(F2)).

xa_air_opt_r10_post_mod_fns(Fns, Acc) ->
    case ((Acc =:= nil orelse Acc =:= []) andalso (xa_list_len(Fns) >= 8)) of
        true -> xa_be_x64_vec_to_list(pmap_vec(fun xa_air_opt_r10_post_mod_one/1, xa_air_list_to_vec(Fns)));
        false ->
            case (Fns =:= nil orelse Fns =:= []) of
                true -> lists:reverse(Acc);
                false -> xa_air_opt_r10_post_mod_fns(al_cdr(Fns), al_cons(xa_air_opt_r10_post_mod_one(al_car(Fns)), Acc))
            end
    end.

%% Post-`r4-unbox-fix-param` cleanup: re-run `untag-affine` + `i32-sar3` + `win-guard` on unboxed functions!
xa_air_opt_r6_post_r4uf_fn(Fn) ->
    U = xa_air_opt_r5_untag_affine_fn(Fn),
    case (U =:= Fn) of
        true -> Fn;
        false -> xa_air_opt_l_cfg_dce(xa_air_opt_r3_win_guard_fn(xa_air_opt_r4_i32_sar3_fn(xa_air_r2j_loop(U, 16))))
    end.

%% Apply `xa-air-opt-r6-post-fn` to each function in `fns` (used by `xa-air-opt-r6-post-air-str`).
% local
xa_air_opt_r6_post_fns(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_r6_post_fns(al_cdr(Fns), al_cons(xa_air_opt_r6_post_fn(al_car(Fns)), Acc))
    end.

%% Parse an AIR-L module string, run `xa-air-opt-r6-post-fn` on every function, and return the printed AIR-L text.
xa_air_opt_r6_post_air_str(Src) ->
    Pr = xa_air_parse_str(Src),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> ("ERR:" ++ al_str(al_cdr(Pr)));
        false ->
            M = al_cdr(Pr),
            Fns1 = xa_air_opt_r6_post_fns(xa_air_mod_funcs(M), nil),
            xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(M), xa_air_mod_data(M), Fns1, xa_air_mod_attrs(M)))
    end.

%% Parse an AIR-L module string, run `xa-air-opt-r10-post-mod-fns` on its functions, and return the printed AIR-L text.
xa_air_opt_r10_post_air_str(Src) ->
    Pr = xa_air_parse_str(Src),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> ("ERR:" ++ al_str(al_cdr(Pr)));
        false ->
            M = al_cdr(Pr),
            Fns1 = xa_air_opt_r10_post_mod_fns(xa_air_mod_funcs(M), nil),
            xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(M), xa_air_mod_data(M), Fns1, xa_air_mod_attrs(M)))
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

