% [Alien pure view (erlang) | 228 fns, 0 structs | 0 effectful]
% effects: pmap=1
-module(alien_mod).
-export([xa_air_parse_type/1, xa_air_parse_fact/1, xa_air_parse_facts_loop/2, xa_air_parse_param/1, xa_air_parse_params_loop/2, xa_air_check_dup_params_loop/2, xa_air_parse_rets_loop/2, xa_air_parse_effs_loop/2, xa_air_parse_caps_loop/2, xa_air_special_float_str/1, xa_air_parse_operand_f/1, xa_air_parse_simple_operand/1, xa_air_parse_blk_ref_args/2, xa_air_parse_blk_ref/1, xa_air_parse_operand/1, xa_air_clause_head_p/1, xa_air_reserved_clause_p/1, xa_air_reserved_fn_attr_p/1, xa_air_reserved_attr_key_p/1, xa_air_attr_has_key_p/2, xa_air_split_tail_clauses_loop/2, xa_air_parse_clauses_loop/4, xa_air_parse_op_list_loop/2, xa_air_op_takes_type0_p/1, xa_air_op_takes_sym0_p/1, xa_air_op_takes_kind0_p/1, xa_air_type_form_p/1, xa_air_parse_type_arg0/1, xa_air_parse_sym_arg0/1, xa_air_guard_kind_p/1, xa_air_parse_kind_arg0/1, xa_air_parse_fact_arg/1, xa_air_parse_sw_key/1, xa_air_parse_sw_arm/1, xa_air_parse_sw_arms_loop/2, xa_air_grouped_sw_arm_elem_p/1, xa_air_all_sw_arms_p/1, xa_air_grouped_sw_arms_p/1, xa_air_default_clause_p/1, xa_air_operand_tag_hd_p/1, xa_air_parse_hcase_flat_loop/2, xa_air_parse_hcase_tail/1, xa_air_parse_typed0_and_rest/2, xa_air_parse_sym0_and_rest/2, xa_air_parse_tc_args/4, xa_air_parse_opt_width_op_p/1, xa_air_parse_op_args/2, xa_air_parse_dst_spec/1, xa_air_parse_dsts_loop/2, xa_air_single_typed_dst_p/1, xa_air_parse_dsts/1, xa_air_parse_inst/1, xa_air_parse_jump_term/1, xa_air_parse_br_term/1, xa_air_split_switch_flat/2, xa_air_parse_switch_term/1, xa_air_finish_term/3, xa_air_parse_term/1, xa_air_term_op_p/1, xa_air_parse_str_attrs_loop/2, xa_air_parse_blk_insts_loop/2, xa_air_parse_block/2, xa_air_reg_params_valtbl/5, xa_air_reg_dsts_valtbl/8, xa_air_reg_insts_valtbl/7, xa_air_parse_blocks_loop/7, xa_air_entry_attr_valid_p/1, xa_air_entry_aliases_ok_p/1, xa_air_parse_fn_attrs_loop/4, xa_air_parse_func/1, xa_air_v_byte_int_p/1, xa_air_v_byte_list_ok_p/1, xa_air_v_byte_vec_ok_loop/3, xa_air_v_byte_vec_ok_p/1, xa_air_v_data_payload_ok_p/2, xa_air_data_kind_valid_p/1, xa_air_parse_data/1, xa_air_parse_mod_items/4, xa_air_parse_mod/1, xa_air_parse_str/1, xa_air_fmt_type/1, xa_air_fmt_fact/1, xa_air_fmt_facts_loop/2, xa_air_fmt_param/1, xa_air_fmt_params_loop/2, xa_air_fmt_rets_loop/2, xa_air_fmt_imm_f/1, xa_air_fmt_simple_operand/1, xa_air_fmt_simple_op_list_loop/2, xa_air_fmt_blk_ref_list/1, xa_air_fmt_blk_ref_br/1, xa_air_fmt_sw_key/1, xa_air_fmt_sw_arm/1, xa_air_fmt_operand/1, xa_air_fmt_op_list_loop/2, xa_air_fmt_attr/1, xa_air_fmt_attrs_clauses/2, xa_air_fmt_src_pos/1, xa_air_fmt_tail_clauses/3, xa_air_fmt_dst/1, xa_air_fmt_dsts_loop/2, xa_air_fmt_dsts/1, xa_air_split_hcase_args/4, xa_air_fmt_hcase_parts/1, xa_air_fmt_call_str/2, xa_air_fmt_inst/1, xa_air_fmt_switch_arms/2, xa_air_fmt_term/1, xa_air_fmt_sym_list/2, xa_air_fmt_blk_insts/4, xa_air_fmt_block/2, xa_air_fmt_fn_blocks/4, xa_air_fmt_fn_extra_attrs/2, xa_air_fmt_fn_attrs/1, xa_air_fmt_fn_into/2, xa_air_print_fn/1, xa_air_fmt_mod_data/2, xa_air_fmt_mod_funcs/2, xa_air_print_mod/1, xa_air_wproof_fact_errs/3, xa_air_wproof_h_ops_p/2, xa_air_wproof_h_insts_p/2, xa_air_wproof_blk_errs/5, xa_air_wproof_ps_errs/6, xa_air_wproof_fs_errs/6, xa_air_wproof_peers_in_p/2, xa_air_wproof_param_named_p/2, xa_air_wproof_inst_errs/4, xa_air_wproof_nt_p/2, xa_air_wproof_nt_loop/2, xa_air_wproof_peer_drop/1, xa_air_wproof_pd_fact_p/2, xa_air_wproof_pd_ps_p/2, xa_air_wproof_pd_fs_p/2, xa_air_wproof_pd_blks_p/3, xa_air_wproof_pd_ps/3, xa_air_wproof_pd_fs/3, xa_air_wproof_pd_blks/4, xa_air_wproof_parse_fact/2, xa_air_wproof_parse_terms/2, xa_air_wproof_fmt_fact/1, xa_air_wproof_fmt_claim/1, xa_air_wproof_fmt_named/2, xa_air_wproof_fmt_canon/1, xa_air_wproof_fmt_idx/2, xa_air_wproof_fmt_clause/1, xa_air_wproof_fmt_ops/2, xa_air_wproof_fmt_wits/2, xa_air_wproof_fmt_body/1, xa_air_wproof_fmt_entry/2, xa_air_wproof_st_src/4, xa_air_wproof_st_fn/1, xa_air_wproof_st_attach/2, xa_air_wproof_st_sites/4, xa_air_wproof_st_isites/5, xa_air_wproof_st_call_p/2, xa_air_wproof_st_strip/1, xa_air_wproof_st_strip_blks/3, xa_air_wproof_st_twin/2, xa_air_wproof_st_callee/2, xa_air_wproof_st_first_call/1, xa_air_wproof_st_case_p/5, xa_air_wproof_st_callee_twin/0, xa_air_wproof_st_site_attrs/1, xa_air_wproof_st_bounds_p/0, xa_air_wproof_st_changed/1, xa_air_wproof_st_relied/2, xa_air_wproof_st_l/4, xa_air_wproof_st_peer_drop_p/0, xa_air_wproof_ipa_st_p/0, xa_air_v_fcmp_pred_ok_p/1, xa_air_v_check_idx_tail/8, xa_air_v_check_mut_base/7, xa_air_v_check_fcmp/8, xa_air_r2u_ren_ops/7, xa_air_r2u_ren_dsts/3, xa_air_r2u_ren_insts/9, xa_air_r2u_strip_lh/2, xa_air_r2u_build_vren/3, xa_air_r2u_clone_all/15, xa_air_r2u_facts_clean_p/3, xa_air_r2u_try_header/8, xa_air_r2u_emit/15, xa_air_r2m_merge_map/3, xa_air_opt_r2_memfwd_fn/1, xa_air_r2j_bind_params/3, xa_air_r2j_loop_ex/3, xa_air_r2j_loop/2, xa_air_r2rl_cold_trap_p/1, xa_air_r2rl_param_of/5, xa_air_r2rl_no_reg_p/3, xa_air_r2rl_sub_insts/2, xa_air_opt_r2_rec_leaf_fn/1, xa_air_r2eq_targs/3, xa_air_r2eq_dset/4, xa_air_r2eq_no_tgts_p/2, xa_air_opt_r2_split_dom_eq_fn/1]).

%% Parses an S-expression scalar or (v/vec elem lanes) vector type into canonical AIR representation.
xa_air_parse_type(Form) ->
    case is_atom(Form) of
        true -> S = al_str(Form),
        case al_truthy(xa_air_type_valid_p(S)) of
            true -> xa_air_ok(S);
            false -> xa_air_err(("air-parse: invalid type " ++ S))
        end;
        false -> case is_list(Form) of
            true -> case al_truthy(xa_air_type_valid_p(Form)) of
                true -> xa_air_ok(Form);
                false -> xa_air_err(("air-parse: invalid type " ++ Form))
            end;
            false -> case ((is_list(Form) andalso Form =/= []) andalso
                al_truthy(xa_air_proper_list_p(Form)) andalso
                (xa_list_len(Form) =:= 3)) of
                true -> Hd = xa_air_ident_str(al_car(Form)),
                El = xa_air_ident_str(al_nth(1, Form)),
                Lanes = al_nth(2, Form),
                case (((Hd =:= "v") orelse (Hd =:= "vec")) andalso is_list(El)) of
                    true ->
                        Vty = [vec, El, Lanes],
                        case al_truthy(xa_air_type_valid_p(Vty)) of
                            true -> xa_air_ok(Vty);
                            false -> xa_air_err("air-parse: invalid vector type")
                        end;
                    false -> xa_air_err("air-parse: invalid type form")
                end;
                false -> xa_air_err("air-parse: invalid type form")
            end
        end
    end.

%% Parses an S-expression refinement fact (fix, kind, tag, range, len-of, len-is, len-class, the W13-C claims
%% `len-lin` / `shape`, etc.) with domain validation; the internal `cert` wrapper is rejected.
xa_air_parse_fact(Form) ->
    case is_atom(Form) of
        true -> S = al_str(Form),
        case al_truthy(xa_air_fact_valid_p(S)) of
            true -> xa_air_ok(S);
            false -> xa_air_err(("air-parse: invalid fact " ++ S))
        end;
        false -> case is_list(Form) of
            true -> case al_truthy(xa_air_fact_valid_p(Form)) of
                true -> xa_air_ok(Form);
                false -> xa_air_err(("air-parse: invalid fact " ++ Form))
            end;
            false -> case ((is_list(Form) andalso Form =/= []) andalso al_truthy(xa_air_proper_list_p(Form))) of
                true -> Hd = xa_air_ident_str(al_car(Form)),
                N = xa_list_len(Form),
                case ((Hd =:= "kind") andalso (N =:= 2)) of
                    true -> K = xa_air_ident_str(al_nth(1, Form)),
                    case (is_list(K) andalso ((K =:= "list") orelse (not al_null(xa_air_kind_info(K))))) of
                        true -> xa_air_ok(["kind", K]);
                        false -> xa_air_err("air-parse: invalid kind in fact")
                    end;
                    false -> case ((Hd =:= "tag") andalso (N =:= 2)) of
                        true -> Tg = al_nth(1, Form),
                        case (is_number(Tg) andalso (Tg >= 0) andalso (Tg =< 7)) of
                            true -> xa_air_ok(["tag", Tg]);
                            false -> xa_air_err("air-parse: invalid tag in fact")
                        end;
                        false -> case ((Hd =:= "range") andalso (N =:= 3)) of
                            true -> Lo = al_nth(1, Form),
                            Hi = al_nth(2, Form),
                            case (is_number(Lo) andalso is_number(Hi) andalso (Lo =< Hi)) of
                                true -> xa_air_ok(["range", Lo, Hi]);
                                false -> xa_air_err("air-parse: invalid range in fact")
                            end;
                            false -> case ((Hd =:= "len-of") andalso (N =:= 2)) of
                                true -> Vn = xa_air_val_ident_str(al_nth(1, Form)),
                                case is_list(Vn) of
                                    true -> xa_air_ok(["len-of", Vn]);
                                    false -> xa_air_err("air-parse: invalid len-of in fact")
                                end;
                                false -> case (((Hd =:= "len-is") orelse (Hd =:= "len-class")) andalso (N =:= 2)) of
                                    true -> F = [
                                        Hd,
                                        case (Hd =:= "len-is") of
                                            true -> al_nth(1, Form);
                                            false -> xa_air_ident_str(al_nth(1, Form))
                                        end
                                    ],
                                    case al_truthy(xa_air_fact_valid_p(F)) of
                                        true -> xa_air_ok(F);
                                        false -> xa_air_err(("air-parse: invalid " ++ (Hd ++ " in fact")))
                                    end;
                                    false -> case ((Hd =:= "len-lin") orelse (Hd =:= "shape") orelse (Hd =:= "cert")) of
                                        true -> xa_air_wproof_parse_fact(Hd, Form);
                                        false -> xa_air_err("air-parse: invalid fact form")
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> xa_air_err("air-parse: invalid fact form")
            end
        end
    end.

%% Tail-recursively parses a list of refinement facts, short-circuiting on the first error.
xa_air_parse_facts_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_air_ok(lists:reverse(Acc));
        false ->
            Fr = xa_air_parse_fact(al_car(Xs)),
            case al_truthy(xa_air_err_p(Fr)) of
                true -> Fr;
                false -> xa_air_parse_facts_loop(al_cdr(Xs), al_cons(al_cdr(Fr), Acc))
            end
    end.

%% Parses a function or block parameter (bare name defaulting to val, or typed with optional facts).
xa_air_parse_param(Form) ->
    case is_atom(Form) of
        true -> Nm = xa_air_val_ident_str(Form),
        case (Nm =:= nil orelse Nm =:= []) of
            true -> xa_air_err("air-parse: invalid param name");
            false -> xa_air_ok([Nm, "val", nil])
        end;
        false -> case ((is_list(Form) andalso Form =/= []) andalso
            al_truthy(xa_air_proper_list_p(Form)) andalso
            (xa_list_len(Form) >= 2)) of
            true -> Nm_1 = xa_air_val_ident_str(al_car(Form)),
            case (Nm_1 =:= nil orelse Nm_1 =:= []) of
                true -> xa_air_err("air-parse: param name must be non-empty symbol or string (not t)");
                false ->
                    Tr = xa_air_parse_type(al_nth(1, Form)),
                    case al_truthy(xa_air_err_p(Tr)) of
                        true -> Tr;
                        false ->
                            Rest = al_cdr(al_cdr(Form)),
                            case (Rest =:= nil orelse Rest =:= []) of
                                true -> xa_air_ok([Nm_1, al_cdr(Tr), nil]);
                                false -> case al_null(al_cdr(Rest)) of
                                    true -> F1 = al_car(Rest),
                                    case (F1 =:= nil orelse F1 =:= []) of
                                        true -> xa_air_ok([Nm_1, al_cdr(Tr), nil]);
                                        false ->
                                            Sfr = xa_air_parse_fact(F1),
                                            case (not al_truthy(xa_air_err_p(Sfr))) of
                                                true -> xa_air_ok([Nm_1, al_cdr(Tr), [al_cdr(Sfr)]]);
                                                false -> case ((is_list(F1) andalso F1 =/= []) andalso al_truthy(xa_air_proper_list_p(F1))) of
                                                    true -> Lfr = xa_air_parse_facts_loop(F1, nil),
                                                    case al_truthy(xa_air_err_p(Lfr)) of
                                                        true -> Lfr;
                                                        false -> xa_air_ok([Nm_1, al_cdr(Tr), al_cdr(Lfr)])
                                                    end;
                                                    false -> Sfr
                                                end
                                            end
                                    end;
                                    false -> Fr = xa_air_parse_facts_loop(Rest, nil),
                                    case al_truthy(xa_air_err_p(Fr)) of
                                        true -> Fr;
                                        false -> xa_air_ok([Nm_1, al_cdr(Tr), al_cdr(Fr)])
                                    end
                                end
                            end
                    end
            end;
            false -> xa_air_err("air-parse: malformed parameter")
        end
    end.

%% Tail-recursively parses a parameter list into canonical (name type facts) entries.
xa_air_parse_params_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_air_ok(lists:reverse(Acc));
        false ->
            Pr = xa_air_parse_param(al_car(Xs)),
            case al_truthy(xa_air_err_p(Pr)) of
                true -> Pr;
                false -> xa_air_parse_params_loop(al_cdr(Xs), al_cons(al_cdr(Pr), Acc))
            end
    end.

%% Rejects duplicate SSA value names within a parameter list using a balanced string map.
xa_air_check_dup_params_loop(Ps, Seen) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> xa_air_ok(true);
        false ->
            Nm = al_nth(0, al_car(Ps)),
            case al_truthy(xa_sb_has_p(Nm, Seen)) of
                true -> xa_air_err(("air-parse: duplicate SSA value " ++ Nm));
                false -> xa_air_check_dup_params_loop(al_cdr(Ps), xa_sb_put(Nm, true, Seen))
            end
    end.

%% Tail-recursively parses a function's return type signature list.
xa_air_parse_rets_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_air_ok(lists:reverse(Acc));
        false ->
            Tr = xa_air_parse_type(al_car(Xs)),
            case al_truthy(xa_air_err_p(Tr)) of
                true -> Tr;
                false -> xa_air_parse_rets_loop(al_cdr(Xs), al_cons(al_cdr(Tr), Acc))
            end
    end.

%% Folds a list of effect names or integer masks into a validated 9-bit effect bitmask.
xa_air_parse_effs_loop(Xs, Mask) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_air_ok(Mask);
        false ->
            X = al_car(Xs),
            case is_number(X) of
                true ->
                    case ((X >= 0) andalso (X =< 511)) of
                        true -> xa_air_parse_effs_loop(al_cdr(Xs), (Mask bor X));
                        false -> xa_air_err("air-parse: effect mask out of range 0..511")
                    end;
                false ->
                    S = xa_air_ident_str(X),
                    case (S =:= nil orelse S =:= []) of
                        true -> xa_air_err("air-parse: invalid effect entry");
                        false ->
                            B = xa_air_eff_bit(S),
                            case (B =:= 0) of
                                true -> xa_air_err(("air-parse: unknown effect " ++ S));
                                false -> xa_air_parse_effs_loop(al_cdr(Xs), (Mask bor B))
                            end
                    end
            end
    end.

%% Folds a list of capability names or integer masks into a validated 10-bit capability bitmask (0..1023).
xa_air_parse_caps_loop(Xs, Mask) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_air_ok(Mask);
        false ->
            X = al_car(Xs),
            case is_number(X) of
                true ->
                    case ((X >= 0) andalso (X =< 1023)) of
                        true -> xa_air_parse_caps_loop(al_cdr(Xs), (Mask bor X));
                        false -> xa_air_err("air-parse: cap mask out of range 0..1023")
                    end;
                false ->
                    S = xa_air_ident_str(X),
                    case (S =:= nil orelse S =:= []) of
                        true -> xa_air_err("air-parse: invalid cap entry");
                        false ->
                            B = xa_air_cap_bit(S),
                            case (B =:= 0) of
                                true -> xa_air_err(("air-parse: unknown cap " ++ S));
                                false -> xa_air_parse_caps_loop(al_cdr(Xs), (Mask bor B))
                            end
                    end
            end
    end.

%% Canonicalizes textual special floating-point literals (inf, +inf, -inf, nan).
xa_air_special_float_str(S) ->
    Low = string:lowercase(S),
    case ((Low =:= "inf") orelse (Low =:= "+inf")) of
        true -> "inf";
        false -> case (Low =:= "-inf") of
            true -> "-inf";
            false -> case (Low =:= "nan") of
                true -> "nan";
                false -> nil
            end
        end
    end.

%% Parses an (f ...) float immediate payload, accepting numbers, hex bit patterns, and special floats.
xa_air_parse_operand_f(V) ->
    case is_float(V) of
        true -> xa_air_ok(['imm-f', al_str(V)]);
        false -> case is_number(V) of
            true -> xa_air_ok(['imm-f', al_str(al_f64(V))]);
            false -> case is_atom(V) of
                true -> S = al_str(V),
                case al_truthy(xa_air_hex_imm_p(S)) of
                    true -> xa_air_ok(['imm-f', S]);
                    false ->
                        Sp = xa_air_special_float_str(S),
                        case is_list(Sp) of
                            true -> xa_air_ok(['imm-f', Sp]);
                            false -> xa_air_err(("air-parse: invalid (f ...) float literal " ++ S))
                        end
                end;
                false -> case is_list(V) of
                    true -> case al_truthy(xa_air_hex_imm_p(V)) of
                        true -> xa_air_ok(['imm-f', V]);
                        false -> case al_truthy(xa_std_fl_lit_p(V)) of
                            true -> xa_air_ok(['imm-f', al_str(al_f64(V))]);
                            false -> Sp_1 = xa_air_special_float_str(V),
                            case is_list(Sp_1) of
                                true -> xa_air_ok(['imm-f', Sp_1]);
                                false -> xa_air_err(("air-parse: invalid (f ...) float literal " ++ V))
                            end
                        end
                    end;
                    false -> xa_air_err("air-parse: invalid (f ...) operand")
                end
            end
        end
    end.

%% Parses a non-block-ref AIR operand (literals, SSA vars, and tagged immediate forms).
xa_air_parse_simple_operand(Form) ->
    case (Form =:= nil orelse Form =:= []) of
        true -> xa_air_ok(['imm-nil']);
        false -> case (Form =:= true) of
            true -> xa_air_ok(['imm-t']);
            false -> case is_atom(Form) of
                true -> S = al_str(Form),
                case (al_len(S) > 0) of
                    true -> xa_air_ok([var, S]);
                    false -> xa_air_err("air-parse: empty var name")
                end;
                false -> case is_number(Form) of
                    true -> xa_air_ok(['imm-i', Form]);
                    false -> case is_float(Form) of
                        true -> xa_air_ok(['imm-f', al_str(Form)]);
                        false -> case is_list(Form) of
                            true -> xa_air_ok(['imm-str', Form]);
                            false -> case ((is_list(Form) andalso Form =/= []) andalso al_truthy(xa_air_proper_list_p(Form))) of
                                true -> Hd = xa_air_ident_str(al_car(Form)),
                                N = xa_list_len(Form),
                                case ((Hd =:= "i") andalso (N =:= 2) andalso is_number(al_nth(1, Form))) of
                                    true -> xa_air_ok(['imm-i', al_nth(1, Form)]);
                                    false -> case ((Hd =:= "f") andalso (N =:= 2)) of
                                        true -> xa_air_parse_operand_f(al_nth(1, Form));
                                        false -> case ((Hd =:= "sym") andalso (N =:= 2)) of
                                            true -> V = al_nth(1, Form),
                                            case is_atom(V) of
                                                true -> xa_air_ok(['imm-sym', al_str(V)]);
                                                false -> case is_list(V) of
                                                    true -> xa_air_ok(['imm-sym', string:lowercase(V)]);
                                                    false -> xa_air_err("air-parse: invalid (sym ...) operand")
                                                end
                                            end;
                                            false -> case ((Hd =:= "str") andalso (N =:= 2) andalso is_list(al_nth(1, Form))) of
                                                true -> xa_air_ok(['imm-str', al_nth(1, Form)]);
                                                false -> case ((Hd =:= "data") andalso (N =:= 2)) of
                                                    true -> Lbl = xa_air_ident_str(al_nth(1, Form)),
                                                    case (Lbl =:= nil orelse Lbl =:= []) of
                                                        true -> xa_air_err("air-parse: invalid (data ...) operand");
                                                        false -> xa_air_ok(['imm-data', Lbl])
                                                    end;
                                                    false -> case ((Hd =:= "type") andalso (N =:= 2)) of
                                                        true -> Tr = xa_air_parse_type(al_nth(1, Form)),
                                                        case al_truthy(xa_air_err_p(Tr)) of
                                                            true -> Tr;
                                                            false -> xa_air_ok(['imm-type', al_cdr(Tr)])
                                                        end;
                                                        false -> case ((Hd =:= "kind") andalso (N =:= 2)) of
                                                            true -> K = xa_air_ident_str(al_nth(1, Form)),
                                                            case al_truthy(xa_air_guard_kind_p(K)) of
                                                                true -> xa_air_ok(['imm-kind', K]);
                                                                false -> xa_air_err("air-parse: unknown kind in (kind ...)")
                                                            end;
                                                            false -> case ((Hd =:= "fact") andalso (N =:= 2)) of
                                                                true -> Fr = xa_air_parse_fact(al_nth(1, Form)),
                                                                case al_truthy(xa_air_err_p(Fr)) of
                                                                    true -> Fr;
                                                                    false -> xa_air_ok(['imm-fact', al_cdr(Fr)])
                                                                end;
                                                                false -> case (Hd =:= "blk") of
                                                                    true -> xa_air_err("air-parse: nested (blk ...) not allowed inside block-ref args");
                                                                    false -> case ((Hd =:= "v") orelse (Hd =:= "vec")) of
                                                                        true -> Tr_1 = xa_air_parse_type(Form),
                                                                        case al_truthy(xa_air_err_p(Tr_1)) of
                                                                            true -> Tr_1;
                                                                            false -> xa_air_ok(['imm-type', al_cdr(Tr_1)])
                                                                        end;
                                                                        false -> xa_air_err("air-parse: malformed operand form")
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end;
                                false -> xa_air_err("air-parse: malformed operand")
                            end
                        end
                    end
                end
            end
        end
    end.

