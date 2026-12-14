% [Alien pure view (erlang) | 205 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_opt_lv_u_rel/2, xa_air_opt_lv_u_xside/3, xa_air_opt_lv_u_guard/2, xa_air_opt_lv_u_disj_p/3, xa_air_opt_lv_u_rec/3, xa_air_opt_lv_u_iv/3, xa_air_opt_lv_u_res/3, xa_air_opt_lv_u_lenld_p/3, xa_air_opt_lv_u_class/3, xa_air_opt_lv_u_ws/3, xa_air_opt_lv_u_inst/4, xa_air_opt_lv_u_insts/5, xa_air_opt_lv_u_chk/3, xa_air_opt_lv_u_next/4, xa_air_opt_lv_u_bind/3, xa_air_opt_lv_u_args/4, xa_air_opt_lv_u_walk/6, xa_air_opt_lv_u_run/5, xa_air_opt_lv_u_hinv/5, xa_air_opt_lv_ev/6, xa_air_opt_lv_ev_var/6, xa_air_opt_lv_ev_ins/6, xa_air_opt_lv_ev_args/10, xa_air_opt_lv_ev_factor/3, xa_air_opt_lv_ev_op/10, xa_air_opt_lv_u_noflags/4, xa_air_opt_lv_sk/3, xa_air_opt_lv_sks/4, xa_air_opt_lv_small/1, xa_air_opt_lv_u_bkey/2, xa_air_opt_lv_u_bgroups/4, xa_air_opt_lv_u_bidx/7, xa_air_opt_lv_u_bconds/8, xa_air_opt_lv_u_ults/5, xa_air_opt_lv_u_wchks/5, xa_air_opt_lv_u_hoist/7, xa_air_opt_lv_cn/3, xa_air_opt_lv_cn_var/3, xa_air_opt_lv_cn_comb/3, xa_air_opt_lv_cn_sar/2, xa_air_opt_lv_m8_p/2, xa_air_opt_lv_bpos/3, xa_air_opt_lv_mem/2, xa_air_opt_lv_vt/5, xa_air_opt_lv_vt_op/5, xa_air_opt_lv_vt_eq/3, xa_air_opt_lv_vt_leaves/3, xa_air_opt_lv_slp_ents/3, xa_air_opt_lv_slp_min/2, xa_air_opt_lv_slp_lanes/6, xa_air_opt_lv_slp_trees/9, xa_air_opt_lv_slp_unwritten_p/3, xa_air_opt_lv_ms_same_p/5, xa_air_opt_lv_pair_plus_/3, xa_air_opt_lv_ms_x/7, xa_air_opt_lv_ms_alias/11, xa_air_opt_lv_ms_gpairs/3, xa_air_opt_lv_ms_trees/2, xa_air_opt_lv_ms_ld_p/2, xa_air_opt_lv_ms_early/3, xa_air_opt_lv_nn_scan/2, xa_air_opt_lv_ms_plan/8, xa_air_opt_lv_slp_idx_key/3, xa_air_opt_lv_slp_chk/4, xa_air_opt_lv_slp_st_chk_p/4, xa_air_opt_lv_mem_op_p/2, xa_air_opt_lv_slp_part/3, xa_air_opt_lv_slp_part_out/3, xa_air_opt_lv_slp_gbuild/5, xa_air_opt_lv_slp_plan/2, xa_air_opt_lv_sv_boff/7, xa_air_opt_lv_sv/8, xa_air_opt_lv_sv_op/8, xa_air_opt_lv_sv_fmsub/8, xa_air_opt_lv_sv_comm_p/5, xa_air_opt_lv_sv_rebc/6, xa_air_opt_lv_slp_keep/3, xa_air_opt_lv_uses_any_p/2, xa_air_opt_lv_put_ds/2, xa_air_opt_lv_slp_pre/9, xa_air_opt_lv_slp_groups/9, xa_air_opt_lv_slp_gk/10, xa_air_opt_lv_slp_stores/5, xa_air_opt_lv_u_addk/1, xa_air_opt_lv_u_fold_idx/5, xa_air_opt_lv_u_items/2, xa_air_opt_lv_u_fold/3, xa_air_opt_lv_u_body/8, xa_air_opt_lv_u_sink/2, xa_air_opt_lv_u_sink_names/2, xa_air_opt_lv_u_sink_scan/4, xa_air_opt_lv_u_sink_op_p/1, xa_air_opt_lv_u_sink_pick/4, xa_air_opt_lv_u_d1/5, xa_air_opt_lv_u_route/5, xa_air_opt_lv_u_routes/7, xa_air_opt_lv_u_rsel/8, xa_air_opt_lv_u_env_plus_/3, xa_air_opt_lv_u_pfx/7, xa_air_opt_lv_u_d2/8, xa_air_opt_lv_u_build/9, xa_air_opt_lv_slp_nn/6, xa_air_opt_lv_u_arm/15, xa_air_opt_lv_u_dual_names/3, xa_air_opt_lv_u_dual/10, xa_air_opt_lv_u_dual_asm/10, xa_air_opt_lv_mark_wfh/1, xa_air_opt_lv_u_has_w_p/1, xa_air_opt_lv_u_slp/9, xa_air_opt_lv_w4_plan/1, xa_air_opt_lv_w4_ety_p/2, xa_air_opt_lv_w4_ops_p/2, xa_air_opt_lv_w4_gs_p/2, xa_air_opt_lv_press_ok_p/6, xa_air_opt_lv_press/4, xa_air_opt_lv_press_gvn/6, xa_air_opt_lv_press_scan/7, xa_air_opt_lv_press_live_p/2, xa_air_opt_lv_press_use/6, xa_air_opt_lv_press_kill/2, xa_air_opt_lv_ps_set/3, xa_air_opt_lv_press_dnames/2, xa_air_opt_lv_press_defs/4, xa_air_opt_lv_press_ds/2, xa_air_opt_lv_press_of/5, xa_air_opt_lv_press_cls/1, xa_air_opt_lv_dv/4, xa_air_opt_lv_dv1/4, xa_air_opt_lv_dv2/4, xa_air_opt_lv_s_gbuild/8, xa_air_opt_lv_s_plan/4, xa_air_opt_lv_s_try/4, xa_air_opt_lv_u_facc_p/4, xa_air_opt_lv_u_try/3, xa_air_opt_loop_ffi_cold_p/2, xa_air_opt_loop_ffi_check/4, xa_air_opt_loop_ffi_checks/5, xa_air_opt_loop_ffi_fmap/2, xa_air_opt_loop_ffi_force/4, xa_air_opt_loop_ffi_conds/8, xa_air_opt_lv_id_fwd_p/3, xa_air_opt_lv_any_tramp_p/3, xa_air_opt_lv_id_tramps/8, xa_air_opt_lv_tramp_tgt/4, xa_air_opt_lv_tramp_res/3, xa_air_opt_lv_tramp_rw/5, xa_air_opt_lv_id_tramp_fn/1, xa_air_opt_lv_try_f64_red/4, xa_air_opt_lv_cache_sel_match_p/6, xa_air_opt_lv_fmm_cache_la_ok_p/5, xa_air_opt_lv_fmm_cidxs_ok_p/2]).

%% Normalized relation (rel . t-on-true) of a header comparison `cop` read as `A rel B` with A its first operand, or
%% its second when `swapped` (`(l.lt B A)` is `not (A <= B)`); nil for any other opcode.
xa_air_opt_lv_u_rel(Cop, Swapped) ->
    case (Cop =:= "l.lt") of
        true -> case al_truthy(Swapped) of
            true -> [le];
            false -> al_cons(lt, true)
        end;
        false -> case (Cop =:= "l.le") of
            true -> case al_truthy(Swapped) of
                true -> [lt];
                false -> al_cons(le, true)
            end;
            false -> case (Cop =:= "l.gt") of
                true -> case al_truthy(Swapped) of
                    true -> al_cons(lt, true);
                    false -> [le]
                end;
                false -> case (Cop =:= "l.ge") of
                    true -> case al_truthy(Swapped) of
                        true -> al_cons(le, true);
                        false -> [lt]
                    end;
                    false -> nil
                end
            end
        end
    end.

%% IV side of a guard operand.
xa_air_opt_lv_u_xside(A, H, Fx) ->
    Op = xa_air_opt_loop_def_op(A, Fx),
    Aa = case (Op =:= "l.add") of
        true -> xa_air_opt_loop_def_args(A, Fx);
        false -> nil
    end,
    C0 = case (xa_list_len(Aa) =:= 2) of
        true -> xa_air_opt_loop_imm(al_nth(1, Aa));
        false -> nil
    end,
    C1 = case (xa_list_len(Aa) =:= 2) of
        true -> xa_air_opt_loop_imm(al_nth(0, Aa));
        false -> nil
    end,
    Xc = case is_number(C0) of
        true -> al_cons(al_nth(0, Aa), C0);
        false -> case is_number(C1) of
            true -> al_cons(al_nth(1, Aa), C1);
            false -> al_cons(A, 0)
        end
    end,
    X = al_car(Xc),
    Hps = xa_air_blk_params(al_at(al_at(Fx, 0), H)),
    Xop = xa_air_opt_loop_def_op(X, Fx),
    Pv = case (not al_truthy(xa_air_opt_licm_var_p(X))) of
        true -> nil;
        false -> case (Xop =:= "l.val.bits") of
            true -> al_car(xa_air_opt_loop_def_args(X, Fx));
            false -> X
        end
    end,
    K = case al_truthy(xa_air_opt_licm_var_p(Pv)) of
        true -> xa_air_opt_loop_param_idx(Hps, al_nth(1, Pv), 0);
        false -> -1
    end,
    Pty = case (K < 0) of
        true -> nil;
        false -> al_nth(1, al_nth(K, Hps))
    end,
    Tagged = case (Pty =:= "val") of
        true ->
            case (Xop =:= "l.val.bits") of
                true ->
                    xa_air_opt_licm_tag_p(al_nth(2, al_nth(K, Hps)), "fix");
                false -> nil
            end;
        false -> nil
    end,
    C = al_cdr(Xc),
    case ((K >= 0) andalso
        (C >= 0) andalso
        (C < 1048576) andalso
        (al_truthy(Tagged) orelse ((Pty =:= "i64") andalso (not (Xop =:= "l.val.bits")))) andalso
        ((not al_truthy(Tagged)) orelse ((C band 7) =:= 0)) andalso
        (not al_truthy(xa_air_opt_loop_all_latches_inv_p(
            maps:get(H, al_at(Fx, 6), nil),
            xa_air_blk_name(al_at(al_at(Fx, 0), H)),
            al_nth(1, Pv),
            K,
            al_at(Fx, 0)
        )))) of
        true -> [K, al_nth(1, Pv), Tagged, C, X];
        false -> nil
    end.

%% Guard of a two-latch header `h`: #(t-ref e-ref pidx pname tagged c rel l-opnd x-opnd) where the main arm T runs
%% while `X + c REL L` (REL 'lt or 'le) holds and E is the remainder arm, or nil.
xa_air_opt_lv_u_guard(H, Fx) ->
    Term = xa_air_blk_term(al_at(al_at(Fx, 0), H)),
    Args = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    Ok = case (not (Term =:= nil orelse Term =:= [])) of
        true ->
            case (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "br") of
                true ->
                    case (xa_list_len(Args) =:= 3) of
                        true ->
                            case al_truthy(xa_air_opt_licm_var_p(al_nth(0, Args))) of
                                true ->
                                    case al_truthy(xa_air_opt_loop_ref_p(al_nth(1, Args))) of
                                        true ->
                                            case al_truthy(xa_air_opt_loop_ref_p(al_nth(2, Args))) of
                                                true ->
                                                    (xa_air_opt_loop_dblk(al_nth(1, al_nth(0, Args)), Fx) =:= H);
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
    Cop = case al_truthy(Ok) of
        true -> xa_air_opt_loop_def_op(al_nth(0, Args), Fx);
        false -> nil
    end,
    Ca = case al_truthy(Ok) of
        true -> xa_air_opt_loop_def_args(al_nth(0, Args), Fx);
        false -> nil
    end,
    S0 = case (xa_list_len(Ca) =:= 2) of
        true -> xa_air_opt_lv_u_xside(al_nth(0, Ca), H, Fx);
        false -> nil
    end,
    S1 = case ((S0 =:= nil orelse S0 =:= []) andalso (xa_list_len(Ca) =:= 2)) of
        true -> xa_air_opt_lv_u_xside(al_nth(1, Ca), H, Fx);
        false -> nil
    end,
    Rl = case (not (S0 =:= nil orelse S0 =:= [])) of
        true -> xa_air_opt_lv_u_rel(Cop, nil);
        false -> case (not (S1 =:= nil orelse S1 =:= [])) of
            true -> xa_air_opt_lv_u_rel(Cop, true);
            false -> nil
        end
    end,
    Xs = case (S0 =:= nil orelse S0 =:= []) of
        true -> S1;
        false -> S0
    end,
    case (Rl =:= nil orelse Rl =:= []) of
        true -> nil;
        false ->
            al_vec([
                al_nth(case al_truthy(al_cdr(Rl)) of
                    true -> 1;
                    false -> 2
                end, Args),
                al_nth(case al_truthy(al_cdr(Rl)) of
                    true -> 2;
                    false -> 1
                end, Args),
                al_nth(0, Xs),
                al_nth(1, Xs),
                al_nth(2, Xs),
                al_nth(3, Xs),
                al_car(Rl),
                case (S0 =:= nil orelse S0 =:= []) of
                    true -> al_nth(0, Ca);
                    false -> al_nth(1, Ca)
                end,
                al_nth(4, Xs)
            ])
    end.

%% True when no block of `bids` other than `h` lies in the block-id map `other`.
% -spec xa_air_opt_lv_u_disj_p(any(), integer(), any()) -> any().
xa_air_opt_lv_u_disj_p(Bids, H, Other) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> true;
        false -> case ((not (al_car(Bids) =:= H)) andalso maps:is_key(al_car(Bids), Other)) of
            true -> nil;
            false -> xa_air_opt_lv_u_disj_p(al_cdr(Bids), H, Other)
        end
    end.

%% Virtual canonical loop #(h body bids latch pre hname la pa) of the main arm of two-latch header `h` with guard.
xa_air_opt_lv_u_rec(H, G, Fx) ->
    Blocks = al_at(Fx, 0),
    PredsM = al_at(Fx, 3),
    Latches = maps:get(H, al_at(Fx, 6), nil),
    Ti = maps:get(al_nth(1, al_at(G, 0)), al_at(Fx, 1), nil),
    Ei = maps:get(al_nth(1, al_at(G, 1)), al_at(Fx, 1), nil),
    Two = ((is_list(Latches) andalso Latches =/= []) andalso
        al_pairp(al_cdr(Latches)) andalso
        al_null(al_cdr(al_cdr(Latches))) andalso
        is_number(Ti) andalso
        is_number(Ei)),
    B1 = case al_truthy(Two) of
        true -> xa_air_opt_licm_body_wl([al_car(Latches)], al_put(#{}, H, true), PredsM, al_at(Fx, 7));
        false -> nil
    end,
    B2 = case al_truthy(Two) of
        true -> xa_air_opt_licm_body_wl([al_nth(1, Latches)], al_put(#{}, H, true), PredsM, al_at(Fx, 7));
        false -> nil
    end,
    M1 = case al_truthy(Two) of
        true ->
            (maps:is_key(Ti, B1) andalso
                (not maps:is_key(Ei, B1)) andalso
                maps:is_key(Ei, B2) andalso
                (not maps:is_key(Ti, B2)));
        false -> nil
    end,
    M2 = case al_truthy(Two) of
        true ->
            (maps:is_key(Ti, B2) andalso
                (not maps:is_key(Ei, B2)) andalso
                maps:is_key(Ei, B1) andalso
                (not maps:is_key(Ti, B1)));
        false -> nil
    end,
    Bm = case al_truthy(M1) of
        true -> B1;
        false -> case al_truthy(M2) of
            true -> B2;
            false -> nil
        end
    end,
    Bo = case al_truthy(M1) of
        true -> B2;
        false -> B1
    end,
    Bids = case (Bm =:= nil orelse Bm =:= []) of
        true -> nil;
        false -> xa_air_opt_licm_body_order(al_at(Fx, 4), Bm, nil)
    end,
    Outs = case (Bm =:= nil orelse Bm =:= []) of
        true -> nil;
        false ->
            xa_air_opt_licm_outside_preds(
                xa_air_opt_licm_outside_preds(maps:get(H, PredsM, nil), Bm, nil),
                Bo,
                nil
            )
    end,
    Pre = case (Bm =:= nil orelse Bm =:= []) of
        true -> nil;
        false -> case (H =:= 0) of
            true -> case (Outs =:= nil orelse Outs =:= []) of
                true -> entry;
                false -> nil
            end;
            false -> case ((is_list(Outs) andalso Outs =/= []) andalso al_null(al_cdr(Outs))) of
                true -> al_car(Outs);
                false -> nil
            end
        end
    end,
    Lat = case al_truthy(M1) of
        true -> al_car(Latches);
        false -> al_nth(1, Latches)
    end,
    Hname = xa_air_blk_name(al_at(Blocks, H)),
    case ((Pre =:= nil orelse Pre =:= []) orelse
        (xa_list_len(Bids) > 96) orelse
        (not al_truthy(xa_air_opt_lv_u_disj_p(Bids, H, Bo))) orelse
        (not (maps:get(Ti, PredsM, nil) =:= [H])) orelse
        al_truthy(xa_air_opt_loop_nested_p(Bids, H, al_at(Fx, 6)))) of
        true -> nil;
        false -> case (Pre =:= entry) of
            true -> entry;
            false -> La = xa_air_opt_loop_edge_args(al_at(Blocks, Lat), Hname),
            Pa = xa_air_opt_loop_edge_args(al_at(Blocks, Pre), Hname),
            case ((La =:= no) orelse (Pa =:= no)) of
                true -> nil;
                false -> al_vec([H, Bm, Bids, Lat, Pre, Hname, La, Pa])
            end
        end
    end.

%% IV record #(pidx pname pval x l step t-ref e-ref 'add nil nil nil k span) of a two-latch main arm, whose latch.
xa_air_opt_lv_u_iv(Lp, G, Fx) ->
    Pidx = al_at(G, 2),
    Pval = al_at(G, 4),
    D = xa_air_opt_loop_plain_step(al_nth(Pidx, al_at(Lp, 6)), al_at(G, 3), Pval, Fx),
    C = al_at(G, 5),
    Kg = case (al_at(G, 6) =:= lt) of
        true ->
            al_wrap((C + case al_truthy(Pval) of
    true -> 8;
    false -> 1
end));
        false -> C
    end,
    K = case (is_number(D) andalso (D > Kg)) of
        true -> D;
        false -> Kg
    end,
    case is_number(D) of
        true ->
            al_vec([
                Pidx,
                al_at(G, 3),
                Pval,
                al_at(G, 8),
                al_at(G, 7),
                D,
                al_at(G, 0),
                al_at(G, 1),
                add,
                nil,
                nil,
                nil,
                K,
                0
            ]);
        false -> nil
    end.

%% Operand `a` resolved through the hot-path block-parameter bindings `pb`.
% -spec xa_air_opt_lv_u_res(any(), any(), integer()) -> any().
xa_air_opt_lv_u_res(A, Pb, D) ->
    case (al_truthy(xa_air_opt_licm_var_p(A)) andalso maps:is_key(al_nth(1, A), Pb) andalso (D < 64)) of
        true -> xa_air_opt_lv_u_res(maps:get(al_nth(1, A), Pb, nil), Pb, al_wrap((D + 1)));
        false -> A
    end.

%% True when `(l.load (type f64|f32) V (i off))` reads an immutable constant datum (`(h.const (data ...))`) at off >= 0.
% local
xa_air_opt_lv_u_constld_p(Args, Pb, Fx) ->
    case (xa_list_len(Args) =:= 3) of
        true ->
            case al_pairp(al_nth(0, Args)) of
                true ->
                    case (al_car(al_nth(0, Args)) =:= 'imm-type') of
                        true ->
                            case al_truthy(begin
                                Ty = al_str(al_nth(1, al_nth(0, Args))),
                                ((Ty =:= "f64") orelse (Ty =:= "f32"))
                            end) of
                                true ->
                                    begin
                                        V = xa_air_opt_lv_u_res(al_nth(1, Args), Pb, 0),
                                        Off = xa_air_opt_loop_imm(al_nth(2, Args)),
                                        Dins = case al_truthy(xa_air_opt_licm_var_p(V)) of
                                            true -> xa_air_opt_loop_def(al_nth(1, V), Fx);
                                            false -> nil
                                        end,
                                        Da = case ((not (Dins =:= nil orelse Dins =:= [])) andalso
                                            (xa_air_opt_licm_opstr(xa_air_inst_op(Dins)) =:= "h.const")) of
                                            true -> xa_air_inst_args(Dins);
                                            false -> nil
                                        end,
                                        (is_number(Off) andalso
                                            (Off >= 0) andalso
                                            (is_list(Da) andalso Da =/= []) andalso
                                            al_null(al_cdr(Da)) andalso
                                            al_pairp(al_car(Da)) andalso
                                            (al_car(al_car(Da)) =:= 'imm-data'))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when `(l.load (type T) V (i off))` reads an immutable packed-vector/string length word or constant float datum.
xa_air_opt_lv_u_lenld_p(Args, Pb, Fx) ->
    case xa_air_opt_lv_u_constld_p(Args, Pb, Fx) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (xa_list_len(Args) =:= 3) of
                true ->
                    case al_pairp(al_nth(0, Args)) of
                        true ->
                            case (al_car(al_nth(0, Args)) =:= 'imm-type') of
                                true ->
                                    case (al_str(al_nth(1, al_nth(0, Args))) =:= "i64") of
                                        true ->
                                            begin
                                                V = xa_air_opt_lv_u_res(al_nth(1, Args), Pb, 0),
                                                F = case al_truthy(xa_air_opt_licm_var_p(V)) of
                                                    true -> xa_air_opt_licm_facts_of(al_nth(1, V), al_at(Fx, 2));
                                                    false -> nil
                                                end,
                                                Off = xa_air_opt_loop_imm(al_nth(2, Args)),
                                                case case (Off =:= 3) of true -> xa_air_opt_licm_pvec_kind_p(F); false -> nil end of
                                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                    _ ->
                                                        case (Off =:= 6) of true -> xa_air_opt_loop_kind_p(F, "string"); false -> nil end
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

%% Walk class of a main-arm instruction.
xa_air_opt_lv_u_class(Ins, Pb, Fx) ->
    Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    case ((xa_air_opt_licm_op_class(Op) =:= pure) andalso (not (Op =:= "l.sym.addr"))) of
        true -> emit;
        false -> case al_truthy(xa_air_opt_lv_cmp_op_p(Op)) of
            true -> emit;
            false -> case (Op =:= "l.load") of
                true -> case al_truthy(xa_air_opt_lv_u_lenld_p(Args, Pb, Fx)) of
                    true -> emit;
                    false -> nil
                end;
                false -> case (Op =:= "l.loadx") of
                    true -> ld;
                    false -> case (Op =:= "l.storex") of
                        true -> case ((xa_list_len(Args) =:= 6) andalso
                            al_pairp(al_nth(0, Args)) andalso
                            (al_car(al_nth(0, Args)) =:= 'imm-type') andalso
                            al_truthy(xa_air_opt_licm_str_in_p(
                                al_str(al_nth(1, al_nth(0, Args))),
                                ["f64", "i64", "i32", "i16", "i8", "f32"]
                            ))) of
                            true -> st;
                            false -> nil
                        end;
                        false -> case ((Op =:= "call.rt") andalso (xa_air_v_callee_name(Args) =:= "rt_w1d_vec_writable")) of
                            true -> wr;
                            false -> case al_truthy(xa_air_opt_licm_sandbox_tc_p(Op, Args)) of
                                true -> sb;
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Walk state #(env pb items lds sts chks taken n la lar) with field `i` replaced by `v`.
% -spec xa_air_opt_lv_u_ws(any(), integer(), any()) -> any().
xa_air_opt_lv_u_ws(Ws, I, V) ->
    al_vec([
        case (I =:= 0) of
            true -> V;
            false -> al_at(Ws, 0)
        end,
        case (I =:= 1) of
            true -> V;
            false -> al_at(Ws, 1)
        end,
        case (I =:= 2) of
            true -> V;
            false -> al_at(Ws, 2)
        end,
        case (I =:= 3) of
            true -> V;
            false -> al_at(Ws, 3)
        end,
        case (I =:= 4) of
            true -> V;
            false -> al_at(Ws, 4)
        end,
        case (I =:= 5) of
            true -> V;
            false -> al_at(Ws, 5)
        end,
        case (I =:= 6) of
            true -> V;
            false -> al_at(Ws, 6)
        end,
        case (I =:= 7) of
            true -> V;
            false -> al_at(Ws, 7)
        end,
        case (I =:= 8) of
            true -> V;
            false -> al_at(Ws, 8)
        end,
        case (I =:= 9) of
            true -> V;
            false -> al_at(Ws, 9)
        end
    ]).

%% Appends main-arm instruction `ins` of class `cls` to the walk state.
xa_air_opt_lv_u_inst(Ins, Cls, Ws, Fx) ->
    Ds = xa_air_inst_dsts(Ins),
    case ((Cls =:= wr) orelse (Cls =:= sb)) of
        true -> case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
            true ->
                xa_air_opt_lv_u_ws(
                    Ws,
                    0,
                    al_put(al_at(Ws, 0), al_nth(0, al_car(Ds)), [
                        'imm-i',
                        case (Cls =:= wr) of
                            true -> 1;
                            false -> 0
                        end
                    ])
                );
            false -> nil
        end;
        false -> R = xa_air_opt_loop_name_vals(Ds, Fx, al_at(Ws, 0), al_at(Ws, 6)),
        Si = xa_air_opt_subst_inst(Ins, al_at(Ws, 0)),
        Ni = xa_air_mk_inst(
            xa_air_opt_loop_ren_ds(xa_air_inst_dsts(Si), al_car(R), nil),
            xa_air_inst_op(Si),
            xa_air_inst_args(Si),
            xa_air_inst_facts(Si),
            xa_air_inst_src(Si),
            xa_air_inst_attrs(Si)
        ),
        Pos = al_at(Ws, 7),
        al_vec([
            al_car(R),
            al_at(Ws, 1),
            al_cons(al_cons(Cls, Ni), al_at(Ws, 2)),
            case ((Cls =:= ld) andalso (is_list(Ds) andalso Ds =/= [])) of
                true -> al_put(al_at(Ws, 3), al_nth(0, al_car(Ds)), al_cons(Pos, Ins));
                false -> al_at(Ws, 3)
            end,
            case (Cls =:= st) of
                true -> al_cons(al_cons(Pos, Ins), al_at(Ws, 4));
                false -> al_at(Ws, 4)
            end,
            al_at(Ws, 5),
            al_cdr(R),
            al_wrap((Pos + 1)),
            al_at(Ws, 8),
            al_at(Ws, 9)
        ])
    end.

%% Appends the instructions.
% -spec xa_air_opt_lv_u_insts(any(), integer(), integer(), any(), any()) -> any().
xa_air_opt_lv_u_insts(Insts, I, N, Ws, Fx) ->
    case (I >= N) of
        true -> Ws;
        false ->
            Ins = al_at(Insts, I),
            Cls = xa_air_opt_lv_u_class(Ins, al_at(Ws, 1), Fx),
            W1 = case (Cls =:= nil orelse Cls =:= []) of
                true -> nil;
                false -> xa_air_opt_lv_u_inst(Ins, Cls, Ws, Fx)
            end,
            case (W1 =:= nil orelse W1 =:= []) of
                true -> nil;
                false -> xa_air_opt_lv_u_insts(Insts, al_wrap((I + 1)), N, W1, Fx)
            end
    end.

%% Byte width of a supported SLP vector element type (`f64`/`i64` = 8, `f32`/`i32` = 4, `i8` = 1), else 0.
% local
xa_air_opt_lv_eb(Ety) ->
    case ((Ety =:= "f64") orelse (Ety =:= "i64")) of
        true -> 8;
        false -> case ((Ety =:= "f32") orelse (Ety =:= "i32")) of
            true -> 4;
            false -> case (Ety =:= "i8") of
                true -> 1;
                false -> 0
            end
        end
    end.

%% 128-bit lane count of a supported SLP vector element type (`f64`/`i64` = 2, `f32`/`i32` = 4, `i8` = 16), else 0.
% local
xa_air_opt_lv_vf(Ety) ->
    case ((Ety =:= "f64") orelse (Ety =:= "i64")) of
        true -> 2;
        false -> case ((Ety =:= "f32") orelse (Ety =:= "i32")) of
            true -> 4;
            false -> case (Ety =:= "i8") of
                true -> 16;
                false -> 0
            end
        end
    end.

%% Map of `pwfc-<name>` proven-writable flag header parameter names of header block `hblk`.
% local
xa_air_opt_lv_u_pwf_map(Hps, Attrs, M) ->
    case (Hps =:= nil orelse Hps =:= []) of
        true -> M;
        false -> case al_truthy(xa_air_opt_licm_tag_p(Attrs, ("pwfc-" ++ al_nth(0, al_car(Hps))))) of
            true -> xa_air_opt_lv_u_pwf_map(al_cdr(Hps), Attrs, al_put(M, al_nth(0, al_car(Hps)), true));
            false -> xa_air_opt_lv_u_pwf_map(al_cdr(Hps), Attrs, M)
        end
    end.

%% True when block `bid` is a pure check-only PWF slow-check chain (`sandbox != 2` / `rt_w1d_vec_writable`, cold fail)
%% joining directly into `fnm` within `steps` blocks (no loads or stores).
% local
% -spec xa_air_opt_lv_u_pwf_ok_p(integer(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_u_pwf_ok_p(Bid, Fnm, Pb, Fx, Steps) ->
    case (Steps =< 0) of
        true -> nil;
        false ->
            Blk = al_at(al_at(Fx, 0), Bid),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            Args = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            case (not (al_null(xa_air_blk_params(Blk)) andalso
                (not al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "cold"))) andalso
                al_truthy(xa_air_opt_lv_u_pwf_insts_p(Insts, 0, al_len(Insts), Pb, Fx)) andalso
                (not (Term =:= nil orelse Term =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "br") andalso
                (xa_list_len(Args) =:= 3) andalso
                al_truthy(xa_air_opt_licm_var_p(al_nth(0, Args))) andalso
                al_truthy(xa_air_opt_loop_ref_p(al_nth(1, Args))) andalso
                al_null(al_nth(2, al_nth(1, Args))) andalso
                al_truthy(xa_air_opt_loop_ref_p(al_nth(2, Args))))) of
                true -> nil;
                false ->
                    Fi = maps:get(al_nth(1, al_nth(2, Args)), al_at(Fx, 1), nil),
                    Ck = xa_air_opt_lv_u_chk(al_nth(0, Args), Pb, Fx),
                    Tnm = al_nth(1, al_nth(1, Args)),
                    case (not (is_number(Fi) andalso
                        al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_at(al_at(Fx, 0), Fi)), "cold")) andalso
                        (is_list(Ck) andalso Ck =/= []) andalso
                        ((al_car(Ck) =:= s) orelse (al_car(Ck) =:= w)))) of
                        true -> nil;
                        false -> case (Tnm =:= Fnm) of
                            true -> true;
                            false -> Ti = maps:get(Tnm, al_at(Fx, 1), nil),
                            case is_number(Ti) of
                                true ->
                                    xa_air_opt_lv_u_pwf_ok_p(Ti, Fnm, Pb, Fx, al_wrap((Steps - 1)));
                                false -> nil
                            end
                        end
                    end
            end
    end.

%% True when every instruction.
% local
% -spec xa_air_opt_lv_u_pwf_insts_p(any(), integer(), integer(), any(), any()) -> any().
xa_air_opt_lv_u_pwf_insts_p(Insts, I, N, Pb, Fx) ->
    case (I >= N) of
        true -> true;
        false ->
            Cls = xa_air_opt_lv_u_class(al_at(Insts, I), Pb, Fx),
            case ((Cls =:= emit) orelse (Cls =:= wr) orelse (Cls =:= sb)) of
                true -> xa_air_opt_lv_u_pwf_insts_p(Insts, al_wrap((I + 1)), N, Pb, Fx);
                false -> nil
            end
    end.

%% Check record of hot-path branch condition `c`.
xa_air_opt_lv_u_chk(C, Pb, Fx) ->
    Cop = xa_air_opt_loop_def_op(C, Fx),
    Ca = xa_air_opt_loop_def_args(C, Fx),
    C0 = case (xa_list_len(Ca) =:= 2) of
        true -> al_nth(0, Ca);
        false -> nil
    end,
    W = case al_truthy(xa_air_opt_licm_var_p(C0)) of
        true -> xa_air_opt_loop_def(al_nth(1, C0), Fx);
        false -> nil
    end,
    Wop = case (W =:= nil orelse W =:= []) of
        true -> "";
        false -> xa_air_opt_licm_opstr(xa_air_inst_op(W))
    end,
    Wa = case (W =:= nil orelse W =:= []) of
        true -> nil;
        false -> xa_air_inst_args(W)
    end,
    case (not (xa_list_len(Ca) =:= 2)) of
        true -> nil;
        false -> case (Cop =:= "l.ult") of
            true -> [b, al_nth(0, Ca), al_nth(1, Ca)];
            false -> case ((Cop =:= "l.ge") andalso (al_nth(1, Ca) =:= ['imm-i', -2147483648])) of
                true -> ['r32-lo', xa_air_opt_lv_u_res(al_nth(0, Ca), Pb, 0)];
                false -> case ((Cop =:= "l.le") andalso (al_nth(1, Ca) =:= ['imm-i', 2147483647])) of
                    true -> ['r32-hi', xa_air_opt_lv_u_res(al_nth(0, Ca), Pb, 0)];
                    false -> case ((Cop =:= "l.ule") andalso (al_nth(1, Ca) =:= ['imm-i', 255])) of
                        true -> [r8, xa_air_opt_lv_u_res(al_nth(0, Ca), Pb, 0)];
                        false -> case (not (Cop =:= "l.ne")) of
                            true -> nil;
                            false -> case ((al_nth(1, Ca) =:= ['imm-i', 0]) andalso
                                (Wop =:= "call.rt") andalso
                                (xa_air_v_callee_name(Wa) =:= "rt_w1d_vec_writable") andalso
                                (xa_list_len(Wa) =:= 2) andalso
                                (xa_air_opt_loop_def_op(al_nth(1, Wa), Fx) =:= "l.sub") andalso
                                (al_nth(1, xa_air_opt_loop_def_args(al_nth(1, Wa), Fx)) =:= ['imm-i', 5]) andalso
                                (xa_air_opt_loop_def_op(al_nth(0, xa_air_opt_loop_def_args(al_nth(1, Wa), Fx)), Fx) =:= "l.val.bits")) of
                                true -> [
                                    w,
                                    xa_air_opt_lv_u_res(
                                        al_car(xa_air_opt_loop_def_args(al_nth(0, xa_air_opt_loop_def_args(al_nth(1, Wa), Fx)), Fx)),
                                        Pb,
                                        0
                                    )
                                ];
                                false -> case ((al_nth(1, Ca) =:= ['imm-i', 2]) andalso
                                    (not (W =:= nil orelse W =:= [])) andalso
                                    al_truthy(xa_air_opt_licm_sandbox_tc_p(Wop, Wa))) of
                                    true -> [s];
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Hot-path successor of main-arm block `blk`.
xa_air_opt_lv_u_next(Blk, Pb, Pwfm, Fx) ->
    Term = xa_air_blk_term(Blk),
    Op = case (Term =:= nil orelse Term =:= []) of
        true -> "";
        false -> xa_air_opt_licm_opstr(xa_air_term_op(Term))
    end,
    Args = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    case ((Op =:= "jump") andalso
        (xa_list_len(Args) =:= 1) andalso
        al_truthy(xa_air_opt_loop_ref_p(al_car(Args)))) of
        true -> [al_car(Args)];
        false -> case (not ((Op =:= "br") andalso
            (xa_list_len(Args) =:= 3) andalso
            al_truthy(xa_air_opt_licm_var_p(al_nth(0, Args))) andalso
            al_truthy(xa_air_opt_loop_ref_p(al_nth(1, Args))) andalso
            al_truthy(xa_air_opt_loop_ref_p(al_nth(2, Args))))) of
            true -> nil;
            false -> Fi = maps:get(al_nth(1, al_nth(2, Args)), al_at(Fx, 1), nil),
            Ck = xa_air_opt_lv_u_chk(al_nth(0, Args), Pb, Fx),
            case (is_number(Fi) andalso
                (not (Ck =:= nil orelse Ck =:= [])) andalso
                al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_at(al_at(Fx, 0), Fi)), "cold"))) of
                true -> al_cons(al_nth(1, Args), Ck);
                false -> case ((al_len(Pwfm) > 0) andalso
                    al_null(al_nth(2, al_nth(1, Args))) andalso
                    al_null(al_nth(2, al_nth(2, Args))) andalso
                    (xa_air_opt_loop_def_op(al_nth(0, Args), Fx) =:= "l.eq") andalso
                    al_truthy(begin
                        Ea = xa_air_opt_loop_def_args(al_nth(0, Args), Fx),
                        case (xa_list_len(Ea) =:= 2) of
                            true ->
                                case (al_nth(1, Ea) =:= ['imm-i', 0]) of
                                    true ->
                                        begin
                                            Rv = xa_air_opt_lv_u_res(al_nth(0, Ea), Pb, 0),
                                            case al_truthy(xa_air_opt_licm_var_p(Rv)) of
                                                true ->
                                                    maps:is_key(al_nth(1, Rv), Pwfm);
                                                false -> nil
                                            end
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end
                    end)) of
                    true -> Ti = maps:get(al_nth(1, al_nth(1, Args)), al_at(Fx, 1), nil),
                    case (is_number(Ti) andalso
                        al_truthy(xa_air_opt_lv_u_pwf_ok_p(Ti, al_nth(1, al_nth(2, Args)), Pb, Fx, 2))) of
                        true -> [al_nth(1, Args)];
                        false -> nil
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Binds hot-path block parameters `ps` to edge arguments `as`, resolved through the bindings, in both the binding map
%% and the rename environment: returns the state or nil on an arity mismatch.
xa_air_opt_lv_u_bind(Ps, As, Ws) ->
    case ((Ps =:= nil orelse Ps =:= []) andalso (As =:= nil orelse As =:= [])) of
        true -> Ws;
        false -> case ((Ps =:= nil orelse Ps =:= []) orelse (As =:= nil orelse As =:= [])) of
            true -> nil;
            false -> Ra = xa_air_opt_lv_u_res(al_car(As), al_at(Ws, 1), 0),
            Pn = al_nth(0, al_car(Ps)),
            xa_air_opt_lv_u_bind(
                al_cdr(Ps),
                al_cdr(As),
                xa_air_opt_lv_u_ws(
                    xa_air_opt_lv_u_ws(Ws, 0, al_put(al_at(Ws, 0), Pn, xa_air_opt_subst_op(Ra, al_at(Ws, 0)))),
                    1,
                    al_put(al_at(Ws, 1), Pn, Ra)
                )
            )
        end
    end.

