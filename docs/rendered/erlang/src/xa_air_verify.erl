% [Alien pure view (erlang) | 126 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_v_check_facts_list/6, xa_air_v_check_fn_params/4, xa_air_v_check_fn_rets/4, xa_air_v_fact_set_eq_loop/2, xa_air_v_facts_eq_p/2, xa_air_v_check_entry_params_loop/6, xa_air_v_check_valtbl_entries/5, xa_air_v_check_edge_args/11, xa_air_v_all_val_params_p/1, xa_air_v_check_blkref/10, xa_air_v_check_op_list/10, xa_air_v_unique_alloc_op_p/1, xa_air_v_unique_alloc_rt_p/1, xa_air_v_fbip_rt_p/1, xa_air_v_reuse_attr_p/1, xa_air_v_unique_alloc_inst_p/3, xa_air_v_unique_def_ok_p/2, xa_air_v_check_unique_const_valtbl_blks/5, xa_air_v_check_unique_const_valtbl/4, xa_air_v_mem_op_p/1, xa_air_v_mem_operands/1, xa_air_v_offset_window/3, xa_air_v_check_const_offset/8, xa_air_v_tc_slot_name/1, xa_air_v_check_tc_idx/10, xa_air_v_ptr_mem_load_op_p/1, xa_air_v_ptr_mem_store_op_p/1, xa_air_v_last_arg/1, xa_air_v_any_ptr_dst_p/1, xa_air_v_check_ptr_mem/9, xa_air_v_check_tc_op/9, xa_air_v_atomic_ord_bad_p/2, xa_air_v_atomic_off_op/2, xa_air_v_atomic_needs_ord_p/1, xa_air_v_val_tag_num/3, xa_air_v_explicit_ord/3, xa_air_v_io_fence_ord/2, xa_air_v_ord_attr_count/1, xa_air_v_check_atomic/10, xa_air_v_check_all_args_type/8, xa_air_v_check_all_args_raw_int/7, xa_air_v_check_all_args_int_or_ptr/7, xa_air_v_check_call_sig_args/10, xa_air_v_check_call_sig_rets/9, xa_air_v_check_type_lists_match/9, xa_air_v_check_all_args_i64_or_ptr/7, xa_air_v_known_sys_p/1, xa_air_v_op_immutable_p/3, xa_air_v_typing_mem_op_p/1, xa_air_v_check_inst_typing_mem/9, xa_air_v_typing_conv_op_p/1, xa_air_v_check_inst_typing_conv/9, xa_air_v_typing_cmp_op_p/1, xa_air_v_check_inst_typing_cmp/9, xa_air_v_typing_h_op_p/1, xa_air_v_check_inst_typing_h/9, xa_air_v_typing_vec_a_op_p/1, xa_air_v_check_inst_typing_vec_a/9, xa_air_v_typing_vec_b_op_p/1, xa_air_v_check_inst_typing_vec_b/9, xa_air_v_typing_misc_op_p/1, xa_air_v_check_inst_typing_misc/9, xa_air_v_typing_sys_op_p/1, xa_air_v_check_inst_typing_sys/9, xa_air_v_uniform_dsts_p/2, xa_air_v_operands_typed_p/4, xa_air_v_boxed_clo_target_p/2, xa_air_v_struct_field_type/1, xa_air_v_struct_typing_p/5, xa_air_v_extra_typing_p/6, xa_air_v_extra_typing_op_p/1, xa_air_v_check_inst_typing/9, xa_air_v_check_ext_args/9, xa_air_v_check_ext_call/8, xa_air_v_check_inst_types_call_ext_hook/8, xa_air_v_params_feat_mask/3, xa_air_v_reg_check_blk_params/8, xa_air_v_reg_check_dsts/10, xa_air_v_check_unique_const_dsts/6, xa_air_v_check_unique_nonalloc_dsts/7, xa_air_v_check_insts_struct/16, xa_air_v_all_val_types_p/1, xa_air_v_ret_guard_kind_valid_p/1, xa_air_v_rt_returns_val_p/2, xa_air_v_check_tailcall_rg/8, xa_air_v_check_tailcall_rets/8, xa_air_v_check_tailcall_direct/11, xa_air_v_rt_tagged_val_name_p/1, xa_air_v_tailcall_val_ret_msg/2, xa_air_v_check_tailcall_term/10, xa_air_v_check_term_struct/11, xa_air_v_check_blks_struct/14, xa_air_v_caps_to_mask/6, xa_air_v_check_req_cap_list/7, xa_air_v_check_cap_allowed/7, xa_air_v_check_attr_caps/8, xa_air_v_eff_add/5, xa_air_v_eff_insts/5, xa_air_v_eff_blks/5, xa_air_v_check_op_caps_eff/11, xa_air_v_caps_eff_insts/10, xa_air_v_caps_eff_blks/9, xa_air_v_has_back_edge_succs/3, xa_air_v_has_back_edge_p/3, xa_air_v_check_caps_and_effects/8, xa_air_v_verify_fn_opts/5, xa_air_v_verify_fn_opts2/6, xa_air_verify_fn/3, xa_air_v_build_data_map_opts/4, xa_air_v_build_data_map/3, xa_air_v_build_fn_map/3, xa_air_v_reserved_entry_lbl_p/1, xa_air_v_check_entry_names_loop/5, xa_air_v_check_fn_entry_aliases/5, xa_air_v_check_all_entry_aliases/4, xa_air_v_verify_funcs_loop/6, xa_air_verify_mod_opts/2, xa_air_verify_mod_ext_opts/3, xa_air_verify_mod/1, xa_air_verify_str/1, xa_air_verify_str_priv/1, xa_air_opt_r12_unbox_fix_sel_text/1, xa_air_r7m_dead_ptw_text/1]).

%% Validates every refinement fact in a list against xa-air-fact-valid-p, recording verifier errors.
xa_air_v_check_facts_list(Facts, FnName, BlkName, Src, Ctx, Errs) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> Errs;
        false ->
            F = al_car(Facts),
            case al_truthy(xa_air_fact_valid_p(F)) of
                true -> xa_air_v_check_facts_list(al_cdr(Facts), FnName, BlkName, Src, Ctx, Errs);
                false ->
                    xa_air_v_check_facts_list(
                        al_cdr(Facts),
                        FnName,
                        BlkName,
                        Src,
                        Ctx,
                        xa_air_v_push_err(Errs, FnName, BlkName, Src, xa_cat4("Invalid fact ", format_sexp(F), " on ", Ctx))
                    )
            end
    end.

%% Validates function parameter uniqueness, types, and facts, rejecting imported young or unique facts.
xa_air_v_check_fn_params(Params, Seen, FnName, Errs) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Errs;
        false ->
            P = al_car(Params),
            Nm = xa_air_v_param_name(P),
            Ty = xa_air_v_param_type(P),
            Facts = xa_air_v_param_facts(P),
            E0 = case (not al_truthy(xa_sb_has_p(Nm, Seen))) of
                true -> Errs;
                false -> xa_air_v_push_err(Errs, FnName, nil, nil, ("Duplicate function param " ++ al_str(Nm)))
            end,
            E1 = case al_truthy(xa_air_type_valid_p(Ty)) of
                true -> E0;
                false ->
                    xa_air_v_push_err(
                        E0,
                        FnName,
                        nil,
                        nil,
                        xa_cat4("Invalid type on function param ", al_str(Nm), ": ", format_sexp(Ty))
                    )
            end,
            E2 = xa_air_v_check_facts_list(Facts, FnName, nil, nil, ("function param " ++ al_str(Nm)), E1),
            E3 = case al_truthy(xa_air_v_has_fact_p(Facts, "young")) of
                true ->
                    xa_air_v_push_err(
                        E2,
                        FnName,
                        nil,
                        nil,
                        ("Function param " ++ (al_str(Nm) ++ " cannot carry imported young fact"))
                    );
                false -> E2
            end,
            E4 = case al_truthy(xa_air_v_has_fact_p(Facts, "unique")) of
                true ->
                    xa_air_v_push_err(
                        E3,
                        FnName,
                        nil,
                        nil,
                        ("Function param " ++ (al_str(Nm) ++ " cannot carry imported unique fact"))
                    );
                false -> E3
            end,
            xa_air_v_check_fn_params(al_cdr(Params), xa_sb_put(Nm, true, Seen), FnName, E4)
    end.

%% Validates that every declared return type in a function signature is a well-formed AIR type.
xa_air_v_check_fn_rets(Rets, Idx, FnName, Errs) ->
    case (Rets =:= nil orelse Rets =:= []) of
        true -> Errs;
        false ->
            Ty = al_car(Rets),
            E1 = case al_truthy(xa_air_type_valid_p(Ty)) of
                true -> Errs;
                false ->
                    xa_air_v_push_err(
                        Errs,
                        FnName,
                        nil,
                        nil,
                        xa_cat4("Invalid return type #", al_str(Idx), ": ", format_sexp(Ty))
                    )
            end,
            xa_air_v_check_fn_rets(al_cdr(Rets), al_wrap((Idx + 1)), FnName, E1)
    end.

%% Checks whether every refinement fact in the first list is structurally present in the second.
xa_air_v_fact_set_eq_loop(Fs, Other) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_v_in_list_p(al_car(Fs), Other)) of
            true -> xa_air_v_fact_set_eq_loop(al_cdr(Fs), Other);
            false -> nil
        end
    end.

%% Tests order-independent set equality between two refinement fact lists.
xa_air_v_facts_eq_p(F1, F2) ->
    case al_truthy(xa_air_v_fact_set_eq_loop(F1, F2)) of
        true ->
            xa_air_v_fact_set_eq_loop(F2, F1);
        false -> nil
    end.

%% Verifies that the entry block's parameters match the function signature in count, names, types, and facts.
xa_air_v_check_entry_params_loop(Fparams, Eparams, Idx, FnName, BlkName, Errs) ->
    case ((Fparams =:= nil orelse Fparams =:= []) andalso (Eparams =:= nil orelse Eparams =:= [])) of
        true -> Errs;
        false -> case ((Fparams =:= nil orelse Fparams =:= []) orelse (Eparams =:= nil orelse Eparams =:= [])) of
            true -> xa_air_v_push_err(
                Errs,
                FnName,
                BlkName,
                nil,
                "Entry block parameter count does not match function parameter count"
            );
            false -> Fp = al_car(Fparams),
            Ep = al_car(Eparams),
            Fnm = xa_air_v_param_name(Fp),
            Fty = xa_air_v_param_type(Fp),
            Ffacts = xa_air_v_param_facts(Fp),
            Enm = xa_air_v_param_name(Ep),
            Ety = xa_air_v_param_type(Ep),
            Efacts = xa_air_v_param_facts(Ep),
            E1 = case (Fnm =:= Enm) of
                true -> Errs;
                false ->
                    xa_air_v_push_err(
                        Errs,
                        FnName,
                        BlkName,
                        nil,
                        xa_cat4(
                            "Entry block param #",
                            al_str(Idx),
                            " name ",
                            xa_cat3(al_str(Enm), " does not match function param ", al_str(Fnm))
                        )
                    )
            end,
            E2 = case (al_truthy(xa_air_type_valid_p(Fty)) andalso
                al_truthy(xa_air_type_valid_p(Ety)) andalso
                al_truthy(xa_air_type_eq_p(Fty, Ety))) of
                true -> E1;
                false ->
                    xa_air_v_push_err(
                        E1,
                        FnName,
                        BlkName,
                        nil,
                        xa_cat4(
                            "Entry block param ",
                            al_str(Enm),
                            " type ",
                            xa_cat3(format_sexp(Ety), " does not match function param type ", format_sexp(Fty))
                        )
                    )
            end,
            E3 = case al_truthy(xa_air_v_facts_eq_p(Ffacts, Efacts)) of
                true -> E2;
                false ->
                    xa_air_v_push_err(
                        E2,
                        FnName,
                        BlkName,
                        nil,
                        ("Entry block param " ++ (al_str(Enm) ++ " facts do not match function param facts"))
                    )
            end,
            xa_air_v_check_entry_params_loop(
                al_cdr(Fparams),
                al_cdr(Eparams),
                al_wrap((Idx + 1)),
                FnName,
                BlkName,
                E3
            )
        end
    end.

%% Verifies that every valtbl entry has a valid type, valid facts, and a live defining site in the CFG.
xa_air_v_check_valtbl_entries(Vnames, Valtbl, SeenDefs, FnName, Errs) ->
    case (Vnames =:= nil orelse Vnames =:= []) of
        true -> Errs;
        false ->
            Vn = al_car(Vnames),
            E = xa_air_v_val_entry(Vn, Valtbl),
            case (E =:= nil orelse E =:= []) of
                true ->
                    xa_air_v_check_valtbl_entries(
                        al_cdr(Vnames),
                        Valtbl,
                        SeenDefs,
                        FnName,
                        xa_air_v_push_err(Errs, FnName, nil, nil, ("Missing valtbl entry for " ++ al_str(Vn)))
                    );
                false ->
                    Ty = al_nth(1, E),
                    Facts = al_nth(2, E),
                    E1 = case al_truthy(xa_air_type_valid_p(Ty)) of
                        true -> Errs;
                        false ->
                            xa_air_v_push_err(
                                Errs,
                                FnName,
                                nil,
                                nil,
                                xa_cat4("Invalid valtbl type for ", al_str(Vn), ": ", format_sexp(Ty))
                            )
                    end,
                    E2 = xa_air_v_check_facts_list(Facts, FnName, nil, nil, ("value " ++ al_str(Vn)), E1),
                    E3 = case (not al_truthy(xa_sb_has_p(Vn, SeenDefs))) of
                        true ->
                            xa_air_v_push_err(
                                E2,
                                FnName,
                                nil,
                                nil,
                                ("Orphan valtbl entry without defining site: " ++ al_str(Vn))
                            );
                        false -> E2
                    end,
                    xa_air_v_check_valtbl_entries(al_cdr(Vnames), Valtbl, SeenDefs, FnName, E3)
            end
    end.

%% Checks block-argument arity and type compatibility along a CFG edge into a target block.
xa_air_v_check_edge_args(ArgOps, Bparams, Idx, Bname, Blocks, Blkidx, Valtbl, FnName, BlkName, Src, Errs) ->
    case ((ArgOps =:= nil orelse ArgOps =:= []) andalso (Bparams =:= nil orelse Bparams =:= [])) of
        true -> Errs;
        false -> case ((ArgOps =:= nil orelse ArgOps =:= []) orelse (Bparams =:= nil orelse Bparams =:= [])) of
            true -> xa_air_v_push_err(
                Errs,
                FnName,
                BlkName,
                Src,
                xa_cat4(
                    "Block-param arity mismatch on edge to block ",
                    al_str(Bname),
                    xa_cat3(" (got ", al_str(al_wrap((Idx + xa_list_len(ArgOps)))), ", expected "),
                    (al_str(al_wrap((Idx + xa_list_len(Bparams)))) ++ ")")
                )
            );
            false -> Aop = al_car(ArgOps),
            Bp = al_car(Bparams),
            Pty = xa_air_v_param_type(Bp),
            Aty = xa_air_v_op_type(Aop, Valtbl),
            E1 = case ((Aty =:= nil orelse Aty =:= []) orelse
                (Pty =:= nil orelse Pty =:= []) orelse
                (not al_truthy(xa_air_type_valid_p(Pty))) orelse
                al_truthy(xa_air_type_eq_p(Aty, Pty))) of
                true ->
                    case ((Aty =:= nil orelse Aty =:= []) andalso (not (xa_air_v_op_tag(Aop) =:= var))) of
                        true ->
                            xa_air_v_push_err(
                                Errs,
                                FnName,
                                BlkName,
                                Src,
                                xa_cat4(
                                    "Invalid operand on edge to ",
                                    al_str(Bname),
                                    (" param " ++ al_str(xa_air_v_param_name(Bp))),
                                    (" for expected type " ++ format_sexp(Pty))
                                )
                            );
                        false -> Errs
                    end;
                false ->
                    xa_air_v_push_err(
                        Errs,
                        FnName,
                        BlkName,
                        Src,
                        xa_cat4(
                            "Block-param type mismatch on edge to ",
                            al_str(Bname),
                            xa_cat3(" param ", al_str(xa_air_v_param_name(Bp)), ": expected "),
                            xa_cat3(format_sexp(Pty), ", got ", format_sexp(Aty))
                        )
                    )
            end,
            xa_air_v_check_edge_args(
                al_cdr(ArgOps),
                al_cdr(Bparams),
                al_wrap((Idx + 1)),
                Bname,
                Blocks,
                Blkidx,
                Valtbl,
                FnName,
                BlkName,
                Src,
                E1
            )
        end
    end.

%% Tests whether every parameter of a block has type val (required for omitted-arg catch handlers).
xa_air_v_all_val_params_p(Bparams) ->
    case (Bparams =:= nil orelse Bparams =:= []) of
        true -> true;
        false -> case (xa_air_v_param_type(al_car(Bparams)) =:= "val") of
            true -> xa_air_v_all_val_params_p(al_cdr(Bparams));
            false -> nil
        end
    end.

%% Verifies that a block reference names an existing block and satisfies handler or normal edge-arg rules.
xa_air_v_check_blkref(Bname, ArgOps, Blocks, Blkidx, Valtbl, FnName, BlkName, Src, AllowHandlerOmitP, Errs) ->
    Tid = xa_sb_get_val(Bname, Blkidx),
    case (Tid =:= nil orelse Tid =:= []) of
        true -> xa_air_v_push_err(Errs, FnName, BlkName, Src, ("Unknown target block " ++ al_str(Bname)));
        false ->
            Tblk = xa_air_v_blk_at(Blocks, Tid),
            Bparams = xa_air_blk_params(Tblk),
            IsHnd = xa_air_v_has_attr_p(xa_air_blk_attrs(Tblk), "handler"),
            case al_truthy(AllowHandlerOmitP) of
                true ->
                    case (not al_truthy(IsHnd)) of
                        true -> xa_air_v_push_err(
                            Errs,
                            FnName,
                            BlkName,
                            Src,
                            ("h.catch.enter target block must carry (attrs handler): " ++ al_str(Bname))
                        );
                        false -> case ((ArgOps =:= nil orelse ArgOps =:= []) andalso al_truthy(xa_air_v_all_val_params_p(Bparams))) of
                            true -> Errs;
                            false -> xa_air_v_check_edge_args(
                                ArgOps,
                                Bparams,
                                0,
                                Bname,
                                Blocks,
                                Blkidx,
                                Valtbl,
                                FnName,
                                BlkName,
                                Src,
                                Errs
                            )
                        end
                    end;
                false ->
                    xa_air_v_check_edge_args(
                        ArgOps,
                        Bparams,
                        0,
                        Bname,
                        Blocks,
                        Blkidx,
                        Valtbl,
                        FnName,
                        BlkName,
                        Src,
                        Errs
                    )
            end
    end.

%% Recursively validates all operands in an instruction or terminator (vars, types, facts, data, block refs).
xa_air_v_check_op_list(Ops, Blocks, Blkidx, Valtbl, DataMap, FnName, BlkName, Src, AllowHandlerOmitP, Errs) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Errs;
        false ->
            Op = al_car(Ops),
            Tag = xa_air_v_op_tag(Op),
            case (Tag =:= var) of
                true -> Vn = xa_air_v_op_arg1(Op),
                case (not al_truthy(xa_sb_has_p(Vn, Valtbl))) of
                    true ->
                        xa_air_v_check_op_list(
                            al_cdr(Ops),
                            Blocks,
                            Blkidx,
                            Valtbl,
                            DataMap,
                            FnName,
                            BlkName,
                            Src,
                            AllowHandlerOmitP,
                            xa_air_v_push_err(Errs, FnName, BlkName, Src, ("Undefined variable " ++ al_str(Vn)))
                        );
                    false ->
                        xa_air_v_check_op_list(
                            al_cdr(Ops),
                            Blocks,
                            Blkidx,
                            Valtbl,
                            DataMap,
                            FnName,
                            BlkName,
                            Src,
                            AllowHandlerOmitP,
                            Errs
                        )
                end;
                false -> case (Tag =:= 'imm-type') of
                    true -> Ty = xa_air_v_op_arg1(Op),
                    case al_null(xa_air_type_valid_p(Ty)) of
                        true ->
                            xa_air_v_check_op_list(
                                al_cdr(Ops),
                                Blocks,
                                Blkidx,
                                Valtbl,
                                DataMap,
                                FnName,
                                BlkName,
                                Src,
                                AllowHandlerOmitP,
                                xa_air_v_push_err(Errs, FnName, BlkName, Src, ("Invalid imm-type " ++ format_sexp(Ty)))
                            );
                        false ->
                            xa_air_v_check_op_list(
                                al_cdr(Ops),
                                Blocks,
                                Blkidx,
                                Valtbl,
                                DataMap,
                                FnName,
                                BlkName,
                                Src,
                                AllowHandlerOmitP,
                                Errs
                            )
                    end;
                    false -> case (Tag =:= 'imm-fact') of
                        true -> F = xa_air_v_op_arg1(Op),
                        case al_null(xa_air_fact_valid_p(F)) of
                            true ->
                                xa_air_v_check_op_list(
                                    al_cdr(Ops),
                                    Blocks,
                                    Blkidx,
                                    Valtbl,
                                    DataMap,
                                    FnName,
                                    BlkName,
                                    Src,
                                    AllowHandlerOmitP,
                                    xa_air_v_push_err(Errs, FnName, BlkName, Src, ("Invalid imm-fact " ++ format_sexp(F)))
                                );
                            false ->
                                xa_air_v_check_op_list(
                                    al_cdr(Ops),
                                    Blocks,
                                    Blkidx,
                                    Valtbl,
                                    DataMap,
                                    FnName,
                                    BlkName,
                                    Src,
                                    AllowHandlerOmitP,
                                    Errs
                                )
                        end;
                        false -> case (Tag =:= 'imm-data') of
                            true -> Lbl = al_str(xa_air_v_op_arg1(Op)),
                            case (not al_truthy(xa_sb_has_p(Lbl, DataMap))) of
                                true ->
                                    xa_air_v_check_op_list(
                                        al_cdr(Ops),
                                        Blocks,
                                        Blkidx,
                                        Valtbl,
                                        DataMap,
                                        FnName,
                                        BlkName,
                                        Src,
                                        AllowHandlerOmitP,
                                        xa_air_v_push_err(Errs, FnName, BlkName, Src, ("Unknown data label " ++ Lbl))
                                    );
                                false ->
                                    xa_air_v_check_op_list(
                                        al_cdr(Ops),
                                        Blocks,
                                        Blkidx,
                                        Valtbl,
                                        DataMap,
                                        FnName,
                                        BlkName,
                                        Src,
                                        AllowHandlerOmitP,
                                        Errs
                                    )
                            end;
                            false -> case (Tag =:= 'blk-ref') of
                                true -> Bname = xa_air_v_op_arg1(Op),
                                ArgOps = xa_air_v_op_arg2(Op),
                                E1 = xa_air_v_check_blkref(
                                    Bname,
                                    ArgOps,
                                    Blocks,
                                    Blkidx,
                                    Valtbl,
                                    FnName,
                                    BlkName,
                                    Src,
                                    AllowHandlerOmitP,
                                    Errs
                                ),
                                xa_air_v_check_op_list(
                                    xa_append_fast(ArgOps, al_cdr(Ops)),
                                    Blocks,
                                    Blkidx,
                                    Valtbl,
                                    DataMap,
                                    FnName,
                                    BlkName,
                                    Src,
                                    nil,
                                    E1
                                );
                                false -> case (Tag =:= 'sw-arm') of
                                    true -> Bref = xa_air_v_op_arg2(Op),
                                    case (xa_air_v_op_tag(Bref) =:= 'blk-ref') of
                                        true ->
                                            Bname_1 = xa_air_v_op_arg1(Bref),
                                            ArgOps_1 = xa_air_v_op_arg2(Bref),
                                            E1_1 = xa_air_v_check_blkref(Bname_1, ArgOps_1, Blocks, Blkidx, Valtbl, FnName, BlkName, Src, nil, Errs),
                                            xa_air_v_check_op_list(
                                                xa_append_fast(ArgOps_1, al_cdr(Ops)),
                                                Blocks,
                                                Blkidx,
                                                Valtbl,
                                                DataMap,
                                                FnName,
                                                BlkName,
                                                Src,
                                                nil,
                                                E1_1
                                            );
                                        false ->
                                            xa_air_v_check_op_list(
                                                al_cdr(Ops),
                                                Blocks,
                                                Blkidx,
                                                Valtbl,
                                                DataMap,
                                                FnName,
                                                BlkName,
                                                Src,
                                                nil,
                                                xa_air_v_push_err(Errs, FnName, BlkName, Src, "Invalid sw-arm target (expected blk-ref)")
                                            )
                                    end;
                                    false -> xa_air_v_check_op_list(
                                        al_cdr(Ops),
                                        Blocks,
                                        Blkidx,
                                        Valtbl,
                                        DataMap,
                                        FnName,
                                        BlkName,
                                        Src,
                                        AllowHandlerOmitP,
                                        Errs
                                    )
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Lists AIR opcodes that allocate or tag fresh storage eligible to introduce a unique fact.
xa_air_v_unique_alloc_op_p(Opstr) ->
    ((Opstr =:= "h.cons") orelse
        (Opstr =:= "h.vec.new") orelse
        (Opstr =:= "h.vec.set") orelse
        (Opstr =:= "h.vec.set.reuse") orelse
        (Opstr =:= "h.map.put") orelse
        (Opstr =:= "h.map.put.reuse") orelse
        (Opstr =:= "h.rev.reuse") orelse
        (Opstr =:= "h.str.cat") orelse
        (Opstr =:= "h.struct.new") orelse
        (Opstr =:= "h.clo.new") orelse
        (Opstr =:= "h.f64.box") orelse
        (Opstr =:= "l.alloc") orelse
        (Opstr =:= "l.alloc.fill") orelse
        (Opstr =:= "l.tag")).

%% Fresh-allocating runtime calls (results never alias an input)
xa_air_v_unique_alloc_rt_p(Cname) ->
    ((Cname =:= "rt_b_map_put") orelse
        (Cname =:= "rt_b_vec_set") orelse
        (Cname =:= "rt_b_vec") orelse
        (Cname =:= "rt_b_vec_make") orelse
        (Cname =:= "rt_b_vecx_append") orelse
        (Cname =:= "rt_b_vecx_push") orelse
        (Cname =:= "rt_b_vecx_sub") orelse
        (Cname =:= "rt_b_vecx_take") orelse
        (Cname =:= "rt_b_vecx_drop") orelse
        (Cname =:= "rt_b_vecx_tail") orelse
        (Cname =:= "rt_b_list_to_vec") orelse
        (Cname =:= "rt_b_f64_vec_make") orelse
        (Cname =:= "rt_str_append2") orelse
        (Cname =:= "rt_b_string_append") orelse
        (Cname =:= "rt_f64_box")).

%% In-place FBIP runtime calls: may only produce unique when marked consuming (reuse)
xa_air_v_fbip_rt_p(Cname) ->
    ((Cname =:= "rt_fbip_map_put") orelse
        (Cname =:= "rt_fbip_vec_set") orelse
        (Cname =:= "rt_fbip_reverse")).

%% Tests whether an instruction's attributes mark it as in-place consuming via (reuse t) or reuse.
xa_air_v_reuse_attr_p(Attrs) ->
    Rattr = xa_air_v_get_attr(Attrs, "reuse"),
    case ((not (Rattr =:= nil orelse Rattr =:= [])) andalso (not al_null(al_cdr(Rattr)))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_v_in_list_p("reuse", Attrs) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_air_v_in_list_p(reuse, Attrs)
            end
    end.

%% Checks whether an instruction (AIR op or fresh/FBIP call.rt) may legally produce a unique result.
xa_air_v_unique_alloc_inst_p(Opstr, Args, Attrs) ->
    case xa_air_v_unique_alloc_op_p(Opstr) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Opstr =:= "call.rt") of
                true ->
                    begin
                        Cn = xa_air_v_callee_name(Args),
                        case is_list(Cn) of
                            true ->
                                case xa_air_v_unique_alloc_rt_p(Cn) of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        case al_truthy(xa_air_v_fbip_rt_p(Cn)) of true -> xa_air_v_reuse_attr_p(Attrs); false -> nil end
                                end;
                            false -> nil
                        end
                    end;
                false -> nil
            end
    end.

%% Verifies that the defining site of a unique-annotated SSA value is a legal fresh or consuming allocation.
xa_air_v_unique_def_ok_p(E, Blocks) ->
    DefOp = al_str(al_nth(5, E)),
    case al_truthy(xa_air_v_unique_alloc_op_p(DefOp)) of
        true -> true;
        false -> case ((DefOp =:= "call.rt") andalso (not (Blocks =:= nil orelse Blocks =:= []))) of
            true -> B = al_nth(3, E),
            I = al_nth(4, E),
            case ((B >= 0) andalso (B < xa_air_v_nblks(Blocks))) of
                true ->
                    Insts = xa_air_blk_insts(xa_air_v_blk_at(Blocks, B)),
                    case ((I >= 0) andalso (I < xa_air_v_ninsts(Insts))) of
                        true ->
                            Ins = xa_air_v_inst_at(Insts, I),
                            xa_air_v_unique_alloc_inst_p(DefOp, xa_air_inst_args(Ins), xa_air_inst_attrs(Ins));
                        false -> nil
                    end;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Audits valtbl entries to reject illegal unique facts on constants, entry params, h.refine, or non-alloc ops.
xa_air_v_check_unique_const_valtbl_blks(Vnames, Valtbl, Blocks, FnName, Errs) ->
    case (Vnames =:= nil orelse Vnames =:= []) of
        true -> Errs;
        false ->
            Vn = al_car(Vnames),
            E = xa_air_v_val_entry(Vn, Valtbl),
            case (E =:= nil orelse E =:= []) of
                true -> xa_air_v_check_unique_const_valtbl_blks(al_cdr(Vnames), Valtbl, Blocks, FnName, Errs);
                false ->
                    Facts = al_nth(2, E),
                    DefOp = al_str(al_nth(5, E)),
                    case al_truthy(xa_air_v_has_fact_p(Facts, "unique")) of
                        true ->
                            case ((DefOp =:= "h.const") orelse (DefOp =:= "imm-data") orelse (DefOp =:= "h.refine")) of
                                true -> xa_air_v_check_unique_const_valtbl_blks(
                                    al_cdr(Vnames),
                                    Valtbl,
                                    Blocks,
                                    FnName,
                                    xa_air_v_push_err(
                                        Errs,
                                        FnName,
                                        nil,
                                        nil,
                                        xa_cat3("Illegal unique fact on ", DefOp, (" value " ++ al_str(Vn)))
                                    )
                                );
                                false -> case (DefOp =:= "param") of
                                    true -> case (al_nth(3, E) =< 0) of
                                        true ->
                                            xa_air_v_check_unique_const_valtbl_blks(
                                                al_cdr(Vnames),
                                                Valtbl,
                                                Blocks,
                                                FnName,
                                                xa_air_v_push_err(Errs, FnName, nil, nil, ("Illegal unique fact on param value " ++ al_str(Vn)))
                                            );
                                        false -> xa_air_v_check_unique_const_valtbl_blks(al_cdr(Vnames), Valtbl, Blocks, FnName, Errs)
                                    end;
                                    false -> case (not al_truthy(xa_air_v_unique_def_ok_p(E, Blocks))) of
                                        true -> xa_air_v_check_unique_const_valtbl_blks(
                                            al_cdr(Vnames),
                                            Valtbl,
                                            Blocks,
                                            FnName,
                                            xa_air_v_push_err(
                                                Errs,
                                                FnName,
                                                nil,
                                                nil,
                                                xa_cat3("Illegal unique fact on non-allocating op ", DefOp, (" value " ++ al_str(Vn)))
                                            )
                                        );
                                        false -> xa_air_v_check_unique_const_valtbl_blks(al_cdr(Vnames), Valtbl, Blocks, FnName, Errs)
                                    end
                                end
                            end;
                        false -> xa_air_v_check_unique_const_valtbl_blks(al_cdr(Vnames), Valtbl, Blocks, FnName, Errs)
                    end
            end
    end.

%% Convenience wrapper invoking xa-air-v-check-unique-const-valtbl-blks without block lookup.
xa_air_v_check_unique_const_valtbl(Vnames, Valtbl, FnName, Errs) ->
    xa_air_v_check_unique_const_valtbl_blks(Vnames, Valtbl, nil, FnName, Errs).

%% Identifies fixed-offset AIR-L memory and atomic instructions subject to constant-offset bounds checking.
xa_air_v_mem_op_p(Opstr) ->
    ((Opstr =:= "l.load") orelse
        (Opstr =:= "l.load.imm") orelse
        (Opstr =:= "l.load.vol") orelse
        (Opstr =:= "l.store") orelse
        (Opstr =:= "l.store.vol") orelse
        (Opstr =:= "l.store.wb") orelse
        (Opstr =:= "v.load") orelse
        (Opstr =:= "v.store") orelse
        (Opstr =:= "l.load.acq") orelse
        (Opstr =:= "l.load.sc") orelse
        (Opstr =:= "l.store.rel") orelse
        (Opstr =:= "l.store.sc") orelse
        (Opstr =:= "l.cas") orelse
        (Opstr =:= "l.xchg") orelse
        (Opstr =:= "l.xadd")).

%% Normalizes memory instruction operands into (imm-type base offset val) with or without a leading type.
xa_air_v_mem_operands(Args) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> [nil, nil, nil, nil];
        false -> case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type') of
            true -> [
                xa_air_v_op_arg1(al_car(Args)),
                case al_pairp(al_cdr(Args)) of
                    true -> al_nth(1, Args);
                    false -> nil
                end,
                case al_pairp(al_cdr(al_cdr(Args))) of
                    true -> al_nth(2, Args);
                    false -> nil
                end,
                case al_pairp(al_cdr(al_cdr(al_cdr(Args)))) of
                    true -> al_nth(3, Args);
                    false -> nil
                end
            ];
            false -> [
                nil,
                al_car(Args),
                case al_pairp(al_cdr(Args)) of
                    true -> al_nth(1, Args);
                    false -> nil
                end,
                case al_pairp(al_cdr(al_cdr(Args))) of
                    true -> al_nth(2, Args);
                    false -> nil
                end
            ]
        end
    end.

