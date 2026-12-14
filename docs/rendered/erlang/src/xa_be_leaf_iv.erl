% [Alien pure view (erlang) | 257 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_leaf_iv_p63/0, xa_be_leaf_iv_p64/0, xa_be_leaf_iv_smin/0, xa_be_leaf_iv_smax/0, xa_be_leaf_iv_umax/0, xa_be_leaf_iv_min/2, xa_be_leaf_iv_max/2, xa_be_leaf_iv_pow2/1, xa_be_leaf_iv_pow2_acc/2, xa_be_leaf_iv_fdiv/2, xa_be_leaf_iv_ceil8/1, xa_be_leaf_iv_floor8/1, xa_be_leaf_iv_bcm/2, xa_be_leaf_iv_bcm_loop/2, xa_be_leaf_iv_puts/2, xa_be_leaf_iv_lo/1, xa_be_leaf_iv_hi/1, xa_be_leaf_iv_ulo/1, xa_be_leaf_iv_uhi/1, xa_be_leaf_iv_z/1, xa_be_leaf_iv_top/0, xa_be_leaf_iv_top_p/1, xa_be_leaf_iv_bridge/5, xa_be_leaf_iv_norm/5, xa_be_leaf_iv_sv/4, xa_be_leaf_iv_su/5, xa_be_leaf_iv_join/2, xa_be_leaf_iv_meet/2, xa_be_leaf_iv_leq/2, xa_be_leaf_iv_eqv/2, xa_be_leaf_iv_word/1, xa_be_leaf_iv_const/1, xa_be_leaf_iv_fix_p/1, xa_be_leaf_iv_seed/1, xa_be_leaf_iv_shcnt/1, xa_be_leaf_iv_immw/1, xa_be_leaf_iv_width/1, xa_be_leaf_iv_addsub/3, xa_be_leaf_iv_singw/1, xa_be_leaf_iv_mul/4, xa_be_leaf_iv_uand/2, xa_be_leaf_iv_uand_acc/4, xa_be_leaf_iv_and/4, xa_be_leaf_iv_orxor/3, xa_be_leaf_iv_shift/3, xa_be_leaf_iv_shift2/4, xa_be_leaf_iv_shift_rng/4, xa_be_leaf_iv_ovf_range/3, xa_be_leaf_iv_ovf_fits_p/3, xa_be_leaf_iv_ovf_val/3, xa_be_leaf_iv_xfer/6, xa_be_leaf_iv_cs/4, xa_be_leaf_iv_rf_lt/4, xa_be_leaf_iv_rf_ne1/2, xa_be_leaf_iv_refine/4, xa_be_leaf_iv_rf_swap/1, xa_be_leaf_iv_cmp_eval/3, xa_be_leaf_iv_cmp_op_p/1, xa_be_leaf_iv_term_refs/1, xa_be_leaf_iv_brefs/3, xa_be_leaf_iv_cfg/1, xa_be_leaf_iv_cfg_names/4, xa_be_leaf_iv_cfg_ptys/2, xa_be_leaf_iv_cfg_blks/5, xa_be_leaf_iv_cfg_pblks/3, xa_be_leaf_iv_cfg_bp_tys/4, xa_be_leaf_iv_cfg_insts/6, xa_be_leaf_iv_cfg_dsts/5, xa_be_leaf_iv_cfg_edges/5, xa_be_leaf_iv_cfg_uses/4, xa_be_leaf_iv_uses_insts/5, xa_be_leaf_iv_uses_ops/3, xa_be_leaf_iv_cfg_xuses/4, xa_be_leaf_iv_uses_add/3, xa_be_leaf_iv_xuses_op/3, xa_be_leaf_iv_sar3_src/3, xa_be_leaf_iv_pidx/3, xa_be_leaf_iv_xuses_cmp_op/4, xa_be_leaf_iv_xuses_cmp/4, xa_be_leaf_iv_xuses_sel/4, xa_be_leaf_iv_xuses_mid/4, xa_be_leaf_iv_xuses_sr/4, xa_be_leaf_iv_xuses_insts/6, xa_be_leaf_iv_succs/2, xa_be_leaf_iv_preds/2, xa_be_leaf_iv_rpo/1, xa_be_leaf_iv_rpo_loop/4, xa_be_leaf_iv_rpo_pos/3, xa_be_leaf_iv_idom/3, xa_be_leaf_iv_idom_fix/5, xa_be_leaf_iv_idom_pass/5, xa_be_leaf_iv_idom_preds/4, xa_be_leaf_iv_isect/4, xa_be_leaf_iv_dom_p/3, xa_be_leaf_iv_reducible_p/4, xa_be_leaf_iv_retreat_ok_p/4, xa_be_leaf_iv_def/2, xa_be_leaf_iv_def_blk/2, xa_be_leaf_iv_ty/2, xa_be_leaf_iv_a0var/1, xa_be_leaf_iv_key/2, xa_be_leaf_iv_key_f/3, xa_be_leaf_iv_vkey/2, xa_be_leaf_iv_vkey_f/3, xa_be_leaf_iv_mask8/1, xa_be_leaf_iv_ckey/2, xa_be_leaf_iv_base/2, xa_be_leaf_iv_opv_env/3, xa_be_leaf_iv_env/2, xa_be_leaf_iv_at/3, xa_be_leaf_iv_oty/2, xa_be_leaf_iv_env_add/3, xa_be_leaf_iv_env_merge/2, xa_be_leaf_iv_env_merge_ks/3, xa_be_leaf_iv_vargs/1, xa_be_leaf_iv_inst_eval/3, xa_be_leaf_iv_shl_factor/2, xa_be_leaf_iv_sr_lin/6, xa_be_leaf_iv_select_eval/6, xa_be_leaf_iv_sel_op/5, xa_be_leaf_iv_sel_op_step/5, xa_be_leaf_iv_gm_rem/4, xa_be_leaf_iv_gm_qd/2, xa_be_leaf_iv_gm_shq/4, xa_be_leaf_iv_gm_i64_dst_p/1, xa_be_leaf_iv_gm_q_ok_p/5, xa_be_leaf_iv_gm_ineq/4, xa_be_leaf_iv_gm_umulh/3, xa_be_leaf_iv_gm_addsh/3, xa_be_leaf_iv_gm_addsh1/4, xa_be_leaf_iv_ssrc/3, xa_be_leaf_iv_pidx_name/3, xa_be_leaf_iv_single_edge_var/3, xa_be_leaf_iv_mask_rem/4, xa_be_leaf_iv_mid/5, xa_be_leaf_iv_mid1/5, xa_be_leaf_iv_hconst/2, xa_be_leaf_iv_b1_of/2, xa_be_leaf_iv_br_info/2, xa_be_leaf_iv_rf_add/6, xa_be_leaf_iv_rf_map/5, xa_be_leaf_iv_edge_rf/3, xa_be_leaf_iv_edge_env/3, xa_be_leaf_iv_imp_of/2, xa_be_leaf_iv_imp_has_p/3, xa_be_leaf_iv_apply_imp/3, xa_be_leaf_iv_apply_imp_ks/4, xa_be_leaf_iv_apply_imp_e0/7, xa_be_leaf_iv_imp_chain_parent/8, xa_be_leaf_iv_apply_imp_ps/3, xa_be_leaf_iv_imp_seed_ps/2, xa_be_leaf_iv_imp_entry_ps/4, xa_be_leaf_iv_imp_grow_ps/3, xa_be_leaf_iv_imp_grow_blks/5, xa_be_leaf_iv_imp_grow_ps1/6, xa_be_leaf_iv_imp_args_in_p/6, xa_be_leaf_iv_imp_seed_ns/2, xa_be_leaf_iv_imp_br_add/4, xa_be_leaf_iv_imp_br_ns/5, xa_be_leaf_iv_imp_grow_ns/3, xa_be_leaf_iv_nonneg_p/1, xa_be_leaf_iv_imp_sub_src/4, xa_be_leaf_iv_imp_live_in_p/4, xa_be_leaf_iv_imp_chain_has_p/9, xa_be_leaf_iv_imp_pidx/4, xa_be_leaf_iv_imp_holds_p/5, xa_be_leaf_iv_imp_edge_ok_p/5, xa_be_leaf_iv_blk_imp/4, xa_be_leaf_iv_blk_imp_ns/8, xa_be_leaf_iv_blk_imp_ps/8, xa_be_leaf_iv_imp_eq/2, xa_be_leaf_iv_imp_eq_ks/3, xa_be_leaf_iv_imp_sound_p/4, xa_be_leaf_iv_imp_sound_ks/6, xa_be_leaf_iv_imp_sound_ps/6, xa_be_leaf_iv_split_preds/6, xa_be_leaf_iv_pass_p/3, xa_be_leaf_iv_step_of/4, xa_be_leaf_iv_step_addsub/4, xa_be_leaf_iv_step_base_p/4, xa_be_leaf_iv_steps/7, xa_be_leaf_iv_qstep_one/8, xa_be_leaf_iv_qstep_expand/3, xa_be_leaf_iv_qstep/10, xa_be_leaf_iv_phi_idx/4, xa_be_leaf_iv_all_sign_p/2, xa_be_leaf_iv_all_eq_p/2, xa_be_leaf_iv_invariant_p/5, xa_be_leaf_iv_entry_param_p/2, xa_be_leaf_iv_pass_names/4, xa_be_leaf_iv_gparams/9, xa_be_leaf_iv_flip_cmp/1, xa_be_leaf_iv_hdr_phi/4, xa_be_leaf_iv_hdr_off/6, xa_be_leaf_iv_match_loop/5, xa_be_leaf_iv_slot_ref/2, xa_be_leaf_iv_backs_dom_p/3, xa_be_leaf_iv_loops/4, xa_be_leaf_iv_hull/2, xa_be_leaf_iv_b1_join/1, xa_be_leaf_iv_all_same_p/2, xa_be_leaf_iv_feasible/3, xa_be_leaf_iv_contrib/4, xa_be_leaf_iv_contribs/5, xa_be_leaf_iv_seed_of/3, xa_be_leaf_iv_closed_f/3, xa_be_leaf_iv_steps_z8_p/1, xa_be_leaf_iv_list_max/1, xa_be_leaf_iv_list_ext/3, xa_be_leaf_iv_list_min/1, xa_be_leaf_iv_closed_g/5, xa_be_leaf_iv_blk_env/3, xa_be_leaf_iv_ents/4, xa_be_leaf_iv_params_eval/4, xa_be_leaf_iv_pcontribs/5, xa_be_leaf_iv_gstep_latches/4, xa_be_leaf_iv_gvals/9, xa_be_leaf_iv_gfacts/3, xa_be_leaf_iv_gfind/2, xa_be_leaf_iv_plist/11, xa_be_leaf_iv_put_param/2, xa_be_leaf_iv_put_params/3, xa_be_leaf_iv_put_facts/3, xa_be_leaf_iv_put_insts/6, xa_be_leaf_iv_env_eq/2, xa_be_leaf_iv_env_eq_ks/3, xa_be_leaf_iv_out_eenvs/2, xa_be_leaf_iv_eenvs_eq/2, xa_be_leaf_iv_visit/2, xa_be_leaf_iv_ef_stale/3, xa_be_leaf_iv_ef_drop/2, xa_be_leaf_iv_dependents_ck/3, xa_be_leaf_iv_ref_tgts/2, xa_be_leaf_iv_readers/3, xa_be_leaf_iv_imp_readers/4, xa_be_leaf_iv_imp_mentions_p/3, xa_be_leaf_iv_wl_add/3, xa_be_leaf_iv_wl_ins/3, xa_be_leaf_iv_wl_ins_acc/4, xa_be_leaf_iv_wl/3, xa_be_leaf_iv_env_sound_p/3, xa_be_leaf_iv_all_leq_p/2, xa_be_leaf_iv_chk_param/7, xa_be_leaf_iv_minus_refs/2, xa_be_leaf_iv_minus_refs_acc/3, xa_be_leaf_iv_chk_params/7, xa_be_leaf_iv_chk_insts/5, xa_be_leaf_iv_chk_facts/2, xa_be_leaf_iv_chk_blk/2, xa_be_leaf_iv_chk_all/2, xa_be_leaf_iv_kuses/4, xa_be_leaf_iv_kids/3, xa_be_leaf_iv_nparams/4, xa_be_leaf_iv_analyze/2, xa_be_leaf_iv_reached_p/2, xa_be_leaf_iv_decision/2, xa_be_leaf_iv_bidx/2]).

%% 2^63, 2^64 and the signed/unsigned word bounds.
xa_be_leaf_iv_p63() ->
    9223372036854775808.

xa_be_leaf_iv_p64() ->
    18446744073709551616.

xa_be_leaf_iv_smin() ->
    -9223372036854775808.

xa_be_leaf_iv_smax() ->
    9223372036854775807.

xa_be_leaf_iv_umax() ->
    18446744073709551615.

%% Exact integer minimum / maximum.
xa_be_leaf_iv_min(A, B) ->
    case (A < B) of
        true -> A;
        false -> B
    end.

xa_be_leaf_iv_max(A, B) ->
    case (A < B) of
        true -> B;
        false -> A
    end.

%% Exact 2^k for 0 <= k.
xa_be_leaf_iv_pow2(K) ->
    xa_be_leaf_iv_pow2_acc(K, 1).

xa_be_leaf_iv_pow2_acc(K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xa_be_leaf_iv_pow2_acc(al_wrap((K - 1)), (2 * Acc))
    end.

%% Floor division of exact integer x by positive d (exact for negative x too).
xa_be_leaf_iv_fdiv(X, D) ->
    al_div((X - al_mod(X, D)), D).

%% Round x up / down to a multiple of 8.
xa_be_leaf_iv_ceil8(X) ->
    case (al_mod(X, 8) == 0) of
        true -> X;
        false -> (X + (8 - al_mod(X, 8)))
    end.

xa_be_leaf_iv_floor8(X) ->
    (X - al_mod(X, 8)).

%% Smallest 2^k - 1 >= max(a, b) for non-negative a, b (`bit_ceil_mask`).
xa_be_leaf_iv_bcm(A, B) ->
    xa_be_leaf_iv_bcm_loop(xa_be_leaf_iv_max(A, B), 0).

xa_be_leaf_iv_bcm_loop(M, Acc) ->
    case (M =< Acc) of
        true -> Acc;
        false -> xa_be_leaf_iv_bcm_loop(M, ((Acc * 2) + 1))
    end.

%% Put every `key value` pair of the flat list kvs into map m.
xa_be_leaf_iv_puts(M, Kvs) ->
    case ((Kvs =:= nil orelse Kvs =:= []) orelse al_null(al_cdr(Kvs))) of
        true -> M;
        false -> xa_be_leaf_iv_puts(al_put(M, al_car(Kvs), al_nth(1, Kvs)), al_cdr(al_cdr(Kvs)))
    end.

%% Field accessors.
xa_be_leaf_iv_lo(V) ->
    al_at(V, 0).

xa_be_leaf_iv_hi(V) ->
    al_at(V, 1).

xa_be_leaf_iv_ulo(V) ->
    al_at(V, 2).

xa_be_leaf_iv_uhi(V) ->
    al_at(V, 3).

xa_be_leaf_iv_z(V) ->
    al_at(V, 4).

%% The top word `(top_s, top_u, Z = false)`.
xa_be_leaf_iv_top() ->
    al_vec([xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), 0, xa_be_leaf_iv_umax(), nil]).

%% True when AV v is the top word.
xa_be_leaf_iv_top_p(V) ->
    ((is_tuple(V) andalso element(1, V) =:= al_vec) andalso
        (xa_be_leaf_iv_lo(V) == xa_be_leaf_iv_smin()) andalso
        (xa_be_leaf_iv_hi(V) == xa_be_leaf_iv_smax()) andalso
        (xa_be_leaf_iv_ulo(V) == 0) andalso
        (xa_be_leaf_iv_uhi(V) == xa_be_leaf_iv_umax()) andalso
        (not al_truthy(xa_be_leaf_iv_z(V)))).

%% One bridging + Z-rounding pass: `lo >= 0 -> U := U intersect S`, `uhi <= 2^63 - 1 -> S := S intersect U` (the ONLY
%% cross-view inference), and `Z` rounds both views inward to multiples of 8.
xa_be_leaf_iv_bridge(Lo, Hi, Ulo, Uhi, Z) ->
    U1lo = case (Lo >= 0) of
        true -> xa_be_leaf_iv_max(Ulo, Lo);
        false -> Ulo
    end,
    U1hi = case (Lo >= 0) of
        true -> xa_be_leaf_iv_min(Uhi, Hi);
        false -> Uhi
    end,
    S1lo = case (U1hi =< xa_be_leaf_iv_smax()) of
        true -> xa_be_leaf_iv_max(Lo, U1lo);
        false -> Lo
    end,
    S1hi = case (U1hi =< xa_be_leaf_iv_smax()) of
        true -> xa_be_leaf_iv_min(Hi, U1hi);
        false -> Hi
    end,
    case al_truthy(Z) of
        true ->
            [
                xa_be_leaf_iv_ceil8(S1lo),
                xa_be_leaf_iv_floor8(S1hi),
                xa_be_leaf_iv_ceil8(U1lo),
                xa_be_leaf_iv_floor8(U1hi)
            ];
        false -> [S1lo, S1hi, U1lo, U1hi]
    end.

%% Normalize raw bounds into an AV: clamp to the word ranges, bridge twice, and return 'bot when any view is empty
%% (an inverted interval is never stored).
xa_be_leaf_iv_norm(Lo, Hi, Ulo, Uhi, Z) ->
    B1 = xa_be_leaf_iv_bridge(
        xa_be_leaf_iv_max(Lo, xa_be_leaf_iv_smin()),
        xa_be_leaf_iv_min(Hi, xa_be_leaf_iv_smax()),
        xa_be_leaf_iv_max(Ulo, 0),
        xa_be_leaf_iv_min(Uhi, xa_be_leaf_iv_umax()),
        Z
    ),
    B2 = xa_be_leaf_iv_bridge(al_nth(0, B1), al_nth(1, B1), al_nth(2, B1), al_nth(3, B1), Z),
    case ((al_nth(0, B2) > al_nth(1, B2)) orelse (al_nth(2, B2) > al_nth(3, B2))) of
        true -> bot;
        false ->
            al_vec([
                al_nth(0, B2),
                al_nth(1, B2),
                al_nth(2, B2),
                al_nth(3, B2),
                case al_truthy(Z) of
                    true -> true;
                    false -> nil
                end
            ])
    end.

%% An AV from a signed interval only (top unsigned view), or top_s when `ok` is false or the bounds leave the word.
xa_be_leaf_iv_sv(Ok, Lo, Hi, Z) ->
    case (al_truthy(Ok) andalso
        (Lo >= xa_be_leaf_iv_smin()) andalso
        (Hi =< xa_be_leaf_iv_smax()) andalso
        (Lo =< Hi)) of
        true -> xa_be_leaf_iv_norm(Lo, Hi, 0, xa_be_leaf_iv_umax(), Z);
        false -> xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), 0, xa_be_leaf_iv_umax(), Z)
    end.

%% Combine an S result `sv` and a U result `(uok ulo uhi)` into one AV (each view keeps its own proof).
xa_be_leaf_iv_su(Sv, Uok, Ulo, Uhi, Z) ->
    UOk = case al_truthy(Uok) of
        true ->
            ((Ulo >= 0) andalso (Uhi =< xa_be_leaf_iv_umax()) andalso (Ulo =< Uhi));
        false -> nil
    end,
    case (Sv =:= bot) of
        true -> bot;
        false ->
            xa_be_leaf_iv_norm(
                xa_be_leaf_iv_lo(Sv),
                xa_be_leaf_iv_hi(Sv),
                case al_truthy(UOk) of
                    true -> Ulo;
                    false -> 0
                end,
                case al_truthy(UOk) of
                    true -> Uhi;
                    false -> xa_be_leaf_iv_umax()
                end,
                Z
            )
    end.

%% Hull (non-loop block-parameter join); 'bot is the identity.
xa_be_leaf_iv_join(A, B) ->
    case (A =:= bot) of
        true -> B;
        false -> case (B =:= bot) of
            true -> A;
            false -> xa_be_leaf_iv_norm(
                xa_be_leaf_iv_min(xa_be_leaf_iv_lo(A), xa_be_leaf_iv_lo(B)),
                xa_be_leaf_iv_max(xa_be_leaf_iv_hi(A), xa_be_leaf_iv_hi(B)),
                xa_be_leaf_iv_min(xa_be_leaf_iv_ulo(A), xa_be_leaf_iv_ulo(B)),
                xa_be_leaf_iv_max(xa_be_leaf_iv_uhi(A), xa_be_leaf_iv_uhi(B)),
                case al_truthy(xa_be_leaf_iv_z(A)) of true -> xa_be_leaf_iv_z(B); false -> nil end
            )
        end
    end.

%% Intersection (refinement); 'bot when empty.
xa_be_leaf_iv_meet(A, B) ->
    case ((A =:= bot) orelse (B =:= bot)) of
        true -> bot;
        false -> case (A =:= nil orelse A =:= []) of
            true -> B;
            false -> case (B =:= nil orelse B =:= []) of
                true -> A;
                false -> xa_be_leaf_iv_norm(
                    xa_be_leaf_iv_max(xa_be_leaf_iv_lo(A), xa_be_leaf_iv_lo(B)),
                    xa_be_leaf_iv_min(xa_be_leaf_iv_hi(A), xa_be_leaf_iv_hi(B)),
                    xa_be_leaf_iv_max(xa_be_leaf_iv_ulo(A), xa_be_leaf_iv_ulo(B)),
                    xa_be_leaf_iv_min(xa_be_leaf_iv_uhi(A), xa_be_leaf_iv_uhi(B)),
                    case xa_be_leaf_iv_z(A) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_be_leaf_iv_z(B)
                    end
                )
            end
        end
    end.

%% Containment `a subset-of b` (every concretization of a is one of b).
xa_be_leaf_iv_leq(A, B) ->
    case (A =:= bot) of
        true -> true;
        false -> case (B =:= bot) of
            true -> nil;
            false -> case (xa_be_leaf_iv_lo(A) >= xa_be_leaf_iv_lo(B)) of
                true ->
                    case (xa_be_leaf_iv_hi(A) =< xa_be_leaf_iv_hi(B)) of
                        true ->
                            case (xa_be_leaf_iv_ulo(A) >= xa_be_leaf_iv_ulo(B)) of
                                true ->
                                    case (xa_be_leaf_iv_uhi(A) =< xa_be_leaf_iv_uhi(B)) of
                                        true ->
                                            case (not al_truthy(xa_be_leaf_iv_z(B))) of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    xa_be_leaf_iv_z(A)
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

%% Exact equality of two AVs.
xa_be_leaf_iv_eqv(A, B) ->
    case al_truthy(xa_be_leaf_iv_leq(A, B)) of true -> xa_be_leaf_iv_leq(B, A); false -> nil end.

%% Raw `i64` immediate k normalized to its 64-bit machine word FIRST (Sol R4-1): `u = k mod 2^64`,
%% `s = u - 2^64` if `u >= 2^63`; returns `(s . u)`.
xa_be_leaf_iv_word(K) ->
    U = al_mod(K, xa_be_leaf_iv_p64()),
    al_cons(case (U >= xa_be_leaf_iv_p63()) of
    true -> (U - xa_be_leaf_iv_p64());
    false -> U
end, U).

%% The singleton AV of raw immediate k: `S = [s, s]`, `U = [u, u]`, `Z = ((u & 7) == 0)`.
xa_be_leaf_iv_const(K) ->
    W = xa_be_leaf_iv_word(K),
    al_vec([al_car(W), al_car(W), al_cdr(W), al_cdr(W), (al_mod(al_cdr(W), 8) == 0)]).

%% Signed 61-bit fixnum range check of a raw `h.const` integer (NO wrapping: an out-of-range n is a BigInt).
xa_be_leaf_iv_fix_p(N) ->
    (is_number(N) andalso (N >= -1152921504606846976) andalso (N =< 1152921504606846975)).

%% Representation-tag seed of a packed parameter word (Section 3.3 Seeds), or nil for a tag with no word seed.
xa_be_leaf_iv_seed(Tag) ->
    case (Tag =:= "tagged-56-ptr") of
        true -> xa_be_leaf_iv_norm(0, (xa_be_leaf_iv_pow2(59) - 8), 0, xa_be_leaf_iv_umax(), true);
        false -> case (Tag =:= "tagged-61-signed") of
            true -> xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), (xa_be_leaf_iv_p63() - 8), 0, xa_be_leaf_iv_umax(), true);
            false -> case (Tag =:= "tagged-60-unsigned") of
                true -> xa_be_leaf_iv_norm(0, (xa_be_leaf_iv_p63() - 8), 0, xa_be_leaf_iv_umax(), true);
                false -> case (Tag =:= "raw-i32") of
                    true -> xa_be_leaf_iv_norm(
                        (0 - xa_be_leaf_iv_pow2(34)),
                        (xa_be_leaf_iv_pow2(34) - 8),
                        0,
                        xa_be_leaf_iv_umax(),
                        true
                    );
                    false -> case (Tag =:= "raw-u32") of
                        true -> xa_be_leaf_iv_norm(0, (xa_be_leaf_iv_pow2(35) - 8), 0, xa_be_leaf_iv_umax(), true);
                        false -> case (Tag =:= "raw-u64-mod") of
                            true -> xa_be_leaf_iv_top();
                            false -> case (Tag =:= "raw-bool") of
                                true -> xa_be_leaf_iv_norm(0, 1, 0, 1, nil);
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Normalized immediate shift count `u` when operand o is `(imm-i k)` with `0 <= u <= 63`, else nil (Sol R3-1).
xa_be_leaf_iv_shcnt(O) ->
    case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'imm-i') andalso is_number(al_nth(1, O))) of
        true ->
            U = al_cdr(xa_be_leaf_iv_word(al_nth(1, O))),
            case (U =< 63) of
                true -> U;
                false -> nil
            end;
        false -> nil
    end.

%% Normalized `(s . u)` word of operand o when it is an `(imm-i k)` immediate, else nil.
xa_be_leaf_iv_immw(O) ->
    case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'imm-i') andalso is_number(al_nth(1, O))) of
        true -> xa_be_leaf_iv_word(al_nth(1, O));
        false -> nil
    end.

%% Bit width of a raw integer AIR type string (b1 counts as 1), or nil.
xa_be_leaf_iv_width(Ty) ->
    case (Ty =:= "i8") of
        true -> 8;
        false -> case (Ty =:= "i16") of
            true -> 16;
            false -> case (Ty =:= "i32") of
                true -> 32;
                false -> case (Ty =:= "i64") of
                    true -> 64;
                    false -> case (Ty =:= "b1") of
                        true -> 1;
                        false -> nil
                    end
                end
            end
        end
    end.

%% `l.add` / `l.sub` exact S and U views with Z when both operands have Z.
xa_be_leaf_iv_addsub(SubP, A, B) ->
    Lo = case al_truthy(SubP) of
        true -> (xa_be_leaf_iv_lo(A) - xa_be_leaf_iv_hi(B));
        false -> (xa_be_leaf_iv_lo(A) + xa_be_leaf_iv_lo(B))
    end,
    Hi = case al_truthy(SubP) of
        true -> (xa_be_leaf_iv_hi(A) - xa_be_leaf_iv_lo(B));
        false -> (xa_be_leaf_iv_hi(A) + xa_be_leaf_iv_hi(B))
    end,
    Z = case al_truthy(xa_be_leaf_iv_z(A)) of true -> xa_be_leaf_iv_z(B); false -> nil end,
    Sv = xa_be_leaf_iv_sv(true, Lo, Hi, Z),
    case al_truthy(SubP) of
        true ->
            xa_be_leaf_iv_su(
                Sv,
                (xa_be_leaf_iv_ulo(A) >= xa_be_leaf_iv_uhi(B)),
                (xa_be_leaf_iv_ulo(A) - xa_be_leaf_iv_uhi(B)),
                (xa_be_leaf_iv_uhi(A) - xa_be_leaf_iv_ulo(B)),
                Z
            );
        false ->
            xa_be_leaf_iv_su(
                Sv,
                true,
                (xa_be_leaf_iv_ulo(A) + xa_be_leaf_iv_ulo(B)),
                (xa_be_leaf_iv_uhi(A) + xa_be_leaf_iv_uhi(B)),
                Z
            )
    end.

%% Singleton normalized `(s . u)` word of AV v when either view is a singleton, else nil.
xa_be_leaf_iv_singw(V) ->
    case (V =:= nil orelse V =:= []) of
        true -> nil;
        false -> case (xa_be_leaf_iv_lo(V) == xa_be_leaf_iv_hi(V)) of
            true -> xa_be_leaf_iv_word(xa_be_leaf_iv_lo(V));
            false -> case (xa_be_leaf_iv_ulo(V) == xa_be_leaf_iv_uhi(V)) of
                true -> xa_be_leaf_iv_word(xa_be_leaf_iv_ulo(V));
                false -> nil
            end
        end
    end.

%% `l.mul` (d): constant/singleton factor (either operand order) or general 4-corner exact interval multiply; Z when either.
xa_be_leaf_iv_mul(A, B, Oa, Ob) ->
    Wb = begin
        Iw = xa_be_leaf_iv_immw(Ob),
        case al_truthy(Iw) of
            true -> Iw;
            false -> xa_be_leaf_iv_singw(B)
        end
    end,
    Wa = begin
        Iw_1 = xa_be_leaf_iv_immw(Oa),
        case al_truthy(Iw_1) of
            true -> Iw_1;
            false -> xa_be_leaf_iv_singw(A)
        end
    end,
    X = case (Wb =:= nil orelse Wb =:= []) of
        true -> B;
        false -> A
    end,
    W = case (Wb =:= nil orelse Wb =:= []) of
        true -> Wa;
        false -> Wb
    end,
    Z = case xa_be_leaf_iv_z(A) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_be_leaf_iv_z(B)
    end,
    case (W =:= nil orelse W =:= []) of
        true ->
            La = xa_be_leaf_iv_lo(A),
            Ha = xa_be_leaf_iv_hi(A),
            Lb = xa_be_leaf_iv_lo(B),
            Hb = xa_be_leaf_iv_hi(B),
            P1 = (La * Lb),
            P2 = (La * Hb),
            P3 = (Ha * Lb),
            P4 = (Ha * Hb),
            Sv = xa_be_leaf_iv_sv(
                true,
                xa_be_leaf_iv_min(xa_be_leaf_iv_min(P1, P2), xa_be_leaf_iv_min(P3, P4)),
                xa_be_leaf_iv_max(xa_be_leaf_iv_max(P1, P2), xa_be_leaf_iv_max(P3, P4)),
                Z
            ),
            xa_be_leaf_iv_su(
                Sv,
                true,
                (xa_be_leaf_iv_ulo(A) * xa_be_leaf_iv_ulo(B)),
                (xa_be_leaf_iv_uhi(A) * xa_be_leaf_iv_uhi(B)),
                Z
            );
        false ->
            C = al_car(W),
            P1_1 = (xa_be_leaf_iv_lo(X) * C),
            P2_1 = (xa_be_leaf_iv_hi(X) * C),
            Sv_1 = xa_be_leaf_iv_sv(true, xa_be_leaf_iv_min(P1_1, P2_1), xa_be_leaf_iv_max(P1_1, P2_1), Z),
            xa_be_leaf_iv_su(Sv_1, (C >= 0), (xa_be_leaf_iv_ulo(X) * C), (xa_be_leaf_iv_uhi(X) * C), Z)
    end.

%% `l.and` with a constant/singleton mask (either order) or general intervals; Z(x) with mask in [0, 7] is 0.
%% Exact 64-bit unsigned bitwise AND of non-negative integers `u1`, `u2` (Stage-0 BigInt-safe, zero 61-bit fixnum truncation).
xa_be_leaf_iv_uand(U1, U2) ->
    xa_be_leaf_iv_uand_acc(U1, U2, 1, 0).

xa_be_leaf_iv_uand_acc(U1, U2, Bit, Acc) ->
    case ((U1 == 0) orelse (U2 == 0)) of
        true -> Acc;
        false ->
            xa_be_leaf_iv_uand_acc(
                al_div(U1, 2),
                al_div(U2, 2),
                (Bit * 2),
                case ((al_mod(U1, 2) == 1) andalso (al_mod(U2, 2) == 1)) of
                    true -> (Acc + Bit);
                    false -> Acc
                end
            )
    end.

