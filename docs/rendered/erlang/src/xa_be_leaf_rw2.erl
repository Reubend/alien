% [Alien pure view (erlang) | 296 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_leaf_rw_imm_p/2, xa_be_leaf_rw_dop/3, xa_be_leaf_rw_rt_sym/1, xa_be_leaf_rw_arg/2, xa_be_leaf_rw_single_entry_p/4, xa_be_leaf_rw_retype_param/3, xa_be_leaf_rw_retype_ps/3, xa_be_leaf_rw_retype_ps_acc/4, xa_be_leaf_rw_retype_dst/4, xa_be_leaf_rw_pass_closure/2, xa_be_leaf_rw_pass_step/3, xa_be_leaf_rw_pass_ps/4, xa_be_leaf_rw_all_args_in_p/3, xa_be_leaf_rw_edge_site_p/4, xa_be_leaf_rw_count_ref_args/3, xa_be_leaf_rw_edge_args_ok_p/4, xa_be_leaf_rw_edge_args_in_p/4, xa_be_leaf_rw_r4_match/3, xa_be_leaf_rw_jump_tgt/2, xa_be_leaf_rw_word_of_p/3, xa_be_leaf_rw_r4_apply/4, xa_be_leaf_rw_int_guard/2, xa_be_leaf_rw_int_guard_ns/3, xa_be_leaf_rw_int_guard_n1/5, xa_be_leaf_rw_int_guard_at/3, xa_be_leaf_rw_word_eq_p/3, xa_be_leaf_rw_type_trap_p/1, xa_be_leaf_rw_sweep/2, xa_be_leaf_rw_sweep_pass/3, xa_be_leaf_rw_all_dsts/1, xa_be_leaf_rw_all_dsts_ns/3, xa_be_leaf_rw_entry_pass_p/2, xa_be_leaf_rw_pidx/3, xa_be_leaf_rw_u64_closure/5, xa_be_leaf_rw_u64_q/6, xa_be_leaf_rw_u64_w/4, xa_be_leaf_rw_tag_uses_ok_p/2, xa_be_leaf_rw_tag_sites_ok_p/2, xa_be_leaf_rw_diamond_heads/5, xa_be_leaf_rw_collapse_all/3, xa_be_leaf_rw_collapse_q/3, xa_be_leaf_rw_closure_empty_p/2, xa_be_leaf_rw_no_val_reads_p/1, xa_be_leaf_rw_retype_all/3, xa_be_leaf_rw_r11_u64/2, xa_be_leaf_rw_cdrs/2, xa_be_leaf_rw_tag_eqs/3, xa_be_leaf_rw_site_dsts/1, xa_be_leaf_rw_site_dsts_acc/2, xa_be_leaf_rw_u64_guard/3, xa_be_leaf_rw_u64_guard_ws/4, xa_be_leaf_rw_guard_fold_keep/2, xa_be_leaf_rw_bool_closure/4, xa_be_leaf_rw_bool_q/5, xa_be_leaf_rw_truthy_sites_p/2, xa_be_leaf_rw_truthy_rewrite/2, xa_be_leaf_rw_truthy_sites/3, xa_be_leaf_rw_r11_bool/2, xa_be_leaf_rw_bool_word_canon/3, xa_be_leaf_rw_bool_sel_op_p/4, xa_be_leaf_rw_bool_sel_op_wl/5, xa_be_leaf_rw_bool_word_ok_p/4, xa_be_leaf_rw_bool_word_ok_wl/3, xa_be_leaf_rw_bool_words_rw/3, xa_be_leaf_rw_bool_word_sites/6, xa_be_leaf_rw_bool_word_sites_wl/3, xa_be_leaf_rw_bool_sel_sib_rw/6, xa_be_leaf_rw_bool_sel_sib_wl/6, xa_be_leaf_rw_bool_op_rw/5, xa_be_leaf_rw_bool_closure_ext/4, xa_be_leaf_rw_bool_q_ext/5, xa_be_leaf_rw_pending_bool/2, xa_be_leaf_rw_pending_bool_acc/3, xa_be_leaf_rw_all_entry_pass_p/2, xa_be_leaf_rw_r11_bool_joint/1, xa_be_leaf_rw_set_add/2, xa_be_leaf_rw_f64_var_p/2, xa_be_leaf_rw_find_param/2, xa_be_leaf_rw_boxes/1, xa_be_leaf_rw_boxes_ns/3, xa_be_leaf_rw_boxes_is/4, xa_be_leaf_rw_box_tail/4, xa_be_leaf_rw_f64_admit/3, xa_be_leaf_rw_f64_admit_ps/2, xa_be_leaf_rw_f64_admit_boxes/2, xa_be_leaf_rw_f64_promote/2, xa_be_leaf_rw_f64_promote_ns/3, xa_be_leaf_rw_f64_promote_is/2, xa_be_leaf_rw_f64_promote_ps/4, xa_be_leaf_rw_f64_trues/4, xa_be_leaf_rw_f64_trues_is/4, xa_be_leaf_rw_f64_true_p/3, xa_be_leaf_rw_f64_base_p/3, xa_be_leaf_rw_hdr_load_p/3, xa_be_leaf_rw_pay_load_p/3, xa_be_leaf_rw_fold_trues/3, xa_be_leaf_rw_fold_trues_ns/3, xa_be_leaf_rw_true_params/3, xa_be_leaf_rw_true_ps/4, xa_be_leaf_rw_f64_sites/6, xa_be_leaf_rw_tagword_ok_p/3, xa_be_leaf_rw_hdr_uses_ok_p/3, xa_be_leaf_rw_chain_ok_p/5, xa_be_leaf_rw_true_uses_ok_p/3, xa_be_leaf_rw_true_edge_uses_ok_p/3, xa_be_leaf_rw_true_edge_sites_p/4, xa_be_leaf_rw_refine_ok_p/4, xa_be_leaf_rw_refine_sites_p/4, xa_be_leaf_rw_f64_classify/5, xa_be_leaf_rw_f64_payload/3, xa_be_leaf_rw_f64_apply/5, xa_be_leaf_rw_f64_payloads/3, xa_be_leaf_rw_f64_payloads_is/3, xa_be_leaf_rw_prune_true_params/3, xa_be_leaf_rw_prune_tps/4, xa_be_leaf_rw_f64_del_chains/2, xa_be_leaf_rw_f64_del_pass/4, xa_be_leaf_rw_f64_chain_inst_p/3, xa_be_leaf_rw_f64_del_boxes/2, xa_be_leaf_rw_box_named/2, xa_be_leaf_rw_box_insts/3, xa_be_leaf_rw_del_insts/3, xa_be_leaf_rw_f64_retype/2, xa_be_leaf_rw_f64_tx/3, xa_be_leaf_rw_adm_sub_p/3, xa_be_leaf_rw_f64_live/2, xa_be_leaf_rw_f64_live_acc/3, xa_be_leaf_rw_boxes_gone_p/2, xa_be_leaf_rw_tag_all/3, xa_be_leaf_rw_r11_f64/1, xa_be_leaf_rw_pending_f64/2, xa_be_leaf_rw_pending_f64_acc/3, xa_be_leaf_rw_r5f/1, xa_be_leaf_rw_r5s_info/3, xa_be_leaf_rw_r5s_after/2, xa_be_leaf_rw_r5s_scan/5, xa_be_leaf_rw_r5s_immut_p/3, xa_be_leaf_rw_r5s_w_ok_p/2, xa_be_leaf_rw_sym_const/2, xa_be_leaf_rw_r5s_fold_symeq/2, xa_be_leaf_rw_r5s_fsy_w/2, xa_be_leaf_rw_r5s_fsy_c/2, xa_be_leaf_rw_r5s_fwd_sites/9, xa_be_leaf_rw_r5s_fold_tag/3, xa_be_leaf_rw_r5s_ft_a/4, xa_be_leaf_rw_r5s_ft_eq/4, xa_be_leaf_rw_r5s/2, xa_be_leaf_rw_add_blk/3, xa_be_leaf_rw_r5u64a_big/2, xa_be_leaf_rw_r5u64a_imm/1, xa_be_leaf_rw_r5u64a_uconst/2, xa_be_leaf_rw_r5u64a_sconst/2, xa_be_leaf_rw_r5u64a_fx_rng/3, xa_be_leaf_rw_r5u64a_head/2, xa_be_leaf_rw_r5u64a_cold_call/2, xa_be_leaf_rw_r5u64a_same_cold_p/3, xa_be_leaf_rw_r5u64a_defs_in_p/3, xa_be_leaf_rw_r5u64a_bdefs_ok_p/3, xa_be_leaf_rw_r5u64a_ds_in_p/3, xa_be_leaf_rw_r5u64a_ss_in_p/2, xa_be_leaf_rw_r5u64a_fblks/10, xa_be_leaf_rw_r5u64a_preds_in_p/3, xa_be_leaf_rw_r5u64a_step_nx/8, xa_be_leaf_rw_r5u64a_rsort/3, xa_be_leaf_rw_r5u64a_closed_dia_p/7, xa_be_leaf_rw_r5u64a_jpreds_ok_p/5, xa_be_leaf_rw_r5u64a_cpreds_ok_p/3, xa_be_leaf_rw_r5u64a_in_br_dia_p/3, xa_be_leaf_rw_r5u64a_any_br_pred_p/2, xa_be_leaf_rw_r5u64a_sline/5, xa_be_leaf_rw_r5u64a_sl_is/6, xa_be_leaf_rw_r5u64a_wop_p/3, xa_be_leaf_rw_r5u64a_rop_p/3, xa_be_leaf_rw_r5u64a_fixconst_p/2, xa_be_leaf_rw_r5u64a_mv_ok_p/6, xa_be_leaf_rw_r5u64a_sdiv_inst_p/4, xa_be_leaf_rw_r5u64a_sdiv_of_p/4, xa_be_leaf_rw_r5u64a_fval_ok_p/5, xa_be_leaf_rw_r5u64a_fblks_ok_p/6, xa_be_leaf_rw_r5u64a_fis_ok_p/2, xa_be_leaf_rw_r5u64a_frefs_ok_p/6, xa_be_leaf_rw_r5u64a_cmp_fb_ok_p/6, xa_be_leaf_rw_r5u64a_arith/5, xa_be_leaf_rw_r5u64a_cmp_op/2, xa_be_leaf_rw_r5u64a_cmp/4, xa_be_leaf_rw_r5u64a_grow/5, xa_be_leaf_rw_r5u64a_grow_ar/6, xa_be_leaf_rw_r5u64a_grow_ps/3, xa_be_leaf_rw_r5u64a_gp/5, xa_be_leaf_rw_r5u64a_pargs_sort/6, xa_be_leaf_rw_r5u64a_cmps/5, xa_be_leaf_rw_r5u64a_owned/3, xa_be_leaf_rw_r5u64a_own_ar/5, xa_be_leaf_rw_r5u64a_own_cmp/5, xa_be_leaf_rw_r5u64a_bref_ok_p/6, xa_be_leaf_rw_r5u64a_bargs_ok_p/6, xa_be_leaf_rw_r5u64a_term_ok_p/5, xa_be_leaf_rw_r5u64a_tops_ok_p/5, xa_be_leaf_rw_r5u64a_tag_ok_p/5, xa_be_leaf_rw_r5u64a_eq_br_ok_p/3, xa_be_leaf_rw_r5u64a_uses_ok_p/5, xa_be_leaf_rw_r5u64a_w_ok_p/5, xa_be_leaf_rw_r5u64a_or_ok_p/4, xa_be_leaf_rw_r5u64a_prune/5, xa_be_leaf_rw_r5u64a_keep/8, xa_be_leaf_rw_r5u64a_raw/4, xa_be_leaf_rw_r5u64a_apply_cmps/3, xa_be_leaf_rw_r5u64a_maybe_rebox/5, xa_be_leaf_rw_r5u64a_needs_rebox_p/4, xa_be_leaf_rw_r5u64a_subst_as/6, xa_be_leaf_rw_r5u64a_apply_ar/4, xa_be_leaf_rw_r5u64a_one_ar/3, xa_be_leaf_rw_r5u64a_one_sl/10, xa_be_leaf_rw_r5u64a_edges/3, xa_be_leaf_rw_r5u64a_eops/4, xa_be_leaf_rw_r5u64a_eargs/5, xa_be_leaf_rw_r5u64a_retype/2, xa_be_leaf_rw_r5u64a_guards/2, xa_be_leaf_rw_r5u64a_sweep/2, xa_be_leaf_rw_r5u64a_all_words/3, xa_be_leaf_rw_r5u64a_op_uses/4, xa_be_leaf_rw_r5u64a_ou_ss/3, xa_be_leaf_rw_r5u64a_bails_ok_p/1, xa_be_leaf_rw_r5u64a_bo_ns/3, xa_be_leaf_rw_r5u64a/1, xa_be_leaf_rw_ptr_closure/4, xa_be_leaf_rw_ptr_q/5, xa_be_leaf_rw_ptr_words/2, xa_be_leaf_rw_val_params_p/2, xa_be_leaf_rw_ptr_deref_p/2, xa_be_leaf_rw_untag3_p/1, xa_be_leaf_rw_ptr_free_p/2, xa_be_leaf_rw_ptr_free_ss/1, xa_be_leaf_rw_r11_ptr/2, xa_be_leaf_rw_shift_src/4, xa_be_leaf_rw_shl_src/2, xa_be_leaf_rw_sar_src/2, xa_be_leaf_rw_imm_s/1, xa_be_leaf_rw_shamt/1, xa_be_leaf_rw_src_in_p/5, xa_be_leaf_rw_r12_opnd/7, xa_be_leaf_rw_r12_round/2, xa_be_leaf_rw_i64_opnds_p/2, xa_be_leaf_rw_r12_cmp_a/2, xa_be_leaf_rw_keep_an/1, xa_be_leaf_rw_r12_set/7, xa_be_leaf_rw_r12_dopnd/3, xa_be_leaf_rw_sar_a_uses_p/4, xa_be_leaf_rw_r12_yfold/3, xa_be_leaf_rw_r12_mask/2, xa_be_leaf_rw_r12_dist/6, xa_be_leaf_rw_r12_dist_emit/10, xa_be_leaf_rw_r12_dist_mask/8, xa_be_leaf_rw_r12/2, xa_be_leaf_rw_r12_opt/3, xa_be_leaf_rw_imm8_p/1, xa_be_leaf_rw_iv8_step/1, xa_be_leaf_rw_iv8_close/5, xa_be_leaf_rw_iv8_def/4, xa_be_leaf_rw_iv8_ins/5, xa_be_leaf_rw_iv8_uses/5, xa_be_leaf_rw_iv8_targets/4, xa_be_leaf_rw_iv8_tgt_ps/4, xa_be_leaf_rw_iv8_arg/2, xa_be_leaf_rw_iv8_nth/4, xa_be_leaf_rw_iv8_ops/5, xa_be_leaf_rw_iv8_edges/4, xa_be_leaf_rw_iv8_params/2, xa_be_leaf_rw_iv8_adds/2, xa_be_leaf_rw_iv8_ops_imm/2, xa_be_leaf_rw_iv8_cons/2, xa_be_leaf_rw_r13/2, xa_be_leaf_rw_r14_close/4, xa_be_leaf_rw_r14_ins/4, xa_be_leaf_rw_r14_uses/5, xa_be_leaf_rw_r14_cmp_read_p/1, xa_be_leaf_rw_r14_set_arg/6, xa_be_leaf_rw_r14_args/8, xa_be_leaf_rw_r14_nth/4, xa_be_leaf_rw_append_insts/3, xa_be_leaf_rw_r14_raw/4, xa_be_leaf_rw_r14_fixw/2, xa_be_leaf_rw_r14_z_p/4, xa_be_leaf_rw_r14_zs_p/2, xa_be_leaf_rw_r14_m8_p/1, xa_be_leaf_rw_r14_need_an_p/3, xa_be_leaf_rw_r14_need_rs/4, xa_be_leaf_rw_r14_const/2, xa_be_leaf_rw_r14_edges/4, xa_be_leaf_rw_r14_refs/6, xa_be_leaf_rw_r14/2, xa_be_leaf_rw_r14_loop_p/3, xa_be_leaf_rw_r14_masked_p/3, xa_be_leaf_rw_r14_masked_rs/4, xa_be_leaf_rw_r14_closed_p/3, xa_be_leaf_rw_r14_edges_in_p/4]).

%% True when operand o is `(imm-i v)`.
xa_be_leaf_rw_imm_p(O, V) ->
    ((is_list(O) andalso O =/= []) andalso
        (al_car(O) =:= 'imm-i') andalso
        is_number(al_nth(1, O)) andalso
        (al_nth(1, O) == V)).

%% Instruction defining nm when its opcode is op, else nil.
xa_be_leaf_rw_dop(Ref, Nm, Op) ->
    I = case al_truthy(Nm) of
        true -> xa_be_leaf_rw_dinst(Ref, Nm);
        false -> nil
    end,
    case (al_truthy(I) andalso (xa_be_leaf_rw_op(I) =:= Op)) of
        true -> I;
        false -> nil
    end.

%% `(call.rt (sym s) args...)` symbol name of ins, or "".
xa_be_leaf_rw_rt_sym(Ins) ->
    A = xa_air_inst_args(Ins),
    case ((xa_be_leaf_rw_op(Ins) =:= "call.rt") andalso
        (is_list(A) andalso A =/= []) andalso
        al_pairp(al_car(A)) andalso
        (al_car(al_car(A)) =:= 'imm-sym')) of
        true -> al_str(al_nth(1, al_car(A)));
        false -> ""
    end.

%% Operand i of ins.
xa_be_leaf_rw_arg(Ins, I) ->
    al_nth(I, xa_air_inst_args(Ins)).

%% True when block bn has no parameters and exactly one incoming reference, from block pb slot k (calls `refs-to`,
%% which avoids an `order` scan for 0 or 1 distinct predecessor block while still scanning that predecessor's
%% terminator and matching edges, and scans `order` on multi-pred joins).
xa_be_leaf_rw_single_entry_p(Ref, Bn, Pb, K) ->
    B = xa_be_leaf_rw_blk(Ref, Bn),
    Rs = xa_be_leaf_rw_refs_to(Ref, Bn),
    case al_truthy(B) of
        true ->
            (al_null(xa_be_leaf_rb_params(B)) andalso
                (is_list(Rs) andalso Rs =/= []) andalso
                al_null(al_cdr(Rs)) andalso
                (al_nth(0, al_car(Rs)) =:= Pb) andalso
                (al_nth(1, al_car(Rs)) =:= K));
        false -> nil
    end.

%% Retype parameter pn to type ty in the function parameter list and in its defining block's parameter list.
xa_be_leaf_rw_retype_param(Ref, Pn, Ty) ->
    D = xa_be_leaf_rw_def(Ref, Pn),
    B = case al_truthy(D) of
        true -> xa_be_leaf_rw_blk(Ref, al_car(D));
        false -> nil
    end,
    R1 = case (al_truthy(B) andalso (al_car(D) =:= al_car(maps:get("order", Ref, nil)))) of
        true -> al_put(Ref, "params", xa_be_leaf_rw_retype_ps(maps:get("params", Ref, nil), Pn, Ty));
        false -> Ref
    end,
    case (B =:= nil orelse B =:= []) of
        true -> R1;
        false ->
            xa_be_leaf_rw_put_blk(
                R1,
                xa_be_leaf_rb_mk(
                    al_car(D),
                    xa_be_leaf_rw_retype_ps(xa_be_leaf_rb_params(B), Pn, Ty),
                    xa_be_leaf_rb_insts(B),
                    xa_be_leaf_rb_term(B),
                    xa_be_leaf_rb_attrs(B)
                )
            )
    end.

xa_be_leaf_rw_retype_ps(Ps, Pn, Ty) ->
    xa_be_leaf_rw_retype_ps_acc(Ps, Pn, Ty, nil).

xa_be_leaf_rw_retype_ps_acc(Ps, Pn, Ty, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(al_car(Ps)) =:= Pn) of
            true -> xa_rev_prepend(Acc, al_cons([Pn, Ty, nil], al_cdr(Ps)));
            false -> xa_be_leaf_rw_retype_ps_acc(al_cdr(Ps), Pn, Ty, al_cons(al_car(Ps), Acc))
        end
    end.

%% Retype the (single) destination nm of its defining instruction to ty, optionally replacing its operands.
xa_be_leaf_rw_retype_dst(Ref, Nm, Ty, Args) ->
    D = xa_be_leaf_rw_def(Ref, Nm),
    Ins = al_cdr(D),
    xa_be_leaf_rw_repl_inst(
        Ref,
        al_car(D),
        Ins,
        xa_air_mk_inst(
            [[Nm, Ty]],
            xa_air_inst_op(Ins),
            case (Args =:= nil orelse Args =:= []) of
                true -> xa_air_inst_args(Ins);
                false -> Args
            end,
            nil,
            xa_air_inst_src(Ins),
            xa_air_inst_attrs(Ins)
        )
    ).

%% Pass-through closure: P grows by every non-entry block parameter receiving `(var q)` with q in P on EVERY incoming
%% reference (R10's enumeration). Returns the list.
xa_be_leaf_rw_pass_closure(Ref, Pset) ->
    N = xa_be_leaf_rw_pass_step(Ref, al_cdr(maps:get("order", Ref, nil)), Pset),
    case (xa_list_len(N) =:= xa_list_len(Pset)) of
        true -> Pset;
        false -> xa_be_leaf_rw_pass_closure(Ref, N)
    end.

xa_be_leaf_rw_pass_step(Ref, Ns, Pset) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Pset;
        false ->
            B = xa_be_leaf_rw_blk(Ref, al_car(Ns)),
            Rs = xa_be_leaf_rw_refs_to(Ref, al_car(Ns)),
            xa_be_leaf_rw_pass_step(
                Ref,
                al_cdr(Ns),
                xa_be_leaf_rw_pass_ps(xa_be_leaf_rb_params(B), 0, Rs, Pset)
            )
    end.

xa_be_leaf_rw_pass_ps(Ps, J, Rs, Pset) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Pset;
        false -> case ((is_list(Rs) andalso Rs =/= []) andalso
            (not al_truthy(member(al_car(al_car(Ps)), Pset))) andalso
            al_truthy(xa_be_leaf_rw_all_args_in_p(Rs, J, Pset))) of
            true -> xa_be_leaf_rw_pass_ps(al_cdr(Ps), al_wrap((J + 1)), Rs, al_cons(al_car(al_car(Ps)), Pset));
            false -> xa_be_leaf_rw_pass_ps(al_cdr(Ps), al_wrap((J + 1)), Rs, Pset)
        end
    end.

xa_be_leaf_rw_all_args_in_p(Rs, J, Pset) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> true;
        false -> case al_truthy(begin
            A = al_nth(J, al_nth(2, al_car(Rs))),
            case al_truthy(xa_be_leaf_rw_vname(A)) of
                true ->
                    member(xa_be_leaf_rw_vname(A), Pset);
                false -> nil
            end
        end) of
            true -> xa_be_leaf_rw_all_args_in_p(al_cdr(Rs), J, Pset);
            false -> nil
        end
    end.

%% True when site s is a terminator that passes nm only as block-reference arguments into parameters in P.
xa_be_leaf_rw_edge_site_p(Ref, S, Nm, Pset) ->
    case (al_nth(1, S) =:= term) of
        true ->
            case al_truthy(xa_be_leaf_rw_edge_args_ok_p(Ref, xa_be_leaf_iv_term_refs(al_nth(2, S)), Nm, Pset)) of
                true ->
                    (xa_be_leaf_rw_count_ops(xa_air_term_args(al_nth(2, S)), Nm, 0) =:= xa_be_leaf_rw_count_ref_args(xa_be_leaf_iv_term_refs(al_nth(2, S)), Nm, 0));
                false -> nil
            end;
        false -> nil
    end.

xa_be_leaf_rw_count_ref_args(Rs, Nm, N) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> N;
        false -> xa_be_leaf_rw_count_ref_args(al_cdr(Rs), Nm, xa_be_leaf_rw_count_ops(al_nth(2, al_car(Rs)), Nm, N))
    end.

xa_be_leaf_rw_edge_args_ok_p(Ref, Rs, Nm, Pset) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_rw_edge_args_in_p(
            al_nth(2, al_car(Rs)),
            xa_be_leaf_rb_params(xa_be_leaf_rw_blk(Ref, al_nth(1, al_car(Rs)))),
            Nm,
            Pset
        )) of
            true -> xa_be_leaf_rw_edge_args_ok_p(Ref, al_cdr(Rs), Nm, Pset);
            false -> nil
        end
    end.

xa_be_leaf_rw_edge_args_in_p(As, Ps, Nm, Pset) ->
    case ((As =:= nil orelse As =:= []) orelse (Ps =:= nil orelse Ps =:= [])) of
        true -> true;
        false -> case (al_truthy(xa_be_leaf_rw_var_p(al_car(As), Nm)) andalso
            (not al_truthy(member(al_car(al_car(Ps)), Pset)))) of
            true -> nil;
            false -> xa_be_leaf_rw_edge_args_in_p(al_cdr(As), al_cdr(Ps), Nm, Pset)
        end
    end.

%% Match the R4 diamond headed by block hn on carrier name q (`(l.eq (l.and W 7) 0)` true -> F, false -> C):
%% `(F C J tt c)` or nil. F is exactly `(= x (l.sar W' 3))` + `(jump J x)`, C a cold block holding exactly
%% `(= y (call.rt rt_w1d_val_to_low_u64 q))` + `(jump J y)`, both parameterless single-entry arms, and J has exactly
%% one parameter and exactly the two predecessors F and C.
xa_be_leaf_rw_r4_match(Ref, Hn, Q) ->
    H = xa_be_leaf_rw_blk(Ref, Hn),
    Ta = case (al_truthy(H) andalso (xa_be_leaf_rw_top(H) =:= "br")) of
        true -> xa_air_term_args(xa_be_leaf_rb_term(H));
        false -> nil
    end,
    C = case al_truthy(Ta) of
        true -> xa_be_leaf_rw_vname(al_car(Ta));
        false -> nil
    end,
    Ci = xa_be_leaf_rw_dop(Ref, C, "l.eq"),
    Tt = case (al_truthy(Ci) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ci, 1), 0))) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ci, 0));
        false -> nil
    end,
    Ti = xa_be_leaf_rw_dop(Ref, Tt, "l.and"),
    W = case (al_truthy(Ti) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ti, 1), 7))) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ti, 0));
        false -> nil
    end,
    Fn = case al_truthy(Ta) of
        true -> al_nth(1, al_nth(1, Ta));
        false -> nil
    end,
    Cn = case al_truthy(Ta) of
        true -> al_nth(1, al_nth(2, Ta));
        false -> nil
    end,
    Fb = case al_truthy(Fn) of
        true -> xa_be_leaf_rw_blk(Ref, Fn);
        false -> nil
    end,
    Cb = case al_truthy(Cn) of
        true -> xa_be_leaf_rw_blk(Ref, Cn);
        false -> nil
    end,
    case (al_truthy(W) andalso
        al_truthy(xa_be_leaf_rw_word_of_p(Ref, W, Q)) andalso
        al_truthy(Fb) andalso
        al_truthy(Cb) andalso
        (not (Fn =:= Cn)) andalso
        al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Fn, Hn, 1)) andalso
        al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Cn, Hn, 2)) andalso
        al_null(al_nth(2, al_nth(1, Ta))) andalso
        al_null(al_nth(2, al_nth(2, Ta)))) of
        true ->
            Fi = xa_be_leaf_rb_insts(Fb),
            Ci2 = xa_be_leaf_rb_insts(Cb),
            Ftm = xa_be_leaf_rb_term(Fb),
            Ctm = xa_be_leaf_rb_term(Cb),
            X = case ((is_list(Fi) andalso Fi =/= []) andalso
                al_null(al_cdr(Fi)) andalso
                (xa_be_leaf_rw_op(al_car(Fi)) =:= "l.sar") andalso
                al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_car(Fi), 1), 3)) andalso
                al_truthy(xa_be_leaf_rw_word_of_p(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(al_car(Fi), 0)), Q))) of
                true -> xa_be_leaf_rw_d0(al_car(Fi));
                false -> nil
            end,
            Y = case ((is_list(Ci2) andalso Ci2 =/= []) andalso
                al_null(al_cdr(Ci2)) andalso
                al_truthy(xa_be_leaf_rw_cold_p(Cb)) andalso
                (xa_be_leaf_rw_rt_sym(al_car(Ci2)) =:= "rt_w1d_val_to_low_u64") andalso
                (xa_list_len(xa_air_inst_args(al_car(Ci2))) =:= 2) andalso
                al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(al_car(Ci2), 1), Q))) of
                true -> xa_be_leaf_rw_d0(al_car(Ci2));
                false -> nil
            end,
            Jn = xa_be_leaf_rw_jump_tgt(Ftm, X),
            Jb = case al_truthy(Jn) of
                true -> xa_be_leaf_rw_blk(Ref, Jn);
                false -> nil
            end,
            case (al_truthy(X) andalso
                al_truthy(Y) andalso
                al_truthy(Jn) andalso
                (Jn =:= xa_be_leaf_rw_jump_tgt(Ctm, Y)) andalso
                al_truthy(Jb) andalso
                (xa_list_len(xa_be_leaf_rb_params(Jb)) =:= 1) andalso
                (xa_list_len(xa_be_leaf_rw_refs_to(Ref, Jn)) =:= 2)) of
                true -> [Fn, Cn, Jn, Tt, C];
                false -> nil
            end;
        false -> nil
    end.

%% Target of `(jump J (var v))` terminator tm passing exactly v, else nil.
xa_be_leaf_rw_jump_tgt(Tm, V) ->
    Ta = xa_air_term_args(Tm),
    case (al_truthy(V) andalso
        (al_str(xa_air_term_op(Tm)) =:= "jump") andalso
        (is_list(Ta) andalso Ta =/= []) andalso
        al_pairp(al_nth(2, al_car(Ta))) andalso
        al_null(al_cdr(al_nth(2, al_car(Ta)))) andalso
        al_truthy(xa_be_leaf_rw_var_p(al_car(al_nth(2, al_car(Ta))), V))) of
        true -> al_nth(1, al_car(Ta));
        false -> nil
    end.

%% True when i64 name w is `(l.val.bits q)` (the word of carrier q; vb-m congruent through h.refine) or q itself.
xa_be_leaf_rw_word_of_p(Ref, W, Q) ->
    case (W =:= nil orelse W =:= []) of
        true -> nil;
        false -> case (W =:= Q) of
            true -> true;
            false -> I = xa_be_leaf_rw_dop(Ref, W, "l.val.bits"),
            case al_truthy(I) of true -> xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 0), Q); false -> nil end
        end
    end.

%% Apply a matched diamond `(F C J tt c)` headed by hn: J's parameter becomes the raw word `word` (operand), the head
%% becomes `(jump J)`, and both arms are deleted (the dead tag test is left to the closure sweep).
xa_be_leaf_rw_r4_apply(Ref, Hn, M, Word) ->
    Jn = al_nth(2, M),
    Jb = xa_be_leaf_rw_blk(Ref, Jn),
    Pn = al_car(al_car(xa_be_leaf_rb_params(Jb))),
    R1 = xa_be_leaf_rw_put_blk(
        Ref,
        xa_be_leaf_rb_mk(Jn, nil, xa_be_leaf_rb_insts(Jb), xa_be_leaf_rb_term(Jb), xa_be_leaf_rb_attrs(Jb))
    ),
    R2 = xa_be_leaf_rw_set_term(R1, Hn, xa_air_mk_term("jump", [['blk-ref', Jn, nil]], nil, nil)),
    R3 = xa_be_leaf_rw_rm_blks(R2, [al_nth(0, M), al_nth(1, M)]),
    xa_be_leaf_rw_log(xa_be_leaf_rw_subst(R3, Pn, Word), [r4, Hn, Jn]).

%% Match the exact `int` type guard on word w (`t = (l.and w 7)`, `(br (l.eq t 0) ok n1)`, `n1: (br (l.eq t 6) ok tr)`,
%% tr a cold block holding only `(trap (sym type))` reachable only from n1's false edge, n1 reachable only from the
%% head's false edge): `(head n1 tr t g0 g1)` or nil. The exemption's tag t may also feed R4 diamond heads.
xa_be_leaf_rw_int_guard(Ref, W) ->
    xa_be_leaf_rw_int_guard_ns(Ref, maps:get("order", Ref, nil), W).

xa_be_leaf_rw_int_guard_ns(Ref, Ns, W) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> nil;
        false ->
            M = xa_be_leaf_rw_int_guard_at(Ref, al_car(Ns), W),
            case al_truthy(M) of
                true -> M;
                false -> xa_be_leaf_rw_int_guard_ns(Ref, al_cdr(Ns), W)
            end
    end.

%% Match `n1` of an `int` type guard: either `(= g1 (l.eq tn 6))` alone, OR recomputed `w2 = (l.val.bits r); t2 = (l.and w2 7); g1 = (l.eq t2 6)`
%% congruent to `w`, all local to `n1`; returns `(g1 . extra-sweep-names)` or nil.
xa_be_leaf_rw_int_guard_n1(Ref, Nb, Nta, Tn, W) ->
    G1 = case al_truthy(Nta) of
        true -> xa_be_leaf_rw_vname(al_car(Nta));
        false -> nil
    end,
    G1i = xa_be_leaf_rw_dop(Ref, G1, "l.eq"),
    Is = xa_be_leaf_rb_insts(Nb),
    case ((G1i =:= nil orelse G1i =:= []) orelse
        (not al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(G1i, 1), 6))) orelse
        (not (xa_be_leaf_rw_nuses(Ref, G1) =:= 1))) of
        true -> nil;
        false -> case (al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(G1i, 0), Tn)) andalso (Is =:= [G1i])) of
            true -> [G1];
            false -> case ((xa_list_len(Is) =:= 3) andalso (al_nth(2, Is) =:= G1i)) of
                true -> I0 = al_nth(0, Is),
                I1 = al_nth(1, Is),
                W2 = xa_be_leaf_rw_d0(I0),
                T2 = xa_be_leaf_rw_d0(I1),
                case ((xa_be_leaf_rw_op(I0) =:= "l.val.bits") andalso
                    al_truthy(xa_be_leaf_rw_word_eq_p(Ref, W2, W)) andalso
                    (xa_be_leaf_rw_op(I1) =:= "l.and") andalso
                    al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I1, 0), W2)) andalso
                    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I1, 1), 7)) andalso
                    al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(G1i, 0), T2)) andalso
                    (xa_be_leaf_rw_nuses(Ref, W2) =:= 1) andalso
                    (xa_be_leaf_rw_nuses(Ref, T2) =:= 1)) of
                    true -> [G1 | [W2, T2]];
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

xa_be_leaf_rw_int_guard_at(Ref, Hn, W) ->
    H = xa_be_leaf_rw_blk(Ref, Hn),
    Ta = case (xa_be_leaf_rw_top(H) =:= "br") of
        true -> xa_air_term_args(xa_be_leaf_rb_term(H));
        false -> nil
    end,
    G0 = case al_truthy(Ta) of
        true -> xa_be_leaf_rw_vname(al_car(Ta));
        false -> nil
    end,
    Gi = xa_be_leaf_rw_dop(Ref, G0, "l.eq"),
    Tn = case (al_truthy(Gi) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Gi, 1), 0))) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Gi, 0));
        false -> nil
    end,
    Ti = xa_be_leaf_rw_dop(Ref, Tn, "l.and"),
    Ok = case (al_truthy(Ti) andalso
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ti, 1), 7)) andalso
        al_truthy(xa_be_leaf_rw_word_eq_p(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ti, 0)), W))) of
        true -> al_nth(1, al_nth(1, Ta));
        false -> nil
    end,
    N1 = case al_truthy(Ok) of
        true -> al_nth(1, al_nth(2, Ta));
        false -> nil
    end,
    Nb = case al_truthy(N1) of
        true -> xa_be_leaf_rw_blk(Ref, N1);
        false -> nil
    end,
    Nta = case (al_truthy(Nb) andalso (xa_be_leaf_rw_top(Nb) =:= "br")) of
        true -> xa_air_term_args(xa_be_leaf_rb_term(Nb));
        false -> nil
    end,
    M1 = case al_truthy(Nta) of
        true -> xa_be_leaf_rw_int_guard_n1(Ref, Nb, Nta, Tn, W);
        false -> nil
    end,
    Tr = case al_truthy(Nta) of
        true -> al_nth(1, al_nth(2, Nta));
        false -> nil
    end,
    Trb = case al_truthy(Tr) of
        true -> xa_be_leaf_rw_blk(Ref, Tr);
        false -> nil
    end,
    case (al_truthy(M1) andalso
        (al_nth(1, al_nth(1, Nta)) =:= Ok) andalso
        al_null(al_nth(2, al_nth(1, Ta))) andalso
        al_null(al_nth(2, al_nth(1, Nta))) andalso
        al_truthy(xa_be_leaf_rw_single_entry_p(Ref, N1, Hn, 2)) andalso
        al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Tr, N1, 2)) andalso
        al_truthy(Trb) andalso
        al_truthy(xa_be_leaf_rw_cold_p(Trb)) andalso
        al_null(xa_be_leaf_rb_insts(Trb)) andalso
        al_truthy(xa_be_leaf_rw_type_trap_p(xa_be_leaf_rb_term(Trb)))) of
        true -> [Hn, N1, Tr, Tn, G0, al_car(M1)];
        false -> nil
    end.

%% True when word names a and b are congruent (`l.val.bits` of the same val, or equal).
xa_be_leaf_rw_word_eq_p(Ref, A, B) ->
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> nil;
        false -> case (A =:= B) of
            true -> true;
            false -> Ia = xa_be_leaf_rw_dop(Ref, A, "l.val.bits"),
            Ib = xa_be_leaf_rw_dop(Ref, B, "l.val.bits"),
            case al_truthy(Ia) of
                true ->
                    case al_truthy(Ib) of
                        true ->
                            (xa_be_leaf_rw_arg(Ia, 0) =:= xa_be_leaf_rw_arg(Ib, 0));
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% True when tm is exactly `(trap (sym type))`.
xa_be_leaf_rw_type_trap_p(Tm) ->
    ((al_str(xa_air_term_op(Tm)) =:= "trap") andalso
        al_pairp(xa_air_term_args(Tm)) andalso
        al_null(al_cdr(xa_air_term_args(Tm))) andalso
        (xa_air_v_trap_kind_norm(al_car(xa_air_term_args(Tm))) =:= "type")).

%% Delete, to a fixpoint, every pure instruction among names ns that became dead.
xa_be_leaf_rw_sweep(Ref, Ns) ->
    R = xa_be_leaf_rw_sweep_pass(Ref, Ns, nil),
    case al_truthy(al_cdr(R)) of
        true -> xa_be_leaf_rw_sweep(al_car(R), Ns);
        false -> al_car(R)
    end.

xa_be_leaf_rw_sweep_pass(Ref, Ns, Chg) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> al_cons(Ref, Chg);
        false ->
            I = xa_be_leaf_rw_dinst(Ref, al_car(Ns)),
            case (al_truthy(I) andalso
                al_truthy(xa_be_leaf_rw_pure_p(I)) andalso
                al_truthy(xa_be_leaf_rw_all_dead_p(Ref, xa_be_x64_leaf_names(xa_air_inst_dsts(I), nil)))) of
                true -> xa_be_leaf_rw_sweep_pass(xa_be_leaf_rw_del_def(Ref, al_car(Ns), r10), al_cdr(Ns), true);
                false -> xa_be_leaf_rw_sweep_pass(Ref, al_cdr(Ns), Chg)
            end
    end.

%% Every SSA name defined by an instruction in ref.
xa_be_leaf_rw_all_dsts(Ref) ->
    xa_be_leaf_rw_all_dsts_ns(Ref, maps:get("order", Ref, nil), nil).

xa_be_leaf_rw_all_dsts_ns(Ref, Ns, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Acc;
        false ->
            xa_be_leaf_rw_all_dsts_ns(
                Ref,
                al_cdr(Ns),
                xa_be_leaf_rw_blk_dsts(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Ns))), Acc)
            )
    end.

%% True when every incoming reference to the entry block (a self-tail backedge) passes `(var pn)` at position j.
xa_be_leaf_rw_entry_pass_p(Ref, Pn) ->
    En = al_car(maps:get("order", Ref, nil)),
    J = xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(Ref, En)), Pn, 0),
    case al_truthy(J) of
        true ->
            xa_be_leaf_rw_all_args_in_p(xa_be_leaf_rw_refs_to(Ref, En), J, [Pn]);
        false -> nil
    end.

xa_be_leaf_rw_pidx(Ps, Pn, I) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Ps)) =:= Pn) of
            true -> I;
            false -> xa_be_leaf_rw_pidx(al_cdr(Ps), Pn, al_wrap((I + 1)))
        end
    end.

%% Classify the use closure of a `raw-u64-mod` carrier set P (Section 3.4 admission rule): each q in P is read only by
%% `l.val.bits` words, the cold `rt_w1d_val_to_low_u64` arm of an R4 diamond, and edge arguments into P; each word
%% only by its tag `l.and w 7` or an R4 fast-arm `l.sar w 3`; each tag only by `l.eq t 0` / `l.eq t 6`. Returns
%% `(words tags)` or 'fail.
xa_be_leaf_rw_u64_closure(Ref, Pset, Qs, Ws, Ts) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> [Ws, Ts];
        false ->
            R = xa_be_leaf_rw_u64_q(Ref, Pset, al_car(Qs), xa_be_leaf_rw_sites(Ref, al_car(Qs)), Ws, Ts),
            case (R =:= fail) of
                true -> fail;
                false -> xa_be_leaf_rw_u64_closure(Ref, Pset, al_cdr(Qs), al_nth(0, R), al_nth(1, R))
            end
    end.

xa_be_leaf_rw_u64_q(Ref, Pset, Q, Ss, Ws, Ts) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> [Ws, Ts];
        false ->
            S = al_car(Ss),
            Ins = al_nth(2, S),
            Op = case (al_nth(1, S) =:= inst) of
                true -> xa_be_leaf_rw_op(Ins);
                false -> ""
            end,
            case al_truthy(xa_be_leaf_rw_edge_site_p(Ref, S, Q, Pset)) of
                true -> xa_be_leaf_rw_u64_q(Ref, Pset, Q, al_cdr(Ss), Ws, Ts);
                false -> case ((Op =:= "call.rt") andalso (xa_be_leaf_rw_rt_sym(Ins) =:= "rt_w1d_val_to_low_u64")) of
                    true -> xa_be_leaf_rw_u64_q(Ref, Pset, Q, al_cdr(Ss), Ws, Ts);
                    false -> case (Op =:= "l.val.bits") of
                        true -> Tr = xa_be_leaf_rw_u64_w(Ref, xa_be_leaf_rw_d0(Ins), xa_be_leaf_rw_sites(Ref, xa_be_leaf_rw_d0(Ins)), Ts),
                        case (Tr =:= fail) of
                            true -> fail;
                            false -> xa_be_leaf_rw_u64_q(Ref, Pset, Q, al_cdr(Ss), al_cons(al_cons(Q, xa_be_leaf_rw_d0(Ins)), Ws), Tr)
                        end;
                        false -> fail
                    end
                end
            end
    end.

xa_be_leaf_rw_u64_w(Ref, W, Ss, Ts) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Ts;
        false ->
            Ins = al_nth(2, al_car(Ss)),
            Op = case (al_nth(1, al_car(Ss)) =:= inst) of
                true -> xa_be_leaf_rw_op(Ins);
                false -> ""
            end,
            case ((Op =:= "l.and") andalso
                al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Ins, 0), W)) andalso
                al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ins, 1), 7)) andalso
                al_truthy(xa_be_leaf_rw_tag_uses_ok_p(Ref, xa_be_leaf_rw_d0(Ins)))) of
                true -> xa_be_leaf_rw_u64_w(Ref, W, al_cdr(Ss), al_cons(xa_be_leaf_rw_d0(Ins), Ts));
                false -> case ((Op =:= "l.sar") andalso
                    al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Ins, 0), W)) andalso
                    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ins, 1), 3))) of
                    true -> xa_be_leaf_rw_u64_w(Ref, W, al_cdr(Ss), Ts);
                    false -> fail
                end
            end
    end.

xa_be_leaf_rw_tag_uses_ok_p(Ref, Tn) ->
    xa_be_leaf_rw_tag_sites_ok_p(xa_be_leaf_rw_sites(Ref, Tn), Tn).

xa_be_leaf_rw_tag_sites_ok_p(Ss, Tn) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case al_truthy(begin
            I = al_nth(2, al_car(Ss)),
            case (al_nth(1, al_car(Ss)) =:= inst) of
                true ->
                    case (xa_be_leaf_rw_op(I) =:= "l.eq") of
                        true ->
                            case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 0), Tn)) of
                                true ->
                                    case xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 1), 0) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 1), 6)
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> xa_be_leaf_rw_tag_sites_ok_p(al_cdr(Ss), Tn);
            false -> nil
        end
    end.

%% Heads of R4 diamonds on carrier q: blocks whose `br` condition is `(l.eq t 0)` over a tag of a word of q, except the
%% entry-guard head g0name.
xa_be_leaf_rw_diamond_heads(Ref, Q, Ns, G0name, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = xa_be_leaf_rw_blk(Ref, al_car(Ns)),
            Ta = case (xa_be_leaf_rw_top(B) =:= "br") of
                true -> xa_air_term_args(xa_be_leaf_rb_term(B));
                false -> nil
            end,
            C = case al_truthy(Ta) of
                true -> xa_be_leaf_rw_vname(al_car(Ta));
                false -> nil
            end,
            Ci = xa_be_leaf_rw_dop(Ref, C, "l.eq"),
            Ti = case (al_truthy(Ci) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ci, 1), 0))) of
                true -> xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ci, 0)), "l.and");
                false -> nil
            end,
            Hit = case al_truthy(Ti) of
                true ->
                    case (not (C =:= G0name)) of
                        true ->
                            xa_be_leaf_rw_word_of_p(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ti, 0)), Q);
                        false -> nil
                    end;
                false -> nil
            end,
            xa_be_leaf_rw_diamond_heads(
                Ref,
                Q,
                al_cdr(Ns),
                G0name,
                case al_truthy(Hit) of
                    true -> al_cons(al_car(Ns), Acc);
                    false -> Acc
                end
            )
    end.

%% Collapse every R4 diamond on each carrier of qs (each re-matched on the current ref); 'fail when a head does not
%% match exactly.
xa_be_leaf_rw_collapse_all(Ref, Qs, G0name) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> Ref;
        false ->
            R = xa_be_leaf_rw_collapse_q(
                Ref,
                al_car(Qs),
                xa_be_leaf_rw_diamond_heads(Ref, al_car(Qs), maps:get("order", Ref, nil), G0name, nil)
            ),
            case (R =:= fail) of
                true -> fail;
                false -> xa_be_leaf_rw_collapse_all(R, al_cdr(Qs), G0name)
            end
    end.

xa_be_leaf_rw_collapse_q(Ref, Q, Heads) ->
    case (Heads =:= nil orelse Heads =:= []) of
        true -> Ref;
        false ->
            M = xa_be_leaf_rw_r4_match(Ref, al_car(Heads), Q),
            case (M =:= nil orelse M =:= []) of
                true -> fail;
                false -> xa_be_leaf_rw_collapse_q(xa_be_leaf_rw_r4_apply(Ref, al_car(Heads), M, [var, Q]), Q, al_cdr(Heads))
            end
    end.

%% True when no carrier of qs keeps an `l.val.bits`, `h.refine`, or `call.rt` read (empty old-val closure).
xa_be_leaf_rw_closure_empty_p(Ref, Qs) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_rw_no_val_reads_p(xa_be_leaf_rw_sites(Ref, al_car(Qs)))) of
            true -> xa_be_leaf_rw_closure_empty_p(Ref, al_cdr(Qs));
            false -> nil
        end
    end.

xa_be_leaf_rw_no_val_reads_p(Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case ((al_nth(1, al_car(Ss)) =:= inst) andalso
            al_truthy(xa_be_x64_leaf_in_p(
                xa_be_leaf_rw_op(al_nth(2, al_car(Ss))),
                ["l.val.bits", "h.refine", "call.rt", "l.store", "l.storex", "l.load", "l.loadx"]
            ))) of
            true -> nil;
            false -> xa_be_leaf_rw_no_val_reads_p(al_cdr(Ss))
        end
    end.

%% Retype every name of qs (block or function parameters) to ty.
xa_be_leaf_rw_retype_all(Ref, Qs, Ty) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> Ref;
        false -> xa_be_leaf_rw_retype_all(xa_be_leaf_rw_retype_param(Ref, al_car(Qs), Ty), al_cdr(Qs), Ty)
    end.

%% (R11) `raw-u64-mod` carrier transaction for C `u64` / `i64` / `int` parameter pn: retype the parameter and every
%% pass-through parameter carrying it to `i64`, fold its exempt `int` entry guard to `jump ok`, collapse every R4
%% diamond, and require the old-val use closure to be empty afterwards; 'fail otherwise (the parameter then keeps its
%% tagged fallback tag).
xa_be_leaf_rw_r11_u64(Ref, Pn) ->
    Tg = maps:get(Pn, maps:get("tags", Ref, nil), nil),
    Pset = case (((Tg =:= "tagged-60-unsigned") orelse (Tg =:= "tagged-61-signed")) andalso
        al_truthy(xa_be_leaf_rw_entry_pass_p(Ref, Pn))) of
        true -> xa_be_leaf_rw_pass_closure(Ref, [Pn]);
        false -> nil
    end,
    Cl = case al_truthy(Pset) of
        true -> xa_be_leaf_rw_u64_closure(Ref, Pset, Pset, nil, nil);
        false -> fail
    end,
    G = case (Cl =:= fail) of
        true -> nil;
        false -> xa_be_leaf_rw_u64_guard(Ref, Pn, al_nth(0, Cl))
    end,
    case ((Cl =:= fail) orelse (G =:= fail)) of
        true -> fail;
        false ->
            R1 = case (G =:= nil orelse G =:= []) of
                true -> Ref;
                false -> xa_be_leaf_rw_guard_fold_keep(Ref, G)
            end,
            R2 = xa_be_leaf_rw_collapse_all(
                R1,
                Pset,
                case al_truthy(G) of
                    true -> al_nth(4, G);
                    false -> nil
                end
            ),
            R3 = case (R2 =:= fail) of
                true -> fail;
                false ->
                    xa_be_leaf_rw_sweep(
                        R2,
                        xa_append_fast(
                            xa_be_leaf_rw_tag_eqs(Ref, al_nth(1, Cl), nil),
                            xa_append_fast(al_nth(1, Cl), xa_be_leaf_rw_cdrs(al_nth(0, Cl), nil))
                        )
                    )
            end,
            R4 = case (R3 =:= fail) of
                true -> fail;
                false -> xa_be_leaf_rw_retype_all(R3, Pset, "i64")
            end,
            case ((R4 =:= fail) orelse (not al_truthy(xa_be_leaf_rw_closure_empty_p(R4, Pset)))) of
                true -> fail;
                false ->
                    xa_be_leaf_rw_dirty(
                        xa_be_leaf_rw_log(
                            al_put(R4, "tags", al_put(maps:get("tags", R4, nil), Pn, "raw-u64-mod")),
                            [r11, Pn, "raw-u64-mod"]
                        )
                    )
            end
    end.

xa_be_leaf_rw_cdrs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_be_leaf_rw_cdrs(al_cdr(Xs), al_cons(al_cdr(al_car(Xs)), Acc))
    end.

%% Destinations of the `(l.eq t k)` tests of tags ts (the transaction's own head/guard compares).
xa_be_leaf_rw_tag_eqs(Ref, Ts, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Acc;
        false ->
            xa_be_leaf_rw_tag_eqs(
                Ref,
                al_cdr(Ts),
                xa_append_fast(xa_be_leaf_rw_site_dsts(xa_be_leaf_rw_sites(Ref, al_car(Ts))), Acc)
            )
    end.

xa_be_leaf_rw_site_dsts(Ss) ->
    xa_be_leaf_rw_site_dsts_acc(Ss, nil).

xa_be_leaf_rw_site_dsts_acc(Ss, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_nth(1, al_car(Ss)) =:= inst) of
            true -> xa_be_leaf_rw_site_dsts_acc(al_cdr(Ss), al_cons(xa_be_leaf_rw_d0(al_nth(2, al_car(Ss))), Acc));
            false -> xa_be_leaf_rw_site_dsts_acc(al_cdr(Ss), Acc)
        end
    end.

%% The exempt `int` entry guard of parameter pn among its words (at most one; nil when absent; 'fail when a word's
%% tag test is a guard of any other shape, e.g. a narrow `(a i64)` tag-0-only guard).
xa_be_leaf_rw_u64_guard(Ref, Pn, Ws) ->
    xa_be_leaf_rw_u64_guard_ws(Ref, Pn, Ws, nil).

xa_be_leaf_rw_u64_guard_ws(Ref, Pn, Ws, Found) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> Found;
        false ->
            G = case (al_car(al_car(Ws)) =:= Pn) of
                true -> xa_be_leaf_rw_int_guard(Ref, al_cdr(al_car(Ws)));
                false -> nil
            end,
            case (al_truthy(G) andalso al_truthy(Found) andalso (not (al_nth(0, G) =:= al_nth(0, Found)))) of
                true -> fail;
                false -> xa_be_leaf_rw_u64_guard_ws(
                    Ref,
                    Pn,
                    al_cdr(Ws),
                    case al_truthy(G) of
                        true -> G;
                        false -> Found
                    end
                )
            end
    end.

%% Fold an exempt guard (idempotent if already folded) but keep its tag value when an R4 diamond head still reads it.
xa_be_leaf_rw_guard_fold_keep(Ref, G) ->
    H = xa_be_leaf_rw_blk(Ref, al_nth(0, G)),
    case ((H =:= nil orelse H =:= []) orelse (not (xa_be_leaf_rw_top(H) =:= "br"))) of
        true -> Ref;
        false ->
            Ok = al_nth(1, xa_air_term_args(xa_be_leaf_rb_term(H))),
            R1 = xa_be_leaf_rw_set_term(Ref, al_nth(0, G), xa_air_mk_term("jump", [Ok], nil, nil)),
            xa_be_leaf_rw_log(
                xa_be_leaf_rw_sweep(xa_be_leaf_rw_prune(R1), [al_nth(4, G), al_nth(3, G)]),
                [guard, al_nth(0, G)]
            )
    end.

%% Classify the `raw-bool` closure of carrier set P: each q read only by truthiness words (`l.val.bits` whose only
%% reads are `(l.eq w 7)` / `(l.ne w 7)`), edge arguments into P, and `ret`. Returns the word names or 'fail.
xa_be_leaf_rw_bool_closure(Ref, Pset, Qs, Acc) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> Acc;
        false ->
            R = xa_be_leaf_rw_bool_q(Ref, Pset, al_car(Qs), xa_be_leaf_rw_sites(Ref, al_car(Qs)), Acc),
            case (R =:= fail) of
                true -> fail;
                false -> xa_be_leaf_rw_bool_closure(Ref, Pset, al_cdr(Qs), R)
            end
    end.

xa_be_leaf_rw_bool_q(Ref, Pset, Q, Ss, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Acc;
        false ->
            S = al_car(Ss),
            Ins = al_nth(2, S),
            case al_truthy(xa_be_leaf_rw_edge_site_p(Ref, S, Q, Pset)) of
                true -> xa_be_leaf_rw_bool_q(Ref, Pset, Q, al_cdr(Ss), Acc);
                false -> case ((al_nth(1, S) =:= term) andalso (al_str(xa_air_term_op(Ins)) =:= "ret")) of
                    true -> xa_be_leaf_rw_bool_q(Ref, Pset, Q, al_cdr(Ss), Acc);
                    false -> case ((al_nth(1, S) =:= inst) andalso
                        (xa_be_leaf_rw_op(Ins) =:= "l.val.bits") andalso
                        al_truthy(xa_be_leaf_rw_truthy_sites_p(xa_be_leaf_rw_sites(Ref, xa_be_leaf_rw_d0(Ins)), xa_be_leaf_rw_d0(Ins)))) of
                        true -> xa_be_leaf_rw_bool_q(Ref, Pset, Q, al_cdr(Ss), al_cons(al_cons(Q, xa_be_leaf_rw_d0(Ins)), Acc));
                        false -> fail
                    end
                end
            end
    end.

xa_be_leaf_rw_truthy_sites_p(Ss, W) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case al_truthy(begin
            I = al_nth(2, al_car(Ss)),
            case (al_nth(1, al_car(Ss)) =:= inst) of
                true ->
                    case ((xa_be_leaf_rw_op(I) =:= "l.eq") orelse (xa_be_leaf_rw_op(I) =:= "l.ne")) of
                        true ->
                            case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 0), W)) of
                                true ->
                                    xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 1), 7);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> xa_be_leaf_rw_truthy_sites_p(al_cdr(Ss), W);
            false -> nil
        end
    end.

%% Rewrite every truthiness test `(l.eq|l.ne (l.val.bits v) 7)` of the words ws to `(l.eq|l.ne vb 0)` and delete the
%% words (R7 consumers).
xa_be_leaf_rw_truthy_rewrite(Ref, Ws) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> Ref;
        false ->
            Q = al_car(al_car(Ws)),
            W = al_cdr(al_car(Ws)),
            R1 = xa_be_leaf_rw_truthy_sites(Ref, xa_be_leaf_rw_sites(Ref, W), Q),
            xa_be_leaf_rw_truthy_rewrite(xa_be_leaf_rw_del_def(R1, W, r7), al_cdr(Ws))
    end.

xa_be_leaf_rw_truthy_sites(Ref, Ss, Q) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Ref;
        false ->
            I = al_nth(2, al_car(Ss)),
            Ni = xa_air_mk_inst(
                xa_air_inst_dsts(I),
                xa_air_inst_op(I),
                [[var, Q], ['imm-i', 0]],
                xa_air_inst_facts(I),
                xa_air_inst_src(I),
                xa_air_inst_attrs(I)
            ),
            xa_be_leaf_rw_truthy_sites(
                xa_be_leaf_rw_repl_inst(Ref, al_nth(0, al_car(Ss)), I, Ni),
                al_cdr(Ss),
                Q
            )
    end.

%% (R11) `raw-bool` carrier transaction for C `bool` parameter pn: the closure is exactly the R7 consumers
%% (truthiness tests, pass-through parameters, `ret`), rewritten in the same transaction; the carrier becomes `i64`
%% (sort `val-bool`).
xa_be_leaf_rw_r11_bool(Ref, Pn) ->
    Tg = maps:get(Pn, maps:get("tags", Ref, nil), nil),
    Pset = case ((Tg =:= "val-bool-pending") andalso al_truthy(xa_be_leaf_rw_entry_pass_p(Ref, Pn))) of
        true -> xa_be_leaf_rw_pass_closure(Ref, [Pn]);
        false -> nil
    end,
    Ws = case al_truthy(Pset) of
        true -> xa_be_leaf_rw_bool_closure(Ref, Pset, Pset, nil);
        false -> fail
    end,
    case (Ws =:= fail) of
        true -> fail;
        false ->
            R1 = xa_be_leaf_rw_retype_all(xa_be_leaf_rw_truthy_rewrite(Ref, Ws), Pset, "i64"),
            case (not al_truthy(xa_be_leaf_rw_closure_empty_p(R1, Pset))) of
                true -> fail;
                false ->
                    xa_be_leaf_rw_dirty(
                        xa_be_leaf_rw_log(
                            al_put(al_put(R1, "tags", al_put(maps:get("tags", R1, nil), Pn, "raw-bool")), "vb", xa_be_leaf_rw_set_add(maps:get("vb", R1, nil), Pset)),
                            [r11, Pn, "raw-bool"]
                        )
                    )
            end
    end.

%% Canonical operand for a `val-bool` word w = `(l.val.bits v)` when v is in pset or a `t`/`nil` constant, else nil.
xa_be_leaf_rw_bool_word_canon(Ref, Pset, O) ->
    Wn = xa_be_leaf_rw_vname(O),
    Wi = case al_truthy(Wn) of
        true -> xa_be_leaf_rw_dop(Ref, Wn, "l.val.bits");
        false -> nil
    end,
    Vn = case al_truthy(Wi) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Wi, 0));
        false -> nil
    end,
    case (Vn =:= nil orelse Vn =:= []) of
        true -> nil;
        false -> case al_truthy(member(Vn, Pset)) of
            true -> [var, Vn];
            false -> xa_be_leaf_rw_bool_const(Ref, Vn)
        end
    end.

%% True when every read of `l.val.bits` word w is a truthiness test `(l.eq|l.ne w 7)` (either order) OR a boolean
%% equality `(l.eq|l.ne w w2)` where w2 is also `(l.val.bits v2)` of a `val-bool` in pset or `h.const t`/`nil`.
%% True when operand `o` is a valid `val-bool` word operand for `l.select`: `w`, `nil`=7, `t`=15, a `bool-word-canon`,
%% or (recursively up to depth 3) a single-use `i64` `l.select` of two valid `val-bool` word operands (tail-recursive
%% worklist; single-use guarantees the sibling producer can be rewritten in place to `{0, 1}` with zero external users).
xa_be_leaf_rw_bool_sel_op_p(Ref, Pset, O, W) ->
    xa_be_leaf_rw_bool_sel_op_wl(Ref, Pset, W, [al_cons(O, 3)], #{}).

xa_be_leaf_rw_bool_sel_op_wl(Ref, Pset, W, Wl, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false ->
            O = al_car(al_car(Wl)),
            Depth = al_cdr(al_car(Wl)),
            Rest = al_cdr(Wl),
            case (al_truthy(xa_be_leaf_rw_var_p(O, W)) orelse
                al_truthy(xa_be_leaf_rw_imm_p(O, 7)) orelse
                al_truthy(xa_be_leaf_rw_imm_p(O, 15)) orelse
                (not al_null(xa_be_leaf_rw_bool_word_canon(Ref, Pset, O)))) of
                true -> xa_be_leaf_rw_bool_sel_op_wl(Ref, Pset, W, Rest, Seen);
                false -> case (Depth =< 0) of
                    true -> nil;
                    false -> Sn = xa_be_leaf_rw_vname(O),
                    Si = case (al_truthy(Sn) andalso (not maps:is_key(Sn, Seen)) andalso (xa_be_leaf_rw_nuses(Ref, Sn) =:= 1)) of
                        true -> xa_be_leaf_rw_dop(Ref, Sn, "l.select");
                        false -> nil
                    end,
                    case (al_truthy(Si) andalso
                        (xa_be_leaf_rw_dty(Si) =:= "i64") andalso
                        (not al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Si, 0), W)))) of
                        true ->
                            D1 = al_wrap((Depth - 1)),
                            xa_be_leaf_rw_bool_sel_op_wl(
                                Ref,
                                Pset,
                                W,
                                [al_cons(xa_be_leaf_rw_arg(Si, 1), D1) | al_cons(al_cons(xa_be_leaf_rw_arg(Si, 2), D1), Rest)],
                                al_put(Seen, Sn, true)
                            );
                        false -> nil
                    end
                end
            end
    end.

%% True when every site of `val-bool` word `w` is a truthiness/bool-eq comparison or a `l.select` of `val-bool` words
%% whose own uses recursively satisfy this predicate (bounded depth, tail-recursive worklist).
xa_be_leaf_rw_bool_word_ok_p(Ref, Pset, Ss, W) ->
    xa_be_leaf_rw_bool_word_ok_wl(Ref, Pset, [[Ss, W, 4]]).

xa_be_leaf_rw_bool_word_ok_wl(Ref, Pset, Wl) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false ->
            Item = al_car(Wl),
            Ss = al_nth(0, Item),
            W = al_nth(1, Item),
            Depth = al_nth(2, Item),
            Rest = al_cdr(Wl),
            case (Ss =:= nil orelse Ss =:= []) of
                true -> xa_be_leaf_rw_bool_word_ok_wl(Ref, Pset, Rest);
                false -> case (Depth < 0) of
                    true -> nil;
                    false -> I = al_nth(2, al_car(Ss)),
                    Op = case (al_nth(1, al_car(Ss)) =:= inst) of
                        true -> xa_be_leaf_rw_op(I);
                        false -> ""
                    end,
                    As = case (al_nth(1, al_car(Ss)) =:= inst) of
                        true -> xa_air_inst_args(I);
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
                    A2 = case ((is_list(As) andalso As =/= []) andalso
                        al_pairp(al_cdr(As)) andalso
                        al_pairp(al_cdr(al_cdr(As)))) of
                        true -> al_nth(2, As);
                        false -> nil
                    end,
                    Tail = al_cons([al_cdr(Ss), W, Depth], Rest),
                    case (((Op =:= "l.eq") orelse (Op =:= "l.ne")) andalso
                        ((al_truthy(xa_be_leaf_rw_var_p(A0, W)) andalso
                                (al_truthy(xa_be_leaf_rw_imm_p(A1, 7)) orelse
                                    al_truthy(xa_be_leaf_rw_imm_p(A1, 15)) orelse
                                    (not al_null(xa_be_leaf_rw_bool_word_canon(Ref, Pset, A1))))) orelse
                            (al_truthy(xa_be_leaf_rw_var_p(A1, W)) andalso
                                (al_truthy(xa_be_leaf_rw_imm_p(A0, 7)) orelse
                                    al_truthy(xa_be_leaf_rw_imm_p(A0, 15)) orelse
                                    (not al_null(xa_be_leaf_rw_bool_word_canon(Ref, Pset, A0))))))) of
                        true -> xa_be_leaf_rw_bool_word_ok_wl(Ref, Pset, Tail);
                        false -> case ((Op =:= "l.select") andalso
                            (xa_be_leaf_rw_dty(I) =:= "i64") andalso
                            (not al_truthy(xa_be_leaf_rw_var_p(A0, W))) andalso
                            al_truthy(xa_be_leaf_rw_bool_sel_op_p(Ref, Pset, A1, W)) andalso
                            al_truthy(xa_be_leaf_rw_bool_sel_op_p(Ref, Pset, A2, W))) of
                            true -> D = xa_be_leaf_rw_d0(I),
                            xa_be_leaf_rw_bool_word_ok_wl(
                                Ref,
                                Pset,
                                al_cons([xa_be_leaf_rw_sites(Ref, D), D, al_wrap((Depth - 1))], Tail)
                            );
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Rewrite every truthiness, bool-eq, or `l.select` read of words ws (`(q . w)`) to canonical `{0, 1}` words and delete
%% the `l.val.bits` words (R7/R7b consumers).
xa_be_leaf_rw_bool_words_rw(Ref, Pset, Ws) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> Ref;
        false ->
            Q = al_car(al_car(Ws)),
            W = al_cdr(al_car(Ws)),
            R1 = xa_be_leaf_rw_bool_word_sites(Ref, Pset, xa_be_leaf_rw_sites(Ref, W), Q, W, 4),
            xa_be_leaf_rw_bool_words_rw(xa_be_leaf_rw_del_def(R1, W, r7), Pset, al_cdr(Ws))
    end.

xa_be_leaf_rw_bool_word_sites(Ref, Pset, Ss, Q, W, Depth) ->
    xa_be_leaf_rw_bool_word_sites_wl(Ref, Pset, [[Ss, Q, W, Depth]]).

xa_be_leaf_rw_bool_word_sites_wl(Ref, Pset, Wl) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Ref;
        false ->
            Item = al_car(Wl),
            Ss = al_nth(0, Item),
            Q = al_nth(1, Item),
            W = al_nth(2, Item),
            Depth = al_nth(3, Item),
            Rest = al_cdr(Wl),
            case ((Ss =:= nil orelse Ss =:= []) orelse (Depth < 0)) of
                true -> xa_be_leaf_rw_bool_word_sites_wl(Ref, Pset, Rest);
                false ->
                    Bn = al_nth(0, al_car(Ss)),
                    I = al_nth(2, al_car(Ss)),
                    Op = xa_be_leaf_rw_op(I),
                    Tail = al_cons([al_cdr(Ss), Q, W, Depth], Rest),
                    case (Op =:= "l.select") of
                        true ->
                            D = xa_be_leaf_rw_d0(I),
                            Ci = xa_be_leaf_rw_dinst(Ref, D),
                            A0 = xa_be_leaf_rw_arg(Ci, 0),
                            A1 = xa_be_leaf_rw_arg(Ci, 1),
                            A2 = xa_be_leaf_rw_arg(Ci, 2),
                            R0 = xa_be_leaf_rw_bool_sel_sib_rw(Ref, Pset, A1, Q, W, 3),
                            R0b = xa_be_leaf_rw_bool_sel_sib_rw(R0, Pset, A2, Q, W, 3),
                            Na1 = xa_be_leaf_rw_bool_op_rw(R0b, Pset, A1, Q, W),
                            Na2 = xa_be_leaf_rw_bool_op_rw(R0b, Pset, A2, Q, W),
                            Ni = xa_air_mk_inst(
                                xa_air_inst_dsts(Ci),
                                xa_air_inst_op(Ci),
                                [A0, Na1, Na2],
                                xa_air_inst_facts(Ci),
                                xa_air_inst_src(Ci),
                                xa_air_inst_attrs(Ci)
                            ),
                            R1 = xa_be_leaf_rw_repl_inst(R0b, Bn, Ci, Ni),
                            xa_be_leaf_rw_bool_word_sites_wl(
                                R1,
                                Pset,
                                al_cons([xa_be_leaf_rw_sites(R1, D), D, D, al_wrap((Depth - 1))], Tail)
                            );
                        false ->
                            D_1 = xa_be_leaf_rw_d0(I),
                            Ci_1 = xa_be_leaf_rw_dinst(Ref, D_1),
                            case (Ci_1 =:= nil orelse Ci_1 =:= []) of
                                true -> xa_be_leaf_rw_bool_word_sites_wl(Ref, Pset, Tail);
                                false ->
                                    A0_1 = xa_be_leaf_rw_arg(Ci_1, 0),
                                    A1_1 = xa_be_leaf_rw_arg(Ci_1, 1),
                                    Na0 = xa_be_leaf_rw_bool_op_rw(Ref, Pset, A0_1, Q, W),
                                    Na1_1 = xa_be_leaf_rw_bool_op_rw(Ref, Pset, A1_1, Q, W),
                                    Ni_1 = xa_air_mk_inst(
                                        xa_air_inst_dsts(Ci_1),
                                        xa_air_inst_op(Ci_1),
                                        [Na0, Na1_1],
                                        xa_air_inst_facts(Ci_1),
                                        xa_air_inst_src(Ci_1),
                                        xa_air_inst_attrs(Ci_1)
                                    ),
                                    xa_be_leaf_rw_bool_word_sites_wl(xa_be_leaf_rw_repl_inst(Ref, Bn, Ci_1, Ni_1), Pset, Tail)
                            end
                    end
            end
    end.

%% Rewrite any single-use sibling `i64` `l.select` tree feeding an R7b select from tagged `{7, 15}` to `{0, 1}` (tail-recursive worklist).
xa_be_leaf_rw_bool_sel_sib_rw(Ref, Pset, O, Q, W, Depth) ->
    xa_be_leaf_rw_bool_sel_sib_wl(Ref, Pset, Q, W, [al_cons(O, Depth)], #{}).

xa_be_leaf_rw_bool_sel_sib_wl(Ref, Pset, Q, W, Wl, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Ref;
        false ->
            O = al_car(al_car(Wl)),
            Depth = al_cdr(al_car(Wl)),
            Rest = al_cdr(Wl),
            Sn = case ((Depth > 0) andalso
                (not al_truthy(xa_be_leaf_rw_var_p(O, W))) andalso
                al_null(xa_be_leaf_rw_bool_word_canon(Ref, Pset, O))) of
                true -> xa_be_leaf_rw_vname(O);
                false -> nil
            end,
            Si = case (al_truthy(Sn) andalso (not maps:is_key(Sn, Seen))) of
                true -> xa_be_leaf_rw_dop(Ref, Sn, "l.select");
                false -> nil
            end,
            case ((Si =:= nil orelse Si =:= []) orelse (not (xa_be_leaf_rw_dty(Si) =:= "i64"))) of
                true -> xa_be_leaf_rw_bool_sel_sib_wl(Ref, Pset, Q, W, Rest, Seen);
                false ->
                    Sbn = al_car(xa_be_leaf_rw_def(Ref, Sn)),
                    A0 = xa_be_leaf_rw_arg(Si, 0),
                    A1 = xa_be_leaf_rw_arg(Si, 1),
                    A2 = xa_be_leaf_rw_arg(Si, 2),
                    Na1 = xa_be_leaf_rw_bool_op_rw(Ref, Pset, A1, Q, W),
                    Na2 = xa_be_leaf_rw_bool_op_rw(Ref, Pset, A2, Q, W),
                    Ni = xa_air_mk_inst(
                        xa_air_inst_dsts(Si),
                        xa_air_inst_op(Si),
                        [A0, Na1, Na2],
                        xa_air_inst_facts(Si),
                        xa_air_inst_src(Si),
                        xa_air_inst_attrs(Si)
                    ),
                    R1 = xa_be_leaf_rw_repl_inst(Ref, Sbn, Si, Ni),
                    D1 = al_wrap((Depth - 1)),
                    xa_be_leaf_rw_bool_sel_sib_wl(
                        R1,
                        Pset,
                        Q,
                        W,
                        [al_cons(A1, D1) | al_cons(al_cons(A2, D1), Rest)],
                        al_put(Seen, Sn, true)
                    )
            end
    end.

xa_be_leaf_rw_bool_op_rw(Ref, Pset, O, Q, W) ->
    case al_truthy(xa_be_leaf_rw_var_p(O, W)) of
        true -> [var, Q];
        false -> case al_truthy(xa_be_leaf_rw_imm_p(O, 7)) of
            true -> ['imm-i', 0];
            false -> case al_truthy(xa_be_leaf_rw_imm_p(O, 15)) of
                true -> ['imm-i', 1];
                false -> case al_truthy(begin
                    C = xa_be_leaf_rw_bool_word_canon(Ref, Pset, O),
                    case al_truthy(C) of true -> (al_car(C) =:= 'imm-i'); false -> nil end
                end) of
                    true -> xa_be_leaf_rw_bool_word_canon(Ref, Pset, O);
                    false -> O
                end
            end
        end
    end.

%% Classify the extended `raw-bool` closure of carrier set P (admitting truthiness and bool-eq among P / t / nil).
xa_be_leaf_rw_bool_closure_ext(Ref, Pset, Qs, Acc) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> Acc;
        false ->
            R = xa_be_leaf_rw_bool_q_ext(Ref, Pset, al_car(Qs), xa_be_leaf_rw_sites(Ref, al_car(Qs)), Acc),
            case (R =:= fail) of
                true -> fail;
                false -> xa_be_leaf_rw_bool_closure_ext(Ref, Pset, al_cdr(Qs), R)
            end
    end.

xa_be_leaf_rw_bool_q_ext(Ref, Pset, Q, Ss, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Acc;
        false ->
            S = al_car(Ss),
            Ins = al_nth(2, S),
            case al_truthy(xa_be_leaf_rw_edge_site_p(Ref, S, Q, Pset)) of
                true -> xa_be_leaf_rw_bool_q_ext(Ref, Pset, Q, al_cdr(Ss), Acc);
                false -> case ((al_nth(1, S) =:= term) andalso (al_str(xa_air_term_op(Ins)) =:= "ret")) of
                    true -> xa_be_leaf_rw_bool_q_ext(Ref, Pset, Q, al_cdr(Ss), Acc);
                    false -> case ((al_nth(1, S) =:= inst) andalso
                        (xa_be_leaf_rw_op(Ins) =:= "l.val.bits") andalso
                        al_truthy(xa_be_leaf_rw_bool_word_ok_p(
                            Ref,
                            Pset,
                            xa_be_leaf_rw_sites(Ref, xa_be_leaf_rw_d0(Ins)),
                            xa_be_leaf_rw_d0(Ins)
                        ))) of
                        true -> xa_be_leaf_rw_bool_q_ext(Ref, Pset, Q, al_cdr(Ss), al_cons(al_cons(Q, xa_be_leaf_rw_d0(Ins)), Acc));
                        false -> fail
                    end
                end
            end
    end.

%% Pending `bool` parameters of ref.
xa_be_leaf_rw_pending_bool(Ref, Ps) ->
    xa_be_leaf_rw_pending_bool_acc(Ref, Ps, nil).

xa_be_leaf_rw_pending_bool_acc(Ref, Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case (maps:get(al_car(al_car(Ps)), maps:get("tags", Ref, nil), nil) =:= "val-bool-pending") of
            true -> xa_be_leaf_rw_pending_bool_acc(Ref, al_cdr(Ps), al_cons(al_car(al_car(Ps)), Acc));
            false -> xa_be_leaf_rw_pending_bool_acc(Ref, al_cdr(Ps), Acc)
        end
    end.

xa_be_leaf_rw_all_entry_pass_p(Ref, Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_rw_entry_pass_p(Ref, al_car(Ps))) of
            true -> xa_be_leaf_rw_all_entry_pass_p(Ref, al_cdr(Ps));
            false -> nil
        end
    end.

%% (R11, joint `raw-bool` batch) over all pending `bool` parameters (needed when two bool parameters are compared with
%% `(eq a b)`): rewrites truthiness and bool-eq comparisons atomically and retypes all carriers to `i64`.
xa_be_leaf_rw_r11_bool_joint(Ref) ->
    Bpend = xa_be_leaf_rw_pending_bool(Ref, maps:get("params", Ref, nil)),
    Pset = case ((is_list(Bpend) andalso Bpend =/= []) andalso
        al_truthy(xa_be_leaf_rw_all_entry_pass_p(Ref, Bpend))) of
        true -> xa_be_leaf_rw_pass_closure(Ref, Bpend);
        false -> nil
    end,
    Ws = case al_truthy(Pset) of
        true -> xa_be_leaf_rw_bool_closure_ext(Ref, Pset, Pset, nil);
        false -> fail
    end,
    case (Ws =:= fail) of
        true -> fail;
        false ->
            R1 = xa_be_leaf_rw_retype_all(xa_be_leaf_rw_bool_words_rw(Ref, Pset, Ws), Pset, "i64"),
            case (not al_truthy(xa_be_leaf_rw_closure_empty_p(R1, Pset))) of
                true -> fail;
                false ->
                    xa_be_leaf_rw_dirty(
                        xa_be_leaf_rw_log(
                            al_put(al_put(R1, "tags", xa_be_leaf_rw_tag_all(maps:get("tags", R1, nil), Bpend, "raw-bool")), "vb", xa_be_leaf_rw_set_add(maps:get("vb", R1, nil), Pset)),
                            [r11, Bpend, "raw-bool"]
                        )
                    )
            end
    end.

xa_be_leaf_rw_set_add(M, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case (M =:= nil orelse M =:= []) of
                true -> #{};
                false -> M
            end;
        false ->
            xa_be_leaf_rw_set_add(
                al_put(case (M =:= nil orelse M =:= []) of
                    true -> #{};
                    false -> M
                end, al_car(Xs), true),
                al_cdr(Xs)
            )
    end.

%% f64-typed operand check: an `f64` SSA value of ref.
xa_be_leaf_rw_f64_var_p(Ref, O) ->
    N = xa_be_leaf_rw_vname(O),
    case al_truthy(N) of
        true ->
            begin
                D = xa_be_leaf_rw_def(Ref, N),
                case (D =:= nil orelse D =:= []) of
                    true -> nil;
                    false -> case (al_cdr(D) =:= param) of
                        true -> (al_str(xa_air_v_param_type(xa_be_leaf_rw_find_param(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(Ref, al_car(D))), N))) =:= "f64");
                        false -> (xa_be_leaf_rw_dty(al_cdr(D)) =:= "f64")
                    end
                end
            end;
        false -> nil
    end.

xa_be_leaf_rw_find_param(Ps, N) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Ps)) =:= N) of
            true -> al_car(Ps);
            false -> xa_be_leaf_rw_find_param(al_cdr(Ps), N)
        end
    end.

%% Fresh non-escaping `f64` boxes of ref: `(b payload footprint-insts blk)` for the inline triple
%% `p = l.alloc 16 4312; l.store f64 p 8 r; b = l.tag p 5` (one block, this order, p read only by the store and tag) or
%% `b = call.rt rt_f64_box r`.
xa_be_leaf_rw_boxes(Ref) ->
    xa_be_leaf_rw_boxes_ns(Ref, maps:get("order", Ref, nil), nil).

xa_be_leaf_rw_boxes_ns(Ref, Ns, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_rw_boxes_ns(
                Ref,
                al_cdr(Ns),
                xa_be_leaf_rw_boxes_is(
                    Ref,
                    al_car(Ns),
                    xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Ns))),
                    Acc
                )
            )
    end.

xa_be_leaf_rw_boxes_is(Ref, Bn, Is, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Acc;
        false ->
            I = al_car(Is),
            Op = xa_be_leaf_rw_op(I),
            case ((xa_be_leaf_rw_rt_sym(I) =:= "rt_f64_box") andalso
                (xa_list_len(xa_air_inst_args(I)) =:= 2) andalso
                al_truthy(xa_be_leaf_rw_f64_var_p(Ref, xa_be_leaf_rw_arg(I, 1)))) of
                true -> xa_be_leaf_rw_boxes_is(
                    Ref,
                    Bn,
                    al_cdr(Is),
                    al_cons([xa_be_leaf_rw_d0(I), xa_be_leaf_rw_arg(I, 1), [I], Bn], Acc)
                );
                false -> case ((Op =:= "l.alloc") andalso
                    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 0), 16)) andalso
                    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 1), 4312))) of
                    true -> M = xa_be_leaf_rw_box_tail(Ref, xa_be_leaf_rw_d0(I), al_cdr(Is), nil),
                    xa_be_leaf_rw_boxes_is(
                        Ref,
                        Bn,
                        al_cdr(Is),
                        case al_truthy(M) of
                            true -> al_cons([al_nth(0, M), al_nth(1, M), al_cons(I, al_nth(2, M)), Bn], Acc);
                            false -> Acc
                        end
                    );
                    false -> xa_be_leaf_rw_boxes_is(Ref, Bn, al_cdr(Is), Acc)
                end
            end
    end.

xa_be_leaf_rw_box_tail(Ref, P, Is, St) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case ((St =:= nil orelse St =:= []) andalso
            (xa_be_leaf_rw_op(al_car(Is)) =:= "l.store") andalso
            (xa_list_len(xa_air_inst_args(al_car(Is))) =:= 4) andalso
            al_truthy(xa_be_leaf_op_ty_p(xa_be_leaf_rw_arg(al_car(Is), 0), "f64")) andalso
            al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(al_car(Is), 1), P)) andalso
            al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_car(Is), 2), 8)) andalso
            al_truthy(xa_be_leaf_rw_f64_var_p(Ref, xa_be_leaf_rw_arg(al_car(Is), 3)))) of
            true -> xa_be_leaf_rw_box_tail(Ref, P, al_cdr(Is), al_car(Is));
            false -> case (al_truthy(St) andalso
                (xa_be_leaf_rw_op(al_car(Is)) =:= "l.tag") andalso
                al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(al_car(Is), 0), P)) andalso
                al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_car(Is), 1), 5)) andalso
                (xa_be_leaf_rw_nuses(Ref, P) =:= 2)) of
                true -> [xa_be_leaf_rw_d0(al_car(Is)), xa_be_leaf_rw_arg(St, 3), [St, al_car(Is)]];
                false -> xa_be_leaf_rw_box_tail(Ref, P, al_cdr(Is), St)
            end
        end
    end.

%% Admitted map name -> payload operand: raw-f64 parameters (payload themselves) and boxes (their `f64` payload),
%% then promoted `f64` selects and block parameters to a fixpoint.
xa_be_leaf_rw_f64_admit(Ref, Fpend, Boxes) ->
    xa_be_leaf_rw_f64_promote(
        Ref,
        xa_be_leaf_rw_f64_admit_boxes(Boxes, xa_be_leaf_rw_f64_admit_ps(Fpend, #{}))
    ).

xa_be_leaf_rw_f64_admit_ps(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false -> xa_be_leaf_rw_f64_admit_ps(al_cdr(Ps), al_put(M, al_car(Ps), [var, al_car(Ps)]))
    end.

xa_be_leaf_rw_f64_admit_boxes(Bs, M) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> M;
        false -> xa_be_leaf_rw_f64_admit_boxes(al_cdr(Bs), al_put(M, al_nth(0, al_car(Bs)), al_nth(1, al_car(Bs))))
    end.

xa_be_leaf_rw_f64_promote(Ref, Adm) ->
    Adm1 = xa_be_leaf_rw_f64_promote_ns(Ref, maps:get("order", Ref, nil), Adm),
    case (al_len(Adm1) =:= al_len(Adm)) of
        true -> Adm;
        false -> xa_be_leaf_rw_f64_promote(Ref, Adm1)
    end.

xa_be_leaf_rw_f64_promote_ns(Ref, Ns, Adm) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Adm;
        false ->
            B = xa_be_leaf_rw_blk(Ref, al_car(Ns)),
            Adm1 = xa_be_leaf_rw_f64_promote_is(xa_be_leaf_rb_insts(B), Adm),
            A2 = case (al_car(Ns) =:= al_car(maps:get("order", Ref, nil))) of
                true -> Adm1;
                false ->
                    xa_be_leaf_rw_f64_promote_ps(
                        xa_be_leaf_rb_params(B),
                        0,
                        xa_be_leaf_rw_refs_to(Ref, al_car(Ns)),
                        Adm1
                    )
            end,
            xa_be_leaf_rw_f64_promote_ns(Ref, al_cdr(Ns), A2)
    end.

xa_be_leaf_rw_f64_promote_is(Is, Adm) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Adm;
        false -> case ((xa_be_leaf_rw_op(al_car(Is)) =:= "l.select") andalso
            (xa_be_leaf_rw_dty(al_car(Is)) =:= "val") andalso
            (not maps:is_key(xa_be_leaf_rw_d0(al_car(Is)), Adm)) andalso
            al_truthy(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(al_car(Is), 1))) andalso
            maps:is_key(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(al_car(Is), 1)), Adm) andalso
            al_truthy(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(al_car(Is), 2))) andalso
            maps:is_key(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(al_car(Is), 2)), Adm)) of
            true -> xa_be_leaf_rw_f64_promote_is(
                al_cdr(Is),
                al_put(Adm, xa_be_leaf_rw_d0(al_car(Is)), [var, xa_be_leaf_rw_d0(al_car(Is))])
            );
            false -> xa_be_leaf_rw_f64_promote_is(al_cdr(Is), Adm)
        end
    end.

xa_be_leaf_rw_f64_promote_ps(Ps, J, Rs, Adm) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Adm;
        false -> case ((is_list(Rs) andalso Rs =/= []) andalso
            (al_str(xa_air_v_param_type(al_car(Ps))) =:= "val") andalso
            (not maps:is_key(al_car(al_car(Ps)), Adm)) andalso
            al_truthy(xa_be_leaf_rw_all_args_in_p(Rs, J, maps:keys(Adm)))) of
            true -> xa_be_leaf_rw_f64_promote_ps(
                al_cdr(Ps),
                al_wrap((J + 1)),
                Rs,
                al_put(Adm, al_car(al_car(Ps)), [var, al_car(al_car(Ps))])
            );
            false -> xa_be_leaf_rw_f64_promote_ps(al_cdr(Ps), al_wrap((J + 1)), Rs, Adm)
        end
    end.

%% Provenance-true check b1s of admitted values: `(l.eq (l.and (l.val.bits a) 7) 5)` (tag 5) and
%% `(l.eq (l.and (l.load i64 a|alias -5) 248) 216)` (header 4312 subtag), proved by provenance, never by an interval.
xa_be_leaf_rw_f64_trues(Ref, Adm, Ns, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Acc;
        false ->
            xa_be_leaf_rw_f64_trues(
                Ref,
                Adm,
                al_cdr(Ns),
                xa_be_leaf_rw_f64_trues_is(Ref, Adm, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Ns))), Acc)
            )
    end.

xa_be_leaf_rw_f64_trues_is(Ref, Adm, Is, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Acc;
        false ->
            xa_be_leaf_rw_f64_trues_is(
                Ref,
                Adm,
                al_cdr(Is),
                case al_truthy(xa_be_leaf_rw_f64_true_p(Ref, Adm, al_car(Is))) of
                    true -> al_cons(xa_be_leaf_rw_d0(al_car(Is)), Acc);
                    false -> Acc
                end
            )
    end.

xa_be_leaf_rw_f64_true_p(Ref, Adm, I) ->
    case (xa_be_leaf_rw_op(I) =:= "l.eq") of
        true ->
            begin
                T1 = xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(I, 0)), "l.and"),
                case al_truthy(T1) of
                    true ->
                        case (al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 1), 5)) andalso
                            al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(T1, 1), 7))) of
                            true -> W = xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(T1, 0)), "l.val.bits"),
                            case al_truthy(W) of
                                true ->
                                    xa_be_leaf_rw_f64_base_p(Ref, Adm, xa_be_leaf_rw_arg(W, 0));
                                false -> nil
                            end;
                            false -> case (al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 1), 216)) andalso
                                al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(T1, 1), 248))) of
                                true -> H = xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(T1, 0)), "l.load"),
                                case al_truthy(H) of true -> xa_be_leaf_rw_hdr_load_p(Ref, Adm, H); false -> nil end;
                                false -> nil
                            end
                        end;
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Admitted base: an admitted value or an `h.refine` alias `(h.refine a (fact (tag 5)))` of one.
xa_be_leaf_rw_f64_base_p(Ref, Adm, O) ->
    N = xa_be_leaf_rw_vname(O),
    case (N =:= nil orelse N =:= []) of
        true -> nil;
        false -> case maps:is_key(N, Adm) of
            true -> true;
            false -> R = xa_be_leaf_rw_dop(Ref, N, "h.refine"),
            case al_truthy(R) of
                true ->
                    maps:is_key(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(R, 0)), Adm);
                false -> nil
            end
        end
    end.

xa_be_leaf_rw_hdr_load_p(Ref, Adm, H) ->
    case al_truthy(xa_be_leaf_op_ty_p(xa_be_leaf_rw_arg(H, 0), "i64")) of
        true ->
            case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(H, 2), -5)) of
                true ->
                    case (xa_list_len(xa_air_inst_args(H)) =:= 3) of
                        true ->
                            xa_be_leaf_rw_f64_base_p(Ref, Adm, xa_be_leaf_rw_arg(H, 1));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

xa_be_leaf_rw_pay_load_p(Ref, Adm, H) ->
    case (xa_be_leaf_rw_op(H) =:= "l.load") of
        true ->
            case al_truthy(xa_be_leaf_op_ty_p(xa_be_leaf_rw_arg(H, 0), "f64")) of
                true ->
                    case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(H, 2), 3)) of
                        true ->
                            case (xa_list_len(xa_air_inst_args(H)) =:= 3) of
                                true ->
                                    xa_be_leaf_rw_f64_base_p(Ref, Adm, xa_be_leaf_rw_arg(H, 1));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Fold every `br` whose condition is in the provenance-true set T to its true edge, propagate constant-`b1` block
%% parameters (every remaining incoming argument true), and prune the false-edge blocks, to a fixpoint.
xa_be_leaf_rw_fold_trues(Ref, Trues, Fuel) ->
    R1 = xa_be_leaf_rw_prune(xa_be_leaf_rw_fold_trues_ns(Ref, maps:get("order", Ref, nil), Trues)),
    Trues1 = xa_be_leaf_rw_true_params(R1, al_cdr(maps:get("order", R1, nil)), Trues),
    case ((Fuel =< 0) orelse (xa_list_len(Trues1) =:= xa_list_len(Trues))) of
        true -> R1;
        false -> xa_be_leaf_rw_fold_trues(R1, Trues1, al_wrap((Fuel - 1)))
    end.

xa_be_leaf_rw_fold_trues_ns(Ref, Ns, Trues) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Ref;
        false ->
            B = xa_be_leaf_rw_blk(Ref, al_car(Ns)),
            Ta = case (xa_be_leaf_rw_top(B) =:= "br") of
                true -> xa_air_term_args(xa_be_leaf_rb_term(B));
                false -> nil
            end,
            C = case al_truthy(Ta) of
                true -> xa_be_leaf_rw_vname(al_car(Ta));
                false -> nil
            end,
            xa_be_leaf_rw_fold_trues_ns(
                case (al_truthy(C) andalso al_truthy(member(C, Trues))) of
                    true ->
                        xa_be_leaf_rw_log(
                            xa_be_leaf_rw_set_term(Ref, al_car(Ns), xa_air_mk_term("jump", [al_nth(1, Ta)], nil, nil)),
                            [r11f, al_car(Ns)]
                        );
                    false -> Ref
                end,
                al_cdr(Ns),
                Trues
            )
    end.

xa_be_leaf_rw_true_params(Ref, Ns, Trues) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Trues;
        false ->
            B = xa_be_leaf_rw_blk(Ref, al_car(Ns)),
            Rs = xa_be_leaf_rw_refs_to(Ref, al_car(Ns)),
            xa_be_leaf_rw_true_params(
                Ref,
                al_cdr(Ns),
                xa_be_leaf_rw_true_ps(xa_be_leaf_rb_params(B), 0, Rs, Trues)
            )
    end.

xa_be_leaf_rw_true_ps(Ps, J, Rs, Trues) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Trues;
        false -> case ((is_list(Rs) andalso Rs =/= []) andalso
            (al_str(xa_air_v_param_type(al_car(Ps))) =:= "b1") andalso
            (not al_truthy(member(al_car(al_car(Ps)), Trues))) andalso
            al_truthy(xa_be_leaf_rw_all_args_in_p(Rs, J, Trues))) of
            true -> xa_be_leaf_rw_true_ps(al_cdr(Ps), al_wrap((J + 1)), Rs, al_cons(al_car(al_car(Ps)), Trues));
            false -> xa_be_leaf_rw_true_ps(al_cdr(Ps), al_wrap((J + 1)), Rs, Trues)
        end
    end.

%% Classify every remaining read of admitted value a (after the provenance folds): `ret` of a C `-> f64` export, a
%% value operand of an admitted select, an edge argument into an admitted parameter, or an unbox read (tag check word,
%% `h.refine` alias, header load, payload load). Returns the list of unbox-read instructions or 'fail.
xa_be_leaf_rw_f64_sites(Ref, Adm, Trues, A, Ss, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Acc;
        false ->
            S = al_car(Ss),
            I = al_nth(2, S),
            Op = case (al_nth(1, S) =:= inst) of
                true -> xa_be_leaf_rw_op(I);
                false -> ""
            end,
            case al_truthy(xa_be_leaf_rw_edge_site_p(Ref, S, A, maps:keys(Adm))) of
                true -> xa_be_leaf_rw_f64_sites(Ref, Adm, Trues, A, al_cdr(Ss), Acc);
                false -> case ((al_nth(1, S) =:= term) andalso
                    (al_str(xa_air_term_op(I)) =:= "ret") andalso
                    (maps:get("cret", Ref, nil) =:= "f64")) of
                    true -> xa_be_leaf_rw_f64_sites(Ref, Adm, Trues, A, al_cdr(Ss), Acc);
                    false -> case ((Op =:= "l.select") andalso
                        maps:is_key(xa_be_leaf_rw_d0(I), Adm) andalso
                        (not al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 0), A)))) of
                        true -> xa_be_leaf_rw_f64_sites(Ref, Adm, Trues, A, al_cdr(Ss), Acc);
                        false -> case ((Op =:= "l.val.bits") andalso
                            al_truthy(xa_be_leaf_rw_tagword_ok_p(Ref, Trues, xa_be_leaf_rw_d0(I)))) of
                            true -> xa_be_leaf_rw_f64_sites(Ref, Adm, Trues, A, al_cdr(Ss), al_cons(I, Acc));
                            false -> case ((Op =:= "h.refine") andalso
                                al_truthy(xa_be_leaf_rw_refine_ok_p(Ref, Adm, Trues, xa_be_leaf_rw_d0(I)))) of
                                true -> xa_be_leaf_rw_f64_sites(Ref, Adm, Trues, A, al_cdr(Ss), al_cons(I, Acc));
                                false -> case ((Op =:= "l.load") andalso
                                    al_truthy(xa_be_leaf_rw_hdr_load_p(Ref, Adm, I)) andalso
                                    al_truthy(xa_be_leaf_rw_hdr_uses_ok_p(Ref, Trues, xa_be_leaf_rw_d0(I)))) of
                                    true -> xa_be_leaf_rw_f64_sites(Ref, Adm, Trues, A, al_cdr(Ss), al_cons(I, Acc));
                                    false -> case ((Op =:= "l.load") andalso al_truthy(xa_be_leaf_rw_pay_load_p(Ref, Adm, I))) of
                                        true -> xa_be_leaf_rw_f64_sites(Ref, Adm, Trues, A, al_cdr(Ss), al_cons(I, Acc));
                                        false -> fail
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% A tag-check word: read only by `(l.and w 7)` tags read only by provenance-true `(l.eq t 5)` checks.
xa_be_leaf_rw_tagword_ok_p(Ref, Trues, W) ->
    xa_be_leaf_rw_chain_ok_p(Ref, Trues, xa_be_leaf_rw_sites(Ref, W), W, 7).

%% A header word: read only by `(l.and h 248)` read only by provenance-true `(l.eq m 216)` checks.
xa_be_leaf_rw_hdr_uses_ok_p(Ref, Trues, H) ->
    xa_be_leaf_rw_chain_ok_p(Ref, Trues, xa_be_leaf_rw_sites(Ref, H), H, 248).

xa_be_leaf_rw_chain_ok_p(Ref, Trues, Ss, W, Mask) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case al_truthy(begin
            I = al_nth(2, al_car(Ss)),
            case (al_nth(1, al_car(Ss)) =:= inst) of
                true ->
                    case (xa_be_leaf_rw_op(I) =:= "l.and") of
                        true ->
                            case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 0), W)) of
                                true ->
                                    case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 1), Mask)) of
                                        true ->
                                            xa_be_leaf_rw_true_uses_ok_p(Ref, Trues, xa_be_leaf_rw_sites(Ref, xa_be_leaf_rw_d0(I)));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> xa_be_leaf_rw_chain_ok_p(Ref, Trues, al_cdr(Ss), W, Mask);
            false -> nil
        end
    end.

xa_be_leaf_rw_true_uses_ok_p(Ref, Trues, Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case ((al_nth(1, al_car(Ss)) =:= inst) andalso
            al_truthy(member(xa_be_leaf_rw_d0(al_nth(2, al_car(Ss))), Trues)) andalso
            al_truthy(xa_be_leaf_rw_true_edge_uses_ok_p(Ref, Trues, xa_be_leaf_rw_d0(al_nth(2, al_car(Ss)))))) of
            true -> xa_be_leaf_rw_true_uses_ok_p(Ref, Trues, al_cdr(Ss));
            false -> nil
        end
    end.

xa_be_leaf_rw_true_edge_uses_ok_p(Ref, Trues, C) ->
    xa_be_leaf_rw_true_edge_sites_p(Ref, Trues, xa_be_leaf_rw_sites(Ref, C), C).

xa_be_leaf_rw_true_edge_sites_p(Ref, Trues, Ss, C) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_rw_edge_site_p(Ref, al_car(Ss), C, Trues)) of
            true -> xa_be_leaf_rw_true_edge_sites_p(Ref, Trues, al_cdr(Ss), C);
            false -> nil
        end
    end.

%% An `h.refine` alias read only by header and payload loads.
xa_be_leaf_rw_refine_ok_p(Ref, Adm, Trues, R) ->
    xa_be_leaf_rw_refine_sites_p(Ref, Adm, Trues, xa_be_leaf_rw_sites(Ref, R)).

xa_be_leaf_rw_refine_sites_p(Ref, Adm, Trues, Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case al_truthy(begin
            I = al_nth(2, al_car(Ss)),
            case (al_nth(1, al_car(Ss)) =:= inst) of
                true ->
                    case case al_truthy(xa_be_leaf_rw_hdr_load_p(Ref, Adm, I)) of
                        true ->
                            case (xa_be_leaf_rw_op(I) =:= "l.load") of
                                true ->
                                    xa_be_leaf_rw_hdr_uses_ok_p(Ref, Trues, xa_be_leaf_rw_d0(I));
                                false -> nil
                            end;
                        false -> nil
                    end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_be_leaf_rw_pay_load_p(Ref, Adm, I)
                    end;
                false -> nil
            end
        end) of
            true -> xa_be_leaf_rw_refine_sites_p(Ref, Adm, Trues, al_cdr(Ss));
            false -> nil
        end
    end.

%% Classify the reads of every admitted name; returns all unbox-read instructions or 'fail.
xa_be_leaf_rw_f64_classify(Ref, Adm, Trues, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            R = xa_be_leaf_rw_f64_sites(Ref, Adm, Trues, al_car(Ks), xa_be_leaf_rw_sites(Ref, al_car(Ks)), Acc),
            case (R =:= fail) of
                true -> fail;
                false -> xa_be_leaf_rw_f64_classify(Ref, Adm, Trues, al_cdr(Ks), R)
            end
    end.

%% Payload operand of the admitted base of a payload/header load (through an `h.refine` alias).
xa_be_leaf_rw_f64_payload(Ref, Adm, O) ->
    N = xa_be_leaf_rw_vname(O),
    case maps:is_key(N, Adm) of
        true -> maps:get(N, Adm, nil);
        false -> maps:get(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(xa_be_leaf_rw_dop(Ref, N, "h.refine"), 0)), Adm, nil)
    end.

%% Apply the transaction footprint: payload loads replaced by their payload, constant-`b1` parameters pruned on every
%% incoming reference, the dead check chains, aliases and header loads deleted, boxes deleted and replaced by their
%% payload, and admitted selects / parameters retyped to `f64`.
xa_be_leaf_rw_f64_apply(Ref, Adm, Trues, Boxes, Rule) ->
    R1 = xa_be_leaf_rw_f64_payloads(Ref, Adm, maps:get("order", Ref, nil)),
    R2 = xa_be_leaf_rw_prune_true_params(R1, Trues, al_cdr(maps:get("order", R1, nil))),
    R3 = xa_be_leaf_rw_f64_del_chains(R2, Adm),
    R4 = xa_be_leaf_rw_f64_del_boxes(R3, Boxes),
    R5 = xa_be_leaf_rw_f64_retype(R4, maps:keys(Adm)),
    R5.

xa_be_leaf_rw_f64_payloads(Ref, Adm, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Ref;
        false ->
            xa_be_leaf_rw_f64_payloads(
                xa_be_leaf_rw_f64_payloads_is(Ref, Adm, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Ns)))),
                Adm,
                al_cdr(Ns)
            )
    end.

xa_be_leaf_rw_f64_payloads_is(Ref, Adm, Is) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Ref;
        false -> case al_truthy(xa_be_leaf_rw_pay_load_p(Ref, Adm, al_car(Is))) of
            true -> F = xa_be_leaf_rw_d0(al_car(Is)),
            Pl = xa_be_leaf_rw_f64_payload(Ref, Adm, xa_be_leaf_rw_arg(al_car(Is), 1)),
            xa_be_leaf_rw_f64_payloads_is(
                xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(Ref, F, Pl), F, r11f),
                Adm,
                al_cdr(Is)
            );
            false -> xa_be_leaf_rw_f64_payloads_is(Ref, Adm, al_cdr(Is))
        end
    end.

xa_be_leaf_rw_prune_true_params(Ref, Trues, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Ref;
        false ->
            xa_be_leaf_rw_prune_true_params(
                xa_be_leaf_rw_prune_tps(Ref, al_car(Ns), Trues, 0),
                Trues,
                al_cdr(Ns)
            )
    end.

xa_be_leaf_rw_prune_tps(Ref, Bn, Trues, J) ->
    Ps = xa_be_leaf_rb_params(xa_be_leaf_rw_blk(Ref, Bn)),
    case (J >= xa_list_len(Ps)) of
        true -> Ref;
        false -> case (al_truthy(member(al_car(al_nth(J, Ps)), Trues)) andalso
            (xa_be_leaf_rw_nuses(Ref, al_car(al_nth(J, Ps))) =:= 0)) of
            true -> R = xa_be_leaf_rw_r10p(Ref, Bn, J),
            case (R =:= fail) of
                true -> Ref;
                false -> xa_be_leaf_rw_prune_tps(R, Bn, Trues, J)
            end;
            false -> xa_be_leaf_rw_prune_tps(Ref, Bn, Trues, al_wrap((J + 1)))
        end
    end.

%% Delete the provenance check chains, header loads and aliases now unread (checks, tags, words, loads, refines).
xa_be_leaf_rw_f64_del_chains(Ref, Adm) ->
    R = xa_be_leaf_rw_f64_del_pass(Ref, Adm, xa_be_leaf_rw_all_dsts(Ref), nil),
    case al_truthy(al_cdr(R)) of
        true -> xa_be_leaf_rw_f64_del_chains(al_car(R), Adm);
        false -> al_car(R)
    end.

xa_be_leaf_rw_f64_del_pass(Ref, Adm, Ns, Chg) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> al_cons(Ref, Chg);
        false ->
            I = xa_be_leaf_rw_dinst(Ref, al_car(Ns)),
            case (al_truthy(I) andalso
                (xa_be_leaf_rw_nuses(Ref, al_car(Ns)) =:= 0) andalso
                al_truthy(xa_be_leaf_rw_f64_chain_inst_p(Ref, Adm, I))) of
                true -> xa_be_leaf_rw_f64_del_pass(xa_be_leaf_rw_del_def(Ref, al_car(Ns), r11f), Adm, al_cdr(Ns), true);
                false -> xa_be_leaf_rw_f64_del_pass(Ref, Adm, al_cdr(Ns), Chg)
            end
    end.

xa_be_leaf_rw_f64_chain_inst_p(Ref, Adm, I) ->
    Op = xa_be_leaf_rw_op(I),
    case case (Op =:= "l.load") of true -> xa_be_leaf_rw_hdr_load_p(Ref, Adm, I); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case ((Op =:= "h.refine") andalso maps:is_key(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(I, 0)), Adm)) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case ((Op =:= "l.val.bits") andalso maps:is_key(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(I, 0)), Adm)) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case ((Op =:= "l.and") orelse (Op =:= "l.eq")) of
                                true ->
                                    case al_truthy(xa_be_leaf_rw_pure_p(I)) of
                                        true ->
                                            begin
                                                S = xa_be_leaf_rw_dinst(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(I, 0))),
                                                case al_truthy(S) of true -> xa_be_leaf_rw_f64_chain_inst_p(Ref, Adm, S); false -> nil end
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end
            end
    end.

xa_be_leaf_rw_f64_del_boxes(Ref, Bs) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Ref;
        false ->
            B = xa_be_leaf_rw_box_named(xa_be_leaf_rw_boxes(Ref), al_nth(0, al_car(Bs))),
            R1 = case al_truthy(B) of
                true -> xa_be_leaf_rw_subst(Ref, al_nth(0, B), al_nth(1, B));
                false -> Ref
            end,
            R2 = case al_truthy(B) of
                true -> xa_be_leaf_rw_del_insts(R1, al_nth(3, B), xa_be_leaf_rw_box_insts(R1, al_nth(3, B), al_nth(2, B)));
                false -> R1
            end,
            xa_be_leaf_rw_f64_del_boxes(xa_be_leaf_rw_log(R2, [r5f, al_nth(0, al_car(Bs))]), al_cdr(Bs))
    end.

%% Box record named bn among bs, or nil.
xa_be_leaf_rw_box_named(Bs, Bn) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> nil;
        false -> case (al_nth(0, al_car(Bs)) =:= Bn) of
            true -> al_car(Bs);
            false -> xa_be_leaf_rw_box_named(al_cdr(Bs), Bn)
        end
    end.

%% Current records (by destination name, or by identity for the 0-destination store) of footprint is in block bn.
xa_be_leaf_rw_box_insts(Ref, Bn, Is) ->
    Is.

xa_be_leaf_rw_del_insts(Ref, Bn, Is) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Ref;
        false ->
            B = xa_be_leaf_rw_blk(Ref, Bn),
            xa_be_leaf_rw_del_insts(
                xa_be_leaf_rw_log(
                    xa_be_leaf_rw_put_blk(
                        Ref,
                        xa_be_leaf_rb_mk(
                            Bn,
                            xa_be_leaf_rb_params(B),
                            xa_be_leaf_rw_rm_inst(xa_be_leaf_rb_insts(B), al_car(Is), nil),
                            xa_be_leaf_rb_term(B),
                            xa_be_leaf_rb_attrs(B)
                        )
                    ),
                    [r5f, Bn, xa_be_leaf_rw_d0(al_car(Is)), xa_be_leaf_rw_op(al_car(Is))]
                ),
                Bn,
                al_cdr(Is)
            )
    end.

xa_be_leaf_rw_f64_retype(Ref, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Ref;
        false ->
            D = xa_be_leaf_rw_def(Ref, al_car(Ks)),
            xa_be_leaf_rw_f64_retype(
                case (D =:= nil orelse D =:= []) of
                    true -> Ref;
                    false -> case (al_cdr(D) =:= param) of
                        true -> xa_be_leaf_rw_retype_param(Ref, al_car(Ks), "f64");
                        false -> case (xa_be_leaf_rw_op(al_cdr(D)) =:= "l.select") of
                            true -> xa_be_leaf_rw_retype_dst(Ref, al_car(Ks), "f64", nil);
                            false -> Ref
                        end
                    end
                end,
                al_cdr(Ks)
            )
    end.

%% Joint `raw-f64` R11 batch over the pending `f64` parameters FP (or, with FP empty, a pure R5f transaction) together
%% with every fresh box and every value they promote: fold the provenance-true checks, remove the false-edge blocks
%% under (a), require the whole use closure to be admitted, then apply; all-or-nothing. The admission is recomputed on
%% the folded function and must contain every value admitted before the fold; it may grow when a join parameter loses
%% its only non-box incoming values with the removed false-edge copies (the untyped `(f64+ a b)` shape, whose shared
%% `rt_b_f64_add` cold arm R0 split per edge feeds the result join).
xa_be_leaf_rw_f64_tx(Ref, Fpend, Rule) ->
    Boxes = xa_be_leaf_rw_boxes(Ref),
    Adm = xa_be_leaf_rw_f64_admit(Ref, Fpend, Boxes),
    Trues = xa_be_leaf_rw_f64_trues(Ref, Adm, maps:get("order", Ref, nil), nil),
    case ((Fpend =:= nil orelse Fpend =:= []) andalso (Boxes =:= nil orelse Boxes =:= [])) of
        true -> fail;
        false ->
            R1 = xa_be_leaf_rw_fold_trues(Ref, Trues, 16),
            Adm1 = xa_be_leaf_rw_f64_admit(R1, Fpend, xa_be_leaf_rw_boxes(R1)),
            Trues1 = xa_be_leaf_rw_true_params(R1, al_cdr(maps:get("order", R1, nil)), Trues),
            Cl = xa_be_leaf_rw_f64_classify(R1, Adm1, Trues1, maps:keys(Adm1), nil),
            case ((Cl =:= fail) orelse
                (al_len(Adm1) < al_len(Adm)) orelse
                (not al_truthy(xa_be_leaf_rw_adm_sub_p(Adm, Adm1, maps:keys(Adm))))) of
                true -> fail;
                false ->
                    R2 = xa_be_leaf_rw_f64_apply(R1, Adm1, Trues1, xa_be_leaf_rw_boxes(R1), Rule),
                    case ((not al_truthy(xa_be_leaf_rw_closure_empty_p(R2, xa_be_leaf_rw_f64_live(R2, maps:keys(Adm1))))) orelse
                        (not al_truthy(xa_be_leaf_rw_boxes_gone_p(R2, Boxes)))) of
                        true -> fail;
                        false ->
                            xa_be_leaf_rw_dirty(
                                xa_be_leaf_rw_log(
                                    al_put(R2, "tags", xa_be_leaf_rw_tag_all(maps:get("tags", R2, nil), Fpend, "raw-f64")),
                                    [Rule, Fpend]
                                )
                            )
                    end
            end
    end.

%% True when every key of ks (admitted in adm) is admitted in adm1.
xa_be_leaf_rw_adm_sub_p(Adm, Adm1, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Ks), Adm1) of
            true -> xa_be_leaf_rw_adm_sub_p(Adm, Adm1, al_cdr(Ks));
            false -> nil
        end
    end.

xa_be_leaf_rw_f64_live(Ref, Ks) ->
    xa_be_leaf_rw_f64_live_acc(Ref, Ks, nil).

xa_be_leaf_rw_f64_live_acc(Ref, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_be_leaf_rw_def(Ref, al_car(Ks))) of
            true -> xa_be_leaf_rw_f64_live_acc(Ref, al_cdr(Ks), al_cons(al_car(Ks), Acc));
            false -> xa_be_leaf_rw_f64_live_acc(Ref, al_cdr(Ks), Acc)
        end
    end.

xa_be_leaf_rw_boxes_gone_p(Ref, Bs) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> true;
        false -> case (xa_be_leaf_rw_nuses(Ref, al_nth(0, al_car(Bs))) > 0) of
            true -> nil;
            false -> xa_be_leaf_rw_boxes_gone_p(Ref, al_cdr(Bs))
        end
    end.

xa_be_leaf_rw_tag_all(M, Ps, Tg) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false -> xa_be_leaf_rw_tag_all(al_put(M, al_car(Ps), Tg), al_cdr(Ps), Tg)
    end.

%% (R11, joint `raw-f64` batch) over every pending `f64` parameter.
xa_be_leaf_rw_r11_f64(Ref) ->
    Fpend = xa_be_leaf_rw_pending_f64(Ref, maps:get("params", Ref, nil)),
    case (Fpend =:= nil orelse Fpend =:= []) of
        true -> fail;
        false -> xa_be_leaf_rw_f64_tx(Ref, Fpend, r11)
    end.

xa_be_leaf_rw_pending_f64(Ref, Ps) ->
    xa_be_leaf_rw_pending_f64_acc(Ref, Ps, nil).

xa_be_leaf_rw_pending_f64_acc(Ref, Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case (maps:get(al_car(al_car(Ps)), maps:get("tags", Ref, nil), nil) =:= "f64-pending") of
            true -> xa_be_leaf_rw_pending_f64_acc(Ref, al_cdr(Ps), al_cons(al_car(al_car(Ps)), Acc));
            false -> xa_be_leaf_rw_pending_f64_acc(Ref, al_cdr(Ps), Acc)
        end
    end.

%% (R5f) Box-only transaction (no pending `f64` parameter).
xa_be_leaf_rw_r5f(Ref) ->
    case al_pairp(xa_be_leaf_rw_pending_f64(Ref, maps:get("params", Ref, nil))) of
        true -> fail;
        false -> xa_be_leaf_rw_f64_tx(Ref, nil, r5f)
    end.

%% Scan block `abn` after `p = (l.alloc sz hdr)` (`16 <= sz <= 64`, `sz mod 8 == 0`, `hdr != 4312`) for immutable
%% initialization stores `(l.store ty p off val_op)` strictly preceding a single tag `b = (l.tag p tbits)` (`tbits`
%% in `{1, 5}`), OR a completely dead allocation whose ONLY uses are initialization `l.store`s (after `l.tag` was DCE'd).
%% Returns `(b-or-nil tbits hdr fmap stores tag-inst-or-nil alloc-inst)` or nil.
xa_be_leaf_rw_r5s_info(Ref, Abn, P) ->
    Ai = xa_be_leaf_rw_dop(Ref, P, "l.alloc"),
    A0 = case al_truthy(Ai) of
        true -> xa_be_leaf_rw_arg(Ai, 0);
        false -> nil
    end,
    A1 = case al_truthy(Ai) of
        true -> xa_be_leaf_rw_arg(Ai, 1);
        false -> nil
    end,
    Sz = case ((is_list(A0) andalso A0 =/= []) andalso (al_car(A0) =:= 'imm-i')) of
        true -> al_nth(1, A0);
        false -> -1
    end,
    Hdr = case ((is_list(A1) andalso A1 =/= []) andalso (al_car(A1) =:= 'imm-i')) of
        true -> al_nth(1, A1);
        false -> nil
    end,
    case (not (al_truthy(Ai) andalso
        al_truthy(Hdr) andalso
        ((Hdr == 6152) orelse ((Hdr band 248) =:= 104)) andalso
        (Sz >= 16) andalso
        (Sz =< 64) andalso
        ((Sz band 7) =:= 0))) of
        true -> nil;
        false ->
            Is = xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, Abn)),
            Tail = xa_be_leaf_rw_r5s_after(Is, P),
            Sc = case al_truthy(Tail) of
                true -> xa_be_leaf_rw_r5s_scan(Tail, P, Sz, #{}, nil);
                false -> nil
            end,
            Nu = xa_be_leaf_rw_nuses(Ref, P),
            case (al_truthy(Sc) andalso
                al_truthy(al_nth(0, Sc)) andalso
                (Nu =:= al_wrap((xa_list_len(al_nth(3, Sc)) + 1)))) of
                true -> [al_nth(0, Sc), al_nth(1, Sc), Hdr, al_nth(2, Sc), al_nth(3, Sc), al_nth(4, Sc), Ai];
                false -> case (al_truthy(Sc) andalso al_null(al_nth(0, Sc)) andalso (Nu =:= xa_list_len(al_nth(3, Sc)))) of
                    true -> [nil, 0, Hdr, al_nth(2, Sc), al_nth(3, Sc), nil, Ai];
                    false -> nil
                end
            end
    end.

xa_be_leaf_rw_r5s_after(Is, P) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case (xa_be_leaf_rw_d0(al_car(Is)) =:= P) of
            true -> al_cdr(Is);
            false -> xa_be_leaf_rw_r5s_after(al_cdr(Is), P)
        end
    end.

xa_be_leaf_rw_r5s_scan(Is, P, Sz, Fmap, Sts) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> [nil, 0, Fmap, lists:reverse(Sts), nil];
        false ->
            I = al_car(Is),
            Op = xa_be_leaf_rw_op(I),
            case ((Op =:= "l.store") andalso al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 1), P))) of
                true -> Ta = xa_be_leaf_rw_arg(I, 0),
                Ty = case ((is_list(Ta) andalso Ta =/= []) andalso (al_car(Ta) =:= 'imm-type')) of
                    true -> al_str(al_nth(1, Ta));
                    false -> ""
                end,
                Oa = xa_be_leaf_rw_arg(I, 2),
                Off = case ((is_list(Oa) andalso Oa =/= []) andalso (al_car(Oa) =:= 'imm-i')) of
                    true -> al_nth(1, Oa);
                    false -> -1
                end,
                Vop = xa_be_leaf_rw_arg(I, 3),
                case (al_truthy(member(Ty, ["i64", "val", "f64"])) andalso
                    (Off >= 8) andalso
                    (Off < Sz) andalso
                    ((Off band 7) =:= 0) andalso
                    (not maps:is_key(Off, Fmap))) of
                    true -> xa_be_leaf_rw_r5s_scan(al_cdr(Is), P, Sz, al_put(Fmap, Off, al_cons(Ty, Vop)), al_cons(I, Sts));
                    false -> nil
                end;
                false -> case ((Op =:= "l.tag") andalso al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 0), P))) of
                    true -> Tb = xa_be_leaf_rw_arg(I, 1),
                    Tbits = case ((is_list(Tb) andalso Tb =/= []) andalso (al_car(Tb) =:= 'imm-i')) of
                        true -> al_nth(1, Tb);
                        false -> -1
                    end,
                    case ((Tbits =:= 1) orelse (Tbits =:= 5)) of
                        true -> [xa_be_leaf_rw_d0(I), Tbits, Fmap, lists:reverse(Sts), I];
                        false -> nil
                    end;
                    false -> xa_be_leaf_rw_r5s_scan(al_cdr(Is), P, Sz, Fmap, Sts)
                end
            end
    end.

%% True when every use of tagged value `b` is strictly a direct non-escaping read-only `l.load` or a tag-only
%% `l.val.bits` (whose uses are solely `(l.and w 7)` or `(l.eq|l.ne w imm)`): rejects all stores, calls, selects,
%% and terminator/block-param escapes that could alias and mutate a subtag-104 vector/struct.
xa_be_leaf_rw_r5s_immut_p(Ref, B, Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false ->
            S = al_car(Ss),
            Kind = al_nth(1, S),
            I = al_nth(2, S),
            Op = case (Kind =:= inst) of
                true -> xa_be_leaf_rw_op(I);
                false -> ""
            end,
            case (((Op =:= "l.load") andalso al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 1), B))) orelse
                ((Op =:= "l.val.bits") andalso
                    al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 0), B)) andalso
                    al_truthy(xa_be_leaf_rw_r5s_w_ok_p(xa_be_leaf_rw_d0(I), xa_be_leaf_rw_sites(Ref, xa_be_leaf_rw_d0(I)))))) of
                true ->
                    xa_be_leaf_rw_r5s_immut_p(Ref, B, al_cdr(Ss));
                false -> nil
            end
    end.

xa_be_leaf_rw_r5s_w_ok_p(W, Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false ->
            S = al_car(Ss),
            Kind = al_nth(1, S),
            I = al_nth(2, S),
            Op = case (Kind =:= inst) of
                true -> xa_be_leaf_rw_op(I);
                false -> ""
            end,
            As = case (Kind =:= inst) of
                true -> xa_air_inst_args(I);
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
            case (((Op =:= "l.and") andalso
                    ((al_truthy(xa_be_leaf_rw_var_p(A0, W)) andalso al_truthy(xa_be_leaf_rw_imm_p(A1, 7))) orelse
                        (al_truthy(xa_be_leaf_rw_var_p(A1, W)) andalso al_truthy(xa_be_leaf_rw_imm_p(A0, 7))))) orelse
                (((Op =:= "l.eq") orelse (Op =:= "l.ne")) andalso
                    ((al_truthy(xa_be_leaf_rw_var_p(A0, W)) andalso
                            (is_list(A1) andalso A1 =/= []) andalso
                            (al_car(A1) =:= 'imm-i')) orelse
                        (al_truthy(xa_be_leaf_rw_var_p(A1, W)) andalso
                            (is_list(A0) andalso A0 =/= []) andalso
                            (al_car(A0) =:= 'imm-i'))))) of
                true ->
                    xa_be_leaf_rw_r5s_w_ok_p(W, al_cdr(Ss));
                false -> nil
            end
    end.

%% Symbol name of `(h.const (imm-sym S))` defining `v`, or nil.
xa_be_leaf_rw_sym_const(Ref, O) ->
    Vn = xa_be_leaf_rw_vname(O),
    Wi = case al_truthy(Vn) of
        true -> xa_be_leaf_rw_dop(Ref, Vn, "l.val.bits");
        false -> nil
    end,
    Sv = case al_truthy(Wi) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Wi, 0));
        false -> Vn
    end,
    Ci = case al_truthy(Sv) of
        true -> xa_be_leaf_rw_dop(Ref, Sv, "h.const");
        false -> nil
    end,
    A0 = case al_truthy(Ci) of
        true -> xa_be_leaf_rw_arg(Ci, 0);
        false -> nil
    end,
    case ((is_list(A0) andalso A0 =/= []) andalso (al_car(A0) =:= 'imm-sym')) of
        true -> al_str(al_nth(1, A0));
        false -> nil
    end.

%% Fold `(l.eq|l.ne (l.val.bits (h.const (imm-sym S1))) (l.val.bits (h.const (imm-sym S2))))` on uses of forwarded `val` `d`.
xa_be_leaf_rw_r5s_fold_symeq(Ref, V) ->
    xa_be_leaf_rw_r5s_fsy_w(Ref, xa_be_leaf_rw_sites(Ref, V)).

xa_be_leaf_rw_r5s_fsy_w(Ref, Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Ref;
        false ->
            S = al_car(Ss),
            I = al_nth(2, S),
            case ((al_nth(1, S) =:= inst) andalso (xa_be_leaf_rw_op(I) =:= "l.val.bits")) of
                true ->
                    xa_be_leaf_rw_r5s_fsy_w(
                        xa_be_leaf_rw_r5s_fsy_c(Ref, xa_be_leaf_rw_sites(Ref, xa_be_leaf_rw_d0(I))),
                        al_cdr(Ss)
                    );
                false -> xa_be_leaf_rw_r5s_fsy_w(Ref, al_cdr(Ss))
            end
    end.

xa_be_leaf_rw_r5s_fsy_c(Ref, Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Ref;
        false ->
            S = al_car(Ss),
            I = al_nth(2, S),
            Op = case (al_nth(1, S) =:= inst) of
                true -> xa_be_leaf_rw_op(I);
                false -> ""
            end,
            case ((Op =:= "l.eq") orelse (Op =:= "l.ne")) of
                true ->
                    S0 = xa_be_leaf_rw_sym_const(Ref, xa_be_leaf_rw_arg(I, 0)),
                    S1 = xa_be_leaf_rw_sym_const(Ref, xa_be_leaf_rw_arg(I, 1)),
                    case (al_truthy(S0) andalso al_truthy(S1)) of
                        true ->
                            Eqp = (S0 =:= S1),
                            Kv = case (Op =:= "l.eq") of
                                true -> case al_truthy(Eqp) of
                                    true -> 1;
                                    false -> 0
                                end;
                                false -> case al_truthy(Eqp) of
                                    true -> 0;
                                    false -> 1
                                end
                            end,
                            Ni = xa_air_mk_inst(
                                xa_air_inst_dsts(I),
                                "l.eq",
                                [['imm-i', Kv], ['imm-i', 1]],
                                xa_air_inst_facts(I),
                                xa_air_inst_src(I),
                                xa_air_inst_attrs(I)
                            ),
                            xa_be_leaf_rw_r5s_fsy_c(xa_be_leaf_rw_repl_inst(Ref, al_nth(0, S), I, Ni), al_cdr(Ss));
                        false -> xa_be_leaf_rw_r5s_fsy_c(Ref, al_cdr(Ss))
                    end;
                false -> xa_be_leaf_rw_r5s_fsy_c(Ref, al_cdr(Ss))
            end
    end.

%% Forward dominated `l.load` and tag-check sites of fresh immutable allocation `b` (returns `(ref . changed-p)`).
xa_be_leaf_rw_r5s_fwd_sites(Ref, Idom, Abi, B, Tbits, Hdr, Fmap, Ss, Chg) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> al_cons(Ref, Chg);
        false ->
            S = al_car(Ss),
            Bn = al_nth(0, S),
            I = al_nth(2, S),
            Op = case (al_nth(1, S) =:= inst) of
                true -> xa_be_leaf_rw_op(I);
                false -> ""
            end,
            Bi = xa_be_leaf_iv_bidx(maps:get("an", Ref, nil), Bn),
            DomP = case al_truthy(Bi) of true -> xa_be_leaf_iv_dom_p(Idom, Abi, Bi); false -> nil end,
            case (al_truthy(DomP) andalso
                (Op =:= "l.load") andalso
                al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 1), B))) of
                true -> Ta = xa_be_leaf_rw_arg(I, 0),
                Ty = case ((is_list(Ta) andalso Ta =/= []) andalso (al_car(Ta) =:= 'imm-type')) of
                    true -> al_str(al_nth(1, Ta));
                    false -> ""
                end,
                Oa = xa_be_leaf_rw_arg(I, 2),
                Off = case ((is_list(Oa) andalso Oa =/= []) andalso (al_car(Oa) =:= 'imm-i')) of
                    true -> al_wrap((al_nth(1, Oa) + Tbits));
                    false -> -1
                end,
                Dn = xa_be_leaf_rw_d0(I),
                Rep = case ((Off =:= 0) andalso (Ty =:= "i64")) of
                    true -> ['imm-i', Hdr];
                    false -> case (maps:is_key(Off, Fmap) andalso (al_car(maps:get(Off, Fmap, nil)) =:= Ty)) of
                        true -> al_cdr(maps:get(Off, Fmap, nil));
                        false -> nil
                    end
                end,
                case (Rep =:= nil orelse Rep =:= []) of
                    true -> xa_be_leaf_rw_r5s_fwd_sites(Ref, Idom, Abi, B, Tbits, Hdr, Fmap, al_cdr(Ss), Chg);
                    false ->
                        R1 = xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(Ref, Dn, Rep), Dn, r5s),
                        Rv = xa_be_leaf_rw_vname(Rep),
                        R2 = case (al_truthy(Rv) andalso (Ty =:= "val")) of
                            true -> xa_be_leaf_rw_r5s_fold_symeq(R1, Rv);
                            false -> R1
                        end,
                        xa_be_leaf_rw_r5s_fwd_sites(R2, Idom, Abi, B, Tbits, Hdr, Fmap, al_cdr(Ss), true)
                end;
                false -> case (al_truthy(DomP) andalso
                    (Op =:= "l.val.bits") andalso
                    al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 0), B))) of
                    true -> Res = xa_be_leaf_rw_r5s_fold_tag(Ref, xa_be_leaf_rw_d0(I), Tbits),
                    xa_be_leaf_rw_r5s_fwd_sites(
                        al_car(Res),
                        Idom,
                        Abi,
                        B,
                        Tbits,
                        Hdr,
                        Fmap,
                        al_cdr(Ss),
                        case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(Res) end
                    );
                    false -> xa_be_leaf_rw_r5s_fwd_sites(Ref, Idom, Abi, B, Tbits, Hdr, Fmap, al_cdr(Ss), Chg)
                end
            end
    end.

xa_be_leaf_rw_r5s_fold_tag(Ref, W, Tbits) ->
    xa_be_leaf_rw_r5s_ft_a(Ref, xa_be_leaf_rw_sites(Ref, W), Tbits, nil).

xa_be_leaf_rw_r5s_ft_a(Ref, Ss, Tbits, Chg) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> al_cons(Ref, Chg);
        false ->
            S = al_car(Ss),
            I = al_nth(2, S),
            Op = case (al_nth(1, S) =:= inst) of
                true -> xa_be_leaf_rw_op(I);
                false -> ""
            end,
            case ((Op =:= "l.and") andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 1), 7))) of
                true -> R1 = xa_be_leaf_rw_r5s_ft_eq(Ref, xa_be_leaf_rw_sites(Ref, xa_be_leaf_rw_d0(I)), Tbits, Chg),
                xa_be_leaf_rw_r5s_ft_a(al_car(R1), al_cdr(Ss), Tbits, al_cdr(R1));
                false -> case (((Op =:= "l.eq") orelse (Op =:= "l.ne")) andalso
                    al_pairp(xa_be_leaf_rw_arg(I, 1)) andalso
                    (al_car(xa_be_leaf_rw_arg(I, 1)) =:= 'imm-i') andalso
                    (not (al_mod(al_nth(1, xa_be_leaf_rw_arg(I, 1)), 8) == Tbits))) of
                    true -> Kv = case (Op =:= "l.eq") of
                        true -> 0;
                        false -> 1
                    end,
                    Ni = xa_air_mk_inst(
                        xa_air_inst_dsts(I),
                        "l.eq",
                        [['imm-i', Kv], ['imm-i', 1]],
                        xa_air_inst_facts(I),
                        xa_air_inst_src(I),
                        xa_air_inst_attrs(I)
                    ),
                    xa_be_leaf_rw_r5s_ft_a(xa_be_leaf_rw_repl_inst(Ref, al_nth(0, S), I, Ni), al_cdr(Ss), Tbits, true);
                    false -> xa_be_leaf_rw_r5s_ft_a(Ref, al_cdr(Ss), Tbits, Chg)
                end
            end
    end.

xa_be_leaf_rw_r5s_ft_eq(Ref, Ss, Tbits, Chg) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> al_cons(Ref, Chg);
        false ->
            S = al_car(Ss),
            I = al_nth(2, S),
            Op = case (al_nth(1, S) =:= inst) of
                true -> xa_be_leaf_rw_op(I);
                false -> ""
            end,
            case (((Op =:= "l.eq") orelse (Op =:= "l.ne")) andalso
                al_pairp(xa_be_leaf_rw_arg(I, 1)) andalso
                (al_car(xa_be_leaf_rw_arg(I, 1)) =:= 'imm-i')) of
                true ->
                    K = al_nth(1, xa_be_leaf_rw_arg(I, 1)),
                    Eqp = (K == Tbits),
                    Kv = case (Op =:= "l.eq") of
                        true -> case al_truthy(Eqp) of
                            true -> 1;
                            false -> 0
                        end;
                        false -> case al_truthy(Eqp) of
                            true -> 0;
                            false -> 1
                        end
                    end,
                    Ni = xa_air_mk_inst(
                        xa_air_inst_dsts(I),
                        "l.eq",
                        [['imm-i', Kv], ['imm-i', 1]],
                        xa_air_inst_facts(I),
                        xa_air_inst_src(I),
                        xa_air_inst_attrs(I)
                    ),
                    xa_be_leaf_rw_r5s_ft_eq(xa_be_leaf_rw_repl_inst(Ref, al_nth(0, S), I, Ni), al_cdr(Ss), Tbits, true);
                false -> xa_be_leaf_rw_r5s_ft_eq(Ref, al_cdr(Ss), Tbits, Chg)
            end
    end.

%% (R5s) Scalar-replace a fresh immutable `l.alloc` `p` (cons pair tag 1 or struct/ADT tag 5): forwards all dominated
%% header/field `l.load`s and tag checks (plus interned symbol `l.eq`/`l.ne`), and deletes `b`, init `l.store`s, and `p`
%% once `b` has zero remaining uses.
xa_be_leaf_rw_r5s(Ref, P) ->
    D = xa_be_leaf_rw_def(Ref, P),
    Abn = case (al_truthy(D) andalso (not (al_cdr(D) =:= param))) of
        true -> al_car(D);
        false -> nil
    end,
    Info = case al_truthy(Abn) of
        true -> xa_be_leaf_rw_r5s_info(Ref, Abn, P);
        false -> nil
    end,
    case (Info =:= nil orelse Info =:= []) of
        true -> fail;
        false ->
            B = al_nth(0, Info),
            Tbits = al_nth(1, Info),
            Hdr = al_nth(2, Info),
            Fmap = al_nth(3, Info),
            Sts = al_nth(4, Info),
            Ti = al_nth(5, Info),
            Ai = al_nth(6, Info),
            case (B =:= nil orelse B =:= []) of
                true -> xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(xa_be_leaf_rw_del_insts(Ref, Abn, xa_append_fast(Sts, [Ai])), [r5s, P]));
                false ->
                    Bss = xa_be_leaf_rw_sites(Ref, B),
                    case (not al_truthy(xa_be_leaf_rw_r5s_immut_p(Ref, B, Bss))) of
                        true -> fail;
                        false ->
                            Ra = xa_be_leaf_rw_an(Ref),
                            Ref1 = al_car(Ra),
                            An = al_cdr(Ra),
                            Abi = case (An =:= fail) of
                                true -> nil;
                                false -> xa_be_leaf_iv_bidx(An, Abn)
                            end,
                            case (Abi =:= nil orelse Abi =:= []) of
                                true -> fail;
                                false ->
                                    Fw = xa_be_leaf_rw_r5s_fwd_sites(Ref1, maps:get("idom", An, nil), Abi, B, Tbits, Hdr, Fmap, Bss, nil),
                                    R1 = al_car(Fw),
                                    Chg = al_cdr(Fw),
                                    DeadP = (xa_be_leaf_rw_nuses(R1, B) =:= 0),
                                    R2 = case al_truthy(DeadP) of
                                        true -> xa_be_leaf_rw_del_insts(R1, Abn, al_cons(Ti, xa_append_fast(Sts, [Ai])));
                                        false -> R1
                                    end,
                                    case (al_truthy(Chg) orelse al_truthy(DeadP)) of
                                        true -> xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(R2, [r5s, P]));
                                        false -> fail
                                    end
                            end
                    end
            end
    end.

%% Insert new block `blk` into `ref` immediately after `after` in block order.
xa_be_leaf_rw_add_blk(Ref, After, Blk) ->
    R1 = xa_be_leaf_rw_put_blk(Ref, Blk),
    al_put(R1, "order", xa_be_leaf_rw_splice(maps:get("order", R1, nil), After, [After, xa_be_leaf_rb_name(Blk)])).

%% Static BigInt integer value of SSA name `n` (via `h.const (imm-data lbl)`), or nil.
xa_be_leaf_rw_r5u64a_big(Ref, N) ->
    Hi = case al_truthy(N) of
        true -> xa_be_leaf_rw_dop(Ref, N, "h.const");
        false -> nil
    end,
    A0 = case al_truthy(Hi) of
        true -> xa_be_leaf_rw_arg(Hi, 0);
        false -> nil
    end,
    Bigs = maps:get("bigs", Ref, nil),
    case ((is_list(A0) andalso A0 =/= []) andalso
        (al_car(A0) =:= 'imm-data') andalso
        is_map(Bigs) andalso
        maps:is_key(al_str(al_nth(1, A0)), Bigs)) of
        true -> maps:get(al_str(al_nth(1, A0)), Bigs, nil);
        false -> nil
    end.

%% Signed 64-bit two's-complement word `(imm-i s64)` of integer `v` in `[-2^63, 2^64 - 1]`.
xa_be_leaf_rw_r5u64a_imm(V) ->
    ['imm-i', al_car(xa_be_leaf_iv_word(V))].

%% True when `v` is an exact static `u64` constant in `[0, 2^64 - 1]`.
xa_be_leaf_rw_r5u64a_uconst(Ref, N) ->
    B = xa_be_leaf_rw_r5u64a_big(Ref, N),
    case (al_truthy(B) andalso (B >= 0) andalso (B =< 18446744073709551615)) of
        true -> B;
        false -> nil
    end.

%% True when `v` is an exact static signed `i64` constant in `[-2^63, 2^63 - 1]`.
xa_be_leaf_rw_r5u64a_sconst(Ref, N) ->
    B = xa_be_leaf_rw_r5u64a_big(Ref, N),
    case (al_truthy(B) andalso (B >= -9223372036854775808) andalso (B =< 9223372036854775807)) of
        true -> B;
        false -> nil
    end.

%% True when `n` is a proven fixnum (`Z`) at `bn`, returning `(lo_int . hi_int)` or nil.
xa_be_leaf_rw_r5u64a_fx_rng(An, Bn, N) ->
    Av = xa_be_leaf_rw_av(An, Bn, [var, N]),
    case al_truthy(xa_be_leaf_iv_z(Av)) of
        true -> al_cons(xa_be_leaf_iv_fdiv(xa_be_leaf_iv_lo(Av), 8), xa_be_leaf_iv_fdiv(xa_be_leaf_iv_hi(Av), 8));
        false -> nil
    end.

%% Extract tag-0 head `(fn cn c tt mv)` of a numeric-op diamond at `hn`, or nil.
xa_be_leaf_rw_r5u64a_head(Ref, Hn) ->
    H = xa_be_leaf_rw_blk(Ref, Hn),
    Ta = case (al_truthy(H) andalso (xa_be_leaf_rw_top(H) =:= "br")) of
        true -> xa_air_term_args(xa_be_leaf_rb_term(H));
        false -> nil
    end,
    C = case al_truthy(Ta) of
        true -> xa_be_leaf_rw_vname(al_car(Ta));
        false -> nil
    end,
    Ci = xa_be_leaf_rw_dop(Ref, C, "l.eq"),
    Tt = case (al_truthy(Ci) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ci, 1), 0))) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ci, 0));
        false -> nil
    end,
    Ti = xa_be_leaf_rw_dop(Ref, Tt, "l.and"),
    Mv = case (al_truthy(Ti) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ti, 1), 7))) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ti, 0));
        false -> nil
    end,
    Fn = case al_truthy(Ta) of
        true -> al_nth(1, al_nth(1, Ta));
        false -> nil
    end,
    Cn = case al_truthy(Ta) of
        true -> al_nth(1, al_nth(2, Ta));
        false -> nil
    end,
    case (al_truthy(Mv) andalso
        al_truthy(Fn) andalso
        al_truthy(Cn) andalso
        (not (Fn =:= Cn)) andalso
        al_null(al_nth(2, al_nth(1, Ta))) andalso
        al_null(al_nth(2, al_nth(2, Ta)))) of
        true -> [Fn, Cn, C, Tt, Mv];
        false -> nil
    end.

%% Extract `(rsym a b jn)` from a cold arithmetic block `cb`, or nil.
xa_be_leaf_rw_r5u64a_cold_call(Ref, Cb) ->
    Cis = case (al_truthy(Cb) andalso
        al_truthy(xa_be_leaf_rw_cold_p(Cb)) andalso
        (xa_be_leaf_rw_top(Cb) =:= "jump") andalso
        al_truthy(xa_be_leaf_rw_local_defs_p(Ref, Cb))) of
        true -> xa_be_leaf_rb_insts(Cb);
        false -> nil
    end,
    Call = case ((is_list(Cis) andalso Cis =/= []) andalso al_null(al_cdr(Cis))) of
        true -> al_car(Cis);
        false -> case ((is_list(Cis) andalso Cis =/= []) andalso
            al_pairp(al_cdr(Cis)) andalso
            al_null(al_cdr(al_cdr(Cis))) andalso
            (xa_be_leaf_rw_op(al_car(Cis)) =:= "h.const")) of
            true -> al_nth(1, Cis);
            false -> nil
        end
    end,
    Rsym = case (al_truthy(Call) andalso (xa_list_len(xa_air_inst_args(Call)) =:= 3)) of
        true -> xa_be_leaf_rw_rt_sym(Call);
        false -> ""
    end,
    Jn = case al_truthy(Call) of
        true -> xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(Cb), xa_be_leaf_rw_d0(Call));
        false -> nil
    end,
    A = case al_truthy(Jn) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Call, 1));
        false -> nil
    end,
    B = case al_truthy(Jn) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Call, 2));
        false -> nil
    end,
    case (al_truthy(A) andalso
        al_truthy(B) andalso
        al_truthy(xa_be_x64_leaf_in_p(Rsym, ["rt_div2", "rt_sub2", "rt_mul2", "rt_add2"]))) of
        true -> [Rsym, A, B, Jn];
        false -> nil
    end.

%% True when `c2` is a cold copy of `csig = (rsym a b jn)` (produced by R0 cold splitting).
xa_be_leaf_rw_r5u64a_same_cold_p(Ref, C2, Csig) ->
    S2 = xa_be_leaf_rw_r5u64a_cold_call(Ref, xa_be_leaf_rw_blk(Ref, C2)),
    case al_truthy(S2) of
        true ->
            case (al_nth(0, S2) =:= al_nth(0, Csig)) of
                true ->
                    case (al_nth(1, S2) =:= al_nth(1, Csig)) of
                        true ->
                            case (al_nth(3, S2) =:= al_nth(3, Csig)) of
                                true ->
                                    case (al_nth(2, S2) =:= al_nth(2, Csig)) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            begin
                                                K1 = xa_be_leaf_rw_u64_const(Ref, al_nth(2, Csig)),
                                                K2 = xa_be_leaf_rw_u64_const(Ref, al_nth(2, S2)),
                                                case al_truthy(K1) of
                                                    true ->
                                                        case al_truthy(K2) of true -> (al_nth(1, K1) == al_nth(1, K2)); false -> nil end;
                                                    false -> nil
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
    end.

%% True when every instruction destination defined in blocks `bs` is used ONLY inside blocks in `inm`.
xa_be_leaf_rw_r5u64a_defs_in_p(Ref, Bs, Inm) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> true;
        false ->
            case al_truthy(xa_be_leaf_rw_r5u64a_bdefs_ok_p(Ref, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Bs))), Inm)) of
                true ->
                    xa_be_leaf_rw_r5u64a_defs_in_p(Ref, al_cdr(Bs), Inm);
                false -> nil
            end
    end.

xa_be_leaf_rw_r5u64a_bdefs_ok_p(Ref, Is, Inm) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> true;
        false ->
            case al_truthy(xa_be_leaf_rw_r5u64a_ds_in_p(Ref, xa_air_inst_dsts(al_car(Is)), Inm)) of
                true ->
                    xa_be_leaf_rw_r5u64a_bdefs_ok_p(Ref, al_cdr(Is), Inm);
                false -> nil
            end
    end.

xa_be_leaf_rw_r5u64a_ds_in_p(Ref, Ds, Inm) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> true;
        false ->
            case al_truthy(xa_be_leaf_rw_r5u64a_ss_in_p(xa_be_leaf_rw_sites(Ref, xa_air_v_dst_name(al_car(Ds))), Inm)) of
                true ->
                    xa_be_leaf_rw_r5u64a_ds_in_p(Ref, al_cdr(Ds), Inm);
                false -> nil
            end
    end.

xa_be_leaf_rw_r5u64a_ss_in_p(Ss, Inm) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case maps:is_key(al_nth(0, al_car(Ss)), Inm) of
            true -> xa_be_leaf_rw_r5u64a_ss_in_p(al_cdr(Ss), Inm);
            false -> nil
        end
    end.

%% Collect all internal fast-arm and split-cold blocks of a binary arithmetic diamond starting at `fn`, verifying every
%% path exits ONLY to `cn` (or an R0 cold copy matching `csig`) or `jn` (1 arg), and all internal defs stay in diamond.
xa_be_leaf_rw_r5u64a_fblks(Ref, Hn, Fn, Cn, Jn, Csig, Wl, Seen, Colds, Fuel) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Fs = maps:keys(Seen),
        Cs = maps:keys(Colds),
        Inm = xa_be_leaf_rw_set_add(Seen, Cs),
        case al_truthy(xa_be_leaf_rw_r5u64a_defs_in_p(Ref, Fs, Inm)) of
            true -> al_cons(Fs, Cs);
            false -> nil
        end;
        false -> case (Fuel =< 0) of
            true -> nil;
            false -> Bn = al_car(Wl),
            B = xa_be_leaf_rw_blk(Ref, Bn),
            case ((B =:= nil orelse B =:= []) orelse
                (not al_truthy(xa_be_leaf_rw_r5u64a_preds_in_p(xa_be_leaf_rw_refs_to(Ref, Bn), Hn, Seen)))) of
                true -> nil;
                false ->
                    Top = xa_be_leaf_rw_top(B),
                    Ta = xa_air_term_args(xa_be_leaf_rb_term(B)),
                    Nx = case (Top =:= "jump") of
                        true -> [al_car(Ta)];
                        false -> case (Top =:= "br") of
                            true -> [al_nth(1, Ta), al_nth(2, Ta)];
                            false -> nil
                        end
                    end,
                    case (Nx =:= nil orelse Nx =:= []) of
                        true -> nil;
                        false ->
                            W1 = xa_be_leaf_rw_r5u64a_step_nx(Ref, Nx, Cn, Jn, Csig, Seen, Colds, al_cdr(Wl)),
                            case (W1 =:= bad) of
                                true -> nil;
                                false ->
                                    xa_be_leaf_rw_r5u64a_fblks(
                                        Ref,
                                        Hn,
                                        Fn,
                                        Cn,
                                        Jn,
                                        Csig,
                                        al_nth(0, W1),
                                        al_nth(1, W1),
                                        al_nth(2, W1),
                                        al_wrap((Fuel - 1))
                                    )
                            end
                    end
            end
        end
    end.

xa_be_leaf_rw_r5u64a_preds_in_p(Rs, Hn, Seen) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> true;
        false -> case ((al_nth(0, al_car(Rs)) =:= Hn) orelse maps:is_key(al_nth(0, al_car(Rs)), Seen)) of
            true -> xa_be_leaf_rw_r5u64a_preds_in_p(al_cdr(Rs), Hn, Seen);
            false -> nil
        end
    end.

xa_be_leaf_rw_r5u64a_step_nx(Ref, Refs, Cn, Jn, Csig, Seen, Colds, Wl) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> [Wl, Seen, Colds];
        false ->
            R = al_car(Refs),
            T0 = case ((is_list(R) andalso R =/= []) andalso (al_car(R) =:= 'blk-ref')) of
                true -> al_nth(1, R);
                false -> nil
            end,
            As = case al_truthy(T0) of
                true -> al_nth(2, R);
                false -> nil
            end,
            case (T0 =:= nil orelse T0 =:= []) of
                true -> bad;
                false -> case ((T0 =:= Cn) andalso (As =:= nil orelse As =:= [])) of
                    true -> xa_be_leaf_rw_r5u64a_step_nx(Ref, al_cdr(Refs), Cn, Jn, Csig, Seen, Colds, Wl);
                    false -> case ((As =:= nil orelse As =:= []) andalso
                        al_truthy(xa_be_leaf_rw_r5u64a_same_cold_p(Ref, T0, Csig))) of
                        true -> xa_be_leaf_rw_r5u64a_step_nx(Ref, al_cdr(Refs), Cn, Jn, Csig, Seen, al_put(Colds, T0, true), Wl);
                        false -> case ((T0 =:= Jn) andalso (is_list(As) andalso As =/= []) andalso al_null(al_cdr(As))) of
                            true -> xa_be_leaf_rw_r5u64a_step_nx(Ref, al_cdr(Refs), Cn, Jn, Csig, Seen, Colds, Wl);
                            false -> case ((As =:= nil orelse As =:= []) andalso maps:is_key(T0, Seen)) of
                                true -> xa_be_leaf_rw_r5u64a_step_nx(Ref, al_cdr(Refs), Cn, Jn, Csig, Seen, Colds, Wl);
                                false -> case (As =:= nil orelse As =:= []) of
                                    true -> xa_be_leaf_rw_r5u64a_step_nx(
                                        Ref,
                                        al_cdr(Refs),
                                        Cn,
                                        Jn,
                                        Csig,
                                        al_put(Seen, T0, true),
                                        Colds,
                                        al_cons(T0, Wl)
                                    );
                                    false -> bad
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Verify every cold block in `cblks` has predecessors strictly inside `{hn} U fblks U cblks`, and every external
%% predecessor of join `jn` (outside the diamond) passes a same-sort `'s`/`'u` value or matching static 64-bit BigInt.
xa_be_leaf_rw_r5u64a_rsort(Ref, Rsym, B) ->
    case (Rsym =:= "rt_add2") of
        true -> s;
        false -> case ((Rsym =:= "rt_sub2") andalso al_null(xa_be_leaf_rw_r5u64a_big(Ref, B))) of
            true -> s;
            false -> u
        end
    end.

xa_be_leaf_rw_r5u64a_closed_dia_p(Ref, Hn, Cblks, Jn, Fblks, Cm, St) ->
    Okm = xa_be_leaf_rw_set_add(xa_be_leaf_rw_set_add(al_put(#{}, Hn, true), Fblks), Cblks),
    case al_truthy(xa_be_leaf_rw_r5u64a_cpreds_ok_p(Ref, Cblks, Okm)) of
        true ->
            xa_be_leaf_rw_r5u64a_jpreds_ok_p(Ref, xa_be_leaf_rw_refs_to(Ref, Jn), Okm, Cm, St);
        false -> nil
    end.

xa_be_leaf_rw_r5u64a_jpreds_ok_p(Ref, Rs, Okm, Cm, St) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> true;
        false ->
            R = al_car(Rs),
            P = al_nth(0, R),
            As = al_nth(2, R),
            Vn = case ((is_list(As) andalso As =/= []) andalso al_null(al_cdr(As))) of
                true -> xa_be_leaf_rw_vname(al_car(As));
                false -> nil
            end,
            case (maps:is_key(P, Okm) orelse
                (al_truthy(Vn) andalso
                    ((maps:is_key(Vn, Cm) andalso (maps:get(Vn, Cm, nil) =:= St)) orelse
                        ((St =:= s) andalso (not al_null(xa_be_leaf_rw_r5u64a_sconst(Ref, Vn)))) orelse
                        ((St =:= u) andalso (not al_null(xa_be_leaf_rw_r5u64a_uconst(Ref, Vn))))))) of
                true ->
                    xa_be_leaf_rw_r5u64a_jpreds_ok_p(Ref, al_cdr(Rs), Okm, Cm, St);
                false -> nil
            end
    end.

xa_be_leaf_rw_r5u64a_cpreds_ok_p(Ref, Cs, Okm) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_rw_r5u64a_ss_in_p(xa_be_leaf_rw_refs_to(Ref, al_car(Cs)), Okm)) of
            true -> xa_be_leaf_rw_r5u64a_cpreds_ok_p(Ref, al_cdr(Cs), Okm);
            false -> nil
        end
    end.

%% True when `hn` is a cold block still targeted by a `br` diamond (so diamond matching owns it, not straight-line).
xa_be_leaf_rw_r5u64a_in_br_dia_p(Ref, Hn, B) ->
    case al_truthy(xa_be_leaf_rw_cold_p(B)) of
        true ->
            xa_be_leaf_rw_r5u64a_any_br_pred_p(Ref, xa_be_leaf_rw_refs_to(Ref, Hn));
        false -> nil
    end.

xa_be_leaf_rw_r5u64a_any_br_pred_p(Ref, Rs) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> nil;
        false -> case (xa_be_leaf_rw_top(xa_be_leaf_rw_blk(Ref, al_nth(0, al_car(Rs)))) =:= "br") of
            true -> true;
            false -> xa_be_leaf_rw_r5u64a_any_br_pred_p(Ref, al_cdr(Rs))
        end
    end.

%% Match a straight-line (post-R1bt) `call.rt` (`rt_div2`/`rt_sub2`/`rt_add2`) in block `hn`, returning
%% `(kind sort hn call-inst dst nil a b extra)` or nil.
xa_be_leaf_rw_r5u64a_sline(Ref, An, Tch, Cm, Hn) ->
    B = xa_be_leaf_rw_blk(Ref, Hn),
    Is = case (al_truthy(B) andalso (not al_truthy(xa_be_leaf_rw_r5u64a_in_br_dia_p(Ref, Hn, B)))) of
        true -> xa_be_leaf_rb_insts(B);
        false -> nil
    end,
    xa_be_leaf_rw_r5u64a_sl_is(Ref, An, Tch, Cm, Hn, Is).

xa_be_leaf_rw_r5u64a_sl_is(Ref, An, Tch, Cm, Hn, Is) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false ->
            I = al_car(Is),
            Rsym = case (xa_list_len(xa_air_inst_args(I)) =:= 3) of
                true -> xa_be_leaf_rw_rt_sym(I);
                false -> ""
            end,
            Dn = case al_truthy(xa_be_x64_leaf_in_p(Rsym, ["rt_div2", "rt_sub2", "rt_add2"])) of
                true -> xa_be_leaf_rw_d0(I);
                false -> nil
            end,
            case ((Dn =:= nil orelse Dn =:= []) orelse maps:is_key(Dn, Cm)) of
                true -> xa_be_leaf_rw_r5u64a_sl_is(Ref, An, Tch, Cm, Hn, al_cdr(Is));
                false ->
                    A = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(I, 1)),
                    B = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(I, 2)),
                    Au = case al_truthy(A) of
                        true ->
                            ((maps:is_key(A, Cm) andalso (maps:get(A, Cm, nil) =:= u)) orelse
                                (not al_null(xa_be_leaf_rw_r5u64a_uconst(Ref, A))));
                        false -> nil
                    end,
                    Bu = case al_truthy(B) of
                        true ->
                            (maps:is_key(B, Cm) andalso (maps:get(B, Cm, nil) =:= u));
                        false -> nil
                    end,
                    Ar = case al_truthy(A) of
                        true -> xa_be_leaf_rw_r5u64a_fx_rng(An, Hn, A);
                        false -> nil
                    end,
                    Br = case al_truthy(B) of
                        true -> xa_be_leaf_rw_r5u64a_fx_rng(An, Hn, B);
                        false -> nil
                    end,
                    Ab = case al_truthy(A) of
                        true -> xa_be_leaf_rw_r5u64a_big(Ref, A);
                        false -> nil
                    end,
                    Bb = case al_truthy(B) of
                        true -> xa_be_leaf_rw_r5u64a_big(Ref, B);
                        false -> nil
                    end,
                    case ((Rsym =:= "rt_div2") andalso al_truthy(Au) andalso (al_truthy(Bu) orelse al_truthy(Br))) of
                        true -> [
                            'sl-udiv',
                            u,
                            Hn,
                            I,
                            Dn,
                            nil,
                            A,
                            B,
                            al_cons(case al_truthy(Bu) of
                                true -> u;
                                false -> fx
                            end, true)
                        ];
                        false -> case ((Rsym =:= "rt_sub2") andalso
                            al_truthy(Ar) andalso
                            al_truthy(Bb) andalso
                            ((al_car(Ar) - Bb) >= 0) andalso
                            ((al_cdr(Ar) - Bb) =< 18446744073709551615)) of
                            true -> ['sl-usub', u, Hn, I, Dn, nil, A, B, Bb];
                            false -> case ((Rsym =:= "rt_add2") andalso
                                al_truthy(Ab) andalso
                                (Ab == -9223372036854775808) andalso
                                al_truthy(Bu)) of
                                true -> ['sl-sadd', s, Hn, I, Dn, nil, B, A, Ab];
                                false -> case ((Rsym =:= "rt_add2") andalso
                                    al_truthy(Bb) andalso
                                    (Bb == -9223372036854775808) andalso
                                    maps:is_key(A, Cm) andalso
                                    (maps:get(A, Cm, nil) =:= u)) of
                                    true -> ['sl-sadd', s, Hn, I, Dn, nil, A, B, Bb];
                                    false -> xa_be_leaf_rw_r5u64a_sl_is(Ref, An, Tch, Cm, Hn, al_cdr(Is))
                                end
                            end
                        end
                    end
            end
    end.

%% True when operand `o` is the tagged word of SSA `val` `v` (`l.val.bits v` or `(imm-i 8*k)` for fixnum `h.const k`).
xa_be_leaf_rw_r5u64a_wop_p(Ref, O, V) ->
    case (not (is_list(O) andalso O =/= [])) of
        true -> nil;
        false -> case (al_car(O) =:= var) of
            true -> xa_be_leaf_rw_word_of_p(Ref, al_nth(1, O), V);
            false -> case ((al_car(O) =:= 'imm-i') andalso is_number(al_nth(1, O))) of
                true -> Hi = xa_be_leaf_rw_dop(Ref, V, "h.const"),
                A0 = case al_truthy(Hi) of
                    true -> xa_be_leaf_rw_arg(Hi, 0);
                    false -> nil
                end,
                case (is_list(A0) andalso A0 =/= []) of
                    true ->
                        case (al_car(A0) =:= 'imm-i') of
                            true ->
                                case is_number(al_nth(1, A0)) of
                                    true ->
                                        case al_truthy(xa_be_leaf_iv_fix_p(al_nth(1, A0))) of
                                            true ->
                                                (al_nth(1, O) == (8 * al_nth(1, A0)));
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

%% True when operand `o` is the untagged `i64` fixnum value of `v` (`(l.sar (word v) 3)` or `(imm-i k)` for `h.const k`).
xa_be_leaf_rw_r5u64a_rop_p(Ref, O, V) ->
    case (not (is_list(O) andalso O =/= [])) of
        true -> nil;
        false -> case (al_car(O) =:= var) of
            true -> Si = xa_be_leaf_rw_dop(Ref, al_nth(1, O), "l.sar"),
            case al_truthy(Si) of
                true ->
                    case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Si, 1), 3)) of
                        true ->
                            xa_be_leaf_rw_r5u64a_wop_p(Ref, xa_be_leaf_rw_arg(Si, 0), V);
                        false -> nil
                    end;
                false -> nil
            end;
            false -> case ((al_car(O) =:= 'imm-i') andalso is_number(al_nth(1, O))) of
                true -> Hi = xa_be_leaf_rw_dop(Ref, V, "h.const"),
                A0 = case al_truthy(Hi) of
                    true -> xa_be_leaf_rw_arg(Hi, 0);
                    false -> nil
                end,
                case (is_list(A0) andalso A0 =/= []) of
                    true ->
                        case (al_car(A0) =:= 'imm-i') of
                            true ->
                                case is_number(al_nth(1, A0)) of
                                    true ->
                                        case al_truthy(xa_be_leaf_iv_fix_p(al_nth(1, A0))) of
                                            true ->
                                                (al_nth(1, O) == al_nth(1, A0));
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

%% True when `v` is a static 61-bit fixnum `(h.const (imm-i k))`.
xa_be_leaf_rw_r5u64a_fixconst_p(Ref, V) ->
    Hi = xa_be_leaf_rw_dop(Ref, V, "h.const"),
    A0 = case al_truthy(Hi) of
        true -> xa_be_leaf_rw_arg(Hi, 0);
        false -> nil
    end,
    case (is_list(A0) andalso A0 =/= []) of
        true ->
            case (al_car(A0) =:= 'imm-i') of
                true ->
                    case is_number(al_nth(1, A0)) of true -> xa_be_leaf_iv_fix_p(al_nth(1, A0)); false -> nil end;
                false -> nil
            end;
        false -> nil
    end.

%% True when diamond head tag word `mv` proves both `a` and `b` are tag-0 fixnums on the true edge of `(l.eq (l.and mv 7) 0)`.
xa_be_leaf_rw_r5u64a_mv_ok_p(Ref, An, Hn, Mv, A, B) ->
    Oi = xa_be_leaf_rw_dop(Ref, Mv, "l.or"),
    case (al_truthy(Oi) andalso (xa_list_len(xa_air_inst_args(Oi)) =:= 2)) of
        true -> O0 = xa_be_leaf_rw_arg(Oi, 0),
        O1 = xa_be_leaf_rw_arg(Oi, 1),
        case case al_truthy(xa_be_leaf_rw_r5u64a_wop_p(Ref, O0, A)) of
            true ->
                xa_be_leaf_rw_r5u64a_wop_p(Ref, O1, B);
            false -> nil
        end of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case al_truthy(xa_be_leaf_rw_r5u64a_wop_p(Ref, O0, B)) of
                    true ->
                        xa_be_leaf_rw_r5u64a_wop_p(Ref, O1, A);
                    false -> nil
                end
        end;
        false -> case (al_truthy(xa_be_leaf_rw_r5u64a_wop_p(Ref, [var, Mv], A)) andalso
            ((not al_null(xa_be_leaf_rw_r5u64a_fx_rng(An, Hn, B))) orelse
                al_truthy(xa_be_leaf_rw_r5u64a_fixconst_p(Ref, B)))) of
            true -> true;
            false -> case (al_truthy(xa_be_leaf_rw_r5u64a_wop_p(Ref, [var, Mv], B)) andalso
                ((not al_null(xa_be_leaf_rw_r5u64a_fx_rng(An, Hn, A))) orelse
                    al_truthy(xa_be_leaf_rw_r5u64a_fixconst_p(Ref, A)))) of
                true -> true;
                false -> nil
            end
        end
    end.

%% True when `q` is directly `(l.sdiv ra rb)` matching `(a, b)`.
xa_be_leaf_rw_r5u64a_sdiv_inst_p(Ref, Q, A, B) ->
    Qi = case al_truthy(Q) of
        true -> xa_be_leaf_rw_dop(Ref, Q, "l.sdiv");
        false -> nil
    end,
    case al_truthy(Qi) of
        true ->
            case al_truthy(xa_be_leaf_rw_r5u64a_rop_p(Ref, xa_be_leaf_rw_arg(Qi, 0), A)) of
                true ->
                    xa_be_leaf_rw_r5u64a_rop_p(Ref, xa_be_leaf_rw_arg(Qi, 1), B);
                false -> nil
            end;
        false -> nil
    end.

%% True when `q` is `(l.sdiv ra rb)` or its floored-division adjustment (`l.add q0 mask` or `l.select`) matching `(a, b)`.
xa_be_leaf_rw_r5u64a_sdiv_of_p(Ref, Q, A, B) ->
    Qi = case al_truthy(Q) of
        true -> xa_be_leaf_rw_dinst(Ref, Q);
        false -> nil
    end,
    case (Qi =:= nil orelse Qi =:= []) of
        true -> nil;
        false -> case (xa_be_leaf_rw_op(Qi) =:= "l.sdiv") of
            true -> xa_be_leaf_rw_r5u64a_sdiv_inst_p(Ref, Q, A, B);
            false -> case (xa_be_leaf_rw_op(Qi) =:= "l.add") of
                true -> case xa_be_leaf_rw_r5u64a_sdiv_inst_p(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Qi, 0)), A, B) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xa_be_leaf_rw_r5u64a_sdiv_inst_p(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Qi, 1)), A, B)
                end;
                false -> case (xa_be_leaf_rw_op(Qi) =:= "l.select") of
                    true -> Q1 = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Qi, 1)),
                    Q2 = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Qi, 2)),
                    case xa_be_leaf_rw_r5u64a_sdiv_inst_p(Ref, Q2, A, B) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xa_be_leaf_rw_r5u64a_sdiv_inst_p(Ref, Q1, A, B)
                    end;
                    false -> nil
                end
            end
        end
    end.

%% True when fast-arm result `vout` passed to join `jn` computes the exact fixnum op matching `rsym` on `(a, b)`.
xa_be_leaf_rw_r5u64a_fval_ok_p(Ref, Vout, Rsym, A, B) ->
    Vn = xa_be_leaf_rw_vname(Vout),
    Fi = xa_be_leaf_rw_dop(Ref, Vn, "l.fix.word"),
    Rw = case al_truthy(Fi) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Fi, 0));
        false -> nil
    end,
    Ri = case al_truthy(Rw) of
        true -> xa_be_leaf_rw_dinst(Ref, Rw);
        false -> nil
    end,
    Rop = case al_truthy(Ri) of
        true -> xa_be_leaf_rw_op(Ri);
        false -> ""
    end,
    case (Ri =:= nil orelse Ri =:= []) of
        true -> nil;
        false -> case ((Rsym =:= "rt_add2") andalso ((Rop =:= "l.add.ovf") orelse (Rop =:= "l.add"))) of
            true -> O0 = xa_be_leaf_rw_arg(Ri, 0),
            O1 = xa_be_leaf_rw_arg(Ri, 1),
            case case al_truthy(xa_be_leaf_rw_r5u64a_wop_p(Ref, O0, A)) of
                true ->
                    xa_be_leaf_rw_r5u64a_wop_p(Ref, O1, B);
                false -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(xa_be_leaf_rw_r5u64a_wop_p(Ref, O0, B)) of
                        true ->
                            xa_be_leaf_rw_r5u64a_wop_p(Ref, O1, A);
                        false -> nil
                    end
            end;
            false -> case ((Rsym =:= "rt_sub2") andalso ((Rop =:= "l.sub.ovf") orelse (Rop =:= "l.sub"))) of
                true -> case al_truthy(xa_be_leaf_rw_r5u64a_wop_p(Ref, xa_be_leaf_rw_arg(Ri, 0), A)) of
                    true ->
                        xa_be_leaf_rw_r5u64a_wop_p(Ref, xa_be_leaf_rw_arg(Ri, 1), B);
                    false -> nil
                end;
                false -> case ((Rsym =:= "rt_mul2") andalso ((Rop =:= "l.mul.ovf") orelse (Rop =:= "l.mul"))) of
                    true -> O0_1 = xa_be_leaf_rw_arg(Ri, 0),
                    O1_1 = xa_be_leaf_rw_arg(Ri, 1),
                    case case al_truthy(xa_be_leaf_rw_r5u64a_rop_p(Ref, O0_1, A)) of
                        true ->
                            xa_be_leaf_rw_r5u64a_wop_p(Ref, O1_1, B);
                        false -> nil
                    end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case case al_truthy(xa_be_leaf_rw_r5u64a_wop_p(Ref, O0_1, A)) of
                                true ->
                                    xa_be_leaf_rw_r5u64a_rop_p(Ref, O1_1, B);
                                false -> nil
                            end of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case case al_truthy(xa_be_leaf_rw_r5u64a_rop_p(Ref, O0_1, B)) of
                                        true ->
                                            xa_be_leaf_rw_r5u64a_wop_p(Ref, O1_1, A);
                                        false -> nil
                                    end of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case al_truthy(xa_be_leaf_rw_r5u64a_wop_p(Ref, O0_1, B)) of
                                                true ->
                                                    xa_be_leaf_rw_r5u64a_rop_p(Ref, O1_1, A);
                                                false -> nil
                                            end
                                    end
                            end
                    end;
                    false -> case (Rsym =:= "rt_div2") of
                        true -> case ((Rop =:= "l.shl") andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ri, 1), 3))) of
                            true -> xa_be_leaf_rw_r5u64a_sdiv_of_p(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ri, 0)), A, B);
                            false -> case ((Rop =:= "l.and") andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ri, 1), -8))) of
                                true -> Si = xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ri, 0)), "l.sar"),
                                K = case (al_truthy(Si) andalso
                                    al_pairp(xa_be_leaf_rw_arg(Si, 1)) andalso
                                    (al_car(xa_be_leaf_rw_arg(Si, 1)) =:= 'imm-i')) of
                                    true -> al_nth(1, xa_be_leaf_rw_arg(Si, 1));
                                    false -> -1
                                end,
                                Bc = xa_be_leaf_rw_u64_const(Ref, B),
                                case al_truthy(Si) of
                                    true ->
                                        case al_truthy(Bc) of
                                            true ->
                                                case (K >= 1) of
                                                    true ->
                                                        case (K =< 60) of
                                                            true ->
                                                                case (al_nth(1, Bc) == xa_be_leaf_iv_pow2(K)) of
                                                                    true ->
                                                                        xa_be_leaf_rw_r5u64a_wop_p(Ref, xa_be_leaf_rw_arg(Si, 0), A);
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
                end
            end
        end
    end.

%% True when every block in `fblks` contains only pure (or `l.sdiv`/`l.srem` for `rt_div2`) ops and every edge to `jn`
%% passes the matching fixnum computation on `(a, b)`.
xa_be_leaf_rw_r5u64a_fblks_ok_p(Ref, Fblks, Jn, Rsym, A, B) ->
    case (Fblks =:= nil orelse Fblks =:= []) of
        true -> true;
        false ->
            Blk = xa_be_leaf_rw_blk(Ref, al_car(Fblks)),
            case al_truthy(Blk) of
                true ->
                    case al_truthy(xa_be_leaf_rw_r5u64a_fis_ok_p(xa_be_leaf_rb_insts(Blk), (Rsym =:= "rt_div2"))) of
                        true ->
                            case al_truthy(xa_be_leaf_rw_r5u64a_frefs_ok_p(
                                Ref,
                                xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(Blk)),
                                Jn,
                                Rsym,
                                A,
                                B
                            )) of
                                true ->
                                    xa_be_leaf_rw_r5u64a_fblks_ok_p(Ref, al_cdr(Fblks), Jn, Rsym, A, B);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

xa_be_leaf_rw_r5u64a_fis_ok_p(Is, DivP) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> true;
        false -> case (al_truthy(xa_be_leaf_rw_pure_p(al_car(Is))) orelse
            (al_truthy(DivP) andalso
                ((xa_be_leaf_rw_op(al_car(Is)) =:= "l.sdiv") orelse (xa_be_leaf_rw_op(al_car(Is)) =:= "l.srem")))) of
            true -> xa_be_leaf_rw_r5u64a_fis_ok_p(al_cdr(Is), DivP);
            false -> nil
        end
    end.

xa_be_leaf_rw_r5u64a_frefs_ok_p(Ref, Rs, Jn, Rsym, A, B) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> true;
        false -> case (al_nth(1, al_car(Rs)) =:= Jn) of
            true -> case al_pairp(al_nth(2, al_car(Rs))) of
                true ->
                    case al_null(al_cdr(al_nth(2, al_car(Rs)))) of
                        true ->
                            case al_truthy(xa_be_leaf_rw_r5u64a_fval_ok_p(Ref, al_car(al_nth(2, al_car(Rs))), Rsym, A, B)) of
                                true ->
                                    xa_be_leaf_rw_r5u64a_frefs_ok_p(Ref, al_cdr(Rs), Jn, Rsym, A, B);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
            false -> xa_be_leaf_rw_r5u64a_frefs_ok_p(Ref, al_cdr(Rs), Jn, Rsym, A, B)
        end
    end.

%% True when comparison fast arm `fb` contains only pure ops and its `br` condition `fc` matches `rsym` on `(a, b)`.
xa_be_leaf_rw_r5u64a_cmp_fb_ok_p(Ref, Fb, Fc, Rsym, A, B) ->
    Fci = xa_be_leaf_rw_dinst(Ref, xa_be_leaf_rw_vname(Fc)),
    Fop = case al_truthy(Fci) of
        true -> xa_be_leaf_rw_op(Fci);
        false -> ""
    end,
    Exp = xa_be_leaf_rw_r5u64a_cmp_op(Rsym, nil),
    Flp = case (Exp =:= "l.lt") of
        true -> "l.gt";
        false -> case (Exp =:= "l.le") of
            true -> "l.ge";
            false -> case (Exp =:= "l.gt") of
                true -> "l.lt";
                false -> case (Exp =:= "l.ge") of
                    true -> "l.le";
                    false -> case (Exp =:= "l.eq") of
                        true -> "l.eq";
                        false -> nil
                    end
                end
            end
        end
    end,
    case al_truthy(Fci) of
        true ->
            case al_truthy(xa_be_leaf_rw_r5u64a_fis_ok_p(xa_be_leaf_rb_insts(Fb), nil)) of
                true ->
                    case (xa_list_len(xa_air_inst_args(Fci)) =:= 2) of
                        true ->
                            begin
                                O0 = xa_be_leaf_rw_arg(Fci, 0),
                                O1 = xa_be_leaf_rw_arg(Fci, 1),
                                case case (Fop =:= Exp) of
                                    true ->
                                        case case al_truthy(xa_be_leaf_rw_r5u64a_wop_p(Ref, O0, A)) of
                                            true ->
                                                xa_be_leaf_rw_r5u64a_wop_p(Ref, O1, B);
                                            false -> nil
                                        end of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                case al_truthy(xa_be_leaf_rw_r5u64a_rop_p(Ref, O0, A)) of
                                                    true ->
                                                        xa_be_leaf_rw_r5u64a_rop_p(Ref, O1, B);
                                                    false -> nil
                                                end
                                        end;
                                    false -> nil
                                end of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        case (Fop =:= Flp) of
                                            true ->
                                                case case al_truthy(xa_be_leaf_rw_r5u64a_wop_p(Ref, O0, B)) of
                                                    true ->
                                                        xa_be_leaf_rw_r5u64a_wop_p(Ref, O1, A);
                                                    false -> nil
                                                end of
                                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                    _ ->
                                                        case al_truthy(xa_be_leaf_rw_r5u64a_rop_p(Ref, O0, B)) of
                                                            true ->
                                                                xa_be_leaf_rw_r5u64a_rop_p(Ref, O1, A);
                                                            false -> nil
                                                        end
                                                end;
                                            false -> nil
                                        end
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Match one 64-bit arithmetic diamond (or post-R1bt straight-line call) at `hn` under `an`, `tch`, and `cm`.
%% Returns `(kind sort hn jn-or-inst jp dead-blks a b c-extra)` or nil.
xa_be_leaf_rw_r5u64a_arith(Ref, An, Tch, Cm, Hn) ->
    Hd = xa_be_leaf_rw_r5u64a_head(Ref, Hn),
    case (Hd =:= nil orelse Hd =:= []) of
        true -> xa_be_leaf_rw_r5u64a_sline(Ref, An, Tch, Cm, Hn);
        false ->
            Fn = al_nth(0, Hd),
            Cn = al_nth(1, Hd),
            Mv = al_nth(4, Hd),
            Cb = xa_be_leaf_rw_blk(Ref, Cn),
            Csig = xa_be_leaf_rw_r5u64a_cold_call(Ref, Cb),
            Rsym = case al_truthy(Csig) of
                true -> al_nth(0, Csig);
                false -> ""
            end,
            A = case al_truthy(Csig) of
                true -> al_nth(1, Csig);
                false -> nil
            end,
            B = case al_truthy(Csig) of
                true -> al_nth(2, Csig);
                false -> nil
            end,
            Jn = case al_truthy(Csig) of
                true -> al_nth(3, Csig);
                false -> nil
            end,
            Jb = case al_truthy(Jn) of
                true -> xa_be_leaf_rw_blk(Ref, Jn);
                false -> nil
            end,
            Jps = case al_truthy(Jb) of
                true -> xa_be_leaf_rb_params(Jb);
                false -> nil
            end,
            Jp = case ((is_list(Jps) andalso Jps =/= []) andalso
                al_null(al_cdr(Jps)) andalso
                (al_str(xa_air_v_param_type(al_car(Jps))) =:= "val")) of
                true -> xa_air_v_param_name(al_car(Jps));
                false -> nil
            end,
            Fres = case (al_truthy(Jp) andalso al_truthy(xa_be_leaf_rw_r5u64a_mv_ok_p(Ref, An, Hn, Mv, A, B))) of
                true ->
                    xa_be_leaf_rw_r5u64a_fblks(
                        Ref,
                        Hn,
                        Fn,
                        Cn,
                        Jn,
                        Csig,
                        [Fn],
                        al_put(#{}, Fn, true),
                        al_put(#{}, Cn, true),
                        8
                    );
                false -> nil
            end,
            Fblks = case al_truthy(Fres) of
                true -> al_car(Fres);
                false -> nil
            end,
            Cblks = case al_truthy(Fres) of
                true -> al_cdr(Fres);
                false -> nil
            end,
            case ((Fres =:= nil orelse Fres =:= []) orelse
                (not al_truthy(xa_be_leaf_rw_r5u64a_fblks_ok_p(Ref, Fblks, Jn, Rsym, A, B))) orelse
                (not al_truthy(xa_be_leaf_rw_r5u64a_closed_dia_p(
                    Ref,
                    Hn,
                    Cblks,
                    Jn,
                    Fblks,
                    Cm,
                    xa_be_leaf_rw_r5u64a_rsort(Ref, Rsym, B)
                )))) of
                true ->
                    case (Csig =:= nil orelse Csig =:= []) of
                        true -> xa_be_leaf_rw_r5u64a_sline(Ref, An, Tch, Cm, Hn);
                        false -> nil
                    end;
                false ->
                    Dead = xa_append_fast(Cblks, Fblks),
                    Au = ((maps:is_key(A, Cm) andalso (maps:get(A, Cm, nil) =:= u)) orelse
                        (not al_null(xa_be_leaf_rw_r5u64a_uconst(Ref, A)))),
                    Bu = (maps:is_key(B, Cm) andalso (maps:get(B, Cm, nil) =:= u)),
                    As = (maps:is_key(A, Cm) andalso (maps:get(A, Cm, nil) =:= s)),
                    Ar = xa_be_leaf_rw_r5u64a_fx_rng(An, Hn, A),
                    Br = xa_be_leaf_rw_r5u64a_fx_rng(An, Hn, B),
                    Ab = xa_be_leaf_rw_r5u64a_big(Ref, A),
                    Bb = xa_be_leaf_rw_r5u64a_big(Ref, B),
                    Bc = xa_be_leaf_rw_u64_const(Ref, B),
                    case ((Rsym =:= "rt_div2") andalso al_truthy(Au) andalso (al_truthy(Bu) orelse al_truthy(Br))) of
                        true -> [
                            udiv,
                            u,
                            Hn,
                            Jn,
                            Jp,
                            Dead,
                            A,
                            B,
                            al_cons(case al_truthy(Bu) of
                                true -> u;
                                false -> fx
                            end, true)
                        ];
                        false -> case ((Rsym =:= "rt_sub2") andalso
                            al_truthy(Ar) andalso
                            al_truthy(Bb) andalso
                            ((al_car(Ar) - Bb) >= 0) andalso
                            ((al_cdr(Ar) - Bb) =< 18446744073709551615)) of
                            true -> [usub, u, Hn, Jn, Jp, Dead, A, B, Bb];
                            false -> case ((Rsym =:= "rt_mul2") andalso
                                maps:is_key(A, Cm) andalso
                                (maps:get(A, Cm, nil) =:= u) andalso
                                al_truthy(Br)) of
                                true -> [
                                    umul,
                                    u,
                                    Hn,
                                    Jn,
                                    Jp,
                                    Dead,
                                    A,
                                    B,
                                    case (al_car(Br) >= 0) of
                                        true -> nn;
                                        false -> chk
                                    end
                                ];
                                false -> case ((Rsym =:= "rt_mul2") andalso al_truthy(Bu) andalso al_truthy(Ar)) of
                                    true -> [
                                        umul,
                                        u,
                                        Hn,
                                        Jn,
                                        Jp,
                                        Dead,
                                        B,
                                        A,
                                        case (al_car(Ar) >= 0) of
                                            true -> nn;
                                            false -> chk
                                        end
                                    ];
                                    false -> case ((Rsym =:= "rt_add2") andalso
                                        al_truthy(Ab) andalso
                                        (Ab == -9223372036854775808) andalso
                                        al_truthy(Bu)) of
                                        true -> [sadd, s, Hn, Jn, Jp, Dead, B, A, Ab];
                                        false -> case ((Rsym =:= "rt_add2") andalso
                                            al_truthy(Bb) andalso
                                            (Bb == -9223372036854775808) andalso
                                            maps:is_key(A, Cm) andalso
                                            (maps:get(A, Cm, nil) =:= u)) of
                                            true -> [sadd, s, Hn, Jn, Jp, Dead, A, B, Bb];
                                            false -> case ((Rsym =:= "rt_sub2") andalso al_truthy(As) andalso al_truthy(Bc) andalso (al_nth(1, Bc) == 1)) of
                                                true -> [ssub1, s, Hn, Jn, Jp, Dead, A, B, 1];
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

%% Map runtime comparison symbol to unsigned or signed AIR-L comparison opcode (nil if unknown).
xa_be_leaf_rw_r5u64a_cmp_op(Rsym, UnsP) ->
    case (Rsym =:= "rt_b_lt") of
        true -> case al_truthy(UnsP) of
            true -> "l.ult";
            false -> "l.lt"
        end;
        false -> case (Rsym =:= "rt_b_le") of
            true -> case al_truthy(UnsP) of
                true -> "l.ule";
                false -> "l.le"
            end;
            false -> case (Rsym =:= "rt_b_gt") of
                true -> case al_truthy(UnsP) of
                    true -> "l.ugt";
                    false -> "l.gt"
                end;
                false -> case (Rsym =:= "rt_b_ge") of
                    true -> case al_truthy(UnsP) of
                        true -> "l.uge";
                        false -> "l.ge"
                    end;
                    false -> case (Rsym =:= "rt_b_num_eq") of
                        true -> "l.eq";
                        false -> nil
                    end
                end
            end
        end
    end.

%% Match one 64-bit unsigned or signed comparison diamond headed by `hn` under `an` and `cm`.
%% Returns `(kind lop hn fn cn a b ak bk tref fref rebox-info)` or nil.
xa_be_leaf_rw_r5u64a_cmp(Ref, An, Cm, Hn) ->
    Hd = xa_be_leaf_rw_r5u64a_head(Ref, Hn),
    case (Hd =:= nil orelse Hd =:= []) of
        true -> nil;
        false ->
            Fn = al_nth(0, Hd),
            Cn = al_nth(1, Hd),
            Mv = al_nth(4, Hd),
            Fb = xa_be_leaf_rw_blk(Ref, Fn),
            Cb = xa_be_leaf_rw_blk(Ref, Cn),
            case (not (al_truthy(Fb) andalso
                al_truthy(Cb) andalso
                (not al_truthy(xa_be_leaf_rw_cold_p(Fb))) andalso
                al_truthy(xa_be_leaf_rw_cold_p(Cb)) andalso
                al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Fn, Hn, 1)) andalso
                al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Cn, Hn, 2)) andalso
                al_truthy(xa_be_leaf_rw_local_defs_p(Ref, Fb)) andalso
                al_truthy(xa_be_leaf_rw_local_defs_p(Ref, Cb)) andalso
                (xa_be_leaf_rw_top(Fb) =:= "br") andalso
                (xa_be_leaf_rw_top(Cb) =:= "br"))) of
                true -> nil;
                false ->
                    Fta = xa_air_term_args(xa_be_leaf_rb_term(Fb)),
                    Cta = xa_air_term_args(xa_be_leaf_rb_term(Cb)),
                    Cis = xa_be_leaf_rb_insts(Cb),
                    Nc = xa_list_len(Cis),
                    I0 = case (Nc =:= 3) of
                        true -> al_nth(0, Cis);
                        false -> case ((Nc =:= 4) andalso (xa_be_leaf_rw_op(al_nth(0, Cis)) =:= "h.const")) of
                            true -> al_nth(1, Cis);
                            false -> nil
                        end
                    end,
                    I1 = case (Nc =:= 3) of
                        true -> al_nth(1, Cis);
                        false -> case (Nc =:= 4) of
                            true -> al_nth(2, Cis);
                            false -> nil
                        end
                    end,
                    I2 = case (Nc =:= 3) of
                        true -> al_nth(2, Cis);
                        false -> case (Nc =:= 4) of
                            true -> al_nth(3, Cis);
                            false -> nil
                        end
                    end,
                    Rsym = case (al_truthy(I0) andalso (xa_list_len(xa_air_inst_args(I0)) =:= 3)) of
                        true -> xa_be_leaf_rw_rt_sym(I0);
                        false -> ""
                    end,
                    OkCold = case al_truthy(I0) of
                        true ->
                            case (al_nth(1, Fta) =:= al_nth(1, Cta)) of
                                true ->
                                    case (al_nth(2, Fta) =:= al_nth(2, Cta)) of
                                        true ->
                                            case (xa_be_leaf_rw_op(I1) =:= "l.val.bits") of
                                                true ->
                                                    case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I1, 0), xa_be_leaf_rw_d0(I0))) of
                                                        true ->
                                                            case (xa_be_leaf_rw_op(I2) =:= "l.ne") of
                                                                true ->
                                                                    case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I2, 0), xa_be_leaf_rw_d0(I1))) of
                                                                        true ->
                                                                            case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I2, 1), 7)) of
                                                                                true ->
                                                                                    xa_be_leaf_rw_var_p(al_car(Cta), xa_be_leaf_rw_d0(I2));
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
                    A = case al_truthy(OkCold) of
                        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(I0, 1));
                        false -> nil
                    end,
                    B = case al_truthy(OkCold) of
                        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(I0, 2));
                        false -> nil
                    end,
                    case (not (al_truthy(A) andalso
                        al_truthy(B) andalso
                        al_truthy(xa_be_leaf_rw_r5u64a_cmp_op(Rsym, true)) andalso
                        al_truthy(xa_be_leaf_rw_r5u64a_mv_ok_p(Ref, An, Hn, Mv, A, B)) andalso
                        al_truthy(xa_be_leaf_rw_r5u64a_cmp_fb_ok_p(Ref, Fb, al_car(Fta), Rsym, A, B)))) of
                        true -> nil;
                        false ->
                            Au = (maps:is_key(A, Cm) andalso (maps:get(A, Cm, nil) =:= u)),
                            Bu = (maps:is_key(B, Cm) andalso (maps:get(B, Cm, nil) =:= u)),
                            As = (maps:is_key(A, Cm) andalso (maps:get(A, Cm, nil) =:= s)),
                            Bs = (maps:is_key(B, Cm) andalso (maps:get(B, Cm, nil) =:= s)),
                            Ar = xa_be_leaf_rw_r5u64a_fx_rng(An, Hn, A),
                            Br = xa_be_leaf_rw_r5u64a_fx_rng(An, Hn, B),
                            case ((al_truthy(Au) orelse al_truthy(Bu)) andalso
                                (al_truthy(Au) orelse (al_truthy(Ar) andalso (al_car(Ar) >= 0))) andalso
                                (al_truthy(Bu) orelse (al_truthy(Br) andalso (al_car(Br) >= 0)))) of
                                true -> Lop = xa_be_leaf_rw_r5u64a_cmp_op(Rsym, true),
                                Rb = case (al_truthy(Au) andalso (not al_truthy(Bu)) andalso (Rsym =:= "rt_b_ge")) of
                                    true -> al_cons(f, A);
                                    false -> case (al_truthy(Au) andalso (not al_truthy(Bu)) andalso (Rsym =:= "rt_b_lt")) of
                                        true -> al_cons(true, A);
                                        false -> nil
                                    end
                                end,
                                [
                                    ucmp,
                                    Lop,
                                    Hn,
                                    Fn,
                                    Cn,
                                    A,
                                    B,
                                    case al_truthy(Au) of
                                        true -> raw;
                                        false -> fx
                                    end,
                                    case al_truthy(Bu) of
                                        true -> raw;
                                        false -> fx
                                    end,
                                    al_nth(1, Fta),
                                    al_nth(2, Fta),
                                    Rb
                                ];
                                false -> case ((al_truthy(As) orelse al_truthy(Bs)) andalso
                                    (al_truthy(As) orelse al_truthy(Ar)) andalso
                                    (al_truthy(Bs) orelse al_truthy(Br))) of
                                    true -> [
                                        scmp,
                                        xa_be_leaf_rw_r5u64a_cmp_op(Rsym, nil),
                                        Hn,
                                        Fn,
                                        Cn,
                                        A,
                                        B,
                                        case al_truthy(As) of
                                            true -> raw;
                                            false -> fx
                                        end,
                                        case al_truthy(Bs) of
                                            true -> raw;
                                            false -> fx
                                        end,
                                        al_nth(1, Fta),
                                        al_nth(2, Fta),
                                        nil
                                    ];
                                    false -> nil
                                end
                            end
                    end
            end
    end.

%% Grow candidate `(cm . arith-map)` to a fixpoint over arithmetic diamonds and same-sort non-entry `val` params.
xa_be_leaf_rw_r5u64a_grow(Ref, An, Tch, Cm, Am) ->
    R1 = xa_be_leaf_rw_r5u64a_grow_ar(Ref, An, Tch, maps:get("order", Ref, nil), Cm, Am),
    Cm1 = al_car(R1),
    Am1 = al_cdr(R1),
    Cm2 = xa_be_leaf_rw_r5u64a_grow_ps(Ref, al_cdr(maps:get("order", Ref, nil)), Cm1),
    case (al_len(Cm2) =:= al_len(Cm)) of
        true -> al_cons(Cm2, Am1);
        false -> xa_be_leaf_rw_r5u64a_grow(Ref, An, Tch, Cm2, Am1)
    end.

xa_be_leaf_rw_r5u64a_grow_ar(Ref, An, Tch, Ns, Cm, Am) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> al_cons(Cm, Am);
        false ->
            M = xa_be_leaf_rw_r5u64a_arith(Ref, An, Tch, Cm, al_car(Ns)),
            case (al_truthy(M) andalso (not maps:is_key(al_nth(4, M), Cm))) of
                true ->
                    xa_be_leaf_rw_r5u64a_grow_ar(
                        Ref,
                        An,
                        Tch,
                        al_cdr(Ns),
                        al_put(Cm, al_nth(4, M), al_nth(1, M)),
                        al_put(Am, al_nth(4, M), M)
                    );
                false -> xa_be_leaf_rw_r5u64a_grow_ar(Ref, An, Tch, al_cdr(Ns), Cm, Am)
            end
    end.

xa_be_leaf_rw_r5u64a_grow_ps(Ref, Ns, Cm) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Cm;
        false ->
            Bn = al_car(Ns),
            B = xa_be_leaf_rw_blk(Ref, Bn),
            Ps = xa_be_leaf_rb_params(B),
            Rs = case (is_list(Ps) andalso Ps =/= []) of
                true -> xa_be_leaf_rw_refs_to(Ref, Bn);
                false -> nil
            end,
            xa_be_leaf_rw_r5u64a_grow_ps(
                Ref,
                al_cdr(Ns),
                case (is_list(Rs) andalso Rs =/= []) of
                    true -> xa_be_leaf_rw_r5u64a_gp(Ref, Ps, 0, Rs, Cm);
                    false -> Cm
                end
            )
    end.

xa_be_leaf_rw_r5u64a_gp(Ref, Ps, J, Rs, Cm) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Cm;
        false ->
            Pn = xa_air_v_param_name(al_car(Ps)),
            St = case ((al_str(xa_air_v_param_type(al_car(Ps))) =:= "val") andalso (not maps:is_key(Pn, Cm))) of
                true -> xa_be_leaf_rw_r5u64a_pargs_sort(Ref, Rs, J, Cm, nil, nil);
                false -> nil
            end,
            xa_be_leaf_rw_r5u64a_gp(
                Ref,
                al_cdr(Ps),
                al_wrap((J + 1)),
                Rs,
                case al_truthy(St) of
                    true -> al_put(Cm, Pn, St);
                    false -> Cm
                end
            )
    end.

xa_be_leaf_rw_r5u64a_pargs_sort(Ref, Rs, J, Cm, Cur, HasCm) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true ->
            case al_truthy(HasCm) of
                true -> Cur;
                false -> nil
            end;
        false ->
            A = al_nth(J, al_nth(2, al_car(Rs))),
            Vn = xa_be_leaf_rw_vname(A),
            case (al_truthy(Vn) andalso maps:is_key(Vn, Cm)) of
                true -> S = maps:get(Vn, Cm, nil),
                case ((Cur =:= nil orelse Cur =:= []) orelse (Cur =:= S)) of
                    true -> xa_be_leaf_rw_r5u64a_pargs_sort(Ref, al_cdr(Rs), J, Cm, S, true);
                    false -> nil
                end;
                false -> case (al_truthy(Vn) andalso
                    ((Cur =:= nil orelse Cur =:= []) orelse (Cur =:= s)) andalso
                    al_truthy(xa_be_leaf_rw_r5u64a_sconst(Ref, Vn))) of
                    true -> xa_be_leaf_rw_r5u64a_pargs_sort(Ref, al_cdr(Rs), J, Cm, s, HasCm);
                    false -> case (al_truthy(Vn) andalso
                        ((Cur =:= nil orelse Cur =:= []) orelse (Cur =:= u)) andalso
                        al_truthy(xa_be_leaf_rw_r5u64a_uconst(Ref, Vn))) of
                        true -> xa_be_leaf_rw_r5u64a_pargs_sort(Ref, al_cdr(Rs), J, Cm, u, HasCm);
                        false -> nil
                    end
                end
            end
    end.

%% Collect all matched comparison diamonds under `cm`, returning a list of cmp descriptors.
xa_be_leaf_rw_r5u64a_cmps(Ref, An, Cm, Ns, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            M = xa_be_leaf_rw_r5u64a_cmp(Ref, An, Cm, al_car(Ns)),
            xa_be_leaf_rw_r5u64a_cmps(
                Ref,
                An,
                Cm,
                al_cdr(Ns),
                case al_truthy(M) of
                    true -> al_cons(M, Acc);
                    false -> Acc
                end
            )
    end.

%% Build ownership maps `(del-own sl-own hd-own cmp-map)` for matched arith/cmp diamonds: `del-own` holds ONLY deleted
%% arm blocks (never head `hn`), `sl-own` holds matched straight-line `call.rt` dsts, `hd-own` holds matched diamond
%% heads (for tag-check sweeps only), and `cmp-map` maps deleted `fn`/`cn` blocks to their cmp descriptor.
xa_be_leaf_rw_r5u64a_owned(Am, Ks, Cmps) ->
    R1 = xa_be_leaf_rw_r5u64a_own_ar(Am, Ks, #{}, #{}, #{}),
    xa_be_leaf_rw_r5u64a_own_cmp(Cmps, al_nth(0, R1), al_nth(1, R1), al_nth(2, R1), #{}).

xa_be_leaf_rw_r5u64a_own_ar(Am, Ks, Delm, Slm, Hdm) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> [Delm, Slm, Hdm];
        false ->
            D = maps:get(al_car(Ks), Am, nil),
            case (D =:= nil orelse D =:= []) of
                true -> xa_be_leaf_rw_r5u64a_own_ar(Am, al_cdr(Ks), Delm, Slm, Hdm);
                false -> case ((al_nth(0, D) =:= 'sl-udiv') orelse
                    (al_nth(0, D) =:= 'sl-usub') orelse
                    (al_nth(0, D) =:= 'sl-sadd')) of
                    true -> xa_be_leaf_rw_r5u64a_own_ar(Am, al_cdr(Ks), Delm, al_put(Slm, al_nth(4, D), true), Hdm);
                    false -> xa_be_leaf_rw_r5u64a_own_ar(
                        Am,
                        al_cdr(Ks),
                        xa_be_leaf_rw_set_add(Delm, al_nth(5, D)),
                        Slm,
                        al_put(Hdm, al_nth(2, D), true)
                    )
                end
            end
    end.

xa_be_leaf_rw_r5u64a_own_cmp(Cs, Delm, Slm, Hdm, Cmpm) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> [Delm, Slm, Hdm, Cmpm];
        false ->
            C = al_car(Cs),
            xa_be_leaf_rw_r5u64a_own_cmp(
                al_cdr(Cs),
                al_put(al_put(Delm, al_nth(3, C), true), al_nth(4, C), true),
                Slm,
                al_put(Hdm, al_nth(2, C), true),
                al_put(al_put(Cmpm, al_nth(3, C), C), al_nth(4, C), C)
            )
    end.

%% True when every occurrence of `v` in `bref = (blk-ref tgt args)` targets either a same-sort param in `cm` or (when
%% `rebox-ok` is true) a non-`cm` `val` param that `maybe-rebox` will rebox.
xa_be_leaf_rw_r5u64a_bref_ok_p(Ref, Cm, Vs, V, Bref, ReboxOk) ->
    Tb = xa_be_leaf_rw_blk(Ref, al_nth(1, Bref)),
    case al_truthy(Tb) of
        true ->
            xa_be_leaf_rw_r5u64a_bargs_ok_p(Cm, Vs, V, al_nth(2, Bref), xa_be_leaf_rb_params(Tb), ReboxOk);
        false -> nil
    end.

xa_be_leaf_rw_r5u64a_bargs_ok_p(Cm, Vs, V, As, Ps, ReboxOk) ->
    case (As =:= nil orelse As =:= []) of
        true -> true;
        false -> case (Ps =:= nil orelse Ps =:= []) of
            true -> nil;
            false -> case al_truthy(xa_be_leaf_rw_var_p(al_car(As), V)) of
                true -> Pn = xa_air_v_param_name(al_car(Ps)),
                case ((maps:is_key(Pn, Cm) andalso (maps:get(Pn, Cm, nil) =:= Vs)) orelse
                    (al_truthy(ReboxOk) andalso (not maps:is_key(Pn, Cm)))) of
                    true ->
                        xa_be_leaf_rw_r5u64a_bargs_ok_p(Cm, Vs, V, al_cdr(As), al_cdr(Ps), ReboxOk);
                    false -> nil
                end;
                false -> xa_be_leaf_rw_r5u64a_bargs_ok_p(Cm, Vs, V, al_cdr(As), al_cdr(Ps), ReboxOk)
            end
        end
    end.

%% True when terminator `tm` only passes `v` as `blk-ref` edge arguments targeting same-sort params in `cm`.
xa_be_leaf_rw_r5u64a_term_ok_p(Ref, Cm, Vs, V, Tm) ->
    Op = al_str(xa_air_term_op(Tm)),
    case (not (Op =:= "ret")) of
        true ->
            xa_be_leaf_rw_r5u64a_tops_ok_p(Ref, Cm, Vs, V, xa_air_term_args(Tm));
        false -> nil
    end.

xa_be_leaf_rw_r5u64a_tops_ok_p(Ref, Cm, Vs, V, Os) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> true;
        false -> case (not al_pairp(al_car(Os))) of
            true -> xa_be_leaf_rw_r5u64a_tops_ok_p(Ref, Cm, Vs, V, al_cdr(Os));
            false -> case al_truthy(xa_be_leaf_rw_var_p(al_car(Os), V)) of
                true -> nil;
                false -> case (al_car(al_car(Os)) =:= 'blk-ref') of
                    true -> case al_truthy(xa_be_leaf_rw_r5u64a_bref_ok_p(Ref, Cm, Vs, V, al_car(Os), nil)) of
                        true ->
                            xa_be_leaf_rw_r5u64a_tops_ok_p(Ref, Cm, Vs, V, al_cdr(Os));
                        false -> nil
                    end;
                    false -> case (al_car(al_car(Os)) =:= 'sw-arm') of
                        true -> xa_be_leaf_rw_r5u64a_tops_ok_p(
                            Ref,
                            Cm,
                            Vs,
                            V,
                            xa_append_fast(al_cdr(al_cdr(al_car(Os))), al_cdr(Os))
                        );
                        false -> xa_be_leaf_rw_r5u64a_tops_ok_p(Ref, Cm, Vs, V, al_cdr(Os))
                    end
                end
            end
        end
    end.

%% True when a `l.and w 7` tag extraction is strictly used by `(l.eq t 0)` in a matched diamond head `hd-own` or an int guard.
xa_be_leaf_rw_r5u64a_tag_ok_p(Ref, Delm, Hdm, Tnm, Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false ->
            S = al_car(Ss),
            Bn = al_nth(0, S),
            Kind = al_nth(1, S),
            I = al_nth(2, S),
            Op = case (Kind =:= inst) of
                true -> xa_be_leaf_rw_op(I);
                false -> ""
            end,
            case (maps:is_key(Bn, Delm) orelse
                ((Op =:= "l.eq") andalso
                    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 1), 0)) andalso
                    al_truthy(xa_be_leaf_rw_r5u64a_eq_br_ok_p(Delm, Hdm, xa_be_leaf_rw_sites(Ref, xa_be_leaf_rw_d0(I)))))) of
                true ->
                    xa_be_leaf_rw_r5u64a_tag_ok_p(Ref, Delm, Hdm, Tnm, al_cdr(Ss));
                false -> nil
            end
    end.

xa_be_leaf_rw_r5u64a_eq_br_ok_p(Delm, Hdm, Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case (maps:is_key(al_nth(0, al_car(Ss)), Delm) orelse
            ((al_nth(1, al_car(Ss)) =:= term) andalso maps:is_key(al_nth(0, al_car(Ss)), Hdm))) of
            true -> xa_be_leaf_rw_r5u64a_eq_br_ok_p(Delm, Hdm, al_cdr(Ss));
            false -> nil
        end
    end.

%% True when every site of `v` in `cm` is strictly consumed by a deleted arith/cmp arm, a matched straight-line `call.rt`,
%% a same-sort param in `cm`, a bounded `maybe-rebox` cmp arm, or an owned tag test / exempt `int` guard on `v`.
xa_be_leaf_rw_r5u64a_uses_ok_p(Ref, Cm, Own, V, Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false ->
            S = al_car(Ss),
            Bn = al_nth(0, S),
            Kind = al_nth(1, S),
            I = al_nth(2, S),
            Op = case (Kind =:= inst) of
                true -> xa_be_leaf_rw_op(I);
                false -> ""
            end,
            Delm = al_nth(0, Own),
            Slm = al_nth(1, Own),
            Hdm = al_nth(2, Own),
            Cmpm = al_nth(3, Own),
            Vs = maps:get(V, Cm, nil),
            case al_truthy(case ((Kind =:= term) andalso maps:is_key(Bn, Cmpm)) of
                true -> C = maps:get(Bn, Cmpm, nil),
                Rb = al_nth(11, C),
                case al_truthy(xa_be_leaf_rw_r5u64a_bref_ok_p(
                    Ref,
                    Cm,
                    Vs,
                    V,
                    al_nth(9, C),
                    case al_truthy(Rb) of
                        true ->
                            ((al_car(Rb) =:= true) andalso (al_cdr(Rb) =:= V));
                        false -> nil
                    end
                )) of
                    true ->
                        xa_be_leaf_rw_r5u64a_bref_ok_p(
                            Ref,
                            Cm,
                            Vs,
                            V,
                            al_nth(10, C),
                            case al_truthy(Rb) of true -> ((al_car(Rb) =:= f) andalso (al_cdr(Rb) =:= V)); false -> nil end
                        );
                    false -> nil
                end;
                false -> case maps:is_key(Bn, Delm) of
                    true -> true;
                    false -> case ((Kind =:= inst) andalso maps:is_key(xa_be_leaf_rw_d0(I), Slm)) of
                        true -> true;
                        false -> case ((Kind =:= inst) andalso (Op =:= "l.val.bits")) of
                            true -> xa_be_leaf_rw_r5u64a_w_ok_p(
                                Ref,
                                Delm,
                                Hdm,
                                xa_be_leaf_rw_d0(I),
                                xa_be_leaf_rw_sites(Ref, xa_be_leaf_rw_d0(I))
                            );
                            false -> case (Kind =:= term) of
                                true -> xa_be_leaf_rw_r5u64a_term_ok_p(Ref, Cm, Vs, V, I);
                                false -> nil
                            end
                        end
                    end
                end
            end) of
                true ->
                    xa_be_leaf_rw_r5u64a_uses_ok_p(Ref, Cm, Own, V, al_cdr(Ss));
                false -> nil
            end
    end.

xa_be_leaf_rw_r5u64a_w_ok_p(Ref, Delm, Hdm, W, Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false ->
            S = al_car(Ss),
            Bn = al_nth(0, S),
            Kind = al_nth(1, S),
            I = al_nth(2, S),
            Op = case (Kind =:= inst) of
                true -> xa_be_leaf_rw_op(I);
                false -> ""
            end,
            case (maps:is_key(Bn, Delm) orelse
                ((Op =:= "l.and") andalso
                    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 1), 7)) andalso
                    ((not al_null(xa_be_leaf_rw_int_guard(Ref, W))) orelse
                        al_truthy(xa_be_leaf_rw_r5u64a_tag_ok_p(
                            Ref,
                            Delm,
                            Hdm,
                            xa_be_leaf_rw_d0(I),
                            xa_be_leaf_rw_sites(Ref, xa_be_leaf_rw_d0(I))
                        )))) orelse
                ((Op =:= "l.or") andalso
                    al_truthy(xa_be_leaf_rw_r5u64a_or_ok_p(Ref, Delm, Hdm, xa_be_leaf_rw_sites(Ref, xa_be_leaf_rw_d0(I)))))) of
                true ->
                    xa_be_leaf_rw_r5u64a_w_ok_p(Ref, Delm, Hdm, W, al_cdr(Ss));
                false -> nil
            end
    end.

xa_be_leaf_rw_r5u64a_or_ok_p(Ref, Delm, Hdm, Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false ->
            S = al_car(Ss),
            Bn = al_nth(0, S),
            Kind = al_nth(1, S),
            I = al_nth(2, S),
            Op = case (Kind =:= inst) of
                true -> xa_be_leaf_rw_op(I);
                false -> ""
            end,
            case (maps:is_key(Bn, Delm) orelse
                ((Op =:= "l.and") andalso
                    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 1), 7)) andalso
                    al_truthy(xa_be_leaf_rw_r5u64a_tag_ok_p(
                        Ref,
                        Delm,
                        Hdm,
                        xa_be_leaf_rw_d0(I),
                        xa_be_leaf_rw_sites(Ref, xa_be_leaf_rw_d0(I))
                    )))) of
                true ->
                    xa_be_leaf_rw_r5u64a_or_ok_p(Ref, Delm, Hdm, al_cdr(Ss));
                false -> nil
            end
    end.

%% Prune `cm` to the greatest closed subset whose producers and consumers are all admitted.
xa_be_leaf_rw_r5u64a_prune(Ref, An, Tch, Cm, Am) ->
    Cmps = xa_be_leaf_rw_r5u64a_cmps(Ref, An, Cm, maps:get("order", Ref, nil), nil),
    Own = xa_be_leaf_rw_r5u64a_owned(Am, maps:keys(Cm), Cmps),
    Cm1 = xa_be_leaf_rw_r5u64a_keep(Ref, An, Tch, Cm, Am, Own, maps:keys(Cm), #{}),
    case (al_len(Cm1) =:= al_len(Cm)) of
        true -> [Cm1, Am, Cmps];
        false -> xa_be_leaf_rw_r5u64a_prune(Ref, An, Tch, Cm1, Am)
    end.

xa_be_leaf_rw_r5u64a_keep(Ref, An, Tch, Cm, Am, Own, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            V = al_car(Ks),
            ProdOk = case maps:is_key(V, Am) of
                true -> (not al_null(xa_be_leaf_rw_r5u64a_arith(Ref, An, Tch, maps:remove(V, Cm), al_nth(2, maps:get(V, Am, nil)))));
                false ->
                    D = xa_be_leaf_rw_def(Ref, V),
                    B = case (al_truthy(D) andalso (al_cdr(D) =:= param)) of
                        true -> xa_be_leaf_rw_blk(Ref, al_car(D));
                        false -> nil
                    end,
                    J = case al_truthy(B) of
                        true -> xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(B), V, 0);
                        false -> nil
                    end,
                    case al_truthy(J) of
                        true ->
                            (xa_be_leaf_rw_r5u64a_pargs_sort(Ref, xa_be_leaf_rw_refs_to(Ref, al_car(D)), J, Cm, nil, nil) =:= maps:get(V, Cm, nil));
                        false -> nil
                    end
            end,
            xa_be_leaf_rw_r5u64a_keep(
                Ref,
                An,
                Tch,
                Cm,
                Am,
                Own,
                al_cdr(Ks),
                case (al_truthy(ProdOk) andalso
                    al_truthy(xa_be_leaf_rw_r5u64a_uses_ok_p(Ref, Cm, Own, V, xa_be_leaf_rw_sites(Ref, V)))) of
                    true -> al_put(Acc, V, maps:get(V, Cm, nil));
                    false -> Acc
                end
            )
    end.

%% Emit raw `i64` operand for `n` in `cm` (or static BigInt, or `fx` via `l.val.bits`+`l.sar 3`): returns `(ref op insts)`.
xa_be_leaf_rw_r5u64a_raw(Ref, Pfx, N, Kind) ->
    case (Kind =:= raw) of
        true -> [Ref, [var, N], nil];
        false -> case (Kind =:= uconst) of
            true -> [Ref, xa_be_leaf_rw_r5u64a_imm(xa_be_leaf_rw_r5u64a_uconst(Ref, N)), nil];
            false -> case (Kind =:= sconst) of
                true -> [Ref, xa_be_leaf_rw_r5u64a_imm(xa_be_leaf_rw_r5u64a_sconst(Ref, N)), nil];
                false -> Fr = xa_be_leaf_rw_freshes(Ref, [(Pfx ++ "_w"), (Pfx ++ "_u")], nil),
                Wn = al_nth(0, al_car(Fr)),
                Un = al_nth(1, al_car(Fr)),
                [
                    al_cdr(Fr),
                    [var, Un],
                    [
                        xa_be_leaf_rw_mk(Wn, "i64", "l.val.bits", [[var, N]]),
                        xa_be_leaf_rw_mk(Un, "i64", "l.sar", [[var, Wn], ['imm-i', 3]])
                    ]
                ]
            end
        end
    end.

%% Rewrite all matched comparison diamonds `cmps` (inserting bounded `< fx` fixnum rebox trampoline when needed).
xa_be_leaf_rw_r5u64a_apply_cmps(Ref, Cm, Cmps) ->
    case (Cmps =:= nil orelse Cmps =:= []) of
        true -> Ref;
        false ->
            C = al_car(Cmps),
            Lop = al_nth(1, C),
            Hn = al_nth(2, C),
            Fn = al_nth(3, C),
            Cn = al_nth(4, C),
            A = al_nth(5, C),
            B = al_nth(6, C),
            Ak = al_nth(7, C),
            Bk = al_nth(8, C),
            Tr0 = al_nth(9, C),
            Fr0 = al_nth(10, C),
            Rb = al_nth(11, C),
            Hb = xa_be_leaf_rw_blk(Ref, Hn),
            case (Hb =:= nil orelse Hb =:= []) of
                true -> xa_be_leaf_rw_r5u64a_apply_cmps(Ref, Cm, al_cdr(Cmps));
                false ->
                    Ra = xa_be_leaf_rw_r5u64a_raw(Ref, (Hn ++ "_ca"), A, Ak),
                    Rb0 = xa_be_leaf_rw_r5u64a_raw(al_nth(0, Ra), (Hn ++ "_cb"), B, Bk),
                    Fr1 = xa_be_leaf_rw_fresh(al_nth(0, Rb0), (Hn ++ "_cc")),
                    Cnm = al_car(Fr1),
                    R0 = al_cdr(Fr1),
                    Is = xa_append_fast(
                        al_nth(2, Ra),
                        xa_append_fast(al_nth(2, Rb0), [xa_be_leaf_rw_mk(Cnm, "b1", Lop, [al_nth(1, Ra), al_nth(1, Rb0)])])
                    ),
                    TrRb = xa_be_leaf_rw_r5u64a_maybe_rebox(
                        R0,
                        Cm,
                        Hn,
                        Tr0,
                        case (al_truthy(Rb) andalso (al_car(Rb) =:= true)) of
                            true -> al_cdr(Rb);
                            false -> nil
                        end
                    ),
                    FrRb = xa_be_leaf_rw_r5u64a_maybe_rebox(
                        al_car(TrRb),
                        Cm,
                        Hn,
                        Fr0,
                        case (al_truthy(Rb) andalso (al_car(Rb) =:= f)) of
                            true -> al_cdr(Rb);
                            false -> nil
                        end
                    ),
                    R1 = xa_be_leaf_rw_put_blk(
                        al_car(FrRb),
                        xa_be_leaf_rb_mk(
                            Hn,
                            xa_be_leaf_rb_params(Hb),
                            xa_append_fast(xa_be_leaf_rb_insts(Hb), Is),
                            xa_air_mk_term("br", [[var, Cnm], al_cdr(TrRb), al_cdr(FrRb)], nil, nil),
                            xa_be_leaf_rb_attrs(Hb)
                        )
                    ),
                    R2 = xa_be_leaf_rw_rm_blks(R1, [Fn, Cn]),
                    xa_be_leaf_rw_r5u64a_apply_cmps(R2, Cm, al_cdr(Cmps))
            end
    end.

xa_be_leaf_rw_r5u64a_maybe_rebox(Ref, Cm, Hn, Bref, Uv) ->
    Tb = case al_truthy(Uv) of
        true -> xa_be_leaf_rw_blk(Ref, al_nth(1, Bref));
        false -> nil
    end,
    Ps = case al_truthy(Tb) of
        true -> xa_be_leaf_rb_params(Tb);
        false -> nil
    end,
    case ((Uv =:= nil orelse Uv =:= []) orelse
        (not al_truthy(xa_be_leaf_rw_r5u64a_needs_rebox_p(Cm, al_nth(2, Bref), Ps, Uv)))) of
        true -> al_cons(Ref, Bref);
        false ->
            Fr = xa_be_leaf_rw_freshes(Ref, [(Hn ++ "_rbx"), (Hn ++ "_rbs"), (Hn ++ "_rbf")], nil),
            Rbn = al_nth(0, al_car(Fr)),
            Sh = al_nth(1, al_car(Fr)),
            Fx = al_nth(2, al_car(Fr)),
            Nargs = xa_be_leaf_rw_r5u64a_subst_as(Cm, al_nth(2, Bref), Ps, Uv, [var, Fx], nil),
            Rblk = xa_be_leaf_rb_mk(
                Rbn,
                nil,
                [
                    xa_be_leaf_rw_mk(Sh, "i64", "l.shl", [[var, Uv], ['imm-i', 3]]),
                    xa_be_leaf_rw_mk(Fx, "val", "l.fix.word", [[var, Sh]])
                ],
                xa_air_mk_term("jump", [['blk-ref', al_nth(1, Bref), Nargs]], nil, nil),
                nil
            ),
            R1 = xa_be_leaf_rw_log(xa_be_leaf_rw_add_blk(al_cdr(Fr), Hn, Rblk), [r6ok, Rbn]),
            [R1 | ['blk-ref', Rbn, nil]]
    end.

xa_be_leaf_rw_r5u64a_needs_rebox_p(Cm, As, Ps, V) ->
    case ((As =:= nil orelse As =:= []) orelse (Ps =:= nil orelse Ps =:= [])) of
        true -> nil;
        false -> case (al_truthy(xa_be_leaf_rw_var_p(al_car(As), V)) andalso
            (not maps:is_key(xa_air_v_param_name(al_car(Ps)), Cm))) of
            true -> true;
            false -> xa_be_leaf_rw_r5u64a_needs_rebox_p(Cm, al_cdr(As), al_cdr(Ps), V)
        end
    end.

xa_be_leaf_rw_r5u64a_subst_as(Cm, As, Ps, V, Rep, Acc) ->
    case ((As =:= nil orelse As =:= []) orelse (Ps =:= nil orelse Ps =:= [])) of
        true -> xa_rev_prepend(Acc, As);
        false ->
            Hit = case al_truthy(xa_be_leaf_rw_var_p(al_car(As), V)) of
                true ->
                    (not maps:is_key(xa_air_v_param_name(al_car(Ps)), Cm));
                false -> nil
            end,
            xa_be_leaf_rw_r5u64a_subst_as(
                Cm,
                al_cdr(As),
                al_cdr(Ps),
                V,
                Rep,
                al_cons(case al_truthy(Hit) of
                    true -> Rep;
                    false -> al_car(As)
                end, Acc)
            )
    end.

%% Rewrite all matched arithmetic diamonds in `am` whose destination `jp` survived in `cm`.
xa_be_leaf_rw_r5u64a_apply_ar(Ref, Cm, Am, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Ref;
        false ->
            D = maps:get(al_car(Ks), Am, nil),
            case (D =:= nil orelse D =:= []) of
                true -> xa_be_leaf_rw_r5u64a_apply_ar(Ref, Cm, Am, al_cdr(Ks));
                false -> xa_be_leaf_rw_r5u64a_apply_ar(xa_be_leaf_rw_r5u64a_one_ar(Ref, Cm, D), Cm, Am, al_cdr(Ks))
            end
    end.

xa_be_leaf_rw_r5u64a_one_ar(Ref, Cm, D) ->
    Kind = al_nth(0, D),
    Hn = al_nth(2, D),
    Jn = al_nth(3, D),
    Jp = al_nth(4, D),
    Dead = al_nth(5, D),
    A = al_nth(6, D),
    B = al_nth(7, D),
    Ex = al_nth(8, D),
    Hb = xa_be_leaf_rw_blk(Ref, Hn),
    case (Hb =:= nil orelse Hb =:= []) of
        true -> Ref;
        false -> case ((Kind =:= 'sl-udiv') orelse (Kind =:= 'sl-usub') orelse (Kind =:= 'sl-sadd')) of
            true -> xa_be_leaf_rw_r5u64a_one_sl(Ref, Cm, Kind, Hn, Jn, Jp, A, B, Ex, Hb);
            false -> case (Kind =:= udiv) of
                true -> Bk = al_car(Ex),
                NeedG = al_cdr(Ex),
                Ra = xa_be_leaf_rw_r5u64a_raw(
                    Ref,
                    (Hn ++ "_da"),
                    A,
                    case maps:is_key(A, Cm) of
                        true -> raw;
                        false -> uconst
                    end
                ),
                Rb = xa_be_leaf_rw_r5u64a_raw(
                    al_nth(0, Ra),
                    (Hn ++ "_db"),
                    B,
                    case (Bk =:= u) of
                        true -> raw;
                        false -> fx
                    end
                ),
                case (not al_truthy(NeedG)) of
                    true ->
                        Fr = xa_be_leaf_rw_fresh(al_nth(0, Rb), (Hn ++ "_dv")),
                        Dn = al_car(Fr),
                        Is = xa_append_fast(
                            al_nth(2, Ra),
                            xa_append_fast(
                                al_nth(2, Rb),
                                [xa_be_leaf_rw_mk(Dn, "i64", "l.udiv", [al_nth(1, Ra), al_nth(1, Rb)])]
                            )
                        ),
                        R1 = xa_be_leaf_rw_put_blk(
                            al_cdr(Fr),
                            xa_be_leaf_rb_mk(
                                Hn,
                                xa_be_leaf_rb_params(Hb),
                                xa_append_fast(xa_be_leaf_rb_insts(Hb), Is),
                                xa_air_mk_term("jump", [['blk-ref', Jn, [[var, Dn]]]], nil, nil),
                                xa_be_leaf_rb_attrs(Hb)
                            )
                        ),
                        xa_be_leaf_rw_log(xa_be_leaf_rw_rm_blks(R1, Dead), [r5u64add, Hn, Dn, "l.udiv", add]);
                    false ->
                        Fr_1 = xa_be_leaf_rw_freshes(
                            al_nth(0, Rb),
                            [(Hn ++ "_dc"), (Hn ++ "_dv"), (Hn ++ "_dok"), (Hn ++ "_dbl")],
                            nil
                        ),
                        Dc = al_nth(0, al_car(Fr_1)),
                        Dn_1 = al_nth(1, al_car(Fr_1)),
                        Okn = al_nth(2, al_car(Fr_1)),
                        Bln = al_nth(3, al_car(Fr_1)),
                        His = xa_append_fast(
                            al_nth(2, Ra),
                            xa_append_fast(
                                al_nth(2, Rb),
                                [
                                    xa_be_leaf_rw_mk(
                                        Dc,
                                        "b1",
                                        case (Bk =:= u) of
                                            true -> "l.ne";
                                            false -> "l.gt"
                                        end,
                                        [al_nth(1, Rb), ['imm-i', 0]]
                                    )
                                ]
                            )
                        ),
                        R1_1 = xa_be_leaf_rw_put_blk(
                            al_cdr(Fr_1),
                            xa_be_leaf_rb_mk(
                                Hn,
                                xa_be_leaf_rb_params(Hb),
                                xa_append_fast(xa_be_leaf_rb_insts(Hb), His),
                                xa_air_mk_term("br", [[var, Dc], ['blk-ref', Okn, nil], ['blk-ref', Bln, nil]], nil, nil),
                                xa_be_leaf_rb_attrs(Hb)
                            )
                        ),
                        Okb = xa_be_leaf_rb_mk(
                            Okn,
                            nil,
                            [xa_be_leaf_rw_mk(Dn_1, "i64", "l.udiv", [al_nth(1, Ra), al_nth(1, Rb)])],
                            xa_air_mk_term("jump", [['blk-ref', Jn, [[var, Dn_1]]]], nil, nil),
                            nil
                        ),
                        Blb = xa_be_leaf_rb_mk(Bln, nil, nil, xa_be_leaf_rw_bail_term(), ["cold"]),
                        R2 = xa_be_leaf_rw_log(
                            xa_be_leaf_rw_add_blk(
                                xa_be_leaf_rw_log(xa_be_leaf_rw_add_blk(R1_1, Hn, Okb), [r6ok, Okn]),
                                Okn,
                                Blb
                            ),
                            [r8, Bln]
                        ),
                        xa_be_leaf_rw_log(xa_be_leaf_rw_rm_blks(R2, Dead), [r5u64add, Okn, Dn_1, "l.udiv", add])
                end;
                false -> case (Kind =:= usub) of
                    true -> Ra_1 = xa_be_leaf_rw_r5u64a_raw(Ref, (Hn ++ "_sa"), A, fx),
                    Fr_2 = xa_be_leaf_rw_fresh(al_nth(0, Ra_1), (Hn ++ "_sb")),
                    Dn_2 = al_car(Fr_2),
                    Is_1 = xa_append_fast(
                        al_nth(2, Ra_1),
                        [xa_be_leaf_rw_mk(Dn_2, "i64", "l.sub", [al_nth(1, Ra_1), xa_be_leaf_rw_r5u64a_imm(Ex)])]
                    ),
                    R1_2 = xa_be_leaf_rw_put_blk(
                        al_cdr(Fr_2),
                        xa_be_leaf_rb_mk(
                            Hn,
                            xa_be_leaf_rb_params(Hb),
                            xa_append_fast(xa_be_leaf_rb_insts(Hb), Is_1),
                            xa_air_mk_term("jump", [['blk-ref', Jn, [[var, Dn_2]]]], nil, nil),
                            xa_be_leaf_rb_attrs(Hb)
                        )
                    ),
                    xa_be_leaf_rw_rm_blks(R1_2, Dead);
                    false -> case (Kind =:= sadd) of
                        true -> Fr_3 = xa_be_leaf_rw_fresh(Ref, (Hn ++ "_ad")),
                        Dn_3 = al_car(Fr_3),
                        Is_2 = [xa_be_leaf_rw_mk(Dn_3, "i64", "l.add", [xa_be_leaf_rw_r5u64a_imm(Ex), [var, A]])],
                        R1_3 = xa_be_leaf_rw_put_blk(
                            al_cdr(Fr_3),
                            xa_be_leaf_rb_mk(
                                Hn,
                                xa_be_leaf_rb_params(Hb),
                                xa_append_fast(xa_be_leaf_rb_insts(Hb), Is_2),
                                xa_air_mk_term("jump", [['blk-ref', Jn, [[var, Dn_3]]]], nil, nil),
                                xa_be_leaf_rb_attrs(Hb)
                            )
                        ),
                        xa_be_leaf_rw_rm_blks(R1_3, Dead);
                        false -> case (Kind =:= umul) of
                            true -> Rb_1 = xa_be_leaf_rw_r5u64a_raw(Ref, (Hn ++ "_mb"), B, fx),
                            Fr_4 = xa_be_leaf_rw_freshes(
                                al_nth(0, Rb_1),
                                [
                                    (Hn ++ "_mh"),
                                    (Hn ++ "_mc"),
                                    (Hn ++ "_mg"),
                                    (Hn ++ "_mp"),
                                    (Hn ++ "_mok1"),
                                    (Hn ++ "_mok"),
                                    (Hn ++ "_mbl")
                                ],
                                nil
                            ),
                            Mh = al_nth(0, al_car(Fr_4)),
                            Mc = al_nth(1, al_car(Fr_4)),
                            Mg = al_nth(2, al_car(Fr_4)),
                            Mp = al_nth(3, al_car(Fr_4)),
                            Ok1 = al_nth(4, al_car(Fr_4)),
                            Okn_1 = al_nth(5, al_car(Fr_4)),
                            Bln_1 = al_nth(6, al_car(Fr_4)),
                            Blb_1 = xa_be_leaf_rb_mk(Bln_1, nil, nil, xa_be_leaf_rw_bail_term(), ["cold"]),
                            Okb_1 = xa_be_leaf_rb_mk(
                                Okn_1,
                                nil,
                                [xa_be_leaf_rw_mk(Mp, "i64", "l.mul", [[var, A], al_nth(1, Rb_1)])],
                                xa_air_mk_term("jump", [['blk-ref', Jn, [[var, Mp]]]], nil, nil),
                                nil
                            ),
                            case (Ex =:= chk) of
                                true ->
                                    His_1 = xa_append_fast(
                                        al_nth(2, Rb_1),
                                        [xa_be_leaf_rw_mk(Mg, "b1", "l.ge", [al_nth(1, Rb_1), ['imm-i', 0]])]
                                    ),
                                    R1_4 = xa_be_leaf_rw_put_blk(
                                        al_cdr(Fr_4),
                                        xa_be_leaf_rb_mk(
                                            Hn,
                                            xa_be_leaf_rb_params(Hb),
                                            xa_append_fast(xa_be_leaf_rb_insts(Hb), His_1),
                                            xa_air_mk_term("br", [[var, Mg], ['blk-ref', Ok1, nil], ['blk-ref', Bln_1, nil]], nil, nil),
                                            xa_be_leaf_rb_attrs(Hb)
                                        )
                                    ),
                                    O1b = xa_be_leaf_rb_mk(
                                        Ok1,
                                        nil,
                                        [
                                            xa_be_leaf_rw_mk(Mh, "i64", "l.umulh", [[var, A], al_nth(1, Rb_1)]),
                                            xa_be_leaf_rw_mk(Mc, "b1", "l.eq", [[var, Mh], ['imm-i', 0]])
                                        ],
                                        xa_air_mk_term("br", [[var, Mc], ['blk-ref', Okn_1, nil], ['blk-ref', Bln_1, nil]], nil, nil),
                                        nil
                                    ),
                                    R2_1 = xa_be_leaf_rw_log(
                                        xa_be_leaf_rw_add_blk(
                                            xa_be_leaf_rw_log(
                                                xa_be_leaf_rw_add_blk(
                                                    xa_be_leaf_rw_log(xa_be_leaf_rw_add_blk(R1_4, Hn, O1b), [r6ok, Ok1]),
                                                    Ok1,
                                                    Okb_1
                                                ),
                                                [r6ok, Okn_1]
                                            ),
                                            Okn_1,
                                            Blb_1
                                        ),
                                        [r8, Bln_1]
                                    ),
                                    xa_be_leaf_rw_rm_blks(R2_1, Dead);
                                false ->
                                    His_2 = xa_append_fast(
                                        al_nth(2, Rb_1),
                                        [
                                            xa_be_leaf_rw_mk(Mh, "i64", "l.umulh", [[var, A], al_nth(1, Rb_1)]),
                                            xa_be_leaf_rw_mk(Mc, "b1", "l.eq", [[var, Mh], ['imm-i', 0]])
                                        ]
                                    ),
                                    R1_5 = xa_be_leaf_rw_put_blk(
                                        al_cdr(Fr_4),
                                        xa_be_leaf_rb_mk(
                                            Hn,
                                            xa_be_leaf_rb_params(Hb),
                                            xa_append_fast(xa_be_leaf_rb_insts(Hb), His_2),
                                            xa_air_mk_term("br", [[var, Mc], ['blk-ref', Okn_1, nil], ['blk-ref', Bln_1, nil]], nil, nil),
                                            xa_be_leaf_rb_attrs(Hb)
                                        )
                                    ),
                                    R2_2 = xa_be_leaf_rw_log(
                                        xa_be_leaf_rw_add_blk(
                                            xa_be_leaf_rw_log(xa_be_leaf_rw_add_blk(R1_5, Hn, Okb_1), [r6ok, Okn_1]),
                                            Okn_1,
                                            Blb_1
                                        ),
                                        [r8, Bln_1]
                                    ),
                                    xa_be_leaf_rw_rm_blks(R2_2, Dead)
                            end;
                            false -> case (Kind =:= ssub1) of
                                true -> Fr_5 = xa_be_leaf_rw_freshes(Ref, [(Hn ++ "_sd"), (Hn ++ "_so"), (Hn ++ "_sok"), (Hn ++ "_sbl")], nil),
                                Sd = al_nth(0, al_car(Fr_5)),
                                So = al_nth(1, al_car(Fr_5)),
                                Okn_2 = al_nth(2, al_car(Fr_5)),
                                Bln_2 = al_nth(3, al_car(Fr_5)),
                                Oi = xa_air_mk_inst([[Sd, "i64"], [So, "b1"]], "l.sub.ovf", [[var, A], ['imm-i', 1]], nil, nil, nil),
                                R1_6 = xa_be_leaf_rw_put_blk(
                                    al_cdr(Fr_5),
                                    xa_be_leaf_rb_mk(
                                        Hn,
                                        xa_be_leaf_rb_params(Hb),
                                        xa_append_fast(xa_be_leaf_rb_insts(Hb), [Oi]),
                                        xa_air_mk_term("br", [[var, So], ['blk-ref', Bln_2, nil], ['blk-ref', Okn_2, nil]], nil, nil),
                                        xa_be_leaf_rb_attrs(Hb)
                                    )
                                ),
                                Okb_2 = xa_be_leaf_rb_mk(
                                    Okn_2,
                                    nil,
                                    nil,
                                    xa_air_mk_term("jump", [['blk-ref', Jn, [[var, Sd]]]], nil, nil),
                                    nil
                                ),
                                Blb_2 = xa_be_leaf_rb_mk(Bln_2, nil, nil, xa_be_leaf_rw_bail_term(), ["cold"]),
                                R2_3 = xa_be_leaf_rw_log(
                                    xa_be_leaf_rw_add_blk(
                                        xa_be_leaf_rw_log(xa_be_leaf_rw_add_blk(R1_6, Hn, Okb_2), [r6ok, Okn_2]),
                                        Okn_2,
                                        Blb_2
                                    ),
                                    [r8, Bln_2]
                                ),
                                xa_be_leaf_rw_rm_blks(R2_3, Dead);
                                false -> Ref
                            end
                        end
                    end
                end
            end
        end
    end.

%% Rewrite one straight-line (post-R1bt) `call.rt` (`sl-udiv`/`sl-usub`/`sl-sadd`) in its current defining block,
%% replacing `call-inst` in place (or splitting the block with an `R9g`-logged W2 nonzero bail guard for `sl-udiv`).
xa_be_leaf_rw_r5u64a_one_sl(Ref, Cm, Kind, _Hn, CallI, Jp, A, B, Ex, _Hb) ->
    Df = xa_be_leaf_rw_def(Ref, Jp),
    Hn = case (al_truthy(Df) andalso (not (al_cdr(Df) =:= param))) of
        true -> al_car(Df);
        false -> nil
    end,
    Hb = case al_truthy(Hn) of
        true -> xa_be_leaf_rw_blk(Ref, Hn);
        false -> nil
    end,
    Sp = case al_truthy(Hb) of
        true -> xa_be_leaf_rw_r9g_split(xa_be_leaf_rb_insts(Hb), CallI, nil);
        false -> nil
    end,
    case (Sp =:= nil orelse Sp =:= []) of
        true -> Ref;
        false ->
            Pre = al_car(Sp),
            Post = al_cdr(al_cdr(Sp)),
            case (Kind =:= 'sl-usub') of
                true -> R0 = xa_be_leaf_rw_log(Ref, [r5u64a, Hn, Jp, "call.rt"]),
                Ra = xa_be_leaf_rw_r5u64a_raw(R0, (Hn ++ "_sa"), A, fx),
                Ni = xa_be_leaf_rw_mk(Jp, "i64", "l.sub", [al_nth(1, Ra), xa_be_leaf_rw_r5u64a_imm(Ex)]),
                xa_be_leaf_rw_put_blk(
                    al_nth(0, Ra),
                    xa_be_leaf_rb_mk(
                        Hn,
                        xa_be_leaf_rb_params(Hb),
                        xa_append_fast(Pre, xa_append_fast(al_nth(2, Ra), al_cons(Ni, Post))),
                        xa_be_leaf_rb_term(Hb),
                        xa_be_leaf_rb_attrs(Hb)
                    )
                );
                false -> case (Kind =:= 'sl-sadd') of
                    true -> R0_1 = xa_be_leaf_rw_log(Ref, [r5u64a, Hn, Jp, "call.rt"]),
                    Ni_1 = xa_be_leaf_rw_mk(Jp, "i64", "l.add", [xa_be_leaf_rw_r5u64a_imm(Ex), [var, A]]),
                    xa_be_leaf_rw_put_blk(
                        R0_1,
                        xa_be_leaf_rb_mk(
                            Hn,
                            xa_be_leaf_rb_params(Hb),
                            xa_append_fast(Pre, al_cons(Ni_1, Post)),
                            xa_be_leaf_rb_term(Hb),
                            xa_be_leaf_rb_attrs(Hb)
                        )
                    );
                    false -> case (Kind =:= 'sl-udiv') of
                        true -> Bk = al_car(Ex),
                        NeedG = al_cdr(Ex),
                        Ra_1 = xa_be_leaf_rw_r5u64a_raw(
                            Ref,
                            (Hn ++ "_da"),
                            A,
                            case maps:is_key(A, Cm) of
                                true -> raw;
                                false -> uconst
                            end
                        ),
                        Rb = xa_be_leaf_rw_r5u64a_raw(
                            al_nth(0, Ra_1),
                            (Hn ++ "_db"),
                            B,
                            case (Bk =:= u) of
                                true -> raw;
                                false -> fx
                            end
                        ),
                        Ni_2 = xa_be_leaf_rw_mk(Jp, "i64", "l.udiv", [al_nth(1, Ra_1), al_nth(1, Rb)]),
                        case (not al_truthy(NeedG)) of
                            true ->
                                xa_be_leaf_rw_log(
                                    xa_be_leaf_rw_log(
                                        xa_be_leaf_rw_put_blk(
                                            al_nth(0, Rb),
                                            xa_be_leaf_rb_mk(
                                                Hn,
                                                xa_be_leaf_rb_params(Hb),
                                                xa_append_fast(
                                                    Pre,
                                                    xa_append_fast(al_nth(2, Ra_1), xa_append_fast(al_nth(2, Rb), al_cons(Ni_2, Post)))
                                                ),
                                                xa_be_leaf_rb_term(Hb),
                                                xa_be_leaf_rb_attrs(Hb)
                                            )
                                        ),
                                        [r5u64a, Hn, Jp, "call.rt"]
                                    ),
                                    [r5u64add, Hn, Jp, "l.udiv", add]
                                );
                            false ->
                                Fr = xa_be_leaf_rw_freshes(al_nth(0, Rb), [(Hn ++ "_dc"), (Hn ++ "_dok"), (Hn ++ "_dbl")], nil),
                                Dc = al_nth(0, al_car(Fr)),
                                Okn = al_nth(1, al_car(Fr)),
                                Bln = al_nth(2, al_car(Fr)),
                                His = xa_append_fast(
                                    Pre,
                                    xa_append_fast(
                                        al_nth(2, Ra_1),
                                        xa_append_fast(
                                            al_nth(2, Rb),
                                            [
                                                xa_be_leaf_rw_mk(
                                                    Dc,
                                                    "b1",
                                                    case (Bk =:= u) of
                                                        true -> "l.ne";
                                                        false -> "l.gt"
                                                    end,
                                                    [al_nth(1, Rb), ['imm-i', 0]]
                                                )
                                            ]
                                        )
                                    )
                                ),
                                R1 = xa_be_leaf_rw_put_blk(
                                    al_cdr(Fr),
                                    xa_be_leaf_rb_mk(
                                        Hn,
                                        xa_be_leaf_rb_params(Hb),
                                        His,
                                        xa_air_mk_term("br", [[var, Dc], ['blk-ref', Okn, nil], ['blk-ref', Bln, nil]], nil, nil),
                                        xa_be_leaf_rb_attrs(Hb)
                                    )
                                ),
                                Okb = xa_be_leaf_rb_mk(Okn, nil, al_cons(Ni_2, Post), xa_be_leaf_rb_term(Hb), nil),
                                Blb = xa_be_leaf_rb_mk(Bln, nil, nil, xa_be_leaf_rw_bail_term(), ["cold"]),
                                R2 = xa_be_leaf_rw_log(
                                    xa_be_leaf_rw_add_blk(xa_be_leaf_rw_add_blk(R1, Hn, Okb), Okn, Blb),
                                    [r9g, Hn, Okn, Bln, Jp]
                                ),
                                xa_be_leaf_rw_log(
                                    xa_be_leaf_rw_log(R2, [r5u64a, Okn, Jp, "call.rt"]),
                                    [r5u64add, Okn, Jp, "l.udiv", add]
                                )
                        end;
                        false -> Ref
                    end
                end
            end
    end.

%% Rewrite static BigInt edge arguments targeting `cm` params to `(imm-i word64)` and retype all `cm` params to `i64`.
xa_be_leaf_rw_r5u64a_edges(Ref, Cm, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Ref;
        false ->
            Bn = al_car(Ns),
            Tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(Ref, Bn)),
            Ntm = xa_air_mk_term(
                xa_air_term_op(Tm),
                xa_be_leaf_rw_r5u64a_eops(Ref, Cm, xa_air_term_args(Tm), nil),
                xa_air_term_src(Tm),
                xa_air_term_attrs(Tm)
            ),
            xa_be_leaf_rw_r5u64a_edges(xa_be_leaf_rw_set_term(Ref, Bn, Ntm), Cm, al_cdr(Ns))
    end.

xa_be_leaf_rw_r5u64a_eops(Ref, Cm, Os, Acc) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Os)) andalso (al_car(al_car(Os)) =:= 'blk-ref')) of
            true -> B = xa_be_leaf_rw_blk(Ref, al_nth(1, al_car(Os))),
            xa_be_leaf_rw_r5u64a_eops(
                Ref,
                Cm,
                al_cdr(Os),
                al_cons([
                    'blk-ref',
                    al_nth(1, al_car(Os)),
                    xa_be_leaf_rw_r5u64a_eargs(Ref, Cm, al_nth(2, al_car(Os)), xa_be_leaf_rb_params(B), nil)
                ], Acc)
            );
            false -> xa_be_leaf_rw_r5u64a_eops(Ref, Cm, al_cdr(Os), al_cons(al_car(Os), Acc))
        end
    end.

xa_be_leaf_rw_r5u64a_eargs(Ref, Cm, As, Ps, Acc) ->
    case ((As =:= nil orelse As =:= []) orelse (Ps =:= nil orelse Ps =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(As),
            Pn = xa_air_v_param_name(al_car(Ps)),
            Vn = case maps:is_key(Pn, Cm) of
                true -> xa_be_leaf_rw_vname(A);
                false -> nil
            end,
            Bv = case (al_truthy(Vn) andalso (not maps:is_key(Vn, Cm))) of
                true -> xa_be_leaf_rw_r5u64a_big(Ref, Vn);
                false -> nil
            end,
            xa_be_leaf_rw_r5u64a_eargs(
                Ref,
                Cm,
                al_cdr(As),
                al_cdr(Ps),
                al_cons(case al_truthy(Bv) of
                    true -> xa_be_leaf_rw_r5u64a_imm(Bv);
                    false -> A
                end, Acc)
            )
    end.

xa_be_leaf_rw_r5u64a_retype(Ref, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Ref;
        false ->
            D = xa_be_leaf_rw_def(Ref, al_car(Ks)),
            xa_be_leaf_rw_r5u64a_retype(
                case (al_truthy(D) andalso (al_cdr(D) =:= param)) of
                    true -> xa_be_leaf_rw_retype_param(Ref, al_car(Ks), "i64");
                    false -> Ref
                end,
                al_cdr(Ks)
            )
    end.

%% Fold exempt `int` guards on every `v` in `ks`.
xa_be_leaf_rw_r5u64a_guards(Ref, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Ref;
        false ->
            Ws = xa_be_leaf_rw_r5u64_words(xa_be_leaf_rw_sites(Ref, al_car(Ks)), nil),
            Gs = xa_be_leaf_rw_r5u64_guards(Ref, Ws, nil),
            xa_be_leaf_rw_r5u64a_guards(xa_be_leaf_rw_fold_guards(Ref, Gs), al_cdr(Ks))
    end.

%% Sweep dead `l.val.bits` -> `l.or` -> `l.and` -> `l.eq` tag tests left behind by rewritten diamonds for `ks`.
xa_be_leaf_rw_r5u64a_sweep(Ref, Ks) ->
    Ws = xa_be_leaf_rw_r5u64a_all_words(Ref, Ks, nil),
    Ors = xa_be_leaf_rw_r5u64a_op_uses(Ref, Ws, "l.or", nil),
    Ands = xa_be_leaf_rw_r5u64a_op_uses(Ref, xa_append_fast(Ors, Ws), "l.and", nil),
    Eqs = xa_be_leaf_rw_r5u64a_op_uses(Ref, Ands, "l.eq", nil),
    xa_be_leaf_rw_sweep(Ref, xa_append_fast(Eqs, xa_append_fast(Ands, xa_append_fast(Ors, Ws)))).

xa_be_leaf_rw_r5u64a_all_words(Ref, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xa_be_leaf_rw_r5u64a_all_words(
                Ref,
                al_cdr(Ks),
                xa_be_leaf_rw_r5u64_words(xa_be_leaf_rw_sites(Ref, al_car(Ks)), Acc)
            )
    end.

xa_be_leaf_rw_r5u64a_op_uses(Ref, Vs, Op, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Acc;
        false ->
            xa_be_leaf_rw_r5u64a_op_uses(
                Ref,
                al_cdr(Vs),
                Op,
                xa_be_leaf_rw_r5u64a_ou_ss(xa_be_leaf_rw_sites(Ref, al_car(Vs)), Op, Acc)
            )
    end.

xa_be_leaf_rw_r5u64a_ou_ss(Ss, Op, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Acc;
        false -> case ((al_nth(1, al_car(Ss)) =:= inst) andalso (xa_be_leaf_rw_op(al_nth(2, al_car(Ss))) =:= Op)) of
            true -> D = xa_be_leaf_rw_d0(al_nth(2, al_car(Ss))),
            xa_be_leaf_rw_r5u64a_ou_ss(
                al_cdr(Ss),
                Op,
                case al_truthy(member(D, Acc)) of
                    true -> Acc;
                    false -> al_cons(D, Acc)
                end
            );
            false -> xa_be_leaf_rw_r5u64a_ou_ss(al_cdr(Ss), Op, Acc)
        end
    end.

%% True when every `(trap "leaf_bail")` block of `ref` satisfies `touched-effect[bn] == false`.
xa_be_leaf_rw_r5u64a_bails_ok_p(Ref) ->
    Rt = xa_be_leaf_rw_touched_res(xa_be_leaf_rw_dirty(Ref)),
    R1 = al_car(Rt),
    Tch = al_cdr(Rt),
    xa_be_leaf_rw_r5u64a_bo_ns(R1, maps:get("order", R1, nil), Tch).

xa_be_leaf_rw_r5u64a_bo_ns(Ref, Ns, Tch) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> true;
        false -> case (al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(Ref, al_car(Ns))))) andalso
            maps:is_key(al_car(Ns), Tch)) of
            true -> nil;
            false -> xa_be_leaf_rw_r5u64a_bo_ns(Ref, al_cdr(Ns), Tch)
        end
    end.

%% (R5u64a) Closed-network 64-bit unsigned (`u64`) and signed-bias (`i64`) arithmetic/comparison unboxing: lowers
%% `rt_div2`/`rt_sub2`/`rt_mul2`/`rt_add2`/`rt_b_*` diamonds over static 64-bit BigInt constants and fixnums directly
%% to native `l.udiv`/`l.sub`/`l.umulh`+`l.mul`/`l.add`/`l.sub.ovf`/`l.u*`/`l.*` with zero heap allocation.
xa_be_leaf_rw_r5u64a(Ref) ->
    case (al_len(maps:get("bigs", Ref, nil)) =:= 0) of
        true -> fail;
        false ->
            Ra = xa_be_leaf_rw_an(Ref),
            Ref1 = al_car(Ra),
            An = al_cdr(Ra),
            case (An =:= fail) of
                true -> fail;
                false ->
                    Rt = xa_be_leaf_rw_touched_res(Ref1),
                    Ref2 = al_car(Rt),
                    Tch = al_cdr(Rt),
                    Gr = xa_be_leaf_rw_r5u64a_grow(Ref2, An, Tch, #{}, #{}),
                    Pr = case (al_len(al_car(Gr)) =:= 0) of
                        true -> nil;
                        false -> xa_be_leaf_rw_r5u64a_prune(Ref2, An, Tch, al_car(Gr), al_cdr(Gr))
                    end,
                    Cm = case al_truthy(Pr) of
                        true -> al_nth(0, Pr);
                        false -> #{}
                    end,
                    Am = case al_truthy(Pr) of
                        true -> al_nth(1, Pr);
                        false -> #{}
                    end,
                    Cmps = case al_truthy(Pr) of
                        true -> al_nth(2, Pr);
                        false -> nil
                    end,
                    case (al_len(Cm) =:= 0) of
                        true -> fail;
                        false ->
                            Ks = maps:keys(Cm),
                            R1 = xa_be_leaf_rw_r5u64a_guards(Ref2, Ks),
                            R2 = xa_be_leaf_rw_r5u64a_apply_cmps(R1, Cm, Cmps),
                            R3 = xa_be_leaf_rw_r5u64a_apply_ar(R2, Cm, Am, Ks),
                            R4 = xa_be_leaf_rw_r5u64a_edges(R3, Cm, maps:get("order", R3, nil)),
                            R5 = xa_be_leaf_rw_r5u64a_retype(R4, Ks),
                            R6 = xa_be_leaf_rw_r5u64a_sweep(R5, Ks),
                            case ((not al_truthy(xa_be_leaf_rw_closure_empty_p(R6, Ks))) orelse
                                ((not al_truthy(xa_be_leaf_rw_r5u64a_bails_ok_p(R6))) andalso
                                    al_truthy(xa_be_leaf_ub_has_mem_op_p(R6, maps:get("order", R6, nil))))) of
                                true -> fail;
                                false -> xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(R6, [r5u64a, Ks]))
                            end
                    end
            end
    end.

%% Use closure of a `raw-ptr56` carrier set P: each q in P is read only by single-operand `(l.val.bits q)` words and by
%% edge arguments into P. Returns the word sites `(bn . ins)` or 'fail.
xa_be_leaf_rw_ptr_closure(Ref, Pset, Qs, Acc) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> Acc;
        false ->
            R = xa_be_leaf_rw_ptr_q(Ref, Pset, al_car(Qs), xa_be_leaf_rw_sites(Ref, al_car(Qs)), Acc),
            case (R =:= fail) of
                true -> fail;
                false -> xa_be_leaf_rw_ptr_closure(Ref, Pset, al_cdr(Qs), R)
            end
    end.

xa_be_leaf_rw_ptr_q(Ref, Pset, Q, Ss, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Acc;
        false ->
            S = al_car(Ss),
            Ins = al_nth(2, S),
            case al_truthy(xa_be_leaf_rw_edge_site_p(Ref, S, Q, Pset)) of
                true -> xa_be_leaf_rw_ptr_q(Ref, Pset, Q, al_cdr(Ss), Acc);
                false -> case ((al_nth(1, S) =:= inst) andalso
                    (xa_be_leaf_rw_op(Ins) =:= "l.val.bits") andalso
                    (xa_list_len(xa_air_inst_args(Ins)) =:= 1) andalso
                    al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Ins, 0), Q)) andalso
                    (xa_be_leaf_rw_dty(Ins) =:= "i64")) of
                    true -> xa_be_leaf_rw_ptr_q(Ref, Pset, Q, al_cdr(Ss), al_cons(al_cons(al_nth(0, S), Ins), Acc));
                    false -> fail
                end
            end
    end.

%% Rewrite every word `(= (w i64) (l.val.bits q))` of ws to the bit-identical `(= (w i64) (l.shl q (i 3)))`.
xa_be_leaf_rw_ptr_words(Ref, Ws) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> Ref;
        false ->
            Bn = al_car(al_car(Ws)),
            Ins = al_cdr(al_car(Ws)),
            Ni = xa_air_mk_inst(
                xa_air_inst_dsts(Ins),
                "l.shl",
                [xa_be_leaf_rw_arg(Ins, 0), ['imm-i', 3]],
                nil,
                xa_air_inst_src(Ins),
                nil
            ),
            xa_be_leaf_rw_ptr_words(xa_be_leaf_rw_repl_inst(Ref, Bn, Ins, Ni), al_cdr(Ws))
    end.

%% True when every name of qs is a block or function parameter of type `val`.
xa_be_leaf_rw_val_params_p(Ref, Qs) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> true;
        false -> case al_truthy(begin
            D = xa_be_leaf_rw_def(Ref, al_car(Qs)),
            B = case ((is_list(D) andalso D =/= []) andalso (al_cdr(D) =:= param)) of
                true -> xa_be_leaf_rw_blk(Ref, al_car(D));
                false -> nil
            end,
            P = case al_truthy(B) of
                true -> xa_be_leaf_rw_find_param(xa_be_leaf_rb_params(B), al_car(Qs));
                false -> nil
            end,
            case al_truthy(P) of true -> (al_str(xa_air_v_param_type(P)) =:= "val"); false -> nil end
        end) of
            true -> xa_be_leaf_rw_val_params_p(Ref, al_cdr(Qs));
            false -> nil
        end
    end.

%% Profitability filter of R11p, part 1: some word of ws is untagged for an address, i.e. read by `(l.shr w (i 3))`
%% or `(l.sar w (i 3))`.
xa_be_leaf_rw_ptr_deref_p(Ref, Ws) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_rw_untag3_p(xa_be_leaf_rw_sites(Ref, xa_be_leaf_rw_d0(al_cdr(al_car(Ws)))))) of
            true -> true;
            false -> xa_be_leaf_rw_ptr_deref_p(Ref, al_cdr(Ws))
        end
    end.

xa_be_leaf_rw_untag3_p(Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            I = al_nth(2, al_car(Ss)),
            case (al_nth(1, al_car(Ss)) =:= inst) of
                true ->
                    case ((xa_be_leaf_rw_op(I) =:= "l.shr") orelse (xa_be_leaf_rw_op(I) =:= "l.sar")) of
                        true ->
                            xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 1), 3);
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> true;
            false -> xa_be_leaf_rw_untag3_p(al_cdr(Ss))
        end
    end.

%% Profitability filter of R11p, part 2: every read of every word of ws is a right shift by 3 or a compare with an
%% immediate, which R12 cancels or descales (an unused pointer has no words and qualifies). A pointer used only in
%% tagged arithmetic fails both parts and keeps its tagged carrier and its exact code.
xa_be_leaf_rw_ptr_free_p(Ref, Ws) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_rw_ptr_free_ss(xa_be_leaf_rw_sites(Ref, xa_be_leaf_rw_d0(al_cdr(al_car(Ws)))))) of
            true -> xa_be_leaf_rw_ptr_free_p(Ref, al_cdr(Ws));
            false -> nil
        end
    end.

xa_be_leaf_rw_ptr_free_ss(Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case al_truthy(begin
            I = al_nth(2, al_car(Ss)),
            case (al_nth(1, al_car(Ss)) =:= inst) of
                true ->
                    case case ((xa_be_leaf_rw_op(I) =:= "l.shr") orelse (xa_be_leaf_rw_op(I) =:= "l.sar")) of
                        true ->
                            xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 1), 3);
                        false -> nil
                    end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(xa_be_leaf_iv_cmp_op_p(xa_be_leaf_rw_op(I))) of
                                true ->
                                    case xa_be_leaf_rw_imm_s(xa_be_leaf_rw_arg(I, 0)) of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            xa_be_leaf_rw_imm_s(xa_be_leaf_rw_arg(I, 1))
                                    end;
                                false -> nil
                            end
                    end;
                false -> nil
            end
        end) of
            true -> xa_be_leaf_rw_ptr_free_ss(al_cdr(Ss));
            false -> nil
        end
    end.

%% (R11p) `raw-ptr56` carrier transaction for a C `c-ptr` parameter pn (tag `tagged-56-ptr`): the `c-sym` entry keeps
%% its `x >> 56 == 0` check but passes x raw instead of `x << 3`. Every read of the tagged word `(l.val.bits q)` (q the
%% parameter or a pass-through parameter carrying it) becomes `(l.shl q (i 3))`, the same 64-bit value, and the
%% carriers are retyped to `i64`. Any other read of the old `val` (call, store, `ret`, refinement), or failing both
%% profitability filters, fails the transaction.
xa_be_leaf_rw_r11_ptr(Ref, Pn) ->
    Tg = maps:get(Pn, maps:get("tags", Ref, nil), nil),
    Pset = case ((Tg =:= "tagged-56-ptr") andalso al_truthy(xa_be_leaf_rw_entry_pass_p(Ref, Pn))) of
        true -> xa_be_leaf_rw_pass_closure(Ref, [Pn]);
        false -> nil
    end,
    Ws = case (al_truthy(Pset) andalso al_truthy(xa_be_leaf_rw_val_params_p(Ref, Pset))) of
        true -> xa_be_leaf_rw_ptr_closure(Ref, Pset, Pset, nil);
        false -> fail
    end,
    case ((Ws =:= fail) orelse
        (not (al_truthy(xa_be_leaf_rw_ptr_deref_p(Ref, Ws)) orelse
            al_truthy(xa_be_leaf_rw_ptr_free_p(Ref, Ws))))) of
        true -> fail;
        false ->
            R1 = xa_be_leaf_rw_retype_all(xa_be_leaf_rw_ptr_words(Ref, Ws), Pset, "i64"),
            case (not al_truthy(xa_be_leaf_rw_closure_empty_p(R1, Pset))) of
                true -> fail;
                false ->
                    xa_be_leaf_rw_dirty(
                        xa_be_leaf_rw_log(
                            al_put(R1, "tags", al_put(maps:get("tags", R1, nil), Pn, "raw-ptr56")),
                            [r11, Pn, "raw-ptr56"]
                        )
                    )
            end
    end.

%% `(x . a)` when w is defined by `(op x (i a))` with exactly two operands, an `i64` destination, an `i64` variable x,
%% and `1 <= a <= amax`, else nil (a narrow shift wraps at its own width, so it never matches).
xa_be_leaf_rw_shift_src(Ref, W, Op, Amax) ->
    I = xa_be_leaf_rw_dop(Ref, W, Op),
    K = case al_truthy(I) of
        true -> xa_be_leaf_rw_arg(I, 1);
        false -> nil
    end,
    X = case al_truthy(I) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(I, 0));
        false -> nil
    end,
    case (al_truthy(X) andalso
        (xa_list_len(xa_air_inst_args(I)) =:= 2) andalso
        (xa_be_leaf_rw_dty(I) =:= "i64") andalso
        (xa_be_leaf_rw_ty(Ref, X) =:= "i64") andalso
        (is_list(K) andalso K =/= []) andalso
        (al_car(K) =:= 'imm-i') andalso
        is_number(al_nth(1, K)) andalso
        (al_nth(1, K) >= 1) andalso
        (al_nth(1, K) =< Amax)) of
        true -> al_cons(X, al_nth(1, K));
        false -> nil
    end.

%% `(x . a)` for an `i64` word `(l.shl x (i a))`, `1 <= a <= 62`, else nil.
xa_be_leaf_rw_shl_src(Ref, W) ->
    xa_be_leaf_rw_shift_src(Ref, W, "l.shl", 62).

%% `(x . a)` for an `i64` word `(l.sar x (i a))`, `1 <= a <= 3`, else nil.
xa_be_leaf_rw_sar_src(Ref, W) ->
    xa_be_leaf_rw_shift_src(Ref, W, "l.sar", 3).

%% Signed 64-bit machine word of operand o when it is an `(imm-i k)` (k reduced mod 2^64 first, Sol R4-1), else nil.
xa_be_leaf_rw_imm_s(O) ->
    case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'imm-i') andalso is_number(al_nth(1, O))) of
        true -> al_car(xa_be_leaf_iv_word(al_nth(1, O)));
        false -> nil
    end.

%% Shift amount of operand o when it is `(imm-i b)` with `1 <= b <= 63`, else nil.
xa_be_leaf_rw_shamt(O) ->
    case ((is_list(O) andalso O =/= []) andalso
        (al_car(O) =:= 'imm-i') andalso
        is_number(al_nth(1, O)) andalso
        (al_nth(1, O) >= 1) andalso
        (al_nth(1, O) =< 63)) of
        true -> al_nth(1, O);
        false -> nil
    end.

%% True when the signed view of x at block bn lies in [lo, hi].
xa_be_leaf_rw_src_in_p(An, Bn, X, Lo, Hi) ->
    V = xa_be_leaf_rw_av(An, Bn, [var, X]),
    ((not (V =:= bot)) andalso (xa_be_leaf_iv_lo(V) >= Lo) andalso (xa_be_leaf_iv_hi(V) =< Hi)).

%% Descaled compare operand of o for R12 at shift a: `(src . (var x))` for a word `(l.shl x (i a))` with x in
%% `[lo, 2^(63-a) - 1]` at bn; for an immediate, its signed 64-bit word s (and `s >= 0` for an unsigned compare, lo = 0,
%% where the unsigned word then equals s) divided by 2^a under rounding rd: 'exact (s must be a multiple), 'floor or
%% 'ceil, giving `(imm . (imm-i k'))`; else nil.
xa_be_leaf_rw_r12_opnd(Ref, An, Bn, O, A, Lo, Rd) ->
    Xs = xa_be_leaf_rw_shl_src(Ref, xa_be_leaf_rw_vname(O)),
    M = xa_be_leaf_iv_pow2(A),
    Sw = xa_be_leaf_rw_imm_s(O),
    case (al_truthy(Xs) andalso
        (al_cdr(Xs) =:= A) andalso
        al_truthy(xa_be_leaf_rw_src_in_p(An, Bn, al_car(Xs), Lo, (xa_be_leaf_iv_pow2(al_wrap((63 - A))) - 1)))) of
        true -> [src | [var, al_car(Xs)]];
        false -> case ((Sw =:= nil orelse Sw =:= []) orelse ((Lo >= 0) andalso (Sw < 0))) of
            true -> nil;
            false -> case (Rd =:= floor) of
                true -> [imm | ['imm-i', xa_be_leaf_iv_fdiv(Sw, M)]];
                false -> case (Rd =:= ceil) of
                    true -> [imm | ['imm-i', (0 - xa_be_leaf_iv_fdiv((0 - Sw), M))]];
                    false -> case (al_mod(Sw, M) == 0) of
                        true -> [imm | ['imm-i', al_div(Sw, M)]];
                        false -> nil
                    end
                end
            end
        end
    end.

%% Rounding of an immediate compared against a shift word x * 2^a under compare op, with the immediate on the right
%% (`x*2^a op k`) when right-p, else on the left (`k op x*2^a`): `x*2^a < k` iff `x < ceil(k/2^a)`, `x*2^a <= k` iff
%% `x <= floor(k/2^a)`, and symmetrically; equality needs an exact multiple.
xa_be_leaf_rw_r12_round(Op, RightP) ->
    case ((Op =:= "l.eq") orelse (Op =:= "l.ne")) of
        true -> exact;
        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ["l.lt", "l.ult", "l.ge", "l.uge"])) of
            true -> case al_truthy(RightP) of
                true -> ceil;
                false -> floor
            end;
            false -> case al_truthy(RightP) of
                true -> floor;
                false -> ceil
            end
        end
    end.

%% True when every variable operand of os has AIR type `i64`.
xa_be_leaf_rw_i64_opnds_p(Ref, Os) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> true;
        false -> case (al_truthy(xa_be_leaf_rw_vname(al_car(Os))) andalso
            (not (xa_be_leaf_rw_ty(Ref, xa_be_leaf_rw_vname(al_car(Os))) =:= "i64"))) of
            true -> nil;
            false -> xa_be_leaf_rw_i64_opnds_p(Ref, al_cdr(Os))
        end
    end.

%% Shift a of the first shift-word operand of a compare, or nil.
xa_be_leaf_rw_r12_cmp_a(Ref, Os) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_rw_shl_src(Ref, xa_be_leaf_rw_vname(al_car(Os)))) of
            true -> al_cdr(xa_be_leaf_rw_shl_src(Ref, xa_be_leaf_rw_vname(al_car(Os))));
            false -> xa_be_leaf_rw_r12_cmp_a(Ref, al_cdr(Os))
        end
    end.

%% R12's in-place rewrites (shift cancellation and compare descale) keep the cached interval analysis: each preserves
%% the value of every surviving SSA name (and the truth of every rewritten compare) and creates no name, so the
%% analysis of the earlier program stays a sound over-approximation of the new one. The base R12 distribution creates a
%% name and dirties the analysis; the R12g distribution keeps it (the rewritten name keeps its value, and its fresh names
%% read as top) until the explicit `R12w` refresh steps that open each R12g pass and close the R12g fixpoint.
%% `xa-be-leaf-rw-fresh` never hands out a name the cached analysis still knows (a name deleted since the last analysis
%% keeps its old interval there). Search and replay both reuse the analysis computed at the last dirtying step, so they
%% decide identically.
xa_be_leaf_rw_keep_an(Ref) ->
    Ref.

%% Replace nm's defining instruction ins (in bn) by `(= (nm i64) (op (var x) (i k)))`, or by x itself when k is 0.
xa_be_leaf_rw_r12_set(Ref, Bn, Ins, Nm, Op, X, K) ->
    xa_be_leaf_rw_keep_an(
        case (K =:= 0) of
            true -> xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(Ref, Nm, [var, X]), Nm, r12);
            false ->
                xa_be_leaf_rw_log(
                    xa_be_leaf_rw_repl_inst(
                        Ref,
                        Bn,
                        Ins,
                        xa_air_mk_inst(xa_air_inst_dsts(Ins), Op, [[var, X], ['imm-i', K]], nil, xa_air_inst_src(Ins), nil)
                    ),
                    [r12, Bn, Nm]
                )
        end
    ).

%% Shift-distribution operand of o at shift a for R12: `(var x)` for a single-use word `(l.shl x (i a))`, `(i k/2^a)`
%% for an immediate multiple of 2^a, else nil.
xa_be_leaf_rw_r12_dopnd(Ref, O, A) ->
    Xs = xa_be_leaf_rw_shl_src(Ref, xa_be_leaf_rw_vname(O)),
    case (al_truthy(Xs) andalso
        (al_cdr(Xs) =:= A) andalso
        (xa_be_leaf_rw_nuses(Ref, xa_be_leaf_rw_vname(O)) =:= 1)) of
        true -> [var, al_car(Xs)];
        false -> case (al_truthy(xa_be_leaf_rw_imm_s(O)) andalso
            (al_mod(xa_be_leaf_rw_imm_s(O), xa_be_leaf_iv_pow2(A)) == 0)) of
            true -> ['imm-i', al_div(xa_be_leaf_rw_imm_s(O), xa_be_leaf_iv_pow2(A))];
            false -> nil
        end
    end.

%% True when every read of nm is an instruction `(l.sar nm (i a))` or `(l.shr nm (i a))`, or (g) an `i64` `l.add`,
%% `l.sub`, `l.and`, `l.or` or `l.xor` (a distribution candidate itself, so a scaled chain unwinds bottom-up).
xa_be_leaf_rw_sar_a_uses_p(Ss, Nm, A, G) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case al_truthy(begin
            I = al_nth(2, al_car(Ss)),
            case (al_nth(1, al_car(Ss)) =:= inst) of
                true ->
                    case case ((xa_be_leaf_rw_op(I) =:= "l.sar") orelse (xa_be_leaf_rw_op(I) =:= "l.shr")) of
                        true ->
                            case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 0), Nm)) of
                                true ->
                                    xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 1), A);
                                false -> nil
                            end;
                        false -> nil
                    end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(G) of
                                true ->
                                    case al_truthy(xa_be_x64_leaf_in_p(xa_be_leaf_rw_op(I), ["l.add", "l.sub", "l.and", "l.or", "l.xor"])) of
                                        true ->
                                            (xa_be_leaf_rw_dty(I) =:= "i64");
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end;
                false -> nil
            end
        end) of
            true -> xa_be_leaf_rw_sar_a_uses_p(al_cdr(Ss), Nm, A, G);
            false -> nil
        end
    end.

%% Folded right shift of y by a for the R12 mask arm: `(l.sar x (i k+a))` when y is `(l.sar x (i k))`, `(l.shr x (i k+a))`
%% when y is `(l.shr x (i k))` with `k >= 1` (both exact: shifts by k then a compose, a sar past 63 is a sar by 63),
%% as `(op x k')`, else nil. The shifts are matched by `xa-be-leaf-rw-shift-src` (two operands, `i64` only).
xa_be_leaf_rw_r12_yfold(Ref, O, A) ->
    Y = xa_be_leaf_rw_vname(O),
    Si = case al_truthy(Y) of
        true -> xa_be_leaf_rw_shift_src(Ref, Y, "l.sar", 63);
        false -> nil
    end,
    Hi = case (al_truthy(Y) andalso (Si =:= nil orelse Si =:= [])) of
        true -> xa_be_leaf_rw_shift_src(Ref, Y, "l.shr", 63);
        false -> nil
    end,
    case al_truthy(Si) of
        true -> ["l.sar", al_car(Si), xa_be_leaf_iv_min(63, al_wrap((al_cdr(Si) + A)))];
        false -> case (al_truthy(Hi) andalso (al_wrap((al_cdr(Hi) + A)) =< 63)) of
            true -> ["l.shr", al_car(Hi), al_wrap((al_cdr(Hi) + A))];
            false -> nil
        end
    end.

%% Mask immediate m = s / 2^a of operand o for the R12 mask arm: its signed word s is a multiple of 2^a with
%% `0 <= s / 2^a < 2^(64-a)` (no bit at or above 64 - a, so the sign bits a right shift brings in are masked off), else nil.
xa_be_leaf_rw_r12_mask(O, A) ->
    Sw = xa_be_leaf_rw_imm_s(O),
    case (al_truthy(Sw) andalso
        (Sw >= 0) andalso
        (al_mod(Sw, xa_be_leaf_iv_pow2(A)) == 0) andalso
        (al_div(Sw, xa_be_leaf_iv_pow2(A)) < xa_be_leaf_iv_pow2(al_wrap((64 - A))))) of
        true -> al_div(Sw, xa_be_leaf_iv_pow2(A));
        false -> nil
    end.

%% (R12, distribution) `(op w0 w1)`, op one of `l.add`/`l.sub`/`l.and`/`l.or`/`l.xor`, over single-use shift words
%% `(l.shl x (i a))` and immediate multiples of 2^a, becomes `t = (op x0 x1)` then `(l.shl t (i a))`: every op commutes
%% with a left shift modulo 2^64. Mask arm: `(l.and y (i m * 2^a))` with y a right shift folded as above and
%% `0 <= m < 2^(64-a)` becomes `t = (l.and (y >> a) m)`, `(l.shl t (i a))` (a defaults to 3 when no shift word is
%% present). Applied only when every read of the result is a right shift by a or another distribution candidate.
xa_be_leaf_rw_r12_dist(Ref, Bn, Ins, Nm, Op, G) ->
    As = xa_air_inst_args(Ins),
    A0 = xa_be_leaf_rw_r12_cmp_a(Ref, As),
    A = case al_truthy(A0) of
        true -> A0;
        false -> case ((Op =:= "l.and") andalso
            (al_truthy(xa_be_leaf_rw_r12_mask(al_nth(0, As), 3)) orelse
                al_truthy(xa_be_leaf_rw_r12_mask(al_nth(1, As), 3)))) of
            true -> 3;
            false -> nil
        end
    end,
    P = case al_truthy(A) of
        true -> xa_be_leaf_rw_r12_dopnd(Ref, al_nth(0, As), A);
        false -> nil
    end,
    Q = case al_truthy(A) of
        true -> xa_be_leaf_rw_r12_dopnd(Ref, al_nth(1, As), A);
        false -> nil
    end,
    Fy = case ((A =:= nil orelse A =:= []) orelse (not al_truthy(G)) orelse (not (Op =:= "l.and"))) of
        true -> nil;
        false -> case ((P =:= nil orelse P =:= []) andalso
            (is_list(Q) andalso Q =/= []) andalso
            (al_car(Q) =:= 'imm-i') andalso
            al_truthy(xa_be_leaf_rw_r12_mask(al_nth(1, As), A))) of
            true -> al_cons(0, xa_be_leaf_rw_r12_yfold(Ref, al_nth(0, As), A));
            false -> case ((Q =:= nil orelse Q =:= []) andalso
                (is_list(P) andalso P =/= []) andalso
                (al_car(P) =:= 'imm-i') andalso
                al_truthy(xa_be_leaf_rw_r12_mask(al_nth(0, As), A))) of
                true -> al_cons(1, xa_be_leaf_rw_r12_yfold(Ref, al_nth(1, As), A));
                false -> nil
            end
        end
    end,
    Ss = xa_be_leaf_rw_sites(Ref, Nm),
    case ((A =:= nil orelse A =:= []) orelse
        (not (is_list(Ss) andalso Ss =/= [])) orelse
        (not al_truthy(xa_be_leaf_rw_sar_a_uses_p(Ss, Nm, A, G)))) of
        true -> fail;
        false -> case (al_truthy(P) andalso al_truthy(Q) andalso ((al_car(P) =:= var) orelse (al_car(Q) =:= var))) of
            true -> xa_be_leaf_rw_r12_dist_emit(Ref, Bn, Ins, Nm, Op, A, P, Q, nil, G);
            false -> case (al_truthy(Fy) andalso al_truthy(al_cdr(Fy))) of
                true -> xa_be_leaf_rw_r12_dist_mask(
                    Ref,
                    Bn,
                    Ins,
                    Nm,
                    A,
                    al_car(Fy),
                    al_cdr(Fy),
                    case (al_car(Fy) =:= 0) of
                        true -> Q;
                        false -> P
                    end
                );
                false -> fail
            end
        end
    end.

%% Emit `[pre...] t = (op p q)`, `nm = (l.shl t (i a))` in place of ins. R12 dirties the analysis; R12g keeps it (nm keeps
%% its value, and the fresh names, never known to the cached analysis, read as top until the explicit R12w refresh
%% that starts the next R12g pass).
xa_be_leaf_rw_r12_dist_emit(Ref, Bn, Ins, Nm, Op, A, P, Q, Pre, G) ->
    Fr = xa_be_leaf_rw_fresh(Ref, (Nm ++ "_r12t")),
    Tn = al_car(Fr),
    R1 = xa_be_leaf_rw_log(
        xa_be_leaf_rw_repl_inst_many(
            al_cdr(Fr),
            Bn,
            Ins,
            xa_append_fast(
                Pre,
                [
                    xa_be_leaf_rw_mk(Tn, "i64", Op, [P, Q]),
                    xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        "l.shl",
                        [[var, Tn], ['imm-i', A]],
                        nil,
                        xa_air_inst_src(Ins),
                        nil
                    )
                ]
            )
        ),
        [r12, Bn, Nm]
    ),
    case al_truthy(G) of
        true -> xa_be_leaf_rw_keep_an(R1);
        false -> xa_be_leaf_rw_dirty(R1)
    end.

%% Mask arm: `y' = (op x k)` (the folded right shift), then `t = (l.and y' m)` in the original operand order.
xa_be_leaf_rw_r12_dist_mask(Ref, Bn, Ins, Nm, A, Side, Fold, M) ->
    Fr = xa_be_leaf_rw_fresh(Ref, (Nm ++ "_r12y")),
    Yn = al_car(Fr),
    Yi = xa_be_leaf_rw_mk(Yn, "i64", al_nth(0, Fold), [[var, al_nth(1, Fold)], ['imm-i', al_nth(2, Fold)]]),
    case (Side =:= 0) of
        true -> xa_be_leaf_rw_r12_dist_emit(al_cdr(Fr), Bn, Ins, Nm, "l.and", A, [var, Yn], M, [Yi], true);
        false -> xa_be_leaf_rw_r12_dist_emit(al_cdr(Fr), Bn, Ins, Nm, "l.and", A, M, [var, Yn], [Yi], true)
    end.

%% (R12) Exact shift-pair cancellation on `i64` words (Tier-1 untagging). With `w = (l.shl x (i a))`:
%% `(l.sar w (i b))` for x in `[-2^(63-a), 2^(63-a) - 1]`, or `(l.shr w (i b))` for x in `[0, 2^(63-a) - 1]`, never
%% drops a bit of x, so it equals `x` (a = b), `(l.shl x (i a-b))` (a > b), or `(op x (i b-a))` (a < b). With
%% `w = (l.sar x (i a))`, `a <= 3`, and x proven `Z` (low 3 bits zero), `(l.shl w (i b))` equals `x`, `(l.shl x (i b-a))`,
%% or `(l.sar x (i a-b))`. A compare of `(l.shl x (i a))` words (one shared a, all `i64`) and immediates equals the
%% compare of the sources and the immediates' signed 64-bit words divided by 2^a (exactly for `l.eq`/`l.ne`, else
%% rounded toward the side that keeps the order: `x*2^a < k` iff `x < ceil(k/2^a)`) when every source lies in
%% `[-2^(63-a), 2^(63-a) - 1]` (unsigned compares: `[0, 2^(63-a) - 1]` and immediate words `>= 0`), because
%% `x -> x * 2^a` is then exact and strictly monotonic in both views.
xa_be_leaf_rw_r12(Ref, Nm) ->
    xa_be_leaf_rw_r12_opt(Ref, Nm, nil).

%% R12 (g nil) or R12g (g t: the distribution also covers `l.and`/`l.or`/`l.xor`, the mask arm, and results read by
%% further distribution candidates).
xa_be_leaf_rw_r12_opt(Ref, Nm, G) ->
    Ra = xa_be_leaf_rw_an(Ref),
    Ref1 = al_car(Ra),
    An = al_cdr(Ra),
    D = case (An =:= fail) of
        true -> nil;
        false -> xa_be_leaf_rw_def(Ref1, Nm)
    end,
    Ins = case ((is_list(D) andalso D =/= []) andalso (not (al_cdr(D) =:= param))) of
        true -> al_cdr(D);
        false -> nil
    end,
    Bn = case al_truthy(Ins) of
        true -> al_car(D);
        false -> nil
    end,
    Op = case al_truthy(Ins) of
        true -> xa_be_leaf_rw_op(Ins);
        false -> ""
    end,
    Two = case al_truthy(Ins) of
        true ->
            ((xa_list_len(xa_air_inst_args(Ins)) =:= 2) andalso
                (xa_be_leaf_rw_dty(Ins) =:= case al_truthy(xa_be_leaf_iv_cmp_op_p(Op)) of
                    true -> "b1";
                    false -> "i64"
                end));
        false -> nil
    end,
    B = case al_truthy(Two) of
        true -> xa_be_leaf_rw_shamt(xa_be_leaf_rw_arg(Ins, 1));
        false -> nil
    end,
    W = case al_truthy(Two) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ins, 0));
        false -> nil
    end,
    case (al_truthy(B) andalso
        al_truthy(W) andalso
        ((Op =:= "l.sar") orelse (Op =:= "l.shr")) andalso
        al_truthy(xa_be_leaf_rw_shl_src(Ref1, W))) of
        true -> Xs = xa_be_leaf_rw_shl_src(Ref1, W),
        X = al_car(Xs),
        A = al_cdr(Xs),
        Hi = (xa_be_leaf_iv_pow2(al_wrap((63 - A))) - 1),
        case (not al_truthy(xa_be_leaf_rw_src_in_p(
            An,
            Bn,
            X,
            case (Op =:= "l.sar") of
                true -> (0 - xa_be_leaf_iv_pow2(al_wrap((63 - A))));
                false -> 0
            end,
            Hi
        ))) of
            true -> fail;
            false -> case (A >= B) of
                true -> xa_be_leaf_rw_r12_set(Ref1, Bn, Ins, Nm, "l.shl", X, al_wrap((A - B)));
                false -> xa_be_leaf_rw_r12_set(Ref1, Bn, Ins, Nm, Op, X, al_wrap((B - A)))
            end
        end;
        false -> case (al_truthy(B) andalso
            al_truthy(W) andalso
            (Op =:= "l.shl") andalso
            al_truthy(xa_be_leaf_rw_sar_src(Ref1, W))) of
            true -> Xs_1 = xa_be_leaf_rw_sar_src(Ref1, W),
            X_1 = al_car(Xs_1),
            A_1 = al_cdr(Xs_1),
            V = xa_be_leaf_rw_av(An, Bn, [var, X_1]),
            case ((V =:= bot) orelse (not al_truthy(xa_be_leaf_iv_z(V)))) of
                true -> fail;
                false -> case (B >= A_1) of
                    true -> xa_be_leaf_rw_r12_set(Ref1, Bn, Ins, Nm, "l.shl", X_1, al_wrap((B - A_1)));
                    false -> xa_be_leaf_rw_r12_set(Ref1, Bn, Ins, Nm, "l.sar", X_1, al_wrap((A_1 - B)))
                end
            end;
            false -> case (al_truthy(Two) andalso
                ((Op =:= "l.add") orelse
                    (Op =:= "l.sub") orelse
                    (al_truthy(G) andalso al_truthy(xa_be_x64_leaf_in_p(Op, ["l.and", "l.or", "l.xor"]))))) of
                true -> xa_be_leaf_rw_r12_dist(Ref1, Bn, Ins, Nm, Op, G);
                false -> case (al_truthy(Two) andalso
                    al_truthy(xa_be_leaf_iv_cmp_op_p(Op)) andalso
                    al_truthy(xa_be_leaf_rw_r12_cmp_a(Ref1, xa_air_inst_args(Ins))) andalso
                    al_truthy(xa_be_leaf_rw_i64_opnds_p(Ref1, xa_air_inst_args(Ins)))) of
                    true -> A_2 = xa_be_leaf_rw_r12_cmp_a(Ref1, xa_air_inst_args(Ins)),
                    Lo = case al_truthy(xa_be_x64_leaf_in_p(Op, ["l.ult", "l.ule", "l.ugt", "l.uge"])) of
                        true -> 0;
                        false -> (0 - xa_be_leaf_iv_pow2(al_wrap((63 - A_2))))
                    end,
                    P = xa_be_leaf_rw_r12_opnd(
                        Ref1,
                        An,
                        Bn,
                        xa_be_leaf_rw_arg(Ins, 0),
                        A_2,
                        Lo,
                        xa_be_leaf_rw_r12_round(Op, nil)
                    ),
                    Q = xa_be_leaf_rw_r12_opnd(
                        Ref1,
                        An,
                        Bn,
                        xa_be_leaf_rw_arg(Ins, 1),
                        A_2,
                        Lo,
                        xa_be_leaf_rw_r12_round(Op, true)
                    ),
                    case (al_truthy(P) andalso al_truthy(Q) andalso ((al_car(P) =:= src) orelse (al_car(Q) =:= src))) of
                        true ->
                            xa_be_leaf_rw_keep_an(
                                xa_be_leaf_rw_log(
                                    xa_be_leaf_rw_repl_inst(
                                        Ref1,
                                        Bn,
                                        Ins,
                                        xa_air_mk_inst(
                                            xa_air_inst_dsts(Ins),
                                            xa_air_inst_op(Ins),
                                            [al_cdr(P), al_cdr(Q)],
                                            xa_air_inst_facts(Ins),
                                            xa_air_inst_src(Ins),
                                            xa_air_inst_attrs(Ins)
                                        )
                                    ),
                                    [r12, Bn, Nm]
                                )
                            );
                        false -> fail
                    end;
                    false -> fail
                end
            end
        end
    end.

%% True when operand o is an `(imm-i k)` whose signed 64-bit word is a multiple of 8.
xa_be_leaf_rw_imm8_p(O) ->
    case al_truthy(xa_be_leaf_rw_imm_s(O)) of
        true ->
            (al_mod(xa_be_leaf_rw_imm_s(O), 8) == 0);
        false -> nil
    end.

%% `(y . c)` when ins is `(l.add y (i c))`, `(l.add (i c) y)`, or `(l.sub y (i -c))` on `i64` with c a multiple of 8.
xa_be_leaf_rw_iv8_step(Ins) ->
    Op = xa_be_leaf_rw_op(Ins),
    As = xa_air_inst_args(Ins),
    A0 = case (is_list(As) andalso As =/= []) of
        true -> al_car(As);
        false -> nil
    end,
    A1 = case ((is_list(As) andalso As =/= []) andalso al_pairp(al_cdr(As))) of
        true -> al_nth(1, As);
        false -> nil
    end,
    case ((not (xa_be_leaf_rw_dty(Ins) =:= "i64")) orelse (not (xa_list_len(As) =:= 2))) of
        true -> nil;
        false -> case ((Op =:= "l.add") andalso
            al_truthy(xa_be_leaf_rw_vname(A0)) andalso
            al_truthy(xa_be_leaf_rw_imm8_p(A1))) of
            true -> al_cons(xa_be_leaf_rw_vname(A0), xa_be_leaf_rw_imm_s(A1));
            false -> case ((Op =:= "l.add") andalso
                al_truthy(xa_be_leaf_rw_vname(A1)) andalso
                al_truthy(xa_be_leaf_rw_imm8_p(A0))) of
                true -> al_cons(xa_be_leaf_rw_vname(A1), xa_be_leaf_rw_imm_s(A0));
                false -> case ((Op =:= "l.sub") andalso
                    al_truthy(xa_be_leaf_rw_vname(A0)) andalso
                    al_truthy(xa_be_leaf_rw_imm8_p(A1))) of
                    true -> al_cons(xa_be_leaf_rw_vname(A0), (0 - xa_be_leaf_rw_imm_s(A1)));
                    false -> nil
                end
            end
        end
    end.

%% Closure state `(seen adds params consumers)` of R13 from the worklist: member block parameters `(bn . j)` (non-entry,
%% `i64`) whose every incoming argument is a member, an immediate multiple of 8, or a word `(l.shl x (i 3))` with x in
%% `[-2^60, 2^60 - 1]`; member steps `(bn . ins)` (`l.add`/`l.sub` by a multiple of 8 of a member, proven free of signed
%% overflow); and consumers `(l.sar m (i 3))`. Every other read of a member fails ('fail).
xa_be_leaf_rw_iv8_close(Ref, An, Work, St, Fuel) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> St;
        false -> case (Fuel =< 0) of
            true -> fail;
            false -> case maps:is_key(al_car(Work), al_nth(0, St)) of
                true -> xa_be_leaf_rw_iv8_close(Ref, An, al_cdr(Work), St, Fuel);
                false -> N = al_car(Work),
                St1 = [al_put(al_nth(0, St), N, true), al_nth(1, St), al_nth(2, St), al_nth(3, St)],
                R = xa_be_leaf_rw_iv8_def(Ref, An, N, St1),
                case (R =:= fail) of
                    true -> fail;
                    false ->
                        U = xa_be_leaf_rw_iv8_uses(Ref, N, xa_be_leaf_rw_sites(Ref, N), al_car(R), al_cdr(R)),
                        case (U =:= fail) of
                            true -> fail;
                            false ->
                                xa_be_leaf_rw_iv8_close(
                                    Ref,
                                    An,
                                    xa_append_fast(al_car(U), al_cdr(Work)),
                                    al_cdr(U),
                                    al_wrap((Fuel - 1))
                                )
                        end
                end
            end
        end
    end.

%% Definition obligations of member n: `(new-work . st)` or 'fail.
xa_be_leaf_rw_iv8_def(Ref, An, N, St) ->
    D = xa_be_leaf_rw_def(Ref, N),
    case (D =:= nil orelse D =:= []) of
        true -> fail;
        false -> case (al_cdr(D) =:= param) of
            true -> Bn = al_car(D),
            B = xa_be_leaf_rw_blk(Ref, Bn),
            Ps = xa_be_leaf_rb_params(B),
            J = xa_be_leaf_rw_pidx(Ps, N, 0),
            P = case al_truthy(J) of
                true -> al_nth(J, Ps);
                false -> nil
            end,
            case ((J =:= nil orelse J =:= []) orelse
                (Bn =:= al_car(maps:get("order", Ref, nil))) orelse
                (not (al_str(xa_air_v_param_type(P)) =:= "i64"))) of
                true -> fail;
                false ->
                    W = xa_be_leaf_rw_iv8_ins(Ref, An, xa_be_leaf_rw_refs_to(Ref, Bn), J, nil),
                    case (W =:= fail) of
                        true -> fail;
                        false -> [W | [al_nth(0, St), al_nth(1, St), al_cons(al_cons(Bn, J), al_nth(2, St)), al_nth(3, St)]]
                    end
            end;
            false -> Bn_1 = al_car(D),
            Ins = al_cdr(D),
            Yc = xa_be_leaf_rw_iv8_step(Ins),
            V = case al_truthy(Yc) of
                true -> xa_be_leaf_rw_av(An, Bn_1, [var, al_car(Yc)]);
                false -> bot
            end,
            case ((V =:= bot) orelse
                ((xa_be_leaf_iv_lo(V) + al_cdr(Yc)) < xa_be_leaf_iv_smin()) orelse
                ((xa_be_leaf_iv_hi(V) + al_cdr(Yc)) > xa_be_leaf_iv_smax())) of
                true -> fail;
                false -> [[al_car(Yc)] | [al_nth(0, St), al_cons(al_cons(Bn_1, Ins), al_nth(1, St)), al_nth(2, St), al_nth(3, St)]]
            end
        end
    end.

%% Incoming arguments at position j over the references rs `(pbn slot args)`: member names to visit, or 'fail.
xa_be_leaf_rw_iv8_ins(Ref, An, Rs, J, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false ->
            A = al_nth(J, al_nth(2, al_car(Rs))),
            Y = xa_be_leaf_rw_vname(A),
            Xs = case al_truthy(Y) of
                true -> xa_be_leaf_rw_shl_src(Ref, Y);
                false -> nil
            end,
            case al_truthy(xa_be_leaf_rw_imm8_p(A)) of
                true -> xa_be_leaf_rw_iv8_ins(Ref, An, al_cdr(Rs), J, Acc);
                false -> case (al_truthy(Xs) andalso
                    (al_cdr(Xs) =:= 3) andalso
                    al_truthy(xa_be_leaf_rw_src_in_p(
                        An,
                        al_nth(0, al_car(Rs)),
                        al_car(Xs),
                        (0 - xa_be_leaf_iv_pow2(60)),
                        (xa_be_leaf_iv_pow2(60) - 1)
                    ))) of
                    true -> xa_be_leaf_rw_iv8_ins(Ref, An, al_cdr(Rs), J, Acc);
                    false -> case (al_truthy(Y) andalso (not al_truthy(Xs))) of
                        true -> xa_be_leaf_rw_iv8_ins(Ref, An, al_cdr(Rs), J, al_cons(Y, Acc));
                        false -> fail
                    end
                end
            end
    end.

%% Read obligations of member n over its sites ss: `(new-work . st)` or 'fail.
xa_be_leaf_rw_iv8_uses(Ref, N, Ss, Work, St) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> al_cons(Work, St);
        false ->
            S = al_car(Ss),
            Ins = al_nth(2, S),
            Op = case (al_nth(1, S) =:= inst) of
                true -> xa_be_leaf_rw_op(Ins);
                false -> ""
            end,
            case ((Op =:= "l.sar") andalso
                al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Ins, 0), N)) andalso
                al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ins, 1), 3)) andalso
                (xa_list_len(xa_air_inst_args(Ins)) =:= 2) andalso
                (xa_be_leaf_rw_dty(Ins) =:= "i64")) of
                true -> xa_be_leaf_rw_iv8_uses(
                    Ref,
                    N,
                    al_cdr(Ss),
                    Work,
                    [al_nth(0, St), al_nth(1, St), al_nth(2, St), al_cons(xa_be_leaf_rw_d0(Ins), al_nth(3, St))]
                );
                false -> case ((Op =:= "l.add") andalso
                    al_truthy(xa_be_leaf_rw_iv8_step(Ins)) andalso
                    (al_car(xa_be_leaf_rw_iv8_step(Ins)) =:= N) andalso
                    (xa_be_leaf_rw_count_ops(xa_air_inst_args(Ins), N, 0) =:= 1)) of
                    true -> xa_be_leaf_rw_iv8_uses(Ref, N, al_cdr(Ss), al_cons(xa_be_leaf_rw_d0(Ins), Work), St);
                    false -> case ((Op =:= "l.sub") andalso
                        al_truthy(xa_be_leaf_rw_iv8_step(Ins)) andalso
                        al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Ins, 0), N))) of
                        true -> xa_be_leaf_rw_iv8_uses(Ref, N, al_cdr(Ss), al_cons(xa_be_leaf_rw_d0(Ins), Work), St);
                        false -> case ((al_nth(1, S) =:= term) andalso
                            (xa_be_leaf_rw_count_ops(xa_air_term_args(Ins), N, 0) =:= xa_be_leaf_rw_count_ref_args(xa_be_leaf_iv_term_refs(Ins), N, 0))) of
                            true -> xa_be_leaf_rw_iv8_uses(
                                Ref,
                                N,
                                al_cdr(Ss),
                                xa_be_leaf_rw_iv8_targets(Ref, xa_be_leaf_iv_term_refs(Ins), N, Work),
                                St
                            );
                            false -> fail
                        end
                    end
                end
            end
    end.

%% Parameter names receiving n through the block references rs.
xa_be_leaf_rw_iv8_targets(Ref, Rs, N, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false ->
            xa_be_leaf_rw_iv8_targets(
                Ref,
                al_cdr(Rs),
                N,
                xa_be_leaf_rw_iv8_tgt_ps(
                    al_nth(2, al_car(Rs)),
                    xa_be_leaf_rb_params(xa_be_leaf_rw_blk(Ref, al_nth(1, al_car(Rs)))),
                    N,
                    Acc
                )
            )
    end.

xa_be_leaf_rw_iv8_tgt_ps(As, Ps, N, Acc) ->
    case ((As =:= nil orelse As =:= []) orelse (Ps =:= nil orelse Ps =:= [])) of
        true -> Acc;
        false -> case al_truthy(xa_be_leaf_rw_var_p(al_car(As), N)) of
            true -> xa_be_leaf_rw_iv8_tgt_ps(al_cdr(As), al_cdr(Ps), N, al_cons(al_car(al_car(Ps)), Acc));
            false -> xa_be_leaf_rw_iv8_tgt_ps(al_cdr(As), al_cdr(Ps), N, Acc)
        end
    end.

%% Descaled incoming argument: `(i k/8)` for `(i k)`, x for a word `(l.shl x (i 3))`, else unchanged.
xa_be_leaf_rw_iv8_arg(Ref, A) ->
    Xs = case al_truthy(xa_be_leaf_rw_vname(A)) of
        true -> xa_be_leaf_rw_shl_src(Ref, xa_be_leaf_rw_vname(A));
        false -> nil
    end,
    case al_truthy(xa_be_leaf_rw_imm8_p(A)) of
        true -> ['imm-i', al_div(xa_be_leaf_rw_imm_s(A), 8)];
        false -> case (al_truthy(Xs) andalso (al_cdr(Xs) =:= 3)) of
            true -> [var, al_car(Xs)];
            false -> A
        end
    end.

xa_be_leaf_rw_iv8_nth(Ref, Xs, J, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (J =:= 0) of
            true -> xa_rev_prepend(Acc, al_cons(xa_be_leaf_rw_iv8_arg(Ref, al_car(Xs)), al_cdr(Xs)));
            false -> xa_be_leaf_rw_iv8_nth(Ref, al_cdr(Xs), al_wrap((J - 1)), al_cons(al_car(Xs), Acc))
        end
    end.

xa_be_leaf_rw_iv8_ops(Ref, Os, Bn, J, Acc) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Os)) andalso
            (al_car(al_car(Os)) =:= 'blk-ref') andalso
            (al_nth(1, al_car(Os)) =:= Bn)) of
            true -> xa_be_leaf_rw_iv8_ops(
                Ref,
                al_cdr(Os),
                Bn,
                J,
                al_cons(['blk-ref', Bn, xa_be_leaf_rw_iv8_nth(Ref, al_nth(2, al_car(Os)), J, nil)], Acc)
            );
            false -> case (al_pairp(al_car(Os)) andalso
                (al_car(al_car(Os)) =:= 'sw-arm') andalso
                al_pairp(al_nth(2, al_car(Os))) andalso
                (al_nth(1, al_nth(2, al_car(Os))) =:= Bn)) of
                true -> xa_be_leaf_rw_iv8_ops(
                    Ref,
                    al_cdr(Os),
                    Bn,
                    J,
                    al_cons([
                        'sw-arm',
                        al_nth(1, al_car(Os)),
                        ['blk-ref', Bn, xa_be_leaf_rw_iv8_nth(Ref, al_nth(2, al_nth(2, al_car(Os))), J, nil)]
                    ], Acc)
                );
                false -> xa_be_leaf_rw_iv8_ops(Ref, al_cdr(Os), Bn, J, al_cons(al_car(Os), Acc))
            end
        end
    end.

%% Descale argument j of every reference to member parameter block bn (over its predecessors pns).
xa_be_leaf_rw_iv8_edges(Ref, Pns, Bn, J) ->
    case (Pns =:= nil orelse Pns =:= []) of
        true -> Ref;
        false ->
            Tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(Ref, al_car(Pns))),
            xa_be_leaf_rw_iv8_edges(
                xa_be_leaf_rw_set_term(
                    Ref,
                    al_car(Pns),
                    xa_air_mk_term(
                        xa_air_term_op(Tm),
                        xa_be_leaf_rw_iv8_ops(Ref, xa_air_term_args(Tm), Bn, J, nil),
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    )
                ),
                al_cdr(Pns),
                Bn,
                J
            )
    end.

xa_be_leaf_rw_iv8_params(Ref, Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Ref;
        false ->
            Bn = al_car(al_car(Ps)),
            Pr = maps:get("preds", Ref, nil),
            Pns = case maps:is_key(Bn, Pr) of
                true -> maps:keys(maps:get(Bn, Pr, nil));
                false -> nil
            end,
            xa_be_leaf_rw_iv8_params(xa_be_leaf_rw_iv8_edges(Ref, Pns, Bn, al_cdr(al_car(Ps))), al_cdr(Ps))
    end.

xa_be_leaf_rw_iv8_adds(Ref, As) ->
    case (As =:= nil orelse As =:= []) of
        true -> Ref;
        false ->
            Bn = al_car(al_car(As)),
            Ins = al_cdr(al_car(As)),
            Nas = xa_be_leaf_rw_iv8_ops_imm(xa_air_inst_args(Ins), nil),
            xa_be_leaf_rw_iv8_adds(
                xa_be_leaf_rw_repl_inst(
                    Ref,
                    Bn,
                    Ins,
                    xa_air_mk_inst(xa_air_inst_dsts(Ins), xa_air_inst_op(Ins), Nas, nil, xa_air_inst_src(Ins), nil)
                ),
                al_cdr(As)
            )
    end.

xa_be_leaf_rw_iv8_ops_imm(Os, Acc) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_be_leaf_rw_imm8_p(al_car(Os))) of
            true -> xa_be_leaf_rw_iv8_ops_imm(
                al_cdr(Os),
                al_cons(['imm-i', al_div(xa_be_leaf_rw_imm_s(al_car(Os)), 8)], Acc)
            );
            false -> xa_be_leaf_rw_iv8_ops_imm(al_cdr(Os), al_cons(al_car(Os), Acc))
        end
    end.

xa_be_leaf_rw_iv8_cons(Ref, Cs) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Ref;
        false ->
            Ins = xa_be_leaf_rw_dinst(Ref, al_car(Cs)),
            M = xa_be_leaf_rw_arg(Ins, 0),
            xa_be_leaf_rw_iv8_cons(
                xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(Ref, al_car(Cs), M), al_car(Cs), r13),
                al_cdr(Cs)
            )
    end.

%% (R13) Descale a scaled `i64` induction network seeded at block parameter q: every member m is a multiple of 8 whose
%% only non-member reads are `(l.sar m (i 3))`. Each member is replaced by `sar(m, 3)` in place: parameters keep their
%% names, entering immediates k become k/8, entering `(l.shl x (i 3))` words become x, steps `m +/- c` become `m +/- c/8`
%% (exact because the old step is proven free of signed overflow), and every `(l.sar m (i 3))` read takes m directly.
xa_be_leaf_rw_r13(Ref, Q) ->
    Ra = xa_be_leaf_rw_an(Ref),
    Ref1 = al_car(Ra),
    An = al_cdr(Ra),
    St = case (An =:= fail) of
        true -> fail;
        false -> xa_be_leaf_rw_iv8_close(Ref1, An, [Q], [#{}, nil, nil, nil], 64)
    end,
    case ((St =:= fail) orelse al_null(al_nth(3, St)) orelse al_null(al_nth(2, St))) of
        true -> fail;
        false ->
            R1 = xa_be_leaf_rw_iv8_params(Ref1, al_nth(2, St)),
            R2 = xa_be_leaf_rw_iv8_adds(R1, al_nth(1, St)),
            R3 = xa_be_leaf_rw_iv8_cons(R2, al_nth(3, St)),
            xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(R3, [r13, Q]))
    end.

%% Closure state `(seen members words)` of R14 from the worklist: member parameters are non-entry `val` block
%% parameters connected through block edges (a member's incoming member arguments and the parameters its edges reach);
%% every read of a member is a single-operand `(l.val.bits m)` word (collected as `(bn . ins)`) or an edge argument into
%% a member; every incoming argument is a variable of type `val`. Anything else fails ('fail).
xa_be_leaf_rw_r14_close(Ref, Work, St, Fuel) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> St;
        false -> case (Fuel =< 0) of
            true -> fail;
            false -> case maps:is_key(al_car(Work), al_nth(0, St)) of
                true -> xa_be_leaf_rw_r14_close(Ref, al_cdr(Work), St, Fuel);
                false -> N = al_car(Work),
                D = xa_be_leaf_rw_def(Ref, N),
                Bn = case ((is_list(D) andalso D =/= []) andalso (al_cdr(D) =:= param)) of
                    true -> al_car(D);
                    false -> nil
                end,
                J = case al_truthy(Bn) of
                    true -> xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(Ref, Bn)), N, 0);
                    false -> nil
                end,
                case ((J =:= nil orelse J =:= []) orelse
                    (Bn =:= al_car(maps:get("order", Ref, nil))) orelse
                    (not (xa_be_leaf_rw_ty(Ref, N) =:= "val"))) of
                    true -> fail;
                    false ->
                        Ins = xa_be_leaf_rw_r14_ins(Ref, xa_be_leaf_rw_refs_to(Ref, Bn), J, nil),
                        Us = case (Ins =:= fail) of
                            true -> fail;
                            false -> xa_be_leaf_rw_r14_uses(Ref, N, xa_be_leaf_rw_sites(Ref, N), nil, al_nth(2, St))
                        end,
                        case (Us =:= fail) of
                            true -> fail;
                            false ->
                                xa_be_leaf_rw_r14_close(
                                    Ref,
                                    xa_append_fast(Ins, xa_append_fast(al_car(Us), al_cdr(Work))),
                                    [al_put(al_nth(0, St), N, al_cons(Bn, J)), al_cons(N, al_nth(1, St)), al_cdr(Us)],
                                    al_wrap((Fuel - 1))
                                )
                        end
                end
            end
        end
    end.

%% Incoming arguments at position j: the `val` parameters of non-entry blocks among them (to visit), or 'fail when an
%% argument is not a `val` variable.
xa_be_leaf_rw_r14_ins(Ref, Rs, J, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false ->
            A = al_nth(J, al_nth(2, al_car(Rs))),
            Y = xa_be_leaf_rw_vname(A),
            D = case al_truthy(Y) of
                true -> xa_be_leaf_rw_def(Ref, Y);
                false -> nil
            end,
            case ((Y =:= nil orelse Y =:= []) orelse (not (xa_be_leaf_rw_ty(Ref, Y) =:= "val"))) of
                true -> fail;
                false -> case ((is_list(D) andalso D =/= []) andalso
                    (al_cdr(D) =:= param) andalso
                    (not (al_car(D) =:= al_car(maps:get("order", Ref, nil))))) of
                    true -> xa_be_leaf_rw_r14_ins(Ref, al_cdr(Rs), J, al_cons(Y, Acc));
                    false -> xa_be_leaf_rw_r14_ins(Ref, al_cdr(Rs), J, Acc)
                end
            end
    end.

%% Reads of member n over its sites ss: `(params-to-visit . words)` or 'fail.
xa_be_leaf_rw_r14_uses(Ref, N, Ss, Work, Ws) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> al_cons(Work, Ws);
        false ->
            S = al_car(Ss),
            Ins = al_nth(2, S),
            case ((al_nth(1, S) =:= inst) andalso
                (xa_be_leaf_rw_op(Ins) =:= "l.val.bits") andalso
                (xa_list_len(xa_air_inst_args(Ins)) =:= 1) andalso
                al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Ins, 0), N)) andalso
                (xa_be_leaf_rw_dty(Ins) =:= "i64") andalso
                (not al_truthy(xa_be_leaf_rw_r14_cmp_read_p(xa_be_leaf_rw_sites(Ref, xa_be_leaf_rw_d0(Ins)))))) of
                true -> xa_be_leaf_rw_r14_uses(Ref, N, al_cdr(Ss), Work, al_cons(al_cons(al_nth(0, S), Ins), Ws));
                false -> case ((al_nth(1, S) =:= term) andalso
                    (not (al_str(xa_air_term_op(Ins)) =:= "switch")) andalso
                    (xa_be_leaf_rw_count_ops(xa_air_term_args(Ins), N, 0) =:= xa_be_leaf_rw_count_ref_args(xa_be_leaf_iv_term_refs(Ins), N, 0))) of
                    true -> xa_be_leaf_rw_r14_uses(
                        Ref,
                        N,
                        al_cdr(Ss),
                        xa_be_leaf_rw_iv8_targets(Ref, xa_be_leaf_iv_term_refs(Ins), N, Work),
                        Ws
                    );
                    false -> fail
                end
            end
    end.

%% True when some read in ss is a compare: a carrier whose word is compared is a loop counter or bound, which the
%% interval analysis models as a counted-loop closed form over the tagged word, so R14 leaves it tagged.
xa_be_leaf_rw_r14_cmp_read_p(Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> nil;
        false -> case ((al_nth(1, al_car(Ss)) =:= inst) andalso
            al_truthy(xa_be_leaf_iv_cmp_op_p(xa_be_leaf_rw_op(al_nth(2, al_car(Ss)))))) of
            true -> true;
            false -> xa_be_leaf_rw_r14_cmp_read_p(al_cdr(Ss))
        end
    end.

%% Replace argument j of the block reference into bn at slot (the `xa-be-leaf-iv-term-refs` numbering: 0 jump, 1/2 br,
%% 3.. switch targets over arms and default) of block pbn's terminator by operand o; 'fail unless exactly one reference
%% sits at that slot, targets bn and has an argument j.
xa_be_leaf_rw_r14_set_arg(Ref, Pbn, Bn, Slot, J, O) ->
    Tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(Ref, Pbn)),
    Op = al_str(xa_air_term_op(Tm)),
    Ta = xa_air_term_args(Tm),
    R = case (Op =:= "jump") of
        true -> xa_be_leaf_rw_r14_args(Ta, 0, Bn, Slot, J, O, nil, 0);
        false -> case (((Op =:= "br") orelse (Op =:= "switch")) andalso (is_list(Ta) andalso Ta =/= [])) of
            true -> Rr = xa_be_leaf_rw_r14_args(
                al_cdr(Ta),
                case (Op =:= "br") of
                    true -> 1;
                    false -> 3
                end,
                Bn,
                Slot,
                J,
                O,
                nil,
                0
            ),
            al_cons(al_cons(al_car(Ta), al_car(Rr)), al_cdr(Rr));
            false -> al_cons(nil, 0)
        end
    end,
    case (not (al_cdr(R) =:= 1)) of
        true -> fail;
        false ->
            xa_be_leaf_rw_set_term(
                Ref,
                Pbn,
                xa_air_mk_term(xa_air_term_op(Tm), al_car(R), xa_air_term_src(Tm), xa_air_term_attrs(Tm))
            )
    end.

%% Walk terminator operands as from slot k like `xa-be-leaf-iv-brefs` (a bare `blk-ref` or a `sw-arm` around one takes a
%% slot): `(operands . hits)` with the reference at slot rewritten when it targets bn and has an argument j.
xa_be_leaf_rw_r14_args(As, K, Bn, Slot, J, O, Acc, Hit) ->
    case (As =:= nil orelse As =:= []) of
        true -> al_cons(lists:reverse(Acc), Hit);
        false -> case (al_pairp(al_car(As)) andalso (al_car(al_car(As)) =:= 'blk-ref')) of
            true -> Ok = ((K =:= Slot) andalso
                (al_nth(1, al_car(As)) =:= Bn) andalso
                (J < xa_list_len(al_nth(2, al_car(As))))),
            xa_be_leaf_rw_r14_args(
                al_cdr(As),
                al_wrap((K + 1)),
                Bn,
                Slot,
                J,
                O,
                al_cons(case al_truthy(Ok) of
                    true -> ['blk-ref', Bn, xa_be_leaf_rw_r14_nth(al_nth(2, al_car(As)), J, O, nil)];
                    false -> al_car(As)
                end, Acc),
                case al_truthy(Ok) of
                    true -> al_wrap((Hit + 1));
                    false -> Hit
                end
            );
            false -> case (al_pairp(al_car(As)) andalso
                (al_car(al_car(As)) =:= 'sw-arm') andalso
                al_pairp(al_cdr(al_cdr(al_car(As)))) andalso
                al_pairp(al_nth(2, al_car(As))) andalso
                (al_car(al_nth(2, al_car(As))) =:= 'blk-ref')) of
                true -> Br = al_nth(2, al_car(As)),
                Ok_1 = ((K =:= Slot) andalso (al_nth(1, Br) =:= Bn) andalso (J < xa_list_len(al_nth(2, Br)))),
                xa_be_leaf_rw_r14_args(
                    al_cdr(As),
                    al_wrap((K + 1)),
                    Bn,
                    Slot,
                    J,
                    O,
                    al_cons(case al_truthy(Ok_1) of
                        true -> ['sw-arm', al_nth(1, al_car(As)), ['blk-ref', Bn, xa_be_leaf_rw_r14_nth(al_nth(2, Br), J, O, nil)]];
                        false -> al_car(As)
                    end, Acc),
                    case al_truthy(Ok_1) of
                        true -> al_wrap((Hit + 1));
                        false -> Hit
                    end
                );
                false -> xa_be_leaf_rw_r14_args(al_cdr(As), K, Bn, Slot, J, O, al_cons(al_car(As), Acc), Hit)
            end
        end
    end.

xa_be_leaf_rw_r14_nth(Xs, J, O, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (J =:= 0) of
            true -> xa_rev_prepend(Acc, al_cons(O, al_cdr(Xs)));
            false -> xa_be_leaf_rw_r14_nth(al_cdr(Xs), al_wrap((J - 1)), O, al_cons(al_car(Xs), Acc))
        end
    end.

%% Append instructions is to the end of block bn (before its terminator).
xa_be_leaf_rw_append_insts(Ref, Bn, Is) ->
    B = xa_be_leaf_rw_blk(Ref, Bn),
    xa_be_leaf_rw_put_blk(
        Ref,
        xa_be_leaf_rb_mk(
            Bn,
            xa_be_leaf_rb_params(B),
            xa_append_fast(xa_be_leaf_rb_insts(B), Is),
            xa_be_leaf_rb_term(B),
            xa_be_leaf_rb_attrs(B)
        )
    ).

%% Raw entering value of a non-member `val` argument y, computed at the end of predecessor pbn: the immediate n when y
%% is the fixnum constant `(h.const (i n))`, `(l.sar w (i 3))` when y is `(l.fix.word w)` (whose bits are w with the
%% low 3 bits cleared), else `(l.sar (l.val.bits y) (i 3))`. A `(attr tag0 t)` fix.word emits a plain move (its bits are
%% w itself), so it is unwrapped only when the analysis an (of the ref before R14) proves `Z(w)`; otherwise the third
%% form keeps y live, and the final obligations re-check it (`xa-be-leaf-ub-vals-fx-p`). Returns `(ref . operand)`.
xa_be_leaf_rw_r14_raw(Ref, An, Pbn, Y) ->
    Fi = xa_be_leaf_rw_dop(Ref, Y, "l.fix.word"),
    W0 = xa_be_leaf_rw_r14_fixw(Ref, Y),
    W = case (al_truthy(W0) andalso
        ((not al_truthy(xa_be_x64_attr_flag_p(xa_air_inst_attrs(Fi), "tag0"))) orelse
            al_truthy(xa_be_leaf_rw_r14_z_p(Ref, An, Y, W0)))) of
        true -> W0;
        false -> nil
    end,
    Fr = xa_be_leaf_rw_freshes(Ref, [(Y ++ "_r14w"), (Y ++ "_r14r")], nil),
    Wn = al_nth(0, al_car(Fr)),
    Tn = al_nth(1, al_car(Fr)),
    case al_truthy(xa_be_leaf_rw_r14_const(Ref, Y)) of
        true -> [Ref | ['imm-i', xa_be_leaf_rw_r14_const(Ref, Y)]];
        false -> case al_truthy(W) of
            true -> [xa_be_leaf_rw_append_insts(
    al_cdr(Fr),
    Pbn,
    [xa_be_leaf_rw_mk(Tn, "i64", "l.sar", [[var, W], ['imm-i', 3]])]
) | [var, Tn]];
            false -> [xa_be_leaf_rw_append_insts(
    al_cdr(Fr),
    Pbn,
    [
        xa_be_leaf_rw_mk(Wn, "i64", "l.val.bits", [[var, Y]]),
        xa_be_leaf_rw_mk(Tn, "i64", "l.sar", [[var, Wn], ['imm-i', 3]])
    ]
) | [var, Tn]]
        end
    end.

%% The `i64` variable w when y is defined by `(l.fix.word w)` with exactly one operand, else nil (the one matcher of
%% `xa-be-leaf-rw-r14-raw` and `xa-be-leaf-rw-r14-need-rs`).
xa_be_leaf_rw_r14_fixw(Ref, Y) ->
    Fi = case al_truthy(Y) of
        true -> xa_be_leaf_rw_dop(Ref, Y, "l.fix.word");
        false -> nil
    end,
    W = case (al_truthy(Fi) andalso (xa_list_len(xa_air_inst_args(Fi)) =:= 1)) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Fi, 0));
        false -> nil
    end,
    case (al_truthy(W) andalso (xa_be_leaf_rw_ty(Ref, W) =:= "i64")) of
        true -> W;
        false -> nil
    end.

%% True when `Z(w)` (low 3 bits zero) holds: structurally for `(l.and x (i m))` with m a multiple of 8 or `(l.shl x (i k))`
%% with `3 <= k <= 63`, else when the analysis an proves it at the block defining y (false when an is nil or 'fail).
xa_be_leaf_rw_r14_z_p(Ref, An, Y, W) ->
    D = xa_be_leaf_rw_def(Ref, Y),
    case xa_be_leaf_rw_r14_zs_p(Ref, W) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(An) of
                true ->
                    case (not (An =:= fail)) of
                        true ->
                            case (is_list(D) andalso D =/= []) of
                                true ->
                                    case (not (xa_be_leaf_rw_av(An, al_car(D), [var, W]) =:= bot)) of
                                        true ->
                                            xa_be_leaf_iv_z(xa_be_leaf_rw_av(An, al_car(D), [var, W]));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Structural `Z(w)`: w is an `i64` `(l.and x (i m))` (either operand order) with m's word a multiple of 8, or
%% `(l.shl x (i k))` with `3 <= k <= 63`.
xa_be_leaf_rw_r14_zs_p(Ref, W) ->
    Ai = xa_be_leaf_rw_dop(Ref, W, "l.and"),
    Si = xa_be_leaf_rw_shift_src(Ref, W, "l.shl", 63),
    case case al_truthy(Si) of true -> (al_cdr(Si) >= 3); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(Ai) of
                true ->
                    case (xa_list_len(xa_air_inst_args(Ai)) =:= 2) of
                        true ->
                            case (xa_be_leaf_rw_dty(Ai) =:= "i64") of
                                true ->
                                    case xa_be_leaf_rw_r14_m8_p(xa_be_leaf_rw_arg(Ai, 0)) of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            xa_be_leaf_rw_r14_m8_p(xa_be_leaf_rw_arg(Ai, 1))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

xa_be_leaf_rw_r14_m8_p(O) ->
    V = xa_be_leaf_rw_imm_s(O),
    case al_truthy(V) of true -> (al_mod(V, 8) == 0); false -> nil end.

%% True when some non-member argument entering a member is a `tag0` fix.word whose `Z` is not structural (the
%% analysis is then needed by `xa-be-leaf-rw-r14-raw`).
xa_be_leaf_rw_r14_need_an_p(Ref, Mem, Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_rw_r14_need_rs(
            Ref,
            Mem,
            xa_be_leaf_rw_refs_to(Ref, al_car(maps:get(al_car(Ms), Mem, nil))),
            al_cdr(maps:get(al_car(Ms), Mem, nil))
        )) of
            true -> true;
            false -> xa_be_leaf_rw_r14_need_an_p(Ref, Mem, al_cdr(Ms))
        end
    end.

xa_be_leaf_rw_r14_need_rs(Ref, Mem, Rs, J) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> nil;
        false ->
            Y = xa_be_leaf_rw_vname(al_nth(J, al_nth(2, al_car(Rs)))),
            W = case (al_truthy(Y) andalso (not maps:is_key(Y, Mem))) of
                true -> xa_be_leaf_rw_r14_fixw(Ref, Y);
                false -> nil
            end,
            case case al_truthy(W) of
                true ->
                    case al_truthy(xa_be_x64_attr_flag_p(xa_air_inst_attrs(xa_be_leaf_rw_dop(Ref, Y, "l.fix.word")), "tag0")) of
                        true ->
                            (not al_truthy(xa_be_leaf_rw_r14_zs_p(Ref, W)));
                        false -> nil
                    end;
                false -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_be_leaf_rw_r14_need_rs(Ref, Mem, al_cdr(Rs), J)
            end
    end.

%% The fixnum n of y when y is `(h.const (i n))` with n in the signed 61-bit range (its word is `n << 3`), else nil.
xa_be_leaf_rw_r14_const(Ref, Y) ->
    I = xa_be_leaf_rw_dop(Ref, Y, "h.const"),
    A = case al_truthy(I) of
        true -> xa_be_leaf_rw_arg(I, 0);
        false -> nil
    end,
    case ((is_list(A) andalso A =/= []) andalso
        (al_car(A) =:= 'imm-i') andalso
        al_truthy(xa_be_leaf_iv_fix_p(al_nth(1, A)))) of
        true -> al_nth(1, A);
        false -> nil
    end.

%% Rewrite every non-member argument of every reference into member parameter (bn . j) to its raw entering value,
%% deleting an argument definition (such as its `l.fix.word`) that is pure and left unread.
xa_be_leaf_rw_r14_edges(Ref, An, Mem, Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Ref;
        false ->
            Bj = maps:get(al_car(Ms), Mem, nil),
            R1 = xa_be_leaf_rw_r14_refs(Ref, An, Mem, al_car(Bj), xa_be_leaf_rw_refs_to(Ref, al_car(Bj)), al_cdr(Bj)),
            case (R1 =:= fail) of
                true -> fail;
                false -> xa_be_leaf_rw_r14_edges(R1, An, Mem, al_cdr(Ms))
            end
    end.

%% Rewrite the references rs `(pbn slot args)` into member parameter (bn . j); 'fail when one cannot be matched.
xa_be_leaf_rw_r14_refs(Ref, An, Mem, Bn, Rs, J) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Ref;
        false ->
            R = al_car(Rs),
            Y = xa_be_leaf_rw_vname(al_nth(J, al_nth(2, R))),
            case maps:is_key(Y, Mem) of
                true -> xa_be_leaf_rw_r14_refs(Ref, An, Mem, Bn, al_cdr(Rs), J);
                false ->
                    Rr = xa_be_leaf_rw_r14_raw(Ref, An, al_nth(0, R), Y),
                    R1 = xa_be_leaf_rw_r14_set_arg(al_car(Rr), al_nth(0, R), Bn, al_nth(1, R), J, al_cdr(Rr)),
                    Yi = case (R1 =:= fail) of
                        true -> nil;
                        false -> xa_be_leaf_rw_dinst(R1, Y)
                    end,
                    case (R1 =:= fail) of
                        true -> fail;
                        false ->
                            xa_be_leaf_rw_r14_refs(
                                case (al_truthy(Yi) andalso
                                    (xa_be_leaf_rw_nuses(R1, Y) =:= 0) andalso
                                    al_truthy(xa_be_leaf_rw_pure_p(Yi))) of
                                    true -> xa_be_leaf_rw_del_def(R1, Y, r14);
                                    false -> R1
                                end,
                                An,
                                Mem,
                                Bn,
                                al_cdr(Rs),
                                J
                            )
                    end
            end
    end.

%% (R14) Raw loop-carried fixnum carriers: a closed network of non-entry `val` block parameters (seeded at q) whose
%% only reads are `(l.val.bits m)` words and edges into the network becomes `i64` parameters holding `w >> 3` (w the
%% fixnum word). Every word becomes `(l.shl m (i 3))`; every entering non-member argument becomes `(l.sar w (i 3))` of
%% its fix.word operand or of its `l.val.bits`. Exact: a fixnum word has its low 3 bits zero (every `val` left in the
%% clone is re-checked `Z` by the final obligations), so `shl (sar w 3) 3` is the word itself.
xa_be_leaf_rw_r14(Ref, Q) ->
    St = xa_be_leaf_rw_r14_close(Ref, [Q], [#{}, nil, nil], 64),
    case ((St =:= fail) orelse
        al_null(al_nth(1, St)) orelse
        (not al_truthy(xa_be_leaf_rw_r14_closed_p(Ref, al_nth(1, St), al_nth(1, St)))) orelse
        (not al_truthy(xa_be_leaf_rw_r14_loop_p(Ref, al_nth(0, St), al_nth(1, St)))) orelse
        (not al_truthy(xa_be_leaf_rw_r14_masked_p(Ref, al_nth(0, St), al_nth(1, St))))) of
        true -> fail;
        false ->
            Ra = case al_truthy(xa_be_leaf_rw_r14_need_an_p(Ref, al_nth(0, St), al_nth(1, St))) of
                true -> xa_be_leaf_rw_an(Ref);
                false -> nil
            end,
            Ref1 = case al_truthy(Ra) of
                true -> al_car(Ra);
                false -> Ref
            end,
            An = case al_truthy(Ra) of
                true -> al_cdr(Ra);
                false -> nil
            end,
            R1 = xa_be_leaf_rw_r14_edges(Ref1, An, al_nth(0, St), al_nth(1, St)),
            R2 = case (R1 =:= fail) of
                true -> fail;
                false -> xa_be_leaf_rw_ptr_words(R1, al_nth(2, St))
            end,
            R3 = case (R2 =:= fail) of
                true -> fail;
                false -> xa_be_leaf_rw_retype_all(R2, al_nth(1, St), "i64")
            end,
            case ((R3 =:= fail) orelse (not al_truthy(xa_be_leaf_rw_closure_empty_p(R3, al_nth(1, St))))) of
                true -> fail;
                false -> xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(R3, [r14, Q]))
            end
    end.

%% True when some member of ms is a parameter of a block on a CFG cycle (a loop-carried value; straight-line joins keep
%% their tagged carriers, where the raw form only adds rescaling).
xa_be_leaf_rw_r14_loop_p(Ref, Mem, Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_ub_cyclic_p(Ref, al_car(maps:get(al_car(Ms), Mem, nil)))) of
            true -> true;
            false -> xa_be_leaf_rw_r14_loop_p(Ref, Mem, al_cdr(Ms))
        end
    end.

%% Profitability filter of R14: every non-member value entering a member from a predecessor on a CFG cycle is
%% `(l.fix.word (l.and x (i m)))` with `m >= 0` (a masked value) or `(l.fix.word (l.shl x (i 3)))` (a re-tagged raw value),
%% whose raw forms need no wrap normalization (an unmasked loop-carried sum keeps a `shl 3` / `sar 3` pair per iteration
%% in raw form, so it stays tagged).
xa_be_leaf_rw_r14_masked_p(Ref, Mem, Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_rw_r14_masked_rs(
            Ref,
            Mem,
            xa_be_leaf_rw_refs_to(Ref, al_car(maps:get(al_car(Ms), Mem, nil))),
            al_cdr(maps:get(al_car(Ms), Mem, nil))
        )) of
            true -> xa_be_leaf_rw_r14_masked_p(Ref, Mem, al_cdr(Ms));
            false -> nil
        end
    end.

xa_be_leaf_rw_r14_masked_rs(Ref, Mem, Rs, J) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> true;
        false ->
            Y = xa_be_leaf_rw_vname(al_nth(J, al_nth(2, al_car(Rs)))),
            Fi = case al_truthy(Y) of
                true -> xa_be_leaf_rw_dop(Ref, Y, "l.fix.word");
                false -> nil
            end,
            Wn = case al_truthy(Fi) of
                true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Fi, 0));
                false -> nil
            end,
            Ai = case al_truthy(Wn) of
                true -> xa_be_leaf_rw_dop(Ref, Wn, "l.and");
                false -> nil
            end,
            Ok = case maps:is_key(Y, Mem) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (not al_truthy(xa_be_leaf_ub_cyclic_p(Ref, al_nth(0, al_car(Rs))))) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case case al_truthy(Ai) of
                                true ->
                                    case xa_be_leaf_rw_r12_mask(xa_be_leaf_rw_arg(Ai, 1), 0) of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            xa_be_leaf_rw_r12_mask(xa_be_leaf_rw_arg(Ai, 0), 0)
                                    end;
                                false -> nil
                            end of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case al_truthy(Wn) of
                                        true ->
                                            case al_truthy(xa_be_leaf_rw_shl_src(Ref, Wn)) of
                                                true ->
                                                    (al_cdr(xa_be_leaf_rw_shl_src(Ref, Wn)) =:= 3);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end
                    end
            end,
            case al_truthy(Ok) of
                true ->
                    xa_be_leaf_rw_r14_masked_rs(Ref, Mem, al_cdr(Rs), J);
                false -> nil
            end
    end.

%% True when every edge read of each member of ms passes it only into members of pset.
xa_be_leaf_rw_r14_closed_p(Ref, Ms, Pset) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_rw_r14_edges_in_p(Ref, al_car(Ms), xa_be_leaf_rw_sites(Ref, al_car(Ms)), Pset)) of
            true -> xa_be_leaf_rw_r14_closed_p(Ref, al_cdr(Ms), Pset);
            false -> nil
        end
    end.

xa_be_leaf_rw_r14_edges_in_p(Ref, N, Ss, Pset) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case (al_nth(1, al_car(Ss)) =:= inst) of
            true -> xa_be_leaf_rw_r14_edges_in_p(Ref, N, al_cdr(Ss), Pset);
            false -> case al_truthy(xa_be_leaf_rw_edge_site_p(Ref, al_car(Ss), N, Pset)) of
                true -> xa_be_leaf_rw_r14_edges_in_p(Ref, N, al_cdr(Ss), Pset);
                false -> nil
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