%% Resolves the heap-layout window governing a constant-offset access on a val base: the nearest `kind`
%% refinement, or only the header word of a tag-N object when a `tag` refinement contradicts that kind. Facts that
%% disagree describe a path no value takes, and the one access the compiler emits there is a union member guard
%% reading the header of a tag-5 object it statically knows as a string, so every other offset fails closed and a
%% contradicting non-pointer tag (0 or 7) admits none. Returns `(name tag min-off max-off var-size-p)`, or nil when
%% no layout is known.
xa_air_v_offset_window(Bname, Valtbl, Blocks) ->
    Kf = xa_air_v_chain_get_fact_loop(Bname, "kind", Valtbl, Blocks, #{}, 0),
    case (Kf =:= nil orelse Kf =:= []) of
        true -> nil;
        false ->
            Kname = al_cdr(Kf),
            Kinfo = xa_air_kind_info(Kname),
            case (Kinfo =:= nil orelse Kinfo =:= []) of
                true -> nil;
                false ->
                    Tf = xa_air_v_chain_get_fact_loop(Bname, "tag", Valtbl, Blocks, #{}, 0),
                    Tg = case (Tf =:= nil orelse Tf =:= []) of
                        true -> nil;
                        false -> al_cdr(Tf)
                    end,
                    case ((not is_number(Tg)) orelse (Tg == al_nth(1, Kinfo))) of
                        true -> [Kname, al_nth(1, Kinfo), al_nth(2, Kinfo), al_nth(3, Kinfo), al_nth(4, Kinfo)];
                        false -> case ((Tg >= 1) andalso (Tg =< 6)) of
                            true -> [(Kname ++ (" refined to tag " ++ al_str(Tg))), Tg, (0 - Tg), (0 - Tg), nil];
                            false -> [(Kname ++ (" refined to non-pointer tag " ++ al_str(Tg))), Tg, 0, -8, nil]
                        end
                    end
            end
    end.

%% Verifies constant byte offsets against known heap object kind bounds (min-off..max-off) and access width.
xa_air_v_check_const_offset(Opstr, Args, Valtbl, Blocks, FnName, BlkName, Src, Errs) ->
    case al_null(xa_air_v_mem_op_p(Opstr)) of
        true -> Errs;
        false ->
            Mops = xa_air_v_mem_operands(Args),
            Mty = al_nth(0, Mops),
            BaseOp = al_nth(1, Mops),
            OffOp = al_nth(2, Mops),
            case ((xa_air_v_op_tag(BaseOp) =:= var) andalso (xa_air_v_op_tag(OffOp) =:= 'imm-i')) of
                true ->
                    Bname = xa_air_v_op_arg1(BaseOp),
                    Bty = xa_air_v_val_type(Bname, Valtbl),
                    Off = xa_air_v_op_arg1(OffOp),
                    Win = xa_air_v_offset_window(Bname, Valtbl, Blocks),
                    case (Win =:= nil orelse Win =:= []) of
                        true -> Errs;
                        false ->
                            Kname = al_nth(0, Win),
                            Tag = al_nth(1, Win),
                            MinOff = al_nth(2, Win),
                            MaxOff = al_nth(3, Win),
                            VarP = al_nth(4, Win),
                            Tb = case (Mty =:= nil orelse Mty =:= []) of
                                true -> 8;
                                false -> xa_air_type_bytes(Mty)
                            end,
                            W = case (Tb > 0) of
                                true -> Tb;
                                false -> 8
                            end,
                            Lo = case al_truthy(xa_air_v_type_is_p(Bty, "ptr")) of
                                true -> (MinOff + Tag);
                                false -> MinOff
                            end,
                            HiEnd = case al_truthy(xa_air_v_type_is_p(Bty, "ptr")) of
                                true -> ((MaxOff + Tag) + 8);
                                false -> (MaxOff + 8)
                            end,
                            case ((Off < Lo) orelse ((VarP =:= nil orelse VarP =:= []) andalso ((Off + W) > HiEnd))) of
                                true ->
                                    xa_air_v_push_err(
                                        Errs,
                                        FnName,
                                        BlkName,
                                        Src,
                                        xa_cat5(
                                            "Constant offset ",
                                            al_str(Off),
                                            " (width ",
                                            al_str(W),
                                            xa_cat5(
                                                ") out of bounds for kind ",
                                                al_str(Kname),
                                                " [",
                                                al_str(Lo),
                                                (".." ++ (al_str((HiEnd - W)) ++ "]"))
                                            )
                                        )
                                    );
                                false -> Errs
                            end
                    end;
                false -> Errs
            end
    end.

%% Extracts the thread-context slot name string from a symbol, string, or kind immediate operand.
xa_air_v_tc_slot_name(SlotOp) ->
    Stag = xa_air_v_op_tag(SlotOp),
    case ((Stag =:= 'imm-sym') orelse (Stag =:= 'imm-str') orelse (Stag =:= 'imm-kind')) of
        true -> al_str(xa_air_v_op_arg1(SlotOp));
        false -> case (is_list(SlotOp) orelse is_atom(SlotOp)) of
            true -> al_str(SlotOp);
            false -> nil
        end
    end.

%% Validates an indexed TC slot access (i64 index, array-sized slot, bounds check, privileged dynamic index).
xa_air_v_check_tc_idx(IdxOp, Opstr, Sname, Qwords, PrivP, Valtbl, FnName, BlkName, Src, Errs) ->
    Ity = xa_air_v_op_type(IdxOp, Valtbl),
    E0 = case al_truthy(xa_air_v_type_is_p(Ity, "i64")) of
        true -> Errs;
        false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, (Opstr ++ " index must have type i64"))
    end,
    case (Qwords =:= 1) of
        true -> xa_air_v_push_err(
            E0,
            FnName,
            BlkName,
            Src,
            (Opstr ++ (" indexed form not allowed on scalar slot " ++ Sname))
        );
        false -> case (xa_air_v_op_tag(IdxOp) =:= 'imm-i') of
            true -> K = xa_air_v_op_arg1(IdxOp),
            case ((K < 0) orelse (K >= Qwords)) of
                true ->
                    xa_air_v_push_err(
                        E0,
                        FnName,
                        BlkName,
                        Src,
                        xa_cat4(Opstr, " index out of bounds for TC slot ", Sname, (": " ++ al_str(K)))
                    );
                false -> E0
            end;
            false -> case (PrivP =:= nil orelse PrivP =:= []) of
                true -> xa_air_v_push_err(
                    E0,
                    FnName,
                    BlkName,
                    Src,
                    (Opstr ++ " dynamic TC index requires privileged module")
                );
                false -> E0
            end
        end
    end.

%% Loads that copy a memory word into their destination (plain, indexed, ordered, TC, and atomic old-value reads).
xa_air_v_ptr_mem_load_op_p(Opstr) ->
    ((Opstr =:= "l.load") orelse
        (Opstr =:= "l.load.imm") orelse
        (Opstr =:= "l.load.vol") orelse
        (Opstr =:= "l.load.acq") orelse
        (Opstr =:= "l.load.sc") orelse
        (Opstr =:= "l.loadx") orelse
        (Opstr =:= "l.tc.load") orelse
        (Opstr =:= "l.cas") orelse
        (Opstr =:= "l.xchg") orelse
        (Opstr =:= "l.xadd")).

%% Stores and atomics whose last operand is the word written to memory (plain, indexed, ordered, and TC stores).
xa_air_v_ptr_mem_store_op_p(Opstr) ->
    ((Opstr =:= "l.store") orelse
        (Opstr =:= "l.store.vol") orelse
        (Opstr =:= "l.storex") orelse
        (Opstr =:= "l.store.rel") orelse
        (Opstr =:= "l.store.sc") orelse
        (Opstr =:= "l.tc.store") orelse
        (Opstr =:= "l.cas") orelse
        (Opstr =:= "l.xchg") orelse
        (Opstr =:= "l.xadd")).

%% Returns the last operand of an operand list (the value a store or atomic writes), or nil when empty.
xa_air_v_last_arg(Args) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> nil;
        false -> case al_null(al_cdr(Args)) of
            true -> al_car(Args);
            false -> xa_air_v_last_arg(al_cdr(Args))
        end
    end.

%% True when any instruction destination is declared with type `ptr`.
xa_air_v_any_ptr_dst_p(Dsts) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(al_car(Dsts)), "ptr")) of
            true -> true;
            false -> xa_air_v_any_ptr_dst_p(al_cdr(Dsts))
        end
    end.

%% Rejects a raw `ptr` moved through memory (a `(type ptr)` access, a ptr loaded into a dst, or a ptr operand stored)
%% outside privileged modules: Rule P1 sees only SSA values there (mirrors alien-ir-verify; lowering never emits one).
xa_air_v_check_ptr_mem(Opstr, Args, Dsts, Valtbl, PrivP, FnName, BlkName, Src, Errs) ->
    case (al_truthy(PrivP) orelse
        (not (al_truthy(xa_air_v_ptr_mem_load_op_p(Opstr)) orelse
            al_truthy(xa_air_v_ptr_mem_store_op_p(Opstr))))) of
        true -> Errs;
        false ->
            Mty = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')) of
                true -> xa_air_v_op_arg1(al_car(Args));
                false -> nil
            end,
            LdPtr = case al_truthy(xa_air_v_ptr_mem_load_op_p(Opstr)) of
                true ->
                    xa_air_v_any_ptr_dst_p(Dsts);
                false -> nil
            end,
            StPtr = case al_truthy(xa_air_v_ptr_mem_store_op_p(Opstr)) of
                true ->
                    xa_air_v_type_is_p(xa_air_v_op_type(xa_air_v_last_arg(Args), Valtbl), "ptr");
                false -> nil
            end,
            case (al_truthy(xa_air_v_type_is_p(Mty, "ptr")) orelse al_truthy(LdPtr) orelse al_truthy(StPtr)) of
                true ->
                    xa_air_v_push_err(
                        Errs,
                        FnName,
                        BlkName,
                        Src,
                        (Opstr ++ " moves a raw ptr through memory, which requires a privileged module (Rule P1 cannot track it)")
                    );
                false -> Errs
            end
    end.

%% Verifies l.tc.load/l.tc.store slot existence, privilege level, GC-scanned val typing, and index bounds.
%% Sandboxed builtin fast paths may read the sandbox mode, but only privileged code can write it.
xa_air_v_check_tc_op(Opstr, Args, Dsts, Valtbl, PrivP, FnName, BlkName, Src, Errs) ->
    case (not ((Opstr =:= "l.tc.load") orelse (Opstr =:= "l.tc.store"))) of
        true -> Errs;
        false ->
            HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
            Mty = case al_truthy(HasTy) of
                true -> xa_air_v_op_arg1(al_car(Args));
                false -> nil
            end,
            Rem = case al_truthy(HasTy) of
                true -> al_cdr(Args);
                false -> Args
            end,
            SlotOp = case (is_list(Rem) andalso Rem =/= []) of
                true -> al_car(Rem);
                false -> nil
            end,
            Sname = xa_air_v_tc_slot_name(SlotOp),
            Sinfo = case (Sname =:= nil orelse Sname =:= []) of
                true -> nil;
                false -> xa_air_tc_slot_info(Sname)
            end,
            case (Sinfo =:= nil orelse Sinfo =:= []) of
                true ->
                    xa_air_v_push_err(
                        Errs,
                        FnName,
                        BlkName,
                        Src,
                        ("Unknown or invalid TC slot in " ++ (Opstr ++ (": " ++ format_sexp(SlotOp))))
                    );
                false ->
                    ScannedP = al_nth(1, Sinfo),
                    Qwords = xa_air_tc_slot_qwords(Sname),
                    Nrem = xa_list_len(Rem),
                    ReadSandboxP = case (Sname =:= "sandbox") of
                        true ->
                            case (Opstr =:= "l.tc.load") of
                                true ->
                                    case (Nrem =:= 1) of
                                        true ->
                                            case (is_list(Dsts) andalso Dsts =/= []) of
                                                true ->
                                                    xa_air_v_type_is_p(xa_air_v_dst_type(al_car(Dsts)), "i64");
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Ep = case ((PrivP =:= nil orelse PrivP =:= []) andalso
                        al_null(xa_air_tc_slot_public_p(Sname)) andalso
                        (ReadSandboxP =:= nil orelse ReadSandboxP =:= [])) of
                        true ->
                            xa_air_v_push_err(
                                Errs,
                                FnName,
                                BlkName,
                                Src,
                                ("l.tc.load/store on privileged TC slot requires privileged module: " ++ Sname)
                            );
                        false -> Errs
                    end,
                    case (Opstr =:= "l.tc.load") of
                        true ->
                            E1 = case (xa_list_len(Dsts) =:= 1) of
                                true -> Ep;
                                false -> xa_air_v_push_err(Ep, FnName, BlkName, Src, "l.tc.load must have 1 dst")
                            end,
                            E2 = case (is_list(Dsts) andalso Dsts =/= []) of
                                true ->
                                    Dty = xa_air_v_dst_type(al_car(Dsts)),
                                    Ea = case ((not al_truthy(xa_air_v_type_is_p(Dty, "ptr"))) andalso
                                        ((Mty =:= nil orelse Mty =:= []) orelse al_truthy(xa_air_type_eq_p(Dty, Mty)))) of
                                        true -> E1;
                                        false -> xa_air_v_push_err(E1, FnName, BlkName, Src, "l.tc.load dst type mismatches imm-type")
                                    end,
                                    case (al_truthy(ScannedP) andalso al_null(xa_air_v_type_is_p(Dty, "val"))) of
                                        true ->
                                            xa_air_v_push_err(
                                                Ea,
                                                FnName,
                                                BlkName,
                                                Src,
                                                ("GC-scanned TC slot " ++ (Sname ++ " requires val dst"))
                                            );
                                        false -> Ea
                                    end;
                                false -> E1
                            end,
                            case (Nrem =:= 1) of
                                true -> E2;
                                false -> case (Nrem =:= 2) of
                                    true -> xa_air_v_check_tc_idx(al_nth(1, Rem), Opstr, Sname, Qwords, PrivP, Valtbl, FnName, BlkName, Src, E2);
                                    false -> xa_air_v_push_err(E2, FnName, BlkName, Src, "Malformed l.tc.load operands")
                                end
                            end;
                        false ->
                            E0 = case (Dsts =:= nil orelse Dsts =:= []) of
                                true -> Ep;
                                false -> xa_air_v_push_err(Ep, FnName, BlkName, Src, "l.tc.store cannot have dsts")
                            end,
                            case (Nrem =:= 2) of
                                true -> ValOp = al_nth(1, Rem),
                                Vty = xa_air_v_op_type(ValOp, Valtbl),
                                E1_1 = case ((not (Vty =:= nil orelse Vty =:= [])) andalso
                                    (not al_truthy(xa_air_v_type_is_p(Vty, "ptr"))) andalso
                                    ((Mty =:= nil orelse Mty =:= []) orelse al_truthy(xa_air_type_eq_p(Vty, Mty)))) of
                                    true -> E0;
                                    false -> xa_air_v_push_err(E0, FnName, BlkName, Src, "l.tc.store value type mismatches imm-type")
                                end,
                                case (al_truthy(ScannedP) andalso
                                    ((Vty =:= nil orelse Vty =:= []) orelse al_null(xa_air_v_type_is_p(Vty, "val")))) of
                                    true ->
                                        xa_air_v_push_err(
                                            E1_1,
                                            FnName,
                                            BlkName,
                                            Src,
                                            xa_cat4("Cannot store non-val type ", format_sexp(Vty), " into GC-scanned TC slot ", Sname)
                                        );
                                    false -> E1_1
                                end;
                                false -> case (Nrem =:= 3) of
                                    true -> IdxOp = al_nth(1, Rem),
                                    ValOp_1 = al_nth(2, Rem),
                                    Vty_1 = xa_air_v_op_type(ValOp_1, Valtbl),
                                    E1_2 = xa_air_v_check_tc_idx(IdxOp, Opstr, Sname, Qwords, PrivP, Valtbl, FnName, BlkName, Src, E0),
                                    E2_1 = case ((not (Vty_1 =:= nil orelse Vty_1 =:= [])) andalso
                                        (not al_truthy(xa_air_v_type_is_p(Vty_1, "ptr"))) andalso
                                        ((Mty =:= nil orelse Mty =:= []) orelse al_truthy(xa_air_type_eq_p(Vty_1, Mty)))) of
                                        true -> E1_2;
                                        false -> xa_air_v_push_err(E1_2, FnName, BlkName, Src, "l.tc.store value type mismatches imm-type")
                                    end,
                                    case (al_truthy(ScannedP) andalso
                                        ((Vty_1 =:= nil orelse Vty_1 =:= []) orelse al_null(xa_air_v_type_is_p(Vty_1, "val")))) of
                                        true ->
                                            xa_air_v_push_err(
                                                E2_1,
                                                FnName,
                                                BlkName,
                                                Src,
                                                xa_cat4("Cannot store non-val type ", format_sexp(Vty_1), " into GC-scanned TC slot ", Sname)
                                            );
                                        false -> E2_1
                                    end;
                                    false -> xa_air_v_push_err(E0, FnName, BlkName, Src, "Malformed l.tc.store operands")
                                end
                            end
                    end
            end
    end.

%% Rejects memory orderings that are semantically illegal for a specific atomic load, store, or fence op.
xa_air_v_atomic_ord_bad_p(Opstr, Ostr) ->
    case al_truthy(xa_air_io_ord_p(Ostr)) of
        true -> (not (Opstr =:= "l.fence"));
        false -> case (Opstr =:= "l.load.acq") of
            true -> ((Ostr =:= "rel") orelse
                (Ostr =:= "release") orelse
                (Ostr =:= "acqrel") orelse
                (Ostr =:= "acq_rel") orelse
                (Ostr =:= "rlx") orelse
                (Ostr =:= "relaxed"));
            false -> case (Opstr =:= "l.load.sc") of
                true -> ((Ostr =:= "rel") orelse
                    (Ostr =:= "release") orelse
                    (Ostr =:= "acqrel") orelse
                    (Ostr =:= "acq_rel") orelse
                    (Ostr =:= "acq") orelse
                    (Ostr =:= "acquire") orelse
                    (Ostr =:= "rlx") orelse
                    (Ostr =:= "relaxed"));
                false -> case (Opstr =:= "l.store.rel") of
                    true -> ((Ostr =:= "acq") orelse
                        (Ostr =:= "acquire") orelse
                        (Ostr =:= "acqrel") orelse
                        (Ostr =:= "acq_rel") orelse
                        (Ostr =:= "rlx") orelse
                        (Ostr =:= "relaxed"));
                    false -> case (Opstr =:= "l.store.sc") of
                        true -> ((Ostr =:= "acq") orelse
                            (Ostr =:= "acquire") orelse
                            (Ostr =:= "acqrel") orelse
                            (Ostr =:= "acq_rel") orelse
                            (Ostr =:= "rel") orelse
                            (Ostr =:= "release") orelse
                            (Ostr =:= "rlx") orelse
                            (Ostr =:= "relaxed"));
                        false -> case (Opstr =:= "l.fence") of
                            true -> ((Ostr =:= "rlx") orelse (Ostr =:= "relaxed"));
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Extracts the byte-offset operand from an atomic memory instruction's remaining arguments.
xa_air_v_atomic_off_op(Opstr, Rem) ->
    N = xa_list_len(Rem),
    case ((Opstr =:= "l.load.acq") orelse (Opstr =:= "l.load.sc")) of
        true -> case (N >= 2) of
            true -> al_nth(1, Rem);
            false -> nil
        end;
        false -> case ((Opstr =:= "l.store.rel") orelse
            (Opstr =:= "l.store.sc") orelse
            (Opstr =:= "l.xchg") orelse
            (Opstr =:= "l.xadd")) of
            true -> case (N >= 3) of
                true -> al_nth(1, Rem);
                false -> nil
            end;
            false -> case (Opstr =:= "l.cas") of
                true -> case (N >= 4) of
                    true -> al_nth(1, Rem);
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Identifies atomic RMW and fence ops (l.cas, l.xchg, l.xadd, l.fence) requiring an explicit (ord ...) clause.
xa_air_v_atomic_needs_ord_p(Opstr) ->
    ((Opstr =:= "l.cas") orelse
        (Opstr =:= "l.xchg") orelse
        (Opstr =:= "l.xadd") orelse
        (Opstr =:= "l.fence")).