xa_be_leaf_iv_and(A, B, Oa, Ob) ->
    Wb = begin
        Iw = xa_be_leaf_iv_immw(Ob),
        case al_truthy(Iw) of
            true -> Iw;
            false -> xa_be_leaf_iv_singw(B)
        end
    end,
    Wa = begin
        Iw_1 = xa_be_leaf_iv_immw(Oa),
        case al_truthy(Iw_1) of
            true -> Iw_1;
            false -> xa_be_leaf_iv_singw(A)
        end
    end,
    X = case (Wb =:= nil orelse Wb =:= []) of
        true -> B;
        false -> A
    end,
    W = case (Wb =:= nil orelse Wb =:= []) of
        true -> Wa;
        false -> Wb
    end,
    case (al_truthy(Wa) andalso al_truthy(Wb)) of
        true -> xa_be_leaf_iv_const(al_car(xa_be_leaf_iv_word(xa_be_leaf_iv_uand(al_cdr(Wa), al_cdr(Wb)))));
        false -> case (W =:= nil orelse W =:= []) of
            true -> Z = case xa_be_leaf_iv_z(A) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_be_leaf_iv_z(B)
            end,
            Nn = ((xa_be_leaf_iv_lo(A) >= 0) andalso (xa_be_leaf_iv_lo(B) >= 0)),
            Sv = xa_be_leaf_iv_sv(Nn, 0, xa_be_leaf_iv_min(xa_be_leaf_iv_hi(A), xa_be_leaf_iv_hi(B)), Z),
            xa_be_leaf_iv_su(Sv, true, 0, xa_be_leaf_iv_min(xa_be_leaf_iv_uhi(A), xa_be_leaf_iv_uhi(B)), Z);
            false -> Ms = al_car(W),
            Mu = al_cdr(W),
            Z_1 = case xa_be_leaf_iv_z(X) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    (al_mod(Mu, 8) == 0)
            end,
            case (al_truthy(xa_be_leaf_iv_z(X)) andalso (Ms >= 0) andalso (Ms =< 7)) of
                true -> xa_be_leaf_iv_const(0);
                false ->
                    xa_be_leaf_iv_su(
                        xa_be_leaf_iv_sv(
                            (Ms >= 0),
                            0,
                            case (xa_be_leaf_iv_lo(X) >= 0) of
                                true -> xa_be_leaf_iv_min(xa_be_leaf_iv_hi(X), Ms);
                                false -> Ms
                            end,
                            Z_1
                        ),
                        true,
                        0,
                        xa_be_leaf_iv_min(xa_be_leaf_iv_uhi(X), Mu),
                        Z_1
                    )
            end
        end
    end.

%% `l.or` / `l.xor` of non-negative signed intervals; `l.or` also has an unsigned rule. Z when both.
xa_be_leaf_iv_orxor(XorP, A, B) ->
    Z = case al_truthy(xa_be_leaf_iv_z(A)) of true -> xa_be_leaf_iv_z(B); false -> nil end,
    Nn = ((xa_be_leaf_iv_lo(A) >= 0) andalso (xa_be_leaf_iv_lo(B) >= 0)),
    Sv = case al_truthy(Nn) of
        true ->
            xa_be_leaf_iv_sv(
                true,
                case al_truthy(XorP) of
                    true -> 0;
                    false -> xa_be_leaf_iv_max(xa_be_leaf_iv_lo(A), xa_be_leaf_iv_lo(B))
                end,
                xa_be_leaf_iv_bcm(xa_be_leaf_iv_hi(A), xa_be_leaf_iv_hi(B)),
                Z
            );
        false -> xa_be_leaf_iv_sv(nil, 0, 0, Z)
    end,
    xa_be_leaf_iv_su(
        Sv,
        (not al_truthy(XorP)),
        xa_be_leaf_iv_max(xa_be_leaf_iv_ulo(A), xa_be_leaf_iv_ulo(B)),
        xa_be_leaf_iv_bcm(xa_be_leaf_iv_uhi(A), xa_be_leaf_iv_uhi(B)),
        Z
    ).

%% `l.shl` / `l.shr` / `l.sar` by a normalized immediate count `0 <= k <= 63` or a variable count whose proven unsigned
%% interval lies inside `[0, 63]` (no mod-64 wrap); any out-of-range immediate count is top with NO Z (Sol R3-1).
xa_be_leaf_iv_shift(Op, A, Ob) ->
    xa_be_leaf_iv_shift2(Op, A, nil, Ob).

xa_be_leaf_iv_shift2(Op, A, B, Ob) ->
    ImmP = ((is_list(Ob) andalso Ob =/= []) andalso (al_car(Ob) =:= 'imm-i')),
    K = case al_truthy(ImmP) of
        true -> xa_be_leaf_iv_shcnt(Ob);
        false -> nil
    end,
    VarOk = ((not al_truthy(ImmP)) andalso
        (is_list(Ob) andalso Ob =/= []) andalso
        (al_car(Ob) =:= var) andalso
        (not (B =:= nil orelse B =:= [])) andalso
        (xa_be_leaf_iv_uhi(B) =< 63)),
    case (not (K =:= nil orelse K =:= [])) of
        true -> xa_be_leaf_iv_shift_rng(Op, A, K, K);
        false -> case al_truthy(VarOk) of
            true -> xa_be_leaf_iv_shift_rng(Op, A, xa_be_leaf_iv_ulo(B), xa_be_leaf_iv_uhi(B));
            false -> case ((Op =:= "l.shl") andalso
                (is_list(Ob) andalso Ob =/= []) andalso
                (al_car(Ob) =:= var) andalso
                al_truthy(xa_be_leaf_iv_z(A))) of
                true -> xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), 0, xa_be_leaf_iv_umax(), true);
                false -> xa_be_leaf_iv_top()
            end
        end
    end.

%% Exact `l.shl` / `l.shr` / `l.sar` over proven shift-count range `0 <= klo <= khi <= 63`.
xa_be_leaf_iv_shift_rng(Op, A, Klo, Khi) ->
    Plo = xa_be_leaf_iv_pow2(Klo),
    Phi = xa_be_leaf_iv_pow2(Khi),
    case (Op =:= "l.shl") of
        true -> Z = case (Klo >= 3) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                xa_be_leaf_iv_z(A)
        end,
        Alo = xa_be_leaf_iv_lo(A),
        Ahi = xa_be_leaf_iv_hi(A),
        Slo = case (Alo >= 0) of
            true -> (Alo * Plo);
            false -> (Alo * Phi)
        end,
        Shi = case (Ahi =< 0) of
            true -> (Ahi * Plo);
            false -> (Ahi * Phi)
        end,
        xa_be_leaf_iv_su(
            xa_be_leaf_iv_sv(true, Slo, Shi, Z),
            true,
            (xa_be_leaf_iv_ulo(A) * Plo),
            (xa_be_leaf_iv_uhi(A) * Phi),
            Z
        );
        false -> case (Op =:= "l.shr") of
            true -> xa_be_leaf_iv_su(
                xa_be_leaf_iv_sv(
                    (xa_be_leaf_iv_lo(A) >= 0),
                    xa_be_leaf_iv_fdiv(xa_be_leaf_iv_lo(A), Phi),
                    xa_be_leaf_iv_fdiv(xa_be_leaf_iv_hi(A), Plo),
                    nil
                ),
                true,
                xa_be_leaf_iv_fdiv(xa_be_leaf_iv_ulo(A), Phi),
                xa_be_leaf_iv_fdiv(xa_be_leaf_iv_uhi(A), Plo),
                nil
            );
            false -> xa_be_leaf_iv_sv(
                true,
                xa_be_leaf_iv_min(
                    xa_be_leaf_iv_fdiv(xa_be_leaf_iv_lo(A), Plo),
                    xa_be_leaf_iv_fdiv(xa_be_leaf_iv_lo(A), Phi)
                ),
                xa_be_leaf_iv_max(
                    xa_be_leaf_iv_fdiv(xa_be_leaf_iv_hi(A), Plo),
                    xa_be_leaf_iv_fdiv(xa_be_leaf_iv_hi(A), Phi)
                ),
                nil
            )
        end
    end.

%% Exact unbounded range of an overflow-checked op (c): `(lo . hi)`.
xa_be_leaf_iv_ovf_range(Op, A, B) ->
    case (Op =:= "l.add.ovf") of
        true -> al_cons((xa_be_leaf_iv_lo(A) + xa_be_leaf_iv_lo(B)), (xa_be_leaf_iv_hi(A) + xa_be_leaf_iv_hi(B)));
        false -> case (Op =:= "l.sub.ovf") of
            true -> al_cons((xa_be_leaf_iv_lo(A) - xa_be_leaf_iv_hi(B)), (xa_be_leaf_iv_hi(A) - xa_be_leaf_iv_lo(B)));
            false -> P1 = (xa_be_leaf_iv_lo(A) * xa_be_leaf_iv_lo(B)),
            P2 = (xa_be_leaf_iv_lo(A) * xa_be_leaf_iv_hi(B)),
            P3 = (xa_be_leaf_iv_hi(A) * xa_be_leaf_iv_lo(B)),
            P4 = (xa_be_leaf_iv_hi(A) * xa_be_leaf_iv_hi(B)),
            al_cons(xa_be_leaf_iv_min(xa_be_leaf_iv_min(P1, P2), xa_be_leaf_iv_min(P3, P4)), xa_be_leaf_iv_max(xa_be_leaf_iv_max(P1, P2), xa_be_leaf_iv_max(P3, P4)))
        end
    end.

%% True when the exact overflow-op range lies inside the signed word, so its flag is the constant false.
xa_be_leaf_iv_ovf_fits_p(Op, A, B) ->
    R = xa_be_leaf_iv_ovf_range(Op, A, B),
    ((al_car(R) >= xa_be_leaf_iv_smin()) andalso (al_cdr(R) =< xa_be_leaf_iv_smax())).

%% Result `r` of an overflow-checked op: the exact range when it fits, else top_s; Z per (e).
xa_be_leaf_iv_ovf_val(Op, A, B) ->
    R = xa_be_leaf_iv_ovf_range(Op, A, B),
    Z = case (Op =:= "l.mul.ovf") of
        true ->
            case xa_be_leaf_iv_z(A) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_be_leaf_iv_z(B)
            end;
        false -> case al_truthy(xa_be_leaf_iv_z(A)) of true -> xa_be_leaf_iv_z(B); false -> nil end
    end,
    xa_be_leaf_iv_sv(xa_be_leaf_iv_ovf_fits_p(Op, A, B), al_car(R), al_cdr(R), Z).

%% Transfer of one `i64`-destination ALU op over operand AVs `a`, `b` (operands `oa`, `ob`, source type `sty` of the
%% first operand for `l.zext`/`l.sext`). Every op without an exact rule is top (Z false).
xa_be_leaf_iv_xfer(Op, A, B, Oa, Ob, Sty) ->
    case (Op =:= "l.add") of
        true -> xa_be_leaf_iv_addsub(nil, A, B);
        false -> case (Op =:= "l.sub") of
            true -> xa_be_leaf_iv_addsub(true, A, B);
            false -> case (Op =:= "l.mul") of
                true -> xa_be_leaf_iv_mul(A, B, Oa, Ob);
                false -> case (Op =:= "l.neg") of
                    true -> xa_be_leaf_iv_sv(
                        (xa_be_leaf_iv_lo(A) > xa_be_leaf_iv_smin()),
                        (0 - xa_be_leaf_iv_hi(A)),
                        (0 - xa_be_leaf_iv_lo(A)),
                        xa_be_leaf_iv_z(A)
                    );
                    false -> case (Op =:= "l.not") of
                        true -> xa_be_leaf_iv_norm(
                            (-1 - xa_be_leaf_iv_hi(A)),
                            (-1 - xa_be_leaf_iv_lo(A)),
                            (xa_be_leaf_iv_umax() - xa_be_leaf_iv_uhi(A)),
                            (xa_be_leaf_iv_umax() - xa_be_leaf_iv_ulo(A)),
                            nil
                        );
                        false -> case (Op =:= "l.and") of
                            true -> xa_be_leaf_iv_and(A, B, Oa, Ob);
                            false -> case (Op =:= "l.or") of
                                true -> xa_be_leaf_iv_orxor(nil, A, B);
                                false -> case (Op =:= "l.xor") of
                                    true -> xa_be_leaf_iv_orxor(true, A, B);
                                    false -> case ((Op =:= "l.shl") orelse (Op =:= "l.shr") orelse (Op =:= "l.sar")) of
                                        true -> xa_be_leaf_iv_shift2(Op, A, B, Ob);
                                        false -> case (Op =:= "l.urem") of
                                            true -> case (al_truthy(B) andalso (xa_be_leaf_iv_ulo(B) >= 1)) of
                                                true ->
                                                    xa_be_leaf_iv_norm(
                                                        xa_be_leaf_iv_smin(),
                                                        xa_be_leaf_iv_smax(),
                                                        0,
                                                        xa_be_leaf_iv_min(xa_be_leaf_iv_uhi(A), (xa_be_leaf_iv_uhi(B) - 1)),
                                                        nil
                                                    );
                                                false -> xa_be_leaf_iv_top()
                                            end;
                                            false -> case (Op =:= "l.udiv") of
                                                true -> case (al_truthy(B) andalso (xa_be_leaf_iv_ulo(B) >= 1)) of
                                                    true ->
                                                        xa_be_leaf_iv_norm(
                                                            xa_be_leaf_iv_smin(),
                                                            xa_be_leaf_iv_smax(),
                                                            xa_be_leaf_iv_fdiv(xa_be_leaf_iv_ulo(A), xa_be_leaf_iv_uhi(B)),
                                                            xa_be_leaf_iv_fdiv(xa_be_leaf_iv_uhi(A), xa_be_leaf_iv_ulo(B)),
                                                            nil
                                                        );
                                                    false -> xa_be_leaf_iv_top()
                                                end;
                                                false -> case (Op =:= "l.srem") of
                                                    true -> case (al_truthy(B) andalso (xa_be_leaf_iv_lo(B) >= 1)) of
                                                        true ->
                                                            xa_be_leaf_iv_sv(
                                                                true,
                                                                case (xa_be_leaf_iv_lo(A) >= 0) of
                                                                    true -> 0;
                                                                    false -> xa_be_leaf_iv_max(xa_be_leaf_iv_lo(A), (1 - xa_be_leaf_iv_hi(B)))
                                                                end,
                                                                case (xa_be_leaf_iv_hi(A) =< 0) of
                                                                    true -> 0;
                                                                    false -> xa_be_leaf_iv_min(xa_be_leaf_iv_hi(A), (xa_be_leaf_iv_hi(B) - 1))
                                                                end,
                                                                nil
                                                            );
                                                        false -> xa_be_leaf_iv_top()
                                                    end;
                                                    false -> case (Op =:= "l.sdiv") of
                                                        true -> case (al_truthy(B) andalso (xa_be_leaf_iv_lo(A) >= 0) andalso (xa_be_leaf_iv_lo(B) >= 1)) of
                                                            true ->
                                                                xa_be_leaf_iv_sv(
                                                                    true,
                                                                    xa_be_leaf_iv_fdiv(xa_be_leaf_iv_lo(A), xa_be_leaf_iv_hi(B)),
                                                                    xa_be_leaf_iv_fdiv(xa_be_leaf_iv_hi(A), xa_be_leaf_iv_lo(B)),
                                                                    nil
                                                                );
                                                            false -> xa_be_leaf_iv_top()
                                                        end;
                                                        false -> case (Op =:= "l.umulh") of
                                                            true -> xa_be_leaf_iv_norm(
                                                                xa_be_leaf_iv_smin(),
                                                                xa_be_leaf_iv_smax(),
                                                                0,
                                                                xa_be_leaf_iv_fdiv((xa_be_leaf_iv_uhi(A) * xa_be_leaf_iv_uhi(B)), xa_be_leaf_iv_p64()),
                                                                nil
                                                            );
                                                            false -> case ((Op =:= "l.ctz") orelse (Op =:= "l.clz")) of
                                                                true -> case (not ((Sty =:= "i64") andalso (is_tuple(A) andalso element(1, A) =:= al_vec))) of
                                                                    true -> xa_be_leaf_iv_top();
                                                                    false ->
                                                                        case ((xa_be_leaf_iv_ulo(A) == 0) andalso (xa_be_leaf_iv_uhi(A) == 0)) of
                                                                            true -> xa_be_leaf_iv_const(64);
                                                                            false -> case ((xa_be_leaf_iv_ulo(A) >= 1) orelse (xa_be_leaf_iv_hi(A) < 0)) of
                                                                                true -> xa_be_leaf_iv_norm(0, 63, 0, 63, nil);
                                                                                false -> xa_be_leaf_iv_norm(0, 64, 0, 64, nil)
                                                                            end
                                                                        end
                                                                end;
                                                                false -> case (Op =:= "l.popcnt") of
                                                                    true -> case (not ((Sty =:= "i64") andalso (is_tuple(A) andalso element(1, A) =:= al_vec))) of
                                                                        true -> xa_be_leaf_iv_top();
                                                                        false ->
                                                                            case ((xa_be_leaf_iv_ulo(A) == 0) andalso (xa_be_leaf_iv_uhi(A) == 0)) of
                                                                                true -> xa_be_leaf_iv_const(0);
                                                                                false -> case ((xa_be_leaf_iv_ulo(A) >= 1) orelse (xa_be_leaf_iv_hi(A) < 0)) of
                                                                                    true -> xa_be_leaf_iv_norm(1, 64, 1, 64, nil);
                                                                                    false -> xa_be_leaf_iv_norm(0, 64, 0, 64, nil)
                                                                                end
                                                                            end
                                                                    end;
                                                                    false -> case (Op =:= "l.zext") of
                                                                        true -> W = xa_be_leaf_iv_width(Sty),
                                                                        case (W =:= nil orelse W =:= []) of
                                                                            true -> xa_be_leaf_iv_top();
                                                                            false -> case (W =:= 64) of
                                                                                true -> A;
                                                                                false -> xa_be_leaf_iv_norm(0, (xa_be_leaf_iv_pow2(W) - 1), 0, (xa_be_leaf_iv_pow2(W) - 1), nil)
                                                                            end
                                                                        end;
                                                                        false -> case (Op =:= "l.sext") of
                                                                            true -> W_1 = xa_be_leaf_iv_width(Sty),
                                                                            case ((W_1 =:= nil orelse W_1 =:= []) orelse (W_1 =:= 1)) of
                                                                                true -> xa_be_leaf_iv_top();
                                                                                false -> case (W_1 =:= 64) of
                                                                                    true -> A;
                                                                                    false -> xa_be_leaf_iv_sv(
                                                                                        true,
                                                                                        (0 - xa_be_leaf_iv_pow2(al_wrap((W_1 - 1)))),
                                                                                        (xa_be_leaf_iv_pow2(al_wrap((W_1 - 1))) - 1),
                                                                                        nil
                                                                                    )
                                                                                end
                                                                            end;
                                                                            false -> xa_be_leaf_iv_top()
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
                    end
                end
            end
        end
    end.

%% Constrain the S (or U when `u-p`) view of v to [lo, hi].
xa_be_leaf_iv_cs(V, UP, Lo, Hi) ->
    case al_truthy(UP) of
        true -> xa_be_leaf_iv_meet(V, xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), Lo, Hi, nil));
        false -> xa_be_leaf_iv_meet(V, xa_be_leaf_iv_norm(Lo, Hi, 0, xa_be_leaf_iv_umax(), nil))
    end.

%% Refine `x < y` (strict) or `x <= y` on the S or U view: `(x' . y')`, or 'bot when infeasible.
xa_be_leaf_iv_rf_lt(X, Y, Strict, UP) ->
    D = case al_truthy(Strict) of
        true -> 1;
        false -> 0
    end,
    Xhi = case al_truthy(UP) of
        true -> xa_be_leaf_iv_uhi(Y);
        false -> xa_be_leaf_iv_hi(Y)
    end,
    Ylo = case al_truthy(UP) of
        true -> xa_be_leaf_iv_ulo(X);
        false -> xa_be_leaf_iv_lo(X)
    end,
    X1 = xa_be_leaf_iv_cs(
        X,
        UP,
        case al_truthy(UP) of
            true -> 0;
            false -> xa_be_leaf_iv_smin()
        end,
        (Xhi - D)
    ),
    Y1 = xa_be_leaf_iv_cs(
        Y,
        UP,
        (Ylo + D),
        case al_truthy(UP) of
            true -> xa_be_leaf_iv_umax();
            false -> xa_be_leaf_iv_smax()
        end
    ),
    case ((X1 =:= bot) orelse (Y1 =:= bot)) of
        true -> bot;
        false -> al_cons(X1, Y1)
    end.

%% Remove the single word of y from x on both views when y is a singleton in either view and the point sits on a bound
%% (x != y). Both views name the SAME word, so a signed singleton c is the unsigned word `c mod 2^64` and an unsigned
%% singleton u is the signed word `u - 2^64` when `u >= 2^63`: the unsigned point is never read from a U view that a
%% transfer left at top_u (a computed negative singleton such as `(l.sub 0 8)` keeps `U = top_u`).
xa_be_leaf_iv_rf_ne1(X, Y) ->
    case ((xa_be_leaf_iv_lo(Y) == xa_be_leaf_iv_hi(Y)) orelse
        (xa_be_leaf_iv_ulo(Y) == xa_be_leaf_iv_uhi(Y))) of
        true ->
            S1 = (xa_be_leaf_iv_lo(Y) == xa_be_leaf_iv_hi(Y)),
            U1 = (xa_be_leaf_iv_ulo(Y) == xa_be_leaf_iv_uhi(Y)),
            C = case al_truthy(S1) of
                true -> xa_be_leaf_iv_lo(Y);
                false -> al_car(xa_be_leaf_iv_word(xa_be_leaf_iv_ulo(Y)))
            end,
            Cu = case al_truthy(U1) of
                true -> xa_be_leaf_iv_ulo(Y);
                false -> al_cdr(xa_be_leaf_iv_word(xa_be_leaf_iv_lo(Y)))
            end,
            Lo = case (xa_be_leaf_iv_lo(X) == C) of
                true -> (C + 1);
                false -> xa_be_leaf_iv_lo(X)
            end,
            Hi = case (xa_be_leaf_iv_hi(X) == C) of
                true -> (C - 1);
                false -> xa_be_leaf_iv_hi(X)
            end,
            Ulo = case (xa_be_leaf_iv_ulo(X) == Cu) of
                true -> (Cu + 1);
                false -> xa_be_leaf_iv_ulo(X)
            end,
            Uhi = case (xa_be_leaf_iv_uhi(X) == Cu) of
                true -> (Cu - 1);
                false -> xa_be_leaf_iv_uhi(X)
            end,
            xa_be_leaf_iv_norm(Lo, Hi, Ulo, Uhi, xa_be_leaf_iv_z(X));
        false -> X
    end.

%% Refine operand AVs `(x . y)` of compare op on edge truth `tv`: `(x' . y')`, 'bot when that edge is infeasible,
%% or nil when op is not a refinable compare.
xa_be_leaf_iv_refine(Op, X, Y, Tv) ->
    UP = ((Op =:= "l.ult") orelse (Op =:= "l.ule") orelse (Op =:= "l.ugt") orelse (Op =:= "l.uge")),
    case ((Op =:= "l.lt") orelse (Op =:= "l.ult")) of
        true -> case al_truthy(Tv) of
            true -> xa_be_leaf_iv_rf_lt(X, Y, true, UP);
            false -> xa_be_leaf_iv_rf_swap(xa_be_leaf_iv_rf_lt(Y, X, nil, UP))
        end;
        false -> case ((Op =:= "l.le") orelse (Op =:= "l.ule")) of
            true -> case al_truthy(Tv) of
                true -> xa_be_leaf_iv_rf_lt(X, Y, nil, UP);
                false -> xa_be_leaf_iv_rf_swap(xa_be_leaf_iv_rf_lt(Y, X, true, UP))
            end;
            false -> case ((Op =:= "l.gt") orelse (Op =:= "l.ugt")) of
                true -> case al_truthy(Tv) of
                    true -> xa_be_leaf_iv_rf_swap(xa_be_leaf_iv_rf_lt(Y, X, true, UP));
                    false -> xa_be_leaf_iv_rf_lt(X, Y, nil, UP)
                end;
                false -> case ((Op =:= "l.ge") orelse (Op =:= "l.uge")) of
                    true -> case al_truthy(Tv) of
                        true -> xa_be_leaf_iv_rf_swap(xa_be_leaf_iv_rf_lt(Y, X, nil, UP));
                        false -> xa_be_leaf_iv_rf_lt(X, Y, true, UP)
                    end;
                    false -> case (((Op =:= "l.eq") andalso al_truthy(Tv)) orelse ((Op =:= "l.ne") andalso (not al_truthy(Tv)))) of
                        true -> M = xa_be_leaf_iv_meet(X, Y),
                        case (M =:= bot) of
                            true -> bot;
                            false -> al_cons(M, M)
                        end;
                        false -> case ((Op =:= "l.eq") orelse (Op =:= "l.ne")) of
                            true -> X1 = xa_be_leaf_iv_rf_ne1(X, Y),
                            Y1 = xa_be_leaf_iv_rf_ne1(Y, X),
                            case ((X1 =:= bot) orelse (Y1 =:= bot)) of
                                true -> bot;
                                false -> al_cons(X1, Y1)
                            end;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Swap a refinement pair (or pass 'bot through).
xa_be_leaf_iv_rf_swap(P) ->
    case (P =:= bot) of
        true -> bot;
        false -> al_cons(al_cdr(P), al_car(P))
    end.

%% Evaluate a compare to 'true / 'false / nil: an infeasible true edge proves false, an infeasible false edge true.
xa_be_leaf_iv_cmp_eval(Op, X, Y) ->
    Rt = xa_be_leaf_iv_refine(Op, X, Y, true),
    Rf = xa_be_leaf_iv_refine(Op, X, Y, nil),
    case ((Rt =:= nil orelse Rt =:= []) orelse (Rf =:= nil orelse Rf =:= [])) of
        true -> nil;
        false -> case ((Rt =:= bot) andalso (Rf =:= bot)) of
            true -> nil;
            false -> case (Rt =:= bot) of
                true -> '$alien:sym:false';
                false -> case (Rf =:= bot) of
                    true -> '$alien:sym:true';
                    false -> nil
                end
            end
        end
    end.

%% True when op is an integer compare the domain refines.
xa_be_leaf_iv_cmp_op_p(Op) ->
    xa_be_x64_leaf_in_p(
        Op,
        ["l.eq", "l.ne", "l.lt", "l.le", "l.gt", "l.ge", "l.ult", "l.ule", "l.ugt", "l.uge"]
    ).

%% Collect `(slot name args)` for every block reference of terminator `tm` (slot 0 jump, 1/2 br true/false, 3.. switch).
xa_be_leaf_iv_term_refs(Tm) ->
    Op = al_str(xa_air_term_op(Tm)),
    Ta = xa_air_term_args(Tm),
    case (Op =:= "jump") of
        true -> xa_be_leaf_iv_brefs(Ta, 0, nil);
        false -> case (Op =:= "br") of
            true -> xa_be_leaf_iv_brefs(al_cdr(Ta), 1, nil);
            false -> case (Op =:= "switch") of
                true -> xa_be_leaf_iv_brefs(al_cdr(Ta), 3, nil);
                false -> nil
            end
        end
    end.

%% Walk operands `os` from slot `k`, collecting blk-refs directly or one level inside a switch arm.
xa_be_leaf_iv_brefs(Os, K, Acc) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Os)) andalso (al_car(al_car(Os)) =:= 'blk-ref')) of
            true -> xa_be_leaf_iv_brefs(
                al_cdr(Os),
                al_wrap((K + 1)),
                al_cons([K, al_nth(1, al_car(Os)), al_nth(2, al_car(Os))], Acc)
            );
            false -> case (al_pairp(al_car(Os)) andalso
                (al_car(al_car(Os)) =:= 'sw-arm') andalso
                al_pairp(al_cdr(al_cdr(al_car(Os)))) andalso
                al_pairp(al_nth(2, al_car(Os))) andalso
                (al_car(al_nth(2, al_car(Os))) =:= 'blk-ref')) of
                true -> R = al_nth(2, al_car(Os)),
                xa_be_leaf_iv_brefs(al_cdr(Os), al_wrap((K + 1)), al_cons([K, al_nth(1, R), al_nth(2, R)], Acc));
                false -> xa_be_leaf_iv_brefs(al_cdr(Os), K, Acc)
            end
        end
    end.

