% [Alien pure view (erlang) | 173 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xav_air_id/1, xav_air_term_op_p/1, xav_air_tail_clause_p/1, xav_air_clauses_proper_p/1, xav_air_split_clauses_loop/3, xav_air_clauses_has_attr_p/2, xav_air_list_has_id_p/2, xav_air_fn_has_alloc_eff_p/1, xav_air_type_str/1, xav_air_parse_params_loop/2, xav_air_parse_dsts/1, xav_air_check_call_ext_args/2, xav_air_parse_inst/1, xav_air_parse_blk_ref/1, xav_air_opnd_vars/2, xav_air_opnds_vars_loop/2, xav_air_collect_blk_opnds_loop/2, xav_air_parse_sw_arms/2, xav_air_term_info/1, xav_air_collect_tgts_vars/2, xav_air_parse_blk_body/4, xav_air_battrs_has_handler_p/1, xav_air_all_val_params_p/1, xav_air_parse_blocks_loop/7, xav_air_check_tgt_list/8, xav_air_collect_inst_blk_refs/2, xav_air_partition_inst_blk_refs/3, xav_air_build_cfg_loop/7, xav_air_add_preds/3, xav_air_map_inter/2, xav_air_init_dom_loop/3, xav_air_inter_preds/4, xav_air_dom_pass/5, xav_air_rpo_loop/4, xav_air_dom_fixpt/6, xav_air_reg_defs_loop/8, xav_air_reg_insts_defs/7, xav_air_collect_all_defs/6, xav_air_check_uses_list/8, xav_air_check_blk_dom_insts/8, xav_air_check_all_dom/6, xav_air_inst_is_safepoint_p/2, xav_air_is_any_call_p/1, xav_air_p1_check_poisoned/4, xav_air_p1_check_call_args/5, xav_air_p1_add_dsts/4, xav_air_p1_step_insts/7, xav_air_p1_del_dsts/2, xav_air_p1_st_merge/2, xav_air_p1_st_eq_p/2, xav_air_p1_add_param_ptrs/2, xav_air_p1_prop_succs/5, xav_air_term_is_safepoint_p/2, xav_air_p1_step_bound/2, xav_air_p1_wl_loop/7, xav_air_tgts_to_ids/3, xav_air_index_blks_m/2, xav_air_count_ptr_vals/1, xav_air_op_rows/0, xav_air_build_op_map/2, xav_air_tc_slot_rows/0, xav_air_tc_slot_row/2, xav_air_builtin_clo_names/0, xav_air_build_str_set/2, xav_air_bi_alias_p/1, xav_air_var_opnd_p/1, xav_air_valid_ty_p/1, xav_air_raw_int_ty_p/1, xav_air_bitcast_bytes/1, xav_air_ty_in_p/2, xav_air_ty_name/1, xav_air_opnd_ty/2, xav_air_nth_opnd/2, xav_air_opnd_in_err/4, xav_air_opnds_in_err/5, xav_air_dst1_err/3, xav_air_dsts_in_err/3, xav_air_no_dst_err/2, xav_air_dsts_valid_err/2, xav_air_has_ptr_dst_p/1, xav_air_lead_ty/1, xav_air_after_ty/1, xav_air_kind_opnd_p/1, xav_air_struct_kind/2, xav_air_sym_opnd_p/1, xav_air_int_imm_p/1, xav_air_op_family_p/2, xav_air_type0_op_p/1, xav_air_mem_load_op_p/1, xav_air_mem_base_op_p/1, xav_air_raw_int_op_p/1, xav_air_ovf_op_p/1, xav_air_int_cmp_op_p/1, xav_air_h_pred_op_p/1, xav_air_h_val_op_p/1, xav_air_has_ptr_type_arg_p/1, xav_air_mem_value_err/5, xav_air_mem_typing_err/4, xav_air_tc_slot_name/1, xav_air_tc_idx_err/5, xav_air_tc_store_val_err/5, xav_air_tc_typing_err/4, xav_air_conv_typing_err/4, xav_air_l_misc_typing_err/4, xav_air_l_typing_err/4, xav_air_h_typing_err/4, xav_air_v_typing_err/4, xav_air_opnds_match_err/6, xav_air_dsts_match_err/3, xav_air_callee_name/1, xav_air_direct_sig/3, xav_air_all_val_tys_p/1, xav_air_ext_args_err/5, xav_air_ext_call_typing_err/4, xav_air_call_typing_err/5, xav_air_clo_new_err/4, xav_air_op_typing_err/6, xav_air_ptr_opnd_pos_ok_p/3, xav_air_ptr_opnds_err/5, xav_air_ptr_dst_ok_p/3, xav_air_clauses_ffi_cap_p/1, xav_air_fn_has_ffi_cap_p/1, xav_air_check_inst_types/3, xav_air_edges_types_err/5, xav_air_has_ty_p/2, xav_air_ret_guard_kind_p/1, xav_air_clause_attr/2, xav_air_rt_returns_val_p/2, xav_air_tailcall_types_err/4, xav_air_trap_kind_norm/1, xav_air_leaf_bail_err/1, xav_air_fn_priv_attr_err/2, xav_air_check_term_types/3, xav_air_check_blks_types/3, xav_air_check_insts_types/3, xav_air_pair_tys/2, xav_air_blk_param_tys/2, xav_air_result_tys/2, xav_air_sig_tys_err_opts/3, xav_air_sig_tys_err/2, xav_air_blk_params_valid_err/2, xav_air_fn_sig_err_opts/5, xav_air_fn_sig_err/4, xav_air_collect_sigs/2, xav_air_mod_privileged_p/1, xav_air_items_privileged_p/1, xav_air_verify_fn_form/3, xav_air_p1_add_param_ptrs_all/2, xav_air_init_fp_map/3, xav_air_init_fp_ty/2, xav_air_scan_mod_items/3, xav_air_verify_fns_loop/4, xav_air_eff_raw_inst_sp_p/2, xav_air_eff_scan_stmts/2, xav_air_eff_scan_blks/2, xav_air_eff_fn_body_sp_p/2, xav_air_eff_pass/3, xav_air_eff_fixpt/3, xav_air_verify_mod/1, xav_air_verify_mod_ex/3, xav_air_verify_mod_opts/2]).

%% Normalize symbol/string identifier to lowercase string (nil for non-ident)
xav_air_id(X) ->
    case is_atom(X) of
        true -> al_str(X);
        false -> case is_list(X) of
            true -> string:lowercase(X);
            false -> nil
        end
    end.

%% Recognized AIR block terminators
% -spec xav_air_term_op_p(any()) -> boolean().
xav_air_term_op_p(Op) ->
    (is_list(Op) andalso
        ((Op =:= "jump") orelse
            (Op =:= "br") orelse
            (Op =:= "switch") orelse
            (Op =:= "ret") orelse
            (Op =:= "tailcall") orelse
            (Op =:= "tailcall.u") orelse
            (Op =:= "tailcall.clo") orelse
            (Op =:= "tailcall.rt") orelse
            (Op =:= "h.catch-ret") orelse
            (Op =:= "trap") orelse
            (Op =:= "unreachable"))).

%% Tail clauses emitted at end of instructions / terminators by xa-air-print-mod
% -spec xav_air_tail_clause_p(any()) -> boolean().
xav_air_tail_clause_p(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            begin
                H = xav_air_id(al_car(X)),
                ((not (H =:= nil orelse H =:= [])) andalso
                    ((H =:= "facts") orelse
                        (H =:= "src") orelse
                        (H =:= "ord") orelse
                        (H =:= "reuse") orelse
                        (H =:= "cap") orelse
                        (H =:= "eff") orelse
                        (H =:= "attr") orelse
                        (H =:= "attrs")))
            end;
        false -> nil
    end.

%% Verify every element of a list of AIR clauses or subforms is either atomic or a proper list.
% -spec xav_air_clauses_proper_p(any()) -> boolean().
xav_air_clauses_proper_p(Cls) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> true;
        false -> case (not (is_list(Cls) andalso Cls =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(Cls)) andalso (xav_list_len(al_car(Cls)) < 0)) of
                true -> nil;
                false -> xav_air_clauses_proper_p(al_cdr(Cls))
            end
        end
    end.

%% Strip trailing (facts ...) / (src ...) / (attr ...) clauses, returning (values ok-p core-args clauses err).
% -spec xav_air_split_clauses_loop(any(), list(), list()) -> any().
xav_air_split_clauses_loop(Xs, Args, Cls) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, true, lists:reverse(Args), lists:reverse(Cls), nil};
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> {values, nil, nil, nil, "malformed AIR instruction (dotted tail)"};
            false -> X = al_car(Xs),
            case al_truthy(xav_air_tail_clause_p(X)) of
                true -> case ((xav_list_len(X) < 1) orelse (not al_truthy(xav_air_clauses_proper_p(al_cdr(X))))) of
                    true -> {values, nil, nil, nil, "malformed AIR tail clause (dotted tail)"};
                    false -> xav_air_split_clauses_loop(al_cdr(Xs), Args, al_cons(X, Cls))
                end;
                false -> case ((is_list(X) andalso X =/= []) andalso
                    ((xav_air_id(al_car(X)) =:= "blk") orelse (xav_air_id(al_car(X)) =:= "default")) andalso
                    (xav_list_len(X) < 2)) of
                    true -> {values, nil, nil, nil, "malformed AIR block/default operand (dotted tail)"};
                    false -> xav_air_split_clauses_loop(al_cdr(Xs), al_cons(X, Args), Cls)
                end
            end
        end
    end.

%% Check whether clause list contains (attr key val) or bare key inside (attrs ...).
% -spec xav_air_clauses_has_attr_p(any(), string()) -> boolean().
xav_air_clauses_has_attr_p(Cls, Key) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> nil;
        false ->
            C = al_car(Cls),
            H = case (is_list(C) andalso C =/= []) of
                true -> xav_air_id(al_car(C));
                false -> nil
            end,
            case ((H =:= "attr") andalso al_pairp(al_cdr(C)) andalso (xav_air_id(al_nth(1, C)) =:= Key)) of
                true -> case al_pairp(al_cdr(al_cdr(C))) of
                    true -> (not al_null(al_nth(2, C)));
                    false -> true
                end;
                false -> case ((H =:= "attrs") andalso al_pairp(al_cdr(C))) of
                    true -> case al_truthy(xav_air_list_has_id_p(al_cdr(C), Key)) of
                        true -> true;
                        false -> xav_air_clauses_has_attr_p(al_cdr(Cls), Key)
                    end;
                    false -> xav_air_clauses_has_attr_p(al_cdr(Cls), Key)
                end
            end
    end.

%% Check whether an AIR attribute list contains `key` as a bare flag or as a truthy `(key val)` pair.
% -spec xav_air_list_has_id_p(any(), string()) -> boolean().
xav_air_list_has_id_p(Xs, Key) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (xav_air_id(al_car(Xs)) =:= Key) of
            true -> true;
            false -> case (al_pairp(al_car(Xs)) andalso (xav_air_id(al_car(al_car(Xs))) =:= Key)) of
                true -> case al_pairp(al_cdr(al_car(Xs))) of
                    true -> (not al_null(al_nth(1, al_car(Xs))));
                    false -> true
                end;
                false -> xav_air_list_has_id_p(al_cdr(Xs), Key)
            end
        end
    end.

%% Extract effect names from function attrs list ((effects ...) ...).
% -spec xav_air_fn_has_alloc_eff_p(any()) -> boolean().
xav_air_fn_has_alloc_eff_p(Attrs) ->
    case (not (is_list(Attrs) andalso Attrs =/= [])) of
        true -> nil;
        false ->
            A = al_car(Attrs),
            H = case (is_list(A) andalso A =/= []) of
                true -> xav_air_id(al_car(A));
                false -> nil
            end,
            case (H =:= "effects") of
                true ->
                    case xav_air_list_has_id_p(al_cdr(A), "alloc") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case xav_air_list_has_id_p(al_cdr(A), "move") of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xav_air_list_has_id_p(al_cdr(A), "hp")
                            end
                    end;
                false -> xav_air_fn_has_alloc_eff_p(al_cdr(Attrs))
            end
    end.

%% Parse type forms, preserving lane type and count for vector operations with mixed shapes.
% -spec xav_air_type_str(any()) -> string().
xav_air_type_str(Ty) ->
    case (is_atom(Ty) orelse is_list(Ty)) of
        true -> S = case is_atom(Ty) of
            true -> al_str(Ty);
            false -> string:lowercase(Ty)
        end,
        case al_truthy(xav_air_vec_ty_p(S)) of
            true -> "unknown";
            false -> S
        end;
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
            (xav_list_len(Ty) =:= 3) andalso
            ((xav_air_id(al_car(Ty)) =:= "v") orelse (xav_air_id(al_car(Ty)) =:= "vec")) andalso
            al_truthy(xav_air_ty_in_p(xav_air_id(al_nth(1, Ty)), "scalar")) andalso
            al_truthy(fixnump(al_nth(2, Ty))) andalso
            (al_nth(2, Ty) > 0)) of
            true -> ("vec:" ++ xav_air_id(al_nth(1, Ty)) ++ ":" ++ al_str(al_nth(2, Ty)));
            false -> "unknown"
        end
    end.

%% Parse parameter list ((name ty ...) ...) -> (values ok-p ((name . ty-str) ...) err)
% -spec xav_air_parse_params_loop(any(), xai_str_pair_list()) -> any().
xav_air_parse_params_loop(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> {values, true, lists:reverse(Acc), nil};
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> {values, nil, nil, "malformed AIR parameter list (dotted tail)"};
            false -> P = al_car(Ps),
            case (is_atom(P) andalso (not (P =:= nil orelse P =:= [])) andalso (not (P =:= true))) of
                true -> xav_air_parse_params_loop(al_cdr(Ps), al_cons(al_cons(al_str(P), "val"), Acc));
                false -> case ((is_list(P) andalso P =/= []) andalso (xav_list_len(P) >= 2)) of
                    true -> Nm = xav_air_id(al_nth(0, P)),
                    case ((Nm =:= nil orelse Nm =:= []) orelse (Nm =:= "t")) of
                        true -> {values, nil, nil, "invalid AIR parameter name"};
                        false -> xav_air_parse_params_loop(al_cdr(Ps), al_cons(al_cons(Nm, xav_air_type_str(al_nth(1, P))), Acc))
                    end;
                    false -> {values, nil, nil, "malformed AIR parameter"}
                end
            end
        end
    end.

%% Parse instruction destination spec: either (v ty ...) or ((v1 t1 ...) (v2 t2 ...) ...)
xav_air_parse_dsts(Dspec) ->
    case (not (is_list(Dspec) andalso Dspec =/= [])) of
        true -> {values, nil, nil, "malformed '=' destination"};
        false -> case al_pairp(al_car(Dspec)) of
            true -> xav_air_parse_params_loop(Dspec, nil);
            false -> case (xav_list_len(Dspec) < 2) of
                true -> {values, nil, nil, "malformed single '=' destination"};
                false ->
                    Nm = xav_air_id(al_nth(0, Dspec)),
                    case ((Nm =:= nil orelse Nm =:= []) orelse (Nm =:= "t")) of
                        true -> {values, nil, nil, "invalid '=' destination name"};
                        false -> {values, true, [al_cons(Nm, xav_air_type_str(al_nth(1, Dspec)))], nil}
                    end
            end
        end
    end.

%% Validate the 2 leading metadata operands `(sym C_NAME) (i nfixed)` for `call.ext` and `call.ext.raw`.
xav_air_check_call_ext_args(Op, Args) ->
    case (not ((Op =:= "call.ext") orelse (Op =:= "call.ext.raw"))) of
        true -> nil;
        false -> case (xav_list_len(Args) < 2) of
            true -> (Op ++ " requires at least 2 metadata operands: (sym C_NAME) (i nfixed)");
            false -> A0 = al_nth(0, Args),
            A1 = al_nth(1, Args),
            case (not ((is_list(A0) andalso A0 =/= []) andalso
                (xav_air_id(al_car(A0)) =:= "sym") andalso
                al_pairp(al_cdr(A0)) andalso
                al_null(al_cdr(al_cdr(A0))) andalso
                (is_atom(al_nth(1, A0)) orelse is_list(al_nth(1, A0))))) of
                true -> (Op ++ " operand 0 must be (sym C_NAME)");
                false -> case (not ((is_list(A1) andalso A1 =/= []) andalso
                    (xav_air_id(al_car(A1)) =:= "i") andalso
                    al_pairp(al_cdr(A1)) andalso
                    al_null(al_cdr(al_cdr(A1))) andalso
                    is_number(al_nth(1, A1)) andalso
                    (al_nth(1, A1) >= 0))) of
                    true -> (Op ++ " operand 1 must be non-negative (i nfixed)");
                    false -> nil
                end
            end
        end
    end.

%% Parse a single AIR instruction form -> (values ok-p (list dsts op args clauses) err)
xav_air_parse_inst(Form) ->
    case ((not (is_list(Form) andalso Form =/= [])) orelse (xav_list_len(Form) < 1)) of
        true -> {values, nil, nil, "AIR instruction is not a proper list"};
        false ->
            Hd = xav_air_id(al_car(Form)),
            case (Hd =:= "=") of
                true -> case (xav_list_len(Form) < 3) of
                    true -> {values, nil, nil, "malformed '=' instruction"};
                    false ->
                        {values, OkD, Dsts, ErrD} = xav_air_parse_dsts(al_nth(1, Form)),
                        case (OkD =:= nil orelse OkD =:= []) of
                            true -> {values, nil, nil, ErrD};
                            false ->
                                Rhs = al_nth(2, Form),
                                Tcls = al_cdr(al_cdr(al_cdr(Form))),
                                case ((not (is_list(Rhs) andalso Rhs =/= [])) orelse (xav_list_len(Rhs) < 1)) of
                                    true -> {values, nil, nil, "malformed '=' RHS"};
                                    false -> case (not al_truthy(xav_air_clauses_proper_p(Tcls))) of
                                        true -> {values, nil, nil, "malformed '=' trailing clause (dotted tail)"};
                                        false -> Op = xav_air_id(al_car(Rhs)),
                                        case (Op =:= nil orelse Op =:= []) of
                                            true -> {values, nil, nil, "missing op in '=' RHS"};
                                            false ->
                                                {values, OkS, Args, Cls0, ErrS} = xav_air_split_clauses_loop(al_cdr(Rhs), nil, nil),
                                                case (OkS =:= nil orelse OkS =:= []) of
                                                    true -> {values, nil, nil, ErrS};
                                                    false ->
                                                        CeErr = xav_air_check_call_ext_args(Op, Args),
                                                        case (not (CeErr =:= nil orelse CeErr =:= [])) of
                                                            true -> {values, nil, nil, CeErr};
                                                            false -> {values, true, [Dsts, Op, Args, xav_append_fast(Cls0, Tcls)], nil}
                                                        end
                                                end
                                        end
                                    end
                                end
                        end
                end;
                false -> case (Hd =:= nil orelse Hd =:= []) of
                    true -> {values, nil, nil, "missing op in AIR instruction"};
                    false -> {values, OkS_1, Args_1, Cls, ErrS_1} = xav_air_split_clauses_loop(al_cdr(Form), nil, nil),
                    case (OkS_1 =:= nil orelse OkS_1 =:= []) of
                        true -> {values, nil, nil, ErrS_1};
                        false ->
                            CeErr_1 = xav_air_check_call_ext_args(Hd, Args_1),
                            case (not (CeErr_1 =:= nil orelse CeErr_1 =:= [])) of
                                true -> {values, nil, nil, CeErr_1};
                                false -> {values, true, [nil, Hd, Args_1, Cls], nil}
                            end
                    end
                end
            end
    end.

%% Parse block-ref in br/switch: bare sym or (bname arg...) -> (values ok-p (cons bname args) err)
xav_air_parse_blk_ref(X) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= [])) andalso (not (X =:= true))) of
        true -> {values, true, [al_str(X)], nil};
        false -> case ((is_list(X) andalso X =/= []) andalso
            (xav_list_len(X) >= 1) andalso
            (not al_null(xav_air_id(al_car(X))))) of
            true -> {values, true, al_cons(xav_air_id(al_car(X)), al_cdr(X)), nil};
            false -> {values, nil, nil, "malformed block reference"}
        end
    end.

%% Extract all SSA variable names (strings) referenced by a single AIR operand
% -spec xav_air_opnd_vars(any(), xai_str_list()) -> xai_str_list().
xav_air_opnd_vars(X, Acc) ->
    case ((X =:= nil orelse X =:= []) orelse (X =:= true) orelse is_number(X) orelse is_list(X)) of
        true -> Acc;
        false -> case is_atom(X) of
            true -> al_cons(al_str(X), Acc);
            false -> case (is_list(X) andalso X =/= []) of
                true -> H = xav_air_id(al_car(X)),
                case ((H =:= "i") orelse
                    (H =:= "f") orelse
                    (H =:= "sym") orelse
                    (H =:= "str") orelse
                    (H =:= "data") orelse
                    (H =:= "type") orelse
                    (H =:= "kind") orelse
                    (H =:= "fact") orelse
                    (H =:= "facts") orelse
                    (H =:= "src") orelse
                    (H =:= "ord") orelse
                    (H =:= "reuse") orelse
                    (H =:= "cap") orelse
                    (H =:= "eff") orelse
                    (H =:= "attr") orelse
                    (H =:= "attrs")) of
                    true -> Acc;
                    false -> case (H =:= "blk") of
                        true -> case (al_pairp(al_cdr(X)) andalso al_pairp(al_cdr(al_cdr(X)))) of
                            true -> xav_air_opnds_vars_loop(al_cdr(al_cdr(X)), Acc);
                            false -> Acc
                        end;
                        false -> case (H =:= "default") of
                            true -> case (al_pairp(al_cdr(X)) andalso al_pairp(al_nth(1, X))) of
                                true -> xav_air_opnds_vars_loop(al_cdr(al_nth(1, X)), Acc);
                                false -> Acc
                            end;
                            false -> Acc
                        end
                    end
                end;
                false -> Acc
            end
        end
    end.

%% Collect all SSA value-variable names referenced across a list of AIR instruction operands into `acc`.
% -spec xav_air_opnds_vars_loop(any(), xai_str_list()) -> xai_str_list().
xav_air_opnds_vars_loop(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> xav_air_opnds_vars_loop(al_cdr(Xs), xav_air_opnd_vars(al_car(Xs), Acc))
    end.

%% Extract all (blk bname arg...) handler/branch block refs embedded in instruction args
% -spec xav_air_collect_blk_opnds_loop(any(), list({string(), list()})) -> list({string(), list()}).
xav_air_collect_blk_opnds_loop(Args, Acc) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(Args),
            case ((is_list(X) andalso X =/= []) andalso
                (xav_air_id(al_car(X)) =:= "blk") andalso
                (xav_list_len(X) >= 2)) of
                true ->
                    Bn = xav_air_id(al_nth(1, X)),
                    xav_air_collect_blk_opnds_loop(
                        al_cdr(Args),
                        case (Bn =:= nil orelse Bn =:= []) of
                            true -> Acc;
                            false -> al_cons(al_cons(Bn, al_cdr(al_cdr(X))), Acc)
                        end
                    );
                false -> xav_air_collect_blk_opnds_loop(al_cdr(Args), Acc)
            end
    end.

%% Extract switch arm targets: ((k1 tgt1) ...) -> (values ok-p ((bname . args) ...) err)
% -spec xav_air_parse_sw_arms(any(), any()) -> any().
xav_air_parse_sw_arms(Arms, Acc) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> {values, true, lists:reverse(Acc), nil};
        false -> case (not (is_list(Arms) andalso Arms =/= [])) of
            true -> {values, nil, nil, "malformed switch arms list (dotted tail)"};
            false -> A = al_car(Arms),
            case (not ((is_list(A) andalso A =/= []) andalso (xav_list_len(A) =:= 2))) of
                true -> {values, nil, nil, "malformed switch arm"};
                false ->
                    {values, OkR, Bref, ErrR} = xav_air_parse_blk_ref(al_nth(1, A)),
                    case (OkR =:= nil orelse OkR =:= []) of
                        true -> {values, nil, nil, ErrR};
                        false -> xav_air_parse_sw_arms(al_cdr(Arms), al_cons(Bref, Acc))
                    end
            end
        end
    end.

%% Extract terminator CFG targets and value operands:
%% Returns (values ok-p targets-list val-vars err)
%% where targets-list is list of (cons bname arg-list)
xav_air_term_info(Term) ->
    Op = al_nth(1, Term),
    Args = al_nth(2, Term),
    case (Op =:= "jump") of
        true -> case (Args =:= nil orelse Args =:= []) of
            true -> {values, nil, nil, nil, "jump missing target block"};
            false ->
                Bn = xav_air_id(al_car(Args)),
                Bargs = al_cdr(Args),
                case (Bn =:= nil orelse Bn =:= []) of
                    true -> {values, nil, nil, nil, "jump target must be block name"};
                    false -> {values, true, [al_cons(Bn, Bargs)], xav_air_opnds_vars_loop(Bargs, nil), nil}
                end
        end;
        false -> case (Op =:= "br") of
            true -> case (not (xav_list_len(Args) =:= 3)) of
                true -> {values, nil, nil, nil, "br requires (br cond then-tgt else-tgt)"};
                false ->
                    {values, Ok1, R1, E1} = xav_air_parse_blk_ref(al_nth(1, Args)),
                    case (Ok1 =:= nil orelse Ok1 =:= []) of
                        true -> {values, nil, nil, nil, ("br then target: " ++ E1)};
                        false ->
                            {values, Ok2, R2, E2} = xav_air_parse_blk_ref(al_nth(2, Args)),
                            case (Ok2 =:= nil orelse Ok2 =:= []) of
                                true -> {values, nil, nil, nil, ("br else target: " ++ E2)};
                                false ->
                                    V0 = xav_air_opnd_vars(al_nth(0, Args), nil),
                                    V1 = xav_air_opnds_vars_loop(al_cdr(R1), V0),
                                    V2 = xav_air_opnds_vars_loop(al_cdr(R2), V1),
                                    {values, true, [R1, R2], V2, nil}
                            end
                    end
            end;
            false -> case (Op =:= "switch") of
                true -> case (xav_list_len(Args) < 3) of
                    true -> {values, nil, nil, nil, "switch requires val, arms, and default"};
                    false ->
                        ValOp = al_nth(0, Args),
                        ArmsForm = al_nth(1, Args),
                        DefForm = al_nth(2, Args),
                        case (not ((is_list(DefForm) andalso DefForm =/= []) andalso
                            (xav_air_id(al_car(DefForm)) =:= "default") andalso
                            al_pairp(al_cdr(DefForm)))) of
                            true -> {values, nil, nil, nil, "switch missing (default <blk>)"};
                            false ->
                                {values, OkA, Arefs, ErrA} = case (ArmsForm =:= nil orelse ArmsForm =:= []) of
                                    true -> {values, true, nil, nil};
                                    false -> xav_air_parse_sw_arms(ArmsForm, nil)
                                end,
                                case (OkA =:= nil orelse OkA =:= []) of
                                    true -> {values, nil, nil, nil, ErrA};
                                    false ->
                                        {values, OkD, Dref, ErrD} = xav_air_parse_blk_ref(al_nth(1, DefForm)),
                                        case (OkD =:= nil orelse OkD =:= []) of
                                            true -> {values, nil, nil, nil, ("switch default target: " ++ ErrD)};
                                            false ->
                                                Tgts = al_cons(Dref, Arefs),
                                                V0_1 = xav_air_opnd_vars(ValOp, nil),
                                                Vs = xav_air_collect_tgts_vars(Tgts, V0_1),
                                                {values, true, Tgts, Vs, nil}
                                        end
                                end
                        end
                end;
                false -> case ((Op =:= "ret") orelse
                    (Op =:= "tailcall") orelse
                    (Op =:= "tailcall.u") orelse
                    (Op =:= "tailcall.clo") orelse
                    (Op =:= "tailcall.rt") orelse
                    (Op =:= "h.catch-ret") orelse
                    (Op =:= "trap") orelse
                    (Op =:= "unreachable")) of
                    true -> {values, true, nil, xav_air_opnds_vars_loop(Args, nil), nil};
                    false -> {values, nil, nil, nil, ("invalid terminator op: " ++ Op)}
                end
            end
        end
    end.

%% Collect all SSA argument variables passed along a terminator's list of `(target-block . args)` jump edges.
% -spec xav_air_collect_tgts_vars(list({string(), list()}), xai_str_list()) -> xai_str_list().
xav_air_collect_tgts_vars(Tgts, Acc) ->
    case (Tgts =:= nil orelse Tgts =:= []) of
        true -> Acc;
        false -> xav_air_collect_tgts_vars(al_cdr(Tgts), xav_air_opnds_vars_loop(al_cdr(al_car(Tgts)), Acc))
    end.

%% Parse all blocks of a function:
%% Returns (values ok-p blks-list bname->id bname->arity err)
%% Each parsed block is: (list bid bname bparams insts-list term)
% -spec xav_air_parse_blk_body(any(), list(), string(), string()) -> any().
xav_air_parse_blk_body(Forms, InstsAcc, FnName, Bname) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> {values, nil, nil, nil, (FnName ++ "/" ++ Bname ++ ": empty block missing terminator")};
        false -> case (not (is_list(Forms) andalso Forms =/= [])) of
            true -> {values, nil, nil, nil, (FnName ++ "/" ++ Bname ++ ": malformed block body (dotted tail)")};
            false -> F = al_car(Forms),
            Rem = al_cdr(Forms),
            {values, OkI, Pi, ErrI} = xav_air_parse_inst(F),
            case (OkI =:= nil orelse OkI =:= []) of
                true -> {values, nil, nil, nil, (FnName ++ "/" ++ Bname ++ ": " ++ ErrI)};
                false ->
                    Op = al_nth(1, Pi),
                    HasDsts = (not al_null(al_nth(0, Pi))),
                    case (Rem =:= nil orelse Rem =:= []) of
                        true -> case (al_truthy(HasDsts) orelse (not al_truthy(xav_air_term_op_p(Op)))) of
                            true -> {values, nil, nil, nil, (FnName ++ "/" ++ Bname ++ ": block does not end in a valid terminator (got " ++ Op ++ ")")};
                            false -> {values, true, lists:reverse(InstsAcc), Pi, nil}
                        end;
                        false -> case (not (is_list(Rem) andalso Rem =/= [])) of
                            true -> {values, nil, nil, nil, (FnName ++ "/" ++ Bname ++ ": malformed block body (dotted tail)")};
                            false -> case ((not al_truthy(HasDsts)) andalso al_truthy(xav_air_term_op_p(Op))) of
                                true -> {values, nil, nil, nil, (FnName ++ "/" ++ Bname ++ ": terminator '" ++ Op ++ "' in middle of block")};
                                false -> xav_air_parse_blk_body(Rem, al_cons(Pi, InstsAcc), FnName, Bname)
                            end
                        end
                    end
            end
        end
    end.

%% Return true when a block's `(attrs ...)` clause list contains the `handler` attribute.
% -spec xav_air_battrs_has_handler_p(list()) -> boolean().
xav_air_battrs_has_handler_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            A = al_car(Xs),
            ((xav_air_id(A) =:= "handler") orelse
                ((is_list(A) andalso A =/= []) andalso (xav_air_id(al_car(A)) =:= "handler")))
        end) of
            true -> true;
            false -> xav_air_battrs_has_handler_p(al_cdr(Xs))
        end
    end.

