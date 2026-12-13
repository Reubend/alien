% [Alien pure view (erlang) | 222 fns, 0 structs | 0 effectful]
% effects: pmap=3
-module(alien_mod).
-export([xa_air_opt_r4_sink_b0_cmp_fn/1, xa_air_opt_r4_spec_rec_d2_fns/1, xa_air_opt_r4_simp_select_store_fn/1, xa_air_opt_r4_promote_loop_slot_fn/1, xa_air_opt_r4_push_jparam_fn/1, xa_air_opt_r4_rec_mv_leaf_fn/1, xa_air_opt_r4_i32_sar3_fn/1, xa_air_opt_r4_sroa_cons_fn/1, xa_air_opt_r4_split_enum_fn/1, xa_air_opt_r4_ptw_dead_ret_fns/1, xa_air_opt_r4_post_fn/1, xa_air_opt_r4_unbox_fix_param_fns/1, xa_air_opt_r4_post_mod/1, xa_air_opt_loop_lsr_cold_dom_p/5, xa_air_opt_loop_lsr_csp_scan/6, xa_air_opt_loop_lsr_inst_clob_mask/2, xa_air_opt_loop_lsr_clob/9, xa_air_opt_loop_lsr_hdr_gp/2, xa_air_opt_loop_lsr_canon_var/3, xa_air_opt_loop_lsr_remat_p/1, xa_air_opt_loop_lsr_inv_gp/2, xa_air_opt_ptw_order_dump/1]).

% local
% -spec xa_air_r4_no_reg_p(list(), integer(), integer()) -> any().
xa_air_r4_no_reg_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blocks, B),
            At = xa_air_blk_attrs(Blk),
            Iv = xa_air_blk_insts(Blk),
            case (al_truthy(xa_air_v_has_attr_p(At, "handler")) orelse
                (not al_truthy(xa_air_r2rl_no_reg_p(Iv, 0, al_len(Iv))))) of
                true -> nil;
                false -> xa_air_r4_no_reg_p(Blocks, al_wrap((B + 1)), Nb)
            end
    end.

% local
xa_air_r4_collect_vars_wl(Ops, Wl, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> case (Wl =:= nil orelse Wl =:= []) of
            true -> Acc;
            false -> xa_air_r4_collect_vars_wl(al_car(Wl), al_cdr(Wl), Acc)
        end;
        false -> A = al_car(Ops),
        Tg = xa_air_v_op_tag(A),
        case (Tg =:= var) of
            true -> xa_air_r4_collect_vars_wl(al_cdr(Ops), Wl, al_put(Acc, xa_air_v_op_arg1(A), true));
            false -> case (Tg =:= 'blk-ref') of
                true -> xa_air_r4_collect_vars_wl(xa_air_v_op_arg2(A), al_cons(al_cdr(Ops), Wl), Acc);
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_r4_collect_vars_wl([al_nth(2, A)], al_cons(al_cdr(Ops), Wl), Acc);
                    false -> xa_air_r4_collect_vars_wl(al_cdr(Ops), Wl, Acc)
                end
            end
        end
    end.

% local
xa_air_r4_collect_vars_ops(Ops, Acc) ->
    xa_air_r4_collect_vars_wl(Ops, nil, Acc).

% local
xa_air_r4_inst_vars(Ins, Acc) ->
    xa_air_r4_collect_vars_ops(xa_air_inst_args(Ins), Acc).

% local
xa_air_r4_one_dst(Ins) ->
    Ds = xa_air_inst_dsts(Ins),
    case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
        true -> xa_air_v_dst_name(al_car(Ds));
        false -> nil
    end.

%% Return `(cons has-i32vec len-or--1)` from parameter `p`'s facts (fail-closed if no `(kind i32-vec)`).
% local
xa_air_r4_param_i32vec_info(Ps, Vnm) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(nil, -1);
        false -> case (xa_air_v_param_name(al_car(Ps)) =:= Vnm) of
            true -> case (xa_list_len(al_car(Ps)) < 3) of
                true -> al_cons(nil, -1);
                false -> xa_air_r4_pvec_facts(al_nth(2, al_car(Ps)), nil, -1)
            end;
            false -> xa_air_r4_param_i32vec_info(al_cdr(Ps), Vnm)
        end
    end.

% local
% -spec xa_air_r4_pvec_facts(any(), any(), integer()) -> any().
xa_air_r4_pvec_facts(Fs, IsIv, Lv) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> al_cons(IsIv, Lv);
        false -> case (al_pairp(al_car(Fs)) andalso
            (al_str(al_car(al_car(Fs))) =:= "kind") andalso
            (xa_list_len(al_car(Fs)) =:= 2) andalso
            (al_str(al_nth(1, al_car(Fs))) =:= "i32-vec")) of
            true -> xa_air_r4_pvec_facts(al_cdr(Fs), true, Lv);
            false -> case (al_pairp(al_car(Fs)) andalso
                (al_str(al_car(al_car(Fs))) =:= "len-is") andalso
                (xa_list_len(al_car(Fs)) =:= 2) andalso
                al_truthy(xa_air_s3_fixnum_p(al_nth(1, al_car(Fs)))) andalso
                (al_nth(1, al_car(Fs)) >= 0) andalso
                (al_nth(1, al_car(Fs)) =< 1048576)) of
                true -> xa_air_r4_pvec_facts(al_cdr(Fs), IsIv, al_nth(1, al_car(Fs)));
                false -> xa_air_r4_pvec_facts(al_cdr(Fs), IsIv, Lv)
            end
        end
    end.

%% True when `base` is an entry parameter with `((len-is L) (kind i32-vec))` and `[off, off+4)` lies strictly in bounds.
% local
% -spec xa_air_r4_i32vec_inbounds_p(any(), any(), integer()) -> any().
xa_air_r4_i32vec_inbounds_p(Fn, Base, Off) ->
    Inf = xa_air_r4_param_i32vec_info(xa_air_fn_params(Fn), Base),
    case al_truthy(al_car(Inf)) of
        true ->
            ((al_cdr(Inf) > 0) andalso
                (Off >= 11) andalso
                (Off =< 1048576) andalso
                (al_wrap((Off + 4)) =< al_wrap((11 + al_wrap((4 * al_cdr(Inf)))))));
        false -> nil
    end.

%% True when `ins` is a provably non-trapping, non-volatile `(l.load (type i32) base (i off))` on an in-bounds `i32-vec` param.
% local
xa_air_r4sb0_safe_load_p(Fn, Ins) ->
    As = xa_air_inst_args(Ins),
    case (al_str(xa_air_inst_op(Ins)) =:= "l.load") of
        true ->
            case al_null(xa_air_inst_attrs(Ins)) of
                true ->
                    case al_null(xa_air_inst_facts(Ins)) of
                        true ->
                            case (xa_list_len(As) =:= 3) of
                                true ->
                                    case (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') of
                                        true ->
                                            case (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") of
                                                true ->
                                                    case (xa_air_v_op_tag(al_nth(1, As)) =:= var) of
                                                        true ->
                                                            case (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') of
                                                                true ->
                                                                    case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(2, As)))) of
                                                                        true ->
                                                                            xa_air_r4_i32vec_inbounds_p(Fn, xa_air_v_op_arg1(al_nth(1, As)), xa_air_v_op_arg1(al_nth(2, As)));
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
% -spec xa_air_r4sb0_pure_op_p(string()) -> any().
xa_air_r4sb0_pure_op_p(Op) ->
    ((Op =:= "l.sext") orelse
        (Op =:= "l.zext") orelse
        (Op =:= "l.trunc") orelse
        (Op =:= "l.eq") orelse
        (Op =:= "l.ne") orelse
        (Op =:= "l.lt") orelse
        (Op =:= "l.le") orelse
        (Op =:= "l.gt") orelse
        (Op =:= "l.ge")).

% local
% -spec xa_air_r4sb0_nontrap_alu_p(string()) -> any().
xa_air_r4sb0_nontrap_alu_p(Op) ->
    ((Op =:= "l.sar") orelse
        (Op =:= "l.shl") orelse
        (Op =:= "l.shr") orelse
        (Op =:= "l.add") orelse
        (Op =:= "l.sub") orelse
        (Op =:= "l.and") orelse
        (Op =:= "l.or") orelse
        (Op =:= "l.xor") orelse
        (Op =:= "l.sext") orelse
        (Op =:= "l.zext") orelse
        (Op =:= "l.trunc")).

% local
% -spec xa_air_r4sb0_split_insts(any(), list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r4sb0_split_insts(Fn, Iv, I, N, KeepVars, KeepAcc, SinkAcc) ->
    case (I >= N) of
        true -> [true, lists:reverse(KeepAcc), lists:reverse(SinkAcc)];
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            Op = al_str(xa_air_inst_op(Ins)),
            case al_truthy(xa_air_r4sd_store_p(Ins)) of
                true -> [nil, nil, nil];
                false -> case ((not (D =:= nil orelse D =:= [])) andalso maps:is_key(D, KeepVars)) of
                    true -> xa_air_r4sb0_split_insts(Fn, Iv, al_wrap((I + 1)), N, KeepVars, al_cons(Ins, KeepAcc), SinkAcc);
                    false -> case ((not (D =:= nil orelse D =:= [])) andalso
                        al_null(xa_air_inst_facts(Ins)) andalso
                        al_null(xa_air_inst_attrs(Ins)) andalso
                        (al_truthy(xa_air_r4sb0_pure_op_p(Op)) orelse al_truthy(xa_air_r4sb0_safe_load_p(Fn, Ins)))) of
                        true -> xa_air_r4sb0_split_insts(Fn, Iv, al_wrap((I + 1)), N, KeepVars, KeepAcc, al_cons(Ins, SinkAcc));
                        false -> [nil, nil, nil]
                    end
                end
            end
    end.

%% Backward closure of `need` inside `iv[0 .. n - 1]`.
% local
% -spec xa_air_r4sb0_keep_set(list(), integer(), any()) -> any().
xa_air_r4sb0_keep_set(Iv, I, Need) ->
    case (I < 0) of
        true -> Need;
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso maps:is_key(D, Need)) of
                true -> xa_air_r4sb0_keep_set(Iv, al_wrap((I - 1)), xa_air_r4_inst_vars(Ins, Need));
                false -> xa_air_r4sb0_keep_set(Iv, al_wrap((I - 1)), Need)
            end
    end.

% local
xa_air_r4sb0_has_b1_p(Is) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case (al_str(xa_air_v_dst_type(al_car(xa_air_inst_dsts(al_car(Is))))) =:= "b1") of
            true -> true;
            false -> xa_air_r4sb0_has_b1_p(al_cdr(Is))
        end
    end.

%% Append only across strictly non-trapping ALU/cast instructions that do not reference `dset` (preserves trap order!).
% local
% -spec xa_air_r4sb0_can_append_p(list(), integer(), integer(), any()) -> any().
xa_air_r4sb0_can_append_p(Iv, I, N, Dset) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Iv, I),
            case ((not al_truthy(xa_air_r4sb0_nontrap_alu_p(al_str(xa_air_inst_op(Ins))))) orelse
                al_truthy(xa_air_r4jt_overlap_p(maps:keys(Dset), xa_air_r4_inst_vars(Ins, #{})))) of
                true -> nil;
                false -> xa_air_r4sb0_can_append_p(Iv, al_wrap((I + 1)), N, Dset)
            end
    end.

% local
xa_air_r4sb0_dsts_map(Is, M) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> M;
        false ->
            D = xa_air_r4_one_dst(al_car(Is)),
            xa_air_r4sb0_dsts_map(
                al_cdr(Is),
                case (D =:= nil orelse D =:= []) of
                    true -> M;
                    false -> al_put(M, D, true)
                end
            )
    end.

% local
xa_air_r4sb0_clone_insts(Is, Dren, Vren, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Is),
            D = xa_air_r4_one_dst(Ins),
            Dty = xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins))),
            Nd = maps:get(D, Dren, nil),
            Nargs = xa_air_opt_subst_ops(xa_air_inst_args(Ins), Vren, nil),
            xa_air_r4sb0_clone_insts(
                al_cdr(Is),
                Dren,
                Vren,
                al_cons(xa_air_mk_inst(
                    [[Nd, Dty]],
                    xa_air_inst_op(Ins),
                    Nargs,
                    nil,
                    xa_air_inst_src(Ins),
                    xa_air_inst_attrs(Ins)
                ), Acc)
            )
    end.

% local
xa_air_r4sb0_mk_vren(Ks, Sfx, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false -> xa_air_r4sb0_mk_vren(al_cdr(Ks), Sfx, al_put(M, al_car(Ks), [var, (al_car(Ks) ++ Sfx)]))
    end.

% local
xa_air_r4sb0_mk_dren(Ks, Sfx, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false -> xa_air_r4sb0_mk_dren(al_cdr(Ks), Sfx, al_put(M, al_car(Ks), (al_car(Ks) ++ Sfx)))
    end.

% local
% -spec xa_air_r4sb0_reach(any(), list(), any(), any()) -> any().
xa_air_r4sb0_reach(Wl, Blocks, Bi, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Seen;
        false ->
            B = al_car(Wl),
            case maps:is_key(B, Seen) of
                true -> xa_air_r4sb0_reach(al_cdr(Wl), Blocks, Bi, Seen);
                false ->
                    Tm = xa_air_blk_term(al_at(Blocks, B)),
                    Tgs = case (Tm =:= nil orelse Tm =:= []) of
                        true -> nil;
                        false -> xa_air_r2eq_targs(xa_air_term_args(Tm), Bi, nil)
                    end,
                    xa_air_r4sb0_reach(xa_rev_prepend(Tgs, al_cdr(Wl)), Blocks, Bi, al_put(Seen, B, true))
            end
    end.

% local
xa_air_r4sb0_disj_p(Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Ks), M) of
            true -> nil;
            false -> xa_air_r4sb0_disj_p(al_cdr(Ks), M)
        end
    end.

% local
% -spec xa_air_r4sb0_sub_subset(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r4sb0_sub_subset(Blocks, B, Nb, Tset, SubM, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            case (not maps:is_key(B, Tset)) of
                true -> xa_air_r4sb0_sub_subset(Blocks, al_wrap((B + 1)), Nb, Tset, SubM, al_cons(al_at(Blocks, B), Acc));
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
                    xa_air_r4sb0_sub_subset(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Tset,
                        SubM,
                        al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), xa_air_blk_params(Blk), Iv1, Tm1, xa_air_blk_attrs(Blk)), Acc)
                    )
            end
    end.

xa_air_opt_r4_sink_b0_cmp_fn(Fn) ->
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
                    Pri = xa_air_opt_blks_pri(Blks, Bi),
                    PredsM = al_nth(0, Pri),
                    Rpo = al_nth(1, Pri),
                    case (not (xa_list_len(Rpo) =:= Nb)) of
                        true -> Fn;
                        false ->
                            B0 = al_at(Blks, 0),
                            Iv0 = xa_air_blk_insts(B0),
                            N0 = al_len(Iv0),
                            Tm0 = xa_air_blk_term(B0),
                            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                            case ((N0 < 4) orelse
                                (N0 > 8) orelse
                                (Tm0 =:= nil orelse Tm0 =:= []) orelse
                                (not (al_str(xa_air_term_op(Tm0)) =:= "br")) orelse
                                (not al_null(xa_air_term_attrs(Tm0))) orelse
                                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(B0), "loop-header"))) of
                                true -> Fn;
                                false ->
                                    Tas = xa_air_term_args(Tm0),
                                    case (not ((xa_list_len(Tas) >= 3) andalso
                                        (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                                        (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                                        al_null(xa_air_v_op_arg2(al_nth(1, Tas))) andalso
                                        (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref') andalso
                                        al_null(xa_air_v_op_arg2(al_nth(2, Tas))))) of
                                        true -> Fn;
                                        false ->
                                            Tid = maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil),
                                            Fid = maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil),
                                            KeepVs = xa_air_r4sb0_keep_set(Iv0, al_wrap((N0 - 1)), al_put(#{}, xa_air_v_op_arg1(al_nth(0, Tas)), true)),
                                            Sp = xa_air_r4sb0_split_insts(Fn, Iv0, 0, N0, KeepVs, nil, nil),
                                            SinkIs = al_nth(2, Sp),
                                            case ((not al_truthy(al_nth(0, Sp))) orelse
                                                (SinkIs =:= nil orelse SinkIs =:= []) orelse
                                                (not al_truthy(xa_air_r4sb0_has_b1_p(SinkIs))) orelse
                                                (Tid =:= nil orelse Tid =:= []) orelse
                                                (Fid =:= nil orelse Fid =:= []) orelse
                                                (Tid =:= Fid) orelse
                                                (not (xa_list_len(maps:get(Tid, PredsM, nil)) =:= 1)) orelse
                                                (not (xa_list_len(maps:get(Fid, PredsM, nil)) =:= 1)) orelse
                                                al_pairp(xa_air_blk_params(al_at(Blks, Tid))) orelse
                                                al_pairp(xa_air_blk_params(al_at(Blks, Fid))) orelse
                                                maps:is_key(al_str(xa_air_blk_name(al_at(Blks, Tid))), It) orelse
                                                maps:is_key(al_str(xa_air_blk_name(al_at(Blks, Fid))), It)) of
                                                true -> Fn;
                                                false ->
                                                    Tset = xa_air_r4sb0_reach([Tid], Blks, Bi, #{}),
                                                    Fset = xa_air_r4sb0_reach([Fid], Blks, Bi, #{}),
                                                    Dset = xa_air_r4sb0_dsts_map(SinkIs, #{}),
                                                    case (maps:is_key(0, Tset) orelse
                                                        maps:is_key(0, Fset) orelse
                                                        (not al_truthy(xa_air_r4sb0_disj_p(maps:keys(Tset), Fset))) orelse
                                                        (not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, Dset)))) of
                                                        true -> Fn;
                                                        false ->
                                                            Dks = maps:keys(Dset),
                                                            Sfx = xa_air_r2_pick_sfx("_r4sk", Dks, nil, Vt, Bi, 0),
                                                            Vren = xa_air_r4sb0_mk_vren(Dks, Sfx, #{}),
                                                            Dren = xa_air_r4sb0_mk_dren(Dks, Sfx, #{}),
                                                            ClSink = xa_air_r4sb0_clone_insts(SinkIs, Dren, Vren, nil),
                                                            Nb0 = xa_air_mk_blk(
                                                                0,
                                                                xa_air_blk_name(B0),
                                                                xa_air_blk_params(B0),
                                                                xa_air_list_to_vec(al_nth(1, Sp)),
                                                                Tm0,
                                                                xa_air_blk_attrs(B0)
                                                            ),
                                                            Tblk = al_at(Blks, Tid),
                                                            Tiv = xa_air_blk_insts(Tblk),
                                                            Ntblk = xa_air_mk_blk(
                                                                Tid,
                                                                xa_air_blk_name(Tblk),
                                                                nil,
                                                                xa_air_list_to_vec(xa_append_fast(ClSink, lists:reverse(xa_air_opt_gvn_prefix(Tiv, 0, al_len(Tiv), nil)))),
                                                                xa_air_blk_term(Tblk),
                                                                xa_air_blk_attrs(Tblk)
                                                            ),
                                                            Fblk = al_at(Blks, Fid),
                                                            Fiv = xa_air_blk_insts(Fblk),
                                                            FivL = lists:reverse(xa_air_opt_gvn_prefix(Fiv, 0, al_len(Fiv), nil)),
                                                            AppF = xa_air_r4sb0_can_append_p(Fiv, 0, al_len(Fiv), Dset),
                                                            Nfblk = xa_air_mk_blk(
                                                                Fid,
                                                                xa_air_blk_name(Fblk),
                                                                nil,
                                                                xa_air_list_to_vec(
                                                                    case al_truthy(AppF) of
                                                                        true -> xa_append_fast(FivL, SinkIs);
                                                                        false -> xa_append_fast(SinkIs, FivL)
                                                                    end
                                                                ),
                                                                xa_air_blk_term(Fblk),
                                                                xa_air_blk_attrs(Fblk)
                                                            ),
                                                            B1 = xa_air_r2_apply_edits(Blks, 0, Nb, al_put(al_put(al_put(#{}, 0, Nb0), Tid, Ntblk), Fid, Nfblk), nil),
                                                            B2 = xa_air_r4sb0_sub_subset(B1, 0, Nb, Tset, Vren, nil),
                                                            xa_air_opt_rebuild_fn(Fn, B2)
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

% local
% -spec xa_air_r4d2_drop_nth(any(), integer(), integer(), any()) -> any().
xa_air_r4d2_drop_nth(Xs, K, I, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (I =:= K) of
            true -> xa_air_r4d2_drop_nth(al_cdr(Xs), K, al_wrap((I + 1)), Acc);
            false -> xa_air_r4d2_drop_nth(al_cdr(Xs), K, al_wrap((I + 1)), al_cons(al_car(Xs), Acc))
        end
    end.

% local
% -spec xa_air_r4d2_find_sub_k(list(), integer(), integer(), any()) -> any().
xa_air_r4d2_find_sub_k(Iv, I, N, L0Nm) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            As = xa_air_inst_args(Ins),
            case ((not (D =:= nil orelse D =:= [])) andalso
                (al_str(xa_air_inst_op(Ins)) =:= "l.sub") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, As)) =:= L0Nm) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) > 0)) of
                true -> al_cons(D, xa_air_v_op_arg1(al_nth(1, As)));
                false -> xa_air_r4d2_find_sub_k(Iv, al_wrap((I + 1)), N, L0Nm)
            end
    end.

%% Find single backedge block jumping to `hnm` passing `(l.fix.word (l.sub l0-nm step))` at `pidx`.
% local
% -spec xa_air_r4d2_find_backedge(list(), integer(), integer(), any(), integer(), any(), integer(), any()) -> any().
xa_air_r4d2_find_backedge(Blocks, B, Nb, Hnm, Pidx, L0Nm, Step, Found) ->
    case (B >= Nb) of
        true -> Found;
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "jump")) of
                true ->
                    Bref = al_car(xa_air_term_args(Tm)),
                    case (not (al_str(xa_air_v_op_arg1(Bref)) =:= Hnm)) of
                        true -> xa_air_r4d2_find_backedge(Blocks, al_wrap((B + 1)), Nb, Hnm, Pidx, L0Nm, Step, Found);
                        false ->
                            case (not (Found =:= nil orelse Found =:= [])) of
                                true -> multi;
                                false ->
                                    Bargs = xa_air_v_op_arg2(Bref),
                                    Iv = xa_air_blk_insts(Blk),
                                    Ak = case (Pidx < xa_list_len(Bargs)) of
                                        true -> al_nth(Pidx, Bargs);
                                        false -> nil
                                    end,
                                    Ok = case (not (Ak =:= nil orelse Ak =:= [])) of
                                        true ->
                                            case (xa_air_v_op_tag(Ak) =:= var) of
                                                true ->
                                                    xa_air_r4d2_is_fix_sub_p(Iv, xa_air_v_op_arg1(Ak), L0Nm, Step);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end,
                                    case al_truthy(Ok) of
                                        true -> xa_air_r4d2_find_backedge(Blocks, al_wrap((B + 1)), Nb, Hnm, Pidx, L0Nm, Step, al_cons(B, Bargs));
                                        false -> multi
                                    end
                            end
                    end;
                false -> xa_air_r4d2_find_backedge(Blocks, al_wrap((B + 1)), Nb, Hnm, Pidx, L0Nm, Step, Found)
            end
    end.

% local
% -spec xa_air_r4d2_is_fix_sub_p(list(), any(), any(), integer()) -> any().
xa_air_r4d2_is_fix_sub_p(Iv, Vnm, L0Nm, Step) ->
    DefM = xa_air_r4d2_iv_defs(Iv, 0, al_len(Iv), #{}),
    Fi = maps:get(Vnm, DefM, nil),
    case ((not (Fi =:= nil orelse Fi =:= [])) andalso
        (al_str(xa_air_inst_op(Fi)) =:= "l.fix.word") andalso
        (xa_list_len(xa_air_inst_args(Fi)) =:= 1) andalso
        (xa_air_v_op_tag(al_car(xa_air_inst_args(Fi))) =:= var)) of
        true ->
            Si = maps:get(xa_air_v_op_arg1(al_car(xa_air_inst_args(Fi))), DefM, nil),
            ((not (Si =:= nil orelse Si =:= [])) andalso
                (al_str(xa_air_inst_op(Si)) =:= "l.sub") andalso
                (xa_list_len(xa_air_inst_args(Si)) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(Si))) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Si))) =:= L0Nm) andalso
                (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Si))) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Si))) =:= Step));
        false -> nil
    end.

% local
% -spec xa_air_r4d2_iv_defs(list(), integer(), integer(), any()) -> any().
xa_air_r4d2_iv_defs(Iv, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            xa_air_r4d2_iv_defs(
                Iv,
                al_wrap((I + 1)),
                N,
                case (D =:= nil orelse D =:= []) of
                    true -> M;
                    false -> al_put(M, D, Ins)
                end
            )
    end.

%% Verify `jargs` matches `dsts` in exact 1-to-1 order (`(var d0) ... (var d_{k-1})`).
% local
xa_air_r4d2_args_match_dsts(Dsts, Jargs) ->
    case ((Dsts =:= nil orelse Dsts =:= []) andalso (Jargs =:= nil orelse Jargs =:= [])) of
        true -> true;
        false -> case ((Dsts =:= nil orelse Dsts =:= []) orelse (Jargs =:= nil orelse Jargs =:= [])) of
            true -> nil;
            false -> case ((xa_air_v_op_tag(al_car(Jargs)) =:= var) andalso
                (xa_air_v_op_arg1(al_car(Jargs)) =:= xa_air_v_dst_name(al_car(Dsts)))) of
                true -> xa_air_r4d2_args_match_dsts(al_cdr(Dsts), al_cdr(Jargs));
                false -> nil
            end
        end
    end.

%% Verify none of `dsts` escape `sid` (only used inside `sid`'s `(jump cont d0 ...)` so cloning `cins` keeps SSA dominance).
% local
% -spec xa_air_r4d2_dsts_local_p(any(), list(), integer(), integer()) -> any().
xa_air_r4d2_dsts_local_p(Dsts, Blocks, Nb, Sid) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_r4jp_uses_outside_p(Blocks, 0, Nb, Sid, #{}, xa_air_v_dst_name(al_car(Dsts)))) of
            true -> nil;
            false -> xa_air_r4d2_dsts_local_p(al_cdr(Dsts), Blocks, Nb, Sid)
        end
    end.

%% Strictly validate `rec_blk` -> `(br (l.eq lsub K) peeled slow)` where `slow` has sole pred `rec_blk`, 0 params,
%% 1 inst `cins = (call fname ... (l.fix.word lsub) ...)` and `(jump cont d0 ... d_{nrets-1})` with all `d_i` local to `slow`.
% local
% -spec xa_air_r4d2_match_slow(any(), integer(), list(), integer(), any(), any(), any(), integer(), integer(), integer(), any(), integer()) -> any().
xa_air_r4d2_match_slow(Rblk, RecId, Blocks, Nb, Bi, PredsM, Fname, Np, Nrets, Pidx, LsubNm, Kval) ->
    Riv = xa_air_blk_insts(Rblk),
    Rtm = xa_air_blk_term(Rblk),
    Rdefs = xa_air_r4d2_iv_defs(Riv, 0, al_len(Riv), #{}),
    case ((Rtm =:= nil orelse Rtm =:= []) orelse
        (not (al_str(xa_air_term_op(Rtm)) =:= "br")) orelse
        (not al_null(xa_air_term_attrs(Rtm)))) of
        true -> nil;
        false ->
            Tas = xa_air_term_args(Rtm),
            Ci = case ((xa_list_len(Tas) >= 3) andalso (xa_air_v_op_tag(al_nth(0, Tas)) =:= var)) of
                true -> maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), Rdefs, nil);
                false -> nil
            end,
            Cas = case ((not (Ci =:= nil orelse Ci =:= [])) andalso (al_str(xa_air_inst_op(Ci)) =:= "l.eq")) of
                true -> xa_air_inst_args(Ci);
                false -> nil
            end,
            COk = ((xa_list_len(Cas) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Cas)) =:= LsubNm) andalso
                (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, Cas)) =:= Kval) andalso
                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(al_nth(1, Tas))) andalso
                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(al_nth(2, Tas)))),
            Sid = case al_truthy(COk) of
                true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil);
                false -> nil
            end,
            case ((Sid =:= nil orelse Sid =:= []) orelse (not (maps:get(Sid, PredsM, nil) =:= [RecId]))) of
                true -> nil;
                false ->
                    Sblk = al_at(Blocks, Sid),
                    Siv = xa_air_blk_insts(Sblk),
                    Stm = xa_air_blk_term(Sblk),
                    case (al_pairp(xa_air_blk_params(Sblk)) orelse
                        (not (al_len(Siv) =:= 1)) orelse
                        (Stm =:= nil orelse Stm =:= []) orelse
                        (not (al_str(xa_air_term_op(Stm)) =:= "jump")) orelse
                        (not al_null(xa_air_term_attrs(Stm)))) of
                        true -> nil;
                        false ->
                            Cins = al_at(Siv, 0),
                            As = xa_air_inst_args(Cins),
                            Jref = al_car(xa_air_term_args(Stm)),
                            Cargs = case (is_list(As) andalso As =/= []) of
                                true -> al_cdr(As);
                                false -> nil
                            end,
                            Ak = case (Pidx < xa_list_len(Cargs)) of
                                true -> al_nth(Pidx, Cargs);
                                false -> nil
                            end,
                            Fwi = case ((not (Ak =:= nil orelse Ak =:= [])) andalso (xa_air_v_op_tag(Ak) =:= var)) of
                                true -> maps:get(xa_air_v_op_arg1(Ak), Rdefs, nil);
                                false -> nil
                            end,
                            AkOk = ((not (Fwi =:= nil orelse Fwi =:= [])) andalso
                                (al_str(xa_air_inst_op(Fwi)) =:= "l.fix.word") andalso
                                (xa_list_len(xa_air_inst_args(Fwi)) =:= 1) andalso
                                (xa_air_v_op_tag(al_car(xa_air_inst_args(Fwi))) =:= var) andalso
                                (xa_air_v_op_arg1(al_car(xa_air_inst_args(Fwi))) =:= LsubNm)),
                            case (al_truthy(AkOk) andalso
                                (al_str(xa_air_inst_op(Cins)) =:= "call") andalso
                                (xa_list_len(xa_air_inst_dsts(Cins)) =:= Nrets) andalso
                                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                                (al_str(xa_air_v_op_arg1(al_car(As))) =:= Fname) andalso
                                (xa_list_len(Cargs) =:= Np) andalso
                                al_null(xa_air_inst_facts(Cins)) andalso
                                al_truthy(xa_air_r4d2_args_match_dsts(xa_air_inst_dsts(Cins), xa_air_v_op_arg2(Jref))) andalso
                                al_truthy(xa_air_r4d2_dsts_local_p(xa_air_inst_dsts(Cins), Blocks, Nb, Sid))) of
                                true -> [Sid, Cins, Jref];
                                false -> nil
                            end
                    end
            end
    end.

%% Rebuild raw-mv `abi` attr with parameter `pidx` dropped (7 -> 6 params so 100% fits in SysV registers!).
% local
% -spec xa_air_r4d2_drop_abi_param(any(), integer(), any()) -> any().
xa_air_r4d2_drop_abi_param(Attrs, Pidx, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Attrs),
            case ((is_list(A) andalso A =/= []) andalso
                (al_str(al_car(A)) =:= "abi") andalso
                al_pairp(al_cdr(A)) andalso
                al_pairp(al_car(al_cdr(A)))) of
                true ->
                    Spec = al_car(al_cdr(A)),
                    Tag = al_nth(0, Spec),
                    Ps = al_nth(1, Spec),
                    Rs = al_nth(2, Spec),
                    Ps1 = case ((is_list(Ps) andalso Ps =/= []) andalso (al_str(al_car(Ps)) =:= "params")) of
                        true -> al_cons(al_car(Ps), xa_air_r4d2_drop_nth(al_cdr(Ps), Pidx, 0, nil));
                        false -> Ps
                    end,
                    xa_air_r4d2_drop_abi_param(al_cdr(Attrs), Pidx, al_cons(["abi", [Tag, Ps1, Rs]], Acc));
                false -> xa_air_r4d2_drop_abi_param(al_cdr(Attrs), Pidx, al_cons(A, Acc))
            end
    end.