%% Index block names, instruction definitions, SSA types and use sites into a CFG map, or 'fail on an unknown target
%% or a duplicate block/SSA name.
xa_be_leaf_iv_cfg(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = xa_air_v_nblks(Blks),
    Bi = xa_be_leaf_iv_cfg_names(Blks, 0, Nb, #{}),
    case (Bi =:= fail) of
        true -> fail;
        false ->
            C = xa_be_leaf_iv_cfg_blks(
                Blks,
                0,
                Nb,
                Bi,
                xa_be_leaf_iv_puts(
                    #{},
                    [
                        "nb",
                        Nb,
                        "bidx",
                        Bi,
                        "succ",
                        #{},
                        "pred",
                        #{},
                        "ins",
                        #{},
                        "pblk",
                        #{},
                        "ty",
                        xa_be_leaf_iv_cfg_ptys(xa_air_fn_params(Fn), #{})
                    ]
                )
            ),
            case (C =:= fail) of
                true -> fail;
                false ->
                    C1 = al_put(al_put(C, "blks", Blks), "uses", xa_be_leaf_iv_cfg_uses(Blks, 0, Nb, #{})),
                    Xu = xa_be_leaf_iv_cfg_xuses(C1, 0, Nb, maps:get("uses", C1, nil)),
                    al_put(C1, "uses", Xu)
            end
    end.

%% Map block names to indices, rejecting duplicates.
xa_be_leaf_iv_cfg_names(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Nm = xa_air_blk_name(xa_air_v_blk_at(Blks, B)),
            case maps:is_key(Nm, M) of
                true -> fail;
                false -> xa_be_leaf_iv_cfg_names(Blks, al_wrap((B + 1)), Nb, al_put(M, Nm, B))
            end
    end.

%% Record function parameter types.
xa_be_leaf_iv_cfg_ptys(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            xa_be_leaf_iv_cfg_ptys(
                al_cdr(Ps),
                al_put(M, xa_air_v_param_name(al_car(Ps)), al_str(xa_air_v_param_type(al_car(Ps))))
            )
    end.

%% Add one block's parameters, instructions and terminator edges to CFG map c.
xa_be_leaf_iv_cfg_blks(Blks, B, Nb, Bi, C) ->
    case (B >= Nb) of
        true -> C;
        false ->
            Blk = xa_air_v_blk_at(Blks, B),
            Bps = xa_air_blk_params(Blk),
            Ty1 = xa_be_leaf_iv_cfg_bp_tys(Bps, maps:get("ty", C, nil), #{}, (B =:= 0)),
            Pb1 = xa_be_leaf_iv_cfg_pblks(Bps, B, maps:get("pblk", C, nil)),
            Ii = case (Ty1 =:= fail) of
                true -> fail;
                false ->
                    xa_be_leaf_iv_cfg_insts(
                        xa_air_blk_insts(Blk),
                        0,
                        xa_air_v_ninsts(xa_air_blk_insts(Blk)),
                        B,
                        maps:get("ins", C, nil),
                        Ty1
                    )
            end,
            Refs = xa_be_leaf_iv_term_refs(xa_air_blk_term(Blk)),
            E = case (Ii =:= fail) of
                true -> fail;
                false -> xa_be_leaf_iv_cfg_edges(Refs, B, Bi, maps:get("succ", C, nil), maps:get("pred", C, nil))
            end,
            case (E =:= fail) of
                true -> fail;
                false ->
                    xa_be_leaf_iv_cfg_blks(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Bi,
                        al_put(al_put(al_put(al_put(al_put(C, "ins", al_car(Ii)), "ty", al_cdr(Ii)), "pblk", Pb1), "succ", al_car(E)), "pred", al_cdr(E))
                    )
            end
    end.

%% Record `param-name -> defining block index` for every block parameter (including block 0 and spliced headers).
xa_be_leaf_iv_cfg_pblks(Ps, B, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false -> xa_be_leaf_iv_cfg_pblks(al_cdr(Ps), B, al_put(M, xa_air_v_param_name(al_car(Ps)), B))
    end.

%% Record block-parameter types (the entry block's parameters mirror the function parameters).
xa_be_leaf_iv_cfg_bp_tys(Ps, Ty, Seen, EntryP) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Ty;
        false -> case ((not al_truthy(EntryP)) andalso maps:is_key(xa_air_v_param_name(al_car(Ps)), Ty)) of
            true -> fail;
            false -> xa_be_leaf_iv_cfg_bp_tys(
                al_cdr(Ps),
                al_put(Ty, xa_air_v_param_name(al_car(Ps)), al_str(xa_air_v_param_type(al_car(Ps)))),
                Seen,
                EntryP
            )
        end
    end.

%% Record `name -> (block . inst)` and destination types for instructions i..n-1 of block b.
xa_be_leaf_iv_cfg_insts(Insts, I, N, B, Im, Ty) ->
    case (I >= N) of
        true -> al_cons(Im, Ty);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            R = xa_be_leaf_iv_cfg_dsts(xa_air_inst_dsts(Ins), B, Ins, Im, Ty),
            case (R =:= fail) of
                true -> fail;
                false -> xa_be_leaf_iv_cfg_insts(Insts, al_wrap((I + 1)), N, B, al_car(R), al_cdr(R))
            end
    end.

%% Record each destination of one instruction.
xa_be_leaf_iv_cfg_dsts(Ds, B, Ins, Im, Ty) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> al_cons(Im, Ty);
        false -> case (al_null(xa_air_v_dst_name(al_car(Ds))) orelse maps:is_key(xa_air_v_dst_name(al_car(Ds)), Ty)) of
            true -> fail;
            false -> xa_be_leaf_iv_cfg_dsts(
                al_cdr(Ds),
                B,
                Ins,
                al_put(Im, xa_air_v_dst_name(al_car(Ds)), al_cons(B, Ins)),
                al_put(Ty, xa_air_v_dst_name(al_car(Ds)), al_str(xa_air_v_dst_type(al_car(Ds))))
            )
        end
    end.

%% Record successor refs `(slot tgt args)` of b and predecessor refs `(b slot args)` of each target.
xa_be_leaf_iv_cfg_edges(Refs, B, Bi, Sm, Pm) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true ->
            al_cons(case maps:is_key(B, Sm) of
    true -> Sm;
    false -> al_put(Sm, B, nil)
end, Pm);
        false ->
            R = al_car(Refs),
            Tgt = case maps:is_key(al_nth(1, R), Bi) of
                true -> maps:get(al_nth(1, R), Bi, nil);
                false -> nil
            end,
            case (Tgt =:= nil orelse Tgt =:= []) of
                true -> fail;
                false ->
                    xa_be_leaf_iv_cfg_edges(
                        al_cdr(Refs),
                        B,
                        Bi,
                        al_put(Sm, B, xa_append_fast(
                            case maps:is_key(B, Sm) of
                                true -> maps:get(B, Sm, nil);
                                false -> nil
                            end,
                            [[al_nth(0, R), Tgt, al_nth(2, R)]]
                        )),
                        al_put(Pm, Tgt, xa_append_fast(
                            case maps:is_key(Tgt, Pm) of
                                true -> maps:get(Tgt, Pm, nil);
                                false -> nil
                            end,
                            [[B, al_nth(0, R), al_nth(2, R)]]
                        ))
                    )
            end
    end.

%% Map each SSA name to the list of block indices whose instructions or terminator read it.
xa_be_leaf_iv_cfg_uses(Blks, B, Nb, Um) ->
    case (B >= Nb) of
        true -> Um;
        false ->
            Blk = xa_air_v_blk_at(Blks, B),
            U1 = xa_be_leaf_iv_uses_insts(xa_air_blk_insts(Blk), 0, xa_air_v_ninsts(xa_air_blk_insts(Blk)), B, Um),
            xa_be_leaf_iv_cfg_uses(
                Blks,
                al_wrap((B + 1)),
                Nb,
                xa_be_leaf_iv_uses_ops(xa_air_term_args(xa_air_blk_term(Blk)), B, U1)
            )
    end.

%% Add the reads of instructions i..n-1 of block b.
xa_be_leaf_iv_uses_insts(Insts, I, N, B, Um) ->
    case (I >= N) of
        true -> Um;
        false ->
            xa_be_leaf_iv_uses_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                xa_be_leaf_iv_uses_ops(xa_air_inst_args(xa_air_v_inst_at(Insts, I)), B, Um)
            )
    end.

%% Add every `(var x)` inside operand list os (block-ref arguments included) as a read in block b.
xa_be_leaf_iv_uses_ops(Os, B, Um) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> Um;
        false -> case (not al_pairp(al_car(Os))) of
            true -> xa_be_leaf_iv_uses_ops(al_cdr(Os), B, Um);
            false -> case ((al_car(al_car(Os)) =:= var) andalso is_list(al_nth(1, al_car(Os)))) of
                true -> V = al_nth(1, al_car(Os)),
                xa_be_leaf_iv_uses_ops(
                    al_cdr(Os),
                    B,
                    al_put(Um, V, al_cons(B, case maps:is_key(V, Um) of
                        true -> maps:get(V, Um, nil);
                        false -> nil
                    end))
                );
                false -> case (al_car(al_car(Os)) =:= 'blk-ref') of
                    true -> xa_be_leaf_iv_uses_ops(xa_append_fast(al_nth(2, al_car(Os)), al_cdr(Os)), B, Um);
                    false -> case (al_car(al_car(Os)) =:= 'sw-arm') of
                        true -> xa_be_leaf_iv_uses_ops(xa_append_fast(al_cdr(al_cdr(al_car(Os))), al_cdr(Os)), B, Um);
                        false -> xa_be_leaf_iv_uses_ops(al_cdr(Os), B, Um)
                    end
                end
            end
        end
    end.

%% Add indirect SSA reads in block b (compare operands of `br`/`l.select`, 3-hop `select-eval` operands, and `mid`
%% subtraction base) so the worklist always revisits b when an indirect input widens without changing intermediate facts.
xa_be_leaf_iv_cfg_xuses(Cfg, B, Nb, Um) ->
    case (B >= Nb) of
        true -> Um;
        false ->
            Blk = xa_air_v_blk_at(maps:get("blks", Cfg, nil), B),
            Tm = xa_air_blk_term(Blk),
            Ta = xa_air_term_args(Tm),
            U1 = case ((al_str(xa_air_term_op(Tm)) =:= "br") andalso (is_list(Ta) andalso Ta =/= [])) of
                true -> xa_be_leaf_iv_xuses_cmp(Cfg, al_car(Ta), B, Um);
                false -> Um
            end,
            Insts = xa_air_blk_insts(Blk),
            xa_be_leaf_iv_cfg_xuses(
                Cfg,
                al_wrap((B + 1)),
                Nb,
                xa_be_leaf_iv_xuses_insts(Cfg, Insts, 0, xa_air_v_ninsts(Insts), B, U1)
            )
    end.

%% Record block b as a reader of SSA name v without consecutive duplicates.
xa_be_leaf_iv_uses_add(Um, V, B) ->
    Cur = case maps:is_key(V, Um) of
        true -> maps:get(V, Um, nil);
        false -> nil
    end,
    case ((is_list(Cur) andalso Cur =/= []) andalso (al_car(Cur) =:= B)) of
        true -> Um;
        false -> al_put(Um, V, al_cons(B, Cur))
    end.

%% Add operand o to block b's reader map when o is `(var x)`.
xa_be_leaf_iv_xuses_op(O, B, Um) ->
    case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= var) andalso is_list(al_nth(1, O))) of
        true -> xa_be_leaf_iv_uses_add(Um, al_nth(1, O), B);
        false -> Um
    end.

%% Unwrap up to `fuel` single-predecessor non-entry block parameters (fuel is charged per parameter followed) to reach
%% `(l.sar|l.shr (var w) (i 3))`: returns `(cons op wop)` or nil.
xa_be_leaf_iv_sar3_src(Cfg, Vn, Fuel) ->
    case (Vn =:= nil orelse Vn =:= []) of
        true -> nil;
        false ->
            Ins = xa_be_leaf_iv_def(Cfg, Vn),
            case al_truthy(Ins) of
                true ->
                    Op = al_str(xa_air_inst_op(Ins)),
                    As = case ((Op =:= "l.sar") orelse (Op =:= "l.shr")) of
                        true -> xa_be_leaf_iv_vargs(Ins);
                        false -> nil
                    end,
                    case ((is_list(As) andalso As =/= []) andalso
                        al_pairp(al_cdr(As)) andalso
                        (xa_be_leaf_iv_shcnt(al_nth(1, As)) =:= 3) andalso
                        al_pairp(al_car(As)) andalso
                        (al_car(al_car(As)) =:= var) andalso
                        (xa_be_leaf_iv_oty(Cfg, al_car(As)) =:= "i64")) of
                        true -> al_cons(Op, al_car(As));
                        false -> nil
                    end;
                false ->
                    Pb = xa_be_leaf_iv_def_blk(Cfg, Vn),
                    Prs = case (Pb > 0) of
                        true -> xa_be_leaf_iv_preds(Cfg, Pb);
                        false -> nil
                    end,
                    case ((is_list(Prs) andalso Prs =/= []) andalso al_null(al_cdr(Prs)) andalso (Fuel > 0)) of
                        true ->
                            Bps = xa_air_blk_params(xa_air_v_blk_at(maps:get("blks", Cfg, nil), Pb)),
                            J = xa_be_leaf_iv_pidx(Bps, Vn, 0),
                            A = case (al_truthy(J) andalso (J < xa_list_len(al_nth(2, al_car(Prs))))) of
                                true -> al_nth(J, al_nth(2, al_car(Prs)));
                                false -> nil
                            end,
                            case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= var)) of
                                true -> xa_be_leaf_iv_sar3_src(Cfg, al_nth(1, A), al_wrap((Fuel - 1)));
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

xa_be_leaf_iv_pidx(Ps, Vn, I) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (xa_air_v_param_name(al_car(Ps)) =:= Vn) of
            true -> I;
            false -> xa_be_leaf_iv_pidx(al_cdr(Ps), Vn, al_wrap((I + 1)))
        end
    end.

%% Add compare operands of condition operand oc (when defined by a compare instruction) to block b's reader map,
%% including the base word of `(l.sar|l.shr w 3)` so back-propagated refinements revisit b if `w` widens.
xa_be_leaf_iv_xuses_cmp_op(Cfg, O, B, Um) ->
    U1 = xa_be_leaf_iv_xuses_op(O, B, Um),
    Sr = case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= var)) of
        true -> xa_be_leaf_iv_sar3_src(Cfg, al_nth(1, O), 4);
        false -> nil
    end,
    case al_truthy(Sr) of
        true -> xa_be_leaf_iv_xuses_op(al_cdr(Sr), B, U1);
        false -> U1
    end.

xa_be_leaf_iv_xuses_cmp(Cfg, Oc, B, Um) ->
    Cv = case ((is_list(Oc) andalso Oc =/= []) andalso (al_car(Oc) =:= var)) of
        true -> al_nth(1, Oc);
        false -> nil
    end,
    Ci = case al_truthy(Cv) of
        true -> xa_be_leaf_iv_def(Cfg, Cv);
        false -> nil
    end,
    Cop = case al_truthy(Ci) of
        true -> al_str(xa_air_inst_op(Ci));
        false -> ""
    end,
    Cas = case al_truthy(Ci) of
        true -> xa_be_leaf_iv_vargs(Ci);
        false -> nil
    end,
    case (al_truthy(Ci) andalso
        al_truthy(xa_be_leaf_iv_cmp_op_p(Cop)) andalso
        (is_list(Cas) andalso Cas =/= []) andalso
        al_pairp(al_cdr(Cas))) of
        true ->
            xa_be_leaf_iv_xuses_cmp_op(
                Cfg,
                al_nth(1, Cas),
                B,
                xa_be_leaf_iv_xuses_cmp_op(Cfg, al_car(Cas), B, Um)
            );
        false -> Um
    end.

%% Tail-recursive 3-hop `select-eval` indirect-reader collector over worklist wl of `(operand . fuel)` pairs.
xa_be_leaf_iv_xuses_sel(Cfg, Wl, B, Um) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Um;
        false ->
            O = al_car(al_car(Wl)),
            Fuel = al_cdr(al_car(Wl)),
            Rest = al_cdr(Wl),
            case ((Fuel =< 0) orelse (not ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= var)))) of
                true -> xa_be_leaf_iv_xuses_sel(Cfg, Rest, B, Um);
                false ->
                    K = xa_be_leaf_iv_ckey(Cfg, al_nth(1, O)),
                    Ins = xa_be_leaf_iv_def(Cfg, K),
                    Op = case al_truthy(Ins) of
                        true -> al_str(xa_air_inst_op(Ins));
                        false -> ""
                    end,
                    As = case al_truthy(Ins) of
                        true -> xa_be_leaf_iv_vargs(Ins);
                        false -> nil
                    end,
                    F1 = al_wrap((Fuel - 1)),
                    case (((Op =:= "l.fix.word") orelse (Op =:= "l.sar") orelse (Op =:= "l.shr") orelse (Op =:= "l.shl")) andalso
                        (is_list(As) andalso As =/= [])) of
                        true -> xa_be_leaf_iv_xuses_sel(
                            Cfg,
                            al_cons(al_cons(al_car(As), F1), Rest),
                            B,
                            xa_be_leaf_iv_xuses_op(al_car(As), B, Um)
                        );
                        false -> case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                            (is_list(As) andalso As =/= []) andalso
                            al_pairp(al_cdr(As))) of
                            true -> xa_be_leaf_iv_xuses_sel(
                                Cfg,
                                [al_cons(al_car(As), F1) | al_cons(al_cons(al_nth(1, As), F1), Rest)],
                                B,
                                xa_be_leaf_iv_xuses_op(al_nth(1, As), B, xa_be_leaf_iv_xuses_op(al_car(As), B, Um))
                            );
                            false -> xa_be_leaf_iv_xuses_sel(Cfg, Rest, B, Um)
                        end
                    end
            end
    end.

%% Add the indirect `b` operand of `mid`'s `(l.sub b a)` under `l.and`/`l.shl` + `l.sar` to block b's reader map.
xa_be_leaf_iv_xuses_mid(Cfg, Om, B, Um) ->
    case (not ((is_list(Om) andalso Om =/= []) andalso (al_car(Om) =:= var))) of
        true -> Um;
        false ->
            Mi = xa_be_leaf_iv_def(Cfg, al_nth(1, Om)),
            Mop = case al_truthy(Mi) of
                true -> al_str(xa_air_inst_op(Mi));
                false -> ""
            end,
            Mas = case al_truthy(Mi) of
                true -> xa_air_inst_args(Mi);
                false -> nil
            end,
            Hn = case ((Mop =:= "l.and") andalso (is_list(Mas) andalso Mas =/= []) andalso al_pairp(al_cdr(Mas))) of
                true -> case (al_pairp(al_car(Mas)) andalso (al_car(al_car(Mas)) =:= var)) of
                    true -> al_nth(1, al_car(Mas));
                    false -> case (al_pairp(al_nth(1, Mas)) andalso (al_car(al_nth(1, Mas)) =:= var)) of
                        true -> al_nth(1, al_nth(1, Mas));
                        false -> nil
                    end
                end;
                false -> case ((Mop =:= "l.shl") andalso
                    (is_list(Mas) andalso Mas =/= []) andalso
                    al_pairp(al_car(Mas)) andalso
                    (al_car(al_car(Mas)) =:= var)) of
                    true -> al_nth(1, al_car(Mas));
                    false -> al_nth(1, Om)
                end
            end,
            Hi = case al_truthy(Hn) of
                true -> xa_be_leaf_iv_def(Cfg, Hn);
                false -> nil
            end,
            Has = case (al_truthy(Hi) andalso (al_str(xa_air_inst_op(Hi)) =:= "l.sar")) of
                true -> xa_air_inst_args(Hi);
                false -> nil
            end,
            Di = case ((is_list(Has) andalso Has =/= []) andalso
                al_pairp(al_car(Has)) andalso
                (al_car(al_car(Has)) =:= var)) of
                true -> xa_be_leaf_iv_def(Cfg, al_nth(1, al_car(Has)));
                false -> nil
            end,
            Das = case (al_truthy(Di) andalso (al_str(xa_air_inst_op(Di)) =:= "l.sub")) of
                true -> xa_air_inst_args(Di);
                false -> nil
            end,
            case (is_list(Das) andalso Das =/= []) of
                true -> xa_be_leaf_iv_xuses_op(al_car(Das), B, Um);
                false -> Um
            end
    end.

%% Add the indirect base operand `x` of a strength-reduced `(l.shl x (imm-i k))` operand to block b's reader map.
xa_be_leaf_iv_xuses_sr(Cfg, Om, B, Um) ->
    case (not ((is_list(Om) andalso Om =/= []) andalso (al_car(Om) =:= var))) of
        true -> Um;
        false ->
            Si = xa_be_leaf_iv_def(Cfg, al_nth(1, Om)),
            Sas = case (al_truthy(Si) andalso (al_str(xa_air_inst_op(Si)) =:= "l.shl")) of
                true -> xa_air_inst_args(Si);
                false -> nil
            end,
            case ((is_list(Sas) andalso Sas =/= []) andalso al_pairp(al_cdr(Sas))) of
                true -> xa_be_leaf_iv_xuses_op(al_car(Sas), B, Um);
                false -> Um
            end
    end.

%% Scan instructions i..n-1 of block b for `l.select`, `mid`, and strength-reduced linear-combination indirect SSA reads.
xa_be_leaf_iv_xuses_insts(Cfg, Insts, I, N, B, Um) ->
    case (I >= N) of
        true -> Um;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_be_leaf_iv_vargs(Ins),
            U1 = case ((Op =:= "l.select") andalso
                (is_list(As) andalso As =/= []) andalso
                al_pairp(al_cdr(As)) andalso
                al_pairp(al_cdr(al_cdr(As)))) of
                true -> U0 = xa_be_leaf_iv_xuses_cmp(Cfg, al_car(As), B, Um),
                xa_be_leaf_iv_xuses_sel(Cfg, [al_cons(al_nth(1, As), 3), al_cons(al_nth(2, As), 3)], B, U0);
                false -> case ((Op =:= "l.add") andalso (is_list(As) andalso As =/= []) andalso al_pairp(al_cdr(As))) of
                    true -> U0_1 = xa_be_leaf_iv_xuses_mid(Cfg, al_car(As), B, xa_be_leaf_iv_xuses_mid(Cfg, al_nth(1, As), B, Um)),
                    xa_be_leaf_iv_xuses_sr(Cfg, al_car(As), B, xa_be_leaf_iv_xuses_sr(Cfg, al_nth(1, As), B, U0_1));
                    false -> case ((Op =:= "l.sub") andalso (is_list(As) andalso As =/= []) andalso al_pairp(al_cdr(As))) of
                        true -> xa_be_leaf_iv_xuses_sr(Cfg, al_car(As), B, xa_be_leaf_iv_xuses_sr(Cfg, al_nth(1, As), B, Um));
                        false -> Um
                    end
                end
            end,
            xa_be_leaf_iv_xuses_insts(Cfg, Insts, al_wrap((I + 1)), N, B, U1)
    end.

%% Successor refs / predecessor refs of block b.
xa_be_leaf_iv_succs(Cfg, B) ->
    M = maps:get("succ", Cfg, nil),
    case maps:is_key(B, M) of
        true -> maps:get(B, M, nil);
        false -> nil
    end.

xa_be_leaf_iv_preds(Cfg, B) ->
    M = maps:get("pred", Cfg, nil),
    case maps:is_key(B, M) of
        true -> maps:get(B, M, nil);
        false -> nil
    end.

%% Reverse postorder of the blocks reachable from entry (iterative DFS).
xa_be_leaf_iv_rpo(Cfg) ->
    xa_be_leaf_iv_rpo_loop(Cfg, [al_cons(0, xa_be_leaf_iv_succs(Cfg, 0))], al_put(#{}, 0, true), nil).

xa_be_leaf_iv_rpo_loop(Cfg, Stk, Seen, Post) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Post;
        false ->
            Top = al_car(Stk),
            B = al_car(Top),
            Rs = al_cdr(Top),
            case (Rs =:= nil orelse Rs =:= []) of
                true -> xa_be_leaf_iv_rpo_loop(Cfg, al_cdr(Stk), Seen, al_cons(B, Post));
                false -> case maps:is_key(al_nth(1, al_car(Rs)), Seen) of
                    true -> xa_be_leaf_iv_rpo_loop(Cfg, al_cons(al_cons(B, al_cdr(Rs)), al_cdr(Stk)), Seen, Post);
                    false -> S = al_nth(1, al_car(Rs)),
                    xa_be_leaf_iv_rpo_loop(
                        Cfg,
                        [al_cons(S, xa_be_leaf_iv_succs(Cfg, S)) | al_cons(al_cons(B, al_cdr(Rs)), al_cdr(Stk))],
                        al_put(Seen, S, true),
                        Post
                    )
                end
            end
    end.

%% Map block -> RPO position.
xa_be_leaf_iv_rpo_pos(Rpo, I, M) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> M;
        false -> xa_be_leaf_iv_rpo_pos(al_cdr(Rpo), al_wrap((I + 1)), al_put(M, al_car(Rpo), I))
    end.

%% Immediate dominators over the RPO (Cooper-Harvey-Kennedy), restricted to reachable predecessors.
xa_be_leaf_iv_idom(Cfg, Rpo, Pos) ->
    xa_be_leaf_iv_idom_fix(Cfg, al_cdr(Rpo), Pos, al_put(#{}, 0, 0), 0).

xa_be_leaf_iv_idom_fix(Cfg, Rest, Pos, Idom, Guard) ->
    R = xa_be_leaf_iv_idom_pass(Cfg, Rest, Pos, Idom, nil),
    case ((not al_truthy(al_cdr(R))) orelse (Guard > 1024)) of
        true -> al_car(R);
        false -> xa_be_leaf_iv_idom_fix(Cfg, Rest, Pos, al_car(R), al_wrap((Guard + 1)))
    end.

xa_be_leaf_iv_idom_pass(Cfg, Bs, Pos, Idom, Chg) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> al_cons(Idom, Chg);
        false ->
            B = al_car(Bs),
            Nd = xa_be_leaf_iv_idom_preds(xa_be_leaf_iv_preds(Cfg, B), Pos, Idom, nil),
            case ((Nd =:= nil orelse Nd =:= []) orelse
                (maps:is_key(B, Idom) andalso (maps:get(B, Idom, nil) =:= Nd))) of
                true -> xa_be_leaf_iv_idom_pass(Cfg, al_cdr(Bs), Pos, Idom, Chg);
                false -> xa_be_leaf_iv_idom_pass(Cfg, al_cdr(Bs), Pos, al_put(Idom, B, Nd), true)
            end
    end.

xa_be_leaf_iv_idom_preds(Ps, Pos, Idom, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> case (not maps:is_key(al_car(al_car(Ps)), Idom)) of
            true -> xa_be_leaf_iv_idom_preds(al_cdr(Ps), Pos, Idom, Acc);
            false -> case (Acc =:= nil orelse Acc =:= []) of
                true -> xa_be_leaf_iv_idom_preds(al_cdr(Ps), Pos, Idom, al_car(al_car(Ps)));
                false -> xa_be_leaf_iv_idom_preds(
                    al_cdr(Ps),
                    Pos,
                    Idom,
                    xa_be_leaf_iv_isect(al_car(al_car(Ps)), Acc, Pos, Idom)
                )
            end
        end
    end.

xa_be_leaf_iv_isect(A, B, Pos, Idom) ->
    case (A =:= B) of
        true -> A;
        false -> case (maps:get(A, Pos, nil) > maps:get(B, Pos, nil)) of
            true -> xa_be_leaf_iv_isect(maps:get(A, Idom, nil), B, Pos, Idom);
            false -> xa_be_leaf_iv_isect(A, maps:get(B, Idom, nil), Pos, Idom)
        end
    end.

%% True when block a dominates block b (both reachable).
xa_be_leaf_iv_dom_p(Idom, A, B) ->
    case (A =:= B) of
        true -> true;
        false -> case ((not maps:is_key(B, Idom)) orelse (B =:= 0)) of
            true -> nil;
            false -> xa_be_leaf_iv_dom_p(Idom, A, maps:get(B, Idom, nil))
        end
    end.

%% Reducibility gate (Sol R3-5): every RPO-retreating edge must target a dominator of its source, which is
%% equivalent to every cyclic SCC having a single dominating header at every nesting level.
xa_be_leaf_iv_reducible_p(Cfg, Rpo, Pos, Idom) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_iv_retreat_ok_p(xa_be_leaf_iv_succs(Cfg, al_car(Rpo)), al_car(Rpo), Pos, Idom)) of
            true -> xa_be_leaf_iv_reducible_p(Cfg, al_cdr(Rpo), Pos, Idom);
            false -> nil
        end
    end.

xa_be_leaf_iv_retreat_ok_p(Rs, B, Pos, Idom) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> true;
        false -> case ((maps:get(al_nth(1, al_car(Rs)), Pos, nil) =< maps:get(B, Pos, nil)) andalso
            (not al_truthy(xa_be_leaf_iv_dom_p(Idom, al_nth(1, al_car(Rs)), B)))) of
            true -> nil;
            false -> xa_be_leaf_iv_retreat_ok_p(al_cdr(Rs), B, Pos, Idom)
        end
    end.

%% Defining instruction of SSA name nm, or nil for a parameter.
xa_be_leaf_iv_def(Cfg, Nm) ->
    M = maps:get("ins", Cfg, nil),
    case maps:is_key(Nm, M) of
        true -> al_cdr(maps:get(Nm, M, nil));
        false -> nil
    end.

%% Defining block of nm (instruction def or block/function parameter; -1 only for unknown names).
xa_be_leaf_iv_def_blk(Cfg, Nm) ->
    M = maps:get("ins", Cfg, nil),
    Pm = maps:get("pblk", Cfg, nil),
    case maps:is_key(Nm, M) of
        true -> al_car(maps:get(Nm, M, nil));
        false -> case (al_truthy(Pm) andalso maps:is_key(Nm, Pm)) of
            true -> maps:get(Nm, Pm, nil);
            false -> -1
        end
    end.

%% AIR type string of SSA name nm, or "".
xa_be_leaf_iv_ty(Cfg, Nm) ->
    M = maps:get("ty", Cfg, nil),
    case maps:is_key(Nm, M) of
        true -> maps:get(Nm, M, nil);
        false -> ""
    end.

%% Operand-1 SSA name of instruction ins when it is `(var x)`, else nil.
xa_be_leaf_iv_a0var(Ins) ->
    A = xa_air_inst_args(Ins),
    case ((is_list(A) andalso A =/= []) andalso al_pairp(al_car(A)) andalso (al_car(al_car(A)) =:= var)) of
        true -> al_nth(1, al_car(A));
        false -> nil
    end.

%% vb-m key of an `i64` word: `(l.val.bits v)` shares the key of `v`; other names key themselves.
xa_be_leaf_iv_key(Cfg, Nm) ->
    xa_be_leaf_iv_key_f(Cfg, Nm, 64).

xa_be_leaf_iv_key_f(Cfg, Nm, Fuel) ->
    Ins = xa_be_leaf_iv_def(Cfg, Nm),
    case (al_truthy(Ins) andalso
        (Fuel > 0) andalso
        (al_str(xa_air_inst_op(Ins)) =:= "l.val.bits") andalso
        al_truthy(xa_be_leaf_iv_a0var(Ins))) of
        true -> xa_be_leaf_iv_vkey_f(Cfg, xa_be_leaf_iv_a0var(Ins), al_wrap((Fuel - 1)));
        false -> Nm
    end.

%% vb-m key of a `val`: `h.refine` is identity on the word; `l.fix.word` clears the low three bits and therefore
%% keeps its own key (evaluated by `xa-be-leaf-iv-mask8` in `inst-eval`, never conflated with an unmasked input).
xa_be_leaf_iv_vkey(Cfg, V) ->
    xa_be_leaf_iv_vkey_f(Cfg, V, 64).

xa_be_leaf_iv_vkey_f(Cfg, V, Fuel) ->
    Ins = xa_be_leaf_iv_def(Cfg, V),
    Op = case al_truthy(Ins) of
        true -> al_str(xa_air_inst_op(Ins));
        false -> ""
    end,
    case ((Ins =:= nil orelse Ins =:= []) orelse (Fuel =< 0) orelse al_null(xa_be_leaf_iv_a0var(Ins))) of
        true -> V;
        false -> case (Op =:= "h.refine") of
            true -> xa_be_leaf_iv_vkey_f(Cfg, xa_be_leaf_iv_a0var(Ins), al_wrap((Fuel - 1)));
            false -> V
        end
    end.

%% Exact 64-bit `w & ~7` transfer for `l.fix.word`: Euclidean `floor8` matches two's-complement bit clearing on both
%% signed and unsigned bounds and sets `Z = true`.
xa_be_leaf_iv_mask8(A) ->
    xa_be_leaf_iv_norm(
        xa_be_leaf_iv_floor8(xa_be_leaf_iv_lo(A)),
        xa_be_leaf_iv_floor8(xa_be_leaf_iv_hi(A)),
        xa_be_leaf_iv_floor8(xa_be_leaf_iv_ulo(A)),
        xa_be_leaf_iv_floor8(xa_be_leaf_iv_uhi(A)),
        true
    ).

%% Canonical key of any SSA name by its type (val names use the val congruence).
xa_be_leaf_iv_ckey(Cfg, Nm) ->
    case (xa_be_leaf_iv_ty(Cfg, Nm) =:= "val") of
        true -> xa_be_leaf_iv_vkey(Cfg, Nm);
        false -> xa_be_leaf_iv_key(Cfg, Nm)
    end.

%% Stored base AV of key k (top when not yet computed).
xa_be_leaf_iv_base(St, K) ->
    Vals = maps:get("vals", St, nil),
    case maps:is_key(K, Vals) of
        true -> maps:get(K, Vals, nil);
        false -> xa_be_leaf_iv_top()
    end.

%% AV of operand o under refinement map env: immediates by their word, nil/val consts by their word.
xa_be_leaf_iv_opv_env(St, Env, O) ->
    case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'imm-i') andalso is_number(al_nth(1, O))) of
        true -> xa_be_leaf_iv_const(al_nth(1, O));
        false -> case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= var)) of
            true -> K = xa_be_leaf_iv_ckey(maps:get("cfg", St, nil), al_nth(1, O)),
            B = xa_be_leaf_iv_base(St, K),
            case (al_truthy(Env) andalso maps:is_key(K, Env)) of
                true -> xa_be_leaf_iv_meet(B, maps:get(K, Env, nil));
                false -> B
            end;
            false -> xa_be_leaf_iv_top()
        end
    end.

%% Stored refinement map at the entry of block b.
xa_be_leaf_iv_env(St, B) ->
    M = maps:get("env", St, nil),
    case maps:is_key(B, M) of
        true -> maps:get(B, M, nil);
        false -> #{}
    end.

%% AV of operand o used in block b (base value met with every refinement dominating b).
xa_be_leaf_iv_at(St, B, O) ->
    xa_be_leaf_iv_opv_env(St, xa_be_leaf_iv_env(St, B), O).

%% Operand type string (immediates are `i64`).
xa_be_leaf_iv_oty(Cfg, O) ->
    case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'imm-i')) of
        true -> "i64";
        false -> case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= var)) of
            true -> xa_be_leaf_iv_ty(Cfg, al_nth(1, O));
            false -> ""
        end
    end.

%% Meet one refinement into a refinement map.
xa_be_leaf_iv_env_add(Env, K, V) ->
    case maps:is_key(K, Env) of
        true -> al_put(Env, K, xa_be_leaf_iv_meet(maps:get(K, Env, nil), V));
        false -> al_put(Env, K, V)
    end.