%% Return true when every parsed block parameter `(name . ty-str)` has type `"val"`.
% -spec xav_air_all_val_params_p(xai_str_pair_list()) -> boolean().
xav_air_all_val_params_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case (al_cdr(al_car(Ps)) =:= "val") of
            true -> xav_air_all_val_params_p(al_cdr(Ps));
            false -> nil
        end
    end.

%% Parse an AIR function's `(block <name> (<params>...) ...)` list, rejecting duplicate names or empty functions
%% while populating block ID, arity, and `(is-handler . all-val-p)` metadata maps.
% -spec xav_air_parse_blocks_loop(any(), integer(), list(), xai_str_int_map(), xai_str_int_map(), xai_blk_meta_map(), string()) -> any().
xav_air_parse_blocks_loop(Forms, Bid, Blks, B2i, B2a, B2h, FnName) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> case (Bid =:= 0) of
            true -> {values, nil, nil, nil, nil, nil, (FnName ++ ": function has zero blocks")};
            false -> {values, true, lists:reverse(Blks), B2i, B2a, B2h, nil}
        end;
        false -> case (not (is_list(Forms) andalso Forms =/= [])) of
            true -> {values, nil, nil, nil, nil, nil, (FnName ++ ": malformed block list (dotted tail)")};
            false -> F = al_car(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso
                (xav_air_id(al_car(F)) =:= "block") andalso
                al_pairp(al_cdr(F)) andalso
                al_pairp(al_cdr(al_cdr(F))))) of
                true -> {values, nil, nil, nil, nil, nil, (FnName ++ ": expected (block <name> (<params>...) ...)")};
                false ->
                    Bname = xav_air_id(al_nth(1, F)),
                    Pform = al_nth(2, F),
                    Body0 = al_cdr(al_cdr(al_cdr(F))),
                    case (Bname =:= nil orelse Bname =:= []) of
                        true -> {values, nil, nil, nil, nil, nil, (FnName ++ ": invalid block name")};
                        false -> case maps:is_key(Bname, B2i) of
                            true -> {values, nil, nil, nil, nil, nil, (FnName ++ ": duplicate block name " ++ Bname)};
                            false -> {values, OkP, Bparams, ErrP} = case (Pform =:= nil orelse Pform =:= []) of
                                true -> {values, true, nil, nil};
                                false -> xav_air_parse_params_loop(Pform, nil)
                            end,
                            case (OkP =:= nil orelse OkP =:= []) of
                                true -> {values, nil, nil, nil, nil, nil, (FnName ++ "/" ++ Bname ++ ": " ++ ErrP)};
                                false ->
                                    HasBattrs = ((is_list(Body0) andalso Body0 =/= []) andalso
                                        al_pairp(al_car(Body0)) andalso
                                        (xav_air_id(al_car(al_car(Body0))) =:= "attrs")),
                                    case (al_truthy(HasBattrs) andalso
                                        ((xav_list_len(al_car(Body0)) < 1) orelse
                                            (not al_truthy(xav_air_clauses_proper_p(al_cdr(al_car(Body0))))))) of
                                        true -> {values, nil, nil, nil, nil, nil, (FnName ++ "/" ++ Bname ++ ": malformed block (attrs ...)")};
                                        false ->
                                            IsHnd = case al_truthy(HasBattrs) of
                                                true -> xav_air_battrs_has_handler_p(al_cdr(al_car(Body0)));
                                                false -> nil
                                            end,
                                            AllVal = xav_air_all_val_params_p(Bparams),
                                            Body = case al_truthy(HasBattrs) of
                                                true -> al_cdr(Body0);
                                                false -> Body0
                                            end,
                                            {values, OkB, Insts, Term, ErrB} = xav_air_parse_blk_body(Body, nil, FnName, Bname),
                                            case (OkB =:= nil orelse OkB =:= []) of
                                                true -> {values, nil, nil, nil, nil, nil, ErrB};
                                                false ->
                                                    xav_air_parse_blocks_loop(
                                                        al_cdr(Forms),
                                                        al_wrap((Bid + 1)),
                                                        al_cons([Bid, Bname, Bparams, Insts, Term], Blks),
                                                        al_put(B2i, Bname, Bid),
                                                        al_put(B2a, Bname, xav_list_len(Bparams)),
                                                        al_put(B2h, Bname, al_cons(IsHnd, AllVal)),
                                                        FnName
                                                    )
                                            end
                                    end
                            end
                        end
                    end
            end
        end
    end.

%% Check all block targets in a block (terminator or embedded `(blk ...)` ops) & build succs/preds.
%% When `allow-omit-p` is true (`h.catch.enter` handler targets), the target must carry `(attrs handler)`
%% and an empty argument list is accepted only when every target block parameter has type `val`.
% -spec xav_air_check_tgt_list(list({string(), list()}), xai_str_int_map(), xai_str_int_map(), xai_blk_meta_map(), string(), string(), boolean(), xai_int_list()) -> any().
xav_air_check_tgt_list(Tgts, B2i, B2a, B2h, FnName, Bname, AllowOmitP, SuccsAcc) ->
    case (Tgts =:= nil orelse Tgts =:= []) of
        true -> {values, true, lists:reverse(SuccsAcc), nil};
        false ->
            T1 = al_car(Tgts),
            Tn = al_car(T1),
            Targs = al_cdr(T1),
            case (not maps:is_key(Tn, B2i)) of
                true -> {values, nil, nil, (FnName ++ "/" ++ Bname ++ ": branch/jump to non-existent block '" ++ Tn ++ "'")};
                false ->
                    Hm = al_map_get_or(B2h, Tn, [nil]),
                    case (al_truthy(AllowOmitP) andalso (not al_truthy(al_car(Hm)))) of
                        true -> {values, nil, nil, (FnName ++ "/" ++ Bname ++ ": h.catch.enter target '" ++ Tn ++ "' must carry (attrs handler)")};
                        false -> case ((not (al_truthy(AllowOmitP) andalso
                                (Targs =:= nil orelse Targs =:= []) andalso
                                al_truthy(al_cdr(Hm)))) andalso
                            (not (xav_list_len(Targs) =:= maps:get(Tn, B2a, nil)))) of
                            true -> {values, nil, nil, (FnName ++ "/" ++ Bname ++ ": block arg arity mismatch to '" ++ Tn ++ "' (got " ++ al_str(xav_list_len(Targs)) ++ ", want " ++ al_str(maps:get(Tn, B2a, nil)) ++ ")")};
                            false -> xav_air_check_tgt_list(
                                al_cdr(Tgts),
                                B2i,
                                B2a,
                                B2h,
                                FnName,
                                Bname,
                                AllowOmitP,
                                al_cons(maps:get(Tn, B2i, nil), SuccsAcc)
                            )
                        end
                    end
            end
    end.