%% Check whether `fn` qualifies for 6-arg constant-step specialization (`F__r4d2` & `F__r4d3`).
% local
xa_air_r4d2_match(Fn, FnNames) ->
    At = xa_air_fn_attrs(Fn),
    Fname = al_str(xa_air_fn_name(Fn)),
    Ps = xa_air_fn_params(Fn),
    Np = xa_list_len(Ps),
    Nrets = xa_list_len(xa_air_fn_rets(Fn)),
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        (not al_truthy(xa_air_v_has_attr_p(At, "raw-mv"))) orelse
        al_truthy(xa_air_v_has_attr_p(At, "opt-size")) orelse
        al_truthy(xa_air_v_has_attr_p(At, "wproof-body")) orelse
        al_truthy(xa_air_v_has_attr_p(At, "ffi-export")) orelse
        (not (al_truthy(xa_air_v_has_attr_p(At, "closed-world")) orelse
            al_truthy(xa_air_v_has_attr_p(At, "mod-local")))) orelse
        (not (Np =:= 7)) orelse
        (Nrets < 2) orelse
        maps:is_key((Fname ++ "__r4d2"), FnNames) orelse
        maps:is_key((Fname ++ "__r4d3"), FnNames)) of
        true -> nil;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Bi = xa_air_fn_blkidx(Fn),
            case ((Nb < 6) orelse (not al_truthy(xa_air_r4_no_reg_p(Blocks, 0, Nb)))) of
                true -> nil;
                false ->
                    Pri = xa_air_opt_blks_pri(Blocks, Bi),
                    PredsM = al_nth(0, Pri),
                    Rpo = al_nth(1, Pri),
                    case (not (xa_list_len(Rpo) =:= Nb)) of
                        true -> nil;
                        false ->
                            It = xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}),
                            Spec = xa_air_r4ml_match_entry(Fn, Blocks, Bi, It),
                            case (Spec =:= nil orelse Spec =:= []) of
                                true -> nil;
                                false ->
                                    Pidx = al_nth(0, Spec),
                                    Kval = al_nth(1, Spec),
                                    BaseId = al_nth(2, Spec),
                                    RecId = al_nth(3, Spec),
                                    Bset = al_nth(4, Spec),
                                    L0Nm = al_nth(5, Spec),
                                    B0 = al_at(Blocks, 0),
                                    Iv0 = xa_air_blk_insts(B0),
                                    Pknm = xa_air_v_param_name(al_nth(Pidx, Ps)),
                                    Rblk = al_at(Blocks, RecId),
                                    Riv = xa_air_blk_insts(Rblk),
                                    Sub = xa_air_r4d2_find_sub_k(Riv, 0, al_len(Riv), L0Nm),
                                    case ((Sub =:= nil orelse Sub =:= []) orelse
                                        (not (al_len(Iv0) =:= 2)) orelse
                                        al_truthy(xa_air_r4jp_iv_uses(Iv0, 1, 2, Pknm)) orelse
                                        al_truthy(xa_air_r4jp_uses_outside_p(Blocks, 0, Nb, 0, #{}, Pknm))) of
                                        true -> nil;
                                        false ->
                                            LsubNm = al_car(Sub),
                                            Step = al_cdr(Sub),
                                            K2 = (Kval + Step),
                                            S2 = (Step * 2),
                                            K3 = (Kval + S2),
                                            KOk = case al_truthy(xa_air_s3_fixnum_p(Kval)) of
                                                true ->
                                                    case al_truthy(xa_air_s3_fixnum_p(Step)) of
                                                        true ->
                                                            case al_truthy(xa_air_s3_fixnum_p(K2)) of
                                                                true ->
                                                                    case al_truthy(xa_air_s3_fixnum_p(S2)) of
                                                                        true ->
                                                                            case al_truthy(xa_air_s3_fixnum_p(K3)) of
                                                                                true ->
                                                                                    (((Kval band 7) =:= 0) andalso ((Step band 7) =:= 0));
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
                                            Be = case al_truthy(KOk) of
                                                true -> xa_air_r4d2_find_backedge(Blocks, 1, Nb, al_str(xa_air_blk_name(B0)), Pidx, L0Nm, Step, nil);
                                                false -> nil
                                            end,
                                            BeOk = case (not (Be =:= nil orelse Be =:= [])) of
                                                true ->
                                                    case (not (Be =:= multi)) of
                                                        true ->
                                                            case (maps:get(0, PredsM, nil) =:= [al_car(Be)]) of
                                                                true ->
                                                                    case (not maps:is_key(al_str(xa_air_blk_name(B0)), It)) of
                                                                        true ->
                                                                            xa_air_r2u_facts_clean_p(
                                                                                Fn,
                                                                                Blocks,
                                                                                xa_air_r4jt_pnames(xa_air_blk_params(B0), al_put(#{}, L0Nm, true))
                                                                            );
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end,
                                            Sl = case al_truthy(BeOk) of
                                                true -> xa_air_r4d2_match_slow(Rblk, RecId, Blocks, Nb, Bi, PredsM, Fname, Np, Nrets, Pidx, LsubNm, Kval);
                                                false -> nil
                                            end,
                                            case ((Sl =:= nil orelse Sl =:= []) orelse
                                                maps:is_key(al_str(xa_air_blk_name(al_at(Blocks, al_nth(0, Sl)))), It)) of
                                                true -> nil;
                                                false -> [Pidx, Kval, Step, BaseId, RecId, Bset, L0Nm, LsubNm, Be, Sl]
                                            end
                                    end
                            end
                    end
            end
    end.

%% Build `F__r4d2` (`p_k = K + step`, 6 params, 0 calls, 0 loops) or `F__r4d3` (`K + 2*step`, 6 params, calls `F__r4d2`).
% local
% -spec xa_air_r4d2_build_spec(any(), any(), any(), integer(), any()) -> any().
xa_air_r4d2_build_spec(Fn, Spec, Sname, Kconst, NextCallNm) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Vt = xa_air_fn_valtbl(Fn),
    Bi = xa_air_fn_blkidx(Fn),
    Pidx = al_nth(0, Spec),
    Kval = al_nth(1, Spec),
    BaseId = al_nth(3, Spec),
    Bset = al_nth(5, Spec),
    L0Nm = al_nth(6, Spec),
    Be = al_nth(8, Spec),
    BeId = al_car(Be),
    BeArgs = al_cdr(Be),
    Sl = al_nth(9, Spec),
    SlId = al_nth(0, Sl),
    SlIns = al_nth(1, Sl),
    B0 = al_at(Blocks, 0),
    Ps0 = xa_air_blk_params(B0),
    Ps6 = xa_air_r4d2_drop_nth(Ps0, Pidx, 0, nil),
    FnAt6 = xa_air_r4d2_drop_abi_param(xa_air_fn_attrs(Fn), Pidx, nil),
    KIns = xa_air_mk_inst([[L0Nm, "i64"]], "l.add", [['imm-i', Kconst], ['imm-i', 0]], nil, nil, nil),
    I1B0 = al_at(xa_air_blk_insts(B0), 1),
    Nb0 = xa_air_mk_blk(
        0,
        xa_air_blk_name(B0),
        Ps6,
        xa_air_list_to_vec([KIns, I1B0]),
        xa_air_blk_term(B0),
        xa_air_r2u_strip_lh(xa_air_blk_attrs(B0), nil)
    ),
    BeBlk = al_at(Blocks, BeId),
    Be6 = xa_air_r4d2_drop_nth(BeArgs, Pidx, 0, nil),
    case (not (NextCallNm =:= nil orelse NextCallNm =:= [])) of
        true ->
            SlArgs6 = xa_air_r4d2_drop_nth(al_cdr(xa_air_inst_args(SlIns)), Pidx, 0, nil),
            SlAt6 = xa_air_r4d2_drop_abi_param(xa_air_inst_attrs(SlIns), Pidx, nil),
            SlIns6 = xa_air_mk_inst(
                xa_air_inst_dsts(SlIns),
                "call",
                al_cons(['imm-sym', NextCallNm], SlArgs6),
                nil,
                xa_air_inst_src(SlIns),
                SlAt6
            ),
            Nsl = xa_air_mk_blk(
                SlId,
                xa_air_blk_name(al_at(Blocks, SlId)),
                nil,
                xa_air_list_to_vec([SlIns6]),
                xa_air_blk_term(al_at(Blocks, SlId)),
                nil
            ),
            BeTc = xa_air_mk_term("tailcall", al_cons(['imm-sym', NextCallNm], Be6), nil, SlAt6),
            Nbe = xa_air_mk_blk(
                BeId,
                xa_air_blk_name(BeBlk),
                xa_air_blk_params(BeBlk),
                xa_air_blk_insts(BeBlk),
                BeTc,
                xa_air_blk_attrs(BeBlk)
            ),
            B1 = xa_air_r2_apply_edits(Blocks, 0, Nb, al_put(al_put(al_put(#{}, 0, Nb0), SlId, Nsl), BeId, Nbe), nil),
            Sfn = xa_air_mk_fn(
                Sname,
                Ps6,
                xa_air_fn_rets(Fn),
                xa_air_fn_effects(Fn),
                xa_air_fn_caps(Fn),
                B1,
                #{},
                nil,
                #{},
                FnAt6
            ),
            xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Sfn, B1)));
        false ->
            Bbids = maps:keys(Bset),
            Ds = xa_air_r2eq_dset(Bbids, Blocks, #{}, #{}),
            Dset = al_car(Ds),
            BsetN = al_cdr(Ds),
            Sfx = xa_air_r2_pick_sfx("_r4d2", maps:keys(Dset), maps:keys(BsetN), Vt, Bi, 0),
            Vren = xa_air_r2u_build_vren(maps:keys(Dset), Sfx, #{}),
            Pmap0 = xa_air_r2j_bind_params(Ps6, Be6, #{}),
            Pmap = al_put(Pmap0, L0Nm, ['imm-i', Kval]),
            Clones = xa_air_r4d2_clone_base(Bbids, Blocks, Vren, BsetN, Sfx, Pmap, nil),
            Nbe_1 = xa_air_mk_blk(
                BeId,
                xa_air_blk_name(BeBlk),
                xa_air_blk_params(BeBlk),
                xa_air_blk_insts(BeBlk),
                xa_air_mk_term(
                    "jump",
                    [['blk-ref', (al_str(xa_air_blk_name(al_at(Blocks, BaseId))) ++ Sfx), nil]],
                    nil,
                    nil
                ),
                xa_air_blk_attrs(BeBlk)
            ),
            B1_1 = xa_air_r2_apply_edits(Blocks, 0, Nb, al_put(al_put(#{}, 0, Nb0), BeId, Nbe_1), nil),
            B2 = xa_air_opt_l_append_blks(B1_1, 0, Nb, Clones, nil),
            Sfn_1 = xa_air_mk_fn(
                Sname,
                Ps6,
                xa_air_fn_rets(Fn),
                xa_air_fn_effects(Fn),
                xa_air_fn_caps(Fn),
                B2,
                #{},
                nil,
                #{},
                FnAt6
            ),
            xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Sfn_1, B2)))
    end.

% local
% -spec xa_air_r4d2_clone_base(any(), list(), any(), any(), any(), any(), any()) -> any().
xa_air_r4d2_clone_base(Bbids, Blocks, Vren, BsetN, Sfx, Pmap, Acc) ->
    case (Bbids =:= nil orelse Bbids =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Bbids),
            Blk = al_at(Blocks, B),
            Bnm = (al_str(xa_air_blk_name(Blk)) ++ Sfx),
            Ps1 = xa_air_r4ml_ren_params(xa_air_blk_params(Blk), Vren, nil),
            Iv0 = xa_air_r2u_ren_insts(
                xa_air_blk_insts(Blk),
                0,
                al_len(xa_air_blk_insts(Blk)),
                Vren,
                BsetN,
                "",
                "",
                Sfx,
                nil
            ),
            Iv1 = xa_air_r2rl_sub_insts(Iv0, Pmap),
            Tm = xa_air_blk_term(Blk),
            Targs1 = xa_air_opt_subst_ops(
                xa_air_r2u_ren_ops(xa_air_term_args(Tm), Vren, BsetN, "", "", Sfx, nil),
                Pmap,
                nil
            ),
            Tm1 = xa_air_mk_term(xa_air_term_op(Tm), Targs1, xa_air_term_src(Tm), xa_air_term_attrs(Tm)),
            xa_air_r4d2_clone_base(
                al_cdr(Bbids),
                Blocks,
                Vren,
                BsetN,
                Sfx,
                Pmap,
                al_cons(xa_air_mk_blk(-1, Bnm, Ps1, Iv1, Tm1, xa_air_r2u_strip_lh(xa_air_blk_attrs(Blk), nil)), Acc)
            )
    end.

%% Dispatch `sl_blk` in original `F`: `lsub == K+step -> F__r4d2`, `lsub == K+2*step -> F__r4d3`, else `F`!
% local
xa_air_r4d2_patch_orig(Fn, Spec, D2nm, D3nm) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Vt = xa_air_fn_valtbl(Fn),
    Bi = xa_air_fn_blkidx(Fn),
    Pidx = al_nth(0, Spec),
    Kval = al_nth(1, Spec),
    Step = al_nth(2, Spec),
    LsubNm = al_nth(7, Spec),
    Sl = al_nth(9, Spec),
    SlId = al_nth(0, Sl),
    SlIns = al_nth(1, Sl),
    SlJref = al_nth(2, Sl),
    SlBlk = al_at(Blocks, SlId),
    Args6 = xa_air_r4d2_drop_nth(al_cdr(xa_air_inst_args(SlIns)), Pidx, 0, nil),
    At6 = xa_air_r4d2_drop_abi_param(xa_air_inst_attrs(SlIns), Pidx, nil),
    C2nm = xa_air_opt_loop_fresh_blk("_r4d2c_", "", 0, Vt, #{}),
    C3nm = xa_air_opt_loop_fresh_blk("_r4d3c_", "", 0, Vt, al_put(#{}, C2nm, true)),
    Fd2 = xa_air_r4ml_mk_fresh_dsts(
        xa_air_inst_dsts(SlIns),
        Vt,
        al_put(al_put(#{}, C2nm, true), C3nm, true),
        10,
        nil,
        nil
    ),
    Fd3 = xa_air_r4ml_mk_fresh_dsts(xa_air_inst_dsts(SlIns), Vt, al_nth(2, Fd2), 20, nil, nil),
    B2nm = xa_air_opt_loop_fresh_blk("r4d2_c_", "", 0, Bi, #{}),
    B3chk = xa_air_opt_loop_fresh_blk("r4d3_k_", "", 0, Bi, al_put(#{}, B2nm, true)),
    B3nm = xa_air_opt_loop_fresh_blk("r4d3_c_", "", 0, Bi, al_put(al_put(#{}, B2nm, true), B3chk, true)),
    Brnm = xa_air_opt_loop_fresh_blk(
        "r4d2_r_",
        "",
        0,
        Bi,
        al_put(al_put(al_put(#{}, B2nm, true), B3chk, true), B3nm, true)
    ),
    Cnm = al_str(xa_air_v_op_arg1(SlJref)),
    Nsl = xa_air_mk_blk(
        SlId,
        xa_air_blk_name(SlBlk),
        nil,
        xa_air_list_to_vec(
            [
                xa_air_mk_inst(
                    [[C2nm, "b1"]],
                    "l.eq",
                    [[var, LsubNm], ['imm-i', al_wrap((Kval + Step))]],
                    nil,
                    nil,
                    nil
                )
            ]
        ),
        xa_air_mk_term("br", [[var, C2nm], ['blk-ref', B2nm, nil], ['blk-ref', B3chk, nil]], nil, nil),
        nil
    ),
    Bd2 = xa_air_mk_blk(
        -1,
        B2nm,
        nil,
        xa_air_list_to_vec(
            [
                xa_air_mk_inst(
                    al_nth(0, Fd2),
                    "call",
                    al_cons(['imm-sym', D2nm], Args6),
                    nil,
                    xa_air_inst_src(SlIns),
                    At6
                )
            ]
        ),
        xa_air_mk_term("jump", [['blk-ref', Cnm, al_nth(1, Fd2)]], nil, nil),
        nil
    ),
    Bk3 = xa_air_mk_blk(
        -1,
        B3chk,
        nil,
        xa_air_list_to_vec(
            [
                xa_air_mk_inst(
                    [[C3nm, "b1"]],
                    "l.eq",
                    [[var, LsubNm], ['imm-i', al_wrap((Kval + al_wrap((Step * 2))))]],
                    nil,
                    nil,
                    nil
                )
            ]
        ),
        xa_air_mk_term("br", [[var, C3nm], ['blk-ref', B3nm, nil], ['blk-ref', Brnm, nil]], nil, nil),
        nil
    ),
    Bd3 = xa_air_mk_blk(
        -1,
        B3nm,
        nil,
        xa_air_list_to_vec(
            [
                xa_air_mk_inst(
                    al_nth(0, Fd3),
                    "call",
                    al_cons(['imm-sym', D3nm], Args6),
                    nil,
                    xa_air_inst_src(SlIns),
                    At6
                )
            ]
        ),
        xa_air_mk_term("jump", [['blk-ref', Cnm, al_nth(1, Fd3)]], nil, nil),
        nil
    ),
    Brec = xa_air_mk_blk(-1, Brnm, nil, xa_air_blk_insts(SlBlk), xa_air_blk_term(SlBlk), nil),
    B1 = xa_air_r2_apply_edits(Blocks, 0, Nb, al_put(#{}, SlId, Nsl), nil),
    B2 = xa_air_opt_l_append_blks(B1, 0, Nb, [Bd2, Bk3, Bd3, Brec], nil),
    xa_air_opt_rebuild_fn(Fn, B2).

% local
xa_air_r4d2_fn_names(Fns, M) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> M;
        false -> xa_air_r4d2_fn_names(al_cdr(Fns), al_put(M, al_str(xa_air_fn_name(al_car(Fns))), true))
    end.

% local
xa_air_r4d2_mod_loop(Fns, FnNames, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            Spec = xa_air_r4d2_match(Fn, FnNames),
            case (Spec =:= nil orelse Spec =:= []) of
                true -> xa_air_r4d2_mod_loop(al_cdr(Fns), FnNames, al_cons(Fn, Acc));
                false ->
                    Blks = xa_air_fn_blocks(Fn),
                    Pknm = xa_air_v_param_name(al_nth(al_nth(0, Spec), xa_air_fn_params(Fn))),
                    case al_truthy(xa_air_r4jp_uses_outside_p(Blks, 0, al_len(Blks), 0, #{}, Pknm)) of
                        true -> xa_air_r4d2_mod_loop(al_cdr(Fns), FnNames, al_cons(Fn, Acc));
                        false ->
                            Fname = al_str(xa_air_fn_name(Fn)),
                            D2nm = (Fname ++ "__r4d2"),
                            D3nm = (Fname ++ "__r4d3"),
                            Kval = al_nth(1, Spec),
                            Step = al_nth(2, Spec),
                            FD2 = xa_air_opt_r4_split_enum_fn(xa_air_r4d2_build_spec(Fn, Spec, D2nm, al_wrap((Kval + Step)), nil)),
                            FD3 = xa_air_r4d2_build_spec(Fn, Spec, D3nm, al_wrap((Kval + al_wrap((Step * 2)))), D2nm),
                            Fn1 = xa_air_r4d2_patch_orig(Fn, Spec, D2nm, D3nm),
                            xa_air_r4d2_mod_loop(
                                al_cdr(Fns),
                                al_put(al_put(FnNames, D2nm, true), D3nm, true),
                                [FD3 | [FD2 | al_cons(Fn1, Acc)]]
                            )
                    end
            end
    end.

xa_air_opt_r4_spec_rec_d2_fns(Fns) ->
    xa_air_r4d2_mod_loop(Fns, xa_air_r4d2_fn_names(Fns, #{}), nil).

% local
xa_air_r4sd_store_p(Ins) ->
    Op = al_str(xa_air_inst_op(Ins)),
    ((Op =:= "l.store") orelse
        (Op =:= "l.storex") orelse
        (Op =:= "v.store") orelse
        (Op =:= "call") orelse
        (Op =:= "call.u") orelse
        (Op =:= "call.ind") orelse
        (Op =:= "call.rt") orelse
        (Op =:= "l.alloc") orelse
        (Op =:= "l.gc.wb") orelse
        (Op =:= "l.atomic.cas") orelse
        (Op =:= "l.atomic.rmw")).

% local
% -spec xa_air_r4ss_neg_cmp_op(string()) -> any().
xa_air_r4ss_neg_cmp_op(Op) ->
    case (Op =:= "l.ge") of
        true -> "l.lt";
        false -> case (Op =:= "l.lt") of
            true -> "l.ge";
            false -> case (Op =:= "l.gt") of
                true -> "l.le";
                false -> case (Op =:= "l.le") of
                    true -> "l.gt";
                    false -> case (Op =:= "l.eq") of
                        true -> "l.ne";
                        false -> case (Op =:= "l.ne") of
                            true -> "l.eq";
                            false -> case (Op =:= "l.uge") of
                                true -> "l.ult";
                                false -> case (Op =:= "l.ult") of
                                    true -> "l.uge";
                                    false -> case (Op =:= "l.ugt") of
                                        true -> "l.ule";
                                        false -> case (Op =:= "l.ule") of
                                            true -> "l.ugt";
                                            false -> ""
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
xa_air_r4ss_op_key(Op) ->
    Tg = xa_air_v_op_tag(Op),
    case (Tg =:= var) of
        true -> S = al_str(xa_air_v_op_arg1(Op)),
        ("v" ++ (al_str(al_len(S)) ++ (":" ++ S)));
        false -> case (Tg =:= 'imm-i') of
            true -> ("i:" ++ al_str(xa_air_v_op_arg1(Op)));
            false -> ""
        end
    end.

% local
% -spec xa_air_r4ss_cmp_key(string(), any(), any()) -> any().
xa_air_r4ss_cmp_key(Op, A, B) ->
    Ka = xa_air_r4ss_op_key(A),
    Kb = xa_air_r4ss_op_key(B),
    case ((Ka =:= "") orelse (Kb =:= "")) of
        true -> "";
        false -> (Op ++ ("|" ++ (Ka ++ ("|" ++ Kb))))
    end.

% local
% -spec xa_air_r4ss_sel_key(string(), any(), any(), any()) -> any().
xa_air_r4ss_sel_key(Dty, C, A, B) ->
    Kc = xa_air_r4ss_op_key(C),
    Ka = xa_air_r4ss_op_key(A),
    Kb = xa_air_r4ss_op_key(B),
    case ((Kc =:= "") orelse (Ka =:= "") orelse (Kb =:= "")) of
        true -> "";
        false -> (Dty ++ ("|" ++ (Kc ++ ("|" ++ (Ka ++ ("|" ++ Kb))))))
    end.

%% Collect block-level `def-blk`, `cmp-m` (integer compares only!), `sel-m`, `ldx-m` (unattributed `i32` loads on
%% writable `i32-vec` params), and `tm` (ONLY exact width-preserving `l.sext i64 (i32)` and `l.trunc i32 (i64)`!).
% local
xa_air_r4ss_int_op_p(Op, Vt) ->
    Tg = xa_air_v_op_tag(Op),
    case (Tg =:= 'imm-i') of
        true -> true;
        false -> case (Tg =:= var) of
            true -> Ty = al_str(xa_air_v_op_type(Op, Vt)),
            ((Ty =:= "i64") orelse (Ty =:= "i32") orelse (Ty =:= "i16") orelse (Ty =:= "i8"));
            false -> nil
        end
    end.

% local
% -spec xa_air_r4ss_scan_inst(any(), any(), list(), integer(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r4ss_scan_inst(Fn, Vt, Iv, I, N, B, Db, Cm, Sm, Lm, Tm) ->
    case (I >= N) of
        true -> [Db, Cm, Sm, Lm, Tm];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case (D =:= nil orelse D =:= []) of
                true -> xa_air_r4ss_scan_inst(Fn, Vt, Iv, al_wrap((I + 1)), N, B, Db, Cm, Sm, Lm, Tm);
                false ->
                    Db1 = al_put(Db, D, B),
                    Cm1 = case ((not (xa_air_r4ss_neg_cmp_op(Op) =:= "")) andalso
                        (xa_list_len(As) =:= 2) andalso
                        al_truthy(xa_air_r4ss_int_op_p(al_nth(0, As), Vt)) andalso
                        al_truthy(xa_air_r4ss_int_op_p(al_nth(1, As), Vt))) of
                        true -> al_put(Cm, D, [Op, al_nth(0, As), al_nth(1, As)]);
                        false -> Cm
                    end,
                    Sm1 = case ((Op =:= "l.select") andalso (xa_list_len(As) =:= 3) andalso al_null(xa_air_inst_facts(Ins))) of
                        true -> al_put(Sm, D, [al_nth(0, As), al_nth(1, As), al_nth(2, As)]);
                        false -> Sm
                    end,
                    Lm1 = case ((Op =:= "l.loadx") andalso
                        al_null(xa_air_inst_attrs(Ins)) andalso
                        (xa_list_len(As) =:= 5) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                        (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(3, As)) =:= 'imm-i') andalso
                        (xa_air_v_op_tag(al_nth(4, As)) =:= 'imm-i') andalso
                        al_truthy(al_car(xa_air_r4_param_i32vec_info(xa_air_fn_params(Fn), xa_air_v_op_arg1(al_nth(1, As)))))) of
                        true ->
                            Kb = xa_air_r4ss_op_key(al_nth(1, As)),
                            Ki = xa_air_r4ss_op_key(al_nth(2, As)),
                            al_put(Lm, D, [
    B,
    xa_air_v_op_arg1(al_nth(1, As)),
    (Kb ++ ("|" ++ (Ki ++ ("|" ++ (al_str(xa_air_v_op_arg1(al_nth(3, As))) ++ ("|" ++ al_str(xa_air_v_op_arg1(al_nth(4, As)))))))))
]);
                        false -> Lm
                    end,
                    Tm1 = case ((Op =:= "l.sext") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                        (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                        (al_str(xa_air_v_op_type(al_nth(1, As), Vt)) =:= "i32")) of
                        true -> al_put(Tm, D, al_cons(sx64, xa_air_v_op_arg1(al_nth(1, As))));
                        false -> case ((Op =:= "l.trunc") andalso
                            (xa_list_len(As) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                            (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                            (al_str(xa_air_v_op_type(al_nth(1, As), Vt)) =:= "i64")) of
                            true -> al_put(Tm, D, al_cons(tr32, xa_air_v_op_arg1(al_nth(1, As))));
                            false -> Tm
                        end
                    end,
                    xa_air_r4ss_scan_inst(Fn, Vt, Iv, al_wrap((I + 1)), N, B, Db1, Cm1, Sm1, Lm1, Tm1)
            end
    end.

% local
% -spec xa_air_r4ss_scan_blks(any(), any(), list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r4ss_scan_blks(Fn, Vt, Blocks, B, Nb, Db, Cm, Sm, Lm, Tm) ->
    case (B >= Nb) of
        true -> [Db, Cm, Sm, Lm, Tm];
        false ->
            Iv = xa_air_blk_insts(al_at(Blocks, B)),
            R = xa_air_r4ss_scan_inst(Fn, Vt, Iv, 0, al_len(Iv), B, Db, Cm, Sm, Lm, Tm),
            xa_air_r4ss_scan_blks(
                Fn,
                Vt,
                Blocks,
                al_wrap((B + 1)),
                Nb,
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R),
                al_nth(4, R)
            )
    end.

% local
% -spec xa_air_r4ss_blk_writes_p(list(), integer(), integer()) -> any().
xa_air_r4ss_blk_writes_p(Iv, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            case al_truthy(xa_air_r4sd_store_p(al_at(Iv, I))) of
                true -> true;
                false -> xa_air_r4ss_blk_writes_p(Iv, al_wrap((I + 1)), N)
            end
    end.

%% True when no instruction in `iv[lo .. hi - 1]` writes memory or calls.
% local
% -spec xa_air_r4ss_range_clean_p(list(), integer(), integer()) -> any().
xa_air_r4ss_range_clean_p(Iv, Lo, Hi) ->
    case (Lo >= Hi) of
        true -> true;
        false ->
            case al_truthy(xa_air_r4sd_store_p(al_at(Iv, Lo))) of
                true -> nil;
                false -> xa_air_r4ss_range_clean_p(Iv, al_wrap((Lo + 1)), Hi)
            end
    end.

%% Reverse-BFS from `preds[cur]` back to `ld-b`, ensuring zero writes/calls occur on any path `(ld-b -> ... -> cur)`.
% local
% -spec xa_air_r4ss_paths_clean_p(any(), integer(), list(), any(), any(), integer()) -> any().
xa_air_r4ss_paths_clean_p(Wl, LdB, Blocks, PredsM, Seen, Fuel) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false -> case (Fuel =< 0) of
            true -> nil;
            false -> B = al_car(Wl),
            case ((B =:= LdB) orelse maps:is_key(B, Seen)) of
                true -> xa_air_r4ss_paths_clean_p(al_cdr(Wl), LdB, Blocks, PredsM, Seen, Fuel);
                false -> case al_truthy(xa_air_r4ss_blk_writes_p(
                    xa_air_blk_insts(al_at(Blocks, B)),
                    0,
                    al_len(xa_air_blk_insts(al_at(Blocks, B)))
                )) of
                    true -> nil;
                    false -> Ps = maps:get(B, PredsM, nil),
                    case (Ps =:= nil orelse Ps =:= []) of
                        true -> nil;
                        false ->
                            xa_air_r4ss_paths_clean_p(
                                xa_rev_prepend(Ps, al_cdr(Wl)),
                                LdB,
                                Blocks,
                                PredsM,
                                al_put(Seen, B, true),
                                al_wrap((Fuel - 1))
                            )
                    end
                end
            end
        end
    end.

%% Resolve ONLY direct `ld` or exact identity `(l.trunc i32 (l.sext i64 ld))` back to `lm` entry.
% local
xa_air_r4ss_ld_of(V, Lm, Tm) ->
    case maps:is_key(V, Lm) of
        true -> maps:get(V, Lm, nil);
        false -> case (maps:is_key(V, Tm) andalso (al_car(maps:get(V, Tm, nil)) =:= tr32)) of
            true -> S = maps:get(al_cdr(maps:get(V, Tm, nil)), Tm, nil),
            case ((not (S =:= nil orelse S =:= [])) andalso
                (al_car(S) =:= sx64) andalso
                maps:is_key(al_cdr(S), Lm)) of
                true -> maps:get(al_cdr(S), Lm, nil);
                false -> nil
            end;
            false -> nil
        end
    end.

%% Walk block `b` in RPO order: fold negated-cond nested selects, CSE dominating selects, drop redundant same-val `l.storex`.
% local
% -spec xa_air_r4ss_rw_insts(list(), integer(), integer(), integer(), list(), any(), any(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r4ss_rw_insts(Iv, I, N, B, Blocks, PredsM, Idom, Nb, Cm, Sm, Lm, Tm, SelDom, SubM, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Iv
                end,
                SelDom,
                SubM,
                Chg
            ];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((Op =:= "l.storex") andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                (xa_list_len(As) =:= 6) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(3, As)) =:= 'imm-i') andalso
                (xa_air_v_op_tag(al_nth(4, As)) =:= 'imm-i') andalso
                (xa_air_v_op_tag(al_nth(5, As)) =:= var)) of
                true -> Kb = xa_air_r4ss_op_key(al_nth(1, As)),
                Ki = xa_air_r4ss_op_key(al_nth(2, As)),
                Skey = (Kb ++ ("|" ++ (Ki ++ ("|" ++ (al_str(xa_air_v_op_arg1(al_nth(3, As))) ++ ("|" ++ al_str(xa_air_v_op_arg1(al_nth(4, As))))))))),
                Ld = xa_air_r4ss_ld_of(xa_air_v_op_arg1(al_nth(5, As)), Lm, Tm),
                SameP = case (not (Ld =:= nil orelse Ld =:= [])) of
                    true ->
                        case (al_nth(2, Ld) =:= Skey) of
                            true ->
                                case al_truthy(xa_air_r1_dom_p(al_nth(0, Ld), B, Idom, Nb)) of
                                    true ->
                                        case (al_nth(0, Ld) =:= B) of
                                            true -> xa_air_r4ss_range_clean_p(Iv, 0, I);
                                            false ->
                                                case al_truthy(xa_air_r4ss_range_clean_p(Iv, 0, I)) of
                                                    true ->
                                                        case al_truthy(begin
                                                            Liv = xa_air_blk_insts(al_at(Blocks, al_nth(0, Ld))),
                                                            (not al_truthy(xa_air_r4ss_blk_writes_p(Liv, 0, al_len(Liv))))
                                                        end) of
                                                            true ->
                                                                xa_air_r4ss_paths_clean_p(maps:get(B, PredsM, nil), al_nth(0, Ld), Blocks, PredsM, #{}, 48);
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
                end,
                case al_truthy(SameP) of
                    true ->
                        xa_air_r4ss_rw_insts(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            B,
                            Blocks,
                            PredsM,
                            Idom,
                            Nb,
                            Cm,
                            Sm,
                            Lm,
                            Tm,
                            SelDom,
                            SubM,
                            Acc,
                            true
                        );
                    false ->
                        xa_air_r4ss_rw_insts(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            B,
                            Blocks,
                            PredsM,
                            Idom,
                            Nb,
                            Cm,
                            Sm,
                            Lm,
                            Tm,
                            SelDom,
                            SubM,
                            al_cons(Ins, Acc),
                            Chg
                        )
                end;
                false -> case ((Op =:= "l.select") andalso
                    (xa_list_len(As) =:= 3) andalso
                    (not (D =:= nil orelse D =:= [])) andalso
                    al_null(xa_air_inst_facts(Ins))) of
                    true -> C1 = al_nth(0, As),
                    A1 = al_nth(1, As),
                    B1 = al_nth(2, As),
                    BSel = case (xa_air_v_op_tag(B1) =:= var) of
                        true -> maps:get(xa_air_v_op_arg1(B1), Sm, nil);
                        false -> nil
                    end,
                    C1Inf = case (xa_air_v_op_tag(C1) =:= var) of
                        true -> maps:get(xa_air_v_op_arg1(C1), Cm, nil);
                        false -> nil
                    end,
                    C2Inf = case ((not (BSel =:= nil orelse BSel =:= [])) andalso (xa_air_v_op_tag(al_nth(0, BSel)) =:= var)) of
                        true -> maps:get(xa_air_v_op_arg1(al_nth(0, BSel)), Cm, nil);
                        false -> nil
                    end,
                    K1 = case (not (C1Inf =:= nil orelse C1Inf =:= [])) of
                        true -> xa_air_r4ss_cmp_key("x", al_nth(1, C1Inf), al_nth(2, C1Inf));
                        false -> ""
                    end,
                    K2 = case (not (C2Inf =:= nil orelse C2Inf =:= [])) of
                        true -> xa_air_r4ss_cmp_key("x", al_nth(1, C2Inf), al_nth(2, C2Inf));
                        false -> ""
                    end,
                    NegHit = ((not (C1Inf =:= nil orelse C1Inf =:= [])) andalso
                        (not (C2Inf =:= nil orelse C2Inf =:= [])) andalso
                        (not (K1 =:= "")) andalso
                        (K1 =:= K2) andalso
                        (xa_air_r4ss_neg_cmp_op(al_nth(0, C1Inf)) =:= al_nth(0, C2Inf))),
                    Nb1 = case al_truthy(NegHit) of
                        true -> al_nth(1, BSel);
                        false -> B1
                    end,
                    Ins1 = case al_truthy(NegHit) of
                        true ->
                            xa_air_mk_inst(
                                xa_air_inst_dsts(Ins),
                                "l.select",
                                [C1, A1, Nb1],
                                nil,
                                xa_air_inst_src(Ins),
                                xa_air_inst_attrs(Ins)
                            );
                        false -> Ins
                    end,
                    Skey_1 = xa_air_r4ss_sel_key(al_str(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins)))), C1, A1, Nb1),
                    Prev = case (Skey_1 =:= "") of
                        true -> nil;
                        false -> maps:get(Skey_1, SelDom, nil)
                    end,
                    CseHit = case (not (Prev =:= nil orelse Prev =:= [])) of
                        true ->
                            xa_air_r1_dom_p(al_cdr(Prev), B, Idom, Nb);
                        false -> nil
                    end,
                    case al_truthy(CseHit) of
                        true -> xa_air_r4ss_rw_insts(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            B,
                            Blocks,
                            PredsM,
                            Idom,
                            Nb,
                            Cm,
                            Sm,
                            Lm,
                            Tm,
                            SelDom,
                            al_put(SubM, D, [var, al_car(Prev)]),
                            Acc,
                            true
                        );
                        false -> Sd1 = case ((Skey_1 =:= "") orelse maps:is_key(Skey_1, SelDom)) of
                            true -> SelDom;
                            false -> al_put(SelDom, Skey_1, al_cons(D, B))
                        end,
                        xa_air_r4ss_rw_insts(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            B,
                            Blocks,
                            PredsM,
                            Idom,
                            Nb,
                            Cm,
                            Sm,
                            Lm,
                            Tm,
                            Sd1,
                            SubM,
                            al_cons(Ins1, Acc),
                            case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> NegHit end
                        )
                    end;
                    false -> xa_air_r4ss_rw_insts(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        B,
                        Blocks,
                        PredsM,
                        Idom,
                        Nb,
                        Cm,
                        Sm,
                        Lm,
                        Tm,
                        SelDom,
                        SubM,
                        al_cons(Ins, Acc),
                        Chg
                    )
                end
            end
    end.

% local
% -spec xa_air_r4ss_rpo_loop(any(), list(), any(), any(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r4ss_rpo_loop(Rpo, Blocks, PredsM, Idom, Nb, Cm, Sm, Lm, Tm, SelDom, SubM, Edits, Chg) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [Edits, SubM, Chg];
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_r4ss_rw_insts(
                Iv,
                0,
                al_len(Iv),
                B,
                Blocks,
                PredsM,
                Idom,
                Nb,
                Cm,
                Sm,
                Lm,
                Tm,
                SelDom,
                SubM,
                nil,
                nil
            ),
            Ed1 = case al_truthy(al_nth(3, R)) of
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
            xa_air_r4ss_rpo_loop(
                al_cdr(Rpo),
                Blocks,
                PredsM,
                Idom,
                Nb,
                Cm,
                Sm,
                Lm,
                Tm,
                al_nth(1, R),
                al_nth(2, R),
                Ed1,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(3, R) end
            )
    end.

% local
% -spec xa_air_r4ss_sub_blks(list(), integer(), integer(), any(), any()) -> any().
xa_air_r4ss_sub_blks(Blocks, B, Nb, SubM, Acc) ->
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
            xa_air_r4ss_sub_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                SubM,
                al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), xa_air_blk_params(Blk), Iv1, Tm1, xa_air_blk_attrs(Blk)), Acc)
            )
    end.

xa_air_opt_r4_simp_select_store_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case ((Nb < 1) orelse (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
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
                            Sc = xa_air_r4ss_scan_blks(Fn, xa_air_fn_valtbl(Fn), Blks, 0, Nb, #{}, #{}, #{}, #{}, #{}),
                            Rw = xa_air_r4ss_rpo_loop(
                                Rpo,
                                Blks,
                                PredsM,
                                Idom,
                                Nb,
                                al_nth(1, Sc),
                                al_nth(2, Sc),
                                al_nth(3, Sc),
                                al_nth(4, Sc),
                                #{},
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
                                                false -> xa_air_r4ss_sub_blks(B1, 0, Nb, SubM, nil)
                                            end,
                                            xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, B2))
                                    end
                            end
                    end
            end
    end.

%% Collect all blocks in natural loop headed by `hbid` via reverse-walk from backedge preds.
% local
% -spec xa_air_r4sp_loop_blks(any(), integer(), any(), any()) -> any().
xa_air_r4sp_loop_blks(Wl, Hbid, PredsM, Lset) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Lset;
        false ->
            B = al_car(Wl),
            case (maps:is_key(B, Lset) orelse (B =:= Hbid)) of
                true -> xa_air_r4sp_loop_blks(al_cdr(Wl), Hbid, PredsM, al_put(Lset, B, true));
                false ->
                    xa_air_r4sp_loop_blks(
                        xa_rev_prepend(maps:get(B, PredsM, nil), al_cdr(Wl)),
                        Hbid,
                        PredsM,
                        al_put(Lset, B, true)
                    )
            end
    end.

% local
% -spec xa_air_r4sp_backedges(any(), integer(), any(), integer(), any()) -> any().
xa_air_r4sp_backedges(Ps, Hbid, Idom, Nb, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            P = al_car(Ps),
            xa_air_r4sp_backedges(
                al_cdr(Ps),
                Hbid,
                Idom,
                Nb,
                case al_truthy(xa_air_r1_dom_p(Hbid, P, Idom, Nb)) of
                    true -> al_cons(P, Acc);
                    false -> Acc
                end
            )
    end.

% local
% -spec xa_air_r4sp_preheaders(any(), integer(), any(), integer(), any()) -> any().
xa_air_r4sp_preheaders(Ps, Hbid, Idom, Nb, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            P = al_car(Ps),
            xa_air_r4sp_preheaders(
                al_cdr(Ps),
                Hbid,
                Idom,
                Nb,
                case al_truthy(xa_air_r1_dom_p(Hbid, P, Idom, Nb)) of
                    true -> Acc;
                    false -> al_cons(P, Acc)
                end
            )
    end.

%% Verify `hbid` dominates every block in `bids`, and every pred of every `b != hbid` in `bids` stays inside `lset`.
% local
% -spec xa_air_r4sp_reducible_p(any(), integer(), any(), any(), any(), integer()) -> any().
xa_air_r4sp_reducible_p(Bids, Hbid, Lset, PredsM, Idom, Nb) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> true;
        false ->
            B = al_car(Bids),
            case (al_truthy(xa_air_r1_dom_p(Hbid, B, Idom, Nb)) andalso
                ((B =:= Hbid) orelse al_truthy(xa_air_r4sp_all_in_lset(maps:get(B, PredsM, nil), Lset)))) of
                true -> xa_air_r4sp_reducible_p(al_cdr(Bids), Hbid, Lset, PredsM, Idom, Nb);
                false -> nil
            end
    end.

% local
xa_air_r4sp_all_in_lset(Ps, Lset) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Ps), Lset) of
            true -> xa_air_r4sp_all_in_lset(al_cdr(Ps), Lset);
            false -> nil
        end
    end.

%% Strict allowlist of pure non-memory ops allowed inside a scalar-promoted natural loop.
% local
% -spec xa_air_r4sp_pure_op_p(string()) -> any().
xa_air_r4sp_pure_op_p(Op) ->
    ((Op =:= "l.add") orelse
        (Op =:= "l.sub") orelse
        (Op =:= "l.mul") orelse
        (Op =:= "l.and") orelse
        (Op =:= "l.or") orelse
        (Op =:= "l.xor") orelse
        (Op =:= "l.shl") orelse
        (Op =:= "l.shr") orelse
        (Op =:= "l.sar") orelse
        (Op =:= "l.sext") orelse
        (Op =:= "l.zext") orelse
        (Op =:= "l.trunc") orelse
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
        (Op =:= "l.val.bits") orelse
        (Op =:= "l.fix.word") orelse
        (Op =:= "h.const")).

%% Extract `(list iv-name start step lim)` from a simple single-IV natural loop header `hblk` + preheader `pblk`, else nil.
%% Matches preheader `(jump H ... (i start) ...)` and header `(l.ge iv (i lim))` + `br exit body` (or `l.lt` inverted),
%% where every backedge passes `(l.add iv (i step))` for `iv` with `start >= 0, step > 0, lim > start`.
% local
% -spec xa_air_r4sp_find_iv_pos(any(), any(), integer()) -> any().
xa_air_r4sp_find_iv_pos(Hps, Iv, K) ->
    case (Hps =:= nil orelse Hps =:= []) of
        true -> -1;
        false -> case (xa_air_v_param_name(al_car(Hps)) =:= Iv) of
            true -> K;
            false -> xa_air_r4sp_find_iv_pos(al_cdr(Hps), Iv, al_wrap((K + 1)))
        end
    end.

% local
% -spec xa_air_r4sp_backedge_step(any(), integer(), any(), integer(), any(), list(), any(), any()) -> any().
xa_air_r4sp_backedge_step(Bes, Hbid, Hnm, Pos, Iv, Blocks, DefM, Step) ->
    case (Bes =:= nil orelse Bes =:= []) of
        true -> Step;
        false ->
            Blk = al_at(Blocks, al_car(Bes)),
            Tm = xa_air_blk_term(Blk),
            case ((Tm =:= nil orelse Tm =:= []) orelse (not (al_str(xa_air_term_op(Tm)) =:= "jump"))) of
                true -> -1;
                false ->
                    Bref = al_car(xa_air_term_args(Tm)),
                    Bargs = xa_air_v_op_arg2(Bref),
                    case ((not (al_str(xa_air_v_op_arg1(Bref)) =:= Hnm)) orelse (Pos >= xa_list_len(Bargs))) of
                        true -> -1;
                        false ->
                            Aop = al_nth(Pos, Bargs),
                            Ins = case (xa_air_v_op_tag(Aop) =:= var) of
                                true -> maps:get(xa_air_v_op_arg1(Aop), DefM, nil);
                                false -> nil
                            end,
                            case ((not (Ins =:= nil orelse Ins =:= [])) andalso
                                (al_str(xa_air_inst_op(Ins)) =:= "l.add") andalso
                                (xa_list_len(xa_air_inst_args(Ins)) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(Ins))) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Ins))) =:= Iv) andalso
                                (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Ins))) =:= 'imm-i')) of
                                true ->
                                    St = xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Ins))),
                                    case (al_truthy(xa_air_s3_fixnum_p(St)) andalso (St > 0) andalso ((Step =:= 0) orelse (Step =:= St))) of
                                        true -> xa_air_r4sp_backedge_step(al_cdr(Bes), Hbid, Hnm, Pos, Iv, Blocks, DefM, St);
                                        false -> -1
                                    end;
                                false -> -1
                            end
                    end
            end
    end.

% local
% -spec xa_air_r4sp_match_iv(any(), any(), integer(), any(), any(), any(), list(), any()) -> any().
xa_air_r4sp_match_iv(Hblk, Pblk, Hbid, Bes, Lset, Bi, Blocks, DefM) ->
    Hiv = xa_air_blk_insts(Hblk),
    Htm = xa_air_blk_term(Hblk),
    Ptm = xa_air_blk_term(Pblk),
    Hps = xa_air_blk_params(Hblk),
    case ((not (al_len(Hiv) =:= 1)) orelse
        (Htm =:= nil orelse Htm =:= []) orelse
        (not (al_str(xa_air_term_op(Htm)) =:= "br")) orelse
        (Ptm =:= nil orelse Ptm =:= []) orelse
        (not (al_str(xa_air_term_op(Ptm)) =:= "jump"))) of
        true -> nil;
        false ->
            Ci = al_at(Hiv, 0),
            Cd = xa_air_r4_one_dst(Ci),
            Cop = al_str(xa_air_inst_op(Ci)),
            Cas = xa_air_inst_args(Ci),
            Tas = xa_air_term_args(Htm),
            Tid = case ((xa_list_len(Tas) >= 3) andalso (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref')) of
                true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil);
                false -> nil
            end,
            Fid = case ((xa_list_len(Tas) >= 3) andalso (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')) of
                true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil);
                false -> nil
            end,
            PolOk = ((not (Cd =:= nil orelse Cd =:= [])) andalso
                (not (Tid =:= nil orelse Tid =:= [])) andalso
                (not (Fid =:= nil orelse Fid =:= [])) andalso
                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Tas)) =:= Cd) andalso
                (((Cop =:= "l.ge") andalso (not maps:is_key(Tid, Lset)) andalso maps:is_key(Fid, Lset)) orelse
                    ((Cop =:= "l.lt") andalso maps:is_key(Tid, Lset) andalso (not maps:is_key(Fid, Lset))))),
            case (al_truthy(PolOk) andalso
                (xa_list_len(Cas) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Cas))))) of
                true ->
                    Iv = xa_air_v_op_arg1(al_nth(0, Cas)),
                    Lim = xa_air_v_op_arg1(al_nth(1, Cas)),
                    Pos = xa_air_r4sp_find_iv_pos(Hps, Iv, 0),
                    Pargs = xa_air_v_op_arg2(al_car(xa_air_term_args(Ptm))),
                    case ((Pos < 0) orelse
                        (not (al_str(xa_air_v_param_type(al_nth(Pos, Hps))) =:= "i64")) orelse
                        (Pos >= xa_list_len(Pargs)) orelse
                        (not (xa_air_v_op_tag(al_nth(Pos, Pargs)) =:= 'imm-i')) orelse
                        (not al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(Pos, Pargs)))))) of
                        true -> nil;
                        false ->
                            Start = xa_air_v_op_arg1(al_nth(Pos, Pargs)),
                            Stp = xa_air_r4sp_backedge_step(Bes, Hbid, al_str(xa_air_blk_name(Hblk)), Pos, Iv, Blocks, DefM, 0),
                            case ((Start >= 0) andalso
                                (Stp > 0) andalso
                                (Stp =< 1048576) andalso
                                (Lim > Start) andalso
                                (Lim =< 1048576)) of
                                true ->
                                    MaxIv = al_wrap((Start + al_wrap((al_div(al_wrap((al_wrap((Lim - 1)) - Start)), Stp) * Stp)))),
                                    [Iv, Start, Stp, Lim, MaxIv];
                                false -> nil
                            end
                    end;
                false -> nil
            end
    end.

%% Scan all instructions in `lset` using a fail-closed pure allowlist + exact `i32` load/store collection.
%% Marks any `(base, off)` slot in `bad-m` if any load has facts/attrs or any store stores a non-`i32` var/has attrs!
% local
% -spec xa_air_r4sp_scan_lset_insts(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r4sp_scan_lset_insts(Iv, I, N, Vt, Lds, Sts, BadM) ->
    case (I >= N) of
        true -> [true, Lds, Sts, BadM];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case al_truthy(xa_air_r4sp_pure_op_p(Op)) of
                true -> xa_air_r4sp_scan_lset_insts(Iv, al_wrap((I + 1)), N, Vt, Lds, Sts, BadM);
                false -> case ((Op =:= "l.loadx") orelse (Op =:= "l.storex")) of
                    true -> xa_air_r4sp_scan_lset_insts(Iv, al_wrap((I + 1)), N, Vt, Lds, Sts, BadM);
                    false -> case ((Op =:= "l.load") andalso
                        (xa_list_len(As) =:= 3) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                        (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(2, As))))) of
                        true -> K = (xa_air_v_op_arg1(al_nth(1, As)) ++ (":" ++ al_str(xa_air_v_op_arg1(al_nth(2, As))))),
                        OkLd = (al_null(xa_air_inst_facts(Ins)) andalso
                            al_null(xa_air_inst_attrs(Ins)) andalso
                            (not al_null(xa_air_r4_one_dst(Ins)))),
                        xa_air_r4sp_scan_lset_insts(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            Vt,
                            al_put(Lds, K, al_cons(xa_air_v_op_arg1(al_nth(1, As)), xa_air_v_op_arg1(al_nth(2, As)))),
                            Sts,
                            case al_truthy(OkLd) of
                                true -> BadM;
                                false -> al_put(BadM, K, true)
                            end
                        );
                        false -> case ((Op =:= "l.store") andalso
                            (xa_list_len(As) =:= 4) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                            (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                            (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(2, As))))) of
                            true -> K_1 = (xa_air_v_op_arg1(al_nth(1, As)) ++ (":" ++ al_str(xa_air_v_op_arg1(al_nth(2, As))))),
                            Vop = al_nth(3, As),
                            OkSt = (al_null(xa_air_inst_attrs(Ins)) andalso
                                (xa_air_v_op_tag(Vop) =:= var) andalso
                                (al_str(xa_air_v_op_type(Vop, Vt)) =:= "i32")),
                            xa_air_r4sp_scan_lset_insts(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                Vt,
                                Lds,
                                al_put(Sts, K_1, al_cons(xa_air_v_op_arg1(al_nth(1, As)), xa_air_v_op_arg1(al_nth(2, As)))),
                                case al_truthy(OkSt) of
                                    true -> BadM;
                                    false -> al_put(BadM, K_1, true)
                                end
                            );
                            false -> case ((Op =:= "l.load") orelse (Op =:= "l.store")) of
                                true -> xa_air_r4sp_scan_lset_insts(Iv, al_wrap((I + 1)), N, Vt, Lds, Sts, BadM);
                                false -> [nil, Lds, Sts, BadM]
                            end
                        end
                    end
                end
            end
    end.

% local
xa_air_r4sp_has_swarm_p(Ops) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case (xa_air_v_op_tag(al_car(Ops)) =:= 'sw-arm') of
            true -> true;
            false -> xa_air_r4sp_has_swarm_p(al_cdr(Ops))
        end
    end.

% local
% -spec xa_air_r4sp_scan_lset(any(), list(), any(), any(), any(), any()) -> any().
xa_air_r4sp_scan_lset(Bids, Blocks, Vt, Lds, Sts, BadM) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> [true, Lds, Sts, BadM];
        false ->
            Blk = al_at(Blocks, al_car(Bids)),
            Tm = xa_air_blk_term(Blk),
            Iv = xa_air_blk_insts(Blk),
            case (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) orelse
                ((not (Tm =:= nil orelse Tm =:= [])) andalso
                    al_truthy(xa_air_r4sp_has_swarm_p(xa_air_term_args(Tm))))) of
                true -> [nil, Lds, Sts, BadM];
                false ->
                    R = xa_air_r4sp_scan_lset_insts(Iv, 0, al_len(Iv), Vt, Lds, Sts, BadM),
                    case (not al_truthy(al_nth(0, R))) of
                        true -> R;
                        false -> xa_air_r4sp_scan_lset(al_cdr(Bids), Blocks, Vt, al_nth(1, R), al_nth(2, R), al_nth(3, R))
                    end
            end
    end.

%% Resolve operand `op` transitively through `sub-m` so `sub-m` never holds multi-hop chains to deleted SSA defs.
% local
% -spec xa_air_r4_resolve_sub(any(), any(), integer()) -> any().
xa_air_r4_resolve_sub(Op, SubM, Fuel) ->
    case ((Fuel =< 0) orelse (not (xa_air_v_op_tag(Op) =:= var))) of
        true -> Op;
        false ->
            V = xa_air_v_op_arg1(Op),
            case maps:is_key(V, SubM) of
                true -> xa_air_r4_resolve_sub(maps:get(V, SubM, nil), SubM, al_wrap((Fuel - 1)));
                false -> Op
            end
    end.

%% Filter `rpo` to members of `lset` so loop blocks are always visited in strict RPO (dominator) order.
% local
xa_air_r4sp_rpo_in_lset(Rpo, Lset, Acc) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> lists:reverse(Acc);
        false -> case maps:is_key(al_car(Rpo), Lset) of
            true -> xa_air_r4sp_rpo_in_lset(al_cdr(Rpo), Lset, al_cons(al_car(Rpo), Acc));
            false -> xa_air_r4sp_rpo_in_lset(al_cdr(Rpo), Lset, Acc)
        end
    end.

%% True when `[lo, hi)` lies strictly inside `i32-vec` param `base`'s proven `(len-is L)` payload `[11, 11 + 4*L)`.
% local
% -spec xa_air_r4_i32vec_range_inbounds_p(any(), any(), integer(), integer()) -> any().
xa_air_r4_i32vec_range_inbounds_p(Fn, Base, Lo, Hi) ->
    Inf = xa_air_r4_param_i32vec_info(xa_air_fn_params(Fn), Base),
    case al_truthy(al_car(Inf)) of
        true ->
            ((al_cdr(Inf) > 0) andalso
                (Lo >= 11) andalso
                (Lo =< Hi) andalso
                (Hi =< al_wrap((11 + al_wrap((4 * al_cdr(Inf)))))));
        false -> nil
    end.

%% Verify `(base, K)` is provably disjoint from EVERY other memory instruction in `lset`, AND every memory instruction
%% in `lset` has zero attributes (non-volatile) and lies strictly within proven `(len-is L)` bounds (non-trapping!).
% local
% -spec xa_air_r4sp_slot_disj_insts(any(), list(), integer(), integer(), any(), integer(), any()) -> any().
xa_air_r4sp_slot_disj_insts(Fn, Iv, I, N, Base, K, IvInfo) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case ((Op =:= "l.load") orelse (Op =:= "l.store")) of
                true -> case (al_null(xa_air_inst_attrs(Ins)) andalso
                    (xa_list_len(As) >= 3) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                    (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(2, As)))) andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) =:= Base)) of
                    true ->
                        Ty = al_str(xa_air_v_op_arg1(al_nth(0, As))),
                        O2 = xa_air_v_op_arg1(al_nth(2, As)),
                        Sz2 = case (Ty =:= "i32") of
                            true -> 4;
                            false -> case (Ty =:= "i64") of
                                true -> 8;
                                false -> case (Ty =:= "f64") of
                                    true -> 8;
                                    false -> case (Ty =:= "val") of
                                        true -> 8;
                                        false -> 0
                                    end
                                end
                            end
                        end,
                        Ib = case ((Op =:= "l.load") andalso (O2 =:= 3) andalso (Sz2 =:= 8)) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xa_air_r4_i32vec_range_inbounds_p(Fn, Base, O2, al_wrap((O2 + Sz2)))
                        end,
                        case ((Sz2 > 0) andalso
                            (O2 >= 0) andalso
                            (O2 =< 1048576) andalso
                            al_truthy(Ib) andalso
                            (((Ty =:= "i32") andalso (O2 =:= K)) orelse
                                (al_wrap((O2 + Sz2)) =< K) orelse
                                (al_wrap((K + 4)) =< O2))) of
                            true -> xa_air_r4sp_slot_disj_insts(Fn, Iv, al_wrap((I + 1)), N, Base, K, IvInfo);
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case ((Op =:= "l.loadx") orelse (Op =:= "l.storex")) of
                    true -> case (al_null(xa_air_inst_attrs(Ins)) andalso
                        (not (IvInfo =:= nil orelse IvInfo =:= [])) andalso
                        (xa_list_len(As) >= 5) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                        (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) =:= Base) andalso
                        (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(2, As)) =:= al_nth(0, IvInfo)) andalso
                        (xa_air_v_op_tag(al_nth(3, As)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(3, As)) =:= 4) andalso
                        (xa_air_v_op_tag(al_nth(4, As)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(4, As))))) of
                        true ->
                            Off = xa_air_v_op_arg1(al_nth(4, As)),
                            case ((Off < 0) orelse (Off > 1048576)) of
                                true -> nil;
                                false ->
                                    LoB = al_wrap((Off + al_wrap((4 * al_nth(1, IvInfo))))),
                                    HiB = al_wrap((Off + al_wrap((al_wrap((4 * al_nth(4, IvInfo))) + 4)))),
                                    case (al_truthy(xa_air_r4_i32vec_range_inbounds_p(Fn, Base, LoB, HiB)) andalso
                                        ((al_wrap((K + 4)) =< LoB) orelse (HiB =< K))) of
                                        true -> xa_air_r4sp_slot_disj_insts(Fn, Iv, al_wrap((I + 1)), N, Base, K, IvInfo);
                                        false -> nil
                                    end
                            end;
                        false -> nil
                    end;
                    false -> xa_air_r4sp_slot_disj_insts(Fn, Iv, al_wrap((I + 1)), N, Base, K, IvInfo)
                end
            end
    end.

% local
% -spec xa_air_r4sp_slot_disj_blks(any(), any(), list(), any(), integer(), any()) -> any().
xa_air_r4sp_slot_disj_blks(Fn, Bids, Blocks, Base, K, IvInfo) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> true;
        false ->
            Iv = xa_air_blk_insts(al_at(Blocks, al_car(Bids))),
            case al_truthy(xa_air_r4sp_slot_disj_insts(Fn, Iv, 0, al_len(Iv), Base, K, IvInfo)) of
                true -> xa_air_r4sp_slot_disj_blks(Fn, al_cdr(Bids), Blocks, Base, K, IvInfo);
                false -> nil
            end
    end.

% local
% -spec xa_air_r4sp_pick_slot(any(), any(), any(), any(), any(), list(), any(), integer(), any(), any(), integer(), any()) -> any().
xa_air_r4sp_pick_slot(Fn, Ks, Sts, BadM, Bids, Blocks, IvInfo, Hbid, HpsM, Idom, Nb, DefBlkM) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false ->
            K = al_car(Ks),
            case ((not maps:is_key(K, Sts)) orelse maps:is_key(K, BadM)) of
                true ->
                    xa_air_r4sp_pick_slot(
                        Fn,
                        al_cdr(Ks),
                        Sts,
                        BadM,
                        Bids,
                        Blocks,
                        IvInfo,
                        Hbid,
                        HpsM,
                        Idom,
                        Nb,
                        DefBlkM
                    );
                false ->
                    Pr = maps:get(K, Sts, nil),
                    Base = al_car(Pr),
                    Off = al_cdr(Pr),
                    Db = maps:get(Base, DefBlkM, nil),
                    case (al_truthy(xa_air_r4_i32vec_inbounds_p(Fn, Base, Off)) andalso
                        (not maps:is_key(Base, HpsM)) andalso
                        ((Db =:= nil orelse Db =:= []) orelse
                            ((not (Db =:= Hbid)) andalso al_truthy(xa_air_r1_dom_p(Db, Hbid, Idom, Nb)))) andalso
                        al_truthy(xa_air_r4sp_slot_disj_blks(Fn, Bids, Blocks, Base, Off, IvInfo))) of
                        true -> Pr;
                        false ->
                            xa_air_r4sp_pick_slot(
                                Fn,
                                al_cdr(Ks),
                                Sts,
                                BadM,
                                Bids,
                                Blocks,
                                IvInfo,
                                Hbid,
                                HpsM,
                                Idom,
                                Nb,
                                DefBlkM
                            )
                    end
            end
    end.

%% Rewrite instructions of one loop block `b` promoting `(base, off)` from SSA var `cur` (transitively resolving `sub-m`!).
% local
% -spec xa_air_r4sp_rw_loop_insts(list(), integer(), integer(), any(), integer(), any(), any(), any()) -> any().
xa_air_r4sp_rw_loop_insts(Iv, I, N, Base, Off, Cur, SubM, Acc) ->
    case (I >= N) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), Cur, SubM];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((Op =:= "l.load") andalso
                (not (D =:= nil orelse D =:= [])) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                (xa_list_len(As) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= Base) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, As)) =:= Off)) of
                true -> xa_air_r4sp_rw_loop_insts(
                    Iv,
                    al_wrap((I + 1)),
                    N,
                    Base,
                    Off,
                    Cur,
                    al_put(SubM, D, xa_air_r4_resolve_sub(Cur, SubM, 16)),
                    Acc
                );
                false -> case ((Op =:= "l.store") andalso
                    (xa_list_len(As) =:= 4) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                    (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) =:= Base) andalso
                    (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(2, As)) =:= Off)) of
                    true -> V1 = xa_air_r4_resolve_sub(al_nth(3, As), SubM, 16),
                    xa_air_r4sp_rw_loop_insts(Iv, al_wrap((I + 1)), N, Base, Off, V1, SubM, Acc);
                    false -> xa_air_r4sp_rw_loop_insts(Iv, al_wrap((I + 1)), N, Base, Off, Cur, SubM, al_cons(Ins, Acc))
                end
            end
    end.