%% Meet every entry of refinement map b into a (either may be 'bot).
xa_be_leaf_iv_env_merge(A, B) ->
    case ((A =:= bot) orelse (B =:= bot)) of
        true -> bot;
        false -> xa_be_leaf_iv_env_merge_ks(A, B, maps:keys(B))
    end.

xa_be_leaf_iv_env_merge_ks(A, B, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> A;
        false -> A1 = xa_be_leaf_iv_env_add(A, al_car(Ks), maps:get(al_car(Ks), B, nil)),
        case (maps:get(al_car(Ks), A1, nil) =:= bot) of
            true -> bot;
            false -> xa_be_leaf_iv_env_merge_ks(A1, B, al_cdr(Ks))
        end
    end.

%% Operand list of ins with a leading `(imm-type ...)` dropped.
xa_be_leaf_iv_vargs(Ins) ->
    A = xa_air_inst_args(Ins),
    case ((is_list(A) andalso A =/= []) andalso
        al_pairp(al_car(A)) andalso
        (al_car(al_car(A)) =:= 'imm-type')) of
        true -> al_cdr(A);
        false -> A
    end.

%% Abstract result of one instruction under env: a list of `('av key AV)` / `('bc name const)` facts.
xa_be_leaf_iv_inst_eval(St, Env, Ins) ->
    Cfg = maps:get("cfg", St, nil),
    Op = al_str(xa_air_inst_op(Ins)),
    Ds = xa_air_inst_dsts(Ins),
    D0 = case (is_list(Ds) andalso Ds =/= []) of
        true -> xa_air_v_dst_name(al_car(Ds));
        false -> nil
    end,
    Dty = case (is_list(Ds) andalso Ds =/= []) of
        true -> al_str(xa_air_v_dst_type(al_car(Ds)));
        false -> ""
    end,
    As = xa_be_leaf_iv_vargs(Ins),
    Oa = case (is_list(As) andalso As =/= []) of
        true -> al_car(As);
        false -> nil
    end,
    Ob = case ((is_list(As) andalso As =/= []) andalso al_pairp(al_cdr(As))) of
        true -> al_nth(1, As);
        false -> nil
    end,
    case (D0 =:= nil orelse D0 =:= []) of
        true -> nil;
        false -> case ((Op =:= "l.val.bits") orelse (Op =:= "h.refine")) of
            true -> nil;
            false -> case (Op =:= "l.fix.word") of
                true -> A = xa_be_leaf_iv_opv_env(St, Env, Oa),
                M = xa_be_leaf_iv_mask8(A),
                T0 = xa_be_x64_attr_flag_p(xa_air_inst_attrs(Ins), "tag0"),
                [
                    [
                        av,
                        D0,
                        case (al_truthy(T0) andalso (not al_truthy(xa_be_leaf_iv_z(A)))) of
                            true -> xa_be_leaf_iv_join(A, M);
                            false -> M
                        end
                    ]
                ];
                false -> case ((Op =:= "l.add.ovf") orelse (Op =:= "l.sub.ovf") orelse (Op =:= "l.mul.ovf")) of
                    true -> A_1 = xa_be_leaf_iv_opv_env(St, Env, Oa),
                    B = xa_be_leaf_iv_opv_env(St, Env, Ob),
                    case (al_pairp(al_cdr(Ds)) andalso
                        (xa_be_leaf_iv_oty(Cfg, Oa) =:= "i64") andalso
                        (xa_be_leaf_iv_oty(Cfg, Ob) =:= "i64")) of
                        true ->
                            [
                                [av, D0, xa_be_leaf_iv_ovf_val(Op, A_1, B)],
                                [
                                    bc,
                                    xa_air_v_dst_name(al_nth(1, Ds)),
                                    case al_truthy(xa_be_leaf_iv_ovf_fits_p(Op, A_1, B)) of
                                        true -> '$alien:sym:false';
                                        false -> nil
                                    end
                                ]
                            ];
                        false -> [[av, D0, xa_be_leaf_iv_top()]]
                    end;
                    false -> case (Dty =:= "b1") of
                        true -> case (al_truthy(xa_be_leaf_iv_cmp_op_p(Op)) andalso
                            (xa_be_leaf_iv_oty(Cfg, Oa) =:= "i64") andalso
                            (xa_be_leaf_iv_oty(Cfg, Ob) =:= "i64")) of
                            true ->
                                [
                                    [
                                        bc,
                                        D0,
                                        xa_be_leaf_iv_cmp_eval(Op, xa_be_leaf_iv_opv_env(St, Env, Oa), xa_be_leaf_iv_opv_env(St, Env, Ob))
                                    ]
                                ];
                            false -> [[bc, D0, nil]]
                        end;
                        false -> case (Op =:= "h.const") of
                            true -> [[av, D0, xa_be_leaf_iv_hconst(Oa, Dty)]];
                            false -> case ((Op =:= "l.select") andalso (not ((Dty =:= "i64") orelse (Dty =:= "val")))) of
                                true -> [[av, D0, xa_be_leaf_iv_top()]];
                                false -> case (Op =:= "l.select") of
                                    true -> C = xa_be_leaf_iv_b1_of(St, Oa),
                                    case (C =:= '$alien:sym:true') of
                                        true -> [[av, D0, xa_be_leaf_iv_opv_env(St, Env, Ob)]];
                                        false -> case (C =:= '$alien:sym:false') of
                                            true -> [[av, D0, xa_be_leaf_iv_opv_env(St, Env, al_nth(2, As))]];
                                            false -> [[av, D0, xa_be_leaf_iv_select_eval(St, Env, Cfg, Oa, Ob, al_nth(2, As))]]
                                        end
                                    end;
                                    false -> case ((Op =:= "l.zext") andalso (Dty =:= "i64") andalso (xa_be_leaf_iv_oty(Cfg, Oa) =:= "b1")) of
                                        true -> C_1 = xa_be_leaf_iv_b1_of(St, Oa),
                                        [
                                            [
                                                av,
                                                D0,
                                                case (C_1 =:= '$alien:sym:true') of
                                                    true -> xa_be_leaf_iv_const(1);
                                                    false -> case (C_1 =:= '$alien:sym:false') of
                                                        true -> xa_be_leaf_iv_const(0);
                                                        false -> xa_be_leaf_iv_norm(0, 1, 0, 1, nil)
                                                    end
                                                end
                                            ]
                                        ];
                                        false -> case (Dty =:= "i64") of
                                            true -> Va = xa_be_leaf_iv_opv_env(St, Env, Oa),
                                            Vb = case (Ob =:= nil orelse Ob =:= []) of
                                                true -> nil;
                                                false -> xa_be_leaf_iv_opv_env(St, Env, Ob)
                                            end,
                                            R0 = xa_be_leaf_iv_xfer(Op, Va, Vb, Oa, Ob, xa_be_leaf_iv_oty(Cfg, Oa)),
                                            Gm = case (Op =:= "l.sub") of
                                                true -> xa_be_leaf_iv_gm_rem(Cfg, Oa, Ob, Va);
                                                false -> nil
                                            end,
                                            Mr = case (Op =:= "l.sub") of
                                                true -> xa_be_leaf_iv_mask_rem(Cfg, Oa, Ob, Va);
                                                false -> nil
                                            end,
                                            Md = case (Op =:= "l.add") of
                                                true -> xa_be_leaf_iv_mid(St, Env, Cfg, Oa, Ob);
                                                false -> nil
                                            end,
                                            Sr = case ((Op =:= "l.add") orelse (Op =:= "l.sub")) of
                                                true -> xa_be_leaf_iv_sr_lin(St, Env, Cfg, (Op =:= "l.sub"), Oa, Ob);
                                                false -> nil
                                            end,
                                            R1 = case al_truthy(Gm) of
                                                true -> xa_be_leaf_iv_meet(R0, Gm);
                                                false -> R0
                                            end,
                                            R2 = case al_truthy(Mr) of
                                                true -> xa_be_leaf_iv_meet(R1, Mr);
                                                false -> R1
                                            end,
                                            R3 = case al_truthy(Md) of
                                                true -> xa_be_leaf_iv_meet(R2, Md);
                                                false -> R2
                                            end,
                                            [
                                                [
                                                    av,
                                                    D0,
                                                    case al_truthy(Sr) of
                                                        true -> xa_be_leaf_iv_meet(R3, Sr);
                                                        false -> R3
                                                    end
                                                ]
                                            ];
                                            false -> [[av, D0, xa_be_leaf_iv_top()]]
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

%% Decompose operand o as `(base-var-op . scale)` for strength-reduced `(l.shl x (imm-i k))` (`1 <= k <= 62`) or `x` (`scale = 1`).
xa_be_leaf_iv_shl_factor(Cfg, O) ->
    case (not ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= var))) of
        true -> nil;
        false ->
            Si = xa_be_leaf_iv_def(Cfg, al_nth(1, O)),
            Sas = case (al_truthy(Si) andalso (al_str(xa_air_inst_op(Si)) =:= "l.shl")) of
                true -> xa_air_inst_args(Si);
                false -> nil
            end,
            K = case ((is_list(Sas) andalso Sas =/= []) andalso
                al_pairp(al_cdr(Sas)) andalso
                al_pairp(al_car(Sas)) andalso
                (al_car(al_car(Sas)) =:= var)) of
                true -> xa_be_leaf_iv_shcnt(al_nth(1, Sas));
                false -> nil
            end,
            case ((not (K =:= nil orelse K =:= [])) andalso (K >= 1) andalso (K =< 62)) of
                true -> al_cons(al_car(Sas), xa_be_leaf_iv_pow2(K));
                false -> al_cons(O, 1)
            end
    end.

%% Strength-reduced linear combination `(l.sub|l.add (l.shl x k1) (l.shl x k2))` / `(l.sub|l.add (l.shl x k) x)` / `(l.sub x x)`
%% on the same canonical `vb-m` base key `x`: in Z / 2^64 Z, `(ca * x mod 2^64) +/- (cb * x mod 2^64) == ((ca +/- cb) * x) mod 2^64`,
%% yielding exact signed and unsigned bounds whenever the combined product `c * x` does not wrap 64-bit bounds.
xa_be_leaf_iv_sr_lin(St, Env, Cfg, SubP, Oa, Ob) ->
    Fa = xa_be_leaf_iv_shl_factor(Cfg, Oa),
    Fb = xa_be_leaf_iv_shl_factor(Cfg, Ob),
    case (not (al_truthy(Fa) andalso
        al_truthy(Fb) andalso
        (xa_be_leaf_iv_ckey(Cfg, al_nth(1, al_car(Fa))) =:= xa_be_leaf_iv_ckey(Cfg, al_nth(1, al_car(Fb)))))) of
        true -> nil;
        false ->
            C = case al_truthy(SubP) of
                true -> (al_cdr(Fa) - al_cdr(Fb));
                false -> (al_cdr(Fa) + al_cdr(Fb))
            end,
            case (C =< 0) of
                true -> nil;
                false ->
                    Vx = xa_be_leaf_iv_opv_env(St, Env, al_car(Fa)),
                    Z = case xa_be_leaf_iv_z(Vx) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (al_mod(C, 8) == 0)
                    end,
                    Sv = xa_be_leaf_iv_sv(true, (xa_be_leaf_iv_lo(Vx) * C), (xa_be_leaf_iv_hi(Vx) * C), Z),
                    xa_be_leaf_iv_su(Sv, true, (xa_be_leaf_iv_ulo(Vx) * C), (xa_be_leaf_iv_uhi(Vx) * C), Z)
            end
    end.

%% Path-sensitive `l.select c x y`: when `c` is defined by an `i64` compare `(op a b)`, refine `env` for the true and
%% false arms and re-evaluate `x` under `et` and `y` under `ef` (including up to 3 hops of pure local `l.sar`/`l.sub`/
%% `l.add`/`l.fix.word` expressions so `(select (x >= 2^31) (x - 2^32) x)` and `(select (r < n) r 0)` keep exact bounds).
xa_be_leaf_iv_select_eval(St, Env, Cfg, Oc, Ox, Oy) ->
    Cv = case ((is_list(Oc) andalso Oc =/= []) andalso (al_car(Oc) =:= var)) of
        true -> al_nth(1, Oc);
        false -> nil
    end,
    Ci = case al_truthy(Cv) of
        true -> xa_be_leaf_iv_def(Cfg, Cv);
        false -> nil
    end,
    Cop = case al_truthy(Ci) of
        true -> al_str(xa_air_inst_op(Ci));
        false -> ""
    end,
    Cas = case al_truthy(Ci) of
        true -> xa_be_leaf_iv_vargs(Ci);
        false -> nil
    end,
    CmpP = case al_truthy(Ci) of
        true ->
            case al_truthy(xa_be_leaf_iv_cmp_op_p(Cop)) of
                true ->
                    ((is_list(Cas) andalso Cas =/= []) andalso
                        al_pairp(al_cdr(Cas)) andalso
                        (xa_be_leaf_iv_oty(Cfg, al_car(Cas)) =:= "i64") andalso
                        (xa_be_leaf_iv_oty(Cfg, al_nth(1, Cas)) =:= "i64"));
                false -> nil
            end;
        false -> nil
    end,
    case (not al_truthy(CmpP)) of
        true -> xa_be_leaf_iv_join(xa_be_leaf_iv_opv_env(St, Env, Ox), xa_be_leaf_iv_opv_env(St, Env, Oy));
        false ->
            Xv = xa_be_leaf_iv_opv_env(St, Env, al_car(Cas)),
            Yv = xa_be_leaf_iv_opv_env(St, Env, al_nth(1, Cas)),
            Rt = case ((Xv =:= bot) orelse (Yv =:= bot)) of
                true -> bot;
                false -> xa_be_leaf_iv_rf_map(St, Env, Cfg, Cas, xa_be_leaf_iv_refine(Cop, Xv, Yv, true))
            end,
            Rf = case ((Xv =:= bot) orelse (Yv =:= bot)) of
                true -> bot;
                false -> xa_be_leaf_iv_rf_map(St, Env, Cfg, Cas, xa_be_leaf_iv_refine(Cop, Xv, Yv, nil))
            end,
            Et = case (Rt =:= bot) of
                true -> bot;
                false -> xa_be_leaf_iv_env_merge(Env, Rt)
            end,
            Ef = case (Rf =:= bot) of
                true -> bot;
                false -> xa_be_leaf_iv_env_merge(Env, Rf)
            end,
            Vx = case (Et =:= bot) of
                true -> bot;
                false -> xa_be_leaf_iv_sel_op(St, Et, Cfg, Ox, 3)
            end,
            Vy = case (Ef =:= bot) of
                true -> bot;
                false -> xa_be_leaf_iv_sel_op(St, Ef, Cfg, Oy, 3)
            end,
            case (Vx =:= bot) of
                true -> case (Vy =:= bot) of
                    true -> xa_be_leaf_iv_top();
                    false -> Vy
                end;
                false -> case (Vy =:= bot) of
                    true -> Vx;
                    false -> xa_be_leaf_iv_join(Vx, Vy)
                end
            end
    end.

xa_be_leaf_iv_sel_op(St, Env, Cfg, O, Fuel) ->
    Base = xa_be_leaf_iv_opv_env(St, Env, O),
    case ((Base =:= bot) orelse
        (Fuel =< 0) orelse
        (not ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= var)))) of
        true -> Base;
        false ->
            R = xa_be_leaf_iv_sel_op_step(St, Env, Cfg, xa_be_leaf_iv_ckey(Cfg, al_nth(1, O)), al_wrap((Fuel - 1))),
            case al_truthy(R) of
                true -> xa_be_leaf_iv_meet(Base, R);
                false -> Base
            end
    end.

xa_be_leaf_iv_sel_op_step(St, Env, Cfg, K, Fuel) ->
    Ins = xa_be_leaf_iv_def(Cfg, K),
    Op = case al_truthy(Ins) of
        true -> al_str(xa_air_inst_op(Ins));
        false -> ""
    end,
    As = case al_truthy(Ins) of
        true -> xa_be_leaf_iv_vargs(Ins);
        false -> nil
    end,
    case ((Op =:= "l.fix.word") andalso (is_list(As) andalso As =/= [])) of
        true -> A = xa_be_leaf_iv_sel_op(St, Env, Cfg, al_car(As), Fuel),
        case (A =:= bot) of
            true -> bot;
            false ->
                M = xa_be_leaf_iv_mask8(A),
                T0 = xa_be_x64_attr_flag_p(xa_air_inst_attrs(Ins), "tag0"),
                case (al_truthy(T0) andalso (not al_truthy(xa_be_leaf_iv_z(A)))) of
                    true -> xa_be_leaf_iv_join(A, M);
                    false -> M
                end
        end;
        false -> case (((Op =:= "l.sar") orelse (Op =:= "l.shr") orelse (Op =:= "l.shl")) andalso
            (is_list(As) andalso As =/= []) andalso
            al_pairp(al_cdr(As))) of
            true -> A_1 = xa_be_leaf_iv_sel_op(St, Env, Cfg, al_car(As), Fuel),
            case (A_1 =:= bot) of
                true -> bot;
                false -> xa_be_leaf_iv_shift(Op, A_1, al_nth(1, As))
            end;
            false -> case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                (is_list(As) andalso As =/= []) andalso
                al_pairp(al_cdr(As))) of
                true -> A_2 = xa_be_leaf_iv_sel_op(St, Env, Cfg, al_car(As), Fuel),
                B = xa_be_leaf_iv_sel_op(St, Env, Cfg, al_nth(1, As), Fuel),
                case ((A_2 =:= bot) orelse (B =:= bot)) of
                    true -> bot;
                    false -> xa_be_leaf_iv_addsub((Op =:= "l.sub"), A_2, B)
                end;
                false -> nil
            end
        end
    end.

%% Verify exact Granlund-Montgomery constant-divisor unsigned remainder `x - q * d` (from `-O2` strength reduction of
%% `l.urem` by constant d >= 2): checks exact arbitrary-precision bounds proving `q == floor(x / d)` for every unsigned
%% word x <= uhi(x) (this analysis's own bound, so bounded-dividend magics from `xa-air-opt-kd-div-rw` qualify),
%% returning `U = [0, min(uhi(x), d - 1)]`, or nil when the shape or inequality does not hold.
xa_be_leaf_iv_gm_rem(Cfg, Oa, Ob, Va) ->
    Xk = case ((is_list(Oa) andalso Oa =/= []) andalso (al_car(Oa) =:= var)) of
        true -> xa_be_leaf_iv_ckey(Cfg, al_nth(1, Oa));
        false -> nil
    end,
    Qdi = case (al_truthy(Xk) andalso (is_list(Ob) andalso Ob =/= []) andalso (al_car(Ob) =:= var)) of
        true -> xa_be_leaf_iv_def(Cfg, al_nth(1, Ob));
        false -> nil
    end,
    Dw = xa_be_leaf_iv_gm_qd(Cfg, Qdi),
    Q = case (al_truthy(Dw) andalso
        (al_cdr(Dw) >= 2) andalso
        al_pairp(al_car(Dw)) andalso
        (al_car(al_car(Dw)) =:= var)) of
        true -> al_nth(1, al_car(Dw));
        false -> nil
    end,
    D = case al_truthy(Q) of
        true -> al_cdr(Dw);
        false -> nil
    end,
    case (al_truthy(Q) andalso
        al_truthy(xa_be_leaf_iv_gm_q_ok_p(
            Cfg,
            Q,
            Xk,
            D,
            case (is_tuple(Va) andalso element(1, Va) =:= al_vec) of
                true -> xa_be_leaf_iv_uhi(Va);
                false -> nil
            end
        ))) of
        true ->
            xa_be_leaf_iv_norm(
                xa_be_leaf_iv_smin(),
                xa_be_leaf_iv_smax(),
                0,
                xa_be_leaf_iv_min(xa_be_leaf_iv_uhi(Va), (D - 1)),
                nil
            );
        false -> nil
    end.

%% `(q-op . d)` when instruction `qdi` computes `q * d` (mod 2^64) for a constant d: `(l.mul q d)` (either order), or
%% the strength-reduced `(l.add (l.shl q k) q)` (d = 2^k + 1, either add order) or `(l.sub (l.shl q k) q)` (d = 2^k - 1).
%% Every matched product instruction must have one full-width `i64` destination (a narrow one would wrap).
xa_be_leaf_iv_gm_qd(Cfg, Qdi) ->
    Op = case al_truthy(Qdi) of
        true -> al_str(xa_air_inst_op(Qdi));
        false -> ""
    end,
    As = case al_truthy(Qdi) of
        true -> xa_air_inst_args(Qdi);
        false -> nil
    end,
    case (not ((is_list(As) andalso As =/= []) andalso
        al_pairp(al_cdr(As)) andalso
        al_truthy(xa_be_leaf_iv_gm_i64_dst_p(Qdi)))) of
        true -> nil;
        false -> case (Op =:= "l.mul") of
            true -> case al_truthy(xa_be_leaf_iv_immw(al_nth(1, As))) of
                true -> al_cons(al_car(As), al_cdr(xa_be_leaf_iv_immw(al_nth(1, As))));
                false -> case al_truthy(xa_be_leaf_iv_immw(al_car(As))) of
                    true -> al_cons(al_nth(1, As), al_cdr(xa_be_leaf_iv_immw(al_car(As))));
                    false -> nil
                end
            end;
            false -> case (Op =:= "l.sub") of
                true -> xa_be_leaf_iv_gm_shq(Cfg, al_car(As), al_nth(1, As), true);
                false -> case (Op =:= "l.add") of
                    true -> R = xa_be_leaf_iv_gm_shq(Cfg, al_car(As), al_nth(1, As), nil),
                    case al_truthy(R) of
                        true -> R;
                        false -> xa_be_leaf_iv_gm_shq(Cfg, al_nth(1, As), al_car(As), nil)
                    end;
                    false -> nil
                end
            end
        end
    end.

%% `(qop . 2^k -/+ 1)` when `sop` names `(l.shl q (imm k))` for the same SSA variable q as `qop` and 1 <= k <= 62.
xa_be_leaf_iv_gm_shq(Cfg, Sop, Qop, SubP) ->
    Si = case ((is_list(Sop) andalso Sop =/= []) andalso (al_car(Sop) =:= var)) of
        true -> xa_be_leaf_iv_def(Cfg, al_nth(1, Sop));
        false -> nil
    end,
    Sas = case (al_truthy(Si) andalso
        (al_str(xa_air_inst_op(Si)) =:= "l.shl") andalso
        al_truthy(xa_be_leaf_iv_gm_i64_dst_p(Si))) of
        true -> xa_air_inst_args(Si);
        false -> nil
    end,
    K = case ((is_list(Sas) andalso Sas =/= []) andalso al_pairp(al_cdr(Sas))) of
        true -> xa_be_leaf_iv_shcnt(al_nth(1, Sas));
        false -> nil
    end,
    case (al_truthy(K) andalso
        (K >= 1) andalso
        (K =< 62) andalso
        (is_list(Qop) andalso Qop =/= []) andalso
        (al_car(Qop) =:= var) andalso
        al_pairp(al_car(Sas)) andalso
        (al_car(al_car(Sas)) =:= var) andalso
        (al_nth(1, al_car(Sas)) =:= al_nth(1, Qop))) of
        true ->
            al_cons(Qop, case al_truthy(SubP) of
    true -> (xa_be_leaf_iv_pow2(K) - 1);
    false -> (xa_be_leaf_iv_pow2(K) + 1)
end);
        false -> nil
    end.

%% True when instruction `i` has exactly one destination and its type is `i64`.
xa_be_leaf_iv_gm_i64_dst_p(I) ->
    Ds = xa_air_inst_dsts(I),
    ((is_list(Ds) andalso Ds =/= []) andalso
        al_null(al_cdr(Ds)) andalso
        (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "i64")).

%% True when SSA name q computes exact `floor(x / d)` for every u64 word x <= xhi by either the simple
%% `(umulh x m) >> sh` or add-shift `(t1 + ((x - t1) >> 1)) >> sh` Granlund-Montgomery sequence, every step `i64`.
xa_be_leaf_iv_gm_q_ok_p(Cfg, Q, Xk, D, Xhi) ->
    Qi = xa_be_leaf_iv_def(Cfg, Q),
    Qop = case al_truthy(Qi) of
        true -> al_str(xa_air_inst_op(Qi));
        false -> ""
    end,
    Qas = case al_truthy(Qi) of
        true -> xa_air_inst_args(Qi);
        false -> nil
    end,
    Sh = case ((Qop =:= "l.shr") andalso
        (is_list(Qas) andalso Qas =/= []) andalso
        al_pairp(al_cdr(Qas)) andalso
        al_pairp(al_car(Qas)) andalso
        (al_car(al_car(Qas)) =:= var)) of
        true -> xa_be_leaf_iv_shcnt(al_nth(1, Qas));
        false -> nil
    end,
    ShOk = case (Sh =:= nil orelse Sh =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_be_leaf_iv_gm_i64_dst_p(Qi)
    end,
    Src = case (not (Sh =:= nil orelse Sh =:= [])) of
        true -> al_nth(1, al_car(Qas));
        false -> Q
    end,
    Shn = case (not (Sh =:= nil orelse Sh =:= [])) of
        true -> Sh;
        false -> 0
    end,
    M1 = xa_be_leaf_iv_gm_umulh(Cfg, Src, Xk),
    M2 = case al_truthy(M1) of
        true -> nil;
        false -> xa_be_leaf_iv_gm_addsh(Cfg, Src, Xk)
    end,
    case (not al_truthy(ShOk)) of
        true -> nil;
        false -> case (not (M1 =:= nil orelse M1 =:= [])) of
            true -> xa_be_leaf_iv_gm_ineq(M1, xa_be_leaf_iv_pow2(al_wrap((64 + Shn))), D, Xhi);
            false -> case (not (M2 =:= nil orelse M2 =:= [])) of
                true -> xa_be_leaf_iv_gm_ineq((xa_be_leaf_iv_p64() + M2), xa_be_leaf_iv_pow2(al_wrap((65 + Shn))), D, Xhi);
                false -> nil
            end
        end
    end.

%% Exact GM inequality for effective multiplier M and power P: `M * d >= P` and `kmax * (M * d - P) + (d - 1) * M < P`
%% with kmax = floor(min(xhi, 2^64 - 1) / d) for dividends x <= xhi (x = k*d + r, k <= kmax, r <= d - 1).
xa_be_leaf_iv_gm_ineq(M, P, D, Xhi) ->
    Md = (M * D),
    Xm = case (is_number(Xhi) andalso (Xhi >= 0) andalso (Xhi < xa_be_leaf_iv_umax())) of
        true -> Xhi;
        false -> xa_be_leaf_iv_umax()
    end,
    ((Md >= P) andalso (((xa_be_leaf_iv_fdiv(Xm, D) * (Md - P)) + ((D - 1) * M)) < P)).

%% Match `src = (l.umulh x (imm-i m))` (either operand order) for key xk, returning unsigned m or nil.
xa_be_leaf_iv_gm_umulh(Cfg, Src, Xk) ->
    I = xa_be_leaf_iv_def(Cfg, Src),
    As = case (al_truthy(I) andalso
        (al_str(xa_air_inst_op(I)) =:= "l.umulh") andalso
        al_truthy(xa_be_leaf_iv_gm_i64_dst_p(I))) of
        true -> xa_air_inst_args(I);
        false -> nil
    end,
    case (not ((is_list(As) andalso As =/= []) andalso al_pairp(al_cdr(As)))) of
        true -> nil;
        false -> case (al_pairp(al_car(As)) andalso
            (al_car(al_car(As)) =:= var) andalso
            (xa_be_leaf_iv_ckey(Cfg, al_nth(1, al_car(As))) =:= Xk) andalso
            al_truthy(xa_be_leaf_iv_immw(al_nth(1, As)))) of
            true -> al_cdr(xa_be_leaf_iv_immw(al_nth(1, As)));
            false -> case (al_pairp(al_nth(1, As)) andalso
                (al_car(al_nth(1, As)) =:= var) andalso
                (xa_be_leaf_iv_ckey(Cfg, al_nth(1, al_nth(1, As))) =:= Xk) andalso
                al_truthy(xa_be_leaf_iv_immw(al_car(As)))) of
                true -> al_cdr(xa_be_leaf_iv_immw(al_car(As)));
                false -> nil
            end
        end
    end.

%% Match `src = (l.add t1 (l.shr (l.sub x t1) (i 1)))` (either add order) where `t1 = (l.umulh x m)`, returning m or nil.
xa_be_leaf_iv_gm_addsh(Cfg, Src, Xk) ->
    I = xa_be_leaf_iv_def(Cfg, Src),
    As = case (al_truthy(I) andalso
        (al_str(xa_air_inst_op(I)) =:= "l.add") andalso
        al_truthy(xa_be_leaf_iv_gm_i64_dst_p(I))) of
        true -> xa_air_inst_args(I);
        false -> nil
    end,
    case ((is_list(As) andalso As =/= []) andalso
        al_pairp(al_cdr(As)) andalso
        al_pairp(al_car(As)) andalso
        (al_car(al_car(As)) =:= var) andalso
        al_pairp(al_nth(1, As)) andalso
        (al_car(al_nth(1, As)) =:= var)) of
        true ->
            A = xa_be_leaf_iv_gm_addsh1(Cfg, al_nth(1, al_car(As)), al_nth(1, al_nth(1, As)), Xk),
            case al_truthy(A) of
                true -> A;
                false -> xa_be_leaf_iv_gm_addsh1(Cfg, al_nth(1, al_nth(1, As)), al_nth(1, al_car(As)), Xk)
            end;
        false -> nil
    end.

xa_be_leaf_iv_gm_addsh1(Cfg, T1, T3, Xk) ->
    M = xa_be_leaf_iv_gm_umulh(Cfg, T1, Xk),
    I3 = case al_truthy(M) of
        true -> xa_be_leaf_iv_def(Cfg, T3);
        false -> nil
    end,
    A3 = case (al_truthy(I3) andalso
        (al_str(xa_air_inst_op(I3)) =:= "l.shr") andalso
        al_truthy(xa_be_leaf_iv_gm_i64_dst_p(I3))) of
        true -> xa_air_inst_args(I3);
        false -> nil
    end,
    T2 = case ((is_list(A3) andalso A3 =/= []) andalso
        al_pairp(al_cdr(A3)) andalso
        al_pairp(al_car(A3)) andalso
        (al_car(al_car(A3)) =:= var) andalso
        (xa_be_leaf_iv_shcnt(al_nth(1, A3)) =:= 1)) of
        true -> al_nth(1, al_car(A3));
        false -> nil
    end,
    I2 = case al_truthy(T2) of
        true -> xa_be_leaf_iv_def(Cfg, T2);
        false -> nil
    end,
    A2 = case (al_truthy(I2) andalso
        (al_str(xa_air_inst_op(I2)) =:= "l.sub") andalso
        al_truthy(xa_be_leaf_iv_gm_i64_dst_p(I2))) of
        true -> xa_air_inst_args(I2);
        false -> nil
    end,
    case ((is_list(A2) andalso A2 =/= []) andalso
        al_pairp(al_cdr(A2)) andalso
        al_pairp(al_car(A2)) andalso
        (al_car(al_car(A2)) =:= var) andalso
        (xa_be_leaf_iv_ckey(Cfg, al_nth(1, al_car(A2))) =:= Xk) andalso
        al_pairp(al_nth(1, A2)) andalso
        (al_car(al_nth(1, A2)) =:= var) andalso
        (al_nth(1, al_nth(1, A2)) =:= T1)) of
        true -> M;
        false -> nil
    end.

%% Unwrap single-source non-entry block parameters and `l.val.bits`/`h.refine` congruence (up to `fuel` hops).
xa_be_leaf_iv_ssrc(Cfg, Nm, Fuel) ->
    K = xa_be_leaf_iv_ckey(Cfg, Nm),
    case (Fuel =< 0) of
        true -> K;
        false ->
            Pb = maps:get("pblk", Cfg, nil),
            B = case maps:is_key(K, Pb) of
                true -> maps:get(K, Pb, nil);
                false -> nil
            end,
            case ((B =:= nil orelse B =:= []) orelse (B =:= 0)) of
                true -> K;
                false ->
                    Ps = xa_air_blk_params(xa_air_v_blk_at(maps:get("blks", Cfg, nil), B)),
                    J = xa_be_leaf_iv_pidx_name(Ps, K, 0),
                    Src = case al_truthy(J) of
                        true -> xa_be_leaf_iv_single_edge_var(xa_be_leaf_iv_preds(Cfg, B), J, nil);
                        false -> nil
                    end,
                    case (al_truthy(Src) andalso (not (Src =:= K))) of
                        true -> xa_be_leaf_iv_ssrc(Cfg, Src, al_wrap((Fuel - 1)));
                        false -> K
                    end
            end
    end.

xa_be_leaf_iv_pidx_name(Ps, Nm, J) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (xa_air_v_param_name(al_car(Ps)) =:= Nm) of
            true -> J;
            false -> xa_be_leaf_iv_pidx_name(al_cdr(Ps), Nm, al_wrap((J + 1)))
        end
    end.

xa_be_leaf_iv_single_edge_var(Pr, J, Acc) ->
    case (Pr =:= nil orelse Pr =:= []) of
        true -> Acc;
        false ->
            A = al_nth(J, al_nth(2, al_car(Pr))),
            Vn = case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= var)) of
                true -> al_nth(1, A);
                false -> nil
            end,
            case (al_truthy(Vn) andalso ((Acc =:= nil orelse Acc =:= []) orelse (Vn =:= Acc))) of
                true -> xa_be_leaf_iv_single_edge_var(al_cdr(Pr), J, Vn);
                false -> nil
            end
    end.

%% Non-negative mask remainder `x - (x & m)` when `lo(x) >= 0`: since `0 <= (x & m) <= x` for every 64-bit mask `m`,
%% `0 <= x - (x & m) <= x` (preserving `Z` when `x` and `m` preserve low 3 zero bits, and capping `hi <= (-m) - 1`
%% when `m < 0` is `-2^k`, e.g. `m = -8` or `m = -64`). Follows single-source block parameters and `l.fix.word`.
xa_be_leaf_iv_mask_rem(Cfg, Oa, Ob, Va) ->
    case (not ((xa_be_leaf_iv_lo(Va) >= 0) andalso
        (is_list(Oa) andalso Oa =/= []) andalso
        (al_car(Oa) =:= var) andalso
        (is_list(Ob) andalso Ob =/= []) andalso
        (al_car(Ob) =:= var))) of
        true -> nil;
        false ->
            Xk = xa_be_leaf_iv_ssrc(Cfg, al_nth(1, Oa), 8),
            Bk0 = xa_be_leaf_iv_ssrc(Cfg, al_nth(1, Ob), 8),
            Bi0 = xa_be_leaf_iv_def(Cfg, Bk0),
            FwP = case al_truthy(Bi0) of
                true ->
                    case (al_str(xa_air_inst_op(Bi0)) =:= "l.fix.word") of
                        true ->
                            xa_be_leaf_iv_a0var(Bi0);
                        false -> nil
                    end;
                false -> nil
            end,
            Bk = case al_truthy(FwP) of
                true -> xa_be_leaf_iv_ssrc(Cfg, xa_be_leaf_iv_a0var(Bi0), 4);
                false -> Bk0
            end,
            Bi = xa_be_leaf_iv_def(Cfg, Bk),
            Bas = case (al_truthy(Bi) andalso (al_str(xa_air_inst_op(Bi)) =:= "l.and")) of
                true -> xa_air_inst_args(Bi);
                false -> nil
            end,
            Mw0 = case ((is_list(Bas) andalso Bas =/= []) andalso al_pairp(al_cdr(Bas))) of
                true ->
                    case (al_pairp(al_car(Bas)) andalso
                        (al_car(al_car(Bas)) =:= var) andalso
                        (xa_be_leaf_iv_ssrc(Cfg, al_nth(1, al_car(Bas)), 8) =:= Xk) andalso
                        al_truthy(xa_be_leaf_iv_immw(al_nth(1, Bas)))) of
                        true -> al_car(xa_be_leaf_iv_immw(al_nth(1, Bas)));
                        false -> case (al_pairp(al_nth(1, Bas)) andalso
                            (al_car(al_nth(1, Bas)) =:= var) andalso
                            (xa_be_leaf_iv_ssrc(Cfg, al_nth(1, al_nth(1, Bas)), 8) =:= Xk) andalso
                            al_truthy(xa_be_leaf_iv_immw(al_car(Bas)))) of
                            true -> al_car(xa_be_leaf_iv_immw(al_car(Bas)));
                            false -> nil
                        end
                    end;
                false -> nil
            end,
            Mw = case (Mw0 =:= nil orelse Mw0 =:= []) of
                true -> nil;
                false -> case al_truthy(FwP) of
                    true -> xa_be_leaf_iv_floor8(Mw0);
                    false -> Mw0
                end
            end,
            case (Mw =:= nil orelse Mw =:= []) of
                true -> nil;
                false ->
                    NegP = ((Mw < 0) andalso (Mw > xa_be_leaf_iv_smin())),
                    P = case al_truthy(NegP) of
                        true -> (0 - Mw);
                        false -> 0
                    end,
                    Pow2P = case al_truthy(NegP) of
                        true ->
                            ((P > 0) andalso (xa_be_leaf_iv_bcm((P - 1), 0) == (P - 1)));
                        false -> nil
                    end,
                    Hi = case al_truthy(Pow2P) of
                        true -> xa_be_leaf_iv_min(xa_be_leaf_iv_hi(Va), (P - 1));
                        false -> xa_be_leaf_iv_hi(Va)
                    end,
                    xa_be_leaf_iv_sv(
                        true,
                        0,
                        Hi,
                        case al_truthy(xa_be_leaf_iv_z(Va)) of true -> (al_mod(Mw, 8) == 0); false -> nil end
                    )
            end
    end.

