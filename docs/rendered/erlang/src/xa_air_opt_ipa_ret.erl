% [Alien pure view (erlang) | 248 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_ipa_find_def_idx/4, xa_air_ipa_const_sym_of/2, xa_air_ipa_scan_raw_stores/11, xa_air_ipa_slots_list/4, xa_air_ipa_match_raw_ret/5, xa_air_ipa_ops_are_params_p/2, xa_air_ipa_rj_role/3, xa_air_ipa_inc_ops/4, xa_air_ipa_inc_blks/4, xa_air_ipa_inc_insts/3, xa_air_ipa_all_jumps_p/1, xa_air_ipa_rj_cands/6, xa_air_ipa_rj_rooted_p/3, xa_air_ipa_rj_keep/4, xa_air_ipa_ret_sites/6, xa_air_ipa_inc1/4, xa_air_ipa_param_idx/3, xa_air_ipa_def_inst/3, xa_air_ipa_resolve/5, xa_air_ipa_f64_class/2, xa_air_ipa_unboxable_p/1, xa_air_ipa_const_imm/2, xa_air_ipa_site_rec/4, xa_air_ipa_site_recs/5, xa_air_ipa_field_ops/3, xa_air_ipa_all_same_p/2, xa_air_ipa_all_some_p/1, xa_air_ipa_map_const/3, xa_air_ipa_map_f64/3, xa_air_ipa_mix_tags/4, xa_air_ipa_field_cls/6, xa_air_ipa_fields_cls/8, xa_air_ipa_distinct/2, xa_air_ipa_has_mix_p/1, xa_air_ipa_spec_rets/1, xa_air_ipa_mv_rets/2, xa_air_ipa_agg_rets/2, xa_air_ipa_count_lanes/3, xa_air_ipa_lanes_ok_p/1, xa_air_ipa_fix_tags/2, xa_air_ipa_agg_spec/2, xa_air_ipa_mv_cls/5, xa_air_ipa_sites_fresh_p/3, xa_air_ipa_sites_arity_p/2, xa_air_ipa_sites_spec/5, xa_air_ipa_ret_local/2, xa_air_ipa_all_val_p/1, xa_air_ipa_fn_spec/5, xa_air_ipa_fwd_spec/6, xa_air_ipa_called_names/2, xa_air_ipa_called_blks/4, xa_air_ipa_called_insts/4, xa_air_ipa_ret_locals/5, xa_air_ipa_fwd_names/2, xa_air_ipa_spec_round/5, xa_air_ipa_spec_fix/5, xa_air_ipa_spec_settle/2, xa_air_ipa_fresh/3, xa_air_ipa_unbox_lane/5, xa_air_ipa_zero_lane/4, xa_air_ipa_mv_lanes/7, xa_air_ipa_agg_lanes/8, xa_air_ipa_clone_site/7, xa_air_ipa_join_params/5, xa_air_ipa_clone_join/5, xa_air_ipa_by_blk/2, xa_air_ipa_clone_blks/12, xa_air_ipa_ret_clone/6, xa_air_ipa_spec_unbox_p/1, xa_air_ipa_fcls_unbox_p/1, xa_air_ipa_memq_sym/2, xa_air_ipa_drop_inst_idxs/5, xa_air_ipa_clone_closure/5, xa_air_ipa_names_insts/3, xa_air_ipa_alloc_names/4, xa_air_ipa_build_clones/6, xa_air_ipa_get_ret_spec/3, xa_air_ipa_var_escapes_insts_p/4, xa_air_ipa_var_escapes_p/4, xa_air_ipa_fresh_dsts/5, xa_air_ipa_recon_elem/6, xa_air_ipa_recon_elems/8, xa_air_ipa_emit_raw_stores/6, xa_air_ipa_recon_rec/7, xa_air_ipa_mv_dsts/7, xa_air_ipa_site_spec/5, xa_air_ipa_rc_push/2, xa_air_ipa_rc_push_all/2, xa_air_ipa_rc_close/2, xa_air_ipa_fresh_blks/4, xa_air_ipa_rc_arm/9, xa_air_ipa_rc_test/8, xa_air_ipa_rc_chain/12, xa_air_ipa_rc_site/8, xa_air_ipa_take/3, xa_air_ipa_drop/2, xa_air_ipa_agg_site_ok_p/3, xa_air_ipa_rc_insts/11, xa_air_ipa_rc_blks/9, xa_air_ipa_split_ok_p/3, xa_air_ipa_region_insts_p/2, xa_air_ipa_blk_names/4, xa_air_ipa_ret_caller/2, xa_air_ipa_loop_fn_p/3, xa_air_ipa_ret_sroa_loop/5, xa_air_ipa_any_spec_p/2, xa_air_ipa_ret_sroa/2, xa_air_ipa_st_new_fns/2, xa_air_sroa_tt_imm/1, xa_air_sroa_tt_val/3, xa_air_sroa_tt_eq/2, xa_air_sroa_tt_insts/5, xa_air_sroa_tt_args/3, xa_air_sroa_tt_next/2, xa_air_sroa_tt_bind/3, xa_air_sroa_tt_walk/7, xa_air_sroa_tt_defs/3, xa_air_sroa_tt_ops_use_p/2, xa_air_sroa_tt_facts_use_p/2, xa_air_sroa_tt_insts_use_p/4, xa_air_sroa_tt_params_use_p/2, xa_air_sroa_tt_unsafe_p/5, xa_air_sroa_tt_edge/3, xa_air_sroa_tt_term_ops/4, xa_air_sroa_tt_scan/4, xa_air_sroa_tt_loop/6, xa_air_sroa_tt_fn/1, xa_air_sroa_f1_params/5, xa_air_sroa_f1_plan/6, xa_air_sroa_f1_final/3, xa_air_sroa_f1_flatten/3, xa_air_sroa_f1_fn/1, xa_air_sroa_tt_settle/2, xa_air_sroa_tt_clean/1, xa_air_ipa_ret_st_src_a/0, xa_air_ipa_ret_st_src_b/0, xa_air_ipa_ret_st_src_c/0, xa_air_ipa_ret_st_chain_blks/3, xa_air_ipa_ret_st_chain_src/1, xa_air_ipa_ret_st_target/2, xa_air_ipa_ret_st_first_ref/1, xa_air_ipa_ret_st_last_ret/1, xa_air_ipa_ret_selftest_b/1, xa_air_ipa_ret_st_mod/2, xa_air_ipa_ret_st_clone/2, xa_air_ipa_ret_st_rets/2, xa_air_ipa_ret_selftest/0, xa_air_opt_ll_params_ok_p/1, xa_air_opt_ll_insts_ok_p/7, xa_air_opt_ll_cnt_fns/2, xa_air_opt_ll_facts_cover_p/2, xa_air_opt_ll_args_ok_p/4, xa_air_opt_ll_pick_pfx/3, xa_air_opt_ll_ren_maps/6, xa_air_opt_ll_prep_args/7, xa_air_opt_ll_merge_eff/2, xa_air_opt_ll_find_site_ex/11, xa_air_opt_ll_splice_blks/7, xa_air_opt_ll_apply_pub/2, xa_air_opt_ll_fn_loop/4, xa_air_opt_ll_map_fns/3, xa_air_opt_h_inline_leaf_loops_fns/2, xa_air_opt_l_pair_first/4, xa_air_opt_l_str_bypass_fn/1, xa_air_ipa_hrel_mod/2, xa_air_ipa_hrel_apply_one/3]).

%% Finds the instruction index defining SSA variable `nm` in `insts`, or -1.
% -spec xa_air_ipa_find_def_idx(any(), integer(), integer(), any()) -> any().
xa_air_ipa_find_def_idx(Insts, I, N, Nm) ->
    case (I >= N) of
        true -> -1;
        false -> case (xa_air_sroa_dst1(al_at(Insts, I)) =:= Nm) of
            true -> I;
            false -> xa_air_ipa_find_def_idx(Insts, al_wrap((I + 1)), N, Nm)
        end
    end.

%% Resolves `opnd` to a constant symbol name if defined in `fn` by `(h.const (sym S))`, else nil.
xa_air_ipa_const_sym_of(Opnd, Fn) ->
    case (not (xa_air_v_op_tag(Opnd) =:= var)) of
        true -> nil;
        false ->
            Ve = maps:get(xa_air_v_op_arg1(Opnd), xa_air_fn_valtbl(Fn), nil),
            case ((Ve =:= nil orelse Ve =:= []) orelse (not (al_nth(5, Ve) =:= "h.const"))) of
                true -> nil;
                false ->
                    Ins = al_at(xa_air_blk_insts(al_at(xa_air_fn_blocks(Fn), al_nth(3, Ve))), al_nth(4, Ve)),
                    Args = xa_air_inst_args(Ins),
                    case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                        true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                        false -> nil
                    end
            end
    end.

%% Scans the instructions between `alloc-idx+1` and `tag-idx-1` for the stores of raw struct `pnm` whose `nf` fields
%% have type `fty`. Returns `(sym-name slots-map del-map store-cnt)` or nil on any other use.
% -spec xa_air_ipa_scan_raw_stores(any(), integer(), integer(), any(), integer(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_ipa_scan_raw_stores(Insts, I, End, Pnm, Nf, Fty, Fn, SymNm, Slots, Dels, Scnt) ->
    case (I >= End) of
        true ->
            case ((not (SymNm =:= nil orelse SymNm =:= [])) andalso
                (al_len(Slots) =:= Nf) andalso
                (Scnt =:= al_wrap((Nf + 1)))) of
                true -> [SymNm, Slots, Dels, Scnt];
                false -> nil
            end;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            PUsed = xa_air_ipa_ops_ref_p(Args, al_put(#{}, Pnm, true)),
            case (not al_truthy(PUsed)) of
                true -> xa_air_ipa_scan_raw_stores(Insts, al_wrap((I + 1)), End, Pnm, Nf, Fty, Fn, SymNm, Slots, Dels, Scnt);
                false -> case (not ((Op =:= "l.store") andalso
                    (xa_list_len(Args) =:= 4) andalso
                    (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
                    (xa_air_v_op_arg1(al_nth(1, Args)) =:= Pnm) andalso
                    (not al_truthy(xa_air_ipa_ops_ref_p([al_nth(3, Args)], al_put(#{}, Pnm, true)))))) of
                    true -> nil;
                    false -> Sty = xa_air_sroa_imm_type(al_nth(0, Args)),
                    Off = xa_air_sroa_imm_int(al_nth(2, Args)),
                    ValOp = al_nth(3, Args),
                    case ((Sty =:= "val") andalso
                        (not (Off =:= nil orelse Off =:= [])) andalso
                        (Off =:= 8) andalso
                        (SymNm =:= nil orelse SymNm =:= [])) of
                        true -> Sn = xa_air_ipa_const_sym_of(ValOp, Fn),
                        case (Sn =:= nil orelse Sn =:= []) of
                            true -> nil;
                            false ->
                                xa_air_ipa_scan_raw_stores(
                                    Insts,
                                    al_wrap((I + 1)),
                                    End,
                                    Pnm,
                                    Nf,
                                    Fty,
                                    Fn,
                                    Sn,
                                    Slots,
                                    al_put(Dels, I, true),
                                    al_wrap((Scnt + 1))
                                )
                        end;
                        false -> case ((Sty =:= Fty) andalso
                            (not (Off =:= nil orelse Off =:= [])) andalso
                            (Off >= 16) andalso
                            (al_mod(al_wrap((Off - 16)), 8) =:= 0)) of
                            true -> Slot = al_wrap(al_div(al_wrap((Off - 16)), 8)),
                            case ((Slot < 0) orelse (Slot >= Nf) orelse maps:is_key(Slot, Slots)) of
                                true -> nil;
                                false ->
                                    xa_air_ipa_scan_raw_stores(
                                        Insts,
                                        al_wrap((I + 1)),
                                        End,
                                        Pnm,
                                        Nf,
                                        Fty,
                                        Fn,
                                        SymNm,
                                        al_put(Slots, Slot, ValOp),
                                        al_put(Dels, I, true),
                                        al_wrap((Scnt + 1))
                                    )
                            end;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Collects ordered slot operands `0..nf-1` from `slots-map`.
% -spec xa_air_ipa_slots_list(any(), integer(), integer(), any()) -> any().
xa_air_ipa_slots_list(Slots, K, Nf, Acc) ->
    case (K >= Nf) of
        true -> lists:reverse(Acc);
        false -> xa_air_ipa_slots_list(Slots, al_wrap((K + 1)), Nf, al_cons(maps:get(K, Slots, nil), Acc))
    end.

%% Recognizes a fresh raw `i64` (header subtag 152) or `f64` (120) struct of 1..4 fields tagged at `tag-idx` of
%% `insts`, returning the site record `('raw fops fty (size hdr sym) nil dels)` or nil.
% -spec xa_air_ipa_match_raw_ret(any(), integer(), any(), any(), any()) -> any().
xa_air_ipa_match_raw_ret(Insts, TagIdx, TagIns, Fn, UseCnt) ->
    Targs = xa_air_inst_args(TagIns),
    case (not ((xa_list_len(Targs) =:= 2) andalso
        (xa_air_v_op_tag(al_car(Targs)) =:= var) andalso
        (xa_air_sroa_imm_int(al_nth(1, Targs)) =:= 5))) of
        true -> nil;
        false ->
            Pnm = xa_air_v_op_arg1(al_car(Targs)),
            Aidx = xa_air_ipa_find_def_idx(Insts, 0, TagIdx, Pnm),
            case (Aidx < 0) of
                true -> nil;
                false ->
                    Ains = al_at(Insts, Aidx),
                    Aop = al_str(xa_air_inst_op(Ains)),
                    Aargs = xa_air_inst_args(Ains),
                    Sz = case ((Aop =:= "l.alloc") andalso (xa_list_len(Aargs) =:= 2)) of
                        true -> xa_air_sroa_imm_int(al_nth(0, Aargs));
                        false -> nil
                    end,
                    Hdr = case (not (Sz =:= nil orelse Sz =:= [])) of
                        true -> xa_air_sroa_imm_int(al_nth(1, Aargs));
                        false -> nil
                    end,
                    Sub = case (Hdr =:= nil orelse Hdr =:= []) of
                        true -> -1;
                        false -> (Hdr band 255)
                    end,
                    Fty = case (Sub =:= 152) of
                        true -> "i64";
                        false -> case (Sub =:= 120) of
                            true -> "f64";
                            false -> nil
                        end
                    end,
                    Nf = case ((not (Sz =:= nil orelse Sz =:= [])) andalso
                        (Sz >= 24) andalso
                        (al_mod(al_wrap((Sz - 16)), 8) =:= 0)) of
                        true -> al_wrap(al_div(al_wrap((Sz - 16)), 8));
                        false -> -1
                    end,
                    case ((Nf < 1) orelse
                        (Nf > 4) orelse
                        (Fty =:= nil orelse Fty =:= []) orelse
                        (not (xa_air_ipa_get_cnt(UseCnt, Pnm) =:= al_wrap((Nf + 2))))) of
                        true -> nil;
                        false ->
                            Sr = xa_air_ipa_scan_raw_stores(
                                Insts,
                                al_wrap((Aidx + 1)),
                                TagIdx,
                                Pnm,
                                Nf,
                                Fty,
                                Fn,
                                nil,
                                #{},
                                al_put(al_put(#{}, Aidx, true), TagIdx, true),
                                0
                            ),
                            case (Sr =:= nil orelse Sr =:= []) of
                                true -> nil;
                                false ->
                                    [
                                        raw,
                                        xa_air_ipa_slots_list(al_nth(1, Sr), 0, Nf, nil),
                                        Fty,
                                        [Sz, Hdr, al_nth(0, Sr)],
                                        nil,
                                        al_nth(2, Sr)
                                    ]
                            end
                    end
            end
    end.

%% True when `ops` are exactly `(var p)` of the parameters `ps`, in order.
xa_air_ipa_ops_are_params_p(Ops, Ps) ->
    case ((Ops =:= nil orelse Ops =:= []) andalso (Ps =:= nil orelse Ps =:= [])) of
        true -> true;
        false -> case ((Ops =:= nil orelse Ops =:= []) orelse (Ps =:= nil orelse Ps =:= [])) of
            true -> nil;
            false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= var) andalso
                (xa_air_v_op_arg1(al_car(Ops)) =:= xa_air_v_param_name(al_car(Ps)))) of
                true -> xa_air_ipa_ops_are_params_p(al_cdr(Ops), al_cdr(Ps));
                false -> nil
            end
        end
    end.

%% Return-join role of block `b` for `n` return slots: `t` for a root (an instruction-free, non-entry, non-handler block
%% of `n` parameters whose `ret` returns exactly them), the parent block name for an inner join (one that `jump`s
%% exactly its parameters to another block), or nil.
% -spec xa_air_ipa_rj_role(any(), integer(), integer()) -> any().
xa_air_ipa_rj_role(Blk, B, N) ->
    Term = xa_air_blk_term(Blk),
    Op = case (Term =:= nil orelse Term =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Term))
    end,
    Ps = xa_air_blk_params(Blk),
    Targs = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    case ((B =:= 0) orelse
        (al_len(xa_air_blk_insts(Blk)) > 0) orelse
        (not (xa_list_len(Ps) =:= N)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) of
        true -> nil;
        false -> case (Op =:= "ret") of
            true -> case al_truthy(xa_air_ipa_ops_are_params_p(Targs, Ps)) of
                true -> true;
                false -> nil
            end;
            false -> case ((Op =:= "jump") andalso
                (is_list(Targs) andalso Targs =/= []) andalso
                al_null(al_cdr(Targs)) andalso
                (xa_air_v_op_tag(al_car(Targs)) =:= 'blk-ref') andalso
                al_truthy(xa_air_ipa_ops_are_params_p(xa_air_v_op_arg2(al_car(Targs)), Ps))) of
                true -> xa_air_v_op_arg1(al_car(Targs));
                false -> nil
            end
        end
    end.

%% Records each block-reference target of the operands `ops` of block `b` in `inc` (name -> list of `(b kind args)`,
%% `kind` 'j for a `jump` and 'o for any other terminator or instruction).
% -spec xa_air_ipa_inc_ops(any(), integer(), any(), any()) -> any().
xa_air_ipa_inc_ops(Ops, B, Kind, Inc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Inc;
        false -> case (xa_air_v_op_tag(al_car(Ops)) =:= 'blk-ref') of
            true -> Nm = xa_air_v_op_arg1(al_car(Ops)),
            xa_air_ipa_inc_ops(
                al_cdr(Ops),
                B,
                Kind,
                al_put(Inc, Nm, al_cons([B, Kind, xa_air_v_op_arg2(al_car(Ops))], maps:get(Nm, Inc, nil)))
            );
            false -> case (xa_air_v_op_tag(al_car(Ops)) =:= 'sw-arm') of
                true -> xa_air_ipa_inc_ops(al_cons(al_nth(2, al_car(Ops)), al_cdr(Ops)), B, Kind, Inc);
                false -> xa_air_ipa_inc_ops(al_cdr(Ops), B, Kind, Inc)
            end
        end
    end.

%% Incoming edges of every block (`xa-air-ipa-inc-ops`); targets of instruction operands (handlers, `h.case` arms) get
%% `(-1 o nil)` edges, so they never count as return joins or single-edge blocks.
% -spec xa_air_ipa_inc_blks(any(), integer(), integer(), any()) -> any().
xa_air_ipa_inc_blks(Blocks, B, Nb, Inc) ->
    case (B >= Nb) of
        true -> Inc;
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            K = case ((not (Term =:= nil orelse Term =:= [])) andalso (al_str(xa_air_term_op(Term)) =:= "jump")) of
                true -> j;
                false -> o
            end,
            Inc1 = case (Term =:= nil orelse Term =:= []) of
                true -> Inc;
                false -> xa_air_ipa_inc_ops(xa_air_term_args(Term), B, K, Inc)
            end,
            xa_air_ipa_inc_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_ipa_inc_insts(xa_air_blk_insts(Blk), 0, Inc1)
            )
    end.

%% Records the block-reference targets of instruction operands as `(-1 o nil)` edges.
% -spec xa_air_ipa_inc_insts(any(), integer(), any()) -> any().
xa_air_ipa_inc_insts(Insts, I, Inc) ->
    case (I >= al_len(Insts)) of
        true -> Inc;
        false ->
            xa_air_ipa_inc_insts(
                Insts,
                al_wrap((I + 1)),
                xa_air_ipa_inc_ops(xa_air_inst_args(al_at(Insts, I)), -1, o, Inc)
            )
    end.

%% True when every edge of `es` comes from a `jump` terminator.
xa_air_ipa_all_jumps_p(Es) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> true;
        false -> case (not (al_nth(1, al_car(Es)) =:= j)) of
            true -> nil;
            false -> xa_air_ipa_all_jumps_p(al_cdr(Es))
        end
    end.

%% Candidate return joins of `blocks` from `b`: block name -> role for each block with a role whose incoming edges are
%% all `jump`s.
% -spec xa_air_ipa_rj_cands(any(), integer(), integer(), integer(), any(), any()) -> any().
xa_air_ipa_rj_cands(Blocks, B, Nb, N, Inc, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, B),
            Role = xa_air_ipa_rj_role(Blk, B, N),
            Es = case (Role =:= nil orelse Role =:= []) of
                true -> nil;
                false -> maps:get(xa_air_blk_name(Blk), Inc, nil)
            end,
            xa_air_ipa_rj_cands(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                N,
                Inc,
                case ((not (Role =:= nil orelse Role =:= [])) andalso
                    (is_list(Es) andalso Es =/= []) andalso
                    al_truthy(xa_air_ipa_all_jumps_p(Es))) of
                    true -> al_put(Acc, xa_air_blk_name(Blk), Role);
                    false -> Acc
                end
            )
    end.

%% True when following the parent roles from join `nm` reaches a root within `fuel` steps.
% -spec xa_air_ipa_rj_rooted_p(any(), any(), integer()) -> any().
xa_air_ipa_rj_rooted_p(Nm, Cands, Fuel) ->
    Role = maps:get(Nm, Cands, nil),
    case (Role =:= true) of
        true -> true;
        false -> case ((Role =:= nil orelse Role =:= []) orelse (Fuel =< 0)) of
            true -> nil;
            false -> xa_air_ipa_rj_rooted_p(Role, Cands, al_wrap((Fuel - 1)))
        end
    end.

%% The candidate joins of `ks` whose parent chain reaches a root.
% -spec xa_air_ipa_rj_keep(any(), any(), integer(), any()) -> any().
xa_air_ipa_rj_keep(Ks, Cands, Fuel, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xa_air_ipa_rj_keep(
                al_cdr(Ks),
                Cands,
                Fuel,
                case al_truthy(xa_air_ipa_rj_rooted_p(al_car(Ks), Cands, Fuel)) of
                    true -> al_put(Acc, al_car(Ks), maps:get(al_car(Ks), Cands, nil));
                    false -> Acc
                end
            )
    end.

%% Return sites of `blocks` from `b`: returns `(sites fwds)` with sites `(b ops)` (the block whose `ret`, or `jump` into
%% a return join of `joins`, supplies the slot operands `ops`) and fwds `(b callee args)` (a plain `tailcall` of a
%% direct callee), or nil when a path ends in any other terminator.
% -spec xa_air_ipa_ret_sites(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_ipa_ret_sites(Blocks, B, Nb, Joins, Sites, Fwds) ->
    case (B >= Nb) of
        true -> [Sites, Fwds];
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            Op = case (Term =:= nil orelse Term =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Term))
            end,
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            JP = maps:is_key(xa_air_blk_name(Blk), Joins),
            case ((Op =:= "trap") orelse (Op =:= "unreachable") orelse (Op =:= "br") orelse (Op =:= "switch")) of
                true -> xa_air_ipa_ret_sites(Blocks, al_wrap((B + 1)), Nb, Joins, Sites, Fwds);
                false -> case (Op =:= "jump") of
                    true -> Tgt = xa_air_v_op_arg1(al_car(Targs)),
                    xa_air_ipa_ret_sites(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Joins,
                        case (maps:is_key(Tgt, Joins) andalso (not al_truthy(JP))) of
                            true -> al_cons([B, xa_air_v_op_arg2(al_car(Targs))], Sites);
                            false -> Sites
                        end,
                        Fwds
                    );
                    false -> case (Op =:= "ret") of
                        true -> xa_air_ipa_ret_sites(
                            Blocks,
                            al_wrap((B + 1)),
                            Nb,
                            Joins,
                            case al_truthy(JP) of
                                true -> Sites;
                                false -> al_cons([B, Targs], Sites)
                            end,
                            Fwds
                        );
                        false -> case ((Op =:= "tailcall") andalso
                            al_null(xa_air_term_attrs(Term)) andalso
                            (is_list(Targs) andalso Targs =/= []) andalso
                            (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym')) of
                            true -> xa_air_ipa_ret_sites(
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                Joins,
                                Sites,
                                al_cons([B, al_str(xa_air_v_op_arg1(al_car(Targs))), al_cdr(Targs)], Fwds)
                            );
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Sole incoming argument lists: block name -> arguments, for every non-entry block of `ks` with exactly one incoming
%% terminator edge.
xa_air_ipa_inc1(Ks, Inc, Entry, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            Es = maps:get(al_car(Ks), Inc, nil),
            xa_air_ipa_inc1(
                al_cdr(Ks),
                Inc,
                Entry,
                case ((is_list(Es) andalso Es =/= []) andalso
                    al_null(al_cdr(Es)) andalso
                    (al_nth(0, al_car(Es)) >= 0) andalso
                    (not (al_car(Ks) =:= Entry))) of
                    true -> al_put(Acc, al_car(Ks), al_nth(2, al_car(Es)));
                    false -> Acc
                end
            )
    end.

%% Index of parameter `nm` in `ps`, or -1.
% -spec xa_air_ipa_param_idx(any(), any(), integer()) -> any().
xa_air_ipa_param_idx(Ps, Nm, J) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> -1;
        false -> case (xa_air_v_param_name(al_car(Ps)) =:= Nm) of
            true -> J;
            false -> xa_air_ipa_param_idx(al_cdr(Ps), Nm, al_wrap((J + 1)))
        end
    end.

%% Defining instruction of variable `nm` under value table `vt` (nil for a parameter or an unknown name).
xa_air_ipa_def_inst(Nm, Vt, Blocks) ->
    Ve = maps:get(Nm, Vt, nil),
    case ((Ve =:= nil orelse Ve =:= []) orelse
        (not is_number(al_nth(4, Ve))) orelse
        (al_nth(4, Ve) < 0) orelse
        (al_nth(3, Ve) >= al_len(Blocks))) of
        true -> nil;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, al_nth(3, Ve))),
            case (al_nth(4, Ve) >= al_len(Insts)) of
                true -> nil;
                false -> al_at(Insts, al_nth(4, Ve))
            end
    end.

%% Operand whose value `op` carries: walks `h.check` / `h.refine` sources and the parameters of single-edge blocks
%% (`inc1`) for at most `fuel` steps.
% -spec xa_air_ipa_resolve(any(), any(), any(), any(), integer()) -> any().
xa_air_ipa_resolve(Op, Vt, Blocks, Inc1, Fuel) ->
    case ((Fuel =< 0) orelse (not (xa_air_v_op_tag(Op) =:= var))) of
        true -> Op;
        false ->
            Nm = xa_air_v_op_arg1(Op),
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
                    true -> Op;
                    false -> xa_air_ipa_resolve(al_nth(J, Args), Vt, Blocks, Inc1, al_wrap((Fuel - 1)))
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
                        true -> Op;
                        false -> xa_air_ipa_resolve(Src, Vt, Blocks, Inc1, al_wrap((Fuel - 1)))
                    end;
                    false -> Op
                end
            end
    end.

%% Box class of slot operand `op` (`ctx` = `(vt blocks inc1 dk use-cnt)`): 'fresh for a single-use `h.f64.box` result
%% or an `f64` runtime result that H-to-L boxes (`rt_b_f64*`, `rt_b_f32_vec*`), 'const for a single-use `f64` datum,
%% 'f64 for any other proven `f64` (a shared box or datum, parameter, or field whose box already exists), or nil.
xa_air_ipa_f64_class(Op, Ctx) ->
    R = xa_air_ipa_resolve(Op, al_nth(0, Ctx), al_nth(1, Ctx), al_nth(2, Ctx), 16),
    case (not (xa_air_v_op_tag(R) =:= var)) of
        true -> nil;
        false ->
            Nm = xa_air_v_op_arg1(R),
            Ve = maps:get(Nm, al_nth(0, Ctx), nil),
            Ins = xa_air_ipa_def_inst(Nm, al_nth(0, Ctx), al_nth(1, Ctx)),
            case (Ve =:= nil orelse Ve =:= []) of
                true -> nil;
                false -> case (Ins =:= nil orelse Ins =:= []) of
                    true -> case al_truthy(xa_air_opt_h_facts_satisfy_p(al_nth(2, Ve), "f64")) of
                        true -> f64;
                        false -> nil
                    end;
                    false -> Opstr = al_str(xa_air_inst_op(Ins)),
                    Args = xa_air_inst_args(Ins),
                    case (not al_truthy(xa_air_sroa_bx_def_f64_p(Ins, Opstr, Args, al_nth(3, Ctx)))) of
                        true -> nil;
                        false -> case ((Opstr =:= "h.f64.box") orelse
                            ((Opstr =:= "call.rt") andalso al_truthy(xa_air_sroa_bx_raw_def_p(Opstr, Args, true)))) of
                            true -> xa_air_ipa_fresh_cls(Op, Ctx);
                            false -> case (Opstr =:= "h.const") of
                                true -> case (xa_air_ipa_fresh_cls(Op, Ctx) =:= fresh) of
                                    true -> const;
                                    false -> f64
                                end;
                                false -> f64
                            end
                        end
                    end
                end
            end
    end.

%% True when an operand of box class `c` may travel as a raw `f64` lane in an aggregate record: only a fresh private
%% box (`'fresh`) may be unboxed and re-boxed without breaking `eq` identity against interned `.rodata` `f64` datums.
xa_air_ipa_unboxable_p(C) ->
    (C =:= fresh).

%% Constant immediate a field operand stands for (a fixnum, symbol, nil or t immediate, or the `h.const` of one), or nil.
xa_air_ipa_const_imm(Op, Ctx) ->
    Tag = xa_air_v_op_tag(Op),
    case ((Tag =:= 'imm-sym') orelse (Tag =:= 'imm-nil') orelse (Tag =:= 'imm-t')) of
        true -> Op;
        false -> case (Tag =:= 'imm-i') of
            true -> case al_null(xa_air_sroa_imm_int(Op)) of
                true -> nil;
                false -> Op
            end;
            false -> case (Tag =:= var) of
                true -> Ins = xa_air_ipa_def_inst(xa_air_v_op_arg1(Op), al_nth(0, Ctx), al_nth(1, Ctx)),
                case ((not (Ins =:= nil orelse Ins =:= [])) andalso
                    (al_str(xa_air_inst_op(Ins)) =:= "h.const") andalso
                    al_pairp(xa_air_inst_args(Ins)) andalso
                    (not (xa_air_v_op_tag(al_car(xa_air_inst_args(Ins))) =:= var))) of
                    true -> xa_air_ipa_const_imm(al_car(xa_air_inst_args(Ins)), Ctx);
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Record a site returns in its single slot: `(kind fops fty rinfo nil dels)` for an `h.cons` (`pair`), an
%% `h.vec.new` of 1..8 elements (`vec`) or a raw struct (`raw`), defined in the site block `b` and used only by the
%% site; `dels` holds the indices of its construction. Nil otherwise.
% -spec xa_air_ipa_site_rec(any(), integer(), any(), any()) -> any().
xa_air_ipa_site_rec(Op, B, Fn, UseCnt) ->
    Nm = case (xa_air_v_op_tag(Op) =:= var) of
        true -> xa_air_v_op_arg1(Op);
        false -> nil
    end,
    Ve = case (Nm =:= nil orelse Nm =:= []) of
        true -> nil;
        false -> maps:get(Nm, xa_air_fn_valtbl(Fn), nil)
    end,
    case ((Ve =:= nil orelse Ve =:= []) orelse
        (not (al_nth(3, Ve) =:= B)) orelse
        (not is_number(al_nth(4, Ve))) orelse
        (al_nth(4, Ve) < 0) orelse
        (not (xa_air_ipa_get_cnt(UseCnt, Nm) =:= 1))) of
        true -> nil;
        false ->
            Insts = xa_air_blk_insts(al_at(xa_air_fn_blocks(Fn), B)),
            Didx = al_nth(4, Ve),
            Ins = al_at(Insts, Didx),
            Opstr = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Na = xa_list_len(Args),
            case ((Opstr =:= "h.cons") andalso (Na =:= 2)) of
                true -> [pair, Args, nil, nil, nil, al_put(#{}, Didx, true)];
                false -> case ((Opstr =:= "h.vec.new") andalso (Na >= 1) andalso (Na =< 8)) of
                    true -> [vec, Args, nil, nil, nil, al_put(#{}, Didx, true)];
                    false -> case (Opstr =:= "l.tag") of
                        true -> xa_air_ipa_match_raw_ret(Insts, Didx, Ins, Fn, UseCnt);
                        false -> nil
                    end
                end
            end
    end.

%% Site records of every site of `sites` (in order), or nil when one site returns no fresh record of the first one's
%% kind, arity and raw layout.
xa_air_ipa_site_recs(Sites, Fn, UseCnt, R0, Acc) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> lists:reverse(Acc);
        false ->
            S = al_car(Sites),
            Ops = al_nth(1, S),
            R = case ((is_list(Ops) andalso Ops =/= []) andalso al_null(al_cdr(Ops))) of
                true -> xa_air_ipa_site_rec(al_car(Ops), al_nth(0, S), Fn, UseCnt);
                false -> nil
            end,
            case ((R =:= nil orelse R =:= []) orelse
                ((not (R0 =:= nil orelse R0 =:= [])) andalso
                    (not ((al_nth(0, R) =:= al_nth(0, R0)) andalso
                        (xa_list_len(al_nth(1, R)) =:= xa_list_len(al_nth(1, R0))) andalso
                        (al_nth(2, R) =:= al_nth(2, R0)) andalso
                        (al_nth(3, R) =:= al_nth(3, R0)))))) of
                true -> nil;
                false ->
                    xa_air_ipa_site_recs(
                        al_cdr(Sites),
                        Fn,
                        UseCnt,
                        case (R0 =:= nil orelse R0 =:= []) of
                            true -> R;
                            false -> R0
                        end,
                        al_cons(R, Acc)
                    )
            end
    end.

%% Field operands `k` of every site record of `recs`.
% -spec xa_air_ipa_field_ops(any(), integer(), any()) -> any().
xa_air_ipa_field_ops(Recs, K, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_ipa_field_ops(al_cdr(Recs), K, al_cons(al_nth(K, al_nth(1, al_car(Recs))), Acc))
    end.

%% True when every element of `xs` is non-nil and `equal` to `x0`.
xa_air_ipa_all_same_p(Xs, X0) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (al_null(al_car(Xs)) orelse (not (al_car(Xs) =:= X0))) of
            true -> nil;
            false -> xa_air_ipa_all_same_p(al_cdr(Xs), X0)
        end
    end.

%% True when no element of `xs` is nil.
xa_air_ipa_all_some_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_null(al_car(Xs)) of
            true -> nil;
            false -> xa_air_ipa_all_some_p(al_cdr(Xs))
        end
    end.

%% Mapping over `ops`: the constant immediate of each operand (`xa-air-ipa-const-imm`).
xa_air_ipa_map_const(Ops, Ctx, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_ipa_map_const(al_cdr(Ops), Ctx, al_cons(xa_air_ipa_const_imm(al_car(Ops), Ctx), Acc))
    end.

%% Mapping over `ops`: `t` for each operand that may travel as a raw `f64` lane (`xa-air-ipa-unboxable-p`), else nil.
xa_air_ipa_map_f64(Ops, Ctx, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_ipa_map_f64(
                al_cdr(Ops),
                Ctx,
                al_cons(xa_air_ipa_unboxable_p(xa_air_ipa_f64_class(al_car(Ops), Ctx)), Acc)
            )
    end.

%% Tags (`tags`, one per site) whose sites hold an unboxable `f64` (`fs`) when the tags decide the class consistently:
%% returns `(ftags . ok)`.
xa_air_ipa_mix_tags(Tags, Fs, Ftags, Vtags) ->
    case (Tags =:= nil orelse Tags =:= []) of
        true -> al_cons(Ftags, true);
        false -> case (not al_null(al_car(Fs))) of
            true -> case al_truthy(xa_air_v_in_list_p(al_car(Tags), Vtags)) of
                true -> [nil];
                false ->
                    xa_air_ipa_mix_tags(
                        al_cdr(Tags),
                        al_cdr(Fs),
                        case al_truthy(xa_air_v_in_list_p(al_car(Tags), Ftags)) of
                            true -> Ftags;
                            false -> al_cons(al_car(Tags), Ftags)
                        end,
                        Vtags
                    )
            end;
            false -> case al_truthy(xa_air_v_in_list_p(al_car(Tags), Ftags)) of
                true -> [nil];
                false ->
                    xa_air_ipa_mix_tags(
                        al_cdr(Tags),
                        al_cdr(Fs),
                        Ftags,
                        case al_truthy(xa_air_v_in_list_p(al_car(Tags), Vtags)) of
                            true -> Vtags;
                            false -> al_cons(al_car(Tags), Vtags)
                        end
                    )
            end
        end
    end.

%% Class of field `k` of record kind `kind` over the site operands `ops` (`tags` = the per-site constant tags of field
%% 0, or nil when one is not constant).
% -spec xa_air_ipa_field_cls(any(), integer(), any(), any(), any(), any()) -> any().
xa_air_ipa_field_cls(Kind, K, Fty, Ops, Tags, Ctx) ->
    case (Kind =:= raw) of
        true ->
            case (Fty =:= "i64") of
                true -> [i64];
                false -> [rf64]
            end;
        false ->
            Cs = xa_air_ipa_map_const(Ops, Ctx, nil),
            Fs = xa_air_ipa_map_f64(Ops, Ctx, nil),
            case al_truthy(xa_air_ipa_all_same_p(Cs, al_car(Cs))) of
                true -> [const, al_car(Cs)];
                false -> case al_truthy(xa_air_ipa_all_some_p(Fs)) of
                    true -> [f64];
                    false -> case ((Kind =:= vec) andalso
                        (K > 0) andalso
                        al_truthy(xa_air_ipa_all_some_p(Tags)) andalso
                        (not al_truthy(xa_air_ipa_all_same_p(Tags, al_car(Tags))))) of
                        true -> Mt = xa_air_ipa_mix_tags(Tags, Fs, nil, nil),
                        case (al_truthy(al_cdr(Mt)) andalso al_pairp(al_car(Mt))) of
                            true -> [mix, al_car(Mt)];
                            false -> [val]
                        end;
                        false -> [val]
                    end
                end
            end
    end.

%% Classes of fields `k..nf-1` of the site records `recs`.
% -spec xa_air_ipa_fields_cls(any(), any(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_ipa_fields_cls(Recs, Kind, K, Nf, Fty, Tags, Ctx, Acc) ->
    case (K >= Nf) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_ipa_fields_cls(
                Recs,
                Kind,
                al_wrap((K + 1)),
                Nf,
                Fty,
                Tags,
                Ctx,
                al_cons(xa_air_ipa_field_cls(Kind, K, Fty, xa_air_ipa_field_ops(Recs, K, nil), Tags, Ctx), Acc)
            )
    end.

%% Distinct elements of `xs` in first-seen order.
xa_air_ipa_distinct(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_air_v_in_list_p(al_car(Xs), Acc)) of
            true -> xa_air_ipa_distinct(al_cdr(Xs), Acc);
            false -> xa_air_ipa_distinct(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% True when some field class of `fcls` is `mix`.
xa_air_ipa_has_mix_p(Fcls) ->
    case (Fcls =:= nil orelse Fcls =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Fcls)) =:= mix) of
            true -> true;
            false -> xa_air_ipa_has_mix_p(al_cdr(Fcls))
        end
    end.

%% Return lane types of a spec: one per `val` / `f64` / `i64` / `rf64` lane, two for `mix`, none for `const`.
xa_air_ipa_spec_rets(Sp) ->
    case (al_car(Sp) =:= mv) of
        true -> xa_air_ipa_mv_rets(al_nth(1, Sp), nil);
        false -> xa_air_ipa_agg_rets(al_nth(3, Sp), nil)
    end.

%% Lane types of `mv` slot classes.
xa_air_ipa_mv_rets(Cls, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_ipa_mv_rets(
                al_cdr(Cls),
                al_cons(case (al_car(Cls) =:= f64) of
                    true -> "f64";
                    false -> "val"
                end, Acc)
            )
    end.

%% Lane types of aggregate field classes.
xa_air_ipa_agg_rets(Fcls, Acc) ->
    case (Fcls =:= nil orelse Fcls =:= []) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(al_car(Fcls)),
            xa_air_ipa_agg_rets(
                al_cdr(Fcls),
                case (C =:= const) of
                    true -> Acc;
                    false -> case (C =:= mix) of
                        true -> ["f64" | al_cons("val", Acc)];
                        false -> case ((C =:= f64) orelse (C =:= rf64)) of
                            true -> al_cons("f64", Acc);
                            false -> case (C =:= i64) of
                                true -> al_cons("i64", Acc);
                                false -> al_cons("val", Acc)
                            end
                        end
                    end
                end
            )
    end.

%% Number of lanes of type `f64` (`fp` true) or of any other type among `rets`.
% -spec xa_air_ipa_count_lanes(any(), any(), integer()) -> any().
xa_air_ipa_count_lanes(Rets, Fp, N) ->
    case (Rets =:= nil orelse Rets =:= []) of
        true -> N;
        false ->
            xa_air_ipa_count_lanes(
                al_cdr(Rets),
                Fp,
                case ((al_car(Rets) =:= "f64") =:= Fp) of
                    true -> al_wrap((N + 1));
                    false -> N
                end
            )
    end.

%% True when the lanes of spec `sp` fit every target's return registers (1..4 GPR-class and 0..4 `f64` lanes; the
%% x86-64, AArch64 and wasm32 conventions all return up to 4 of each without spilling).
xa_air_ipa_lanes_ok_p(Sp) ->
    Rets = xa_air_ipa_spec_rets(Sp),
    ((is_list(Rets) andalso Rets =/= []) andalso
        (xa_air_ipa_count_lanes(Rets, nil, 0) =< 4) andalso
        (xa_air_ipa_count_lanes(Rets, true, 0) =< 4)).

%% Per-site tags `cs` when every one is a fixnum immediate (an ADT constructor tag, compared by value), else nil, so a
%% `mix` field never has to tell two spellings of one symbol apart.
xa_air_ipa_fix_tags(Cs, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (xa_air_v_op_tag(al_car(Cs)) =:= 'imm-i')) of
            true -> nil;
            false -> xa_air_ipa_fix_tags(al_cdr(Cs), al_cons(al_car(Cs), Acc))
        end
    end.

%% Aggregate spec of the site records `recs`, or nil (more than 4 tags, or no lane to return).
xa_air_ipa_agg_spec(Recs, Ctx) ->
    R0 = al_car(Recs),
    Kind = al_nth(0, R0),
    Nf = xa_list_len(al_nth(1, R0)),
    Tags = case (Kind =:= vec) of
        true -> xa_air_ipa_fix_tags(xa_air_ipa_map_const(xa_air_ipa_field_ops(Recs, 0, nil), Ctx, nil), nil);
        false -> nil
    end,
    Fcls = xa_air_ipa_fields_cls(Recs, Kind, 0, Nf, al_nth(2, R0), Tags, Ctx, nil),
    Dtags = case al_truthy(xa_air_ipa_has_mix_p(Fcls)) of
        true -> xa_air_ipa_distinct(Tags, nil);
        false -> nil
    end,
    Sp = [agg, Kind, Nf, Fcls, al_nth(3, R0), Dtags],
    case ((xa_list_len(Dtags) > 4) orelse (not al_truthy(xa_air_ipa_lanes_ok_p(Sp)))) of
        true -> nil;
        false -> Sp
    end.

%% Slot classes of an `mv` spec over `sites` from slot `j`: 'f64 when every site's operand is a fresh box.
% -spec xa_air_ipa_mv_cls(any(), integer(), integer(), any(), any()) -> any().
xa_air_ipa_mv_cls(Sites, J, N, Ctx, Acc) ->
    case (J >= N) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_ipa_mv_cls(
                Sites,
                al_wrap((J + 1)),
                N,
                Ctx,
                al_cons(case al_truthy(xa_air_ipa_sites_fresh_p(Sites, J, Ctx)) of
                    true -> f64;
                    false -> val
                end, Acc)
            )
    end.

%% True when slot `j` of every site of `sites` is a fresh `f64` box.
% -spec xa_air_ipa_sites_fresh_p(any(), integer(), any()) -> any().
xa_air_ipa_sites_fresh_p(Sites, J, Ctx) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> true;
        false -> case (not (xa_air_ipa_f64_class(al_nth(J, al_nth(1, al_car(Sites))), Ctx) =:= fresh)) of
            true -> nil;
            false -> xa_air_ipa_sites_fresh_p(al_cdr(Sites), J, Ctx)
        end
    end.

%% True when every site of `sites` supplies exactly `n` operands.
% -spec xa_air_ipa_sites_arity_p(any(), integer()) -> any().
xa_air_ipa_sites_arity_p(Sites, N) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> true;
        false -> case (not (xa_list_len(al_nth(1, al_car(Sites))) =:= N)) of
            true -> nil;
            false -> xa_air_ipa_sites_arity_p(al_cdr(Sites), N)
        end
    end.

%% Spec of the local return sites `sites` of a function with `n` slots: an aggregate spec when `n` = 1 and every site
%% returns a fresh record, else an `mv` spec when some slot unboxes; nil otherwise.
% -spec xa_air_ipa_sites_spec(any(), integer(), any(), any(), any()) -> any().
xa_air_ipa_sites_spec(Sites, N, Fn, UseCnt, Ctx) ->
    case (not al_truthy(xa_air_ipa_sites_arity_p(Sites, N))) of
        true -> nil;
        false ->
            Recs = case (N =:= 1) of
                true -> xa_air_ipa_site_recs(Sites, Fn, UseCnt, nil, nil);
                false -> nil
            end,
            case (is_list(Recs) andalso Recs =/= []) of
                true -> xa_air_ipa_agg_spec(Recs, Ctx);
                false ->
                    Cls = xa_air_ipa_mv_cls(Sites, 0, N, Ctx, nil),
                    Sp = [mv, Cls],
                    case (al_truthy(xa_air_v_in_list_p(f64, Cls)) andalso al_truthy(xa_air_ipa_lanes_ok_p(Sp))) of
                        true -> Sp;
                        false -> nil
                    end
            end
    end.

%% Local return analysis of `fn`: `(sites fwds joins spec ctx use-cnt)` (`spec` from the local sites alone, nil when they
%% do not agree on one), or nil when `fn` returns a non-`val` slot, holds a handler, exceeds 600 instructions or ends a
%% path in an unsupported terminator.
xa_air_ipa_ret_local(Fn, Dk) ->
    Rets = xa_air_fn_rets(Fn),
    case ((Rets =:= nil orelse Rets =:= []) orelse
        (not al_truthy(xa_air_ipa_all_val_p(Rets))) orelse
        (xa_list_len(Rets) > 4) orelse
        (not al_truthy(xa_air_ipa_callee_ok_p(Fn, 600)))) of
        true -> nil;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            N = xa_list_len(Rets),
            Inc = xa_air_ipa_inc_blks(Blocks, 0, Nb, #{}),
            Rc = xa_air_ipa_rj_cands(Blocks, 0, Nb, N, Inc, #{}),
            Joins = xa_air_ipa_rj_keep(maps:keys(Rc), Rc, al_wrap((al_len(Rc) + 1)), #{}),
            Sf = xa_air_ipa_ret_sites(Blocks, 0, Nb, Joins, nil, nil),
            case ((Sf =:= nil orelse Sf =:= []) orelse (al_null(al_nth(0, Sf)) andalso al_null(al_nth(1, Sf)))) of
                true -> nil;
                false ->
                    Vt = xa_air_fn_valtbl(Fn),
                    UseCnt = xa_air_opt_count_uses_blks(Blocks, 0, Nb, #{}),
                    Ctx = [
                        Vt,
                        Blocks,
                        xa_air_ipa_inc1(maps:keys(Inc), Inc, xa_air_blk_name(al_at(Blocks, 0)), #{}),
                        Dk,
                        UseCnt
                    ],
                    Sp = case al_null(al_nth(0, Sf)) of
                        true -> nil;
                        false -> xa_air_ipa_sites_spec(al_nth(0, Sf), N, Fn, UseCnt, Ctx)
                    end,
                    [al_nth(0, Sf), al_nth(1, Sf), Joins, Sp, Ctx, UseCnt]
            end
    end.

%% True when every type of `tys` is `val`.
xa_air_ipa_all_val_p(Tys) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> true;
        false -> case (not (al_str(al_car(Tys)) =:= "val")) of
            true -> nil;
            false -> xa_air_ipa_all_val_p(al_cdr(Tys))
        end
    end.

%% Spec of a function from its local analysis `lc` and the specs `specs` known so far: 'pending while a forwarding
%% target is unresolved, 'none when no spec exists, else the spec its own sites and every target agree on.
xa_air_ipa_fn_spec(Nm, Lc, Specs, Fm, Lcs) ->
    Fw = xa_air_ipa_fwd_spec(al_nth(1, Lc), Nm, Specs, Fm, Lcs, nil),
    Own = al_nth(3, Lc),
    case (Fw =:= none) of
        true -> none;
        false -> case (Fw =:= pending) of
            true -> pending;
            false -> case (Fw =:= nil orelse Fw =:= []) of
                true -> case (Own =:= nil orelse Own =:= []) of
                    true -> none;
                    false -> Own
                end;
                false -> case al_null(al_nth(0, Lc)) of
                    true -> Fw;
                    false -> case (Own =:= Fw) of
                        true -> Fw;
                        false -> none
                    end
                end
            end
        end
    end.

%% Common spec of the forwarding sites `fwds` of function `nm` (self-forwards skipped): nil without other targets,
%% 'pending while one is unknown, 'none when one disagrees or is ineligible, else the spec.
xa_air_ipa_fwd_spec(Fwds, Nm, Specs, Fm, Lcs, Acc) ->
    case (Fwds =:= nil orelse Fwds =:= []) of
        true -> Acc;
        false ->
            G = al_nth(1, al_car(Fwds)),
            Gs = maps:get(G, Specs, nil),
            Gfn = maps:get(G, Fm, nil),
            case (G =:= Nm) of
                true -> xa_air_ipa_fwd_spec(al_cdr(Fwds), Nm, Specs, Fm, Lcs, Acc);
                false -> case ((Gfn =:= nil orelse Gfn =:= []) orelse
                    al_null(maps:get(G, Lcs, nil)) orelse
                    (Gs =:= none) orelse
                    (not (xa_air_fn_rets(Gfn) =:= xa_air_fn_rets(maps:get(Nm, Fm, nil)))) orelse
                    (not al_truthy(xa_air_opt_h_inline_args_match_p(
                        al_nth(2, al_car(Fwds)),
                        xa_air_fn_params(Gfn),
                        xa_air_fn_valtbl(maps:get(Nm, Fm, nil))
                    )))) of
                    true -> none;
                    false -> case ((Gs =:= nil orelse Gs =:= []) orelse (Gs =:= pending)) of
                        true -> pending;
                        false -> case ((not (Acc =:= nil orelse Acc =:= [])) andalso (not (Acc =:= Gs))) of
                            true -> none;
                            false -> xa_air_ipa_fwd_spec(al_cdr(Fwds), Nm, Specs, Fm, Lcs, Gs)
                        end
                    end
                end
            end
    end.

%% Direct callees named by `call` instructions of the `loop-opt` functions of `fs` (the only sites Pass B rewrites).
xa_air_ipa_called_names(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fs),
            xa_air_ipa_called_names(
                al_cdr(Fs),
                case al_truthy(xa_air_ipa_loop_opt_p(Fn)) of
                    true -> xa_air_ipa_called_blks(xa_air_fn_blocks(Fn), 0, al_len(xa_air_fn_blocks(Fn)), Acc);
                    false -> Acc
                end
            )
    end.

%% Adds the direct `call` callees of `blocks` from `b` to the set `acc`.
% -spec xa_air_ipa_called_blks(any(), integer(), integer(), any()) -> any().
xa_air_ipa_called_blks(Blocks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_ipa_called_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_ipa_called_insts(Insts, 0, al_len(Insts), Acc)
            )
    end.

%% Adds the direct `call` callees of `insts` from `i` to the set `acc`.
% -spec xa_air_ipa_called_insts(any(), integer(), integer(), any()) -> any().
xa_air_ipa_called_insts(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            Args = xa_air_inst_args(Ins),
            xa_air_ipa_called_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case ((al_str(xa_air_inst_op(Ins)) =:= "call") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                    true -> al_put(Acc, al_str(xa_air_v_op_arg1(al_car(Args))), true);
                    false -> Acc
                end
            )
    end.

%% Local analyses of the functions named in `work` and, transitively, of their forwarding targets: name -> analysis
%% (absent when ineligible). `seen` bounds the walk.
xa_air_ipa_ret_locals(Work, Fm, Dk, Seen, Acc) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> Acc;
        false -> case maps:is_key(al_car(Work), Seen) of
            true -> xa_air_ipa_ret_locals(al_cdr(Work), Fm, Dk, Seen, Acc);
            false -> Nm = al_car(Work),
            Fn = maps:get(Nm, Fm, nil),
            Lc = case (Fn =:= nil orelse Fn =:= []) of
                true -> nil;
                false -> xa_air_ipa_ret_local(Fn, Dk)
            end,
            xa_air_ipa_ret_locals(
                case (Lc =:= nil orelse Lc =:= []) of
                    true -> al_cdr(Work);
                    false -> xa_air_ipa_fwd_names(al_nth(1, Lc), al_cdr(Work))
                end,
                Fm,
                Dk,
                al_put(Seen, Nm, true),
                case (Lc =:= nil orelse Lc =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, Nm, Lc)
                end
            )
        end
    end.

%% Pushes the forwarding target names of `fwds` onto `work`.
xa_air_ipa_fwd_names(Fwds, Work) ->
    case (Fwds =:= nil orelse Fwds =:= []) of
        true -> Work;
        false -> xa_air_ipa_fwd_names(al_cdr(Fwds), al_cons(al_nth(1, al_car(Fwds)), Work))
    end.

%% One resolution round over `ks`: records every spec or 'none that can now be decided. Returns `(specs . changed)`.
xa_air_ipa_spec_round(Ks, Lcs, Specs, Fm, Chg) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Specs, Chg);
        false ->
            Nm = al_car(Ks),
            Cur = maps:get(Nm, Specs, nil),
            case ((not (Cur =:= nil orelse Cur =:= [])) andalso (not (Cur =:= pending))) of
                true -> xa_air_ipa_spec_round(al_cdr(Ks), Lcs, Specs, Fm, Chg);
                false ->
                    Sp = xa_air_ipa_fn_spec(Nm, maps:get(Nm, Lcs, nil), Specs, Fm, Lcs),
                    xa_air_ipa_spec_round(
                        al_cdr(Ks),
                        Lcs,
                        al_put(Specs, Nm, Sp),
                        Fm,
                        case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (Sp =:= Cur)) end
                    )
            end
    end.

%% Specs of every analyzed function: rounds until stable (bounded by `fuel`); a still-pending forwarder gets 'none.
% -spec xa_air_ipa_spec_fix(any(), any(), any(), any(), integer()) -> any().
xa_air_ipa_spec_fix(Ks, Lcs, Specs, Fm, Fuel) ->
    R = xa_air_ipa_spec_round(Ks, Lcs, Specs, Fm, nil),
    case (al_truthy(al_cdr(R)) andalso (Fuel > 0)) of
        true -> xa_air_ipa_spec_fix(Ks, Lcs, al_car(R), Fm, al_wrap((Fuel - 1)));
        false -> xa_air_ipa_spec_settle(Ks, al_car(R))
    end.

%% Replaces every 'pending spec of `ks` by 'none.
xa_air_ipa_spec_settle(Ks, Specs) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Specs;
        false -> case (maps:get(al_car(Ks), Specs, nil) =:= pending) of
            true -> xa_air_ipa_spec_settle(al_cdr(Ks), al_put(Specs, al_car(Ks), none));
            false -> xa_air_ipa_spec_settle(al_cdr(Ks), Specs)
        end
    end.

%% Fresh SSA name `base` + n in neither `vt` nor `taken`; returns `(name . taken2)`.
xa_air_ipa_fresh(Base, Vt, Taken) ->
    Nm = xa_air_opt_licm_fresh(Base, "", 0, Vt, Taken),
    al_cons(Nm, al_put(Taken, Nm, true)).

%% Unboxes operand `op` into a fresh `f64` lane. Returns `(lane-op insts-rev taken)`.
xa_air_ipa_unbox_lane(Op, Src, Vt, Taken, Acc) ->
    Fr = xa_air_ipa_fresh("ipa_u", Vt, Taken),
    [
        [var, al_car(Fr)],
        al_cons(xa_air_mk_inst([[al_car(Fr), "f64"]], "h.f64.unbox", [Op], nil, Src, nil), Acc),
        al_cdr(Fr)
    ].

%% Materializes a raw `0.0` lane (the unused `f64` lane of a `mix` field holding a `val`). Returns `(lane-op insts-rev
%% taken)`.
xa_air_ipa_zero_lane(Src, Vt, Taken, Acc) ->
    Fr = xa_air_ipa_fresh("ipa_z", Vt, Taken),
    [
        [var, al_car(Fr)],
        al_cons(xa_air_mk_inst(
            [[al_car(Fr), "f64"]],
            "l.bitcast",
            [['imm-type', "f64"], ['imm-i', 0]],
            nil,
            Src,
            nil
        ), Acc),
        al_cdr(Fr)
    ].

%% Lanes of an `mv` site: slot operands `ops` under classes `cls`. Returns `(lanes-rev insts-rev taken)`.
xa_air_ipa_mv_lanes(Cls, Ops, Src, Vt, Taken, Lanes, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> [Lanes, Acc, Taken];
        false -> case (al_car(Cls) =:= f64) of
            true -> U = xa_air_ipa_unbox_lane(al_car(Ops), Src, Vt, Taken, Acc),
            xa_air_ipa_mv_lanes(
                al_cdr(Cls),
                al_cdr(Ops),
                Src,
                Vt,
                al_nth(2, U),
                al_cons(al_nth(0, U), Lanes),
                al_nth(1, U)
            );
            false -> xa_air_ipa_mv_lanes(al_cdr(Cls), al_cdr(Ops), Src, Vt, Taken, al_cons(al_car(Ops), Lanes), Acc)
        end
    end.

%% Lanes of an aggregate site: the field operands `fops` under the field classes `fcls` (`ctx` decides each `mix`
%% operand's lane). Returns `(lanes-rev insts-rev taken)`.
xa_air_ipa_agg_lanes(Fcls, Fops, Ctx, Src, Vt, Taken, Lanes, Acc) ->
    case (Fcls =:= nil orelse Fcls =:= []) of
        true -> [Lanes, Acc, Taken];
        false ->
            C = al_car(al_car(Fcls)),
            O = al_car(Fops),
            case (C =:= const) of
                true -> xa_air_ipa_agg_lanes(al_cdr(Fcls), al_cdr(Fops), Ctx, Src, Vt, Taken, Lanes, Acc);
                false -> case (C =:= f64) of
                    true -> U = xa_air_ipa_unbox_lane(O, Src, Vt, Taken, Acc),
                    xa_air_ipa_agg_lanes(
                        al_cdr(Fcls),
                        al_cdr(Fops),
                        Ctx,
                        Src,
                        Vt,
                        al_nth(2, U),
                        al_cons(al_nth(0, U), Lanes),
                        al_nth(1, U)
                    );
                    false -> case (C =:= mix) of
                        true -> case (not al_truthy(xa_air_ipa_unboxable_p(xa_air_ipa_f64_class(O, Ctx)))) of
                            true ->
                                Z = xa_air_ipa_zero_lane(Src, Vt, Taken, Acc),
                                xa_air_ipa_agg_lanes(
                                    al_cdr(Fcls),
                                    al_cdr(Fops),
                                    Ctx,
                                    Src,
                                    Vt,
                                    al_nth(2, Z),
                                    [al_nth(0, Z) | al_cons(O, Lanes)],
                                    al_nth(1, Z)
                                );
                            false ->
                                U_1 = xa_air_ipa_unbox_lane(O, Src, Vt, Taken, Acc),
                                xa_air_ipa_agg_lanes(
                                    al_cdr(Fcls),
                                    al_cdr(Fops),
                                    Ctx,
                                    Src,
                                    Vt,
                                    al_nth(2, U_1),
                                    [al_nth(0, U_1) | al_cons(['imm-nil'], Lanes)],
                                    al_nth(1, U_1)
                                )
                        end;
                        false -> xa_air_ipa_agg_lanes(al_cdr(Fcls), al_cdr(Fops), Ctx, Src, Vt, Taken, al_cons(O, Lanes), Acc)
                    end
                end
            end
    end.

%% Rewrites site block `blk` (index `b`, slot operands `ops`) of the clone: the record construction is dropped and its
%% terminator returns or forwards the lanes of spec `sp`. Returns `(block . taken)`.
% -spec xa_air_ipa_clone_site(any(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_ipa_clone_site(Blk, B, Ops, Sp, Lc, Fn, Taken) ->
    Vt = xa_air_fn_valtbl(Fn),
    Term = xa_air_blk_term(Blk),
    Src = xa_air_term_src(Term),
    AggP = (al_car(Sp) =:= agg),
    Rec = case al_truthy(AggP) of
        true -> xa_air_ipa_site_rec(al_car(Ops), B, Fn, al_nth(5, Lc));
        false -> nil
    end,
    Lr = case al_truthy(AggP) of
        true -> xa_air_ipa_agg_lanes(al_nth(3, Sp), al_nth(1, Rec), al_nth(4, Lc), Src, Vt, Taken, nil, nil);
        false -> xa_air_ipa_mv_lanes(al_nth(1, Sp), Ops, Src, Vt, Taken, nil, nil)
    end,
    Insts = xa_air_blk_insts(Blk),
    Kept = case al_truthy(AggP) of
        true -> xa_air_ipa_drop_inst_idxs(Insts, 0, al_len(Insts), al_nth(5, Rec), nil);
        false -> Insts
    end,
    Ninsts = xa_air_list_to_vec(
        xa_append_fast(
            xa_air_opt_licm_vec_to_list(Kept, al_wrap((al_len(Kept) - 1)), nil),
            lists:reverse(al_nth(1, Lr))
        )
    ),
    Lanes = lists:reverse(al_nth(0, Lr)),
    Targs = xa_air_term_args(Term),
    Nterm = case (al_str(xa_air_term_op(Term)) =:= "ret") of
        true -> xa_air_mk_term("ret", Lanes, Src, nil);
        false -> xa_air_mk_term("jump", [['blk-ref', xa_air_v_op_arg1(al_car(Targs)), Lanes]], Src, nil)
    end,
    al_cons(xa_air_mk_blk(
    xa_air_blk_id(Blk),
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    Ninsts,
    Nterm,
    xa_air_blk_attrs(Blk)
), al_nth(2, Lr)).

%% Fresh return-join parameters for the lane types `tys`. Returns `(params vars taken)`.
xa_air_ipa_join_params(Tys, Vt, Taken, Ps, Vs) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> [lists:reverse(Ps), lists:reverse(Vs), Taken];
        false ->
            Fr = xa_air_ipa_fresh("ipa_j", Vt, Taken),
            xa_air_ipa_join_params(
                al_cdr(Tys),
                Vt,
                al_cdr(Fr),
                al_cons([al_car(Fr), al_car(Tys)], Ps),
                al_cons([var, al_car(Fr)], Vs)
            )
    end.

%% Rewrites return join `blk` (role `role`) of the clone to carry the lanes `tys`. Returns `(block . taken)`.
xa_air_ipa_clone_join(Blk, Role, Tys, Vt, Taken) ->
    Jp = xa_air_ipa_join_params(Tys, Vt, Taken, nil, nil),
    Src = xa_air_term_src(xa_air_blk_term(Blk)),
    Nterm = case (Role =:= true) of
        true -> xa_air_mk_term("ret", al_nth(1, Jp), Src, nil);
        false -> xa_air_mk_term("jump", [['blk-ref', Role, al_nth(1, Jp)]], Src, nil)
    end,
    al_cons(xa_air_mk_blk(
    xa_air_blk_id(Blk),
    xa_air_blk_name(Blk),
    al_nth(0, Jp),
    xa_air_blk_insts(Blk),
    Nterm,
    xa_air_blk_attrs(Blk)
), al_nth(2, Jp)).

%% Map of the blocks of `xs` (`(b ...)` records) by block index.
xa_air_ipa_by_blk(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_air_ipa_by_blk(al_cdr(Xs), al_put(Acc, al_nth(0, al_car(Xs)), al_car(Xs)))
    end.

%% Rewrites every block of `fn` from `b` for its clone: sites (`sm`), return joins (`joins`) and forwarding tail calls
%% (`fwm`, retargeted through `names`). Returns the block list (reversed in `acc`).
% -spec xa_air_ipa_clone_blks(any(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_ipa_clone_blks(Blocks, B, Nb, Fn, Sp, Lc, Sm, Fwm, Names, Tys, Taken, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Site = maps:get(B, Sm, nil),
            Fwd = maps:get(B, Fwm, nil),
            Role = maps:get(xa_air_blk_name(Blk), al_nth(2, Lc), nil),
            R = case (not (Site =:= nil orelse Site =:= [])) of
                true -> xa_air_ipa_clone_site(Blk, B, al_nth(1, Site), Sp, Lc, Fn, Taken);
                false -> case (not (Role =:= nil orelse Role =:= [])) of
                    true -> xa_air_ipa_clone_join(Blk, Role, Tys, xa_air_fn_valtbl(Fn), Taken);
                    false -> case (not (Fwd =:= nil orelse Fwd =:= [])) of
                        true -> T0 = xa_air_blk_term(Blk),
                        al_cons(xa_air_mk_blk(
    xa_air_blk_id(Blk),
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    xa_air_blk_insts(Blk),
    xa_air_mk_term(
        "tailcall",
        al_cons(['imm-sym', maps:get(al_nth(1, Fwd), Names, nil)], al_nth(2, Fwd)),
        xa_air_term_src(T0),
        nil
    ),
    xa_air_blk_attrs(Blk)
), Taken);
                        false -> al_cons(Blk, Taken)
                    end
                end
            end,
            xa_air_ipa_clone_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Fn,
                Sp,
                Lc,
                Sm,
                Fwm,
                Names,
                Tys,
                al_cdr(R),
                al_cons(al_car(R), Acc)
            )
    end.

%% Clones `fn` (local analysis `lc`, spec `sp`) into `new-name` returning the lanes of `sp`; forwarding tail calls
%% target the clones named in `names` (original name -> clone name).
xa_air_ipa_ret_clone(Fn, NewName, Sp, Lc, Names, CallerAttrs) ->
    Blocks = xa_air_fn_blocks(Fn),
    Tys = xa_air_ipa_spec_rets(Sp),
    Nblks = xa_air_ipa_clone_blks(
        Blocks,
        0,
        al_len(Blocks),
        Fn,
        Sp,
        Lc,
        xa_air_ipa_by_blk(al_nth(0, Lc), #{}),
        xa_air_ipa_by_blk(al_nth(1, Lc), #{}),
        Names,
        Tys,
        #{},
        nil
    ),
    Nattrs = xa_air_ipa_clone_attrs(xa_air_fn_attrs(Fn), CallerAttrs, xa_air_ipa_origin_name(Fn)),
    xa_air_opt_rebuild_fn(
        xa_air_mk_fn(
            NewName,
            xa_air_fn_params(Fn),
            Tys,
            case al_truthy(xa_air_ipa_spec_unbox_p(Sp)) of
                true -> (xa_air_fn_effects(Fn) bor xa_air_eff_bit("trap"));
                false -> xa_air_fn_effects(Fn)
            end,
            xa_air_fn_caps(Fn),
            Nblks,
            #{},
            nil,
            #{},
            Nattrs
        ),
        Nblks
    ).

%% True when a clone under spec `sp` unboxes a site value into an `f64` lane (`h.f64.unbox`, which carries the trap
%% effect): an `f64` slot of an `mv` spec, or an `f64` or `mix` field of an aggregate one.
xa_air_ipa_spec_unbox_p(Sp) ->
    case (al_car(Sp) =:= mv) of
        true -> (not al_null(xa_air_ipa_memq_sym(f64, al_nth(1, Sp))));
        false -> xa_air_ipa_fcls_unbox_p(al_nth(3, Sp))
    end.

%% True when a field class of `fcls` is `f64` or `mix`.
xa_air_ipa_fcls_unbox_p(Fcls) ->
    case (Fcls =:= nil orelse Fcls =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Fcls)) =:= f64) orelse (al_car(al_car(Fcls)) =:= mix)) of
            true -> true;
            false -> xa_air_ipa_fcls_unbox_p(al_cdr(Fcls))
        end
    end.

%% Tail of `xs` starting at the symbol `x`, or nil.
xa_air_ipa_memq_sym(X, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= X) of
            true -> Xs;
            false -> xa_air_ipa_memq_sym(X, al_cdr(Xs))
        end
    end.

%% Drops instruction indices in `dels` from `insts`.
% -spec xa_air_ipa_drop_inst_idxs(any(), integer(), integer(), any(), any()) -> any().
xa_air_ipa_drop_inst_idxs(Insts, I, N, Dels, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_air_ipa_drop_inst_idxs(
                Insts,
                al_wrap((I + 1)),
                N,
                Dels,
                case maps:is_key(I, Dels) of
                    true -> Acc;
                    false -> al_cons(al_at(Insts, I), Acc)
                end
            )
    end.

%% Names of `fs` not yet cloned (`rc`) plus, transitively, their forwarding targets, in discovery order.
xa_air_ipa_clone_closure(Work, Lcs, Rc, Seen, Acc) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> lists:reverse(Acc);
        false -> case (maps:is_key(al_car(Work), Seen) orelse maps:is_key(al_car(Work), Rc)) of
            true -> xa_air_ipa_clone_closure(al_cdr(Work), Lcs, Rc, Seen, Acc);
            false -> Lc = maps:get(al_car(Work), Lcs, nil),
            xa_air_ipa_clone_closure(
                xa_air_ipa_fwd_names(al_nth(1, Lc), al_cdr(Work)),
                Lcs,
                Rc,
                al_put(Seen, al_car(Work), true),
                al_cons(al_car(Work), Acc)
            )
        end
    end.

%% Total instruction count of the functions named by `ns`.
% -spec xa_air_ipa_names_insts(any(), any(), integer()) -> any().
xa_air_ipa_names_insts(Ns, Fm, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Acc;
        false ->
            Blks = xa_air_fn_blocks(maps:get(al_car(Ns), Fm, nil)),
            xa_air_ipa_names_insts(
                al_cdr(Ns),
                Fm,
                al_wrap((Acc + xa_air_opt_h_inline_count_insts_blks(Blks, 0, al_len(Blks), 0)))
            )
    end.

%% Allocates a fresh clone name for each of `ns`. Returns `(names . next-id)`.
% -spec xa_air_ipa_alloc_names(any(), any(), any(), integer()) -> any().
xa_air_ipa_alloc_names(Ns, Fm, Names, Id) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> al_cons(Names, Id);
        false ->
            Fr = xa_air_ipa_fresh_name("ret", Id, Fm),
            xa_air_ipa_alloc_names(
                al_cdr(Ns),
                al_put(Fm, al_car(Fr), true),
                al_put(Names, al_car(Ns), al_car(Fr)),
                al_cdr(Fr)
            )
    end.

%% Builds the clones of `ns` under `names`, adding them to `fm` and `new-fns`. Returns `(fm . new-fns)`.
xa_air_ipa_build_clones(Ns, St, Names, CallerAttrs, Fm, NewFns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> al_cons(Fm, NewFns);
        false ->
            Nm = al_car(Ns),
            Cf = xa_air_ipa_ret_clone(
                maps:get(Nm, al_nth(0, St), nil),
                maps:get(Nm, Names, nil),
                maps:get(Nm, al_nth(1, St), nil),
                maps:get(Nm, al_nth(7, St), nil),
                Names,
                CallerAttrs
            ),
            xa_air_ipa_build_clones(
                al_cdr(Ns),
                St,
                Names,
                CallerAttrs,
                al_put(Fm, xa_air_fn_name(Cf), Cf),
                al_cons(Cf, NewFns)
            )
    end.

%% Obtains or builds the unboxed clone of `hname` (and of the forwarding targets it reaches) in state
%% `st = (fm specs rcache nclones ninsts next-id new-fns lcs)`, within 64 clones and 24000 cloned instructions per module.
%% Returns `(clone-name . st2)` or nil.
xa_air_ipa_get_ret_spec(Hname, CallerAttrs, St) ->
    Hit = maps:get(Hname, al_nth(2, St), nil),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> al_cons(Hit, St);
        false ->
            Ns = xa_air_ipa_clone_closure([Hname], al_nth(7, St), al_nth(2, St), #{}, nil),
            Ni = xa_air_ipa_names_insts(Ns, al_nth(0, St), 0),
            case ((al_wrap((al_nth(3, St) + xa_list_len(Ns))) > 64) orelse
                (al_wrap((al_nth(4, St) + Ni)) > 24000)) of
                true -> nil;
                false ->
                    An = xa_air_ipa_alloc_names(Ns, al_nth(0, St), al_nth(2, St), al_nth(5, St)),
                    Bc = xa_air_ipa_build_clones(Ns, St, al_car(An), CallerAttrs, al_nth(0, St), al_nth(6, St)),
                    [maps:get(Hname, al_car(An), nil) | [
    al_car(Bc),
    al_nth(1, St),
    al_car(An),
    al_wrap((al_nth(3, St) + xa_list_len(Ns))),
    al_wrap((al_nth(4, St) + Ni)),
    al_cdr(An),
    al_cdr(Bc),
    al_nth(7, St)
]]
            end
    end.

%% True when `nm` immediately escapes in `insts` (passed to any call or compared by `h.eq`).
% -spec xa_air_ipa_var_escapes_insts_p(any(), integer(), integer(), any()) -> any().
xa_air_ipa_var_escapes_insts_p(Insts, I, N, Vset) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            case (((Op =:= "call") orelse
                    (Op =:= "call.u") orelse
                    (Op =:= "call.rt") orelse
                    (Op =:= "call.clo") orelse
                    (Op =:= "h.mv.call") orelse
                    (Op =:= "h.eq")) andalso
                al_truthy(xa_air_ipa_ops_ref_p(xa_air_inst_args(Ins), Vset))) of
                true -> true;
                false -> xa_air_ipa_var_escapes_insts_p(Insts, al_wrap((I + 1)), N, Vset)
            end
    end.

%% True when `nm` immediately escapes in non-cold `blocks` (direct `ret`, `tailcall*`, call arg, or `h.eq`).
% -spec xa_air_ipa_var_escapes_p(any(), integer(), integer(), any()) -> any().
xa_air_ipa_var_escapes_p(Blocks, B, Nb, Vset) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            ColdP = xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold"),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            Top = case (Term =:= nil orelse Term =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Term))
            end,
            case ((not al_truthy(ColdP)) andalso
                (al_truthy(xa_air_ipa_var_escapes_insts_p(Insts, 0, al_len(Insts), Vset)) orelse
                    (((Top =:= "ret") orelse
                            (Top =:= "tailcall") orelse
                            (Top =:= "tailcall.u") orelse
                            (Top =:= "tailcall.clo")) andalso
                        al_truthy(xa_air_ipa_ops_ref_p(xa_air_term_args(Term), Vset))))) of
                true -> true;
                false -> xa_air_ipa_var_escapes_p(Blocks, al_wrap((B + 1)), Nb, Vset)
            end
    end.

%% Allocates fresh SSA destination specs `(name ty)` for each lane type in `ftys`.
% -spec xa_air_ipa_fresh_dsts(any(), any(), integer(), any(), any()) -> any().
xa_air_ipa_fresh_dsts(Ftys, Used, Cnt, Dsts, Vars) ->
    case (Ftys =:= nil orelse Ftys =:= []) of
        true -> [lists:reverse(Dsts), lists:reverse(Vars), Used, Cnt];
        false ->
            Fr = xa_air_opt_fresh_var("ipa_f", Cnt, Used),
            Nm = al_car(Fr),
            Ncnt = al_cdr(Fr),
            xa_air_ipa_fresh_dsts(
                al_cdr(Ftys),
                al_put(Used, Nm, true),
                Ncnt,
                al_cons([Nm, al_car(Ftys)], Dsts),
                al_cons([var, Nm], Vars)
            )
    end.

%% Element of field class `c` rebuilt from `lanes`: a fresh `h.const` for `const`, a fresh box for `f64`, else the lane.
%% Returns `(elem lanes-rest insts-rev used cnt)`.
% -spec xa_air_ipa_recon_elem(any(), any(), any(), any(), integer(), any()) -> any().
xa_air_ipa_recon_elem(C, Lanes, Src, Used, Cnt, Acc) ->
    K = al_car(C),
    case (K =:= const) of
        true -> Fr = xa_air_opt_fresh_var("ipa_s", Cnt, Used),
        [
            [var, al_car(Fr)],
            Lanes,
            al_cons(xa_air_mk_inst([[al_car(Fr), "val"]], "h.const", [al_nth(1, C)], nil, Src, nil), Acc),
            al_put(Used, al_car(Fr), true),
            al_cdr(Fr)
        ];
        false -> case (K =:= f64) of
            true -> Fr_1 = xa_air_opt_fresh_var("ipa_b", Cnt, Used),
            [
                [var, al_car(Fr_1)],
                al_cdr(Lanes),
                al_cons(xa_air_mk_inst([[al_car(Fr_1), "val"]], "h.f64.box", [al_car(Lanes)], [["kind", "f64"]], Src, nil), Acc),
                al_put(Used, al_car(Fr_1), true),
                al_cdr(Fr_1)
            ];
            false -> [al_car(Lanes), al_cdr(Lanes), Acc, Used, Cnt]
        end
    end.

%% Elements of a record rebuilt from `lanes` under the field classes `fcls`; the constant `tag` of a dispatch arm (or
%% nil) decides each `mix` field. Returns `(elems insts-rev used cnt)`.
% -spec xa_air_ipa_recon_elems(any(), any(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_ipa_recon_elems(Fcls, Lanes, Tag, Src, Used, Cnt, Elems, Acc) ->
    case (Fcls =:= nil orelse Fcls =:= []) of
        true -> [lists:reverse(Elems), Acc, Used, Cnt];
        false ->
            C = al_car(Fcls),
            MixP = (al_car(C) =:= mix),
            R = case (not al_truthy(MixP)) of
                true -> xa_air_ipa_recon_elem(C, Lanes, Src, Used, Cnt, Acc);
                false -> case al_truthy(xa_air_v_in_list_p(Tag, al_nth(1, C))) of
                    true -> xa_air_ipa_recon_elem([f64], al_cdr(Lanes), Src, Used, Cnt, Acc);
                    false -> [al_car(Lanes), al_cdr(al_cdr(Lanes)), Acc, Used, Cnt]
                end
            end,
            xa_air_ipa_recon_elems(
                al_cdr(Fcls),
                al_nth(1, R),
                Tag,
                Src,
                al_nth(3, R),
                al_nth(4, R),
                al_cons(al_nth(0, R), Elems),
                al_nth(2, R)
            )
    end.

%% Emits raw struct field stores of type `fty` at offsets `16 + 8k` onto reversed `acc`.
% -spec xa_air_ipa_emit_raw_stores(any(), any(), integer(), any(), any(), any()) -> any().
xa_air_ipa_emit_raw_stores(Fvars, Pvar, K, Fty, Src, Acc) ->
    case (Fvars =:= nil orelse Fvars =:= []) of
        true -> Acc;
        false ->
            xa_air_ipa_emit_raw_stores(
                al_cdr(Fvars),
                Pvar,
                al_wrap((K + 1)),
                Fty,
                Src,
                al_cons(xa_air_mk_inst(
                    nil,
                    "l.store",
                    [['imm-type', Fty], Pvar, ['imm-i', al_wrap((16 + al_wrap((K * 8))))], al_car(Fvars)],
                    nil,
                    Src,
                    nil
                ), Acc)
            )
    end.

%% Instructions (reversed onto `acc`) rebuilding record `r-dst` of aggregate spec `sp` from `elems`. Returns
%% `(insts-rev used cnt)`.
% -spec xa_air_ipa_recon_rec(any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_ipa_recon_rec(Sp, RDst, Elems, Src, Used, Cnt, Acc) ->
    Kind = al_nth(1, Sp),
    case (Kind =:= pair) of
        true -> [al_cons(xa_air_mk_inst([RDst], "h.cons", Elems, nil, Src, nil), Acc), Used, Cnt];
        false -> case (Kind =:= vec) of
            true -> [al_cons(xa_air_mk_inst([RDst], "h.vec.new", Elems, nil, Src, nil), Acc), Used, Cnt];
            false -> Ri = al_nth(4, Sp),
            F1 = xa_air_opt_fresh_var("ipa_s", Cnt, Used),
            U1 = al_put(Used, al_car(F1), true),
            F2 = xa_air_opt_fresh_var("ipa_p", al_cdr(F1), U1),
            Pvar = [var, al_car(F2)],
            Fty = case (al_car(al_car(al_nth(3, Sp))) =:= i64) of
                true -> "i64";
                false -> "f64"
            end,
            Cins = xa_air_mk_inst([[al_car(F1), "val"]], "h.const", [['imm-sym', al_nth(2, Ri)]], nil, Src, nil),
            Ains = xa_air_mk_inst(
                [[al_car(F2), "ptr"]],
                "l.alloc",
                [['imm-i', al_nth(0, Ri)], ['imm-i', al_nth(1, Ri)]],
                nil,
                Src,
                nil
            ),
            S0 = xa_air_mk_inst(
                nil,
                "l.store",
                [['imm-type', "val"], Pvar, ['imm-i', 8], [var, al_car(F1)]],
                nil,
                Src,
                nil
            ),
            Acc1 = xa_air_ipa_emit_raw_stores(Elems, Pvar, 0, Fty, Src, [S0 | [Ains | al_cons(Cins, Acc)]]),
            [
                al_cons(xa_air_mk_inst([RDst], "l.tag", [Pvar, ['imm-i', 5]], nil, Src, nil), Acc1),
                al_put(U1, al_car(F2), true),
                al_cdr(F2)
            ]
        end
    end.

%% Destinations of an `mv` call (the original `dsts`, with a fresh `f64` lane for each unboxed slot) and the re-boxing
%% of those slots. Returns `(dsts insts-rev used cnt)`.
% -spec xa_air_ipa_mv_dsts(any(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_ipa_mv_dsts(Cls, Dsts, Src, Used, Cnt, Nd, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> [lists:reverse(Nd), Acc, Used, Cnt];
        false -> case (al_car(Cls) =:= f64) of
            true -> Fr = xa_air_opt_fresh_var("ipa_f", Cnt, Used),
            xa_air_ipa_mv_dsts(
                al_cdr(Cls),
                al_cdr(Dsts),
                Src,
                al_put(Used, al_car(Fr), true),
                al_cdr(Fr),
                al_cons([al_car(Fr), "f64"], Nd),
                al_cons(xa_air_mk_inst(
                    [[xa_air_v_dst_name(al_car(Dsts)), "val"]],
                    "h.f64.box",
                    [[var, al_car(Fr)]],
                    [["kind", "f64"]],
                    Src,
                    nil
                ), Acc)
            );
            false -> xa_air_ipa_mv_dsts(al_cdr(Cls), al_cdr(Dsts), Src, Used, Cnt, al_cons(al_car(Dsts), Nd), Acc)
        end
    end.

%% Call-site entry of `ins` in caller `caller`: `(callee spec)` for a plain direct `call` of a callee with a spec other
%% than `caller` itself, whose capabilities, arguments and `val` results match, or nil.
xa_air_ipa_site_spec(Ins, Caller, Vt, Ccaps, St) ->
    Args = xa_air_inst_args(Ins),
    Hname = case ((al_str(xa_air_inst_op(Ins)) =:= "call") andalso
        (is_list(Args) andalso Args =/= []) andalso
        (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
        true -> al_str(xa_air_v_op_arg1(al_car(Args)));
        false -> nil
    end,
    Sp = case ((Hname =:= nil orelse Hname =:= []) orelse (Hname =:= xa_air_fn_name(Caller))) of
        true -> nil;
        false -> maps:get(Hname, al_nth(1, St), nil)
    end,
    Hfn = case ((not (is_list(Sp) andalso Sp =/= [])) orelse (Sp =:= none) orelse (Sp =:= pending)) of
        true -> nil;
        false -> maps:get(Hname, al_nth(0, St), nil)
    end,
    case ((not (Hfn =:= nil orelse Hfn =:= [])) andalso
        al_truthy(xa_air_ipa_call_ok_p(Ins, Vt)) andalso
        al_truthy(xa_air_cap_allowed_p(
            begin
                C = xa_air_fn_caps(Hfn),
                case is_number(C) of
                    true -> C;
                    false -> 0
                end
            end,
            Ccaps
        )) andalso
        al_truthy(xa_air_opt_h_inline_args_match_p(al_cdr(Args), xa_air_fn_params(Hfn), Vt)) andalso
        al_truthy(xa_air_opt_h_inline_dsts_match_p(xa_air_inst_dsts(Ins), xa_air_fn_rets(Hfn)))) of
        true -> [Hname, Sp];
        false -> nil
    end.

%% Block under construction `(name params attrs insts-rev)` with `ins` appended.
xa_air_ipa_rc_push(Cur, Ins) ->
    [al_nth(0, Cur), al_nth(1, Cur), al_nth(2, Cur), al_cons(Ins, al_nth(3, Cur))].

%% Block under construction with the reversed instructions `insts-rev` appended.
xa_air_ipa_rc_push_all(Cur, InstsRev) ->
    [al_nth(0, Cur), al_nth(1, Cur), al_nth(2, Cur), xa_append_fast(InstsRev, al_nth(3, Cur))].

%% Finished block of `cur` ending in `term` (the rebuild renumbers ids).
xa_air_ipa_rc_close(Cur, Term) ->
    xa_air_mk_blk(
        0,
        al_nth(0, Cur),
        al_nth(1, Cur),
        xa_air_list_to_vec(lists:reverse(al_nth(3, Cur))),
        Term,
        al_nth(2, Cur)
    ).

%% Fresh block names for `k` blocks. Returns `(names used cnt)`.
% -spec xa_air_ipa_fresh_blks(integer(), any(), integer(), any()) -> any().
xa_air_ipa_fresh_blks(K, Used, Cnt, Acc) ->
    case (K =< 0) of
        true -> [lists:reverse(Acc), Used, Cnt];
        false ->
            Fr = xa_air_opt_fresh_var("ipa_rb", Cnt, Used),
            xa_air_ipa_fresh_blks(
                al_wrap((K - 1)),
                al_put(Used, al_car(Fr), true),
                al_cdr(Fr),
                al_cons(al_car(Fr), Acc)
            )
    end.

%% Dispatch arm rebuilding the `mix` record with constant `tag` from the call `lanes` (the tag lane first) and jumping
%% to `kname` with it. Returns `(block used cnt)`.
% -spec xa_air_ipa_rc_arm(any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_ipa_rc_arm(Sp, Tag, Lanes, Aname, Kname, Src, Attrs, Used, Cnt) ->
    Er = xa_air_ipa_recon_elems(
        al_cons([const, Tag], al_cdr(al_nth(3, Sp))),
        al_cdr(Lanes),
        Tag,
        Src,
        Used,
        Cnt,
        nil,
        nil
    ),
    Fr = xa_air_opt_fresh_var("ipa_r", al_nth(3, Er), al_nth(2, Er)),
    Rr = xa_air_ipa_recon_rec(
        Sp,
        [al_car(Fr), "val"],
        al_nth(0, Er),
        Src,
        al_put(al_nth(2, Er), al_car(Fr), true),
        al_cdr(Fr),
        al_nth(1, Er)
    ),
    Term = xa_air_mk_term("jump", [['blk-ref', Kname, [[var, al_car(Fr)]]]], Src, nil),
    [xa_air_ipa_rc_close([Aname, nil, Attrs, al_nth(0, Rr)], Term), al_nth(1, Rr), al_nth(2, Rr)].

%% Test instructions (reversed onto `acc`) and branch of one dispatch step: `tag-lane == tag` goes to `then`.
%% Returns `(insts-rev term used cnt)`.
% -spec xa_air_ipa_rc_test(any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_ipa_rc_test(Tag, TagLane, Then, Els, Src, Used, Cnt, Acc) ->
    F1 = xa_air_opt_fresh_var("ipa_k", Cnt, Used),
    U1 = al_put(Used, al_car(F1), true),
    F2 = xa_air_opt_fresh_var("ipa_q", al_cdr(F1), U1),
    [
        [xa_air_mk_inst([[al_car(F2), "b1"]], "h.eq", [TagLane, [var, al_car(F1)]], nil, Src, nil) | al_cons(xa_air_mk_inst([[al_car(F1), "val"]], "h.const", [Tag], nil, Src, nil), Acc)],
        xa_air_mk_term("br", [[var, al_car(F2)], ['blk-ref', Then, nil], ['blk-ref', Els, nil]], Src, nil),
        al_put(U1, al_car(F2), true),
        al_cdr(F2)
    ].

%% Emits the dispatch of the remaining tags `tags` (arm names `anames`, test block names `tnames`): `cur` is closed with
%% the test of the first tag, the later tests and every arm are added to `out`. Returns `(out used cnt)`.
% -spec xa_air_ipa_rc_chain(any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_ipa_rc_chain(Sp, Tags, Anames, Tnames, Lanes, Kname, Cur, Out, Src, Attrs, Used, Cnt) ->
    Ar = xa_air_ipa_rc_arm(Sp, al_car(Tags), Lanes, al_car(Anames), Kname, Src, Attrs, Used, Cnt),
    case al_null(al_cdr(Tags)) of
        true ->
            [
                [al_nth(0, Ar) | al_cons(xa_air_ipa_rc_close(Cur, xa_air_mk_term("jump", [['blk-ref', al_car(Anames), nil]], Src, nil)), Out)],
                al_nth(1, Ar),
                al_nth(2, Ar)
            ];
        false ->
            Els = case al_null(al_cdr(al_cdr(Tags))) of
                true -> al_car(al_cdr(Anames));
                false -> al_car(Tnames)
            end,
            Tr = xa_air_ipa_rc_test(
                al_car(Tags),
                al_car(Lanes),
                al_car(Anames),
                Els,
                Src,
                al_nth(1, Ar),
                al_nth(2, Ar),
                al_nth(3, Cur)
            ),
            Closed = xa_air_ipa_rc_close([al_nth(0, Cur), al_nth(1, Cur), al_nth(2, Cur), al_nth(0, Tr)], al_nth(1, Tr)),
            Out1 = [al_nth(0, Ar) | al_cons(Closed, Out)],
            case al_null(al_cdr(al_cdr(Tags))) of
                true ->
                    Lr = xa_air_ipa_rc_arm(
                        Sp,
                        al_car(al_cdr(Tags)),
                        Lanes,
                        al_car(al_cdr(Anames)),
                        Kname,
                        Src,
                        Attrs,
                        al_nth(2, Tr),
                        al_nth(3, Tr)
                    ),
                    [al_cons(al_nth(0, Lr), Out1), al_nth(1, Lr), al_nth(2, Lr)];
                false ->
                    xa_air_ipa_rc_chain(
                        Sp,
                        al_cdr(Tags),
                        al_cdr(Anames),
                        al_cdr(Tnames),
                        Lanes,
                        Kname,
                        [al_car(Tnames), nil, Attrs, nil],
                        Out1,
                        Src,
                        Attrs,
                        al_nth(2, Tr),
                        al_nth(3, Tr)
                    )
            end
    end.

%% Rewrites call `ins` (callee `snm`, spec `sp`) onto block `cur`: an `mv` or plain aggregate site in place; a `mix`
%% site closes `cur` with its tag dispatch and continues in a fresh block taking the record. Returns
%% `(cur out used cnt)`.
% -spec xa_air_ipa_rc_site(any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_ipa_rc_site(Ins, Snm, Sp, Cur, Out, Attrs, Used, Cnt) ->
    Dsts = xa_air_inst_dsts(Ins),
    Src = xa_air_inst_src(Ins),
    Tys = xa_air_ipa_spec_rets(Sp),
    Cattrs = case (xa_list_len(Tys) >= 2) of
        true -> [["mv-exact", true]];
        false -> nil
    end,
    Cargs = al_cons(['imm-sym', Snm], al_cdr(xa_air_inst_args(Ins))),
    case (al_car(Sp) =:= mv) of
        true ->
            Md = xa_air_ipa_mv_dsts(al_nth(1, Sp), Dsts, Src, Used, Cnt, nil, nil),
            Cins = xa_air_mk_inst(al_nth(0, Md), "call", Cargs, nil, Src, Cattrs),
            [
                xa_air_ipa_rc_push_all(Cur, xa_append_fast(al_nth(1, Md), [Cins])),
                Out,
                al_nth(2, Md),
                al_nth(3, Md)
            ];
        false ->
            Fd = xa_air_ipa_fresh_dsts(Tys, Used, Cnt, nil, nil),
            Cins_1 = xa_air_mk_inst(al_nth(0, Fd), "call", Cargs, nil, Src, Cattrs),
            Cur1 = xa_air_ipa_rc_push(Cur, Cins_1),
            case al_null(al_nth(5, Sp)) of
                true ->
                    Er = xa_air_ipa_recon_elems(
                        al_nth(3, Sp),
                        al_nth(1, Fd),
                        nil,
                        Src,
                        al_nth(2, Fd),
                        al_nth(3, Fd),
                        nil,
                        nil
                    ),
                    Rr = xa_air_ipa_recon_rec(
                        Sp,
                        al_car(Dsts),
                        al_nth(0, Er),
                        Src,
                        al_nth(2, Er),
                        al_nth(3, Er),
                        al_nth(1, Er)
                    ),
                    [xa_air_ipa_rc_push_all(Cur1, al_nth(0, Rr)), Out, al_nth(1, Rr), al_nth(2, Rr)];
                false ->
                    M = xa_list_len(al_nth(5, Sp)),
                    Bn = xa_air_ipa_fresh_blks(
                        al_wrap((al_wrap((M + al_wrap((M - 2)))) + 1)),
                        al_nth(2, Fd),
                        al_nth(3, Fd),
                        nil
                    ),
                    Names = al_nth(0, Bn),
                    Kname = al_car(Names),
                    Anames = xa_air_ipa_take(al_cdr(Names), M, nil),
                    Tnames = xa_air_ipa_drop(al_cdr(Names), M),
                    Cr = xa_air_ipa_rc_chain(
                        Sp,
                        al_nth(5, Sp),
                        Anames,
                        Tnames,
                        al_nth(1, Fd),
                        Kname,
                        Cur1,
                        Out,
                        Src,
                        Attrs,
                        al_nth(1, Bn),
                        al_nth(2, Bn)
                    ),
                    [
                        [Kname, [[xa_air_v_dst_name(al_car(Dsts)), "val"]], Attrs, nil],
                        al_nth(0, Cr),
                        al_nth(1, Cr),
                        al_nth(2, Cr)
                    ]
            end
    end.

%% First `k` elements of `xs`.
% -spec xa_air_ipa_take(any(), integer(), any()) -> any().
xa_air_ipa_take(Xs, K, Acc) ->
    case ((K =< 0) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> lists:reverse(Acc);
        false -> xa_air_ipa_take(al_cdr(Xs), al_wrap((K - 1)), al_cons(al_car(Xs), Acc))
    end.

%% `xs` without its first `k` elements.
% -spec xa_air_ipa_drop(any(), integer()) -> any().
xa_air_ipa_drop(Xs, K) ->
    case ((K =< 0) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> Xs;
        false -> xa_air_ipa_drop(al_cdr(Xs), al_wrap((K - 1)))
    end.

%% True when an aggregate call site with destination record `r` may be rewritten under spec `sp` in caller context `cx`:
%% the record must not escape, and a `mix` site needs a caller whose blocks may be split.
xa_air_ipa_agg_site_ok_p(Sp, R, Cx) ->
    case (not al_truthy(xa_air_ipa_var_escapes_p(al_nth(2, Cx), 0, al_nth(3, Cx), al_put(#{}, R, true)))) of
        true ->
            case al_null(al_nth(5, Sp)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    al_nth(5, Cx)
            end;
        false -> nil
    end.

%% Rewrites the call sites of `insts` from `i` in the non-cold caller block `blk` (`cx` = `(caller ccaps cblocks cnb vt
%% split-ok)`): `cur` is the block being built `(name params attrs insts-rev)` and `out` the finished blocks
%% (reversed). Returns `(out st used cnt chg)`.
% -spec xa_air_ipa_rc_insts(any(), integer(), integer(), any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_ipa_rc_insts(Insts, I, N, Blk, Cx, Cur, Out, St, Used, Cnt, Chg) ->
    case (I >= N) of
        true -> [al_cons(xa_air_ipa_rc_close(Cur, xa_air_blk_term(Blk)), Out), St, Used, Cnt, Chg];
        false ->
            Ins = al_at(Insts, I),
            Ss = case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold")) of
                true -> nil;
                false -> xa_air_ipa_site_spec(Ins, al_nth(0, Cx), al_nth(4, Cx), al_nth(1, Cx), St)
            end,
            Sp = case (Ss =:= nil orelse Ss =:= []) of
                true -> nil;
                false -> al_nth(1, Ss)
            end,
            Ok = case (not (Sp =:= nil orelse Sp =:= [])) of
                true ->
                    case (al_car(Sp) =:= mv) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_air_ipa_agg_site_ok_p(Sp, xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))), Cx)
                    end;
                false -> nil
            end,
            Sr = case al_truthy(Ok) of
                true -> xa_air_ipa_get_ret_spec(al_nth(0, Ss), xa_air_fn_attrs(al_nth(0, Cx)), St);
                false -> nil
            end,
            case (Sr =:= nil orelse Sr =:= []) of
                true ->
                    xa_air_ipa_rc_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Blk,
                        Cx,
                        xa_air_ipa_rc_push(Cur, Ins),
                        Out,
                        St,
                        Used,
                        Cnt,
                        Chg
                    );
                false ->
                    R = xa_air_ipa_rc_site(
                        Ins,
                        al_car(Sr),
                        Sp,
                        Cur,
                        Out,
                        case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold")) of
                            true -> ["cold"];
                            false -> nil
                        end,
                        Used,
                        Cnt
                    ),
                    xa_air_ipa_rc_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Blk,
                        Cx,
                        al_nth(0, R),
                        al_nth(1, R),
                        al_cdr(Sr),
                        al_nth(2, R),
                        al_nth(3, R),
                        true
                    )
            end
    end.

%% Rewrites the call sites of every block of the caller from `b`. Returns `(blocks-rev st used cnt chg)`.
% -spec xa_air_ipa_rc_blks(any(), integer(), integer(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_ipa_rc_blks(Blocks, B, Nb, Cx, St, Used, Cnt, Acc, Chg) ->
    case (B >= Nb) of
        true -> [Acc, St, Used, Cnt, Chg];
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            R = xa_air_ipa_rc_insts(
                Insts,
                0,
                al_len(Insts),
                Blk,
                Cx,
                [xa_air_blk_name(Blk), xa_air_blk_params(Blk), xa_air_blk_attrs(Blk), nil],
                nil,
                St,
                Used,
                Cnt,
                nil
            ),
            xa_air_ipa_rc_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Cx,
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R),
                case al_truthy(al_nth(4, R)) of
                    true -> xa_append_fast(al_nth(0, R), Acc);
                    false -> al_cons(Blk, Acc)
                end,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(4, R) end
            )
    end.

%% True when a caller may have blocks split at call sites: no handler block and no catch, arena or `h.case` op.
% -spec xa_air_ipa_split_ok_p(any(), integer(), integer()) -> any().
xa_air_ipa_split_ok_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> true;
        false -> case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, B)), "handler")) of
            true -> nil;
            false -> case al_truthy(xa_air_ipa_region_insts_p(xa_air_blk_insts(al_at(Blocks, B)), 0)) of
                true -> nil;
                false -> xa_air_ipa_split_ok_p(Blocks, al_wrap((B + 1)), Nb)
            end
        end
    end.

%% True when an instruction of `insts` from `i` opens or closes a catch or arena region or is an `h.case`.
% -spec xa_air_ipa_region_insts_p(any(), integer()) -> any().
xa_air_ipa_region_insts_p(Insts, I) ->
    case (I >= al_len(Insts)) of
        true -> nil;
        false -> case al_truthy(begin
            Op = al_str(xa_air_inst_op(al_at(Insts, I))),
            case xa_air_sroa_bx_region_op_p(Op) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (Op =:= "h.case")
            end
        end) of
            true -> true;
            false -> xa_air_ipa_region_insts_p(Insts, al_wrap((I + 1)))
        end
    end.

%% Adds every block name of `blocks` from `b` to the name set `used`.
% -spec xa_air_ipa_blk_names(any(), integer(), integer(), any()) -> any().
xa_air_ipa_blk_names(Blocks, B, Nb, Used) ->
    case (B >= Nb) of
        true -> Used;
        false ->
            xa_air_ipa_blk_names(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                al_put(Used, xa_air_blk_name(al_at(Blocks, B)), true)
            )
    end.

%% Applies return-value rewriting to the call sites of one `-O2` (`loop-opt`) caller.
xa_air_ipa_ret_caller(Fn, St) ->
    case (not al_truthy(xa_air_ipa_loop_opt_p(Fn))) of
        true -> al_cons(Fn, St);
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Vt = xa_air_fn_valtbl(Fn),
            Ccaps = begin
                C = xa_air_fn_caps(Fn),
                case is_number(C) of
                    true -> C;
                    false -> 0
                end
            end,
            Cx = [Fn, Ccaps, Blocks, Nb, Vt, xa_air_ipa_split_ok_p(Blocks, 0, Nb)],
            Used = xa_air_ipa_blk_names(
                Blocks,
                0,
                Nb,
                case is_map(Vt) of
                    true -> Vt;
                    false -> #{}
                end
            ),
            R = xa_air_ipa_rc_blks(Blocks, 0, Nb, Cx, St, Used, 0, nil, nil),
            case al_truthy(al_nth(4, R)) of
                true -> al_cons(xa_air_opt_rebuild_fn(Fn, xa_air_list_to_vec(lists:reverse(al_nth(0, R)))), al_nth(1, R));
                false -> al_cons(Fn, al_nth(1, R))
            end
    end.

%% True when a block of `blocks` from `b` is a `loop-header` (the caller is a loop).
% -spec xa_air_ipa_loop_fn_p(any(), integer(), integer()) -> any().
xa_air_ipa_loop_fn_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false -> case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, B)), "loop-header")) of
            true -> true;
            false -> xa_air_ipa_loop_fn_p(Blocks, al_wrap((B + 1)), Nb)
        end
    end.

%% One Pass B sweep over `fs` rewriting the callers whose loop-ness is `loops` (loops first, so the module clone
%% budget goes to the call sites that repeat). Returns `(funcs st changed)`.
xa_air_ipa_ret_sroa_loop(Fs, Loops, St, Acc, Chg) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> [lists:reverse(Acc), St, Chg];
        false ->
            Fn = al_car(Fs),
            Blks = xa_air_fn_blocks(Fn),
            R = case (Loops =:= xa_air_ipa_loop_fn_p(Blks, 0, al_len(Blks))) of
                true -> xa_air_ipa_ret_caller(Fn, St);
                false -> al_cons(Fn, St)
            end,
            Nfn = al_car(R),
            xa_air_ipa_ret_sroa_loop(
                al_cdr(Fs),
                Loops,
                al_cdr(R),
                al_cons(Nfn, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (Nfn =:= Fn)) end
            )
    end.

%% True when some name of `ks` has a spec in `specs`.
xa_air_ipa_any_spec_p(Ks, Specs) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_pairp(maps:get(al_car(Ks), Specs, nil)) of
            true -> true;
            false -> xa_air_ipa_any_spec_p(al_cdr(Ks), Specs)
        end
    end.

%% Pass B entry point: unboxes the returns of the callees of `-O2` (`loop-opt`) callers (module data kinds
%% `data-kinds` name the `f64` literals).
xa_air_ipa_ret_sroa(Funcs, DataKinds) ->
    case ((is_list(Funcs) andalso Funcs =/= []) andalso
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(al_car(Funcs)), "wasm-compact"))) of
        true -> Funcs;
        false ->
            Fm = xa_air_sroa_fn_map(Funcs, #{}),
            Lcs = xa_air_ipa_ret_locals(maps:keys(xa_air_ipa_called_names(Funcs, #{})), Fm, DataKinds, #{}, #{}),
            case (al_len(Lcs) =:= 0) of
                true -> Funcs;
                false ->
                    Specs = xa_air_ipa_spec_fix(maps:keys(Lcs), Lcs, #{}, Fm, al_wrap((al_len(Lcs) + 1))),
                    case (not al_truthy(xa_air_ipa_any_spec_p(maps:keys(Specs), Specs))) of
                        true -> Funcs;
                        false ->
                            P1 = xa_air_ipa_ret_sroa_loop(Funcs, true, [Fm, Specs, #{}, 0, 0, 0, nil, Lcs], nil, nil),
                            P2 = xa_air_ipa_ret_sroa_loop(al_nth(0, P1), nil, al_nth(1, P1), nil, nil),
                            C1 = lists:reverse(al_nth(6, al_nth(1, P2))),
                            St2 = xa_air_ipa_st_new_fns(al_nth(1, P2), nil),
                            P3 = xa_air_ipa_ret_sroa_loop(C1, true, St2, nil, nil),
                            P4 = xa_air_ipa_ret_sroa_loop(al_nth(0, P3), nil, al_nth(1, P3), nil, nil),
                            case (al_truthy(al_nth(2, P1)) orelse al_truthy(al_nth(2, P2))) of
                                true ->
                                    xa_append_fast(
                                        al_nth(0, P2),
                                        xa_append_fast(al_nth(0, P4), lists:reverse(al_nth(6, al_nth(1, P4))))
                                    );
                                false -> Funcs
                            end
                    end
            end
    end.

%% Pass B state `st` with its list of new clones replaced by `fns`.
xa_air_ipa_st_new_fns(St, Fns) ->
    [
        al_nth(0, St),
        al_nth(1, St),
        al_nth(2, St),
        al_nth(3, St),
        al_nth(4, St),
        al_nth(5, St),
        Fns,
        al_nth(7, St)
    ].

%% Operand `op` as a comparable immediate (a fixnum, symbol, `nil` or `t`), or nil.
xa_air_sroa_tt_imm(Op) ->
    Tag = case (is_list(Op) andalso Op =/= []) of
        true -> al_car(Op);
        false -> nil
    end,
    case (Tag =:= 'imm-i') of
        true -> case al_null(xa_air_sroa_imm_int(Op)) of
            true -> nil;
            false -> Op
        end;
        false -> case ((Tag =:= 'imm-sym') orelse (Tag =:= 'imm-nil') orelse (Tag =:= 'imm-t')) of
            true -> Op;
            false -> nil
        end
    end.

%% Value of operand `op` during a thread walk: its binding in `env` (an operand, `(cst imm)` for a skipped `h.const`, or
%% 'true / 'false for a decided test), then the `h.const` immediate `cvm` records for a variable, else the operand.
xa_air_sroa_tt_val(Op, Env, Cvm) ->
    Nm = xa_air_sroa_vname(Op),
    V0 = case ((not (Nm =:= nil orelse Nm =:= [])) andalso maps:is_key(Nm, Env)) of
        true -> maps:get(Nm, Env, nil);
        false -> Op
    end,
    V = case ((is_list(V0) andalso V0 =/= []) andalso (al_car(V0) =:= cst)) of
        true -> al_nth(1, V0);
        false -> V0
    end,
    Vn = case is_atom(V) of
        true -> nil;
        false -> xa_air_sroa_vname(V)
    end,
    case ((not (Vn =:= nil orelse Vn =:= [])) andalso maps:is_key(Vn, Cvm)) of
        true -> maps:get(Vn, Cvm, nil);
        false -> V
    end.

%% Truth ('true / 'false) of `h.eq` on two walk values, decided like AIR-H constant folding (`xa-air-opt-h-eval-eq`:
%% symbols compare case-insensitively and `t` is the symbol `t`), or nil unless both are comparable immediates.
xa_air_sroa_tt_eq(A, B) ->
    Ia = case is_atom(A) of
        true -> nil;
        false -> xa_air_sroa_tt_imm(A)
    end,
    Ib = case is_atom(B) of
        true -> nil;
        false -> xa_air_sroa_tt_imm(B)
    end,
    case ((Ia =:= nil orelse Ia =:= []) orelse (Ib =:= nil orelse Ib =:= [])) of
        true -> nil;
        false ->
            R = xa_air_opt_h_eval_eq(Ia, Ib, #{}),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> case al_truthy(al_cdr(R)) of
                    true -> '$alien:sym:true';
                    false -> '$alien:sym:false'
                end
            end
    end.

%% Walk environment after the constant and test instructions of a skipped block: constants bind `(cst imm)` (their
%% immediate for tests only: an edge argument never becomes an immediate, which a `val` parameter would read as a raw
%% word), decided tests their truth and undecided ones their own name. Returns nil at any other instruction (the walk
%% stops before such a block).
xa_air_sroa_tt_insts(Insts, I, N, Env, Cvm) ->
    case (I >= N) of
        true -> Env;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            D = xa_air_sroa_dst1(Ins),
            Args = xa_air_inst_args(Ins),
            case ((D =:= nil orelse D =:= []) orelse (not (is_list(Args) andalso Args =/= []))) of
                true -> nil;
                false -> case (Op =:= "h.const") of
                    true -> C = xa_air_sroa_tt_imm(al_car(Args)),
                    xa_air_sroa_tt_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        al_put(Env, D, case (C =:= nil orelse C =:= []) of
                            true -> [var, D];
                            false -> [cst, C]
                        end),
                        Cvm
                    );
                    false -> case (((Op =:= "h.eq") orelse (Op =:= "h.ne")) andalso al_pairp(al_cdr(Args))) of
                        true -> R = xa_air_sroa_tt_eq(
                            xa_air_sroa_tt_val(al_nth(0, Args), Env, Cvm),
                            xa_air_sroa_tt_val(al_nth(1, Args), Env, Cvm)
                        ),
                        xa_air_sroa_tt_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            al_put(Env, D, case (R =:= nil orelse R =:= []) of
                                true -> [var, D];
                                false -> case (Op =:= "h.eq") of
                                    true -> R;
                                    false -> case (R =:= '$alien:sym:true') of
                                        true -> '$alien:sym:false';
                                        false -> '$alien:sym:true'
                                    end
                                end
                            end),
                            Cvm
                        );
                        false -> nil
                    end
                end
            end
    end.

%% Edge arguments `args` under the walk environment (a decided test or a skipped constant stands for its own,
%% region-local, name, which the safety check then rejects).
xa_air_sroa_tt_args(Args, Env, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Args),
            Nm = xa_air_sroa_vname(A),
            V = case ((not (Nm =:= nil orelse Nm =:= [])) andalso maps:is_key(Nm, Env)) of
                true -> maps:get(Nm, Env, nil);
                false -> A
            end,
            xa_air_sroa_tt_args(
                al_cdr(Args),
                Env,
                al_cons(case (is_atom(V) orelse (al_car(V) =:= cst)) of
                    true -> A;
                    false -> V
                end, Acc)
            )
    end.

%% Successor edge `(name args decided)` of a skipped block's terminator under `env`: a `jump`, or the arm of a `br`
%% whose condition the walk decided. Nil for any other terminator or an undecided `br`.
xa_air_sroa_tt_next(Term, Env) ->
    Op = al_str(xa_air_term_op(Term)),
    Args = xa_air_term_args(Term),
    C = case ((Op =:= "br") andalso (is_list(Args) andalso Args =/= [])) of
        true -> xa_air_sroa_tt_val(al_car(Args), Env, #{});
        false -> nil
    end,
    E = case (Op =:= "jump") of
        true -> al_car(Args);
        false -> case (C =:= '$alien:sym:true') of
            true -> al_nth(1, Args);
            false -> case (C =:= '$alien:sym:false') of
                true -> al_nth(2, Args);
                false -> nil
            end
        end
    end,
    case (xa_air_v_op_tag(E) =:= 'blk-ref') of
        true -> [al_nth(1, E), xa_air_sroa_tt_args(al_nth(2, E), Env, nil), (not (Op =:= "jump"))];
        false -> nil
    end.

%% Binds block parameters to the walk values of their edge arguments.
xa_air_sroa_tt_bind(Ps, Args, Env) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> Env;
        false ->
            xa_air_sroa_tt_bind(
                al_cdr(Ps),
                al_cdr(Args),
                al_put(Env, xa_air_v_param_name(al_car(Ps)), al_car(Args))
            )
    end.

%% Follows the edge into block `name` carrying `args` (`cx` = `(blocks blkidx inc badt cvm)`). The first block (the
%% join) may have any number of predecessors; each later one is skipped only when the previous block is its sole
%% predecessor and it holds nothing but constants and tests. Returns `(target targs decided region)` for the first block
%% the walk cannot skip, or nil to abort (a loop header, a special block, an arity mismatch, a cycle, or too long a
%% chain). A loop header is never walked through: the retargeted edge would enter its loop below the header, leaving a
%% cycle without one.
% -spec xa_air_sroa_tt_walk(any(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_sroa_tt_walk(Name, Args, Env, Cx, Steps, Decided, Region) ->
    Bi = maps:get(Name, al_nth(1, Cx), nil),
    Blk = case (Bi =:= nil orelse Bi =:= []) of
        true -> nil;
        false -> al_at(al_nth(0, Cx), Bi)
    end,
    First = (al_len(Region) =:= 0),
    case ((Blk =:= nil orelse Blk =:= []) orelse
        maps:is_key(Name, al_nth(3, Cx)) orelse
        maps:is_key(Name, Region) orelse
        (Steps =< 0) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "loop-header")) orelse
        (not (xa_list_len(xa_air_blk_params(Blk)) =:= xa_list_len(Args)))) of
        true -> nil;
        false ->
            Single = case First of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (xa_list_len(maps:get(Name, al_nth(2, Cx), nil)) =:= 1)
            end,
            Insts = xa_air_blk_insts(Blk),
            Env1 = xa_air_sroa_tt_bind(xa_air_blk_params(Blk), Args, Env),
            Env2 = case al_truthy(Single) of
                true -> xa_air_sroa_tt_insts(Insts, 0, al_len(Insts), Env1, al_nth(4, Cx));
                false -> nil
            end,
            Nx = case (Env2 =:= nil orelse Env2 =:= []) of
                true -> nil;
                false -> xa_air_sroa_tt_next(xa_air_blk_term(Blk), Env2)
            end,
            case (not (Nx =:= nil orelse Nx =:= [])) of
                true -> xa_air_sroa_tt_walk(
                    al_nth(0, Nx),
                    al_nth(1, Nx),
                    Env2,
                    Cx,
                    al_wrap((Steps - 1)),
                    case Decided of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> al_nth(2, Nx) end,
                    al_put(Region, Name, true)
                );
                false -> case al_truthy(First) of
                    true -> nil;
                    false -> [Name, Args, Decided, Region]
                end
            end
    end.

%% Adds the parameters and destinations of the region blocks `names` to the set `s`.
xa_air_sroa_tt_defs(Names, Cx, S) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> S;
        false ->
            Blk = al_at(al_nth(0, Cx), maps:get(al_car(Names), al_nth(1, Cx), nil)),
            xa_air_sroa_tt_defs(
                al_cdr(Names),
                Cx,
                xa_air_sroa_defs_insts(
                    xa_air_blk_insts(Blk),
                    0,
                    al_len(xa_air_blk_insts(Blk)),
                    xa_air_sroa_defs_dsts(xa_air_blk_params(Blk), S)
                )
            )
    end.

%% True when an operand of `ops` (block-reference arguments included) names a member of `rn`.
xa_air_sroa_tt_ops_use_p(Ops, Rn) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false ->
            Op = al_car(Ops),
            Tag = case (is_list(Op) andalso Op =/= []) of
                true -> al_car(Op);
                false -> nil
            end,
            case ((Tag =:= var) andalso maps:is_key(al_nth(1, Op), Rn)) of
                true -> true;
                false -> case (Tag =:= 'blk-ref') of
                    true -> xa_air_sroa_tt_ops_use_p(xa_append_fast(al_nth(2, Op), al_cdr(Ops)), Rn);
                    false -> case (Tag =:= 'sw-arm') of
                        true -> xa_air_sroa_tt_ops_use_p(al_cons(al_nth(2, Op), al_cdr(Ops)), Rn);
                        false -> xa_air_sroa_tt_ops_use_p(al_cdr(Ops), Rn)
                    end
                end
            end
    end.

%% True when a `len-of` fact of `facts` names a member of `rn`.
xa_air_sroa_tt_facts_use_p(Facts, Rn) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Facts)) andalso
            (al_car(al_car(Facts)) =:= "len-of") andalso
            maps:is_key(al_nth(1, al_car(Facts)), Rn)) of
            true -> true;
            false -> xa_air_sroa_tt_facts_use_p(al_cdr(Facts), Rn)
        end
    end.

%% True when an instruction of `insts` from `i` reads a member of `rn`.
xa_air_sroa_tt_insts_use_p(Insts, I, N, Rn) ->
    case (I >= N) of
        true -> nil;
        false -> case (al_truthy(xa_air_sroa_tt_ops_use_p(xa_air_inst_args(al_at(Insts, I)), Rn)) orelse
            al_truthy(xa_air_sroa_tt_facts_use_p(xa_air_inst_facts(al_at(Insts, I)), Rn))) of
            true -> true;
            false -> xa_air_sroa_tt_insts_use_p(Insts, al_wrap((I + 1)), N, Rn)
        end
    end.

%% True when the facts of a block parameter of `ps` name a member of `rn` (a `len-of` fact).
xa_air_sroa_tt_params_use_p(Ps, Rn) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_sroa_tt_facts_use_p(
            case (al_pairp(al_cdr(al_car(Ps))) andalso al_pairp(al_cdr(al_cdr(al_car(Ps))))) of
                true -> al_nth(2, al_car(Ps));
                false -> nil
            end,
            Rn
        )) of
            true -> true;
            false -> xa_air_sroa_tt_params_use_p(al_cdr(Ps), Rn)
        end
    end.

%% Worklist search from the thread target: true when a block reachable without entering the region reads a region
%% name in an instruction, a terminator or a parameter fact (the retargeted edge would bypass its definition).
xa_air_sroa_tt_unsafe_p(Work, Cx, Region, Rn, Seen) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> nil;
        false ->
            Nm = al_car(Work),
            Bi = maps:get(Nm, al_nth(1, Cx), nil),
            case (maps:is_key(Nm, Seen) orelse maps:is_key(Nm, Region) orelse (Bi =:= nil orelse Bi =:= [])) of
                true -> xa_air_sroa_tt_unsafe_p(al_cdr(Work), Cx, Region, Rn, Seen);
                false ->
                    Blk = al_at(al_nth(0, Cx), Bi),
                    Insts = xa_air_blk_insts(Blk),
                    case (al_truthy(xa_air_sroa_tt_insts_use_p(Insts, 0, al_len(Insts), Rn)) orelse
                        al_truthy(xa_air_sroa_tt_params_use_p(xa_air_blk_params(Blk), Rn)) orelse
                        al_truthy(xa_air_sroa_tt_ops_use_p(xa_air_term_args(xa_air_blk_term(Blk)), Rn))) of
                        true -> true;
                        false ->
                            xa_air_sroa_tt_unsafe_p(
                                xa_append_fast(xa_air_sroa_succ_names(Blk, #{}), al_cdr(Work)),
                                Cx,
                                Region,
                                Rn,
                                al_put(Seen, Nm, true)
                            )
                    end
            end
    end.

%% Threaded replacement of the edge `e` leaving block `pname`, or nil: the walk must decide a branch, end at an
%% ordinary block other than `pname` that is not a loop header, pass it only values defined outside the region, and no
%% block it reaches without re-entering the region may read a region name.
xa_air_sroa_tt_edge(E, Pname, Cx) ->
    W = case (xa_air_v_op_tag(E) =:= 'blk-ref') of
        true -> xa_air_sroa_tt_walk(al_nth(1, E), al_nth(2, E), #{}, Cx, 12, nil, #{});
        false -> nil
    end,
    case ((W =:= nil orelse W =:= []) orelse
        (not al_truthy(al_nth(2, W))) orelse
        (al_nth(0, W) =:= Pname) orelse
        maps:is_key(Pname, al_nth(3, W))) of
        true -> nil;
        false ->
            Tb = al_at(al_nth(0, Cx), maps:get(al_nth(0, W), al_nth(1, Cx), nil)),
            Rn = xa_air_sroa_tt_defs(maps:keys(al_nth(3, W)), Cx, #{}),
            case (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Tb), "loop-header")) orelse
                al_truthy(xa_air_sroa_tt_ops_use_p(al_nth(1, W), Rn)) orelse
                al_truthy(xa_air_sroa_tt_unsafe_p([al_nth(0, W)], Cx, al_nth(3, W), Rn, #{}))) of
                true -> nil;
                false -> ['blk-ref', al_nth(0, W), al_nth(1, W)]
            end
    end.

%% Terminator arguments `ops` with the first threadable block reference replaced. Returns `(ops . changed)`.
xa_air_sroa_tt_term_ops(Ops, Pname, Cx, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> [lists:reverse(Acc)];
        false ->
            Ne = xa_air_sroa_tt_edge(al_car(Ops), Pname, Cx),
            case (Ne =:= nil orelse Ne =:= []) of
                true -> xa_air_sroa_tt_term_ops(al_cdr(Ops), Pname, Cx, al_cons(al_car(Ops), Acc));
                false -> al_cons(xa_append_fast(lists:reverse(Acc), al_cons(Ne, al_cdr(Ops))), true)
            end
    end.

%% Blocks with the first threadable `jump` / `br` edge (from block `b`) retargeted, or nil when no edge threads.
% -spec xa_air_sroa_tt_scan(any(), integer(), integer(), any()) -> any().
xa_air_sroa_tt_scan(Blocks, B, Nb, Cx) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            Op = al_str(xa_air_term_op(Term)),
            R = case ((Op =:= "jump") orelse (Op =:= "br")) of
                true -> xa_air_sroa_tt_term_ops(xa_air_term_args(Term), xa_air_blk_name(Blk), Cx, nil);
                false -> nil
            end,
            case ((R =:= nil orelse R =:= []) orelse (not al_truthy(al_cdr(R)))) of
                true -> xa_air_sroa_tt_scan(Blocks, al_wrap((B + 1)), Nb, Cx);
                false ->
                    xa_air_opt_h_merge_blks(
                        Blocks,
                        0,
                        Nb,
                        al_put(#{}, B, xa_air_mk_blk(
                            xa_air_blk_id(Blk),
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            xa_air_blk_insts(Blk),
                            xa_air_mk_term(Op, al_car(R), xa_air_term_src(Term), xa_air_term_attrs(Term)),
                            xa_air_blk_attrs(Blk)
                        )),
                        nil
                    )
            end
    end.

%% Threads up to `fuel` edges, one per round over a freshly indexed CFG. Returns the new blocks, or nil if none threads.
% -spec xa_air_sroa_tt_loop(any(), integer(), any(), any(), integer(), any()) -> any().
xa_air_sroa_tt_loop(Blocks, Nb, Blkidx, Cvm, Fuel, Chg) ->
    case (Fuel =< 0) of
        true ->
            case al_truthy(Chg) of
                true -> Blocks;
                false -> nil
            end;
        false ->
            Cfg = xa_air_sroa_cfg_loop(Blocks, 0, Nb, #{}, #{}),
            R = xa_air_sroa_tt_scan(Blocks, 0, Nb, [Blocks, Blkidx, al_car(Cfg), al_cdr(Cfg), Cvm]),
            case (R =:= nil orelse R =:= []) of
                true ->
                    case al_truthy(Chg) of
                        true -> Blocks;
                        false -> nil
                    end;
                false -> xa_air_sroa_tt_loop(R, Nb, Blkidx, Cvm, al_wrap((Fuel - 1)), true)
            end
    end.

%% Constant-tag jump threading of a handler-free function of at most 600 blocks (`fn` itself when nothing threads).
xa_air_sroa_tt_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    case ((Nb < 3) orelse (Nb > 600) orelse al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb))) of
        true -> Fn;
        false ->
            R = xa_air_sroa_tt_loop(
                Blocks,
                Nb,
                xa_air_sroa_blkidx(Blocks, 0, Nb, #{}),
                xa_air_sroa_cv_scan(Blocks, 0, Nb, #{}),
                8,
                nil
            ),
            case (R =:= nil orelse R =:= []) of
                true -> Fn;
                false -> xa_air_opt_rebuild_fn(Fn, R)
            end
    end.

%% Adds, for each fact-free parameter of `ps` whose argument is a variable, `param -> argument` to `subst` and its index
%% to the dropped list of block `bname` in `drop`. Returns `(subst . drop)`.
% -spec xa_air_sroa_f1_params(any(), any(), integer(), any(), any()) -> any().
xa_air_sroa_f1_params(Ps, Args, J, Bname, Acc) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> Acc;
        false ->
            P = al_car(Ps),
            A = al_car(Args),
            Ok = (al_null(case (al_pairp(al_cdr(P)) andalso al_pairp(al_cdr(al_cdr(P)))) of
                    true -> al_nth(2, P);
                    false -> nil
                end) andalso
                (not al_null(xa_air_sroa_vname(A))) andalso
                (not (xa_air_sroa_vname(A) =:= xa_air_v_param_name(P)))),
            xa_air_sroa_f1_params(
                al_cdr(Ps),
                al_cdr(Args),
                al_wrap((J + 1)),
                Bname,
                case al_truthy(Ok) of
                    true -> al_cons(al_put(al_car(Acc), xa_air_v_param_name(P), A), al_put(al_cdr(Acc), Bname, al_cons(J, maps:get(Bname, al_cdr(Acc), nil))));
                    false -> Acc
                end
            )
    end.

%% Folding plan of blocks `b`.. with exactly one incoming terminator edge (`inc` maps a block to its incoming argument
%% lists; entry, handler and instruction-target blocks excluded). Returns `(subst . drop)`.
% -spec xa_air_sroa_f1_plan(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_sroa_f1_plan(Blocks, B, Nb, Inc, Badt, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, B),
            Nm = xa_air_blk_name(Blk),
            Es = maps:get(Nm, Inc, nil),
            xa_air_sroa_f1_plan(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Inc,
                Badt,
                case (al_null(xa_air_blk_params(Blk)) orelse
                    maps:is_key(Nm, Badt) orelse
                    (not (is_list(Es) andalso Es =/= [])) orelse
                    (not al_null(al_cdr(Es)))) of
                    true -> Acc;
                    false -> xa_air_sroa_f1_params(xa_air_blk_params(Blk), al_car(Es), 0, Nm, Acc)
                end
            )
    end.

%% Final operand of the substitution chain from `op` (at most `fuel` steps), or nil when the chain does not end within
%% them (a cycle).
% -spec xa_air_sroa_f1_final(any(), any(), integer()) -> any().
xa_air_sroa_f1_final(Op, Subst, Fuel) ->
    Nm = xa_air_sroa_vname(Op),
    Rep = case (Nm =:= nil orelse Nm =:= []) of
        true -> nil;
        false -> maps:get(Nm, Subst, nil)
    end,
    case (Rep =:= nil orelse Rep =:= []) of
        true -> Op;
        false -> case (Fuel =< 0) of
            true -> nil;
            false -> xa_air_sroa_f1_final(Rep, Subst, al_wrap((Fuel - 1)))
        end
    end.

%% `subst` with every chain of `keys` resolved to its final operand, or nil when one does not end. Flattening first
%% keeps the rewrite independent of `xa-air-sroa-resolve`'s fixed step bound, which a longer chain of folded
%% single-predecessor parameters would exceed and leave a dropped parameter in use.
xa_air_sroa_f1_flatten(Keys, Subst, Out) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Out;
        false ->
            Fin = xa_air_sroa_f1_final(maps:get(al_car(Keys), Subst, nil), Subst, al_len(Subst)),
            case (Fin =:= nil orelse Fin =:= []) of
                true -> nil;
                false -> xa_air_sroa_f1_flatten(al_cdr(Keys), Subst, al_put(Out, al_car(Keys), Fin))
            end
    end.

%% Replaces the fact-free parameters of every single-predecessor block by the arguments of its incoming edge (`fn`
%% itself when none folds, or when a substitution chain is cyclic: unreachable blocks are pruned first, so none is).
xa_air_sroa_f1_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Cfg = xa_air_sroa_cfg_loop(Blocks, 0, Nb, #{}, #{}),
    Pl = xa_air_sroa_f1_plan(Blocks, 1, Nb, al_car(Cfg), al_cdr(Cfg), al_cons(#{}, #{})),
    Flat = case (al_len(al_car(Pl)) =:= 0) of
        true -> nil;
        false -> xa_air_sroa_f1_flatten(maps:keys(al_car(Pl)), al_car(Pl), #{})
    end,
    case (Flat =:= nil orelse Flat =:= []) of
        true -> Fn;
        false ->
            xa_air_opt_rebuild_fn(
                Fn,
                xa_air_sroa_rw_blocks(
                    Blocks,
                    0,
                    Nb,
                    xa_air_sroa_blkidx(Blocks, 0, Nb, #{}),
                    #{},
                    [#{}, Flat, #{}, al_cdr(Pl), #{}, nil],
                    nil
                )
            )
    end.

%% Parameter folding, constant folding and pruning, repeated (at most `fuel` more times) while one of them changes
%% the function: a dispatch whose tag a fold made constant then loses its dead arm and its join a predecessor.
% -spec xa_air_sroa_tt_settle(any(), integer()) -> any().
xa_air_sroa_tt_settle(Fn, Fuel) ->
    F1 = xa_air_sroa_f1_fn(Fn),
    Cf = xa_air_opt_h_cfold(F1),
    Pr = xa_air_opt_prune_unreachable(Cf),
    case ((Fuel =< 0) orelse ((F1 =:= Fn) andalso (Cf =:= F1) andalso (Pr =:= Cf))) of
        true -> Pr;
        false -> xa_air_sroa_tt_settle(Pr, al_wrap((Fuel - 1)))
    end.

%% Constant-tag threading of `fn` followed by the settle loop, or `fn` itself when nothing threads.
xa_air_sroa_tt_clean(Fn) ->
    T1 = xa_air_sroa_tt_fn(Fn),
    case (T1 =:= Fn) of
        true -> Fn;
        false -> xa_air_sroa_tt_settle(xa_air_opt_prune_unreachable(T1), 4)
    end.

%% Self-test fixture functions, part 1: an `f64` pair returner, its tailcall forwarder and their callers (unboxed
%% `(f64 f64)` lanes), and a raw-f64-struct constructor read field by field (unboxed fields, no allocation left).
xa_air_ipa_ret_st_src_a() ->
    Lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n",
    ("  (func rmv_loop ((a f64) (b f64)) -> (val val)\n" ++ Lo ++ "    (block entry ((a f64) (b f64))\n      (jump lp a b (i 2)))\n" ++ "    (block lp ((x f64) (y f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n" ++ "    (block bd ()\n      (= (x1 f64) (l.fadd x y))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y k1))\n" ++ "    (block dn ()\n      (= (bx val) (h.f64.box x) (facts (kind f64)))\n      (= (by val) (h.f64.box y) (facts (kind f64)))\n" ++ "      (ret bx by)))\n" ++ "  (func rmv_fwd ((a f64) (b f64)) -> (val val)\n" ++ Lo ++ "    (block entry ((a f64) (b f64))\n      (tailcall (sym rmv_loop) a b)))\n" ++ "  (func use_rmv ((a f64) (b f64)) -> (f64)\n" ++ Lo ++ "    (block entry ((a f64) (b f64))\n      (= ((p val) (q val)) (call (sym rmv_fwd) a b) (attr mv-exact t))\n" ++ "      (= (u f64) (h.f64.unbox p))\n      (= (w f64) (h.f64.unbox q))\n      (= (s f64) (l.fadd u w))\n      (ret s)))\n" ++ "  (func rv2_loop ((a f64) (b f64)) -> (val)\n" ++ Lo ++ "    (block entry ((a f64) (b f64))\n      (jump lp a b (i 2)))\n" ++ "    (block lp ((x f64) (y f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n" ++ "    (block bd ()\n      (= (x1 f64) (l.fmul x y))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y k1))\n" ++ "    (block dn ()\n      (= (s val) (h.const (sym __struct_v2)))\n      (= (p ptr) (l.alloc (i 32) (i 8312)))\n" ++ "      (l.store (type val) p (i 8) s)\n      (l.store (type f64) p (i 16) x)\n      (l.store (type f64) p (i 24) y)\n" ++ "      (= (r val) (l.tag p (i 5)))\n      (ret r)))\n" ++ "  (func use_rv2 ((a f64) (b f64)) -> (f64)\n" ++ Lo ++ "    (block entry ((a f64) (b f64))\n      (= (r val) (call (sym rv2_loop) a b))\n" ++ "      (= (x f64) (l.load (type f64) r (i 11)))\n      (= (y f64) (l.load (type f64) r (i 19)))\n" ++ "      (= (z f64) (l.fadd x y))\n      (ret z)))\n").

%% Self-test fixture functions, part 2: a `Result`-shaped returner (`Ok` tag 7 with a fresh `f64` box, `Err` tag 8 with
%% a symbol) read by a caller (a `(val val f64)` clone and a tag dispatch at the call site), the same returner whose
%% record escapes (kept), and a join of two such records dispatched on their constant tags (threaded: no box left).
xa_air_ipa_ret_st_src_b() ->
    Lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n",
    ("  (func rres_loop ((a f64) (n i64)) -> (val)\n" ++ Lo ++ "    (block entry ((a f64) (n i64))\n      (jump lp a n))\n" ++ "    (block lp ((x f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n" ++ "    (block bd ()\n      (= (k1 i64) (l.sub k (i 1)))\n      (= (ng b1) (l.lt k1 (i 0)))\n      (br ng er lp2))\n" ++ "    (block lp2 ()\n      (jump lp x k1))\n" ++ "    (block er ()\n      (= (te val) (h.const (i 8)))\n      (= (m val) (h.const (sym oops)))\n" ++ "      (= (e val) (h.vec.new te m))\n      (ret e))\n" ++ "    (block dn ()\n      (= (to val) (h.const (i 7)))\n      (= (bx val) (h.f64.box x) (facts (kind f64)))\n" ++ "      (= (o val) (h.vec.new to bx))\n      (ret o)))\n" ++ "  (func use_rres ((a f64)) -> (val)\n" ++ Lo ++ "    (block entry ((a f64))\n      (= (r val) (call (sym rres_loop) a (i 2)))\n" ++ "      (= (i1 val) (h.const (i 1)))\n      (= (pv val) (h.vec.ref r i1))\n      (ret pv)))\n" ++ "  (func use_rres_esc ((a f64)) -> (val)\n" ++ Lo ++ "    (block entry ((a f64))\n      (= (r val) (call (sym rres_loop) a (i 2)))\n      (ret r)))\n" ++ "  (func tt_join ((a f64) (f b1)) -> (f64)\n" ++ Lo ++ "    (block entry ((a f64) (f b1))\n      (br f ok er))\n" ++ "    (block ok ()\n      (= (t1 val) (h.const (i 7)))\n      (= (bx val) (h.f64.box a) (facts (kind f64)))\n" ++ "      (= (r1 val) (h.vec.new t1 bx))\n      (jump j r1))\n" ++ "    (block er ()\n      (= (t2 val) (h.const (i 8)))\n      (= (m val) (h.const (sym oops)))\n" ++ "      (= (r2 val) (h.vec.new t2 m))\n      (jump j r2))\n" ++ "    (block j ((r val))\n      (= (i0 val) (h.const (i 0)))\n      (= (tg val) (h.vec.ref r i0))\n      (jump d tg))\n" ++ "    (block d ((g val))\n      (= (k7 val) (h.const (i 7)))\n      (= (c b1) (h.eq g k7))\n      (br c hit miss))\n" ++ "    (block hit ()\n      (= (i1 val) (h.const (i 1)))\n      (= (pv val) (h.vec.ref r i1))\n" ++ "      (= (u f64) (h.f64.unbox pv))\n      (ret u))\n" ++ "    (block miss ()\n      (= (w f64) (l.fadd a a))\n      (ret w))))\n").

%% Self-test fixture functions, part 3: a loop whose back edge passes the constant its header dispatches on (never
%% threaded past the header), a dispatch whose target block carries a `len-of` fact on a join parameter (never
%% threaded), and an `f64` pair returner declared without the trap effect (its clone unboxes, so it gains it).
xa_air_ipa_ret_st_src_c() ->
    Lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n",
    ("  (func tt_work ((x val)) -> (val)\n    (attrs (effects read write alloc move hp trap div))\n" ++ "    (block entry ((x val))\n      (ret x)))\n" ++ "  (func tt_hdr ((k val) (tag val)) -> (val)\n" ++ Lo ++ "    (block entry ((k val) (tag val))\n      (jump hd k tag))\n" ++ "    (block hd ((a val) (tv val))\n      (attrs loop-header)\n      (= (g val) (h.const (sym go)))\n" ++ "      (= (c b1) (h.eq tv g))\n      (br c th el))\n" ++ "    (block th ()\n      (= (z val) (h.const (i 0)))\n      (= (r val) (call (sym tt_work) z))\n" ++ "      (= (n val) (h.const (i 999)))\n      (= (d b1) (h.eq r n))\n      (br d dn bk))\n" ++ "    (block dn ()\n      (ret r))\n" ++ "    (block bk ()\n      (= (o val) (h.const (i 1)))\n      (= (g2 val) (h.const (sym go)))\n      (jump hd o g2))\n" ++ "    (block el ()\n      (= (q val) (h.const (i 0)))\n      (ret q)))\n" ++ "  (func tt_lenf ((x val) (c b1)) -> (val)\n" ++ Lo ++ "    (block entry ((x val) (c b1))\n      (br c pa pb))\n" ++ "    (block pa ()\n      (= (k7 val) (h.const (i 7)))\n      (jump jn k7 x))\n" ++ "    (block pb ()\n      (= (k8 val) (h.const (i 8)))\n      (jump jn k8 x))\n" ++ "    (block jn ((tv val) (v val))\n      (= (s7 val) (h.const (i 7)))\n      (= (e b1) (h.eq tv s7))\n" ++ "      (br e (tg x) (ot x)))\n" ++ "    (block tg ((w val ((len-of v))))\n      (ret w))\n" ++ "    (block ot ((u val))\n      (ret u)))\n" ++ "  (func rmv_nt ((a f64) (b f64)) -> (val val)\n    (attrs (effects read write alloc move hp div) loop-opt)\n" ++ "    (block entry ((a f64) (b f64))\n      (jump lp a b (i 2)))\n" ++ "    (block lp ((x f64) (y f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n" ++ "    (block bd ()\n      (= (x1 f64) (l.fadd x y))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y k1))\n" ++ "    (block dn ()\n      (= (bx val) (h.f64.box x) (facts (kind f64)))\n      (= (by val) (h.f64.box y) (facts (kind f64)))\n" ++ "      (ret bx by)))\n" ++ "  (func use_rmv_nt ((a f64) (b f64)) -> (f64)\n" ++ Lo ++ "    (block entry ((a f64) (b f64))\n      (= ((p val) (q val)) (call (sym rmv_nt) a b) (attr mv-exact t))\n" ++ "      (= (u f64) (h.f64.unbox p))\n      (= (w f64) (h.f64.unbox q))\n      (= (s f64) (l.fadd u w))\n      (ret s)))\n").

%% Blocks `c<k>`..`c<n>` of the chain fixture, each passing its parameter to the next and the last returning it.
% -spec xa_air_ipa_ret_st_chain_blks(integer(), integer(), any()) -> any().
xa_air_ipa_ret_st_chain_blks(K, N, Acc) ->
    case (K > N) of
        true -> Acc;
        false ->
            Ks = al_str(K),
            Hdr = ("    (block c" ++ (Ks ++ (" ((p" ++ (Ks ++ " val))\n")))),
            Term = case (K =:= N) of
                true -> ("      (ret p" ++ (Ks ++ ")))\n"));
                false -> ("      (jump c" ++ (al_str(al_wrap((K + 1))) ++ (" p" ++ (Ks ++ "))\n"))))
            end,
            xa_air_ipa_ret_st_chain_blks(al_wrap((K + 1)), N, (Acc ++ (Hdr ++ Term)))
    end.

%% Self-test fixture: `f1_chain`, a chain of `n` single-predecessor blocks each forwarding one parameter, longer than
%% the step bound of `xa-air-sroa-resolve`, so folding them must flatten the substitution first.
% -spec xa_air_ipa_ret_st_chain_src(integer()) -> any().
xa_air_ipa_ret_st_chain_src(N) ->
    ("  (func f1_chain ((x val)) -> (val)\n    (attrs (effects read write alloc move hp trap div) loop-opt)\n" ++ ("    (block entry ((x val))\n      (jump c1 x))\n" ++ xa_air_ipa_ret_st_chain_blks(1, N, ""))).

%% First block-reference target of the terminator of block `bname` in `fn`, or nil.
xa_air_ipa_ret_st_target(Fn, Bname) ->
    Blocks = xa_air_fn_blocks(Fn),
    Bi = maps:get(Bname, xa_air_sroa_blkidx(Blocks, 0, al_len(Blocks), #{}), nil),
    Ops = case (Bi =:= nil orelse Bi =:= []) of
        true -> nil;
        false -> xa_air_term_args(xa_air_blk_term(al_at(Blocks, Bi)))
    end,
    Ref = xa_air_ipa_ret_st_first_ref(Ops),
    case (Ref =:= nil orelse Ref =:= []) of
        true -> nil;
        false -> al_nth(1, Ref)
    end.

%% First block reference among the terminator operands `ops`, or nil.
xa_air_ipa_ret_st_first_ref(Ops) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case (xa_air_v_op_tag(al_car(Ops)) =:= 'blk-ref') of
            true -> al_car(Ops);
            false -> xa_air_ipa_ret_st_first_ref(al_cdr(Ops))
        end
    end.

%% Operand returned by the last block of `fn`.
xa_air_ipa_ret_st_last_ret(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    al_car(xa_air_term_args(xa_air_blk_term(al_at(Blocks, al_wrap((al_len(Blocks) - 1)))))).

%% Second half of the return-slot self-test: a 75-block parameter chain folds to the entry parameter and verifies,
%% threading never passes a loop header or a `len-of` parameter fact naming a skipped value, and a clone that unboxes
%% declares the trap effect. Returns the failing check names consed onto `acc`.
xa_air_ipa_ret_selftest_b(Acc) ->
    Pr = xa_air_parse_str(("(air-module st_ipa_ret_b\n" ++ (xa_air_ipa_ret_st_src_c() ++ (xa_air_ipa_ret_st_chain_src(75) ++ ")\n")))),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> al_cons(("ipa-ret-b-parse: " ++ al_str(al_cdr(Pr))), Acc);
        false ->
            M0 = al_cdr(Pr),
            Ch = xa_air_sroa_f1_fn(xa_air_opt_licm_st_find_fn(M0, "f1_chain")),
            Hd = xa_air_sroa_tt_clean(xa_air_opt_licm_st_find_fn(M0, "tt_hdr")),
            Lf = xa_air_sroa_tt_clean(xa_air_opt_licm_st_find_fn(M0, "tt_lenf")),
            F1 = xa_air_ipa_ret_sroa(xa_air_mod_funcs(M0), #{}),
            Nt = xa_air_ipa_ret_st_clone(F1, "rmv_nt"),
            V0 = xa_air_verify_mod(M0),
            V1 = xa_air_verify_mod(xa_air_ipa_ret_st_mod(M0, [xa_air_opt_licm_st_find_fn(M0, "tt_work"), Ch, Hd, Lf])),
            V2 = xa_air_verify_mod(xa_air_ipa_ret_st_mod(M0, F1)),
            xa_append_fast(
                xa_air_opt_licm_st_fails(
                    [
                        xa_air_opt_licm_st_check((not al_null(al_car(V0))), "ipa-ret-b-fixture-verify"),
                        xa_air_opt_licm_st_check(
                            (xa_air_ipa_ret_st_last_ret(Ch) =:= [var, "x"]),
                            "ipa-ret-f1-chain75-flattened"
                        ),
                        xa_air_opt_licm_st_check((not al_null(al_car(V1))), "ipa-ret-f1-thread-verify"),
                        xa_air_opt_licm_st_check(
                            (xa_air_ipa_ret_st_target(Hd, "bk") =:= "hd"),
                            "ipa-ret-thread-keeps-loop-header"
                        ),
                        xa_air_opt_licm_st_check(
                            (xa_air_ipa_ret_st_target(Lf, "pa") =:= "jn"),
                            "ipa-ret-thread-param-fact-use"
                        ),
                        xa_air_opt_licm_st_check(
                            ((not (Nt =:= nil orelse Nt =:= [])) andalso
                                (not ((xa_air_fn_effects(Nt) band xa_air_eff_bit("trap")) =:= 0))),
                            "ipa-ret-clone-trap-effect"
                        ),
                        xa_air_opt_licm_st_check((not al_null(al_car(V2))), "ipa-ret-b-out-verify")
                    ],
                    nil
                ),
                Acc
            )
    end.

%% Module `m0` with its functions replaced by `fs`.
xa_air_ipa_ret_st_mod(M0, Fs) ->
    xa_air_mk_mod(xa_air_mod_name(M0), xa_air_mod_data(M0), Fs, xa_air_mod_attrs(M0)).

%% First Pass B clone in `fns` whose `ipa-owner` is `owner`, or nil.
xa_air_ipa_ret_st_clone(Fns, Owner) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false -> case (xa_air_v_get_attr(xa_air_fn_attrs(al_car(Fns)), "ipa-owner") =:= al_cons(true, Owner)) of
            true -> al_car(Fns);
            false -> xa_air_ipa_ret_st_clone(al_cdr(Fns), Owner)
        end
    end.

%% Return types of the first function of `fns` whose `ipa-owner` attribute is `owner` (a Pass B clone), or nil.
xa_air_ipa_ret_st_rets(Fns, Owner) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false -> case (xa_air_v_get_attr(xa_air_fn_attrs(al_car(Fns)), "ipa-owner") =:= al_cons(true, Owner)) of
            true -> xa_air_fn_rets(al_car(Fns));
            false -> xa_air_ipa_ret_st_rets(al_cdr(Fns), Owner)
        end
    end.

%% Runs the return-slot self-test: Pass B over the fixtures (clone lane types, rewritten and kept call sites), SROA
%% after it (no allocation left in the readers), the threading pipeline on the merged dispatch, and the AIR verifier on
%% every result. Returns nil on success or a list of failing check names.
xa_air_ipa_ret_selftest() ->
    Pr = xa_air_parse_str(("(air-module st_ipa_ret\n" ++ (xa_air_ipa_ret_st_src_a() ++ xa_air_ipa_ret_st_src_b()))),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> [("ipa-ret-parse: " ++ al_str(al_cdr(Pr)))];
        false ->
            M0 = al_cdr(Pr),
            F1 = xa_air_ipa_ret_sroa(xa_air_mod_funcs(M0), #{}),
            F2 = xa_air_sroa_st_map(F1, nil),
            Mb = xa_air_mk_mod(xa_air_mod_name(M0), xa_air_mod_data(M0), F1, xa_air_mod_attrs(M0)),
            M = xa_air_mk_mod(xa_air_mod_name(M0), xa_air_mod_data(M0), F2, xa_air_mod_attrs(M0)),
            Tj = xa_air_opt_h_fn_dk(xa_air_opt_licm_st_find_fn(M0, "tt_join"), #{}),
            Mt = xa_air_mk_mod(xa_air_mod_name(M0), xa_air_mod_data(M0), [Tj], xa_air_mod_attrs(M0)),
            V0 = xa_air_verify_mod(M0),
            V1 = xa_air_verify_mod(M),
            V2 = xa_air_verify_mod(Mt),
            xa_air_opt_licm_st_fails(
                [
                    xa_air_opt_licm_st_check((not al_null(al_car(V0))), "ipa-ret-fixture-verify"),
                    xa_air_opt_licm_st_check((not al_null(al_car(V1))), "ipa-ret-out-verify"),
                    xa_air_opt_licm_st_check(
                        (xa_air_ipa_ret_st_rets(F1, "rmv_loop") =:= ["f64", "f64"]),
                        "ipa-ret-mv-f64-lanes"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_ipa_ret_st_rets(F1, "rmv_fwd") =:= ["f64", "f64"]),
                        "ipa-ret-mv-forwarder"
                    ),
                    xa_air_opt_licm_st_check(
                        ((xa_air_sroa_st_n(M, "use_rmv", "call") =:= 1) andalso
                            (xa_air_sroa_st_n(M, "use_rmv", "h.f64.box") =:= 0)),
                        "ipa-ret-mv-caller-unboxed"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_ipa_ret_st_rets(F1, "rv2_loop") =:= ["f64", "f64"]),
                        "ipa-ret-raw-f64-lanes"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "use_rv2", "l.alloc") =:= 0),
                        "ipa-ret-raw-f64-zero-alloc"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_ipa_ret_st_rets(F1, "rres_loop") =:= ["val", "val", "f64"]),
                        "ipa-ret-mix-lanes"
                    ),
                    xa_air_opt_licm_st_check(
                        ((xa_air_sroa_st_n(Mb, "use_rres", "h.vec.new") =:= 2) andalso
                            (xa_air_sroa_st_n(Mb, "use_rres", "h.eq") =:= 1)),
                        "ipa-ret-mix-tag-dispatch"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "use_rres", "h.vec.new") =:= 0),
                        "ipa-ret-mix-record-gone"
                    ),
                    xa_air_opt_licm_st_check(
                        ((xa_air_sroa_st_n(Mb, "use_rres_esc", "h.vec.new") =:= 0) andalso
                            (xa_air_opt_licm_st_find_fn(Mb, "use_rres_esc") =:= xa_air_opt_licm_st_find_fn(M0, "use_rres_esc"))),
                        "ipa-ret-mix-escape-not-rewritten"
                    ),
                    xa_air_opt_licm_st_check((not al_null(al_car(V2))), "ipa-ret-thread-verify"),
                    xa_air_opt_licm_st_check(
                        ((xa_air_sroa_st_n(Mt, "tt_join", "h.f64.box") =:= 0) andalso
                            (xa_air_sroa_st_n(Mt, "tt_join", "h.vec.new") =:= 0)),
                        "ipa-ret-thread-box-gone"
                    )
                ],
                xa_air_opt_ll_sb_selftest(xa_air_ipa_ret_selftest_b(nil))
            )
    end.

%% AIR-L fixture for Pass E forwarding-block dominance preservation (r13 defined in `fwd` and read in `hot`).
% local
xa_air_opt_sb_st_fwd_src() ->
    ("(air-module st_sb_fwd\n" ++ "  (func f_sb ((s val ((kind string))) (i val (fix)) (n val (fix)) (f b1)) -> (val)\n" ++ "    (attrs (effects read trap noreturn) loop-opt)\n" ++ "    (block entry ((s val ((kind string))) (i val (fix)) (n val (fix)) (f b1)) (br f chk pre2))\n" ++ "    (block chk () (= (ib i64) (l.val.bits i)) (= (ix i64) (l.sar ib (i 3))) (= (sl i64) (l.load (type i64) s (i 6))) (= (ok b1) (l.ult ix sl)) (br ok pre1 pre2))\n" ++ "    (block pre1 () (= (b8 i8) (l.loadx (type i8) s ix (i 1) (i 14))) (= (bz i64) (l.zext (type i64) b8)) (jump (fwd i)))\n" ++ "    (block pre2 () (jump (fwd n)))\n" ++ "    (block fwd ((r13 val)) (jump (join r13)))\n" ++ "    (block join ((p0 val)) (= (pb i64) (l.val.bits p0)) (= (nb i64) (l.val.bits n)) (= (rc b1) (l.lt pb nb)) (br rc bchk (done p0)))\n" ++ "    (block bchk () (= (px i64) (l.sar pb (i 3))) (= (sl2 i64) (l.load (type i64) s (i 6))) (= (u2 b1) (l.ult px sl2)) (br u2 bload oob))\n" ++ "    (block bload () (= (l8 i8) (l.loadx (type i8) s px (i 1) (i 14))) (= (lz i64) (l.zext (type i64) l8)) (= (ls i64) (l.shl lz (i 3))) (= (eq b1) (l.eq ls (i 472))) (br eq (done p0) hot))\n" ++ "    (block hot () (ret r13))\n" ++ "    (block oob () (attrs cold) (trap (sym bounds)))\n" ++ "    (block done ((rv val)) (ret rv))))\n").

%% AIR-H fixture for Pass C relational `len-of` collision and cycle `div` effect-mask guards.
% local
xa_air_opt_ll_st_guard_src() ->
    ("(air-module st_ll_guard\n" ++ "  (func leaf_len ((x val ((kind vec))) (n i64)) -> (val)\n" ++ "    (attrs (effects read div) loop-opt)\n" ++ "    (block h ((x val ((kind vec))) (n i64)) (attrs loop-header) (= (c b1) (l.le n (i 0))) (br c done step))\n" ++ "    (block step () (= (n1 i64) (l.sub n (i 1))) (jump (h x n1)))\n" ++ "    (block done () (= (r val) (h.const (i 0)) (facts (len-of x))) (ret r)))\n" ++ "  (func c_lenof ((x val ((kind vec))) (y val ((kind vec)))) -> (val)\n" ++ "    (attrs (effects read trap div) loop-opt)\n" ++ "    (block b0 ((x val ((kind vec))) (y val ((kind vec)))) (= (res val) (call (sym leaf_len) y (i 5)) (facts (len-of x))) (ret res)))\n" ++ "  (func leaf_tot ((n i64)) -> (val)\n" ++ "    (attrs (effects read) total loop-opt)\n" ++ "    (block h ((n i64)) (attrs loop-header) (= (c b1) (l.le n (i 0))) (br c done step))\n" ++ "    (block step () (= (n1 i64) (l.sub n (i 1))) (jump (h n1)))\n" ++ "    (block done () (= (r val) (h.const (i 0))) (ret r)))\n" ++ "  (func c_nodiv () -> (val)\n" ++ "    (attrs (effects read trap) loop-opt)\n" ++ "    (block b0 () (= (res val) (call (sym leaf_tot) (i 3))) (ret res))))\n").

%% Self-test pinning Pass C (`len-of` collision, `div` effect mask) and Pass E (`peel-fwd` dominance).
% local
xa_air_opt_ll_sb_selftest(Acc) ->
    Ps = xa_air_parse_str(xa_air_opt_sb_st_fwd_src()),
    Ms = case al_truthy(al_car(Ps)) of
        true -> al_cdr(Ps);
        false -> nil
    end,
    Fs1 = case al_truthy(Ms) of
        true -> xa_air_opt_l_str_bypass_fn(al_car(xa_air_mod_funcs(Ms)));
        false -> nil
    end,
    Ms1 = case al_truthy(Fs1) of
        true -> xa_air_mk_mod(xa_air_mod_name(Ms), xa_air_mod_data(Ms), [Fs1], xa_air_mod_attrs(Ms));
        false -> nil
    end,
    Pl = xa_air_parse_str(xa_air_opt_ll_st_guard_src()),
    Ml = case al_truthy(al_car(Pl)) of
        true -> al_cdr(Pl);
        false -> nil
    end,
    Fl1 = case al_truthy(Ml) of
        true -> xa_air_opt_h_inline_leaf_loops_fns(xa_air_mod_funcs(Ml), #{});
        false -> nil
    end,
    Ml1 = case al_truthy(Fl1) of
        true -> xa_air_mk_mod(xa_air_mod_name(Ml), xa_air_mod_data(Ml), Fl1, xa_air_mod_attrs(Ml));
        false -> nil
    end,
    Fc1 = case al_truthy(Ml1) of
        true -> xa_air_opt_licm_st_find_fn(Ml1, "c_lenof");
        false -> nil
    end,
    Fc2 = case al_truthy(Ml1) of
        true -> xa_air_opt_licm_st_find_fn(Ml1, "c_nodiv");
        false -> nil
    end,
    xa_air_opt_licm_st_fails(
        [
            xa_air_opt_licm_st_check(
                ((not (Ms1 =:= nil orelse Ms1 =:= [])) andalso (not al_null(al_car(xa_air_verify_mod(Ms1))))),
                "sb-peel-fwd-dom"
            ),
            xa_air_opt_licm_st_check(
                ((not (Ml1 =:= nil orelse Ml1 =:= [])) andalso (not al_null(al_car(xa_air_verify_mod(Ml1))))),
                "ll-guard-verify"
            ),
            xa_air_opt_licm_st_check(
                ((not (Fc1 =:= nil orelse Fc1 =:= [])) andalso (al_len(xa_air_fn_blocks(Fc1)) =:= 1)),
                "ll-lenof-reject"
            ),
            xa_air_opt_licm_st_check(
                ((not (Fc2 =:= nil orelse Fc2 =:= [])) andalso (not ((xa_air_fn_effects(Fc2) band 64) =:= 0))),
                "ll-div-eff-prop"
            )
        ],
        Acc
    ).

%% True when block parameters `ps` carry no ownership/allocation-site or relational (`len-of`) fact.
xa_air_opt_ll_params_ok_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false ->
            Fs = xa_air_v_param_facts(al_car(Ps)),
            case (al_truthy(xa_air_v_has_fact_p(Fs, "unique")) orelse
                al_truthy(xa_air_v_has_fact_p(Fs, "young")) orelse
                al_truthy(xa_air_v_has_fact_p(Fs, "consuming")) orelse
                al_truthy(xa_air_v_has_fact_p(Fs, "noescape")) orelse
                al_truthy(xa_air_v_has_fact_p(Fs, "len-of"))) of
                true -> nil;
                false -> xa_air_opt_ll_params_ok_p(al_cdr(Ps))
            end
    end.

% local
xa_air_opt_ll_pure_rt_p(Rtn) ->
    ((Rtn =:= "rt_b_i64_vec_ref") orelse
        (Rtn =:= "rt_b_i32_vec_ref") orelse
        (Rtn =:= "rt_b_i64_vec_set") orelse
        (Rtn =:= "rt_b_i32_vec_set") orelse
        (Rtn =:= "rt_fbip_i64_vec_set") orelse
        (Rtn =:= "rt_fbip_i32_vec_set") orelse
        (Rtn =:= "rt_b_i64_vec_len") orelse
        (Rtn =:= "rt_b_i32_vec_len")).

%% True when instruction `ins` is pure read-only leaf AIR-H (under `-O2` without `keep-frames`, single-caller leaf
%% loops also admit integer typed-vector ref/set/len primitive ops without `unique`/`consuming`/`ret-guard`/`caps`).
% local
xa_air_opt_ll_inst_ok_p(Ins, Valtbl, DataKinds, Cname, VecOk) ->
    Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
    Info = xa_air_op_info(Op),
    As = xa_air_inst_args(Ins),
    At = xa_air_inst_attrs(Ins),
    SF64Ok = case al_truthy(VecOk) of
        true ->
            case (Op =:= "call.rt") of
                true ->
                    case (is_list(As) andalso As =/= []) of
                        true ->
                            case (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') of
                                true ->
                                    xa_air_opt_ll_pure_rt_p(al_str(xa_air_v_op_arg1(al_car(As))));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    case (not (Info =:= nil orelse Info =:= [])) of
        true ->
            case al_truthy(SF64Ok) of
                true ->
                    case (not al_truthy(xa_air_v_is_consuming_p(Ins))) of
                        true ->
                            case (not al_truthy(xa_air_v_has_attr_p(At, "ret-guard"))) of
                                true ->
                                    case (not al_truthy(xa_air_v_has_attr_p(At, "handler"))) of
                                        true ->
                                            case (not al_truthy(xa_air_v_has_attr_p(At, "noinline"))) of
                                                true ->
                                                    case (not al_truthy(xa_air_v_has_attr_p(At, "caps"))) of
                                                        true ->
                                                            case (not al_truthy(xa_air_v_has_attr_p(At, "safepoint"))) of
                                                                true ->
                                                                    case al_null(xa_air_v_get_attr(At, "cap")) of
                                                                        true ->
                                                                            case (not al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(Ins), "unique"))) of
                                                                                true ->
                                                                                    case (not al_truthy(xa_air_opt_h_inline_dsts_unique_p(xa_air_inst_dsts(Ins), Valtbl))) of
                                                                                        true ->
                                                                                            xa_air_opt_h_inline_data_ok_p(As, DataKinds);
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
                false ->
                    case (not al_truthy(xa_air_v_any_call_op_p(Op))) of
                        true ->
                            case (not (Op =:= "h.cons")) of
                                true ->
                                    case (not (Op =:= "h.vec.new")) of
                                        true ->
                                            case (not (Op =:= "h.f64.box")) of
                                                true ->
                                                    case (not (Op =:= "h.clo.new")) of
                                                        true ->
                                                            case (not (Op =:= "h.vec.make")) of
                                                                true ->
                                                                    case (not (Op =:= "h.pvec.new")) of
                                                                        true ->
                                                                            case (not (Op =:= "l.alloc")) of
                                                                                true ->
                                                                                    case (not (Op =:= "l.store")) of
                                                                                        true ->
                                                                                            case (not (Op =:= "l.storex")) of
                                                                                                true ->
                                                                                                    case (not (Op =:= "l.store.wb")) of
                                                                                                        true ->
                                                                                                            case (not (Op =:= "l.tc.store")) of
                                                                                                                true ->
                                                                                                                    case (not (Op =:= "l.alloca")) of
                                                                                                                        true ->
                                                                                                                            case ((al_nth(4, Info) band 158) =:= 0) of
                                                                                                                                true ->
                                                                                                                                    case ((al_nth(5, Info) band 193) =:= 0) of
                                                                                                                                        true ->
                                                                                                                                            xa_air_opt_h_inline_inst_ok_p(Ins, Valtbl, DataKinds, true, Cname);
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
                    end
            end;
        false -> nil
    end.

%% Validates every instruction in `insts[i..n)` as pure read-only leaf AIR-H.
% -spec xa_air_opt_ll_insts_ok_p(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_ll_insts_ok_p(Insts, I, N, Valtbl, DataKinds, Cname, SingleP) ->
    case (I >= N) of
        true -> true;
        false -> case (not al_truthy(xa_air_opt_ll_inst_ok_p(al_at(Insts, I), Valtbl, DataKinds, Cname, SingleP))) of
            true -> nil;
            false -> xa_air_opt_ll_insts_ok_p(Insts, al_wrap((I + 1)), N, Valtbl, DataKinds, Cname, SingleP)
        end
    end.

%% Validates every block `b..nb-1` of a candidate leaf-loop callee; returns total instruction count or -1 on reject.
% local
% -spec xa_air_opt_ll_blks_ok(list(), integer(), integer(), any(), any(), any(), any(), any(), integer(), integer(), integer()) -> any().
xa_air_opt_ll_blks_ok(Blocks, B, Nb, Valtbl, Blkidx, DataKinds, Cname, SingleP, Ni, Nret, MaxI) ->
    case (B >= Nb) of
        true ->
            case (Nret >= 1) of
                true -> Ni;
                false -> -1
            end;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            K = al_len(Insts),
            Ni1 = al_wrap((Ni + K)),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> xa_air_opt_licm_opstr(xa_air_term_op(Tm))
            end,
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            TmOk = case (not (Tm =:= nil orelse Tm =:= [])) of
                true ->
                    case al_truthy(xa_air_opt_h_inline_data_ok_p(Tas, DataKinds)) of
                        true ->
                            case al_truthy(xa_air_opt_h_inline_term_refs_valid_p(Tas, Blkidx)) of
                                true ->
                                    case al_null(xa_air_term_attrs(Tm)) of
                                        true ->
                                            case (Top =:= "jump") of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    case (Top =:= "br") of
                                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                        _ ->
                                                            case (Top =:= "switch") of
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
                    end;
                false -> nil
            end,
            case ((Ni1 =< MaxI) andalso
                al_truthy(TmOk) andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) andalso
                al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(Blk), Valtbl)) andalso
                al_truthy(xa_air_opt_ll_params_ok_p(xa_air_blk_params(Blk))) andalso
                al_truthy(xa_air_opt_ll_insts_ok_p(Insts, 0, K, Valtbl, DataKinds, Cname, SingleP))) of
                true ->
                    xa_air_opt_ll_blks_ok(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Valtbl,
                        Blkidx,
                        DataKinds,
                        Cname,
                        SingleP,
                        Ni1,
                        case (Top =:= "ret") of
                            true -> al_wrap((Nret + 1));
                            false -> Nret
                        end,
                        MaxI
                    );
                false -> -1
            end
    end.

%% Counts direct `call`/`call.u`/`tailcall`/`tailcall.u` references to each function across the module.
% local
% -spec xa_air_opt_ll_cnt_insts(list(), integer(), integer(), any()) -> any().
xa_air_opt_ll_cnt_insts(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            xa_air_opt_ll_cnt_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case (((Op =:= "call") orelse (Op =:= "call.u")) andalso
                    (is_list(As) andalso As =/= []) andalso
                    (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym')) of
                    true ->
                        Nm = al_str(xa_air_v_op_arg1(al_car(As))),
                        Old = maps:get(Nm, Acc, nil),
                        al_put(Acc, Nm, case (Old =:= nil orelse Old =:= []) of
                    true -> 1;
                    false -> al_wrap((Old + 1))
                end);
                    false -> Acc
                end
            )
    end.

%% Counts direct calls across blocks `b..nb-1` of one function.
% local
% -spec xa_air_opt_ll_cnt_blks(list(), integer(), integer(), any()) -> any().
xa_air_opt_ll_cnt_blks(Blocks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, B),
            A1 = xa_air_opt_ll_cnt_insts(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), Acc),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> xa_air_opt_licm_opstr(xa_air_term_op(Tm))
            end,
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            A2 = case (((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) andalso
                (is_list(Tas) andalso Tas =/= []) andalso
                (xa_air_v_op_tag(al_car(Tas)) =:= 'imm-sym')) of
                true ->
                    Nm = al_str(xa_air_v_op_arg1(al_car(Tas))),
                    Old = maps:get(Nm, A1, nil),
                    al_put(A1, Nm, case (Old =:= nil orelse Old =:= []) of
    true -> 1;
    false -> al_wrap((Old + 1))
end);
                false -> A1
            end,
            xa_air_opt_ll_cnt_blks(Blocks, al_wrap((B + 1)), Nb, A2)
    end.

xa_air_opt_ll_cnt_fns(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Blks = xa_air_fn_blocks(al_car(Fns)),
            xa_air_opt_ll_cnt_fns(al_cdr(Fns), xa_air_opt_ll_cnt_blks(Blks, 0, al_len(Blks), Acc))
    end.

% local
% -spec xa_air_opt_ll_one_lh_p(list(), integer(), integer(), integer()) -> any().
xa_air_opt_ll_one_lh_p(Blocks, B, Nb, Cnt) ->
    case (Cnt > 1) of
        true -> nil;
        false -> case (B >= Nb) of
            true -> true;
            false -> xa_air_opt_ll_one_lh_p(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, B)), "loop-header")) of
                    true -> al_wrap((Cnt + 1));
                    false -> Cnt
                end
            )
        end
    end.

%% Collects eligible tiny pure leaf-loop callees (`<= 8` blocks, `<= 16` insts, e.g. `memq`, `list-len-loop`,
%% `find-bs-before`, `scan-fixnum`, `all-digits`). Returns map `fname -> (fn . ninsts)`.
% local
xa_air_opt_ll_build_cands(Fns, DataKinds, Cnts, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            Attrs = xa_air_fn_attrs(Fn),
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Sites = begin
                C = maps:get(Nm, Cnts, nil),
                case (C =:= nil orelse C =:= []) of
                    true -> 0;
                    false -> C
                end
            end,
            SizeP = case xa_air_v_has_attr_p(Attrs, "opt-size") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_v_has_attr_p(Attrs, "wasm-compact")
            end,
            SingleP = ((Sites =:= 1) andalso
                (not al_truthy(xa_air_v_has_attr_p(Attrs, "entry"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(Attrs, "ffi-export")))),
            VecOk = case al_truthy(SingleP) of
                true ->
                    (al_null(maps:get('keep-frames', DataKinds, nil)) andalso (not al_truthy(SizeP)));
                false -> nil
            end,
            Ok0 = case al_truthy(xa_air_opt_licm_tag_p(Attrs, "loop-opt")) of
                true ->
                    case (not al_truthy(xa_air_v_has_attr_p(Attrs, "wproof-body"))) of
                        true ->
                            case (not al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(Fn))) of
                                true ->
                                    case (xa_air_fn_caps(Fn) =:= 0) of
                                        true ->
                                            case (xa_list_len(xa_air_fn_rets(Fn)) =:= 1) of
                                                true ->
                                                    case (Nb >= 2) of
                                                        true ->
                                                            case (Nb =< case (al_truthy(SingleP) andalso al_truthy(VecOk)) of
                                                                true -> 14;
                                                                false -> 8
                                                            end) of
                                                                true ->
                                                                    case al_truthy(case al_truthy(SizeP) of
                                                                        true -> (Sites =:= 1);
                                                                        false -> (Sites >= 1)
                                                                    end) of
                                                                        true ->
                                                                            case (xa_list_len(xa_air_blk_params(al_at(Blocks, 0))) =:= xa_list_len(xa_air_fn_params(Fn))) of
                                                                                true ->
                                                                                    case al_truthy(xa_air_opt_ll_one_lh_p(Blocks, 0, Nb, 0)) of
                                                                                        true ->
                                                                                            (not al_truthy(xa_air_opt_h_inline_acyclic_p(Blocks, xa_air_fn_blkidx(Fn))));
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
            Ni = case al_truthy(Ok0) of
                true ->
                    xa_air_opt_ll_blks_ok(
                        Blocks,
                        0,
                        Nb,
                        xa_air_fn_valtbl(Fn),
                        xa_air_fn_blkidx(Fn),
                        al_put(DataKinds, 'trap-ok', true),
                        Nm,
                        VecOk,
                        0,
                        0,
                        case al_truthy(SingleP) of
                            true ->
                                case al_truthy(VecOk) of
                                    true -> 32;
                                    false -> 24
                                end;
                            false -> 16
                        end
                    );
                false -> -1
            end,
            xa_air_opt_ll_build_cands(
                al_cdr(Fns),
                DataKinds,
                Cnts,
                case (Ni >= 0) of
                    true -> al_put(Acc, Nm, al_cons(Fn, Ni));
                    false -> Acc
                end
            )
    end.

%% Returns proven facts of call-site argument `opnd` in `caller`: `valtbl` facts plus `h.const` / `imm-i` fixnum fact.
% local
xa_air_opt_ll_arg_facts(Opnd, Valtbl, Blocks) ->
    Tg = xa_air_v_op_tag(Opnd),
    case (Tg =:= 'imm-i') of
        true -> case al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(Opnd))) of
            true -> ["fix"];
            false -> nil
        end;
        false -> case (Tg =:= 'imm-nil') of
            true -> [["tag", 7]];
            false -> case (Tg =:= var) of
                true -> Vn = xa_air_v_op_arg1(Opnd),
                Ve = xa_air_v_val_entry(Vn, Valtbl),
                Fs = case (Ve =:= nil orelse Ve =:= []) of
                    true -> nil;
                    false -> al_nth(2, Ve)
                end,
                B = case (Ve =:= nil orelse Ve =:= []) of
                    true -> -1;
                    false -> al_nth(3, Ve)
                end,
                Idx = case (Ve =:= nil orelse Ve =:= []) of
                    true -> -1;
                    false -> al_nth(4, Ve)
                end,
                case (is_number(B) andalso (B >= 0) andalso is_number(Idx) andalso (Idx >= 0)) of
                    true ->
                        Ins = al_at(xa_air_blk_insts(al_at(Blocks, B)), Idx),
                        Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
                        As = xa_air_inst_args(Ins),
                        Pf = case ((Op =:= "call.rt") andalso
                            (is_list(As) andalso As =/= []) andalso
                            (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym')) of
                            true -> Rn = al_str(xa_air_v_op_arg1(al_car(As))),
                            case ((Rn =:= "rt_b_bytes_find_byte") orelse
                                (Rn =:= "rt_b_bytes_skip_ws") orelse
                                (Rn =:= "rt_b_bytes_scan_atom") orelse
                                (Rn =:= "rt_b_bytes_find_json_special")) of
                                true -> "fix";
                                false -> case ((Rn =:= "rt_fbip_f64_vec_set") orelse (Rn =:= "rt_b_f64_vec_set")) of
                                    true -> ["kind", "f64-vec"];
                                    false -> case ((Rn =:= "rt_fbip_f32_vec_set") orelse (Rn =:= "rt_b_f32_vec_set")) of
                                        true -> ["kind", "f32-vec"];
                                        false -> case ((Rn =:= "rt_fbip_i64_vec_set") orelse (Rn =:= "rt_b_i64_vec_set")) of
                                            true -> ["kind", "i64-vec"];
                                            false -> case ((Rn =:= "rt_fbip_i32_vec_set") orelse (Rn =:= "rt_b_i32_vec_set")) of
                                                true -> ["kind", "i32-vec"];
                                                false -> case ((Rn =:= "rt_fbip_u8_vec_set") orelse (Rn =:= "rt_b_u8_vec_set")) of
                                                    true -> ["kind", "u8-vec"];
                                                    false -> xa_air_opt_h_def_proven_fact(Op, As)
                                                end
                                            end
                                        end
                                    end
                                end
                            end;
                            false -> case ((Op =:= "h.const") andalso
                                (is_list(As) andalso As =/= []) andalso
                                (xa_air_v_op_tag(al_car(As)) =:= 'imm-i') andalso
                                al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_car(As))))) of
                                true -> ["range", xa_air_v_op_arg1(al_car(As)), xa_air_v_op_arg1(al_car(As))];
                                false -> case ((Op =:= "l.fix.word") andalso
                                    (is_list(As) andalso As =/= []) andalso
                                    (xa_air_v_op_tag(al_car(As)) =:= 'imm-i') andalso
                                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_car(As)))) andalso
                                    ((xa_air_v_op_arg1(al_car(As)) band 7) =:= 0) andalso
                                    al_truthy(xa_air_l_fixnum_fits(al_div(xa_air_v_op_arg1(al_car(As)), 8)))) of
                                    true -> Kv = al_div(xa_air_v_op_arg1(al_car(As)), 8),
                                    ["range", Kv, Kv];
                                    false -> case ((Op =:= "l.fix.word") andalso
                                        (is_list(As) andalso As =/= []) andalso
                                        (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                                        al_truthy(xa_air_opt_r16_fixword_i32_p(xa_air_v_op_arg1(al_car(As)), Valtbl, Blocks))) of
                                        true -> ["range", -2147483648, 2147483647];
                                        false -> case al_truthy(xa_air_opt_r16_fixword_tag0_p(Ins)) of
                                            true -> "fix";
                                            false -> xa_air_opt_h_def_proven_fact(Op, As)
                                        end
                                    end
                                end
                            end
                        end,
                        Fs1 = case (Pf =:= nil orelse Pf =:= []) of
                            true -> Fs;
                            false -> xa_air_opt_facts_add(Fs, Pf)
                        end,
                        case ((is_list(Pf) andalso Pf =/= []) andalso (al_car(Pf) =:= "range")) of
                            true -> xa_air_opt_facts_add(Fs1, "fix");
                            false -> Fs1
                        end;
                    false -> Fs
                end;
                false -> nil
            end
        end
    end.

xa_air_opt_ll_facts_cover_p(Need, Have) ->
    case (Need =:= nil orelse Need =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_opt_licm_facts_sub_p([al_car(Need)], Have)) of
            true -> xa_air_opt_ll_facts_cover_p(al_cdr(Need), Have);
            false -> case (al_pairp(al_car(Need)) andalso
                (al_str(al_car(al_car(Need))) =:= "range") andalso
                (xa_list_len(al_car(Need)) =:= 3)) of
                true -> Hr = xa_air_opt_bw_range_fact(Have),
                case ((not (Hr =:= nil orelse Hr =:= [])) andalso
                    (al_nth(1, al_car(Need)) =< al_car(Hr)) andalso
                    (al_cdr(Hr) =< al_nth(2, al_car(Need)))) of
                    true -> xa_air_opt_ll_facts_cover_p(al_cdr(Need), Have);
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

xa_air_opt_ll_args_ok_p(Cargs, Cparams, Valtbl, Blocks) ->
    case ((Cargs =:= nil orelse Cargs =:= []) andalso (Cparams =:= nil orelse Cparams =:= [])) of
        true -> true;
        false -> case ((Cargs =:= nil orelse Cargs =:= []) orelse (Cparams =:= nil orelse Cparams =:= [])) of
            true -> nil;
            false -> A = al_car(Cargs),
            P = al_car(Cparams),
            Aty = xa_air_v_op_type(A, Valtbl),
            Pfs = xa_air_v_param_facts(P),
            case ((not (Aty =:= nil orelse Aty =:= [])) andalso
                al_truthy(xa_air_type_eq_p(Aty, xa_air_v_param_type(P))) andalso
                ((Pfs =:= nil orelse Pfs =:= []) orelse
                    al_truthy(xa_air_opt_ll_facts_cover_p(Pfs, xa_air_opt_ll_arg_facts(A, Valtbl, Blocks))))) of
                true -> xa_air_opt_ll_args_ok_p(al_cdr(Cargs), al_cdr(Cparams), Valtbl, Blocks);
                false -> nil
            end
        end
    end.

% local
% -spec xa_air_opt_ll_rets_cover_p(list(), integer(), integer(), any(), any()) -> any().
xa_air_opt_ll_rets_cover_p(Cblocks, B, Nb, Cvaltbl, NeedFacts) ->
    case ((NeedFacts =:= nil orelse NeedFacts =:= []) orelse (B >= Nb)) of
        true -> true;
        false -> Tm = xa_air_blk_term(al_at(Cblocks, B)),
        case ((not (Tm =:= nil orelse Tm =:= [])) andalso
            (xa_air_opt_licm_opstr(xa_air_term_op(Tm)) =:= "ret")) of
            true ->
                case al_truthy(xa_air_opt_ll_facts_cover_p(
                    NeedFacts,
                    xa_air_opt_ll_arg_facts(al_car(xa_air_term_args(Tm)), Cvaltbl, Cblocks)
                )) of
                    true -> xa_air_opt_ll_rets_cover_p(Cblocks, al_wrap((B + 1)), Nb, Cvaltbl, NeedFacts);
                    false -> nil
                end;
            false -> xa_air_opt_ll_rets_cover_p(Cblocks, al_wrap((B + 1)), Nb, Cvaltbl, NeedFacts)
        end
    end.

%% Picks a fresh `ll<k>#` prefix unused by any block name in `blkidx` or SSA name in `valtbl`.
% local
% -spec xa_air_opt_ll_find_free(integer(), any()) -> any().
xa_air_opt_ll_find_free(K, UsedM) ->
    Pfx = ("ll" ++ al_str(K) ++ "#"),
    case maps:is_key(Pfx, UsedM) of
        true -> xa_air_opt_ll_find_free(al_wrap((K + 1)), UsedM);
        false -> Pfx
    end.

% -spec xa_air_opt_ll_pick_pfx(integer(), any(), any()) -> any().
xa_air_opt_ll_pick_pfx(K, Blkidx, Valtbl) ->
    xa_air_opt_ll_find_free(K, xa_air_r5_ll_used_pfx(Valtbl, xa_air_r5_ll_used_pfx(Blkidx, #{}))).

%% Builds `(vren . bren)` renaming maps for cloning every block, block param, and instruction dst of `cblocks`.
% -spec xa_air_opt_ll_ren_maps(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_ll_ren_maps(Cblocks, B, Nb, Pfx, Vren, Bren) ->
    case (B >= Nb) of
        true -> al_cons(Vren, Bren);
        false ->
            Blk = al_at(Cblocks, B),
            V1 = xa_air_opt_ll_ren_ps(xa_air_blk_params(Blk), Pfx, Vren),
            V2 = xa_air_opt_ll_ren_is(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), Pfx, V1),
            xa_air_opt_ll_ren_maps(
                Cblocks,
                al_wrap((B + 1)),
                Nb,
                Pfx,
                V2,
                al_put(Bren, xa_air_blk_name(Blk), (Pfx ++ xa_air_blk_name(Blk)))
            )
    end.

% local
xa_air_opt_ll_ren_ps(Ps, Pfx, Vren) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Vren;
        false ->
            Nm = al_car(al_car(Ps)),
            xa_air_opt_ll_ren_ps(al_cdr(Ps), Pfx, al_put(Vren, Nm, [var, (Pfx ++ Nm)]))
    end.

% local
% -spec xa_air_opt_ll_ren_is(list(), integer(), integer(), any(), any()) -> any().
xa_air_opt_ll_ren_is(Insts, I, N, Pfx, Vren) ->
    case (I >= N) of
        true -> Vren;
        false ->
            xa_air_opt_ll_ren_is(
                Insts,
                al_wrap((I + 1)),
                N,
                Pfx,
                xa_air_opt_ll_ren_ps(xa_air_inst_dsts(al_at(Insts, I)), Pfx, Vren)
            )
    end.

%% Materializes any non-var `val` argument in `cargs` as an `h.const` temp; returns `(arg-ops . const-insts)`.
% -spec xa_air_opt_ll_prep_args(any(), any(), any(), integer(), any(), any(), any()) -> any().
xa_air_opt_ll_prep_args(Cargs, Cparams, Pfx, J, Src, OpsAcc, InsAcc) ->
    case (Cargs =:= nil orelse Cargs =:= []) of
        true -> al_cons(lists:reverse(OpsAcc), lists:reverse(InsAcc));
        false ->
            A = al_car(Cargs),
            Pty = al_str(xa_air_v_param_type(al_car(Cparams))),
            case ((not al_truthy(xa_air_opt_licm_var_p(A))) andalso (Pty =:= "val")) of
                true ->
                    Tn = (Pfx ++ "a" ++ al_str(J)),
                    Pf = xa_air_opt_h_def_proven_fact("h.const", [A]),
                    Ci = xa_air_mk_inst(
                        [[Tn, "val"]],
                        "h.const",
                        [A],
                        case (Pf =:= nil orelse Pf =:= []) of
                            true -> nil;
                            false -> [Pf]
                        end,
                        Src,
                        nil
                    ),
                    xa_air_opt_ll_prep_args(
                        al_cdr(Cargs),
                        al_cdr(Cparams),
                        Pfx,
                        al_wrap((J + 1)),
                        Src,
                        al_cons([var, Tn], OpsAcc),
                        al_cons(Ci, InsAcc)
                    );
                false ->
                    xa_air_opt_ll_prep_args(
                        al_cdr(Cargs),
                        al_cdr(Cparams),
                        Pfx,
                        al_wrap((J + 1)),
                        Src,
                        al_cons(A, OpsAcc),
                        InsAcc
                    )
            end
    end.

%% Clones callee blocks `b..nb-1`, rewriting `ret r0` to `jump (post-name r0)` when `post-name` is non-empty.
% local
% -spec xa_air_opt_ll_clone_blks(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_ll_clone_blks(Cblocks, B, Nb, Vren, Bren, PostName, CallSrc, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Cblocks, B),
            Tm = xa_air_blk_term(Blk),
            Top = xa_air_opt_licm_opstr(xa_air_term_op(Tm)),
            Tsrc = begin
                S = xa_air_term_src(Tm),
                case (S =:= nil orelse S =:= []) of
                    true -> CallSrc;
                    false -> S
                end
            end,
            Ntm = case ((Top =:= "ret") andalso (al_len(PostName) > 0)) of
                true ->
                    Rv = xa_air_opt_bw_ren_op(al_car(xa_air_term_args(Tm)), Vren, Bren),
                    xa_air_mk_term("jump", [['blk-ref', PostName, [Rv]]], Tsrc, nil);
                false -> xa_air_opt_bw_ren_term(Tm, Vren, Bren, "", nil)
            end,
            Nblk = xa_air_mk_blk(
                -1,
                maps:get(xa_air_blk_name(Blk), Bren, nil),
                xa_air_opt_bw_ren_defs(xa_air_blk_params(Blk), Vren, nil),
                xa_air_opt_bw_ren_insts(xa_air_blk_insts(Blk), 0, Vren, Bren, nil),
                Ntm,
                xa_air_blk_attrs(Blk)
            ),
            xa_air_opt_ll_clone_blks(
                Cblocks,
                al_wrap((B + 1)),
                Nb,
                Vren,
                Bren,
                PostName,
                CallSrc,
                al_cons(Nblk, Acc)
            )
    end.

%% Copies instructions `insts[i..end)` into a fresh vector.
% local
% -spec xa_air_opt_ll_vec_slice(list(), integer(), integer(), any()) -> any().
xa_air_opt_ll_vec_slice(Insts, I, End, Acc) ->
    case (I >= End) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> xa_air_opt_ll_vec_slice(Insts, al_wrap((I + 1)), End, al_cons(al_at(Insts, I), Acc))
    end.

%% Updates `fn`'s effect mask to cover inlined cyclic callee `cfn` (including cycle `div` bit 64 unless `fn` is `total`).
xa_air_opt_ll_merge_eff(Fn, Cfn) ->
    Fe = begin
        E = xa_air_fn_effects(Fn),
        case is_number(E) of
            true -> E;
            false -> 0
        end
    end,
    Ce = begin
        E_1 = xa_air_fn_effects(Cfn),
        case is_number(E_1) of
            true -> E_1;
            false -> 0
        end
    end,
    Dv = case al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "total")) of
        true -> 0;
        false -> 64
    end,
    Ne = (Fe bor (Ce bor Dv)),
    case (Ne =:= Fe) of
        true -> Fn;
        false ->
            xa_air_mk_fn(
                xa_air_fn_name(Fn),
                xa_air_fn_params(Fn),
                xa_air_fn_rets(Fn),
                Ne,
                xa_air_fn_caps(Fn),
                xa_air_fn_blocks(Fn),
                xa_air_fn_valtbl(Fn),
                xa_air_fn_valord(Fn),
                xa_air_fn_blkidx(Fn),
                xa_air_fn_attrs(Fn)
            )
    end.

%% Enforce effect-mask subsumption when inlining a callee with write/alloc/move/hp bits (bits 2|4|8|16 = 30):
%% every effect bit of `cfn` must already be present in the caller's effect mask `ceff` (which also runs `ll-merge-eff`).
% local
% -spec xa_air_opt_ll_eff_ok_p(any(), integer()) -> any().
xa_air_opt_ll_eff_ok_p(Cfn, Ceff) ->
    E = begin
        V = xa_air_fn_effects(Cfn),
        case is_number(V) of
            true -> V;
            false -> 0
        end
    end,
    (((E band 30) =:= 0) orelse ((E band Ceff) =:= E)).

%% Finds the first eligible leaf-loop call or tailcall in block `b`'s instructions/terminator.
%% Returns `('call b idx callee-fn ninsts)` or `('tc b -1 callee-fn ninsts)` or nil.
% local
% -spec xa_air_opt_ll_find_in_blk(integer(), any(), any(), integer(), list(), any(), any(), integer(), integer(), integer()) -> any().
xa_air_opt_ll_find_in_blk(B, CallerNm, CallerRets, Ceff, Blocks, Valtbl, Cands, Budget, Nb, MaxNb) ->
    Blk = al_at(Blocks, B),
    Insts = xa_air_blk_insts(Blk),
    Hit = xa_air_opt_ll_find_inst(
        Insts,
        0,
        al_len(Insts),
        B,
        CallerNm,
        Ceff,
        Blocks,
        Valtbl,
        Cands,
        Budget,
        Nb,
        MaxNb
    ),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> Hit;
        false ->
            Tm = xa_air_blk_term(Blk),
            case ((Tm =:= nil orelse Tm =:= []) orelse (not al_null(xa_air_term_attrs(Tm)))) of
                true -> nil;
                false ->
                    Top = xa_air_opt_licm_opstr(xa_air_term_op(Tm)),
                    Tas = xa_air_term_args(Tm),
                    case (((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) andalso
                        (is_list(Tas) andalso Tas =/= []) andalso
                        (xa_air_v_op_tag(al_car(Tas)) =:= 'imm-sym')) of
                        true ->
                            Cnm = al_str(xa_air_v_op_arg1(al_car(Tas))),
                            Cent = case (Cnm =:= CallerNm) of
                                true -> nil;
                                false -> maps:get(Cnm, Cands, nil)
                            end,
                            case ((not (Cent =:= nil orelse Cent =:= [])) andalso
                                (al_cdr(Cent) =< Budget) andalso
                                al_truthy(xa_air_opt_ll_eff_ok_p(al_car(Cent), Ceff)) andalso
                                (al_wrap((Nb + al_len(xa_air_fn_blocks(al_car(Cent))))) =< MaxNb) andalso
                                (CallerRets =:= xa_air_fn_rets(al_car(Cent))) andalso
                                al_truthy(xa_air_opt_ll_args_ok_p(al_cdr(Tas), xa_air_fn_params(al_car(Cent)), Valtbl, Blocks))) of
                                true -> [tc, B, -1, al_car(Cent), al_cdr(Cent)];
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Scans `insts[i..n)` of block `b` for an eligible leaf-loop `call`/`call.u`.
% local
% -spec xa_air_opt_ll_find_inst(list(), integer(), integer(), integer(), any(), integer(), list(), any(), any(), integer(), integer(), integer()) -> any().
xa_air_opt_ll_find_inst(Insts, I, N, B, CallerNm, Ceff, Blocks, Valtbl, Cands, Budget, Nb, MaxNb) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            case (((Op =:= "call") orelse (Op =:= "call.u")) andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (is_list(As) andalso As =/= []) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                al_null(xa_air_v_get_attr(xa_air_inst_attrs(Ins), "abi")) andalso
                al_truthy(xa_air_ipa_call_ok_p(Ins, Valtbl))) of
                true ->
                    Cnm = al_str(xa_air_v_op_arg1(al_car(As))),
                    Cent = case (Cnm =:= CallerNm) of
                        true -> nil;
                        false -> maps:get(Cnm, Cands, nil)
                    end,
                    Cfn = case (Cent =:= nil orelse Cent =:= []) of
                        true -> nil;
                        false -> al_car(Cent)
                    end,
                    Cblks = case (Cfn =:= nil orelse Cfn =:= []) of
                        true -> nil;
                        false -> xa_air_fn_blocks(Cfn)
                    end,
                    case ((not (Cfn =:= nil orelse Cfn =:= [])) andalso
                        (al_cdr(Cent) =< Budget) andalso
                        al_truthy(xa_air_opt_ll_eff_ok_p(Cfn, Ceff)) andalso
                        (al_wrap((Nb + al_wrap((al_len(Cblks) + 1)))) =< MaxNb) andalso
                        al_truthy(xa_air_opt_h_inline_dsts_match_p(Ds, xa_air_fn_rets(Cfn))) andalso
                        al_truthy(xa_air_opt_ll_params_ok_p([[xa_air_v_dst_name(al_car(Ds)), xa_air_v_dst_type(al_car(Ds)), xa_air_inst_facts(Ins)]])) andalso
                        al_truthy(xa_air_opt_ll_args_ok_p(al_cdr(As), xa_air_fn_params(Cfn), Valtbl, Blocks)) andalso
                        al_truthy(xa_air_r19ll_rets_cover_p(Cfn, Cblks, al_cdr(As), Valtbl, Blocks, xa_air_inst_facts(Ins)))) of
                        true -> [call, B, I, Cfn, al_cdr(Cent)];
                        false ->
                            xa_air_opt_ll_find_inst(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                B,
                                CallerNm,
                                Ceff,
                                Blocks,
                                Valtbl,
                                Cands,
                                Budget,
                                Nb,
                                MaxNb
                            )
                    end;
                false ->
                    xa_air_opt_ll_find_inst(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        B,
                        CallerNm,
                        Ceff,
                        Blocks,
                        Valtbl,
                        Cands,
                        Budget,
                        Nb,
                        MaxNb
                    )
            end
    end.

%% Finds the first eligible leaf-loop call site across blocks `b..nb-1` with explicit max-nb cap.
% -spec xa_air_opt_ll_find_site_ex(integer(), integer(), any(), any(), integer(), list(), any(), any(), integer(), integer(), any()) -> any().
xa_air_opt_ll_find_site_ex(B, Nb, CallerNm, CallerRets, Ceff, Blocks, Valtbl, Cands, Budget, MaxNb, HotOnlyP) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Hit = case (al_truthy(HotOnlyP) andalso
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, B)), "cold"))) of
                true -> nil;
                false -> xa_air_opt_ll_find_in_blk(B, CallerNm, CallerRets, Ceff, Blocks, Valtbl, Cands, Budget, Nb, MaxNb)
            end,
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> Hit;
                false ->
                    xa_air_opt_ll_find_site_ex(
                        al_wrap((B + 1)),
                        Nb,
                        CallerNm,
                        CallerRets,
                        Ceff,
                        Blocks,
                        Valtbl,
                        Cands,
                        Budget,
                        MaxNb,
                        HotOnlyP
                    )
            end
    end.

%% Inserts `extra` blocks right after block `b` (replacing `blocks[b]` with `new-b`), preserving hot block layout.
% -spec xa_air_opt_ll_splice_blks(list(), integer(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_ll_splice_blks(Blocks, I, Nb, B, NewB, Extra, Acc) ->
    case (I >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> case (I =:= B) of
            true -> xa_air_opt_ll_splice_blks(
                Blocks,
                al_wrap((I + 1)),
                Nb,
                B,
                NewB,
                Extra,
                xa_air_opt_bw_rev_onto(Extra, al_cons(NewB, Acc))
            );
            false -> xa_air_opt_ll_splice_blks(
                Blocks,
                al_wrap((I + 1)),
                Nb,
                B,
                NewB,
                Extra,
                al_cons(al_at(Blocks, I), Acc)
            )
        end
    end.

%% Applies one leaf-loop inline site `hit` to `fn` and returns the rebuilt function.
xa_air_opt_ll_apply_pub(Fn, Hit) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Blkidx = xa_air_fn_blkidx(Fn),
    Valtbl = xa_air_fn_valtbl(Fn),
    Kind = al_nth(0, Hit),
    B = al_nth(1, Hit),
    K = al_nth(2, Hit),
    Cfn = al_nth(3, Hit),
    Cblocks = xa_air_fn_blocks(Cfn),
    Cnb = al_len(Cblocks),
    Blk = al_at(Blocks, B),
    Insts = xa_air_blk_insts(Blk),
    Pfx = xa_air_opt_ll_pick_pfx(0, Blkidx, Valtbl),
    Rm = xa_air_opt_ll_ren_maps(Cblocks, 0, Cnb, Pfx, #{}, #{}),
    Vren = al_car(Rm),
    Bren = al_cdr(Rm),
    Centry = maps:get(xa_air_blk_name(al_at(Cblocks, 0)), Bren, nil),
    case (Kind =:= tc) of
        true ->
            Tm = xa_air_blk_term(Blk),
            Tsrc = xa_air_term_src(Tm),
            Pa = xa_air_opt_ll_prep_args(al_cdr(xa_air_term_args(Tm)), xa_air_fn_params(Cfn), Pfx, 0, Tsrc, nil, nil),
            Ninsts = case al_null(al_cdr(Pa)) of
                true -> Insts;
                false -> xa_air_opt_licm_vec_append(Insts, 0, al_len(Insts), al_cdr(Pa), nil)
            end,
            Ntm = xa_air_mk_term("jump", [['blk-ref', Centry, al_car(Pa)]], Tsrc, nil),
            Nblk = xa_air_mk_blk(-1, xa_air_blk_name(Blk), xa_air_blk_params(Blk), Ninsts, Ntm, xa_air_blk_attrs(Blk)),
            Cblks = xa_air_opt_ll_clone_blks(Cblocks, 0, Cnb, Vren, Bren, "", Tsrc, nil),
            xa_air_opt_ll_merge_eff(
                xa_air_opt_rebuild_fn(Fn, xa_air_opt_ll_splice_blks(Blocks, 0, Nb, B, Nblk, Cblks, nil)),
                Cfn
            );
        false ->
            Ins = al_at(Insts, K),
            Csrc = xa_air_inst_src(Ins),
            D0 = al_car(xa_air_inst_dsts(Ins)),
            Dfacts = xa_air_inst_facts(Ins),
            Pdef = case (Dfacts =:= nil orelse Dfacts =:= []) of
                true -> [xa_air_v_dst_name(D0), xa_air_v_dst_type(D0)];
                false -> [xa_air_v_dst_name(D0), xa_air_v_dst_type(D0), Dfacts]
            end,
            Pa_1 = xa_air_opt_ll_prep_args(
                al_cdr(xa_air_inst_args(Ins)),
                xa_air_fn_params(Cfn),
                Pfx,
                0,
                Csrc,
                nil,
                nil
            ),
            Pre0 = xa_air_opt_ll_vec_slice(Insts, 0, K, nil),
            Prei = case al_null(al_cdr(Pa_1)) of
                true -> Pre0;
                false -> xa_air_opt_licm_vec_append(Pre0, 0, al_len(Pre0), al_cdr(Pa_1), nil)
            end,
            PostNm = (Pfx ++ "post"),
            PreBlk = xa_air_mk_blk(
                -1,
                xa_air_blk_name(Blk),
                xa_air_blk_params(Blk),
                Prei,
                xa_air_mk_term("jump", [['blk-ref', Centry, al_car(Pa_1)]], Csrc, nil),
                xa_air_blk_attrs(Blk)
            ),
            PostBlk = xa_air_mk_blk(
                -1,
                PostNm,
                [Pdef],
                xa_air_opt_ll_vec_slice(Insts, al_wrap((K + 1)), al_len(Insts), nil),
                xa_air_blk_term(Blk),
                nil
            ),
            Cblks_1 = xa_air_opt_ll_clone_blks(Cblocks, 0, Cnb, Vren, Bren, PostNm, Csrc, nil),
            xa_air_opt_ll_merge_eff(
                xa_air_opt_rebuild_fn(
                    Fn,
                    xa_air_opt_ll_splice_blks(Blocks, 0, Nb, B, PreBlk, xa_append_fast(Cblks_1, [PostBlk]), nil)
                ),
                Cfn
            )
    end.

% -spec xa_air_opt_ll_fn_loop(any(), any(), integer(), integer()) -> any().
xa_air_opt_ll_fn_loop(Fn, Cands, Rem, Budget) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Ceff = begin
        V = xa_air_fn_effects(Fn),
        case is_number(V) of
            true -> V;
            false -> 0
        end
    end,
    case ((Rem =< 0) orelse (Budget =< 0) orelse (Nb > 190)) of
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
                220,
                nil
            ),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> Fn;
                false ->
                    xa_air_opt_ll_fn_loop(
                        xa_air_opt_ll_apply_pub(Fn, Hit),
                        Cands,
                        al_wrap((Rem - 1)),
                        al_wrap((Budget - al_nth(4, Hit)))
                    )
            end
    end.

xa_air_opt_ll_map_fns(Fns, Cands, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            Attrs = xa_air_fn_attrs(Fn),
            Blocks = xa_air_fn_blocks(Fn),
            Nfn = case (al_truthy(xa_air_opt_licm_tag_p(Attrs, "loop-opt")) andalso
                (not al_truthy(xa_air_ipa_top_init_p(Fn))) andalso
                (not al_truthy(xa_air_v_has_attr_p(Attrs, "wproof-body"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(Attrs, "pure"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(Attrs, "noalloc"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(Attrs, "total"))) andalso
                (not al_truthy(xa_air_opt_has_handler_p(Blocks, 0, al_len(Blocks))))) of
                true -> xa_air_opt_ll_fn_loop(Fn, Cands, 8, 140);
                false -> Fn
            end,
            xa_air_opt_ll_map_fns(al_cdr(Fns), Cands, al_cons(Nfn, Acc))
    end.

%% Count direct calls across live functions (including any closure/fn-ref `imm-sym` referenced function!).
% local
xa_air_opt_ll_cnt_live_fns(Fns, RefM, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            At = xa_air_fn_attrs(Fn),
            Live = case maps:is_key(Nm, RefM) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xa_air_v_has_attr_p(At, "entry") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xa_air_v_has_attr_p(At, "ffi-export") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    ((not al_truthy(xa_air_v_has_attr_p(At, "mod-local"))) andalso
                                        (not al_truthy(xa_air_v_has_attr_p(At, "closed-world"))))
                            end
                    end
            end,
            xa_air_opt_ll_cnt_live_fns(
                al_cdr(Fns),
                RefM,
                case al_truthy(Live) of
                    true ->
                        Blks = xa_air_fn_blocks(Fn),
                        xa_air_opt_ll_cnt_blks(Blks, 0, al_len(Blks), Acc);
                    false -> Acc
                end
            )
    end.

% local
xa_air_opt_ll_round(Fns, DataKinds) ->
    RefM = xa_air_r7m_ref_fns(Fns, #{}),
    Cnts = xa_air_opt_ll_cnt_live_fns(Fns, RefM, #{}),
    Cands = xa_air_opt_ll_build_cands(Fns, DataKinds, Cnts, #{}),
    case (al_len(Cands) =:= 0) of
        true -> Fns;
        false -> xa_air_opt_ll_map_fns(Fns, Cands, nil)
    end.

xa_air_opt_h_inline_leaf_loops_fns(Fns, DataKinds) ->
    F1 = xa_air_opt_ll_round(Fns, DataKinds),
    F2 = case (F1 =:= Fns) of
        true -> Fns;
        false -> xa_air_opt_ll_round(F1, DataKinds)
    end,
    xa_air_opt_h_fuse_mutual_tc_fns(F2, DataKinds).

%% Recognizes a plain scalar instruction whose only destination is the requested SSA name.
% local
xa_air_opt_l_guard_def_p(Ins, Name, Op, Ty) ->
    Ds = xa_air_inst_dsts(Ins),
    ((is_list(Ds) andalso Ds =/= []) andalso
        al_null(al_cdr(Ds)) andalso
        (xa_air_v_dst_name(al_car(Ds)) =:= Name) andalso
        (xa_air_v_dst_type(al_car(Ds)) =:= Ty) andalso
        (xa_air_inst_op(Ins) =:= Op) andalso
        al_null(xa_air_inst_facts(Ins)) andalso
        al_null(xa_air_inst_attrs(Ins))).

%% Hoist `word & 7 == 1` past `word == 7`, moving the original nil comparison only when its old terminator is the sole user.
% local
xa_air_opt_l_pair_first_rewrite(B, P, Pi, Pn, Pa, N, S, Si, St, Blocks, Blkidx, Valtbl, NilTest) ->
    Sn = al_len(Si),
    Ma = al_at(Si, al_wrap((Sn - 2))),
    Te = al_at(Si, al_wrap((Sn - 1))),
    Sa = xa_air_term_args(St),
    M = xa_air_opt_l_kgf_var_imm(xa_air_inst_args(Ma)),
    C = xa_air_opt_l_kgf_var_imm(xa_air_inst_args(Te)),
    Err = al_nth(2, Sa),
    ErrId = maps:get(xa_air_v_op_arg1(Err), Blkidx, nil),
    case ((is_list(M) andalso M =/= []) andalso
        (al_cdr(M) =:= 7) andalso
        (is_list(C) andalso C =/= []) andalso
        (al_cdr(C) =:= 1) andalso
        al_truthy(case (Sn =:= 2) of
            true -> (al_car(M) =:= al_car(N));
            false ->
                V = al_at(Si, 0),
                Pv = al_at(Pi, al_wrap((Pn - 2))),
                case al_truthy(xa_air_opt_l_guard_def_p(V, al_car(M), "l.val.bits", "i64")) of
                    true ->
                        case al_truthy(xa_air_opt_l_guard_def_p(Pv, al_car(N), "l.val.bits", "i64")) of
                            true ->
                                (xa_air_inst_args(V) =:= xa_air_inst_args(Pv));
                            false -> nil
                        end;
                    false -> nil
                end
        end) andalso
        (xa_air_v_val_type(al_car(N), Valtbl) =:= "i64") andalso
        al_truthy(xa_air_opt_l_guard_def_p(Ma, al_car(C), "l.and", "i64")) andalso
        (xa_air_v_op_tag(al_car(Sa)) =:= var) andalso
        al_truthy(xa_air_opt_l_guard_def_p(Te, xa_air_v_op_arg1(al_car(Sa)), "l.eq", "b1")) andalso
        (not (ErrId =:= nil orelse ErrId =:= [])) andalso
        (ErrId > 0) andalso
        (not (ErrId =:= B)) andalso
        (not (xa_air_v_op_arg1(al_nth(1, Sa)) =:= xa_air_v_op_arg1(Err))) andalso
        al_truthy(begin
            Eb = al_at(Blocks, ErrId),
            ((al_len(xa_air_blk_insts(Eb)) =:= 0) andalso
                (xa_air_term_op(xa_air_blk_term(Eb)) =:= "trap") andalso
                (xa_air_term_args(xa_air_blk_term(Eb)) =:= [['imm-sym', "pair"]]))
        end) andalso
        al_truthy(begin
            Name = xa_air_v_op_arg1(al_car(Pa)),
            (maps:get(Name, xa_air_opt_l_fd_count_want(Blocks, 0, al_len(Blocks), al_put(#{}, Name, true), #{}), nil) =:= 1)
        end)) of
        true ->
            Src = xa_air_term_src(St),
            Si1 = al_vec([NilTest]),
            Pi1 = xa_air_list_to_vec(lists:reverse(xa_air_opt_vec_to_rev_list(Si, 0, Sn, xa_air_opt_vec_to_rev_list(Pi, 0, al_wrap((Pn - 1)), nil)))),
            Pt1 = xa_air_mk_term("br", [al_car(Sa), al_nth(1, Sa), al_nth(2, Pa)], Src, nil),
            St1 = xa_air_mk_term("br", [al_car(Pa), al_nth(1, Pa), Err], Src, nil),
            P1 = xa_air_mk_blk(B, xa_air_blk_name(P), xa_air_blk_params(P), Pi1, Pt1, xa_air_blk_attrs(P)),
            S1 = xa_air_mk_blk(xa_air_blk_id(S), xa_air_blk_name(S), nil, Si1, St1, ["cold"]),
            [P1, xa_air_blk_id(S), S1];
        false -> nil
    end.

%% Checks whether loop-header block `b` matches a nil-first list loop and returns `(p1 sid s1)` or nil.
% local
xa_air_opt_l_pair_first_blk(B, Blocks, Blkidx, InCnt, Valtbl) ->
    P = al_at(Blocks, B),
    Pi = xa_air_blk_insts(P),
    Pn = al_len(Pi),
    Pt = xa_air_blk_term(P),
    case ((Pn >= 2) andalso
        (xa_air_term_op(Pt) =:= "br") andalso
        al_null(xa_air_term_attrs(Pt)) andalso
        al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(P), "loop-header"))) of
        true ->
            Pa = xa_air_term_args(Pt),
            NilTest = al_at(Pi, al_wrap((Pn - 1))),
            N = case ((xa_air_v_op_tag(al_car(Pa)) =:= var) andalso
                al_truthy(xa_air_opt_l_guard_def_p(NilTest, xa_air_v_op_arg1(al_car(Pa)), "l.eq", "b1"))) of
                true -> xa_air_opt_l_kgf_var_imm(xa_air_inst_args(NilTest));
                false -> nil
            end,
            Second = al_nth(2, Pa),
            Sid = case ((is_list(N) andalso N =/= []) andalso
                (al_cdr(N) =:= 7) andalso
                al_null(xa_air_v_op_arg2(Second)) andalso
                (not (xa_air_v_op_arg1(al_nth(1, Pa)) =:= xa_air_v_op_arg1(Second)))) of
                true -> maps:get(xa_air_v_op_arg1(Second), Blkidx, nil);
                false -> nil
            end,
            case ((not (Sid =:= nil orelse Sid =:= [])) andalso
                (Sid > 0) andalso
                (not (Sid =:= B)) andalso
                (maps:get(Sid, InCnt, nil) =:= 1)) of
                true ->
                    S = al_at(Blocks, Sid),
                    Si = xa_air_blk_insts(S),
                    St = xa_air_blk_term(S),
                    case (((al_len(Si) =:= 2) orelse (al_len(Si) =:= 3)) andalso
                        al_null(xa_air_blk_params(S)) andalso
                        al_null(xa_air_blk_attrs(S)) andalso
                        (xa_air_term_op(St) =:= "br") andalso
                        al_null(xa_air_term_attrs(St))) of
                        true -> xa_air_opt_l_pair_first_rewrite(B, P, Pi, Pn, Pa, N, S, Si, St, Blocks, Blkidx, Valtbl, NilTest);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Loops over all blocks `b..nb-1` collecting disjoint pair-first loop-header rewrites into `acc`.
% local
xa_air_opt_l_pair_first_loop(B, Nb, Blocks, Blkidx, InCnt, Valtbl, Acc) ->
    case (B >= Nb) of
        true ->
            case (al_len(Acc) =:= 0) of
                true -> nil;
                false -> Acc
            end;
        false ->
            R = case maps:is_key(B, Acc) of
                true -> nil;
                false -> xa_air_opt_l_pair_first_blk(B, Blocks, Blkidx, InCnt, Valtbl)
            end,
            xa_air_opt_l_pair_first_loop(
                al_wrap((B + 1)),
                Nb,
                Blocks,
                Blkidx,
                InCnt,
                Valtbl,
                case ((not (R =:= nil orelse R =:= [])) andalso (not maps:is_key(al_nth(1, R), Acc))) of
                    true -> al_put(al_put(Acc, B, al_nth(0, R)), al_nth(1, R), al_nth(2, R));
                    false -> Acc
                end
            )
    end.

%% Public entry flipping every eligible nil-first list loop header in `blocks` to pair-first.
xa_air_opt_l_pair_first(Blocks, Blkidx, InCnt, Valtbl) ->
    xa_air_opt_l_pair_first_loop(0, al_len(Blocks), Blocks, Blkidx, InCnt, Valtbl, #{}).

%% Builds `var-name -> (blk-id . inst)` for every single-result instruction across blocks `b..nb-1`.
% local
% -spec xa_air_opt_sb_defs_is(list(), integer(), integer(), integer(), any()) -> any().
xa_air_opt_sb_defs_is(Insts, I, N, B, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            xa_air_opt_sb_defs_is(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                    true -> al_put(Acc, xa_air_v_dst_name(al_car(Ds)), al_cons(B, Ins));
                    false -> Acc
                end
            )
    end.

%% Walks blocks `b..nb-1` collecting single-result instruction definitions.
% local
% -spec xa_air_opt_sb_defs_bs(list(), integer(), integer(), any()) -> any().
xa_air_opt_sb_defs_bs(Blocks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_opt_sb_defs_bs(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_opt_sb_defs_is(Insts, 0, al_len(Insts), B, Acc)
            )
    end.

%% True when `ln` is `(l.load (type i64) (var s-nm) (i 6))`.
% local
xa_air_opt_sb_str_len_p(Ln, SNm, DefM) ->
    E = maps:get(Ln, DefM, nil),
    case (E =:= nil orelse E =:= []) of
        true -> nil;
        false ->
            Ins = al_cdr(E),
            As = xa_air_inst_args(Ins),
            case (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.load") of
                true ->
                    case (xa_list_len(As) =:= 3) of
                        true ->
                            case al_pairp(al_nth(0, As)) of
                                true ->
                                    case (al_car(al_nth(0, As)) =:= 'imm-type') of
                                        true ->
                                            case (al_str(al_nth(1, al_nth(0, As))) =:= "i64") of
                                                true ->
                                                    case al_truthy(xa_air_opt_licm_var_p(al_nth(1, As))) of
                                                        true ->
                                                            ((al_nth(1, al_nth(1, As)) =:= SNm) andalso (xa_air_opt_loop_imm(al_nth(2, As)) =:= 6));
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

%% True when `cn` is `(l.ult (var idx-nm) (var len-nm))` against `s-nm`'s length.
% local
xa_air_opt_sb_ult_len_p(Cn, IdxNm, SNm, DefM) ->
    E = maps:get(Cn, DefM, nil),
    case (E =:= nil orelse E =:= []) of
        true -> nil;
        false ->
            Ins = al_cdr(E),
            As = xa_air_inst_args(Ins),
            case (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.ult") of
                true ->
                    case (xa_list_len(As) =:= 2) of
                        true ->
                            case al_truthy(xa_air_opt_licm_var_p(al_nth(0, As))) of
                                true ->
                                    case (al_nth(1, al_nth(0, As)) =:= IdxNm) of
                                        true ->
                                            case al_truthy(xa_air_opt_licm_var_p(al_nth(1, As))) of
                                                true ->
                                                    xa_air_opt_sb_str_len_p(al_nth(1, al_nth(1, As)), SNm, DefM);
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

%% True when `cn` is `(l.eq (l.and (var bits-nm) (i 7)) (i 0))`.
% local
xa_air_opt_sb_fix_chk_p(Cn, BitsNm, DefM) ->
    E = maps:get(Cn, DefM, nil),
    case (E =:= nil orelse E =:= []) of
        true -> nil;
        false ->
            Ins = al_cdr(E),
            As = xa_air_inst_args(Ins),
            case (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.eq") of
                true ->
                    case (xa_list_len(As) =:= 2) of
                        true ->
                            case al_truthy(xa_air_opt_licm_var_p(al_nth(0, As))) of
                                true ->
                                    case (xa_air_opt_loop_imm(al_nth(1, As)) =:= 0) of
                                        true ->
                                            begin
                                                Me = maps:get(al_nth(1, al_nth(0, As)), DefM, nil),
                                                case (not (Me =:= nil orelse Me =:= [])) of
                                                    true ->
                                                        case (xa_air_opt_licm_opstr(xa_air_inst_op(al_cdr(Me))) =:= "l.and") of
                                                            true ->
                                                                begin
                                                                    Mas = xa_air_inst_args(al_cdr(Me)),
                                                                    case (xa_list_len(Mas) =:= 2) of
                                                                        true ->
                                                                            case al_truthy(xa_air_opt_licm_var_p(al_nth(0, Mas))) of
                                                                                true ->
                                                                                    ((al_nth(1, al_nth(0, Mas)) =:= BitsNm) andalso (xa_air_opt_loop_imm(al_nth(1, Mas)) =:= 7));
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end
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
    end.

%% True when `b` is strictly dominated by the true arm of a `br` satisfying `kind` (`'ult` or `'fix`).
% local
% -spec xa_air_opt_sb_dom_true_p(integer(), list(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_sb_dom_true_p(B, Blocks, Blkidx, PredsM, Idom, DefM, Kind, A, BArg, Steps) ->
    P = maps:get(B, Idom, nil),
    case ((P =:= nil orelse P =:= []) orelse (P =:= B) orelse (Steps =< 0)) of
        true -> nil;
        false ->
            Tm = xa_air_blk_term(al_at(Blocks, P)),
            Hit = case (not (Tm =:= nil orelse Tm =:= [])) of
                true ->
                    case (xa_air_opt_licm_opstr(xa_air_term_op(Tm)) =:= "br") of
                        true ->
                            case (maps:get(B, PredsM, nil) =:= [P]) of
                                true ->
                                    begin
                                        Tas = xa_air_term_args(Tm),
                                        C = al_nth(0, Tas),
                                        Tr = al_nth(1, Tas),
                                        Fr = al_nth(2, Tas),
                                        case al_truthy(xa_air_opt_licm_var_p(C)) of
                                            true ->
                                                case al_truthy(xa_air_opt_loop_ref_p(Tr)) of
                                                    true ->
                                                        case al_truthy(xa_air_opt_loop_ref_p(Fr)) of
                                                            true ->
                                                                case (maps:get(al_nth(1, Tr), Blkidx, nil) =:= B) of
                                                                    true ->
                                                                        case (not (maps:get(al_nth(1, Fr), Blkidx, nil) =:= B)) of
                                                                            true ->
                                                                                case (Kind =:= ult) of
                                                                                    true -> xa_air_opt_sb_ult_len_p(al_nth(1, C), A, BArg, DefM);
                                                                                    false -> xa_air_opt_sb_fix_chk_p(al_nth(1, C), A, DefM)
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
            end,
            case al_truthy(Hit) of
                true -> true;
                false -> xa_air_opt_sb_dom_true_p(P, Blocks, Blkidx, PredsM, Idom, DefM, Kind, A, BArg, al_wrap((Steps - 1)))
            end
    end.

%% True when `vn` is proven a fixnum at block `b`.
% local
% -spec xa_air_opt_sb_proven_fix_p(any(), any(), integer(), list(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_sb_proven_fix_p(Vn, BitsNm, B, Blocks, Blkidx, PredsM, Idom, DefM, Valtbl) ->
    case xa_air_v_has_fact_p(xa_air_opt_licm_facts_of(Vn, Valtbl), "fix") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_opt_sb_dom_true_p(B, Blocks, Blkidx, PredsM, Idom, DefM, fix, BitsNm, nil, 8)
    end.

%% Returns `(arg-bits-var)` when `arg-nm` matches untagged `idx-nm` at block `b` (delta 0 or 1..8), else nil.
% local
% -spec xa_air_opt_sb_match_idx(any(), any(), integer(), list(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_sb_match_idx(ArgNm, IdxNm, B, Blocks, Blkidx, PredsM, Idom, DefM, Valtbl) ->
    Ie = maps:get(IdxNm, DefM, nil),
    case (Ie =:= nil orelse Ie =:= []) of
        true -> nil;
        false ->
            Iins = al_cdr(Ie),
            Iop = xa_air_opt_licm_opstr(xa_air_inst_op(Iins)),
            Ias = xa_air_inst_args(Iins),
            case ((Iop =:= "l.sar") andalso
                (xa_list_len(Ias) =:= 2) andalso
                al_truthy(xa_air_opt_licm_var_p(al_nth(0, Ias))) andalso
                (xa_air_opt_loop_imm(al_nth(1, Ias)) =:= 3)) of
                true -> Bnm = al_nth(1, al_nth(0, Ias)),
                Be = maps:get(Bnm, DefM, nil),
                case ((not (Be =:= nil orelse Be =:= [])) andalso
                    (xa_air_opt_licm_opstr(xa_air_inst_op(al_cdr(Be))) =:= "l.val.bits") andalso
                    al_truthy(begin
                        Bas = xa_air_inst_args(al_cdr(Be)),
                        case (xa_list_len(Bas) =:= 1) of
                            true ->
                                case al_truthy(xa_air_opt_licm_var_p(al_car(Bas))) of
                                    true ->
                                        case (al_nth(1, al_car(Bas)) =:= ArgNm) of
                                            true ->
                                                xa_air_opt_sb_proven_fix_p(ArgNm, Bnm, B, Blocks, Blkidx, PredsM, Idom, DefM, Valtbl);
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end
                    end)) of
                    true -> Bnm;
                    false -> nil
                end;
                false -> case ((Iop =:= "l.add") andalso
                    (xa_list_len(Ias) =:= 2) andalso
                    al_truthy(xa_air_opt_licm_var_p(al_nth(0, Ias))) andalso
                    al_truthy(begin
                        D = xa_air_opt_loop_imm(al_nth(1, Ias)),
                        (is_number(D) andalso (D >= 1) andalso (D =< 8))
                    end)) of
                    true -> D_1 = xa_air_opt_loop_imm(al_nth(1, Ias)),
                    S0e = maps:get(al_nth(1, al_nth(0, Ias)), DefM, nil),
                    Ae = maps:get(ArgNm, DefM, nil),
                    case ((S0e =:= nil orelse S0e =:= []) orelse
                        (Ae =:= nil orelse Ae =:= []) orelse
                        (not (xa_air_opt_licm_opstr(xa_air_inst_op(al_cdr(S0e))) =:= "l.sar")) orelse
                        (not (xa_air_opt_licm_opstr(xa_air_inst_op(al_cdr(Ae))) =:= "l.fix.word"))) of
                        true -> nil;
                        false ->
                            S0as = xa_air_inst_args(al_cdr(S0e)),
                            Aas = xa_air_inst_args(al_cdr(Ae)),
                            Sumnm = case ((xa_list_len(Aas) =:= 1) andalso al_truthy(xa_air_opt_licm_var_p(al_car(Aas)))) of
                                true -> al_nth(1, al_car(Aas));
                                false -> nil
                            end,
                            Sume = case (Sumnm =:= nil orelse Sumnm =:= []) of
                                true -> nil;
                                false -> maps:get(Sumnm, DefM, nil)
                            end,
                            case ((Sume =:= nil orelse Sume =:= []) orelse
                                (not (xa_list_len(S0as) =:= 2)) orelse
                                (not (xa_air_opt_loop_imm(al_nth(1, S0as)) =:= 3)) orelse
                                (not al_truthy(xa_air_opt_licm_var_p(al_nth(0, S0as)))) orelse
                                (not (xa_air_opt_licm_opstr(xa_air_inst_op(al_cdr(Sume))) =:= "l.add"))) of
                                true -> nil;
                                false ->
                                    Bnm_1 = al_nth(1, al_nth(0, S0as)),
                                    Sumas = xa_air_inst_args(al_cdr(Sume)),
                                    Be_1 = maps:get(Bnm_1, DefM, nil),
                                    case ((xa_list_len(Sumas) =:= 2) andalso
                                        al_truthy(xa_air_opt_licm_var_p(al_nth(0, Sumas))) andalso
                                        (al_nth(1, al_nth(0, Sumas)) =:= Bnm_1) andalso
                                        (xa_air_opt_loop_imm(al_nth(1, Sumas)) =:= al_wrap((D_1 * 8))) andalso
                                        (not (Be_1 =:= nil orelse Be_1 =:= [])) andalso
                                        (xa_air_opt_licm_opstr(xa_air_inst_op(al_cdr(Be_1))) =:= "l.val.bits") andalso
                                        al_truthy(begin
                                            Bas_1 = xa_air_inst_args(al_cdr(Be_1)),
                                            case (xa_list_len(Bas_1) =:= 1) of
                                                true ->
                                                    case al_truthy(xa_air_opt_licm_var_p(al_car(Bas_1))) of
                                                        true ->
                                                            xa_air_opt_sb_proven_fix_p(
                                                                al_nth(1, al_car(Bas_1)),
                                                                Bnm_1,
                                                                B,
                                                                Blocks,
                                                                Blkidx,
                                                                PredsM,
                                                                Idom,
                                                                DefM,
                                                                Valtbl
                                                            );
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end
                                        end)) of
                                        true -> Sumnm;
                                        false -> nil
                                    end
                            end
                    end;
                    false -> nil
                end
            end
    end.

%% Scans block `cur` for `(l.zext i64 (l.loadx i8 s-nm idx 1 14))` matching `arg-nm` at pred `p`; returns `(b-var . bits-var)`.
% local
% -spec xa_air_opt_sb_scan_pre(list(), integer(), integer(), any(), any(), integer(), list(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_sb_scan_pre(Insts, I, N, SNm, ArgNm, P, Blocks, Blkidx, PredsM, Idom, DefM, Valtbl) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            case ((Op =:= "l.zext") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_list_len(As) =:= 2) andalso
                al_pairp(al_nth(0, As)) andalso
                (al_str(al_nth(1, al_nth(0, As))) =:= "i64") andalso
                al_truthy(xa_air_opt_licm_var_p(al_nth(1, As)))) of
                true ->
                    Le = maps:get(al_nth(1, al_nth(1, As)), DefM, nil),
                    case ((not (Le =:= nil orelse Le =:= [])) andalso
                        (xa_air_opt_licm_opstr(xa_air_inst_op(al_cdr(Le))) =:= "l.loadx")) of
                        true ->
                            Las = xa_air_inst_args(al_cdr(Le)),
                            IdxNm = case ((xa_list_len(Las) =:= 5) andalso
                                al_pairp(al_nth(0, Las)) andalso
                                (al_str(al_nth(1, al_nth(0, Las))) =:= "i8") andalso
                                al_truthy(xa_air_opt_licm_var_p(al_nth(1, Las))) andalso
                                (al_nth(1, al_nth(1, Las)) =:= SNm) andalso
                                al_truthy(xa_air_opt_licm_var_p(al_nth(2, Las))) andalso
                                (xa_air_opt_loop_imm(al_nth(3, Las)) =:= 1) andalso
                                (xa_air_opt_loop_imm(al_nth(4, Las)) =:= 14)) of
                                true -> al_nth(1, al_nth(2, Las));
                                false -> nil
                            end,
                            Bv = case ((not (IdxNm =:= nil orelse IdxNm =:= [])) andalso
                                al_truthy(xa_air_opt_sb_dom_true_p(P, Blocks, Blkidx, PredsM, Idom, DefM, ult, IdxNm, SNm, 6))) of
                                true -> xa_air_opt_sb_match_idx(ArgNm, IdxNm, P, Blocks, Blkidx, PredsM, Idom, DefM, Valtbl);
                                false -> nil
                            end,
                            case (not (Bv =:= nil orelse Bv =:= [])) of
                                true -> al_cons(xa_air_v_dst_name(al_car(Ds)), Bv);
                                false ->
                                    xa_air_opt_sb_scan_pre(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        SNm,
                                        ArgNm,
                                        P,
                                        Blocks,
                                        Blkidx,
                                        PredsM,
                                        Idom,
                                        DefM,
                                        Valtbl
                                    )
                            end;
                        false ->
                            xa_air_opt_sb_scan_pre(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                SNm,
                                ArgNm,
                                P,
                                Blocks,
                                Blkidx,
                                PredsM,
                                Idom,
                                DefM,
                                Valtbl
                            )
                    end;
                false ->
                    xa_air_opt_sb_scan_pre(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        SNm,
                        ArgNm,
                        P,
                        Blocks,
                        Blkidx,
                        PredsM,
                        Idom,
                        DefM,
                        Valtbl
                    )
            end
    end.

%% Walks up `cur`'s dominator chain (<= 6 steps) seeking `(b-var . bits-var)` for `(s-nm, arg-nm)`.
% local
% -spec xa_air_opt_sb_find_pre(integer(), integer(), any(), any(), list(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_sb_find_pre(Cur, P, SNm, ArgNm, Blocks, Blkidx, PredsM, Idom, DefM, Valtbl, Steps) ->
    Insts = xa_air_blk_insts(al_at(Blocks, Cur)),
    Hit = xa_air_opt_sb_scan_pre(
        Insts,
        0,
        al_len(Insts),
        SNm,
        ArgNm,
        P,
        Blocks,
        Blkidx,
        PredsM,
        Idom,
        DefM,
        Valtbl
    ),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> Hit;
        false ->
            Par = maps:get(Cur, Idom, nil),
            case ((Par =:= nil orelse Par =:= []) orelse (Par =:= Cur) orelse (Steps =< 0)) of
                true -> nil;
                false ->
                    xa_air_opt_sb_find_pre(
                        Par,
                        P,
                        SNm,
                        ArgNm,
                        Blocks,
                        Blkidx,
                        PredsM,
                        Idom,
                        DefM,
                        Valtbl,
                        al_wrap((Steps - 1))
                    )
            end
    end.

%% Resolves optional 1-param empty forwarding jump `b -> target` (such as `lb_5 ((r13 val)) (jump cdj_5 r13)`),
%% only when its parameter has a single use (the forwarding jump itself) so bypassing `b` preserves SSA dominance.
% local
% -spec xa_air_opt_sb_peel_fwd(integer(), list(), any()) -> any().
xa_air_opt_sb_peel_fwd(B, Blocks, Blkidx) ->
    Blk = al_at(Blocks, B),
    Ps = xa_air_blk_params(Blk),
    Tm = xa_air_blk_term(Blk),
    case ((B > 0) andalso
        (al_len(xa_air_blk_insts(Blk)) =:= 0) andalso
        al_null(xa_air_blk_attrs(Blk)) andalso
        (is_list(Ps) andalso Ps =/= []) andalso
        al_null(al_cdr(Ps)) andalso
        (not (Tm =:= nil orelse Tm =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Tm)) =:= "jump") andalso
        al_truthy(begin
            Ref = al_car(xa_air_term_args(Tm)),
            Eas = case al_truthy(xa_air_opt_loop_ref_p(Ref)) of
                true -> al_nth(2, Ref);
                false -> nil
            end,
            Pnm = xa_air_v_param_name(al_car(Ps)),
            case (is_list(Eas) andalso Eas =/= []) of
                true ->
                    case al_null(al_cdr(Eas)) of
                        true ->
                            case al_truthy(xa_air_opt_licm_var_p(al_car(Eas))) of
                                true ->
                                    ((al_nth(1, al_car(Eas)) =:= Pnm) andalso
                                        (maps:get(Pnm, xa_air_opt_l_fd_count_want(Blocks, 0, al_len(Blocks), al_put(#{}, Pnm, true), #{}), nil) =:= 1));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end)) of
        true ->
            Tid = maps:get(al_nth(1, al_car(xa_air_term_args(Tm))), Blkidx, nil),
            case (is_number(Tid) andalso (not (Tid =:= B))) of
                true -> Tid;
                false -> B
            end;
        false -> B
    end.

%% Matches `B_load` ending in `(l.loadx i8) -> (l.zext i64) -> [(l.shl 3) -> [l.fix.word]] -> (l.eq _ K|8*K) -> br`.
%% Returns `(b-load K t-ref f-ref bval-nm bz-nm bsh-nm)` or nil.
% local
% -spec xa_air_opt_sb_match_load(integer(), any(), any(), any(), list(), any()) -> any().
xa_air_opt_sb_match_load(BLoad, SNm, IdxV, TrArgs, Blocks, Blkidx) ->
    Lblk = al_at(Blocks, BLoad),
    Lps = xa_air_blk_params(Lblk),
    Linsts = xa_air_blk_insts(Lblk),
    Ni = al_len(Linsts),
    Tm = xa_air_blk_term(Lblk),
    IdxRef = case (Lps =:= nil orelse Lps =:= []) of
        true -> IdxV;
        false -> case ((is_list(Lps) andalso Lps =/= []) andalso
            al_null(al_cdr(Lps)) andalso
            (al_str(xa_air_v_param_type(al_car(Lps))) =:= "i64") andalso
            (is_list(TrArgs) andalso TrArgs =/= []) andalso
            al_null(al_cdr(TrArgs)) andalso
            al_truthy(xa_air_opt_licm_var_p(al_car(TrArgs))) andalso
            (al_nth(1, al_car(TrArgs)) =:= IdxV)) of
            true -> xa_air_v_param_name(al_car(Lps));
            false -> nil
        end
    end,
    case ((IdxRef =:= nil orelse IdxRef =:= []) orelse
        (Ni < 3) orelse
        (Ni > 5) orelse
        (Tm =:= nil orelse Tm =:= []) orelse
        (not (xa_air_opt_licm_opstr(xa_air_term_op(Tm)) =:= "br")) orelse
        al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Lblk), "handler")) orelse
        al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Lblk), "loop-header"))) of
        true -> nil;
        false ->
            I0 = al_at(Linsts, 0),
            I1 = al_at(Linsts, 1),
            ICmp = al_at(Linsts, al_wrap((Ni - 1))),
            D0 = xa_air_inst_dsts(I0),
            A0 = xa_air_inst_args(I0),
            D1 = xa_air_inst_dsts(I1),
            A1 = xa_air_inst_args(I1),
            B8 = case ((xa_air_opt_licm_opstr(xa_air_inst_op(I0)) =:= "l.loadx") andalso
                (is_list(D0) andalso D0 =/= []) andalso
                al_null(al_cdr(D0)) andalso
                (xa_list_len(A0) =:= 5) andalso
                al_pairp(al_nth(0, A0)) andalso
                (al_str(al_nth(1, al_nth(0, A0))) =:= "i8") andalso
                al_truthy(xa_air_opt_licm_var_p(al_nth(1, A0))) andalso
                (al_nth(1, al_nth(1, A0)) =:= SNm) andalso
                al_truthy(xa_air_opt_licm_var_p(al_nth(2, A0))) andalso
                (al_nth(1, al_nth(2, A0)) =:= IdxRef) andalso
                (xa_air_opt_loop_imm(al_nth(3, A0)) =:= 1) andalso
                (xa_air_opt_loop_imm(al_nth(4, A0)) =:= 14)) of
                true -> xa_air_v_dst_name(al_car(D0));
                false -> nil
            end,
            Bz = case ((not (B8 =:= nil orelse B8 =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_inst_op(I1)) =:= "l.zext") andalso
                (is_list(D1) andalso D1 =/= []) andalso
                al_null(al_cdr(D1)) andalso
                (xa_list_len(A1) =:= 2) andalso
                al_truthy(xa_air_opt_licm_var_p(al_nth(1, A1))) andalso
                (al_nth(1, al_nth(1, A1)) =:= B8)) of
                true -> xa_air_v_dst_name(al_car(D1));
                false -> nil
            end,
            Bsh = case ((not (Bz =:= nil orelse Bz =:= [])) andalso (Ni >= 4)) of
                true ->
                    I2 = al_at(Linsts, 2),
                    D2 = xa_air_inst_dsts(I2),
                    A2 = xa_air_inst_args(I2),
                    case ((xa_air_opt_licm_opstr(xa_air_inst_op(I2)) =:= "l.shl") andalso
                        (is_list(D2) andalso D2 =/= []) andalso
                        al_null(al_cdr(D2)) andalso
                        (xa_list_len(A2) =:= 2) andalso
                        al_truthy(xa_air_opt_licm_var_p(al_nth(0, A2))) andalso
                        (al_nth(1, al_nth(0, A2)) =:= Bz) andalso
                        (xa_air_opt_loop_imm(al_nth(1, A2)) =:= 3)) of
                        true -> xa_air_v_dst_name(al_car(D2));
                        false -> bad
                    end;
                false -> nil
            end,
            Bval = case ((not (Bsh =:= nil orelse Bsh =:= [])) andalso (not (Bsh =:= bad)) andalso (Ni =:= 5)) of
                true ->
                    I3 = al_at(Linsts, 3),
                    D3 = xa_air_inst_dsts(I3),
                    A3 = xa_air_inst_args(I3),
                    case ((xa_air_opt_licm_opstr(xa_air_inst_op(I3)) =:= "l.fix.word") andalso
                        (is_list(D3) andalso D3 =/= []) andalso
                        al_null(al_cdr(D3)) andalso
                        (xa_list_len(A3) =:= 1) andalso
                        al_truthy(xa_air_opt_licm_var_p(al_car(A3))) andalso
                        (al_nth(1, al_car(A3)) =:= Bsh)) of
                        true -> xa_air_v_dst_name(al_car(D3));
                        false -> bad
                    end;
                false -> nil
            end,
            Dc = xa_air_inst_dsts(ICmp),
            Ac = xa_air_inst_args(ICmp),
            Tas = xa_air_term_args(Tm),
            Cvar = case ((not (Bz =:= nil orelse Bz =:= [])) andalso
                (not (Bsh =:= bad)) andalso
                (not (Bval =:= bad)) andalso
                (xa_air_opt_licm_opstr(xa_air_inst_op(ICmp)) =:= "l.eq") andalso
                (is_list(Dc) andalso Dc =/= []) andalso
                al_null(al_cdr(Dc)) andalso
                (xa_list_len(Ac) =:= 2) andalso
                al_truthy(xa_air_opt_licm_var_p(al_nth(0, Ac))) andalso
                al_truthy(xa_air_opt_licm_var_p(al_nth(0, Tas))) andalso
                (al_nth(1, al_nth(0, Tas)) =:= xa_air_v_dst_name(al_car(Dc)))) of
                true -> al_nth(1, al_nth(0, Ac));
                false -> nil
            end,
            Kv = begin
                Imm = case (Cvar =:= nil orelse Cvar =:= []) of
                    true -> nil;
                    false -> xa_air_opt_loop_imm(al_nth(1, Ac))
                end,
                case ((not (Bsh =:= nil orelse Bsh =:= [])) andalso
                    (Cvar =:= Bsh) andalso
                    is_number(Imm) andalso
                    (Imm >= 0) andalso
                    (Imm =< 2040) andalso
                    (al_mod(Imm, 8) =:= 0)) of
                    true -> (Imm bsr 3);
                    false -> case ((Cvar =:= Bz) andalso is_number(Imm) andalso (Imm >= 0) andalso (Imm =< 255)) of
                        true -> Imm;
                        false -> nil
                    end
                end
            end,
            case (is_number(Kv) andalso
                al_truthy(xa_air_opt_loop_ref_p(al_nth(1, Tas))) andalso
                al_truthy(xa_air_opt_loop_ref_p(al_nth(2, Tas)))) of
                true -> [BLoad, Kv, al_nth(1, Tas), al_nth(2, Tas), Bval, Bz, Bsh];
                false -> nil
            end
    end.

%% Collects all blocks reachable from `wl` without entering `stop-b` into `vis`.
% local
% -spec xa_air_opt_sb_reach(any(), integer(), list(), any(), any()) -> any().
xa_air_opt_sb_reach(Wl, StopB, Blocks, Blkidx, Vis) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Vis;
        false -> case ((al_car(Wl) =:= StopB) orelse maps:is_key(al_car(Wl), Vis)) of
            true -> xa_air_opt_sb_reach(al_cdr(Wl), StopB, Blocks, Blkidx, Vis);
            false -> Ss = xa_air_opt_blk_succs(al_at(Blocks, al_car(Wl)), Blkidx),
            xa_air_opt_sb_reach(
                xa_append_fast(Ss, al_cdr(Wl)),
                StopB,
                Blocks,
                Blkidx,
                al_put(Vis, al_car(Wl), true)
            )
        end
    end.

%% True when no block in `bids` reads any SSA variable in `def-set`.
% local
% -spec xa_air_opt_sb_clean_reads_p(any(), list(), any()) -> any().
xa_air_opt_sb_clean_reads_p(Bids, Blocks, DefSet) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> true;
        false ->
            Blk = al_at(Blocks, al_car(Bids)),
            Insts = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            case (al_truthy(xa_air_opt_sb_reads_insts_p(Insts, 0, al_len(Insts), DefSet)) orelse
                ((not (Tm =:= nil orelse Tm =:= [])) andalso
                    al_truthy(xa_air_opt_sb_reads_ops_p(xa_air_term_args(Tm), DefSet)))) of
                true -> nil;
                false -> xa_air_opt_sb_clean_reads_p(al_cdr(Bids), Blocks, DefSet)
            end
    end.

%% True when any instruction in `insts[i..n)` reads a variable in `def-set`.
% local
% -spec xa_air_opt_sb_reads_insts_p(list(), integer(), integer(), any()) -> any().
xa_air_opt_sb_reads_insts_p(Insts, I, N, DefSet) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_sb_reads_ops_p(xa_air_inst_args(al_at(Insts, I)), DefSet)) of
            true -> true;
            false -> xa_air_opt_sb_reads_insts_p(Insts, al_wrap((I + 1)), N, DefSet)
        end
    end.

%% True when any operand in `ops` (including `blk-ref` and `sw-arm` args) reads a variable in `def-set`.
% local
xa_air_opt_sb_reads_ops_p(Ops, DefSet) ->
    case (not (is_list(Ops) andalso Ops =/= [])) of
        true -> nil;
        false ->
            O = al_car(Ops),
            case (al_truthy(xa_air_opt_licm_var_p(O)) andalso maps:is_key(al_nth(1, O), DefSet)) of
                true -> true;
                false -> case al_truthy(xa_air_opt_loop_ref_p(O)) of
                    true -> xa_air_opt_sb_reads_ops_p(xa_append_fast(al_nth(2, O), al_cdr(Ops)), DefSet);
                    false -> case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'sw-arm')) of
                        true -> xa_air_opt_sb_reads_ops_p(xa_append_fast(al_cdr(al_cdr(O)), al_cdr(Ops)), DefSet);
                        false -> xa_air_opt_sb_reads_ops_p(al_cdr(Ops), DefSet)
                    end
                end
            end
    end.

%% Collects every SSA name defined (params + inst dsts) across block ids `bids` into `acc`.
% local
% -spec xa_air_opt_sb_collect_defs(any(), list(), any()) -> any().
xa_air_opt_sb_collect_defs(Bids, Blocks, Acc) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, al_car(Bids)),
            A1 = xa_air_opt_sb_add_ps(xa_air_blk_params(Blk), Acc),
            Insts = xa_air_blk_insts(Blk),
            xa_air_opt_sb_collect_defs(al_cdr(Bids), Blocks, xa_air_opt_sb_add_is(Insts, 0, al_len(Insts), A1))
    end.

%% Adds param/dst names in `ps` to set `acc`.
% local
xa_air_opt_sb_add_ps(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> xa_air_opt_sb_add_ps(al_cdr(Ps), al_put(Acc, al_car(al_car(Ps)), true))
    end.

%% Adds instruction dst names in `insts[i..n)` to set `acc`.
% local
% -spec xa_air_opt_sb_add_is(list(), integer(), integer(), any()) -> any().
xa_air_opt_sb_add_is(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_opt_sb_add_is(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_air_opt_sb_add_ps(xa_air_inst_dsts(al_at(Insts, I)), Acc)
            )
    end.

%% Checks whether `b-chk` is a valid `(sar bits 3) <u len(s)` block feeding `b-load` matching `xa-air-opt-sb-match-load`.
%% Returns `(s-nm load-match)` or nil.
% local
% -spec xa_air_opt_sb_match_chk(integer(), any(), integer(), list(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_sb_match_chk(BChk, BitsV, J, Blocks, Blkidx, PredCnt, Idom, DefM, Valtbl) ->
    Blk = al_at(Blocks, BChk),
    Insts = xa_air_blk_insts(Blk),
    Ni = al_len(Insts),
    Tm = xa_air_blk_term(Blk),
    case ((not (maps:get(BChk, PredCnt, nil) =:= 1)) orelse
        al_pairp(xa_air_blk_params(Blk)) orelse
        (not al_null(xa_air_blk_attrs(Blk))) orelse
        (Ni < 2) orelse
        (Ni > 3) orelse
        (Tm =:= nil orelse Tm =:= []) orelse
        (not (xa_air_opt_licm_opstr(xa_air_term_op(Tm)) =:= "br"))) of
        true -> nil;
        false ->
            Tas = xa_air_term_args(Tm),
            C = al_nth(0, Tas),
            Tr = al_nth(1, Tas),
            I0 = al_at(Insts, 0),
            D0 = xa_air_inst_dsts(I0),
            A0 = xa_air_inst_args(I0),
            IdxV = case ((xa_air_opt_licm_opstr(xa_air_inst_op(I0)) =:= "l.sar") andalso
                (is_list(D0) andalso D0 =/= []) andalso
                al_null(al_cdr(D0)) andalso
                (xa_list_len(A0) =:= 2) andalso
                al_truthy(xa_air_opt_licm_var_p(al_nth(0, A0))) andalso
                (al_nth(1, al_nth(0, A0)) =:= BitsV) andalso
                (xa_air_opt_loop_imm(al_nth(1, A0)) =:= 3)) of
                true -> xa_air_v_dst_name(al_car(D0));
                false -> nil
            end,
            Iu = al_at(Insts, al_wrap((Ni - 1))),
            Du = xa_air_inst_dsts(Iu),
            Au = xa_air_inst_args(Iu),
            OkU = case (not (IdxV =:= nil orelse IdxV =:= [])) of
                true ->
                    case (is_list(Du) andalso Du =/= []) of
                        true ->
                            case al_null(al_cdr(Du)) of
                                true ->
                                    case (xa_air_opt_licm_opstr(xa_air_inst_op(Iu)) =:= "l.ult") of
                                        true ->
                                            case (xa_list_len(Au) =:= 2) of
                                                true ->
                                                    case al_truthy(xa_air_opt_licm_var_p(al_nth(0, Au))) of
                                                        true ->
                                                            case (al_nth(1, al_nth(0, Au)) =:= IdxV) of
                                                                true ->
                                                                    case al_truthy(xa_air_opt_licm_var_p(al_nth(1, Au))) of
                                                                        true ->
                                                                            case al_truthy(xa_air_opt_licm_var_p(C)) of
                                                                                true ->
                                                                                    case (al_nth(1, C) =:= xa_air_v_dst_name(al_car(Du))) of
                                                                                        true ->
                                                                                            xa_air_opt_loop_ref_p(Tr);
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
            Sle = case al_truthy(OkU) of
                true -> maps:get(al_nth(1, al_nth(1, Au)), DefM, nil);
                false -> nil
            end,
            SNm = case ((not (Sle =:= nil orelse Sle =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_inst_op(al_cdr(Sle))) =:= "l.load")) of
                true ->
                    Las = xa_air_inst_args(al_cdr(Sle)),
                    case ((xa_list_len(Las) =:= 3) andalso
                        al_pairp(al_nth(0, Las)) andalso
                        (al_str(al_nth(1, al_nth(0, Las))) =:= "i64") andalso
                        al_truthy(xa_air_opt_licm_var_p(al_nth(1, Las))) andalso
                        (xa_air_opt_loop_imm(al_nth(2, Las)) =:= 6)) of
                        true -> al_nth(1, al_nth(1, Las));
                        false -> nil
                    end;
                false -> nil
            end,
            Se = case (SNm =:= nil orelse SNm =:= []) of
                true -> nil;
                false -> xa_air_v_val_entry(SNm, Valtbl)
            end,
            MidOk = case (Ni =:= 2) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    begin
                        I1 = al_at(Insts, 1),
                        A1 = xa_air_inst_args(I1),
                        case (xa_air_opt_licm_opstr(xa_air_inst_op(I1)) =:= "l.load") of
                            true ->
                                case (xa_list_len(A1) =:= 3) of
                                    true ->
                                        case al_pairp(al_nth(0, A1)) of
                                            true ->
                                                case (al_str(al_nth(1, al_nth(0, A1))) =:= "i64") of
                                                    true ->
                                                        case al_truthy(xa_air_opt_licm_var_p(al_nth(1, A1))) of
                                                            true ->
                                                                ((al_nth(1, al_nth(1, A1)) =:= SNm) andalso (xa_air_opt_loop_imm(al_nth(2, A1)) =:= 6));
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
            end,
            BLoad = case al_truthy(OkU) of
                true -> maps:get(al_nth(1, Tr), Blkidx, nil);
                false -> nil
            end,
            case ((SNm =:= nil orelse SNm =:= []) orelse
                (Se =:= nil orelse Se =:= []) orelse
                (not al_truthy(MidOk)) orelse
                (BLoad =:= nil orelse BLoad =:= []) orelse
                (BLoad =:= J) orelse
                (BLoad =:= BChk) orelse
                (not al_truthy(xa_air_opt_licm_str_kind_p(al_nth(2, Se)))) orelse
                (not (is_number(al_nth(3, Se)) andalso al_truthy(xa_air_v_dom_p(al_nth(3, Se), J, Idom))))) of
                true -> nil;
                false ->
                    Lm = xa_air_opt_sb_match_load(BLoad, SNm, IdxV, al_nth(2, Tr), Blocks, Blkidx),
                    case (Lm =:= nil orelse Lm =:= []) of
                        true -> nil;
                        false -> al_cons(SNm, Lm)
                    end
            end
    end.

%% Extracts `(rng-op lim-val-var rng-true-is-chk)` from a range check `(cmp bits-v (val.bits lim-val))` in `rblk`.
% local
% -spec xa_air_opt_sb_rng_info(any(), any(), any(), integer(), any(), any(), any()) -> any().
xa_air_opt_sb_rng_info(Rblk, BitsV, BChkNm, J, Idom, DefM, Valtbl) ->
    Tm = xa_air_blk_term(Rblk),
    Tas = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm)
    end,
    Ce = case ((not (Tm =:= nil orelse Tm =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Tm)) =:= "br") andalso
        al_truthy(xa_air_opt_licm_var_p(al_nth(0, Tas))) andalso
        al_truthy(xa_air_opt_loop_ref_p(al_nth(1, Tas))) andalso
        al_truthy(xa_air_opt_loop_ref_p(al_nth(2, Tas)))) of
        true -> maps:get(al_nth(1, al_nth(0, Tas)), DefM, nil);
        false -> nil
    end,
    case (Ce =:= nil orelse Ce =:= []) of
        true -> nil;
        false ->
            Cins = al_cdr(Ce),
            Cop = xa_air_opt_licm_opstr(xa_air_inst_op(Cins)),
            Cas = xa_air_inst_args(Cins),
            TrIsChk = (al_nth(1, al_nth(1, Tas)) =:= BChkNm),
            FrIsChk = (al_nth(1, al_nth(2, Tas)) =:= BChkNm),
            case (((Cop =:= "l.lt") orelse (Cop =:= "l.ge") orelse (Cop =:= "l.le") orelse (Cop =:= "l.gt")) andalso
                (al_truthy(TrIsChk) orelse al_truthy(FrIsChk)) andalso
                (not (al_truthy(TrIsChk) andalso al_truthy(FrIsChk))) andalso
                (xa_list_len(Cas) =:= 2) andalso
                al_truthy(xa_air_opt_licm_var_p(al_nth(0, Cas))) andalso
                (al_nth(1, al_nth(0, Cas)) =:= BitsV) andalso
                al_truthy(xa_air_opt_licm_var_p(al_nth(1, Cas)))) of
                true ->
                    Lbe = maps:get(al_nth(1, al_nth(1, Cas)), DefM, nil),
                    LimV = case ((not (Lbe =:= nil orelse Lbe =:= [])) andalso
                        (xa_air_opt_licm_opstr(xa_air_inst_op(al_cdr(Lbe))) =:= "l.val.bits")) of
                        true ->
                            Las = xa_air_inst_args(al_cdr(Lbe)),
                            case ((xa_list_len(Las) =:= 1) andalso al_truthy(xa_air_opt_licm_var_p(al_car(Las)))) of
                                true -> al_nth(1, al_car(Las));
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Le = case (LimV =:= nil orelse LimV =:= []) of
                        true -> nil;
                        false -> xa_air_v_val_entry(LimV, Valtbl)
                    end,
                    case ((not (Le =:= nil orelse Le =:= [])) andalso
                        is_number(al_nth(3, Le)) andalso
                        (not (al_nth(3, Le) =:= J)) andalso
                        al_truthy(xa_air_v_dom_p(al_nth(3, Le), J, Idom))) of
                        true -> [Cop, LimV, TrIsChk];
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when every instruction in `insts[i..n)` is pure and trap-free (so bypassing the block skips no side effect).
% local
% -spec xa_air_opt_sb_pure_insts_p(list(), integer(), integer(), any()) -> any().
xa_air_opt_sb_pure_insts_p(Insts, I, N, Valtbl) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            Ok = case (Op =:= "l.val.bits") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (Op =:= "l.and") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (Op =:= "l.eq") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (Op =:= "l.ne") of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case (Op =:= "l.lt") of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    case (Op =:= "l.le") of
                                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                        _ ->
                                                            case (Op =:= "l.gt") of
                                                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                _ ->
                                                                    case (Op =:= "l.ge") of
                                                                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                        _ ->
                                                                            case (Op =:= "l.load") of
                                                                                true ->
                                                                                    xa_air_opt_licm_vec_len_args_p(xa_air_inst_args(Ins), Valtbl);
                                                                                false -> nil
                                                                            end
                                                                    end
                                                            end
                                                    end
                                            end
                                    end
                            end
                    end
            end,
            case al_truthy(Ok) of
                true -> xa_air_opt_sb_pure_insts_p(Insts, al_wrap((I + 1)), N, Valtbl);
                false -> nil
            end
    end.

%% True when every variable in `eas` (other than `p0` and `bval`) is defined in a block dominating `b`.
% local
% -spec xa_air_opt_sb_args_dom_p(any(), any(), any(), integer(), any(), any()) -> any().
xa_air_opt_sb_args_dom_p(Eas, P0, Bval, B, Valtbl, Idom) ->
    case (Eas =:= nil orelse Eas =:= []) of
        true -> true;
        false ->
            A = al_car(Eas),
            case (al_truthy(xa_air_opt_licm_var_p(A)) andalso
                (not (al_nth(1, A) =:= P0)) andalso
                (not (is_list(Bval) andalso (al_nth(1, A) =:= Bval)))) of
                true ->
                    E = xa_air_v_val_entry(al_nth(1, A), Valtbl),
                    case ((not (E =:= nil orelse E =:= [])) andalso
                        is_number(al_nth(3, E)) andalso
                        al_truthy(xa_air_v_dom_p(al_nth(3, E), B, Idom))) of
                        true -> xa_air_opt_sb_args_dom_p(al_cdr(Eas), P0, Bval, B, Valtbl, Idom);
                        false -> nil
                    end;
                false -> xa_air_opt_sb_args_dom_p(al_cdr(Eas), P0, Bval, B, Valtbl, Idom)
            end
    end.

%% Checks if join `j` matches a bypassable string-byte dispatch spine; returns a plan vector or nil.
%% Plan: #(j p0 s-nm rng-info b-load K hot-is-true hot-ref hot-tgt bval-nm need-p0-param spine-set)
% local
% -spec xa_air_opt_sb_plan_join(integer(), list(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_sb_plan_join(J, Blocks, Blkidx, PredCnt, Idom, DefM, Valtbl) ->
    Jblk = al_at(Blocks, J),
    Jps = xa_air_blk_params(Jblk),
    Jinsts = xa_air_blk_insts(Jblk),
    Jni = al_len(Jinsts),
    Jtm = xa_air_blk_term(Jblk),
    case ((J =< 0) orelse
        (not (is_list(Jps) andalso Jps =/= [])) orelse
        (not al_null(al_cdr(Jps))) orelse
        (not (al_str(xa_air_v_param_type(al_car(Jps))) =:= "val")) orelse
        (not al_truthy(xa_air_opt_ll_params_ok_p(Jps))) orelse
        al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Jblk), "handler")) orelse
        al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Jblk), "loop-header")) orelse
        (Jni < 2) orelse
        (Jtm =:= nil orelse Jtm =:= []) orelse
        (not (xa_air_opt_licm_opstr(xa_air_term_op(Jtm)) =:= "br")) orelse
        (not al_truthy(xa_air_opt_sb_pure_insts_p(Jinsts, 0, Jni, Valtbl)))) of
        true -> nil;
        false ->
            P0 = xa_air_v_param_name(al_car(Jps)),
            I0 = al_at(Jinsts, 0),
            D0 = xa_air_inst_dsts(I0),
            A0 = xa_air_inst_args(I0),
            BitsV = case ((xa_air_opt_licm_opstr(xa_air_inst_op(I0)) =:= "l.val.bits") andalso
                (is_list(D0) andalso D0 =/= []) andalso
                al_null(al_cdr(D0)) andalso
                (xa_list_len(A0) =:= 1) andalso
                al_truthy(xa_air_opt_licm_var_p(al_car(A0))) andalso
                (al_nth(1, al_car(A0)) =:= P0)) of
                true -> xa_air_v_dst_name(al_car(D0));
                false -> nil
            end,
            Jtas = xa_air_term_args(Jtm),
            Tid = case ((not (BitsV =:= nil orelse BitsV =:= [])) andalso
                al_truthy(xa_air_opt_loop_ref_p(al_nth(1, Jtas))) andalso
                al_null(al_nth(2, al_nth(1, Jtas)))) of
                true -> maps:get(al_nth(1, al_nth(1, Jtas)), Blkidx, nil);
                false -> nil
            end,
            Fid = case ((not (BitsV =:= nil orelse BitsV =:= [])) andalso
                al_truthy(xa_air_opt_loop_ref_p(al_nth(2, Jtas))) andalso
                al_null(al_nth(2, al_nth(2, Jtas)))) of
                true -> maps:get(al_nth(1, al_nth(2, Jtas)), Blkidx, nil);
                false -> nil
            end,
            case (BitsV =:= nil orelse BitsV =:= []) of
                true -> nil;
                false ->
                    CaT = case is_number(Tid) of
                        true -> xa_air_opt_sb_match_chk(Tid, BitsV, J, Blocks, Blkidx, PredCnt, Idom, DefM, Valtbl);
                        false -> nil
                    end,
                    CaF = case ((CaT =:= nil orelse CaT =:= []) andalso is_number(Fid)) of
                        true -> xa_air_opt_sb_match_chk(Fid, BitsV, J, Blocks, Blkidx, PredCnt, Idom, DefM, Valtbl);
                        false -> nil
                    end,
                    Found = case (not (CaT =:= nil orelse CaT =:= [])) of
                        true -> [
                            -1,
                            Tid,
                            CaT,
                            xa_air_opt_sb_rng_info(Jblk, BitsV, xa_air_blk_name(al_at(Blocks, Tid)), J, Idom, DefM, Valtbl)
                        ];
                        false -> case (not (CaF =:= nil orelse CaF =:= [])) of
                            true -> [
                                -1,
                                Fid,
                                CaF,
                                xa_air_opt_sb_rng_info(Jblk, BitsV, xa_air_blk_name(al_at(Blocks, Fid)), J, Idom, DefM, Valtbl)
                            ];
                            false -> case ((Jni >= 3) andalso
                                al_truthy(xa_air_opt_licm_var_p(al_nth(0, Jtas))) andalso
                                al_truthy(xa_air_opt_sb_fix_chk_p(al_nth(1, al_nth(0, Jtas)), BitsV, DefM)) andalso
                                is_number(Tid) andalso
                                (maps:get(Tid, PredCnt, nil) =:= 1)) of
                                true -> Rblk = al_at(Blocks, Tid),
                                Rinsts = xa_air_blk_insts(Rblk),
                                Rtm = xa_air_blk_term(Rblk),
                                Rtas = case ((not (Rtm =:= nil orelse Rtm =:= [])) andalso
                                    (xa_air_opt_licm_opstr(xa_air_term_op(Rtm)) =:= "br") andalso
                                    al_truthy(xa_air_opt_sb_pure_insts_p(Rinsts, 0, al_len(Rinsts), Valtbl))) of
                                    true -> xa_air_term_args(Rtm);
                                    false -> nil
                                end,
                                Rtid = case ((not (Rtas =:= nil orelse Rtas =:= [])) andalso
                                    al_truthy(xa_air_opt_loop_ref_p(al_nth(1, Rtas))) andalso
                                    al_null(al_nth(2, al_nth(1, Rtas)))) of
                                    true -> maps:get(al_nth(1, al_nth(1, Rtas)), Blkidx, nil);
                                    false -> nil
                                end,
                                Rfid = case ((not (Rtas =:= nil orelse Rtas =:= [])) andalso
                                    al_truthy(xa_air_opt_loop_ref_p(al_nth(2, Rtas))) andalso
                                    al_null(al_nth(2, al_nth(2, Rtas)))) of
                                    true -> maps:get(al_nth(1, al_nth(2, Rtas)), Blkidx, nil);
                                    false -> nil
                                end,
                                CbT = case is_number(Rtid) of
                                    true -> xa_air_opt_sb_match_chk(Rtid, BitsV, J, Blocks, Blkidx, PredCnt, Idom, DefM, Valtbl);
                                    false -> nil
                                end,
                                CbF = case ((CbT =:= nil orelse CbT =:= []) andalso is_number(Rfid)) of
                                    true -> xa_air_opt_sb_match_chk(Rfid, BitsV, J, Blocks, Blkidx, PredCnt, Idom, DefM, Valtbl);
                                    false -> nil
                                end,
                                case (not (CbT =:= nil orelse CbT =:= [])) of
                                    true -> [
                                        Tid,
                                        Rtid,
                                        CbT,
                                        xa_air_opt_sb_rng_info(Rblk, BitsV, xa_air_blk_name(al_at(Blocks, Rtid)), J, Idom, DefM, Valtbl)
                                    ];
                                    false -> case (not (CbF =:= nil orelse CbF =:= [])) of
                                        true -> [
                                            Tid,
                                            Rfid,
                                            CbF,
                                            xa_air_opt_sb_rng_info(Rblk, BitsV, xa_air_blk_name(al_at(Blocks, Rfid)), J, Idom, DefM, Valtbl)
                                        ];
                                        false -> nil
                                    end
                                end;
                                false -> nil
                            end
                        end
                    end,
                    case ((Found =:= nil orelse Found =:= []) orelse al_null(al_nth(3, Found))) of
                        true -> nil;
                        false ->
                            xa_air_opt_sb_pick_hot(
                                J,
                                P0,
                                al_nth(0, Found),
                                al_nth(1, Found),
                                al_nth(2, Found),
                                al_nth(3, Found),
                                Blocks,
                                Blkidx
                            )
                    end
            end
    end.

%% Verifies whether one arm (`tref` or `fref`) of `b-load`'s branch is a clean direct-bypass target; returns plan vec or nil.
% local
% -spec xa_air_opt_sb_pick_hot(integer(), any(), integer(), integer(), any(), any(), list(), any()) -> any().
xa_air_opt_sb_pick_hot(J, P0, BRng, BChk, Chkm, RngInfo, Blocks, Blkidx) ->
    SNm = al_car(Chkm),
    Lm = al_cdr(Chkm),
    BLoad = al_nth(0, Lm),
    KVal = al_nth(1, Lm),
    Tref = al_nth(2, Lm),
    Fref = al_nth(3, Lm),
    Bval = al_nth(4, Lm),
    Sbids = case (BRng >= 0) of
        true -> [J, BRng, BChk, BLoad];
        false -> [J, BChk, BLoad]
    end,
    SpineM = xa_air_opt_sb_list_set(Sbids, #{}),
    DefSet = xa_air_opt_sb_collect_defs(Sbids, Blocks, #{}),
    Rf = xa_air_opt_sb_arm_ok(Fref, J, P0, Bval, DefSet, Blocks, Blkidx),
    Rt = case (not (Rf =:= nil orelse Rf =:= [])) of
        true -> nil;
        false -> xa_air_opt_sb_arm_ok(Tref, J, P0, Bval, DefSet, Blocks, Blkidx)
    end,
    case (not (Rf =:= nil orelse Rf =:= [])) of
        true -> al_vec([J, P0, SNm, RngInfo, BLoad, KVal, nil, Fref, Rf, Bval, SpineM]);
        false -> case (not (Rt =:= nil orelse Rt =:= [])) of
            true -> al_vec([J, P0, SNm, RngInfo, BLoad, KVal, true, Tref, Rt, Bval, SpineM]);
            false -> nil
        end
    end.

%% Builds a membership map from integer list `xs`.
% local
xa_air_opt_sb_list_set(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_air_opt_sb_list_set(al_cdr(Xs), al_put(Acc, al_car(Xs), true))
    end.

%% True when `hot-ref` is a clean bypass target (reads zero SSA defs from `def-set`); returns `hot-tgt` or nil.
% local
% -spec xa_air_opt_sb_arm_ok(any(), integer(), any(), any(), any(), list(), any()) -> any().
xa_air_opt_sb_arm_ok(HotRef, J, P0, Bval, DefSet, Blocks, Blkidx) ->
    Tid = maps:get(al_nth(1, HotRef), Blkidx, nil),
    Eas = al_nth(2, HotRef),
    case ((Tid =:= nil orelse Tid =:= []) orelse
        (Tid =:= J) orelse
        al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_at(Blocks, Tid)), "cold")) orelse
        al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_at(Blocks, Tid)), "handler")) orelse
        (not al_truthy(xa_air_opt_sb_hot_args_ok_p(Eas, P0, Bval, DefSet)))) of
        true -> nil;
        false ->
            Reach = xa_air_opt_sb_reach([Tid], J, Blocks, Blkidx, #{}),
            case al_truthy(xa_air_opt_sb_clean_reads_p(maps:keys(Reach), Blocks, DefSet)) of
                true -> Tid;
                false -> nil
            end
    end.

%% True when every edge argument in `eas` is either `p0`, `bval`, or defined outside `def-set`.
% local
xa_air_opt_sb_hot_args_ok_p(Eas, P0, Bval, DefSet) ->
    case (Eas =:= nil orelse Eas =:= []) of
        true -> true;
        false ->
            A = al_car(Eas),
            case (al_truthy(xa_air_opt_licm_var_p(A)) andalso
                maps:is_key(al_nth(1, A), DefSet) andalso
                (not (al_nth(1, A) =:= P0)) andalso
                (not (is_list(Bval) andalso (al_nth(1, A) =:= Bval)))) of
                true -> nil;
                false -> xa_air_opt_sb_hot_args_ok_p(al_cdr(Eas), P0, Bval, DefSet)
            end
    end.

%% Finds preloaded edges `(pred-b slot arg-nm b-var bits-var orig-ref)` targeting `j` outside `spine-m`.
% local
% -spec xa_air_opt_sb_find_edges(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_sb_find_edges(Blocks, B, Nb, Plan, Blkidx, PredsM, Idom, DefM, Valtbl, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            case ((Tm =:= nil orelse Tm =:= []) orelse
                maps:is_key(B, al_at(Plan, 10)) orelse
                al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "cold"))) of
                true ->
                    xa_air_opt_sb_find_edges(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Plan,
                        Blkidx,
                        PredsM,
                        Idom,
                        DefM,
                        Valtbl,
                        Acc
                    );
                false ->
                    Top = xa_air_opt_licm_opstr(xa_air_term_op(Tm)),
                    Tas = xa_air_term_args(Tm),
                    case ((Top =:= "jump") andalso (xa_list_len(Tas) =:= 1)) of
                        true -> Hit = xa_air_opt_sb_edge_match(B, 0, al_car(Tas), Plan, Blocks, Blkidx, PredsM, Idom, DefM, Valtbl),
                        xa_air_opt_sb_find_edges(
                            Blocks,
                            al_wrap((B + 1)),
                            Nb,
                            Plan,
                            Blkidx,
                            PredsM,
                            Idom,
                            DefM,
                            Valtbl,
                            case (Hit =:= nil orelse Hit =:= []) of
                                true -> Acc;
                                false -> al_cons(Hit, Acc)
                            end
                        );
                        false -> case ((Top =:= "br") andalso (xa_list_len(Tas) =:= 3)) of
                            true -> H1 = xa_air_opt_sb_edge_match(B, 1, al_nth(1, Tas), Plan, Blocks, Blkidx, PredsM, Idom, DefM, Valtbl),
                            A1 = case (H1 =:= nil orelse H1 =:= []) of
                                true -> Acc;
                                false -> al_cons(H1, Acc)
                            end,
                            H2 = xa_air_opt_sb_edge_match(B, 2, al_nth(2, Tas), Plan, Blocks, Blkidx, PredsM, Idom, DefM, Valtbl),
                            xa_air_opt_sb_find_edges(
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                Plan,
                                Blkidx,
                                PredsM,
                                Idom,
                                DefM,
                                Valtbl,
                                case (H2 =:= nil orelse H2 =:= []) of
                                    true -> A1;
                                    false -> al_cons(H2, A1)
                                end
                            );
                            false -> xa_air_opt_sb_find_edges(
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                Plan,
                                Blkidx,
                                PredsM,
                                Idom,
                                DefM,
                                Valtbl,
                                Acc
                            )
                        end
                    end
            end
    end.

%% True when every param of `hot-tgt` corresponding to a rewritten `p0` or `bval` edge arg has facts covered on the bypass.
% local
xa_air_opt_sb_hot_pfacts_ok_p(Eas, Hps, P0, Bval, Anm, Valtbl) ->
    case ((Eas =:= nil orelse Eas =:= []) orelse (Hps =:= nil orelse Hps =:= [])) of
        true -> true;
        false -> A = al_car(Eas),
        Pfs = xa_air_v_param_facts(al_car(Hps)),
        Ok = case (Pfs =:= nil orelse Pfs =:= []) of
            true -> true;
            false -> case (al_truthy(xa_air_opt_licm_var_p(A)) andalso (al_nth(1, A) =:= P0)) of
                true -> xa_air_opt_licm_facts_sub_p(Pfs, xa_air_opt_facts_add(xa_air_opt_licm_facts_of(Anm, Valtbl), "fix"));
                false -> case (al_truthy(xa_air_opt_licm_var_p(A)) andalso is_list(Bval) andalso (al_nth(1, A) =:= Bval)) of
                    true -> xa_air_opt_licm_facts_sub_p(Pfs, ["fix"]);
                    false -> true
                end
            end
        end,
        case al_truthy(Ok) of
            true -> xa_air_opt_sb_hot_pfacts_ok_p(al_cdr(Eas), al_cdr(Hps), P0, Bval, Anm, Valtbl);
            false -> nil
        end
    end.

%% Checks one outgoing `blk-ref` of block `b` (at arg slot `slot`) against `plan`, verifying full dominance at `b`.
% local
% -spec xa_air_opt_sb_edge_match(integer(), integer(), any(), any(), list(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_sb_edge_match(B, Slot, Ref, Plan, Blocks, Blkidx, PredsM, Idom, DefM, Valtbl) ->
    case (not (al_truthy(xa_air_opt_loop_ref_p(Ref)) andalso
        al_pairp(al_nth(2, Ref)) andalso
        al_null(al_cdr(al_nth(2, Ref))) andalso
        al_truthy(xa_air_opt_licm_var_p(al_car(al_nth(2, Ref)))))) of
        true -> nil;
        false ->
            J = al_at(Plan, 0),
            SNm = al_at(Plan, 2),
            LimV = al_nth(1, al_at(Plan, 3)),
            RawTid = maps:get(al_nth(1, Ref), Blkidx, nil),
            Tgt = case is_number(RawTid) of
                true -> xa_air_opt_sb_peel_fwd(RawTid, Blocks, Blkidx);
                false -> -1
            end,
            Se = xa_air_v_val_entry(SNm, Valtbl),
            Le = xa_air_v_val_entry(LimV, Valtbl),
            Anm = al_nth(1, al_car(al_nth(2, Ref))),
            Htgt = al_at(Plan, 8),
            case ((not (Tgt =:= J)) orelse
                (Se =:= nil orelse Se =:= []) orelse
                (Le =:= nil orelse Le =:= []) orelse
                (not (is_number(al_nth(3, Se)) andalso al_truthy(xa_air_v_dom_p(al_nth(3, Se), B, Idom)))) orelse
                (not (is_number(al_nth(3, Le)) andalso al_truthy(xa_air_v_dom_p(al_nth(3, Le), B, Idom)))) orelse
                (not al_truthy(xa_air_opt_sb_args_dom_p(al_nth(2, al_at(Plan, 7)), al_at(Plan, 1), al_at(Plan, 9), B, Valtbl, Idom))) orelse
                (not al_truthy(xa_air_opt_sb_hot_pfacts_ok_p(
                    al_nth(2, al_at(Plan, 7)),
                    xa_air_blk_params(al_at(Blocks, Htgt)),
                    al_at(Plan, 1),
                    al_at(Plan, 9),
                    Anm,
                    Valtbl
                )))) of
                true -> nil;
                false ->
                    Pre = xa_air_opt_sb_find_pre(B, B, SNm, Anm, Blocks, Blkidx, PredsM, Idom, DefM, Valtbl, 6),
                    case (Pre =:= nil orelse Pre =:= []) of
                        true -> nil;
                        false -> [B, Slot, Anm, al_car(Pre), al_cdr(Pre), Ref]
                    end
            end
    end.

%% Rewrites `hot-ref`'s argument list for a bypass edge, mapping `p0 -> arg-nm` and `bval -> bval-new`.
% local
xa_air_opt_sb_map_hot_args(Eas, P0, Bval, ArgNm, BvalNew, Acc) ->
    case (Eas =:= nil orelse Eas =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Eas),
            xa_air_opt_sb_map_hot_args(
                al_cdr(Eas),
                P0,
                Bval,
                ArgNm,
                BvalNew,
                al_cons(case (al_truthy(xa_air_opt_licm_var_p(A)) andalso (al_nth(1, A) =:= P0)) of
                    true -> [var, ArgNm];
                    false -> case (al_truthy(xa_air_opt_licm_var_p(A)) andalso is_list(Bval) andalso (al_nth(1, A) =:= Bval)) of
                        true -> [var, BvalNew];
                        false -> A
                    end
                end, Acc)
            )
    end.

%% Builds the 2 or 3 tiny inline bypass blocks for one preloaded edge `ed`; returns `(entry-bname . new-blks)`.
%% Emits an explicit `(attrs cold)` fallback block so hot `br` arms stay 0-arg fallthroughs with zero trampolines.
% local
% -spec xa_air_opt_sb_mk_bypass(any(), integer(), any(), any()) -> any().
xa_air_opt_sb_mk_bypass(Ed, Idx, Plan, Pfx) ->
    P0 = al_at(Plan, 1),
    Rng = al_at(Plan, 3),
    KVal = al_at(Plan, 5),
    HotT = al_at(Plan, 6),
    HotRef = al_at(Plan, 7),
    Bval = al_at(Plan, 9),
    Anm = al_nth(2, Ed),
    Bvar = al_nth(3, Ed),
    Bitsv = al_nth(4, Ed),
    OrigRef = al_nth(5, Ed),
    Epfx = (Pfx ++ "e" ++ al_str(Idx) ++ "_"),
    B0Nm = (Epfx ++ "r"),
    B1Nm = (Epfx ++ "c"),
    B2Nm = (Epfx ++ "v"),
    FbNm = (Epfx ++ "fb"),
    NbV = (Epfx ++ "nb"),
    RcV = (Epfx ++ "rc"),
    CcV = (Epfx ++ "cc"),
    ShV = (Epfx ++ "sh"),
    FvV = (Epfx ++ "fv"),
    FbRef = ['blk-ref', FbNm, nil],
    FbBlk = xa_air_mk_blk(-1, FbNm, nil, al_vec([]), xa_air_mk_term("jump", [OrigRef], nil, nil), ["cold"]),
    INb = xa_air_mk_inst([[NbV, "i64"]], "l.val.bits", [[var, al_nth(1, Rng)]], nil, nil, nil),
    IRc = xa_air_mk_inst([[RcV, "b1"]], al_nth(0, Rng), [[var, Bitsv], [var, NbV]], nil, nil, nil),
    RTr = case al_truthy(al_nth(2, Rng)) of
        true -> ['blk-ref', B1Nm, nil];
        false -> FbRef
    end,
    RFr = case al_truthy(al_nth(2, Rng)) of
        true -> FbRef;
        false -> ['blk-ref', B1Nm, nil]
    end,
    Blk0 = xa_air_mk_blk(
        -1,
        B0Nm,
        nil,
        al_vec([INb, IRc]),
        xa_air_mk_term("br", [[var, RcV], RTr, RFr], nil, nil),
        nil
    ),
    NeedV = case is_list(Bval) of
        true ->
            xa_air_opt_sb_hot_args_uses_p(al_nth(2, HotRef), Bval);
        false -> nil
    end,
    Hargs = xa_air_opt_sb_map_hot_args(al_nth(2, HotRef), P0, Bval, Anm, FvV, nil),
    HrefNew = ['blk-ref', al_nth(1, HotRef), Hargs],
    ICc = xa_air_mk_inst([[CcV, "b1"]], "l.eq", [[var, Bvar], ['imm-i', KVal]], nil, nil, nil),
    NeedB2 = case NeedV of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (is_list(Hargs) andalso Hargs =/= [])
    end,
    Htgt = case al_truthy(NeedB2) of
        true -> ['blk-ref', B2Nm, nil];
        false -> HrefNew
    end,
    CTr = case al_truthy(HotT) of
        true -> Htgt;
        false -> FbRef
    end,
    CFr = case al_truthy(HotT) of
        true -> FbRef;
        false -> Htgt
    end,
    Blk1 = xa_air_mk_blk(
        -1,
        B1Nm,
        nil,
        al_vec([ICc]),
        xa_air_mk_term("br", [[var, CcV], CTr, CFr], nil, nil),
        nil
    ),
    case al_truthy(NeedV) of
        true -> ISh = xa_air_mk_inst([[ShV, "i64"]], "l.shl", [[var, Bvar], ['imm-i', 3]], nil, nil, nil),
        IFv = xa_air_mk_inst([[FvV, "val"]], "l.fix.word", [[var, ShV]], ["fix"], nil, [["tag0", true]]),
        Blk2 = xa_air_mk_blk(-1, B2Nm, nil, al_vec([ISh, IFv]), xa_air_mk_term("jump", [HrefNew], nil, nil), nil),
        [B0Nm | [Blk0, Blk1, Blk2, FbBlk]];
        false -> case al_truthy(NeedB2) of
            true -> [B0Nm | [
    Blk0,
    Blk1,
    xa_air_mk_blk(-1, B2Nm, nil, al_vec([]), xa_air_mk_term("jump", [HrefNew], nil, nil), nil),
    FbBlk
]];
            false -> [B0Nm | [Blk0, Blk1, FbBlk]]
        end
    end.

%% True when operand list `eas` references `vn`.
% local
xa_air_opt_sb_hot_args_uses_p(Eas, Vn) ->
    case (Eas =:= nil orelse Eas =:= []) of
        true -> nil;
        false -> case (al_truthy(xa_air_opt_licm_var_p(al_car(Eas))) andalso (al_nth(1, al_car(Eas)) =:= Vn)) of
            true -> true;
            false -> xa_air_opt_sb_hot_args_uses_p(al_cdr(Eas), Vn)
        end
    end.

%% Builds `pred-blk-id -> ((slot . bypass-bname) ...)` and collects all new bypass blocks per pred.
% local
% -spec xa_air_opt_sb_build_bypasses(any(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_sb_build_bypasses(Edges, Idx, Plan, Pfx, RedirM, BlksM) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> al_cons(RedirM, BlksM);
        false ->
            Ed = al_car(Edges),
            Pb = al_nth(0, Ed),
            Slot = al_nth(1, Ed),
            Mk = xa_air_opt_sb_mk_bypass(Ed, Idx, Plan, Pfx),
            OldR = maps:get(Pb, RedirM, nil),
            OldB = maps:get(Pb, BlksM, nil),
            xa_air_opt_sb_build_bypasses(
                al_cdr(Edges),
                al_wrap((Idx + 1)),
                Plan,
                Pfx,
                al_put(RedirM, Pb, al_cons(al_cons(Slot, al_car(Mk)), case (OldR =:= nil orelse OldR =:= []) of
                    true -> nil;
                    false -> OldR
                end)),
                al_put(BlksM, Pb, xa_append_fast(
                    case (OldB =:= nil orelse OldB =:= []) of
                        true -> nil;
                        false -> OldB
                    end,
                    al_cdr(Mk)
                ))
            )
    end.

%% Rewrites terminator of block `b` redirecting any bypassed `(slot . bname)` entries to `(blk-ref bname nil)`.
% local
xa_air_opt_sb_redir_term(Tm, Rlist) ->
    Top = xa_air_opt_licm_opstr(xa_air_term_op(Tm)),
    Tas = xa_air_term_args(Tm),
    case (Top =:= "jump") of
        true -> H = assoc(0, Rlist),
        case (H =:= nil orelse H =:= []) of
            true -> Tm;
            false -> xa_air_mk_term("jump", [['blk-ref', al_cdr(H), nil]], xa_air_term_src(Tm), xa_air_term_attrs(Tm))
        end;
        false -> case (Top =:= "br") of
            true -> H1 = assoc(1, Rlist),
            H2 = assoc(2, Rlist),
            Nt = case (H1 =:= nil orelse H1 =:= []) of
                true -> al_nth(1, Tas);
                false -> ['blk-ref', al_cdr(H1), nil]
            end,
            Nf = case (H2 =:= nil orelse H2 =:= []) of
                true -> al_nth(2, Tas);
                false -> ['blk-ref', al_cdr(H2), nil]
            end,
            xa_air_mk_term("br", [al_nth(0, Tas), Nt, Nf], xa_air_term_src(Tm), xa_air_term_attrs(Tm));
            false -> Tm
        end
    end.

%% Applies one verified string-byte bypass plan `plan` + `edges` to `fn` and cleans up via `xa-air-opt-l-fn-core`.
% local
xa_air_opt_sb_apply(Fn, Plan, Edges) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Pfx = xa_air_opt_sb_pick_pfx(0, xa_air_fn_blkidx(Fn), xa_air_fn_valtbl(Fn)),
    Built = xa_air_opt_sb_build_bypasses(Edges, 0, Plan, Pfx, #{}, #{}),
    Nblks = xa_air_opt_sb_emit_blks(Blocks, 0, Nb, al_car(Built), al_cdr(Built), nil),
    xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, xa_air_list_to_vec(Nblks))).

%% Picks a fresh `bp<k>#` prefix unused in `blkidx` and `valtbl`.
% local
% -spec xa_air_opt_sb_pick_pfx(integer(), any(), any()) -> any().
xa_air_opt_sb_pick_pfx(K, Blkidx, Valtbl) ->
    Pfx = ("bp" ++ al_str(K) ++ "#"),
    case (al_truthy(xa_air_opt_bw_pfx_free_m(Blkidx, Pfx)) andalso
        al_truthy(xa_air_opt_bw_pfx_free_m(Valtbl, Pfx))) of
        true -> Pfx;
        false -> xa_air_opt_sb_pick_pfx(al_wrap((K + 1)), Blkidx, Valtbl)
    end.

%% Assembles all blocks, inserting bypass blocks right after each matched predecessor for tight fallthrough locality.
% local
% -spec xa_air_opt_sb_emit_blks(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_sb_emit_blks(Blocks, B, Nb, RedirM, BlksM, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Blocks, B),
            Tm0 = xa_air_blk_term(Blk),
            Rlist = maps:get(B, RedirM, nil),
            Tm1 = case ((not (Rlist =:= nil orelse Rlist =:= [])) andalso (not (Tm0 =:= nil orelse Tm0 =:= []))) of
                true -> xa_air_opt_sb_redir_term(Tm0, Rlist);
                false -> Tm0
            end,
            Nblk = xa_air_mk_blk(
                -1,
                xa_air_blk_name(Blk),
                xa_air_blk_params(Blk),
                xa_air_blk_insts(Blk),
                Tm1,
                xa_air_blk_attrs(Blk)
            ),
            Extra = maps:get(B, BlksM, nil),
            Acc1 = case (Extra =:= nil orelse Extra =:= []) of
                true -> al_cons(Nblk, Acc);
                false -> xa_air_opt_bw_rev_onto(Extra, al_cons(Nblk, Acc))
            end,
            xa_air_opt_sb_emit_blks(Blocks, al_wrap((B + 1)), Nb, RedirM, BlksM, Acc1)
    end.

%% Tries each RPO block not in `done-j` as a bypassable string-byte join; returns `(updated-fn . jname)` or nil.
% local
% -spec xa_air_opt_sb_try_rpo(any(), any(), list(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_sb_try_rpo(Fn, Rpo, Blocks, Blkidx, PredsM, PredCnt, Idom, DefM, Valtbl, DoneJ) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> nil;
        false ->
            J = al_car(Rpo),
            Jnm = xa_air_blk_name(al_at(Blocks, J)),
            Plan = case maps:is_key(Jnm, DoneJ) of
                true -> nil;
                false -> xa_air_opt_sb_plan_join(J, Blocks, Blkidx, PredCnt, Idom, DefM, Valtbl)
            end,
            case (Plan =:= nil orelse Plan =:= []) of
                true -> xa_air_opt_sb_try_rpo(Fn, al_cdr(Rpo), Blocks, Blkidx, PredsM, PredCnt, Idom, DefM, Valtbl, DoneJ);
                false ->
                    Edges = xa_air_opt_sb_find_edges(Blocks, 0, al_len(Blocks), Plan, Blkidx, PredsM, Idom, DefM, Valtbl, nil),
                    case (Edges =:= nil orelse Edges =:= []) of
                        true -> xa_air_opt_sb_try_rpo(Fn, al_cdr(Rpo), Blocks, Blkidx, PredsM, PredCnt, Idom, DefM, Valtbl, DoneJ);
                        false -> al_cons(xa_air_opt_sb_apply(Fn, Plan, Edges), Jnm)
                    end
            end
    end.

%% Bounded driver (up to `rem` distinct joins per function; `done-j` prevents re-matching cold fallback edges).
% local
% -spec xa_air_opt_sb_rounds(any(), integer(), any()) -> any().
xa_air_opt_sb_rounds(Fn, Rem, DoneJ) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Blkidx = xa_air_fn_blkidx(Fn),
    case ((Rem =< 0) orelse
        (Nb < 5) orelse
        (Blkidx =:= nil orelse Blkidx =:= []) orelse
        al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb)) orelse
        al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, Nb, nil), Blocks))) of
        true -> Fn;
        false ->
            Pri = xa_air_opt_blks_pri(Blocks, Blkidx),
            PredCnt = xa_air_opt_l_dp_pred_counts(Blocks, 0, Nb, Blkidx, #{}),
            Res = xa_air_opt_sb_try_rpo(
                Fn,
                al_nth(1, Pri),
                Blocks,
                Blkidx,
                al_nth(0, Pri),
                PredCnt,
                al_nth(2, Pri),
                xa_air_opt_sb_defs_bs(Blocks, 0, Nb, #{}),
                xa_air_fn_valtbl(Fn),
                DoneJ
            ),
            case (Res =:= nil orelse Res =:= []) of
                true -> Fn;
                false -> xa_air_opt_sb_rounds(al_car(Res), al_wrap((Rem - 1)), al_put(DoneJ, al_cdr(Res), true))
            end
    end.

%% Public `-O2` zero-trampoline post-join immutable string-byte bypass pass for `loop-opt` functions.
xa_air_opt_l_str_bypass_fn(Fn) ->
    Attrs = xa_air_fn_attrs(Fn),
    case ((not al_truthy(xa_air_opt_licm_tag_p(Attrs, "loop-opt"))) orelse
        al_truthy(xa_air_v_has_attr_p(Attrs, "wproof-body"))) of
        true -> Fn;
        false -> xa_air_opt_sb_rounds(Fn, 4, #{})
    end.

%% True when any function in `fns` contains an AIR-H `h.str.len` or `h.fx.sub` instruction (fast skip on AIR-L modules).
% local
xa_air_ipa_hrel_any_h_p(Fns) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false ->
            Blks = xa_air_fn_blocks(al_car(Fns)),
            Nb = al_len(Blks),
            case al_truthy(xa_air_ipa_hrel_any_blks(Blks, 0, Nb)) of
                true -> true;
                false -> xa_air_ipa_hrel_any_h_p(al_cdr(Fns))
            end
    end.

%% Returns true if any block in `blks[b..nb)` contains an AIR-H opcode eligible for `hrel` IPA.
% local
% -spec xa_air_ipa_hrel_any_blks(any(), integer(), integer()) -> any().
xa_air_ipa_hrel_any_blks(Blks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Is = xa_air_blk_insts(al_at(Blks, B)),
            case al_truthy(xa_air_ipa_hrel_any_is(Is, 0, al_len(Is))) of
                true -> true;
                false -> xa_air_ipa_hrel_any_blks(Blks, al_wrap((B + 1)), Nb)
            end
    end.

%% Scans one instruction vector for `h.fx.*`, `h.str.len`, or `h.refine` opcodes.
% local
% -spec xa_air_ipa_hrel_any_is(any(), integer(), integer()) -> any().
xa_air_ipa_hrel_any_is(Is, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Op = al_str(xa_air_inst_op(al_at(Is, I))),
            case ((Op =:= "h.str.len") orelse (Op =:= "h.fx.sub")) of
                true -> true;
                false -> xa_air_ipa_hrel_any_is(Is, al_wrap((I + 1)), N)
            end
    end.

%% Map AIR-H fixnum comparison opcode to AIR-L equivalent for `xa-air-ipa-lr-edge-rm`, else nil.
% local
xa_air_ipa_hrel_cmp(Op) ->
    case (Op =:= "h.fx.gt") of
        true -> "l.gt";
        false -> case (Op =:= "h.fx.ge") of
            true -> "l.ge";
            false -> case (Op =:= "h.fx.lt") of
                true -> "l.lt";
                false -> case (Op =:= "h.fx.le") of
                    true -> "l.le";
                    false -> case (Op =:= "h.fx.eq") of
                        true -> "l.eq";
                        false -> case (Op =:= "h.fx.ne") of
                            true -> "l.ne";
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Range-only argument merger for AIR-H IPA (never touches `plen`, avoiding spurious length-change flags).
% local
% -spec xa_air_ipa_hrel_merge_args(any(), any(), any(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_ipa_hrel_merge_args(Tgt, BlkEdgeP, Args, Ps, Idx, Vrm, Nprng, WidenP, Chg) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(Nprng, Chg);
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            Pty = al_str(xa_air_v_param_type(P)),
            Pfs = xa_air_v_param_facts(P),
            K = (Tgt ++ ":" ++ al_str(Idx)),
            HasA = (is_list(Args) andalso Args =/= []),
            A = case al_truthy(HasA) of
                true -> al_car(Args);
                false -> nil
            end,
            SelfId = case al_truthy(BlkEdgeP) of
                true ->
                    case al_truthy(HasA) of
                        true ->
                            ((xa_air_v_op_tag(A) =:= var) andalso (xa_air_v_op_arg1(A) =:= Pn));
                        false -> nil
                    end;
                false -> nil
            end,
            OldR = maps:get(K, Nprng, nil),
            NewR = case al_truthy(SelfId) of
                true -> OldR;
                false -> case ((Pty =:= "val") andalso
                    (al_truthy(BlkEdgeP) orelse al_truthy(xa_air_v_has_fact_p(Pfs, "fix")))) of
                    true -> xa_air_ipa_lr_rng_join(
                        OldR,
                        case al_truthy(HasA) of
                            true -> xa_air_ipa_lr_val_rng(A, Vrm);
                            false -> top
                        end,
                        WidenP
                    );
                    false -> top
                end
            end,
            RChg = (not (OldR =:= NewR)),
            xa_air_ipa_hrel_merge_args(
                Tgt,
                BlkEdgeP,
                case al_truthy(HasA) of
                    true -> al_cdr(Args);
                    false -> nil
                end,
                al_cdr(Ps),
                al_wrap((Idx + 1)),
                Vrm,
                case al_truthy(RChg) of
                    true -> al_put(Nprng, K, NewR);
                    false -> Nprng
                end,
                WidenP,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> RChg end
            )
    end.

%% Merges call-site arguments into candidate `tgt`'s parameter range map during AIR-H IPA.
% local
xa_air_ipa_hrel_merge_site(Tgt, Args, Cands, Vrm, Nprng, WidenP, Chg) ->
    Cfn = maps:get(Tgt, Cands, nil),
    R1 = case (Cfn =:= nil orelse Cfn =:= []) of
        true -> al_cons(Nprng, Chg);
        false -> xa_air_ipa_hrel_merge_args(Tgt, nil, Args, xa_air_fn_params(Cfn), 0, Vrm, Nprng, WidenP, Chg)
    end,
    Pt = xa_air_wproof_partner(Tgt),
    Pfn = case (Pt =:= nil orelse Pt =:= []) of
        true -> nil;
        false -> maps:get(Pt, Cands, nil)
    end,
    case (Pfn =:= nil orelse Pfn =:= []) of
        true -> R1;
        false ->
            xa_air_ipa_hrel_merge_args(
                Pt,
                nil,
                Args,
                xa_air_fn_params(Pfn),
                0,
                Vrm,
                al_car(R1),
                WidenP,
                al_cdr(R1)
            )
    end.

%% Transfer one AIR-H block's instructions for relational `len-sub` + interval IPA.
% local
% -spec xa_air_ipa_hrel_insts(any(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_ipa_hrel_insts(Insts, I, N, Valtbl, Cands, Vrm, St, Cm, Nprng, Nrel, WidenP, Chg) ->
    case (I >= N) of
        true -> [Vrm, St, Cm, Nprng, Nrel, Chg];
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            One = ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))),
            D0 = case al_truthy(One) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            IsCall = (((Op =:= "call") orelse (Op =:= "call.u")) andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')),
            Tgt = case al_truthy(IsCall) of
                true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                false -> nil
            end,
            Mr = case (Tgt =:= nil orelse Tgt =:= []) of
                true -> al_cons(Nprng, Chg);
                false -> xa_air_ipa_hrel_merge_site(Tgt, al_cdr(Args), Cands, Vrm, Nprng, WidenP, Chg)
            end,
            Lr = case (Tgt =:= nil orelse Tgt =:= []) of
                true -> al_cons(Nrel, al_cdr(Mr));
                false -> xa_air_ipa_lsub_site(Tgt, al_cdr(Args), Cands, St, Nrel, al_cdr(Mr))
            end,
            Rtn = case ((Op =:= "call.rt") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                false -> ""
            end,
            PvlenP = case (Rtn =:= "rt_b_i32_vec_len") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (Rtn =:= "rt_b_i64_vec_len") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (Rtn =:= "rt_b_u8_vec_len") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (Rtn =:= "rt_b_f64_vec_len") of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case (Rtn =:= "rt_b_f32_vec_len") of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    case (Rtn =:= "rt_b_len") of
                                                        true ->
                                                            case al_pairp(al_cdr(Args)) of
                                                                true ->
                                                                    case (xa_air_v_op_tag(al_nth(1, Args)) =:= var) of
                                                                        true ->
                                                                            begin
                                                                                Fs = xa_air_v_val_facts(xa_air_v_op_arg1(al_nth(1, Args)), Valtbl),
                                                                                case xa_air_opt_licm_str_kind_p(Fs) of
                                                                                    AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                                                    _ ->
                                                                                        xa_air_opt_licm_pvec_kind_p(Fs)
                                                                                end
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
            end,
            CtzP = ((Rtn =:= "rt_b_i64_ctz") orelse
                (Rtn =:= "rt_b_i64_clz") orelse
                (Rtn =:= "rt_b_i64_popcnt") orelse
                (Rtn =:= "rt_b_u64_ctz") orelse
                (Rtn =:= "rt_b_u64_clz") orelse
                (Rtn =:= "rt_b_u64_popcnt")),
            Vrm1 = case (not al_truthy(One)) of
                true -> Vrm;
                false -> case ((Op =:= "h.const") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= 'imm-i')) of
                    true -> K = xa_air_v_op_arg1(al_car(Args)),
                    case (al_truthy(xa_air_opt_kb_word_p(K)) andalso
                        (K >= -1152921504606846976) andalso
                        (K =< 1152921504606846975)) of
                        true -> al_put(Vrm, D0, al_cons(K, K));
                        false -> Vrm
                    end;
                    false -> case ((Op =:= "h.str.len") orelse al_truthy(PvlenP)) of
                        true -> al_put(Vrm, D0, al_cons(0, 1152921504606846975));
                        false -> case al_truthy(CtzP) of
                            true -> al_put(Vrm, D0, al_cons(0, 64));
                            false -> case (Rtn =:= "rt_b_i32_vec_ref") of
                                true -> al_put(Vrm, D0, al_cons(-2147483648, 2147483647));
                                false -> case ((Rtn =:= "rt_b_u8_vec_ref") orelse
                                    (Rtn =:= "rt_b_char_code_at") orelse
                                    (Rtn =:= "rt_b_bytes_u8_at")) of
                                    true -> al_put(Vrm, D0, al_cons(0, 255));
                                    false -> case (Rtn =:= "rt_b_bytes_u16_at") of
                                        true -> al_put(Vrm, D0, al_cons(0, 65535));
                                        false -> case (Rtn =:= "rt_b_bytes_u32_at") of
                                            true -> al_put(Vrm, D0, al_cons(0, 4294967295));
                                            false -> case ((Op =:= "h.refine") andalso (is_list(Args) andalso Args =/= [])) of
                                                true -> R = xa_air_ipa_lr_val_rng(al_car(Args), Vrm),
                                                case ((R =:= bot) orelse (is_list(R) andalso R =/= [])) of
                                                    true -> al_put(Vrm, D0, R);
                                                    false -> Vrm
                                                end;
                                                false -> case (((Op =:= "h.fx.add") orelse (Op =:= "h.fx.sub")) andalso
                                                    (is_list(Args) andalso Args =/= []) andalso
                                                    al_pairp(al_cdr(Args))) of
                                                    true -> Ra = xa_air_ipa_lr_val_rng(al_nth(0, Args), Vrm),
                                                    Rb = xa_air_ipa_lr_val_rng(al_nth(1, Args), Vrm),
                                                    case ((Ra =:= bot) orelse (Rb =:= bot)) of
                                                        true -> al_put(Vrm, D0, bot);
                                                        false -> case ((is_list(Ra) andalso Ra =/= []) andalso
                                                            (is_list(Rb) andalso Rb =/= []) andalso
                                                            (not al_null(al_car(Ra))) andalso
                                                            (not al_null(al_cdr(Ra))) andalso
                                                            (not al_null(al_car(Rb))) andalso
                                                            (not al_null(al_cdr(Rb)))) of
                                                            true -> Sp = (Op =:= "h.fx.sub"),
                                                            Lo0 = case al_truthy(Sp) of
                                                                true -> (al_car(Ra) - al_cdr(Rb));
                                                                false -> (al_car(Ra) + al_car(Rb))
                                                            end,
                                                            Hi0 = case al_truthy(Sp) of
                                                                true -> (al_cdr(Ra) - al_car(Rb));
                                                                false -> (al_cdr(Ra) + al_cdr(Rb))
                                                            end,
                                                            case ((Lo0 >= -1152921504606846976) andalso (Hi0 =< 1152921504606846975)) of
                                                                true -> al_put(Vrm, D0, al_cons(Lo0, Hi0));
                                                                false -> Vrm
                                                            end;
                                                            false -> Vrm
                                                        end
                                                    end;
                                                    false -> case ((Op =:= "h.fx.shr") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                        true -> Ra_1 = xa_air_ipa_lr_val_rng(al_nth(0, Args), Vrm),
                                                        Rb_1 = xa_air_ipa_lr_val_rng(al_nth(1, Args), Vrm),
                                                        case ((Ra_1 =:= bot) orelse (Rb_1 =:= bot)) of
                                                            true -> al_put(Vrm, D0, bot);
                                                            false -> case ((is_list(Ra_1) andalso Ra_1 =/= []) andalso
                                                                (is_list(Rb_1) andalso Rb_1 =/= []) andalso
                                                                (not al_null(al_car(Rb_1))) andalso
                                                                (al_car(Rb_1) =:= al_cdr(Rb_1)) andalso
                                                                (al_car(Rb_1) >= 0) andalso
                                                                (al_car(Rb_1) =< 60)) of
                                                                true -> Lo0_1 = case al_null(al_car(Ra_1)) of
                                                                    true -> nil;
                                                                    false -> xa_air_dp_sar_exact(al_car(Ra_1), al_car(Rb_1))
                                                                end,
                                                                Hi0_1 = case al_null(al_cdr(Ra_1)) of
                                                                    true -> nil;
                                                                    false -> xa_air_dp_sar_exact(al_cdr(Ra_1), al_car(Rb_1))
                                                                end,
                                                                case al_truthy(xa_air_ipa_lr_rng_ok_p(Lo0_1, Hi0_1)) of
                                                                    true -> al_put(Vrm, D0, al_cons(Lo0_1, Hi0_1));
                                                                    false -> Vrm
                                                                end;
                                                                false -> Vrm
                                                            end
                                                        end;
                                                        false -> case ((Op =:= "h.fx.and") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                            true -> R0 = xa_air_ipa_lr_val_rng(al_nth(0, Args), Vrm),
                                                            R1 = xa_air_ipa_lr_val_rng(al_nth(1, Args), Vrm),
                                                            Nn0 = ((is_list(R0) andalso R0 =/= []) andalso (not al_null(al_car(R0))) andalso (al_car(R0) >= 0)),
                                                            Nn1 = ((is_list(R1) andalso R1 =/= []) andalso (not al_null(al_car(R1))) andalso (al_car(R1) >= 0)),
                                                            Hi0_2 = case (al_truthy(Nn0) andalso (not al_null(al_cdr(R0)))) of
                                                                true -> al_cdr(R0);
                                                                false -> nil
                                                            end,
                                                            Hi1 = case (al_truthy(Nn1) andalso (not al_null(al_cdr(R1)))) of
                                                                true -> al_cdr(R1);
                                                                false -> nil
                                                            end,
                                                            Nhi = case ((not (Hi0_2 =:= nil orelse Hi0_2 =:= [])) andalso (not (Hi1 =:= nil orelse Hi1 =:= []))) of
                                                                true -> case (Hi0_2 < Hi1) of
                                                                    true -> Hi0_2;
                                                                    false -> Hi1
                                                                end;
                                                                false -> case (not (Hi0_2 =:= nil orelse Hi0_2 =:= [])) of
                                                                    true -> Hi0_2;
                                                                    false -> Hi1
                                                                end
                                                            end,
                                                            case (al_truthy(Nn0) orelse al_truthy(Nn1)) of
                                                                true -> al_put(Vrm, D0, al_cons(0, Nhi));
                                                                false -> Vrm
                                                            end;
                                                            false -> Vrm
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
            end,
            St1 = case (not al_truthy(One)) of
                true -> St;
                false -> case ((Op =:= "h.str.len") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                    true -> al_put(St, ("lbv:" ++ D0), al_cons(xa_air_opt_dp_ref_get(xa_air_v_op_arg1(al_car(Args)), St), 0));
                    false -> case (al_truthy(PvlenP) andalso
                        al_pairp(al_cdr(Args)) andalso
                        (xa_air_v_op_tag(al_nth(1, Args)) =:= var)) of
                        true -> al_put(St, ("lbv:" ++ D0), al_cons(xa_air_opt_dp_ref_get(xa_air_v_op_arg1(al_nth(1, Args)), St), 0));
                        false -> case ((Op =:= "h.refine") andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                            true -> Av = xa_air_v_op_arg1(al_car(Args)),
                            S1 = al_put(St, ("ref:" ++ D0), xa_air_opt_dp_ref_get(Av, St)),
                            Lb = maps:get(("lbv:" ++ Av), St, nil),
                            case (Lb =:= nil orelse Lb =:= []) of
                                true -> S1;
                                false -> al_put(S1, ("lbv:" ++ D0), Lb)
                            end;
                            false -> case ((Op =:= "h.fx.sub") andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_pairp(al_cdr(Args)) andalso
                                (xa_air_v_op_tag(al_nth(0, Args)) =:= var)) of
                                true -> Lb_1 = maps:get(("lbv:" ++ xa_air_v_op_arg1(al_nth(0, Args))), St, nil),
                                Ra_2 = xa_air_ipa_lr_val_rng(al_nth(0, Args), Vrm),
                                Rb_2 = xa_air_ipa_lr_val_rng(al_nth(1, Args), Vrm),
                                K_1 = case ((is_list(Rb_2) andalso Rb_2 =/= []) andalso
                                    (not al_null(al_car(Rb_2))) andalso
                                    (al_car(Rb_2) =:= al_cdr(Rb_2))) of
                                    true -> al_car(Rb_2);
                                    false -> nil
                                end,
                                NoWrap = ((not (K_1 =:= nil orelse K_1 =:= [])) andalso
                                    (is_list(Ra_2) andalso Ra_2 =/= []) andalso
                                    (not al_null(al_car(Ra_2))) andalso
                                    ((al_car(Ra_2) - K_1) >= -1152921504606846976) andalso
                                    ((K_1 >= 0) orelse
                                        ((not al_null(al_cdr(Ra_2))) andalso ((al_cdr(Ra_2) - K_1) =< 1152921504606846975)))),
                                case ((is_list(Lb_1) andalso Lb_1 =/= []) andalso
                                    al_truthy(NoWrap) andalso
                                    ((al_cdr(Lb_1) + K_1) >= 0) andalso
                                    ((al_cdr(Lb_1) + K_1) =< 64)) of
                                    true -> al_put(St, ("lbv:" ++ D0), al_cons(al_car(Lb_1), (al_cdr(Lb_1) + K_1)));
                                    false -> St
                                end;
                                false -> St
                            end
                        end
                    end
                end
            end,
            Cop = case (al_truthy(One) andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                true -> xa_air_ipa_hrel_cmp(Op);
                false -> nil
            end,
            Cm1 = case (Cop =:= nil orelse Cop =:= []) of
                true -> Cm;
                false -> al_put(Cm, D0, [Cop, al_nth(0, Args), al_nth(1, Args)])
            end,
            xa_air_ipa_hrel_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Cands,
                Vrm1,
                St1,
                Cm1,
                al_car(Mr),
                al_car(Lr),
                WidenP,
                al_cdr(Lr)
            )
    end.

%% Push one block-ref edge for AIR-H relational + interval IPA (back-edges to `b=0` merge into `nprng`/`nrel` too!).
% local
xa_air_ipa_hrel_push(Nm, Op, Blkidx, Blks, Cands, Vrm, St, Nprng, Nbrng, Nrel, Pst, WidenP, Chg) ->
    case (not (xa_air_v_op_tag(Op) =:= 'blk-ref')) of
        true -> [Nprng, Nbrng, Nrel, Pst, Chg];
        false ->
            Tbn = al_str(xa_air_v_op_arg1(Op)),
            Tbi = maps:get(Tbn, Blkidx, nil),
            case (Tbi =:= nil orelse Tbi =:= []) of
                true -> [Nprng, Nbrng, Nrel, Pst, Chg];
                false ->
                    Ea = xa_air_v_op_arg2(Op),
                    Bps = xa_air_blk_params(al_at(Blks, Tbi)),
                    B0C = ((Tbi =:= 0) andalso maps:is_key(Nm, Cands)),
                    Mr = case al_truthy(B0C) of
                        true -> xa_air_ipa_hrel_merge_args(Nm, true, Ea, Bps, 0, Vrm, Nprng, WidenP, Chg);
                        false -> xa_air_ipa_hrel_merge_args((Nm ++ ":" ++ Tbn), true, Ea, Bps, 0, Vrm, Nbrng, WidenP, Chg)
                    end,
                    Lr = case al_truthy(B0C) of
                        true -> xa_air_ipa_lsub_site(Nm, Ea, Cands, St, Nrel, al_cdr(Mr));
                        false -> al_cons(Nrel, al_cdr(Mr))
                    end,
                    Old = maps:get(Tbi, Pst, nil),
                    Pst1 = case (Old =:= nil orelse Old =:= []) of
                        true -> al_put(Pst, Tbi, al_cons(Vrm, St));
                        false -> case (Old =:= multi) of
                            true -> Pst;
                            false -> al_put(Pst, Tbi, multi)
                        end
                    end,
                    [
                        case al_truthy(B0C) of
                            true -> al_car(Mr);
                            false -> Nprng
                        end,
                        case al_truthy(B0C) of
                            true -> Nbrng;
                            false -> al_car(Mr)
                        end,
                        al_car(Lr),
                        Pst1,
                        al_cdr(Lr)
                    ]
            end
    end.

%% Pushes every `sw-arm` and `default` target of an AIR-H `switch` terminator through `xa-air-ipa-hrel-push`.
% local
xa_air_ipa_hrel_push_sw(Ops, Nm, Blkidx, Blks, Cands, Vr1, St1, Np1, Nbrng, Nr1, Pst, WidenP, Ch1) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> [Np1, Nbrng, Nr1, Pst, Ch1];
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            Tgt = case (Tg =:= 'sw-arm') of
                true -> al_nth(2, Op);
                false -> case (Tg =:= 'blk-ref') of
                    true -> Op;
                    false -> nil
                end
            end,
            case (Tgt =:= nil orelse Tgt =:= []) of
                true ->
                    xa_air_ipa_hrel_push_sw(
                        al_cdr(Ops),
                        Nm,
                        Blkidx,
                        Blks,
                        Cands,
                        Vr1,
                        St1,
                        Np1,
                        Nbrng,
                        Nr1,
                        Pst,
                        WidenP,
                        Ch1
                    );
                false ->
                    E = xa_air_ipa_hrel_push(Nm, Tgt, Blkidx, Blks, Cands, Vr1, St1, Np1, Nbrng, Nr1, Pst, WidenP, Ch1),
                    xa_air_ipa_hrel_push_sw(
                        al_cdr(Ops),
                        Nm,
                        Blkidx,
                        Blks,
                        Cands,
                        Vr1,
                        St1,
                        al_nth(0, E),
                        al_nth(1, E),
                        al_nth(2, E),
                        al_nth(3, E),
                        WidenP,
                        al_nth(4, E)
                    )
            end
    end.

%% Transfer one AIR-H function in RPO during one IPA round.
% local
xa_air_ipa_hrel_rpo(Fn, Rpo, Pi, Cands, Prng, Brng, RelM, Pst, Ex, Nprng, Nbrng, Nrel, WidenP, Chg) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [Nprng, Nbrng, Nrel, Chg];
        false ->
            B = al_car(Rpo),
            Nm = al_str(xa_air_fn_name(Fn)),
            Blks = xa_air_fn_blocks(Fn),
            Blk = al_at(Blks, B),
            Bn = al_str(xa_air_blk_name(Blk)),
            Idom = al_nth(1, Pi),
            BeM = al_nth(2, Pi),
            It = al_nth(3, Pi),
            IsBe = maps:is_key(B, BeM),
            Bad = case xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    maps:is_key(Bn, It)
            end,
            P0 = maps:get(B, Pst, nil),
            Inh = case al_truthy(Bad) of
                true -> nil;
                false -> case ((not al_truthy(IsBe)) andalso (is_list(P0) andalso P0 =/= [])) of
                    true -> P0;
                    false -> case (B > 0) of
                        true -> D = maps:get(B, Idom, nil),
                        case (D =:= nil orelse D =:= []) of
                            true -> nil;
                            false -> maps:get(D, Ex, nil)
                        end;
                        false -> nil
                    end
                end
            end,
            V0 = case (is_list(Inh) andalso Inh =/= []) of
                true -> al_car(Inh);
                false -> #{}
            end,
            S0 = case (is_list(Inh) andalso Inh =/= []) of
                true -> al_cdr(Inh);
                false -> #{}
            end,
            V1 = case (B =:= 0) of
                true -> al_cdr(xa_air_ipa_lr_load_entry(
    Nm,
    (maps:is_key(Nm, Cands) andalso (not al_truthy(Bad))),
    xa_air_blk_params(Blk),
    0,
    #{},
    Prng,
    #{},
    V0
));
                false -> case al_truthy(IsBe) of
                    true -> al_cdr(xa_air_ipa_lr_load_bp(
    (Nm ++ ":" ++ (Bn ++ ":")),
    Bad,
    xa_air_blk_params(Blk),
    0,
    #{},
    Brng,
    #{},
    V0
));
                    false -> al_cdr(xa_air_ipa_lr_load_bp(
    (Nm ++ ":" ++ (Bn ++ ":")),
    Bad,
    xa_air_blk_params(Blk),
    0,
    #{},
    Nbrng,
    #{},
    V0
))
                end
            end,
            S1 = case ((B =:= 0) andalso maps:is_key(Nm, Cands) andalso (not al_truthy(Bad))) of
                true -> xa_air_ipa_lsub_seed_ps(Nm, xa_air_blk_params(Blk), 0, xa_air_blk_params(Blk), RelM, true, S0);
                false -> S0
            end,
            Ir = xa_air_ipa_hrel_insts(
                xa_air_blk_insts(Blk),
                0,
                al_len(xa_air_blk_insts(Blk)),
                xa_air_fn_valtbl(Fn),
                Cands,
                V1,
                S1,
                #{},
                Nprng,
                Nrel,
                WidenP,
                Chg
            ),
            Vr1 = al_nth(0, Ir),
            St1 = al_nth(1, Ir),
            Cm1 = al_nth(2, Ir),
            Np1 = al_nth(3, Ir),
            Nr1 = al_nth(4, Ir),
            Ch1 = al_nth(5, Ir),
            Ex1 = al_put(Ex, B, al_cons(Vr1, St1)),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            case ((Top =:= "br") andalso
                (is_list(Tas) andalso Tas =/= []) andalso
                al_pairp(al_cdr(Tas)) andalso
                al_pairp(al_cdr(al_cdr(Tas)))) of
                true -> Ci = case (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) of
                    true -> maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), Cm1, nil);
                    false -> nil
                end,
                Vt = xa_air_ipa_lr_edge_rm(Ci, true, Vr1, #{}),
                Vf = xa_air_ipa_lr_edge_rm(Ci, nil, Vr1, #{}),
                E1 = xa_air_ipa_hrel_push(
                    Nm,
                    al_nth(1, Tas),
                    xa_air_fn_blkidx(Fn),
                    Blks,
                    Cands,
                    Vt,
                    St1,
                    Np1,
                    Nbrng,
                    Nr1,
                    Pst,
                    WidenP,
                    Ch1
                ),
                E2 = xa_air_ipa_hrel_push(
                    Nm,
                    al_nth(2, Tas),
                    xa_air_fn_blkidx(Fn),
                    Blks,
                    Cands,
                    Vf,
                    St1,
                    al_nth(0, E1),
                    al_nth(1, E1),
                    al_nth(2, E1),
                    al_nth(3, E1),
                    WidenP,
                    al_nth(4, E1)
                ),
                xa_air_ipa_hrel_rpo(
                    Fn,
                    al_cdr(Rpo),
                    Pi,
                    Cands,
                    Prng,
                    Brng,
                    RelM,
                    al_nth(3, E2),
                    Ex1,
                    al_nth(0, E2),
                    al_nth(1, E2),
                    al_nth(2, E2),
                    WidenP,
                    al_nth(4, E2)
                );
                false -> case ((Top =:= "jump") andalso (is_list(Tas) andalso Tas =/= [])) of
                    true -> E1_1 = xa_air_ipa_hrel_push(
                        Nm,
                        al_nth(0, Tas),
                        xa_air_fn_blkidx(Fn),
                        Blks,
                        Cands,
                        Vr1,
                        St1,
                        Np1,
                        Nbrng,
                        Nr1,
                        Pst,
                        WidenP,
                        Ch1
                    ),
                    xa_air_ipa_hrel_rpo(
                        Fn,
                        al_cdr(Rpo),
                        Pi,
                        Cands,
                        Prng,
                        Brng,
                        RelM,
                        al_nth(3, E1_1),
                        Ex1,
                        al_nth(0, E1_1),
                        al_nth(1, E1_1),
                        al_nth(2, E1_1),
                        WidenP,
                        al_nth(4, E1_1)
                    );
                    false -> case ((Top =:= "switch") andalso (is_list(Tas) andalso Tas =/= [])) of
                        true -> E1_2 = xa_air_ipa_hrel_push_sw(
                            al_cdr(Tas),
                            Nm,
                            xa_air_fn_blkidx(Fn),
                            Blks,
                            Cands,
                            Vr1,
                            St1,
                            Np1,
                            Nbrng,
                            Nr1,
                            Pst,
                            WidenP,
                            Ch1
                        ),
                        xa_air_ipa_hrel_rpo(
                            Fn,
                            al_cdr(Rpo),
                            Pi,
                            Cands,
                            Prng,
                            Brng,
                            RelM,
                            al_nth(3, E1_2),
                            Ex1,
                            al_nth(0, E1_2),
                            al_nth(1, E1_2),
                            al_nth(2, E1_2),
                            WidenP,
                            al_nth(4, E1_2)
                        );
                        false -> case (((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) andalso
                            (is_list(Tas) andalso Tas =/= []) andalso
                            (xa_air_v_op_tag(al_car(Tas)) =:= 'imm-sym')) of
                            true -> Tgt = al_str(xa_air_v_op_arg1(al_car(Tas))),
                            Mr = xa_air_ipa_hrel_merge_site(Tgt, al_cdr(Tas), Cands, Vr1, Np1, WidenP, Ch1),
                            Lr = xa_air_ipa_lsub_site(Tgt, al_cdr(Tas), Cands, St1, Nr1, al_cdr(Mr)),
                            xa_air_ipa_hrel_rpo(
                                Fn,
                                al_cdr(Rpo),
                                Pi,
                                Cands,
                                Prng,
                                Brng,
                                RelM,
                                Pst,
                                Ex1,
                                al_car(Mr),
                                Nbrng,
                                al_car(Lr),
                                WidenP,
                                al_cdr(Lr)
                            );
                            false -> xa_air_ipa_hrel_rpo(
                                Fn,
                                al_cdr(Rpo),
                                Pi,
                                Cands,
                                Prng,
                                Brng,
                                RelM,
                                Pst,
                                Ex1,
                                Np1,
                                Nbrng,
                                Nr1,
                                WidenP,
                                Ch1
                            )
                        end
                    end
                end
            end
    end.

%% Runs one whole-module AIR-H relational and interval IPA transfer round across `fns`.
% local
xa_air_ipa_hrel_round(Fns, Pris, Cands, Prng, Brng, RelM, Nprng, Nbrng, Nrel, WidenP, Chg) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> [Nprng, Nbrng, Nrel, Chg];
        false ->
            Fn = al_car(Fns),
            Pi = maps:get(al_str(xa_air_fn_name(Fn)), Pris, nil),
            R = case (Pi =:= nil orelse Pi =:= []) of
                true -> [Nprng, Nbrng, Nrel, Chg];
                false ->
                    xa_air_ipa_hrel_rpo(
                        Fn,
                        al_nth(0, Pi),
                        Pi,
                        Cands,
                        Prng,
                        Brng,
                        RelM,
                        #{},
                        #{},
                        Nprng,
                        Nbrng,
                        Nrel,
                        WidenP,
                        Chg
                    )
            end,
            xa_air_ipa_hrel_round(
                al_cdr(Fns),
                Pris,
                Cands,
                Prng,
                Brng,
                RelM,
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R),
                WidenP,
                al_nth(3, R)
            )
    end.

%% Narrows converged AIR-H parameter and block-parameter intervals up to `rem` rounds.
% local
% -spec xa_air_ipa_hrel_narrow(any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_ipa_hrel_narrow(Fns, Pris, Cands, Prng, Brng, RelM, Rem) ->
    case (Rem =< 0) of
        true -> al_cons(Prng, RelM);
        false ->
            Nr = xa_air_ipa_hrel_round(Fns, Pris, Cands, Prng, Brng, RelM, #{}, #{}, RelM, nil, nil),
            Pr1 = xa_air_ipa_lr_narrow_inter(maps:keys(Prng), Prng, al_nth(0, Nr), #{}),
            Br1 = case (Pr1 =:= nil orelse Pr1 =:= []) of
                true -> nil;
                false -> xa_air_ipa_lr_narrow_inter(maps:keys(Brng), Brng, al_nth(1, Nr), #{})
            end,
            case ((Pr1 =:= nil orelse Pr1 =:= []) orelse (Br1 =:= nil orelse Br1 =:= [])) of
                true -> al_cons(#{}, RelM);
                false -> xa_air_ipa_hrel_narrow(Fns, Pris, Cands, Pr1, Br1, RelM, al_wrap((Rem - 1)))
            end
    end.

%% Iterates AIR-H relational and interval IPA to fixpoint (fail-closed at 36 rounds) then narrows.
% local
% -spec xa_air_ipa_hrel_fp(any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_ipa_hrel_fp(Fns, Pris, Cands, Prng, Brng, RelM, Rnd) ->
    case (Rnd >= 36) of
        true -> nil;
        false ->
            R = xa_air_ipa_hrel_round(Fns, Pris, Cands, Prng, Brng, RelM, Prng, Brng, RelM, (Rnd >= 12), nil),
            case al_truthy(al_nth(3, R)) of
                true -> xa_air_ipa_hrel_fp(Fns, Pris, Cands, al_nth(0, R), al_nth(1, R), al_nth(2, R), al_wrap((Rnd + 1)));
                false -> xa_air_ipa_hrel_narrow(Fns, Pris, Cands, al_nth(0, R), al_nth(1, R), al_nth(2, R), 8)
            end
    end.

%% Whole-module AIR-H relational `len(s) - K` + `(range lo hi)` IPA (returns `(prng . lsub)` or nil).
xa_air_ipa_hrel_mod(Fns, Data) ->
    case ((Fns =:= nil orelse Fns =:= []) orelse (not al_truthy(xa_air_ipa_hrel_any_h_p(Fns)))) of
        true -> nil;
        false ->
            Sc = xa_air_ipa2_scan_fns(Fns, xa_air_ipa2_scan_data(Data, #{}), #{}),
            Cands = xa_air_ipa2_build_cands(Fns, al_car(Sc), al_cdr(Sc), #{}),
            case (al_len(Cands) =:= 0) of
                true -> nil;
                false ->
                    Res = xa_air_ipa_hrel_fp(Fns, xa_air_ipa_lr_pris(Fns, #{}), Cands, #{}, #{}, #{}, 0),
                    case ((Res =:= nil orelse Res =:= []) orelse
                        ((al_len(al_car(Res)) =:= 0) andalso (al_len(al_cdr(Res)) =:= 0))) of
                        true -> nil;
                        false -> Res
                    end
            end
    end.

%% Intra-procedural AIR-L interval propagation for already-loop-converted candidate `fn` (`b0` params already stamped).
% local
% -spec xa_air_ipa_hrel_loop_fp(any(), any(), any(), any(), integer()) -> any().
xa_air_ipa_hrel_loop_fp(Fns, Pris, Blen, Brng, Rnd) ->
    case (Rnd >= 24) of
        true -> nil;
        false ->
            R = xa_air_ipa_lr_round(
                Fns,
                Pris,
                #{},
                #{},
                #{},
                #{},
                Blen,
                #{},
                Brng,
                #{},
                #{},
                #{},
                Blen,
                #{},
                Brng,
                #{},
                (Rnd >= 8),
                nil
            ),
            case al_truthy(al_nth(6, R)) of
                true -> xa_air_ipa_hrel_loop_fp(Fns, Pris, al_nth(2, R), al_nth(4, R), al_wrap((Rnd + 1)));
                false -> al_nth(4, xa_air_ipa_lr_narrow(Fns, Pris, #{}, #{}, #{}, #{}, al_nth(2, R), #{}, al_nth(4, R), #{}, 6))
            end
    end.

%% Stamps intra-procedural AIR-L loop-header parameter ranges onto an already-loop-converted candidate.
% local
xa_air_ipa_hrel_stamp_loops(Fn) ->
    Nm = al_str(xa_air_fn_name(Fn)),
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    Pris = xa_air_ipa_lr_pris([Fn], #{}),
    Pi = maps:get(Nm, Pris, nil),
    case ((Pi =:= nil orelse Pi =:= []) orelse (al_len(al_nth(2, Pi)) =:= 0)) of
        true -> Fn;
        false ->
            Brng = xa_air_ipa_hrel_loop_fp([Fn], Pris, #{}, #{}, 0),
            case ((Brng =:= nil orelse Brng =:= []) orelse (al_len(Brng) =:= 0)) of
                true -> Fn;
                false ->
                    Ed = xa_air_ipa_lr_stamp_blks(Nm, Blks, 1, Nb, true, al_nth(3, Pi), #{}, #{}, #{}, Brng, #{}),
                    case (al_len(Ed) =:= 0) of
                        true -> Fn;
                        false -> xa_air_opt_rebuild_fn(Fn, xa_air_opt_h_merge_blks(Blks, 0, Nb, Ed, nil))
                    end
            end
    end.

%% Apply converged AIR-H `(prng . lsub)` seeds under key `knm` (base fn name for `__pwf` twins) to AIR-L candidate `fn`.
xa_air_ipa_hrel_apply_one(Fn, Knm, Hrel) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    case ((Nb =:= 0) orelse (not al_truthy(xa_air_opt_loop_enabled_p(Fn)))) of
        true -> Fn;
        false ->
            B0 = al_at(Blks, 0),
            B0n = al_str(xa_air_blk_name(B0)),
            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
            case (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(B0), "handler")) orelse maps:is_key(B0n, It)) of
                true -> Fn;
                false ->
                    Prng = al_car(Hrel),
                    RelM = al_cdr(Hrel),
                    FpR = xa_air_ipa_lr_stamp_ps(xa_air_fn_params(Fn), Knm, 0, #{}, Prng, nil, nil),
                    BpR = xa_air_ipa_lr_stamp_ps(xa_air_blk_params(B0), Knm, 0, #{}, Prng, nil, nil),
                    Rseed = xa_air_ipa_lsub_seed_ps(Knm, al_car(BpR), 0, al_car(BpR), RelM, nil, #{}),
                    HasRel = (al_len(Rseed) > 0),
                    case ((not al_truthy(al_cdr(FpR))) andalso
                        (not al_truthy(al_cdr(BpR))) andalso
                        (not al_truthy(HasRel))) of
                        true -> Fn;
                        false ->
                            Nb0 = case al_truthy(al_cdr(BpR)) of
                                true ->
                                    xa_air_mk_blk(
                                        0,
                                        xa_air_blk_name(B0),
                                        al_car(BpR),
                                        xa_air_blk_insts(B0),
                                        xa_air_blk_term(B0),
                                        xa_air_blk_attrs(B0)
                                    );
                                false -> B0
                            end,
                            Nblks = case al_truthy(al_cdr(BpR)) of
                                true -> xa_air_opt_h_merge_blks(Blks, 0, Nb, al_put(#{}, 0, Nb0), nil);
                                false -> Blks
                            end,
                            Fn1 = case (al_truthy(al_cdr(FpR)) orelse al_truthy(al_cdr(BpR))) of
                                true ->
                                    xa_air_opt_rebuild_fn(
                                        xa_air_mk_fn(
                                            xa_air_fn_name(Fn),
                                            al_car(FpR),
                                            xa_air_fn_rets(Fn),
                                            xa_air_fn_effects(Fn),
                                            xa_air_fn_caps(Fn),
                                            Nblks,
                                            #{},
                                            nil,
                                            #{},
                                            xa_air_fn_attrs(Fn)
                                        ),
                                        Nblks
                                    );
                                false -> Fn
                            end,
                            Fn2 = case (Nb > 1) of
                                true -> xa_air_ipa_hrel_stamp_loops(Fn1);
                                false -> Fn1
                            end,
                            case al_truthy(HasRel) of
                                true -> xa_air_opt_licm_fn(xa_air_opt_l_dom_prop_core_rel(xa_air_opt_l_sr(Fn2), Rseed));
                                false -> case (al_truthy(al_cdr(FpR)) orelse al_truthy(al_cdr(BpR))) of
                                    true -> xa_air_opt_licm_fn(xa_air_opt_l_dom_prop_core(xa_air_opt_l_sr(Fn2)));
                                    false -> Fn2
                                end
                            end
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

al_eq(A, B) -> A =:= B.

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