%% Rewrite outgoing `blk-ref` args of a block in `lset`: append `cur` for targets inside `lset`; for EVERY exit target
%% outside `lset`, route through a guarded trampoline `(br (l.ne cur v-init) wb-do orig-exit)` so non-storing runs
%% perform ZERO memory writes while storing runs ALWAYS flush `cur` before exit (including trap/unreachable exits!).
% local
% -spec xa_air_r4sp_rw_targs(any(), any(), list(), any(), any(), any(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r4sp_rw_targs(Ops, Lset, Blocks, Bi, Vt, Base, Off, Cur, VInit, Taken, Vtaken, Extra, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> [lists:reverse(Acc), Taken, Vtaken, Extra];
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case (not (Tg =:= 'blk-ref')) of
                true ->
                    xa_air_r4sp_rw_targs(
                        al_cdr(Ops),
                        Lset,
                        Blocks,
                        Bi,
                        Vt,
                        Base,
                        Off,
                        Cur,
                        VInit,
                        Taken,
                        Vtaken,
                        Extra,
                        al_cons(A, Acc)
                    );
                false ->
                    Tnm = al_str(xa_air_v_op_arg1(A)),
                    Tid = maps:get(Tnm, Bi, nil),
                    case ((not (Tid =:= nil orelse Tid =:= [])) andalso maps:is_key(Tid, Lset)) of
                        true -> xa_air_r4sp_rw_targs(
                            al_cdr(Ops),
                            Lset,
                            Blocks,
                            Bi,
                            Vt,
                            Base,
                            Off,
                            Cur,
                            VInit,
                            Taken,
                            Vtaken,
                            Extra,
                            al_cons(['blk-ref', Tnm, xa_append_fast(xa_air_v_op_arg2(A), [Cur])], Acc)
                        );
                        false -> K = xa_list_len(Extra),
                        Gnm = xa_air_opt_loop_fresh_blk("_r4wg_", "", K, Bi, Taken),
                        Tk1 = al_put(Taken, Gnm, true),
                        Wnm = xa_air_opt_loop_fresh_blk("_r4wb_", "", K, Bi, Tk1),
                        Tk2 = al_put(Tk1, Wnm, true),
                        Cnm = xa_air_opt_loop_fresh_blk("_r4wc_", "", K, Vt, Vtaken),
                        Vt1 = al_put(Vtaken, Cnm, true),
                        CmpIns = xa_air_mk_inst([[Cnm, "b1"]], "l.ne", [Cur, [var, VInit]], nil, nil, nil),
                        GBlk = xa_air_mk_blk(
                            -1,
                            Gnm,
                            nil,
                            xa_air_list_to_vec([CmpIns]),
                            xa_air_mk_term("br", [[var, Cnm], ['blk-ref', Wnm, nil], A], nil, nil),
                            nil
                        ),
                        WbIns = xa_air_mk_inst(
                            nil,
                            "l.store",
                            [['imm-type', "i32"], [var, Base], ['imm-i', Off], Cur],
                            nil,
                            nil,
                            nil
                        ),
                        WbBlk = xa_air_mk_blk(-1, Wnm, nil, xa_air_list_to_vec([WbIns]), xa_air_mk_term("jump", [A], nil, nil), nil),
                        xa_air_r4sp_rw_targs(
                            al_cdr(Ops),
                            Lset,
                            Blocks,
                            Bi,
                            Vt,
                            Base,
                            Off,
                            Cur,
                            VInit,
                            Tk2,
                            Vt1,
                            [WbBlk | al_cons(GBlk, Extra)],
                            al_cons(['blk-ref', Gnm, nil], Acc)
                        )
                    end
            end
    end.

% local
xa_air_r4sp_build_pnames(Bids, Vt, Taken, Acc) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> al_cons(Acc, Taken);
        false ->
            B = al_car(Bids),
            Vnm = xa_air_opt_loop_fresh_blk("_r4sp_", "", B, Vt, Taken),
            xa_air_r4sp_build_pnames(al_cdr(Bids), Vt, al_put(Taken, Vnm, true), al_put(Acc, B, Vnm))
    end.

% local
% -spec xa_air_r4sp_rw_all_loop(any(), list(), any(), any(), any(), any(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r4sp_rw_all_loop(Bids, Blocks, Bi, Vt, Lset, Base, Off, PnmM, VInit, Edits, SubM, Taken, Vtaken, Extra) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> [Edits, SubM, Extra];
        false ->
            B = al_car(Bids),
            Blk = al_at(Blocks, B),
            Vnm = maps:get(B, PnmM, nil),
            R1 = xa_air_r4sp_rw_loop_insts(
                xa_air_blk_insts(Blk),
                0,
                al_len(xa_air_blk_insts(Blk)),
                Base,
                Off,
                [var, Vnm],
                SubM,
                nil
            ),
            Tm = xa_air_blk_term(Blk),
            R2 = case (Tm =:= nil orelse Tm =:= []) of
                true -> [nil, Taken, Vtaken, Extra];
                false ->
                    xa_air_r4sp_rw_targs(
                        xa_air_term_args(Tm),
                        Lset,
                        Blocks,
                        Bi,
                        Vt,
                        Base,
                        Off,
                        al_nth(1, R1),
                        VInit,
                        Taken,
                        Vtaken,
                        Extra,
                        nil
                    )
            end,
            Tm1 = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_mk_term(xa_air_term_op(Tm), al_nth(0, R2), xa_air_term_src(Tm), xa_air_term_attrs(Tm))
            end,
            Nbk = xa_air_mk_blk(
                B,
                xa_air_blk_name(Blk),
                xa_append_fast(xa_air_blk_params(Blk), [[Vnm, "i32"]]),
                al_nth(0, R1),
                Tm1,
                xa_air_blk_attrs(Blk)
            ),
            xa_air_r4sp_rw_all_loop(
                al_cdr(Bids),
                Blocks,
                Bi,
                Vt,
                Lset,
                Base,
                Off,
                PnmM,
                VInit,
                al_put(Edits, B, Nbk),
                al_nth(2, R1),
                al_nth(1, R2),
                al_nth(2, R2),
                al_nth(3, R2)
            )
    end.

% local
% -spec xa_air_r4sp_try_hdr(any(), list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r4sp_try_hdr(Fn, Blocks, Hbid, Nb, Bi, Rpo, PredsM, Idom, DefM, DefBlkM, InstTgts) ->
    Hblk = al_at(Blocks, Hbid),
    Hat = xa_air_blk_attrs(Hblk),
    Ps = maps:get(Hbid, PredsM, nil),
    case ((not al_truthy(xa_air_v_has_attr_p(Hat, "loop-header"))) orelse
        al_truthy(xa_air_v_has_attr_p(Hat, "handler")) orelse
        maps:is_key(al_str(xa_air_blk_name(Hblk)), InstTgts) orelse
        (xa_list_len(Ps) < 2)) of
        true -> nil;
        false ->
            Pres = xa_air_r4sp_preheaders(Ps, Hbid, Idom, Nb, nil),
            Bes = xa_air_r4sp_backedges(Ps, Hbid, Idom, Nb, nil),
            case ((not (xa_list_len(Pres) =:= 1)) orelse (Bes =:= nil orelse Bes =:= [])) of
                true -> nil;
                false ->
                    Pre = al_car(Pres),
                    Pblk = al_at(Blocks, Pre),
                    Ptm = xa_air_blk_term(Pblk),
                    Lset = xa_air_r4sp_loop_blks(Bes, Hbid, PredsM, al_put(#{}, Hbid, true)),
                    Bids = xa_air_r4sp_rpo_in_lset(Rpo, Lset, nil),
                    case ((Ptm =:= nil orelse Ptm =:= []) orelse
                        (not (al_str(xa_air_term_op(Ptm)) =:= "jump")) orelse
                        maps:is_key(Pre, Lset) orelse
                        maps:is_key(0, Lset) orelse
                        (xa_list_len(Bids) > 48) orelse
                        (not al_truthy(xa_air_r4sp_reducible_p(Bids, Hbid, Lset, PredsM, Idom, Nb)))) of
                        true -> nil;
                        false ->
                            IvInfo = xa_air_r4sp_match_iv(Hblk, Pblk, Hbid, Bes, Lset, Bi, Blocks, DefM),
                            Sc = case (IvInfo =:= nil orelse IvInfo =:= []) of
                                true -> nil;
                                false -> xa_air_r4sp_scan_lset(Bids, Blocks, xa_air_fn_valtbl(Fn), #{}, #{}, #{})
                            end,
                            case ((Sc =:= nil orelse Sc =:= []) orelse (not al_truthy(al_nth(0, Sc)))) of
                                true -> nil;
                                false ->
                                    HpsM = xa_air_opt_loop_dset(xa_air_blk_params(Hblk), #{}),
                                    Slot = xa_air_r4sp_pick_slot(
                                        Fn,
                                        maps:keys(al_nth(1, Sc)),
                                        al_nth(2, Sc),
                                        al_nth(3, Sc),
                                        Bids,
                                        Blocks,
                                        IvInfo,
                                        Hbid,
                                        HpsM,
                                        Idom,
                                        Nb,
                                        DefBlkM
                                    ),
                                    case (Slot =:= nil orelse Slot =:= []) of
                                        true -> nil;
                                        false -> [Hbid, Pre, Lset, Bids, al_car(Slot), al_cdr(Slot)]
                                    end
                            end
                    end
            end
    end.

% local
% -spec xa_air_r4sp_find(any(), list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r4sp_find(Fn, Blocks, B, Nb, Bi, Rpo, PredsM, Idom, DefM, DefBlkM, InstTgts) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Hit = xa_air_r4sp_try_hdr(Fn, Blocks, B, Nb, Bi, Rpo, PredsM, Idom, DefM, DefBlkM, InstTgts),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> Hit;
                false -> xa_air_r4sp_find(Fn, Blocks, al_wrap((B + 1)), Nb, Bi, Rpo, PredsM, Idom, DefM, DefBlkM, InstTgts)
            end
    end.

% local
% -spec xa_air_r4sp_def_blks(list(), integer(), integer(), any()) -> any().
xa_air_r4sp_def_blks(Blocks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            M1 = xa_air_r4sp_db_params(xa_air_blk_params(Blk), B, M),
            xa_air_r4sp_def_blks(Blocks, al_wrap((B + 1)), Nb, xa_air_r4sp_db_insts(Iv, 0, al_len(Iv), B, M1))
    end.

% local
% -spec xa_air_r4sp_db_params(any(), integer(), any()) -> any().
xa_air_r4sp_db_params(Ps, B, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false -> xa_air_r4sp_db_params(al_cdr(Ps), B, al_put(M, xa_air_v_param_name(al_car(Ps)), B))
    end.

% local
% -spec xa_air_r4sp_db_insts(list(), integer(), integer(), integer(), any()) -> any().
xa_air_r4sp_db_insts(Iv, I, N, B, M) ->
    case (I >= N) of
        true -> M;
        false ->
            D = xa_air_r4_one_dst(al_at(Iv, I)),
            xa_air_r4sp_db_insts(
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

xa_air_opt_r4_promote_loop_slot_fn(Fn) ->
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
                    Pri = xa_air_opt_blks_pri(Blks, Bi),
                    PredsM = al_nth(0, Pri),
                    Rpo = al_nth(1, Pri),
                    Idom = al_nth(2, Pri),
                    case (not (xa_list_len(Rpo) =:= Nb)) of
                        true -> Fn;
                        false ->
                            DefM = al_nth(0, xa_air_r1_scan_blks(Blks, 0, Nb, #{}, #{}, #{}, #{})),
                            DbM = xa_air_r4sp_def_blks(Blks, 0, Nb, #{}),
                            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                            Hit = xa_air_r4sp_find(Fn, Blks, 0, Nb, Bi, Rpo, PredsM, Idom, DefM, DbM, It),
                            case (Hit =:= nil orelse Hit =:= []) of
                                true -> Fn;
                                false ->
                                    Hbid = al_nth(0, Hit),
                                    Pre = al_nth(1, Hit),
                                    Lset = al_nth(2, Hit),
                                    Bids = al_nth(3, Hit),
                                    Base = al_nth(4, Hit),
                                    Off = al_nth(5, Hit),
                                    Pnr = xa_air_r4sp_build_pnames(Bids, Vt, #{}, #{}),
                                    PnmM = al_car(Pnr),
                                    VInit = xa_air_opt_loop_fresh_blk("_r4si_", "", Hbid, Vt, al_cdr(Pnr)),
                                    Vt0 = al_put(al_cdr(Pnr), VInit, true),
                                    R = xa_air_r4sp_rw_all_loop(Bids, Blks, Bi, Vt, Lset, Base, Off, PnmM, VInit, #{}, #{}, #{}, Vt0, nil),
                                    SubM = al_nth(1, R),
                                    case ((al_len(SubM) > 0) andalso (not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, SubM)))) of
                                        true -> Fn;
                                        false ->
                                            Pblk = al_at(Blks, Pre),
                                            Piv = xa_air_blk_insts(Pblk),
                                            Ptm = xa_air_blk_term(Pblk),
                                            Pbref = al_car(xa_air_term_args(Ptm)),
                                            LdInit = xa_air_mk_inst(
                                                [[VInit, "i32"]],
                                                "l.load",
                                                [['imm-type', "i32"], [var, Base], ['imm-i', Off]],
                                                nil,
                                                nil,
                                                nil
                                            ),
                                            Piv1 = xa_air_list_to_vec(xa_append_fast(lists:reverse(xa_air_opt_gvn_prefix(Piv, 0, al_len(Piv), nil)), [LdInit])),
                                            Ptm1 = xa_air_mk_term(
                                                "jump",
                                                [
                                                    [
                                                        'blk-ref',
                                                        al_str(xa_air_v_op_arg1(Pbref)),
                                                        xa_append_fast(xa_air_v_op_arg2(Pbref), [[var, VInit]])
                                                    ]
                                                ],
                                                xa_air_term_src(Ptm),
                                                xa_air_term_attrs(Ptm)
                                            ),
                                            Npblk = xa_air_mk_blk(
                                                Pre,
                                                xa_air_blk_name(Pblk),
                                                xa_air_blk_params(Pblk),
                                                Piv1,
                                                Ptm1,
                                                xa_air_blk_attrs(Pblk)
                                            ),
                                            Ed1 = al_put(al_nth(0, R), Pre, Npblk),
                                            B1 = xa_air_r2_apply_edits(Blks, 0, Nb, Ed1, nil),
                                            B2 = xa_air_opt_l_append_blks(B1, 0, Nb, lists:reverse(al_nth(2, R)), nil),
                                            B3 = case (al_len(SubM) =:= 0) of
                                                true -> B2;
                                                false -> xa_air_r4ss_sub_blks(B2, 0, al_len(B2), SubM, nil)
                                            end,
                                            xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, B3))
                                    end
                            end
                    end
            end
    end.

%% Walk single-entry subgraph rooted at `tid`, stopping at `mid` and shared trap/unreachable blocks (rejecting any
%% `handler` or `inst-tgts` block inside `tset` so `tid` strictly dominates every exit into `mid`!).
% local
% -spec xa_air_r4jp_sub(any(), integer(), integer(), list(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_r4jp_sub(Wl, Mid, Jid, Blocks, Bi, InstTgts, Tset, Exits, Traps, Fuel) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> [true, Tset, Exits, Traps];
        false -> case (Fuel =< 0) of
            true -> [nil, Tset, Exits, Traps];
            false -> B = al_car(Wl),
            case (B =:= Mid) of
                true -> xa_air_r4jp_sub(al_cdr(Wl), Mid, Jid, Blocks, Bi, InstTgts, Tset, Exits, Traps, Fuel);
                false -> case (B =:= Jid) of
                    true -> [nil, Tset, Exits, Traps];
                    false -> case (maps:is_key(B, Tset) orelse maps:is_key(B, Traps)) of
                        true -> xa_air_r4jp_sub(al_cdr(Wl), Mid, Jid, Blocks, Bi, InstTgts, Tset, Exits, Traps, Fuel);
                        false -> Blk = al_at(Blocks, B),
                        Tm = xa_air_blk_term(Blk),
                        Top = case (Tm =:= nil orelse Tm =:= []) of
                            true -> "";
                            false -> al_str(xa_air_term_op(Tm))
                        end,
                        case (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) orelse
                            maps:is_key(al_str(xa_air_blk_name(Blk)), InstTgts)) of
                            true -> [nil, Tset, Exits, Traps];
                            false -> case ((Top =:= "trap") orelse (Top =:= "unreachable")) of
                                true -> xa_air_r4jp_sub(
                                    al_cdr(Wl),
                                    Mid,
                                    Jid,
                                    Blocks,
                                    Bi,
                                    InstTgts,
                                    Tset,
                                    Exits,
                                    al_put(Traps, B, true),
                                    al_wrap((Fuel - 1))
                                );
                                false -> case ((Top =:= "ret") orelse
                                    (Top =:= "tailcall") orelse
                                    (Top =:= "tailcall.ind") orelse
                                    (Tm =:= nil orelse Tm =:= []) orelse
                                    al_truthy(xa_air_r4sp_has_swarm_p(xa_air_term_args(Tm)))) of
                                    true -> [nil, Tset, Exits, Traps];
                                    false -> Tgs = xa_air_r2eq_targs(xa_air_term_args(Tm), Bi, nil),
                                    HitsM = xa_air_r4jp_mem_i(Tgs, Mid),
                                    xa_air_r4jp_sub(
                                        xa_rev_prepend(Tgs, al_cdr(Wl)),
                                        Mid,
                                        Jid,
                                        Blocks,
                                        Bi,
                                        InstTgts,
                                        al_put(Tset, B, true),
                                        case al_truthy(HitsM) of
                                            true -> al_put(Exits, B, true);
                                            false -> Exits
                                        end,
                                        Traps,
                                        al_wrap((Fuel - 1))
                                    )
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

% local
% -spec xa_air_r4jp_mem_i(any(), integer()) -> any().
xa_air_r4jp_mem_i(Xs, V) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= V) of
            true -> true;
            false -> xa_air_r4jp_mem_i(al_cdr(Xs), V)
        end
    end.

% local
% -spec xa_air_r4jp_preds_ok(any(), integer(), any(), any()) -> any().
xa_air_r4jp_preds_ok(Bids, Jid, Tset, PredsM) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> true;
        false ->
            case al_truthy(xa_air_r4jp_ps_in(maps:get(al_car(Bids), PredsM, nil), Jid, Tset)) of
                true -> xa_air_r4jp_preds_ok(al_cdr(Bids), Jid, Tset, PredsM);
                false -> nil
            end
    end.

% local
% -spec xa_air_r4jp_ps_in(any(), integer(), any()) -> any().
xa_air_r4jp_ps_in(Ps, Jid, Tset) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case ((al_car(Ps) =:= Jid) orelse maps:is_key(al_car(Ps), Tset)) of
            true -> xa_air_r4jp_ps_in(al_cdr(Ps), Jid, Tset);
            false -> nil
        end
    end.

% local
% -spec xa_air_r4jp_uses_in_p(any(), list(), any()) -> any().
xa_air_r4jp_uses_in_p(Bids, Blocks, V) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, al_car(Bids)),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            U0 = xa_air_r4jp_iv_uses(Iv, 0, al_len(Iv), V),
            U1 = case al_truthy(U0) of
                true -> true;
                false ->
                    case (Tm =:= nil orelse Tm =:= []) of
                        true -> nil;
                        false -> maps:is_key(V, xa_air_r4_collect_vars_ops(xa_air_term_args(Tm), #{}))
                    end
            end,
            case al_truthy(U1) of
                true -> true;
                false -> xa_air_r4jp_uses_in_p(al_cdr(Bids), Blocks, V)
            end
    end.

% local
% -spec xa_air_r4jp_iv_uses(list(), integer(), integer(), any()) -> any().
xa_air_r4jp_iv_uses(Iv, I, N, V) ->
    case (I >= N) of
        true -> nil;
        false ->
            case maps:is_key(V, xa_air_r4_inst_vars(al_at(Iv, I), #{})) of
                true -> true;
                false -> xa_air_r4jp_iv_uses(Iv, al_wrap((I + 1)), N, V)
            end
    end.

% local
% -spec xa_air_r4jp_uses_dom_by_m(list(), integer(), integer(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r4jp_uses_dom_by_m(Blocks, B, Nb, Jid, Mid, Tset, Idom, V) ->
    case (B >= Nb) of
        true -> true;
        false ->
            case ((B =:= Jid) orelse
                maps:is_key(B, Tset) orelse
                (not al_truthy(xa_air_r4jp_uses_in_p([B], Blocks, V)))) of
                true -> xa_air_r4jp_uses_dom_by_m(Blocks, al_wrap((B + 1)), Nb, Jid, Mid, Tset, Idom, V);
                false ->
                    case al_truthy(xa_air_r1_dom_p(Mid, B, Idom, Nb)) of
                        true -> xa_air_r4jp_uses_dom_by_m(Blocks, al_wrap((B + 1)), Nb, Jid, Mid, Tset, Idom, V);
                        false -> nil
                    end
            end
    end.

% local
% -spec xa_air_r4jp_pick_param(any(), any(), list(), integer(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r4jp_pick_param(Fn, Jps, Blocks, Nb, Jid, Mid, Tset, Tbids, TrapBids, Idom, Iv) ->
    case (Jps =:= nil orelse Jps =:= []) of
        true -> nil;
        false ->
            P0 = al_car(Jps),
            P0nm = xa_air_v_param_name(P0),
            case (al_truthy(xa_air_r2u_facts_clean_p(Fn, Blocks, al_put(#{}, P0nm, true))) andalso
                (not al_truthy(xa_air_r4jp_iv_uses(Iv, 0, 1, P0nm))) andalso
                (not al_truthy(xa_air_r4jp_uses_in_p(Tbids, Blocks, P0nm))) andalso
                (not al_truthy(xa_air_r4jp_uses_in_p(TrapBids, Blocks, P0nm))) andalso
                al_truthy(xa_air_r4jp_uses_outside_p(Blocks, 0, Nb, Jid, Tset, P0nm)) andalso
                al_truthy(xa_air_r4jp_uses_dom_by_m(Blocks, 0, Nb, Jid, Mid, Tset, Idom, P0nm))) of
                true -> P0;
                false -> xa_air_r4jp_pick_param(Fn, al_cdr(Jps), Blocks, Nb, Jid, Mid, Tset, Tbids, TrapBids, Idom, Iv)
            end
    end.

% local
% -spec xa_air_r4jp_no_param_in_tset(any(), any(), list()) -> any().
xa_air_r4jp_no_param_in_tset(Jps, Tbids, Blocks) ->
    case (Jps =:= nil orelse Jps =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_r4jp_uses_in_p(Tbids, Blocks, xa_air_v_param_name(al_car(Jps)))) of
            true -> nil;
            false -> xa_air_r4jp_no_param_in_tset(al_cdr(Jps), Tbids, Blocks)
        end
    end.

% local
% -spec xa_air_r4jp_find(any(), list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r4jp_find(Fn, Blocks, Jid, Nb, Bi, PredsM, Idom, InstTgts) ->
    case (Jid >= Nb) of
        true -> nil;
        false ->
            Jblk = al_at(Blocks, Jid),
            Iv = xa_air_blk_insts(Jblk),
            Tm = xa_air_blk_term(Jblk),
            Jps = xa_air_blk_params(Jblk),
            Jat = xa_air_blk_attrs(Jblk),
            case ((not (al_len(Iv) =:= 1)) orelse
                (Tm =:= nil orelse Tm =:= []) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
                (not al_null(xa_air_term_attrs(Tm))) orelse
                (Jps =:= nil orelse Jps =:= []) orelse
                (xa_list_len(Jps) > 6) orelse
                al_truthy(xa_air_v_has_attr_p(Jat, "handler")) orelse
                al_truthy(xa_air_v_has_attr_p(Jat, "loop-header")) orelse
                maps:is_key(al_str(xa_air_blk_name(Jblk)), InstTgts)) of
                true -> xa_air_r4jp_find(Fn, Blocks, al_wrap((Jid + 1)), Nb, Bi, PredsM, Idom, InstTgts);
                false ->
                    Ci = al_at(Iv, 0),
                    Tas = xa_air_term_args(Tm),
                    case (not ((al_str(xa_air_inst_op(Ci)) =:= "l.eq") andalso
                        (xa_list_len(Tas) >= 3) andalso
                        (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                        (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref'))) of
                        true -> xa_air_r4jp_find(Fn, Blocks, al_wrap((Jid + 1)), Nb, Bi, PredsM, Idom, InstTgts);
                        false ->
                            Tid = maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil),
                            Mid = maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil),
                            case ((Tid =:= nil orelse Tid =:= []) orelse
                                (Mid =:= nil orelse Mid =:= []) orelse
                                (Tid =:= 0) orelse
                                (Mid =:= 0) orelse
                                (Tid =:= Jid) orelse
                                (Mid =:= Jid) orelse
                                (Tid =:= Mid) orelse
                                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, Tid)), "loop-header")) orelse
                                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, Tid)), "handler")) orelse
                                maps:is_key(al_str(xa_air_blk_name(al_at(Blocks, Tid))), InstTgts) orelse
                                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, Mid)), "loop-header")) orelse
                                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, Mid)), "handler")) orelse
                                maps:is_key(al_str(xa_air_blk_name(al_at(Blocks, Mid))), InstTgts)) of
                                true -> xa_air_r4jp_find(Fn, Blocks, al_wrap((Jid + 1)), Nb, Bi, PredsM, Idom, InstTgts);
                                false ->
                                    Sr = xa_air_r4jp_sub([Tid], Mid, Jid, Blocks, Bi, InstTgts, #{}, #{}, #{}, 14),
                                    Tset = al_nth(1, Sr),
                                    Tbids = maps:keys(Tset),
                                    TrapBids = maps:keys(al_nth(3, Sr)),
                                    P0 = case (al_truthy(al_nth(0, Sr)) andalso
                                        (xa_list_len(Tbids) > 0) andalso
                                        (xa_list_len(Tbids) =< 8) andalso
                                        (maps:get(Tid, PredsM, nil) =:= [Jid]) andalso
                                        al_truthy(xa_air_r4jp_preds_ok(Tbids, Jid, Tset, PredsM)) andalso
                                        al_truthy(xa_air_r4jp_preds_ok([Mid], Jid, Tset, PredsM)) andalso
                                        al_truthy(xa_air_r4jp_no_param_in_tset(Jps, Tbids, Blocks))) of
                                        true -> xa_air_r4jp_pick_param(Fn, Jps, Blocks, Nb, Jid, Mid, Tset, Tbids, TrapBids, Idom, Iv);
                                        false -> nil
                                    end,
                                    case (not (P0 =:= nil orelse P0 =:= [])) of
                                        true -> [Jid, Tid, Mid, P0, Tset, al_nth(2, Sr)];
                                        false -> xa_air_r4jp_find(Fn, Blocks, al_wrap((Jid + 1)), Nb, Bi, PredsM, Idom, InstTgts)
                                    end
                            end
                    end
            end
    end.

% local
% -spec xa_air_r4jp_uses_outside_p(list(), integer(), integer(), integer(), any(), any()) -> any().
xa_air_r4jp_uses_outside_p(Blocks, B, Nb, Jid, Tset, V) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            case ((B =:= Jid) orelse maps:is_key(B, Tset)) of
                true -> xa_air_r4jp_uses_outside_p(Blocks, al_wrap((B + 1)), Nb, Jid, Tset, V);
                false ->
                    case al_truthy(xa_air_r4jp_uses_in_p([B], Blocks, V)) of
                        true -> true;
                        false -> xa_air_r4jp_uses_outside_p(Blocks, al_wrap((B + 1)), Nb, Jid, Tset, V)
                    end
            end
    end.

% local
xa_air_r4jp_append_edge_arg(Ops, Tnm, Arg, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(A)) =:= Tnm)) of
                true -> xa_air_r4jp_append_edge_arg(
                    al_cdr(Ops),
                    Tnm,
                    Arg,
                    al_cons(['blk-ref', Tnm, xa_append_fast(xa_air_v_op_arg2(A), [Arg])], Acc)
                );
                false -> case ((Tg =:= 'sw-arm') andalso
                    (xa_air_v_op_tag(al_nth(2, A)) =:= 'blk-ref') andalso
                    (al_str(xa_air_v_op_arg1(al_nth(2, A))) =:= Tnm)) of
                    true -> xa_air_r4jp_append_edge_arg(
                        al_cdr(Ops),
                        Tnm,
                        Arg,
                        al_cons(['sw-arm', al_nth(1, A), ['blk-ref', Tnm, xa_append_fast(xa_air_v_op_arg2(al_nth(2, A)), [Arg])]], Acc)
                    );
                    false -> xa_air_r4jp_append_edge_arg(al_cdr(Ops), Tnm, Arg, al_cons(A, Acc))
                end
            end
    end.

%% Push `p0` from `J` into BOTH `T` (`pt`) and `M` (`pm`), so `p0` has ZERO uses outside `J`!
% local
% -spec xa_air_r4jp_apply(any(), list(), integer(), any(), integer()) -> any().
xa_air_r4jp_apply(Fn, Blocks, Nb, Hit, Seq) ->
    Jid = al_nth(0, Hit),
    Tid = al_nth(1, Hit),
    Mid = al_nth(2, Hit),
    P0 = al_nth(3, Hit),
    Tset = al_nth(4, Hit),
    Exits = al_nth(5, Hit),
    P0nm = xa_air_v_param_name(P0),
    P0ty = xa_air_v_param_type(P0),
    Tnm = al_str(xa_air_blk_name(al_at(Blocks, Tid))),
    Mnm = al_str(xa_air_blk_name(al_at(Blocks, Mid))),
    Vt = xa_air_fn_valtbl(Fn),
    Pm = xa_air_opt_loop_fresh_blk("_r4jpm_", "", Seq, Vt, #{}),
    Pt = xa_air_opt_loop_fresh_blk("_r4jpt_", "", Seq, Vt, al_put(#{}, Pm, true)),
    SubM = al_put(#{}, P0nm, [var, Pm]),
    xa_air_opt_rebuild_fn(
        Fn,
        xa_air_r4jp_rw_blks(
            Blocks,
            0,
            Nb,
            Jid,
            Tid,
            Mid,
            Tnm,
            Mnm,
            Tset,
            Exits,
            P0nm,
            Pt,
            Pm,
            P0ty,
            SubM,
            nil
        )
    ).

% local
% -spec xa_air_r4jp_rw_blks(list(), integer(), integer(), integer(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r4jp_rw_blks(Blocks, B, Nb, Jid, Tid, Mid, Tnm, Mnm, Tset, Exits, P0nm, Pt, Pm, P0ty, SubM, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            case (B =:= Jid) of
                true -> As1 = xa_air_r4jp_append_edge_arg(xa_air_term_args(Tm), Tnm, [var, P0nm], nil),
                As2 = xa_air_r4jp_append_edge_arg(As1, Mnm, [var, P0nm], nil),
                Tm1 = xa_air_mk_term(xa_air_term_op(Tm), As2, xa_air_term_src(Tm), xa_air_term_attrs(Tm)),
                xa_air_r4jp_rw_blks(
                    Blocks,
                    al_wrap((B + 1)),
                    Nb,
                    Jid,
                    Tid,
                    Mid,
                    Tnm,
                    Mnm,
                    Tset,
                    Exits,
                    P0nm,
                    Pt,
                    Pm,
                    P0ty,
                    SubM,
                    al_cons(xa_air_mk_blk(
                        B,
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        xa_air_blk_insts(Blk),
                        Tm1,
                        xa_air_blk_attrs(Blk)
                    ), Acc)
                );
                false -> case ((B =:= Tid) andalso maps:is_key(B, Exits)) of
                    true -> Ps1 = xa_append_fast(xa_air_blk_params(Blk), [[Pt, P0ty]]),
                    Tm1_1 = xa_air_mk_term(
                        xa_air_term_op(Tm),
                        xa_air_r4jp_append_edge_arg(xa_air_term_args(Tm), Mnm, [var, Pt], nil),
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    ),
                    xa_air_r4jp_rw_blks(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Jid,
                        Tid,
                        Mid,
                        Tnm,
                        Mnm,
                        Tset,
                        Exits,
                        P0nm,
                        Pt,
                        Pm,
                        P0ty,
                        SubM,
                        al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), Ps1, xa_air_blk_insts(Blk), Tm1_1, xa_air_blk_attrs(Blk)), Acc)
                    );
                    false -> case (B =:= Tid) of
                        true -> Ps1_1 = xa_append_fast(xa_air_blk_params(Blk), [[Pt, P0ty]]),
                        xa_air_r4jp_rw_blks(
                            Blocks,
                            al_wrap((B + 1)),
                            Nb,
                            Jid,
                            Tid,
                            Mid,
                            Tnm,
                            Mnm,
                            Tset,
                            Exits,
                            P0nm,
                            Pt,
                            Pm,
                            P0ty,
                            SubM,
                            al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), Ps1_1, xa_air_blk_insts(Blk), Tm, xa_air_blk_attrs(Blk)), Acc)
                        );
                        false -> case maps:is_key(B, Exits) of
                            true -> Tm1_2 = xa_air_mk_term(
                                xa_air_term_op(Tm),
                                xa_air_r4jp_append_edge_arg(xa_air_term_args(Tm), Mnm, [var, Pt], nil),
                                xa_air_term_src(Tm),
                                xa_air_term_attrs(Tm)
                            ),
                            xa_air_r4jp_rw_blks(
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                Jid,
                                Tid,
                                Mid,
                                Tnm,
                                Mnm,
                                Tset,
                                Exits,
                                P0nm,
                                Pt,
                                Pm,
                                P0ty,
                                SubM,
                                al_cons(xa_air_mk_blk(
                                    B,
                                    xa_air_blk_name(Blk),
                                    xa_air_blk_params(Blk),
                                    xa_air_blk_insts(Blk),
                                    Tm1_2,
                                    xa_air_blk_attrs(Blk)
                                ), Acc)
                            );
                            false -> case maps:is_key(B, Tset) of
                                true -> xa_air_r4jp_rw_blks(
                                    Blocks,
                                    al_wrap((B + 1)),
                                    Nb,
                                    Jid,
                                    Tid,
                                    Mid,
                                    Tnm,
                                    Mnm,
                                    Tset,
                                    Exits,
                                    P0nm,
                                    Pt,
                                    Pm,
                                    P0ty,
                                    SubM,
                                    al_cons(Blk, Acc)
                                );
                                false -> case (B =:= Mid) of
                                    true -> Iv1 = xa_air_r2rl_sub_insts(xa_air_blk_insts(Blk), SubM),
                                    Tm1_3 = case (Tm =:= nil orelse Tm =:= []) of
                                        true -> nil;
                                        false ->
                                            xa_air_mk_term(
                                                xa_air_term_op(Tm),
                                                xa_air_opt_subst_ops(xa_air_term_args(Tm), SubM, nil),
                                                xa_air_term_src(Tm),
                                                xa_air_term_attrs(Tm)
                                            )
                                    end,
                                    Ps1_2 = xa_append_fast(xa_air_blk_params(Blk), [[Pm, P0ty]]),
                                    xa_air_r4jp_rw_blks(
                                        Blocks,
                                        al_wrap((B + 1)),
                                        Nb,
                                        Jid,
                                        Tid,
                                        Mid,
                                        Tnm,
                                        Mnm,
                                        Tset,
                                        Exits,
                                        P0nm,
                                        Pt,
                                        Pm,
                                        P0ty,
                                        SubM,
                                        al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), Ps1_2, Iv1, Tm1_3, xa_air_blk_attrs(Blk)), Acc)
                                    );
                                    false -> Iv1_1 = xa_air_r2rl_sub_insts(xa_air_blk_insts(Blk), SubM),
                                    Tm1_4 = case (Tm =:= nil orelse Tm =:= []) of
                                        true -> nil;
                                        false ->
                                            xa_air_mk_term(
                                                xa_air_term_op(Tm),
                                                xa_air_opt_subst_ops(xa_air_term_args(Tm), SubM, nil),
                                                xa_air_term_src(Tm),
                                                xa_air_term_attrs(Tm)
                                            )
                                    end,
                                    xa_air_r4jp_rw_blks(
                                        Blocks,
                                        al_wrap((B + 1)),
                                        Nb,
                                        Jid,
                                        Tid,
                                        Mid,
                                        Tnm,
                                        Mnm,
                                        Tset,
                                        Exits,
                                        P0nm,
                                        Pt,
                                        Pm,
                                        P0ty,
                                        SubM,
                                        al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), xa_air_blk_params(Blk), Iv1_1, Tm1_4, xa_air_blk_attrs(Blk)), Acc)
                                    )
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Multi-param correlated `l.eq` jump-threading: supports 0..6 params on `J` (generalizing `xa-air-opt-r2-jthread-fn`).
% local
% -spec xa_air_r4jt_facts(integer(), list(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_r4jt_facts(B, Blocks, Idom, PredCnt, DefM, InstTgts, EqM, NeM, Fuel) ->
    case ((B =< 0) orelse (Fuel =< 0)) of
        true -> al_cons(EqM, NeM);
        false ->
            P = case (is_tuple(Idom) andalso element(1, Idom) =:= al_vec) of
                true -> al_at(Idom, B);
                false -> maps:get(B, Idom, nil)
            end,
            case ((P =:= nil orelse P =:= []) orelse (P < 0) orelse (P =:= B)) of
                true -> al_cons(EqM, NeM);
                false ->
                    Pblk = al_at(Blocks, P),
                    Ptm = xa_air_blk_term(Pblk),
                    Bnm = al_str(xa_air_blk_name(al_at(Blocks, B))),
                    Pc = maps:get(B, PredCnt, nil),
                    SingleP = ((not (Pc =:= nil orelse Pc =:= [])) andalso
                        (Pc =:= 1) andalso
                        (not maps:is_key(Bnm, InstTgts)) andalso
                        (not (Ptm =:= nil orelse Ptm =:= [])) andalso
                        (al_str(xa_air_term_op(Ptm)) =:= "br")),
                    Tas = case al_truthy(SingleP) of
                        true -> xa_air_term_args(Ptm);
                        false -> nil
                    end,
                    TNm = case (al_truthy(SingleP) andalso
                        (xa_list_len(Tas) >= 3) andalso
                        (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref')) of
                        true -> al_str(xa_air_v_op_arg1(al_nth(1, Tas)));
                        false -> ""
                    end,
                    FNm = case (al_truthy(SingleP) andalso
                        (xa_list_len(Tas) >= 3) andalso
                        (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')) of
                        true -> al_str(xa_air_v_op_arg1(al_nth(2, Tas)));
                        false -> ""
                    end,
                    IsT = case al_truthy(SingleP) of true -> ((TNm =:= Bnm) andalso (not (FNm =:= Bnm))); false -> nil end,
                    IsF = case al_truthy(SingleP) of true -> ((FNm =:= Bnm) andalso (not (TNm =:= Bnm))); false -> nil end,
                    Ci = case ((al_truthy(IsT) orelse al_truthy(IsF)) andalso (xa_air_v_op_tag(al_nth(0, Tas)) =:= var)) of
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
                    Ceq = case ((Cop =:= "l.eq") orelse (Cop =:= "l.ne")) of
                        true ->
                            case (xa_list_len(Cas) =:= 2) of
                                true ->
                                    case (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) of
                                        true ->
                                            case (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') of
                                                true ->
                                                    xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Cas)));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Vn = case al_truthy(Ceq) of
                        true -> xa_air_v_op_arg1(al_nth(0, Cas));
                        false -> nil
                    end,
                    Kv = case al_truthy(Ceq) of
                        true -> xa_air_v_op_arg1(al_nth(1, Cas));
                        false -> 0
                    end,
                    HoldsEq = case al_truthy(Ceq) of
                        true ->
                            case case al_truthy(IsT) of true -> (Cop =:= "l.eq"); false -> nil end of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_truthy(IsF) of true -> (Cop =:= "l.ne"); false -> nil end
                            end;
                        false -> nil
                    end,
                    HoldsNe = case al_truthy(Ceq) of
                        true ->
                            case case al_truthy(IsF) of true -> (Cop =:= "l.eq"); false -> nil end of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case al_truthy(IsT) of true -> (Cop =:= "l.ne"); false -> nil end
                            end;
                        false -> nil
                    end,
                    Em1 = case (al_truthy(HoldsEq) andalso (not maps:is_key(Vn, EqM))) of
                        true -> al_put(EqM, Vn, Kv);
                        false -> EqM
                    end,
                    Nm1 = case al_truthy(HoldsNe) of
                        true -> al_put(NeM, (Vn ++ (":" ++ al_str(Kv))), true);
                        false -> NeM
                    end,
                    xa_air_r4jt_facts(P, Blocks, Idom, PredCnt, DefM, InstTgts, Em1, Nm1, al_wrap((Fuel - 1)))
            end
    end.

% local
xa_air_r4jt_pnames(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> xa_air_r4jt_pnames(al_cdr(Ps), al_put(Acc, xa_air_v_param_name(al_car(Ps)), true))
    end.

% local
% -spec xa_air_r4jt_no_esc(list(), integer(), integer(), integer(), any()) -> any().
xa_air_r4jt_no_esc(Blocks, B, Nb, Jid, Dset) ->
    case (B >= Nb) of
        true -> true;
        false ->
            case (B =:= Jid) of
                true -> xa_air_r4jt_no_esc(Blocks, al_wrap((B + 1)), Nb, Jid, Dset);
                false ->
                    Blk = al_at(Blocks, B),
                    Iv = xa_air_blk_insts(Blk),
                    Tm = xa_air_blk_term(Blk),
                    Us = xa_air_r4jt_blk_vars(
                        Iv,
                        0,
                        al_len(Iv),
                        case (Tm =:= nil orelse Tm =:= []) of
                            true -> #{};
                            false -> xa_air_r4_collect_vars_ops(xa_air_term_args(Tm), #{})
                        end
                    ),
                    case al_truthy(xa_air_r4jt_overlap_p(maps:keys(Dset), Us)) of
                        true -> nil;
                        false -> xa_air_r4jt_no_esc(Blocks, al_wrap((B + 1)), Nb, Jid, Dset)
                    end
            end
    end.

% local
% -spec xa_air_r4jt_blk_vars(list(), integer(), integer(), any()) -> any().
xa_air_r4jt_blk_vars(Iv, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> xa_air_r4jt_blk_vars(Iv, al_wrap((I + 1)), N, xa_air_r4_inst_vars(al_at(Iv, I), Acc))
    end.

% local
xa_air_r4jt_overlap_p(Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case maps:is_key(al_car(Ks), M) of
            true -> true;
            false -> xa_air_r4jt_overlap_p(al_cdr(Ks), M)
        end
    end.

% local
% -spec xa_air_r4jt_match_join(any(), any(), integer(), list(), integer(), any()) -> any().
xa_air_r4jt_match_join(Fn, Jblk, Jid, Blocks, Nb, InstTgts) ->
    Iv = xa_air_blk_insts(Jblk),
    Tm = xa_air_blk_term(Jblk),
    Jat = xa_air_blk_attrs(Jblk),
    Jps = xa_air_blk_params(Jblk),
    case ((not (al_len(Iv) =:= 1)) orelse
        (Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
        (not al_null(xa_air_term_attrs(Tm))) orelse
        maps:is_key(al_str(xa_air_blk_name(Jblk)), InstTgts) orelse
        al_truthy(xa_air_v_has_attr_p(Jat, "handler")) orelse
        al_truthy(xa_air_v_has_attr_p(Jat, "loop-header")) orelse
        (xa_list_len(Jps) > 6)) of
        true -> nil;
        false ->
            Ci = al_at(Iv, 0),
            Cd = xa_air_r4_one_dst(Ci),
            Cas = xa_air_inst_args(Ci),
            Tas = xa_air_term_args(Tm),
            EscD = case (Cd =:= nil orelse Cd =:= []) of
                true -> #{};
                false -> al_put(xa_air_r4jt_pnames(Jps, #{}), Cd, true)
            end,
            case ((not (Cd =:= nil orelse Cd =:= [])) andalso
                al_null(xa_air_inst_facts(Ci)) andalso
                (al_str(xa_air_inst_op(Ci)) =:= "l.eq") andalso
                (xa_list_len(Cas) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                (not maps:is_key(xa_air_v_op_arg1(al_nth(0, Cas)), EscD)) andalso
                (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Cas)))) andalso
                (xa_list_len(Tas) >= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Tas)) =:= Cd) andalso
                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref') andalso
                (not maps:is_key(Cd, xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(al_nth(1, Tas)), #{}))) andalso
                (not maps:is_key(Cd, xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(al_nth(2, Tas)), #{}))) andalso
                al_truthy(xa_air_r4jt_no_esc(Blocks, 0, Nb, Jid, EscD)) andalso
                al_truthy(xa_air_r2u_facts_clean_p(Fn, Blocks, EscD))) of
                true ->
                    [
                        xa_air_v_op_arg1(al_nth(0, Cas)),
                        xa_air_v_op_arg1(al_nth(1, Cas)),
                        al_nth(1, Tas),
                        al_nth(2, Tas),
                        Jps
                    ];
                false -> nil
            end
    end.

% local
% -spec xa_air_r4jt_scan(any(), list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r4jt_scan(Fn, Blocks, B, Nb, Bi, Idom, PredCnt, DefM, InstTgts, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blocks
end, Chg);
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            case ((Tm =:= nil orelse Tm =:= []) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "jump")) orelse
                (not al_null(xa_air_term_attrs(Tm)))) of
                true ->
                    xa_air_r4jt_scan(
                        Fn,
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Bi,
                        Idom,
                        PredCnt,
                        DefM,
                        InstTgts,
                        al_cons(Blk, Acc),
                        Chg
                    );
                false ->
                    Bref = al_car(xa_air_term_args(Tm)),
                    Jid = maps:get(al_str(xa_air_v_op_arg1(Bref)), Bi, nil),
                    Mj = case ((not (Jid =:= nil orelse Jid =:= [])) andalso (not (Jid =:= B))) of
                        true -> xa_air_r4jt_match_join(Fn, al_at(Blocks, Jid), Jid, Blocks, Nb, InstTgts);
                        false -> nil
                    end,
                    case (Mj =:= nil orelse Mj =:= []) of
                        true ->
                            xa_air_r4jt_scan(
                                Fn,
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                Bi,
                                Idom,
                                PredCnt,
                                DefM,
                                InstTgts,
                                al_cons(Blk, Acc),
                                Chg
                            );
                        false ->
                            Fs = xa_air_r4jt_facts(B, Blocks, Idom, PredCnt, DefM, InstTgts, #{}, #{}, 28),
                            EqV = maps:get(al_nth(0, Mj), al_car(Fs), nil),
                            IsT = ((not (EqV =:= nil orelse EqV =:= [])) andalso (EqV =:= al_nth(1, Mj))),
                            IsF = (((not (EqV =:= nil orelse EqV =:= [])) andalso (not (EqV =:= al_nth(1, Mj)))) orelse
                                maps:is_key((al_nth(0, Mj) ++ (":" ++ al_str(al_nth(1, Mj)))), al_cdr(Fs))),
                            RawRef = case al_truthy(IsT) of
                                true -> al_nth(2, Mj);
                                false -> al_nth(3, Mj)
                            end,
                            Tid = maps:get(al_str(xa_air_v_op_arg1(RawRef)), Bi, nil),
                            TOk = ((not (Tid =:= nil orelse Tid =:= [])) andalso
                                (not maps:is_key(al_str(xa_air_v_op_arg1(RawRef)), InstTgts)) andalso
                                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, Tid)), "handler"))) andalso
                                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, Tid)), "loop-header")))),
                            case ((not (al_truthy(IsT) orelse al_truthy(IsF))) orelse (not al_truthy(TOk))) of
                                true ->
                                    xa_air_r4jt_scan(
                                        Fn,
                                        Blocks,
                                        al_wrap((B + 1)),
                                        Nb,
                                        Bi,
                                        Idom,
                                        PredCnt,
                                        DefM,
                                        InstTgts,
                                        al_cons(Blk, Acc),
                                        Chg
                                    );
                                false ->
                                    Pmap = xa_air_r2j_bind_params(al_nth(4, Mj), xa_air_v_op_arg2(Bref), #{}),
                                    NewRef = al_car(xa_air_opt_subst_ops([RawRef], Pmap, nil)),
                                    Nbk = xa_air_mk_blk(
                                        B,
                                        xa_air_blk_name(Blk),
                                        xa_air_blk_params(Blk),
                                        xa_air_blk_insts(Blk),
                                        xa_air_mk_term("jump", [NewRef], xa_air_term_src(Tm), nil),
                                        xa_air_blk_attrs(Blk)
                                    ),
                                    xa_air_r4jt_scan(
                                        Fn,
                                        Blocks,
                                        al_wrap((B + 1)),
                                        Nb,
                                        Bi,
                                        Idom,
                                        PredCnt,
                                        DefM,
                                        InstTgts,
                                        al_cons(Nbk, Acc),
                                        true
                                    )
                            end
                    end
            end
    end.

% local
% -spec xa_air_r4jt_rounds(any(), integer()) -> any().
xa_air_r4jt_rounds(Fn, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case (Nb < 4) of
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
                            DefM = al_nth(0, xa_air_r1_scan_blks(Blks, 0, Nb, #{}, #{}, #{}, #{})),
                            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                            R = xa_air_r4jt_scan(Fn, Blks, 0, Nb, Bi, Idom, Pc, DefM, It, nil, nil),
                            case (not al_truthy(al_cdr(R))) of
                                true -> Fn;
                                false -> xa_air_r4jt_rounds(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, al_car(R))), al_wrap((Rem - 1)))
                            end
                    end
            end
    end.

% local
% -spec xa_air_r4jp_rounds(any(), integer(), integer()) -> any().
xa_air_r4jp_rounds(Fn, Seq, Rem) ->
    case (Rem =< 0) of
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
                            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                            Hit = xa_air_r4jp_find(Fn, Blks, 0, Nb, Bi, PredsM, Idom, It),
                            case (Hit =:= nil orelse Hit =:= []) of
                                true -> Fn;
                                false ->
                                    F1 = xa_air_r4jp_apply(Fn, Blks, Nb, Hit, Seq),
                                    xa_air_r4jp_rounds(xa_air_r4jt_rounds(F1, 8), al_wrap((Seq + 1)), al_wrap((Rem - 1)))
                            end
                    end
            end
    end.

%% Split a 1-inst `(l.eq x K)` + `br c T F` block `J(p0)` when EVERY predecessor `P` of `J` is `(jump (J arg))`
%% with dominating `r4jt-facts` resolving `x == K` or `x != K`, `T` & `F` each have sole pred `J` with 0 params, and
%% every use of `p0` lies in a block strictly dominated by `T` or `F` (eliminates duplicate `cons`/nil tag checks!).
% local
% -spec xa_air_r4sb_preds_resolved(any(), any(), integer(), any(), list(), any(), any(), any(), any(), any()) -> any().
xa_air_r4sb_preds_resolved(Ps, V, K, Jnm, Blocks, Idom, Pc, DefM, It, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(true, Acc);
        false ->
            P = al_car(Ps),
            Pblk = al_at(Blocks, P),
            Ptm = xa_air_blk_term(Pblk),
            case ((Ptm =:= nil orelse Ptm =:= []) orelse
                (not (al_str(xa_air_term_op(Ptm)) =:= "jump")) orelse
                (not al_null(xa_air_term_attrs(Ptm)))) of
                true -> al_cons(nil, Acc);
                false ->
                    Bref = al_car(xa_air_term_args(Ptm)),
                    Fs = case (al_str(xa_air_v_op_arg1(Bref)) =:= Jnm) of
                        true -> xa_air_r4jt_facts(P, Blocks, Idom, Pc, DefM, It, #{}, #{}, 24);
                        false -> nil
                    end,
                    EqV = case (Fs =:= nil orelse Fs =:= []) of
                        true -> nil;
                        false -> maps:get(V, al_car(Fs), nil)
                    end,
                    IsT = ((not (EqV =:= nil orelse EqV =:= [])) andalso (EqV =:= K)),
                    IsF = ((not (Fs =:= nil orelse Fs =:= [])) andalso
                        (((not (EqV =:= nil orelse EqV =:= [])) andalso (not (EqV =:= K))) orelse
                            maps:is_key((V ++ (":" ++ al_str(K))), al_cdr(Fs)))),
                    case (al_truthy(IsT) orelse al_truthy(IsF)) of
                        true ->
                            xa_air_r4sb_preds_resolved(
                                al_cdr(Ps),
                                V,
                                K,
                                Jnm,
                                Blocks,
                                Idom,
                                Pc,
                                DefM,
                                It,
                                al_put(Acc, P, al_cons(IsT, xa_air_v_op_arg2(Bref)))
                            );
                        false -> al_cons(nil, Acc)
                    end
            end
    end.

% local
% -spec xa_air_r4sb_uses_split_ok(list(), integer(), integer(), integer(), integer(), integer(), any(), any()) -> any().
xa_air_r4sb_uses_split_ok(Blocks, B, Nb, Jid, Tid, Fid, Idom, P0nm) ->
    case (B >= Nb) of
        true -> true;
        false ->
            case ((B =:= Jid) orelse (not al_truthy(xa_air_r4jp_uses_in_p([B], Blocks, P0nm)))) of
                true -> xa_air_r4sb_uses_split_ok(Blocks, al_wrap((B + 1)), Nb, Jid, Tid, Fid, Idom, P0nm);
                false ->
                    case (al_truthy(xa_air_r1_dom_p(Tid, B, Idom, Nb)) orelse
                        al_truthy(xa_air_r1_dom_p(Fid, B, Idom, Nb))) of
                        true -> xa_air_r4sb_uses_split_ok(Blocks, al_wrap((B + 1)), Nb, Jid, Tid, Fid, Idom, P0nm);
                        false -> nil
                    end
            end
    end.

% local
% -spec xa_air_r4sb_preds_ok(any(), integer(), integer(), integer(), any(), integer()) -> any().
xa_air_r4sb_preds_ok(Ps, Jid, Tid, Fid, Idom, Nb) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case ((al_car(Ps) =:= Jid) orelse
            al_truthy(xa_air_r1_dom_p(Tid, al_car(Ps), Idom, Nb)) orelse
            al_truthy(xa_air_r1_dom_p(Fid, al_car(Ps), Idom, Nb))) of
            true -> nil;
            false -> xa_air_r4sb_preds_ok(al_cdr(Ps), Jid, Tid, Fid, Idom, Nb)
        end
    end.

% local
% -spec xa_air_r4sb_find(any(), list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r4sb_find(Fn, Blocks, Jid, Nb, Bi, PredsM, Pc, Idom, DefM, It) ->
    case (Jid >= Nb) of
        true -> nil;
        false ->
            Jblk = al_at(Blocks, Jid),
            Iv = xa_air_blk_insts(Jblk),
            Tm = xa_air_blk_term(Jblk),
            Jps = xa_air_blk_params(Jblk),
            Jat = xa_air_blk_attrs(Jblk),
            Jnm = al_str(xa_air_blk_name(Jblk)),
            Ps = maps:get(Jid, PredsM, nil),
            case ((not (al_len(Iv) =:= 1)) orelse
                (Tm =:= nil orelse Tm =:= []) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
                (not al_null(xa_air_term_attrs(Tm))) orelse
                (not (xa_list_len(Jps) =:= 1)) orelse
                (Ps =:= nil orelse Ps =:= []) orelse
                al_truthy(xa_air_v_has_attr_p(Jat, "handler")) orelse
                al_truthy(xa_air_v_has_attr_p(Jat, "loop-header")) orelse
                maps:is_key(Jnm, It)) of
                true -> xa_air_r4sb_find(Fn, Blocks, al_wrap((Jid + 1)), Nb, Bi, PredsM, Pc, Idom, DefM, It);
                false ->
                    Ci = al_at(Iv, 0),
                    Cd = xa_air_r4_one_dst(Ci),
                    Cas = xa_air_inst_args(Ci),
                    Tas = xa_air_term_args(Tm),
                    P0 = al_car(Jps),
                    P0nm = xa_air_v_param_name(P0),
                    case (not ((not (Cd =:= nil orelse Cd =:= [])) andalso
                        al_null(xa_air_inst_facts(Ci)) andalso
                        (al_str(xa_air_inst_op(Ci)) =:= "l.eq") andalso
                        (xa_list_len(Cas) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                        (not (xa_air_v_op_arg1(al_nth(0, Cas)) =:= P0nm)) andalso
                        (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Cas)))) andalso
                        (xa_list_len(Tas) >= 3) andalso
                        (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, Tas)) =:= Cd) andalso
                        (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                        al_null(xa_air_v_op_arg2(al_nth(1, Tas))) andalso
                        (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref') andalso
                        al_null(xa_air_v_op_arg2(al_nth(2, Tas))))) of
                        true -> xa_air_r4sb_find(Fn, Blocks, al_wrap((Jid + 1)), Nb, Bi, PredsM, Pc, Idom, DefM, It);
                        false ->
                            Tid = maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil),
                            Fid = maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil),
                            case ((Tid =:= nil orelse Tid =:= []) orelse
                                (Fid =:= nil orelse Fid =:= []) orelse
                                (Tid =:= Fid) orelse
                                (Tid =:= Jid) orelse
                                (Fid =:= Jid) orelse
                                (not (maps:get(Tid, Pc, nil) =:= 1)) orelse
                                (not (maps:get(Fid, Pc, nil) =:= 1)) orelse
                                maps:is_key(al_str(xa_air_blk_name(al_at(Blocks, Tid))), It) orelse
                                maps:is_key(al_str(xa_air_blk_name(al_at(Blocks, Fid))), It) orelse
                                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, Tid)), "handler")) orelse
                                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, Fid)), "handler")) orelse
                                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, Tid)), "loop-header")) orelse
                                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, Fid)), "loop-header")) orelse
                                al_pairp(xa_air_blk_params(al_at(Blocks, Tid))) orelse
                                al_pairp(xa_air_blk_params(al_at(Blocks, Fid))) orelse
                                (not al_truthy(xa_air_r4sb_preds_ok(Ps, Jid, Tid, Fid, Idom, Nb))) orelse
                                (not al_truthy(xa_air_r4jt_no_esc(Blocks, 0, Nb, Jid, al_put(#{}, Cd, true)))) orelse
                                (not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blocks, al_put(al_put(#{}, P0nm, true), Cd, true)))) orelse
                                (not al_truthy(xa_air_r4sb_uses_split_ok(Blocks, 0, Nb, Jid, Tid, Fid, Idom, P0nm)))) of
                                true -> xa_air_r4sb_find(Fn, Blocks, al_wrap((Jid + 1)), Nb, Bi, PredsM, Pc, Idom, DefM, It);
                                false ->
                                    Pr = xa_air_r4sb_preds_resolved(
                                        Ps,
                                        xa_air_v_op_arg1(al_nth(0, Cas)),
                                        xa_air_v_op_arg1(al_nth(1, Cas)),
                                        Jnm,
                                        Blocks,
                                        Idom,
                                        Pc,
                                        DefM,
                                        It,
                                        #{}
                                    ),
                                    case al_truthy(al_car(Pr)) of
                                        true -> [Jid, Tid, Fid, P0, al_cdr(Pr)];
                                        false -> xa_air_r4sb_find(Fn, Blocks, al_wrap((Jid + 1)), Nb, Bi, PredsM, Pc, Idom, DefM, It)
                                    end
                            end
                    end
            end
    end.

% local
% -spec xa_air_r4sb_rw_blks(list(), integer(), integer(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r4sb_rw_blks(Blocks, B, Nb, Tid, Fid, Tnm, Fnm, Idom, P0nm, Pt, Pf, P0ty, Pmap, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            case maps:is_key(B, Pmap) of
                true -> Ent = maps:get(B, Pmap, nil),
                Tn = case al_truthy(al_car(Ent)) of
                    true -> Tnm;
                    false -> Fnm
                end,
                Tm1 = xa_air_mk_term("jump", [['blk-ref', Tn, al_cdr(Ent)]], xa_air_term_src(Tm), nil),
                xa_air_r4sb_rw_blks(
                    Blocks,
                    al_wrap((B + 1)),
                    Nb,
                    Tid,
                    Fid,
                    Tnm,
                    Fnm,
                    Idom,
                    P0nm,
                    Pt,
                    Pf,
                    P0ty,
                    Pmap,
                    al_cons(xa_air_mk_blk(
                        B,
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        xa_air_blk_insts(Blk),
                        Tm1,
                        xa_air_blk_attrs(Blk)
                    ), Acc)
                );
                false -> case (al_truthy(xa_air_r1_dom_p(Tid, B, Idom, Nb)) orelse
                    al_truthy(xa_air_r1_dom_p(Fid, B, Idom, Nb))) of
                    true -> IsT = xa_air_r1_dom_p(Tid, B, Idom, Nb),
                    Sm = al_put(#{}, P0nm, [
    var,
    case al_truthy(IsT) of
        true -> Pt;
        false -> Pf
    end
]),
                    Ps1 = case (B =:= Tid) of
                        true -> [[Pt, P0ty]];
                        false -> case (B =:= Fid) of
                            true -> [[Pf, P0ty]];
                            false -> xa_air_blk_params(Blk)
                        end
                    end,
                    Iv1 = xa_air_r2rl_sub_insts(xa_air_blk_insts(Blk), Sm),
                    Tm1_1 = case (Tm =:= nil orelse Tm =:= []) of
                        true -> nil;
                        false ->
                            xa_air_mk_term(
                                xa_air_term_op(Tm),
                                xa_air_opt_subst_ops(xa_air_term_args(Tm), Sm, nil),
                                xa_air_term_src(Tm),
                                xa_air_term_attrs(Tm)
                            )
                    end,
                    xa_air_r4sb_rw_blks(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Tid,
                        Fid,
                        Tnm,
                        Fnm,
                        Idom,
                        P0nm,
                        Pt,
                        Pf,
                        P0ty,
                        Pmap,
                        al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), Ps1, Iv1, Tm1_1, xa_air_blk_attrs(Blk)), Acc)
                    );
                    false -> xa_air_r4sb_rw_blks(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Tid,
                        Fid,
                        Tnm,
                        Fnm,
                        Idom,
                        P0nm,
                        Pt,
                        Pf,
                        P0ty,
                        Pmap,
                        al_cons(Blk, Acc)
                    )
                end
            end
    end.

% local
% -spec xa_air_r4sb_rounds(any(), integer(), integer()) -> any().
xa_air_r4sb_rounds(Fn, Seq, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case (Nb < 4) of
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
                            Pc = xa_air_opt_l_dp_pred_counts(Blks, 0, Nb, Bi, #{}),
                            DefM = al_nth(0, xa_air_r1_scan_blks(Blks, 0, Nb, #{}, #{}, #{}, #{})),
                            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                            Hit = xa_air_r4sb_find(Fn, Blks, 0, Nb, Bi, PredsM, Pc, Idom, DefM, It),
                            case (Hit =:= nil orelse Hit =:= []) of
                                true -> Fn;
                                false ->
                                    Tid = al_nth(1, Hit),
                                    Fid = al_nth(2, Hit),
                                    P0 = al_nth(3, Hit),
                                    P0nm = xa_air_v_param_name(P0),
                                    P0ty = xa_air_v_param_type(P0),
                                    Tnm = al_str(xa_air_blk_name(al_at(Blks, Tid))),
                                    Fnm = al_str(xa_air_blk_name(al_at(Blks, Fid))),
                                    Pt = xa_air_opt_loop_fresh_blk("_r4sbt_", "", Seq, Vt, #{}),
                                    Pf = xa_air_opt_loop_fresh_blk("_r4sbf_", "", Seq, Vt, al_put(#{}, Pt, true)),
                                    B1 = xa_air_r4sb_rw_blks(Blks, 0, Nb, Tid, Fid, Tnm, Fnm, Idom, P0nm, Pt, Pf, P0ty, al_nth(4, Hit), nil),
                                    xa_air_r4sb_rounds(
                                        xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, B1)),
                                        al_wrap((Seq + 1)),
                                        al_wrap((Rem - 1))
                                    )
                            end
                    end
            end
    end.

xa_air_opt_r4_push_jparam_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            F1 = xa_air_r4jp_rounds(Fn, 0, 32),
            F1b = case (F1 =:= Fn) of
                true -> Fn;
                false -> xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_r4jt_rounds(F1, 8)))
            end,
            F2 = case (F1b =:= Fn) of
                true -> Fn;
                false -> xa_air_r4sb_rounds(F1b, 0, 12)
            end,
            case (F2 =:= Fn) of
                true -> Fn;
                false -> xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(F2))
            end
    end.

%% Collect reachable subgraph from `base-id`, verifying <= 36 blocks, <= 110 insts, zero user calls,
%% no reach back to `0` or `rec-id`, no handlers, no `inst-tgts`, and matching `nrets` on every `ret`.
% local
% -spec xa_air_r4ml_scan_base(any(), integer(), integer(), list(), any(), any(), any(), integer()) -> any().
xa_air_r4ml_scan_base(Wl, RecId, Nrets, Blocks, Bi, InstTgts, Bset, Icnt) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> [true, Bset];
        false ->
            B = al_car(Wl),
            case ((B =:= 0) orelse (B =:= RecId)) of
                true -> [nil, Bset];
                false -> case maps:is_key(B, Bset) of
                    true -> xa_air_r4ml_scan_base(al_cdr(Wl), RecId, Nrets, Blocks, Bi, InstTgts, Bset, Icnt);
                    false -> case (al_len(Bset) >= 36) of
                        true -> [nil, Bset];
                        false -> Blk = al_at(Blocks, B),
                        Iv = xa_air_blk_insts(Blk),
                        Tm = xa_air_blk_term(Blk),
                        Ic1 = al_wrap((Icnt + al_len(Iv))),
                        Top = case (Tm =:= nil orelse Tm =:= []) of
                            true -> "";
                            false -> al_str(xa_air_term_op(Tm))
                        end,
                        case ((Ic1 > 110) orelse
                            al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) orelse
                            maps:is_key(al_str(xa_air_blk_name(Blk)), InstTgts) orelse
                            (not al_truthy(xa_air_r4ml_insts_ok(Iv, 0, al_len(Iv)))) orelse
                            (Tm =:= nil orelse Tm =:= []) orelse
                            (Top =:= "tailcall") orelse
                            (Top =:= "tailcall.ind") orelse
                            al_truthy(xa_air_r4sp_has_swarm_p(xa_air_term_args(Tm))) orelse
                            ((Top =:= "ret") andalso (not (xa_list_len(xa_air_term_args(Tm)) =:= Nrets)))) of
                            true -> [nil, Bset];
                            false ->
                                Tgs = xa_air_r2eq_targs(xa_air_term_args(Tm), Bi, nil),
                                xa_air_r4ml_scan_base(
                                    xa_rev_prepend(Tgs, al_cdr(Wl)),
                                    RecId,
                                    Nrets,
                                    Blocks,
                                    Bi,
                                    InstTgts,
                                    al_put(Bset, B, true),
                                    Ic1
                                )
                        end
                    end
                end
            end
    end.

% local
% -spec xa_air_r4ml_insts_ok(list(), integer(), integer()) -> any().
xa_air_r4ml_insts_ok(Iv, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Op = al_str(xa_air_inst_op(al_at(Iv, I))),
            case ((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.ind")) of
                true -> nil;
                false -> xa_air_r4ml_insts_ok(Iv, al_wrap((I + 1)), N)
            end
    end.

%% Match entry block `b0`: `(= (vb i64) (l.val.bits p_k))` + `(= (c b1) (l.eq vb (i K)))` + `(br c base rec)` (or vice versa).
% local
% -spec xa_air_r4ml_match_entry(any(), list(), any(), any()) -> any().
xa_air_r4ml_match_entry(Fn, Blocks, Bi, InstTgts) ->
    B0 = al_at(Blocks, 0),
    Iv = xa_air_blk_insts(B0),
    Tm = xa_air_blk_term(B0),
    Ps = xa_air_blk_params(B0),
    Nrets = xa_list_len(xa_air_fn_rets(Fn)),
    case ((not (al_len(Iv) =:= 2)) orelse
        (Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
        (not al_null(xa_air_term_attrs(Tm))) orelse
        (Nrets < 2)) of
        true -> nil;
        false ->
            I0 = al_at(Iv, 0),
            I1 = al_at(Iv, 1),
            Tas = xa_air_term_args(Tm),
            D0 = xa_air_r4_one_dst(I0),
            D1 = xa_air_r4_one_dst(I1),
            case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                (not (D1 =:= nil orelse D1 =:= [])) andalso
                al_null(xa_air_inst_facts(I0)) andalso
                al_null(xa_air_inst_facts(I1)) andalso
                (al_str(xa_air_inst_op(I0)) =:= "l.val.bits") andalso
                (al_str(xa_air_inst_op(I1)) =:= "l.eq") andalso
                (xa_list_len(xa_air_inst_args(I0)) =:= 1) andalso
                (xa_air_v_op_tag(al_car(xa_air_inst_args(I0))) =:= var) andalso
                (xa_list_len(xa_air_inst_args(I1)) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(I1))) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(I1))) =:= D0) andalso
                (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(I1))) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(I1))))) andalso
                (xa_list_len(Tas) >= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Tas)) =:= D1) andalso
                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(al_nth(1, Tas))) andalso
                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(al_nth(2, Tas)))) of
                true ->
                    Pnm = xa_air_v_op_arg1(al_car(xa_air_inst_args(I0))),
                    Pidx = xa_air_r4sp_find_iv_pos(Ps, Pnm, 0),
                    Kval = xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(I1))),
                    Tid = maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil),
                    Fid = maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil),
                    case ((Pidx < 0) orelse
                        (Tid =:= nil orelse Tid =:= []) orelse
                        (Fid =:= nil orelse Fid =:= []) orelse
                        (Tid =:= Fid) orelse
                        (Tid =:= 0) orelse
                        (Fid =:= 0)) of
                        true -> nil;
                        false ->
                            Sb = xa_air_r4ml_scan_base([Tid], Fid, Nrets, Blocks, Bi, InstTgts, #{}, 0),
                            case (al_truthy(al_nth(0, Sb)) andalso
                                (al_len(al_nth(1, Sb)) > 0) andalso
                                (not al_truthy(xa_air_r4jp_uses_in_p(maps:keys(al_nth(1, Sb)), Blocks, D1)))) of
                                true -> [Pidx, Kval, Tid, Fid, al_nth(1, Sb), D0];
                                false -> nil
                            end
                    end;
                false -> nil
            end
    end.

%% Accept ONLY `nil`, `("abi" ...)`, or `("mv-exact" ...)` calling-convention attrs on self-recursive `call`
%% (fail-closed on any unwind/EH/handler/unknown call-site attribute!).
% local
xa_air_r4ml_call_attrs_ok(Attrs) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> true;
        false -> case (al_pairp(al_car(Attrs)) andalso
            ((al_str(al_car(al_car(Attrs))) =:= "abi") orelse
                (al_str(al_car(al_car(Attrs))) =:= "mv-exact"))) of
            true -> xa_air_r4ml_call_attrs_ok(al_cdr(Attrs));
            false -> nil
        end
    end.

%% Find a self-recursive `call` instruction in `rec-id` matching `fname` with exact arity `np`, `nrets` dsts, and no EH attrs.
% local
% -spec xa_air_r4ml_find_call(list(), integer(), integer(), any(), integer(), integer()) -> any().
xa_air_r4ml_find_call(Iv, I, N, Fname, Np, Nrets) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case ((Op =:= "call") andalso
                (xa_list_len(xa_air_inst_dsts(Ins)) =:= Nrets) andalso
                (is_list(As) andalso As =/= []) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                (al_str(xa_air_v_op_arg1(al_car(As))) =:= Fname) andalso
                (xa_list_len(al_cdr(As)) =:= Np) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                al_truthy(xa_air_r4ml_call_attrs_ok(xa_air_inst_attrs(Ins)))) of
                true -> al_cons(I, Ins);
                false -> xa_air_r4ml_find_call(Iv, al_wrap((I + 1)), N, Fname, Np, Nrets)
            end
    end.

%% Clone all blocks in `bbids` with renamed defs/blocks, substituting entry params -> `cargs` and `d0 -> vb-nm`,
%% and rewriting every `(ret vs...)` to `(jump cont-nm vs...)`.
% local
% -spec xa_air_r4ml_clone_blks(any(), list(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r4ml_clone_blks(Bbids, Blocks, Vren, BsetN, Sfx, Pmap, ContNm, Acc) ->
    case (Bbids =:= nil orelse Bbids =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Bbids),
            Blk = al_at(Blocks, B),
            Bnm = (al_str(xa_air_blk_name(Blk)) ++ Sfx),
            Ps1 = xa_air_r4ml_ren_params(xa_air_blk_params(Blk), Vren, nil),
            Iv0 = xa_air_r2u_ren_insts(
                xa_air_blk_insts(Blk),
                0,
                al_len(xa_air_blk_insts(Blk)),
                Vren,
                BsetN,
                "",
                "",
                Sfx,
                nil
            ),
            Iv1 = xa_air_r2rl_sub_insts(Iv0, Pmap),
            Tm = xa_air_blk_term(Blk),
            Top = al_str(xa_air_term_op(Tm)),
            Targs1 = xa_air_opt_subst_ops(
                xa_air_r2u_ren_ops(xa_air_term_args(Tm), Vren, BsetN, "", "", Sfx, nil),
                Pmap,
                nil
            ),
            Tm1 = case (Top =:= "ret") of
                true -> xa_air_mk_term("jump", [['blk-ref', ContNm, Targs1]], nil, nil);
                false -> xa_air_mk_term(Top, Targs1, xa_air_term_src(Tm), xa_air_term_attrs(Tm))
            end,
            xa_air_r4ml_clone_blks(
                al_cdr(Bbids),
                Blocks,
                Vren,
                BsetN,
                Sfx,
                Pmap,
                ContNm,
                al_cons(xa_air_mk_blk(-1, Bnm, Ps1, Iv1, Tm1, xa_air_r2u_strip_lh(xa_air_blk_attrs(Blk), nil)), Acc)
            )
    end.

% local
xa_air_r4ml_ren_params(Ps, Vren, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            Nm = xa_air_v_param_name(P),
            Nnm = case maps:is_key(Nm, Vren) of
                true -> maps:get(Nm, Vren, nil);
                false -> Nm
            end,
            xa_air_r4ml_ren_params(
                al_cdr(Ps),
                Vren,
                al_cons(case (xa_list_len(P) >= 3) of
                    true -> [Nnm, al_nth(1, P), al_nth(2, P)];
                    false -> [Nnm, al_nth(1, P)]
                end, Acc)
            )
    end.

% local
% -spec xa_air_r4ml_mk_fresh_dsts(any(), any(), any(), integer(), any(), any()) -> any().
xa_air_r4ml_mk_fresh_dsts(Dsts, Vt, Taken, K, DsAcc, VsAcc) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> [lists:reverse(DsAcc), lists:reverse(VsAcc), Taken];
        false ->
            D = al_car(Dsts),
            Ty = xa_air_v_dst_type(D),
            Nm = xa_air_opt_loop_fresh_blk("_r4mr_", "", K, Vt, Taken),
            xa_air_r4ml_mk_fresh_dsts(
                al_cdr(Dsts),
                Vt,
                al_put(Taken, Nm, true),
                al_wrap((K + 1)),
                al_cons([Nm, Ty], DsAcc),
                al_cons([var, Nm], VsAcc)
            )
    end.

xa_air_opt_r4_rec_mv_leaf_fn(Fn) ->
    At = xa_air_fn_attrs(Fn),
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        al_truthy(xa_air_v_has_attr_p(At, "opt-size")) orelse
        al_truthy(xa_air_v_has_attr_p(At, "wproof-body")) orelse
        al_truthy(xa_air_v_has_attr_p(At, "ffi-export")) orelse
        (not (al_truthy(xa_air_v_has_attr_p(At, "closed-world")) orelse
            al_truthy(xa_air_v_has_attr_p(At, "mod-local"))))) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Bi = xa_air_fn_blkidx(Fn),
            Vt = xa_air_fn_valtbl(Fn),
            case ((Nb < 3) orelse (not al_truthy(xa_air_r4_no_reg_p(Blocks, 0, Nb)))) of
                true -> Fn;
                false ->
                    It = xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}),
                    Spec = xa_air_r4ml_match_entry(Fn, Blocks, Bi, It),
                    case (Spec =:= nil orelse Spec =:= []) of
                        true -> Fn;
                        false ->
                            Pidx = al_nth(0, Spec),
                            Kval = al_nth(1, Spec),
                            BaseId = al_nth(2, Spec),
                            RecId = al_nth(3, Spec),
                            Bset = al_nth(4, Spec),
                            D0Nm = al_nth(5, Spec),
                            Bbids = maps:keys(Bset),
                            Rblk = al_at(Blocks, RecId),
                            Riv = xa_air_blk_insts(Rblk),
                            Hit = xa_air_r4ml_find_call(
                                Riv,
                                0,
                                al_len(Riv),
                                al_str(xa_air_fn_name(Fn)),
                                xa_list_len(xa_air_fn_params(Fn)),
                                xa_list_len(xa_air_fn_rets(Fn))
                            ),
                            case (Hit =:= nil orelse Hit =:= []) of
                                true -> Fn;
                                false ->
                                    Idx = al_car(Hit),
                                    Cins = al_cdr(Hit),
                                    Cargs = al_cdr(xa_air_inst_args(Cins)),
                                    Ds = xa_air_r2eq_dset(Bbids, Blocks, #{}, #{}),
                                    Dset = al_car(Ds),
                                    BsetN = al_cdr(Ds),
                                    Pmap0 = xa_air_r2j_bind_params(xa_air_blk_params(al_at(Blocks, 0)), Cargs, #{}),
                                    case ((not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blocks, Dset))) orelse
                                        (not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blocks, Pmap0)))) of
                                        true -> Fn;
                                        false ->
                                            Sfx = xa_air_r2_pick_sfx("_r4ml", maps:keys(Dset), maps:keys(BsetN), Vt, Bi, 0),
                                            Vren = xa_air_r2u_build_vren(maps:keys(Dset), Sfx, #{}),
                                            VbNm = xa_air_opt_loop_fresh_blk("_r4mb_", "", 0, Vt, #{}),
                                            CmpNm = xa_air_opt_loop_fresh_blk("_r4mc_", "", 0, Vt, al_put(#{}, VbNm, true)),
                                            SlowNm = xa_air_opt_loop_fresh_blk("r4ml_sl_", "", 0, Bi, #{}),
                                            ContNm = xa_air_opt_loop_fresh_blk("r4ml_ct_", "", 0, Bi, al_put(#{}, SlowNm, true)),
                                            Pmap = al_put(Pmap0, D0Nm, [var, VbNm]),
                                            PreIs = lists:reverse(xa_air_opt_gvn_prefix(Riv, 0, Idx, nil)),
                                            ChkIs = [
                                                xa_air_mk_inst([[VbNm, "i64"]], "l.val.bits", [al_nth(Pidx, Cargs)], nil, nil, nil),
                                                xa_air_mk_inst([[CmpNm, "b1"]], "l.eq", [[var, VbNm], ['imm-i', Kval]], nil, nil, nil)
                                            ],
                                            NbHead = xa_air_mk_blk(
                                                RecId,
                                                xa_air_blk_name(Rblk),
                                                xa_air_blk_params(Rblk),
                                                xa_air_list_to_vec(xa_append_fast(PreIs, ChkIs)),
                                                xa_air_mk_term(
                                                    "br",
                                                    [
                                                        [var, CmpNm],
                                                        ['blk-ref', (al_str(xa_air_blk_name(al_at(Blocks, BaseId))) ++ Sfx), nil],
                                                        ['blk-ref', SlowNm, nil]
                                                    ],
                                                    nil,
                                                    nil
                                                ),
                                                xa_air_blk_attrs(Rblk)
                                            ),
                                            PostIs = xa_air_r1_vec_slice(Riv, al_wrap((Idx + 1)), al_len(Riv), nil),
                                            NbCont = xa_air_mk_blk(
                                                -1,
                                                ContNm,
                                                xa_air_inst_dsts(Cins),
                                                PostIs,
                                                xa_air_blk_term(Rblk),
                                                xa_air_r2u_strip_lh(xa_air_blk_attrs(Rblk), nil)
                                            ),
                                            Fd = xa_air_r4ml_mk_fresh_dsts(
                                                xa_air_inst_dsts(Cins),
                                                Vt,
                                                al_put(al_put(#{}, VbNm, true), CmpNm, true),
                                                0,
                                                nil,
                                                nil
                                            ),
                                            Cins2 = xa_air_mk_inst(
                                                al_nth(0, Fd),
                                                xa_air_inst_op(Cins),
                                                xa_air_inst_args(Cins),
                                                nil,
                                                xa_air_inst_src(Cins),
                                                xa_air_inst_attrs(Cins)
                                            ),
                                            NbSlow = xa_air_mk_blk(
                                                -1,
                                                SlowNm,
                                                nil,
                                                xa_air_list_to_vec([Cins2]),
                                                xa_air_mk_term("jump", [['blk-ref', ContNm, al_nth(1, Fd)]], nil, nil),
                                                nil
                                            ),
                                            Clones = xa_air_r4ml_clone_blks(Bbids, Blocks, Vren, BsetN, Sfx, Pmap, ContNm, nil),
                                            B1 = xa_air_r2_apply_edits(Blocks, 0, Nb, al_put(#{}, RecId, NbHead), nil),
                                            B2 = xa_air_opt_l_append_blks(B1, 0, Nb, xa_append_fast(Clones, [NbSlow, NbCont]), nil),
                                            xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, B2))
                                    end
                            end
                    end
            end
    end.

%% Classify signed range width (in bits of magnitude) ONLY for `i64` values:
%%   `sext` of `i32`/`i16`/`i8` -> 32; `add`/`sub` -> max+1; `sdiv` -> w0+1 (sound even for `INT_MIN / -1`!).
%% Any `i64` value with width `<= 58` guarantees `(x << 3) >> 3 == x` with ZERO overflow!
% local
% -spec xa_air_r4s3_scan_inst(any(), list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r4s3_scan_inst(Vt, Iv, I, N, Bw, ShM, AsM) ->
    case (I >= N) of
        true -> [Bw, ShM, AsM];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            IsI64 = ((not (D =:= nil orelse D =:= [])) andalso
                (al_str(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins)))) =:= "i64")),
            case (not al_truthy(IsI64)) of
                true -> xa_air_r4s3_scan_inst(Vt, Iv, al_wrap((I + 1)), N, Bw, ShM, AsM);
                false ->
                    W = case ((Op =:= "l.sext") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                        (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                        al_truthy(begin
                            Sty = al_str(xa_air_v_op_type(al_nth(1, As), Vt)),
                            ((Sty =:= "i32") orelse (Sty =:= "i16") orelse (Sty =:= "i8") orelse (Sty =:= "b1"))
                        end)) of
                        true -> 32;
                        false -> case ((Op =:= "l.sar") andalso
                            (xa_list_len(As) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
                            true -> K = xa_air_v_op_arg1(al_nth(1, As)),
                            W0 = xa_air_r4s3_op_w(al_nth(0, As), Bw),
                            case ((K < 0) orelse (K >= 64)) of
                                true -> 0;
                                false -> case (K >= 32) of
                                    true -> 32;
                                    false -> case ((W0 > 0) andalso (K > 0)) of
                                        true -> case (W0 > K) of
                                            true -> al_wrap((W0 - K));
                                            false -> 1
                                        end;
                                        false -> case (K >= 6) of
                                            true -> al_wrap((64 - K));
                                            false -> 0
                                        end
                                    end
                                end
                            end;
                            false -> case ((Op =:= "l.shl") andalso
                                (xa_list_len(As) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
                                true -> K_1 = xa_air_v_op_arg1(al_nth(1, As)),
                                W0_1 = xa_air_r4s3_op_w(al_nth(0, As), Bw),
                                case ((W0_1 > 0) andalso (K_1 >= 0) andalso (K_1 < 64) andalso (al_wrap((W0_1 + K_1)) =< 58)) of
                                    true -> al_wrap((W0_1 + K_1));
                                    false -> 0
                                end;
                                false -> case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso (xa_list_len(As) =:= 2)) of
                                    true -> W0_2 = xa_air_r4s3_op_w(al_nth(0, As), Bw),
                                    W1 = xa_air_r4s3_op_w(al_nth(1, As), Bw),
                                    Mx = case (W0_2 > W1) of
                                        true -> W0_2;
                                        false -> W1
                                    end,
                                    case ((W0_2 > 0) andalso (W1 > 0) andalso (Mx < 56)) of
                                        true -> al_wrap((Mx + 1));
                                        false -> 0
                                    end;
                                    false -> case ((Op =:= "l.sdiv") andalso (xa_list_len(As) =:= 2)) of
                                        true -> W0_3 = xa_air_r4s3_op_w(al_nth(0, As), Bw),
                                        case ((W0_3 > 0) andalso (W0_3 =< 55)) of
                                            true -> al_wrap((W0_3 + 1));
                                            false -> 0
                                        end;
                                        false -> 0
                                    end
                                end
                            end
                        end
                    end,
                    Bw1 = case (W > 0) of
                        true -> al_put(Bw, D, W);
                        false -> Bw
                    end,
                    Sh1 = case ((Op =:= "l.shl") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
                        true -> al_put(ShM, D, al_cons(xa_air_v_op_arg1(al_nth(0, As)), xa_air_v_op_arg1(al_nth(1, As))));
                        false -> ShM
                    end,
                    As1 = case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso (xa_list_len(As) =:= 2)) of
                        true -> al_put(AsM, D, [Op, al_nth(0, As), al_nth(1, As)]);
                        false -> AsM
                    end,
                    xa_air_r4s3_scan_inst(Vt, Iv, al_wrap((I + 1)), N, Bw1, Sh1, As1)
            end
    end.

% local
xa_air_r4s3_op_w(Op, Bw) ->
    Tg = xa_air_v_op_tag(Op),
    case (Tg =:= var) of
        true -> W = maps:get(xa_air_v_op_arg1(Op), Bw, nil),
        case (W =:= nil orelse W =:= []) of
            true -> 0;
            false -> W
        end;
        false -> case (Tg =:= 'imm-i') of
            true -> V = xa_air_v_op_arg1(Op),
            case (al_truthy(xa_air_s3_fixnum_p(V)) andalso (V >= -2147483648) andalso (V =< 2147483647)) of
                true -> 32;
                false -> 0
            end;
            false -> 0
        end
    end.

% local
xa_air_r4s3_prop_edge(Ps, Args, Bw, Pm) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> Pm;
        false ->
            Nm = xa_air_v_param_name(al_car(Ps)),
            W = xa_air_r4s3_op_w(al_car(Args), Bw),
            Old = maps:get(Nm, Pm, nil),
            Nw = case (W =< 0) of
                true -> -1;
                false -> case (Old =:= nil orelse Old =:= []) of
                    true -> W;
                    false -> case (Old < 0) of
                        true -> -1;
                        false -> case (W > Old) of
                            true -> W;
                            false -> Old
                        end
                    end
                end
            end,
            xa_air_r4s3_prop_edge(al_cdr(Ps), al_cdr(Args), Bw, al_put(Pm, Nm, Nw))
    end.

% local
% -spec xa_air_r4s3_prop_ops(any(), list(), any(), any(), any()) -> any().
xa_air_r4s3_prop_ops(Ops, Blocks, Bi, Bw, Pm) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Pm;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case (Tg =:= 'blk-ref') of
                true -> Tid = maps:get(al_str(xa_air_v_op_arg1(A)), Bi, nil),
                xa_air_r4s3_prop_ops(
                    al_cdr(Ops),
                    Blocks,
                    Bi,
                    Bw,
                    case (Tid =:= nil orelse Tid =:= []) of
                        true -> Pm;
                        false -> xa_air_r4s3_prop_edge(xa_air_blk_params(al_at(Blocks, Tid)), xa_air_v_op_arg2(A), Bw, Pm)
                    end
                );
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_r4s3_prop_ops(al_cons(al_nth(2, A), al_cdr(Ops)), Blocks, Bi, Bw, Pm);
                    false -> xa_air_r4s3_prop_ops(al_cdr(Ops), Blocks, Bi, Bw, Pm)
                end
            end
    end.

% local
xa_air_r4s3_all_preds_seen(Ps, Seen) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Ps), Seen) of
            true -> xa_air_r4s3_all_preds_seen(al_cdr(Ps), Seen);
            false -> nil
        end
    end.

% local
xa_air_r4s3_merge_blk_ps(Ps, Pm, Bw) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Bw;
        false ->
            K = xa_air_v_param_name(al_car(Ps)),
            Ty = al_str(xa_air_v_param_type(al_car(Ps))),
            W = maps:get(K, Pm, nil),
            xa_air_r4s3_merge_blk_ps(
                al_cdr(Ps),
                Pm,
                case ((Ty =:= "i64") andalso (not (W =:= nil orelse W =:= [])) andalso (W > 0)) of
                    true -> al_put(Bw, K, W);
                    false -> Bw
                end
            )
    end.

% local
% -spec xa_air_r4s3_scan_rpo(any(), list(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r4s3_scan_rpo(Rpo, Blocks, Vt, Bi, PredsM, It, Seen, Bw, ShM, AsM, Pm) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [Bw, ShM, AsM];
        false ->
            Bid = al_car(Rpo),
            Blk = al_at(Blocks, Bid),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Ps = xa_air_blk_params(Blk),
            Bw0 = case ((is_list(Ps) andalso Ps =/= []) andalso
                (Bid > 0) andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) andalso
                (not maps:is_key(al_str(xa_air_blk_name(Blk)), It)) andalso
                al_truthy(xa_air_r4s3_all_preds_seen(maps:get(Bid, PredsM, nil), Seen))) of
                true -> xa_air_r4s3_merge_blk_ps(Ps, Pm, Bw);
                false -> Bw
            end,
            R = xa_air_r4s3_scan_inst(Vt, Iv, 0, al_len(Iv), Bw0, ShM, AsM),
            Pm1 = case (Tm =:= nil orelse Tm =:= []) of
                true -> Pm;
                false -> xa_air_r4s3_prop_ops(xa_air_term_args(Tm), Blocks, Bi, al_nth(0, R), Pm)
            end,
            xa_air_r4s3_scan_rpo(
                al_cdr(Rpo),
                Blocks,
                Vt,
                Bi,
                PredsM,
                It,
                al_put(Seen, Bid, true),
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R),
                Pm1
            )
    end.

%% Rewrite exact `i64` `(l.sar x (i 3))` in one block using proven range widths `bw`, `sh-m`, `as-m`.
% local
% -spec xa_air_r4s3_rw_insts(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r4s3_rw_insts(Iv, I, N, Bw, ShM, AsM, Vt, Taken, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Iv
                end,
                Taken,
                Chg
            ];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case (not ((Op =:= "l.sar") andalso
                (not (D =:= nil orelse D =:= [])) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                (al_str(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins)))) =:= "i64") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3))) of
                true -> xa_air_r4s3_rw_insts(Iv, al_wrap((I + 1)), N, Bw, ShM, AsM, Vt, Taken, al_cons(Ins, Acc), Chg);
                false ->
                    X = xa_air_v_op_arg1(al_nth(0, As)),
                    Sh = maps:get(X, ShM, nil),
                    A3 = maps:get(X, AsM, nil),
                    case ((not (Sh =:= nil orelse Sh =:= [])) andalso
                        (al_cdr(Sh) =:= 3) andalso
                        al_truthy(begin
                            Wy = maps:get(al_car(Sh), Bw, nil),
                            ((not (Wy =:= nil orelse Wy =:= [])) andalso (Wy =< 58))
                        end)) of
                        true -> Ni = xa_air_mk_inst(
                            xa_air_inst_dsts(Ins),
                            "l.add",
                            [[var, al_car(Sh)], ['imm-i', 0]],
                            nil,
                            xa_air_inst_src(Ins),
                            xa_air_inst_attrs(Ins)
                        ),
                        xa_air_r4s3_rw_insts(Iv, al_wrap((I + 1)), N, Bw, ShM, AsM, Vt, Taken, al_cons(Ni, Acc), true);
                        false -> case ((not (A3 =:= nil orelse A3 =:= [])) andalso
                            (xa_air_v_op_tag(al_nth(1, A3)) =:= var) andalso
                            (xa_air_v_op_tag(al_nth(2, A3)) =:= var) andalso
                            al_truthy(begin
                                S0 = maps:get(xa_air_v_op_arg1(al_nth(1, A3)), ShM, nil),
                                S1 = maps:get(xa_air_v_op_arg1(al_nth(2, A3)), ShM, nil),
                                case (not (S0 =:= nil orelse S0 =:= [])) of
                                    true ->
                                        case (not (S1 =:= nil orelse S1 =:= [])) of
                                            true ->
                                                case (al_cdr(S0) =:= 3) of
                                                    true ->
                                                        case (al_cdr(S1) =:= 3) of
                                                            true ->
                                                                begin
                                                                    W0 = maps:get(al_car(S0), Bw, nil),
                                                                    W1 = maps:get(al_car(S1), Bw, nil),
                                                                    ((not (W0 =:= nil orelse W0 =:= [])) andalso
                                                                        (not (W1 =:= nil orelse W1 =:= [])) andalso
                                                                        (W0 =< 57) andalso
                                                                        (W1 =< 57))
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
                            true -> S0_1 = maps:get(xa_air_v_op_arg1(al_nth(1, A3)), ShM, nil),
                            S1_1 = maps:get(xa_air_v_op_arg1(al_nth(2, A3)), ShM, nil),
                            Ni_1 = xa_air_mk_inst(
                                xa_air_inst_dsts(Ins),
                                al_nth(0, A3),
                                [[var, al_car(S0_1)], [var, al_car(S1_1)]],
                                nil,
                                xa_air_inst_src(Ins),
                                xa_air_inst_attrs(Ins)
                            ),
                            xa_air_r4s3_rw_insts(Iv, al_wrap((I + 1)), N, Bw, ShM, AsM, Vt, Taken, al_cons(Ni_1, Acc), true);
                            false -> case ((not (A3 =:= nil orelse A3 =:= [])) andalso
                                (al_nth(0, A3) =:= "l.add") andalso
                                al_truthy(begin
                                    P0 = al_nth(1, A3),
                                    P1 = al_nth(2, A3),
                                    Vop = case ((xa_air_v_op_tag(P0) =:= var) andalso (xa_air_v_op_tag(P1) =:= 'imm-i')) of
                                        true -> P0;
                                        false -> case ((xa_air_v_op_tag(P1) =:= var) andalso (xa_air_v_op_tag(P0) =:= 'imm-i')) of
                                            true -> P1;
                                            false -> nil
                                        end
                                    end,
                                    Iop = case (Vop =:= nil orelse Vop =:= []) of
                                        true -> nil;
                                        false ->
                                            case (Vop =:= P0) of
                                                true -> P1;
                                                false -> P0
                                            end
                                    end,
                                    Sv = case (Vop =:= nil orelse Vop =:= []) of
                                        true -> nil;
                                        false -> maps:get(xa_air_v_op_arg1(Vop), ShM, nil)
                                    end,
                                    Cv = case (Iop =:= nil orelse Iop =:= []) of
                                        true -> 1;
                                        false -> xa_air_v_op_arg1(Iop)
                                    end,
                                    case (not (Sv =:= nil orelse Sv =:= [])) of
                                        true ->
                                            case (al_cdr(Sv) >= 4) of
                                                true ->
                                                    case (al_cdr(Sv) =< 28) of
                                                        true ->
                                                            case al_truthy(begin
                                                                Wy_1 = maps:get(al_car(Sv), Bw, nil),
                                                                ((not (Wy_1 =:= nil orelse Wy_1 =:= [])) andalso (Wy_1 =< 32))
                                                            end) of
                                                                true ->
                                                                    case al_truthy(xa_air_s3_fixnum_p(Cv)) of
                                                                        true ->
                                                                            ((Cv >= -1073741824) andalso (Cv =< 1073741824) andalso ((Cv band 7) =:= 0));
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
                                true -> P0_1 = al_nth(1, A3),
                                P1_1 = al_nth(2, A3),
                                Vop_1 = case (xa_air_v_op_tag(P0_1) =:= var) of
                                    true -> P0_1;
                                    false -> P1_1
                                end,
                                Iop_1 = case (Vop_1 =:= P0_1) of
                                    true -> P1_1;
                                    false -> P0_1
                                end,
                                Sv_1 = maps:get(xa_air_v_op_arg1(Vop_1), ShM, nil),
                                Cv_1 = al_div(xa_air_v_op_arg1(Iop_1), 8),
                                Tnm = xa_air_opt_loop_fresh_blk("_r4s3_", "", I, Vt, Taken),
                                Ish = xa_air_mk_inst(
                                    [[Tnm, "i64"]],
                                    "l.shl",
                                    [[var, al_car(Sv_1)], ['imm-i', al_wrap((al_cdr(Sv_1) - 3))]],
                                    nil,
                                    nil,
                                    nil
                                ),
                                Iad = xa_air_mk_inst(
                                    xa_air_inst_dsts(Ins),
                                    "l.add",
                                    [[var, Tnm], ['imm-i', Cv_1]],
                                    nil,
                                    xa_air_inst_src(Ins),
                                    xa_air_inst_attrs(Ins)
                                ),
                                xa_air_r4s3_rw_insts(
                                    Iv,
                                    al_wrap((I + 1)),
                                    N,
                                    Bw,
                                    ShM,
                                    AsM,
                                    Vt,
                                    al_put(Taken, Tnm, true),
                                    [Iad | al_cons(Ish, Acc)],
                                    true
                                );
                                false -> xa_air_r4s3_rw_insts(Iv, al_wrap((I + 1)), N, Bw, ShM, AsM, Vt, Taken, al_cons(Ins, Acc), Chg)
                            end
                        end
                    end
            end
    end.

% local
% -spec xa_air_r4s3_rw_blks(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r4s3_rw_blks(Blocks, B, Nb, Bw, ShM, AsM, Vt, Taken, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blocks
end, Chg);
        false ->
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_r4s3_rw_insts(Iv, 0, al_len(Iv), Bw, ShM, AsM, Vt, Taken, nil, nil),
            case al_truthy(al_nth(2, R)) of
                true ->
                    xa_air_r4s3_rw_blks(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Bw,
                        ShM,
                        AsM,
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
                false ->
                    xa_air_r4s3_rw_blks(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Bw,
                        ShM,
                        AsM,
                        Vt,
                        al_nth(1, R),
                        al_cons(Blk, Acc),
                        Chg
                    )
            end
    end.

xa_air_opt_r4_i32_sar3_fn(Fn) ->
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
                    PredsM = al_nth(0, Pri),
                    Rpo = al_nth(1, Pri),
                    case (not (xa_list_len(Rpo) =:= Nb)) of
                        true -> Fn;
                        false ->
                            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                            Sc = xa_air_r4s3_scan_rpo(Rpo, Blks, Vt, Bi, PredsM, It, #{}, #{}, #{}, #{}, #{}),
                            R = xa_air_r4s3_rw_blks(Blks, 0, Nb, al_nth(0, Sc), al_nth(1, Sc), al_nth(2, Sc), Vt, #{}, nil, nil),
                            case al_truthy(al_cdr(R)) of
                                true -> xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, al_car(R)));
                                false -> Fn
                            end
                    end
            end
    end.

%% Scan all blocks for `p=(l.alloc 24 6152)`, `(l.store val p 8 a)`, `(l.store val p 16 b)`, `v=(l.tag p 1)`
%% plus collect use counts (`uc-m`) and store-bases (`sb-m`) to verify `p` never escapes and `v` is never mutated.
% local
xa_air_r4sc_count_ops(Ops, M) ->
    xa_air_r4sc_count_wl(Ops, nil, M).

% local
xa_air_r4sc_count_wl(Ops, Wl, M) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> case (Wl =:= nil orelse Wl =:= []) of
            true -> M;
            false -> xa_air_r4sc_count_wl(al_car(Wl), al_cdr(Wl), M)
        end;
        false -> A = al_car(Ops),
        Tg = xa_air_v_op_tag(A),
        case (Tg =:= var) of
            true -> V = xa_air_v_op_arg1(A),
            C = maps:get(V, M, nil),
            xa_air_r4sc_count_wl(
                al_cdr(Ops),
                Wl,
                al_put(M, V, case (C =:= nil orelse C =:= []) of
                    true -> 1;
                    false -> al_wrap((C + 1))
                end)
            );
            false -> case (Tg =:= 'blk-ref') of
                true -> xa_air_r4sc_count_wl(xa_air_v_op_arg2(A), al_cons(al_cdr(Ops), Wl), M);
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_r4sc_count_wl([al_nth(2, A)], al_cons(al_cdr(Ops), Wl), M);
                    false -> xa_air_r4sc_count_wl(al_cdr(Ops), Wl, M)
                end
            end
        end
    end.

%% Collect `uc-m`, `cm`, `st-bases` (all store base vars), `has-impure` (any call/storex/atomic/wb/v.store),
%% `esc-v` (any var used outside `l.load val v 7/15`, `l.val.bits v`, or `ret`), and `vb-of` (`l.val.bits` dst -> src).
% local
xa_air_r4sc_mark_all_ops(Ops, Wl, M) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> case (Wl =:= nil orelse Wl =:= []) of
            true -> M;
            false -> xa_air_r4sc_mark_all_ops(al_car(Wl), al_cdr(Wl), M)
        end;
        false -> A = al_car(Ops),
        Tg = xa_air_v_op_tag(A),
        case (Tg =:= var) of
            true -> xa_air_r4sc_mark_all_ops(al_cdr(Ops), Wl, al_put(M, xa_air_v_op_arg1(A), true));
            false -> case (Tg =:= 'blk-ref') of
                true -> xa_air_r4sc_mark_all_ops(xa_air_v_op_arg2(A), al_cons(al_cdr(Ops), Wl), M);
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_r4sc_mark_all_ops([al_nth(2, A)], al_cons(al_cdr(Ops), Wl), M);
                    false -> xa_air_r4sc_mark_all_ops(al_cdr(Ops), Wl, M)
                end
            end
        end
    end.

% local
xa_air_r4sc_safe_v_use_p(Ins) ->
    Op = al_str(xa_air_inst_op(Ins)),
    As = xa_air_inst_args(Ins),
    (((Op =:= "l.load") andalso
            al_null(xa_air_inst_attrs(Ins)) andalso
            (xa_list_len(As) =:= 3) andalso
            (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
            (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "val") andalso
            (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
            (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
            ((xa_air_v_op_arg1(al_nth(2, As)) =:= 7) orelse (xa_air_v_op_arg1(al_nth(2, As)) =:= 15))) orelse
        ((Op =:= "l.val.bits") andalso
            al_null(xa_air_inst_attrs(Ins)) andalso
            (xa_list_len(As) =:= 1) andalso
            (xa_air_v_op_tag(al_car(As)) =:= var))).

% local
xa_air_r4sc_safe_vb_use_p(Ins) ->
    Op = al_str(xa_air_inst_op(Ins)),
    As = xa_air_inst_args(Ins),
    (((Op =:= "l.and") orelse (Op =:= "l.eq")) andalso
        (xa_list_len(As) =:= 2) andalso
        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
        (xa_air_v_op_arg1(al_nth(1, As)) =:= 7)).

%% Strict fail-closed allowlist of pure non-writing AIR-L ops for R4-8 Rule 2 (`l.store` is separately constrained
%% by `all-init-stores-p` to fresh `uc[p]==3` cons initialization stores only!).
% local
% -spec xa_air_r4sc_pure_op_p(string()) -> any().
xa_air_r4sc_pure_op_p(Op) ->
    ((Op =:= "l.alloc") orelse
        (Op =:= "l.load") orelse
        (Op =:= "l.loadx") orelse
        (Op =:= "l.tag") orelse
        (Op =:= "l.untag") orelse
        (Op =:= "l.val.bits") orelse
        (Op =:= "l.fix.word") orelse
        (Op =:= "h.const") orelse
        (Op =:= "l.select") orelse
        (Op =:= "l.add") orelse
        (Op =:= "l.sub") orelse
        (Op =:= "l.mul") orelse
        (Op =:= "l.and") orelse
        (Op =:= "l.or") orelse
        (Op =:= "l.xor") orelse
        (Op =:= "l.shl") orelse
        (Op =:= "l.shr") orelse
        (Op =:= "l.sar") orelse
        (Op =:= "l.sext") orelse
        (Op =:= "l.zext") orelse
        (Op =:= "l.trunc") orelse
        (Op =:= "l.eq") orelse
        (Op =:= "l.ne") orelse
        (Op =:= "l.lt") orelse
        (Op =:= "l.le") orelse
        (Op =:= "l.gt") orelse
        (Op =:= "l.ge") orelse
        (Op =:= "l.ult") orelse
        (Op =:= "l.ule") orelse
        (Op =:= "l.ugt") orelse
        (Op =:= "l.uge")).

% local
% -spec xa_air_r4sc_scan_iv(list(), integer(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r4sc_scan_iv(Iv, I, N, B, UcM, StM, Impure, Cm, EscV, VbOf, EscVb) ->
    case (I >= N) of
        true -> [UcM, StM, Impure, Cm, EscV, VbOf, EscVb];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            Uc1 = xa_air_r4sc_count_ops(As, UcM),
            OkInitSt = ((Op =:= "l.store") andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                (xa_list_len(As) =:= 4) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var)),
            Imp1 = case Impure of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not (al_truthy(OkInitSt) orelse al_truthy(xa_air_r4sc_pure_op_p(Op))))
            end,
            St1 = case al_truthy(OkInitSt) of
                true -> al_put(StM, xa_air_v_op_arg1(al_nth(1, As)), true);
                false -> StM
            end,
            Esc1 = case al_truthy(xa_air_r4sc_safe_v_use_p(Ins)) of
                true -> EscV;
                false -> xa_air_r4sc_mark_all_ops(As, nil, EscV)
            end,
            Vb1 = case ((Op =:= "l.val.bits") andalso
                (not (D =:= nil orelse D =:= [])) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                (xa_list_len(As) =:= 1) andalso
                (xa_air_v_op_tag(al_car(As)) =:= var)) of
                true -> al_put(VbOf, D, xa_air_v_op_arg1(al_car(As)));
                false -> VbOf
            end,
            Evb1 = case al_truthy(xa_air_r4sc_safe_vb_use_p(Ins)) of
                true -> EscVb;
                false -> xa_air_r4sc_mark_all_ops(As, nil, EscVb)
            end,
            Cm1 = case ((al_wrap((I + 4)) =< N) andalso
                (Op =:= "l.alloc") andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(0, As)) =:= 24) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 6152)) of
                true ->
                    P = D,
                    S1 = al_at(Iv, al_wrap((I + 1))),
                    S2 = al_at(Iv, al_wrap((I + 2))),
                    Tg = al_at(Iv, al_wrap((I + 3))),
                    A1 = xa_air_inst_args(S1),
                    A2 = xa_air_inst_args(S2),
                    At = xa_air_inst_args(Tg),
                    V = xa_air_r4_one_dst(Tg),
                    case ((not (P =:= nil orelse P =:= [])) andalso
                        (not (V =:= nil orelse V =:= [])) andalso
                        al_null(xa_air_inst_facts(Tg)) andalso
                        al_null(xa_air_inst_attrs(S1)) andalso
                        al_null(xa_air_inst_attrs(S2)) andalso
                        al_null(xa_air_inst_attrs(Tg)) andalso
                        (al_str(xa_air_inst_op(S1)) =:= "l.store") andalso
                        (xa_list_len(A1) =:= 4) andalso
                        (xa_air_v_op_tag(al_nth(0, A1)) =:= 'imm-type') andalso
                        (al_str(xa_air_v_op_arg1(al_nth(0, A1))) =:= "val") andalso
                        (xa_air_v_op_tag(al_nth(1, A1)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(1, A1)) =:= P) andalso
                        (xa_air_v_op_tag(al_nth(2, A1)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(2, A1)) =:= 8) andalso
                        (al_str(xa_air_inst_op(S2)) =:= "l.store") andalso
                        (xa_list_len(A2) =:= 4) andalso
                        (xa_air_v_op_tag(al_nth(0, A2)) =:= 'imm-type') andalso
                        (al_str(xa_air_v_op_arg1(al_nth(0, A2))) =:= "val") andalso
                        (xa_air_v_op_tag(al_nth(1, A2)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(1, A2)) =:= P) andalso
                        (xa_air_v_op_tag(al_nth(2, A2)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(2, A2)) =:= 16) andalso
                        (al_str(xa_air_inst_op(Tg)) =:= "l.tag") andalso
                        (xa_list_len(At) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, At)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, At)) =:= P) andalso
                        (xa_air_v_op_tag(al_nth(1, At)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, At)) =:= 1)) of
                        true -> al_put(Cm, V, [B, P, al_nth(3, A1), al_nth(3, A2)]);
                        false -> Cm
                    end;
                false -> Cm
            end,
            xa_air_r4sc_scan_iv(Iv, al_wrap((I + 1)), N, B, Uc1, St1, Imp1, Cm1, Esc1, Vb1, Evb1)
    end.

% local
% -spec xa_air_r4sc_scan_blks(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r4sc_scan_blks(Blocks, B, Nb, UcM, StM, Impure, Cm, EscV, VbOf, EscVb) ->
    case (B >= Nb) of
        true -> [UcM, StM, Impure, Cm, EscV, VbOf, EscVb];
        false ->
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            R = xa_air_r4sc_scan_iv(Iv, 0, al_len(Iv), B, UcM, StM, Impure, Cm, EscV, VbOf, EscVb),
            Uc2 = case (Tm =:= nil orelse Tm =:= []) of
                true -> al_nth(0, R);
                false -> xa_air_r4sc_count_ops(xa_air_term_args(Tm), al_nth(0, R))
            end,
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Imp2 = case al_nth(2, R) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((Top =:= "tailcall") orelse (Top =:= "tailcall.ind"))
            end,
            Esc2 = case ((Tm =:= nil orelse Tm =:= []) orelse (Top =:= "ret")) of
                true -> al_nth(4, R);
                false -> xa_air_r4sc_mark_all_ops(xa_air_term_args(Tm), nil, al_nth(4, R))
            end,
            Evb2 = case (Tm =:= nil orelse Tm =:= []) of
                true -> al_nth(6, R);
                false -> xa_air_r4sc_mark_all_ops(xa_air_term_args(Tm), nil, al_nth(6, R))
            end,
            xa_air_r4sc_scan_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Uc2,
                al_nth(1, R),
                Imp2,
                al_nth(3, R),
                Esc2,
                al_nth(5, R),
                Evb2
            )
    end.

%% Propagate any escaping `l.val.bits` dst back to its source var in `esc-v`.
% local
xa_air_r4sc_prop_vb(Ks, VbOf, EscVb, EscV) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> EscV;
        false ->
            D = al_car(Ks),
            xa_air_r4sc_prop_vb(
                al_cdr(Ks),
                VbOf,
                EscVb,
                case maps:is_key(D, EscVb) of
                    true -> al_put(EscV, maps:get(D, VbOf, nil), true);
                    false -> EscV
                end
            )
    end.

% local
xa_air_r4sc_cm_p_set(Ks, Cm, UcM, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            E = maps:get(al_car(Ks), Cm, nil),
            P = al_nth(1, E),
            xa_air_r4sc_cm_p_set(
                al_cdr(Ks),
                Cm,
                UcM,
                case (maps:get(P, UcM, nil) =:= 3) of
                    true -> al_put(Acc, P, true);
                    false -> Acc
                end
            )
    end.

% local
xa_air_r4sc_all_init_stores_p(Ks, CmPSet) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Ks), CmPSet) of
            true -> xa_air_r4sc_all_init_stores_p(al_cdr(Ks), CmPSet);
            false -> nil
        end
    end.

%% Keep only provably immutable `cons` entries: `uc[p] == 3` AND either:
%%   (Rule 1) `v` never escapes (`not (has esc-v v)`), OR
%%   (Rule 2) the entire function is call-free and EVERY store initializes a fresh `uc[p]==3` cons cell!
% local
xa_air_r4sc_filter(Ks, Cm, UcM, EscV, PureConsFn, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            V = al_car(Ks),
            E = maps:get(V, Cm, nil),
            P = al_nth(1, E),
            case ((maps:get(P, UcM, nil) =:= 3) andalso
                (al_truthy(PureConsFn) orelse (not maps:is_key(V, EscV)))) of
                true -> xa_air_r4sc_filter(al_cdr(Ks), Cm, UcM, EscV, PureConsFn, al_put(Acc, V, E));
                false -> xa_air_r4sc_filter(al_cdr(Ks), Cm, UcM, EscV, PureConsFn, Acc)
            end
    end.

%% Forward `l.load val v 7 -> a`, `l.load val v 15 -> b`, `l.and (l.val.bits v) 7 -> 1`, `l.eq (l.val.bits v) 7 -> false`.
% local
% -spec xa_air_r4sc_fwd_iv(list(), integer(), integer(), integer(), any(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_r4sc_fwd_iv(Iv, I, N, B, Cm, Idom, Nb, Bm, SubM, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Iv
                end,
                Bm,
                SubM,
                Chg
            ];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((Op =:= "l.val.bits") andalso
                (not (D =:= nil orelse D =:= [])) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                (xa_list_len(As) =:= 1) andalso
                (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_car(As)), Cm) andalso
                al_truthy(xa_air_r1_dom_p(al_nth(0, maps:get(xa_air_v_op_arg1(al_car(As)), Cm, nil)), B, Idom, Nb))) of
                true -> xa_air_r4sc_fwd_iv(
                    Iv,
                    al_wrap((I + 1)),
                    N,
                    B,
                    Cm,
                    Idom,
                    Nb,
                    al_put(Bm, D, xa_air_v_op_arg1(al_car(As))),
                    SubM,
                    al_cons(Ins, Acc),
                    Chg
                );
                false -> case ((Op =:= "l.load") andalso
                    (not (D =:= nil orelse D =:= [])) andalso
                    al_null(xa_air_inst_facts(Ins)) andalso
                    al_null(xa_air_inst_attrs(Ins)) andalso
                    (xa_list_len(As) =:= 3) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                    (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "val") andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                    maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), Cm) andalso
                    (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                    ((xa_air_v_op_arg1(al_nth(2, As)) =:= 7) orelse (xa_air_v_op_arg1(al_nth(2, As)) =:= 15)) andalso
                    al_truthy(xa_air_r1_dom_p(al_nth(0, maps:get(xa_air_v_op_arg1(al_nth(1, As)), Cm, nil)), B, Idom, Nb))) of
                    true -> E = maps:get(xa_air_v_op_arg1(al_nth(1, As)), Cm, nil),
                    Rep0 = case (xa_air_v_op_arg1(al_nth(2, As)) =:= 7) of
                        true -> al_nth(2, E);
                        false -> al_nth(3, E)
                    end,
                    Rep = xa_air_r4_resolve_sub(Rep0, SubM, 16),
                    xa_air_r4sc_fwd_iv(Iv, al_wrap((I + 1)), N, B, Cm, Idom, Nb, Bm, al_put(SubM, D, Rep), Acc, true);
                    false -> case ((Op =:= "l.and") andalso
                        (not (D =:= nil orelse D =:= [])) andalso
                        al_null(xa_air_inst_facts(Ins)) andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), Bm) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) =:= 7)) of
                        true -> Ni = xa_air_mk_inst(
                            xa_air_inst_dsts(Ins),
                            "l.add",
                            [['imm-i', 1], ['imm-i', 0]],
                            nil,
                            xa_air_inst_src(Ins),
                            xa_air_inst_attrs(Ins)
                        ),
                        xa_air_r4sc_fwd_iv(Iv, al_wrap((I + 1)), N, B, Cm, Idom, Nb, Bm, SubM, al_cons(Ni, Acc), true);
                        false -> case ((Op =:= "l.eq") andalso
                            (not (D =:= nil orelse D =:= [])) andalso
                            al_null(xa_air_inst_facts(Ins)) andalso
                            (xa_list_len(As) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                            maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), Bm) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(al_nth(1, As)) =:= 7)) of
                            true -> Ni_1 = xa_air_mk_inst(
                                xa_air_inst_dsts(Ins),
                                "l.eq",
                                [['imm-i', 1], ['imm-i', 0]],
                                nil,
                                xa_air_inst_src(Ins),
                                xa_air_inst_attrs(Ins)
                            ),
                            xa_air_r4sc_fwd_iv(Iv, al_wrap((I + 1)), N, B, Cm, Idom, Nb, Bm, SubM, al_cons(Ni_1, Acc), true);
                            false -> xa_air_r4sc_fwd_iv(Iv, al_wrap((I + 1)), N, B, Cm, Idom, Nb, Bm, SubM, al_cons(Ins, Acc), Chg)
                        end
                    end
                end
            end
    end.

% local
% -spec xa_air_r4sc_fwd_rpo(any(), list(), any(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_r4sc_fwd_rpo(Rpo, Blocks, Cm, Idom, Nb, Bm, SubM, Edits, Chg) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [Edits, SubM, Chg];
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_r4sc_fwd_iv(Iv, 0, al_len(Iv), B, Cm, Idom, Nb, Bm, SubM, nil, nil),
            Ed1 = case al_truthy(al_nth(3, R)) of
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
            xa_air_r4sc_fwd_rpo(
                al_cdr(Rpo),
                Blocks,
                Cm,
                Idom,
                Nb,
                al_nth(1, R),
                al_nth(2, R),
                Ed1,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(3, R) end
            )
    end.

%% Delete dead non-escaping `cons` allocation 4-tuples (`uc[v] == 0` and `uc[p] == 3`).
%% In Alien AIR-L (matching `xa_air_opt_licm.aln` & `xa_air_opt_ipa.aln`), `l.alloc` is a pure GC heap allocation whose
%% OOM aborts the process rather than raising a catchable exception, so dead non-escaping `l.alloc` tuples are pure DCE.
% local
% -spec xa_air_r4sc_dce_iv(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r4sc_dce_iv(Iv, I, N, DeadP, Acc, Chg) ->
    case (I >= N) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Iv
end, Chg);
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            D = xa_air_r4_one_dst(Ins),
            case ((al_wrap((I + 4)) =< N) andalso
                (Op =:= "l.alloc") andalso
                (not (D =:= nil orelse D =:= [])) andalso
                maps:is_key(D, DeadP)) of
                true -> xa_air_r4sc_dce_iv(Iv, al_wrap((I + 4)), N, DeadP, Acc, true);
                false -> xa_air_r4sc_dce_iv(Iv, al_wrap((I + 1)), N, DeadP, al_cons(Ins, Acc), Chg)
            end
    end.

% local
% -spec xa_air_r4sc_dce_blks(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r4sc_dce_blks(Blocks, B, Nb, DeadP, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blocks
end, Chg);
        false ->
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_r4sc_dce_iv(Iv, 0, al_len(Iv), DeadP, nil, nil),
            case al_truthy(al_cdr(R)) of
                true ->
                    xa_air_r4sc_dce_blks(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        DeadP,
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
                false -> xa_air_r4sc_dce_blks(Blocks, al_wrap((B + 1)), Nb, DeadP, al_cons(Blk, Acc), Chg)
            end
    end.

% local
xa_air_r4sc_dead_ps(Ks, Cm, UcM, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            V = al_car(Ks),
            E = maps:get(V, Cm, nil),
            Vc = maps:get(V, UcM, nil),
            xa_air_r4sc_dead_ps(
                al_cdr(Ks),
                Cm,
                UcM,
                case ((Vc =:= nil orelse Vc =:= []) orelse (Vc =:= 0)) of
                    true -> al_put(Acc, al_nth(1, E), true);
                    false -> Acc
                end
            )
    end.

% local
% -spec xa_air_r4sc_rounds(any(), integer()) -> any().
xa_air_r4sc_rounds(Fn, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case ((Nb < 1) orelse (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
                true -> Fn;
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    Pri = xa_air_opt_blks_pri(Blks, Bi),
                    Rpo = al_nth(1, Pri),
                    Idom = al_nth(2, Pri),
                    case (not (xa_list_len(Rpo) =:= Nb)) of
                        true -> Fn;
                        false ->
                            Sc = xa_air_r4sc_scan_blks(Blks, 0, Nb, #{}, #{}, nil, #{}, #{}, #{}, #{}),
                            UcM = al_nth(0, Sc),
                            StM = al_nth(1, Sc),
                            Impure = al_nth(2, Sc),
                            RawCm = al_nth(3, Sc),
                            EscV = xa_air_r4sc_prop_vb(maps:keys(al_nth(5, Sc)), al_nth(5, Sc), al_nth(6, Sc), al_nth(4, Sc)),
                            CmPs = xa_air_r4sc_cm_p_set(maps:keys(RawCm), RawCm, UcM, #{}),
                            PureFn = case (not al_truthy(Impure)) of
                                true ->
                                    xa_air_r4sc_all_init_stores_p(maps:keys(StM), CmPs);
                                false -> nil
                            end,
                            Cm = xa_air_r4sc_filter(maps:keys(RawCm), RawCm, UcM, EscV, PureFn, #{}),
                            case (al_len(Cm) =:= 0) of
                                true -> Fn;
                                false ->
                                    Fw = xa_air_r4sc_fwd_rpo(Rpo, Blks, Cm, Idom, Nb, #{}, #{}, #{}, nil),
                                    SubM = al_nth(1, Fw),
                                    F1 = case (not al_truthy(al_nth(2, Fw))) of
                                        true -> Fn;
                                        false -> case ((al_len(SubM) > 0) andalso (not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, SubM)))) of
                                            true -> Fn;
                                            false -> B1 = xa_air_r2_apply_edits(Blks, 0, Nb, al_nth(0, Fw), nil),
                                            B2 = case (al_len(SubM) =:= 0) of
                                                true -> B1;
                                                false -> xa_air_r4ss_sub_blks(B1, 0, Nb, SubM, nil)
                                            end,
                                            xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, B2)))
                                        end
                                    end,
                                    Blks1 = xa_air_fn_blocks(F1),
                                    Nb1 = al_len(Blks1),
                                    Sc1 = xa_air_r4sc_scan_blks(Blks1, 0, Nb1, #{}, #{}, nil, #{}, #{}, #{}, #{}),
                                    Uc1 = al_nth(0, Sc1),
                                    Raw1 = al_nth(3, Sc1),
                                    Esc1 = xa_air_r4sc_prop_vb(maps:keys(al_nth(5, Sc1)), al_nth(5, Sc1), al_nth(6, Sc1), al_nth(4, Sc1)),
                                    Cm1Ps = xa_air_r4sc_cm_p_set(maps:keys(Raw1), Raw1, Uc1, #{}),
                                    Pure1 = case (not al_truthy(al_nth(2, Sc1))) of
                                        true ->
                                            xa_air_r4sc_all_init_stores_p(maps:keys(al_nth(1, Sc1)), Cm1Ps);
                                        false -> nil
                                    end,
                                    Cm1 = xa_air_r4sc_filter(maps:keys(Raw1), Raw1, Uc1, Esc1, Pure1, #{}),
                                    DeadP = xa_air_r4sc_dead_ps(maps:keys(Cm1), Cm1, Uc1, #{}),
                                    Dr = case (al_len(DeadP) =:= 0) of
                                        true -> [Blks1];
                                        false -> xa_air_r4sc_dce_blks(Blks1, 0, Nb1, DeadP, nil, nil)
                                    end,
                                    F2 = case al_truthy(al_cdr(Dr)) of
                                        true -> xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(F1, al_car(Dr)));
                                        false -> F1
                                    end,
                                    case (F2 =:= Fn) of
                                        true -> Fn;
                                        false -> xa_air_r4sc_rounds(F2, al_wrap((Rem - 1)))
                                    end
                            end
                    end
            end
    end.

xa_air_opt_r4_sroa_cons_fn(Fn) ->
    At = xa_air_fn_attrs(Fn),
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        al_truthy(xa_air_v_has_attr_p(At, "ffi-export")) orelse
        al_truthy(xa_air_v_has_attr_p(At, "wproof-body"))) of
        true -> Fn;
        false -> xa_air_r4sc_rounds(Fn, 4)
    end.

%% Clone `fn` specialized to constant `(l1 = ka, l2 = kb)` and simplify with `fn-core + cfg-dce + sroa-cons`!
%% Returns the simplified specialized `air-fn` (with all blocks renamed by `sfx`), or nil if too large.
% local
xa_air_r4en_del_params(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false -> xa_air_r4en_del_params(al_cdr(Ps), maps:remove(xa_air_v_param_name(al_car(Ps)), M))
    end.

% local
% -spec xa_air_r4en_spec_case(any(), any(), any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r4en_spec_case(Fn, L1Nm, L2Nm, Ka, Kb, BaseSfx, Vt, Bi) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    B0 = al_at(Blocks, 0),
    Iv0 = xa_air_blk_insts(B0),
    Iv0b = xa_air_r4en_sub_b0(Iv0, 0, al_len(Iv0), L1Nm, L2Nm, Ka, Kb, nil),
    Nb0 = xa_air_mk_blk(
        0,
        xa_air_blk_name(B0),
        xa_air_blk_params(B0),
        Iv0b,
        xa_air_blk_term(B0),
        xa_air_blk_attrs(B0)
    ),
    B1 = xa_air_r2_apply_edits(Blocks, 0, Nb, al_put(#{}, 0, Nb0), nil),
    F0 = xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, B1))),
    F1 = xa_air_opt_l_fn_core(xa_air_opt_r4_sroa_cons_fn(xa_air_r2j_loop(F0, 48))),
    Blks2 = xa_air_fn_blocks(F1),
    Nb2 = al_len(Blks2),
    case (Nb2 > 28) of
        true -> nil;
        false ->
            Bids = xa_air_r4en_range(0, Nb2, nil),
            Ds = xa_air_r2eq_dset(Bids, Blks2, #{}, #{}),
            Dset = xa_air_r4en_del_params(xa_air_blk_params(al_at(Blks2, 0)), al_car(Ds)),
            BsetN = al_cdr(Ds),
            Sfx = xa_air_r2_pick_sfx(BaseSfx, maps:keys(Dset), maps:keys(BsetN), Vt, Bi, 0),
            Vren = xa_air_r2u_build_vren(maps:keys(Dset), Sfx, #{}),
            xa_air_r4en_ren_blks(Blks2, 0, Nb2, Vren, BsetN, Sfx, nil)
    end.

% local
% -spec xa_air_r4en_range(integer(), integer(), any()) -> any().
xa_air_r4en_range(I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> xa_air_r4en_range(al_wrap((I + 1)), N, al_cons(I, Acc))
    end.

% local
% -spec xa_air_r4en_sub_b0(list(), integer(), integer(), any(), any(), integer(), integer(), any()) -> any().
xa_air_r4en_sub_b0(Iv, I, N, L1, L2, Ka, Kb, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Iv, I),
            D = xa_air_r4_one_dst(Ins),
            case (D =:= L1) of
                true -> xa_air_r4en_sub_b0(
                    Iv,
                    al_wrap((I + 1)),
                    N,
                    L1,
                    L2,
                    Ka,
                    Kb,
                    al_cons(xa_air_mk_inst([[L1, "i64"]], "l.add", [['imm-i', Ka], ['imm-i', 0]], nil, nil, nil), Acc)
                );
                false -> case (D =:= L2) of
                    true -> xa_air_r4en_sub_b0(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        L1,
                        L2,
                        Ka,
                        Kb,
                        al_cons(xa_air_mk_inst([[L2, "i64"]], "l.add", [['imm-i', Kb], ['imm-i', 0]], nil, nil, nil), Acc)
                    );
                    false -> xa_air_r4en_sub_b0(Iv, al_wrap((I + 1)), N, L1, L2, Ka, Kb, al_cons(Ins, Acc))
                end
            end
    end.

% local
% -spec xa_air_r4en_ren_blks(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r4en_ren_blks(Blks, B, Nb, Vren, BsetN, Sfx, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Blks, B),
            Bnm = (al_str(xa_air_blk_name(Blk)) ++ Sfx),
            Ps1 = case (B =:= 0) of
                true -> nil;
                false -> xa_air_r4ml_ren_params(xa_air_blk_params(Blk), Vren, nil)
            end,
            Iv1 = xa_air_r2u_ren_insts(
                xa_air_blk_insts(Blk),
                0,
                al_len(xa_air_blk_insts(Blk)),
                Vren,
                BsetN,
                "",
                "",
                Sfx,
                nil
            ),
            Tm = xa_air_blk_term(Blk),
            Tm1 = xa_air_mk_term(
                xa_air_term_op(Tm),
                xa_air_r2u_ren_ops(xa_air_term_args(Tm), Vren, BsetN, "", "", Sfx, nil),
                xa_air_term_src(Tm),
                xa_air_term_attrs(Tm)
            ),
            xa_air_r4en_ren_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Vren,
                BsetN,
                Sfx,
                al_cons(xa_air_mk_blk(-1, Bnm, Ps1, Iv1, Tm1, xa_air_blk_attrs(Blk)), Acc)
            )
    end.

% local
% -spec xa_air_r4en_call_free_p(list(), integer(), integer()) -> any().
xa_air_r4en_call_free_p(Blks, B, Nb) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blks, B),
            At = xa_air_blk_attrs(Blk),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            case (al_truthy(xa_air_v_has_attr_p(At, "loop-header")) orelse
                al_truthy(xa_air_v_has_attr_p(At, "handler")) orelse
                (Top =:= "tailcall") orelse
                (Top =:= "tailcall.ind") orelse
                (not al_truthy(xa_air_r4ml_insts_ok(Iv, 0, al_len(Iv))))) of
                true -> nil;
                false -> xa_air_r4en_call_free_p(Blks, al_wrap((B + 1)), Nb)
            end
    end.

%% Specialize a call-free, loop-free function whose `b0` (with 0 preds) begins with `l1=(l.val.bits p0),
%% l2=(l.val.bits p1), l3=(l.add l1 l2), l5=(l.sub (i 24) l3)` onto the 6 permutation pairs with exact fallback.
xa_air_opt_r4_split_enum_fn(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    B0 = al_at(Blks, 0),
    Iv0 = xa_air_blk_insts(B0),
    Bi = xa_air_fn_blkidx(Fn),
    Vt = xa_air_fn_valtbl(Fn),
    Pri = xa_air_opt_blks_pri(Blks, Bi),
    PredsM = al_nth(0, Pri),
    It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        (Nb < 12) orelse
        (Nb > 96) orelse
        (al_len(Iv0) < 4) orelse
        al_pairp(maps:get(0, PredsM, nil)) orelse
        maps:is_key(al_str(xa_air_blk_name(B0)), It) orelse
        (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb))) orelse
        (not al_truthy(xa_air_r4en_call_free_p(Blks, 0, Nb)))) of
        true -> Fn;
        false ->
            I0 = al_at(Iv0, 0),
            I1 = al_at(Iv0, 1),
            I2 = al_at(Iv0, 2),
            I3 = al_at(Iv0, 3),
            L1 = xa_air_r4_one_dst(I0),
            L2 = xa_air_r4_one_dst(I1),
            L3 = xa_air_r4_one_dst(I2),
            L5 = xa_air_r4_one_dst(I3),
            case (not ((not (L1 =:= nil orelse L1 =:= [])) andalso
                (not (L2 =:= nil orelse L2 =:= [])) andalso
                (not (L3 =:= nil orelse L3 =:= [])) andalso
                (not (L5 =:= nil orelse L5 =:= [])) andalso
                al_null(xa_air_inst_facts(I0)) andalso
                al_null(xa_air_inst_facts(I1)) andalso
                (al_str(xa_air_inst_op(I0)) =:= "l.val.bits") andalso
                (al_str(xa_air_inst_op(I1)) =:= "l.val.bits") andalso
                (al_str(xa_air_inst_op(I2)) =:= "l.add") andalso
                (al_str(xa_air_inst_op(I3)) =:= "l.sub") andalso
                (xa_list_len(xa_air_inst_args(I2)) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(I2))) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(I2))) =:= L1) andalso
                (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(I2))) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(I2))) =:= L2) andalso
                (xa_list_len(xa_air_inst_args(I3)) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(I3))) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(I3))) =:= 24) andalso
                (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(I3))) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(I3))) =:= L3))) of
                true -> Fn;
                false ->
                    C01 = xa_air_r4en_spec_case(Fn, L1, L2, 0, 8, "_e01_", Vt, Bi),
                    C02 = case (C01 =:= nil orelse C01 =:= []) of
                        true -> nil;
                        false -> xa_air_r4en_spec_case(Fn, L1, L2, 0, 16, "_e02_", Vt, Bi)
                    end,
                    C10 = case (C02 =:= nil orelse C02 =:= []) of
                        true -> nil;
                        false -> xa_air_r4en_spec_case(Fn, L1, L2, 8, 0, "_e10_", Vt, Bi)
                    end,
                    C12 = case (C10 =:= nil orelse C10 =:= []) of
                        true -> nil;
                        false -> xa_air_r4en_spec_case(Fn, L1, L2, 8, 16, "_e12_", Vt, Bi)
                    end,
                    C20 = case (C12 =:= nil orelse C12 =:= []) of
                        true -> nil;
                        false -> xa_air_r4en_spec_case(Fn, L1, L2, 16, 0, "_e20_", Vt, Bi)
                    end,
                    C21 = case (C20 =:= nil orelse C20 =:= []) of
                        true -> nil;
                        false -> xa_air_r4en_spec_case(Fn, L1, L2, 16, 8, "_e21_", Vt, Bi)
                    end,
                    case (C21 =:= nil orelse C21 =:= []) of
                        true -> Fn;
                        false ->
                            FbNm = xa_air_opt_loop_fresh_blk("_r4efb_", "", 0, Bi, #{}),
                            Tk0 = al_put(#{}, FbNm, true),
                            D0Nm = xa_air_opt_loop_fresh_blk("_r4ed0_", "", 0, Bi, Tk0),
                            Tk1 = al_put(Tk0, D0Nm, true),
                            D1Nm = xa_air_opt_loop_fresh_blk("_r4ed1_", "", 0, Bi, Tk1),
                            Tk2 = al_put(Tk1, D1Nm, true),
                            D2Nm = xa_air_opt_loop_fresh_blk("_r4ed2_", "", 0, Bi, Tk2),
                            Tk3 = al_put(Tk2, D2Nm, true),
                            D1bNm = xa_air_opt_loop_fresh_blk("_r4ed1b_", "", 0, Bi, Tk3),
                            Tk4 = al_put(Tk3, D1bNm, true),
                            D2bNm = xa_air_opt_loop_fresh_blk("_r4ed2b_", "", 0, Bi, Tk4),
                            Tk5 = al_put(Tk4, D2bNm, true),
                            D2cNm = xa_air_opt_loop_fresh_blk("_r4ed2c_", "", 0, Bi, Tk5),
                            Tk6 = al_put(Tk5, D2cNm, true),
                            D3cNm = xa_air_opt_loop_fresh_blk("_r4ed3c_", "", 0, Bi, Tk6),
                            Tk7 = al_put(Tk6, D3cNm, true),
                            D4cNm = xa_air_opt_loop_fresh_blk("_r4ed4c_", "", 0, Bi, Tk7),
                            K0 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 0, Vt, #{}),
                            Vk0 = al_put(#{}, K0, true),
                            K1 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 1, Vt, Vk0),
                            Vk1 = al_put(Vk0, K1, true),
                            K2 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 2, Vt, Vk1),
                            Vk2 = al_put(Vk1, K2, true),
                            K3 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 3, Vt, Vk2),
                            Vk3 = al_put(Vk2, K3, true),
                            K4 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 4, Vt, Vk3),
                            Vk4 = al_put(Vk3, K4, true),
                            K5 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 5, Vt, Vk4),
                            Vk5 = al_put(Vk4, K5, true),
                            K6 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 6, Vt, Vk5),
                            Vk6 = al_put(Vk5, K6, true),
                            K7 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 7, Vt, Vk6),
                            Vk7 = al_put(Vk6, K7, true),
                            K8 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 8, Vt, Vk7),
                            FbIv = xa_air_r1_vec_slice(Iv0, 2, al_len(Iv0), nil),
                            FbBlk = xa_air_mk_blk(-1, FbNm, nil, FbIv, xa_air_blk_term(B0), ["cold"]),
                            B0New = xa_air_mk_blk(
                                0,
                                xa_air_blk_name(B0),
                                xa_air_blk_params(B0),
                                xa_air_list_to_vec([I0, I1, xa_air_mk_inst([[K0, "b1"]], "l.eq", [[var, L1], ['imm-i', 0]], nil, nil, nil)]),
                                xa_air_mk_term("br", [[var, K0], ['blk-ref', D0Nm, nil], ['blk-ref', D1Nm, nil]], nil, nil),
                                xa_air_blk_attrs(B0)
                            ),
                            E01 = al_str(xa_air_blk_name(al_car(C01))),
                            E02 = al_str(xa_air_blk_name(al_car(C02))),
                            E10 = al_str(xa_air_blk_name(al_car(C10))),
                            E12 = al_str(xa_air_blk_name(al_car(C12))),
                            E20 = al_str(xa_air_blk_name(al_car(C20))),
                            E21 = al_str(xa_air_blk_name(al_car(C21))),
                            Bd0 = xa_air_mk_blk(
                                -1,
                                D0Nm,
                                nil,
                                xa_air_list_to_vec([xa_air_mk_inst([[K1, "b1"]], "l.eq", [[var, L2], ['imm-i', 8]], nil, nil, nil)]),
                                xa_air_mk_term("br", [[var, K1], ['blk-ref', E01, nil], ['blk-ref', D1bNm, nil]], nil, nil),
                                nil
                            ),
                            Bd1b = xa_air_mk_blk(
                                -1,
                                D1bNm,
                                nil,
                                xa_air_list_to_vec([xa_air_mk_inst([[K2, "b1"]], "l.eq", [[var, L2], ['imm-i', 16]], nil, nil, nil)]),
                                xa_air_mk_term("br", [[var, K2], ['blk-ref', E02, nil], ['blk-ref', FbNm, nil]], nil, nil),
                                nil
                            ),
                            Bd1 = xa_air_mk_blk(
                                -1,
                                D1Nm,
                                nil,
                                xa_air_list_to_vec([xa_air_mk_inst([[K3, "b1"]], "l.eq", [[var, L1], ['imm-i', 8]], nil, nil, nil)]),
                                xa_air_mk_term("br", [[var, K3], ['blk-ref', D2Nm, nil], ['blk-ref', D2bNm, nil]], nil, nil),
                                nil
                            ),
                            Bd2 = xa_air_mk_blk(
                                -1,
                                D2Nm,
                                nil,
                                xa_air_list_to_vec([xa_air_mk_inst([[K4, "b1"]], "l.eq", [[var, L2], ['imm-i', 0]], nil, nil, nil)]),
                                xa_air_mk_term("br", [[var, K4], ['blk-ref', E10, nil], ['blk-ref', D2cNm, nil]], nil, nil),
                                nil
                            ),
                            Bd2c = xa_air_mk_blk(
                                -1,
                                D2cNm,
                                nil,
                                xa_air_list_to_vec([xa_air_mk_inst([[K5, "b1"]], "l.eq", [[var, L2], ['imm-i', 16]], nil, nil, nil)]),
                                xa_air_mk_term("br", [[var, K5], ['blk-ref', E12, nil], ['blk-ref', FbNm, nil]], nil, nil),
                                nil
                            ),
                            Bd2b = xa_air_mk_blk(
                                -1,
                                D2bNm,
                                nil,
                                xa_air_list_to_vec([xa_air_mk_inst([[K6, "b1"]], "l.eq", [[var, L1], ['imm-i', 16]], nil, nil, nil)]),
                                xa_air_mk_term("br", [[var, K6], ['blk-ref', D3cNm, nil], ['blk-ref', FbNm, nil]], nil, nil),
                                nil
                            ),
                            Bd3c = xa_air_mk_blk(
                                -1,
                                D3cNm,
                                nil,
                                xa_air_list_to_vec([xa_air_mk_inst([[K7, "b1"]], "l.eq", [[var, L2], ['imm-i', 0]], nil, nil, nil)]),
                                xa_air_mk_term("br", [[var, K7], ['blk-ref', E20, nil], ['blk-ref', D4cNm, nil]], nil, nil),
                                nil
                            ),
                            Bd4c = xa_air_mk_blk(
                                -1,
                                D4cNm,
                                nil,
                                xa_air_list_to_vec([xa_air_mk_inst([[K8, "b1"]], "l.eq", [[var, L2], ['imm-i', 8]], nil, nil, nil)]),
                                xa_air_mk_term("br", [[var, K8], ['blk-ref', E21, nil], ['blk-ref', FbNm, nil]], nil, nil),
                                nil
                            ),
                            OrigTail = xa_air_r1_vec_slice(Blks, 1, Nb, nil),
                            AllExtra = xa_append_fast(
                                [Bd0, Bd1b, Bd1, Bd2, Bd2c, Bd2b, Bd3c, Bd4c],
                                xa_append_fast(
                                    C01,
                                    xa_append_fast(
                                        C02,
                                        xa_append_fast(C10, xa_append_fast(C12, xa_append_fast(C20, xa_append_fast(C21, [FbBlk]))))
                                    )
                                )
                            ),
                            BAll = xa_air_list_to_vec(al_cons(B0New, xa_append_fast(AllExtra, lists:reverse(xa_air_opt_gvn_prefix(OrigTail, 0, al_len(OrigTail), nil))))),
                            xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, BAll))
                    end
            end
    end.