%% Extract all block-reference operands (e.g. exception/catch handler targets) embedded inside a block's non-terminator instructions.
% -spec xav_air_collect_inst_blk_refs(list(), list({string(), list()})) -> list({string(), list()}).
xav_air_collect_inst_blk_refs(Insts, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Acc;
        false ->
            xav_air_collect_inst_blk_refs(
                al_cdr(Insts),
                xav_append_fast(xav_air_collect_blk_opnds_loop(al_nth(2, al_car(Insts)), nil), Acc)
            )
    end.

%% Partition embedded `(blk ...)` operands in non-terminator instructions into `(catch-targets . other-targets)`.
% -spec xav_air_partition_inst_blk_refs(list(), list({string(), list()}), list({string(), list()})) -> {list({string(), list()}), list({string(), list()})}.
xav_air_partition_inst_blk_refs(Insts, Hacc, Oacc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> al_cons(Hacc, Oacc);
        false ->
            Ins = al_car(Insts),
            Op = al_nth(1, Ins),
            Refs = xav_air_collect_blk_opnds_loop(al_nth(2, Ins), nil),
            case (Op =:= "h.catch.enter") of
                true -> xav_air_partition_inst_blk_refs(al_cdr(Insts), xav_append_fast(Refs, Hacc), Oacc);
                false -> xav_air_partition_inst_blk_refs(al_cdr(Insts), Hacc, xav_append_fast(Refs, Oacc))
            end
    end.

%% Validate every block's terminator and instruction block-references against `b2i`/`b2a`/`b2h` and build the CFG successor and predecessor maps.
% -spec xav_air_build_cfg_loop(list(), xai_str_int_map(), xai_str_int_map(), xai_blk_meta_map(), string(), xai_int_list_map(), xai_int_list_map()) -> any().
xav_air_build_cfg_loop(Blks, B2i, B2a, B2h, FnName, SuccsM, PredsM) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> {values, true, SuccsM, PredsM, nil};
        false ->
            Blk = al_car(Blks),
            Bid = al_nth(0, Blk),
            Bname = al_nth(1, Blk),
            Insts = al_nth(3, Blk),
            Term = al_nth(4, Blk),
            {values, OkT, Ttgts, _Tv, ErrT} = xav_air_term_info(Term),
            case (OkT =:= nil orelse OkT =:= []) of
                true -> {values, nil, SuccsM, PredsM, (FnName ++ "/" ++ Bname ++ ": " ++ ErrT)};
                false ->
                    Irefs = xav_air_partition_inst_blk_refs(Insts, nil, nil),
                    Htgts = al_car(Irefs),
                    Otgts = al_cdr(Irefs),
                    {values, OkS, Sids1, ErrS} = xav_air_check_tgt_list(xav_append_fast(Ttgts, Otgts), B2i, B2a, B2h, FnName, Bname, nil, nil),
                    case (OkS =:= nil orelse OkS =:= []) of
                        true -> {values, nil, SuccsM, PredsM, ErrS};
                        false ->
                            {values, OkH, Sids2, ErrH} = xav_air_check_tgt_list(Htgts, B2i, B2a, B2h, FnName, Bname, true, nil),
                            case (OkH =:= nil orelse OkH =:= []) of
                                true -> {values, nil, SuccsM, PredsM, ErrH};
                                false ->
                                    Sids = xav_append_fast(Sids1, Sids2),
                                    Pm2 = xav_air_add_preds(Sids, Bid, PredsM),
                                    xav_air_build_cfg_loop(al_cdr(Blks), B2i, B2a, B2h, FnName, al_put(SuccsM, Bid, Sids), Pm2)
                            end
                    end
            end
    end.

%% Record `from-b` as a CFG predecessor for each successor block ID in `sids`.
% -spec xav_air_add_preds(xai_int_list(), integer(), xai_int_list_map()) -> xai_int_list_map().
xav_air_add_preds(Sids, FromB, PredsM) ->
    case (Sids =:= nil orelse Sids =:= []) of
        true -> PredsM;
        false ->
            Sb = al_car(Sids),
            Cur = al_map_get_or(PredsM, Sb, nil),
            xav_air_add_preds(al_cdr(Sids), FromB, al_put(PredsM, Sb, al_cons(FromB, Cur)))
    end.

%% `small` minus the keys absent from the other dominator set `big`, reusing unchanged trie nodes: an unordered
%% zero-allocation traversal (map-fold), since a set intersection does not depend on the visiting order.
% local
% -spec xav_air_inter_set(xai_int_set(), xai_int_set()) -> xai_int_set().
xav_air_inter_set(Small, Big) ->
    al_map_fold(fun(Acc, K, _V) -> case maps:is_key(K, Big) of
        true -> Acc;
        false -> maps:remove(K, Acc)
    end end, Small, Small).

%% Intersect the smaller dominator set with the larger one without rebuilding it.
% -spec xav_air_map_inter(xai_int_set(), xai_int_set()) -> xai_int_set().
xav_air_map_inter(A, B) ->
    case (A =:= B) of
        true -> A;
        false -> case (al_len(A) =< al_len(B)) of
            true -> xav_air_inter_set(A, B);
            false -> xav_air_inter_set(B, A)
        end
    end.

%% Initialize dominator sets for iterative dataflow: `{0}` for the entry block and the full reachable block set for all other blocks.
% -spec xav_air_init_dom_loop(xai_int_list(), xai_int_set(), xai_dom_map()) -> xai_dom_map().
xav_air_init_dom_loop(Rblks, AllReach, DomM) ->
    case (Rblks =:= nil orelse Rblks =:= []) of
        true -> DomM;
        false ->
            B = al_car(Rblks),
            xav_air_init_dom_loop(
                al_cdr(Rblks),
                AllReach,
                al_put(DomM, B, case (B =:= 0) of
                    true -> al_put(#{}, 0, true);
                    false -> AllReach
                end)
            )
    end.

%% Intersect the current dominator sets of all reachable predecessors of a block during dominator analysis.
% -spec xav_air_inter_preds(xai_int_list(), xai_int_set(), xai_dom_map(), any()) -> any().
xav_air_inter_preds(Preds, Reach, DomM, Acc) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> Acc;
        false ->
            P = al_car(Preds),
            case (not maps:is_key(P, Reach)) of
                true -> xav_air_inter_preds(al_cdr(Preds), Reach, DomM, Acc);
                false ->
                    Dp = maps:get(P, DomM, nil),
                    xav_air_inter_preds(
                        al_cdr(Preds),
                        Reach,
                        DomM,
                        case (Acc =:= nil orelse Acc =:= []) of
                            true -> Dp;
                            false -> xav_air_map_inter(Acc, Dp)
                        end
                    )
            end
    end.

%% Run one iterative dominator update pass over reachable blocks in RPO order and report whether any block's dominator set shrank.
% -spec xav_air_dom_pass(xai_int_list(), xai_int_set(), xai_int_list_map(), xai_dom_map(), boolean()) -> any().
xav_air_dom_pass(Rblks, Reach, PredsM, DomM, Changed) ->
    case (Rblks =:= nil orelse Rblks =:= []) of
        true -> {values, DomM, Changed};
        false ->
            B = al_car(Rblks),
            case (B =:= 0) of
                true -> xav_air_dom_pass(al_cdr(Rblks), Reach, PredsM, DomM, Changed);
                false ->
                    Inter = xav_air_inter_preds(al_map_get_or(PredsM, B, nil), Reach, DomM, nil),
                    Nd = al_put(case (Inter =:= nil orelse Inter =:= []) of
    true -> #{};
    false -> Inter
end, B, true),
                    Od = maps:get(B, DomM, nil),
                    case al_truthy(xav_set_eq_p(Od, Nd)) of
                        true -> xav_air_dom_pass(al_cdr(Rblks), Reach, PredsM, DomM, Changed);
                        false -> xav_air_dom_pass(al_cdr(Rblks), Reach, PredsM, al_put(DomM, B, Nd), true)
                    end
            end
    end.

%% Iterative DFS to compute Reverse Postorder (RPO) over reachable blocks from entry 0.
%% Stack frame: (cons bid succs-rem). Returns (values rpo-list reach-map).
% -spec xav_air_rpo_loop(list(xai_rpo_frame()), xai_int_list_map(), xai_int_set(), xai_int_list()) -> any().
xav_air_rpo_loop(Stk, SuccsM, Vis, Po) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> {values, Po, Vis};
        false ->
            Top = al_car(Stk),
            B = al_car(Top),
            Srem = al_cdr(Top),
            case (Srem =:= nil orelse Srem =:= []) of
                true -> xav_air_rpo_loop(al_cdr(Stk), SuccsM, Vis, al_cons(B, Po));
                false ->
                    S = al_car(Srem),
                    Stk1 = al_cons(al_cons(B, al_cdr(Srem)), al_cdr(Stk)),
                    case maps:is_key(S, Vis) of
                        true -> xav_air_rpo_loop(Stk1, SuccsM, Vis, Po);
                        false ->
                            xav_air_rpo_loop(
                                al_cons(al_cons(S, al_map_get_or(SuccsM, S, nil)), Stk1),
                                SuccsM,
                                al_put(Vis, S, true),
                                Po
                            )
                    end
            end
    end.

%% Iterate `xav-air-dom-pass` until the AIR CFG dominator sets converge or fail closed if the iteration bound is exhausted.
% -spec xav_air_dom_fixpt(xai_int_list(), xai_int_set(), xai_int_list_map(), xai_dom_map(), integer(), string()) -> any().
xav_air_dom_fixpt(Rpo, Reach, PredsM, DomM, Iters, FnName) ->
    case (Iters =< 0) of
        true -> {values, nil, DomM, (FnName ++ ": AIR dominator fixed-point did not converge")};
        false ->
            {values, Dm2, Ch} = xav_air_dom_pass(Rpo, Reach, PredsM, DomM, nil),
            case (Ch =:= nil orelse Ch =:= []) of
                true -> {values, true, Dm2, nil};
                false -> xav_air_dom_fixpt(Rpo, Reach, PredsM, Dm2, al_wrap((Iters - 1)), FnName)
            end
    end.

%% Collect SSA defs across the function & reject duplicate defs.
%% Entry block params may mirror function params (exact same names).
%% Returns (values ok-p def-blk def-pos val-ty err)
% -spec xav_air_reg_defs_loop(xai_str_pair_list(), integer(), integer(), xai_str_int_map(), xai_str_int_map(), xai_str_str_map(), string(), xai_str_set()) -> any().
xav_air_reg_defs_loop(Defs, Bid, Pos, DefBlk, DefPos, ValTy, FnName, AllowDupM) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> {values, true, DefBlk, DefPos, ValTy, nil};
        false ->
            D = al_car(Defs),
            Nm = al_car(D),
            Ty = al_cdr(D),
            case (maps:is_key(Nm, DefBlk) andalso (not maps:is_key(Nm, AllowDupM))) of
                true -> {values, nil, DefBlk, DefPos, ValTy, (FnName ++ ": duplicate SSA definition of '" ++ Nm ++ "'")};
                false ->
                    xav_air_reg_defs_loop(
                        al_cdr(Defs),
                        Bid,
                        Pos,
                        al_put(DefBlk, Nm, Bid),
                        al_put(DefPos, Nm, Pos),
                        al_put(ValTy, Nm, Ty),
                        FnName,
                        AllowDupM
                    )
            end
    end.

%% Register every instruction destination in a block into the SSA definition block/position/type maps, rejecting duplicate SSA definitions.
% -spec xav_air_reg_insts_defs(list(), integer(), integer(), xai_str_int_map(), xai_str_int_map(), xai_str_str_map(), string()) -> any().
xav_air_reg_insts_defs(Insts, Bid, Idx, DefBlk, DefPos, ValTy, FnName) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> {values, true, DefBlk, DefPos, ValTy, nil};
        false ->
            Dsts = al_nth(0, al_car(Insts)),
            {values, Ok, Db, Dp, Vt, Err} = xav_air_reg_defs_loop(Dsts, Bid, Idx, DefBlk, DefPos, ValTy, FnName, #{}),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, Db, Dp, Vt, Err};
                false -> xav_air_reg_insts_defs(al_cdr(Insts), Bid, al_wrap((Idx + 1)), Db, Dp, Vt, FnName)
            end
    end.

%% Register all block-parameter and instruction SSA definitions across a function (allowing entry block params to match function params).
% -spec xav_air_collect_all_defs(list(), xai_str_set(), xai_str_int_map(), xai_str_int_map(), xai_str_str_map(), string()) -> any().
xav_air_collect_all_defs(Blks, FnParamsM, DefBlk, DefPos, ValTy, FnName) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> {values, true, DefBlk, DefPos, ValTy, nil};
        false ->
            Blk = al_car(Blks),
            Bid = al_nth(0, Blk),
            Bparams = al_nth(2, Blk),
            Insts = al_nth(3, Blk),
            AllowM = case (Bid =:= 0) of
                true -> FnParamsM;
                false -> #{}
            end,
            {values, Ok1, Db1, Dp1, Vt1, E1} = xav_air_reg_defs_loop(Bparams, Bid, -1, DefBlk, DefPos, ValTy, FnName, AllowM),
            case (Ok1 =:= nil orelse Ok1 =:= []) of
                true -> {values, nil, Db1, Dp1, Vt1, E1};
                false ->
                    {values, Ok2, Db2, Dp2, Vt2, E2} = xav_air_reg_insts_defs(Insts, Bid, 0, Db1, Dp1, Vt1, FnName),
                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                        true -> {values, nil, Db2, Dp2, Vt2, E2};
                        false -> xav_air_collect_all_defs(al_cdr(Blks), FnParamsM, Db2, Dp2, Vt2, FnName)
                    end
            end
    end.

%% Check strict dominance of every SSA variable use in reachable blocks
% -spec xav_air_check_uses_list(xai_str_list(), integer(), integer(), xai_int_set(), xai_str_int_map(), xai_str_int_map(), string(), string()) -> any().
xav_air_check_uses_list(Vars, Bid, Pos, DomB, DefBlk, DefPos, FnName, Bname) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> nil;
        false ->
            V = al_car(Vars),
            case (not maps:is_key(V, DefBlk)) of
                true -> (FnName ++ "/" ++ Bname ++ ": use of undefined SSA value '" ++ V ++ "'");
                false ->
                    Db = maps:get(V, DefBlk, nil),
                    Dp = maps:get(V, DefPos, nil),
                    case ((Db =:= Bid) andalso (Dp < Pos)) of
                        true -> xav_air_check_uses_list(al_cdr(Vars), Bid, Pos, DomB, DefBlk, DefPos, FnName, Bname);
                        false -> case ((not (Db =:= Bid)) andalso maps:is_key(Db, DomB)) of
                            true -> xav_air_check_uses_list(al_cdr(Vars), Bid, Pos, DomB, DefBlk, DefPos, FnName, Bname);
                            false -> (FnName ++ "/" ++ Bname ++ ": non-dominating SSA use of '" ++ V ++ "' (defined in blk#" ++ al_str(Db) ++ ")")
                        end
                    end
            end
    end.

%% Verify that every SSA variable used by each instruction in a block is strictly dominated by its definition.
% -spec xav_air_check_blk_dom_insts(list(), integer(), integer(), xai_int_set(), xai_str_int_map(), xai_str_int_map(), string(), string()) -> any().
xav_air_check_blk_dom_insts(Insts, Bid, Idx, DomB, DefBlk, DefPos, FnName, Bname) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Insts),
            Uvs = case (al_nth(1, Ins) =:= "l.fence") of
                true -> nil;
                false -> xav_air_opnds_vars_loop(al_nth(2, Ins), nil)
            end,
            E1 = xav_air_check_uses_list(Uvs, Bid, Idx, DomB, DefBlk, DefPos, FnName, Bname),
            case (not (E1 =:= nil orelse E1 =:= [])) of
                true -> E1;
                false ->
                    xav_air_check_blk_dom_insts(
                        al_cdr(Insts),
                        Bid,
                        al_wrap((Idx + 1)),
                        DomB,
                        DefBlk,
                        DefPos,
                        FnName,
                        Bname
                    )
            end
    end.

%% Verify strict SSA dominance for all instruction and terminator uses across every reachable block in an AIR function.
% -spec xav_air_check_all_dom(list(), xai_int_set(), xai_dom_map(), xai_str_int_map(), xai_str_int_map(), string()) -> any().
xav_air_check_all_dom(Blks, Reach, DomM, DefBlk, DefPos, FnName) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> nil;
        false ->
            Blk = al_car(Blks),
            Bid = al_nth(0, Blk),
            Bname = al_nth(1, Blk),
            Insts = al_nth(3, Blk),
            Term = al_nth(4, Blk),
            case (not maps:is_key(Bid, Reach)) of
                true -> xav_air_check_all_dom(al_cdr(Blks), Reach, DomM, DefBlk, DefPos, FnName);
                false ->
                    DomB = maps:get(Bid, DomM, nil),
                    E1 = xav_air_check_blk_dom_insts(Insts, Bid, 0, DomB, DefBlk, DefPos, FnName, Bname),
                    case (not (E1 =:= nil orelse E1 =:= [])) of
                        true -> E1;
                        false ->
                            {values, _Ok, _Tgts, Tvs, _Et} = xav_air_term_info(Term),
                            E2 = xav_air_check_uses_list(Tvs, Bid, 1000000, DomB, DefBlk, DefPos, FnName, Bname),
                            case (not (E2 =:= nil orelse E2 =:= [])) of
                                true -> E2;
                                false -> xav_air_check_all_dom(al_cdr(Blks), Reach, DomM, DefBlk, DefPos, FnName)
                            end
                    end
            end
    end.

%% These operations safepoint independently of their operands, attributes and callees.
% local
% -spec xav_air_op_always_sp_p(string()) -> boolean().
xav_air_op_always_sp_p(Op) ->
    ((Op =:= "call.clo") orelse
        (Op =:= "h.mv.call") orelse
        (Op =:= "tailcall.clo") orelse
        (Op =:= "call.ext") orelse
        (Op =:= "l.alloc") orelse
        (Op =:= "l.alloc.fill") orelse
        (Op =:= "h.cons") orelse
        (Op =:= "h.clo.new") orelse
        (Op =:= "h.add") orelse
        (Op =:= "h.sub") orelse
        (Op =:= "h.mul") orelse
        (Op =:= "h.div") orelse
        (Op =:= "h.mod") orelse
        (Op =:= "h.f64.box") orelse
        (Op =:= "h.map.put") orelse
        (Op =:= "h.map.put.reuse") orelse
        (Op =:= "h.rev.reuse") orelse
        (Op =:= "h.str.cat") orelse
        (Op =:= "h.struct.new") orelse
        (Op =:= "h.vec.new") orelse
        (Op =:= "h.vec.set") orelse
        (Op =:= "h.vec.set.reuse") orelse
        (Op =:= "h.arena.exit") orelse
        (Op =:= "h.catch.exit")).

%% Classify safepointing AIR instructions (matches src/xa_air.aln xa-air-v-is-safepoint-p for the unprivileged modules
%% alien-ir-verify accepts: a `nogc` attribute is honored only in privileged modules, so every call.rt is a safepoint).
% -spec xav_air_inst_is_safepoint_p(list(), xai_str_set()) -> boolean().
xav_air_inst_is_safepoint_p(Ins, FnEffMap) ->
    Op = al_nth(1, Ins),
    Args = al_nth(2, Ins),
    Cls = al_nth(3, Ins),
    case ((Op =:= "call") orelse (Op =:= "call.u")) of
        true -> C0 = al_list_head_or(Args, nil),
        case ((is_list(C0) andalso C0 =/= []) andalso
            (xav_air_id(al_car(C0)) =:= "sym") andalso
            al_pairp(al_cdr(C0))) of
            true ->
                Cn = xav_air_id(al_nth(1, C0)),
                case ((not (Cn =:= nil orelse Cn =:= [])) andalso maps:is_key(Cn, FnEffMap)) of
                    true ->
                        case maps:get(Cn, FnEffMap, nil) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xav_air_clauses_has_attr_p(Cls, "safepoint")
                        end;
                    false -> true
                end;
            false -> true
        end;
        false -> case ((Op =:= "call.clo") orelse
            (Op =:= "h.mv.call") orelse
            (Op =:= "call.rt") orelse
            (Op =:= "call.ext")) of
            true -> true;
            false -> case (Op =:= "call.ext.raw") of
                true -> nil;
                false -> xav_air_op_always_sp_p(Op)
            end
        end
    end.

%% Return true when an AIR opcode is any call instruction (`call`, `call.u`, `call.clo`, `call.rt`, `call.ext`, `call.ext.raw`, `h.mv.call`) subject to Rule P1 call-argument checks.
% -spec xav_air_is_any_call_p(string()) -> boolean().
xav_air_is_any_call_p(Op) ->
    ((Op =:= "call") orelse
        (Op =:= "call.u") orelse
        (Op =:= "call.clo") orelse
        (Op =:= "call.rt") orelse
        (Op =:= "call.ext") orelse
        (Op =:= "call.ext.raw") orelse
        (Op =:= "h.mv.call")).

%% Rule P1 + Alloc->Init->Tag Forward CFG Dataflow
%% State at each block: (list defd-ptrs poisoned-ptrs untagged-allocs)
% -spec xav_air_p1_check_poisoned(xai_str_list(), xai_str_set(), string(), string()) -> any().
xav_air_p1_check_poisoned(Vars, Pois, FnName, Bname) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> nil;
        false -> case maps:is_key(al_car(Vars), Pois) of
            true -> (FnName ++ "/" ++ Bname ++ ": Rule P1 violation: derived ptr '" ++ al_car(Vars) ++ "' used after safepoint");
            false -> xav_air_p1_check_poisoned(al_cdr(Vars), Pois, FnName, Bname)
        end
    end.

%% Enforce Rule P1 by rejecting any live raw heap `ptr` passed directly as an argument to a safepointing call or tailcall.
% -spec xav_air_p1_check_call_args(xai_str_list(), xai_str_set(), string(), string(), string()) -> any().
xav_air_p1_check_call_args(Vars, Defd, Op, FnName, Bname) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> nil;
        false -> case maps:is_key(al_car(Vars), Defd) of
            true -> (FnName ++ "/" ++ Bname ++ ": Rule P1 violation: live heap ptr '" ++ al_car(Vars) ++ "' passed to safepointing " ++ Op);
            false -> xav_air_p1_check_call_args(al_cdr(Vars), Defd, Op, FnName, Bname)
        end
    end.

%% Record newly defined heap `ptr` results (excluding stack `l.alloca`) in `defd` and mark `l.alloc`/`l.alloc.fill` pointers as untagged until `l.tag`.
% -spec xav_air_p1_add_dsts(xai_str_pair_list(), string(), xai_str_set(), xai_str_set()) -> {xai_str_set(), xai_str_set()}.
xav_air_p1_add_dsts(Dsts, Op, Defd, Untag) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> al_cons(Defd, Untag);
        false ->
            D = al_car(Dsts),
            Nm = al_car(D),
            Ty = al_cdr(D),
            IsPtr = ((Ty =:= "ptr") andalso (not (Op =:= "l.alloca"))),
            IsAlloc = ((Op =:= "l.alloc") orelse (Op =:= "l.alloc.fill")),
            xav_air_p1_add_dsts(
                al_cdr(Dsts),
                Op,
                case al_truthy(IsPtr) of
                    true -> al_put(Defd, Nm, true);
                    false -> Defd
                end,
                case (al_truthy(IsPtr) andalso al_truthy(IsAlloc)) of
                    true -> al_put(Untag, Nm, true);
                    false -> Untag
                end
            )
    end.

%% Abstractly step a block's instructions for Rule P1 and Alloc-Init-Tag: reject poisoned ptr uses, ptr call args, and untagged allocs at safepoints, poisoning live ptrs on GC.
% -spec xav_air_p1_step_insts(list(), xai_str_set(), xai_str_set(), xai_str_set(), xai_str_set(), string(), string()) -> any().
xav_air_p1_step_insts(Insts, Defd, Pois, Untag, FnEffMap, FnName, Bname) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> {values, true, [Defd, Pois, Untag], nil};
        false ->
            Ins = al_car(Insts),
            Dsts = al_nth(0, Ins),
            Op = al_nth(1, Ins),
            Args = al_nth(2, Ins),
            SpP = case ((al_len(Defd) > 0) orelse (al_len(Untag) > 0)) of
                true ->
                    xav_air_inst_is_safepoint_p(Ins, FnEffMap);
                false -> nil
            end,
            CheckCall = case al_truthy(SpP) of
                true ->
                    case al_truthy(xav_air_is_any_call_p(Op)) of true -> (al_len(Defd) > 0); false -> nil end;
                false -> nil
            end,
            Uvs = case (al_truthy(CheckCall) orelse (al_len(Pois) > 0)) of
                true -> xav_air_opnds_vars_loop(Args, nil);
                false -> nil
            end,
            E1 = xav_air_p1_check_poisoned(Uvs, Pois, FnName, Bname),
            case (not (E1 =:= nil orelse E1 =:= [])) of
                true -> {values, nil, nil, E1};
                false ->
                    E2 = case al_truthy(CheckCall) of
                        true -> xav_air_p1_check_call_args(Uvs, Defd, Op, FnName, Bname);
                        false -> nil
                    end,
                    case (not (E2 =:= nil orelse E2 =:= [])) of
                        true -> {values, nil, nil, E2};
                        false -> case (al_truthy(SpP) andalso (al_len(Untag) > 0)) of
                            true -> {values, nil, nil, (FnName ++ "/" ++ Bname ++ ": Alloc-Init-Tag violation: untagged l.alloc ptr '" ++ al_car(maps:keys(Untag)) ++ "' live at safepoint " ++ Op)};
                            false -> Untag1 = case ((Op =:= "l.tag") andalso (is_list(Args) andalso Args =/= []) andalso is_atom(al_car(Args))) of
                                true ->
                                    Vn = al_str(al_car(Args)),
                                    case maps:is_key(Vn, Untag) of
                                        true -> maps:remove(Vn, Untag);
                                        false -> Untag
                                    end;
                                false -> Untag
                            end,
                            Pois1 = case al_truthy(SpP) of
                                true -> xav_map_union(Pois, Defd);
                                false -> Pois
                            end,
                            Pois2 = xav_air_p1_del_dsts(Dsts, Pois1),
                            Defd1 = case al_truthy(SpP) of
                                true -> #{};
                                false -> Defd
                            end,
                            Du2 = xav_air_p1_add_dsts(Dsts, Op, Defd1, Untag1),
                            xav_air_p1_step_insts(al_cdr(Insts), al_car(Du2), Pois2, al_cdr(Du2), FnEffMap, FnName, Bname)
                        end
                    end
            end
    end.

%% Clear poison bits for SSA names being freshly (re)defined by an instruction or block parameter list.
% -spec xav_air_p1_del_dsts(xai_str_pair_list(), xai_str_set()) -> xai_str_set().
xav_air_p1_del_dsts(Dsts, Pois) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> Pois;
        false ->
            Nm = al_car(al_car(Dsts)),
            xav_air_p1_del_dsts(
                al_cdr(Dsts),
                case maps:is_key(Nm, Pois) of
                    true -> maps:remove(Nm, Pois);
                    false -> Pois
                end
            )
    end.

%% Join two Rule P1 abstract states at a CFG merge by unioning their live-ptr, poisoned-ptr, and untagged-alloc sets.
% -spec xav_air_p1_st_merge(xai_p1_state(), xai_p1_state()) -> xai_p1_state().
xav_air_p1_st_merge(S1, S2) ->
    [
        xav_map_union(al_nth(0, S1), al_nth(0, S2)),
        xav_map_union(al_nth(1, S1), al_nth(1, S2)),
        xav_map_union(al_nth(2, S1), al_nth(2, S2))
    ].

%% Check exact equality of two Rule P1 3-set abstract states to detect fixed-point convergence.
% -spec xav_air_p1_st_eq_p(xai_p1_state(), xai_p1_state()) -> boolean().
xav_air_p1_st_eq_p(S1, S2) ->
    case al_truthy(xav_set_eq_p(al_nth(0, S1), al_nth(0, S2))) of
        true ->
            case al_truthy(xav_set_eq_p(al_nth(1, S1), al_nth(1, S2))) of
                true ->
                    xav_set_eq_p(al_nth(2, S1), al_nth(2, S2));
                false -> nil
            end;
        false -> nil
    end.

%% Insert any `ptr`-typed block parameters into the active live-heap-pointer set at block entry.
% -spec xav_air_p1_add_param_ptrs(xai_str_pair_list(), xai_str_set()) -> xai_str_set().
xav_air_p1_add_param_ptrs(Bparams, Defd) ->
    case (Bparams =:= nil orelse Bparams =:= []) of
        true -> Defd;
        false ->
            P = al_car(Bparams),
            xav_air_p1_add_param_ptrs(
                al_cdr(Bparams),
                case (al_cdr(P) =:= "ptr") of
                    true -> al_put(Defd, al_car(P), true);
                    false -> Defd
                end
            )
    end.

%% Propagate a block's Rule P1 exit state into successor blocks (poisoning live ptrs along exception-handler edges) and enqueue changed successors.
% -spec xav_air_p1_prop_succs(xai_int_list(), xai_p1_state(), boolean(), xai_p1_state_map(), xai_int_list()) -> any().
xav_air_p1_prop_succs(Sids, OutSt, IsHandlerP, InM, Wl) ->
    case (Sids =:= nil orelse Sids =:= []) of
        true -> {values, InM, Wl};
        false ->
            Sb = al_car(Sids),
            Est = case al_truthy(IsHandlerP) of
                true -> [#{}, xav_map_union(al_nth(1, OutSt), al_nth(0, OutSt)), al_nth(2, OutSt)];
                false -> OutSt
            end,
            case (not maps:is_key(Sb, InM)) of
                true -> xav_air_p1_prop_succs(al_cdr(Sids), OutSt, IsHandlerP, al_put(InM, Sb, Est), al_cons(Sb, Wl));
                false ->
                    Old = maps:get(Sb, InM, nil),
                    Mrg = xav_air_p1_st_merge(Old, Est),
                    case al_truthy(xav_air_p1_st_eq_p(Old, Mrg)) of
                        true -> xav_air_p1_prop_succs(al_cdr(Sids), OutSt, IsHandlerP, InM, Wl);
                        false -> xav_air_p1_prop_succs(al_cdr(Sids), OutSt, IsHandlerP, al_put(InM, Sb, Mrg), al_cons(Sb, Wl))
                    end
            end
    end.

%% Determine whether an AIR terminator (`tailcall*`) can trigger GC using transitive callee effects and explicit
%% `safepoint` attributes; as for call.rt, a `nogc` tailcall.rt still safepoints in an unprivileged module.
% -spec xav_air_term_is_safepoint_p(list(), xai_str_set()) -> boolean().
xav_air_term_is_safepoint_p(Term, FnEffMap) ->
    Op = al_nth(1, Term),
    Args = al_nth(2, Term),
    Cls = al_nth(3, Term),
    case ((Op =:= "tailcall") orelse (Op =:= "tailcall.u")) of
        true -> C0 = al_list_head_or(Args, nil),
        case ((is_list(C0) andalso C0 =/= []) andalso
            (xav_air_id(al_car(C0)) =:= "sym") andalso
            al_pairp(al_cdr(C0))) of
            true ->
                Cn = xav_air_id(al_nth(1, C0)),
                case ((not (Cn =:= nil orelse Cn =:= [])) andalso maps:is_key(Cn, FnEffMap)) of
                    true ->
                        case maps:get(Cn, FnEffMap, nil) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xav_air_clauses_has_attr_p(Cls, "safepoint")
                        end;
                    false -> true
                end;
            false -> true
        end;
        false -> case ((Op =:= "tailcall.clo") orelse (Op =:= "tailcall.rt")) of
            true -> true;
            false -> nil
        end
    end.

%% Worklist step budget for the Rule P1 dataflow of an `nblks`-block function holding `nptr` ptr-typed values. The
%% union lattice is monotone (a block's in-state grows at most 3 x `nptr` times), so the budget only guards against
%% runaway input: per block, the larger of 64 visits (a 1047-block recv-match-heavy `xa-cli-main` converges in about
%% 25k) and 2 + 3 x `nptr`, instead of a flat 20000 that falsely rejected valid large functions.
% -spec xav_air_p1_step_bound(integer(), integer()) -> integer().
xav_air_p1_step_bound(Nblks, Nptr) ->
    Per = al_wrap((2 + al_wrap((3 * Nptr)))),
    al_wrap((20000 + al_wrap((Nblks * case (Per > 64) of
    true -> Per;
    false -> 64
end)))).

%% Worklist dataflow driver verifying Rule P1 and Alloc-Init-Tag across all reachable blocks, terminators, and handler edges of an AIR function.
% -spec xav_air_p1_wl_loop(xai_int_list(), xai_inst_map(), xai_str_int_map(), xai_str_set(), xai_p1_state_map(), string(), integer()) -> any().
xav_air_p1_wl_loop(Wl, BlkM, B2i, FnEffMap, InM, FnName, Steps) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> nil;
        false -> case (Steps =< 0) of
            true -> (FnName ++ ": AIR P1 fixed-point exceeded iteration bound");
            false -> Bid = al_car(Wl),
            Rem = al_cdr(Wl),
            Blk = maps:get(Bid, BlkM, nil),
            Bname = al_nth(1, Blk),
            Bparams = al_nth(2, Blk),
            Insts = al_nth(3, Blk),
            Term = al_nth(4, Blk),
            Ist = maps:get(Bid, InM, nil),
            Defd0 = xav_air_p1_add_param_ptrs(Bparams, al_nth(0, Ist)),
            Pois0 = xav_air_p1_del_dsts(Bparams, al_nth(1, Ist)),
            {values, OkS, OutSt, ErrS} = xav_air_p1_step_insts(Insts, Defd0, Pois0, al_nth(2, Ist), FnEffMap, FnName, Bname),
            case (OkS =:= nil orelse OkS =:= []) of
                true -> ErrS;
                false ->
                    {values, _Ok, Ttgts, Tvs, _Et} = xav_air_term_info(Term),
                    ETv = xav_air_p1_check_poisoned(Tvs, al_nth(1, OutSt), FnName, Bname),
                    TSp = xav_air_term_is_safepoint_p(Term, FnEffMap),
                    ETc = case (not (ETv =:= nil orelse ETv =:= [])) of
                        true -> ETv;
                        false -> case (not al_truthy(TSp)) of
                            true -> nil;
                            false -> case (not al_null(xav_air_p1_check_call_args(Tvs, al_nth(0, OutSt), al_nth(1, Term), FnName, Bname))) of
                                true -> xav_air_p1_check_call_args(Tvs, al_nth(0, OutSt), al_nth(1, Term), FnName, Bname);
                                false -> case (al_len(al_nth(2, OutSt)) > 0) of
                                    true -> (FnName ++ "/" ++ Bname ++ ": Alloc-Init-Tag violation: untagged l.alloc ptr '" ++ al_car(maps:keys(al_nth(2, OutSt))) ++ "' live at safepointing " ++ al_nth(1, Term));
                                    false -> nil
                                end
                            end
                        end
                    end,
                    case (not (ETc =:= nil orelse ETc =:= [])) of
                        true -> ETc;
                        false ->
                            Tsids = xav_air_tgts_to_ids(Ttgts, B2i, nil),
                            Hsids = xav_air_tgts_to_ids(xav_air_collect_inst_blk_refs(Insts, nil), B2i, nil),
                            {values, Im1, Wl1} = xav_air_p1_prop_succs(Tsids, OutSt, nil, InM, Rem),
                            {values, Im2, Wl2} = xav_air_p1_prop_succs(Hsids, OutSt, true, Im1, Wl1),
                            xav_air_p1_wl_loop(Wl2, BlkM, B2i, FnEffMap, Im2, FnName, al_wrap((Steps - 1)))
                    end
            end
        end
    end.

%% Map a list of `(block-name . args)` edge targets to their numeric block IDs via `b2i`.
% -spec xav_air_tgts_to_ids(list({string(), list()}), xai_str_int_map(), xai_int_list()) -> xai_int_list().
xav_air_tgts_to_ids(Tgts, B2i, Acc) ->
    case (Tgts =:= nil orelse Tgts =:= []) of
        true -> lists:reverse(Acc);
        false -> xav_air_tgts_to_ids(al_cdr(Tgts), B2i, al_cons(maps:get(al_car(al_car(Tgts)), B2i, nil), Acc))
    end.

%% Build a block-ID-to-block-record lookup map for O(1) block access during worklist verification.
% -spec xav_air_index_blks_m(list(), xai_inst_map()) -> xai_inst_map().
xav_air_index_blks_m(Blks, M) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> M;
        false -> xav_air_index_blks_m(al_cdr(Blks), al_put(M, al_nth(0, al_car(Blks)), al_car(Blks)))
    end.

%% Count the SSA values declared `ptr` (an unordered map-fold: a count needs no sorted key list). The P1 merge only
%% unions the live, poisoned and untagged sets (all ptr names), so each block's in-state grows at most 3x this many
%% times: the worklist budget scales with it.
% -spec xav_air_count_ptr_vals(xai_str_str_map()) -> integer().
xav_air_count_ptr_vals(ValTy) ->
    al_map_fold(fun(Acc, _K, V) -> case (V =:= "ptr") of
        true -> al_wrap((Acc + 1));
        false -> Acc
    end end, 0, ValTy).

%% AIR op table mirrored from xa-air-op-info (src/xa_air.aln): (name min-args max-args privileged-p); max -1 = unbounded.
%% One deliberate difference: the C calls call.ext and call.ext.raw (privileged in the compiler, whose FFI lowering
%% marks its module privileged) are admitted with the C callee trusted, typed by xav-air-ext-call-typing-err.
% -spec xav_air_op_rows() -> list().
xav_air_op_rows() ->
    [
        ["h.fx.add", 2, 2, nil],
        ["h.fx.sub", 2, 2, nil],
        ["h.fx.mul", 2, 2, nil],
        ["h.fx.div", 2, 2, nil],
        ["h.fx.mod", 2, 2, nil],
        ["h.fx.and", 2, 2, nil],
        ["h.fx.or", 2, 2, nil],
        ["h.fx.xor", 2, 2, nil],
        ["h.fx.shl", 2, 2, nil],
        ["h.fx.shr", 2, 2, nil],
        ["h.fx.eq", 2, 2, nil],
        ["h.fx.lt", 2, 2, nil],
        ["h.fx.le", 2, 2, nil],
        ["h.fx.gt", 2, 2, nil],
        ["h.fx.ge", 2, 2, nil],
        ["h.const", 1, 1, nil],
        ["h.check", 2, 2, nil],
        ["h.cons", 2, 2, nil],
        ["h.car", 1, 1, nil],
        ["h.cdr", 1, 1, nil],
        ["h.clo.new", 1, -1, nil],
        ["h.catch.enter", 1, 1, nil],
        ["h.catch.exit", 0, -1, nil],
        ["h.catch-ret", 0, -1, nil],
        ["h.case", 2, -1, nil],
        ["h.add", 2, 2, nil],
        ["h.arena.enter", 0, 0, nil],
        ["h.arena.exit", 1, -1, nil],
        ["h.div", 2, 2, nil],
        ["h.eq", 2, 2, nil],
        ["h.equal", 2, 2, nil],
        ["h.f64.box", 1, 1, nil],
        ["h.f64.unbox", 1, 1, nil],
        ["h.fuel", 0, 1, nil],
        ["h.ge", 2, 2, nil],
        ["h.gt", 2, 2, nil],
        ["h.is", 2, 2, nil],
        ["h.le", 2, 2, nil],
        ["h.lt", 2, 2, nil],
        ["h.mul", 2, 2, nil],
        ["h.mod", 2, 2, nil],
        ["h.map.get", 2, 2, nil],
        ["h.map.put", 3, 3, nil],
        ["h.map.put.reuse", 3, 3, nil],
        ["h.mv.call", 1, -1, nil],
        ["h.null?", 1, 1, nil],
        ["h.num.eq", 2, 2, nil],
        ["h.ne", 2, 2, nil],
        ["h.refine", 2, 2, nil],
        ["h.rev.reuse", 1, 2, nil],
        ["h.sub", 2, 2, nil],
        ["h.str.len", 1, 1, nil],
        ["h.str.byte", 2, 2, nil],
        ["h.str.cat", 2, -1, nil],
        ["h.struct.new", 1, -1, nil],
        ["h.struct.get", 2, 3, nil],
        ["h.vec.new", 0, -1, nil],
        ["h.vec.ref", 2, 2, nil],
        ["h.vec.len", 1, 1, nil],
        ["h.vec.set", 3, 3, nil],
        ["h.vec.set.reuse", 3, 3, nil],
        ["l.add", 2, 2, nil],
        ["l.add.ovf", 2, 2, nil],
        ["l.add.c", 2, 2, nil],
        ["l.and", 2, 2, nil],
        ["l.alloc", 2, 2, nil],
        ["l.alloc.fill", 3, 3, nil],
        ["l.addr", 1, 1, nil],
        ["l.alloca", 1, 1, true],
        ["l.bitcast", 1, 2, nil],
        ["l.bswap", 1, 1, nil],
        ["l.cas", 5, 5, nil],
        ["l.clz", 1, 1, nil],
        ["l.ctz", 1, 1, nil],
        ["l.cycles", 0, 0, nil],
        ["l.clo.self", 0, 0, nil],
        ["l.cpu.has", 1, 1, nil],
        ["l.cvt.i64.f64", 1, 1, nil],
        ["l.cvt.f64.i64", 1, 1, nil],
        ["l.cvt.f32.f64", 1, 1, nil],
        ["l.cvt.f64.f32", 1, 1, nil],
        ["l.eq", 2, 2, nil],
        ["l.fadd", 2, 2, nil],
        ["l.fsub", 2, 2, nil],
        ["l.fmul", 2, 2, nil],
        ["l.fdiv", 2, 2, nil],
        ["l.fsqrt", 1, 1, nil],
        ["l.ffloor", 1, 1, nil],
        ["l.fceil", 1, 1, nil],
        ["l.ftrunc", 1, 1, nil],
        ["l.fma", 3, 3, nil],
        ["l.fmsub", 3, 3, nil],
        ["l.fmin", 2, 2, nil],
        ["l.fmax", 2, 2, nil],
        ["l.fcmp", 2, 3, nil],
        ["l.fence", 0, 1, nil],
        ["l.fp.get", 0, 0, true],
        ["l.fix.word", 1, 1, nil],
        ["l.ge", 2, 2, nil],
        ["l.gt", 2, 2, nil],
        ["l.hp.get", 0, 0, true],
        ["l.hp.set", 1, 1, true],
        ["l.hl.get", 0, 0, true],
        ["l.hl.set", 1, 1, true],
        ["l.i64.to.ptr", 1, 1, true],
        ["l.icache.flush", 2, 2, true],
        ["l.isa", 0, 4, true],
        ["l.le", 2, 2, nil],
        ["l.lt", 2, 2, nil],
        ["l.load", 3, 3, nil],
        ["l.load.imm", 3, 3, nil],
        ["l.load.vol", 3, 3, nil],
        ["l.loadx", 4, 5, nil],
        ["l.load.acq", 3, 3, nil],
        ["l.load.sc", 3, 3, nil],
        ["l.memcpy", 3, 3, nil],
        ["l.memset", 3, 3, nil],
        ["l.mul", 2, 2, nil],
        ["l.mul.ovf", 2, 2, nil],
        ["l.mulh", 2, 2, nil],
        ["l.ne", 2, 2, nil],
        ["l.neg", 1, 1, nil],
        ["l.not", 1, 1, nil],
        ["l.or", 2, 2, nil],
        ["l.popcnt", 1, 1, nil],
        ["l.ptr.to.i64", 1, 1, true],
        ["l.ptr.add", 2, 2, true],
        ["l.rotr32", 2, 2, nil],
        ["l.sar", 2, 2, nil],
        ["l.sdiv", 2, 2, nil],
        ["l.select", 3, 3, nil],
        ["l.sext", 1, 2, nil],
        ["l.shl", 2, 2, nil],
        ["l.shr", 2, 2, nil],
        ["l.spin-hint", 0, 0, nil],
        ["l.srem", 2, 2, nil],
        ["l.store", 4, 4, nil],
        ["l.storex", 5, 6, nil],
        ["l.store.wb", 3, 4, nil],
        ["l.store.rel", 4, 4, nil],
        ["l.store.sc", 4, 4, nil],
        ["l.store.vol", 4, 4, nil],
        ["l.sub", 2, 2, nil],
        ["l.sub.ovf", 2, 2, nil],
        ["l.sub.c", 2, 2, nil],
        ["l.sym.addr", 1, 1, true],
        ["l.sys", 1, 7, nil],
        ["l.tag", 2, 2, nil],
        ["l.tc.load", 1, 3, nil],
        ["l.tc.store", 2, 4, nil],
        ["l.trunc", 1, 2, nil],
        ["l.udiv", 2, 2, nil],
        ["l.uge", 2, 2, nil],
        ["l.ugt", 2, 2, nil],
        ["l.ule", 2, 2, nil],
        ["l.ult", 2, 2, nil],
        ["l.umulh", 2, 2, nil],
        ["l.urem", 2, 2, nil],
        ["l.val.bits", 1, 1, nil],
        ["l.val.from.i64", 1, 1, true],
        ["l.xadd", 4, 4, nil],
        ["l.xchg", 4, 4, nil],
        ["l.xor", 2, 2, nil],
        ["l.zext", 1, 2, nil],
        ["v.load", 3, 3, nil],
        ["v.store", 4, 4, nil],
        ["v.add", 2, 2, nil],
        ["v.sub", 2, 2, nil],
        ["v.mul", 2, 2, nil],
        ["v.min", 2, 2, nil],
        ["v.max", 2, 2, nil],
        ["v.div", 2, 2, nil],
        ["v.sqrt", 1, 1, nil],
        ["v.sdot", 3, 3, nil],
        ["v.f16.widen", 2, 2, nil],
        ["v.f16.narrow", 2, 2, nil],
        ["l.f16.widen", 1, 1, nil],
        ["l.f16.narrow", 1, 1, nil],
        ["v.or", 2, 2, nil],
        ["v.and", 2, 2, nil],
        ["v.xor", 2, 2, nil],
        ["v.fma", 3, 3, nil],
        ["v.broadcast", 1, 2, nil],
        ["v.pack", 3, 3, nil],
        ["v.packh", 3, 3, nil],
        ["v.cmpeq", 2, 2, nil],
        ["v.cmpgt", 2, 2, nil],
        ["v.movemask", 1, 2, nil],
        ["v.reduce", 1, 3, nil],
        ["v.widen", 1, 2, nil],
        ["v.extract", 3, 3, nil],
        ["v.zeroupper", 0, 0, nil],
        ["call", 1, -1, nil],
        ["call.u", 1, -1, nil],
        ["call.clo", 1, -1, nil],
        ["call.rt", 1, -1, nil],
        ["call.ext", 2, -1, nil],
        ["call.ext.raw", 2, -1, nil],
        ["jump", 1, -1, nil],
        ["br", 3, 3, nil],
        ["switch", 2, -1, nil],
        ["ret", 0, -1, nil],
        ["tailcall", 1, -1, nil],
        ["tailcall.u", 1, -1, nil],
        ["tailcall.clo", 1, -1, nil],
        ["tailcall.rt", 1, -1, nil],
        ["trap", 1, -1, nil],
        ["unreachable", 0, 0, nil]
    ].

%% Build the op-name -> (vec min-args max-args privileged-p) lookup map used by the type-discipline pass.
% -spec xav_air_build_op_map(list(), #{string() => list()}) -> #{string() => list()}.
xav_air_build_op_map(Rows, M) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> M;
        false ->
            R = al_car(Rows),
            xav_air_build_op_map(
                al_cdr(Rows),
                al_put(M, al_car(R), al_vec([al_nth(1, R), al_nth(2, R), al_nth(3, R)]))
            )
    end.

%% TC slot table mirrored from xa-air-tc-slot-info, xa-air-tc-slot-qwords and xa-air-tc-slot-public-p
%% (src/xa_air.aln): (name gc-scanned-p qwords public-p).
% -spec xav_air_tc_slot_rows() -> list().
xav_air_tc_slot_rows() ->
    [
        ["arena-base", nil, 1, nil],
        ["arena-depth", nil, 1, nil],
        ["arena-epoch", nil, 1, nil],
        ["arena-epoch-gen", nil, 1, nil],
        ["arena-epochs", nil, 64, nil],
        ["arena-stack", nil, 256, nil],
        ["base", nil, 1, nil],
        ["caps-mask", nil, 1, nil],
        ["catch-records", nil, 6836, nil],
        ["catch-top", nil, 1, nil],
        ["efw", nil, 8, nil],
        ["equal-depth", nil, 1, nil],
        ["errbuf", nil, 128, nil],
        ["extra-argc", nil, 1, true],
        ["extra-args", true, 1024, true],
        ["ffi-cleanup-top", nil, 1, nil],
        ["ffi-depth", nil, 1, nil],
        ["ffi-host-gs", nil, 1, nil],
        ["ffi-last-err", nil, 1, nil],
        ["ffi-saved-fp", nil, 1, nil],
        ["ffi-saved-hl", nil, 1, nil],
        ["ffi-saved-hp", nil, 1, nil],
        ["ffi-tramp-prev", nil, 1, nil],
        ["fmt-depth", nil, 1, nil],
        ["gc-bytes-alloc", nil, 1, nil],
        ["gc-bytes-live", nil, 1, nil],
        ["gc-major-cnt", nil, 1, nil],
        ["gc-minor-cnt", nil, 1, nil],
        ["is-major", nil, 1, nil],
        ["jit-chain", true, 1, nil],
        ["jit-roots", true, 2, nil],
        ["mv-count", nil, 1, true],
        ["mv-marker", nil, 1, true],
        ["mv-roots", true, 4, true],
        ["non-main", nil, 1, nil],
        ["nursery-end", nil, 1, nil],
        ["nursery-size", nil, 1, nil],
        ["nursery-start", nil, 1, nil],
        ["old-alt-end", nil, 1, nil],
        ["old-alt-start", nil, 1, nil],
        ["old-bump", nil, 1, nil],
        ["old-end", nil, 1, nil],
        ["old-start", nil, 1, nil],
        ["remset-buf", nil, 1, nil],
        ["remset-cap", nil, 1, nil],
        ["remset-count", nil, 1, nil],
        ["root-stash", true, 1, nil],
        ["sandbox", nil, 10, nil],
        ["sb-stack-limit", nil, 1, nil],
        ["semi-size", nil, 1, nil],
        ["stack-limit", nil, 1, nil],
        ["thread-kind", nil, 1, nil],
        ["weak-sym-dirty", nil, 1, nil],
        ["weak-sym-head", nil, 1, nil]
    ].

%% Find the TC slot row named `name` in `rows`, or nil for an unknown slot.
% -spec xav_air_tc_slot_row(string(), list()) -> any().
xav_air_tc_slot_row(Name, Rows) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Rows)) =:= Name) of
            true -> al_car(Rows);
            false -> xav_air_tc_slot_row(Name, al_cdr(Rows))
        end
    end.

%% Static builtin closure names, covering every xa-builtin-info entry (src/xa_comp_mac.aln) whose closure label
%% xa-air-rt-bclo-table (src/xa_air_rt_link.aln) defines, plus the xa-air-l-builtin-sym-p helper tables
%% (src/xa_air_lower.aln); every entry is a 0-capture runtime closure taking and returning tagged vals.
% -spec xav_air_builtin_clo_names() -> xai_str_list().
xav_air_builtin_clo_names() ->
    [
        "*",
        "+",
        "-",
        "/",
        "<",
        "<=",
        "=",
        ">",
        ">=",
        "__xa_contract_fail",
        "__xa_contract_nonnegative",
        "__xa_fixp",
        "__xa_future",
        "__xa_map_get_str_range",
        "__xa_par_ref",
        "__xa_par_run",
        "__xa_par_vec",
        "__xa_recv_deadline",
        "__xa_recv_mbox_raw",
        "__xa_recv_stash_put",
        "__xa_recv_stash_take",
        "__xa_slice_chk",
        "__xa_str_range_eq",
        "__xa_str_range_to_str",
        "__xa_str_range_to_sym",
        "adler32-combine",
        "adler32-update",
        "append",
        "append-file",
        "apply",
        "assoc",
        "at",
        "bits->f64",
        "byte",
        "bytes-ascii-downcase",
        "bytes-ascii-upcase",
        "bytes-byte",
        "bytes-concat",
        "bytes-f32-at",
        "bytes-f64-at",
        "bytes-f64be-at",
        "bytes-find-byte",
        "bytes-find-byte-in",
        "bytes-find-html-special",
        "bytes-find-json-special",
        "bytes-find-non-ascii",
        "bytes-i64-at",
        "bytes-patch-u32",
        "bytes-scan-atom",
        "bytes-sha256-from-midstate",
        "bytes-sha256-midstate",
        "bytes-sha256-slice",
        "bytes-skip-json-ws",
        "bytes-skip-ws",
        "bytes-span-eq",
        "bytes-u16-at",
        "bytes-u16be-at",
        "bytes-u32",
        "bytes-u32-at",
        "bytes-u32be-at",
        "bytes-u56-at",
        "bytes-u64",
        "bytes-u64-at",
        "bytes-write-file",
        "bytes-xxh32",
        "bytes-xxh64",
        "bytes-xxh64-low",
        "caar",
        "cadr",
        "car",
        "cat",
        "cdar",
        "cddr",
        "cdr",
        "char-code",
        "char-code-at",
        "cli-args",
        "cons",
        "crc32-ieee-str",
        "crc32-ieee-u8-vec",
        "crc32c-str",
        "crc32c-u8-vec",
        "del",
        "elt",
        "eq",
        "equal",
        "error",
        "f16-bits->f32",
        "f32->f16-bits",
        "f32-fma",
        "f32-vec-add",
        "f32-vec-dot",
        "f32-vec-from-list",
        "f32-vec-len",
        "f32-vec-make",
        "f32-vec-ref",
        "f32-vec-scale",
        "f32-vec-set",
        "f32-vec-sum",
        "f32-vecp",
        "f64",
        "f64*",
        "f64+",
        "f64-",
        "f64->bits",
        "f64->int",
        "f64->str",
        "f64-fma",
        "f64-vec-add",
        "f64-vec-axpy",
        "f64-vec-dot",
        "f64-vec-from-list",
        "f64-vec-len",
        "f64-vec-make",
        "f64-vec-mul",
        "f64-vec-ref",
        "f64-vec-scale",
        "f64-vec-set",
        "f64-vec-sum",
        "f64-vecp",
        "f64/",
        "f64<",
        "f64=",
        "f64>",
        "f64p",
        "f64sqrt",
        "f64-floor",
        "f64-ceil",
        "f64-trunc",
        "fd-close",
        "fd-fallocate",
        "fd-fallocate-keep-size",
        "fd-fdatasync",
        "fd-flock",
        "fd-fsync-dir",
        "fd-ftruncate",
        "fd-mmap-len",
        "fd-mmap-read-f64-vec",
        "fd-mmap-read-i64",
        "fd-mmap-read-i64-vec",
        "fd-mmap-read-u8",
        "fd-mmap-ro",
        "fd-munmap",
        "fd-open",
        "fd-pread",
        "fd-pread-u8",
        "fd-pwrite",
        "fd-pwrite-u8",
        "fd-pwrite-u8-slice",
        "fd-size",
        "fd-write-append",
        "ffi-alloc-buf",
        "ffi-copy-at",
        "ffi-f64-dot-norm-ptr",
        "ffi-f64-dot-ptr",
        "ffi-find-json-special",
        "ffi-free-buf",
        "ffi-handle-free",
        "ffi-handle-get",
        "ffi-handle-new",
        "ffi-handle-poison",
        "ffi-handle-put",
        "ffi-handle-set",
        "ffi-handle-take",
        "ffi-handle-valid-p",
        "ext-bytes-cmp-str-range",
        "ext-bytes-crc32c",
        "ext-bytes-eq",
        "ext-bytes-eq-str-at",
        "ext-bytes-f32-beam-search",
        "ext-bytes-f32-certify-slab",
        "ext-bytes-f32-dot-at",
        "ext-bytes-f32-dot-batch",
        "ext-bytes-f32-l2-at",
        "ext-bytes-from-str",
        "ext-bytes-i64-at",
        "ext-bytes-len",
        "ext-bytes-p",
        "ext-bytes-slice",
        "ext-bytes-to-str",
        "ext-bytes-u16-at",
        "ext-bytes-u32-at",
        "ext-bytes-u64-at",
        "ext-bytes-u8-at",
        "ffi-ext-bytes-wrap",
        "mut-bytes-color-conv!",
        "mut-bytes-copy-from!",
        "mut-bytes-fill!",
        "mut-bytes-i64-at",
        "mut-bytes-len",
        "mut-bytes-p",
        "mut-bytes-png-unfilter-row!",
        "mut-bytes-set-i64!",
        "mut-bytes-set-u16!",
        "mut-bytes-set-u32!",
        "mut-bytes-set-u8!",
        "mut-bytes-swizzle4!",
        "mut-bytes-u16-at",
        "mut-bytes-u32-at",
        "mut-bytes-u8-at",
        "mut-bytes-yuv420-to-rgba!",
        "ffi-memcpy",
        "ffi-memeq",
        "ffi-memset",
        "ffi-parse-f64-to",
        "ffi-parse-i64-to",
        "ffi-read-i32",
        "ffi-read-i64-fx",
        "ffi-read-leb128-to",
        "ffi-read-u32",
        "ffi-read-zigzag-array",
        "ffi-read-zigzag-to",
        "ffi-scan-copy-json-str",
        "ffi-secret-alloc",
        "ffi-skip-json-ws",
        "ffi-span-eq",
        "ffi-state-get",
        "ffi-state-set",
        "ffi-write-i32",
        "ffi-write-i64-dec",
        "ffi-write-leb128",
        "ffi-write-zigzag",
        "ffi-write-zigzag-array",
        "ffi-write-zigzag-from",
        "ffi-null-ptr",
        "ffi-ptr-add",
        "ffi-ptr-null?",
        "ffi-read-bytes",
        "ffi-read-cstr",
        "ffi-read-f32",
        "ffi-read-f64",
        "ffi-read-f64-vec",
        "ffi-read-f64-vec-into!",
        "ffi-read-i64",
        "ffi-read-i64-vec",
        "ffi-read-str",
        "ffi-read-u32-be",
        "ffi-read-u64-be",
        "ffi-read-u8",
        "ffi-write-bytes",
        "ffi-write-f32",
        "ffi-write-f64",
        "ffi-write-f64-vec",
        "ffi-write-i64",
        "ffi-write-i64-vec",
        "ffi-write-u32-be",
        "ffi-write-u64-be",
        "ffi-write-u8",
        "ffi-zeroize!",
        "ffi-aes128-gcm-seal",
        "ffi-aes128-gcm-open",
        "ffi-aes256-gcm-seal",
        "ffi-aes256-gcm-open",
        "ffi-chacha20-poly1305-seal",
        "ffi-chacha20-poly1305-open",
        "ffi-sha256",
        "ffi-hmac-sha256",
        "force",
        "format-program",
        "format-sexp",
        "funcall",
        "functionp",
        "futurep",
        "fx*",
        "fx+",
        "fx-",
        "fx/",
        "fx<",
        "fx<=",
        "fx=",
        "fx>",
        "fx>=",
        "fxand",
        "fxmod",
        "fxmulhi",
        "fxor",
        "fxshl",
        "fxshr",
        "fxxor",
        "get",
        "has",
        "hmac-sha256",
        "i32-vec-add",
        "i32-vec-dot",
        "i32-vec-from-list",
        "i32-vec-jpeg-idct8x8",
        "i32-vec-len",
        "i32-vec-make",
        "i32-vec-ref",
        "i32-vec-set",
        "i32-vec-sum",
        "i32-vec-vp8l-xform",
        "i32-vecp",
        "i64-clz",
        "i64-ctz",
        "i64-popcnt",
        "i64-vec-from-list",
        "i64-vec-jpeg-fdct8x8",
        "i64-vec-len",
        "i64-vec-make",
        "i64-vec-ref",
        "i64-vec-set",
        "i64-vec-sum",
        "i64-vecp",
        "int",
        "integerp",
        "len",
        "length",
        "list",
        "make-map",
        "make-pid",
        "map",
        "map-del",
        "map-fold",
        "map-from-pairs",
        "map-get",
        "map-has",
        "map-keys",
        "map-len",
        "map-merge",
        "map-put",
        "mapp",
        "member",
        "mmap-file",
        "mod",
        "monitor",
        "node-connect",
        "node-listen",
        "not",
        "nth",
        "null",
        "number-to-string",
        "numberp",
        "pairp",
        "parse-lisp",
        "pfold",
        "pidp",
        "pmap",
        "pmap-vec",
        "print",
        "print-err",
        "proc-read-line",
        "proc-spawn",
        "proc-wait",
        "proc-write",
        "put",
        "read-file",
        "read-line",
        "recv",
        "recv-timeout",
        "reverse",
        "secret-slot-from-ffi",
        "self",
        "send",
        "sha256",
        "shm-ring-attach",
        "shm-ring-call",
        "shm-ring-close",
        "slice",
        "slice-eq",
        "slice-len",
        "slice-ref",
        "slice-to-string",
        "slice-to-symbol",
        "slicep",
        "spawn",
        "str",
        "strbuf-clear!",
        "strbuf-len",
        "strbuf-new",
        "strbuf-push-backref!",
        "strbuf-push-byte!",
        "strbuf-push-f32!",
        "strbuf-push-f64!",
        "strbuf-push-i64!",
        "strbuf-push-slice!",
        "strbuf-push-str!",
        "strbuf-push-u16!",
        "strbuf-push-u32!",
        "strbuf-push-u56!",
        "strbuf-push-u64!",
        "strbuf-to-str",
        "strbufp",
        "string-append",
        "string-downcase",
        "string-eq-at",
        "string-find",
        "string-join",
        "string-length",
        "string-ref",
        "string-to-number",
        "string-to-symbol",
        "stringp",
        "sub",
        "substring",
        "sym",
        "symbol-to-string",
        "symbolp",
        "sys-argv",
        "sys-exec",
        "sys-fd-read-bytes",
        "sys-fd-read-exact-ptr",
        "sys-fd-read-ptr",
        "sys-fd-write-bytes",
        "sys-fd-write-ptr",
        "sys-getcwd",
        "sys-lstat",
        "sys-mkdir",
        "sys-readdir",
        "sys-readlink",
        "sys-rename",
        "sys-stat",
        "sys-time-ns",
        "sys-unlink",
        "sys-wall-seconds",
        "u8-vec-byte-op",
        "u8-vec-copy-str",
        "u8-vec-deinterleave",
        "u8-vec-find",
        "u8-vec-from-list",
        "u8-vec-interleave",
        "u8-vec-len",
        "u8-vec-lut256",
        "u8-vec-macc-u8",
        "u8-vec-make",
        "u8-vec-png-unfilter-row",
        "u8-vec-ref",
        "u8-vec-resample-h",
        "u8-vec-resample-v16",
        "u8-vec-swizzle4",
        "u8-vec-vp8-lpf",
        "u8-vec-set",
        "u8-vec-sum",
        "u8-vecp",
        "unix-accept",
        "unix-close",
        "unix-connect",
        "unix-listen",
        "unix-read-line",
        "unix-read-line-bounded",
        "unix-write",
        "unix-write-bounded",
        "uring-batch-pread-u8",
        "uring-batch-pwrite-sync",
        "uring-probe",
        "vec",
        "vec-len",
        "vec-make",
        "vec-ref",
        "vec-set",
        "vecp",
        "write-file",
        "write-stdout",
        "xa-jit-call",
        "xa-jit-sandbox",
        "xa-jit-sandbox-isolated",
        "xa-jit-sandbox-stats",
        "xa-try",
        "xa-write-elf-raw",
        "bytes-aes128-cbc-mac",
        "bytes-aes128-ctr32be",
        "bytes-aes128-ecb-block",
        "bytes-aes128-ecb-decrypt-block",
        "bytes-aes256-ecb-block",
        "bytes-aes256-ecb-decrypt-block",
        "bytes-crc32c",
        "bytes-from-tvec",
        "bytes-to-f32-vec",
        "bytes-to-f64-vec",
        "bytes-to-i32-vec",
        "bytes-to-i64-vec",
        "f16-bits->f32",
        "f32->f16-bits",
        "f32-fma",
        "f64-fma",
        "f32-beam-search",
        "f32-beam-step",
        "f32-vec-dot-at",
        "f32-vec-dot-batch",
        "f32-vec-dot-rows",
        "f32-vec-rng-select",
        "f64-beam-merge",
        "f64-beam-pop",
        "f64-beam-reset",
        "f64-beam-sort",
        "f64-vec-dot-sel",
        "f64-vec-filter-sel",
        "f64-vec-mask-dot",
        "f64-vec-mask-filter",
        "f64-vec-mul-add1",
        "f64-vec-scatter-add",
        "f64-vec-scatter-add2",
        "fd-mmap-read-f32-vec",
        "fd-mmap-read-i32-vec",
        "i32-vec-filter-range",
        "i32-vec-filter-sel",
        "i32-vec-hist",
        "i32-vec-mask-range",
        "i32-vec-pack-cond",
        "i32-vec-argon2-fill-block",
        "i64-vec-count-distinct-sel",
        "i64-vec-ecc",
        "i64-vec-hash-sum",
        "i64-vec-ntt",
        "i64-vec-pqmul",
        "i64-vec-radix-part8",
        "u8-vec-adc-rows",
        "u8-vec-blit-2d",
        "u8-vec-copy",
        "u8-vec-copy-str-2d",
        "u8-vec-fill",
        "u8-vec-eq-range",
        "u8-vec-hamming-rows",
        "u8-vec-set-u16",
        "u8-vec-set-u32",
        "u8-vec-set-u56",
        "secret-slot-aead-seal-into",
        "secret-slot-aead-open-into",
        "secret-slot-quic-1rtt-seal-into",
        "secret-slot-quic-1rtt-open-into",
        "u64",
        "u64->i64",
        "u64-not",
        "u64-bswap",
        "u64+",
        "u64-",
        "u64*",
        "u64-mulhi",
        "u64-div",
        "u64-rem",
        "u64-add-carry",
        "u64-sub-borrow",
        "u64-and",
        "u64-or",
        "u64-xor",
        "u64-shl",
        "u64-shr",
        "u64-sar",
        "u64-rotl",
        "u64-rotr",
        "u64=",
        "u64<",
        "u64<=",
        "u64>",
        "u64>=",
        "u8-vec-u16-at",
        "u8-vec-u32-at",
        "u8-vec-u56-at",
        "i32-vec-jpeg-idct8x8",
        "i32-vec-vp8l-xform",
        "i64-vec-jpeg-fdct8x8",
        "u8-vec-png-unfilter-row",
        "u8-vec-vp8-lpf",
        "ext-bytes-f32-dot-at",
        "ext-bytes-f32-dot-batch",
        "ext-bytes-f32-l2-at",
        "uring-close",
        "uring-open",
        "uring-ring-pread-u8",
        "uring-ring-pwrite-sync",
        "vec-append",
        "vec-drop",
        "vec-push",
        "vec-sub",
        "vec-tail",
        "vec-take"
    ].

%% Build a string lookup set from a list of names.
% -spec xav_air_build_str_set(xai_str_list(), xai_str_set()) -> xai_str_set().
xav_air_build_str_set(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> xav_air_build_str_set(al_cdr(Xs), al_put(M, al_car(Xs), true))
    end.

%% Tests whether `cn` uses the `__xa_b_` builtin-closure alias prefix.
% -spec xav_air_bi_alias_p(string()) -> boolean().
xav_air_bi_alias_p(Cn) ->
    ((al_len(Cn) >= 7) andalso (al_sub(Cn, 0, 7) =:= "__xa_b_")).

%% Tests whether an AIR operand names an SSA variable (a non-nil, non-t symbol).
% -spec xav_air_var_opnd_p(any()) -> boolean().
xav_air_var_opnd_p(X) ->
    (is_atom(X) andalso (not (X =:= nil orelse X =:= [])) andalso (not (X =:= true))).

%% Recognize canonical lane-typed vectors, excluding malformed vector type forms.
% local
% -spec xav_air_vec_ty_p(any()) -> boolean().
xav_air_vec_ty_p(Ty) ->
    case is_list(Ty) of true -> xav_str_starts_with_p(Ty, "vec:"); false -> nil end.

%% Canonical AIR value types: scalar machine types, boxed values, pointers and lane-typed vectors.
% -spec xav_air_valid_ty_p(any()) -> boolean().
xav_air_valid_ty_p(Ty) ->
    case is_list(Ty) of
        true ->
            case (Ty =:= "val") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (Ty =:= "ptr") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (Ty =:= "i64") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (Ty =:= "i32") of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case (Ty =:= "i16") of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    case (Ty =:= "i8") of
                                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                        _ ->
                                                            case (Ty =:= "b1") of
                                                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                _ ->
                                                                    case (Ty =:= "f64") of
                                                                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                        _ ->
                                                                            case (Ty =:= "f32") of
                                                                                AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                                _ ->
                                                                                    xav_air_vec_ty_p(Ty)
                                                                            end
                                                                    end
                                                            end
                                                    end
                                            end
                                    end
                            end
                    end
            end;
        false -> nil
    end.

%% Unboxed raw integer types i8..i64 (xa-air-v-raw-int-type-p).
% -spec xav_air_raw_int_ty_p(any()) -> boolean().
xav_air_raw_int_ty_p(Ty) ->
    ((Ty =:= "i64") orelse (Ty =:= "i32") orelse (Ty =:= "i16") orelse (Ty =:= "i8")).

%% Byte width of a type that l.bitcast may reinterpret (i8..i64, f32, f64), or -1 for val, ptr, b1, vec and unknowns.
% -spec xav_air_bitcast_bytes(any()) -> integer().
xav_air_bitcast_bytes(Ty) ->
    case ((Ty =:= "i64") orelse (Ty =:= "f64")) of
        true -> 8;
        false -> case ((Ty =:= "i32") orelse (Ty =:= "f32")) of
            true -> 4;
            false -> case (Ty =:= "i16") of
                true -> 2;
                false -> case (Ty =:= "i8") of
                    true -> 1;
                    false -> -1
                end
            end
        end
    end.

%% Whether type `ty` is in class `cls`: an exact type name, or "raw-int" (i8..i64), "float" (f32/f64), "scalar" (a raw
%% integer or float), "mem-base" (val/ptr), "int-or-ptr", "i64-or-ptr", "val-or-i64", "val-or-raw-int",
%% "b1-or-raw-int" or "i64-or-i8".
% -spec xav_air_ty_in_p(any(), string()) -> boolean().
xav_air_ty_in_p(Ty, Cls) ->
    case (not is_list(Ty)) of
        true -> nil;
        false -> case (Cls =:= "vec") of
            true -> xav_air_vec_ty_p(Ty);
            false -> case (Cls =:= "raw-int") of
                true -> xav_air_raw_int_ty_p(Ty);
                false -> case (Cls =:= "float") of
                    true -> ((Ty =:= "f64") orelse (Ty =:= "f32"));
                    false -> case (Cls =:= "scalar") of
                        true -> case xav_air_raw_int_ty_p(Ty) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                ((Ty =:= "f64") orelse (Ty =:= "f32"))
                        end;
                        false -> case (Cls =:= "mem-base") of
                            true -> ((Ty =:= "val") orelse (Ty =:= "ptr"));
                            false -> case (Cls =:= "int-or-ptr") of
                                true -> case xav_air_raw_int_ty_p(Ty) of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        (Ty =:= "ptr")
                                end;
                                false -> case (Cls =:= "i64-or-ptr") of
                                    true -> ((Ty =:= "i64") orelse (Ty =:= "ptr"));
                                    false -> case (Cls =:= "val-or-i64") of
                                        true -> ((Ty =:= "val") orelse (Ty =:= "i64"));
                                        false -> case (Cls =:= "val-or-raw-int") of
                                            true -> case (Ty =:= "val") of
                                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                _ ->
                                                    xav_air_raw_int_ty_p(Ty)
                                            end;
                                            false -> case (Cls =:= "b1-or-raw-int") of
                                                true -> case (Ty =:= "b1") of
                                                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                    _ ->
                                                        xav_air_raw_int_ty_p(Ty)
                                                end;
                                                false -> case (Cls =:= "i64-or-i8") of
                                                    true -> ((Ty =:= "i64") orelse (Ty =:= "i8"));
                                                    false -> (Ty =:= Cls)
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

%% Printable name of a possibly missing type.
% -spec xav_air_ty_name(any()) -> string().
xav_air_ty_name(Ty) ->
    case is_list(Ty) of
        true -> Ty;
        false -> "none"
    end.

%% Type of an operand as xa-air-v-op-type infers it: an SSA variable's declared type, i64 for (i N), f64 for (f X),
%% val for nil, t, (sym S), (str S), (data D) and string literals, and nil for non-value forms ((type T), blocks).
% -spec xav_air_opnd_ty(any(), xai_str_str_map()) -> string() | nil.
xav_air_opnd_ty(X, ValTy) ->
    case al_truthy(xav_air_var_opnd_p(X)) of
        true -> al_map_get_or(ValTy, al_str(X), nil);
        false -> case ((X =:= nil orelse X =:= []) orelse (X =:= true) orelse is_list(X)) of
            true -> "val";
            false -> case is_float(X) of
                true -> "f64";
                false -> case is_number(X) of
                    true -> "i64";
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> H = xav_air_id(al_car(X)),
                        case (H =:= "i") of
                            true -> "i64";
                            false -> case (H =:= "f") of
                                true -> "f64";
                                false -> case ((H =:= "sym") orelse (H =:= "str") orelse (H =:= "data")) of
                                    true -> "val";
                                    false -> nil
                                end
                            end
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% The i-th operand of `xs`, or an empty-vector placeholder (typed nil by xav-air-opnd-ty) when `xs` is too short, so a
%% missing operand is never mistaken for the nil literal, which is a val.
% -spec xav_air_nth_opnd(any(), integer()) -> any().
xav_air_nth_opnd(Xs, I) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> al_vec([]);
        false -> case (I =< 0) of
            true -> al_car(Xs);
            false -> xav_air_nth_opnd(al_cdr(Xs), al_wrap((I - 1)))
        end
    end.

%% Error unless operand `x` (described by `what`) has a type in class `cls`.
% -spec xav_air_opnd_in_err(any(), string(), xai_str_str_map(), string()) -> string() | nil.
xav_air_opnd_in_err(X, Cls, ValTy, What) ->
    Ty = xav_air_opnd_ty(X, ValTy),
    case al_truthy(xav_air_ty_in_p(Ty, Cls)) of
        true -> nil;
        false -> (What ++ " must be " ++ Cls ++ " (got " ++ xav_air_ty_name(Ty) ++ ")")
    end.

%% Error for the first operand of `xs` (numbered from `i`) whose type is outside class `cls`, or nil.
% -spec xav_air_opnds_in_err(any(), string(), xai_str_str_map(), string(), integer()) -> string() | nil.
xav_air_opnds_in_err(Xs, Cls, ValTy, Op, I) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xav_air_ty_in_p(xav_air_opnd_ty(al_car(Xs), ValTy), Cls)) of
            true -> xav_air_opnds_in_err(al_cdr(Xs), Cls, ValTy, Op, al_wrap((I + 1)));
            false -> xav_air_opnd_in_err(al_car(Xs), Cls, ValTy, (Op ++ " operand " ++ al_str(I)))
        end
    end.

%% Error unless the instruction has exactly one destination and its type is in class `cls`.
% -spec xav_air_dst1_err(xai_str_pair_list(), string(), string()) -> string() | nil.
xav_air_dst1_err(Dsts, Cls, Op) ->
    case ((is_list(Dsts) andalso Dsts =/= []) andalso
        al_null(al_cdr(Dsts)) andalso
        al_truthy(xav_air_ty_in_p(al_cdr(al_car(Dsts)), Cls))) of
        true -> nil;
        false -> (Op ++ " must produce exactly 1 " ++ Cls ++ " destination")
    end.

%% Error for the first destination whose declared type is outside class `cls`, or nil.
% -spec xav_air_dsts_in_err(xai_str_pair_list(), string(), string()) -> string() | nil.
xav_air_dsts_in_err(Dsts, Cls, Op) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> nil;
        false -> case al_truthy(xav_air_ty_in_p(al_cdr(al_car(Dsts)), Cls)) of
            true -> xav_air_dsts_in_err(al_cdr(Dsts), Cls, Op);
            false -> (Op ++ " destination '" ++ al_car(al_car(Dsts)) ++ "' must be " ++ Cls ++ " (got " ++ al_cdr(al_car(Dsts)) ++ ")")
        end
    end.

%% Error unless the instruction has no destinations.
% -spec xav_air_no_dst_err(xai_str_pair_list(), string()) -> string() | nil.
xav_air_no_dst_err(Dsts, Op) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> nil;
        false -> (Op ++ " cannot have destinations")
    end.

%% Error for the first destination whose declared type is not a valid AIR type, or nil.
% -spec xav_air_dsts_valid_err(xai_str_pair_list(), string()) -> string() | nil.
xav_air_dsts_valid_err(Dsts, Op) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> nil;
        false -> case al_truthy(xav_air_valid_ty_p(al_cdr(al_car(Dsts)))) of
            true -> xav_air_dsts_valid_err(al_cdr(Dsts), Op);
            false -> (Op ++ " destination '" ++ al_car(al_car(Dsts)) ++ "' has invalid AIR type " ++ al_cdr(al_car(Dsts)))
        end
    end.

%% Tests whether any parsed `(name . type)` destination has type `ptr`.
% -spec xav_air_has_ptr_dst_p(xai_str_pair_list()) -> boolean().
xav_air_has_ptr_dst_p(Dsts) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> nil;
        false -> case (al_cdr(al_car(Dsts)) =:= "ptr") of
            true -> true;
            false -> xav_air_has_ptr_dst_p(al_cdr(Dsts))
        end
    end.

%% The type of a leading (type T) operand (canonicalized by xav-air-type-str), or nil when there is none.
% -spec xav_air_lead_ty(any()) -> string() | nil.
xav_air_lead_ty(Args) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_car(Args)) andalso
        (xav_air_id(al_car(al_car(Args))) =:= "type") andalso
        al_pairp(al_cdr(al_car(Args)))) of
        true -> xav_air_type_str(al_nth(1, al_car(Args)));
        false -> nil
    end.

%% The operands that follow an optional leading (type T).
% -spec xav_air_after_ty(any()) -> any().
xav_air_after_ty(Args) ->
    case al_null(xav_air_lead_ty(Args)) of
        true -> Args;
        false -> al_cdr(Args)
    end.

%% Tests whether an operand is a (kind K) guard-kind immediate (the optional first operand of h.is and h.check).
% -spec xav_air_kind_opnd_p(any()) -> boolean().
xav_air_kind_opnd_p(X) ->
    ((is_list(X) andalso X =/= []) andalso (xav_air_id(al_car(X)) =:= "kind")).

%% Extract an optional leading struct kind from `(kind K)` or a bare kind symbol not bound as an SSA variable.
% -spec xav_air_struct_kind(any(), xai_str_str_map()) -> string() | nil.
xav_air_struct_kind(X, ValTy) ->
    case (al_truthy(xav_air_kind_opnd_p(X)) andalso al_pairp(al_cdr(X))) of
        true -> xav_air_id(al_nth(1, X));
        false -> case (is_atom(X) andalso
            (not (X =:= nil orelse X =:= [])) andalso
            (not (X =:= true)) andalso
            (not maps:is_key(al_str(X), ValTy))) of
            true -> K = al_str(X),
            case ((K =:= "raw-i64-struct") orelse
                (K =:= "raw-f64-struct") orelse
                (K =:= "vec") orelse
                (K =:= "struct")) of
                true -> K;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Tests whether an operand is a (sym S) immediate.
% -spec xav_air_sym_opnd_p(any()) -> boolean().
xav_air_sym_opnd_p(X) ->
    ((is_list(X) andalso X =/= []) andalso
        (xav_air_id(al_car(X)) =:= "sym") andalso
        al_pairp(al_cdr(X))).

%% Tests whether an operand is an integer (i N) immediate.
% -spec xav_air_int_imm_p(any()) -> boolean().
xav_air_int_imm_p(X) ->
    ((is_list(X) andalso X =/= []) andalso
        (xav_air_id(al_car(X)) =:= "i") andalso
        al_pairp(al_cdr(X)) andalso
        is_number(al_nth(1, X)) andalso
        (not is_float(al_nth(1, X)))).

%% Tests whether `op` starts with the two-character family prefix `pfx` ("h." or "v.").
% -spec xav_air_op_family_p(string(), string()) -> boolean().
xav_air_op_family_p(Op, Pfx) ->
    ((al_len(Op) >= 2) andalso (al_sub(Op, 0, 2) =:= Pfx)).

%% Memory and atomic ops whose first operand is a mandatory (type T) (xa-air-op-takes-type0-p).
% -spec xav_air_type0_op_p(string()) -> boolean().
xav_air_type0_op_p(Op) ->
    ((Op =:= "l.load") orelse
        (Op =:= "l.load.imm") orelse
        (Op =:= "l.load.vol") orelse
        (Op =:= "l.loadx") orelse
        (Op =:= "l.store") orelse
        (Op =:= "l.store.vol") orelse
        (Op =:= "l.storex") orelse
        (Op =:= "l.load.acq") orelse
        (Op =:= "l.load.sc") orelse
        (Op =:= "l.store.rel") orelse
        (Op =:= "l.store.sc") orelse
        (Op =:= "l.cas") orelse
        (Op =:= "l.xchg") orelse
        (Op =:= "l.xadd") orelse
        (Op =:= "v.load") orelse
        (Op =:= "v.store")).

%% Load ops whose first operand after the (type T) is the memory base.
% -spec xav_air_mem_load_op_p(string()) -> boolean().
xav_air_mem_load_op_p(Op) ->
    ((Op =:= "l.load") orelse
        (Op =:= "l.load.imm") orelse
        (Op =:= "l.load.vol") orelse
        (Op =:= "l.load.acq") orelse
        (Op =:= "l.load.sc") orelse
        (Op =:= "l.loadx") orelse
        (Op =:= "v.load")).

%% Memory ops (loads, stores and atomics) whose base operand must be a `val` or `ptr`.
% -spec xav_air_mem_base_op_p(string()) -> boolean().
xav_air_mem_base_op_p(Op) ->
    case xav_air_mem_load_op_p(Op) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Op =:= "l.store") orelse
                (Op =:= "l.store.vol") orelse
                (Op =:= "l.storex") orelse
                (Op =:= "l.store.wb") orelse
                (Op =:= "l.store.rel") orelse
                (Op =:= "l.store.sc") orelse
                (Op =:= "l.cas") orelse
                (Op =:= "l.xadd") orelse
                (Op =:= "l.xchg") orelse
                (Op =:= "v.store"))
    end.

