% [Alien pure view (erlang) | 254 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_pwf_rt_kind/1, xa_air_pwf_subtag/1, xa_air_pwf_op/1, xa_air_pwf_dst/1, xa_air_pwf_var/1, xa_air_pwf_ro_op_p/1, xa_air_pwf_safe_op_p/1, xa_air_pwf_safe_inst_p/1, xa_air_pwf_use_stk/2, xa_air_pwf_use_insts/4, xa_air_pwf_uses/4, xa_air_pwf_defs/6, xa_air_pwf_def_of/3, xa_air_pwf_irr_stk/3, xa_air_pwf_edges/3, xa_air_pwf_add_preds/3, xa_air_pwf_sw_edges/2, xa_air_pwf_sw_ops/4, xa_air_pwf_sw_in_p/1, xa_air_pwf_one_sw_p/2, xa_air_pwf_sw_irr/4, xa_air_pwf_cfg/6, xa_air_pwf_irr_insts/5, xa_air_pwf_sole_pred/2, xa_air_pwf_br_cond/2, xa_air_pwf_sb_check_p/3, xa_air_pwf_guard_p/6, xa_air_pwf_fail_kind/4, xa_air_pwf_skip_op_p/1, xa_air_pwf_skip_insts_ok_p/5, xa_air_pwf_local_uses/3, xa_air_pwf_skip_ok_p/4, xa_air_pwf_site_h/9, xa_air_pwf_site/6, xa_air_pwf_sites/8, xa_air_pwf_any_probe_p/3, xa_air_pwf_safe_inst_ro_p/2, xa_air_pwf_ro_fns/2, xa_air_pwf_xfer/5, xa_air_pwf_kill/2, xa_air_pwf_edge_st/3, xa_air_pwf_edge_sts/4, xa_air_pwf_all_same_p/3, xa_air_pwf_meet_keys/4, xa_air_pwf_arg_proof/3, xa_air_pwf_param_mode/6, xa_air_pwf_flag_args/5, xa_air_pwf_ekey/2, xa_air_pwf_fresh/2, xa_air_pwf_hdr_mode/2, xa_air_pwf_join_params/8, xa_air_pwf_new_flag/6, xa_air_pwf_join_vals/7, xa_air_pwf_cand_keys/3, xa_air_pwf_join/7, xa_air_pwf_outer_keys/4, xa_air_pwf_def_blks/4, xa_air_pwf_def_insts/4, xa_air_pwf_pred_blks/3, xa_air_pwf_dom_info/4, xa_air_pwf_retreat_p/3, xa_air_pwf_unreach_p/2, xa_air_pwf_barrier_p/5, xa_air_pwf_carry_ok_p/5, xa_air_pwf_latches/4, xa_air_pwf_succ_map/3, xa_air_pwf_succ_add/3, xa_air_pwf_avoid_p/6, xa_air_pwf_disp_in_p/2, xa_air_pwf_versioned_p/3, xa_air_pwf_every_hdrs/7, xa_air_pwf_walk/12, xa_air_pwf_decide/3, xa_air_pwf_wsite/2, xa_air_pwf_dec_flags/2, xa_air_pwf_arg_flags/2, xa_air_pwf_need/3, xa_air_pwf_bflags/3, xa_air_pwf_rec_args/3, xa_air_pwf_ref_args/5, xa_air_pwf_rw_block/5, xa_air_pwf_carry_attrs/2, xa_air_pwf_flag_params/2, xa_air_pwf_rw_blocks/7, xa_air_pwf_take/5, xa_air_pwf_sb_tail/3, xa_air_pwf_mark_cold/1, xa_air_pwf_cold_ids/3, xa_air_pwf_rw_site/5, xa_air_pwf_rw_sites/7, xa_air_pwf_assemble/6, xa_air_pwf_walks/8, xa_air_pwf_sanitize/3, xa_air_pwf_sanitize_args/3, xa_air_pwf_run/4, xa_air_pwf_any_elim_p/1, xa_air_opt_pwf_fn_ro/2, xa_air_opt_pwf_fn/1, xa_air_pwf_entry_loop_p/4, xa_air_pwf_names_blk_p/2, xa_air_pwf_carry_map/5, xa_air_pwf_carry_names/2, xa_air_pwf_carry_idx/4, xa_air_pwf_drop_idx/4, xa_air_pwf_uncarry_targs/3, xa_air_pwf_uncarry_test/3, xa_air_pwf_uncarry_blocks/6, xa_air_pwf_zero_subst/2, xa_air_pwf_uncarry_fn/1, xa_air_sbf_site_p/1, xa_air_sbf_any_p/4, xa_air_sbf_alias_ops/1, xa_air_sbf_names_p/2, xa_air_sbf_pkey/2, xa_air_sbf_add/3, xa_air_sbf_blkref_p/1, xa_air_sbf_use_stk/6, xa_air_sbf_vars/2, xa_air_sbf_arg_uses/6, xa_air_sbf_term_uses/5, xa_air_sbf_param_defs/4, xa_air_sbf_scan_insts/5, xa_air_sbf_scan/5, xa_air_sbf_def_links/2, xa_air_sbf_use_links/4, xa_air_sbf_class/6, xa_air_sbf_borrow_args_ok_p/4, xa_air_sbf_borrow_call_p/2, xa_air_sbf_escape_p/2, xa_air_sbf_any_escape_p/2, xa_air_sbf_use_in_p/3, xa_air_sbf_unseen/3, xa_air_sbf_reach_p/5, xa_air_sbf_live_after_p/6, xa_air_sbf_members_ok_p/6, xa_air_sbf_succ/6, xa_air_sbf_handlers/4, xa_air_sbf_demote/7, xa_air_sbf_rw_insts/6, xa_air_sbf_rw_blocks/5, xa_air_sbf_fn/1, xa_air_pwf_memo_occ_args/6, xa_air_pwf_memo_occ_ops/5, xa_air_pwf_memo_occ_insts/6, xa_air_pwf_memo_occ/5, xa_air_pwf_memo_group/2, xa_air_pwf_memo_ppos/3, xa_air_pwf_memo_bits_of_p/2, xa_air_pwf_memo_classify/6, xa_air_pwf_memo_raw_pos/5, xa_air_pwf_memo_pairs_ok_p/8, xa_air_pwf_memo_pairs_ops_p/6, xa_air_pwf_memo_test_pos/8, xa_air_pwf_memo_eq7_p/5, xa_air_pwf_memo_arms/9, xa_air_pwf_memo_join_p/8, xa_air_pwf_memo_same_args/6, xa_air_pwf_memo_only_p/5, xa_air_pwf_memo_blks/2, xa_air_pwf_memo_live_p/6, xa_air_pwf_memo_sole_pred_p/2, xa_air_pwf_memo_cand/9, xa_air_pwf_memo_plan/8, xa_air_pwf_memo_set_nth/5, xa_air_pwf_memo_rw_args/4, xa_air_pwf_memo_rw_op/3, xa_air_pwf_memo_rw_ops/4, xa_air_pwf_memo_apply/7, xa_air_pwf_memo_run/6, xa_air_pwf_gc_raw_ty_p/1, xa_air_pwf_gc_low_imm_p/1, xa_air_pwf_gc_taints_p/5, xa_air_pwf_gc_taint_dsts/2, xa_air_pwf_gc_taint_insts/6, xa_air_pwf_gc_taint_params/3, xa_air_pwf_gc_taint_edges/4, xa_air_pwf_gc_np_insts/4, xa_air_pwf_gc_np_blks/4, xa_air_pwf_gc_taint_blks/7, xa_air_pwf_gc_taint/6, xa_air_pwf_gc_exposed_ops/4, xa_air_pwf_gc_def_dsts/2, xa_air_pwf_gc_ubdb/7, xa_air_pwf_gc_out/3, xa_air_pwf_gc_top/5, xa_air_pwf_gc_live_round/6, xa_air_pwf_gc_live_fix/5, xa_air_pwf_gc_ubdm/4, xa_air_pwf_gc_unsafe_set/6, xa_air_pwf_gc_unsafe/4, xa_air_opt_l_dp_srng_binop/3, xa_air_opt_l_dp_bind_params/4, xa_air_opt_l_dp_back_preds/3, xa_air_opt_l_dp_loop_srng/5, xa_air_l_tag_mod_locals/4, xa_air_opt_kd_mark_esc_ops/2, xa_air_opt_kd_caller_consts/4, xa_air_opt_kd_eval_cargs/3, xa_air_opt_kd_join_tuples/3, xa_air_opt_kd_add_one/3, xa_air_opt_kd_add_seed/3, xa_air_opt_kd_scan_data_stk/2, xa_air_opt_kd_mod_local_ok_p/1, xa_air_opt_kd_collect_seeds/2, xa_air_opt_kd_apply_one/2, xa_air_opt_kd_mod_pass/2, xa_air_ipa_lsub_site/6, xa_air_ipa_lsub_seed_ps/7, xa_air_ipa_lsub_mod/3]).

%% Container kind of an inline FBIP slow-path routine (the cold callee of a fused update site), else nil.
xa_air_pwf_rt_kind(Rtn) ->
    case (not is_list(Rtn)) of
        true -> nil;
        false -> case (Rtn =:= "rt_fbip_i64_vec_set") of
            true -> i64;
            false -> case (Rtn =:= "rt_fbip_f64_vec_set") of
                true -> f64;
                false -> case (Rtn =:= "rt_fbip_i32_vec_set") of
                    true -> i32;
                    false -> case (Rtn =:= "rt_fbip_f32_vec_set") of
                        true -> f32;
                        false -> case ((Rtn =:= "rt_fbip_u8_vec_set") orelse
                            (Rtn =:= "rt_fbip_u8_vec_set_u16") orelse
                            (Rtn =:= "rt_fbip_u8_vec_set_u32") orelse
                            (Rtn =:= "rt_fbip_u8_vec_set_u56")) of
                            true -> u8;
                            false -> case al_truthy(string_eq_at(Rtn, 0, "rt_fbip_strbuf_push_")) of
                                true -> strbuf;
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Header subtag (`header & 248`) of a container kind.
xa_air_pwf_subtag(K) ->
    case (K =:= f64) of
        true -> 56;
        false -> case (K =:= f32) of
            true -> 88;
            false -> case (K =:= i64) of
                true -> 136;
                false -> case (K =:= i32) of
                    true -> 184;
                    false -> case (K =:= u8) of
                        true -> 248;
                        false -> case (K =:= strbuf) of
                            true -> 208;
                            false -> -1
                        end
                    end
                end
            end
        end
    end.

%% Opcode string of an instruction (ops may be strings or symbols).
xa_air_pwf_op(Ins) ->
    O = xa_air_inst_op(Ins),
    case is_list(O) of
        true -> O;
        false -> al_str(O)
    end.

%% Single destination name of an instruction, else nil.
xa_air_pwf_dst(Ins) ->
    Ds = xa_air_inst_dsts(Ins),
    case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
        true -> xa_air_v_dst_name(al_car(Ds));
        false -> nil
    end.

%% SSA name of a `var` operand, else nil.
xa_air_pwf_var(Op) ->
    case (xa_air_v_op_tag(Op) =:= var) of
        true -> xa_air_v_op_arg1(Op);
        false -> nil
    end.

%% Strictly read-only pure/load op allowlist for `ro-fns` (zero stores, atomics, calls, allocs, or TC writes).
xa_air_pwf_ro_op_p(Op) ->
    case (Op =:= "h.const") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Op =:= "h.refine") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Op =:= "l.add") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Op =:= "l.sub") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Op =:= "l.mul") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (Op =:= "l.and") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (Op =:= "l.or") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (Op =:= "l.xor") of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (Op =:= "l.shl") of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (Op =:= "l.shr") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (Op =:= "l.sar") of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case (Op =:= "l.neg") of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case (Op =:= "l.not") of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case (Op =:= "l.add.ovf") of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case (Op =:= "l.sub.ovf") of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            case (Op =:= "l.mul.ovf") of
                                                                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                _ ->
                                                                                                                                    case (Op =:= "l.add.c") of
                                                                                                                                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                                                                                        _ ->
                                                                                                                                            case (Op =:= "l.sub.c") of
                                                                                                                                                AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                                                                                                                                _ ->
                                                                                                                                                    case (Op =:= "l.mulh") of
                                                                                                                                                        AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                                                                                                                                        _ ->
                                                                                                                                                            case (Op =:= "l.umulh") of
                                                                                                                                                                AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                                                                                                                                                _ ->
                                                                                                                                                                    case (Op =:= "l.sdiv") of
                                                                                                                                                                        AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                                                                                                                                                        _ ->
                                                                                                                                                                            case (Op =:= "l.srem") of
                                                                                                                                                                                AlOr_22 when AlOr_22 =/= nil, AlOr_22 =/= false -> AlOr_22;
                                                                                                                                                                                _ ->
                                                                                                                                                                                    case (Op =:= "l.udiv") of
                                                                                                                                                                                        AlOr_23 when AlOr_23 =/= nil, AlOr_23 =/= false -> AlOr_23;
                                                                                                                                                                                        _ ->
                                                                                                                                                                                            case (Op =:= "l.urem") of
                                                                                                                                                                                                AlOr_24 when AlOr_24 =/= nil, AlOr_24 =/= false -> AlOr_24;
                                                                                                                                                                                                _ ->
                                                                                                                                                                                                    case (Op =:= "l.eq") of
                                                                                                                                                                                                        AlOr_25 when AlOr_25 =/= nil, AlOr_25 =/= false -> AlOr_25;
                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                            case (Op =:= "l.ne") of
                                                                                                                                                                                                                AlOr_26 when AlOr_26 =/= nil, AlOr_26 =/= false -> AlOr_26;
                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                    case (Op =:= "l.lt") of
                                                                                                                                                                                                                        AlOr_27 when AlOr_27 =/= nil, AlOr_27 =/= false -> AlOr_27;
                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                            case (Op =:= "l.le") of
                                                                                                                                                                                                                                AlOr_28 when AlOr_28 =/= nil, AlOr_28 =/= false -> AlOr_28;
                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                    case (Op =:= "l.gt") of
                                                                                                                                                                                                                                        AlOr_29 when AlOr_29 =/= nil, AlOr_29 =/= false -> AlOr_29;
                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                            case (Op =:= "l.ge") of
                                                                                                                                                                                                                                                AlOr_30 when AlOr_30 =/= nil, AlOr_30 =/= false -> AlOr_30;
                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                    case (Op =:= "l.ult") of
                                                                                                                                                                                                                                                        AlOr_31 when AlOr_31 =/= nil, AlOr_31 =/= false -> AlOr_31;
                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                            case (Op =:= "l.ule") of
                                                                                                                                                                                                                                                                AlOr_32 when AlOr_32 =/= nil, AlOr_32 =/= false -> AlOr_32;
                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                    case (Op =:= "l.ugt") of
                                                                                                                                                                                                                                                                        AlOr_33 when AlOr_33 =/= nil, AlOr_33 =/= false -> AlOr_33;
                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                            case (Op =:= "l.uge") of
                                                                                                                                                                                                                                                                                AlOr_34 when AlOr_34 =/= nil, AlOr_34 =/= false -> AlOr_34;
                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                    case (Op =:= "l.select") of
                                                                                                                                                                                                                                                                                        AlOr_35 when AlOr_35 =/= nil, AlOr_35 =/= false -> AlOr_35;
                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                            case (Op =:= "l.copy") of
                                                                                                                                                                                                                                                                                                AlOr_36 when AlOr_36 =/= nil, AlOr_36 =/= false -> AlOr_36;
                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                    case (Op =:= "l.load") of
                                                                                                                                                                                                                                                                                                        AlOr_37 when AlOr_37 =/= nil, AlOr_37 =/= false -> AlOr_37;
                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                            case (Op =:= "l.loadx") of
                                                                                                                                                                                                                                                                                                                AlOr_38 when AlOr_38 =/= nil, AlOr_38 =/= false -> AlOr_38;
                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                    case (Op =:= "l.load.imm") of
                                                                                                                                                                                                                                                                                                                        AlOr_39 when AlOr_39 =/= nil, AlOr_39 =/= false -> AlOr_39;
                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                            case (Op =:= "l.tc.load") of
                                                                                                                                                                                                                                                                                                                                AlOr_40 when AlOr_40 =/= nil, AlOr_40 =/= false -> AlOr_40;
                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                    case (Op =:= "l.cpu.has") of
                                                                                                                                                                                                                                                                                                                                        AlOr_41 when AlOr_41 =/= nil, AlOr_41 =/= false -> AlOr_41;
                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                            case (Op =:= "l.fix.word") of
                                                                                                                                                                                                                                                                                                                                                AlOr_42 when AlOr_42 =/= nil, AlOr_42 =/= false -> AlOr_42;
                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                    case (Op =:= "l.val.bits") of
                                                                                                                                                                                                                                                                                                                                                        AlOr_43 when AlOr_43 =/= nil, AlOr_43 =/= false -> AlOr_43;
                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                            case (Op =:= "l.tag") of
                                                                                                                                                                                                                                                                                                                                                                AlOr_44 when AlOr_44 =/= nil, AlOr_44 =/= false -> AlOr_44;
                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                    case (Op =:= "l.untag") of
                                                                                                                                                                                                                                                                                                                                                                        AlOr_45 when AlOr_45 =/= nil, AlOr_45 =/= false -> AlOr_45;
                                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                                            case (Op =:= "l.i64.to.ptr") of
                                                                                                                                                                                                                                                                                                                                                                                AlOr_46 when AlOr_46 =/= nil, AlOr_46 =/= false -> AlOr_46;
                                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                                    case (Op =:= "l.ptr.to.i64") of
                                                                                                                                                                                                                                                                                                                                                                                        AlOr_47 when AlOr_47 =/= nil, AlOr_47 =/= false -> AlOr_47;
                                                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                                                            case (Op =:= "l.ptr.add") of
                                                                                                                                                                                                                                                                                                                                                                                                AlOr_48 when AlOr_48 =/= nil, AlOr_48 =/= false -> AlOr_48;
                                                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                                                    case (Op =:= "l.trunc") of
                                                                                                                                                                                                                                                                                                                                                                                                        AlOr_49 when AlOr_49 =/= nil, AlOr_49 =/= false -> AlOr_49;
                                                                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                                                                            case (Op =:= "l.zext") of
                                                                                                                                                                                                                                                                                                                                                                                                                AlOr_50 when AlOr_50 =/= nil, AlOr_50 =/= false -> AlOr_50;
                                                                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                    case (Op =:= "l.sext") of
                                                                                                                                                                                                                                                                                                                                                                                                                        AlOr_51 when AlOr_51 =/= nil, AlOr_51 =/= false -> AlOr_51;
                                                                                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                            case (Op =:= "l.fadd") of
                                                                                                                                                                                                                                                                                                                                                                                                                                AlOr_52 when AlOr_52 =/= nil, AlOr_52 =/= false -> AlOr_52;
                                                                                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                    case (Op =:= "l.fsub") of
                                                                                                                                                                                                                                                                                                                                                                                                                                        AlOr_53 when AlOr_53 =/= nil, AlOr_53 =/= false -> AlOr_53;
                                                                                                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                            case (Op =:= "l.fmul") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                AlOr_54 when AlOr_54 =/= nil, AlOr_54 =/= false -> AlOr_54;
                                                                                                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                    case (Op =:= "l.fdiv") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                        AlOr_55 when AlOr_55 =/= nil, AlOr_55 =/= false -> AlOr_55;
                                                                                                                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                            case (Op =:= "l.fsqrt") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                AlOr_56 when AlOr_56 =/= nil, AlOr_56 =/= false -> AlOr_56;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case (Op =:= "l.ffloor") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                        AlOr_57 when AlOr_57 =/= nil, AlOr_57 =/= false -> AlOr_57;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                            case (Op =:= "l.fceil") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                AlOr_58 when AlOr_58 =/= nil, AlOr_58 =/= false -> AlOr_58;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case (Op =:= "l.ftrunc") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        AlOr_59 when AlOr_59 =/= nil, AlOr_59 =/= false -> AlOr_59;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            case (Op =:= "l.fma") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                AlOr_60 when AlOr_60 =/= nil, AlOr_60 =/= false -> AlOr_60;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case (Op =:= "l.fmsub") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        AlOr_61 when AlOr_61 =/= nil, AlOr_61 =/= false -> AlOr_61;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            case (Op =:= "l.fmin") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                AlOr_62 when AlOr_62 =/= nil, AlOr_62 =/= false -> AlOr_62;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case (Op =:= "l.fmax") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        AlOr_63 when AlOr_63 =/= nil, AlOr_63 =/= false -> AlOr_63;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            case (Op =:= "l.fcmp") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                AlOr_64 when AlOr_64 =/= nil, AlOr_64 =/= false -> AlOr_64;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case (Op =:= "l.cvt.i64.f64") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        AlOr_65 when AlOr_65 =/= nil, AlOr_65 =/= false -> AlOr_65;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            case (Op =:= "l.cvt.f64.i64") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                AlOr_66 when AlOr_66 =/= nil, AlOr_66 =/= false -> AlOr_66;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case (Op =:= "l.cvt.f32.f64") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        AlOr_67 when AlOr_67 =/= nil, AlOr_67 =/= false -> AlOr_67;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            case (Op =:= "l.cvt.f64.f32") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                AlOr_68 when AlOr_68 =/= nil, AlOr_68 =/= false -> AlOr_68;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case (Op =:= "l.bitcast") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        AlOr_69 when AlOr_69 =/= nil, AlOr_69 =/= false -> AlOr_69;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            case (Op =:= "l.bits.f64") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                AlOr_70 when AlOr_70 =/= nil, AlOr_70 =/= false -> AlOr_70;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case (Op =:= "l.f64.bits") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        AlOr_71 when AlOr_71 =/= nil, AlOr_71 =/= false -> AlOr_71;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            case (Op =:= "l.clz") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                AlOr_72 when AlOr_72 =/= nil, AlOr_72 =/= false -> AlOr_72;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case (Op =:= "l.ctz") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        AlOr_73 when AlOr_73 =/= nil, AlOr_73 =/= false -> AlOr_73;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            case (Op =:= "l.popcnt") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                AlOr_74 when AlOr_74 =/= nil, AlOr_74 =/= false -> AlOr_74;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case (Op =:= "l.bswap") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        AlOr_75 when AlOr_75 =/= nil, AlOr_75 =/= false -> AlOr_75;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            case (Op =:= "l.rotr32") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                AlOr_76 when AlOr_76 =/= nil, AlOr_76 =/= false -> AlOr_76;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case (Op =:= "l.nop") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        AlOr_77 when AlOr_77 =/= nil, AlOr_77 =/= false -> AlOr_77;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            case (al_len(Op) >= 2) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case al_truthy(string_eq_at(Op, 0, "v.")) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ((Op =:= "v.load") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.add") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.sub") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.mul") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.div") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.sqrt") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.min") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.max") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.or") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.and") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.xor") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.fma") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.sdot") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.f16.widen") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.f16.narrow") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.broadcast") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.pack") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.packh") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.cmpeq") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.cmpgt") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.movemask") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.reduce") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.widen") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.extract") orelse
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (Op =:= "v.zeroupper"));
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        false -> nil
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    end;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                false -> nil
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

%% Instructions that leave every proof intact: pure value computation, loads (including thread-context reads),
%% plain stores and the inline ownership probes. Nothing here calls, allocates, reaches a GC safepoint, changes the
%% thread context or an arena, or returns abnormally except by a noreturn trap.
xa_air_pwf_safe_op_p(Op) ->
    case xa_air_pwf_ro_op_p(Op) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Op =:= "l.store") orelse (Op =:= "l.storex") orelse (Op =:= "v.store"))
    end.

%% True when instruction `ins` keeps every proof: an allowlisted op, or one of the inline TC-window probes.
xa_air_pwf_safe_inst_p(Ins) ->
    Op = xa_air_pwf_op(Ins),
    case (Op =:= "call.rt") of
        true ->
            Rtn = xa_air_v_callee_name(xa_air_inst_args(Ins)),
            Na = xa_list_len(xa_air_inst_args(Ins)),
            (((Na =:= 1) andalso (Rtn =:= "rt_w1d_hash_seed")) orelse
                ((Na =:= 2) andalso
                    ((Rtn =:= "rt_w1d_vec_writable") orelse
                        (Rtn =:= "rt_w1d_in_nursery") orelse
                        (Rtn =:= "rt_b_i64_vec_len") orelse
                        (Rtn =:= "rt_b_i32_vec_len") orelse
                        (Rtn =:= "rt_b_f64_vec_len") orelse
                        (Rtn =:= "rt_b_f32_vec_len") orelse
                        (Rtn =:= "rt_b_u8_vec_len"))) orelse
                ((Na =:= 3) andalso ((Rtn =:= "rt_b_i32_vec_ref") orelse (Rtn =:= "rt_b_u8_vec_ref"))));
        false -> xa_air_pwf_safe_op_p(Op)
    end.

%% Count every `var` use in an operand worklist `stk` into map `m` (nested block-reference arguments, switch arms
%% and any other list form included, so a count is never low).
xa_air_pwf_use_stk(Stk, M) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> M;
        false ->
            O = al_car(Stk),
            case (not (is_list(O) andalso O =/= [])) of
                true -> xa_air_pwf_use_stk(al_cdr(Stk), M);
                false -> case ((al_car(O) =:= var) andalso al_pairp(al_cdr(O))) of
                    true -> xa_air_pwf_use_stk(al_cdr(Stk), xa_obj_wasm_pp_inc(M, al_nth(1, O)));
                    false -> xa_air_pwf_use_stk(xa_append_fast(O, al_cdr(Stk)), M)
                end
            end
    end.

%% Use counts of the instructions `i..n-1` of one block into map `m`.
xa_air_pwf_use_insts(Insts, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            xa_air_pwf_use_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_air_pwf_use_stk(xa_air_inst_args(xa_air_v_inst_at(Insts, I)), M)
            )
    end.

%% Use counts (instruction and terminator operands) of the blocks `b..nb-1` into map `m`.
xa_air_pwf_uses(Blocks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            M1 = xa_air_pwf_use_insts(Insts, 0, xa_air_v_ninsts(Insts), M),
            Term = xa_air_blk_term(Blk),
            xa_air_pwf_uses(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                case (Term =:= nil orelse Term =:= []) of
                    true -> M1;
                    false -> xa_air_pwf_use_stk(xa_air_term_args(Term), M1)
                end
            )
    end.

%% Map every instruction destination of the blocks `b..nb-1` to `(block-index . instruction)`.
xa_air_pwf_defs(Blocks, B, Nb, Insts, I, M) ->
    case (I < xa_air_v_ninsts(Insts)) of
        true -> Ins = xa_air_v_inst_at(Insts, I),
        D = xa_air_pwf_dst(Ins),
        xa_air_pwf_defs(
            Blocks,
            B,
            Nb,
            Insts,
            al_wrap((I + 1)),
            case (D =:= nil orelse D =:= []) of
                true -> M;
                false -> al_put(M, D, al_cons(al_wrap((B - 1)), Ins))
            end
        );
        false -> case (B >= Nb) of
            true -> M;
            false -> xa_air_pwf_defs(Blocks, al_wrap((B + 1)), Nb, xa_air_blk_insts(al_at(Blocks, B)), 0, M)
        end
    end.

%% Defining instruction of the SSA name in operand `op` when its opcode is `want`, else nil.
xa_air_pwf_def_of(Op, Want, Defs) ->
    N = xa_air_pwf_var(Op),
    D = case (N =:= nil orelse N =:= []) of
        true -> nil;
        false -> maps:get(N, Defs, nil)
    end,
    case ((is_list(D) andalso D =/= []) andalso (xa_air_pwf_op(al_cdr(D)) =:= Want)) of
        true -> al_cdr(D);
        false -> nil
    end.

%% Record every `blk-ref` target named anywhere in operand worklist `stk` as irregular (reached by a transfer this
%% pass does not model, so it never carries a proof).
xa_air_pwf_irr_stk(Stk, Blkidx, M) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> M;
        false ->
            O = al_car(Stk),
            case (not (is_list(O) andalso O =/= [])) of
                true -> xa_air_pwf_irr_stk(al_cdr(Stk), Blkidx, M);
                false -> case (al_car(O) =:= 'blk-ref') of
                    true -> T0 = maps:get(xa_air_v_op_arg1(O), Blkidx, nil),
                    xa_air_pwf_irr_stk(
                        al_cons(al_nth(2, O), al_cdr(Stk)),
                        Blkidx,
                        case (T0 =:= nil orelse T0 =:= []) of
                            true -> M;
                            false -> al_put(M, T0, true)
                        end
                    );
                    false -> xa_air_pwf_irr_stk(xa_append_fast(O, al_cdr(Stk)), Blkidx, M)
                end
            end
    end.

%% Regular `jump`/`br` edges of block `b` as `(target-index arm args)` (arm 0 = jump, 1/2 = br true/false), or nil.
xa_air_pwf_edges(Term, B, Blkidx) ->
    Top = case (Term =:= nil orelse Term =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Term))
    end,
    Targs = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    case ((Top =:= "jump") andalso
        (is_list(Targs) andalso Targs =/= []) andalso
        al_null(al_cdr(Targs)) andalso
        (xa_air_v_op_tag(al_car(Targs)) =:= 'blk-ref')) of
        true -> [[maps:get(xa_air_v_op_arg1(al_car(Targs)), Blkidx, nil), 0, xa_air_v_op_arg2(al_car(Targs))]];
        false -> case ((Top =:= "br") andalso
            (xa_list_len(Targs) =:= 3) andalso
            (xa_air_v_op_tag(al_nth(1, Targs)) =:= 'blk-ref') andalso
            (xa_air_v_op_tag(al_nth(2, Targs)) =:= 'blk-ref')) of
            true -> [
                [maps:get(xa_air_v_op_arg1(al_nth(1, Targs)), Blkidx, nil), 1, xa_air_v_op_arg2(al_nth(1, Targs))],
                [maps:get(xa_air_v_op_arg1(al_nth(2, Targs)), Blkidx, nil), 2, xa_air_v_op_arg2(al_nth(2, Targs))]
            ];
            false -> nil
        end
    end.

%% Add the regular in-edges of block `b` (`edges`) to predecessor map `pm` (target -> list of `(pred arm args)`).
xa_air_pwf_add_preds(Edges, B, Pm) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> Pm;
        false ->
            E = al_car(Edges),
            Tg = al_nth(0, E),
            Old = maps:get(Tg, Pm, nil),
            xa_air_pwf_add_preds(
                al_cdr(Edges),
                B,
                case (Tg =:= nil orelse Tg =:= []) of
                    true -> Pm;
                    false ->
                        al_put(Pm, Tg, al_cons([B, al_nth(1, E), al_nth(2, E)], case (Old =:= nil orelse Old =:= []) of
                    true -> nil;
                    false -> Old
                end))
                end
            )
    end.