%% Tail-recursively parses the argument operands passed to a block target reference.
xa_air_parse_blk_ref_args(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_air_ok(lists:reverse(Acc));
        false ->
            Or1 = xa_air_parse_simple_operand(al_car(Xs)),
            case al_truthy(xa_air_err_p(Or1)) of
                true -> Or1;
                false -> xa_air_parse_blk_ref_args(al_cdr(Xs), al_cons(al_cdr(Or1), Acc))
            end
    end.

%% Parses a block jump target as either a bare label or (label arg...) carrying block arguments.
xa_air_parse_blk_ref(Form) ->
    case (is_atom(Form) orelse is_list(Form)) of
        true -> Bn = xa_air_ident_str(Form),
        case (Bn =:= nil orelse Bn =:= []) of
            true -> xa_air_err("air-parse: block ref name must be non-empty symbol or string");
            false -> xa_air_ok(['blk-ref', Bn, nil])
        end;
        false -> case ((is_list(Form) andalso Form =/= []) andalso al_truthy(xa_air_proper_list_p(Form))) of
            true -> Bn_1 = xa_air_ident_str(al_car(Form)),
            case (Bn_1 =:= nil orelse Bn_1 =:= []) of
                true -> xa_air_err("air-parse: block ref name must be non-empty symbol or string");
                false ->
                    Ar = xa_air_parse_blk_ref_args(al_cdr(Form), nil),
                    case al_truthy(xa_air_err_p(Ar)) of
                        true -> Ar;
                        false -> xa_air_ok(['blk-ref', Bn_1, al_cdr(Ar)])
                    end
            end;
            false -> xa_air_err("air-parse: malformed block ref")
        end
    end.

%% Parses any instruction operand, routing (blk ...) forms to block-ref parsing and others to simple operands.
xa_air_parse_operand(Form) ->
    case ((is_list(Form) andalso Form =/= []) andalso
        al_truthy(xa_air_proper_list_p(Form)) andalso
        (xa_list_len(Form) >= 2) andalso
        (xa_air_ident_str(al_car(Form)) =:= "blk")) of
        true -> xa_air_parse_blk_ref(al_cdr(Form));
        false -> xa_air_parse_simple_operand(Form)
    end.

%% Tests whether an S-expression is a trailing metadata clause (facts, src, ord, reuse, cap, eff, attr).
xa_air_clause_head_p(X) ->
    case ((is_list(X) andalso X =/= []) andalso al_truthy(xa_air_proper_list_p(X))) of
        true ->
            Hd = xa_air_ident_str(al_car(X)),
            case (Hd =:= "facts") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (Hd =:= "src") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (Hd =:= "ord") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (Hd =:= "reuse") of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case (Hd =:= "cap") of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    case (Hd =:= "eff") of
                                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                        _ ->
                                                            case (Hd =:= "attr") of
                                                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                _ ->
                                                                    xa_air_reserved_clause_p(Hd)
                                                            end
                                                    end
                                            end
                                    end
                            end
                    end
            end;
        false -> nil
    end.

%% Wave-13 internal trailing clauses: only the compiler creates them in memory, so parsed input must not carry them.
% -spec xa_air_reserved_clause_p(any()) -> boolean().
xa_air_reserved_clause_p(Hd) ->
    ((Hd =:= "wproof") orelse
        (Hd =:= "wproof-body") orelse
        (Hd =:= "wproof-calls") orelse
        (Hd =:= "abi") orelse
        (Hd =:= "fma3") orelse
        (Hd =:= "f16c") orelse
        (Hd =:= "sse41") orelse
        (Hd =:= "fpre") orelse
        (Hd =:= "nz") orelse
        (Hd =:= "u32")).

%% Internal function attributes (`wproof-body`, `wproof-calls`, `fpre`, `h-final`, `mod-local`, `raw-mv`, `raw-f64-v2`,
%% `closed-world`, and the leaf clone compile's `leaf-nojt`), rejected in parsed input as atoms and as list heads since
%% `xa-air-v-has-tag-p` matches both shapes.
% -spec xa_air_reserved_fn_attr_p(any()) -> boolean().
xa_air_reserved_fn_attr_p(X) ->
    K = case ((is_list(X) andalso X =/= []) andalso al_truthy(xa_air_proper_list_p(X))) of
        true -> xa_air_ident_str(al_car(X));
        false -> case (is_atom(X) orelse is_list(X)) of
            true -> xa_air_ident_str(X);
            false -> nil
        end
    end,
    ((K =:= "h-final") orelse
        (K =:= "wproof-body") orelse
        (K =:= "wproof-calls") orelse
        (K =:= "fpre") orelse
        (K =:= "mod-local") orelse
        (K =:= "raw-mv") orelse
        (K =:= "raw-f64-v2") orelse
        (K =:= "closed-world") orelse
        (K =:= "leaf-nojt")).

%% Rejects (attr k v) keys that have dedicated first-class clause syntax.
xa_air_reserved_attr_key_p(K) ->
    case (K =:= "ord") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (K =:= "reuse") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (K =:= "cap") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (K =:= "eff") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (K =:= "facts") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (K =:= "src") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    xa_air_reserved_clause_p(K)
                                            end
                                    end
                            end
                    end
            end
    end.

%% Checks whether an attribute alist already contains a key to detect duplicate clauses.
xa_air_attr_has_key_p(Attrs, K) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> nil;
        false -> case (al_nth(0, al_car(Attrs)) =:= K) of
            true -> true;
            false -> xa_air_attr_has_key_p(al_cdr(Attrs), K)
        end
    end.

%% Strips trailing metadata clauses off a reversed raw argument list, separating operands from clauses.
xa_air_split_tail_clauses_loop(RevXs, Clauses) ->
    case ((is_list(RevXs) andalso RevXs =/= []) andalso al_truthy(xa_air_clause_head_p(al_car(RevXs)))) of
        true -> xa_air_split_tail_clauses_loop(al_cdr(RevXs), al_cons(al_car(RevXs), Clauses));
        false -> al_cons(lists:reverse(RevXs), Clauses)
    end.

%% Parses trailing instruction/terminator clauses into (facts src attrs), enforcing uniqueness and domains.
xa_air_parse_clauses_loop(Xs, Facts, Src, Attrs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_air_ok([Facts, Src, lists:reverse(Attrs)]);
        false ->
            Cl = al_car(Xs),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xa_air_proper_list_p(Cl)))) of
                true -> xa_air_err("air-parse: malformed trailing clause");
                false ->
                    Hd = xa_air_ident_str(al_car(Cl)),
                    N = xa_list_len(Cl),
                    case al_truthy(xa_air_reserved_clause_p(Hd)) of
                        true -> xa_air_err(xa_cat3("air-parse: reserved (", Hd, " ...) clause"));
                        false -> case (Hd =:= "facts") of
                            true -> Fr = xa_air_parse_facts_loop(al_cdr(Cl), nil),
                            case al_truthy(xa_air_err_p(Fr)) of
                                true -> Fr;
                                false -> xa_air_parse_clauses_loop(al_cdr(Xs), xa_append_fast(Facts, al_cdr(Fr)), Src, Attrs)
                            end;
                            false -> case ((Hd =:= "src") andalso (N =:= 2)) of
                                true -> V = al_nth(1, Cl),
                                case ((V =:= nil orelse V =:= []) orelse
                                    (is_number(V) andalso (V >= 0) andalso (V =< 2305843009213693951))) of
                                    true -> xa_air_parse_clauses_loop(al_cdr(Xs), Facts, V, Attrs);
                                    false -> xa_air_err("air-parse: (src ...) expects non-negative fixnum or nil")
                                end;
                                false -> case ((Hd =:= "ord") andalso (N =:= 2)) of
                                    true -> O = xa_air_ident_str(al_nth(1, Cl)),
                                    case ((not is_list(O)) orelse (not al_truthy(xa_air_ord_valid_p(O)))) of
                                        true -> xa_air_err("air-parse: invalid (ord ...) clause");
                                        false -> case al_truthy(xa_air_attr_has_key_p(Attrs, "ord")) of
                                            true -> xa_air_err("air-parse: duplicate (ord ...) clause");
                                            false -> xa_air_parse_clauses_loop(al_cdr(Xs), Facts, Src, al_cons(["ord", O], Attrs))
                                        end
                                    end;
                                    false -> case ((Hd =:= "reuse") andalso (N =< 2)) of
                                        true -> Rv = case (N =:= 2) of
                                            true -> al_nth(1, Cl);
                                            false -> true
                                        end,
                                        case ((not (Rv =:= nil orelse Rv =:= [])) andalso (not (Rv =:= true))) of
                                            true -> xa_air_err("air-parse: (reuse ...) expects boolean or no args");
                                            false -> case al_truthy(xa_air_attr_has_key_p(Attrs, "reuse")) of
                                                true -> xa_air_err("air-parse: duplicate (reuse ...) clause");
                                                false -> xa_air_parse_clauses_loop(
                                                    al_cdr(Xs),
                                                    Facts,
                                                    Src,
                                                    al_cons([
                                                        "reuse",
                                                        case (Rv =:= nil orelse Rv =:= []) of
                                                            true -> nil;
                                                            false -> true
                                                        end
                                                    ], Attrs)
                                                )
                                            end
                                        end;
                                        false -> case ((Hd =:= "cap") andalso (N =:= 2)) of
                                            true -> Cp = xa_air_ident_str(al_nth(1, Cl)),
                                            case ((not is_list(Cp)) orelse (xa_air_cap_bit(Cp) =:= 0)) of
                                                true -> xa_air_err(
                                                    ("air-parse: invalid (cap ...) clause " ++ case is_list(Cp) of
                                                        true -> Cp;
                                                        false -> ""
                                                    end)
                                                );
                                                false -> case al_truthy(xa_air_attr_has_key_p(Attrs, "cap")) of
                                                    true -> xa_air_err("air-parse: duplicate (cap ...) clause");
                                                    false -> xa_air_parse_clauses_loop(al_cdr(Xs), Facts, Src, al_cons(["cap", Cp], Attrs))
                                                end
                                            end;
                                            false -> case ((Hd =:= "eff") andalso (N >= 2)) of
                                                true -> case al_truthy(xa_air_attr_has_key_p(Attrs, "eff")) of
                                                    true -> xa_air_err("air-parse: duplicate (eff ...) clause");
                                                    false ->
                                                        Er = xa_air_parse_effs_loop(al_cdr(Cl), 0),
                                                        case al_truthy(xa_air_err_p(Er)) of
                                                            true -> Er;
                                                            false -> xa_air_parse_clauses_loop(al_cdr(Xs), Facts, Src, al_cons(["eff", al_cdr(Er)], Attrs))
                                                        end
                                                end;
                                                false -> case ((Hd =:= "attr") andalso (N =:= 3)) of
                                                    true -> Ak = xa_air_ident_str(al_nth(1, Cl)),
                                                    case (not is_list(Ak)) of
                                                        true -> xa_air_err("air-parse: invalid (attr ...) key");
                                                        false -> case al_truthy(xa_air_reserved_attr_key_p(Ak)) of
                                                            true -> xa_air_err(("air-parse: reserved attr key " ++ Ak));
                                                            false -> xa_air_parse_clauses_loop(al_cdr(Xs), Facts, Src, al_cons([Ak, al_nth(2, Cl)], Attrs))
                                                        end
                                                    end;
                                                    false -> xa_air_err(
                                                        ("air-parse: invalid or unknown clause " ++ case is_list(Hd) of
                                                            true -> Hd;
                                                            false -> ""
                                                        end)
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
    end.

%% Tail-recursively parses a homogeneous list of general AIR operands.
xa_air_parse_op_list_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_air_ok(lists:reverse(Acc));
        false ->
            Or1 = xa_air_parse_operand(al_car(Xs)),
            case al_truthy(xa_air_err_p(Or1)) of
                true -> Or1;
                false -> xa_air_parse_op_list_loop(al_cdr(Xs), al_cons(al_cdr(Or1), Acc))
            end
    end.

%% Identifies memory and atomic ops whose first argument is a type token rather than a regular operand.
xa_air_op_takes_type0_p(Op) ->
    ((Op =:= "l.load") orelse
        (Op =:= "l.load.imm") orelse
        (Op =:= "l.load.vol") orelse
        (Op =:= "l.store") orelse
        (Op =:= "l.store.vol") orelse
        (Op =:= "l.loadx") orelse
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

%% Identifies call, trap, syscall, and symbol ops whose first argument is a bare symbol name.
xa_air_op_takes_sym0_p(Op) ->
    ((Op =:= "call") orelse
        (Op =:= "call.u") orelse
        (Op =:= "call.rt") orelse
        (Op =:= "call.ext") orelse
        (Op =:= "call.ext.raw") orelse
        (Op =:= "tailcall") orelse
        (Op =:= "tailcall.u") orelse
        (Op =:= "tailcall.rt") orelse
        (Op =:= "h.clo.new") orelse
        (Op =:= "l.cpu.has") orelse
        (Op =:= "l.sys") orelse
        (Op =:= "l.sym.addr") orelse
        (Op =:= "trap")).

%% Identifies guard ops (h.is, h.check) whose first argument is a runtime kind tag.
xa_air_op_takes_kind0_p(Op) ->
    ((Op =:= "h.is") orelse (Op =:= "h.check")).

%% Tests whether a raw argument parses as an explicit (type ...) form or a bare AIR type name.
xa_air_type_form_p(X) ->
    case case (is_list(X) andalso X =/= []) of
        true ->
            case al_truthy(xa_air_proper_list_p(X)) of
                true ->
                    (xa_air_ident_str(al_car(X)) =:= "type");
                false -> nil
            end;
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (not al_truthy(xa_air_err_p(xa_air_parse_type(X))))
    end.

%% Parses a leading type argument, accepting either bare type syntax or explicit (type ...).
xa_air_parse_type_arg0(A0) ->
    case ((is_list(A0) andalso A0 =/= []) andalso
        al_truthy(xa_air_proper_list_p(A0)) andalso
        (xa_air_ident_str(al_car(A0)) =:= "type")) of
        true -> xa_air_parse_simple_operand(A0);
        false ->
            Tr = xa_air_parse_type(A0),
            case al_truthy(xa_air_err_p(Tr)) of
                true -> Tr;
                false -> xa_air_ok(['imm-type', al_cdr(Tr)])
            end
    end.

%% Parses a leading symbol argument, promoting bare symbols or strings to (imm-sym ...) immediates.
xa_air_parse_sym_arg0(A0) ->
    case (is_atom(A0) andalso (not (A0 =:= true))) of
        true -> S = al_str(A0),
        case (al_len(S) > 0) of
            true -> xa_air_ok(['imm-sym', S]);
            false -> xa_air_err("air-parse: empty symbol arg")
        end;
        false -> case is_list(A0) of
            true -> case (al_len(A0) > 0) of
                true -> xa_air_ok(['imm-sym', A0]);
                false -> xa_air_err("air-parse: empty string arg")
            end;
            false -> xa_air_parse_operand(A0)
        end
    end.

%% Checks whether a string is a valid runtime guard kind (header kinds plus fix, nil, number, and list).
xa_air_guard_kind_p(K) ->
    (is_list(K) andalso
        (not (K =:= "t")) andalso
        ((K =:= "fix") orelse
            (K =:= "nil") orelse
            (K =:= "number") orelse
            (K =:= "list") orelse
            (not al_null(xa_air_kind_info(K))))).

%% Parses a leading kind argument for h.is/h.check, accepting bare names or (kind ...).
xa_air_parse_kind_arg0(A0) ->
    case ((is_list(A0) andalso A0 =/= []) andalso
        al_truthy(xa_air_proper_list_p(A0)) andalso
        (xa_air_ident_str(al_car(A0)) =:= "kind")) of
        true -> xa_air_parse_simple_operand(A0);
        false ->
            K = xa_air_ident_str(A0),
            case al_truthy(xa_air_guard_kind_p(K)) of
                true -> xa_air_ok(['imm-kind', K]);
                false ->
                    xa_air_err(
                        ("air-parse: unknown kind " ++ case is_list(K) of
                            true -> K;
                            false -> ""
                        end)
                    )
            end
    end.

%% Parses the refinement fact argument of h.refine, accepting bare fact syntax or (fact ...).
xa_air_parse_fact_arg(A1) ->
    case ((is_list(A1) andalso A1 =/= []) andalso
        al_truthy(xa_air_proper_list_p(A1)) andalso
        (xa_air_ident_str(al_car(A1)) =:= "fact")) of
        true -> xa_air_parse_simple_operand(A1);
        false ->
            Fr = xa_air_parse_fact(A1),
            case al_truthy(xa_air_err_p(Fr)) of
                true -> Fr;
                false -> xa_air_ok(['imm-fact', al_cdr(Fr)])
            end
    end.

%% Parses a switch or h.case arm key (integer, symbol, string, (i ...), or (sym ...)).
xa_air_parse_sw_key(K) ->
    case is_number(K) of
        true -> xa_air_ok(K);
        false -> case is_atom(K) of
            true -> S = al_str(K),
            case (al_len(S) > 0) of
                true -> xa_air_ok(S);
                false -> xa_air_err("air-parse: empty switch key")
            end;
            false -> case is_list(K) of
                true -> case (al_len(K) > 0) of
                    true -> xa_air_ok(K);
                    false -> xa_air_err("air-parse: empty switch key")
                end;
                false -> case ((is_list(K) andalso K =/= []) andalso
                    al_truthy(xa_air_proper_list_p(K)) andalso
                    (xa_air_ident_str(al_car(K)) =:= "sym") andalso
                    (xa_list_len(K) =:= 2)) of
                    true -> S_1 = xa_air_ident_str(al_nth(1, K)),
                    case is_list(S_1) of
                        true -> xa_air_ok(S_1);
                        false -> xa_air_err("air-parse: invalid switch key")
                    end;
                    false -> case ((is_list(K) andalso K =/= []) andalso
                        al_truthy(xa_air_proper_list_p(K)) andalso
                        (xa_air_ident_str(al_car(K)) =:= "i") andalso
                        (xa_list_len(K) =:= 2) andalso
                        is_number(al_nth(1, K))) of
                        true -> xa_air_ok(al_nth(1, K));
                        false -> xa_air_err("air-parse: invalid switch key")
                    end
                end
            end
        end
    end.

%% Parses a single (key target) branch arm into a (sw-arm key blk-ref) record.
xa_air_parse_sw_arm(Arm) ->
    case (not ((is_list(Arm) andalso Arm =/= []) andalso
        al_truthy(xa_air_proper_list_p(Arm)) andalso
        (xa_list_len(Arm) =:= 2))) of
        true -> xa_air_err("air-parse: malformed switch arm");
        false ->
            Kr = xa_air_parse_sw_key(al_car(Arm)),
            case al_truthy(xa_air_err_p(Kr)) of
                true -> Kr;
                false ->
                    Br1 = xa_air_parse_blk_ref(al_nth(1, Arm)),
                    case al_truthy(xa_air_err_p(Br1)) of
                        true -> Br1;
                        false -> xa_air_ok(['sw-arm', al_cdr(Kr), al_cdr(Br1)])
                    end
            end
    end.

%% Tail-recursively parses a list of switch arms into sw-arm records.
xa_air_parse_sw_arms_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_air_ok(lists:reverse(Acc));
        false ->
            Ar = xa_air_parse_sw_arm(al_car(Xs)),
            case al_truthy(xa_air_err_p(Ar)) of
                true -> Ar;
                false -> xa_air_parse_sw_arms_loop(al_cdr(Xs), al_cons(al_cdr(Ar), Acc))
            end
    end.

%% Checks whether an element has the 2-item proper-list shape of a grouped switch arm.
xa_air_grouped_sw_arm_elem_p(A) ->
    case (is_list(A) andalso A =/= []) of
        true ->
            case al_truthy(xa_air_proper_list_p(A)) of true -> (xa_list_len(A) =:= 2); false -> nil end;
        false -> nil
    end.

%% Verifies that every entry in a candidate grouped switch-arm list has valid 2-item arm shape.
xa_air_all_sw_arms_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_grouped_sw_arm_elem_p(al_car(Xs))) of
            true -> xa_air_all_sw_arms_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Distinguishes grouped ((k blk) ...) switch syntax from flat arm lists or tagged (i/sym ...) operands.
xa_air_grouped_sw_arms_p(R1) ->
    case (R1 =:= nil orelse R1 =:= []) of
        true -> true;
        false -> case ((is_list(R1) andalso R1 =/= []) andalso
            al_truthy(xa_air_proper_list_p(R1)) andalso
            al_truthy(xa_air_all_sw_arms_p(R1))) of
            true -> A0 = al_car(R1),
            Hd = xa_air_ident_str(al_car(A0)),
            (((not (Hd =:= "i")) andalso (not (Hd =:= "sym"))) orelse al_pairp(al_nth(1, A0)));
            false -> nil
        end
    end.

%% Recognizes a (default target) clause in switch and h.case forms.
xa_air_default_clause_p(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case al_truthy(xa_air_proper_list_p(X)) of
                true ->
                    ((xa_list_len(X) =:= 2) andalso (xa_air_ident_str(al_car(X)) =:= "default"));
                false -> nil
            end;
        false -> nil
    end.

%% Identifies S-expression heads that denote tagged AIR operands rather than h.case dispatch arms.
xa_air_operand_tag_hd_p(Hd) ->
    ((Hd =:= "i") orelse
        (Hd =:= "f") orelse
        (Hd =:= "sym") orelse
        (Hd =:= "str") orelse
        (Hd =:= "data") orelse
        (Hd =:= "type") orelse
        (Hd =:= "kind") orelse
        (Hd =:= "fact") orelse
        (Hd =:= "blk")).

%% Parses flat h.case arguments, disambiguating (default ...), tagged operands, and (key target) arms.
xa_air_parse_hcase_flat_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_air_ok(lists:reverse(Acc));
        false ->
            X = al_car(Xs),
            case ((is_list(X) andalso X =/= []) andalso
                al_truthy(xa_air_proper_list_p(X)) andalso
                (xa_list_len(X) =:= 2)) of
                true ->
                    Hd = xa_air_ident_str(al_car(X)),
                    X1 = al_nth(1, X),
                    case (Hd =:= "default") of
                        true -> Dr = xa_air_parse_blk_ref(X1),
                        case al_truthy(xa_air_err_p(Dr)) of
                            true -> Dr;
                            false -> xa_air_parse_hcase_flat_loop(al_cdr(Xs), al_cons(al_cdr(Dr), Acc))
                        end;
                        false -> case (al_truthy(xa_air_operand_tag_hd_p(Hd)) andalso (not (is_list(X1) andalso X1 =/= []))) of
                            true -> Or1 = xa_air_parse_operand(X),
                            case al_truthy(xa_air_err_p(Or1)) of
                                true -> Or1;
                                false -> xa_air_parse_hcase_flat_loop(al_cdr(Xs), al_cons(al_cdr(Or1), Acc))
                            end;
                            false -> Ar = xa_air_parse_sw_arm(X),
                            case al_truthy(xa_air_err_p(Ar)) of
                                true -> Ar;
                                false -> xa_air_parse_hcase_flat_loop(al_cdr(Xs), al_cons(al_cdr(Ar), Acc))
                            end
                        end
                    end;
                false ->
                    Or1_1 = xa_air_parse_operand(X),
                    case al_truthy(xa_air_err_p(Or1_1)) of
                        true -> Or1_1;
                        false -> xa_air_parse_hcase_flat_loop(al_cdr(Xs), al_cons(al_cdr(Or1_1), Acc))
                    end
            end
    end.

%% Parses h.case arms and optional default target in either grouped or flat textual syntax.
xa_air_parse_hcase_tail(Rest) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> xa_air_ok(nil);
        false ->
            R1 = al_car(Rest),
            Tail = al_cdr(Rest),
            case (al_truthy(xa_air_grouped_sw_arms_p(R1)) andalso
                ((Tail =:= nil orelse Tail =:= []) orelse al_truthy(xa_air_default_clause_p(al_car(Tail))))) of
                true ->
                    Ar = xa_air_parse_sw_arms_loop(R1, nil),
                    case al_truthy(xa_air_err_p(Ar)) of
                        true -> Ar;
                        false -> case (Tail =:= nil orelse Tail =:= []) of
                            true -> xa_air_ok(al_cdr(Ar));
                            false -> Dr = xa_air_parse_blk_ref(al_nth(1, al_car(Tail))),
                            Rr = xa_air_parse_op_list_loop(al_cdr(Tail), nil),
                            case al_truthy(xa_air_err_p(Dr)) of
                                true -> Dr;
                                false -> case al_truthy(xa_air_err_p(Rr)) of
                                    true -> Rr;
                                    false -> xa_air_ok(xa_append_fast(al_cdr(Ar), al_cons(al_cdr(Dr), al_cdr(Rr))))
                                end
                            end
                        end
                    end;
                false -> xa_air_parse_hcase_flat_loop(Rest, nil)
            end
    end.

%% Parses a leading type argument followed by standard operands for typed memory and cast ops.
xa_air_parse_typed0_and_rest(A0, Rest) ->
    R0 = xa_air_parse_type_arg0(A0),
    case al_truthy(xa_air_err_p(R0)) of
        true -> R0;
        false ->
            Rr = xa_air_parse_op_list_loop(Rest, nil),
            case al_truthy(xa_air_err_p(Rr)) of
                true -> Rr;
                false -> xa_air_ok(al_cons(al_cdr(R0), al_cdr(Rr)))
            end
    end.

%% Parses a leading symbol argument followed by standard operands for calls, traps, and intrinsics.
xa_air_parse_sym0_and_rest(A0, Rest) ->
    R0 = xa_air_parse_sym_arg0(A0),
    case al_truthy(xa_air_err_p(R0)) of
        true -> R0;
        false ->
            Rr = xa_air_parse_op_list_loop(Rest, nil),
            case al_truthy(xa_air_err_p(Rr)) of
                true -> Rr;
                false -> xa_air_ok(al_cons(al_cdr(R0), al_cdr(Rr)))
            end
    end.

%% Parses l.tc.load/l.tc.store arguments, handling the optional leading type before the TC slot name.
xa_air_parse_tc_args(Op, A0, Rest, N) ->
    case (((Op =:= "l.tc.load") andalso ((N =:= 2) orelse (N =:= 3))) orelse
        ((Op =:= "l.tc.store") andalso ((N =:= 3) orelse (N =:= 4)))) of
        true ->
            case al_truthy(xa_air_type_form_p(A0)) of
                true ->
                    R0 = xa_air_parse_type_arg0(A0),
                    R1 = xa_air_parse_sym_arg0(al_car(Rest)),
                    Rr = xa_air_parse_op_list_loop(al_cdr(Rest), nil),
                    case al_truthy(xa_air_err_p(R0)) of
                        true -> R0;
                        false -> case al_truthy(xa_air_err_p(R1)) of
                            true -> R1;
                            false -> case al_truthy(xa_air_err_p(Rr)) of
                                true -> Rr;
                                false -> xa_air_ok([al_cdr(R0) | al_cons(al_cdr(R1), al_cdr(Rr))])
                            end
                        end
                    end;
                false -> xa_air_parse_sym0_and_rest(A0, Rest)
            end;
        false -> xa_air_parse_sym0_and_rest(A0, Rest)
    end.

%% Identifies conversion and broadcast ops that accept an optional leading target-type argument.
xa_air_parse_opt_width_op_p(Op) ->
    ((Op =:= "l.zext") orelse
        (Op =:= "l.sext") orelse
        (Op =:= "l.trunc") orelse
        (Op =:= "l.bitcast") orelse
        ((Op =:= "v.broadcast") orelse (Op =:= "v.pack") orelse (Op =:= "v.packh")) orelse
        (Op =:= "v.movemask") orelse
        (Op =:= "v.widen") orelse
        (Op =:= "v.extract")).

%% Dispatches op-specific argument parsing so bare types, symbols, kinds, facts, and h.case arms normalize cleanly.
xa_air_parse_op_args(Op, RawArgs) ->
    case (RawArgs =:= nil orelse RawArgs =:= []) of
        true -> xa_air_ok(nil);
        false ->
            A0 = al_car(RawArgs),
            Rest = al_cdr(RawArgs),
            N = xa_list_len(RawArgs),
            case al_truthy(xa_air_op_takes_type0_p(Op)) of
                true -> xa_air_parse_typed0_and_rest(A0, Rest);
                false -> case ((Op =:= "l.tc.load") orelse (Op =:= "l.tc.store")) of
                    true -> xa_air_parse_tc_args(Op, A0, Rest, N);
                    false -> case ((Op =:= "l.store.wb") andalso (N =:= 4) andalso al_truthy(xa_air_type_form_p(A0))) of
                        true -> xa_air_parse_typed0_and_rest(A0, Rest);
                        false -> case (al_truthy(xa_air_parse_opt_width_op_p(Op)) andalso
                            (N =:= 2) andalso
                            al_truthy(xa_air_type_form_p(A0))) of
                            true -> xa_air_parse_typed0_and_rest(A0, Rest);
                            false -> case al_truthy(xa_air_op_takes_sym0_p(Op)) of
                                true -> xa_air_parse_sym0_and_rest(A0, Rest);
                                false -> case al_truthy(xa_air_op_takes_kind0_p(Op)) of
                                    true -> R0 = xa_air_parse_kind_arg0(A0),
                                    case al_truthy(xa_air_err_p(R0)) of
                                        true -> R0;
                                        false ->
                                            Rr = xa_air_parse_op_list_loop(Rest, nil),
                                            case al_truthy(xa_air_err_p(Rr)) of
                                                true -> Rr;
                                                false -> xa_air_ok(al_cons(al_cdr(R0), al_cdr(Rr)))
                                            end
                                    end;
                                    false -> case ((Op =:= "h.refine") andalso (N =:= 2)) of
                                        true -> R0_1 = xa_air_parse_operand(A0),
                                        case al_truthy(xa_air_err_p(R0_1)) of
                                            true -> R0_1;
                                            false ->
                                                R1 = xa_air_parse_fact_arg(al_nth(1, RawArgs)),
                                                case al_truthy(xa_air_err_p(R1)) of
                                                    true -> R1;
                                                    false -> xa_air_ok([al_cdr(R0_1), al_cdr(R1)])
                                                end
                                        end;
                                        false -> case ((Op =:= "h.catch.enter") andalso (N =:= 1)) of
                                            true -> Br1 = case ((is_list(A0) andalso A0 =/= []) andalso
                                                al_truthy(xa_air_proper_list_p(A0)) andalso
                                                (xa_air_ident_str(al_car(A0)) =:= "blk")) of
                                                true -> xa_air_parse_blk_ref(al_cdr(A0));
                                                false -> xa_air_parse_blk_ref(A0)
                                            end,
                                            case al_truthy(xa_air_err_p(Br1)) of
                                                true -> Br1;
                                                false -> xa_air_ok([al_cdr(Br1)])
                                            end;
                                            false -> case ((Op =:= "l.fcmp") andalso
                                                (N =:= 3) andalso
                                                (is_atom(A0) orelse
                                                    is_list(A0) orelse
                                                    ((is_list(A0) andalso A0 =/= []) andalso
                                                        al_truthy(xa_air_proper_list_p(A0)) andalso
                                                        (xa_air_ident_str(al_car(A0)) =:= "sym")))) of
                                                true -> xa_air_parse_sym0_and_rest(A0, Rest);
                                                false -> case ((Op =:= "v.reduce") andalso
                                                    ((N =:= 2) orelse (N =:= 3)) andalso
                                                    (is_atom(A0) orelse
                                                        is_list(A0) orelse
                                                        ((is_list(A0) andalso A0 =/= []) andalso
                                                            al_truthy(xa_air_proper_list_p(A0)) andalso
                                                            (xa_air_ident_str(al_car(A0)) =:= "sym")))) of
                                                    true -> xa_air_parse_sym0_and_rest(A0, Rest);
                                                    false -> case ((Op =:= "l.fence") andalso (N =:= 1) andalso is_atom(A0)) of
                                                        true -> S = xa_air_ident_str(A0),
                                                        case (S =:= nil orelse S =:= []) of
                                                            true -> xa_air_err("air-parse: empty fence ordering");
                                                            false -> xa_air_ok([['imm-sym', S]])
                                                        end;
                                                        false -> case (Op =:= "h.struct.new") of
                                                            true -> K0 = xa_air_ident_str(A0),
                                                            case (is_list(K0) andalso (not al_null(xa_air_kind_info(K0)))) of
                                                                true ->
                                                                    Rr_1 = xa_air_parse_op_list_loop(Rest, nil),
                                                                    case al_truthy(xa_air_err_p(Rr_1)) of
                                                                        true -> Rr_1;
                                                                        false -> xa_air_ok(al_cons(['imm-kind', K0], al_cdr(Rr_1)))
                                                                    end;
                                                                false -> xa_air_parse_op_list_loop(RawArgs, nil)
                                                            end;
                                                            false -> case ((Op =:= "h.struct.get") andalso (N =:= 3)) of
                                                                true -> K0_1 = xa_air_ident_str(A0),
                                                                case (is_list(K0_1) andalso (not al_null(xa_air_kind_info(K0_1)))) of
                                                                    true ->
                                                                        Rr_2 = xa_air_parse_op_list_loop(Rest, nil),
                                                                        case al_truthy(xa_air_err_p(Rr_2)) of
                                                                            true -> Rr_2;
                                                                            false -> xa_air_ok(al_cons(['imm-kind', K0_1], al_cdr(Rr_2)))
                                                                        end;
                                                                    false -> xa_air_parse_op_list_loop(RawArgs, nil)
                                                                end;
                                                                false -> case (Op =:= "h.case") of
                                                                    true -> R0_2 = xa_air_parse_operand(A0),
                                                                    case al_truthy(xa_air_err_p(R0_2)) of
                                                                        true -> R0_2;
                                                                        false ->
                                                                            Rr_3 = xa_air_parse_hcase_tail(Rest),
                                                                            case al_truthy(xa_air_err_p(Rr_3)) of
                                                                                true -> Rr_3;
                                                                                false -> xa_air_ok(al_cons(al_cdr(R0_2), al_cdr(Rr_3)))
                                                                            end
                                                                    end;
                                                                    false -> xa_air_parse_op_list_loop(RawArgs, nil)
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

%% Parses a single SSA destination as either a bare name (defaulting to val) or (name type).
xa_air_parse_dst_spec(Spec) ->
    case is_atom(Spec) of
        true -> Nm = xa_air_val_ident_str(Spec),
        case (Nm =:= nil orelse Nm =:= []) of
            true -> xa_air_err("air-parse: invalid dst name");
            false -> xa_air_ok([Nm, "val"])
        end;
        false -> case is_list(Spec) of
            true -> Nm_1 = xa_air_val_ident_str(Spec),
            case (Nm_1 =:= nil orelse Nm_1 =:= []) of
                true -> xa_air_err("air-parse: invalid dst name");
                false -> xa_air_ok([Nm_1, "val"])
            end;
            false -> case ((is_list(Spec) andalso Spec =/= []) andalso
                al_truthy(xa_air_proper_list_p(Spec)) andalso
                (xa_list_len(Spec) =:= 2)) of
                true -> Nm_2 = xa_air_val_ident_str(al_car(Spec)),
                case (Nm_2 =:= nil orelse Nm_2 =:= []) of
                    true -> xa_air_err("air-parse: dst name must be non-empty symbol or string (not t)");
                    false ->
                        Tr = xa_air_parse_type(al_nth(1, Spec)),
                        case al_truthy(xa_air_err_p(Tr)) of
                            true -> Tr;
                            false -> xa_air_ok([Nm_2, al_cdr(Tr)])
                        end
                end;
                false -> xa_air_err("air-parse: malformed dst spec")
            end
        end
    end.

%% Tail-recursively parses a multi-destination list for instructions returning multiple SSA values.
xa_air_parse_dsts_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_air_ok(lists:reverse(Acc));
        false ->
            Dr = xa_air_parse_dst_spec(al_car(Xs)),
            case al_truthy(xa_air_err_p(Dr)) of
                true -> Dr;
                false -> xa_air_parse_dsts_loop(al_cdr(Xs), al_cons(al_cdr(Dr), Acc))
            end
    end.

%% Disambiguates a single typed destination (v i64) from a 2-element list of untyped destinations.
xa_air_single_typed_dst_p(DstForm) ->
    case ((is_list(DstForm) andalso DstForm =/= []) andalso
        al_truthy(xa_air_proper_list_p(DstForm)) andalso
        (xa_list_len(DstForm) =:= 2)) of
        true ->
            Nm = al_car(DstForm),
            Ty = al_nth(1, DstForm),
            ((not al_null(xa_air_val_ident_str(Nm))) andalso
                (not al_truthy(xa_air_err_p(xa_air_parse_type(Ty)))));
        false -> nil
    end.

%% Parses the destination clause of (= dst ...) for bare, single-typed, or multi-value bindings.
xa_air_parse_dsts(DstForm) ->
    case (DstForm =:= nil orelse DstForm =:= []) of
        true -> xa_air_ok(nil);
        false -> case is_atom(DstForm) of
            true -> Nm = xa_air_val_ident_str(DstForm),
            case (Nm =:= nil orelse Nm =:= []) of
                true -> xa_air_err("air-parse: invalid dst name");
                false -> xa_air_ok([[Nm, "val"]])
            end;
            false -> case al_truthy(xa_air_single_typed_dst_p(DstForm)) of
                true -> Tr = xa_air_parse_type(al_nth(1, DstForm)),
                xa_air_ok([[xa_air_val_ident_str(al_car(DstForm)), al_cdr(Tr)]]);
                false -> case ((is_list(DstForm) andalso DstForm =/= []) andalso al_truthy(xa_air_proper_list_p(DstForm))) of
                    true -> xa_air_parse_dsts_loop(DstForm, nil);
                    false -> xa_air_err("air-parse: malformed dst list")
                end
            end
        end
    end.

%% Parses a single AIR instruction in either (= dst (op ...)) or void (op ...) form with trailing clauses.
xa_air_parse_inst(Form) ->
    case (not ((is_list(Form) andalso Form =/= []) andalso al_truthy(xa_air_proper_list_p(Form)))) of
        true -> xa_air_err("air-parse: malformed instruction");
        false ->
            Hd = xa_air_ident_str(al_car(Form)),
            case (Hd =:= "=") of
                true ->
                    case (xa_list_len(Form) < 3) of
                        true -> xa_air_err("air-parse: (= dst (op ...)) requires dst and op form");
                        false ->
                            Dr = xa_air_parse_dsts(al_nth(1, Form)),
                            Opform = al_nth(2, Form),
                            Clauses = al_cdr(al_cdr(al_cdr(Form))),
                            case al_truthy(xa_air_err_p(Dr)) of
                                true -> Dr;
                                false -> case al_null(al_cdr(Dr)) of
                                    true -> xa_air_err("air-parse: = requires at least one destination");
                                    false -> case (not ((is_list(Opform) andalso Opform =/= []) andalso al_truthy(xa_air_proper_list_p(Opform)))) of
                                        true -> xa_air_err("air-parse: expected (op args...) in =");
                                        false -> Op = xa_air_ident_str(al_car(Opform)),
                                        case (Op =:= nil orelse Op =:= []) of
                                            true -> xa_air_err("air-parse: op must be non-empty symbol or string");
                                            false ->
                                                Ar = xa_air_parse_op_args(Op, al_cdr(Opform)),
                                                Cr = xa_air_parse_clauses_loop(Clauses, nil, nil, nil),
                                                case al_truthy(xa_air_err_p(Ar)) of
                                                    true -> Ar;
                                                    false -> case al_truthy(xa_air_err_p(Cr)) of
                                                        true -> Cr;
                                                        false -> Cinfo = al_cdr(Cr),
                                                        xa_air_ok(xa_air_mk_inst(al_cdr(Dr), Op, al_cdr(Ar), al_nth(0, Cinfo), al_nth(1, Cinfo), al_nth(2, Cinfo)))
                                                    end
                                                end
                                        end
                                    end
                                end
                            end
                    end;
                false ->
                    Split = xa_air_split_tail_clauses_loop(lists:reverse(al_cdr(Form)), nil),
                    RawArgs = al_car(Split),
                    Clauses_1 = al_cdr(Split),
                    case (Hd =:= nil orelse Hd =:= []) of
                        true -> xa_air_err("air-parse: op must be non-empty symbol or string");
                        false ->
                            Ar_1 = xa_air_parse_op_args(Hd, RawArgs),
                            Cr_1 = xa_air_parse_clauses_loop(Clauses_1, nil, nil, nil),
                            case al_truthy(xa_air_err_p(Ar_1)) of
                                true -> Ar_1;
                                false -> case al_truthy(xa_air_err_p(Cr_1)) of
                                    true -> Cr_1;
                                    false -> Cinfo_1 = al_cdr(Cr_1),
                                    xa_air_ok(xa_air_mk_inst(nil, Hd, al_cdr(Ar_1), al_nth(0, Cinfo_1), al_nth(1, Cinfo_1), al_nth(2, Cinfo_1)))
                                end
                            end
                    end
            end
    end.

%% Parses a jump terminator supporting both (jump (blk args...)) and shorthand (jump blk args...).
xa_air_parse_jump_term(RawArgs) ->
    case (RawArgs =:= nil orelse RawArgs =:= []) of
        true -> xa_air_err("air-parse: jump requires target block");
        false -> case ((xa_list_len(RawArgs) =:= 1) andalso al_pairp(al_car(RawArgs))) of
            true -> Br1 = xa_air_parse_blk_ref(al_car(RawArgs)),
            case al_truthy(xa_air_err_p(Br1)) of
                true -> Br1;
                false -> xa_air_ok([al_cdr(Br1)])
            end;
            false -> Bn = xa_air_ident_str(al_car(RawArgs)),
            case (Bn =:= nil orelse Bn =:= []) of
                true -> xa_air_err("air-parse: jump target must be block name");
                false ->
                    Ar = xa_air_parse_blk_ref_args(al_cdr(RawArgs), nil),
                    case al_truthy(xa_air_err_p(Ar)) of
                        true -> Ar;
                        false -> xa_air_ok([['blk-ref', Bn, al_cdr(Ar)]])
                    end
            end
        end
    end.

%% Parses a conditional br terminator's condition operand and true/false block references.
xa_air_parse_br_term(RawArgs) ->
    case (not (xa_list_len(RawArgs) =:= 3)) of
        true -> xa_air_err("air-parse: br requires cond and 2 branch targets");
        false ->
            Cnd = xa_air_parse_operand(al_nth(0, RawArgs)),
            B1 = xa_air_parse_blk_ref(al_nth(1, RawArgs)),
            B2 = xa_air_parse_blk_ref(al_nth(2, RawArgs)),
            case al_truthy(xa_air_err_p(Cnd)) of
                true -> Cnd;
                false -> case al_truthy(xa_air_err_p(B1)) of
                    true -> B1;
                    false -> case al_truthy(xa_air_err_p(B2)) of
                        true -> B2;
                        false -> xa_air_ok([al_cdr(Cnd), al_cdr(B1), al_cdr(B2)])
                    end
                end
            end
    end.

%% Splits flat switch arguments at the (default ...) clause into arms, default, and trailing clauses.
xa_air_split_switch_flat(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_air_err("air-parse: switch missing (default ...) clause");
        false -> case al_truthy(xa_air_default_clause_p(al_car(Xs))) of
            true -> xa_air_ok([lists:reverse(Acc), al_car(Xs), al_cdr(Xs)]);
            false -> xa_air_split_switch_flat(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Parses a switch terminator in grouped or flat arm syntax along with its default target and clauses.
xa_air_parse_switch_term(RawArgs) ->
    case (xa_list_len(RawArgs) < 2) of
        true -> xa_air_err("air-parse: switch requires value, arms, and default");
        false ->
            Vr = xa_air_parse_operand(al_car(RawArgs)),
            Rest = al_cdr(RawArgs),
            case al_truthy(xa_air_err_p(Vr)) of
                true -> Vr;
                false ->
                    R1 = al_car(Rest),
                    case (al_truthy(xa_air_grouped_sw_arms_p(R1)) andalso
                        (xa_list_len(Rest) >= 2) andalso
                        al_truthy(xa_air_default_clause_p(al_nth(1, Rest)))) of
                        true ->
                            Ar = xa_air_parse_sw_arms_loop(R1, nil),
                            Dr = xa_air_parse_blk_ref(al_nth(1, al_nth(1, Rest))),
                            Cr = xa_air_parse_clauses_loop(al_cdr(al_cdr(Rest)), nil, nil, nil),
                            case al_truthy(xa_air_err_p(Ar)) of
                                true -> Ar;
                                false -> case al_truthy(xa_air_err_p(Dr)) of
                                    true -> Dr;
                                    false -> case al_truthy(xa_air_err_p(Cr)) of
                                        true -> Cr;
                                        false -> xa_air_ok([al_cons(al_cdr(Vr), xa_append_fast(al_cdr(Ar), [al_cdr(Dr)])), al_cdr(Cr)])
                                    end
                                end
                            end;
                        false ->
                            Sr = xa_air_split_switch_flat(Rest, nil),
                            case al_truthy(xa_air_err_p(Sr)) of
                                true -> Sr;
                                false ->
                                    Sinfo = al_cdr(Sr),
                                    Ar_1 = xa_air_parse_sw_arms_loop(al_nth(0, Sinfo), nil),
                                    Dr_1 = xa_air_parse_blk_ref(al_nth(1, al_nth(1, Sinfo))),
                                    Cr_1 = xa_air_parse_clauses_loop(al_nth(2, Sinfo), nil, nil, nil),
                                    case al_truthy(xa_air_err_p(Ar_1)) of
                                        true -> Ar_1;
                                        false -> case al_truthy(xa_air_err_p(Dr_1)) of
                                            true -> Dr_1;
                                            false -> case al_truthy(xa_air_err_p(Cr_1)) of
                                                true -> Cr_1;
                                                false -> xa_air_ok([al_cons(al_cdr(Vr), xa_append_fast(al_cdr(Ar_1), [al_cdr(Dr_1)])), al_cdr(Cr_1)])
                                            end
                                        end
                                    end
                            end
                    end
            end
    end.

%% Validates that a parsed terminator carries no (facts ...) clause and constructs the air-term record.
xa_air_finish_term(Op, Args, Ci) ->
    case (not al_null(al_nth(0, Ci))) of
        true -> xa_air_err("air-parse: terminators cannot have (facts ...) clause");
        false -> xa_air_ok(xa_air_mk_term(Op, Args, al_nth(1, Ci), al_nth(2, Ci)))
    end.

%% Parses a basic block's final terminator form (br, switch, jump, ret, tailcall, trap, unreachable, h.catch-ret).
xa_air_parse_term(Form) ->
    case (not ((is_list(Form) andalso Form =/= []) andalso al_truthy(xa_air_proper_list_p(Form)))) of
        true -> xa_air_err("air-parse: malformed terminator");
        false ->
            Op = xa_air_ident_str(al_car(Form)),
            case (Op =:= nil orelse Op =:= []) of
                true -> xa_air_err("air-parse: terminator op must be symbol or string");
                false -> case (Op =:= "=") of
                    true -> xa_air_err("air-parse: block cannot end with = instruction");
                    false -> case (Op =:= "br") of
                        true -> Raw = al_cdr(Form),
                        case (xa_list_len(Raw) < 3) of
                            true -> xa_air_err("air-parse: br requires cond and 2 targets");
                            false ->
                                Fixed = [al_nth(0, Raw), al_nth(1, Raw), al_nth(2, Raw)],
                                Clauses = al_cdr(al_cdr(al_cdr(Raw))),
                                Brr = xa_air_parse_br_term(Fixed),
                                Cr = xa_air_parse_clauses_loop(Clauses, nil, nil, nil),
                                case al_truthy(xa_air_err_p(Brr)) of
                                    true -> Brr;
                                    false -> case al_truthy(xa_air_err_p(Cr)) of
                                        true -> Cr;
                                        false -> xa_air_finish_term(Op, al_cdr(Brr), al_cdr(Cr))
                                    end
                                end
                        end;
                        false -> case (Op =:= "switch") of
                            true -> Swr = xa_air_parse_switch_term(al_cdr(Form)),
                            case al_truthy(xa_air_err_p(Swr)) of
                                true -> Swr;
                                false ->
                                    Swi = al_cdr(Swr),
                                    xa_air_finish_term(Op, al_nth(0, Swi), al_nth(1, Swi))
                            end;
                            false -> case (Op =:= "jump") of
                                true -> Raw_1 = al_cdr(Form),
                                case (Raw_1 =:= nil orelse Raw_1 =:= []) of
                                    true -> xa_air_err("air-parse: jump requires target block");
                                    false ->
                                        Split = xa_air_split_tail_clauses_loop(lists:reverse(al_cdr(Raw_1)), nil),
                                        RawArgs = al_cons(al_car(Raw_1), al_car(Split)),
                                        Clauses_1 = al_cdr(Split),
                                        Ar = xa_air_parse_jump_term(RawArgs),
                                        Cr_1 = xa_air_parse_clauses_loop(Clauses_1, nil, nil, nil),
                                        case al_truthy(xa_air_err_p(Ar)) of
                                            true -> Ar;
                                            false -> case al_truthy(xa_air_err_p(Cr_1)) of
                                                true -> Cr_1;
                                                false -> xa_air_finish_term(Op, al_cdr(Ar), al_cdr(Cr_1))
                                            end
                                        end
                                end;
                                false -> Split_1 = xa_air_split_tail_clauses_loop(lists:reverse(al_cdr(Form)), nil),
                                RawArgs_1 = al_car(Split_1),
                                Clauses_2 = al_cdr(Split_1),
                                Ar_1 = xa_air_parse_op_args(Op, RawArgs_1),
                                Cr_2 = xa_air_parse_clauses_loop(Clauses_2, nil, nil, nil),
                                case al_truthy(xa_air_err_p(Ar_1)) of
                                    true -> Ar_1;
                                    false -> case al_truthy(xa_air_err_p(Cr_2)) of
                                        true -> Cr_2;
                                        false -> xa_air_finish_term(Op, al_cdr(Ar_1), al_cdr(Cr_2))
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Tests whether an opcode mnemonic names a block terminator rather than an ordinary instruction.
xa_air_term_op_p(Op) ->
    Info = xa_air_op_info_term(Op),
    (not (Info =:= nil orelse Info =:= [])).

%% Tail-recursively parses a list of non-empty symbol or string attribute tags.
xa_air_parse_str_attrs_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_air_ok(lists:reverse(Acc));
        false ->
            S = xa_air_ident_str(al_car(Xs)),
            case is_list(S) of
                true -> xa_air_parse_str_attrs_loop(al_cdr(Xs), al_cons(S, Acc));
                false -> xa_air_err("air-parse: attr must be non-empty symbol or string")
            end
    end.

%% Parses a block's body forms into sequential instructions and requires the final form to be a terminator.
xa_air_parse_blk_insts_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_air_err("air-parse: block missing terminator");
        false -> case al_null(al_cdr(Xs)) of
            true -> Lastf = al_car(Xs),
            case (not ((is_list(Lastf) andalso Lastf =/= []) andalso al_truthy(xa_air_proper_list_p(Lastf)))) of
                true -> xa_air_err("air-parse: malformed block terminator");
                false ->
                    Hd = xa_air_ident_str(al_car(Lastf)),
                    case (Hd =:= "=") of
                        true -> xa_air_err("air-parse: block cannot end with = instruction");
                        false -> case (is_list(Hd) andalso
                            (not al_truthy(xa_air_term_op_p(Hd))) andalso
                            (not al_null(xa_air_op_info(Hd)))) of
                            true -> xa_air_err(("air-parse: block missing terminator after " ++ Hd));
                            false -> Tr = xa_air_parse_term(Lastf),
                            case al_truthy(xa_air_err_p(Tr)) of
                                true -> Tr;
                                false -> xa_air_ok(al_cons(lists:reverse(Acc), al_cdr(Tr)))
                            end
                        end
                    end
            end;
            false -> Ir = xa_air_parse_inst(al_car(Xs)),
            case al_truthy(xa_air_err_p(Ir)) of
                true -> Ir;
                false -> xa_air_parse_blk_insts_loop(al_cdr(Xs), al_cons(al_cdr(Ir), Acc))
            end
        end
    end.

%% Parses a (block name (params...) [(attrs ...)] insts... term) form into an air-blk record.
xa_air_parse_block(Form, BlkId) ->
    case (not ((is_list(Form) andalso Form =/= []) andalso
        al_truthy(xa_air_proper_list_p(Form)) andalso
        (xa_list_len(Form) >= 4))) of
        true -> xa_air_err("air-parse: malformed block form");
        false ->
            Hd = xa_air_ident_str(al_car(Form)),
            Bname = xa_air_ident_str(al_nth(1, Form)),
            Pforms = al_nth(2, Form),
            Rest = al_cdr(al_cdr(al_cdr(Form))),
            case (not (Hd =:= "block")) of
                true -> xa_air_err("air-parse: expected (block ...)");
                false -> case (Bname =:= nil orelse Bname =:= []) of
                    true -> xa_air_err("air-parse: block name must be non-empty symbol or string");
                    false -> case (not al_truthy(xa_air_proper_list_p(Pforms))) of
                        true -> xa_air_err("air-parse: block params must be a proper list");
                        false -> Pr = xa_air_parse_params_loop(Pforms, nil),
                        case al_truthy(xa_air_err_p(Pr)) of
                            true -> Pr;
                            false ->
                                HasAttrs = case (is_list(Rest) andalso Rest =/= []) of
                                    true ->
                                        case al_pairp(al_car(Rest)) of
                                            true ->
                                                case al_truthy(xa_air_proper_list_p(al_car(Rest))) of
                                                    true ->
                                                        (xa_air_ident_str(al_car(al_car(Rest))) =:= "attrs");
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end,
                                Ar = case al_truthy(HasAttrs) of
                                    true -> xa_air_parse_str_attrs_loop(al_cdr(al_car(Rest)), nil);
                                    false -> xa_air_ok(nil)
                                end,
                                Body = case al_truthy(HasAttrs) of
                                    true -> al_cdr(Rest);
                                    false -> Rest
                                end,
                                case al_truthy(xa_air_err_p(Ar)) of
                                    true -> Ar;
                                    false ->
                                        Br1 = xa_air_parse_blk_insts_loop(Body, nil),
                                        case al_truthy(xa_air_err_p(Br1)) of
                                            true -> Br1;
                                            false ->
                                                Ilist = al_car(al_cdr(Br1)),
                                                Term = al_cdr(al_cdr(Br1)),
                                                xa_air_ok(xa_air_mk_blk(BlkId, Bname, al_cdr(Pr), xa_air_list_to_vec(Ilist), Term, al_cdr(Ar)))
                                        end
                                end
                        end
                    end
                end
            end
    end.

%% Registers block parameter SSA bindings into the function value table, rejecting duplicate names.
xa_air_reg_params_valtbl(Params, BlkId, Valtbl, ValordRev, Vid) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> xa_air_ok([Valtbl, ValordRev, Vid]);
        false ->
            P = al_car(Params),
            Pname = al_nth(0, P),
            Pty = al_nth(1, P),
            Pfacts = al_nth(2, P),
            case al_truthy(xa_sb_has_p(Pname, Valtbl)) of
                true -> xa_air_err(("air-parse: duplicate SSA value " ++ Pname));
                false ->
                    xa_air_reg_params_valtbl(
                        al_cdr(Params),
                        BlkId,
                        xa_sb_put(Pname, [Vid, Pty, Pfacts, BlkId, -1, "param"], Valtbl),
                        al_cons(Pname, ValordRev),
                        al_wrap((Vid + 1))
                    )
            end
    end.

%% Registers an instruction's SSA destination bindings into the value table, rejecting duplicate names.
xa_air_reg_dsts_valtbl(Dsts, Op, Facts, BlkId, Idx, Valtbl, ValordRev, Vid) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> xa_air_ok([Valtbl, ValordRev, Vid]);
        false ->
            D = al_car(Dsts),
            Dname = al_nth(0, D),
            Dty = al_nth(1, D),
            case al_truthy(xa_sb_has_p(Dname, Valtbl)) of
                true -> xa_air_err(("air-parse: duplicate SSA value " ++ Dname));
                false ->
                    xa_air_reg_dsts_valtbl(
                        al_cdr(Dsts),
                        Op,
                        Facts,
                        BlkId,
                        Idx,
                        xa_sb_put(Dname, [Vid, Dty, Facts, BlkId, Idx, Op], Valtbl),
                        al_cons(Dname, ValordRev),
                        al_wrap((Vid + 1))
                    )
            end
    end.

%% Walks all instructions in a block to populate the function's SSA value table and definition order.
xa_air_reg_insts_valtbl(Insts, I, N, BlkId, Valtbl, ValordRev, Vid) ->
    case (I >= N) of
        true -> xa_air_ok([Valtbl, ValordRev, Vid]);
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            Op = xa_air_inst_op(Ins),
            Facts = xa_air_inst_facts(Ins),
            Str = xa_air_reg_dsts_valtbl(Dsts, Op, Facts, BlkId, I, Valtbl, ValordRev, Vid),
            case al_truthy(xa_air_err_p(Str)) of
                true -> Str;
                false ->
                    St = al_cdr(Str),
                    xa_air_reg_insts_valtbl(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        BlkId,
                        al_nth(0, St),
                        al_nth(1, St),
                        al_nth(2, St)
                    )
            end
    end.

%% Parses all blocks in a function while building its value table, definition order, and block-name index.
xa_air_parse_blocks_loop(Bforms, BlkId, BlkAcc, Valtbl, ValordRev, Vid, Blkidx) ->
    case (Bforms =:= nil orelse Bforms =:= []) of
        true -> xa_air_ok([lists:reverse(BlkAcc), Valtbl, lists:reverse(ValordRev), Blkidx]);
        false ->
            Br1 = xa_air_parse_block(al_car(Bforms), BlkId),
            case al_truthy(xa_air_err_p(Br1)) of
                true -> Br1;
                false ->
                    Blk = al_cdr(Br1),
                    Bname = xa_air_blk_name(Blk),
                    Nblkidx = case (not al_truthy(xa_sb_has_p(Bname, Blkidx))) of
                        true -> xa_sb_put(Bname, BlkId, Blkidx);
                        false -> Blkidx
                    end,
                    Stpr = xa_air_reg_params_valtbl(xa_air_blk_params(Blk), BlkId, Valtbl, ValordRev, Vid),
                    case al_truthy(xa_air_err_p(Stpr)) of
                        true -> Stpr;
                        false ->
                            Stp = al_cdr(Stpr),
                            Insts = xa_air_blk_insts(Blk),
                            Stir = xa_air_reg_insts_valtbl(
                                Insts,
                                0,
                                al_len(Insts),
                                BlkId,
                                al_nth(0, Stp),
                                al_nth(1, Stp),
                                al_nth(2, Stp)
                            ),
                            case al_truthy(xa_air_err_p(Stir)) of
                                true -> Stir;
                                false ->
                                    Sti = al_cdr(Stir),
                                    xa_air_parse_blocks_loop(
                                        al_cdr(Bforms),
                                        al_wrap((BlkId + 1)),
                                        al_cons(Blk, BlkAcc),
                                        al_nth(0, Sti),
                                        al_nth(1, Sti),
                                        al_nth(2, Sti),
                                        Nblkidx
                                    )
                            end
                    end
            end
    end.

%% Validates that an (entry ...) function attribute lists at least one valid exported alias.
xa_air_entry_attr_valid_p(Xs) ->
    case (is_list(Xs) andalso Xs =/= []) of true -> xa_air_entry_aliases_ok_p(Xs); false -> nil end.

%% Checks that every entry-point alias in an (entry ...) attribute is a non-empty string or non-t symbol.
xa_air_entry_aliases_ok_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            A = al_car(Xs),
            case ((is_list(A) andalso (al_len(A) > 0)) orelse
                (is_atom(A) andalso (not (A =:= true)) andalso (al_len(al_str(A)) > 0))) of
                true -> xa_air_entry_aliases_ok_p(al_cdr(Xs));
                false -> nil
            end
    end.

%% Parses a function's (attrs ...) clause, folding effects/caps bitmasks and preserving extra attributes.
xa_air_parse_fn_attrs_loop(Xs, Effs, Caps, Attrs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_air_ok([Effs, Caps, lists:reverse(Attrs)]);
        false ->
            X = al_car(Xs),
            case al_truthy(xa_air_reserved_fn_attr_p(X)) of
                true -> xa_air_err(
                    xa_cat3(
                        "air-parse: reserved (",
                        xa_air_ident_str(
                            case (is_list(X) andalso X =/= []) of
                                true -> al_car(X);
                                false -> X
                            end
                        ),
                        " ...) clause"
                    )
                );
                false -> case ((is_list(X) andalso X =/= []) andalso
                    al_truthy(xa_air_proper_list_p(X)) andalso
                    (xa_air_ident_str(al_car(X)) =:= "effects")) of
                    true -> Er = xa_air_parse_effs_loop(al_cdr(X), Effs),
                    case al_truthy(xa_air_err_p(Er)) of
                        true -> Er;
                        false -> xa_air_parse_fn_attrs_loop(al_cdr(Xs), al_cdr(Er), Caps, Attrs)
                    end;
                    false -> case ((is_list(X) andalso X =/= []) andalso
                        al_truthy(xa_air_proper_list_p(X)) andalso
                        (xa_air_ident_str(al_car(X)) =:= "caps")) of
                        true -> Cr = xa_air_parse_caps_loop(al_cdr(X), Caps),
                        case al_truthy(xa_air_err_p(Cr)) of
                            true -> Cr;
                            false -> xa_air_parse_fn_attrs_loop(al_cdr(Xs), Effs, al_cdr(Cr), Attrs)
                        end;
                        false -> case ((is_list(X) andalso X =/= []) andalso
                            al_truthy(xa_air_proper_list_p(X)) andalso
                            (xa_air_ident_str(al_car(X)) =:= "entry")) of
                            true -> case al_truthy(xa_air_entry_attr_valid_p(al_cdr(X))) of
                                true -> xa_air_parse_fn_attrs_loop(al_cdr(Xs), Effs, Caps, al_cons(al_cons(entry, al_cdr(X)), Attrs));
                                false -> xa_air_err("air-parse: (entry ...) requires non-empty string or symbol aliases")
                            end;
                            false -> case (is_atom(X) orelse is_list(X)) of
                                true -> S = xa_air_ident_str(X),
                                case is_list(S) of
                                    true -> xa_air_parse_fn_attrs_loop(al_cdr(Xs), Effs, Caps, al_cons(S, Attrs));
                                    false -> xa_air_err("air-parse: empty function attr")
                                end;
                                false -> case ((is_list(X) andalso X =/= []) andalso al_truthy(xa_air_proper_list_p(X))) of
                                    true -> xa_air_parse_fn_attrs_loop(al_cdr(Xs), Effs, Caps, al_cons(X, Attrs));
                                    false -> xa_air_err("air-parse: invalid function attr")
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Parses a (func name (params) [-> (rets)] [(attrs ...)] blocks...) form into an air-fn record.
xa_air_parse_func(Form) ->
    case (not ((is_list(Form) andalso Form =/= []) andalso
        al_truthy(xa_air_proper_list_p(Form)) andalso
        (xa_list_len(Form) >= 4))) of
        true -> xa_air_err("air-parse: malformed func form");
        false ->
            Hd = xa_air_ident_str(al_car(Form)),
            Fname = xa_air_ident_str(al_nth(1, Form)),
            Pforms = al_nth(2, Form),
            AfterP = al_cdr(al_cdr(al_cdr(Form))),
            case (not (Hd =:= "func")) of
                true -> xa_air_err("air-parse: expected (func ...)");
                false -> case (Fname =:= nil orelse Fname =:= []) of
                    true -> xa_air_err("air-parse: func name must be non-empty symbol or string");
                    false -> case (not al_truthy(xa_air_proper_list_p(Pforms))) of
                        true -> xa_air_err("air-parse: func params must be a proper list");
                        false -> Pr = xa_air_parse_params_loop(Pforms, nil),
                        case al_truthy(xa_air_err_p(Pr)) of
                            true -> Pr;
                            false ->
                                Dpr = xa_air_check_dup_params_loop(al_cdr(Pr), nil),
                                case al_truthy(xa_air_err_p(Dpr)) of
                                    true -> Dpr;
                                    false ->
                                        HasArrow = ((is_list(AfterP) andalso AfterP =/= []) andalso (xa_air_ident_str(al_car(AfterP)) =:= "->")),
                                        Rr = case al_truthy(HasArrow) of
                                            true ->
                                                case (al_pairp(al_cdr(AfterP)) andalso al_truthy(xa_air_proper_list_p(al_nth(1, AfterP)))) of
                                                    true -> xa_air_parse_rets_loop(al_nth(1, AfterP), nil);
                                                    false -> xa_air_err("air-parse: -> must be followed by proper return type list")
                                                end;
                                            false -> xa_air_ok(nil)
                                        end,
                                        Body0 = case al_truthy(HasArrow) of
                                            true -> al_cdr(al_cdr(AfterP));
                                            false -> AfterP
                                        end,
                                        case al_truthy(xa_air_err_p(Rr)) of
                                            true -> Rr;
                                            false ->
                                                HasAttrs = case (is_list(Body0) andalso Body0 =/= []) of
                                                    true ->
                                                        case al_pairp(al_car(Body0)) of
                                                            true ->
                                                                case al_truthy(xa_air_proper_list_p(al_car(Body0))) of
                                                                    true ->
                                                                        (xa_air_ident_str(al_car(al_car(Body0))) =:= "attrs");
                                                                    false -> nil
                                                                end;
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end,
                                                Ar = case al_truthy(HasAttrs) of
                                                    true -> xa_air_parse_fn_attrs_loop(al_cdr(al_car(Body0)), 0, 0, nil);
                                                    false -> xa_air_ok([0, 0, nil])
                                                end,
                                                Bforms = case al_truthy(HasAttrs) of
                                                    true -> al_cdr(Body0);
                                                    false -> Body0
                                                end,
                                                case al_truthy(xa_air_err_p(Ar)) of
                                                    true -> Ar;
                                                    false -> case (Bforms =:= nil orelse Bforms =:= []) of
                                                        true -> xa_air_err("air-parse: func requires at least one block");
                                                        false -> Br1 = xa_air_parse_blocks_loop(Bforms, 0, nil, nil, nil, 0, nil),
                                                        case al_truthy(xa_air_err_p(Br1)) of
                                                            true -> Br1;
                                                            false ->
                                                                Ai = al_cdr(Ar),
                                                                Bi = al_cdr(Br1),
                                                                xa_air_ok(
                                                                    xa_air_mk_fn(
                                                                        Fname,
                                                                        al_cdr(Pr),
                                                                        al_cdr(Rr),
                                                                        al_nth(0, Ai),
                                                                        al_nth(1, Ai),
                                                                        xa_air_list_to_vec(al_nth(0, Bi)),
                                                                        al_nth(1, Bi),
                                                                        al_nth(2, Bi),
                                                                        al_nth(3, Bi),
                                                                        al_nth(2, Ai)
                                                                    )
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
    end.

%% Tests whether a value is a non-float integer in the unsigned byte range 0..255.
xa_air_v_byte_int_p(X) ->
    (is_number(X) andalso (not is_float(X)) andalso (X >= 0) andalso (X =< 255)).

%% Validates that a proper list contains only unsigned byte integers (0..255) for static data payloads.
xa_air_v_byte_list_ok_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> case al_truthy(xa_air_v_byte_int_p(al_car(Xs))) of
                true -> xa_air_v_byte_list_ok_p(al_cdr(Xs));
                false -> nil
            end;
            false -> nil
        end
    end.

%% Tail-recursively verifies that every element of a vector is an unsigned byte (0..255).
xa_air_v_byte_vec_ok_loop(V, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(xa_air_v_byte_int_p(al_at(V, I))) of
            true -> xa_air_v_byte_vec_ok_loop(V, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% Tests whether a value is a vector of valid unsigned bytes (0..255).
xa_air_v_byte_vec_ok_p(V) ->
    case (is_tuple(V) andalso element(1, V) =:= al_vec) of
        true ->
            xa_air_v_byte_vec_ok_loop(V, 0, al_len(V));
        false -> nil
    end.

%% Validates static (data ...) payload shapes for bytes (string/byte-list/byte-vec) and raw (plus integers).
xa_air_v_data_payload_ok_p(Kind, Payload) ->
    case (Kind =:= "bytes") of
        true -> case is_list(Payload) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case xa_air_v_byte_list_ok_p(Payload) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        xa_air_v_byte_vec_ok_p(Payload)
                end
        end;
        false -> case (Kind =:= "raw") of
            true -> case (is_number(Payload) andalso (not is_float(Payload))) of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    case is_list(Payload) of
                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                        _ ->
                            case xa_air_v_byte_list_ok_p(Payload) of
                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                _ ->
                                    xa_air_v_byte_vec_ok_p(Payload)
                            end
                    end
            end;
            false -> true
        end
    end.

%% Checks whether a static data kind is a known heap header kind, bytes, or raw.
xa_air_data_kind_valid_p(K) ->
    ((not al_null(xa_air_kind_info(K))) orelse (K =:= "bytes") orelse (K =:= "raw")).

%% Parses a module-level (data label kind payload) declaration after validating its kind and payload.
xa_air_parse_data(Form) ->
    case (not ((is_list(Form) andalso Form =/= []) andalso
        al_truthy(xa_air_proper_list_p(Form)) andalso
        (xa_list_len(Form) =:= 4))) of
        true -> xa_air_err("air-parse: (data LABEL KIND PAYLOAD) expects 3 arguments");
        false ->
            Lbl = xa_air_ident_str(al_nth(1, Form)),
            Kind = xa_air_ident_str(al_nth(2, Form)),
            Payload = al_nth(3, Form),
            case ((not is_list(Lbl)) orelse (not is_list(Kind))) of
                true -> xa_air_err("air-parse: data label and kind must be non-empty symbols or strings");
                false -> case (not al_truthy(xa_air_data_kind_valid_p(Kind))) of
                    true -> xa_air_err(("air-parse: invalid data kind " ++ Kind));
                    false -> case (not al_truthy(xa_air_v_data_payload_ok_p(Kind, Payload))) of
                        true -> xa_air_err(xa_cat4("air-parse: invalid ", Kind, " data payload on ", Lbl));
                        false -> xa_air_ok([Lbl, Kind, Payload])
                    end
                end
            end
    end.

%% Partitions top-level module body forms into (attrs ...), (data ...), and (func ...) lists.
xa_air_parse_mod_items(Items, DataAcc, FnAcc, AttrAcc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> xa_air_ok([lists:reverse(DataAcc), lists:reverse(FnAcc), lists:reverse(AttrAcc)]);
        false ->
            It = al_car(Items),
            case (not ((is_list(It) andalso It =/= []) andalso al_truthy(xa_air_proper_list_p(It)))) of
                true -> xa_air_err("air-parse: malformed module item");
                false ->
                    Hd = xa_air_ident_str(al_car(It)),
                    case (Hd =:= "attrs") of
                        true -> Ar = xa_air_parse_str_attrs_loop(al_cdr(It), nil),
                        case al_truthy(xa_air_err_p(Ar)) of
                            true -> Ar;
                            false -> xa_air_parse_mod_items(al_cdr(Items), DataAcc, FnAcc, xa_rev_prepend(al_cdr(Ar), AttrAcc))
                        end;
                        false -> case (Hd =:= "data") of
                            true -> Dr = xa_air_parse_data(It),
                            case al_truthy(xa_air_err_p(Dr)) of
                                true -> Dr;
                                false -> xa_air_parse_mod_items(al_cdr(Items), al_cons(al_cdr(Dr), DataAcc), FnAcc, AttrAcc)
                            end;
                            false -> case (Hd =:= "func") of
                                true -> Fr = xa_air_parse_func(It),
                                case al_truthy(xa_air_err_p(Fr)) of
                                    true -> Fr;
                                    false -> xa_air_parse_mod_items(al_cdr(Items), DataAcc, al_cons(al_cdr(Fr), FnAcc), AttrAcc)
                                end;
                                false -> xa_air_err(
                                    ("air-parse: unknown module item " ++ case is_list(Hd) of
                                        true -> Hd;
                                        false -> ""
                                    end)
                                )
                            end
                        end
                    end
            end
    end.

%% Parses an (air-module name ...) S-expression into a complete air-mod record.
xa_air_parse_mod(Form) ->
    case (not ((is_list(Form) andalso Form =/= []) andalso
        al_truthy(xa_air_proper_list_p(Form)) andalso
        (xa_list_len(Form) >= 2))) of
        true -> xa_air_err("air-parse: expected (air-module NAME ...)");
        false ->
            Hd = xa_air_ident_str(al_car(Form)),
            Mname = xa_air_ident_str(al_nth(1, Form)),
            case (not (Hd =:= "air-module")) of
                true -> xa_air_err("air-parse: expected air-module");
                false -> case (Mname =:= nil orelse Mname =:= []) of
                    true -> xa_air_err("air-parse: module name must be non-empty symbol or string");
                    false -> Ir = xa_air_parse_mod_items(al_cdr(al_cdr(Form)), nil, nil, nil),
                    case al_truthy(xa_air_err_p(Ir)) of
                        true -> Ir;
                        false ->
                            Info = al_cdr(Ir),
                            xa_air_ok(xa_air_mk_mod(Mname, al_nth(0, Info), al_nth(1, Info), al_nth(2, Info)))
                    end
                end
            end
    end.

%% Reads textual AIR source via xa-std-parse-lisp and parses its single top-level air-module.
xa_air_parse_str(Src) ->
    case (not is_list(Src)) of
        true -> xa_air_err("air-parse: expected string source");
        false ->
            Forms = xa_std_parse_lisp(Src),
            case (Forms =:= nil orelse Forms =:= []) of
                true -> xa_air_err("air-parse: empty input");
                false -> case (not al_truthy(xa_air_proper_list_p(Forms))) of
                    true -> xa_air_err("air-parse: malformed top-level forms");
                    false -> case al_pairp(al_cdr(Forms)) of
                        true -> xa_air_err("air-parse: expected single air-module form");
                        false -> xa_air_parse_mod(al_car(Forms))
                    end
                end
            end
    end.

%% Renders a normalized scalar or SIMD vector AIR type to its canonical S-expression string.
% -spec xa_air_fmt_type(any()) -> string().
xa_air_fmt_type(Ty) ->
    case is_list(Ty) of
        true -> xa_air_sym_repr(Ty);
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso (al_car(Ty) =:= vec)) of
            true -> xa_cat5("(v ", xa_air_sym_repr(al_nth(1, Ty)), " ", al_str(al_nth(2, Ty)), ")");
            false -> "val"
        end
    end.

%% Renders an atomic or structured AIR refinement fact (kind, tag, range, len-of, len-is, len-class) to canonical text.
% -spec xa_air_fmt_fact(any()) -> string().
xa_air_fmt_fact(F) ->
    case is_list(F) of
        true -> xa_air_sym_repr(F);
        false -> case (is_list(F) andalso F =/= []) of
            true -> Hd = al_car(F),
            case (Hd =:= "kind") of
                true -> ("(kind " ++ (xa_air_sym_repr(al_nth(1, F)) ++ ")"));
                false -> case (Hd =:= "tag") of
                    true -> ("(tag " ++ (al_str(al_nth(1, F)) ++ ")"));
                    false -> case (Hd =:= "range") of
                        true -> xa_cat5("(range ", al_str(al_nth(1, F)), " ", al_str(al_nth(2, F)), ")");
                        false -> case (Hd =:= "len-of") of
                            true -> ("(len-of " ++ (xa_air_sym_repr(al_nth(1, F)) ++ ")"));
                            false -> case (Hd =:= "len-is") of
                                true -> ("(len-is " ++ (al_str(al_nth(1, F)) ++ ")"));
                                false -> case (Hd =:= "len-class") of
                                    true -> ("(len-class " ++ (xa_air_sym_repr(al_nth(1, F)) ++ ")"));
                                    false -> case ((Hd =:= "len-lin") orelse (Hd =:= "shape") orelse (Hd =:= "cert")) of
                                        true -> xa_air_wproof_fmt_fact(F);
                                        false -> xa_std_format_sexp(F)
                                    end
                                end
                            end
                        end
                    end
                end
            end;
            false -> xa_std_format_sexp(F)
        end
    end.

%% Tail-recursively formats a list of refinement facts into printable strings.
% -spec xa_air_fmt_facts_loop(list(), xa_air_str_list()) -> xa_air_str_list().
xa_air_fmt_facts_loop(Fs, Acc) ->
    xa_air_map_list_loop(fun xa_air_fmt_fact/1, Fs, Acc).

%% Formats a function or block parameter as (name type) or (name type (facts...)).
% -spec xa_air_fmt_param(list()) -> string().
xa_air_fmt_param(P) ->
    Nm = xa_air_sym_repr(al_nth(0, P)),
    Ty = xa_air_fmt_type(al_nth(1, P)),
    Fs = al_nth(2, P),
    case (Fs =:= nil orelse Fs =:= []) of
        true -> xa_cat5("(", Nm, " ", Ty, ")");
        false -> xa_cat5("(", Nm, " ", Ty, xa_cat3(" (", xa_air_join_sp(xa_air_fmt_facts_loop(Fs, nil)), "))"))
    end.

%% Formats a parameter list as a parenthesized, space-separated sequence.
% -spec xa_air_fmt_params_loop(list(), xa_air_str_list()) -> string().
xa_air_fmt_params_loop(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> xa_cat3("(", xa_air_join_sp(lists:reverse(Acc)), ")");
        false -> xa_air_fmt_params_loop(al_cdr(Ps), al_cons(xa_air_fmt_param(al_car(Ps)), Acc))
    end.

%% Formats a function's return type list as a parenthesized, space-separated sequence.
% -spec xa_air_fmt_rets_loop(list(), xa_air_str_list()) -> string().
xa_air_fmt_rets_loop(Rs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> xa_cat3("(", xa_air_join_sp(lists:reverse(Acc)), ")");
        false -> xa_air_fmt_rets_loop(al_cdr(Rs), al_cons(xa_air_fmt_type(al_car(Rs)), Acc))
    end.

%% Renders a float immediate as (f literal) for hex/numeric literals or (f "str") for special values.
% -spec xa_air_fmt_imm_f(string()) -> string().
xa_air_fmt_imm_f(S) ->
    case (al_truthy(xa_air_hex_imm_p(S)) orelse al_truthy(xa_std_fl_lit_p(S))) of
        true -> xa_cat3("(f ", S, ")");
        false -> xa_cat3("(f ", xa_std_escape_str(S), ")")
    end.

%% Renders a non-block-ref AIR operand (SSA var or tagged immediate) into canonical syntax.
% -spec xa_air_fmt_simple_operand(any()) -> string().
xa_air_fmt_simple_operand(Opnd) ->
    case (not (is_list(Opnd) andalso Opnd =/= [])) of
        true -> xa_std_format_sexp(Opnd);
        false ->
            Tag = al_car(Opnd),
            case (Tag =:= var) of
                true -> xa_air_sym_repr(al_nth(1, Opnd));
                false -> case (Tag =:= 'imm-i') of
                    true -> xa_cat3("(i ", al_str(al_nth(1, Opnd)), ")");
                    false -> case (Tag =:= 'imm-f') of
                        true -> xa_air_fmt_imm_f(al_nth(1, Opnd));
                        false -> case (Tag =:= 'imm-nil') of
                            true -> "nil";
                            false -> case (Tag =:= 'imm-t') of
                                true -> "t";
                                false -> case (Tag =:= 'imm-sym') of
                                    true -> xa_cat3("(sym ", xa_air_sym_repr(al_nth(1, Opnd)), ")");
                                    false -> case (Tag =:= 'imm-str') of
                                        true -> xa_cat3("(str ", xa_std_escape_str(al_nth(1, Opnd)), ")");
                                        false -> case (Tag =:= 'imm-data') of
                                            true -> xa_cat3("(data ", xa_air_sym_repr(al_nth(1, Opnd)), ")");
                                            false -> case (Tag =:= 'imm-type') of
                                                true -> xa_cat3("(type ", xa_air_fmt_type(al_nth(1, Opnd)), ")");
                                                false -> case (Tag =:= 'imm-kind') of
                                                    true -> xa_cat3("(kind ", xa_air_sym_repr(al_nth(1, Opnd)), ")");
                                                    false -> case (Tag =:= 'imm-fact') of
                                                        true -> xa_cat3("(fact ", xa_air_fmt_fact(al_nth(1, Opnd)), ")");
                                                        false -> case (Tag =:= 'blk-ref') of
                                                            true -> error("air-print: nested blk-ref not allowed in block-ref args");
                                                            false -> xa_std_format_sexp(Opnd)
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

%% Tail-recursively formats a list of simple operands into canonical text fragments.
% -spec xa_air_fmt_simple_op_list_loop(list(), xa_air_str_list()) -> xa_air_str_list().
xa_air_fmt_simple_op_list_loop(Xs, Acc) ->
    xa_air_map_list_loop(fun xa_air_fmt_simple_operand/1, Xs, Acc).

%% Renders a block reference as a parenthesized (label args...) form (used in switch and h.case arms).
% -spec xa_air_fmt_blk_ref_list(list()) -> string().
xa_air_fmt_blk_ref_list(Br1) ->
    Bn = xa_air_sym_repr(al_nth(1, Br1)),
    Args = al_nth(2, Br1),
    case (Args =:= nil orelse Args =:= []) of
        true -> xa_cat3("(", Bn, ")");
        false -> xa_cat4("(", Bn, " ", (xa_air_join_sp(xa_air_fmt_simple_op_list_loop(Args, nil)) ++ ")"))
    end.

%% Renders a br target as bare label when nullary or (label args...) when passing block arguments.
% -spec xa_air_fmt_blk_ref_br(list()) -> string().
xa_air_fmt_blk_ref_br(Br1) ->
    Bn = xa_air_sym_repr(al_nth(1, Br1)),
    Args = al_nth(2, Br1),
    case (Args =:= nil orelse Args =:= []) of
        true -> Bn;
        false -> xa_cat4("(", Bn, " ", (xa_air_join_sp(xa_air_fmt_simple_op_list_loop(Args, nil)) ++ ")"))
    end.

%% Renders a switch arm key as a decimal integer or canonical AIR symbol.
% -spec xa_air_fmt_sw_key(any()) -> string().
xa_air_fmt_sw_key(K) ->
    case is_number(K) of
        true -> al_str(K);
        false -> xa_air_sym_repr(K)
    end.

%% Renders a (sw-arm key blk-ref) entry as (key (label args...)).
% -spec xa_air_fmt_sw_arm(list()) -> string().
xa_air_fmt_sw_arm(Arm) ->
    K = xa_air_fmt_sw_key(al_nth(1, Arm)),
    Br1 = xa_air_fmt_blk_ref_list(al_nth(2, Arm)),
    xa_cat5("(", K, " ", Br1, ")").

%% Renders any instruction operand, including (blk label args...) references and sw-arm entries.
% -spec xa_air_fmt_operand(any()) -> string().
xa_air_fmt_operand(Opnd) ->
    case (not (is_list(Opnd) andalso Opnd =/= [])) of
        true -> xa_std_format_sexp(Opnd);
        false ->
            Tag = al_car(Opnd),
            case (Tag =:= 'blk-ref') of
                true -> Bn = xa_air_sym_repr(al_nth(1, Opnd)),
                Args = al_nth(2, Opnd),
                case (Args =:= nil orelse Args =:= []) of
                    true -> xa_cat3("(blk ", Bn, ")");
                    false -> xa_cat3("(blk ", Bn, (" " ++ (xa_air_join_sp(xa_air_fmt_simple_op_list_loop(Args, nil)) ++ ")")))
                end;
                false -> case (Tag =:= 'sw-arm') of
                    true -> xa_air_fmt_sw_arm(Opnd);
                    false -> xa_air_fmt_simple_operand(Opnd)
                end
            end
    end.

%% Tail-recursively formats a list of general AIR operands into canonical strings.
% -spec xa_air_fmt_op_list_loop(list(), xa_air_str_list()) -> xa_air_str_list().
xa_air_fmt_op_list_loop(Xs, Acc) ->
    xa_air_map_list_loop(fun xa_air_fmt_operand/1, Xs, Acc).

%% Renders an attribute entry as its dedicated clause (ord/reuse/cap/eff) or generic (attr k v).
xa_air_fmt_attr(Kv) ->
    case (not ((is_list(Kv) andalso Kv =/= []) andalso al_pairp(al_cdr(Kv)))) of
        true -> xa_cat3("(attr unknown ", xa_std_format_sexp(Kv), ")");
        false ->
            K = al_nth(0, Kv),
            V = al_nth(1, Kv),
            case (K =:= "ord") of
                true -> xa_cat3(
                    "(ord ",
                    case is_list(V) of
                        true -> xa_air_sym_repr(V);
                        false -> xa_std_format_sexp(V)
                    end,
                    ")"
                );
                false -> case (K =:= "reuse") of
                    true -> case (V =:= nil orelse V =:= []) of
                        true -> "(reuse nil)";
                        false -> "(reuse t)"
                    end;
                    false -> case (K =:= "wproof") of
                        true -> xa_air_wproof_fmt_clause(V);
                        false -> case (K =:= "cap") of
                            true -> xa_cat3(
                                "(cap ",
                                case is_list(V) of
                                    true -> xa_air_sym_repr(V);
                                    false -> xa_std_format_sexp(V)
                                end,
                                ")"
                            );
                            false -> case (K =:= "eff") of
                                true -> case is_number(V) of
                                    true ->
                                        Names = xa_air_eff_names(V),
                                        case (Names =:= nil orelse Names =:= []) of
                                            true -> "(eff 0)";
                                            false -> xa_cat3("(eff ", xa_air_join_sp(Names), ")")
                                        end;
                                    false ->
                                        xa_cat3(
                                            "(eff ",
                                            case is_list(V) of
                                                true -> xa_air_sym_repr(V);
                                                false -> xa_std_format_sexp(V)
                                            end,
                                            ")"
                                        )
                                end;
                                false -> xa_cat5(
                                    "(attr ",
                                    case is_list(K) of
                                        true -> xa_air_sym_repr(K);
                                        false -> xa_std_format_sexp(K)
                                    end,
                                    " ",
                                    xa_std_format_sexp(V),
                                    ")"
                                )
                            end
                        end
                    end
                end
            end
    end.

%% Tail-recursively formats an instruction or terminator attribute list into trailing clause strings.
xa_air_fmt_attrs_clauses(Attrs, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_fmt_attrs_clauses(al_cdr(Attrs), al_cons(xa_air_fmt_attr(al_car(Attrs)), Acc))
    end.

%% Extracts the integer source position from a plain fixnum or an inlined `#(inl pos chain)` tag.
xa_air_fmt_src_pos(Src) ->
    case is_number(Src) of
        true -> Src;
        false -> case ((is_tuple(Src) andalso element(1, Src) =:= al_vec) andalso
            (al_len(Src) >= 2) andalso
            (al_at(Src, 0) =:= inl)) of
            true -> al_at(Src, 1);
            false -> nil
        end
    end.

%% Assembles trailing (facts ...), (src ...), and attribute clauses for canonical printing.
xa_air_fmt_tail_clauses(Facts, Src, Attrs) ->
    C1 = case (Facts =:= nil orelse Facts =:= []) of
        true -> nil;
        false -> [xa_cat3("(facts ", xa_air_join_sp(xa_air_fmt_facts_loop(Facts, nil)), ")")]
    end,
    Spos = xa_air_fmt_src_pos(Src),
    C2 = case (Spos =:= nil orelse Spos =:= []) of
        true -> C1;
        false -> xa_append_fast(C1, [xa_cat3("(src ", al_str(Spos), ")")])
    end,
    C3 = case (Attrs =:= nil orelse Attrs =:= []) of
        true -> C2;
        false -> xa_append_fast(C2, xa_air_fmt_attrs_clauses(Attrs, nil))
    end,
    C3.

%% Formats a single SSA destination binding as (name type).
xa_air_fmt_dst(D) ->
    xa_cat5("(", xa_air_sym_repr(al_nth(0, D)), " ", xa_air_fmt_type(al_nth(1, D)), ")").

%% Formats a multi-value SSA destination list as ((v1 t1) (v2 t2) ...).
xa_air_fmt_dsts_loop(Ds, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> xa_cat3("(", xa_air_join_sp(lists:reverse(Acc)), ")");
        false -> xa_air_fmt_dsts_loop(al_cdr(Ds), al_cons(xa_air_fmt_dst(al_car(Ds)), Acc))
    end.

%% Formats an instruction's destination list, omitting outer parens for single-result bindings.
xa_air_fmt_dsts(Ds) ->
    case al_null(al_cdr(Ds)) of
        true -> xa_air_fmt_dst(al_car(Ds));
        false -> xa_air_fmt_dsts_loop(Ds, nil)
    end.

%% Separates h.case arguments into formatted arms, the optional default block ref, and trailing operands.
xa_air_split_hcase_args(Xs, ArmsAcc, DefBlk, ExtraAcc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [lists:reverse(ArmsAcc), DefBlk, lists:reverse(ExtraAcc)];
        false ->
            X = al_car(Xs),
            case ((is_list(X) andalso X =/= []) andalso
                (al_car(X) =:= 'sw-arm') andalso
                (DefBlk =:= nil orelse DefBlk =:= []) andalso
                (ExtraAcc =:= nil orelse ExtraAcc =:= [])) of
                true -> xa_air_split_hcase_args(al_cdr(Xs), al_cons(xa_air_fmt_sw_arm(X), ArmsAcc), DefBlk, ExtraAcc);
                false -> case ((is_list(X) andalso X =/= []) andalso
                    (al_car(X) =:= 'blk-ref') andalso
                    (DefBlk =:= nil orelse DefBlk =:= []) andalso
                    (ExtraAcc =:= nil orelse ExtraAcc =:= [])) of
                    true -> xa_air_split_hcase_args(al_cdr(Xs), ArmsAcc, X, ExtraAcc);
                    false -> xa_air_split_hcase_args(al_cdr(Xs), ArmsAcc, DefBlk, al_cons(xa_air_fmt_operand(X), ExtraAcc))
                end
            end
    end.

%% Formats h.case into its canonical grouped-arms and (default ...) token sequence.
xa_air_fmt_hcase_parts(Args) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> ["h.case"];
        false ->
            Vstr = xa_air_fmt_operand(al_car(Args)),
            Hc = xa_air_split_hcase_args(al_cdr(Args), nil, nil, nil),
            Arms = al_nth(0, Hc),
            DefBlk = al_nth(1, Hc),
            Extras = al_nth(2, Hc),
            ArmsStr = xa_cat3("(", xa_air_join_sp(Arms), ")"),
            P1 = ["h.case", Vstr, ArmsStr],
            P2 = case (DefBlk =:= nil orelse DefBlk =:= []) of
                true -> P1;
                false -> xa_append_fast(P1, [xa_cat3("(default ", xa_air_fmt_blk_ref_list(DefBlk), ")")])
            end,
            xa_append_fast(P2, Extras)
    end.

%% Renders the (op args...) RHS expression of an assignment instruction, special-casing h.case.
xa_air_fmt_call_str(Op, Args) ->
    case (Op =:= "h.case") of
        true -> xa_cat3("(", xa_air_join_sp(xa_air_fmt_hcase_parts(Args)), ")");
        false ->
            Sop = xa_air_sym_repr(Op),
            case (Args =:= nil orelse Args =:= []) of
                true -> xa_cat3("(", Sop, ")");
                false -> xa_cat5("(", Sop, " ", xa_air_join_sp(xa_air_fmt_op_list_loop(Args, nil)), ")")
            end
    end.

%% Renders a single AIR instruction line (assignment or void form) with 6-space indentation and clauses.
xa_air_fmt_inst(Ins) ->
    Dsts = xa_air_inst_dsts(Ins),
    Op = xa_air_inst_op(Ins),
    Args = xa_air_inst_args(Ins),
    Facts = xa_air_inst_facts(Ins),
    Src = xa_air_inst_src(Ins),
    Attrs = xa_air_inst_attrs(Ins),
    Clauses = xa_air_fmt_tail_clauses(Facts, Src, Attrs),
    case (Dsts =:= nil orelse Dsts =:= []) of
        true ->
            BaseParts = case (Op =:= "h.case") of
                true -> xa_air_fmt_hcase_parts(Args);
                false -> al_cons(xa_air_sym_repr(Op), xa_air_fmt_op_list_loop(Args, nil))
            end,
            Parts = xa_append_fast(BaseParts, Clauses),
            xa_cat3("      (", xa_air_join_sp(Parts), ")");
        false ->
            Dstr = xa_air_fmt_dsts(Dsts),
            Cstr = xa_air_fmt_call_str(Op, Args),
            case (Clauses =:= nil orelse Clauses =:= []) of
                true -> xa_cat5("      (= ", Dstr, " ", Cstr, ")");
                false -> xa_cat5("      (= ", Dstr, (" " ++ Cstr), (" " ++ xa_air_join_sp(Clauses)), ")")
            end
    end.

%% Splits a switch terminator's argument tail into formatted arms and the final default block ref.
xa_air_fmt_switch_arms(Xs, ArmsAcc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [lists:reverse(ArmsAcc)];
        false -> case al_null(al_cdr(Xs)) of
            true -> al_cons(lists:reverse(ArmsAcc), al_car(Xs));
            false -> xa_air_fmt_switch_arms(al_cdr(Xs), al_cons(xa_air_fmt_sw_arm(al_car(Xs)), ArmsAcc))
        end
    end.

%% Renders a block's terminator line with canonical syntax for jump, br, switch, and general terminators.
xa_air_fmt_term(Tm) ->
    Op = xa_air_term_op(Tm),
    Args = xa_air_term_args(Tm),
    Src = xa_air_term_src(Tm),
    Attrs = xa_air_term_attrs(Tm),
    Clauses = xa_air_fmt_tail_clauses(nil, Src, Attrs),
    Core = case ((Op =:= "jump") andalso
        (is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_car(Args)) andalso
        (al_car(al_car(Args)) =:= 'blk-ref')) of
        true -> Br1 = al_car(Args),
        Bn = xa_air_sym_repr(al_nth(1, Br1)),
        Bargs = al_nth(2, Br1),
        ["jump" | al_cons(Bn, xa_air_fmt_simple_op_list_loop(Bargs, nil))];
        false -> case ((Op =:= "br") andalso (xa_list_len(Args) =:= 3)) of
            true -> [
                "br",
                xa_air_fmt_operand(al_nth(0, Args)),
                xa_air_fmt_blk_ref_br(al_nth(1, Args)),
                xa_air_fmt_blk_ref_br(al_nth(2, Args))
            ];
            false -> case ((Op =:= "switch") andalso (xa_list_len(Args) >= 2)) of
                true -> Vstr = xa_air_fmt_operand(al_car(Args)),
                Sa = xa_air_fmt_switch_arms(al_cdr(Args), nil),
                ArmsStr = xa_cat3("(", xa_air_join_sp(al_car(Sa)), ")"),
                DefStr = xa_cat3("(default ", xa_air_fmt_blk_ref_list(al_cdr(Sa)), ")"),
                ["switch", Vstr, ArmsStr, DefStr];
                false -> al_cons(xa_air_sym_repr(Op), xa_air_fmt_op_list_loop(Args, nil))
            end
        end
    end,
    xa_cat3("      (", xa_air_join_sp(xa_append_fast(Core, Clauses)), ")").

%% Tail-recursively formats a list of attribute symbol names using canonical escaping.
xa_air_fmt_sym_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_fmt_sym_list(al_cdr(Xs), al_cons(xa_air_sym_repr(al_car(Xs)), Acc))
    end.

%% Appends all formatted instructions of a basic block onto a reversed string accumulator.
xa_air_fmt_blk_insts(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_fmt_blk_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                ["\n" | al_cons(xa_air_fmt_inst(al_at(Insts, I)), Acc)]
            )
    end.

%% Appends a formatted (block ...) form (header, attrs, instructions, terminator) onto a reversed accumulator.
xa_air_fmt_block(Blk, Acc) ->
    Bname = xa_air_sym_repr(xa_air_blk_name(Blk)),
    Pstr = xa_air_fmt_params_loop(xa_air_blk_params(Blk), nil),
    Attrs = xa_air_blk_attrs(Blk),
    Insts = xa_air_blk_insts(Blk),
    Term = xa_air_blk_term(Blk),
    Acc1 = ["\n" | al_cons(xa_cat4("    (block ", Bname, " ", Pstr), Acc)],
    Acc2 = case (Attrs =:= nil orelse Attrs =:= []) of
        true -> Acc1;
        false -> ["\n" | al_cons(xa_cat3("      (attrs ", xa_air_join_sp(xa_air_fmt_sym_list(Attrs, nil)), ")"), Acc1)]
    end,
    Acc3 = xa_air_fmt_blk_insts(Insts, 0, al_len(Insts), Acc2),
    Acc4 = [")" | al_cons(xa_air_fmt_term(Term), Acc3)],
    Acc4.

%% Appends all formatted basic blocks of a function onto a reversed string accumulator.
xa_air_fmt_fn_blocks(Blocks, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_fmt_fn_blocks(
                Blocks,
                al_wrap((I + 1)),
                N,
                xa_air_fmt_block(al_at(Blocks, I), al_cons("\n", Acc))
            )
    end.

%% Formats non-effects/non-caps function attributes for inclusion in a function's (attrs ...) clause.
xa_air_fmt_fn_extra_attrs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(Xs),
            case (X =:= "mod-local") of
                true -> xa_air_fmt_fn_extra_attrs(al_cdr(Xs), Acc);
                false ->
                    xa_air_fmt_fn_extra_attrs(
                        al_cdr(Xs),
                        al_cons(case is_list(X) of
                            true -> xa_air_sym_repr(X);
                            false -> case ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= "wproof-body")) of
                                true -> xa_air_wproof_fmt_body(X);
                                false -> xa_std_format_sexp(X)
                            end
                        end, Acc)
                    )
            end
    end.

%% Collects formatted (effects ...), (caps ...), and extra attribute entries for a function header.
xa_air_fmt_fn_attrs(Fn) ->
    Effs = xa_air_fn_effects(Fn),
    Caps = xa_air_fn_caps(Fn),
    Extra = xa_air_fn_attrs(Fn),
    P1 = case (Effs =:= 0) of
        true -> nil;
        false -> [xa_cat3("(effects ", xa_air_join_sp(xa_air_eff_names(Effs)), ")")]
    end,
    P2 = case (Caps =:= 0) of
        true -> P1;
        false -> xa_append_fast(P1, [xa_cat3("(caps ", xa_air_join_sp(xa_air_cap_names(Caps)), ")")])
    end,
    P3 = case (Extra =:= nil orelse Extra =:= []) of
        true -> P2;
        false -> xa_append_fast(P2, xa_air_fmt_fn_extra_attrs(Extra, nil))
    end,
    P3.

%% Appends a complete formatted (func ...) definition onto a reversed string accumulator.
xa_air_fmt_fn_into(Fn, Acc) ->
    Fname = xa_air_sym_repr(xa_air_fn_name(Fn)),
    Pstr = xa_air_fmt_params_loop(xa_air_fn_params(Fn), nil),
    Rstr = xa_air_fmt_rets_loop(xa_air_fn_rets(Fn), nil),
    Fattrs = xa_air_fmt_fn_attrs(Fn),
    Blocks = xa_air_fn_blocks(Fn),
    Hdr = xa_cat5("  (func ", Fname, " ", Pstr, (" -> " ++ Rstr)),
    Acc1 = al_cons(Hdr, Acc),
    _Th1 = case (Fattrs =:= nil orelse Fattrs =:= []) of
        true -> Acc1;
        false -> [xa_cat3("    (attrs ", xa_air_join_sp(Fattrs), ")") | al_cons("\n", Acc1)]
    end,
    _Th2 = xa_air_fmt_fn_blocks(Blocks, 0, al_len(Blocks), _Th1),
    al_cons(")", _Th2).

%% Renders a single air-fn record to a canonical S-expression string.
xa_air_print_fn(Fn) ->
    xa_join_rev(xa_air_fmt_fn_into(Fn, nil)).

%% Appends all formatted (data ...) declarations of a module onto a reversed string accumulator.
xa_air_fmt_mod_data(Ds, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Acc;
        false ->
            D = al_car(Ds),
            Line = xa_cat5(
                "  (data ",
                xa_air_sym_repr(al_nth(0, D)),
                " ",
                xa_air_sym_repr(al_nth(1, D)),
                (" " ++ (xa_std_format_sexp(al_nth(2, D)) ++ ")"))
            ),
            xa_air_fmt_mod_data(al_cdr(Ds), [Line | al_cons("\n", Acc)])
    end.

%% Appends all formatted (func ...) definitions of a module onto a reversed string accumulator.
xa_air_fmt_mod_funcs(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false -> xa_air_fmt_mod_funcs(al_cdr(Fns), xa_air_fmt_fn_into(al_car(Fns), al_cons("\n", Acc)))
    end.

%% Renders a complete air-mod record to a canonical round-trippable S-expression string.
xa_air_print_mod(Mod) ->
    Mname = xa_air_sym_repr(xa_air_mod_name(Mod)),
    Attrs = xa_air_mod_attrs(Mod),
    Data = xa_air_mod_data(Mod),
    Funcs = xa_air_mod_funcs(Mod),
    Acc0 = [("(air-module " ++ Mname)],
    _Th1 = case (Attrs =:= nil orelse Attrs =:= []) of
        true -> Acc0;
        false -> [xa_cat3("  (attrs ", xa_air_join_sp(xa_air_fmt_sym_list(Attrs, nil)), ")") | al_cons("\n", Acc0)]
    end,
    _Th2 = xa_air_fmt_mod_data(Data, _Th1),
    _Th3 = xa_air_fmt_mod_funcs(Funcs, _Th2),
    _Th4 = al_cons(")", _Th3),
    xa_join_rev(_Th4).

%% Claim-fact errors of function `fn` (consed onto `acc`): C-F1 `len-lin` / `shape` only on entry and `body_0` loop
%% parameters with peers among the same parameters and never on an instruction; C-F2 no `cert` wrapper anywhere and
%% no claim in AIR-L (a function with no AIR-H operation beyond `h.const` / `h.refine`); C-F3 a `shape` names a
%% `__struct_` symbol; C-N1 no `nt:` string in an attribute, a fact or an `h.const` type.
xa_air_wproof_fact_errs(Fn, Fname, Acc) ->
    Blocks = xa_air_fn_blocks(Fn),
    LP = (not al_truthy(xa_air_wproof_h_ops_p(Blocks, 0))),
    E0 = xa_air_wproof_ps_errs(xa_air_fn_params(Fn), xa_air_fn_params(Fn), true, LP, Fname, Acc),
    E1 = case al_truthy(xa_air_wproof_nt_p(xa_air_fn_attrs(Fn), 4096)) of
        true -> al_cons(("[AIR verify] " ++ (Fname ++ ": nt: string survives (C-N1)")), E0);
        false -> E0
    end,
    xa_air_wproof_blk_errs(Blocks, 0, LP, Fname, E1).

%% True when a block of `blocks` from `b` holds an AIR-H operation other than `h.const` / `h.refine`.
xa_air_wproof_h_ops_p(Blocks, B) ->
    case (B >= al_len(Blocks)) of
        true -> nil;
        false -> case al_truthy(xa_air_wproof_h_insts_p(xa_air_blk_insts(al_at(Blocks, B)), 0)) of
            true -> true;
            false -> xa_air_wproof_h_ops_p(Blocks, al_wrap((B + 1)))
        end
    end.

%% Scan of instructions `i..` for xa-air-wproof-h-ops-p.
xa_air_wproof_h_insts_p(Insts, I) ->
    case (I >= al_len(Insts)) of
        true -> nil;
        false -> case al_truthy(begin
            O = al_str(xa_air_inst_op(al_at(Insts, I))),
            case al_truthy(string_eq_at(O, 0, "h.")) of
                true ->
                    ((not (O =:= "h.const")) andalso (not (O =:= "h.refine")));
                false -> nil
            end
        end) of
            true -> true;
            false -> xa_air_wproof_h_insts_p(Insts, al_wrap((I + 1)))
        end
    end.

%% Errors of blocks `b..`: their parameters (claims allowed only on block 0 and `body_0` of AIR-H) and instructions.
xa_air_wproof_blk_errs(Blocks, B, LP, Fname, Acc) ->
    case (B >= al_len(Blocks)) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, B),
            Ps = xa_air_blk_params(Blk),
            E1 = xa_air_wproof_ps_errs(
                Ps,
                Ps,
                ((B =:= 0) orelse (xa_air_blk_name(Blk) =:= "body_0")),
                LP,
                Fname,
                Acc
            ),
            xa_air_wproof_blk_errs(
                Blocks,
                al_wrap((B + 1)),
                LP,
                Fname,
                xa_air_wproof_inst_errs(xa_air_blk_insts(Blk), 0, Fname, E1)
            )
    end.

%% Errors of parameters `ps` (peer scope `all`, claims placed legally when `ok-place` and not AIR-L `l-p`).
xa_air_wproof_ps_errs(Ps, All, OkPlace, LP, Fname, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            xa_air_wproof_ps_errs(
                al_cdr(Ps),
                All,
                OkPlace,
                LP,
                Fname,
                xa_air_wproof_fs_errs(xa_air_v_param_facts(al_car(Ps)), All, OkPlace, LP, Fname, Acc)
            )
    end.

%% Errors of the fact list `fs` of one parameter.
xa_air_wproof_fs_errs(Fs, All, OkPlace, LP, Fname, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            F = al_car(Fs),
            H = case (is_list(F) andalso F =/= []) of
                true -> al_str(al_car(F));
                false -> ""
            end,
            E = case al_truthy(xa_air_wproof_nt_p(F, 256)) of
                true -> "nt: string survives (C-N1)";
                false -> case (H =:= "cert") of
                    true -> "internal (cert ...) fact (C-F2)";
                    false -> case (not ((H =:= "len-lin") orelse (H =:= "shape"))) of
                        true -> nil;
                        false -> case al_truthy(LP) of
                            true -> "len-lin / shape claim survives into AIR-L (C-F2)";
                            false -> case (not al_truthy(OkPlace)) of
                                true -> "len-lin / shape claim off an entry or body_0 parameter (C-F1)";
                                false -> case ((H =:= "shape") andalso (not al_truthy(string_eq_at(al_str(al_nth(1, F)), 0, "__struct_")))) of
                                    true -> "shape names no struct symbol (C-F3)";
                                    false -> case ((H =:= "len-lin") andalso (not al_truthy(xa_air_wproof_peers_in_p(al_cdr(al_cdr(F)), All)))) of
                                        true -> "len-lin peer is no parameter of the same list (C-F1)";
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end,
            xa_air_wproof_fs_errs(
                al_cdr(Fs),
                All,
                OkPlace,
                LP,
                Fname,
                case (E =:= nil orelse E =:= []) of
                    true -> Acc;
                    false -> al_cons(("[AIR verify] " ++ (Fname ++ (": " ++ E))), Acc)
                end
            )
    end.

%% True when every `(C P)` term of `ts` names a parameter of `ps`.
xa_air_wproof_peers_in_p(Ts, Ps) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> true;
        false -> case (al_pairp(al_car(Ts)) andalso
            al_truthy(xa_air_wproof_param_named_p(Ps, al_str(al_nth(1, al_car(Ts)))))) of
            true -> xa_air_wproof_peers_in_p(al_cdr(Ts), Ps);
            false -> nil
        end
    end.

%% True when a parameter of `ps` is named `n`.
xa_air_wproof_param_named_p(Ps, N) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (xa_air_v_param_name(al_car(Ps)) =:= N) of
            true -> true;
            false -> xa_air_wproof_param_named_p(al_cdr(Ps), N)
        end
    end.

%% Errors of instructions `i..`: a claim or `cert` in instruction facts (C-F1 / C-F2) and `nt:` strings (C-N1).
xa_air_wproof_inst_errs(Insts, I, Fname, Acc) ->
    case (I >= al_len(Insts)) of
        true -> Acc;
        false ->
            X = al_at(Insts, I),
            E = case al_truthy(xa_air_wproof_facts_claim_p(xa_air_inst_facts(X))) of
                true -> "claim or (cert ...) fact on an instruction (C-F1/C-F2)";
                false -> case (al_truthy(xa_air_wproof_nt_p(xa_air_inst_facts(X), 256)) orelse
                    al_truthy(xa_air_wproof_nt_p(xa_air_inst_attrs(X), 256)) orelse
                    ((al_str(xa_air_inst_op(X)) =:= "h.const") andalso
                        (xa_air_v_op_tag(al_car(xa_air_inst_args(X))) =:= 'imm-type') andalso
                        al_truthy(xa_air_wproof_nt_p(xa_air_inst_args(X), 64)))) of
                    true -> "nt: string survives (C-N1)";
                    false -> nil
                end
            end,
            xa_air_wproof_inst_errs(
                Insts,
                al_wrap((I + 1)),
                Fname,
                case (E =:= nil orelse E =:= []) of
                    true -> Acc;
                    false -> al_cons(("[AIR verify] " ++ (Fname ++ (": " ++ E))), Acc)
                end
            )
    end.

%% True when the tree `x` (at most `k` nodes visited) holds a string or symbol starting with `nt:`.
xa_air_wproof_nt_p(X, K) ->
    xa_air_wproof_nt_loop([X], K).

%% Worklist loop of xa-air-wproof-nt-p.
xa_air_wproof_nt_loop(Stk, K) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (K =< 0)) of
        true -> nil;
        false -> case al_pairp(al_car(Stk)) of
            true -> xa_air_wproof_nt_loop(
                [al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))],
                al_wrap((K - 1))
            );
            false -> case ((is_list(al_car(Stk)) orelse (is_atom(al_car(Stk)) andalso (not al_null(al_car(Stk))))) andalso
                al_truthy(string_eq_at(al_str(al_car(Stk)), 0, "nt:"))) of
                true -> true;
                false -> xa_air_wproof_nt_loop(al_cdr(Stk), al_wrap((K - 1)))
            end
        end
    end.

%% Defensive peer drop (Section 7.1) at the start of the AIR-L pipeline: every `len-of` fact on a parameter that names
%% no value of `fn`, and every `len-lin` / `shape` / `cert` claim, is removed; `fn` itself when none is present.
xa_air_wproof_peer_drop(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    case (not ((is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) andalso
        (al_truthy(xa_air_wproof_pd_ps_p(xa_air_fn_params(Fn), xa_air_fn_valtbl(Fn))) orelse
            al_truthy(xa_air_wproof_pd_blks_p(Blocks, 0, xa_air_fn_valtbl(Fn)))))) of
        true -> Fn;
        false ->
            xa_air_mk_fn(
                xa_air_fn_name(Fn),
                xa_air_wproof_pd_ps(xa_air_fn_params(Fn), xa_air_fn_valtbl(Fn), nil),
                xa_air_fn_rets(Fn),
                xa_air_fn_effects(Fn),
                xa_air_fn_caps(Fn),
                xa_air_list_to_vec(xa_air_wproof_pd_blks(Blocks, 0, xa_air_fn_valtbl(Fn), nil)),
                xa_air_fn_valtbl(Fn),
                xa_air_fn_valord(Fn),
                xa_air_fn_blkidx(Fn),
                xa_air_fn_attrs(Fn)
            )
    end.

%% True for a parameter fact the peer drop removes.
xa_air_wproof_pd_fact_p(F, Vt) ->
    case xa_air_wproof_claim_p(F) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((is_list(F) andalso F =/= []) andalso
                (al_str(al_car(F)) =:= "len-of") andalso
                al_pairp(al_cdr(F)) andalso
                al_null(xa_air_v_val_entry(al_str(al_nth(1, F)), Vt)))
    end.

%% True when a parameter of `ps` carries a fact the peer drop removes.
xa_air_wproof_pd_ps_p(Ps, Vt) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_wproof_pd_fs_p(xa_air_v_param_facts(al_car(Ps)), Vt)) of
            true -> true;
            false -> xa_air_wproof_pd_ps_p(al_cdr(Ps), Vt)
        end
    end.

%% True when the fact list `fs` holds a fact the peer drop removes.
xa_air_wproof_pd_fs_p(Fs, Vt) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_wproof_pd_fact_p(al_car(Fs), Vt)) of
            true -> true;
            false -> xa_air_wproof_pd_fs_p(al_cdr(Fs), Vt)
        end
    end.

%% True when the function or a block of `blocks` (from `b`) carries a fact the peer drop removes.
xa_air_wproof_pd_blks_p(Blocks, B, Vt) ->
    case (B >= al_len(Blocks)) of
        true -> nil;
        false -> case al_truthy(xa_air_wproof_pd_ps_p(xa_air_blk_params(al_at(Blocks, B)), Vt)) of
            true -> true;
            false -> xa_air_wproof_pd_blks_p(Blocks, al_wrap((B + 1)), Vt)
        end
    end.

%% Parameters `ps` with the dropped facts removed.
xa_air_wproof_pd_ps(Ps, Vt, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            Fs = xa_air_wproof_pd_fs(xa_air_v_param_facts(P), Vt, nil),
            xa_air_wproof_pd_ps(
                al_cdr(Ps),
                Vt,
                al_cons(case (Fs =:= nil orelse Fs =:= []) of
                    true -> [al_nth(0, P), al_nth(1, P)];
                    false -> [al_nth(0, P), al_nth(1, P), Fs]
                end, Acc)
            )
    end.

%% Fact list `fs` without the dropped facts.
xa_air_wproof_pd_fs(Fs, Vt, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_air_wproof_pd_fact_p(al_car(Fs), Vt)) of
            true -> xa_air_wproof_pd_fs(al_cdr(Fs), Vt, Acc);
            false -> xa_air_wproof_pd_fs(al_cdr(Fs), Vt, al_cons(al_car(Fs), Acc))
        end
    end.

%% Blocks `b..` with the dropped parameter facts removed.
xa_air_wproof_pd_blks(Blocks, B, Vt, Acc) ->
    case (B >= al_len(Blocks)) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Blocks, B),
            xa_air_wproof_pd_blks(
                Blocks,
                al_wrap((B + 1)),
                Vt,
                al_cons(case al_truthy(xa_air_wproof_pd_ps_p(xa_air_blk_params(Blk), Vt)) of
                    true ->
                        xa_air_mk_blk(
                            xa_air_blk_id(Blk),
                            xa_air_blk_name(Blk),
                            xa_air_wproof_pd_ps(xa_air_blk_params(Blk), Vt, nil),
                            xa_air_blk_insts(Blk),
                            xa_air_blk_term(Blk),
                            xa_air_blk_attrs(Blk)
                        );
                    false -> Blk
                end, Acc)
            )
    end.

%% Parse a W13-C claim fact form `(len-lin K (C P) ...)` or `(shape NAME)` (head `hd`) into its validated fact; the
%% internal `(cert ...)` wrapper is never accepted from input.
xa_air_wproof_parse_fact(Hd, Form) ->
    case (Hd =:= "cert") of
        true -> xa_air_err("air-parse: reserved (cert ...) fact");
        false -> case (Hd =:= "shape") of
            true -> F = ["shape", xa_air_ident_str(al_nth(1, Form))],
            case ((xa_list_len(Form) =:= 2) andalso al_truthy(xa_air_fact_valid_p(F))) of
                true -> xa_air_ok(F);
                false -> xa_air_err("air-parse: invalid shape in fact")
            end;
            false -> Ts = xa_air_wproof_parse_terms(al_cdr(al_cdr(Form)), nil),
            F_1 = case (Ts =:= bad) of
                true -> nil;
                false -> ["len-lin" | al_cons(al_nth(1, Form), Ts)]
            end,
            case ((is_list(F_1) andalso F_1 =/= []) andalso al_truthy(xa_air_fact_valid_p(F_1))) of
                true -> xa_air_ok(F_1);
                false -> xa_air_err("air-parse: invalid len-lin in fact")
            end
        end
    end.

%% `(C "P")` terms of a parsed `len-lin` form, or 'bad.
xa_air_wproof_parse_terms(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Xs)) andalso
            al_truthy(xa_air_proper_list_p(al_car(Xs))) andalso
            (xa_list_len(al_car(Xs)) =:= 2) andalso
            is_number(al_nth(0, al_car(Xs)))) of
            true -> P = xa_air_val_ident_str(al_nth(1, al_car(Xs))),
            case is_list(P) of
                true -> xa_air_wproof_parse_terms(al_cdr(Xs), al_cons([al_nth(0, al_car(Xs)), P], Acc));
                false -> bad
            end;
            false -> bad
        end
    end.

%% Canonical text of a claim fact (`len-lin`, `shape`) or of the internal `cert` wrapper (dumps only).
xa_air_wproof_fmt_fact(F) ->
    case (al_car(F) =:= "cert") of
        true -> ("(cert " ++ (xa_air_wproof_fmt_claim(al_nth(1, F)) ++ ")"));
        false -> xa_air_wproof_fmt_claim(F)
    end.

%% Canonical text of a `len-lin` or `shape` claim.
xa_air_wproof_fmt_claim(F) ->
    case (not (is_list(F) andalso F =/= [])) of
        true -> xa_std_format_sexp(F);
        false -> case (al_car(F) =:= "shape") of
            true -> ("(shape " ++ (xa_air_sym_repr(al_str(al_nth(1, F))) ++ ")"));
            false -> ("(len-lin " ++ (al_str(al_nth(1, F)) ++ (xa_air_wproof_fmt_named(al_cdr(al_cdr(F)), nil) ++ ")")))
        end
    end.

%% ` (C P)` texts of named `len-lin` terms.
xa_air_wproof_fmt_named(Ts, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> xa_join_rev(Acc);
        false ->
            xa_air_wproof_fmt_named(
                al_cdr(Ts),
                al_cons((" (" ++ (al_str(al_nth(0, al_car(Ts))) ++ (" " ++ (xa_air_sym_repr(al_str(al_nth(1, al_car(Ts)))) ++ ")")))), Acc)
            )
    end.

%% Text `(len-lin K (C J) ...)` of a canonical fact `(K . ((J . C) ...))`, peers named by parameter index, or
%% `(shape S)` of a `shape` fact.
xa_air_wproof_fmt_canon(Cn) ->
    case al_truthy(xa_air_wproof_shape_p(Cn)) of
        true -> ("(shape " ++ (xa_air_sym_repr(al_str(al_nth(1, Cn))) ++ ")"));
        false -> ("(len-lin " ++ (al_str(al_car(Cn)) ++ (xa_air_wproof_fmt_idx(al_cdr(Cn), nil) ++ ")")))
    end.

%% ` (C J)` texts of canonical terms.
xa_air_wproof_fmt_idx(Ts, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> xa_join_rev(Acc);
        false ->
            xa_air_wproof_fmt_idx(
                al_cdr(Ts),
                al_cons((" (" ++ (al_str(al_cdr(al_car(Ts))) ++ (" " ++ (al_str(al_car(al_car(Ts))) ++ ")")))), Acc)
            )
    end.

%% Text of a `wproof` clause `(ID ("ops" V ...) ("wit" (I KIND canon) ...))`: `(attr wproof (ID (ops V ...) (wit (I KIND
%% FACT) ...)))`, printed for dumps only. The compiler parser rejects the reserved `wproof` attribute key, and the
%% generic `(attr ...)` shape keeps the dump readable by `alien-ir-verify`, which treats it as an untrusted claim.
xa_air_wproof_fmt_clause(V) ->
    case (not ((is_list(V) andalso V =/= []) andalso al_pairp(al_cdr(V)) andalso al_pairp(al_cdr(al_cdr(V))))) of
        true -> "(attr wproof ?)";
        false -> ("(attr wproof (" ++ (xa_air_sym_repr(al_str(al_car(V))) ++ (" (ops" ++ (xa_air_wproof_fmt_ops(al_cdr(al_nth(1, V)), nil) ++ (") (wit" ++ (xa_air_wproof_fmt_wits(al_cdr(al_nth(2, V)), nil) ++ ")))"))))))
    end.

%% ` V` texts of clause operands (`_` for a non-variable operand).
xa_air_wproof_fmt_ops(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_join_rev(Acc);
        false ->
            xa_air_wproof_fmt_ops(
                al_cdr(Xs),
                al_cons((" " ++ case is_list(al_car(Xs)) of
                    true -> xa_air_sym_repr(al_car(Xs));
                    false -> "_"
                end), Acc)
            )
    end.

%% ` (I KIND FACT)` texts of clause witnesses.
xa_air_wproof_fmt_wits(Ws, Acc) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> xa_join_rev(Acc);
        false ->
            W = al_car(Ws),
            xa_air_wproof_fmt_wits(
                al_cdr(Ws),
                al_cons(case ((is_list(W) andalso W =/= []) andalso
                    al_pairp(al_cdr(W)) andalso
                    al_pairp(al_cdr(al_cdr(W))) andalso
                    al_pairp(al_nth(2, W))) of
                    true -> (" (" ++ (al_str(al_nth(0, W)) ++ (" " ++ (al_str(al_nth(1, W)) ++ (" " ++ (xa_air_wproof_fmt_canon(al_nth(2, W)) ++ ")"))))));
                    false -> " ?"
                end, Acc)
            )
    end.

%% Text of the internal function attribute `("wproof-body" ("twin" ("entry" (I . canon) ...)))` (or `checked`).
xa_air_wproof_fmt_body(X) ->
    B = case al_pairp(al_cdr(X)) of
        true -> al_nth(1, X);
        false -> nil
    end,
    K = case (is_list(B) andalso B =/= []) of
        true -> al_str(al_car(B));
        false -> "checked"
    end,
    Es = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
        true -> al_cdr(al_nth(1, B));
        false -> nil
    end,
    case (K =:= "twin") of
        true -> ("(wproof-body twin (entry" ++ (xa_air_wproof_fmt_entry(Es, nil) ++ "))"));
        false -> ("(wproof-body " ++ (K ++ ")"))
    end.

%% ` (I FACT)` texts of a twin's entry facts.
xa_air_wproof_fmt_entry(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> xa_join_rev(Acc);
        false ->
            xa_air_wproof_fmt_entry(
                al_cdr(Es),
                al_cons((" (" ++ (al_str(al_car(al_car(Es))) ++ (" " ++ (xa_air_wproof_fmt_canon(al_cdr(al_car(Es))) ++ ")")))), Acc)
            )
    end.

%% AIR-L caller text of the self-test: `len(a) = len(b) + 1` guarded by the value-word `l.eq` H2L emits (compare word
%% `cmp`, success branch order `ord`), then `pre` instructions and the site `site` in block `ok`.
xa_air_wproof_st_src(Cmp, Ord, Pre, Site) ->
    ("(air-module st (attrs target-independent)\n  (func c ((a val) (b val) (d val)) -> (val)\n    (block entry ((a val) (b val) (d val))\n" ++ ("      (= (r0 val) (call.rt (sym rt_b_len) a))\n      (= (r1 val) (call.rt (sym rt_b_len) b))\n" ++ ("      (= (v2 val) (h.const (i 1)))\n      (= (s val) (call.rt (sym rt_add2) r1 v2))\n" ++ ("      (= (x0 i64) (l.val.bits r0))\n      (= (x1 i64) (l.val.bits " ++ (Cmp ++ ("))\n      (= (c0 b1) (l.eq x0 x1))\n      (br c0 " ++ (Ord ++ ("))\n    (block ok ()\n" ++ (Pre ++ (Site ++ "\n    (block bad ()\n      (trap (sym type)))))\n")))))))))).

%% First function of parsed AIR text `src`, or nil.
xa_air_wproof_st_fn(Src) ->
    Pr = xa_air_parse_str(Src),
    case al_null(al_car(Pr)) of
        true -> nil;
        false -> al_car(xa_air_mod_funcs(al_cdr(Pr)))
    end.

%% `fn` with the `wproof` clause `wits` attached to every worker call (instructions and terminators).
xa_air_wproof_st_attach(Fn, Wits) ->
    Blocks = xa_air_fn_blocks(Fn),
    Sm = xa_air_wproof_st_sites(Blocks, 0, Wits, #{}),
    xa_air_wproof_retarget_fn(Fn, Sm).

%% Retarget map naming each worker call of blocks `b..` with itself as the target and the claimed `wits`.
xa_air_wproof_st_sites(Blocks, B, Wits, Acc) ->
    case (B >= al_len(Blocks)) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            A1 = case ((not (Term =:= nil orelse Term =:= [])) andalso
                al_truthy(xa_air_wproof_st_call_p(al_str(xa_air_term_op(Term)), xa_air_term_args(Term)))) of
                true -> al_put(Acc, xa_air_wproof_site_key(B, -1), [xa_air_v_callee_name(xa_air_term_args(Term)), Wits]);
                false -> Acc
            end,
            xa_air_wproof_st_sites(
                Blocks,
                al_wrap((B + 1)),
                Wits,
                xa_air_wproof_st_isites(xa_air_blk_insts(Blk), 0, B, Wits, A1)
            )
    end.

%% Instruction part of xa-air-wproof-st-sites.
xa_air_wproof_st_isites(Insts, I, B, Wits, Acc) ->
    case (I >= al_len(Insts)) of
        true -> Acc;
        false ->
            X = al_at(Insts, I),
            xa_air_wproof_st_isites(
                Insts,
                al_wrap((I + 1)),
                B,
                Wits,
                case al_truthy(xa_air_wproof_st_call_p(al_str(xa_air_inst_op(X)), xa_air_inst_args(X))) of
                    true -> al_put(Acc, xa_air_wproof_site_key(B, I), [xa_air_v_callee_name(xa_air_inst_args(X)), Wits]);
                    false -> Acc
                end
            )
    end.

%% True for a self-test call whose callee has a worker prefix (fixtures only; production uses worker sets).
xa_air_wproof_st_call_p(Op, Args) ->
    case ((Op =:= "call") orelse (Op =:= "tailcall")) of
        true ->
            case (is_list(Args) andalso Args =/= []) of
                true ->
                    xa_air_wproof_worker_sym_p(xa_air_v_callee_name(Args));
                false -> nil
            end;
        false -> nil
    end.

%% `fn` with every `wproof` clause dropped (its `wproof-calls` attribute kept): a pass that lost the clauses.
xa_air_wproof_st_strip(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    xa_air_mk_fn(
        xa_air_fn_name(Fn),
        xa_air_fn_params(Fn),
        xa_air_fn_rets(Fn),
        xa_air_fn_effects(Fn),
        xa_air_fn_caps(Fn),
        xa_air_list_to_vec(xa_air_wproof_st_strip_blks(Blocks, 0, nil)),
        xa_air_fn_valtbl(Fn),
        xa_air_fn_valord(Fn),
        xa_air_fn_blkidx(Fn),
        xa_air_fn_attrs(Fn)
    ).

%% Blocks `b..` with clause-free terminators.
xa_air_wproof_st_strip_blks(Blocks, B, Acc) ->
    case (B >= al_len(Blocks)) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            xa_air_wproof_st_strip_blks(
                Blocks,
                al_wrap((B + 1)),
                al_cons(xa_air_mk_blk(
                    xa_air_blk_id(Blk),
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    xa_air_blk_insts(Blk),
                    case (Term =:= nil orelse Term =:= []) of
                        true -> Term;
                        false ->
                            xa_air_mk_term(
                                xa_air_term_op(Term),
                                xa_air_term_args(Term),
                                xa_air_term_src(Term),
                                xa_air_wproof_drop_clause(xa_air_term_attrs(Term), nil)
                            )
                    end,
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
    end.

%% `fn` carrying the twin attribute with entry facts `efs` (in memory; no parser accepts it).
xa_air_wproof_st_twin(Fn, Efs) ->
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
        al_cons(["wproof-body", ["twin", al_cons("entry", Efs)]], xa_air_fn_attrs(Fn))
    ).

%% Callee of the terminator call of `fn`'s block named `bname`, else of its first call instruction, else nil.
xa_air_wproof_st_callee(Fn, Bname) ->
    B = maps:get(Bname, xa_air_fn_blkidx(Fn), nil),
    Blk = case (B =:= nil orelse B =:= []) of
        true -> nil;
        false -> al_at(xa_air_fn_blocks(Fn), B)
    end,
    case (Blk =:= nil orelse Blk =:= []) of
        true -> nil;
        false -> xa_air_wproof_st_first_call(al_cons([xa_air_term_op(xa_air_blk_term(Blk)), xa_air_term_args(xa_air_blk_term(Blk)), nil], lists:reverse(xa_air_wproof_triples_insts(xa_air_blk_insts(Blk), 0, nil))))
    end.

%% Callee of the first call triple of `ts`.
xa_air_wproof_st_first_call(Ts) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            O = al_str(al_car(al_car(Ts))),
            ((O =:= "call") orelse (O =:= "tailcall"))
        end) of
            true -> xa_air_v_callee_name(al_nth(1, al_car(Ts)));
            false -> xa_air_wproof_st_first_call(al_cdr(Ts))
        end
    end.

%% True when AIR-L function `fn` (with `wits` attached unless `bare`) keeps its site in block `ok` on the worker when
%% `keep`, or demotes it to `partner` otherwise, and the strict backstop agrees (no error exactly when kept).
xa_air_wproof_st_case_p(Fn, Wits, Bare, Keep, Partner) ->
    case (Fn =:= nil orelse Fn =:= []) of
        true -> nil;
        false ->
            F1 = case al_truthy(Bare) of
                true -> Fn;
                false -> xa_air_wproof_st_attach(Fn, Wits)
            end,
            L = xa_air_wproof_l_check(F1),
            Errs = xa_air_wproof_verify_mod([F1, xa_air_wproof_st_callee_twin()], nil),
            Cn = xa_air_wproof_st_callee(L, "ok"),
            case al_truthy(Keep) of
                true ->
                    case al_truthy(xa_air_wproof_worker_sym_p(Cn)) of
                        true ->
                            (Errs =:= nil orelse Errs =:= []);
                        false -> nil
                    end;
                false ->
                    ((Cn =:= Partner) andalso
                        (is_list(Errs) andalso Errs =/= []) andalso
                        al_null(xa_air_wproof_clause_of(xa_air_wproof_st_site_attrs(L))))
            end
    end.

%% The self-test callee twin `__air_u_f` (entry fact `len(a) = 1 + len(b)`), so the backstop knows it is a worker.
xa_air_wproof_st_callee_twin() ->
    xa_air_wproof_st_twin(
        xa_air_wproof_st_fn("(air-module st (attrs target-independent)\n  (func __air_u_f ((a val) (b val) (d val)) -> (val)\n    (block entry ((a val) (b val) (d val))\n      (ret a))))\n"),
        [[0 | [1 | [al_cons(1, 1)]]]]
    ).

%% Attributes of the site in block `ok` of `fn` (terminator first, else the first call instruction).
xa_air_wproof_st_site_attrs(Fn) ->
    B = maps:get("ok", xa_air_fn_blkidx(Fn), nil),
    Term = case (B =:= nil orelse B =:= []) of
        true -> nil;
        false -> xa_air_blk_term(al_at(xa_air_fn_blocks(Fn), B))
    end,
    case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_attrs(Term)
    end.

%% Pillar C arithmetic bound pins: `x + (2^28 - 2)` and `(-200000000) + 3 * 100000000 + x` normalize, while a literal
%% `2^28` and an accumulator `c0 + sc*k = 2^28 - 1` do not.
xa_air_wproof_st_bounds_p() ->
    Fn = xa_air_wproof_st_fn(("(air-module st (attrs target-independent)\n  (func h ((x val)) -> (val)\n    (block entry ((x val))\n" ++ ("      (= (n val) (call.rt (sym rt_b_len) x))\n      (= (k1 val) (h.const (i 268435454)))\n" ++ ("      (= (e1 val) (h.add n k1))\n      (= (m val) (h.const (i -200000000)))\n      (= (k3 val) (h.const (i 3)))\n" ++ ("      (= (h8 val) (h.const (i 100000000)))\n      (= (p val) (h.mul k3 h8))\n      (= (q val) (h.add m p))\n" ++ ("      (= (e2 val) (h.add q n))\n      (= (big val) (h.const (i 268435456)))\n      (= (e3 val) (h.add n big))\n" ++ ("      (= (one val) (h.const (i 1)))\n      (= (w val) (h.add e1 one))\n" ++ "      (ret n))))\n"))))))),
    case (Fn =:= nil orelse Fn =:= []) of
        true -> nil;
        false ->
            Fi = xa_air_wproof_h_info(Fn),
            (al_pairp(xa_air_wproof_h_eval(Fi, [var, "e1"])) andalso
                al_pairp(xa_air_wproof_h_eval(Fi, [var, "e2"])) andalso
                al_null(xa_air_wproof_h_eval(Fi, [var, "e3"])) andalso
                al_null(xa_air_wproof_h_eval(Fi, [var, "w"])) andalso
                (xa_air_wproof_lin_canon(
                    [1 | [al_cons("q", 2), al_cons("p", 1)]],
                    xa_sb_put("q", 1, xa_sb_put("p", 0, #{}))
                ) =:= [1 | [al_cons(0, 1), al_cons(1, 2)]]))
    end.

%% Self-test entry: certify the parsed AIR-H module `src`, then lower its first relied-upon base body after an extra
%% function attribute changed its text; the gate must stop with `wproof: <fn> changed after certification`.
xa_air_wproof_st_changed(Src) ->
    Pr = xa_air_parse_str(Src),
    Fns = case al_null(al_car(Pr)) of
        true -> nil;
        false -> xa_air_mod_funcs(al_cdr(Pr))
    end,
    Dk = case (Fns =:= nil orelse Fns =:= []) of
        true -> #{};
        false -> xa_air_h2l_build_data_kinds(xa_air_mod_data(al_cdr(Pr)), #{})
    end,
    Wcr = xa_air_wproof_certify_fns(Fns, Dk),
    Tbl = xa_air_wproof_tbl(al_cdr(Wcr)),
    Fn = xa_air_wproof_st_relied(al_car(Wcr), Tbl),
    case (Fn =:= nil orelse Fn =:= []) of
        true -> "no certified body";
        false ->
            M = xa_air_mk_fn(
                xa_air_fn_name(Fn),
                xa_air_fn_params(Fn),
                xa_air_fn_rets(Fn),
                xa_air_fn_effects(Fn),
                xa_air_fn_caps(Fn),
                xa_air_fn_blocks(Fn),
                xa_air_fn_valtbl(Fn),
                xa_air_fn_valord(Fn),
                xa_air_fn_blkidx(Fn),
                al_cons("no-loop-vec", xa_air_fn_attrs(Fn))
            ),
            xa_air_print_fn(xa_air_h2l_fn_with_data(M, al_cdr(Wcr)))
    end.

%% First function of `fns` whose table entry pins its text (a base or twin something relies on), else nil.
xa_air_wproof_st_relied(Fns, Tbl) ->
    case ((Fns =:= nil orelse Fns =:= []) orelse (Tbl =:= nil orelse Tbl =:= [])) of
        true -> nil;
        false -> case al_truthy(begin
            E = xa_sb_get_val(xa_air_fn_name(al_car(Fns)), Tbl),
            ((not (E =:= nil orelse E =:= [])) andalso is_list(al_at(E, 1)))
        end) of
            true -> al_car(Fns);
            false -> xa_air_wproof_st_relied(al_cdr(Fns), Tbl)
        end
    end.

%% Self-test entry over AIR-L text `src` (driven by tests/compiler/w13c_wproof_airl_test.aln): the first function,
%% marked a twin with entry facts `efs` when given, gets the `wproof` clause `wits` on every worker call; then
%% xa-air-wproof-l-check runs, and the backstop verifies the clause beside the second function marked a twin with
%% entry facts `cefs`. Returns `(callee-of-block-ok backstop-error-count)`, or `("parse-error" -1)`.
xa_air_wproof_st_l(Src, Wits, Efs, Cefs) ->
    Pr = xa_air_parse_str(Src),
    Fs = case al_null(al_car(Pr)) of
        true -> nil;
        false -> xa_air_mod_funcs(al_cdr(Pr))
    end,
    case (Fs =:= nil orelse Fs =:= []) of
        true -> ["parse-error", -1];
        false ->
            F0 = case (Efs =:= nil orelse Efs =:= []) of
                true -> al_car(Fs);
                false -> xa_air_wproof_st_twin(al_car(Fs), Efs)
            end,
            F1 = xa_air_wproof_st_attach(F0, Wits),
            L = xa_air_wproof_l_check(F1),
            Tw = case al_pairp(al_cdr(Fs)) of
                true -> [xa_air_wproof_st_twin(al_nth(1, Fs), Cefs)];
                false -> nil
            end,
            [xa_air_wproof_st_callee(L, "ok"), xa_list_len(xa_air_wproof_verify_mod(al_cons(F1, Tw), nil))]
    end.

%% Peer-drop pin (Section 7.1): a block parameter `len-of` fact naming a value the function lacks is removed by
%% xa-air-wproof-peer-drop while one naming a live value stays, and a function without such facts comes back `eq`.
xa_air_wproof_st_peer_drop_p() ->
    Fn = xa_air_wproof_st_fn(("(air-module st (attrs target-independent)\n  (func h ((a val)) -> (val)\n    (block entry ((a val))\n" ++ "      (jump k a a))\n    (block k ((x val ((len-of zz))) (y val ((len-of a))))\n      (ret x))))\n")),
    D = case (Fn =:= nil orelse Fn =:= []) of
        true -> nil;
        false -> xa_air_wproof_peer_drop(Fn)
    end,
    Ps = case (D =:= nil orelse D =:= []) of
        true -> nil;
        false -> xa_air_blk_params(al_at(xa_air_fn_blocks(D), 1))
    end,
    ((is_list(Ps) andalso Ps =/= []) andalso
        al_null(xa_air_v_param_facts(al_nth(0, Ps))) andalso
        (xa_air_v_param_facts(al_nth(1, Ps)) =:= [["len-of", "a"]]) andalso
        (xa_air_wproof_peer_drop(D) =:= D)).

%% Self-test helper: verify AIR-L len/range IPA (call + tailcall), AIR-H plist IPA, x86-64 sv-nomv promotion,
%% and KD constant seeding all propagate W13-C worker (`__air_u_*`) call sites into their checked fallback partners.
xa_air_wproof_ipa_st_p() ->
    LrSrc = ("(air-module st_wp_lr\n" ++ "  (func f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n" ++ "    (block entry ((w val (fix))) (ret w)))\n" ++ "  (func __air_u_f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n" ++ "    (block entry ((w val (fix))) (ret w)))\n" ++ "  (func main ((k val)) -> (val) (attrs entry)\n" ++ "    (block entry ((k val)) (= (z val) (h.const (i 0)) (facts fix))\n" ++ "      (= (o val) (h.const (i 1)) (facts fix)) (= (r0 val) (call (sym __air_u_f) z))\n" ++ "      (= (r1 val) (call (sym f) o)) (ret r1))))"),
    TcSrc = ("(air-module st_wp_tc\n" ++ "  (func f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n" ++ "    (block entry ((w val (fix))) (ret w)))\n" ++ "  (func __air_u_f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n" ++ "    (block entry ((w val (fix))) (ret w)))\n" ++ "  (func main ((k val)) -> (val) (attrs entry)\n" ++ "    (block entry ((k val)) (= (z val) (h.const (i 0)) (facts fix))\n" ++ "      (= (o val) (h.const (i 2)) (facts fix)) (= (r1 val) (call (sym f) o))\n" ++ "      (tailcall (sym __air_u_f) z))))"),
    PlSrc = ("(air-module st_wp_pl\n" ++ "  (func f ((x val)) -> (val) (attrs (ipa-owner main))\n" ++ "    (block entry ((x val)) (ret x)))\n" ++ "  (func __air_u_f ((x val)) -> (val) (attrs (ipa-owner main))\n" ++ "    (block entry ((x val)) (ret x)))\n" ++ "  (func main ((k val)) -> (val) (attrs entry)\n" ++ "    (block entry ((k val)) (= (n val) (h.const (i 42)) (facts fix))\n" ++ "      (= (e val) (h.const nil) (facts (tag 7))) (= (r0 val) (call (sym __air_u_f) n))\n" ++ "      (= (r1 val) (call (sym f) e)) (ret r1))))"),
    SvSrc = ("(air-module st_wp_sv\n" ++ "  (func f ((x val)) -> (val) (attrs (effects read write alloc))\n" ++ "    (block entry ((x val)) (= (r val) (call.rt (sym rt_b_apply) x x)) (ret r)))\n" ++ "  (func __air_u_f ((x val)) -> (val)\n" ++ "    (block entry ((x val)) (ret x)))\n" ++ "  (func caller ((x val)) -> (val) (attrs (ipa-owner main))\n" ++ "    (block entry ((x val)) (= (r val) (call (sym __air_u_f) x)) (ret r))))"),
    KdSrc = ("(air-module st_wp_kd\n" ++ "  (func f ((w val (fix))) -> (val) (block entry ((w val (fix))) (ret w)))\n" ++ "  (func __air_u_f ((w val (fix))) -> (val) (block entry ((w val (fix))) (ret w)))\n" ++ "  (func main ((k val)) -> (val) (attrs entry)\n" ++ "    (block entry ((k val)) (= (a val) (h.const (i -5)) (facts fix))\n" ++ "      (= (b val) (h.const (i 10)) (facts fix)) (= (r0 val) (call (sym __air_u_f) a))\n" ++ "      (= (r1 val) (call (sym f) b)) (ret r1))))"),
    LrP = xa_air_parse_str(LrSrc),
    TcP = xa_air_parse_str(TcSrc),
    PlP = xa_air_parse_str(PlSrc),
    SvP = xa_air_parse_str(SvSrc),
    KdP = xa_air_parse_str(KdSrc),
    LrFns = case al_truthy(xa_air_err_p(LrP)) of
        true -> nil;
        false -> xa_air_ipa_len_range_l_mod(xa_air_mod_funcs(al_cdr(LrP)), nil)
    end,
    TcFns = case al_truthy(xa_air_err_p(TcP)) of
        true -> nil;
        false -> xa_air_ipa_len_range_l_mod(xa_air_mod_funcs(al_cdr(TcP)), nil)
    end,
    PlFns = case al_truthy(xa_air_err_p(PlP)) of
        true -> nil;
        false -> xa_air_ipa_plist_mod(xa_air_mod_funcs(al_cdr(PlP)), #{})
    end,
    SvFns0 = case al_truthy(xa_air_err_p(SvP)) of
        true -> nil;
        false -> xa_air_mod_funcs(al_cdr(SvP))
    end,
    SvC0 = case ((is_list(SvFns0) andalso SvFns0 =/= []) andalso
        al_pairp(al_cdr(SvFns0)) andalso
        al_pairp(al_cdr(al_cdr(SvFns0)))) of
        true -> al_nth(2, SvFns0);
        false -> nil
    end,
    SvC1 = case (SvC0 =:= nil orelse SvC0 =:= []) of
        true -> nil;
        false ->
            xa_air_mk_fn(
                xa_air_fn_name(SvC0),
                xa_air_fn_params(SvC0),
                xa_air_fn_rets(SvC0),
                xa_air_fn_effects(SvC0),
                xa_air_fn_caps(SvC0),
                xa_air_fn_blocks(SvC0),
                xa_air_fn_valtbl(SvC0),
                xa_air_fn_valord(SvC0),
                xa_air_fn_blkidx(SvC0),
                al_cons("sv-nomv-a64", xa_air_fn_attrs(SvC0))
            )
    end,
    SvFns = case (SvC1 =:= nil orelse SvC1 =:= []) of
        true -> nil;
        false -> xa_air_ipa_svnm_promote_x64([al_nth(0, SvFns0), al_nth(1, SvFns0), SvC1])
    end,
    KdSr = case al_truthy(xa_air_err_p(KdP)) of
        true -> nil;
        false -> xa_air_opt_kd_collect_seeds(xa_air_mod_funcs(al_cdr(KdP)), nil)
    end,
    LrR = case (is_list(LrFns) andalso LrFns =/= []) of
        true -> xa_air_opt_kb_param_rng(xa_air_v_param_facts(al_car(xa_air_fn_params(al_car(LrFns)))));
        false -> nil
    end,
    TcR = case (is_list(TcFns) andalso TcFns =/= []) of
        true -> xa_air_opt_kb_param_rng(xa_air_v_param_facts(al_car(xa_air_fn_params(al_car(TcFns)))));
        false -> nil
    end,
    PlFs = case (is_list(PlFns) andalso PlFns =/= []) of
        true -> xa_air_v_param_facts(al_car(xa_air_fn_params(al_car(PlFns))));
        false -> nil
    end,
    SvOk = ((is_list(SvFns) andalso SvFns =/= []) andalso
        al_pairp(al_cdr(al_cdr(SvFns))) andalso
        (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(al_nth(2, SvFns)), "sv-nomv")))),
    KdTup = case (is_list(KdSr) andalso KdSr =/= []) of
        true -> maps:get("f", al_cdr(KdSr), nil);
        false -> nil
    end,
    KdOk = ((is_list(KdTup) andalso KdTup =/= []) andalso
        al_pairp(al_car(KdTup)) andalso
        (al_car(al_car(KdTup)) =< -40)),
    case (is_list(LrR) andalso LrR =/= []) of
        true ->
            case (al_car(LrR) =< 0) of
                true ->
                    case (al_cdr(LrR) >= 1) of
                        true ->
                            case (is_list(TcR) andalso TcR =/= []) of
                                true ->
                                    case (al_car(TcR) =< 0) of
                                        true ->
                                            case (al_cdr(TcR) >= 2) of
                                                true ->
                                                    case (PlFs =:= nil orelse PlFs =:= []) of
                                                        true ->
                                                            case al_truthy(SvOk) of true -> KdOk; false -> nil end;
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

%% True when `pred` is a valid IEEE-754 floating-point comparison predicate for `l.fcmp`.
% -spec xa_air_v_fcmp_pred_ok_p(any()) -> boolean().
xa_air_v_fcmp_pred_ok_p(Pred) ->
    P = string:lowercase(al_str(Pred)),
    ((P =:= "eq") orelse
        (P =:= "ne") orelse
        (P =:= "lt") orelse
        (P =:= "le") orelse
        (P =:= "gt") orelse
        (P =:= "ge") orelse
        (P =:= "oeq") orelse
        (P =:= "one") orelse
        (P =:= "olt") orelse
        (P =:= "ole") orelse
        (P =:= "ogt") orelse
        (P =:= "oge") orelse
        (P =:= "ueq") orelse
        (P =:= "une") orelse
        (P =:= "ult") orelse
        (P =:= "ule") orelse
        (P =:= "ugt") orelse
        (P =:= "uge") orelse
        (P =:= "ord") orelse
        (P =:= "uno") orelse
        (P =:= "==") orelse
        (P =:= "!=") orelse
        (P =:= "<") orelse
        (P =:= "<=") orelse
        (P =:= ">") orelse
        (P =:= ">=")).

%% Validate optional `scale` and `off` operands of `l.loadx` (`has-val-p` nil) / `l.storex` (`has-val-p` t) are i64.
xa_air_v_check_idx_tail(Rem, HasValP, Valtbl, FnName, BlkName, Src, Opstr, Errs) ->
    Nrem = xa_list_len(Rem),
    HasSc = (Nrem >= case al_truthy(HasValP) of
    true -> 4;
    false -> 3
end),
    HasOff = (Nrem >= case al_truthy(HasValP) of
    true -> 5;
    false -> 4
end),
    Sty = case al_truthy(HasSc) of
        true -> xa_air_v_op_type(al_nth(2, Rem), Valtbl);
        false -> nil
    end,
    Oty = case al_truthy(HasOff) of
        true -> xa_air_v_op_type(al_nth(3, Rem), Valtbl);
        false -> nil
    end,
    E1 = case ((not al_truthy(HasSc)) orelse
        ((not (Sty =:= nil orelse Sty =:= [])) andalso al_truthy(xa_air_v_type_is_p(Sty, "i64")))) of
        true -> Errs;
        false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, (Opstr ++ " scale must be i64"))
    end,
    case ((not al_truthy(HasOff)) orelse
        ((not (Oty =:= nil orelse Oty =:= [])) andalso al_truthy(xa_air_v_type_is_p(Oty, "i64")))) of
        true -> E1;
        false -> xa_air_v_push_err(E1, FnName, BlkName, Src, (Opstr ++ " offset must be i64"))
    end.

%% Reject writes or atomic RMWs targeting static read-only `(data ...)` in unprivileged AIR modules.
xa_air_v_check_mut_base(BaseOp, PrivP, FnName, BlkName, Src, Opstr, Errs) ->
    case ((PrivP =:= nil orelse PrivP =:= []) andalso (xa_air_v_op_tag(BaseOp) =:= 'imm-data')) of
        true -> xa_air_v_push_err(Errs, FnName, BlkName, Src, (Opstr ++ " illegal on immutable static data base"));
        false -> Errs
    end.

%% Check typing of `l.fcmp` (valid IEEE-754 predicate, 1 b1 dst, matching float operands).
xa_air_v_check_fcmp(Args, Ndsts, D0ty, Valtbl, FnName, BlkName, Src, Errs) ->
    HasP = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')),
    Rem = case al_truthy(HasP) of
        true -> al_cdr(Args);
        false -> Args
    end,
    A0ty = case (is_list(Rem) andalso Rem =/= []) of
        true -> xa_air_v_op_type(al_nth(0, Rem), Valtbl);
        false -> nil
    end,
    A1ty = case ((is_list(Rem) andalso Rem =/= []) andalso al_pairp(al_cdr(Rem))) of
        true -> xa_air_v_op_type(al_nth(1, Rem), Valtbl);
        false -> nil
    end,
    E0 = case ((not al_truthy(HasP)) orelse
        al_truthy(xa_air_v_fcmp_pred_ok_p(xa_air_v_op_arg1(al_car(Args))))) of
        true -> Errs;
        false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.fcmp unknown predicate")
    end,
    E1 = case ((Ndsts =:= 1) andalso al_truthy(xa_air_v_type_is_p(D0ty, "b1"))) of
        true -> E0;
        false -> xa_air_v_push_err(E0, FnName, BlkName, Src, "l.fcmp must produce 1 b1 dst")
    end,
    case (al_truthy(xa_air_v_float_type_p(A0ty)) andalso
        al_truthy(xa_air_v_float_type_p(A1ty)) andalso
        al_truthy(xa_air_type_eq_p(A0ty, A1ty))) of
        true -> E1;
        false -> xa_air_v_push_err(E1, FnName, BlkName, Src, "l.fcmp expects matching float operands")
    end.

%% Rename ops/insts/blocks of one unrolled copy `k` (blocks in `lset` get suffix `sfx`; header back-edges target `nxt-h`).
% local
xa_air_r2u_ren_bargs(Ops, Vren, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Op = al_car(Ops),
            Nv = case (xa_air_v_op_tag(Op) =:= var) of
                true -> maps:get(xa_air_v_op_arg1(Op), Vren, nil);
                false -> nil
            end,
            xa_air_r2u_ren_bargs(
                al_cdr(Ops),
                Vren,
                al_cons(case (Nv =:= nil orelse Nv =:= []) of
                    true -> Op;
                    false -> [var, Nv]
                end, Acc)
            )
    end.

% local
xa_air_r2u_ren_bref(Op, Vren, LsetN, Hname, NxtH, Sfx) ->
    Bn = al_str(xa_air_v_op_arg1(Op)),
    Nbn = case (Bn =:= Hname) of
        true -> NxtH;
        false -> case maps:is_key(Bn, LsetN) of
            true -> (Bn ++ Sfx);
            false -> Bn
        end
    end,
    ['blk-ref', Nbn, xa_air_r2u_ren_bargs(xa_air_v_op_arg2(Op), Vren, nil)].

xa_air_r2u_ren_ops(Ops, Vren, LsetN, Hname, NxtH, Sfx, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            Nop = case (Tg =:= var) of
                true -> Nv = maps:get(xa_air_v_op_arg1(Op), Vren, nil),
                case (Nv =:= nil orelse Nv =:= []) of
                    true -> Op;
                    false -> [var, Nv]
                end;
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_r2u_ren_bref(Op, Vren, LsetN, Hname, NxtH, Sfx);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> Br = al_nth(2, Op),
                        [
                            'sw-arm',
                            al_nth(1, Op),
                            case (xa_air_v_op_tag(Br) =:= 'blk-ref') of
                                true -> xa_air_r2u_ren_bref(Br, Vren, LsetN, Hname, NxtH, Sfx);
                                false -> Br
                            end
                        ];
                        false -> Op
                    end
                end
            end,
            xa_air_r2u_ren_ops(al_cdr(Ops), Vren, LsetN, Hname, NxtH, Sfx, al_cons(Nop, Acc))
    end.

xa_air_r2u_ren_dsts(Ds, Vren, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Ds),
            Nm = xa_air_v_dst_name(D),
            Nv = maps:get(Nm, Vren, nil),
            xa_air_r2u_ren_dsts(
                al_cdr(Ds),
                Vren,
                al_cons(case (Nv =:= nil orelse Nv =:= []) of
                    true -> D;
                    false -> al_cons(Nv, al_cdr(D))
                end, Acc)
            )
    end.

% -spec xa_air_r2u_ren_insts(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r2u_ren_insts(Insts, I, N, Vren, LsetN, Hname, NxtH, Sfx, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Insts, I),
            xa_air_r2u_ren_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Vren,
                LsetN,
                Hname,
                NxtH,
                Sfx,
                al_cons(xa_air_mk_inst(
                    xa_air_r2u_ren_dsts(xa_air_inst_dsts(Ins), Vren, nil),
                    xa_air_inst_op(Ins),
                    xa_air_r2u_ren_ops(xa_air_inst_args(Ins), Vren, LsetN, Hname, NxtH, Sfx, nil),
                    xa_air_inst_facts(Ins),
                    xa_air_inst_src(Ins),
                    xa_air_inst_attrs(Ins)
                ), Acc)
            )
    end.

xa_air_r2u_strip_lh(At, Acc) ->
    case (At =:= nil orelse At =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_r2u_strip_lh(
                al_cdr(At),
                case (al_str(al_car(At)) =:= "loop-header") of
                    true -> Acc;
                    false -> al_cons(al_car(At), Acc)
                end
            )
    end.

xa_air_r2u_build_vren(Keys, Sfx, M) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> M;
        false -> xa_air_r2u_build_vren(al_cdr(Keys), Sfx, al_put(M, al_car(Keys), (al_car(Keys) ++ Sfx)))
    end.

% local
% -spec xa_air_r2u_pin_iv(list(), integer(), integer(), any(), integer(), any()) -> any().
xa_air_r2u_pin_iv(Insts, I, N, IvbNm, Vk, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            Hit = ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_air_v_dst_name(al_car(Ds)) =:= IvbNm) andalso
                (al_str(xa_air_inst_op(Ins)) =:= "l.val.bits")),
            Nins = case al_truthy(Hit) of
                true -> xa_air_mk_inst(Ds, "l.add", [['imm-i', Vk], ['imm-i', 0]], nil, xa_air_inst_src(Ins), nil);
                false -> Ins
            end,
            xa_air_r2u_pin_iv(Insts, al_wrap((I + 1)), N, IvbNm, Vk, al_cons(Nins, Acc))
    end.

% local
% -spec xa_air_r2u_clone_copy(any(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_r2u_clone_copy(Lbids, Hbid, Blocks, Hname, NxtH, LsetN, Sfx, Vren, ExitOnTrue, IvbNm, Vk, PinP, Acc) ->
    case (Lbids =:= nil orelse Lbids =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Lbids),
            Blk = al_at(Blocks, B),
            Bn = (al_str(xa_air_blk_name(Blk)) ++ Sfx),
            Nps = xa_air_r2u_ren_dsts(xa_air_blk_params(Blk), Vren, nil),
            Nis0 = xa_air_r2u_ren_insts(
                xa_air_blk_insts(Blk),
                0,
                al_len(xa_air_blk_insts(Blk)),
                Vren,
                LsetN,
                Hname,
                NxtH,
                Sfx,
                nil
            ),
            Nis = case (al_truthy(PinP) andalso (B =:= Hbid) andalso (not (IvbNm =:= nil orelse IvbNm =:= []))) of
                true -> xa_air_r2u_pin_iv(Nis0, 0, al_len(Nis0), (IvbNm ++ Sfx), Vk, nil);
                false -> Nis0
            end,
            Tm = xa_air_blk_term(Blk),
            Ntm = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> case (B =:= Hbid) of
                    true -> Tas = xa_air_r2u_ren_ops(xa_air_term_args(Tm), Vren, LsetN, Hname, NxtH, Sfx, nil),
                    xa_air_mk_term(
                        "jump",
                        [
                            case al_truthy(ExitOnTrue) of
                                true -> al_nth(2, Tas);
                                false -> al_nth(1, Tas)
                            end
                        ],
                        xa_air_term_src(Tm),
                        nil
                    );
                    false -> xa_air_mk_term(
                        xa_air_term_op(Tm),
                        xa_air_r2u_ren_ops(xa_air_term_args(Tm), Vren, LsetN, Hname, NxtH, Sfx, nil),
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    )
                end
            end,
            Nat = case (B =:= Hbid) of
                true -> xa_air_r2u_strip_lh(xa_air_blk_attrs(Blk), nil);
                false -> xa_air_blk_attrs(Blk)
            end,
            xa_air_r2u_clone_copy(
                al_cdr(Lbids),
                Hbid,
                Blocks,
                Hname,
                NxtH,
                LsetN,
                Sfx,
                Vren,
                ExitOnTrue,
                IvbNm,
                Vk,
                PinP,
                al_cons(xa_air_mk_blk(-1, Bn, Nps, Nis, Ntm, Nat), Acc)
            )
    end.

% -spec xa_air_r2u_clone_all(integer(), integer(), any(), integer(), any(), any(), any(), any(), any(), any(), any(), integer(), integer(), any(), any()) -> any().
xa_air_r2u_clone_all(K, Trip, Lbids, Hbid, Blocks, Hname, LsetN, Defkeys, Pfx, ExitOnTrue, IvbNm, Start, Stp, PinP, Acc) ->
    case (K >= Trip) of
        true -> Acc;
        false ->
            Sfx = (Pfx ++ al_str(K)),
            Nxt = (Hname ++ (Pfx ++ al_str(al_wrap((K + 1))))),
            Vren = xa_air_r2u_build_vren(Defkeys, Sfx, #{}),
            Cl = xa_air_r2u_clone_copy(
                Lbids,
                Hbid,
                Blocks,
                Hname,
                Nxt,
                LsetN,
                Sfx,
                Vren,
                ExitOnTrue,
                IvbNm,
                (Start + (K * Stp)),
                PinP,
                nil
            ),
            xa_air_r2u_clone_all(
                al_wrap((K + 1)),
                Trip,
                Lbids,
                Hbid,
                Blocks,
                Hname,
                LsetN,
                Defkeys,
                Pfx,
                ExitOnTrue,
                IvbNm,
                Start,
                Stp,
                PinP,
                xa_append_fast(Acc, Cl)
            )
    end.

% local
xa_air_r2_no_frefs_p(Ks, Frefs) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Ks), Frefs) of
            true -> nil;
            false -> xa_air_r2_no_frefs_p(al_cdr(Ks), Frefs)
        end
    end.

xa_air_r2u_facts_clean_p(Fn, Blocks, Defset) ->
    xa_air_r2_no_frefs_p(
        maps:keys(Defset),
        xa_air_uiv_fact_refs(
            Fn,
            Blocks,
            0,
            al_len(Blocks),
            xa_air_dbp_mark_pfacts(xa_air_fn_params(Fn), #{})
        )
    ).

% -spec xa_air_r2u_try_header(any(), any(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r2u_try_header(Fn, Blocks, Hbid, PredsM, Idom, InstTgts, DefM, Vt) ->
    Nb = al_len(Blocks),
    Hblk = al_at(Blocks, Hbid),
    Hname = al_str(xa_air_blk_name(Hblk)),
    Ps = maps:get(Hbid, PredsM, nil),
    case ((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Hblk), "loop-header"))) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Hblk), "handler")) orelse
        maps:is_key(Hname, InstTgts) orelse
        (Ps =:= nil orelse Ps =:= [])) of
        true -> nil;
        false ->
            Pp = xa_air_r2u_part_preds(Ps, Hbid, Idom, Nb, nil, nil),
            Exts = al_car(Pp),
            Lats = al_cdr(Pp),
            case ((Exts =:= nil orelse Exts =:= []) orelse
                al_pairp(al_cdr(Exts)) orelse
                (Lats =:= nil orelse Lats =:= [])) of
                true -> nil;
                false ->
                    PreBid = al_car(Exts),
                    Pblk = al_at(Blocks, PreBid),
                    Ptm = xa_air_blk_term(Pblk),
                    LsetRaw = xa_air_r2u_bfs(Lats, Hbid, PredsM, Idom, Nb, al_put(#{}, Hbid, true)),
                    Htm = xa_air_blk_term(Hblk),
                    Htas = case (Htm =:= nil orelse Htm =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Htm)
                    end,
                    Blkidx = xa_air_fn_blkidx(Fn),
                    Hexit = case ((not (LsetRaw =:= nil orelse LsetRaw =:= [])) andalso
                        (not (Htm =:= nil orelse Htm =:= [])) andalso
                        (al_str(xa_air_term_op(Htm)) =:= "br") andalso
                        (xa_list_len(Htas) >= 3) andalso
                        (xa_air_v_op_tag(al_nth(1, Htas)) =:= 'blk-ref') andalso
                        (xa_air_v_op_tag(al_nth(2, Htas)) =:= 'blk-ref')) of
                        true ->
                            Tb = maps:get(xa_air_v_op_arg1(al_nth(1, Htas)), Blkidx, nil),
                            Fb = maps:get(xa_air_v_op_arg1(al_nth(2, Htas)), Blkidx, nil),
                            case ((not (Tb =:= nil orelse Tb =:= [])) andalso (not maps:is_key(Tb, LsetRaw))) of
                                true -> Tb;
                                false -> case ((not (Fb =:= nil orelse Fb =:= [])) andalso (not maps:is_key(Fb, LsetRaw))) of
                                    true -> Fb;
                                    false -> -1
                                end
                            end;
                        false -> -1
                    end,
                    Lset0 = case (LsetRaw =:= nil orelse LsetRaw =:= []) of
                        true -> nil;
                        false -> xa_air_r2u_add_exits(Blocks, 0, Nb, Hbid, Hexit, PredsM, Idom, LsetRaw)
                    end,
                    HeBlk = case (Hexit >= 0) of
                        true -> al_at(Blocks, Hexit);
                        false -> nil
                    end,
                    HeOk = ((not (HeBlk =:= nil orelse HeBlk =:= [])) andalso
                        (xa_list_len(maps:get(Hexit, PredsM, nil)) =:= 1) andalso
                        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(HeBlk), "handler"))) andalso
                        (not maps:is_key(al_str(xa_air_blk_name(HeBlk)), InstTgts)) andalso
                        ((Lset0 =:= nil orelse Lset0 =:= []) orelse
                            (not al_truthy(xa_air_r2u_he_reenters_p(HeBlk, Lset0, Blkidx))))),
                    EscSet = case ((not (Lset0 =:= nil orelse Lset0 =:= [])) andalso al_truthy(HeOk)) of
                        true -> al_put(Lset0, Hexit, true);
                        false -> Lset0
                    end,
                    case ((Lset0 =:= nil orelse Lset0 =:= []) orelse
                        (Ptm =:= nil orelse Ptm =:= []) orelse
                        (not (al_str(xa_air_term_op(Ptm)) =:= "jump")) orelse
                        (not al_null(xa_air_term_attrs(Htm)))) of
                        true -> nil;
                        false ->
                            Lbids = maps:keys(Lset0),
                            Ck = xa_air_r2u_check_body(Lbids, Hbid, Blocks, PredsM, Lset0, InstTgts, 0, 0, #{}),
                            case (Ck =:= nil orelse Ck =:= []) of
                                true -> nil;
                                false ->
                                    Nins = al_nth(0, Ck),
                                    Ninner = al_nth(1, Ck),
                                    Defset = al_nth(2, Ck),
                                    HeClone = case al_truthy(HeOk) of
                                        true ->
                                            (not al_truthy(xa_air_r2u_no_esc(Blocks, Hexit, al_wrap((Hexit + 1)), #{}, Defset)));
                                        false -> nil
                                    end,
                                    EscSet1 = case al_truthy(HeClone) of
                                        true -> EscSet;
                                        false -> Lset0
                                    end,
                                    MaxT = case (Ninner =:= 0) of
                                        true -> 8;
                                        false -> case (Ninner =< 2) of
                                            true -> 4;
                                            false -> 0
                                        end
                                    end,
                                    SzOk = case (MaxT > 0) of
                                        true ->
                                            case (Ninner =:= 0) of
                                                true -> ((xa_list_len(Lbids) =< 12) andalso (Nins =< 52));
                                                false -> ((xa_list_len(Lbids) =< 22) andalso (Nins =< 205))
                                            end;
                                        false -> nil
                                    end,
                                    case ((not al_truthy(SzOk)) orelse
                                        (not al_truthy(xa_air_r2u_no_esc(Blocks, 0, Nb, EscSet1, Defset))) orelse
                                        (not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blocks, Defset)))) of
                                        true -> nil;
                                        false -> xa_air_r2u_match_iv(Fn, Blocks, Hbid, PreBid, Lbids, Lset0, Defset, MaxT, DefM, Vt)
                                    end
                            end
                    end
            end
    end.

% local
xa_air_r2u_lset_names(Lbids, Blocks, M) ->
    case (Lbids =:= nil orelse Lbids =:= []) of
        true -> M;
        false ->
            xa_air_r2u_lset_names(
                al_cdr(Lbids),
                Blocks,
                al_put(M, al_str(xa_air_blk_name(al_at(Blocks, al_car(Lbids)))), true)
            )
    end.

% local
% -spec xa_air_r2u_pick_base(any(), any(), any(), any(), integer(), integer()) -> any().
xa_air_r2u_pick_base(Vkeys, Bkeys, Vt, Bi, K, Trip) ->
    Pfx = ("_u" ++ (al_str(K) ++ "_")),
    case al_truthy(xa_air_r2u_base_free_p(0, al_wrap((Trip + 1)), Pfx, Vkeys, Bkeys, Vt, Bi)) of
        true -> Pfx;
        false -> xa_air_r2u_pick_base(Vkeys, Bkeys, Vt, Bi, al_wrap((K + 1)), Trip)
    end.

% local
% -spec xa_air_r2u_base_free_p(integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r2u_base_free_p(J, Lim, Pfx, Vkeys, Bkeys, Vt, Bi) ->
    case (J >= Lim) of
        true -> true;
        false ->
            Sfx = (Pfx ++ al_str(J)),
            case (al_truthy(xa_air_r2_sfx_free_p(Vkeys, Sfx, Vt)) andalso
                al_truthy(xa_air_r2_sfx_free_p(Bkeys, Sfx, Bi))) of
                true -> xa_air_r2u_base_free_p(al_wrap((J + 1)), Lim, Pfx, Vkeys, Bkeys, Vt, Bi);
                false -> nil
            end
    end.

% -spec xa_air_r2u_emit(any(), any(), integer(), integer(), any(), any(), any(), integer(), integer(), any(), integer(), any(), any(), integer(), any()) -> any().
xa_air_r2u_emit(Fn, Blocks, Hbid, PreBid, Lbids, Lset, Defset, Trip, Pos, Ic, Stp, IvBits, ExitOnTrue, Hexit, Vt) ->
    Nb = al_len(Blocks),
    Bi = xa_air_fn_blkidx(Fn),
    Hblk = al_at(Blocks, Hbid),
    Hname = al_str(xa_air_blk_name(Hblk)),
    Pblk = al_at(Blocks, PreBid),
    Ptm = xa_air_blk_term(Pblk),
    LsetN = xa_air_r2u_lset_names(Lbids, Blocks, #{}),
    HeBlk = case ((Hexit >= 0) andalso (not maps:is_key(Hexit, Lset))) of
        true -> al_at(Blocks, Hexit);
        false -> nil
    end,
    HeCloneP = ((not (HeBlk =:= nil orelse HeBlk =:= [])) andalso
        (not al_truthy(xa_air_r2u_no_esc(Blocks, Hexit, al_wrap((Hexit + 1)), #{}, Defset)))),
    Defkeys = maps:keys(Defset),
    Pfx = xa_air_r2u_pick_base(Defkeys, maps:keys(LsetN), Vt, Bi, Hbid, Trip),
    Tsfx = (Pfx ++ al_str(Trip)),
    H0Nm = (Hname ++ (Pfx ++ "0")),
    HtNm = (Hname ++ Tsfx),
    PinP = (not al_null(al_car(Ic))),
    Clones = xa_air_r2u_clone_all(
        0,
        Trip,
        Lbids,
        Hbid,
        Blocks,
        Hname,
        LsetN,
        Defkeys,
        Pfx,
        ExitOnTrue,
        IvBits,
        al_cdr(Ic),
        Stp,
        PinP,
        nil
    ),
    VrenT = xa_air_r2u_build_vren(Defkeys, Tsfx, #{}),
    HtTas = xa_air_r2u_ren_ops(xa_air_term_args(xa_air_blk_term(Hblk)), VrenT, LsetN, Hname, HtNm, Tsfx, nil),
    HtNtm = xa_air_mk_term(
        "jump",
        [
            case al_truthy(ExitOnTrue) of
                true -> al_nth(1, HtTas);
                false -> al_nth(2, HtTas)
            end
        ],
        xa_air_term_src(xa_air_blk_term(Hblk)),
        nil
    ),
    HtBlk = xa_air_mk_blk(
        -1,
        HtNm,
        xa_air_r2u_ren_dsts(xa_air_blk_params(Hblk), VrenT, nil),
        xa_air_r2u_ren_insts(
            xa_air_blk_insts(Hblk),
            0,
            al_len(xa_air_blk_insts(Hblk)),
            VrenT,
            LsetN,
            Hname,
            HtNm,
            Tsfx,
            nil
        ),
        HtNtm,
        xa_air_r2u_strip_lh(xa_air_blk_attrs(Hblk), nil)
    ),
    HeCl = case (not al_truthy(HeCloneP)) of
        true -> nil;
        false ->
            HeIs = xa_air_r2u_ren_he_insts(xa_air_blk_insts(HeBlk), 0, al_len(xa_air_blk_insts(HeBlk)), VrenT, nil),
            HeTm = xa_air_blk_term(HeBlk),
            HeNtm = case (HeTm =:= nil orelse HeTm =:= []) of
                true -> nil;
                false ->
                    xa_air_mk_term(
                        xa_air_term_op(HeTm),
                        xa_air_r2u_ren_ops(xa_air_term_args(HeTm), VrenT, #{}, "", "", "", nil),
                        xa_air_term_src(HeTm),
                        xa_air_term_attrs(HeTm)
                    )
            end,
            [
                xa_air_mk_blk(
                    -1,
                    xa_air_blk_name(HeBlk),
                    xa_air_blk_params(HeBlk),
                    HeIs,
                    HeNtm,
                    xa_air_blk_attrs(HeBlk)
                )
            ]
    end,
    NeedHc = (al_car(Ic) =:= range),
    HcNm = case al_truthy(NeedHc) of
        true -> xa_air_opt_loop_fresh_blk("_r2u_c", "", Hbid, Vt, #{});
        false -> nil
    end,
    Pinsts = case al_truthy(NeedHc) of
        true ->
            Kv = (al_cdr(Ic) bsr 3),
            xa_air_list_to_vec(
                xa_append_fast(
                    lists:reverse(xa_air_opt_gvn_prefix(xa_air_blk_insts(Pblk), 0, al_len(xa_air_blk_insts(Pblk)), nil)),
                    [xa_air_mk_inst([[HcNm, "val"]], "h.const", [['imm-i', Kv]], ["fix", ["range", Kv, Kv]], nil, nil)]
                )
            );
        false -> xa_air_blk_insts(Pblk)
    end,
    PBref = al_car(xa_air_term_args(Ptm)),
    PArgs = case al_truthy(NeedHc) of
        true -> xa_air_uiv_set_nth(al_nth(2, PBref), Pos, [var, HcNm], nil);
        false -> al_nth(2, PBref)
    end,
    Npblk = xa_air_mk_blk(
        PreBid,
        xa_air_blk_name(Pblk),
        xa_air_blk_params(Pblk),
        Pinsts,
        xa_air_mk_term("jump", [['blk-ref', H0Nm, PArgs]], xa_air_term_src(Ptm), xa_air_term_attrs(Ptm)),
        xa_air_blk_attrs(Pblk)
    ),
    DropM = case al_truthy(HeCloneP) of
        true -> al_put(Lset, Hexit, true);
        false -> Lset
    end,
    Blks1 = xa_air_r2u_keep_blks(Blocks, 0, Nb, PreBid, Npblk, DropM, nil),
    Blks2 = xa_air_opt_l_append_blks(Blks1, 0, al_len(Blks1), xa_append_fast(Clones, al_cons(HtBlk, HeCl)), nil),
    xa_air_opt_l_fn_core(xa_air_opt_l_alg_fold_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, Blks2)))).

% local
% -spec xa_air_r2u_keep_blks(list(), integer(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r2u_keep_blks(Blocks, B, Nb, PreBid, Npblk, DropM, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            case (B =:= PreBid) of
                true -> xa_air_r2u_keep_blks(Blocks, al_wrap((B + 1)), Nb, PreBid, Npblk, DropM, al_cons(Npblk, Acc));
                false -> case maps:is_key(B, DropM) of
                    true -> xa_air_r2u_keep_blks(Blocks, al_wrap((B + 1)), Nb, PreBid, Npblk, DropM, Acc);
                    false -> xa_air_r2u_keep_blks(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        PreBid,
                        Npblk,
                        DropM,
                        al_cons(al_at(Blocks, B), Acc)
                    )
                end
            end
    end.

%% Constant-offset `v.load`/`v.store` & `l.load`/`l.store` forwarding + self-store DSE.
%% Caps store->load forwarding distance at `<= 160` insts on large blocks (`> 64` insts) to avoid extending live ranges across hundreds of FP ops and causing XMM stack spills.
% local
% -spec xa_air_r2m_fwd_insts(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r2m_fwd_insts(Insts, I, N, Vt, Ents, SubM, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Insts
                end,
                SubM,
                Chg
            ];
        false ->
            Ins0 = al_at(Insts, I),
            Ins = case (al_len(SubM) =:= 0) of
                true -> Ins0;
                false ->
                    xa_air_mk_inst(
                        xa_air_inst_dsts(Ins0),
                        xa_air_inst_op(Ins0),
                        xa_air_opt_subst_ops(xa_air_inst_args(Ins0), SubM, nil),
                        xa_air_inst_facts(Ins0),
                        xa_air_inst_src(Ins0),
                        xa_air_inst_attrs(Ins0)
                    )
            end,
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            case (((Op =:= "l.load") orelse (Op =:= "v.load")) andalso
                (xa_list_len(As) =:= 3) andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(2, As)))) andalso
                (xa_air_v_op_arg1(al_nth(2, As)) >= 0)) of
                true -> Ty0 = xa_air_v_op_arg1(al_nth(0, As)),
                Tk = xa_air_r2m_ty_key(Ty0),
                Sz = xa_air_r2m_ty_sz(Ty0),
                Base = xa_air_v_op_arg1(al_nth(1, As)),
                D = xa_air_v_op_arg1(al_nth(2, As)),
                Hit = case (Sz > 0) of
                    true -> xa_air_r2m_find(Ents, Base, Tk, D);
                    false -> nil
                end,
                DistOk = case (not (Hit =:= nil orelse Hit =:= [])) of
                    true ->
                        case (N =< 64) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                begin
                                    Hp = al_nth(6, Hit),
                                    (is_number(Hp) andalso (al_wrap((I - Hp)) =< 160))
                                end
                        end;
                    false -> nil
                end,
                HitOk = case al_truthy(DistOk) of
                    true ->
                        case (al_nth(5, Hit) =:= ld) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case ((Sz =:= 8) orelse (Sz =:= 16)) of
                                    true ->
                                        xa_air_type_eq_p(xa_air_v_op_type(al_nth(4, Hit), Vt), xa_air_v_dst_type(al_car(Ds)));
                                    false -> nil
                                end
                        end;
                    false -> nil
                end,
                case al_truthy(HitOk) of
                    true ->
                        xa_air_r2m_fwd_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Vt,
                            Ents,
                            al_put(SubM, xa_air_v_dst_name(al_car(Ds)), al_nth(4, Hit)),
                            Acc,
                            true
                        );
                    false ->
                        E1 = case ((N =< 40) andalso (Sz > 0)) of
                            true -> al_cons([Base, Tk, D, Sz, [var, xa_air_v_dst_name(al_car(Ds))], ld, I], Ents);
                            false -> Ents
                        end,
                        xa_air_r2m_fwd_insts(Insts, al_wrap((I + 1)), N, Vt, E1, SubM, al_cons(Ins, Acc), Chg)
                end;
                false -> case (((Op =:= "l.store") orelse (Op =:= "v.store")) andalso
                    (xa_list_len(As) =:= 4) andalso
                    al_null(xa_air_inst_attrs(Ins)) andalso
                    al_null(xa_air_inst_facts(Ins)) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                    (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(2, As)))) andalso
                    (xa_air_v_op_arg1(al_nth(2, As)) >= 0)) of
                    true -> Ty0_1 = xa_air_v_op_arg1(al_nth(0, As)),
                    Tk_1 = xa_air_r2m_ty_key(Ty0_1),
                    Sz_1 = xa_air_r2m_ty_sz(Ty0_1),
                    Base_1 = xa_air_v_op_arg1(al_nth(1, As)),
                    D_1 = xa_air_v_op_arg1(al_nth(2, As)),
                    Val = al_nth(3, As),
                    Cur = case (Sz_1 > 0) of
                        true -> xa_air_r2m_find(Ents, Base_1, Tk_1, D_1);
                        false -> nil
                    end,
                    case (Sz_1 =< 0) of
                        true -> xa_air_r2m_fwd_insts(Insts, al_wrap((I + 1)), N, Vt, nil, SubM, al_cons(Ins, Acc), Chg);
                        false -> case ((not (Cur =:= nil orelse Cur =:= [])) andalso
                            (al_nth(5, Cur) =:= st) andalso
                            (al_nth(4, Cur) =:= Val)) of
                            true -> xa_air_r2m_fwd_insts(Insts, al_wrap((I + 1)), N, Vt, Ents, SubM, Acc, true);
                            false -> E1_1 = case (xa_air_v_op_tag(Val) =:= var) of
                                true -> al_cons([Base_1, Tk_1, D_1, Sz_1, Val, st, I], xa_air_r2m_kill(Ents, Base_1, D_1, Sz_1, nil));
                                false -> xa_air_r2m_kill(Ents, Base_1, D_1, Sz_1, nil)
                            end,
                            xa_air_r2m_fwd_insts(Insts, al_wrap((I + 1)), N, Vt, E1_1, SubM, al_cons(Ins, Acc), Chg)
                        end
                    end;
                    false -> case ((Op =:= "l.loadx") orelse
                        (Op =:= "l.val.bits") orelse
                        (Op =:= "l.fix.word") orelse
                        (Op =:= "l.bitcast") orelse
                        (Op =:= "l.fadd") orelse
                        (Op =:= "l.fsub") orelse
                        (Op =:= "l.fmul") orelse
                        (Op =:= "l.fdiv") orelse
                        (Op =:= "l.fsqrt") orelse
                        (Op =:= "l.ffloor") orelse
                        (Op =:= "l.fceil") orelse
                        (Op =:= "l.ftrunc") orelse
                        (Op =:= "v.add") orelse
                        (Op =:= "v.sub") orelse
                        (Op =:= "v.mul") orelse
                        (Op =:= "v.div") orelse
                        (Op =:= "v.sqrt") orelse
                        (Op =:= "v.broadcast") orelse
                        (Op =:= "v.pack") orelse
                        (Op =:= "v.packh") orelse
                        (Op =:= "v.extract") orelse
                        (Op =:= "l.add") orelse
                        (Op =:= "l.sub") orelse
                        (Op =:= "l.mul") orelse
                        (Op =:= "l.sar") orelse
                        (Op =:= "l.shl") orelse
                        (Op =:= "l.sext") orelse
                        (Op =:= "l.zext") orelse
                        (Op =:= "l.trunc") orelse
                        (Op =:= "l.and") orelse
                        (Op =:= "l.or") orelse
                        (Op =:= "l.xor") orelse
                        (Op =:= "l.eq") orelse
                        (Op =:= "l.ne") orelse
                        (Op =:= "l.lt") orelse
                        (Op =:= "l.le") orelse
                        (Op =:= "l.gt") orelse
                        (Op =:= "l.ge") orelse
                        (Op =:= "l.ult") orelse
                        (Op =:= "l.ule") orelse
                        (Op =:= "l.select") orelse
                        (Op =:= "h.const")) of
                        true -> xa_air_r2m_fwd_insts(Insts, al_wrap((I + 1)), N, Vt, Ents, SubM, al_cons(Ins, Acc), Chg);
                        false -> xa_air_r2m_fwd_insts(Insts, al_wrap((I + 1)), N, Vt, nil, SubM, al_cons(Ins, Acc), Chg)
                    end
                end
            end
    end.

% local
% -spec xa_air_r2m_dse_insts(list(), integer(), any(), any(), any()) -> any().
xa_air_r2m_dse_insts(Insts, I, LiveSt, Acc, Chg) ->
    case (I < 0) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(Acc);
    false -> Insts
end, Chg);
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case (((Op =:= "l.store") orelse (Op =:= "v.store")) andalso
                (xa_list_len(As) =:= 4) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(2, As)))) andalso
                (xa_air_v_op_arg1(al_nth(2, As)) >= 0)) of
                true -> Ty0 = xa_air_v_op_arg1(al_nth(0, As)),
                Tk = xa_air_r2m_ty_key(Ty0),
                Sz = xa_air_r2m_ty_sz(Ty0),
                Base = xa_air_v_op_arg1(al_nth(1, As)),
                D = xa_air_v_op_arg1(al_nth(2, As)),
                case (Sz =< 0) of
                    true -> xa_air_r2m_dse_insts(Insts, al_wrap((I - 1)), nil, al_cons(Ins, Acc), Chg);
                    false -> case (not al_null(xa_air_r2m_find(LiveSt, Base, Tk, D))) of
                        true -> xa_air_r2m_dse_insts(Insts, al_wrap((I - 1)), LiveSt, Acc, true);
                        false -> xa_air_r2m_dse_insts(
                            Insts,
                            al_wrap((I - 1)),
                            al_cons([Base, Tk, D, Sz, true], xa_air_r2m_kill(LiveSt, Base, D, Sz, nil)),
                            al_cons(Ins, Acc),
                            Chg
                        )
                    end
                end;
                false -> case (((Op =:= "l.load") orelse (Op =:= "v.load")) andalso
                    (xa_list_len(As) =:= 3) andalso
                    al_null(xa_air_inst_attrs(Ins)) andalso
                    al_null(xa_air_inst_facts(Ins)) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                    (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(2, As))))) of
                    true -> Sz_1 = xa_air_r2m_ty_sz(xa_air_v_op_arg1(al_nth(0, As))),
                    Base_1 = xa_air_v_op_arg1(al_nth(1, As)),
                    D_1 = xa_air_v_op_arg1(al_nth(2, As)),
                    xa_air_r2m_dse_insts(
                        Insts,
                        al_wrap((I - 1)),
                        case (Sz_1 > 0) of
                            true -> xa_air_r2m_kill(LiveSt, Base_1, D_1, Sz_1, nil);
                            false -> nil
                        end,
                        al_cons(Ins, Acc),
                        Chg
                    );
                    false -> case ((Op =:= "l.val.bits") orelse
                        (Op =:= "l.fix.word") orelse
                        (Op =:= "l.bitcast") orelse
                        (Op =:= "l.fadd") orelse
                        (Op =:= "l.fsub") orelse
                        (Op =:= "l.fmul") orelse
                        (Op =:= "l.fdiv") orelse
                        (Op =:= "l.fsqrt") orelse
                        (Op =:= "l.ffloor") orelse
                        (Op =:= "l.fceil") orelse
                        (Op =:= "l.ftrunc") orelse
                        (Op =:= "v.add") orelse
                        (Op =:= "v.sub") orelse
                        (Op =:= "v.mul") orelse
                        (Op =:= "v.div") orelse
                        (Op =:= "v.sqrt") orelse
                        (Op =:= "v.broadcast") orelse
                        (Op =:= "v.pack") orelse
                        (Op =:= "v.packh") orelse
                        (Op =:= "v.extract") orelse
                        (Op =:= "l.add") orelse
                        (Op =:= "l.sub") orelse
                        (Op =:= "l.mul") orelse
                        (Op =:= "l.sar") orelse
                        (Op =:= "l.shl") orelse
                        (Op =:= "l.sext") orelse
                        (Op =:= "l.zext") orelse
                        (Op =:= "l.trunc") orelse
                        (Op =:= "l.and") orelse
                        (Op =:= "l.or") orelse
                        (Op =:= "l.xor") orelse
                        (Op =:= "l.eq") orelse
                        (Op =:= "l.ne") orelse
                        (Op =:= "l.lt") orelse
                        (Op =:= "l.le") orelse
                        (Op =:= "l.gt") orelse
                        (Op =:= "l.ge") orelse
                        (Op =:= "l.ult") orelse
                        (Op =:= "l.ule") orelse
                        (Op =:= "l.select") orelse
                        (Op =:= "h.const")) of
                        true -> xa_air_r2m_dse_insts(Insts, al_wrap((I - 1)), LiveSt, al_cons(Ins, Acc), Chg);
                        false -> xa_air_r2m_dse_insts(Insts, al_wrap((I - 1)), nil, al_cons(Ins, Acc), Chg)
                    end
                end
            end
    end.

% local
% -spec xa_air_r2m_blks(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r2m_blks(Blocks, B, Nb, Vt, SubM, Acc, Chg) ->
    case (B >= Nb) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), SubM, Chg];
        false ->
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            Fr = xa_air_r2m_fwd_insts(Iv, 0, al_len(Iv), Vt, nil, #{}, nil, nil),
            Dr = xa_air_r2m_dse_insts(al_nth(0, Fr), al_wrap((al_len(al_nth(0, Fr)) - 1)), nil, nil, nil),
            Bchg = case al_nth(2, Fr) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    al_cdr(Dr)
            end,
            Nblk = case al_truthy(Bchg) of
                true ->
                    xa_air_mk_blk(
                        B,
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        al_car(Dr),
                        xa_air_blk_term(Blk),
                        xa_air_blk_attrs(Blk)
                    );
                false -> Blk
            end,
            Sm1 = case (al_len(al_nth(1, Fr)) =:= 0) of
                true -> SubM;
                false -> xa_air_r2m_merge_map(maps:keys(al_nth(1, Fr)), al_nth(1, Fr), SubM)
            end,
            xa_air_r2m_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Vt,
                Sm1,
                al_cons(Nblk, Acc),
                case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Bchg end
            )
    end.

xa_air_r2m_merge_map(Ks, Src, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false -> xa_air_r2m_merge_map(al_cdr(Ks), Src, al_put(Dst, al_car(Ks), maps:get(al_car(Ks), Src, nil)))
    end.

xa_air_opt_r2_memfwd_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Vt = xa_air_fn_valtbl(Fn),
            R = xa_air_r2m_blks(Blocks, 0, Nb, Vt, #{}, nil, nil),
            case (not al_truthy(al_nth(2, R))) of
                true -> Fn;
                false ->
                    Blks1 = al_nth(0, R),
                    Sm0 = al_nth(1, R),
                    N0 = al_len(Sm0),
                    Sm = case (N0 =:= 0) of
                        true -> Sm0;
                        false -> xa_air_r2m_flatten(maps:keys(Sm0), Sm0, al_wrap((N0 + 2)), #{})
                    end,
                    case ((Sm =:= nil orelse Sm =:= []) orelse
                        ((al_len(Sm) > 0) andalso (not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blocks, Sm))))) of
                        true -> Fn;
                        false ->
                            Blks2 = case (al_len(Sm) =:= 0) of
                                true -> Blks1;
                                false -> xa_air_opt_apply_subst_blks(Blks1, 0, Nb, Sm, nil)
                            end,
                            xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, Blks2))
                    end
            end
    end.

xa_air_r2j_bind_params(Ps, Args, Sm) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> Sm;
        false ->
            xa_air_r2j_bind_params(
                al_cdr(Ps),
                al_cdr(Args),
                al_put(Sm, xa_air_v_param_name(al_car(Ps)), al_car(Args))
            )
    end.

%% Preserve `handler`, `loop-header`, `lv-avx2`, `lv-wdisp`, `pwf-cold`, `cold` (unless `cur-cold`), and `lv-wfh`
%% whenever the function has any `lv-wdisp` ACR-revocable dispatch block; allow benign unrolled metadata attrs.
% local
xa_air_r2j_attrs_ok_p(Tat, CurCold, HasWdisp) ->
    case (Tat =:= nil orelse Tat =:= []) of
        true -> true;
        false -> case al_truthy(begin
            S = al_str(case al_pairp(al_car(Tat)) of
            true -> al_car(al_car(Tat));
            false -> al_car(Tat)
        end),
            case (S =:= "r3wg-done") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (S =:= "lv-bce-fh") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case case al_truthy(CurCold) of true -> (S =:= "cold"); false -> nil end of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    ((not al_truthy(HasWdisp)) andalso (S =:= "lv-wfh"))
                            end
                    end
            end
        end) of
            true -> xa_air_r2j_attrs_ok_p(al_cdr(Tat), CurCold, HasWdisp);
            false -> nil
        end
    end.

% local
% -spec xa_air_r2j_has_wdisp_p(list(), integer(), integer()) -> any().
xa_air_r2j_has_wdisp_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false -> case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, B)), "lv-wdisp")) of
            true -> true;
            false -> xa_air_r2j_has_wdisp_p(Blocks, al_wrap((B + 1)), Nb)
        end
    end.

%% Find a single-pred jump target `tid` safe to merge into `b`, preserving target block attributes (`lv-avx2`, `cold`, etc.).
% local
% -spec xa_air_r2j_find(list(), integer(), integer(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_r2j_find(Blocks, B, Nb, Blkidx, PredCnt, InstTgts, Frefs, MaxBi, HasWdisp) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            case ((Tm =:= nil orelse Tm =:= []) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "jump")) orelse
                (not al_null(xa_air_term_attrs(Tm)))) of
                true -> xa_air_r2j_find(Blocks, al_wrap((B + 1)), Nb, Blkidx, PredCnt, InstTgts, Frefs, MaxBi, HasWdisp);
                false ->
                    Tas = xa_air_term_args(Tm),
                    Bref = case ((is_list(Tas) andalso Tas =/= []) andalso
                        al_null(al_cdr(Tas)) andalso
                        (xa_air_v_op_tag(al_car(Tas)) =:= 'blk-ref')) of
                        true -> al_car(Tas);
                        false -> nil
                    end,
                    Tnm = case (Bref =:= nil orelse Bref =:= []) of
                        true -> nil;
                        false -> al_str(xa_air_v_op_arg1(Bref))
                    end,
                    Tid = case (Tnm =:= nil orelse Tnm =:= []) of
                        true -> nil;
                        false -> maps:get(Tnm, Blkidx, nil)
                    end,
                    case ((Tid =:= nil orelse Tid =:= []) orelse
                        (Tid =:= 0) orelse
                        (Tid =:= B) orelse
                        (not (maps:get(Tid, PredCnt, nil) =:= 1)) orelse
                        maps:is_key(Tnm, InstTgts)) of
                        true -> xa_air_r2j_find(Blocks, al_wrap((B + 1)), Nb, Blkidx, PredCnt, InstTgts, Frefs, MaxBi, HasWdisp);
                        false ->
                            Tblk = al_at(Blocks, Tid),
                            Tat = xa_air_blk_attrs(Tblk),
                            Tps = xa_air_blk_params(Tblk),
                            case ((not al_truthy(xa_air_r2j_attrs_ok_p(Tat, xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold"), HasWdisp))) orelse
                                al_truthy(xa_air_opt_l_sc_starts_pinned_p(xa_air_blk_insts(Tblk))) orelse
                                ((MaxBi >= 0) andalso (al_len(xa_air_blk_insts(Tblk)) > MaxBi)) orelse
                                (not (xa_list_len(Tps) =:= xa_list_len(al_nth(2, Bref)))) orelse
                                (not al_truthy(xa_air_r2_no_frefs_p(maps:keys(xa_air_opt_loop_dset(Tps, #{})), Frefs)))) of
                                true -> xa_air_r2j_find(Blocks, al_wrap((B + 1)), Nb, Blkidx, PredCnt, InstTgts, Frefs, MaxBi, HasWdisp);
                                false -> [B, Tid, al_nth(2, Bref)]
                            end
                    end
            end
    end.

% local
% -spec xa_air_r2j_apply(any(), list(), integer(), any()) -> any().
xa_air_r2j_apply(Fn, Blocks, Nb, Hit) ->
    Aid = al_nth(0, Hit),
    Bid = al_nth(1, Hit),
    Eargs = al_nth(2, Hit),
    Ablk = al_at(Blocks, Aid),
    Bblk = al_at(Blocks, Bid),
    Sm = xa_air_r2j_bind_params(xa_air_blk_params(Bblk), Eargs, #{}),
    Ai = xa_air_blk_insts(Ablk),
    Bi = xa_air_blk_insts(Bblk),
    Comb = xa_air_list_to_vec(
        xa_append_fast(
            lists:reverse(xa_air_opt_gvn_prefix(Ai, 0, al_len(Ai), nil)),
            lists:reverse(xa_air_opt_gvn_prefix(Bi, 0, al_len(Bi), nil))
        )
    ),
    Nablk = xa_air_mk_blk(
        Aid,
        xa_air_blk_name(Ablk),
        xa_air_blk_params(Ablk),
        Comb,
        xa_air_blk_term(Bblk),
        xa_air_blk_attrs(Ablk)
    ),
    Blks1 = xa_air_r2u_keep_blks(Blocks, 0, Nb, Aid, Nablk, al_put(#{}, Bid, true), nil),
    Blks2 = case (al_len(Sm) =:= 0) of
        true -> Blks1;
        false -> xa_air_opt_apply_subst_blks(Blks1, 0, al_len(Blks1), Sm, nil)
    end,
    xa_air_opt_rebuild_fn(Fn, Blks2).

% -spec xa_air_r2j_loop_ex(any(), integer(), integer()) -> any().
xa_air_r2j_loop_ex(Fn, Rem, MaxBi) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            case (Nb < 2) of
                true -> Fn;
                false ->
                    Blkidx = xa_air_fn_blkidx(Fn),
                    PredCnt = xa_air_opt_l_dp_pred_counts(Blocks, 0, Nb, Blkidx, #{}),
                    InstTgts = xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}),
                    Frefs = xa_air_uiv_fact_refs(Fn, Blocks, 0, Nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(Fn), #{})),
                    HasWdisp = xa_air_r2j_has_wdisp_p(Blocks, 0, Nb),
                    Hit = xa_air_r2j_find(Blocks, 0, Nb, Blkidx, PredCnt, InstTgts, Frefs, MaxBi, HasWdisp),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> Fn;
                        false -> xa_air_r2j_loop_ex(xa_air_r2j_apply(Fn, Blocks, Nb, Hit), al_wrap((Rem - 1)), MaxBi)
                    end
            end
    end.

% -spec xa_air_r2j_loop(any(), integer()) -> any().
xa_air_r2j_loop(Fn, Rem) ->
    xa_air_r2j_loop_ex(Fn, Rem, -1).

%% Recognize a self-recursive call/alloc-free leaf base case at entry (stores allowed; cloned faithfully):
%%   entry -> [optional cold-trap-guarded fallthrough b1] -> br (l.eq (l.val.bits p_k) (i C)) base_blk rec_blk
%% where `base_blk` is call/alloc-free (<= 6 insts) ending in `(ret rv)`.
% local
% -spec xa_air_r2rl_pure_insts_p(list(), integer(), integer()) -> any().
xa_air_r2rl_pure_insts_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Op = al_str(xa_air_inst_op(al_at(Insts, I))),
            case (al_truthy(xa_air_v_any_call_op_p(Op)) orelse
                (Op =:= "h.refine") orelse
                (Op =:= "l.alloc") orelse
                (Op =:= "l.alloc.clo") orelse
                (Op =:= "h.arena.enter") orelse
                (Op =:= "h.arena.exit") orelse
                (Op =:= "h.catch.enter") orelse
                (Op =:= "h.catch.exit")) of
                true -> nil;
                false -> xa_air_r2rl_pure_insts_p(Insts, al_wrap((I + 1)), N)
            end
    end.

xa_air_r2rl_cold_trap_p(Blk) ->
    Tm = xa_air_blk_term(Blk),
    ((not (Tm =:= nil orelse Tm =:= [])) andalso
        ((al_str(xa_air_term_op(Tm)) =:= "trap") orelse (al_str(xa_air_term_op(Tm)) =:= "unreachable")) andalso
        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")))).

% local
xa_air_r2rl_blk_plain_p(Blk, InstTgts) ->
    At = xa_air_blk_attrs(Blk),
    ((not al_truthy(xa_air_v_has_attr_p(At, "handler"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(At, "loop-header"))) andalso
        (not maps:is_key(al_str(xa_air_blk_name(Blk)), InstTgts))).

% local
xa_air_r2rl_match_base(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Blkidx = xa_air_fn_blkidx(Fn),
    case ((Nb < 4) orelse
        (not (xa_list_len(xa_air_fn_rets(Fn)) =:= 1)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "opt-size")) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "wproof-body"))) of
        true -> nil;
        false ->
            InstTgts = xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}),
            B0 = al_at(Blocks, 0),
            Tm0 = xa_air_blk_term(B0),
            I0 = xa_air_blk_insts(B0),
            case ((Tm0 =:= nil orelse Tm0 =:= []) orelse
                (not (al_str(xa_air_term_op(Tm0)) =:= "br")) orelse
                (not al_null(xa_air_term_attrs(Tm0))) orelse
                (not al_truthy(xa_air_r2rl_blk_plain_p(B0, InstTgts))) orelse
                (not al_truthy(xa_air_r2rl_pure_insts_p(I0, 0, al_len(I0)))) orelse
                (al_len(I0) > 8)) of
                true -> nil;
                false ->
                    Tas0 = xa_air_term_args(Tm0),
                    T0 = case ((xa_list_len(Tas0) >= 3) andalso (xa_air_v_op_tag(al_nth(1, Tas0)) =:= 'blk-ref')) of
                        true -> maps:get(xa_air_v_op_arg1(al_nth(1, Tas0)), Blkidx, nil);
                        false -> nil
                    end,
                    F0 = case ((xa_list_len(Tas0) >= 3) andalso (xa_air_v_op_tag(al_nth(2, Tas0)) =:= 'blk-ref')) of
                        true -> maps:get(xa_air_v_op_arg1(al_nth(2, Tas0)), Blkidx, nil);
                        false -> nil
                    end,
                    Step1 = case ((not (T0 =:= nil orelse T0 =:= [])) andalso
                        (not (F0 =:= nil orelse F0 =:= [])) andalso
                        al_truthy(xa_air_r2rl_cold_trap_p(al_at(Blocks, F0))) andalso
                        al_null(al_nth(2, al_nth(1, Tas0))) andalso
                        al_null(al_nth(2, al_nth(2, Tas0)))) of
                        true -> [T0, F0, true];
                        false -> case ((not (T0 =:= nil orelse T0 =:= [])) andalso
                            (not (F0 =:= nil orelse F0 =:= [])) andalso
                            al_truthy(xa_air_r2rl_cold_trap_p(al_at(Blocks, T0))) andalso
                            al_null(al_nth(2, al_nth(1, Tas0))) andalso
                            al_null(al_nth(2, al_nth(2, Tas0)))) of
                            true -> [F0, T0, nil];
                            false -> nil
                        end
                    end,
                    ChkBid = case (Step1 =:= nil orelse Step1 =:= []) of
                        true -> 0;
                        false -> al_nth(0, Step1)
                    end,
                    TrapBid = case (Step1 =:= nil orelse Step1 =:= []) of
                        true -> -1;
                        false -> al_nth(1, Step1)
                    end,
                    Bchk = al_at(Blocks, ChkBid),
                    Ichk = xa_air_blk_insts(Bchk),
                    Tmc = xa_air_blk_term(Bchk),
                    case ((Tmc =:= nil orelse Tmc =:= []) orelse
                        (not (al_str(xa_air_term_op(Tmc)) =:= "br")) orelse
                        (not al_null(xa_air_term_attrs(Tmc))) orelse
                        (not al_truthy(xa_air_r2rl_blk_plain_p(Bchk, InstTgts))) orelse
                        ((TrapBid >= 0) andalso maps:is_key(al_str(xa_air_blk_name(al_at(Blocks, TrapBid))), InstTgts)) orelse
                        (not al_truthy(xa_air_r2rl_pure_insts_p(Ichk, 0, al_len(Ichk)))) orelse
                        (al_len(Ichk) > 8)) of
                        true -> nil;
                        false ->
                            Tasc = xa_air_term_args(Tmc),
                            Nc = al_len(Ichk),
                            Cins = case (Nc >= 1) of
                                true -> al_at(Ichk, al_wrap((Nc - 1)));
                                false -> nil
                            end,
                            Cop = case (Cins =:= nil orelse Cins =:= []) of
                                true -> "";
                                false -> al_str(xa_air_inst_op(Cins))
                            end,
                            Cas = case (Cins =:= nil orelse Cins =:= []) of
                                true -> nil;
                                false -> xa_air_inst_args(Cins)
                            end,
                            CondOk = ((not (Cins =:= nil orelse Cins =:= [])) andalso
                                ((Cop =:= "l.eq") orelse (Cop =:= "l.ne")) andalso
                                (xa_list_len(Cas) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                                (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') andalso
                                (xa_air_v_op_tag(al_nth(0, Tasc)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(0, Tasc)) =:= xa_air_v_dst_name(al_car(xa_air_inst_dsts(Cins))))),
                            BaseRef = case (not al_truthy(CondOk)) of
                                true -> nil;
                                false ->
                                    case (Cop =:= "l.eq") of
                                        true -> al_nth(1, Tasc);
                                        false -> al_nth(2, Tasc)
                                    end
                            end,
                            BaseId = case ((not (BaseRef =:= nil orelse BaseRef =:= [])) andalso
                                (xa_air_v_op_tag(BaseRef) =:= 'blk-ref') andalso
                                al_null(al_nth(2, BaseRef))) of
                                true -> maps:get(xa_air_v_op_arg1(BaseRef), Blkidx, nil);
                                false -> nil
                            end,
                            Bbase = case (BaseId =:= nil orelse BaseId =:= []) of
                                true -> nil;
                                false -> al_at(Blocks, BaseId)
                            end,
                            Tmb = case (Bbase =:= nil orelse Bbase =:= []) of
                                true -> nil;
                                false -> xa_air_blk_term(Bbase)
                            end,
                            Rv = case ((not (Tmb =:= nil orelse Tmb =:= [])) andalso
                                (al_str(xa_air_term_op(Tmb)) =:= "ret") andalso
                                al_null(xa_air_term_attrs(Tmb)) andalso
                                al_truthy(xa_air_r2rl_blk_plain_p(Bbase, InstTgts)) andalso
                                (xa_list_len(xa_air_term_args(Tmb)) =:= 1) andalso
                                al_truthy(xa_air_r2rl_pure_insts_p(xa_air_blk_insts(Bbase), 0, al_len(xa_air_blk_insts(Bbase)))) andalso
                                (al_len(xa_air_blk_insts(Bbase)) =< 6)) of
                                true -> al_car(xa_air_term_args(Tmb));
                                false -> nil
                            end,
                            VbP = ((not (Rv =:= nil orelse Rv =:= [])) andalso
                                (not al_truthy(xa_air_r2rl_is_param_p(xa_air_v_op_arg1(al_nth(0, Cas)), xa_air_blk_params(B0))))),
                            Pidx = case (Rv =:= nil orelse Rv =:= []) of
                                true -> -1;
                                false -> xa_air_r2rl_param_of(xa_air_v_op_arg1(al_nth(0, Cas)), xa_air_blk_params(B0), I0, Ichk, 0)
                            end,
                            case (Pidx < 0) of
                                true -> nil;
                                false ->
                                    [
                                        Pidx,
                                        xa_air_v_op_arg1(al_nth(1, Cas)),
                                        ChkBid,
                                        TrapBid,
                                        BaseId,
                                        Rv,
                                        case (Step1 =:= nil orelse Step1 =:= []) of
                                            true -> nil;
                                            false -> al_nth(2, Step1)
                                        end,
                                        VbP
                                    ]
                            end
                    end
            end
    end.

% local
xa_air_r2rl_is_param_p(Vnm, Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (xa_air_v_param_name(al_car(Ps)) =:= Vnm) of
            true -> true;
            false -> xa_air_r2rl_is_param_p(Vnm, al_cdr(Ps))
        end
    end.

% -spec xa_air_r2rl_param_of(any(), any(), any(), any(), integer()) -> integer().
xa_air_r2rl_param_of(Vnm, Ps, I0, Ichk, I) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> -1;
        false ->
            Pn = xa_air_v_param_name(al_car(Ps)),
            case ((Pn =:= Vnm) orelse
                (xa_air_uiv_find_vbits(I0, 0, al_len(I0), Pn) =:= Vnm) orelse
                (xa_air_uiv_find_vbits(Ichk, 0, al_len(Ichk), Pn) =:= Vnm)) of
                true -> I;
                false -> xa_air_r2rl_param_of(Vnm, al_cdr(Ps), I0, Ichk, al_wrap((I + 1)))
            end
    end.

% -spec xa_air_r2rl_no_reg_p(list(), integer(), integer()) -> any().
xa_air_r2rl_no_reg_p(Iv, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Op = al_str(xa_air_inst_op(al_at(Iv, I))),
            case (((al_len(Op) >= 8) andalso al_truthy(string_eq_at(Op, 0, "h.catch."))) orelse
                ((al_len(Op) >= 8) andalso al_truthy(string_eq_at(Op, 0, "h.arena.")))) of
                true -> nil;
                false -> xa_air_r2rl_no_reg_p(Iv, al_wrap((I + 1)), N)
            end
    end.

% local
% -spec xa_air_r2rl_find_inst(list(), integer(), integer(), any(), integer()) -> any().
xa_air_r2rl_find_inst(Insts, I, N, Fname, Np) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            case (((Op =:= "call") orelse (Op =:= "call.u")) andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (is_list(As) andalso As =/= []) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                (al_str(xa_air_v_op_arg1(al_car(As))) =:= Fname) andalso
                (xa_list_len(al_cdr(As)) =:= Np)) of
                true -> [I, Ins];
                false -> xa_air_r2rl_find_inst(Insts, al_wrap((I + 1)), N, Fname, Np)
            end
    end.

% local
% -spec xa_air_r2rl_find_site(list(), integer(), integer(), any(), integer(), any(), any()) -> any().
xa_air_r2rl_find_site(Blocks, B, Lim, Fname, Np, SkipM, InstTgts) ->
    case (B >= Lim) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            case (maps:is_key(B, SkipM) orelse
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) orelse
                maps:is_key(al_str(xa_air_blk_name(Blk)), InstTgts) orelse
                (not al_truthy(xa_air_r2rl_no_reg_p(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)))))) of
                true -> xa_air_r2rl_find_site(Blocks, al_wrap((B + 1)), Lim, Fname, Np, SkipM, InstTgts);
                false ->
                    Iv = xa_air_blk_insts(Blk),
                    Hit = xa_air_r2rl_find_inst(Iv, 0, al_len(Iv), Fname, Np),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> xa_air_r2rl_find_site(Blocks, al_wrap((B + 1)), Lim, Fname, Np, SkipM, InstTgts);
                        false -> al_cons(B, Hit)
                    end
            end
    end.

%% Inline the matched leaf base case at self-call site `(bid idx call-ins)` in `fn`.
% local
% -spec xa_air_r2rl_apply(any(), any(), any(), integer()) -> any().
xa_air_r2rl_apply(Fn, Spec, Site, Seq) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Vt = xa_air_fn_valtbl(Fn),
    Bi = xa_air_fn_blkidx(Fn),
    Pidx = al_nth(0, Spec),
    Kval = al_nth(1, Spec),
    ChkBid = al_nth(2, Spec),
    TrapBid = al_nth(3, Spec),
    BaseId = al_nth(4, Spec),
    Rv = al_nth(5, Spec),
    TIsChk = al_nth(6, Spec),
    VbP = al_nth(7, Spec),
    Bid = al_nth(0, Site),
    Idx = al_nth(1, Site),
    Cins = al_nth(2, Site),
    Cdst = al_car(xa_air_inst_dsts(Cins)),
    Rty = xa_air_v_dst_type(Cdst),
    Cargs = al_cdr(xa_air_inst_args(Cins)),
    Blk = al_at(Blocks, Bid),
    Iv = xa_air_blk_insts(Blk),
    Ni = al_len(Iv),
    B0 = al_at(Blocks, 0),
    Bchk = al_at(Blocks, ChkBid),
    Bbase = al_at(Blocks, BaseId),
    Ps0 = xa_air_blk_params(B0),
    Pmap = xa_air_r2j_bind_params(Ps0, Cargs, #{}),
    Dset0 = xa_air_opt_loop_dset_insts(xa_air_blk_insts(B0), 0, al_len(xa_air_blk_insts(B0)), #{}),
    Dset1 = case (ChkBid =:= 0) of
        true -> Dset0;
        false -> xa_air_opt_loop_dset_insts(xa_air_blk_insts(Bchk), 0, al_len(xa_air_blk_insts(Bchk)), Dset0)
    end,
    Dset2 = xa_air_opt_loop_dset_insts(xa_air_blk_insts(Bbase), 0, al_len(xa_air_blk_insts(Bbase)), Dset1),
    Dset3 = case (TrapBid < 0) of
        true -> Dset2;
        false ->
            xa_air_opt_loop_dset_insts(
                xa_air_blk_insts(al_at(Blocks, TrapBid)),
                0,
                al_len(xa_air_blk_insts(al_at(Blocks, TrapBid))),
                Dset2
            )
    end,
    RvSub = case ((xa_air_v_op_tag(Rv) =:= var) andalso maps:is_key(xa_air_v_op_arg1(Rv), Pmap)) of
        true -> maps:get(xa_air_v_op_arg1(Rv), Pmap, nil);
        false -> Rv
    end,
    CFs = xa_air_inst_facts(Cins),
    case ((not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blocks, Dset3))) orelse
        (not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blocks, Pmap))) orelse
        ((not (CFs =:= nil orelse CFs =:= [])) andalso
            (not (((not (xa_air_v_op_tag(Rv) =:= var)) orelse maps:is_key(xa_air_v_op_arg1(Rv), Pmap)) andalso
                al_truthy(xa_air_opt_ll_facts_cover_p(CFs, xa_air_opt_ll_arg_facts(RvSub, Vt, Blocks))))))) of
        true -> Fn;
        false ->
            Sfx = xa_air_r2_pick_sfx("_rl", maps:keys(Dset3), nil, Vt, Bi, Seq),
            Vren = xa_air_r2u_build_vren(maps:keys(Dset3), Sfx, #{}),
            LsetN = #{},
            Argk = al_nth(Pidx, Cargs),
            VbNm = xa_air_opt_loop_fresh_blk("_rlb_", "", Seq, Vt, #{}),
            CmpNm = xa_air_opt_loop_fresh_blk("_rlc_", "", Seq, Vt, al_put(#{}, VbNm, true)),
            RslNm = xa_air_opt_loop_fresh_blk("_rls_", "", Seq, Vt, al_put(al_put(#{}, VbNm, true), CmpNm, true)),
            FastNm = xa_air_opt_loop_fresh_blk("rl_fast_", "", Seq, Bi, #{}),
            FchkNm = xa_air_opt_loop_fresh_blk("rl_fchk_", "", Seq, Bi, al_put(#{}, FastNm, true)),
            FtrapNm = xa_air_opt_loop_fresh_blk("rl_ftrap_", "", Seq, Bi, al_put(al_put(#{}, FastNm, true), FchkNm, true)),
            SlowNm = xa_air_opt_loop_fresh_blk(
                "rl_slow_",
                "",
                Seq,
                Bi,
                al_put(al_put(al_put(#{}, FastNm, true), FchkNm, true), FtrapNm, true)
            ),
            ContNm = xa_air_opt_loop_fresh_blk(
                "rl_cont_",
                "",
                Seq,
                Bi,
                al_put(al_put(al_put(al_put(#{}, FastNm, true), FchkNm, true), FtrapNm, true), SlowNm, true)
            ),
            PreIs = lists:reverse(xa_air_opt_gvn_prefix(Iv, 0, Idx, nil)),
            ChkIs = case al_truthy(VbP) of
                true ->
                    [
                        xa_air_mk_inst([[VbNm, "i64"]], "l.val.bits", [Argk], nil, nil, nil),
                        xa_air_mk_inst([[CmpNm, "b1"]], "l.eq", [[var, VbNm], ['imm-i', Kval]], nil, nil, nil)
                    ];
                false -> [xa_air_mk_inst([[CmpNm, "b1"]], "l.eq", [Argk, ['imm-i', Kval]], nil, nil, nil)]
            end,
            NbHead = xa_air_mk_blk(
                Bid,
                xa_air_blk_name(Blk),
                xa_air_blk_params(Blk),
                xa_air_list_to_vec(xa_append_fast(PreIs, ChkIs)),
                xa_air_mk_term("br", [[var, CmpNm], ['blk-ref', FastNm, nil], ['blk-ref', SlowNm, nil]], nil, nil),
                xa_air_blk_attrs(Blk)
            ),
            PostIs = xa_air_r1_vec_slice(Iv, al_wrap((Idx + 1)), Ni, nil),
            CdstP = case al_null(xa_air_inst_facts(Cins)) of
                true -> [xa_air_v_dst_name(Cdst), Rty];
                false -> [xa_air_v_dst_name(Cdst), Rty, xa_air_inst_facts(Cins)]
            end,
            NbCont = xa_air_mk_blk(
                -1,
                ContNm,
                [CdstP],
                PostIs,
                xa_air_blk_term(Blk),
                xa_air_r2u_strip_lh(xa_air_blk_attrs(Blk), nil)
            ),
            Cins2 = xa_air_mk_inst(
                [[RslNm, Rty]],
                xa_air_inst_op(Cins),
                xa_air_inst_args(Cins),
                xa_air_inst_facts(Cins),
                xa_air_inst_src(Cins),
                xa_air_inst_attrs(Cins)
            ),
            NbSlow = xa_air_mk_blk(
                -1,
                SlowNm,
                nil,
                xa_air_list_to_vec([Cins2]),
                xa_air_mk_term("jump", [['blk-ref', ContNm, [[var, RslNm]]]], nil, nil),
                nil
            ),
            RvR = al_car(xa_air_opt_subst_ops(xa_air_r2u_ren_ops([Rv], Vren, LsetN, "", "", Sfx, nil), Pmap, nil)),
            I0R = xa_air_r2rl_sub_insts(
                xa_air_r2u_ren_insts(
                    xa_air_blk_insts(B0),
                    0,
                    al_len(xa_air_blk_insts(B0)),
                    Vren,
                    LsetN,
                    "",
                    "",
                    Sfx,
                    nil
                ),
                Pmap
            ),
            IbR = xa_air_r2rl_sub_insts(
                xa_air_r2u_ren_insts(
                    xa_air_blk_insts(Bbase),
                    0,
                    al_len(xa_air_blk_insts(Bbase)),
                    Vren,
                    LsetN,
                    "",
                    "",
                    Sfx,
                    nil
                ),
                Pmap
            ),
            Extra = case (ChkBid =:= 0) of
                true ->
                    Fi = xa_air_list_to_vec(
                        xa_append_fast(
                            lists:reverse(xa_air_opt_gvn_prefix(I0R, 0, al_len(I0R), nil)),
                            lists:reverse(xa_air_opt_gvn_prefix(IbR, 0, al_len(IbR), nil))
                        )
                    ),
                    NbFast = xa_air_mk_blk(
                        -1,
                        FastNm,
                        nil,
                        Fi,
                        xa_air_mk_term("jump", [['blk-ref', ContNm, [RvR]]], nil, nil),
                        nil
                    ),
                    [NbFast, NbSlow, NbCont];
                false ->
                    IcR = xa_air_r2rl_sub_insts(
                        xa_air_r2u_ren_insts(
                            xa_air_blk_insts(Bchk),
                            0,
                            al_len(xa_air_blk_insts(Bchk)),
                            Vren,
                            LsetN,
                            "",
                            "",
                            Sfx,
                            nil
                        ),
                        Pmap
                    ),
                    C0Op = al_car(xa_air_opt_subst_ops(
    xa_air_r2u_ren_ops(
        [al_nth(0, xa_air_term_args(xa_air_blk_term(B0)))],
        Vren,
        LsetN,
        "",
        "",
        Sfx,
        nil
    ),
    Pmap,
    nil
)),
                    NbFast_1 = xa_air_mk_blk(
                        -1,
                        FastNm,
                        nil,
                        I0R,
                        xa_air_mk_term(
                            "br",
                            case al_truthy(TIsChk) of
                                true -> [C0Op, ['blk-ref', FchkNm, nil], ['blk-ref', FtrapNm, nil]];
                                false -> [C0Op, ['blk-ref', FtrapNm, nil], ['blk-ref', FchkNm, nil]]
                            end,
                            nil,
                            nil
                        ),
                        nil
                    ),
                    FcIs = xa_air_list_to_vec(
                        xa_append_fast(
                            lists:reverse(xa_air_opt_gvn_prefix(IcR, 0, al_len(IcR), nil)),
                            lists:reverse(xa_air_opt_gvn_prefix(IbR, 0, al_len(IbR), nil))
                        )
                    ),
                    NbFchk = xa_air_mk_blk(
                        -1,
                        FchkNm,
                        nil,
                        FcIs,
                        xa_air_mk_term("jump", [['blk-ref', ContNm, [RvR]]], nil, nil),
                        nil
                    ),
                    Btr = al_at(Blocks, TrapBid),
                    TrTm = xa_air_blk_term(Btr),
                    TrIs = xa_air_r2rl_sub_insts(
                        xa_air_r2u_ren_insts(
                            xa_air_blk_insts(Btr),
                            0,
                            al_len(xa_air_blk_insts(Btr)),
                            Vren,
                            LsetN,
                            "",
                            "",
                            Sfx,
                            nil
                        ),
                        Pmap
                    ),
                    TrTm1 = xa_air_mk_term(
                        xa_air_term_op(TrTm),
                        xa_air_opt_subst_ops(
                            xa_air_r2u_ren_ops(xa_air_term_args(TrTm), Vren, LsetN, "", "", Sfx, nil),
                            Pmap,
                            nil
                        ),
                        xa_air_term_src(TrTm),
                        xa_air_term_attrs(TrTm)
                    ),
                    NbFtrap = xa_air_mk_blk(-1, FtrapNm, nil, TrIs, TrTm1, ["cold"]),
                    [NbFast_1, NbFchk, NbFtrap, NbSlow, NbCont]
            end,
            Blks1 = xa_air_r2_apply_edits(Blocks, 0, Nb, al_put(#{}, Bid, NbHead), nil),
            Blks2 = xa_air_opt_l_append_blks(Blks1, 0, Nb, Extra, nil),
            xa_air_opt_rebuild_fn(Fn, Blks2)
    end.

% -spec xa_air_r2rl_sub_insts(list(), any()) -> any().
xa_air_r2rl_sub_insts(Insts, Sm) ->
    xa_air_r2rl_sub_loop(Insts, 0, al_len(Insts), Sm, nil).

% local
% -spec xa_air_r2rl_sub_loop(list(), integer(), integer(), any(), any()) -> any().
xa_air_r2rl_sub_loop(Insts, I, N, Sm, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Insts, I),
            xa_air_r2rl_sub_loop(
                Insts,
                al_wrap((I + 1)),
                N,
                Sm,
                al_cons(xa_air_mk_inst(
                    xa_air_inst_dsts(Ins),
                    xa_air_inst_op(Ins),
                    xa_air_opt_subst_ops(xa_air_inst_args(Ins), Sm, nil),
                    xa_air_inst_facts(Ins),
                    xa_air_inst_src(Ins),
                    xa_air_inst_attrs(Ins)
                ), Acc)
            )
    end.

% local
% -spec xa_air_r2rl_rounds(any(), any(), integer(), integer(), integer()) -> any().
xa_air_r2rl_rounds(Fn, Spec, OrigNb, Seq, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            SkipM = al_put(al_put(al_put(al_put(#{}, 0, true), al_nth(2, Spec), true), al_nth(3, Spec), true), al_nth(4, Spec), true),
            InstTgts = xa_air_dbp_inst_tgts_blks(Blocks, 0, al_len(Blocks), #{}),
            Site = xa_air_r2rl_find_site(
                Blocks,
                1,
                OrigNb,
                al_str(xa_air_fn_name(Fn)),
                xa_list_len(xa_air_fn_params(Fn)),
                SkipM,
                InstTgts
            ),
            case (Site =:= nil orelse Site =:= []) of
                true -> Fn;
                false ->
                    Fn1 = xa_air_r2rl_apply(Fn, Spec, Site, Seq),
                    case (Fn1 =:= Fn) of
                        true -> Fn;
                        false -> xa_air_r2rl_rounds(Fn1, Spec, OrigNb, al_wrap((Seq + 1)), al_wrap((Rem - 1)))
                    end
            end
    end.

xa_air_opt_r2_rec_leaf_fn(Fn) ->
    At = xa_air_fn_attrs(Fn),
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        al_truthy(xa_air_v_has_attr_p(At, "opt-size")) orelse
        al_truthy(xa_air_v_has_attr_p(At, "wproof-body"))) of
        true -> Fn;
        false ->
            Spec = xa_air_r2rl_match_base(Fn),
            case (Spec =:= nil orelse Spec =:= []) of
                true -> Fn;
                false ->
                    F1 = xa_air_r2rl_rounds(Fn, Spec, al_len(xa_air_fn_blocks(Fn)), 0, 3),
                    case (F1 =:= Fn) of
                        true -> Fn;
                        false -> xa_air_opt_l_fn_core(F1)
                    end
            end
    end.

% local
xa_air_r2eq_reach(Wl, Blocks, Blkidx, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Seen;
        false ->
            B = al_car(Wl),
            case maps:is_key(B, Seen) of
                true -> xa_air_r2eq_reach(al_cdr(Wl), Blocks, Blkidx, Seen);
                false ->
                    Tm = xa_air_blk_term(al_at(Blocks, B)),
                    Nx = case (Tm =:= nil orelse Tm =:= []) of
                        true -> nil;
                        false -> xa_air_r2eq_targs(xa_air_term_args(Tm), Blkidx, nil)
                    end,
                    xa_air_r2eq_reach(xa_rev_prepend(Nx, al_cdr(Wl)), Blocks, Blkidx, al_put(Seen, B, true))
            end
    end.

xa_air_r2eq_targs(Ops, Bi, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case (Tg =:= 'blk-ref') of
                true -> Id = maps:get(al_str(xa_air_v_op_arg1(A)), Bi, nil),
                xa_air_r2eq_targs(
                    al_cdr(Ops),
                    Bi,
                    case (Id =:= nil orelse Id =:= []) of
                        true -> Acc;
                        false -> al_cons(Id, Acc)
                    end
                );
                false -> case (Tg =:= 'sw-arm') of
                    true -> Br = al_nth(2, A),
                    Id_1 = case (xa_air_v_op_tag(Br) =:= 'blk-ref') of
                        true -> maps:get(al_str(xa_air_v_op_arg1(Br)), Bi, nil);
                        false -> nil
                    end,
                    xa_air_r2eq_targs(
                        al_cdr(Ops),
                        Bi,
                        case (Id_1 =:= nil orelse Id_1 =:= []) of
                            true -> Acc;
                            false -> al_cons(Id_1, Acc)
                        end
                    );
                    false -> xa_air_r2eq_targs(al_cdr(Ops), Bi, Acc)
                end
            end
    end.

% local
% -spec xa_air_r2eq_has_eq(any(), any(), any(), integer()) -> any().
xa_air_r2eq_has_eq(Bids, Blocks, V, K) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_r2eq_insts_has(
            xa_air_blk_insts(al_at(Blocks, al_car(Bids))),
            0,
            al_len(xa_air_blk_insts(al_at(Blocks, al_car(Bids)))),
            V,
            K
        )) of
            true -> true;
            false -> xa_air_r2eq_has_eq(al_cdr(Bids), Blocks, V, K)
        end
    end.

% local
% -spec xa_air_r2eq_insts_has(list(), integer(), integer(), any(), integer()) -> any().
xa_air_r2eq_insts_has(Insts, I, N, V, K) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            As = xa_air_inst_args(Ins),
            case ((al_str(xa_air_inst_op(Ins)) =:= "l.eq") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, As)) =:= V) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= K)) of
                true -> true;
                false -> xa_air_r2eq_insts_has(Insts, al_wrap((I + 1)), N, V, K)
            end
    end.

% local
% -spec xa_air_r2eq_find_fast_jmp(integer(), any(), any(), any(), integer()) -> any().
xa_air_r2eq_find_fast_jmp(B, Blocks, Blkidx, PredCnt, Fuel) ->
    case (Fuel =< 0) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            case (Top =:= "jump") of
                true -> Jid = maps:get(al_str(xa_air_v_op_arg1(al_car(xa_air_term_args(Tm)))), Blkidx, nil),
                case ((not (Jid =:= nil orelse Jid =:= [])) andalso (not (maps:get(Jid, PredCnt, nil) =:= 1))) of
                    true -> al_cons(B, Jid);
                    false -> nil
                end;
                false -> case (Top =:= "br") of
                    true -> Tas = xa_air_term_args(Tm),
                    T1 = maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Blkidx, nil),
                    F1 = maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Blkidx, nil),
                    case ((not (T1 =:= nil orelse T1 =:= [])) andalso
                        (not (F1 =:= nil orelse F1 =:= [])) andalso
                        al_truthy(xa_air_r2rl_cold_trap_p(al_at(Blocks, F1))) andalso
                        (maps:get(T1, PredCnt, nil) =:= 1)) of
                        true -> xa_air_r2eq_find_fast_jmp(T1, Blocks, Blkidx, PredCnt, al_wrap((Fuel - 1)));
                        false -> case ((not (T1 =:= nil orelse T1 =:= [])) andalso
                            (not (F1 =:= nil orelse F1 =:= [])) andalso
                            al_truthy(xa_air_r2rl_cold_trap_p(al_at(Blocks, T1))) andalso
                            (maps:get(F1, PredCnt, nil) =:= 1)) of
                            true -> xa_air_r2eq_find_fast_jmp(F1, Blocks, Blkidx, PredCnt, al_wrap((Fuel - 1)));
                            false -> nil
                        end
                    end;
                    false -> nil
                end
            end
    end.

% local
% -spec xa_air_r2eq_scan(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r2eq_scan(Blocks, B, Nb, Bi, PredCnt, DefM) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            case ((Tm =:= nil orelse Tm =:= []) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "loop-header"))) of
                true -> xa_air_r2eq_scan(Blocks, al_wrap((B + 1)), Nb, Bi, PredCnt, DefM);
                false ->
                    Tas = xa_air_term_args(Tm),
                    Ci = case ((xa_list_len(Tas) >= 3) andalso (xa_air_v_op_tag(al_nth(0, Tas)) =:= var)) of
                        true -> maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), DefM, nil);
                        false -> nil
                    end,
                    Cas = case ((not (Ci =:= nil orelse Ci =:= [])) andalso (al_str(xa_air_inst_op(Ci)) =:= "l.eq")) of
                        true -> xa_air_inst_args(Ci);
                        false -> nil
                    end,
                    Tid = case ((xa_list_len(Cas) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Cas)))) andalso
                        (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref')) of
                        true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil);
                        false -> nil
                    end,
                    Fj = case ((not (Tid =:= nil orelse Tid =:= [])) andalso (maps:get(Tid, PredCnt, nil) =:= 1)) of
                        true -> xa_air_r2eq_find_fast_jmp(Tid, Blocks, Bi, PredCnt, 3);
                        false -> nil
                    end,
                    case (Fj =:= nil orelse Fj =:= []) of
                        true -> xa_air_r2eq_scan(Blocks, al_wrap((B + 1)), Nb, Bi, PredCnt, DefM);
                        false ->
                            V = xa_air_v_op_arg1(al_nth(0, Cas)),
                            K = xa_air_v_op_arg1(al_nth(1, Cas)),
                            Rset = xa_air_r2eq_reach([al_cdr(Fj)], Blocks, Bi, #{}),
                            Rbids = maps:keys(Rset),
                            case ((xa_list_len(Rbids) =< 12) andalso
                                (not maps:is_key(B, Rset)) andalso
                                (not maps:is_key(al_car(Fj), Rset)) andalso
                                al_truthy(xa_air_r2eq_has_eq(Rbids, Blocks, V, K))) of
                                true -> [al_car(Fj), al_cdr(Fj), V, K, Rset, Rbids];
                                false -> xa_air_r2eq_scan(Blocks, al_wrap((B + 1)), Nb, Bi, PredCnt, DefM)
                            end
                    end
            end
    end.

xa_air_r2eq_dset(Bids, Blocks, Dset, BsetN) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> al_cons(Dset, BsetN);
        false ->
            Blk = al_at(Blocks, al_car(Bids)),
            Iv = xa_air_blk_insts(Blk),
            D1 = xa_air_opt_loop_dset(xa_air_blk_params(Blk), xa_air_opt_loop_dset_insts(Iv, 0, al_len(Iv), Dset)),
            xa_air_r2eq_dset(al_cdr(Bids), Blocks, D1, al_put(BsetN, al_str(xa_air_blk_name(Blk)), true))
    end.

% local
% -spec xa_air_r2eq_clone(any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_r2eq_clone(Bids, Blocks, Vren, BsetN, Sfx, V, K, Acc) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Blocks, al_car(Bids)),
            Bn = (al_str(xa_air_blk_name(Blk)) ++ Sfx),
            Nps = xa_air_r2u_ren_dsts(xa_air_blk_params(Blk), Vren, nil),
            Is0 = xa_air_r2u_ren_insts(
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
            Nis = xa_air_r2rl_sub_insts(Is0, al_put(#{}, V, ['imm-i', K])),
            Tm = xa_air_blk_term(Blk),
            Ntm = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false ->
                    xa_air_mk_term(
                        xa_air_term_op(Tm),
                        xa_air_opt_subst_ops(
                            xa_air_r2u_ren_ops(xa_air_term_args(Tm), Vren, BsetN, "", "", Sfx, nil),
                            al_put(#{}, V, ['imm-i', K]),
                            nil
                        ),
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    )
            end,
            xa_air_r2eq_clone(
                al_cdr(Bids),
                Blocks,
                Vren,
                BsetN,
                Sfx,
                V,
                K,
                al_cons(xa_air_mk_blk(-1, Bn, Nps, Nis, Ntm, xa_air_blk_attrs(Blk)), Acc)
            )
    end.

xa_air_r2eq_no_tgts_p(Ks, InstTgts) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Ks), InstTgts) of
            true -> nil;
            false -> xa_air_r2eq_no_tgts_p(al_cdr(Ks), InstTgts)
        end
    end.

xa_air_opt_r2_split_dom_eq_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    At = xa_air_fn_attrs(Fn),
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        al_truthy(xa_air_v_has_attr_p(At, "opt-size")) orelse
        al_truthy(xa_air_v_has_attr_p(At, "wproof-body")) orelse
        (Nb < 4) orelse
        (Nb > 24) orelse
        al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb))) of
        true -> Fn;
        false ->
            Bi = xa_air_fn_blkidx(Fn),
            Vt = xa_air_fn_valtbl(Fn),
            PredCnt = xa_air_opt_l_dp_pred_counts(Blocks, 0, Nb, Bi, #{}),
            DefM = al_nth(0, xa_air_r1_scan_blks(Blocks, 0, Nb, #{}, #{}, #{}, #{})),
            InstTgts = xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}),
            Hit = xa_air_r2eq_scan(Blocks, 0, Nb, Bi, PredCnt, DefM),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> Fn;
                false ->
                    Fbid = al_nth(0, Hit),
                    Jbid = al_nth(1, Hit),
                    V = al_nth(2, Hit),
                    K = al_nth(3, Hit),
                    Rset = al_nth(4, Hit),
                    Rbids = al_nth(5, Hit),
                    Db = xa_air_r2eq_dset(Rbids, Blocks, #{}, #{}),
                    case ((not (al_str(xa_air_v_val_type(V, Vt)) =:= "i64")) orelse
                        (not al_truthy(xa_air_r2eq_no_tgts_p(maps:keys(al_cdr(Db)), InstTgts))) orelse
                        (not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blocks, al_put(al_car(Db), V, true))))) of
                        true -> Fn;
                        false ->
                            Sfx = xa_air_r2_pick_sfx("_eq", maps:keys(al_car(Db)), maps:keys(al_cdr(Db)), Vt, Bi, 1),
                            Vren = xa_air_r2u_build_vren(maps:keys(al_car(Db)), Sfx, #{}),
                            Clones = xa_air_r2eq_clone(Rbids, Blocks, Vren, al_cdr(Db), Sfx, V, K, nil),
                            Fblk = al_at(Blocks, Fbid),
                            Ftm = xa_air_blk_term(Fblk),
                            Fbref = al_car(xa_air_term_args(Ftm)),
                            Nfblk = xa_air_mk_blk(
                                Fbid,
                                xa_air_blk_name(Fblk),
                                xa_air_blk_params(Fblk),
                                xa_air_blk_insts(Fblk),
                                xa_air_mk_term(
                                    "jump",
                                    [['blk-ref', (al_str(xa_air_v_op_arg1(Fbref)) ++ Sfx), al_nth(2, Fbref)]],
                                    xa_air_term_src(Ftm),
                                    xa_air_term_attrs(Ftm)
                                ),
                                xa_air_blk_attrs(Fblk)
                            ),
                            Blks1 = xa_air_r2_apply_edits(Blocks, 0, Nb, al_put(#{}, Fbid, Nfblk), nil),
                            xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, xa_air_opt_l_append_blks(Blks1, 0, Nb, Clones, nil)))
                    end
            end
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

al_int(X) when is_integer(X) -> X;
al_int(X) when is_float(X) -> trunc(X);
al_int(S) when is_list(S) ->
    case string:to_integer(string:trim(S, leading)) of
        {N, _} when is_integer(N) -> N;
        _ -> 0
    end.

al_f64(X) when is_float(X) -> X;
al_f64(X) when is_integer(X) ->
    try float(X)
    catch
        error:badarg -> case X < 0 of true -> al_neg_inf; false -> al_inf end;
        error:badarith -> case X < 0 of true -> al_neg_inf; false -> al_inf end
    end;
al_f64(S) when is_list(S) ->
    case string:to_float(S) of
        {F, _} when is_float(F) -> F;
        _ -> al_f64(al_int(S))
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