%% Binary-search midpoint convexity bound for `a + ((b - a) >>_arith k)`, `a + (((b - a) >>_arith k) & -8)`, or
%% `a + (((b - a) >>_arith k0) << 3)` (either operand order, `1 <= k <= 63`, `k0 > 3`): when `b - a` cannot overflow
%% signed 64-bit, the result stays within `[min(lo(a), lo(b)), max(hi(a), hi(b) - step)]` where `step = 8` for masked
%% or `<< 3` tag-0 words (`Z(a) && Z(b)`) and `1` otherwise (proven for both `a < b` and `a >= b`). Returns AV or nil.
xa_be_leaf_iv_mid(St, Env, Cfg, Oa, Ob) ->
    R = xa_be_leaf_iv_mid1(St, Env, Cfg, Oa, Ob),
    case al_truthy(R) of
        true -> R;
        false -> xa_be_leaf_iv_mid1(St, Env, Cfg, Ob, Oa)
    end.

xa_be_leaf_iv_mid1(St, Env, Cfg, Oa, Om) ->
    case (not ((is_list(Oa) andalso Oa =/= []) andalso
        (al_car(Oa) =:= var) andalso
        (is_list(Om) andalso Om =/= []) andalso
        (al_car(Om) =:= var))) of
        true -> nil;
        false ->
            Ak = xa_be_leaf_iv_ckey(Cfg, al_nth(1, Oa)),
            Mi = xa_be_leaf_iv_def(Cfg, al_nth(1, Om)),
            Mop = case al_truthy(Mi) of
                true -> al_str(xa_air_inst_op(Mi));
                false -> ""
            end,
            Mas = case al_truthy(Mi) of
                true -> xa_air_inst_args(Mi);
                false -> nil
            end,
            M8P = case (Mop =:= "l.and") of
                true ->
                    case (is_list(Mas) andalso Mas =/= []) of
                        true ->
                            case al_pairp(al_cdr(Mas)) of
                                true ->
                                    case case al_pairp(al_car(Mas)) of
                                        true ->
                                            case (al_car(al_car(Mas)) =:= var) of
                                                true ->
                                                    case al_truthy(xa_be_leaf_iv_immw(al_nth(1, Mas))) of
                                                        true ->
                                                            (al_car(xa_be_leaf_iv_immw(al_nth(1, Mas))) == -8);
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case al_pairp(al_nth(1, Mas)) of
                                                true ->
                                                    case (al_car(al_nth(1, Mas)) =:= var) of
                                                        true ->
                                                            case al_truthy(xa_be_leaf_iv_immw(al_car(Mas))) of
                                                                true ->
                                                                    (al_car(xa_be_leaf_iv_immw(al_car(Mas))) == -8);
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
            ShS = case ((Mop =:= "l.shl") andalso
                (is_list(Mas) andalso Mas =/= []) andalso
                al_pairp(al_cdr(Mas)) andalso
                al_pairp(al_car(Mas)) andalso
                (al_car(al_car(Mas)) =:= var)) of
                true -> xa_be_leaf_iv_shcnt(al_nth(1, Mas));
                false -> nil
            end,
            ShP = case al_truthy(ShS) of true -> ((ShS >= 1) andalso (ShS =< 62)); false -> nil end,
            Hn = case al_truthy(M8P) of
                true -> case (al_pairp(al_car(Mas)) andalso (al_car(al_car(Mas)) =:= var)) of
                    true -> al_nth(1, al_car(Mas));
                    false -> al_nth(1, al_nth(1, Mas))
                end;
                false -> case al_truthy(ShP) of
                    true -> al_nth(1, al_car(Mas));
                    false -> al_nth(1, Om)
                end
            end,
            Hi = xa_be_leaf_iv_def(Cfg, Hn),
            Has = case (al_truthy(Hi) andalso (al_str(xa_air_inst_op(Hi)) =:= "l.sar")) of
                true -> xa_air_inst_args(Hi);
                false -> nil
            end,
            K0 = case ((is_list(Has) andalso Has =/= []) andalso
                al_pairp(al_cdr(Has)) andalso
                al_pairp(al_car(Has)) andalso
                (al_car(al_car(Has)) =:= var)) of
                true -> xa_be_leaf_iv_shcnt(al_nth(1, Has));
                false -> nil
            end,
            K = case (K0 =:= nil orelse K0 =:= []) of
                true -> nil;
                false -> case al_truthy(ShP) of
                    true -> case (K0 > ShS) of
                        true -> al_wrap((K0 - ShS));
                        false -> nil
                    end;
                    false -> K0
                end
            end,
            Align8P = case M8P of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case al_truthy(ShP) of true -> (ShS =:= 3); false -> nil end
            end,
            Di = case (al_truthy(K) andalso (K >= 1) andalso (K =< 63)) of
                true -> xa_be_leaf_iv_def(Cfg, al_nth(1, al_car(Has)));
                false -> nil
            end,
            Das = case (al_truthy(Di) andalso (al_str(xa_air_inst_op(Di)) =:= "l.sub")) of
                true -> xa_air_inst_args(Di);
                false -> nil
            end,
            case ((is_list(Das) andalso Das =/= []) andalso
                al_pairp(al_cdr(Das)) andalso
                al_pairp(al_nth(1, Das)) andalso
                (al_car(al_nth(1, Das)) =:= var) andalso
                (xa_be_leaf_iv_ckey(Cfg, al_nth(1, al_nth(1, Das))) =:= Ak)) of
                true ->
                    Va = xa_be_leaf_iv_opv_env(St, Env, Oa),
                    Vb = xa_be_leaf_iv_opv_env(St, Env, al_car(Das)),
                    case ((Va =:= bot) orelse (Vb =:= bot)) of
                        true -> nil;
                        false ->
                            Alo = xa_be_leaf_iv_lo(Va),
                            Ahi = xa_be_leaf_iv_hi(Va),
                            Blo = xa_be_leaf_iv_lo(Vb),
                            Bhi = xa_be_leaf_iv_hi(Vb),
                            Za = xa_be_leaf_iv_z(Va),
                            Zb = xa_be_leaf_iv_z(Vb),
                            NoOvf = (((Bhi - Alo) =< xa_be_leaf_iv_smax()) andalso ((Blo - Ahi) >= xa_be_leaf_iv_smin())),
                            case (not al_truthy(NoOvf)) of
                                true -> nil;
                                false -> case (al_truthy(Align8P) andalso al_truthy(Za) andalso al_truthy(Zb)) of
                                    true -> xa_be_leaf_iv_sv(true, xa_be_leaf_iv_min(Alo, Blo), xa_be_leaf_iv_max(Ahi, (Bhi - 8)), true);
                                    false -> case (not (al_truthy(M8P) orelse al_truthy(ShP))) of
                                        true -> xa_be_leaf_iv_sv(true, xa_be_leaf_iv_min(Alo, Blo), xa_be_leaf_iv_max(Ahi, (Bhi - 1)), nil);
                                        false -> nil
                                    end
                                end
                            end
                    end;
                false -> nil
            end
    end.

%% Word AV of an `h.const`: an in-range `val` fixnum is the word `8n` (Z), out-of-range `imm-i` is top (a BigInt),
%% `imm-nil` is the word 7, `imm-t` is the symbolic `sym-t` (top, Z false); an `i64` immediate is its word.
xa_be_leaf_iv_hconst(O, Dty) ->
    case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'imm-i') andalso (Dty =:= "val")) of
        true -> case al_truthy(xa_be_leaf_iv_fix_p(al_nth(1, O))) of
            true -> xa_be_leaf_iv_const((8 * al_nth(1, O)));
            false -> xa_be_leaf_iv_top()
        end;
        false -> case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'imm-i') andalso is_number(al_nth(1, O))) of
            true -> xa_be_leaf_iv_const(al_nth(1, O));
            false -> case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'imm-nil')) of
                true -> xa_be_leaf_iv_const(7);
                false -> xa_be_leaf_iv_top()
            end
        end
    end.

%% Proven b1 constant of operand o ('true / 'false / nil).
xa_be_leaf_iv_b1_of(St, O) ->
    case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= var)) of
        true ->
            M = maps:get("bc", St, nil),
            case maps:is_key(al_nth(1, O), M) of
                true -> maps:get(al_nth(1, O), M, nil);
                false -> nil
            end;
        false -> nil
    end.

%% Branch facts of block p: `(decision rf-true rf-false)`; decision 'true / 'false / nil, each rf a refinement map
%% or 'bot. Rule (f) zero-trip continuation edges are 'bot and their continuation facts are met into their slot.
xa_be_leaf_iv_br_info(St, P) ->
    Cfg = maps:get("cfg", St, nil),
    Tm = xa_air_blk_term(xa_air_v_blk_at(maps:get("blks", Cfg, nil), P)),
    Ta = xa_air_term_args(Tm),
    Cv = case ((al_str(xa_air_term_op(Tm)) =:= "br") andalso
        (is_list(Ta) andalso Ta =/= []) andalso
        al_pairp(al_car(Ta)) andalso
        (al_car(al_car(Ta)) =:= var)) of
        true -> al_nth(1, al_car(Ta));
        false -> nil
    end,
    Ins = case al_truthy(Cv) of
        true -> xa_be_leaf_iv_def(Cfg, Cv);
        false -> nil
    end,
    Op = case al_truthy(Ins) of
        true -> al_str(xa_air_inst_op(Ins));
        false -> ""
    end,
    As = case al_truthy(Ins) of
        true -> xa_be_leaf_iv_vargs(Ins);
        false -> nil
    end,
    CmpP = case al_truthy(Ins) of
        true ->
            case al_truthy(xa_be_leaf_iv_cmp_op_p(Op)) of
                true ->
                    ((is_list(As) andalso As =/= []) andalso
                        al_pairp(al_cdr(As)) andalso
                        (xa_be_leaf_iv_oty(Cfg, al_car(As)) =:= "i64") andalso
                        (xa_be_leaf_iv_oty(Cfg, al_nth(1, As)) =:= "i64"));
                false -> nil
            end;
        false -> nil
    end,
    Env = xa_be_leaf_iv_env(St, P),
    Xv = case al_truthy(CmpP) of
        true -> xa_be_leaf_iv_opv_env(St, Env, al_car(As));
        false -> nil
    end,
    Yv = case al_truthy(CmpP) of
        true -> xa_be_leaf_iv_opv_env(St, Env, al_nth(1, As));
        false -> nil
    end,
    Rt = case al_truthy(CmpP) of
        true -> xa_be_leaf_iv_rf_map(St, Env, Cfg, As, xa_be_leaf_iv_refine(Op, Xv, Yv, true));
        false -> #{}
    end,
    Rf = case al_truthy(CmpP) of
        true -> xa_be_leaf_iv_rf_map(St, Env, Cfg, As, xa_be_leaf_iv_refine(Op, Xv, Yv, nil));
        false -> #{}
    end,
    B1 = case (Cv =:= nil orelse Cv =:= []) of
        true -> nil;
        false -> xa_be_leaf_iv_b1_of(St, al_car(Ta))
    end,
    D0 = case (Cv =:= nil orelse Cv =:= []) of
        true -> nil;
        false -> case (Rt =:= bot) of
            true -> '$alien:sym:false';
            false -> case (Rf =:= bot) of
                true -> '$alien:sym:true';
                false -> B1
            end
        end
    end,
    Ef = maps:get("ef", St, nil),
    E1 = case maps:is_key((al_str(P) ++ ":1"), Ef) of
        true -> maps:get((al_str(P) ++ ":1"), Ef, nil);
        false -> nil
    end,
    E2 = case maps:is_key((al_str(P) ++ ":2"), Ef) of
        true -> maps:get((al_str(P) ++ ":2"), Ef, nil);
        false -> nil
    end,
    Rt1 = case (D0 =:= '$alien:sym:false') of
        true -> bot;
        false -> case (E1 =:= nil orelse E1 =:= []) of
            true -> Rt;
            false -> xa_be_leaf_iv_env_merge(Rt, E1)
        end
    end,
    Rf1 = case (D0 =:= '$alien:sym:true') of
        true -> bot;
        false -> case (E2 =:= nil orelse E2 =:= []) of
            true -> Rf;
            false -> xa_be_leaf_iv_env_merge(Rf, E2)
        end
    end,
    [
        case (Rt1 =:= bot) of
            true -> case (Rf1 =:= bot) of
                true -> D0;
                false -> '$alien:sym:false'
            end;
            false -> case (Rf1 =:= bot) of
                true -> '$alien:sym:true';
                false -> D0
            end
        end,
        Rt1,
        Rf1
    ].

%% Add `(ckey o) -> av` to refinement map `m`; when `o = (var vn)` is `(l.sar|l.shr (var w) (i 3))` with `Z(w) = true`
%% under `(st, env)`, also back-propagate the exact 8x word bounds onto `ckey(w)`.
xa_be_leaf_iv_rf_add(St, Env, Cfg, M, O, Av) ->
    case ((M =:= bot) orelse (Av =:= bot)) of
        true -> bot;
        false -> case (not ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= var))) of
            true -> M;
            false -> Vn = al_nth(1, O),
            K = xa_be_leaf_iv_ckey(Cfg, Vn),
            M1 = xa_be_leaf_iv_env_add(M, K, Av),
            case (maps:get(K, M1, nil) =:= bot) of
                true -> bot;
                false ->
                    Sr = xa_be_leaf_iv_sar3_src(Cfg, Vn, 4),
                    Op = case al_truthy(Sr) of
                        true -> al_car(Sr);
                        false -> ""
                    end,
                    Wop = case al_truthy(Sr) of
                        true -> al_cdr(Sr);
                        false -> nil
                    end,
                    Wv = case al_truthy(Wop) of
                        true -> xa_be_leaf_iv_opv_env(St, Env, Wop);
                        false -> nil
                    end,
                    case ((is_tuple(Wv) andalso element(1, Wv) =:= al_vec) andalso al_truthy(xa_be_leaf_iv_z(Wv))) of
                        true ->
                            Wav = case (Op =:= "l.sar") of
                                true ->
                                    xa_be_leaf_iv_norm(
                                        (8 * xa_be_leaf_iv_lo(Av)),
                                        (8 * xa_be_leaf_iv_hi(Av)),
                                        0,
                                        xa_be_leaf_iv_umax(),
                                        true
                                    );
                                false ->
                                    xa_be_leaf_iv_norm(
                                        xa_be_leaf_iv_smin(),
                                        xa_be_leaf_iv_smax(),
                                        (8 * xa_be_leaf_iv_ulo(Av)),
                                        (8 * xa_be_leaf_iv_uhi(Av)),
                                        true
                                    )
                            end,
                            Wk = xa_be_leaf_iv_ckey(Cfg, al_nth(1, Wop)),
                            M2 = case (Wav =:= bot) of
                                true -> bot;
                                false -> xa_be_leaf_iv_env_add(M1, Wk, Wav)
                            end,
                            case ((M2 =:= bot) orelse (maps:get(Wk, M2, nil) =:= bot)) of
                                true -> bot;
                                false -> M2
                            end;
                        false -> M1
                    end
            end
        end
    end.

%% Refinement map `key -> AV` for the variable operands of a refined compare pair (or 'bot when same-key meet is empty).
xa_be_leaf_iv_rf_map(St, Env, Cfg, As, Pr) ->
    case (Pr =:= bot) of
        true -> bot;
        false -> case (Pr =:= nil orelse Pr =:= []) of
            true -> #{};
            false -> xa_be_leaf_iv_rf_add(
                St,
                Env,
                Cfg,
                xa_be_leaf_iv_rf_add(St, Env, Cfg, #{}, al_car(As), al_car(Pr)),
                al_nth(1, As),
                al_cdr(Pr)
            )
        end
    end.

%% Refinement map of edge (p, slot), or 'bot when p is unreached or the edge is proven never taken.
xa_be_leaf_iv_edge_rf(St, P, Slot) ->
    case (not maps:is_key(P, maps:get("reach", St, nil))) of
        true -> bot;
        false -> case ((Slot =:= 1) orelse (Slot =:= 2)) of
            true -> Bi = xa_be_leaf_iv_br_info(St, P),
            case (Slot =:= 1) of
                true -> al_nth(1, Bi);
                false -> al_nth(2, Bi)
            end;
            false -> #{}
        end
    end.

%% Refinement map in force on edge (p, slot) at the end of p (p's entry env met with the edge's own refinement, then
%% closed under p's checked `n > 0 => ptr >= 8` implications).
xa_be_leaf_iv_edge_env(St, P, Slot) ->
    E0 = xa_be_leaf_iv_env_merge(xa_be_leaf_iv_env(St, P), xa_be_leaf_iv_edge_rf(St, P, Slot)),
    case (E0 =:= bot) of
        true -> bot;
        false -> xa_be_leaf_iv_apply_imp(St, P, E0)
    end.

%% Checked `n > 0 => p >= 8` implication map stored at block b (`n-ckey -> list of p-ckeys`).
xa_be_leaf_iv_imp_of(St, B) ->
    M = maps:get("imp", St, nil),
    case (al_truthy(M) andalso maps:is_key(B, M)) of
        true -> maps:get(B, M, nil);
        false -> #{}
    end.

xa_be_leaf_iv_imp_has_p(Im, N, Pk) ->
    case maps:is_key(N, Im) of
        true ->
            xa_be_x64_leaf_in_p(Pk, maps:get(N, Im, nil));
        false -> nil
    end.

%% Modus ponens on edge env e0 at block p's exit using p's checked live-in implications `im`: tightens `pk` to
%% `lo >= 8` whenever `lo(n) > 0` directly for `n` in `im`, or when a refined key `rk` in `e0` with `lo(rk) > 0`
%% reaches a live-in parent `n` in `im` along a current-iteration non-negative sub-count chain.
xa_be_leaf_iv_apply_imp(St, P, E0) ->
    Im = xa_be_leaf_iv_imp_of(St, P),
    case (al_len(Im) =:= 0) of
        true -> E0;
        false ->
            E1 = xa_be_leaf_iv_apply_imp_ks(St, Im, maps:keys(Im), E0),
            case (E1 =:= bot) of
                true -> bot;
                false ->
                    Cfg = maps:get("cfg", St, nil),
                    Pm = xa_be_leaf_iv_imp_pidx(
                        Cfg,
                        xa_air_blk_params(xa_air_v_blk_at(maps:get("blks", Cfg, nil), P)),
                        0,
                        #{}
                    ),
                    xa_be_leaf_iv_apply_imp_e0(Cfg, St, P, Pm, Im, maps:keys(E1), E1)
            end
    end.

xa_be_leaf_iv_apply_imp_ks(St, Im, Ks, E0) ->
    case ((Ks =:= nil orelse Ks =:= []) orelse (E0 =:= bot)) of
        true -> E0;
        false ->
            Av = xa_be_leaf_iv_opv_env(St, E0, [var, al_car(Ks)]),
            case (Av =:= bot) of
                true -> bot;
                false -> case (xa_be_leaf_iv_lo(Av) > 0) of
                    true -> xa_be_leaf_iv_apply_imp_ks(
                        St,
                        Im,
                        al_cdr(Ks),
                        xa_be_leaf_iv_apply_imp_ps(St, maps:get(al_car(Ks), Im, nil), E0)
                    );
                    false -> xa_be_leaf_iv_apply_imp_ks(St, Im, al_cdr(Ks), E0)
                end
            end
    end.

xa_be_leaf_iv_apply_imp_e0(Cfg, St, P, Pm, Im, Rks, E0) ->
    case ((Rks =:= nil orelse Rks =:= []) orelse (E0 =:= bot)) of
        true -> E0;
        false ->
            Av = case maps:is_key(al_car(Rks), Im) of
                true -> nil;
                false -> xa_be_leaf_iv_opv_env(St, E0, [var, al_car(Rks)])
            end,
            case (Av =:= bot) of
                true -> bot;
                false -> case (al_truthy(Av) andalso (xa_be_leaf_iv_lo(Av) > 0)) of
                    true -> Par = xa_be_leaf_iv_imp_chain_parent(Cfg, St, P, Pm, E0, Im, al_car(Rks), 4),
                    xa_be_leaf_iv_apply_imp_e0(
                        Cfg,
                        St,
                        P,
                        Pm,
                        Im,
                        al_cdr(Rks),
                        case al_truthy(Par) of
                            true -> xa_be_leaf_iv_apply_imp_ps(St, maps:get(Par, Im, nil), E0);
                            false -> E0
                        end
                    );
                    false -> xa_be_leaf_iv_apply_imp_e0(Cfg, St, P, Pm, Im, al_cdr(Rks), E0)
                end
            end
    end.

%% Find a live-in parent key `n` in `im` implied by `nk > 0` at block `p`'s exit under `e0`, or nil.
xa_be_leaf_iv_imp_chain_parent(Cfg, St, P, Pm, E0, Im, Nk, Fuel) ->
    case (al_truthy(xa_be_leaf_iv_imp_live_in_p(St, P, Pm, Nk)) andalso maps:is_key(Nk, Im)) of
        true -> Nk;
        false -> case (Fuel =< 0) of
            true -> nil;
            false -> Db = xa_be_leaf_iv_def_blk(Cfg, Nk),
            case ((Db >= 0) andalso al_truthy(xa_be_leaf_iv_dom_p(maps:get("idom", St, nil), Db, P))) of
                true ->
                    Par = xa_be_leaf_iv_imp_sub_src(Cfg, St, E0, Nk),
                    case (al_truthy(Par) andalso (not (Par =:= Nk))) of
                        true -> xa_be_leaf_iv_imp_chain_parent(Cfg, St, P, Pm, E0, Im, Par, al_wrap((Fuel - 1)));
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

xa_be_leaf_iv_apply_imp_ps(St, Pks, E0) ->
    case ((Pks =:= nil orelse Pks =:= []) orelse (E0 =:= bot)) of
        true -> E0;
        false ->
            Pk = al_car(Pks),
            Av = xa_be_leaf_iv_opv_env(St, E0, [var, Pk]),
            Nv = case (Av =:= bot) of
                true -> bot;
                false -> case (xa_be_leaf_iv_lo(Av) >= 8) of
                    true -> Av;
                    false -> xa_be_leaf_iv_cs(Av, nil, 8, xa_be_leaf_iv_smax())
                end
            end,
            case (Nv =:= bot) of
                true -> bot;
                false -> case al_truthy(xa_be_leaf_iv_eqv(Nv, Av)) of
                    true -> xa_be_leaf_iv_apply_imp_ps(St, al_cdr(Pks), E0);
                    false -> xa_be_leaf_iv_apply_imp_ps(St, al_cdr(Pks), xa_be_leaf_iv_env_add(E0, Pk, Nv))
                end
            end
    end.

%% Candidate `tagged-56-ptr` pointer keys (entry `c-ptr` params plus pass-through block params receiving them).
xa_be_leaf_iv_imp_seed_ps(Cfg, Seeds) ->
    P0 = xa_be_leaf_iv_imp_entry_ps(
        Cfg,
        xa_air_blk_params(xa_air_v_blk_at(maps:get("blks", Cfg, nil), 0)),
        Seeds,
        nil
    ),
    case (P0 =:= nil orelse P0 =:= []) of
        true -> nil;
        false -> xa_be_leaf_iv_imp_grow_ps(Cfg, P0, 8)
    end.

xa_be_leaf_iv_imp_entry_ps(Cfg, Ps, Seeds, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Pn = xa_air_v_param_name(al_car(Ps)),
            Sv = case maps:is_key(Pn, Seeds) of
                true -> maps:get(Pn, Seeds, nil);
                false -> nil
            end,
            PtrP = case al_truthy(Sv) of
                true ->
                    case al_truthy(xa_be_leaf_iv_z(Sv)) of
                        true ->
                            ((xa_be_leaf_iv_lo(Sv) == 0) andalso (xa_be_leaf_iv_hi(Sv) == 576460752303423480));
                        false -> nil
                    end;
                false -> nil
            end,
            xa_be_leaf_iv_imp_entry_ps(
                Cfg,
                al_cdr(Ps),
                Seeds,
                case al_truthy(PtrP) of
                    true -> al_cons(xa_be_leaf_iv_ckey(Cfg, Pn), Acc);
                    false -> Acc
                end
            )
    end.

xa_be_leaf_iv_imp_grow_ps(Cfg, Ks, Fuel) ->
    case ((Fuel =< 0) orelse (xa_list_len(Ks) >= 12)) of
        true -> Ks;
        false ->
            Ks1 = xa_be_leaf_iv_imp_grow_blks(Cfg, 1, maps:get("nb", Cfg, nil), Ks, true),
            case (xa_list_len(Ks1) =:= xa_list_len(Ks)) of
                true -> Ks;
                false -> xa_be_leaf_iv_imp_grow_ps(Cfg, Ks1, al_wrap((Fuel - 1)))
            end
    end.

xa_be_leaf_iv_imp_grow_blks(Cfg, B, Nb, Ks, StrictP) ->
    case ((B >= Nb) orelse
        (xa_list_len(Ks) >= case al_truthy(StrictP) of
            true -> 12;
            false -> 24
        end)) of
        true -> Ks;
        false ->
            Ps = xa_air_blk_params(xa_air_v_blk_at(maps:get("blks", Cfg, nil), B)),
            Pr = xa_be_leaf_iv_preds(Cfg, B),
            xa_be_leaf_iv_imp_grow_blks(
                Cfg,
                al_wrap((B + 1)),
                Nb,
                xa_be_leaf_iv_imp_grow_ps1(Cfg, Ps, 0, Pr, Ks, StrictP),
                StrictP
            )
    end.

xa_be_leaf_iv_imp_grow_ps1(Cfg, Ps, J, Pr, Ks, StrictP) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse
        (xa_list_len(Ks) >= case al_truthy(StrictP) of
            true -> 12;
            false -> 24
        end)) of
        true -> Ks;
        false ->
            K = xa_be_leaf_iv_ckey(Cfg, xa_air_v_param_name(al_car(Ps))),
            AddP = case (is_list(Pr) andalso Pr =/= []) of
                true ->
                    case (not al_truthy(xa_be_x64_leaf_in_p(K, Ks))) of
                        true ->
                            xa_be_leaf_iv_imp_args_in_p(Cfg, Pr, J, Ks, StrictP, nil);
                        false -> nil
                    end;
                false -> nil
            end,
            xa_be_leaf_iv_imp_grow_ps1(
                Cfg,
                al_cdr(Ps),
                al_wrap((J + 1)),
                Pr,
                case al_truthy(AddP) of
                    true -> al_cons(K, Ks);
                    false -> Ks
                end,
                StrictP
            )
    end.

xa_be_leaf_iv_imp_args_in_p(Cfg, Pr, J, Ks, StrictP, Hit) ->
    case (Pr =:= nil orelse Pr =:= []) of
        true -> Hit;
        false ->
            A = al_nth(J, al_nth(2, al_car(Pr))),
            Vn = case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= var)) of
                true -> al_nth(1, A);
                false -> nil
            end,
            Ak = case al_truthy(Vn) of
                true -> xa_be_leaf_iv_ckey(Cfg, Vn);
                false -> nil
            end,
            C0 = case (not al_truthy(StrictP)) of
                true ->
                    case al_truthy(Vn) of
                        true ->
                            begin
                                Di = xa_be_leaf_iv_def(Cfg, Vn),
                                case al_truthy(Di) of
                                    true ->
                                        ((al_str(xa_air_inst_op(Di)) =:= "h.const") andalso
                                            al_pairp(al_car(xa_air_inst_args(Di))) andalso
                                            (al_car(al_car(xa_air_inst_args(Di))) =:= 'imm-i') andalso
                                            (al_nth(1, al_car(xa_air_inst_args(Di))) == 0));
                                    false -> nil
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case (al_truthy(Ak) andalso al_truthy(xa_be_x64_leaf_in_p(Ak, Ks))) of
                true -> xa_be_leaf_iv_imp_args_in_p(Cfg, al_cdr(Pr), J, Ks, StrictP, true);
                false -> case al_truthy(C0) of
                    true -> xa_be_leaf_iv_imp_args_in_p(Cfg, al_cdr(Pr), J, Ks, StrictP, Hit);
                    false -> nil
                end
            end
    end.

%% Candidate length/count keys tested in `br` compares (plus pass-through copies, capped at 32).
xa_be_leaf_iv_imp_seed_ns(Cfg, Pks) ->
    case (Pks =:= nil orelse Pks =:= []) of
        true -> nil;
        false ->
            N0 = xa_be_leaf_iv_imp_br_ns(Cfg, 0, maps:get("nb", Cfg, nil), Pks, nil),
            case (N0 =:= nil orelse N0 =:= []) of
                true -> nil;
                false -> xa_be_leaf_iv_imp_grow_ns(Cfg, N0, 8)
            end
    end.

xa_be_leaf_iv_imp_br_add(Cfg, O, Pks, Acc) ->
    case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= var) andalso (xa_list_len(Acc) < 24)) of
        true ->
            K = xa_be_leaf_iv_ckey(Cfg, al_nth(1, O)),
            case ((not al_truthy(xa_be_x64_leaf_in_p(K, Pks))) andalso
                (not al_truthy(xa_be_x64_leaf_in_p(K, Acc)))) of
                true -> al_cons(K, Acc);
                false -> Acc
            end;
        false -> Acc
    end.

xa_be_leaf_iv_imp_br_ns(Cfg, B, Nb, Pks, Acc) ->
    case ((B >= Nb) orelse (xa_list_len(Acc) >= 24)) of
        true -> Acc;
        false ->
            Tm = xa_air_blk_term(xa_air_v_blk_at(maps:get("blks", Cfg, nil), B)),
            Ta = xa_air_term_args(Tm),
            Cv = case ((al_str(xa_air_term_op(Tm)) =:= "br") andalso
                (is_list(Ta) andalso Ta =/= []) andalso
                al_pairp(al_car(Ta)) andalso
                (al_car(al_car(Ta)) =:= var)) of
                true -> al_nth(1, al_car(Ta));
                false -> nil
            end,
            Ins = case al_truthy(Cv) of
                true -> xa_be_leaf_iv_def(Cfg, Cv);
                false -> nil
            end,
            Op = case al_truthy(Ins) of
                true -> al_str(xa_air_inst_op(Ins));
                false -> ""
            end,
            As = case al_truthy(Ins) of
                true -> xa_be_leaf_iv_vargs(Ins);
                false -> nil
            end,
            Acc1 = case (al_truthy(xa_be_leaf_iv_cmp_op_p(Op)) andalso
                (is_list(As) andalso As =/= []) andalso
                al_pairp(al_cdr(As))) of
                true ->
                    xa_be_leaf_iv_imp_br_add(
                        Cfg,
                        al_nth(1, As),
                        Pks,
                        xa_be_leaf_iv_imp_br_add(Cfg, al_car(As), Pks, Acc)
                    );
                false -> Acc
            end,
            xa_be_leaf_iv_imp_br_ns(Cfg, al_wrap((B + 1)), Nb, Pks, Acc1)
    end.