%% Resolved (through the bindings) or renamed (through the environment) forms of the operands `as`.
xa_air_opt_lv_u_args(As, Ws, Ren, Acc) ->
    case (As =:= nil orelse As =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ra = xa_air_opt_lv_u_res(al_car(As), al_at(Ws, 1), 0),
            xa_air_opt_lv_u_args(
                al_cdr(As),
                Ws,
                Ren,
                al_cons(case al_truthy(Ren) of
                    true -> xa_air_opt_subst_op(Ra, al_at(Ws, 0));
                    false -> Ra
                end, Acc)
            )
    end.

%% Walks the hot path of the main arm from block `b` up to the main latch's jump to the header (at most 160 blocks and
%% 400 instructions): returns the final state carrying the resolved and renamed latch arguments, or nil.
% -spec xa_air_opt_lv_u_walk(integer(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_u_walk(B, Ws, Lp, Pwfm, Fx, Steps) ->
    case ((Steps > 160) orelse
        (al_at(Ws, 7) > 400) orelse
        (not maps:is_key(B, al_at(Lp, 1))) orelse
        (B =:= al_at(Lp, 0)) orelse
        al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_at(al_at(Fx, 0), B)), "cold"))) of
        true -> nil;
        false ->
            Blk = al_at(al_at(Fx, 0), B),
            W1 = xa_air_opt_lv_u_insts(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), Ws, Fx),
            Nx = case (W1 =:= nil orelse W1 =:= []) of
                true -> nil;
                false -> xa_air_opt_lv_u_next(Blk, al_at(W1, 1), Pwfm, Fx)
            end,
            Ref = case (Nx =:= nil orelse Nx =:= []) of
                true -> nil;
                false -> al_car(Nx)
            end,
            Tid = case (Ref =:= nil orelse Ref =:= []) of
                true -> nil;
                false -> maps:get(al_nth(1, Ref), al_at(Fx, 1), nil)
            end,
            case (Ref =:= nil orelse Ref =:= []) of
                true -> nil;
                false -> case (al_nth(1, Ref) =:= al_at(Lp, 5)) of
                    true -> case ((B =:= al_at(Lp, 3)) andalso al_null(al_cdr(Nx))) of
                        true ->
                            xa_air_opt_lv_u_ws(
                                xa_air_opt_lv_u_ws(W1, 8, xa_air_opt_lv_u_args(al_nth(2, Ref), W1, nil, nil)),
                                9,
                                xa_air_opt_lv_u_args(al_nth(2, Ref), W1, true, nil)
                            );
                        false -> nil
                    end;
                    false -> case (not is_number(Tid)) of
                        true -> nil;
                        false -> W2 = xa_air_opt_lv_u_bind(
                            xa_air_blk_params(al_at(al_at(Fx, 0), Tid)),
                            al_nth(2, Ref),
                            case al_null(al_cdr(Nx)) of
                                true -> W1;
                                false -> xa_air_opt_lv_u_ws(W1, 5, al_cons(al_cdr(Nx), al_at(W1, 5)))
                            end
                        ),
                        case (W2 =:= nil orelse W2 =:= []) of
                            true -> nil;
                            false -> xa_air_opt_lv_u_walk(Tid, W2, Lp, Pwfm, Fx, al_wrap((Steps + 1)))
                        end
                    end
                end
            end
    end.