%% Resolves the 3-bit runtime pointer tag for a val base from its tag or kind refinement chain.
xa_air_v_val_tag_num(Bname, Valtbl, Blocks) ->
    Th = xa_air_v_chain_get_fact_loop(Bname, "tag", Valtbl, Blocks, #{}, 0),
    case (not (Th =:= nil orelse Th =:= [])) of
        true -> al_cdr(Th);
        false ->
            Kh = xa_air_v_chain_get_fact_loop(Bname, "kind", Valtbl, Blocks, #{}, 0),
            case (Kh =:= nil orelse Kh =:= []) of
                true -> nil;
                false ->
                    Ki = xa_air_kind_info(al_cdr(Kh)),
                    case (Ki =:= nil orelse Ki =:= []) of
                        true -> nil;
                        false -> al_nth(1, Ki)
                    end
            end
    end.

%% Resolves the order attribute or the legacy positional fence operand, returning an attribute pair.
xa_air_v_explicit_ord(Opstr, Args, Attrs) ->
    Oa1 = xa_air_v_get_attr(Attrs, "ord"),
    Oa2 = case (Oa1 =:= nil orelse Oa1 =:= []) of
        true -> xa_air_v_get_attr(Attrs, "ordering");
        false -> Oa1
    end,
    case ((Oa2 =:= nil orelse Oa2 =:= []) andalso
        (Opstr =:= "l.fence") andalso
        (is_list(Args) andalso Args =/= []) andalso
        ((xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') orelse
            (xa_air_v_op_tag(al_car(Args)) =:= 'imm-str'))) of
        true -> al_cons(true, xa_air_v_op_arg1(al_car(Args)));
        false -> Oa2
    end.

%% Returns the hardware I/O fence order for both canonical attributes and positional spelling.
xa_air_v_io_fence_ord(Args, Attrs) ->
    Oa = xa_air_v_explicit_ord("l.fence", Args, Attrs),
    Ord = case (Oa =:= nil orelse Oa =:= []) of
        true -> nil;
        false -> al_str(al_cdr(Oa))
    end,
    case al_truthy(xa_air_io_ord_p(Ord)) of
        true -> Ord;
        false -> nil
    end.

%% Count both spellings so extra ordering clauses cannot be silently ignored.
xa_air_v_ord_attr_count(Attrs) ->
    al_wrap((xa_air_v_count_tag(Attrs, "ord", 0) + xa_air_v_count_tag(Attrs, "ordering", 0))).

%% Verifies atomic ordering clauses and natural alignment of constant offsets (accounting for tagged val pointers).
xa_air_v_check_atomic(Opstr, Flags, Args, Attrs, Valtbl, Blocks, FnName, BlkName, Src, Errs) ->
    case ((Flags band 8) =:= 0) of
        true ->
            case ((is_list(Attrs) andalso Attrs =/= []) andalso (xa_air_v_ord_attr_count(Attrs) > 0)) of
                true ->
                    xa_air_v_push_err(
                        Errs,
                        FnName,
                        BlkName,
                        Src,
                        "Ordering attributes are only valid on atomic ops and l.fence"
                    );
                false -> Errs
            end;
        false ->
            OrdCnt = xa_air_v_ord_attr_count(Attrs),
            E0 = case (OrdCnt > 1) of
                true -> xa_air_v_push_err(Errs, FnName, BlkName, Src, ("Duplicate ord attribute on atomic op " ++ Opstr));
                false -> case ((Opstr =:= "l.fence") andalso (is_list(Args) andalso Args =/= []) andalso (OrdCnt > 0)) of
                    true -> xa_air_v_push_err(
                        Errs,
                        FnName,
                        BlkName,
                        Src,
                        "l.fence cannot mix a positional ordering and an ordering attribute"
                    );
                    false -> Errs
                end
            end,
            Oa = xa_air_v_explicit_ord(Opstr, Args, Attrs),
            E1 = case (Oa =:= nil orelse Oa =:= []) of
                true -> case al_truthy(xa_air_v_atomic_needs_ord_p(Opstr)) of
                    true ->
                        xa_air_v_push_err(
                            E0,
                            FnName,
                            BlkName,
                            Src,
                            ("Atomic op " ++ (Opstr ++ " requires explicit ordering (ord ...)"))
                        );
                    false -> E0
                end;
                false -> Ord = al_cdr(Oa),
                case al_null(xa_air_ord_valid_p(Ord)) of
                    true -> xa_air_v_push_err(E0, FnName, BlkName, Src, ("Invalid atomic ordering " ++ format_sexp(Ord)));
                    false -> case al_truthy(xa_air_v_atomic_ord_bad_p(Opstr, al_str(Ord))) of
                        true -> xa_air_v_push_err(
                            E0,
                            FnName,
                            BlkName,
                            Src,
                            xa_cat4("Illegal ordering ", al_str(Ord), " for atomic op ", Opstr)
                        );
                        false -> E0
                    end
                end
            end,
            HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
            Mty = case al_truthy(HasTy) of
                true -> xa_air_v_op_arg1(al_car(Args));
                false -> nil
            end,
            Tb = case (Mty =:= nil orelse Mty =:= []) of
                true -> 8;
                false -> xa_air_type_bytes(Mty)
            end,
            Align = case (Tb > 0) of
                true -> Tb;
                false -> 8
            end,
            Rem = case al_truthy(HasTy) of
                true -> al_cdr(Args);
                false -> Args
            end,
            BaseOp = case (is_list(Rem) andalso Rem =/= []) of
                true -> al_car(Rem);
                false -> nil
            end,
            OffOp = xa_air_v_atomic_off_op(Opstr, Rem),
            case ((xa_air_v_op_tag(BaseOp) =:= var) andalso (xa_air_v_op_tag(OffOp) =:= 'imm-i')) of
                true ->
                    Bname = xa_air_v_op_arg1(BaseOp),
                    Bty = xa_air_v_val_type(Bname, Valtbl),
                    Off = xa_air_v_op_arg1(OffOp),
                    case al_truthy(xa_air_v_type_is_p(Bty, "ptr")) of
                        true -> case (not (al_mod(Off, Align) == 0)) of
                            true ->
                                xa_air_v_push_err(
                                    E1,
                                    FnName,
                                    BlkName,
                                    Src,
                                    xa_cat5(
                                        "Misaligned atomic offset ",
                                        al_str(Off),
                                        " (align ",
                                        al_str(Align),
                                        (") on ptr in " ++ Opstr)
                                    )
                                );
                            false -> E1
                        end;
                        false -> case al_truthy(xa_air_v_type_is_p(Bty, "val")) of
                            true -> Tg = xa_air_v_val_tag_num(Bname, Valtbl, Blocks),
                            case (Tg =:= nil orelse Tg =:= []) of
                                true -> xa_air_v_push_err(
                                    E1,
                                    FnName,
                                    BlkName,
                                    Src,
                                    ("Atomic op on val base without known tag/kind in " ++ Opstr)
                                );
                                false -> case (not (al_mod((Off + Tg), Align) == 0)) of
                                    true -> xa_air_v_push_err(
                                        E1,
                                        FnName,
                                        BlkName,
                                        Src,
                                        xa_cat5(
                                            "Misaligned atomic offset ",
                                            al_str(Off),
                                            " (tag ",
                                            al_str(Tg),
                                            (", align " ++ (al_str(Align) ++ (") on val in " ++ Opstr)))
                                        )
                                    );
                                    false -> E1
                                end
                            end;
                            false -> E1
                        end
                    end;
                false -> E1
            end
    end.

%% Verifies that every operand in a list has the exact expected AIR type.
xa_air_v_check_all_args_type(Args, Expected, Valtbl, FnName, BlkName, Src, Opstr, Errs) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Errs;
        false ->
            Aty = xa_air_v_op_type(al_car(Args), Valtbl),
            case ((not (Aty =:= nil orelse Aty =:= [])) andalso al_truthy(xa_air_type_eq_p(Aty, Expected))) of
                true -> xa_air_v_check_all_args_type(al_cdr(Args), Expected, Valtbl, FnName, BlkName, Src, Opstr, Errs);
                false ->
                    xa_air_v_check_all_args_type(
                        al_cdr(Args),
                        Expected,
                        Valtbl,
                        FnName,
                        BlkName,
                        Src,
                        Opstr,
                        xa_air_v_push_err(
                            Errs,
                            FnName,
                            BlkName,
                            Src,
                            xa_cat5(Opstr, " expects arg of type ", format_sexp(Expected), ", got ", format_sexp(Aty))
                        )
                    )
            end
    end.

%% Verifies that every operand in a list has an unboxed raw integer type (i8..i64).
xa_air_v_check_all_args_raw_int(Args, Valtbl, FnName, BlkName, Src, Opstr, Errs) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Errs;
        false ->
            Aty = xa_air_v_op_type(al_car(Args), Valtbl),
            case ((not (Aty =:= nil orelse Aty =:= [])) andalso al_truthy(xa_air_v_raw_int_type_p(Aty))) of
                true -> xa_air_v_check_all_args_raw_int(al_cdr(Args), Valtbl, FnName, BlkName, Src, Opstr, Errs);
                false ->
                    xa_air_v_check_all_args_raw_int(
                        al_cdr(Args),
                        Valtbl,
                        FnName,
                        BlkName,
                        Src,
                        Opstr,
                        xa_air_v_push_err(
                            Errs,
                            FnName,
                            BlkName,
                            Src,
                            xa_cat4(Opstr, " expects raw integer arg, got ", format_sexp(Aty), "")
                        )
                    )
            end
    end.

%% Verifies that every operand in a list has a raw integer or ptr type for low-level comparisons.
xa_air_v_check_all_args_int_or_ptr(Args, Valtbl, FnName, BlkName, Src, Opstr, Errs) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Errs;
        false ->
            Aty = xa_air_v_op_type(al_car(Args), Valtbl),
            case ((not (Aty =:= nil orelse Aty =:= [])) andalso
                (al_truthy(xa_air_v_raw_int_type_p(Aty)) orelse al_truthy(xa_air_v_type_is_p(Aty, "ptr")))) of
                true -> xa_air_v_check_all_args_int_or_ptr(al_cdr(Args), Valtbl, FnName, BlkName, Src, Opstr, Errs);
                false ->
                    xa_air_v_check_all_args_int_or_ptr(
                        al_cdr(Args),
                        Valtbl,
                        FnName,
                        BlkName,
                        Src,
                        Opstr,
                        xa_air_v_push_err(
                            Errs,
                            FnName,
                            BlkName,
                            Src,
                            xa_cat4(Opstr, " expects raw integer or ptr arg, got ", format_sexp(Aty), "")
                        )
                    )
            end
    end.

%% Checks direct call argument count and types against the callee function's declared parameters.
xa_air_v_check_call_sig_args(Cargs, Fparams, Idx, Cname, Valtbl, FnName, BlkName, Src, Opstr, Errs) ->
    case ((Cargs =:= nil orelse Cargs =:= []) andalso (Fparams =:= nil orelse Fparams =:= [])) of
        true -> Errs;
        false -> case ((Cargs =:= nil orelse Cargs =:= []) orelse (Fparams =:= nil orelse Fparams =:= [])) of
            true -> xa_air_v_push_err(Errs, FnName, BlkName, Src, xa_cat4(Opstr, " to ", Cname, " arity mismatch"));
            false -> Aty = xa_air_v_op_type(al_car(Cargs), Valtbl),
            Pty = xa_air_v_param_type(al_car(Fparams)),
            E1 = case ((not (Aty =:= nil orelse Aty =:= [])) andalso
                (not (Pty =:= nil orelse Pty =:= [])) andalso
                al_truthy(xa_air_type_eq_p(Aty, Pty))) of
                true -> Errs;
                false ->
                    xa_air_v_push_err(
                        Errs,
                        FnName,
                        BlkName,
                        Src,
                        xa_cat5(
                            Opstr,
                            " to ",
                            Cname,
                            " arg #",
                            xa_cat3(al_str(Idx), " type mismatch: expected ", format_sexp(Pty))
                        )
                    )
            end,
            xa_air_v_check_call_sig_args(
                al_cdr(Cargs),
                al_cdr(Fparams),
                al_wrap((Idx + 1)),
                Cname,
                Valtbl,
                FnName,
                BlkName,
                Src,
                Opstr,
                E1
            )
        end
    end.

%% Checks direct call destination count and types against the callee function's declared return types.
xa_air_v_check_call_sig_rets(Dsts, Frets, Idx, Cname, FnName, BlkName, Src, Opstr, Errs) ->
    case ((Dsts =:= nil orelse Dsts =:= []) andalso (Frets =:= nil orelse Frets =:= [])) of
        true -> Errs;
        false -> case ((Dsts =:= nil orelse Dsts =:= []) orelse (Frets =:= nil orelse Frets =:= [])) of
            true -> xa_air_v_push_err(
                Errs,
                FnName,
                BlkName,
                Src,
                xa_cat4(Opstr, " to ", Cname, " return arity mismatch")
            );
            false -> Dty = xa_air_v_dst_type(al_car(Dsts)),
            Rty = al_car(Frets),
            E1 = case ((not (Dty =:= nil orelse Dty =:= [])) andalso
                (not (Rty =:= nil orelse Rty =:= [])) andalso
                al_truthy(xa_air_type_eq_p(Dty, Rty))) of
                true -> Errs;
                false ->
                    xa_air_v_push_err(
                        Errs,
                        FnName,
                        BlkName,
                        Src,
                        xa_cat5(
                            Opstr,
                            " to ",
                            Cname,
                            " ret #",
                            xa_cat3(al_str(Idx), " type mismatch: expected ", format_sexp(Rty))
                        )
                    )
            end,
            xa_air_v_check_call_sig_rets(
                al_cdr(Dsts),
                al_cdr(Frets),
                al_wrap((Idx + 1)),
                Cname,
                FnName,
                BlkName,
                Src,
                Opstr,
                E1
            )
        end
    end.

%% Verifies that a tail-callee's return type list matches the enclosing caller's return signature.
xa_air_v_check_type_lists_match(T1, T2, Idx, Cname, FnName, BlkName, Src, Opstr, Errs) ->
    case ((T1 =:= nil orelse T1 =:= []) andalso (T2 =:= nil orelse T2 =:= [])) of
        true -> Errs;
        false -> case ((T1 =:= nil orelse T1 =:= []) orelse (T2 =:= nil orelse T2 =:= [])) of
            true -> xa_air_v_push_err(
                Errs,
                FnName,
                BlkName,
                Src,
                xa_cat4(Opstr, " to ", Cname, " return arity does not match caller")
            );
            false -> E1 = case al_truthy(xa_air_type_eq_p(al_car(T1), al_car(T2))) of
                true -> Errs;
                false ->
                    xa_air_v_push_err(
                        Errs,
                        FnName,
                        BlkName,
                        Src,
                        xa_cat5(Opstr, " to ", Cname, " ret #", (al_str(Idx) ++ " does not match caller return type"))
                    )
            end,
            xa_air_v_check_type_lists_match(
                al_cdr(T1),
                al_cdr(T2),
                al_wrap((Idx + 1)),
                Cname,
                FnName,
                BlkName,
                Src,
                Opstr,
                E1
            )
        end
    end.

%% Verifies that syscall arguments passed to l.sys are all i64 or ptr.
xa_air_v_check_all_args_i64_or_ptr(Args, Valtbl, FnName, BlkName, Src, Opstr, Errs) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Errs;
        false ->
            Aty = xa_air_v_op_type(al_car(Args), Valtbl),
            case ((not (Aty =:= nil orelse Aty =:= [])) andalso
                (al_truthy(xa_air_v_type_is_p(Aty, "i64")) orelse al_truthy(xa_air_v_type_is_p(Aty, "ptr")))) of
                true -> xa_air_v_check_all_args_i64_or_ptr(al_cdr(Args), Valtbl, FnName, BlkName, Src, Opstr, Errs);
                false ->
                    xa_air_v_check_all_args_i64_or_ptr(
                        al_cdr(Args),
                        Valtbl,
                        FnName,
                        BlkName,
                        Src,
                        Opstr,
                        xa_air_v_push_err(
                            Errs,
                            FnName,
                            BlkName,
                            Src,
                            xa_cat4(Opstr, " expects i64 or ptr arg, got ", format_sexp(Aty), "")
                        )
                    )
            end
    end.

%% Whitelists the supported Linux x86-64 syscall names permitted in l.sys instructions.
xa_air_v_known_sys_p(Sname) ->
    ((Sname =:= "read") orelse
        (Sname =:= "write") orelse
        (Sname =:= "open") orelse
        (Sname =:= "close") orelse
        (Sname =:= "stat") orelse
        (Sname =:= "fstat") orelse
        (Sname =:= "lstat") orelse
        (Sname =:= "poll") orelse
        (Sname =:= "lseek") orelse
        (Sname =:= "mmap") orelse
        (Sname =:= "mprotect") orelse
        (Sname =:= "munmap") orelse
        (Sname =:= "madvise") orelse
        (Sname =:= "mlock") orelse
        (Sname =:= "brk") orelse
        (Sname =:= "rt_sigaction") orelse
        (Sname =:= "ioctl") orelse
        (Sname =:= "pread64") orelse
        (Sname =:= "pwrite64") orelse
        (Sname =:= "pipe") orelse
        (Sname =:= "sched_yield") orelse
        (Sname =:= "dup") orelse
        (Sname =:= "dup2") orelse
        (Sname =:= "nanosleep") orelse
        (Sname =:= "getpid") orelse
        (Sname =:= "socket") orelse
        (Sname =:= "connect") orelse
        (Sname =:= "accept") orelse
        (Sname =:= "sendto") orelse
        (Sname =:= "recvfrom") orelse
        (Sname =:= "shutdown") orelse
        (Sname =:= "bind") orelse
        (Sname =:= "listen") orelse
        (Sname =:= "setsockopt") orelse
        (Sname =:= "getsockopt") orelse
        (Sname =:= "clone") orelse
        (Sname =:= "fork") orelse
        (Sname =:= "execve") orelse
        (Sname =:= "exit") orelse
        (Sname =:= "wait4") orelse
        (Sname =:= "waitid") orelse
        (Sname =:= "kill") orelse
        (Sname =:= "setpgid") orelse
        (Sname =:= "fcntl") orelse
        (Sname =:= "flock") orelse
        (Sname =:= "fsync") orelse
        (Sname =:= "fdatasync") orelse
        (Sname =:= "ftruncate") orelse
        (Sname =:= "fallocate") orelse
        (Sname =:= "getcwd") orelse
        (Sname =:= "chdir") orelse
        (Sname =:= "rename") orelse
        (Sname =:= "mkdir") orelse
        (Sname =:= "rmdir") orelse
        (Sname =:= "unlink") orelse
        (Sname =:= "readlink") orelse
        (Sname =:= "chmod") orelse
        (Sname =:= "umask") orelse
        (Sname =:= "getrlimit") orelse
        (Sname =:= "getuid") orelse
        (Sname =:= "getgid") orelse
        (Sname =:= "geteuid") orelse
        (Sname =:= "getegid") orelse
        (Sname =:= "getppid") orelse
        (Sname =:= "arch_prctl") orelse
        (Sname =:= "gettid") orelse
        (Sname =:= "futex") orelse
        (Sname =:= "getdents64") orelse
        (Sname =:= "clock_gettime") orelse
        (Sname =:= "exit_group") orelse
        (Sname =:= "openat") orelse
        (Sname =:= "mkdirat") orelse
        (Sname =:= "newfstatat") orelse
        (Sname =:= "unlinkat") orelse
        (Sname =:= "readlinkat") orelse
        (Sname =:= "renameat") orelse
        (Sname =:= "fchmodat") orelse
        (Sname =:= "ppoll") orelse
        (Sname =:= "dup3") orelse
        (Sname =:= "pipe2") orelse
        (Sname =:= "renameat2") orelse
        (Sname =:= "getrandom") orelse
        (Sname =:= "statx") orelse
        (Sname =:= "prctl") orelse
        (Sname =:= "accept4") orelse
        (Sname =:= "prlimit64") orelse
        (Sname =:= "seccomp") orelse
        (Sname =:= "close_range") orelse
        (Sname =:= "fchmod") orelse
        (Sname =:= "io_uring_setup") orelse
        (Sname =:= "io_uring_enter")).

%% Checks whether an operand refers to static imm-data or an immutable SSA value.
xa_air_v_op_immutable_p(Op, Valtbl, Blocks) ->
    case (xa_air_v_op_tag(Op) =:= 'imm-data') of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (xa_air_v_op_tag(Op) =:= var) of
                true ->
                    xa_air_v_val_immutable_p(xa_air_v_op_arg1(Op), Valtbl, Blocks);
                false -> nil
            end
    end.

%% Selects the memory typing checker for loads, stores, and barriered stores.
% -spec xa_air_v_typing_mem_op_p(any()) -> boolean().
xa_air_v_typing_mem_op_p(Opstr) ->
    ((Opstr =:= "l.load") orelse
        (Opstr =:= "l.load.imm") orelse
        (Opstr =:= "l.load.vol") orelse
        (Opstr =:= "l.load.acq") orelse
        (Opstr =:= "l.load.sc") orelse
        (Opstr =:= "l.loadx") orelse
        (Opstr =:= "l.store") orelse
        (Opstr =:= "l.store.vol") orelse
        (Opstr =:= "l.store.rel") orelse
        (Opstr =:= "l.store.sc") orelse
        (Opstr =:= "l.storex") orelse
        (Opstr =:= "l.store.wb")).

%% Memory loads, stores, and write-barrier stores.
xa_air_v_check_inst_typing_mem(Inst, Valtbl, Blocks, DataMap, FnMap, PrivP, FnName, BlkName, Errs) ->
    Opstr = al_str(xa_air_inst_op(Inst)),
    Args = xa_air_inst_args(Inst),
    Dsts = xa_air_inst_dsts(Inst),
    Src = xa_air_inst_src(Inst),
    Ndsts = xa_list_len(Dsts),
    D0ty = case (is_list(Dsts) andalso Dsts =/= []) of
        true -> xa_air_v_dst_type(al_car(Dsts));
        false -> nil
    end,
    case ((Opstr =:= "l.load") orelse
        (Opstr =:= "l.load.imm") orelse
        (Opstr =:= "l.load.vol") orelse
        (Opstr =:= "l.load.acq") orelse
        (Opstr =:= "l.load.sc")) of
        true -> HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
        Mty = case al_truthy(HasTy) of
            true -> xa_air_v_op_arg1(al_car(Args));
            false -> nil
        end,
        Rem = case al_truthy(HasTy) of
            true -> al_cdr(Args);
            false -> Args
        end,
        BaseOp = case (is_list(Rem) andalso Rem =/= []) of
            true -> al_car(Rem);
            false -> nil
        end,
        OffOp = case ((is_list(Rem) andalso Rem =/= []) andalso al_pairp(al_cdr(Rem))) of
            true -> al_nth(1, Rem);
            false -> nil
        end,
        Bty = xa_air_v_op_type(BaseOp, Valtbl),
        Oty = xa_air_v_op_type(OffOp, Valtbl),
        E1 = case (Ndsts =:= 1) of
            true -> Errs;
            false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, (Opstr ++ " requires 1 dst"))
        end,
        E2 = case ((Mty =:= nil orelse Mty =:= []) orelse
            (D0ty =:= nil orelse D0ty =:= []) orelse
            al_truthy(xa_air_type_eq_p(D0ty, Mty))) of
            true -> E1;
            false -> xa_air_v_push_err(E1, FnName, BlkName, Src, (Opstr ++ " dst type mismatches imm-type"))
        end,
        E3 = case ((not (Bty =:= nil orelse Bty =:= [])) andalso
            (al_truthy(xa_air_v_type_is_p(Bty, "val")) orelse al_truthy(xa_air_v_type_is_p(Bty, "ptr")))) of
            true -> E2;
            false -> xa_air_v_push_err(E2, FnName, BlkName, Src, (Opstr ++ " base must be val or ptr"))
        end,
        E4 = case ((not (Oty =:= nil orelse Oty =:= [])) andalso al_truthy(xa_air_v_type_is_p(Oty, "i64"))) of
            true -> E3;
            false -> xa_air_v_push_err(E3, FnName, BlkName, Src, (Opstr ++ " offset must be i64"))
        end,
        case (Opstr =:= "l.load.imm") of
            true ->
                case ((xa_air_v_op_tag(BaseOp) =:= var) andalso
                    al_truthy(xa_air_v_val_immutable_p(xa_air_v_op_arg1(BaseOp), Valtbl, Blocks))) of
                    true -> E4;
                    false -> case (xa_air_v_op_tag(BaseOp) =:= 'imm-data') of
                        true -> E4;
                        false -> xa_air_v_push_err(E4, FnName, BlkName, Src, "l.load.imm requires immutable or constant base")
                    end
                end;
            false -> E4
        end;
        false -> case (Opstr =:= "l.loadx") of
            true -> HasTy_1 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
            Mty_1 = case al_truthy(HasTy_1) of
                true -> xa_air_v_op_arg1(al_car(Args));
                false -> nil
            end,
            Rem_1 = case al_truthy(HasTy_1) of
                true -> al_cdr(Args);
                false -> Args
            end,
            Bty_1 = case (is_list(Rem_1) andalso Rem_1 =/= []) of
                true -> xa_air_v_op_type(al_car(Rem_1), Valtbl);
                false -> nil
            end,
            Ity = case ((is_list(Rem_1) andalso Rem_1 =/= []) andalso al_pairp(al_cdr(Rem_1))) of
                true -> xa_air_v_op_type(al_nth(1, Rem_1), Valtbl);
                false -> nil
            end,
            E1_1 = case (Ndsts =:= 1) of
                true -> Errs;
                false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.loadx requires 1 dst")
            end,
            E2_1 = case ((Mty_1 =:= nil orelse Mty_1 =:= []) orelse
                (D0ty =:= nil orelse D0ty =:= []) orelse
                al_truthy(xa_air_type_eq_p(D0ty, Mty_1))) of
                true -> E1_1;
                false -> xa_air_v_push_err(E1_1, FnName, BlkName, Src, "l.loadx dst type mismatches imm-type")
            end,
            E3_1 = case ((not (Bty_1 =:= nil orelse Bty_1 =:= [])) andalso
                (al_truthy(xa_air_v_type_is_p(Bty_1, "val")) orelse al_truthy(xa_air_v_type_is_p(Bty_1, "ptr")))) of
                true -> E2_1;
                false -> xa_air_v_push_err(E2_1, FnName, BlkName, Src, "l.loadx base must be val or ptr")
            end,
            xa_air_v_check_idx_tail(
                Rem_1,
                nil,
                Valtbl,
                FnName,
                BlkName,
                Src,
                "l.loadx",
                case ((not (Ity =:= nil orelse Ity =:= [])) andalso al_truthy(xa_air_v_type_is_p(Ity, "i64"))) of
                    true -> E3_1;
                    false -> xa_air_v_push_err(E3_1, FnName, BlkName, Src, "l.loadx index must be i64")
                end
            );
            false -> case ((Opstr =:= "l.store") orelse
                (Opstr =:= "l.store.vol") orelse
                (Opstr =:= "l.store.rel") orelse
                (Opstr =:= "l.store.sc")) of
                true -> HasTy_2 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                Mty_2 = case al_truthy(HasTy_2) of
                    true -> xa_air_v_op_arg1(al_car(Args));
                    false -> nil
                end,
                Rem_2 = case al_truthy(HasTy_2) of
                    true -> al_cdr(Args);
                    false -> Args
                end,
                Bop = case (is_list(Rem_2) andalso Rem_2 =/= []) of
                    true -> al_car(Rem_2);
                    false -> nil
                end,
                Bty_2 = case (is_list(Rem_2) andalso Rem_2 =/= []) of
                    true -> xa_air_v_op_type(Bop, Valtbl);
                    false -> nil
                end,
                Oty_1 = case ((is_list(Rem_2) andalso Rem_2 =/= []) andalso al_pairp(al_cdr(Rem_2))) of
                    true -> xa_air_v_op_type(al_nth(1, Rem_2), Valtbl);
                    false -> nil
                end,
                Vop = case ((is_list(Rem_2) andalso Rem_2 =/= []) andalso al_pairp(al_cdr(al_cdr(Rem_2)))) of
                    true -> al_nth(2, Rem_2);
                    false -> nil
                end,
                Vty = xa_air_v_op_type(Vop, Valtbl),
                E1_2 = case (Ndsts =:= 0) of
                    true -> Errs;
                    false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, (Opstr ++ " cannot have dsts"))
                end,
                E2_2 = case ((not (Bty_2 =:= nil orelse Bty_2 =:= [])) andalso
                    (al_truthy(xa_air_v_type_is_p(Bty_2, "val")) orelse al_truthy(xa_air_v_type_is_p(Bty_2, "ptr")))) of
                    true -> E1_2;
                    false -> xa_air_v_push_err(E1_2, FnName, BlkName, Src, (Opstr ++ " base must be val or ptr"))
                end,
                E3_2 = case ((not (Oty_1 =:= nil orelse Oty_1 =:= [])) andalso al_truthy(xa_air_v_type_is_p(Oty_1, "i64"))) of
                    true -> E2_2;
                    false -> xa_air_v_push_err(E2_2, FnName, BlkName, Src, (Opstr ++ " offset must be i64"))
                end,
                E4_1 = xa_air_v_check_mut_base(
                    Bop,
                    PrivP,
                    FnName,
                    BlkName,
                    Src,
                    Opstr,
                    case ((not (Vty =:= nil orelse Vty =:= [])) andalso
                        ((Mty_2 =:= nil orelse Mty_2 =:= []) orelse al_truthy(xa_air_type_eq_p(Vty, Mty_2)))) of
                        true -> E3_2;
                        false -> xa_air_v_push_err(E3_2, FnName, BlkName, Src, (Opstr ++ " stored value mismatches imm-type"))
                    end
                ),
                case (al_truthy(xa_air_v_type_is_p(Mty_2, "val")) andalso
                    (not al_truthy(xa_air_v_op_is_val_p(Vop, Valtbl, DataMap)))) of
                    true -> xa_air_v_push_err(E4_1, FnName, BlkName, Src, (Opstr ++ " val store requires tagged val operand"));
                    false -> E4_1
                end;
                false -> case (Opstr =:= "l.storex") of
                    true -> HasTy_3 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                    Mty_3 = case al_truthy(HasTy_3) of
                        true -> xa_air_v_op_arg1(al_car(Args));
                        false -> nil
                    end,
                    Rem_3 = case al_truthy(HasTy_3) of
                        true -> al_cdr(Args);
                        false -> Args
                    end,
                    Bop_1 = case (is_list(Rem_3) andalso Rem_3 =/= []) of
                        true -> al_car(Rem_3);
                        false -> nil
                    end,
                    Bty_3 = case (is_list(Rem_3) andalso Rem_3 =/= []) of
                        true -> xa_air_v_op_type(Bop_1, Valtbl);
                        false -> nil
                    end,
                    Ity_1 = case ((is_list(Rem_3) andalso Rem_3 =/= []) andalso al_pairp(al_cdr(Rem_3))) of
                        true -> xa_air_v_op_type(al_nth(1, Rem_3), Valtbl);
                        false -> nil
                    end,
                    Vop_1 = case (is_list(Rem_3) andalso Rem_3 =/= []) of
                        true -> al_car(lists:reverse(Rem_3));
                        false -> nil
                    end,
                    Vty_1 = xa_air_v_op_type(Vop_1, Valtbl),
                    E1_3 = case (Ndsts =:= 0) of
                        true -> Errs;
                        false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.storex cannot have dsts")
                    end,
                    E2_3 = case ((not (Bty_3 =:= nil orelse Bty_3 =:= [])) andalso
                        (al_truthy(xa_air_v_type_is_p(Bty_3, "val")) orelse al_truthy(xa_air_v_type_is_p(Bty_3, "ptr")))) of
                        true -> E1_3;
                        false -> xa_air_v_push_err(E1_3, FnName, BlkName, Src, "l.storex base must be val or ptr")
                    end,
                    E3_3 = xa_air_v_check_idx_tail(
                        Rem_3,
                        true,
                        Valtbl,
                        FnName,
                        BlkName,
                        Src,
                        "l.storex",
                        case ((not (Ity_1 =:= nil orelse Ity_1 =:= [])) andalso al_truthy(xa_air_v_type_is_p(Ity_1, "i64"))) of
                            true -> E2_3;
                            false -> xa_air_v_push_err(E2_3, FnName, BlkName, Src, "l.storex index must be i64")
                        end
                    ),
                    E4_2 = xa_air_v_check_mut_base(
                        Bop_1,
                        PrivP,
                        FnName,
                        BlkName,
                        Src,
                        "l.storex",
                        case ((not (Vty_1 =:= nil orelse Vty_1 =:= [])) andalso
                            ((Mty_3 =:= nil orelse Mty_3 =:= []) orelse al_truthy(xa_air_type_eq_p(Vty_1, Mty_3)))) of
                            true -> E3_3;
                            false -> xa_air_v_push_err(E3_3, FnName, BlkName, Src, "l.storex stored value mismatches imm-type")
                        end
                    ),
                    case (al_truthy(xa_air_v_type_is_p(Mty_3, "val")) andalso
                        (not al_truthy(xa_air_v_op_is_val_p(Vop_1, Valtbl, DataMap)))) of
                        true -> xa_air_v_push_err(E4_2, FnName, BlkName, Src, "l.storex val store requires tagged val operand");
                        false -> E4_2
                    end;
                    false -> case (Opstr =:= "l.store.wb") of
                        true -> Mops = xa_air_v_mem_operands(Args),
                        Mty_4 = al_nth(0, Mops),
                        BaseOp_1 = al_nth(1, Mops),
                        OffOp_1 = al_nth(2, Mops),
                        ValOp = al_nth(3, Mops),
                        Bty_4 = xa_air_v_op_type(BaseOp_1, Valtbl),
                        Oty_2 = xa_air_v_op_type(OffOp_1, Valtbl),
                        E1_4 = case (Ndsts =:= 0) of
                            true -> Errs;
                            false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.store.wb cannot have dsts")
                        end,
                        E2_4 = case ((Mty_4 =:= nil orelse Mty_4 =:= []) orelse al_truthy(xa_air_v_type_is_p(Mty_4, "val"))) of
                            true -> E1_4;
                            false -> xa_air_v_push_err(E1_4, FnName, BlkName, Src, "l.store.wb imm-type must be val")
                        end,
                        E3_4 = case ((not (Bty_4 =:= nil orelse Bty_4 =:= [])) andalso
                            (al_truthy(xa_air_v_type_is_p(Bty_4, "val")) orelse al_truthy(xa_air_v_type_is_p(Bty_4, "ptr")))) of
                            true -> E2_4;
                            false -> xa_air_v_push_err(E2_4, FnName, BlkName, Src, "l.store.wb base must be val or ptr")
                        end,
                        E4_3 = case ((not (Oty_2 =:= nil orelse Oty_2 =:= [])) andalso al_truthy(xa_air_v_type_is_p(Oty_2, "i64"))) of
                            true -> E3_4;
                            false -> xa_air_v_push_err(E3_4, FnName, BlkName, Src, "l.store.wb offset must be i64")
                        end,
                        E5 = case al_truthy(xa_air_v_op_is_val_p(ValOp, Valtbl, DataMap)) of
                            true -> E4_3;
                            false -> xa_air_v_push_err(E4_3, FnName, BlkName, Src, "l.store.wb value must have tagged val type")
                        end,
                        case ((xa_air_v_op_tag(BaseOp_1) =:= 'imm-data') orelse
                            ((xa_air_v_op_tag(BaseOp_1) =:= var) andalso
                                al_truthy(xa_air_v_val_immutable_p(xa_air_v_op_arg1(BaseOp_1), Valtbl, Blocks)))) of
                            true -> xa_air_v_push_err(E5, FnName, BlkName, Src, "l.store.wb illegal on immutable or constant base");
                            false -> E5
                        end;
                        false -> Errs
                    end
                end
            end
        end
    end.

%% True for opcodes handled by xa-air-v-check-inst-typing-conv.
% -spec xa_air_v_typing_conv_op_p(any()) -> boolean().
xa_air_v_typing_conv_op_p(Opstr) ->
    ((Opstr =:= "l.bitcast") orelse
        (Opstr =:= "l.val.bits") orelse
        (Opstr =:= "l.fix.word") orelse
        (Opstr =:= "l.alloc") orelse
        (Opstr =:= "l.alloc.fill") orelse
        (Opstr =:= "l.tag") orelse
        (Opstr =:= "l.addr") orelse
        (Opstr =:= "l.add") orelse
        (Opstr =:= "l.sub") orelse
        (Opstr =:= "l.mul") orelse
        (Opstr =:= "l.and") orelse
        (Opstr =:= "l.or") orelse
        (Opstr =:= "l.xor") orelse
        (Opstr =:= "l.shl") orelse
        (Opstr =:= "l.shr") orelse
        (Opstr =:= "l.sar") orelse
        (Opstr =:= "l.sdiv") orelse
        (Opstr =:= "l.udiv") orelse
        (Opstr =:= "l.srem") orelse
        (Opstr =:= "l.urem") orelse
        (Opstr =:= "l.mulh") orelse
        (Opstr =:= "l.umulh") orelse
        (Opstr =:= "l.not") orelse
        (Opstr =:= "l.neg") orelse
        (Opstr =:= "l.popcnt") orelse
        (Opstr =:= "l.clz") orelse
        (Opstr =:= "l.ctz") orelse
        (Opstr =:= "l.bswap") orelse
        (Opstr =:= "l.rotr32") orelse
        (Opstr =:= "l.zext") orelse
        (Opstr =:= "l.sext") orelse
        (Opstr =:= "l.trunc") orelse
        (Opstr =:= "l.add.ovf") orelse
        (Opstr =:= "l.sub.ovf") orelse
        (Opstr =:= "l.mul.ovf") orelse
        (Opstr =:= "l.add.c") orelse
        (Opstr =:= "l.sub.c")).

%% Bitcasts, scalar conversions, allocations, tags, and raw-integer ALU ops.
xa_air_v_check_inst_typing_conv(Inst, Valtbl, Blocks, DataMap, FnMap, PrivP, FnName, BlkName, Errs) ->
    Opstr = al_str(xa_air_inst_op(Inst)),
    Args = xa_air_inst_args(Inst),
    Dsts = xa_air_inst_dsts(Inst),
    Src = xa_air_inst_src(Inst),
    Ndsts = xa_list_len(Dsts),
    D0ty = case (is_list(Dsts) andalso Dsts =/= []) of
        true -> xa_air_v_dst_type(al_car(Dsts));
        false -> nil
    end,
    case (Opstr =:= "l.bitcast") of
        true -> HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
        Mty = case al_truthy(HasTy) of
            true -> xa_air_v_op_arg1(al_car(Args));
            false -> nil
        end,
        SrcOp = case al_truthy(HasTy) of
            true ->
                case al_pairp(al_cdr(Args)) of
                    true -> al_nth(1, Args);
                    false -> nil
                end;
            false -> al_car(Args)
        end,
        Sty = xa_air_v_op_type(SrcOp, Valtbl),
        E1 = case (Ndsts =:= 1) of
            true -> Errs;
            false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.bitcast requires 1 dst")
        end,
        E2 = case ((Mty =:= nil orelse Mty =:= []) orelse
            (D0ty =:= nil orelse D0ty =:= []) orelse
            al_truthy(xa_air_type_eq_p(D0ty, Mty))) of
            true -> E1;
            false -> xa_air_v_push_err(E1, FnName, BlkName, Src, "l.bitcast dst type mismatches imm-type")
        end,
        BadD = case (D0ty =:= nil orelse D0ty =:= []) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case xa_air_v_type_is_p(D0ty, "val") of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        case xa_air_v_type_is_p(D0ty, "ptr") of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                case xa_air_v_type_is_p(D0ty, "b1") of
                                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                    _ ->
                                        xa_air_v_vec_type_p(D0ty)
                                end
                        end
                end
        end,
        BadS = case (Sty =:= nil orelse Sty =:= []) of
            AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
            _ ->
                case xa_air_v_type_is_p(Sty, "val") of
                    AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                    _ ->
                        case xa_air_v_type_is_p(Sty, "ptr") of
                            AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                            _ ->
                                case xa_air_v_type_is_p(Sty, "b1") of
                                    AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                    _ ->
                                        xa_air_v_vec_type_p(Sty)
                                end
                        end
                end
        end,
        case (al_truthy(BadD) orelse
            al_truthy(BadS) orelse
            (not (xa_air_type_bytes(D0ty) =:= xa_air_type_bytes(Sty)))) of
            true ->
                xa_air_v_push_err(
                    E2,
                    FnName,
                    BlkName,
                    Src,
                    xa_cat4("Illegal l.bitcast between ", format_sexp(Sty), " and ", format_sexp(D0ty))
                );
            false -> E2
        end;
        false -> case (Opstr =:= "l.val.bits") of
            true -> Vty = case (is_list(Args) andalso Args =/= []) of
                true -> xa_air_v_op_type(al_nth(0, Args), Valtbl);
                false -> nil
            end,
            E1_1 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "i64"))) of
                true -> Errs;
                false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.val.bits must produce 1 i64 dst")
            end,
            case ((not (Vty =:= nil orelse Vty =:= [])) andalso al_truthy(xa_air_v_type_is_p(Vty, "val"))) of
                true -> E1_1;
                false -> xa_air_v_push_err(E1_1, FnName, BlkName, Src, "l.val.bits arg0 must have type val")
            end;
            false -> case (Opstr =:= "l.fix.word") of
                true -> Wty = case (is_list(Args) andalso Args =/= []) of
                    true -> xa_air_v_op_type(al_nth(0, Args), Valtbl);
                    false -> nil
                end,
                E1_2 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "val"))) of
                    true -> Errs;
                    false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.fix.word must produce 1 val dst")
                end,
                case ((not (Wty =:= nil orelse Wty =:= [])) andalso al_truthy(xa_air_v_type_is_p(Wty, "i64"))) of
                    true -> E1_2;
                    false -> xa_air_v_push_err(E1_2, FnName, BlkName, Src, "l.fix.word arg0 must have type i64")
                end;
                false -> case ((Opstr =:= "l.alloc") orelse (Opstr =:= "l.alloc.fill")) of
                    true -> Nty = case (is_list(Args) andalso Args =/= []) of
                        true -> xa_air_v_op_type(al_nth(0, Args), Valtbl);
                        false -> nil
                    end,
                    Hty = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                        true -> xa_air_v_op_type(al_nth(1, Args), Valtbl);
                        false -> nil
                    end,
                    E1_3 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "ptr"))) of
                        true -> Errs;
                        false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, (Opstr ++ " must produce 1 ptr dst"))
                    end,
                    E2_1 = case ((not (Nty =:= nil orelse Nty =:= [])) andalso al_truthy(xa_air_v_type_is_p(Nty, "i64"))) of
                        true -> E1_3;
                        false -> xa_air_v_push_err(E1_3, FnName, BlkName, Src, (Opstr ++ " size must be i64"))
                    end,
                    E3 = case ((not (Hty =:= nil orelse Hty =:= [])) andalso al_truthy(xa_air_v_type_is_p(Hty, "i64"))) of
                        true -> E2_1;
                        false -> xa_air_v_push_err(E2_1, FnName, BlkName, Src, (Opstr ++ " header must be i64"))
                    end,
                    case (Opstr =:= "l.alloc.fill") of
                        true ->
                            Fty = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(al_cdr(Args)))) of
                                true -> xa_air_v_op_type(al_nth(2, Args), Valtbl);
                                false -> nil
                            end,
                            case ((Fty =:= nil orelse Fty =:= []) orelse
                                al_truthy(xa_air_v_vec_type_p(Fty)) orelse
                                al_truthy(xa_air_v_type_is_p(Fty, "ptr"))) of
                                true ->
                                    xa_air_v_push_err(
                                        E3,
                                        FnName,
                                        BlkName,
                                        Src,
                                        "l.alloc.fill fill operand must be a non-ptr scalar or val"
                                    );
                                false -> E3
                            end;
                        false -> E3
                    end;
                    false -> case (Opstr =:= "l.tag") of
                        true -> Pty = case (is_list(Args) andalso Args =/= []) of
                            true -> xa_air_v_op_type(al_nth(0, Args), Valtbl);
                            false -> nil
                        end,
                        TOp = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                            true -> al_nth(1, Args);
                            false -> nil
                        end,
                        E1_4 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "val"))) of
                            true -> Errs;
                            false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.tag must produce 1 val dst")
                        end,
                        E2_2 = case ((not (Pty =:= nil orelse Pty =:= [])) andalso al_truthy(xa_air_v_type_is_p(Pty, "ptr"))) of
                            true -> E1_4;
                            false -> xa_air_v_push_err(E1_4, FnName, BlkName, Src, "l.tag arg0 must have type ptr")
                        end,
                        case (xa_air_v_op_tag(TOp) =:= 'imm-i') of
                            true ->
                                Tg = xa_air_v_op_arg1(TOp),
                                case ((Tg >= 1) andalso (Tg =< 6)) of
                                    true -> E2_2;
                                    false ->
                                        xa_air_v_push_err(
                                            E2_2,
                                            FnName,
                                            BlkName,
                                            Src,
                                            ("l.tag immediate tag must be in 1..6, got " ++ al_str(Tg))
                                        )
                                end;
                            false -> xa_air_v_push_err(E2_2, FnName, BlkName, Src, "l.tag arg1 must be imm-i in 1..6")
                        end;
                        false -> case (Opstr =:= "l.addr") of
                            true -> Vty_1 = case (is_list(Args) andalso Args =/= []) of
                                true -> xa_air_v_op_type(al_nth(0, Args), Valtbl);
                                false -> nil
                            end,
                            E1_5 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "ptr"))) of
                                true -> Errs;
                                false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.addr must produce 1 ptr dst")
                            end,
                            case ((not (Vty_1 =:= nil orelse Vty_1 =:= [])) andalso al_truthy(xa_air_v_type_is_p(Vty_1, "val"))) of
                                true -> E1_5;
                                false -> xa_air_v_push_err(E1_5, FnName, BlkName, Src, "l.addr arg0 must have type val")
                            end;
                            false -> case ((Opstr =:= "l.add") orelse
                                (Opstr =:= "l.sub") orelse
                                (Opstr =:= "l.mul") orelse
                                (Opstr =:= "l.and") orelse
                                (Opstr =:= "l.or") orelse
                                (Opstr =:= "l.xor") orelse
                                (Opstr =:= "l.shl") orelse
                                (Opstr =:= "l.shr") orelse
                                (Opstr =:= "l.sar") orelse
                                (Opstr =:= "l.sdiv") orelse
                                (Opstr =:= "l.udiv") orelse
                                (Opstr =:= "l.srem") orelse
                                (Opstr =:= "l.urem") orelse
                                (Opstr =:= "l.mulh") orelse
                                (Opstr =:= "l.umulh") orelse
                                (Opstr =:= "l.not") orelse
                                (Opstr =:= "l.neg") orelse
                                (Opstr =:= "l.popcnt") orelse
                                (Opstr =:= "l.clz") orelse
                                (Opstr =:= "l.ctz") orelse
                                (Opstr =:= "l.bswap") orelse
                                (Opstr =:= "l.rotr32")) of
                                true -> E1_6 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_raw_int_type_p(D0ty))) of
                                    true -> Errs;
                                    false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, (Opstr ++ " must produce 1 raw integer dst"))
                                end,
                                xa_air_v_check_all_args_raw_int(Args, Valtbl, FnName, BlkName, Src, Opstr, E1_6);
                                false -> case ((Opstr =:= "l.zext") orelse (Opstr =:= "l.sext") orelse (Opstr =:= "l.trunc")) of
                                    true -> HasTy_1 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                                    Mty_1 = case al_truthy(HasTy_1) of
                                        true -> xa_air_v_op_arg1(al_car(Args));
                                        false -> nil
                                    end,
                                    SrcOp_1 = case al_truthy(HasTy_1) of
                                        true ->
                                            case al_pairp(al_cdr(Args)) of
                                                true -> al_nth(1, Args);
                                                false -> nil
                                            end;
                                        false -> al_car(Args)
                                    end,
                                    Sty_1 = xa_air_v_op_type(SrcOp_1, Valtbl),
                                    E1_7 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_raw_int_type_p(D0ty))) of
                                        true -> Errs;
                                        false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, (Opstr ++ " must produce 1 raw integer dst"))
                                    end,
                                    E2_3 = case ((Mty_1 =:= nil orelse Mty_1 =:= []) orelse
                                        (D0ty =:= nil orelse D0ty =:= []) orelse
                                        al_truthy(xa_air_type_eq_p(D0ty, Mty_1))) of
                                        true -> E1_7;
                                        false -> xa_air_v_push_err(E1_7, FnName, BlkName, Src, (Opstr ++ " dst type mismatches imm-type"))
                                    end,
                                    case ((not (Sty_1 =:= nil orelse Sty_1 =:= [])) andalso
                                        (al_truthy(xa_air_v_raw_int_type_p(Sty_1)) orelse
                                            ((Opstr =:= "l.zext") andalso al_truthy(xa_air_v_type_is_p(Sty_1, "b1"))))) of
                                        true -> E2_3;
                                        false ->
                                            xa_air_v_push_err(
                                                E2_3,
                                                FnName,
                                                BlkName,
                                                Src,
                                                (Opstr ++ " invalid source type " ++ format_sexp(Sty_1))
                                            )
                                    end;
                                    false -> case ((Opstr =:= "l.add.ovf") orelse
                                        (Opstr =:= "l.sub.ovf") orelse
                                        (Opstr =:= "l.mul.ovf") orelse
                                        (Opstr =:= "l.add.c") orelse
                                        (Opstr =:= "l.sub.c")) of
                                        true -> E1_8 = case ((Ndsts =:= 2) andalso
                                            al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(al_nth(0, Dsts)), "i64")) andalso
                                            al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(al_nth(1, Dsts)), "b1"))) of
                                            true -> Errs;
                                            false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, (Opstr ++ " must have dsts (i64 b1)"))
                                        end,
                                        xa_air_v_check_all_args_type(Args, "i64", Valtbl, FnName, BlkName, Src, Opstr, E1_8);
                                        false -> Errs
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% True for opcodes handled by xa-air-v-check-inst-typing-cmp.
% -spec xa_air_v_typing_cmp_op_p(any()) -> boolean().
xa_air_v_typing_cmp_op_p(Opstr) ->
    ((Opstr =:= "l.eq") orelse
        (Opstr =:= "l.ne") orelse
        (Opstr =:= "l.lt") orelse
        (Opstr =:= "l.le") orelse
        (Opstr =:= "l.gt") orelse
        (Opstr =:= "l.ge") orelse
        (Opstr =:= "l.ult") orelse
        (Opstr =:= "l.ule") orelse
        (Opstr =:= "l.ugt") orelse
        (Opstr =:= "l.uge") orelse
        (Opstr =:= "l.fcmp") orelse
        (Opstr =:= "l.select") orelse
        (Opstr =:= "l.fadd") orelse
        (Opstr =:= "l.fsub") orelse
        (Opstr =:= "l.fmul") orelse
        (Opstr =:= "l.fdiv") orelse
        (Opstr =:= "l.fsqrt") orelse
        (Opstr =:= "l.ffloor") orelse
        (Opstr =:= "l.fceil") orelse
        (Opstr =:= "l.ftrunc") orelse
        (Opstr =:= "l.fma") orelse
        (Opstr =:= "l.fmsub") orelse
        (Opstr =:= "l.fmin") orelse
        (Opstr =:= "l.fmax") orelse
        (Opstr =:= "l.cvt.i64.f64") orelse
        (Opstr =:= "l.cvt.f64.i64") orelse
        (Opstr =:= "l.cvt.f32.f64") orelse
        (Opstr =:= "l.cvt.f64.f32") orelse
        (Opstr =:= "l.cas") orelse
        (Opstr =:= "l.xchg") orelse
        (Opstr =:= "l.xadd")).