xa_be_leaf_iv_imp_grow_ns(Cfg, Ks, Fuel) ->
    case ((Fuel =< 0) orelse (xa_list_len(Ks) >= 32)) of
        true -> Ks;
        false ->
            Ks1 = xa_be_leaf_iv_imp_grow_blks(Cfg, 1, maps:get("nb", Cfg, nil), Ks, nil),
            case (xa_list_len(Ks1) =:= xa_list_len(Ks)) of
                true -> Ks;
                false -> xa_be_leaf_iv_imp_grow_ns(Cfg, Ks1, al_wrap((Fuel - 1)))
            end
    end.

%% True when AV `av` is non-bot with non-negative signed lower bound `lo(av) >= 0`.
xa_be_leaf_iv_nonneg_p(Av) ->
    ((not (Av =:= bot)) andalso (xa_be_leaf_iv_lo(Av) >= 0)).

%% Parent key `x` of non-negative sub-count `nm` (`y > 0 => x > 0`): `l.and x imm`, `l.sub x (imm >= 0)`,
%% `l.shr`/`l.sar x imm`, `l.fix.word x` (Z), or non-wrapping `l.shl x imm` when `lo(x) >= 0` in `eenv`.
xa_be_leaf_iv_imp_sub_src(Cfg, St, Eenv, Nm) ->
    Ins = xa_be_leaf_iv_def(Cfg, Nm),
    Op = case al_truthy(Ins) of
        true -> al_str(xa_air_inst_op(Ins));
        false -> ""
    end,
    As = case al_truthy(Ins) of
        true -> xa_air_inst_args(Ins);
        false -> nil
    end,
    A0 = case (is_list(As) andalso As =/= []) of
        true -> al_car(As);
        false -> nil
    end,
    A1 = case ((is_list(As) andalso As =/= []) andalso al_pairp(al_cdr(As))) of
        true -> al_nth(1, As);
        false -> nil
    end,
    Xk = case ((Op =:= "l.fix.word") andalso (is_list(A0) andalso A0 =/= []) andalso (al_car(A0) =:= var)) of
        true -> Av = xa_be_leaf_iv_opv_env(St, Eenv, A0),
        case (al_truthy(xa_be_leaf_iv_nonneg_p(Av)) andalso al_truthy(xa_be_leaf_iv_z(Av))) of
            true -> xa_be_leaf_iv_ckey(Cfg, al_nth(1, A0));
            false -> nil
        end;
        false -> case ((Op =:= "l.and") andalso
            (is_list(A0) andalso A0 =/= []) andalso
            (al_car(A0) =:= var) andalso
            al_truthy(xa_be_leaf_iv_immw(A1))) of
            true -> case al_truthy(xa_be_leaf_iv_nonneg_p(xa_be_leaf_iv_opv_env(St, Eenv, A0))) of
                true -> xa_be_leaf_iv_ckey(Cfg, al_nth(1, A0));
                false -> nil
            end;
            false -> case ((Op =:= "l.and") andalso
                (is_list(A1) andalso A1 =/= []) andalso
                (al_car(A1) =:= var) andalso
                al_truthy(xa_be_leaf_iv_immw(A0))) of
                true -> case al_truthy(xa_be_leaf_iv_nonneg_p(xa_be_leaf_iv_opv_env(St, Eenv, A1))) of
                    true -> xa_be_leaf_iv_ckey(Cfg, al_nth(1, A1));
                    false -> nil
                end;
                false -> case ((Op =:= "l.sub") andalso
                    (is_list(A0) andalso A0 =/= []) andalso
                    (al_car(A0) =:= var) andalso
                    al_truthy(xa_be_leaf_iv_immw(A1)) andalso
                    (al_car(xa_be_leaf_iv_immw(A1)) >= 0)) of
                    true -> case al_truthy(xa_be_leaf_iv_nonneg_p(xa_be_leaf_iv_opv_env(St, Eenv, A0))) of
                        true -> xa_be_leaf_iv_ckey(Cfg, al_nth(1, A0));
                        false -> nil
                    end;
                    false -> case ((Op =:= "l.sub") andalso
                        (is_list(A0) andalso A0 =/= []) andalso
                        (al_car(A0) =:= var) andalso
                        (is_list(A1) andalso A1 =/= []) andalso
                        (al_car(A1) =:= var)) of
                        true -> case (al_truthy(xa_be_leaf_iv_nonneg_p(xa_be_leaf_iv_opv_env(St, Eenv, A0))) andalso
                            al_truthy(xa_be_leaf_iv_nonneg_p(xa_be_leaf_iv_opv_env(St, Eenv, A1)))) of
                            true -> xa_be_leaf_iv_ckey(Cfg, al_nth(1, A0));
                            false -> nil
                        end;
                        false -> case (((Op =:= "l.shr") orelse (Op =:= "l.sar")) andalso
                            (is_list(A0) andalso A0 =/= []) andalso
                            (al_car(A0) =:= var) andalso
                            al_truthy(xa_be_leaf_iv_shcnt(A1))) of
                            true -> case al_truthy(xa_be_leaf_iv_nonneg_p(xa_be_leaf_iv_opv_env(St, Eenv, A0))) of
                                true -> xa_be_leaf_iv_ckey(Cfg, al_nth(1, A0));
                                false -> nil
                            end;
                            false -> case ((Op =:= "l.shl") andalso
                                (is_list(A0) andalso A0 =/= []) andalso
                                (al_car(A0) =:= var) andalso
                                al_truthy(xa_be_leaf_iv_shcnt(A1))) of
                                true -> Av_1 = xa_be_leaf_iv_opv_env(St, Eenv, A0),
                                P2 = xa_be_leaf_iv_pow2(xa_be_leaf_iv_shcnt(A1)),
                                case (al_truthy(xa_be_leaf_iv_nonneg_p(Av_1)) andalso
                                    ((xa_be_leaf_iv_hi(Av_1) * P2) =< xa_be_leaf_iv_smax())) of
                                    true -> xa_be_leaf_iv_ckey(Cfg, al_nth(1, A0));
                                    false -> nil
                                end;
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end,
    Xk.

%% True when canonical key k is live-in at block b: either a block parameter of b (in pm) or defined in a block
%% that strictly dominates b (never defined in b's own body or reaching b only around a backedge).
xa_be_leaf_iv_imp_live_in_p(St, B, Pm, K) ->
    case maps:is_key(K, Pm) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                Db = xa_be_leaf_iv_def_blk(maps:get("cfg", St, nil), K),
                case (Db >= 0) of
                    true ->
                        case (not (Db =:= B)) of
                            true ->
                                xa_be_leaf_iv_dom_p(maps:get("idom", St, nil), Db, B);
                            false -> nil
                        end;
                    false -> nil
                end
            end
    end.

%% Follow derived non-negative sub-count parents from nk at src's exit; matches `im` (which describes src's entry)
%% ONLY when both the matched count key and pointer key pk are live-in at src.
xa_be_leaf_iv_imp_chain_has_p(Cfg, St, Src, SrcPm, Eenv, Im, Nk, Pk, Fuel) ->
    case (not al_truthy(xa_be_leaf_iv_imp_live_in_p(St, Src, SrcPm, Pk))) of
        true -> nil;
        false -> case (al_truthy(xa_be_leaf_iv_imp_live_in_p(St, Src, SrcPm, Nk)) andalso
            al_truthy(xa_be_leaf_iv_imp_has_p(Im, Nk, Pk))) of
            true -> true;
            false -> case (Fuel =< 0) of
                true -> nil;
                false -> Db = xa_be_leaf_iv_def_blk(Cfg, Nk),
                case ((Db >= 0) andalso al_truthy(xa_be_leaf_iv_dom_p(maps:get("idom", St, nil), Db, Src))) of
                    true ->
                        P = xa_be_leaf_iv_imp_sub_src(Cfg, St, Eenv, Nk),
                        case (al_truthy(P) andalso (not (P =:= Nk))) of
                            true -> xa_be_leaf_iv_imp_chain_has_p(Cfg, St, Src, SrcPm, Eenv, Im, P, Pk, al_wrap((Fuel - 1)));
                            false -> nil
                        end;
                    false -> nil
                end
            end
        end
    end.

%% Map `ckey(param_j) -> j` for block b's parameter list.
xa_be_leaf_iv_imp_pidx(Cfg, Ps, J, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            xa_be_leaf_iv_imp_pidx(
                Cfg,
                al_cdr(Ps),
                al_wrap((J + 1)),
                al_put(M, xa_be_leaf_iv_ckey(Cfg, xa_air_v_param_name(al_car(Ps))), J)
            )
    end.

%% True when `(n => pk)` holds on EVERY feasible incoming edge e in frs for block b (with param-index map pm).
xa_be_leaf_iv_imp_holds_p(St, Pm, Frs, N, Pk) ->
    case (Frs =:= nil orelse Frs =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_iv_imp_edge_ok_p(St, Pm, al_car(Frs), N, Pk)) of
            true -> xa_be_leaf_iv_imp_holds_p(St, Pm, al_cdr(Frs), N, Pk);
            false -> nil
        end
    end.

xa_be_leaf_iv_imp_edge_ok_p(St, Pm, E, N, Pk) ->
    Cfg = maps:get("cfg", St, nil),
    Src = al_nth(0, E),
    Args = al_nth(2, E),
    Eenv = al_nth(3, E),
    On = case maps:is_key(N, Pm) of
        true -> al_nth(maps:get(N, Pm, nil), Args);
        false -> [var, N]
    end,
    Op = case maps:is_key(Pk, Pm) of
        true -> al_nth(maps:get(Pk, Pm, nil), Args);
        false -> [var, Pk]
    end,
    Avn = xa_be_leaf_iv_opv_env(St, Eenv, On),
    Avp = xa_be_leaf_iv_opv_env(St, Eenv, Op),
    case (Avn =:= bot) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Avp =:= bot) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (xa_be_leaf_iv_hi(Avn) =< 0) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (xa_be_leaf_iv_lo(Avp) >= 8) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (is_list(On) andalso On =/= []) of
                                        true ->
                                            case (al_car(On) =:= var) of
                                                true ->
                                                    case (is_list(Op) andalso Op =/= []) of
                                                        true ->
                                                            case (al_car(Op) =:= var) of
                                                                true ->
                                                                    begin
                                                                        SrcPm = xa_be_leaf_iv_imp_pidx(
                                                                            Cfg,
                                                                            xa_air_blk_params(xa_air_v_blk_at(maps:get("blks", Cfg, nil), Src)),
                                                                            0,
                                                                            #{}
                                                                        ),
                                                                        xa_be_leaf_iv_imp_chain_has_p(
                                                                            Cfg,
                                                                            St,
                                                                            Src,
                                                                            SrcPm,
                                                                            Eenv,
                                                                            xa_be_leaf_iv_imp_of(St, Src),
                                                                            xa_be_leaf_iv_ckey(Cfg, al_nth(1, On)),
                                                                            xa_be_leaf_iv_ckey(Cfg, al_nth(1, Op)),
                                                                            4
                                                                        )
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
    end.

%% Compute the checked `n > 0 => p >= 8` implication map for block b from its feasible incoming edges frs,
%% strictly admitting only live-in count and pointer keys at b.
xa_be_leaf_iv_blk_imp(St, B, Frs, Env) ->
    Pks = maps:get("imp-ps", St, nil),
    Nks = maps:get("imp-ns", St, nil),
    case ((B =:= 0) orelse
        (Pks =:= nil orelse Pks =:= []) orelse
        (Nks =:= nil orelse Nks =:= []) orelse
        (Frs =:= nil orelse Frs =:= [])) of
        true -> #{};
        false ->
            Cfg = maps:get("cfg", St, nil),
            Pm = xa_be_leaf_iv_imp_pidx(
                Cfg,
                xa_air_blk_params(xa_air_v_blk_at(maps:get("blks", Cfg, nil), B)),
                0,
                #{}
            ),
            xa_be_leaf_iv_blk_imp_ns(St, B, Pm, Frs, Env, Nks, Pks, #{})
    end.

xa_be_leaf_iv_blk_imp_ns(St, B, Pm, Frs, Env, Nks, Pks, Acc) ->
    case (Nks =:= nil orelse Nks =:= []) of
        true -> Acc;
        false ->
            N = al_car(Nks),
            Avn = case maps:is_key(N, Pm) of
                true -> nil;
                false -> xa_be_leaf_iv_opv_env(St, Env, [var, N])
            end,
            Ps1 = case ((not al_truthy(xa_be_leaf_iv_imp_live_in_p(St, B, Pm, N))) orelse
                ((not maps:is_key(N, Pm)) andalso ((Avn =:= bot) orelse (xa_be_leaf_iv_hi(Avn) =< 0)))) of
                true -> nil;
                false -> xa_be_leaf_iv_blk_imp_ps(St, B, Pm, Frs, Env, N, Pks, nil)
            end,
            xa_be_leaf_iv_blk_imp_ns(
                St,
                B,
                Pm,
                Frs,
                Env,
                al_cdr(Nks),
                Pks,
                case (is_list(Ps1) andalso Ps1 =/= []) of
                    true -> al_put(Acc, N, Ps1);
                    false -> Acc
                end
            )
    end.

xa_be_leaf_iv_blk_imp_ps(St, B, Pm, Frs, Env, N, Pks, Acc) ->
    case (Pks =:= nil orelse Pks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Pk = al_car(Pks),
            Avp = case maps:is_key(Pk, Pm) of
                true -> nil;
                false -> xa_be_leaf_iv_opv_env(St, Env, [var, Pk])
            end,
            Ok = case (not (N =:= Pk)) of
                true ->
                    case al_truthy(xa_be_leaf_iv_imp_live_in_p(St, B, Pm, Pk)) of
                        true ->
                            case (maps:is_key(Pk, Pm) orelse ((not (Avp =:= bot)) andalso (xa_be_leaf_iv_lo(Avp) < 8))) of
                                true ->
                                    xa_be_leaf_iv_imp_holds_p(St, Pm, Frs, N, Pk);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_be_leaf_iv_blk_imp_ps(
                St,
                B,
                Pm,
                Frs,
                Env,
                N,
                al_cdr(Pks),
                case al_truthy(Ok) of
                    true -> al_cons(Pk, Acc);
                    false -> Acc
                end
            )
    end.

%% Equality and independent post-fixpoint soundness check for `imp` maps (independently enforcing live-in domination).
xa_be_leaf_iv_imp_eq(A, B) ->
    case (al_len(A) =:= al_len(B)) of
        true ->
            xa_be_leaf_iv_imp_eq_ks(A, B, maps:keys(A));
        false -> nil
    end.

xa_be_leaf_iv_imp_eq_ks(A, B, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case (maps:is_key(al_car(Ks), B) andalso
            (maps:get(al_car(Ks), A, nil) =:= maps:get(al_car(Ks), B, nil))) of
            true -> xa_be_leaf_iv_imp_eq_ks(A, B, al_cdr(Ks));
            false -> nil
        end
    end.

xa_be_leaf_iv_imp_sound_p(St, B, Frs, Im) ->
    case (al_len(Im) =:= 0) of
        true -> true;
        false -> case ((B =:= 0) orelse (Frs =:= nil orelse Frs =:= [])) of
            true -> nil;
            false -> Cfg = maps:get("cfg", St, nil),
            Pm = xa_be_leaf_iv_imp_pidx(
                Cfg,
                xa_air_blk_params(xa_air_v_blk_at(maps:get("blks", Cfg, nil), B)),
                0,
                #{}
            ),
            xa_be_leaf_iv_imp_sound_ks(St, B, Pm, Frs, Im, maps:keys(Im))
        end
    end.

xa_be_leaf_iv_imp_sound_ks(St, B, Pm, Frs, Im, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case (al_truthy(xa_be_leaf_iv_imp_live_in_p(St, B, Pm, al_car(Ks))) andalso
            al_truthy(xa_be_leaf_iv_imp_sound_ps(St, B, Pm, Frs, al_car(Ks), maps:get(al_car(Ks), Im, nil)))) of
            true -> xa_be_leaf_iv_imp_sound_ks(St, B, Pm, Frs, Im, al_cdr(Ks));
            false -> nil
        end
    end.

xa_be_leaf_iv_imp_sound_ps(St, B, Pm, Frs, N, Pks) ->
    case (Pks =:= nil orelse Pks =:= []) of
        true -> true;
        false -> case ((not (N =:= al_car(Pks))) andalso
            al_truthy(xa_be_leaf_iv_imp_live_in_p(St, B, Pm, al_car(Pks))) andalso
            al_truthy(xa_be_leaf_iv_imp_holds_p(St, Pm, Frs, N, al_car(Pks)))) of
            true -> xa_be_leaf_iv_imp_sound_ps(St, B, Pm, Frs, N, al_cdr(Pks));
            false -> nil
        end
    end.

%% Classify predecessor refs of header h into `(backs . ents)` (a backedge source is dominated by h).
xa_be_leaf_iv_split_preds(Ps, H, Idom, Reach, Backs, Ents) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(lists:reverse(Backs), lists:reverse(Ents));
        false -> case (not maps:is_key(al_car(al_car(Ps)), Idom)) of
            true -> xa_be_leaf_iv_split_preds(al_cdr(Ps), H, Idom, Reach, Backs, Ents);
            false -> case al_truthy(xa_be_leaf_iv_dom_p(Idom, H, al_car(al_car(Ps)))) of
                true -> xa_be_leaf_iv_split_preds(al_cdr(Ps), H, Idom, Reach, al_cons(al_car(Ps), Backs), Ents);
                false -> xa_be_leaf_iv_split_preds(al_cdr(Ps), H, Idom, Reach, Backs, al_cons(al_car(Ps), Ents))
            end
        end
    end.

%% True when every backedge ref passes `(var pn)` itself at parameter position j (a pass-through parameter).
xa_be_leaf_iv_pass_p(Backs, J, Pn) ->
    case (Backs =:= nil orelse Backs =:= []) of
        true -> true;
        false -> case al_truthy(begin
            A = al_nth(J, al_nth(2, al_car(Backs))),
            ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= var) andalso (al_nth(1, A) =:= Pn))
        end) of
            true -> xa_be_leaf_iv_pass_p(al_cdr(Backs), J, Pn);
            false -> nil
        end
    end.

%% Signed step of a backedge argument for loop header key xk: returns `(step . shl3-p)` or nil. Admits
%% `(l.fix.word (l.add|l.sub X' (imm-i s)))` (for `val`, strictly requiring `s mod 8 == 0` so the tag mask is
%% redundant once entry `Z` holds), `(l.add|l.sub X' (imm-i s))` (for `i64`), and the `-O2` `uiv2` unboxed-IV step
%% `(l.sar (l.add|l.sub (l.shl X' 3) (imm-i 8*s)) 3)` (for `i64`, `shl3-p = t` so `closed-f` also verifies `8*X`
%% never wraps). Any `l.add.ovf` join stays unmatched per Section 3.3 (f).
xa_be_leaf_iv_step_of(Cfg, A, Xk, ValP) ->
    Y = case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= var)) of
        true -> al_nth(1, A);
        false -> nil
    end,
    Yi = case al_truthy(Y) of
        true -> xa_be_leaf_iv_def(Cfg, Y);
        false -> nil
    end,
    Yop = case al_truthy(Yi) of
        true -> al_str(xa_air_inst_op(Yi));
        false -> ""
    end,
    Z = case (Yi =:= nil orelse Yi =:= []) of
        true -> nil;
        false -> case (not al_truthy(ValP)) of
            true -> Y;
            false -> case (Yop =:= "l.fix.word") of
                true -> xa_be_leaf_iv_a0var(Yi);
                false -> nil
            end
        end
    end,
    S0 = xa_be_leaf_iv_step_addsub(Cfg, Z, Xk, nil),
    case ((not (S0 =:= nil orelse S0 =:= [])) andalso
        ((not al_truthy(ValP)) orelse (al_mod(S0, 8) == 0))) of
        true -> [S0];
        false -> case ((not al_truthy(ValP)) andalso
            al_truthy(Yi) andalso
            (Yop =:= "l.sar") andalso
            (xa_be_leaf_iv_ty(Cfg, Y) =:= "i64") andalso
            al_pairp(xa_air_inst_args(Yi)) andalso
            al_pairp(al_cdr(xa_air_inst_args(Yi))) andalso
            (xa_be_leaf_iv_shcnt(al_nth(1, xa_air_inst_args(Yi))) =:= 3)) of
            true -> S1 = xa_be_leaf_iv_step_addsub(Cfg, xa_be_leaf_iv_a0var(Yi), Xk, true),
            case (al_truthy(S1) andalso (al_mod(S1, 8) == 0)) of
                true -> al_cons(xa_be_leaf_iv_fdiv(S1, 8), true);
                false -> nil
            end;
            false -> nil
        end
    end.

%% Extract signed immediate step from `z = (l.add|l.sub base (imm-i s))` where base is congruent to xk (or `(l.shl X' 3)`
%% when `shl3-p` is true).
xa_be_leaf_iv_step_addsub(Cfg, Z, Xk, Shl3P) ->
    Zi = case al_truthy(Z) of
        true -> xa_be_leaf_iv_def(Cfg, Z);
        false -> nil
    end,
    Zop = case al_truthy(Zi) of
        true -> al_str(xa_air_inst_op(Zi));
        false -> ""
    end,
    As = case al_truthy(Zi) of
        true -> xa_air_inst_args(Zi);
        false -> nil
    end,
    case (not (al_truthy(Zi) andalso
        (xa_be_leaf_iv_ty(Cfg, Z) =:= "i64") andalso
        (is_list(As) andalso As =/= []) andalso
        al_pairp(al_cdr(As)))) of
        true -> nil;
        false -> case ((Zop =:= "l.add") andalso
            al_truthy(xa_be_leaf_iv_step_base_p(Cfg, al_car(As), Xk, Shl3P)) andalso
            al_truthy(xa_be_leaf_iv_immw(al_nth(1, As)))) of
            true -> al_car(xa_be_leaf_iv_immw(al_nth(1, As)));
            false -> case ((Zop =:= "l.add") andalso
                al_truthy(xa_be_leaf_iv_step_base_p(Cfg, al_nth(1, As), Xk, Shl3P)) andalso
                al_truthy(xa_be_leaf_iv_immw(al_car(As)))) of
                true -> al_car(xa_be_leaf_iv_immw(al_car(As)));
                false -> case ((Zop =:= "l.sub") andalso
                    al_truthy(xa_be_leaf_iv_step_base_p(Cfg, al_car(As), Xk, Shl3P)) andalso
                    al_truthy(xa_be_leaf_iv_immw(al_nth(1, As)))) of
                    true -> (0 - al_car(xa_be_leaf_iv_immw(al_nth(1, As))));
                    false -> nil
                end
            end
        end
    end.

xa_be_leaf_iv_step_base_p(Cfg, O, Xk, Shl3P) ->
    case (not ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= var))) of
        true -> nil;
        false -> case (not al_truthy(Shl3P)) of
            true -> (xa_be_leaf_iv_ckey(Cfg, al_nth(1, O)) =:= Xk);
            false -> Si = xa_be_leaf_iv_def(Cfg, al_nth(1, O)),
            Sas = case (al_truthy(Si) andalso (al_str(xa_air_inst_op(Si)) =:= "l.shl")) of
                true -> xa_air_inst_args(Si);
                false -> nil
            end,
            ((is_list(Sas) andalso Sas =/= []) andalso
                al_pairp(al_cdr(Sas)) andalso
                al_pairp(al_car(Sas)) andalso
                (al_car(al_car(Sas)) =:= var) andalso
                (xa_be_leaf_iv_ckey(Cfg, al_nth(1, al_car(Sas))) =:= Xk) andalso
                (xa_be_leaf_iv_shcnt(al_nth(1, Sas)) =:= 3))
        end
    end.

%% Steps of every backedge at parameter j as `(steps . any-shl3-p)`, or nil when any backedge fails the step shape.
xa_be_leaf_iv_steps(Cfg, Backs, J, Xk, ValP, Acc, Shl3) ->
    case (Backs =:= nil orelse Backs =:= []) of
        true -> al_cons(lists:reverse(Acc), Shl3);
        false ->
            Sr = xa_be_leaf_iv_step_of(Cfg, al_nth(J, al_nth(2, al_car(Backs))), Xk, ValP),
            case ((Sr =:= nil orelse Sr =:= []) orelse (al_car(Sr) == 0)) of
                true -> nil;
                false ->
                    xa_be_leaf_iv_steps(
                        Cfg,
                        al_cdr(Backs),
                        J,
                        Xk,
                        ValP,
                        al_cons(al_car(Sr), Acc),
                        case Shl3 of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(Sr) end
                    )
            end
    end.

%% Canonical step operand of one rule (g) backedge argument `a` from latch block `lb` for parameter `qn` (`valp` when `val`):
%% returns `('imm . c)` for immediate `c >= 0` (`c mod 8 == 0` for `val`), `('var . k)` for a loop-invariant `i64` operand
%% whose `ckey` is `k`, or `('latch lb . sv)` for a loop-body `i64` operand `sv` (bounded at latch `lb`), else nil.
xa_be_leaf_iv_qstep_one(Cfg, Idom, H, Pass, Lb, A, Qk, Valp) ->
    Y = case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= var)) of
        true -> al_nth(1, A);
        false -> nil
    end,
    Yi = case al_truthy(Y) of
        true -> xa_be_leaf_iv_def(Cfg, Y);
        false -> nil
    end,
    Z = case (Yi =:= nil orelse Yi =:= []) of
        true -> nil;
        false -> case (not al_truthy(Valp)) of
            true -> Y;
            false -> case (al_str(xa_air_inst_op(Yi)) =:= "l.fix.word") of
                true -> xa_be_leaf_iv_a0var(Yi);
                false -> nil
            end
        end
    end,
    Zi = case al_truthy(Z) of
        true -> xa_be_leaf_iv_def(Cfg, Z);
        false -> nil
    end,
    As = case (al_truthy(Zi) andalso
        (al_str(xa_air_inst_op(Zi)) =:= "l.add") andalso
        (xa_be_leaf_iv_ty(Cfg, Z) =:= "i64")) of
        true -> xa_air_inst_args(Zi);
        false -> nil
    end,
    Other = case (not ((is_list(As) andalso As =/= []) andalso al_pairp(al_cdr(As)))) of
        true -> nil;
        false -> case (al_pairp(al_car(As)) andalso
            (al_car(al_car(As)) =:= var) andalso
            (xa_be_leaf_iv_ckey(Cfg, al_nth(1, al_car(As))) =:= Qk)) of
            true -> al_nth(1, As);
            false -> case (al_pairp(al_nth(1, As)) andalso
                (al_car(al_nth(1, As)) =:= var) andalso
                (xa_be_leaf_iv_ckey(Cfg, al_nth(1, al_nth(1, As))) =:= Qk)) of
                true -> al_car(As);
                false -> nil
            end
        end
    end,
    case (Other =:= nil orelse Other =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_iv_immw(Other)) of
            true -> C = al_car(xa_be_leaf_iv_immw(Other)),
            case ((C >= 0) andalso ((not al_truthy(Valp)) orelse (al_mod(C, 8) == 0))) of
                true -> al_cons(imm, C);
                false -> nil
            end;
            false -> case ((is_list(Other) andalso Other =/= []) andalso
                (al_car(Other) =:= var) andalso
                (xa_be_leaf_iv_oty(Cfg, Other) =:= "i64")) of
                true -> K = xa_be_leaf_iv_ckey(Cfg, al_nth(1, Other)),
                case al_truthy(xa_be_leaf_iv_invariant_p(Cfg, Idom, H, Other, Pass)) of
                    true -> al_cons(var, K);
                    false -> case (K =:= Qk) of
                        true -> nil;
                        false -> [latch | al_cons(Lb, al_nth(1, Other))]
                    end
                end;
                false -> nil
            end
        end
    end.

%% Lockstep step of header parameter q across all backedges: returns `('imm . c)`, `('var . k)`, or `('latches . pairs)`, or nil.
xa_be_leaf_iv_qstep_expand(Lbs, Sp, Acc) ->
    case (Lbs =:= nil orelse Lbs =:= []) of
        true -> Acc;
        false -> xa_be_leaf_iv_qstep_expand(al_cdr(Lbs), Sp, al_cons(al_cons(al_car(Lbs), Sp), Acc))
    end.

xa_be_leaf_iv_qstep(Cfg, Idom, H, Pass, Backs, J, Qk, Valp, Prev, PrevLbs) ->
    case (Backs =:= nil orelse Backs =:= []) of
        true -> Prev;
        false ->
            Bk = al_car(Backs),
            Lb = al_car(Bk),
            St = xa_be_leaf_iv_qstep_one(Cfg, Idom, H, Pass, Lb, al_nth(J, al_nth(2, Bk)), Qk, Valp),
            case (St =:= nil orelse St =:= []) of
                true -> nil;
                false -> case (Prev =:= nil orelse Prev =:= []) of
                    true -> xa_be_leaf_iv_qstep(
                        Cfg,
                        Idom,
                        H,
                        Pass,
                        al_cdr(Backs),
                        J,
                        Qk,
                        Valp,
                        case (al_car(St) =:= latch) of
                            true -> [latches | [al_cdr(St)]];
                            false -> St
                        end,
                        [Lb]
                    );
                    false -> case ((not (al_car(Prev) =:= latches)) andalso (Prev =:= St)) of
                        true -> xa_be_leaf_iv_qstep(Cfg, Idom, H, Pass, al_cdr(Backs), J, Qk, Valp, Prev, al_cons(Lb, PrevLbs));
                        false -> case (al_car(Prev) =:= latches) of
                            true -> P1 = case (al_car(St) =:= latch) of
                                true -> al_cdr(St);
                                false -> al_cons(Lb, St)
                            end,
                            xa_be_leaf_iv_qstep(
                                Cfg,
                                Idom,
                                H,
                                Pass,
                                al_cdr(Backs),
                                J,
                                Qk,
                                Valp,
                                [latches | al_cons(P1, al_cdr(Prev))],
                                nil
                            );
                            false -> P0 = case (al_car(St) =:= latch) of
                                true -> al_cdr(St);
                                false -> al_cons(Lb, St)
                            end,
                            xa_be_leaf_iv_qstep(
                                Cfg,
                                Idom,
                                H,
                                Pass,
                                al_cdr(Backs),
                                J,
                                Qk,
                                Valp,
                                [latches | al_cons(P0, xa_be_leaf_iv_qstep_expand(PrevLbs, Prev, nil))],
                                nil
                            )
                        end
                    end
                end
            end
    end.

%% Index of the header parameter whose congruence key is xk, or nil.
xa_be_leaf_iv_phi_idx(Cfg, Ps, Xk, I) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (xa_be_leaf_iv_ckey(Cfg, xa_air_v_param_name(al_car(Ps))) =:= Xk) of
            true -> I;
            false -> xa_be_leaf_iv_phi_idx(Cfg, al_cdr(Ps), Xk, al_wrap((I + 1)))
        end
    end.

%% True when every element of xs satisfies the sign of `pos-p`.
xa_be_leaf_iv_all_sign_p(Xs, PosP) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(case al_truthy(PosP) of
            true -> (al_car(Xs) > 0);
            false -> (al_car(Xs) < 0)
        end) of
            true -> xa_be_leaf_iv_all_sign_p(al_cdr(Xs), PosP);
            false -> nil
        end
    end.

%% True when every element of xs equals x.
xa_be_leaf_iv_all_eq_p(Xs, X) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (al_car(Xs) == X) of
            true -> xa_be_leaf_iv_all_eq_p(al_cdr(Xs), X);
            false -> nil
        end
    end.

%% Loop invariance of bound operand o at header h: an immediate, a key defined outside the loop (not dominated by h),
%% or a pass-through parameter of h.
xa_be_leaf_iv_invariant_p(Cfg, Idom, H, O, PassNames) ->
    case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'imm-i')) of
        true -> true;
        false -> case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= var)) of
            true -> K = xa_be_leaf_iv_ckey(Cfg, al_nth(1, O)),
            D = xa_be_leaf_iv_def_blk(Cfg, K),
            case al_truthy(xa_be_x64_leaf_in_p(K, PassNames)) of
                true -> true;
                false -> case (D >= 0) of
                    true -> (not al_truthy(xa_be_leaf_iv_dom_p(Idom, H, D)));
                    false -> case (H > 0) of true -> xa_be_leaf_iv_entry_param_p(Cfg, K); false -> nil end
                end
            end;
            false -> nil
        end
    end.

%% True when name k is a function (entry-block) parameter.
xa_be_leaf_iv_entry_param_p(Cfg, K) ->
    xa_be_x64_leaf_in_p(
        K,
        xa_be_x64_leaf_names(xa_air_blk_params(xa_air_v_blk_at(maps:get("blks", Cfg, nil), 0)), nil)
    ).