%% Runs the hot-path walk of the main arm (the header's instructions, then T onwards) with initial rename environment
%% `env0` and name map `taken`: returns the final walk state or nil.
xa_air_opt_lv_u_run(Lp, Iv, Fx, Env0, Taken) ->
    Hblk = al_at(al_at(Fx, 0), al_at(Lp, 0)),
    Pwfm = xa_air_opt_lv_u_pwf_map(xa_air_blk_params(Hblk), xa_air_blk_attrs(Hblk), #{}),
    W0 = al_vec([Env0, #{}, nil, #{}, nil, nil, Taken, 0, nil, nil]),
    W1 = xa_air_opt_lv_u_insts(xa_air_blk_insts(Hblk), 0, al_len(xa_air_blk_insts(Hblk)), W0, Fx),
    Tref = al_at(Iv, 6),
    Ti = maps:get(al_nth(1, Tref), al_at(Fx, 1), nil),
    W2 = case ((W1 =:= nil orelse W1 =:= []) orelse (not is_number(Ti))) of
        true -> nil;
        false -> xa_air_opt_lv_u_bind(xa_air_blk_params(al_at(al_at(Fx, 0), Ti)), al_nth(2, Tref), W1)
    end,
    case (W2 =:= nil orelse W2 =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_u_walk(Ti, W2, Lp, Pwfm, Fx, 0)
    end.

%% Count of `pwfc-` header parameters whose resolved latch argument is `(imm-i 1)` (excluding IV `pidx`).
% local
% -spec xa_air_opt_lv_u_pwf_cnt(any(), any(), integer(), integer(), any(), integer()) -> any().
xa_air_opt_lv_u_pwf_cnt(Hps, La, K, Pidx, Pwfm, N) ->
    case ((Hps =:= nil orelse Hps =:= []) orelse (La =:= nil orelse La =:= [])) of
        true -> N;
        false -> case ((not (K =:= Pidx)) andalso
            maps:is_key(al_nth(0, al_car(Hps)), Pwfm) andalso
            (al_car(La) =:= ['imm-i', 1])) of
            true -> xa_air_opt_lv_u_pwf_cnt(al_cdr(Hps), al_cdr(La), al_wrap((K + 1)), Pidx, Pwfm, al_wrap((N + 1)));
            false -> xa_air_opt_lv_u_pwf_cnt(al_cdr(Hps), al_cdr(La), al_wrap((K + 1)), Pidx, Pwfm, N)
        end
    end.

%% Header-parameter map of the names the resolved main latch arguments `la` pass back unchanged (the IV excluded).
% -spec xa_air_opt_lv_u_hinv(any(), any(), integer(), integer(), any()) -> any().
xa_air_opt_lv_u_hinv(Hps, La, K, Pidx, M) ->
    case ((Hps =:= nil orelse Hps =:= []) orelse (La =:= nil orelse La =:= [])) of
        true -> M;
        false -> case ((not (K =:= Pidx)) andalso (al_car(La) =:= [var, al_nth(0, al_car(Hps))])) of
            true -> xa_air_opt_lv_u_hinv(
                al_cdr(Hps),
                al_cdr(La),
                al_wrap((K + 1)),
                Pidx,
                al_put(M, al_nth(0, al_car(Hps)), true)
            );
            false -> xa_air_opt_lv_u_hinv(al_cdr(Hps), al_cdr(La), al_wrap((K + 1)), Pidx, M)
        end
    end.

%% Materializes main-arm operand `a` in the dispatch (context #(lp fx am pb ivname tagged hinv)) with the raw IV.
% -spec xa_air_opt_lv_ev(any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_ev(A, Cx, Xv, Ms, Flags, D) ->
    R = xa_air_opt_lv_u_res(A, al_at(Cx, 3), 0),
    Dkey = case (al_truthy(xa_air_opt_licm_var_p(R)) andalso (not (Xv =:= nil orelse Xv =:= []))) of
        true -> (al_nth(1, R) ++ ("@" ++ al_str(Xv)));
        false -> ""
    end,
    case (not al_truthy(xa_air_opt_licm_var_p(R))) of
        true -> [R, Ms, Flags, nil];
        false -> case (D > 20) of
            true -> nil;
            false -> case maps:is_key(al_nth(1, R), al_at(Ms, 2)) of
                true -> [maps:get(al_nth(1, R), al_at(Ms, 2), nil), Ms, Flags, nil];
                false -> case maps:is_key(Dkey, al_at(Ms, 2)) of
                    true -> [maps:get(Dkey, al_at(Ms, 2), nil), Ms, Flags, true];
                    false -> xa_air_opt_lv_ev_var(al_nth(1, R), Cx, Xv, Ms, Flags, D)
                end
            end
        end
    end.

%% Variable case of xa-air-opt-lv-ev: outside values stay, hot-invariant header parameters read the dispatch copies,
%% an untagged IV reads `xv`, and main-arm instructions go to xa-air-opt-lv-ev-ins.
% -spec xa_air_opt_lv_ev_var(any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_ev_var(Vn, Cx, Xv, Ms, Flags, D) ->
    Lp = al_at(Cx, 0),
    Fx = al_at(Cx, 1),
    Site = xa_air_opt_licm_site(Vn, al_at(Fx, 2), al_at(Fx, 0)),
    case (Site =:= nil orelse Site =:= []) of
        true -> nil;
        false -> case (not maps:is_key(al_nth(0, Site), al_at(Lp, 1))) of
            true -> [[var, Vn], Ms, Flags, nil];
            false -> case (not al_null(al_nth(1, Site))) of
                true -> xa_air_opt_lv_ev_ins(al_nth(1, Site), Cx, Xv, Ms, Flags, D);
                false -> case (not (al_nth(0, Site) =:= al_at(Lp, 0))) of
                    true -> nil;
                    false -> case (Vn =:= al_at(Cx, 4)) of
                        true -> case (al_truthy(al_at(Cx, 5)) orelse (Xv =:= nil orelse Xv =:= [])) of
                            true -> nil;
                            false -> [Xv, Ms, Flags, true]
                        end;
                        false -> case maps:is_key(Vn, al_at(Cx, 6)) of
                            true -> [maps:get(Vn, al_at(Cx, 2), nil), Ms, Flags, nil];
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Instruction case of xa-air-opt-lv-ev (one non-pointer, non-`b1` result).
% -spec xa_air_opt_lv_ev_ins(any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_ev_ins(Ins, Cx, Xv, Ms, Flags, D) ->
    Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    Ds = xa_air_inst_dsts(Ins),
    Dty = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
        true -> al_nth(1, al_car(Ds));
        false -> nil
    end,
    case (not (is_list(Dty) andalso (not (Dty =:= "ptr")) andalso (not (Dty =:= "b1")))) of
        true -> nil;
        false -> case ((Op =:= "l.val.bits") andalso
            al_truthy(al_at(Cx, 5)) andalso
            (xa_air_opt_lv_u_res(al_car(Args), al_at(Cx, 3), 0) =:= [var, al_at(Cx, 4)])) of
            true -> case (Xv =:= nil orelse Xv =:= []) of
                true -> nil;
                false -> [Xv, Ms, Flags, true]
            end;
            false -> case (((xa_air_opt_licm_op_class(Op) =:= pure) andalso (not (Op =:= "l.sym.addr"))) orelse
                ((Op =:= "l.load") andalso al_truthy(xa_air_opt_lv_u_lenld_p(Args, al_at(Cx, 3), al_at(Cx, 1))))) of
                true -> R = xa_air_opt_lv_ev_args(Args, Cx, Xv, Ms, Flags, D, nil, 0, 0, -1),
                case (R =:= nil orelse R =:= []) of
                    true -> nil;
                    false ->
                        xa_air_opt_lv_ev_op(
                            Op,
                            al_nth(0, al_car(Ds)),
                            Dty,
                            al_nth(0, R),
                            al_nth(1, R),
                            al_nth(2, R),
                            al_nth(3, R),
                            al_nth(4, R),
                            case (Xv =:= nil orelse Xv =:= []) of
                                true -> "";
                                false -> (al_nth(0, al_car(Ds)) ++ ("@" ++ al_str(Xv)))
                            end,
                            al_at(Cx, 1)
                        )
                end;
                false -> nil
            end
        end
    end.

%% Materializes an operand list for xa-air-opt-lv-ev: (list ops ms flags ndep dpos), with ndep the number of
%% IV-dependent operands and dpos the index of the last one, or nil.
% -spec xa_air_opt_lv_ev_args(any(), any(), any(), any(), any(), integer(), any(), integer(), integer(), integer()) -> any().
xa_air_opt_lv_ev_args(Args, Cx, Xv, Ms, Flags, D, Acc, K, Ndep, Dpos) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> [lists:reverse(Acc), Ms, Flags, Ndep, Dpos];
        false ->
            R = xa_air_opt_lv_ev(al_car(Args), Cx, Xv, Ms, Flags, al_wrap((D + 1))),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false ->
                    xa_air_opt_lv_ev_args(
                        al_cdr(Args),
                        Cx,
                        Xv,
                        al_nth(1, R),
                        al_nth(2, R),
                        D,
                        al_cons(al_nth(0, R), Acc),
                        al_wrap((K + 1)),
                        case al_truthy(al_nth(3, R)) of
                            true -> al_wrap((Ndep + 1));
                            false -> Ndep
                        end,
                        case al_truthy(al_nth(3, R)) of
                            true -> K;
                            false -> Dpos
                        end
                    )
            end
    end.

%% Small constant factor (|c| in 1..64) of a `l.mul` with its other operand at `dpos`, or 2^s of `l.shl` by 0 <= s <= 6.
% -spec xa_air_opt_lv_ev_factor(any(), any(), integer()) -> any().
xa_air_opt_lv_ev_factor(Op, Ops, Dpos) ->
    C = xa_air_opt_loop_imm(
        al_nth(case (Dpos =:= 0) of
            true -> 1;
            false -> 0
        end, Ops)
    ),
    case (not is_number(C)) of
        true -> nil;
        false -> case (Op =:= "l.shl") of
            true -> case ((Dpos =:= 0) andalso (C >= 0) andalso (C =< 6)) of
                true -> al_wrap((1 bsl (C band 63)));
                false -> nil
            end;
            false -> case (Op =:= "l.mul") of
                true -> case ((C >= -64) andalso (C =< 64) andalso (not (C =:= 0))) of
                    true -> C;
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Emits one evaluated instruction for xa-air-opt-lv-ev.
% -spec xa_air_opt_lv_ev_op(any(), any(), any(), any(), any(), any(), integer(), integer(), any(), any()) -> any().
xa_air_opt_lv_ev_op(Op, Dn, Dty, Ops, Ms, Flags, Ndep, Dpos, Dkey, Fx) ->
    Fac = case (Ndep =:= 1) of
        true -> xa_air_opt_lv_ev_factor(Op, Ops, Dpos);
        false -> nil
    end,
    E = case (Ndep =:= 0) of
        true -> E0 = xa_air_opt_loop_emit(Ms, Dn, Dty, Op, Ops, Fx),
        [al_car(E0), nil, al_cdr(E0)];
        false -> case (not ((Ndep =:= 1) andalso (Dty =:= "i64"))) of
            true -> nil;
            false -> case ((Op =:= "l.add") orelse (Op =:= "l.sub")) of
                true -> xa_air_opt_loop_emit2(Ms, Dn, "i64", "lv_of", "b1", (Op ++ ".ovf"), Ops, Fx);
                false -> case ((Op =:= "l.sar") andalso (Dpos =:= 0) andalso is_number(xa_air_opt_loop_imm(al_nth(1, Ops)))) of
                    true -> E0_1 = xa_air_opt_loop_emit(Ms, Dn, "i64", Op, Ops, Fx),
                    [al_car(E0_1), nil, al_cdr(E0_1)];
                    false -> case is_number(Fac) of
                        true -> xa_air_opt_loop_emit2(
                            Ms,
                            Dn,
                            "i64",
                            "lv_of",
                            "b1",
                            "l.mul.ovf",
                            [al_nth(Dpos, Ops), ['imm-i', Fac]],
                            Fx
                        );
                        false -> nil
                    end
                end
            end
        end
    end,
    M2 = case (E =:= nil orelse E =:= []) of
        true -> nil;
        false -> al_nth(2, E)
    end,
    case (E =:= nil orelse E =:= []) of
        true -> nil;
        false ->
            [
                al_nth(0, E),
                al_vec([
                    al_at(M2, 0),
                    al_at(M2, 1),
                    al_put(al_at(M2, 2), case (Ndep =:= 0) of
                        true -> Dn;
                        false -> Dkey
                    end, al_nth(0, E))
                ]),
                case al_null(al_nth(1, E)) of
                    true -> Flags;
                    false -> al_cons(al_nth(1, E), Flags)
                end,
                (Ndep > 0)
            ]
    end.

%% One condition `no flag of fs is set` (their zero-extensions or-ed together and compared with 0) added to `conds`:
%% returns (conds . ms).
xa_air_opt_lv_u_noflags(Fs, Ms, Fx, Conds) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> al_cons(Conds, Ms);
        false ->
            O = xa_air_opt_loop_fold("l.or", Fs, Ms, Fx),
            E = xa_air_opt_loop_emit(al_cdr(O), "lv_nf", "b1", "l.eq", [al_car(O), ['imm-i', 0]], Fx),
            al_cons(al_cons(al_car(E), Conds), al_cdr(E))
    end.

%% Structural key of main-arm operand `a`: immediates as is, outside values and parameters by name, pure ops and
%% length words of the main arm as (op keys...), anything else by name.
% -spec xa_air_opt_lv_sk(any(), any(), integer()) -> any().
xa_air_opt_lv_sk(A, Cx, D) ->
    R = xa_air_opt_lv_u_res(A, al_at(Cx, 3), 0),
    Fx = al_at(Cx, 1),
    Site = case al_truthy(xa_air_opt_licm_var_p(R)) of
        true -> xa_air_opt_licm_site(al_nth(1, R), al_at(Fx, 2), al_at(Fx, 0));
        false -> nil
    end,
    Ins = case ((Site =:= nil orelse Site =:= []) orelse
        (not maps:is_key(al_nth(0, Site), al_at(al_at(Cx, 0), 1)))) of
        true -> nil;
        false -> al_nth(1, Site)
    end,
    Op = case (Ins =:= nil orelse Ins =:= []) of
        true -> "";
        false -> xa_air_opt_licm_opstr(xa_air_inst_op(Ins))
    end,
    case (not al_truthy(xa_air_opt_licm_var_p(R))) of
        true -> R;
        false -> case ((Ins =:= nil orelse Ins =:= []) orelse
            (D > 8) orelse
            (not (((xa_air_opt_licm_op_class(Op) =:= pure) andalso (not (Op =:= "l.sym.addr"))) orelse
                ((Op =:= "l.load") andalso
                    al_truthy(xa_air_opt_lv_u_lenld_p(xa_air_inst_args(Ins), al_at(Cx, 3), Fx)))))) of
            true -> [n, al_nth(1, R)];
            false -> al_cons(Op, xa_air_opt_lv_sks(xa_air_inst_args(Ins), Cx, al_wrap((D + 1)), nil))
        end
    end.

%% Structural keys of an operand list (xa-air-opt-lv-sk).
% -spec xa_air_opt_lv_sks(any(), any(), integer(), any()) -> any().
xa_air_opt_lv_sks(As, Cx, D, Acc) ->
    case (As =:= nil orelse As =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_lv_sks(al_cdr(As), Cx, D, al_cons(xa_air_opt_lv_sk(al_car(As), Cx, D), Acc))
    end.

%% Constant `c` when |c| < 2^20, else nil.
xa_air_opt_lv_small(C) ->
    case (is_number(C) andalso (C < 1048576) andalso (C > -1048576)) of
        true -> C;
        false -> nil
    end.

%% Group record (key base s c n) of bounds check ('b I N).
xa_air_opt_lv_u_bkey(Ck, Cx) ->
    R = xa_air_opt_lv_u_res(al_nth(1, Ck), al_at(Cx, 3), 0),
    Fx = al_at(Cx, 1),
    S = ((xa_air_opt_loop_def_op(R, Fx) =:= "l.sar") andalso
        (al_nth(1, xa_air_opt_loop_def_args(R, Fx)) =:= ['imm-i', 3])),
    In = xa_air_opt_lv_u_res(
        case al_truthy(S) of
            true -> al_car(xa_air_opt_loop_def_args(R, Fx));
            false -> R
        end,
        al_at(Cx, 3),
        0
    ),
    Op = xa_air_opt_loop_def_op(In, Fx),
    Ia = xa_air_opt_loop_def_args(In, Fx),
    C1 = case (xa_list_len(Ia) =:= 2) of
        true -> xa_air_opt_lv_small(xa_air_opt_loop_imm(al_nth(1, Ia)));
        false -> nil
    end,
    C0 = case ((Op =:= "l.add") andalso (xa_list_len(Ia) =:= 2)) of
        true -> xa_air_opt_lv_small(xa_air_opt_loop_imm(al_nth(0, Ia)));
        false -> nil
    end,
    Bc = case ((Op =:= "l.add") andalso is_number(C1)) of
        true -> al_cons(al_nth(0, Ia), C1);
        false -> case ((Op =:= "l.sub") andalso is_number(C1)) of
            true -> al_cons(al_nth(0, Ia), al_wrap((0 - C1)));
            false -> case is_number(C0) of
                true -> al_cons(al_nth(1, Ia), C0);
                false -> al_cons(In, 0)
            end
        end
    end,
    [
        al_str([xa_air_opt_lv_sk(al_car(Bc), Cx, 0), S, xa_air_opt_lv_sk(al_nth(2, Ck), Cx, 0)]),
        al_car(Bc),
        S,
        al_cdr(Bc),
        al_nth(2, Ck)
    ].

%% Groups the bounds checks of `chks` by key: returns (groups . keys) with groups mapping a key to (base s n cmin
%% cmax) and keys in first-seen order.
xa_air_opt_lv_u_bgroups(Chks, Cx, Gm, Keys) ->
    case (Chks =:= nil orelse Chks =:= []) of
        true -> al_cons(Gm, Keys);
        false -> case (not (al_car(al_car(Chks)) =:= b)) of
            true -> xa_air_opt_lv_u_bgroups(al_cdr(Chks), Cx, Gm, Keys);
            false -> B = xa_air_opt_lv_u_bkey(al_car(Chks), Cx),
            K = al_nth(0, B),
            C = al_nth(3, B),
            Old = maps:get(K, Gm, nil),
            case (Old =:= nil orelse Old =:= []) of
                true ->
                    xa_air_opt_lv_u_bgroups(
                        al_cdr(Chks),
                        Cx,
                        al_put(Gm, K, [al_nth(1, B), al_nth(2, B), al_nth(4, B), C, C]),
                        al_cons(K, Keys)
                    );
                false ->
                    xa_air_opt_lv_u_bgroups(
                        al_cdr(Chks),
                        Cx,
                        al_put(Gm, K, [
                            al_nth(0, Old),
                            al_nth(1, Old),
                            al_nth(2, Old),
                            case (C < al_nth(3, Old)) of
                                true -> C;
                                false -> al_nth(3, Old)
                            end,
                            case (C > al_nth(4, Old)) of
                                true -> C;
                                false -> al_nth(4, Old)
                            end
                        ]),
                        Keys
                    )
            end
        end
    end.

%% Index `base + c` (a plain wrapping add, as in the trace), untagged when `s`, at IV bits `xv`: returns (list opnd ms
%% flags dep) or nil. The base itself is evaluated with flag-checked arithmetic.
% -spec xa_air_opt_lv_u_bidx(any(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_u_bidx(Base, S, C, Cx, Xv, Ms, Flags) ->
    Fx = al_at(Cx, 1),
    Rb = xa_air_opt_lv_ev(Base, Cx, Xv, Ms, Flags, 0),
    Ra = case ((Rb =:= nil orelse Rb =:= []) orelse (C =:= 0)) of
        true -> Rb;
        false -> E = xa_air_opt_loop_emit(al_nth(1, Rb), "lv_bc", "i64", "l.add", [al_nth(0, Rb), ['imm-i', C]], Fx),
        [al_car(E), al_cdr(E), al_nth(2, Rb), al_nth(3, Rb)]
    end,
    case ((Ra =:= nil orelse Ra =:= []) orelse (not al_truthy(S))) of
        true -> Ra;
        false ->
            E_1 = xa_air_opt_loop_emit(al_nth(1, Ra), "lv_bs", "i64", "l.sar", [al_nth(0, Ra), ['imm-i', 3]], Fx),
            [al_car(E_1), al_cdr(E_1), al_nth(2, Ra), al_nth(3, Ra)]
    end.

%% Dispatch conditions of the bounds-check groups `keys` of `gm`, each with N invariant and below 2^58.
xa_air_opt_lv_u_bconds(Keys, Gm, Cx, X0, Xl, Ms, Conds, Flags) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> [Conds, Ms, Flags];
        false ->
            G = maps:get(al_car(Keys), Gm, nil),
            Fx = al_at(Cx, 1),
            Rn = xa_air_opt_lv_ev(al_nth(2, G), Cx, nil, Ms, Flags, 0),
            Cb = case ((Rn =:= nil orelse Rn =:= []) orelse al_truthy(al_nth(3, Rn))) of
                true -> nil;
                false ->
                    xa_air_opt_loop_emit(
                        al_nth(1, Rn),
                        "lv_nb",
                        "b1",
                        "l.ult",
                        [al_nth(0, Rn), ['imm-i', 288230376151711744]],
                        Fx
                    )
            end,
            Bn = xa_air_opt_lv_cn(al_nth(0, G), Cx, 0),
            Dv = case (is_list(Bn) andalso Bn =/= []) of
                true -> xa_air_opt_lv_dv(al_car(Bn), Cx, 8, 0);
                false -> nil
            end,
            L0 = case (Cb =:= nil orelse Cb =:= []) of
                true -> nil;
                false -> xa_air_opt_lv_u_bidx(al_nth(0, G), al_nth(1, G), al_nth(3, G), Cx, X0, al_cdr(Cb), al_nth(2, Rn))
            end,
            H0 = case (L0 =:= nil orelse L0 =:= []) of
                true -> nil;
                false -> xa_air_opt_lv_u_bidx(al_nth(0, G), al_nth(1, G), al_nth(4, G), Cx, X0, al_nth(1, L0), al_nth(2, L0))
            end,
            Dep = case (not (H0 =:= nil orelse H0 =:= [])) of
                true ->
                    case al_nth(3, L0) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            al_nth(3, H0)
                    end;
                false -> nil
            end,
            L1 = case al_truthy(Dep) of
                true -> xa_air_opt_lv_u_bidx(al_nth(0, G), al_nth(1, G), al_nth(3, G), Cx, Xl, al_nth(1, H0), al_nth(2, H0));
                false -> H0
            end,
            H1 = case (al_truthy(Dep) andalso (not (L1 =:= nil orelse L1 =:= []))) of
                true -> xa_air_opt_lv_u_bidx(al_nth(0, G), al_nth(1, G), al_nth(4, G), Cx, Xl, al_nth(1, L1), al_nth(2, L1));
                false -> L1
            end,
            Is = case (H1 =:= nil orelse H1 =:= []) of
                true -> nil;
                false -> case (not al_truthy(Dep)) of
                    true -> [al_nth(0, L0), al_nth(0, H0)];
                    false -> case (is_number(Dv) andalso (Dv > 0)) of
                        true -> [al_nth(0, L0), al_nth(0, H1)];
                        false -> case (is_number(Dv) andalso (Dv < 0)) of
                            true -> [al_nth(0, L1), al_nth(0, H0)];
                            false -> [al_nth(0, L0), al_nth(0, H0), al_nth(0, L1), al_nth(0, H1)]
                        end
                    end
                end
            end,
            case (Is =:= nil orelse Is =:= []) of
                true -> nil;
                false ->
                    Cs = xa_air_opt_lv_u_ults(Is, al_nth(0, Rn), al_nth(1, H1), Fx, al_cons(al_car(Cb), Conds)),
                    xa_air_opt_lv_u_bconds(al_cdr(Keys), Gm, Cx, X0, Xl, al_cdr(Cs), al_car(Cs), al_nth(2, H1))
            end
    end.

%% Conditions `(l.ult i n)` for every index operand of `is` (duplicates skipped): returns (conds . ms).
xa_air_opt_lv_u_ults(Is, N, Ms, Fx, Conds) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> al_cons(Conds, Ms);
        false -> case al_truthy(xa_air_opt_lv_mem_op_p(al_car(Is), al_cdr(Is))) of
            true -> xa_air_opt_lv_u_ults(al_cdr(Is), N, Ms, Fx, Conds);
            false -> E = xa_air_opt_loop_emit(Ms, "lv_bk", "b1", "l.ult", [al_car(Is), N], Fx),
            xa_air_opt_lv_u_ults(al_cdr(Is), N, al_cdr(E), Fx, al_cons(al_car(E), Conds))
        end
    end.

%% One `rt_w1d_vec_writable` probe per stored vector of the 'w checks in `chks` (keyed in `seen`), emitted before any
%% raw pointer bits are taken; then one sandbox test when an 's check exists. Returns (conds . ms) or nil.
xa_air_opt_lv_u_wchks(Chks, Cx, Ms, Conds, Seen) ->
    case (Chks =:= nil orelse Chks =:= []) of
        true ->
            case maps:is_key("s", Seen) of
                true ->
                    Fx = al_at(Cx, 1),
                    Sb = xa_air_opt_loop_emit(
                        Ms,
                        "lv_sb",
                        "i64",
                        "l.tc.load",
                        [['imm-type', "i64"], ['imm-sym', "sandbox"]],
                        Fx
                    ),
                    Cs = xa_air_opt_loop_emit(al_cdr(Sb), "lv_ns", "b1", "l.ne", [al_car(Sb), ['imm-i', 2]], Fx),
                    al_cons(al_cons(al_car(Cs), Conds), al_cdr(Cs));
                false -> al_cons(Conds, Ms)
            end;
        false ->
            Ck = al_car(Chks),
            Fx_1 = al_at(Cx, 1),
            Key = ("w:" ++ al_str(al_nth(1, Ck))),
            case (al_car(Ck) =:= s) of
                true -> xa_air_opt_lv_u_wchks(al_cdr(Chks), Cx, Ms, Conds, al_put(Seen, "s", true));
                false -> case ((not (al_car(Ck) =:= w)) orelse maps:is_key(Key, Seen)) of
                    true -> xa_air_opt_lv_u_wchks(al_cdr(Chks), Cx, Ms, Conds, Seen);
                    false -> Rd = xa_air_opt_lv_ev(al_nth(1, Ck), Cx, nil, Ms, nil, 0),
                    Bits = case ((Rd =:= nil orelse Rd =:= []) orelse al_truthy(al_nth(3, Rd))) of
                        true -> nil;
                        false -> xa_air_opt_loop_emit(al_nth(1, Rd), "lv_d0", "i64", "l.val.bits", [al_nth(0, Rd)], Fx_1)
                    end,
                    Dp = case (Bits =:= nil orelse Bits =:= []) of
                        true -> nil;
                        false -> xa_air_opt_loop_emit(al_cdr(Bits), "lv_dp", "i64", "l.sub", [al_car(Bits), ['imm-i', 5]], Fx_1)
                    end,
                    Wr = case (Dp =:= nil orelse Dp =:= []) of
                        true -> nil;
                        false ->
                            xa_air_opt_loop_emit(
                                al_cdr(Dp),
                                "lv_wr",
                                "i64",
                                "call.rt",
                                [['imm-sym', "rt_w1d_vec_writable"], al_car(Dp)],
                                Fx_1
                            )
                    end,
                    Cw = case (Wr =:= nil orelse Wr =:= []) of
                        true -> nil;
                        false -> xa_air_opt_loop_emit(al_cdr(Wr), "lv_cw", "b1", "l.ne", [al_car(Wr), ['imm-i', 0]], Fx_1)
                    end,
                    case (Cw =:= nil orelse Cw =:= []) of
                        true -> nil;
                        false ->
                            xa_air_opt_lv_u_wchks(
                                al_cdr(Chks),
                                Cx,
                                al_cdr(Cw),
                                al_cons(al_car(Cw), Conds),
                                al_put(Seen, Key, true)
                            )
                    end
                end
            end
    end.

%% Tail-recursive worklist proof that every `(opnd tag-p depth)` item in `wl` stays inside signed `i32`.
% local
xa_air_opt_lv_in_range_p(Wl, IsU8, Cx, Lds, Acc) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> al_cons(true, Acc);
        false ->
            It = al_car(Wl),
            R = xa_air_opt_lv_u_res(al_nth(0, It), al_at(Cx, 3), 0),
            TagP = al_nth(1, It),
            D = al_nth(2, It),
            Fx = al_at(Cx, 1),
            Ev = case (D < 10) of
                true -> xa_air_opt_lv_ev(R, Cx, nil, xa_air_opt_loop_ms(#{}), nil, 0);
                false -> nil
            end,
            case (D > 10) of
                true -> nil;
                false -> case ((is_list(Ev) andalso Ev =/= []) andalso al_null(al_nth(3, Ev))) of
                    true -> xa_air_opt_lv_in_range_p(al_cdr(Wl), IsU8, Cx, Lds, al_cons(al_cons(R, TagP), Acc));
                    false -> case (not al_truthy(xa_air_opt_licm_var_p(R))) of
                        true -> nil;
                        false -> Op = xa_air_opt_loop_def_op(R, Fx),
                        Args = xa_air_opt_loop_def_args(R, Fx),
                        Msk = case al_truthy(TagP) of
                            true -> 2040;
                            false -> 255
                        end,
                        case ((not al_truthy(TagP)) andalso
                            (Op =:= "l.sar") andalso
                            (xa_list_len(Args) =:= 2) andalso
                            (al_nth(1, Args) =:= ['imm-i', 3])) of
                            true -> xa_air_opt_lv_in_range_p(
                                al_cons([al_nth(0, Args), true, al_wrap((D + 1))], al_cdr(Wl)),
                                IsU8,
                                Cx,
                                Lds,
                                Acc
                            );
                            false -> case (al_truthy(TagP) andalso
                                (Op =:= "l.shl") andalso
                                (xa_list_len(Args) =:= 2) andalso
                                (al_nth(1, Args) =:= ['imm-i', 3])) of
                                true -> xa_air_opt_lv_in_range_p(
                                    al_cons([al_nth(0, Args), nil, al_wrap((D + 1))], al_cdr(Wl)),
                                    IsU8,
                                    Cx,
                                    Lds,
                                    Acc
                                );
                                false -> case (al_truthy(IsU8) andalso
                                    (Op =:= "l.and") andalso
                                    (xa_list_len(Args) =:= 2) andalso
                                    ((xa_air_opt_loop_imm(al_nth(1, Args)) =:= Msk) orelse
                                        (xa_air_opt_loop_imm(al_nth(0, Args)) =:= Msk))) of
                                    true -> xa_air_opt_lv_in_range_p(al_cdr(Wl), IsU8, Cx, Lds, Acc);
                                    false -> case ((not al_truthy(TagP)) andalso
                                        (Op =:= case al_truthy(IsU8) of
                                            true -> "l.zext";
                                            false -> "l.sext"
                                        end) andalso
                                        (xa_list_len(Args) =:= 2) andalso
                                        al_truthy(xa_air_opt_licm_var_p(al_nth(1, Args))) andalso
                                        maps:is_key(al_nth(1, al_nth(1, Args)), Lds) andalso
                                        (al_str(al_nth(1, al_nth(0, xa_air_inst_args(al_cdr(maps:get(al_nth(1, al_nth(1, Args)), Lds, nil)))))) =:= case al_truthy(IsU8) of
                                            true -> "i8";
                                            false -> "i32"
                                        end)) of
                                        true -> xa_air_opt_lv_in_range_p(al_cdr(Wl), IsU8, Cx, Lds, Acc);
                                        false -> case (((Op =:= "l.xor") orelse (Op =:= "l.and") orelse (Op =:= "l.or")) andalso
                                            (xa_list_len(Args) =:= 2)) of
                                            true -> xa_air_opt_lv_in_range_p(
                                                [[al_nth(0, Args), TagP, al_wrap((D + 1))] | al_cons([al_nth(1, Args), TagP, al_wrap((D + 1))], al_cdr(Wl))],
                                                IsU8,
                                                Cx,
                                                Lds,
                                                Acc
                                            );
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

%% Emit D2 range checks for each `(op . tag-p)` scalar leaf of a proven `i32` (`is-u8 = nil`) or `u8` (`is-u8 = t`)
%% expression: returns `(conds . ms)` or nil.
% local
xa_air_opt_lv_u_rsc_chks(Scs, IsU8, Cx, Ms, Conds, Seen) ->
    case (Scs =:= nil orelse Scs =:= []) of
        true -> al_cons(Conds, Ms);
        false ->
            Sc = al_car(Scs),
            Key = (case al_truthy(IsU8) of
    true -> "ru8:";
    false -> "ri32:"
end ++ al_str(Sc)),
            Fx = al_at(Cx, 1),
            case maps:is_key(Key, Seen) of
                true -> xa_air_opt_lv_u_rsc_chks(al_cdr(Scs), IsU8, Cx, Ms, Conds, Seen);
                false ->
                    Ri = xa_air_opt_lv_ev(al_car(Sc), Cx, nil, Ms, nil, 0),
                    case ((Ri =:= nil orelse Ri =:= []) orelse al_truthy(al_nth(3, Ri))) of
                        true -> nil;
                        false ->
                            TagP = al_cdr(Sc),
                            Tl = case al_truthy(TagP) of
                                true -> xa_air_opt_loop_emit(al_nth(1, Ri), "lv_tl", "i64", "l.and", [al_nth(0, Ri), ['imm-i', 7]], Fx);
                                false -> nil
                            end,
                            Ct = case al_truthy(TagP) of
                                true -> xa_air_opt_loop_emit(al_cdr(Tl), "lv_tf", "b1", "l.eq", [al_car(Tl), ['imm-i', 0]], Fx);
                                false -> nil
                            end,
                            Su = case al_truthy(TagP) of
                                true -> xa_air_opt_loop_emit(al_cdr(Ct), "lv_su", "i64", "l.sar", [al_nth(0, Ri), ['imm-i', 3]], Fx);
                                false -> al_cons(al_nth(0, Ri), al_nth(1, Ri))
                            end,
                            Cs0 = case al_truthy(TagP) of
                                true -> al_cons(al_car(Ct), Conds);
                                false -> Conds
                            end,
                            case al_truthy(IsU8) of
                                true ->
                                    Cu = xa_air_opt_loop_emit(al_cdr(Su), "lv_r8", "b1", "l.ult", [al_car(Su), ['imm-i', 256]], Fx),
                                    xa_air_opt_lv_u_rsc_chks(
                                        al_cdr(Scs),
                                        IsU8,
                                        Cx,
                                        al_cdr(Cu),
                                        al_cons(al_car(Cu), Cs0),
                                        al_put(Seen, Key, true)
                                    );
                                false ->
                                    C1 = xa_air_opt_loop_emit(al_cdr(Su), "lv_r1", "b1", "l.ge", [al_car(Su), ['imm-i', -2147483648]], Fx),
                                    C2 = xa_air_opt_loop_emit(al_cdr(C1), "lv_r2", "b1", "l.le", [al_car(Su), ['imm-i', 2147483647]], Fx),
                                    xa_air_opt_lv_u_rsc_chks(
                                        al_cdr(Scs),
                                        IsU8,
                                        Cx,
                                        al_cdr(C2),
                                        [al_car(C2) | al_cons(al_car(C1), Cs0)],
                                        al_put(Seen, Key, true)
                                    )
                            end
                    end
            end
    end.

%% Hoist or statically discharge every `'r32-lo`/`'r32-hi`/`'r8` value-range check in `chks` (SLP plans only): returns
%% `(conds . ms)` or nil.
% local
xa_air_opt_lv_u_rchks(Chks, Cx, Lds, SlpP, Ms, Conds, Seen) ->
    case (Chks =:= nil orelse Chks =:= []) of
        true -> al_cons(Conds, Ms);
        false ->
            Ck = al_car(Chks),
            K = al_car(Ck),
            case (not ((K =:= 'r32-lo') orelse (K =:= 'r32-hi') orelse (K =:= r8))) of
                true -> xa_air_opt_lv_u_rchks(al_cdr(Chks), Cx, Lds, SlpP, Ms, Conds, Seen);
                false -> case (not al_truthy(SlpP)) of
                    true -> nil;
                    false -> IsU8 = (K =:= r8),
                    Pr = xa_air_opt_lv_in_range_p([[al_nth(1, Ck), nil, 0]], IsU8, Cx, Lds, nil),
                    case (Pr =:= nil orelse Pr =:= []) of
                        true -> nil;
                        false ->
                            Rc = xa_air_opt_lv_u_rsc_chks(al_cdr(Pr), IsU8, Cx, Ms, Conds, Seen),
                            case (Rc =:= nil orelse Rc =:= []) of
                                true -> nil;
                                false -> xa_air_opt_lv_u_rchks(al_cdr(Chks), Cx, Lds, SlpP, al_cdr(Rc), al_car(Rc), Seen)
                            end
                    end
                end
            end
    end.

%% Hoists every recorded check of a trace into dispatch conditions.
xa_air_opt_lv_u_hoist(Chks, Cx, X0, Xl, Ms, Lds, SlpP) ->
    Hw = xa_air_opt_lv_u_wchks(Chks, Cx, Ms, nil, #{}),
    Hr = case (Hw =:= nil orelse Hw =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_u_rchks(Chks, Cx, Lds, SlpP, al_cdr(Hw), al_car(Hw), #{})
    end,
    Gk = case (Hr =:= nil orelse Hr =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_u_bgroups(Chks, Cx, #{}, nil)
    end,
    Hb = case (Hr =:= nil orelse Hr =:= []) of
        true -> nil;
        false ->
            xa_air_opt_lv_u_bconds(
                lists:reverse(al_cdr(Gk)),
                al_car(Gk),
                Cx,
                X0,
                Xl,
                al_cdr(Hr),
                al_car(Hr),
                nil
            )
    end,
    case (Hb =:= nil orelse Hb =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_u_noflags(al_nth(2, Hb), al_nth(1, Hb), al_at(Cx, 1), al_nth(0, Hb))
    end.

%% Canonical index form (root . c) of main-arm integer operand `a`, its value being root + c.
% -spec xa_air_opt_lv_cn(any(), any(), integer()) -> any().
xa_air_opt_lv_cn(A, Cx, D) ->
    R = xa_air_opt_lv_u_res(A, al_at(Cx, 3), 0),
    case is_number(xa_air_opt_loop_imm(R)) of
        true -> al_cons(nil, xa_air_opt_loop_imm(R));
        false -> case (not al_truthy(xa_air_opt_licm_var_p(R))) of
            true -> nil;
            false -> case (D > 12) of
                true -> al_cons([v, al_nth(1, R)], 0);
                false -> xa_air_opt_lv_cn_var(al_nth(1, R), Cx, D)
            end
        end
    end.

%% Variable case of xa-air-opt-lv-cn.
% -spec xa_air_opt_lv_cn_var(any(), any(), integer()) -> any().
xa_air_opt_lv_cn_var(Vn, Cx, D) ->
    Fx = al_at(Cx, 1),
    Site = xa_air_opt_licm_site(Vn, al_at(Fx, 2), al_at(Fx, 0)),
    Ins = case (Site =:= nil orelse Site =:= []) of
        true -> nil;
        false -> al_nth(1, Site)
    end,
    Op = case (Ins =:= nil orelse Ins =:= []) of
        true -> "";
        false -> xa_air_opt_licm_opstr(xa_air_inst_op(Ins))
    end,
    Args = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ins)
    end,
    Two = (xa_list_len(Args) =:= 2),
    case (Site =:= nil orelse Site =:= []) of
        true -> nil;
        false -> case (not maps:is_key(al_nth(0, Site), al_at(al_at(Cx, 0), 1))) of
            true -> al_cons([o, Vn], 0);
            false -> case (Ins =:= nil orelse Ins =:= []) of
                true -> al_cons([hp, Vn], 0);
                false -> case (al_truthy(Two) andalso (Op =:= "l.add")) of
                    true -> xa_air_opt_lv_cn_comb(
                        xa_air_opt_lv_cn(al_nth(0, Args), Cx, al_wrap((D + 1))),
                        xa_air_opt_lv_cn(al_nth(1, Args), Cx, al_wrap((D + 1))),
                        1
                    );
                    false -> case (al_truthy(Two) andalso (Op =:= "l.sub")) of
                        true -> xa_air_opt_lv_cn_comb(
                            xa_air_opt_lv_cn(al_nth(0, Args), Cx, al_wrap((D + 1))),
                            xa_air_opt_lv_cn(al_nth(1, Args), Cx, al_wrap((D + 1))),
                            -1
                        );
                        false -> case (al_truthy(Two) andalso (Op =:= "l.sar") andalso (xa_air_opt_loop_imm(al_nth(1, Args)) =:= 3)) of
                            true -> xa_air_opt_lv_cn_sar(xa_air_opt_lv_cn(al_nth(0, Args), Cx, al_wrap((D + 1))), Cx);
                            false -> case ((Op =:= "l.val.bits") andalso (is_list(Args) andalso Args =/= [])) of
                                true -> X = xa_air_opt_lv_cn(al_car(Args), Cx, al_wrap((D + 1))),
                                case ((is_list(X) andalso X =/= []) andalso (not al_null(al_car(X))) andalso (al_cdr(X) =:= 0)) of
                                    true -> al_cons([bits, al_car(X)], 0);
                                    false -> al_cons([v, Vn], 0)
                                end;
                                false -> al_cons([v, Vn], 0)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Sum (sgn 1) or difference (sgn -1) of two canonical index forms, or nil.
% -spec xa_air_opt_lv_cn_comb(any(), any(), integer()) -> any().
xa_air_opt_lv_cn_comb(X, Y, Sgn) ->
    case ((X =:= nil orelse X =:= []) orelse (Y =:= nil orelse Y =:= [])) of
        true -> nil;
        false -> case al_null(al_car(Y)) of
            true -> al_cons(al_car(X), al_wrap((al_cdr(X) + al_wrap((Sgn * al_cdr(Y))))));
            false -> case (al_null(al_car(X)) andalso (Sgn =:= 1)) of
                true -> al_cons(al_car(Y), al_wrap((al_cdr(X) + al_cdr(Y))));
                false -> al_cons([
    case (Sgn =:= 1) of
        true -> add;
        false -> sub
    end,
    al_car(X),
    al_car(Y)
], al_wrap((al_cdr(X) + al_wrap((Sgn * al_cdr(Y))))))
            end
        end
    end.

%% Split of an untagging `(l.sar x 3)` of a canonical form: (('sar r) . c/8) when c is a multiple of 8, since floor((r
%% + 8k) / 8) = floor(r / 8) + k for the overflow-free indices the dispatch proves; else an opaque root.
xa_air_opt_lv_cn_sar(X, Cx) ->
    case (X =:= nil orelse X =:= []) of
        true -> nil;
        false -> case ((al_cdr(X) band 7) =:= 0) of
            true -> al_cons(case al_null(al_car(X)) of
    true -> nil;
    false -> [sar, al_car(X)]
end, al_wrap(al_div(al_cdr(X), 8)));
            false -> al_cons([sar3, al_car(X), al_cdr(X)], 0)
        end
    end.

%% True when every root of the worklist `wl` is a multiple of 8: raw bits of a `fix` value, or sums and differences.
xa_air_opt_lv_m8_p(Wl, Cx) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false ->
            R = al_car(Wl),
            case (R =:= nil orelse R =:= []) of
                true -> xa_air_opt_lv_m8_p(al_cdr(Wl), Cx);
                false -> case ((al_car(R) =:= add) orelse (al_car(R) =:= sub)) of
                    true -> xa_air_opt_lv_m8_p([al_nth(1, R) | al_cons(al_nth(2, R), al_cdr(Wl))], Cx);
                    false -> case ((al_car(R) =:= bits) andalso
                        al_pairp(al_nth(1, R)) andalso
                        ((al_car(al_nth(1, R)) =:= hp) orelse (al_car(al_nth(1, R)) =:= o)) andalso
                        al_truthy(xa_air_opt_licm_tag_p(
                            xa_air_opt_licm_facts_of(al_nth(1, al_nth(1, R)), al_at(al_at(Cx, 1), 2)),
                            "fix"
                        ))) of
                        true -> xa_air_opt_lv_m8_p(al_cdr(Wl), Cx);
                        false -> nil
                    end
                end
            end
    end.

%% Byte position (root . c) of an `l.loadx`/`l.storex` address `base + idx * sc` relative to its base.
% -spec xa_air_opt_lv_bpos(any(), integer(), any()) -> any().
xa_air_opt_lv_bpos(Idx, Sc, Cx) ->
    X = xa_air_opt_lv_cn(Idx, Cx, 0),
    case (X =:= nil orelse X =:= []) of
        true -> nil;
        false -> case (Sc =:= 1) of
            true -> X;
            false -> case (Sc =:= 4) of
                true -> case al_null(al_car(X)) of
                    true -> al_cons(nil, al_wrap((4 * al_cdr(X))));
                    false -> al_cons([x4, al_car(X)], al_wrap((4 * al_cdr(X))))
                end;
                false -> case (not (Sc =:= 8)) of
                    true -> nil;
                    false -> case al_null(al_car(X)) of
                        true -> al_cons(nil, al_wrap((8 * al_cdr(X))));
                        false -> case ((al_car(al_car(X)) =:= sar) andalso al_truthy(xa_air_opt_lv_m8_p([al_nth(1, al_car(X))], Cx))) of
                            true -> al_cons(al_nth(1, al_car(X)), al_wrap((8 * al_cdr(X))));
                            false -> al_cons([x8, al_car(X)], al_wrap((8 * al_cdr(X))))
                        end
                    end
                end
            end
        end
    end.

%% Fields (ety vterm root cb sc off val idx) of a raw packed-vector `l.loadx`/`l.storex`.
xa_air_opt_lv_mem(Ins, Cx) ->
    Args = xa_air_inst_args(Ins),
    St = (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.storex"),
    Ok = (xa_list_len(Args) =:= case al_truthy(St) of
    true -> 6;
    false -> 5
end),
    Ety = case (al_truthy(Ok) andalso
        al_pairp(al_nth(0, Args)) andalso
        (al_car(al_nth(0, Args)) =:= 'imm-type')) of
        true -> al_str(al_nth(1, al_nth(0, Args)));
        false -> ""
    end,
    Eb = xa_air_opt_lv_eb(Ety),
    Vt = case (al_truthy(Ok) andalso (Eb > 0)) of
        true -> xa_air_opt_lv_cn(al_nth(1, Args), Cx, 0);
        false -> nil
    end,
    Sc = case (al_truthy(Ok) andalso (Eb > 0)) of
        true -> xa_air_opt_loop_imm(al_nth(3, Args));
        false -> nil
    end,
    Off = case (al_truthy(Ok) andalso (Eb > 0)) of
        true -> xa_air_opt_loop_imm(al_nth(4, Args));
        false -> nil
    end,
    ScOk = (is_number(Sc) andalso ((Sc =:= Eb) orelse ((Eb =:= 8) andalso (Sc =:= 1)))),
    Bp = case al_truthy(ScOk) of
        true -> xa_air_opt_lv_bpos(al_nth(2, Args), Sc, Cx);
        false -> nil
    end,
    case ((Eb > 0) andalso
        (is_list(Vt) andalso Vt =/= []) andalso
        al_pairp(al_car(Vt)) andalso
        (al_cdr(Vt) =:= 0) andalso
        ((al_car(al_car(Vt)) =:= o) orelse
            ((al_car(al_car(Vt)) =:= hp) andalso maps:is_key(al_nth(1, al_car(Vt)), al_at(Cx, 6)))) andalso
        (xa_air_opt_licm_type_of(al_nth(1, al_car(Vt)), al_at(al_at(Cx, 1), 2)) =:= "val") andalso
        (is_list(Bp) andalso Bp =/= []) andalso
        is_number(Off)) of
        true ->
            [
                Ety,
                al_car(Vt),
                al_car(Bp),
                al_wrap((al_cdr(Bp) + Off)),
                Sc,
                Off,
                case al_truthy(St) of
                    true -> al_nth(5, Args);
                    false -> nil
                end,
                xa_air_opt_lv_u_res(al_nth(2, Args), al_at(Cx, 3), 0)
            ];
        false -> nil
    end.

%% Build an `'l` trace-load leaf `(list 'l vterm root cb sc off pos idx load-nm)` for load variable `lnm` of type
%% `ety`, or nil if `lnm` is not a matching trace load.
% local
xa_air_opt_lv_vt_ld(Lnm, Cx, Ety, Lds) ->
    case (not maps:is_key(Lnm, Lds)) of
        true -> nil;
        false ->
            M = xa_air_opt_lv_mem(al_cdr(maps:get(Lnm, Lds, nil)), Cx),
            case ((is_list(M) andalso M =/= []) andalso (al_nth(0, M) =:= Ety)) of
                true ->
                    [
                        l,
                        al_nth(1, M),
                        al_nth(2, M),
                        al_nth(3, M),
                        al_nth(4, M),
                        al_nth(5, M),
                        al_car(maps:get(Lnm, Lds, nil)),
                        al_nth(7, M),
                        Lnm
                    ];
                false -> nil
            end
    end.

%% True when operand `r` is IV-free in `cx` (can be materialized in the dispatch block).
% local
xa_air_opt_lv_vt_inv_p(R, Cx) ->
    E = xa_air_opt_lv_ev(R, Cx, nil, xa_air_opt_loop_ms(#{}), nil, 0),
    ((is_list(E) andalso E =/= []) andalso al_null(al_nth(3, E))).

%% Match one leaf of a widened `f32` op (`l.cvt.f64.f32` of a trace `f32` load, or an IV-free `f64` scalar guarded to
%% exact `f32` round-trip in D2): returns `'l` or `('if32 r)` or nil.
% local
xa_air_opt_lv_vt_f32_leaf(A, Cx, Lds) ->
    R = xa_air_opt_lv_u_res(A, al_at(Cx, 3), 0),
    Fx = al_at(Cx, 1),
    case (al_truthy(xa_air_opt_licm_var_p(R)) andalso
        (xa_air_opt_loop_def_op(R, Fx) =:= "l.cvt.f64.f32")) of
        true -> La = xa_air_opt_lv_u_res(al_car(xa_air_opt_loop_def_args(R, Fx)), al_at(Cx, 3), 0),
        case al_truthy(xa_air_opt_licm_var_p(La)) of
            true -> xa_air_opt_lv_vt_ld(al_nth(1, La), Cx, "f32", Lds);
            false -> nil
        end;
        false -> case (((not al_truthy(xa_air_opt_licm_var_p(R))) orelse
                (xa_air_opt_licm_type_of(al_nth(1, R), al_at(Fx, 2)) =:= "f64")) andalso
            al_truthy(xa_air_opt_lv_vt_inv_p(R, Cx))) of
            true -> [if32, R];
            false -> nil
        end
    end.

%% Match one operand of an explicit `f32` `l.fma` (raw trace `f32` load or IV-free `f32`): returns `'l`, `('i r)`, or nil.
% local
xa_air_opt_lv_vt_f32_raw(A, Cx, Lds) ->
    R = xa_air_opt_lv_u_res(A, al_at(Cx, 3), 0),
    Fx = al_at(Cx, 1),
    case (al_truthy(xa_air_opt_licm_var_p(R)) andalso maps:is_key(al_nth(1, R), Lds)) of
        true -> xa_air_opt_lv_vt_ld(al_nth(1, R), Cx, "f32", Lds);
        false -> case (al_truthy(xa_air_opt_licm_var_p(R)) andalso
            (xa_air_opt_licm_type_of(al_nth(1, R), al_at(Fx, 2)) =:= "f32") andalso
            al_truthy(xa_air_opt_lv_vt_inv_p(R, Cx))) of
            true -> [i, R];
            false -> nil
        end
    end.

%% Value tree of a stored `f32` operand `a`: IV-free `f32` fill, direct/widened-narrowed `f32` copy, single widened
%% `f64` op (`+`/`-`/`*`/`min`/`max`, zero double-rounding on `f32` leaves), or explicit `f32` `l.fma`.
% local
xa_air_opt_lv_vt_f32(A, Cx, Lds) ->
    R = xa_air_opt_lv_u_res(A, al_at(Cx, 3), 0),
    Fx = al_at(Cx, 1),
    Ty = case al_truthy(xa_air_opt_licm_var_p(R)) of
        true -> xa_air_opt_licm_type_of(al_nth(1, R), al_at(Fx, 2));
        false -> nil
    end,
    case (not (Ty =:= "f32")) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_lv_vt_inv_p(R, Cx)) of
            true -> [i, R];
            false -> case maps:is_key(al_nth(1, R), Lds) of
                true -> xa_air_opt_lv_vt_ld(al_nth(1, R), Cx, "f32", Lds);
                false -> case ((xa_air_opt_loop_def_op(R, Fx) =:= "l.fma") andalso
                    (xa_list_len(xa_air_opt_loop_def_args(R, Fx)) =:= 3)) of
                    true -> Fa = xa_air_opt_loop_def_args(R, Fx),
                    X = xa_air_opt_lv_vt_f32_raw(al_nth(0, Fa), Cx, Lds),
                    Y = case al_truthy(X) of
                        true -> xa_air_opt_lv_vt_f32_raw(al_nth(1, Fa), Cx, Lds);
                        false -> nil
                    end,
                    Z = case al_truthy(Y) of
                        true -> xa_air_opt_lv_vt_f32_raw(al_nth(2, Fa), Cx, Lds);
                        false -> nil
                    end,
                    case al_truthy(Z) of
                        true -> [f, "v.fma", X, Y, Z];
                        false -> nil
                    end;
                    false -> case (xa_air_opt_loop_def_op(R, Fx) =:= "l.cvt.f32.f64") of
                        true -> W = xa_air_opt_lv_u_res(al_car(xa_air_opt_loop_def_args(R, Fx)), al_at(Cx, 3), 0),
                        Wop = case al_truthy(xa_air_opt_licm_var_p(W)) of
                            true -> xa_air_opt_loop_def_op(W, Fx);
                            false -> ""
                        end,
                        Wa = case al_truthy(xa_air_opt_licm_var_p(W)) of
                            true -> xa_air_opt_loop_def_args(W, Fx);
                            false -> nil
                        end,
                        case (Wop =:= "l.cvt.f64.f32") of
                            true -> Ld = xa_air_opt_lv_u_res(al_car(Wa), al_at(Cx, 3), 0),
                            case (al_truthy(xa_air_opt_licm_var_p(Ld)) andalso maps:is_key(al_nth(1, Ld), Lds)) of
                                true -> Ll = xa_air_opt_lv_vt_ld(al_nth(1, Ld), Cx, "f32", Lds),
                                case al_truthy(Ll) of
                                    true -> [o, "v.add", Ll, ['if32-nz']];
                                    false -> nil
                                end;
                                false -> case (al_truthy(xa_air_opt_licm_var_p(Ld)) andalso (xa_air_opt_loop_def_op(Ld, Fx) =:= "l.fma")) of
                                    true -> xa_air_opt_lv_vt_f32(Ld, Cx, Lds);
                                    false -> nil
                                end
                            end;
                            false -> case ((xa_list_len(Wa) =:= 2) andalso
                                ((Wop =:= "l.fadd") orelse
                                    (Wop =:= "l.fsub") orelse
                                    (Wop =:= "l.fmul") orelse
                                    (Wop =:= "l.fmin") orelse
                                    (Wop =:= "l.fmax"))) of
                                true -> Vop = xa_air_opt_lv_map_vop(Wop, "f32"),
                                Lx = xa_air_opt_lv_vt_f32_leaf(al_nth(0, Wa), Cx, Lds),
                                Ly0 = xa_air_opt_lv_vt_f32_leaf(al_nth(1, Wa), Cx, Lds),
                                Ly = case ((is_list(Ly0) andalso Ly0 =/= []) andalso
                                    (al_car(Ly0) =:= l) andalso
                                    ((Vop =:= "v.min") orelse (Vop =:= "v.max"))) of
                                    true -> [o, "v.add", Ly0, ['if32-nz']];
                                    false -> Ly0
                                end,
                                case (al_truthy(Vop) andalso al_truthy(Lx) andalso al_truthy(Ly)) of
                                    true -> [o, Vop, Lx, Ly];
                                    false -> nil
                                end;
                                false -> nil
                            end
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Value tree inside a peeled `i32` (`is-u8 = nil`) or `i8` (`is-u8 = t`) expression of `i64` ops.
% local
% -spec xa_air_opt_lv_vt_subint(any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_vt_subint(A, IsU8, TagP, WrapP, Cx, Lds, D) ->
    R = xa_air_opt_lv_u_res(A, al_at(Cx, 3), 0),
    Fx = al_at(Cx, 1),
    Ety = case al_truthy(IsU8) of
        true -> "i8";
        false -> "i32"
    end,
    case (D > 10) of
        true -> nil;
        false -> case ((is_number(xa_air_opt_loop_imm(R)) orelse
                (al_truthy(xa_air_opt_licm_var_p(R)) andalso
                    (xa_air_opt_licm_type_of(al_nth(1, R), al_at(Fx, 2)) =:= "i64"))) andalso
            al_truthy(xa_air_opt_lv_vt_inv_p(R, Cx))) of
            true -> [
                case (not al_truthy(IsU8)) of
                    true -> ii32;
                    false -> case al_truthy(WrapP) of
                        true -> ii8w;
                        false -> ii8
                    end
                end,
                R,
                TagP
            ];
            false -> case (not al_truthy(xa_air_opt_licm_var_p(R))) of
                true -> nil;
                false -> Op = xa_air_opt_loop_def_op(R, Fx),
                Args = xa_air_opt_loop_def_args(R, Fx),
                case (al_truthy(TagP) andalso
                    (Op =:= "l.shl") andalso
                    (xa_list_len(Args) =:= 2) andalso
                    (al_nth(1, Args) =:= ['imm-i', 3])) of
                    true -> xa_air_opt_lv_vt_subint(al_nth(0, Args), IsU8, nil, WrapP, Cx, Lds, al_wrap((D + 1)));
                    false -> case ((not al_truthy(TagP)) andalso
                        (Op =:= case al_truthy(IsU8) of
                            true -> "l.zext";
                            false -> "l.sext"
                        end) andalso
                        (xa_list_len(Args) =:= 2)) of
                        true -> La = xa_air_opt_lv_u_res(al_nth(1, Args), al_at(Cx, 3), 0),
                        case al_truthy(xa_air_opt_licm_var_p(La)) of
                            true -> xa_air_opt_lv_vt_ld(al_nth(1, La), Cx, Ety, Lds);
                            false -> nil
                        end;
                        false -> case (al_truthy(IsU8) andalso
                            (not al_truthy(WrapP)) andalso
                            (D =:= 0) andalso
                            (Op =:= "l.and") andalso
                            (xa_list_len(Args) =:= 2) andalso
                            al_truthy(begin
                                Msk = case al_truthy(TagP) of
                                    true -> 2040;
                                    false -> 255
                                end,
                                ((xa_air_opt_loop_imm(al_nth(1, Args)) =:= Msk) orelse
                                    (xa_air_opt_loop_imm(al_nth(0, Args)) =:= Msk))
                            end)) of
                            true -> Msk_1 = case al_truthy(TagP) of
                                true -> 2040;
                                false -> 255
                            end,
                            In = case (xa_air_opt_loop_imm(al_nth(1, Args)) =:= Msk_1) of
                                true -> al_nth(0, Args);
                                false -> al_nth(1, Args)
                            end,
                            case (xa_air_opt_loop_def_op(In, Fx) =:= "l.add") of
                                true -> xa_air_opt_lv_vt_subint(In, true, TagP, true, Cx, Lds, al_wrap((D + 1)));
                                false -> nil
                            end;
                            false -> case ((xa_list_len(Args) =:= 2) andalso
                                ((Op =:= "l.xor") orelse
                                    (Op =:= "l.and") orelse
                                    (Op =:= "l.or") orelse
                                    (al_truthy(IsU8) andalso al_truthy(WrapP) andalso (Op =:= "l.add")))) of
                                true -> xa_air_opt_lv_vt_subint_bin(Op, Args, Ety, IsU8, TagP, WrapP, Cx, Lds, D);
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Mutual helper for binary ops inside `xa-air-opt-lv-vt-subint` (keeps `vt-subint` free of non-tail self-recursion).
% local
% -spec xa_air_opt_lv_vt_subint_bin(any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_vt_subint_bin(Op, Args, Ety, IsU8, TagP, WrapP, Cx, Lds, D) ->
    Vop = case (Op =:= "l.add") of
        true -> "v.add";
        false -> xa_air_opt_lv_map_vop(Op, Ety)
    end,
    Lx = xa_air_opt_lv_vt_subint(al_nth(0, Args), IsU8, TagP, WrapP, Cx, Lds, al_wrap((D + 1))),
    Ly = xa_air_opt_lv_vt_subint(al_nth(1, Args), IsU8, TagP, WrapP, Cx, Lds, al_wrap((D + 1))),
    case (al_truthy(Vop) andalso al_truthy(Lx) andalso al_truthy(Ly)) of
        true -> [o, Vop, Lx, Ly];
        false -> nil
    end.

%% Value tree of a stored `i32` or `i8` operand `a`: direct trace load, or `(l.trunc ety x)` (peeling `(l.sar y 3)`).
% local
xa_air_opt_lv_vt_int(A, Cx, Ety, Lds) ->
    R = xa_air_opt_lv_u_res(A, al_at(Cx, 3), 0),
    Fx = al_at(Cx, 1),
    IsU8 = (Ety =:= "i8"),
    Ty = case al_truthy(xa_air_opt_licm_var_p(R)) of
        true -> xa_air_opt_licm_type_of(al_nth(1, R), al_at(Fx, 2));
        false -> nil
    end,
    case (not (Ty =:= Ety)) of
        true -> nil;
        false -> case maps:is_key(al_nth(1, R), Lds) of
            true -> xa_air_opt_lv_vt_ld(al_nth(1, R), Cx, Ety, Lds);
            false -> case ((xa_air_opt_loop_def_op(R, Fx) =:= "l.trunc") andalso
                (xa_list_len(xa_air_opt_loop_def_args(R, Fx)) =:= 2)) of
                true -> Ta = xa_air_opt_lv_u_res(al_nth(1, xa_air_opt_loop_def_args(R, Fx)), al_at(Cx, 3), 0),
                SarP = case al_truthy(xa_air_opt_licm_var_p(Ta)) of
                    true ->
                        ((xa_air_opt_loop_def_op(Ta, Fx) =:= "l.sar") andalso
                            (al_nth(1, xa_air_opt_loop_def_args(Ta, Fx)) =:= ['imm-i', 3]));
                    false -> nil
                end,
                V0 = case al_truthy(SarP) of
                    true -> al_nth(0, xa_air_opt_loop_def_args(Ta, Fx));
                    false -> Ta
                end,
                xa_air_opt_lv_vt_subint(V0, IsU8, SarP, nil, Cx, Lds, 0);
                false -> case al_truthy(xa_air_opt_lv_vt_inv_p(R, Cx)) of
                    true -> [i, R];
                    false -> nil
                end
            end
        end
    end.

%% Value tree of lane operand `a` for SLP matching over element type `ety`.
% -spec xa_air_opt_lv_vt(any(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_vt(A, Cx, Ety, Lds, D) ->
    case (Ety =:= "f32") of
        true -> case (D =:= 0) of
            true -> xa_air_opt_lv_vt_f32(A, Cx, Lds);
            false -> nil
        end;
        false -> case ((Ety =:= "i32") orelse (Ety =:= "i8")) of
            true -> case (D =:= 0) of
                true -> xa_air_opt_lv_vt_int(A, Cx, Ety, Lds);
                false -> nil
            end;
            false -> R = xa_air_opt_lv_u_res(A, al_at(Cx, 3), 0),
            Fx = al_at(Cx, 1),
            Ty = case al_truthy(xa_air_opt_licm_var_p(R)) of
                true -> xa_air_opt_licm_type_of(al_nth(1, R), al_at(Fx, 2));
                false -> case is_number(xa_air_opt_loop_imm(R)) of
                    true -> "i64";
                    false -> nil
                end
            end,
            Inv = case (Ty =:= Ety) of
                true ->
                    case (D < 18) of true -> xa_air_opt_lv_vt_inv_p(R, Cx); false -> nil end;
                false -> nil
            end,
            case ((D > 18) orelse (not (Ty =:= Ety))) of
                true -> nil;
                false -> case al_truthy(Inv) of
                    true -> [i, R];
                    false -> case maps:is_key(al_nth(1, R), Lds) of
                        true -> xa_air_opt_lv_vt_ld(al_nth(1, R), Cx, Ety, Lds);
                        false -> xa_air_opt_lv_vt_op(R, Cx, Ety, Lds, D)
                    end
                end
            end
        end
    end.

%% Arithmetic node case of xa-air-opt-lv-vt. A negative product can only feed a store because it is emitted per lane.
% -spec xa_air_opt_lv_vt_op(any(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_vt_op(R, Cx, Ety, Lds, D) ->
    Ins = xa_air_opt_loop_def(al_nth(1, R), al_at(Cx, 1)),
    Op = case (Ins =:= nil orelse Ins =:= []) of
        true -> "";
        false -> xa_air_opt_licm_opstr(xa_air_inst_op(Ins))
    end,
    Args = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ins)
    end,
    Vop = case ((Ety =:= "f64") andalso (Op =:= "l.fmsub") andalso (D =:= 0)) of
        true -> "l.fmsub";
        false -> xa_air_opt_lv_map_vop(Op, Ety)
    end,
    Un = (Vop =:= "v.sqrt"),
    Ternary = ((Vop =:= "v.fma") orelse (Vop =:= "l.fmsub")),
    Site = xa_air_opt_licm_site(al_nth(1, R), al_at(al_at(Cx, 1), 2), al_at(al_at(Cx, 1), 0)),
    case ((Vop =:= nil orelse Vop =:= []) orelse
        (not (xa_list_len(Args) =:= case al_truthy(Un) of
            true -> 1;
            false -> case al_truthy(Ternary) of
                true -> 3;
                false -> 2
            end
        end)) orelse
        (Site =:= nil orelse Site =:= []) orelse
        (not maps:is_key(al_nth(0, Site), al_at(al_at(Cx, 0), 1)))) of
        true -> nil;
        false ->
            X = xa_air_opt_lv_vt(al_nth(0, Args), Cx, Ety, Lds, al_wrap((D + 1))),
            Y = case al_truthy(Un) of
                true -> nil;
                false -> xa_air_opt_lv_vt(al_nth(1, Args), Cx, Ety, Lds, al_wrap((D + 1)))
            end,
            Z = case al_truthy(Ternary) of
                true -> xa_air_opt_lv_vt(al_nth(2, Args), Cx, Ety, Lds, al_wrap((D + 1)));
                false -> nil
            end,
            case (X =:= nil orelse X =:= []) of
                true -> nil;
                false -> case al_truthy(Un) of
                    true -> [u, Vop, X];
                    false -> case (Y =:= nil orelse Y =:= []) of
                        true -> nil;
                        false -> case al_truthy(Ternary) of
                            true -> case (Z =:= nil orelse Z =:= []) of
                                true -> nil;
                                false -> [f, Vop, X, Y, Z]
                            end;
                            false -> [o, Vop, X, Y]
                        end
                    end
                end
            end
    end.

%% True when `node` is any SLP invariant leaf (`'i`, `'if32`, `'if32-nz`, `'ii32`, `'ii8`, or `'ii8w`).
% local
xa_air_opt_lv_vt_inv_node_p(Node) ->
    ((is_list(Node) andalso Node =/= []) andalso
        ((al_car(Node) =:= i) orelse
            (al_car(Node) =:= if32) orelse
            (al_car(Node) =:= 'if32-nz') orelse
            (al_car(Node) =:= ii32) orelse
            (al_car(Node) =:= ii8) orelse
            (al_car(Node) =:= ii8w))).

%% Dispatch-table invariant payload for an invariant leaf node: operand itself for `'i`, whole node for typed scalars.
% local
xa_air_opt_lv_vt_inv_key(Node) ->
    case (al_car(Node) =:= i) of
        true -> al_nth(1, Node);
        false -> Node
    end.

%% True when value tree `y` of lane l equals tree `x` of lane 0 with every load's byte position advanced by `eb * l`
%% (worklist `wl` of tree pairs).
% -spec xa_air_opt_lv_vt_eq(any(), integer(), integer()) -> any().
xa_air_opt_lv_vt_eq(Wl, L, Eb) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false ->
            X = al_car(al_car(Wl)),
            Y = al_cdr(al_car(Wl)),
            case ((X =:= nil orelse X =:= []) orelse
                (Y =:= nil orelse Y =:= []) orelse
                (not (al_car(X) =:= al_car(Y)))) of
                true -> nil;
                false -> case al_truthy(xa_air_opt_lv_vt_inv_node_p(X)) of
                    true -> case (X =:= Y) of
                        true -> xa_air_opt_lv_vt_eq(al_cdr(Wl), L, Eb);
                        false -> nil
                    end;
                    false -> case (al_car(X) =:= l) of
                        true -> case ((al_nth(1, X) =:= al_nth(1, Y)) andalso
                            (al_nth(2, X) =:= al_nth(2, Y)) andalso
                            (al_wrap((al_nth(3, X) + al_wrap((Eb * L)))) =:= al_nth(3, Y)) andalso
                            (al_nth(4, X) =:= al_nth(4, Y))) of
                            true -> xa_air_opt_lv_vt_eq(al_cdr(Wl), L, Eb);
                            false -> nil
                        end;
                        false -> case ((al_car(X) =:= o) orelse (al_car(X) =:= f)) of
                            true -> case (al_nth(1, X) =:= al_nth(1, Y)) of
                                true ->
                                    Rest = case (al_car(X) =:= f) of
                                        true -> al_cons(al_cons(al_nth(4, X), al_nth(4, Y)), al_cdr(Wl));
                                        false -> al_cdr(Wl)
                                    end,
                                    xa_air_opt_lv_vt_eq(
                                        [al_cons(al_nth(2, X), al_nth(2, Y)) | al_cons(al_cons(al_nth(3, X), al_nth(3, Y)), Rest)],
                                        L,
                                        Eb
                                    );
                                false -> nil
                            end;
                            false -> case (al_car(X) =:= u) of
                                true -> case (al_nth(1, X) =:= al_nth(1, Y)) of
                                    true -> xa_air_opt_lv_vt_eq(al_cons(al_cons(al_nth(2, X), al_nth(2, Y)), al_cdr(Wl)), L, Eb);
                                    false -> nil
                                end;
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Load leaves ('l ...) and invariant leaves of the value trees in worklist `wl` (a unary node's missing second child
%% is nil and skipped): returns (loads . invs).
xa_air_opt_lv_vt_leaves(Wl, Lds, Invs) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> al_cons(Lds, Invs);
        false -> case al_null(al_car(Wl)) of
            true -> xa_air_opt_lv_vt_leaves(al_cdr(Wl), Lds, Invs);
            false -> case (al_car(al_car(Wl)) =:= l) of
                true -> xa_air_opt_lv_vt_leaves(al_cdr(Wl), al_cons(al_car(Wl), Lds), Invs);
                false -> case al_truthy(xa_air_opt_lv_vt_inv_node_p(al_car(Wl))) of
                    true -> xa_air_opt_lv_vt_leaves(al_cdr(Wl), Lds, al_cons(xa_air_opt_lv_vt_inv_key(al_car(Wl)), Invs));
                    false -> case (al_car(al_car(Wl)) =:= f) of
                        true -> xa_air_opt_lv_vt_leaves((al_cdr(al_cdr(al_car(Wl))) ++ al_cdr(Wl)), Lds, Invs);
                        false -> xa_air_opt_lv_vt_leaves(
                            [al_nth(2, al_car(Wl)) | al_cons(al_nth(3, al_car(Wl)), al_cdr(Wl))],
                            Lds,
                            Invs
                        )
                    end
                end
            end
        end
    end.

%% Store entries `(pos inst ety vterm root cb sc off val idx)` of the trace store records `sts`.
xa_air_opt_lv_slp_ents(Sts, Cx, Acc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            M = xa_air_opt_lv_mem(al_cdr(al_car(Sts)), Cx),
            case ((M =:= nil orelse M =:= []) orelse al_null(al_nth(6, M))) of
                true -> nil;
                false ->
                    xa_air_opt_lv_slp_ents(
                        al_cdr(Sts),
                        Cx,
                        al_cons([al_car(al_car(Sts)) | al_cons(al_cdr(al_car(Sts)), M)], Acc)
                    )
            end
    end.

%% Store entry of `es` with the least byte position (ties keep the earlier one).
xa_air_opt_lv_slp_min(Es, Best) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Best;
        false -> case (al_nth(5, al_car(Es)) < al_nth(5, Best)) of
            true -> xa_air_opt_lv_slp_min(al_cdr(Es), al_car(Es));
            false -> xa_air_opt_lv_slp_min(al_cdr(Es), Best)
        end
    end.

%% Lane map ((cb - c0) / eb -> store entry) when every entry of `es` shares the element type, vector, root, scale and
%% displacement of `first` and the byte positions are distinct multiples of `eb` above c0 within g lanes; else nil.
% -spec xa_air_opt_lv_slp_lanes(any(), any(), integer(), integer(), integer(), any()) -> any().
xa_air_opt_lv_slp_lanes(Es, First, C0, G, Eb, M) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> M;
        false ->
            E = al_car(Es),
            Dc = al_wrap((al_nth(5, E) - C0)),
            K = al_wrap(al_div(Dc, Eb)),
            case ((not (al_wrap((K * Eb)) =:= Dc)) orelse
                (K < 0) orelse
                (K >= G) orelse
                maps:is_key(K, M) orelse
                (not (al_nth(2, E) =:= al_nth(2, First))) orelse
                (not (al_nth(3, E) =:= al_nth(3, First))) orelse
                (not (al_nth(4, E) =:= al_nth(4, First))) orelse
                (not (al_nth(6, E) =:= al_nth(6, First)))) of
                true -> nil;
                false -> xa_air_opt_lv_slp_lanes(al_cdr(Es), First, C0, G, Eb, al_put(M, K, E))
            end
    end.

%% Value trees of lanes l..g-1, each checked against lane 0's tree `t0` advanced by its lane: returns all trees or nil.
% -spec xa_air_opt_lv_slp_trees(any(), integer(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_slp_trees(Lanes, L, G, Eb, Cx, Ety, Lds, T0, Acc) ->
    case (L >= G) of
        true -> Acc;
        false ->
            Tl = xa_air_opt_lv_vt(al_nth(8, maps:get(L, Lanes, nil)), Cx, Ety, Lds, 0),
            case ((not (Tl =:= nil orelse Tl =:= [])) andalso
                al_truthy(xa_air_opt_lv_vt_eq([al_cons(T0, Tl)], L, Eb))) of
                true -> xa_air_opt_lv_slp_trees(Lanes, al_wrap((L + 1)), G, Eb, Cx, Ety, Lds, T0, al_cons(Tl, Acc));
                false -> nil
            end
    end.

%% True when no store entry of `es` before trace position `pos` writes byte position `c`.
% -spec xa_air_opt_lv_slp_unwritten_p(any(), integer(), integer()) -> any().
xa_air_opt_lv_slp_unwritten_p(Es, Pos, C) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> true;
        false -> case ((al_nth(0, al_car(Es)) < Pos) andalso (al_nth(5, al_car(Es)) =:= C)) of
            true -> nil;
            false -> xa_air_opt_lv_slp_unwritten_p(al_cdr(Es), Pos, C)
        end
    end.

%% Same-vector screen of load leaf `x` against the lane group `gr` (#(g lanes dterm droot trees es c0 early)).
% -spec xa_air_opt_lv_ms_same_p(any(), any(), any(), integer(), integer()) -> any().
xa_air_opt_lv_ms_same_p(X, Gr, Mode, U, Eb) ->
    E = al_car(al_at(Gr, 5)),
    Dc = al_wrap((al_at(Gr, 6) - al_nth(3, X))),
    K = al_wrap(al_div(Dc, Eb)),
    case (al_nth(2, X) =:= al_at(Gr, 3)) of
        true ->
            case (al_wrap((K * Eb)) =:= Dc) of
                true ->
                    case (Mode =:= u) of
                        true -> xa_air_opt_lv_slp_unwritten_p(al_at(Gr, 5), al_nth(6, X), al_nth(3, X));
                        false -> case (Mode =:= s2) of
                            true -> case al_truthy(xa_air_opt_lv_slp_unwritten_p(al_at(Gr, 5), al_nth(6, X), al_nth(3, X))) of
                                true ->
                                    (not ((K >= 1) andalso (K < al_wrap((2 * U)))));
                                false -> nil
                            end;
                            false -> (not (((K >= 1) andalso (K < U)) orelse ((K =:= 0) andalso (al_nth(6, X) > al_nth(0, E)))))
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Vector pair list `ps` with the unordered pair (a . b) added unless present.
xa_air_opt_lv_pair_plus_(A, B, Ps) ->
    case (al_truthy(xa_air_opt_lv_mem_op_p(al_cons(A, B), Ps)) orelse
        al_truthy(xa_air_opt_lv_mem_op_p(al_cons(B, A), Ps))) of
        true -> Ps;
        false -> al_cons(al_cons(A, B), Ps)
    end.

%% Same-vector runtime non-overlap guard record `('noov d-idx d-sc d-off l-idx l-sc l-off wbytes lbef)` for a single-latch
%% `'s` load `x` reading group `gr`'s vector at a distinct root advancing `eb` bytes/iter; nil when unsupported.
% local
% -spec xa_air_opt_lv_ms_noov(any(), any(), integer(), integer()) -> any().
xa_air_opt_lv_ms_noov(X, Gr, Eb, Vf) ->
    E = al_car(al_at(Gr, 5)),
    Wbytes = al_wrap((al_wrap((2 * Vf)) * Eb)),
    case ((Wbytes > 0) andalso (not al_null(al_nth(9, E))) andalso (not al_null(al_nth(7, X)))) of
        true ->
            [
                noov,
                al_nth(9, E),
                al_nth(6, E),
                al_nth(7, E),
                al_nth(7, X),
                al_nth(4, X),
                al_nth(5, X),
                Wbytes,
                (al_nth(6, X) < al_nth(0, E))
            ];
        false -> nil
    end.

%% Load leaf `x` against the lane groups `gs`: a group whose vector it reads must pass xa-air-opt-lv-ms-same-p (or emit
%% a `'noov` runtime offset guard on `'s`), every other group's vector is paired for a dispatch inequality test.
% -spec xa_air_opt_lv_ms_x(any(), any(), any(), integer(), integer(), integer(), any()) -> any().
xa_air_opt_lv_ms_x(X, Gs, Mode, U, Eb, Vf, Ps) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> Ps;
        false -> case (al_nth(1, X) =:= al_at(al_car(Gs), 2)) of
            true -> case al_truthy(xa_air_opt_lv_ms_same_p(X, al_car(Gs), Mode, U, Eb)) of
                true -> xa_air_opt_lv_ms_x(X, al_cdr(Gs), Mode, U, Eb, Vf, Ps);
                false -> case (Mode =:= s) of
                    true -> Nv = xa_air_opt_lv_ms_noov(X, al_car(Gs), Eb, Vf),
                    case (Nv =:= nil orelse Nv =:= []) of
                        true -> no;
                        false ->
                            xa_air_opt_lv_ms_x(
                                X,
                                al_cdr(Gs),
                                Mode,
                                U,
                                Eb,
                                Vf,
                                case al_truthy(xa_air_opt_lv_mem_op_p(Nv, Ps)) of
                                    true -> Ps;
                                    false -> al_cons(Nv, Ps)
                                end
                            )
                    end;
                    false -> no
                end
            end;
            false -> xa_air_opt_lv_ms_x(
                X,
                al_cdr(Gs),
                Mode,
                U,
                Eb,
                Vf,
                xa_air_opt_lv_pair_plus_([var, al_nth(1, al_at(al_car(Gs), 2))], [var, al_nth(1, al_nth(1, X))], Ps)
            )
        end
    end.

%% Alias and coverage screen of the load leaves `ls` against the lane groups `gs` (xa-air-opt-lv-ms-x).
% -spec xa_air_opt_lv_ms_alias(any(), any(), any(), any(), integer(), integer(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_lv_ms_alias(Ls, Gs, Mode, Cx, C, U, Eb, Vf, Chk, Poss, Ps) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> al_cons(Poss, Ps);
        false ->
            X = al_car(Ls),
            Ok = case (Mode =:= u) of
                true -> maps:is_key(xa_air_opt_lv_slp_idx_key(al_nth(7, X), al_at(Cx, 3), al_at(Cx, 1)), Chk);
                false -> case (Mode =:= s2) of
                    true -> (xa_air_opt_lv_dv(al_nth(2, X), Cx, C, 0) =:= al_wrap((2 * Eb)));
                    false -> (xa_air_opt_lv_dv(al_nth(2, X), Cx, C, 0) =:= Eb)
                end
            end,
            P2 = case al_truthy(Ok) of
                true -> xa_air_opt_lv_ms_x(X, Gs, Mode, U, Eb, Vf, Ps);
                false -> no
            end,
            case (P2 =:= no) of
                true -> nil;
                false ->
                    xa_air_opt_lv_ms_alias(
                        al_cdr(Ls),
                        Gs,
                        Mode,
                        Cx,
                        C,
                        U,
                        Eb,
                        Vf,
                        Chk,
                        al_put(Poss, al_nth(6, X), true),
                        P2
                    )
            end
    end.

%% Inequality pairs `ps` extended with every pair of lane-group vectors (`rest` the groups after the first of `gs`):
%% 'no when two groups store the same vector, which a dispatch could not order.
xa_air_opt_lv_ms_gpairs(Gs, Rest, Ps) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> Ps;
        false -> case (Rest =:= nil orelse Rest =:= []) of
            true -> xa_air_opt_lv_ms_gpairs(
                al_cdr(Gs),
                case al_pairp(al_cdr(Gs)) of
                    true -> al_cdr(al_cdr(Gs));
                    false -> nil
                end,
                Ps
            );
            false -> case (al_at(al_car(Gs), 2) =:= al_at(al_car(Rest), 2)) of
                true -> no;
                false -> xa_air_opt_lv_ms_gpairs(
                    Gs,
                    al_cdr(Rest),
                    xa_air_opt_lv_pair_plus_(
                        [var, al_nth(1, al_at(al_car(Gs), 2))],
                        [var, al_nth(1, al_at(al_car(Rest), 2))],
                        Ps
                    )
                )
            end
        end
    end.

%% Value trees of every lane group of `gs`, appended in group order.
xa_air_opt_lv_ms_trees(Gs, Acc) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> Acc;
        false -> xa_air_opt_lv_ms_trees(al_cdr(Gs), (Acc ++ al_at(al_car(Gs), 4)))
    end.

%% True when a load leaf of `ls` reads vector `dterm`.
xa_air_opt_lv_ms_ld_p(Ls, Dterm) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> nil;
        false -> case (al_nth(1, al_car(Ls)) =:= Dterm) of
            true -> true;
            false -> xa_air_opt_lv_ms_ld_p(al_cdr(Ls), Dterm)
        end
    end.

%% Lane groups `gs` with field 7 set: true when a single-latch group's vector no later group's value trees load, so
%% its stores may follow its own values at once (other vectors are proven distinct); two-latch groups store last.
xa_air_opt_lv_ms_early(Gs, Mode, Acc) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Gr = al_car(Gs),
            Ok = ((Mode =:= s) andalso
                (not al_truthy(xa_air_opt_lv_ms_ld_p(
                    al_car(xa_air_opt_lv_vt_leaves(xa_air_opt_lv_ms_trees(al_cdr(Gs), nil), nil, nil)),
                    al_at(Gr, 2)
                )))),
            xa_air_opt_lv_ms_early(
                al_cdr(Gs),
                Mode,
                al_cons(al_vec([
                    al_at(Gr, 0),
                    al_at(Gr, 1),
                    al_at(Gr, 2),
                    al_at(Gr, 3),
                    al_at(Gr, 4),
                    al_at(Gr, 5),
                    al_at(Gr, 6),
                    Ok
                ]), Acc)
            )
    end.

%% Invariant first operands (deduplicated) of the `v.add`/`v.mul` nodes of the value trees in worklist `wl`.
xa_air_opt_lv_nn_scan(Wl, Acc) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Acc;
        false -> case al_null(al_car(Wl)) of
            true -> xa_air_opt_lv_nn_scan(al_cdr(Wl), Acc);
            false -> case (al_car(al_car(Wl)) =:= o) of
                true -> X = al_car(Wl),
                A = al_nth(2, X),
                Hit = (((al_nth(1, X) =:= "v.add") orelse (al_nth(1, X) =:= "v.mul")) andalso
                    (al_car(A) =:= i) andalso
                    (not al_truthy(xa_air_opt_lv_mem_op_p(al_nth(1, A), Acc)))),
                xa_air_opt_lv_nn_scan(
                    [al_nth(2, X) | al_cons(al_nth(3, X), al_cdr(Wl))],
                    case al_truthy(Hit) of
                        true -> al_cons(al_nth(1, A), Acc);
                        false -> Acc
                    end
                );
                false -> case (al_car(al_car(Wl)) =:= u) of
                    true -> xa_air_opt_lv_nn_scan(al_cons(al_nth(2, al_car(Wl)), al_cdr(Wl)), Acc);
                    false -> xa_air_opt_lv_nn_scan(al_cdr(Wl), Acc)
                end
            end
        end
    end.

%% Plan #(ety u groups pairs invs mode nn) of the lane groups `gs` (nil on failure) whose load leaves pass the alias.
% -spec xa_air_opt_lv_ms_plan(any(), any(), integer(), any(), any(), integer(), any(), any()) -> any().
xa_air_opt_lv_ms_plan(Gs, Ety, U, Mode, Cx, C, Chk, Lds) ->
    Eb = xa_air_opt_lv_eb(Ety),
    Vf = xa_air_opt_lv_vf(Ety),
    Ts = case ((Gs =:= nil orelse Gs =:= []) orelse (Eb =< 0)) of
        true -> nil;
        false -> xa_air_opt_lv_ms_trees(Gs, nil)
    end,
    Lv = case (Ts =:= nil orelse Ts =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_vt_leaves(Ts, nil, nil)
    end,
    Gp = case (Ts =:= nil orelse Ts =:= []) of
        true -> no;
        false -> xa_air_opt_lv_ms_gpairs(Gs, al_cdr(Gs), nil)
    end,
    Al = case (Gp =:= no) of
        true -> nil;
        false -> xa_air_opt_lv_ms_alias(al_car(Lv), Gs, Mode, Cx, C, U, Eb, Vf, Chk, #{}, Gp)
    end,
    case ((Al =:= nil orelse Al =:= []) orelse (not (al_len(al_car(Al)) =:= al_len(Lds)))) of
        true -> nil;
        false ->
            al_vec([
                Ety,
                U,
                xa_air_opt_lv_ms_early(Gs, Mode, nil),
                al_cdr(Al),
                al_cdr(Lv),
                Mode,
                case ((Ety =:= "f64") orelse (Ety =:= "f32")) of
                    true -> xa_air_opt_lv_nn_scan(Ts, nil);
                    false -> nil
                end
            ])
    end.

%% Canonical bounds-check key for `op`: normalizes `(l.val.bits v)` of a non-pointer `v` to `"vb:<v>"`.
xa_air_opt_lv_slp_idx_key(Op, Pb, Fx) ->
    Da = case (xa_air_opt_loop_def_op(Op, Fx) =:= "l.val.bits") of
        true -> xa_air_opt_loop_def_args(Op, Fx);
        false -> nil
    end,
    V = case ((is_list(Da) andalso Da =/= []) andalso al_null(al_cdr(Da))) of
        true -> xa_air_opt_lv_u_res(al_car(Da), Pb, 0);
        false -> nil
    end,
    case (al_truthy(xa_air_opt_licm_var_p(V)) andalso
        al_truthy(xa_air_opt_bw_nonptr_p(al_nth(1, V), Fx))) of
        true -> ("vb:" ++ al_nth(1, V));
        false -> al_str(Op)
    end.

%% Map of the resolved index operands (canonicalized keys) of the bounds checks among `chks`.
xa_air_opt_lv_slp_chk(Chks, Pb, Fx, M) ->
    case (Chks =:= nil orelse Chks =:= []) of
        true -> M;
        false -> case (al_car(al_car(Chks)) =:= b) of
            true -> xa_air_opt_lv_slp_chk(
                al_cdr(Chks),
                Pb,
                Fx,
                al_put(M, xa_air_opt_lv_slp_idx_key(xa_air_opt_lv_u_res(al_nth(1, al_car(Chks)), Pb, 0), Pb, Fx), true)
            );
            false -> xa_air_opt_lv_slp_chk(al_cdr(Chks), Pb, Fx, M)
        end
    end.

%% True when the index of every store entry of `es` is a checked index of `chk`.
xa_air_opt_lv_slp_st_chk_p(Es, Chk, Pb, Fx) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> true;
        false -> case maps:is_key(xa_air_opt_lv_slp_idx_key(al_nth(9, al_car(Es)), Pb, Fx), Chk) of
            true -> xa_air_opt_lv_slp_st_chk_p(al_cdr(Es), Chk, Pb, Fx);
            false -> nil
        end
    end.

%% True when operand `a` is in the list `xs`.
xa_air_opt_lv_mem_op_p(A, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (A =:= al_car(Xs)) of
            true -> true;
            false -> xa_air_opt_lv_mem_op_p(A, al_cdr(Xs))
        end
    end.

%% Store entries `es` (in trace order) partitioned by element type, vector, root, scale and displacement into
%% lane-group candidates, in first-seen order (`keys` reversed), entries in trace order.
xa_air_opt_lv_slp_part(Es, Keys, M) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> xa_air_opt_lv_slp_part_out(Keys, M, nil);
        false ->
            E = al_car(Es),
            K = al_str([al_nth(2, E), al_nth(3, E), al_nth(4, E), al_nth(6, E)]),
            xa_air_opt_lv_slp_part(
                al_cdr(Es),
                case maps:is_key(K, M) of
                    true -> Keys;
                    false -> al_cons(K, Keys)
                end,
                al_put(M, K, al_cons(E, maps:get(K, M, nil)))
            )
    end.

%% Partitions of `m` for the reversed key list `rk`, returned in first-seen order with entries in trace order.
xa_air_opt_lv_slp_part_out(Rk, M, Acc) ->
    case (Rk =:= nil orelse Rk =:= []) of
        true -> Acc;
        false -> xa_air_opt_lv_slp_part_out(al_cdr(Rk), M, al_cons(lists:reverse(maps:get(al_car(Rk), M, nil)), Acc))
    end.

%% Lane groups #(g lanes dterm droot trees es c0 early) of the store partitions `ps` of a two-latch trace.
xa_air_opt_lv_slp_gbuild(Ps, Cx, Ety, Lds, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Eb = xa_air_opt_lv_eb(Ety),
            Vf = xa_air_opt_lv_vf(Ety),
            Es = al_car(Ps),
            G = xa_list_len(Es),
            First = xa_air_opt_lv_slp_min(al_cdr(Es), al_car(Es)),
            Lanes = case ((Eb > 0) andalso
                (G >= Vf) andalso
                (G =< al_wrap((8 * Vf))) andalso
                (al_mod(G, Vf) =:= 0) andalso
                (al_nth(2, First) =:= Ety)) of
                true -> xa_air_opt_lv_slp_lanes(Es, First, al_nth(5, First), G, Eb, #{});
                false -> nil
            end,
            T0 = case (Lanes =:= nil orelse Lanes =:= []) of
                true -> nil;
                false -> xa_air_opt_lv_vt(al_nth(8, maps:get(0, Lanes, nil)), Cx, Ety, Lds, 0)
            end,
            Ts = case (T0 =:= nil orelse T0 =:= []) of
                true -> nil;
                false -> xa_air_opt_lv_slp_trees(Lanes, 1, G, Eb, Cx, Ety, Lds, T0, [T0])
            end,
            case (Ts =:= nil orelse Ts =:= []) of
                true -> nil;
                false ->
                    xa_air_opt_lv_slp_gbuild(
                        al_cdr(Ps),
                        Cx,
                        Ety,
                        Lds,
                        al_cons(al_vec([G, Lanes, al_nth(3, First), al_nth(4, First), Ts, Es, al_nth(5, First), nil]), Acc)
                    )
            end
    end.

%% SLP plan (xa-air-opt-lv-ms-plan) of a two-latch trace with walk state `ws`.
xa_air_opt_lv_slp_plan(Ws, Cx) ->
    Es = xa_air_opt_lv_slp_ents(lists:reverse(al_at(Ws, 4)), Cx, nil),
    Chk = xa_air_opt_lv_slp_chk(al_at(Ws, 5), al_at(Ws, 1), al_at(Cx, 1), #{}),
    Ety = case (is_list(Es) andalso Es =/= []) of
        true -> al_nth(2, al_car(Es));
        false -> ""
    end,
    Ps = case ((is_list(Es) andalso Es =/= []) andalso
        al_truthy(xa_air_opt_lv_slp_st_chk_p(Es, Chk, al_at(Ws, 1), al_at(Cx, 1)))) of
        true -> xa_air_opt_lv_slp_part(Es, nil, #{});
        false -> nil
    end,
    Gs = case ((is_list(Ps) andalso Ps =/= []) andalso (xa_list_len(Ps) =< 4)) of
        true -> xa_air_opt_lv_slp_gbuild(Ps, Cx, Ety, al_at(Ws, 3), nil);
        false -> nil
    end,
    xa_air_opt_lv_ms_plan(Gs, Ety, 0, u, Cx, 0, Chk, al_at(Ws, 3)).

%% Byte offset `idx * sc + off` of renamed element index `idx` (`sc` 1, 4, or 8): returns (opnd . ms).
% -spec xa_air_opt_lv_sv_boff(any(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_sv_boff(Idx, Sc, Off, Env, Pb, Ms, Fx) ->
    Ri = xa_air_opt_subst_op(xa_air_opt_lv_u_res(Idx, Pb, 0), Env),
    Sh = case (Sc =:= 8) of
        true -> xa_air_opt_loop_emit(Ms, "lv_sh", "i64", "l.shl", [Ri, ['imm-i', 3]], Fx);
        false -> case (Sc =:= 4) of
            true -> xa_air_opt_loop_emit(Ms, "lv_s4", "i64", "l.shl", [Ri, ['imm-i', 2]], Fx);
            false -> al_cons(Ri, Ms)
        end
    end,
    xa_air_opt_loop_emit(al_cdr(Sh), "lv_bo", "i64", "l.add", [al_car(Sh), ['imm-i', Off]], Fx).

%% Rematerializable `f64` constant descriptor `('bc imm-i)` or `('dl imm-data off)` for in-body broadcast, else nil.
% local
xa_air_opt_lv_kc_info(Op, Fx) ->
    Ins = case al_truthy(xa_air_opt_licm_var_p(Op)) of
        true -> xa_air_opt_loop_def(al_nth(1, Op), Fx);
        false -> nil
    end,
    Iop = case (Ins =:= nil orelse Ins =:= []) of
        true -> "";
        false -> xa_air_opt_licm_opstr(xa_air_inst_op(Ins))
    end,
    Ia = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ins)
    end,
    case ((Iop =:= "l.bitcast") andalso
        (xa_list_len(Ia) =:= 2) andalso
        al_pairp(al_nth(1, Ia)) andalso
        (al_car(al_nth(1, Ia)) =:= 'imm-i')) of
        true -> [bc, al_nth(1, Ia)];
        false -> case ((Iop =:= "l.load") andalso
            (xa_list_len(Ia) =:= 3) andalso
            al_truthy(xa_air_opt_licm_var_p(al_nth(1, Ia))) andalso
            is_number(xa_air_opt_loop_imm(al_nth(2, Ia)))) of
            true -> Di = xa_air_opt_loop_def(al_nth(1, al_nth(1, Ia)), Fx),
            Da = case ((not (Di =:= nil orelse Di =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_inst_op(Di)) =:= "h.const")) of
                true -> xa_air_inst_args(Di);
                false -> nil
            end,
            case ((is_list(Da) andalso Da =/= []) andalso
                al_null(al_cdr(Da)) andalso
                al_pairp(al_car(Da)) andalso
                (al_car(al_car(Da)) =:= 'imm-data')) of
                true -> [dl, al_car(Da), al_nth(2, Ia)];
                false -> nil
            end;
            false -> nil
        end
    end.

%% Emit in-body scalar constant + `v.broadcast` for descriptor `kc` (`('bc imm)` or `('dl data off)`): returns `(op . ms)`.
% local
xa_air_opt_lv_sv_kc(Kc, Vty, Ms, Fx) ->
    Sc = case (al_car(Kc) =:= bc) of
        true -> xa_air_opt_loop_emit(Ms, "lv_kf", "f64", "l.bitcast", [['imm-type', "f64"], al_nth(1, Kc)], Fx);
        false ->
            Dc = xa_air_opt_loop_emit(Ms, "lv_kd", "val", "h.const", [al_nth(1, Kc)], Fx),
            xa_air_opt_loop_emit(
                al_cdr(Dc),
                "lv_kl",
                "f64",
                "l.load",
                [['imm-type', "f64"], al_car(Dc), al_nth(2, Kc)],
                Fx
            )
    end,
    xa_air_opt_loop_emit(al_cdr(Sc), "lv_kv", Vty, "v.broadcast", [['imm-type', Vty], al_car(Sc)], Fx).

%% Vector value of lane operand `a` for the sub-group that starts at its lane.
% -spec xa_air_opt_lv_sv(any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_sv(A, Cx, Env, Bm, Lds, Vty, Ms, D) ->
    R = xa_air_opt_lv_u_res(A, al_at(Cx, 3), 0),
    Fx = al_at(Cx, 1),
    Key = al_str(R),
    case (D > 20) of
        true -> nil;
        false -> case maps:is_key(Key, Bm) of
            true -> al_cons(maps:get(Key, Bm, nil), Ms);
            false -> case maps:is_key(("kc:" ++ Key), Bm) of
                true -> xa_air_opt_lv_sv_kc(maps:get(("kc:" ++ Key), Bm, nil), Vty, Ms, Fx);
                false -> case (not al_truthy(xa_air_opt_licm_var_p(R))) of
                    true -> nil;
                    false -> case maps:is_key(al_nth(1, R), al_at(Ms, 2)) of
                        true -> al_cons(maps:get(al_nth(1, R), al_at(Ms, 2), nil), Ms);
                        false -> E = case maps:is_key(al_nth(1, R), Lds) of
                            true ->
                                Args = xa_air_inst_args(al_cdr(maps:get(al_nth(1, R), Lds, nil))),
                                Bo = xa_air_opt_lv_sv_boff(
                                    al_nth(2, Args),
                                    xa_air_opt_loop_imm(al_nth(3, Args)),
                                    xa_air_opt_loop_imm(al_nth(4, Args)),
                                    Env,
                                    al_at(Cx, 3),
                                    Ms,
                                    Fx
                                ),
                                Vb = xa_air_opt_subst_op(xa_air_opt_lv_u_res(al_nth(1, Args), al_at(Cx, 3), 0), Env),
                                xa_air_opt_loop_emit(al_cdr(Bo), "lv_vl", Vty, "v.load", [['imm-type', Vty], Vb, al_car(Bo)], Fx);
                            false -> xa_air_opt_lv_sv_op(R, Cx, Env, Bm, Lds, Vty, Ms, D)
                        end,
                        case (E =:= nil orelse E =:= []) of
                            true -> nil;
                            false ->
                                al_cons(al_car(E), al_vec([
    al_at(al_cdr(E), 0),
    al_at(al_cdr(E), 1),
    al_put(al_at(al_cdr(E), 2), al_nth(1, R), al_car(E))
]))
                        end
                    end
                end
            end
        end
    end.

%% Unary-, binary-, and ternary-op case of xa-air-opt-lv-sv (evaluates `v.fma` arg 2 first so Horner chains need <= 4 YMMs).
% -spec xa_air_opt_lv_sv_op(any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_sv_op(R, Cx, Env, Bm, Lds, Vty, Ms, D) ->
    Ins = xa_air_opt_loop_def(al_nth(1, R), al_at(Cx, 1)),
    Args = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ins)
    end,
    Vop = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_map_vop(xa_air_opt_licm_opstr(xa_air_inst_op(Ins)), al_nth(1, Vty))
    end,
    Un = (Vop =:= "v.sqrt"),
    Ternary = (Vop =:= "v.fma"),
    Ok = ((not (Vop =:= nil orelse Vop =:= [])) andalso
        (xa_list_len(Args) =:= case al_truthy(Un) of
            true -> 1;
            false -> case al_truthy(Ternary) of
                true -> 3;
                false -> 2
            end
        end)),
    case (not al_truthy(Ok)) of
        true -> nil;
        false -> case al_truthy(Ternary) of
            true -> Z = xa_air_opt_lv_sv(al_nth(2, Args), Cx, Env, Bm, Lds, Vty, Ms, al_wrap((D + 1))),
            X = case al_truthy(Z) of
                true -> xa_air_opt_lv_sv(al_nth(0, Args), Cx, Env, Bm, Lds, Vty, al_cdr(Z), al_wrap((D + 1)));
                false -> nil
            end,
            Y = case al_truthy(X) of
                true -> xa_air_opt_lv_sv(al_nth(1, Args), Cx, Env, Bm, Lds, Vty, al_cdr(X), al_wrap((D + 1)));
                false -> nil
            end,
            case (Y =:= nil orelse Y =:= []) of
                true -> nil;
                false -> xa_air_opt_loop_emit(al_cdr(Y), "lv_vo", Vty, Vop, [al_car(X), al_car(Y), al_car(Z)], al_at(Cx, 1))
            end;
            false -> Cm = case (not al_truthy(Un)) of
                true ->
                    xa_air_opt_lv_sv_comm_p(al_nth(0, Args), Vop, Cx, Bm, Vty);
                false -> nil
            end,
            Rb = case ((not al_truthy(Un)) andalso (not al_truthy(Cm))) of
                true -> xa_air_opt_lv_sv_rebc(al_nth(0, Args), Cx, Env, Bm, Vty, Ms);
                false -> nil
            end,
            X_1 = case al_truthy(Cm) of
                true -> xa_air_opt_lv_sv(al_nth(1, Args), Cx, Env, Bm, Lds, Vty, Ms, al_wrap((D + 1)));
                false -> case (not (Rb =:= nil orelse Rb =:= [])) of
                    true -> Rb;
                    false -> xa_air_opt_lv_sv(al_nth(0, Args), Cx, Env, Bm, Lds, Vty, Ms, al_wrap((D + 1)))
                end
            end,
            Y_1 = case ((X_1 =:= nil orelse X_1 =:= []) orelse al_truthy(Un)) of
                true -> X_1;
                false -> case al_truthy(Cm) of
                    true -> xa_air_opt_lv_sv(al_nth(0, Args), Cx, Env, Bm, Lds, Vty, al_cdr(X_1), al_wrap((D + 1)));
                    false -> xa_air_opt_lv_sv(al_nth(1, Args), Cx, Env, Bm, Lds, Vty, al_cdr(X_1), al_wrap((D + 1)))
                end
            end,
            case (Y_1 =:= nil orelse Y_1 =:= []) of
                true -> nil;
                false ->
                    xa_air_opt_loop_emit(
                        al_cdr(Y_1),
                        "lv_vo",
                        Vty,
                        Vop,
                        case al_truthy(Un) of
                            true -> [al_car(X_1)];
                            false -> [al_car(X_1), al_car(Y_1)]
                        end,
                        al_at(Cx, 1)
                    )
            end
        end
    end.

%% Pack the three vector inputs of a store-root FMSUB for ordered, fused lane stores.
xa_air_opt_lv_sv_fmsub(Args, Cx, Env, Bm, Lds, Vty, Ms, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(al_cons(fmsub, lists:reverse(Acc)), Ms);
        false ->
            R = xa_air_opt_lv_sv(al_car(Args), Cx, Env, Bm, Lds, Vty, Ms, 1),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> xa_air_opt_lv_sv_fmsub(al_cdr(Args), Cx, Env, Bm, Lds, Vty, al_cdr(R), al_cons(al_car(R), Acc))
            end
    end.

%% True when the body may compute `a vop b` as `b vop a` with the hoisted broadcast of the invariant.
xa_air_opt_lv_sv_comm_p(A, Vop, Cx, Bm, Vty) ->
    Key = al_str(xa_air_opt_lv_u_res(A, al_at(Cx, 3), 0)),
    case maps:is_key("cm", Bm) of
        true ->
            case maps:is_key(Key, Bm) of
                true ->
                    case ((al_nth(1, Vty) =:= "f64") orelse (al_nth(1, Vty) =:= "f32")) of
                        true -> (((Vop =:= "v.add") orelse (Vop =:= "v.mul")) andalso maps:is_key(("nn:" ++ Key), Bm));
                        false -> ((Vop =:= "v.add") orelse (Vop =:= "v.and") orelse (Vop =:= "v.or") orelse (Vop =:= "v.xor"))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Emit vector value directly from a parsed `f32`/`i32`/`i8` value tree `node`, memoizing trace loads by load name in
%% `ms[2]` so multi-store bodies share loads across stores. Returns `(opnd . ms)` or nil.
% local
% -spec xa_air_opt_lv_sv_tree(any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_sv_tree(Node, Cx, Env, Bm, Lds, Vty, Ms, D) ->
    Fx = al_at(Cx, 1),
    case ((Node =:= nil orelse Node =:= []) orelse (D > 12)) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_lv_vt_inv_node_p(Node)) of
            true -> Key = al_str(xa_air_opt_lv_vt_inv_key(Node)),
            case maps:is_key(Key, Bm) of
                true -> al_cons(maps:get(Key, Bm, nil), Ms);
                false -> nil
            end;
            false -> case (al_car(Node) =:= l) of
                true -> Lnm = al_nth(8, Node),
                case maps:is_key(Lnm, al_at(Ms, 2)) of
                    true -> al_cons(maps:get(Lnm, al_at(Ms, 2), nil), Ms);
                    false -> case (not maps:is_key(Lnm, Lds)) of
                        true -> nil;
                        false -> Args = xa_air_inst_args(al_cdr(maps:get(Lnm, Lds, nil))),
                        Bo = xa_air_opt_lv_sv_boff(
                            al_nth(2, Args),
                            xa_air_opt_loop_imm(al_nth(3, Args)),
                            xa_air_opt_loop_imm(al_nth(4, Args)),
                            Env,
                            al_at(Cx, 3),
                            Ms,
                            Fx
                        ),
                        Vb = xa_air_opt_subst_op(xa_air_opt_lv_u_res(al_nth(1, Args), al_at(Cx, 3), 0), Env),
                        E = xa_air_opt_loop_emit(al_cdr(Bo), "lv_vl", Vty, "v.load", [['imm-type', Vty], Vb, al_car(Bo)], Fx),
                        al_cons(al_car(E), al_vec([al_at(al_cdr(E), 0), al_at(al_cdr(E), 1), al_put(al_at(al_cdr(E), 2), Lnm, al_car(E))]))
                    end
                end;
                false -> case ((al_car(Node) =:= f) orelse (al_car(Node) =:= o)) of
                    true -> xa_air_opt_lv_sv_tree_op(Node, Cx, Env, Bm, Lds, Vty, Ms, D);
                    false -> nil
                end
            end
        end
    end.

%% Mutual helper for `'f` and `'o` nodes of `xa-air-opt-lv-sv-tree` (keeps `sv-tree` free of non-tail self-recursion).
% local
% -spec xa_air_opt_lv_sv_tree_op(any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_sv_tree_op(Node, Cx, Env, Bm, Lds, Vty, Ms, D) ->
    Fx = al_at(Cx, 1),
    case (al_car(Node) =:= f) of
        true ->
            Rx = xa_air_opt_lv_sv_tree(al_nth(2, Node), Cx, Env, Bm, Lds, Vty, Ms, al_wrap((D + 1))),
            Ry = case al_truthy(Rx) of
                true -> xa_air_opt_lv_sv_tree(al_nth(3, Node), Cx, Env, Bm, Lds, Vty, al_cdr(Rx), al_wrap((D + 1)));
                false -> nil
            end,
            Rz = case al_truthy(Ry) of
                true -> xa_air_opt_lv_sv_tree(al_nth(4, Node), Cx, Env, Bm, Lds, Vty, al_cdr(Ry), al_wrap((D + 1)));
                false -> nil
            end,
            case al_truthy(Rz) of
                true ->
                    xa_air_opt_loop_emit(
                        al_cdr(Rz),
                        "lv_vo",
                        Vty,
                        al_nth(1, Node),
                        [al_car(Rx), al_car(Ry), al_car(Rz)],
                        Fx
                    );
                false -> nil
            end;
        false ->
            Vop = al_nth(1, Node),
            Nx = al_nth(2, Node),
            Ny = al_nth(3, Node),
            Xkey = case al_truthy(xa_air_opt_lv_vt_inv_node_p(Nx)) of
                true -> al_str(xa_air_opt_lv_vt_inv_key(Nx));
                false -> ""
            end,
            Cm = case al_truthy(xa_air_opt_lv_vt_inv_node_p(Nx)) of
                true ->
                    case maps:is_key("cm", Bm) of
                        true ->
                            case maps:is_key(Xkey, Bm) of
                                true ->
                                    case (al_nth(1, Vty) =:= "f32") of
                                        true -> (((Vop =:= "v.add") orelse (Vop =:= "v.mul")) andalso maps:is_key(("nn:" ++ Xkey), Bm));
                                        false -> ((Vop =:= "v.add") orelse (Vop =:= "v.and") orelse (Vop =:= "v.or") orelse (Vop =:= "v.xor"))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            R0 = xa_air_opt_lv_sv_tree(
                case al_truthy(Cm) of
                    true -> Ny;
                    false -> Nx
                end,
                Cx,
                Env,
                Bm,
                Lds,
                Vty,
                Ms,
                al_wrap((D + 1))
            ),
            R1 = case al_truthy(R0) of
                true ->
                    xa_air_opt_lv_sv_tree(
                        case al_truthy(Cm) of
                            true -> Nx;
                            false -> Ny
                        end,
                        Cx,
                        Env,
                        Bm,
                        Lds,
                        Vty,
                        al_cdr(R0),
                        al_wrap((D + 1))
                    );
                false -> nil
            end,
            case al_truthy(R1) of
                true -> xa_air_opt_loop_emit(al_cdr(R1), "lv_vo", Vty, Vop, [al_car(R0), al_car(R1)], Fx);
                false -> nil
            end
    end.

%% In-body `v.broadcast` of an invariant first operand `a` that is a header parameter or an outside value.
xa_air_opt_lv_sv_rebc(A, Cx, Env, Bm, Vty, Ms) ->
    Fx = al_at(Cx, 1),
    R = xa_air_opt_lv_u_res(A, al_at(Cx, 3), 0),
    Nm = case al_truthy(xa_air_opt_licm_var_p(R)) of
        true -> al_nth(1, R);
        false -> ""
    end,
    Site = case al_truthy(xa_air_opt_licm_var_p(R)) of
        true -> xa_air_opt_licm_site(Nm, al_at(Fx, 2), al_at(Fx, 0));
        false -> nil
    end,
    InvOk = ((is_list(Site) andalso Site =/= []) andalso
        maps:is_key(al_str(R), Bm) andalso
        ((not maps:is_key(al_nth(0, Site), al_at(al_at(Cx, 0), 1))) orelse
            maps:is_key(Nm, al_at(Cx, 6)))),
    case al_truthy(InvOk) of
        true ->
            xa_air_opt_loop_emit(
                Ms,
                "lv_vr",
                Vty,
                "v.broadcast",
                [['imm-type', Vty], xa_air_opt_subst_op(R, Env)],
                Fx
            );
        false -> nil
    end.

%% Trace items kept by an SLP body from the item list `items` in trace order.
xa_air_opt_lv_slp_keep(Items, Dropped, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            It = al_car(Items),
            Ins = al_cdr(It),
            Ds = xa_air_inst_dsts(Ins),
            Iop = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            Fconst = ((is_list(Ds) andalso Ds =/= []) andalso
                ((al_nth(1, al_car(Ds)) =:= "f64") orelse (al_nth(1, al_car(Ds)) =:= "f32")) andalso
                ((Iop =:= "l.bitcast") orelse (Iop =:= "l.load"))),
            Ok = ((al_car(It) =:= emit) andalso
                (not al_truthy(Fconst)) andalso
                (not al_truthy(xa_air_opt_lv_uses_any_p(xa_air_inst_args(Ins), Dropped)))),
            case al_truthy(Ok) of
                true -> xa_air_opt_lv_slp_keep(al_cdr(Items), Dropped, al_cons(Ins, Acc));
                false -> xa_air_opt_lv_slp_keep(al_cdr(Items), xa_air_opt_lv_put_ds(Ds, Dropped), Acc)
            end
    end.

%% True when an operand list names a variable of the map `m`.
xa_air_opt_lv_uses_any_p(Args, M) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> nil;
        false -> case (al_truthy(xa_air_opt_licm_var_p(al_car(Args))) andalso maps:is_key(al_nth(1, al_car(Args)), M)) of
            true -> true;
            false -> xa_air_opt_lv_uses_any_p(al_cdr(Args), M)
        end
    end.

%% The map `m` with every destination name of `ds` added.
xa_air_opt_lv_put_ds(Ds, M) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> M;
        false -> xa_air_opt_lv_put_ds(al_cdr(Ds), al_put(M, al_nth(0, al_car(Ds)), true))
    end.

%% Materialize and guard one invariant payload of `invs` (`'if32`, `'if32-nz`, `'ii32`, `'ii8`, `'ii8w`, or plain
%% operand): returns `(list scalar-op conds ms nn-p)` or nil.
% local
xa_air_opt_lv_slp_inv_one(Inv, Cx, Ms, Conds) ->
    Fx = al_at(Cx, 1),
    Tag = case (is_list(Inv) andalso Inv =/= []) of
        true -> al_car(Inv);
        false -> nil
    end,
    case (Tag =:= 'if32-nz') of
        true -> F0 = xa_air_opt_loop_emit(
            Ms,
            "lv_nz",
            "f64",
            "l.bitcast",
            [['imm-type', "f64"], ['imm-i', -9223372036854775808]],
            Fx
        ),
        S32 = xa_air_opt_loop_emit(al_cdr(F0), "lv_nf", "f32", "l.cvt.f32.f64", [al_car(F0)], Fx),
        [al_car(S32), Conds, al_cdr(S32), true];
        false -> case (Tag =:= if32) of
            true -> Ri = xa_air_opt_lv_ev(al_nth(1, Inv), Cx, nil, Ms, nil, 0),
            case ((Ri =:= nil orelse Ri =:= []) orelse al_truthy(al_nth(3, Ri))) of
                true -> nil;
                false ->
                    S32_1 = xa_air_opt_loop_emit(al_nth(1, Ri), "lv_sf", "f32", "l.cvt.f32.f64", [al_nth(0, Ri)], Fx),
                    Sb = xa_air_opt_loop_emit(al_cdr(S32_1), "lv_sb", "f64", "l.cvt.f64.f32", [al_car(S32_1)], Fx),
                    Ceq = xa_air_opt_loop_emit(
                        al_cdr(Sb),
                        "lv_se",
                        "b1",
                        "l.fcmp",
                        [['imm-sym', "oeq"], al_car(Sb), al_nth(0, Ri)],
                        Fx
                    ),
                    [al_car(S32_1), al_cons(al_car(Ceq), Conds), al_cdr(Ceq), true]
            end;
            false -> case ((Tag =:= ii32) orelse (Tag =:= ii8) orelse (Tag =:= ii8w)) of
                true -> Ri_1 = xa_air_opt_lv_ev(al_nth(1, Inv), Cx, nil, Ms, nil, 0),
                case ((Ri_1 =:= nil orelse Ri_1 =:= []) orelse al_truthy(al_nth(3, Ri_1))) of
                    true -> nil;
                    false ->
                        Tp = al_nth(2, Inv),
                        Tl = case al_truthy(Tp) of
                            true -> xa_air_opt_loop_emit(al_nth(1, Ri_1), "lv_tl", "i64", "l.and", [al_nth(0, Ri_1), ['imm-i', 7]], Fx);
                            false -> nil
                        end,
                        Ct = case al_truthy(Tp) of
                            true -> xa_air_opt_loop_emit(al_cdr(Tl), "lv_tf", "b1", "l.eq", [al_car(Tl), ['imm-i', 0]], Fx);
                            false -> nil
                        end,
                        Su = case al_truthy(Tp) of
                            true -> xa_air_opt_loop_emit(al_cdr(Ct), "lv_su", "i64", "l.sar", [al_nth(0, Ri_1), ['imm-i', 3]], Fx);
                            false -> al_cons(al_nth(0, Ri_1), al_nth(1, Ri_1))
                        end,
                        Cs0 = case al_truthy(Tp) of
                            true -> al_cons(al_car(Ct), Conds);
                            false -> Conds
                        end,
                        case (Tag =:= ii8w) of
                            true -> [al_car(Su), Cs0, al_cdr(Su), nil];
                            false -> case (Tag =:= ii8) of
                                true -> Cu = xa_air_opt_loop_emit(al_cdr(Su), "lv_s8", "b1", "l.ult", [al_car(Su), ['imm-i', 256]], Fx),
                                [al_car(Su), al_cons(al_car(Cu), Cs0), al_cdr(Cu), nil];
                                false -> C1 = xa_air_opt_loop_emit(al_cdr(Su), "lv_s1", "b1", "l.ge", [al_car(Su), ['imm-i', -2147483648]], Fx),
                                C2 = xa_air_opt_loop_emit(al_cdr(C1), "lv_s2", "b1", "l.le", [al_car(Su), ['imm-i', 2147483647]], Fx),
                                [al_car(Su), [al_car(C2) | al_cons(al_car(C1), Cs0)], al_cdr(C2), nil]
                            end
                        end
                end;
                false -> Ri_2 = xa_air_opt_lv_ev(Inv, Cx, nil, Ms, nil, 0),
                case ((Ri_2 =:= nil orelse Ri_2 =:= []) orelse al_truthy(al_nth(3, Ri_2))) of
                    true -> nil;
                    false -> [al_nth(0, Ri_2), Conds, al_nth(1, Ri_2), nil]
                end
            end
        end
    end.

%% Materialize and guard all invariant leaves `invs` once in D2: returns `(list conds ms scmap bm)` or nil.
% local
xa_air_opt_lv_slp_inv_prep(Invs, Cx, Ms, Conds, Scmap, Bm) ->
    case (Invs =:= nil orelse Invs =:= []) of
        true -> [Conds, Ms, Scmap, Bm];
        false -> case maps:is_key(al_str(al_car(Invs)), Scmap) of
            true -> xa_air_opt_lv_slp_inv_prep(al_cdr(Invs), Cx, Ms, Conds, Scmap, Bm);
            false -> R = xa_air_opt_lv_slp_inv_one(al_car(Invs), Cx, Ms, Conds),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false ->
                    K = al_str(al_car(Invs)),
                    Bm1 = case al_truthy(al_nth(3, R)) of
                        true -> al_put(Bm, ("nn:" ++ K), true);
                        false -> Bm
                    end,
                    xa_air_opt_lv_slp_inv_prep(
                        al_cdr(Invs),
                        Cx,
                        al_nth(2, R),
                        al_nth(1, R),
                        al_put(Scmap, K, al_nth(0, R)),
                        Bm1
                    )
            end
        end
    end.

%% Broadcast each pre-materialized invariant of `invs` (looked up in `scmap`) at vector type `vty`: returns `(ms . bm)`.
%% Under `ibc` (high-degree `f64` polynomials with > 6 invariants when `cm` is off), rematerializable constants go in-body.
% local
xa_air_opt_lv_slp_bcast(Invs, Scmap, Vty, Ms, Bm, Fx) ->
    case (Invs =:= nil orelse Invs =:= []) of
        true -> al_cons(Ms, Bm);
        false -> case (maps:is_key(al_str(al_car(Invs)), Bm) orelse maps:is_key(("kc:" ++ al_str(al_car(Invs))), Bm)) of
            true -> xa_air_opt_lv_slp_bcast(al_cdr(Invs), Scmap, Vty, Ms, Bm, Fx);
            false -> K = al_str(al_car(Invs)),
            Kc = case (maps:is_key("ibc", Bm) andalso (al_nth(1, Vty) =:= "f64")) of
                true -> xa_air_opt_lv_kc_info(al_car(Invs), Fx);
                false -> nil
            end,
            case (not (Kc =:= nil orelse Kc =:= [])) of
                true -> xa_air_opt_lv_slp_bcast(al_cdr(Invs), Scmap, Vty, Ms, al_put(Bm, ("kc:" ++ K), Kc), Fx);
                false ->
                    Vb = xa_air_opt_loop_emit(
                        Ms,
                        "lv_vs",
                        Vty,
                        "v.broadcast",
                        [['imm-type', Vty], maps:get(K, Scmap, nil)],
                        Fx
                    ),
                    xa_air_opt_lv_slp_bcast(
                        al_cdr(Invs),
                        Scmap,
                        Vty,
                        al_cdr(Vb),
                        al_put(al_put(Bm, K, al_car(Vb)), ("bc:" ++ al_nth(1, al_car(Vb))), true),
                        Fx
                    )
            end
        end
    end.

%% Evaluate one byte offset `idx * sc + off` at entry IV `x0`: returns `(list opnd ms flags)` or nil.
% local
% -spec xa_air_opt_lv_noov_off(any(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_noov_off(Idx, Sc, Off, Cx, X0, Ms, Flags) ->
    Ri = xa_air_opt_lv_ev(Idx, Cx, X0, Ms, Flags, 0),
    case (Ri =:= nil orelse Ri =:= []) of
        true -> nil;
        false ->
            Fx = al_at(Cx, 1),
            Sh = case (Sc =:= 8) of
                true -> xa_air_opt_loop_emit(al_nth(1, Ri), "lv_ns", "i64", "l.shl", [al_nth(0, Ri), ['imm-i', 3]], Fx);
                false -> case (Sc =:= 4) of
                    true -> xa_air_opt_loop_emit(al_nth(1, Ri), "lv_ns", "i64", "l.shl", [al_nth(0, Ri), ['imm-i', 2]], Fx);
                    false -> al_cons(al_nth(0, Ri), al_nth(1, Ri))
                end
            end,
            Ad = xa_air_opt_loop_emit(al_cdr(Sh), "lv_no", "i64", "l.add", [al_car(Sh), ['imm-i', Off]], Fx),
            [al_car(Ad), al_cdr(Ad), al_nth(2, Ri)]
    end.

%% Emit one same-vector non-overlap guard `('noov d-idx d-sc d-off l-idx l-sc l-off wbytes lbef)` at `x0`: `(conds . ms)` or nil.
% local
xa_air_opt_lv_noov_chk(Rec, Cx, X0, Ms, Conds) ->
    Fx = al_at(Cx, 1),
    Rd = xa_air_opt_lv_noov_off(al_nth(1, Rec), al_nth(2, Rec), al_nth(3, Rec), Cx, X0, Ms, nil),
    Rl = case (Rd =:= nil orelse Rd =:= []) of
        true -> nil;
        false ->
            xa_air_opt_lv_noov_off(
                al_nth(4, Rec),
                al_nth(5, Rec),
                al_nth(6, Rec),
                Cx,
                X0,
                al_nth(1, Rd),
                al_nth(2, Rd)
            )
    end,
    case (Rl =:= nil orelse Rl =:= []) of
        true -> nil;
        false ->
            Nf = xa_air_opt_lv_u_noflags(al_nth(2, Rl), al_nth(1, Rl), Fx, Conds),
            Df = xa_air_opt_loop_emit(al_cdr(Nf), "lv_nd", "i64", "l.sub", [al_nth(0, Rd), al_nth(0, Rl)], Fx),
            Wb = al_nth(7, Rec),
            Ok = case al_truthy(al_nth(8, Rec)) of
                true ->
                    Dm = xa_air_opt_loop_emit(al_cdr(Df), "lv_nm", "i64", "l.sub", [al_car(Df), ['imm-i', 1]], Fx),
                    xa_air_opt_loop_emit(
                        al_cdr(Dm),
                        "lv_nk",
                        "b1",
                        "l.uge",
                        [al_car(Dm), ['imm-i', al_wrap((Wb - 1))]],
                        Fx
                    );
                false -> xa_air_opt_loop_emit(al_cdr(Df), "lv_nk", "b1", "l.uge", [al_car(Df), ['imm-i', Wb]], Fx)
            end,
            al_cons(al_cons(al_car(Ok), al_car(Nf)), al_cdr(Ok))
    end.

%% SLP dispatch extras after the hoisted checks: vector disjointness / `'noov` offset guards for `pairs`, guarded
%% materialization + optional `v.broadcast` (`vty` non-nil) per invariant leaf of `invs`, and NaN tests for `nn`.
xa_air_opt_lv_slp_pre(Pairs, Invs, Nn, Cx, Vty, X0, Ms, Conds, Bm) ->
    Fx = al_at(Cx, 1),
    case ((is_list(Pairs) andalso Pairs =/= []) andalso
        al_pairp(al_car(Pairs)) andalso
        (al_car(al_car(Pairs)) =:= noov)) of
        true -> Nv = xa_air_opt_lv_noov_chk(al_car(Pairs), Cx, X0, Ms, Conds),
        case (Nv =:= nil orelse Nv =:= []) of
            true -> nil;
            false -> xa_air_opt_lv_slp_pre(al_cdr(Pairs), Invs, Nn, Cx, Vty, X0, al_cdr(Nv), al_car(Nv), Bm)
        end;
        false -> case (is_list(Pairs) andalso Pairs =/= []) of
            true -> Rd = xa_air_opt_lv_ev(al_car(al_car(Pairs)), Cx, nil, Ms, nil, 0),
            Rs = case ((Rd =:= nil orelse Rd =:= []) orelse al_truthy(al_nth(3, Rd))) of
                true -> nil;
                false -> xa_air_opt_lv_ev(al_cdr(al_car(Pairs)), Cx, nil, al_nth(1, Rd), nil, 0)
            end,
            Db = case ((Rs =:= nil orelse Rs =:= []) orelse al_truthy(al_nth(3, Rs))) of
                true -> nil;
                false -> xa_air_opt_loop_emit(al_nth(1, Rs), "lv_db", "i64", "l.val.bits", [al_nth(0, Rd)], Fx)
            end,
            Sb = case (Db =:= nil orelse Db =:= []) of
                true -> nil;
                false -> xa_air_opt_loop_emit(al_cdr(Db), "lv_sb", "i64", "l.val.bits", [al_nth(0, Rs)], Fx)
            end,
            Ne = case (Sb =:= nil orelse Sb =:= []) of
                true -> nil;
                false -> xa_air_opt_loop_emit(al_cdr(Sb), "lv_dj", "b1", "l.ne", [al_car(Db), al_car(Sb)], Fx)
            end,
            case (Ne =:= nil orelse Ne =:= []) of
                true -> nil;
                false ->
                    xa_air_opt_lv_slp_pre(
                        al_cdr(Pairs),
                        Invs,
                        Nn,
                        Cx,
                        Vty,
                        X0,
                        al_cdr(Ne),
                        al_cons(al_car(Ne), Conds),
                        Bm
                    )
            end;
            false -> Ip = xa_air_opt_lv_slp_inv_prep(Invs, Cx, Ms, Conds, #{}, Bm),
            case (Ip =:= nil orelse Ip =:= []) of
                true -> nil;
                false ->
                    Bc = case (Vty =:= nil orelse Vty =:= []) of
                        true -> al_cons(al_nth(1, Ip), al_nth(3, Ip));
                        false -> xa_air_opt_lv_slp_bcast(Invs, al_nth(2, Ip), Vty, al_nth(1, Ip), al_nth(3, Ip), Fx)
                    end,
                    Sn = xa_air_opt_lv_slp_nn(Nn, Invs, Cx, al_car(Bc), al_nth(0, Ip), al_cdr(Bc)),
                    [al_nth(0, Sn), al_nth(1, Sn), al_nth(2, Sn), al_nth(2, Ip)]
            end
        end
    end.

%% Sub-group vector values (sub-group index k from 0, w = the lane count of `vty`) of every lane group of the plan.
% -spec xa_air_opt_lv_slp_groups(any(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_slp_groups(Plan, K, Cx, Env, Bm, Lds, Vty, Ms, Acc) ->
    R = xa_air_opt_lv_slp_gk(
        al_at(Plan, 2),
        K,
        Cx,
        Env,
        Bm,
        Lds,
        Vty,
        al_vec([al_at(Ms, 0), al_at(Ms, 1), #{}]),
        Acc,
        nil
    ),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> case al_truthy(al_nth(2, R)) of
            true -> xa_air_opt_lv_slp_groups(Plan, al_wrap((K + 1)), Cx, Env, Bm, Lds, Vty, al_nth(0, R), al_nth(1, R));
            false -> xa_air_opt_lv_slp_stores(lists:reverse(al_nth(1, R)), Cx, Env, Vty, al_nth(0, R))
        end
    end.

%% Sub-group k of each lane group of `gs`: its vector value (xa-air-opt-lv-sv for 8-byte lanes, xa-air-opt-lv-sv-tree
%% for sub-64-bit lanes), stored at once for an early group or queued in `acc`. Returns (list ms acc any) or nil.
% -spec xa_air_opt_lv_slp_gk(any(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_slp_gk(Gs, K, Cx, Env, Bm, Lds, Vty, Ms, Acc, Any) ->
    W = al_nth(2, Vty),
    Ety = al_nth(1, Vty),
    case (Gs =:= nil orelse Gs =:= []) of
        true -> [Ms, Acc, Any];
        false -> case (al_wrap((K * W)) >= al_at(al_car(Gs), 0)) of
            true -> xa_air_opt_lv_slp_gk(al_cdr(Gs), K, Cx, Env, Bm, Lds, Vty, Ms, Acc, Any);
            false -> E = maps:get(al_wrap((K * W)), al_at(al_car(Gs), 1), nil),
            A = xa_air_opt_lv_u_res(al_nth(8, E), al_at(Cx, 3), 0),
            Fx = al_at(Cx, 1),
            V = case ((Ety =:= "f32") orelse (Ety =:= "i32") orelse (Ety =:= "i8")) of
                true -> xa_air_opt_lv_sv_tree(xa_air_opt_lv_vt(A, Cx, Ety, Lds, 0), Cx, Env, Bm, Lds, Vty, Ms, 0);
                false -> case (xa_air_opt_loop_def_op(A, Fx) =:= "l.fmsub") of
                    true -> xa_air_opt_lv_sv_fmsub(xa_air_opt_loop_def_args(A, Fx), Cx, Env, Bm, Lds, Vty, Ms, nil);
                    false -> xa_air_opt_lv_sv(A, Cx, Env, Bm, Lds, Vty, Ms, 0)
                end
            end,
            case (V =:= nil orelse V =:= []) of
                true -> nil;
                false -> case al_truthy(al_at(al_car(Gs), 7)) of
                    true -> xa_air_opt_lv_slp_gk(
                        al_cdr(Gs),
                        K,
                        Cx,
                        Env,
                        Bm,
                        Lds,
                        Vty,
                        xa_air_opt_lv_slp_stores([al_cons(E, al_car(V))], Cx, Env, Vty, al_cdr(V)),
                        Acc,
                        true
                    );
                    false -> xa_air_opt_lv_slp_gk(
                        al_cdr(Gs),
                        K,
                        Cx,
                        Env,
                        Bm,
                        Lds,
                        Vty,
                        al_cdr(V),
                        al_cons(al_cons(E, al_car(V)), Acc),
                        true
                    )
                end
            end
        end
    end.

%% Emits the `v.store` of each (store-entry . vector) pair at its first lane's byte offset: returns ms.
xa_air_opt_lv_slp_stores(Evs, Cx, Env, Vty, Ms) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> Ms;
        false ->
            E = al_car(al_car(Evs)),
            Args = xa_air_inst_args(al_nth(1, E)),
            Bo = xa_air_opt_lv_sv_boff(
                al_nth(2, Args),
                al_nth(6, E),
                al_nth(7, E),
                Env,
                al_at(Cx, 3),
                Ms,
                al_at(Cx, 1)
            ),
            Db = xa_air_opt_subst_op(xa_air_opt_lv_u_res(al_nth(1, Args), al_at(Cx, 3), 0), Env),
            V = al_cdr(al_car(Evs)),
            M1 = al_cdr(Bo),
            M2 = case (al_car(V) =:= fmsub) of
                true -> xa_air_opt_lv_fmsub_stores(al_cdr(V), Db, al_car(Bo), Vty, 0, M1, al_at(Cx, 1));
                false ->
                    Si = xa_air_mk_inst(nil, "v.store", [['imm-type', Vty], Db, al_car(Bo), V], nil, nil, nil),
                    al_vec([al_cons(Si, al_at(M1, 0)), al_at(M1, 1), al_at(M1, 2)])
            end,
            xa_air_opt_lv_slp_stores(al_cdr(Evs), Cx, Env, Vty, M2)
    end.

%% Constant addend (y . c) of a trace instruction `(l.add y (i c))`, `(l.add (i c) y)` or `(l.sub y (i c))` with an
%% `i64` result and |c| < 2^20, or nil.
xa_air_opt_lv_u_addk(Ins) ->
    Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    Ds = xa_air_inst_dsts(Ins),
    C1 = case (xa_list_len(Args) =:= 2) of
        true -> xa_air_opt_loop_imm(al_nth(1, Args));
        false -> nil
    end,
    C0 = case (xa_list_len(Args) =:= 2) of
        true -> xa_air_opt_loop_imm(al_nth(0, Args));
        false -> nil
    end,
    R = case (not ((is_list(Ds) andalso Ds =/= []) andalso
        al_null(al_cdr(Ds)) andalso
        (al_nth(1, al_car(Ds)) =:= "i64"))) of
        true -> nil;
        false -> case ((Op =:= "l.add") andalso
            is_number(C1) andalso
            al_truthy(xa_air_opt_licm_var_p(al_nth(0, Args)))) of
            true -> al_cons(al_nth(0, Args), C1);
            false -> case ((Op =:= "l.add") andalso
                is_number(C0) andalso
                al_truthy(xa_air_opt_licm_var_p(al_nth(1, Args)))) of
                true -> al_cons(al_nth(1, Args), C0);
                false -> case ((Op =:= "l.sub") andalso
                    is_number(C1) andalso
                    al_truthy(xa_air_opt_licm_var_p(al_nth(0, Args)))) of
                    true -> al_cons(al_nth(0, Args), al_wrap((0 - C1)));
                    false -> nil
                end
            end
        end
    end,
    case ((is_list(R) andalso R =/= []) andalso (al_cdr(R) < 1048576) andalso (al_cdr(R) > -1048576)) of
        true -> R;
        false -> nil
    end.

%% Index operand `idx` and displacement `off` of an access with scale `sc` after folding the constant addends.
% -spec xa_air_opt_lv_u_fold_idx(any(), integer(), integer(), any(), integer()) -> any().
xa_air_opt_lv_u_fold_idx(Idx, Sc, Off, Adds, D) ->
    A = case (al_truthy(xa_air_opt_licm_var_p(Idx)) andalso (D < 4)) of
        true -> maps:get(al_nth(1, Idx), Adds, nil);
        false -> nil
    end,
    case ((is_list(A) andalso A =/= []) andalso
        (al_wrap((Off + al_wrap((Sc * al_cdr(A))))) < 1073741824) andalso
        (al_wrap((Off + al_wrap((Sc * al_cdr(A))))) > -1073741824)) of
        true ->
            xa_air_opt_lv_u_fold_idx(
                al_car(A),
                Sc,
                al_wrap((Off + al_wrap((Sc * al_cdr(A))))),
                Adds,
                al_wrap((D + 1))
            );
        false -> al_cons(Idx, Off)
    end.

%% Instructions of the reversed trace item list `items` in trace order, every `l.loadx`/`l.storex` index's constant
%% addends folded into its displacement (xa-air-opt-lv-u-fold-idx).
xa_air_opt_lv_u_items(Items, Acc) ->
    xa_air_opt_lv_u_fold(lists:reverse(Items), #{}, nil).

%% Forward fold loop of xa-air-opt-lv-u-items over trace items `its` in order: returns the instruction list.
xa_air_opt_lv_u_fold(Its, Adds, Acc) ->
    case (Its =:= nil orelse Its =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_cdr(al_car(Its)),
            Args = xa_air_inst_args(Ins),
            Ak = xa_air_opt_lv_u_addk(Ins),
            Sc = case (xa_list_len(Args) >= 5) of
                true -> xa_air_opt_loop_imm(al_nth(3, Args));
                false -> nil
            end,
            Off = case (xa_list_len(Args) >= 5) of
                true -> xa_air_opt_loop_imm(al_nth(4, Args));
                false -> nil
            end,
            Mem = (((al_car(al_car(Its)) =:= ld) orelse (al_car(al_car(Its)) =:= st)) andalso
                is_number(Sc) andalso
                is_number(Off)),
            Fo = case al_truthy(Mem) of
                true -> xa_air_opt_lv_u_fold_idx(al_nth(2, Args), Sc, Off, Adds, 0);
                false -> nil
            end,
            Ni = case (al_truthy(Mem) andalso (not (al_cdr(Fo) =:= Off))) of
                true ->
                    xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        xa_air_inst_op(Ins),
                        xa_air_opt_lv_set_nth(
                            xa_air_opt_lv_set_nth(Args, 2, al_car(Fo), 0, nil),
                            4,
                            ['imm-i', al_cdr(Fo)],
                            0,
                            nil
                        ),
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    );
                false -> Ins
            end,
            xa_air_opt_lv_u_fold(
                al_cdr(Its),
                case (Ak =:= nil orelse Ak =:= []) of
                    true -> Adds;
                    false -> al_put(Adds, al_nth(0, al_car(xa_air_inst_dsts(Ins))), Ak)
                end,
                al_cons(Ni, Acc)
            )
    end.

%% Vector-loop body block.
% -spec xa_air_opt_lv_u_body(any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_u_body(VbNm, Vh, Wc, Plan, Cx, Bm, Iv, W) ->
    Fx = al_at(Cx, 1),
    Ms = case (Plan =:= nil orelse Plan =:= []) of
        true -> nil;
        false ->
            xa_air_opt_lv_slp_groups(
                Plan,
                0,
                Cx,
                al_at(Wc, 0),
                Bm,
                al_at(Wc, 3),
                [vec, al_at(Plan, 0), W],
                al_vec([xa_air_opt_lv_slp_keep(lists:reverse(al_at(Wc, 2)), #{}, nil), al_at(Wc, 6), #{}]),
                nil
            )
    end,
    Sv = ((not (Ms =:= nil orelse Ms =:= [])) andalso
        ((al_at(Plan, 5) =:= s) orelse (al_at(Plan, 5) =:= s2))),
    In = case al_truthy(Sv) of
        true -> xa_air_opt_lv_step_iv(al_nth(4, Vh), Iv, al_at(Plan, 1), Ms, Fx);
        false -> nil
    end,
    Ms2 = case al_truthy(Sv) of
        true -> al_cdr(In);
        false -> Ms
    end,
    Args = case al_truthy(Sv) of
        true -> xa_air_opt_lv_set_nth(al_nth(2, Vh), al_at(Iv, 0), al_car(In), 0, nil);
        false -> al_at(Wc, 9)
    end,
    Term = xa_air_opt_loop_jump(['blk-ref', al_nth(1, Vh), Args]),
    case (Plan =:= nil orelse Plan =:= []) of
        true -> al_cons(xa_air_mk_blk(
    -1,
    VbNm,
    nil,
    xa_air_list_to_vec(xa_air_opt_lv_u_items(al_at(Wc, 2), nil)),
    Term,
    nil
), al_at(Wc, 6));
        false -> case (Ms2 =:= nil orelse Ms2 =:= []) of
            true -> nil;
            false -> al_cons(xa_air_mk_blk(
    -1,
    VbNm,
    nil,
    xa_air_list_to_vec(xa_air_opt_lv_u_sink(lists:reverse(al_at(Ms2, 0)), Args)),
    Term,
    nil
), al_at(Ms2, 1))
        end
    end.

%% SLP body instructions `insts` (in order) with every pure integer instruction whose results only the latch jump.
xa_air_opt_lv_u_sink(Insts, Jargs) ->
    Lat = xa_air_opt_lv_u_sink_scan(lists:reverse(Insts), xa_air_opt_lv_u_sink_names(Jargs, #{}), #{}, #{}),
    case (al_len(Lat) =:= 0) of
        true -> Insts;
        false -> (xa_air_opt_lv_u_sink_pick(Insts, Lat, nil, nil) ++ xa_air_opt_lv_u_sink_pick(Insts, Lat, true, nil))
    end.

%% The map `m` with the variable names among operands `as` added.
xa_air_opt_lv_u_sink_names(As, M) ->
    case (As =:= nil orelse As =:= []) of
        true -> M;
        false -> case al_truthy(xa_air_opt_licm_var_p(al_car(As))) of
            true -> xa_air_opt_lv_u_sink_names(al_cdr(As), al_put(M, al_nth(1, al_car(As)), true));
            false -> xa_air_opt_lv_u_sink_names(al_cdr(As), M)
        end
    end.

%% Backward scan of xa-air-opt-lv-u-sink over the reversed instructions `rv`: `luse` holds the names the latch jump or
%% a latch-only instruction reads, `nuse` the names any other instruction reads.
xa_air_opt_lv_u_sink_scan(Rv, Luse, Nuse, Lat) ->
    case (Rv =:= nil orelse Rv =:= []) of
        true -> Lat;
        false ->
            Ins = al_car(Rv),
            Ds = xa_air_inst_dsts(Ins),
            Nm = case (is_list(Ds) andalso Ds =/= []) of
                true -> al_nth(0, al_car(Ds));
                false -> nil
            end,
            Ok = case is_list(Nm) of
                true ->
                    case al_null(al_cdr(Ds)) of
                        true ->
                            case maps:is_key(Nm, Luse) of
                                true ->
                                    case (not maps:is_key(Nm, Nuse)) of
                                        true ->
                                            xa_air_opt_lv_u_sink_op_p(xa_air_opt_licm_opstr(xa_air_inst_op(Ins)));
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
                    xa_air_opt_lv_u_sink_scan(
                        al_cdr(Rv),
                        xa_air_opt_lv_u_sink_names(xa_air_inst_args(Ins), Luse),
                        Nuse,
                        al_put(Lat, Nm, true)
                    );
                false ->
                    xa_air_opt_lv_u_sink_scan(
                        al_cdr(Rv),
                        Luse,
                        xa_air_opt_lv_u_sink_names(xa_air_inst_args(Ins), Nuse),
                        Lat
                    )
            end
    end.

%% True for the pure, trap-free integer ops an SLP body may move toward its latch.
xa_air_opt_lv_u_sink_op_p(Op) ->
    ((Op =:= "l.add") orelse
        (Op =:= "l.sub") orelse
        (Op =:= "l.shl") orelse
        (Op =:= "l.sar") orelse
        (Op =:= "l.and") orelse
        (Op =:= "l.or") orelse
        (Op =:= "l.xor") orelse
        (Op =:= "l.fix.word") orelse
        (Op =:= "l.val.bits")).

%% Instructions of `insts` in order whose first destination is (`moved` true) or is not (`moved` nil) in `lat`.
xa_air_opt_lv_u_sink_pick(Insts, Lat, Moved, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ds = xa_air_inst_dsts(al_car(Insts)),
            InP = ((is_list(Ds) andalso Ds =/= []) andalso maps:is_key(al_nth(0, al_car(Ds)), Lat)),
            xa_air_opt_lv_u_sink_pick(
                al_cdr(Insts),
                Lat,
                Moved,
                case (case al_truthy(InP) of
                    true -> true;
                    false -> nil
                end =:= Moved) of
                    true -> al_cons(al_car(Insts), Acc);
                    false -> Acc
                end
            )
    end.

%% First dispatch stage of a trace or SLP rewrite.
% -spec xa_air_opt_lv_u_d1(any(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_u_d1(Iv, Dk, Cx, Fx, M) ->
    B0 = xa_air_opt_loop_b0(Iv, Dk, xa_air_opt_loop_ms(al_at(Dk, 3)), Fx),
    Rl = xa_air_opt_lv_ev(al_at(Iv, 4), Cx, nil, al_cdr(B0), nil, 0),
    Xl = case ((Rl =:= nil orelse Rl =:= []) orelse al_truthy(al_nth(3, Rl))) of
        true -> nil;
        false ->
            xa_air_opt_loop_emit2(
                al_nth(1, Rl),
                "lv_xl",
                "i64",
                "lv_xo",
                "b1",
                "l.sub.ovf",
                [al_nth(0, Rl), ['imm-i', al_at(Iv, 12)]],
                Fx
            )
    end,
    Xm = case (Xl =:= nil orelse Xl =:= []) of
        true -> nil;
        false ->
            xa_air_opt_loop_emit2(
                al_nth(2, Xl),
                "lv_xm",
                "i64",
                "lv_xo",
                "b1",
                "l.sub.ovf",
                [al_nth(0, Xl), ['imm-i', al_wrap((al_wrap((M - 1)) * al_at(Iv, 12)))]],
                Fx
            )
    end,
    case (Xm =:= nil orelse Xm =:= []) of
        true -> nil;
        false ->
            Nf = xa_air_opt_lv_u_noflags([al_nth(1, Xl), al_nth(1, Xm)], al_nth(2, Xm), Fx, nil),
            C1 = xa_air_opt_loop_emit(al_cdr(Nf), "lv_x1", "b1", "l.le", [al_car(B0), al_nth(0, Xm)], Fx),
            A1 = xa_air_opt_loop_all([al_car(al_car(Nf)), al_car(C1)], al_cdr(C1), Fx),
            [al_car(B0), al_nth(0, Xl), al_car(A1), al_cdr(A1), al_nth(0, Xm)]
    end.

%% Adds (name . entry-operand) for the vector operand of trace access `ins` to `acc` (deduplicated) when it resolves.
xa_air_opt_lv_u_route(Ins, Cx, Hps, Dps, Acc) ->
    Fx = al_at(Cx, 1),
    V = xa_air_opt_lv_u_res(al_nth(1, xa_air_inst_args(Ins)), al_at(Cx, 3), 0),
    Nm = case al_truthy(xa_air_opt_licm_var_p(V)) of
        true -> al_nth(1, V);
        false -> ""
    end,
    Site = case al_truthy(xa_air_opt_licm_var_p(V)) of
        true -> xa_air_opt_licm_site(Nm, al_at(Fx, 2), al_at(Fx, 0));
        false -> nil
    end,
    J = xa_air_opt_loop_param_idx(Hps, Nm, 0),
    Op = case ((Site =:= nil orelse Site =:= []) orelse
        maps:is_key(Nm, Acc) orelse
        (not (xa_air_opt_licm_type_of(Nm, al_at(Fx, 2)) =:= "val"))) of
        true -> nil;
        false -> case (not maps:is_key(al_nth(0, Site), al_at(al_at(Cx, 0), 1))) of
            true -> V;
            false -> case ((J >= 0) andalso maps:is_key(Nm, al_at(Cx, 6))) of
                true -> al_nth(J, Dps);
                false -> nil
            end
        end
    end,
    case (Op =:= nil orelse Op =:= []) of
        true -> Acc;
        false -> al_put(Acc, Nm, Op)
    end.

%% Map name -> entry operand of the outside or hot-invariant `val` vectors the trace's loads (keys `ks` of `lds`) and
%% stores (`sts`) address (for xa-air-opt-lv-u-rsel).
xa_air_opt_lv_u_routes(Ks, Lds, Sts, Cx, Hps, Dps, Acc) ->
    case (is_list(Ks) andalso Ks =/= []) of
        true -> xa_air_opt_lv_u_routes(
            al_cdr(Ks),
            Lds,
            Sts,
            Cx,
            Hps,
            Dps,
            xa_air_opt_lv_u_route(al_cdr(maps:get(al_car(Ks), Lds, nil)), Cx, Hps, Dps, Acc)
        );
        false -> case (is_list(Sts) andalso Sts =/= []) of
            true -> xa_air_opt_lv_u_routes(
                nil,
                Lds,
                al_cdr(Sts),
                Cx,
                Hps,
                Dps,
                xa_air_opt_lv_u_route(al_cdr(al_car(Sts)), Cx, Hps, Dps, Acc)
            );
            false -> Acc
        end
    end.

%% Rebinds every routed vector (names `ns` of map `rm`) in the dispatch block as `(l.select c v v)`.
xa_air_opt_lv_u_rsel(Ns, Rm, C, Hps, Ms, Fx, Env, Args) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> [Env, Args, Ms];
        false ->
            E = xa_air_opt_loop_emit(
                Ms,
                "lv_rb",
                "val",
                "l.select",
                [C, maps:get(al_car(Ns), Rm, nil), maps:get(al_car(Ns), Rm, nil)],
                Fx
            ),
            J = xa_air_opt_loop_param_idx(Hps, al_car(Ns), 0),
            xa_air_opt_lv_u_rsel(
                al_cdr(Ns),
                Rm,
                C,
                Hps,
                al_cdr(E),
                Fx,
                case (J >= 0) of
                    true -> Env;
                    false -> al_put(Env, al_car(Ns), al_car(E))
                end,
                case (J >= 0) of
                    true -> xa_air_opt_lv_set_nth(Args, J, al_car(E), 0, nil);
                    false -> Args
                end
            )
    end.

%% Environment `env` extended with the entries `ks` of map `m`.
xa_air_opt_lv_u_env_plus_(Ks, M, Env) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Env;
        false -> xa_air_opt_lv_u_env_plus_(al_cdr(Ks), M, al_put(Env, al_car(Ks), maps:get(al_car(Ks), M, nil)))
    end.

%% Shared dispatch prefix of a trace or SLP rewrite: stage D1 (xa-air-opt-lv-u-d1, at least `m` vector iterations) and
%% the trace checks hoisted into D2 over IV bits [X0, XL + span]. Returns (list d1 hb), hb = (conds . ms), or nil.
% -spec xa_air_opt_lv_u_pfx(any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_u_pfx(Fx, Iv, Dk, Cx, Wa, SlpP, M) ->
    D1 = xa_air_opt_lv_u_d1(Iv, Dk, Cx, Fx, M),
    Ms1 = case (D1 =:= nil orelse D1 =:= []) of
        true -> nil;
        false -> al_nth(3, D1)
    end,
    Xs = case (D1 =:= nil orelse D1 =:= []) of
        true -> nil;
        false -> case (al_at(Iv, 13) =:= 0) of
            true -> al_cons(al_nth(1, D1), al_vec([nil, al_at(Ms1, 1), al_at(Ms1, 2)]));
            false -> xa_air_opt_loop_emit(
                al_vec([nil, al_at(Ms1, 1), al_at(Ms1, 2)]),
                "lv_xs",
                "i64",
                "l.add",
                [al_nth(1, D1), ['imm-i', al_at(Iv, 13)]],
                Fx
            )
        end
    end,
    Hb = case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_u_hoist(al_at(Wa, 5), Cx, al_nth(0, D1), al_car(Xs), al_cdr(Xs), al_at(Wa, 3), SlpP)
    end,
    case (Hb =:= nil orelse Hb =:= []) of
        true -> nil;
        false -> [D1, Hb]
    end.

%% D2 tail shared by the single- and dual-width builds over the D2 conditions `conds` and state `ms`.
xa_air_opt_lv_u_d2(Fx, Lp, Dk, Cx, Wa, Conds, Ms, C1) ->
    A2 = case (Conds =:= nil orelse Conds =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_all(Conds, Ms, Fx)
    end,
    Ms2a = case (A2 =:= nil orelse A2 =:= []) of
        true -> Ms;
        false -> al_cdr(A2)
    end,
    Hps = xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))),
    Dps = xa_air_opt_loop_param_vars(al_at(Dk, 1), nil),
    Rm = xa_air_opt_lv_u_routes(maps:keys(al_at(Wa, 3)), al_at(Wa, 3), al_at(Wa, 4), Cx, Hps, Dps, #{}),
    [
        A2,
        xa_air_opt_lv_u_rsel(
            maps:keys(Rm),
            Rm,
            case (A2 =:= nil orelse A2 =:= []) of
                true -> C1;
                false -> al_car(A2)
            end,
            Hps,
            Ms2a,
            Fx,
            #{},
            Dps
        ),
        Dps
    ].

%% Builds and assembles a trace or SLP rewrite.
xa_air_opt_lv_u_build(Fn, Fx, Lp, Iv, Dk, Cx, Plan, Wa, Cm) ->
    W128 = case (Plan =:= nil orelse Plan =:= []) of
        true -> 2;
        false -> xa_air_opt_lv_vf(al_at(Plan, 0))
    end,
    Pf = xa_air_opt_lv_u_pfx(
        Fx,
        Iv,
        Dk,
        Cx,
        Wa,
        (not (Plan =:= nil orelse Plan =:= [])),
        case (Plan =:= nil orelse Plan =:= []) of
            true -> 3;
            false -> case (W128 >= 16) of
                true -> 1;
                false -> 2
            end
        end
    ),
    D1 = al_car(Pf),
    Hb = al_nth(1, Pf),
    Vty = case (Plan =:= nil orelse Plan =:= []) of
        true -> nil;
        false -> [vec, al_at(Plan, 0), W128]
    end,
    Sp = case (Pf =:= nil orelse Pf =:= []) of
        true -> nil;
        false -> case (Plan =:= nil orelse Plan =:= []) of
            true -> [al_car(Hb), al_cdr(Hb), #{}];
            false -> xa_air_opt_lv_slp_pre(
                al_at(Plan, 3),
                al_at(Plan, 4),
                case al_truthy(Cm) of
                    true -> al_at(Plan, 6);
                    false -> nil
                end,
                Cx,
                Vty,
                al_nth(0, D1),
                al_cdr(Hb),
                al_car(Hb),
                case al_truthy(Cm) of
                    true -> al_put(#{}, "cm", true);
                    false -> case ((al_at(Plan, 0) =:= "f64") andalso (xa_list_len(al_at(Plan, 4)) > 6)) of
                        true -> al_put(#{}, "ibc", true);
                        false -> #{}
                    end
                end
            )
        end
    end,
    case (Sp =:= nil orelse Sp =:= []) of
        true -> nil;
        false ->
            Tk0 = al_at(al_nth(1, Sp), 1),
            D2Nm = xa_air_opt_loop_fresh_blk(al_at(Lp, 5), "_lve", 0, al_at(Fx, 1), Tk0),
            VbNm = xa_air_opt_loop_fresh_blk(al_at(Lp, 5), "_vb", 0, al_at(Fx, 1), al_put(Tk0, D2Nm, true)),
            D2 = xa_air_opt_lv_u_d2(Fx, Lp, Dk, Cx, Wa, al_nth(0, Sp), al_nth(1, Sp), al_nth(2, D1)),
            A2 = al_nth(0, D2),
            Rsel = al_nth(1, D2),
            Dps = al_nth(2, D2),
            Ms2 = al_nth(2, Rsel),
            Hps = xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))),
            Vh = xa_air_opt_lv_mk_vhdr(
                Lp,
                Iv,
                Fx,
                al_nth(1, D1),
                nil,
                VbNm,
                nil,
                al_put(al_put(al_at(Ms2, 1), D2Nm, true), VbNm, true)
            ),
            Env0 = xa_air_opt_lv_u_env_plus_(
                maps:keys(al_nth(0, Rsel)),
                al_nth(0, Rsel),
                xa_air_opt_loop_am_from(Hps, al_nth(2, Vh), #{})
            ),
            Wc = xa_air_opt_lv_u_run(Lp, Iv, Fx, Env0, al_nth(5, Vh)),
            Vbr = case (Wc =:= nil orelse Wc =:= []) of
                true -> nil;
                false -> xa_air_opt_lv_u_body(VbNm, Vh, Wc, Plan, Cx, al_nth(2, Sp), Iv, W128)
            end,
            Vb0 = case (Vbr =:= nil orelse Vbr =:= []) of
                true -> nil;
                false -> al_car(Vbr)
            end,
            Vb = case ((Vb0 =:= nil orelse Vb0 =:= []) orelse
                (Plan =:= nil orelse Plan =:= []) orelse
                al_truthy(xa_air_opt_lv_press_ok_p(Vb0, Vh, al_nth(2, Sp), Fx, Cm, al_pairp(al_cdr(al_at(Plan, 2)))))) of
                true -> Vb0;
                false -> nil
            end,
            case (Vb =:= nil orelse Vb =:= []) of
                true -> nil;
                false ->
                    Href = ['blk-ref', al_at(Lp, 5), Dps],
                    Vref = ['blk-ref', al_nth(1, Vh), al_nth(1, Rsel)],
                    Wf = case (not (A2 =:= nil orelse A2 =:= [])) of
                        true ->
                            xa_air_opt_lv_u_has_w_p(al_at(Wa, 5));
                        false -> nil
                    end,
                    B1 = xa_air_opt_loop_disp_blk(
                        Dk,
                        al_nth(3, D1),
                        xa_air_mk_term("br", [al_nth(2, D1), ['blk-ref', D2Nm, nil], Href], nil, nil)
                    ),
                    B2 = xa_air_mk_blk(
                        -1,
                        D2Nm,
                        nil,
                        xa_air_list_to_vec(lists:reverse(al_at(Ms2, 0))),
                        case (A2 =:= nil orelse A2 =:= []) of
                            true -> xa_air_opt_loop_jump(Vref);
                            false -> xa_air_mk_term("br", [al_car(A2), Vref, Href], nil, nil)
                        end,
                        case al_truthy(Wf) of
                            true -> ["lv-wdisp"];
                            false -> nil
                        end
                    ),
                    Vhb = case al_truthy(Wf) of
                        true -> xa_air_opt_lv_mark_wfh(al_nth(0, Vh));
                        false -> al_nth(0, Vh)
                    end,
                    al_cons(xa_air_opt_loop_assemble(Fn, Fx, Lp, #{}, [B1, B2, Vhb, Vb], al_at(Dk, 0)), al_nth(1, Vh))
            end
    end.

%% NaN tests of a dual-width SLP dispatch: an ordered self-comparison per plain scalar of `nn` that is an invariant
%% leaf of `invs`, marked "nn:" in `bm` for xa-air-opt-lv-sv-comm-p (skipping keys already marked).
xa_air_opt_lv_slp_nn(Nn, Invs, Cx, Ms, Conds, Bm) ->
    case (Nn =:= nil orelse Nn =:= []) of
        true -> [Conds, Ms, Bm];
        false ->
            Key = al_str(al_car(Nn)),
            Ri = case ((not maps:is_key(("nn:" ++ Key), Bm)) andalso
                al_truthy(xa_air_opt_lv_mem_op_p(al_car(Nn), Invs))) of
                true -> xa_air_opt_lv_ev(al_car(Nn), Cx, nil, Ms, nil, 0);
                false -> nil
            end,
            Ce = case ((Ri =:= nil orelse Ri =:= []) orelse al_truthy(al_nth(3, Ri))) of
                true -> nil;
                false ->
                    xa_air_opt_loop_emit(
                        al_nth(1, Ri),
                        "lv_nn",
                        "b1",
                        "l.fcmp",
                        [['imm-sym', "oeq"], al_nth(0, Ri), al_nth(0, Ri)],
                        al_at(Cx, 1)
                    )
            end,
            case (Ce =:= nil orelse Ce =:= []) of
                true -> xa_air_opt_lv_slp_nn(al_cdr(Nn), Invs, Cx, Ms, Conds, Bm);
                false ->
                    xa_air_opt_lv_slp_nn(
                        al_cdr(Nn),
                        Invs,
                        Cx,
                        al_cdr(Ce),
                        al_cons(al_car(Ce), Conds),
                        al_put(Bm, ("nn:" ++ Key), true)
                    )
            end
    end.

%% One arm of a dual-width SLP rewrite at `w` lanes per vector.
% -spec xa_air_opt_lv_u_arm(any(), any(), any(), any(), any(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_u_arm(Fx, Lp, Iv, Cx, Plan, W, Lim, PreNm, VbNm, VzNm, Bm0, Scmap, Rsel, Memo, Taken) ->
    Hps = xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))),
    Vh = xa_air_opt_lv_mk_vhdr(Lp, Iv, Fx, Lim, nil, VbNm, nil, Taken),
    Bc = xa_air_opt_lv_slp_bcast(
        al_at(Plan, 4),
        Scmap,
        [vec, al_at(Plan, 0), W],
        al_vec([nil, al_nth(5, Vh), Memo]),
        Bm0,
        Fx
    ),
    Bm = al_cdr(Bc),
    Env0 = xa_air_opt_lv_u_env_plus_(
        maps:keys(al_nth(0, Rsel)),
        al_nth(0, Rsel),
        xa_air_opt_loop_am_from(Hps, al_nth(2, Vh), #{})
    ),
    Wc = xa_air_opt_lv_u_run(Lp, Iv, Fx, Env0, al_at(al_car(Bc), 1)),
    Vbr = case (Wc =:= nil orelse Wc =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_u_body(VbNm, Vh, Wc, Plan, Cx, Bm, Iv, W)
    end,
    WideP = (W > xa_air_opt_lv_vf(al_at(Plan, 0))),
    case ((Vbr =:= nil orelse Vbr =:= []) orelse
        (not al_truthy(xa_air_opt_lv_press_ok_p(
            al_car(Vbr),
            Vh,
            Bm,
            Fx,
            case WideP of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    maps:is_key("cm", Bm)
            end,
            al_pairp(al_cdr(al_at(Plan, 2)))
        )))) of
        true -> nil;
        false ->
            [
                case (VzNm =:= nil orelse VzNm =:= []) of
                    true -> al_nth(0, Vh);
                    false -> xa_air_opt_lv_avx2_hexit(al_nth(0, Vh), VzNm)
                end,
                xa_air_mk_blk(
                    -1,
                    PreNm,
                    nil,
                    xa_air_list_to_vec(lists:reverse(al_at(al_car(Bc), 0))),
                    xa_air_opt_loop_jump(['blk-ref', al_nth(1, Vh), al_nth(1, Rsel)]),
                    nil
                ),
                al_car(Vbr),
                al_nth(1, Vh),
                al_cdr(Vbr),
                al_nth(2, Vh)
            ]
    end.

%% Fresh block names #(d2 sel p4 p2 vb4 vb2 vz taken) of a dual-width rewrite of loop `lp`, `taken` extended with all.
xa_air_opt_lv_u_dual_names(Lp, Fx, Taken) ->
    H = al_at(Lp, 5),
    Bi = al_at(Fx, 1),
    N0 = xa_air_opt_loop_fresh_blk(H, "_lve", 0, Bi, Taken),
    T0 = al_put(Taken, N0, true),
    N1 = xa_air_opt_loop_fresh_blk(H, "_lvx", 0, Bi, T0),
    T1 = al_put(T0, N1, true),
    N2 = xa_air_opt_loop_fresh_blk(H, "_vp", 0, Bi, T1),
    T2 = al_put(T1, N2, true),
    N3 = xa_air_opt_loop_fresh_blk(H, "_vp", 0, Bi, T2),
    T3 = al_put(T2, N3, true),
    N4 = xa_air_opt_loop_fresh_blk(H, "_vb", 0, Bi, T3),
    T4 = al_put(T3, N4, true),
    N5 = xa_air_opt_loop_fresh_blk(H, "_vb", 0, Bi, T4),
    T5 = al_put(T4, N5, true),
    N6 = xa_air_opt_loop_fresh_blk(H, "_vz", 0, Bi, T5),
    al_vec([N0, N1, N2, N3, N4, N5, N6, al_put(T5, N6, true)]).

%% Dual-width SLP rewrite of `plan` (128-bit, `w128` lanes) and `plan4` (256-bit, `2 * w128` lanes).
xa_air_opt_lv_u_dual(Fn, Fx, Lp, Iv, Dk, Cx, Plan, Plan4, Wa, Cm) ->
    W128 = xa_air_opt_lv_vf(al_at(Plan, 0)),
    Pf = xa_air_opt_lv_u_pfx(Fx, Iv, Dk, Cx, Wa, true, 2),
    D1 = al_car(Pf),
    Hb = al_nth(1, Pf),
    Sp = case (Pf =:= nil orelse Pf =:= []) of
        true -> nil;
        false ->
            xa_air_opt_lv_slp_pre(
                al_at(Plan, 3),
                al_at(Plan, 4),
                case al_truthy(Cm) of
                    true -> al_at(Plan, 6);
                    false -> nil
                end,
                Cx,
                nil,
                al_nth(0, D1),
                al_cdr(Hb),
                al_car(Hb),
                case al_truthy(Cm) of
                    true -> al_put(#{}, "cm", true);
                    false -> case ((al_at(Plan, 0) =:= "f64") andalso (xa_list_len(al_at(Plan, 4)) > 6)) of
                        true -> al_put(#{}, "ibc", true);
                        false -> #{}
                    end
                end
            )
    end,
    case (Sp =:= nil orelse Sp =:= []) of
        true -> nil;
        false ->
            D2 = xa_air_opt_lv_u_d2(Fx, Lp, Dk, Cx, Wa, al_nth(0, Sp), al_nth(1, Sp), al_nth(2, D1)),
            Rsel = al_nth(1, D2),
            Ms2 = al_nth(2, Rsel),
            Nm = xa_air_opt_lv_u_dual_names(Lp, Fx, al_at(Ms2, 1)),
            Arm2 = xa_air_opt_lv_u_arm(
                Fx,
                Lp,
                Iv,
                Cx,
                Plan,
                W128,
                al_nth(1, D1),
                al_at(Nm, 3),
                al_at(Nm, 5),
                nil,
                al_nth(2, Sp),
                al_nth(3, Sp),
                Rsel,
                al_at(Ms2, 2),
                al_at(Nm, 7)
            ),
            Lim4 = case ((al_at(Plan, 5) =:= s) orelse (al_at(Plan4, 5) =:= s2)) of
                true -> al_nth(4, D1);
                false -> al_nth(1, D1)
            end,
            Arm4 = case (Arm2 =:= nil orelse Arm2 =:= []) of
                true -> nil;
                false ->
                    xa_air_opt_lv_u_arm(
                        Fx,
                        Lp,
                        Iv,
                        Cx,
                        Plan4,
                        al_wrap((2 * W128)),
                        Lim4,
                        al_at(Nm, 2),
                        al_at(Nm, 4),
                        al_at(Nm, 6),
                        al_nth(2, Sp),
                        al_nth(3, Sp),
                        Rsel,
                        al_at(Ms2, 2),
                        al_nth(4, Arm2)
                    )
            end,
            case (Arm4 =:= nil orelse Arm4 =:= []) of
                true -> nil;
                false -> xa_air_opt_lv_u_dual_asm(Fn, Fx, Lp, Dk, Wa, D1, D2, Nm, Arm2, Arm4)
            end
    end.

%% Blocks of a dual-width rewrite.
xa_air_opt_lv_u_dual_asm(Fn, Fx, Lp, Dk, Wa, D1, D2, Nm, Arm2, Arm4) ->
    A2 = al_nth(0, D2),
    Ms2 = al_nth(2, al_nth(1, D2)),
    Href = ['blk-ref', al_at(Lp, 5), al_nth(2, D2)],
    Sref = ['blk-ref', al_at(Nm, 1), nil],
    Wf = case (not (A2 =:= nil orelse A2 =:= [])) of
        true ->
            xa_air_opt_lv_u_has_w_p(al_at(Wa, 5));
        false -> nil
    end,
    Sel = xa_air_opt_lv_avx2_sel(al_at(Nm, 1), al_at(Nm, 2), al_at(Nm, 3), al_nth(4, Arm4), Fx),
    B1 = xa_air_opt_loop_disp_blk(
        Dk,
        al_nth(3, D1),
        xa_air_mk_term("br", [al_nth(2, D1), ['blk-ref', al_at(Nm, 0), nil], Href], nil, nil)
    ),
    B2 = xa_air_mk_blk(
        -1,
        al_at(Nm, 0),
        nil,
        xa_air_list_to_vec(lists:reverse(al_at(Ms2, 0))),
        case (A2 =:= nil orelse A2 =:= []) of
            true -> xa_air_opt_loop_jump(Sref);
            false -> xa_air_mk_term("br", [al_car(A2), Sref, Href], nil, nil)
        end,
        case al_truthy(Wf) of
            true -> ["lv-wdisp"];
            false -> nil
        end
    ),
    Vz = xa_air_opt_lv_avx2_vz(al_at(Nm, 6), al_at(Lp, 5), al_nth(5, Arm4)),
    H4 = case al_truthy(Wf) of
        true -> xa_air_opt_lv_mark_wfh(al_nth(0, Arm4));
        false -> al_nth(0, Arm4)
    end,
    H2 = case al_truthy(Wf) of
        true -> xa_air_opt_lv_mark_wfh(al_nth(0, Arm2));
        false -> al_nth(0, Arm2)
    end,
    [xa_air_opt_lv_avx2_eff(
    xa_air_opt_loop_assemble(
        Fn,
        Fx,
        Lp,
        #{},
        [
            B1,
            B2,
            al_car(Sel),
            al_nth(1, Arm4),
            H4,
            al_nth(2, Arm4),
            Vz,
            al_nth(1, Arm2),
            H2,
            al_nth(2, Arm2)
        ],
        al_at(Dk, 0)
    )
) | [al_nth(3, Arm2), al_nth(3, Arm4)]].

%% Vector header block `b` with the `lv-wfh` mark added (the fast header ACR revocation must find unreachable).
xa_air_opt_lv_mark_wfh(B) ->
    xa_air_mk_blk(
        xa_air_blk_id(B),
        xa_air_blk_name(B),
        xa_air_blk_params(B),
        xa_air_blk_insts(B),
        xa_air_blk_term(B),
        al_cons("lv-wfh", xa_air_blk_attrs(B))
    ).

%% True when the check records `chks` hold a writability probe ('w): the dispatch then proves ownership once for the
%% whole vector loop, so ACR revocation (xa-air-opt-loop-unforce-fn) must be able to route it to the checked loop.
xa_air_opt_lv_u_has_w_p(Chks) ->
    case (Chks =:= nil orelse Chks =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Chks)) =:= w) of
            true -> true;
            false -> xa_air_opt_lv_u_has_w_p(al_cdr(Chks))
        end
    end.

%% SLP rewrite of `plan`.
xa_air_opt_lv_u_slp(Fn, Fx, Lp, Iv, Dk, Cx, Plan, Wa, Plan4) ->
    D0 = case (Plan4 =:= nil orelse Plan4 =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_u_dual(Fn, Fx, Lp, Iv, Dk, Cx, Plan, Plan4, Wa, true)
    end,
    D = case ((not (D0 =:= nil orelse D0 =:= [])) orelse (Plan4 =:= nil orelse Plan4 =:= [])) of
        true -> D0;
        false -> xa_air_opt_lv_u_dual(Fn, Fx, Lp, Iv, Dk, Cx, Plan, Plan4, Wa, nil)
    end,
    case (not (D =:= nil orelse D =:= [])) of
        true -> D;
        false ->
            R = xa_air_opt_lv_u_build(Fn, Fx, Lp, Iv, Dk, Cx, Plan, Wa, true),
            case (R =:= nil orelse R =:= []) of
                true -> xa_air_opt_lv_u_build(Fn, Fx, Lp, Iv, Dk, Cx, Plan, Wa, nil);
                false -> R
            end
    end.

%% The plan of a two-latch trace when it also runs 256-bit vectors (every lane group a multiple of 2*vf lanes and
%% every value-tree op supported at 256-bit width by xa-air-opt-lv-w4-ety-p), else nil.
xa_air_opt_lv_w4_plan(Plan) ->
    case ((not (Plan =:= nil orelse Plan =:= [])) andalso
        al_truthy(xa_air_opt_lv_w4_ety_p(al_at(Plan, 0), al_at(Plan, 2))) andalso
        al_truthy(xa_air_opt_lv_w4_gs_p(al_at(Plan, 2), al_wrap((2 * xa_air_opt_lv_vf(al_at(Plan, 0))))))) of
        true -> Plan;
        false -> nil
    end.

%% True when lane groups `gs` of element type `ety` have a register-resident 256-bit form for every value-tree op: any
%% `f64` tree, `i64` add/xor/or, `f32` add/mul/fma, or `i32`/`i8` xor/or (copies and fills always qualify).
xa_air_opt_lv_w4_ety_p(Ety, Gs) ->
    case (Ety =:= "f64") of
        true -> true;
        false -> case (Ety =:= "i64") of
            true -> xa_air_opt_lv_w4_ops_p(xa_air_opt_lv_ms_trees(Gs, nil), ["v.add", "v.xor", "v.or"]);
            false -> case (Ety =:= "f32") of
                true -> xa_air_opt_lv_w4_ops_p(xa_air_opt_lv_ms_trees(Gs, nil), ["v.add", "v.mul", "v.fma"]);
                false -> case ((Ety =:= "i32") orelse (Ety =:= "i8")) of
                    true -> xa_air_opt_lv_w4_ops_p(xa_air_opt_lv_ms_trees(Gs, nil), ["v.xor", "v.or"]);
                    false -> nil
                end
            end
        end
    end.

%% True when every op node of the value trees in worklist `wl` is in `allow` (no unary node).
xa_air_opt_lv_w4_ops_p(Wl, Allow) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false -> case al_null(al_car(Wl)) of
            true -> xa_air_opt_lv_w4_ops_p(al_cdr(Wl), Allow);
            false -> case (al_car(al_car(Wl)) =:= o) of
                true -> case al_truthy(xa_air_opt_licm_str_in_p(al_nth(1, al_car(Wl)), Allow)) of
                    true ->
                        xa_air_opt_lv_w4_ops_p([al_nth(2, al_car(Wl)) | al_cons(al_nth(3, al_car(Wl)), al_cdr(Wl))], Allow);
                    false -> nil
                end;
                false -> case (al_car(al_car(Wl)) =:= f) of
                    true -> case al_truthy(xa_air_opt_licm_str_in_p(al_nth(1, al_car(Wl)), Allow)) of
                        true ->
                            xa_air_opt_lv_w4_ops_p((al_cdr(al_cdr(al_car(Wl))) ++ al_cdr(Wl)), Allow);
                        false -> nil
                    end;
                    false -> case (al_car(al_car(Wl)) =:= u) of
                        true -> nil;
                        false -> xa_air_opt_lv_w4_ops_p(al_cdr(Wl), Allow)
                    end
                end
            end
        end
    end.

%% True when every lane group of `gs` holds a multiple of `w256` lanes.
% -spec xa_air_opt_lv_w4_gs_p(any(), integer()) -> any().
xa_air_opt_lv_w4_gs_p(Gs, W256) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> true;
        false -> case ((W256 > 0) andalso (al_mod(al_at(al_car(Gs), 0), W256) =:= 0)) of
            true -> xa_air_opt_lv_w4_gs_p(al_cdr(Gs), W256);
            false -> nil
        end
    end.

%% True when the vector body `vb` under the vector header `vh` fits the register budget (xa-air-opt-lv-press).
xa_air_opt_lv_press_ok_p(Vb, Vh, Bm, Fx, Strict, Multi) ->
    P = xa_air_opt_lv_press(Vb, Vh, Bm, Fx),
    (((not (al_truthy(Strict) orelse al_truthy(Multi))) orelse (al_car(P) =< 14)) andalso
        ((not al_truthy(Multi)) orelse (al_cdr(P) =< 11))).

%% Peak register demand (xmm . gpr) of the vector body `vb` under the vector header `vh`, after the repeated pure.
xa_air_opt_lv_press(Vb, Vh, Bm, Fx) ->
    Hi = xa_air_blk_insts(al_nth(0, Vh)),
    Hg = xa_air_opt_lv_press_gvn(Hi, 0, al_len(Hi), #{}, #{}, nil),
    Bi = xa_air_blk_insts(Vb),
    G = xa_air_opt_lv_press_gvn(Bi, 0, al_len(Bi), al_nth(1, Hg), al_nth(2, Hg), nil),
    Insts = xa_air_list_to_vec(lists:reverse(al_nth(0, G))),
    N = al_len(Insts),
    Bt = xa_air_opt_lv_press_defs(Insts, 0, N, #{}),
    Pt = xa_air_opt_lv_press_ds(xa_air_blk_params(al_nth(0, Vh)), #{}),
    Ta = xa_air_term_args(xa_air_blk_term(Vb)),
    Ja = case al_truthy(xa_air_opt_loop_ref_p(al_car(Ta))) of
        true -> xa_air_opt_subst_ops(al_nth(2, al_car(Ta)), al_nth(1, G), nil);
        false -> nil
    end,
    S0 = xa_air_opt_lv_press_use(Ja, Bt, Pt, Bm, Fx, al_vec([#{}, #{}, #{}, #{}, 0, 0])),
    S = xa_air_opt_lv_press_scan(Insts, N, Bt, Pt, Bm, Fx, S0),
    al_cons(al_wrap((al_at(S, 4) + al_len(al_at(S, 2)))), al_wrap((al_wrap((al_at(S, 5) + al_len(al_at(S, 3)))) + 1))).

%% Instructions of insts[i..n) (renamed through `cn`) without the repeats of a pure single-result computation (same.
% -spec xa_air_opt_lv_press_gvn(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_lv_press_gvn(Insts, I, N, Cn, Seen, Acc) ->
    case (I >= N) of
        true -> [Acc, Cn, Seen];
        false ->
            Si = xa_air_opt_subst_inst(al_at(Insts, I), Cn),
            Ds = xa_air_inst_dsts(Si),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Si)),
            Key = case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_air_opt_licm_op_class(Op) =:= pure)) of
                true -> al_str([Op, xa_air_inst_args(Si), xa_air_inst_attrs(Si)]);
                false -> nil
            end,
            Old = case (Key =:= nil orelse Key =:= []) of
                true -> nil;
                false -> maps:get(Key, Seen, nil)
            end,
            case (not (Old =:= nil orelse Old =:= [])) of
                true -> xa_air_opt_lv_press_gvn(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    al_put(Cn, al_nth(0, al_car(Ds)), Old),
                    Seen,
                    Acc
                );
                false -> case (Key =:= nil orelse Key =:= []) of
                    true -> xa_air_opt_lv_press_gvn(Insts, al_wrap((I + 1)), N, Cn, Seen, al_cons(Si, Acc));
                    false -> xa_air_opt_lv_press_gvn(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Cn,
                        al_put(Seen, Key, [var, al_nth(0, al_car(Ds))]),
                        al_cons(Si, Acc)
                    )
                end
            end
    end.

%% Backward pressure scan over insts[0..i) from state #(lx lg ox og px.
% -spec xa_air_opt_lv_press_scan(any(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_press_scan(Insts, I, Bt, Pt, Bm, Fx, S) ->
    case (I =< 0) of
        true -> S;
        false ->
            Ins = al_at(Insts, al_wrap((I - 1))),
            Ds = xa_air_opt_lv_press_dnames(xa_air_inst_dsts(Ins), nil),
            case ((is_list(Ds) andalso Ds =/= []) andalso (not al_truthy(xa_air_opt_lv_press_live_p(Ds, S)))) of
                true -> xa_air_opt_lv_press_scan(Insts, al_wrap((I - 1)), Bt, Pt, Bm, Fx, S);
                false ->
                    S1 = xa_air_opt_lv_press_use(Ds, Bt, Pt, Bm, Fx, S),
                    Nx = al_len(al_at(S1, 0)),
                    Ng = al_len(al_at(S1, 1)),
                    S2 = xa_air_opt_lv_press_kill(
                        Ds,
                        al_vec([
                            al_at(S1, 0),
                            al_at(S1, 1),
                            al_at(S1, 2),
                            al_at(S1, 3),
                            case (Nx > al_at(S1, 4)) of
                                true -> Nx;
                                false -> al_at(S1, 4)
                            end,
                            case (Ng > al_at(S1, 5)) of
                                true -> Ng;
                                false -> al_at(S1, 5)
                            end
                        ])
                    ),
                    xa_air_opt_lv_press_scan(
                        Insts,
                        al_wrap((I - 1)),
                        Bt,
                        Pt,
                        Bm,
                        Fx,
                        xa_air_opt_lv_press_use(xa_air_inst_args(Ins), Bt, Pt, Bm, Fx, S2)
                    )
            end
    end.

%% True when a destination operand of `ds` is live in the body sets of scan state `s`.
xa_air_opt_lv_press_live_p(Ds, S) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> nil;
        false -> case (maps:is_key(al_nth(1, al_car(Ds)), al_at(S, 0)) orelse
            maps:is_key(al_nth(1, al_car(Ds)), al_at(S, 1))) of
            true -> true;
            false -> xa_air_opt_lv_press_live_p(al_cdr(Ds), S)
        end
    end.

%% Scan state `s` after the operands `as` are read: body values (typed in `bt`) join the live sets lx (XMM) / lg
%% (GPR), values from outside the body the whole-loop sets ox / og (classes from xa-air-opt-lv-press-of).
xa_air_opt_lv_press_use(As, Bt, Pt, Bm, Fx, S) ->
    case (As =:= nil orelse As =:= []) of
        true -> S;
        false -> case (not al_truthy(xa_air_opt_licm_var_p(al_car(As)))) of
            true -> xa_air_opt_lv_press_use(al_cdr(As), Bt, Pt, Bm, Fx, S);
            false -> Nm = al_nth(1, al_car(As)),
            C = xa_air_opt_lv_press_of(Nm, Bt, Pt, Bm, Fx),
            J = case (C =:= x) of
                true -> case maps:is_key(Nm, Bt) of
                    true -> 0;
                    false -> 2
                end;
                false -> case maps:is_key(Nm, Bt) of
                    true -> 1;
                    false -> 3
                end
            end,
            xa_air_opt_lv_press_use(
                al_cdr(As),
                Bt,
                Pt,
                Bm,
                Fx,
                xa_air_opt_lv_ps_set(S, J, al_put(al_at(S, J), Nm, true))
            )
        end
    end.

%% Scan state `s` with the destination operands `ds` removed from the live body sets.
xa_air_opt_lv_press_kill(Ds, S) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> S;
        false ->
            Nm = al_nth(1, al_car(Ds)),
            xa_air_opt_lv_press_kill(
                al_cdr(Ds),
                al_vec([
                    case maps:is_key(Nm, al_at(S, 0)) of
                        true -> maps:remove(Nm, al_at(S, 0));
                        false -> al_at(S, 0)
                    end,
                    case maps:is_key(Nm, al_at(S, 1)) of
                        true -> maps:remove(Nm, al_at(S, 1));
                        false -> al_at(S, 1)
                    end,
                    al_at(S, 2),
                    al_at(S, 3),
                    al_at(S, 4),
                    al_at(S, 5)
                ])
            )
    end.

%% Pressure scan state `s` with field j (0..5) replaced by `v`.
% -spec xa_air_opt_lv_ps_set(any(), integer(), any()) -> any().
xa_air_opt_lv_ps_set(S, J, V) ->
    al_vec([
        case (J =:= 0) of
            true -> V;
            false -> al_at(S, 0)
        end,
        case (J =:= 1) of
            true -> V;
            false -> al_at(S, 1)
        end,
        case (J =:= 2) of
            true -> V;
            false -> al_at(S, 2)
        end,
        case (J =:= 3) of
            true -> V;
            false -> al_at(S, 3)
        end,
        case (J =:= 4) of
            true -> V;
            false -> al_at(S, 4)
        end,
        case (J =:= 5) of
            true -> V;
            false -> al_at(S, 5)
        end
    ]).

%% Operands `(var name)` of the destination list `ds`.
xa_air_opt_lv_press_dnames(Ds, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_lv_press_dnames(al_cdr(Ds), al_cons([var, al_nth(0, al_car(Ds))], Acc))
    end.

%% Type map (name -> type) of the destinations.
% -spec xa_air_opt_lv_press_defs(any(), integer(), integer(), any()) -> any().
xa_air_opt_lv_press_defs(Insts, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            xa_air_opt_lv_press_defs(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_air_opt_lv_press_ds(xa_air_inst_dsts(al_at(Insts, I)), M)
            )
    end.

%% Type map `m` extended with the (name type ...) entries of a destination or parameter list.
xa_air_opt_lv_press_ds(Ds, M) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> M;
        false -> xa_air_opt_lv_press_ds(al_cdr(Ds), al_put(M, al_nth(0, al_car(Ds)), al_nth(1, al_car(Ds))))
    end.

%% Register class ('x XMM or 'g GPR) of a value the vector body reads: its body type (`bt`), else its vector-header
%% parameter type (`pt`), a hoisted broadcast (marked "bc:" in `bm`), else its function-wide type.
xa_air_opt_lv_press_of(Nm, Bt, Pt, Bm, Fx) ->
    xa_air_opt_lv_press_cls(
        case maps:is_key(Nm, Bt) of
            true -> maps:get(Nm, Bt, nil);
            false -> case maps:is_key(Nm, Pt) of
                true -> maps:get(Nm, Pt, nil);
                false -> case maps:is_key(("bc:" ++ Nm), Bm) of
                    true -> [vec];
                    false -> xa_air_opt_licm_type_of(Nm, al_at(Fx, 2))
                end
            end
        end
    ).

%% Register class of a value type: 'x for vector and floating-point types, else 'g (`b1` results live in GPRs too).
xa_air_opt_lv_press_cls(Ty) ->
    case (is_list(Ty) andalso Ty =/= []) of
        true -> x;
        false -> case ((Ty =:= "f64") orelse (Ty =:= "f32")) of
            true -> x;
            false -> g
        end
    end.

%% Per-iteration change of byte-position root `r` (a canonical form) when the IV's raw bits advance by `c`.
% -spec xa_air_opt_lv_dv(any(), any(), integer(), integer()) -> any().
xa_air_opt_lv_dv(R, Cx, C, D) ->
    case (R =:= nil orelse R =:= []) of
        true -> 0;
        false -> case (D > 12) of
            true -> nil;
            false -> case ((al_car(R) =:= bits) andalso (al_nth(1, R) =:= [hp, al_at(Cx, 4)])) of
                true -> case al_truthy(al_at(Cx, 5)) of
                    true -> C;
                    false -> nil
                end;
                false -> case ((al_car(R) =:= hp) andalso (al_nth(1, R) =:= al_at(Cx, 4))) of
                    true -> case al_truthy(al_at(Cx, 5)) of
                        true -> nil;
                        false -> C
                    end;
                    false -> case ((al_car(R) =:= add) orelse (al_car(R) =:= sub)) of
                        true -> xa_air_opt_lv_dv2(R, Cx, C, D);
                        false -> case ((al_car(R) =:= sar) orelse (al_car(R) =:= x8) orelse (al_car(R) =:= x4)) of
                            true -> xa_air_opt_lv_dv1(R, Cx, C, D);
                            false -> case ((al_car(R) =:= o) orelse (al_car(R) =:= hp)) of
                                true -> 0;
                                false -> case ((al_car(R) =:= bits) andalso
                                    al_pairp(al_nth(1, R)) andalso
                                    ((al_car(al_nth(1, R)) =:= o) orelse (al_car(al_nth(1, R)) =:= hp))) of
                                    true -> 0;
                                    false -> case ((al_car(R) =:= v) andalso
                                        al_truthy(begin
                                            E = xa_air_opt_lv_ev([var, al_nth(1, R)], Cx, nil, xa_air_opt_loop_ms(#{}), nil, 0),
                                            ((is_list(E) andalso E =/= []) andalso al_null(al_nth(3, E)))
                                        end)) of
                                        true -> 0;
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

%% Change of an untagging ('sar r) (exact when the inner change is a multiple of 8) or a scaling ('x8 / 'x4 r) for
%% xa-air-opt-lv-dv.
% -spec xa_air_opt_lv_dv1(any(), any(), integer(), integer()) -> any().
xa_air_opt_lv_dv1(R, Cx, C, D) ->
    X = xa_air_opt_lv_dv(al_nth(1, R), Cx, C, al_wrap((D + 1))),
    case (not is_number(X)) of
        true -> nil;
        false -> case (al_car(R) =:= x8) of
            true -> al_wrap((8 * X));
            false -> case (al_car(R) =:= x4) of
                true -> al_wrap((4 * X));
                false -> case ((X band 7) =:= 0) of
                    true -> al_wrap(al_div(X, 8));
                    false -> nil
                end
            end
        end
    end.

%% Change of a sum or difference root for xa-air-opt-lv-dv.
% -spec xa_air_opt_lv_dv2(any(), any(), integer(), integer()) -> any().
xa_air_opt_lv_dv2(R, Cx, C, D) ->
    X = xa_air_opt_lv_dv(al_nth(1, R), Cx, C, al_wrap((D + 1))),
    Y = xa_air_opt_lv_dv(al_nth(2, R), Cx, C, al_wrap((D + 1))),
    case (is_number(X) andalso is_number(Y)) of
        true ->
            case (al_car(R) =:= add) of
                true -> al_wrap((X + Y));
                false -> al_wrap((X - Y))
            end;
        false -> nil
    end.

%% One-lane groups #(u lanes dterm droot trees es c0 early) of the single-latch store entries `es`: each stores
%% element type `ety` at a root advancing `eb` bytes per iteration (IV raw step `c`) and has a value tree.
% -spec xa_air_opt_lv_s_gbuild(any(), any(), integer(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_lv_s_gbuild(Es, Cx, C, U, Eb, Ety, Lds, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(Es),
            T0 = case ((al_nth(2, E) =:= Ety) andalso (xa_air_opt_lv_dv(al_nth(4, E), Cx, C, 0) =:= Eb)) of
                true -> xa_air_opt_lv_vt(al_nth(8, E), Cx, Ety, Lds, 0);
                false -> nil
            end,
            case (T0 =:= nil orelse T0 =:= []) of
                true -> nil;
                false ->
                    xa_air_opt_lv_s_gbuild(
                        al_cdr(Es),
                        Cx,
                        C,
                        U,
                        Eb,
                        Ety,
                        Lds,
                        al_cons(al_vec([U, al_put(#{}, 0, E), al_nth(3, E), al_nth(4, E), [T0], [E], al_nth(5, E), nil]), Acc)
                    )
            end
    end.

%% SLP plan (xa-air-opt-lv-ms-plan) of a single-latch trace whose lanes are `u` consecutive iterations.
% -spec xa_air_opt_lv_s_plan(any(), any(), integer(), integer()) -> any().
xa_air_opt_lv_s_plan(Ws, Cx, C, U) ->
    Es = xa_air_opt_lv_slp_ents(lists:reverse(al_at(Ws, 4)), Cx, nil),
    Ety = case (is_list(Es) andalso Es =/= []) of
        true -> al_nth(2, al_car(Es));
        false -> ""
    end,
    Eb = xa_air_opt_lv_eb(Ety),
    Gs = case ((is_list(Es) andalso Es =/= []) andalso (Eb > 0) andalso (xa_list_len(Es) =< 4)) of
        true -> xa_air_opt_lv_s_gbuild(Es, Cx, C, U, Eb, Ety, al_at(Ws, 3), nil);
        false -> nil
    end,
    xa_air_opt_lv_ms_plan(Gs, Ety, U, s, Cx, C, #{}, al_at(Ws, 3)).

%% Element type of the first store in walk state `wa`, or "".
% local
xa_air_opt_lv_s_ety(Wa) ->
    Sts = al_at(Wa, 4),
    S0 = case (is_list(Sts) andalso Sts =/= []) of
        true -> al_cdr(al_car(Sts));
        false -> nil
    end,
    A0 = case (S0 =:= nil orelse S0 =:= []) of
        true -> nil;
        false -> al_car(xa_air_inst_args(S0))
    end,
    case ((is_list(A0) andalso A0 =/= []) andalso (al_car(A0) =:= 'imm-type')) of
        true -> al_str(al_nth(1, A0));
        false -> ""
    end.

%% Validate/resize 2-lane groups `gs` for `u` iterations (1 -> 2 lanes, 2 -> 4 lanes) advancing `2*eb` bytes per iter.
% local
% -spec xa_air_opt_lv_s2_gs(any(), any(), integer(), integer(), integer(), any()) -> any().
xa_air_opt_lv_s2_gs(Gs, Cx, C, U, Eb, Acc) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Gr = al_car(Gs),
            case ((al_at(Gr, 0) =:= 2) andalso (xa_air_opt_lv_dv(al_at(Gr, 3), Cx, C, 0) =:= al_wrap((2 * Eb)))) of
                true ->
                    xa_air_opt_lv_s2_gs(
                        al_cdr(Gs),
                        Cx,
                        C,
                        U,
                        Eb,
                        al_cons(al_vec([
                            al_wrap((2 * U)),
                            al_at(Gr, 1),
                            al_at(Gr, 2),
                            al_at(Gr, 3),
                            al_at(Gr, 4),
                            al_at(Gr, 5),
                            al_at(Gr, 6),
                            nil
                        ]), Acc)
                    );
                false -> nil
            end
    end.

%% 2x-unrolled single-latch SLP plan (`mode = 's2`, `u = 1` for 128-bit or `u = 2` for 256-bit) over 2-lane groups.
% local
% -spec xa_air_opt_lv_s2_plan(any(), any(), integer(), integer()) -> any().
xa_air_opt_lv_s2_plan(Ws, Cx, C, U) ->
    Es = xa_air_opt_lv_slp_ents(lists:reverse(al_at(Ws, 4)), Cx, nil),
    Ety = case (is_list(Es) andalso Es =/= []) of
        true -> al_nth(2, al_car(Es));
        false -> ""
    end,
    Eb = xa_air_opt_lv_eb(Ety),
    Ps = case ((is_list(Es) andalso Es =/= []) andalso (xa_air_opt_lv_vf(Ety) =:= 2)) of
        true -> xa_air_opt_lv_slp_part(Es, nil, #{});
        false -> nil
    end,
    Gs0 = case ((is_list(Ps) andalso Ps =/= []) andalso (xa_list_len(Ps) =< 4)) of
        true -> xa_air_opt_lv_slp_gbuild(Ps, Cx, Ety, al_at(Ws, 3), nil);
        false -> nil
    end,
    Gs = case (Gs0 =:= nil orelse Gs0 =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_s2_gs(Gs0, Cx, C, U, Eb, nil)
    end,
    xa_air_opt_lv_ms_plan(Gs, Ety, U, s2, Cx, C, #{}, al_at(Ws, 3)).

%% 256-bit `s2` plan doubling a 2-lane two-latch `plan` across 2 iterations when `iv.k == iv.step` and ops fit 256-bit.
% local
xa_air_opt_lv_w4_s2_plan(Plan, Ws, Cx, Iv) ->
    Ety = case (Plan =:= nil orelse Plan =:= []) of
        true -> "";
        false -> al_at(Plan, 0)
    end,
    Eb = xa_air_opt_lv_eb(Ety),
    C = al_at(Iv, 5),
    case ((not (Plan =:= nil orelse Plan =:= [])) andalso
        (xa_air_opt_lv_vf(Ety) =:= 2) andalso
        (al_at(Iv, 12) =:= C) andalso
        al_truthy(xa_air_opt_lv_w4_ety_p(Ety, al_at(Plan, 2)))) of
        true ->
            Gs = xa_air_opt_lv_s2_gs(al_at(Plan, 2), Cx, C, 2, Eb, nil),
            case (Gs =:= nil orelse Gs =:= []) of
                true -> nil;
                false -> xa_air_opt_lv_ms_plan(Gs, Ety, 2, s2, Cx, C, #{}, al_at(Ws, 3))
            end;
        false -> nil
    end.

%% True when every dispatch pair or `'noov` guard of `ps` is in `qs` (so a 256-bit arm never drops a guard).
% local
xa_air_opt_lv_sub_p(Ps, Qs) ->
    case (Ps =:= nil orelse Ps =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xa_air_opt_lv_mem_op_p(al_car(Ps), Qs)) of
                true ->
                    xa_air_opt_lv_sub_p(al_cdr(Ps), Qs);
                false -> nil
            end
    end.

%% Attempts the iteration-lane SLP rewrite of a canonical single-latch loop (`lp`, `iv`, `step = 1` or 2x-unrolled `step = 2`).
xa_air_opt_lv_s_try(Fn, Fx, Lp, Iv) ->
    C = al_at(Iv, 5),
    Unit = case al_truthy(al_at(Iv, 2)) of
        true -> 8;
        false -> 1
    end,
    S2P = (C =:= al_wrap((2 * Unit))),
    Wa = case (al_at(Iv, 8) =:= add) of
        true -> xa_air_opt_lv_u_run(Lp, Iv, Fx, #{}, #{});
        false -> nil
    end,
    Vf = case (Wa =:= nil orelse Wa =:= []) of
        true -> 0;
        false -> xa_air_opt_lv_vf(xa_air_opt_lv_s_ety(Wa))
    end,
    case ((Vf =< 0) orelse (al_truthy(S2P) andalso (not (Vf =:= 2)))) of
        true -> nil;
        false ->
            Lp2 = al_vec([
                al_at(Lp, 0),
                al_at(Lp, 1),
                al_at(Lp, 2),
                al_at(Lp, 3),
                al_at(Lp, 4),
                al_at(Lp, 5),
                al_at(Wa, 8),
                al_at(Lp, 7)
            ]),
            Iv2 = al_vec([
                al_at(Iv, 0),
                al_at(Iv, 1),
                al_at(Iv, 2),
                al_at(Iv, 3),
                al_at(Iv, 4),
                C,
                al_at(Iv, 6),
                al_at(Iv, 7),
                add,
                nil,
                nil,
                nil,
                case al_truthy(S2P) of
                    true -> C;
                    false -> al_wrap((Vf * C))
                end,
                case al_truthy(S2P) of
                    true -> 0;
                    false -> al_wrap((al_wrap((Vf - 1)) * C))
                end
            ]),
            Hblk = al_at(al_at(Fx, 0), al_at(Lp, 0)),
            Hps = xa_air_blk_params(Hblk),
            Pwfm = xa_air_opt_lv_u_pwf_map(Hps, xa_air_blk_attrs(Hblk), #{}),
            Hinv = xa_air_opt_lv_u_hinv(Hps, al_at(Lp2, 6), 0, al_at(Iv, 0), #{}),
            Npwf = xa_air_opt_lv_u_pwf_cnt(Hps, al_at(Lp2, 6), 0, al_at(Iv, 0), Pwfm, 0),
            Dk = xa_air_opt_loop_disp(Lp2, Fx, #{}),
            Cx = al_vec([Lp2, Fx, al_at(Dk, 2), al_at(Wa, 1), al_at(Iv, 1), al_at(Iv, 2), Hinv]),
            InvOk = (al_wrap((al_len(Hinv) + Npwf)) =:= al_wrap((xa_list_len(Hps) - 1))),
            Plan = case (not al_truthy(InvOk)) of
                true -> nil;
                false -> case al_truthy(S2P) of
                    true -> xa_air_opt_lv_s2_plan(Wa, Cx, C, 1);
                    false -> xa_air_opt_lv_s_plan(Wa, Cx, C, Vf)
                end
            end,
            P4 = case ((not (Plan =:= nil orelse Plan =:= [])) andalso
                al_truthy(xa_air_opt_lv_w4_ety_p(al_at(Plan, 0), al_at(Plan, 2)))) of
                true ->
                    case al_truthy(S2P) of
                        true -> xa_air_opt_lv_s2_plan(Wa, Cx, C, 2);
                        false -> xa_air_opt_lv_s_plan(Wa, Cx, C, al_wrap((2 * Vf)))
                    end;
                false -> nil
            end,
            Plan4 = case ((not (P4 =:= nil orelse P4 =:= [])) andalso
                al_truthy(xa_air_opt_lv_sub_p(al_at(P4, 3), al_at(Plan, 3)))) of
                true -> P4;
                false -> nil
            end,
            case (Plan =:= nil orelse Plan =:= []) of
                true -> nil;
                false -> xa_air_opt_lv_u_slp(Fn, Fx, Lp2, Iv2, Dk, Cx, Plan, Wa, Plan4)
            end
    end.

%% True when a header parameter other than the IV (index `pidx`) is a loop-carried `f64` (not in `hinv`).
% -spec xa_air_opt_lv_u_facc_p(any(), any(), integer(), integer()) -> any().
xa_air_opt_lv_u_facc_p(Hps, Hinv, Pidx, K) ->
    case (Hps =:= nil orelse Hps =:= []) of
        true -> nil;
        false -> case ((not (K =:= Pidx)) andalso
            (al_nth(1, al_car(Hps)) =:= "f64") andalso
            (not maps:is_key(al_nth(0, al_car(Hps)), Hinv))) of
            true -> true;
            false -> xa_air_opt_lv_u_facc_p(al_cdr(Hps), Hinv, Pidx, al_wrap((K + 1)))
        end
    end.

%% Attempts the hot-path trace / SLP rewrite of the two-latch loop headed by `h`.
% -spec xa_air_opt_lv_u_try(any(), any(), integer()) -> any().
xa_air_opt_lv_u_try(Fn, Fx, H) ->
    G = case al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(Fn), "acr-preempt")) of
        true -> nil;
        false -> xa_air_opt_lv_u_guard(H, Fx)
    end,
    Lp0 = case (G =:= nil orelse G =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_u_rec(H, G, Fx)
    end,
    Iv = case ((Lp0 =:= nil orelse Lp0 =:= []) orelse (Lp0 =:= entry)) of
        true -> nil;
        false -> xa_air_opt_lv_u_iv(Lp0, G, Fx)
    end,
    Wa = case (Iv =:= nil orelse Iv =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_u_run(Lp0, Iv, Fx, #{}, #{})
    end,
    case (Lp0 =:= entry) of
        true -> entry;
        false -> case (Wa =:= nil orelse Wa =:= []) of
            true -> nil;
            false -> Lp = al_vec([
                al_at(Lp0, 0),
                al_at(Lp0, 1),
                al_at(Lp0, 2),
                al_at(Lp0, 3),
                al_at(Lp0, 4),
                al_at(Lp0, 5),
                al_at(Wa, 8),
                al_at(Lp0, 7)
            ]),
            Hps = xa_air_blk_params(al_at(al_at(Fx, 0), H)),
            Hinv = xa_air_opt_lv_u_hinv(Hps, al_at(Lp, 6), 0, al_at(Iv, 0), #{}),
            Dk = xa_air_opt_loop_disp(Lp, Fx, #{}),
            Cx = al_vec([Lp, Fx, al_at(Dk, 2), al_at(Wa, 1), al_at(Iv, 1), al_at(Iv, 2), Hinv]),
            Plan = case (al_len(Hinv) =:= al_wrap((xa_list_len(Hps) - 1))) of
                true -> xa_air_opt_lv_slp_plan(Wa, Cx);
                false -> nil
            end,
            P4a = xa_air_opt_lv_w4_plan(Plan),
            P4b = case (not (P4a =:= nil orelse P4a =:= [])) of
                true -> P4a;
                false -> xa_air_opt_lv_w4_s2_plan(Plan, Wa, Cx, Iv)
            end,
            P4 = case ((not (P4b =:= nil orelse P4b =:= [])) andalso
                al_truthy(xa_air_opt_lv_sub_p(al_at(P4b, 3), al_at(Plan, 3)))) of
                true -> P4b;
                false -> nil
            end,
            R = case (Plan =:= nil orelse Plan =:= []) of
                true -> nil;
                false -> xa_air_opt_lv_u_slp(Fn, Fx, Lp, Iv, Dk, Cx, Plan, Wa, P4)
            end,
            case (not (R =:= nil orelse R =:= [])) of
                true -> R;
                false -> case ((not (Plan =:= nil orelse Plan =:= [])) andalso al_null(al_cdr(al_at(Plan, 2)))) of
                    true -> nil;
                    false -> case (al_null(al_at(Wa, 5)) orelse al_truthy(xa_air_opt_lv_u_facc_p(Hps, Hinv, al_at(Iv, 0), 0))) of
                        true -> nil;
                        false -> xa_air_opt_lv_u_build(Fn, Fx, Lp, Iv, Dk, Cx, nil, Wa, nil)
                    end
                end
            end
        end
    end.

%% True when `insts[i..n)` contains a `call.rt` to an `rt_ffi_*` routine.
% local
% -spec xa_air_opt_loop_ffi_has_rt_p(any(), integer(), integer()) -> any().
xa_air_opt_loop_ffi_has_rt_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            case ((Op =:= "call.rt") andalso
                al_truthy(begin
                    Cn = xa_air_v_callee_name(xa_air_inst_args(Ins)),
                    case is_list(Cn) of true -> string_eq_at(Cn, 0, "rt_ffi_"); false -> nil end
                end)) of
                true -> true;
                false -> xa_air_opt_loop_ffi_has_rt_p(Insts, al_wrap((I + 1)), N)
            end
    end.

%% True when block id `bid` is a cold block containing a `call.rt rt_ffi_*`.
xa_air_opt_loop_ffi_cold_p(Bid, Blocks) ->
    case (not is_number(Bid)) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, Bid),
            Insts = xa_air_blk_insts(Blk),
            case al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "cold")) of
                true ->
                    xa_air_opt_loop_ffi_has_rt_p(Insts, 0, al_len(Insts));
                false -> nil
            end
    end.

%% Returns `(op . need-fix-p)` when `a` is an invariant `i64` (already materializable, `need-fix-p = nil`) or
%% `(l.val.bits pv)` for an invariant `val` var `pv` (`need-fix-p = t`), else nil.
% local
xa_air_opt_loop_ffi_inv_wp(A, Lp, Fx) ->
    case al_truthy(xa_air_opt_loop_inv_i64_p(A, Lp, Fx)) of
        true -> [A];
        false -> case ((xa_air_opt_loop_def_op(A, Fx) =:= "l.val.bits") andalso
            al_truthy(begin
                Va = al_car(xa_air_opt_loop_def_args(A, Fx)),
                case al_truthy(xa_air_opt_licm_var_p(Va)) of
                    true ->
                        case (xa_air_opt_licm_type_of(al_nth(1, Va), al_at(Fx, 2)) =:= "val") of
                            true ->
                                xa_air_opt_loop_inv_p(Va, Lp, Fx);
                            false -> nil
                        end;
                    false -> nil
                end
            end)) of
            true -> al_cons(al_car(xa_air_opt_loop_def_args(A, Fx)), true);
            false -> nil
        end
    end.

%% True when operand `a` is `(l.tc.load (type i64) (sym sandbox))`.
% local
xa_air_opt_loop_ffi_sb_op_p(A, Fx) ->
    Ins = case al_truthy(xa_air_opt_licm_var_p(A)) of
        true -> xa_air_opt_loop_def(al_nth(1, A), Fx);
        false -> nil
    end,
    case (not (Ins =:= nil orelse Ins =:= [])) of
        true ->
            xa_air_opt_licm_sandbox_tc_p(xa_air_opt_licm_opstr(xa_air_inst_op(Ins)), xa_air_inst_args(Ins));
        false -> nil
    end.

%% Match `(l.add a0 a1)` as `(wp-spec . wo-spec)` with one invariant base and one linear offset (`sar = nil`, <= 1 term).
% local
xa_air_opt_loop_ffi_sum_parts(A0, A1, Lp, Iv, Fx) ->
    W0 = xa_air_opt_loop_ffi_inv_wp(A0, Lp, Fx),
    S1 = case (W0 =:= nil orelse W0 =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_idx(A1, Lp, Iv, Fx)
    end,
    case ((not (S1 =:= nil orelse S1 =:= [])) andalso
        (not al_truthy(al_nth(2, S1))) andalso
        (xa_list_len(al_nth(2, al_nth(0, S1))) =< 1)) of
        true -> al_cons(W0, S1);
        false ->
            W1 = xa_air_opt_loop_ffi_inv_wp(A1, Lp, Fx),
            S0 = case (W1 =:= nil orelse W1 =:= []) of
                true -> nil;
                false -> xa_air_opt_loop_idx(A0, Lp, Iv, Fx)
            end,
            case ((not (S0 =:= nil orelse S0 =:= [])) andalso
                (not al_truthy(al_nth(2, S0))) andalso
                (xa_list_len(al_nth(2, al_nth(0, S0))) =< 1)) of
                true -> al_cons(W1, S0);
                false -> nil
            end
    end.

%% Inspect non-cold body block `b` for an FFI guard branching to a cold `rt_ffi_*` block: returns `(kind bid pass-arm
%% wp-spec extra)` or nil.
xa_air_opt_loop_ffi_check(B, Lp, Iv, Fx) ->
    Blocks = al_at(Fx, 0),
    Blkidx = al_at(Fx, 1),
    Term = xa_air_blk_term(al_at(Blocks, B)),
    Targs = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    C = case ((not (Term =:= nil orelse Term =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "br") andalso
        (xa_list_len(Targs) =:= 3) andalso
        al_truthy(xa_air_opt_licm_var_p(al_nth(0, Targs)))) of
        true -> al_nth(0, Targs);
        false -> nil
    end,
    Cop = case (C =:= nil orelse C =:= []) of
        true -> "";
        false -> xa_air_opt_loop_def_op(C, Fx)
    end,
    Ca = case (C =:= nil orelse C =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_def_args(C, Fx)
    end,
    Tbid = case (C =:= nil orelse C =:= []) of
        true -> nil;
        false -> maps:get(al_nth(1, al_nth(1, Targs)), Blkidx, nil)
    end,
    Fbid = case (C =:= nil orelse C =:= []) of
        true -> nil;
        false -> maps:get(al_nth(1, al_nth(2, Targs)), Blkidx, nil)
    end,
    case ((C =:= nil orelse C =:= []) orelse (not (xa_list_len(Ca) =:= 2))) of
        true -> nil;
        false -> case ((Cop =:= "l.eq") andalso
            (xa_air_opt_loop_imm(al_nth(1, Ca)) =:= 2) andalso
            al_truthy(xa_air_opt_loop_ffi_sb_op_p(al_nth(0, Ca), Fx)) andalso
            al_truthy(xa_air_opt_loop_ffi_cold_p(Tbid, Blocks))) of
            true -> [sb, B, 2, nil, nil];
            false -> case ((Cop =:= "l.ne") andalso
                (xa_air_opt_loop_imm(al_nth(1, Ca)) =:= 2) andalso
                al_truthy(xa_air_opt_loop_ffi_sb_op_p(al_nth(0, Ca), Fx)) andalso
                al_truthy(xa_air_opt_loop_ffi_cold_p(Fbid, Blocks))) of
                true -> [sb, B, 1, nil, nil];
                false -> case (not al_truthy(xa_air_opt_loop_ffi_cold_p(Fbid, Blocks))) of
                    true -> nil;
                    false -> case ((Cop =:= "l.eq") andalso
                        (xa_air_opt_loop_imm(al_nth(1, Ca)) =:= 0) andalso
                        (xa_air_opt_loop_def_op(al_nth(0, Ca), Fx) =:= "l.and") andalso
                        al_truthy(begin
                            Aa = xa_air_opt_loop_def_args(al_nth(0, Ca), Fx),
                            ((xa_list_len(Aa) =:= 2) andalso (xa_air_opt_loop_imm(al_nth(1, Aa)) =:= 7))
                        end)) of
                        true -> Ws = xa_air_opt_loop_ffi_inv_wp(al_nth(0, xa_air_opt_loop_def_args(al_nth(0, Ca), Fx)), Lp, Fx),
                        case (Ws =:= nil orelse Ws =:= []) of
                            true -> nil;
                            false -> [fix, B, 1, Ws, nil]
                        end;
                        false -> case (((Cop =:= "l.gt") orelse (Cop =:= "l.ge")) andalso (xa_air_opt_loop_imm(al_nth(1, Ca)) =:= 0)) of
                            true -> Lhs = al_nth(0, Ca),
                            GeP = (Cop =:= "l.ge"),
                            Ws_1 = xa_air_opt_loop_ffi_inv_wp(Lhs, Lp, Fx),
                            case (not (Ws_1 =:= nil orelse Ws_1 =:= [])) of
                                true -> [pos, B, 1, Ws_1, GeP];
                                false -> case ((xa_air_opt_loop_def_op(Lhs, Fx) =:= "l.add") andalso
                                    (xa_list_len(xa_air_opt_loop_def_args(Lhs, Fx)) =:= 2)) of
                                    true -> La = xa_air_opt_loop_def_args(Lhs, Fx),
                                    Sp = xa_air_opt_loop_ffi_sum_parts(al_nth(0, La), al_nth(1, La), Lp, Iv, Fx),
                                    case (Sp =:= nil orelse Sp =:= []) of
                                        true -> nil;
                                        false -> [sum, B, 1, al_car(Sp), [al_cdr(Sp), GeP]]
                                    end;
                                    false -> nil
                                end
                            end;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Collect FFI guards across non-cold body blocks dominated by the loop guard's continuing arm (up to 64).
xa_air_opt_loop_ffi_checks(Bids, Lp, Iv, Fx, Acc) ->
    case ((Bids =:= nil orelse Bids =:= []) orelse (xa_list_len(Acc) >= 64)) of
        true -> lists:reverse(Acc);
        false -> case ((al_car(Bids) =:= al_at(Lp, 0)) orelse
            al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_at(al_at(Fx, 0), al_car(Bids))), "cold")) orelse
            (not al_truthy(xa_air_v_dom_p(maps:get(al_nth(1, al_at(Iv, 6)), al_at(Fx, 1), nil), al_car(Bids), al_at(Fx, 5))))) of
            true -> xa_air_opt_loop_ffi_checks(al_cdr(Bids), Lp, Iv, Fx, Acc);
            false -> Ck = xa_air_opt_loop_ffi_check(al_car(Bids), Lp, Iv, Fx),
            xa_air_opt_loop_ffi_checks(
                al_cdr(Bids),
                Lp,
                Iv,
                Fx,
                case (Ck =:= nil orelse Ck =:= []) of
                    true -> Acc;
                    false -> al_cons(Ck, Acc)
                end
            )
        end
    end.

%% Record each FFI guard's forced pass arm in forcing map `m`.
xa_air_opt_loop_ffi_fmap(Fcks, M) ->
    case (Fcks =:= nil orelse Fcks =:= []) of
        true -> M;
        false -> xa_air_opt_loop_ffi_fmap(al_cdr(Fcks), al_put(M, al_nth(1, al_car(Fcks)), al_nth(2, al_car(Fcks))))
    end.

%% Force each FFI guard block in cloned blocks `cblks` to jump along its pass arm.
xa_air_opt_loop_ffi_force(Fcks, Cblks, Blocks, Bmap) ->
    case (Fcks =:= nil orelse Fcks =:= []) of
        true -> Cblks;
        false ->
            Fc = al_car(Fcks),
            xa_air_opt_loop_ffi_force(
                al_cdr(Fcks),
                xa_air_opt_loop_force(Cblks, [al_nth(1, Fc)], Blocks, Bmap, al_nth(2, Fc)),
                Blocks,
                Bmap
            )
    end.

%% Materialize FFI base `ws = (op . need-fix-p)` into dispatch state `st`, adding `mwp & 7 == 0` when `need-fix-p`.
% local
xa_air_opt_loop_ffi_mat_wp(Ws, Lp, Fx, Am, St) ->
    R = xa_air_opt_loop_mat(al_car(Ws), Lp, Fx, Am, al_at(St, 2), 0),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false ->
            St1 = al_vec([al_at(St, 0), al_at(St, 1), al_cdr(R)]),
            case (not al_truthy(al_cdr(Ws))) of
                true -> al_cons(al_car(R), St1);
                false ->
                    Vb = xa_air_opt_loop_semit(St1, "lv_fw", "i64", "l.val.bits", [al_car(R)], Fx),
                    Tg = xa_air_opt_loop_semit(al_cdr(Vb), "lv_ft", "i64", "l.and", [al_car(Vb), ['imm-i', 7]], Fx),
                    St2 = xa_air_opt_loop_good("l.eq", al_car(Tg), ['imm-i', 0], al_cdr(Tg), Fx),
                    al_cons(al_car(Vb), St2)
            end
    end.

%% Emit dispatch check for one FFI guard `fc` into `(st . seen)`, or nil if an operand cannot materialize.
% local
xa_air_opt_loop_ffi_cond1(Fc, Lp, Iv, Fx, Am, Ep, St, Seen) ->
    K = al_nth(0, Fc),
    case (K =:= sb) of
        true -> case maps:is_key("sb", Seen) of
            true -> al_cons(St, Seen);
            false ->
                Sb = xa_air_opt_loop_semit(
                    St,
                    "lv_sb",
                    "i64",
                    "l.tc.load",
                    [['imm-type', "i64"], ['imm-sym', "sandbox"]],
                    Fx
                ),
                St1 = xa_air_opt_loop_good("l.ne", al_car(Sb), ['imm-i', 2], al_cdr(Sb), Fx),
                al_cons(St1, al_put(Seen, "sb", true))
        end;
        false -> case (K =:= fix) of
            true -> Mw = xa_air_opt_loop_ffi_mat_wp(al_nth(3, Fc), Lp, Fx, Am, St),
            case (Mw =:= nil orelse Mw =:= []) of
                true -> nil;
                false ->
                    Key = ("fx:" ++ al_str(al_car(Mw))),
                    case maps:is_key(Key, Seen) of
                        true -> al_cons(al_cdr(Mw), Seen);
                        false ->
                            Tg = xa_air_opt_loop_semit(al_cdr(Mw), "lv_ft", "i64", "l.and", [al_car(Mw), ['imm-i', 7]], Fx),
                            St1_1 = xa_air_opt_loop_good("l.eq", al_car(Tg), ['imm-i', 0], al_cdr(Tg), Fx),
                            al_cons(St1_1, al_put(Seen, Key, true))
                    end
            end;
            false -> case (K =:= pos) of
                true -> Mw_1 = xa_air_opt_loop_ffi_mat_wp(al_nth(3, Fc), Lp, Fx, Am, St),
                case (Mw_1 =:= nil orelse Mw_1 =:= []) of
                    true -> nil;
                    false ->
                        Op = case al_truthy(al_nth(4, Fc)) of
                            true -> "l.ge";
                            false -> "l.gt"
                        end,
                        Key_1 = (Op ++ (":" ++ al_str(al_car(Mw_1)))),
                        case maps:is_key(Key_1, Seen) of
                            true -> al_cons(al_cdr(Mw_1), Seen);
                            false -> al_cons(xa_air_opt_loop_good(Op, al_car(Mw_1), ['imm-i', 0], al_cdr(Mw_1), Fx), al_put(Seen, Key_1, true))
                        end
                end;
                false -> Mw_2 = xa_air_opt_loop_ffi_mat_wp(al_nth(3, Fc), Lp, Fx, Am, St),
                Sp = al_nth(0, al_nth(4, Fc)),
                GeP = al_nth(1, al_nth(4, Fc)),
                L = al_nth(0, Sp),
                Rs = case ((Mw_2 =:= nil orelse Mw_2 =:= []) orelse al_null(al_nth(1, L))) of
                    true ->
                        case (Mw_2 =:= nil orelse Mw_2 =:= []) of
                            true -> nil;
                            false -> al_cons(nil, al_at(al_cdr(Mw_2), 2))
                        end;
                    false -> xa_air_opt_loop_mat(al_nth(1, L), Lp, Fx, Am, al_at(al_cdr(Mw_2), 2), 0)
                end,
                Rt = case (Rs =:= nil orelse Rs =:= []) of
                    true -> nil;
                    false -> xa_air_opt_loop_mat_ts(al_nth(2, L), Lp, Fx, Am, al_cdr(Rs), nil)
                end,
                case (Rt =:= nil orelse Rt =:= []) of
                    true -> nil;
                    false ->
                        St0 = al_vec([al_at(al_cdr(Mw_2), 0), al_at(al_cdr(Mw_2), 1), al_cdr(Rt)]),
                        Sv = al_car(Rs),
                        S = al_nth(0, L),
                        Bx = (al_nth(1, Sp) =:= x),
                        St1_2 = case (Sv =:= nil orelse Sv =:= []) of
                            true -> St0;
                            false -> xa_air_opt_loop_good("l.ge", Sv, ['imm-i', 0], St0, Fx)
                        end,
                        W0 = case (Sv =:= nil orelse Sv =:= []) of
                            true ->
                                al_cons(al_at(Ep, case al_truthy(Bx) of
    true -> 0;
    false -> 2
end), St1_2);
                            false ->
                                xa_air_opt_loop_ovf(
                                    "l.mul.ovf",
                                    al_at(Ep, case al_truthy(Bx) of
                                        true -> 0;
                                        false -> 2
                                    end),
                                    Sv,
                                    St1_2,
                                    Fx
                                )
                        end,
                        W1 = case (Sv =:= nil orelse Sv =:= []) of
                            true ->
                                al_cons(al_at(Ep, case al_truthy(Bx) of
    true -> 1;
    false -> 3
end), al_cdr(W0));
                            false ->
                                xa_air_opt_loop_ovf(
                                    "l.mul.ovf",
                                    al_at(Ep, case al_truthy(Bx) of
                                        true -> 1;
                                        false -> 3
                                    end),
                                    Sv,
                                    al_cdr(W0),
                                    Fx
                                )
                        end,
                        Tt = xa_air_opt_loop_tsum(al_car(Rt), nil, al_cdr(W1), Fx),
                        Lo = xa_air_opt_loop_gend(
                            al_car(case (S < 0) of
                                true -> W1;
                                false -> W0
                            end),
                            S,
                            al_car(Tt),
                            al_nth(3, L),
                            nil,
                            al_cdr(Tt),
                            Fx
                        ),
                        Hi = xa_air_opt_loop_gend(
                            al_car(case (S < 0) of
                                true -> W0;
                                false -> W1
                            end),
                            S,
                            al_car(Tt),
                            al_nth(3, L),
                            nil,
                            al_cdr(Lo),
                            Fx
                        ),
                        Sl = xa_air_opt_loop_ovf("l.add.ovf", al_car(Mw_2), al_car(Lo), al_cdr(Hi), Fx),
                        Sh = xa_air_opt_loop_ovf("l.add.ovf", al_car(Mw_2), al_car(Hi), al_cdr(Sl), Fx),
                        Op_1 = case al_truthy(GeP) of
                            true -> "l.ge";
                            false -> "l.gt"
                        end,
                        St2 = xa_air_opt_loop_good(
                            Op_1,
                            al_car(Sh),
                            ['imm-i', 0],
                            xa_air_opt_loop_good(Op_1, al_car(Sl), ['imm-i', 0], al_cdr(Sh), Fx),
                            Fx
                        ),
                        al_cons(St2, Seen)
                end
            end
        end
    end.

%% Emit dispatch checks for all FFI guards `fcks` into `st`, returning updated state or nil.
xa_air_opt_loop_ffi_conds(Fcks, Lp, Iv, Fx, Am, Ep, St, Seen) ->
    case ((Fcks =:= nil orelse Fcks =:= []) orelse (St =:= nil orelse St =:= [])) of
        true -> St;
        false -> R = xa_air_opt_loop_ffi_cond1(al_car(Fcks), Lp, Iv, Fx, Am, Ep, St, Seen),
        case (R =:= nil orelse R =:= []) of
            true -> nil;
            false -> xa_air_opt_loop_ffi_conds(al_cdr(Fcks), Lp, Iv, Fx, Am, Ep, al_car(R), al_cdr(R))
        end
    end.

%% True when `args` forwards `ps` unchanged (`((var p0) ... (var pk))`) and (when `uses` is non-nil) every param has
%% at most one operand use.
xa_air_opt_lv_id_fwd_p(Ps, Args, Uses) ->
    case ((Ps =:= nil orelse Ps =:= []) andalso (Args =:= nil orelse Args =:= [])) of
        true -> true;
        false -> case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
            true -> nil;
            false -> case al_truthy(begin
                Pn = xa_air_v_param_name(al_car(Ps)),
                case (al_car(Args) =:= [var, Pn]) of
                    true ->
                        case (Uses =:= nil orelse Uses =:= []) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                begin
                                    C = maps:get(Pn, Uses, nil),
                                    (is_number(C) andalso (C =< 1))
                                end
                        end;
                    false -> nil
                end
            end) of
                true -> xa_air_opt_lv_id_fwd_p(al_cdr(Ps), al_cdr(Args), Uses);
                false -> nil
            end
        end
    end.

%% True when any non-entry block has parameters, 0 insts, no attrs, and a `jump` forwarding its params unchanged.
xa_air_opt_lv_any_tramp_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            Ps = xa_air_blk_params(Blk),
            Term = xa_air_blk_term(Blk),
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            case ((is_list(Ps) andalso Ps =/= []) andalso
                (xa_air_v_ninsts(xa_air_blk_insts(Blk)) =:= 0) andalso
                al_null(xa_air_blk_attrs(Blk)) andalso
                (not (Term =:= nil orelse Term =:= [])) andalso
                (al_str(xa_air_term_op(Term)) =:= "jump") andalso
                (is_list(Targs) andalso Targs =/= []) andalso
                al_null(al_cdr(Targs)) andalso
                (xa_air_v_op_tag(al_car(Targs)) =:= 'blk-ref') andalso
                al_truthy(xa_air_opt_lv_id_fwd_p(Ps, xa_air_v_op_arg2(al_car(Targs)), nil))) of
                true -> true;
                false -> xa_air_opt_lv_any_tramp_p(Blocks, al_wrap((B + 1)), Nb)
            end
    end.

%% Map of back-edge identity jump trampolines `B -> T`.
xa_air_opt_lv_id_tramps(Blocks, B, Nb, Idom, Irr, Uses, Blkidx, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blocks, B),
            Ps = xa_air_blk_params(Blk),
            Term = xa_air_blk_term(Blk),
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            Bref = case ((is_list(Ps) andalso Ps =/= []) andalso
                (not maps:is_key(B, Irr)) andalso
                (xa_air_v_ninsts(xa_air_blk_insts(Blk)) =:= 0) andalso
                al_null(xa_air_blk_attrs(Blk)) andalso
                (not (Term =:= nil orelse Term =:= [])) andalso
                (al_str(xa_air_term_op(Term)) =:= "jump") andalso
                (is_list(Targs) andalso Targs =/= []) andalso
                al_null(al_cdr(Targs)) andalso
                (xa_air_v_op_tag(al_car(Targs)) =:= 'blk-ref')) of
                true -> al_car(Targs);
                false -> nil
            end,
            Tn = case (Bref =:= nil orelse Bref =:= []) of
                true -> nil;
                false -> xa_air_v_op_arg1(Bref)
            end,
            Ti = case (Tn =:= nil orelse Tn =:= []) of
                true -> nil;
                false -> maps:get(Tn, Blkidx, nil)
            end,
            xa_air_opt_lv_id_tramps(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Idom,
                Irr,
                Uses,
                Blkidx,
                case (is_number(Ti) andalso
                    (not (Ti =:= B)) andalso
                    al_truthy(xa_air_v_dom_p(Ti, B, Idom)) andalso
                    al_truthy(xa_air_opt_lv_id_fwd_p(Ps, xa_air_v_op_arg2(Bref), Uses))) of
                    true -> al_put(M, xa_air_blk_name(Blk), Tn);
                    false -> M
                end
            )
    end.

%% Follows trampoline chains in `tm` from `nm` up to `left` steps; returns nil if a cycle or step cap is hit.
% -spec xa_air_opt_lv_tramp_tgt(any(), any(), any(), integer()) -> any().
xa_air_opt_lv_tramp_tgt(Nm, Tm, Seen, Left) ->
    Nx = maps:get(Nm, Tm, nil),
    case (Nx =:= nil orelse Nx =:= []) of
        true -> Nm;
        false -> case ((Left =< 0) orelse maps:is_key(Nx, Seen)) of
            true -> nil;
            false -> xa_air_opt_lv_tramp_tgt(Nx, Tm, al_put(Seen, Nm, true), al_wrap((Left - 1)))
        end
    end.

%% Resolves every key `ks` of `tm` to its final target, dropping any cycle or self-mapping entry.
xa_air_opt_lv_tramp_res(Ks, Tm, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            T1 = xa_air_opt_lv_tramp_tgt(al_car(Ks), Tm, al_put(#{}, al_car(Ks), true), 16),
            xa_air_opt_lv_tramp_res(
                al_cdr(Ks),
                Tm,
                case ((T1 =:= nil orelse T1 =:= []) orelse (T1 =:= al_car(Ks))) of
                    true -> Acc;
                    false -> al_put(Acc, al_car(Ks), T1)
                end
            )
    end.

%% Retargets terminators of `blocks[b..nb-1]` through trampoline map `tm`.
xa_air_opt_lv_tramp_rw(Blocks, B, Nb, Tm, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_air_opt_lv_tramp_rw(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Tm,
                al_cons(xa_air_opt_loop_retarget(al_at(Blocks, B), Tm, nil, nil), Acc)
            )
    end.

%% Collapses back-edge parameterized identity jump trampolines (merged-latch forwarders left by loop BCE).
xa_air_opt_lv_id_tramp_fn(Fn) ->
    B0 = xa_air_fn_blocks(Fn),
    N0 = case (is_tuple(B0) andalso element(1, B0) =:= al_vec) of
        true -> al_len(B0);
        false -> 0
    end,
    case ((N0 < 3) orelse
        (N0 > 600) orelse
        (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        (not al_truthy(xa_air_opt_lv_any_tramp_p(B0, 1, N0)))) of
        true -> Fn;
        false ->
            Pr0 = xa_air_opt_prune_unreachable_core(B0, xa_air_fn_blkidx(Fn)),
            F0 = case al_truthy(al_nth(2, Pr0)) of
                true -> xa_air_opt_rebuild_fn(Fn, al_car(Pr0));
                false -> Fn
            end,
            Blks = xa_air_fn_blocks(F0),
            Nb = al_len(Blks),
            Bi = xa_air_fn_blkidx(F0),
            Cfg = xa_air_pwf_cfg(Blks, 0, Nb, Bi, #{}, #{}),
            Idom = al_nth(2, xa_air_opt_blks_pri(Blks, Bi)),
            Tm0 = xa_air_opt_lv_id_tramps(Blks, 1, Nb, Idom, al_cdr(Cfg), xa_air_pwf_uses(Blks, 0, Nb, #{}), Bi, #{}),
            Tm = case (al_len(Tm0) =:= 0) of
                true -> Tm0;
                false -> xa_air_opt_lv_tramp_res(maps:keys(Tm0), Tm0, #{})
            end,
            case (al_len(Tm) =:= 0) of
                true -> Fn;
                false ->
                    F1 = xa_air_opt_rebuild_fn(F0, xa_air_opt_lv_tramp_rw(Blks, 0, Nb, Tm, nil)),
                    Pr1 = xa_air_opt_prune_unreachable_core(xa_air_fn_blocks(F1), xa_air_fn_blkidx(F1)),
                    F2 = case al_truthy(al_nth(2, Pr1)) of
                        true -> xa_air_opt_rebuild_fn(F1, al_car(Pr1));
                        false -> F1
                    end,
                    case al_truthy(xa_air_opt_loop_fn_ok_p(F2)) of
                        true -> F2;
                        false -> Fn
                    end
            end
    end.

%% Emit a `(vec f64 2)` tree `nd` inside the loop body, memoizing loads in `ms[2]`: `(op . ms)`.
% local
xa_air_opt_lv_fr_emit_tree(Nd, Off, Lmap, Smap, Vty, Ms, Fx) ->
    Tg = al_car(Nd),
    case (Tg =:= sc) of
        true -> al_cons(maps:get(al_str(al_nth(1, Nd)), Smap, nil), Ms);
        false -> case (Tg =:= ld) of
            true -> K = al_str(al_cons(al_nth(1, Nd), al_nth(2, Nd))),
            case maps:is_key(K, al_at(Ms, 2)) of
                true -> al_cons(maps:get(K, al_at(Ms, 2), nil), Ms);
                false ->
                    Ent = maps:get(K, Lmap, nil),
                    Bo = case al_null(al_cdr(Ent)) of
                        true -> al_cons(Off, Ms);
                        false -> xa_air_opt_loop_emit(Ms, "lv_lo", "i64", "l.add", [Off, al_cdr(Ent)], Fx)
                    end,
                    Ld = xa_air_opt_loop_emit(
                        al_cdr(Bo),
                        "lv_vl",
                        Vty,
                        "v.load",
                        [['imm-type', Vty], al_car(Ent), al_car(Bo)],
                        Fx
                    ),
                    al_cons(al_car(Ld), al_vec([al_at(al_cdr(Ld), 0), al_at(al_cdr(Ld), 1), al_put(al_at(al_cdr(Ld), 2), K, al_car(Ld))]))
            end;
            false -> xa_air_opt_lv_fr_emit_op(Nd, Off, Lmap, Smap, Vty, Ms, Fx)
        end
    end.

%% Arithmetic node emitter for `xa-air-opt-lv-fr-emit-tree` (mutual helper, zero non-tail self-recursion).
% local
xa_air_opt_lv_fr_emit_op(Nd, Off, Lmap, Smap, Vty, Ms, Fx) ->
    Tg = al_car(Nd),
    case (Tg =:= un) of
        true -> Rx = xa_air_opt_lv_fr_emit_tree(al_nth(2, Nd), Off, Lmap, Smap, Vty, Ms, Fx),
        xa_air_opt_loop_emit(al_cdr(Rx), "lv_vo", Vty, al_nth(1, Nd), [al_car(Rx)], Fx);
        false -> case (Tg =:= bin) of
            true -> Rx_1 = xa_air_opt_lv_fr_emit_tree(al_nth(2, Nd), Off, Lmap, Smap, Vty, Ms, Fx),
            Ry = xa_air_opt_lv_fr_emit_tree(al_nth(3, Nd), Off, Lmap, Smap, Vty, al_cdr(Rx_1), Fx),
            xa_air_opt_loop_emit(al_cdr(Ry), "lv_vo", Vty, al_nth(1, Nd), [al_car(Rx_1), al_car(Ry)], Fx);
            false -> Rx_2 = xa_air_opt_lv_fr_emit_tree(al_nth(1, Nd), Off, Lmap, Smap, Vty, Ms, Fx),
            Ry_1 = xa_air_opt_lv_fr_emit_tree(al_nth(2, Nd), Off, Lmap, Smap, Vty, al_cdr(Rx_2), Fx),
            Rz = xa_air_opt_lv_fr_emit_tree(al_nth(3, Nd), Off, Lmap, Smap, Vty, al_cdr(Ry_1), Fx),
            xa_air_opt_loop_emit(
                al_cdr(Rz),
                "lv_vf",
                Vty,
                "v.fma",
                [al_car(Rx_2), al_car(Ry_1), al_car(Rz)],
                Fx
            )
        end
    end.

%% Preheader init & bit-equality guards for Mode A pairs `prs`: `(list conds vinits ms)`.
% local
xa_air_opt_lv_fr_a_inits(Prs, Dps, Vty, Conds, Vinits, Ms, Fx) ->
    case (Prs =:= nil orelse Prs =:= []) of
        true -> [Conds, lists:reverse(Vinits), Ms];
        false ->
            A0 = al_nth(al_nth(0, al_car(Prs)), Dps),
            A1 = al_nth(al_nth(1, al_car(Prs)), Dps),
            B0 = xa_air_opt_loop_emit(Ms, "lv_b0", "i64", "l.bitcast", [['imm-type', "i64"], A0], Fx),
            B1 = xa_air_opt_loop_emit(al_cdr(B0), "lv_b1", "i64", "l.bitcast", [['imm-type', "i64"], A1], Fx),
            Eq = xa_air_opt_loop_emit(al_cdr(B1), "lv_eq", "b1", "l.eq", [al_car(B0), al_car(B1)], Fx),
            Vi = xa_air_opt_loop_emit(al_cdr(Eq), "lv_vi", Vty, "v.broadcast", [['imm-type', Vty], A0], Fx),
            xa_air_opt_lv_fr_a_inits(
                al_cdr(Prs),
                Dps,
                Vty,
                al_cons(al_car(Eq), Conds),
                al_cons(al_car(Vi), Vinits),
                al_cdr(Vi),
                Fx
            )
    end.

%% Emit Mode A body updates for pairs `prs` over vector acc vars `evars`: `(rev-new-vas . ms)`.
% local
xa_air_opt_lv_fr_a_steps(Prs, Evars, Off, Lmap, Smap, Vty, Ms, Fx, Acc) ->
    case (Prs =:= nil orelse Prs =:= []) of
        true -> al_cons(lists:reverse(Acc), Ms);
        false ->
            U = al_nth(2, al_car(Prs)),
            Va = al_car(Evars),
            R = case (al_car(U) =:= ufma) of
                true ->
                    Rx = xa_air_opt_lv_fr_emit_tree(al_nth(1, U), Off, Lmap, Smap, Vty, Ms, Fx),
                    Ry = xa_air_opt_lv_fr_emit_tree(al_nth(2, U), Off, Lmap, Smap, Vty, al_cdr(Rx), Fx),
                    xa_air_opt_loop_emit(al_cdr(Ry), "lv_va", Vty, "v.fma", [al_car(Rx), al_car(Ry), Va], Fx);
                false ->
                    Rt = xa_air_opt_lv_fr_emit_tree(al_nth(3, U), Off, Lmap, Smap, Vty, Ms, Fx),
                    As = case al_truthy(al_nth(2, U)) of
                        true -> [Va, al_car(Rt)];
                        false -> [al_car(Rt), Va]
                    end,
                    xa_air_opt_loop_emit(al_cdr(Rt), "lv_va", Vty, al_nth(1, U), As, Fx)
            end,
            xa_air_opt_lv_fr_a_steps(
                al_cdr(Prs),
                al_cdr(Evars),
                Off,
                Lmap,
                Smap,
                Vty,
                al_cdr(R),
                Fx,
                al_cons(al_car(R), Acc)
            )
    end.

%% Emit Mode B body updates (exact lane 0 then lane 1 fold) for `bspecs`: `(hvars' . ms)`.
% local
xa_air_opt_lv_fr_b_steps(Bspecs, Hvars, Off, Lmap, Smap, Vty, Ms, Fx) ->
    case (Bspecs =:= nil orelse Bspecs =:= []) of
        true -> al_cons(Hvars, Ms);
        false ->
            Sp = al_car(Bspecs),
            K = al_nth(0, Sp),
            Sop = al_nth(1, Sp),
            Af = al_nth(2, Sp),
            Ak = al_nth(K, Hvars),
            Rt = xa_air_opt_lv_fr_emit_tree(al_nth(3, Sp), Off, Lmap, Smap, Vty, Ms, Fx),
            E0 = xa_air_opt_loop_emit(
                al_cdr(Rt),
                "lv_e0",
                "f64",
                "v.extract",
                [['imm-type', "f64"], al_car(Rt), ['imm-i', 0]],
                Fx
            ),
            E1 = xa_air_opt_loop_emit(
                al_cdr(E0),
                "lv_e1",
                "f64",
                "v.extract",
                [['imm-type', "f64"], al_car(Rt), ['imm-i', 1]],
                Fx
            ),
            A1 = xa_air_opt_loop_emit(
                al_cdr(E1),
                "lv_a1",
                "f64",
                Sop,
                case al_truthy(Af) of
                    true -> [Ak, al_car(E0)];
                    false -> [al_car(E0), Ak]
                end,
                Fx
            ),
            A2 = xa_air_opt_loop_emit(
                al_cdr(A1),
                "lv_a2",
                "f64",
                Sop,
                case al_truthy(Af) of
                    true -> [al_car(A1), al_car(E1)];
                    false -> [al_car(E1), al_car(A1)]
                end,
                Fx
            ),
            xa_air_opt_lv_fr_b_steps(
                al_cdr(Bspecs),
                xa_air_opt_lv_set_nth(Hvars, K, al_car(A2), 0, nil),
                Off,
                Lmap,
                Smap,
                Vty,
                al_cdr(A2),
                Fx
            )
    end.

%% Set every cache index in `cidxs` of `hvs` to `nl`.
% local
xa_air_opt_lv_fr_zero_caches(Cidxs, Hvs, Nl) ->
    case (Cidxs =:= nil orelse Cidxs =:= []) of
        true -> Hvs;
        false ->
            xa_air_opt_lv_fr_zero_caches(
                al_cdr(Cidxs),
                xa_air_opt_lv_set_nth(Hvs, al_car(Cidxs), Nl, 0, nil),
                Nl
            )
    end.

%% Extract lanes 0 and 1 of each Mode A exit vector acc `evars` into `hvs`: `(hvs' . ms)`.
% local
xa_air_opt_lv_fr_a_ex(Prs, Evars, Hvs, Ms, Fx) ->
    case (Prs =:= nil orelse Prs =:= []) of
        true -> al_cons(Hvs, Ms);
        false ->
            P = al_car(Prs),
            E0 = xa_air_opt_loop_emit(
                Ms,
                "lv_x0",
                "f64",
                "v.extract",
                [['imm-type', "f64"], al_car(Evars), ['imm-i', 0]],
                Fx
            ),
            E1 = xa_air_opt_loop_emit(
                al_cdr(E0),
                "lv_x1",
                "f64",
                "v.extract",
                [['imm-type', "f64"], al_car(Evars), ['imm-i', 1]],
                Fx
            ),
            H1 = xa_air_opt_lv_set_nth(
                xa_air_opt_lv_set_nth(Hvs, al_nth(0, P), al_car(E0), 0, nil),
                al_nth(1, P),
                al_car(E1),
                0,
                nil
            ),
            xa_air_opt_lv_fr_a_ex(al_cdr(Prs), al_cdr(Evars), H1, al_cdr(E1), Fx)
    end.

%% Allocate fresh `(name (vec f64 2))` header params for Mode A pairs: `(eps . taken)`.
% local
xa_air_opt_lv_fr_eps(Prs, Vty, Fx, Taken, Acc) ->
    case (Prs =:= nil orelse Prs =:= []) of
        true -> al_cons(lists:reverse(Acc), Taken);
        false ->
            Nm = xa_air_opt_licm_fresh("lv_va", "_", 0, al_at(Fx, 2), Taken),
            xa_air_opt_lv_fr_eps(al_cdr(Prs), Vty, Fx, al_put(Taken, Nm, true), al_cons([Nm, Vty], Acc))
    end.

%% Emit Mode A or Mode B `(vec f64 2)` reduction loop with D1 trip-count fast filter and optional 2x body unroll (4 elems/iter).
% local
% -spec xa_air_opt_lv_fr_emit(any(), any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_fr_emit(Fn, Fx, Lp, Iv, Mode, Specs, Cidxs, Lds, Scs, Nacc) ->
    Vty = [vec, "f64", 2],
    Unit = case al_truthy(al_at(Iv, 2)) of
        true -> 8;
        false -> 1
    end,
    Dk = xa_air_opt_loop_disp(Lp, Fx, #{}),
    U2 = ((xa_list_len(Lds) =< 4) andalso (Nacc =< 2)),
    Ve = case al_truthy(U2) of
        true -> 4;
        false -> 2
    end,
    MinE = case (Mode =:= b) of
        true -> 32;
        false -> 16
    end,
    Am = al_at(Dk, 2),
    B0 = xa_air_opt_loop_b0(Iv, Dk, xa_air_opt_loop_ms(al_at(Dk, 3)), Fx),
    Ml = xa_air_opt_loop_mat(al_at(Iv, 4), Lp, Fx, Am, al_cdr(B0), 0),
    Vl = case (Ml =:= nil orelse Ml =:= []) of
        true -> nil;
        false ->
            xa_air_opt_loop_emit2(
                al_cdr(Ml),
                "lv_vl",
                "i64",
                "lv_vo",
                "b1",
                "l.sub.ovf",
                [al_car(Ml), ['imm-i', al_wrap((Ve * Unit))]],
                Fx
            )
    end,
    Ml2 = case (Vl =:= nil orelse Vl =:= []) of
        true -> nil;
        false ->
            xa_air_opt_loop_emit2(
                al_nth(2, Vl),
                "lv_ml",
                "i64",
                "lv_mo",
                "b1",
                "l.sub.ovf",
                [al_car(Ml), ['imm-i', al_wrap((MinE * Unit))]],
                Fx
            )
    end,
    Nf1 = case (Ml2 =:= nil orelse Ml2 =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_u_noflags([al_nth(1, Vl), al_nth(1, Ml2)], al_nth(2, Ml2), Fx, nil)
    end,
    C1 = case (Nf1 =:= nil orelse Nf1 =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_emit(al_cdr(Nf1), "lv_ge", "b1", "l.le", [al_car(B0), al_nth(0, Ml2)], Fx)
    end,
    A1 = case (C1 =:= nil orelse C1 =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_all(al_cons(al_car(C1), al_car(Nf1)), al_cdr(C1), Fx)
    end,
    Hl = case (A1 =:= nil orelse A1 =:= []) of
        true -> nil;
        false ->
            xa_air_opt_loop_emit(
                xa_air_opt_loop_ms(al_at(al_cdr(A1), 1)),
                "lv_hl",
                "i64",
                "l.add",
                [al_nth(0, Vl), ['imm-i', al_wrap((al_wrap((Ve - 1)) * Unit))]],
                Fx
            )
    end,
    Cl = case (Hl =:= nil orelse Hl =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_fr_chk_lds(Lds, al_car(B0), al_car(Hl), Iv, Lp, Fx, Am, nil, #{}, al_cdr(Hl))
    end,
    Sb = case (Cl =:= nil orelse Cl =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_fr_bcast(Scs, Vty, Lp, Fx, Am, #{}, al_nth(2, Cl))
    end,
    case (Sb =:= nil orelse Sb =:= []) of
        true -> nil;
        false ->
            Dps = xa_air_opt_loop_param_vars(al_at(Dk, 1), nil),
            Ai = case (Mode =:= a) of
                true -> xa_air_opt_lv_fr_a_inits(Specs, Dps, Vty, al_nth(0, Cl), nil, al_cdr(Sb), Fx);
                false -> [al_nth(0, Cl), nil, al_cdr(Sb)]
            end,
            All = xa_air_opt_loop_all(al_nth(0, Ai), al_nth(2, Ai), Fx),
            Tk0 = al_at(al_cdr(All), 1),
            NeedEx = ((Mode =:= a) orelse (is_list(Cidxs) andalso Cidxs =/= [])),
            D2Nm = xa_air_opt_loop_fresh_blk(al_at(Lp, 5), "_lve", 0, al_at(Fx, 1), Tk0),
            VbNm = xa_air_opt_loop_fresh_blk(al_at(Lp, 5), "_vb", 0, al_at(Fx, 1), al_put(Tk0, D2Nm, true)),
            VeNm = case al_truthy(NeedEx) of
                true ->
                    xa_air_opt_loop_fresh_blk(
                        al_at(Lp, 5),
                        "_ve",
                        0,
                        al_at(Fx, 1),
                        al_put(al_put(Tk0, D2Nm, true), VbNm, true)
                    );
                false -> nil
            end,
            Tk1 = case al_truthy(NeedEx) of
                true -> al_put(al_put(al_put(Tk0, D2Nm, true), VbNm, true), VeNm, true);
                false -> al_put(al_put(Tk0, D2Nm, true), VbNm, true)
            end,
            Epr = case (Mode =:= a) of
                true -> xa_air_opt_lv_fr_eps(Specs, Vty, Fx, Tk1, nil);
                false -> al_cons(nil, Tk1)
            end,
            Vh = xa_air_opt_lv_mk_vhdr(Lp, Iv, Fx, al_nth(0, Vl), al_car(Epr), VbNm, VeNm, al_cdr(Epr)),
            Off = xa_air_opt_lv_byte_off(al_nth(4, Vh), Iv, 8, 11, xa_air_opt_loop_ms(al_nth(5, Vh)), Fx),
            St1 = case (Mode =:= a) of
                true ->
                    xa_air_opt_lv_fr_a_steps(
                        Specs,
                        al_nth(3, Vh),
                        al_car(Off),
                        al_nth(1, Cl),
                        al_car(Sb),
                        Vty,
                        al_cdr(Off),
                        Fx,
                        nil
                    );
                false ->
                    xa_air_opt_lv_fr_b_steps(
                        Specs,
                        al_nth(2, Vh),
                        al_car(Off),
                        al_nth(1, Cl),
                        al_car(Sb),
                        Vty,
                        al_cdr(Off),
                        Fx
                    )
            end,
            St = case (not al_truthy(U2)) of
                true -> St1;
                false ->
                    M1 = al_vec([al_at(al_cdr(St1), 0), al_at(al_cdr(St1), 1), #{}]),
                    O2 = xa_air_opt_loop_emit(M1, "lv_o2", "i64", "l.add", [al_car(Off), ['imm-i', 16]], Fx),
                    case (Mode =:= a) of
                        true ->
                            xa_air_opt_lv_fr_a_steps(
                                Specs,
                                al_car(St1),
                                al_car(O2),
                                al_nth(1, Cl),
                                al_car(Sb),
                                Vty,
                                al_cdr(O2),
                                Fx,
                                nil
                            );
                        false ->
                            xa_air_opt_lv_fr_b_steps(
                                Specs,
                                al_car(St1),
                                al_car(O2),
                                al_nth(1, Cl),
                                al_car(Sb),
                                Vty,
                                al_cdr(O2),
                                Fx
                            )
                    end
            end,
            In = xa_air_opt_lv_step_iv(
                al_nth(4, Vh),
                Iv,
                case (Mode =:= a) of
                    true -> case al_truthy(U2) of
                        true -> 2;
                        false -> 1
                    end;
                    false -> case al_truthy(U2) of
                        true -> 4;
                        false -> 2
                    end
                end,
                al_cdr(St),
                Fx
            ),
            Jargs = case (Mode =:= a) of
                true -> (xa_air_opt_lv_set_nth(al_nth(2, Vh), al_at(Iv, 0), al_car(In), 0, nil) ++ al_car(St));
                false -> xa_air_opt_lv_set_nth(al_car(St), al_at(Iv, 0), al_car(In), 0, nil)
            end,
            Vbody = xa_air_mk_blk(
                -1,
                VbNm,
                nil,
                xa_air_list_to_vec(lists:reverse(al_at(al_cdr(In), 0))),
                xa_air_opt_loop_jump(['blk-ref', al_nth(1, Vh), Jargs]),
                nil
            ),
            Vexit = case (not al_truthy(NeedEx)) of
                true -> nil;
                false -> xa_air_opt_lv_fr_mk_exit(VeNm, Lp, Mode, Specs, Cidxs, Vty, Fx, al_at(al_cdr(In), 1))
            end,
            Href = ['blk-ref', al_at(Lp, 5), Dps],
            Dblk = xa_air_opt_loop_disp_blk(
                Dk,
                al_cdr(A1),
                xa_air_mk_term("br", [al_car(A1), ['blk-ref', D2Nm, nil], Href], nil, nil)
            ),
            D2blk = xa_air_mk_blk(
                -1,
                D2Nm,
                nil,
                xa_air_list_to_vec(lists:reverse(al_at(al_cdr(All), 0))),
                xa_air_mk_term(
                    "br",
                    [al_car(All), ['blk-ref', al_nth(1, Vh), (Dps ++ al_nth(1, Ai))], Href],
                    nil,
                    nil
                ),
                nil
            ),
            Nblks = case al_truthy(NeedEx) of
                true -> [Dblk, D2blk, al_nth(0, Vh), Vbody, Vexit];
                false -> [Dblk, D2blk, al_nth(0, Vh), Vbody]
            end,
            al_cons(xa_air_opt_loop_assemble(Fn, Fx, Lp, #{}, Nblks, al_at(Dk, 0)), al_nth(1, Vh))
    end.

%% Build exit block `ve-nm` for Mode A (extract paired lanes) and/or lazy-rebox caches (reset `cidxs` to `nil`).
% local
xa_air_opt_lv_fr_mk_exit(VeNm, Lp, Mode, Specs, Cidxs, Vty, Fx, Taken) ->
    Hps = xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))),
    Rn = xa_air_opt_loop_name_vals(Hps, Fx, #{}, Taken),
    Eps0 = xa_air_opt_loop_ren_params(Hps, al_car(Rn), nil),
    Hvs0 = xa_air_opt_loop_param_vars(Eps0, nil),
    Epr = case (Mode =:= a) of
        true -> xa_air_opt_lv_fr_eps(Specs, Vty, Fx, al_cdr(Rn), nil);
        false -> al_cons(nil, al_cdr(Rn))
    end,
    Ms0 = xa_air_opt_loop_ms(al_cdr(Epr)),
    Ex1 = case (Mode =:= a) of
        true -> xa_air_opt_lv_fr_a_ex(Specs, xa_air_opt_loop_param_vars(al_car(Epr), nil), Hvs0, Ms0, Fx);
        false -> al_cons(Hvs0, Ms0)
    end,
    Nl = case (is_list(Cidxs) andalso Cidxs =/= []) of
        true -> xa_air_opt_loop_emit(al_cdr(Ex1), "lv_nl", "val", "h.const", [['imm-nil']], Fx);
        false -> al_cons(nil, al_cdr(Ex1))
    end,
    Hvs2 = case (is_list(Cidxs) andalso Cidxs =/= []) of
        true -> xa_air_opt_lv_fr_zero_caches(Cidxs, al_car(Ex1), al_car(Nl));
        false -> al_car(Ex1)
    end,
    xa_air_mk_blk(
        -1,
        VeNm,
        (Eps0 ++ al_car(Epr)),
        xa_air_list_to_vec(lists:reverse(al_at(al_cdr(Nl), 0))),
        xa_air_opt_loop_jump(['blk-ref', al_at(Lp, 5), Hvs2]),
        nil
    ).

%% Collect all expression trees from Mode A pairs or Mode B specs for `xa-air-opt-lv-fr-scan`.
% local
xa_air_opt_lv_fr_trees(Mode, Specs, Acc) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> Acc;
        false -> case (Mode =:= a) of
            true -> U = al_nth(2, al_car(Specs)),
            xa_air_opt_lv_fr_trees(
                Mode,
                al_cdr(Specs),
                case (al_car(U) =:= ufma) of
                    true -> [al_nth(1, U) | al_cons(al_nth(2, U), Acc)];
                    false -> al_cons(al_nth(3, U), Acc)
                end
            );
            false -> xa_air_opt_lv_fr_trees(Mode, al_cdr(Specs), al_cons(al_nth(3, al_car(Specs)), Acc))
        end
    end.

%% Count loads in `lds` carrying non-empty invariant offset addends (`invs`).
% local
% -spec xa_air_opt_lv_fr_noffs(any(), integer()) -> any().
xa_air_opt_lv_fr_noffs(Lds, N) ->
    case (Lds =:= nil orelse Lds =:= []) of
        true -> N;
        false ->
            xa_air_opt_lv_fr_noffs(
                al_cdr(Lds),
                case al_pairp(al_cdr(al_car(Lds))) of
                    true -> al_wrap((N + 1));
                    false -> N
                end
            )
    end.

%% Try bit-exact `(vec f64 2)` reduction vectorization (Mode A: 2x-unrolled paired accs; Mode B: `2..4` acc term SIMD).
xa_air_opt_lv_try_f64_red(Fn, Fx, Lp, Iv) ->
    Blocks = al_at(Fx, 0),
    Bids = al_at(Lp, 2),
    Unit = case al_truthy(al_at(Iv, 2)) of
        true -> 8;
        false -> 1
    end,
    Mode = case (al_at(Iv, 5) =:= al_wrap((2 * Unit))) of
        true -> a;
        false -> case (al_at(Iv, 5) =:= Unit) of
            true -> b;
            false -> nil
        end
    end,
    Tbid = maps:get(al_nth(1, al_at(Iv, 6)), al_at(Fx, 1), nil),
    Tblk = case ((not (Mode =:= nil orelse Mode =:= [])) andalso
        (xa_list_len(Bids) =:= 2) andalso
        is_number(Tbid)) of
        true -> al_at(Blocks, Tbid);
        false -> nil
    end,
    Mc = case ((not (Tblk =:= nil orelse Tblk =:= [])) andalso al_truthy(xa_air_opt_lv_pure_blk_p(Tblk))) of
        true -> xa_air_opt_lv_mem_counts(xa_air_blk_insts(Tblk), 0, al_len(xa_air_blk_insts(Tblk)), 0, 0);
        false -> nil
    end,
    case (not ((is_list(Mc) andalso Mc =/= []) andalso (al_car(Mc) >= 1) andalso (al_cdr(Mc) =:= 0))) of
        true -> nil;
        false ->
            Hps = xa_air_blk_params(al_at(Blocks, al_at(Lp, 0))),
            Cmap = xa_air_opt_lv_mv_cache_map(Lp, Iv, Fx),
            Pr = xa_air_opt_lv_fr_params(Hps, 0, Iv, Lp, Cmap, Fx, nil, nil),
            Accs = case (Pr =:= nil orelse Pr =:= []) of
                true -> nil;
                false -> al_car(Pr)
            end,
            Nacc = xa_list_len(Accs),
            case ((Pr =:= nil orelse Pr =:= []) orelse (Nacc < 2) orelse (Nacc > 4)) of
                true -> nil;
                false -> case (Mode =:= a) of
                    true -> Sp = case ((Nacc =:= 2) orelse (Nacc =:= 4)) of
                        true -> xa_air_opt_lv_fr_split_a(Accs, Hps, Lp, Iv, Fx, nil, nil);
                        false -> nil
                    end,
                    Prs = case ((is_list(Sp) andalso Sp =/= []) andalso (xa_list_len(al_car(Sp)) =:= xa_list_len(al_cdr(Sp)))) of
                        true -> xa_air_opt_lv_fr_pair_a(al_car(Sp), al_cdr(Sp), #{}, nil);
                        false -> nil
                    end,
                    Sc = case (is_list(Prs) andalso Prs =/= []) of
                        true -> xa_air_opt_lv_fr_scan(xa_air_opt_lv_fr_trees(a, Prs, nil), nil, nil, nil, 0);
                        false -> nil
                    end,
                    case ((is_list(Sc) andalso Sc =/= []) andalso
                        (xa_list_len(al_nth(0, Sc)) >= 1) andalso
                        (xa_list_len(al_nth(0, Sc)) =< 5) andalso
                        (xa_list_len(al_nth(1, Sc)) =< 6)) of
                        true -> xa_air_opt_lv_fr_emit(Fn, Fx, Lp, Iv, a, Prs, al_cdr(Pr), al_nth(0, Sc), al_nth(1, Sc), Nacc);
                        false -> nil
                    end;
                    false -> Bs = xa_air_opt_lv_fr_match_b(Accs, Hps, Lp, Iv, Fx, nil),
                    Sc_1 = case (is_list(Bs) andalso Bs =/= []) of
                        true -> xa_air_opt_lv_fr_scan(xa_air_opt_lv_fr_trees(b, Bs, nil), nil, nil, nil, 0);
                        false -> nil
                    end,
                    Nlds = case (is_list(Sc_1) andalso Sc_1 =/= []) of
                        true -> xa_list_len(al_nth(0, Sc_1));
                        false -> 0
                    end,
                    Noffs = case (is_list(Sc_1) andalso Sc_1 =/= []) of
                        true -> xa_air_opt_lv_fr_noffs(al_nth(0, Sc_1), 0);
                        false -> 0
                    end,
                    case ((is_list(Sc_1) andalso Sc_1 =/= []) andalso
                        (al_wrap((Nlds + al_nth(3, Sc_1))) > al_wrap((Noffs + Nacc))) andalso
                        (Nlds >= 1) andalso
                        (Nlds =< 5) andalso
                        (xa_list_len(al_nth(1, Sc_1)) =< 4)) of
                        true -> xa_air_opt_lv_fr_emit(Fn, Fx, Lp, Iv, b, Bs, al_cdr(Pr), al_nth(0, Sc_1), al_nth(1, Sc_1), Nacc);
                        false -> nil
                    end
                end
            end
    end.

%% True when a cache `l.select` with condition `cond-op` and new/nil on true arm iff `arm-t` matches `ula` of `unm`.
xa_air_opt_lv_cache_sel_match_p(CondOp, ArmT, FvOrNil, Unm, Ula, Fx) ->
    Uop = xa_air_opt_loop_def_op(Ula, Fx),
    Uas = xa_air_opt_loop_def_args(Ula, Fx),
    Uv = [var, Unm],
    case ((Uop =:= "l.select") andalso (xa_list_len(Uas) =:= 3) andalso (al_nth(0, Uas) =:= CondOp)) of
        true -> case al_truthy(ArmT) of
            true ->
                ((al_nth(2, Uas) =:= Uv) andalso
                    ((FvOrNil =:= nil orelse FvOrNil =:= []) orelse (al_nth(1, Uas) =:= FvOrNil)));
            false ->
                ((al_nth(1, Uas) =:= Uv) andalso
                    ((FvOrNil =:= nil orelse FvOrNil =:= []) orelse (al_nth(2, Uas) =:= FvOrNil)))
        end;
        false -> case (((Uop =:= "l.fmin") orelse (Uop =:= "l.fmax")) andalso
            (xa_list_len(Uas) =:= 2) andalso
            (al_nth(1, Uas) =:= Uv) andalso
            ((FvOrNil =:= nil orelse FvOrNil =:= []) orelse (al_nth(0, Uas) =:= FvOrNil)) andalso
            (xa_air_opt_loop_def_op(CondOp, Fx) =:= "l.fcmp")) of
            true -> Fa = xa_air_opt_loop_def_args(CondOp, Fx),
            Cc = case ((xa_list_len(Fa) =:= 3) andalso
                al_pairp(al_nth(0, Fa)) andalso
                (al_car(al_nth(0, Fa)) =:= 'imm-sym')) of
                true -> al_str(al_nth(1, al_nth(0, Fa)));
                false -> nil
            end,
            Vop = case (Uop =:= "l.fmin") of
                true -> "v.min";
                false -> "v.max"
            end,
            (((Cc =:= "olt") orelse (Cc =:= "ogt")) andalso
                (xa_air_opt_lv_mm_dir(Cc, al_nth(1, Fa), al_nth(2, Fa), al_nth(0, Uas), Uv, ArmT) =:= [Vop]));
            false -> nil
        end
    end.

%% True when `la` resets cache `cnm` (3 total uses) to `nil` on the exact min/max update condition of `uidx`.
% -spec xa_air_opt_lv_fmm_cache_la_ok_p(any(), any(), integer(), any(), any()) -> any().
xa_air_opt_lv_fmm_cache_la_ok_p(La, Cnm, Uidx, Lp, Fx) ->
    Blocks = al_at(Fx, 0),
    Hps = xa_air_blk_params(al_at(Blocks, al_at(Lp, 0))),
    As = case (xa_air_opt_loop_def_op(La, Fx) =:= "l.select") of
        true -> xa_air_opt_loop_def_args(La, Fx);
        false -> nil
    end,
    Cv = [var, Cnm],
    NlT = ((xa_list_len(As) =:= 3) andalso
        (al_nth(2, As) =:= Cv) andalso
        (xa_air_opt_loop_def_op(al_nth(1, As), Fx) =:= "h.const") andalso
        (xa_air_opt_loop_def_args(al_nth(1, As), Fx) =:= [['imm-nil']])),
    NlF = ((xa_list_len(As) =:= 3) andalso
        (al_nth(1, As) =:= Cv) andalso
        (xa_air_opt_loop_def_op(al_nth(2, As), Fx) =:= "h.const") andalso
        (xa_air_opt_loop_def_args(al_nth(2, As), Fx) =:= [['imm-nil']])),
    case (al_truthy(NlT) orelse al_truthy(NlF)) of
        true ->
            case (xa_air_opt_lv_var_uses(Blocks, 0, al_len(Blocks), Cv, 0) =:= 3) of
                true ->
                    xa_air_opt_lv_cache_sel_match_p(
                        al_nth(0, As),
                        NlT,
                        nil,
                        al_nth(0, al_nth(Uidx, Hps)),
                        al_nth(Uidx, al_at(Lp, 6)),
                        Fx
                    );
                false -> nil
            end;
        false -> nil
    end.

%% True when every `(cidx . uidx)` pair in `cidxs` targets a matched accumulator `uidx` in `items`.
xa_air_opt_lv_fmm_cidxs_ok_p(Cidxs, Items) ->
    case (Cidxs =:= nil orelse Cidxs =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xa_air_opt_lv_fmm_has_uidx_p(al_cdr(al_car(Cidxs)), Items)) of
                true ->
                    xa_air_opt_lv_fmm_cidxs_ok_p(al_cdr(Cidxs), Items);
                false -> nil
            end
    end.

%% True when accumulator index `uidx` appears in Family 5 `items`.
% local
% -spec xa_air_opt_lv_fmm_has_uidx_p(integer(), any()) -> any().
xa_air_opt_lv_fmm_has_uidx_p(Uidx, Items) ->
    case (is_list(Items) andalso Items =/= []) of
        true ->
            case (al_nth(2, al_car(Items)) =:= Uidx) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_opt_lv_fmm_has_uidx_p(Uidx, al_cdr(Items))
            end;
        false -> nil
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