%% Raw-integer ALU ops taking and producing i8..i64 only (never a val or ptr, so neither can be laundered).
% -spec xav_air_raw_int_op_p(string()) -> boolean().
xav_air_raw_int_op_p(Op) ->
    ((Op =:= "l.add") orelse
        (Op =:= "l.sub") orelse
        (Op =:= "l.mul") orelse
        (Op =:= "l.and") orelse
        (Op =:= "l.or") orelse
        (Op =:= "l.xor") orelse
        (Op =:= "l.shl") orelse
        (Op =:= "l.shr") orelse
        (Op =:= "l.sar") orelse
        (Op =:= "l.sdiv") orelse
        (Op =:= "l.udiv") orelse
        (Op =:= "l.srem") orelse
        (Op =:= "l.urem") orelse
        (Op =:= "l.mulh") orelse
        (Op =:= "l.umulh") orelse
        (Op =:= "l.not") orelse
        (Op =:= "l.neg") orelse
        (Op =:= "l.popcnt") orelse
        (Op =:= "l.clz") orelse
        (Op =:= "l.ctz") orelse
        (Op =:= "l.bswap") orelse
        (Op =:= "l.rotr32")).

%% Overflow and carry ops producing (i64 b1) from i64 operands.
% -spec xav_air_ovf_op_p(string()) -> boolean().
xav_air_ovf_op_p(Op) ->
    ((Op =:= "l.add.ovf") orelse
        (Op =:= "l.sub.ovf") orelse
        (Op =:= "l.mul.ovf") orelse
        (Op =:= "l.add.c") orelse
        (Op =:= "l.sub.c")).

