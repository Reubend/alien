% [Alien pure view (erlang) | 270 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_opt_loop_enabled_p/1, xa_air_opt_loop_ref_p/1, xa_air_opt_loop_imm/1, xa_air_opt_loop_def/2, xa_air_opt_loop_dblk/2, xa_air_opt_loop_def_op/2, xa_air_opt_loop_def_args/2, xa_air_opt_loop_kind_p/2, xa_air_opt_loop_param_idx/3, xa_air_opt_loop_fresh_blk/5, xa_air_opt_loop_param_vars/2, xa_air_opt_loop_ninsts/3, xa_air_opt_loop_ncost/4, xa_air_opt_loop_local_facts/2, xa_air_opt_loop_refs/2, xa_air_opt_loop_blk_refs/1, xa_air_opt_loop_refs_to/3, xa_air_opt_loop_edge_args/2, xa_air_opt_loop_rt_ref/4, xa_air_opt_loop_rt_args/5, xa_air_opt_loop_rt_term/4, xa_air_opt_loop_with/3, xa_air_opt_loop_retarget/4, xa_air_opt_loop_jump/1, xa_air_opt_loop_closed_p/5, xa_air_opt_loop_refs_in_p/3, xa_air_opt_loop_fcx/1, xa_air_opt_loop_nested_p/3, xa_air_opt_loop_rec/2, xa_air_opt_loop_rec_n/3, xa_air_opt_loop_join_in_args/3, xa_air_opt_loop_inv_wl/6, xa_air_opt_loop_inv_param_p/3, xa_air_opt_loop_ms/1, xa_air_opt_loop_emit/6, xa_air_opt_loop_emit2/8, xa_air_opt_loop_len_load_p/3, xa_air_opt_loop_len_fact_p/3, xa_air_opt_loop_len_opnd_p/4, xa_air_opt_loop_mat/6, xa_air_opt_loop_mat_var/6, xa_air_opt_loop_bits_ok_p/4, xa_air_opt_loop_imm_dom_p/5, xa_air_opt_loop_tag_test_p/3, xa_air_opt_loop_mat_ins/6, xa_air_opt_loop_mat_args/7, xa_air_opt_loop_inv_p/3, xa_air_opt_loop_identity_am/2, xa_air_opt_loop_am_from/3, xa_air_opt_loop_rel/2, xa_air_opt_loop_goff/2, xa_air_opt_loop_gform/5, xa_air_opt_loop_guard_at/4, xa_air_opt_loop_spine_next/3, xa_air_opt_loop_guard_sp/6, xa_air_opt_loop_x_p/4, xa_air_opt_loop_add_step/5, xa_air_opt_loop_plain_step/4, xa_air_opt_loop_join_iv/10, xa_air_opt_loop_ovf_edge/6, xa_air_opt_loop_slow_edge/3, xa_air_opt_loop_ovf_fold/9, xa_air_opt_loop_ovf_step/4, xa_air_opt_loop_iv/2, xa_air_opt_loop_iv_x/3, xa_air_opt_loop_name_vals/4, xa_air_opt_loop_name_insts/6, xa_air_opt_loop_name_blks/6, xa_air_opt_loop_ren_ds/3, xa_air_opt_loop_ren_params/3, xa_air_opt_loop_ren_insts/5, xa_air_opt_loop_clone_blk/3, xa_air_opt_loop_clone/4, xa_air_opt_loop_clone_list/4, xa_air_opt_loop_cur_blks/4, xa_air_opt_loop_replace_named/4, xa_air_opt_loop_find_named/2, xa_air_opt_loop_disp/3, xa_air_opt_loop_assemble/6, xa_air_opt_loop_blk_list/6, xa_air_opt_loop_disp_blk/3, xa_air_opt_loop_b0/4, xa_air_opt_loop_all/3, xa_air_opt_loop_fold/4, xa_air_opt_loop_fold_defs/2, xa_air_opt_loop_fold_ds/2, xa_air_opt_loop_fold_pend/3, xa_air_opt_loop_fold_outs/6, xa_air_opt_loop_fold_one/5, xa_air_opt_loop_fold_walk/6, xa_air_opt_loop_fold_dsts/6, xa_air_opt_loop_all_latches_inv_p/5, xa_air_opt_loop_outs_same_var/5, xa_air_opt_loop_fact_mem_p/2, xa_air_opt_loop_merge_facts/6, xa_air_opt_loop_prop_params/10, xa_air_opt_loop_prop_hdrs/5, xa_air_opt_loop_prop_facts_fx/2, xa_air_opt_opt_rebuild_or_noop/3, xa_air_opt_loop_u_p/4, xa_air_opt_loop_inv_i64_p/3, xa_air_opt_loop_lin_mk/4, xa_air_opt_loop_lin_small_p/1, xa_air_opt_loop_lin_t1/4, xa_air_opt_loop_lin_ts/3, xa_air_opt_loop_lin_add/3, xa_air_opt_loop_lin_str/4, xa_air_opt_loop_lin/6, xa_air_opt_loop_lin1/6, xa_air_opt_loop_idx/4, xa_air_opt_loop_check/4, xa_air_opt_loop_checks/5, xa_air_opt_loop_semit/6, xa_air_opt_loop_good/5, xa_air_opt_loop_ovf/5, xa_air_opt_loop_nobad/2, xa_air_opt_loop_leff/5, xa_air_opt_loop_op2/6, xa_air_opt_loop_mat_ts/6, xa_air_opt_loop_gput/4, xa_air_opt_loop_groups/6, xa_air_opt_loop_tsum/4, xa_air_opt_loop_gend/7, xa_air_opt_loop_gcond/4, xa_air_opt_loop_gconds/4, xa_air_opt_loop_bce_cond/7, xa_air_opt_loop_bce_cond_ex/8, xa_air_opt_loop_split/3, xa_air_opt_loop_defs/3, xa_air_opt_loop_dset_insts/4, xa_air_opt_loop_dset/2, xa_air_opt_loop_uses_ops/3, xa_air_opt_loop_uses_insts/5, xa_air_opt_loop_out_uses/6, xa_air_opt_loop_uses_params/3, xa_air_opt_loop_exit_params/5, xa_air_opt_loop_subst_out/6, xa_air_opt_loop_lcssa/6, xa_air_opt_loop_shut_p/6, xa_air_opt_loop_shut_refs_p/5, xa_air_opt_loop_name_vars/2, xa_air_opt_loop_all_in_p/4, xa_air_opt_loop_force/5, xa_air_opt_loop_ck_bids/2, xa_air_opt_loop_bce/4, xa_air_opt_loop_bce_n/5, xa_air_opt_loop_region/2, xa_air_opt_loop_domtree/6, xa_air_opt_loop_sinks/5, xa_air_opt_loop_sinks_refs/5, xa_air_opt_loop_all_in_set_p/2, xa_air_opt_loop_find_ivx/4, xa_air_opt_loop_bce_apply/11, xa_air_opt_loop_set_rt_p/1, xa_air_opt_loop_in_args/5, xa_air_opt_loop_leneq_srcs/3, xa_air_opt_loop_leneq_p/6, xa_air_opt_loop_lenstable_p/3, xa_air_opt_loop_stable_len_hp/5, xa_air_opt_loop_len_hp/5, xa_air_opt_loop_fmap_arm/3, xa_air_opt_loop_fmap_sites/2, xa_air_opt_loop_ref_ids/3, xa_air_opt_loop_reach/6, xa_air_opt_loop_safe_insts_p/3, xa_air_opt_loop_safe_blks_p/2, xa_air_opt_loop_in_set/3, xa_air_opt_loop_ident/5, xa_air_opt_loop_ident_all/6, xa_air_opt_loop_str_mem_p/2, xa_air_opt_loop_wf_hps/5, xa_air_opt_loop_wf_sites/8, xa_air_opt_loop_hdrop/4, xa_air_opt_loop_wf_plan/5, xa_air_opt_loop_wf_conds/5, xa_air_opt_loop_wr_conds/5, xa_air_opt_loop_wf_force/5, xa_air_opt_loop_mark_fh/2, xa_air_opt_loop_attr_any_p/4, xa_air_opt_loop_unforce_blks/4, xa_air_opt_loop_wdisp_names/4, xa_air_opt_loop_dead_op_p/1, xa_air_opt_loop_unuse/2, xa_air_opt_loop_dce_insts/4, xa_air_opt_loop_dce_blks/6, xa_air_opt_loop_unforce_fn/1, xa_air_opt_loop_lsr_cold_dom_p/5, xa_air_opt_loop_lsr_csp_scan/6, xa_air_opt_loop_lsr_inst_clob/2, xa_air_opt_loop_lsr_clob/9, xa_air_opt_loop_lsr_hdr_gp/2, xa_air_opt_loop_lsr_canon_var/3, xa_air_opt_loop_lsr_remat_p/1, xa_air_opt_loop_lsr_inv_gp/8, xa_air_opt_loop_sr_spec/5, xa_air_opt_loop_sr_mul/5, xa_air_opt_loop_fix_param_p/3, xa_air_opt_loop_sr_cands/10, xa_air_opt_loop_sr_init/7, xa_air_opt_loop_sr_inits/8, xa_air_opt_loop_sr_names/8, xa_air_opt_loop_drop/5, xa_air_opt_loop_lsr/4, xa_air_opt_loop_lsr_apply/6, xa_air_opt_loop_q0s/2, xa_air_opt_loop_cand_set/2, xa_air_opt_loop_drop_blks/4, xa_air_opt_loop_no_cold_p/2, xa_air_opt_loop_factor/3, xa_air_opt_loop_copies/5, xa_air_opt_loop_unroll_copy/7, xa_air_opt_loop_no_lh/2, xa_air_opt_loop_move_tick/3, xa_air_opt_loop_unroll_head/7, xa_air_opt_loop_unroll_all/10, xa_air_opt_loop_copy_hns/3, xa_air_opt_loop_unroll/4, xa_air_opt_loop_unroll_apply/8, xa_air_opt_loop_dom_ops_p/4, xa_air_opt_loop_arity_p/2, xa_air_opt_loop_arg_types_p/3, xa_air_opt_loop_dom_use_p/4, xa_air_opt_loop_dom_insts_p/5, xa_air_opt_loop_ssa_ok_p/2, xa_air_opt_loop_fn_ok_p/1, xa_air_opt_loop_apply/5, xa_air_opt_loop_mark/3, xa_air_opt_loop_canon_entry/2, xa_air_opt_loop_fwd/4, xa_air_opt_loop_fwd_rm/4, xa_air_opt_loop_reaches_p/6, xa_air_opt_loop_sep_bce/5, xa_air_opt_loop_sep_sets/3, xa_air_opt_loop_by_size/4, xa_air_opt_loop_ins_desc/3, xa_air_opt_loop_try/5, xa_air_opt_loop_took/7, xa_air_opt_loop_phase/5, xa_air_opt_loop_fcx_c/2, xa_air_opt_loop_phase_c/6, xa_air_opt_loop_phases/1, xa_air_opt_loop_fn/1, xa_air_opt_loop_mod/1, xa_air_opt_loop_fns/2, xa_air_opt_lv_mmt_unwrap_inv/4, xa_air_opt_lv_mmt_sel_same_p/4, xa_air_opt_lv_mmt_val_pair_p/4, xa_air_opt_lv_mmt_i32/6]).

%% True when the function carries the `loop-opt` attribute that enables this pass.
xa_air_opt_loop_enabled_p(Fn) ->
    xa_air_opt_licm_tag_p(xa_air_fn_attrs(Fn), "loop-opt").

%% True when an operand is a block reference.
xa_air_opt_loop_ref_p(A) ->
    ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= 'blk-ref')).

%% Integer value of an `imm-i` operand that is a 61-bit fixnum, or nil (a wider BigInt immediate, such as a 64-bit
%% magic multiplier of a divisibility test, is not a usable step or factor).
xa_air_opt_loop_imm(A) ->
    V = case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= 'imm-i') andalso al_pairp(al_cdr(A))) of
        true -> al_nth(1, A);
        false -> nil
    end,
    case (is_number(V) andalso
        (not is_float(V)) andalso
        (V >= -1152921504606846976) andalso
        (V =< 1152921504606846975)) of
        true -> V;
        false -> nil
    end.

%% Instruction defining SSA value `vn` (validated against the blocks), or nil for parameters and unknown names.
xa_air_opt_loop_def(Vn, Fx) ->
    Site = xa_air_opt_licm_site(Vn, al_at(Fx, 2), al_at(Fx, 0)),
    case (Site =:= nil orelse Site =:= []) of
        true -> nil;
        false -> al_nth(1, Site)
    end.

%% Defining block id of SSA value `vn`, or nil.
xa_air_opt_loop_dblk(Vn, Fx) ->
    Site = xa_air_opt_licm_site(Vn, al_at(Fx, 2), al_at(Fx, 0)),
    case (Site =:= nil orelse Site =:= []) of
        true -> nil;
        false -> al_nth(0, Site)
    end.

%% Opcode string of the instruction defining operand `a`, or nil.
xa_air_opt_loop_def_op(A, Fx) ->
    Ins = case al_truthy(xa_air_opt_licm_var_p(A)) of
        true -> xa_air_opt_loop_def(al_nth(1, A), Fx);
        false -> nil
    end,
    case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_opt_licm_opstr(xa_air_inst_op(Ins))
    end.

%% Operand list of the instruction defining operand `a`, or nil.
xa_air_opt_loop_def_args(A, Fx) ->
    Ins = case al_truthy(xa_air_opt_licm_var_p(A)) of
        true -> xa_air_opt_loop_def(al_nth(1, A), Fx);
        false -> nil
    end,
    case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ins)
    end.

%% True when a fact list carries `(kind k)` for the kind string `k`.
xa_air_opt_loop_kind_p(Facts, K) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Facts)) andalso
            (al_str(al_car(al_car(Facts))) =:= "kind") andalso
            al_pairp(al_cdr(al_car(Facts))) andalso
            (al_str(al_nth(1, al_car(Facts))) =:= K)) of
            true -> true;
            false -> xa_air_opt_loop_kind_p(al_cdr(Facts), K)
        end
    end.

%% Index of the parameter named `vn` in a parameter list, or -1.
% -spec xa_air_opt_loop_param_idx(any(), any(), integer()) -> any().
xa_air_opt_loop_param_idx(Params, Vn, K) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> -1;
        false -> case (al_nth(0, al_car(Params)) =:= Vn) of
            true -> K;
            false -> xa_air_opt_loop_param_idx(al_cdr(Params), Vn, al_wrap((K + 1)))
        end
    end.

%% Fresh block name `base` + `sfx` + n not present in the block index or the `taken` map.
% -spec xa_air_opt_loop_fresh_blk(any(), any(), integer(), any(), any()) -> any().
xa_air_opt_loop_fresh_blk(Base, Sfx, N, Blkidx, Taken) ->
    Cand = (Base ++ (Sfx ++ al_str(N))),
    case (maps:is_key(Cand, Blkidx) orelse maps:is_key(Cand, Taken)) of
        true -> xa_air_opt_loop_fresh_blk(Base, Sfx, al_wrap((N + 1)), Blkidx, Taken);
        false -> Cand
    end.

%% Variable operands naming each parameter of a parameter list, in order.
xa_air_opt_loop_param_vars(Params, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_loop_param_vars(al_cdr(Params), al_cons([var, al_nth(0, al_car(Params))], Acc))
    end.

%% Number of code-emitting instructions (free re-tags and constants excluded) of the blocks `bids`.
% -spec xa_air_opt_loop_ninsts(any(), any(), integer()) -> any().
xa_air_opt_loop_ninsts(Bids, Blocks, Acc) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Acc;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, al_car(Bids))),
            xa_air_opt_loop_ninsts(al_cdr(Bids), Blocks, xa_air_opt_loop_ncost(Insts, 0, al_len(Insts), Acc))
    end.

%% Adds the code-emitting instructions of insts[i..n) to a count.
% -spec xa_air_opt_loop_ncost(any(), integer(), integer(), integer()) -> any().
xa_air_opt_loop_ncost(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_opt_loop_ncost(
                Insts,
                al_wrap((I + 1)),
                N,
                case al_truthy(xa_air_opt_licm_free_op_p(xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Insts, I))))) of
                    true -> Acc;
                    false -> al_wrap((Acc + 1))
                end
            )
    end.

%% Facts of a fact list without `len-of` entries (which would name values of another scope).
xa_air_opt_loop_local_facts(Facts, Acc) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Facts)) andalso (al_str(al_car(al_car(Facts))) =:= "len-of")) of
            true -> xa_air_opt_loop_local_facts(al_cdr(Facts), Acc);
            false -> xa_air_opt_loop_local_facts(al_cdr(Facts), al_cons(al_car(Facts), Acc))
        end
    end.

%% Block references of a terminator operand list (`blk-ref` operands and `sw-arm` targets), in order.
xa_air_opt_loop_refs(Args, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Args),
            R = case al_truthy(xa_air_opt_loop_ref_p(A)) of
                true -> A;
                false -> case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= 'sw-arm')) of
                    true -> al_nth(2, A);
                    false -> nil
                end
            end,
            xa_air_opt_loop_refs(
                al_cdr(Args),
                case al_truthy(xa_air_opt_loop_ref_p(R)) of
                    true -> al_cons(R, Acc);
                    false -> Acc
                end
            )
    end.

%% Block references of a block's terminator.
xa_air_opt_loop_blk_refs(Blk) ->
    Term = xa_air_blk_term(Blk),
    case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_refs(xa_air_term_args(Term), nil)
    end.

%% Block references among `refs` that target block `name`.
xa_air_opt_loop_refs_to(Refs, Name, Acc) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_nth(1, al_car(Refs)) =:= Name) of
            true -> xa_air_opt_loop_refs_to(al_cdr(Refs), Name, al_cons(al_car(Refs), Acc));
            false -> xa_air_opt_loop_refs_to(al_cdr(Refs), Name, Acc)
        end
    end.

%% Edge arguments of the single edge from block `blk` to block `name`, or 'no when there is not exactly one.
xa_air_opt_loop_edge_args(Blk, Name) ->
    Rs = xa_air_opt_loop_refs_to(xa_air_opt_loop_blk_refs(Blk), Name, nil),
    case ((is_list(Rs) andalso Rs =/= []) andalso al_null(al_cdr(Rs))) of
        true -> al_nth(2, al_car(Rs));
        false -> no
    end.

%% Rewrites one block reference: its target renamed through `bmap`, and `extra` appended to its arguments when it
%% targets `ext-name`.
xa_air_opt_loop_rt_ref(R, Bmap, ExtName, Extra) ->
    Args = case (al_nth(1, R) =:= ExtName) of
        true -> (al_nth(2, R) ++ Extra);
        false -> al_nth(2, R)
    end,
    [
        'blk-ref',
        case maps:is_key(al_nth(1, R), Bmap) of
            true -> maps:get(al_nth(1, R), Bmap, nil);
            false -> al_nth(1, R)
        end,
        Args
    ].

%% Rewrites the block references of a terminator operand list (see xa-air-opt-loop-rt-ref).
xa_air_opt_loop_rt_args(Args, Bmap, ExtName, Extra, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Args),
            Na = case al_truthy(xa_air_opt_loop_ref_p(A)) of
                true -> xa_air_opt_loop_rt_ref(A, Bmap, ExtName, Extra);
                false -> case ((is_list(A) andalso A =/= []) andalso
                    (al_car(A) =:= 'sw-arm') andalso
                    al_truthy(xa_air_opt_loop_ref_p(al_nth(2, A)))) of
                    true -> ['sw-arm', al_nth(1, A), xa_air_opt_loop_rt_ref(al_nth(2, A), Bmap, ExtName, Extra)];
                    false -> A
                end
            end,
            xa_air_opt_loop_rt_args(al_cdr(Args), Bmap, ExtName, Extra, al_cons(Na, Acc))
    end.

%% Terminator with its targets renamed through `bmap` and `extra` arguments appended on the edge to `ext-name`.
xa_air_opt_loop_rt_term(Term, Bmap, ExtName, Extra) ->
    case (Term =:= nil orelse Term =:= []) of
        true -> Term;
        false ->
            xa_air_mk_term(
                xa_air_term_op(Term),
                xa_air_opt_loop_rt_args(xa_air_term_args(Term), Bmap, ExtName, Extra, nil),
                xa_air_term_src(Term),
                xa_air_term_attrs(Term)
            )
    end.

%% Block with a replaced instruction vector and terminator.
xa_air_opt_loop_with(Blk, Insts, Term) ->
    xa_air_mk_blk(
        xa_air_blk_id(Blk),
        xa_air_blk_name(Blk),
        xa_air_blk_params(Blk),
        Insts,
        Term,
        xa_air_blk_attrs(Blk)
    ).

%% Block whose terminator is renamed through `bmap` (see xa-air-opt-loop-rt-term).
xa_air_opt_loop_retarget(Blk, Bmap, ExtName, Extra) ->
    xa_air_opt_loop_with(
        Blk,
        xa_air_blk_insts(Blk),
        xa_air_opt_loop_rt_term(xa_air_blk_term(Blk), Bmap, ExtName, Extra)
    ).

%% `jump` terminator along block reference `r`.
xa_air_opt_loop_jump(R) ->
    xa_air_mk_term("jump", [R], nil, nil).

%% True when every successor of the blocks `bids` other than the header lies in the loop body.
xa_air_opt_loop_closed_p(Bids, H, Body, Blocks, Blkidx) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> true;
        false -> case (al_car(Bids) =:= H) of
            true -> xa_air_opt_loop_closed_p(al_cdr(Bids), H, Body, Blocks, Blkidx);
            false -> case al_truthy(xa_air_opt_loop_refs_in_p(xa_air_opt_loop_blk_refs(al_at(Blocks, al_car(Bids))), Body, Blkidx)) of
                true -> xa_air_opt_loop_closed_p(al_cdr(Bids), H, Body, Blocks, Blkidx);
                false -> nil
            end
        end
    end.

%% True when every block reference targets a body block.
xa_air_opt_loop_refs_in_p(Refs, Body, Blkidx) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> true;
        false -> case maps:is_key(maps:get(al_nth(1, al_car(Refs)), Blkidx, nil), Body) of
            true -> xa_air_opt_loop_refs_in_p(al_cdr(Refs), Body, Blkidx);
            false -> nil
        end
    end.