%% Names of the pass-through parameters of header params ps.
xa_be_leaf_iv_pass_names(Ps, Backs, J, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> case al_truthy(xa_be_leaf_iv_pass_p(Backs, J, xa_air_v_param_name(al_car(Ps)))) of
            true -> xa_be_leaf_iv_pass_names(
                al_cdr(Ps),
                Backs,
                al_wrap((J + 1)),
                al_cons(xa_air_v_param_name(al_car(Ps)), Acc)
            );
            false -> xa_be_leaf_iv_pass_names(al_cdr(Ps), Backs, al_wrap((J + 1)), Acc)
        end
    end.

%% Collect rule (g) parameters `(j qname step-spec valp)` of header params ps (`i64` or `val`, not the loop word itself).
xa_be_leaf_iv_gparams(Cfg, Idom, H, Pass, Ps, Backs, J, PhiJ, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            Pty = al_str(xa_air_v_param_type(P)),
            Valp = (Pty =:= "val"),
            Ok = case (not (J =:= PhiJ)) of
                true ->
                    case (not al_truthy(xa_be_x64_leaf_in_p(Pn, Pass))) of
                        true ->
                            case Valp of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (Pty =:= "i64") end;
                        false -> nil
                    end;
                false -> nil
            end,
            Sp = case al_truthy(Ok) of
                true -> xa_be_leaf_iv_qstep(Cfg, Idom, H, Pass, Backs, J, xa_be_leaf_iv_ckey(Cfg, Pn), Valp, nil, nil);
                false -> nil
            end,
            xa_be_leaf_iv_gparams(
                Cfg,
                Idom,
                H,
                Pass,
                al_cdr(Ps),
                Backs,
                al_wrap((J + 1)),
                PhiJ,
                case (Sp =:= nil orelse Sp =:= []) of
                    true -> Acc;
                    false -> al_cons([J, Pn, Sp, Valp], Acc)
                end
            )
    end.

%% Swap an ordered compare opcode when flipping operand order (`B op X` -> `X op' B`).
xa_be_leaf_iv_flip_cmp(Op) ->
    case (Op =:= "l.lt") of
        true -> "l.gt";
        false -> case (Op =:= "l.le") of
            true -> "l.ge";
            false -> case (Op =:= "l.gt") of
                true -> "l.lt";
                false -> case (Op =:= "l.ge") of
                    true -> "l.le";
                    false -> ""
                end
            end
        end
    end.

%% Match operand o as a non-pass-through header parameter `(j xk csh coff)`: direct phi `(j k nil 0)`, `-O2`
%% unboxed-IV scaled form `(l.shl phi (imm-i 3))` `(ju ku t 0)`, or constant-offset `(l.add|l.sub X (imm-i c))`
%% `(ja ka nil c)` / `(ja ka nil -c)` (chunked buffer loops `(<= (+ i k) n)`).
xa_be_leaf_iv_hdr_phi(Cfg, Ps, Pass, O) ->
    case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= var)) of
        true ->
            V = al_nth(1, O),
            K = xa_be_leaf_iv_ckey(Cfg, V),
            J = xa_be_leaf_iv_phi_idx(Cfg, Ps, K, 0),
            case (al_truthy(J) andalso
                (not al_truthy(xa_be_x64_leaf_in_p(xa_air_v_param_name(al_nth(J, Ps)), Pass)))) of
                true -> [J, K, nil, 0];
                false -> Si = xa_be_leaf_iv_def(Cfg, V),
                Sop = case al_truthy(Si) of
                    true -> al_str(xa_air_inst_op(Si));
                    false -> ""
                end,
                Sas = case (al_truthy(Si) andalso (xa_be_leaf_iv_ty(Cfg, V) =:= "i64")) of
                    true -> xa_air_inst_args(Si);
                    false -> nil
                end,
                case ((Sop =:= "l.shl") andalso
                    (is_list(Sas) andalso Sas =/= []) andalso
                    al_pairp(al_cdr(Sas)) andalso
                    al_pairp(al_car(Sas)) andalso
                    (al_car(al_car(Sas)) =:= var) andalso
                    (xa_be_leaf_iv_shcnt(al_nth(1, Sas)) =:= 3)) of
                    true -> Ku = xa_be_leaf_iv_ckey(Cfg, al_nth(1, al_car(Sas))),
                    Ju = xa_be_leaf_iv_phi_idx(Cfg, Ps, Ku, 0),
                    case (al_truthy(Ju) andalso
                        (al_str(xa_air_v_param_type(al_nth(Ju, Ps))) =:= "i64") andalso
                        (not al_truthy(xa_be_x64_leaf_in_p(xa_air_v_param_name(al_nth(Ju, Ps)), Pass)))) of
                        true -> [Ju, Ku, true, 0];
                        false -> nil
                    end;
                    false -> case (((Sop =:= "l.add") orelse (Sop =:= "l.sub")) andalso
                        (is_list(Sas) andalso Sas =/= []) andalso
                        al_pairp(al_cdr(Sas))) of
                        true -> xa_be_leaf_iv_hdr_off(Cfg, Ps, Pass, Sop, al_car(Sas), al_nth(1, Sas));
                        false -> nil
                    end
                end
            end;
        false -> nil
    end.

%% Match constant-offset `(l.add|l.sub X (imm-i c))` (either order for `l.add`) against header phi list ps.
xa_be_leaf_iv_hdr_off(Cfg, Ps, Pass, Op, A, B) ->
    Wb = xa_be_leaf_iv_immw(B),
    Wa = case ((Wb =:= nil orelse Wb =:= []) andalso (Op =:= "l.add")) of
        true -> xa_be_leaf_iv_immw(A);
        false -> nil
    end,
    Vo = case al_truthy(Wb) of
        true -> A;
        false -> case al_truthy(Wa) of
            true -> B;
            false -> nil
        end
    end,
    C = case al_truthy(Wb) of
        true -> case (Op =:= "l.sub") of
            true -> (0 - al_car(Wb));
            false -> al_car(Wb)
        end;
        false -> case al_truthy(Wa) of
            true -> al_car(Wa);
            false -> nil
        end
    end,
    K = case (al_truthy(C) andalso (is_list(Vo) andalso Vo =/= []) andalso (al_car(Vo) =:= var)) of
        true -> xa_be_leaf_iv_ckey(Cfg, al_nth(1, Vo));
        false -> nil
    end,
    J = case al_truthy(K) of
        true -> xa_be_leaf_iv_phi_idx(Cfg, Ps, K, 0);
        false -> nil
    end,
    case (al_truthy(J) andalso
        (not al_truthy(xa_be_x64_leaf_in_p(xa_air_v_param_name(al_nth(J, Ps)), Pass)))) of
        true -> [J, K, nil, C];
        false -> nil
    end.