%% Integer and pointer comparisons producing a b1.
% -spec xav_air_int_cmp_op_p(string()) -> boolean().
xav_air_int_cmp_op_p(Op) ->
    ((Op =:= "l.eq") orelse
        (Op =:= "l.ne") orelse
        (Op =:= "l.lt") orelse
        (Op =:= "l.le") orelse
        (Op =:= "l.gt") orelse
        (Op =:= "l.ge") orelse
        (Op =:= "l.ult") orelse
        (Op =:= "l.ule") orelse
        (Op =:= "l.ugt") orelse
        (Op =:= "l.uge")).

%% AIR-H predicates producing a b1 from val operands.
% -spec xav_air_h_pred_op_p(string()) -> boolean().
xav_air_h_pred_op_p(Op) ->
    ((Op =:= "h.is") orelse
        (Op =:= "h.null?") orelse
        (Op =:= "h.fx.eq") orelse
        (Op =:= "h.fx.lt") orelse
        (Op =:= "h.fx.le") orelse
        (Op =:= "h.fx.gt") orelse
        (Op =:= "h.fx.ge") orelse
        (Op =:= "h.num.eq") orelse
        (Op =:= "h.lt") orelse
        (Op =:= "h.le") orelse
        (Op =:= "h.gt") orelse
        (Op =:= "h.ge") orelse
        (Op =:= "h.eq") orelse
        (Op =:= "h.ne") orelse
        (Op =:= "h.equal")).

%% AIR-H value ops producing one val from val operands.
% -spec xav_air_h_val_op_p(string()) -> boolean().
xav_air_h_val_op_p(Op) ->
    ((Op =:= "h.check") orelse
        (Op =:= "h.add") orelse
        (Op =:= "h.sub") orelse
        (Op =:= "h.mul") orelse
        (Op =:= "h.div") orelse
        (Op =:= "h.mod") orelse
        (Op =:= "h.fx.add") orelse
        (Op =:= "h.fx.sub") orelse
        (Op =:= "h.fx.mul") orelse
        (Op =:= "h.fx.div") orelse
        (Op =:= "h.fx.mod") orelse
        (Op =:= "h.fx.and") orelse
        (Op =:= "h.fx.or") orelse
        (Op =:= "h.fx.xor") orelse
        (Op =:= "h.fx.shl") orelse
        (Op =:= "h.fx.shr") orelse
        (Op =:= "h.cons") orelse
        (Op =:= "h.car") orelse
        (Op =:= "h.cdr") orelse
        (Op =:= "h.vec.new") orelse
        (Op =:= "h.vec.len") orelse
        (Op =:= "h.str.len") orelse
        (Op =:= "h.str.cat") orelse
        (Op =:= "h.map.get") orelse
        (Op =:= "h.map.put") orelse
        (Op =:= "h.map.put.reuse") orelse
        (Op =:= "h.rev.reuse")).

%% Tests whether an instruction carries a `(type ptr)` operand: a raw pointer stored to and reloaded from memory or
%% the TC block leaves SSA, so Rule P1 could not see it cross a safepoint.
% -spec xav_air_has_ptr_type_arg_p(any()) -> boolean().
xav_air_has_ptr_type_arg_p(Args) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Args)) andalso
            (xav_air_id(al_car(al_car(Args))) =:= "type") andalso
            al_pairp(al_cdr(al_car(Args))) andalso
            (xav_air_type_str(al_nth(1, al_car(Args))) =:= "ptr")) of
            true -> true;
            false -> xav_air_has_ptr_type_arg_p(al_cdr(Args))
        end
    end.

%% Destination and stored-value typing of a memory op (xa-air-v-check-inst-typing) given its (type T) name `mty`
%% ("none" if absent) and the operands `rem` after it: loads and l.xchg/l.xadd define exactly one value of type T,
%% stores define nothing and store a T value (a val for l.store.wb, a vector for v.store), and l.cas swaps T values.
% -spec xav_air_mem_value_err(xai_str_pair_list(), string(), string(), any(), xai_str_str_map()) -> string() | nil.
xav_air_mem_value_err(Dsts, Op, Mty, Rem, ValTy) ->
    D0 = case (is_list(Dsts) andalso Dsts =/= []) of
        true -> al_cdr(al_car(Dsts));
        false -> nil
    end,
    case al_truthy(xav_air_mem_load_op_p(Op)) of
        true -> case (not ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts)))) of
            true -> (Op ++ " requires exactly 1 destination");
            false -> case ((Op =:= "v.load") andalso (not al_truthy(xav_air_vec_ty_p(D0)))) of
                true -> "v.load must produce a vec destination";
                false -> case (not (D0 =:= Mty)) of
                    true -> (Op ++ " destination type " ++ xav_air_ty_name(D0) ++ " mismatches (type " ++ Mty ++ ")");
                    false -> nil
                end
            end
        end;
        false -> case ((Op =:= "l.store") orelse
            (Op =:= "l.store.vol") orelse
            (Op =:= "l.store.rel") orelse
            (Op =:= "l.store.sc")) of
            true -> case xav_air_no_dst_err(Dsts, Op) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xav_air_opnd_in_err(xav_air_nth_opnd(Rem, 2), Mty, ValTy, (Op ++ " stored value"))
            end;
            false -> case (Op =:= "l.storex") of
                true -> case xav_air_no_dst_err(Dsts, Op) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        xav_air_opnd_in_err(
                            xav_air_nth_opnd(Rem, al_wrap((xav_list_len(Rem) - 1))),
                            Mty,
                            ValTy,
                            "l.storex stored value"
                        )
                end;
                false -> case (Op =:= "l.store.wb") of
                    true -> case (not (Dsts =:= nil orelse Dsts =:= [])) of
                        true -> "l.store.wb cannot have destinations";
                        false -> case (not ((Mty =:= "none") orelse (Mty =:= "val"))) of
                            true -> "l.store.wb (type T) must be val";
                            false -> case (not (xav_list_len(Rem) =:= 3)) of
                                true -> "l.store.wb expects base, offset and value operands";
                                false -> xav_air_opnd_in_err(xav_air_nth_opnd(Rem, 2), "val", ValTy, "l.store.wb value")
                            end
                        end
                    end;
                    false -> case (Op =:= "v.store") of
                        true -> case xav_air_no_dst_err(Dsts, Op) of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                case case al_truthy(xav_air_vec_ty_p(Mty)) of
                                    true -> nil;
                                    false -> "v.store (type T) must be a vector type"
                                end of
                                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                    _ ->
                                        xav_air_opnd_in_err(xav_air_nth_opnd(Rem, 2), "vec", ValTy, "v.store value")
                                end
                        end;
                        false -> case (Op =:= "l.cas") of
                            true -> case (not ((xav_list_len(Dsts) =:= 1) orelse (xav_list_len(Dsts) =:= 2))) of
                                true -> "l.cas must have 1 or 2 destinations";
                                false -> case (not (D0 =:= Mty)) of
                                    true -> "l.cas old-value destination must match its (type T)";
                                    false -> case (al_pairp(al_cdr(Dsts)) andalso
                                        (not al_truthy(xav_air_ty_in_p(al_cdr(al_nth(1, Dsts)), "b1-or-raw-int")))) of
                                        true -> "l.cas success destination must be b1 or a raw integer";
                                        false -> case xav_air_opnd_in_err(xav_air_nth_opnd(Rem, 2), Mty, ValTy, "l.cas expected value") of
                                            AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                            _ ->
                                                xav_air_opnd_in_err(xav_air_nth_opnd(Rem, 3), Mty, ValTy, "l.cas new value")
                                        end
                                    end
                                end
                            end;
                            false -> case ((Op =:= "l.xchg") orelse (Op =:= "l.xadd")) of
                                true -> case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts)) andalso (D0 =:= Mty)) of
                                    true -> xav_air_opnd_in_err(xav_air_nth_opnd(Rem, 2), Mty, ValTy, (Op ++ " value"));
                                    false -> (Op ++ " must produce exactly 1 destination of its (type T)")
                                end;
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when `op` writes memory (store or atomic RMW), forbidding static read-only `(data ...)` as its base.
% local
% -spec xav_air_mem_write_op_p(string()) -> boolean().
xav_air_mem_write_op_p(Op) ->
    ((Op =:= "l.store") orelse
        (Op =:= "l.store.vol") orelse
        (Op =:= "l.store.rel") orelse
        (Op =:= "l.store.sc") orelse
        (Op =:= "l.storex") orelse
        (Op =:= "l.store.wb") orelse
        (Op =:= "v.store") orelse
        (Op =:= "l.cas") orelse
        (Op =:= "l.xchg") orelse
        (Op =:= "l.xadd")).

%% True when `x` is a static `(data ...)` operand.
% local
% -spec xav_air_data_opnd_p(any()) -> boolean().
xav_air_data_opnd_p(X) ->
    ((is_list(X) andalso X =/= []) andalso (xav_air_id(al_car(X)) =:= "data")).

%% Validate optional `scale` and `off` operands of `l.loadx` / `l.storex` are i64.
% local
% -spec xav_air_idx_tail_err(string(), any(), xai_str_str_map()) -> string() | nil.
xav_air_idx_tail_err(Op, Rem, ValTy) ->
    StP = (Op =:= "l.storex"),
    Nrem = xav_list_len(Rem),
    ScErr = case (Nrem >= case al_truthy(StP) of
        true -> 4;
        false -> 3
    end) of
        true -> xav_air_opnd_in_err(xav_air_nth_opnd(Rem, 2), "i64", ValTy, (Op ++ " scale"));
        false -> nil
    end,
    case ScErr of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Nrem >= case al_truthy(StP) of
                true -> 5;
                false -> 4
            end) of
                true -> xav_air_opnd_in_err(xav_air_nth_opnd(Rem, 3), "i64", ValTy, (Op ++ " offset"));
                false -> nil
            end
    end.

%% Typing of memory and atomic ops (xa-air-v-check-inst-typing): a valid leading (type T) on every typed access (never
%% ptr: a raw pointer that leaves SSA escapes Rule P1), T equal to the loaded or stored value type, a val/ptr base
%% (never immutable `(data ...)` on writes), and i64 offset/index/scale operands.
% -spec xav_air_mem_typing_err(xai_str_pair_list(), string(), any(), xai_str_str_map()) -> string() | nil.
xav_air_mem_typing_err(Dsts, Op, Args, ValTy) ->
    Mty = xav_air_lead_ty(Args),
    Rem = xav_air_after_ty(Args),
    BaseOp = xav_air_nth_opnd(Rem, 0),
    case (al_truthy(xav_air_type0_op_p(Op)) andalso (Mty =:= nil orelse Mty =:= [])) of
        true -> (Op ++ " requires a leading (type T) operand");
        false -> case ((not (Mty =:= nil orelse Mty =:= [])) andalso (not al_truthy(xav_air_valid_ty_p(Mty)))) of
            true -> (Op ++ " has an invalid (type " ++ Mty ++ ")");
            false -> case (al_truthy(xav_air_mem_write_op_p(Op)) andalso al_truthy(xav_air_data_opnd_p(BaseOp))) of
                true -> (Op ++ " illegal on immutable static data base");
                false -> case xav_air_opnd_in_err(BaseOp, "mem-base", ValTy, (Op ++ " memory base")) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case xav_air_opnd_in_err(
                            xav_air_nth_opnd(Rem, 1),
                            "i64",
                            ValTy,
                            (Op ++ case ((Op =:= "l.loadx") orelse (Op =:= "l.storex")) of
                                true -> " index";
                                false -> " offset"
                            end)
                        ) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case case ((Op =:= "l.loadx") orelse (Op =:= "l.storex")) of
                                    true -> xav_air_idx_tail_err(Op, Rem, ValTy);
                                    false -> nil
                                end of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        xav_air_mem_value_err(Dsts, Op, xav_air_ty_name(Mty), Rem, ValTy)
                                end
                        end
                end
            end
        end
    end.

%% The slot name a TC operand denotes ((sym S), (str S), (kind K) or a string literal, as xa-air-v-tc-slot-name).
% -spec xav_air_tc_slot_name(any()) -> string() | nil.
xav_air_tc_slot_name(X) ->
    case is_list(X) of
        true -> X;
        false -> case ((is_list(X) andalso X =/= []) andalso
            al_pairp(al_cdr(X)) andalso
            ((xav_air_id(al_car(X)) =:= "sym") orelse
                (xav_air_id(al_car(X)) =:= "str") orelse
                (xav_air_id(al_car(X)) =:= "kind"))) of
            true -> V = al_nth(1, X),
            case is_atom(V) of
                true -> al_str(V);
                false -> case is_list(V) of
                    true -> V;
                    false -> nil
                end
            end;
            false -> nil
        end
    end.

%% Index check of an indexed TC access in an unprivileged module (xa-air-v-check-tc-idx): an i64 immediate (a dynamic
%% index needs a privileged module) within an array slot of `qwords` words.
% -spec xav_air_tc_idx_err(any(), string(), string(), integer(), xai_str_str_map()) -> string() | nil.
xav_air_tc_idx_err(X, Op, Sname, Qwords, ValTy) ->
    case (not (xav_air_opnd_ty(X, ValTy) =:= "i64")) of
        true -> (Op ++ " index must have type i64");
        false -> case (Qwords =:= 1) of
            true -> (Op ++ " indexed form not allowed on scalar slot " ++ Sname);
            false -> case (not al_truthy(xav_air_int_imm_p(X))) of
                true -> (Op ++ " dynamic TC index requires privileged module");
                false -> case ((al_nth(1, X) < 0) orelse (al_nth(1, X) >= Qwords)) of
                    true -> (Op ++ " index out of bounds for TC slot " ++ Sname ++ ": " ++ al_str(al_nth(1, X)));
                    false -> nil
                end
            end
        end
    end.

%% Typing of l.tc.store's value operand `vx`: a (type T) match, never a raw ptr, and a val for a GC-scanned slot.
% -spec xav_air_tc_store_val_err(any(), string() | nil, boolean(), string(), xai_str_str_map()) -> string() | nil.
xav_air_tc_store_val_err(Vx, Mty, ScannedP, Sname, ValTy) ->
    Vty = xav_air_opnd_ty(Vx, ValTy),
    case ((Vty =:= nil orelse Vty =:= []) orelse
        ((not (Mty =:= nil orelse Mty =:= [])) andalso (not (Vty =:= Mty)))) of
        true -> "l.tc.store value type mismatches (type T)";
        false -> case (Vty =:= "ptr") of
            true -> "l.tc.store cannot store a raw ptr (it would leave SSA and escape Rule P1)";
            false -> case (al_truthy(ScannedP) andalso (not (Vty =:= "val"))) of
                true -> ("Cannot store non-val type " ++ Vty ++ " into GC-scanned TC slot " ++ Sname);
                false -> nil
            end
        end
    end.

%% TC op typing in an unprivileged module (xa-air-v-check-tc-op): a known slot, public unless reading the sandbox mode
%% into one i64, a (type T) matching the loaded or stored value, val values for GC-scanned slots, in-range immediate
%% indices on array slots only, and never a raw ptr in or out of the TC block.
% -spec xav_air_tc_typing_err(xai_str_pair_list(), string(), any(), xai_str_str_map()) -> string() | nil.
xav_air_tc_typing_err(Dsts, Op, Args, ValTy) ->
    Mty = xav_air_lead_ty(Args),
    Rem = xav_air_after_ty(Args),
    Nrem = xav_list_len(Rem),
    Sname = xav_air_ty_name(xav_air_tc_slot_name(xav_air_nth_opnd(Rem, 0))),
    Row = xav_air_tc_slot_row(Sname, xav_air_tc_slot_rows()),
    LoadP = (Op =:= "l.tc.load"),
    D0 = case (is_list(Dsts) andalso Dsts =/= []) of
        true -> al_cdr(al_car(Dsts));
        false -> nil
    end,
    case ((not (Mty =:= nil orelse Mty =:= [])) andalso (not al_truthy(xav_air_valid_ty_p(Mty)))) of
        true -> (Op ++ " has an invalid (type " ++ Mty ++ ")");
        false -> case (Row =:= nil orelse Row =:= []) of
            true -> ("Unknown or invalid TC slot in " ++ Op);
            false -> case ((not al_truthy(al_nth(3, Row))) andalso
                (not (al_truthy(LoadP) andalso
                    (Sname =:= "sandbox") andalso
                    (Nrem =:= 1) andalso
                    (is_list(Dsts) andalso Dsts =/= []) andalso
                    al_null(al_cdr(Dsts)) andalso
                    (D0 =:= "i64")))) of
                true -> (Op ++ " on privileged TC slot requires privileged module: " ++ Sname);
                false -> case al_truthy(LoadP) of
                    true -> case (not ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts)))) of
                        true -> "l.tc.load must have 1 destination";
                        false -> case ((not (Mty =:= nil orelse Mty =:= [])) andalso (not (D0 =:= Mty))) of
                            true -> "l.tc.load destination type mismatches (type T)";
                            false -> case (D0 =:= "ptr") of
                                true -> "l.tc.load cannot define a ptr destination (a raw ptr never crosses the TC block)";
                                false -> case (al_truthy(al_nth(1, Row)) andalso (not (D0 =:= "val"))) of
                                    true -> ("GC-scanned TC slot " ++ Sname ++ " requires a val destination");
                                    false -> case (Nrem =:= 1) of
                                        true -> nil;
                                        false -> case (Nrem =:= 2) of
                                            true -> xav_air_tc_idx_err(al_nth(1, Rem), Op, Sname, al_nth(2, Row), ValTy);
                                            false -> "Malformed l.tc.load operands"
                                        end
                                    end
                                end
                            end
                        end
                    end;
                    false -> case (not (Dsts =:= nil orelse Dsts =:= [])) of
                        true -> "l.tc.store cannot have destinations";
                        false -> case (Nrem =:= 2) of
                            true -> xav_air_tc_store_val_err(al_nth(1, Rem), Mty, al_nth(1, Row), Sname, ValTy);
                            false -> case (Nrem =:= 3) of
                                true -> case xav_air_tc_idx_err(al_nth(1, Rem), Op, Sname, al_nth(2, Row), ValTy) of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        xav_air_tc_store_val_err(al_nth(2, Rem), Mty, al_nth(1, Row), Sname, ValTy)
                                end;
                                false -> "Malformed l.tc.store operands"
                            end
                        end
                    end
                end
            end
        end
    end.

%% Typing of the AIR-L conversion ops l.zext/l.sext/l.trunc and l.bitcast (xa-air-v-check-inst-typing): integer
%% widening and narrowing stays among raw integers (b1 may be zero-extended), and l.bitcast reinterprets only between
%% equal-width i8..i64/f32/f64 types, never a val, ptr, b1 or vector.
% -spec xav_air_conv_typing_err(xai_str_pair_list(), string(), any(), xai_str_str_map()) -> string() | nil.
xav_air_conv_typing_err(Dsts, Op, Args, ValTy) ->
    Mty = xav_air_lead_ty(Args),
    D0 = case (is_list(Dsts) andalso Dsts =/= []) of
        true -> al_cdr(al_car(Dsts));
        false -> nil
    end,
    Sty = xav_air_opnd_ty(xav_air_nth_opnd(xav_air_after_ty(Args), 0), ValTy),
    case (not ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts)))) of
        true -> (Op ++ " requires exactly 1 destination");
        false -> case ((not (Mty =:= nil orelse Mty =:= [])) andalso (not (D0 =:= Mty))) of
            true -> (Op ++ " destination type mismatches (type " ++ Mty ++ ")");
            false -> case (Op =:= "l.bitcast") of
                true -> case ((xav_air_bitcast_bytes(D0) > 0) andalso
                    (xav_air_bitcast_bytes(D0) =:= xav_air_bitcast_bytes(Sty))) of
                    true -> nil;
                    false -> ("Illegal l.bitcast between " ++ xav_air_ty_name(Sty) ++ " and " ++ xav_air_ty_name(D0))
                end;
                false -> case (not al_truthy(xav_air_raw_int_ty_p(D0))) of
                    true -> (Op ++ " must produce exactly 1 raw-int destination");
                    false -> case (al_truthy(xav_air_raw_int_ty_p(Sty)) orelse ((Op =:= "l.zext") andalso (Sty =:= "b1"))) of
                        true -> nil;
                        false -> (Op ++ " invalid source type " ++ xav_air_ty_name(Sty))
                    end
                end
            end
        end
    end.

%% Typing of the AIR-L float, select, pointer and system ops (xa-air-v-check-inst-typing), plus fixed raw
%% destinations for l.cycles and l.cpu.has, which the compiler leaves unchecked.
% -spec xav_air_l_misc_typing_err(xai_str_pair_list(), string(), any(), xai_str_str_map()) -> string() | nil.
xav_air_l_misc_typing_err(Dsts, Op, Args, ValTy) ->
    D0 = case (is_list(Dsts) andalso Dsts =/= []) of
        true -> al_cdr(al_car(Dsts));
        false -> nil
    end,
    A0 = xav_air_nth_opnd(Args, 0),
    A1 = xav_air_nth_opnd(Args, 1),
    A2 = xav_air_nth_opnd(Args, 2),
    case (Op =:= "l.select") of
        true -> case (not ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts)))) of
            true -> "l.select requires exactly 1 destination";
            false -> case (not (xav_air_opnd_ty(A0, ValTy) =:= "b1")) of
                true -> "l.select condition must be b1";
                false -> case ((xav_air_opnd_ty(A1, ValTy) =:= D0) andalso (xav_air_opnd_ty(A2, ValTy) =:= D0)) of
                    true -> nil;
                    false -> "l.select arm types must match its destination type"
                end
            end
        end;
        false -> case (Op =:= "l.fcmp") of
            true -> HasP = xav_air_sym_opnd_p(A0),
            Rem = case al_truthy(HasP) of
                true -> al_cdr(Args);
                false -> Args
            end,
            P0 = case al_truthy(HasP) of
                true -> string:lowercase(al_str(al_nth(1, A0)));
                false -> "eq"
            end,
            Pok = ((P0 =:= "eq") orelse
                (P0 =:= "ne") orelse
                (P0 =:= "lt") orelse
                (P0 =:= "le") orelse
                (P0 =:= "gt") orelse
                (P0 =:= "ge") orelse
                (P0 =:= "oeq") orelse
                (P0 =:= "one") orelse
                (P0 =:= "olt") orelse
                (P0 =:= "ole") orelse
                (P0 =:= "ogt") orelse
                (P0 =:= "oge") orelse
                (P0 =:= "ueq") orelse
                (P0 =:= "une") orelse
                (P0 =:= "ult") orelse
                (P0 =:= "ule") orelse
                (P0 =:= "ugt") orelse
                (P0 =:= "uge") orelse
                (P0 =:= "ord") orelse
                (P0 =:= "uno") orelse
                (P0 =:= "==") orelse
                (P0 =:= "!=") orelse
                (P0 =:= "<") orelse
                (P0 =:= "<=") orelse
                (P0 =:= ">") orelse
                (P0 =:= ">=")),
            T0 = xav_air_opnd_ty(xav_air_nth_opnd(Rem, 0), ValTy),
            T1 = xav_air_opnd_ty(xav_air_nth_opnd(Rem, 1), ValTy),
            case case al_truthy(Pok) of
                true -> nil;
                false -> ("l.fcmp unknown predicate: " ++ P0)
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xav_air_dst1_err(Dsts, "b1", Op) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (al_truthy(xav_air_ty_in_p(T0, "float")) andalso (T0 =:= T1)) of
                                true -> nil;
                                false -> "l.fcmp expects matching float operands"
                            end
                    end
            end;
            false -> case ((Op =:= "l.fadd") orelse
                (Op =:= "l.fsub") orelse
                (Op =:= "l.fmul") orelse
                (Op =:= "l.fdiv") orelse
                (Op =:= "l.fsqrt") orelse
                (Op =:= "l.fma") orelse
                (Op =:= "l.fmsub")) of
                true -> case xav_air_dst1_err(Dsts, "float", Op) of
                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                    _ ->
                        xav_air_opnds_in_err(Args, D0, ValTy, Op, 0)
                end;
                false -> case ((Op =:= "l.fmin") orelse
                    (Op =:= "l.fmax") orelse
                    (Op =:= "l.ffloor") orelse
                    (Op =:= "l.fceil") orelse
                    (Op =:= "l.ftrunc")) of
                    true -> case xav_air_dst1_err(Dsts, "f64", Op) of
                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                        _ ->
                            xav_air_opnds_in_err(Args, "f64", ValTy, Op, 0)
                    end;
                    false -> case (Op =:= "l.cvt.i64.f64") of
                        true -> case xav_air_dst1_err(Dsts, "i64", Op) of
                            AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                            _ ->
                                xav_air_opnds_in_err(Args, "f64", ValTy, Op, 0)
                        end;
                        false -> case (Op =:= "l.cvt.f64.i64") of
                            true -> case xav_air_dst1_err(Dsts, "f64", Op) of
                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                _ ->
                                    xav_air_opnds_in_err(Args, "i64", ValTy, Op, 0)
                            end;
                            false -> case (Op =:= "l.cvt.f32.f64") of
                                true -> case xav_air_dst1_err(Dsts, "f32", Op) of
                                    AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                    _ ->
                                        xav_air_opnds_in_err(Args, "f64", ValTy, Op, 0)
                                end;
                                false -> case (Op =:= "l.cvt.f64.f32") of
                                    true -> case xav_air_dst1_err(Dsts, "f64", Op) of
                                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                        _ ->
                                            xav_air_opnds_in_err(Args, "f32", ValTy, Op, 0)
                                    end;
                                    false -> case (Op =:= "l.val.bits") of
                                        true -> case xav_air_dst1_err(Dsts, "i64", Op) of
                                            AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                            _ ->
                                                xav_air_opnd_in_err(A0, "val", ValTy, "l.val.bits operand")
                                        end;
                                        false -> case (Op =:= "l.fix.word") of
                                            true -> case xav_air_dst1_err(Dsts, "val", Op) of
                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                _ ->
                                                    xav_air_opnd_in_err(A0, "i64", ValTy, "l.fix.word operand")
                                            end;
                                            false -> case (Op =:= "l.addr") of
                                                true -> case xav_air_dst1_err(Dsts, "ptr", Op) of
                                                    AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                    _ ->
                                                        xav_air_opnd_in_err(A0, "val", ValTy, "l.addr operand")
                                                end;
                                                false -> case (Op =:= "l.i64.to.ptr") of
                                                    true -> case xav_air_dst1_err(Dsts, "ptr", Op) of
                                                        AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                        _ ->
                                                            xav_air_opnd_in_err(A0, "i64", ValTy, "l.i64.to.ptr operand")
                                                    end;
                                                    false -> case (Op =:= "l.ptr.to.i64") of
                                                        true -> case xav_air_dst1_err(Dsts, "i64", Op) of
                                                            AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                            _ ->
                                                                xav_air_opnd_in_err(A0, "ptr", ValTy, "l.ptr.to.i64 operand")
                                                        end;
                                                        false -> case (Op =:= "l.ptr.add") of
                                                            true -> case xav_air_dst1_err(Dsts, "ptr", Op) of
                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                _ ->
                                                                    case xav_air_opnd_in_err(A0, "ptr", ValTy, "l.ptr.add base") of
                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                        _ ->
                                                                            xav_air_opnd_in_err(A1, "i64", ValTy, "l.ptr.add offset")
                                                                    end
                                                            end;
                                                            false -> case (Op =:= "l.alloca") of
                                                                true -> case xav_air_dst1_err(Dsts, "ptr", Op) of
                                                                    AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                    _ ->
                                                                        case (al_truthy(xav_air_int_imm_p(A0)) andalso (al_nth(1, A0) >= 1) andalso (al_nth(1, A0) =< 65536)) of
                                                                            true -> nil;
                                                                            false -> "l.alloca size must be (i N) in 1..65536"
                                                                        end
                                                                end;
                                                                false -> case (Op =:= "l.sym.addr") of
                                                                    true -> case xav_air_dst1_err(Dsts, "i64", Op) of
                                                                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                        _ ->
                                                                            case al_truthy(xav_air_sym_opnd_p(A0)) of
                                                                                true -> nil;
                                                                                false -> "l.sym.addr expects a (sym NAME)"
                                                                            end
                                                                    end;
                                                                    false -> case ((Op =:= "l.alloc") orelse (Op =:= "l.alloc.fill")) of
                                                                        true -> case xav_air_dst1_err(Dsts, "ptr", Op) of
                                                                            AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                                                            _ ->
                                                                                case xav_air_opnd_in_err(A0, "i64", ValTy, (Op ++ " size")) of
                                                                                    AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                                                                    _ ->
                                                                                        case xav_air_opnd_in_err(A1, "i64", ValTy, (Op ++ " header")) of
                                                                                            AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                                                                            _ ->
                                                                                                case ((Op =:= "l.alloc.fill") andalso
                                                                                                    (not (al_truthy(xav_air_ty_in_p(xav_air_opnd_ty(A2, ValTy), "scalar")) orelse
                                                                                                        (xav_air_opnd_ty(A2, ValTy) =:= "val") orelse
                                                                                                        (xav_air_opnd_ty(A2, ValTy) =:= "b1")))) of
                                                                                                    true -> "l.alloc.fill fill operand must be a non-ptr scalar or val";
                                                                                                    false -> nil
                                                                                                end
                                                                                        end
                                                                                end
                                                                        end;
                                                                        false -> case (Op =:= "l.tag") of
                                                                            true -> case xav_air_dst1_err(Dsts, "val", Op) of
                                                                                AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                                                                _ ->
                                                                                    case xav_air_opnd_in_err(A0, "ptr", ValTy, "l.tag operand") of
                                                                                        AlOr_22 when AlOr_22 =/= nil, AlOr_22 =/= false -> AlOr_22;
                                                                                        _ ->
                                                                                            case (al_truthy(xav_air_int_imm_p(A1)) andalso (al_nth(1, A1) >= 1) andalso (al_nth(1, A1) =< 6)) of
                                                                                                true -> nil;
                                                                                                false -> "l.tag tag must be an (i N) in 1..6"
                                                                                            end
                                                                                    end
                                                                            end;
                                                                            false -> case (Op =:= "l.clo.self") of
                                                                                true -> xav_air_dst1_err(Dsts, "val", Op);
                                                                                false -> case (Op =:= "l.cycles") of
                                                                                    true -> xav_air_dst1_err(Dsts, "i64", Op);
                                                                                    false -> case (Op =:= "l.cpu.has") of
                                                                                        true -> case xav_air_dst1_err(Dsts, "b1-or-raw-int", Op) of
                                                                                            AlOr_23 when AlOr_23 =/= nil, AlOr_23 =/= false -> AlOr_23;
                                                                                            _ ->
                                                                                                case al_truthy(xav_air_sym_opnd_p(A0)) of
                                                                                                    true -> nil;
                                                                                                    false -> "l.cpu.has expects a (sym FEATURE)"
                                                                                                end
                                                                                        end;
                                                                                        false -> case (Op =:= "l.sys") of
                                                                                            true -> case xav_air_dst1_err(Dsts, "i64", Op) of
                                                                                                AlOr_24 when AlOr_24 =/= nil, AlOr_24 =/= false -> AlOr_24;
                                                                                                _ ->
                                                                                                    case case al_truthy(xav_air_sym_opnd_p(A0)) of
                                                                                                        true -> nil;
                                                                                                        false -> "l.sys operand 0 must be a (sym SYSCALL)"
                                                                                                    end of
                                                                                                        AlOr_25 when AlOr_25 =/= nil, AlOr_25 =/= false -> AlOr_25;
                                                                                                        _ ->
                                                                                                            xav_air_opnds_in_err(al_cdr(Args), "i64-or-ptr", ValTy, Op, 1)
                                                                                                    end
                                                                                            end;
                                                                                            false -> case (Op =:= "l.memcpy") of
                                                                                                true -> case xav_air_no_dst_err(Dsts, Op) of
                                                                                                    AlOr_26 when AlOr_26 =/= nil, AlOr_26 =/= false -> AlOr_26;
                                                                                                    _ ->
                                                                                                        case xav_air_opnd_in_err(A0, "ptr", ValTy, "l.memcpy destination") of
                                                                                                            AlOr_27 when AlOr_27 =/= nil, AlOr_27 =/= false -> AlOr_27;
                                                                                                            _ ->
                                                                                                                case xav_air_opnd_in_err(A1, "ptr", ValTy, "l.memcpy source") of
                                                                                                                    AlOr_28 when AlOr_28 =/= nil, AlOr_28 =/= false -> AlOr_28;
                                                                                                                    _ ->
                                                                                                                        xav_air_opnd_in_err(A2, "i64", ValTy, "l.memcpy size")
                                                                                                                end
                                                                                                        end
                                                                                                end;
                                                                                                false -> case (Op =:= "l.memset") of
                                                                                                    true -> case xav_air_no_dst_err(Dsts, Op) of
                                                                                                        AlOr_29 when AlOr_29 =/= nil, AlOr_29 =/= false -> AlOr_29;
                                                                                                        _ ->
                                                                                                            case xav_air_opnd_in_err(A0, "ptr", ValTy, "l.memset destination") of
                                                                                                                AlOr_30 when AlOr_30 =/= nil, AlOr_30 =/= false -> AlOr_30;
                                                                                                                _ ->
                                                                                                                    case xav_air_opnd_in_err(A1, "i64-or-i8", ValTy, "l.memset byte") of
                                                                                                                        AlOr_31 when AlOr_31 =/= nil, AlOr_31 =/= false -> AlOr_31;
                                                                                                                        _ ->
                                                                                                                            xav_air_opnd_in_err(A2, "i64", ValTy, "l.memset size")
                                                                                                                    end
                                                                                                            end
                                                                                                    end;
                                                                                                    false -> case ((Op =:= "l.fence") orelse (Op =:= "l.spin-hint")) of
                                                                                                        true -> xav_air_no_dst_err(Dsts, Op);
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
    end.