%% Comparisons, float arithmetic, conversions, and atomic compare-exchange ops.
xa_air_v_check_inst_typing_cmp(Inst, Valtbl, Blocks, DataMap, FnMap, PrivP, FnName, BlkName, Errs) ->
    Opstr = al_str(xa_air_inst_op(Inst)),
    Args = xa_air_inst_args(Inst),
    Dsts = xa_air_inst_dsts(Inst),
    Src = xa_air_inst_src(Inst),
    Ndsts = xa_list_len(Dsts),
    D0ty = case (is_list(Dsts) andalso Dsts =/= []) of
        true -> xa_air_v_dst_type(al_car(Dsts));
        false -> nil
    end,
    case ((Opstr =:= "l.eq") orelse
        (Opstr =:= "l.ne") orelse
        (Opstr =:= "l.lt") orelse
        (Opstr =:= "l.le") orelse
        (Opstr =:= "l.gt") orelse
        (Opstr =:= "l.ge") orelse
        (Opstr =:= "l.ult") orelse
        (Opstr =:= "l.ule") orelse
        (Opstr =:= "l.ugt") orelse
        (Opstr =:= "l.uge")) of
        true -> E1 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "b1"))) of
            true -> Errs;
            false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, (Opstr ++ " must produce 1 b1 dst"))
        end,
        xa_air_v_check_all_args_int_or_ptr(Args, Valtbl, FnName, BlkName, Src, Opstr, E1);
        false -> case (Opstr =:= "l.fcmp") of
            true -> xa_air_v_check_fcmp(Args, Ndsts, D0ty, Valtbl, FnName, BlkName, Src, Errs);
            false -> case (Opstr =:= "l.select") of
                true -> Cty = case (is_list(Args) andalso Args =/= []) of
                    true -> xa_air_v_op_type(al_nth(0, Args), Valtbl);
                    false -> nil
                end,
                T1 = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                    true -> xa_air_v_op_type(al_nth(1, Args), Valtbl);
                    false -> nil
                end,
                T2 = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(al_cdr(Args)))) of
                    true -> xa_air_v_op_type(al_nth(2, Args), Valtbl);
                    false -> nil
                end,
                E1_1 = case (Ndsts =:= 1) of
                    true -> Errs;
                    false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.select requires 1 dst")
                end,
                E2 = case ((not (Cty =:= nil orelse Cty =:= [])) andalso al_truthy(xa_air_v_type_is_p(Cty, "b1"))) of
                    true -> E1_1;
                    false -> xa_air_v_push_err(E1_1, FnName, BlkName, Src, "l.select cond must be b1")
                end,
                case ((not (D0ty =:= nil orelse D0ty =:= [])) andalso
                    (not (T1 =:= nil orelse T1 =:= [])) andalso
                    (not (T2 =:= nil orelse T2 =:= [])) andalso
                    al_truthy(xa_air_type_eq_p(D0ty, T1)) andalso
                    al_truthy(xa_air_type_eq_p(D0ty, T2))) of
                    true -> E2;
                    false -> xa_air_v_push_err(E2, FnName, BlkName, Src, "l.select arm types must match dst type")
                end;
                false -> case ((Opstr =:= "l.fadd") orelse
                    (Opstr =:= "l.fsub") orelse
                    (Opstr =:= "l.fmul") orelse
                    (Opstr =:= "l.fdiv") orelse
                    (Opstr =:= "l.fsqrt") orelse
                    (Opstr =:= "l.fma") orelse
                    (Opstr =:= "l.fmsub")) of
                    true -> E1_2 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_float_type_p(D0ty))) of
                        true -> Errs;
                        false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, (Opstr ++ " must produce 1 float dst"))
                    end,
                    xa_air_v_check_all_args_type(Args, D0ty, Valtbl, FnName, BlkName, Src, Opstr, E1_2);
                    false -> case ((Opstr =:= "l.fmin") orelse
                        (Opstr =:= "l.fmax") orelse
                        (Opstr =:= "l.ffloor") orelse
                        (Opstr =:= "l.fceil") orelse
                        (Opstr =:= "l.ftrunc")) of
                        true -> E1_3 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "f64"))) of
                            true -> Errs;
                            false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, (Opstr ++ " must produce 1 f64 dst"))
                        end,
                        xa_air_v_check_all_args_type(Args, "f64", Valtbl, FnName, BlkName, Src, Opstr, E1_3);
                        false -> case (Opstr =:= "l.cvt.i64.f64") of
                            true -> E1_4 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "i64"))) of
                                true -> Errs;
                                false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.cvt.i64.f64 must produce i64")
                            end,
                            xa_air_v_check_all_args_type(Args, "f64", Valtbl, FnName, BlkName, Src, Opstr, E1_4);
                            false -> case (Opstr =:= "l.cvt.f64.i64") of
                                true -> E1_5 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "f64"))) of
                                    true -> Errs;
                                    false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.cvt.f64.i64 must produce f64")
                                end,
                                xa_air_v_check_all_args_type(Args, "i64", Valtbl, FnName, BlkName, Src, Opstr, E1_5);
                                false -> case (Opstr =:= "l.cvt.f32.f64") of
                                    true -> E1_6 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "f32"))) of
                                        true -> Errs;
                                        false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.cvt.f32.f64 must produce f32")
                                    end,
                                    xa_air_v_check_all_args_type(Args, "f64", Valtbl, FnName, BlkName, Src, Opstr, E1_6);
                                    false -> case (Opstr =:= "l.cvt.f64.f32") of
                                        true -> E1_7 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "f64"))) of
                                            true -> Errs;
                                            false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.cvt.f64.f32 must produce f64")
                                        end,
                                        xa_air_v_check_all_args_type(Args, "f32", Valtbl, FnName, BlkName, Src, Opstr, E1_7);
                                        false -> case (Opstr =:= "l.cas") of
                                            true -> HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                                            Mty = case al_truthy(HasTy) of
                                                true -> xa_air_v_op_arg1(al_car(Args));
                                                false -> nil
                                            end,
                                            Rem = case al_truthy(HasTy) of
                                                true -> al_cdr(Args);
                                                false -> Args
                                            end,
                                            Bty = case (is_list(Rem) andalso Rem =/= []) of
                                                true -> xa_air_v_op_type(al_nth(0, Rem), Valtbl);
                                                false -> nil
                                            end,
                                            Oty = case ((is_list(Rem) andalso Rem =/= []) andalso al_pairp(al_cdr(Rem))) of
                                                true -> xa_air_v_op_type(al_nth(1, Rem), Valtbl);
                                                false -> nil
                                            end,
                                            Oldty = case ((is_list(Rem) andalso Rem =/= []) andalso al_pairp(al_cdr(al_cdr(Rem)))) of
                                                true -> xa_air_v_op_type(al_nth(2, Rem), Valtbl);
                                                false -> nil
                                            end,
                                            Newty = case ((is_list(Rem) andalso Rem =/= []) andalso al_pairp(al_cdr(al_cdr(al_cdr(Rem))))) of
                                                true -> xa_air_v_op_type(al_nth(3, Rem), Valtbl);
                                                false -> nil
                                            end,
                                            E1_8 = case ((Ndsts =:= 1) orelse (Ndsts =:= 2)) of
                                                true -> Errs;
                                                false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.cas must have 1 or 2 dsts")
                                            end,
                                            E2_1 = case ((not (Bty =:= nil orelse Bty =:= [])) andalso
                                                (al_truthy(xa_air_v_type_is_p(Bty, "val")) orelse al_truthy(xa_air_v_type_is_p(Bty, "ptr")))) of
                                                true -> E1_8;
                                                false -> xa_air_v_push_err(E1_8, FnName, BlkName, Src, "l.cas base must be val or ptr")
                                            end,
                                            E3 = case ((not (Oty =:= nil orelse Oty =:= [])) andalso al_truthy(xa_air_v_type_is_p(Oty, "i64"))) of
                                                true -> E2_1;
                                                false -> xa_air_v_push_err(E2_1, FnName, BlkName, Src, "l.cas offset must be i64")
                                            end,
                                            E3b = xa_air_v_check_mut_base(
                                                case (is_list(Rem) andalso Rem =/= []) of
                                                    true -> al_nth(0, Rem);
                                                    false -> nil
                                                end,
                                                PrivP,
                                                FnName,
                                                BlkName,
                                                Src,
                                                "l.cas",
                                                E3
                                            ),
                                            case ((not (Mty =:= nil orelse Mty =:= [])) andalso
                                                (not (Oldty =:= nil orelse Oldty =:= [])) andalso
                                                (not (Newty =:= nil orelse Newty =:= [])) andalso
                                                al_truthy(xa_air_type_eq_p(Oldty, Mty)) andalso
                                                al_truthy(xa_air_type_eq_p(Newty, Mty))) of
                                                true -> E3b;
                                                false -> xa_air_v_push_err(E3b, FnName, BlkName, Src, "l.cas old/new types must match imm-type")
                                            end;
                                            false -> case ((Opstr =:= "l.xchg") orelse (Opstr =:= "l.xadd")) of
                                                true -> HasTy_1 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                                                Mty_1 = case al_truthy(HasTy_1) of
                                                    true -> xa_air_v_op_arg1(al_car(Args));
                                                    false -> nil
                                                end,
                                                Rem_1 = case al_truthy(HasTy_1) of
                                                    true -> al_cdr(Args);
                                                    false -> Args
                                                end,
                                                Bty_1 = case (is_list(Rem_1) andalso Rem_1 =/= []) of
                                                    true -> xa_air_v_op_type(al_nth(0, Rem_1), Valtbl);
                                                    false -> nil
                                                end,
                                                Oty_1 = case ((is_list(Rem_1) andalso Rem_1 =/= []) andalso al_pairp(al_cdr(Rem_1))) of
                                                    true -> xa_air_v_op_type(al_nth(1, Rem_1), Valtbl);
                                                    false -> nil
                                                end,
                                                Vty = case ((is_list(Rem_1) andalso Rem_1 =/= []) andalso al_pairp(al_cdr(al_cdr(Rem_1)))) of
                                                    true -> xa_air_v_op_type(al_nth(2, Rem_1), Valtbl);
                                                    false -> nil
                                                end,
                                                E1_9 = case ((Ndsts =:= 1) andalso
                                                    ((Mty_1 =:= nil orelse Mty_1 =:= []) orelse al_truthy(xa_air_type_eq_p(D0ty, Mty_1)))) of
                                                    true -> Errs;
                                                    false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, (Opstr ++ " dst must match imm-type"))
                                                end,
                                                E2_2 = case ((not (Bty_1 =:= nil orelse Bty_1 =:= [])) andalso
                                                    (al_truthy(xa_air_v_type_is_p(Bty_1, "val")) orelse al_truthy(xa_air_v_type_is_p(Bty_1, "ptr")))) of
                                                    true -> E1_9;
                                                    false -> xa_air_v_push_err(E1_9, FnName, BlkName, Src, (Opstr ++ " base must be val or ptr"))
                                                end,
                                                E3_1 = case ((not (Oty_1 =:= nil orelse Oty_1 =:= [])) andalso al_truthy(xa_air_v_type_is_p(Oty_1, "i64"))) of
                                                    true -> E2_2;
                                                    false -> xa_air_v_push_err(E2_2, FnName, BlkName, Src, (Opstr ++ " offset must be i64"))
                                                end,
                                                E3b_1 = xa_air_v_check_mut_base(
                                                    case (is_list(Rem_1) andalso Rem_1 =/= []) of
                                                        true -> al_nth(0, Rem_1);
                                                        false -> nil
                                                    end,
                                                    PrivP,
                                                    FnName,
                                                    BlkName,
                                                    Src,
                                                    Opstr,
                                                    E3_1
                                                ),
                                                case ((not (Vty =:= nil orelse Vty =:= [])) andalso
                                                    ((Mty_1 =:= nil orelse Mty_1 =:= []) orelse al_truthy(xa_air_type_eq_p(Vty, Mty_1)))) of
                                                    true -> E3b_1;
                                                    false -> xa_air_v_push_err(E3b_1, FnName, BlkName, Src, (Opstr ++ " value must match imm-type"))
                                                end;
                                                false -> Errs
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

%% True for opcodes handled by xa-air-v-check-inst-typing-h.
% -spec xa_air_v_typing_h_op_p(any()) -> boolean().
xa_air_v_typing_h_op_p(Opstr) ->
    ((Opstr =:= "h.refine") orelse
        (Opstr =:= "h.f64.unbox") orelse
        (Opstr =:= "h.f64.box") orelse
        (Opstr =:= "h.is") orelse
        (Opstr =:= "h.null?") orelse
        (Opstr =:= "h.fx.eq") orelse
        (Opstr =:= "h.fx.lt") orelse
        (Opstr =:= "h.fx.le") orelse
        (Opstr =:= "h.fx.gt") orelse
        (Opstr =:= "h.fx.ge") orelse
        (Opstr =:= "h.num.eq") orelse
        (Opstr =:= "h.lt") orelse
        (Opstr =:= "h.le") orelse
        (Opstr =:= "h.gt") orelse
        (Opstr =:= "h.ge") orelse
        (Opstr =:= "h.eq") orelse
        (Opstr =:= "h.ne") orelse
        (Opstr =:= "h.equal") orelse
        (Opstr =:= "h.const") orelse
        (Opstr =:= "h.check") orelse
        (Opstr =:= "h.add") orelse
        (Opstr =:= "h.sub") orelse
        (Opstr =:= "h.mul") orelse
        (Opstr =:= "h.div") orelse
        (Opstr =:= "h.mod") orelse
        (Opstr =:= "h.fx.add") orelse
        (Opstr =:= "h.fx.sub") orelse
        (Opstr =:= "h.fx.mul") orelse
        (Opstr =:= "h.fx.div") orelse
        (Opstr =:= "h.fx.mod") orelse
        (Opstr =:= "h.fx.and") orelse
        (Opstr =:= "h.fx.or") orelse
        (Opstr =:= "h.fx.xor") orelse
        (Opstr =:= "h.fx.shl") orelse
        (Opstr =:= "h.fx.shr") orelse
        (Opstr =:= "h.cons") orelse
        (Opstr =:= "h.car") orelse
        (Opstr =:= "h.cdr") orelse
        (Opstr =:= "h.vec.new") orelse
        (Opstr =:= "h.vec.len") orelse
        (Opstr =:= "h.str.len") orelse
        (Opstr =:= "h.str.cat") orelse
        (Opstr =:= "h.map.get") orelse
        (Opstr =:= "h.map.put") orelse
        (Opstr =:= "h.map.put.reuse") orelse
        (Opstr =:= "h.rev.reuse") orelse
        (Opstr =:= "h.vec.ref") orelse
        (Opstr =:= "h.vec.set") orelse
        (Opstr =:= "h.vec.set.reuse") orelse
        (Opstr =:= "h.str.byte") orelse
        (Opstr =:= "h.arena.exit")).

%% AIR-H value, unboxing, checked, vector, and arena-exit ops.
xa_air_v_check_inst_typing_h(Inst, Valtbl, Blocks, DataMap, FnMap, PrivP, FnName, BlkName, Errs) ->
    Opstr = al_str(xa_air_inst_op(Inst)),
    Args = xa_air_inst_args(Inst),
    Dsts = xa_air_inst_dsts(Inst),
    Src = xa_air_inst_src(Inst),
    Ndsts = xa_list_len(Dsts),
    D0ty = case (is_list(Dsts) andalso Dsts =/= []) of
        true -> xa_air_v_dst_type(al_car(Dsts));
        false -> nil
    end,
    case (Opstr =:= "h.refine") of
        true -> A0 = case (is_list(Args) andalso Args =/= []) of
            true -> al_nth(0, Args);
            false -> nil
        end,
        A1 = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
            true -> al_nth(1, Args);
            false -> nil
        end,
        A0ty = xa_air_v_op_type(A0, Valtbl),
        E1 = case ((Ndsts =:= 1) andalso
            (not (A0ty =:= nil orelse A0ty =:= [])) andalso
            al_truthy(xa_air_type_eq_p(D0ty, A0ty))) of
            true -> Errs;
            false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "h.refine dst type must match input type")
        end,
        case ((xa_air_v_op_tag(A1) =:= 'imm-fact') andalso
            al_truthy(xa_air_fact_dyn_p(xa_air_v_op_arg1(A1)))) of
            true -> E1;
            false ->
                xa_air_v_push_err(
                    E1,
                    FnName,
                    BlkName,
                    Src,
                    "h.refine fact must be dynamically checkable (unique/young/immutable/noescape forbidden)"
                )
        end;
        false -> case (Opstr =:= "h.f64.unbox") of
            true -> E1_1 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "f64"))) of
                true -> Errs;
                false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "h.f64.unbox must produce f64")
            end,
            xa_air_v_check_all_args_type(Args, "val", Valtbl, FnName, BlkName, Src, Opstr, E1_1);
            false -> case (Opstr =:= "h.f64.box") of
                true -> E1_2 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "val"))) of
                    true -> Errs;
                    false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "h.f64.box must produce val")
                end,
                xa_air_v_check_all_args_type(Args, "f64", Valtbl, FnName, BlkName, Src, Opstr, E1_2);
                false -> case ((Opstr =:= "h.is") orelse
                    (Opstr =:= "h.null?") orelse
                    (Opstr =:= "h.fx.eq") orelse
                    (Opstr =:= "h.fx.lt") orelse
                    (Opstr =:= "h.fx.le") orelse
                    (Opstr =:= "h.fx.gt") orelse
                    (Opstr =:= "h.fx.ge") orelse
                    (Opstr =:= "h.num.eq") orelse
                    (Opstr =:= "h.lt") orelse
                    (Opstr =:= "h.le") orelse
                    (Opstr =:= "h.gt") orelse
                    (Opstr =:= "h.ge") orelse
                    (Opstr =:= "h.eq") orelse
                    (Opstr =:= "h.ne") orelse
                    (Opstr =:= "h.equal")) of
                    true -> E1_3 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "b1"))) of
                        true -> Errs;
                        false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, (Opstr ++ " must produce b1"))
                    end,
                    Vargs = case ((Opstr =:= "h.is") andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        (xa_air_v_op_tag(al_car(Args)) =:= 'imm-kind')) of
                        true -> al_cdr(Args);
                        false -> Args
                    end,
                    xa_air_v_check_all_args_type(Vargs, "val", Valtbl, FnName, BlkName, Src, Opstr, E1_3);
                    false -> case (Opstr =:= "h.const") of
                        true -> E1_4 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "val"))) of
                            true -> Errs;
                            false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "h.const must produce 1 val dst")
                        end,
                        A0_1 = case (is_list(Args) andalso Args =/= []) of
                            true -> al_car(Args);
                            false -> nil
                        end,
                        case ((PrivP =:= nil orelse PrivP =:= []) andalso (xa_air_v_op_tag(A0_1) =:= 'imm-data')) of
                            true ->
                                Dk = xa_sb_get_val(xa_air_v_op_arg1(A0_1), DataMap),
                                case (al_truthy(xa_air_v_data_kind_val_p(Dk)) orelse (Dk =:= "f64")) of
                                    true -> E1_4;
                                    false ->
                                        xa_air_v_push_err(
                                            E1_4,
                                            FnName,
                                            BlkName,
                                            Src,
                                            ("h.const cannot load non-val data kind " ++ al_str(Dk))
                                        )
                                end;
                            false -> E1_4
                        end;
                        false -> case ((Opstr =:= "h.check") orelse
                            (Opstr =:= "h.add") orelse
                            (Opstr =:= "h.sub") orelse
                            (Opstr =:= "h.mul") orelse
                            (Opstr =:= "h.div") orelse
                            (Opstr =:= "h.mod") orelse
                            (Opstr =:= "h.fx.add") orelse
                            (Opstr =:= "h.fx.sub") orelse
                            (Opstr =:= "h.fx.mul") orelse
                            (Opstr =:= "h.fx.div") orelse
                            (Opstr =:= "h.fx.mod") orelse
                            (Opstr =:= "h.fx.and") orelse
                            (Opstr =:= "h.fx.or") orelse
                            (Opstr =:= "h.fx.xor") orelse
                            (Opstr =:= "h.fx.shl") orelse
                            (Opstr =:= "h.fx.shr") orelse
                            (Opstr =:= "h.cons") orelse
                            (Opstr =:= "h.car") orelse
                            (Opstr =:= "h.cdr") orelse
                            (Opstr =:= "h.vec.new") orelse
                            (Opstr =:= "h.vec.len") orelse
                            (Opstr =:= "h.str.len") orelse
                            (Opstr =:= "h.str.cat") orelse
                            (Opstr =:= "h.map.get") orelse
                            (Opstr =:= "h.map.put") orelse
                            (Opstr =:= "h.map.put.reuse") orelse
                            (Opstr =:= "h.rev.reuse")) of
                            true -> E1_5 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "val"))) of
                                true -> Errs;
                                false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, (Opstr ++ " must produce 1 val dst"))
                            end,
                            Vargs_1 = case ((Opstr =:= "h.check") andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-kind')) of
                                true -> al_cdr(Args);
                                false -> Args
                            end,
                            xa_air_v_check_all_args_type(Vargs_1, "val", Valtbl, FnName, BlkName, Src, Opstr, E1_5);
                            false -> case ((Opstr =:= "h.vec.ref") orelse
                                (Opstr =:= "h.vec.set") orelse
                                (Opstr =:= "h.vec.set.reuse") orelse
                                (Opstr =:= "h.str.byte")) of
                                true -> E1_6 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "val"))) of
                                    true -> Errs;
                                    false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, (Opstr ++ " must produce 1 val dst"))
                                end,
                                A0ty_1 = case (is_list(Args) andalso Args =/= []) of
                                    true -> xa_air_v_op_type(al_nth(0, Args), Valtbl);
                                    false -> nil
                                end,
                                A1ty = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                    true -> xa_air_v_op_type(al_nth(1, Args), Valtbl);
                                    false -> nil
                                end,
                                E2 = case ((not (A0ty_1 =:= nil orelse A0ty_1 =:= [])) andalso
                                    al_truthy(xa_air_v_type_is_p(A0ty_1, "val"))) of
                                    true -> E1_6;
                                    false -> xa_air_v_push_err(E1_6, FnName, BlkName, Src, (Opstr ++ " arg0 must be val"))
                                end,
                                E3 = case ((not (A1ty =:= nil orelse A1ty =:= [])) andalso
                                    (al_truthy(xa_air_v_type_is_p(A1ty, "val")) orelse al_truthy(xa_air_v_type_is_p(A1ty, "i64")))) of
                                    true -> E2;
                                    false -> xa_air_v_push_err(E2, FnName, BlkName, Src, (Opstr ++ " index must be val or i64"))
                                end,
                                case ((Opstr =:= "h.vec.set") orelse (Opstr =:= "h.vec.set.reuse")) of
                                    true ->
                                        A2ty = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(al_cdr(Args)))) of
                                            true -> xa_air_v_op_type(al_nth(2, Args), Valtbl);
                                            false -> nil
                                        end,
                                        case ((not (A2ty =:= nil orelse A2ty =:= [])) andalso al_truthy(xa_air_v_type_is_p(A2ty, "val"))) of
                                            true -> E3;
                                            false -> xa_air_v_push_err(E3, FnName, BlkName, Src, (Opstr ++ " elem must be val"))
                                        end;
                                    false -> E3
                                end;
                                false -> case (Opstr =:= "h.arena.exit") of
                                    true -> E1_7 = case (Ndsts =:= xa_list_len(Args)) of
                                        true -> Errs;
                                        false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "h.arena.exit dst count must equal arg count")
                                    end,
                                    xa_air_v_check_all_args_type(Args, "val", Valtbl, FnName, BlkName, Src, Opstr, E1_7);
                                    false -> Errs
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% True for opcodes handled by xa-air-v-check-inst-typing-vec-a.
% -spec xa_air_v_typing_vec_a_op_p(any()) -> boolean().
xa_air_v_typing_vec_a_op_p(Opstr) ->
    ((Opstr =:= "v.load") orelse
        (Opstr =:= "v.store") orelse
        (Opstr =:= "v.add") orelse
        (Opstr =:= "v.sub") orelse
        (Opstr =:= "v.mul") orelse
        (Opstr =:= "v.min") orelse
        (Opstr =:= "v.max") orelse
        (Opstr =:= "v.fma") orelse
        (Opstr =:= "v.cmpeq") orelse
        (Opstr =:= "v.cmpgt") orelse
        (Opstr =:= "v.or") orelse
        (Opstr =:= "v.and") orelse
        (Opstr =:= "v.xor") orelse
        (Opstr =:= "v.broadcast") orelse
        (Opstr =:= "v.pack") orelse
        (Opstr =:= "v.packh") orelse
        (Opstr =:= "v.widen") orelse
        (Opstr =:= "v.div") orelse
        (Opstr =:= "v.sqrt")).