% local
xa_air_r4dp_has_abi_p(Attrs) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Attrs)) andalso (al_str(al_car(al_car(Attrs))) =:= "abi")) of
            true -> true;
            false -> xa_air_r4dp_has_abi_p(al_cdr(Attrs))
        end
    end.

% local
% -spec xa_air_r4dp_find_dead_param(any(), any(), list(), integer(), integer()) -> any().
xa_air_r4dp_find_dead_param(Fn, Ps, Blks, Nb, Idx) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> -1;
        false ->
            P = al_car(Ps),
            Pnm = xa_air_v_param_name(P),
            case ((Idx > 0) andalso
                (not al_truthy(xa_air_r4jp_uses_in_p(xa_air_r4en_range(0, Nb, nil), Blks, Pnm))) andalso
                al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_put(#{}, Pnm, true)))) of
                true -> Idx;
                false -> xa_air_r4dp_find_dead_param(Fn, al_cdr(Ps), Blks, Nb, al_wrap((Idx + 1)))
            end
    end.

%% Verify EVERY `call` and `tailcall` across `fns` to `nm` has exact arity `np` (and optionally var arg at `req-var-idx`).
% local
% -spec xa_air_r4dp_callers_arity_ok(any(), any(), integer(), integer(), any()) -> any().
xa_air_r4dp_callers_arity_ok(Fns, Nm, Np, ReqVarIdx, SkipNm) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> true;
        false ->
            Fn = al_car(Fns),
            Blks = xa_air_fn_blocks(Fn),
            case ((not (SkipNm =:= nil orelse SkipNm =:= [])) andalso (al_str(xa_air_fn_name(Fn)) =:= SkipNm)) of
                true -> xa_air_r4dp_callers_arity_ok(al_cdr(Fns), Nm, Np, ReqVarIdx, SkipNm);
                false ->
                    case al_truthy(xa_air_r4dp_blks_arity_ok(Blks, 0, al_len(Blks), Nm, Np, ReqVarIdx)) of
                        true -> xa_air_r4dp_callers_arity_ok(al_cdr(Fns), Nm, Np, ReqVarIdx, SkipNm);
                        false -> nil
                    end
            end
    end.

% local
% -spec xa_air_r4dp_blks_arity_ok(list(), integer(), integer(), any(), integer(), integer()) -> any().
xa_air_r4dp_blks_arity_ok(Blks, B, Nb, Nm, Np, ReqVarIdx) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            TmOk = case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (al_str(xa_air_term_op(Tm)) =:= "tailcall") andalso
                al_pairp(xa_air_term_args(Tm)) andalso
                (xa_air_v_op_tag(al_car(xa_air_term_args(Tm))) =:= 'imm-sym') andalso
                (al_str(xa_air_v_op_arg1(al_car(xa_air_term_args(Tm)))) =:= Nm)) of
                true ->
                    As = al_cdr(xa_air_term_args(Tm)),
                    ((xa_list_len(As) =:= Np) andalso
                        ((ReqVarIdx < 0) orelse (xa_air_v_op_tag(al_nth(ReqVarIdx, As)) =:= var)));
                false -> true
            end,
            case (al_truthy(TmOk) andalso
                al_truthy(xa_air_r4dp_iv_arity_ok(Iv, 0, al_len(Iv), Nm, Np, ReqVarIdx))) of
                true -> xa_air_r4dp_blks_arity_ok(Blks, al_wrap((B + 1)), Nb, Nm, Np, ReqVarIdx);
                false -> nil
            end
    end.

% local
% -spec xa_air_r4dp_iv_arity_ok(list(), integer(), integer(), any(), integer(), integer()) -> any().
xa_air_r4dp_iv_arity_ok(Iv, I, N, Nm, Np, ReqVarIdx) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case ((Op =:= "call") andalso
                (is_list(As) andalso As =/= []) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                (al_str(xa_air_v_op_arg1(al_car(As))) =:= Nm)) of
                true ->
                    Cargs = al_cdr(As),
                    case ((xa_list_len(Cargs) =:= Np) andalso
                        ((ReqVarIdx < 0) orelse (xa_air_v_op_tag(al_nth(ReqVarIdx, Cargs)) =:= var))) of
                        true -> xa_air_r4dp_iv_arity_ok(Iv, al_wrap((I + 1)), N, Nm, Np, ReqVarIdx);
                        false -> nil
                    end;
                false -> xa_air_r4dp_iv_arity_ok(Iv, al_wrap((I + 1)), N, Nm, Np, ReqVarIdx)
            end
    end.

% local
xa_air_r4dp_collect(AllFns, Fns, PtwM, BadM, DpM) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> DpM;
        false ->
            Fn = al_car(Fns),
            Nm = al_str(xa_air_fn_name(Fn)),
            At = xa_air_fn_attrs(Fn),
            Ps = xa_air_fn_params(Fn),
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            case ((not maps:is_key(Nm, PtwM)) orelse
                maps:is_key(Nm, BadM) orelse
                (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
                al_truthy(xa_air_v_has_attr_p(At, "raw-mv")) orelse
                al_truthy(xa_air_v_has_attr_p(At, "ffi-export")) orelse
                al_truthy(xa_air_r4dp_has_abi_p(At)) orelse
                (not (xa_list_len(xa_air_fn_rets(Fn)) =:= 1)) orelse
                (xa_list_len(Ps) < 2)) of
                true -> xa_air_r4dp_collect(AllFns, al_cdr(Fns), PtwM, BadM, DpM);
                false ->
                    Bi = xa_air_fn_blkidx(Fn),
                    PredsM = al_nth(0, xa_air_opt_blks_pri(Blks, Bi)),
                    It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                    B0Ok = (al_null(maps:get(0, PredsM, nil)) andalso
                        (not maps:is_key(al_str(xa_air_blk_name(al_at(Blks, 0))), It))),
                    Di = case al_truthy(B0Ok) of
                        true -> xa_air_r4dp_find_dead_param(Fn, Ps, Blks, Nb, 0);
                        false -> -1
                    end,
                    Dp1 = case ((Di > 0) andalso al_truthy(xa_air_r4dp_callers_arity_ok(AllFns, Nm, xa_list_len(Ps), -1, nil))) of
                        true -> al_put(DpM, Nm, al_cons(Di, xa_list_len(Ps)));
                        false -> DpM
                    end,
                    xa_air_r4dp_collect(AllFns, al_cdr(Fns), PtwM, BadM, Dp1)
            end
    end.

% local
% -spec xa_air_r4dp_rw_iv(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r4dp_rw_iv(Iv, I, N, DpM, Acc, Chg) ->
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
            case ((Op =:= "call") andalso
                (is_list(As) andalso As =/= []) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym')) of
                true ->
                    Cnm = al_str(xa_air_v_op_arg1(al_car(As))),
                    Dp = maps:get(Cnm, DpM, nil),
                    Cargs = al_cdr(As),
                    HitDp = ((not (Dp =:= nil orelse Dp =:= [])) andalso (xa_list_len(Cargs) =:= al_cdr(Dp))),
                    Ins1 = case al_truthy(HitDp) of
                        true ->
                            xa_air_mk_inst(
                                xa_air_inst_dsts(Ins),
                                Op,
                                al_cons(al_car(As), xa_air_r4d2_drop_nth(Cargs, al_car(Dp), 0, nil)),
                                xa_air_inst_facts(Ins),
                                xa_air_inst_src(Ins),
                                xa_air_inst_attrs(Ins)
                            );
                        false -> Ins
                    end,
                    xa_air_r4dp_rw_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        DpM,
                        al_cons(Ins1, Acc),
                        case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> HitDp end
                    );
                false -> xa_air_r4dp_rw_iv(Iv, al_wrap((I + 1)), N, DpM, al_cons(Ins, Acc), Chg)
            end
    end.

% local
% -spec xa_air_r4dp_rw_blks(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r4dp_rw_blks(Blks, B, Nb, DpM, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blks
end, Chg);
        false ->
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            R = xa_air_r4dp_rw_iv(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), DpM, nil, nil),
            THit = case (not (Tm =:= nil orelse Tm =:= [])) of
                true ->
                    case (al_str(xa_air_term_op(Tm)) =:= "tailcall") of
                        true ->
                            case al_pairp(xa_air_term_args(Tm)) of
                                true ->
                                    case (xa_air_v_op_tag(al_car(xa_air_term_args(Tm))) =:= 'imm-sym') of
                                        true ->
                                            begin
                                                Cnm = al_str(xa_air_v_op_arg1(al_car(xa_air_term_args(Tm)))),
                                                Dp = maps:get(Cnm, DpM, nil),
                                                ((not (Dp =:= nil orelse Dp =:= [])) andalso
                                                    (xa_list_len(al_cdr(xa_air_term_args(Tm))) =:= al_cdr(Dp)))
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Tm1 = case al_truthy(THit) of
                true ->
                    Tas = xa_air_term_args(Tm),
                    Dp_1 = maps:get(al_str(xa_air_v_op_arg1(al_car(Tas))), DpM, nil),
                    xa_air_mk_term(
                        "tailcall",
                        al_cons(al_car(Tas), xa_air_r4d2_drop_nth(al_cdr(Tas), al_car(Dp_1), 0, nil)),
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    );
                false -> Tm
            end,
            Bchg = case al_cdr(R) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> THit end,
            Nbk = case al_truthy(Bchg) of
                true ->
                    xa_air_mk_blk(
                        B,
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        al_car(R),
                        Tm1,
                        xa_air_blk_attrs(Blk)
                    );
                false -> Blk
            end,
            xa_air_r4dp_rw_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                DpM,
                al_cons(Nbk, Acc),
                case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Bchg end
            )
    end.

% local
xa_air_r4dp_rw_fn(Fn, DpM) ->
    Nm = al_str(xa_air_fn_name(Fn)),
    Dp = maps:get(Nm, DpM, nil),
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    R = xa_air_r4dp_rw_blks(Blks, 0, Nb, DpM, nil, nil),
    B1 = al_car(R),
    Ps1 = case (not (Dp =:= nil orelse Dp =:= [])) of
        true -> xa_air_r4d2_drop_nth(xa_air_fn_params(Fn), al_car(Dp), 0, nil);
        false -> xa_air_fn_params(Fn)
    end,
    B2 = case (not (Dp =:= nil orelse Dp =:= [])) of
        true ->
            E0 = al_at(B1, 0),
            Ne0 = xa_air_mk_blk(
                0,
                xa_air_blk_name(E0),
                Ps1,
                xa_air_blk_insts(E0),
                xa_air_blk_term(E0),
                xa_air_blk_attrs(E0)
            ),
            xa_air_r2_apply_edits(B1, 0, Nb, al_put(#{}, 0, Ne0), nil);
        false -> B1
    end,
    case ((Dp =:= nil orelse Dp =:= []) andalso (not al_truthy(al_cdr(R)))) of
        true -> Fn;
        false ->
            F1 = xa_air_mk_fn(
                xa_air_fn_name(Fn),
                Ps1,
                xa_air_fn_rets(Fn),
                xa_air_fn_effects(Fn),
                xa_air_fn_caps(Fn),
                B2,
                #{},
                nil,
                #{},
                xa_air_fn_attrs(Fn)
            ),
            xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(F1, B2))
    end.

% local
xa_air_r4dp_map_fns(Fns, DpM, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_r4dp_map_fns(al_cdr(Fns), DpM, al_cons(xa_air_r4dp_rw_fn(al_car(Fns), DpM), Acc))
    end.

%% Collect every function symbol appearing anywhere other than as the direct callee of a `call`/`tailcall` (fail-closed!).
% local
xa_air_r4dp_bad_ops(Ops, Wl, M) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> case (Wl =:= nil orelse Wl =:= []) of
            true -> M;
            false -> xa_air_r4dp_bad_ops(al_car(Wl), al_cdr(Wl), M)
        end;
        false -> A = al_car(Ops),
        Tg = xa_air_v_op_tag(A),
        case (Tg =:= 'imm-sym') of
            true -> xa_air_r4dp_bad_ops(al_cdr(Ops), Wl, al_put(M, al_str(xa_air_v_op_arg1(A)), true));
            false -> case (Tg =:= 'blk-ref') of
                true -> xa_air_r4dp_bad_ops(xa_air_v_op_arg2(A), al_cons(al_cdr(Ops), Wl), M);
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_r4dp_bad_ops([al_nth(2, A)], al_cons(al_cdr(Ops), Wl), M);
                    false -> xa_air_r4dp_bad_ops(al_cdr(Ops), Wl, M)
                end
            end
        end
    end.

% local
% -spec xa_air_r4dp_bad_iv(list(), integer(), integer(), any()) -> any().
xa_air_r4dp_bad_iv(Iv, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ops = case ((Op =:= "call") andalso
                (is_list(As) andalso As =/= []) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym')) of
                true -> al_cdr(As);
                false -> As
            end,
            xa_air_r4dp_bad_iv(Iv, al_wrap((I + 1)), N, xa_air_r4dp_bad_ops(Ops, nil, M))
    end.

% local
% -spec xa_air_r4dp_bad_blks(list(), integer(), integer(), any()) -> any().
xa_air_r4dp_bad_blks(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            M1 = xa_air_r4dp_bad_iv(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), M),
            Tops = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false ->
                    As = xa_air_term_args(Tm),
                    case ((al_str(xa_air_term_op(Tm)) =:= "tailcall") andalso
                        (is_list(As) andalso As =/= []) andalso
                        (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym')) of
                        true -> al_cdr(As);
                        false -> As
                    end
            end,
            xa_air_r4dp_bad_blks(Blks, al_wrap((B + 1)), Nb, xa_air_r4dp_bad_ops(Tops, nil, M1))
    end.

% local
xa_air_r4dp_collect_bad(Fns, M) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> M;
        false ->
            Blks = xa_air_fn_blocks(al_car(Fns)),
            xa_air_r4dp_collect_bad(al_cdr(Fns), xa_air_r4dp_bad_blks(Blks, 0, al_len(Blks), M))
    end.

xa_air_opt_r4_ptw_dead_ret_fns(Fns) ->
    PtwM = xa_air_r3_ptw_twins_map(Fns),
    BadM = xa_air_r4dp_collect_bad(Fns, #{}),
    DpM = xa_air_r4dp_collect(Fns, Fns, PtwM, BadM, #{}),
    case (al_len(DpM) =:= 0) of
        true -> Fns;
        false -> xa_air_r4dp_map_fns(Fns, DpM, nil)
    end.

xa_air_opt_r4_post_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            F0 = xa_air_opt_r4_sink_b0_cmp_fn(Fn),
            F1 = xa_air_opt_r4_push_jparam_fn(F0),
            F2 = xa_air_opt_r4_rec_mv_leaf_fn(F1),
            F3 = xa_air_opt_r4_simp_select_store_fn(F2),
            F4 = xa_air_opt_r4_promote_loop_slot_fn(F3),
            F5 = xa_air_opt_r4_i32_sar3_fn(F4),
            F6 = xa_air_opt_r4_sroa_cons_fn(F5),
            xa_air_opt_r5_post_fn(F6)
    end.

% local
xa_air_r4uf_param_safe_fix_p(P) ->
    case ((not (al_str(xa_air_v_param_type(P)) =:= "val")) orelse (xa_list_len(P) < 3)) of
        true -> nil;
        false -> xa_air_r4uf_facts_ok(al_nth(2, P), nil, nil)
    end.

% local
xa_air_r4uf_facts_ok(Fs, HasFix, HasRng) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> case al_truthy(HasFix) of true -> HasRng; false -> nil end;
        false -> case (al_str(al_car(Fs)) =:= "fix") of
            true -> xa_air_r4uf_facts_ok(al_cdr(Fs), true, HasRng);
            false -> case (al_pairp(al_car(Fs)) andalso
                (al_str(al_car(al_car(Fs))) =:= "range") andalso
                (xa_list_len(al_car(Fs)) =:= 3) andalso
                al_truthy(xa_air_s3_fixnum_p(al_nth(1, al_car(Fs)))) andalso
                al_truthy(xa_air_s3_fixnum_p(al_nth(2, al_car(Fs)))) andalso
                (al_nth(1, al_car(Fs)) >= -1000000000000000) andalso
                (al_nth(2, al_car(Fs)) =< 1000000000000000)) of
                true -> xa_air_r4uf_facts_ok(al_cdr(Fs), HasFix, true);
                false -> xa_air_r4uf_facts_ok(al_cdr(Fs), HasFix, HasRng)
            end
        end
    end.

% local
% -spec xa_air_r4uf_cmp_op_p(string()) -> any().
xa_air_r4uf_cmp_op_p(Op) ->
    ((Op =:= "l.ge") orelse
        (Op =:= "l.lt") orelse
        (Op =:= "l.le") orelse
        (Op =:= "l.gt") orelse
        (Op =:= "l.eq") orelse
        (Op =:= "l.ne")).

%% Check every instruction & terminator in `fn`: verify `vb` is used ONLY in `l.sar vb 3`, `cmp vb 8*m`, or `l.add vb 8*m`,
%% `add` result ONLY in `l.fix.word`, `fix.word` ONLY as arg `pidx` of self-call to `fname`, AND EVERY self-call in `fn`
%% has exact arity `np` with arg `pidx` in `fw-m` and ZERO self-`tailcall`s!
% local
% -spec xa_air_r4uf_all_self_calls_ok(list(), integer(), integer(), any(), integer(), integer(), any()) -> any().
xa_air_r4uf_all_self_calls_ok(Blks, B, Nb, Fname, Pidx, Np, FwM) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            SelfTc = ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (al_str(xa_air_term_op(Tm)) =:= "tailcall") andalso
                al_pairp(xa_air_term_args(Tm)) andalso
                (xa_air_v_op_tag(al_car(xa_air_term_args(Tm))) =:= 'imm-sym') andalso
                (al_str(xa_air_v_op_arg1(al_car(xa_air_term_args(Tm)))) =:= Fname)),
            case (al_truthy(SelfTc) orelse
                (not al_truthy(xa_air_r4uf_iv_self_calls_ok(
                    xa_air_blk_insts(Blk),
                    0,
                    al_len(xa_air_blk_insts(Blk)),
                    Fname,
                    Pidx,
                    Np,
                    FwM
                )))) of
                true -> nil;
                false -> xa_air_r4uf_all_self_calls_ok(Blks, al_wrap((B + 1)), Nb, Fname, Pidx, Np, FwM)
            end
    end.

% local
% -spec xa_air_r4uf_iv_self_calls_ok(list(), integer(), integer(), any(), integer(), integer(), any()) -> any().
xa_air_r4uf_iv_self_calls_ok(Iv, I, N, Fname, Pidx, Np, FwM) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case ((Op =:= "call") andalso
                (is_list(As) andalso As =/= []) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                (al_str(xa_air_v_op_arg1(al_car(As))) =:= Fname)) of
                true ->
                    Cargs = al_cdr(As),
                    case ((xa_list_len(Cargs) =:= Np) andalso
                        (xa_air_v_op_tag(al_nth(Pidx, Cargs)) =:= var) andalso
                        maps:is_key(xa_air_v_op_arg1(al_nth(Pidx, Cargs)), FwM)) of
                        true -> xa_air_r4uf_iv_self_calls_ok(Iv, al_wrap((I + 1)), N, Fname, Pidx, Np, FwM);
                        false -> nil
                    end;
                false -> xa_air_r4uf_iv_self_calls_ok(Iv, al_wrap((I + 1)), N, Fname, Pidx, Np, FwM)
            end
    end.

% local
% -spec xa_air_r4uf_check_vb(any(), list(), integer(), any(), integer(), integer(), any()) -> any().
xa_air_r4uf_check_vb(Fn, Blks, Nb, Fname, Pidx, Np, Vb) ->
    ARes = xa_air_r4uf_scan_vb(Blks, 0, Nb, Vb, #{}, #{}, true),
    case ((not al_truthy(al_nth(0, ARes))) orelse
        (not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_nth(2, ARes))))) of
        true -> nil;
        false ->
            AddM = al_nth(1, ARes),
            FRes = xa_air_r4uf_scan_adds(Blks, 0, Nb, AddM, #{}, true),
            case (not al_truthy(al_car(FRes))) of
                true -> nil;
                false ->
                    FwM = al_cdr(FRes),
                    case (al_truthy(xa_air_r4uf_scan_fws(Blks, 0, Nb, Fname, Pidx, FwM)) andalso
                        al_truthy(xa_air_r4uf_all_self_calls_ok(Blks, 0, Nb, Fname, Pidx, Np, FwM)) andalso
                        al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, FwM))) of
                        true -> [AddM, FwM];
                        false -> nil
                    end
            end
    end.

% local
% -spec xa_air_r4uf_scan_vb(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r4uf_scan_vb(Blks, B, Nb, Vb, AddM, SarM, Ok) ->
    case ((not al_truthy(Ok)) orelse (B >= Nb)) of
        true -> [Ok, AddM, SarM];
        false ->
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                maps:is_key(Vb, xa_air_r4_collect_vars_ops(xa_air_term_args(Tm), #{}))) of
                true -> [nil, AddM, SarM];
                false ->
                    R = xa_air_r4uf_scan_vb_iv(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), Vb, AddM, SarM),
                    xa_air_r4uf_scan_vb(Blks, al_wrap((B + 1)), Nb, Vb, al_nth(1, R), al_nth(2, R), al_nth(0, R))
            end
    end.

% local
% -spec xa_air_r4uf_scan_vb_iv(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r4uf_scan_vb_iv(Iv, I, N, Vb, AddM, SarM) ->
    case (I >= N) of
        true -> [true, AddM, SarM];
        false ->
            Ins = al_at(Iv, I),
            Vs = xa_air_r4_inst_vars(Ins, #{}),
            case (not maps:is_key(Vb, Vs)) of
                true -> xa_air_r4uf_scan_vb_iv(Iv, al_wrap((I + 1)), N, Vb, AddM, SarM);
                false ->
                    Op = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    D = xa_air_r4_one_dst(Ins),
                    case ((Op =:= "l.sar") andalso
                        (not (D =:= nil orelse D =:= [])) andalso
                        al_null(xa_air_inst_facts(Ins)) andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, As)) =:= Vb) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                        true -> xa_air_r4uf_scan_vb_iv(Iv, al_wrap((I + 1)), N, Vb, AddM, al_put(SarM, D, true));
                        false -> case (al_truthy(xa_air_r4uf_cmp_op_p(Op)) andalso
                            (not (D =:= nil orelse D =:= [])) andalso
                            al_null(xa_air_inst_facts(Ins)) andalso
                            (xa_list_len(As) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                            (xa_air_v_op_arg1(al_nth(0, As)) =:= Vb) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                            al_truthy(begin
                                M = xa_air_v_op_arg1(al_nth(1, As)),
                                ((M >= -1000000000000000) andalso (M =< 1000000000000000) andalso ((M band 7) =:= 0))
                            end)) of
                            true -> xa_air_r4uf_scan_vb_iv(Iv, al_wrap((I + 1)), N, Vb, AddM, SarM);
                            false -> case ((Op =:= "l.add") andalso
                                (not (D =:= nil orelse D =:= [])) andalso
                                al_null(xa_air_inst_facts(Ins)) andalso
                                (xa_list_len(As) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(0, As)) =:= Vb) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                                al_truthy(begin
                                    M_1 = xa_air_v_op_arg1(al_nth(1, As)),
                                    ((M_1 >= -8192) andalso (M_1 =< 8192) andalso ((M_1 band 7) =:= 0))
                                end)) of
                                true -> xa_air_r4uf_scan_vb_iv(
                                    Iv,
                                    al_wrap((I + 1)),
                                    N,
                                    Vb,
                                    al_put(AddM, D, al_div(xa_air_v_op_arg1(al_nth(1, As)), 8)),
                                    SarM
                                );
                                false -> [nil, AddM, SarM]
                            end
                        end
                    end
            end
    end.

% local
% -spec xa_air_r4uf_scan_adds(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r4uf_scan_adds(Blks, B, Nb, AddM, FwM, Ok) ->
    case ((not al_truthy(Ok)) orelse (B >= Nb)) of
        true -> al_cons(Ok, FwM);
        false ->
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                al_truthy(xa_air_r4jt_overlap_p(maps:keys(AddM), xa_air_r4_collect_vars_ops(xa_air_term_args(Tm), #{})))) of
                true -> al_cons(nil, FwM);
                false ->
                    R = xa_air_r4uf_scan_adds_iv(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), AddM, FwM),
                    xa_air_r4uf_scan_adds(Blks, al_wrap((B + 1)), Nb, AddM, al_cdr(R), al_car(R))
            end
    end.

% local
% -spec xa_air_r4uf_scan_adds_iv(list(), integer(), integer(), any(), any()) -> any().
xa_air_r4uf_scan_adds_iv(Iv, I, N, AddM, FwM) ->
    case (I >= N) of
        true -> al_cons(true, FwM);
        false ->
            Ins = al_at(Iv, I),
            Vs = xa_air_r4_inst_vars(Ins, #{}),
            case (not al_truthy(xa_air_r4jt_overlap_p(maps:keys(AddM), Vs))) of
                true -> xa_air_r4uf_scan_adds_iv(Iv, al_wrap((I + 1)), N, AddM, FwM);
                false ->
                    Op = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    D = xa_air_r4_one_dst(Ins),
                    case ((Op =:= "l.fix.word") andalso
                        (not (D =:= nil orelse D =:= [])) andalso
                        al_null(xa_air_inst_facts(Ins)) andalso
                        (xa_list_len(As) =:= 1) andalso
                        (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                        maps:is_key(xa_air_v_op_arg1(al_car(As)), AddM)) of
                        true ->
                            xa_air_r4uf_scan_adds_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                AddM,
                                al_put(FwM, D, xa_air_v_op_arg1(al_car(As)))
                            );
                        false -> al_cons(nil, FwM)
                    end
            end
    end.

% local
% -spec xa_air_r4uf_scan_fws(list(), integer(), integer(), any(), integer(), any()) -> any().
xa_air_r4uf_scan_fws(Blks, B, Nb, Fname, Pidx, FwM) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                al_truthy(xa_air_r4jt_overlap_p(maps:keys(FwM), xa_air_r4_collect_vars_ops(xa_air_term_args(Tm), #{})))) of
                true -> nil;
                false ->
                    case al_truthy(xa_air_r4uf_scan_fws_iv(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), Fname, Pidx, FwM)) of
                        true -> xa_air_r4uf_scan_fws(Blks, al_wrap((B + 1)), Nb, Fname, Pidx, FwM);
                        false -> nil
                    end
            end
    end.

% local
% -spec xa_air_r4uf_scan_fws_iv(list(), integer(), integer(), any(), integer(), any()) -> any().
xa_air_r4uf_scan_fws_iv(Iv, I, N, Fname, Pidx, FwM) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Iv, I),
            Vs = xa_air_r4_inst_vars(Ins, #{}),
            case (not al_truthy(xa_air_r4jt_overlap_p(maps:keys(FwM), Vs))) of
                true -> xa_air_r4uf_scan_fws_iv(Iv, al_wrap((I + 1)), N, Fname, Pidx, FwM);
                false ->
                    Op = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    case ((Op =:= "call") andalso
                        (is_list(As) andalso As =/= []) andalso
                        (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                        (al_str(xa_air_v_op_arg1(al_car(As))) =:= Fname) andalso
                        (xa_list_len(al_cdr(As)) > Pidx) andalso
                        (xa_air_v_op_tag(al_nth(Pidx, al_cdr(As))) =:= var) andalso
                        maps:is_key(xa_air_v_op_arg1(al_nth(Pidx, al_cdr(As))), FwM) andalso
                        (not al_truthy(xa_air_r4jt_overlap_p(
                            maps:keys(FwM),
                            xa_air_r4_collect_vars_ops(xa_air_r4d2_drop_nth(al_cdr(As), Pidx, 0, nil), #{})
                        )))) of
                        true -> xa_air_r4uf_scan_fws_iv(Iv, al_wrap((I + 1)), N, Fname, Pidx, FwM);
                        false -> nil
                    end
            end
    end.

% local
xa_air_r4uf_match_fn(AllFns, Fn, PtwM, BadM) ->
    Nm = al_str(xa_air_fn_name(Fn)),
    At = xa_air_fn_attrs(Fn),
    Ps = xa_air_fn_params(Fn),
    Np = xa_list_len(Ps),
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    case ((not maps:is_key(Nm, PtwM)) orelse
        maps:is_key(Nm, BadM) orelse
        (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        al_truthy(xa_air_v_has_attr_p(At, "raw-mv")) orelse
        al_truthy(xa_air_v_has_attr_p(At, "ffi-export")) orelse
        al_truthy(xa_air_r4dp_has_abi_p(At)) orelse
        (Np < 2) orelse
        (not al_truthy(xa_air_r4_no_reg_p(Blks, 0, Nb)))) of
        true -> nil;
        false ->
            B0 = al_at(Blks, 0),
            Iv0 = xa_air_blk_insts(B0),
            Tm0 = xa_air_blk_term(B0),
            Bi = xa_air_fn_blkidx(Fn),
            PredsM = al_nth(0, xa_air_opt_blks_pri(Blks, Bi)),
            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
            I0 = case (al_len(Iv0) > 0) of
                true -> al_at(Iv0, 0);
                false -> nil
            end,
            case ((I0 =:= nil orelse I0 =:= []) orelse
                al_pairp(maps:get(0, PredsM, nil)) orelse
                maps:is_key(al_str(xa_air_blk_name(B0)), It) orelse
                (not (al_str(xa_air_inst_op(I0)) =:= "l.val.bits")) orelse
                (not al_null(xa_air_inst_facts(I0))) orelse
                (not (xa_list_len(xa_air_inst_args(I0)) =:= 1)) orelse
                (not (xa_air_v_op_tag(al_car(xa_air_inst_args(I0))) =:= var))) of
                true -> nil;
                false ->
                    Pnm = xa_air_v_op_arg1(al_car(xa_air_inst_args(I0))),
                    Vb = xa_air_r4_one_dst(I0),
                    Pidx = xa_air_r4sp_find_iv_pos(Ps, Pnm, 0),
                    case ((Pidx =< 0) orelse
                        (Vb =:= nil orelse Vb =:= []) orelse
                        (not al_truthy(xa_air_r4uf_param_safe_fix_p(al_nth(Pidx, Ps)))) orelse
                        al_truthy(xa_air_r4jp_uses_outside_p(Blks, 0, Nb, 0, #{}, Pnm)) orelse
                        al_truthy(xa_air_r4jp_iv_uses(Iv0, 1, al_len(Iv0), Pnm)) orelse
                        ((not (Tm0 =:= nil orelse Tm0 =:= [])) andalso
                            maps:is_key(Pnm, xa_air_r4_collect_vars_ops(xa_air_term_args(Tm0), #{}))) orelse
                        (not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_put(al_put(#{}, Pnm, true), Vb, true)))) orelse
                        (not al_truthy(xa_air_r4dp_callers_arity_ok(AllFns, Nm, Np, Pidx, Nm)))) of
                        true -> nil;
                        false ->
                            Chk = xa_air_r4uf_check_vb(Fn, Blks, Nb, Nm, Pidx, Np, Vb),
                            case ((Chk =:= nil orelse Chk =:= []) orelse (al_len(al_nth(1, Chk)) =:= 0)) of
                                true -> nil;
                                false -> [Pidx, Pnm, Vb, al_nth(0, Chk), al_nth(1, Chk), Np]
                            end
                    end
            end
    end.

%% Rewrite `F` itself: change param `pidx` to `(pnm i64)`, drop `l.val.bits pnm`, replace `l.sar vb 3 -> pnm`,
%% `cmp vb 8*m -> cmp pnm m`, `l.add vb 8*m -> l.add pnm m`, drop `l.fix.word`, pass `add` dst directly in self-call!
% local
% -spec xa_air_r4uf_rw_self_iv(list(), integer(), integer(), any(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r4uf_rw_self_iv(Iv, I, N, Fname, Pidx, Pnm, Vb, AddM, FwM, SubM, Acc) ->
    case (I >= N) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), SubM);
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D = xa_air_r4_one_dst(Ins),
            case ((Op =:= "l.val.bits") andalso (D =:= Vb)) of
                true -> xa_air_r4uf_rw_self_iv(Iv, al_wrap((I + 1)), N, Fname, Pidx, Pnm, Vb, AddM, FwM, SubM, Acc);
                false -> case ((Op =:= "l.sar") andalso
                    (not (D =:= nil orelse D =:= [])) andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                    (xa_air_v_op_arg1(al_nth(0, As)) =:= Vb)) of
                    true -> xa_air_r4uf_rw_self_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Fname,
                        Pidx,
                        Pnm,
                        Vb,
                        AddM,
                        FwM,
                        al_put(SubM, D, [var, Pnm]),
                        Acc
                    );
                    false -> case (al_truthy(xa_air_r4uf_cmp_op_p(Op)) andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, As)) =:= Vb)) of
                        true -> Ni = xa_air_mk_inst(
                            xa_air_inst_dsts(Ins),
                            Op,
                            [[var, Pnm], ['imm-i', al_div(xa_air_v_op_arg1(al_nth(1, As)), 8)]],
                            nil,
                            xa_air_inst_src(Ins),
                            xa_air_inst_attrs(Ins)
                        ),
                        xa_air_r4uf_rw_self_iv(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            Fname,
                            Pidx,
                            Pnm,
                            Vb,
                            AddM,
                            FwM,
                            SubM,
                            al_cons(Ni, Acc)
                        );
                        false -> case ((Op =:= "l.add") andalso (not (D =:= nil orelse D =:= [])) andalso maps:is_key(D, AddM)) of
                            true -> Ni_1 = xa_air_mk_inst(
                                xa_air_inst_dsts(Ins),
                                "l.add",
                                [[var, Pnm], ['imm-i', maps:get(D, AddM, nil)]],
                                nil,
                                xa_air_inst_src(Ins),
                                xa_air_inst_attrs(Ins)
                            ),
                            xa_air_r4uf_rw_self_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                Fname,
                                Pidx,
                                Pnm,
                                Vb,
                                AddM,
                                FwM,
                                SubM,
                                al_cons(Ni_1, Acc)
                            );
                            false -> case ((Op =:= "l.fix.word") andalso (not (D =:= nil orelse D =:= [])) andalso maps:is_key(D, FwM)) of
                                true -> xa_air_r4uf_rw_self_iv(Iv, al_wrap((I + 1)), N, Fname, Pidx, Pnm, Vb, AddM, FwM, SubM, Acc);
                                false -> case ((Op =:= "call") andalso
                                    (is_list(As) andalso As =/= []) andalso
                                    (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                                    (al_str(xa_air_v_op_arg1(al_car(As))) =:= Fname) andalso
                                    (xa_list_len(al_cdr(As)) > Pidx) andalso
                                    (xa_air_v_op_tag(al_nth(Pidx, al_cdr(As))) =:= var) andalso
                                    maps:is_key(xa_air_v_op_arg1(al_nth(Pidx, al_cdr(As))), FwM)) of
                                    true -> ANm = maps:get(xa_air_v_op_arg1(al_nth(Pidx, al_cdr(As))), FwM, nil),
                                    Cargs1 = xa_air_r4uf_set_nth(al_cdr(As), Pidx, [var, ANm], 0, nil),
                                    Ni_2 = xa_air_mk_inst(
                                        xa_air_inst_dsts(Ins),
                                        Op,
                                        al_cons(al_car(As), Cargs1),
                                        xa_air_inst_facts(Ins),
                                        xa_air_inst_src(Ins),
                                        xa_air_inst_attrs(Ins)
                                    ),
                                    xa_air_r4uf_rw_self_iv(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        Fname,
                                        Pidx,
                                        Pnm,
                                        Vb,
                                        AddM,
                                        FwM,
                                        SubM,
                                        al_cons(Ni_2, Acc)
                                    );
                                    false -> xa_air_r4uf_rw_self_iv(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        Fname,
                                        Pidx,
                                        Pnm,
                                        Vb,
                                        AddM,
                                        FwM,
                                        SubM,
                                        al_cons(Ins, Acc)
                                    )
                                end
                            end
                        end
                    end
                end
            end
    end.

% local
% -spec xa_air_r4uf_set_nth(any(), integer(), any(), integer(), any()) -> any().
xa_air_r4uf_set_nth(Xs, K, Nv, I, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (I =:= K) of
            true -> xa_air_r4uf_set_nth(al_cdr(Xs), K, Nv, al_wrap((I + 1)), al_cons(Nv, Acc));
            false -> xa_air_r4uf_set_nth(al_cdr(Xs), K, Nv, al_wrap((I + 1)), al_cons(al_car(Xs), Acc))
        end
    end.

% local
% -spec xa_air_r4uf_rw_self_blks(list(), integer(), integer(), any(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r4uf_rw_self_blks(Blks, B, Nb, Fname, Pidx, Pnm, Vb, AddM, FwM, Ps1, SubM, Acc) ->
    case (B >= Nb) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), SubM);
        false ->
            Blk = al_at(Blks, B),
            R = xa_air_r4uf_rw_self_iv(
                xa_air_blk_insts(Blk),
                0,
                al_len(xa_air_blk_insts(Blk)),
                Fname,
                Pidx,
                Pnm,
                Vb,
                AddM,
                FwM,
                SubM,
                nil
            ),
            Ps = case (B =:= 0) of
                true -> Ps1;
                false -> xa_air_blk_params(Blk)
            end,
            xa_air_r4uf_rw_self_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Fname,
                Pidx,
                Pnm,
                Vb,
                AddM,
                FwM,
                Ps1,
                al_cdr(R),
                al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), Ps, al_car(R), xa_air_blk_term(Blk), xa_air_blk_attrs(Blk)), Acc)
            )
    end.

%% Rewrite external callers of `uf-m`: unbox arg `pidx` via `l.val.bits + l.sar 3` right before `call`/`tailcall`!
% local
% -spec xa_air_r4uf_rw_caller_iv(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r4uf_rw_caller_iv(Iv, I, N, UfM, SelfNm, Vt, Taken, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Iv
                end,
                Taken,
                Chg
            ];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case ((Op =:= "call") andalso
                (is_list(As) andalso As =/= []) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                al_truthy(begin
                    Cnm = al_str(xa_air_v_op_arg1(al_car(As))),
                    Sp = maps:get(Cnm, UfM, nil),
                    ((not (Sp =:= nil orelse Sp =:= [])) andalso
                        (not (Cnm =:= SelfNm)) andalso
                        (xa_list_len(al_cdr(As)) =:= al_nth(5, Sp)))
                end)) of
                true ->
                    Sp_1 = maps:get(al_str(xa_air_v_op_arg1(al_car(As))), UfM, nil),
                    Pidx = al_nth(0, Sp_1),
                    Ak = al_nth(Pidx, al_cdr(As)),
                    Vb = xa_air_opt_loop_fresh_blk("_r4ufb_", "", I, Vt, Taken),
                    Us = xa_air_opt_loop_fresh_blk("_r4ufs_", "", I, Vt, al_put(Taken, Vb, true)),
                    IVb = xa_air_mk_inst([[Vb, "i64"]], "l.val.bits", [Ak], nil, nil, nil),
                    IUs = xa_air_mk_inst([[Us, "i64"]], "l.sar", [[var, Vb], ['imm-i', 3]], nil, nil, nil),
                    Ni = xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        Op,
                        al_cons(al_car(As), xa_air_r4uf_set_nth(al_cdr(As), Pidx, [var, Us], 0, nil)),
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    ),
                    xa_air_r4uf_rw_caller_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        UfM,
                        SelfNm,
                        Vt,
                        al_put(al_put(Taken, Vb, true), Us, true),
                        [Ni | [IUs | al_cons(IVb, Acc)]],
                        true
                    );
                false -> xa_air_r4uf_rw_caller_iv(Iv, al_wrap((I + 1)), N, UfM, SelfNm, Vt, Taken, al_cons(Ins, Acc), Chg)
            end
    end.

% local
% -spec xa_air_r4uf_rw_caller_blks(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r4uf_rw_caller_blks(Blks, B, Nb, UfM, SelfNm, Vt, Taken, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blks
end, Chg);
        false ->
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            R = xa_air_r4uf_rw_caller_iv(
                xa_air_blk_insts(Blk),
                0,
                al_len(xa_air_blk_insts(Blk)),
                UfM,
                SelfNm,
                Vt,
                Taken,
                nil,
                nil
            ),
            THit = case (not (Tm =:= nil orelse Tm =:= [])) of
                true ->
                    case (al_str(xa_air_term_op(Tm)) =:= "tailcall") of
                        true ->
                            case al_pairp(xa_air_term_args(Tm)) of
                                true ->
                                    case (xa_air_v_op_tag(al_car(xa_air_term_args(Tm))) =:= 'imm-sym') of
                                        true ->
                                            begin
                                                Cnm = al_str(xa_air_v_op_arg1(al_car(xa_air_term_args(Tm)))),
                                                Sp = maps:get(Cnm, UfM, nil),
                                                ((not (Sp =:= nil orelse Sp =:= [])) andalso
                                                    (not (Cnm =:= SelfNm)) andalso
                                                    (xa_list_len(al_cdr(xa_air_term_args(Tm))) =:= al_nth(5, Sp)))
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case (not al_truthy(THit)) of
                true ->
                    xa_air_r4uf_rw_caller_blks(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        UfM,
                        SelfNm,
                        Vt,
                        al_nth(1, R),
                        al_cons(case al_truthy(al_nth(2, R)) of
                            true ->
                                xa_air_mk_blk(
                                    B,
                                    xa_air_blk_name(Blk),
                                    xa_air_blk_params(Blk),
                                    al_nth(0, R),
                                    Tm,
                                    xa_air_blk_attrs(Blk)
                                );
                            false -> Blk
                        end, Acc),
                        case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(2, R) end
                    );
                false ->
                    Tas = xa_air_term_args(Tm),
                    Sp_1 = maps:get(al_str(xa_air_v_op_arg1(al_car(Tas))), UfM, nil),
                    Pidx = al_nth(0, Sp_1),
                    Ak = al_nth(Pidx, al_cdr(Tas)),
                    Tk1 = al_nth(1, R),
                    Vb = xa_air_opt_loop_fresh_blk("_r4ufb_", "", al_wrap((B + 1000)), Vt, Tk1),
                    Us = xa_air_opt_loop_fresh_blk("_r4ufs_", "", al_wrap((B + 1000)), Vt, al_put(Tk1, Vb, true)),
                    IVb = xa_air_mk_inst([[Vb, "i64"]], "l.val.bits", [Ak], nil, nil, nil),
                    IUs = xa_air_mk_inst([[Us, "i64"]], "l.sar", [[var, Vb], ['imm-i', 3]], nil, nil, nil),
                    Iv1 = xa_air_list_to_vec(
                        xa_append_fast(
                            lists:reverse(xa_air_opt_gvn_prefix(al_nth(0, R), 0, al_len(al_nth(0, R)), nil)),
                            [IVb, IUs]
                        )
                    ),
                    Tm1 = xa_air_mk_term(
                        "tailcall",
                        al_cons(al_car(Tas), xa_air_r4uf_set_nth(al_cdr(Tas), Pidx, [var, Us], 0, nil)),
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    ),
                    xa_air_r4uf_rw_caller_blks(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        UfM,
                        SelfNm,
                        Vt,
                        al_put(al_put(Tk1, Vb, true), Us, true),
                        al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), xa_air_blk_params(Blk), Iv1, Tm1, xa_air_blk_attrs(Blk)), Acc),
                        true
                    )
            end
    end.

% local
xa_air_r4uf_collect(AllFns, Fns, PtwM, BadM, M) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> M;
        false ->
            Fn = al_car(Fns),
            Sp = xa_air_r4uf_match_fn(AllFns, Fn, PtwM, BadM),
            xa_air_r4uf_collect(
                AllFns,
                al_cdr(Fns),
                PtwM,
                BadM,
                case (Sp =:= nil orelse Sp =:= []) of
                    true -> M;
                    false -> al_put(M, al_str(xa_air_fn_name(Fn)), Sp)
                end
            )
    end.

% local
xa_air_r4uf_map_fns(Fns, UfM, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            Nm = al_str(xa_air_fn_name(Fn)),
            Sp = maps:get(Nm, UfM, nil),
            F1 = case (Sp =:= nil orelse Sp =:= []) of
                true -> Fn;
                false ->
                    Pidx = al_nth(0, Sp),
                    Pnm = al_nth(1, Sp),
                    Vb = al_nth(2, Sp),
                    AddM = al_nth(3, Sp),
                    FwM = al_nth(4, Sp),
                    Ps1 = xa_air_r4uf_set_nth(xa_air_fn_params(Fn), Pidx, [Pnm, "i64"], 0, nil),
                    Blks = xa_air_fn_blocks(Fn),
                    Nb = al_len(Blks),
                    R = xa_air_r4uf_rw_self_blks(Blks, 0, Nb, Nm, Pidx, Pnm, Vb, AddM, FwM, Ps1, #{}, nil),
                    B1 = al_car(R),
                    SubM = al_cdr(R),
                    B2 = case (al_len(SubM) =:= 0) of
                        true -> B1;
                        false -> xa_air_r4ss_sub_blks(B1, 0, Nb, SubM, nil)
                    end,
                    Nf = xa_air_mk_fn(
                        xa_air_fn_name(Fn),
                        Ps1,
                        xa_air_fn_rets(Fn),
                        xa_air_fn_effects(Fn),
                        xa_air_fn_caps(Fn),
                        B2,
                        #{},
                        nil,
                        #{},
                        xa_air_fn_attrs(Fn)
                    ),
                    xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Nf, B2))
            end,
            Blks2 = xa_air_fn_blocks(F1),
            Cr = xa_air_r4uf_rw_caller_blks(Blks2, 0, al_len(Blks2), UfM, Nm, xa_air_fn_valtbl(F1), #{}, nil, nil),
            F2 = case al_truthy(al_cdr(Cr)) of
                true -> xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(F1, al_car(Cr)));
                false -> F1
            end,
            xa_air_r4uf_map_fns(al_cdr(Fns), UfM, al_cons(F2, Acc))
    end.

xa_air_opt_r4_unbox_fix_param_fns(Fns) ->
    PtwM = xa_air_r3_ptw_twins_map(Fns),
    BadM = xa_air_r4dp_collect_bad(Fns, #{}),
    UfM = xa_air_r4uf_collect(Fns, Fns, PtwM, BadM, #{}),
    case (al_len(UfM) =:= 0) of
        true -> Fns;
        false -> xa_air_r4uf_map_fns(Fns, UfM, nil)
    end.

xa_air_opt_r4_post_mod(Fns) ->
    xa_air_opt_r5_post_mod(xa_air_opt_r4_unbox_fix_param_fns(xa_air_opt_r4_ptw_dead_ret_fns(xa_air_opt_r4_spec_rec_d2_fns(Fns)))).

%% True when block `b` is tagged `cold` or `pwf-cold`, or is dominated inside the loop (below `h`) by such a block.
% -spec xa_air_opt_loop_lsr_cold_dom_p(integer(), integer(), any(), any(), integer()) -> any().
xa_air_opt_loop_lsr_cold_dom_p(B, H, Blocks, Idom, Fuel) ->
    At = xa_air_blk_attrs(al_at(Blocks, B)),
    P = maps:get(B, Idom, nil),
    case (al_truthy(xa_air_opt_licm_tag_p(At, "cold")) orelse
        al_truthy(xa_air_opt_licm_tag_p(At, "pwf-cold"))) of
        true -> true;
        false -> case ((B =:= H) orelse (Fuel =< 0) orelse (P =:= nil orelse P =:= []) orelse (P =:= B)) of
            true -> nil;
            false -> xa_air_opt_loop_lsr_cold_dom_p(P, H, Blocks, Idom, al_wrap((Fuel - 1)))
        end
    end.

%% Block/inst scan rejecting `handler` blocks and `h.catch.enter`/`h.arena.{enter,exit}` ops (disables cold safepoints).
% -spec xa_air_opt_loop_lsr_csp_scan(any(), integer(), integer(), integer(), any(), integer()) -> any().
xa_air_opt_loop_lsr_csp_scan(Blocks, B, Nb, I, Insts, Ni) ->
    case (I < Ni) of
        true -> Op = xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Insts, I))),
        case (not ((Op =:= "h.catch.enter") orelse (Op =:= "h.arena.enter") orelse (Op =:= "h.arena.exit"))) of
            true ->
                xa_air_opt_loop_lsr_csp_scan(Blocks, B, Nb, al_wrap((I + 1)), Insts, Ni);
            false -> nil
        end;
        false -> case (B >= Nb) of
            true -> true;
            false -> Blk = al_at(Blocks, B),
            Is = xa_air_blk_insts(Blk),
            case (not al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "handler"))) of
                true ->
                    xa_air_opt_loop_lsr_csp_scan(Blocks, al_wrap((B + 1)), Nb, 0, Is, al_len(Is));
                false -> nil
            end
        end
    end.

%% Bit position (bits 0..7) of one x86-64 caller-saved GPR in `rax/rcx/rdx/rsi/rdi/r8/r9/r10`, or 0 for non-GPR/reserved.
% local
% -spec xa_air_opt_loop_lsr_reg_bit(any()) -> integer().
xa_air_opt_loop_lsr_reg_bit(R) ->
    case (R =:= "rax") of
        true -> 1;
        false -> case (R =:= "rcx") of
            true -> 2;
            false -> case (R =:= "rdx") of
                true -> 4;
                false -> case (R =:= "rsi") of
                    true -> 8;
                    false -> case (R =:= "rdi") of
                        true -> 16;
                        false -> case (R =:= "r8") of
                            true -> 32;
                            false -> case (R =:= "r9") of
                                true -> 64;
                                false -> case (R =:= "r10") of
                                    true -> 128;
                                    false -> 0
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Union bitmask (0..255) of caller-saved GPRs in register list `rs` (`'all` means all 8 caller-saved GPRs).
% local
% -spec xa_air_opt_loop_lsr_regs_mask(any(), integer()) -> integer().
xa_air_opt_loop_lsr_regs_mask(Rs, M) ->
    case (Rs =:= all) of
        true -> 255;
        false -> case ((Rs =:= nil orelse Rs =:= []) orelse (M =:= 255)) of
            true -> M;
            false -> xa_air_opt_loop_lsr_regs_mask(al_cdr(Rs), (M bor xa_air_opt_loop_lsr_reg_bit(al_car(Rs))))
        end
    end.

%% Popcount of an 8-bit caller-saved GPR clobber bitmask (0..8).
% local
% -spec xa_air_opt_loop_lsr_pop8(integer(), integer()) -> integer().
xa_air_opt_loop_lsr_pop8(M, Acc) ->
    case (M =:= 0) of
        true -> Acc;
        false -> xa_air_opt_loop_lsr_pop8((M band al_wrap((M - 1))), al_wrap((Acc + 1)))
    end.

%% Caller-saved GPR clobber bitmask (0..255) for `ins` derived from x86-64 backend constraints; `csp-here` applies
%% only in `cold` blocks of CSP-eligible functions.
% -spec xa_air_opt_loop_lsr_inst_clob_mask(any(), any()) -> integer().
xa_air_opt_loop_lsr_inst_clob_mask(Ins, CspHere) ->
    Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
    Ln = al_len(Op),
    C0 = case (Ln > 0) of
        true -> al_at(Op, 0);
        false -> 0
    end,
    case (C0 =:= 108) of
        true -> C2 = case (Ln > 2) of
            true -> al_at(Op, 2);
            false -> 0
        end,
        case ((C2 =:= 105) andalso
            (Op =:= "l.isa") andalso
            al_truthy(begin
                Ka = xa_air_v_get_attr(xa_air_inst_attrs(Ins), "isa"),
                ((is_list(Ka) andalso Ka =/= []) andalso
                    ((al_cdr(Ka) =:= "a64-hvc0") orelse (al_cdr(Ka) =:= "a64-smc0")))
            end)) of
            true -> 255;
            false -> xa_air_opt_loop_lsr_regs_mask(xa_be_x64_mir_l_clobbers(Op, C2, xa_air_inst_args(Ins), all), 0)
        end;
        false -> case (C0 =:= 118) of
            true -> 0;
            false -> case (C0 =:= 104) of
                true -> Info = xa_air_op_info(Op),
                case ((Info =:= nil orelse Info =:= []) orelse (not ((al_nth(5, Info) band 497) =:= 0))) of
                    true -> 255;
                    false -> 0
                end;
                false -> case (C0 =:= 99) of
                    true -> case ((Op =:= "call.ext") orelse (Op =:= "call.ext.raw") orelse (Op =:= "call.clo")) of
                        true -> 255;
                        false -> case (Op =:= "call.rt") of
                            true -> As = xa_air_inst_args(Ins),
                            Nm = xa_air_v_callee_name(As),
                            Na = xa_list_len(As),
                            Nd = xa_list_len(xa_air_inst_dsts(Ins)),
                            case ((Nm =:= "rt_w1d_hash_seed") andalso (Na =:= 1) andalso (Nd =:= 1)) of
                                true -> 0;
                                false -> case (((Nm =:= "rt_w1d_in_nursery") orelse (Nm =:= "rt_w1d_vec_writable")) andalso
                                    (Na =:= 2) andalso
                                    (Nd =:= 1)) of
                                    true -> 128;
                                    false -> case (al_truthy(CspHere) andalso
                                        (not (is_list(Nm) andalso al_truthy(xa_be_x64_rt_nogc_p(Nm)))) andalso
                                        (not al_truthy(xa_air_opt_l_dp_nogc_call_p(Op, xa_air_inst_attrs(Ins))))) of
                                        true -> 0;
                                        false -> 255
                                    end
                                end
                            end;
                            false -> case (al_truthy(CspHere) andalso ((Op =:= "call") orelse (Op =:= "call.u"))) of
                                true -> 0;
                                false -> 255
                            end
                        end
                    end;
                    false -> 255
                end
            end
        end
    end.

%% Distinct caller-saved GPR clobber count (0..8) from the union of clobbered registers across `bids`.
% -spec xa_air_opt_loop_lsr_clob(any(), any(), any(), any(), integer(), integer(), any(), integer(), any()) -> integer().
xa_air_opt_loop_lsr_clob(Bids, Fn, Blocks, Csp, Mask, I, Insts, Ni, CspHere) ->
    case (Mask =:= 255) of
        true -> 8;
        false -> case (I < Ni) of
            true -> xa_air_opt_loop_lsr_clob(
                Bids,
                Fn,
                Blocks,
                Csp,
                (Mask bor xa_air_opt_loop_lsr_inst_clob_mask(al_at(Insts, I), CspHere)),
                al_wrap((I + 1)),
                Insts,
                Ni,
                CspHere
            );
            false -> case (Bids =:= nil orelse Bids =:= []) of
                true -> xa_air_opt_loop_lsr_pop8(Mask, 0);
                false -> Blk = al_at(Blocks, al_car(Bids)),
                Dc = xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "cold"),
                Fa = xa_air_fn_attrs(Fn),
                Is = xa_air_blk_insts(Blk),
                Csp1 = case (al_truthy(Dc) andalso (Csp =:= unk)) of
                    true ->
                        case (not al_truthy(xa_air_opt_licm_tag_p(Fa, "isr"))) of
                            true ->
                                case (not al_truthy(xa_air_opt_licm_tag_p(Fa, "acr-preempt"))) of
                                    true ->
                                        xa_air_opt_loop_lsr_csp_scan(Blocks, 0, al_len(Blocks), 0, nil, 0);
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> Csp
                end,
                xa_air_opt_loop_lsr_clob(
                    al_cdr(Bids),
                    Fn,
                    Blocks,
                    Csp1,
                    Mask,
                    0,
                    Is,
                    al_len(Is),
                    case al_truthy(Dc) of true -> Csp1; false -> nil end
                )
            end
        end
    end.

%% Number of `'gp`-class header parameters in `ps` (excludes FP, SIMD, and `b1`).
% -spec xa_air_opt_loop_lsr_hdr_gp(any(), integer()) -> integer().
xa_air_opt_loop_lsr_hdr_gp(Ps, N) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> N;
        false ->
            xa_air_opt_loop_lsr_hdr_gp(
                al_cdr(Ps),
                case (xa_air_opt_licm_rclass(al_nth(1, al_car(Ps))) =:= gp) of
                    true -> al_wrap((N + 1));
                    false -> N
                end
            )
    end.

%% Unwraps free copy/re-tag/refine aliases (`l.val.bits`, `l.fix.word`, `l.copy`, `h.refine`) up to 8 hops.
% -spec xa_air_opt_loop_lsr_canon_var(any(), any(), integer()) -> any().
xa_air_opt_loop_lsr_canon_var(Vn, Fx, D) ->
    Ins = case (D >= 8) of
        true -> nil;
        false -> xa_air_opt_loop_def(Vn, Fx)
    end,
    case (Ins =:= nil orelse Ins =:= []) of
        true -> Vn;
        false ->
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case ((is_list(As) andalso As =/= []) andalso
                al_truthy(xa_air_opt_licm_var_p(al_car(As))) andalso
                ((Op =:= "l.val.bits") orelse
                    (Op =:= "l.fix.word") orelse
                    (Op =:= "l.copy") orelse
                    (Op =:= "h.refine"))) of
                true -> xa_air_opt_loop_lsr_canon_var(al_nth(1, al_car(As)), Fx, al_wrap((D + 1)));
                false -> Vn
            end
    end.

%% True when `ins` defines a cheap rematerializable constant that does not permanently pin an invariant GPR.
xa_air_opt_loop_lsr_remat_p(Ins) ->
    case (not (Ins =:= nil orelse Ins =:= [])) of
        true ->
            begin
                Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
                As = xa_air_inst_args(Ins),
                case case (Op =:= "h.const") of
                    true ->
                        case (is_list(As) andalso As =/= []) of
                            true ->
                                case al_pairp(al_car(As)) of
                                    true ->
                                        begin
                                            Tg = al_car(al_car(As)),
                                            ((Tg =:= 'imm-nil') orelse
                                                (Tg =:= 'imm-t') orelse
                                                ((Tg =:= 'imm-i') andalso
                                                    is_number(al_nth(1, al_car(As))) andalso
                                                    (al_nth(1, al_car(As)) >= -268435456) andalso
                                                    (al_nth(1, al_car(As)) < 268435456)))
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case (Op =:= "l.add") of true -> xa_air_opt_licm_no_vars_p(As); false -> nil end
                end
            end;
        false -> nil
    end.

%% Collects successor block IDs referenced by `ops` (`blk-ref` and `sw-arm` targets) into `(seen . acc)`.
% local
xa_air_opt_loop_lsr_succs_ops(Ops, Blkidx, Seen, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> al_cons(Seen, Acc);
        false ->
            A = al_car(Ops),
            Bn = case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= 'blk-ref')) of
                true -> al_nth(1, A);
                false -> case ((is_list(A) andalso A =/= []) andalso
                    (al_car(A) =:= 'sw-arm') andalso
                    al_pairp(al_nth(2, A)) andalso
                    (al_car(al_nth(2, A)) =:= 'blk-ref')) of
                    true -> al_nth(1, al_nth(2, A));
                    false -> nil
                end
            end,
            Tid = case (Bn =:= nil orelse Bn =:= []) of
                true -> nil;
                false -> maps:get(Bn, Blkidx, nil)
            end,
            case (is_number(Tid) andalso (not maps:is_key(Tid, Seen))) of
                true -> xa_air_opt_loop_lsr_succs_ops(al_cdr(Ops), Blkidx, al_put(Seen, Tid, true), al_cons(Tid, Acc));
                false -> xa_air_opt_loop_lsr_succs_ops(al_cdr(Ops), Blkidx, Seen, Acc)
            end
    end.

%% Collects all CFG successor IDs of block `blk` (both terminator targets and abnormal instruction `blk-ref` targets).
% local
% -spec xa_air_opt_loop_lsr_blk_succs(any(), any(), integer(), list(), integer(), any(), any()) -> any().
xa_air_opt_loop_lsr_blk_succs(Blk, Blkidx, I, Insts, Ni, Seen, Acc) ->
    case (I < Ni) of
        true ->
            R = xa_air_opt_loop_lsr_succs_ops(xa_air_inst_args(al_at(Insts, I)), Blkidx, Seen, Acc),
            xa_air_opt_loop_lsr_blk_succs(Blk, Blkidx, al_wrap((I + 1)), Insts, Ni, al_car(R), al_cdr(R));
        false ->
            Tm = xa_air_blk_term(Blk),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> Acc;
                false -> al_cdr(xa_air_opt_loop_lsr_succs_ops(xa_air_term_args(Tm), Blkidx, Seen, Acc))
            end
    end.

%% Prepends unvisited successors `ss` to `wl` and marks them in `reach`, returning `(wl . reach)`.
% local
xa_air_opt_loop_lsr_add_unseen(Ss, Wl, Reach) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> al_cons(Wl, Reach);
        false -> case maps:is_key(al_car(Ss), Reach) of
            true -> xa_air_opt_loop_lsr_add_unseen(al_cdr(Ss), Wl, Reach);
            false -> xa_air_opt_loop_lsr_add_unseen(al_cdr(Ss), al_cons(al_car(Ss), Wl), al_put(Reach, al_car(Ss), true))
        end
    end.

%% Collects blocks reachable from header `h` up to `cap`, returning `(reach . succ-m)` or nil on cap overflow.
% local
% -spec xa_air_opt_loop_lsr_reach(any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_loop_lsr_reach(Wl, Blocks, Blkidx, Reach, SuccM, Cap) ->
    case (al_len(Reach) > Cap) of
        true -> nil;
        false -> case (Wl =:= nil orelse Wl =:= []) of
            true -> al_cons(Reach, SuccM);
            false -> B = al_car(Wl),
            Blk = al_at(Blocks, B),
            Is = xa_air_blk_insts(Blk),
            Ss = xa_air_opt_loop_lsr_blk_succs(Blk, Blkidx, 0, Is, al_len(Is), #{}, nil),
            Pr = xa_air_opt_loop_lsr_add_unseen(Ss, al_cdr(Wl), Reach),
            xa_air_opt_loop_lsr_reach(al_car(Pr), Blocks, Blkidx, al_cdr(Pr), al_put(SuccM, B, Ss), Cap)
        end
    end.

%% Filters `rpo` to blocks in `reach`, reversing into reverse-RPO order.
% local
xa_air_opt_loop_lsr_rev_reach(Rpo, Reach, Acc) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Acc;
        false -> case maps:is_key(al_car(Rpo), Reach) of
            true -> xa_air_opt_loop_lsr_rev_reach(al_cdr(Rpo), Reach, al_cons(al_car(Rpo), Acc));
            false -> xa_air_opt_loop_lsr_rev_reach(al_cdr(Rpo), Reach, Acc)
        end
    end.

%% Records upward-exposed `'var` reads from `ops` (including `blk-ref`/`sw-arm` edge args) not in `defs`.
% local
xa_air_opt_loop_lsr_ops_uses(Ops, Defs, Uses) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Uses;
        false ->
            A = al_car(Ops),
            case al_truthy(xa_air_opt_licm_var_p(A)) of
                true -> Vn = al_nth(1, A),
                xa_air_opt_loop_lsr_ops_uses(
                    al_cdr(Ops),
                    Defs,
                    case (maps:is_key(Vn, Defs) orelse maps:is_key(Vn, Uses)) of
                        true -> Uses;
                        false -> al_put(Uses, Vn, true)
                    end
                );
                false -> case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= 'blk-ref')) of
                    true -> xa_air_opt_loop_lsr_ops_uses(xa_append_fast(al_nth(2, A), al_cdr(Ops)), Defs, Uses);
                    false -> case ((is_list(A) andalso A =/= []) andalso
                        (al_car(A) =:= 'sw-arm') andalso
                        al_pairp(al_nth(2, A)) andalso
                        (al_car(al_nth(2, A)) =:= 'blk-ref')) of
                        true -> xa_air_opt_loop_lsr_ops_uses(xa_append_fast(al_nth(2, al_nth(2, A)), al_cdr(Ops)), Defs, Uses);
                        false -> xa_air_opt_loop_lsr_ops_uses(al_cdr(Ops), Defs, Uses)
                    end
                end
            end
    end.

%% Scans `insts[i..ni)` forward, recording upward-exposed reads in `uses` and definitions in `defs`.
% local
% -spec xa_air_opt_loop_lsr_blk_ud(list(), integer(), integer(), any(), any()) -> any().
xa_air_opt_loop_lsr_blk_ud(Insts, I, Ni, Uses, Defs) ->
    case (I >= Ni) of
        true -> al_cons(Uses, Defs);
        false ->
            Ins = al_at(Insts, I),
            U1 = xa_air_opt_loop_lsr_ops_uses(xa_air_inst_args(Ins), Defs, Uses),
            D1 = xa_air_opt_licm_name_set(xa_air_opt_licm_dst_list(xa_air_inst_dsts(Ins), nil), Defs),
            xa_air_opt_loop_lsr_blk_ud(Insts, al_wrap((I + 1)), Ni, U1, D1)
    end.

%% Builds `(uses . defs)` map for every block in `rbids` (params in `defs`, terminator/exit edge args in `uses`).
% local
xa_air_opt_loop_lsr_ud_map(Rbids, Blocks, Acc) ->
    case (Rbids =:= nil orelse Rbids =:= []) of
        true -> Acc;
        false ->
            B = al_car(Rbids),
            Blk = al_at(Blocks, B),
            Is = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Pd = xa_air_opt_licm_name_set(xa_air_opt_licm_dst_list(xa_air_blk_params(Blk), nil), #{}),
            Ud = xa_air_opt_loop_lsr_blk_ud(Is, 0, al_len(Is), #{}, Pd),
            U2 = case (Tm =:= nil orelse Tm =:= []) of
                true -> al_car(Ud);
                false -> xa_air_opt_loop_lsr_ops_uses(xa_air_term_args(Tm), al_cdr(Ud), al_car(Ud))
            end,
            xa_air_opt_loop_lsr_ud_map(al_cdr(Rbids), Blocks, al_put(Acc, B, al_cons(U2, al_cdr(Ud))))
    end.

%% Unions `lin[s] \ defs` for every successor `s` in `ss` into `acc`.
% local
xa_air_opt_loop_lsr_succs_in(Ss, Lin, Defs, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Acc;
        false ->
            Li = maps:get(al_car(Ss), Lin, nil),
            xa_air_opt_loop_lsr_succs_in(
                al_cdr(Ss),
                Lin,
                Defs,
                case (Li =:= nil orelse Li =:= []) of
                    true -> Acc;
                    false -> xa_air_opt_licm_lv_union(maps:keys(Li), Li, Defs, Acc)
                end
            )
    end.

%% One backward CFG liveness pass over `rbids`: `lin[b] = uses[b] U ((U_{s in succs[b]} lin[s]) \ defs[b])`.
% local
xa_air_opt_loop_lsr_live_pass(Rbids, UdM, SuccM, Lin, Chg) ->
    case (Rbids =:= nil orelse Rbids =:= []) of
        true -> al_cons(Lin, Chg);
        false ->
            B = al_car(Rbids),
            Ud = maps:get(B, UdM, nil),
            Old = maps:get(B, Lin, nil),
            In1 = xa_air_opt_loop_lsr_succs_in(maps:get(B, SuccM, nil), Lin, al_cdr(Ud), al_car(Ud)),
            Grew = ((Old =:= nil orelse Old =:= []) orelse (not (al_len(In1) =:= al_len(Old)))),
            xa_air_opt_loop_lsr_live_pass(
                al_cdr(Rbids),
                UdM,
                SuccM,
                al_put(Lin, B, In1),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Grew end
            )
    end.

%% Iterates backward CFG liveness to a fixpoint over `rbids` (returns nil if cap `lim` is exceeded).
% local
% -spec xa_air_opt_loop_lsr_live_fix(any(), any(), any(), any(), integer(), integer()) -> any().
xa_air_opt_loop_lsr_live_fix(Rbids, UdM, SuccM, Lin, K, Lim) ->
    R = xa_air_opt_loop_lsr_live_pass(Rbids, UdM, SuccM, Lin, nil),
    case (not al_truthy(al_cdr(R))) of
        true -> al_car(R);
        false -> case (K >= Lim) of
            true -> nil;
            false -> xa_air_opt_loop_lsr_live_fix(Rbids, UdM, SuccM, al_car(R), al_wrap((K + 1)), Lim)
        end
    end.

%% Counts distinct canonicalized non-rematerializable `'gp` values in `ks` defined outside loop `lp`.
% local
% -spec xa_air_opt_loop_lsr_count_gp(any(), any(), any(), any()) -> integer().
xa_air_opt_loop_lsr_count_gp(Ks, Lp, Fx, Inv) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_len(Inv);
        false ->
            U = xa_air_opt_loop_lsr_canon_var(al_car(Ks), Fx, 0),
            Vt = al_at(Fx, 2),
            St = case ((not maps:is_key(U, Inv)) andalso
                (xa_air_opt_licm_rclass(xa_air_opt_licm_type_of(U, Vt)) =:= gp)) of
                true -> xa_air_opt_licm_site(U, Vt, al_at(Fx, 0));
                false -> nil
            end,
            Add = ((is_list(St) andalso St =/= []) andalso
                (not maps:is_key(al_nth(0, St), al_at(Lp, 1))) andalso
                (not al_truthy(xa_air_opt_loop_lsr_remat_p(al_nth(1, St))))),
            xa_air_opt_loop_lsr_count_gp(
                al_cdr(Ks),
                Lp,
                Fx,
                case al_truthy(Add) of
                    true -> al_put(Inv, U, true);
                    false -> Inv
                end
            )
    end.

%% Counts distinct meaningful `'gp` values live-through loop `lp` (live-in at header `h` via CFG liveness).
%% Fails closed to 8 if the reachable CFG exceeds the liveness budget.
% -spec xa_air_opt_loop_lsr_inv_gp(any(), any()) -> integer().
xa_air_opt_loop_lsr_inv_gp(Lp, Fx) ->
    H = al_at(Lp, 0),
    Blocks = al_at(Fx, 0),
    Blkidx = al_at(Fx, 1),
    Rr = xa_air_opt_loop_lsr_reach([H], Blocks, Blkidx, al_put(#{}, H, true), #{}, 512),
    case (Rr =:= nil orelse Rr =:= []) of
        true -> 8;
        false ->
            Rb0 = xa_air_opt_loop_lsr_rev_reach(al_at(Fx, 4), al_car(Rr), nil),
            Rbids = case (xa_list_len(Rb0) =:= al_len(al_car(Rr))) of
                true -> Rb0;
                false -> maps:keys(al_car(Rr))
            end,
            UdM = xa_air_opt_loop_lsr_ud_map(Rbids, Blocks, #{}),
            Lin = xa_air_opt_loop_lsr_live_fix(Rbids, UdM, al_cdr(Rr), #{}, 0, 32),
            case (Lin =:= nil orelse Lin =:= []) of
                true -> 8;
                false ->
                    Lh = maps:get(H, Lin, nil),
                    case (Lh =:= nil orelse Lh =:= []) of
                        true -> 0;
                        false -> xa_air_opt_loop_lsr_count_gp(maps:keys(Lh), Lp, Fx, #{})
                    end
            end
    end.

%% Applies `xa-air-m4b-opt-l-fn-pre` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`).
% local
xa_air_opt_r4_m4b_pre_loop(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_r4_m4b_pre_loop(al_cdr(Fns), al_cons(xa_air_m4b_opt_l_fn_pre(al_car(Fns)), Acc))
    end.

%% Applies `xa-air-m4b-opt-l-fn-post-ro` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`).
% local
xa_air_opt_r4_m4b_post_loop(Fns, RoFns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_r4_m4b_post_loop(
                al_cdr(Fns),
                RoFns,
                al_cons(xa_air_m4b_opt_l_fn_post_ro(al_car(Fns), RoFns), Acc)
            )
    end.

%% Debugging entry (`alien-compiler --call xa-air-opt-ptw-order-dump --file-arg f.air`): dumps `(std-pre m4b-pre std-post m4b-post)`
%% printed AIR-L strings to verify shift-factoring pass order and parity across both the standard and M4b pipelines.
xa_air_opt_ptw_order_dump(Src) ->
    Pr = xa_air_parse_str(Src),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> al_cdr(Pr);
        false ->
            M = al_cdr(Pr),
            Nm = xa_air_mod_name(M),
            Md = xa_air_mod_data(M),
            At = xa_air_mod_attrs(M),
            Fns0 = xa_air_opt_kd_mod_pass(xa_air_mod_funcs(M), Md),
            Sp = xa_air_opt_l_fns_pre_loop(Fns0, nil),
            Mp = xa_air_opt_r4_m4b_pre_loop(Fns0, nil),
            So = xa_air_ptw_post_fns_data(xa_air_ptw_mod_pass_safe(Sp, Md), Md),
            M0 = xa_air_ipa_svnm_promote_x64(xa_air_opt_l_inline_ro_loop_fns(xa_air_ipa_len_range_l_mod(xa_air_ptw_mod_pass_safe(Mp, Md), Md))),
            Mo = xa_air_opt_r2_post_mod(xa_air_opt_l_inline_straight_mod(xa_air_opt_r4_m4b_post_loop(M0, xa_air_pwf_ro_fns(M0, #{}), nil))),
            [
                xa_air_print_mod(xa_air_mk_mod(Nm, Md, Sp, At)),
                xa_air_print_mod(xa_air_mk_mod(Nm, Md, Mp, At)),
                xa_air_print_mod(xa_air_mk_mod(Nm, Md, So, At)),
                xa_air_print_mod(xa_air_mk_mod(Nm, Md, Mo, At))
            ]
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