%% Typing of the AIR-L integer ops (xa-air-v-check-inst-typing): raw-integer ALU ops, (i64 b1) overflow and carry ops
%% on i64 operands, and b1 integer/pointer comparisons; the remaining AIR-L ops dispatch to the conversion and misc
%% rules.
% -spec xav_air_l_typing_err(xai_str_pair_list(), string(), any(), xai_str_str_map()) -> string() | nil.
xav_air_l_typing_err(Dsts, Op, Args, ValTy) ->
    case al_truthy(xav_air_raw_int_op_p(Op)) of
        true -> case xav_air_dst1_err(Dsts, "raw-int", Op) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                xav_air_opnds_in_err(Args, "raw-int", ValTy, Op, 0)
        end;
        false -> case al_truthy(xav_air_ovf_op_p(Op)) of
            true -> case ((is_list(Dsts) andalso Dsts =/= []) andalso
                al_pairp(al_cdr(Dsts)) andalso
                al_null(al_cdr(al_cdr(Dsts))) andalso
                (al_cdr(al_car(Dsts)) =:= "i64") andalso
                (al_cdr(al_nth(1, Dsts)) =:= "b1")) of
                true -> xav_air_opnds_in_err(Args, "i64", ValTy, Op, 0);
                false -> (Op ++ " must have destinations (i64 b1)")
            end;
            false -> case al_truthy(xav_air_int_cmp_op_p(Op)) of
                true -> case xav_air_dst1_err(Dsts, "b1", Op) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        xav_air_opnds_in_err(Args, "int-or-ptr", ValTy, Op, 0)
                end;
                false -> case ((Op =:= "l.zext") orelse
                    (Op =:= "l.sext") orelse
                    (Op =:= "l.trunc") orelse
                    (Op =:= "l.bitcast")) of
                    true -> xav_air_conv_typing_err(Dsts, Op, Args, ValTy);
                    false -> xav_air_l_misc_typing_err(Dsts, Op, Args, ValTy)
                end
            end
        end
    end.

%% Typing of AIR-H ops (xa-air-v-check-inst-typing): val operands and destinations for the generic value ops, b1 for
%% predicates, the f64 box/unbox pair, refine preserving its input type, val/i64 indices, arena exits passing vals
%% through both operands and destinations, typed struct construction/field access, val h.case dispatch, a (blk HANDLER)
%% catch entry, a val result for h.clo.new, and no result for the void catch, arena-entry and fuel ops.
% -spec xav_air_h_typing_err(xai_str_pair_list(), string(), any(), xai_str_str_map()) -> string() | nil.
xav_air_h_typing_err(Dsts, Op, Args, ValTy) ->
    D0 = case (is_list(Dsts) andalso Dsts =/= []) of
        true -> al_cdr(al_car(Dsts));
        false -> nil
    end,
    case (Op =:= "h.refine") of
        true -> case ((is_list(Dsts) andalso Dsts =/= []) andalso
            al_null(al_cdr(Dsts)) andalso
            is_list(D0) andalso
            (D0 =:= xav_air_opnd_ty(xav_air_nth_opnd(Args, 0), ValTy))) of
            true -> nil;
            false -> "h.refine destination type must match its input type"
        end;
        false -> case (Op =:= "h.f64.unbox") of
            true -> case xav_air_dst1_err(Dsts, "f64", Op) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xav_air_opnds_in_err(Args, "val", ValTy, Op, 0)
            end;
            false -> case (Op =:= "h.f64.box") of
                true -> case xav_air_dst1_err(Dsts, "val", Op) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        xav_air_opnds_in_err(Args, "f64", ValTy, Op, 0)
                end;
                false -> case al_truthy(xav_air_h_pred_op_p(Op)) of
                    true -> case xav_air_dst1_err(Dsts, "b1", Op) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xav_air_opnds_in_err(
                                case ((Op =:= "h.is") andalso al_truthy(xav_air_kind_opnd_p(al_car(Args)))) of
                                    true -> al_cdr(Args);
                                    false -> Args
                                end,
                                "val",
                                ValTy,
                                Op,
                                0
                            )
                    end;
                    false -> case (Op =:= "h.const") of
                        true -> xav_air_dst1_err(Dsts, "val", Op);
                        false -> case al_truthy(xav_air_h_val_op_p(Op)) of
                            true -> case xav_air_dst1_err(Dsts, "val", Op) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xav_air_opnds_in_err(
                                        case ((Op =:= "h.check") andalso al_truthy(xav_air_kind_opnd_p(al_car(Args)))) of
                                            true -> al_cdr(Args);
                                            false -> Args
                                        end,
                                        "val",
                                        ValTy,
                                        Op,
                                        0
                                    )
                            end;
                            false -> case ((Op =:= "h.vec.ref") orelse
                                (Op =:= "h.vec.set") orelse
                                (Op =:= "h.vec.set.reuse") orelse
                                (Op =:= "h.str.byte")) of
                                true -> case xav_air_dst1_err(Dsts, "val", Op) of
                                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                    _ ->
                                        case xav_air_opnd_in_err(xav_air_nth_opnd(Args, 0), "val", ValTy, (Op ++ " operand 0")) of
                                            AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                            _ ->
                                                case xav_air_opnd_in_err(xav_air_nth_opnd(Args, 1), "val-or-i64", ValTy, (Op ++ " index")) of
                                                    AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                    _ ->
                                                        case ((Op =:= "h.vec.set") orelse (Op =:= "h.vec.set.reuse")) of
                                                            true -> xav_air_opnd_in_err(xav_air_nth_opnd(Args, 2), "val", ValTy, (Op ++ " element"));
                                                            false -> nil
                                                        end
                                                end
                                        end
                                end;
                                false -> case (Op =:= "h.arena.exit") of
                                    true -> case (xav_list_len(Dsts) =:= xav_list_len(Args)) of
                                        true ->
                                            case xav_air_dsts_in_err(Dsts, "val", Op) of
                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                _ ->
                                                    xav_air_opnds_in_err(Args, "val", ValTy, Op, 0)
                                            end;
                                        false -> "h.arena.exit destination count must equal its operand count"
                                    end;
                                    false -> case (Op =:= "h.clo.new") of
                                        true -> xav_air_dst1_err(Dsts, "val", Op);
                                        false -> case (Op =:= "h.struct.new") of
                                            true -> K = case (is_list(Args) andalso Args =/= []) of
                                                true -> xav_air_struct_kind(al_car(Args), ValTy);
                                                false -> nil
                                            end,
                                            Rem = case (K =:= nil orelse K =:= []) of
                                                true -> Args;
                                                false -> al_cdr(Args)
                                            end,
                                            Fcls = case (K =:= "raw-i64-struct") of
                                                true -> "i64";
                                                false -> case (K =:= "raw-f64-struct") of
                                                    true -> "f64";
                                                    false -> "val"
                                                end
                                            end,
                                            case xav_air_dst1_err(Dsts, "val", Op) of
                                                AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                _ ->
                                                    xav_air_opnds_in_err(
                                                        Rem,
                                                        Fcls,
                                                        ValTy,
                                                        Op,
                                                        case (K =:= nil orelse K =:= []) of
                                                            true -> 0;
                                                            false -> 1
                                                        end
                                                    )
                                            end;
                                            false -> case (Op =:= "h.struct.get") of
                                                true -> Nargs = xav_list_len(Args),
                                                K_1 = case (Nargs =:= 3) of
                                                    true -> xav_air_struct_kind(al_car(Args), ValTy);
                                                    false -> nil
                                                end,
                                                Rem_1 = case (Nargs =:= 3) of
                                                    true -> al_cdr(Args);
                                                    false -> Args
                                                end,
                                                Dcls = case (K_1 =:= "raw-i64-struct") of
                                                    true -> "i64";
                                                    false -> case (K_1 =:= "raw-f64-struct") of
                                                        true -> "f64";
                                                        false -> "val"
                                                    end
                                                end,
                                                case ((Nargs =:= 3) andalso (K_1 =:= nil orelse K_1 =:= [])) of
                                                    true -> "h.struct.get 3-operand form requires a valid struct kind";
                                                    false ->
                                                        case xav_air_dst1_err(Dsts, Dcls, Op) of
                                                            AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                            _ ->
                                                                case xav_air_opnd_in_err(xav_air_nth_opnd(Rem_1, 0), "val", ValTy, "h.struct.get struct") of
                                                                    AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                    _ ->
                                                                        xav_air_opnd_in_err(xav_air_nth_opnd(Rem_1, 1), "val-or-i64", ValTy, "h.struct.get index")
                                                                end
                                                        end
                                                end;
                                                false -> case (Op =:= "h.case") of
                                                    true -> case xav_air_dsts_in_err(Dsts, "val", Op) of
                                                        AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                        _ ->
                                                            xav_air_opnd_in_err(xav_air_nth_opnd(Args, 0), "val", ValTy, "h.case scrutinee")
                                                    end;
                                                    false -> case (Op =:= "h.catch.enter") of
                                                        true -> case xav_air_no_dst_err(Dsts, Op) of
                                                            AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                            _ ->
                                                                case ((is_list(Args) andalso Args =/= []) andalso
                                                                    al_null(al_cdr(Args)) andalso
                                                                    al_pairp(al_car(Args)) andalso
                                                                    (xav_air_id(al_car(al_car(Args))) =:= "blk")) of
                                                                    true -> nil;
                                                                    false -> "h.catch.enter requires exactly 1 (blk HANDLER) argument"
                                                                end
                                                        end;
                                                        false -> case ((Op =:= "h.catch.exit") orelse (Op =:= "h.arena.enter") orelse (Op =:= "h.fuel")) of
                                                            true -> xav_air_no_dst_err(Dsts, Op);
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
    end.

%% Check the mixed-shape signed dot and binary16 forms without relying on a compiler-side type check.
% local
% -spec xav_air_fpx_typing_err(xai_str_pair_list(), string(), any(), xai_str_str_map()) -> string() | nil.
xav_air_fpx_typing_err(Dsts, Op, Args, ValTy) ->
    A = xav_air_nth_opnd(Args, 0),
    B = xav_air_nth_opnd(Args, 1),
    Ty = xav_air_opnd_ty(B, ValTy),
    case (Op =:= "l.f16.widen") of
        true -> case xav_air_dst1_err(Dsts, "f32", Op) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                xav_air_opnd_in_err(A, "i64", ValTy, Op)
        end;
        false -> case (Op =:= "l.f16.narrow") of
            true -> case xav_air_dst1_err(Dsts, "i64", Op) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xav_air_opnd_in_err(A, "f32", ValTy, Op)
            end;
            false -> case (Op =:= "v.f16.widen") of
                true -> case xav_air_dst1_err(Dsts, "vec:f32:4", Op) of
                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                    _ ->
                        case xav_air_opnd_in_err(A, "vec:i16:8", ValTy, Op) of
                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                            _ ->
                                case (al_truthy(xav_air_int_imm_p(B)) andalso
                                    (xav_list_len(B) =:= 2) andalso
                                    ((al_nth(1, B) =:= 0) orelse (al_nth(1, B) =:= 1))) of
                                    true -> nil;
                                    false -> "v.f16.widen requires an (i 0) or (i 1) half selector"
                                end
                        end
                end;
                false -> case (Op =:= "v.f16.narrow") of
                    true -> case xav_air_dst1_err(Dsts, "vec:i16:8", Op) of
                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                        _ ->
                            xav_air_opnds_in_err(Args, "vec:f32:4", ValTy, Op, 0)
                    end;
                    false -> case xav_air_dst1_err(Dsts, "vec:i32:4", Op) of
                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                        _ ->
                            case xav_air_opnd_in_err(A, "vec:i32:4", ValTy, Op) of
                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                _ ->
                                    case (((Ty =:= "vec:i16:8") orelse (Ty =:= "vec:i8:16")) andalso
                                        (Ty =:= xav_air_opnd_ty(xav_air_nth_opnd(Args, 2), ValTy))) of
                                        true -> nil;
                                        false -> "v.sdot requires matching i8x16 or i16x8 operands"
                                    end
                            end
                    end
                end
            end
        end
    end.