%% Function context #(blocks blkidx valtbl preds-m rpo idom hm rn), or nil when the function has no natural loop.
xa_air_opt_loop_fcx(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Blkidx = xa_air_fn_blkidx(Fn),
    Pri = xa_air_opt_blks_pri(Blocks, Blkidx),
    Rpo = al_nth(1, Pri),
    Idom = al_nth(2, Pri),
    Hm = xa_air_opt_licm_backedges(Rpo, Blocks, Blkidx, Idom, #{}),
    case (al_len(Hm) =:= 0) of
        true -> nil;
        false ->
            al_vec([
                Blocks,
                Blkidx,
                xa_air_fn_valtbl(Fn),
                al_nth(0, Pri),
                Rpo,
                Idom,
                Hm,
                xa_air_opt_build_rpo_num(Rpo, 0, #{})
            ])
    end.

%% True when a non-header block of `bids` is itself a loop header (the loop is not innermost).
xa_air_opt_loop_nested_p(Bids, H, Hm) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> nil;
        false -> case ((not (al_car(Bids) =:= H)) andalso maps:is_key(al_car(Bids), Hm)) of
            true -> true;
            false -> xa_air_opt_loop_nested_p(al_cdr(Bids), H, Hm)
        end
    end.

%% Canonical innermost loop of at most 24 body blocks (the strength-reduction, unrolling and vectorizer limit).
xa_air_opt_loop_rec(H, Fx) ->
    xa_air_opt_loop_rec_n(H, Fx, 24).

%% Canonical innermost loop #(h body bids latch pre hname latch-args pre-args) of at most `lim` body blocks for header
%% `h`, or nil. `pre` is the unique outside predecessor, or 'entry for an entry-block header (which needs a preheader
%% before any rewrite).
% -spec xa_air_opt_loop_rec_n(any(), any(), integer()) -> any().
xa_air_opt_loop_rec_n(H, Fx, Lim) ->
    Blocks = al_at(Fx, 0),
    PredsM = al_at(Fx, 3),
    Latches = maps:get(H, al_at(Fx, 6), nil),
    Body = xa_air_opt_licm_body_wl(Latches, al_put(#{}, H, true), PredsM, al_at(Fx, 7)),
    Bids = xa_air_opt_licm_body_order(al_at(Fx, 4), Body, nil),
    Outs = xa_air_opt_licm_outside_preds(maps:get(H, PredsM, nil), Body, nil),
    Hname = xa_air_blk_name(al_at(Blocks, H)),
    Pre = case (H =:= 0) of
        true -> case (Outs =:= nil orelse Outs =:= []) of
            true -> entry;
            false -> nil
        end;
        false -> case ((is_list(Outs) andalso Outs =/= []) andalso al_null(al_cdr(Outs))) of
            true -> al_car(Outs);
            false -> nil
        end
    end,
    La = case ((is_list(Latches) andalso Latches =/= []) andalso al_null(al_cdr(Latches))) of
        true -> xa_air_opt_loop_edge_args(al_at(Blocks, al_car(Latches)), Hname);
        false -> no
    end,
    Pa = case is_number(Pre) of
        true -> xa_air_opt_loop_edge_args(al_at(Blocks, Pre), Hname);
        false -> nil
    end,
    case ((Pre =:= nil orelse Pre =:= []) orelse
        (La =:= no) orelse
        (Pa =:= no) orelse
        (xa_list_len(Bids) > Lim) orelse
        al_truthy(xa_air_opt_loop_nested_p(Bids, H, al_at(Fx, 6)))) of
        true -> nil;
        false -> al_vec([H, Body, Bids, al_car(Latches), Pre, Hname, La, Pa])
    end.

%% Incoming edge arguments for a parameter `u` of a non-header body block of `lp`, or nil.
xa_air_opt_loop_join_in_args(U, Lp, Fx) ->
    Site = case al_truthy(xa_air_opt_licm_var_p(U)) of
        true -> xa_air_opt_licm_site(al_nth(1, U), al_at(Fx, 2), al_at(Fx, 0));
        false -> nil
    end,
    M = case ((is_list(Site) andalso Site =/= []) andalso al_null(al_nth(1, Site))) of
        true -> al_nth(0, Site);
        false -> nil
    end,
    Mb = case is_number(M) of
        true -> al_at(al_at(Fx, 0), M);
        false -> nil
    end,
    As = case ((Mb =:= nil orelse Mb =:= []) orelse
        (M =:= al_at(Lp, 0)) orelse
        (not maps:is_key(M, al_at(Lp, 1)))) of
        true -> no;
        false ->
            xa_air_opt_loop_in_args(
                xa_air_opt_loop_param_idx(xa_air_blk_params(Mb), al_nth(1, U), 0),
                maps:get(M, al_at(Fx, 3), nil),
                al_at(Fx, 0),
                xa_air_blk_name(Mb),
                nil
            )
    end,
    case ((As =:= no) orelse (As =:= nil orelse As =:= [])) of
        true -> nil;
        false -> As
    end.

%% True when every operand of worklist `ws` equals `want`, directly or through non-header body joins of `lp`.
% -spec xa_air_opt_loop_inv_wl(any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_loop_inv_wl(Ws, Want, Lp, Fx, Seen, N) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> true;
        false -> case (al_car(Ws) =:= Want) of
            true -> xa_air_opt_loop_inv_wl(al_cdr(Ws), Want, Lp, Fx, Seen, N);
            false -> case ((N > 16) orelse (not al_truthy(xa_air_opt_licm_var_p(al_car(Ws))))) of
                true -> nil;
                false -> case maps:is_key(al_nth(1, al_car(Ws)), Seen) of
                    true -> xa_air_opt_loop_inv_wl(al_cdr(Ws), Want, Lp, Fx, Seen, N);
                    false -> As = xa_air_opt_loop_join_in_args(al_car(Ws), Lp, Fx),
                    case (As =:= nil orelse As =:= []) of
                        true -> nil;
                        false ->
                            xa_air_opt_loop_inv_wl(
                                (As ++ al_cdr(Ws)),
                                Want,
                                Lp,
                                Fx,
                                al_put(Seen, al_nth(1, al_car(Ws)), true),
                                al_wrap((N + 1))
                            )
                    end
                end
            end
        end
    end.

%% True when header parameter `vn` (at index k) is passed back unchanged by the latch (directly or through
%% non-header body joins, as xa-air-opt-loop-fwd's merged latch).
xa_air_opt_loop_inv_param_p(Vn, Lp, Fx) ->
    K = xa_air_opt_loop_param_idx(xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))), Vn, 0),
    La = case (K < 0) of
        true -> nil;
        false -> al_nth(K, al_at(Lp, 6))
    end,
    Want = [var, Vn],
    case (K >= 0) of
        true ->
            case (La =:= Want) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_opt_loop_inv_wl([La], Want, Lp, Fx, #{}, 0)
            end;
        false -> nil
    end.

%% Fresh materialization state over the `taken` name map.
xa_air_opt_loop_ms(Taken) ->
    al_vec([nil, Taken, #{}]).

%% Appends `(= (fresh dty) (op args...))` to the state: returns (operand . state).
xa_air_opt_loop_emit(Ms, Base, Dty, Op, Args, Fx) ->
    Nn = xa_air_opt_licm_fresh(Base, "_lv", 0, al_at(Fx, 2), al_at(Ms, 1)),
    al_cons([var, Nn], al_vec([
    al_cons(xa_air_mk_inst([[Nn, Dty]], Op, Args, nil, nil, nil), al_at(Ms, 0)),
    al_put(al_at(Ms, 1), Nn, true),
    al_at(Ms, 2)
])).

%% Appends a two-destination instruction `(= (fresh1 dty1) (fresh2 dty2) (op args...))` to the state: returns
%% (list op1 op2 state).
xa_air_opt_loop_emit2(Ms, B1, T1, B2, T2, Op, Args, Fx) ->
    N1 = xa_air_opt_licm_fresh(B1, "_lv", 0, al_at(Fx, 2), al_at(Ms, 1)),
    Tk1 = al_put(al_at(Ms, 1), N1, true),
    N2 = xa_air_opt_licm_fresh(B2, "_lv", 0, al_at(Fx, 2), Tk1),
    [
        [var, N1],
        [var, N2],
        al_vec([
            al_cons(xa_air_mk_inst([[N1, T1], [N2, T2]], Op, Args, nil, nil, nil), al_at(Ms, 0)),
            al_put(Tk1, N2, true),
            al_at(Ms, 2)
        ])
    ].

%% True when `(l.load (type i64) V (i off))` reads the immutable length word of a packed vector (off 3) or string
%% (off 6) whose kind V's facts prove.
xa_air_opt_loop_len_load_p(Op, Args, Fx) ->
    case (Op =:= "l.load") of
        true ->
            case (xa_list_len(Args) =:= 3) of
                true ->
                    case al_pairp(al_nth(0, Args)) of
                        true ->
                            case (al_car(al_nth(0, Args)) =:= 'imm-type') of
                                true ->
                                    case (al_str(al_nth(1, al_nth(0, Args))) =:= "i64") of
                                        true ->
                                            case al_truthy(xa_air_opt_licm_var_p(al_nth(1, Args))) of
                                                true ->
                                                    begin
                                                        F = xa_air_opt_licm_facts_of(al_nth(1, al_nth(1, Args)), al_at(Fx, 2)),
                                                        Off = xa_air_opt_loop_imm(al_nth(2, Args)),
                                                        case case (Off =:= 3) of true -> xa_air_opt_licm_pvec_kind_p(F); false -> nil end of
                                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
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
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when a fact list carries `(len-of V)` where V is a proven packed vector or string that is loop invariant.
xa_air_opt_loop_len_fact_p(Facts, Lp, Fx) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Facts)) andalso
            (al_str(al_car(al_car(Facts))) =:= "len-of") andalso
            al_pairp(al_cdr(al_car(Facts)))) of
            true -> Vn = al_nth(1, al_car(Facts)),
            Vf = xa_air_opt_licm_facts_of(Vn, al_at(Fx, 2)),
            case ((al_truthy(xa_air_opt_licm_pvec_kind_p(Vf)) orelse
                    al_truthy(xa_air_opt_loop_kind_p(Vf, "string"))) andalso
                al_truthy(xa_air_opt_loop_inv_p([var, Vn], Lp, Fx))) of
                true -> true;
                false -> xa_air_opt_loop_len_fact_p(al_cdr(Facts), Lp, Fx)
            end;
            false -> xa_air_opt_loop_len_fact_p(al_cdr(Facts), Lp, Fx)
        end
    end.

%% True when variable operand `n` of loop `lp` is the length word of a loop-invariant or length-stable
%% (xa-air-opt-loop-lenstable-p) packed vector or string (loaded or carrying a propagated `(len-of V)` fact), or that
%% word shifted left by 3 (the limit a raw tagged index is checked against).
% -spec xa_air_opt_loop_len_opnd_p(any(), any(), any(), integer()) -> any().
xa_air_opt_loop_len_opnd_p(N, Lp, Fx, D) ->
    Ni = xa_air_opt_loop_def(al_nth(1, N), Fx),
    Nop = case (Ni =:= nil orelse Ni =:= []) of
        true -> "";
        false -> xa_air_opt_licm_opstr(xa_air_inst_op(Ni))
    end,
    Nargs = case (Ni =:= nil orelse Ni =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ni)
    end,
    case al_truthy(xa_air_opt_loop_len_fact_p(xa_air_opt_licm_facts_of(al_nth(1, N), al_at(Fx, 2)), Lp, Fx)) of
        true -> true;
        false -> case (Ni =:= nil orelse Ni =:= []) of
            true -> nil;
            false -> case (al_truthy(xa_air_opt_loop_len_load_p(Nop, Nargs, Fx)) orelse
                al_truthy(xa_air_opt_loop_hoisted_len_p(al_nth(1, N), Nop, Nargs, Lp, Fx)) orelse
                (not al_null(xa_air_opt_loop_stable_len_hp(Nop, Nargs, Lp, Fx, xa_air_opt_loop_identity_am(Lp, Fx))))) of
                true -> true;
                false -> case (D =:= 0) of
                    true ->
                        case (xa_list_len(Nargs) =:= 2) of
                            true ->
                                case al_truthy(xa_air_opt_licm_var_p(al_nth(0, Nargs))) of
                                    true ->
                                        case (((Nop =:= "l.shl") andalso (xa_air_opt_loop_imm(al_nth(1, Nargs)) =:= 3)) orelse
                                            ((Nop =:= "l.sub") andalso
                                                al_truthy(begin
                                                    K = xa_air_opt_loop_imm(al_nth(1, Nargs)),
                                                    (is_number(K) andalso (K >= 1) andalso (K =< 15))
                                                end))) of
                                            true ->
                                                xa_air_opt_loop_len_opnd_p(al_nth(0, Nargs), Lp, Fx, 1);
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
    end.

%% Materializes operand `a` at the loop entry: (operand . state), or nil when `a` varies in the loop.
% -spec xa_air_opt_loop_mat(any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_loop_mat(A, Lp, Fx, Am, Ms, D) ->
    case (not al_truthy(xa_air_opt_licm_var_p(A))) of
        true -> al_cons(A, Ms);
        false -> case (D > 6) of
            true -> nil;
            false -> case maps:is_key(al_nth(1, A), al_at(Ms, 2)) of
                true -> al_cons(maps:get(al_nth(1, A), al_at(Ms, 2), nil), Ms);
                false -> xa_air_opt_loop_mat_var(al_nth(1, A), Lp, Fx, Am, Ms, D)
            end
        end
    end.

%% Variable case of xa-air-opt-loop-mat: outside values stay, invariant header parameters map through `am`, and pure
%% or length-word instructions of the body are re-emitted over materialized operands.
xa_air_opt_loop_mat_var(Vn, Lp, Fx, Am, Ms, D) ->
    Site = xa_air_opt_licm_site(Vn, al_at(Fx, 2), al_at(Fx, 0)),
    case (Site =:= nil orelse Site =:= []) of
        true -> nil;
        false -> case (not maps:is_key(al_nth(0, Site), al_at(Lp, 1))) of
            true -> al_cons([var, Vn], Ms);
            false -> case (not al_null(al_nth(1, Site))) of
                true -> xa_air_opt_loop_mat_ins(al_nth(1, Site), Lp, Fx, Am, Ms, D);
                false -> case ((al_nth(0, Site) =:= al_at(Lp, 0)) andalso
                    maps:is_key(Vn, Am) andalso
                    al_truthy(xa_air_opt_loop_inv_param_p(Vn, Lp, Fx))) of
                    true -> al_cons(maps:get(Vn, Am, nil), Ms);
                    false -> nil
                end
            end
        end
    end.

%% True unless `(l.val.bits A)` reads a `val` not proven a non-pointer (by a fact or a dominating tag test) in a loop
%% with a safepoint (or an unknown or region op): the raw bits of a heap pointer taken at the loop entry go stale once
%% the loop moves the object, the rule LICM follows (xa-air-opt-licm-stable-p).
xa_air_opt_loop_bits_ok_p(Op, Args, Lp, Fx) ->
    case (not (Op =:= "l.val.bits")) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case case (is_list(Args) andalso Args =/= []) of
                true ->
                    case al_truthy(xa_air_opt_licm_var_p(al_car(Args))) of
                        true ->
                            case xa_air_opt_licm_nonptr_facts_p(xa_air_opt_licm_facts_of(al_nth(1, al_car(Args)), al_at(Fx, 2))) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xa_air_opt_loop_imm_dom_p(al_nth(1, al_car(Args)), Lp, Fx, al_at(Lp, 0), 0)
                            end;
                        false -> nil
                    end;
                false -> nil
            end of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    begin
                        Blocks = al_at(Fx, 0),
                        Sum = xa_air_opt_licm_summary(
                            al_at(Lp, 2),
                            xa_air_opt_licm_bm_init(Blocks, 0, al_len(Blocks), #{}),
                            Blocks,
                            [nil, nil, nil]
                        ),
                        (not (al_truthy(al_nth(0, Sum)) orelse al_truthy(al_nth(2, Sum))))
                    end
            end
    end.

%% True when a branch on a dominator of block `b` (at most 32 up) tests the low tag bits of the `val` named `an` against
%% 0 or 7 (an immediate, as the entry checks of an `i64` parameter do) and the loop header is reached only through its
%% true arm: the true block is the header entered from outside only from the branch, or a block other than the entry
%% (whose implicit function-entry edge no predecessor list shows) that the branch alone enters and that dominates the
%% header. A then never moves, so its raw bits are stable across safepoints.
% -spec xa_air_opt_loop_imm_dom_p(any(), any(), any(), integer(), integer()) -> any().
xa_air_opt_loop_imm_dom_p(An, Lp, Fx, B, N) ->
    D = xa_sb_get_val(B, al_at(Fx, 5)),
    Term = case (is_number(D) andalso (not (D =:= B))) of
        true -> xa_air_blk_term(al_at(al_at(Fx, 0), D));
        false -> nil
    end,
    Args = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    Br = case (not (Term =:= nil orelse Term =:= [])) of
        true ->
            case (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "br") of
                true ->
                    case (xa_list_len(Args) =:= 3) of
                        true ->
                            case al_truthy(xa_air_opt_loop_ref_p(al_nth(1, Args))) of
                                true ->
                                    xa_air_opt_loop_ref_p(al_nth(2, Args));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    X = case al_truthy(Br) of
        true -> maps:get(al_nth(1, al_nth(1, Args)), al_at(Fx, 1), nil);
        false -> nil
    end,
    H = al_at(Lp, 0),
    case (is_number(X) andalso
        (not (X =:= maps:get(al_nth(1, al_nth(2, Args)), al_at(Fx, 1), nil))) andalso
        al_truthy(xa_air_opt_loop_tag_test_p(al_nth(0, Args), An, Fx)) andalso
        al_truthy(case (X =:= H) of
            true -> (al_at(Lp, 4) =:= D);
            false ->
                case (not (X =:= 0)) of
                    true ->
                        case (maps:get(X, al_at(Fx, 3), nil) =:= [D]) of
                            true ->
                                xa_air_v_dom_p(X, H, al_at(Fx, 5));
                            false -> nil
                        end;
                    false -> nil
                end
        end)) of
        true -> true;
        false -> case ((not is_number(D)) orelse (D =:= B) orelse (N >= 32)) of
            true -> nil;
            false -> xa_air_opt_loop_imm_dom_p(An, Lp, Fx, D, al_wrap((N + 1)))
        end
    end.

%% True when operand `c` is `(l.eq (l.and (l.val.bits A) 7) k)` with k 0 or 7 and A the `val` named `an`.
xa_air_opt_loop_tag_test_p(C, An, Fx) ->
    Ca = case (xa_air_opt_loop_def_op(C, Fx) =:= "l.eq") of
        true -> xa_air_opt_loop_def_args(C, Fx);
        false -> nil
    end,
    K = xa_air_opt_loop_imm(al_nth(1, Ca)),
    M = case (xa_air_opt_loop_def_op(al_nth(0, Ca), Fx) =:= "l.and") of
        true -> xa_air_opt_loop_def_args(al_nth(0, Ca), Fx);
        false -> nil
    end,
    W = case (xa_air_opt_loop_imm(al_nth(1, M)) =:= 7) of
        true -> al_nth(0, M);
        false -> nil
    end,
    Va = case (xa_air_opt_loop_def_op(W, Fx) =:= "l.val.bits") of
        true -> al_nth(0, xa_air_opt_loop_def_args(W, Fx));
        false -> nil
    end,
    case ((K =:= 0) orelse (K =:= 7)) of
        true ->
            case al_truthy(xa_air_opt_licm_var_p(Va)) of true -> (al_nth(1, Va) =:= An); false -> nil end;
        false -> nil
    end.

%% Instruction case of xa-air-opt-loop-mat (single non-`b1`, non-`ptr` result; total pure op or length word; raw
%% bits only of a proven non-pointer). The length word of a vector length-equal to a length-stable header parameter
%% reads that parameter's entry operand (xa-air-opt-loop-stable-len-hp). Equal re-emitted instructions are shared.
xa_air_opt_loop_mat_ins(Ins, Lp, Fx, Am, Ms, D) ->
    Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
    Dsts = xa_air_inst_dsts(Ins),
    Dty = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
        true -> al_nth(1, al_car(Dsts));
        false -> nil
    end,
    Args = xa_air_inst_args(Ins),
    case (not (is_list(Dty) andalso
        (not (Dty =:= "b1")) andalso
        (not (Dty =:= "ptr")) andalso
        al_truthy(xa_air_opt_loop_bits_ok_p(Op, Args, Lp, Fx)) andalso
        ((xa_air_opt_licm_op_class(Op) =:= pure) orelse
            al_truthy(xa_air_opt_loop_len_load_p(Op, Args, Fx)) orelse
            (not al_null(xa_air_opt_loop_stable_len_hp(Op, Args, Lp, Fx, Am)))))) of
        true -> nil;
        false ->
            Hp = xa_air_opt_loop_stable_len_hp(Op, Args, Lp, Fx, Am),
            R = case (Hp =:= nil orelse Hp =:= []) of
                true -> xa_air_opt_loop_mat_args(Args, Lp, Fx, Am, Ms, al_wrap((D + 1)), nil);
                false -> al_cons([al_nth(0, Args), maps:get(Hp, Am, nil), al_nth(2, Args)], Ms)
            end,
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false ->
                    Sig = ("#" ++ al_str([Op, Dty, al_car(R)])),
                    Hit = maps:get(Sig, al_at(al_cdr(R), 2), nil),
                    E = case (Hit =:= nil orelse Hit =:= []) of
                        true -> xa_air_opt_loop_emit(al_cdr(R), al_nth(0, al_car(Dsts)), Dty, xa_air_inst_op(Ins), al_car(R), Fx);
                        false -> al_cons(Hit, al_cdr(R))
                    end,
                    Ms2 = al_cdr(E),
                    al_cons(al_car(E), al_vec([
    al_at(Ms2, 0),
    al_at(Ms2, 1),
    al_put(al_put(al_at(Ms2, 2), al_nth(0, al_car(Dsts)), al_car(E)), Sig, al_car(E))
]))
            end
    end.

%% Materializes an operand list: (operands . state), or nil when any operand varies.
xa_air_opt_loop_mat_args(Args, Lp, Fx, Am, Ms, D, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(lists:reverse(Acc), Ms);
        false ->
            R = xa_air_opt_loop_mat(al_car(Args), Lp, Fx, Am, Ms, D),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> xa_air_opt_loop_mat_args(al_cdr(Args), Lp, Fx, Am, al_cdr(R), D, al_cons(al_car(R), Acc))
            end
    end.

%% True when operand `a` is loop invariant (a dry materialization succeeds).
xa_air_opt_loop_inv_p(A, Lp, Fx) ->
    (not al_null(xa_air_opt_loop_mat(A, Lp, Fx, xa_air_opt_loop_identity_am(Lp, Fx), xa_air_opt_loop_ms(#{}), 0))).

%% Parameter map sending each header parameter to itself (for invariance probes).
xa_air_opt_loop_identity_am(Lp, Fx) ->
    xa_air_opt_loop_am_from(
        xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))),
        xa_air_opt_loop_param_vars(xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))), nil),
        #{}
    ).

%% Map from each parameter name to the operand at the same position of `ops`.
xa_air_opt_loop_am_from(Params, Ops, M) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Ops =:= nil orelse Ops =:= [])) of
        true -> M;
        false ->
            xa_air_opt_loop_am_from(
                al_cdr(Params),
                al_cdr(Ops),
                al_put(M, al_nth(0, al_car(Params)), al_car(Ops))
            )
    end.

%% Continue relation ("lt" "le" "gt" "ge" "ne") of a loop that stays on the true arm of a compare `op` (on its false arm
%% when `inv`), or nil.
xa_air_opt_loop_rel(Op, Inv) ->
    case (Op =:= "l.lt") of
        true -> case al_truthy(Inv) of
            true -> "ge";
            false -> "lt"
        end;
        false -> case (Op =:= "l.le") of
            true -> case al_truthy(Inv) of
                true -> "gt";
                false -> "le"
            end;
            false -> case (Op =:= "l.gt") of
                true -> case al_truthy(Inv) of
                    true -> "le";
                    false -> "gt"
                end;
                false -> case (Op =:= "l.ge") of
                    true -> case al_truthy(Inv) of
                        true -> "lt";
                        false -> "ge"
                    end;
                    false -> case (Op =:= "l.ne") of
                        true -> case al_truthy(Inv) of
                            true -> nil;
                            false -> "ne"
                        end;
                        false -> case (Op =:= "l.eq") of
                            true -> case al_truthy(Inv) of
                                true -> "ne";
                                false -> nil
                            end;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% (Y . k) when operand `a` is `(l.add Y (i k))` (either order) with k in 1..2^20, else nil.
xa_air_opt_loop_goff(A, Fx) ->
    Args = case (xa_air_opt_loop_def_op(A, Fx) =:= "l.add") of
        true -> xa_air_opt_loop_def_args(A, Fx);
        false -> nil
    end,
    K0 = xa_air_opt_loop_imm(al_nth(1, Args)),
    K1 = xa_air_opt_loop_imm(al_nth(0, Args)),
    K = case is_number(K0) of
        true -> K0;
        false -> K1
    end,
    case ((xa_list_len(Args) =:= 2) andalso is_number(K) andalso (K > 0) andalso (K =< 1048576)) of
        true ->
            al_cons(case is_number(K0) of
    true -> al_nth(0, Args);
    false -> al_nth(1, Args)
end, K);
        false -> nil
    end.

%% (x l incl k eq) of continue relation `rel` over the compare operands (P Q): the loop runs while X + k < L (incl nil)
%% or X + k <= L (incl t), or while X != L (eq t), L invariant. Mode 0 accepts only the strict k = 0 forms.
% -spec xa_air_opt_loop_gform(any(), any(), any(), any(), integer()) -> any().
xa_air_opt_loop_gform(Rel, Ca, Lp, Fx, Gm) ->
    Pq = ((Rel =:= "lt") orelse (Rel =:= "le")),
    Ne = (Rel =:= "ne"),
    Qi = xa_air_opt_loop_inv_p(al_nth(1, Ca), Lp, Fx),
    A = case (al_truthy(Pq) orelse (al_truthy(Ne) andalso al_truthy(Qi))) of
        true -> al_nth(0, Ca);
        false -> al_nth(1, Ca)
    end,
    L = case (al_truthy(Pq) orelse (al_truthy(Ne) andalso al_truthy(Qi))) of
        true -> al_nth(1, Ca);
        false -> al_nth(0, Ca)
    end,
    Incl = ((Rel =:= "le") orelse (Rel =:= "ge")),
    Ao = case (al_truthy(Ne) orelse (Gm =:= 0)) of
        true -> nil;
        false -> xa_air_opt_loop_goff(A, Fx)
    end,
    case (((Gm =:= 0) andalso (al_truthy(Incl) orelse al_truthy(Ne))) orelse
        al_truthy(xa_air_opt_loop_inv_p(A, Lp, Fx))) of
        true -> nil;
        false -> case (not al_truthy(xa_air_opt_loop_inv_p(L, Lp, Fx))) of
            true -> nil;
            false -> case (Ao =:= nil orelse Ao =:= []) of
                true -> [A, L, Incl, 0, Ne];
                false -> [al_car(Ao), L, Incl, al_cdr(Ao), nil]
            end
        end
    end.

%% Guard (cname x-opnd l-opnd t-ref e-ref inv-p gblk incl k eq) ending block `b` of loop `lp`: `br c A B` with c defined
%% in b, one arm T in the body entered only from b, the other E outside, and the loop continuing on T while X and L
%% satisfy the relation of xa-air-opt-loop-gform. inv-p marks continuing on the false arm: mode 0 accepts `l.lt X L`
%% or `l.gt L X`, or the inverted `l.ge X L` or `l.le L X` that `(if (>= i n) done ...)` lowers to; mode 1 adds
%% inclusive, offset (`(fx<= (fx+ i 4) n)`) and `l.eq`/`l.ne` guards. Else nil.
% -spec xa_air_opt_loop_guard_at(any(), any(), any(), integer()) -> any().
xa_air_opt_loop_guard_at(B, Lp, Fx, Gm) ->
    Term = xa_air_blk_term(al_at(al_at(Fx, 0), B)),
    Args = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    case (not ((not (Term =:= nil orelse Term =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "br") andalso
        (xa_list_len(Args) =:= 3) andalso
        al_truthy(xa_air_opt_licm_var_p(al_nth(0, Args))) andalso
        al_truthy(xa_air_opt_loop_ref_p(al_nth(1, Args))) andalso
        al_truthy(xa_air_opt_loop_ref_p(al_nth(2, Args))) andalso
        (xa_air_opt_loop_dblk(al_nth(1, al_nth(0, Args)), Fx) =:= B))) of
        true -> nil;
        false ->
            A1 = maps:get(al_nth(1, al_nth(1, Args)), al_at(Fx, 1), nil),
            Inv = (not maps:is_key(A1, al_at(Lp, 1))),
            Ti = maps:get(al_nth(1, al_nth(case al_truthy(Inv) of
    true -> 2;
    false -> 1
end, Args)), al_at(Fx, 1), nil),
            Ei = maps:get(al_nth(1, al_nth(case al_truthy(Inv) of
    true -> 1;
    false -> 2
end, Args)), al_at(Fx, 1), nil),
            Tps = case is_number(Ti) of
                true -> maps:get(Ti, al_at(Fx, 3), nil);
                false -> nil
            end,
            Rel = xa_air_opt_loop_rel(xa_air_opt_loop_def_op(al_nth(0, Args), Fx), Inv),
            Ca = xa_air_opt_loop_def_args(al_nth(0, Args), Fx),
            F = case (is_list(Rel) andalso (xa_list_len(Ca) =:= 2)) of
                true -> xa_air_opt_loop_gform(Rel, Ca, Lp, Fx, Gm);
                false -> nil
            end,
            case ((not (F =:= nil orelse F =:= [])) andalso
                is_number(Ti) andalso
                is_number(Ei) andalso
                maps:is_key(Ti, al_at(Lp, 1)) andalso
                (not maps:is_key(Ei, al_at(Lp, 1))) andalso
                (is_list(Tps) andalso Tps =/= []) andalso
                al_null(al_cdr(Tps)) andalso
                (al_car(Tps) =:= B)) of
                true ->
                    [
                        al_nth(1, al_nth(0, Args)),
                        al_nth(0, F),
                        al_nth(1, F),
                        al_nth(case al_truthy(Inv) of
                            true -> 2;
                            false -> 1
                        end, Args),
                        al_nth(case al_truthy(Inv) of
                            true -> 1;
                            false -> 2
                        end, Args),
                        Inv,
                        B,
                        al_nth(2, F),
                        al_nth(3, F),
                        al_nth(4, F)
                    ];
                false -> nil
            end
    end.

%% Next block of the header's spine after body block `b` of loop `lp`: b ends in a branch with one arm outside the
%% body and the other entering a non-header block that b alone enters, which is returned; else nil.
xa_air_opt_loop_spine_next(B, Lp, Fx) ->
    Rs = xa_air_opt_loop_blk_refs(al_at(al_at(Fx, 0), B)),
    R1 = case (xa_list_len(Rs) =:= 2) of
        true -> maps:get(al_nth(1, al_nth(0, Rs)), al_at(Fx, 1), nil);
        false -> nil
    end,
    R2 = case (xa_list_len(Rs) =:= 2) of
        true -> maps:get(al_nth(1, al_nth(1, Rs)), al_at(Fx, 1), nil);
        false -> nil
    end,
    I1 = (is_number(R1) andalso maps:is_key(R1, al_at(Lp, 1))),
    I2 = (is_number(R2) andalso maps:is_key(R2, al_at(Lp, 1))),
    Nx = case (al_truthy(I1) andalso (not al_truthy(I2))) of
        true -> R1;
        false -> case (al_truthy(I2) andalso (not al_truthy(I1))) of
            true -> R2;
            false -> nil
        end
    end,
    Ps = case is_number(Nx) of
        true -> maps:get(Nx, al_at(Fx, 3), nil);
        false -> nil
    end,
    case ((is_list(Ps) andalso Ps =/= []) andalso
        al_null(al_cdr(Ps)) andalso
        (al_car(Ps) =:= B) andalso
        (not (Nx =:= al_at(Lp, 0)))) of
        true -> Nx;
        false -> nil
    end.

%% Guard of loop `lp` at block `b` (xa-air-opt-loop-guard-at) or, in mode 2, at a block of the header's spine
%% (xa-air-opt-loop-spine-next, at most 4 deep), a deeper ordered guard beating the first `l.ne` one (`best`): the body
%% past the guard is entered only through its continuing arm, and earlier spine exits just leave the loop sooner.
% -spec xa_air_opt_loop_guard_sp(any(), any(), any(), integer(), integer(), any()) -> any().
xa_air_opt_loop_guard_sp(B, Lp, Fx, Gm, N, Best) ->
    G = xa_air_opt_loop_guard_at(
        B,
        Lp,
        Fx,
        case (Gm > 1) of
            true -> 1;
            false -> Gm
        end
    ),
    Nx = case ((Gm < 2) orelse (N >= 4)) of
        true -> nil;
        false -> xa_air_opt_loop_spine_next(B, Lp, Fx)
    end,
    case ((is_list(G) andalso G =/= []) andalso (not al_truthy(al_nth(9, G)))) of
        true -> G;
        false -> case (Nx =:= nil orelse Nx =:= []) of
            true -> case (Best =:= nil orelse Best =:= []) of
                true -> G;
                false -> Best
            end;
            false -> xa_air_opt_loop_guard_sp(
                Nx,
                Lp,
                Fx,
                Gm,
                al_wrap((N + 1)),
                case (Best =:= nil orelse Best =:= []) of
                    true -> G;
                    false -> Best
                end
            )
        end
    end.

%% True when operand `a` is the IV value X of parameter `p`: `(l.val.bits p)` for a tagged p, p itself otherwise.
xa_air_opt_loop_x_p(A, P, Pval, Fx) ->
    case al_truthy(Pval) of
        true ->
            ((xa_air_opt_loop_def_op(A, Fx) =:= "l.val.bits") andalso
                (al_car(xa_air_opt_loop_def_args(A, Fx)) =:= [var, P]));
        false -> (A =:= [var, P])
    end.

%% Step c of `(l.add X (i c))` or `(l.add (i c) X)` over the IV value of `p`, or nil (c > 0, below 2^20, a
%% multiple of 8 when p is tagged).
xa_air_opt_loop_add_step(Op, Args, P, Pval, Fx) ->
    C0 = case (xa_list_len(Args) =:= 2) of
        true -> xa_air_opt_loop_imm(al_nth(1, Args));
        false -> nil
    end,
    C1 = case (xa_list_len(Args) =:= 2) of
        true -> xa_air_opt_loop_imm(al_nth(0, Args));
        false -> nil
    end,
    C = case (is_number(C0) andalso al_truthy(xa_air_opt_loop_x_p(al_nth(0, Args), P, Pval, Fx))) of
        true -> C0;
        false -> case (is_number(C1) andalso al_truthy(xa_air_opt_loop_x_p(al_nth(1, Args), P, Pval, Fx))) of
            true -> C1;
            false -> nil
        end
    end,
    case (((Op =:= "l.add") orelse (Op =:= "l.add.ovf")) andalso
        is_number(C) andalso
        (C > 0) andalso
        (C < 1048576) andalso
        ((not al_truthy(Pval)) orelse ((C band 7) =:= 0))) of
        true -> C;
        false -> nil
    end.

%% Step of a plain-add latch value `u` of the IV `p`: `(l.add X (i c))`, or `(l.fix.word w)` of one for tagged p.
xa_air_opt_loop_plain_step(U, P, Pval, Fx) ->
    case (not al_truthy(xa_air_opt_licm_var_p(U))) of
        true -> nil;
        false -> case (not al_truthy(Pval)) of
            true -> case (xa_air_opt_loop_def_op(U, Fx) =:= "l.add") of
                true -> xa_air_opt_loop_add_step("l.add", xa_air_opt_loop_def_args(U, Fx), P, nil, Fx);
                false -> nil
            end;
            false -> case (xa_air_opt_loop_def_op(U, Fx) =:= "l.fix.word") of
                true -> W = al_car(xa_air_opt_loop_def_args(U, Fx)),
                case (xa_air_opt_loop_def_op(W, Fx) =:= "l.add") of
                    true -> xa_air_opt_loop_add_step("l.add", xa_air_opt_loop_def_args(W, Fx), P, true, Fx);
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Step `(c ovf-p slow-rs)` shared by every operand of worklist `ws` (walking non-header body joins of `lp`), each
%% operand a plain step (or, when `pval`, an overflow-merge step) with the same step `c`, or nil.
% -spec xa_air_opt_loop_join_iv(any(), any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_loop_join_iv(Ws, P, Pval, Lp, Fx, C, Ovf, Rs, Seen, N) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> case is_number(C) of
            true -> [C, Ovf, Rs];
            false -> nil
        end;
        false -> case ((N > 16) orelse (not al_truthy(xa_air_opt_licm_var_p(al_car(Ws))))) of
            true -> nil;
            false -> A = al_car(Ws),
            C1 = xa_air_opt_loop_plain_step(A, P, Pval, Fx),
            Ov = case (is_number(C1) orelse (not al_truthy(Pval))) of
                true -> nil;
                false -> xa_air_opt_loop_ovf_step(A, Lp, P, Fx)
            end,
            case (is_number(C1) andalso ((C =:= nil orelse C =:= []) orelse (C =:= C1))) of
                true -> xa_air_opt_loop_join_iv(al_cdr(Ws), P, Pval, Lp, Fx, C1, Ovf, Rs, Seen, N);
                false -> case ((is_list(Ov) andalso Ov =/= []) andalso
                    ((C =:= nil orelse C =:= []) orelse (C =:= al_nth(0, Ov)))) of
                    true -> xa_air_opt_loop_join_iv(
                        al_cdr(Ws),
                        P,
                        Pval,
                        Lp,
                        Fx,
                        al_nth(0, Ov),
                        true,
                        (al_nth(1, Ov) ++ Rs),
                        Seen,
                        N
                    );
                    false -> case maps:is_key(al_nth(1, A), Seen) of
                        true -> xa_air_opt_loop_join_iv(al_cdr(Ws), P, Pval, Lp, Fx, C, Ovf, Rs, Seen, N);
                        false -> Nx = xa_air_opt_loop_join_in_args(A, Lp, Fx),
                        case (Nx =:= nil orelse Nx =:= []) of
                            true -> nil;
                            false ->
                                xa_air_opt_loop_join_iv(
                                    (Nx ++ al_cdr(Ws)),
                                    P,
                                    Pval,
                                    Lp,
                                    Fx,
                                    C,
                                    Ovf,
                                    Rs,
                                    al_put(Seen, al_nth(1, A), true),
                                    al_wrap((N + 1))
                                )
                        end
                    end
                end
            end
        end
    end.

%% Classifies one incoming edge `q -> M` of an overflow-merge latch value: ('fast c flag) for `(l.fix.word w)` of a
%% `l.add.ovf` result, ('slow r flag) when q is reached only from the true arm of `br flag` in block r, else nil.
xa_air_opt_loop_ovf_edge(Q, Mname, J, Lp, P, Fx) ->
    Blocks = al_at(Fx, 0),
    Al = xa_air_opt_loop_edge_args(al_at(Blocks, Q), Mname),
    A = case ((Al =:= no) orelse (J >= xa_list_len(Al))) of
        true -> nil;
        false -> al_nth(J, Al)
    end,
    W = case (xa_air_opt_loop_def_op(A, Fx) =:= "l.fix.word") of
        true -> al_car(xa_air_opt_loop_def_args(A, Fx));
        false -> nil
    end,
    Wi = case al_truthy(xa_air_opt_licm_var_p(W)) of
        true -> xa_air_opt_loop_def(al_nth(1, W), Fx);
        false -> nil
    end,
    Wds = case (Wi =:= nil orelse Wi =:= []) of
        true -> nil;
        false -> xa_air_inst_dsts(Wi)
    end,
    Qps = maps:get(Q, al_at(Fx, 3), nil),
    case ((not (Wi =:= nil orelse Wi =:= [])) andalso
        (xa_list_len(Wds) =:= 2) andalso
        (al_nth(0, al_car(Wds)) =:= al_nth(1, W)) andalso
        is_number(xa_air_opt_loop_add_step(
            xa_air_opt_licm_opstr(xa_air_inst_op(Wi)),
            xa_air_inst_args(Wi),
            P,
            true,
            Fx
        )) andalso
        (xa_air_opt_licm_opstr(xa_air_inst_op(Wi)) =:= "l.add.ovf")) of
        true -> [
            fast,
            xa_air_opt_loop_add_step("l.add.ovf", xa_air_inst_args(Wi), P, true, Fx),
            al_nth(0, al_nth(1, Wds))
        ];
        false -> case ((is_list(Qps) andalso Qps =/= []) andalso
            al_null(al_cdr(Qps)) andalso
            maps:is_key(al_car(Qps), al_at(Lp, 1)) andalso
            (not (al_car(Qps) =:= al_at(Lp, 0)))) of
            true -> xa_air_opt_loop_slow_edge(Q, al_car(Qps), Blocks);
            false -> nil
        end
    end.

%% ('slow r flag) when block r ends in `br flag Q X` whose true arm is block q and false arm another block.
xa_air_opt_loop_slow_edge(Q, R, Blocks) ->
    Term = xa_air_blk_term(al_at(Blocks, R)),
    Args = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    Qn = xa_air_blk_name(al_at(Blocks, Q)),
    case ((not (Term =:= nil orelse Term =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "br") andalso
        (xa_list_len(Args) =:= 3) andalso
        al_truthy(xa_air_opt_licm_var_p(al_nth(0, Args))) andalso
        al_truthy(xa_air_opt_loop_ref_p(al_nth(1, Args))) andalso
        al_truthy(xa_air_opt_loop_ref_p(al_nth(2, Args))) andalso
        (al_nth(1, al_nth(1, Args)) =:= Qn) andalso
        (not (al_nth(1, al_nth(2, Args)) =:= Qn))) of
        true -> [slow, R, al_nth(1, al_nth(0, Args))];
        false -> nil
    end.

%% Folds the edge classes of an overflow-merge latch value into (c flag slow-rs), or nil when inconsistent.
xa_air_opt_loop_ovf_fold(Qs, Mname, J, Lp, P, Fx, C, Flag, Rs) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true ->
            case (is_number(C) andalso (not (Flag =:= nil orelse Flag =:= []))) of
                true -> [C, Flag, Rs];
                false -> nil
            end;
        false ->
            E = case maps:is_key(al_car(Qs), al_at(Lp, 1)) of
                true -> xa_air_opt_loop_ovf_edge(al_car(Qs), Mname, J, Lp, P, Fx);
                false -> nil
            end,
            case (E =:= nil orelse E =:= []) of
                true -> nil;
                false -> case (al_nth(0, E) =:= fast) of
                    true -> case (((C =:= nil orelse C =:= []) orelse (C =:= al_nth(1, E))) andalso
                        ((Flag =:= nil orelse Flag =:= []) orelse (Flag =:= al_nth(2, E)))) of
                        true -> xa_air_opt_loop_ovf_fold(al_cdr(Qs), Mname, J, Lp, P, Fx, al_nth(1, E), al_nth(2, E), Rs);
                        false -> nil
                    end;
                    false -> case ((Flag =:= nil orelse Flag =:= []) orelse (Flag =:= al_nth(2, E))) of
                        true -> xa_air_opt_loop_ovf_fold(
                            al_cdr(Qs),
                            Mname,
                            J,
                            Lp,
                            P,
                            Fx,
                            C,
                            al_nth(2, E),
                            al_cons(al_nth(1, E), Rs)
                        );
                        false -> nil
                    end
                end
            end
    end.

%% Overflow-merge step (c slow-rs) of a tagged latch value `u` that is a body block parameter, or nil.
xa_air_opt_loop_ovf_step(U, Lp, P, Fx) ->
    Site = case al_truthy(xa_air_opt_licm_var_p(U)) of
        true -> xa_air_opt_licm_site(al_nth(1, U), al_at(Fx, 2), al_at(Fx, 0));
        false -> nil
    end,
    M = case ((is_list(Site) andalso Site =/= []) andalso al_null(al_nth(1, Site))) of
        true -> al_nth(0, Site);
        false -> nil
    end,
    case ((M =:= nil orelse M =:= []) orelse
        (M =:= al_at(Lp, 0)) orelse
        (not maps:is_key(M, al_at(Lp, 1)))) of
        true -> nil;
        false ->
            Mblk = al_at(al_at(Fx, 0), M),
            J = xa_air_opt_loop_param_idx(xa_air_blk_params(Mblk), al_nth(1, U), 0),
            R = xa_air_opt_loop_ovf_fold(
                maps:get(M, al_at(Fx, 3), nil),
                xa_air_blk_name(Mblk),
                J,
                Lp,
                P,
                Fx,
                nil,
                nil,
                nil
            ),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> [al_nth(0, R), al_nth(2, R)]
            end
    end.

%% Induction record #(pidx pname pval x l c t-ref e-ref form slow-rs cname inv-p gblk incl k eq) of a canonical loop with
%% a mode-0 header guard (xa-air-opt-loop-iv-x), or nil.
xa_air_opt_loop_iv(Lp, Fx) ->
    xa_air_opt_loop_iv_x(Lp, Fx, 0).

%% Induction record of loop `lp` under guard mode `gm` (xa-air-opt-loop-guard-sp), or nil. A tagged IV must carry the
%% `fix` fact: its raw bits then never move under a GC, so every `(l.val.bits p)` agrees. inv-p marks an inverted
%% guard (exit on the true arm), gblk is the guard block; an `l.ne`/`l.eq` guard needs a power-of-two step.
% -spec xa_air_opt_loop_iv_x(any(), any(), integer()) -> any().
xa_air_opt_loop_iv_x(Lp, Fx, Gm) ->
    G = xa_air_opt_loop_guard_sp(al_at(Lp, 0), Lp, Fx, Gm, 0, nil),
    H = al_at(Lp, 0),
    Hps = xa_air_blk_params(al_at(al_at(Fx, 0), H)),
    X = case (G =:= nil orelse G =:= []) of
        true -> nil;
        false -> al_nth(1, G)
    end,
    Xop = xa_air_opt_loop_def_op(X, Fx),
    Pv = case (not al_truthy(xa_air_opt_licm_var_p(X))) of
        true -> nil;
        false -> case (Xop =:= "l.val.bits") of
            true -> al_car(xa_air_opt_loop_def_args(X, Fx));
            false -> X
        end
    end,
    Pn = case al_truthy(xa_air_opt_licm_var_p(Pv)) of
        true -> al_nth(1, Pv);
        false -> nil
    end,
    K = case (Pn =:= nil orelse Pn =:= []) of
        true -> -1;
        false -> xa_air_opt_loop_param_idx(Hps, Pn, 0)
    end,
    Pty = case (K < 0) of
        true -> nil;
        false -> al_nth(1, al_nth(K, Hps))
    end,
    Pval = (Pty =:= "val"),
    case ((K < 0) orelse
        (not (al_truthy(Pval) orelse (Pty =:= "i64"))) orelse
        (al_truthy(Pval) andalso
            (not ((Xop =:= "l.val.bits") andalso
                al_truthy(xa_air_opt_licm_tag_p(al_nth(2, al_nth(K, Hps)), "fix")))))) of
        true -> nil;
        false ->
            U = al_nth(K, al_at(Lp, 6)),
            C1 = xa_air_opt_loop_plain_step(U, Pn, Pval, Fx),
            Ov0 = case (is_number(C1) orelse (not al_truthy(Pval))) of
                true -> nil;
                false -> xa_air_opt_loop_ovf_step(U, Lp, Pn, Fx)
            end,
            Jv = case (is_number(C1) orelse (is_list(Ov0) andalso Ov0 =/= []) orelse (Gm =:= 0)) of
                true -> nil;
                false ->
                    As = xa_air_opt_loop_join_in_args(U, Lp, Fx),
                    case (As =:= nil orelse As =:= []) of
                        true -> nil;
                        false -> xa_air_opt_loop_join_iv(As, Pn, Pval, Lp, Fx, nil, nil, nil, #{}, 0)
                    end
            end,
            C = case is_number(C1) of
                true -> C1;
                false -> case (is_list(Ov0) andalso Ov0 =/= []) of
                    true -> al_nth(0, Ov0);
                    false -> case (is_list(Jv) andalso Jv =/= []) of
                        true -> al_nth(0, Jv);
                        false -> nil
                    end
                end
            end,
            Ovp = case (is_list(Ov0) andalso Ov0 =/= []) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (is_list(Jv) andalso Jv =/= []) of true -> al_nth(1, Jv); false -> nil end
            end,
            Rs = case (is_list(Ov0) andalso Ov0 =/= []) of
                true -> al_nth(1, Ov0);
                false -> case (is_list(Jv) andalso Jv =/= []) of
                    true -> al_nth(2, Jv);
                    false -> nil
                end
            end,
            case (al_truthy(al_nth(9, G)) andalso is_number(C) andalso (not ((C band al_wrap((C - 1))) =:= 0))) of
                true -> nil;
                false -> case is_number(C) of
                    true -> al_vec([
                        K,
                        Pn,
                        Pval,
                        X,
                        al_nth(2, G),
                        C,
                        al_nth(3, G),
                        al_nth(4, G),
                        case al_truthy(Ovp) of
                            true -> ovf;
                            false -> add
                        end,
                        Rs,
                        al_nth(0, G),
                        al_nth(5, G),
                        al_nth(6, G),
                        al_nth(7, G),
                        al_nth(8, G),
                        al_nth(9, G)
                    ]);
                    false -> nil
                end
            end
    end.

%% Adds fresh names for the parameters or instruction destinations `ds` to the value map: returns (vmap . taken).
xa_air_opt_loop_name_vals(Ds, Fx, Vmap, Taken) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> al_cons(Vmap, Taken);
        false ->
            Nn = xa_air_opt_licm_fresh(al_nth(0, al_car(Ds)), "_lc", 0, al_at(Fx, 2), Taken),
            xa_air_opt_loop_name_vals(
                al_cdr(Ds),
                Fx,
                al_put(Vmap, al_nth(0, al_car(Ds)), [var, Nn]),
                al_put(Taken, Nn, true)
            )
    end.

%% Adds fresh names for the destinations of insts[i..n) to the value map: returns (vmap . taken).
% -spec xa_air_opt_loop_name_insts(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_loop_name_insts(Insts, I, N, Fx, Vmap, Taken) ->
    case (I >= N) of
        true -> al_cons(Vmap, Taken);
        false ->
            R = xa_air_opt_loop_name_vals(xa_air_inst_dsts(al_at(Insts, I)), Fx, Vmap, Taken),
            xa_air_opt_loop_name_insts(Insts, al_wrap((I + 1)), N, Fx, al_car(R), al_cdr(R))
    end.

%% Fresh block and value names for a clone of `blks` (block records): returns #(bmap vmap taken).
xa_air_opt_loop_name_blks(Blks, Fx, Sfx, Bmap, Vmap, Taken) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> al_vec([Bmap, Vmap, Taken]);
        false ->
            Blk = al_car(Blks),
            Bn = xa_air_opt_loop_fresh_blk(xa_air_blk_name(Blk), Sfx, 0, al_at(Fx, 1), Taken),
            R1 = xa_air_opt_loop_name_vals(xa_air_blk_params(Blk), Fx, Vmap, al_put(Taken, Bn, true)),
            Insts = xa_air_blk_insts(Blk),
            R2 = xa_air_opt_loop_name_insts(Insts, 0, al_len(Insts), Fx, al_car(R1), al_cdr(R1)),
            xa_air_opt_loop_name_blks(
                al_cdr(Blks),
                Fx,
                Sfx,
                al_put(Bmap, xa_air_blk_name(Blk), Bn),
                al_car(R2),
                al_cdr(R2)
            )
    end.

%% Destinations or parameters renamed through the value map.
xa_air_opt_loop_ren_ds(Ds, Vmap, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Ds),
            xa_air_opt_loop_ren_ds(
                al_cdr(Ds),
                Vmap,
                al_cons(case maps:is_key(al_nth(0, D), Vmap) of
                    true -> al_cons(al_nth(1, maps:get(al_nth(0, D), Vmap, nil)), al_cdr(D));
                    false -> D
                end, Acc)
            )
    end.

%% Block parameters renamed through the value map, their `len-of` facts rewritten too.
xa_air_opt_loop_ren_params(Ps, Vmap, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            Nn = case maps:is_key(al_nth(0, P), Vmap) of
                true -> al_nth(1, maps:get(al_nth(0, P), Vmap, nil));
                false -> al_nth(0, P)
            end,
            xa_air_opt_loop_ren_params(
                al_cdr(Ps),
                Vmap,
                al_cons(case al_pairp(al_cdr(al_cdr(P))) of
                    true -> [Nn, al_nth(1, P), xa_air_opt_subst_facts(al_nth(2, P), Vmap, nil)];
                    false -> al_cons(Nn, al_cdr(P))
                end, Acc)
            )
    end.

%% Instructions of a cloned block: operands substituted and destinations renamed.
% -spec xa_air_opt_loop_ren_insts(any(), integer(), integer(), any(), any()) -> any().
xa_air_opt_loop_ren_insts(Insts, I, N, Vmap, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = xa_air_opt_subst_inst(al_at(Insts, I), Vmap),
            xa_air_opt_loop_ren_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Vmap,
                al_cons(xa_air_mk_inst(
                    xa_air_opt_loop_ren_ds(xa_air_inst_dsts(Ins), Vmap, nil),
                    xa_air_inst_op(Ins),
                    xa_air_inst_args(Ins),
                    xa_air_inst_facts(Ins),
                    xa_air_inst_src(Ins),
                    xa_air_inst_attrs(Ins)
                ), Acc)
            )
    end.

%% Clone of one block under (bmap vmap): renamed parameters, instructions, edge arguments and in-loop targets.
xa_air_opt_loop_clone_blk(Blk, Bmap, Vmap) ->
    Insts = xa_air_blk_insts(Blk),
    xa_air_mk_blk(
        -1,
        maps:get(xa_air_blk_name(Blk), Bmap, nil),
        xa_air_opt_loop_ren_params(xa_air_blk_params(Blk), Vmap, nil),
        xa_air_opt_loop_ren_insts(Insts, 0, al_len(Insts), Vmap, nil),
        xa_air_opt_loop_rt_term(xa_air_opt_subst_term(xa_air_blk_term(Blk), Vmap), Bmap, nil, nil),
        xa_air_blk_attrs(Blk)
    ).

%% Clones the blocks `blks`: returns #(new-blocks bmap vmap taken), new blocks in the order of `blks`.
xa_air_opt_loop_clone(Blks, Fx, Sfx, Taken) ->
    Nm = xa_air_opt_loop_name_blks(Blks, Fx, Sfx, #{}, #{}, Taken),
    al_vec([
        xa_air_opt_loop_clone_list(Blks, al_at(Nm, 0), al_at(Nm, 1), nil),
        al_at(Nm, 0),
        al_at(Nm, 1),
        al_at(Nm, 2)
    ]).

%% Tail-recursive list loop of xa-air-opt-loop-clone.
xa_air_opt_loop_clone_list(Blks, Bmap, Vmap, Acc) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_loop_clone_list(
                al_cdr(Blks),
                Bmap,
                Vmap,
                al_cons(xa_air_opt_loop_clone_blk(al_car(Blks), Bmap, Vmap), Acc)
            )
    end.

%% Current block records of `bids` from the working replacement map `rm` (falling back to the original blocks).
xa_air_opt_loop_cur_blks(Bids, Rm, Blocks, Acc) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_loop_cur_blks(
                al_cdr(Bids),
                Rm,
                Blocks,
                al_cons(case maps:is_key(al_car(Bids), Rm) of
                    true -> maps:get(al_car(Bids), Rm, nil);
                    false -> al_at(Blocks, al_car(Bids))
                end, Acc)
            )
    end.

%% Replaces, in a block list, the block named `name` by the block record `nblk`.
xa_air_opt_loop_replace_named(Blks, Name, Nblk, Acc) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> lists:reverse(Acc);
        false -> case (xa_air_blk_name(al_car(Blks)) =:= Name) of
            true -> xa_air_opt_loop_replace_named(al_cdr(Blks), Name, Nblk, al_cons(Nblk, Acc));
            false -> xa_air_opt_loop_replace_named(al_cdr(Blks), Name, Nblk, al_cons(al_car(Blks), Acc))
        end
    end.

%% Block named `name` in a block list, or nil.
xa_air_opt_loop_find_named(Blks, Name) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> nil;
        false -> case (xa_air_blk_name(al_car(Blks)) =:= Name) of
            true -> al_car(Blks);
            false -> xa_air_opt_loop_find_named(al_cdr(Blks), Name)
        end
    end.

%% Dispatch skeleton #(dname dparams am taken): fresh copies of the header parameters (facts kept) mapping each header
%% parameter name to its copy.
xa_air_opt_loop_disp(Lp, Fx, Taken) ->
    Hps = xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))),
    Dn = xa_air_opt_loop_fresh_blk(al_at(Lp, 5), "_lvd", 0, al_at(Fx, 1), Taken),
    R = xa_air_opt_loop_name_vals(Hps, Fx, #{}, al_put(Taken, Dn, true)),
    Dps = xa_air_opt_loop_ren_params(Hps, al_car(R), nil),
    al_vec([
        Dn,
        Dps,
        xa_air_opt_loop_am_from(Hps, xa_air_opt_loop_param_vars(Dps, nil), #{}),
        al_cdr(R)
    ]).

%% New function from the original blocks with replacements `rm` (id -> block) and appended blocks `extra`; the
%% preheader's edge to the header is redirected to the block named `dname`.
xa_air_opt_loop_assemble(Fn, Fx, Lp, Rm, Extra, Dname) ->
    Pre = al_at(Lp, 4),
    Pblk = case maps:is_key(Pre, Rm) of
        true -> maps:get(Pre, Rm, nil);
        false -> al_at(al_at(Fx, 0), Pre)
    end,
    Rm2 = al_put(Rm, Pre, xa_air_opt_loop_retarget(Pblk, al_put(#{}, al_at(Lp, 5), Dname), nil, nil)),
    xa_air_opt_rebuild_fn(
        Fn,
        xa_air_list_to_vec(xa_air_opt_loop_blk_list(al_at(Fx, 0), 0, al_len(al_at(Fx, 0)), Rm2, Extra, nil))
    ).

%% Tail-recursive block list builder of xa-air-opt-loop-assemble.
% -spec xa_air_opt_loop_blk_list(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_loop_blk_list(Blocks, I, N, Rm, Extra, Acc) ->
    case (I >= N) of
        true -> xa_rev_prepend(Acc, Extra);
        false ->
            xa_air_opt_loop_blk_list(
                Blocks,
                al_wrap((I + 1)),
                N,
                Rm,
                Extra,
                al_cons(case maps:is_key(I, Rm) of
                    true -> maps:get(I, Rm, nil);
                    false -> al_at(Blocks, I)
                end, Acc)
            )
    end.

%% Dispatch block from a skeleton, the materialization state's instructions and a terminator.
xa_air_opt_loop_disp_blk(Dk, Ms, Term) ->
    xa_air_mk_blk(
        -1,
        al_at(Dk, 0),
        al_at(Dk, 1),
        xa_air_list_to_vec(lists:reverse(al_at(Ms, 0))),
        Term,
        nil
    ).

%% Entry IV value B0 at the dispatch block: the raw bits of the entry operand of a tagged IV, the operand otherwise.
xa_air_opt_loop_b0(Iv, Dk, Ms, Fx) ->
    A0 = maps:get(al_at(Iv, 1), al_at(Dk, 2), nil),
    case al_truthy(al_at(Iv, 2)) of
        true -> xa_air_opt_loop_emit(Ms, "lv_b0", "i64", "l.val.bits", [A0], Fx);
        false -> al_cons(A0, Ms)
    end.

%% Conjunction of `b1` operands as one `b1` value: zero-extended, and-ed (xa-air-opt-loop-fold), compared with 0.
%% Returns (operand . state).
xa_air_opt_loop_all(Cs, Ms, Fx) ->
    case al_null(al_cdr(Cs)) of
        true -> al_cons(al_car(Cs), Ms);
        false ->
            A = xa_air_opt_loop_fold("l.and", Cs, Ms, Fx),
            xa_air_opt_loop_emit(al_cdr(A), "lv_ok", "b1", "l.ne", [al_car(A), ['imm-i', 0]], Fx)
    end.

%% Bitwise `op` (`l.and` or `l.or`) of the zero-extended `b1` operands `cs` (duplicates once) as one `i64` operand, each
%% extension and fold step placed right after the instruction of state `ms` that defines its operand (operands defined
%% outside `ms` fold first). Every flag of a dispatch then dies where it is made instead of all of them staying live,
%% and spilled, until one chain at the end; the value is the same (`and` / `or` are associative, commutative and
%% idempotent). Returns (operand . state).
xa_air_opt_loop_fold(Op, Cs, Ms, Fx) ->
    Defs = xa_air_opt_loop_fold_defs(al_at(Ms, 0), #{}),
    S0 = xa_air_opt_loop_fold_outs(
        Op,
        Cs,
        Defs,
        #{},
        al_cons(nil, al_vec([nil, al_at(Ms, 1), al_at(Ms, 2)])),
        Fx
    ),
    xa_air_opt_loop_fold_walk(
        Op,
        lists:reverse(al_at(Ms, 0)),
        xa_air_opt_loop_fold_pend(Cs, Defs, #{}),
        al_car(S0),
        al_cdr(S0),
        Fx
    ).

%% Map of every destination name of the instructions `insts`.
xa_air_opt_loop_fold_defs(Insts, M) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> M;
        false ->
            xa_air_opt_loop_fold_defs(
                al_cdr(Insts),
                xa_air_opt_loop_fold_ds(xa_air_inst_dsts(al_car(Insts)), M)
            )
    end.

%% The map `m` with the names of destinations `ds` added.
xa_air_opt_loop_fold_ds(Ds, M) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> M;
        false -> xa_air_opt_loop_fold_ds(al_cdr(Ds), al_put(M, al_nth(0, al_car(Ds)), true))
    end.

%% Map of the variable operands of `cs` that `defs` defines (folded during the walk).
xa_air_opt_loop_fold_pend(Cs, Defs, M) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> M;
        false -> case (al_truthy(xa_air_opt_licm_var_p(al_car(Cs))) andalso maps:is_key(al_nth(1, al_car(Cs)), Defs)) of
            true -> xa_air_opt_loop_fold_pend(al_cdr(Cs), Defs, al_put(M, al_nth(1, al_car(Cs)), true));
            false -> xa_air_opt_loop_fold_pend(al_cdr(Cs), Defs, M)
        end
    end.

%% Folds the operands of `cs` that `defs` does not define (each distinct one once, `seen` by text) into the pair
%% (acc . state), acc nil before the first. Returns the pair.
xa_air_opt_loop_fold_outs(Op, Cs, Defs, Seen, S, Fx) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> S;
        false -> case (maps:is_key(al_str(al_car(Cs)), Seen) orelse
            (al_truthy(xa_air_opt_licm_var_p(al_car(Cs))) andalso maps:is_key(al_nth(1, al_car(Cs)), Defs))) of
            true -> xa_air_opt_loop_fold_outs(Op, al_cdr(Cs), Defs, Seen, S, Fx);
            false -> xa_air_opt_loop_fold_outs(
                Op,
                al_cdr(Cs),
                Defs,
                al_put(Seen, al_str(al_car(Cs)), true),
                xa_air_opt_loop_fold_one(Op, al_car(Cs), al_car(S), al_cdr(S), Fx),
                Fx
            )
        end
    end.

%% Zero-extension of `c` folded into `acc` (nil: the extension itself becomes the accumulator). Returns (acc . state).
xa_air_opt_loop_fold_one(Op, C, Acc, Ms, Fx) ->
    Z = xa_air_opt_loop_emit(Ms, "lv_z", "i64", "l.zext", [['imm-type', "i64"], C], Fx),
    case (Acc =:= nil orelse Acc =:= []) of
        true -> Z;
        false ->
            xa_air_opt_loop_emit(
                al_cdr(Z),
                case (Op =:= "l.and") of
                    true -> "lv_a";
                    false -> "lv_or"
                end,
                "i64",
                Op,
                [Acc, al_car(Z)],
                Fx
            )
    end.

%% Forward walk of xa-air-opt-loop-fold over the instructions `insts` in order: each is re-emitted, then every pending
%% flag among its destinations is folded once. Returns (acc . state).
xa_air_opt_loop_fold_walk(Op, Insts, Pend, Acc, Ms, Fx) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> al_cons(Acc, Ms);
        false ->
            R = xa_air_opt_loop_fold_dsts(
                Op,
                xa_air_inst_dsts(al_car(Insts)),
                Pend,
                Acc,
                al_vec([al_cons(al_car(Insts), al_at(Ms, 0)), al_at(Ms, 1), al_at(Ms, 2)]),
                Fx
            ),
            xa_air_opt_loop_fold_walk(Op, al_cdr(Insts), al_at(R, 0), al_at(R, 1), al_at(R, 2), Fx)
    end.

%% Folds the pending flags among destinations `ds` (removing them from `pend`): returns #(pend acc state).
xa_air_opt_loop_fold_dsts(Op, Ds, Pend, Acc, Ms, Fx) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> al_vec([Pend, Acc, Ms]);
        false -> case maps:is_key(al_nth(0, al_car(Ds)), Pend) of
            true -> F = xa_air_opt_loop_fold_one(Op, [var, al_nth(0, al_car(Ds))], Acc, Ms, Fx),
            xa_air_opt_loop_fold_dsts(
                Op,
                al_cdr(Ds),
                maps:remove(al_nth(0, al_car(Ds)), Pend),
                al_car(F),
                al_cdr(F),
                Fx
            );
            false -> xa_air_opt_loop_fold_dsts(Op, al_cdr(Ds), Pend, Acc, Ms, Fx)
        end
    end.

%% True when every latch block in `latches` passes `(var pname)` unchanged at parameter index `k` of header `hname`.
% -spec xa_air_opt_loop_all_latches_inv_p(any(), any(), any(), integer(), any()) -> any().
xa_air_opt_loop_all_latches_inv_p(Latches, Hname, Pname, K, Blocks) ->
    case (Latches =:= nil orelse Latches =:= []) of
        true -> true;
        false ->
            Al = xa_air_opt_loop_edge_args(al_at(Blocks, al_car(Latches)), Hname),
            case ((not (Al =:= no)) andalso (K < xa_list_len(Al)) andalso (al_nth(K, Al) =:= [var, Pname])) of
                true -> xa_air_opt_loop_all_latches_inv_p(al_cdr(Latches), Hname, Pname, K, Blocks);
                false -> nil
            end
    end.

%% Common variable name passed at parameter index `k` by all outside predecessors `outs` into `hname`, or nil.
% -spec xa_air_opt_loop_outs_same_var(any(), any(), integer(), any(), any()) -> any().
xa_air_opt_loop_outs_same_var(Outs, Hname, K, Blocks, Cur) ->
    case (Outs =:= nil orelse Outs =:= []) of
        true -> Cur;
        false ->
            Al = xa_air_opt_loop_edge_args(al_at(Blocks, al_car(Outs)), Hname),
            A = case ((not (Al =:= no)) andalso (K < xa_list_len(Al))) of
                true -> al_nth(K, Al);
                false -> nil
            end,
            case (al_truthy(xa_air_opt_licm_var_p(A)) andalso
                ((Cur =:= nil orelse Cur =:= []) orelse (Cur =:= al_nth(1, A)))) of
                true -> xa_air_opt_loop_outs_same_var(al_cdr(Outs), Hname, K, Blocks, al_nth(1, A));
                false -> nil
            end
    end.

%% True when fact `f` is already present in `facts`.
xa_air_opt_loop_fact_mem_p(F, Facts) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> nil;
        false -> case (al_car(Facts) =:= F) of
            true -> true;
            false -> xa_air_opt_loop_fact_mem_p(F, al_cdr(Facts))
        end
    end.

%% Merges propagatable facts (`fix`, `kind`, and dominating `len-of`) from `src-facts` into `dst-facts`.
xa_air_opt_loop_merge_facts(SrcFacts, DstFacts, Pty, H, Fx, Changed) ->
    case (SrcFacts =:= nil orelse SrcFacts =:= []) of
        true -> al_cons(DstFacts, Changed);
        false ->
            F = al_car(SrcFacts),
            Ok = case al_truthy(xa_air_opt_loop_fact_mem_p(F, DstFacts)) of
                true -> nil;
                false -> case ((Pty =:= "val") andalso (al_str(F) =:= "fix")) of
                    true -> true;
                    false -> case ((Pty =:= "val") andalso (is_list(F) andalso F =/= []) andalso (al_str(al_car(F)) =:= "kind")) of
                        true -> true;
                        false -> case ((Pty =:= "i64") andalso
                            (is_list(F) andalso F =/= []) andalso
                            (al_str(al_car(F)) =:= "len-of") andalso
                            al_pairp(al_cdr(F))) of
                            true -> Vb = xa_air_opt_loop_dblk(al_nth(1, F), Fx),
                            case is_number(Vb) of true -> xa_air_v_dom_p(Vb, H, al_at(Fx, 5)); false -> nil end;
                            false -> nil
                        end
                    end
                end
            end,
            xa_air_opt_loop_merge_facts(
                al_cdr(SrcFacts),
                case al_truthy(Ok) of
                    true -> al_cons(F, DstFacts);
                    false -> DstFacts
                end,
                Pty,
                H,
                Fx,
                case Changed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Ok end
            )
    end.

%% Propagates invariant facts into the parameters of one loop header `h`: returns (new-params extra-fm changed-p).
% -spec xa_air_opt_loop_prop_params(any(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_loop_prop_params(Ps, K, H, Hname, Latches, Outs, Fx, Fm, Acc, Changed) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [lists:reverse(Acc), Fm, Changed];
        false ->
            P = al_car(Ps),
            Pn = al_nth(0, P),
            Pty = al_nth(1, P),
            Pfs = case al_pairp(al_cdr(al_cdr(P))) of
                true -> al_nth(2, P);
                false -> nil
            end,
            Src = case (((Pty =:= "val") orelse (Pty =:= "i64")) andalso
                al_truthy(xa_air_opt_loop_all_latches_inv_p(Latches, Hname, Pn, K, al_at(Fx, 0)))) of
                true -> xa_air_opt_loop_outs_same_var(Outs, Hname, K, al_at(Fx, 0), nil);
                false -> nil
            end,
            Sfs = case (Src =:= nil orelse Src =:= []) of
                true -> nil;
                false -> case maps:is_key(Src, Fm) of
                    true -> maps:get(Src, Fm, nil);
                    false -> xa_air_opt_licm_facts_of(Src, al_at(Fx, 2))
                end
            end,
            Mg = case (Sfs =:= nil orelse Sfs =:= []) of
                true -> [Pfs];
                false -> xa_air_opt_loop_merge_facts(Sfs, Pfs, Pty, H, Fx, nil)
            end,
            Np = case al_truthy(al_cdr(Mg)) of
                true -> [Pn, Pty, al_car(Mg)];
                false -> P
            end,
            Fm2 = case al_truthy(al_cdr(Mg)) of
                true -> al_put(Fm, Pn, al_car(Mg));
                false -> Fm
            end,
            xa_air_opt_loop_prop_params(
                al_cdr(Ps),
                al_wrap((K + 1)),
                H,
                Hname,
                Latches,
                Outs,
                Fx,
                Fm2,
                al_cons(Np, Acc),
                case Changed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(Mg) end
            )
    end.

%% Walks RPO headers (outer before inner) propagating invariant `kind`, `fix` and `len-of` facts across nested loops.
xa_air_opt_loop_prop_hdrs(Rpo, Fx, Rm, Fm, Changed) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> al_cons(Rm, Changed);
        false ->
            H = al_car(Rpo),
            case (not maps:is_key(H, al_at(Fx, 6))) of
                true -> xa_air_opt_loop_prop_hdrs(al_cdr(Rpo), Fx, Rm, Fm, Changed);
                false ->
                    Blocks = al_at(Fx, 0),
                    Latches = maps:get(H, al_at(Fx, 6), nil),
                    Body = xa_air_opt_licm_body_wl(Latches, al_put(#{}, H, true), al_at(Fx, 3), al_at(Fx, 7)),
                    Outs = xa_air_opt_licm_outside_preds(maps:get(H, al_at(Fx, 3), nil), Body, nil),
                    Hblk = al_at(Blocks, H),
                    Res = case (Outs =:= nil orelse Outs =:= []) of
                        true -> nil;
                        false ->
                            xa_air_opt_loop_prop_params(
                                xa_air_blk_params(Hblk),
                                0,
                                H,
                                xa_air_blk_name(Hblk),
                                Latches,
                                Outs,
                                Fx,
                                Fm,
                                nil,
                                nil
                            )
                    end,
                    case ((not (Res =:= nil orelse Res =:= [])) andalso al_truthy(al_nth(2, Res))) of
                        true ->
                            H2 = xa_air_mk_blk(
                                H,
                                xa_air_blk_name(Hblk),
                                al_nth(0, Res),
                                xa_air_blk_insts(Hblk),
                                xa_air_blk_term(Hblk),
                                xa_air_blk_attrs(Hblk)
                            ),
                            xa_air_opt_loop_prop_hdrs(al_cdr(Rpo), Fx, al_put(Rm, H, H2), al_nth(1, Res), true);
                        false ->
                            xa_air_opt_loop_prop_hdrs(
                                al_cdr(Rpo),
                                Fx,
                                Rm,
                                case (Res =:= nil orelse Res =:= []) of
                                    true -> Fm;
                                    false -> al_nth(1, Res)
                                end,
                                Changed
                            )
                    end
            end
    end.

%% Propagates invariant vector/string `kind`, `fix`, and dominating `len-of` facts across the nested loop headers of
%% `fn`, given its already built (non-nil) function context `fx`.
xa_air_opt_loop_prop_facts_fx(Fn, Fx) ->
    R = xa_air_opt_loop_prop_hdrs(al_at(Fx, 4), Fx, #{}, #{}, nil),
    case (not al_truthy(al_cdr(R))) of
        true -> Fn;
        false -> xa_air_opt_opt_rebuild_or_noop(Fn, Fx, al_car(R))
    end.

%% Rebuilds `fn` from `fx` with replaced blocks `rm`.
xa_air_opt_opt_rebuild_or_noop(Fn, Fx, Rm) ->
    xa_air_opt_rebuild_fn(
        Fn,
        xa_air_list_to_vec(xa_air_opt_loop_blk_list(al_at(Fx, 0), 0, al_len(al_at(Fx, 0)), Rm, nil, nil))
    ).

%% True when operand `a` is the untagged IV `u`: `(l.sar X 3)` for a tagged IV, `(var pn)` otherwise.
xa_air_opt_loop_u_p(A, Pn, Pval, Fx) ->
    case al_truthy(Pval) of
        true ->
            case (xa_air_opt_loop_def_op(A, Fx) =:= "l.sar") of
                true ->
                    case (al_nth(1, xa_air_opt_loop_def_args(A, Fx)) =:= ['imm-i', 3]) of
                        true ->
                            xa_air_opt_loop_x_p(al_nth(0, xa_air_opt_loop_def_args(A, Fx)), Pn, true, Fx);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> (A =:= [var, Pn])
    end.

%% True when operand `k` is a loop-invariant `i64` constant or variable.
xa_air_opt_loop_inv_i64_p(K, Lp, Fx) ->
    case is_number(xa_air_opt_loop_imm(K)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xa_air_opt_licm_var_p(K)) of
                true ->
                    case (xa_air_opt_licm_type_of(al_nth(1, K), al_at(Fx, 2)) =:= "i64") of
                        true ->
                            xa_air_opt_loop_inv_p(K, Lp, Fx);
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Linear form (s S ts c), S dropped when s = 0, or nil past the small ranges the dispatch assumes (|s|, |k| <= 2^20,
%% |c| <= 2^32, at most 4 terms).
% -spec xa_air_opt_loop_lin_mk(integer(), any(), any(), integer()) -> any().
xa_air_opt_loop_lin_mk(S, Sv, Ts, C) ->
    case ((S > 1048576) orelse
        (S < -1048576) orelse
        (C > 4294967296) orelse
        (C < -4294967296) orelse
        (xa_list_len(Ts) > 4) orelse
        (not al_truthy(xa_air_opt_loop_lin_small_p(Ts)))) of
        true -> nil;
        false ->
            [
                S,
                case (S =:= 0) of
                    true -> nil;
                    false -> Sv
                end,
                Ts,
                C
            ]
    end.

%% True when every term coefficient of `ts` lies in -2^20..2^20.
xa_air_opt_loop_lin_small_p(Ts) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> true;
        false -> case ((al_car(al_car(Ts)) > 1048576) orelse (al_car(al_car(Ts)) < -1048576)) of
            true -> nil;
            false -> xa_air_opt_loop_lin_small_p(al_cdr(Ts))
        end
    end.

%% Term list `ts` with `(k . a)` added: k joins the coefficient of an equal operand (a zero sum drops the term).
% -spec xa_air_opt_loop_lin_t1(any(), integer(), any(), any()) -> any().
xa_air_opt_loop_lin_t1(Ts, K, A, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> case (K =:= 0) of
            true -> lists:reverse(Acc);
            false -> lists:reverse(al_cons(al_cons(K, A), Acc))
        end;
        false -> case (al_cdr(al_car(Ts)) =:= A) of
            true -> xa_rev_prepend(
                Acc,
                case (al_wrap((K + al_car(al_car(Ts)))) =:= 0) of
                    true -> al_cdr(Ts);
                    false -> al_cons(al_cons(al_wrap((K + al_car(al_car(Ts)))), A), al_cdr(Ts))
                end
            );
            false -> xa_air_opt_loop_lin_t1(al_cdr(Ts), K, A, al_cons(al_car(Ts), Acc))
        end
    end.

%% Term list `ts` plus every term of `us` scaled by `k`.
% -spec xa_air_opt_loop_lin_ts(any(), any(), integer()) -> any().
xa_air_opt_loop_lin_ts(Ts, Us, K) ->
    case (Us =:= nil orelse Us =:= []) of
        true -> Ts;
        false ->
            xa_air_opt_loop_lin_ts(
                xa_air_opt_loop_lin_t1(Ts, al_wrap((K * al_car(al_car(Us)))), al_cdr(al_car(Us)), nil),
                al_cdr(Us),
                K
            )
    end.

%% Linear form l1 + k*l2 (|k| at most 2^20), or nil when either is nil or both scale the base by different strides.
% -spec xa_air_opt_loop_lin_add(any(), any(), integer()) -> any().
xa_air_opt_loop_lin_add(L1, L2, K) ->
    case ((L1 =:= nil orelse L1 =:= []) orelse
        (L2 =:= nil orelse L2 =:= []) orelse
        ((not (al_nth(0, L1) =:= 0)) andalso
            (not (al_nth(0, L2) =:= 0)) andalso
            (not (al_nth(1, L1) =:= al_nth(1, L2))))) of
        true -> nil;
        false ->
            xa_air_opt_loop_lin_mk(
                al_wrap((al_nth(0, L1) + al_wrap((K * al_nth(0, L2))))),
                case (al_nth(0, L1) =:= 0) of
                    true -> al_nth(1, L2);
                    false -> al_nth(1, L1)
                end,
                xa_air_opt_loop_lin_ts(al_nth(2, L1), al_nth(2, L2), K),
                al_wrap((al_nth(3, L1) + al_wrap((K * al_nth(3, L2)))))
            )
    end.

%% Form (s y nil 0) when `l` is a pure multiple (s nil nil 0) of the base and `y` an invariant `i64` operand, else nil.
xa_air_opt_loop_lin_str(L, Y, Lp, Fx) ->
    case ((is_list(L) andalso L =/= []) andalso
        (not (al_nth(0, L) =:= 0)) andalso
        al_null(al_nth(1, L)) andalso
        al_null(al_nth(2, L)) andalso
        (al_nth(3, L) =:= 0) andalso
        al_truthy(xa_air_opt_loop_inv_i64_p(Y, Lp, Fx))) of
        true -> [al_nth(0, L), Y, nil, 0];
        false -> nil
    end.

%% Linear form (s S ts c) of `i64` operand `a` over IV base B (`b` 'u: untagged, 'x: raw tagged bits): s*B (times the
%% invariant stride S) + sum of k*t over the invariant terms (k . t) of ts + c, through sums, differences, shifts,
%% disjoint-bit `l.or`, and constant multiples, and a pure multiple of B times one invariant operand; else nil.
% -spec xa_air_opt_loop_lin(any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_loop_lin(A, B, Lp, Iv, Fx, D) ->
    Op = xa_air_opt_loop_def_op(A, Fx),
    Args = xa_air_opt_loop_def_args(A, Fx),
    X = al_nth(0, Args),
    Y = al_nth(1, Args),
    Ky = xa_air_opt_loop_imm(Y),
    Kx = xa_air_opt_loop_imm(X),
    Ka = xa_air_opt_loop_imm(A),
    case is_number(Ka) of
        true -> xa_air_opt_loop_lin_mk(0, nil, nil, Ka);
        false -> case al_truthy(case (B =:= u) of
            true -> xa_air_opt_loop_u_p(A, al_at(Iv, 1), al_at(Iv, 2), Fx);
            false -> xa_air_opt_loop_x_p(A, al_at(Iv, 1), true, Fx)
        end) of
            true -> [1, nil, nil, 0];
            false -> case al_truthy(xa_air_opt_loop_inv_i64_p(A, Lp, Fx)) of
                true -> [0, nil, [al_cons(1, A)], 0];
                false -> case ((D > 8) orelse (not (xa_list_len(Args) =:= 2))) of
                    true -> nil;
                    false -> case ((Op =:= "l.add") orelse (Op =:= "l.sub")) of
                        true -> xa_air_opt_loop_lin_add(
                            xa_air_opt_loop_lin1(X, B, Lp, Iv, Fx, D),
                            xa_air_opt_loop_lin1(Y, B, Lp, Iv, Fx, D),
                            case (Op =:= "l.add") of
                                true -> 1;
                                false -> -1
                            end
                        );
                        false -> case ((Op =:= "l.or") andalso is_number(Ky) andalso al_truthy(xa_air_opt_or_disjoint_p(X, Ky, Fx))) of
                            true -> xa_air_opt_loop_lin_add(
                                xa_air_opt_loop_lin1(X, B, Lp, Iv, Fx, D),
                                xa_air_opt_loop_lin_mk(0, nil, nil, Ky),
                                1
                            );
                            false -> case ((Op =:= "l.or") andalso is_number(Kx) andalso al_truthy(xa_air_opt_or_disjoint_p(Y, Kx, Fx))) of
                                true -> xa_air_opt_loop_lin_add(
                                    xa_air_opt_loop_lin1(Y, B, Lp, Iv, Fx, D),
                                    xa_air_opt_loop_lin_mk(0, nil, nil, Kx),
                                    1
                                );
                                false -> case ((Op =:= "l.shl") andalso is_number(Ky) andalso (Ky >= 0) andalso (Ky =< 20)) of
                                    true -> xa_air_opt_loop_lin_add(
                                        [0, nil, nil, 0],
                                        xa_air_opt_loop_lin1(X, B, Lp, Iv, Fx, D),
                                        al_wrap((1 bsl (Ky band 63)))
                                    );
                                    false -> case (not (Op =:= "l.mul")) of
                                        true -> nil;
                                        false -> case (is_number(Ky) andalso (Ky =< 1048576) andalso (Ky >= -1048576)) of
                                            true -> xa_air_opt_loop_lin_add([0, nil, nil, 0], xa_air_opt_loop_lin1(X, B, Lp, Iv, Fx, D), Ky);
                                            false -> case (is_number(Kx) andalso (Kx =< 1048576) andalso (Kx >= -1048576)) of
                                                true -> xa_air_opt_loop_lin_add([0, nil, nil, 0], xa_air_opt_loop_lin1(Y, B, Lp, Iv, Fx, D), Kx);
                                                false -> S1 = xa_air_opt_loop_lin_str(xa_air_opt_loop_lin1(X, B, Lp, Iv, Fx, D), Y, Lp, Fx),
                                                case (S1 =:= nil orelse S1 =:= []) of
                                                    true -> xa_air_opt_loop_lin_str(xa_air_opt_loop_lin1(Y, B, Lp, Iv, Fx, D), X, Lp, Fx);
                                                    false -> S1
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

%% Linear form (xa-air-opt-loop-lin) of the subexpression `a` one level deeper.
% -spec xa_air_opt_loop_lin1(any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_loop_lin1(A, B, Lp, Iv, Fx, D) ->
    xa_air_opt_loop_lin(A, B, Lp, Iv, Fx, al_wrap((D + 1))).

%% Index spec (l base sar) of bounds-check index `i`: its linear form (xa-air-opt-loop-lin) over the untagged IV
%% ('u), or for a tagged IV over its raw bits ('x), inside `(l.sar W 3)` (sar t) or raw (checked against the length
%% shifted left by 3); else nil.
xa_air_opt_loop_idx(I, Lp, Iv, Fx) ->
    L = xa_air_opt_loop_lin(I, u, Lp, Iv, Fx, 0),
    Su = case al_truthy(al_at(Iv, 2)) of
        true -> xa_air_opt_loop_idx_sar_u(I, Iv, Fx);
        false -> nil
    end,
    Sa = xa_air_opt_loop_def_args(I, Fx),
    case (not (L =:= nil orelse L =:= [])) of
        true -> [L, u, nil];
        false -> case (not (Su =:= nil orelse Su =:= [])) of
            true -> [Su, u, nil];
            false -> case (not al_truthy(al_at(Iv, 2))) of
                true -> nil;
                false -> case ((xa_air_opt_loop_def_op(I, Fx) =:= "l.sar") andalso (al_nth(1, Sa) =:= ['imm-i', 3])) of
                    true -> W = xa_air_opt_loop_lin(al_car(Sa), x, Lp, Iv, Fx, 0),
                    case (W =:= nil orelse W =:= []) of
                        true -> nil;
                        false -> [W, x, true]
                    end;
                    false -> W_1 = xa_air_opt_loop_lin(I, x, Lp, Iv, Fx, 0),
                    case (W_1 =:= nil orelse W_1 =:= []) of
                        true -> nil;
                        false -> [W_1, x, nil]
                    end
                end
            end
        end
    end.

%% Bounds check `(bid cname n-opnd spec)` of body block `b`: it ends in `br (l.ult I N) ...` defined in b, with I an
%% index of spec xa-air-opt-loop-idx (not a negative constant, which always wraps from the end) and N an invariant
%% length operand; else nil.
xa_air_opt_loop_check(B, Lp, Iv, Fx) ->
    Term = xa_air_blk_term(al_at(al_at(Fx, 0), B)),
    Args = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    C = case ((not (Term =:= nil orelse Term =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "br") andalso
        (xa_list_len(Args) =:= 3) andalso
        al_truthy(xa_air_opt_licm_var_p(al_nth(0, Args)))) of
        true -> al_nth(0, Args);
        false -> nil
    end,
    Cop = case ((not (C =:= nil orelse C =:= [])) andalso (xa_air_opt_loop_dblk(al_nth(1, C), Fx) =:= B)) of
        true -> xa_air_opt_loop_def_op(C, Fx);
        false -> ""
    end,
    Ca = case ((Cop =:= "l.ult") orelse (Cop =:= "l.ule")) of
        true -> xa_air_opt_loop_def_args(C, Fx);
        false -> nil
    end,
    N = case (is_list(Ca) andalso Ca =/= []) of
        true -> al_nth(1, Ca);
        false -> nil
    end,
    K0 = case ((Cop =:= "l.ule") andalso (is_list(Ca) andalso Ca =/= [])) of
        true -> xa_air_opt_loop_imm(al_nth(0, Ca));
        false -> nil
    end,
    Sp = case (not (is_list(Ca) andalso Ca =/= [])) of
        true -> nil;
        false -> case (Cop =:= "l.ult") of
            true -> xa_air_opt_loop_idx(al_nth(0, Ca), Lp, Iv, Fx);
            false -> case (is_number(K0) andalso (K0 >= 1) andalso (K0 =< 15)) of
                true -> [[0, nil, nil, al_wrap((K0 - 1))], u, nil];
                false -> nil
            end
        end
    end,
    NOk = case case al_truthy(xa_air_opt_licm_var_p(N)) of
        true ->
            case al_truthy(xa_air_opt_loop_len_opnd_p(
                N,
                Lp,
                Fx,
                case (Cop =:= "l.ule") of
                    true -> 1;
                    false -> 0
                end
            )) of
                true ->
                    xa_air_opt_loop_inv_p(N, Lp, Fx);
                false -> nil
            end;
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Cop =:= "l.ult") of
                true ->
                    begin
                        Kn = xa_air_opt_loop_imm(N),
                        (is_number(Kn) andalso (Kn > 0))
                    end;
                false -> nil
            end
    end,
    case ((not (Sp =:= nil orelse Sp =:= [])) andalso
        al_truthy(NOk) andalso
        ((not (al_nth(0, al_car(Sp)) =:= 0)) orelse
            al_pairp(al_nth(2, al_car(Sp))) orelse
            (al_nth(3, al_car(Sp)) >= 0))) of
        true -> [B, al_nth(1, C), N, Sp];
        false -> nil
    end.

%% Bounds checks of the non-cold body blocks `bids` past the guard (dominated by its continuing arm, so the IV stays
%% below its limit there), at most 64. Cold negative-index wraparound blocks (e.g. `i + len <u len`) are skipped so
%% they never pollute the fast-path dispatch conjunction.
xa_air_opt_loop_checks(Bids, Lp, Iv, Fx, Acc) ->
    case ((Bids =:= nil orelse Bids =:= []) orelse (xa_list_len(Acc) >= 64)) of
        true -> lists:reverse(Acc);
        false -> case ((al_car(Bids) =:= al_at(Lp, 0)) orelse
            al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_at(al_at(Fx, 0), al_car(Bids))), "cold")) orelse
            (not al_truthy(xa_air_v_dom_p(maps:get(al_nth(1, al_at(Iv, 6)), al_at(Fx, 1), nil), al_car(Bids), al_at(Fx, 5))))) of
            true -> xa_air_opt_loop_checks(al_cdr(Bids), Lp, Iv, Fx, Acc);
            false -> Ck = xa_air_opt_loop_check(al_car(Bids), Lp, Iv, Fx),
            xa_air_opt_loop_checks(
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

%% Appends `(= (fresh dty) (op args...))` to the dispatch state #(good bad ms): returns (operand . state).
xa_air_opt_loop_semit(St, Base, Dty, Op, Args, Fx) ->
    E = xa_air_opt_loop_emit(al_at(St, 2), Base, Dty, Op, Args, Fx),
    al_cons(al_car(E), al_vec([al_at(St, 0), al_at(St, 1), al_cdr(E)])).

%% Emits the test `(op a b)` into the dispatch state, its result joining the terms that must hold: returns the state.
xa_air_opt_loop_good(Op, A, B, St, Fx) ->
    E = xa_air_opt_loop_semit(St, "lv_c", "b1", Op, [A, B], Fx),
    al_vec([al_cons(al_car(E), al_at(al_cdr(E), 0)), al_at(al_cdr(E), 1), al_at(al_cdr(E), 2)]).

%% Emits `(op a b)` with its signed-overflow flag (op `l.add.ovf`, `l.sub.ovf` or `l.mul.ovf`), the flag joining the
%% terms that must not hold: returns (result . state). Adding a zero constant emits nothing.
xa_air_opt_loop_ovf(Op, A, B, St, Fx) ->
    case ((Op =:= "l.add.ovf") andalso (B =:= ['imm-i', 0])) of
        true -> al_cons(A, St);
        false ->
            E = xa_air_opt_loop_emit2(al_at(St, 2), "lv_r", "i64", "lv_o", "b1", Op, [A, B], Fx),
            al_cons(al_nth(0, E), al_vec([al_at(St, 0), al_cons(al_nth(1, E), al_at(St, 1)), al_nth(2, E)]))
    end.

%% Adds one term holding when no overflow flag of the state's `bad` list is set: returns the state (nil stays nil).
xa_air_opt_loop_nobad(St, Fx) ->
    case ((St =:= nil orelse St =:= []) orelse al_null(al_at(St, 1))) of
        true -> St;
        false ->
            O = xa_air_opt_loop_fold("l.or", al_at(St, 1), al_at(St, 2), Fx),
            E = xa_air_opt_loop_emit(al_cdr(O), "lv_nov", "b1", "l.eq", [al_car(O), ['imm-i', 0]], Fx),
            al_vec([al_cons(al_car(E), al_at(St, 0)), nil, al_cdr(E)])
    end.

%% Effective exclusive IV limit L': L, else L - k (+ 1 when inclusive), wrapping for the short-trip test; with `ck` it
%% and L + c are redone overflow-checked, so `X + k` never wraps below L' + c. A constant L' is folded only inside the
%% fixnum range the compiler computes in. Returns (limit . state), or nil for a BigInt L or an out-of-range constant.
xa_air_opt_loop_leff(Iv, L, St, Fx, Ck) ->
    K = al_at(Iv, 14),
    Incl = al_at(Iv, 13),
    Lv = xa_air_opt_loop_imm(L),
    case ((K =:= 0) andalso (not al_truthy(Incl))) of
        true -> al_cons(L, St);
        false -> case is_number(Lv) of
            true -> case ((Lv < al_wrap((-1152921504606846976 + K))) orelse
                (al_truthy(Incl) andalso (K =:= 0) andalso (Lv =:= 1152921504606846975))) of
                true -> nil;
                false ->
                    al_cons([
    'imm-i',
    al_wrap((al_wrap((Lv - K)) + case al_truthy(Incl) of
        true -> 1;
        false -> 0
    end))
], St)
            end;
            false -> case (not al_truthy(xa_air_opt_licm_var_p(L))) of
                true -> nil;
                false -> Lk = case (K =:= 0) of
                    true -> al_cons(L, St);
                    false -> xa_air_opt_loop_op2(Ck, "l.sub", L, ['imm-i', K], St, Fx)
                end,
                Li = case al_truthy(Incl) of
                    true -> xa_air_opt_loop_op2(Ck, "l.add", al_car(Lk), ['imm-i', 1], al_cdr(Lk), Fx);
                    false -> Lk
                end,
                case al_truthy(Ck) of
                    true -> al_cons(al_car(Li), al_cdr(xa_air_opt_loop_ovf("l.add.ovf", L, ['imm-i', al_at(Iv, 5)], al_cdr(Li), Fx)));
                    false -> Li
                end
            end
        end
    end.

%% `(op a b)` into the dispatch state: overflow-checked (xa-air-opt-loop-ovf) when `ck`, else wrapping.
xa_air_opt_loop_op2(Ck, Op, A, B, St, Fx) ->
    case al_truthy(Ck) of
        true -> xa_air_opt_loop_ovf((Op ++ ".ovf"), A, B, St, Fx);
        false -> xa_air_opt_loop_semit(St, "lv_le", "i64", Op, [A, B], Fx)
    end.

%% Materialized terms ((k . operand) ...) of the term list `ts` at the dispatch: (terms . state), or nil.
xa_air_opt_loop_mat_ts(Ts, Lp, Fx, Am, Ms, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> al_cons(lists:reverse(Acc), Ms);
        false ->
            R = xa_air_opt_loop_mat(al_cdr(al_car(Ts)), Lp, Fx, Am, Ms, 0),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false ->
                    xa_air_opt_loop_mat_ts(
                        al_cdr(Ts),
                        Lp,
                        Fx,
                        Am,
                        al_cdr(R),
                        al_cons(al_cons(al_car(al_car(Ts)), al_car(R)), Acc)
                    )
            end
    end.

%% Group list `gs` of (key cmin cmax) with the constant `c` joined to the group of `key` (a new one when absent).
% -spec xa_air_opt_loop_gput(any(), any(), integer(), any()) -> any().
xa_air_opt_loop_gput(Gs, Key, C, Acc) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> lists:reverse(al_cons([Key, C, C], Acc));
        false -> case (al_car(al_car(Gs)) =:= Key) of
            true -> G = al_car(Gs),
            xa_rev_prepend(
                Acc,
                al_cons([
                    Key,
                    case (C < al_nth(1, G)) of
                        true -> C;
                        false -> al_nth(1, G)
                    end,
                    case (C > al_nth(2, G)) of
                        true -> C;
                        false -> al_nth(2, G)
                    end
                ], al_cdr(Gs))
            );
            false -> xa_air_opt_loop_gput(al_cdr(Gs), Key, C, al_cons(al_car(Gs), Acc))
        end
    end.

%% Dispatch groups (key cmin cmax) of the checks `cks`: checks of one length N whose indices differ only in c share
%% the key (N base sar s S terms) of materialized operands. Returns (groups . ms), or nil.
xa_air_opt_loop_groups(Cks, Lp, Fx, Am, Ms, Acc) ->
    case (Cks =:= nil orelse Cks =:= []) of
        true -> al_cons(Acc, Ms);
        false ->
            Sp = al_nth(3, al_car(Cks)),
            L = al_nth(0, Sp),
            Rn = xa_air_opt_loop_mat(al_nth(2, al_car(Cks)), Lp, Fx, Am, Ms, 0),
            Rs = case ((Rn =:= nil orelse Rn =:= []) orelse al_null(al_nth(1, L))) of
                true -> Rn;
                false -> xa_air_opt_loop_mat(al_nth(1, L), Lp, Fx, Am, al_cdr(Rn), 0)
            end,
            Rt = case (Rs =:= nil orelse Rs =:= []) of
                true -> nil;
                false -> xa_air_opt_loop_mat_ts(al_nth(2, L), Lp, Fx, Am, al_cdr(Rs), nil)
            end,
            case (Rt =:= nil orelse Rt =:= []) of
                true -> nil;
                false ->
                    xa_air_opt_loop_groups(
                        al_cdr(Cks),
                        Lp,
                        Fx,
                        Am,
                        al_cdr(Rt),
                        xa_air_opt_loop_gput(
                            Acc,
                            [
                                al_car(Rn),
                                al_nth(1, Sp),
                                al_nth(2, Sp),
                                al_nth(0, L),
                                case al_null(al_nth(1, L)) of
                                    true -> nil;
                                    false -> al_car(Rs)
                                end,
                                al_car(Rt)
                            ],
                            al_nth(3, L),
                            nil
                        )
                    )
            end
    end.

%% Sum of the materialized terms `ts` ((k . operand) ...) added to operand `acc` (nil when none yet), overflow-checked:
%% returns (operand-or-nil . state).
xa_air_opt_loop_tsum(Ts, Acc, St, Fx) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> al_cons(Acc, St);
        false ->
            P = case (al_car(al_car(Ts)) =:= 1) of
                true -> al_cons(al_cdr(al_car(Ts)), St);
                false -> xa_air_opt_loop_ovf("l.mul.ovf", al_cdr(al_car(Ts)), ['imm-i', al_car(al_car(Ts))], St, Fx)
            end,
            S = case (Acc =:= nil orelse Acc =:= []) of
                true -> P;
                false -> xa_air_opt_loop_ovf("l.add.ovf", Acc, al_car(P), al_cdr(P), Fx)
            end,
            xa_air_opt_loop_tsum(al_cdr(Ts), al_car(S), al_cdr(S), Fx)
    end.

%% Group endpoint s*W + T + c (W the IV endpoint already times the stride, T the term sum or nil), shifted right by 3
%% under `sar`, overflow-checked: returns (operand . state), an immediate when s = 0 and T is nil.
% -spec xa_air_opt_loop_gend(any(), integer(), any(), integer(), any(), any(), any()) -> any().
xa_air_opt_loop_gend(W, S, Tt, C, Sar, St, Fx) ->
    P = case ((S =:= 0) orelse (S =:= 1)) of
        true ->
            al_cons(case (S =:= 0) of
    true -> nil;
    false -> W
end, St);
        false -> xa_air_opt_loop_ovf("l.mul.ovf", W, ['imm-i', S], St, Fx)
    end,
    Q = case (al_null(al_car(P)) orelse (Tt =:= nil orelse Tt =:= [])) of
        true ->
            al_cons(case al_null(al_car(P)) of
    true -> Tt;
    false -> al_car(P)
end, al_cdr(P));
        false -> xa_air_opt_loop_ovf("l.add.ovf", al_car(P), Tt, al_cdr(P), Fx)
    end,
    E = case al_null(al_car(Q)) of
        true ->
            al_cons([
    'imm-i',
    case (not al_truthy(Sar)) of
        true -> C;
        false -> case (C < 0) of
            true -> -1;
            false -> al_wrap(al_div(C, 8))
        end
    end
], al_cdr(Q));
        false -> xa_air_opt_loop_ovf("l.add.ovf", al_car(Q), ['imm-i', C], al_cdr(Q), Fx)
    end,
    case (al_truthy(Sar) andalso (not al_null(al_car(Q)))) of
        true -> xa_air_opt_loop_semit(al_cdr(E), "lv_ix", "i64", "l.sar", [al_car(E), ['imm-i', 3]], Fx);
        false -> E
    end.

%% Dispatch terms of group `g` over the IV endpoints `ep` #(b0 xhi ulo uhi): S >= 0 for a stride S, lo = s*Wlo + T +
%% cmin >= 0 and hi = s*Whi + T + cmax < N (W the endpoints times S, swapped for s < 0; shifted right by 3 under sar),
%% exactly the conjunction of its checks. Returns the state, or nil for a negative constant endpoint.
xa_air_opt_loop_gcond(G, Ep, St, Fx) ->
    Key = al_nth(0, G),
    S = al_nth(3, Key),
    Sv = al_nth(4, Key),
    Bx = (al_nth(1, Key) =:= x),
    St1 = case (Sv =:= nil orelse Sv =:= []) of
        true -> St;
        false -> xa_air_opt_loop_good("l.ge", Sv, ['imm-i', 0], St, Fx)
    end,
    W0 = case (Sv =:= nil orelse Sv =:= []) of
        true ->
            al_cons(al_at(Ep, case al_truthy(Bx) of
    true -> 0;
    false -> 2
end), St1);
        false ->
            xa_air_opt_loop_ovf(
                "l.mul.ovf",
                al_at(Ep, case al_truthy(Bx) of
                    true -> 0;
                    false -> 2
                end),
                Sv,
                St1,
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
    Tt = xa_air_opt_loop_tsum(al_nth(5, Key), nil, al_cdr(W1), Fx),
    Lo = xa_air_opt_loop_gend(
        al_car(case (S < 0) of
            true -> W1;
            false -> W0
        end),
        S,
        al_car(Tt),
        al_nth(1, G),
        al_nth(2, Key),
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
        al_nth(2, G),
        al_nth(2, Key),
        al_cdr(Lo),
        Fx
    ),
    Lv = xa_air_opt_loop_imm(al_car(Lo)),
    Hv = xa_air_opt_loop_imm(al_car(Hi)),
    Nv = xa_air_opt_loop_imm(al_nth(0, Key)),
    St2 = case is_number(Lv) of
        true -> al_cdr(Hi);
        false -> xa_air_opt_loop_good("l.ge", al_car(Lo), ['imm-i', 0], al_cdr(Hi), Fx)
    end,
    case (is_number(Lv) andalso (Lv < 0)) of
        true -> nil;
        false -> case (is_number(Hv) andalso is_number(Nv)) of
            true -> case (Hv < Nv) of
                true -> St2;
                false -> nil
            end;
            false -> case is_number(Hv) of
                true -> xa_air_opt_loop_good("l.gt", al_nth(0, Key), al_car(Hi), St2, Fx);
                false -> xa_air_opt_loop_good("l.lt", al_car(Hi), al_nth(0, Key), St2, Fx)
            end
        end
    end.

%% Dispatch terms of every group: returns the state or nil.
xa_air_opt_loop_gconds(Gs, Ep, St, Fx) ->
    case ((Gs =:= nil orelse Gs =:= []) orelse (St =:= nil orelse St =:= [])) of
        true -> St;
        false -> xa_air_opt_loop_gconds(al_cdr(Gs), Ep, xa_air_opt_loop_gcond(al_car(Gs), Ep, St, Fx), Fx)
    end.

%% BCE dispatch state `#(ok sm k ms)`: `sm` tests a short trip (`L' - B0 < 8c`, L' of xa-air-opt-loop-leff) by the first
%% True when any check in `cks` has a constant positive length immediate `(i K)`.
% local
xa_air_opt_loop_has_clen_p(Cks) ->
    case (Cks =:= nil orelse Cks =:= []) of
        true -> nil;
        false -> case is_number(xa_air_opt_loop_imm(al_nth(2, al_car(Cks)))) of
            true -> true;
            false -> xa_air_opt_loop_has_clen_p(al_cdr(Cks))
        end
    end.

%% True when a read-only loop (`wf` nil) merits a low short-trip cutoff (`mt = 2`): constant-length LUT checks
%% where eliminating invariant string checks also unlocks LICM hoisting of the LUT decode chain.
% local
xa_air_opt_loop_low_mt_p(Cks, Wf, Lp, Iv, Fx) ->
    case (Wf =:= nil orelse Wf =:= []) of true -> xa_air_opt_loop_has_clen_p(Cks); false -> nil end.

%% Emit pure unsigned remainder `rd mod c` (`c > 1`, non-power-of-two) via Granlund-Montgomery `l.umulh`+shifts so
%% exact strided BCE works on every function regardless of whether its effect set carries `div`.
% local
% -spec xa_air_opt_loop_semit_urem(any(), any(), integer(), any()) -> any().
xa_air_opt_loop_semit_urem(St, Rd, C, Fx) ->
    Lp = xa_air_opt_ceil_log2_pair(C, 2, 1),
    L = al_car(Lp),
    PL = al_cdr(Lp),
    S = al_wrap((L - 1)),
    PS = al_div(PL, 2),
    W64 = 18446744073709551616,
    P64s = (W64 * PS),
    R2 = (C - al_mod(P64s, C)),
    Nworst = ((W64 - 1) - al_mod(W64, C)),
    Q = case ((Nworst * R2) < P64s) of
        true ->
            T1 = xa_air_opt_loop_semit(St, "lv_um", "i64", "l.umulh", [Rd, ['imm-i', (al_div(P64s, C) + 1)]], Fx),
            xa_air_opt_loop_semit(al_cdr(T1), "lv_uq", "i64", "l.shr", [al_car(T1), ['imm-i', S]], Fx);
        false ->
            M1 = (al_div((W64 * (PL - C)), C) + 1),
            T1_1 = xa_air_opt_loop_semit(St, "lv_um", "i64", "l.umulh", [Rd, ['imm-i', M1]], Fx),
            T2 = xa_air_opt_loop_semit(al_cdr(T1_1), "lv_ud", "i64", "l.sub", [Rd, al_car(T1_1)], Fx),
            T3 = xa_air_opt_loop_semit(al_cdr(T2), "lv_uh", "i64", "l.shr", [al_car(T2), ['imm-i', 1]], Fx),
            T4 = xa_air_opt_loop_semit(al_cdr(T3), "lv_ua", "i64", "l.add", [al_car(T1_1), al_car(T3)], Fx),
            xa_air_opt_loop_semit(al_cdr(T4), "lv_uq", "i64", "l.shr", [al_car(T4), ['imm-i', S]], Fx)
    end,
    Qd = xa_air_opt_loop_semit(al_cdr(Q), "lv_qd", "i64", "l.mul", [al_car(Q), ['imm-i', C]], Fx),
    xa_air_opt_loop_semit(al_cdr(Qd), "lv_rm", "i64", "l.sub", [Rd, al_car(Qd)], Fx).

%% BCE dispatch state `#(ok sm k ms)`: `sm` tests a short trip (`L' - B0 < mt*c`, L' of xa-air-opt-loop-leff) by the first
%% `k` instructions; the IV spans B0 to its last value below L', exactly `L' - 1 - ((L' - 1 - B0) mod c)` for any
%% constant positive stride c (power-of-two via bitmask, non-power-of-two via pure Granlund-Montgomery `l.umulh`),
%% else `L' - 1` (tagged: & -8). `ok` conjoins `B0 < L'`, `L' + c > L'`, `B0 >= 0` and `(L' - B0) & (c - 1) = 0` under
%% an `l.ne`/`l.eq` guard (`k = 0`, `incl = nil`), every group test (xa-air-opt-loop-gcond) free of signed overflow,
%% and the writable plan's probes (`wf`). Returns nil when a term cannot be materialized.
xa_air_opt_loop_bce_cond(Cks, Fcks, Wf, Lp, Iv, Fx, Dk) ->
    xa_air_opt_loop_bce_cond_ex(Cks, Fcks, Wf, Lp, Iv, Fx, Dk, true).

xa_air_opt_loop_bce_cond_ex(Cks, Fcks, Wf, Lp, Iv, Fx, Dk, TrapOk) ->
    Am = al_at(Dk, 2),
    Pval = al_at(Iv, 2),
    C = al_at(Iv, 5),
    B0 = xa_air_opt_loop_b0_lp(Lp, Iv, Dk, xa_air_opt_loop_ms(al_at(Dk, 3)), Fx),
    Ml = xa_air_opt_loop_mat(al_at(Iv, 4), Lp, Fx, Am, al_cdr(B0), 0),
    Mt = case (xa_list_len(Cks) >= 4) of
        true -> 3;
        false -> case al_truthy(xa_air_opt_loop_low_mt_p(Cks, Wf, Lp, Iv, Fx)) of
            true -> 2;
            false -> 8
        end
    end,
    Le = case (Ml =:= nil orelse Ml =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_leff(Iv, al_car(Ml), al_vec([nil, nil, al_cdr(Ml)]), Fx, nil)
    end,
    case ((Le =:= nil orelse Le =:= []) orelse
        al_truthy(xa_air_opt_loop_short_trip_p(al_car(Le), Iv, Fx, C, Mt))) of
        true -> nil;
        false ->
            Lim = al_car(Le),
            Tc = xa_air_opt_loop_semit(al_cdr(Le), "lv_tc", "i64", "l.sub", [Lim, al_car(B0)], Fx),
            Sm = xa_air_opt_loop_semit(
                al_cdr(Tc),
                "lv_sm",
                "b1",
                "l.lt",
                [al_car(Tc), ['imm-i', al_wrap((Mt * C))]],
                Fx
            ),
            K = xa_list_len(al_at(al_at(al_cdr(Sm), 2), 0)),
            Lc = xa_air_opt_loop_semit(
                xa_air_opt_loop_good(
                    "l.lt",
                    al_car(B0),
                    Lim,
                    al_cdr(xa_air_opt_loop_leff(Iv, al_car(Ml), al_cdr(Sm), Fx, true)),
                    Fx
                ),
                "lv_lc",
                "i64",
                "l.add",
                [Lim, ['imm-i', C]],
                Fx
            ),
            S2 = xa_air_opt_loop_good("l.gt", al_car(Lc), Lim, al_cdr(Lc), Fx),
            Dv = case ((not al_truthy(al_at(Iv, 15))) orelse (C =:= 1)) of
                true -> al_cons(nil, S2);
                false -> xa_air_opt_loop_semit(S2, "lv_dv", "i64", "l.and", [al_car(Tc), ['imm-i', al_wrap((C - 1))]], Fx)
            end,
            S3b = case al_null(al_car(Dv)) of
                true -> al_cdr(Dv);
                false -> xa_air_opt_loop_good("l.eq", al_car(Dv), ['imm-i', 0], al_cdr(Dv), Fx)
            end,
            S3 = case (al_truthy(al_at(Iv, 15)) andalso al_null(al_at(Iv, 13)) andalso (al_at(Iv, 14) =:= 0)) of
                true -> xa_air_opt_loop_good("l.ge", al_car(B0), ['imm-i', 0], S3b, Fx);
                false -> S3b
            end,
            LimT0 = begin
                Lv = xa_air_opt_loop_imm(Lim),
                case is_number(Lv) of
                    true -> (al_mod(Lv, 8) == 0);
                    false -> xa_air_opt_tag0_i64_p(al_at(Iv, 4), Fx)
                end
            end,
            T0S8 = case al_truthy(Pval) of
                true ->
                    case (C =:= 8) of
                        true ->
                            case (not al_truthy(al_at(Iv, 13))) of
                                true ->
                                    case (al_at(Iv, 14) =:= 0) of
                                        true ->
                                            case (al_car(B0) =:= ['imm-i', 0]) of true -> LimT0; false -> nil end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Lm1 = case al_truthy(T0S8) of
                true -> nil;
                false -> xa_air_opt_loop_semit(S3, "lv_lm1", "i64", "l.sub", [Lim, ['imm-i', 1]], Fx)
            end,
            P2 = ((not al_truthy(T0S8)) andalso (C > 1) andalso ((C band al_wrap((C - 1))) =:= 0)),
            Np2 = ((not al_truthy(T0S8)) andalso
                (not al_truthy(P2)) andalso
                (C > case al_truthy(Pval) of
                    true -> 8;
                    false -> 1
                end)),
            Rd = case (al_truthy(P2) orelse al_truthy(Np2)) of
                true -> xa_air_opt_loop_semit(al_cdr(Lm1), "lv_rd", "i64", "l.sub", [al_car(Lm1), al_car(B0)], Fx);
                false -> Lm1
            end,
            Rm = case al_truthy(P2) of
                true -> xa_air_opt_loop_semit(
                    al_cdr(Rd),
                    "lv_rm",
                    "i64",
                    "l.and",
                    [al_car(Rd), ['imm-i', al_wrap((C - 1))]],
                    Fx
                );
                false -> case al_truthy(Np2) of
                    true -> xa_air_opt_loop_semit_urem(al_cdr(Rd), al_car(Rd), C, Fx);
                    false -> Rd
                end
            end,
            Xhi = case al_truthy(T0S8) of
                true -> xa_air_opt_loop_semit(S3, "lv_xh", "i64", "l.sub", [Lim, ['imm-i', 8]], Fx);
                false -> case (al_truthy(P2) orelse al_truthy(Np2)) of
                    true -> xa_air_opt_loop_semit(al_cdr(Rm), "lv_xh", "i64", "l.sub", [al_car(Lm1), al_car(Rm)], Fx);
                    false -> case al_truthy(Pval) of
                        true -> xa_air_opt_loop_semit(al_cdr(Lm1), "lv_xh", "i64", "l.and", [al_car(Lm1), ['imm-i', -8]], Fx);
                        false -> Lm1
                    end
                end
            end,
            Ulo = case al_truthy(Pval) of
                true -> xa_air_opt_loop_semit(al_cdr(Xhi), "lv_ul", "i64", "l.sar", [al_car(B0), ['imm-i', 3]], Fx);
                false -> al_cons(al_car(B0), al_cdr(Xhi))
            end,
            Uhi = case al_truthy(Pval) of
                true -> xa_air_opt_loop_semit(al_cdr(Ulo), "lv_uh", "i64", "l.sar", [al_car(Xhi), ['imm-i', 3]], Fx);
                false -> al_cons(al_car(Xhi), al_cdr(Ulo))
            end,
            Ep = al_vec([al_car(B0), al_car(Xhi), al_car(Ulo), al_car(Uhi)]),
            Gs = xa_air_opt_loop_groups(Cks, Lp, Fx, Am, al_at(al_cdr(Uhi), 2), nil),
            St0 = case (Gs =:= nil orelse Gs =:= []) of
                true -> nil;
                false ->
                    xa_air_opt_loop_gconds(
                        al_car(Gs),
                        Ep,
                        al_vec([al_at(al_cdr(Uhi), 0), al_at(al_cdr(Uhi), 1), al_cdr(Gs)]),
                        Fx
                    )
            end,
            St1 = case (St0 =:= nil orelse St0 =:= []) of
                true -> nil;
                false -> xa_air_opt_loop_ffi_conds(Fcks, Lp, Iv, Fx, Am, Ep, St0, #{})
            end,
            St = case (St1 =:= nil orelse St1 =:= []) of
                true -> nil;
                false -> xa_air_opt_loop_nobad(St1, Fx)
            end,
            Wc = case (St =:= nil orelse St =:= []) of
                true -> nil;
                false -> case (Wf =:= nil orelse Wf =:= []) of
                    true -> al_cons(al_at(St, 0), al_at(St, 2));
                    false -> xa_air_opt_loop_wf_conds(Wf, Am, al_at(St, 2), al_at(St, 0), Fx)
                end
            end,
            Ok = case (Wc =:= nil orelse Wc =:= []) of
                true -> nil;
                false -> xa_air_opt_loop_all(al_car(Wc), al_cdr(Wc), Fx)
            end,
            case (Ok =:= nil orelse Ok =:= []) of
                true -> nil;
                false -> al_vec([al_car(Ok), al_car(Sm), K, al_cdr(Ok)])
            end
    end.

%% The first `k` elements of `xs` and the rest: (head . tail).
% -spec xa_air_opt_loop_split(any(), integer(), any()) -> any().
xa_air_opt_loop_split(Xs, K, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (K =< 0)) of
        true -> al_cons(lists:reverse(Acc), Xs);
        false -> xa_air_opt_loop_split(al_cdr(Xs), al_wrap((K - 1)), al_cons(al_car(Xs), Acc))
    end.

%% Names of the values defined in the blocks `bids` (parameters and instruction destinations) as a set.
xa_air_opt_loop_defs(Bids, Blocks, M) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> M;
        false ->
            Blk = al_at(Blocks, al_car(Bids)),
            xa_air_opt_loop_defs(
                al_cdr(Bids),
                Blocks,
                xa_air_opt_loop_dset_insts(
                    xa_air_blk_insts(Blk),
                    0,
                    al_len(xa_air_blk_insts(Blk)),
                    xa_air_opt_loop_dset(xa_air_blk_params(Blk), M)
                )
            )
    end.

%% Adds the destination names of insts[i..n) to a set.
% -spec xa_air_opt_loop_dset_insts(any(), integer(), integer(), any()) -> any().
xa_air_opt_loop_dset_insts(Insts, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            xa_air_opt_loop_dset_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_air_opt_loop_dset(xa_air_inst_dsts(al_at(Insts, I)), M)
            )
    end.

%% Adds the names of parameters or destinations to a set.
xa_air_opt_loop_dset(Ds, M) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> M;
        false -> xa_air_opt_loop_dset(al_cdr(Ds), al_put(M, al_nth(0, al_car(Ds)), true))
    end.

%% Adds to `acc` (a set) the names of `defs` read by the operands, edge arguments or `len-of` facts in `ops`.
xa_air_opt_loop_uses_ops(Ops, Defs, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            A = al_car(Ops),
            case al_truthy(xa_air_opt_loop_ref_p(A)) of
                true -> xa_air_opt_loop_uses_ops((al_nth(2, A) ++ al_cdr(Ops)), Defs, Acc);
                false -> case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= 'sw-arm')) of
                    true -> xa_air_opt_loop_uses_ops(al_cons(al_nth(2, A), al_cdr(Ops)), Defs, Acc);
                    false -> case (al_truthy(xa_air_opt_licm_var_p(A)) andalso maps:is_key(al_nth(1, A), Defs)) of
                        true -> xa_air_opt_loop_uses_ops(al_cdr(Ops), Defs, al_put(Acc, al_nth(1, A), true));
                        false -> case ((is_list(A) andalso A =/= []) andalso
                            (al_str(al_car(A)) =:= "len-of") andalso
                            al_pairp(al_cdr(A)) andalso
                            maps:is_key(al_nth(1, A), Defs)) of
                            true -> xa_air_opt_loop_uses_ops(al_cdr(Ops), Defs, al_put(Acc, al_nth(1, A), true));
                            false -> xa_air_opt_loop_uses_ops(al_cdr(Ops), Defs, Acc)
                        end
                    end
                end
            end
    end.

%% Adds the uses of `defs` by insts[i..n) to a set.
% -spec xa_air_opt_loop_uses_insts(any(), integer(), integer(), any(), any()) -> any().
xa_air_opt_loop_uses_insts(Insts, I, N, Defs, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            xa_air_opt_loop_uses_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Defs,
                xa_air_opt_loop_uses_ops(
                    xa_air_inst_facts(Ins),
                    Defs,
                    xa_air_opt_loop_uses_ops(xa_air_inst_args(Ins), Defs, Acc)
                )
            )
    end.

%% Set of loop-defined names used by blocks outside the loop body (blocks b..nb-1).
% -spec xa_air_opt_loop_out_uses(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_loop_out_uses(Blocks, B, Nb, Body, Defs, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            Acc1 = case maps:is_key(B, Body) of
                true -> Acc;
                false ->
                    xa_air_opt_loop_uses_ops(
                        case (Term =:= nil orelse Term =:= []) of
                            true -> nil;
                            false -> xa_air_term_args(Term)
                        end,
                        Defs,
                        xa_air_opt_loop_uses_insts(
                            xa_air_blk_insts(Blk),
                            0,
                            al_len(xa_air_blk_insts(Blk)),
                            Defs,
                            xa_air_opt_loop_uses_params(xa_air_blk_params(Blk), Defs, Acc)
                        )
                    )
            end,
            xa_air_opt_loop_out_uses(Blocks, al_wrap((B + 1)), Nb, Body, Defs, Acc1)
    end.

%% Adds the uses of `defs` by the `len-of` facts of block parameters to a set.
xa_air_opt_loop_uses_params(Ps, Defs, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            xa_air_opt_loop_uses_params(
                al_cdr(Ps),
                Defs,
                case al_pairp(al_cdr(al_cdr(al_car(Ps)))) of
                    true -> xa_air_opt_loop_uses_ops(al_nth(2, al_car(Ps)), Defs, Acc);
                    false -> Acc
                end
            )
    end.

%% Exit parameters for the loop values `us` used after the loop: returns (params subst taken) with fresh names, the
%% values' types and their facts minus `len-of`.
xa_air_opt_loop_exit_params(Us, Fx, Taken, Ps, Subst) ->
    case (Us =:= nil orelse Us =:= []) of
        true -> [lists:reverse(Ps), Subst, Taken];
        false ->
            U = al_car(Us),
            Nn = xa_air_opt_licm_fresh(U, "_lx", 0, al_at(Fx, 2), Taken),
            Fs = xa_air_opt_loop_local_facts(xa_air_opt_licm_facts_of(U, al_at(Fx, 2)), nil),
            xa_air_opt_loop_exit_params(
                al_cdr(Us),
                Fx,
                al_put(Taken, Nn, true),
                al_cons([Nn, xa_air_opt_licm_type_of(U, al_at(Fx, 2)), Fs], Ps),
                al_put(Subst, U, [var, Nn])
            )
    end.

%% Rewrites every block outside the loop body through `subst`, into the replacement map.
% -spec xa_air_opt_loop_subst_out(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_loop_subst_out(Blocks, B, Nb, Body, Subst, Rm) ->
    case (B >= Nb) of
        true -> Rm;
        false ->
            Blk = case maps:is_key(B, Rm) of
                true -> maps:get(B, Rm, nil);
                false -> al_at(Blocks, B)
            end,
            One = xa_air_opt_apply_subst_blks(al_vec([Blk]), 0, 1, Subst, nil),
            xa_air_opt_loop_subst_out(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Body,
                Subst,
                case maps:is_key(B, Body) of
                    true -> Rm;
                    false -> al_put(Rm, B, al_at(One, 0))
                end
            )
    end.

%% Exit SSA repair for versioning region `rg` = (set . ids): loop values used outside it become new parameters of
%% dedicated exit blocks entered only from `rg` (single guard-only exit fast path, or disjoint multi-exit LCSSA).
%% Returns (replacements . taken), or 'no when exits share outside blocks or have outside predecessors.
xa_air_opt_loop_lcssa(Lp, Iv, Fx, Rg, Taken, MultiOk) ->
    Blocks = al_at(Fx, 0),
    H = al_at(Iv, 12),
    Defs = xa_air_opt_loop_defs(al_cdr(Rg), Blocks, #{}),
    Us = maps:keys(xa_air_opt_loop_out_uses(Blocks, 0, al_len(Blocks), al_car(Rg), Defs, #{})),
    En = al_nth(1, al_at(Iv, 7)),
    Ei = maps:get(En, al_at(Fx, 1), nil),
    Eps = maps:get(Ei, al_at(Fx, 3), nil),
    case (Us =:= nil orelse Us =:= []) of
        true -> al_cons(#{}, Taken);
        false -> case ((is_list(Eps) andalso Eps =/= []) andalso
            al_null(al_cdr(Eps)) andalso
            (al_car(Eps) =:= H) andalso
            al_truthy(xa_air_opt_loop_shut_p(al_cdr(Rg), H, al_car(Rg), Blocks, al_at(Fx, 1), Defs)) andalso
            al_truthy(xa_air_opt_loop_all_in_p(Us, H, Lp, Fx))) of
            true -> Ep = xa_air_opt_loop_exit_params(Us, Fx, Taken, nil, #{}),
            Eblk = al_at(Blocks, Ei),
            Rm0 = xa_air_opt_loop_subst_out(Blocks, 0, al_len(Blocks), al_car(Rg), al_nth(1, Ep), #{}),
            E2 = maps:get(Ei, Rm0, nil),
            Hblk = al_at(Blocks, H),
            al_cons(al_put(al_put(Rm0, Ei, xa_air_mk_blk(
    xa_air_blk_id(Eblk),
    En,
    (xa_air_blk_params(Eblk) ++ al_nth(0, Ep)),
    xa_air_blk_insts(E2),
    xa_air_blk_term(E2),
    xa_air_blk_attrs(Eblk)
)), H, xa_air_opt_loop_retarget(Hblk, #{}, En, xa_air_opt_loop_name_vars(Us, nil))), al_nth(2, Ep));
            false -> case al_truthy(MultiOk) of
                true -> xa_air_opt_loop_lcssa_multi(Lp, Fx, Rg, Defs, Taken);
                false -> no
            end
        end
    end.

%% True when block `s` outside `rg-set` is a pure zero-use trap sink (no successors and uses no def of `defs`).
% local
% -spec xa_air_opt_loop_ztrap_p(integer(), any(), any(), any()) -> any().
xa_air_opt_loop_ztrap_p(S, RgSet, Blocks, Defs) ->
    (al_null(xa_air_opt_loop_blk_refs(al_at(Blocks, S))) andalso
        (al_len(xa_air_opt_loop_out_uses(Blocks, S, al_wrap((S + 1)), RgSet, Defs, #{})) =:= 0)).

%% Collect non-ztrap exit targets `(exit-id . pred-id)` from refs `refs` of region block `b`.
% local
% -spec xa_air_opt_loop_exits_refs(any(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_loop_exits_refs(Refs, B, RgSet, Blocks, Blkidx, Defs, Seen, Acc) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> al_cons(Seen, Acc);
        false ->
            S = maps:get(al_nth(1, al_car(Refs)), Blkidx, nil),
            case ((not is_number(S)) orelse
                maps:is_key(S, RgSet) orelse
                maps:is_key(S, Seen) orelse
                al_truthy(xa_air_opt_loop_ztrap_p(S, RgSet, Blocks, Defs))) of
                true -> xa_air_opt_loop_exits_refs(al_cdr(Refs), B, RgSet, Blocks, Blkidx, Defs, Seen, Acc);
                false ->
                    xa_air_opt_loop_exits_refs(
                        al_cdr(Refs),
                        B,
                        RgSet,
                        Blocks,
                        Blkidx,
                        Defs,
                        al_put(Seen, S, true),
                        al_cons(al_cons(S, B), Acc)
                    )
            end
    end.

%% Collect all unique non-ztrap outside exit blocks `(exit-id . pred-id)` leaving region `bids`.
% local
xa_air_opt_loop_exits_blks(Bids, RgSet, Blocks, Blkidx, Defs, Seen, Acc) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Bids),
            R = xa_air_opt_loop_exits_refs(
                xa_air_opt_loop_blk_refs(al_at(Blocks, B)),
                B,
                RgSet,
                Blocks,
                Blkidx,
                Defs,
                Seen,
                Acc
            ),
            xa_air_opt_loop_exits_blks(al_cdr(Bids), RgSet, Blocks, Blkidx, Defs, al_car(R), al_cdr(R))
    end.

%% BFS outside `rg-set` starting from `wl` (skipping ztraps), returning reachable block set or `'fail` if any block is in `used`.
% local
xa_air_opt_loop_exit_reach(Wl, RgSet, Blocks, Blkidx, Defs, Used, Acc) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Acc;
        false ->
            B = al_car(Wl),
            case ((not is_number(B)) orelse
                maps:is_key(B, RgSet) orelse
                maps:is_key(B, Acc) orelse
                al_truthy(xa_air_opt_loop_ztrap_p(B, RgSet, Blocks, Defs))) of
                true -> xa_air_opt_loop_exit_reach(al_cdr(Wl), RgSet, Blocks, Blkidx, Defs, Used, Acc);
                false -> case maps:is_key(B, Used) of
                    true -> fail;
                    false -> Nw = xa_air_opt_loop_ref_ids(xa_air_opt_loop_blk_refs(al_at(Blocks, B)), Blkidx, al_cdr(Wl)),
                    xa_air_opt_loop_exit_reach(Nw, RgSet, Blocks, Blkidx, Defs, Used, al_put(Acc, B, true))
                end
            end
    end.

%% Collect region `defs` used in blocks listed in `bids`.
% local
xa_air_opt_loop_uses_in_bids(Bids, Blocks, RgSet, Defs, Acc) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Acc;
        false ->
            B = al_car(Bids),
            xa_air_opt_loop_uses_in_bids(
                al_cdr(Bids),
                Blocks,
                RgSet,
                Defs,
                xa_air_opt_loop_out_uses(Blocks, B, al_wrap((B + 1)), RgSet, Defs, Acc)
            )
    end.

%% Substitute `subst` into every block in `bids` (starting from current replacement in `rm` or `blocks`).
% local
xa_air_opt_loop_subst_bids(Bids, Blocks, Subst, Rm) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Rm;
        false ->
            B = al_car(Bids),
            Blk = case maps:is_key(B, Rm) of
                true -> maps:get(B, Rm, nil);
                false -> al_at(Blocks, B)
            end,
            One = xa_air_opt_apply_subst_blks(al_vec([Blk]), 0, 1, Subst, nil),
            xa_air_opt_loop_subst_bids(al_cdr(Bids), Blocks, Subst, al_put(Rm, B, al_at(One, 0)))
    end.

%% Verify no block outside `rg-set` and outside `covered` reads any value in `defs`.
% local
% -spec xa_air_opt_loop_uncovered_clean_p(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_loop_uncovered_clean_p(Blocks, B, Nb, RgSet, Covered, Defs) ->
    case (B >= Nb) of
        true -> true;
        false -> case (maps:is_key(B, RgSet) orelse maps:is_key(B, Covered)) of
            true -> xa_air_opt_loop_uncovered_clean_p(Blocks, al_wrap((B + 1)), Nb, RgSet, Covered, Defs);
            false -> case (al_len(xa_air_opt_loop_out_uses(Blocks, B, al_wrap((B + 1)), RgSet, Defs, #{})) > 0) of
                true -> nil;
                false -> xa_air_opt_loop_uncovered_clean_p(Blocks, al_wrap((B + 1)), Nb, RgSet, Covered, Defs)
            end
        end
    end.

%% Repair all dedicated exits in `exits` (`((ei . pi) ...)`), accumulating `(rm . taken)` or returning `'no`.
% local
xa_air_opt_loop_lcssa_multi_step(Exits, Lp, Fx, RgSet, Defs, Covered, Rm, Taken) ->
    case (Exits =:= nil orelse Exits =:= []) of
        true ->
            case al_truthy(xa_air_opt_loop_uncovered_clean_p(al_at(Fx, 0), 0, al_len(al_at(Fx, 0)), RgSet, Covered, Defs)) of
                true -> al_cons(Rm, Taken);
                false -> no
            end;
        false ->
            Blocks = al_at(Fx, 0),
            Ei = al_car(al_car(Exits)),
            Pi = al_cdr(al_car(Exits)),
            Eps = maps:get(Ei, al_at(Fx, 3), nil),
            case (not ((is_list(Eps) andalso Eps =/= []) andalso
                al_null(al_cdr(Eps)) andalso
                (al_car(Eps) =:= Pi) andalso
                maps:is_key(Pi, RgSet))) of
                true -> no;
                false ->
                    Reach = xa_air_opt_loop_exit_reach([Ei], RgSet, Blocks, al_at(Fx, 1), Defs, Covered, #{}),
                    case (Reach =:= fail) of
                        true -> no;
                        false ->
                            Rbids = maps:keys(Reach),
                            Cov2 = xa_air_opt_loop_put_all(Rbids, Covered),
                            Us = maps:keys(xa_air_opt_loop_uses_in_bids(Rbids, Blocks, RgSet, Defs, #{})),
                            case (Us =:= nil orelse Us =:= []) of
                                true -> xa_air_opt_loop_lcssa_multi_step(al_cdr(Exits), Lp, Fx, RgSet, Defs, Cov2, Rm, Taken);
                                false -> case (not al_truthy(xa_air_opt_loop_all_in_p(Us, Pi, Lp, Fx))) of
                                    true -> no;
                                    false -> Ep = xa_air_opt_loop_exit_params(Us, Fx, Taken, nil, #{}),
                                    Rm1 = xa_air_opt_loop_subst_bids(Rbids, Blocks, al_nth(1, Ep), Rm),
                                    E2 = maps:get(Ei, Rm1, nil),
                                    En = xa_air_blk_name(E2),
                                    Pblk = case maps:is_key(Pi, Rm1) of
                                        true -> maps:get(Pi, Rm1, nil);
                                        false -> al_at(Blocks, Pi)
                                    end,
                                    Rm2 = al_put(al_put(Rm1, Ei, xa_air_mk_blk(
    xa_air_blk_id(E2),
    En,
    (xa_air_blk_params(E2) ++ al_nth(0, Ep)),
    xa_air_blk_insts(E2),
    xa_air_blk_term(E2),
    xa_air_blk_attrs(E2)
)), Pi, xa_air_opt_loop_retarget(Pblk, #{}, En, xa_air_opt_loop_name_vars(Us, nil))),
                                    xa_air_opt_loop_lcssa_multi_step(al_cdr(Exits), Lp, Fx, RgSet, Defs, Cov2, Rm2, al_nth(2, Ep))
                                end
                            end
                    end
            end
    end.

%% Add all keys in `ks` to set `m`.
% local
xa_air_opt_loop_put_all(Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false -> xa_air_opt_loop_put_all(al_cdr(Ks), al_put(M, al_car(Ks), true))
    end.

%% Multi-exit LCSSA driver for loops with multiple dedicated single-pred exits (e.g. early-exit search loops).
% local
xa_air_opt_loop_lcssa_multi(Lp, Fx, Rg, Defs, Taken) ->
    Exits = xa_air_opt_loop_exits_blks(al_cdr(Rg), al_car(Rg), al_at(Fx, 0), al_at(Fx, 1), Defs, #{}, nil),
    case (Exits =:= nil orelse Exits =:= []) of
        true -> no;
        false -> xa_air_opt_loop_lcssa_multi_step(Exits, Lp, Fx, al_car(Rg), Defs, #{}, #{}, Taken)
    end.

%% True when every successor of the region blocks `bids` but the guard block `g` lies in the region `set` or is a
%% terminal block reading no region value `defs` (a shared trap, which both copies may then enter).
% -spec xa_air_opt_loop_shut_p(any(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_loop_shut_p(Bids, G, Set, Blocks, Blkidx, Defs) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> true;
        false -> case ((al_car(Bids) =:= G) orelse
            al_truthy(xa_air_opt_loop_shut_refs_p(
                xa_air_opt_loop_blk_refs(al_at(Blocks, al_car(Bids))),
                Set,
                Blocks,
                Blkidx,
                Defs
            ))) of
            true -> xa_air_opt_loop_shut_p(al_cdr(Bids), G, Set, Blocks, Blkidx, Defs);
            false -> nil
        end
    end.

%% Successor test of xa-air-opt-loop-shut-p over the block references `refs`.
xa_air_opt_loop_shut_refs_p(Refs, Set, Blocks, Blkidx, Defs) ->
    S = case (Refs =:= nil orelse Refs =:= []) of
        true -> nil;
        false -> maps:get(al_nth(1, al_car(Refs)), Blkidx, nil)
    end,
    case (Refs =:= nil orelse Refs =:= []) of
        true -> true;
        false -> case (maps:is_key(S, Set) orelse
            (is_number(S) andalso
                al_null(xa_air_opt_loop_blk_refs(al_at(Blocks, S))) andalso
                (al_len(xa_air_opt_loop_out_uses(Blocks, S, al_wrap((S + 1)), Set, Defs, #{})) =:= 0))) of
            true -> xa_air_opt_loop_shut_refs_p(al_cdr(Refs), Set, Blocks, Blkidx, Defs);
            false -> nil
        end
    end.

%% Variable operands of a name list.
xa_air_opt_loop_name_vars(Ns, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_loop_name_vars(al_cdr(Ns), al_cons([var, al_car(Ns)], Acc))
    end.

%% True when every name is defined in a body block of loop `lp` that dominates block `g`.
xa_air_opt_loop_all_in_p(Ns, G, Lp, Fx) ->
    D = case (Ns =:= nil orelse Ns =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_dblk(al_car(Ns), Fx)
    end,
    case (Ns =:= nil orelse Ns =:= []) of
        true -> true;
        false -> case (is_number(D) andalso
            maps:is_key(D, al_at(Lp, 1)) andalso
            al_truthy(xa_air_v_dom_p(D, G, al_at(Fx, 5)))) of
            true -> xa_air_opt_loop_all_in_p(al_cdr(Ns), G, Lp, Fx);
            false -> nil
        end
    end.

%% Turns, in the cloned blocks, the terminator of the clone of each block id in `bids` from `br c A B` into a jump
%% along arm `arm` (1 = true arm, 2 = false arm).
xa_air_opt_loop_force(Cblks, Bids, Blocks, Bmap, Arm) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Cblks;
        false ->
            Cn = maps:get(xa_air_blk_name(al_at(Blocks, al_car(Bids))), Bmap, nil),
            Cb = xa_air_opt_loop_find_named(Cblks, Cn),
            Term = xa_air_blk_term(Cb),
            BrP = ((not (Term =:= nil orelse Term =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "br")),
            xa_air_opt_loop_force(
                case al_truthy(BrP) of
                    true ->
                        xa_air_opt_loop_replace_named(
                            Cblks,
                            Cn,
                            xa_air_opt_loop_with(
                                Cb,
                                xa_air_blk_insts(Cb),
                                xa_air_opt_loop_jump(al_nth(Arm, xa_air_term_args(Term)))
                            ),
                            nil
                        );
                    false -> Cblks
                end,
                al_cdr(Bids),
                Blocks,
                Bmap,
                Arm
            )
    end.

%% Block ids of a check list.
xa_air_opt_loop_ck_bids(Cks, Acc) ->
    case (Cks =:= nil orelse Cks =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_loop_ck_bids(al_cdr(Cks), al_cons(al_nth(0, al_car(Cks)), Acc))
    end.

%% Loop BCE versioning of one canonical loop with at least one bounds check.
xa_air_opt_loop_bce(Fn, Fx, Lp, Iv) ->
    xa_air_opt_loop_bce_n(Fn, Fx, Lp, Iv, 1).

%% Loop BCE/FFI versioning of one canonical loop with at least `mn` bounds or FFI guards: returns (new-fn . header-names)
%% or nil. When every inline setter of the loop qualifies (xa-air-opt-loop-wf-plan), the dispatch also proves their
%% containers writable and the clone drops their sandbox and ownership checks with the bounds and FFI checks.
% -spec xa_air_opt_loop_bce_n(any(), any(), any(), any(), integer()) -> any().
xa_air_opt_loop_bce_n(Fn, Fx, Lp, Iv, Mn) ->
    Cks = xa_air_opt_loop_checks(al_at(Lp, 2), Lp, Iv, Fx, nil),
    Fcks = xa_air_opt_loop_ffi_checks(al_at(Lp, 2), Lp, Iv, Fx, nil),
    case (al_wrap((xa_list_len(Cks) + xa_list_len(Fcks))) < Mn) of
        true -> nil;
        false ->
            Rg = xa_air_opt_loop_region(Lp, Fx),
            MultiOk = case (xa_list_len(Cks) >= 2) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (xa_list_len(Fcks) >= 2) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xa_air_opt_loop_has_clen_p(Cks)
                    end
            end,
            Lc = xa_air_opt_loop_lcssa(Lp, Iv, Fx, Rg, #{}, MultiOk),
            case (Lc =:= no) of
                true -> nil;
                false ->
                    Wf = xa_air_opt_loop_wf_plan(Fx, Lp, Iv, Cks, Fcks),
                    Dk = xa_air_opt_loop_disp(Lp, Fx, al_cdr(Lc)),
                    Cr = xa_air_opt_loop_bce_cond_ex(Cks, Fcks, Wf, Lp, Iv, Fx, Dk, true),
                    case (Cr =:= nil orelse Cr =:= []) of
                        true -> nil;
                        false -> xa_air_opt_loop_bce_apply(Fn, Fx, Lp, Iv, Cks, Fcks, al_car(Lc), Dk, Cr, al_cdr(Rg), Wf)
                    end
            end
    end.

%% Versioned region (set . ids): every block the header dominates when that subtree is small (its values are used
%% nowhere else, so cloning it needs no SSA repair), else the loop body plus the terminal exits entered only from it.
xa_air_opt_loop_region(Lp, Fx) ->
    Dt = xa_air_opt_loop_domtree(al_at(Fx, 4), al_at(Lp, 0), Fx, #{}, nil, 0),
    case (is_list(Dt) andalso Dt =/= []) of
        true -> Dt;
        false -> xa_air_opt_loop_sinks(al_at(Lp, 2), Lp, Fx, al_at(Lp, 1), lists:reverse(al_at(Lp, 2)))
    end.

%% Blocks of `rpo` dominated by `h` as (set . ids), or nil above 40 blocks or 400 instructions.
% -spec xa_air_opt_loop_domtree(any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_loop_domtree(Rpo, H, Fx, Set, Rev, Ni) ->
    case ((xa_list_len(Rev) > 40) orelse (Ni > 400)) of
        true -> nil;
        false -> case (Rpo =:= nil orelse Rpo =:= []) of
            true -> al_cons(Set, lists:reverse(Rev));
            false -> case al_truthy(xa_air_v_dom_p(H, al_car(Rpo), al_at(Fx, 5))) of
                true -> xa_air_opt_loop_domtree(
                    al_cdr(Rpo),
                    H,
                    Fx,
                    al_put(Set, al_car(Rpo), true),
                    al_cons(al_car(Rpo), Rev),
                    al_wrap((Ni + al_len(xa_air_blk_insts(al_at(al_at(Fx, 0), al_car(Rpo))))))
                );
                false -> xa_air_opt_loop_domtree(al_cdr(Rpo), H, Fx, Set, Rev, Ni)
            end
        end
    end.

%% Tail-recursive scan of xa-air-opt-loop-region over the body ids.
xa_air_opt_loop_sinks(Bids, Lp, Fx, Set, Rev) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> al_cons(Set, lists:reverse(Rev));
        false ->
            R = xa_air_opt_loop_sinks_refs(
                xa_air_opt_loop_blk_refs(al_at(al_at(Fx, 0), al_car(Bids))),
                Lp,
                Fx,
                Set,
                Rev
            ),
            xa_air_opt_loop_sinks(al_cdr(Bids), Lp, Fx, al_car(R), al_cdr(R))
    end.

%% Adds the terminal targets among `refs` whose predecessors all lie in the body to the region: returns (set . ids-rev).
%% A sink also reached from outside the body would stay reachable from the clone through that path.
xa_air_opt_loop_sinks_refs(Refs, Lp, Fx, Set, Rev) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> al_cons(Set, Rev);
        false ->
            S = maps:get(al_nth(1, al_car(Refs)), al_at(Fx, 1), nil),
            case (is_number(S) andalso
                (not maps:is_key(S, Set)) andalso
                (xa_list_len(Rev) < 160) andalso
                al_null(xa_air_opt_loop_blk_refs(al_at(al_at(Fx, 0), S))) andalso
                al_truthy(xa_air_opt_loop_all_in_set_p(maps:get(S, al_at(Fx, 3), nil), al_at(Lp, 1)))) of
                true -> xa_air_opt_loop_sinks_refs(al_cdr(Refs), Lp, Fx, al_put(Set, S, true), al_cons(S, Rev));
                false -> xa_air_opt_loop_sinks_refs(al_cdr(Refs), Lp, Fx, Set, Rev)
            end
    end.

%% True when every id of a list is in the set.
xa_air_opt_loop_all_in_set_p(Ids, Set) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Ids), Set) of
            true -> xa_air_opt_loop_all_in_set_p(al_cdr(Ids), Set);
            false -> nil
        end
    end.

%% Rewriting half of xa-air-opt-loop-bce: clones the loop (after the exit repair `rm`), forces the checks, the IV
%% overflow branches and the planned setter sites (`wf`) of the clone, and routes the preheader through the dispatch:
%% its first block sends short trips to the original loop, its second block (marked `lv-wdisp` under a writable plan,
%% for the ACR revocation xa-air-opt-loop-unforce-fn) picks the clone when every term `cr` holds.
%% Inside a BCE fast clone whose tagged fixnum IV `ivp` has proven no-overflow `iv + c` (`lim + c > lim` in dispatch),
%% emit `(= (iv_sar0 i64) (l.sar iv_x 3))` in cloned header `fh` and rewrite every `(l.sar (l.add y (i 8*K)) 3)`
%% (where `y` is `iv_x` or `(l.val.bits ivp)` and `0 < 8*K <= c`) to `(l.add iv_sar0 (i K))`, unlocking `l.loadx`/`l.storex`
%% immediate displacement folding in `xa-air-opt-l-idx-disp-fn`.
% local
% -spec xa_air_opt_loop_iv_sar_collect(any(), any(), any(), integer(), any(), any()) -> any().
xa_air_opt_loop_iv_sar_collect(Blks, Ivp, Ivx, C, BitsM, AddM) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> al_cons(BitsM, AddM);
        false ->
            Insts = xa_air_blk_insts(al_car(Blks)),
            R = xa_air_opt_loop_iv_sar_cinsts(Insts, 0, al_len(Insts), Ivp, Ivx, C, BitsM, AddM),
            xa_air_opt_loop_iv_sar_collect(al_cdr(Blks), Ivp, Ivx, C, al_car(R), al_cdr(R))
    end.

% local
% -spec xa_air_opt_loop_iv_sar_cinsts(list(), integer(), integer(), any(), any(), integer(), any(), any()) -> any().
xa_air_opt_loop_iv_sar_cinsts(Insts, I, N, Ivp, Ivx, C, BitsM, AddM) ->
    case (I >= N) of
        true -> al_cons(BitsM, AddM);
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            D0 = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                (Op =:= "l.val.bits") andalso
                (is_list(As) andalso As =/= []) andalso
                al_null(al_cdr(As)) andalso
                (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                (xa_air_v_op_arg1(al_car(As)) =:= Ivp)) of
                true -> xa_air_opt_loop_iv_sar_cinsts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    Ivp,
                    Ivx,
                    C,
                    al_put(BitsM, D0, true),
                    AddM
                );
                false -> case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                    (Op =:= "l.add") andalso
                    (is_list(As) andalso As =/= []) andalso
                    al_pairp(al_cdr(As)) andalso
                    al_null(al_cdr(al_cdr(As))) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                    al_truthy(begin
                        Vn = xa_air_v_op_arg1(al_nth(0, As)),
                        M = xa_air_v_op_arg1(al_nth(1, As)),
                        case ((Vn =:= Ivx) orelse maps:is_key(Vn, BitsM)) of
                            true ->
                                case is_number(M) of
                                    true ->
                                        case (not is_float(M)) of
                                            true ->
                                                case al_truthy(xa_air_l_fixnum_fits(M)) of
                                                    true ->
                                                        ((M > 0) andalso (M =< C) andalso ((M band 7) =:= 0));
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end
                    end)) of
                    true -> xa_air_opt_loop_iv_sar_cinsts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Ivp,
                        Ivx,
                        C,
                        BitsM,
                        al_put(AddM, D0, (xa_air_v_op_arg1(al_nth(1, As)) bsr 3))
                    );
                    false -> xa_air_opt_loop_iv_sar_cinsts(Insts, al_wrap((I + 1)), N, Ivp, Ivx, C, BitsM, AddM)
                end
            end
    end.

% local
% -spec xa_air_opt_loop_iv_sar_rw_insts(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_loop_iv_sar_rw_insts(Insts, I, N, Ivx, Sar0, BitsM, AddM, Acc, Chg) ->
    case (I >= N) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Insts
end, Chg);
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            Ok = ((Op =:= "l.sar") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "i64") andalso
                (is_list(As) andalso As =/= []) andalso
                al_pairp(al_cdr(As)) andalso
                al_null(al_cdr(al_cdr(As))) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)),
            Sn = case al_truthy(Ok) of
                true -> xa_air_v_op_arg1(al_nth(0, As));
                false -> nil
            end,
            K = case (not al_truthy(Ok)) of
                true -> nil;
                false -> case maps:is_key(Sn, AddM) of
                    true -> maps:get(Sn, AddM, nil);
                    false -> case ((Sn =:= Ivx) orelse maps:is_key(Sn, BitsM)) of
                        true -> 0;
                        false -> nil
                    end
                end
            end,
            Nins = case (K =:= nil orelse K =:= []) of
                true -> Ins;
                false ->
                    xa_air_mk_inst(
                        Ds,
                        "l.add",
                        [[var, Sar0], ['imm-i', K]],
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    )
            end,
            Chg1 = case Chg of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not (K =:= nil orelse K =:= []))
            end,
            xa_air_opt_loop_iv_sar_rw_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Ivx,
                Sar0,
                BitsM,
                AddM,
                case al_truthy(Chg) of
                    true -> al_cons(Nins, Acc);
                    false -> case (not (K =:= nil orelse K =:= [])) of
                        true -> al_cons(Nins, xa_air_opt_gvn_prefix(Insts, 0, I, nil));
                        false -> nil
                    end
                end,
                Chg1
            )
    end.

%% Rewrite `(l.sar ... 3)` only in cloned blocks strictly dominated by the loop guard's continuing arm (`ok-blks`),
%% never in `fh`, pre-guard spine blocks, or loop-termination exit blocks where `iv >= lim` can wrap `iv + 8*K`.
% local
xa_air_opt_loop_iv_sar_rw_blks(Blks, Fh, OkBlks, Ivx, Sar0, BitsM, AddM, Acc, Chg) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> al_cons(lists:reverse(Acc), Chg);
        false ->
            Blk = al_car(Blks),
            Bn = xa_air_blk_name(Blk),
            Insts = xa_air_blk_insts(Blk),
            case ((Bn =:= Fh) orelse (not maps:is_key(Bn, OkBlks))) of
                true ->
                    xa_air_opt_loop_iv_sar_rw_blks(
                        al_cdr(Blks),
                        Fh,
                        OkBlks,
                        Ivx,
                        Sar0,
                        BitsM,
                        AddM,
                        al_cons(Blk, Acc),
                        Chg
                    );
                false ->
                    R = xa_air_opt_loop_iv_sar_rw_insts(Insts, 0, al_len(Insts), Ivx, Sar0, BitsM, AddM, nil, nil),
                    Nblk = case al_truthy(al_cdr(R)) of
                        true ->
                            xa_air_mk_blk(
                                xa_air_blk_id(Blk),
                                Bn,
                                xa_air_blk_params(Blk),
                                al_car(R),
                                xa_air_blk_term(Blk),
                                xa_air_blk_attrs(Blk)
                            );
                        false -> Blk
                    end,
                    xa_air_opt_loop_iv_sar_rw_blks(
                        al_cdr(Blks),
                        Fh,
                        OkBlks,
                        Ivx,
                        Sar0,
                        BitsM,
                        AddM,
                        al_cons(Nblk, Acc),
                        case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(R) end
                    )
            end
    end.

%% Cloned block names whose original block in `rids` is dominated by the loop guard's continuing arm `ti`.
% local
xa_air_opt_loop_iv_sar_ok_blks(Rids, Ti, Blocks, Idom, Bmap, Acc) ->
    case (Rids =:= nil orelse Rids =:= []) of
        true -> Acc;
        false ->
            B = al_car(Rids),
            Cn = case al_truthy(xa_air_v_dom_p(Ti, B, Idom)) of
                true -> maps:get(xa_air_blk_name(al_at(Blocks, B)), Bmap, nil);
                false -> nil
            end,
            xa_air_opt_loop_iv_sar_ok_blks(
                al_cdr(Rids),
                Ti,
                Blocks,
                Idom,
                Bmap,
                case (Cn =:= nil orelse Cn =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, Cn, true)
                end
            )
    end.

% local
xa_air_opt_loop_iv_sar_ins_hdr(Blks, Fh, Ivx, Sar0, Acc) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_car(Blks),
            case (not (xa_air_blk_name(Blk) =:= Fh)) of
                true -> xa_air_opt_loop_iv_sar_ins_hdr(al_cdr(Blks), Fh, Ivx, Sar0, al_cons(Blk, Acc));
                false ->
                    Insts = xa_air_blk_insts(Blk),
                    Sins = xa_air_mk_inst([[Sar0, "i64"]], "l.sar", [[var, Ivx], ['imm-i', 3]], nil, nil, nil),
                    Ninsts = xa_air_list_to_vec(lists:reverse(al_cons(Sins, xa_air_opt_gvn_prefix(Insts, 0, al_len(Insts), nil)))),
                    Nblk = xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        Fh,
                        xa_air_blk_params(Blk),
                        Ninsts,
                        xa_air_blk_term(Blk),
                        xa_air_blk_attrs(Blk)
                    ),
                    xa_air_opt_loop_iv_sar_ins_hdr(al_cdr(Blks), Fh, Ivx, Sar0, al_cons(Nblk, Acc))
            end
    end.

%% Locate block named `nm` in list `blks`, else nil.
% local
xa_air_opt_loop_find_blk(Blks, Nm) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> nil;
        false -> case (xa_air_blk_name(al_car(Blks)) =:= Nm) of
            true -> al_car(Blks);
            false -> xa_air_opt_loop_find_blk(al_cdr(Blks), Nm)
        end
    end.

%% Locate the first `(= (dst i64) (l.val.bits ivp))` destination name in `insts[i..n)`, else nil.
% -spec xa_air_opt_loop_find_ivx(list(), integer(), integer(), any()) -> any().
xa_air_opt_loop_find_ivx(Insts, I, N, Ivp) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            case ((al_str(xa_air_inst_op(Ins)) =:= "l.val.bits") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (is_list(As) andalso As =/= []) andalso
                al_null(al_cdr(As)) andalso
                (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                (xa_air_v_op_arg1(al_car(As)) =:= Ivp)) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> xa_air_opt_loop_find_ivx(Insts, al_wrap((I + 1)), N, Ivp)
            end
    end.

% local
xa_air_opt_loop_fold_iv_sar(Cblks, Fh, Iv, Fn, Fx, Rids, Bmap, Taken) ->
    Pval = al_at(Iv, 2),
    C = al_at(Iv, 5),
    Pidx = al_at(Iv, 0),
    Ti = maps:get(al_nth(1, al_at(Iv, 6)), al_at(Fx, 1), nil),
    Fblk = case (al_truthy(Pval) andalso (C > 8) andalso is_number(Ti)) of
        true -> xa_air_opt_loop_find_blk(Cblks, Fh);
        false -> nil
    end,
    Fps = case (Fblk =:= nil orelse Fblk =:= []) of
        true -> nil;
        false -> xa_air_blk_params(Fblk)
    end,
    Ivp = case ((is_list(Fps) andalso Fps =/= []) andalso (Pidx >= 0) andalso (Pidx < xa_list_len(Fps))) of
        true -> xa_air_v_dst_name(al_nth(Pidx, Fps));
        false -> nil
    end,
    Ivx = case (Ivp =:= nil orelse Ivp =:= []) of
        true -> nil;
        false ->
            Fi = xa_air_blk_insts(Fblk),
            xa_air_opt_loop_find_ivx(Fi, 0, al_len(Fi), Ivp)
    end,
    case ((Ivp =:= nil orelse Ivp =:= []) orelse (Ivx =:= nil orelse Ivx =:= [])) of
        true -> Cblks;
        false ->
            OkBlks = xa_air_opt_loop_iv_sar_ok_blks(Rids, Ti, al_at(Fx, 0), al_at(Fx, 5), Bmap, #{}),
            Col = case (al_len(OkBlks) =:= 0) of
                true -> nil;
                false -> xa_air_opt_loop_iv_sar_collect(Cblks, Ivp, Ivx, C, al_put(#{}, Ivx, true), #{})
            end,
            BitsM = case (Col =:= nil orelse Col =:= []) of
                true -> nil;
                false -> al_car(Col)
            end,
            AddM = case (Col =:= nil orelse Col =:= []) of
                true -> nil;
                false -> al_cdr(Col)
            end,
            case ((AddM =:= nil orelse AddM =:= []) orelse (al_len(AddM) =:= 0)) of
                true -> Cblks;
                false ->
                    Sar0 = xa_air_opt_loop_fresh_blk("lv_s", "", 0, xa_air_fn_valtbl(Fn), Taken),
                    Rw = xa_air_opt_loop_iv_sar_rw_blks(Cblks, Fh, OkBlks, Ivx, Sar0, BitsM, AddM, nil, nil),
                    case al_truthy(al_cdr(Rw)) of
                        true -> xa_air_opt_loop_iv_sar_ins_hdr(al_car(Rw), Fh, Ivx, Sar0, nil);
                        false -> Cblks
                    end
            end
    end.

%% Stamp `"lv-bce-fh"` on BCE fast-clone header `fh` (whose dispatch proved `lim + c > lim` and `B0 < lim`).
% local
xa_air_opt_loop_tag_bce_fh(Blks, Fh, Acc) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Blks),
            B1 = case (xa_air_blk_name(B) =:= Fh) of
                true ->
                    xa_air_mk_blk(
                        xa_air_blk_id(B),
                        xa_air_blk_name(B),
                        xa_air_blk_params(B),
                        xa_air_blk_insts(B),
                        xa_air_blk_term(B),
                        al_cons("lv-bce-fh", xa_air_blk_attrs(B))
                    );
                false -> B
            end,
            xa_air_opt_loop_tag_bce_fh(al_cdr(Blks), Fh, al_cons(B1, Acc))
    end.

%% Emit dispatch blocks + fast clone for one BCE'd loop.
xa_air_opt_loop_bce_apply(Fn, Fx, Lp, Iv, Cks, Fcks, Rm, Dk, Cr, Rids, Wf) ->
    Blocks = al_at(Fx, 0),
    Ms = al_at(Cr, 3),
    Cl = xa_air_opt_loop_clone(xa_air_opt_loop_cur_blks(Rids, Rm, Blocks, nil), Fx, "_lf", al_at(Ms, 1)),
    Bmap = al_at(Cl, 1),
    Cb1 = xa_air_opt_loop_ffi_force(
        Fcks,
        xa_air_opt_loop_force(al_at(Cl, 0), xa_air_opt_loop_ck_bids(Cks, nil), Blocks, Bmap, 1),
        Blocks,
        Bmap
    ),
    Cb2 = xa_air_opt_loop_force(Cb1, al_at(Iv, 9), Blocks, Bmap, 2),
    Hn = al_at(Lp, 5),
    Fh = maps:get(Hn, Bmap, nil),
    Cb3a = case (Wf =:= nil orelse Wf =:= []) of
        true -> Cb2;
        false ->
            xa_air_opt_loop_mark_fh(
                xa_air_opt_loop_wf_force(al_nth(0, Wf), Cb2, Blocks, Bmap, al_nth(3, Wf)),
                Fh
            )
    end,
    Cb3b = xa_air_opt_loop_eq_to_u(Cb3a, Lp, Iv, Dk, Fx, Blocks, Bmap, al_at(Cl, 2)),
    Cb3c = xa_air_opt_loop_fold_iv_sar(Cb3b, Fh, Iv, Fn, Fx, Rids, Bmap, al_at(Cl, 3)),
    Cb3d = xa_air_opt_loop_fold_cks_sar(
        Cb3c,
        Fh,
        maps:get(al_nth(1, al_at(Iv, 6)), Bmap, nil),
        Cks,
        al_at(Cl, 2),
        Fx
    ),
    Cb3 = xa_air_opt_loop_tag_bce_fh(Cb3d, Fh, nil),
    Dps = xa_air_opt_loop_param_vars(al_at(Dk, 1), nil),
    Sp = xa_air_opt_loop_split(lists:reverse(al_at(Ms, 0)), al_at(Cr, 2), nil),
    Tn = xa_air_opt_loop_fresh_blk(al_at(Dk, 0), "_t", 0, al_at(Fx, 1), al_at(Cl, 3)),
    D0 = xa_air_mk_blk(
        -1,
        al_at(Dk, 0),
        al_at(Dk, 1),
        xa_air_list_to_vec(al_car(Sp)),
        xa_air_mk_term("br", [al_at(Cr, 1), ['blk-ref', Hn, Dps], ['blk-ref', Tn, nil]], nil, nil),
        nil
    ),
    D1 = xa_air_mk_blk(
        -1,
        Tn,
        nil,
        xa_air_list_to_vec(al_cdr(Sp)),
        xa_air_mk_term("br", [al_at(Cr, 0), ['blk-ref', Fh, Dps], ['blk-ref', Hn, Dps]], nil, nil),
        case (Wf =:= nil orelse Wf =:= []) of
            true -> nil;
            false -> ["lv-wdisp"]
        end
    ),
    [xa_air_opt_loop_assemble(Fn, Fx, Lp, Rm, [D0 | al_cons(D1, Cb3)], al_at(Dk, 0)) | [Hn, Fh]].

%% True when `rtn` names a packed setter routine (`rt_fbip_*_vec_set`, `rt_b_*_vec_set` of the five packed kinds): it
%% stores in place and returns its vector, returns a copy of the same length, or raises.
xa_air_opt_loop_set_rt_p(Rtn) ->
    (is_list(Rtn) andalso
        ((Rtn =:= "rt_fbip_i64_vec_set") orelse
            (Rtn =:= "rt_fbip_f64_vec_set") orelse
            (Rtn =:= "rt_fbip_i32_vec_set") orelse
            (Rtn =:= "rt_fbip_f32_vec_set") orelse
            (Rtn =:= "rt_fbip_u8_vec_set") orelse
            (Rtn =:= "rt_fbip_u8_vec_set_u16") orelse
            (Rtn =:= "rt_fbip_u8_vec_set_u32") orelse
            (Rtn =:= "rt_fbip_u8_vec_set_u56") orelse
            (Rtn =:= "rt_b_i64_vec_set") orelse
            (Rtn =:= "rt_b_f64_vec_set") orelse
            (Rtn =:= "rt_b_i32_vec_set") orelse
            (Rtn =:= "rt_b_f32_vec_set") orelse
            (Rtn =:= "rt_b_u8_vec_set") orelse
            (Rtn =:= "rt_b_u8_vec_set_u16") orelse
            (Rtn =:= "rt_b_u8_vec_set_u32") orelse
            (Rtn =:= "rt_b_u8_vec_set_u56"))).

%% Arguments at parameter index `j` of the edges from the blocks `preds` into the block named `bname`, consed onto
%% `acc`, or 'no when an index is out of range or a predecessor has no single edge there.
% -spec xa_air_opt_loop_in_args(integer(), any(), any(), any(), any()) -> any().
xa_air_opt_loop_in_args(J, Preds, Blocks, Bname, Acc) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> Acc;
        false ->
            Al = xa_air_opt_loop_edge_args(al_at(Blocks, al_car(Preds)), Bname),
            case ((J < 0) orelse (Al =:= no) orelse (J >= xa_list_len(Al))) of
                true -> no;
                false -> xa_air_opt_loop_in_args(J, al_cdr(Preds), Blocks, Bname, al_cons(al_nth(J, Al), Acc))
            end
    end.

%% Operands whose length the value `vn` of loop `lp` has (see xa-air-opt-loop-leneq-p), or 'no.
xa_air_opt_loop_leneq_srcs(Vn, Lp, Fx) ->
    Site = xa_air_opt_licm_site(Vn, al_at(Fx, 2), al_at(Fx, 0)),
    B = case (is_list(Site) andalso Site =/= []) of
        true -> al_nth(0, Site);
        false -> nil
    end,
    Ins = case (is_list(Site) andalso Site =/= []) of
        true -> al_nth(1, Site);
        false -> nil
    end,
    Op = case (Ins =:= nil orelse Ins =:= []) of
        true -> "";
        false -> xa_air_opt_licm_opstr(xa_air_inst_op(Ins))
    end,
    Args = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ins)
    end,
    case ((B =:= nil orelse B =:= []) orelse (not maps:is_key(B, al_at(Lp, 1)))) of
        true -> no;
        false -> case (Ins =:= nil orelse Ins =:= []) of
            true -> case (B =:= al_at(Lp, 0)) of
                true -> no;
                false ->
                    Blk = al_at(al_at(Fx, 0), B),
                    xa_air_opt_loop_in_args(
                        xa_air_opt_loop_param_idx(xa_air_blk_params(Blk), Vn, 0),
                        maps:get(B, al_at(Fx, 3), nil),
                        al_at(Fx, 0),
                        xa_air_blk_name(Blk),
                        nil
                    )
            end;
            false -> case (((Op =:= "h.refine") orelse (Op =:= "l.copy")) andalso (is_list(Args) andalso Args =/= [])) of
                true -> [al_car(Args)];
                false -> case ((Op =:= "call.rt") andalso
                    (xa_list_len(Args) >= 2) andalso
                    al_truthy(xa_air_opt_loop_set_rt_p(xa_air_v_callee_name(Args)))) of
                    true -> [al_nth(1, Args)];
                    false -> no
                end
            end
        end
    end.

%% True when every operand of the worklist `ws` has the length of header parameter `pn` on every path of one
%% iteration: `pn` itself, or a value all of whose sources (xa-air-opt-loop-leneq-srcs) do. `seen` skips values already
%% expanded; at most 48 values are examined.
% -spec xa_air_opt_loop_leneq_p(any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_loop_leneq_p(Ws, Pn, Lp, Fx, Seen, N) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> true;
        false -> case ((N > 48) orelse (not al_truthy(xa_air_opt_licm_var_p(al_car(Ws))))) of
            true -> nil;
            false -> case ((al_nth(1, al_car(Ws)) =:= Pn) orelse maps:is_key(al_nth(1, al_car(Ws)), Seen)) of
                true -> xa_air_opt_loop_leneq_p(al_cdr(Ws), Pn, Lp, Fx, Seen, N);
                false -> Nx = xa_air_opt_loop_leneq_srcs(al_nth(1, al_car(Ws)), Lp, Fx),
                case (Nx =:= no) of
                    true -> nil;
                    false ->
                        xa_air_opt_loop_leneq_p(
                            (Nx ++ al_cdr(Ws)),
                            Pn,
                            Lp,
                            Fx,
                            al_put(Seen, al_nth(1, al_car(Ws)), true),
                            al_wrap((N + 1))
                        )
                end
            end
        end
    end.

%% True when header parameter `pn` of loop `lp` holds a packed vector of one length on every iteration: it carries a
%% packed kind fact and its latch argument is length-equal to it (xa-air-opt-loop-leneq-p).
xa_air_opt_loop_lenstable_p(Pn, Lp, Fx) ->
    K = xa_air_opt_loop_param_idx(xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))), Pn, 0),
    case (K >= 0) of
        true ->
            case al_truthy(xa_air_opt_licm_pvec_kind_p(xa_air_opt_licm_facts_of(Pn, al_at(Fx, 2)))) of
                true ->
                    xa_air_opt_loop_leneq_p([al_nth(K, al_at(Lp, 6))], Pn, Lp, Fx, #{}, 0);
                false -> nil
            end;
        false -> nil
    end.

%% Length-stable header parameter P of loop `lp` (xa-air-opt-loop-lenstable-p), covered by the parameter map `am`,
%% whose length the vector V of the load `(l.load (type i64) V (i 3))` (`op`, `args`) has on every path, else nil:
%% the word then materializes from P's entry. V is P or length-equal to it (xa-air-opt-loop-leneq-p), as a setter
%% chain's later updates are; every such value is a vector of P's packed kind (a setter returns its vector or a copy
%% of it, or raises), so offset 3 is its length word even when V itself carries no kind fact.
xa_air_opt_loop_stable_len_hp(Op, Args, Lp, Fx, Am) ->
    case ((Op =:= "l.load") andalso
        (xa_list_len(Args) =:= 3) andalso
        al_pairp(al_nth(0, Args)) andalso
        (al_car(al_nth(0, Args)) =:= 'imm-type') andalso
        (al_str(al_nth(1, al_nth(0, Args))) =:= "i64") andalso
        al_truthy(xa_air_opt_licm_var_p(al_nth(1, Args))) andalso
        (xa_air_opt_loop_imm(al_nth(2, Args)) =:= 3)) of
        true ->
            xa_air_opt_loop_len_hp(
                xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))),
                al_nth(1, Args),
                Lp,
                Fx,
                Am
            );
        false -> nil
    end.

%% First header parameter of `ps` that `am` covers, that is length-stable, and that operand `v` is length-equal to.
xa_air_opt_loop_len_hp(Ps, V, Lp, Fx, Am) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Pn = al_nth(0, al_car(Ps)),
            case maps:is_key(Pn, Am) of
                true ->
                    case al_truthy(xa_air_opt_loop_lenstable_p(Pn, Lp, Fx)) of
                        true ->
                            xa_air_opt_loop_leneq_p([V], Pn, Lp, Fx, #{}, 0);
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> al_nth(0, al_car(Ps));
            false -> xa_air_opt_loop_len_hp(al_cdr(Ps), V, Lp, Fx, Am)
        end
    end.

%% Forcing map `m` with arm `arm` (1 true, 2 false) set for every block id of `ids`.
xa_air_opt_loop_fmap_arm(Ids, Arm, M) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> M;
        false -> xa_air_opt_loop_fmap_arm(al_cdr(Ids), Arm, al_put(M, al_car(Ids), Arm))
    end.

%% Forcing map `m` with the check block H and the probe block W of every site forced to their pass arm (1).
xa_air_opt_loop_fmap_sites(Sites, M) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> M;
        false ->
            xa_air_opt_loop_fmap_sites(
                al_cdr(Sites),
                al_put(al_put(M, al_nth(0, al_car(Sites)), 1), al_nth(1, al_car(Sites)), 1)
            )
    end.

%% Block ids of the block references `refs` pushed onto the worklist `wl`.
xa_air_opt_loop_ref_ids(Refs, Blkidx, Wl) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> Wl;
        false ->
            xa_air_opt_loop_ref_ids(
                al_cdr(Refs),
                Blkidx,
                al_cons(maps:get(al_nth(1, al_car(Refs)), Blkidx, nil), Wl)
            )
    end.

%% Blocks of the body set `body` reachable from the worklist `wl` when each block of the forcing map `fm` follows only
%% the forced arm of its `br`: a set.
xa_air_opt_loop_reach(Wl, Fm, Blocks, Blkidx, Body, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Seen;
        false -> case ((not is_number(al_car(Wl))) orelse
            maps:is_key(al_car(Wl), Seen) orelse
            (not maps:is_key(al_car(Wl), Body))) of
            true -> xa_air_opt_loop_reach(al_cdr(Wl), Fm, Blocks, Blkidx, Body, Seen);
            false -> B = al_car(Wl),
            Term = xa_air_blk_term(al_at(Blocks, B)),
            Arm = maps:get(B, Fm, nil),
            Refs = case (is_number(Arm) andalso
                (not (Term =:= nil orelse Term =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "br") andalso
                (xa_list_len(xa_air_term_args(Term)) =:= 3)) of
                true -> [al_nth(Arm, xa_air_term_args(Term))];
                false -> xa_air_opt_loop_blk_refs(al_at(Blocks, B))
            end,
            xa_air_opt_loop_reach(
                xa_air_opt_loop_ref_ids(Refs, Blkidx, al_cdr(Wl)),
                Fm,
                Blocks,
                Blkidx,
                Body,
                al_put(Seen, B, true)
            )
        end
    end.

%% True when every instruction of insts[i..n) keeps a pwf proof (xa-air-pwf-safe-inst-p).
% -spec xa_air_opt_loop_safe_insts_p(any(), integer(), integer()) -> any().
xa_air_opt_loop_safe_insts_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(xa_air_pwf_safe_inst_p(al_at(Insts, I))) of
            true -> xa_air_opt_loop_safe_insts_p(Insts, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% True when every instruction of the blocks `ids` keeps a pwf proof.
xa_air_opt_loop_safe_blks_p(Ids, Blocks) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> true;
        false -> case al_truthy(begin
            Insts = xa_air_blk_insts(al_at(Blocks, al_car(Ids))),
            xa_air_opt_loop_safe_insts_p(Insts, 0, al_len(Insts))
        end) of
            true -> xa_air_opt_loop_safe_blks_p(al_cdr(Ids), Blocks);
            false -> nil
        end
    end.

%% The ids of `ids` in the set `rs`.
xa_air_opt_loop_in_set(Ids, Rs, Acc) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> lists:reverse(Acc);
        false -> case maps:is_key(al_car(Ids), Rs) of
            true -> xa_air_opt_loop_in_set(al_cdr(Ids), Rs, al_cons(al_car(Ids), Acc));
            false -> xa_air_opt_loop_in_set(al_cdr(Ids), Rs, Acc)
        end
    end.

%% Header parameter that the value `v` is on every path reachable under the forcing (the set `rs`), or nil: `v` itself
%% when it is a length-stable header parameter, else, for a parameter of a non-header body block, the one such
%% parameter that every reachable in-edge passes (at most 8 joins deep).
% -spec xa_air_opt_loop_ident(any(), any(), any(), any(), integer()) -> any().
xa_air_opt_loop_ident(V, Lp, Fx, Rs, N) ->
    Site = xa_air_opt_licm_site(V, al_at(Fx, 2), al_at(Fx, 0)),
    B = case (is_list(Site) andalso Site =/= []) of
        true -> al_nth(0, Site);
        false -> nil
    end,
    case ((B =:= nil orelse B =:= []) orelse (not al_null(al_nth(1, Site))) orelse (N > 8)) of
        true -> nil;
        false -> case (B =:= al_at(Lp, 0)) of
            true -> case al_truthy(xa_air_opt_loop_lenstable_p(V, Lp, Fx)) of
                true -> V;
                false -> nil
            end;
            false -> case (not maps:is_key(B, al_at(Lp, 1))) of
                true -> nil;
                false -> Blk = al_at(al_at(Fx, 0), B),
                As = xa_air_opt_loop_in_args(
                    xa_air_opt_loop_param_idx(xa_air_blk_params(Blk), V, 0),
                    xa_air_opt_loop_in_set(maps:get(B, al_at(Fx, 3), nil), Rs, nil),
                    al_at(Fx, 0),
                    xa_air_blk_name(Blk),
                    nil
                ),
                case ((As =:= no) orelse (As =:= nil orelse As =:= [])) of
                    true -> nil;
                    false -> xa_air_opt_loop_ident_all(As, Lp, Fx, Rs, al_wrap((N + 1)), nil)
                end
            end
        end
    end.

%% Common header parameter (xa-air-opt-loop-ident) of the operands `as` (seeded by `hp`), or nil.
% -spec xa_air_opt_loop_ident_all(any(), any(), any(), any(), integer(), any()) -> any().
xa_air_opt_loop_ident_all(As, Lp, Fx, Rs, N, Hp) ->
    case (As =:= nil orelse As =:= []) of
        true -> Hp;
        false ->
            H1 = case al_truthy(xa_air_opt_licm_var_p(al_car(As))) of
                true -> xa_air_opt_loop_ident(al_nth(1, al_car(As)), Lp, Fx, Rs, N);
                false -> nil
            end,
            case ((H1 =:= nil orelse H1 =:= []) orelse
                ((not (Hp =:= nil orelse Hp =:= [])) andalso (not (H1 =:= Hp)))) of
                true -> nil;
                false -> xa_air_opt_loop_ident_all(al_cdr(As), Lp, Fx, Rs, N, H1)
            end
    end.

%% True when the string `s` is an element of the list `xs`.
xa_air_opt_loop_str_mem_p(S, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (S =:= al_car(Xs)) of
            true -> true;
            false -> xa_air_opt_loop_str_mem_p(S, al_cdr(Xs))
        end
    end.

%% Distinct container header parameters of `sites` (xa-air-opt-loop-ident under the reachable set `rs`) consed onto
%% `acc`, or 'no when some container is not one or its latch argument is not that very parameter.
xa_air_opt_loop_wf_hps(Sites, Lp, Fx, Rs, Acc) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> Acc;
        false ->
            Hp = xa_air_opt_loop_ident(al_nth(4, al_car(Sites)), Lp, Fx, Rs, 0),
            K = case (Hp =:= nil orelse Hp =:= []) of
                true -> -1;
                false -> xa_air_opt_loop_param_idx(xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))), Hp, 0)
            end,
            La = case (K < 0) of
                true -> nil;
                false -> al_nth(K, al_at(Lp, 6))
            end,
            case ((Hp =:= nil orelse Hp =:= []) orelse
                (not al_truthy(xa_air_opt_licm_var_p(La))) orelse
                (not (case (al_nth(1, La) =:= Hp) of
                    true -> Hp;
                    false -> xa_air_opt_loop_ident(al_nth(1, La), Lp, Fx, Rs, 0)
                end =:= Hp))) of
                true -> no;
                false -> case al_truthy(xa_air_opt_loop_str_mem_p(Hp, Acc)) of
                    true -> xa_air_opt_loop_wf_hps(al_cdr(Sites), Lp, Fx, Rs, Acc);
                    false -> xa_air_opt_loop_wf_hps(al_cdr(Sites), Lp, Fx, Rs, al_cons(Hp, Acc))
                end
            end
    end.

%% Setter sites (pwf records `(h w p f v kind guards)`) of the body blocks `bids` consed onto `acc`, or 'no when one has
%% subtag guards (an unproven container kind) or a block outside the body set `body`.
xa_air_opt_loop_wf_sites(Bids, Blocks, Preds, Defs, Uses, Blkidx, Body, Acc) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Acc;
        false ->
            S = xa_air_pwf_site(Blocks, al_car(Bids), Preds, Defs, Uses, Blkidx),
            case (S =:= nil orelse S =:= []) of
                true -> xa_air_opt_loop_wf_sites(al_cdr(Bids), Blocks, Preds, Defs, Uses, Blkidx, Body, Acc);
                false -> case ((not al_null(al_nth(6, S))) orelse
                    (not maps:is_key(al_nth(0, S), Body)) orelse
                    (not maps:is_key(al_nth(2, S), Body)) orelse
                    (not maps:is_key(al_nth(3, S), Body))) of
                    true -> no;
                    false -> xa_air_opt_loop_wf_sites(al_cdr(Bids), Blocks, Preds, Defs, Uses, Blkidx, Body, al_cons(S, Acc))
                end
            end
    end.

%% Map from each site's check block H to the length of its trailing single-use sandbox test (xa-air-pwf-sb-tail),
%% which the forced clone drops.
xa_air_opt_loop_hdrop(Sites, Blocks, Uses, M) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> M;
        false ->
            H = al_nth(0, al_car(Sites)),
            Hb = al_at(Blocks, H),
            xa_air_opt_loop_hdrop(
                al_cdr(Sites),
                Blocks,
                Uses,
                al_put(M, H, xa_air_pwf_sb_tail(
                    xa_air_blk_insts(Hb),
                    xa_air_pwf_var(al_car(xa_air_term_args(xa_air_blk_term(Hb)))),
                    Uses
                ))
            )
    end.

%% Writable-versioning plan (sites hps fmap hdrop) of a loop with bounds checks `cks`, or nil (see the section
%% header): the body's setter sites, their distinct container parameters, the forcing map and the check-block test
%% lengths (xa-air-opt-loop-hdrop).
xa_air_opt_loop_wf_plan(Fx, Lp, Iv, Cks, Fcks) ->
    Blocks = al_at(Fx, 0),
    Nb = al_len(Blocks),
    Blkidx = al_at(Fx, 1),
    Any = xa_air_pwf_any_probe_p(Blocks, 0, Nb),
    Preds = case al_truthy(Any) of
        true -> al_car(xa_air_pwf_cfg(Blocks, 0, Nb, Blkidx, #{}, #{}));
        false -> nil
    end,
    Uses = case al_truthy(Any) of
        true -> xa_air_pwf_uses(Blocks, 0, Nb, #{});
        false -> nil
    end,
    Sites = case al_truthy(Any) of
        true ->
            xa_air_opt_loop_wf_sites(
                al_at(Lp, 2),
                Blocks,
                Preds,
                xa_air_pwf_defs(Blocks, 0, Nb, nil, 0, #{}),
                Uses,
                Blkidx,
                al_at(Lp, 1),
                nil
            );
        false -> nil
    end,
    case ((Sites =:= nil orelse Sites =:= []) orelse (Sites =:= no)) of
        true -> nil;
        false ->
            Fm = xa_air_opt_loop_fmap_sites(
                Sites,
                xa_air_opt_loop_ffi_fmap(
                    Fcks,
                    xa_air_opt_loop_fmap_arm(
                        xa_air_opt_loop_ck_bids(Cks, nil),
                        1,
                        xa_air_opt_loop_fmap_arm(al_at(Iv, 9), 2, #{})
                    )
                )
            ),
            Rs = xa_air_opt_loop_reach([al_at(Lp, 0)], Fm, Blocks, Blkidx, al_at(Lp, 1), #{}),
            Hps = case al_truthy(xa_air_opt_loop_safe_blks_p(maps:keys(Rs), Blocks)) of
                true -> xa_air_opt_loop_wf_hps(Sites, Lp, Fx, Rs, nil);
                false -> no
            end,
            case ((Hps =:= no) orelse (Hps =:= nil orelse Hps =:= [])) of
                true -> nil;
                false -> [Sites, Hps, Fm, xa_air_opt_loop_hdrop(Sites, Blocks, Uses, #{})]
            end
    end.

%% Appends to the dispatch terms `terms` the writable plan's container terms: `sandbox != 2`, then per container
%% parameter `rt_w1d_vec_writable(obj) != 0` on its entry value (the setters' own probe). Returns (terms . state).
xa_air_opt_loop_wf_conds(Wf, Am, Ms, Terms, Fx) ->
    Sb = xa_air_opt_loop_emit(
        Ms,
        "lv_sb",
        "i64",
        "l.tc.load",
        [['imm-type', "i64"], ['imm-sym', "sandbox"]],
        Fx
    ),
    Cs = xa_air_opt_loop_emit(al_cdr(Sb), "lv_sbok", "b1", "l.ne", [al_car(Sb), ['imm-i', 2]], Fx),
    xa_air_opt_loop_wr_conds(al_nth(1, Wf), Am, al_cdr(Cs), (Terms ++ [al_car(Cs)]), Fx).

%% Per-parameter ownership probes of xa-air-opt-loop-wf-conds over the container parameter names `hps`.
xa_air_opt_loop_wr_conds(Hps, Am, Ms, Terms, Fx) ->
    case (Hps =:= nil orelse Hps =:= []) of
        true -> al_cons(Terms, Ms);
        false ->
            Vw = xa_air_opt_loop_emit(Ms, "lv_vw", "i64", "l.val.bits", [maps:get(al_car(Hps), Am, nil)], Fx),
            Ob = xa_air_opt_loop_emit(al_cdr(Vw), "lv_ob", "i64", "l.sub", [al_car(Vw), ['imm-i', 5]], Fx),
            Ow = xa_air_opt_loop_emit(
                al_cdr(Ob),
                "lv_ow",
                "i64",
                "call.rt",
                [['imm-sym', "rt_w1d_vec_writable"], al_car(Ob)],
                Fx
            ),
            Cw = xa_air_opt_loop_emit(al_cdr(Ow), "lv_wok", "b1", "l.ne", [al_car(Ow), ['imm-i', 0]], Fx),
            xa_air_opt_loop_wr_conds(al_cdr(Hps), Am, al_cdr(Cw), (Terms ++ [al_car(Cw)]), Fx)
    end.

%% Cloned blocks `cblks` with every site of `sites` forced: its check block H jumps to its pass arm without its
%% trailing sandbox test (`hdrop`), and its probe block W, whose values are local guard computations only (pwf site
%% rule), becomes an empty jump to the in-place block P. The forced clone header is marked `lv-wfh`.
xa_air_opt_loop_wf_force(Sites, Cblks, Blocks, Bmap, Hdrop) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> Cblks;
        false ->
            S = al_car(Sites),
            Hn = maps:get(xa_air_blk_name(al_at(Blocks, al_nth(0, S))), Bmap, nil),
            Wn = maps:get(xa_air_blk_name(al_at(Blocks, al_nth(1, S))), Bmap, nil),
            Hb = xa_air_opt_loop_find_named(Cblks, Hn),
            Wb = xa_air_opt_loop_find_named(Cblks, Wn),
            Hi = xa_air_blk_insts(Hb),
            H2 = xa_air_opt_loop_with(
                Hb,
                xa_air_pwf_take(Hi, 0, al_wrap((al_len(Hi) - maps:get(al_nth(0, S), Hdrop, nil))), nil, nil),
                xa_air_opt_loop_jump(al_nth(1, xa_air_term_args(xa_air_blk_term(Hb))))
            ),
            W2 = xa_air_opt_loop_with(
                Wb,
                xa_air_list_to_vec(nil),
                xa_air_opt_loop_jump(al_nth(1, xa_air_term_args(xa_air_blk_term(Wb))))
            ),
            xa_air_opt_loop_wf_force(
                al_cdr(Sites),
                xa_air_opt_loop_replace_named(xa_air_opt_loop_replace_named(Cblks, Hn, H2, nil), Wn, W2, nil),
                Blocks,
                Bmap,
                Hdrop
            )
    end.

%% Cloned blocks with the fast header named `fh` carrying the `lv-wfh` mark (xa-air-opt-loop-unforce-fn).
xa_air_opt_loop_mark_fh(Cblks, Fh) ->
    B = xa_air_opt_loop_find_named(Cblks, Fh),
    xa_air_opt_loop_replace_named(
        Cblks,
        Fh,
        xa_air_mk_blk(
            xa_air_blk_id(B),
            Fh,
            xa_air_blk_params(B),
            xa_air_blk_insts(B),
            xa_air_blk_term(B),
            al_cons("lv-wfh", xa_air_blk_attrs(B))
        ),
        nil
    ).

%% True when some block of `b..nb-1` carries the attribute `key`.
% -spec xa_air_opt_loop_attr_any_p(any(), integer(), integer(), any()) -> any().
xa_air_opt_loop_attr_any_p(Blocks, B, Nb, Key) ->
    case (B >= Nb) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_at(Blocks, B)), Key)) of
            true -> true;
            false -> xa_air_opt_loop_attr_any_p(Blocks, al_wrap((B + 1)), Nb, Key)
        end
    end.

%% The blocks `b..nb-1` with every `lv-wdisp` dispatch `br c F S` replaced by an unmarked `jump S` that keeps its
%% parameters and instructions, as a list: LICM or GVN may have placed values there that the original loop uses.
% -spec xa_air_opt_loop_unforce_blks(any(), integer(), integer(), any()) -> any().
xa_air_opt_loop_unforce_blks(Blocks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            xa_air_opt_loop_unforce_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                al_cons(case (al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "lv-wdisp")) andalso
                    (not (Term =:= nil orelse Term =:= [])) andalso
                    (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "br") andalso
                    (xa_list_len(Targs) =:= 3)) of
                    true ->
                        xa_air_mk_blk(
                            xa_air_blk_id(Blk),
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            xa_air_blk_insts(Blk),
                            xa_air_opt_loop_jump(al_nth(2, Targs)),
                            nil
                        );
                    false -> Blk
                end, Acc)
            )
    end.

%% Names of the `lv-wdisp` blocks of `b..nb-1` as a set.
% -spec xa_air_opt_loop_wdisp_names(any(), integer(), integer(), any()) -> any().
xa_air_opt_loop_wdisp_names(Blocks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false -> case al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_at(Blocks, B)), "lv-wdisp")) of
            true -> xa_air_opt_loop_wdisp_names(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                al_put(M, xa_air_blk_name(al_at(Blocks, B)), true)
            );
            false -> xa_air_opt_loop_wdisp_names(Blocks, al_wrap((B + 1)), Nb, M)
        end
    end.

%% True when instruction `ins` only computes its result (a pure op, a comparison, a load, a thread-context read, the
%% ownership probe or a CPU-feature query), so it can go once nothing uses that result.
xa_air_opt_loop_dead_op_p(Ins) ->
    Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
    K = xa_air_opt_licm_op_class(Op),
    ((K =:= pure) orelse
        (K =:= load) orelse
        (K =:= 'tc-load') orelse
        (Op =:= "l.cpu.has") orelse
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
        ((Op =:= "call.rt") andalso
            (xa_air_v_callee_name(xa_air_inst_args(Ins)) =:= "rt_w1d_vec_writable"))).

%% Use counts `uses` with one use of every variable operand of `args` taken back.
xa_air_opt_loop_unuse(Args, Uses) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Uses;
        false -> case al_truthy(xa_air_opt_licm_var_p(al_car(Args))) of
            true -> C = maps:get(al_nth(1, al_car(Args)), Uses, nil),
            xa_air_opt_loop_unuse(
                al_cdr(Args),
                case (C =:= nil orelse C =:= []) of
                    true -> Uses;
                    false -> al_put(Uses, al_nth(1, al_car(Args)), al_wrap((C - 1)))
                end
            );
            false -> xa_air_opt_loop_unuse(al_cdr(Args), Uses)
        end
    end.

%% Instructions insts[0..i] of a revoked dispatch, scanned last to first, minus those whose single result has no use
%% left and whose op only computes it (xa-air-opt-loop-dead-op-p): the dispatch tests die with its branch, a value
%% the loop uses stays. Returns (kept instructions in order . uses).
% -spec xa_air_opt_loop_dce_insts(any(), integer(), any(), any()) -> any().
xa_air_opt_loop_dce_insts(Insts, I, Uses, Acc) ->
    case (I < 0) of
        true -> al_cons(Acc, Uses);
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            Dn = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> al_nth(0, al_car(Ds));
                false -> nil
            end,
            C = case (Dn =:= nil orelse Dn =:= []) of
                true -> nil;
                false -> maps:get(Dn, Uses, nil)
            end,
            case ((not (Dn =:= nil orelse Dn =:= [])) andalso
                ((C =:= nil orelse C =:= []) orelse (C =< 0)) andalso
                al_truthy(xa_air_opt_loop_dead_op_p(Ins))) of
                true ->
                    xa_air_opt_loop_dce_insts(
                        Insts,
                        al_wrap((I - 1)),
                        xa_air_opt_loop_unuse(xa_air_inst_args(Ins), Uses),
                        Acc
                    );
                false -> xa_air_opt_loop_dce_insts(Insts, al_wrap((I - 1)), Uses, al_cons(Ins, Acc))
            end
    end.

%% The blocks `b..nb-1` with the dead dispatch instructions of the blocks named in `rw` removed, as a list.
% -spec xa_air_opt_loop_dce_blks(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_loop_dce_blks(Blocks, B, Nb, Rw, Uses, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Blocks, B),
            case (not maps:is_key(xa_air_blk_name(Blk), Rw)) of
                true -> xa_air_opt_loop_dce_blks(Blocks, al_wrap((B + 1)), Nb, Rw, Uses, al_cons(Blk, Acc));
                false ->
                    Insts = xa_air_blk_insts(Blk),
                    R = xa_air_opt_loop_dce_insts(Insts, al_wrap((al_len(Insts) - 1)), Uses, nil),
                    xa_air_opt_loop_dce_blks(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Rw,
                        al_cdr(R),
                        al_cons(xa_air_opt_loop_with(Blk, xa_air_list_to_vec(al_car(R)), xa_air_blk_term(Blk)), Acc)
                    )
            end
    end.

%% ACR revocation of the writable-versioned loops of AIR-L function `fn`: every `lv-wdisp` dispatch jumps straight to
%% its original, fully checked loop, the unreachable fast clones are removed, and so are the dispatch tests nothing
%% uses any more. The ACR pass calls this before it puts a preemption poll, a GC safepoint, at every cycle header, so
%% no forced store runs after a safepoint that follows its dispatch probe. A forced clone that is still reachable
%% afterwards is a compiler error (fail closed).
xa_air_opt_loop_unforce_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    case (not al_truthy(xa_air_opt_loop_attr_any_p(Blocks, 0, Nb, "lv-wfh"))) of
        true -> Fn;
        false ->
            Rw = xa_air_opt_loop_wdisp_names(Blocks, 0, Nb, #{}),
            F1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, xa_air_list_to_vec(xa_air_opt_loop_unforce_blks(Blocks, 0, Nb, nil)))),
            B1 = xa_air_fn_blocks(F1),
            N1 = al_len(B1),
            F2 = xa_air_opt_rebuild_fn(
                F1,
                xa_air_list_to_vec(xa_air_opt_loop_dce_blks(B1, 0, N1, Rw, xa_air_pwf_uses(B1, 0, N1, #{}), nil))
            ),
            case al_truthy(xa_air_opt_loop_attr_any_p(B1, 0, N1, "lv-wfh")) of
                true -> error(("loop-opt: writable-versioned loop not revocable for ACR in " ++ al_str(xa_air_fn_name(Fn))));
                false -> F2
            end
    end.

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

%% Caller-saved GPR clobber width (0..8); `csp-here` applies only in `cold` blocks of CSP-eligible fns.
% -spec xa_air_opt_loop_lsr_inst_clob(any(), any()) -> integer().
xa_air_opt_loop_lsr_inst_clob(Ins, CspHere) ->
    Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
    C0 = case (al_len(Op) > 0) of
        true -> al_at(Op, 0);
        false -> 0
    end,
    case (C0 =:= 108) of
        true -> case ((Op =:= "l.store.wb") orelse
            (Op =:= "l.alloc.fill") orelse
            (Op =:= "l.memset") orelse
            (Op =:= "l.sys")) of
            true -> 8;
            false -> case (Op =:= "l.memcpy") of
                true -> 4;
                false -> case (Op =:= "l.cpu.has") of
                    true -> 3;
                    false -> case (Op =:= "l.isa") of
                        true -> Ka = xa_air_v_get_attr(xa_air_inst_attrs(Ins), "isa"),
                        case ((is_list(Ka) andalso Ka =/= []) andalso
                            ((al_cdr(Ka) =:= "a64-hvc0") orelse (al_cdr(Ka) =:= "a64-smc0"))) of
                            true -> 8;
                            false -> 3
                        end;
                        false -> case ((Op =:= "l.alloc") orelse
                            (Op =:= "l.sdiv") orelse
                            (Op =:= "l.udiv") orelse
                            (Op =:= "l.srem") orelse
                            (Op =:= "l.urem") orelse
                            (Op =:= "l.mulh") orelse
                            (Op =:= "l.umulh") orelse
                            (Op =:= "l.cycles")) of
                            true -> 2;
                            false -> case ((Op =:= "l.cas") orelse
                                (((Op =:= "l.shl") orelse (Op =:= "l.shr") orelse (Op =:= "l.sar")) andalso
                                    al_truthy(begin
                                        As = xa_air_inst_args(Ins),
                                        ((is_list(As) andalso As =/= []) andalso
                                            al_pairp(al_cdr(As)) andalso
                                            (not (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')))
                                    end))) of
                                true -> 1;
                                false -> 0
                            end
                        end
                    end
                end
            end
        end;
        false -> case (C0 =:= 118) of
            true -> 0;
            false -> case (C0 =:= 104) of
                true -> Info = xa_air_op_info(Op),
                case ((Info =:= nil orelse Info =:= []) orelse (not ((al_nth(5, Info) band 497) =:= 0))) of
                    true -> 8;
                    false -> 0
                end;
                false -> case (C0 =:= 99) of
                    true -> case ((Op =:= "call.ext") orelse (Op =:= "call.ext.raw") orelse (Op =:= "call.clo")) of
                        true -> 8;
                        false -> case (Op =:= "call.rt") of
                            true -> As_1 = xa_air_inst_args(Ins),
                            Nm = xa_air_v_callee_name(As_1),
                            Na = xa_list_len(As_1),
                            Nd = xa_list_len(xa_air_inst_dsts(Ins)),
                            case ((Nm =:= "rt_w1d_hash_seed") andalso (Na =:= 1) andalso (Nd =:= 1)) of
                                true -> 0;
                                false -> case (((Nm =:= "rt_w1d_in_nursery") orelse (Nm =:= "rt_w1d_vec_writable")) andalso
                                    (Na =:= 2) andalso
                                    (Nd =:= 1)) of
                                    true -> 1;
                                    false -> case (al_truthy(CspHere) andalso
                                        (not al_truthy(xa_air_opt_l_dp_nogc_call_p(Op, xa_air_inst_attrs(Ins))))) of
                                        true -> 0;
                                        false -> 8
                                    end
                                end
                            end;
                            false -> case (al_truthy(CspHere) andalso ((Op =:= "call") orelse (Op =:= "call.u"))) of
                                true -> 0;
                                false -> 8
                            end
                        end
                    end;
                    false -> 8
                end
            end
        end
    end.

%% Maximum caller-saved GPR clobber width (0..8) across `bids`; computes function CSP eligibility lazily on cold blocks.
% -spec xa_air_opt_loop_lsr_clob(any(), any(), any(), any(), integer(), integer(), any(), integer(), any()) -> integer().
xa_air_opt_loop_lsr_clob(Bids, Fn, Blocks, Csp, Mx, I, Insts, Ni, CspHere) ->
    case (Mx >= 8) of
        true -> 8;
        false -> case (I < Ni) of
            true -> K = xa_air_opt_loop_lsr_inst_clob(al_at(Insts, I), CspHere),
            xa_air_opt_loop_lsr_clob(
                Bids,
                Fn,
                Blocks,
                Csp,
                case (K > Mx) of
                    true -> K;
                    false -> Mx
                end,
                al_wrap((I + 1)),
                Insts,
                Ni,
                CspHere
            );
            false -> case (Bids =:= nil orelse Bids =:= []) of
                true -> Mx;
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
                    Mx,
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

%% Counts distinct meaningful live-through invariant `'gp` values read in non-cold-dominated blocks of `bids`.
% -spec xa_air_opt_loop_lsr_inv_gp(any(), any(), any(), any(), integer(), any(), integer(), any()) -> integer().
xa_air_opt_loop_lsr_inv_gp(Bids, Lp, Fx, Ops, I, Insts, Ni, Inv) ->
    case (is_list(Ops) andalso Ops =/= []) of
        true -> A = al_car(Ops),
        case al_truthy(xa_air_opt_licm_var_p(A)) of
            true -> U = xa_air_opt_loop_lsr_canon_var(al_nth(1, A), Fx, 0),
            Vt = al_at(Fx, 2),
            St = case ((not maps:is_key(U, Inv)) andalso
                (xa_air_opt_licm_rclass(xa_air_opt_licm_type_of(U, Vt)) =:= gp)) of
                true -> xa_air_opt_licm_site(U, Vt, al_at(Fx, 0));
                false -> nil
            end,
            Add = ((is_list(St) andalso St =/= []) andalso
                (not maps:is_key(al_nth(0, St), al_at(Lp, 1))) andalso
                (not al_truthy(xa_air_opt_loop_lsr_remat_p(al_nth(1, St))))),
            xa_air_opt_loop_lsr_inv_gp(
                Bids,
                Lp,
                Fx,
                al_cdr(Ops),
                I,
                Insts,
                Ni,
                case al_truthy(Add) of
                    true -> al_put(Inv, U, true);
                    false -> Inv
                end
            );
            false -> case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= 'blk-ref')) of
                true -> Tid = maps:get(al_nth(1, A), al_at(Fx, 1), nil),
                xa_air_opt_loop_lsr_inv_gp(
                    Bids,
                    Lp,
                    Fx,
                    case (is_number(Tid) andalso maps:is_key(Tid, al_at(Lp, 1))) of
                        true -> xa_append_fast(al_nth(2, A), al_cdr(Ops));
                        false -> al_cdr(Ops)
                    end,
                    I,
                    Insts,
                    Ni,
                    Inv
                );
                false -> case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= 'sw-arm')) of
                    true -> xa_air_opt_loop_lsr_inv_gp(Bids, Lp, Fx, al_cons(al_nth(2, A), al_cdr(Ops)), I, Insts, Ni, Inv);
                    false -> xa_air_opt_loop_lsr_inv_gp(Bids, Lp, Fx, al_cdr(Ops), I, Insts, Ni, Inv)
                end
            end
        end;
        false -> case (I < Ni) of
            true -> xa_air_opt_loop_lsr_inv_gp(
                Bids,
                Lp,
                Fx,
                xa_air_inst_args(al_at(Insts, I)),
                al_wrap((I + 1)),
                Insts,
                Ni,
                Inv
            );
            false -> case (Bids =:= nil orelse Bids =:= []) of
                true -> al_len(Inv);
                false -> B = al_car(Bids),
                Blocks = al_at(Fx, 0),
                case al_truthy(xa_air_opt_loop_lsr_cold_dom_p(B, al_at(Lp, 0), Blocks, al_at(Fx, 5), 32)) of
                    true -> xa_air_opt_loop_lsr_inv_gp(al_cdr(Bids), Lp, Fx, nil, 0, nil, 0, Inv);
                    false ->
                        Blk = al_at(Blocks, B),
                        Is = xa_air_blk_insts(Blk),
                        Tm = xa_air_blk_term(Blk),
                        xa_air_opt_loop_lsr_inv_gp(
                            al_cdr(Bids),
                            Lp,
                            Fx,
                            case (Tm =:= nil orelse Tm =:= []) of
                                true -> nil;
                                false -> xa_air_term_args(Tm)
                            end,
                            0,
                            Is,
                            al_len(Is),
                            Inv
                        )
                end
            end
        end
    end.

%% Strength-reduction spec of `ins` for `mode` ('mul or 'shl), or nil: ('b K) for X*K / X<<s, ('s K) for (l.sar X 3)*K.
xa_air_opt_loop_sr_spec(Ins, Lp, Iv, Fx, Mode) ->
    Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    Ds = xa_air_inst_dsts(Ins),
    case (not ((is_list(Ds) andalso Ds =/= []) andalso
        al_null(al_cdr(Ds)) andalso
        (al_nth(1, al_car(Ds)) =:= "i64") andalso
        (xa_list_len(Args) =:= 2))) of
        true -> nil;
        false -> case ((Mode =:= mul) andalso (Op =:= "l.mul")) of
            true -> R = xa_air_opt_loop_sr_mul(al_nth(0, Args), al_nth(1, Args), Lp, Iv, Fx),
            case (R =:= nil orelse R =:= []) of
                true -> xa_air_opt_loop_sr_mul(al_nth(1, Args), al_nth(0, Args), Lp, Iv, Fx);
                false -> R
            end;
            false -> case ((Mode =:= shl) andalso (Op =:= "l.shl")) of
                true -> S = xa_air_opt_loop_imm(al_nth(1, Args)),
                case (is_number(S) andalso (S >= 1) andalso (S =< 30)) of
                    true -> xa_air_opt_loop_sr_mul(al_nth(0, Args), ['imm-i', xa_air_opt_pow2_val(S, 1)], Lp, Iv, Fx);
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Multiplier spec of `x * k` (see xa-air-opt-loop-sr-spec), or nil.
xa_air_opt_loop_sr_mul(X, K, Lp, Iv, Fx) ->
    Pn = al_at(Iv, 1),
    Pval = al_at(Iv, 2),
    Kc = xa_air_opt_loop_imm(K),
    Xa = xa_air_opt_loop_def_args(X, Fx),
    Kok = (is_number(Kc) andalso
        (Kc < 2147483648) andalso
        (Kc > -2147483648) andalso
        (not (Kc =:= 0)) andalso
        (not (Kc =:= 1))),
    case al_truthy(xa_air_opt_loop_x_p(X, Pn, Pval, Fx)) of
        true -> case al_truthy(Kok) of
            true -> [b, Kc];
            false -> case (al_truthy(xa_air_opt_licm_var_p(K)) andalso
                (xa_air_opt_licm_type_of(al_nth(1, K), al_at(Fx, 2)) =:= "i64") andalso
                al_truthy(xa_air_opt_loop_inv_p(K, Lp, Fx))) of
                true -> [b, K];
                false -> nil
            end
        end;
        false -> case (al_truthy(Pval) andalso
            al_truthy(Kok) andalso
            ((Kc band 7) =:= 0) andalso
            (xa_air_opt_loop_def_op(X, Fx) =:= "l.sar") andalso
            (al_nth(1, Xa) =:= ['imm-i', 3]) andalso
            al_truthy(xa_air_opt_loop_x_p(al_nth(0, Xa), Pn, true, Fx)) andalso
            al_truthy(xa_air_opt_loop_fix_param_p(Pn, Lp, Fx))) of
            true -> [s, Kc];
            false -> nil
        end
    end.

%% True when header parameter `pn` carries the `fix` fact (tagged fixnum, raw bits a multiple of 8).
xa_air_opt_loop_fix_param_p(Pn, Lp, Fx) ->
    Hps = xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))),
    K = xa_air_opt_loop_param_idx(Hps, Pn, 0),
    case (K >= 0) of
        true ->
            xa_air_opt_licm_tag_p(al_nth(2, al_nth(K, Hps)), "fix");
        false -> nil
    end.

%% Fused scan of strength-reduction candidates (dst-name spec) over non-cold-dominated blocks of `bids`, up to `lim`.
% -spec xa_air_opt_loop_sr_cands(any(), any(), any(), any(), integer(), any(), integer(), any(), integer(), any()) -> any().
xa_air_opt_loop_sr_cands(Bids, Lp, Iv, Fx, Lim, Mode, I, Insts, Ni, Acc) ->
    case (Lim =< xa_list_len(Acc)) of
        true -> Acc;
        false -> case (I < Ni) of
            true -> Ins = al_at(Insts, I),
            Sp = xa_air_opt_loop_sr_spec(Ins, Lp, Iv, Fx, Mode),
            xa_air_opt_loop_sr_cands(
                Bids,
                Lp,
                Iv,
                Fx,
                Lim,
                Mode,
                al_wrap((I + 1)),
                Insts,
                Ni,
                case (Sp =:= nil orelse Sp =:= []) of
                    true -> Acc;
                    false -> al_cons([al_nth(0, al_car(xa_air_inst_dsts(Ins))), Sp], Acc)
                end
            );
            false -> case (Bids =:= nil orelse Bids =:= []) of
                true -> Acc;
                false -> B = al_car(Bids),
                Blocks = al_at(Fx, 0),
                case al_truthy(xa_air_opt_loop_lsr_cold_dom_p(B, al_at(Lp, 0), Blocks, al_at(Fx, 5), 32)) of
                    true -> xa_air_opt_loop_sr_cands(al_cdr(Bids), Lp, Iv, Fx, Lim, Mode, 0, nil, 0, Acc);
                    false ->
                        Is = xa_air_blk_insts(al_at(Blocks, B)),
                        xa_air_opt_loop_sr_cands(al_cdr(Bids), Lp, Iv, Fx, Lim, Mode, 0, Is, al_len(Is), Acc)
                end
            end
        end
    end.

%% Emits entry value Q0 and step S of one candidate at the dispatch block: returns ((q0 s) . state).
xa_air_opt_loop_sr_init(Cand, B0, Lp, Iv, Fx, Am, Ms) ->
    Sp = al_nth(1, Cand),
    K = al_nth(1, Sp),
    C = al_at(Iv, 5),
    Cs = case (al_nth(0, Sp) =:= s) of
        true -> al_wrap(al_div(C, 8));
        false -> C
    end,
    X0 = case (al_nth(0, Sp) =:= s) of
        true -> xa_air_opt_loop_emit(Ms, "lv_x0", "i64", "l.sar", [B0, ['imm-i', 3]], Fx);
        false -> al_cons(B0, Ms)
    end,
    Km = case is_number(K) of
        true -> al_cons(['imm-i', K], al_cdr(X0));
        false -> xa_air_opt_loop_mat(K, Lp, Fx, Am, al_cdr(X0), 0)
    end,
    Q0 = xa_air_opt_loop_emit(al_cdr(Km), "lv_q0", "i64", "l.mul", [al_car(X0), al_car(Km)], Fx),
    St = case is_number(K) of
        true -> al_cons(['imm-i', al_wrap((Cs * K))], al_cdr(Q0));
        false -> xa_air_opt_loop_emit(al_cdr(Q0), "lv_qs", "i64", "l.mul", [al_car(Km), ['imm-i', Cs]], Fx)
    end,
    al_cons([al_car(Q0), al_car(St)], al_cdr(St)).

%% Emits Q0 and S for every candidate: returns (((q0 s) ...) . state).
xa_air_opt_loop_sr_inits(Cands, B0, Lp, Iv, Fx, Am, Ms, Acc) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> al_cons(lists:reverse(Acc), Ms);
        false ->
            R = xa_air_opt_loop_sr_init(al_car(Cands), B0, Lp, Iv, Fx, Am, Ms),
            xa_air_opt_loop_sr_inits(al_cdr(Cands), B0, Lp, Iv, Fx, Am, al_cdr(R), al_cons(al_car(R), Acc))
    end.

%% New header params (q i64), latch increments `(= (qn i64) (l.add q s))`, latch extra args, subst, and taken.
xa_air_opt_loop_sr_names(Cands, Qs, Fx, Taken, Ps, Incs, Las, Subst) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> [lists:reverse(Ps), lists:reverse(Incs), lists:reverse(Las), Subst, Taken];
        false ->
            Q = xa_air_opt_licm_fresh("lv_q", "_", 0, al_at(Fx, 2), Taken),
            Qn = xa_air_opt_licm_fresh("lv_qn", "_", 0, al_at(Fx, 2), al_put(Taken, Q, true)),
            xa_air_opt_loop_sr_names(
                al_cdr(Cands),
                al_cdr(Qs),
                Fx,
                al_put(al_put(Taken, Q, true), Qn, true),
                al_cons([Q, "i64"], Ps),
                al_cons(xa_air_mk_inst([[Qn, "i64"]], "l.add", [[var, Q], al_nth(1, al_car(Qs))], nil, nil, nil), Incs),
                al_cons([var, Qn], Las),
                al_put(Subst, al_nth(0, al_car(Cands)), [var, Q])
            )
    end.

%% Removes instructions whose single destination is in `dead` from insts[i..n).
% -spec xa_air_opt_loop_drop(any(), integer(), integer(), any(), any()) -> any().
xa_air_opt_loop_drop(Insts, I, N, Dead, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            xa_air_opt_loop_drop(
                Insts,
                al_wrap((I + 1)),
                N,
                Dead,
                case ((is_list(Ds) andalso Ds =/= []) andalso
                    al_null(al_cdr(Ds)) andalso
                    maps:is_key(al_nth(0, al_car(Ds)), Dead)) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end
            )
    end.

%% Strength reduction of one plain-add loop: admits `l.mul` up to `room`, then `l.shl` within x86-64 caller-saved GPR
%% headroom `7 - clob - gp_live` (keeps 1-cycle shifts when `gp_live >= 7` instead of assuming root sharing or 16 GPRs).
xa_air_opt_loop_lsr(Fn, Fx, Lp, Iv) ->
    Blocks = al_at(Fx, 0),
    Bids = al_at(Lp, 2),
    GpHps = xa_air_opt_loop_lsr_hdr_gp(xa_air_blk_params(al_at(Blocks, al_at(Lp, 0))), 0),
    Room = case (al_at(Iv, 8) =:= add) of
        true ->
            case (GpHps < 8) of
                true -> 2;
                false -> al_wrap((10 - GpHps))
            end;
        false -> 0
    end,
    Clob = case (Room > 0) of
        true -> xa_air_opt_loop_lsr_clob(Bids, Fn, Blocks, unk, 0, 0, nil, 0, nil);
        false -> 8
    end,
    GpLive = case (al_wrap((Clob + GpHps)) < 7) of
        true -> al_wrap((GpHps + xa_air_opt_loop_lsr_inv_gp(Bids, Lp, Fx, nil, 0, nil, 0, #{})));
        false -> 8
    end,
    Avail = al_wrap((al_wrap((7 - Clob)) - GpLive)),
    ShlRoom = case (Avail =< 0) of
        true -> 0;
        false -> case (Avail < Room) of
            true -> Avail;
            false -> Room
        end
    end,
    C1 = case (Room > 0) of
        true -> xa_air_opt_loop_sr_cands(Bids, Lp, Iv, Fx, Room, mul, 0, nil, 0, nil);
        false -> nil
    end,
    Cands = lists:reverse(case (xa_list_len(C1) < ShlRoom) of
    true -> xa_air_opt_loop_sr_cands(Bids, Lp, Iv, Fx, ShlRoom, shl, 0, nil, 0, C1);
    false -> C1
end),
    case (Cands =:= nil orelse Cands =:= []) of
        true -> nil;
        false ->
            Dk = xa_air_opt_loop_disp(Lp, Fx, #{}),
            B0 = xa_air_opt_loop_b0_lp(Lp, Iv, Dk, xa_air_opt_loop_ms(al_at(Dk, 3)), Fx),
            Ir = xa_air_opt_loop_sr_inits(Cands, al_car(B0), Lp, Iv, Fx, al_at(Dk, 2), al_cdr(B0), nil),
            xa_air_opt_loop_lsr_apply(Fn, Fx, Lp, Cands, Dk, Ir)
    end.

%% Rewriting half of xa-air-opt-loop-lsr: adds Q header params and latch increments, drops candidates, substitutes uses.
xa_air_opt_loop_lsr_apply(Fn, Fx, Lp, Cands, Dk, Ir) ->
    Blocks = al_at(Fx, 0),
    H = al_at(Lp, 0),
    La = al_at(Lp, 3),
    Ms = al_cdr(Ir),
    Dead = xa_air_opt_loop_cand_set(Cands, #{}),
    Nm = xa_air_opt_loop_sr_names(Cands, al_car(Ir), Fx, al_at(Ms, 1), nil, nil, nil, #{}),
    Hblk = al_at(Blocks, H),
    Lblk = al_at(Blocks, La),
    Lins = xa_air_blk_insts(Lblk),
    H2 = xa_air_mk_blk(
        H,
        xa_air_blk_name(Hblk),
        (xa_air_blk_params(Hblk) ++ al_nth(0, Nm)),
        xa_air_blk_insts(Hblk),
        xa_air_blk_term(Hblk),
        xa_air_blk_attrs(Hblk)
    ),
    L2 = xa_air_opt_loop_with(
        Lblk,
        xa_air_list_to_vec((xa_air_opt_loop_drop(Lins, 0, al_len(Lins), Dead, nil) ++ al_nth(1, Nm))),
        xa_air_opt_loop_rt_term(xa_air_blk_term(Lblk), #{}, al_at(Lp, 5), al_nth(2, Nm))
    ),
    Rm = xa_air_opt_loop_drop_blks(al_at(Lp, 2), Blocks, Dead, al_put(al_put(#{}, La, L2), H, H2)),
    Dterm = xa_air_opt_loop_jump(
        [
            'blk-ref',
            al_at(Lp, 5),
            (xa_air_opt_loop_param_vars(al_at(Dk, 1), nil) ++ xa_air_opt_loop_q0s(al_car(Ir), nil))
        ]
    ),
    Dblk = xa_air_opt_loop_disp_blk(Dk, al_vec([al_at(Ms, 0), al_nth(4, Nm), al_at(Ms, 2)]), Dterm),
    F1 = xa_air_opt_loop_assemble(Fn, Fx, Lp, Rm, [Dblk], al_at(Dk, 0)),
    Bs = xa_air_fn_blocks(F1),
    [xa_air_opt_rebuild_fn(F1, xa_air_opt_apply_subst_blks(Bs, 0, al_len(Bs), al_nth(3, Nm), nil)) | [al_at(Lp, 5)]].

%% Entry values Q0 of the candidate inits.
xa_air_opt_loop_q0s(Inits, Acc) ->
    case (Inits =:= nil orelse Inits =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_loop_q0s(al_cdr(Inits), al_cons(al_nth(0, al_car(Inits)), Acc))
    end.

%% Set of candidate destination names.
xa_air_opt_loop_cand_set(Cands, M) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> M;
        false -> xa_air_opt_loop_cand_set(al_cdr(Cands), al_put(M, al_nth(0, al_car(Cands)), true))
    end.

%% Drops the candidate instructions from every loop block into the replacement map (keeping prior replacements).
xa_air_opt_loop_drop_blks(Bids, Blocks, Dead, Rm) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Rm;
        false ->
            Blk = case maps:is_key(al_car(Bids), Rm) of
                true -> maps:get(al_car(Bids), Rm, nil);
                false -> al_at(Blocks, al_car(Bids))
            end,
            Is = xa_air_blk_insts(Blk),
            xa_air_opt_loop_drop_blks(
                al_cdr(Bids),
                Blocks,
                Dead,
                al_put(Rm, al_car(Bids), xa_air_opt_loop_with(
                    Blk,
                    xa_air_list_to_vec(xa_air_opt_loop_drop(Is, 0, al_len(Is), Dead, nil)),
                    xa_air_blk_term(Blk)
                ))
            )
    end.

%% True when no loop block is `cold` (tiny hot loops only).
xa_air_opt_loop_no_cold_p(Bids, Blocks) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_at(Blocks, al_car(Bids))), "cold")) of
            true -> nil;
            false -> xa_air_opt_loop_no_cold_p(al_cdr(Bids), Blocks)
        end
    end.

%% Unroll factor of a canonical loop with induction record `iv`: 4, 2, or 0 when the loop is not a tiny pure loop.
xa_air_opt_loop_factor(Lp, Iv, Fx) ->
    Blocks = al_at(Fx, 0),
    Bids = al_at(Lp, 2),
    N = xa_air_opt_loop_ninsts(Bids, Blocks, 0),
    Sum = xa_air_opt_licm_summary(
        Bids,
        xa_air_opt_licm_bm_init(Blocks, 0, al_len(Blocks), #{}),
        Blocks,
        [nil, nil, nil]
    ),
    xa_word_loop_unroll_factor(Bids, Blocks, N, Sum, Lp, Fx).

%% Clones the loop `f` times: returns (copies . taken) with copies a list of #(blocks bmap vmap).
% -spec xa_air_opt_loop_copies(any(), any(), integer(), any(), any()) -> any().
xa_air_opt_loop_copies(Blks, Fx, F, Taken, Acc) ->
    case (F =< 0) of
        true -> al_cons(lists:reverse(Acc), Taken);
        false ->
            Cl = xa_air_opt_loop_clone(Blks, Fx, "_lu", Taken),
            xa_air_opt_loop_copies(Blks, Fx, al_wrap((F - 1)), al_at(Cl, 3), al_cons(Cl, Acc))
    end.

%% Rewrites copy j of the unrolled body: its header ends in `br (l.lt X_j Lm) T_j H` for j = 0 and in a jump to T_j
%% otherwise, and its latch edge enters the header of the next copy (copy 0 after the last).
xa_air_opt_loop_unroll_copy(Cl, NextHn, Lp, Iv, Fx, Lm, Cu) ->
    Bmap = al_at(Cl, 1),
    Vmap = al_at(Cl, 2),
    Hn = maps:get(al_at(Lp, 5), Bmap, nil),
    Ln = maps:get(xa_air_blk_name(al_at(al_at(Fx, 0), al_at(Lp, 3))), Bmap, nil),
    Hb = xa_air_opt_loop_find_named(al_at(Cl, 0), Hn),
    Tref = al_nth(case al_truthy(al_at(Iv, 11)) of
    true -> 2;
    false -> 1
end, xa_air_term_args(xa_air_blk_term(Hb))),
    Hb2 = case (Cu =:= nil orelse Cu =:= []) of
        true ->
            xa_air_mk_blk(
                -1,
                xa_air_blk_name(Hb),
                xa_word_loop_strip_range_params(xa_air_blk_params(Hb), nil),
                xa_air_blk_insts(Hb),
                xa_air_opt_loop_jump(Tref),
                xa_air_blk_attrs(Hb)
            );
        false -> xa_air_opt_loop_unroll_head(Hb, Tref, Lp, Iv, Vmap, Lm, Cu)
    end,
    B0 = xa_air_opt_loop_replace_named(al_at(Cl, 0), Hn, Hb2, nil),
    B1 = case (Cu =:= nil orelse Cu =:= []) of
        true -> B0;
        false -> xa_air_opt_loop_move_tick(B0, Hn, al_nth(1, Tref))
    end,
    Lb = xa_air_opt_loop_find_named(B1, Ln),
    xa_air_opt_loop_replace_named(
        B1,
        Ln,
        xa_air_opt_loop_retarget(Lb, al_put(#{}, Hn, NextHn), nil, nil),
        nil
    ).

%% Attribute list without `loop-header` items.
xa_air_opt_loop_no_lh(Attrs, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_str(al_car(Attrs)) =:= "loop-header") of
            true -> xa_air_opt_loop_no_lh(al_cdr(Attrs), Acc);
            false -> xa_air_opt_loop_no_lh(al_cdr(Attrs), al_cons(al_car(Attrs), Acc))
        end
    end.

%% Moves the `loop-header` mark of copy 0 from its header `hn` to its guard's true block `tn`: the sandbox fuel tick then runs
%% once per iteration, and a failing guard reaches the original header (which ticks) without a second tick. A header
%% without the mark leaves `blks` unchanged.
xa_air_opt_loop_move_tick(Blks, Hn, Tn) ->
    Hb = xa_air_opt_loop_find_named(Blks, Hn),
    Tb = xa_air_opt_loop_find_named(Blks, Tn),
    case (not al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Hb), "loop-header"))) of
        true -> Blks;
        false ->
            H2 = xa_air_mk_blk(
                -1,
                xa_air_blk_name(Hb),
                xa_air_blk_params(Hb),
                xa_air_blk_insts(Hb),
                xa_air_blk_term(Hb),
                xa_air_opt_loop_no_lh(xa_air_blk_attrs(Hb), nil)
            ),
            T2 = xa_air_mk_blk(
                -1,
                Tn,
                xa_air_blk_params(Tb),
                xa_air_blk_insts(Tb),
                xa_air_blk_term(Tb),
                al_cons("loop-header", xa_air_opt_loop_no_lh(xa_air_blk_attrs(Tb), nil))
            ),
            xa_air_opt_loop_replace_named(xa_air_opt_loop_replace_named(Blks, Hn, H2, nil), Tn, T2, nil)
    end.

%% Header of copy 0: appends `(= (cu b1) (l.lt X_0 Lm))` and branches to T_0 or to the original header.
xa_air_opt_loop_unroll_head(Hb, Tref, Lp, Iv, Vmap, Lm, Cu) ->
    X = al_at(Iv, 3),
    X0 = case maps:is_key(al_nth(1, X), Vmap) of
        true -> maps:get(al_nth(1, X), Vmap, nil);
        false -> X
    end,
    Ci = xa_air_mk_inst([[Cu, "b1"]], "l.lt", [X0, Lm], nil, nil, nil),
    Insts = xa_air_blk_insts(Hb),
    xa_air_opt_loop_with(
        Hb,
        xa_air_opt_licm_vec_append(Insts, 0, al_len(Insts), [Ci], nil),
        xa_air_mk_term(
            "br",
            [[var, Cu], Tref, ['blk-ref', al_at(Lp, 5), xa_air_opt_loop_param_vars(xa_air_blk_params(Hb), nil)]],
            nil,
            nil
        )
    ).

%% Rewrites every copy (j = 0..f-1, `hs` the headers from copy j on, `h0` the header of copy 0) and concatenates
%% their blocks.
% -spec xa_air_opt_loop_unroll_all(any(), any(), any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_opt_loop_unroll_all(Cls, Hs, H0, Lp, Iv, Fx, Lm, Cu, J, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Acc;
        false ->
            Next = case al_null(al_cdr(Hs)) of
                true -> H0;
                false -> al_nth(1, Hs)
            end,
            xa_air_opt_loop_unroll_all(
                al_cdr(Cls),
                al_cdr(Hs),
                H0,
                Lp,
                Iv,
                Fx,
                Lm,
                Cu,
                al_wrap((J + 1)),
                (Acc ++ xa_air_opt_loop_unroll_copy(
                    al_car(Cls),
                    Next,
                    Lp,
                    Iv,
                    Fx,
                    Lm,
                    case (J =:= 0) of
                        true -> Cu;
                        false -> nil
                    end
                ))
            )
    end.

%% Copy header names of the clone list.
xa_air_opt_loop_copy_hns(Cls, Hn, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_loop_copy_hns(al_cdr(Cls), Hn, al_cons(maps:get(Hn, al_at(al_car(Cls), 1), nil), Acc))
    end.

%% Unrolling of one tiny canonical loop: returns (new-fn . header-names) or nil.
xa_air_opt_loop_unroll(Fn, Fx, Lp, Iv) ->
    F = xa_air_opt_loop_factor(Lp, Iv, Fx),
    K = al_wrap((al_wrap((F - 1)) * al_at(Iv, 5))),
    case ((F =:= 0) orelse (K >= 1048576)) of
        true -> nil;
        false ->
            Dk = xa_air_opt_loop_disp(Lp, Fx, #{}),
            Ml = xa_air_opt_loop_mat(al_at(Iv, 4), Lp, Fx, al_at(Dk, 2), xa_air_opt_loop_ms(al_at(Dk, 3)), 0),
            case (Ml =:= nil orelse Ml =:= []) of
                true -> nil;
                false ->
                    Lm = xa_air_opt_loop_emit(al_cdr(Ml), "lv_lm", "i64", "l.sub", [al_car(Ml), ['imm-i', K]], Fx),
                    Ok = xa_air_opt_loop_emit(al_cdr(Lm), "lv_uk", "b1", "l.lt", [al_car(Lm), al_car(Ml)], Fx),
                    xa_air_opt_loop_unroll_apply(Fn, Fx, Lp, Iv, F, Dk, al_car(Lm), Ok)
            end
    end.

%% Rewriting half of xa-air-opt-loop-unroll: builds the copies, chains them, and dispatches on the wrap test.
xa_air_opt_loop_unroll_apply(Fn, Fx, Lp, Iv, F, Dk, Lm, Ok) ->
    Blocks = al_at(Fx, 0),
    Ms = al_cdr(Ok),
    Cp = xa_air_opt_loop_copies(
        xa_air_opt_loop_cur_blks(al_at(Lp, 2), #{}, Blocks, nil),
        Fx,
        F,
        al_at(Ms, 1),
        nil
    ),
    Cu = xa_air_opt_licm_fresh("lv_cu", "_", 0, al_at(Fx, 2), al_cdr(Cp)),
    Hns = xa_air_opt_loop_copy_hns(al_car(Cp), al_at(Lp, 5), nil),
    Cblks = xa_air_opt_loop_unroll_all(al_car(Cp), Hns, al_car(Hns), Lp, Iv, Fx, Lm, Cu, 0, nil),
    Dps = xa_air_opt_loop_param_vars(al_at(Dk, 1), nil),
    Dterm = xa_air_mk_term(
        "br",
        [al_car(Ok), ['blk-ref', al_car(Hns), Dps], ['blk-ref', al_at(Lp, 5), Dps]],
        nil,
        nil
    ),
    Dblk = xa_air_opt_loop_disp_blk(Dk, Ms, Dterm),
    [xa_air_opt_loop_assemble(Fn, Fx, Lp, #{}, al_cons(Dblk, Cblks), al_at(Dk, 0)) | al_cons(al_at(Lp, 5), Hns)].

%% True when operand `a` (a variable, edge reference or switch arm, recursively) only reads values that dominate
%% position `i` of reachable block `b` (block parameters sit at position -1) and every edge matches its target's arity.
% -spec xa_air_opt_loop_dom_ops_p(any(), any(), integer(), any()) -> any().
xa_air_opt_loop_dom_ops_p(Ops, B, I, Fx) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false ->
            A = al_car(Ops),
            case al_truthy(xa_air_opt_loop_ref_p(A)) of
                true -> case al_truthy(xa_air_opt_loop_arity_p(A, Fx)) of
                    true ->
                        xa_air_opt_loop_dom_ops_p((al_nth(2, A) ++ al_cdr(Ops)), B, I, Fx);
                    false -> nil
                end;
                false -> case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= 'sw-arm')) of
                    true -> xa_air_opt_loop_dom_ops_p(al_cons(al_nth(2, A), al_cdr(Ops)), B, I, Fx);
                    false -> case (not al_truthy(xa_air_opt_licm_var_p(A))) of
                        true -> xa_air_opt_loop_dom_ops_p(al_cdr(Ops), B, I, Fx);
                        false -> case al_truthy(xa_air_opt_loop_dom_use_p(maps:get(al_nth(1, A), al_at(Fx, 2), nil), B, I, Fx)) of
                            true -> xa_air_opt_loop_dom_ops_p(al_cdr(Ops), B, I, Fx);
                            false -> nil
                        end
                    end
                end
            end
    end.

%% True when block reference `r` names an existing block and passes one argument of the right type per parameter.
xa_air_opt_loop_arity_p(R, Fx) ->
    T0 = maps:get(al_nth(1, R), al_at(Fx, 1), nil),
    case is_number(T0) of
        true ->
            case (xa_list_len(al_nth(2, R)) =:= xa_list_len(xa_air_blk_params(al_at(al_at(Fx, 0), T0)))) of
                true ->
                    xa_air_opt_loop_arg_types_p(al_nth(2, R), xa_air_blk_params(al_at(al_at(Fx, 0), T0)), Fx);
                false -> nil
            end;
        false -> nil
    end.

%% True when every variable edge argument has its target parameter's type (immediates are not checked).
xa_air_opt_loop_arg_types_p(Args, Ps, Fx) ->
    case ((Args =:= nil orelse Args =:= []) orelse (Ps =:= nil orelse Ps =:= [])) of
        true -> true;
        false -> case (al_truthy(xa_air_opt_licm_var_p(al_car(Args))) andalso
            (not (xa_air_opt_licm_type_of(al_nth(1, al_car(Args)), al_at(Fx, 2)) =:= al_nth(1, al_car(Ps))))) of
            true -> nil;
            false -> xa_air_opt_loop_arg_types_p(al_cdr(Args), al_cdr(Ps), Fx)
        end
    end.

%% True when the value-table entry `e` of a used value defines it before position `i` of block `b` or in a dominator.
% -spec xa_air_opt_loop_dom_use_p(any(), any(), integer(), any()) -> any().
xa_air_opt_loop_dom_use_p(E, B, I, Fx) ->
    case (is_list(E) andalso E =/= []) of
        true ->
            case is_number(al_nth(3, E)) of
                true ->
                    case is_number(al_nth(4, E)) of
                        true ->
                            case (al_nth(3, E) =:= B) of
                                true -> (al_nth(4, E) < I);
                                false -> xa_air_v_dom_p(al_nth(3, E), B, al_at(Fx, 5))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when every instruction and the terminator of reachable block `b` read only dominating values.
% -spec xa_air_opt_loop_dom_insts_p(any(), integer(), integer(), any(), any()) -> any().
xa_air_opt_loop_dom_insts_p(Insts, I, N, B, Fx) ->
    case (I >= N) of
        true -> true;
        false ->
            case al_truthy(xa_air_opt_loop_dom_ops_p(xa_air_inst_args(al_at(Insts, I)), B, I, Fx)) of
                true ->
                    xa_air_opt_loop_dom_insts_p(Insts, al_wrap((I + 1)), N, B, Fx);
                false -> nil
            end
    end.

%% SSA safety net over the reachable blocks `rpo` of a rewritten function: every use is dominated by its definition.
xa_air_opt_loop_ssa_ok_p(Rpo, Fx) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> true;
        false ->
            Blk = al_at(al_at(Fx, 0), al_car(Rpo)),
            Insts = xa_air_blk_insts(Blk),
            N = al_len(Insts),
            Term = xa_air_blk_term(Blk),
            case al_truthy(xa_air_opt_loop_dom_insts_p(Insts, 0, N, al_car(Rpo), Fx)) of
                true ->
                    case al_truthy(xa_air_opt_loop_dom_ops_p(
                        case (Term =:= nil orelse Term =:= []) of
                            true -> nil;
                            false -> xa_air_term_args(Term)
                        end,
                        al_car(Rpo),
                        N,
                        Fx
                    )) of
                        true ->
                            xa_air_opt_loop_ssa_ok_p(al_cdr(Rpo), Fx);
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when a rewritten function keeps SSA dominance on its reachable blocks (checked before it is accepted).
xa_air_opt_loop_fn_ok_p(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Blkidx = xa_air_fn_blkidx(Fn),
    Pri = xa_air_opt_blks_pri(Blocks, Blkidx),
    Fx = al_vec([
        Blocks,
        Blkidx,
        xa_air_fn_valtbl(Fn),
        al_nth(0, Pri),
        al_nth(1, Pri),
        al_nth(2, Pri),
        nil,
        nil
    ]),
    xa_air_opt_loop_ssa_ok_p(al_nth(1, Pri), Fx).

%% Applies transformation `kind` ('bce, 'lsr or 'unroll) to a canonical loop: (new-fn . header-names) or nil.
xa_air_opt_loop_apply(Kind, Fn, Fx, Lp, Iv) ->
    case (Kind =:= bce) of
        true -> xa_air_opt_loop_bce(Fn, Fx, Lp, Iv);
        false -> case (Kind =:= lsr) of
            true -> xa_air_opt_loop_lsr(Fn, Fx, Lp, Iv);
            false -> xa_air_opt_loop_unroll(Fn, Fx, Lp, Iv)
        end
    end.

%% Marks `kind` done for every header name.
xa_air_opt_loop_mark(Kind, Names, Done) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Done;
        false ->
            xa_air_opt_loop_mark(
                Kind,
                al_cdr(Names),
                al_put(Done, (al_str(Kind) ++ (":" ++ al_car(Names))), true)
            )
    end.

%% Gives an entry-block loop header a fresh empty preheader so the header has a unique outside predecessor.
xa_air_opt_loop_canon_entry(Fn, Fx) ->
    Blks = xa_air_opt_licm_vec_to_list(al_at(Fx, 0), al_wrap((al_len(al_at(Fx, 0)) - 1)), nil),
    xa_air_opt_rebuild_fn(
        Fn,
        xa_air_list_to_vec(xa_air_opt_licm_entry_pre(Blks, nil, al_at(Fx, 1), al_at(Fx, 2)))
    ).

%% Function `fn` with a fresh block O passing its parameters (copies of header h's, facts kept) on to h, entered instead
%% of h by the predecessors `ps`: the outside ones and all latches but one (that latch alone then closes an inner loop
%% nested in O's, as LLVM's loop-simplify separates nested loops), or every latch (O then is the only latch).
% -spec xa_air_opt_loop_fwd(any(), any(), integer(), any()) -> any().
xa_air_opt_loop_fwd(Fn, Fx, H, Ps) ->
    Blocks = al_at(Fx, 0),
    Hb = al_at(Blocks, H),
    On = xa_air_opt_loop_fresh_blk(xa_air_blk_name(Hb), "_lo", 0, al_at(Fx, 1), #{}),
    R = xa_air_opt_loop_name_vals(xa_air_blk_params(Hb), Fx, #{}, al_put(#{}, On, true)),
    Ops = xa_air_opt_loop_ren_params(xa_air_blk_params(Hb), al_car(R), nil),
    Ob = xa_air_mk_blk(
        -1,
        On,
        Ops,
        xa_air_list_to_vec(nil),
        xa_air_opt_loop_jump(['blk-ref', xa_air_blk_name(Hb), xa_air_opt_loop_param_vars(Ops, nil)]),
        nil
    ),
    xa_air_opt_rebuild_fn(
        Fn,
        xa_air_list_to_vec(
            xa_air_opt_loop_blk_list(
                Blocks,
                0,
                al_len(Blocks),
                xa_air_opt_loop_fwd_rm(Ps, Blocks, al_put(#{}, xa_air_blk_name(Hb), On), #{}),
                [Ob],
                nil
            )
        )
    ).

%% Replacement map retargeting, through `bm`, the edges of every block of `ps`.
xa_air_opt_loop_fwd_rm(Ps, Blocks, Bm, Rm) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Rm;
        false ->
            xa_air_opt_loop_fwd_rm(
                al_cdr(Ps),
                Blocks,
                Bm,
                al_put(Rm, al_car(Ps), xa_air_opt_loop_retarget(al_at(Blocks, al_car(Ps)), Bm, nil, nil))
            )
    end.

%% True when block `tgt` is reachable from worklist `wl` without passing through blocks `s1` or `s2`.
% -spec xa_air_opt_loop_reaches_p(any(), integer(), integer(), integer(), any(), any()) -> any().
xa_air_opt_loop_reaches_p(Wl, Tgt, S1, S2, Fx, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> nil;
        false ->
            B = al_car(Wl),
            case (not is_number(B)) of
                true -> xa_air_opt_loop_reaches_p(al_cdr(Wl), Tgt, S1, S2, Fx, Seen);
                false -> case (B =:= Tgt) of
                    true -> true;
                    false -> case ((B =:= S1) orelse (B =:= S2) orelse maps:is_key(B, Seen)) of
                        true -> xa_air_opt_loop_reaches_p(al_cdr(Wl), Tgt, S1, S2, Fx, Seen);
                        false -> xa_air_opt_loop_reaches_p(
                            xa_air_opt_loop_ref_ids(xa_air_opt_loop_blk_refs(al_at(al_at(Fx, 0), B)), al_at(Fx, 1), al_cdr(Wl)),
                            Tgt,
                            S1,
                            S2,
                            Fx,
                            al_put(Seen, B, true)
                        )
                    end
                end
            end
    end.

%% BCE of a loop of header `h` with the latches `ls`, rebuilt by xa-air-opt-loop-fwd: first with every latch merged
%% (the paths of one loop body), then (two latches) with each latch in turn, largest natural loop first, closing an
%% inner loop whose guard exit reaches the separated outer latch: (new-fn . header-names) or nil. `cs` lists
%% `(preds . outer-latch)` candidates; an inner loop needs at least `mn` (4) checks to pay for its per-outer-trip guard.
% -spec xa_air_opt_loop_sep_bce(any(), any(), any(), integer(), integer()) -> any().
xa_air_opt_loop_sep_bce(Cs, Fn, Fx, H, Mn) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> nil;
        false ->
            Cand = al_car(Cs),
            F1 = xa_air_opt_loop_fwd(Fn, Fx, H, al_car(Cand)),
            Fx1 = xa_air_opt_loop_fcx(F1),
            Lp = case (Fx1 =:= nil orelse Fx1 =:= []) of
                true -> nil;
                false -> xa_air_opt_loop_rec_n(H, Fx1, 128)
            end,
            Iv = case ((not (Lp =:= nil orelse Lp =:= [])) andalso is_number(al_at(Lp, 4))) of
                true -> xa_air_opt_loop_iv_x(Lp, Fx1, 2);
                false -> nil
            end,
            Ok = case (not (Iv =:= nil orelse Iv =:= [])) of
                true ->
                    case al_null(al_cdr(Cand)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_air_opt_loop_reaches_p(
                                [maps:get(al_nth(1, al_at(Iv, 7)), al_at(Fx1, 1), nil)],
                                al_cdr(Cand),
                                H,
                                al_at(Lp, 4),
                                Fx1,
                                #{}
                            )
                    end;
                false -> nil
            end,
            R = case (not al_truthy(Ok)) of
                true -> nil;
                false -> xa_air_opt_loop_bce_n(F1, Fx1, Lp, Iv, Mn)
            end,
            case (R =:= nil orelse R =:= []) of
                true -> xa_air_opt_loop_sep_bce(al_cdr(Cs), Fn, Fx, H, 4);
                false -> R
            end
    end.

%% Candidate `(preds . outer-latch)` entries of xa-air-opt-loop-sep-bce for header `h` with latches `ls`: all latches
%% merged (`outer-latch` nil), then, for two latches only, each by decreasing natural-loop size with every other pred.
% -spec xa_air_opt_loop_sep_sets(any(), any(), integer()) -> any().
xa_air_opt_loop_sep_sets(Ls, Fx, H) ->
    al_cons([Ls], case al_pairp(al_cdr(al_cdr(Ls))) of
    true -> nil;
    false ->
        Ord = xa_air_opt_loop_by_size(Ls, Fx, H, nil),
        Ps = maps:get(H, al_at(Fx, 3), nil),
        [
            al_cons(xa_air_opt_licm_outside_preds(Ps, al_put(#{}, al_nth(0, Ord), true), nil), al_nth(1, Ord)),
            al_cons(xa_air_opt_licm_outside_preds(Ps, al_put(#{}, al_nth(1, Ord), true), nil), al_nth(0, Ord))
        ]
end).

%% Latches `ls` of header `h` by decreasing natural-loop size, inserted as (latch size) into `acc`.
% -spec xa_air_opt_loop_by_size(any(), any(), integer(), any()) -> any().
xa_air_opt_loop_by_size(Ls, Fx, H, Acc) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> xa_air_opt_loop_ck_bids(Acc, nil);
        false ->
            Sz = xa_air_opt_loop_ninsts(
                maps:keys(xa_air_opt_licm_body_wl([al_car(Ls)], al_put(#{}, H, true), al_at(Fx, 3), al_at(Fx, 7))),
                al_at(Fx, 0),
                0
            ),
            xa_air_opt_loop_by_size(al_cdr(Ls), Fx, H, xa_air_opt_loop_ins_desc([al_car(Ls), Sz], Acc, nil))
    end.

%% List `ps` of (latch size) with `x` inserted before the first entry of a smaller size.
xa_air_opt_loop_ins_desc(X, Ps, Acc) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (al_nth(1, X) > al_nth(1, al_car(Ps)))) of
        true -> xa_rev_prepend(Acc, al_cons(X, Ps));
        false -> xa_air_opt_loop_ins_desc(X, al_cdr(Ps), al_cons(al_car(Ps), Acc))
    end.

%% Tries `kind` on the headers `hdrs` (inner loops first): returns (fn done real-p), or nil when no header is left.
%% BCE takes loops of up to 128 blocks and guards down the header's spine, and 'mbce only multi-latch loops (2 to 4
%% latches, xa-air-opt-loop-sep-bce); strength reduction takes the mode-1 guards, unrolling only the mode-0 ones.
xa_air_opt_loop_try(Kind, Hdrs, Fn, Fx, Done) ->
    case (Hdrs =:= nil orelse Hdrs =:= []) of
        true -> nil;
        false ->
            H = al_car(Hdrs),
            Hn = xa_air_blk_name(al_at(al_at(Fx, 0), H)),
            Bi = al_at(Fx, 1),
            Key = (al_str(Kind) ++ (":" ++ Hn)),
            Bce = ((Kind =:= bce) orelse (Kind =:= mbce)),
            Skip = case maps:is_key(Key, Done) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case al_truthy(Bce) of
                        true ->
                            (maps:is_key((Hn ++ "_lf0"), Bi) orelse maps:is_key((Hn ++ "_lve0"), Bi));
                        false -> nil
                    end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            ((Kind =:= unroll) andalso maps:is_key((Hn ++ "_lu0"), Bi))
                    end
            end,
            Ls = maps:get(H, al_at(Fx, 6), nil),
            Lp = case al_truthy(Skip) of
                true -> nil;
                false ->
                    xa_air_opt_loop_rec_n(
                        H,
                        Fx,
                        case al_truthy(Bce) of
                            true -> 128;
                            false -> 24
                        end
                    )
            end,
            Iv = case (Lp =:= nil orelse Lp =:= []) of
                true -> nil;
                false ->
                    xa_air_opt_loop_iv_x(
                        Lp,
                        Fx,
                        case al_truthy(Bce) of
                            true -> 2;
                            false -> case (Kind =:= lsr) of
                                true -> 1;
                                false -> 0
                            end
                        end
                    )
            end,
            case al_truthy(Skip) of
                true -> xa_air_opt_loop_try(Kind, al_cdr(Hdrs), Fn, Fx, al_put(Done, Key, true));
                false -> case ((Kind =:= mbce) andalso
                    (Lp =:= nil orelse Lp =:= []) andalso
                    al_pairp(al_cdr(Ls)) andalso
                    (xa_list_len(Ls) =< 4)) of
                    true -> case (H =:= 0) of
                        true -> [xa_air_opt_loop_canon_entry(Fn, Fx), Done, nil];
                        false ->
                            xa_air_opt_loop_took(
                                Kind,
                                xa_air_opt_loop_sep_bce(xa_air_opt_loop_sep_sets(Ls, Fx, H), Fn, Fx, H, 1),
                                Hdrs,
                                Fn,
                                Fx,
                                Done,
                                Key
                            )
                    end;
                    false -> case ((Iv =:= nil orelse Iv =:= []) orelse (Kind =:= mbce)) of
                        true -> xa_air_opt_loop_try(Kind, al_cdr(Hdrs), Fn, Fx, al_put(Done, Key, true));
                        false -> case (al_at(Lp, 4) =:= entry) of
                            true -> [xa_air_opt_loop_canon_entry(Fn, Fx), Done, nil];
                            false -> xa_air_opt_loop_took(Kind, xa_air_opt_loop_apply(Kind, Fn, Fx, Lp, Iv), Hdrs, Fn, Fx, Done, Key)
                        end
                    end
                end
            end
    end.

%% Outcome of xa-air-opt-loop-try for the rewrite `r` (or nil) of loop `key`: (fn done t) when it keeps SSA dominance
%% (xa-air-opt-loop-fn-ok-p), else the search goes on past the loop.
xa_air_opt_loop_took(Kind, R, Hdrs, Fn, Fx, Done, Key) ->
    case ((R =:= nil orelse R =:= []) orelse (not al_truthy(xa_air_opt_loop_fn_ok_p(al_car(R))))) of
        true -> xa_air_opt_loop_try(Kind, al_cdr(Hdrs), Fn, Fx, al_put(Done, Key, true));
        false -> [al_car(R), xa_air_opt_loop_mark(Kind, al_cdr(R), al_put(Done, Key, true)), true]
    end.

%% Runs `kind` until no loop is left, the budget is spent or the function has grown past 600 blocks: (fn done count).
% -spec xa_air_opt_loop_phase(any(), any(), any(), integer(), integer()) -> any().
xa_air_opt_loop_phase(Kind, Fn, Done, Cnt, Left) ->
    R = xa_air_opt_loop_phase_c(Kind, Fn, Done, Cnt, Left, nil),
    [al_nth(0, R), al_nth(1, R), al_nth(2, R)].

%% Function context of `fn` (xa-air-opt-loop-fcx), reusing `cache` `(fn0 . fx0)` when `fn` is still the very function
%% `fx0` was built for: a phase that rewrites nothing hands its context on, so a loop-carrying function whose loops no
%% phase transforms builds its CFG, RPO and dominator tables once instead of once per phase.
xa_air_opt_loop_fcx_c(Fn, Cache) ->
    case ((is_list(Cache) andalso Cache =/= []) andalso (al_car(Cache) =:= Fn)) of
        true -> al_cdr(Cache);
        false -> xa_air_opt_loop_fcx(Fn)
    end.

%% xa-air-opt-loop-phase threading the context cache `cache` (or nil): (fn done count cache), the returned cache
%% holding the context of the returned function when one was built for it.
% -spec xa_air_opt_loop_phase_c(any(), any(), any(), integer(), integer(), any()) -> any().
xa_air_opt_loop_phase_c(Kind, Fn, Done, Cnt, Left, Cache) ->
    Fx = case ((Left =< 0) orelse (al_len(xa_air_fn_blocks(Fn)) > 600)) of
        true -> nil;
        false -> xa_air_opt_loop_fcx_c(Fn, Cache)
    end,
    case (Fx =:= nil orelse Fx =:= []) of
        true ->
            [
                Fn,
                Done,
                Cnt,
                case ((is_list(Cache) andalso Cache =/= []) andalso (al_car(Cache) =:= Fn)) of
                    true -> Cache;
                    false -> nil
                end
            ];
        false ->
            R = xa_air_opt_loop_try(Kind, xa_air_opt_licm_headers(al_at(Fx, 4), al_at(Fx, 6), nil), Fn, Fx, Done),
            case (R =:= nil orelse R =:= []) of
                true -> [Fn, Done, Cnt, al_cons(Fn, Fx)];
                false ->
                    xa_air_opt_loop_phase_c(
                        Kind,
                        al_nth(0, R),
                        al_nth(1, R),
                        case al_truthy(al_nth(2, R)) of
                            true -> al_wrap((Cnt + 1));
                            false -> Cnt
                        end,
                        al_wrap((Left - 1)),
                        nil
                    )
            end
    end.

%% Runs nested fact propagation, BCE, 128-bit SIMD vectorization (skipped for functions marked `no-loop-vec`; every
%% target, wasm32 SIMD128 included, lowers the vector ops), multi-latch BCE (only when vectorization, whose two-latch trace and SLP forms
%% serve those loops better, rewrote nothing), strength-reduction and unrolling phases: returns (fn count). Phases share
%% one function context while none of them rewrites the function (xa-air-opt-loop-fcx-c).
xa_air_opt_loop_phases(Fn) ->
    Fx0 = xa_air_opt_loop_fcx(Fn),
    F0 = case (Fx0 =:= nil orelse Fx0 =:= []) of
        true -> Fn;
        false -> xa_air_opt_loop_prop_facts_fx(Fn, Fx0)
    end,
    P1 = xa_air_opt_loop_phase_c(
        bce,
        F0,
        #{},
        0,
        6,
        case (F0 =:= Fn) of
            true -> al_cons(Fn, Fx0);
            false -> nil
        end
    ),
    F1a = case (al_nth(2, P1) > 0) of
        true -> xa_air_opt_l_fn_core(al_nth(0, P1));
        false -> al_nth(0, P1)
    end,
    F1b = case (al_nth(2, P1) > 0) of
        true -> xa_word_l_bce_sar_fn(F1a);
        false -> F1a
    end,
    F1 = case (F1b =:= F1a) of
        true -> F1a;
        false -> xa_air_opt_l_fn_core(F1b)
    end,
    NoVec = case xa_air_opt_licm_tag_p(xa_air_fn_attrs(F1), "no-loop-vec") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_opt_licm_tag_p(xa_air_fn_attrs(F1), "opt-size")
    end,
    Pv = case al_truthy(NoVec) of
        true -> [F1, al_nth(1, P1), al_nth(2, P1)];
        false -> xa_air_opt_loop_vec_phase_all(F1, al_nth(1, P1), al_nth(2, P1), 4)
    end,
    Vd = (al_nth(2, Pv) > al_nth(2, P1)),
    F2 = case al_truthy(Vd) of
        true -> xa_air_opt_l_fn_core(al_nth(0, Pv));
        false -> al_nth(0, Pv)
    end,
    Pm = case al_truthy(Vd) of
        true -> [F2, al_nth(1, Pv), al_nth(2, Pv), nil];
        false -> xa_air_opt_loop_phase_c(mbce, F2, al_nth(1, Pv), al_nth(2, Pv), 6, al_nth(3, P1))
    end,
    F3 = case (al_nth(2, Pm) > al_nth(2, Pv)) of
        true -> xa_air_opt_l_fn_core(al_nth(0, Pm));
        false -> al_nth(0, Pm)
    end,
    P2 = xa_air_opt_loop_phase_c(lsr, F3, al_nth(1, Pm), al_nth(2, Pm), 6, al_nth(3, Pm)),
    P3 = xa_air_opt_loop_phase_c(unroll, al_nth(0, P2), al_nth(1, P2), al_nth(2, P2), 6, al_nth(3, P2)),
    [al_nth(0, P3), al_nth(2, P3)].

%% Public AIR-L loop pass: loop BCE versioning, IV strength reduction and selective unrolling on `loop-opt`
%% functions, followed by the AIR-L core cleanup and LICM. Returns the input function unchanged when nothing applies.
xa_air_opt_loop_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    Blkidx = xa_air_fn_blkidx(Fn),
    case ((Nb =< 1) orelse (Nb > 800) orelse (Blkidx =:= nil orelse Blkidx =:= [])) of
        true -> Fn;
        false -> case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
            true -> Fn;
            false -> case (not al_truthy(xa_air_opt_licm_has_retreat_p(Blocks, 0, Nb, Blkidx))) of
                true -> Fn;
                false -> case al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb)) of
                    true -> Fn;
                    false -> case al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, Nb, nil), Blocks)) of
                        true -> Fn;
                        false -> R = case (Nb > 400) of
                            true -> [Fn, 0];
                            false -> xa_air_opt_loop_phases(Fn)
                        end,
                        F1 = case (al_nth(1, R) =:= 0) of
                            true -> Fn;
                            false -> xa_word_loop_post_opt(al_nth(0, R))
                        end,
                        F2 = xa_air_opt_r3_ml_loop_fn(F1),
                        case (F2 =:= F1) of
                            true -> F1;
                            false -> xa_word_loop_post_opt(F2)
                        end
                    end
                end
            end
        end
    end.

%% Applies xa-air-opt-loop-fn to every function of an AIR-L module record.
xa_air_opt_loop_mod(Lmod) ->
    xa_air_mk_mod(
        xa_air_mod_name(Lmod),
        xa_air_mod_data(Lmod),
        xa_air_opt_loop_fns(xa_air_mod_funcs(Lmod), nil),
        xa_air_mod_attrs(Lmod)
    ).

%% Tail-recursive function-list loop backing xa-air-opt-loop-mod.
xa_air_opt_loop_fns(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_loop_fns(al_cdr(Fns), al_cons(xa_air_opt_loop_fn(al_car(Fns)), Acc))
    end.

%% Unwrap loop-invariant header params and single-predecessor block params to their canonical incoming operand (depth <= 8).
% -spec xa_air_opt_lv_mmt_unwrap_inv(any(), any(), any(), integer()) -> any().
xa_air_opt_lv_mmt_unwrap_inv(Op, Lp, Fx, D) ->
    case ((D >= 8) orelse (not al_truthy(xa_air_opt_licm_var_p(Op)))) of
        true -> Op;
        false ->
            Vn = al_nth(1, Op),
            Blocks = al_at(Fx, 0),
            Site = xa_air_opt_licm_site(Vn, al_at(Fx, 2), Blocks),
            Bid = case ((is_list(Site) andalso Site =/= []) andalso al_null(al_nth(1, Site))) of
                true -> al_nth(0, Site);
                false -> -1
            end,
            Blk = case (Bid >= 0) of
                true -> al_at(Blocks, Bid);
                false -> nil
            end,
            K = case (Blk =:= nil orelse Blk =:= []) of
                true -> -1;
                false -> xa_air_opt_loop_param_idx(xa_air_blk_params(Blk), Vn, 0)
            end,
            Preds = case (K < 0) of
                true -> nil;
                false -> maps:get(Bid, al_at(Fx, 3), nil)
            end,
            Pid = case ((Bid =:= al_at(Lp, 0)) andalso
                al_truthy(xa_air_opt_loop_inv_param_p(Vn, Lp, Fx)) andalso
                is_number(al_at(Lp, 4))) of
                true -> al_at(Lp, 4);
                false -> case ((Bid > 0) andalso (is_list(Preds) andalso Preds =/= []) andalso al_null(al_cdr(Preds))) of
                    true -> al_car(Preds);
                    false -> -1
                end
            end,
            Arg = case (Pid < 0) of
                true -> nil;
                false ->
                    xa_air_opt_lv_uniq_refs_arg(
                        xa_air_opt_loop_blk_refs(al_at(Blocks, Pid)),
                        xa_air_blk_name(Blk),
                        K,
                        nil
                    )
            end,
            case ((Arg =:= nil orelse Arg =:= []) orelse (Arg =:= many) orelse (Arg =:= Op)) of
                true -> Op;
                false -> xa_air_opt_lv_mmt_unwrap_inv(Arg, Lp, Fx, al_wrap((D + 1)))
            end
    end.

%% Whether untagged `i64` select operand `arg` matches compare operand `c` (untagged `i64` or tagged `8*x`).
xa_air_opt_lv_mmt_sel_same_p(Arg, C, Lp, Fx) ->
    case (Arg =:= C) of
        true -> true;
        false -> case ((is_list(Arg) andalso Arg =/= []) andalso
            (al_car(Arg) =:= 'imm-i') andalso
            is_number(al_nth(1, Arg)) andalso
            (C =:= ['imm-i', (8 * al_nth(1, Arg))])) of
            true -> true;
            false -> case ((xa_air_opt_loop_def_op(C, Fx) =:= "l.shl") andalso
                (xa_air_opt_loop_def_args(C, Fx) =:= [Arg, ['imm-i', 3]])) of
                true -> true;
                false -> case ((xa_air_opt_loop_def_op(Arg, Fx) =:= "l.sar") andalso
                    (al_nth(1, xa_air_opt_loop_def_args(Arg, Fx)) =:= ['imm-i', 3])) of
                    true -> Sa = al_nth(0, xa_air_opt_loop_def_args(Arg, Fx)),
                    ((Sa =:= C) orelse
                        ((xa_air_opt_loop_def_op(Sa, Fx) =:= "l.val.bits") andalso
                            (xa_air_opt_loop_def_op(C, Fx) =:= "l.val.bits") andalso
                            (xa_air_opt_lv_mmt_unwrap_inv(al_car(xa_air_opt_loop_def_args(Sa, Fx)), Lp, Fx, 0) =:= xa_air_opt_lv_mmt_unwrap_inv(al_car(xa_air_opt_loop_def_args(C, Fx)), Lp, Fx, 0))));
                    false -> case ((xa_air_opt_loop_def_op(Arg, Fx) =:= "l.select") andalso
                        (xa_air_opt_loop_def_op(C, Fx) =:= "l.val.bits")) of
                        true -> Sa_1 = xa_air_opt_loop_def_args(Arg, Fx),
                        Cv = al_car(xa_air_opt_loop_def_args(C, Fx)),
                        Ca = case (xa_air_opt_loop_def_op(Cv, Fx) =:= "l.select") of
                            true -> xa_air_opt_loop_def_args(Cv, Fx);
                            false -> nil
                        end,
                        case (xa_list_len(Sa_1) =:= 3) of
                            true ->
                                case (xa_list_len(Ca) =:= 3) of
                                    true ->
                                        case (al_nth(0, Sa_1) =:= al_nth(0, Ca)) of
                                            true ->
                                                case al_truthy(xa_air_opt_lv_mmt_val_pair_p(al_nth(1, Sa_1), al_nth(1, Ca), Lp, Fx)) of
                                                    true ->
                                                        xa_air_opt_lv_mmt_val_pair_p(al_nth(2, Sa_1), al_nth(2, Ca), Lp, Fx);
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
    end.

%% Whether untagged `i64` operand `u` represents the same value as tagged `val` operand `v`.
xa_air_opt_lv_mmt_val_pair_p(U, V, Lp, Fx) ->
    case ((xa_air_opt_loop_def_op(V, Fx) =:= "l.fix.word") andalso
        al_truthy(xa_air_opt_lv_mmt_sel_same_p(U, al_car(xa_air_opt_loop_def_args(V, Fx)), Lp, Fx))) of
        true -> true;
        false -> case ((xa_air_opt_loop_def_op(U, Fx) =:= "l.sar") andalso
            (al_nth(1, xa_air_opt_loop_def_args(U, Fx)) =:= ['imm-i', 3]) andalso
            (xa_air_opt_loop_def_op(al_nth(0, xa_air_opt_loop_def_args(U, Fx)), Fx) =:= "l.val.bits") andalso
            (xa_air_opt_lv_mmt_unwrap_inv(
                al_car(xa_air_opt_loop_def_args(al_nth(0, xa_air_opt_loop_def_args(U, Fx)), Fx)),
                Lp,
                Fx,
                0
            ) =:= xa_air_opt_lv_mmt_unwrap_inv(V, Lp, Fx, 0))) of
            true -> true;
            false -> case ((is_list(U) andalso U =/= []) andalso
                (al_car(U) =:= 'imm-i') andalso
                is_number(al_nth(1, U)) andalso
                (((xa_air_opt_loop_def_op(V, Fx) =:= "h.const") andalso
                        (al_car(xa_air_opt_loop_def_args(V, Fx)) =:= U)) orelse
                    (al_truthy(xa_air_opt_licm_var_p(V)) andalso
                        al_truthy(begin
                            Ve = maps:get(al_nth(1, V), al_at(Fx, 2), nil),
                            Rg = case (is_list(Ve) andalso Ve =/= []) of
                                true -> xa_air_opt_bw_range_fact(al_nth(2, Ve));
                                false -> nil
                            end,
                            ((is_list(Rg) andalso Rg =/= []) andalso
                                (al_car(Rg) =:= al_nth(1, U)) andalso
                                (al_cdr(Rg) =:= al_nth(1, U)))
                        end)))) of
                true -> true;
                false -> nil
            end
        end
    end.

%% Resolves `i32` operand `b` (tagged `tag-p = t` or untagged `tag-p = nil`): diamond join parameter or `l.select`
%% becomes `('mm vop A B)` (depth `d` left; integer min/max is exact in either operand order), else an i32 map leaf.
% -spec xa_air_opt_lv_mmt_i32(any(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_mmt_i32(B, D, TagP, Lp, Iv, Fx) ->
    case (not al_truthy(TagP)) of
        true ->
            Sl = xa_air_opt_lv_mmt_i32_sel(B, D, Lp, Iv, Fx),
            case (not (Sl =:= nil orelse Sl =:= [])) of
                true -> Sl;
                false -> xa_air_opt_lv_map_leaf(B, "i32", "i32-vec", 4, nil, Lp, Iv, Fx)
            end;
        false ->
            Pa = case (xa_air_opt_loop_def_op(B, Fx) =:= "l.val.bits") of
                true -> al_car(xa_air_opt_loop_def_args(B, Fx));
                false -> nil
            end,
            Hit = case ((D > 0) andalso al_truthy(xa_air_opt_licm_var_p(Pa))) of
                true -> xa_air_opt_lv_find_bparam(al_at(Lp, 2), al_at(Lp, 0), al_at(Fx, 0), al_nth(1, Pa));
                false -> nil
            end,
            Dm = case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> xa_air_opt_lv_mmt_dmd(al_car(Hit), Lp, Fx);
                false -> case ((D > 0) andalso
                    (not (Pa =:= nil orelse Pa =:= [])) andalso
                    (xa_air_opt_loop_def_op(Pa, Fx) =:= "l.select")) of
                    true -> Sa = xa_air_opt_loop_def_args(Pa, Fx),
                    Cm = case (xa_list_len(Sa) =:= 3) of
                        true -> xa_air_opt_lv_mmt_cmp(al_nth(0, Sa), Fx);
                        false -> nil
                    end,
                    case (Cm =:= nil orelse Cm =:= []) of
                        true -> nil;
                        false -> [al_nth(0, Cm), al_nth(1, Cm), al_nth(2, Cm), al_nth(1, Sa), al_nth(2, Sa)]
                    end;
                    false -> nil
                end
            end,
            case (not (Dm =:= nil orelse Dm =:= [])) of
                true -> xa_air_opt_lv_mmt_i32_dm(Dm, D, Lp, Iv, Fx);
                false -> case (not (Hit =:= nil orelse Hit =:= [])) of
                    true -> nil;
                    false -> xa_air_opt_lv_map_leaf(B, "i32", "i32-vec", 4, true, Lp, Iv, Fx)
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