%% SIMD loads, stores, arithmetic, broadcast, and widen ops.
xa_air_v_check_inst_typing_vec_a(Inst, Valtbl, Blocks, DataMap, FnMap, PrivP, FnName, BlkName, Errs) ->
    Opstr = al_str(xa_air_inst_op(Inst)),
    Args = xa_air_inst_args(Inst),
    Dsts = xa_air_inst_dsts(Inst),
    Src = xa_air_inst_src(Inst),
    Ndsts = xa_list_len(Dsts),
    D0ty = case (is_list(Dsts) andalso Dsts =/= []) of
        true -> xa_air_v_dst_type(al_car(Dsts));
        false -> nil
    end,
    case (Opstr =:= "v.load") of
        true -> HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
        Mty = case al_truthy(HasTy) of
            true -> xa_air_v_op_arg1(al_car(Args));
            false -> nil
        end,
        Rem = case al_truthy(HasTy) of
            true -> al_cdr(Args);
            false -> Args
        end,
        Bty = case (is_list(Rem) andalso Rem =/= []) of
            true -> xa_air_v_op_type(al_nth(0, Rem), Valtbl);
            false -> nil
        end,
        Oty = case ((is_list(Rem) andalso Rem =/= []) andalso al_pairp(al_cdr(Rem))) of
            true -> xa_air_v_op_type(al_nth(1, Rem), Valtbl);
            false -> nil
        end,
        E1 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_vec_type_p(D0ty))) of
            true -> Errs;
            false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "v.load must produce vec dst")
        end,
        E2 = case ((Mty =:= nil orelse Mty =:= []) orelse
            (D0ty =:= nil orelse D0ty =:= []) orelse
            al_truthy(xa_air_type_eq_p(D0ty, Mty))) of
            true -> E1;
            false -> xa_air_v_push_err(E1, FnName, BlkName, Src, "v.load dst mismatches imm-type")
        end,
        E3 = case ((not (Bty =:= nil orelse Bty =:= [])) andalso
            (al_truthy(xa_air_v_type_is_p(Bty, "val")) orelse al_truthy(xa_air_v_type_is_p(Bty, "ptr")))) of
            true -> E2;
            false -> xa_air_v_push_err(E2, FnName, BlkName, Src, "v.load base must be val or ptr")
        end,
        case ((not (Oty =:= nil orelse Oty =:= [])) andalso al_truthy(xa_air_v_type_is_p(Oty, "i64"))) of
            true -> E3;
            false -> xa_air_v_push_err(E3, FnName, BlkName, Src, "v.load offset must be i64")
        end;
        false -> case (Opstr =:= "v.store") of
            true -> HasTy_1 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
            Mty_1 = case al_truthy(HasTy_1) of
                true -> xa_air_v_op_arg1(al_car(Args));
                false -> nil
            end,
            Rem_1 = case al_truthy(HasTy_1) of
                true -> al_cdr(Args);
                false -> Args
            end,
            Bty_1 = case (is_list(Rem_1) andalso Rem_1 =/= []) of
                true -> xa_air_v_op_type(al_nth(0, Rem_1), Valtbl);
                false -> nil
            end,
            Oty_1 = case ((is_list(Rem_1) andalso Rem_1 =/= []) andalso al_pairp(al_cdr(Rem_1))) of
                true -> xa_air_v_op_type(al_nth(1, Rem_1), Valtbl);
                false -> nil
            end,
            Vty = case ((is_list(Rem_1) andalso Rem_1 =/= []) andalso al_pairp(al_cdr(al_cdr(Rem_1)))) of
                true -> xa_air_v_op_type(al_nth(2, Rem_1), Valtbl);
                false -> nil
            end,
            E1_1 = case (Ndsts =:= 0) of
                true -> Errs;
                false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "v.store cannot have dsts")
            end,
            E2_1 = case ((not (Bty_1 =:= nil orelse Bty_1 =:= [])) andalso
                (al_truthy(xa_air_v_type_is_p(Bty_1, "val")) orelse al_truthy(xa_air_v_type_is_p(Bty_1, "ptr")))) of
                true -> E1_1;
                false -> xa_air_v_push_err(E1_1, FnName, BlkName, Src, "v.store base must be val or ptr")
            end,
            E3_1 = case ((not (Oty_1 =:= nil orelse Oty_1 =:= [])) andalso al_truthy(xa_air_v_type_is_p(Oty_1, "i64"))) of
                true -> E2_1;
                false -> xa_air_v_push_err(E2_1, FnName, BlkName, Src, "v.store offset must be i64")
            end,
            E3b = xa_air_v_check_mut_base(
                case (is_list(Rem_1) andalso Rem_1 =/= []) of
                    true -> al_nth(0, Rem_1);
                    false -> nil
                end,
                PrivP,
                FnName,
                BlkName,
                Src,
                "v.store",
                E3_1
            ),
            case (al_truthy(xa_air_v_vec_type_p(Vty)) andalso
                ((Mty_1 =:= nil orelse Mty_1 =:= []) orelse al_truthy(xa_air_type_eq_p(Vty, Mty_1)))) of
                true -> E3b;
                false -> xa_air_v_push_err(E3b, FnName, BlkName, Src, "v.store value must be vec matching imm-type")
            end;
            false -> case ((Opstr =:= "v.add") orelse
                (Opstr =:= "v.sub") orelse
                (Opstr =:= "v.mul") orelse
                (Opstr =:= "v.min") orelse
                (Opstr =:= "v.max") orelse
                (Opstr =:= "v.fma") orelse
                (Opstr =:= "v.cmpeq") orelse
                (Opstr =:= "v.cmpgt") orelse
                (Opstr =:= "v.or") orelse
                (Opstr =:= "v.and") orelse
                (Opstr =:= "v.xor")) of
                true -> E1_2 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_vec_type_p(D0ty))) of
                    true -> Errs;
                    false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, (Opstr ++ " must produce vec dst"))
                end,
                xa_air_v_check_all_args_type(Args, D0ty, Valtbl, FnName, BlkName, Src, Opstr, E1_2);
                false -> case ((Opstr =:= "v.div") orelse (Opstr =:= "v.sqrt")) of
                    true -> E1_3 = case ((Ndsts =:= 1) andalso
                        al_truthy(xa_air_v_vec_type_p(D0ty)) andalso
                        (al_str(al_nth(1, D0ty)) =:= "f64") andalso
                        ((al_nth(2, D0ty) =:= 2) orelse (al_nth(2, D0ty) =:= 4))) of
                        true -> Errs;
                        false ->
                            xa_air_v_push_err(
                                Errs,
                                FnName,
                                BlkName,
                                Src,
                                (Opstr ++ " must produce one (vec f64 2) or (vec f64 4) dst")
                            )
                    end,
                    xa_air_v_check_all_args_type(Args, D0ty, Valtbl, FnName, BlkName, Src, Opstr, E1_3);
                    false -> case ((Opstr =:= "v.pack") orelse (Opstr =:= "v.packh")) of
                        true -> xa_air_v_check_pack(Opstr, Ndsts, D0ty, Args, Valtbl, FnName, BlkName, Src, Errs);
                        false -> case (Opstr =:= "v.broadcast") of
                            true -> HasTy_2 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                            SrcOp = case al_truthy(HasTy_2) of
                                true ->
                                    case al_pairp(al_cdr(Args)) of
                                        true -> al_nth(1, Args);
                                        false -> nil
                                    end;
                                false -> al_car(Args)
                            end,
                            Sty = xa_air_v_op_type(SrcOp, Valtbl),
                            Ety = case al_truthy(xa_air_v_vec_type_p(D0ty)) of
                                true -> al_nth(1, D0ty);
                                false -> nil
                            end,
                            E1_4 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_vec_type_p(D0ty))) of
                                true -> Errs;
                                false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "v.broadcast must produce vec dst")
                            end,
                            case ((not (Ety =:= nil orelse Ety =:= [])) andalso
                                (not (Sty =:= nil orelse Sty =:= [])) andalso
                                (al_truthy(xa_air_type_eq_p(Sty, Ety)) orelse
                                    (al_truthy(xa_air_v_type_is_p(Sty, "i64")) andalso
                                        ((Ety =:= "i8") orelse (Ety =:= "i16") orelse (Ety =:= "i32"))) orelse
                                    ((Ety =:= "f32") andalso (xa_air_v_op_tag(SrcOp) =:= 'imm-f')))) of
                                true -> E1_4;
                                false -> xa_air_v_push_err(E1_4, FnName, BlkName, Src, "v.broadcast arg must match vec element type")
                            end;
                            false -> case (Opstr =:= "v.widen") of
                                true -> HasTy_3 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                                Mty_2 = case al_truthy(HasTy_3) of
                                    true -> xa_air_v_op_arg1(al_car(Args));
                                    false -> nil
                                end,
                                Rem_2 = case al_truthy(HasTy_3) of
                                    true -> al_cdr(Args);
                                    false -> Args
                                end,
                                SrcOp_1 = case (is_list(Rem_2) andalso Rem_2 =/= []) of
                                    true -> al_car(Rem_2);
                                    false -> nil
                                end,
                                Sty_1 = xa_air_v_op_type(SrcOp_1, Valtbl),
                                PairOk = case al_truthy(xa_air_v_vec_type_p(Sty_1)) of
                                    true ->
                                        case al_truthy(xa_air_v_vec_type_p(D0ty)) of
                                            true ->
                                                ((((al_nth(1, Sty_1) =:= "f32") andalso (al_nth(1, D0ty) =:= "f64")) orelse
                                                        ((al_nth(1, Sty_1) =:= "i32") andalso (al_nth(1, D0ty) =:= "i64"))) andalso
                                                    (al_nth(2, Sty_1) >= al_nth(2, D0ty)));
                                            false -> nil
                                        end;
                                    false -> nil
                                end,
                                E0 = case ((is_list(Rem_2) andalso Rem_2 =/= []) andalso al_null(al_cdr(Rem_2))) of
                                    true -> Errs;
                                    false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "v.widen expects exactly 1 vector operand")
                                end,
                                E1_5 = case (Ndsts =:= 1) of
                                    true -> E0;
                                    false -> xa_air_v_push_err(E0, FnName, BlkName, Src, "v.widen must produce one vec dst")
                                end,
                                E2_2 = case ((Mty_2 =:= nil orelse Mty_2 =:= []) orelse
                                    (D0ty =:= nil orelse D0ty =:= []) orelse
                                    al_truthy(xa_air_type_eq_p(D0ty, Mty_2))) of
                                    true -> E1_5;
                                    false -> xa_air_v_push_err(E1_5, FnName, BlkName, Src, "v.widen dst mismatches imm-type")
                                end,
                                case al_truthy(PairOk) of
                                    true -> E2_2;
                                    false ->
                                        xa_air_v_push_err(
                                            E2_2,
                                            FnName,
                                            BlkName,
                                            Src,
                                            "v.widen needs (vec f32 M)->(vec f64 N) or (vec i32 M)->(vec i64 N), M >= N"
                                        )
                                end;
                                false -> Errs
                            end
                        end
                    end
                end
            end
        end
    end.

%% True for opcodes handled by xa-air-v-check-inst-typing-vec-b.
% -spec xa_air_v_typing_vec_b_op_p(any()) -> boolean().
xa_air_v_typing_vec_b_op_p(Opstr) ->
    ((Opstr =:= "v.extract") orelse
        (Opstr =:= "v.zeroupper") orelse
        (Opstr =:= "v.movemask") orelse
        (Opstr =:= "v.reduce")).

%% SIMD extract, zeroupper, movemask, and reduce ops.
xa_air_v_check_inst_typing_vec_b(Inst, Valtbl, Blocks, DataMap, FnMap, PrivP, FnName, BlkName, Errs) ->
    Opstr = al_str(xa_air_inst_op(Inst)),
    Args = xa_air_inst_args(Inst),
    Dsts = xa_air_inst_dsts(Inst),
    Src = xa_air_inst_src(Inst),
    Ndsts = xa_list_len(Dsts),
    D0ty = case (is_list(Dsts) andalso Dsts =/= []) of
        true -> xa_air_v_dst_type(al_car(Dsts));
        false -> nil
    end,
    case (Opstr =:= "v.extract") of
        true -> HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
        Mty = case al_truthy(HasTy) of
            true -> xa_air_v_op_arg1(al_car(Args));
            false -> nil
        end,
        Rem = case al_truthy(HasTy) of
            true -> al_cdr(Args);
            false -> Args
        end,
        SrcOp = case (is_list(Rem) andalso Rem =/= []) of
            true -> al_car(Rem);
            false -> nil
        end,
        KOp = case ((is_list(Rem) andalso Rem =/= []) andalso al_pairp(al_cdr(Rem))) of
            true -> al_nth(1, Rem);
            false -> nil
        end,
        Sty = xa_air_v_op_type(SrcOp, Valtbl),
        K = case ((not (KOp =:= nil orelse KOp =:= [])) andalso (xa_air_v_op_tag(KOp) =:= 'imm-i')) of
            true -> xa_air_v_op_arg1(KOp);
            false -> -1
        end,
        E0 = case (al_truthy(HasTy) andalso
            (Ndsts =:= 1) andalso
            (not (D0ty =:= nil orelse D0ty =:= [])) andalso
            al_truthy(xa_air_type_eq_p(D0ty, Mty))) of
            true -> Errs;
            false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "v.extract needs one dst of its imm-type")
        end,
        E1 = case ((is_list(Rem) andalso Rem =/= []) andalso
            al_pairp(al_cdr(Rem)) andalso
            al_null(al_cdr(al_cdr(Rem))) andalso
            (K >= 0)) of
            true -> E0;
            false -> xa_air_v_push_err(E0, FnName, BlkName, Src, "v.extract expects a vector and an immediate index")
        end,
        case (not al_truthy(xa_air_v_vec_type_p(Sty))) of
            true -> xa_air_v_push_err(E1, FnName, BlkName, Src, "v.extract arg must be vec");
            false -> case al_truthy(xa_air_v_vec_type_p(D0ty)) of
                true -> case ((al_nth(1, D0ty) =:= al_nth(1, Sty)) andalso
                    (al_wrap((al_nth(2, D0ty) * al_wrap((K + 1)))) =< al_nth(2, Sty)) andalso
                    al_truthy(xa_air_v_extract_part_bytes_ok_p(D0ty))) of
                    true -> E1;
                    false ->
                        xa_air_v_push_err(
                            E1,
                            FnName,
                            BlkName,
                            Src,
                            "v.extract sub-vector out of range, element mismatch, or not 4, 8 or 16 bytes"
                        )
                end;
                false -> case ((not (D0ty =:= nil orelse D0ty =:= [])) andalso
                    al_truthy(xa_air_type_eq_p(D0ty, al_nth(1, Sty))) andalso
                    (K < al_nth(2, Sty))) of
                    true -> E1;
                    false -> xa_air_v_push_err(E1, FnName, BlkName, Src, "v.extract lane out of range or element mismatch")
                end
            end
        end;
        false -> case (Opstr =:= "v.zeroupper") of
            true -> case ((Ndsts =:= 0) andalso (Args =:= nil orelse Args =:= [])) of
                true -> Errs;
                false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "v.zeroupper takes no operands and no dsts")
            end;
            false -> case (Opstr =:= "v.movemask") of
                true -> HasTy_1 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                Mty_1 = case al_truthy(HasTy_1) of
                    true -> xa_air_v_op_arg1(al_car(Args));
                    false -> nil
                end,
                Rem_1 = case al_truthy(HasTy_1) of
                    true -> al_cdr(Args);
                    false -> Args
                end,
                SrcOp_1 = case (is_list(Rem_1) andalso Rem_1 =/= []) of
                    true -> al_car(Rem_1);
                    false -> nil
                end,
                Sty_1 = xa_air_v_op_type(SrcOp_1, Valtbl),
                E0_1 = case ((is_list(Rem_1) andalso Rem_1 =/= []) andalso al_null(al_cdr(Rem_1))) of
                    true -> Errs;
                    false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "v.movemask expects exactly 1 vector operand")
                end,
                E1_1 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "i64"))) of
                    true -> E0_1;
                    false -> xa_air_v_push_err(E0_1, FnName, BlkName, Src, "v.movemask must produce i64 dst")
                end,
                E2 = case ((Mty_1 =:= nil orelse Mty_1 =:= []) orelse
                    (Sty_1 =:= nil orelse Sty_1 =:= []) orelse
                    al_truthy(xa_air_type_eq_p(Sty_1, Mty_1))) of
                    true -> E1_1;
                    false -> xa_air_v_push_err(E1_1, FnName, BlkName, Src, "v.movemask arg mismatches imm-type")
                end,
                case al_truthy(xa_air_v_vec_type_p(Sty_1)) of
                    true -> E2;
                    false -> xa_air_v_push_err(E2, FnName, BlkName, Src, "v.movemask arg must be vec")
                end;
                false -> case (Opstr =:= "v.reduce") of
                    true -> HasRop = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')),
                    Rop = case al_truthy(HasRop) of
                        true -> string:lowercase(xa_air_v_op_arg1(al_car(Args)));
                        false -> "add"
                    end,
                    Rem0 = case al_truthy(HasRop) of
                        true -> al_cdr(Args);
                        false -> Args
                    end,
                    HasTy_2 = ((is_list(Rem0) andalso Rem0 =/= []) andalso (xa_air_v_op_tag(al_car(Rem0)) =:= 'imm-type')),
                    Mty_2 = case al_truthy(HasTy_2) of
                        true -> xa_air_v_op_arg1(al_car(Rem0));
                        false -> nil
                    end,
                    Rem_2 = case al_truthy(HasTy_2) of
                        true -> al_cdr(Rem0);
                        false -> Rem0
                    end,
                    SrcOp_2 = case (is_list(Rem_2) andalso Rem_2 =/= []) of
                        true -> al_car(Rem_2);
                        false -> nil
                    end,
                    Sty_2 = xa_air_v_op_type(SrcOp_2, Valtbl),
                    E0_2 = case ((is_list(Rem_2) andalso Rem_2 =/= []) andalso al_null(al_cdr(Rem_2))) of
                        true -> Errs;
                        false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "v.reduce expects exactly 1 vector operand")
                    end,
                    E1_2 = case ((Mty_2 =:= nil orelse Mty_2 =:= []) orelse
                        (Sty_2 =:= nil orelse Sty_2 =:= []) orelse
                        al_truthy(xa_air_type_eq_p(Sty_2, Mty_2))) of
                        true -> E0_2;
                        false -> xa_air_v_push_err(E0_2, FnName, BlkName, Src, "v.reduce arg mismatches imm-type")
                    end,
                    Ety = case al_truthy(xa_air_v_vec_type_p(Sty_2)) of
                        true -> al_nth(1, Sty_2);
                        false -> nil
                    end,
                    RopOk = case ((Rop =:= "add") orelse (Rop =:= "mul") orelse (Rop =:= "min") orelse (Rop =:= "max")) of
                        true -> true;
                        false -> case ((Rop =:= "and") orelse (Rop =:= "or") orelse (Rop =:= "xor")) of
                            true -> (not al_truthy(xa_air_v_float_type_p(Ety)));
                            false -> nil
                        end
                    end,
                    E2_1 = case ((Ety =:= nil orelse Ety =:= []) orelse al_truthy(RopOk)) of
                        true -> E1_2;
                        false ->
                            xa_air_v_push_err(
                                E1_2,
                                FnName,
                                BlkName,
                                Src,
                                xa_cat4("v.reduce invalid reduction op ", Rop, " for element type ", al_str(Ety))
                            )
                    end,
                    case ((Ndsts =:= 1) andalso
                        al_truthy(xa_air_v_vec_type_p(Sty_2)) andalso
                        al_truthy(xa_air_type_eq_p(D0ty, Ety))) of
                        true -> E2_1;
                        false -> xa_air_v_push_err(E2_1, FnName, BlkName, Src, "v.reduce dst must match vec element type")
                    end;
                    false -> Errs
                end
            end
        end
    end.

%% True for opcodes handled by xa-air-v-check-inst-typing-misc.
% -spec xa_air_v_typing_misc_op_p(any()) -> boolean().
xa_air_v_typing_misc_op_p(Opstr) ->
    ((Opstr =:= "l.clo.self") orelse
        (Opstr =:= "l.ptr.to.i64") orelse
        (Opstr =:= "l.i64.to.ptr") orelse
        (Opstr =:= "l.ptr.add") orelse
        (Opstr =:= "l.val.from.i64") orelse
        (Opstr =:= "l.hp.get") orelse
        (Opstr =:= "l.hl.get") orelse
        (Opstr =:= "l.fp.get") orelse
        (Opstr =:= "l.hp.set") orelse
        (Opstr =:= "l.hl.set") orelse
        (Opstr =:= "l.sym.addr") orelse
        (Opstr =:= "l.alloca") orelse
        (Opstr =:= "l.icache.flush") orelse
        (Opstr =:= "l.isa")).

%% Closure, pointer, header-pointer, symbol, alloca, and cache-flush ops.
xa_air_v_check_inst_typing_misc(Inst, Valtbl, Blocks, DataMap, FnMap, PrivP, FnName, BlkName, Errs) ->
    Opstr = al_str(xa_air_inst_op(Inst)),
    Args = xa_air_inst_args(Inst),
    Dsts = xa_air_inst_dsts(Inst),
    Src = xa_air_inst_src(Inst),
    Ndsts = xa_list_len(Dsts),
    D0ty = case (is_list(Dsts) andalso Dsts =/= []) of
        true -> xa_air_v_dst_type(al_car(Dsts));
        false -> nil
    end,
    case (Opstr =:= "l.clo.self") of
        true -> case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "val"))) of
            true -> Errs;
            false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.clo.self must produce 1 val dst")
        end;
        false -> case (Opstr =:= "l.ptr.to.i64") of
            true -> Pty = case (is_list(Args) andalso Args =/= []) of
                true -> xa_air_v_op_type(al_nth(0, Args), Valtbl);
                false -> nil
            end,
            E1 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "i64"))) of
                true -> Errs;
                false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.ptr.to.i64 must produce 1 i64 dst")
            end,
            case ((not (Pty =:= nil orelse Pty =:= [])) andalso al_truthy(xa_air_v_type_is_p(Pty, "ptr"))) of
                true -> E1;
                false -> xa_air_v_push_err(E1, FnName, BlkName, Src, "l.ptr.to.i64 arg0 must have type ptr")
            end;
            false -> case (Opstr =:= "l.i64.to.ptr") of
                true -> Ity = case (is_list(Args) andalso Args =/= []) of
                    true -> xa_air_v_op_type(al_nth(0, Args), Valtbl);
                    false -> nil
                end,
                E1_1 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "ptr"))) of
                    true -> Errs;
                    false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.i64.to.ptr must produce 1 ptr dst")
                end,
                case ((not (Ity =:= nil orelse Ity =:= [])) andalso al_truthy(xa_air_v_type_is_p(Ity, "i64"))) of
                    true -> E1_1;
                    false -> xa_air_v_push_err(E1_1, FnName, BlkName, Src, "l.i64.to.ptr arg0 must have type i64")
                end;
                false -> case (Opstr =:= "l.ptr.add") of
                    true -> Pty_1 = case (is_list(Args) andalso Args =/= []) of
                        true -> xa_air_v_op_type(al_nth(0, Args), Valtbl);
                        false -> nil
                    end,
                    Ity_1 = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                        true -> xa_air_v_op_type(al_nth(1, Args), Valtbl);
                        false -> nil
                    end,
                    E1_2 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "ptr"))) of
                        true -> Errs;
                        false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.ptr.add must produce 1 ptr dst")
                    end,
                    E2 = case ((not (Pty_1 =:= nil orelse Pty_1 =:= [])) andalso al_truthy(xa_air_v_type_is_p(Pty_1, "ptr"))) of
                        true -> E1_2;
                        false -> xa_air_v_push_err(E1_2, FnName, BlkName, Src, "l.ptr.add arg0 must have type ptr")
                    end,
                    case ((not (Ity_1 =:= nil orelse Ity_1 =:= [])) andalso al_truthy(xa_air_v_type_is_p(Ity_1, "i64"))) of
                        true -> E2;
                        false -> xa_air_v_push_err(E2, FnName, BlkName, Src, "l.ptr.add arg1 must have type i64")
                    end;
                    false -> case (Opstr =:= "l.val.from.i64") of
                        true -> Wty = case (is_list(Args) andalso Args =/= []) of
                            true -> xa_air_v_op_type(al_nth(0, Args), Valtbl);
                            false -> nil
                        end,
                        E1_3 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "val"))) of
                            true -> Errs;
                            false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.val.from.i64 must produce 1 val dst")
                        end,
                        case ((not (Wty =:= nil orelse Wty =:= [])) andalso al_truthy(xa_air_v_type_is_p(Wty, "i64"))) of
                            true -> E1_3;
                            false -> xa_air_v_push_err(E1_3, FnName, BlkName, Src, "l.val.from.i64 arg0 must have type i64")
                        end;
                        false -> case ((Opstr =:= "l.hp.get") orelse (Opstr =:= "l.hl.get") orelse (Opstr =:= "l.fp.get")) of
                            true -> case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "i64"))) of
                                true -> Errs;
                                false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, (Opstr ++ " must produce 1 i64 dst"))
                            end;
                            false -> case ((Opstr =:= "l.hp.set") orelse (Opstr =:= "l.hl.set")) of
                                true -> Ity_2 = case (is_list(Args) andalso Args =/= []) of
                                    true -> xa_air_v_op_type(al_nth(0, Args), Valtbl);
                                    false -> nil
                                end,
                                E1_4 = case (Ndsts =:= 0) of
                                    true -> Errs;
                                    false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, (Opstr ++ " cannot have dsts"))
                                end,
                                case ((not (Ity_2 =:= nil orelse Ity_2 =:= [])) andalso al_truthy(xa_air_v_type_is_p(Ity_2, "i64"))) of
                                    true -> E1_4;
                                    false -> xa_air_v_push_err(E1_4, FnName, BlkName, Src, (Opstr ++ " arg0 must have type i64"))
                                end;
                                false -> case (Opstr =:= "l.sym.addr") of
                                    true -> A0 = case (is_list(Args) andalso Args =/= []) of
                                        true -> al_nth(0, Args);
                                        false -> nil
                                    end,
                                    E1_5 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "i64"))) of
                                        true -> Errs;
                                        false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.sym.addr must produce 1 i64 dst")
                                    end,
                                    case (xa_air_v_op_tag(A0) =:= 'imm-sym') of
                                        true -> E1_5;
                                        false -> xa_air_v_push_err(E1_5, FnName, BlkName, Src, "l.sym.addr arg0 must be (sym LABEL)")
                                    end;
                                    false -> case (Opstr =:= "l.alloca") of
                                        true -> A0_1 = case (is_list(Args) andalso Args =/= []) of
                                            true -> al_nth(0, Args);
                                            false -> nil
                                        end,
                                        E1_6 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "ptr"))) of
                                            true -> Errs;
                                            false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.alloca must produce 1 ptr dst")
                                        end,
                                        case (xa_air_v_op_tag(A0_1) =:= 'imm-i') of
                                            true ->
                                                N = xa_air_v_op_arg1(A0_1),
                                                case (is_number(N) andalso (not is_float(N)) andalso (N >= 1) andalso (N =< 65536)) of
                                                    true -> E1_6;
                                                    false ->
                                                        xa_air_v_push_err(
                                                            E1_6,
                                                            FnName,
                                                            BlkName,
                                                            Src,
                                                            ("l.alloca size must be in 1..65536, got " ++ al_str(N))
                                                        )
                                                end;
                                            false -> xa_air_v_push_err(E1_6, FnName, BlkName, Src, "l.alloca arg0 must be (i N) in 1..65536")
                                        end;
                                        false -> case (Opstr =:= "l.icache.flush") of
                                            true -> T0 = case (is_list(Args) andalso Args =/= []) of
                                                true -> xa_air_v_op_type(al_nth(0, Args), Valtbl);
                                                false -> nil
                                            end,
                                            T1 = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                true -> xa_air_v_op_type(al_nth(1, Args), Valtbl);
                                                false -> nil
                                            end,
                                            E1_7 = case (Ndsts =:= 0) of
                                                true -> Errs;
                                                false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.icache.flush cannot have dsts")
                                            end,
                                            E2_1 = case ((not (T0 =:= nil orelse T0 =:= [])) andalso al_truthy(xa_air_v_type_is_p(T0, "i64"))) of
                                                true -> E1_7;
                                                false -> xa_air_v_push_err(E1_7, FnName, BlkName, Src, "l.icache.flush arg0 must have type i64")
                                            end,
                                            case ((not (T1 =:= nil orelse T1 =:= [])) andalso al_truthy(xa_air_v_type_is_p(T1, "i64"))) of
                                                true -> E2_1;
                                                false -> xa_air_v_push_err(E2_1, FnName, BlkName, Src, "l.icache.flush arg1 must have type i64")
                                            end;
                                            false -> case (Opstr =:= "l.isa") of
                                                true -> xa_air_v_check_isa_inst(Inst, Valtbl, FnName, BlkName, Errs);
                                                false -> Errs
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

%% True for opcodes handled by xa-air-v-check-inst-typing-sys.
% -spec xa_air_v_typing_sys_op_p(any()) -> boolean().
xa_air_v_typing_sys_op_p(Opstr) ->
    case (Opstr =:= "l.sys") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Opstr =:= "l.memcpy") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Opstr =:= "l.memset") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xa_air_v_any_call_op_p(Opstr)
                    end
            end
    end.

%% System, memory-copy, memory-set, and call ops.
xa_air_v_check_inst_typing_sys(Inst, Valtbl, Blocks, DataMap, FnMap, PrivP, FnName, BlkName, Errs) ->
    Opstr = al_str(xa_air_inst_op(Inst)),
    Args = xa_air_inst_args(Inst),
    Dsts = xa_air_inst_dsts(Inst),
    Src = xa_air_inst_src(Inst),
    Ndsts = xa_list_len(Dsts),
    D0ty = case (is_list(Dsts) andalso Dsts =/= []) of
        true -> xa_air_v_dst_type(al_car(Dsts));
        false -> nil
    end,
    case (Opstr =:= "l.sys") of
        true -> A0 = case (is_list(Args) andalso Args =/= []) of
            true -> al_nth(0, Args);
            false -> nil
        end,
        E1 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "i64"))) of
            true -> Errs;
            false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.sys must produce 1 i64 dst")
        end,
        E2 = case (not (xa_air_v_op_tag(A0) =:= 'imm-sym')) of
            true -> xa_air_v_push_err(E1, FnName, BlkName, Src, "l.sys arg0 must be syscall symbol");
            false -> case (not al_truthy(xa_air_v_known_sys_p(al_str(xa_air_v_op_arg1(A0))))) of
                true -> xa_air_v_push_err(
                    E1,
                    FnName,
                    BlkName,
                    Src,
                    ("Unknown syscall name in l.sys: " ++ al_str(xa_air_v_op_arg1(A0)))
                );
                false -> E1
            end
        end,
        case (is_list(Args) andalso Args =/= []) of
            true -> xa_air_v_check_all_args_i64_or_ptr(al_cdr(Args), Valtbl, FnName, BlkName, Src, Opstr, E2);
            false -> E2
        end;
        false -> case (Opstr =:= "l.memcpy") of
            true -> DstOp = case (is_list(Args) andalso Args =/= []) of
                true -> al_nth(0, Args);
                false -> nil
            end,
            SrcOp = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                true -> al_nth(1, Args);
                false -> nil
            end,
            Dty = xa_air_v_op_type(DstOp, Valtbl),
            Sty = xa_air_v_op_type(SrcOp, Valtbl),
            Nty = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(al_cdr(Args)))) of
                true -> xa_air_v_op_type(al_nth(2, Args), Valtbl);
                false -> nil
            end,
            E1_1 = case (Ndsts =:= 0) of
                true -> Errs;
                false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.memcpy cannot have dsts")
            end,
            E2_1 = case ((not (Dty =:= nil orelse Dty =:= [])) andalso al_truthy(xa_air_v_type_is_p(Dty, "ptr"))) of
                true -> E1_1;
                false -> xa_air_v_push_err(E1_1, FnName, BlkName, Src, "l.memcpy dst must be ptr")
            end,
            E2b = case al_truthy(xa_air_v_op_immutable_p(DstOp, Valtbl, Blocks)) of
                true -> xa_air_v_push_err(E2_1, FnName, BlkName, Src, "l.memcpy dst cannot be immutable or constant");
                false -> E2_1
            end,
            E3 = case ((not (Sty =:= nil orelse Sty =:= [])) andalso al_truthy(xa_air_v_type_is_p(Sty, "ptr"))) of
                true -> E2b;
                false -> xa_air_v_push_err(E2b, FnName, BlkName, Src, "l.memcpy src must be ptr")
            end,
            case ((not (Nty =:= nil orelse Nty =:= [])) andalso al_truthy(xa_air_v_type_is_p(Nty, "i64"))) of
                true -> E3;
                false -> xa_air_v_push_err(E3, FnName, BlkName, Src, "l.memcpy size must be i64")
            end;
            false -> case (Opstr =:= "l.memset") of
                true -> DstOp_1 = case (is_list(Args) andalso Args =/= []) of
                    true -> al_nth(0, Args);
                    false -> nil
                end,
                Dty_1 = xa_air_v_op_type(DstOp_1, Valtbl),
                Bty = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                    true -> xa_air_v_op_type(al_nth(1, Args), Valtbl);
                    false -> nil
                end,
                Nty_1 = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(al_cdr(Args)))) of
                    true -> xa_air_v_op_type(al_nth(2, Args), Valtbl);
                    false -> nil
                end,
                E1_2 = case (Ndsts =:= 0) of
                    true -> Errs;
                    false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.memset cannot have dsts")
                end,
                E2_2 = case ((not (Dty_1 =:= nil orelse Dty_1 =:= [])) andalso al_truthy(xa_air_v_type_is_p(Dty_1, "ptr"))) of
                    true -> E1_2;
                    false -> xa_air_v_push_err(E1_2, FnName, BlkName, Src, "l.memset dst must be ptr")
                end,
                E2b_1 = case al_truthy(xa_air_v_op_immutable_p(DstOp_1, Valtbl, Blocks)) of
                    true -> xa_air_v_push_err(E2_2, FnName, BlkName, Src, "l.memset dst cannot be immutable or constant");
                    false -> E2_2
                end,
                E3_1 = case ((not (Bty =:= nil orelse Bty =:= [])) andalso
                    (al_truthy(xa_air_v_type_is_p(Bty, "i64")) orelse al_truthy(xa_air_v_type_is_p(Bty, "i8")))) of
                    true -> E2b_1;
                    false -> xa_air_v_push_err(E2b_1, FnName, BlkName, Src, "l.memset byte must be i64 or i8")
                end,
                case ((not (Nty_1 =:= nil orelse Nty_1 =:= [])) andalso al_truthy(xa_air_v_type_is_p(Nty_1, "i64"))) of
                    true -> E3_1;
                    false -> xa_air_v_push_err(E3_1, FnName, BlkName, Src, "l.memset size must be i64")
                end;
                false -> case al_truthy(xa_air_v_any_call_op_p(Opstr)) of
                    true -> case ((Opstr =:= "call.ext") orelse (Opstr =:= "call.ext.raw")) of
                        true -> xa_air_v_check_inst_types_call_ext_hook(Opstr, Args, Dsts, Valtbl, FnName, BlkName, Src, Errs);
                        false ->
                            Mvc = xa_air_v_count_mv_dsts(Dsts, 0, 0),
                            E0 = xa_air_v_check_mv_counts(al_car(Mvc), al_cdr(Mvc), (Opstr ++ " result"), FnName, BlkName, Src, Errs),
                            Xargs = case (Opstr =:= "call.rt") of
                                true -> case ((xa_air_v_callee_name(Args) =:= "rt_b_funcall") andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    al_pairp(al_cdr(Args))) of
                                    true -> al_cdr(al_cdr(Args));
                                    false -> nil
                                end;
                                false -> case (is_list(Args) andalso Args =/= []) of
                                    true -> al_cdr(Args);
                                    false -> nil
                                end
                            end,
                            Exqw = case (Xargs =:= nil orelse Xargs =:= []) of
                                true -> 0;
                                false -> xa_air_v_extra_qwords_ops(Xargs, Valtbl, 0, 0, 0)
                            end,
                            E1_3 = xa_air_v_check_extra_args(Exqw, Opstr, FnName, BlkName, Src, E0),
                            case ((Opstr =:= "call") orelse (Opstr =:= "call.u")) of
                                true ->
                                    Cname = xa_air_v_callee_name(Args),
                                    Callee = case (Cname =:= nil orelse Cname =:= []) of
                                        true -> nil;
                                        false -> xa_sb_get_val(Cname, FnMap)
                                    end,
                                    case (Callee =:= nil orelse Callee =:= []) of
                                        true -> E1_3;
                                        false ->
                                            E2_3 = xa_air_v_check_call_sig_args(
                                                al_cdr(Args),
                                                xa_air_fn_params(Callee),
                                                0,
                                                Cname,
                                                Valtbl,
                                                FnName,
                                                BlkName,
                                                Src,
                                                Opstr,
                                                E1_3
                                            ),
                                            xa_air_v_check_call_sig_rets(
                                                Dsts,
                                                xa_air_fn_rets(Callee),
                                                0,
                                                Cname,
                                                FnName,
                                                BlkName,
                                                Src,
                                                Opstr,
                                                E2_3
                                            )
                                    end;
                                false -> E1_3
                            end
                    end;
                    false -> Errs
                end
            end
        end
    end.

%% Check that a uniform-result operation defines only values of the requested type.
xa_air_v_uniform_dsts_p(Dsts, Ty) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(al_car(Dsts)), Ty)) of
            true -> xa_air_v_uniform_dsts_p(al_cdr(Dsts), Ty);
            false -> nil
        end
    end.

%% Validate operands before they cross a boxed ABI, including the kind of static-data references.
xa_air_v_operands_typed_p(Args, Ty, Valtbl, DataMap) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false -> case al_truthy(case (Ty =:= "val") of
            true -> xa_air_v_op_is_val_p(al_car(Args), Valtbl, DataMap);
            false -> xa_air_v_type_is_p(xa_air_v_op_type(al_car(Args), Valtbl), Ty)
        end) of
            true -> xa_air_v_operands_typed_p(al_cdr(Args), Ty, Valtbl, DataMap);
            false -> nil
        end
    end.