%% Typing of the SIMD ops: vector operands and destinations, scalar lanes in and out, and an i64 movemask.
% -spec xav_air_v_typing_err(xai_str_pair_list(), string(), any(), xai_str_str_map()) -> string() | nil.
xav_air_v_typing_err(Dsts, Op, Args, ValTy) ->
    Mty = xav_air_lead_ty(Args),
    Rem = xav_air_after_ty(Args),
    D0 = case (is_list(Dsts) andalso Dsts =/= []) of
        true -> al_cdr(al_car(Dsts));
        false -> nil
    end,
    case ((Op =:= "v.add") orelse
        (Op =:= "v.sub") orelse
        (Op =:= "v.mul") orelse
        (Op =:= "v.min") orelse
        (Op =:= "v.max") orelse
        (Op =:= "v.fma") orelse
        (Op =:= "v.cmpeq") orelse
        (Op =:= "v.cmpgt") orelse
        (Op =:= "v.or") orelse
        (Op =:= "v.and") orelse
        (Op =:= "v.xor") orelse
        (Op =:= "v.div") orelse
        (Op =:= "v.sqrt")) of
        true -> case xav_air_dst1_err(Dsts, "vec", Op) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                xav_air_opnds_in_err(Args, "vec", ValTy, Op, 0)
        end;
        false -> case (Op =:= "v.broadcast") of
            true -> case xav_air_dst1_err(Dsts, "vec", Op) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xav_air_opnd_in_err(xav_air_nth_opnd(Rem, 0), "scalar", ValTy, "v.broadcast lane")
            end;
            false -> case ((Op =:= "v.pack") orelse (Op =:= "v.packh")) of
                true -> T0 = xav_air_opnd_ty(xav_air_nth_opnd(Rem, 0), ValTy),
                T1 = xav_air_opnd_ty(xav_air_nth_opnd(Rem, 1), ValTy),
                case (not (is_list(Mty) andalso
                    ((Mty =:= "vec:f64:2") orelse ((Op =:= "v.pack") andalso (Mty =:= "vec:f64:4"))))) of
                    true -> (Op ++ " needs a leading (type (vec f64 2|4))");
                    false -> case (not ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts)) andalso (D0 =:= Mty))) of
                        true -> (Op ++ " needs one destination matching its (type T)");
                        false -> case ((Op =:= "v.packh") orelse (Mty =:= "vec:f64:4")) of
                            true -> case ((T0 =:= "vec:f64:2") andalso (T1 =:= "vec:f64:2")) of
                                true -> nil;
                                false -> (Op ++ " requires two (vec f64 2) operands")
                            end;
                            false -> case (((T0 =:= "f64") andalso (T1 =:= "f64")) orelse
                                ((T0 =:= "vec:f64:2") andalso (T1 =:= "vec:f64:2"))) of
                                true -> nil;
                                false -> "v.pack (vec f64 2) requires two f64 or two (vec f64 2) operands"
                            end
                        end
                    end
                end;
                false -> case (Op =:= "v.widen") of
                    true -> case xav_air_dst1_err(Dsts, "vec", Op) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xav_air_opnd_in_err(xav_air_nth_opnd(Rem, 0), "vec", ValTy, "v.widen operand")
                    end;
                    false -> case (Op =:= "v.movemask") of
                        true -> case xav_air_dst1_err(Dsts, "i64", Op) of
                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                            _ ->
                                xav_air_opnd_in_err(xav_air_nth_opnd(Rem, 0), "vec", ValTy, "v.movemask operand")
                        end;
                        false -> case (Op =:= "v.extract") of
                            true -> case (not (is_list(Mty) andalso
                                (al_truthy(xav_air_vec_ty_p(Mty)) orelse al_truthy(xav_air_ty_in_p(Mty, "scalar"))))) of
                                true -> "v.extract needs a leading lane or vector (type T)";
                                false -> case (not ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts)) andalso (D0 =:= Mty))) of
                                    true -> "v.extract needs one destination of its (type T)";
                                    false -> case (not (al_truthy(xav_air_int_imm_p(xav_air_nth_opnd(Rem, 1))) andalso
                                        (al_nth(1, xav_air_nth_opnd(Rem, 1)) >= 0))) of
                                        true -> "v.extract expects a vector and an immediate index";
                                        false -> xav_air_opnd_in_err(xav_air_nth_opnd(Rem, 0), "vec", ValTy, "v.extract operand")
                                    end
                                end
                            end;
                            false -> case (Op =:= "v.reduce") of
                                true -> R1 = case al_truthy(xav_air_sym_opnd_p(al_car(Args))) of
                                    true -> al_cdr(Args);
                                    false -> Args
                                end,
                                R2 = xav_air_after_ty(R1),
                                case xav_air_dst1_err(Dsts, "scalar", Op) of
                                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                    _ ->
                                        xav_air_opnd_in_err(xav_air_nth_opnd(R2, 0), "vec", ValTy, "v.reduce operand")
                                end;
                                false -> case (Op =:= "v.zeroupper") of
                                    true -> case ((Dsts =:= nil orelse Dsts =:= []) andalso (Args =:= nil orelse Args =:= [])) of
                                        true -> nil;
                                        false -> "v.zeroupper takes no operands and no destinations"
                                    end;
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Check a list of operands against expected types for a call, edge or return, also requiring equal counts (a
%% `var-results` return may stop early, as in xa-air-v-check-ret-types).
% -spec xav_air_opnds_match_err(any(), xai_str_list(), xai_str_str_map(), string(), integer(), boolean()) -> string() | nil.
xav_air_opnds_match_err(Xs, Tys, ValTy, What, I, ShortOk) ->
    case ((Xs =:= nil orelse Xs =:= []) andalso
        (al_truthy(ShortOk) orelse (Tys =:= nil orelse Tys =:= []))) of
        true -> nil;
        false -> case ((Xs =:= nil orelse Xs =:= []) orelse (Tys =:= nil orelse Tys =:= [])) of
            true -> (What ++ " operand count mismatch");
            false -> case xav_air_opnd_in_err(al_car(Xs), al_car(Tys), ValTy, (What ++ " operand " ++ al_str(I))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xav_air_opnds_match_err(al_cdr(Xs), al_cdr(Tys), ValTy, What, al_wrap((I + 1)), ShortOk)
            end
        end
    end.

%% Check call destinations against a callee's declared result types (count and order).
% -spec xav_air_dsts_match_err(xai_str_pair_list(), xai_str_list(), string()) -> string() | nil.
xav_air_dsts_match_err(Dsts, Tys, What) ->
    case ((Dsts =:= nil orelse Dsts =:= []) andalso (Tys =:= nil orelse Tys =:= [])) of
        true -> nil;
        false -> case ((Dsts =:= nil orelse Dsts =:= []) orelse (Tys =:= nil orelse Tys =:= [])) of
            true -> (What ++ " result count mismatch");
            false -> case (not (al_cdr(al_car(Dsts)) =:= al_car(Tys))) of
                true -> (What ++ " result '" ++ al_car(al_car(Dsts)) ++ "' must have type " ++ al_car(Tys) ++ " (got " ++ al_cdr(al_car(Dsts)) ++ ")");
                false -> xav_air_dsts_match_err(al_cdr(Dsts), al_cdr(Tys), What)
            end
        end
    end.

%% The callee name of a call or tail call whose first operand is (sym F) or a string, or nil.
% -spec xav_air_callee_name(any()) -> string() | nil.
xav_air_callee_name(Args) ->
    C0 = xav_air_nth_opnd(Args, 0),
    case is_list(C0) of
        true -> C0;
        false -> case al_truthy(xav_air_sym_opnd_p(C0)) of
            true -> xav_air_id(al_nth(1, C0));
            false -> nil
        end
    end.

%% Resolve the module signature `(param-types . result-types)` of a direct call or tail call callee, or nil.
% -spec xav_air_direct_sig(any(), any(), #{string() => any()}) -> any().
xav_air_direct_sig(Op, Args, Sigm) ->
    case ((Op =:= "call") orelse
        (Op =:= "call.u") orelse
        (Op =:= "tailcall") orelse
        (Op =:= "tailcall.u")) of
        true ->
            Cn = xav_air_callee_name(Args),
            case (Cn =:= nil orelse Cn =:= []) of
                true -> nil;
                false -> al_map_get_or(Sigm, Cn, nil)
            end;
        false -> nil
    end.

%% Tests whether every type of a type list is val.
% -spec xav_air_all_val_tys_p(xai_str_list()) -> boolean().
xav_air_all_val_tys_p(Tys) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> true;
        false -> case (al_car(Tys) =:= "val") of
            true -> xav_air_all_val_tys_p(al_cdr(Tys));
            false -> nil
        end
    end.

%% Check call.ext C arguments from index `i`: raw i64, ptr, f64 or f32 only (never a val), and no f32 at or past
%% `nfixed` when `nfixed` > 0 (variadic arguments are promoted), as xa-air-v-check-ext-args.
% -spec xav_air_ext_args_err(any(), integer(), integer(), string(), xai_str_str_map()) -> string() | nil.
xav_air_ext_args_err(Xs, I, Nfixed, Op, ValTy) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false ->
            Ty = xav_air_opnd_ty(al_car(Xs), ValTy),
            case (not ((Ty =:= "i64") orelse (Ty =:= "ptr") orelse (Ty =:= "f64") orelse (Ty =:= "f32"))) of
                true -> (Op ++ " C argument " ++ al_str(I) ++ " must be raw i64/ptr/f64/f32 (got " ++ xav_air_ty_name(Ty) ++ ")");
                false -> case ((Nfixed > 0) andalso (I >= Nfixed) andalso (Ty =:= "f32")) of
                    true -> (Op ++ " variadic C argument " ++ al_str(I) ++ " must be promoted to i64/ptr/f64 (got f32)");
                    false -> xav_air_ext_args_err(al_cdr(Xs), al_wrap((I + 1)), Nfixed, Op, ValTy)
                end
            end
    end.

%% Typing of call.ext / call.ext.raw after the `(sym C_NAME) (i nfixed)` metadata the parser checks
%% (xa-air-v-check-ext-call): raw C arguments and at most one raw i64, f64 or f32 result. Unlike the compiler, no ptr
%% result: a C return value is unchecked, so a ptr (and through l.tag a val) minted from it would forge provenance.
% -spec xav_air_ext_call_typing_err(xai_str_pair_list(), string(), any(), xai_str_str_map()) -> string() | nil.
xav_air_ext_call_typing_err(Dsts, Op, Args, ValTy) ->
    Nf = xav_air_nth_opnd(Args, 1),
    Nfixed = case al_truthy(xav_air_int_imm_p(Nf)) of
        true -> al_nth(1, Nf);
        false -> 0
    end,
    D0 = case (is_list(Dsts) andalso Dsts =/= []) of
        true -> al_cdr(al_car(Dsts));
        false -> nil
    end,
    case ((is_list(Dsts) andalso Dsts =/= []) andalso al_pairp(al_cdr(Dsts))) of
        true -> (Op ++ " supports at most 1 return value");
        false -> case (D0 =:= "ptr") of
            true -> (Op ++ " cannot define a ptr destination (a C result is unchecked)");
            false -> case ((is_list(Dsts) andalso Dsts =/= []) andalso
                (not ((D0 =:= "i64") orelse (D0 =:= "f64") orelse (D0 =:= "f32")))) of
                true -> (Op ++ " return must be raw i64/f64/f32 (got " ++ xav_air_ty_name(D0) ++ ")");
                false -> xav_air_ext_args_err(
                    case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                        true -> al_cdr(al_cdr(Args));
                        false -> nil
                    end,
                    0,
                    Nfixed,
                    Op,
                    ValTy
                )
            end
        end
    end.

%% Typing of calls: a direct call must name a module function and match its signature (xa-air-v-check-call-sig-*),
%% closure calls (call.clo and h.mv.call) take val callee/arguments and define only val destinations, C calls follow
%% xav-air-ext-call-typing-err, and no call.rt whose result types are unchecked may define a raw ptr.
% -spec xav_air_call_typing_err(xai_str_pair_list(), string(), any(), xai_str_str_map(), #{string() => any()}) -> string() | nil.
xav_air_call_typing_err(Dsts, Op, Args, ValTy, Sigm) ->
    case ((Op =:= "call.ext") orelse (Op =:= "call.ext.raw")) of
        true -> xav_air_ext_call_typing_err(Dsts, Op, Args, ValTy);
        false -> case ((Op =:= "call") orelse (Op =:= "call.u")) of
            true -> Sig = xav_air_direct_sig(Op, Args, Sigm),
            case (Sig =:= nil orelse Sig =:= []) of
                true -> (Op ++ " target must be a function of this module (got " ++ xav_air_ty_name(xav_air_callee_name(Args)) ++ ")");
                false ->
                    case xav_air_opnds_match_err(al_cdr(Args), al_car(Sig), ValTy, (Op ++ " argument"), 0, nil) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xav_air_dsts_match_err(Dsts, al_cdr(Sig), Op)
                    end
            end;
            false -> case ((Op =:= "call.clo") orelse (Op =:= "h.mv.call")) of
                true -> case xav_air_dsts_in_err(Dsts, "val", Op) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        xav_air_opnds_in_err(Args, "val", ValTy, Op, 0)
                end;
                false -> case al_truthy(xav_air_has_ptr_dst_p(Dsts)) of
                    true -> (Op ++ " cannot define a ptr destination (its result types are unchecked)");
                    false -> nil
                end
            end
        end
    end.

%% The ptr provenance and closure rules for h.clo.new: the target must be a module function whose parameters and
%% results are all val or (with zero captures) a known static builtin closure (matching xa-be-x64-clo-lbl), and
%% every captured env operand must be a val so no raw word or ptr enters the GC-scanned closure env.
% -spec xav_air_clo_new_err(any(), xai_str_str_map(), #{string() => any()}, xai_str_set()) -> string() | nil.
xav_air_clo_new_err(Args, ValTy, Sigm, Bclos) ->
    Cn = xav_air_callee_name(Args),
    Caps = case (is_list(Args) andalso Args =/= []) of
        true -> al_cdr(Args);
        false -> nil
    end,
    Sig = case (Cn =:= nil orelse Cn =:= []) of
        true -> nil;
        false -> al_map_get_or(Sigm, Cn, nil)
    end,
    case (Cn =:= nil orelse Cn =:= []) of
        true -> "h.clo.new target must be a (sym FN)";
        false -> case al_truthy(xav_air_bi_alias_p(Cn)) of
            true -> case ((Caps =:= nil orelse Caps =:= []) andalso maps:is_key(al_sub(Cn, 7, al_len(Cn)), Bclos)) of
                true -> nil;
                false -> ("h.clo.new target must be a module function or 0-capture builtin closure (got " ++ Cn ++ ")")
            end;
            false -> case (not (Sig =:= nil orelse Sig =:= [])) of
                true -> case (al_truthy(xav_air_all_val_tys_p(al_car(Sig))) andalso
                    al_truthy(xav_air_all_val_tys_p(al_cdr(Sig)))) of
                    true -> xav_air_opnds_in_err(Caps, "val", ValTy, "h.clo.new", 1);
                    false -> ("h.clo.new target " ++ Cn ++ " must have an all-val signature (closure calls are untyped)")
                end;
                false -> case ((Caps =:= nil orelse Caps =:= []) andalso maps:is_key(Cn, Bclos)) of
                    true -> nil;
                    false -> ("h.clo.new target must be a module function or 0-capture builtin closure (got " ++ Cn ++ ")")
                end
            end
        end
    end.

%% Per-op typing dispatch (memory/atomic, TC, call, SIMD, AIR-H, AIR-L), or nil for ops with no typing rule.
% -spec xav_air_op_typing_err(xai_str_pair_list(), string(), any(), xai_str_str_map(), #{string() => any()}, xai_str_set()) -> string() | nil.
xav_air_op_typing_err(Dsts, Op, Args, ValTy, Sigm, Bclos) ->
    case al_truthy(xav_air_mem_base_op_p(Op)) of
        true -> xav_air_mem_typing_err(Dsts, Op, Args, ValTy);
        false -> case ((Op =:= "l.tc.load") orelse (Op =:= "l.tc.store")) of
            true -> xav_air_tc_typing_err(Dsts, Op, Args, ValTy);
            false -> case al_truthy(xav_air_is_any_call_p(Op)) of
                true -> xav_air_call_typing_err(Dsts, Op, Args, ValTy, Sigm);
                false -> case (Op =:= "h.clo.new") of
                    true -> case xav_air_h_typing_err(Dsts, Op, Args, ValTy) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xav_air_clo_new_err(Args, ValTy, Sigm, Bclos)
                    end;
                    false -> case ((Op =:= "v.sdot") orelse
                        (Op =:= "v.f16.widen") orelse
                        (Op =:= "v.f16.narrow") orelse
                        (Op =:= "l.f16.widen") orelse
                        (Op =:= "l.f16.narrow")) of
                        true -> xav_air_fpx_typing_err(Dsts, Op, Args, ValTy);
                        false -> case al_truthy(xav_air_op_family_p(Op, "v.")) of
                            true -> xav_air_v_typing_err(Dsts, Op, Args, ValTy);
                            false -> case al_truthy(xav_air_op_family_p(Op, "h.")) of
                                true -> xav_air_h_typing_err(Dsts, Op, Args, ValTy);
                                false -> xav_air_l_typing_err(Dsts, Op, Args, ValTy)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Whether operand position `i` of `op` may hold a raw ptr: a memory base, the l.tag, l.memcpy and l.memset pointer
%% operands, a comparison, a select arm, refine, an l.sys argument, or a call argument (typed by the callee signature,
%% or refused at the call's safepoint by Rule P1).
% -spec xav_air_ptr_opnd_pos_ok_p(string(), any(), integer()) -> boolean().
xav_air_ptr_opnd_pos_ok_p(Op, Args, I) ->
    case al_truthy(xav_air_mem_base_op_p(Op)) of
        true -> (I =:= case al_null(xav_air_lead_ty(Args)) of
    true -> 0;
    false -> 1
end);
        false -> case ((Op =:= "l.tag") orelse
            (Op =:= "l.memset") orelse
            (Op =:= "h.refine") orelse
            (Op =:= "l.ptr.to.i64") orelse
            (Op =:= "l.ptr.add")) of
            true -> (I =:= 0);
            false -> case (Op =:= "l.memcpy") of
                true -> (I < 2);
                false -> case al_truthy(xav_air_int_cmp_op_p(Op)) of
                    true -> true;
                    false -> case (Op =:= "l.select") of
                        true -> (I > 0);
                        false -> case ((Op =:= "l.sys") orelse al_truthy(xav_air_is_any_call_p(Op))) of
                            true -> (I > 0);
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Error for the first ptr-typed SSA operand of `xs` (numbered from `i`) at a position that cannot hold a raw ptr.
% -spec xav_air_ptr_opnds_err(string(), any(), any(), xai_str_str_map(), integer()) -> string() | nil.
xav_air_ptr_opnds_err(Op, Args, Xs, ValTy, I) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (al_truthy(xav_air_var_opnd_p(al_car(Xs))) andalso
            (al_map_get_or(ValTy, al_str(al_car(Xs)), nil) =:= "ptr") andalso
            (not al_truthy(xav_air_ptr_opnd_pos_ok_p(Op, Args, I)))) of
            true -> (Op ++ " operand " ++ al_str(I) ++ " cannot be a raw ptr ('" ++ al_str(al_car(Xs)) ++ "' would escape Rule P1 tracking)");
            false -> xav_air_ptr_opnds_err(Op, Args, al_cdr(Xs), ValTy, al_wrap((I + 1)))
        end
    end.

%% Ops that may define a raw ptr destination: l.addr, l.alloc and l.alloc.fill (the privileged producers never
%% verify) and a select or refine of ptrs (each typed above). No call may: xav-air-fn-sig-err bars ptr results.
% -spec xav_air_ptr_dst_ok_p(string(), boolean(), boolean()) -> boolean().
xav_air_ptr_dst_ok_p(Op, FfiI2pP, PrivP) ->
    case (Op =:= "l.addr") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Op =:= "l.alloc") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Op =:= "l.alloc.fill") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Op =:= "l.select") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Op =:= "h.refine") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case FfiI2pP of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case al_truthy(PrivP) of
                                                        true ->
                                                            ((Op =:= "l.alloca") orelse (Op =:= "l.i64.to.ptr") orelse (Op =:= "l.ptr.add"));
                                                        false -> nil
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% True when clause list carries `(cap ffi)` / `(cap "ffi")` / `(attr cap "ffi")` (inline FFI ptr cast).
% -spec xav_air_clauses_ffi_cap_p(any()) -> boolean().
xav_air_clauses_ffi_cap_p(Cls) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> nil;
        false ->
            C = al_car(Cls),
            H = case (is_list(C) andalso C =/= []) of
                true -> xav_air_id(al_car(C));
                false -> nil
            end,
            case ((H =:= "cap") andalso al_pairp(al_cdr(C)) andalso (xav_air_id(al_nth(1, C)) =:= "ffi")) of
                true -> true;
                false -> case ((H =:= "attr") andalso
                    al_pairp(al_cdr(C)) andalso
                    al_pairp(al_cdr(al_cdr(C))) andalso
                    (xav_air_id(al_nth(1, C)) =:= "cap") andalso
                    (xav_air_id(al_nth(2, C)) =:= "ffi")) of
                    true -> true;
                    false -> case ((H =:= "attrs") andalso
                        al_pairp(al_cdr(C)) andalso
                        al_truthy(xav_air_clauses_ffi_cap_p(al_cdr(C)))) of
                        true -> true;
                        false -> xav_air_clauses_ffi_cap_p(al_cdr(Cls))
                    end
                end
            end
    end.

%% True when function attrs carry `(caps ... ffi ...)` allowing inline `(cap ffi)` `l.i64.to.ptr`.
% -spec xav_air_fn_has_ffi_cap_p(any()) -> boolean().
xav_air_fn_has_ffi_cap_p(Attrs) ->
    case (not (is_list(Attrs) andalso Attrs =/= [])) of
        true -> nil;
        false ->
            A = al_car(Attrs),
            H = case (is_list(A) andalso A =/= []) of
                true -> xav_air_id(al_car(A));
                false -> nil
            end,
            case ((H =:= "caps") andalso al_truthy(xav_air_list_has_id_p(al_cdr(A), "ffi"))) of
                true -> true;
                false -> xav_air_fn_has_ffi_cap_p(al_cdr(Attrs))
            end
    end.

%% Check one non-terminator instruction: a known non-terminator op of the right arity needing no privilege
%% (except `(cap ffi)` `l.i64.to.ptr` inside an `ffi`-capable fn, mirroring `src/xa_air_verify.aln`), no
%% (type ptr) operand, valid destination types, its per-op typing, and the raw ptr operand and destination rules;
%% `env` is (vec op-map sig-map val-ty block-param-types fn-results var-results-p builtin-clo-set fn-ffi-p).
% -spec xav_air_check_inst_types(any(), list(), string()) -> string() | nil.
xav_air_check_inst_types(Ins, Env, Pfx) ->
    Dsts = al_nth(0, Ins),
    Op = al_nth(1, Ins),
    Args = al_nth(2, Ins),
    Cls = al_nth(3, Ins),
    ValTy = al_at(Env, 2),
    Info = al_map_get_or(al_at(Env, 0), Op, nil),
    Nargs = xav_list_len(Args),
    PrivP = case (al_len(Env) > 8) of true -> al_at(Env, 8); false -> nil end,
    FfiI2pP = case (Op =:= "l.i64.to.ptr") of
        true ->
            case al_truthy(al_at(Env, 7)) of true -> xav_air_clauses_ffi_cap_p(Cls); false -> nil end;
        false -> nil
    end,
    E = case (Info =:= nil orelse Info =:= []) of
        true -> ("unknown AIR op '" ++ Op ++ "'");
        false -> case al_truthy(xav_air_term_op_p(Op)) of
            true -> ("terminator '" ++ Op ++ "' used as an instruction");
            false -> case ((Nargs < al_at(Info, 0)) orelse ((al_at(Info, 1) >= 0) andalso (Nargs > al_at(Info, 1)))) of
                true -> ("AIR op '" ++ Op ++ "' arity mismatch (got " ++ al_str(Nargs) ++ " operands)");
                false -> case (al_truthy(al_at(Info, 2)) andalso (not al_truthy(FfiI2pP)) andalso (not al_truthy(PrivP))) of
                    true -> ("privileged AIR op '" ++ Op ++ "' requires a privileged module");
                    false -> case al_truthy(xav_air_has_ptr_type_arg_p(Args)) of
                        true -> (Op ++ " moves a raw ptr through memory or the TC block, which Rule P1 cannot track");
                        false -> case xav_air_dsts_valid_err(Dsts, Op) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case case ((is_list(Cls) andalso Cls =/= []) orelse (Op =:= "l.fence")) of
                                    true -> xav_air_fence_order_err(Op, Args, xav_air_order_clauses(Cls, nil));
                                    false -> nil
                                end of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        case xav_air_op_typing_err(Dsts, Op, Args, ValTy, al_at(Env, 1), al_at(Env, 6)) of
                                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                            _ ->
                                                case xav_air_ptr_opnds_err(Op, Args, Args, ValTy, 0) of
                                                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                    _ ->
                                                        case (al_truthy(xav_air_has_ptr_dst_p(Dsts)) andalso
                                                            (not al_truthy(xav_air_ptr_dst_ok_p(Op, FfiI2pP, PrivP)))) of
                                                            true -> (Op ++ " cannot define a ptr destination");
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
    end,
    case (E =:= nil orelse E =:= []) of
        true -> nil;
        false -> (Pfx ++ E)
    end.

%% Check the argument list of every CFG edge against the target block's parameter types. A handler edge is entered
%% after the unwind safepoint, so its target takes no raw ptr parameter, and it may omit its arguments only when every
%% target parameter is a val (the unwinder delivers vals, as xa-air-v-check-edge-args).
% -spec xav_air_edges_types_err(list({string(), list()}), #{string() => any()}, boolean(), xai_str_str_map(), string()) -> string() | nil.
xav_air_edges_types_err(Tgts, B2p, AllowOmit, ValTy, Pfx) ->
    case (Tgts =:= nil orelse Tgts =:= []) of
        true -> nil;
        false ->
            Tg = al_car(Tgts),
            Ptys = al_map_get_or(B2p, al_car(Tg), nil),
            case case (al_truthy(AllowOmit) andalso al_truthy(xav_air_has_ty_p(Ptys, "ptr"))) of
                true -> (Pfx ++ "handler block '" ++ al_car(Tg) ++ "' cannot take a raw ptr parameter (it is entered after a safepoint)");
                false -> case (al_truthy(AllowOmit) andalso al_null(al_cdr(Tg))) of
                    true -> case al_truthy(xav_air_all_val_tys_p(Ptys)) of
                        true -> nil;
                        false -> (Pfx ++ "handler edge to '" ++ al_car(Tg) ++ "' omits its arguments but the target has non-val parameters")
                    end;
                    false -> xav_air_opnds_match_err(al_cdr(Tg), Ptys, ValTy, (Pfx ++ "edge to '" ++ al_car(Tg) ++ "'"), 0, nil)
                end
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xav_air_edges_types_err(al_cdr(Tgts), B2p, AllowOmit, ValTy, Pfx)
            end
    end.

%% Tests whether a type list contains `ty`.
% -spec xav_air_has_ty_p(xai_str_list(), string()) -> boolean().
xav_air_has_ty_p(Tys, Ty) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> nil;
        false -> case (al_car(Tys) =:= Ty) of
            true -> true;
            false -> xav_air_has_ty_p(al_cdr(Tys), Ty)
        end
    end.

%% Tests whether a tail-call `ret-guard` kind is one the runtime guards support (xa-air-v-ret-guard-kind-valid-p).
% -spec xav_air_ret_guard_kind_p(any()) -> boolean().
xav_air_ret_guard_kind_p(K) ->
    (is_list(K) andalso
        ((K =:= "any") orelse
            (K =:= "fix") orelse
            (K =:= "f64") orelse
            (K =:= "string") orelse
            (K =:= "symbol") orelse
            (K =:= "pair") orelse
            (K =:= "list") orelse
            (K =:= "vec") orelse
            (K =:= "map") orelse
            (K =:= "closure") orelse
            (K =:= "slice") orelse
            (K =:= "pid") orelse
            (K =:= "i64-vec") orelse
            (K =:= "f64-vec") orelse
            (K =:= "f32-vec") orelse
            (K =:= "i32-vec") orelse
            (K =:= "u8-vec") orelse
            (K =:= "number") orelse
            (K =:= "bigint") orelse
            (K =:= "future") orelse
            (K =:= "raw-f64-struct") orelse
            (K =:= "raw-i64-struct") orelse
            (K =:= "ext-bytes") orelse
            (K =:= "mut-bytes"))).

%% The value of the first `(attr KEY V)` clause as `(found-p . V)`, with V nil when the key is absent.
% -spec xav_air_clause_attr(any(), string()) -> {boolean(), any()}.
xav_air_clause_attr(Cls, Key) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> [nil];
        false -> case al_truthy(begin
            C = al_car(Cls),
            ((is_list(C) andalso C =/= []) andalso
                (xav_air_id(al_car(C)) =:= "attr") andalso
                al_pairp(al_cdr(C)) andalso
                (xav_air_id(al_nth(1, C)) =:= Key))
        end) of
            true -> al_cons(true, case al_pairp(al_cdr(al_cdr(al_car(Cls)))) of
    true -> al_nth(2, al_car(Cls));
    false -> nil
end);
            false -> xav_air_clause_attr(al_cdr(Cls), Key)
        end
    end.

%% Collect explicit order clauses, preserving missing values so malformed input cannot hide duplicates.
% local
% -spec xav_air_order_clauses(any(), any()) -> list().
xav_air_order_clauses(Cls, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Acc;
        false ->
            C = al_car(Cls),
            Hd = case (is_list(C) andalso C =/= []) of
                true -> xav_air_id(al_car(C));
                false -> nil
            end,
            K = case ((Hd =:= "attr") andalso al_pairp(al_cdr(C))) of
                true -> xav_air_id(al_nth(1, C));
                false -> nil
            end,
            case ((Hd =:= "ord") andalso al_pairp(al_cdr(C)) andalso al_null(al_cdr(al_cdr(C)))) of
                true -> xav_air_order_clauses(al_cdr(Cls), al_cons(al_nth(1, C), Acc));
                false -> case (((K =:= "ord") orelse (K =:= "ordering")) andalso
                    al_pairp(al_cdr(al_cdr(C))) andalso
                    al_null(al_cdr(al_cdr(al_cdr(C))))) of
                    true -> xav_air_order_clauses(al_cdr(Cls), al_cons(al_nth(2, C), Acc));
                    false -> case ((Hd =:= "ord") orelse (K =:= "ord") orelse (K =:= "ordering")) of
                        true -> xav_air_order_clauses(al_cdr(Cls), al_cons(nil, Acc));
                        false -> xav_air_order_clauses(al_cdr(Cls), Acc)
                    end
                end
            end
    end.

%% Validate fence syntax and reserve I/O order names for fences, not atomics or plain ops.
% local
% -spec xav_air_fence_order_err(string(), any(), list()) -> string() | nil.
xav_air_fence_order_err(Op, Args, Orders) ->
    FenceP = (Op =:= "l.fence"),
    Raw = case (is_list(Orders) andalso Orders =/= []) of
        true -> al_car(Orders);
        false -> case (al_truthy(FenceP) andalso (is_list(Args) andalso Args =/= [])) of
            true -> al_car(Args);
            false -> nil
        end
    end,
    Ord = case (al_truthy(FenceP) andalso
        (Orders =:= nil orelse Orders =:= []) andalso
        (is_list(Raw) andalso Raw =/= []) andalso
        al_pairp(al_cdr(Raw)) andalso
        al_null(al_cdr(al_cdr(Raw))) andalso
        al_truthy(member(xav_air_id(al_car(Raw)), ["sym", "str"]))) of
        true -> xav_air_id(al_nth(1, Raw));
        false -> xav_air_id(Raw)
    end,
    IoP = member(Ord, ["io-acq", "io-rel", "io-seq"]),
    case ((is_list(Orders) andalso Orders =/= []) andalso
        (al_pairp(al_cdr(Orders)) orelse
            (al_truthy(FenceP) andalso (is_list(Args) andalso Args =/= [])))) of
        true -> "multiple ordering clauses";
        false -> case al_truthy(FenceP) of
            true -> case (al_truthy(IoP) orelse al_truthy(member(Ord, ["acq", "rel", "acqrel", "sc"]))) of
                true -> nil;
                false -> "invalid or missing l.fence ordering"
            end;
            false -> case al_truthy(IoP) of
                true -> "I/O ordering is only valid on l.fence";
                false -> case ((is_list(Orders) andalso Orders =/= []) andalso
                    (not al_truthy(member(Op, ["l.load.acq", "l.load.sc", "l.store.rel", "l.store.sc", "l.cas", "l.xchg", "l.xadd"])))) of
                    true -> "ordering attributes are only valid on atomic ops and l.fence";
                    false -> nil
                end
            end
        end
    end.

%% Whether a tailcall.rt ret-guard target returns a tagged val (xa-air-v-rt-returns-val-p): an all-val module
%% function, rt_call_clo(_vec), or an rt_b_* builtin.
% -spec xav_air_rt_returns_val_p(string() | nil, #{string() => any()}) -> boolean().
xav_air_rt_returns_val_p(Cn, Sigm) ->
    case (Cn =:= nil orelse Cn =:= []) of
        true -> nil;
        false -> case maps:is_key(Cn, Sigm) of
            true -> xav_air_all_val_tys_p(al_cdr(maps:get(Cn, Sigm, nil)));
            false -> case ((Cn =:= "rt_call_clo") orelse (Cn =:= "rt_call_clo_vec")) of
                true -> true;
                false -> ((al_len(Cn) >= 5) andalso (al_sub(Cn, 0, 5) =:= "rt_b_"))
            end
        end
    end.

%% Whether a tailcall.rt target outside the module returns tagged values (xa-air-v-rt-tagged-val-name-p): a closure
%% dispatcher or an rt_b_* builtin other than rt_b_error, which never returns.
% local
% -spec xav_air_rt_tagged_val_name_p(string() | nil) -> boolean().
xav_air_rt_tagged_val_name_p(Cn) ->
    (is_list(Cn) andalso
        (not (Cn =:= "rt_b_error")) andalso
        ((Cn =:= "rt_call_clo") orelse
            (Cn =:= "rt_call_clo_vec") orelse
            ((al_len(Cn) >= 5) andalso (al_sub(Cn, 0, 5) =:= "rt_b_")))).

%% Results `crets` of an unguarded tail callee (a direct or module-defined tailcall.rt target) the caller can hand back
%% unchanged (xa-air-v-check-tailcall-rets): identical types, or no more vals than an all-val caller returns.
% local
% -spec xav_air_tail_rets_err(string(), any(), any(), any()) -> string() | nil.
xav_air_tail_rets_err(Op, Cn, Crets, Frets) ->
    case (al_truthy(xav_air_all_val_tys_p(Crets)) andalso
        al_truthy(xav_air_all_val_tys_p(Frets)) andalso
        (xav_list_len(Crets) =< xav_list_len(Frets))) of
        true -> nil;
        false -> case (Crets =:= Frets) of
            true -> nil;
            false -> (Op ++ " to " ++ xav_air_ty_name(Cn) ++ " return types do not match the caller's result types")
        end
    end.

%% Error for a closure or tagged-val runtime tail call unless the caller returns one or more vals.
% local
% -spec xav_air_tail_val_ret_err(string(), any()) -> string() | nil.
xav_air_tail_val_ret_err(Head, Frets) ->
    case ((is_list(Frets) andalso Frets =/= []) andalso al_truthy(xav_air_all_val_tys_p(Frets))) of
        true -> nil;
        false -> case (Frets =:= nil orelse Frets =:= []) of
            true -> (Head ++ " requires an all-val caller return signature (the caller returns no values)");
            false -> (Head ++ " requires an all-val caller return signature")
        end
    end.

%% Tail-call typing (xa-air-v-check-term-struct): a direct tail call names a module function, passes its parameter
%% types and returns the caller's result types (an all-val callee may return fewer than an all-val caller), as does an
%% unguarded tailcall.rt to a module function; a closure tail call takes val callee/arguments and needs a caller that
%% returns one or more vals, as does a tailcall.rt to a tagged-val runtime target; a `ret-guard` needs a valid kind, a
%% single-val caller and a val-returning target.
% -spec xav_air_tailcall_types_err(string(), any(), any(), list()) -> string() | nil.
xav_air_tailcall_types_err(Op, Args, Cls, Env) ->
    ValTy = al_at(Env, 2),
    Frets = al_at(Env, 4),
    Rg = xav_air_clause_attr(Cls, "ret-guard"),
    DirectP = ((Op =:= "tailcall") orelse (Op =:= "tailcall.u")),
    Sig = xav_air_direct_sig(Op, Args, al_at(Env, 1)),
    Cn = xav_air_callee_name(Args),
    RtSig = case ((Op =:= "tailcall.rt") andalso (not (Cn =:= nil orelse Cn =:= []))) of
        true -> al_map_get_or(al_at(Env, 1), Cn, nil);
        false -> nil
    end,
    case (al_truthy(al_car(Rg)) andalso (not al_truthy(xav_air_ret_guard_kind_p(al_cdr(Rg))))) of
        true -> ("Invalid ret-guard kind on " ++ Op);
        false -> case (al_truthy(al_car(Rg)) andalso
            (al_truthy(al_at(Env, 5)) orelse
                (not ((is_list(Frets) andalso Frets =/= []) andalso
                    al_null(al_cdr(Frets)) andalso
                    (al_car(Frets) =:= "val"))))) of
            true -> (Op ++ " ret-guard requires single val return signature");
            false -> case (al_truthy(DirectP) andalso (Sig =:= nil orelse Sig =:= [])) of
                true -> (Op ++ " target must be a function of this module (got " ++ xav_air_ty_name(Cn) ++ ")");
                false -> case al_truthy(DirectP) of
                    true -> case xav_air_opnds_match_err(al_cdr(Args), al_car(Sig), ValTy, (Op ++ " argument"), 0, nil) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(al_car(Rg)) of
                                true ->
                                    case al_truthy(xav_air_all_val_tys_p(al_cdr(Sig))) of
                                        true -> nil;
                                        false -> (Op ++ " to " ++ xav_air_ty_name(Cn) ++ " ret-guard callee must return val results")
                                    end;
                                false -> xav_air_tail_rets_err(Op, Cn, al_cdr(Sig), Frets)
                            end
                    end;
                    false -> case (Op =:= "tailcall.clo") of
                        true -> case xav_air_opnds_in_err(Args, "val", ValTy, Op, 0) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case al_truthy(al_car(Rg)) of
                                    true -> nil;
                                    false -> xav_air_tail_val_ret_err(Op, Frets)
                                end
                        end;
                        false -> case (al_truthy(al_car(Rg)) andalso
                            (Op =:= "tailcall.rt") andalso
                            (not al_truthy(xav_air_rt_returns_val_p(Cn, al_at(Env, 1))))) of
                            true -> ("tailcall.rt ret-guard target must return tagged val: " ++ xav_air_ty_name(Cn));
                            false -> case (al_truthy(al_car(Rg)) orelse (not (Op =:= "tailcall.rt"))) of
                                true -> nil;
                                false -> case (not (RtSig =:= nil orelse RtSig =:= [])) of
                                    true -> xav_air_tail_rets_err(Op, Cn, al_cdr(RtSig), Frets);
                                    false -> case al_truthy(xav_air_rt_tagged_val_name_p(Cn)) of
                                        true -> xav_air_tail_val_ret_err(("tailcall.rt to " ++ xav_air_ty_name(Cn)), Frets);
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

%% Normalize one trap-kind operand over every accepted spelling (bare string or symbol, `(sym k)`, `(kind k)`,
%% `(str "k")`), returning the lower-case kind string or nil.
% -spec xav_air_trap_kind_norm(any()) -> string() | nil.
xav_air_trap_kind_norm(A) ->
    case (is_list(A) orelse is_atom(A)) of
        true -> xav_air_id(A);
        false -> case ((is_list(A) andalso A =/= []) andalso
            al_pairp(al_cdr(A)) andalso
            al_truthy(member(xav_air_id(al_car(A)), ["sym", "kind", "str"]))) of
            true -> K = al_nth(1, A),
            case (is_list(K) orelse is_atom(K)) of
                true -> xav_air_id(K);
                false -> nil
            end;
            false -> nil
        end
    end.

%% alien-ir-verify never accepts the compiler-internal leaf-clone bailout trap kind `leaf_bail` (in any spelling):
%% it is legal only inside a verified backend leaf clone, never in user/module AIR (ALIEN-LEAF-CABI-DESIGN 5.1).
% -spec xav_air_leaf_bail_err(any()) -> string() | nil.
xav_air_leaf_bail_err(Args) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        (xav_air_trap_kind_norm(al_car(Args)) =:= "leaf_bail")) of
        true -> "trap kind leaf_bail is reserved for compiler leaf clones";
        false -> nil
    end.

%% Function attributes reserved for privileged runtime modules: alien-ir-verify checks unprivileged modules only, so
%% `noguard` and `no-tc` are each rejected unconditionally (ALIEN-LEAF-CABI-DESIGN Section 5.1).
% -spec xav_air_fn_priv_attr_err(string(), any()) -> string() | nil.
xav_air_fn_priv_attr_err(FnName, FnAttrs) ->
    case al_truthy(xav_air_list_has_id_p(FnAttrs, "noguard")) of
        true -> (FnName ++ ": function attr noguard requires a privileged module");
        false -> case al_truthy(xav_air_list_has_id_p(FnAttrs, "no-tc")) of
            true -> (FnName ++ ": function attr no-tc requires a privileged module");
            false -> nil
        end
    end.

%% Check a terminator (xa-air-v-check-term-struct): a known terminator op of the right arity, a b1 br condition, a val
%% or raw-integer switch scrutinee, val-only h.catch-ret values (the unwinder delivers them as vals), returns against
%% the function results (a var-results function may return fewer), tail-call typing, no raw ptr outside a typed
%% return, tail-call or jump position, and typed CFG edges.
% -spec xav_air_check_term_types(any(), list(), string()) -> string() | nil.
xav_air_check_term_types(Term, Env, Pfx) ->
    Op = al_nth(1, Term),
    Args = al_nth(2, Term),
    ValTy = al_at(Env, 2),
    Info = al_map_get_or(al_at(Env, 0), Op, nil),
    Nargs = xav_list_len(Args),
    E = case (Info =:= nil orelse Info =:= []) of
        true -> ("unknown AIR terminator '" ++ Op ++ "'");
        false -> case (al_pairp(al_nth(3, Term)) andalso al_pairp(xav_air_order_clauses(al_nth(3, Term), nil))) of
            true -> "ordering attributes are not valid on terminators";
            false -> case ((Nargs < al_at(Info, 0)) orelse ((al_at(Info, 1) >= 0) andalso (Nargs > al_at(Info, 1)))) of
                true -> ("AIR terminator '" ++ Op ++ "' arity mismatch (got " ++ al_str(Nargs) ++ " operands)");
                false -> case (Op =:= "br") of
                    true -> xav_air_opnd_in_err(xav_air_nth_opnd(Args, 0), "b1", ValTy, "br condition");
                    false -> case (Op =:= "switch") of
                        true -> xav_air_opnd_in_err(xav_air_nth_opnd(Args, 0), "val-or-raw-int", ValTy, "switch scrutinee");
                        false -> case (Op =:= "h.catch-ret") of
                            true -> xav_air_opnds_in_err(Args, "val", ValTy, Op, 0);
                            false -> case (Op =:= "ret") of
                                true -> xav_air_opnds_match_err(Args, al_at(Env, 4), ValTy, "ret", 0, al_at(Env, 5));
                                false -> case ((Op =:= "tailcall") orelse
                                    (Op =:= "tailcall.u") orelse
                                    (Op =:= "tailcall.clo") orelse
                                    (Op =:= "tailcall.rt")) of
                                    true -> xav_air_tailcall_types_err(Op, Args, al_nth(3, Term), Env);
                                    false -> case (Op =:= "jump") of
                                        true -> nil;
                                        false -> case ((Op =:= "trap") andalso (not al_null(xav_air_leaf_bail_err(Args)))) of
                                            true -> xav_air_leaf_bail_err(Args);
                                            false -> xav_air_ptr_opnds_err(Op, Args, Args, ValTy, 0)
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
    case (not (E =:= nil orelse E =:= [])) of
        true -> (Pfx ++ E);
        false ->
            {values, Ok, Tgts, _Vs, _E} = xav_air_term_info(Term),
            case al_truthy(Ok) of
                true -> xav_air_edges_types_err(Tgts, al_at(Env, 3), nil, ValTy, Pfx);
                false -> nil
            end
    end.

%% Check every instruction, embedded block reference and terminator of every block (including unreachable blocks, so
%% dead code cannot hide privileged ops, unknown ops, arity mismatches or type violations); first error or nil.
% -spec xav_air_check_blks_types(list(), list(), string()) -> string() | nil.
xav_air_check_blks_types(Blks, Env, FnName) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> nil;
        false ->
            Blk = al_car(Blks),
            Pfx = (FnName ++ "/" ++ al_nth(1, Blk) ++ ": "),
            Insts = al_nth(3, Blk),
            Irefs = xav_air_partition_inst_blk_refs(Insts, nil, nil),
            E1 = xav_air_check_insts_types(Insts, Env, Pfx),
            case E1 of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xav_air_edges_types_err(al_cdr(Irefs), al_at(Env, 3), nil, al_at(Env, 2), Pfx) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xav_air_edges_types_err(al_car(Irefs), al_at(Env, 3), true, al_at(Env, 2), Pfx) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case xav_air_check_term_types(al_nth(4, Blk), Env, Pfx) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            xav_air_check_blks_types(al_cdr(Blks), Env, FnName)
                                    end
                            end
                    end
            end
    end.

%% Check each instruction of a block in order, returning the first type-discipline violation or nil.
% -spec xav_air_check_insts_types(list(), list(), string()) -> string() | nil.
xav_air_check_insts_types(Insts, Env, Pfx) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> nil;
        false ->
            case xav_air_check_inst_types(al_car(Insts), Env, Pfx) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xav_air_check_insts_types(al_cdr(Insts), Env, Pfx)
            end
    end.

%% Project the type strings out of parsed `(name . type)` parameter pairs, preserving their order.
% -spec xav_air_pair_tys(xai_str_pair_list(), xai_str_list()) -> xai_str_list().
xav_air_pair_tys(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> xav_air_pair_tys(al_cdr(Ps), al_cons(al_cdr(al_car(Ps)), Acc))
    end.

%% Map every block name of a parsed function to the list of its parameter type strings.
% -spec xav_air_blk_param_tys(list(), #{string() => any()}) -> #{string() => any()}.
xav_air_blk_param_tys(Blks, M) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> M;
        false ->
            Blk = al_car(Blks),
            xav_air_blk_param_tys(
                al_cdr(Blks),
                al_put(M, al_nth(1, Blk), xav_air_pair_tys(al_nth(2, Blk), nil))
            )
    end.

%% Parse a `(func ...)` result-type list into canonical type strings.
% -spec xav_air_result_tys(any(), xai_str_list()) -> xai_str_list().
xav_air_result_tys(Rform, Acc) ->
    case (is_list(Rform) andalso Rform =/= []) of
        true -> xav_air_result_tys(al_cdr(Rform), al_cons(xav_air_type_str(al_car(Rform)), Acc));
        false -> lists:reverse(Acc)
    end.

% -spec xav_air_sig_tys_err_opts(xai_str_list(), string(), boolean()) -> string() | nil.
xav_air_sig_tys_err_opts(Tys, What, PrivP) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> nil;
        false -> case (not al_truthy(xav_air_valid_ty_p(al_car(Tys)))) of
            true -> (What ++ " has invalid AIR type " ++ al_car(Tys));
            false -> case ((not al_truthy(PrivP)) andalso (al_car(Tys) =:= "ptr")) of
                true -> (What ++ " cannot be a raw ptr (Rule P1 tracks ptrs within one function only)");
                false -> xav_air_sig_tys_err_opts(al_cdr(Tys), What, PrivP)
            end
        end
    end.

%% Error for the first type of `tys` that is invalid or a raw `ptr` (a function boundary is no place for a derived
%% pointer: closure and runtime calls are untyped), naming the signature part `what`.
% -spec xav_air_sig_tys_err(xai_str_list(), string()) -> string() | nil.
xav_air_sig_tys_err(Tys, What) ->
    xav_air_sig_tys_err_opts(Tys, What, nil).

%% Error for the first block whose parameter list holds an invalid AIR type, or nil.
% -spec xav_air_blk_params_valid_err(list(), string()) -> string() | nil.
xav_air_blk_params_valid_err(Blks, FnName) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> nil;
        false ->
            E = xav_air_dsts_valid_err(al_nth(2, al_car(Blks)), "block parameter"),
            case (E =:= nil orelse E =:= []) of
                true -> xav_air_blk_params_valid_err(al_cdr(Blks), FnName);
                false -> (FnName ++ "/" ++ al_nth(1, al_car(Blks)) ++ ": " ++ E)
            end
    end.

% -spec xav_air_fn_sig_err_opts(string(), xai_str_list(), xai_str_list(), boolean(), boolean()) -> string() | nil.
xav_air_fn_sig_err_opts(FnName, Ptys, Frets, VrP, PrivP) ->
    E = case xav_air_sig_tys_err_opts(Ptys, "function parameter", PrivP) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xav_air_sig_tys_err_opts(Frets, "function result", PrivP) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (al_truthy(VrP) andalso
                        (not (Frets =:= ["val", "val", "val", "val", "val", "val", "val", "val"]))) of
                        true -> "var-results requires eight val result slots";
                        false -> nil
                    end
            end
    end,
    case (E =:= nil orelse E =:= []) of
        true -> nil;
        false -> (FnName ++ ": " ++ E)
    end.

%% Signature checks of one function: valid, ptr-free parameter and result types, and a var-results attribute only on
%% the eight-val result signature the multiple-value protocol pads (xa-air-v-verify-fn-opts).
% -spec xav_air_fn_sig_err(string(), xai_str_list(), xai_str_list(), boolean()) -> string() | nil.
xav_air_fn_sig_err(FnName, Ptys, Frets, VrP) ->
    xav_air_fn_sig_err_opts(FnName, Ptys, Frets, VrP, nil).

%% Collect each module function's `(param-types . result-types)` signature, rejecting duplicate function names.
% -spec xav_air_collect_sigs(list(), #{string() => any()}) -> {boolean(), #{string() => any()}, string() | nil}.
xav_air_collect_sigs(Fns, M) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> {values, true, M, nil};
        false ->
            F = al_car(Fns),
            Nm = xav_air_id(al_nth(1, F)),
            case (Nm =:= nil orelse Nm =:= []) of
                true -> xav_air_collect_sigs(al_cdr(Fns), M);
                false -> case maps:is_key(Nm, M) of
                    true -> {values, nil, M, ("duplicate AIR function '" ++ Nm ++ "'")};
                    false -> {values, Ok, Ps, _E} = case al_null(al_nth(2, F)) of
                        true -> {values, true, nil, nil};
                        false -> xav_air_parse_params_loop(al_nth(2, F), nil)
                    end,
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> xav_air_collect_sigs(al_cdr(Fns), M);
                        false ->
                            xav_air_collect_sigs(
                                al_cdr(Fns),
                                al_put(M, Nm, al_cons(xav_air_pair_tys(Ps, nil), xav_air_result_tys(al_nth(4, F), nil)))
                            )
                    end
                end
            end
    end.

%% Does any module-level `(attrs ...)` item of an air-module carry the `privileged` attribute (runtime modules only)?
% -spec xav_air_mod_privileged_p(any()) -> boolean().
xav_air_mod_privileged_p(ModForm) ->
    xav_air_items_privileged_p(al_cdr(al_cdr(ModForm))).

%% Scan module items for an `(attrs ... privileged ...)` item.
% -spec xav_air_items_privileged_p(any()) -> boolean().
xav_air_items_privileged_p(Items) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Items)) andalso
            (xav_air_id(al_car(al_car(Items))) =:= "attrs") andalso
            al_truthy(xav_air_list_has_id_p(al_cdr(al_car(Items)), "privileged"))) of
            true -> true;
            false -> xav_air_items_privileged_p(al_cdr(Items))
        end
    end.

%% Verify a single parsed AIR (func ...) form; `menv` is (vec op-map sig-map builtin-clo-set) for the type-discipline pass.
% -spec xav_air_verify_fn_form(any(), xai_str_set(), list()) -> any().
xav_air_verify_fn_form(Fform, FnEffMap, Menv) ->
    case (not ((is_list(Fform) andalso Fform =/= []) andalso
        (xav_air_id(al_car(Fform)) =:= "func") andalso
        al_pairp(al_cdr(Fform)) andalso
        al_pairp(al_cdr(al_cdr(Fform))) andalso
        al_pairp(al_cdr(al_cdr(al_cdr(Fform)))) andalso
        al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(Fform))))) andalso
        al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(Fform)))))))) of
        true -> {values, nil, "malformed (func ...) form"};
        false ->
            FnName = xav_air_id(al_nth(1, Fform)),
            Pform = al_nth(2, Fform),
            Arr = xav_air_id(al_nth(3, Fform)),
            Body0 = al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(Fform))))),
            case (FnName =:= nil orelse FnName =:= []) of
                true -> {values, nil, "invalid AIR function name"};
                false -> case (not (Arr =:= "->")) of
                    true -> {values, nil, (FnName ++ ": expected '->' in func signature")};
                    false -> {values, OkFp, Fparams, ErrFp} = case (Pform =:= nil orelse Pform =:= []) of
                        true -> {values, true, nil, nil};
                        false -> xav_air_parse_params_loop(Pform, nil)
                    end,
                    case (OkFp =:= nil orelse OkFp =:= []) of
                        true -> {values, nil, (FnName ++ ": " ++ ErrFp)};
                        false ->
                            Bforms = case ((is_list(Body0) andalso Body0 =/= []) andalso
                                al_pairp(al_car(Body0)) andalso
                                (xav_air_id(al_car(al_car(Body0))) =:= "attrs")) of
                                true -> al_cdr(Body0);
                                false -> Body0
                            end,
                            {values, OkBs, Blks, B2i, B2a, B2h, ErrBs} = xav_air_parse_blocks_loop(Bforms, 0, nil, #{}, #{}, #{}, FnName),
                            case (OkBs =:= nil orelse OkBs =:= []) of
                                true -> {values, nil, ErrBs};
                                false -> case (not (al_null(al_nth(2, al_car(Blks))) orelse (al_nth(2, al_car(Blks)) =:= Fparams))) of
                                    true -> {values, nil, (FnName ++ ": entry block parameters must be empty or mirror the function parameters")};
                                    false -> {values, OkCfg, SuccsM, PredsM, ErrCfg} = xav_air_build_cfg_loop(Blks, B2i, B2a, B2h, FnName, #{}, #{}),
                                    case (OkCfg =:= nil orelse OkCfg =:= []) of
                                        true -> {values, nil, ErrCfg};
                                        false ->
                                            FpM = xav_air_p1_add_param_ptrs_all(Fparams, #{}),
                                            InitDb = xav_air_init_fp_map(Fparams, 0, #{}),
                                            InitDp = xav_air_init_fp_map(Fparams, -1, #{}),
                                            InitVt = xav_air_init_fp_ty(Fparams, #{}),
                                            {values, OkD, DefBlk, DefPos, ValTy, ErrD} = xav_air_collect_all_defs(Blks, FpM, InitDb, InitDp, InitVt, FnName),
                                            case (OkD =:= nil orelse OkD =:= []) of
                                                true -> {values, nil, ErrD};
                                                false ->
                                                    {values, Rpo, Reach} = xav_air_rpo_loop([al_cons(0, al_map_get_or(SuccsM, 0, nil))], SuccsM, al_put(#{}, 0, true), nil),
                                                    Dom0 = xav_air_init_dom_loop(Rpo, Reach, #{}),
                                                    MaxIt = al_wrap((al_wrap((4 * xav_list_len(Rpo))) + 64)),
                                                    {values, OkDom, DomM, DomConvErr} = xav_air_dom_fixpt(Rpo, Reach, PredsM, Dom0, MaxIt, FnName),
                                                    case (OkDom =:= nil orelse OkDom =:= []) of
                                                        true -> {values, nil, DomConvErr};
                                                        false ->
                                                            DomErr = xav_air_check_all_dom(Blks, Reach, DomM, DefBlk, DefPos, FnName),
                                                            Frets = xav_air_result_tys(al_nth(4, Fform), nil),
                                                            FnAttrs = case ((is_list(Body0) andalso Body0 =/= []) andalso
                                                                al_pairp(al_car(Body0)) andalso
                                                                (xav_air_id(al_car(al_car(Body0))) =:= "attrs")) of
                                                                true -> al_cdr(al_car(Body0));
                                                                false -> nil
                                                            end,
                                                            VrP = xav_air_list_has_id_p(FnAttrs, "var-results"),
                                                            FnFfiP = xav_air_fn_has_ffi_cap_p(FnAttrs),
                                                            PrivP = case (al_len(Menv) > 3) of true -> al_at(Menv, 3); false -> nil end,
                                                            NoTcP = case al_truthy(PrivP) of true -> xav_air_list_has_id_p(FnAttrs, "no-tc"); false -> nil end,
                                                            Tenv = al_vec([
                                                                al_at(Menv, 0),
                                                                al_at(Menv, 1),
                                                                ValTy,
                                                                xav_air_blk_param_tys(Blks, #{}),
                                                                Frets,
                                                                VrP,
                                                                al_at(Menv, 2),
                                                                FnFfiP,
                                                                PrivP
                                                            ]),
                                                            TyErr = case (DomErr =:= nil orelse DomErr =:= []) of
                                                                true ->
                                                                    case case al_truthy(PrivP) of
                                                                        true -> nil;
                                                                        false -> xav_air_fn_priv_attr_err(FnName, FnAttrs)
                                                                    end of
                                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                        _ ->
                                                                            case xav_air_fn_sig_err_opts(FnName, xav_air_pair_tys(Fparams, nil), Frets, VrP, PrivP) of
                                                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                                _ ->
                                                                                    case xav_air_blk_params_valid_err(Blks, FnName) of
                                                                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                                                        _ ->
                                                                                            xav_air_check_blks_types(Blks, Tenv, FnName)
                                                                                    end
                                                                            end
                                                                    end;
                                                                false -> nil
                                                            end,
                                                            case (not (DomErr =:= nil orelse DomErr =:= [])) of
                                                                true -> {values, nil, DomErr};
                                                                false -> case (not (TyErr =:= nil orelse TyErr =:= [])) of
                                                                    true -> {values, nil, TyErr};
                                                                    false -> case al_truthy(NoTcP) of
                                                                        true -> {values, true, "OK"};
                                                                        false -> Nptrs = xav_air_count_ptr_vals(ValTy),
                                                                        case (Nptrs =:= 0) of
                                                                            true -> {values, true, "OK"};
                                                                            false ->
                                                                                BlkM = xav_air_index_blks_m(Blks, #{}),
                                                                                EDefd = xav_air_p1_add_param_ptrs(Fparams, #{}),
                                                                                In0 = al_put(#{}, 0, [EDefd, #{}, #{}]),
                                                                                P1Steps = xav_air_p1_step_bound(xav_list_len(Blks), Nptrs),
                                                                                P1Err = xav_air_p1_wl_loop([0], BlkM, B2i, FnEffMap, In0, FnName, P1Steps),
                                                                                case (not (P1Err =:= nil orelse P1Err =:= [])) of
                                                                                    true -> {values, nil, P1Err};
                                                                                    false -> {values, true, "OK"}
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

%% Mark every parameter name in `ps` in a lookup set (used to identify entry function parameters).
% -spec xav_air_p1_add_param_ptrs_all(xai_str_pair_list(), xai_str_set()) -> xai_str_set().
xav_air_p1_add_param_ptrs_all(Ps, M) ->
    xav_list_fold(fun(Acc, P) -> al_put(Acc, al_car(P), true) end, M, Ps).

%% Initialize an SSA metadata map (`def-blk` or `def-pos`) with a uniform value `val` for all function parameters.
% -spec xav_air_init_fp_map(list({K, A}), V, #{K => V}) -> #{K => V}.
xav_air_init_fp_map(Ps, Val, M) ->
    xav_list_fold(fun(Acc, P) -> al_put(Acc, al_car(P), Val) end, M, Ps).

%% Seed the SSA value-type map with the declared types of all function parameters.
% -spec xav_air_init_fp_ty(xai_str_pair_list(), xai_str_str_map()) -> xai_str_str_map().
xav_air_init_fp_ty(Ps, M) ->
    xav_list_fold(fun(Acc, P) -> al_put(Acc, al_car(P), al_cdr(P)) end, M, Ps).

%% Collect function effect summary map (fname -> alloc/move/hp-p) and list of func forms, rejecting dotted tails.
% -spec xav_air_scan_mod_items(any(), list(), xai_str_set()) -> {boolean(), list(), xai_str_set(), string() | nil}.
xav_air_scan_mod_items(Items, Fns, FnEffMap) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, true, lists:reverse(Fns), FnEffMap, nil};
        false -> case (not (is_list(Items) andalso Items =/= [])) of
            true -> {values, nil, nil, FnEffMap, "malformed air-module item list (dotted tail)"};
            false -> It = al_car(Items),
            case ((is_list(It) andalso It =/= []) andalso (xav_air_id(al_car(It)) =:= "func")) of
                true -> case (xav_list_len(It) < 6) of
                    true -> {values, nil, nil, FnEffMap, "malformed (func ...) form"};
                    false ->
                        FnName = xav_air_id(al_nth(1, It)),
                        Body0 = al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(It))))),
                        HasAttrs = ((is_list(Body0) andalso Body0 =/= []) andalso
                            al_pairp(al_car(Body0)) andalso
                            (xav_air_id(al_car(al_car(Body0))) =:= "attrs")),
                        case (FnName =:= nil orelse FnName =:= []) of
                            true -> {values, nil, nil, FnEffMap, "invalid AIR function name"};
                            false -> case maps:is_key(FnName, FnEffMap) of
                                true -> {values, nil, nil, FnEffMap, ("duplicate AIR function name: " ++ FnName)};
                                false -> case (al_truthy(HasAttrs) andalso
                                    ((xav_list_len(al_car(Body0)) < 1) orelse
                                        (not al_truthy(xav_air_clauses_proper_p(al_cdr(al_car(Body0))))))) of
                                    true -> {values, nil, nil, FnEffMap, "malformed function (attrs ...) form"};
                                    false -> AllocP = case al_truthy(HasAttrs) of
                                        true -> xav_air_fn_has_alloc_eff_p(al_cdr(al_car(Body0)));
                                        false -> nil
                                    end,
                                    xav_air_scan_mod_items(al_cdr(Items), al_cons(It, Fns), al_put(FnEffMap, FnName, AllocP))
                                end
                            end
                        end
                end;
                false -> case ((is_list(It) andalso It =/= []) andalso
                    ((xav_air_id(al_car(It)) =:= "attrs") orelse (xav_air_id(al_car(It)) =:= "data"))) of
                    true -> xav_air_scan_mod_items(al_cdr(Items), Fns, FnEffMap);
                    false -> {values, nil, nil, FnEffMap, ("unknown air-module item: " ++ xav_trunc(format_sexp(It), 80))}
                end
            end
        end
    end.

%% Verify every AIR `(func ...)` form in a module against `fn-eff-map`, stopping on the first failure and counting verified functions.
% -spec xav_air_verify_fns_loop(list(), xai_str_set(), integer(), list()) -> {boolean(), string(), integer()}.
xav_air_verify_fns_loop(Fns, FnEffMap, Cnt, Menv) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> {values, true, "OK", Cnt};
        false ->
            {values, Ok, Err} = xav_air_verify_fn_form(al_car(Fns), FnEffMap, Menv),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, Err, Cnt};
                false -> xav_air_verify_fns_loop(al_cdr(Fns), FnEffMap, al_wrap((Cnt + 1)), Menv)
            end
    end.

%% The effect pass only needs to parse operands and clauses for calls that may or may not safepoint.
%% The later structural pass still parses and validates every statement, including faulting shapes here.
% -spec xav_air_eff_raw_inst_sp_p(any(), xai_str_set()) -> boolean().
xav_air_eff_raw_inst_sp_p(Form, FnEffMap) ->
    case (not (is_list(Form) andalso Form =/= [])) of
        true -> nil;
        false ->
            Head = xav_air_id(al_car(Form)),
            Rhs = case (Head =:= "=") of
                true -> al_nth(2, Form);
                false -> nil
            end,
            Op = case (Head =:= "=") of
                true ->
                    case (is_list(Rhs) andalso Rhs =/= []) of
                        true -> xav_air_id(al_car(Rhs));
                        false -> nil
                    end;
                false -> Head
            end,
            case (Op =:= nil orelse Op =:= []) of
                true -> nil;
                false -> case al_truthy(xav_air_op_always_sp_p(Op)) of
                    true -> true;
                    false -> case ((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.rt")) of
                        true -> {values, Ok, Ins, _E} = xav_air_parse_inst(Form),
                        case al_truthy(Ok) of true -> xav_air_inst_is_safepoint_p(Ins, FnEffMap); false -> nil end;
                        false -> case ((Op =:= "tailcall") orelse (Op =:= "tailcall.u") orelse (Op =:= "tailcall.rt")) of
                            true -> {values, Ok_1, Ins_1, _E_1} = xav_air_parse_inst(Form),
                            case al_truthy(Ok_1) of true -> xav_air_term_is_safepoint_p(Ins_1, FnEffMap); false -> nil end;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Scan a block's raw statements to detect whether any instruction or terminator may reach a GC safepoint under `fn-eff-map`.
% -spec xav_air_eff_scan_stmts(any(), xai_str_set()) -> boolean().
xav_air_eff_scan_stmts(Stmts, FnEffMap) ->
    case (not (is_list(Stmts) andalso Stmts =/= [])) of
        true -> nil;
        false -> case al_truthy(xav_air_eff_raw_inst_sp_p(al_car(Stmts), FnEffMap)) of
            true -> true;
            false -> xav_air_eff_scan_stmts(al_cdr(Stmts), FnEffMap)
        end
    end.

%% Scan all `(block ...)` forms of a function to test whether its body contains any direct or transitive safepoint.
% -spec xav_air_eff_scan_blks(any(), xai_str_set()) -> boolean().
xav_air_eff_scan_blks(Blks, FnEffMap) ->
    case (not (is_list(Blks) andalso Blks =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Blks)) andalso
            (xav_air_id(al_car(al_car(Blks))) =:= "block") andalso
            (xav_list_len(al_car(Blks)) >= 4) andalso
            al_truthy(xav_air_eff_scan_stmts(al_cdr(al_cdr(al_cdr(al_car(Blks)))), FnEffMap))) of
            true -> true;
            false -> xav_air_eff_scan_blks(al_cdr(Blks), FnEffMap)
        end
    end.

%% Skip optional function `(attrs ...)` and check whether an AIR function's body can trigger a safepoint under the current effect map.
% -spec xav_air_eff_fn_body_sp_p(any(), xai_str_set()) -> boolean().
xav_air_eff_fn_body_sp_p(FnForm, FnEffMap) ->
    case (not ((is_list(FnForm) andalso FnForm =/= []) andalso (xav_list_len(FnForm) >= 6))) of
        true -> nil;
        false ->
            Body0 = al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(FnForm))))),
            Blks = case ((is_list(Body0) andalso Body0 =/= []) andalso
                al_pairp(al_car(Body0)) andalso
                (xav_air_id(al_car(al_car(Body0))) =:= "attrs")) of
                true -> al_cdr(Body0);
                false -> Body0
            end,
            xav_air_eff_scan_blks(Blks, FnEffMap)
    end.

%% Run one monotone pass marking AIR functions as safepointing whenever their bodies call an already-marked callee or allocating op.
% -spec xav_air_eff_pass(list(), xai_str_set(), boolean()) -> any().
xav_air_eff_pass(Fns, FnEffMap, Changed) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> {values, FnEffMap, Changed};
        false ->
            FnForm = al_car(Fns),
            Fname = xav_air_id(al_nth(1, FnForm)),
            case ((Fname =:= nil orelse Fname =:= []) orelse al_truthy(al_map_get_or(FnEffMap, Fname, nil))) of
                true -> xav_air_eff_pass(al_cdr(Fns), FnEffMap, Changed);
                false -> case al_truthy(xav_air_eff_fn_body_sp_p(FnForm, FnEffMap)) of
                    true -> xav_air_eff_pass(al_cdr(Fns), al_put(FnEffMap, Fname, true), true);
                    false -> xav_air_eff_pass(al_cdr(Fns), FnEffMap, Changed)
                end
            end
    end.

%% Compute the transitive safepoint effect closure across all functions in an AIR module so callees cannot lie about `nogc`/purity.
% -spec xav_air_eff_fixpt(list(), xai_str_set(), integer()) -> any().
xav_air_eff_fixpt(Fns, FnEffMap, Iters) ->
    case (Iters =< 0) of
        true -> {values, nil, FnEffMap, "AIR transitive safepoint effect closure did not converge"};
        false ->
            {values, M2, Ch} = xav_air_eff_pass(Fns, FnEffMap, nil),
            case (Ch =:= nil orelse Ch =:= []) of
                true -> {values, true, M2, nil};
                false -> xav_air_eff_fixpt(Fns, M2, al_wrap((Iters - 1)))
            end
    end.

%% Verify a parsed (air-module ...) S-expression. Like xa-air-verify-str, only unprivileged modules verify: a module
%% declaring the `privileged` attribute could otherwise use raw pointer ops the type discipline never admits.
xav_air_verify_mod(ModForm) ->
    xav_air_verify_mod_opts(ModForm, nil).

%% Verify a parsed (air-module ...) S-expression; `allow-empty` accepts zero functions and `allow-priv` (strictly
%% opt-in for `--ct-rt` runtime audits) admits privileged runtime modules while enforcing all CFG/SSA/typing checks.
% -spec xav_air_verify_mod_ex(any(), boolean(), boolean()) -> any().
xav_air_verify_mod_ex(ModForm, AllowEmpty, AllowPriv) ->
    case ((not (is_list(ModForm) andalso ModForm =/= [])) orelse
        (not (xav_air_id(al_car(ModForm)) =:= "air-module")) orelse
        (xav_list_len(ModForm) < 2)) of
        true -> {values, nil, "expected (air-module <name> ...)", 0};
        false ->
            {values, OkS, Fns, FnEff0, ErrS} = xav_air_scan_mod_items(al_cdr(al_cdr(ModForm)), nil, #{}),
            case (OkS =:= nil orelse OkS =:= []) of
                true -> {values, nil, ErrS, 0};
                false -> case ((not al_truthy(AllowPriv)) andalso al_truthy(xav_air_mod_privileged_p(ModForm))) of
                    true -> {values, nil, "air-module declares the privileged attr: alien-ir-verify checks unprivileged modules only", 0};
                    false -> case ((Fns =:= nil orelse Fns =:= []) andalso al_truthy(AllowEmpty)) of
                        true -> {values, true, "OK", 0};
                        false -> case (Fns =:= nil orelse Fns =:= []) of
                            true -> {values, nil, "air-module contains zero functions", 0};
                            false -> {values, OkE, FnEffMap, ErrE} = xav_air_eff_fixpt(Fns, FnEff0, al_wrap((xav_list_len(Fns) + 4))),
                            case (OkE =:= nil orelse OkE =:= []) of
                                true -> {values, nil, ErrE, 0};
                                false ->
                                    {values, OkG, Sigm, ErrG} = xav_air_collect_sigs(Fns, #{}),
                                    case (OkG =:= nil orelse OkG =:= []) of
                                        true -> {values, nil, ErrG, 0};
                                        false ->
                                            {values, OkF, MsgF, Nf} = xav_air_verify_fns_loop(
                                                Fns,
                                                FnEffMap,
                                                0,
                                                al_vec([
                                                    xav_air_build_op_map(xav_air_op_rows(), #{}),
                                                    Sigm,
                                                    xav_air_build_str_set(xav_air_builtin_clo_names(), #{}),
                                                    AllowPriv
                                                ])
                                            ),
                                            case (OkF =:= nil orelse OkF =:= []) of
                                                true -> {values, nil, MsgF, Nf};
                                                false -> case al_truthy(AllowPriv) of
                                                    true -> {values, true, "OK", Nf};
                                                    false -> {values, OkA, MsgA} = xav_t2_check_air_abi_mod(ModForm),
                                                    case (OkA =:= nil orelse OkA =:= []) of
                                                        true -> {values, nil, MsgA, Nf};
                                                        false -> {values, true, "OK", Nf}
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

%% Verify a parsed (air-module ...) S-expression; `allow-empty` accepts a well-formed module with zero functions (a
%% macro-only source whose dump has no MIR either, so nothing is left unverified) instead of rejecting it.
% -spec xav_air_verify_mod_opts(any(), boolean()) -> any().
xav_air_verify_mod_opts(ModForm, AllowEmpty) ->
    xav_air_verify_mod_ex(ModForm, AllowEmpty, nil).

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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

al_map_fold(Fn, Init, M) when is_function(Fn, 3), is_map(M) ->
    maps:fold(fun(K, V, Acc) -> Fn(Acc, K, V) end, Init, M);
al_map_fold(_, _, _) -> erlang:error(badarg).

al_list_head_or(nil, D) -> D;
al_list_head_or([], D) -> D;
al_list_head_or([H | _], _) -> H;
al_list_head_or(_, _) -> erlang:error(badarg).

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