%% Rule (f)/(g) shape match of header h: a map of the loop description, or a map with only "backs"/"pass" when the
%% counted-loop rule is unmatched (its parameters then widen). Accepts `(op X B)`, `(op (l.shl X 3) B)`,
%% `(op (l.add|l.sub X c) B)`, and symmetric forms.
xa_be_leaf_iv_match_loop(Cfg, Idom, H, Backs, Ents) ->
    Blk = xa_air_v_blk_at(maps:get("blks", Cfg, nil), H),
    Ps = xa_air_blk_params(Blk),
    Pass = xa_be_leaf_iv_pass_names(Ps, Backs, 0, nil),
    Base = al_put(al_put(al_put(#{}, "backs", Backs), "ents", Ents), "pass", Pass),
    Tm = xa_air_blk_term(Blk),
    Ta = xa_air_term_args(Tm),
    Cv = case ((al_str(xa_air_term_op(Tm)) =:= "br") andalso
        (is_list(Ta) andalso Ta =/= []) andalso
        al_pairp(al_car(Ta)) andalso
        (al_car(al_car(Ta)) =:= var)) of
        true -> al_nth(1, al_car(Ta));
        false -> nil
    end,
    Ci = case al_truthy(Cv) of
        true -> xa_be_leaf_iv_def(Cfg, Cv);
        false -> nil
    end,
    Op0 = case al_truthy(Ci) of
        true -> al_str(xa_air_inst_op(Ci));
        false -> ""
    end,
    As = case al_truthy(Ci) of
        true -> xa_air_inst_args(Ci);
        false -> nil
    end,
    OrdP = case al_truthy(xa_be_x64_leaf_in_p(Op0, ["l.lt", "l.le", "l.gt", "l.ge"])) of
        true ->
            ((is_list(As) andalso As =/= []) andalso
                al_pairp(al_cdr(As)) andalso
                (xa_be_leaf_iv_oty(Cfg, al_car(As)) =:= "i64") andalso
                (xa_be_leaf_iv_oty(Cfg, al_nth(1, As)) =:= "i64"));
        false -> nil
    end,
    M0 = case al_truthy(OrdP) of
        true -> xa_be_leaf_iv_hdr_phi(Cfg, Ps, Pass, al_car(As));
        false -> nil
    end,
    M1 = case (al_truthy(OrdP) andalso (M0 =:= nil orelse M0 =:= [])) of
        true -> xa_be_leaf_iv_hdr_phi(Cfg, Ps, Pass, al_nth(1, As));
        false -> nil
    end,
    Flip = ((M0 =:= nil orelse M0 =:= []) andalso (not (M1 =:= nil orelse M1 =:= []))),
    Mh = case al_truthy(Flip) of
        true -> M1;
        false -> M0
    end,
    Op = case al_truthy(Flip) of
        true -> xa_be_leaf_iv_flip_cmp(Op0);
        false -> Op0
    end,
    J = case al_truthy(Mh) of
        true -> al_nth(0, Mh);
        false -> nil
    end,
    Xk = case al_truthy(Mh) of
        true -> al_nth(1, Mh);
        false -> nil
    end,
    Csh = case al_truthy(Mh) of
        true -> al_nth(2, Mh);
        false -> nil
    end,
    Coff = case al_truthy(Mh) of
        true -> al_nth(3, Mh);
        false -> 0
    end,
    Bop = case al_truthy(OrdP) of
        true ->
            case al_truthy(Flip) of
                true -> al_car(As);
                false -> al_nth(1, As)
            end;
        false -> nil
    end,
    Pn = case al_truthy(J) of
        true -> xa_air_v_param_name(al_nth(J, Ps));
        false -> nil
    end,
    Valp = case al_truthy(J) of
        true ->
            (al_str(xa_air_v_param_type(al_nth(J, Ps))) =:= "val");
        false -> nil
    end,
    Sr = case al_truthy(J) of
        true -> xa_be_leaf_iv_steps(Cfg, Backs, J, Xk, Valp, nil, nil);
        false -> nil
    end,
    Steps = case al_truthy(Sr) of
        true -> al_car(Sr);
        false -> nil
    end,
    Shl3 = case al_truthy(Sr) of
        true -> al_cdr(Sr);
        false -> nil
    end,
    Inc = case al_truthy(Steps) of true -> xa_be_leaf_iv_all_sign_p(Steps, true); false -> nil end,
    Dec = case al_truthy(Steps) of true -> xa_be_leaf_iv_all_sign_p(Steps, nil); false -> nil end,
    Slot = case (Steps =:= nil orelse Steps =:= []) of
        true -> nil;
        false -> case al_truthy(Inc) of
            true -> case ((Op =:= "l.lt") orelse (Op =:= "l.le")) of
                true -> 1;
                false -> 2
            end;
            false -> case al_truthy(Dec) of
                true -> case ((Op =:= "l.gt") orelse (Op =:= "l.ge")) of
                    true -> 1;
                    false -> 2
                end;
                false -> nil
            end
        end
    end,
    Strict = case al_truthy(Inc) of
        true -> ((Op =:= "l.lt") orelse (Op =:= "l.ge"));
        false -> ((Op =:= "l.gt") orelse (Op =:= "l.le"))
    end,
    Cref = case al_truthy(Slot) of
        true -> xa_be_leaf_iv_slot_ref(xa_be_leaf_iv_succs(Cfg, H), Slot);
        false -> nil
    end,
    C = case al_truthy(Cref) of
        true -> al_nth(1, Cref);
        false -> nil
    end,
    case (al_truthy(C) andalso
        (xa_list_len(xa_be_leaf_iv_preds(Cfg, C)) =:= 1) andalso
        (xa_list_len(Backs) > 0) andalso
        al_truthy(xa_be_leaf_iv_backs_dom_p(Idom, C, Backs)) andalso
        al_truthy(xa_be_leaf_iv_invariant_p(Cfg, Idom, H, Bop, Pass)) andalso
        (not al_truthy(xa_be_x64_leaf_in_p(Pn, Pass)))) of
        true ->
            xa_be_leaf_iv_puts(
                Base,
                [
                    "f",
                    true,
                    "j",
                    J,
                    "pn",
                    Pn,
                    "xk",
                    Xk,
                    "bop",
                    Bop,
                    "slot",
                    Slot,
                    "strict",
                    Strict,
                    "inc",
                    Inc,
                    "steps",
                    Steps,
                    "shl3",
                    Shl3,
                    "csh",
                    Csh,
                    "coff",
                    Coff,
                    "valp",
                    Valp,
                    "c",
                    C,
                    "g",
                    case (al_truthy(Inc) andalso al_truthy(xa_be_leaf_iv_all_eq_p(Steps, al_car(Steps)))) of
                        true -> xa_be_leaf_iv_gparams(Cfg, Idom, H, Pass, Ps, Backs, 0, J, nil);
                        false -> nil
                    end
                ]
            );
        false -> Base
    end.

%% The successor ref of slot k.
xa_be_leaf_iv_slot_ref(Rs, K) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> nil;
        false -> case (al_nth(0, al_car(Rs)) =:= K) of
            true -> al_car(Rs);
            false -> xa_be_leaf_iv_slot_ref(al_cdr(Rs), K)
        end
    end.

%% True when block c dominates every backedge source.
xa_be_leaf_iv_backs_dom_p(Idom, C, Backs) ->
    case (Backs =:= nil orelse Backs =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_iv_dom_p(Idom, C, al_car(al_car(Backs)))) of
            true -> xa_be_leaf_iv_backs_dom_p(Idom, C, al_cdr(Backs));
            false -> nil
        end
    end.

%% Map every loop header (a block with a backedge predecessor) to its loop description.
xa_be_leaf_iv_loops(Cfg, Rpo, Idom, Acc) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Acc;
        false ->
            H = al_car(Rpo),
            Sp = xa_be_leaf_iv_split_preds(xa_be_leaf_iv_preds(Cfg, H), H, Idom, nil, nil, nil),
            xa_be_leaf_iv_loops(
                Cfg,
                al_cdr(Rpo),
                Idom,
                case al_null(al_car(Sp)) of
                    true -> Acc;
                    false -> al_put(Acc, H, xa_be_leaf_iv_match_loop(Cfg, Idom, H, al_car(Sp), al_cdr(Sp)))
                end
            )
    end.

%% Hull of a list of AVs ('bot when empty).
xa_be_leaf_iv_hull(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_be_leaf_iv_hull(al_cdr(Xs), xa_be_leaf_iv_join(Acc, al_car(Xs)))
    end.

%% Join of a list of b1 constants: the common constant, or nil.
xa_be_leaf_iv_b1_join(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_null(al_car(Xs)) of
            true -> nil;
            false -> case al_truthy(xa_be_leaf_iv_all_same_p(al_cdr(Xs), al_car(Xs))) of
                true -> al_car(Xs);
                false -> nil
            end
        end
    end.

xa_be_leaf_iv_all_same_p(Xs, X) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (al_car(Xs) =:= X) of
            true -> xa_be_leaf_iv_all_same_p(al_cdr(Xs), X);
            false -> nil
        end
    end.

%% Feasible incoming refs of block b: `(p slot args env)` for every reached predecessor whose edge is not 'bot.
xa_be_leaf_iv_feasible(St, Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            R = al_car(Ps),
            E = case maps:is_key(al_nth(0, R), maps:get("reach", St, nil)) of
                true -> xa_be_leaf_iv_edge_env(St, al_nth(0, R), al_nth(1, R));
                false -> bot
            end,
            xa_be_leaf_iv_feasible(
                St,
                al_cdr(Ps),
                case (E =:= bot) of
                    true -> Acc;
                    false -> al_cons([al_nth(0, R), al_nth(1, R), al_nth(2, R), E], Acc)
                end
            )
    end.

%% Contribution of argument a (to a parameter of type pty) evaluated at the end of its predecessor under env e.
xa_be_leaf_iv_contrib(St, Pty, A, E) ->
    case (Pty =:= "b1") of
        true -> xa_be_leaf_iv_b1_of(St, A);
        false -> xa_be_leaf_iv_opv_env(St, E, A)
    end.

%% Contributions at parameter position j from refs rs.
xa_be_leaf_iv_contribs(St, Rs, J, Pty, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_iv_contribs(
                St,
                al_cdr(Rs),
                J,
                Pty,
                al_cons(xa_be_leaf_iv_contrib(St, Pty, al_nth(J, al_nth(2, al_car(Rs))), al_nth(3, al_car(Rs))), Acc)
            )
    end.

%% Synthetic entry-edge seed of function parameter pn (Section 3.3): its representation-tag seed, top otherwise.
xa_be_leaf_iv_seed_of(St, Pn, Pty) ->
    Sd = maps:get("seeds", St, nil),
    case (Pty =:= "b1") of
        true -> nil;
        false -> case (maps:is_key(Pn, Sd) andalso (not al_null(maps:get(Pn, Sd, nil)))) of
            true -> maps:get(Pn, Sd, nil);
            false -> xa_be_leaf_iv_top()
        end
    end.

%% Rule (f) closed form at header h from entry-side hull `eh` of the loop word and bound AV bv:
%% `(hdr cont cont-bot xmax ilo)` or nil when the overflow precondition fails (rule unmatched).
xa_be_leaf_iv_closed_f(Lp, Eh, Bv) ->
    Steps = maps:get("steps", Lp, nil),
    Shl3 = maps:get("shl3", Lp, nil),
    Csh = maps:get("csh", Lp, nil),
    Coff0 = maps:get("coff", Lp, nil),
    Coff = case is_number(Coff0) of
        true -> Coff0;
        false -> 0
    end,
    Zs = xa_be_leaf_iv_steps_z8_p(Steps),
    Zx = case al_truthy(xa_be_leaf_iv_z(Eh)) of true -> Zs; false -> nil end,
    Zb = xa_be_leaf_iv_z(Bv),
    Ilo = xa_be_leaf_iv_lo(Eh),
    Ihi = xa_be_leaf_iv_hi(Eh),
    Smin = xa_be_leaf_iv_smin(),
    Smax = xa_be_leaf_iv_smax(),
    case (al_truthy(maps:get("valp", Lp, nil)) andalso (not al_truthy(Zx))) of
        true -> nil;
        false -> case (al_truthy(Csh) andalso (((8 * Ilo) < Smin) orelse ((8 * Ihi) > Smax))) of
            true -> nil;
            false -> case ((not (Coff == 0)) andalso (((Ilo + Coff) < Smin) orelse ((Ihi + Coff) > Smax))) of
                true -> nil;
                false -> case al_truthy(maps:get("inc", Lp, nil)) of
                    true -> Smx = xa_be_leaf_iv_list_max(Steps),
                    Bhi = xa_be_leaf_iv_hi(Bv),
                    Xmax = case al_truthy(Csh) of
                        true -> xa_be_leaf_iv_fdiv(
                            case al_truthy(maps:get("strict", Lp, nil)) of
                                true -> (Bhi - 1);
                                false -> Bhi
                            end,
                            8
                        );
                        false -> case (not al_truthy(maps:get("strict", Lp, nil))) of
                            true -> (Bhi - Coff);
                            false -> case (al_truthy(Zx) andalso al_truthy(Zb) andalso (al_mod(Coff, 8) == 0)) of
                                true -> ((Bhi - 8) - Coff);
                                false -> ((Bhi - 1) - Coff)
                            end
                        end
                    end,
                    Hhi = xa_be_leaf_iv_max(Ihi, (Xmax + Smx)),
                    CoffOk = ((Coff == 0) orelse (((Ilo + Coff) >= Smin) andalso ((Hhi + Coff) =< Smax))),
                    ShOk = case al_truthy(Csh) of
                        true -> (((8 * Ilo) >= Smin) andalso ((8 * Hhi) =< Smax));
                        false -> case al_truthy(Shl3) of
                            true -> (((8 * Ilo) >= Smin) andalso ((8 * (Xmax + Smx)) =< Smax));
                            false -> true
                        end
                    end,
                    case (Xmax < Ilo) of
                        true -> [xa_be_leaf_iv_sv(true, Ilo, Ihi, Zx), bot, true, Xmax, Ilo];
                        false -> case (al_truthy(CoffOk) andalso al_truthy(ShOk) andalso ((Xmax + Smx) =< Smax)) of
                            true -> [xa_be_leaf_iv_sv(true, Ilo, Hhi, Zx), xa_be_leaf_iv_sv(true, Ilo, Xmax, Zx), nil, Xmax, Ilo];
                            false -> nil
                        end
                    end;
                    false -> Smn = xa_be_leaf_iv_list_min(Steps),
                    Blo = xa_be_leaf_iv_lo(Bv),
                    Xmin = case al_truthy(Csh) of
                        true -> xa_be_leaf_iv_fdiv(
                            (Blo + case al_truthy(maps:get("strict", Lp, nil)) of
                                true -> 8;
                                false -> 7
                            end),
                            8
                        );
                        false -> case (not al_truthy(maps:get("strict", Lp, nil))) of
                            true -> (Blo - Coff);
                            false -> case (al_truthy(Zx) andalso al_truthy(Zb) andalso (al_mod(Coff, 8) == 0)) of
                                true -> ((Blo + 8) - Coff);
                                false -> ((Blo + 1) - Coff)
                            end
                        end
                    end,
                    Hlo = xa_be_leaf_iv_min(Ilo, (Xmin + Smn)),
                    CoffOk_1 = ((Coff == 0) orelse (((Hlo + Coff) >= Smin) andalso ((Ihi + Coff) =< Smax))),
                    ShOk_1 = case al_truthy(Csh) of
                        true -> (((8 * Hlo) >= Smin) andalso ((8 * Ihi) =< Smax));
                        false -> case al_truthy(Shl3) of
                            true -> (((8 * (Xmin + Smn)) >= Smin) andalso ((8 * Ihi) =< Smax));
                            false -> true
                        end
                    end,
                    case (Xmin > Ihi) of
                        true -> [xa_be_leaf_iv_sv(true, Ilo, Ihi, Zx), bot, true, Xmin, Ihi];
                        false -> case (al_truthy(CoffOk_1) andalso al_truthy(ShOk_1) andalso ((Xmin + Smn) >= Smin)) of
                            true -> [xa_be_leaf_iv_sv(true, Hlo, Ihi, Zx), xa_be_leaf_iv_sv(true, Xmin, Ihi, Zx), nil, Xmin, Ihi];
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% True when every step is a multiple of 8.
xa_be_leaf_iv_steps_z8_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (al_mod(al_car(Xs), 8) == 0) of
            true -> xa_be_leaf_iv_steps_z8_p(al_cdr(Xs));
            false -> nil
        end
    end.

xa_be_leaf_iv_list_max(Xs) ->
    xa_be_leaf_iv_list_ext(al_cdr(Xs), al_car(Xs), true).

xa_be_leaf_iv_list_ext(Xs, Acc, MaxP) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            xa_be_leaf_iv_list_ext(
                al_cdr(Xs),
                case al_truthy(MaxP) of
                    true -> xa_be_leaf_iv_max(Acc, al_car(Xs));
                    false -> xa_be_leaf_iv_min(Acc, al_car(Xs))
                end,
                MaxP
            )
    end.

xa_be_leaf_iv_list_min(Xs) ->
    xa_be_leaf_iv_list_ext(al_cdr(Xs), al_car(Xs), nil).

%% Rule (g) closed form of a lockstep `i64` parameter with entry hull qh, step c, loop step s, and rule (f) result fr:
%% `(hdr . cont)`, or nil when `qhi + c*(T + 1)` leaves the signed word (q then widens).
%% Rule (g) closed form for lockstep parameter with entry hull `qh`, non-negative step AV `cav` (`valp` requires Z),
%% loop step `s > 0`, and matched rule (f) result `fr`: `(hdr . cont)` or nil.
xa_be_leaf_iv_closed_g(Qh, Cav, Valp, S, Fr) ->
    Clo = xa_be_leaf_iv_lo(Cav),
    Chi = xa_be_leaf_iv_hi(Cav),
    Zq = case al_truthy(xa_be_leaf_iv_z(Qh)) of true -> xa_be_leaf_iv_z(Cav); false -> nil end,
    Qlo = xa_be_leaf_iv_lo(Qh),
    Qhi = xa_be_leaf_iv_hi(Qh),
    case ((Clo < 0) orelse (al_truthy(Valp) andalso (not al_truthy(Zq)))) of
        true -> nil;
        false -> case al_truthy(al_nth(2, Fr)) of
            true -> al_cons(xa_be_leaf_iv_sv(true, Qlo, Qhi, Zq), bot);
            false -> Tt = xa_be_leaf_iv_fdiv((al_nth(3, Fr) - al_nth(4, Fr)), S),
            Top1 = (Qhi + (Chi * (Tt + 1))),
            case (Top1 =< xa_be_leaf_iv_smax()) of
                true -> al_cons(xa_be_leaf_iv_sv(true, Qlo, Top1, Zq), xa_be_leaf_iv_sv(true, Qlo, (Qhi + (Chi * Tt)), Zq));
                false -> nil
            end
        end
    end.

%% Entry refinement map of block b from its feasible refs frs: the edge env of a single feasible ref (that edge
%% dominates b), otherwise the env of b's immediate dominator; the entry block has none.
xa_be_leaf_iv_blk_env(St, B, Frs) ->
    case (B =:= 0) of
        true -> #{};
        false -> case ((is_list(Frs) andalso Frs =/= []) andalso al_null(al_cdr(Frs))) of
            true -> al_nth(3, al_car(Frs));
            false -> Idom = maps:get("idom", St, nil),
            case maps:is_key(B, Idom) of
                true -> xa_be_leaf_iv_env(St, maps:get(B, Idom, nil));
                false -> #{}
            end
        end
    end.

%% Refs among frs whose source is NOT dominated by header h (entry-side contributions).
xa_be_leaf_iv_ents(St, H, Frs, Acc) ->
    case (Frs =:= nil orelse Frs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_be_leaf_iv_dom_p(maps:get("idom", St, nil), H, al_nth(0, al_car(Frs)))) of
            true -> xa_be_leaf_iv_ents(St, H, al_cdr(Frs), Acc);
            false -> xa_be_leaf_iv_ents(St, H, al_cdr(Frs), al_cons(al_car(Frs), Acc))
        end
    end.

%% Parameter results of block b: `(plist efacts)` where plist holds `(name type kind value)` (kind 'join / 'cf /
%% 'widen) and efacts is nil or `(slot . refmap-or-bot)` for a matched counted loop's continuation edge.
xa_be_leaf_iv_params_eval(St, B, Frs, Env) ->
    Cfg = maps:get("cfg", St, nil),
    Ps = xa_air_blk_params(xa_air_v_blk_at(maps:get("blks", Cfg, nil), B)),
    Lps = maps:get("loops", St, nil),
    Lp = case (maps:is_key(B, Lps) andalso (not maps:is_key(B, maps:get("um", St, nil)))) of
        true -> maps:get(B, Lps, nil);
        false -> nil
    end,
    Ents = case al_truthy(Lp) of
        true -> xa_be_leaf_iv_ents(St, B, Frs, nil);
        false -> Frs
    end,
    Fp = case al_truthy(Lp) of true -> maps:get("f", Lp, nil); false -> nil end,
    J0 = case al_truthy(Fp) of
        true -> maps:get("j", Lp, nil);
        false -> -1
    end,
    Eh = case al_truthy(Fp) of
        true -> xa_be_leaf_iv_hull(xa_be_leaf_iv_pcontribs(St, B, Ents, J0, Ps), bot);
        false -> bot
    end,
    Fr = case (al_truthy(Fp) andalso (not (Eh =:= bot))) of
        true -> xa_be_leaf_iv_closed_f(Lp, Eh, xa_be_leaf_iv_opv_env(St, Env, maps:get("bop", Lp, nil)));
        false -> nil
    end,
    Gs = case al_truthy(Fr) of
        true -> xa_be_leaf_iv_gvals(St, B, Ents, Env, Ps, Lp, Fr, maps:get("g", Lp, nil), nil);
        false -> nil
    end,
    [
        xa_be_leaf_iv_plist(St, B, Frs, Ents, Ps, Ps, 0, Lp, Fr, Gs, nil),
        case al_truthy(Fr) of
            true ->
                al_cons(maps:get("slot", Lp, nil), case al_truthy(al_nth(2, Fr)) of
            true -> bot;
            false -> xa_be_leaf_iv_gfacts(Cfg, Gs, al_put(#{}, maps:get("xk", Lp, nil), al_nth(1, Fr)))
        end);
            false -> nil
        end
    ].

%% Contributions at parameter j of block b from refs rs, plus the synthetic entry edge when b is the entry block.
xa_be_leaf_iv_pcontribs(St, B, Rs, J, Ps) ->
    P = al_nth(J, Ps),
    Pty = al_str(xa_air_v_param_type(P)),
    Cs = xa_be_leaf_iv_contribs(St, Rs, J, Pty, nil),
    case (B =:= 0) of
        true -> al_cons(xa_be_leaf_iv_seed_of(St, xa_air_v_param_name(P), Pty), Cs);
        false -> Cs
    end.

%% Hull of step AVs across all latch entries `ps` (`(lb . sv-or-spec)`), or nil when any latch is unreachable yet.
xa_be_leaf_iv_gstep_latches(St, Env, Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true ->
            case (Acc =:= bot) of
                true -> nil;
                false -> Acc
            end;
        false ->
            It = al_car(Ps),
            Lb = al_car(It),
            Sv = al_cdr(It),
            case (not maps:is_key(Lb, maps:get("reach", St, nil))) of
                true -> nil;
                false ->
                    Av = case is_list(Sv) of
                        true -> xa_be_leaf_iv_opv_env(St, xa_be_leaf_iv_env(St, Lb), [var, Sv]);
                        false -> case ((is_list(Sv) andalso Sv =/= []) andalso (al_car(Sv) =:= imm)) of
                            true -> xa_be_leaf_iv_const(al_cdr(Sv));
                            false -> case ((is_list(Sv) andalso Sv =/= []) andalso (al_car(Sv) =:= var)) of
                                true -> xa_be_leaf_iv_opv_env(St, Env, [var, al_cdr(Sv)]);
                                false -> xa_be_leaf_iv_top()
                            end
                        end
                    end,
                    xa_be_leaf_iv_gstep_latches(St, Env, al_cdr(Ps), xa_be_leaf_iv_join(Acc, Av))
            end
    end.

%% Rule (g) values `(j qname hdr cont)` of the lockstep parameters gl whose closed form exists.
xa_be_leaf_iv_gvals(St, B, Ents, Env, Ps, Lp, Fr, Gl, Acc) ->
    case (Gl =:= nil orelse Gl =:= []) of
        true -> lists:reverse(Acc);
        false ->
            G = al_car(Gl),
            Sp = al_nth(2, G),
            Cav = case (al_car(Sp) =:= imm) of
                true -> xa_be_leaf_iv_const(al_cdr(Sp));
                false -> case (al_car(Sp) =:= var) of
                    true -> xa_be_leaf_iv_opv_env(St, Env, [var, al_cdr(Sp)]);
                    false -> case (al_car(Sp) =:= latches) of
                        true -> xa_be_leaf_iv_gstep_latches(St, Env, al_cdr(Sp), bot);
                        false -> nil
                    end
                end
            end,
            Qh = xa_be_leaf_iv_hull(xa_be_leaf_iv_pcontribs(St, B, Ents, al_nth(0, G), Ps), bot),
            Cg = case ((Cav =:= nil orelse Cav =:= []) orelse (Qh =:= bot)) of
                true -> nil;
                false -> xa_be_leaf_iv_closed_g(Qh, Cav, al_nth(3, G), al_car(maps:get("steps", Lp, nil)), Fr)
            end,
            xa_be_leaf_iv_gvals(
                St,
                B,
                Ents,
                Env,
                Ps,
                Lp,
                Fr,
                al_cdr(Gl),
                case (Cg =:= nil orelse Cg =:= []) of
                    true -> Acc;
                    false -> al_cons([al_nth(0, G), al_nth(1, G), al_car(Cg), al_cdr(Cg)], Acc)
                end
            )
    end.

%% Add each rule (g) continuation fact to refinement map m.
xa_be_leaf_iv_gfacts(Cfg, Gs, M) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> M;
        false ->
            xa_be_leaf_iv_gfacts(
                Cfg,
                al_cdr(Gs),
                al_put(M, xa_be_leaf_iv_ckey(Cfg, al_nth(1, al_car(Gs))), al_nth(3, al_car(Gs)))
            )
    end.

%% Rule (g) entry for parameter index j, or nil.
xa_be_leaf_iv_gfind(Gs, J) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> nil;
        false -> case (al_nth(0, al_car(Gs)) =:= J) of
            true -> al_car(Gs);
            false -> xa_be_leaf_iv_gfind(al_cdr(Gs), J)
        end
    end.

%% Per-parameter results in order (aps is the full parameter list, ps its unvisited tail at index j).
xa_be_leaf_iv_plist(St, B, Frs, Ents, Aps, Ps, J, Lp, Fr, Gs, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            Pty = al_str(xa_air_v_param_type(P)),
            G = xa_be_leaf_iv_gfind(Gs, J),
            R = case (Pty =:= "b1") of
                true -> [join, xa_be_leaf_iv_b1_join(xa_be_leaf_iv_pcontribs(St, B, Frs, J, Aps))];
                false -> case (al_truthy(Fr) andalso (J =:= maps:get("j", Lp, nil))) of
                    true -> [cf, al_nth(0, Fr)];
                    false -> case al_truthy(G) of
                        true -> [cf, al_nth(2, G)];
                        false -> case (al_truthy(Lp) andalso al_truthy(xa_be_x64_leaf_in_p(Pn, maps:get("pass", Lp, nil)))) of
                            true -> [join, xa_be_leaf_iv_hull(xa_be_leaf_iv_pcontribs(St, B, Ents, J, Aps), bot)];
                            false -> case al_truthy(Lp) of
                                true -> [widen, xa_be_leaf_iv_hull(xa_be_leaf_iv_pcontribs(St, B, Frs, J, Aps), bot)];
                                false -> [join, xa_be_leaf_iv_hull(xa_be_leaf_iv_pcontribs(St, B, Frs, J, Aps), bot)]
                            end
                        end
                    end
                end
            end,
            xa_be_leaf_iv_plist(
                St,
                B,
                Frs,
                Ents,
                Aps,
                al_cdr(Ps),
                al_wrap((J + 1)),
                Lp,
                Fr,
                Gs,
                al_cons([Pn, Pty, al_nth(0, R), al_nth(1, R)], Acc)
            )
    end.

%% Store one block parameter result under the per-SSA widening budget (Neon R4-3): at most 4 `(S, U)` growths per
%% round (a 5th is absorbing top), unmatched loop-header parameters widen still-growing bounds after 2 visits.
%% Returns `(st . changed-p)`.
xa_be_leaf_iv_put_param(St, Pe) ->
    Pn = al_nth(0, Pe),
    Pty = al_nth(1, Pe),
    Kind = al_nth(2, Pe),
    Val = al_nth(3, Pe),
    case (Pty =:= "b1") of
        true ->
            Bc = maps:get("bc", St, nil),
            Old = case maps:is_key(Pn, Bc) of
                true -> maps:get(Pn, Bc, nil);
                false -> none
            end,
            V = case (Old =:= none) of
                true -> Val;
                false -> case (Old =:= Val) of
                    true -> Val;
                    false -> nil
                end
            end,
            al_cons(al_put(St, "bc", al_put(Bc, Pn, V)), (not (Old =:= V)));
        false ->
            Vals = maps:get("vals", St, nil),
            Old_1 = case maps:is_key(Pn, Vals) of
                true -> maps:get(Pn, Vals, nil);
                false -> bot
            end,
            Nv = case (Val =:= bot) of
                true -> xa_be_leaf_iv_top();
                false -> Val
            end,
            V0 = case (Kind =:= cf) of
                true -> Nv;
                false -> xa_be_leaf_iv_join(Old_1, Nv)
            end,
            Sug = ((not (Old_1 =:= bot)) andalso
                (not al_truthy(xa_be_leaf_iv_leq(
                    xa_be_leaf_iv_norm(
                        xa_be_leaf_iv_lo(V0),
                        xa_be_leaf_iv_hi(V0),
                        xa_be_leaf_iv_ulo(V0),
                        xa_be_leaf_iv_uhi(V0),
                        nil
                    ),
                    xa_be_leaf_iv_norm(
                        xa_be_leaf_iv_lo(Old_1),
                        xa_be_leaf_iv_hi(Old_1),
                        xa_be_leaf_iv_ulo(Old_1),
                        xa_be_leaf_iv_uhi(Old_1),
                        nil
                    )
                )))),
            Gm = maps:get("grow", St, nil),
            Gn = case al_truthy(Sug) of
                true -> al_wrap((case maps:is_key(Pn, Gm) of
    true -> maps:get(Pn, Gm, nil);
    false -> 0
end + 1));
                false -> case maps:is_key(Pn, Gm) of
                    true -> maps:get(Pn, Gm, nil);
                    false -> 0
                end
            end,
            Vm = maps:get("vis", St, nil),
            Vn = al_wrap((case maps:is_key(Pn, Vm) of
    true -> maps:get(Pn, Vm, nil);
    false -> 0
end + 1)),
            V_1 = case (Gn > 4) of
                true -> xa_be_leaf_iv_top();
                false -> case ((Kind =:= widen) andalso al_truthy(Sug) andalso (Gn > 1)) of
                    true -> case al_truthy(xa_be_leaf_iv_z(V0)) of
                        true ->
                            Wlo = case (xa_be_leaf_iv_lo(V0) < xa_be_leaf_iv_lo(Old_1)) of
                                true -> xa_be_leaf_iv_smin();
                                false -> xa_be_leaf_iv_lo(Old_1)
                            end,
                            Whi = case (xa_be_leaf_iv_hi(V0) > xa_be_leaf_iv_hi(Old_1)) of
                                true -> xa_be_leaf_iv_smax();
                                false -> xa_be_leaf_iv_hi(Old_1)
                            end,
                            xa_be_leaf_iv_sv(true, Wlo, Whi, true);
                        false -> xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), 0, xa_be_leaf_iv_umax(), nil)
                    end;
                    false -> V0
                end
            end,
            al_cons(al_put(al_put(al_put(St, "vals", al_put(Vals, Pn, V_1)), "grow", al_put(Gm, Pn, Gn)), "vis", al_put(Vm, Pn, Vn)), (not ((not (Old_1 =:= bot)) andalso al_truthy(xa_be_leaf_iv_eqv(V_1, Old_1)))))
    end.

%% Store all parameter results; `(st . changed-keys)`.
xa_be_leaf_iv_put_params(St, Pl, Chg) ->
    case (Pl =:= nil orelse Pl =:= []) of
        true -> al_cons(St, Chg);
        false ->
            R = xa_be_leaf_iv_put_param(St, al_car(Pl)),
            xa_be_leaf_iv_put_params(
                al_car(R),
                al_cdr(Pl),
                case al_truthy(al_cdr(R)) of
                    true -> al_cons(al_nth(0, al_car(Pl)), Chg);
                    false -> Chg
                end
            )
    end.

%% Store instruction facts monotonically (AVs join, a b1 constant that changes becomes unknown); `(st . changed-keys)`.
xa_be_leaf_iv_put_facts(St, Fs, Chg) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> al_cons(St, Chg);
        false ->
            F = al_car(Fs),
            case (al_nth(0, F) =:= bc) of
                true ->
                    Bc = maps:get("bc", St, nil),
                    Old = case maps:is_key(al_nth(1, F), Bc) of
                        true -> maps:get(al_nth(1, F), Bc, nil);
                        false -> none
                    end,
                    V = case (Old =:= none) of
                        true -> al_nth(2, F);
                        false -> case (Old =:= al_nth(2, F)) of
                            true -> Old;
                            false -> nil
                        end
                    end,
                    xa_be_leaf_iv_put_facts(
                        al_put(St, "bc", al_put(Bc, al_nth(1, F), V)),
                        al_cdr(Fs),
                        case (not (Old =:= V)) of
                            true -> al_cons(al_nth(1, F), Chg);
                            false -> Chg
                        end
                    );
                false ->
                    Vals = maps:get("vals", St, nil),
                    Old_1 = case maps:is_key(al_nth(1, F), Vals) of
                        true -> maps:get(al_nth(1, F), Vals, nil);
                        false -> bot
                    end,
                    V_1 = xa_be_leaf_iv_join(Old_1, al_nth(2, F)),
                    xa_be_leaf_iv_put_facts(
                        al_put(St, "vals", al_put(Vals, al_nth(1, F), V_1)),
                        al_cdr(Fs),
                        case ((Old_1 =:= bot) orelse (not al_truthy(xa_be_leaf_iv_eqv(V_1, Old_1)))) of
                            true -> al_cons(al_nth(1, F), Chg);
                            false -> Chg
                        end
                    )
            end
    end.

%% Evaluate and store instructions i..n-1 of a block under env; `(st . changed-keys)`.
xa_be_leaf_iv_put_insts(St, Env, Insts, I, N, Chg) ->
    case (I >= N) of
        true -> al_cons(St, Chg);
        false ->
            R = xa_be_leaf_iv_put_facts(St, xa_be_leaf_iv_inst_eval(St, Env, xa_air_v_inst_at(Insts, I)), Chg),
            xa_be_leaf_iv_put_insts(al_car(R), Env, Insts, al_wrap((I + 1)), N, al_cdr(R))
    end.

%% Equality of two refinement maps (or 'bot).
xa_be_leaf_iv_env_eq(A, B) ->
    case ((A =:= bot) orelse (B =:= bot)) of
        true -> (A =:= B);
        false -> case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
            true -> ((A =:= nil orelse A =:= []) andalso (B =:= nil orelse B =:= []));
            false -> case (not (al_len(A) =:= al_len(B))) of
                true -> nil;
                false -> xa_be_leaf_iv_env_eq_ks(A, B, maps:keys(A))
            end
        end
    end.

xa_be_leaf_iv_env_eq_ks(A, B, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case (maps:is_key(al_car(Ks), B) andalso
            al_truthy(xa_be_leaf_iv_eqv(maps:get(al_car(Ks), A, nil), maps:get(al_car(Ks), B, nil)))) of
            true -> xa_be_leaf_iv_env_eq_ks(A, B, al_cdr(Ks));
            false -> nil
        end
    end.

%% Published outgoing edge-env list for block b (slots 1 and 2 for `br`, slot 0 for other blocks with successors).
xa_be_leaf_iv_out_eenvs(St, B) ->
    Cfg = maps:get("cfg", St, nil),
    Tm = xa_air_blk_term(xa_air_v_blk_at(maps:get("blks", Cfg, nil), B)),
    case (al_str(xa_air_term_op(Tm)) =:= "br") of
        true -> [xa_be_leaf_iv_edge_env(St, B, 1), xa_be_leaf_iv_edge_env(St, B, 2)];
        false -> case al_pairp(xa_be_leaf_iv_succs(Cfg, B)) of
            true -> [xa_be_leaf_iv_edge_env(St, B, 0)];
            false -> nil
        end
    end.

xa_be_leaf_iv_eenvs_eq(A, B) ->
    case ((A =:= nil orelse A =:= []) andalso (B =:= nil orelse B =:= [])) of
        true -> true;
        false -> case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
            true -> nil;
            false -> case al_truthy(xa_be_leaf_iv_env_eq(al_car(A), al_car(B))) of
                true -> xa_be_leaf_iv_eenvs_eq(al_cdr(A), al_cdr(B));
                false -> nil
            end
        end
    end.

%% Visit block b: recompute its env, parameters (joins, closed forms, budget), instruction facts, counted-loop
%% continuation facts, and outgoing edge-envs. Returns `(st . blocks-to-enqueue)`.
xa_be_leaf_iv_visit(St, B) ->
    Cfg = maps:get("cfg", St, nil),
    Frs = xa_be_leaf_iv_feasible(St, xa_be_leaf_iv_preds(Cfg, B), nil),
    case ((not (B =:= 0)) andalso (Frs =:= nil orelse Frs =:= [])) of
        true -> [St];
        false ->
            First = (not maps:is_key(B, maps:get("reach", St, nil))),
            Env = xa_be_leaf_iv_blk_env(St, B, Frs),
            EnvChg = case First of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not al_truthy(xa_be_leaf_iv_env_eq(Env, xa_be_leaf_iv_env(St, B))))
            end,
            Imp1 = xa_be_leaf_iv_blk_imp(St, B, Frs, Env),
            ImpChg = case First of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    (not al_truthy(xa_be_leaf_iv_imp_eq(Imp1, xa_be_leaf_iv_imp_of(St, B))))
            end,
            St1 = al_put(al_put(al_put(St, "reach", al_put(maps:get("reach", St, nil), B, true)), "env", al_put(maps:get("env", St, nil), B, Env)), "imp", al_put(maps:get("imp", St, nil), B, Imp1)),
            Pe = xa_be_leaf_iv_params_eval(St1, B, Frs, Env),
            R2 = xa_be_leaf_iv_put_params(St1, al_nth(0, Pe), nil),
            Efk = case al_truthy(al_nth(1, Pe)) of
                true -> (al_str(B) ++ ":" ++ al_str(al_car(al_nth(1, Pe))));
                false -> nil
            end,
            Ef0 = maps:get("ef", al_car(R2), nil),
            Stale = xa_be_leaf_iv_ef_stale(Ef0, B, Efk),
            Ef = xa_be_leaf_iv_ef_drop(Ef0, Stale),
            EfChg = case (is_list(Stale) andalso Stale =/= []) of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    case al_truthy(Efk) of
                        true ->
                            ((not maps:is_key(Efk, Ef)) orelse
                                (not al_truthy(xa_be_leaf_iv_env_eq(maps:get(Efk, Ef, nil), al_cdr(al_nth(1, Pe))))));
                        false -> nil
                    end
            end,
            St3 = al_put(al_car(R2), "ef", case al_truthy(Efk) of
    true -> al_put(Ef, Efk, al_cdr(al_nth(1, Pe)));
    false -> Ef
end),
            Insts = xa_air_blk_insts(xa_air_v_blk_at(maps:get("blks", Cfg, nil), B)),
            R4 = xa_be_leaf_iv_put_insts(St3, Env, Insts, 0, xa_air_v_ninsts(Insts), nil),
            St4 = al_car(R4),
            Ee = xa_be_leaf_iv_out_eenvs(St4, B),
            Eem = maps:get("eenv", St4, nil),
            EeChg = case First of
                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                _ ->
                    ((not maps:is_key(B, Eem)) orelse
                        (not al_truthy(xa_be_leaf_iv_eenvs_eq(Ee, maps:get(B, Eem, nil)))))
            end,
            St5 = case al_truthy(EeChg) of
                true -> al_put(St4, "eenv", al_put(Eem, B, Ee));
                false -> St4
            end,
            Ck = xa_append_fast(al_cdr(R2), al_cdr(R4)),
            case (al_truthy(First) orelse
                al_truthy(EnvChg) orelse
                al_truthy(ImpChg) orelse
                al_truthy(EfChg) orelse
                al_truthy(EeChg) orelse
                (is_list(Ck) andalso Ck =/= [])) of
                true -> al_cons(St5, xa_be_leaf_iv_dependents_ck(St5, B, Ck));
                false -> [St5]
            end
    end.

%% Keys of the continuation-edge facts `b:1` / `b:2` stored in ef for header b other than efk (the slot the current
%% visit matched, nil when rule (f) is unmatched or its closed form failed): every such fact is stale and must go.
xa_be_leaf_iv_ef_stale(Ef, B, Efk) ->
    K1 = (al_str(B) ++ ":1"),
    K2 = (al_str(B) ++ ":2"),
    xa_append_fast(
        case (maps:is_key(K1, Ef) andalso (not (K1 =:= Efk))) of
            true -> [K1];
            false -> nil
        end,
        case (maps:is_key(K2, Ef) andalso (not (K2 =:= Efk))) of
            true -> [K2];
            false -> nil
        end
    ).

%% ef without the keys ks.
xa_be_leaf_iv_ef_drop(Ef, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Ef;
        false -> xa_be_leaf_iv_ef_drop(maps:remove(al_car(Ks), Ef), al_cdr(Ks))
    end.

%% Blocks to revisit after block b changed: CFG successors, dominator children (inheriting env/imp from b), and
%% readers of only the keys `ck` whose stored `vals`/`bc` entry actually changed (preventing O(V^2) wakeups from
%% unchanged `l.val.bits`/`h.refine` aliases).
xa_be_leaf_iv_dependents_ck(St, B, Ck) ->
    Cfg = maps:get("cfg", St, nil),
    S1 = xa_be_leaf_iv_ref_tgts(xa_be_leaf_iv_succs(Cfg, B), nil),
    S2 = case (Ck =:= nil orelse Ck =:= []) of
        true -> S1;
        false -> xa_be_leaf_iv_readers(St, Ck, S1)
    end,
    Kids = maps:get("kids", St, nil),
    xa_append_fast(
        case maps:is_key(B, Kids) of
            true -> maps:get(B, Kids, nil);
            false -> nil
        end,
        S2
    ).

%% Targets of successor refs rs.
xa_be_leaf_iv_ref_tgts(Rs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false -> xa_be_leaf_iv_ref_tgts(al_cdr(Rs), al_cons(al_nth(1, al_car(Rs)), Acc))
    end.

%% Blocks reading any name congruent (same key) to a name of nms (including blocks whose `imp` map mentions key k).
xa_be_leaf_iv_readers(St, Nms, Acc) ->
    case (Nms =:= nil orelse Nms =:= []) of
        true -> Acc;
        false ->
            Ku = maps:get("kuses", St, nil),
            K = xa_be_leaf_iv_ckey(maps:get("cfg", St, nil), al_car(Nms)),
            A1 = xa_append_fast(
                case maps:is_key(K, Ku) of
                    true -> maps:get(K, Ku, nil);
                    false -> nil
                end,
                Acc
            ),
            A2 = case (al_truthy(xa_be_x64_leaf_in_p(K, maps:get("imp-ns", St, nil))) orelse
                al_truthy(xa_be_x64_leaf_in_p(K, maps:get("imp-ps", St, nil)))) of
                true -> xa_be_leaf_iv_imp_readers(maps:get("imp", St, nil), maps:keys(maps:get("imp", St, nil)), K, A1);
                false -> A1
            end,
            xa_be_leaf_iv_readers(St, al_cdr(Nms), A2)
    end.

xa_be_leaf_iv_imp_readers(Imp, Bs, K, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Acc;
        false ->
            Im = maps:get(al_car(Bs), Imp, nil),
            xa_be_leaf_iv_imp_readers(
                Imp,
                al_cdr(Bs),
                K,
                case ((al_len(Im) > 0) andalso al_truthy(xa_be_leaf_iv_imp_mentions_p(Im, maps:keys(Im), K))) of
                    true -> al_cons(al_car(Bs), Acc);
                    false -> Acc
                end
            )
    end.

xa_be_leaf_iv_imp_mentions_p(Im, Ks, K) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case ((al_car(Ks) =:= K) orelse al_truthy(xa_be_x64_leaf_in_p(K, maps:get(al_car(Ks), Im, nil)))) of
            true -> true;
            false -> xa_be_leaf_iv_imp_mentions_p(Im, al_cdr(Ks), K)
        end
    end.

%% Insert the blocks of bs into the RPO-sorted, deduplicated worklist wl.
xa_be_leaf_iv_wl_add(Wl, Bs, Pos) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Wl;
        false -> xa_be_leaf_iv_wl_add(xa_be_leaf_iv_wl_ins(Wl, al_car(Bs), Pos), al_cdr(Bs), Pos)
    end.

xa_be_leaf_iv_wl_ins(Wl, B, Pos) ->
    xa_be_leaf_iv_wl_ins_acc(Wl, B, Pos, nil).

xa_be_leaf_iv_wl_ins_acc(Wl, B, Pos, Acc) ->
    case (not maps:is_key(B, Pos)) of
        true -> xa_rev_prepend(Acc, Wl);
        false -> case (Wl =:= nil orelse Wl =:= []) of
            true -> lists:reverse(al_cons(B, Acc));
            false -> case (al_car(Wl) =:= B) of
                true -> xa_rev_prepend(Acc, Wl);
                false -> case (maps:get(B, Pos, nil) < maps:get(al_car(Wl), Pos, nil)) of
                    true -> xa_rev_prepend(Acc, al_cons(B, Wl));
                    false -> xa_be_leaf_iv_wl_ins_acc(al_cdr(Wl), B, Pos, al_cons(al_car(Wl), Acc))
                end
            end
        end
    end.

%% Deduplicated worklist that always pops the earliest queued block in RPO, hard-capped at `fuel` visits
%% (reaching the cap is an implementation fault: 'fail declines cloning).
xa_be_leaf_iv_wl(St, Wl, Fuel) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> St;
        false -> case (Fuel =< 0) of
            true -> fail;
            false -> R = xa_be_leaf_iv_visit(St, al_car(Wl)),
            xa_be_leaf_iv_wl(
                al_car(R),
                xa_be_leaf_iv_wl_add(al_cdr(Wl), al_cdr(R), maps:get("pos", St, nil)),
                al_wrap((Fuel - 1))
            )
        end
    end.

%% True when every key of the stored env `se` is refined at least as tightly by the recomputed env `re`.
xa_be_leaf_iv_env_sound_p(Re, Se, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case (Re =:= bot) of
            true -> true;
            false -> case (maps:is_key(al_car(Ks), Re) andalso
                al_truthy(xa_be_leaf_iv_leq(maps:get(al_car(Ks), Re, nil), maps:get(al_car(Ks), Se, nil)))) of
                true -> xa_be_leaf_iv_env_sound_p(Re, Se, al_cdr(Ks));
                false -> nil
            end
        end
    end.

%% True when every AV of xs is contained in stored AV s.
xa_be_leaf_iv_all_leq_p(Xs, S) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_iv_leq(al_car(Xs), S)) of
            true -> xa_be_leaf_iv_all_leq_p(al_cdr(Xs), S);
            false -> nil
        end
    end.

%% Check one recomputed parameter result against the stored state (closed forms must equal and contain every latch).
xa_be_leaf_iv_chk_param(St, B, Frs, Ents, Ps, J, Pe) ->
    Pn = al_nth(0, Pe),
    Pty = al_nth(1, Pe),
    Kind = al_nth(2, Pe),
    Val = al_nth(3, Pe),
    case (Pty =:= "b1") of
        true ->
            Bc = maps:get("bc", St, nil),
            (maps:is_key(Pn, Bc) andalso
                (al_null(maps:get(Pn, Bc, nil)) orelse (maps:get(Pn, Bc, nil) =:= Val)));
        false ->
            Vals = maps:get("vals", St, nil),
            case maps:is_key(Pn, Vals) of
                true ->
                    case (not (maps:get(Pn, Vals, nil) =:= bot)) of
                        true ->
                            case (Kind =:= cf) of
                                true ->
                                    case al_truthy(xa_be_leaf_iv_eqv(Val, maps:get(Pn, Vals, nil))) of
                                        true ->
                                            xa_be_leaf_iv_all_leq_p(
                                                xa_be_leaf_iv_contribs(St, xa_be_leaf_iv_minus_refs(Frs, Ents), J, Pty, nil),
                                                maps:get(Pn, Vals, nil)
                                            );
                                        false -> nil
                                    end;
                                false -> xa_be_leaf_iv_leq(Val, maps:get(Pn, Vals, nil))
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Refs of frs not in ents (by identity).
xa_be_leaf_iv_minus_refs(Frs, Ents) ->
    xa_be_leaf_iv_minus_refs_acc(Frs, Ents, nil).

xa_be_leaf_iv_minus_refs_acc(Frs, Ents, Acc) ->
    case (Frs =:= nil orelse Frs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(member(al_car(Frs), Ents)) of
            true -> xa_be_leaf_iv_minus_refs_acc(al_cdr(Frs), Ents, Acc);
            false -> xa_be_leaf_iv_minus_refs_acc(al_cdr(Frs), Ents, al_cons(al_car(Frs), Acc))
        end
    end.

%% Check every parameter result of block b.
xa_be_leaf_iv_chk_params(St, B, Frs, Ents, Ps, J, Pl) ->
    case (Pl =:= nil orelse Pl =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_iv_chk_param(St, B, Frs, Ents, Ps, J, al_car(Pl))) of
            true -> xa_be_leaf_iv_chk_params(St, B, Frs, Ents, Ps, al_wrap((J + 1)), al_cdr(Pl));
            false -> nil
        end
    end.

%% Check recomputed instruction facts of insts i..n-1 against the stored ones.
xa_be_leaf_iv_chk_insts(St, Env, Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_iv_chk_facts(St, xa_be_leaf_iv_inst_eval(St, Env, xa_air_v_inst_at(Insts, I)))) of
            true -> xa_be_leaf_iv_chk_insts(St, Env, Insts, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

xa_be_leaf_iv_chk_facts(St, Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false -> case (al_nth(0, al_car(Fs)) =:= bc) of
            true -> Bc = maps:get("bc", St, nil),
            F = al_car(Fs),
            case maps:is_key(al_nth(1, F), Bc) of
                true ->
                    case (al_null(maps:get(al_nth(1, F), Bc, nil)) orelse
                        (maps:get(al_nth(1, F), Bc, nil) =:= al_nth(2, F))) of
                        true ->
                            xa_be_leaf_iv_chk_facts(St, al_cdr(Fs));
                        false -> nil
                    end;
                false -> nil
            end;
            false -> Vals = maps:get("vals", St, nil),
            F_1 = al_car(Fs),
            case maps:is_key(al_nth(1, F_1), Vals) of
                true ->
                    case al_truthy(xa_be_leaf_iv_leq(al_nth(2, F_1), maps:get(al_nth(1, F_1), Vals, nil))) of
                        true ->
                            xa_be_leaf_iv_chk_facts(St, al_cdr(Fs));
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% Checked post-fixpoint for block b (Opus R4-1, Neon R4-1, Sol R3-5): reachability agrees with stored facts, the
%% stored env is sound, every parameter contains each reachable incoming contribution (closed forms equal), counted
%% loop continuation facts equal their closed forms, and every transfer is contained in the stored value.
xa_be_leaf_iv_chk_blk(St, B) ->
    Cfg = maps:get("cfg", St, nil),
    Frs = xa_be_leaf_iv_feasible(St, xa_be_leaf_iv_preds(Cfg, B), nil),
    Now = ((B =:= 0) orelse (is_list(Frs) andalso Frs =/= [])),
    Stored = maps:is_key(B, maps:get("reach", St, nil)),
    case (al_truthy(Now) andalso (not al_truthy(Stored))) of
        true -> nil;
        false -> case (not al_truthy(Stored)) of
            true -> true;
            false -> Env = xa_be_leaf_iv_blk_env(St, B, Frs),
            Senv = xa_be_leaf_iv_env(St, B),
            Pe = xa_be_leaf_iv_params_eval(St, B, Frs, Senv),
            Lps = maps:get("loops", St, nil),
            Lp = case (maps:is_key(B, Lps) andalso (not maps:is_key(B, maps:get("um", St, nil)))) of
                true -> maps:get(B, Lps, nil);
                false -> nil
            end,
            Ents = case al_truthy(Lp) of
                true -> xa_be_leaf_iv_ents(St, B, Frs, nil);
                false -> Frs
            end,
            Ps = xa_air_blk_params(xa_air_v_blk_at(maps:get("blks", Cfg, nil), B)),
            Efk = case al_truthy(al_nth(1, Pe)) of
                true -> (al_str(B) ++ ":" ++ al_str(al_car(al_nth(1, Pe))));
                false -> nil
            end,
            Insts = xa_air_blk_insts(xa_air_v_blk_at(maps:get("blks", Cfg, nil), B)),
            case al_truthy(xa_be_leaf_iv_env_sound_p(Env, Senv, maps:keys(Senv))) of
                true ->
                    case al_truthy(xa_be_leaf_iv_imp_sound_p(St, B, Frs, xa_be_leaf_iv_imp_of(St, B))) of
                        true ->
                            case al_truthy(xa_be_leaf_iv_chk_params(St, B, Frs, Ents, Ps, 0, al_nth(0, Pe))) of
                                true ->
                                    case al_null(xa_be_leaf_iv_ef_stale(maps:get("ef", St, nil), B, Efk)) of
                                        true ->
                                            case ((Efk =:= nil orelse Efk =:= []) orelse
                                                (maps:is_key(Efk, maps:get("ef", St, nil)) andalso
                                                    al_truthy(xa_be_leaf_iv_env_eq(maps:get(Efk, maps:get("ef", St, nil), nil), al_cdr(al_nth(1, Pe)))))) of
                                                true ->
                                                    xa_be_leaf_iv_chk_insts(St, Senv, Insts, 0, xa_air_v_ninsts(Insts));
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

%% Check every block of the RPO.
xa_be_leaf_iv_chk_all(St, Rpo) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_iv_chk_blk(St, al_car(Rpo))) of
            true -> xa_be_leaf_iv_chk_all(St, al_cdr(Rpo));
            false -> nil
        end
    end.

%% Map every key to the blocks reading any congruent name.
xa_be_leaf_iv_kuses(Cfg, Ks, Um, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = xa_be_leaf_iv_ckey(Cfg, al_car(Ks)),
            xa_be_leaf_iv_kuses(
                Cfg,
                al_cdr(Ks),
                Um,
                al_put(Acc, K, xa_append_fast(
                    maps:get(al_car(Ks), Um, nil),
                    case maps:is_key(K, Acc) of
                        true -> maps:get(K, Acc, nil);
                        false -> nil
                    end
                ))
            )
    end.

%% Map every block to its dominator-tree children.
xa_be_leaf_iv_kids(Rpo, Idom, Acc) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Acc;
        false ->
            B = al_car(Rpo),
            xa_be_leaf_iv_kids(
                al_cdr(Rpo),
                Idom,
                case (B =:= 0) of
                    true -> Acc;
                    false ->
                        al_put(Acc, maps:get(B, Idom, nil), al_cons(B, case maps:is_key(maps:get(B, Idom, nil), Acc) of
                    true -> maps:get(maps:get(B, Idom, nil), Acc, nil);
                    false -> nil
                end))
                end
            )
    end.

%% Total block-parameter count of blks.
xa_be_leaf_iv_nparams(Blks, B, Nb, N) ->
    case (B >= Nb) of
        true -> N;
        false ->
            xa_be_leaf_iv_nparams(
                Blks,
                al_wrap((B + 1)),
                Nb,
                al_wrap((N + xa_list_len(xa_air_blk_params(xa_air_v_blk_at(Blks, B)))))
            )
    end.

%% One round of the Section 3.3 abstract interpretation on fn with parameter seeds `seeds` (name -> AV): the
%% reducibility gate, the deduplicated RPO worklist under the 7-transition per-SSA budget and the
%% `#blocks * (7 * #block-params + 1)` visit cap, then the checked post-fixpoint. Returns the analysis state or 'fail.
xa_be_leaf_iv_analyze(Fn, Seeds) ->
    Cfg = xa_be_leaf_iv_cfg(Fn),
    case (Cfg =:= fail) of
        true -> fail;
        false ->
            Rpo = xa_be_leaf_iv_rpo(Cfg),
            Pos = xa_be_leaf_iv_rpo_pos(Rpo, 0, #{}),
            Idom = xa_be_leaf_iv_idom(Cfg, Rpo, Pos),
            case (not al_truthy(xa_be_leaf_iv_reducible_p(Cfg, Rpo, Pos, Idom))) of
                true -> fail;
                false ->
                    Nb = maps:get("nb", Cfg, nil),
                    Cap = al_wrap((Nb * al_wrap((al_wrap((7 * xa_be_leaf_iv_nparams(maps:get("blks", Cfg, nil), 0, Nb, 0))) + 1)))),
                    Ips = xa_be_leaf_iv_imp_seed_ps(Cfg, Seeds),
                    Ins = xa_be_leaf_iv_imp_seed_ns(Cfg, Ips),
                    St0 = xa_be_leaf_iv_puts(
                        #{},
                        [
                            "cfg",
                            Cfg,
                            "rpo",
                            Rpo,
                            "pos",
                            Pos,
                            "idom",
                            Idom,
                            "seeds",
                            Seeds,
                            "loops",
                            xa_be_leaf_iv_loops(Cfg, Rpo, Idom, #{}),
                            "um",
                            #{},
                            "kuses",
                            xa_be_leaf_iv_kuses(Cfg, maps:keys(maps:get("uses", Cfg, nil)), maps:get("uses", Cfg, nil), #{}),
                            "kids",
                            xa_be_leaf_iv_kids(Rpo, Idom, #{}),
                            "imp-ps",
                            Ips,
                            "imp-ns",
                            Ins,
                            "imp",
                            #{},
                            "vals",
                            #{},
                            "bc",
                            #{},
                            "env",
                            #{},
                            "eenv",
                            #{},
                            "reach",
                            #{},
                            "grow",
                            #{},
                            "vis",
                            #{},
                            "ef",
                            #{}
                        ]
                    ),
                    St1 = xa_be_leaf_iv_wl(St0, [0], Cap),
                    case ((St1 =:= fail) orelse (not al_truthy(xa_be_leaf_iv_chk_all(St1, Rpo)))) of
                        true -> fail;
                        false -> St1
                    end
            end
    end.

%% True when block b is reachable in analysis state st.
xa_be_leaf_iv_reached_p(St, B) ->
    maps:is_key(B, maps:get("reach", St, nil)).

%% Proven branch decision of reachable block b ('true / 'false / nil): an infeasible or rule (f) 'bot edge is never
%% taken.
xa_be_leaf_iv_decision(St, B) ->
    case al_truthy(xa_be_leaf_iv_reached_p(St, B)) of
        true -> al_nth(0, xa_be_leaf_iv_br_info(St, B));
        false -> nil
    end.

%% Block index of block name nm in analysis state st, or nil.
xa_be_leaf_iv_bidx(St, Nm) ->
    Bi = maps:get("bidx", maps:get("cfg", St, nil), nil),
    case maps:is_key(Nm, Bi) of
        true -> maps:get(Nm, Bi, nil);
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