%% Edges of a `switch` terminator `term` as `(target-index arm args)`, one per `sw-arm` and one for the default in
%% operand order (arms 3, 4, ..., so a switch edge is never a site's in-place arm 1), or nil when an operand after the
%% scrutinee is not a `sw-arm` or `blk-ref` of a known block.
xa_air_pwf_sw_edges(Term, Blkidx) ->
    case ((not (Term =:= nil orelse Term =:= [])) andalso
        (al_str(xa_air_term_op(Term)) =:= "switch") andalso
        al_pairp(xa_air_term_args(Term))) of
        true -> xa_air_pwf_sw_ops(al_cdr(xa_air_term_args(Term)), 3, Blkidx, nil);
        false -> nil
    end.

%% Switch edges of the target operands `ops`, numbered from arm `k` (see xa-air-pwf-sw-edges).
xa_air_pwf_sw_ops(Ops, K, Blkidx, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            O = al_car(Ops),
            R = case (not (is_list(O) andalso O =/= [])) of
                true -> nil;
                false -> case (xa_air_v_op_tag(O) =:= 'blk-ref') of
                    true -> O;
                    false -> case ((xa_air_v_op_tag(O) =:= 'sw-arm') andalso
                        al_pairp(al_cdr(O)) andalso
                        al_pairp(al_cdr(al_cdr(O))) andalso
                        al_pairp(al_nth(2, O)) andalso
                        (xa_air_v_op_tag(al_nth(2, O)) =:= 'blk-ref')) of
                        true -> al_nth(2, O);
                        false -> nil
                    end
                end
            end,
            Tg = case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> maps:get(xa_air_v_op_arg1(R), Blkidx, nil)
            end,
            case (Tg =:= nil orelse Tg =:= []) of
                true -> nil;
                false -> xa_air_pwf_sw_ops(al_cdr(Ops), al_wrap((K + 1)), Blkidx, al_cons([Tg, K, xa_air_v_op_arg2(R)], Acc))
            end
    end.

%% True when some in-edge of `es` is a switch edge (arm 3 or more).
xa_air_pwf_sw_in_p(Es) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> nil;
        false -> case (al_nth(1, al_car(Es)) >= 3) of
            true -> true;
            false -> xa_air_pwf_sw_in_p(al_cdr(Es))
        end
    end.

%% True when every in-edge of `es` is a switch edge from block `s`.
xa_air_pwf_one_sw_p(Es, S) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> true;
        false -> case ((al_nth(0, al_car(Es)) =:= S) andalso (al_nth(1, al_car(Es)) >= 3)) of
            true -> xa_air_pwf_one_sw_p(al_cdr(Es), S);
            false -> nil
        end
    end.

%% Irregular set `irr` with each block of `ks` (predecessor map `pm`) that a switch edge enters added, unless all its
%% in-edges are switch edges of one block and it has no parameters. Such a target sees only that block's exit state on
%% every in-edge, so its join never makes a flag and the rewrite never has to touch a `switch` terminator.
xa_air_pwf_sw_irr(Ks, Pm, Blocks, Irr) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Irr;
        false ->
            Es = maps:get(al_car(Ks), Pm, nil),
            xa_air_pwf_sw_irr(
                al_cdr(Ks),
                Pm,
                Blocks,
                case (al_truthy(xa_air_pwf_sw_in_p(Es)) andalso
                    (not (al_null(xa_air_blk_params(al_at(Blocks, al_car(Ks)))) andalso
                        al_truthy(xa_air_pwf_one_sw_p(Es, al_nth(0, al_car(Es))))))) of
                    true -> al_put(Irr, al_car(Ks), true);
                    false -> Irr
                end
            )
    end.

%% Predecessor map and irregular-target set of the blocks `b..nb-1`: `(preds . irregular)`. Instruction operands that
%% name blocks (case dispatch, catch entry) and terminators other than `jump`, `br` and `switch` make their targets
%% irregular, and so does a switch edge into a block with parameters or another predecessor (xa-air-pwf-sw-irr).
xa_air_pwf_cfg(Blocks, B, Nb, Blkidx, Pm, Irr) ->
    case (B >= Nb) of
        true -> al_cons(Pm, xa_air_pwf_sw_irr(maps:keys(Pm), Pm, Blocks, Irr));
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            Edges = xa_air_pwf_edges(Term, B, Blkidx),
            Sw = case ((Term =:= nil orelse Term =:= []) orelse (is_list(Edges) andalso Edges =/= [])) of
                true -> nil;
                false -> xa_air_pwf_sw_edges(Term, Blkidx)
            end,
            Irr1 = xa_air_pwf_irr_insts(Insts, 0, xa_air_v_ninsts(Insts), Blkidx, Irr),
            Irr2 = case ((Term =:= nil orelse Term =:= []) orelse
                (is_list(Edges) andalso Edges =/= []) orelse
                (is_list(Sw) andalso Sw =/= [])) of
                true -> Irr1;
                false -> xa_air_pwf_irr_stk(xa_air_term_args(Term), Blkidx, Irr1)
            end,
            xa_air_pwf_cfg(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                xa_air_pwf_add_preds(
                    case (is_list(Edges) andalso Edges =/= []) of
                        true -> Edges;
                        false -> Sw
                    end,
                    B,
                    Pm
                ),
                Irr2
            )
    end.

%% Irregular targets named by the instruction operands `i..n-1` of one block.
xa_air_pwf_irr_insts(Insts, I, N, Blkidx, Irr) ->
    case (I >= N) of
        true -> Irr;
        false ->
            xa_air_pwf_irr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Blkidx,
                xa_air_pwf_irr_stk(xa_air_inst_args(xa_air_v_inst_at(Insts, I)), Blkidx, Irr)
            )
    end.

%% The only `(pred arm args)` in-edge of block `b`, else nil.
xa_air_pwf_sole_pred(Preds, B) ->
    Ps = maps:get(B, Preds, nil),
    case ((is_list(Ps) andalso Ps =/= []) andalso al_null(al_cdr(Ps))) of
        true -> al_car(Ps);
        false -> nil
    end.

%% Condition SSA name of block `blk`'s `br` when its true arm and its false arm (to block `fname`) carry no
%% arguments, else nil.
xa_air_pwf_br_cond(Blk, Fname) ->
    Term = xa_air_blk_term(Blk),
    Targs = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    case ((not (Term =:= nil orelse Term =:= [])) andalso
        (al_str(xa_air_term_op(Term)) =:= "br") andalso
        (xa_list_len(Targs) =:= 3) andalso
        (xa_air_v_op_tag(al_nth(1, Targs)) =:= 'blk-ref') andalso
        (xa_air_v_op_tag(al_nth(2, Targs)) =:= 'blk-ref') andalso
        al_null(xa_air_v_op_arg2(al_nth(1, Targs))) andalso
        al_null(xa_air_v_op_arg2(al_nth(2, Targs))) andalso
        (xa_air_v_op_arg1(al_nth(2, Targs)) =:= Fname)) of
        true -> xa_air_pwf_var(al_nth(0, Targs));
        false -> nil
    end.

%% True when block `blk` ends in the update's `sandbox != 2` check: `br (l.ne (l.tc.load sandbox) 2) _ FAIL`.
xa_air_pwf_sb_check_p(Blk, Fname, Defs) ->
    C = xa_air_pwf_br_cond(Blk, Fname),
    Ne = case (C =:= nil orelse C =:= []) of
        true -> nil;
        false -> xa_air_pwf_def_of([var, C], "l.ne", Defs)
    end,
    Nargs = case (Ne =:= nil orelse Ne =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ne)
    end,
    Ld = case ((xa_list_len(Nargs) =:= 2) andalso
        al_truthy(xa_air_opt_licm_sink_imm_is_p(al_nth(1, Nargs), 2))) of
        true -> xa_air_pwf_def_of(al_nth(0, Nargs), "l.tc.load", Defs);
        false -> nil
    end,
    Largs = case (Ld =:= nil orelse Ld =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ld)
    end,
    ((xa_list_len(Largs) =:= 2) andalso
        (xa_air_v_op_tag(al_nth(0, Largs)) =:= 'imm-type') andalso
        (al_str(xa_air_v_op_arg1(al_nth(0, Largs))) =:= "i64") andalso
        (xa_air_v_op_tag(al_nth(1, Largs)) =:= 'imm-sym') andalso
        (al_str(xa_air_v_op_arg1(al_nth(1, Largs))) =:= "sandbox")).

%% True when block `blk` is one of the two subtag guards on `v` of `xa-air-h2l-emit-subtag-guard`, branching to FAIL
%% otherwise: `which` 'tag is `((l.val.bits v) & 7) == 5`, 'sub is `((l.load i64 v -5) & 248) == want`.
xa_air_pwf_guard_p(Blk, Fname, V, Which, Want, Defs) ->
    C = xa_air_pwf_br_cond(Blk, Fname),
    EqIns = case (C =:= nil orelse C =:= []) of
        true -> nil;
        false -> xa_air_pwf_def_of([var, C], "l.eq", Defs)
    end,
    Eargs = case (EqIns =:= nil orelse EqIns =:= []) of
        true -> nil;
        false -> xa_air_inst_args(EqIns)
    end,
    AndIns = case ((xa_list_len(Eargs) =:= 2) andalso
        al_truthy(xa_air_opt_licm_sink_imm_is_p(al_nth(1, Eargs), Want))) of
        true -> xa_air_pwf_def_of(al_nth(0, Eargs), "l.and", Defs);
        false -> nil
    end,
    Aargs = case (AndIns =:= nil orelse AndIns =:= []) of
        true -> nil;
        false -> xa_air_inst_args(AndIns)
    end,
    Src = case ((xa_list_len(Aargs) =:= 2) andalso
        al_truthy(xa_air_opt_licm_sink_imm_is_p(
            al_nth(1, Aargs),
            case (Which =:= tag) of
                true -> 7;
                false -> 248
            end
        ))) of
        true ->
            xa_air_pwf_def_of(
                al_nth(0, Aargs),
                case (Which =:= tag) of
                    true -> "l.val.bits";
                    false -> "l.load"
                end,
                Defs
            );
        false -> nil
    end,
    Sargs = case (Src =:= nil orelse Src =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Src)
    end,
    case (Src =:= nil orelse Src =:= []) of
        true -> nil;
        false -> case (Which =:= tag) of
            true -> (xa_air_pwf_var(al_nth(0, Sargs)) =:= V);
            false -> case (xa_list_len(Sargs) =:= 3) of
                true ->
                    case (xa_air_pwf_var(al_nth(1, Sargs)) =:= V) of
                        true ->
                            xa_air_opt_licm_sink_imm_is_p(al_nth(2, Sargs), -5);
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% Container kind of the update whose cold block `blk` calls an inline FBIP routine on `v`, else nil.
xa_air_pwf_fail_kind(Insts, I, N, V) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Args = xa_air_inst_args(Ins),
            K = case (xa_air_pwf_op(Ins) =:= "call.rt") of
                true -> xa_air_pwf_rt_kind(xa_air_v_callee_name(Args));
                false -> nil
            end,
            case ((not (K =:= nil orelse K =:= [])) andalso
                al_pairp(al_cdr(Args)) andalso
                (xa_air_pwf_var(al_nth(1, Args)) =:= V)) of
                true -> K;
                false -> xa_air_pwf_fail_kind(Insts, al_wrap((I + 1)), N, V)
            end
    end.

%% Pure guard computations the rewrite may skip (it never skips a store, call or trapping op).
xa_air_pwf_skip_op_p(Ins) ->
    Op = xa_air_pwf_op(Ins),
    ((Op =:= "l.val.bits") orelse
        (Op =:= "l.and") orelse
        (Op =:= "l.eq") orelse
        (Op =:= "l.ne") orelse
        (Op =:= "l.load") orelse
        (Op =:= "l.sub") orelse
        (Op =:= "h.const") orelse
        ((Op =:= "call.rt") andalso
            (xa_air_v_callee_name(xa_air_inst_args(Ins)) =:= "rt_w1d_vec_writable"))).

%% True when every instruction `i..n-1` of a skipped block is a pure guard computation whose value is used only
%% inside the skipped blocks (`uses` counts the whole function, `lu` the skipped blocks).
xa_air_pwf_skip_insts_ok_p(Insts, I, N, Uses, Lu) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            D = xa_air_pwf_dst(Ins),
            case al_truthy(xa_air_pwf_skip_op_p(Ins)) of
                true ->
                    case (not (D =:= nil orelse D =:= [])) of
                        true ->
                            case (maps:get(D, Uses, nil) =:= maps:get(D, Lu, nil)) of
                                true ->
                                    xa_air_pwf_skip_insts_ok_p(Insts, al_wrap((I + 1)), N, Uses, Lu);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Use counts restricted to the blocks `bs` (instructions and terminators).
xa_air_pwf_local_uses(Blocks, Bs, M) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> M;
        false ->
            Blk = al_at(Blocks, al_car(Bs)),
            Insts = xa_air_blk_insts(Blk),
            M1 = xa_air_pwf_use_insts(Insts, 0, xa_air_v_ninsts(Insts), M),
            xa_air_pwf_local_uses(
                Blocks,
                al_cdr(Bs),
                xa_air_pwf_use_stk(xa_air_term_args(xa_air_blk_term(Blk)), M1)
            )
    end.

%% True when every block of `bs` passes `xa-air-pwf-skip-insts-ok-p`.
xa_air_pwf_skip_ok_p(Blocks, Bs, Uses, Lu) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> true;
        false -> case al_truthy(begin
            Insts = xa_air_blk_insts(al_at(Blocks, al_car(Bs))),
            xa_air_pwf_skip_insts_ok_p(Insts, 0, xa_air_v_ninsts(Insts), Uses, Lu)
        end) of
            true -> xa_air_pwf_skip_ok_p(Blocks, al_cdr(Bs), Uses, Lu);
            false -> nil
        end
    end.

%% Walk back from the probe block W through its subtag guards on `v` (when present) to the block H whose `br` checks
%% `sandbox != 2`: every hop is a sole in-edge on a guard's true arm and every false arm reaches FAIL. Returns the
%% site `(h w p f v kind guards)` when the skipped blocks are clean, else nil.
xa_air_pwf_site_h(Blocks, W, P, F, V, Kind, Preds, Defs, Uses) ->
    Fname = xa_air_blk_name(al_at(Blocks, F)),
    E1 = xa_air_pwf_sole_pred(Preds, W),
    X = case ((is_list(E1) andalso E1 =/= []) andalso (al_nth(1, E1) =:= 1)) of
        true -> al_nth(0, E1);
        false -> nil
    end,
    SubP = case (not (X =:= nil orelse X =:= [])) of
        true ->
            xa_air_pwf_guard_p(al_at(Blocks, X), Fname, V, sub, xa_air_pwf_subtag(Kind), Defs);
        false -> nil
    end,
    E2 = case al_truthy(SubP) of
        true -> xa_air_pwf_sole_pred(Preds, X);
        false -> nil
    end,
    G1 = case ((is_list(E2) andalso E2 =/= []) andalso
        (al_nth(1, E2) =:= 1) andalso
        al_truthy(xa_air_pwf_guard_p(al_at(Blocks, al_nth(0, E2)), Fname, V, tag, 5, Defs))) of
        true -> al_nth(0, E2);
        false -> nil
    end,
    E3 = case (G1 =:= nil orelse G1 =:= []) of
        true -> nil;
        false -> xa_air_pwf_sole_pred(Preds, G1)
    end,
    H = case (X =:= nil orelse X =:= []) of
        true -> nil;
        false -> case (not al_truthy(SubP)) of
            true -> case al_truthy(xa_air_pwf_sb_check_p(al_at(Blocks, X), Fname, Defs)) of
                true -> X;
                false -> nil
            end;
            false -> case ((is_list(E3) andalso E3 =/= []) andalso
                (al_nth(1, E3) =:= 1) andalso
                al_truthy(xa_air_pwf_sb_check_p(al_at(Blocks, al_nth(0, E3)), Fname, Defs))) of
                true -> al_nth(0, E3);
                false -> nil
            end
        end
    end,
    Guards = case al_truthy(SubP) of
        true -> [G1, X];
        false -> nil
    end,
    Skip = al_cons(W, Guards),
    case ((not (H =:= nil orelse H =:= [])) andalso
        (not (H =:= W)) andalso
        (not (H =:= P)) andalso
        al_truthy(xa_air_pwf_skip_ok_p(Blocks, Skip, Uses, xa_air_pwf_local_uses(Blocks, Skip, #{})))) of
        true -> [H, W, P, F, V, Kind, Guards];
        false -> nil
    end.

%% Update site whose ownership probe ends block `w`: its last two instructions are `own = rt_w1d_vec_writable(obj)`,
%% `c = own != 0` and its `br c P FAIL` reaches the in-place block P (W its sole predecessor) and the cold FAIL block
%% that calls the update's FBIP routine on the same container. Returns the site record, else nil.
xa_air_pwf_site(Blocks, W, Preds, Defs, Uses, Blkidx) ->
    Blk = al_at(Blocks, W),
    Insts = xa_air_blk_insts(Blk),
    Ni = xa_air_v_ninsts(Insts),
    Term = xa_air_blk_term(Blk),
    Targs = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    BrP = ((Ni >= 2) andalso
        (al_str(xa_air_term_op(Term)) =:= "br") andalso
        (xa_list_len(Targs) =:= 3) andalso
        (xa_air_v_op_tag(al_nth(1, Targs)) =:= 'blk-ref') andalso
        (xa_air_v_op_tag(al_nth(2, Targs)) =:= 'blk-ref')),
    OwnIns = case al_truthy(BrP) of
        true -> xa_air_v_inst_at(Insts, al_wrap((Ni - 2)));
        false -> nil
    end,
    TstIns = case al_truthy(BrP) of
        true -> xa_air_v_inst_at(Insts, al_wrap((Ni - 1)));
        false -> nil
    end,
    Oargs = case al_truthy(BrP) of
        true -> xa_air_inst_args(OwnIns);
        false -> nil
    end,
    Targs2 = case al_truthy(BrP) of
        true -> xa_air_inst_args(TstIns);
        false -> nil
    end,
    ProbeP = case al_truthy(BrP) of
        true ->
            case (xa_air_pwf_op(OwnIns) =:= "call.rt") of
                true ->
                    case (xa_list_len(Oargs) =:= 2) of
                        true ->
                            case (xa_air_v_callee_name(Oargs) =:= "rt_w1d_vec_writable") of
                                true ->
                                    case (xa_air_pwf_op(TstIns) =:= "l.ne") of
                                        true ->
                                            case (xa_list_len(Targs2) =:= 2) of
                                                true ->
                                                    case (xa_air_pwf_var(al_nth(0, Targs2)) =:= xa_air_pwf_dst(OwnIns)) of
                                                        true ->
                                                            case al_truthy(xa_air_opt_licm_sink_imm_is_p(al_nth(1, Targs2), 0)) of
                                                                true ->
                                                                    (xa_air_pwf_var(al_nth(0, Targs)) =:= xa_air_pwf_dst(TstIns));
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
    SubIns = case al_truthy(ProbeP) of
        true -> xa_air_pwf_def_of(al_nth(1, Oargs), "l.sub", Defs);
        false -> nil
    end,
    Sargs = case (SubIns =:= nil orelse SubIns =:= []) of
        true -> nil;
        false -> xa_air_inst_args(SubIns)
    end,
    VbIns = case ((xa_list_len(Sargs) =:= 2) andalso
        al_truthy(xa_air_opt_licm_sink_imm_is_p(al_nth(1, Sargs), 5))) of
        true -> xa_air_pwf_def_of(al_nth(0, Sargs), "l.val.bits", Defs);
        false -> nil
    end,
    V = case (VbIns =:= nil orelse VbIns =:= []) of
        true -> nil;
        false -> xa_air_pwf_var(al_car(xa_air_inst_args(VbIns)))
    end,
    P = case (V =:= nil orelse V =:= []) of
        true -> nil;
        false -> maps:get(xa_air_v_op_arg1(al_nth(1, Targs)), Blkidx, nil)
    end,
    F = case (V =:= nil orelse V =:= []) of
        true -> nil;
        false -> maps:get(xa_air_v_op_arg1(al_nth(2, Targs)), Blkidx, nil)
    end,
    Fins = case (F =:= nil orelse F =:= []) of
        true -> nil;
        false -> xa_air_blk_insts(al_at(Blocks, F))
    end,
    Kind = case (F =:= nil orelse F =:= []) of
        true -> nil;
        false -> xa_air_pwf_fail_kind(Fins, 0, xa_air_v_ninsts(Fins), V)
    end,
    Pe = case (Kind =:= nil orelse Kind =:= []) of
        true -> nil;
        false -> xa_air_pwf_sole_pred(Preds, P)
    end,
    case ((is_list(Pe) andalso Pe =/= []) andalso
        (al_nth(0, Pe) =:= W) andalso
        (not (P =:= F)) andalso
        al_null(xa_air_v_op_arg2(al_nth(1, Targs))) andalso
        al_null(xa_air_v_op_arg2(al_nth(2, Targs))) andalso
        al_null(xa_air_blk_params(al_at(Blocks, P)))) of
        true -> xa_air_pwf_site_h(Blocks, W, P, F, V, Kind, Preds, Defs, Uses);
        false -> nil
    end.

%% Update sites of the blocks `b..nb-1` (see `xa-air-pwf-site`).
xa_air_pwf_sites(Blocks, B, Nb, Preds, Defs, Uses, Blkidx, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            S = xa_air_pwf_site(Blocks, B, Preds, Defs, Uses, Blkidx),
            xa_air_pwf_sites(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Preds,
                Defs,
                Uses,
                Blkidx,
                case (S =:= nil orelse S =:= []) of
                    true -> Acc;
                    false -> al_cons(S, Acc)
                end
            )
    end.

%% True when some block of `b..nb-1` ends with an ownership probe and its test (the cheap pre-screen).
xa_air_pwf_any_probe_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            N = xa_air_v_ninsts(Insts),
            Ins = case (N >= 2) of
                true -> xa_air_v_inst_at(Insts, al_wrap((N - 2)));
                false -> nil
            end,
            case ((not (Ins =:= nil orelse Ins =:= [])) andalso
                (xa_air_pwf_op(Ins) =:= "call.rt") andalso
                (xa_air_v_callee_name(xa_air_inst_args(Ins)) =:= "rt_w1d_vec_writable")) of
                true -> true;
                false -> xa_air_pwf_any_probe_p(Blocks, al_wrap((B + 1)), Nb)
            end
    end.

%% True when instruction `ins` keeps every proof: an allowlisted op, an inline TC-window probe, or a direct
%% call to a strictly read-only zero-store zero-alloc leaf function in `ro-fns` (which cannot alter sandbox,
%% arena depth, GC state, or any object header/address).
xa_air_pwf_safe_inst_ro_p(Ins, RoFns) ->
    Op = xa_air_pwf_op(Ins),
    case ((Op =:= "call") andalso (not (RoFns =:= nil orelse RoFns =:= []))) of
        true -> Args = xa_air_inst_args(Ins),
        ((is_list(Args) andalso Args =/= []) andalso
            (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
            maps:is_key(al_str(xa_air_v_op_arg1(al_car(Args))), RoFns));
        false -> xa_air_pwf_safe_inst_p(Ins)
    end.

%% Collect module functions that are transitively strictly read-only zero-store zero-alloc (`ro-fns`).
xa_air_pwf_ro_fns(Fns, Acc) ->
    _ = Acc,
    xa_air_pwf_ro_fns_gfp(Fns).

%% Exit proofs of a block from its entry proofs: any instruction outside the allowlist drops them all (proofs are only
%% ever added on edges, so the walk can stop there), and an allowlisted one drops any proof of the name it defines.
xa_air_pwf_xfer(Insts, I, N, St, RoFns) ->
    case (I >= N) of
        true -> St;
        false -> case al_truthy(xa_air_pwf_safe_inst_ro_p(xa_air_v_inst_at(Insts, I), RoFns)) of
            true -> xa_air_pwf_xfer(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_air_pwf_kill(St, xa_air_pwf_dst(xa_air_v_inst_at(Insts, I))),
                RoFns
            );
            false -> #{}
        end
    end.

%% Proofs `st` without any proof of the SSA name `k` (a name being bound anew).
xa_air_pwf_kill(St, K) ->
    case ((not (K =:= nil orelse K =:= [])) andalso maps:is_key(K, St)) of
        true -> maps:remove(K, St);
        false -> St
    end.

%% Proofs on the in-edge `(pred arm args)`: the predecessor's exit proofs, plus the site container proven of its kind
%% on the in-place (true) arm of a site's probe block.
xa_air_pwf_edge_st(E, Exits, Wsite) ->
    P = al_nth(0, E),
    St = maps:get(P, Exits, nil),
    Site = maps:get(P, Wsite, nil),
    case (St =:= nil orelse St =:= []) of
        true -> #{};
        false -> case ((is_list(Site) andalso Site =/= []) andalso (al_nth(1, E) =:= 1)) of
            true -> al_put(St, al_nth(4, Site), al_cons(al_nth(5, Site), true));
            false -> St
        end
    end.

%% Edge states of the in-edges `es`, in order.
xa_air_pwf_edge_sts(Es, Exits, Wsite, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_pwf_edge_sts(
                al_cdr(Es),
                Exits,
                Wsite,
                al_cons(xa_air_pwf_edge_st(al_car(Es), Exits, Wsite), Acc)
            )
    end.

%% True when every edge state of `sts` maps key `k` to proof `pv`.
xa_air_pwf_all_same_p(Sts, K, Pv) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> true;
        false -> case (maps:get(K, al_car(Sts), nil) =:= Pv) of
            true -> xa_air_pwf_all_same_p(al_cdr(Sts), K, Pv);
            false -> nil
        end
    end.

%% Keys of `ks` whose proof in `st0` is identical in every other edge state `sts`, added to `acc`.
xa_air_pwf_meet_keys(Ks, St0, Sts, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xa_air_pwf_meet_keys(
                al_cdr(Ks),
                St0,
                Sts,
                case al_truthy(xa_air_pwf_all_same_p(Sts, K, maps:get(K, St0, nil))) of
                    true -> al_put(Acc, K, maps:get(K, St0, nil));
                    false -> Acc
                end
            )
    end.

%% Proof on in-edge `e` (edge state `st`) of the join value `j`: argument `j` of the edge for a parameter index (only
%% `var` arguments carry one), the value itself for an SSA name that flows into the join unchanged.
xa_air_pwf_arg_proof(E, J, St) ->
    case is_list(J) of
        true -> maps:get(J, St, nil);
        false ->
            A = al_nth(J, al_nth(2, E)),
            case (xa_air_v_op_tag(A) =:= var) of
                true -> maps:get(xa_air_v_op_arg1(A), St, nil);
                false -> nil
            end
    end.

%% Mode of a join value (`xa-air-pwf-arg-proof`) from its per-edge proofs: `(yes kind)` when proven of one kind on every edge,
%% `(flag kind)` when proven or flagged of one kind on some edges, else nil.
xa_air_pwf_param_mode(Es, Sts, J, Kind, AllYes, Any) ->
    case (Es =:= nil orelse Es =:= []) of
        true ->
            case (al_truthy(Any) andalso al_truthy(AllYes)) of
                true -> [yes, Kind];
                false -> case al_truthy(Any) of
                    true -> [flag, Kind];
                    false -> nil
                end
            end;
        false ->
            Pf = xa_air_pwf_arg_proof(al_car(Es), J, al_car(Sts)),
            case (Pf =:= nil orelse Pf =:= []) of
                true -> xa_air_pwf_param_mode(al_cdr(Es), al_cdr(Sts), J, Kind, nil, Any);
                false -> case (al_truthy(Any) andalso (not (al_car(Pf) =:= Kind))) of
                    true -> nil;
                    false -> xa_air_pwf_param_mode(
                        al_cdr(Es),
                        al_cdr(Sts),
                        J,
                        al_car(Pf),
                        case al_truthy(AllYes) of true -> (al_cdr(Pf) =:= true); false -> nil end,
                        true
                    )
                end
            end
    end.

%% Edge arguments `((edge-key . operand) ...)` of a new flag for join value `j` of kind `kind`: 1 when the edge proves
%% the container, the incoming flag when it flags it, else 0.
xa_air_pwf_flag_args(Es, Sts, J, Kind, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Acc;
        false ->
            E = al_car(Es),
            Pf = xa_air_pwf_arg_proof(E, J, al_car(Sts)),
            Op = case ((Pf =:= nil orelse Pf =:= []) orelse (not (al_car(Pf) =:= Kind))) of
                true -> ['imm-i', 0];
                false -> case (al_cdr(Pf) =:= true) of
                    true -> ['imm-i', 1];
                    false -> [var, al_cdr(Pf)]
                end
            end,
            xa_air_pwf_flag_args(
                al_cdr(Es),
                al_cdr(Sts),
                J,
                Kind,
                al_cons(al_cons(xa_air_pwf_ekey(al_nth(0, E), al_nth(1, E)), Op), Acc)
            )
    end.

%% Edge key of arm `arm` (0 jump, 1/2 br true/false) of block `p`.
xa_air_pwf_ekey(P, Arm) ->
    (al_str(P) ++ (":" ++ al_str(Arm))).

%% Fresh name `pfx<n>` unused by the function's value table and block index; `fl` is `(n flags valtbl blkidx memo)`.
%% Returns `(name . fl)`.
xa_air_pwf_fresh(Pfx, Fl) ->
    Nm = (Pfx ++ al_str(al_nth(0, Fl))),
    Fl1 = al_cons(al_wrap((al_nth(0, Fl) + 1)), al_cdr(Fl)),
    case ((not al_null(maps:get(Nm, al_nth(2, Fl), nil))) orelse
        (not al_null(maps:get(Nm, al_nth(3, Fl), nil)))) of
        true -> xa_air_pwf_fresh(Pfx, Fl1);
        false -> al_cons(Nm, Fl1)
    end.

%% Mode `mode` of a join value at a cycle header (`hdr`), where every proof becomes a flag: `(yes kind)` turns into
%% `(flag kind)`, so xa-air-pwf-uncarry-fn can always revoke it.
xa_air_pwf_hdr_mode(Mode, Hdr) ->
    case (al_truthy(Hdr) andalso (is_list(Mode) andalso Mode =/= []) andalso (al_car(Mode) =:= yes)) of
        true -> [flag, al_nth(1, Mode)];
        false -> Mode
    end.

%% Proofs of the parameters `params` (from index `j`) of join `b` added to `st`, creating flags as needed: `(st . fl)`.
%% A parameter without a proof on every edge loses any proof of its name (it is bound anew here).
xa_air_pwf_join_params(B, Params, J, Es, Sts, St, Fl, Hdr) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> al_cons(St, Fl);
        false ->
            Q = al_car(Params),
            Mode = case (al_str(xa_air_v_param_type(Q)) =:= "val") of
                true -> xa_air_pwf_hdr_mode(xa_air_pwf_param_mode(Es, Sts, J, nil, true, nil), Hdr);
                false -> nil
            end,
            case (Mode =:= nil orelse Mode =:= []) of
                true -> xa_air_pwf_join_params(
                    B,
                    al_cdr(Params),
                    al_wrap((J + 1)),
                    Es,
                    Sts,
                    xa_air_pwf_kill(St, xa_air_v_param_name(Q)),
                    Fl,
                    Hdr
                );
                false -> case (al_car(Mode) =:= yes) of
                    true -> xa_air_pwf_join_params(
                        B,
                        al_cdr(Params),
                        al_wrap((J + 1)),
                        Es,
                        Sts,
                        al_put(St, xa_air_v_param_name(Q), al_cons(al_nth(1, Mode), true)),
                        Fl,
                        Hdr
                    );
                    false -> Nf = xa_air_pwf_new_flag(B, J, Mode, Es, Sts, Fl),
                    xa_air_pwf_join_params(
                        B,
                        al_cdr(Params),
                        al_wrap((J + 1)),
                        Es,
                        Sts,
                        al_put(St, xa_air_v_param_name(Q), al_cons(al_nth(1, Mode), al_car(Nf))),
                        al_cdr(Nf),
                        Hdr
                    )
                end
            end
    end.

%% New flag for join value `j` (parameter index or SSA name) of block `b` in mode `mode`: `(name . fl)`. The name is
%% memoized by block and join value, so both walks name the flag of one join alike.
xa_air_pwf_new_flag(B, J, Mode, Es, Sts, Fl) ->
    Key = (al_str(B) ++ case is_list(J) of
    true -> (" v" ++ J);
    false -> (" p" ++ al_str(J))
end),
    Old = maps:get(Key, al_nth(4, Fl), nil),
    Nr = case (Old =:= nil orelse Old =:= []) of
        true -> xa_air_pwf_fresh("pwf_", Fl);
        false -> al_cons(Old, Fl)
    end,
    Fl1 = al_cdr(Nr),
    Rec = [al_car(Nr), B, al_nth(1, Mode), xa_air_pwf_flag_args(Es, Sts, J, al_nth(1, Mode), nil)],
    [al_car(Nr) | [
    al_nth(0, Fl1),
    al_cons(Rec, al_nth(1, Fl1)),
    al_nth(2, Fl1),
    al_nth(3, Fl1),
    al_put(al_nth(4, Fl1), Key, al_car(Nr))
]].

%% Proofs of the values `ks` that reach join `b` unchanged but with differing proofs on its edges (any proof at a
%% cycle header `hdr`), added to `st`: a value proven or flagged with one kind on some edges gets a fresh flag.
%% Returns `(st . fl)`.
xa_air_pwf_join_vals(B, Ks, Es, Sts, St, Fl, Hdr) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(St, Fl);
        false ->
            Mode = xa_air_pwf_hdr_mode(xa_air_pwf_param_mode(Es, Sts, al_car(Ks), nil, true, nil), Hdr),
            case ((is_list(Mode) andalso Mode =/= []) andalso (al_car(Mode) =:= flag)) of
                true ->
                    Nf = xa_air_pwf_new_flag(B, al_car(Ks), Mode, Es, Sts, Fl),
                    xa_air_pwf_join_vals(
                        B,
                        al_cdr(Ks),
                        Es,
                        Sts,
                        al_put(St, al_car(Ks), al_cons(al_nth(1, Mode), al_car(Nf))),
                        al_cdr(Nf),
                        Hdr
                    );
                false -> xa_air_pwf_join_vals(B, al_cdr(Ks), Es, Sts, St, Fl, Hdr)
            end
    end.

%% Keys of the edge states `sts` missing from `base` (the values whose proofs differ between the edges).
xa_air_pwf_cand_keys(Sts, Base, Acc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> Acc;
        false ->
            xa_air_pwf_cand_keys(
                al_cdr(Sts),
                Base,
                xa_air_opt_licm_optional_loop(maps:keys(al_car(Sts)), Base, Acc)
            )
    end.

%% Entry proofs of the non-barrier join `b` (in-edges `es`) and the flags it creates: `(st . fl)`. A value proven
%% identically on every edge keeps its proof; one proven or flagged on only some edges, and every container
%% parameter with a proof on some edge, gets a flag instead. At a cycle header (`hdr`, the second walk's dominance
%% data) every proof is a flag, since a back edge's state is the first walk's exit state of its source block, and only
%% a value defined in a block that strictly dominates `b` keeps one: a parameter of `b` is bound anew by each edge and
%% a value defined inside the cycle is defined anew on each trip, so their back-edge proofs describe stale values.
xa_air_pwf_join(B, Params, Es, Exits, Wsite, Fl, Hdr) ->
    Sts = xa_air_pwf_edge_sts(Es, Exits, Wsite, nil),
    St0 = al_car(Sts),
    Base = case al_truthy(Hdr) of
        true -> #{};
        false -> xa_air_pwf_meet_keys(maps:keys(St0), St0, al_cdr(Sts), #{})
    end,
    Ks = maps:keys(xa_air_pwf_cand_keys(Sts, Base, #{})),
    Vr = xa_air_pwf_join_vals(
        B,
        case al_truthy(Hdr) of
            true -> xa_air_pwf_outer_keys(Ks, B, Hdr, nil);
            false -> Ks
        end,
        Es,
        Sts,
        Base,
        Fl,
        Hdr
    ),
    xa_air_pwf_join_params(B, Params, 0, Es, Sts, al_car(Vr), al_cdr(Vr), Hdr).

%% The names of `ks` defined in a block that strictly dominates block `b` (`dom` = `(def-blocks . idom)`), consed onto
%% `acc`.
xa_air_pwf_outer_keys(Ks, B, Dom, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> case al_truthy(begin
            Db = maps:get(al_car(Ks), al_car(Dom), nil),
            case (not (Db =:= nil orelse Db =:= [])) of
                true ->
                    case (not (Db =:= B)) of true -> xa_air_v_dom_p(Db, B, al_cdr(Dom)); false -> nil end;
                false -> nil
            end
        end) of
            true -> xa_air_pwf_outer_keys(al_cdr(Ks), B, Dom, al_cons(al_car(Ks), Acc));
            false -> xa_air_pwf_outer_keys(al_cdr(Ks), B, Dom, Acc)
        end
    end.

%% Map from every SSA name of the blocks `b..nb-1` (block parameters and instruction destinations) to its block.
xa_air_pwf_def_blks(Blocks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blocks, B),
            xa_air_pwf_def_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_pwf_def_insts(
                    xa_air_blk_insts(Blk),
                    0,
                    B,
                    xa_air_opt_jt_params_put(xa_air_blk_params(Blk), B, M)
                )
            )
    end.

%% Map `m` with the destination of each instruction of `insts` (from index `i`) mapped to block `b`.
xa_air_pwf_def_insts(Insts, I, B, M) ->
    case (I >= xa_air_v_ninsts(Insts)) of
        true -> M;
        false ->
            D = xa_air_pwf_dst(xa_air_v_inst_at(Insts, I)),
            xa_air_pwf_def_insts(
                Insts,
                al_wrap((I + 1)),
                B,
                case (D =:= nil orelse D =:= []) of
                    true -> M;
                    false -> al_put(M, D, B)
                end
            )
    end.

%% Map from block index to the list of its predecessor blocks, from the in-edge map `preds` over the blocks `ks`.
xa_air_pwf_pred_blks(Ks, Preds, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            xa_air_pwf_pred_blks(
                al_cdr(Ks),
                Preds,
                al_put(M, al_car(Ks), xa_ffi_cstr_uc_lbls(maps:get(al_car(Ks), Preds, nil), nil))
            )
    end.

%% Dominance data of the second walk: `(def-blocks . idom)` over the reverse post-order `rr` (`(rpo . ranks)`).
xa_air_pwf_dom_info(Rr, Blocks, Nb, Preds) ->
    al_cons(xa_air_pwf_def_blks(Blocks, 0, Nb, #{}), xa_air_v_compute_idom_loop(
    al_car(Rr),
    xa_air_pwf_pred_blks(maps:keys(Preds), Preds, #{}),
    al_put(#{}, 0, 0),
    xa_air_opt_rn_map(al_car(Rr), al_cdr(Rr))
)).

%% True when some in-edge of `es` comes from a block that is unreachable or not strictly earlier in reverse
%% post-order than the block of rank `rb` (a retreating edge into a cycle header).
xa_air_pwf_retreat_p(Es, Rb, Rn) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Rp = xa_air_opt_rn_get(Rn, al_nth(0, al_car(Es))),
            ((Rp =:= nil orelse Rp =:= []) orelse (Rb =:= nil orelse Rb =:= []) orelse (Rp >= Rb))
        end) of
            true -> true;
            false -> xa_air_pwf_retreat_p(al_cdr(Es), Rb, Rn)
        end
    end.

%% True when some in-edge of `es` comes from a block with no reverse post-order rank (unreachable from the entry).
xa_air_pwf_unreach_p(Es, Rn) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> nil;
        false -> case al_null(xa_air_opt_rn_get(Rn, al_nth(0, al_car(Es)))) of
            true -> true;
            false -> xa_air_pwf_unreach_p(al_cdr(Es), Rn)
        end
    end.

%% Barrier blocks start with no proofs: the entry, exception handlers, targets of unmodelled transfers and blocks
%% with an unreachable predecessor (cycle headers only in the first walk, see xa-air-pwf-walk).
xa_air_pwf_barrier_p(B, Blk, Es, Irr, Rn) ->
    case (B =:= 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Es =:= nil orelse Es =:= []) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case maps:is_key(B, Irr) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xa_air_pwf_unreach_p(Es, Rn)
                            end
                    end
            end
    end.

%% Count of GPR-class header parameters in `ps` (excluding FP/SIMD parameters `f64`/`f32`/`(vec ...)`).
% local
% -spec xa_air_pwf_gp_cnt(any(), integer()) -> integer().
xa_air_pwf_gp_cnt(Ps, N) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> N;
        false ->
            Ty = xa_air_v_param_type(al_car(Ps)),
            xa_air_pwf_gp_cnt(
                al_cdr(Ps),
                case ((is_list(Ty) andalso Ty =/= []) orelse (al_str(Ty) =:= "f64") orelse (al_str(Ty) =:= "f32")) of
                    true -> N;
                    false -> al_wrap((N + 1))
                end
            )
    end.

%% True when parameter list `ps` carries at least one packed-vector container (`u8/i32/i64/f64/f32-vec`).
% local
xa_air_pwf_has_pvec_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            P = al_car(Ps),
            case al_pairp(al_cdr(al_cdr(P))) of
                true ->
                    xa_air_opt_licm_pvec_kind_p(al_nth(2, P));
                false -> nil
            end
        end) of
            true -> true;
            false -> xa_air_pwf_has_pvec_p(al_cdr(Ps))
        end
    end.

%% True when the second/third walks may carry proofs into cycle header `blk` (block `b`): up to 6 total params, or
%% outside writable-versioned pairs up to 9 GPR params (up to 12 GPR params for packed-vector loops), or a header of
%% `ev` (xa-air-pwf-every-hdrs: an update runs on every trip). Keeps 10+ GPR rare-flush strbuf encoders spill-free
%% while hoisting writability checks out of wide packed-vector fill/encode loops even with non-writing back-edges.
xa_air_pwf_carry_ok_p(Blk, B, Es, Blocks, Ev) ->
    Ps = xa_air_blk_params(Blk),
    Np = xa_list_len(Ps),
    case (Np =< 6) of
        true -> true;
        false -> case maps:is_key(B, Ev) of
            true -> true;
            false -> case al_truthy(xa_air_pwf_versioned_p(Blk, Es, Blocks)) of
                true -> nil;
                false -> Ngp = xa_air_pwf_gp_cnt(Ps, 0),
                case (Ngp =< 9) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case (Ngp =< 12) of true -> xa_air_pwf_has_pvec_p(Ps); false -> nil end
                end
            end
        end
    end.

%% Source blocks of the retreating in-edges of `es` into the block of rank `rb` (its latches), consed onto `acc`.
xa_air_pwf_latches(Es, Rb, Rn, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Acc;
        false ->
            Rp = xa_air_opt_rn_get(Rn, al_nth(0, al_car(Es))),
            xa_air_pwf_latches(
                al_cdr(Es),
                Rb,
                Rn,
                case ((Rp =:= nil orelse Rp =:= []) orelse (Rb =:= nil orelse Rb =:= []) orelse (Rp >= Rb)) of
                    true -> al_cons(al_nth(0, al_car(Es)), Acc);
                    false -> Acc
                end
            )
    end.

%% Successor map (block -> list) of the modelled edges of the predecessor map `preds` over its target blocks `ks`.
xa_air_pwf_succ_map(Ks, Preds, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            xa_air_pwf_succ_map(
                al_cdr(Ks),
                Preds,
                xa_air_pwf_succ_add(maps:get(al_car(Ks), Preds, nil), al_car(Ks), M)
            )
    end.

%% Map `m` with block `tg` added to the successor list of the source of each in-edge of `es`.
xa_air_pwf_succ_add(Es, Tg, M) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> M;
        false ->
            Old = maps:get(al_nth(0, al_car(Es)), M, nil),
            xa_air_pwf_succ_add(
                al_cdr(Es),
                Tg,
                al_put(M, al_nth(0, al_car(Es)), al_cons(Tg, case (Old =:= nil orelse Old =:= []) of
                    true -> nil;
                    false -> Old
                end))
            )
    end.

%% True when a walk over `succ` from the worklist `wl` reaches a latch of the set `ls` without passing a site check
%% block of the set `hs` or the header `b`: some trip of `b`'s cycle then runs no update. `seen` holds visited blocks.
xa_air_pwf_avoid_p(Wl, B, Hs, Ls, Succ, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> nil;
        false ->
            X = al_car(Wl),
            case (maps:is_key(X, Hs) orelse maps:is_key(X, Seen)) of
                true -> xa_air_pwf_avoid_p(al_cdr(Wl), B, Hs, Ls, Succ, Seen);
                false -> case maps:is_key(X, Ls) of
                    true -> true;
                    false -> case (X =:= B) of
                        true -> xa_air_pwf_avoid_p(al_cdr(Wl), B, Hs, Ls, Succ, Seen);
                        false -> xa_air_pwf_avoid_p(
                            xa_rev_prepend(maps:get(X, Succ, nil), al_cdr(Wl)),
                            B,
                            Hs,
                            Ls,
                            Succ,
                            al_put(Seen, X, true)
                        )
                    end
                end
            end
    end.

%% True when some in-edge of `es` comes from a writable-versioning dispatch block (`lv-wdisp`).
xa_air_pwf_disp_in_p(Es, Blocks) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, al_nth(0, al_car(Es)))), "lv-wdisp")) of
            true -> true;
            false -> xa_air_pwf_disp_in_p(al_cdr(Es), Blocks)
        end
    end.

%% True when cycle header `blk` (in-edges `es`) heads a loop of a writable-versioned pair (xa-air-opt-loop-bce-apply):
%% the forced fast clone (`lv-wfh`) or the original loop its `lv-wdisp` dispatch falls back to. The clone runs without
%% checks, and a flag carried by the rarely run original only adds register pressure to the function it shares.
xa_air_pwf_versioned_p(Blk, Es, Blocks) ->
    case xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "lv-wfh") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_pwf_disp_in_p(Es, Blocks)
    end.

%% Set of the cycle headers of `rpo` with more than six parameters, outside writable-versioned pairs, whose every trip
%% runs an update site's checks (no path from the header to a latch avoids the check blocks `hs`, xa-air-pwf-avoid-p),
%% added to `acc`.
xa_air_pwf_every_hdrs(Rpo, Blocks, Preds, Rn, Hs, Succ, Acc) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Acc;
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            Es = maps:get(B, Preds, nil),
            Rb = xa_air_opt_rn_get(Rn, B),
            xa_air_pwf_every_hdrs(
                al_cdr(Rpo),
                Blocks,
                Preds,
                Rn,
                Hs,
                Succ,
                case ((xa_list_len(xa_air_blk_params(Blk)) > 6) andalso
                    (is_list(Es) andalso Es =/= []) andalso
                    al_truthy(xa_air_pwf_retreat_p(Es, Rb, Rn)) andalso
                    (not al_truthy(xa_air_pwf_versioned_p(Blk, Es, Blocks))) andalso
                    (maps:is_key(B, Hs) orelse
                        (not al_truthy(xa_air_pwf_avoid_p(
                            maps:get(B, Succ, nil),
                            B,
                            Hs,
                            xa_obj_x64_str_set(xa_air_pwf_latches(Es, Rb, Rn, nil), #{}),
                            Succ,
                            #{}
                        ))))) of
                    true -> al_put(Acc, B, true);
                    false -> Acc
                end
            )
    end.

%% Forward proof walk over the blocks of `rpo` (reverse post-order): `(exits fl hdrs)`, `exits` mapping each walked
%% block to the proofs at the end of its instructions and `hdrs` the cycle headers that may carry proofs. The first
%% walk (`pass2` nil) starts every cycle header empty; the second (`pass2` its dominance data, see
%% xa-air-pwf-dom-info) joins those of `hdrs` (xa-air-pwf-carry-ok-p over the wide headers `ev`), with the first walk's
%% exits seeded into `exits` (every block's own entry is rewritten before a later block reads it, so only back edges see
%% a seeded state).
xa_air_pwf_walk(Rpo, Blocks, Preds, Irr, Rn, Wsite, Exits, Fl, Pass2, Hdrs, Ev, RoFns) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [Exits, Fl, Hdrs];
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            Es = maps:get(B, Preds, nil),
            Hard = xa_air_pwf_barrier_p(B, Blk, Es, Irr, Rn),
            Cyc = case (not al_truthy(Hard)) of
                true ->
                    xa_air_pwf_retreat_p(Es, xa_air_opt_rn_get(Rn, B), Rn);
                false -> nil
            end,
            Carry = case al_truthy(Cyc) of true -> xa_air_pwf_carry_ok_p(Blk, B, Es, Blocks, Ev); false -> nil end,
            Jr = case (al_truthy(Hard) orelse
                (al_truthy(Cyc) andalso (not (al_truthy(Pass2) andalso al_truthy(Carry))))) of
                true -> al_cons(#{}, Fl);
                false ->
                    xa_air_pwf_join(
                        B,
                        xa_air_blk_params(Blk),
                        Es,
                        Exits,
                        Wsite,
                        Fl,
                        case al_truthy(Cyc) of
                            true -> Pass2;
                            false -> nil
                        end
                    )
            end,
            Insts = xa_air_blk_insts(Blk),
            St = xa_air_pwf_xfer(Insts, 0, xa_air_v_ninsts(Insts), al_car(Jr), RoFns),
            xa_air_pwf_walk(
                al_cdr(Rpo),
                Blocks,
                Preds,
                Irr,
                Rn,
                Wsite,
                al_put(Exits, B, St),
                al_cdr(Jr),
                Pass2,
                case al_truthy(Carry) of
                    true -> al_put(Hdrs, B, true);
                    false -> Hdrs
                end,
                Ev,
                RoFns
            )
    end.

%% Rewrite decisions `(site . proof)` of the sites whose container is proven of the site's kind at the end of their
%% check block H: proof t (H's checks are redundant) or the flag that proves it.
xa_air_pwf_decide(Sites, Exits, Acc) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> Acc;
        false ->
            S = al_car(Sites),
            St = maps:get(al_nth(0, S), Exits, nil),
            Pf = case (St =:= nil orelse St =:= []) of
                true -> nil;
                false -> maps:get(al_nth(4, S), St, nil)
            end,
            xa_air_pwf_decide(
                al_cdr(Sites),
                Exits,
                case ((is_list(Pf) andalso Pf =/= []) andalso (al_car(Pf) =:= al_nth(5, S))) of
                    true -> al_cons(al_cons(S, al_cdr(Pf)), Acc);
                    false -> Acc
                end
            )
    end.

%% Map from probe block index to its site.
xa_air_pwf_wsite(Sites, M) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> M;
        false -> xa_air_pwf_wsite(al_cdr(Sites), al_put(M, al_nth(1, al_car(Sites)), al_car(Sites)))
    end.

%% Flag names the decisions test, consed onto `acc`.
xa_air_pwf_dec_flags(Decs, Acc) ->
    case (Decs =:= nil orelse Decs =:= []) of
        true -> Acc;
        false -> case is_list(al_cdr(al_car(Decs))) of
            true -> xa_air_pwf_dec_flags(al_cdr(Decs), al_cons(al_cdr(al_car(Decs)), Acc));
            false -> xa_air_pwf_dec_flags(al_cdr(Decs), Acc)
        end
    end.

%% Incoming flags forwarded by the edge arguments `args`, consed onto `acc`.
xa_air_pwf_arg_flags(Args, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false ->
            O = al_cdr(al_car(Args)),
            xa_air_pwf_arg_flags(
                al_cdr(Args),
                case (xa_air_v_op_tag(O) =:= var) of
                    true -> al_cons(xa_air_v_op_arg1(O), Acc);
                    false -> Acc
                end
            )
    end.

%% Close the flags of `work` over the incoming flags their edge arguments forward: map name -> t.
xa_air_pwf_need(Work, Fm, Need) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> Need;
        false -> case maps:is_key(al_car(Work), Need) of
            true -> xa_air_pwf_need(al_cdr(Work), Fm, Need);
            false -> xa_air_pwf_need(
                xa_air_pwf_arg_flags(al_nth(3, maps:get(al_car(Work), Fm, nil)), al_cdr(Work)),
                Fm,
                al_put(Need, al_car(Work), true)
            )
        end
    end.

%% Needed flag records grouped by their join block: map block -> records (one fixed order for params and arguments).
xa_air_pwf_bflags(Recs, Need, M) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> M;
        false -> case maps:is_key(al_nth(0, al_car(Recs)), Need) of
            true -> R = al_car(Recs),
            Old = maps:get(al_nth(1, R), M, nil),
            xa_air_pwf_bflags(
                al_cdr(Recs),
                Need,
                al_put(M, al_nth(1, R), al_cons(R, case (Old =:= nil orelse Old =:= []) of
                    true -> nil;
                    false -> Old
                end))
            );
            false -> xa_air_pwf_bflags(al_cdr(Recs), Need, M)
        end
    end.

%% Flag arguments of the records `recs` on the edge `key` (0 when the edge was not recorded).
xa_air_pwf_rec_args(Recs, Key, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = xa_air_h2l_trap_find(Key, al_nth(3, al_car(Recs))),
            xa_air_pwf_rec_args(
                al_cdr(Recs),
                Key,
                al_cons(case (A =:= nil orelse A =:= []) of
                    true -> ['imm-i', 0];
                    false -> al_cdr(A)
                end, Acc)
            )
    end.

%% Block reference `ref` (arm `arm` of block `p`) with the flag arguments of its target appended.
xa_air_pwf_ref_args(Ref, P, Arm, Blkidx, Bflags) ->
    Tg = maps:get(xa_air_v_op_arg1(Ref), Blkidx, nil),
    Recs = case (Tg =:= nil orelse Tg =:= []) of
        true -> nil;
        false -> maps:get(Tg, Bflags, nil)
    end,
    case (Recs =:= nil orelse Recs =:= []) of
        true -> Ref;
        false ->
            [
                'blk-ref',
                xa_air_v_op_arg1(Ref),
                xa_append_fast(xa_air_v_op_arg2(Ref), xa_air_pwf_rec_args(Recs, xa_air_pwf_ekey(P, Arm), nil))
            ]
    end.

%% Block `p` with flag arguments on its `jump`/`br` edges and flag parameters for its own needed flags. A cycle
%% header of the second walk (`hdrs`) also names each of its flags in a `pwfc-<flag>` attribute for
%% xa-air-pwf-uncarry-fn.
xa_air_pwf_rw_block(Blk, P, Blkidx, Bflags, Hdrs) ->
    Term = xa_air_blk_term(Blk),
    Targs = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    Top = case (Term =:= nil orelse Term =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Term))
    end,
    RegP = al_pairp(xa_air_pwf_edges(Term, P, Blkidx)),
    Nargs = case (not al_truthy(RegP)) of
        true -> Targs;
        false -> case (Top =:= "jump") of
            true -> [xa_air_pwf_ref_args(al_car(Targs), P, 0, Blkidx, Bflags)];
            false -> [
                al_car(Targs),
                xa_air_pwf_ref_args(al_nth(1, Targs), P, 1, Blkidx, Bflags),
                xa_air_pwf_ref_args(al_nth(2, Targs), P, 2, Blkidx, Bflags)
            ]
        end
    end,
    Recs = maps:get(P, Bflags, nil),
    Params = case (Recs =:= nil orelse Recs =:= []) of
        true -> xa_air_blk_params(Blk);
        false -> xa_append_fast(xa_air_blk_params(Blk), xa_air_pwf_flag_params(Recs, nil))
    end,
    case ((Recs =:= nil orelse Recs =:= []) andalso (Nargs =:= Targs)) of
        true -> Blk;
        false ->
            xa_air_mk_blk(
                xa_air_blk_id(Blk),
                xa_air_blk_name(Blk),
                Params,
                xa_air_blk_insts(Blk),
                case al_truthy(RegP) of
                    true -> xa_air_mk_term(xa_air_term_op(Term), Nargs, xa_air_term_src(Term), xa_air_term_attrs(Term));
                    false -> Term
                end,
                case maps:is_key(P, Hdrs) of
                    true -> xa_air_pwf_carry_attrs(Recs, xa_air_blk_attrs(Blk));
                    false -> xa_air_blk_attrs(Blk)
                end
            )
    end.

%% Block attributes `attrs` with a `pwfc-<flag>` entry for each flag record of `recs`.
xa_air_pwf_carry_attrs(Recs, Attrs) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> Attrs;
        false -> xa_air_pwf_carry_attrs(al_cdr(Recs), al_cons(("pwfc-" ++ al_nth(0, al_car(Recs))), Attrs))
    end.

%% i64 flag parameters of the records `recs`.
xa_air_pwf_flag_params(Recs, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_pwf_flag_params(al_cdr(Recs), al_cons([al_nth(0, al_car(Recs)), "i64", nil], Acc))
    end.

%% Rewrite the blocks `b..nb-1` (`xa-air-pwf-rw-block`) into a list.
xa_air_pwf_rw_blocks(Blocks, B, Nb, Blkidx, Bflags, Hdrs, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_pwf_rw_blocks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                Bflags,
                Hdrs,
                al_cons(xa_air_pwf_rw_block(al_at(Blocks, B), B, Blkidx, Bflags, Hdrs), Acc)
            )
    end.

%% Instructions `i..n-1` of `insts` followed by the list `tail`, as a vector.
xa_air_pwf_take(Insts, I, N, Tail, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(xa_rev_prepend(Acc, Tail));
        false -> xa_air_pwf_take(Insts, al_wrap((I + 1)), N, Tail, al_cons(xa_air_v_inst_at(Insts, I), Acc))
    end.

%% Number of trailing instructions of H that form its single-use sandbox check (`s = tc.load sandbox; c = s != 2`,
%% or just `c`): those move into the check block H2 (or die with H's checks).
xa_air_pwf_sb_tail(Insts, C, Uses) ->
    N = xa_air_v_ninsts(Insts),
    Last = case (N > 0) of
        true -> xa_air_v_inst_at(Insts, al_wrap((N - 1)));
        false -> nil
    end,
    CP = ((not (Last =:= nil orelse Last =:= [])) andalso
        (xa_air_pwf_dst(Last) =:= C) andalso
        (maps:get(C, Uses, nil) =:= 1)),
    Prev = case (al_truthy(CP) andalso (N > 1)) of
        true -> xa_air_v_inst_at(Insts, al_wrap((N - 2)));
        false -> nil
    end,
    S = case (Prev =:= nil orelse Prev =:= []) of
        true -> nil;
        false -> xa_air_pwf_dst(Prev)
    end,
    case (not al_truthy(CP)) of
        true -> 0;
        false -> case ((not (S =:= nil orelse S =:= [])) andalso
            (xa_air_pwf_op(Prev) =:= "l.tc.load") andalso
            (maps:get(S, Uses, nil) =:= 1) andalso
            (xa_air_pwf_var(al_car(xa_air_inst_args(Last))) =:= S)) of
            true -> 2;
            false -> 1
        end
    end.

%% Block `blk` with `"pwf-cold"` prepended to its attributes when not already present (layout-only hint for RA; leaves
%% AIR-L `"cold"` queries in `loop_slp` untouched).
xa_air_pwf_mark_cold(Blk) ->
    At = xa_air_blk_attrs(Blk),
    case al_truthy(xa_air_v_has_attr_p(At, "pwf-cold")) of
        true -> Blk;
        false ->
            xa_air_mk_blk(
                xa_air_blk_id(Blk),
                xa_air_blk_name(Blk),
                xa_air_blk_params(Blk),
                xa_air_blk_insts(Blk),
                xa_air_blk_term(Blk),
                al_cons("pwf-cold", At)
            )
    end.

%% Mark every block id in `bs` (a flagged site's private probe/guard chain) as `"pwf-cold"` in `hmap`.
xa_air_pwf_cold_ids(Bs, Bv, Hmap) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Hmap;
        false ->
            Id = al_car(Bs),
            Cur = maps:get(Id, Hmap, nil),
            xa_air_pwf_cold_ids(
                al_cdr(Bs),
                Bv,
                al_put(Hmap, Id, xa_air_pwf_mark_cold(
                    case (Cur =:= nil orelse Cur =:= []) of
                        true -> al_at(Bv, Id);
                        false -> Cur
                    end
                ))
            )
    end.

%% Apply one decision to its check block H (read from the rewritten blocks `bv`): H's checks become
%% `br (flag == 0) H2 P` (P on the false arm, so the proven path is the fall-through) with the new block H2 (block
%% index `nid`, marked `"pwf-cold"` so RA sinks all rare check diamonds off the hot fall-through) holding H's sandbox
%% check and original terminator, or a plain `jump P` for a proof t. Returns `(fl new-h h2-or-nil)`.
xa_air_pwf_rw_site(Dec, Bv, Uses, Fl, Nid) ->
    S = al_car(Dec),
    H = al_nth(0, S),
    Hb = al_at(Bv, H),
    Insts = xa_air_blk_insts(Hb),
    N = xa_air_v_ninsts(Insts),
    Term = xa_air_blk_term(Hb),
    K = xa_air_pwf_sb_tail(Insts, xa_air_pwf_var(al_car(xa_air_term_args(Term))), Uses),
    Pref = ['blk-ref', xa_air_blk_name(al_at(Bv, al_nth(2, S))), nil],
    case (al_cdr(Dec) =:= true) of
        true ->
            [
                Fl,
                xa_air_mk_blk(
                    H,
                    xa_air_blk_name(Hb),
                    xa_air_blk_params(Hb),
                    xa_air_pwf_take(Insts, 0, al_wrap((N - K)), nil, nil),
                    xa_air_mk_term("jump", [Pref], xa_air_term_src(Term), nil),
                    xa_air_blk_attrs(Hb)
                ),
                nil
            ];
        false ->
            Tr = xa_air_pwf_fresh("pwt_", Fl),
            Br = xa_air_pwf_fresh("pwfb_", al_cdr(Tr)),
            Tst = xa_air_mk_inst([[al_car(Tr), "b1"]], "l.eq", [[var, al_cdr(Dec)], ['imm-i', 0]], nil, nil, nil),
            [
                al_cdr(Br),
                xa_air_mk_blk(
                    H,
                    xa_air_blk_name(Hb),
                    xa_air_blk_params(Hb),
                    xa_air_pwf_take(Insts, 0, al_wrap((N - K)), [Tst], nil),
                    xa_air_mk_term(
                        "br",
                        [[var, al_car(Tr)], ['blk-ref', al_car(Br), nil], Pref],
                        xa_air_term_src(Term),
                        nil
                    ),
                    xa_air_blk_attrs(Hb)
                ),
                xa_air_mk_blk(
                    Nid,
                    al_car(Br),
                    nil,
                    xa_air_pwf_take(Insts, al_wrap((N - K)), N, nil, nil),
                    Term,
                    ["pwf-cold"]
                )
            ]
    end.

%% Apply every decision: `(fl hmap extra)` with `hmap` mapping each check block index (and flagged sites' private
%% probe/guard blocks, marked `"pwf-cold"`) to its new block and `extra` the new H2 blocks (reverse order, indices from `nid`).
xa_air_pwf_rw_sites(Decs, Bv, Uses, Fl, Hmap, Extra, Nid) ->
    case (Decs =:= nil orelse Decs =:= []) of
        true -> [Fl, Hmap, Extra];
        false ->
            Dec = al_car(Decs),
            S = al_car(Dec),
            R = xa_air_pwf_rw_site(Dec, Bv, Uses, Fl, Nid),
            Hm1 = al_put(Hmap, al_nth(0, S), al_nth(1, R)),
            Hm2 = case al_null(al_nth(2, R)) of
                true -> Hm1;
                false -> xa_air_pwf_cold_ids(al_cons(al_nth(1, S), al_nth(6, S)), Bv, Hm1)
            end,
            xa_air_pwf_rw_sites(
                al_cdr(Decs),
                Bv,
                Uses,
                al_nth(0, R),
                Hm2,
                case al_null(al_nth(2, R)) of
                    true -> Extra;
                    false -> al_cons(al_nth(2, R), Extra)
                end,
                case al_null(al_nth(2, R)) of
                    true -> Nid;
                    false -> al_wrap((Nid + 1))
                end
            )
    end.

%% Final block list: each block of `bv` (or its rewritten check block from `hmap`) followed by the new H2 blocks.
xa_air_pwf_assemble(Bv, I, Nb, Hmap, Extra, Acc) ->
    case (I >= Nb) of
        true -> xa_air_list_to_vec(xa_rev_prepend(Acc, lists:reverse(Extra)));
        false ->
            Nbk = maps:get(I, Hmap, nil),
            xa_air_pwf_assemble(
                Bv,
                al_wrap((I + 1)),
                Nb,
                Hmap,
                Extra,
                al_cons(case (Nbk =:= nil orelse Nbk =:= []) of
                    true -> al_at(Bv, I);
                    false -> Nbk
                end, Acc)
            )
    end.

%% Three-walk proof pass: walk 1 treats cycle headers as barriers (discovering proofs established inside loops);
%% walk 2 seeds walk 1's exits to create loop-carried header flags `pwf_H` and propagate them along safe non-writing
%% paths; walk 3 seeds walk 2's exits with the same flag-name memo so safe non-writing back-edges preserve `pwf_H`
%% instead of resetting it to 0 (any unsafe op still kills proofs to 0). Returns `(exits fl hdrs)`.
xa_air_pwf_walks(Rr, Blocks, Preds, Irr, Wsite, Fl0, Sites, RoFns) ->
    Ev = xa_air_pwf_every_hdrs(
        al_car(Rr),
        Blocks,
        Preds,
        al_cdr(Rr),
        xa_air_sroa_defs_dsts(Sites, #{}),
        xa_air_pwf_succ_map(maps:keys(Preds), Preds, #{}),
        #{}
    ),
    W1 = xa_air_pwf_walk(al_car(Rr), Blocks, Preds, Irr, al_cdr(Rr), Wsite, #{}, Fl0, nil, #{}, Ev, RoFns),
    case (al_len(al_nth(2, W1)) =:= 0) of
        true -> W1;
        false ->
            Dom = xa_air_pwf_dom_info(Rr, Blocks, al_len(Blocks), Preds),
            Fl1 = al_nth(1, W1),
            W2 = xa_air_pwf_walk(
                al_car(Rr),
                Blocks,
                Preds,
                Irr,
                al_cdr(Rr),
                Wsite,
                al_nth(0, W1),
                [al_nth(0, Fl1), nil, al_nth(2, Fl1), al_nth(3, Fl1), al_nth(4, Fl1)],
                Dom,
                #{},
                Ev,
                RoFns
            ),
            Fl2 = al_nth(1, W2),
            case al_null(al_nth(1, Fl2)) of
                true -> W2;
                false ->
                    xa_air_pwf_walk(
                        al_car(Rr),
                        Blocks,
                        Preds,
                        Irr,
                        al_cdr(Rr),
                        Wsite,
                        al_nth(0, W2),
                        [al_nth(0, Fl2), nil, al_nth(2, Fl2), al_nth(3, Fl2), al_nth(4, Fl2)],
                        Dom,
                        #{},
                        Ev,
                        RoFns
                    )
            end
    end.

%% Flag records `recs` with every forwarded incoming flag that no record of `names` defines replaced by 0 (a
%% first-walk flag that the second walk did not recreate; a 0 always runs the checks).
xa_air_pwf_sanitize(Recs, Names, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            R = al_car(Recs),
            xa_air_pwf_sanitize(
                al_cdr(Recs),
                Names,
                al_cons([al_nth(0, R), al_nth(1, R), al_nth(2, R), xa_air_pwf_sanitize_args(al_nth(3, R), Names, nil)], Acc)
            )
    end.

%% Edge arguments `args` of one flag record with undefined incoming flags replaced by 0.
xa_air_pwf_sanitize_args(Args, Names, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            O = al_cdr(al_car(Args)),
            xa_air_pwf_sanitize_args(
                al_cdr(Args),
                Names,
                al_cons(case ((xa_air_v_op_tag(O) =:= var) andalso (not maps:is_key(xa_air_v_op_arg1(O), Names))) of
                    true -> [al_car(al_car(Args)) | ['imm-i', 0]];
                    false -> al_car(Args)
                end, Acc)
            )
    end.

%% Run the pass on a function that has at least one ownership probe: first fuse straight-line store chains, then
%% run site discovery, proof walks, decisions, needed flags and the rewrite (followed by CFG cleanup when needed).
xa_air_pwf_run(Fn, Blocks, Nb, RoFns) ->
    Blkidx0 = xa_air_fn_blkidx(Fn),
    Cfg0 = xa_air_pwf_cfg(Blocks, 0, Nb, Blkidx0, #{}, #{}),
    Preds0 = al_car(Cfg0),
    Defs0 = xa_air_pwf_defs(Blocks, 0, Nb, nil, 0, #{}),
    Uses0 = xa_air_pwf_uses(Blocks, 0, Nb, #{}),
    Sites0 = xa_air_pwf_sites(Blocks, 0, Nb, Preds0, Defs0, Uses0, Blkidx0, nil),
    FnC = case ((xa_list_len(Sites0) >= 2) andalso
        (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "opt-size"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "wasm-compact")))) of
        true -> xa_air_pwf_fuse_chains(Fn, Blocks, Nb, Blkidx0, Preds0, al_cdr(Cfg0), Uses0, Sites0);
        false -> Fn
    end,
    Fused = (not (FnC =:= Fn)),
    Fn_1 = FnC,
    Blocks_1 = case al_truthy(Fused) of
        true -> xa_air_fn_blocks(Fn_1);
        false -> Blocks
    end,
    Nb_1 = case al_truthy(Fused) of
        true -> al_len(Blocks_1);
        false -> Nb
    end,
    Blkidx = case al_truthy(Fused) of
        true -> xa_air_fn_blkidx(Fn_1);
        false -> Blkidx0
    end,
    Cfg = case al_truthy(Fused) of
        true -> xa_air_pwf_cfg(Blocks_1, 0, Nb_1, Blkidx, #{}, #{});
        false -> Cfg0
    end,
    Preds = al_car(Cfg),
    Defs = case al_truthy(Fused) of
        true -> xa_air_pwf_defs(Blocks_1, 0, Nb_1, nil, 0, #{});
        false -> Defs0
    end,
    Uses = case al_truthy(Fused) of
        true -> xa_air_pwf_uses(Blocks_1, 0, Nb_1, #{});
        false -> Uses0
    end,
    Sites = case al_truthy(Fused) of
        true -> xa_air_pwf_sites(Blocks_1, 0, Nb_1, Preds, Defs, Uses, Blkidx, nil);
        false -> Sites0
    end,
    Rr = case (Sites =:= nil orelse Sites =:= []) of
        true -> nil;
        false -> xa_air_opt_blks_rpo(Blocks_1, Blkidx)
    end,
    Wr = case (Sites =:= nil orelse Sites =:= []) of
        true -> nil;
        false ->
            xa_air_pwf_walks(
                Rr,
                Blocks_1,
                Preds,
                al_cdr(Cfg),
                xa_air_pwf_wsite(Sites, #{}),
                [0, nil, xa_air_fn_valtbl(Fn_1), Blkidx, #{}],
                Sites,
                RoFns
            )
    end,
    Decs = case (Wr =:= nil orelse Wr =:= []) of
        true -> nil;
        false -> xa_air_pwf_decide(Sites, al_nth(0, Wr), nil)
    end,
    case (Decs =:= nil orelse Decs =:= []) of
        true -> Fn_1;
        false ->
            Fl = al_nth(1, Wr),
            Fm = xa_obj_x64_sym_map(al_nth(1, Fl), #{}),
            Recs = xa_air_pwf_sanitize(al_nth(1, Fl), Fm, nil),
            Need = xa_air_pwf_need(xa_air_pwf_dec_flags(Decs, nil), xa_obj_x64_sym_map(Recs, #{}), #{}),
            Bv = xa_air_list_to_vec(
                xa_air_pwf_rw_blocks(
                    Blocks_1,
                    0,
                    Nb_1,
                    Blkidx,
                    xa_air_pwf_bflags(Recs, Need, #{}),
                    al_nth(2, Wr),
                    nil
                )
            ),
            Sr = xa_air_pwf_rw_sites(Decs, Bv, Uses, Fl, #{}, nil, Nb_1),
            Fn1 = xa_air_opt_rebuild_fn(Fn_1, xa_air_pwf_assemble(Bv, 0, Nb_1, al_nth(1, Sr), al_nth(2, Sr), nil)),
            case al_truthy(xa_air_pwf_any_elim_p(Decs)) of
                true -> xa_air_opt_l_cfg_dce(Fn1);
                false -> Fn1
            end
    end.

%% True when some decision is a proof t (a site whose checks the rewrite bypasses entirely).
xa_air_pwf_any_elim_p(Decs) ->
    case (Decs =:= nil orelse Decs =:= []) of
        true -> nil;
        false -> case (al_cdr(al_car(Decs)) =:= true) of
            true -> true;
            false -> xa_air_pwf_any_elim_p(al_cdr(Decs))
        end
    end.

%% Thread writable-container proofs between the chained inline FBIP updates of AIR-L function `fn` (see the module
%% header), preserving proofs across calls to read-only leaves. The module pipeline schedules loop passes afterward.
xa_air_opt_pwf_fn_ro(Fn, RoFns) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    case ((Nb < 4) orelse (not al_truthy(xa_air_pwf_any_probe_p(Blocks, 0, Nb)))) of
        true -> Fn;
        false -> case (not al_truthy(xa_air_pwf_entry_loop_p(Blocks, 0, Nb, xa_air_blk_name(al_at(Blocks, 0))))) of
            true -> xa_air_pwf_run(Fn, Blocks, Nb, RoFns);
            false -> Fn1 = xa_air_opt_rebuild_fn(
                Fn,
                xa_air_list_to_vec(
                    xa_air_opt_licm_entry_pre(
                        xa_air_opt_licm_vec_to_list(Blocks, al_wrap((Nb - 1)), nil),
                        nil,
                        xa_air_fn_blkidx(Fn),
                        xa_air_fn_valtbl(Fn)
                    )
                )
            ),
            B1 = xa_air_fn_blocks(Fn1),
            Fn2 = xa_air_pwf_run(Fn1, B1, al_len(B1), RoFns),
            case (Fn2 =:= Fn1) of
                true -> Fn;
                false -> Fn2
            end
        end
    end.

%% Apply writable-check elision without assuming any read-only callees.
xa_air_opt_pwf_fn(Fn) ->
    xa_air_opt_pwf_fn_ro(Fn, nil).

%% True when the terminator of some block of `b..nb-1` names the entry block `ename` (a loop through the entry).
xa_air_pwf_entry_loop_p(Blocks, B, Nb, Ename) ->
    case (B >= Nb) of
        true -> nil;
        false -> case al_truthy(begin
            Term = xa_air_blk_term(al_at(Blocks, B)),
            case (not (Term =:= nil orelse Term =:= [])) of
                true ->
                    xa_air_pwf_names_blk_p(xa_air_term_args(Term), Ename);
                false -> nil
            end
        end) of
            true -> true;
            false -> xa_air_pwf_entry_loop_p(Blocks, al_wrap((B + 1)), Nb, Ename)
        end
    end.

%% True when some `blk-ref` operand of `ops` (including `sw-arm` targets) names `bname`.
xa_air_pwf_names_blk_p(Ops, Bname) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ops)) andalso
            (xa_air_v_op_tag(al_car(Ops)) =:= 'blk-ref') andalso
            (xa_air_v_op_arg1(al_car(Ops)) =:= Bname)) of
            true -> true;
            false -> case (al_pairp(al_car(Ops)) andalso
                (xa_air_v_op_tag(al_car(Ops)) =:= 'sw-arm') andalso
                al_pairp(al_cdr(al_car(Ops))) andalso
                al_pairp(al_cdr(al_cdr(al_car(Ops)))) andalso
                al_pairp(al_nth(2, al_car(Ops))) andalso
                (xa_air_v_op_tag(al_nth(2, al_car(Ops))) =:= 'blk-ref') andalso
                (xa_air_v_op_arg1(al_nth(2, al_car(Ops))) =:= Bname)) of
                true -> true;
                false -> xa_air_pwf_names_blk_p(al_cdr(Ops), Bname)
            end
        end
    end.

%% `(cm . dead)` over the blocks `b..nb-1`: `cm` maps each block name with `pwfc-` flags to the set of their parameter
%% indices, `dead` is the set of those flag names.
xa_air_pwf_carry_map(Blocks, B, Nb, Cm, Dead) ->
    case (B >= Nb) of
        true -> al_cons(Cm, Dead);
        false ->
            Blk = al_at(Blocks, B),
            Names = xa_air_pwf_carry_names(xa_air_blk_attrs(Blk), #{}),
            case (al_len(Names) =:= 0) of
                true -> xa_air_pwf_carry_map(Blocks, al_wrap((B + 1)), Nb, Cm, Dead);
                false ->
                    xa_air_pwf_carry_map(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        al_put(Cm, xa_air_blk_name(Blk), xa_air_pwf_carry_idx(xa_air_blk_params(Blk), 0, Names, #{})),
                        xa_obj_x64_str_set(maps:keys(Names), Dead)
                    )
            end
    end.

%% Set of the flag names that the `pwfc-` attributes of `attrs` name.
xa_air_pwf_carry_names(Attrs, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> Acc;
        false -> case (is_list(al_car(Attrs)) andalso al_truthy(string_eq_at(al_car(Attrs), 0, "pwfc-"))) of
            true -> xa_air_pwf_carry_names(
                al_cdr(Attrs),
                al_put(Acc, al_sub(al_car(Attrs), 5, al_len(al_car(Attrs))), true)
            );
            false -> xa_air_pwf_carry_names(al_cdr(Attrs), Acc)
        end
    end.

%% Set of the indices (from `j`) of the parameters of `params` named in `names`.
xa_air_pwf_carry_idx(Params, J, Names, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            xa_air_pwf_carry_idx(
                al_cdr(Params),
                al_wrap((J + 1)),
                Names,
                case maps:is_key(xa_air_v_param_name(al_car(Params)), Names) of
                    true -> al_put(Acc, J, true);
                    false -> Acc
                end
            )
    end.

%% The elements of `xs` (from index `j`) whose indices are not in the set `ix`.
xa_air_pwf_drop_idx(Xs, J, Ix, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_pwf_drop_idx(
                al_cdr(Xs),
                al_wrap((J + 1)),
                Ix,
                case maps:is_key(J, Ix) of
                    true -> Acc;
                    false -> al_cons(al_car(Xs), Acc)
                end
            )
    end.

%% Terminator operands `targs` with the flag arguments of every edge into a flagged header (`cm`) dropped.
xa_air_pwf_uncarry_targs(Targs, Cm, Acc) ->
    case (Targs =:= nil orelse Targs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            O = al_car(Targs),
            Ix = case ((is_list(O) andalso O =/= []) andalso (xa_air_v_op_tag(O) =:= 'blk-ref')) of
                true -> maps:get(xa_air_v_op_arg1(O), Cm, nil);
                false -> nil
            end,
            xa_air_pwf_uncarry_targs(
                al_cdr(Targs),
                Cm,
                al_cons(case (Ix =:= nil orelse Ix =:= []) of
                    true -> O;
                    false -> ['blk-ref', xa_air_v_op_arg1(O), xa_air_pwf_drop_idx(xa_air_v_op_arg2(O), 0, Ix, nil)]
                end, Acc)
            )
    end.

%% Instructions of a block whose terminator `br c T F` tests `c = (l.eq 0 0)`, a revoked flag's site test: the
%% test's definition dropped when it is `c`'s only use, else unchanged (`(insts . jump-p)`).
xa_air_pwf_uncarry_test(Insts, Term, Uses) ->
    N = xa_air_v_ninsts(Insts),
    Last = case (N > 0) of
        true -> xa_air_v_inst_at(Insts, al_wrap((N - 1)));
        false -> nil
    end,
    Targs = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    C = case ((not (Term =:= nil orelse Term =:= [])) andalso
        (al_str(xa_air_term_op(Term)) =:= "br") andalso
        (xa_list_len(Targs) =:= 3)) of
        true -> xa_air_pwf_var(al_car(Targs));
        false -> nil
    end,
    Largs = case (Last =:= nil orelse Last =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Last)
    end,
    case ((not (C =:= nil orelse C =:= [])) andalso
        (xa_air_pwf_dst(Last) =:= C) andalso
        (xa_air_pwf_op(Last) =:= "l.eq") andalso
        (maps:get(C, Uses, nil) =:= 1) andalso
        (xa_list_len(Largs) =:= 2) andalso
        al_truthy(xa_air_opt_licm_sink_imm_is_p(al_nth(0, Largs), 0)) andalso
        al_truthy(xa_air_opt_licm_sink_imm_is_p(al_nth(1, Largs), 0))) of
        true -> al_cons(xa_air_pwf_take(Insts, 0, al_wrap((N - 1)), nil, nil), true);
        false -> [Insts]
    end.

%% The blocks `b..nb-1` of `bv` (flag substitution already applied) without the flag parameters of the headers in
%% `cm`, without their in-edge flag arguments, and with each site test on a revoked flag folded to a jump to its
%% check block, as a list.
xa_air_pwf_uncarry_blocks(Bv, B, Nb, Cm, Uses, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Bv, B),
            Term = xa_air_blk_term(Blk),
            Ix = maps:get(xa_air_blk_name(Blk), Cm, nil),
            Tr = xa_air_pwf_uncarry_test(xa_air_blk_insts(Blk), Term, Uses),
            Nterm = case (Term =:= nil orelse Term =:= []) of
                true -> Term;
                false -> case al_truthy(al_cdr(Tr)) of
                    true -> xa_air_mk_term("jump", [al_nth(1, xa_air_term_args(Term))], xa_air_term_src(Term), nil);
                    false -> xa_air_mk_term(
                        xa_air_term_op(Term),
                        xa_air_pwf_uncarry_targs(xa_air_term_args(Term), Cm, nil),
                        xa_air_term_src(Term),
                        xa_air_term_attrs(Term)
                    )
                end
            end,
            xa_air_pwf_uncarry_blocks(
                Bv,
                al_wrap((B + 1)),
                Nb,
                Cm,
                Uses,
                al_cons(xa_air_mk_blk(
                    xa_air_blk_id(Blk),
                    xa_air_blk_name(Blk),
                    case (Ix =:= nil orelse Ix =:= []) of
                        true -> xa_air_blk_params(Blk);
                        false -> xa_air_pwf_drop_idx(xa_air_blk_params(Blk), 0, Ix, nil)
                    end,
                    al_car(Tr),
                    Nterm,
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
    end.

%% Substitution map that replaces each flag name of `ns` by the immediate 0.
xa_air_pwf_zero_subst(Ns, M) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> M;
        false -> xa_air_pwf_zero_subst(al_cdr(Ns), al_put(M, al_car(Ns), ['imm-i', 0]))
    end.

%% Revoke every loop-carried writable flag of AIR-L function `fn`: the `pwfc-` flag parameters of each cycle header
%% are removed with their edge arguments, every use becomes 0 and each site test on one jumps to its full checks,
%% which then run on every iteration. The ACR pass calls this before it puts a preemption poll, a GC safepoint that
%% may move or retire a container, at every cycle header.
xa_air_pwf_uncarry_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    Cd = xa_air_pwf_carry_map(Blocks, 0, Nb, #{}, #{}),
    case (al_len(al_car(Cd)) =:= 0) of
        true -> Fn;
        false ->
            Bv = xa_air_opt_apply_subst_blks(Blocks, 0, Nb, xa_air_pwf_zero_subst(maps:keys(al_cdr(Cd)), #{}), nil),
            Uses = xa_air_pwf_uses(Bv, 0, Nb, #{}),
            xa_air_opt_rebuild_fn(
                Fn,
                xa_air_list_to_vec(xa_air_pwf_uncarry_blocks(Bv, 0, Nb, al_car(Cd), Uses, nil))
            )
    end.

%% True when AIR-H instruction `ins` is a freeze site (a call of `rt_fbip_strbuf_to_str` on one variable).
xa_air_sbf_site_p(Ins) ->
    Args = xa_air_inst_args(Ins),
    ((xa_air_pwf_op(Ins) =:= "call.rt") andalso
        (xa_list_len(Args) =:= 2) andalso
        (xa_air_v_callee_name(Args) =:= "rt_fbip_strbuf_to_str") andalso
        (xa_air_v_op_tag(al_nth(1, Args)) =:= var)).

%% True when some instruction of the blocks `b..nb-1` (from instruction `i` of block `b`) is a freeze site.
xa_air_sbf_any_p(Blocks, B, Nb, I) ->
    case (B >= Nb) of
        true -> nil;
        false -> case (I >= xa_air_v_ninsts(xa_air_blk_insts(al_at(Blocks, B)))) of
            true -> xa_air_sbf_any_p(Blocks, al_wrap((B + 1)), Nb, 0);
            false -> case al_truthy(xa_air_sbf_site_p(xa_air_v_inst_at(xa_air_blk_insts(al_at(Blocks, B)), I))) of
                true -> true;
                false -> xa_air_sbf_any_p(Blocks, B, Nb, al_wrap((I + 1)))
            end
        end
    end.

%% Operands whose value instruction `ins` may return: the operand of a check, a refinement or a copy, both arms of a
%% select, and the builder of a builder routine (an append or clear returns its builder when it reuses it in place;
%% `strbuf-new` takes a capacity, not a builder, and always returns a fresh one).
xa_air_sbf_alias_ops(Ins) ->
    Op = xa_air_pwf_op(Ins),
    Args = xa_air_inst_args(Ins),
    Rtn = case ((Op =:= "call.rt") andalso al_pairp(al_cdr(Args))) of
        true -> xa_air_v_callee_name(Args);
        false -> nil
    end,
    case ((Op =:= "h.check") orelse (Op =:= "h.refine") orelse (Op =:= "l.copy")) of
        true -> Args;
        false -> case ((Op =:= "h.select") orelse (Op =:= "l.select")) of
            true -> al_cdr(Args);
            false -> case ((not (Rtn =:= nil orelse Rtn =:= [])) andalso
                (not (Rtn =:= "rt_b_strbuf_new")) andalso
                al_truthy(xa_word_strbuf_rt_p(Rtn))) of
                true -> [al_nth(1, Args)];
                false -> nil
            end
        end
    end.

%% True when the SSA name `m` is a variable operand of `ops` (at any depth).
xa_air_sbf_names_p(M, Ops) ->
    xa_air_h2l_bce_mem_p(M, xa_air_sbf_vars(Ops, nil)).

%% Key of parameter `j` of block `b` in the incoming-argument map.
xa_air_sbf_pkey(B, J) ->
    (al_str(B) ++ (" " ++ al_str(J))).

%% Map `m` with use record `u` added to the list of SSA name `n`.
xa_air_sbf_add(M, N, U) ->
    Old = maps:get(N, M, nil),
    al_put(M, N, al_cons(U, case (Old =:= nil orelse Old =:= []) of
    true -> nil;
    false -> Old
end)).

%% True when operand worklist `stk` contains a block reference at any depth.
xa_air_sbf_blkref_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (not al_pairp(al_car(Stk))) of
            true -> xa_air_sbf_blkref_p(al_cdr(Stk));
            false -> case (al_car(al_car(Stk)) =:= 'blk-ref') of
                true -> true;
                false -> xa_air_sbf_blkref_p(xa_append_fast(al_car(Stk), al_cdr(Stk)))
            end
        end
    end.

%% Use records `(b pos kind x)` of every `var` (at any depth) of operand worklist `stk` into map `m`.
xa_air_sbf_use_stk(Stk, B, Pos, Kind, X, M) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> M;
        false ->
            O = al_car(Stk),
            case (not (is_list(O) andalso O =/= [])) of
                true -> xa_air_sbf_use_stk(al_cdr(Stk), B, Pos, Kind, X, M);
                false -> case ((al_car(O) =:= var) andalso al_pairp(al_cdr(O))) of
                    true -> xa_air_sbf_use_stk(al_cdr(Stk), B, Pos, Kind, X, xa_air_sbf_add(M, al_nth(1, O), [B, Pos, Kind, X]));
                    false -> xa_air_sbf_use_stk(xa_append_fast(O, al_cdr(Stk)), B, Pos, Kind, X, M)
                end
            end
    end.

%% Variable names (at any depth) of operand worklist `stk`, consed onto `acc`.
xa_air_sbf_vars(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            O = al_car(Stk),
            case (not (is_list(O) andalso O =/= [])) of
                true -> xa_air_sbf_vars(al_cdr(Stk), Acc);
                false -> case ((al_car(O) =:= var) andalso al_pairp(al_cdr(O))) of
                    true -> xa_air_sbf_vars(al_cdr(Stk), al_cons(al_nth(1, O), Acc));
                    false -> xa_air_sbf_vars(xa_append_fast(O, al_cdr(Stk)), Acc)
                end
            end
    end.

%% Scan state `(defs uses pin)` with the arguments `args` (from index `j`) of an edge into block index `tg`: each
%% variable gets an 'arg use `(tg . j)` and joins the incoming list of that parameter.
xa_air_sbf_arg_uses(Args, J, Tg, B, Pos, Sc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Sc;
        false ->
            A = al_car(Args),
            xa_air_sbf_arg_uses(
                al_cdr(Args),
                al_wrap((J + 1)),
                Tg,
                B,
                Pos,
                case (xa_air_v_op_tag(A) =:= var) of
                    true ->
                        [
                            al_nth(0, Sc),
                            xa_air_sbf_add(al_nth(1, Sc), xa_air_v_op_arg1(A), [B, Pos, arg, al_cons(Tg, J)]),
                            xa_air_sbf_add(al_nth(2, Sc), xa_air_sbf_pkey(Tg, J), xa_air_v_op_arg1(A))
                        ];
                    false -> Sc
                end
            )
    end.

%% Scan state with the terminator operands `targs` of block `b`: jump and br targets bind arguments, and any other
%% operand is an opaque use.
xa_air_sbf_term_uses(Targs, B, Pos, Blkidx, Sc) ->
    case (Targs =:= nil orelse Targs =:= []) of
        true -> Sc;
        false ->
            O = al_car(Targs),
            Tg = case ((is_list(O) andalso O =/= []) andalso (xa_air_v_op_tag(O) =:= 'blk-ref')) of
                true -> maps:get(xa_air_v_op_arg1(O), Blkidx, nil);
                false -> nil
            end,
            xa_air_sbf_term_uses(
                al_cdr(Targs),
                B,
                Pos,
                Blkidx,
                case (Tg =:= nil orelse Tg =:= []) of
                    true -> [al_nth(0, Sc), xa_air_sbf_use_stk([O], B, Pos, opaque, nil, al_nth(1, Sc)), al_nth(2, Sc)];
                    false -> xa_air_sbf_arg_uses(xa_air_v_op_arg2(O), 0, Tg, B, Pos, Sc)
                end
            )
    end.

%% Definition records `(b -1 nil j)` of the parameters `ps` (from index `j`) of block `b` into map `m`.
xa_air_sbf_param_defs(Ps, J, B, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            xa_air_sbf_param_defs(
                al_cdr(Ps),
                al_wrap((J + 1)),
                B,
                al_put(M, xa_air_v_param_name(al_car(Ps)), [B, -1, nil, J])
            )
    end.

%% Scan state with the instructions `i..n-1` of block `b`: definitions `(b i ins)` and their operand uses ('inst,
%% or 'opaque for an instruction that names a block).
xa_air_sbf_scan_insts(Insts, I, N, B, Sc) ->
    case (I >= N) of
        true -> Sc;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Args = xa_air_inst_args(Ins),
            D = xa_air_pwf_dst(Ins),
            xa_air_sbf_scan_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                [
                    case (D =:= nil orelse D =:= []) of
                        true -> al_nth(0, Sc);
                        false -> al_put(al_nth(0, Sc), D, [B, I, Ins])
                    end,
                    xa_air_sbf_use_stk(
                        Args,
                        B,
                        I,
                        case al_truthy(xa_air_sbf_blkref_p(Args)) of
                            true -> opaque;
                            false -> inst
                        end,
                        Ins,
                        al_nth(1, Sc)
                    ),
                    al_nth(2, Sc)
                ]
            )
    end.

%% Scan state `(defs uses pin)` of the blocks `b..nb-1`; terminator uses sit at position `ninsts`.
xa_air_sbf_scan(Blocks, B, Nb, Blkidx, Sc) ->
    case (B >= Nb) of
        true -> Sc;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            N = xa_air_v_ninsts(Insts),
            Sc1 = xa_air_sbf_scan_insts(
                Insts,
                0,
                N,
                B,
                [xa_air_sbf_param_defs(xa_air_blk_params(Blk), 0, B, al_nth(0, Sc)), al_nth(1, Sc), al_nth(2, Sc)]
            ),
            Term = xa_air_blk_term(Blk),
            xa_air_sbf_scan(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                case (Term =:= nil orelse Term =:= []) of
                    true -> Sc1;
                    false -> xa_air_sbf_term_uses(xa_air_term_args(Term), B, N, Blkidx, Sc1)
                end
            )
    end.

%% Names the definition record `d` aliases: the alias operands of its instruction (xa-air-sbf-alias-ops), or every
%% argument passed to a block parameter.
xa_air_sbf_def_links(D, Pin) ->
    case (D =:= nil orelse D =:= []) of
        true -> nil;
        false -> case (al_nth(1, D) =:= -1) of
            true -> maps:get(xa_air_sbf_pkey(al_nth(0, D), al_nth(3, D)), Pin, nil);
            false -> xa_air_sbf_vars(xa_air_sbf_alias_ops(al_nth(2, D)), nil)
        end
    end.

%% Names the use records `us` of the SSA name `m` alias (the destination of an instruction that may return `m`, the
%% parameter a block argument binds), consed onto `acc`.
xa_air_sbf_use_links(M, Us, Blocks, Acc) ->
    case (Us =:= nil orelse Us =:= []) of
        true -> Acc;
        false ->
            U = al_car(Us),
            K = al_nth(2, U),
            P = case (K =:= arg) of
                true -> al_nth(al_cdr(al_nth(3, U)), xa_air_blk_params(al_at(Blocks, al_car(al_nth(3, U)))));
                false -> nil
            end,
            Nm = case (K =:= arg) of
                true -> case (P =:= nil orelse P =:= []) of
                    true -> nil;
                    false -> xa_air_v_param_name(P)
                end;
                false -> case ((K =:= inst) andalso al_truthy(xa_air_sbf_names_p(M, xa_air_sbf_alias_ops(al_nth(3, U))))) of
                    true -> xa_air_pwf_dst(al_nth(3, U));
                    false -> nil
                end
            end,
            xa_air_sbf_use_links(
                M,
                al_cdr(Us),
                Blocks,
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Acc;
                    false -> al_cons(Nm, Acc)
                end
            )
    end.

%% Class `cls` (name -> t) closed over the worklist `wl` (see xa-air-sbf-def-links and xa-air-sbf-use-links).
xa_air_sbf_class(Wl, Cls, Defs, Uses, Pin, Blocks) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Cls;
        false -> case maps:is_key(al_car(Wl), Cls) of
            true -> xa_air_sbf_class(al_cdr(Wl), Cls, Defs, Uses, Pin, Blocks);
            false -> M = al_car(Wl),
            xa_air_sbf_class(
                xa_append_fast(
                    xa_air_sbf_def_links(maps:get(M, Defs, nil), Pin),
                    xa_air_sbf_use_links(M, maps:get(M, Uses, nil), Blocks, al_cdr(Wl))
                ),
                al_put(Cls, M, true),
                Defs,
                Uses,
                Pin,
                Blocks
            )
        end
    end.

%% True when every occurrence of SSA name `m` among call arguments `xs` (starting at 0-based index `j`) sits in a
%% direct `(var m)` operand whose bit is set in borrow mask `bm` (guaranteed non-escaping by `xa_comp_borrow.aln`).
xa_air_sbf_borrow_args_ok_p(M, Xs, J, Bm) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            A = al_car(Xs),
            case ((is_list(A) andalso A =/= []) andalso
                (al_car(A) =:= var) andalso
                al_pairp(al_cdr(A)) andalso
                al_null(al_cdr(al_cdr(A)))) of
                true -> case (al_nth(1, A) =:= M) of
                    true ->
                        case (J < 60) of
                            true ->
                                case (not ((Bm band al_wrap((1 bsl (J band 63)))) =:= 0)) of
                                    true ->
                                        xa_air_sbf_borrow_args_ok_p(M, al_cdr(Xs), al_wrap((J + 1)), Bm);
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> xa_air_sbf_borrow_args_ok_p(M, al_cdr(Xs), al_wrap((J + 1)), Bm)
                end;
                false -> case al_truthy(xa_air_sbf_names_p(M, [A])) of
                    true -> nil;
                    false -> xa_air_sbf_borrow_args_ok_p(M, al_cdr(Xs), al_wrap((J + 1)), Bm)
                end
            end
    end.

%% True when `ins` is a direct `call` carrying a verified `(attr bmask B)` and every occurrence of `m` in its
%% operands is lent to a proven `&` borrow slot (never a non-borrowing sibling argument or callee).
xa_air_sbf_borrow_call_p(M, Ins) ->
    case (not (xa_air_pwf_op(Ins) =:= "call")) of
        true -> nil;
        false ->
            Bh = xa_air_v_get_attr(xa_air_inst_attrs(Ins), "bmask"),
            Args = xa_air_inst_args(Ins),
            case (is_list(Bh) andalso Bh =/= []) of
                true ->
                    case is_number(al_cdr(Bh)) of
                        true ->
                            case (al_cdr(Bh) > 0) of
                                true ->
                                    case (is_list(Args) andalso Args =/= []) of
                                        true ->
                                            case (not al_truthy(xa_air_sbf_names_p(M, [al_car(Args)]))) of
                                                true ->
                                                    xa_air_sbf_borrow_args_ok_p(M, al_cdr(Args), 0, al_cdr(Bh));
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

%% True when the use record `u` of the class member `m` neither extends the class (a block argument, an alias
%% operand) nor only reads its value (the builder length, predicate, both to-str calls, identity/nil tests, or a
%% verified `&` borrow slot of a direct `call`).
xa_air_sbf_escape_p(M, U) ->
    K = al_nth(2, U),
    case (K =:= arg) of
        true -> nil;
        false -> case (not (K =:= inst)) of
            true -> true;
            false -> Ins = al_nth(3, U),
            Op = xa_air_pwf_op(Ins),
            Rtn = case (Op =:= "call.rt") of
                true -> xa_air_v_callee_name(xa_air_inst_args(Ins));
                false -> nil
            end,
            (not (al_truthy(xa_air_sbf_names_p(M, xa_air_sbf_alias_ops(Ins))) orelse
    (Op =:= "h.is") orelse
    (Op =:= "h.eq") orelse
    (Op =:= "h.null") orelse
    (Rtn =:= "rt_b_strbuf_len") orelse
    (Rtn =:= "rt_b_strbufp") orelse
    (Rtn =:= "rt_b_strbuf_to_str") orelse
    (Rtn =:= "rt_fbip_strbuf_to_str") orelse
    al_truthy(xa_air_sbf_borrow_call_p(M, Ins))))
        end
    end.

%% True when some use record of `us` (the uses of class member `m`) escapes.
xa_air_sbf_any_escape_p(M, Us) ->
    case (Us =:= nil orelse Us =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_sbf_escape_p(M, al_car(Us))) of
            true -> true;
            false -> xa_air_sbf_any_escape_p(M, al_cdr(Us))
        end
    end.

%% True when some use record of `us` lies in block `x` after position `pos` (-2: anywhere in the block).
xa_air_sbf_use_in_p(Us, X, Pos) ->
    case (Us =:= nil orelse Us =:= []) of
        true -> nil;
        false -> case ((al_nth(0, al_car(Us)) =:= X) andalso (al_nth(1, al_car(Us)) > Pos)) of
            true -> true;
            false -> xa_air_sbf_use_in_p(al_cdr(Us), X, Pos)
        end
    end.

%% Block indices of `xs` not in the set `seen`, consed onto `acc`.
xa_air_sbf_unseen(Xs, Seen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case maps:is_key(al_car(Xs), Seen) of
            true -> xa_air_sbf_unseen(al_cdr(Xs), Seen, Acc);
            false -> xa_air_sbf_unseen(al_cdr(Xs), al_put(Seen, al_car(Xs), true), al_cons(al_car(Xs), Acc))
        end
    end.

%% True when a use of `us` is reachable along the blocks of worklist `wl` before the path enters block `db` (the
%% value's definition block, nil when unknown); `seen` holds the blocks already queued.
xa_air_sbf_reach_p(Wl, Db, Us, Succ, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> nil;
        false ->
            X = al_car(Wl),
            case ((not (Db =:= nil orelse Db =:= [])) andalso (X =:= Db)) of
                true -> xa_air_sbf_reach_p(al_cdr(Wl), Db, Us, Succ, Seen);
                false -> case al_truthy(xa_air_sbf_use_in_p(Us, X, -2)) of
                    true -> true;
                    false -> Nx = xa_air_sbf_unseen(maps:get(X, Succ, nil), Seen, nil),
                    xa_air_sbf_reach_p(xa_append_fast(Nx, al_cdr(Wl)), Db, Us, Succ, xa_obj_x64_str_set(Nx, Seen))
                end
            end
    end.

%% True when class member `m` may be used after the freeze site at instruction `si` of block `sb`: a later use in
%% that block (unless `m` is only defined there after the site), or a use reachable from the block's successors.
xa_air_sbf_live_after_p(M, Sb, Si, Defs, Uses, Succ) ->
    D = maps:get(M, Defs, nil),
    Db = case (D =:= nil orelse D =:= []) of
        true -> nil;
        false -> al_nth(0, D)
    end,
    Us = maps:get(M, Uses, nil),
    case ((not (Db =:= nil orelse Db =:= [])) andalso (Db =:= Sb) andalso (al_nth(1, D) > Si)) of
        true -> nil;
        false -> case al_truthy(xa_air_sbf_use_in_p(Us, Sb, Si)) of
            true -> true;
            false -> S0 = maps:get(Sb, Succ, nil),
            xa_air_sbf_reach_p(S0, Db, Us, Succ, xa_obj_x64_str_set(S0, #{}))
        end
    end.

%% True when no member of `ms` escapes or is live after the freeze site at instruction `i` of block `b`.
xa_air_sbf_members_ok_p(Ms, B, I, Defs, Uses, Succ) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_sbf_any_escape_p(al_car(Ms), maps:get(al_car(Ms), Uses, nil))) of
            true -> nil;
            false -> case al_truthy(xa_air_sbf_live_after_p(al_car(Ms), B, I, Defs, Uses, Succ)) of
                true -> nil;
                false -> xa_air_sbf_members_ok_p(al_cdr(Ms), B, I, Defs, Uses, Succ)
            end
        end
    end.

%% Successor map (block index -> list) of the blocks `b..nb-1`: every block an instruction or the terminator names,
%% plus each handler block of `hl` (an exception may reach a handler from anywhere).
xa_air_sbf_succ(Blocks, B, Nb, Blkidx, Hl, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            R0 = xa_air_pwf_irr_insts(Insts, 0, xa_air_v_ninsts(Insts), Blkidx, #{}),
            R1 = case (Term =:= nil orelse Term =:= []) of
                true -> R0;
                false -> xa_air_pwf_irr_stk(xa_air_term_args(Term), Blkidx, R0)
            end,
            xa_air_sbf_succ(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                Hl,
                al_put(M, B, xa_append_fast(Hl, maps:keys(R1)))
            )
    end.

%% Indices of the handler blocks of `b..nb-1`, consed onto `acc`.
xa_air_sbf_handlers(Blocks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false -> case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, B)), "handler")) of
            true -> xa_air_sbf_handlers(Blocks, al_wrap((B + 1)), Nb, al_cons(B, Acc));
            false -> xa_air_sbf_handlers(Blocks, al_wrap((B + 1)), Nb, Acc)
        end
    end.

%% Demoted site set ("b i" -> t) of the freeze sites among the instructions of the blocks `b..nb-1` (from
%% instruction `i`) that fail xa-air-sbf-members-ok-p.
xa_air_sbf_demote(Blocks, B, Nb, I, Sc, Succ, Dem) ->
    case (B >= Nb) of
        true -> Dem;
        false -> case (I >= xa_air_v_ninsts(xa_air_blk_insts(al_at(Blocks, B)))) of
            true -> xa_air_sbf_demote(Blocks, al_wrap((B + 1)), Nb, 0, Sc, Succ, Dem);
            false -> Ins = xa_air_v_inst_at(xa_air_blk_insts(al_at(Blocks, B)), I),
            xa_air_sbf_demote(
                Blocks,
                B,
                Nb,
                al_wrap((I + 1)),
                Sc,
                Succ,
                case (al_truthy(xa_air_sbf_site_p(Ins)) andalso
                    (not al_truthy(xa_air_sbf_members_ok_p(
                        maps:keys(xa_air_sbf_class(
                            [xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Ins)))],
                            #{},
                            al_nth(0, Sc),
                            al_nth(1, Sc),
                            al_nth(2, Sc),
                            Blocks
                        )),
                        B,
                        I,
                        al_nth(0, Sc),
                        al_nth(1, Sc),
                        Succ
                    )))) of
                    true -> al_put(Dem, xa_air_sbf_pkey(B, I), true);
                    false -> Dem
                end
            )
        end
    end.

%% The instructions `i..n-1` of block `b` (list `acc` reversed in front) with every demoted site calling the copying
%% `rt_b_strbuf_to_str`, as a vector.
xa_air_sbf_rw_insts(Insts, I, N, B, Dem, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            xa_air_sbf_rw_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                Dem,
                al_cons(case maps:is_key(xa_air_sbf_pkey(B, I), Dem) of
                    true ->
                        xa_air_mk_inst(
                            xa_air_inst_dsts(Ins),
                            xa_air_inst_op(Ins),
                            al_cons(['imm-sym', "rt_b_strbuf_to_str"], al_cdr(xa_air_inst_args(Ins))),
                            xa_air_inst_facts(Ins),
                            xa_air_inst_src(Ins),
                            xa_air_inst_attrs(Ins)
                        );
                    false -> Ins
                end, Acc)
            )
    end.

%% The blocks `b..nb-1` with their demoted sites rewritten (xa-air-sbf-rw-insts), as a list.
xa_air_sbf_rw_blocks(Blocks, B, Nb, Dem, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            xa_air_sbf_rw_blocks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Dem,
                al_cons(xa_air_mk_blk(
                    xa_air_blk_id(Blk),
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    xa_air_sbf_rw_insts(Insts, 0, xa_air_v_ninsts(Insts), B, Dem, nil),
                    xa_air_blk_term(Blk),
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
    end.

%% Check every freeze site of AIR-H function `fn` (see the section header): a site that fails calls the copying
%% `rt_b_strbuf_to_str` instead. A function without a site is returned unchanged after one scan.
xa_air_sbf_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    case (not al_truthy(xa_air_sbf_any_p(Blocks, 0, Nb, 0))) of
        true -> Fn;
        false ->
            Blkidx = xa_air_fn_blkidx(Fn),
            Sc = xa_air_sbf_scan(Blocks, 0, Nb, Blkidx, [#{}, #{}, #{}]),
            Succ = xa_air_sbf_succ(Blocks, 0, Nb, Blkidx, xa_air_sbf_handlers(Blocks, 0, Nb, nil), #{}),
            Dem = xa_air_sbf_demote(Blocks, 0, Nb, 0, Sc, Succ, #{}),
            case (al_len(Dem) =:= 0) of
                true -> Fn;
                false -> xa_air_opt_rebuild_fn(Fn, xa_air_list_to_vec(xa_air_sbf_rw_blocks(Blocks, 0, Nb, Dem, nil)))
            end
    end.

%% Occurrences of the names of want among the edge arguments args of block b into block tgt (from position k),
%% prepended to acc as `(name b (tgt . position))`.
% -spec xa_air_pwf_memo_occ_args(any(), integer(), any(), integer(), any(), any()) -> any().
xa_air_pwf_memo_occ_args(Args, B, Tgt, K, Want, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false -> case (al_pairp(al_car(Args)) andalso
            (al_car(al_car(Args)) =:= var) andalso
            maps:is_key(al_nth(1, al_car(Args)), Want)) of
            true -> xa_air_pwf_memo_occ_args(
                al_cdr(Args),
                B,
                Tgt,
                al_wrap((K + 1)),
                Want,
                al_cons([al_nth(1, al_car(Args)), B, al_cons(Tgt, K)], Acc)
            );
            false -> xa_air_pwf_memo_occ_args(al_cdr(Args), B, Tgt, al_wrap((K + 1)), Want, Acc)
        end
    end.

%% Occurrences of the names of want among operands ops of block b, prepended to acc as `(name b where)`: where is
%% the instruction index, `(target . position)` for an edge argument, -1 for another terminator operand and -2 for a
%% parameter fact.
% -spec xa_air_pwf_memo_occ_ops(any(), integer(), any(), any(), any()) -> any().
xa_air_pwf_memo_occ_ops(Ops, B, Where, Want, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            Op = al_car(Ops),
            case (not (is_list(Op) andalso Op =/= [])) of
                true -> xa_air_pwf_memo_occ_ops(al_cdr(Ops), B, Where, Want, Acc);
                false -> case (al_car(Op) =:= var) of
                    true -> xa_air_pwf_memo_occ_ops(
                        al_cdr(Ops),
                        B,
                        Where,
                        Want,
                        case maps:is_key(al_nth(1, Op), Want) of
                            true -> al_cons([al_nth(1, Op), B, Where], Acc);
                            false -> Acc
                        end
                    );
                    false -> case (al_car(Op) =:= 'blk-ref') of
                        true -> xa_air_pwf_memo_occ_ops(
                            al_cdr(Ops),
                            B,
                            Where,
                            Want,
                            xa_air_pwf_memo_occ_args(al_nth(2, Op), B, al_nth(1, Op), 0, Want, Acc)
                        );
                        false -> case (al_car(Op) =:= 'sw-arm') of
                            true -> xa_air_pwf_memo_occ_ops(al_cons(al_nth(2, Op), al_cdr(Ops)), B, Where, Want, Acc);
                            false -> xa_air_pwf_memo_occ_ops(al_cdr(Ops), B, Where, Want, Acc)
                        end
                    end
                end
            end
    end.

%% xa-air-pwf-memo-occ-ops over the operands and `len-of` facts of insts[i..n) of block b.
% -spec xa_air_pwf_memo_occ_insts(list(), integer(), integer(), integer(), any(), any()) -> any().
xa_air_pwf_memo_occ_insts(Insts, I, N, B, Want, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            xa_air_pwf_memo_occ_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                Want,
                xa_air_pwf_memo_occ_ops(
                    xa_air_opt_licm_sink_fact_ops(xa_air_inst_facts(Ins), xa_air_inst_args(Ins)),
                    B,
                    I,
                    Want,
                    Acc
                )
            )
    end.

%% Every occurrence (xa-air-pwf-memo-occ-ops) of the names of want in blocks[b..nb), as a name -> list map.
% -spec xa_air_pwf_memo_occ(list(), integer(), integer(), any(), any()) -> any().
xa_air_pwf_memo_occ(Blocks, B, Nb, Want, Acc) ->
    case (B >= Nb) of
        true -> xa_air_pwf_memo_group(Acc, #{});
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            A1 = xa_air_pwf_memo_occ_ops(
                xa_air_opt_licm_sink_pfact_ops(xa_air_blk_params(Blk), nil),
                B,
                -2,
                Want,
                Acc
            ),
            A2 = xa_air_pwf_memo_occ_insts(Insts, 0, al_len(Insts), B, Want, A1),
            xa_air_pwf_memo_occ(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Want,
                case (Term =:= nil orelse Term =:= []) of
                    true -> A2;
                    false -> xa_air_pwf_memo_occ_ops(xa_air_term_args(Term), B, -1, Want, A2)
                end
            )
    end.

%% Groups occurrence records by name.
xa_air_pwf_memo_group(Os, Acc) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> Acc;
        false ->
            xa_air_pwf_memo_group(
                al_cdr(Os),
                al_put(Acc, al_car(al_car(Os)), al_cons(al_car(Os), maps:get(al_car(al_car(Os)), Acc, nil)))
            )
    end.

%% Position of the parameter named v in the parameter list ps (from k), or -1.
% -spec xa_air_pwf_memo_ppos(any(), any(), integer()) -> integer().
xa_air_pwf_memo_ppos(Ps, V, K) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> -1;
        false -> case (xa_air_v_param_name(al_car(Ps)) =:= V) of
            true -> K;
            false -> xa_air_pwf_memo_ppos(al_cdr(Ps), V, al_wrap((K + 1)))
        end
    end.

%% True when instruction ins is `(l.val.bits m)`, with m its only operand.
xa_air_pwf_memo_bits_of_p(Ins, M) ->
    Args = xa_air_inst_args(Ins),
    case (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.val.bits") of
        true ->
            case (is_list(Args) andalso Args =/= []) of
                true ->
                    case al_null(al_cdr(Args)) of
                        true ->
                            xa_air_opt_licm_sink_var_is_p(al_car(Args), M);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Classifies the occurrences os of memo parameter m (position k of the block named hn): `(x w keeps)` with x the block
%% of its single nil test `(= (W i64) (l.val.bits m))` (w = its index) and keeps the occurrences outside the test and
%% the self edges (into hn at k); nil when m has a second test or a parameter-fact read.
% -spec xa_air_pwf_memo_classify(any(), any(), any(), integer(), list(), any()) -> any().
xa_air_pwf_memo_classify(Os, M, Hn, K, Blocks, St) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> St;
        false ->
            O = al_car(Os),
            Where = al_nth(2, O),
            case ((is_list(Where) andalso Where =/= []) andalso
                (al_car(Where) =:= Hn) andalso
                (al_cdr(Where) =:= K)) of
                true -> xa_air_pwf_memo_classify(al_cdr(Os), M, Hn, K, Blocks, St);
                false -> case (is_number(Where) andalso
                    (Where >= 0) andalso
                    (al_nth(0, St) < 0) andalso
                    al_truthy(xa_air_pwf_memo_bits_of_p(al_at(xa_air_blk_insts(al_at(Blocks, al_nth(1, O))), Where), M))) of
                    true -> xa_air_pwf_memo_classify(al_cdr(Os), M, Hn, K, Blocks, [al_nth(1, O), Where, al_nth(2, St)]);
                    false -> case (is_number(Where) andalso (Where =:= -2)) of
                        true -> nil;
                        false -> xa_air_pwf_memo_classify(
                            al_cdr(Os),
                            M,
                            Hn,
                            K,
                            Blocks,
                            [al_nth(0, St), al_nth(1, St), al_cons(O, al_nth(2, St))]
                        )
                    end
                end
            end
    end.

%% Raw parameter position of the pure memo parameter at position k of header block h (see the section header), or -1.
%% The memo m is pure when it has no parameter fact (nil must fit it), it is read only by one nil test (see
%% xa-air-pwf-memo-test-pos) and by the not-nil arm of that test, and every edge passing it back into h passes the raw
%% parameter unchanged too (xa-air-pwf-memo-pairs-ok-p).
% -spec xa_air_pwf_memo_raw_pos(integer(), integer(), list(), any(), any()) -> integer().
xa_air_pwf_memo_raw_pos(H, K, Blocks, Blkidx, Unsafe) ->
    Hb = al_at(Blocks, H),
    Ps = xa_air_blk_params(Hb),
    M = case ((K < xa_list_len(Ps)) andalso al_null(xa_air_v_param_facts(al_nth(K, Ps)))) of
        true -> xa_air_v_param_name(al_nth(K, Ps));
        false -> nil
    end,
    Cl = case (M =:= nil orelse M =:= []) of
        true -> nil;
        false ->
            xa_air_pwf_memo_classify(
                maps:get(M, xa_air_pwf_memo_occ(Blocks, 0, al_len(Blocks), al_put(#{}, M, true), nil), nil),
                M,
                xa_air_blk_name(Hb),
                K,
                Blocks,
                [-1, -1, nil]
            )
    end,
    Pr = case ((Cl =:= nil orelse Cl =:= []) orelse
        (al_nth(0, Cl) < 0) orelse
        al_null(al_nth(2, Cl)) orelse
        al_pairp(al_cdr(al_nth(2, Cl)))) of
        true -> -1;
        false ->
            xa_air_pwf_memo_test_pos(
                al_nth(0, Cl),
                al_nth(1, Cl),
                al_car(al_nth(2, Cl)),
                M,
                Ps,
                Blocks,
                Blkidx,
                Unsafe
            )
    end,
    case ((Pr >= 0) andalso
        al_truthy(xa_air_pwf_memo_pairs_ok_p(
            Blocks,
            0,
            al_len(Blocks),
            xa_air_blk_name(Hb),
            K,
            Pr,
            M,
            xa_air_v_param_name(al_nth(Pr, Ps))
        ))) of
        true -> Pr;
        false -> -1
    end.

%% True when every edge into the block named hn that passes the memo m at position k also passes the raw parameter
%% rn at position pr, checked over the terminators of blocks[b..nb): the memo then always boxes the current raw value,
%% or is nil.
% -spec xa_air_pwf_memo_pairs_ok_p(list(), integer(), integer(), any(), integer(), integer(), any(), any()) -> any().
xa_air_pwf_memo_pairs_ok_p(Blocks, B, Nb, Hn, K, Pr, M, Rn) ->
    case (B >= Nb) of
        true -> true;
        false -> case al_truthy(begin
            Term = xa_air_blk_term(al_at(Blocks, B)),
            ((not (Term =:= nil orelse Term =:= [])) andalso
                (not al_truthy(xa_air_pwf_memo_pairs_ops_p(xa_air_term_args(Term), Hn, K, Pr, M, Rn))))
        end) of
            true -> nil;
            false -> xa_air_pwf_memo_pairs_ok_p(Blocks, al_wrap((B + 1)), Nb, Hn, K, Pr, M, Rn)
        end
    end.

%% xa-air-pwf-memo-pairs-ok-p over the terminator operands ops (`blk-ref` targets, alone or in a `sw-arm`).
% -spec xa_air_pwf_memo_pairs_ops_p(any(), any(), integer(), integer(), any(), any()) -> any().
xa_air_pwf_memo_pairs_ops_p(Ops, Hn, K, Pr, M, Rn) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false ->
            Op = al_car(Ops),
            Br = case (xa_air_v_op_tag(Op) =:= 'blk-ref') of
                true -> Op;
                false -> case ((xa_air_v_op_tag(Op) =:= 'sw-arm') andalso (xa_air_v_op_tag(al_nth(2, Op)) =:= 'blk-ref')) of
                    true -> al_nth(2, Op);
                    false -> nil
                end
            end,
            Args = case ((not (Br =:= nil orelse Br =:= [])) andalso (al_nth(1, Br) =:= Hn)) of
                true -> al_nth(2, Br);
                false -> nil
            end,
            case ((Args =:= nil orelse Args =:= []) orelse
                (not al_truthy(xa_air_opt_licm_sink_var_is_p(al_nth(K, Args), M))) orelse
                al_truthy(xa_air_opt_licm_sink_var_is_p(al_nth(Pr, Args), Rn))) of
                true ->
                    xa_air_pwf_memo_pairs_ops_p(al_cdr(Ops), Hn, K, Pr, M, Rn);
                false -> nil
            end
    end.

%% Raw parameter position for the nil test at index w of block x and the single other read kp of the memo m: the test
%% is `(= (W i64) (l.val.bits m))`, `(= (C b1) (l.eq W (i 7)))` and the terminator `br C T F` of x (W and C read
%% nowhere else), x lies off every cycle (it runs at most once per call), and the arms qualify
%% (xa-air-pwf-memo-arms); else -1.
% -spec xa_air_pwf_memo_test_pos(integer(), integer(), any(), any(), any(), list(), any(), any()) -> integer().
xa_air_pwf_memo_test_pos(X, W, Kp, M, Ps, Blocks, Blkidx, Unsafe) ->
    Xb = al_at(Blocks, X),
    Insts = xa_air_blk_insts(Xb),
    Wn = xa_air_v_dst_name(xa_air_opt_licm_sink_dst(al_at(Insts, W))),
    Term = xa_air_blk_term(Xb),
    Targs = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    Cn = case ((not (Wn =:= nil orelse Wn =:= [])) andalso
        (xa_list_len(Targs) =:= 3) andalso
        (xa_air_v_op_tag(al_car(Targs)) =:= var)) of
        true -> al_nth(1, al_car(Targs));
        false -> nil
    end,
    Ow = case (Cn =:= nil orelse Cn =:= []) of
        true -> nil;
        false -> xa_air_pwf_memo_occ(Blocks, 0, al_len(Blocks), al_put(al_put(#{}, Wn, true), Cn, true), nil)
    end,
    case ((Cn =:= nil orelse Cn =:= []) orelse (not (al_str(xa_air_term_op(Term)) =:= "br"))) of
        true -> -1;
        false -> case (not al_truthy(xa_air_pwf_memo_eq7_p(maps:get(Wn, Ow, nil), Wn, Cn, Insts, X))) of
            true -> -1;
            false -> case (not ((xa_list_len(maps:get(Cn, Ow, nil)) =:= 1) andalso
                (al_nth(2, al_car(maps:get(Cn, Ow, nil))) =:= -1))) of
                true -> -1;
                false -> case al_truthy(xa_air_opt_licm_sink_cyc_p(xa_air_opt_blk_succs_opt(Xb, Blkidx, nil), X, -1, #{}, Blocks, Blkidx)) of
                    true -> -1;
                    false -> xa_air_pwf_memo_arms(al_nth(1, Targs), al_nth(2, Targs), Kp, M, Ps, X, Blocks, Blkidx, Unsafe)
                end
            end
        end
    end.

%% True when the only read of wn (occurrences os) is `(= (C b1) (l.eq wn (i 7)))` in block x, C named cn.
% -spec xa_air_pwf_memo_eq7_p(any(), any(), any(), list(), integer()) -> any().
xa_air_pwf_memo_eq7_p(Os, Wn, Cn, Insts, X) ->
    O = case (xa_list_len(Os) =:= 1) of
        true -> al_car(Os);
        false -> nil
    end,
    I = case ((not (O =:= nil orelse O =:= [])) andalso (al_nth(1, O) =:= X) andalso is_number(al_nth(2, O))) of
        true -> al_nth(2, O);
        false -> -1
    end,
    Ins = case (I >= 0) of
        true -> al_at(Insts, I);
        false -> nil
    end,
    Ds = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_opt_licm_sink_dst(Ins)
    end,
    Args = case (Ds =:= nil orelse Ds =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ins)
    end,
    case (not (Ds =:= nil orelse Ds =:= [])) of
        true ->
            case (xa_air_v_dst_name(Ds) =:= Cn) of
                true ->
                    case (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.eq") of
                        true ->
                            case (xa_list_len(Args) =:= 2) of
                                true ->
                                    case al_truthy(xa_air_opt_licm_sink_var_is_p(al_car(Args), Wn)) of
                                        true ->
                                            xa_air_opt_licm_sink_imm_is_p(al_nth(1, Args), 7);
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

%% Raw parameter position for the arms of the nil test in block x: the nil arm tr (a `blk-ref` without arguments)
%% holds exactly the box triple of a raw `f64` parameter of the header (ps; its position is the result), runs its
%% allocation where no raw pointer bits are live (it is not in the set unsafe) and joins the not-nil arm fr like m's
%% other read kp does (xa-air-pwf-memo-join-p); else -1.
% -spec xa_air_pwf_memo_arms(any(), any(), any(), any(), any(), integer(), list(), any(), any()) -> integer().
xa_air_pwf_memo_arms(Tr, Fr, Kp, M, Ps, X, Blocks, Blkidx, Unsafe) ->
    T0 = case ((xa_air_v_op_tag(Tr) =:= 'blk-ref') andalso al_null(al_nth(2, Tr))) of
        true -> maps:get(al_nth(1, Tr), Blkidx, nil);
        false -> nil
    end,
    Ti = case ((T0 =:= nil orelse T0 =:= []) orelse maps:is_key(T0, Unsafe)) of
        true -> nil;
        false -> T0
    end,
    Fi = case (xa_air_v_op_tag(Fr) =:= 'blk-ref') of
        true -> maps:get(al_nth(1, Fr), Blkidx, nil);
        false -> nil
    end,
    Tb = case (Ti =:= nil orelse Ti =:= []) of
        true -> nil;
        false -> al_at(Blocks, Ti)
    end,
    Tis = case (Tb =:= nil orelse Tb =:= []) of
        true -> nil;
        false -> xa_air_blk_insts(Tb)
    end,
    Bx = case ((not (Tis =:= nil orelse Tis =:= [])) andalso (al_len(Tis) =:= 3)) of
        true -> xa_air_opt_licm_sink_box_at(Tis, 0, 3);
        false -> nil
    end,
    Xv = case (Bx =:= nil orelse Bx =:= []) of
        true -> nil;
        false -> al_nth(3, xa_air_inst_args(al_at(Tis, 1)))
    end,
    Pr = case (xa_air_v_op_tag(Xv) =:= var) of
        true -> xa_air_pwf_memo_ppos(Ps, al_nth(1, Xv), 0);
        false -> -1
    end,
    case ((Pr >= 0) andalso
        (not (Fi =:= nil orelse Fi =:= [])) andalso
        (al_str(xa_air_v_param_type(al_nth(Pr, Ps))) =:= "f64") andalso
        al_truthy(xa_air_pwf_memo_join_p(xa_air_blk_term(Tb), al_car(Bx), Fr, Fi, Kp, M, X, Blocks))) of
        true -> Pr;
        false -> -1
    end.

%% True when the nil arm's terminator tterm joins the not-nil arm fr (block fi) as m's other read kp does: either kp
%% is m passed at position q of x's edge into fr and tterm jumps to fr with the same arguments but the box r at q, or
%% kp is `ret m`, the whole of fr (entered from x without arguments), and tterm returns r.
% -spec xa_air_pwf_memo_join_p(any(), any(), any(), integer(), any(), any(), integer(), list()) -> any().
xa_air_pwf_memo_join_p(Tterm, R, Fr, Fi, Kp, M, X, Blocks) ->
    Where = al_nth(2, Kp),
    Top = case (Tterm =:= nil orelse Tterm =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Tterm))
    end,
    Targs = case (Tterm =:= nil orelse Tterm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tterm)
    end,
    Fb = al_at(Blocks, Fi),
    Fterm = xa_air_blk_term(Fb),
    Fargs = case (Fterm =:= nil orelse Fterm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Fterm)
    end,
    case ((is_list(Where) andalso Where =/= []) andalso
        (al_nth(1, Kp) =:= X) andalso
        (al_car(Where) =:= al_nth(1, Fr)) andalso
        (Top =:= "jump") andalso
        (xa_list_len(Targs) =:= 1) andalso
        (xa_air_v_op_tag(al_car(Targs)) =:= 'blk-ref') andalso
        (al_nth(1, al_car(Targs)) =:= al_nth(1, Fr))) of
        true -> xa_air_pwf_memo_same_args(al_nth(2, Fr), al_nth(2, al_car(Targs)), al_cdr(Where), 0, M, R);
        false -> case ((Where =:= -1) andalso
            (al_nth(1, Kp) =:= Fi) andalso
            al_null(al_nth(2, Fr)) andalso
            (Top =:= "ret") andalso
            (xa_list_len(Targs) =:= 1) andalso
            al_truthy(xa_air_opt_licm_sink_var_is_p(al_car(Targs), R))) of
            true -> case (al_len(xa_air_blk_insts(Fb)) =:= 0) of
                true ->
                    case (al_str(xa_air_term_op(Fterm)) =:= "ret") of
                        true ->
                            case (xa_list_len(Fargs) =:= 1) of
                                true ->
                                    xa_air_opt_licm_sink_var_is_p(al_car(Fargs), M);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
            false -> nil
        end
    end.

%% True when the edge argument lists xs (of the test block) and ys (of the nil arm) agree everywhere but at position
%% q (counting from k), where xs passes m and ys passes r.
% -spec xa_air_pwf_memo_same_args(any(), any(), integer(), integer(), any(), any()) -> any().
xa_air_pwf_memo_same_args(Xs, Ys, Q, K, M, R) ->
    case ((Xs =:= nil orelse Xs =:= []) andalso (Ys =:= nil orelse Ys =:= [])) of
        true -> true;
        false -> case ((Xs =:= nil orelse Xs =:= []) orelse (Ys =:= nil orelse Ys =:= [])) of
            true -> nil;
            false -> case (K =:= Q) of
                true -> case al_truthy(xa_air_opt_licm_sink_var_is_p(al_car(Xs), M)) of
                    true ->
                        case al_truthy(xa_air_opt_licm_sink_var_is_p(al_car(Ys), R)) of
                            true ->
                                xa_air_pwf_memo_same_args(al_cdr(Xs), al_cdr(Ys), Q, al_wrap((K + 1)), M, R);
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case (al_car(Xs) =:= al_car(Ys)) of
                    true ->
                        xa_air_pwf_memo_same_args(al_cdr(Xs), al_cdr(Ys), Q, al_wrap((K + 1)), M, R);
                    false -> nil
                end
            end
        end
    end.

%% True when every occurrence among os that lies in block b or s is an edge argument into block hn at position k.
% -spec xa_air_pwf_memo_only_p(any(), integer(), integer(), any(), integer()) -> any().
xa_air_pwf_memo_only_p(Os, B, S, Hn, K) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> true;
        false -> case ((not (al_nth(1, al_car(Os)) =:= B)) andalso (not (al_nth(1, al_car(Os)) =:= S))) of
            true -> xa_air_pwf_memo_only_p(al_cdr(Os), B, S, Hn, K);
            false -> case al_truthy(begin
                W = al_nth(2, al_car(Os)),
                ((is_list(W) andalso W =/= []) andalso (al_car(W) =:= Hn) andalso (al_cdr(W) =:= K))
            end) of
                true -> xa_air_pwf_memo_only_p(al_cdr(Os), B, S, Hn, K);
                false -> nil
            end
        end
    end.

%% Set of the blocks of the occurrence records os.
xa_air_pwf_memo_blks(Os, Acc) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> Acc;
        false -> xa_air_pwf_memo_blks(al_cdr(Os), al_put(Acc, al_nth(1, al_car(Os)), true))
    end.

%% True when a walk over successors from the blocks wl reaches a block of the set us without entering block b: the box
%% defined in b (read in us) is then still live where the walk starts (the header), so a nil memo there could give
%% one value two boxes. A path through b meets a fresh definition of the box instead.
% -spec xa_air_pwf_memo_live_p(any(), integer(), any(), any(), list(), any()) -> any().
xa_air_pwf_memo_live_p(Wl, B, Us, Seen, Blocks, Blkidx) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> nil;
        false -> case ((al_car(Wl) =:= B) orelse maps:is_key(al_car(Wl), Seen)) of
            true -> xa_air_pwf_memo_live_p(al_cdr(Wl), B, Us, Seen, Blocks, Blkidx);
            false -> case maps:is_key(al_car(Wl), Us) of
                true -> true;
                false -> xa_air_pwf_memo_live_p(
                    xa_rev_prepend(xa_air_opt_blk_succs_opt(al_at(Blocks, al_car(Wl)), Blkidx, nil), al_cdr(Wl)),
                    B,
                    Us,
                    al_put(Seen, al_car(Wl), true),
                    Blocks,
                    Blkidx
                )
            end
        end
    end.

%% True when block b is the only predecessor in the list ps.
% -spec xa_air_pwf_memo_sole_pred_p(any(), integer()) -> any().
xa_air_pwf_memo_sole_pred_p(Ps, B) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case (al_car(Ps) =:= B) of
            true -> xa_air_pwf_memo_sole_pred_p(al_cdr(Ps), B);
            false -> nil
        end
    end.

%% Memo-nil edges of box candidate c among its occurrences os (all occurrences: oc): `(s hn k r xr pr)` for each edge
%% argument r of block s at position k into block hn whose parameter there is a pure memo pairing the raw position pr
%% (cache mc: "h:k" -> pr), when s is r's block or its single successor, r has no other read in either, and r is dead
%% at hn (xa-air-pwf-memo-live-p). Prepended to acc; returns `(acc . mc)`.
% -spec xa_air_pwf_memo_cand(any(), any(), any(), list(), any(), any(), any(), any(), any()) -> any().
xa_air_pwf_memo_cand(C, Os, Oc, Blocks, Blkidx, Preds, Mc, Unsafe, Acc) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> al_cons(Acc, Mc);
        false ->
            Where = al_nth(2, al_car(Os)),
            S = al_nth(1, al_car(Os)),
            H = case (is_list(Where) andalso Where =/= []) of
                true -> maps:get(al_car(Where), Blkidx, nil);
                false -> nil
            end,
            Key = case (H =:= nil orelse H =:= []) of
                true -> "";
                false -> (al_str(H) ++ (":" ++ al_str(al_cdr(Where))))
            end,
            Pr = case (H =:= nil orelse H =:= []) of
                true -> -1;
                false -> case maps:is_key(Key, Mc) of
                    true -> maps:get(Key, Mc, nil);
                    false -> xa_air_pwf_memo_raw_pos(H, al_cdr(Where), Blocks, Blkidx, Unsafe)
                end
            end,
            Xop = al_nth(3, xa_air_inst_args(al_at(xa_air_blk_insts(al_at(Blocks, al_nth(2, C))), al_wrap((al_nth(3, C) + 1))))),
            Xr = case (xa_air_v_op_tag(Xop) =:= var) of
                true -> al_nth(1, Xop);
                false -> nil
            end,
            Ok = case (Pr >= 0) of
                true ->
                    case (not (Xr =:= nil orelse Xr =:= [])) of
                        true ->
                            case ((S =:= al_nth(2, C)) orelse
                                (al_pairp(maps:get(S, Preds, nil)) andalso
                                    al_truthy(xa_air_pwf_memo_sole_pred_p(maps:get(S, Preds, nil), al_nth(2, C))))) of
                                true ->
                                    case al_truthy(xa_air_pwf_memo_only_p(
                                        maps:get(al_nth(0, C), Oc, nil),
                                        al_nth(2, C),
                                        S,
                                        al_car(Where),
                                        al_cdr(Where)
                                    )) of
                                        true ->
                                            (not al_truthy(xa_air_pwf_memo_live_p(
    [H],
    al_nth(2, C),
    xa_air_pwf_memo_blks(maps:get(al_nth(0, C), Oc, nil), #{}),
    #{},
    Blocks,
    Blkidx
)));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_pwf_memo_cand(
                C,
                al_cdr(Os),
                Oc,
                Blocks,
                Blkidx,
                Preds,
                case (H =:= nil orelse H =:= []) of
                    true -> Mc;
                    false -> al_put(Mc, Key, Pr)
                end,
                Unsafe,
                case al_truthy(Ok) of
                    true -> al_cons([S, al_car(Where), al_cdr(Where), al_nth(0, C), Xr, Pr], Acc);
                    false -> Acc
                end
            )
    end.

%% Memo-nil plan over the candidates: block -> list of its edges `(s hn k r xr pr)` (xa-air-pwf-memo-cand).
% -spec xa_air_pwf_memo_plan(any(), any(), list(), any(), any(), any(), any(), any()) -> any().
xa_air_pwf_memo_plan(Cands, Oc, Blocks, Blkidx, Preds, Mc, Unsafe, Acc) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> Acc;
        false ->
            R = xa_air_pwf_memo_cand(
                al_car(Cands),
                maps:get(al_nth(0, al_car(Cands)), Oc, nil),
                Oc,
                Blocks,
                Blkidx,
                Preds,
                Mc,
                Unsafe,
                nil
            ),
            xa_air_pwf_memo_plan(
                al_cdr(Cands),
                Oc,
                Blocks,
                Blkidx,
                Preds,
                al_cdr(R),
                Unsafe,
                xa_air_pwf_memo_group(al_car(R), Acc)
            )
    end.

%% args with position k replaced by v (from position i).
% -spec xa_air_pwf_memo_set_nth(any(), integer(), any(), integer(), any()) -> any().
xa_air_pwf_memo_set_nth(Args, K, V, I, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false -> case (I =:= K) of
            true -> xa_air_pwf_memo_set_nth(al_cdr(Args), K, V, al_wrap((I + 1)), al_cons(V, Acc));
            false -> xa_air_pwf_memo_set_nth(al_cdr(Args), K, V, al_wrap((I + 1)), al_cons(al_car(Args), Acc))
        end
    end.

%% Edge arguments args into block hn with each memo-nil edge of es that matches (its box at k, its raw value at pr)
%% passing the nil constant nv at k.
xa_air_pwf_memo_rw_args(Hn, Args, Es, Nv) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Args;
        false -> case al_truthy(begin
            E = al_car(Es),
            case (al_nth(1, E) =:= Hn) of
                true ->
                    case al_truthy(xa_air_opt_licm_sink_var_is_p(al_nth(al_nth(2, E), Args), al_nth(3, E))) of
                        true ->
                            xa_air_opt_licm_sink_var_is_p(al_nth(al_nth(5, E), Args), al_nth(4, E));
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> xa_air_pwf_memo_rw_args(
                Hn,
                xa_air_pwf_memo_set_nth(Args, al_nth(2, al_car(Es)), [var, Nv], 0, nil),
                al_cdr(Es),
                Nv
            );
            false -> xa_air_pwf_memo_rw_args(Hn, Args, al_cdr(Es), Nv)
        end
    end.

%% Terminator operand op with the memo-nil edges es applied: a `blk-ref` (alone or as a `sw-arm` target) gets its
%% arguments rewritten (xa-air-pwf-memo-rw-args); any other operand is returned as is.
xa_air_pwf_memo_rw_op(Op, Es, Nv) ->
    case (xa_air_v_op_tag(Op) =:= 'blk-ref') of
        true -> ['blk-ref', al_nth(1, Op), xa_air_pwf_memo_rw_args(al_nth(1, Op), al_nth(2, Op), Es, Nv)];
        false -> case ((xa_air_v_op_tag(Op) =:= 'sw-arm') andalso (xa_air_v_op_tag(al_nth(2, Op)) =:= 'blk-ref')) of
            true -> Br = al_nth(2, Op),
            [
                'sw-arm',
                al_nth(1, Op),
                ['blk-ref', al_nth(1, Br), xa_air_pwf_memo_rw_args(al_nth(1, Br), al_nth(2, Br), Es, Nv)]
            ];
            false -> Op
        end
    end.

%% Terminator operands ops with the memo-nil edges es applied (xa-air-pwf-memo-rw-op).
xa_air_pwf_memo_rw_ops(Ops, Es, Nv, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_pwf_memo_rw_ops(
                al_cdr(Ops),
                Es,
                Nv,
                al_cons(xa_air_pwf_memo_rw_op(al_car(Ops), Es, Nv), Acc)
            )
    end.

%% Applies the memo-nil plan to blocks[b..nb): each planned block ends with a fresh `(h.const nil)` that its edges pass
%% (names from id, kept clear of valtbl). Returns the new block vector.
% -spec xa_air_pwf_memo_apply(list(), integer(), integer(), any(), any(), integer(), any()) -> any().
xa_air_pwf_memo_apply(Blocks, B, Nb, Plan, Valtbl, Id, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Es = maps:get(B, Plan, nil),
            case (Es =:= nil orelse Es =:= []) of
                true -> xa_air_pwf_memo_apply(Blocks, al_wrap((B + 1)), Nb, Plan, Valtbl, Id, al_cons(Blk, Acc));
                false ->
                    Fr = xa_air_opt_fresh_var("kn_", Id, Valtbl),
                    Insts = xa_air_blk_insts(Blk),
                    Term = xa_air_blk_term(Blk),
                    Nc = xa_air_mk_inst([[al_car(Fr), "val"]], "h.const", [['imm-nil']], [["tag", 7]], nil, nil),
                    Ninsts = xa_air_list_to_vec(xa_append_fast(xa_air_opt_licm_vec_to_list(Insts, al_wrap((al_len(Insts) - 1)), nil), [Nc])),
                    Nterm = xa_air_mk_term(
                        xa_air_term_op(Term),
                        xa_air_pwf_memo_rw_ops(xa_air_term_args(Term), Es, al_car(Fr), nil),
                        xa_air_term_src(Term),
                        xa_air_term_attrs(Term)
                    ),
                    xa_air_pwf_memo_apply(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Plan,
                        Valtbl,
                        al_cdr(Fr),
                        al_cons(xa_air_mk_blk(
                            xa_air_blk_id(Blk),
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            Ninsts,
                            Nterm,
                            xa_air_blk_attrs(Blk)
                        ), Acc)
                    )
            end
    end.

%% Blocks with the memo-nil edges of the candidates applied (see the section header), or blocks itself; no re-boxing
%% site may sit in a block of the set unsafe (xa-air-pwf-gc-unsafe).
% -spec xa_air_pwf_memo_run(list(), integer(), any(), any(), any(), any()) -> any().
xa_air_pwf_memo_run(Blocks, Nb, Cands, Blkidx, Valtbl, Unsafe) ->
    Oc = xa_air_pwf_memo_occ(Blocks, 0, Nb, xa_air_sroa_defs_dsts(Cands, #{}), nil),
    Plan = xa_air_pwf_memo_plan(
        Cands,
        Oc,
        Blocks,
        Blkidx,
        al_nth(0, xa_air_opt_blks_pri(Blocks, Blkidx)),
        #{},
        Unsafe,
        #{}
    ),
    case (al_len(Plan) =:= 0) of
        true -> Blocks;
        false -> xa_air_pwf_memo_apply(Blocks, 0, Nb, Plan, Valtbl, 0, nil)
    end.

%% True when a value of type ty is raw bits that a moving GC does not update: anything but `val` (rooted), `b1` and
%% `ptr` (which never crosses a block, rule P1).
xa_air_pwf_gc_raw_ty_p(Ty) ->
    S = al_str(Ty),
    (not ((S =:= "val") orelse (S =:= "b1") orelse (S =:= "ptr"))).

%% True when an operand is an immediate within the low 3 tag bits (0..7).
xa_air_pwf_gc_low_imm_p(Op) ->
    ((xa_air_v_op_tag(Op) =:= 'imm-i') andalso
        is_number(xa_air_v_op_arg1(Op)) andalso
        (xa_air_v_op_arg1(Op) >= 0) andalso
        (xa_air_v_op_arg1(Op) =< 7)).

%% True when instruction ins (opcode opstr) yields pointer bits: `l.val.bits` of a `val` not proven a non-pointer (by
%% its facts in valtbl or a definition in the set np), `l.ptr.to.i64`, the heap pointer or limit, or any other non-load
%% instruction with a tainted operand (set tm), except `(l.and w m)` with 0 <= m <= 7: an object moves to another
%% 8-aligned address, so its tag bits stay.
xa_air_pwf_gc_taints_p(Ins, Opstr, Tm, Np, Valtbl) ->
    Args = xa_air_inst_args(Ins),
    case (Opstr =:= "l.val.bits") of
        true -> A = case (is_list(Args) andalso Args =/= []) of
            true -> al_car(Args);
            false -> nil
        end,
        ((xa_air_v_op_tag(A) =:= var) andalso
            (not maps:is_key(xa_air_v_op_arg1(A), Np)) andalso
            (not al_truthy(xa_air_opt_licm_nonptr_facts_p(xa_air_opt_licm_facts_of(xa_air_v_op_arg1(A), Valtbl)))));
        false -> case ((Opstr =:= "l.ptr.to.i64") orelse (Opstr =:= "l.hp.get") orelse (Opstr =:= "l.hl.get")) of
            true -> true;
            false -> case (al_truthy(string_eq_at(Opstr, 0, "l.load")) orelse (Opstr =:= "l.tc.load")) of
                true -> nil;
                false -> case ((Opstr =:= "l.and") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    al_pairp(al_cdr(Args)) andalso
                    (al_truthy(xa_air_pwf_gc_low_imm_p(al_car(Args))) orelse
                        al_truthy(xa_air_pwf_gc_low_imm_p(al_nth(1, Args))))) of
                    true -> nil;
                    false -> xa_air_l_r1w_any_tainted_p(Args, Tm)
                end
            end
        end
    end.

%% tm with every raw-typed destination of ds added.
xa_air_pwf_gc_taint_dsts(Ds, Tm) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Tm;
        false -> case al_truthy(xa_air_pwf_gc_raw_ty_p(xa_air_v_param_type(al_car(Ds)))) of
            true -> xa_air_pwf_gc_taint_dsts(al_cdr(Ds), al_put(Tm, xa_air_v_dst_name(al_car(Ds)), true));
            false -> xa_air_pwf_gc_taint_dsts(al_cdr(Ds), Tm)
        end
    end.

%% Taint of the instructions insts[i..n) (see xa-air-pwf-gc-taints-p), added to tm.
% -spec xa_air_pwf_gc_taint_insts(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_pwf_gc_taint_insts(Insts, I, N, Tm, Np, Valtbl) ->
    case (I >= N) of
        true -> Tm;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            xa_air_pwf_gc_taint_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case ((is_list(Ds) andalso Ds =/= []) andalso
                    al_truthy(xa_air_pwf_gc_taints_p(Ins, xa_air_opt_licm_opstr(xa_air_inst_op(Ins)), Tm, Np, Valtbl))) of
                    true -> xa_air_pwf_gc_taint_dsts(Ds, Tm);
                    false -> Tm
                end,
                Np,
                Valtbl
            )
    end.

%% tm with each raw-typed parameter of ps added whose edge argument (args, in order) is tainted.
xa_air_pwf_gc_taint_params(Ps, Args, Tm) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> Tm;
        false -> case (al_truthy(xa_air_pwf_gc_raw_ty_p(xa_air_v_param_type(al_car(Ps)))) andalso
            al_truthy(xa_air_l_r1w_tainted_op_p(al_car(Args), Tm))) of
            true -> xa_air_pwf_gc_taint_params(
                al_cdr(Ps),
                al_cdr(Args),
                al_put(Tm, xa_air_v_param_name(al_car(Ps)), true)
            );
            false -> xa_air_pwf_gc_taint_params(al_cdr(Ps), al_cdr(Args), Tm)
        end
    end.

%% Taint of the block parameters fed by the edges among terminator operands ops (`blk-ref` and `sw-arm` targets).
% -spec xa_air_pwf_gc_taint_edges(any(), any(), list(), any()) -> any().
xa_air_pwf_gc_taint_edges(Ops, Tm, Blocks, Blkidx) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Tm;
        false ->
            Op = al_car(Ops),
            case (xa_air_v_op_tag(Op) =:= 'blk-ref') of
                true -> Bi = maps:get(al_nth(1, Op), Blkidx, nil),
                xa_air_pwf_gc_taint_edges(
                    al_cdr(Ops),
                    case (Bi =:= nil orelse Bi =:= []) of
                        true -> Tm;
                        false -> xa_air_pwf_gc_taint_params(xa_air_blk_params(al_at(Blocks, Bi)), al_nth(2, Op), Tm)
                    end,
                    Blocks,
                    Blkidx
                );
                false -> case (xa_air_v_op_tag(Op) =:= 'sw-arm') of
                    true -> xa_air_pwf_gc_taint_edges(al_cons(al_nth(2, Op), al_cdr(Ops)), Tm, Blocks, Blkidx);
                    false -> xa_air_pwf_gc_taint_edges(al_cdr(Ops), Tm, Blocks, Blkidx)
                end
            end
    end.

%% Set of the `val`s that non-pointer instructions (xa-air-opt-licm-nonptr-def-p) define in insts[i..n), added to acc.
% -spec xa_air_pwf_gc_np_insts(list(), integer(), integer(), any()) -> any().
xa_air_pwf_gc_np_insts(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_opt_licm_sink_dst(Ins),
            xa_air_pwf_gc_np_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case ((not (Ds =:= nil orelse Ds =:= [])) andalso
                    al_truthy(xa_air_opt_licm_nonptr_def_p(xa_air_opt_licm_opstr(xa_air_inst_op(Ins)), xa_air_inst_args(Ins)))) of
                    true -> al_put(Acc, xa_air_v_dst_name(Ds), true);
                    false -> Acc
                end
            )
    end.

%% xa-air-pwf-gc-np-insts over blocks[b..nb).
% -spec xa_air_pwf_gc_np_blks(list(), integer(), integer(), any()) -> any().
xa_air_pwf_gc_np_blks(Blocks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_pwf_gc_np_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_pwf_gc_np_insts(Insts, 0, al_len(Insts), Acc)
            )
    end.

%% One taint round over blocks[b..nb): instructions in order, then the edges into block parameters.
% -spec xa_air_pwf_gc_taint_blks(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_pwf_gc_taint_blks(Blocks, B, Nb, Tm, Np, Valtbl, Blkidx) ->
    case (B >= Nb) of
        true -> Tm;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Tm1 = xa_air_pwf_gc_taint_insts(Insts, 0, al_len(Insts), Tm, Np, Valtbl),
            Term = xa_air_blk_term(Blk),
            xa_air_pwf_gc_taint_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                case (Term =:= nil orelse Term =:= []) of
                    true -> Tm1;
                    false -> xa_air_pwf_gc_taint_edges(xa_air_term_args(Term), Tm1, Blocks, Blkidx)
                end,
                Np,
                Valtbl,
                Blkidx
            )
    end.

%% Taint set of a function: the raw values that may hold moving-GC pointer bits, a fixpoint of
%% xa-air-pwf-gc-taint-blks (the set only grows); np is xa-air-pwf-gc-np-blks of the whole function.
% -spec xa_air_pwf_gc_taint(list(), integer(), any(), any(), any(), any()) -> any().
xa_air_pwf_gc_taint(Blocks, Nb, Np, Valtbl, Blkidx, Tm) ->
    Tm1 = xa_air_pwf_gc_taint_blks(Blocks, 0, Nb, Tm, Np, Valtbl, Blkidx),
    case (al_len(Tm1) =:= al_len(Tm)) of
        true -> Tm1;
        false -> xa_air_pwf_gc_taint(Blocks, Nb, Np, Valtbl, Blkidx, Tm1)
    end.

%% Tainted operands among ops (edge arguments included) that the set def does not hold, added to the set acc.
xa_air_pwf_gc_exposed_ops(Ops, Tm, Def, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            Op = al_car(Ops),
            case (not (is_list(Op) andalso Op =/= [])) of
                true -> xa_air_pwf_gc_exposed_ops(al_cdr(Ops), Tm, Def, Acc);
                false -> case (al_car(Op) =:= var) of
                    true -> xa_air_pwf_gc_exposed_ops(
                        al_cdr(Ops),
                        Tm,
                        Def,
                        case (maps:is_key(al_nth(1, Op), Tm) andalso (not maps:is_key(al_nth(1, Op), Def))) of
                            true -> al_put(Acc, al_nth(1, Op), true);
                            false -> Acc
                        end
                    );
                    false -> case (al_car(Op) =:= 'blk-ref') of
                        true -> xa_air_pwf_gc_exposed_ops(xa_rev_prepend(al_nth(2, Op), al_cdr(Ops)), Tm, Def, Acc);
                        false -> case (al_car(Op) =:= 'sw-arm') of
                            true -> xa_air_pwf_gc_exposed_ops(al_cons(al_nth(2, Op), al_cdr(Ops)), Tm, Def, Acc);
                            false -> xa_air_pwf_gc_exposed_ops(al_cdr(Ops), Tm, Def, Acc)
                        end
                    end
                end
            end
    end.

%% Set of the destination names of ds added to acc.
xa_air_pwf_gc_def_dsts(Ds, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Acc;
        false -> xa_air_pwf_gc_def_dsts(al_cdr(Ds), al_put(Acc, xa_air_v_dst_name(al_car(Ds)), true))
    end.

%% `(ub . db)` of a block from insts[i..n) and its terminator term: ub the tainted values it reads before any
%% definition in the block (its parameters count as read), db the names its instructions define.
% -spec xa_air_pwf_gc_ubdb(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_pwf_gc_ubdb(Insts, I, N, Term, Tm, Ub, Db) ->
    case (I >= N) of
        true ->
            al_cons(case (Term =:= nil orelse Term =:= []) of
    true -> Ub;
    false -> xa_air_pwf_gc_exposed_ops(xa_air_term_args(Term), Tm, Db, Ub)
end, Db);
        false ->
            Ins = al_at(Insts, I),
            xa_air_pwf_gc_ubdb(
                Insts,
                al_wrap((I + 1)),
                N,
                Term,
                Tm,
                xa_air_pwf_gc_exposed_ops(xa_air_inst_args(Ins), Tm, Db, Ub),
                xa_air_pwf_gc_def_dsts(xa_air_inst_dsts(Ins), Db)
            )
    end.

%% Union of the live-in sets lin of the blocks of the successor list ss, added to acc.
xa_air_pwf_gc_out(Ss, Lin, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Acc;
        false ->
            S = maps:get(al_car(Ss), Lin, nil),
            xa_air_pwf_gc_out(
                al_cdr(Ss),
                Lin,
                case (S =:= nil orelse S =:= []) of
                    true -> Acc;
                    false -> xa_air_opt_licm_optional_loop(maps:keys(S), #{}, Acc)
                end
            )
    end.

%% Tainted values live at the top of block b, after its parameters: ub(b) and the values live out of b that b does
%% not define (ubdm: block -> `(ub . db)`, lin: block -> live-in set).
% -spec xa_air_pwf_gc_top(integer(), list(), any(), any(), any()) -> any().
xa_air_pwf_gc_top(B, Blocks, Blkidx, Ubdm, Lin) ->
    Ud = maps:get(B, Ubdm, nil),
    xa_air_opt_licm_optional_loop(
        maps:keys(xa_air_pwf_gc_out(xa_air_opt_blk_succs_opt(al_at(Blocks, B), Blkidx, nil), Lin, #{})),
        al_cdr(Ud),
        al_car(Ud)
    ).

%% One backward liveness round over the block list ord; returns `(lin . changed)`. A block's live-in set is its top
%% set (xa-air-pwf-gc-top) without its own parameters; the sets only grow.
% -spec xa_air_pwf_gc_live_round(any(), list(), any(), any(), any(), any()) -> any().
xa_air_pwf_gc_live_round(Ord, Blocks, Blkidx, Ubdm, Lin, Changed) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> al_cons(Lin, Changed);
        false ->
            B = al_car(Ord),
            Top = xa_air_pwf_gc_top(B, Blocks, Blkidx, Ubdm, Lin),
            In = xa_air_opt_licm_optional_loop(
                maps:keys(Top),
                xa_be_leaf_nnz_pmap(xa_air_blk_params(al_at(Blocks, B)), #{}),
                #{}
            ),
            Old = maps:get(B, Lin, nil),
            case (al_len(In) > case (Old =:= nil orelse Old =:= []) of
                true -> 0;
                false -> al_len(Old)
            end) of
                true -> xa_air_pwf_gc_live_round(al_cdr(Ord), Blocks, Blkidx, Ubdm, al_put(Lin, B, In), true);
                false -> xa_air_pwf_gc_live_round(al_cdr(Ord), Blocks, Blkidx, Ubdm, Lin, Changed)
            end
    end.

%% Fixpoint of xa-air-pwf-gc-live-round.
% -spec xa_air_pwf_gc_live_fix(any(), list(), any(), any(), any()) -> any().
xa_air_pwf_gc_live_fix(Ord, Blocks, Blkidx, Ubdm, Lin) ->
    R = xa_air_pwf_gc_live_round(Ord, Blocks, Blkidx, Ubdm, Lin, nil),
    case al_truthy(al_cdr(R)) of
        true -> xa_air_pwf_gc_live_fix(Ord, Blocks, Blkidx, Ubdm, al_car(R));
        false -> al_car(R)
    end.

%% Block -> `(ub . db)` map (xa-air-pwf-gc-ubdb) of the blocks of the list ord.
% -spec xa_air_pwf_gc_ubdm(any(), list(), any(), any()) -> any().
xa_air_pwf_gc_ubdm(Ord, Blocks, Tm, Acc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, al_car(Ord)),
            Insts = xa_air_blk_insts(Blk),
            xa_air_pwf_gc_ubdm(
                al_cdr(Ord),
                Blocks,
                Tm,
                al_put(Acc, al_car(Ord), xa_air_pwf_gc_ubdb(Insts, 0, al_len(Insts), xa_air_blk_term(Blk), Tm, #{}, #{}))
            )
    end.

%% Set of the blocks of ord whose top (xa-air-pwf-gc-top) holds a live tainted value, added to acc.
% -spec xa_air_pwf_gc_unsafe_set(any(), list(), any(), any(), any(), any()) -> any().
xa_air_pwf_gc_unsafe_set(Ord, Blocks, Blkidx, Ubdm, Lin, Acc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> Acc;
        false ->
            xa_air_pwf_gc_unsafe_set(
                al_cdr(Ord),
                Blocks,
                Blkidx,
                Ubdm,
                Lin,
                case (al_len(xa_air_pwf_gc_top(al_car(Ord), Blocks, Blkidx, Ubdm, Lin)) > 0) of
                    true -> al_put(Acc, al_car(Ord), true);
                    false -> Acc
                end
            )
    end.

%% Blocks where a new allocation at the top would be a safepoint crossed by raw pointer bits (taint set tm): after a
%% moving GC there, such a value would still hold the object's old address. rpo is the reachable block order.
% -spec xa_air_pwf_gc_unsafe(any(), list(), any(), any()) -> any().
xa_air_pwf_gc_unsafe(Rpo, Blocks, Blkidx, Tm) ->
    Ord = lists:reverse(Rpo),
    Ubdm = xa_air_pwf_gc_ubdm(Ord, Blocks, Tm, #{}),
    xa_air_pwf_gc_unsafe_set(
        Ord,
        Blocks,
        Blkidx,
        Ubdm,
        xa_air_pwf_gc_live_fix(Ord, Blocks, Blkidx, Ubdm, #{}),
        #{}
    ).

%% Wrapping-safe signed 64-bit interval addition or subtraction of two known intervals `(lo . hi)`, else nil.
%% Pre-checks all bounds against `[-2^63, 2^63-1]` before adding/subtracting and enforces `lo <= hi`.
xa_air_opt_l_dp_srng_binop(SubP, Ra, Rb) ->
    case ((Ra =:= nil orelse Ra =:= []) orelse
        (Rb =:= nil orelse Rb =:= []) orelse
        al_null(al_car(Ra)) orelse
        al_null(al_cdr(Ra)) orelse
        al_null(al_car(Rb)) orelse
        al_null(al_cdr(Rb))) of
        true -> nil;
        false ->
            Alo = al_car(Ra),
            Ahi = al_cdr(Ra),
            Blo = al_car(Rb),
            Bhi = al_cdr(Rb),
            case (not (al_truthy(xa_air_opt_kb_word_p(Alo)) andalso
                al_truthy(xa_air_opt_kb_word_p(Ahi)) andalso
                (Alo =< Ahi) andalso
                al_truthy(xa_air_opt_kb_word_p(Blo)) andalso
                al_truthy(xa_air_opt_kb_word_p(Bhi)) andalso
                (Blo =< Bhi))) of
                true -> nil;
                false -> case al_truthy(SubP) of
                    true -> case (((Bhi =< 0) orelse (Alo >= (-9223372036854775808 + Bhi))) andalso
                        ((Blo >= 0) orelse (Ahi =< (9223372036854775807 + Blo)))) of
                        true ->
                            Lo = (Alo - Bhi),
                            Hi = (Ahi - Blo),
                            case ((Lo =< Hi) andalso (Lo >= -9223372036854775808) andalso (Hi =< 9223372036854775807)) of
                                true -> al_cons(Lo, Hi);
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case (((Blo >= 0) orelse (Alo >= (-9223372036854775808 - Blo))) andalso
                        ((Bhi =< 0) orelse (Ahi =< (9223372036854775807 - Bhi)))) of
                        true -> Lo_1 = (Alo + Blo),
                        Hi_1 = (Ahi + Bhi),
                        case ((Lo_1 =< Hi_1) andalso (Lo_1 >= -9223372036854775808) andalso (Hi_1 =< 9223372036854775807)) of
                            true -> al_cons(Lo_1, Hi_1);
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% Binds `i64` block parameter names in `params` to their edge argument intervals evaluated under `srng0`.
xa_air_opt_l_dp_bind_params(Params, Eargs, Srng0, Srng) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Eargs =:= nil orelse Eargs =:= [])) of
        true -> Srng;
        false ->
            P = al_car(Params),
            Pn = xa_air_v_param_name(P),
            Ty = al_str(xa_air_v_param_type(P)),
            R = case (Ty =:= "i64") of
                true -> xa_air_opt_l_dp_op_srng(al_car(Eargs), Srng0);
                false -> nil
            end,
            S1 = case (R =:= nil orelse R =:= []) of
                true ->
                    case maps:is_key(Pn, Srng) of
                        true -> maps:remove(Pn, Srng);
                        false -> Srng
                    end;
                false -> al_put(Srng, Pn, R)
            end,
            xa_air_opt_l_dp_bind_params(al_cdr(Params), al_cdr(Eargs), Srng0, S1)
    end.

%% Computes the interval hull of two `(lo . hi)` intervals (nil = unbounded endpoint or top).
% local
xa_air_opt_l_dp_rng_hull(R1, R2) ->
    case ((R1 =:= nil orelse R1 =:= []) orelse (R2 =:= nil orelse R2 =:= [])) of
        true -> nil;
        false ->
            L1 = al_car(R1),
            H1 = al_cdr(R1),
            L2 = al_car(R2),
            H2 = al_cdr(R2),
            Lo = case ((L1 =:= nil orelse L1 =:= []) orelse (L2 =:= nil orelse L2 =:= [])) of
                true -> nil;
                false -> case (L1 < L2) of
                    true -> L1;
                    false -> L2
                end
            end,
            Hi = case ((H1 =:= nil orelse H1 =:= []) orelse (H2 =:= nil orelse H2 =:= [])) of
                true -> nil;
                false -> case (H1 > H2) of
                    true -> H1;
                    false -> H2
                end
            end,
            case ((Lo =:= nil orelse Lo =:= []) andalso (Hi =:= nil orelse Hi =:= [])) of
                true -> nil;
                false -> al_cons(Lo, Hi)
            end
    end.

%% Tail-recursive key walk joining two `srng` interval maps into their sound intersection hull.
% local
xa_air_opt_l_dp_srng_join_loop(Ks, S1, S2, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            H = case maps:is_key(K, S2) of
                true -> xa_air_opt_l_dp_rng_hull(maps:get(K, S1, nil), maps:get(K, S2, nil));
                false -> nil
            end,
            xa_air_opt_l_dp_srng_join_loop(
                al_cdr(Ks),
                S1,
                S2,
                case (H =:= nil orelse H =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, K, H)
                end
            )
    end.

%% Sound interval-map join across two predecessor CFG edges.
% local
xa_air_opt_l_dp_srng_join(S1, S2) ->
    case (S1 =:= S2) of
        true -> S1;
        false -> case ((al_len(S1) =:= 0) orelse (al_len(S2) =:= 0)) of
            true -> #{};
            false -> case (al_len(S1) =< al_len(S2)) of
                true -> xa_air_opt_l_dp_srng_join_loop(maps:keys(S1), S1, S2, #{});
                false -> xa_air_opt_l_dp_srng_join_loop(maps:keys(S2), S2, S1, #{})
            end
        end
    end.

%% Collects all backedge predecessors of `tid` (predecessors other than `from-b`).
xa_air_opt_l_dp_back_preds(Ps, FromB, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> case (al_car(Ps) =:= FromB) of
            true -> xa_air_opt_l_dp_back_preds(al_cdr(Ps), FromB, Acc);
            false -> xa_air_opt_l_dp_back_preds(al_cdr(Ps), FromB, al_cons(al_car(Ps), Acc))
        end
    end.

%% True when `blk` has only `jump`/`br`/`ret`/`trap`/`unreachable` terminators and zero `h.case`/`h.catch.enter` ops.
% local
xa_air_opt_l_dp_loop_blk_ok_p(Blk) ->
    Tm = xa_air_blk_term(Blk),
    Top = case (Tm =:= nil orelse Tm =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Tm))
    end,
    case ((Top =:= "jump") orelse
        (Top =:= "br") orelse
        (Top =:= "ret") orelse
        (Top =:= "trap") orelse
        (Top =:= "unreachable")) of
        true ->
            xa_air_opt_su_no_abn_insts_p(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)));
        false -> nil
    end.

%% Backward BFS from backedge predecessors `wl` to collect a bounded natural loop body (<= 32 blocks) dominated by `tid`.
% local
xa_air_opt_l_dp_collect_bfs(Wl, Tid, PredsM, Idom, Blocks, RpoPos, Body) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Body;
        false ->
            B = al_car(Wl),
            case maps:is_key(B, Body) of
                true -> xa_air_opt_l_dp_collect_bfs(al_cdr(Wl), Tid, PredsM, Idom, Blocks, RpoPos, Body);
                false -> case ((al_len(Body) >= 32) orelse
                    al_null(xa_air_opt_rn_get(RpoPos, B)) orelse
                    (not al_truthy(xa_air_v_dom_p(Tid, B, Idom))) orelse
                    (not al_truthy(xa_air_opt_l_dp_loop_blk_ok_p(al_at(Blocks, B))))) of
                    true -> nil;
                    false -> Ps = case (B =:= Tid) of
                        true -> nil;
                        false -> maps:get(B, PredsM, nil)
                    end,
                    xa_air_opt_l_dp_collect_bfs(
                        (Ps ++ al_cdr(Wl)),
                        Tid,
                        PredsM,
                        Idom,
                        Blocks,
                        RpoPos,
                        al_put(Body, B, true)
                    )
                end
            end
    end.

%% Inserts block id `b` into ascending `rpo-pos`-sorted list `xs`.
% local
xa_air_opt_l_dp_ins_rpo(B, Xs, RpoPos, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(al_cons(B, Acc));
        false ->
            Rb = xa_air_opt_rn_get(RpoPos, B),
            Rx = xa_air_opt_rn_get(RpoPos, al_car(Xs)),
            case ((not (Rb =:= nil orelse Rb =:= [])) andalso
                (not (Rx =:= nil orelse Rx =:= [])) andalso
                (Rb < Rx)) of
                true -> xa_rev_prepend(Acc, al_cons(B, Xs));
                false -> xa_air_opt_l_dp_ins_rpo(B, al_cdr(Xs), RpoPos, al_cons(al_car(Xs), Acc))
            end
    end.

%% Sorts block IDs `ks` in ascending RPO rank order.
% local
xa_air_opt_l_dp_sort_rpo(Ks, RpoPos, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> xa_air_opt_l_dp_sort_rpo(al_cdr(Ks), RpoPos, xa_air_opt_l_dp_ins_rpo(al_car(Ks), Acc, RpoPos, nil))
    end.

%% Returns the sole `blk-ref` to `tname` in block `bid`'s `jump`/`br` terminator, or nil if absent or ambiguous.
% local
xa_air_opt_l_dp_sole_bref(Bid, Tname, Blocks) ->
    Tm = xa_air_blk_term(al_at(Blocks, Bid)),
    Op = case (Tm =:= nil orelse Tm =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Tm))
    end,
    Args = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm)
    end,
    case ((Op =:= "jump") andalso
        (is_list(Args) andalso Args =/= []) andalso
        (xa_air_v_op_tag(al_car(Args)) =:= 'blk-ref') andalso
        (xa_air_v_op_arg1(al_car(Args)) =:= Tname)) of
        true -> al_car(Args);
        false -> case ((Op =:= "br") andalso
            (is_list(Args) andalso Args =/= []) andalso
            al_pairp(al_cdr(Args)) andalso
            al_pairp(al_cdr(al_cdr(Args)))) of
            true -> T1 = al_nth(1, Args),
            F1 = al_nth(2, Args),
            Mt = ((xa_air_v_op_tag(T1) =:= 'blk-ref') andalso (xa_air_v_op_arg1(T1) =:= Tname)),
            Mf = ((xa_air_v_op_tag(F1) =:= 'blk-ref') andalso (xa_air_v_op_arg1(F1) =:= Tname)),
            case (al_truthy(Mt) andalso (not al_truthy(Mf))) of
                true -> T1;
                false -> case (al_truthy(Mf) andalso (not al_truthy(Mt))) of
                    true -> F1;
                    false -> nil
                end
            end;
            false -> nil
        end
    end.

%% Finds the defining `(op a b)` comparison for SSA name `cname` in `blk` (or fallback `cmp-m`), else nil.
% local
% -spec xa_air_opt_l_dp_find_cmp_loop(list(), integer(), any()) -> any().
xa_air_opt_l_dp_find_cmp_loop(Insts, I, Cname) ->
    case (I < 0) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_air_v_dst_name(al_car(Ds)) =:= Cname)) of
                true ->
                    Op = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    case (al_truthy(xa_air_opt_l_cmp_op_p(Op)) andalso
                        (is_list(As) andalso As =/= []) andalso
                        al_pairp(al_cdr(As))) of
                        true -> [Op, al_car(As), al_nth(1, As)];
                        false -> nil
                    end;
                false -> xa_air_opt_l_dp_find_cmp_loop(Insts, al_wrap((I - 1)), Cname)
            end
    end.

%% Returns constant step `K > 0` (<= 1048576) if `arg` is `(l.add p K)` defined in `blk`, else nil.
% local
% -spec xa_air_opt_l_dp_find_step_loop(list(), integer(), any(), any()) -> any().
xa_air_opt_l_dp_find_step_loop(Insts, I, Vn, Pn) ->
    case (I < 0) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_air_v_dst_name(al_car(Ds)) =:= Vn)) of
                true ->
                    Op = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    case ((Op =:= "l.add") andalso (is_list(As) andalso As =/= []) andalso al_pairp(al_cdr(As))) of
                        true ->
                            A = al_car(As),
                            B = al_nth(1, As),
                            case ((xa_air_v_op_tag(A) =:= var) andalso
                                (xa_air_v_op_arg1(A) =:= Pn) andalso
                                (xa_air_v_op_tag(B) =:= 'imm-i') andalso
                                is_number(xa_air_v_op_arg1(B)) andalso
                                (not is_float(xa_air_v_op_arg1(B))) andalso
                                (xa_air_v_op_arg1(B) > 0) andalso
                                (xa_air_v_op_arg1(B) =< 1048576)) of
                                true -> xa_air_v_op_arg1(B);
                                false -> case ((xa_air_v_op_tag(B) =:= var) andalso
                                    (xa_air_v_op_arg1(B) =:= Pn) andalso
                                    (xa_air_v_op_tag(A) =:= 'imm-i') andalso
                                    is_number(xa_air_v_op_arg1(A)) andalso
                                    (not is_float(xa_air_v_op_arg1(A))) andalso
                                    (xa_air_v_op_arg1(A) > 0) andalso
                                    (xa_air_v_op_arg1(A) =< 1048576)) of
                                    true -> xa_air_v_op_arg1(A);
                                    false -> nil
                                end
                            end;
                        false -> nil
                    end;
                false -> xa_air_opt_l_dp_find_step_loop(Insts, al_wrap((I - 1)), Vn, Pn)
            end
    end.

%% Derives a candidate upper bound for `pn` on backedge `bp -> tid` (from `bp`'s own branch guard or `tid`'s header guard).
% local
xa_air_opt_l_dp_be_cand_hi(Bp, Tid, Tname, Pn, K, BodySet, BaseSrng, CmpM, Blocks, Blkidx, Valtbl) ->
    Bblk = al_at(Blocks, Bp),
    Tm = xa_air_blk_term(Bblk),
    Top = case (Tm =:= nil orelse Tm =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Tm))
    end,
    Targs = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm)
    end,
    Bref = xa_air_opt_l_dp_sole_bref(Bp, Tname, Blocks),
    Ea = case (Bref =:= nil orelse Bref =:= []) of
        true -> nil;
        false -> xa_air_v_op_arg2(Bref)
    end,
    Ba = case ((is_list(Ea) andalso Ea =/= []) andalso (K < xa_list_len(Ea))) of
        true -> al_nth(K, Ea);
        false -> nil
    end,
    Bav = case ((not (Ba =:= nil orelse Ba =:= [])) andalso (xa_air_v_op_tag(Ba) =:= var)) of
        true -> xa_air_v_op_arg1(Ba);
        false -> nil
    end,
    Bi = xa_air_blk_insts(Bblk),
    case (Bav =:= nil orelse Bav =:= []) of
        true -> nil;
        false -> case ((Top =:= "br") andalso (xa_air_v_op_tag(al_car(Targs)) =:= var)) of
            true -> Cn = xa_air_v_op_arg1(al_car(Targs)),
            Ci0 = xa_air_opt_l_dp_find_cmp_loop(Bi, al_wrap((al_len(Bi) - 1)), Cn),
            Ci = case (Ci0 =:= nil orelse Ci0 =:= []) of
                true -> maps:get(Cn, CmpM, nil);
                false -> Ci0
            end,
            Pol = (xa_air_v_op_arg1(al_nth(1, Targs)) =:= Tname),
            Sr1 = case (is_list(Ci) andalso Ci =/= []) of
                true -> xa_air_opt_l_dp_srng_edge(Ci, Pol, Valtbl, BaseSrng);
                false -> nil
            end,
            R = case (Sr1 =:= nil orelse Sr1 =:= []) of
                true -> nil;
                false -> maps:get(Bav, Sr1, nil)
            end,
            case ((is_list(R) andalso R =/= []) andalso (not al_null(al_cdr(R)))) of
                true -> al_cdr(R);
                false -> nil
            end;
            false -> Step = xa_air_opt_l_dp_find_step_loop(Bi, al_wrap((al_len(Bi) - 1)), Bav, Pn),
            Hblk = al_at(Blocks, Tid),
            Htm = xa_air_blk_term(Hblk),
            Htargs = case ((not (Htm =:= nil orelse Htm =:= [])) andalso (al_str(xa_air_term_op(Htm)) =:= "br")) of
                true -> xa_air_term_args(Htm);
                false -> nil
            end,
            case ((Step =:= nil orelse Step =:= []) orelse
                (Htargs =:= nil orelse Htargs =:= []) orelse
                (not (xa_air_v_op_tag(al_car(Htargs)) =:= var))) of
                true -> nil;
                false ->
                    Hcn = xa_air_v_op_arg1(al_car(Htargs)),
                    Hi = xa_air_blk_insts(Hblk),
                    Hci0 = xa_air_opt_l_dp_find_cmp_loop(Hi, al_wrap((al_len(Hi) - 1)), Hcn),
                    Hci = case (Hci0 =:= nil orelse Hci0 =:= []) of
                        true -> maps:get(Hcn, CmpM, nil);
                        false -> Hci0
                    end,
                    Tid1 = maps:get(xa_air_v_op_arg1(al_nth(1, Htargs)), Blkidx, nil),
                    Fid1 = maps:get(xa_air_v_op_arg1(al_nth(2, Htargs)), Blkidx, nil),
                    InT = ((not (Tid1 =:= nil orelse Tid1 =:= [])) andalso maps:is_key(Tid1, BodySet)),
                    InF = ((not (Fid1 =:= nil orelse Fid1 =:= [])) andalso maps:is_key(Fid1, BodySet)),
                    case ((Hci =:= nil orelse Hci =:= []) orelse (InT =:= InF)) of
                        true -> nil;
                        false ->
                            Sr1_1 = xa_air_opt_l_dp_srng_edge(Hci, InT, Valtbl, BaseSrng),
                            R_1 = maps:get(Pn, Sr1_1, nil),
                            case ((is_list(R_1) andalso R_1 =/= []) andalso
                                (not al_null(al_cdr(R_1))) andalso
                                (al_cdr(R_1) =< (4611686018427387903 - Step))) of
                                true -> (al_cdr(R_1) + Step);
                                false -> nil
                            end
                    end
            end
        end
    end.

%% Computes the max candidate upper bound across all backedges `bps` for param `pn` (nil if any backedge has none).
% local
xa_air_opt_l_dp_all_be_hi(Bps, Tid, Tname, Pn, K, BodySet, BaseSrng, CmpM, Blocks, Blkidx, Valtbl, Cur) ->
    case (Bps =:= nil orelse Bps =:= []) of
        true -> Cur;
        false ->
            H = xa_air_opt_l_dp_be_cand_hi(
                al_car(Bps),
                Tid,
                Tname,
                Pn,
                K,
                BodySet,
                BaseSrng,
                CmpM,
                Blocks,
                Blkidx,
                Valtbl
            ),
            case ((H =:= nil orelse H =:= []) orelse (H > 4611686018427387903)) of
                true -> nil;
                false ->
                    xa_air_opt_l_dp_all_be_hi(
                        al_cdr(Bps),
                        Tid,
                        Tname,
                        Pn,
                        K,
                        BodySet,
                        BaseSrng,
                        CmpM,
                        Blocks,
                        Blkidx,
                        Valtbl,
                        case (H > Cur) of
                            true -> H;
                            false -> Cur
                        end
                    )
            end
    end.

%% Builds candidate `(elo . H)` intervals for `i64` loop params of `tid` with non-negative entry bounds.
% local
% -spec xa_air_opt_l_dp_cand_params(any(), any(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_dp_cand_params(Params, Eargs, K, Tid, Tname, Bps, BodySet, BaseSrng, CmpM, Blocks, Blkidx, Valtbl, Acc) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Eargs =:= nil orelse Eargs =:= [])) of
        true -> Acc;
        false ->
            P = al_car(Params),
            Pn = xa_air_v_param_name(P),
            Ty = al_str(xa_air_v_param_type(P)),
            Er = case (Ty =:= "i64") of
                true -> xa_air_opt_l_dp_op_srng(al_car(Eargs), BaseSrng);
                false -> nil
            end,
            H = case ((is_list(Er) andalso Er =/= []) andalso
                (not al_null(al_car(Er))) andalso
                (al_car(Er) >= 0) andalso
                (not al_null(al_cdr(Er))) andalso
                (al_cdr(Er) =< 4611686018427387903)) of
                true ->
                    xa_air_opt_l_dp_all_be_hi(
                        Bps,
                        Tid,
                        Tname,
                        Pn,
                        K,
                        BodySet,
                        BaseSrng,
                        CmpM,
                        Blocks,
                        Blkidx,
                        Valtbl,
                        al_cdr(Er)
                    );
                false -> nil
            end,
            xa_air_opt_l_dp_cand_params(
                al_cdr(Params),
                al_cdr(Eargs),
                al_wrap((K + 1)),
                Tid,
                Tname,
                Bps,
                BodySet,
                BaseSrng,
                CmpM,
                Blocks,
                Blkidx,
                Valtbl,
                case (H =:= nil orelse H =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, Pn, al_cons(al_car(Er), H))
                end
            )
    end.

%% Steps `srng` and `cmp-m` across all instructions of one block inside loop-IV post-fixpoint verification.
% local
% -spec xa_air_opt_l_dp_vfy_insts(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_l_dp_vfy_insts(Insts, I, N, Srng, CmpM, Valtbl) ->
    case (I >= N) of
        true -> al_cons(Srng, CmpM);
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            Attrs = xa_air_inst_attrs(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (Attrs =:= nil orelse Attrs =:= [])) of
                true ->
                    D0 = xa_air_v_dst_name(al_car(Ds)),
                    Dty = al_str(xa_air_v_param_type(al_car(Ds))),
                    Op = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    Sr1 = case (Dty =:= "i64") of
                        true -> xa_air_opt_l_dp_srng_inst(D0, Op, As, Valtbl, Srng);
                        false -> Srng
                    end,
                    Cm1 = case ((Dty =:= "b1") andalso
                        al_truthy(xa_air_opt_l_cmp_op_p(Op)) andalso
                        (is_list(As) andalso As =/= []) andalso
                        al_pairp(al_cdr(As)) andalso
                        al_truthy(xa_air_opt_l_dp_i64_op_p(al_car(As), Valtbl)) andalso
                        al_truthy(xa_air_opt_l_dp_i64_op_p(al_nth(1, As), Valtbl))) of
                        true -> al_put(CmpM, D0, [Op, al_car(As), al_nth(1, As)]);
                        false -> CmpM
                    end,
                    xa_air_opt_l_dp_vfy_insts(Insts, al_wrap((I + 1)), N, Sr1, Cm1, Valtbl);
                false -> xa_air_opt_l_dp_vfy_insts(Insts, al_wrap((I + 1)), N, Srng, CmpM, Valtbl)
            end
    end.

%% Checks every candidate param `(pn . (elo . H))` in `cand-m` against backedge args `ea` under `esrng`, updating `ok-m`.
% local
xa_air_opt_l_dp_vfy_be(Params, Ea, CandM, Esrng, OkM) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Ea =:= nil orelse Ea =:= [])) of
        true -> OkM;
        false ->
            Pn = xa_air_v_param_name(al_car(Params)),
            Want = maps:get(Pn, CandM, nil),
            Ok1 = case ((Want =:= nil orelse Want =:= []) orelse (not al_truthy(maps:get(Pn, OkM, nil)))) of
                true -> OkM;
                false ->
                    Got = xa_air_opt_l_dp_op_srng(al_car(Ea), Esrng),
                    case ((is_list(Got) andalso Got =/= []) andalso
                        (not al_null(al_car(Got))) andalso
                        (not al_null(al_cdr(Got))) andalso
                        (al_car(Got) >= al_car(Want)) andalso
                        (al_cdr(Got) =< al_cdr(Want))) of
                        true -> OkM;
                        false -> al_put(OkM, Pn, nil)
                    end
            end,
            xa_air_opt_l_dp_vfy_be(al_cdr(Params), al_cdr(Ea), CandM, Esrng, Ok1)
    end.

%% True when block `b` has a predecessor inside `body-set` with `rpo-pos[p] >= rpo-pos[b]` (nested loop header).
% local
xa_air_opt_l_dp_nested_hdr_p(Ps, B, BodySet, RpoPos) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (maps:is_key(al_car(Ps), BodySet) andalso
            al_truthy(begin
                Rp = xa_air_opt_rn_get(RpoPos, al_car(Ps)),
                Rb = xa_air_opt_rn_get(RpoPos, B),
                ((not (Rp =:= nil orelse Rp =:= [])) andalso
                    (not (Rb =:= nil orelse Rb =:= [])) andalso
                    (Rp >= Rb))
            end)) of
            true -> true;
            false -> xa_air_opt_l_dp_nested_hdr_p(al_cdr(Ps), B, BodySet, RpoPos)
        end
    end.

%% Finds the unique non-backedge entry pred of nested header `b` inside `body-set`, or nil.
% local
xa_air_opt_l_dp_nested_entry(Ps, B, BodySet, RpoPos, Found) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Found;
        false ->
            P = al_car(Ps),
            Rp = xa_air_opt_rn_get(RpoPos, P),
            Rb = xa_air_opt_rn_get(RpoPos, B),
            case ((not (Rp =:= nil orelse Rp =:= [])) andalso
                (not (Rb =:= nil orelse Rb =:= [])) andalso
                (Rp < Rb)) of
                true ->
                    case ((Found =:= nil orelse Found =:= []) andalso maps:is_key(P, BodySet)) of
                        true -> xa_air_opt_l_dp_nested_entry(al_cdr(Ps), B, BodySet, RpoPos, P);
                        false -> nil
                    end;
                false -> xa_air_opt_l_dp_nested_entry(al_cdr(Ps), B, BodySet, RpoPos, Found)
            end
    end.

%% Pushes one active edge `(bref, esrng)` during loop-IV verification (checking backedges to `tid`, joining body targets).
% local
xa_air_opt_l_dp_vfy_edge(Bref, Esrng, Tid, Params, CandM, BodySet, NestM, Cfg, InM, OkM) ->
    Blocks = al_at(Cfg, 0),
    Blkidx = al_at(Cfg, 1),
    S = case ((is_list(Bref) andalso Bref =/= []) andalso (xa_air_v_op_tag(Bref) =:= 'blk-ref')) of
        true -> maps:get(xa_air_v_op_arg1(Bref), Blkidx, nil);
        false -> nil
    end,
    case (S =:= nil orelse S =:= []) of
        true -> al_cons(InM, OkM);
        false -> case (S =:= Tid) of
            true -> al_cons(InM, xa_air_opt_l_dp_vfy_be(Params, xa_air_v_op_arg2(Bref), CandM, Esrng, OkM));
            false -> case (not maps:is_key(S, BodySet)) of
                true -> al_cons(InM, OkM);
                false -> Sblk = al_at(Blocks, S),
                Es1 = case maps:is_key(S, NestM) of
                    true -> xa_air_opt_l_sbpos_del_params(xa_air_blk_params(Sblk), Esrng);
                    false -> xa_air_opt_l_dp_bind_params(xa_air_blk_params(Sblk), xa_air_v_op_arg2(Bref), Esrng, Esrng)
                end,
                Old = maps:get(S, InM, nil),
                Jn = case (Old =:= nil orelse Old =:= []) of
                    true -> Es1;
                    false -> xa_air_opt_l_dp_srng_join(Old, Es1)
                end,
                al_cons(al_put(InM, S, Jn), OkM)
            end
        end
    end.

%% Walks blocks `rpo` in RPO order to verify candidate invariants `cand-m` across all reachable loop backedges.
% local
% -spec xa_air_opt_l_dp_vfy_walk(any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_l_dp_vfy_walk(Rpo, Tid, Params, CandM, BodySet, NestM, Cfg, InM, CmpM, OkM, Depth) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> OkM;
        false ->
            B = al_car(Rpo),
            Blocks = al_at(Cfg, 0),
            PredsM = al_at(Cfg, 3),
            Idom = al_at(Cfg, 4),
            Valtbl = al_at(Cfg, 5),
            RpoPos = al_at(Cfg, 6),
            Sb0 = maps:get(B, InM, nil),
            case (Sb0 =:= nil orelse Sb0 =:= []) of
                true ->
                    xa_air_opt_l_dp_vfy_walk(
                        al_cdr(Rpo),
                        Tid,
                        Params,
                        CandM,
                        BodySet,
                        NestM,
                        Cfg,
                        InM,
                        CmpM,
                        OkM,
                        Depth
                    );
                false ->
                    Blk = al_at(Blocks, B),
                    Sb = case ((not (B =:= Tid)) andalso maps:is_key(B, NestM) andalso (Depth > 0)) of
                        true ->
                            Ep = xa_air_opt_l_dp_nested_entry(maps:get(B, PredsM, nil), B, BodySet, RpoPos, nil),
                            case ((not (Ep =:= nil orelse Ep =:= [])) andalso
                                al_truthy(xa_air_opt_l_dp_loop_entry_p(Ep, B, PredsM, Idom))) of
                                true -> xa_air_opt_l_dp_loop_srng_rec(Ep, B, Cfg, Sb0, CmpM, al_wrap((Depth - 1)));
                                false -> Sb0
                            end;
                        false -> Sb0
                    end,
                    Ir = xa_air_opt_l_dp_vfy_insts(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), Sb, CmpM, Valtbl),
                    Sb1 = al_car(Ir),
                    Cm1 = al_cdr(Ir),
                    Tm = xa_air_blk_term(Blk),
                    Top = case (Tm =:= nil orelse Tm =:= []) of
                        true -> "";
                        false -> al_str(xa_air_term_op(Tm))
                    end,
                    Targs = case (Tm =:= nil orelse Tm =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Tm)
                    end,
                    case ((Top =:= "jump") andalso (is_list(Targs) andalso Targs =/= [])) of
                        true -> R = xa_air_opt_l_dp_vfy_edge(al_car(Targs), Sb1, Tid, Params, CandM, BodySet, NestM, Cfg, InM, OkM),
                        xa_air_opt_l_dp_vfy_walk(
                            al_cdr(Rpo),
                            Tid,
                            Params,
                            CandM,
                            BodySet,
                            NestM,
                            Cfg,
                            al_car(R),
                            Cm1,
                            al_cdr(R),
                            Depth
                        );
                        false -> case ((Top =:= "br") andalso
                            (is_list(Targs) andalso Targs =/= []) andalso
                            al_pairp(al_cdr(Targs)) andalso
                            al_pairp(al_cdr(al_cdr(Targs))) andalso
                            (xa_air_v_op_tag(al_car(Targs)) =:= var)) of
                            true -> Ci = maps:get(xa_air_v_op_arg1(al_car(Targs)), Cm1, nil),
                            Ev = case (is_list(Ci) andalso Ci =/= []) of
                                true -> xa_air_opt_l_dp_eval_srng_cmp(al_car(Ci), al_nth(1, Ci), al_nth(2, Ci), Sb1);
                                false -> nil
                            end,
                            Srt = case (is_list(Ci) andalso Ci =/= []) of
                                true -> xa_air_opt_l_dp_srng_edge(Ci, true, Valtbl, Sb1);
                                false -> Sb1
                            end,
                            Srf = case (is_list(Ci) andalso Ci =/= []) of
                                true -> xa_air_opt_l_dp_srng_edge(Ci, nil, Valtbl, Sb1);
                                false -> Sb1
                            end,
                            R1 = case (Ev =:= '$alien:sym:false') of
                                true -> al_cons(InM, OkM);
                                false -> xa_air_opt_l_dp_vfy_edge(al_nth(1, Targs), Srt, Tid, Params, CandM, BodySet, NestM, Cfg, InM, OkM)
                            end,
                            R2 = case (Ev =:= '$alien:sym:true') of
                                true -> R1;
                                false ->
                                    xa_air_opt_l_dp_vfy_edge(
                                        al_nth(2, Targs),
                                        Srf,
                                        Tid,
                                        Params,
                                        CandM,
                                        BodySet,
                                        NestM,
                                        Cfg,
                                        al_car(R1),
                                        al_cdr(R1)
                                    )
                            end,
                            xa_air_opt_l_dp_vfy_walk(
                                al_cdr(Rpo),
                                Tid,
                                Params,
                                CandM,
                                BodySet,
                                NestM,
                                Cfg,
                                al_car(R2),
                                Cm1,
                                al_cdr(R2),
                                Depth
                            );
                            false -> xa_air_opt_l_dp_vfy_walk(al_cdr(Rpo), Tid, Params, CandM, BodySet, NestM, Cfg, InM, Cm1, OkM, Depth)
                        end
                    end
            end
    end.

%% True when every backward/self edge `(p -> b)` in `body-set \ {tid}` satisfies `b dom p` (strictly reducible body).
% local
xa_air_opt_l_dp_reducible_preds_p(Ps, B, Rb, BodySet, RpoPos, Idom) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> P = al_car(Ps),
        Rp = xa_air_opt_rn_get(RpoPos, P),
        case ((Rp =:= nil orelse Rp =:= []) orelse
            (not maps:is_key(P, BodySet)) orelse
            ((Rp >= Rb) andalso (not al_truthy(xa_air_v_dom_p(B, P, Idom))))) of
            true -> nil;
            false -> xa_air_opt_l_dp_reducible_preds_p(al_cdr(Ps), B, Rb, BodySet, RpoPos, Idom)
        end
    end.

%% Verifies strict reducibility across every non-header block in `loop-rpo` so one RPO pass is sound.
% local
xa_air_opt_l_dp_reducible_p(Rpo, Tid, PredsM, BodySet, RpoPos, Idom) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> true;
        false -> case (al_car(Rpo) =:= Tid) of
            true -> xa_air_opt_l_dp_reducible_p(al_cdr(Rpo), Tid, PredsM, BodySet, RpoPos, Idom);
            false -> B = al_car(Rpo),
            Rb = xa_air_opt_rn_get(RpoPos, B),
            case ((not (Rb =:= nil orelse Rb =:= [])) andalso
                al_truthy(xa_air_opt_l_dp_reducible_preds_p(maps:get(B, PredsM, nil), B, Rb, BodySet, RpoPos, Idom))) of
                true -> xa_air_opt_l_dp_reducible_p(al_cdr(Rpo), Tid, PredsM, BodySet, RpoPos, Idom);
                false -> nil
            end
        end
    end.

%% Builds the set of nested loop headers inside `body-set` (excluding `tid` itself).
% local
xa_air_opt_l_dp_nest_map(Rpo, Tid, PredsM, BodySet, RpoPos, Acc) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Acc;
        false ->
            B = al_car(Rpo),
            xa_air_opt_l_dp_nest_map(
                al_cdr(Rpo),
                Tid,
                PredsM,
                BodySet,
                RpoPos,
                case ((not (B =:= Tid)) andalso
                    al_truthy(xa_air_opt_l_dp_nested_hdr_p(maps:get(B, PredsM, nil), B, BodySet, RpoPos))) of
                    true -> al_put(Acc, B, true);
                    false -> Acc
                end
            )
    end.

%% Installs all `(k . v)` entries of `cand-m` into `srng` and initializes `ok-m` to all `t`.
% local
xa_air_opt_l_dp_seed_cand(Ks, CandM, Srng, OkM) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Srng, OkM);
        false ->
            K = al_car(Ks),
            xa_air_opt_l_dp_seed_cand(
                al_cdr(Ks),
                CandM,
                al_put(Srng, K, maps:get(K, CandM, nil)),
                al_put(OkM, K, true)
            )
    end.

%% Filters `cand-m` to only the keys that stayed `t` in `ok-m`.
% local
xa_air_opt_l_dp_keep_ok(Ks, CandM, OkM, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xa_air_opt_l_dp_keep_ok(
                al_cdr(Ks),
                CandM,
                OkM,
                case al_truthy(maps:get(K, OkM, nil)) of
                    true -> al_put(Acc, K, maps:get(K, CandM, nil));
                    false -> Acc
                end
            )
    end.

%% Verifies candidate loop-IV invariants `cand-m` by Tarski post-fixpoint check (re-verifying on partial failure).
% local
% -spec xa_air_opt_l_dp_vfy_fix(any(), any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_l_dp_vfy_fix(Tid, Params, LoopRpo, BodySet, NestM, BaseSrng, CandM, CmpM, Cfg, Depth) ->
    case (al_len(CandM) =:= 0) of
        true -> BaseSrng;
        false ->
            Seeded = xa_air_opt_l_dp_seed_cand(maps:keys(CandM), CandM, BaseSrng, #{}),
            SrHdr = al_car(Seeded),
            Ok0 = al_cdr(Seeded),
            Ok1 = xa_air_opt_l_dp_vfy_walk(
                LoopRpo,
                Tid,
                Params,
                CandM,
                BodySet,
                NestM,
                Cfg,
                al_put(#{}, Tid, SrHdr),
                CmpM,
                Ok0,
                Depth
            ),
            Kept = xa_air_opt_l_dp_keep_ok(maps:keys(CandM), CandM, Ok1, #{}),
            case (al_len(Kept) =:= al_len(CandM)) of
                true -> SrHdr;
                false -> xa_air_opt_l_dp_vfy_fix(Tid, Params, LoopRpo, BodySet, NestM, BaseSrng, Kept, CmpM, Cfg, Depth)
            end
    end.

%% Recursive bounded-depth prover for natural-loop header `tid` entered from `from-b`; returns updated `srng`.
% local
% -spec xa_air_opt_l_dp_loop_srng_rec(any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_l_dp_loop_srng_rec(FromB, Tid, Cfg, Srng, CmpM, Depth) ->
    Blocks = al_at(Cfg, 0),
    Blkidx = al_at(Cfg, 1),
    PredCnt = al_at(Cfg, 2),
    PredsM = al_at(Cfg, 3),
    Idom = al_at(Cfg, 4),
    Valtbl = al_at(Cfg, 5),
    RpoPos = al_at(Cfg, 6),
    Hblk = al_at(Blocks, Tid),
    Tname = xa_air_blk_name(Hblk),
    Params = xa_air_blk_params(Hblk),
    Base = xa_air_opt_l_sbpos_del_params(Params, Srng),
    AllPs = maps:get(Tid, PredsM, nil),
    Bps = xa_air_opt_l_dp_back_preds(AllPs, FromB, nil),
    Pc = maps:get(Tid, PredCnt, nil),
    Ebref = case ((is_list(Params) andalso Params =/= []) andalso
        (is_list(Bps) andalso Bps =/= []) andalso
        (not (Pc =:= nil orelse Pc =:= [])) andalso
        (Pc =:= xa_list_len(AllPs))) of
        true -> xa_air_opt_l_dp_sole_bref(FromB, Tname, Blocks);
        false -> nil
    end,
    case (Ebref =:= nil orelse Ebref =:= []) of
        true -> Base;
        false ->
            BodySet = xa_air_opt_l_dp_collect_bfs(Bps, Tid, PredsM, Idom, Blocks, RpoPos, al_put(#{}, Tid, true)),
            case ((BodySet =:= nil orelse BodySet =:= []) orelse
                (not al_truthy(xa_air_opt_l_dp_loop_blk_ok_p(Hblk)))) of
                true -> Base;
                false ->
                    CandM = xa_air_opt_l_dp_cand_params(
                        Params,
                        xa_air_v_op_arg2(Ebref),
                        0,
                        Tid,
                        Tname,
                        Bps,
                        BodySet,
                        Base,
                        CmpM,
                        Blocks,
                        Blkidx,
                        Valtbl,
                        #{}
                    ),
                    case (al_len(CandM) =:= 0) of
                        true -> Base;
                        false ->
                            LoopRpo = xa_air_opt_l_dp_sort_rpo(maps:keys(BodySet), RpoPos, nil),
                            case (not al_truthy(xa_air_opt_l_dp_reducible_p(LoopRpo, Tid, PredsM, BodySet, RpoPos, Idom))) of
                                true -> Base;
                                false ->
                                    NestM = xa_air_opt_l_dp_nest_map(LoopRpo, Tid, PredsM, BodySet, RpoPos, #{}),
                                    xa_air_opt_l_dp_vfy_fix(Tid, Params, LoopRpo, BodySet, NestM, Base, CandM, CmpM, Cfg, Depth)
                            end
                    end
            end
    end.

%% Entry point called by `xa-air-opt-l-dp-push-edge` to seed proven inductive `i64` IV intervals at natural loop `tid`.
xa_air_opt_l_dp_loop_srng(FromB, Tid, Cfg, Srng, CmpM) ->
    xa_air_opt_l_dp_loop_srng_rec(FromB, Tid, Cfg, Srng, CmpM, 2).

%% Collect Alien function names targeted by `(export-c ...)` declarations into `acc` set.
% local
xa_air_l_expc_fn_set(Exps, Acc) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> Acc;
        false ->
            xa_air_l_expc_fn_set(
                al_cdr(Exps),
                al_put(Acc, string:lowercase(al_str(xa_ffi_exp_alien_fn(al_car(Exps)))), true)
            )
    end.

%% Build lowercased set of Alien function names targeted by static `ffi-callback` declarations.
% local
xa_air_l_cb_fn_set(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> xa_air_l_cb_fn_set(al_cdr(Names), al_put(Acc, string:lowercase(al_str(al_car(Names))), true))
    end.

%% Attach `"mod-local"` to strictly private `def-` AIR functions (not entry, not hook, not `(export ...)`,
%% not `(export-c ...)`, not an `ffi-callback` target) so AIR-L may propagate closed-world call-site ranges.
% local
xa_air_l_tag_mod_locals_loop(Fns, Locals, Exports, ExpcM, CbSet, Tfn, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            Nm = al_str(xa_air_fn_name(Fn)),
            Dnm = string:lowercase(Nm),
            Attrs = xa_air_fn_attrs(Fn),
            Ok = case al_truthy(xa_sb_get_val(Nm, Locals)) of
                true ->
                    ((not (Nm =:= Tfn)) andalso
                        (not al_truthy(xa_air_l_cw_hook_name_p(Nm))) andalso
                        (not al_truthy(xa_sb_has_p(Nm, Exports))) andalso
                        (not maps:is_key(Dnm, ExpcM)) andalso
                        (not maps:is_key(Dnm, CbSet)) andalso
                        (not al_truthy(xa_air_v_has_attr_p(Attrs, "entry"))) andalso
                        (not al_truthy(xa_air_v_has_attr_p(Attrs, "ffi-export"))) andalso
                        (not al_truthy(xa_air_v_has_attr_p(Attrs, "mod-local"))));
                false -> nil
            end,
            Nfn = case al_truthy(Ok) of
                true ->
                    xa_air_mk_fn(
                        xa_air_fn_name(Fn),
                        xa_air_fn_params(Fn),
                        xa_air_fn_rets(Fn),
                        xa_air_fn_effects(Fn),
                        xa_air_fn_caps(Fn),
                        xa_air_fn_blocks(Fn),
                        xa_air_fn_valtbl(Fn),
                        xa_air_fn_valord(Fn),
                        xa_air_fn_blkidx(Fn),
                        al_cons("mod-local", Attrs)
                    );
                false -> Fn
            end,
            xa_air_l_tag_mod_locals_loop(al_cdr(Fns), Locals, Exports, ExpcM, CbSet, Tfn, al_cons(Nfn, Acc))
    end.

%% Tag strictly private `def-` AIR functions in `fns` with `"mod-local"` for closed-world seeding.
xa_air_l_tag_mod_locals(Fns, Cmod, Tfn, CbMap) ->
    Locals = xa_cmod_xcmlocals(Cmod),
    Exports = xa_air_l_cw_export_set(xa_cmod_xcmexports(Cmod), #{}),
    ExpcM = xa_air_l_expc_fn_set(al_cdr(xa_ffi_collect_decls(xa_cmod_xcmtops(Cmod))), #{}),
    CbSet = xa_air_l_cb_fn_set(xa_obj_cb_fn_names(xa_ffi_collect_callbacks(Cmod), nil), #{}),
    xa_air_l_tag_mod_locals_loop(Fns, Locals, Exports, ExpcM, CbSet, Tfn, nil).

%% Mark any `imm-sym` (and its checked wproof partner, if a worker symbol) in operand worklist `stk` as escaped.
xa_air_opt_kd_mark_esc_ops(Stk, EscM) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> EscM;
        false ->
            A = al_car(Stk),
            R = al_cdr(Stk),
            Tg = xa_air_v_op_tag(A),
            case (Tg =:= 'imm-sym') of
                true -> S = al_str(xa_air_v_op_arg1(A)),
                Pt = xa_air_wproof_partner(S),
                E1 = al_put(EscM, S, true),
                xa_air_opt_kd_mark_esc_ops(
                    R,
                    case (Pt =:= nil orelse Pt =:= []) of
                        true -> E1;
                        false -> al_put(E1, Pt, true)
                    end
                );
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_opt_kd_mark_esc_ops(xa_append_fast(xa_air_v_op_arg2(A), R), EscM);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_opt_kd_mark_esc_ops(al_cons(al_nth(2, A), R), EscM);
                        false -> xa_air_opt_kd_mark_esc_ops(R, EscM)
                    end
                end
            end
    end.

%% Collect constant integer values defined locally in a caller block (respecting destination width and l.fix.word tag masking).
% -spec xa_air_opt_kd_caller_consts(list(), integer(), integer(), any()) -> any().
xa_air_opt_kd_caller_consts(Insts, I, N, Cm) ->
    case (I >= N) of
        true -> Cm;
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            Dn = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            Dty = case (Dn =:= nil orelse Dn =:= []) of
                true -> "";
                false -> al_str(xa_air_v_param_type(al_car(Dsts)))
            end,
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Tag0P = xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(Ins), "tag0"),
            Ncm = case (Dn =:= nil orelse Dn =:= []) of
                true -> Cm;
                false -> case ((Op =:= "h.const") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= 'imm-i') andalso
                    al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_car(Args))))) of
                    true -> W = (8 * xa_air_v_op_arg1(al_car(Args))),
                    al_put(Cm, Dn, al_cons(W, W));
                    false -> case ((Op =:= "l.add") andalso
                        (Dty =:= "i64") andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        al_pairp(al_cdr(Args)) andalso
                        (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-i') andalso
                        (al_nth(1, Args) =:= ['imm-i', 0])) of
                        true -> W_1 = xa_air_opt_kb_wrap(xa_air_v_op_arg1(al_nth(0, Args))),
                        al_put(Cm, Dn, al_cons(W_1, W_1));
                        false -> case ((Op =:= "l.fix.word") andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            (xa_air_v_op_tag(al_car(Args)) =:= 'imm-i')) of
                            true -> W0 = xa_air_opt_kb_wrap(xa_air_v_op_arg1(al_car(Args))),
                            W_2 = case al_truthy(Tag0P) of
                                true -> W0;
                                false -> xa_air_opt_kb_and(W0, -8)
                            end,
                            al_put(Cm, Dn, al_cons(W_2, W_2));
                            false -> case ((Op =:= "l.fix.word") andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(al_car(Args)), Cm)) of
                                true -> R = maps:get(xa_air_v_op_arg1(al_car(Args)), Cm, nil),
                                case al_truthy(Tag0P) of
                                    true -> al_put(Cm, Dn, R);
                                    false -> case ((is_list(R) andalso R =/= []) andalso (al_car(R) == al_cdr(R))) of
                                        true -> W_3 = xa_air_opt_kb_and(al_car(R), -8),
                                        al_put(Cm, Dn, al_cons(W_3, W_3));
                                        false -> Cm
                                    end
                                end;
                                false -> case (((Op =:= "l.val.bits") orelse (Op =:= "h.refine")) andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                                    maps:is_key(xa_air_v_op_arg1(al_car(Args)), Cm)) of
                                    true -> al_put(Cm, Dn, maps:get(xa_air_v_op_arg1(al_car(Args)), Cm, nil));
                                    false -> case (Op =:= "call.rt") of
                                        true -> xa_word_kd_caller_u64_const(Dn, Args, Cm);
                                        false -> Cm
                                    end
                                end
                            end
                        end
                    end
                end
            end,
            xa_air_opt_kd_caller_consts(Insts, al_wrap((I + 1)), N, Ncm)
    end.

%% Resolve call argument operands under `cm` into a list of intervals (nil per unknown slot).
xa_air_opt_kd_eval_cargs(Args, Cm, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Args),
            Tg = xa_air_v_op_tag(A),
            R = case (Tg =:= var) of
                true -> maps:get(xa_air_v_op_arg1(A), Cm, nil);
                false -> case (Tg =:= 'imm-i') of
                    true -> W = xa_air_opt_kb_wrap(xa_air_v_op_arg1(A)),
                    al_cons(W, W);
                    false -> nil
                end
            end,
            xa_air_opt_kd_eval_cargs(al_cdr(Args), Cm, al_cons(R, Acc))
    end.

%% Join two equal-length interval lists elementwise.
xa_air_opt_kd_join_tuples(A, B, Acc) ->
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(A),
            Y = al_car(B),
            J = case ((X =:= nil orelse X =:= []) orelse (Y =:= nil orelse Y =:= [])) of
                true -> nil;
                false ->
                    al_cons(case (al_car(X) < al_car(Y)) of
    true -> al_car(X);
    false -> al_car(Y)
end, case (al_cdr(X) > al_cdr(Y)) of
    true -> al_cdr(X);
    false -> al_cdr(Y)
end)
            end,
            xa_air_opt_kd_join_tuples(al_cdr(A), al_cdr(B), al_cons(J, Acc))
    end.

%% Record one direct call's evaluated arg tuple `tup` into `seed-m` under `tgt`.
xa_air_opt_kd_add_one(Tgt, Tup, SeedM) ->
    case (not maps:is_key(Tgt, SeedM)) of
        true -> al_put(SeedM, Tgt, Tup);
        false ->
            Old = maps:get(Tgt, SeedM, nil),
            case ((not (Old =:= bad)) andalso (xa_list_len(Old) =:= xa_list_len(Tup))) of
                true -> al_put(SeedM, Tgt, xa_air_opt_kd_join_tuples(Old, Tup, nil));
                false -> al_put(SeedM, Tgt, bad)
            end
    end.

%% Record one external direct call to `tgt` (and its checked wproof fallback partner, if `tgt` is a worker symbol).
xa_air_opt_kd_add_seed(Tgt, Tup, SeedM) ->
    Sm1 = xa_air_opt_kd_add_one(Tgt, Tup, SeedM),
    Pt = xa_air_wproof_partner(Tgt),
    case (Pt =:= nil orelse Pt =:= []) of
        true -> Sm1;
        false -> xa_air_opt_kd_add_one(Pt, Tup, Sm1)
    end.

%% Scan instructions of caller `self` for escapes and ALL direct calls (including self-calls, which are fresh activations).
% local
% -spec xa_air_opt_kd_scan_call_insts(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_kd_scan_call_insts(Insts, I, N, Self, Cm, EscM, SeedM) ->
    case (I >= N) of
        true -> al_cons(EscM, SeedM);
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            case ((Op =:= "call") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                true ->
                    xa_air_opt_kd_scan_call_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Self,
                        Cm,
                        xa_air_opt_kd_mark_esc_ops(al_cdr(Args), EscM),
                        xa_air_opt_kd_add_seed(
                            al_str(xa_air_v_op_arg1(al_car(Args))),
                            xa_air_opt_kd_eval_cargs(al_cdr(Args), Cm, nil),
                            SeedM
                        )
                    );
                false ->
                    xa_air_opt_kd_scan_call_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Self,
                        Cm,
                        xa_air_opt_kd_mark_esc_ops(Args, EscM),
                        SeedM
                    )
            end
    end.

%% Scan blocks `b..nb-1` of caller `self` for escapes and direct calls/tailcalls into `mod-local` callees.
% local
% -spec xa_air_opt_kd_scan_call_blks(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_kd_scan_call_blks(Blocks, B, Nb, Self, Cm, EscM, SeedM) ->
    case (B >= Nb) of
        true -> al_cons(EscM, SeedM);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Cm1 = xa_air_opt_kd_caller_consts(Insts, 0, al_len(Insts), Cm),
            Ir = xa_air_opt_kd_scan_call_insts(Insts, 0, al_len(Insts), Self, Cm1, EscM, SeedM),
            Term = xa_air_blk_term(Blk),
            Top = case (Term =:= nil orelse Term =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Term))
            end,
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            case ((Top =:= "tailcall") andalso
                (is_list(Targs) andalso Targs =/= []) andalso
                (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym')) of
                true ->
                    xa_air_opt_kd_scan_call_blks(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Self,
                        Cm1,
                        xa_air_opt_kd_mark_esc_ops(al_cdr(Targs), al_car(Ir)),
                        xa_air_opt_kd_add_seed(
                            al_str(xa_air_v_op_arg1(al_car(Targs))),
                            xa_air_opt_kd_eval_cargs(al_cdr(Targs), Cm1, nil),
                            al_cdr(Ir)
                        )
                    );
                false ->
                    xa_air_opt_kd_scan_call_blks(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Self,
                        Cm1,
                        xa_air_opt_kd_mark_esc_ops(Targs, al_car(Ir)),
                        al_cdr(Ir)
                    )
            end
    end.

%% Scan all module functions `fns` for escapes and call-site constant seeds.
% local
xa_air_opt_kd_scan_fns(Fns, EscM, SeedM) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(EscM, SeedM);
        false ->
            Fn = al_car(Fns),
            Blks = xa_air_fn_blocks(Fn),
            R = xa_air_opt_kd_scan_call_blks(Blks, 0, al_len(Blks), al_str(xa_air_fn_name(Fn)), #{}, EscM, SeedM),
            xa_air_opt_kd_scan_fns(al_cdr(Fns), al_car(R), al_cdr(R))
    end.

%% Tail-recursively mark any `(sym name)` or `(imm-sym name)` inside module `data` records as escaped.
xa_air_opt_kd_scan_data_stk(Stk, EscM) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> EscM;
        false ->
            X = al_car(Stk),
            R = al_cdr(Stk),
            case (not (is_list(X) andalso X =/= [])) of
                true -> xa_air_opt_kd_scan_data_stk(R, EscM);
                false -> case (((al_car(X) =:= sym) orelse (al_car(X) =:= 'imm-sym')) andalso al_pairp(al_cdr(X))) of
                    true -> xa_air_opt_kd_scan_data_stk(R, al_put(EscM, al_str(al_car(al_cdr(X))), true));
                    false -> xa_air_opt_kd_scan_data_stk([al_car(X) | al_cons(al_cdr(X), R)], EscM)
                end
            end
    end.

%% True when `fn` is an eligible non-entry, non-FFI `mod-local` candidate for KD seeding.
xa_air_opt_kd_mod_local_ok_p(Fn) ->
    A = xa_air_fn_attrs(Fn),
    case al_truthy(xa_air_v_has_attr_p(A, "mod-local")) of
        true ->
            ((not al_truthy(xa_air_v_has_attr_p(A, "entry"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(A, "ffi-export"))));
        false -> nil
    end.

%% Apply `xa-air-opt-kd-apply-one` across a list of AIR-L functions `fns`.
% local
xa_air_opt_kd_apply_mod_fns(Fns, KdCtx, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_kd_apply_mod_fns(
                al_cdr(Fns),
                KdCtx,
                al_cons(xa_air_opt_kd_apply_one(al_car(Fns), KdCtx), Acc)
            )
    end.

%% Collect `(esc-m . seed-m)` for closed-world `mod-local` functions once across a module's functions + data,
%% attaching AIR-H relational `(prng . lsub)` IPA seeds under `'__hrel_ipa__` in `esc-m` when `fns` are AIR-H.
xa_air_opt_kd_collect_seeds(Fns, Data) ->
    Sr = xa_air_opt_kd_scan_fns(Fns, xa_air_opt_kd_scan_data_stk(Data, #{}), #{}),
    Hr = xa_air_ipa_hrel_mod(Fns, Data),
    case (Hr =:= nil orelse Hr =:= []) of
        true -> Sr;
        false -> al_cons(al_put(al_car(Sr), '__hrel_ipa__', Hr), al_cdr(Sr))
    end.

%% Return base function name only when `fn` is a compiler-generated `<base>__pwf` PTW twin (verified via `ipa-owner`), else `nm`.
% local
xa_air_opt_kd_pwf_owner(Fn, Nm) ->
    N = al_len(Nm),
    case ((N > 5) andalso al_truthy(string_eq_at(Nm, al_wrap((N - 5)), "__pwf"))) of
        true ->
            Base = al_sub(Nm, 0, al_wrap((N - 5))),
            case (xa_air_v_get_attr(xa_air_fn_attrs(Fn), "ipa-owner") =:= al_cons(true, Base)) of
                true -> Base;
                false -> Nm
            end;
        false -> Nm
    end.

%% Apply `xa-air-opt-kd-fn-seeded` (plus singleton-fix stamp and AIR-H relational/range seeds if present) to one AIR-L function `fn`.
xa_air_opt_kd_apply_one(Fn, KdCtx) ->
    case (KdCtx =:= nil orelse KdCtx =:= []) of
        true -> Fn;
        false ->
            Nm = al_str(xa_air_fn_name(Fn)),
            Bnm = xa_air_opt_kd_pwf_owner(Fn, Nm),
            OkEsc = ((not maps:is_key(Nm, al_car(KdCtx))) andalso (not maps:is_key(Bnm, al_car(KdCtx)))),
            OkMl = case al_truthy(OkEsc) of true -> xa_air_opt_kd_mod_local_ok_p(Fn); false -> nil end,
            Fn1 = case ((not al_truthy(OkMl)) orelse
                (al_len(al_cdr(KdCtx)) =:= 0) orelse
                (not maps:is_key(Nm, al_cdr(KdCtx)))) of
                true -> Fn;
                false ->
                    Tup = maps:get(Nm, al_cdr(KdCtx), nil),
                    case ((is_list(Tup) andalso Tup =/= []) andalso
                        (xa_list_len(Tup) =:= xa_list_len(xa_air_fn_params(Fn))) andalso
                        al_truthy(xa_air_l_has_nonnil_p(Tup))) of
                        true ->
                            F0 = xa_air_opt_kd_fn_seeded(Fn, Tup),
                            case (F0 =:= Fn) of
                                true -> Fn;
                                false -> xa_air_opt_kd_stamp_fix_fn(F0, Tup)
                            end;
                        false -> Fn
                    end
            end,
            Hr = case al_truthy(OkMl) of
                true -> maps:get('__hrel_ipa__', al_car(KdCtx), nil);
                false -> nil
            end,
            case (Hr =:= nil orelse Hr =:= []) of
                true -> Fn1;
                false -> xa_air_ipa_hrel_apply_one(Fn1, Bnm, Hr)
            end
    end.

%% Module-level pass: propagate closed-world external call-site constant ranges into non-escaping `mod-local` functions.
xa_air_opt_kd_mod_pass(Fns, Data) ->
    Sr = xa_air_opt_kd_collect_seeds(Fns, Data),
    case (al_len(al_cdr(Sr)) =:= 0) of
        true -> Fns;
        false -> xa_air_opt_kd_apply_mod_fns(Fns, Sr, nil)
    end.

%% Meet two relational `len-sub` entries `(s_idx . K)` (`nil` = top, `'bot` = conflict).
% local
xa_air_ipa_lsub_meet(Old, New) ->
    case (Old =:= nil orelse Old =:= []) of
        true -> New;
        false -> case ((Old =:= bot) orelse (New =:= bot)) of
            true -> bot;
            false -> case ((is_list(Old) andalso Old =/= []) andalso
                (is_list(New) andalso New =/= []) andalso
                (al_car(Old) =:= al_car(New))) of
                true -> al_cons(al_car(Old), case (al_cdr(Old) < al_cdr(New)) of
    true -> al_cdr(Old);
    false -> al_cdr(New)
end);
                false -> bot
            end
        end
    end.

%% Find arg index `si` in `args` whose `ref:` root in `st` equals `rv`, or -1.
% local
% -spec xa_air_ipa_lsub_find_ref(any(), integer(), any(), any()) -> any().
xa_air_ipa_lsub_find_ref(Args, Si, Rv, St) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> -1;
        false -> case ((xa_air_v_op_tag(al_car(Args)) =:= var) andalso
            (xa_air_opt_dp_ref_get(xa_air_v_op_arg1(al_car(Args)), St) =:= Rv)) of
            true -> Si;
            false -> xa_air_ipa_lsub_find_ref(al_cdr(Args), al_wrap((Si + 1)), Rv, St)
        end
    end.

%% Merge one call/tailcall site's `lbv:` bounds into candidate `tgt` (and its wproof partner if any).
% local
% -spec xa_air_ipa_lsub_merge_args(any(), any(), any(), integer(), any(), any(), any()) -> any().
xa_air_ipa_lsub_merge_args(Tgt, AllArgs, Rem, J, St, Nrel, Chg) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> al_cons(Nrel, Chg);
        false ->
            A = al_car(Rem),
            K = (Tgt ++ ":" ++ al_str(J)),
            Old = maps:get(K, Nrel, nil),
            Lbv = case (xa_air_v_op_tag(A) =:= var) of
                true -> maps:get(("lbv:" ++ xa_air_v_op_arg1(A)), St, nil);
                false -> nil
            end,
            Si = case (is_list(Lbv) andalso Lbv =/= []) of
                true -> xa_air_ipa_lsub_find_ref(AllArgs, 0, al_car(Lbv), St);
                false -> -1
            end,
            Nv = case (Lbv =:= top) of
                true -> Old;
                false ->
                    xa_air_ipa_lsub_meet(
                        Old,
                        case (Si >= 0) of
                            true -> al_cons(Si, al_cdr(Lbv));
                            false -> bot
                        end
                    )
            end,
            C1 = (not (Old =:= Nv)),
            xa_air_ipa_lsub_merge_args(
                Tgt,
                AllArgs,
                al_cdr(Rem),
                al_wrap((J + 1)),
                St,
                case al_truthy(C1) of
                    true -> al_put(Nrel, K, Nv);
                    false -> Nrel
                end,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> C1 end
            )
    end.

%% Public site merger for relational `len-sub` IPA (`xa-air-ipa-lsub-mod` and `xa-air-ipa-hrel-mod`).
xa_air_ipa_lsub_site(Tgt, Args, Cands, St, Nrel, Chg) ->
    R1 = case maps:is_key(Tgt, Cands) of
        true -> xa_air_ipa_lsub_merge_args(Tgt, Args, Args, 0, St, Nrel, Chg);
        false -> al_cons(Nrel, Chg)
    end,
    Pt = xa_air_wproof_partner(Tgt),
    case ((not (Pt =:= nil orelse Pt =:= [])) andalso maps:is_key(Pt, Cands)) of
        true -> xa_air_ipa_lsub_merge_args(Pt, Args, Args, 0, St, al_car(R1), al_cdr(R1));
        false -> R1
    end.

%% Seed block-0 `lbv:` entries for candidate `fn` from `rel-m` (`top-p` seeds unseen fixnum params as `'top` during fixpoint).
% -spec xa_air_ipa_lsub_seed_ps(any(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_ipa_lsub_seed_ps(Nm, Ps, J, AllPs, RelM, TopP, St) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> St;
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            V = maps:get((Nm ++ ":" ++ al_str(J)), RelM, nil),
            FixP = xa_air_v_has_fact_p(xa_air_v_param_facts(P), "fix"),
            Sp = case (al_truthy(FixP) andalso
                (is_list(V) andalso V =/= []) andalso
                (al_car(V) >= 0) andalso
                (al_car(V) < xa_list_len(AllPs))) of
                true -> al_nth(al_car(V), AllPs);
                false -> nil
            end,
            Ok = case (not (Sp =:= nil orelse Sp =:= [])) of
                true ->
                    begin
                        Sfs = xa_air_v_param_facts(Sp),
                        case xa_air_opt_licm_str_kind_p(Sfs) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xa_air_opt_licm_pvec_kind_p(Sfs)
                        end
                    end;
                false -> nil
            end,
            St1 = case al_truthy(Ok) of
                true -> al_put(St, ("lbv:" ++ Pn), al_cons(xa_air_v_param_name(Sp), al_cdr(V)));
                false -> case (al_truthy(TopP) andalso al_truthy(FixP) andalso (V =:= nil orelse V =:= [])) of
                    true -> al_put(St, ("lbv:" ++ Pn), top);
                    false -> St
                end
            end,
            xa_air_ipa_lsub_seed_ps(Nm, al_cdr(Ps), al_wrap((J + 1)), AllPs, RelM, TopP, St1)
    end.

%% Transfer instructions of one block for relational `len-sub` IPA.
% local
% -spec xa_air_ipa_lsub_insts(any(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_ipa_lsub_insts(Insts, I, N, Valtbl, Cands, St, Nrel, Chg) ->
    case (I >= N) of
        true -> [St, Nrel, Chg];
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
            Dty = case al_truthy(One) of
                true -> al_str(xa_air_v_param_type(al_car(Dsts)));
                false -> ""
            end,
            St1 = case (not al_truthy(One)) of
                true -> St;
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
                    false -> xa_air_opt_dp_track_rel(D0, Dty, Op, Args, Valtbl, St)
                end
            end,
            Mr = case (((Op =:= "call") orelse (Op =:= "call.u")) andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                true -> xa_air_ipa_lsub_site(al_str(xa_air_v_op_arg1(al_car(Args))), al_cdr(Args), Cands, St1, Nrel, Chg);
                false -> al_cons(Nrel, Chg)
            end,
            xa_air_ipa_lsub_insts(Insts, al_wrap((I + 1)), N, Valtbl, Cands, St1, al_car(Mr), al_cdr(Mr))
    end.

%% Whole-module relational `len-sub` IPA fixpoint (`lim <= len(s) - K`, `0 <= K <= 64`) over non-escaping `cands`.
xa_air_ipa_lsub_mod(Fns, Pris, Cands) ->
    xa_air_ipa_lsub_fp(Fns, Pris, Cands, #{}, 0).

%% Iterates AIR-L inter-procedural `len(s) - K` relational fixpoint (fail-closed at 12 rounds).
% local
% -spec xa_air_ipa_lsub_fp(any(), any(), any(), any(), integer()) -> any().
xa_air_ipa_lsub_fp(Fns, Pris, Cands, RelM, Rnd) ->
    case (Rnd >= 12) of
        true -> #{};
        false ->
            R = xa_air_ipa_lsub_round(Fns, Pris, Cands, RelM, RelM, nil),
            case al_truthy(al_cdr(R)) of
                true -> xa_air_ipa_lsub_fp(Fns, Pris, Cands, al_car(R), al_wrap((Rnd + 1)));
                false -> al_car(R)
            end
    end.

%% Runs one whole-module AIR-L `len(s) - K` propagation round across all functions.
% local
xa_air_ipa_lsub_round(Fns, Pris, Cands, RelM, Nrel, Chg) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(Nrel, Chg);
        false ->
            Fn = al_car(Fns),
            Pi = maps:get(al_str(xa_air_fn_name(Fn)), Pris, nil),
            Blks = xa_air_fn_blocks(Fn),
            Pc = case (Pi =:= nil orelse Pi =:= []) of
                true -> nil;
                false -> xa_air_opt_l_dp_pred_counts(Blks, 0, al_len(Blks), xa_air_fn_blkidx(Fn), #{})
            end,
            R = case (Pi =:= nil orelse Pi =:= []) of
                true -> al_cons(Nrel, Chg);
                false -> xa_air_ipa_lsub_rpo(Fn, al_nth(0, Pi), Pi, Pc, Cands, RelM, #{}, Nrel, Chg)
            end,
            xa_air_ipa_lsub_round(al_cdr(Fns), Pris, Cands, RelM, al_car(R), al_cdr(R))
    end.

%% Merges any terminator edges (`jump`/`br`/`switch`) targeting block 0 (`b0n`) into `rel-m` for candidate `nm`.
% local
xa_air_ipa_lsub_b0_ops(Ops, Nm, B0n, Cands, St, Nrel, Chg) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> al_cons(Nrel, Chg);
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(Op)) =:= B0n)) of
                true -> R = xa_air_ipa_lsub_site(Nm, xa_air_v_op_arg2(Op), Cands, St, Nrel, Chg),
                xa_air_ipa_lsub_b0_ops(al_cdr(Ops), Nm, B0n, Cands, St, al_car(R), al_cdr(R));
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_ipa_lsub_b0_ops(al_cons(al_nth(2, Op), al_cdr(Ops)), Nm, B0n, Cands, St, Nrel, Chg);
                    false -> xa_air_ipa_lsub_b0_ops(al_cdr(Ops), Nm, B0n, Cands, St, Nrel, Chg)
                end
            end
    end.

%% Propagates `len(s) - K` relational facts across one function's RPO blocks, call sites, and block-0 back-edges.
% local
xa_air_ipa_lsub_rpo(Fn, Rpo, Pi, PredCnt, Cands, RelM, ExM, Nrel, Chg) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> al_cons(Nrel, Chg);
        false ->
            B = al_car(Rpo),
            Blks = xa_air_fn_blocks(Fn),
            Blk = al_at(Blks, B),
            Bn = al_str(xa_air_blk_name(Blk)),
            B0n = al_str(xa_air_blk_name(al_at(Blks, 0))),
            Idom = al_nth(1, Pi),
            BeM = al_nth(2, Pi),
            It = al_nth(3, Pi),
            Nm = al_str(xa_air_fn_name(Fn)),
            Bad = case xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    maps:is_key(Bn, It)
            end,
            D = case ((B > 0) andalso (not al_truthy(Bad))) of
                true -> maps:get(B, Idom, nil);
                false -> nil
            end,
            St0 = case al_truthy(Bad) of
                true -> #{};
                false -> case (B =:= 0) of
                    true -> case maps:is_key(Nm, Cands) of
                        true -> xa_air_ipa_lsub_seed_ps(Nm, xa_air_blk_params(Blk), 0, xa_air_blk_params(Blk), RelM, true, #{});
                        false -> #{}
                    end;
                    false -> case (D =:= nil orelse D =:= []) of
                        true -> #{};
                        false -> Dst = begin
                            V = maps:get(D, ExM, nil),
                            case (V =:= nil orelse V =:= []) of
                                true -> #{};
                                false -> V
                            end
                        end,
                        Bps = xa_air_blk_params(Blk),
                        Ea = case (is_list(Bps) andalso Bps =/= []) of
                            true -> xa_air_opt_dp_pred_eargs(D, Bn, Blks);
                            false -> nil
                        end,
                        Aps = case (is_list(Ea) andalso Ea =/= []) of
                            true -> xa_air_ipa_lsub_preds(Blks, 0, al_len(Blks), Bn, nil);
                            false -> nil
                        end,
                        PcOk = ((is_list(Aps) andalso Aps =/= []) andalso (maps:get(B, PredCnt, nil) =:= xa_list_len(Aps))),
                        case ((is_list(Ea) andalso Ea =/= []) andalso al_truthy(PcOk) andalso al_null(al_cdr(Aps))) of
                            true -> xa_air_opt_dp_bind_rel(Bps, Ea, 0, nil, Bn, Blks, Dst, Dst);
                            false -> case ((is_list(Ea) andalso Ea =/= []) andalso
                                al_truthy(PcOk) andalso
                                maps:is_key(B, BeM) andalso
                                al_truthy(xa_air_opt_l_dp_all_entry_or_be_p(Aps, D, B, Idom))) of
                                true -> xa_air_opt_dp_bind_rel(Bps, Ea, 0, xa_air_opt_l_dp_back_preds(Aps, D, nil), Bn, Blks, Dst, Dst);
                                false -> Dst
                            end
                        end
                    end
                end
            end,
            Ir = xa_air_ipa_lsub_insts(
                xa_air_blk_insts(Blk),
                0,
                al_len(xa_air_blk_insts(Blk)),
                xa_air_fn_valtbl(Fn),
                Cands,
                St0,
                Nrel,
                Chg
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
            Mr = case (((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) andalso
                (is_list(Tas) andalso Tas =/= []) andalso
                (xa_air_v_op_tag(al_car(Tas)) =:= 'imm-sym')) of
                true -> xa_air_ipa_lsub_site(
                    al_str(xa_air_v_op_arg1(al_car(Tas))),
                    al_cdr(Tas),
                    Cands,
                    al_nth(0, Ir),
                    al_nth(1, Ir),
                    al_nth(2, Ir)
                );
                false -> case (maps:is_key(Nm, Cands) andalso
                    ((Top =:= "jump") orelse (Top =:= "br") orelse (Top =:= "switch"))) of
                    true -> xa_air_ipa_lsub_b0_ops(Tas, Nm, B0n, Cands, al_nth(0, Ir), al_nth(1, Ir), al_nth(2, Ir));
                    false -> al_cons(al_nth(1, Ir), al_nth(2, Ir))
                end
            end,
            xa_air_ipa_lsub_rpo(
                Fn,
                al_cdr(Rpo),
                Pi,
                PredCnt,
                Cands,
                RelM,
                al_put(ExM, B, al_nth(0, Ir)),
                al_car(Mr),
                al_cdr(Mr)
            )
    end.

%% Builds block predecessor-count map for single-predecessor relational inheritance.
% local
% -spec xa_air_ipa_lsub_preds(any(), integer(), integer(), any(), any()) -> any().
xa_air_ipa_lsub_preds(Blks, B, Nb, Bn, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            xa_air_ipa_lsub_preds(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Bn,
                case al_null(xa_air_opt_dp_pred_eargs(B, Bn, Blks)) of
                    true -> Acc;
                    false -> al_cons(B, Acc)
                end
            )
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