%% Match the 45 canonical __acr_b_* builtin closure symbols emitted by xa-acr-pass.
% local
xa_air_v_acr_clo_target_p(Name) ->
    case al_truthy(string_eq_at(Name, 0, "__acr_b_")) of
        true ->
            begin
                S = al_sub(Name, 8, al_len(Name)),
                ((S =:= "self") orelse
                    (S =:= "spawn") orelse
                    (S =:= "send") orelse
                    (S =:= "recv") orelse
                    (S =:= "recv_timeout") orelse
                    (S =:= "recv_mbox_raw") orelse
                    (S =:= "monitor") orelse
                    (S =:= "read_file") orelse
                    (S =:= "write_file") orelse
                    (S =:= "append_file") orelse
                    (S =:= "bytes_write_file") orelse
                    (S =:= "fd_flock") orelse
                    (S =:= "fd_fdatasync") orelse
                    (S =:= "fd_fsync_dir") orelse
                    (S =:= "sys_stat") orelse
                    (S =:= "sys_mkdir") orelse
                    (S =:= "sys_rename") orelse
                    (S =:= "sys_unlink") orelse
                    (S =:= "read_line") orelse
                    (S =:= "sys_exec") orelse
                    (S =:= "proc_spawn") orelse
                    (S =:= "proc_write") orelse
                    (S =:= "proc_read_line") orelse
                    (S =:= "proc_wait") orelse
                    (S =:= "sys_lstat") orelse
                    (S =:= "sys_readlink") orelse
                    (S =:= "sys_getcwd") orelse
                    (S =:= "sys_readdir") orelse
                    (S =:= "unix_listen") orelse
                    (S =:= "unix_connect") orelse
                    (S =:= "unix_accept") orelse
                    (S =:= "unix_read_line") orelse
                    (S =:= "unix_read_line_bounded") orelse
                    (S =:= "unix_write") orelse
                    (S =:= "unix_write_bounded") orelse
                    (S =:= "unix_close") orelse
                    (S =:= "future") orelse
                    (S =:= "force") orelse
                    (S =:= "pmap") orelse
                    (S =:= "pmap_vec") orelse
                    (S =:= "pfold") orelse
                    (S =:= "par_run") orelse
                    (S =:= "node_listen") orelse
                    (S =:= "node_connect") orelse
                    (S =:= "shm_ring_call"))
            end;
        false -> nil
    end.

%% Require a known local target, or a capture-free registered builtin, ACR builtin, or XAO sibling.
xa_air_v_boxed_clo_target_p(Args, FnMap) ->
    Name = xa_air_v_op_arg1(al_car(Args)),
    case (not is_list(Name)) of
        true -> nil;
        false ->
            Alias = string_eq_at(Name, 0, "__xa_b_"),
            Fn = xa_air_v_clo_local(Name, FnMap),
            case (Fn =:= nil orelse Fn =:= []) of
                true ->
                    case al_null(al_cdr(Args)) of
                        true ->
                            case xa_air_v_acr_clo_target_p(Name) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case (not al_null(xa_air_v_clo_ext(Name, FnMap))) of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            begin
                                                Bi = xa_builtin_info(
                                                    case al_truthy(Alias) of
                                                        true -> al_sub(Name, 7, al_len(Name));
                                                        false -> Name
                                                    end
                                                ),
                                                ((is_list(Bi) andalso Bi =/= []) andalso (not al_null(al_nth(2, Bi))))
                                            end
                                    end
                            end;
                        false -> nil
                    end;
                false -> true
            end
    end.

%% Resolve an explicit struct layout to the ABI type of its fields.
xa_air_v_struct_field_type(Op) ->
    case (xa_air_v_op_tag(Op) =:= 'imm-kind') of
        true ->
            K = xa_air_v_op_arg1(Op),
            case (K =:= "raw-i64-struct") of
                true -> "i64";
                false -> case (K =:= "raw-f64-struct") of
                    true -> "f64";
                    false -> case ((K =:= "struct") orelse (K =:= "vec")) of
                        true -> "val";
                        false -> nil
                    end
                end
            end;
        false -> nil
    end.

%% Match construction and field access to the tagged or raw struct layout.
xa_air_v_struct_typing_p(Op, Args, Dsts, Valtbl, DataMap) ->
    NewP = (Op =:= "h.struct.new"),
    KindP = case al_truthy(NewP) of
        true -> (xa_air_v_op_tag(al_car(Args)) =:= 'imm-kind');
        false -> (xa_list_len(Args) =:= 3)
    end,
    Field = case al_truthy(KindP) of
        true -> xa_air_v_struct_field_type(al_car(Args));
        false -> "val"
    end,
    Rem = case al_truthy(KindP) of
        true -> al_cdr(Args);
        false -> Args
    end,
    case (not (Field =:= nil orelse Field =:= [])) of
        true ->
            case (is_list(Dsts) andalso Dsts =/= []) of
                true ->
                    case al_null(al_cdr(Dsts)) of
                        true ->
                            case al_truthy(xa_air_v_uniform_dsts_p(
                                Dsts,
                                case al_truthy(NewP) of
                                    true -> "val";
                                    false -> Field
                                end
                            )) of
                                true ->
                                    case al_truthy(NewP) of
                                        true -> xa_air_v_operands_typed_p(Rem, Field, Valtbl, DataMap);
                                        false ->
                                            case (is_list(Rem) andalso Rem =/= []) of
                                                true ->
                                                    case al_pairp(al_cdr(Rem)) of
                                                        true ->
                                                            case al_null(al_cdr(al_cdr(Rem))) of
                                                                true ->
                                                                    case al_truthy(xa_air_v_op_is_val_p(al_car(Rem), Valtbl, DataMap)) of
                                                                        true ->
                                                                            begin
                                                                                Idx = xa_air_v_op_type(al_nth(1, Rem), Valtbl),
                                                                                case xa_air_v_type_is_p(Idx, "val") of
                                                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                    _ ->
                                                                                        xa_air_v_type_is_p(Idx, "i64")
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
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Match boxed closure ABI, structured control results, and machine intrinsic types.
%% Generic instruction validation also checks opcode arity and operand shape.
xa_air_v_extra_typing_p(Op, Args, Dsts, Valtbl, DataMap, FnMap) ->
    case ((Op =:= "call.clo") orelse (Op =:= "h.mv.call")) of
        true -> case (is_list(Args) andalso Args =/= []) of
            true ->
                case al_truthy(xa_air_v_uniform_dsts_p(Dsts, "val")) of
                    true ->
                        xa_air_v_operands_typed_p(Args, "val", Valtbl, DataMap);
                    false -> nil
                end;
            false -> nil
        end;
        false -> case (Op =:= "h.clo.new") of
            true -> case (is_list(Args) andalso Args =/= []) of
                true ->
                    case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') of
                        true ->
                            case (is_list(Dsts) andalso Dsts =/= []) of
                                true ->
                                    case al_null(al_cdr(Dsts)) of
                                        true ->
                                            case al_truthy(xa_air_v_uniform_dsts_p(Dsts, "val")) of
                                                true ->
                                                    case al_truthy(xa_air_v_operands_typed_p(al_cdr(Args), "val", Valtbl, DataMap)) of
                                                        true ->
                                                            xa_air_v_boxed_clo_target_p(Args, FnMap);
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
            false -> case ((Op =:= "h.struct.new") orelse (Op =:= "h.struct.get")) of
                true -> xa_air_v_struct_typing_p(Op, Args, Dsts, Valtbl, DataMap);
                false -> case (Op =:= "h.case") of
                    true -> case (is_list(Args) andalso Args =/= []) of
                        true ->
                            case al_truthy(xa_air_v_op_is_val_p(al_car(Args), Valtbl, DataMap)) of
                                true ->
                                    xa_air_v_uniform_dsts_p(Dsts, "val");
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case (Op =:= "h.catch.enter") of
                        true -> ((Dsts =:= nil orelse Dsts =:= []) andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            al_null(al_cdr(Args)) andalso
                            (xa_air_v_op_tag(al_car(Args)) =:= 'blk-ref'));
                        false -> case (Op =:= "h.catch.exit") of
                            true -> case (Dsts =:= nil orelse Dsts =:= []) of
                                true ->
                                    xa_air_v_operands_typed_p(Args, "val", Valtbl, DataMap);
                                false -> nil
                            end;
                            false -> case (Op =:= "h.fuel") of
                                true -> case (Dsts =:= nil orelse Dsts =:= []) of
                                    true ->
                                        case (Args =:= nil orelse Args =:= []) of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                xa_air_v_type_is_p(xa_air_v_op_type(al_car(Args), Valtbl), "i64")
                                        end;
                                    false -> nil
                                end;
                                false -> case ((Op =:= "h.arena.enter") orelse (Op =:= "l.spin-hint")) of
                                    true -> ((Dsts =:= nil orelse Dsts =:= []) andalso (Args =:= nil orelse Args =:= []));
                                    false -> case (Op =:= "l.cycles") of
                                        true -> case (Args =:= nil orelse Args =:= []) of
                                            true ->
                                                case (is_list(Dsts) andalso Dsts =/= []) of
                                                    true ->
                                                        case al_null(al_cdr(Dsts)) of true -> xa_air_v_uniform_dsts_p(Dsts, "i64"); false -> nil end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                        false -> case (Op =:= "l.cpu.has") of
                                            true -> case (is_list(Args) andalso Args =/= []) of
                                                true ->
                                                    case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') of
                                                        true ->
                                                            case (is_list(Dsts) andalso Dsts =/= []) of
                                                                true ->
                                                                    case al_null(al_cdr(Dsts)) of
                                                                        true ->
                                                                            begin
                                                                                Ty = xa_air_v_dst_type(al_car(Dsts)),
                                                                                case xa_air_v_type_is_p(Ty, "b1") of
                                                                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                                    _ ->
                                                                                        xa_air_v_raw_int_type_p(Ty)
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

%% Identify the boxed control and machine operations checked by the extra typing rules.
xa_air_v_extra_typing_op_p(Op) ->
    ((Op =:= "call.clo") orelse
        (Op =:= "h.mv.call") orelse
        (Op =:= "h.clo.new") orelse
        (Op =:= "h.struct.new") orelse
        (Op =:= "h.struct.get") orelse
        (Op =:= "h.case") orelse
        (Op =:= "h.catch.enter") orelse
        (Op =:= "h.catch.exit") orelse
        (Op =:= "h.fuel") orelse
        (Op =:= "h.arena.enter") orelse
        (Op =:= "l.spin-hint") orelse
        (Op =:= "l.cycles") orelse
        (Op =:= "l.cpu.has")).

%% Dispatch operand, result and call-signature checks, rejecting operations without a typing rule.
xa_air_v_check_inst_typing(Inst, Valtbl, Blocks, DataMap, FnMap, PrivP, FnName, BlkName, Errs) ->
    Opstr = al_str(xa_air_inst_op(Inst)),
    case (Opstr =:= "l.fence") of
        true -> case al_null(xa_air_inst_dsts(Inst)) of
            true -> Errs;
            false -> xa_air_v_push_err(Errs, FnName, BlkName, xa_air_inst_src(Inst), "l.fence cannot have dsts")
        end;
        false -> case al_truthy(xa_air_v_typing_mem_op_p(Opstr)) of
            true -> xa_air_v_check_inst_typing_mem(Inst, Valtbl, Blocks, DataMap, FnMap, PrivP, FnName, BlkName, Errs);
            false -> case al_truthy(xa_air_v_typing_conv_op_p(Opstr)) of
                true -> xa_air_v_check_inst_typing_conv(Inst, Valtbl, Blocks, DataMap, FnMap, PrivP, FnName, BlkName, Errs);
                false -> case al_truthy(xa_air_v_typing_cmp_op_p(Opstr)) of
                    true -> xa_air_v_check_inst_typing_cmp(Inst, Valtbl, Blocks, DataMap, FnMap, PrivP, FnName, BlkName, Errs);
                    false -> case al_truthy(xa_air_v_typing_h_op_p(Opstr)) of
                        true -> xa_air_v_check_inst_typing_h(Inst, Valtbl, Blocks, DataMap, FnMap, PrivP, FnName, BlkName, Errs);
                        false -> case al_truthy(xa_air_v_typing_vec_a_op_p(Opstr)) of
                            true -> xa_air_v_check_inst_typing_vec_a(Inst, Valtbl, Blocks, DataMap, FnMap, PrivP, FnName, BlkName, Errs);
                            false -> case al_truthy(xa_air_v_typing_vec_b_op_p(Opstr)) of
                                true -> xa_air_v_check_inst_typing_vec_b(Inst, Valtbl, Blocks, DataMap, FnMap, PrivP, FnName, BlkName, Errs);
                                false -> case al_truthy(xa_air_v_typing_misc_op_p(Opstr)) of
                                    true -> xa_air_v_check_inst_typing_misc(Inst, Valtbl, Blocks, DataMap, FnMap, PrivP, FnName, BlkName, Errs);
                                    false -> case al_truthy(xa_air_v_typing_w13_op_p(Opstr)) of
                                        true -> xa_air_v_check_inst_typing_w13(Inst, Valtbl, FnName, BlkName, Errs);
                                        false -> case ((Opstr =:= "l.tc.load") orelse (Opstr =:= "l.tc.store")) of
                                            true -> xa_air_v_check_tc_op(
                                                Opstr,
                                                xa_air_inst_args(Inst),
                                                xa_air_inst_dsts(Inst),
                                                Valtbl,
                                                PrivP,
                                                FnName,
                                                BlkName,
                                                xa_air_inst_src(Inst),
                                                Errs
                                            );
                                            false -> case al_truthy(xa_air_v_extra_typing_op_p(Opstr)) of
                                                true -> case al_truthy(xa_air_v_extra_typing_p(
                                                    Opstr,
                                                    xa_air_inst_args(Inst),
                                                    xa_air_inst_dsts(Inst),
                                                    Valtbl,
                                                    DataMap,
                                                    FnMap
                                                )) of
                                                    true ->
                                                        case al_truthy(xa_air_v_any_call_op_p(Opstr)) of
                                                            true -> xa_air_v_check_inst_typing_sys(Inst, Valtbl, Blocks, DataMap, FnMap, PrivP, FnName, BlkName, Errs);
                                                            false -> Errs
                                                        end;
                                                    false ->
                                                        xa_air_v_push_err(
                                                            Errs,
                                                            FnName,
                                                            BlkName,
                                                            xa_air_inst_src(Inst),
                                                            ("Invalid operands or destinations for " ++ Opstr)
                                                        )
                                                end;
                                                false -> case al_truthy(xa_air_v_typing_sys_op_p(Opstr)) of
                                                    true -> xa_air_v_check_inst_typing_sys(Inst, Valtbl, Blocks, DataMap, FnMap, PrivP, FnName, BlkName, Errs);
                                                    false -> xa_air_v_push_err(
                                                        Errs,
                                                        FnName,
                                                        BlkName,
                                                        xa_air_inst_src(Inst),
                                                        ("No typing rule for AIR opcode " ++ Opstr)
                                                    )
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

%% Validate that every argument of call.ext/call.ext.raw is a raw machine scalar (never val), and variadic tail args are promoted (i64/ptr/f64).
xa_air_v_check_ext_args(Cargs, Idx, Nfixed, Valtbl, FnName, BlkName, Src, Opstr, Errs) ->
    case (Cargs =:= nil orelse Cargs =:= []) of
        true -> Errs;
        false ->
            A = al_car(Cargs),
            Aty = xa_air_v_op_type(A, Valtbl),
            RawOk = case (not (Aty =:= nil orelse Aty =:= [])) of
                true ->
                    case xa_air_v_type_is_p(Aty, "i64") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case xa_air_v_type_is_p(Aty, "ptr") of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case xa_air_v_type_is_p(Aty, "f64") of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            xa_air_v_type_is_p(Aty, "f32")
                                    end
                            end
                    end;
                false -> nil
            end,
            E1 = case al_truthy(RawOk) of
                true -> Errs;
                false ->
                    xa_air_v_push_err(
                        Errs,
                        FnName,
                        BlkName,
                        Src,
                        (Opstr ++ " arg must be raw i64/ptr/f64/f32 (never val)")
                    )
            end,
            E2 = case ((Nfixed > 0) andalso
                (Idx >= Nfixed) andalso
                (not (Aty =:= nil orelse Aty =:= [])) andalso
                al_truthy(xa_air_v_type_is_p(Aty, "f32"))) of
                true ->
                    xa_air_v_push_err(
                        E1,
                        FnName,
                        BlkName,
                        Src,
                        (Opstr ++ " variadic arg must be promoted (i64/ptr/f64, not f32)")
                    );
                false -> E1
            end,
            xa_air_v_check_ext_args(
                al_cdr(Cargs),
                al_wrap((Idx + 1)),
                Nfixed,
                Valtbl,
                FnName,
                BlkName,
                Src,
                Opstr,
                E2
            )
    end.

%% Validate call.ext / call.ext.raw metadata (sym name, non-negative i nfixed), raw args, and optional single raw return.
xa_air_v_check_ext_call(Args, Dsts, Valtbl, FnName, BlkName, Src, Opstr, Errs) ->
    A0 = case (is_list(Args) andalso Args =/= []) of
        true -> al_car(Args);
        false -> nil
    end,
    A1 = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
        true -> al_nth(1, Args);
        false -> nil
    end,
    E0 = case ((not (A0 =:= nil orelse A0 =:= [])) andalso (xa_air_v_op_tag(A0) =:= 'imm-sym')) of
        true -> Errs;
        false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, (Opstr ++ " arg0 must be (sym C_NAME)"))
    end,
    NfOk = ((not (A1 =:= nil orelse A1 =:= [])) andalso
        (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
        is_number(xa_air_v_op_arg1(A1)) andalso
        (xa_air_v_op_arg1(A1) >= 0)),
    Nfixed = case al_truthy(NfOk) of
        true -> xa_air_v_op_arg1(A1);
        false -> 0
    end,
    E1 = case al_truthy(NfOk) of
        true -> E0;
        false -> xa_air_v_push_err(E0, FnName, BlkName, Src, (Opstr ++ " arg1 must be non-negative (i nfixed)"))
    end,
    E2 = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_pairp(al_cdr(Dsts))) of
        true -> xa_air_v_push_err(E1, FnName, BlkName, Src, (Opstr ++ " supports at most 1 return value"));
        false -> case (is_list(Dsts) andalso Dsts =/= []) of
            true -> Rty = xa_air_v_dst_type(al_car(Dsts)),
            case (al_truthy(xa_air_v_type_is_p(Rty, "i64")) orelse
                al_truthy(xa_air_v_type_is_p(Rty, "ptr")) orelse
                al_truthy(xa_air_v_type_is_p(Rty, "f64")) orelse
                al_truthy(xa_air_v_type_is_p(Rty, "f32"))) of
                true -> E1;
                false ->
                    xa_air_v_push_err(
                        E1,
                        FnName,
                        BlkName,
                        Src,
                        (Opstr ++ " return must be raw i64/ptr/f64/f32 (never val)")
                    )
            end;
            false -> E1
        end
    end,
    Cargs = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
        true -> al_cdr(al_cdr(Args));
        false -> nil
    end,
    xa_air_v_check_ext_args(Cargs, 0, Nfixed, Valtbl, FnName, BlkName, Src, Opstr, E2).

%% Verifies instruction operand/result types across arithmetic, memory, control, and call operations.
xa_air_v_check_inst_types_call_ext_hook(Opstr, Args, Dsts, Valtbl, FnName, BlkName, Src, Errs) ->
    case ((Opstr =:= "call.ext") orelse (Opstr =:= "call.ext.raw")) of
        true -> xa_air_v_check_ext_call(Args, Dsts, Valtbl, FnName, BlkName, Src, Opstr, Errs);
        false -> Errs
    end.

%% Computes a feature bitmask (ptr, young, unique) over a parameter list to gate optional verifier passes.
xa_air_v_params_feat_mask(Params, Valtbl, Mask) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Mask;
        false ->
            P = al_car(Params),
            Nm = xa_air_v_param_name(P),
            Ty = xa_air_v_param_type(P),
            Facts = xa_air_v_param_facts(P),
            Vty = xa_air_v_val_type(Nm, Valtbl),
            Vfacts = xa_air_v_val_facts(Nm, Valtbl),
            B2 = case (al_truthy(xa_air_v_type_is_p(Ty, "ptr")) orelse al_truthy(xa_air_v_type_is_p(Vty, "ptr"))) of
                true -> 2;
                false -> 0
            end,
            B4 = case (al_truthy(xa_air_v_has_fact_p(Facts, "young")) orelse
                al_truthy(xa_air_v_has_fact_p(Vfacts, "young"))) of
                true -> 4;
                false -> 0
            end,
            B16 = case (al_truthy(xa_air_v_has_fact_p(Facts, "unique")) orelse
                al_truthy(xa_air_v_has_fact_p(Vfacts, "unique"))) of
                true -> 16;
                false -> 0
            end,
            xa_air_v_params_feat_mask(al_cdr(Params), Valtbl, (Mask bor ((B2 bor B4) bor B16)))
    end.

%% Validates block parameters for SSA uniqueness, valid types/facts, valtbl consistency, and entry unique bans.
xa_air_v_reg_check_blk_params(Params, B, Valtbl, SeenDefs, Fmask, FnName, BlkName, Errs) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> [SeenDefs, Errs, Fmask];
        false ->
            P = al_car(Params),
            Nm = xa_air_v_param_name(P),
            Ty = xa_air_v_param_type(P),
            Facts = xa_air_v_param_facts(P),
            E0 = case (not al_truthy(xa_sb_has_p(Nm, SeenDefs))) of
                true -> Errs;
                false -> xa_air_v_push_err(Errs, FnName, BlkName, nil, ("Duplicate SSA definition of " ++ al_str(Nm)))
            end,
            Ns = case (not al_truthy(xa_sb_has_p(Nm, SeenDefs))) of
                true -> xa_sb_put(Nm, [Ty, B, -1], SeenDefs);
                false -> SeenDefs
            end,
            E1 = case al_truthy(xa_air_type_valid_p(Ty)) of
                true -> E0;
                false ->
                    xa_air_v_push_err(
                        E0,
                        FnName,
                        BlkName,
                        nil,
                        xa_cat4("Invalid block param type on ", al_str(Nm), ": ", format_sexp(Ty))
                    )
            end,
            E2 = xa_air_v_check_facts_list(Facts, FnName, BlkName, nil, ("block param " ++ al_str(Nm)), E1),
            Ve = xa_air_v_val_entry(Nm, Valtbl),
            E2u = case ((B =:= 0) andalso
                (al_truthy(xa_air_v_has_fact_p(Facts, "unique")) orelse
                    ((not (Ve =:= nil orelse Ve =:= [])) andalso
                        al_truthy(xa_air_v_has_fact_p(al_nth(2, Ve), "unique"))))) of
                true ->
                    xa_air_v_push_err(
                        E2,
                        FnName,
                        BlkName,
                        nil,
                        ("Entry block param " ++ (al_str(Nm) ++ " cannot carry imported unique fact"))
                    );
                false -> E2
            end,
            E3 = case (Ve =:= nil orelse Ve =:= []) of
                true -> xa_air_v_push_err(E2u, FnName, BlkName, nil, ("Block param missing from valtbl: " ++ al_str(Nm)));
                false -> case (((not al_truthy(xa_air_type_valid_p(Ty))) orelse
                        (not al_truthy(xa_air_type_valid_p(al_nth(1, Ve)))) orelse
                        al_truthy(xa_air_type_eq_p(Ty, al_nth(1, Ve)))) andalso
                    (al_nth(3, Ve) =:= B) andalso
                    ((al_nth(4, Ve) < 0) orelse (al_str(al_nth(5, Ve)) =:= "param"))) of
                    true -> E2u;
                    false -> xa_air_v_push_err(
                        E2u,
                        FnName,
                        BlkName,
                        nil,
                        ("valtbl metadata mismatch for block param " ++ al_str(Nm))
                    )
                end
            end,
            B2 = case (al_truthy(xa_air_v_type_is_p(Ty, "ptr")) orelse
                ((not (Ve =:= nil orelse Ve =:= [])) andalso
                    al_truthy(xa_air_v_type_is_p(al_nth(1, Ve), "ptr")))) of
                true -> 2;
                false -> 0
            end,
            B4 = case (al_truthy(xa_air_v_has_fact_p(Facts, "young")) orelse
                ((not (Ve =:= nil orelse Ve =:= [])) andalso
                    al_truthy(xa_air_v_has_fact_p(al_nth(2, Ve), "young")))) of
                true -> 4;
                false -> 0
            end,
            B16 = case (al_truthy(xa_air_v_has_fact_p(Facts, "unique")) orelse
                ((not (Ve =:= nil orelse Ve =:= [])) andalso
                    al_truthy(xa_air_v_has_fact_p(al_nth(2, Ve), "unique")))) of
                true -> 16;
                false -> 0
            end,
            Nmask = (Fmask bor ((B2 bor B4) bor B16)),
            xa_air_v_reg_check_blk_params(al_cdr(Params), B, Valtbl, Ns, Nmask, FnName, BlkName, E3)
    end.

%% Validates instruction destinations for SSA uniqueness, valid types, valtbl consistency, and feature flags.
xa_air_v_reg_check_dsts(Dsts, B, I, Valtbl, SeenDefs, Fmask, FnName, BlkName, Src, Errs) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> [SeenDefs, Errs, Fmask];
        false ->
            D = al_car(Dsts),
            Nm = xa_air_v_dst_name(D),
            Ty = xa_air_v_dst_type(D),
            E0 = case (not al_truthy(xa_sb_has_p(Nm, SeenDefs))) of
                true -> Errs;
                false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, ("Duplicate SSA definition of " ++ al_str(Nm)))
            end,
            Ns = case (not al_truthy(xa_sb_has_p(Nm, SeenDefs))) of
                true -> xa_sb_put(Nm, [Ty, B, I], SeenDefs);
                false -> SeenDefs
            end,
            E1 = case al_truthy(xa_air_type_valid_p(Ty)) of
                true -> E0;
                false ->
                    xa_air_v_push_err(
                        E0,
                        FnName,
                        BlkName,
                        Src,
                        xa_cat4("Invalid dst type on ", al_str(Nm), ": ", format_sexp(Ty))
                    )
            end,
            Ve = xa_air_v_val_entry(Nm, Valtbl),
            E2 = case (Ve =:= nil orelse Ve =:= []) of
                true -> xa_air_v_push_err(E1, FnName, BlkName, Src, ("Dst variable missing from valtbl: " ++ al_str(Nm)));
                false -> case (((not al_truthy(xa_air_type_valid_p(Ty))) orelse
                        (not al_truthy(xa_air_type_valid_p(al_nth(1, Ve)))) orelse
                        al_truthy(xa_air_type_eq_p(Ty, al_nth(1, Ve)))) andalso
                    (al_nth(3, Ve) =:= B) andalso
                    (al_nth(4, Ve) =:= I)) of
                    true -> E1;
                    false -> xa_air_v_push_err(E1, FnName, BlkName, Src, ("valtbl metadata mismatch for dst " ++ al_str(Nm)))
                end
            end,
            B2 = case (al_truthy(xa_air_v_type_is_p(Ty, "ptr")) orelse
                ((not (Ve =:= nil orelse Ve =:= [])) andalso
                    al_truthy(xa_air_v_type_is_p(al_nth(1, Ve), "ptr")))) of
                true -> 2;
                false -> 0
            end,
            B4 = case ((not (Ve =:= nil orelse Ve =:= [])) andalso
                al_truthy(xa_air_v_has_fact_p(al_nth(2, Ve), "young"))) of
                true -> 4;
                false -> 0
            end,
            B16 = case ((not (Ve =:= nil orelse Ve =:= [])) andalso
                al_truthy(xa_air_v_has_fact_p(al_nth(2, Ve), "unique"))) of
                true -> 16;
                false -> 0
            end,
            Nmask = (Fmask bor ((B2 bor B4) bor B16)),
            xa_air_v_reg_check_dsts(al_cdr(Dsts), B, I, Valtbl, Ns, Nmask, FnName, BlkName, Src, E2)
    end.

%% Rejects unique facts attached to destinations of h.const, h.refine, or imm-data operations.
xa_air_v_check_unique_const_dsts(Dsts, Valtbl, FnName, BlkName, Src, Errs) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> Errs;
        false ->
            Nm = xa_air_v_dst_name(al_car(Dsts)),
            Facts = xa_air_v_val_facts(Nm, Valtbl),
            case al_truthy(xa_air_v_has_fact_p(Facts, "unique")) of
                true ->
                    xa_air_v_check_unique_const_dsts(
                        al_cdr(Dsts),
                        Valtbl,
                        FnName,
                        BlkName,
                        Src,
                        xa_air_v_push_err(
                            Errs,
                            FnName,
                            BlkName,
                            Src,
                            ("Illegal unique fact on constant/refined value " ++ al_str(Nm))
                        )
                    );
                false -> xa_air_v_check_unique_const_dsts(al_cdr(Dsts), Valtbl, FnName, BlkName, Src, Errs)
            end
    end.

%% Rejects unique facts attached to destinations of non-allocating instructions.
xa_air_v_check_unique_nonalloc_dsts(Dsts, Opstr, Valtbl, FnName, BlkName, Src, Errs) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> Errs;
        false ->
            Nm = xa_air_v_dst_name(al_car(Dsts)),
            Facts = xa_air_v_val_facts(Nm, Valtbl),
            case al_truthy(xa_air_v_has_fact_p(Facts, "unique")) of
                true ->
                    xa_air_v_check_unique_nonalloc_dsts(
                        al_cdr(Dsts),
                        Opstr,
                        Valtbl,
                        FnName,
                        BlkName,
                        Src,
                        xa_air_v_push_err(
                            Errs,
                            FnName,
                            BlkName,
                            Src,
                            xa_cat4("Illegal unique fact on non-allocating op ", Opstr, " value ", al_str(Nm))
                        )
                    );
                false -> xa_air_v_check_unique_nonalloc_dsts(al_cdr(Dsts), Opstr, Valtbl, FnName, BlkName, Src, Errs)
            end
    end.

%% Walks a block's instructions checking op validity, arity, prefix pinning, unique, TC, offsets, atomics, and typing.
xa_air_v_check_insts_struct(Insts, I, N, B, SeenNonRefine, Blocks, Blkidx, Valtbl, DataMap, FnMap, SeenDefs, Fmask, FnName, BlkName, PrivP, Errs) ->
    case (I >= N) of
        true -> [SeenDefs, Errs, Fmask];
        false ->
            Inst = xa_air_v_inst_at(Insts, I),
            Op = xa_air_inst_op(Inst),
            Opstr = al_str(Op),
            Args = xa_air_inst_args(Inst),
            Dsts = xa_air_inst_dsts(Inst),
            Facts = xa_air_inst_facts(Inst),
            Attrs = xa_air_inst_attrs(Inst),
            Src = xa_air_inst_src(Inst),
            Info = xa_air_op_info(Op),
            Nargs = xa_list_len(Args),
            E1 = case (Info =:= nil orelse Info =:= []) of
                true -> xa_air_v_push_err(Errs, FnName, BlkName, Src, ("Unknown instruction op " ++ Opstr));
                false ->
                    Catstr = al_str(al_nth(1, Info)),
                    MinA = al_nth(2, Info),
                    MaxA = al_nth(3, Info),
                    Ea = case (Catstr =:= "op") of
                        true -> Errs;
                        false ->
                            xa_air_v_push_err(
                                Errs,
                                FnName,
                                BlkName,
                                Src,
                                xa_cat4("Expected op category \"op\" for ", Opstr, ", got ", Catstr)
                            )
                    end,
                    Eb = case ((Nargs >= MinA) andalso
                        ((MaxA =:= nil orelse MaxA =:= []) orelse (MaxA < 0) orelse (Nargs =< MaxA))) of
                        true -> Ea;
                        false ->
                            xa_air_v_push_err(
                                Ea,
                                FnName,
                                BlkName,
                                Src,
                                xa_cat5(
                                    "Arg count mismatch for ",
                                    Opstr,
                                    ": got ",
                                    al_str(Nargs),
                                    xa_cat5(", expected [", al_str(MinA), "..", al_str(MaxA), "]")
                                )
                            )
                    end,
                    Eb
            end,
            Flags = xa_air_v_op_flags(Info),
            IsRefine = ((Opstr =:= "h.refine") orelse (not ((Flags band 4) =:= 0))),
            E2 = case (al_truthy(IsRefine) andalso al_truthy(SeenNonRefine)) of
                true ->
                    xa_air_v_push_err(
                        E1,
                        FnName,
                        BlkName,
                        Src,
                        ("Pinned op " ++ Opstr ++ " must appear only in the leading prefix of block")
                    );
                false -> E1
            end,
            NextNonRefine = case al_truthy(IsRefine) of
                true -> SeenNonRefine;
                false -> true
            end,
            Dres = xa_air_v_reg_check_dsts(Dsts, B, I, Valtbl, SeenDefs, Fmask, FnName, BlkName, Src, E2),
            Ns = al_nth(0, Dres),
            E3 = al_nth(1, Dres),
            Fmask1 = al_nth(2, Dres),
            IsCatchEnt = ((not ((Flags band 128) =:= 0)) orelse (Opstr =:= "h.catch.enter")),
            B32 = case al_truthy(IsCatchEnt) of
                true -> 32;
                false -> 0
            end,
            B64 = case ((not ((Flags band 256) =:= 0)) orelse (Opstr =:= "h.catch.exit")) of
                true -> 64;
                false -> 0
            end,
            B1 = case ((not ((Flags band 96) =:= 0)) orelse
                (Opstr =:= "h.arena.enter") orelse
                (Opstr =:= "h.arena.exit")) of
                true -> 1;
                false -> 0
            end,
            IsPtrOp = ((Opstr =:= "l.alloc") orelse
                (Opstr =:= "l.alloc.fill") orelse
                (Opstr =:= "l.addr") orelse
                (Opstr =:= "l.tag")),
            B2 = case al_truthy(IsPtrOp) of
                true -> 2;
                false -> 0
            end,
            B4 = case (al_truthy(IsPtrOp) orelse
                al_truthy(xa_air_v_wb_op_p(Opstr)) orelse
                al_truthy(xa_air_v_has_fact_p(Facts, "young")) orelse
                ((Opstr =:= "h.refine") andalso al_truthy(xa_air_v_args_have_young_fact_p(Args)))) of
                true -> 4;
                false -> 0
            end,
            B8 = case al_truthy(xa_air_v_consuming_op_p(Opstr, Flags, Attrs)) of
                true -> 8;
                false -> 0
            end,
            UniqueFactP = xa_air_v_has_fact_p(Facts, "unique"),
            B16 = case al_truthy(UniqueFactP) of
                true -> 16;
                false -> 0
            end,
            Nmask = (Fmask1 bor ((B1 bor B2) bor ((B4 bor B8) bor (B16 bor (B32 bor B64))))),
            E4a = case (Facts =:= nil orelse Facts =:= []) of
                true -> E3;
                false -> xa_air_v_check_facts_list(Facts, FnName, BlkName, Src, ("inst " ++ Opstr), E3)
            end,
            E4 = case al_null(xa_air_v_get_attr(Attrs, "ret-guard")) of
                true -> E4a;
                false ->
                    xa_air_v_push_err(
                        E4a,
                        FnName,
                        BlkName,
                        Src,
                        ("ret-guard attribute is only valid on tailcall terminators, not " ++ Opstr)
                    )
            end,
            E5 = xa_air_v_check_op_list(Args, Blocks, Blkidx, Valtbl, DataMap, FnName, BlkName, Src, IsCatchEnt, E4),
            E6 = case ((Opstr =:= "h.const") orelse
                (Opstr =:= "h.refine") orelse
                (al_truthy(xa_air_v_has_imm_data_arg_p(Args)) andalso
                    ((Opstr =:= "l.addr") orelse (Opstr =:= "l.tag") orelse (Opstr =:= "l.copy")))) of
                true -> Ea_1 = xa_air_v_check_unique_const_dsts(Dsts, Valtbl, FnName, BlkName, Src, E5),
                case al_truthy(UniqueFactP) of
                    true -> xa_air_v_push_err(Ea_1, FnName, BlkName, Src, ("Illegal unique fact on " ++ Opstr));
                    false -> Ea_1
                end;
                false -> case (not al_truthy(xa_air_v_unique_alloc_inst_p(Opstr, Args, Attrs))) of
                    true -> Ea_2 = xa_air_v_check_unique_nonalloc_dsts(Dsts, Opstr, Valtbl, FnName, BlkName, Src, E5),
                    case al_truthy(UniqueFactP) of
                        true ->
                            xa_air_v_push_err(
                                Ea_2,
                                FnName,
                                BlkName,
                                Src,
                                ("Illegal unique fact on non-allocating op " ++ Opstr)
                            );
                        false -> Ea_2
                    end;
                    false -> E5
                end
            end,
            _Th1 = case al_truthy(IsCatchEnt) of
                true ->
                    case ((Nargs =:= 1) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'blk-ref')) of
                        true -> E6;
                        false ->
                            xa_air_v_push_err(
                                E6,
                                FnName,
                                BlkName,
                                Src,
                                "h.catch.enter requires exactly 1 (blk HANDLER) argument"
                            )
                    end;
                false -> E6
            end,
            _Th2 = xa_air_v_check_ptr_mem(Opstr, Args, Dsts, Valtbl, PrivP, FnName, BlkName, Src, _Th1),
            _Th3 = xa_air_v_check_const_offset(Opstr, Args, Valtbl, Blocks, FnName, BlkName, Src, _Th2),
            _Th4 = xa_air_v_check_atomic(Opstr, Flags, Args, Attrs, Valtbl, Blocks, FnName, BlkName, Src, _Th3),
            _Th5 = xa_air_v_check_inst_typing(Inst, Valtbl, Blocks, DataMap, FnMap, PrivP, FnName, BlkName, _Th4),
            xa_air_v_check_insts_struct(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                NextNonRefine,
                Blocks,
                Blkidx,
                Valtbl,
                DataMap,
                FnMap,
                Ns,
                Nmask,
                FnName,
                BlkName,
                PrivP,
                _Th5
            )
    end.

%% Returns true when every element of a return/parameter type list is tagged `val`.
xa_air_v_all_val_types_p(Ts) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_v_type_is_p(al_car(Ts), "val")) of
            true -> xa_air_v_all_val_types_p(al_cdr(Ts));
            false -> nil
        end
    end.

%% Validates a tailcall `(attr ret-guard <kind>)` descriptor against the supported runtime guard codes.
xa_air_v_ret_guard_kind_valid_p(K) ->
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

%% Verifies that a `tailcall.rt` target with `(attr ret-guard ...)` returns tagged `val` results.
xa_air_v_rt_returns_val_p(Cname, FnMap) ->
    Callee = case (Cname =:= nil orelse Cname =:= []) of
        true -> nil;
        false -> xa_sb_get_val(Cname, FnMap)
    end,
    case (not (Callee =:= nil orelse Callee =:= [])) of
        true -> xa_air_v_all_val_types_p(xa_air_fn_rets(Callee));
        false -> case (not is_list(Cname)) of
            true -> nil;
            false -> case ((Cname =:= "rt_call_clo") orelse (Cname =:= "rt_call_clo_vec")) of
                true -> true;
                false -> case ((al_len(Cname) >= 5) andalso (al_sub(Cname, 0, 5) =:= "rt_b_")) of
                    true -> true;
                    false -> nil
                end
            end
        end
    end.

%% Checks a tail call's `(attr ret-guard K)`: `rt_tail_guard` checks and returns one tagged value, so K must be a known
%% guard kind and the caller must return exactly one `val` (not var-results).
xa_air_v_check_tailcall_rg(Rk, Opstr, FnMap, FnRets, FnName, BlkName, Src, Errs) ->
    CurFn = xa_sb_get_val(FnName, FnMap),
    VrP = case (CurFn =:= nil orelse CurFn =:= []) of
        true -> nil;
        false -> xa_air_v_has_attr_p(xa_air_fn_attrs(CurFn), "var-results")
    end,
    case (not al_truthy(xa_air_v_ret_guard_kind_valid_p(Rk))) of
        true -> xa_air_v_push_err(Errs, FnName, BlkName, Src, ("Invalid ret-guard kind on " ++ Opstr));
        false -> case (al_truthy(VrP) orelse
            (not ((is_list(FnRets) andalso FnRets =/= []) andalso
                al_null(al_cdr(FnRets)) andalso
                al_truthy(xa_air_v_type_is_p(al_car(FnRets), "val"))))) of
            true -> xa_air_v_push_err(
                Errs,
                FnName,
                BlkName,
                Src,
                (Opstr ++ " ret-guard requires single val return signature")
            );
            false -> Errs
        end
    end.

%% Checks that the results `cre-ts` of an unguarded tail callee `cname` (a module function) are results the caller can
%% hand back unchanged: identical types, or no more `val`s than an all-`val` caller returns.
xa_air_v_check_tailcall_rets(Cname, CreTs, FnRets, FnName, BlkName, Src, Opstr, Errs) ->
    case (al_truthy(xa_air_v_all_val_types_p(CreTs)) andalso
        al_truthy(xa_air_v_all_val_types_p(FnRets)) andalso
        (xa_list_len(CreTs) =< xa_list_len(FnRets))) of
        true -> Errs;
        false -> xa_air_v_check_type_lists_match(CreTs, FnRets, 0, Cname, FnName, BlkName, Src, Opstr, Errs)
    end.

%% Checks a direct `tailcall`/`tailcall.u` to module function `callee`: its parameter types, and results the caller can
%% hand back unchanged (xa-air-v-check-tailcall-rets; all `val` behind a `ret-guard`).
xa_air_v_check_tailcall_direct(Cname, Callee, Args, RgA, Valtbl, FnRets, FnName, BlkName, Src, Opstr, Errs) ->
    Eb = xa_air_v_check_call_sig_args(
        al_cdr(Args),
        xa_air_fn_params(Callee),
        0,
        Cname,
        Valtbl,
        FnName,
        BlkName,
        Src,
        Opstr,
        Errs
    ),
    CreTs = xa_air_fn_rets(Callee),
    case (not (RgA =:= nil orelse RgA =:= [])) of
        true -> case al_truthy(xa_air_v_all_val_types_p(CreTs)) of
            true -> Eb;
            false ->
                xa_air_v_push_err(
                    Eb,
                    FnName,
                    BlkName,
                    Src,
                    xa_cat4(Opstr, " to ", Cname, " ret-guard callee must return val results")
                )
        end;
        false -> xa_air_v_check_tailcall_rets(Cname, CreTs, FnRets, FnName, BlkName, Src, Opstr, Eb)
    end.

%% True when the `tailcall.rt` target `cname` outside the module is a runtime routine returning tagged values: a closure
%% dispatcher or an `rt_b_*` builtin other than `rt_b_error`, which never returns.
xa_air_v_rt_tagged_val_name_p(Cname) ->
    (is_list(Cname) andalso
        (not (Cname =:= "rt_b_error")) andalso
        ((Cname =:= "rt_call_clo") orelse
            (Cname =:= "rt_call_clo_vec") orelse
            ((al_len(Cname) >= 5) andalso (al_sub(Cname, 0, 5) =:= "rt_b_")))).

%% Error text for a closure or tagged-`val` runtime tail call from a caller whose results are not one or more `val`s.
xa_air_v_tailcall_val_ret_msg(Head, FnRets) ->
    (Head ++ case (FnRets =:= nil orelse FnRets =:= []) of
    true -> " requires an all-val caller return signature (the caller returns no values)";
    false -> " requires an all-val caller return signature"
end).

%% Verifies a tail-call terminator: its TC extra arguments, its `ret-guard`, a direct or module-defined `tailcall.rt`
%% callee's signature, and the caller's results for a closure or tagged-`val` runtime target: the caller hands them back
%% unchanged, so its results must be one or more `val`s (not an unboxed `f64`, not none).
xa_air_v_check_tailcall_term(Term, Opstr, Args, Valtbl, FnMap, FnRets, FnName, BlkName, Src, Errs) ->
    Xargs = case (Opstr =:= "tailcall.rt") of
        true -> case ((xa_air_v_callee_name(Args) =:= "rt_b_funcall") andalso
            (is_list(Args) andalso Args =/= []) andalso
            al_pairp(al_cdr(Args))) of
            true -> al_cdr(al_cdr(Args));
            false -> nil
        end;
        false -> case (is_list(Args) andalso Args =/= []) of
            true -> al_cdr(Args);
            false -> nil
        end
    end,
    Exqw = case (Xargs =:= nil orelse Xargs =:= []) of
        true -> 0;
        false -> xa_air_v_extra_qwords_ops(Xargs, Valtbl, 0, 0, 0)
    end,
    Ea0 = xa_air_v_check_extra_args(Exqw, Opstr, FnName, BlkName, Src, Errs),
    RgA = xa_air_v_get_attr(xa_air_term_attrs(Term), "ret-guard"),
    Ea = case (RgA =:= nil orelse RgA =:= []) of
        true -> Ea0;
        false -> xa_air_v_check_tailcall_rg(al_cdr(RgA), Opstr, FnMap, FnRets, FnName, BlkName, Src, Ea0)
    end,
    Cname = xa_air_v_callee_name(Args),
    Callee = case (Cname =:= nil orelse Cname =:= []) of
        true -> nil;
        false -> xa_sb_get_val(Cname, FnMap)
    end,
    case ((Opstr =:= "tailcall") orelse (Opstr =:= "tailcall.u")) of
        true -> case (Callee =:= nil orelse Callee =:= []) of
            true -> Ea;
            false ->
                xa_air_v_check_tailcall_direct(
                    Cname,
                    Callee,
                    Args,
                    RgA,
                    Valtbl,
                    FnRets,
                    FnName,
                    BlkName,
                    Src,
                    Opstr,
                    Ea
                )
        end;
        false -> case ((Opstr =:= "tailcall.rt") andalso (not (RgA =:= nil orelse RgA =:= []))) of
            true -> case al_truthy(xa_air_v_rt_returns_val_p(Cname, FnMap)) of
                true -> Ea;
                false ->
                    xa_air_v_push_err(
                        Ea,
                        FnName,
                        BlkName,
                        Src,
                        ("tailcall.rt ret-guard target must return tagged val: " ++ al_str(Cname))
                    )
            end;
            false -> case ((Opstr =:= "tailcall.rt") andalso (not (Callee =:= nil orelse Callee =:= []))) of
                true -> xa_air_v_check_tailcall_rets(Cname, xa_air_fn_rets(Callee), FnRets, FnName, BlkName, Src, Opstr, Ea);
                false -> case ((not (RgA =:= nil orelse RgA =:= [])) orelse
                    ((is_list(FnRets) andalso FnRets =/= []) andalso al_truthy(xa_air_v_all_val_types_p(FnRets)))) of
                    true -> Ea;
                    false -> case (Opstr =:= "tailcall.clo") of
                        true -> xa_air_v_push_err(Ea, FnName, BlkName, Src, xa_air_v_tailcall_val_ret_msg("tailcall.clo", FnRets));
                        false -> case ((Opstr =:= "tailcall.rt") andalso al_truthy(xa_air_v_rt_tagged_val_name_p(Cname))) of
                            true -> xa_air_v_push_err(
                                Ea,
                                FnName,
                                BlkName,
                                Src,
                                xa_air_v_tailcall_val_ret_msg(("tailcall.rt to " ++ Cname), FnRets)
                            );
                            false -> Ea
                        end
                    end
                end
            end
        end
    end.

%% Verifies a block's terminator opcode, arity, operands, ret/catch-ret ABI limits, br/switch/trap, and tailcall sigs.
xa_air_v_check_term_struct(Term, Blocks, Blkidx, Valtbl, DataMap, FnMap, FnRets, FnName, BlkName, AllowLeafBailP, Errs) ->
    case (Term =:= nil orelse Term =:= []) of
        true -> xa_air_v_push_err(Errs, FnName, BlkName, nil, "Block is missing a terminator");
        false ->
            Op = xa_air_term_op(Term),
            Opstr = al_str(Op),
            Args = xa_air_term_args(Term),
            Src = xa_air_term_src(Term),
            Info = xa_air_op_info(Op),
            Nargs = xa_list_len(Args),
            E1 = case (Info =:= nil orelse Info =:= []) of
                true -> xa_air_v_push_err(Errs, FnName, BlkName, Src, ("Unknown terminator op " ++ Opstr));
                false ->
                    Catstr = al_str(al_nth(1, Info)),
                    MinA = al_nth(2, Info),
                    MaxA = al_nth(3, Info),
                    Ea = case (Catstr =:= "term") of
                        true -> Errs;
                        false ->
                            xa_air_v_push_err(
                                Errs,
                                FnName,
                                BlkName,
                                Src,
                                xa_cat4("Expected term category \"term\" for ", Opstr, ", got ", Catstr)
                            )
                    end,
                    Eb = case ((Nargs >= MinA) andalso
                        ((MaxA =:= nil orelse MaxA =:= []) orelse (MaxA < 0) orelse (Nargs =< MaxA))) of
                        true -> Ea;
                        false ->
                            xa_air_v_push_err(
                                Ea,
                                FnName,
                                BlkName,
                                Src,
                                xa_cat5(
                                    "Terminator arg count mismatch for ",
                                    Opstr,
                                    ": got ",
                                    al_str(Nargs),
                                    xa_cat5(", expected [", al_str(MinA), "..", al_str(MaxA), "]")
                                )
                            )
                    end,
                    Eb
            end,
            Attrs = xa_air_term_attrs(Term),
            E1a = case ((is_list(Attrs) andalso Attrs =/= []) andalso (xa_air_v_ord_attr_count(Attrs) > 0)) of
                true -> xa_air_v_push_err(E1, FnName, BlkName, Src, "Ordering attributes are not valid on terminators");
                false -> E1
            end,
            E2a = xa_air_v_check_op_list(Args, Blocks, Blkidx, Valtbl, DataMap, FnName, BlkName, Src, nil, E1a),
            E2 = case ((not al_truthy(xa_air_v_tailcall_op_p(Opstr))) andalso
                (not al_null(xa_air_v_get_attr(xa_air_term_attrs(Term), "ret-guard")))) of
                true ->
                    xa_air_v_push_err(
                        E2a,
                        FnName,
                        BlkName,
                        Src,
                        ("ret-guard attribute is only valid on tailcall terminators, not " ++ Opstr)
                    );
                false -> E2a
            end,
            E3 = case (Opstr =:= "ret") of
                true -> Mvc = xa_air_v_count_mv_ops(Args, Valtbl, 0, 0),
                Ea_1 = xa_air_v_check_mv_counts(al_car(Mvc), al_cdr(Mvc), "ret", FnName, BlkName, Src, E2),
                xa_air_v_check_ret_types(
                    Args,
                    FnRets,
                    xa_air_v_has_attr_p(xa_air_fn_attrs(xa_sb_get_val(FnName, FnMap)), "var-results"),
                    0,
                    FnName,
                    BlkName,
                    Src,
                    Valtbl,
                    Ea_1
                );
                false -> case (Opstr =:= "h.catch-ret") of
                    true -> Mvc_1 = xa_air_v_count_mv_ops(Args, Valtbl, 0, 0),
                    Ea_2 = xa_air_v_check_mv_counts(al_car(Mvc_1), 0, "h.catch-ret", FnName, BlkName, Src, E2),
                    case (al_cdr(Mvc_1) > 0) of
                        true -> xa_air_v_push_err(Ea_2, FnName, BlkName, Src, "h.catch-ret does not support FP/SIMD operands");
                        false -> Ea_2
                    end;
                    false -> case (Opstr =:= "jump") of
                        true -> case ((Nargs =:= 1) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'blk-ref')) of
                            true -> E2;
                            false -> xa_air_v_push_err(E2, FnName, BlkName, Src, "jump requires single blk-ref argument")
                        end;
                        false -> case (Opstr =:= "br") of
                            true -> Ea_3 = case (Nargs =:= 3) of
                                true ->
                                    Cty = xa_air_v_op_type(al_car(Args), Valtbl),
                                    case ((not (Cty =:= nil orelse Cty =:= [])) andalso al_truthy(xa_air_v_type_is_p(Cty, "b1"))) of
                                        true -> E2;
                                        false ->
                                            xa_air_v_push_err(
                                                E2,
                                                FnName,
                                                BlkName,
                                                Src,
                                                ("br condition must have type b1, got " ++ format_sexp(Cty))
                                            )
                                    end;
                                false -> E2
                            end,
                            case ((Nargs =:= 3) andalso
                                (xa_air_v_op_tag(al_nth(1, Args)) =:= 'blk-ref') andalso
                                (xa_air_v_op_tag(al_nth(2, Args)) =:= 'blk-ref')) of
                                true -> Ea_3;
                                false -> xa_air_v_push_err(Ea_3, FnName, BlkName, Src, "br requires two blk-ref targets")
                            end;
                            false -> case (Opstr =:= "switch") of
                                true -> case (is_list(Args) andalso Args =/= []) of
                                    true ->
                                        Sty = xa_air_v_op_type(al_car(Args), Valtbl),
                                        Ea_4 = case ((not (Sty =:= nil orelse Sty =:= [])) andalso
                                            (al_truthy(xa_air_v_type_is_p(Sty, "val")) orelse al_truthy(xa_air_v_raw_int_type_p(Sty)))) of
                                            true -> E2;
                                            false ->
                                                xa_air_v_push_err(
                                                    E2,
                                                    FnName,
                                                    BlkName,
                                                    Src,
                                                    ("switch scrutinee must be val or raw integer, got " ++ format_sexp(Sty))
                                                )
                                        end,
                                        xa_air_v_check_switch_arms(al_cdr(Args), #{}, FnName, BlkName, Src, Ea_4);
                                    false -> E2
                                end;
                                false -> case (Opstr =:= "trap") of
                                    true -> xa_air_v_check_trap_term(Args, FnName, BlkName, Src, AllowLeafBailP, E2);
                                    false -> case al_truthy(xa_air_v_tailcall_op_p(Opstr)) of
                                        true -> xa_air_v_check_tailcall_term(Term, Opstr, Args, Valtbl, FnMap, FnRets, FnName, BlkName, Src, E2);
                                        false -> E2
                                    end
                                end
                            end
                        end
                    end
                end
            end,
            E3
    end.

%% Iterates over all basic blocks to verify blkidx consistency, block params, instructions, and terminators.
%% `allow-leaf-bail-p` is carried unchanged into every terminator check (xa-air-v-check-trap-term).
xa_air_v_check_blks_struct(Blocks, B, Nb, Blkidx, Valtbl, DataMap, FnMap, FnRets, SeenDefs, Fmask, FnName, PrivP, AllowLeafBailP, Errs) ->
    case (B >= Nb) of
        true -> [SeenDefs, Errs, Fmask];
        false ->
            Blk = xa_air_v_blk_at(Blocks, B),
            Bname = xa_air_blk_name(Blk),
            Insts = xa_air_blk_insts(Blk),
            Bid0 = xa_sb_get_val(Bname, Blkidx),
            E1 = case ((Bid0 =:= nil orelse Bid0 =:= []) orelse (not (Bid0 =:= B))) of
                true -> xa_air_v_push_err(Errs, FnName, Bname, nil, "Block index mismatch in blkidx");
                false -> Errs
            end,
            Pres = xa_air_v_reg_check_blk_params(xa_air_blk_params(Blk), B, Valtbl, SeenDefs, Fmask, FnName, Bname, E1),
            Ns1 = al_nth(0, Pres),
            E2 = al_nth(1, Pres),
            Fm1 = al_nth(2, Pres),
            Ires = xa_air_v_check_insts_struct(
                Insts,
                0,
                xa_air_v_ninsts(Insts),
                B,
                nil,
                Blocks,
                Blkidx,
                Valtbl,
                DataMap,
                FnMap,
                Ns1,
                Fm1,
                FnName,
                Bname,
                PrivP,
                E2
            ),
            Ns2 = al_nth(0, Ires),
            Fm2 = al_nth(2, Ires),
            _Th1 = Ires,
            _Th2 = al_nth(1, _Th1),
            _Th3 = xa_air_v_check_term_struct(
                xa_air_blk_term(Blk),
                Blocks,
                Blkidx,
                Valtbl,
                DataMap,
                FnMap,
                FnRets,
                FnName,
                Bname,
                AllowLeafBailP,
                _Th2
            ),
            xa_air_v_check_blks_struct(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                Valtbl,
                DataMap,
                FnMap,
                FnRets,
                Ns2,
                Fm2,
                FnName,
                PrivP,
                AllowLeafBailP,
                _Th3
            )
    end.

%% Converts a list of capability names or bitmasks into a combined mask, reporting unknown capabilities.
xa_air_v_caps_to_mask(Caps, Acc, FnName, BlkName, Src, Errs) ->
    case (Caps =:= nil orelse Caps =:= []) of
        true -> al_cons(Acc, Errs);
        false ->
            C = al_car(Caps),
            case is_number(C) of
                true -> xa_air_v_caps_to_mask(al_cdr(Caps), (Acc bor C), FnName, BlkName, Src, Errs);
                false -> B = xa_air_cap_bit(al_str(C)),
                case (is_number(B) andalso (not (B =:= 0))) of
                    true -> xa_air_v_caps_to_mask(al_cdr(Caps), (Acc bor B), FnName, BlkName, Src, Errs);
                    false ->
                        xa_air_v_caps_to_mask(
                            al_cdr(Caps),
                            Acc,
                            FnName,
                            BlkName,
                            Src,
                            xa_air_v_push_err(Errs, FnName, BlkName, Src, ("Unknown capability " ++ al_str(C)))
                        )
                end
            end
    end.

%% Verifies each required capability in a list against a function's allowed capability set.
xa_air_v_check_req_cap_list(Reqs, Allowed, FnName, BlkName, Src, Ctx, Errs) ->
    case (Reqs =:= nil orelse Reqs =:= []) of
        true -> Errs;
        false ->
            R = al_car(Reqs),
            case is_number(R) of
                true -> case ((R =:= 0) orelse al_truthy(xa_air_cap_allowed_p(R, Allowed))) of
                    true -> xa_air_v_check_req_cap_list(al_cdr(Reqs), Allowed, FnName, BlkName, Src, Ctx, Errs);
                    false ->
                        xa_air_v_check_req_cap_list(
                            al_cdr(Reqs),
                            Allowed,
                            FnName,
                            BlkName,
                            Src,
                            Ctx,
                            xa_air_v_push_err(
                                Errs,
                                FnName,
                                BlkName,
                                Src,
                                xa_cat4("Capability violation in ", Ctx, ": requires ", al_str(R))
                            )
                        )
                end;
                false -> case (xa_air_cap_bit(al_str(R)) =:= 0) of
                    true -> xa_air_v_check_req_cap_list(
                        al_cdr(Reqs),
                        Allowed,
                        FnName,
                        BlkName,
                        Src,
                        Ctx,
                        xa_air_v_push_err(
                            Errs,
                            FnName,
                            BlkName,
                            Src,
                            xa_cat4("Unknown capability ", al_str(R), " in ", Ctx)
                        )
                    );
                    false -> case al_truthy(xa_air_cap_allowed_p(al_str(R), Allowed)) of
                        true -> xa_air_v_check_req_cap_list(al_cdr(Reqs), Allowed, FnName, BlkName, Src, Ctx, Errs);
                        false -> xa_air_v_check_req_cap_list(
                            al_cdr(Reqs),
                            Allowed,
                            FnName,
                            BlkName,
                            Src,
                            Ctx,
                            xa_air_v_push_err(
                                Errs,
                                FnName,
                                BlkName,
                                Src,
                                xa_cat4("Capability violation in ", Ctx, ": requires ", al_str(R))
                            )
                        )
                    end
                end
            end
    end.

%% Checks whether a single capability, list, or bitmask is permitted by a function's declared capabilities.
xa_air_v_check_cap_allowed(Req, Allowed, FnName, BlkName, Src, Ctx, Errs) ->
    case ((Req =:= nil orelse Req =:= []) orelse (Req =:= 0)) of
        true -> Errs;
        false -> case is_number(Allowed) of
            true -> case is_number(Req) of
                true -> case ((Req =:= 0) orelse al_truthy(xa_air_cap_allowed_p(Req, Allowed))) of
                    true -> Errs;
                    false ->
                        xa_air_v_push_err(
                            Errs,
                            FnName,
                            BlkName,
                            Src,
                            xa_cat4("Capability violation in ", Ctx, ": requires ", format_sexp(Req))
                        )
                end;
                false -> case (is_list(Req) andalso Req =/= []) of
                    true -> Mr = xa_air_v_caps_to_mask(Req, 0, FnName, BlkName, Src, Errs),
                    Rmask = al_car(Mr),
                    E1 = al_cdr(Mr),
                    case ((Rmask =:= 0) orelse al_truthy(xa_air_cap_allowed_p(Rmask, Allowed))) of
                        true -> E1;
                        false ->
                            xa_air_v_push_err(
                                E1,
                                FnName,
                                BlkName,
                                Src,
                                xa_cat4("Capability violation in ", Ctx, ": requires ", format_sexp(Req))
                            )
                    end;
                    false -> Rmask_1 = xa_air_cap_bit(al_str(Req)),
                    case ((Rmask_1 =:= nil orelse Rmask_1 =:= []) orelse (Rmask_1 =:= 0)) of
                        true -> xa_air_v_push_err(
                            Errs,
                            FnName,
                            BlkName,
                            Src,
                            xa_cat4("Unknown capability ", al_str(Req), " in ", Ctx)
                        );
                        false -> case al_truthy(xa_air_cap_allowed_p(Rmask_1, Allowed)) of
                            true -> Errs;
                            false -> xa_air_v_push_err(
                                Errs,
                                FnName,
                                BlkName,
                                Src,
                                xa_cat4("Capability violation in ", Ctx, ": requires ", al_str(Req))
                            )
                        end
                    end
                end
            end;
            false -> case (is_list(Req) andalso Req =/= []) of
                true -> xa_air_v_check_req_cap_list(Req, Allowed, FnName, BlkName, Src, Ctx, Errs);
                false -> case (xa_air_cap_bit(al_str(Req)) =:= 0) of
                    true -> xa_air_v_push_err(
                        Errs,
                        FnName,
                        BlkName,
                        Src,
                        xa_cat4("Unknown capability ", al_str(Req), " in ", Ctx)
                    );
                    false -> case al_truthy(xa_air_cap_allowed_p(al_str(Req), Allowed)) of
                        true -> Errs;
                        false -> xa_air_v_push_err(
                            Errs,
                            FnName,
                            BlkName,
                            Src,
                            xa_cat4("Capability violation in ", Ctx, ": requires ", al_str(Req))
                        )
                    end
                end
            end
        end
    end.

%% Validates (cap ...) and (caps ...) instruction/terminator attributes against the function's capabilities.
xa_air_v_check_attr_caps(Attrs, Allowed, FnName, BlkName, Src, Opstr, Errs, HasCap) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> al_cons(HasCap, Errs);
        false ->
            A = al_car(Attrs),
            case ((is_list(A) andalso A =/= []) andalso
                (al_str(al_car(A)) =:= "cap") andalso
                al_pairp(al_cdr(A))) of
                true -> E1 = xa_air_v_check_cap_allowed(al_nth(1, A), Allowed, FnName, BlkName, Src, Opstr, Errs),
                xa_air_v_check_attr_caps(al_cdr(Attrs), Allowed, FnName, BlkName, Src, Opstr, E1, true);
                false -> case ((is_list(A) andalso A =/= []) andalso (al_str(al_car(A)) =:= "caps")) of
                    true -> E1_1 = xa_air_v_check_cap_allowed(al_cdr(A), Allowed, FnName, BlkName, Src, Opstr, Errs),
                    xa_air_v_check_attr_caps(
                        al_cdr(Attrs),
                        Allowed,
                        FnName,
                        BlkName,
                        Src,
                        Opstr,
                        E1_1,
                        case HasCap of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                (not al_null(al_cdr(A)))
                        end
                    );
                    false -> xa_air_v_check_attr_caps(al_cdr(Attrs), Allowed, FnName, BlkName, Src, Opstr, Errs, HasCap)
                end
            end
    end.

%% `(own . deps)` plus one op's charges (what xa-air-v-check-op-caps-eff requires of it, a module callee or closure
%% target counted as a dependency instead of by its caps, its declared caps forgiven on the closure's caps attrs, and
%% no (dyn Trait) thunk charged), or 'unk once a direct call leaves the module.
xa_air_v_eff_add(Acc, Op, Args, Attrs, FnMap) ->
    case (Acc =:= unk) of
        true -> Acc;
        false ->
            Opstr = al_str(Op),
            Cn = xa_air_v_callee_name(Args),
            Dep = xa_air_v_eff_dep(Opstr, Args, FnMap),
            Pa = xa_air_v_get_attr(Attrs, "pure"),
            Am = xa_air_v_cap_minus(xa_air_v_attrs_req_mask(Attrs, 0), xa_air_v_clo_decl_mask(Opstr, Args, FnMap)),
            Ext = case ((Opstr =:= "h.clo.new") andalso (not al_truthy(xa_air_v_dyn_thunk_p(Cn)))) of
                true -> xa_air_v_clo_ext(Cn, FnMap);
                false -> nil
            end,
            case ((Dep =:= nil orelse Dep =:= []) andalso
                al_truthy(xa_air_v_call_op_p(Opstr)) andalso
                is_list(Cn)) of
                true -> unk;
                false ->
                    al_cons(((al_car(Acc) bor xa_air_v_req_mask(xa_air_v_op_extra_cap(xa_air_op_info(Op)), 0)) bor ((Am bor xa_air_v_req_mask(
    case (Ext =:= nil orelse Ext =:= []) of
        true -> nil;
        false -> al_nth(2, Ext)
    end,
    0
)) bor case (((Opstr =:= "call.clo") orelse (Opstr =:= "tailcall.clo") orelse (Opstr =:= "h.mv.call")) andalso
    ((Pa =:= nil orelse Pa =:= []) orelse al_null(al_cdr(Pa)))) of
    true -> 256;
    false -> 0
end)), case (Dep =:= nil orelse Dep =:= []) of
    true -> al_cdr(Acc);
    false -> al_cons(Dep, al_cdr(Acc))
end)
            end
    end.

%% `(own . deps)` charges of insts[i..n) onto `acc` (xa-air-v-eff-add).
xa_air_v_eff_insts(Insts, I, N, FnMap, Acc) ->
    case ((Acc =:= unk) orelse (I >= N)) of
        true -> Acc;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            xa_air_v_eff_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                FnMap,
                xa_air_v_eff_add(Acc, xa_air_inst_op(Ins), xa_air_inst_args(Ins), xa_air_inst_attrs(Ins), FnMap)
            )
    end.

%% `(own . deps)` charges of the instructions and terminators of blocks[b..) onto `acc`, or 'unk.
xa_air_v_eff_blks(Blocks, B, Nb, FnMap, Acc) ->
    case ((Acc =:= unk) orelse (B >= Nb)) of
        true -> Acc;
        false ->
            Blk = xa_air_v_blk_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            A1 = xa_air_v_eff_insts(Insts, 0, xa_air_v_ninsts(Insts), FnMap, Acc),
            Tm = xa_air_blk_term(Blk),
            xa_air_v_eff_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                FnMap,
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> A1;
                    false -> xa_air_v_eff_add(A1, xa_air_term_op(Tm), xa_air_term_args(Tm), xa_air_term_attrs(Tm), FnMap)
                end
            )
    end.

%% Checks privilege/capability constraints for one op or terminator and accumulates its effect bitmask.
xa_air_v_check_op_caps_eff(Op, Args, Attrs, Src, PrivP, FnCaps, FnMap, FnName, BlkName, UsedEff, Errs) ->
    Opstr = al_str(Op),
    Info = xa_air_op_info(Op),
    OpEff = xa_air_v_op_eff(Info),
    OpFlags = xa_air_v_op_flags(Info),
    Aeres = xa_air_v_attr_eff_mask(Attrs, 0, nil),
    HasAttrEff = al_car(Aeres),
    AttrEff = al_cdr(Aeres),
    ExtraCap = xa_air_v_op_extra_cap(Info),
    FfiI2pP = begin
        Ca = xa_air_v_get_attr(Attrs, "cap"),
        case (not (Ca =:= nil orelse Ca =:= [])) of
            true ->
                case (al_str(al_cdr(Ca)) =:= "ffi") of
                    true ->
                        case (Opstr =:= "l.i64.to.ptr") of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case (Opstr =:= "call.ext") of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        case (Opstr =:= "l.sym.addr") of
                                            true ->
                                                case (is_list(Args) andalso Args =/= []) of
                                                    true ->
                                                        case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') of
                                                            true ->
                                                                begin
                                                                    Sn = al_str(xa_air_v_op_arg1(al_car(Args))),
                                                                    case (al_len(Sn) >= 11) of true -> string_eq_at(Sn, 0, "__alien_cb_"); false -> nil end
                                                                end;
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end
                                end
                        end;
                    false -> nil
                end;
            false -> nil
        end
    end,
    E0 = case ((PrivP =:= nil orelse PrivP =:= []) andalso
        (FfiI2pP =:= nil orelse FfiI2pP =:= []) andalso
        (not ((OpFlags band 1024) =:= 0))) of
        true ->
            xa_air_v_push_err(
                Errs,
                FnName,
                BlkName,
                Src,
                ("Privileged op " ++ (Opstr ++ " requires privileged module"))
            );
        false -> Errs
    end,
    E1 = case al_truthy(PrivP) of
        true -> E0;
        false ->
            Ea = xa_air_v_check_cap_allowed(ExtraCap, FnCaps, FnName, BlkName, Src, Opstr, E0),
            Cr = xa_air_v_check_attr_caps(
                Attrs,
                xa_air_v_attr_allowed(Opstr, Args, FnCaps, FnMap),
                FnName,
                BlkName,
                Src,
                Opstr,
                Ea,
                nil
            ),
            HasCap = al_car(Cr),
            Eb = al_cdr(Cr),
            Ec = case ((Opstr =:= "l.sys") andalso (HasCap =:= nil orelse HasCap =:= [])) of
                true ->
                    xa_air_v_push_err(
                        Eb,
                        FnName,
                        BlkName,
                        Src,
                        "l.sys requires explicit (cap ...) attribute in non-privileged module"
                    );
                false -> Eb
            end,
            case ((Opstr =:= "call.clo") orelse (Opstr =:= "tailcall.clo") orelse (Opstr =:= "h.mv.call")) of
                true -> Pa = xa_air_v_get_attr(Attrs, "pure"),
                case ((not (Pa =:= nil orelse Pa =:= [])) andalso (not al_null(al_cdr(Pa)))) of
                    true -> Ec;
                    false -> xa_air_v_check_cap_allowed("dyn", FnCaps, FnName, BlkName, Src, Opstr, Ec)
                end;
                false -> case (Opstr =:= "h.clo.new") of
                    true -> Cname = xa_air_v_callee_name(Args),
                    Local = xa_air_v_clo_local(Cname, FnMap),
                    Ext = xa_air_v_clo_ext(Cname, FnMap),
                    case ((al_truthy(Local) orelse al_truthy(Ext)) andalso (not al_truthy(xa_air_v_dyn_thunk_p(Cname)))) of
                        true ->
                            xa_air_v_check_cap_allowed(
                                case al_truthy(Local) of
                                    true -> xa_air_v_fn_eff_caps(Cname, Local, FnMap);
                                    false -> al_nth(2, Ext)
                                end,
                                FnCaps,
                                FnName,
                                BlkName,
                                Src,
                                xa_cat3(Opstr, " ", Cname),
                                Ec
                            );
                        false -> Ec
                    end;
                    false -> Ec
                end
            end
    end,
    RgA = xa_air_v_get_attr(Attrs, "ret-guard"),
    RgTrap = case ((not (RgA =:= nil orelse RgA =:= [])) andalso (not (al_cdr(RgA) =:= "any"))) of
        true -> 32;
        false -> 0
    end,
    case al_truthy(xa_air_v_call_op_p(Opstr)) of
        true -> Cname_1 = xa_air_v_callee_name(Args),
        IsNontail = ((Opstr =:= "call") orelse (Opstr =:= "call.u")),
        CallTrap = (case al_truthy(IsNontail) of
    true -> 32;
    false -> 0
end bor RgTrap),
        Callee = case (Cname_1 =:= nil orelse Cname_1 =:= []) of
            true -> nil;
            false -> xa_sb_get_val(Cname_1, FnMap)
        end,
        RecDiv = case (Cname_1 =:= FnName) of
            true -> 64;
            false -> 0
        end,
        case (Callee =:= nil orelse Callee =:= []) of
            true -> al_cons((((UsedEff bor OpEff) bor AttrEff) bor CallTrap), E1);
            false ->
                Ceff = begin
                    Ce = xa_air_fn_effects(Callee),
                    case (Ce =:= nil orelse Ce =:= []) of
                        true -> 0;
                        false -> Ce
                    end
                end,
                U2 = ((((UsedEff bor Ceff) bor AttrEff) bor CallTrap) bor RecDiv),
                E2 = case al_truthy(PrivP) of
                    true -> E1;
                    false ->
                        xa_air_v_check_cap_allowed(
                            xa_air_v_fn_eff_caps(Cname_1, Callee, FnMap),
                            FnCaps,
                            FnName,
                            BlkName,
                            Src,
                            xa_cat3(Opstr, " ", Cname_1),
                            E1
                        )
                end,
                al_cons(U2, E2)
        end;
        false -> case ((Opstr =:= "call.rt") orelse (Opstr =:= "tailcall.rt")) of
            true -> CallTrap_1 = (case (Opstr =:= "call.rt") of
    true -> 32;
    false -> 0
end bor RgTrap),
            U1 = case (al_truthy(PrivP) andalso al_truthy(HasAttrEff)) of
                true -> ((UsedEff bor AttrEff) bor CallTrap_1);
                false -> (((UsedEff bor OpEff) bor AttrEff) bor CallTrap_1)
            end,
            al_cons(U1, E1);
            false -> case ((Opstr =:= "call.clo") orelse (Opstr =:= "h.mv.call")) of
                true -> al_cons((((UsedEff bor OpEff) bor AttrEff) bor 32), E1);
                false -> al_cons((((UsedEff bor OpEff) bor AttrEff) bor RgTrap), E1)
            end
        end
    end.

%% Accumulates effect masks and checks privilege/capability rules across all instructions in a block.
xa_air_v_caps_eff_insts(Insts, I, N, PrivP, FnCaps, FnMap, FnName, BlkName, UsedEff, Errs) ->
    case (I >= N) of
        true -> al_cons(UsedEff, Errs);
        false ->
            Inst = xa_air_v_inst_at(Insts, I),
            Res = xa_air_v_check_op_caps_eff(
                xa_air_inst_op(Inst),
                xa_air_inst_args(Inst),
                xa_air_inst_attrs(Inst),
                xa_air_inst_src(Inst),
                PrivP,
                FnCaps,
                FnMap,
                FnName,
                BlkName,
                UsedEff,
                Errs
            ),
            xa_air_v_caps_eff_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                PrivP,
                FnCaps,
                FnMap,
                FnName,
                BlkName,
                al_car(Res),
                al_cdr(Res)
            )
    end.

%% Accumulates effect masks and checks privilege/capability rules across all blocks' instructions and terminators.
xa_air_v_caps_eff_blks(Blocks, B, Nb, PrivP, FnCaps, FnMap, FnName, UsedEff, Errs) ->
    case (B >= Nb) of
        true -> al_cons(UsedEff, Errs);
        false ->
            Blk = xa_air_v_blk_at(Blocks, B),
            Bname = xa_air_blk_name(Blk),
            Insts = xa_air_blk_insts(Blk),
            R1 = xa_air_v_caps_eff_insts(
                Insts,
                0,
                xa_air_v_ninsts(Insts),
                PrivP,
                FnCaps,
                FnMap,
                FnName,
                Bname,
                UsedEff,
                Errs
            ),
            Term = xa_air_blk_term(Blk),
            R2 = case (Term =:= nil orelse Term =:= []) of
                true -> R1;
                false ->
                    xa_air_v_check_op_caps_eff(
                        xa_air_term_op(Term),
                        xa_air_term_args(Term),
                        xa_air_term_attrs(Term),
                        xa_air_term_src(Term),
                        PrivP,
                        FnCaps,
                        FnMap,
                        FnName,
                        Bname,
                        al_car(R1),
                        al_cdr(R1)
                    )
            end,
            xa_air_v_caps_eff_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                PrivP,
                FnCaps,
                FnMap,
                FnName,
                al_car(R2),
                al_cdr(R2)
            )
    end.

%% Tests whether any successor block has an RPO index <= the predecessor's (indicating a CFG back-edge).
xa_air_v_has_back_edge_succs(Succs, PredRpo, RpoNum) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> nil;
        false ->
            Srpo = xa_sb_get_val(al_car(Succs), RpoNum),
            case ((not (Srpo =:= nil orelse Srpo =:= [])) andalso (Srpo =< PredRpo)) of
                true -> true;
                false -> xa_air_v_has_back_edge_succs(al_cdr(Succs), PredRpo, RpoNum)
            end
    end.

%% Detects whether a function's reachable CFG contains any loop back-edge (requiring div unless total).
xa_air_v_has_back_edge_p(Rpo, SuccsM, RpoNum) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> nil;
        false ->
            B = al_car(Rpo),
            Brpo = xa_sb_get_val(B, RpoNum),
            Succs = xa_sb_get_val(B, SuccsM),
            case ((not (Succs =:= nil orelse Succs =:= [])) andalso
                al_truthy(xa_air_v_has_back_edge_succs(Succs, Brpo, RpoNum))) of
                true -> true;
                false -> xa_air_v_has_back_edge_p(al_cdr(Rpo), SuccsM, RpoNum)
            end
    end.

%% Verifies that declared function effects cover all body, callee, and loop effects and that capability checks hold.
xa_air_v_check_caps_and_effects(Fn, ModAttrs, AllowPrivP, FnMap, Rpo, SuccsM, RpoNum, Errs) ->
    FnName = xa_air_fn_name(Fn),
    Blocks = xa_air_fn_blocks(Fn),
    Nb = xa_air_v_nblks(Blocks),
    PrivP = case al_truthy(AllowPrivP) of
        true ->
            xa_air_v_has_attr_p(ModAttrs, "privileged");
        false -> nil
    end,
    FnCaps = xa_air_fn_caps(Fn),
    DeclEff = begin
        De = xa_air_fn_effects(Fn),
        case (De =:= nil orelse De =:= []) of
            true -> 0;
            false -> De
        end
    end,
    Res = xa_air_v_caps_eff_blks(Blocks, 0, Nb, PrivP, FnCaps, FnMap, FnName, 0, Errs),
    LoopDiv = case (al_null(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "total")) andalso
        al_truthy(xa_air_v_has_back_edge_p(Rpo, SuccsM, RpoNum))) of
        true -> 64;
        false -> 0
    end,
    UsedEff = (al_car(Res) bor LoopDiv),
    E1 = al_cdr(Res),
    case ((UsedEff band DeclEff) =:= UsedEff) of
        true -> E1;
        false ->
            Missing = al_wrap(((UsedEff bor DeclEff) - DeclEff)),
            xa_air_v_push_err(
                E1,
                FnName,
                nil,
                nil,
                xa_cat4(
                    "Effect summary mismatch: declared mask ",
                    al_str(DeclEff),
                    " does not cover used effects ",
                    (al_str(UsedEff) ++ (" (missing bits " ++ (al_str(Missing) ++ ")")))
                )
            )
    end.

%% Runs the full target-neutral AIR verifier pipeline on one function (structure, SSA, dom, regions, P1, alloc, reuse, caps).
%% Unchanged 5-argument entry: delegates with `allow-leaf-bail-p = nil`, so any `"leaf_bail"` trap is rejected.
xa_air_v_verify_fn_opts(Fn, ModAttrs, FnMap, DataMap, AllowPrivP) ->
    xa_air_v_verify_fn_opts2(Fn, ModAttrs, FnMap, DataMap, AllowPrivP, nil).

%% Internal entry (docs/ALIEN-LEAF-CABI-DESIGN.md Section 5.1): leaf clones call it with `allow-priv-p = nil` and
%% `allow-leaf-bail-p = t`; unprivileged `"noguard"` and `"no-tc"` are each rejected regardless of the flag.
xa_air_v_verify_fn_opts2(Fn, ModAttrs, FnMap, DataMap, AllowPrivP, AllowLeafBailP) ->
    FnName = xa_air_fn_name(Fn),
    Blocks = xa_air_fn_blocks(Fn),
    Nb = xa_air_v_nblks(Blocks),
    Valtbl = xa_air_fn_valtbl(Fn),
    Blkidx = xa_air_fn_blkidx(Fn),
    Fparams = xa_air_fn_params(Fn),
    Frets = xa_air_fn_rets(Fn),
    OrderedVars = xa_air_v_ordered_vars(Fn),
    PrivP = case al_truthy(AllowPrivP) of
        true ->
            xa_air_v_has_attr_p(ModAttrs, "privileged");
        false -> nil
    end,
    Fattrs = xa_air_fn_attrs(Fn),
    E0 = xa_air_v_check_fn_params(Fparams, #{}, FnName, nil),
    E0p = xa_air_v_check_extra_args(
        xa_air_v_extra_qwords_params(Fparams, 0, 0, 0),
        "Function parameters",
        FnName,
        nil,
        nil,
        E0
    ),
    E0a = case ((PrivP =:= nil orelse PrivP =:= []) andalso al_truthy(xa_air_v_has_attr_p(Fattrs, "noguard"))) of
        true -> xa_air_v_push_err(E0p, FnName, nil, nil, "Function attr noguard requires privileged module");
        false -> E0p
    end,
    E0t = case ((PrivP =:= nil orelse PrivP =:= []) andalso al_truthy(xa_air_v_has_attr_p(Fattrs, "no-tc"))) of
        true -> xa_air_v_push_err(E0a, FnName, nil, nil, "Function attr no-tc requires privileged module");
        false -> E0a
    end,
    E0b = case ((PrivP =:= nil orelse PrivP =:= []) andalso al_truthy(xa_air_v_has_attr_p(Fattrs, "entry"))) of
        true -> xa_air_v_push_err(E0t, FnName, nil, nil, "Function attr entry requires privileged module");
        false -> E0t
    end,
    E0c = case ((PrivP =:= nil orelse PrivP =:= []) andalso
        (al_truthy(xa_air_v_has_attr_p(Fattrs, "hw-sha1")) orelse
            al_truthy(xa_air_v_has_attr_p(Fattrs, "a64-aead-hw")))) of
        true ->
            xa_air_v_push_err(
                E0b,
                FnName,
                nil,
                nil,
                "Function attr hw-sha1/a64-aead-hw requires privileged module"
            );
        false -> E0b
    end,
    E1a = xa_air_v_check_fn_rets(Frets, 0, FnName, E0c),
    Rmvc = xa_air_v_count_mv_types(Frets, 0, 0),
    E1b = case (al_truthy(xa_air_v_has_attr_p(Fattrs, "var-results")) andalso
        (not (Frets =:= ["val", "val", "val", "val", "val", "val", "val", "val"]))) of
        true ->
            xa_air_v_push_err(
                E1a,
                FnName,
                nil,
                nil,
                "Function attr var-results requires eight val result slots"
            );
        false -> E1a
    end,
    E1 = xa_air_v_check_mv_counts(
        al_car(Rmvc),
        al_cdr(Rmvc),
        "Function return signature",
        FnName,
        nil,
        nil,
        E1b
    ),
    case (Nb =< 0) of
        true ->
            Errs = lists:reverse(xa_air_v_push_err(E1, FnName, nil, nil, "Function has no basic blocks")),
            [(Errs =:= nil orelse Errs =:= []), Errs];
        false ->
            Blk0 = xa_air_v_blk_at(Blocks, 0),
            E2 = xa_air_v_check_entry_params_loop(
                Fparams,
                xa_air_blk_params(Blk0),
                0,
                FnName,
                xa_air_blk_name(Blk0),
                E1
            ),
            FeatMask0 = xa_air_v_params_feat_mask(Fparams, Valtbl, 0),
            Sres = xa_air_v_check_blks_struct(
                Blocks,
                0,
                Nb,
                Blkidx,
                Valtbl,
                DataMap,
                FnMap,
                Frets,
                #{},
                FeatMask0,
                FnName,
                PrivP,
                AllowLeafBailP,
                E2
            ),
            SeenDefs = al_nth(0, Sres),
            E3 = al_nth(1, Sres),
            FeatMask = al_nth(2, Sres),
            E4 = xa_air_v_check_valtbl_entries(OrderedVars, Valtbl, SeenDefs, FnName, E3),
            E5 = xa_air_v_check_unique_const_valtbl_blks(OrderedVars, Valtbl, Blocks, FnName, E4),
            Cfg = xa_air_v_build_cfg_opts(
                Blocks,
                0,
                Nb,
                Blkidx,
                #{},
                #{},
                #{},
                #{},
                #{},
                (not ((FeatMask band 32) =:= 0))
            ),
            EdgesM = al_nth(0, Cfg),
            SuccsM = al_nth(1, Cfg),
            PredsM = al_nth(2, Cfg),
            InEdgesM = al_nth(3, Cfg),
            HtargetsM = al_nth(4, Cfg),
            S0 = xa_sb_get_val(0, SuccsM),
            Rpo = xa_air_v_dfs_rpo_loop([al_cons(0, S0)], xa_sb_put(0, true, #{}), nil, SuccsM),
            RpoNum = xa_air_v_build_rpo_num(Rpo, 0, #{}),
            Idom = xa_air_v_compute_idom_loop(Rpo, PredsM, xa_sb_put(0, 0, #{}), RpoNum),
            E6 = xa_air_v_check_dom_blks(Blocks, 0, Nb, RpoNum, Valtbl, Idom, HtargetsM, FnName, E5),
            UsesM = case (not ((FeatMask band 24) =:= 0)) of
                true -> xa_air_v_count_fn_uses(Blocks, 0, Nb, Valtbl, #{});
                false -> #{}
            end,
            E7 = xa_air_v_check_unique_blks_uses(Blocks, 0, Nb, InEdgesM, Valtbl, UsesM, FnName, E6),
            Rres = case ((E7 =:= nil orelse E7 =:= []) andalso ((FeatMask band 97) =:= 0)) of
                true -> al_cons(#{}, E7);
                false -> xa_air_v_check_regions_cfg(Fn, OrderedVars, (not ((FeatMask band 1) =:= 0)), SuccsM, E7)
            end,
            RstackM = al_car(Rres),
            E8 = al_cdr(Rres),
            DoYoungWb = case AllowPrivP of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not ((FeatMask band 4) =:= 0))
            end,
            DoP1 = case AllowPrivP of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    (not ((FeatMask band 2) =:= 0))
            end,
            Hptrs = case al_truthy(DoYoungWb) of
                true -> xa_air_v_compute_heap_ptrs(Blocks, EdgesM);
                false -> #{}
            end,
            E9 = case al_truthy(DoYoungWb) of
                true -> xa_air_v_check_young_and_wb(Fn, Rpo, RpoNum, SuccsM, InEdgesM, Hptrs, FnMap, PrivP, OrderedVars, E8);
                false -> E8
            end,
            E10 = xa_air_v_check_p1_and_alloc_ext(
                Fn,
                RpoNum,
                RstackM,
                DataMap,
                FnMap,
                PrivP,
                OrderedVars,
                DoP1,
                DoYoungWb,
                E9
            ),
            E11 = case (not ((FeatMask band 8) =:= 0)) of
                true -> xa_air_v_check_consume_uses(Fn, RpoNum, RstackM, OrderedVars, UsesM, E10);
                false -> E10
            end,
            E12 = xa_air_v_check_caps_and_effects(Fn, ModAttrs, AllowPrivP, FnMap, Rpo, SuccsM, RpoNum, E11),
            Errs_1 = lists:reverse(E12),
            [(Errs_1 =:= nil orelse Errs_1 =:= []), Errs_1]
    end.

%% Verifies a single AIR function with privileged mode enabled and an empty static data map.
xa_air_verify_fn(Fn, ModAttrs, FnMap) ->
    xa_air_v_verify_fn_opts(Fn, ModAttrs, FnMap, #{}, true).

%% Builds the module's static data label map while checking for duplicate labels, valid kinds, and valid payloads.
xa_air_v_build_data_map_opts(DataList, DataMap, PrivP, Errs) ->
    case (DataList =:= nil orelse DataList =:= []) of
        true -> al_cons(DataMap, Errs);
        false ->
            D = al_car(DataList),
            Lbl = al_str(al_nth(0, D)),
            Kind = al_str(al_nth(1, D)),
            HasPl = (al_pairp(al_cdr(D)) andalso al_pairp(al_cdr(al_cdr(D)))),
            Payload = case al_truthy(HasPl) of
                true -> al_nth(2, D);
                false -> nil
            end,
            E1 = case (not al_truthy(xa_sb_has_p(Lbl, DataMap))) of
                true -> Errs;
                false -> xa_air_v_push_err(Errs, "<module>", nil, nil, ("Duplicate data label " ++ Lbl))
            end,
            E2 = case (al_truthy(xa_air_data_kind_valid_p(Kind)) orelse al_truthy(xa_air_type_valid_p(Kind))) of
                true -> E1;
                false -> xa_air_v_push_err(E1, "<module>", nil, nil, xa_cat4("Invalid data kind ", Kind, " on ", Lbl))
            end,
            E3 = case ((HasPl =:= nil orelse HasPl =:= []) orelse
                al_truthy(xa_air_v_data_payload_ok_p(Kind, Payload))) of
                true -> E2;
                false -> xa_air_v_push_err(E2, "<module>", nil, nil, xa_cat4("Invalid ", Kind, " data payload on ", Lbl))
            end,
            E4 = case ((PrivP =:= nil orelse PrivP =:= []) andalso (Kind =:= "raw")) of
                true ->
                    xa_air_v_push_err(
                        E3,
                        "<module>",
                        nil,
                        nil,
                        ("Raw data section requires privileged module on " ++ Lbl)
                    );
                false -> E3
            end,
            xa_air_v_build_data_map_opts(al_cdr(DataList), xa_sb_put(Lbl, Kind, DataMap), PrivP, E4)
    end.

%% Builds the module static-data kind map with privileged data kinds enabled by default.
xa_air_v_build_data_map(DataList, DataMap, Errs) ->
    xa_air_v_build_data_map_opts(DataList, DataMap, true, Errs).

%% Builds the module's function lookup table while rejecting duplicate function names.
xa_air_v_build_fn_map(Funcs, FnMap, Errs) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> al_cons(FnMap, Errs);
        false ->
            Fn = al_car(Funcs),
            Nm = xa_air_fn_name(Fn),
            case (not al_truthy(xa_sb_has_p(Nm, FnMap))) of
                true -> xa_air_v_build_fn_map(al_cdr(Funcs), xa_sb_put(Nm, Fn, FnMap), Errs);
                false ->
                    xa_air_v_build_fn_map(
                        al_cdr(Funcs),
                        FnMap,
                        xa_air_v_push_err(Errs, Nm, nil, nil, "Duplicate function name in module")
                    )
            end
    end.

%% Identifies runtime-reserved linker labels (_start, rt_gc_entry, xa_init_program) forbidden as entry aliases.
xa_air_v_reserved_entry_lbl_p(Lbl) ->
    ((Lbl =:= "_start") orelse (Lbl =:= "rt_gc_entry") orelse (Lbl =:= "xa_init_program")).

%% Validates exported (entry ...) alias names against duplicates, function names, and reserved labels.
xa_air_v_check_entry_names_loop(Xs, FnName, FnMap, SeenAliases, Errs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(SeenAliases, Errs);
        false ->
            X = al_car(Xs),
            case (is_list(X) orelse is_atom(X)) of
                true -> Anm = case is_list(X) of
                    true -> X;
                    false -> al_str(X)
                end,
                E1 = case (not al_truthy(xa_sb_has_p(Anm, SeenAliases))) of
                    true -> Errs;
                    false -> xa_air_v_push_err(Errs, FnName, nil, nil, ("Duplicate entry alias " ++ Anm))
                end,
                E2 = case (not al_truthy(xa_sb_has_p(Anm, FnMap))) of
                    true -> E1;
                    false -> xa_air_v_push_err(E1, FnName, nil, nil, ("Entry alias collides with function name " ++ Anm))
                end,
                E3 = case al_null(xa_air_v_reserved_entry_lbl_p(Anm)) of
                    true -> E2;
                    false -> xa_air_v_push_err(E2, FnName, nil, nil, ("Entry alias collides with reserved label " ++ Anm))
                end,
                Nsa = case (not al_truthy(xa_sb_has_p(Anm, SeenAliases))) of
                    true -> xa_sb_put(Anm, true, SeenAliases);
                    false -> SeenAliases
                end,
                xa_air_v_check_entry_names_loop(al_cdr(Xs), FnName, FnMap, Nsa, E3);
                false -> case ((is_list(X) andalso X =/= []) andalso al_truthy(xa_air_proper_list_p(X))) of
                    true -> xa_air_v_check_entry_names_loop(xa_append_fast(X, al_cdr(Xs)), FnName, FnMap, SeenAliases, Errs);
                    false -> xa_air_v_check_entry_names_loop(al_cdr(Xs), FnName, FnMap, SeenAliases, Errs)
                end
            end
    end.

%% Scans a function's attribute list to verify all (entry ...) alias declarations.
xa_air_v_check_fn_entry_aliases(Attrs, FnName, FnMap, SeenAliases, Errs) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> al_cons(SeenAliases, Errs);
        false ->
            It = al_car(Attrs),
            case ((is_list(It) andalso It =/= []) andalso
                (string:lowercase(al_str(al_car(It))) =:= "entry") andalso
                al_pairp(al_cdr(It))) of
                true ->
                    Res = xa_air_v_check_entry_names_loop(al_cdr(It), FnName, FnMap, SeenAliases, Errs),
                    xa_air_v_check_fn_entry_aliases(al_cdr(Attrs), FnName, FnMap, al_car(Res), al_cdr(Res));
                false -> xa_air_v_check_fn_entry_aliases(al_cdr(Attrs), FnName, FnMap, SeenAliases, Errs)
            end
    end.

%% Verifies uniqueness and non-collision of (entry ...) aliases across every function in a module.
xa_air_v_check_all_entry_aliases(Funcs, FnMap, SeenAliases, Errs) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> Errs;
        false ->
            Fn = al_car(Funcs),
            Res = xa_air_v_check_fn_entry_aliases(xa_air_fn_attrs(Fn), xa_air_fn_name(Fn), FnMap, SeenAliases, Errs),
            xa_air_v_check_all_entry_aliases(al_cdr(Funcs), FnMap, al_car(Res), al_cdr(Res))
    end.

%% Verifies every function in a module sequentially and accumulates all verifier diagnostics.
xa_air_v_verify_funcs_loop(Funcs, ModAttrs, FnMap, DataMap, AllowPrivP, AccErrs) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> AccErrs;
        false ->
            Res = xa_air_v_verify_fn_opts(al_car(Funcs), ModAttrs, FnMap, DataMap, AllowPrivP),
            Ferrs = al_nth(1, Res),
            xa_air_v_verify_funcs_loop(
                al_cdr(Funcs),
                ModAttrs,
                FnMap,
                DataMap,
                AllowPrivP,
                xa_rev_prepend(Ferrs, AccErrs)
            )
    end.

%% Verifies an AIR module's attributes, static data, entry aliases, and functions with optional privilege allowance.
xa_air_verify_mod_opts(Mod, AllowPrivP) ->
    xa_air_verify_mod_ext_opts(Mod, AllowPrivP, nil).

%% Verify a module with optional compiler-validated sibling closure signatures; AIR names are string keys. The W13-C
%% backstop (xa-air-wproof-verify-mod) rejects unproven worker calls and leaked claim facts.
xa_air_verify_mod_ext_opts(Mod, AllowPrivP, ExtSigs) ->
    Funcs = xa_air_mod_funcs(Mod),
    ModAttrs = xa_air_mod_attrs(Mod),
    DataList = xa_air_mod_data(Mod),
    Ep = case ((AllowPrivP =:= nil orelse AllowPrivP =:= []) andalso
        al_truthy(xa_air_v_has_attr_p(ModAttrs, "privileged"))) of
        true -> [("[AIR verify] " ++ (al_str(xa_air_mod_name(Mod)) ++ ": Module declares privileged attr without allow-privileged-p"))];
        false -> nil
    end,
    ModPrivP = case al_truthy(AllowPrivP) of
        true ->
            xa_air_v_has_attr_p(ModAttrs, "privileged");
        false -> nil
    end,
    DmRes = xa_air_v_build_data_map_opts(DataList, #{}, ModPrivP, Ep),
    DataMap = al_car(DmRes),
    E0 = al_cdr(DmRes),
    FmRes = xa_air_v_build_fn_map(Funcs, #{}, E0),
    FnMap0 = case al_truthy(ExtSigs) of
        true -> al_put(al_car(FmRes), 'xa-verify-extern-sigs', ExtSigs);
        false -> al_car(FmRes)
    end,
    FnMap = xa_air_v_attach_eff_caps(Funcs, FnMap0, ModPrivP),
    E1 = al_cdr(FmRes),
    E1b = xa_air_v_check_all_entry_aliases(Funcs, FnMap, #{}, E1),
    E2 = xa_air_wproof_verify_mod(
        Funcs,
        xa_air_v_verify_funcs_loop(Funcs, ModAttrs, FnMap, DataMap, AllowPrivP, E1b)
    ),
    AbiErr = xa_air_w13b_verify_abi_mod(Mod),
    E3 = case (AbiErr =:= nil orelse AbiErr =:= []) of
        true -> E2;
        false -> al_cons(("[AIR verify] " ++ (al_str(xa_air_mod_name(Mod)) ++ (": " ++ AbiErr))), E2)
    end,
    Errs = lists:reverse(E3),
    [(Errs =:= nil orelse Errs =:= []), Errs].

%% Public entry point verifying an unprivileged air-mod record.
xa_air_verify_mod(Mod) ->
    xa_air_verify_mod_opts(Mod, nil).

%% Parses and verifies textual AIR source as an unprivileged module.
xa_air_verify_str(Src) ->
    Pr = xa_air_parse_str(Src),
    case al_null(al_car(Pr)) of
        true -> [nil, [al_cdr(Pr)]];
        false -> xa_air_verify_mod(al_cdr(Pr))
    end.

%% Parses and verifies textual AIR source with privileged module features permitted.
xa_air_verify_str_priv(Src) ->
    Pr = xa_air_parse_str(Src),
    case al_null(al_car(Pr)) of
        true -> [nil, [al_cdr(Pr)]];
        false -> xa_air_verify_mod_opts(al_cdr(Pr), true)
    end.

%% True when every `tag0` attr key on instructions in `iv[i..n)` is a string (never a symbol).
% local
% -spec xa_air_r12fs_tag0_str_iv(list(), integer(), integer()) -> boolean().
xa_air_r12fs_tag0_str_iv(Iv, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            At = xa_air_inst_attrs(al_at(Iv, I)),
            Bad = case al_truthy(xa_air_v_has_attr_p(At, "tag0")) of
                true ->
                    (al_pairp(al_car(At)) andalso (not is_list(al_car(al_car(At)))));
                false -> nil
            end,
            case al_truthy(Bad) of
                true -> nil;
                false -> xa_air_r12fs_tag0_str_iv(Iv, al_wrap((I + 1)), N)
            end
    end.

%% Direct AIR-L text harness for R12-1 `tag0` string-key and falsy-`tag0` soundness unit tests.
% -spec xa_air_opt_r12_unbox_fix_sel_text(string()) -> any().
xa_air_opt_r12_unbox_fix_sel_text(Src) ->
    Pr = xa_air_parse_str(Src),
    case al_null(al_car(Pr)) of
        true -> error(al_cdr(Pr));
        false ->
            M = al_cdr(Pr),
            F = al_car(xa_air_mod_funcs(M)),
            F1 = xa_air_opt_r12_unbox_fix_sel_fn(F),
            M1 = xa_air_mk_mod(xa_air_mod_name(M), xa_air_mod_data(M), [F1], xa_air_mod_attrs(M)),
            Vr = xa_air_verify_mod(M1),
            B0 = al_at(xa_air_fn_blocks(F1), 0),
            Iv = xa_air_blk_insts(B0),
            [al_car(Vr), xa_air_r12fs_tag0_str_iv(Iv, 0, al_len(Iv)), xa_air_print_mod(M1)]
    end.

%% Tags each function in `fns` with `mod-local` for `xa-air-r7m-dead-ptw-text`.
% local
xa_air_r7m_tag_ml(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fns),
            xa_air_r7m_tag_ml(
                al_cdr(Fns),
                al_cons(xa_air_mk_fn(
                    xa_air_fn_name(F),
                    xa_air_fn_params(F),
                    xa_air_fn_rets(F),
                    xa_air_fn_effects(F),
                    xa_air_fn_caps(F),
                    xa_air_fn_blocks(F),
                    xa_air_fn_valtbl(F),
                    xa_air_fn_valord(F),
                    xa_air_fn_blkidx(F),
                    al_cons("mod-local", xa_air_fn_attrs(F))
                ), Acc)
            )
    end.

%% Direct AIR-L text harness verifying `xa-air-r7m-ptw-wrappers` and `xa-air-r7m-dead-ptw-map-data`.
% -spec xa_air_r7m_dead_ptw_text(string()) -> any().
xa_air_r7m_dead_ptw_text(Src) ->
    Pr = xa_air_parse_str(Src),
    case al_null(al_car(Pr)) of
        true -> error(al_cdr(Pr));
        false ->
            M = al_cdr(Pr),
            Fns = xa_air_r7m_tag_ml(xa_air_mod_funcs(M), nil),
            PtwM = xa_air_r3_ptw_twins_map(Fns),
            WrM = xa_air_r7m_ptw_wrappers(maps:keys(PtwM), PtwM, #{}),
            Dm = xa_air_r7m_dead_ptw_map_data(Fns, PtwM, xa_air_mod_data(M)),
            [maps:keys(WrM), maps:keys(Dm)]
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    M = A rem B,
    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of
        true -> M + B;
        false -> M
    end.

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

