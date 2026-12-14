% [Alien pure view (erlang) | 231 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_l_cmod_in_str_list_p/2, xa_air_l_cmod_tag_sym_name/1, xa_air_l_cmod_body_expr/1, xa_air_l_parse_uint_loop/4, xa_air_l_parse_uint/1, xa_air_l_strip_opt_pfx/1, xa_air_l_vn_pfx_p/2, xa_air_l_vn_mk/2, xa_air_l_vn_spec/1, xa_air_l_gk_tvec_p/1, xa_air_l_cmod_prim_guard_expr/2, xa_air_l_cmod_struct_guard_nonopt/3, xa_air_l_ty_or_p/1, xa_air_l_ty_opt_p/1, xa_air_l_ty_opt_inner/1, xa_air_l_ty_flatten_loop/3, xa_air_l_ty_flatten/1, xa_air_l_cmod_member_guard_expr/3, xa_air_l_cmod_or_guard_loop/4, xa_air_l_cmod_str_guard_expr/3, xa_air_l_cmod_struct_guard_expr/3, xa_air_l_cmod_wrap_ret_guard/3, xa_air_l_cmod_has_struct_param_p/2, xa_air_l_cmod_rev_param_types/4, xa_air_l_cmod_wrap_param_guards_rev/4, xa_air_l_cmod_guard_reserved_names/0, xa_air_l_cmod_any_reserved_param_p/1, xa_air_l_cmod_guard_fresh_params/3, xa_air_l_cmod_raw_i64_ref_p/3, xa_air_l_cmod_raw_i64_ctor_p/4, xa_air_l_cmod_type_sym_name/2, xa_air_l_cmod_guard_kind_str/1, xa_air_l_cmod_collect_params/5, xa_air_l_cmod_caps_mask/2, xa_air_l_cmod_struct_ret_guard_nonopt/2, xa_air_l_cmod_member_ret_guard/2, xa_air_l_cmod_or_ret_guard_loop/3, xa_air_l_cmod_struct_ret_guard/2, xa_air_l_cmod_guard_ret_type/3, xa_air_l_cmod_build_def/6, xa_air_l_cmod_fbip_slot/3, xa_air_l_cmod_uniq_params/3, xa_air_l_cmod_uniq_params_loop/3, xa_air_l_cmod_param_descs/4, xa_air_l_cmod_raw_struct_params/4, xa_air_l_cmod_scan_defs_loop/8, xa_air_l_cmod_parse_plist/4, xa_air_l_cmod_parse_opts/1, xa_air_l_cw_list_k_p/1, xa_air_l_cw_plist_k_p/1, xa_air_l_cw_num_k_p/1, xa_air_l_cw_st_p/1, xa_air_l_cw_opt_p/1, xa_air_l_cw_st_plain_len/1, xa_air_l_cw_st_base/1, xa_air_l_cw_desc_kind_nonopt/1, xa_air_l_cw_desc_kind/1, xa_air_l_cw_st_sat_p/2, xa_air_l_cw_st_join/2, xa_air_l_cw_vec_k_p/1, xa_air_l_cw_mv_p/1, xa_air_l_cw_k1/1, xa_air_l_cw_nonnil/1, xa_air_l_cw_join_slots/3, xa_air_l_cw_wrap_opt/1, xa_air_l_cw_join_nonopt/2, xa_air_l_cw_join/2, xa_air_l_cw_sat_p/2, xa_air_l_cw_datum_kind/1, xa_air_l_cw_fact_kind/1, xa_air_l_cw_bi_kind/3, xa_air_l_cw_ret_kind/2, xa_air_l_cw_ret_desc_kind/1, xa_air_l_cw_all_symlit_p/1, xa_air_l_cw_ret_kind_rk/2, xa_air_l_cw_ctx_set/3, xa_air_l_cw_escape/2, xa_air_l_cw_note_call/2, xa_air_l_cw_note_call_rk/3, xa_air_l_cw_bind/4, xa_air_l_cw_bind_all/4, xa_air_l_cw_bind_unknown/3, xa_air_l_cw_bind_mv/4, xa_air_l_cw_forget/2, xa_air_l_cw_sym_kind/3, xa_air_l_cw_push_args/3, xa_air_l_cw_push_seq/3, xa_air_l_cw_push_seq_rev/4, xa_air_l_cw_take/3, xa_air_l_cw_drop/2, xa_air_l_cw_pop_join/3, xa_air_l_cw_bi_head/3, xa_air_l_cw_narrow/3, xa_air_l_cw_refine_atom/3, xa_air_l_cw_refine_and/3, xa_air_l_cw_refine/3, xa_air_l_cw_and_scopes/4, xa_air_l_cw_push_scoped_rev/3, xa_air_l_cw_push_or_rev/4, xa_air_l_cw_cond_has_def/3, xa_air_l_cw_push_cond_rev/4, xa_air_l_cw_push_case_rev/3, xa_air_l_cw_case_has_def/1, xa_air_l_cw_lets_step/6, xa_air_l_cw_thread/5, xa_air_l_cw_ev_call/7, xa_air_l_cw_plen/2, xa_air_l_cw_ev_list/5, xa_air_l_cw_ev_form/6, xa_air_l_cw_ev/5, xa_air_l_cw_and_proofs/4, xa_air_l_cw_record/3, xa_air_l_cw_k1_all/2, xa_air_l_cw_bi_dep_p/1, xa_air_l_cw_bi_memo/2, xa_air_l_cw_run/3, xa_air_l_cw_param_env/4, xa_air_l_cw_mark_names/2, xa_air_l_cw_walk_def_sq/3, xa_air_l_cw_scan_defs/4, xa_air_l_cw_setq_sets/2, xa_air_l_cw_strip_defs/2, xa_air_l_cw_infer_defs/4, xa_air_l_cw_bot_kinds/2, xa_air_l_cw_tself_seq/3, xa_air_l_cw_tself_all/2, xa_air_l_cw_tself_cond/3, xa_air_l_cw_tself_case/3, xa_air_l_cw_tself_loop/2, xa_air_l_cw_tself_binds/2, xa_air_l_cw_tself_seq_all/3, xa_air_l_cw_tail_self_p/2, xa_air_l_cw_drop_name/3, xa_air_l_cw_enqueue/3, xa_air_l_cw_fix/6, xa_air_l_cw_replay/2, xa_air_l_cw_scan_logged/6, xa_air_l_cw_none_kinds/2, xa_air_l_cw_hook_name_p/1, xa_air_l_cw_guards/1, xa_air_l_cw_guards_loop/3, xa_air_l_cw_cands/5, xa_air_l_cw_export_set/2, xa_air_l_cw_init_proofs/3, xa_air_l_cw_trues/2, xa_air_l_cw_kind_fact/1, xa_air_l_cw_rewrite_params/6, xa_air_l_cw_st_drops/3, xa_air_l_cw_opt_refine_kind/1, xa_air_l_cw_dropped_kst/4, xa_air_l_cw_rewrap_body/3, xa_air_l_cw_ret_proven_p/3, xa_air_l_cw_first_n/3, xa_air_l_cw_append_kst/2, xa_air_l_cw_rewrite_defs/6, xa_air_l_rcc_body_bad_p/1, xa_air_l_rcc_push_clauses/2, xa_air_l_rcc_tails/3, xa_air_l_rcc_lambdas/2, xa_air_l_rcc_tail_map/4, xa_air_l_rcc_lam_tails/3, xa_air_l_rcc_add_callers/3, xa_air_l_rcc_bad_caller_p/3, xa_air_l_rcc_ret_pass/4, xa_air_l_rcc_ret_fix/3, xa_air_l_rcc_ptys/5, xa_air_l_rcc_any_f64_p/1, xa_air_l_rcc_fp_cap/1, xa_air_l_rcc_cap_ptys/3, xa_air_l_rcc_cap_map/4, xa_air_l_rcc_seed/4, xa_air_l_rcc_head/1, xa_air_l_rcc_f64_op_class/2, xa_air_l_rcc_known_f64_p/3, xa_air_l_rcc_push_body/4, xa_air_l_rcc_push_none/3, xa_air_l_rcc_push_clauses_ctx/5, xa_air_l_rcc_known_f64_tails_p/3, xa_air_l_rcc_cond_tails/2, xa_air_l_rcc_push_f64_args/6, xa_air_l_rcc_push_call_args/4, xa_air_l_rcc_uses_ok_p/6, xa_air_l_rcc_fset_p/3, xa_air_l_rcc_push_set_args/3, xa_air_l_rcc_push_none_ctx/4, xa_air_l_rcc_fpar/3, xa_air_l_rcc_recheck/9, xa_air_l_rcc_param_pass/7, xa_air_l_rcc_param_fix/6, xa_air_l_rcc_fpars/4, xa_air_l_rcc_let_fpar/4, xa_air_l_rcc_let_merge/3, xa_air_l_rcc_let_scan/5, xa_air_l_rcc_let_binds/7, xa_air_l_rcc_push_all/2, xa_air_l_rcc_apply/4, xa_air_l_rcc_union/2, xa_air_l_rcc_name_set/2, xa_air_l_rcc_union_loop/3, xa_air_l_rcc_of/2, xa_air_l_cw_any_retguard_p/2, xa_air_l_cw_apply/3, xa_air_l_sacc_rg_ok_p/1, xa_air_l_sacc_gk_ok_p/1, xa_air_l_sacc_gks_ok_p/1, xa_air_l_sacc_body_slot/3, xa_air_l_sacc_entry/3, xa_air_l_sacc_sigs/3, xa_air_l_sacc_apply/2, xa_air_l_bce_apply/2, xa_air_l_bce_defs/3, xa_air_l_bce_def/2, xa_air_l_bce_classes/2, xa_air_l_bce_link/3, xa_air_l_bce_group_of/2, xa_air_l_bce_drop_groups/4, xa_air_l_bce_group_idx/3, xa_air_l_bce_assoc/2, xa_air_l_bce_params/5, xa_air_l_scan_cmod/3, xa_air_l_loop_opt_apply/2, xa_air_l_loop_opt_defs/3, xa_air_l_cmod_pure_clo_p/2, xa_air_l_lower_mod_cmod_opts/3, xa_air_lower_mod_forms_opts/4, xa_air_lower_mod_forms/3, xa_air_lower_forms/2, xa_air_lower_str/2, xa_air_lower_to_text/2]).

%% Test whether a string appears in a list of strings (used for reserved-name and capability-list checks).
% -spec xa_air_l_cmod_in_str_list_p(string(), xa_air_l_str_list()) -> boolean().
xa_air_l_cmod_in_str_list_p(S, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (S =:= al_car(Xs)) of
            true -> true;
            false -> xa_air_l_cmod_in_str_list_p(S, al_cdr(Xs))
        end
    end.

%% Convert a compiler-module `struct:<name>` type string into its runtime tag symbol name `__struct_<name>`.
% -spec xa_air_l_cmod_tag_sym_name(string()) -> string().
xa_air_l_cmod_tag_sym_name(Pt) ->
    Low = string:lowercase(Pt),
    case ((al_len(Low) >= 7) andalso (al_sub(Low, 0, 7) =:= "struct:")) of
        true -> ("__struct_" ++ al_sub(Low, 7, al_len(Low)));
        false -> ("__struct_" ++ Low)
    end.

%% Collapse a function body expression list into a single expression (wrapping multi-form bodies in `progn`).
% -spec xa_air_l_cmod_body_expr(list()) -> any().
xa_air_l_cmod_body_expr(Body) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Body)) of
            true -> al_car(Body);
            false -> al_cons(progn, Body)
        end
    end.

%% Tail-recursively parse a non-empty unsigned decimal integer string, returning `nil` on invalid characters.
xa_air_l_parse_uint_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true -> xa_air_l_parse_uint_loop(S, al_wrap((I + 1)), N, al_wrap((al_wrap((Acc * 10)) + al_wrap((C - 48)))));
                false -> nil
            end
    end.

%% Parse a non-empty unsigned decimal string into an integer, or `nil` if empty or non-decimal.
xa_air_l_parse_uint(S) ->
    case (is_list(S) andalso (al_len(S) > 0)) of
        true -> xa_air_l_parse_uint_loop(S, 0, al_len(S), 0);
        false -> nil
    end.

%% Strip one or more leading `"opt:"` prefixes from a normalized optional runtime type string.
xa_air_l_strip_opt_pfx(S) ->
    case (is_list(S) andalso (al_len(S) >= 5) andalso (al_sub(S, 0, 4) =:= "opt:")) of
        true -> xa_air_l_strip_opt_pfx(al_sub(S, 4, al_len(S)));
        false -> S
    end.

%% True when string `s` starts with prefix `p` and carries at least one byte after it.
xa_air_l_vn_pfx_p(S, P) ->
    ((al_len(S) > al_len(P)) andalso (al_sub(S, 0, al_len(P)) =:= P)).

%% Pair a length-indexed descriptor's AIR kind with the fixed length parsed from its `<N>` suffix, or nil
%% when the suffix is not a decimal count.
xa_air_l_vn_mk(Kind, Ns) ->
    case al_truthy(xa_vecn_sym_suffix_p(Ns)) of
        true -> [Kind];
        false ->
            N = xa_air_l_parse_uint(Ns),
            case (N =:= nil orelse N =:= []) of
                true -> nil;
                false -> al_cons(Kind, N)
            end
    end.

%% Split a Wave-T9B length-indexed vector descriptor (`"vecn:4"`, `"f64vn:16"`, `"i64vn:15"`, `"f32vn:8"`,
%% `"i32vn:4"`, `"u8vn:16"`) into `(air-kind . N)`; nil for every other normalized type code. `"vecn:<N>"` is a
%% plain boxed vector (subtag 104) of exactly `N` elements, exactly the shape `"tup:<N>"` already describes.
xa_air_l_vn_spec(Pt) ->
    case (not is_list(Pt)) of
        true -> nil;
        false -> case al_truthy(xa_air_l_vn_pfx_p(Pt, "vecn:")) of
            true -> xa_air_l_vn_mk("vec", al_sub(Pt, 5, al_len(Pt)));
            false -> case al_truthy(xa_air_l_vn_pfx_p(Pt, "f64vn:")) of
                true -> xa_air_l_vn_mk("f64-vec", al_sub(Pt, 6, al_len(Pt)));
                false -> case al_truthy(xa_air_l_vn_pfx_p(Pt, "i64vn:")) of
                    true -> xa_air_l_vn_mk("i64-vec", al_sub(Pt, 6, al_len(Pt)));
                    false -> case al_truthy(xa_air_l_vn_pfx_p(Pt, "f32vn:")) of
                        true -> xa_air_l_vn_mk("f32-vec", al_sub(Pt, 6, al_len(Pt)));
                        false -> case al_truthy(xa_air_l_vn_pfx_p(Pt, "i32vn:")) of
                            true -> xa_air_l_vn_mk("i32-vec", al_sub(Pt, 6, al_len(Pt)));
                            false -> case al_truthy(xa_air_l_vn_pfx_p(Pt, "u8vn:")) of
                                true -> xa_air_l_vn_mk("u8-vec", al_sub(Pt, 5, al_len(Pt)));
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% True for a typed (non plain-vector) length-indexed guard descriptor `(tvec <air-kind> N)`.
xa_air_l_gk_tvec_p(Gk) ->
    ((is_list(Gk) andalso Gk =/= []) andalso (al_car(Gk) =:= tvec)).

%% Synthesize an inline primitive predicate expression for the inner type of an `"opt:<inner>"` guard.
xa_air_l_cmod_prim_guard_expr(VarSym, Pt) ->
    case (Pt =:= "i64") of
        true -> ['__xa_fixp', VarSym];
        false -> case ((Pt =:= "int") orelse (Pt =:= "integer")) of
            true -> ['and', ['__xa_b_numberp', VarSym], ['__xa_b_not', ['__xa_b_f64p', VarSym]]];
            false -> case ((Pt =:= "num") orelse (Pt =:= "number")) of
                true -> ['or', ['__xa_b_numberp', VarSym], ['__xa_b_f64p', VarSym]];
                false -> case (Pt =:= "f64") of
                    true -> ['__xa_b_f64p', VarSym];
                    false -> case (Pt =:= "str") of
                        true -> ['__xa_b_stringp', VarSym];
                        false -> case (Pt =:= "sym") of
                            true -> ['__xa_b_symbolp', VarSym];
                            false -> case al_truthy(xa_sym_lit_p(Pt)) of
                                true -> xa_sym_guard_ast(VarSym, xa_sym_lit_name(Pt));
                                false -> case (Pt =:= "pair") of
                                    true -> ['__xa_b_pairp', VarSym];
                                    false -> case (Pt =:= "list") of
                                        true -> ['or', ['__xa_b_null', VarSym], ['__xa_b_pairp', VarSym]];
                                        false -> case (Pt =:= "fn") of
                                            true -> ['__xa_b_functionp', VarSym];
                                            false -> case (Pt =:= "vec") of
                                                true -> ['__xa_b_vecp', VarSym];
                                                false -> case (Pt =:= "map") of
                                                    true -> ['__xa_b_mapp', VarSym];
                                                    false -> case (Pt =:= "slice") of
                                                        true -> ['__xa_b_slicep', VarSym];
                                                        false -> case (Pt =:= "strbuf") of
                                                            true -> ['__xa_b_strbufp', VarSym];
                                                            false -> case (Pt =:= "ext-bytes") of
                                                                true -> ['__xa_b_ext-bytes-p', VarSym];
                                                                false -> case (Pt =:= "mut-bytes") of
                                                                    true -> ['__xa_b_mut-bytes-p', VarSym];
                                                                    false -> case (Pt =:= "pid") of
                                                                        true -> ['__xa_b_pidp', VarSym];
                                                                        false -> case (Pt =:= "future") of
                                                                            true -> ['__xa_b_futurep', VarSym];
                                                                            false -> case (Pt =:= "i64-vec") of
                                                                                true -> ['__xa_b_i64-vecp', VarSym];
                                                                                false -> case (Pt =:= "f64-vec") of
                                                                                    true -> ['__xa_b_f64-vecp', VarSym];
                                                                                    false -> case (Pt =:= "f32-vec") of
                                                                                        true -> ['__xa_b_f32-vecp', VarSym];
                                                                                        false -> case (Pt =:= "i32-vec") of
                                                                                            true -> ['__xa_b_i32-vecp', VarSym];
                                                                                            false -> case (Pt =:= "u8-vec") of
                                                                                                true -> ['__xa_b_u8-vecp', VarSym];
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
    end.

%% Synthesize a source-level runtime guard expression for non-optional complex types (`pvec`, `tup:<N>`,
%% the Wave-T9B length-indexed vector descriptors, boxed/raw structs, and ADTs). `future` and `strbuf` use
%% scalar `h.check`, preserving the entry binding's ownership facts.
xa_air_l_cmod_struct_guard_nonopt(VarSym, Pt, Cmod) ->
    case (not is_list(Pt)) of
        true -> nil;
        false -> case al_truthy(xa_typ_rec_code_p(Pt)) of
            true -> xa_rec_pred_call(VarSym, Pt, Cmod);
            false -> case al_truthy(xa_sym_lit_p(Pt)) of
                true -> xa_sym_guard_ast(VarSym, xa_sym_lit_name(Pt));
                false -> case (not al_null(xa_air_l_vn_spec(Pt))) of
                    true -> Sp = xa_air_l_vn_spec(Pt),
                    case (al_car(Sp) =:= "vec") of
                        true -> xa_vecn_guard_and_len(['__xa_plain_vec_p', VarSym], ['__xa_b_vec-len', VarSym], al_cdr(Sp));
                        false ->
                            xa_vecn_guard_and_len(
                                xa_air_l_cmod_prim_guard_expr(VarSym, al_car(Sp)),
                                ['__xa_b_len', VarSym],
                                al_cdr(Sp)
                            )
                    end;
                    false -> case ((al_len(Pt) >= 5) andalso (al_sub(Pt, 0, 4) =:= "tup:")) of
                        true -> N = xa_air_l_parse_uint(al_sub(Pt, 4, al_len(Pt))),
                        case (N =:= nil orelse N =:= []) of
                            true -> nil;
                            false -> ['and', ['__xa_plain_vec_p', VarSym], ['__xa_b_fx=', ['__xa_b_vec-len', VarSym], N]]
                        end;
                        false -> case (Pt =:= "pvec") of
                            true -> [
                                'and',
                                ['__xa_plain_vec_p', VarSym],
                                ['__xa_b_fx=', ['__xa_b_vec-len', VarSym], 5],
                                ['__xa_b_eq', ['__xa_b_vec-ref', VarSym, 0], [quote, '__pvec']],
                                [
                                    'let',
                                    [
                                        ['__air_pcnt', ['__xa_b_vec-ref', VarSym, 1]],
                                        ['__air_pshf', ['__xa_b_vec-ref', VarSym, 2]],
                                        ['__air_proot', ['__xa_b_vec-ref', VarSym, 3]],
                                        ['__air_ptail', ['__xa_b_vec-ref', VarSym, 4]]
                                    ],
                                    [
                                        'and',
                                        ['__xa_fixp', '__air_pcnt'],
                                        ['__xa_b_fx>=', '__air_pcnt', 0],
                                        ['__xa_b_fx<=', '__air_pcnt', 1152921504606846975],
                                        ['__xa_fixp', '__air_pshf'],
                                        ['__xa_b_fx>=', '__air_pshf', 5],
                                        ['__xa_b_fx<=', '__air_pshf', 60],
                                        [
                                            'if',
                                            ['__xa_b_fx=', '__air_pshf', 60],
                                            true,
                                            ['__xa_b_fx=', ['__xa_b_fxand', ['__xa_b_fxshr', 37191016277640224, '__air_pshf'], 1], 1]
                                        ],
                                        ['__xa_b_vecp', '__air_ptail'],
                                        ['__xa_b_fx=', ['__xa_b_vec-len', '__air_ptail'], 32],
                                        [
                                            'or',
                                            ['__xa_b_null', '__air_proot'],
                                            ['and', ['__xa_b_vecp', '__air_proot'], ['__xa_b_fx=', ['__xa_b_vec-len', '__air_proot'], 32]]
                                        ]
                                    ]
                                ]
                            ];
                            false -> Nf = xa_typ_struct_nf(Pt, Cmod),
                            case is_number(Nf) of
                                true -> Tsym = al_sym(xa_air_l_cmod_tag_sym_name(Pt)),
                                case (al_truthy(xa_typ_struct_all_f64_p(Pt, Cmod)) andalso (Nf >= 1)) of
                                    true -> ['__xa_raw_f64_struct_p', VarSym, Nf, [quote, Tsym]];
                                    false -> case (al_truthy(xa_typ_struct_all_i64_p(Pt, Cmod)) andalso (Nf >= 1)) of
                                        true -> ['__xa_raw_i64_struct_p', VarSym, Nf, [quote, Tsym]];
                                        false -> [
                                            'and',
                                            ['__xa_plain_vec_p', VarSym],
                                            ['__xa_b_fx=', ['__xa_b_vec-len', VarSym], (Nf + 1)],
                                            ['__xa_b_eq', ['__xa_b_vec-ref', VarSym, 0], [quote, Tsym]]
                                        ]
                                    end
                                end;
                                false -> case ((not al_null(xa_typ_data_rec(Pt, Cmod))) orelse
                                    ((al_len(Pt) >= 4) andalso (al_sub(Pt, 0, 4) =:= "adt:"))) of
                                    true -> Dpt = case ((al_len(Pt) >= 4) andalso (al_sub(Pt, 0, 4) =:= "adt:")) of
                                        true -> ("data:" ++ al_sub(Pt, 4, al_len(Pt)));
                                        false -> Pt
                                    end,
                                    Drec = xa_typ_data_rec(Dpt, Cmod),
                                    case (Drec =:= nil orelse Drec =:= []) of
                                        true -> nil;
                                        false ->
                                            Base = al_car(Drec),
                                            Nvars = xa_list_len(al_nth(1, Drec)),
                                            [
                                                'and',
                                                ['__xa_plain_vec_p', VarSym],
                                                ['__xa_b_fx>=', ['__xa_b_vec-len', VarSym], 1],
                                                [
                                                    'let',
                                                    [['__air_tag', ['__xa_b_vec-ref', VarSym, 0]]],
                                                    [
                                                        'or',
                                                        [
                                                            'and',
                                                            ['__xa_fixp', '__air_tag'],
                                                            ['__xa_b_fx>=', '__air_tag', Base],
                                                            ['__xa_b_fx<', '__air_tag', (Base + Nvars)]
                                                        ],
                                                        [
                                                            'and',
                                                            ['__xa_b_numberp', '__air_tag'],
                                                            ['__xa_b_>=', '__air_tag', Base],
                                                            ['__xa_b_<', '__air_tag', (Base + Nvars)]
                                                        ]
                                                    ]
                                                ]
                                            ]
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

%% True for a normalized union type `(cons 'or members)`: a value satisfying any member satisfies the union.
xa_air_l_ty_or_p(Pt) ->
    ((is_list(Pt) andalso Pt =/= []) andalso (al_car(Pt) =:= 'or')).

%% True for a normalized nullable type `(cons 'opt inner)`.
xa_air_l_ty_opt_p(Pt) ->
    ((is_list(Pt) andalso Pt =/= []) andalso (al_car(Pt) =:= opt)).

%% Inner type of a normalized nullable type, accepting both the dotted `(cons 'opt inner)` spelling and the
%% `(list 'opt inner)` one.
xa_air_l_ty_opt_inner(Pt) ->
    D = al_cdr(Pt),
    case (not (is_list(D) andalso D =/= [])) of
        true -> D;
        false -> case ((al_car(D) =:= 'or') orelse (al_car(D) =:= opt)) of
            true -> D;
            false -> case al_null(al_cdr(D)) of
                true -> al_car(D);
                false -> D
            end
        end
    end.

%% Worklist flattening of a normalized union or nullable type into `(nullable . member-types)`: nested
%% `(or ...)` members collapse into one list and every `(opt ...)` or `"opt:<inner>"` member contributes a
%% single `nil` short-circuit, so one guard chain covers the whole type.
xa_air_l_ty_flatten_loop(Stk, Nullable, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(Nullable, lists:reverse(Acc));
        false -> case al_truthy(xa_air_l_ty_or_p(al_car(Stk))) of
            true -> Ms = al_cdr(al_car(Stk)),
            case al_truthy(xa_air_proper_list_p(Ms)) of
                true -> xa_air_l_ty_flatten_loop(xa_append_fast(Ms, al_cdr(Stk)), Nullable, Acc);
                false -> xa_air_l_ty_flatten_loop(al_cdr(Stk), Nullable, al_cons(0, Acc))
            end;
            false -> case al_truthy(xa_air_l_ty_opt_p(al_car(Stk))) of
                true -> xa_air_l_ty_flatten_loop(al_cons(xa_air_l_ty_opt_inner(al_car(Stk)), al_cdr(Stk)), true, Acc);
                false -> case (is_list(al_car(Stk)) andalso
                    (al_len(al_car(Stk)) >= 5) andalso
                    (al_sub(al_car(Stk), 0, 4) =:= "opt:")) of
                    true -> xa_air_l_ty_flatten_loop(al_cons(xa_air_l_strip_opt_pfx(al_car(Stk)), al_cdr(Stk)), true, Acc);
                    false -> xa_air_l_ty_flatten_loop(al_cdr(Stk), Nullable, al_cons(al_car(Stk), Acc))
                end
            end
        end
    end.

%% Flatten a normalized union or nullable type into `(nullable . member-types)`.
xa_air_l_ty_flatten(Pt) ->
    xa_air_l_ty_flatten_loop([Pt], nil, nil).

%% Source-level guard expression for one flattened union member: `1` is a fixnum, a primitive type its own
%% predicate (a `!T` unique annotation guards as its base type), and anything else its struct, ADT, `pvec` or
%% tuple shape check (nil when it has no guard).
xa_air_l_cmod_member_guard_expr(VarSym, M, Cmod) ->
    case (M =:= 1) of
        true -> ['__xa_fixp', VarSym];
        false -> case (not is_list(M)) of
            true -> nil;
            false -> B = case ((al_len(M) > 1) andalso (al_at(M, 0) =:= 33)) of
                true -> al_sub(M, 1, al_len(M));
                false -> M
            end,
            case xa_air_l_cmod_prim_guard_expr(VarSym, B) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_l_cmod_struct_guard_nonopt(VarSym, B, Cmod)
            end
        end
    end.

%% Guard expressions of all union members in order, or nil as soon as one member has no synthesizable guard:
%% an unguardable member makes the union unconstrained, so no guard may be emitted for it at all.
xa_air_l_cmod_or_guard_loop(VarSym, Ms, Cmod, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            G = xa_air_l_cmod_member_guard_expr(VarSym, al_car(Ms), Cmod),
            case (G =:= nil orelse G =:= []) of
                true -> nil;
                false -> xa_air_l_cmod_or_guard_loop(VarSym, al_cdr(Ms), Cmod, al_cons(G, Acc))
            end
    end.

%% Synthesize a source-level runtime guard expression for a normalized string type code (`opt:<inner>`,
%% `tup:<N>`, `pvec`, struct or ADT).
xa_air_l_cmod_str_guard_expr(VarSym, Pt, Cmod) ->
    case ((al_len(Pt) >= 5) andalso (al_sub(Pt, 0, 4) =:= "opt:")) of
        true ->
            Inner = xa_air_l_strip_opt_pfx(Pt),
            Ig = case xa_air_l_cmod_prim_guard_expr(VarSym, Inner) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_l_cmod_struct_guard_nonopt(VarSym, Inner, Cmod)
            end,
            case (Ig =:= nil orelse Ig =:= []) of
                true -> nil;
                false -> ['or', ['__xa_b_null', VarSym], Ig]
            end;
        false -> xa_air_l_cmod_struct_guard_nonopt(VarSym, Pt, Cmod)
    end.

%% Synthesize a source-level runtime guard expression validating a struct, ADT, `pvec`, `future`,
%% `tup:<N>`, `opt:<inner>`, `(or ...)` union, or `(opt ...)` nullable value.
xa_air_l_cmod_struct_guard_expr(VarSym, Pt, Cmod) ->
    case is_list(Pt) of
        true -> xa_air_l_cmod_str_guard_expr(VarSym, Pt, Cmod);
        false -> case (al_truthy(xa_air_l_ty_or_p(Pt)) orelse al_truthy(xa_air_l_ty_opt_p(Pt))) of
            true -> Fl = xa_air_l_ty_flatten(Pt),
            Gs = xa_air_l_cmod_or_guard_loop(VarSym, al_cdr(Fl), Cmod, nil),
            case (Gs =:= nil orelse Gs =:= []) of
                true -> nil;
                false -> case al_null(al_car(Fl)) of
                    true -> case al_null(al_cdr(Gs)) of
                        true -> al_car(Gs);
                        false -> al_cons('or', Gs)
                    end;
                    false -> ['or' | al_cons(['__xa_b_null', VarSym], Gs)]
                end
            end;
            false -> nil
        end
    end.

%% Wrap a compiler-module function body in a `let` checking its struct/ADT return guard before returning.
xa_air_l_cmod_wrap_ret_guard(Body, Rtype, Cmod) ->
    G = xa_air_l_cmod_struct_guard_expr('__air_ret', Rtype, Cmod),
    case (G =:= nil orelse G =:= []) of
        true -> Body;
        false ->
            [
                [
                    'let',
                    [['__air_ret', xa_air_l_cmod_body_expr(Body)]],
                    ['if', G, '__air_ret', ['__xa_b_error', "Runtime type error\n"]]
                ]
            ]
    end.

%% Check whether any parameter in a compiler-module function signature requires a synthesized struct/ADT/union
%% runtime guard.
xa_air_l_cmod_has_struct_param_p(Ptypes, Cmod) ->
    case (Ptypes =:= nil orelse Ptypes =:= []) of
        true -> nil;
        false ->
            Pt = al_car(Ptypes),
            case (not al_null(xa_air_l_cmod_struct_guard_expr(p, Pt, Cmod))) of
                true -> true;
                false -> xa_air_l_cmod_has_struct_param_p(al_cdr(Ptypes), Cmod)
            end
    end.

%% Zip parameter symbols with their declared types in reverse order for inside-out guard wrapping.
% -spec xa_air_l_cmod_rev_param_types(list(), list(), list(), list()) -> {list(), list()}.
xa_air_l_cmod_rev_param_types(Params, Ptypes, Pacc, Tacc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> al_cons(Pacc, Tacc);
        false ->
            Pt = case (is_list(Ptypes) andalso Ptypes =/= []) of
                true -> al_car(Ptypes);
                false -> 0
            end,
            Npt = case (is_list(Ptypes) andalso Ptypes =/= []) of
                true -> al_cdr(Ptypes);
                false -> nil
            end,
            xa_air_l_cmod_rev_param_types(al_cdr(Params), Npt, al_cons(al_car(Params), Pacc), al_cons(Pt, Tacc))
    end.

%% Wrap a function body in nested `if` runtime struct/ADT parameter guards preserving left-to-right check order.
% -spec xa_air_l_cmod_wrap_param_guards_rev(list(), list(), list(), any()) -> list().
xa_air_l_cmod_wrap_param_guards_rev(Rparams, Rptypes, Body, Cmod) ->
    case ((Rparams =:= nil orelse Rparams =:= []) orelse (Rptypes =:= nil orelse Rptypes =:= [])) of
        true -> Body;
        false ->
            P = al_car(Rparams),
            Pt = al_car(Rptypes),
            G0 = xa_rec_param_guard_refine(P, Pt, xa_air_l_cmod_struct_guard_expr(P, Pt, Cmod)),
            G = xa_vecn_join_guard(G0, xa_vecn_param_len_guard(P, Pt, al_cdr(Rparams), al_cdr(Rptypes))),
            Nbody = case (G =:= nil orelse G =:= []) of
                true -> Body;
                false -> [['if', G, xa_air_l_cmod_body_expr(Body), ['__xa_b_error', "Runtime type error\n"]]]
            end,
            xa_air_l_cmod_wrap_param_guards_rev(al_cdr(Rparams), al_cdr(Rptypes), Nbody, Cmod)
    end.

%% The struct/ADT and linear-length guards are emitted as source calls to pure `__xa_b_*` aliases and special forms
%% (and bind `__air_ret`/`__air_tag`). A user parameter with one of these names would capture them, so such params
%% are alpha-renamed first; the self-tail guard bypass (`xa-air-l-s1-pure-p`) also reads this list as the pure set.
% -spec xa_air_l_cmod_guard_reserved_names() -> xa_air_l_str_list().
xa_air_l_cmod_guard_reserved_names() ->
    [
        "__xa_b_vecp",
        "__xa_b_vec-len",
        "__xa_b_vec-ref",
        "__xa_b_eq",
        "__xa_b_fx=",
        "__xa_b_fx>=",
        "__xa_b_fx<=",
        "__xa_b_fx<",
        "__xa_fixp",
        "__xa_b_numberp",
        "__xa_b_>=",
        "__xa_b_<",
        "__xa_b_<=",
        "__xa_b_fxand",
        "__xa_b_fxshr",
        "__xa_b_null",
        "__xa_b_f64p",
        "__xa_b_stringp",
        "__xa_b_symbolp",
        "__xa_b_pairp",
        "__xa_b_not",
        "__xa_b_=",
        "__xa_b_+",
        "__xa_b_*",
        "__xa_b_fx-",
        "__xa_b_fxmod",
        "__xa_b_fx/",
        "__xa_b_functionp",
        "__xa_b_mapp",
        "__xa_b_slicep",
        "__xa_b_strbufp",
        "__xa_b_ext-bytes-p",
        "__xa_b_mut-bytes-p",
        "__xa_b_pidp",
        "__xa_b_futurep",
        "__xa_b_i64-vecp",
        "__xa_b_f64-vecp",
        "__xa_b_f32-vecp",
        "__xa_b_i32-vecp",
        "__xa_b_u8-vecp",
        "__xa_b_len",
        "__xa_b_map-has",
        "__xa_b_map-get",
        "__xa_b_map-len",
        "__xa_b_fx+",
        "__xa_b_error",
        "and",
        "or",
        "if",
        "let",
        "quote",
        "__air_ret",
        "__air_tag",
        "__air_rv",
        "__air_pcnt",
        "__air_pshf",
        "__air_proot",
        "__air_ptail",
        "__xa_plain_vec_p",
        "__xa_raw_f64_struct_p",
        "__xa_raw_i64_struct_p"
    ].

%% Check whether any parameter name collides with the builtins/temporaries referenced by synthesized
%% struct/ADT guards.
% -spec xa_air_l_cmod_any_reserved_param_p(list()) -> boolean().
xa_air_l_cmod_any_reserved_param_p(Params) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> nil;
        false -> case (is_atom(al_car(Params)) andalso
            al_truthy(xa_air_l_cmod_in_str_list_p(al_str(al_car(Params)), xa_air_l_cmod_guard_reserved_names()))) of
            true -> true;
            false -> xa_air_l_cmod_any_reserved_param_p(al_cdr(Params))
        end
    end.

%% Generate fresh `__xa_gp<idx>` alpha-renamed parameter symbols so guard expressions cannot be shadowed
%% by user parameters.
% -spec xa_air_l_cmod_guard_fresh_params(list(), integer(), xa_air_l_sym_list()) -> xa_air_l_sym_list().
xa_air_l_cmod_guard_fresh_params(Params, Idx, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_l_cmod_guard_fresh_params(
                al_cdr(Params),
                (Idx + 1),
                al_cons(al_sym(("__xa_gp" ++ al_str(Idx))), Acc)
            )
    end.

%% Recognize a genuine pre-`-O2` generated `__xa_raw_i64_ref` field accessor (whose i64 result can be a bignum,
%% skipping a fixnum-only return guard).
% -spec xa_air_l_cmod_raw_i64_ref_p(string(), list(), any()) -> boolean().
xa_air_l_cmod_raw_i64_ref_p(Fname, Body, Cmod) ->
    Tt = xa_cmod_typtbl(Cmod),
    St = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    xa_typ_stypes_has_ri64_ref_p(Fname, Body, St).

%% Recognize a genuine pre-`-O2` generated raw-i64-struct constructor or single-field `vec-set` updater whose `i64`
%% parameters accept bignums within 64-bit range.
% -spec xa_air_l_cmod_raw_i64_ctor_p(string(), any(), any(), any()) -> any().
xa_air_l_cmod_raw_i64_ctor_p(Fname, Rtype, Body, Cmod) ->
    case al_null(xa_typ_struct_all_i64_p(Rtype, Cmod)) of
        true -> nil;
        false ->
            Tt = xa_cmod_typtbl(Cmod),
            St = case (Tt =:= nil orelse Tt =:= []) of
                true -> nil;
                false -> al_car(al_cdr(Tt))
            end,
            xa_typ_stypes_has_ri64_ctor_p(Fname, Body, St)
    end.

%% Map a compiler-module type code (`1` -> `i64`, primitive type string) to a scalar AIR guard name,
%% excluding `any`/`bool`/struct/ADT/`pvec`/`tup:`/`opt:`/length-indexed types (`future` uses scalar `h.check`).
xa_air_l_cmod_type_sym_name(Tc, Allowbig) ->
    case (al_truthy(Allowbig) andalso (Tc =:= 1)) of
        true -> nil;
        false -> case ((Tc =:= nil orelse Tc =:= []) orelse (Tc =:= 0) orelse (Tc =:= "bool") orelse (Tc =:= "pvec")) of
            true -> nil;
            false -> case (Tc =:= 1) of
                true -> "i64";
                false -> case (not al_null(xa_air_l_vn_spec(Tc))) of
                    true -> nil;
                    false -> case al_truthy(xa_sym_lit_p(Tc)) of
                        true -> nil;
                        false -> case is_list(Tc) of
                            true -> case (((al_len(Tc) >= 7) andalso (al_sub(Tc, 0, 7) =:= "struct:")) orelse
                                al_truthy(xa_typ_rec_code_p(Tc)) orelse
                                ((al_len(Tc) >= 4) andalso (al_sub(Tc, 0, 4) =:= "adt:")) orelse
                                ((al_len(Tc) >= 5) andalso (al_sub(Tc, 0, 4) =:= "tup:")) orelse
                                ((al_len(Tc) >= 5) andalso (al_sub(Tc, 0, 4) =:= "opt:"))) of
                                true -> nil;
                                false -> Tc
                            end;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Map a type string (stripping any leading `!`) to its canonical AIR guard kind.
xa_air_l_cmod_guard_kind_str(S) ->
    case ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33)) of
        true -> xa_air_l_guard_kind_sym(al_sub(S, 1, al_len(S)));
        false -> xa_air_l_guard_kind_sym(S)
    end.

%% Validate compiler-module function parameters and pair each name with its scalar AIR guard kind.
xa_air_l_cmod_collect_params(Ps, Ptypes, Allowbig, Seen, RawsRev) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> xa_air_ok(al_cons(lists:reverse(RawsRev), Seen));
        false ->
            P = al_car(Ps),
            case (not is_atom(P)) of
                true -> xa_air_err("air-lower: malformed parameter");
                false ->
                    Nm = xa_air_l_var_sym_str(P),
                    case (Nm =:= nil orelse Nm =:= []) of
                        true -> xa_air_err("air-lower: invalid parameter name");
                        false -> case al_truthy(xa_sb_has_p(Nm, Seen)) of
                            true -> xa_air_err(("air-lower: duplicate parameter " ++ Nm));
                            false -> Pt = case (is_list(Ptypes) andalso Ptypes =/= []) of
                                true -> al_car(Ptypes);
                                false -> 0
                            end,
                            Npt = case (is_list(Ptypes) andalso Ptypes =/= []) of
                                true -> al_cdr(Ptypes);
                                false -> nil
                            end,
                            Ts = xa_air_l_cmod_type_sym_name(Pt, Allowbig),
                            Gk = case (Ts =:= nil orelse Ts =:= []) of
                                true -> nil;
                                false -> xa_air_l_cmod_guard_kind_str(Ts)
                            end,
                            xa_air_l_cmod_collect_params(
                                al_cdr(Ps),
                                Npt,
                                Allowbig,
                                xa_sb_put(Nm, true, Seen),
                                al_cons(al_cons(Nm, Gk), RawsRev)
                            )
                        end
                    end
            end
    end.

%% Convert a compiler-module function's list of declared capability strings into an AIR capability bitmask.
xa_air_l_cmod_caps_mask(Dcaps, Mask) ->
    case (Dcaps =:= nil orelse Dcaps =:= []) of
        true -> xa_air_ok(Mask);
        false ->
            Raw = al_car(Dcaps),
            Low = string:lowercase(Raw),
            Bit = xa_air_cap_bit(Low),
            case (Low =:= "pure") of
                true -> xa_air_err("air-lower: !pure is removed; functions are pure by default");
                false -> case (Bit =:= 0) of
                    true -> xa_air_err(("air-lower: unknown capability !" ++ Raw));
                    false -> xa_air_l_cmod_caps_mask(al_cdr(Dcaps), (Mask bor Bit))
                end
            end
    end.

%% Build a non-optional structured return-guard descriptor for structs, `pvec`, `future`, `tup:<N>`, the
%% Wave-T9B length-indexed vector descriptors, or ADTs.
xa_air_l_cmod_struct_ret_guard_nonopt(Pt, Cmod) ->
    case (not is_list(Pt)) of
        true -> nil;
        false -> case al_truthy(xa_sym_lit_p(Pt)) of
            true -> [symlit, xa_sym_lit_name(Pt)];
            false -> case al_truthy(xa_typ_rec_code_p(Pt)) of
                true -> [rec, xa_rec_code_canon(Pt), xa_rec_pred_name(Pt, Cmod)];
                false -> case (Pt =:= "pvec") of
                    true -> [pvec];
                    false -> case (Pt =:= "future") of
                        true -> "future";
                        false -> case (not al_null(xa_air_l_vn_spec(Pt))) of
                            true -> Sp = xa_air_l_vn_spec(Pt),
                            case (al_car(Sp) =:= "vec") of
                                true -> [tup, al_cdr(Sp)];
                                false -> case al_null(al_cdr(Sp)) of
                                    true -> xa_air_l_cmod_guard_kind_str(al_car(Sp));
                                    false -> [tvec, al_car(Sp), al_cdr(Sp)]
                                end
                            end;
                            false -> case ((al_len(Pt) >= 5) andalso (al_sub(Pt, 0, 4) =:= "tup:")) of
                                true -> N = xa_air_l_parse_uint(al_sub(Pt, 4, al_len(Pt))),
                                case (N =:= nil orelse N =:= []) of
                                    true -> nil;
                                    false -> [tup, N]
                                end;
                                false -> Nf = xa_typ_struct_nf(Pt, Cmod),
                                case is_number(Nf) of
                                    true -> Tsym = xa_air_l_cmod_tag_sym_name(Pt),
                                    case (al_truthy(xa_typ_struct_all_f64_p(Pt, Cmod)) andalso (Nf >= 1)) of
                                        true -> ['raw-f64-struct', Nf, Tsym];
                                        false -> case (al_truthy(xa_typ_struct_all_i64_p(Pt, Cmod)) andalso (Nf >= 1)) of
                                            true -> ['raw-i64-struct', Nf, Tsym];
                                            false -> [struct, Nf, Tsym]
                                        end
                                    end;
                                    false -> case ((not al_null(xa_typ_data_rec(Pt, Cmod))) orelse
                                        ((al_len(Pt) >= 4) andalso (al_sub(Pt, 0, 4) =:= "adt:"))) of
                                        true -> Dpt = case ((al_len(Pt) >= 4) andalso (al_sub(Pt, 0, 4) =:= "adt:")) of
                                            true -> ("data:" ++ al_sub(Pt, 4, al_len(Pt)));
                                            false -> Pt
                                        end,
                                        Drec = xa_typ_data_rec(Dpt, Cmod),
                                        case (Drec =:= nil orelse Drec =:= []) of
                                            true -> nil;
                                            false -> [adt, al_car(Drec), xa_list_len(al_nth(1, Drec))]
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
    end.

%% Structured guard descriptor for one flattened union member: a scalar AIR kind name, or the composite
%% descriptor of a struct, ADT, `pvec` or tuple member (nil when the member has no runtime guard).
xa_air_l_cmod_member_ret_guard(M, Cmod) ->
    case (M =:= 1) of
        true -> "fix";
        false -> case (not is_list(M)) of
            true -> nil;
            false -> case xa_air_l_cmod_struct_ret_guard_nonopt(M, Cmod) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_l_cmod_guard_kind_str(M)
            end
        end
    end.

%% Member descriptors of a union in order, or nil as soon as one member has no guard (which leaves the union
%% unconstrained, so no guard may be emitted for it).
xa_air_l_cmod_or_ret_guard_loop(Ms, Cmod, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = xa_air_l_cmod_member_ret_guard(al_car(Ms), Cmod),
            case (D =:= nil orelse D =:= []) of
                true -> nil;
                false -> xa_air_l_cmod_or_ret_guard_loop(al_cdr(Ms), Cmod, al_cons(D, Acc))
            end
    end.

%% Build a structured return-guard descriptor for a struct, `pvec`, `future`, `tup:<N>`, `opt:<inner>`, ADT,
%% `(or ...)` union, or `(opt ...)` nullable return type.
xa_air_l_cmod_struct_ret_guard(Pt, Cmod) ->
    case (al_truthy(xa_air_l_ty_or_p(Pt)) orelse al_truthy(xa_air_l_ty_opt_p(Pt))) of
        true -> Fl = xa_air_l_ty_flatten(Pt),
        Ds = xa_air_l_cmod_or_ret_guard_loop(al_cdr(Fl), Cmod, nil),
        case (Ds =:= nil orelse Ds =:= []) of
            true -> nil;
            false -> case al_null(al_car(Fl)) of
                true -> case al_null(al_cdr(Ds)) of
                    true -> al_car(Ds);
                    false -> al_cons('or', Ds)
                end;
                false -> [
                    opt,
                    case al_null(al_cdr(Ds)) of
                        true -> al_car(Ds);
                        false -> al_cons('or', Ds)
                    end
                ]
            end
        end;
        false -> case (not is_list(Pt)) of
            true -> nil;
            false -> case ((al_len(Pt) >= 5) andalso (al_sub(Pt, 0, 4) =:= "opt:")) of
                true -> Inner = xa_air_l_strip_opt_pfx(Pt),
                Ig = case xa_air_l_cmod_struct_ret_guard_nonopt(Inner, Cmod) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xa_air_l_guard_kind_sym(Inner)
                end,
                case (Ig =:= nil orelse Ig =:= []) of
                    true -> nil;
                    false -> [opt, Ig]
                end;
                false -> xa_air_l_cmod_struct_ret_guard_nonopt(Pt, Cmod)
            end
        end
    end.

%% Return type a definition's runtime return guard checks. An unannotated definition's type is only inferred, and
%% the checker infers a singleton symbol type (or a closed union of them) for a body returning symbol literals; its
%% guard widens to plain `sym` (`(? sym)` when nullable), the guard such a body got before Wave-T12, so a tail call
%% to a differently typed callee keeps its constant-space `rt_tail_guard` form. A declared return keeps its exact type.
xa_air_l_cmod_guard_ret_type(Fname, Rtype, Cmod) ->
    case (not al_null(xa_cmod_declared_retcnt(Fname, Cmod))) of
        true -> Rtype;
        false -> case al_truthy(xa_sym_lit_p(Rtype)) of
            true -> "sym";
            false -> case al_truthy(xa_typ_rec_code_p(Rtype)) of
                true -> "map";
                false -> case (is_list(Rtype) andalso (al_len(Rtype) >= 8) andalso (al_sub(Rtype, 0, 8) =:= "opt:rec:")) of
                    true -> "opt:map";
                    false -> case (al_truthy(xa_air_l_ty_or_p(Rtype)) orelse
                        al_truthy(xa_air_l_ty_opt_p(Rtype)) orelse
                        (is_list(Rtype) andalso (al_len(Rtype) >= 5) andalso (al_sub(Rtype, 0, 4) =:= "opt:"))) of
                        true -> Fl = xa_air_l_ty_flatten(Rtype),
                        case (not al_truthy(xa_sym_all_lit_p(al_cdr(Fl)))) of
                            true -> Rtype;
                            false -> case al_truthy(al_car(Fl)) of
                                true -> "opt:sym";
                                false -> "sym"
                            end
                        end;
                        false -> Rtype
                    end
                end
            end
        end
    end.

%% Convert one compiled-module (`cmod`) function record into an AIR-lowerable def record with struct/ADT
%% guards, tracing, and caps.
xa_air_l_cmod_build_def(Fname, Frec, Cmod, Ftypes, Fncaps, Tfn) ->
    case (Fname =:= "xa-std-lparen") of
        true -> xa_air_ok(["xa-std-lparen", nil, 1, 0, [xa_std_lparen()], nil, nil, nil, nil, nil]);
        false -> case (Fname =:= "xa-std-rparen") of
            true -> xa_air_ok(["xa-std-rparen", nil, 1, 0, [xa_std_rparen()], nil, nil, nil, nil, nil]);
            false -> Oparams0 = al_nth(2, Frec),
            Body0 = al_nth(3, Frec),
            Obody1 = case (Body0 =:= nil orelse Body0 =:= []) of
                true -> [nil];
                false -> Body0
            end,
            Fthit = case (Ftypes =:= nil orelse Ftypes =:= []) of
                true -> nil;
                false -> xa_sb_get(Fname, Ftypes)
            end,
            Ptypes = case (Fthit =:= nil orelse Fthit =:= []) of
                true -> nil;
                false -> al_car(al_cdr(Fthit))
            end,
            Rtype = case (Fthit =:= nil orelse Fthit =:= []) of
                true -> 0;
                false -> xa_air_l_cmod_guard_ret_type(Fname, al_cdr(al_cdr(Fthit)), Cmod)
            end,
            Sguard = xa_air_l_cmod_struct_ret_guard(Rtype, Cmod),
            Symret = case (Sguard =:= nil orelse Sguard =:= []) of
                true -> xa_air_l_cmod_struct_guard_expr('__air_ret', Rtype, Cmod);
                false -> nil
            end,
            GuardP = case (not (Symret =:= nil orelse Symret =:= [])) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_l_cmod_has_struct_param_p(Ptypes, Cmod)
            end,
            RenameP = case al_truthy(GuardP) of true -> xa_air_l_cmod_any_reserved_param_p(Oparams0); false -> nil end,
            Params0 = case al_truthy(RenameP) of
                true -> xa_air_l_cmod_guard_fresh_params(Oparams0, 0, nil);
                false -> Oparams0
            end,
            Body1 = case al_truthy(RenameP) of
                true -> [['let' | al_cons(xa_trace_param_bnds(Oparams0, Params0, nil), Obody1)]];
                false -> Obody1
            end,
            TracedP = case (not (Tfn =:= nil orelse Tfn =:= [])) of
                true ->
                    xa_trace_matches_p(Tfn, Fname);
                false -> nil
            end,
            Tr = case al_truthy(TracedP) of
                true -> xa_maybe_trace_fn(Fname, Params0, Body1, Cmod);
                false -> al_cons(Params0, Body1)
            end,
            UseParams = al_car(Tr),
            Body3 = al_cdr(Tr),
            Body3r = xa_vecn_wrap_ret_guards(Body3, Rtype, Symret, UseParams, Ptypes, Cmod),
            Body4 = case (not al_truthy(GuardP)) of
                true -> Body3r;
                false ->
                    Rp = xa_air_l_cmod_rev_param_types(UseParams, Ptypes, nil, nil),
                    xa_vlin_wrap_param_guards(al_car(Rp), al_cdr(Rp), Body3r, Cmod, Rtype)
            end,
            Body = xa_air_l_strip_contracts(Body4),
            Allowbig = xa_air_l_cmod_raw_i64_ctor_p(Fname, Rtype, Obody1, Cmod),
            Pr = xa_air_l_cmod_collect_params(UseParams, Ptypes, Allowbig, #{}, nil),
            case al_truthy(xa_air_err_p(Pr)) of
                true -> Pr;
                false -> case (xa_list_len(UseParams) > 1030) of
                    true -> xa_air_err(("air-lower: Too many function parameters (max 1030) in " ++ Fname));
                    false -> case (Body =:= nil orelse Body =:= []) of
                        true -> xa_air_err(("air-lower: empty body in " ++ Fname));
                        false -> Chit = case (Fncaps =:= nil orelse Fncaps =:= []) of
                            true -> nil;
                            false -> xa_sb_get(Fname, Fncaps)
                        end,
                        Cspec = case ((Chit =:= nil orelse Chit =:= []) orelse al_null(al_cdr(Chit))) of
                            true -> nil;
                            false -> al_cdr(Chit)
                        end,
                        Dcaps0 = case (Cspec =:= nil orelse Cspec =:= []) of
                            true -> nil;
                            false -> al_car(Cspec)
                        end,
                        NeedIo = case (not (Tfn =:= nil orelse Tfn =:= [])) of
                            true ->
                                case TracedP of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        (not al_truthy(xa_trace_std_helper_p(Fname)))
                                end;
                            false -> nil
                        end,
                        Dcaps = case (al_truthy(NeedIo) andalso al_null(xa_air_l_cmod_in_str_list_p("io", Dcaps0))) of
                            true -> al_cons("io", Dcaps0);
                            false -> Dcaps0
                        end,
                        Cr = case (Dcaps =:= nil orelse Dcaps =:= []) of
                            true -> xa_air_ok(0);
                            false -> xa_air_l_cmod_caps_mask(Dcaps, 0)
                        end,
                        case al_truthy(xa_air_err_p(Cr)) of
                            true -> Cr;
                            false ->
                                Pinfo = xa_air_l_finalize_params_loop(al_car(al_cdr(Pr)), al_cdr(al_cdr(Pr)), 0, nil, nil, nil),
                                RsymStr = case (not (Sguard =:= nil orelse Sguard =:= [])) of
                                    true -> nil;
                                    false -> case ((Rtype =:= 1) andalso al_truthy(xa_air_l_cmod_raw_i64_ref_p(Fname, Obody1, Cmod))) of
                                        true -> nil;
                                        false -> case (((Rtype =:= 0) orelse
                                                (Rtype =:= "bool") orelse
                                                al_truthy(xa_air_l_ty_or_p(Rtype)) orelse
                                                al_truthy(xa_air_l_ty_opt_p(Rtype))) andalso
                                            (xa_cmod_declared_retcnt(Fname, Cmod) =:= 1)) of
                                            true -> "any";
                                            false -> xa_air_l_cmod_type_sym_name(Rtype, nil)
                                        end
                                    end
                                end,
                                HasRet = ((not (Sguard =:= nil orelse Sguard =:= [])) orelse
                                    (not (RsymStr =:= nil orelse RsymStr =:= []))),
                                Rgk = case (not (Sguard =:= nil orelse Sguard =:= [])) of
                                    true -> Sguard;
                                    false -> case al_truthy(HasRet) of
                                        true -> xa_air_l_cmod_guard_kind_str(RsymStr);
                                        false -> nil
                                    end
                                end,
                                Rguards = case (Rgk =:= nil orelse Rgk =:= []) of
                                    true -> nil;
                                    false -> [Rgk]
                                end,
                                FbipPn = xa_air_l_cmod_fbip_slot(Fname, al_nth(2, Pinfo), Cmod),
                                Kst = xa_append_fast(
                                    case al_truthy(GuardP) of
                                        true -> xa_air_l_cmod_raw_struct_params(UseParams, Ptypes, Cmod, nil);
                                        false -> nil
                                    end,
                                    xa_air_l_cmod_uniq_params(Fname, UseParams, Cmod)
                                ),
                                Sgi = case (al_truthy(GuardP) andalso (not al_truthy(TracedP))) of
                                    true -> [Body3r, UseParams, Ptypes, xa_air_l_cmod_param_descs(UseParams, Ptypes, Cmod, nil), Rtype];
                                    false -> nil
                                end,
                                xa_air_ok(
                                    xa_dws_def_with_info(
                                        [
                                            Fname,
                                            al_nth(0, Pinfo),
                                            1,
                                            al_cdr(Cr),
                                            Body,
                                            nil,
                                            al_nth(1, Pinfo),
                                            Rguards,
                                            HasRet,
                                            al_nth(2, Pinfo),
                                            FbipPn,
                                            Kst,
                                            Sgi
                                        ],
                                        Fname,
                                        Cmod
                                    )
                                )
                        end
                    end
                end
            end
        end
    end.

%% FBIP def slot `(rlin-names mlin-names [uret-tbl])`: the `-O2` linear-ownership parameter names, plus the module's
%% uniqueness table when any definition declares a `!T` signature, so a `!T`-returning call result updates in place.
xa_air_l_cmod_fbip_slot(Fname, Pnames, Cmod) ->
    Pn = case al_truthy(xa_cmod_o2_p(Cmod)) of
        true -> xa_air_l_cmod_fbip_pnames_loop(Fname, Pnames, Cmod, nil, nil);
        false -> nil
    end,
    Ut = xa_cmod_utbl(Cmod),
    Uret = case ((not (Ut =:= nil orelse Ut =:= [])) andalso al_truthy(xa_sb_has_p(" ?has_uniq", Ut))) of
        true -> Ut;
        false -> nil
    end,
    case (Uret =:= nil orelse Uret =:= []) of
        true -> Pn;
        false -> case (Pn =:= nil orelse Pn =:= []) of
            true -> [nil, nil, Uret];
            false -> [al_nth(0, Pn), al_nth(1, Pn), Uret]
        end
    end.

%% Unique (`!T`) parameters `(pname uniq base)` of a definition from the uniqueness table (whose checker guarantees
%% affine use), for in-place updates (`xa-air-l-fbip-upd-lbl`).
xa_air_l_cmod_uniq_params(Fname, Params, Cmod) ->
    Uhit = xa_uq_utbl_get(Fname, xa_cmod_utbl(Cmod)),
    case ((Uhit =:= nil orelse Uhit =:= []) orelse (not al_pairp(al_cdr(Uhit)))) of
        true -> nil;
        false -> xa_air_l_cmod_uniq_params_loop(Params, al_car(al_cdr(Uhit)), nil)
    end.

%% Zip parameter names with their unique container kinds.
xa_air_l_cmod_uniq_params_loop(Params, Puniqs, Acc) ->
    case ((Params =:= nil orelse Params =:= []) orelse (not (is_list(Puniqs) andalso Puniqs =/= []))) of
        true -> lists:reverse(Acc);
        false ->
            Pn = case is_atom(al_car(Params)) of
                true -> al_str(al_car(Params));
                false -> al_car(Params)
            end,
            xa_air_l_cmod_uniq_params_loop(
                al_cdr(Params),
                al_cdr(Puniqs),
                case (is_list(Pn) andalso is_list(al_car(Puniqs))) of
                    true -> al_cons([Pn, uniq, al_car(Puniqs)], Acc);
                    false -> Acc
                end
            )
    end.

%% Struct guard descriptor (`xa-air-l-cmod-struct-ret-guard`) of each parameter's type, nil for the unguarded ones.
xa_air_l_cmod_param_descs(Params, Ptypes, Cmod, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_l_cmod_param_descs(
                al_cdr(Params),
                case (is_list(Ptypes) andalso Ptypes =/= []) of
                    true -> al_cdr(Ptypes);
                    false -> nil
                end,
                Cmod,
                al_cons(case (is_list(Ptypes) andalso Ptypes =/= []) of
                    true -> xa_air_l_cmod_struct_ret_guard(al_car(Ptypes), Cmod);
                    false -> nil
                end, Acc)
            )
    end.

%% Struct parameters of a definition whose struct guard wraps the whole body: raw f64/i64 ones `(pname sub nf)`, whose
%% fields can be read unchecked inside it (see `xa-air-l-known-raw-struct-nf`), and boxed ones `(pname 'st (nf . tag))`,
%% whose -O2 inlined accessor calls skip the shape test (see `xa-air-l-sacc-proven-p`).
xa_air_l_cmod_raw_struct_params(Params, Ptypes, Cmod, Acc) ->
    case ((Params =:= nil orelse Params =:= []) orelse (not (is_list(Ptypes) andalso Ptypes =/= []))) of
        true -> lists:reverse(Acc);
        false ->
            D = xa_air_l_cmod_struct_ret_guard(al_car(Ptypes), Cmod),
            Pn = case is_atom(al_car(Params)) of
                true -> al_str(al_car(Params));
                false -> al_car(Params)
            end,
            xa_air_l_cmod_raw_struct_params(
                al_cdr(Params),
                al_cdr(Ptypes),
                Cmod,
                case (not ((is_list(D) andalso D =/= []) andalso is_list(Pn))) of
                    true -> Acc;
                    false -> case (al_car(D) =:= 'raw-f64-struct') of
                        true -> al_cons([Pn, 120, al_nth(1, D)], Acc);
                        false -> case (al_car(D) =:= 'raw-i64-struct') of
                            true -> al_cons([Pn, 152, al_nth(1, D)], Acc);
                            false -> case (al_car(D) =:= struct) of
                                true -> al_cons([Pn, st, al_cons(al_nth(1, D), al_nth(2, D))], Acc);
                                false -> Acc
                            end
                        end
                    end
                end
            )
    end.

%% Iterate over a compiler module's ordered function names to build normalized AIR def records and
%% signature entries.
xa_air_l_cmod_scan_defs_loop(Names, Funs, Cmod, Ftypes, Fncaps, Tfn, FnSigs, DefsRev) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> xa_air_ok(al_cons(FnSigs, DefsRev));
        false ->
            Fname = al_car(Names),
            Fhit = xa_sb_get(Fname, Funs),
            case (Fhit =:= nil orelse Fhit =:= []) of
                true -> xa_air_l_cmod_scan_defs_loop(al_cdr(Names), Funs, Cmod, Ftypes, Fncaps, Tfn, FnSigs, DefsRev);
                false -> case al_truthy(xa_sb_has_p(Fname, FnSigs)) of
                    true -> xa_air_err(("air-lower: duplicate function " ++ Fname));
                    false -> Dr = xa_air_l_cmod_build_def(Fname, al_cdr(Fhit), Cmod, Ftypes, Fncaps, Tfn),
                    case al_truthy(xa_air_err_p(Dr)) of
                        true -> Dr;
                        false ->
                            D = al_cdr(Dr),
                            Nsigs = xa_sb_put(Fname, [xa_list_len(al_nth(1, D)), al_nth(2, D), al_nth(3, D), al_nth(7, D), nil], FnSigs),
                            xa_air_l_cmod_scan_defs_loop(
                                al_cdr(Names),
                                Funs,
                                Cmod,
                                Ftypes,
                                Fncaps,
                                Tfn,
                                Nsigs,
                                al_cons(D, DefsRev)
                            )
                    end
                end
            end
    end.

%% Parse keyword-style `cmod` lowering options (`mod-name`, `pure-clo`, `ext-sigs`) from a property list.
xa_air_l_cmod_parse_plist(Xs, Mn, Pc, Es) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> [Mn, Pc, Es];
        false ->
            K = string:lowercase(al_str(al_car(Xs))),
            V = al_car(al_cdr(Xs)),
            case ((K =:= "mod-name") orelse (K =:= ":mod-name")) of
                true -> xa_air_l_cmod_parse_plist(
                    al_cdr(al_cdr(Xs)),
                    case is_list(V) of
                        true -> V;
                        false -> Mn
                    end,
                    Pc,
                    Es
                );
                false -> case ((K =:= "pure-clo") orelse
                    (K =:= ":pure-clo") orelse
                    (K =:= "pure-clo-verified") orelse
                    (K =:= ":pure-clo-verified")) of
                    true -> xa_air_l_cmod_parse_plist(al_cdr(al_cdr(Xs)), Mn, V, Es);
                    false -> case ((K =:= "ext-sigs") orelse (K =:= ":ext-sigs")) of
                        true -> xa_air_l_cmod_parse_plist(al_cdr(al_cdr(Xs)), Mn, Pc, V);
                        false -> xa_air_l_cmod_parse_plist(al_cdr(al_cdr(Xs)), Mn, Pc, Es)
                    end
                end
            end
    end.

%% Normalize flexible `cmod` lowering options (nil, bool, map, plist, or positional list) into `(mod-name
%% pure-clo ext-sigs)`.
xa_air_l_cmod_parse_opts(Opts) ->
    case (Opts =:= nil orelse Opts =:= []) of
        true -> ["module", nil, nil];
        false -> case (Opts =:= true) of
            true -> ["module", true, nil];
            false -> case is_map(Opts) of
                true -> Mn = maps:get("mod-name", Opts, nil),
                [
                    case is_list(Mn) of
                        true -> Mn;
                        false -> "module"
                    end,
                    maps:get("pure-clo", Opts, nil),
                    maps:get("ext-sigs", Opts, nil)
                ];
                false -> case (is_list(Opts) andalso Opts =/= []) of
                    true -> case is_atom(al_car(Opts)) of
                        true -> xa_air_l_cmod_parse_plist(Opts, "module", nil, nil);
                        false ->
                            Mn_1 = al_nth(0, Opts),
                            [
                                case is_list(Mn_1) of
                                    true -> Mn_1;
                                    false -> "module"
                                end,
                                case al_pairp(al_cdr(Opts)) of
                                    true -> al_nth(1, Opts);
                                    false -> nil
                                end,
                                case (al_pairp(al_cdr(Opts)) andalso al_pairp(al_cdr(al_cdr(Opts)))) of
                                    true -> al_nth(2, Opts);
                                    false -> nil
                                end
                            ]
                    end;
                    false -> ["module", (not (Opts =:= nil orelse Opts =:= [])), nil]
                end
            end
        end
    end.

%% True for the kinds a `list` guard accepts (`pair`, `nil`, or the `list` union itself).
xa_air_l_cw_list_k_p(K) ->
    ((K =:= "pair") orelse
        (K =:= "nil") orelse
        (K =:= "list") orelse
        (K =:= "plist") orelse
        (K =:= "ppair")).

xa_air_l_cw_plist_k_p(K) ->
    ((K =:= "nil") orelse (K =:= "plist") orelse (K =:= "ppair")).

%% True for the kinds a `number` guard accepts (fixnum, bigint, int union, boxed `f64`, or the `number` union itself).
xa_air_l_cw_num_k_p(K) ->
    ((K =:= "fix") orelse
        (K =:= "bigint") orelse
        (K =:= "int") orelse
        (K =:= "f64") orelse
        (K =:= "number")).

%% True for a struct/tuple kind: `(S . desc)` for a value passing guard descriptor `desc` (`(raw-f64-struct nf tag)`,
%% `(raw-i64-struct nf tag)`, `(struct nf tag)`, `(adt base nvars)`, `(pvec)`, or `(tup n)`), or `(R lo hi [len])`
%% for a plain vector whose slot 0 is a fixnum ADT tag in `[lo, hi]` with optional exact length `len`.
xa_air_l_cw_st_p(K) ->
    ((is_list(K) andalso K =/= []) andalso ((al_car(K) =:= s) orelse (al_car(K) =:= r))).

%% True for an optional nullable kind `(O . inner)`.
xa_air_l_cw_opt_p(K) ->
    ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= o)).

%% Exact plain boxed vector (subtag 104) length of a struct/tuple kind, or nil when unknown or raw-struct.
xa_air_l_cw_st_plain_len(K) ->
    case (not al_truthy(xa_air_l_cw_st_p(K))) of
        true -> nil;
        false -> case (al_car(K) =:= s) of
            true -> T1 = al_nth(1, K),
            case (T1 =:= tup) of
                true -> al_nth(2, K);
                false -> case (T1 =:= struct) of
                    true -> al_wrap((al_nth(2, K) + 1));
                    false -> case (T1 =:= pvec) of
                        true -> 5;
                        false -> nil
                    end
                end
            end;
            false -> case (xa_list_len(K) > 3) of
                true -> al_nth(3, K);
                false -> nil
            end
        end
    end.

%% AIR kind every value of struct/tuple kind `k` has: raw structs and length-indexed typed vectors keep their
%% own subtag kind, the others are plain vectors.
xa_air_l_cw_st_base(K) ->
    case ((al_car(K) =:= m) orelse (al_car(K) =:= l)) of
        true -> "map";
        false -> case ((al_car(K) =:= s) andalso (al_nth(1, K) =:= 'raw-f64-struct')) of
            true -> "raw-f64-struct";
            false -> case ((al_car(K) =:= s) andalso (al_nth(1, K) =:= 'raw-i64-struct')) of
                true -> "raw-i64-struct";
                false -> case ((al_car(K) =:= s) andalso (al_nth(1, K) =:= tvec)) of
                    true -> al_nth(2, K);
                    false -> "vec"
                end
            end
        end
    end.

%% Closed-world kind of a non-optional structured guard descriptor (`struct`, `raw-*`, `adt`, `pvec`, `tup`,
%% `tvec`), else `'none`. A `(or ...)` union admits values of several kinds at once, so it is deliberately
%% unknown here: no caller may read one concrete kind out of it, and no guard of it is ever proven redundant.
xa_air_l_cw_desc_kind_nonopt(D) ->
    case is_list(D) of
        true -> D;
        false -> case al_truthy(xa_air_l_gk_or_p(D)) of
            true -> none;
            false -> case al_truthy(xa_air_l_gk_rec_p(D)) of
                true -> [m, al_nth(1, D)];
                false -> case ((is_list(D) andalso D =/= []) andalso
                    ((al_car(D) =:= 'raw-f64-struct') orelse
                        (al_car(D) =:= 'raw-i64-struct') orelse
                        (al_car(D) =:= struct) orelse
                        (al_car(D) =:= adt) orelse
                        (al_car(D) =:= pvec) orelse
                        (al_car(D) =:= tup) orelse
                        (al_car(D) =:= tvec))) of
                    true -> al_cons(s, D);
                    false -> none
                end
            end
        end
    end.

%% Closed-world kind of a structured guard descriptor (`struct`, `raw-*`, `adt`, `pvec`, `tup`, `tvec`, `opt`),
%% else `'none`.
xa_air_l_cw_desc_kind(D) ->
    case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= opt)) of
        true ->
            Ik = xa_air_l_cw_desc_kind_nonopt(xa_air_l_gk_opt_inner(D)),
            case ((Ik =:= none) orelse (Ik =:= "nil")) of
                true -> none;
                false -> al_cons(o, Ik)
            end;
        false -> xa_air_l_cw_desc_kind_nonopt(D)
    end.

%% True when every value of struct/tuple kind `k` passes the guard of struct/tuple kind `g`: equal kinds, an ADT tag
%% range inside `[base, base + nvars)`, or a plain-vec kind with exact length matching `(S tup n)`.
xa_air_l_cw_st_sat_p(K, G) ->
    case (K =:= G) of
        true -> true;
        false -> case ((is_list(K) andalso K =/= []) andalso
            (al_car(K) =:= r) andalso
            (al_car(G) =:= s) andalso
            (al_nth(1, G) =:= adt)) of
            true -> ((al_nth(1, K) >= al_nth(2, G)) andalso (al_nth(2, K) < (al_nth(2, G) + al_nth(3, G))));
            false -> case ((al_car(G) =:= s) andalso (al_nth(1, G) =:= tup)) of
                true -> Kl = xa_air_l_cw_st_plain_len(K),
                (is_number(Kl) andalso (Kl =:= al_nth(2, G)));
                false -> nil
            end
        end
    end.

%% Join of two struct/tuple kinds: equal kind, hull of two ADT tag ranges (preserving equal length), ADT guard covering
%% a range, common exact plain-vec length `(S tup n)`, else join of their AIR kinds.
xa_air_l_cw_st_join(A, B) ->
    case (A =:= B) of
        true -> A;
        false -> case ((al_car(A) =:= r) andalso (al_car(B) =:= r)) of
            true -> La = xa_air_l_cw_st_plain_len(A),
            Lb = xa_air_l_cw_st_plain_len(B),
            Lo = case (al_nth(1, A) < al_nth(1, B)) of
                true -> al_nth(1, A);
                false -> al_nth(1, B)
            end,
            Hi = case (al_nth(2, A) > al_nth(2, B)) of
                true -> al_nth(2, A);
                false -> al_nth(2, B)
            end,
            case (is_number(La) andalso (La =:= Lb)) of
                true -> [r, Lo, Hi, La];
                false -> [r, Lo, Hi]
            end;
            false -> case ((al_car(A) =:= r) andalso (al_car(B) =:= s) andalso al_truthy(xa_air_l_cw_st_sat_p(A, B))) of
                true -> B;
                false -> case ((al_car(B) =:= r) andalso (al_car(A) =:= s) andalso al_truthy(xa_air_l_cw_st_sat_p(B, A))) of
                    true -> A;
                    false -> La_1 = xa_air_l_cw_st_plain_len(A),
                    Lb_1 = xa_air_l_cw_st_plain_len(B),
                    case (is_number(La_1) andalso (La_1 =:= Lb_1)) of
                        true -> [s, tup, La_1];
                        false -> xa_air_l_cw_join(xa_air_l_cw_st_base(A), xa_air_l_cw_st_base(B))
                    end
                end
            end
        end
    end.

%% True for the members of the AIR `vec` family a `vec` guard accepts (plain vectors, raw f64/i64 structs and the
%% struct kinds). A length-indexed typed vector (`(S tvec "f64-vec" N)`) is NOT one: `f64-vec` .. `u8-vec` carry
%% their own header subtags and fail a plain `vec` check.
xa_air_l_cw_vec_k_p(K) ->
    case (K =:= "vec") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (K =:= "raw-f64-struct") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (K =:= "raw-i64-struct") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case al_truthy(xa_air_l_cw_st_p(K)) of
                                true ->
                                    (not ((al_car(K) =:= s) andalso (al_nth(1, K) =:= tvec)));
                                false -> nil
                            end
                    end
            end
    end.

%% True for a multiple-value kind `(mv k0 k1 ...)`.
xa_air_l_cw_mv_p(K) ->
    ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= mv)).

%% Single-value view of a kind: slot 0 of a multiple-value kind (`nil` for zero values), else the kind itself.
xa_air_l_cw_k1(K) ->
    case (not al_truthy(xa_air_l_cw_mv_p(K))) of
        true -> K;
        false -> case al_pairp(al_cdr(K)) of
            true -> al_nth(1, K);
            false -> "nil"
        end
    end.

%% Non-nil projection of a single-value kind (used for short-circuiting non-final `or` operands).
xa_air_l_cw_nonnil(K) ->
    K1 = xa_air_l_cw_k1(K),
    case (K1 =:= "nil") of
        true -> bot;
        false -> case al_truthy(xa_air_l_cw_opt_p(K1)) of
            true -> al_cdr(K1);
            false -> case (K1 =:= "list") of
                true -> "pair";
                false -> case (K1 =:= "plist") of
                    true -> "ppair";
                    false -> K1
                end
            end
        end
    end.

%% Slotwise join of two multiple-value slot lists; a slot only one side has becomes `'none` (it may be padded).
xa_air_l_cw_join_slots(As, Bs, Acc) ->
    case ((As =:= nil orelse As =:= []) andalso (Bs =:= nil orelse Bs =:= [])) of
        true -> al_cons(mv, lists:reverse(Acc));
        false -> case ((As =:= nil orelse As =:= []) orelse (Bs =:= nil orelse Bs =:= [])) of
            true -> xa_air_l_cw_join_slots(
                case (is_list(As) andalso As =/= []) of
                    true -> al_cdr(As);
                    false -> nil
                end,
                case (is_list(Bs) andalso Bs =/= []) of
                    true -> al_cdr(Bs);
                    false -> nil
                end,
                al_cons(none, Acc)
            );
            false -> xa_air_l_cw_join_slots(
                al_cdr(As),
                al_cdr(Bs),
                al_cons(xa_air_l_cw_join(al_car(As), al_car(Bs)), Acc)
            )
        end
    end.

%% Wrap a non-nil joined kind into `(O . j)` unless it is already unknown, multi-value, `nil`, or `list`.
xa_air_l_cw_wrap_opt(J) ->
    case ((J =:= none) orelse al_truthy(xa_air_l_cw_mv_p(J))) of
        true -> none;
        false -> case (J =:= bot) of
            true -> "nil";
            false -> case ((J =:= "nil") orelse
                (J =:= "list") orelse
                (J =:= "plist") orelse
                al_truthy(xa_air_l_cw_opt_p(J))) of
                true -> J;
                false -> case (J =:= "ppair") of
                    true -> "plist";
                    false -> case (J =:= "pair") of
                        true -> "list";
                        false -> al_cons(o, J)
                    end
                end
            end
        end
    end.

%% Least upper bound of two non-optional, non-nil, single-value closed-world kinds.
xa_air_l_cw_join_nonopt(A, B) ->
    case (A =:= bot) of
        true -> B;
        false -> case (B =:= bot) of
            true -> A;
            false -> case ((A =:= none) orelse (B =:= none)) of
                true -> none;
                false -> case (A =:= B) of
                    true -> A;
                    false -> case (al_truthy(xa_rec_cw_k_p(A)) orelse al_truthy(xa_rec_cw_k_p(B))) of
                        true -> xa_rec_cw_join_any(A, B);
                        false -> case (al_truthy(xa_air_l_cw_st_p(A)) andalso al_truthy(xa_air_l_cw_st_p(B))) of
                            true -> xa_air_l_cw_st_join(A, B);
                            false -> case al_truthy(xa_air_l_cw_st_p(A)) of
                                true -> case is_list(B) of
                                    true -> xa_air_l_cw_join_nonopt(xa_air_l_cw_st_base(A), B);
                                    false -> none
                                end;
                                false -> case al_truthy(xa_air_l_cw_st_p(B)) of
                                    true -> case is_list(A) of
                                        true -> xa_air_l_cw_join_nonopt(A, xa_air_l_cw_st_base(B));
                                        false -> none
                                    end;
                                    false -> case ((not is_list(A)) orelse (not is_list(B))) of
                                        true -> none;
                                        false -> case (al_truthy(xa_air_l_cw_plist_k_p(A)) andalso al_truthy(xa_air_l_cw_plist_k_p(B))) of
                                            true -> "plist";
                                            false -> case (al_truthy(xa_air_l_cw_list_k_p(A)) andalso al_truthy(xa_air_l_cw_list_k_p(B))) of
                                                true -> "list";
                                                false -> case (al_truthy(xa_air_l_int_kind_p(A)) andalso al_truthy(xa_air_l_int_kind_p(B))) of
                                                    true -> "int";
                                                    false -> case (al_truthy(xa_air_l_cw_num_k_p(A)) andalso al_truthy(xa_air_l_cw_num_k_p(B))) of
                                                        true -> "number";
                                                        false -> case (al_truthy(xa_air_l_cw_vec_k_p(A)) andalso al_truthy(xa_air_l_cw_vec_k_p(B))) of
                                                            true -> "vec";
                                                            false -> none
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

%% Least upper bound of two closed-world kinds: `'bot` is the identity, `'none` absorbs, multiple-value kinds join
%% slotwise (a single value counting as one slot), `nil` joins with concrete kinds to `(O . k)` (or `list` for `pair`),
%% and mixed list, number or vec family kinds widen to their AIR union.
xa_air_l_cw_join(A, B) ->
    case (A =:= bot) of
        true -> B;
        false -> case (B =:= bot) of
            true -> A;
            false -> case ((A =:= none) orelse (B =:= none)) of
                true -> none;
                false -> case (al_truthy(xa_air_l_cw_mv_p(A)) orelse al_truthy(xa_air_l_cw_mv_p(B))) of
                    true -> xa_air_l_cw_join_slots(
                        case al_truthy(xa_air_l_cw_mv_p(A)) of
                            true -> al_cdr(A);
                            false -> [A]
                        end,
                        case al_truthy(xa_air_l_cw_mv_p(B)) of
                            true -> al_cdr(B);
                            false -> [B]
                        end,
                        nil
                    );
                    false -> case (A =:= B) of
                        true -> A;
                        false -> case (A =:= "nil") of
                            true -> xa_air_l_cw_wrap_opt(B);
                            false -> case (B =:= "nil") of
                                true -> xa_air_l_cw_wrap_opt(A);
                                false -> case (al_truthy(xa_air_l_cw_opt_p(A)) andalso al_truthy(xa_air_l_cw_opt_p(B))) of
                                    true -> xa_air_l_cw_wrap_opt(xa_air_l_cw_join_nonopt(al_cdr(A), al_cdr(B)));
                                    false -> case al_truthy(xa_air_l_cw_opt_p(A)) of
                                        true -> xa_air_l_cw_wrap_opt(xa_air_l_cw_join_nonopt(al_cdr(A), B));
                                        false -> case al_truthy(xa_air_l_cw_opt_p(B)) of
                                            true -> xa_air_l_cw_wrap_opt(xa_air_l_cw_join_nonopt(A, al_cdr(B)));
                                            false -> xa_air_l_cw_join_nonopt(A, B)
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

%% True when every value of kind `k` passes the runtime check of guard kind `g`: an `h.check` kind, a struct/tuple
%% guard kind, or an optional `(O . inner)` guard kind (`'bot` passes vacuously).
xa_air_l_cw_sat_p(K, G) ->
    case (K =:= bot) of
        true -> true;
        false -> case al_truthy(xa_air_l_cw_opt_p(G)) of
            true -> case (K =:= "nil") of
                true -> true;
                false -> case al_truthy(xa_air_l_cw_opt_p(K)) of
                    true -> xa_air_l_cw_sat_p(al_cdr(K), al_cdr(G));
                    false -> xa_air_l_cw_sat_p(K, al_cdr(G))
                end
            end;
            false -> case al_truthy(xa_air_l_cw_opt_p(K)) of
                true -> case (G =:= "list") of true -> xa_air_l_cw_sat_p(al_cdr(K), "list"); false -> nil end;
                false -> case al_truthy(xa_rec_cw_k_p(G)) of
                    true -> xa_rec_cw_sat_p(K, G);
                    false -> case al_truthy(xa_rec_cw_k_p(K)) of
                        true -> xa_air_l_cw_sat_p("map", G);
                        false -> case al_truthy(xa_air_l_cw_st_p(G)) of
                            true -> xa_air_l_cw_st_sat_p(K, G);
                            false -> case (al_truthy(xa_air_l_cw_st_p(K)) andalso is_list(G)) of
                                true -> xa_air_l_cw_sat_p(xa_air_l_cw_st_base(K), G);
                                false -> case ((not is_list(K)) orelse (not is_list(G))) of
                                    true -> nil;
                                    false -> case (K =:= G) of
                                        true -> true;
                                        false -> case (G =:= "plist") of
                                            true -> xa_air_l_cw_plist_k_p(K);
                                            false -> case (G =:= "pair") of
                                                true -> ((K =:= "pair") orelse (K =:= "ppair"));
                                                false -> case (G =:= "list") of
                                                    true -> xa_air_l_cw_list_k_p(K);
                                                    false -> case (G =:= "int") of
                                                        true -> xa_air_l_int_kind_p(K);
                                                        false -> case (G =:= "number") of
                                                            true -> xa_air_l_cw_num_k_p(K);
                                                            false -> case (G =:= "vec") of
                                                                true -> xa_air_l_cw_vec_k_p(K);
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
    end.

%% Runtime kind of a quoted or self-evaluating datum (quoted vectors are plain subtag-104 tuples of known length).
%% A quoted vector literal reaches the walk as the reader's `(__xa_vec_lit e ...)` marker list, never as a `vecp`,
%% so it must be classified as a tuple before the `pairp` arm (matching `xa-air-l-emit-quoted`); misreading it as
%% `"pair"` would elide a `pair` guard on a value that is really a boxed vector.
xa_air_l_cw_datum_kind(D) ->
    case (D =:= nil orelse D =:= []) of
        true -> "nil";
        false -> case is_float(D) of
            true -> "f64";
            false -> case is_number(D) of
                true -> case al_truthy(xa_air_l_fixnum_fits(D)) of
                    true -> "fix";
                    false -> "bigint"
                end;
                false -> case is_list(D) of
                    true -> "string";
                    false -> case is_atom(D) of
                        true -> "symbol";
                        false -> case (al_truthy(xa_air_l_vec_lit_head_p(D)) andalso al_truthy(xa_air_proper_list_p(D))) of
                            true -> [s, tup, xa_list_len(al_cdr(D))];
                            false -> case (is_list(D) andalso D =/= []) of
                                true -> "pair";
                                false -> case (is_tuple(D) andalso element(1, D) =:= al_vec) of
                                    true -> [s, tup, al_len(D)];
                                    false -> none
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Kind proven by an AIR result fact (`fix`, `(kind K)` or `(tag 7)`), else `'none`.
xa_air_l_cw_fact_kind(F) ->
    case (F =:= "fix") of
        true -> "fix";
        false -> case ((is_list(F) andalso F =/= []) andalso
            (al_car(F) =:= "kind") andalso
            al_pairp(al_cdr(F)) andalso
            is_list(al_nth(1, F))) of
            true -> al_nth(1, F);
            false -> case ((is_list(F) andalso F =/= []) andalso
                (al_car(F) =:= "tag") andalso
                al_pairp(al_cdr(F)) andalso
                (al_nth(1, F) =:= 7)) of
                true -> "nil";
                false -> none
            end
        end
    end.

%% Result kind of builtin `bn` applied to argument kinds `kinds` (`argc` of them): the AIR-H proven result fact of the
%% op or runtime routine `xa-air-l-plan-builtin-opts` lowers it to, refined for kind-preserving `put` and string `at`
%% (`'bot` for `error`, `'none` when unknown).
xa_air_l_cw_bi_kind(Bn, Argc, Kinds) ->
    Hop = case (not al_null(xa_air_l_unary_h_op(Bn))) of
        true -> xa_air_l_unary_h_op(Bn);
        false -> case (not al_null(xa_air_l_binary_h_op(Bn))) of
            true -> xa_air_l_binary_h_op(Bn);
            false -> case (not al_null(xa_air_l_ternary_h_op(Bn))) of
                true -> xa_air_l_ternary_h_op(Bn);
                false -> nil
            end
        end
    end,
    case ((Bn =:= "error") orelse (Bn =:= "__xa_contract_fail")) of
        true -> bot;
        false -> case ((Bn =:= "not") orelse
            (Bn =:= "null") orelse
            (not al_null(xa_air_l_pred_kind(Bn))) orelse
            (not al_null(xa_air_l_cmp_op(Bn)))) of
            true -> none;
            false -> case (Bn =:= "fx-") of
                true -> "fix";
                false -> case (Bn =:= "__xa_future") of
                    true -> "future";
                    false -> case (Bn =:= "vec-set") of
                        true -> K0 = case (is_list(Kinds) andalso Kinds =/= []) of
                            true -> al_car(Kinds);
                            false -> none
                        end,
                        Pl = xa_air_l_cw_st_plain_len(K0),
                        case (K0 =:= bot) of
                            true -> bot;
                            false -> case is_number(Pl) of
                                true -> [s, tup, Pl];
                                false -> "vec"
                            end
                        end;
                        false -> case (Bn =:= "cons") of
                            true -> K1 = case ((is_list(Kinds) andalso Kinds =/= []) andalso al_pairp(al_cdr(Kinds))) of
                                true -> al_nth(1, Kinds);
                                false -> none
                            end,
                            case (K1 =:= bot) of
                                true -> bot;
                                false -> case al_truthy(xa_air_l_cw_plist_k_p(K1)) of
                                    true -> "ppair";
                                    false -> "pair"
                                end
                            end;
                            false -> case (Bn =:= "cdr") of
                                true -> K0_1 = case (is_list(Kinds) andalso Kinds =/= []) of
                                    true -> al_car(Kinds);
                                    false -> none
                                end,
                                case (K0_1 =:= bot) of
                                    true -> bot;
                                    false -> case al_truthy(xa_air_l_cw_plist_k_p(K0_1)) of
                                        true -> "plist";
                                        false -> none
                                    end
                                end;
                                false -> case (not (Hop =:= nil orelse Hop =:= [])) of
                                    true -> xa_air_l_cw_fact_kind(xa_air_opt_h_def_proven_fact(Hop, nil));
                                    false -> case (Bn =:= "list") of
                                        true -> case (Argc =:= 0) of
                                            true -> "nil";
                                            false -> "ppair"
                                        end;
                                        false -> case (Bn =:= "vec") of
                                            true -> [s, tup, Argc];
                                            false -> case ((Bn =:= "cat") orelse (Bn =:= "string-append")) of
                                                true -> "string";
                                                false -> case (Bn =:= "map") of
                                                    true -> "map";
                                                    false -> case (Bn =:= "put") of
                                                        true -> K0_2 = case (is_list(Kinds) andalso Kinds =/= []) of
                                                            true -> al_car(Kinds);
                                                            false -> none
                                                        end,
                                                        case (K0_2 =:= bot) of
                                                            true -> bot;
                                                            false -> case al_truthy(xa_rec_cw_k_p(K0_2)) of
                                                                true -> "map";
                                                                false -> case is_number(xa_air_l_cw_st_plain_len(K0_2)) of
                                                                    true -> [s, tup, xa_air_l_cw_st_plain_len(K0_2)];
                                                                    false -> case (al_truthy(xa_air_l_cw_st_p(K0_2)) andalso
                                                                        (al_car(K0_2) =:= s) andalso
                                                                        (al_nth(1, K0_2) =:= tvec)) of
                                                                        true -> K0_2;
                                                                        false -> case al_truthy(xa_air_l_cw_vec_k_p(K0_2)) of
                                                                            true -> "vec";
                                                                            false -> case ((K0_2 =:= "map") orelse
                                                                                (K0_2 =:= "i64-vec") orelse
                                                                                (K0_2 =:= "f64-vec") orelse
                                                                                (K0_2 =:= "f32-vec") orelse
                                                                                (K0_2 =:= "i32-vec") orelse
                                                                                (K0_2 =:= "u8-vec")) of
                                                                                true -> K0_2;
                                                                                false -> none
                                                                            end
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end;
                                                        false -> case (Bn =:= "at") of
                                                            true -> case (not (is_list(Kinds) andalso Kinds =/= [])) of
                                                                true -> none;
                                                                false -> case (al_car(Kinds) =:= bot) of
                                                                    true -> bot;
                                                                    false -> case (al_car(Kinds) =:= "string") of
                                                                        true -> "fix";
                                                                        false -> none
                                                                    end
                                                                end
                                                            end;
                                                            false -> Bi = xa_air_l_rt_builtin(Bn),
                                                            case (Bi =:= nil orelse Bi =:= []) of
                                                                true -> none;
                                                                false -> xa_word_u64_cw_rt_kind(al_nth(2, Bi))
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

%% Result kind of a direct call to `nm`: the kind of a single-value scalar return guard (which the callee checks on
%% every value it returns), else the kind inferred for an unguarded body (`ret-kinds`), else unknown.
xa_air_l_cw_ret_kind(Nm, Ctx) ->
    xa_air_l_cw_ret_kind_rk(xa_sb_get_val(Nm, al_at(Ctx, 1)), xa_sb_get_val(Nm, al_at(Ctx, 4))).

%% Kind of a call's result when its callee checks return guard descriptor `d`: a singleton symbol guard, or a union
%% of them, proves `symbol`. `xa-air-l-cw-desc-kind` keeps both unknown, so no such guard is ever proven redundant
%% from a plain `symbol` body kind.
xa_air_l_cw_ret_desc_kind(D) ->
    case al_truthy(xa_air_l_gk_symlit_p(D)) of
        true -> "symbol";
        false -> case (al_truthy(xa_air_l_gk_or_p(D)) andalso al_truthy(xa_air_l_cw_all_symlit_p(al_cdr(D)))) of
            true -> "symbol";
            false -> xa_air_l_cw_desc_kind(D)
        end
    end.

%% True when every member of a non-empty union guard member list is a singleton symbol descriptor.
xa_air_l_cw_all_symlit_p(Ms) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> nil;
        false -> case (not al_truthy(xa_air_l_gk_symlit_p(al_car(Ms)))) of
            true -> nil;
            false -> case al_null(al_cdr(Ms)) of
                true -> true;
                false -> xa_air_l_cw_all_symlit_p(al_cdr(Ms))
            end
        end
    end.

%% xa-air-l-cw-ret-kind for a callee whose signature `sig` and `ret-kinds` entry `rk` (nil when absent) the call site
%% already read. Signatures are lists and inferred kinds are never nil, so each read decides membership too.
xa_air_l_cw_ret_kind_rk(Sig, Rk) ->
    Rg = case ((is_list(Sig) andalso Sig =/= []) andalso
        al_pairp(al_cdr(Sig)) andalso
        al_pairp(al_cdr(al_cdr(Sig))) andalso
        al_pairp(al_cdr(al_cdr(al_cdr(Sig))))) of
        true -> al_car(al_cdr(al_cdr(al_cdr(Sig))));
        false -> nil
    end,
    case (is_list(Rg) andalso Rg =/= []) of
        true -> case (not (al_null(al_cdr(Rg)) andalso (al_nth(1, Sig) =:= 1))) of
            true -> none;
            false -> case is_list(al_car(Rg)) of
                true -> case ((al_car(Rg) =:= "list") andalso ((Rk =:= bot) orelse al_truthy(xa_air_l_cw_plist_k_p(Rk)))) of
                    true -> Rk;
                    false -> al_car(Rg)
                end;
                false -> xa_air_l_cw_ret_desc_kind(al_car(Rg))
            end
        end;
        false -> case (Rk =:= nil orelse Rk =:= []) of
            true -> none;
            false -> Rk
        end
    end.

%% Replace slot `i` of the closed-world context `#(cands fn-sigs proofs escaped ret-kinds callers cur-fn log bi-kinds
%% rec-fields hyps hyp-track called)` (`rec-fields` memoizes `xa-rec-cw-fields` per canonical record text, `hyps` and
%% `hyp-track` are the parameter kind hypotheses of xa-cwh-solve, `called` holds the candidates with a recorded direct
%% call), where `log` is nil or, while a fixpoint walk records its escape and call events, `('log . events-newest-first)`,
%% and `bi-kinds` memoizes the builtin result kinds that depend on the builtin's name alone (xa-air-l-cw-bi-memo).
xa_air_l_cw_ctx_set(Ctx, I, V) ->
    al_vec([
        case (I =:= 0) of
            true -> V;
            false -> al_at(Ctx, 0)
        end,
        case (I =:= 1) of
            true -> V;
            false -> al_at(Ctx, 1)
        end,
        case (I =:= 2) of
            true -> V;
            false -> al_at(Ctx, 2)
        end,
        case (I =:= 3) of
            true -> V;
            false -> al_at(Ctx, 3)
        end,
        case (I =:= 4) of
            true -> V;
            false -> al_at(Ctx, 4)
        end,
        case (I =:= 5) of
            true -> V;
            false -> al_at(Ctx, 5)
        end,
        case (I =:= 6) of
            true -> V;
            false -> al_at(Ctx, 6)
        end,
        case (I =:= 7) of
            true -> V;
            false -> al_at(Ctx, 7)
        end,
        case (I =:= 8) of
            true -> V;
            false -> al_at(Ctx, 8)
        end,
        case (I =:= 9) of
            true -> V;
            false -> al_at(Ctx, 9)
        end,
        case (I =:= 10) of
            true -> V;
            false -> al_at(Ctx, 10)
        end,
        case (I =:= 11) of
            true -> V;
            false -> al_at(Ctx, 11)
        end,
        case (I =:= 12) of
            true -> V;
            false -> al_at(Ctx, 12)
        end
    ]).

%% Mark candidate (or hypothesis-eligible helper) `nm` as escaped (used as a value, shadowed, or called with a
%% mismatched arity). While logging inside `xa-air-l-cw-fix`, only records the event since `ctx[3]` is discarded.
xa_air_l_cw_escape(Nm, Ctx) ->
    case (al_truthy(xa_sb_has_p(Nm, al_at(Ctx, 0))) orelse al_truthy(xa_cwh_elig_p(Nm, Ctx))) of
        true ->
            Lg = al_at(Ctx, 7),
            case (not (Lg =:= nil orelse Lg =:= [])) of
                true -> xa_air_l_cw_ctx_set(Ctx, 7, [log | al_cons(al_cons(esc, Nm), al_cdr(Lg))]);
                false -> case al_truthy(xa_sb_has_p(Nm, al_at(Ctx, 3))) of
                    true -> Ctx;
                    false -> xa_air_l_cw_ctx_set(Ctx, 3, xa_sb_put(Nm, true, al_at(Ctx, 3)))
                end
            end;
        false -> Ctx
    end.

%% While inferring return kinds (`cur-fn` set), remember that the current function calls `nm` so a change of `nm`'s
%% inferred kind re-queues it.
xa_air_l_cw_note_call(Nm, Ctx) ->
    xa_air_l_cw_note_call_rk(Nm, xa_sb_has_p(Nm, al_at(Ctx, 4)), Ctx).

%% xa-air-l-cw-note-call given whether `nm` has an inferred kind (`in-rk`).
xa_air_l_cw_note_call_rk(Nm, InRk, Ctx) ->
    Cur = al_at(Ctx, 6),
    case ((not is_list(Cur)) orelse (not al_truthy(InRk))) of
        true -> Ctx;
        false ->
            Cs = xa_sb_get_val(Nm, al_at(Ctx, 5)),
            case ((not (Cs =:= nil orelse Cs =:= [])) andalso al_truthy(xa_sb_has_p(Cur, Cs))) of
                true -> Ctx;
                false ->
                    xa_air_l_cw_ctx_set(
                        Ctx,
                        5,
                        xa_sb_put(
                            Nm,
                            xa_sb_put(
                                Cur,
                                true,
                                case (Cs =:= nil orelse Cs =:= []) of
                                    true -> #{};
                                    false -> Cs
                                end
                            ),
                            al_at(Ctx, 5)
                        )
                    )
            end
    end.

%% Bind `nm` to kind `k` in a symbol-keyed closed-world scope `(vars . setq-set)` (unknown when the scope reassigns it);
%% binding a candidate's name shadows the function, so the candidate is conservatively escaped. Returns `(env . ctx)`.
xa_air_l_cw_bind(Nm, K, Env, Ctx) ->
    Sq = al_cdr(Env),
    Vm = al_car(Env),
    al_cons(al_cons(case al_truthy(xa_bi_alias_p(Nm)) of
    true -> Vm;
    false ->
        al_put(Vm, al_sym(Nm), case ((not (Sq =:= nil orelse Sq =:= [])) andalso al_truthy(xa_sb_has_p(Nm, Sq))) of
    true -> none;
    false -> xa_air_l_cw_k1(K)
end)
end, Sq), xa_air_l_cw_escape(Nm, Ctx)).

%% Bind a name list to a kind list in order (parallel `let`), returning `(env . ctx)`.
xa_air_l_cw_bind_all(Names, Kinds, Env, Ctx) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Env, Ctx);
        false ->
            Br = xa_air_l_cw_bind(
                al_car(Names),
                case (is_list(Kinds) andalso Kinds =/= []) of
                    true -> al_car(Kinds);
                    false -> none
                end,
                Env,
                Ctx
            ),
            xa_air_l_cw_bind_all(
                al_cdr(Names),
                case (is_list(Kinds) andalso Kinds =/= []) of
                    true -> al_cdr(Kinds);
                    false -> nil
                end,
                al_car(Br),
                al_cdr(Br)
            )
    end.

%% Bind `lambda` or `mv-let` names (bare symbols or typed `(x T)` forms) as unknown kinds, returning `(env . ctx)`.
xa_air_l_cw_bind_unknown(Ps, Env, Ctx) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> al_cons(Env, Ctx);
        false ->
            P = al_car(Ps),
            Nm = case is_atom(P) of
                true -> al_str(P);
                false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P))) of
                    true -> al_str(al_car(P));
                    false -> nil
                end
            end,
            case (Nm =:= nil orelse Nm =:= []) of
                true -> xa_air_l_cw_bind_unknown(al_cdr(Ps), Env, Ctx);
                false ->
                    Br = xa_air_l_cw_bind(Nm, none, Env, Ctx),
                    xa_air_l_cw_bind_unknown(al_cdr(Ps), al_car(Br), al_cdr(Br))
            end
    end.

%% Bind `mv-let`/`bind` names to the slots of producer kind `p`: per-slot kinds of a multiple-value kind, a single
%% value's kind for the first name, `'bot` for all when `p` yields nothing, and unknown otherwise. Returns `(env . ctx)`.
xa_air_l_cw_bind_mv(Vars, P, Env, Ctx) ->
    case (not (is_list(Vars) andalso Vars =/= [])) of
        true -> al_cons(Env, Ctx);
        false ->
            V = al_car(Vars),
            Nm = case is_atom(V) of
                true -> al_str(V);
                false -> nil
            end,
            K = case (P =:= bot) of
                true -> bot;
                false -> case al_truthy(xa_air_l_cw_mv_p(P)) of
                    true -> case al_pairp(al_cdr(P)) of
                        true -> al_nth(1, P);
                        false -> none
                    end;
                    false -> P
                end
            end,
            Np = case (P =:= bot) of
                true -> bot;
                false -> case al_truthy(xa_air_l_cw_mv_p(P)) of
                    true -> case al_pairp(al_cdr(P)) of
                        true -> al_cons(mv, al_cdr(al_cdr(P)));
                        false -> none
                    end;
                    false -> none
                end
            end,
            Br = case (Nm =:= nil orelse Nm =:= []) of
                true -> al_cons(Env, Ctx);
                false -> xa_air_l_cw_bind(Nm, K, Env, Ctx)
            end,
            xa_air_l_cw_bind_mv(al_cdr(Vars), Np, al_car(Br), al_cdr(Br))
    end.

%% Make the bound names among `names` unknown (variables a `lambda` body reassigns; captures are by value, so every
%% other captured variable keeps its kind).
xa_air_l_cw_forget(Names, Vm) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Vm;
        false ->
            Sy = al_sym(al_car(Names)),
            xa_air_l_cw_forget(
                al_cdr(Names),
                case maps:is_key(Sy, Vm) of
                    true -> al_put(Vm, Sy, none);
                    false -> Vm
                end
            )
    end.

%% Kind of a symbol reference resolved like `xa-air-l-eval`; a candidate used as a value escapes. Returns `(k . ctx)`.
%% Scope kinds are never nil, so one lookup both finds a bound name and reads its kind.
xa_air_l_cw_sym_kind(E, Env, Ctx) ->
    Vk = maps:get(E, al_car(Env), nil),
    case (not (Vk =:= nil orelse Vk =:= [])) of
        true -> al_cons(Vk, Ctx);
        false ->
            Nm = al_str(E),
            Alias = xa_bi_alias_p(Nm),
            case al_truthy(Alias) of
                true -> al_cons("closure", Ctx);
                false -> case (E =:= true) of
                    true -> al_cons("symbol", Ctx);
                    false -> case (al_truthy(xa_sb_has_p(Nm, al_at(Ctx, 0))) orelse al_truthy(xa_cwh_elig_p(Nm, Ctx))) of
                        true -> al_cons("closure", xa_air_l_cw_escape(Nm, Ctx));
                        false -> case al_truthy(xa_sb_has_p(Nm, al_at(Ctx, 1))) of
                            true -> al_cons("closure", Ctx);
                            false -> case (Nm =:= "nil") of
                                true -> al_cons("nil", Ctx);
                                false -> case (Nm =:= "t") of
                                    true -> al_cons("symbol", Ctx);
                                    false -> al_cons(none, Ctx)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Prepend a lazy `(evs exprs . env)` frame evaluating `exprs` left to right (xa-air-l-cw-run evaluates the first and
%% re-queues the rest), leaving one kind per expression on the kind stack.
xa_air_l_cw_push_args(Exprs, Env, Ks) ->
    case (is_list(Exprs) andalso Exprs =/= []) of
        true -> al_cons([evs | al_cons(Exprs, Env)], Ks);
        false -> Ks
    end.

%% Prepend frames evaluating a body sequence (each non-final value popped) so only its last kind remains; an empty
%% body yields `nil`.
xa_air_l_cw_push_seq(Body, Env, Ks) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> al_cons([push, "nil"], Ks);
        false -> xa_air_l_cw_push_seq_rev(lists:reverse(Body), Env, Ks, true)
    end.

%% Prepend the frames of a reversed body sequence; `last-p` marks the final expression, whose kind is kept.
xa_air_l_cw_push_seq_rev(Rbody, Env, Ks, LastP) ->
    case (Rbody =:= nil orelse Rbody =:= []) of
        true -> Ks;
        false ->
            xa_air_l_cw_push_seq_rev(
                al_cdr(Rbody),
                Env,
                case al_truthy(LastP) of
                    true -> al_cons([ev, al_car(Rbody), Env], Ks);
                    false -> [[ev, al_car(Rbody), Env] | al_cons([pop], Ks)]
                end,
                nil
            )
    end.

%% Pop `n` kinds, returning `(kinds-in-push-order . rest)`.
xa_air_l_cw_take(Vs, N, Acc) ->
    case ((N =< 0) orelse (Vs =:= nil orelse Vs =:= [])) of
        true -> al_cons(Acc, Vs);
        false -> xa_air_l_cw_take(al_cdr(Vs), al_wrap((N - 1)), al_cons(al_car(Vs), Acc))
    end.

%% Drop `n` kinds from the kind stack.
xa_air_l_cw_drop(Vs, N) ->
    case ((N =< 0) orelse (Vs =:= nil orelse Vs =:= [])) of
        true -> Vs;
        false -> xa_air_l_cw_drop(al_cdr(Vs), al_wrap((N - 1)))
    end.

%% Pop `n` kinds and push their join.
xa_air_l_cw_pop_join(Vs, N, Acc) ->
    case ((N =< 0) orelse (Vs =:= nil orelse Vs =:= [])) of
        true -> al_cons(Acc, Vs);
        false -> xa_air_l_cw_pop_join(al_cdr(Vs), al_wrap((N - 1)), xa_air_l_cw_join(Acc, al_car(Vs)))
    end.

%% Builtin a call head resolves to (an `__xa_b_` alias, else a name no local or user function shadows), or nil.
xa_air_l_cw_bi_head(Hd, Env, Ctx) ->
    case ((Hd =:= nil orelse Hd =:= []) orelse (not is_atom(Hd))) of
        true -> nil;
        false -> case maps:is_key(Hd, al_car(Env)) of
            true -> nil;
            false -> Hn = al_str(Hd),
            case al_truthy(xa_bi_alias_p(Hn)) of
                true -> xa_bi_name(Hn);
                false -> case al_truthy(xa_sb_has_p(Hn, al_at(Ctx, 1))) of
                    true -> nil;
                    false -> Hn
                end
            end
        end
    end.

%% Narrow variable `x` to kind `k` in a symbol-keyed branch scope, keeping an already more precise kind and leaving
%% reassigned (`__xa_setq`) or unbound names alone.
xa_air_l_cw_narrow(X, K, Env) ->
    Vm = al_car(Env),
    Cur = maps:get(X, Vm, nil),
    Sq = al_cdr(Env),
    case ((Cur =:= nil orelse Cur =:= []) orelse
        ((not (Sq =:= nil orelse Sq =:= [])) andalso al_truthy(xa_sb_has_p(al_str(X), Sq))) orelse
        al_truthy(xa_air_l_cw_sat_p(Cur, K))) of
        true -> Env;
        false -> al_cons(al_put(Vm, X, K), Sq)
    end.

%% Branch scopes `(then-env . else-env)` of an atomic test: a builtin type predicate applied to a variable, or a bare
%% `list`-kinded variable (non-nil means `pair`); any other test refines nothing.
xa_air_l_cw_refine_atom(Tst, Env, Ctx) ->
    case ((is_list(Tst) andalso Tst =/= []) andalso
        ((al_car(Tst) =:= '__xa_raw_f64_struct_p') orelse (al_car(Tst) =:= '__xa_raw_i64_struct_p')) andalso
        al_truthy(xa_air_proper_list_p(Tst)) andalso
        (xa_list_len(Tst) =:= 4) andalso
        is_atom(al_nth(1, Tst)) andalso
        (not al_null(al_nth(1, Tst))) andalso
        (not (al_nth(1, Tst) =:= true)) andalso
        is_number(al_nth(2, Tst)) andalso
        (not is_float(al_nth(2, Tst))) andalso
        al_truthy(xa_air_l_fixnum_fits(al_nth(2, Tst))) andalso
        (al_nth(2, Tst) >= 1) andalso
        is_atom(xa_air_l_unwrap_tag_sym(al_nth(3, Tst))) andalso
        (not al_null(xa_air_l_unwrap_tag_sym(al_nth(3, Tst))))) of
        true -> al_cons(xa_air_l_cw_narrow(
    al_nth(1, Tst),
    [
        s,
        case (al_car(Tst) =:= '__xa_raw_f64_struct_p') of
            true -> 'raw-f64-struct';
            false -> 'raw-i64-struct'
        end,
        al_nth(2, Tst),
        al_str(xa_air_l_unwrap_tag_sym(al_nth(3, Tst)))
    ],
    Env
), Env);
        false -> case ((is_list(Tst) andalso Tst =/= []) andalso
            (al_car(Tst) =:= '__xa_plain_vec_p') andalso
            al_truthy(xa_air_proper_list_p(Tst)) andalso
            (xa_list_len(Tst) =:= 2) andalso
            is_atom(al_nth(1, Tst)) andalso
            (not al_null(al_nth(1, Tst))) andalso
            (not (al_nth(1, Tst) =:= true))) of
            true -> al_cons(xa_air_l_cw_narrow(al_nth(1, Tst), "vec", Env), Env);
            false -> case (is_atom(Tst) andalso (not (Tst =:= nil orelse Tst =:= [])) andalso (not (Tst =:= true))) of
                true -> Vk = maps:get(Tst, al_car(Env), nil),
                case (Vk =:= "plist") of
                    true -> al_cons(xa_air_l_cw_narrow(Tst, "ppair", Env), xa_air_l_cw_narrow(Tst, "nil", Env));
                    false -> case (Vk =:= "list") of
                        true -> al_cons(xa_air_l_cw_narrow(Tst, "pair", Env), xa_air_l_cw_narrow(Tst, "nil", Env));
                        false -> case al_truthy(xa_air_l_cw_opt_p(Vk)) of
                            true -> al_cons(xa_air_l_cw_narrow(Tst, al_cdr(Vk), Env), xa_air_l_cw_narrow(Tst, "nil", Env));
                            false -> al_cons(Env, Env)
                        end
                    end
                end;
                false -> case ((is_list(Tst) andalso Tst =/= []) andalso
                    al_pairp(al_cdr(Tst)) andalso
                    al_null(al_cdr(al_cdr(Tst))) andalso
                    is_atom(al_nth(1, Tst)) andalso
                    (not al_null(al_nth(1, Tst))) andalso
                    (not (al_nth(1, Tst) =:= true))) of
                    true -> Bn = xa_air_l_cw_bi_head(al_car(Tst), Env, Ctx),
                    K = case (Bn =:= nil orelse Bn =:= []) of
                        true -> nil;
                        false -> xa_air_l_pred_kind(Bn)
                    end,
                    case (K =:= nil orelse K =:= []) of
                        true -> al_cons(Env, Env);
                        false -> al_cons(xa_air_l_cw_narrow(al_nth(1, Tst), K, Env), Env)
                    end;
                    false -> al_cons(Env, Env)
                end
            end
        end
    end.

%% Then-scope of an `and` of tests: each atomic conjunct narrows the scope seen by the rest.
xa_air_l_cw_refine_and(Conj, Env, Ctx) ->
    case (not (is_list(Conj) andalso Conj =/= [])) of
        true -> Env;
        false -> xa_air_l_cw_refine_and(al_cdr(Conj), al_car(xa_air_l_cw_refine_atom(al_car(Conj), Env, Ctx)), Ctx)
    end.

%% Branch scopes of a test: an atomic test, its builtin `null`/`not` negation (scopes swapped), or an `and` form.
xa_air_l_cw_refine(Tst, Env, Ctx) ->
    Bn = case ((is_list(Tst) andalso Tst =/= []) andalso al_truthy(xa_air_proper_list_p(Tst))) of
        true -> xa_air_l_cw_bi_head(al_car(Tst), Env, Ctx);
        false -> nil
    end,
    case (((Bn =:= "null") orelse (Bn =:= "not")) andalso
        al_pairp(al_cdr(Tst)) andalso
        al_null(al_cdr(al_cdr(Tst)))) of
        true -> R = xa_air_l_cw_refine_atom(al_nth(1, Tst), Env, Ctx),
        al_cons(al_cdr(R), al_car(R));
        false -> case (Bn =:= "and") of
            true -> al_cons(xa_air_l_cw_refine_and(al_cdr(Tst), Env, Ctx), Env);
            false -> xa_air_l_cw_refine_atom(Tst, Env, Ctx)
        end
    end.

%% Pair each `and` operand with its scope (narrowed by the atomic tests before it), in reverse order.
xa_air_l_cw_and_scopes(Args, Env, Ctx, Acc) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> Acc;
        false ->
            xa_air_l_cw_and_scopes(
                al_cdr(Args),
                al_car(xa_air_l_cw_refine_atom(al_car(Args), Env, Ctx)),
                Ctx,
                al_cons(al_cons(al_car(Args), Env), Acc)
            )
    end.

%% Prepend frames for reversed `(expr . scope)` pairs, popping every value but the last.
xa_air_l_cw_push_scoped_rev(Rpairs, Ks, LastP) ->
    case (Rpairs =:= nil orelse Rpairs =:= []) of
        true -> Ks;
        false ->
            xa_air_l_cw_push_scoped_rev(
                al_cdr(Rpairs),
                case al_truthy(LastP) of
                    true -> al_cons([ev, al_car(al_car(Rpairs)), al_cdr(al_car(Rpairs))], Ks);
                    false -> [[ev, al_car(al_car(Rpairs)), al_cdr(al_car(Rpairs))] | al_cons([pop], Ks)]
                end,
                nil
            )
    end.

%% Prepend frames for reversed `or` operands, projecting each non-final result to its non-nil slot-0 kind.
xa_air_l_cw_push_or_rev(Rargs, Env, Ks, LastP) ->
    case (Rargs =:= nil orelse Rargs =:= []) of
        true -> Ks;
        false ->
            xa_air_l_cw_push_or_rev(
                al_cdr(Rargs),
                Env,
                al_cons([ev, al_car(Rargs), Env], case al_truthy(LastP) of
                    true -> Ks;
                    false -> al_cons(['one-nonnil'], Ks)
                end),
                nil
            )
    end.

%% True when some `cond` clause always matches (an unshadowed `t`/`else`/`otherwise` test, or a literal test with a body).
xa_air_l_cw_cond_has_def(Cls, Env, FnSigs) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Cls)) andalso
            al_truthy(begin
                Tst = al_car(al_car(Cls)),
                case xa_air_l_cw_cond_default_p(Tst, al_car(Env), FnSigs) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (al_pairp(al_cdr(al_car(Cls))) andalso (is_number(Tst) orelse is_list(Tst)))
                end
            end)) of
            true -> true;
            false -> xa_air_l_cw_cond_has_def(al_cdr(Cls), Env, FnSigs)
        end
    end.

%% Prepend the frames of reversed `cond` clauses: a default yields its body (or `t`), a 1-element clause its test value,
%% any other clause its body (in the test's then-scope) after the popped test. Malformed clauses yield `'none`.
xa_air_l_cw_push_cond_rev(Rcls, Env, Ctx, Ks) ->
    case (Rcls =:= nil orelse Rcls =:= []) of
        true -> Ks;
        false ->
            Cl = al_car(Rcls),
            FnSigs = al_at(Ctx, 1),
            xa_air_l_cw_push_cond_rev(
                al_cdr(Rcls),
                Env,
                Ctx,
                case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xa_air_proper_list_p(Cl)))) of
                    true -> al_cons([push, none], Ks);
                    false ->
                        Tst = al_car(Cl),
                        Body = al_cdr(Cl),
                        Dflt = case xa_air_l_cw_cond_default_p(Tst, al_car(Env), FnSigs) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                ((not (Body =:= nil orelse Body =:= [])) andalso (is_number(Tst) orelse is_list(Tst)))
                        end,
                        case (al_truthy(Dflt) andalso (Body =:= nil orelse Body =:= [])) of
                            true -> al_cons([push, "symbol"], Ks);
                            false -> case al_truthy(Dflt) of
                                true -> xa_air_l_cw_push_seq(Body, Env, Ks);
                                false -> case (Body =:= nil orelse Body =:= []) of
                                    true -> [[ev, Tst, Env] | al_cons([one], Ks)];
                                    false -> [[ev, Tst, Env] | al_cons([pop], xa_air_l_cw_push_seq(Body, al_car(xa_air_l_cw_refine(Tst, Env, Ctx)), Ks))]
                                end
                            end
                        end
                end
            )
    end.

%% Prepend the frames of reversed `case` clauses (keys are literal data; empty bodies yield `nil`).
xa_air_l_cw_push_case_rev(Rcls, Env, Ks) ->
    case (Rcls =:= nil orelse Rcls =:= []) of
        true -> Ks;
        false ->
            Cl = al_car(Rcls),
            xa_air_l_cw_push_case_rev(
                al_cdr(Rcls),
                Env,
                case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xa_air_proper_list_p(Cl)))) of
                    true -> al_cons([push, none], Ks);
                    false -> xa_air_l_cw_push_seq(al_cdr(Cl), Env, Ks)
                end
            )
    end.

%% True when some `case` clause is a `t`/`else` default.
xa_air_l_cw_case_has_def(Cls) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Cls)) andalso al_truthy(xa_air_l_is_case_default_p(al_car(al_car(Cls))))) of
            true -> true;
            false -> xa_air_l_cw_case_has_def(al_cdr(Cls))
        end
    end.

%% Evaluate the next `let*` binding's right-hand side (bound by a `lets` frame), or queue the body once all are bound.
xa_air_l_cw_lets_step(Bs, Body, Env, Ks, Vs, Ctx) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> xa_air_l_cw_run(xa_air_l_cw_push_seq(Body, Env, Ks), Vs, Ctx);
        false ->
            B0 = case (is_list(Bs) andalso Bs =/= []) of
                true -> xa_air_l_let_bind_name(al_car(Bs));
                false -> nil
            end,
            case (B0 =:= nil orelse B0 =:= []) of
                true -> xa_air_l_cw_run(Ks, al_cons(none, Vs), Ctx);
                false -> xa_air_l_cw_ev(al_nth(1, B0), Env, al_cons([lets, al_car(B0), al_cdr(Bs), Body, Env], Ks), Vs, Ctx)
            end
    end.

%% Queue the next `->>` step as a call whose last argument is the threaded value already on the kind stack, resolving
%% the step head like `xa-air-l-eval-thread-step`.
xa_air_l_cw_thread(Steps, Env, Ks, Vs, Ctx) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> xa_air_l_cw_run(Ks, Vs, Ctx);
        false ->
            Step = al_car(Steps),
            case ((is_list(Step) andalso Step =/= []) andalso (not al_truthy(xa_air_proper_list_p(Step)))) of
                true -> xa_air_l_cw_run(Ks, al_cons(none, xa_air_l_cw_drop(Vs, 1)), Ctx);
                false ->
                    Hd = case (is_list(Step) andalso Step =/= []) of
                        true -> al_car(Step);
                        false -> Step
                    end,
                    Eargs = case (is_list(Step) andalso Step =/= []) of
                        true -> al_cdr(Step);
                        false -> nil
                    end,
                    Argc = al_wrap((xa_list_len(Eargs) + 1)),
                    K1 = al_cons([thread, al_cdr(Steps), Env], Ks),
                    case ((Hd =:= nil orelse Hd =:= []) orelse (not is_atom(Hd))) of
                        true ->
                            xa_air_l_cw_run(
                                xa_air_l_cw_push_args(al_cons(Hd, Eargs), Env, al_cons([popn, al_wrap((Argc + 1)), none], K1)),
                                Vs,
                                Ctx
                            );
                        false ->
                            Hn = al_str(Hd),
                            case maps:is_key(Hd, al_car(Env)) of
                                true -> xa_air_l_cw_run(xa_air_l_cw_push_args(Eargs, Env, al_cons([popn, Argc, none], K1)), Vs, Ctx);
                                false -> case al_truthy(xa_bi_alias_p(Hn)) of
                                    true -> xa_air_l_cw_run(
                                        xa_air_l_cw_push_args(Eargs, Env, al_cons([bit, xa_bi_name(Hn), Argc], K1)),
                                        Vs,
                                        Ctx
                                    );
                                    false -> case al_truthy(xa_sb_has_p(Hn, al_at(Ctx, 1))) of
                                        true -> case (Argc =:= al_nth(0, xa_sb_get_val(Hn, al_at(Ctx, 1)))) of
                                            true -> xa_air_l_cw_run(xa_air_l_cw_push_args(Eargs, Env, al_cons([callt, Hn, Argc], K1)), Vs, Ctx);
                                            false ->
                                                xa_air_l_cw_run(
                                                    xa_air_l_cw_push_args(Eargs, Env, al_cons([popn, Argc, none], K1)),
                                                    Vs,
                                                    xa_air_l_cw_escape(Hn, Ctx)
                                                )
                                        end;
                                        false -> xa_air_l_cw_run(xa_air_l_cw_push_args(Eargs, Env, al_cons([bit, Hn, Argc], K1)), Vs, Ctx)
                                    end
                                end
                            end
                    end
            end
    end.

%% Queue a call whose head symbol resolves like `xa-air-l-plan-call-opts`: `__xa_b_` alias, lexical closure, user
%% function (a direct call site, or an escape on an arity mismatch), then builtin.
xa_air_l_cw_ev_call(Hd, Args, Argc, Env, Ks, Vs, Ctx) ->
    case maps:is_key(Hd, al_car(Env)) of
        true -> xa_air_l_cw_run(xa_air_l_cw_push_args(Args, Env, al_cons([popn, Argc, none], Ks)), Vs, Ctx);
        false ->
            Hn = al_str(Hd),
            C0 = case (al_len(Hn) > 0) of
                true -> al_at(Hn, 0);
                false -> 0
            end,
            IsAl = case (C0 =:= 95) of true -> xa_bi_alias_p(Hn); false -> nil end,
            case (((Hd =:= vec) orelse (al_truthy(IsAl) andalso (Hd =:= '__xa_b_vec'))) andalso
                (al_truthy(IsAl) orelse (not al_truthy(xa_sb_has_p(Hn, al_at(Ctx, 1))))) andalso
                (not al_null(xa_air_l_cw_vec_lit_kind(Args, Argc)))) of
                true -> xa_air_l_cw_run(
                    xa_air_l_cw_push_args(Args, Env, al_cons([popn, Argc, xa_air_l_cw_vec_lit_kind(Args, Argc)], Ks)),
                    Vs,
                    Ctx
                );
                false -> case al_truthy(IsAl) of
                    true -> xa_air_l_cw_run(
                        xa_air_l_cw_push_args(Args, Env, al_cons(xa_rec_cw_bi_frame(xa_bi_name(Hn), Args, Argc), Ks)),
                        Vs,
                        Ctx
                    );
                    false -> Sig = xa_sb_get_val(Hn, al_at(Ctx, 1)),
                    case (Sig =:= nil orelse Sig =:= []) of
                        true -> xa_air_l_cw_run(
                            xa_air_l_cw_push_args(Args, Env, al_cons(xa_rec_cw_bi_frame(Hn, Args, Argc), Ks)),
                            Vs,
                            Ctx
                        );
                        false -> case (Argc =:= al_nth(0, Sig)) of
                            true -> xa_air_l_cw_run(xa_air_l_cw_push_args(Args, Env, al_cons([call, Hn, Argc, Sig], Ks)), Vs, Ctx);
                            false -> xa_air_l_cw_run(
                                xa_air_l_cw_push_args(Args, Env, al_cons([popn, Argc, none], Ks)),
                                Vs,
                                xa_air_l_cw_escape(Hn, Ctx)
                            )
                        end
                    end
                end
            end
    end.

%% Element count of a proper list, or -1 for an improper one (xa-air-proper-list-p and xa-list-len in one pass).
% -spec xa_air_l_cw_plen(any(), integer()) -> integer().
xa_air_l_cw_plen(Xs, N) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> N;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xa_air_l_cw_plen(al_cdr(Xs), al_wrap((N + 1)));
            false -> -1
        end
    end.

%% Dispatch a list form, mirroring the special forms of `xa-air-l-eval-call` (anything malformed yields `'none`, since
%% lowering rejects it anyway). `e` is a pair, so it is a proper list exactly when its argument list is.
xa_air_l_cw_ev_list(E, Env, Ks, Vs, Ctx) ->
    xa_air_l_cw_ev_form(E, xa_air_l_cw_plen(al_cdr(E), 0), Env, Ks, Vs, Ctx).

%% xa-air-l-cw-ev-list for a form with argument count `argc` (-1 for an improper list).
xa_air_l_cw_ev_form(E, Argc, Env, Ks, Vs, Ctx) ->
    case (Argc < 0) of
        true -> xa_air_l_cw_run(Ks, al_cons(none, Vs), Ctx);
        false ->
            Hd = al_car(E),
            Args = al_cdr(E),
            case (not is_atom(Hd)) of
                true -> xa_air_l_cw_run(
                    xa_air_l_cw_push_args(E, Env, al_cons([popn, al_wrap((Argc + 1)), none], Ks)),
                    Vs,
                    Ctx
                );
                false -> case (Hd =:= 'if') of
                    true -> case ((Argc < 2) orelse (Argc > 3)) of
                        true -> xa_air_l_cw_run(Ks, al_cons(none, Vs), Ctx);
                        false ->
                            Rf = xa_air_l_cw_refine(al_nth(0, Args), Env, Ctx),
                            xa_air_l_cw_ev(
                                al_nth(0, Args),
                                Env,
                                [[pop] | [[ev, al_nth(1, Args), al_car(Rf)] | [case (Argc =:= 3) of
                                    true -> [ev, al_nth(2, Args), al_cdr(Rf)];
                                    false -> [push, "nil"]
                                end | al_cons([join, 2], Ks)]]],
                                Vs,
                                Ctx
                            )
                    end;
                    false -> case (Hd =:= 'let') of
                        true -> Sp = case (is_list(Args) andalso Args =/= []) of
                            true -> xa_air_l_cw_let_split(al_car(Args), nil, nil);
                            false -> bad
                        end,
                        case (Sp =:= bad) of
                            true -> xa_air_l_cw_run(Ks, al_cons(none, Vs), Ctx);
                            false ->
                                xa_air_l_cw_run(
                                    xa_air_l_cw_push_args(al_cdr(Sp), Env, al_cons([letb, al_car(Sp), al_cdr(Args), Env], Ks)),
                                    Vs,
                                    Ctx
                                )
                        end;
                        false -> case (Hd =:= 'let*') of
                            true -> case ((is_list(Args) andalso Args =/= []) andalso al_truthy(xa_air_proper_list_p(al_car(Args)))) of
                                true -> xa_air_l_cw_lets_step(al_car(Args), al_cdr(Args), Env, Ks, Vs, Ctx);
                                false -> xa_air_l_cw_run(Ks, al_cons(none, Vs), Ctx)
                            end;
                            false -> case (Hd =:= 'cond') of
                                true -> Hasdef = xa_air_l_cw_cond_has_def(Args, Env, al_at(Ctx, 1)),
                                Tail = case al_truthy(Hasdef) of
                                    true -> al_cons([join, Argc], Ks);
                                    false -> [[push, "nil"] | al_cons([join, al_wrap((Argc + 1))], Ks)]
                                end,
                                xa_air_l_cw_run(xa_air_l_cw_push_cond_rev(lists:reverse(Args), Env, Ctx, Tail), Vs, Ctx);
                                false -> case (Hd =:= quote) of
                                    true -> xa_air_l_cw_run(
                                        Ks,
                                        al_cons(case (Argc =:= 1) of
                                            true -> xa_air_l_cw_datum_kind(al_car(Args));
                                            false -> none
                                        end, Vs),
                                        Ctx
                                    );
                                    false -> case (Hd =:= 'and') of
                                        true -> case (Args =:= nil orelse Args =:= []) of
                                            true -> xa_air_l_cw_run(Ks, al_cons("symbol", Vs), Ctx);
                                            false -> case al_null(al_cdr(Args)) of
                                                true -> xa_air_l_cw_ev(al_car(Args), Env, Ks, Vs, Ctx);
                                                false -> xa_air_l_cw_run(
                                                    xa_air_l_cw_push_scoped_rev(
                                                        xa_air_l_cw_and_scopes(Args, Env, Ctx, nil),
                                                        [[push, "nil"] | al_cons([join, 2], Ks)],
                                                        true
                                                    ),
                                                    Vs,
                                                    Ctx
                                                )
                                            end
                                        end;
                                        false -> case (Hd =:= 'or') of
                                            true -> case (Args =:= nil orelse Args =:= []) of
                                                true -> xa_air_l_cw_run(Ks, al_cons("nil", Vs), Ctx);
                                                false ->
                                                    xa_air_l_cw_run(
                                                        xa_air_l_cw_push_or_rev(lists:reverse(Args), Env, al_cons([join, Argc], Ks), true),
                                                        Vs,
                                                        Ctx
                                                    )
                                            end;
                                            false -> case ((Hd =:= progn) orelse (Hd =:= 'with-arena')) of
                                                true -> xa_air_l_cw_run(xa_air_l_cw_push_seq(Args, Env, Ks), Vs, Ctx);
                                                false -> case (Hd =:= 'case') of
                                                    true -> case (Argc < 1) of
                                                        true -> xa_air_l_cw_run(Ks, al_cons(none, Vs), Ctx);
                                                        false ->
                                                            Cls = al_cdr(Args),
                                                            Ncl = xa_list_len(Cls),
                                                            Tail_1 = case al_truthy(xa_air_l_cw_case_has_def(Cls)) of
                                                                true -> al_cons([join, Ncl], Ks);
                                                                false -> [[push, "nil"] | al_cons([join, al_wrap((Ncl + 1))], Ks)]
                                                            end,
                                                            xa_air_l_cw_ev(
                                                                al_car(Args),
                                                                Env,
                                                                al_cons([pop], xa_air_l_cw_push_case_rev(lists:reverse(Cls), Env, Tail_1)),
                                                                Vs,
                                                                Ctx
                                                            )
                                                    end;
                                                    false -> case (Hd =:= '__xa_vec_lit') of
                                                        true -> K = case ((Argc >= 1) andalso
                                                            is_number(al_car(Args)) andalso
                                                            (not is_float(al_car(Args))) andalso
                                                            al_truthy(xa_air_l_fixnum_fits(al_car(Args)))) of
                                                            true -> [r, al_car(Args), al_car(Args), Argc];
                                                            false -> [s, tup, Argc]
                                                        end,
                                                        xa_air_l_cw_run(Ks, al_cons(K, Vs), Ctx);
                                                        false -> case (Hd =:= '__xa_uniq') of
                                                            true -> case (Argc >= 2) of
                                                                true -> xa_air_l_cw_ev(al_nth(1, Args), Env, Ks, Vs, Ctx);
                                                                false -> xa_air_l_cw_run(Ks, al_cons(none, Vs), Ctx)
                                                            end;
                                                            false -> case (Hd =:= lambda) of
                                                                true -> case ((Argc < 2) orelse (not al_truthy(xa_air_proper_list_p(al_car(Args))))) of
                                                                    true -> xa_air_l_cw_run(Ks, al_cons(none, Vs), Ctx);
                                                                    false ->
                                                                        Lsq = xa_air_l_scan_setq_names(al_cdr(Args)),
                                                                        Lvm = case (Lsq =:= nil orelse Lsq =:= []) of
                                                                            true -> al_car(Env);
                                                                            false -> xa_air_l_cw_forget(maps:keys(Lsq), al_car(Env))
                                                                        end,
                                                                        Br = xa_air_l_cw_bind_unknown(al_car(Args), al_cons(Lvm, Lsq), Ctx),
                                                                        xa_air_l_cw_run(
                                                                            xa_air_l_cw_push_seq(al_cdr(Args), al_car(Br), al_cons([popn, 1, "closure"], Ks)),
                                                                            Vs,
                                                                            al_cdr(Br)
                                                                        )
                                                                end;
                                                                false -> case (Hd =:= values) of
                                                                    true -> xa_air_l_cw_run(xa_air_l_cw_push_args(Args, Env, al_cons([values, Argc], Ks)), Vs, Ctx);
                                                                    false -> case ((Hd =:= 'mv-let') orelse (Hd =:= bind)) of
                                                                        true -> case ((Argc < 2) orelse (not al_truthy(xa_air_proper_list_p(al_car(Args))))) of
                                                                            true -> xa_air_l_cw_run(Ks, al_cons(none, Vs), Ctx);
                                                                            false ->
                                                                                xa_air_l_cw_ev(
                                                                                    al_nth(1, Args),
                                                                                    Env,
                                                                                    al_cons([mvbind, al_car(Args), al_cdr(al_cdr(Args)), Env], Ks),
                                                                                    Vs,
                                                                                    Ctx
                                                                                )
                                                                        end;
                                                                        false -> case (Hd =:= '->>') of
                                                                            true -> case (Argc < 1) of
                                                                                true -> xa_air_l_cw_run(Ks, al_cons(none, Vs), Ctx);
                                                                                false -> xa_air_l_cw_ev(al_car(Args), Env, al_cons([thread, al_cdr(Args), Env], Ks), Vs, Ctx)
                                                                            end;
                                                                            false -> case (Hd =:= '__xa_setq') of
                                                                                true -> case (Argc =:= 2) of
                                                                                    true -> xa_air_l_cw_ev(al_nth(1, Args), Env, al_cons([popn, 1, none], Ks), Vs, Ctx);
                                                                                    false -> xa_air_l_cw_run(Ks, al_cons(none, Vs), Ctx)
                                                                                end;
                                                                                false -> case ((Hd =:= '__xa_raw_f64_struct') orelse (Hd =:= '__xa_raw_i64_struct')) of
                                                                                    true -> case (Argc < 1) of
                                                                                        true -> xa_air_l_cw_run(Ks, al_cons(none, Vs), Ctx);
                                                                                        false ->
                                                                                            xa_air_l_cw_run(
                                                                                                xa_air_l_cw_push_args(
                                                                                                    al_cdr(Args),
                                                                                                    Env,
                                                                                                    al_cons([popn, al_wrap((Argc - 1)), xa_air_l_cw_raw_ctor_kind((Hd =:= '__xa_raw_f64_struct'), Args, Argc)], Ks)
                                                                                                ),
                                                                                                Vs,
                                                                                                Ctx
                                                                                            )
                                                                                    end;
                                                                                    false -> case (Hd =:= '__xa_raw_f64_ref') of
                                                                                        true -> case (Argc =:= 2) of
                                                                                            true -> xa_air_l_cw_run(xa_air_l_cw_push_args(Args, Env, al_cons([rawref, al_nth(1, Args)], Ks)), Vs, Ctx);
                                                                                            false -> xa_air_l_cw_run(Ks, al_cons(none, Vs), Ctx)
                                                                                        end;
                                                                                        false -> case ((Hd =:= '__xa_while') orelse
                                                                                            (Hd =:= '__xa_raw_i64_ref') orelse
                                                                                            (Hd =:= '__xa_plain_vec_p') orelse
                                                                                            (Hd =:= '__xa_raw_f64_struct_p') orelse
                                                                                            (Hd =:= '__xa_raw_i64_struct_p') orelse
                                                                                            (Hd =:= '__xa_lam_ret')) of
                                                                                            true -> xa_air_l_cw_run(xa_air_l_cw_push_args(Args, Env, al_cons([popn, Argc, none], Ks)), Vs, Ctx);
                                                                                            false -> case (Hd =:= 'catch-return') of
                                                                                                true -> xa_air_l_cw_run(xa_air_l_cw_push_seq(Args, Env, al_cons([popn, 1, none], Ks)), Vs, Ctx);
                                                                                                false -> case (Hd =:= 'return-val') of
                                                                                                    true -> xa_air_l_cw_run(xa_air_l_cw_push_args(Args, Env, al_cons([popn, Argc, bot], Ks)), Vs, Ctx);
                                                                                                    false -> case ((Hd =:= def) orelse
                                                                                                        (Hd =:= 'def-') orelse
                                                                                                        (Hd =:= defun) orelse
                                                                                                        (Hd =:= 'defun-local') orelse
                                                                                                        (Hd =:= export)) of
                                                                                                        true -> xa_air_l_cw_run(Ks, al_cons(none, Vs), Ctx);
                                                                                                        false -> xa_air_l_cw_ev_call(Hd, Args, Argc, Env, Ks, Vs, Ctx)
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

%% Evaluate one AST expression of the closed-world walk: push its kind, or the frames computing it, and resume.
xa_air_l_cw_ev(E, Env, Ks, Vs, Ctx) ->
    case (E =:= nil orelse E =:= []) of
        true -> xa_air_l_cw_run(Ks, al_cons("nil", Vs), Ctx);
        false -> case is_atom(E) of
            true -> Vk = maps:get(E, al_car(Env), nil),
            case (not (Vk =:= nil orelse Vk =:= [])) of
                true -> xa_air_l_cw_run(Ks, al_cons(Vk, Vs), Ctx);
                false ->
                    R = xa_air_l_cw_sym_kind(E, Env, Ctx),
                    xa_air_l_cw_run(Ks, al_cons(al_car(R), Vs), al_cdr(R))
            end;
            false -> case (is_list(E) andalso E =/= []) of
                true -> xa_air_l_cw_ev_list(E, Env, Ks, Vs, Ctx);
                false -> xa_air_l_cw_run(Ks, al_cons(xa_air_l_cw_datum_kind(E), Vs), Ctx)
            end
        end
    end.

%% Elementwise AND of a candidate's guard proofs with whether each argument kind satisfies its parameter's guard.
xa_air_l_cw_and_proofs(Pg, Kinds, Old, Acc) ->
    case (Pg =:= nil orelse Pg =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ok = case (is_list(Old) andalso Old =/= []) of
                true ->
                    case al_truthy(al_car(Old)) of
                        true ->
                            case al_null(al_car(Pg)) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_air_l_cw_sat_p(
                                        case (is_list(Kinds) andalso Kinds =/= []) of
                                            true -> xa_air_l_cw_k1(al_car(Kinds));
                                            false -> none
                                        end,
                                        al_car(Pg)
                                    )
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_l_cw_and_proofs(
                al_cdr(Pg),
                case (is_list(Kinds) andalso Kinds =/= []) of
                    true -> al_cdr(Kinds);
                    false -> nil
                end,
                case (is_list(Old) andalso Old =/= []) of
                    true -> al_cdr(Old);
                    false -> nil
                end,
                al_cons(case al_truthy(Ok) of
                    true -> true;
                    false -> nil
                end, Acc)
            )
    end.

%% Record one direct call of `nm` (argument kinds `kinds`, in order) against its hypotheses and, escaped or not, its
%% guard proofs, marking a candidate called (slot 12). While logging in `xa-air-l-cw-fix`, only appends the log event.
xa_air_l_cw_record(Nm, Kinds, Ctx0) ->
    Lg = al_at(Ctx0, 7),
    case (not (Lg =:= nil orelse Lg =:= [])) of
        true ->
            case (al_truthy(xa_sb_has_p(Nm, al_at(Ctx0, 0))) orelse al_truthy(xa_cwh_elig_p(Nm, Ctx0))) of
                true -> xa_air_l_cw_ctx_set(Ctx0, 7, [log | al_cons([rec | al_cons(Nm, Kinds)], al_cdr(Lg))]);
                false -> Ctx0
            end;
        false ->
            Ctx1 = xa_cwh_note(Nm, Kinds, Ctx0),
            Cs = al_at(Ctx1, 12),
            CandP = xa_sb_has_p(Nm, al_at(Ctx1, 0)),
            Ctx = case ((not al_truthy(CandP)) orelse al_truthy(xa_sb_has_p(Nm, Cs))) of
                true -> Ctx1;
                false -> xa_air_l_cw_ctx_set(Ctx1, 12, xa_sb_put(Nm, true, Cs))
            end,
            Pg = xa_sb_get_val(Nm, al_at(Ctx, 0)),
            case (not (Pg =:= nil orelse Pg =:= [])) of
                true ->
                    Old = xa_sb_get_val(Nm, al_at(Ctx, 2)),
                    Np = xa_air_l_cw_and_proofs(Pg, Kinds, Old, nil),
                    case (Np =:= Old) of
                        true -> Ctx;
                        false -> xa_air_l_cw_ctx_set(Ctx, 2, xa_sb_put(Nm, Np, al_at(Ctx, 2)))
                    end;
                false -> Ctx
            end
    end.

%% Single-value views of a kind list (builtin arguments).
xa_air_l_cw_k1_all(Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_l_cw_k1_all(al_cdr(Ks), al_cons(xa_air_l_cw_k1(al_car(Ks)), Acc))
    end.

%% True for the builtins whose xa-air-l-cw-bi-kind result reads their argument kinds (`vec-set`, `put`, `at`) or count
%% (`list`, `vec`); every other builtin's result kind depends on its name alone.
xa_air_l_cw_bi_dep_p(Bn) ->
    ((Bn =:= "put") orelse
        (Bn =:= "at") orelse
        (Bn =:= "list") orelse
        (Bn =:= "vec") orelse
        (Bn =:= "vec-set") orelse
        (Bn =:= "cons") orelse
        (Bn =:= "cdr")).

%% Result kind of a builtin outside xa-air-l-cw-bi-dep-p through the context's per-module memo (result kinds are never
%% nil, so a nil read is a miss). Returns `(kind . ctx)`.
xa_air_l_cw_bi_memo(Bn, Ctx) ->
    Hit = xa_sb_get_val(Bn, al_at(Ctx, 8)),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> al_cons(Hit, Ctx);
        false ->
            K = xa_air_l_cw_bi_kind(Bn, 0, nil),
            al_cons(K, xa_air_l_cw_ctx_set(Ctx, 8, xa_sb_put(Bn, K, al_at(Ctx, 8))))
    end.

%% Frame interpreter of the closed-world walk over the continuation stack `ks` and kind stack `vs`, returning the final
%% `(vs . ctx)`; `ctx` is the closed-world context of xa-air-l-cw-ctx-set.
xa_air_l_cw_run(Ks, Vs, Ctx) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Vs, Ctx);
        false ->
            Fr = al_car(Ks),
            Rem = al_cdr(Ks),
            Tag = al_car(Fr),
            case (Tag =:= ev) of
                true -> D = al_cdr(Fr),
                xa_air_l_cw_ev(al_car(D), al_car(al_cdr(D)), Rem, Vs, Ctx);
                false -> case (Tag =:= evs) of
                    true -> D_1 = al_cdr(Fr),
                    Xs = al_car(D_1),
                    Env = al_cdr(D_1),
                    xa_air_l_cw_ev(
                        al_car(Xs),
                        Env,
                        case al_pairp(al_cdr(Xs)) of
                            true -> al_cons([evs | al_cons(al_cdr(Xs), Env)], Rem);
                            false -> Rem
                        end,
                        Vs,
                        Ctx
                    );
                    false -> case (Tag =:= pop) of
                        true -> xa_air_l_cw_run(Rem, al_cdr(Vs), Ctx);
                        false -> case (Tag =:= push) of
                            true -> xa_air_l_cw_run(Rem, al_cons(al_car(al_cdr(Fr)), Vs), Ctx);
                            false -> case (Tag =:= one) of
                                true -> xa_air_l_cw_run(Rem, al_cons(xa_air_l_cw_k1(al_car(Vs)), al_cdr(Vs)), Ctx);
                                false -> case (Tag =:= 'one-nonnil') of
                                    true -> xa_air_l_cw_run(Rem, al_cons(xa_air_l_cw_nonnil(al_car(Vs)), al_cdr(Vs)), Ctx);
                                    false -> case (Tag =:= popn) of
                                        true -> D_2 = al_cdr(Fr),
                                        xa_air_l_cw_run(Rem, al_cons(al_car(al_cdr(D_2)), xa_air_l_cw_drop(Vs, al_car(D_2))), Ctx);
                                        false -> case (Tag =:= join) of
                                            true -> Pr = xa_air_l_cw_pop_join(Vs, al_car(al_cdr(Fr)), bot),
                                            xa_air_l_cw_run(Rem, al_cons(al_car(Pr), al_cdr(Pr)), Ctx);
                                            false -> case (Tag =:= bi) of
                                                true -> D_3 = al_cdr(Fr),
                                                Bn = al_car(D_3),
                                                N = al_car(al_cdr(D_3)),
                                                case al_truthy(xa_air_l_cw_bi_dep_p(Bn)) of
                                                    true ->
                                                        Pr_1 = xa_air_l_cw_take(Vs, N, nil),
                                                        xa_air_l_cw_run(
                                                            Rem,
                                                            al_cons(xa_air_l_cw_bi_kind(Bn, N, xa_air_l_cw_k1_all(al_car(Pr_1), nil)), al_cdr(Pr_1)),
                                                            Ctx
                                                        );
                                                    false ->
                                                        Mk = xa_air_l_cw_bi_memo(Bn, Ctx),
                                                        xa_air_l_cw_run(Rem, al_cons(al_car(Mk), xa_air_l_cw_drop(Vs, N)), al_cdr(Mk))
                                                end;
                                                false -> case (Tag =:= bit) of
                                                    true -> case al_truthy(xa_air_l_cw_bi_dep_p(al_nth(1, Fr))) of
                                                        true ->
                                                            Pr_2 = xa_air_l_cw_take(Vs, al_wrap((al_nth(2, Fr) - 1)), nil),
                                                            Prev = case al_pairp(al_cdr(Pr_2)) of
                                                                true -> al_car(al_cdr(Pr_2));
                                                                false -> none
                                                            end,
                                                            xa_air_l_cw_run(
                                                                Rem,
                                                                al_cons(xa_air_l_cw_bi_kind(
                                                                    al_nth(1, Fr),
                                                                    al_nth(2, Fr),
                                                                    xa_air_l_cw_k1_all(xa_append_fast(al_car(Pr_2), [Prev]), nil)
                                                                ), xa_air_l_cw_drop(al_cdr(Pr_2), 1)),
                                                                Ctx
                                                            );
                                                        false ->
                                                            Mk_1 = xa_air_l_cw_bi_memo(al_nth(1, Fr), Ctx),
                                                            xa_air_l_cw_run(Rem, al_cons(al_car(Mk_1), xa_air_l_cw_drop(Vs, al_nth(2, Fr))), al_cdr(Mk_1))
                                                    end;
                                                    false -> case (Tag =:= call) of
                                                        true -> D_4 = al_cdr(Fr),
                                                        Nm = al_car(D_4),
                                                        Pr_3 = xa_air_l_cw_take(Vs, al_car(al_cdr(D_4)), nil),
                                                        Rk = xa_sb_get_val(Nm, al_at(Ctx, 4)),
                                                        xa_air_l_cw_run(
                                                            Rem,
                                                            al_cons(xa_air_l_cw_ret_kind_rk(al_car(al_cdr(al_cdr(D_4))), Rk), al_cdr(Pr_3)),
                                                            xa_air_l_cw_note_call_rk(
                                                                Nm,
                                                                (not (Rk =:= nil orelse Rk =:= [])),
                                                                xa_air_l_cw_record(Nm, al_car(Pr_3), Ctx)
                                                            )
                                                        );
                                                        false -> case (Tag =:= callt) of
                                                            true -> Pr_4 = xa_air_l_cw_take(Vs, al_wrap((al_nth(2, Fr) - 1)), nil),
                                                            Prev_1 = case al_pairp(al_cdr(Pr_4)) of
                                                                true -> al_car(al_cdr(Pr_4));
                                                                false -> none
                                                            end,
                                                            xa_air_l_cw_run(
                                                                Rem,
                                                                al_cons(xa_air_l_cw_ret_kind(al_nth(1, Fr), Ctx), xa_air_l_cw_drop(al_cdr(Pr_4), 1)),
                                                                xa_air_l_cw_note_call(
                                                                    al_nth(1, Fr),
                                                                    xa_air_l_cw_record(al_nth(1, Fr), xa_append_fast(al_car(Pr_4), [Prev_1]), Ctx)
                                                                )
                                                            );
                                                            false -> case (Tag =:= values) of
                                                                true -> Pr_5 = xa_air_l_cw_take(Vs, al_nth(1, Fr), nil),
                                                                xa_air_l_cw_run(Rem, al_cons(al_cons(mv, xa_air_l_cw_k1_all(al_car(Pr_5), nil)), al_cdr(Pr_5)), Ctx);
                                                                false -> case (Tag =:= rawref) of
                                                                    true -> Obj = xa_air_l_cw_k1(al_nth(1, Vs)),
                                                                    Idx = al_nth(1, Fr),
                                                                    xa_air_l_cw_run(
                                                                        Rem,
                                                                        al_cons(case (Obj =:= bot) of
                                                                            true -> bot;
                                                                            false -> case (not (is_number(Idx) andalso
                                                                                (not is_float(Idx)) andalso
                                                                                al_truthy(xa_air_l_fixnum_fits(Idx)) andalso
                                                                                (Idx >= 1))) of
                                                                                true -> none;
                                                                                false -> case ((Obj =:= "raw-f64-struct") orelse
                                                                                    (al_truthy(xa_air_l_cw_st_p(Obj)) andalso (xa_air_l_cw_st_base(Obj) =:= "raw-f64-struct"))) of
                                                                                    true -> "f64";
                                                                                    false -> none
                                                                                end
                                                                            end
                                                                        end, xa_air_l_cw_drop(Vs, 2)),
                                                                        Ctx
                                                                    );
                                                                    false -> case (Tag =:= letb) of
                                                                        true -> Names = al_nth(1, Fr),
                                                                        Pr_6 = xa_air_l_cw_take(Vs, xa_list_len(Names), nil),
                                                                        Br = xa_air_l_cw_bind_all(Names, al_car(Pr_6), al_nth(3, Fr), Ctx),
                                                                        xa_air_l_cw_run(xa_air_l_cw_push_seq(al_nth(2, Fr), al_car(Br), Rem), al_cdr(Pr_6), al_cdr(Br));
                                                                        false -> case (Tag =:= lets) of
                                                                            true -> Br_1 = xa_air_l_cw_bind(al_nth(1, Fr), al_car(Vs), al_nth(4, Fr), Ctx),
                                                                            xa_air_l_cw_lets_step(al_nth(2, Fr), al_nth(3, Fr), al_car(Br_1), Rem, al_cdr(Vs), al_cdr(Br_1));
                                                                            false -> case (Tag =:= mvbind) of
                                                                                true -> Br_2 = xa_air_l_cw_bind_mv(al_nth(1, Fr), al_car(Vs), al_nth(3, Fr), Ctx),
                                                                                xa_air_l_cw_run(xa_air_l_cw_push_seq(al_nth(2, Fr), al_car(Br_2), Rem), al_cdr(Vs), al_cdr(Br_2));
                                                                                false -> case (Tag =:= thread) of
                                                                                    true -> xa_air_l_cw_thread(al_nth(1, Fr), al_nth(2, Fr), Rem, Vs, Ctx);
                                                                                    false -> case ((Tag =:= rput) orelse (Tag =:= rget) orelse (Tag =:= rlit) orelse (Tag =:= vop)) of
                                                                                        true -> R = xa_rec_cw_step(Fr, Vs, Ctx),
                                                                                        xa_air_l_cw_run(Rem, al_car(R), al_cdr(R));
                                                                                        false -> xa_air_l_cw_run(Rem, Vs, Ctx)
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

%% Map each parameter's interned symbol to its runtime guard kind (unknown when unguarded or reassigned by `__xa_setq`).
% !unique: Vm: !map, -> !map
% -spec xa_air_l_cw_param_env(any(), any(), any(), map()) -> map().
xa_air_l_cw_param_env(Rnames, Pguards, Sq, Vm) ->
    case (not (is_list(Rnames) andalso Rnames =/= [])) of
        true -> Vm;
        false ->
            Nm = al_car(Rnames),
            G = case (is_list(Pguards) andalso Pguards =/= []) of
                true -> al_car(Pguards);
                false -> nil
            end,
            K = case ((G =:= nil orelse G =:= []) orelse
                ((not (Sq =:= nil orelse Sq =:= [])) andalso al_truthy(xa_sb_has_p(Nm, Sq)))) of
                true -> none;
                false -> G
            end,
            xa_air_l_cw_param_env(
                al_cdr(Rnames),
                case (is_list(Pguards) andalso Pguards =/= []) of
                    true -> al_cdr(Pguards);
                    false -> nil
                end,
                Sq,
                case al_truthy(xa_bi_alias_p(Nm)) of
                    true -> Vm;
                    false -> al_put(Vm, al_sym(Nm), K)
                end
            )
    end.

%% Mark candidates shadowed by a definition's parameter names as escaped.
xa_air_l_cw_mark_names(Rnames, Ctx) ->
    case (not (is_list(Rnames) andalso Rnames =/= [])) of
        true -> Ctx;
        false ->
            xa_air_l_cw_mark_names(
                al_cdr(Rnames),
                case is_list(al_car(Rnames)) of
                    true -> xa_air_l_cw_escape(al_car(Rnames), Ctx);
                    false -> Ctx
                end
            )
    end.

%% Walk one definition body with its parameters' guard kinds in scope, returning `(body-kind . ctx)`. `sq` is the
%% body's `__xa_setq` name set (xa-air-l-scan-setq-names), computed once so repeated fixpoint walks reuse it.
xa_air_l_cw_walk_def_sq(D, Sq, Ctx) ->
    Body = al_nth(4, D),
    Rnames = al_nth(9, D),
    Env = al_cons(xa_air_l_cw_param_env(Rnames, xa_cwh_guards(al_nth(0, D), xa_air_l_cw_guards(D), Ctx), Sq, #{}), Sq),
    R = xa_air_l_cw_run(xa_air_l_cw_push_seq(Body, Env, nil), nil, xa_air_l_cw_mark_names(Rnames, Ctx)),
    al_cons(case al_pairp(al_car(R)) of
    true -> al_car(al_car(R));
    false -> none
end, al_cdr(R)).

%% Record every definition's direct calls and escapes (the final pass, with converged return kinds); returns
%% `(ctx . body-kinds)` (a name defined twice gets the unknown kind). `sqs` lists each definition's setq name set.
xa_air_l_cw_scan_defs(Defs, Sqs, Ctx, Bks) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_cons(Ctx, Bks);
        false ->
            R = xa_air_l_cw_walk_def_sq(al_car(Defs), al_car(Sqs), Ctx),
            Nm = al_nth(0, al_car(Defs)),
            xa_air_l_cw_scan_defs(
                al_cdr(Defs),
                al_cdr(Sqs),
                al_cdr(R),
                case (not is_list(Nm)) of
                    true -> Bks;
                    false -> case al_truthy(xa_sb_has_p(Nm, Bks)) of
                        true -> xa_sb_put(Nm, none, Bks);
                        false -> xa_sb_put(Nm, al_car(R), Bks)
                    end
                end
            )
    end.

%% The setq name set (xa-air-l-scan-setq-names) of every definition body, in definition order.
xa_air_l_cw_setq_sets(Defs, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_l_cw_setq_sets(al_cdr(Defs), al_cons(xa_air_l_scan_setq_names(al_nth(4, al_car(Defs))), Acc))
    end.

%% Def records with optional field 12 (struct guard info, used only by this analysis) dropped.
xa_air_l_cw_strip_defs(Defs, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_l_cw_strip_defs(
                al_cdr(Defs),
                al_cons(xa_dws_def_keep(al_car(Defs), xa_air_l_cw_first_n(al_car(Defs), 12, nil)), Acc)
            )
    end.

%% Definitions whose call results are inferred from their bodies: neither the entry function nor return-guarded.
%% Maps each such name to `(def . setq-set)` (`sqs` lists the setq sets of `defs`).
%% Inferred definitions: every unguarded single-value def (plus `"list"`-guarded defs for proper-list refinement).
xa_air_l_cw_infer_defs(Defs, Sqs, Dm, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_cons(Dm, lists:reverse(Acc));
        false ->
            D = al_car(Defs),
            Rg = al_nth(7, D),
            ListRg = ((is_list(Rg) andalso Rg =/= []) andalso al_null(al_cdr(Rg)) andalso (al_car(Rg) =:= "list")),
            case ((not al_null(al_nth(5, D))) orelse
                ((is_list(Rg) andalso Rg =/= []) andalso (not al_truthy(ListRg))) orelse
                (not is_list(al_nth(0, D))) orelse
                al_truthy(xa_sb_has_p(al_nth(0, D), Dm))) of
                true -> xa_air_l_cw_infer_defs(al_cdr(Defs), al_cdr(Sqs), Dm, Acc);
                false ->
                    xa_air_l_cw_infer_defs(
                        al_cdr(Defs),
                        al_cdr(Sqs),
                        xa_sb_put(al_nth(0, D), al_cons(D, al_car(Sqs)), Dm),
                        al_cons(al_nth(0, D), Acc)
                    )
            end
    end.

%% Seed every inferred definition's return kind to `'bot` (least fixpoint start).
xa_air_l_cw_bot_kinds(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> xa_air_l_cw_bot_kinds(al_cdr(Names), xa_sb_put(al_car(Names), bot, Acc))
    end.

%% Push the forms of a body sequence onto the tail-self worklist as `(form . tail-p)` items: the last proper element
%% with flag `tl`, every other element (an improper tail atom included) non-tail.
xa_air_l_cw_tself_seq(Forms, Tl, Stk) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Stk;
        false -> case (not (is_list(Forms) andalso Forms =/= [])) of
            true -> al_cons([Forms], Stk);
            false -> case al_null(al_cdr(Forms)) of
                true -> al_cons(al_cons(al_car(Forms), Tl), Stk);
                false -> xa_air_l_cw_tself_seq(al_cdr(Forms), Tl, al_cons([al_car(Forms)], Stk))
            end
        end
    end.

%% Push every element of a (possibly improper) list onto the tail-self worklist as non-tail.
xa_air_l_cw_tself_all(Xs, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> al_cons([Xs], Stk);
            false -> xa_air_l_cw_tself_all(al_cdr(Xs), al_cons([al_car(Xs)], Stk))
        end
    end.

%% Push the clauses of a `cond` (test non-tail, body tail `tl`; a test-only or malformed clause wholly non-tail).
xa_air_l_cw_tself_cond(Cls, Tl, Stk) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> xa_air_l_cw_tself_all(Cls, Stk);
        false -> Cl = al_car(Cls),
        xa_air_l_cw_tself_cond(
            al_cdr(Cls),
            Tl,
            case ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xa_air_proper_list_p(Cl)) andalso
                al_pairp(al_cdr(Cl))) of
                true -> al_cons([al_car(Cl)], xa_air_l_cw_tself_seq(al_cdr(Cl), Tl, Stk));
                false -> al_cons([Cl], Stk)
            end
        )
    end.

%% Push the clauses of a `case` (literal keys skipped, body tail `tl`; a malformed clause wholly non-tail).
xa_air_l_cw_tself_case(Cls, Tl, Stk) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> xa_air_l_cw_tself_all(Cls, Stk);
        false -> Cl = al_car(Cls),
        xa_air_l_cw_tself_case(
            al_cdr(Cls),
            Tl,
            case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xa_air_proper_list_p(Cl))) of
                true -> xa_air_l_cw_tself_seq(al_cdr(Cl), Tl, Stk);
                false -> al_cons([Cl], Stk)
            end
        )
    end.

%% Worklist of xa-air-l-cw-tail-self-p over `(form . tail-p)` items; nil at the first use of `self` that is not the head
%% of a tail-position call.
xa_air_l_cw_tself_loop(Stk, Self) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            It = al_car(Stk),
            E = al_car(It),
            Tl = al_cdr(It),
            Rem = al_cdr(Stk),
            case (E =:= Self) of
                true -> nil;
                false -> case (not (is_list(E) andalso E =/= [])) of
                    true -> xa_air_l_cw_tself_loop(Rem, Self);
                    false -> Hd = al_car(E),
                    Args = al_cdr(E),
                    Argc = xa_air_l_cw_plen(Args, 0),
                    case (Argc < 0) of
                        true -> xa_air_l_cw_tself_loop(xa_air_l_cw_tself_all(E, Rem), Self);
                        false -> case (Hd =:= Self) of
                            true -> case al_truthy(Tl) of
                                true -> xa_air_l_cw_tself_loop(xa_air_l_cw_tself_all(Args, Rem), Self);
                                false -> nil
                            end;
                            false -> case (Hd =:= quote) of
                                true -> xa_air_l_cw_tself_loop(Rem, Self);
                                false -> case ((Hd =:= 'if') andalso ((Argc =:= 2) orelse (Argc =:= 3))) of
                                    true -> xa_air_l_cw_tself_loop(
                                        al_cons([al_car(Args)], xa_air_l_cw_tself_seq_all(al_cdr(Args), Tl, Rem)),
                                        Self
                                    );
                                    false -> case (Hd =:= 'cond') of
                                        true -> xa_air_l_cw_tself_loop(xa_air_l_cw_tself_cond(Args, Tl, Rem), Self);
                                        false -> case ((Hd =:= 'case') andalso (Argc >= 1)) of
                                            true -> xa_air_l_cw_tself_loop(al_cons([al_car(Args)], xa_air_l_cw_tself_case(al_cdr(Args), Tl, Rem)), Self);
                                            false -> case (((Hd =:= 'let') orelse (Hd =:= 'let*')) andalso (Argc >= 1)) of
                                                true -> xa_air_l_cw_tself_loop(
                                                    xa_air_l_cw_tself_binds(al_car(Args), xa_air_l_cw_tself_seq(al_cdr(Args), Tl, Rem)),
                                                    Self
                                                );
                                                false -> case (((Hd =:= 'mv-let') orelse (Hd =:= bind)) andalso (Argc >= 2)) of
                                                    true -> xa_air_l_cw_tself_loop(
                                                        xa_air_l_cw_tself_all(
                                                            al_car(Args),
                                                            al_cons([al_nth(1, Args)], xa_air_l_cw_tself_seq(al_cdr(al_cdr(Args)), Tl, Rem))
                                                        ),
                                                        Self
                                                    );
                                                    false -> case ((Hd =:= progn) orelse (Hd =:= 'with-arena') orelse (Hd =:= 'and') orelse (Hd =:= 'or')) of
                                                        true -> xa_air_l_cw_tself_loop(xa_air_l_cw_tself_seq(Args, Tl, Rem), Self);
                                                        false -> xa_air_l_cw_tself_loop(xa_air_l_cw_tself_all(E, Rem), Self)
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

%% Push every element of each `let` binding (name, type and right-hand side alike) onto the tail-self worklist as
%% non-tail, so a binding is never mistaken for a form headed by its name.
xa_air_l_cw_tself_binds(Bs, Stk) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> case (Bs =:= nil orelse Bs =:= []) of
            true -> Stk;
            false -> al_cons([Bs], Stk)
        end;
        false -> case al_pairp(al_car(Bs)) of
            true -> xa_air_l_cw_tself_binds(al_cdr(Bs), xa_air_l_cw_tself_all(al_car(Bs), Stk));
            false -> xa_air_l_cw_tself_binds(al_cdr(Bs), al_cons([al_car(Bs)], Stk))
        end
    end.

%% Push every element of a list onto the tail-self worklist with flag `tl` (both `if` branches).
xa_air_l_cw_tself_seq_all(Xs, Tl, Stk) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_air_l_cw_tself_seq_all(al_cdr(Xs), Tl, al_cons(al_cons(al_car(Xs), Tl), Stk));
        false -> Stk
    end.

%% True when every occurrence of definition `nm`'s name in its body heads a call in tail position. The walk then joins
%% the definition's own kind into the body kind and nowhere else (no argument, binding or test sees it), so when the
%% new kind `nk` is single-valued (every joined kind then is: an `mv` operand keeps a join `mv` unless `'none` absorbs
%% it) the semilattice laws give `F(nk) = F(old) = nk`: a re-walk caused only by that change logs the same body kind
%% and events and changes nothing, so xa-air-l-cw-fix skips it.
xa_air_l_cw_tail_self_p(Nm, Body) ->
    xa_air_l_cw_tself_loop(xa_air_l_cw_tself_seq(Body, true, nil), al_sym(Nm)).

%% Copy of a name list without `nm`.
xa_air_l_cw_drop_name(Names, Nm, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Names) =:= Nm) of
            true -> xa_air_l_cw_drop_name(al_cdr(Names), Nm, Acc);
            false -> xa_air_l_cw_drop_name(al_cdr(Names), Nm, al_cons(al_car(Names), Acc))
        end
    end.

%% Queue each caller in a caller set that is not already queued; returns `(queue . queued-set)`.
xa_air_l_cw_enqueue(Names, Q, Qs) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Q, Qs);
        false -> case al_truthy(xa_sb_has_p(al_car(Names), Qs)) of
            true -> xa_air_l_cw_enqueue(al_cdr(Names), Q, Qs);
            false -> xa_air_l_cw_enqueue(al_cdr(Names), al_cons(al_car(Names), Q), xa_sb_put(al_car(Names), true, Qs))
        end
    end.

%% Worklist least fixpoint of the inferred return kinds: reverses backward-BFS incremental queues (non-empty `logs`) so
%% seeded callees converge before their callers, preserving the unique monotone least fixpoint.
xa_air_l_cw_fix(Q, Qs, Dm, Ctx, Fuel, Logs) ->
    xa_air_l_cw_fix_loop(
        case (al_len(Logs) > 0) of
            true -> lists:reverse(Q);
            false -> Q
        end,
        Qs,
        Dm,
        Ctx,
        Fuel,
        Logs
    ).

%% Replays one walk's escape and call events (xa-air-l-cw-escape / xa-air-l-cw-record, in walk order) into `ctx`.
xa_air_l_cw_replay(Evs, Ctx) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> Ctx;
        false -> case (al_car(al_car(Evs)) =:= esc) of
            true -> xa_air_l_cw_replay(al_cdr(Evs), xa_air_l_cw_escape(al_cdr(al_car(Evs)), Ctx));
            false -> xa_air_l_cw_replay(
                al_cdr(Evs),
                xa_air_l_cw_record(al_car(al_cdr(al_car(Evs))), al_cdr(al_cdr(al_car(Evs))), Ctx)
            )
        end
    end.

%% xa-air-l-cw-scan-defs reusing the fixpoint: when the worklist drains, the last walk of every inferred definition
%% already saw the final return kinds (any later change would have re-queued it), so its body kind and its escape and
%% call events equal those of a fresh walk, and replaying the events in definition order reproduces the scan. Other
%% definitions (entry, return-guarded, a repeated name) are walked as before.
xa_air_l_cw_scan_logged(Defs, Sqs, Dm, Logs, Ctx, Bks) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_cons(Ctx, Bks);
        false ->
            D = al_car(Defs),
            Nm = al_nth(0, D),
            Lg = case is_list(Nm) of
                true -> xa_sb_get_val(Nm, Logs);
                false -> nil
            end,
            De = case (Lg =:= nil orelse Lg =:= []) of
                true -> nil;
                false -> xa_sb_get_val(Nm, Dm)
            end,
            R = case ((is_list(De) andalso De =/= []) andalso (al_car(De) =:= D)) of
                true -> al_cons(al_car(Lg), xa_air_l_cw_replay(al_cdr(Lg), Ctx));
                false -> xa_air_l_cw_walk_def_sq(D, al_car(Sqs), Ctx)
            end,
            xa_air_l_cw_scan_logged(
                al_cdr(Defs),
                al_cdr(Sqs),
                Dm,
                Logs,
                al_cdr(R),
                case (not is_list(Nm)) of
                    true -> Bks;
                    false -> case al_truthy(xa_sb_has_p(Nm, Bks)) of
                        true -> xa_sb_put(Nm, none, Bks);
                        false -> xa_sb_put(Nm, al_car(R), Bks)
                    end
                end
            )
    end.

%% Map every inferred return kind to unknown.
xa_air_l_cw_none_kinds(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> xa_air_l_cw_none_kinds(al_cdr(Names), xa_sb_put(al_car(Names), none, Acc))
    end.

%% Names the runtime or toolchain may invoke directly (stdlib hooks, `pvec` helpers, the CLI entry, `__xa_b_` aliases).
% -spec xa_air_l_cw_hook_name_p(string()) -> boolean().
xa_air_l_cw_hook_name_p(Nm) ->
    case xa_bi_alias_p(Nm) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (((al_len(Nm) >= 7) andalso (al_sub(Nm, 0, 7) =:= "xa-std-")) orelse
                ((al_len(Nm) >= 4) andalso (al_sub(Nm, 0, 4) =:= "pvec")) orelse
                (Nm =:= "xa-cli-main"))
    end.

%% A definition's parameter guard kinds: scalar `h.check` kinds, plus struct kinds for parameters whose struct guard
%% wraps the body (def field 12, `(body3r use-params ptypes sdescs)`, present only for struct-guarded definitions).
xa_air_l_cw_guards(D) ->
    Sg = case (xa_list_len(D) > 12) of
        true -> al_nth(12, D);
        false -> nil
    end,
    case (Sg =:= nil orelse Sg =:= []) of
        true -> al_nth(6, D);
        false -> xa_air_l_cw_guards_loop(al_nth(6, D), al_nth(3, Sg), nil)
    end.

%% Zip scalar parameter guards with struct guard descriptors (a scalar guard wins; there is never both).
xa_air_l_cw_guards_loop(Pg, Sd, Acc) ->
    case ((Pg =:= nil orelse Pg =:= []) andalso (Sd =:= nil orelse Sd =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            G = case (is_list(Pg) andalso Pg =/= []) of
                true -> al_car(Pg);
                false -> nil
            end,
            D = case (is_list(Sd) andalso Sd =/= []) of
                true -> al_car(Sd);
                false -> nil
            end,
            K = case (not (G =:= nil orelse G =:= [])) of
                true -> G;
                false -> case (D =:= nil orelse D =:= []) of
                    true -> nil;
                    false -> Dk = xa_air_l_cw_desc_kind(D),
                    case (Dk =:= none) of
                        true -> nil;
                        false -> Dk
                    end
                end
            end,
            xa_air_l_cw_guards_loop(
                case (is_list(Pg) andalso Pg =/= []) of
                    true -> al_cdr(Pg);
                    false -> nil
                end,
                case (is_list(Sd) andalso Sd =/= []) of
                    true -> al_cdr(Sd);
                    false -> nil
                end,
                al_cons(K, Acc)
            )
    end.

%% Candidates: non-entry `def-` functions (never hook names, never named by an explicit `(export ...)`, which makes
%% them resolvable by `--call`) with at least one scalar or struct parameter guard, mapped to their guard kind lists.
xa_air_l_cw_cands(Defs, Locals, Exports, Tfn, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false ->
            D = al_car(Defs),
            Nm = al_nth(0, D),
            LocalP = case is_list(Nm) of true -> xa_sb_get_val(Nm, Locals); false -> nil end,
            Keep = case al_truthy(LocalP) of
                true ->
                    (al_null(al_nth(5, D)) andalso
                        (not (Nm =:= Tfn)) andalso
                        (not al_truthy(xa_air_l_cw_hook_name_p(Nm))) andalso
                        (not al_truthy(xa_sb_has_p(Nm, Exports))) andalso
                        (not al_truthy(xa_sb_has_p(Nm, Acc))));
                false -> nil
            end,
            Guards = case al_truthy(Keep) of
                true -> xa_air_l_cw_guards(D);
                false -> nil
            end,
            xa_air_l_cw_cands(
                al_cdr(Defs),
                Locals,
                Exports,
                Tfn,
                case (al_truthy(Keep) andalso
                    (al_truthy(xa_air_l_has_nonnil_p(Guards)) orelse al_pairp(al_nth(7, D)))) of
                    true -> xa_sb_put(Nm, Guards, Acc);
                    false -> Acc
                end
            )
    end.

%% Set of the explicitly exported function names (`(export ...)` entries, as strings).
xa_air_l_cw_export_set(Names, Acc) ->
    case (not (is_list(Names) andalso Names =/= [])) of
        true -> Acc;
        false -> case is_list(al_car(Names)) of
            true -> xa_air_l_cw_export_set(al_cdr(Names), xa_sb_put(al_car(Names), true, Acc));
            false -> case (is_atom(al_car(Names)) andalso (not al_null(al_car(Names)))) of
                true -> xa_air_l_cw_export_set(al_cdr(Names), xa_sb_put(al_str(al_car(Names)), true, Acc));
                false -> xa_air_l_cw_export_set(al_cdr(Names), Acc)
            end
        end
    end.

%% Seed every candidate's guard proofs to all-true (one slot per parameter).
xa_air_l_cw_init_proofs(Names, Cands, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            xa_air_l_cw_init_proofs(
                al_cdr(Names),
                Cands,
                xa_sb_put(al_car(Names), xa_air_l_cw_trues(xa_sb_get_val(al_car(Names), Cands), nil), Acc)
            )
    end.

%% One `t` per element of `xs`.
xa_air_l_cw_trues(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_air_l_cw_trues(al_cdr(Xs), al_cons(true, Acc))
    end.

%% Imported fact for guard kind `g`: `fix`, `(kind K)` for a concrete AIR kind, or nil for the `int`/`list`/`number`
%% unions, whose values span several kinds (a fixnum-only `fix` fact on an `int` would let a BigInt be read as one).
xa_air_l_cw_kind_fact(G) ->
    case (G =:= "fix") of
        true -> "fix";
        false -> case al_truthy(xa_air_l_gk_int_p(G)) of
            true -> nil;
            false -> case (not al_null(xa_air_kind_info(G))) of
                true -> ["kind", G];
                false -> nil
            end
        end
    end.

%% Drop each proven guard of the guard kinds `cg` (a nil slot in the scalar guards `pg`; a struct/tuple/opt guard is
%% dropped by `xa-air-l-cw-rewrap-body`) and move its AIR kind onto the parameter spec as a fact (none for nullable `O`);
%% returns `(params . pguards)`.
xa_air_l_cw_rewrite_params(Ps, Cg, Pg, Proofs, Pacc, Gacc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(lists:reverse(Pacc), lists:reverse(Gacc));
        false ->
            P = al_car(Ps),
            G = case (is_list(Cg) andalso Cg =/= []) of
                true -> al_car(Cg);
                false -> nil
            end,
            Ok = case (not (G =:= nil orelse G =:= [])) of
                true ->
                    case (is_list(Proofs) andalso Proofs =/= []) of true -> al_car(Proofs); false -> nil end;
                false -> nil
            end,
            F = case (not al_truthy(Ok)) of
                true -> nil;
                false -> case is_list(G) of
                    true -> xa_air_l_cw_kind_fact(G);
                    false -> case al_truthy(xa_air_l_cw_opt_p(G)) of
                        true -> nil;
                        false -> xa_air_l_cw_kind_fact(xa_air_l_cw_st_base(G))
                    end
                end
            end,
            xa_air_l_cw_rewrite_params(
                al_cdr(Ps),
                case (is_list(Cg) andalso Cg =/= []) of
                    true -> al_cdr(Cg);
                    false -> nil
                end,
                case (is_list(Pg) andalso Pg =/= []) of
                    true -> al_cdr(Pg);
                    false -> nil
                end,
                case (is_list(Proofs) andalso Proofs =/= []) of
                    true -> al_cdr(Proofs);
                    false -> nil
                end,
                al_cons(case (F =:= nil orelse F =:= []) of
                    true -> P;
                    false -> [al_nth(0, P), al_nth(1, P), [F]]
                end, Pacc),
                al_cons(case (al_truthy(Ok) orelse (not (is_list(Pg) andalso Pg =/= []))) of
                    true -> nil;
                    false -> al_car(Pg)
                end, Gacc)
            )
    end.

%% Per-parameter flags: a struct/tuple/opt guard kind proven at every call site (its body-wrapping guard is dropped).
xa_air_l_cw_st_drops(Cg, Proofs, Acc) ->
    case (Cg =:= nil orelse Cg =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_l_cw_st_drops(
                al_cdr(Cg),
                case (is_list(Proofs) andalso Proofs =/= []) of
                    true -> al_cdr(Proofs);
                    false -> nil
                end,
                al_cons(case (al_truthy(xa_air_l_cw_st_p(al_car(Cg))) orelse
                    al_truthy(xa_air_l_cw_opt_p(al_car(Cg))) orelse
                    al_truthy(xa_rec_cw_k_p(al_car(Cg)))) of
                    true ->
                        case (is_list(Proofs) andalso Proofs =/= []) of
                            true ->
                                case al_truthy(al_car(Proofs)) of true -> true; false -> nil end;
                            false -> nil
                        end;
                    false -> nil
                end, Acc)
            )
    end.

%% AIR refinement kind string for the inner type of a dropped `(O . inner)` parameter, or nil for unions
%% (the `int` union included: no single kind covers both a fixnum and a BigInt).
xa_air_l_cw_opt_refine_kind(Inner) ->
    case (Inner =:= "fix") of
        true -> "fix";
        false -> case al_truthy(xa_air_l_gk_int_p(Inner)) of
            true -> nil;
            false -> case is_list(Inner) of
                true -> case (not al_null(xa_air_kind_info(Inner))) of
                    true -> Inner;
                    false -> nil
                end;
                false -> case (al_truthy(xa_air_l_cw_st_p(Inner)) orelse al_truthy(xa_rec_cw_k_p(Inner))) of
                    true -> xa_air_l_cw_st_base(Inner);
                    false -> nil
                end
            end
        end
    end.

%% Build extra `kst` entries for CW-dropped plain-vec (`(pn 104 len)`, plus `(pn 'st (nf . tag))` for an exact boxed
%% struct) and optional (`(pn 'opt kind)`) parameters.
xa_air_l_cw_dropped_kst(Rnames, Cg, Proofs, Acc) ->
    case ((Rnames =:= nil orelse Rnames =:= []) orelse (Cg =:= nil orelse Cg =:= [])) of
        true -> Acc;
        false ->
            Pn = al_car(Rnames),
            G = al_car(Cg),
            Ok = case is_list(Pn) of
                true ->
                    case (is_list(Proofs) andalso Proofs =/= []) of true -> al_car(Proofs); false -> nil end;
                false -> nil
            end,
            Pl = case al_truthy(Ok) of
                true -> xa_air_l_cw_st_plain_len(G);
                false -> nil
            end,
            Oknd = case (al_truthy(Ok) andalso al_truthy(xa_air_l_cw_opt_p(G))) of
                true -> xa_air_l_cw_opt_refine_kind(al_cdr(G));
                false -> nil
            end,
            Sacc = case (is_number(Pl) andalso (al_car(G) =:= s) andalso (al_nth(1, G) =:= struct)) of
                true -> [[Pn, st, al_cons(al_nth(2, G), al_nth(3, G))]];
                false -> nil
            end,
            Nacc = case is_number(Pl) of
                true -> [[Pn, vs, al_cons(104, Pl)] | al_cons([Pn, 104, Pl], xa_append_fast(Sacc, Acc))];
                false -> case (not (Oknd =:= nil orelse Oknd =:= [])) of
                    true -> al_cons([Pn, opt, Oknd], Acc);
                    false -> xa_vlin_sv_cw_dropped_vs(Pn, G, Ok, Acc)
                end
            end,
            xa_air_l_cw_dropped_kst(
                al_cdr(Rnames),
                al_cdr(Cg),
                case (is_list(Proofs) andalso Proofs =/= []) of
                    true -> al_cdr(Proofs);
                    false -> nil
                end,
                Nacc
            )
    end.

%% Rebuild a body from struct guard info `(body3r use-params ptypes sdescs)` exactly as `xa-air-l-cmod-build-def` does,
%% leaving out the struct guards of the dropped parameters.
xa_air_l_cw_rewrap_body(Sgi, Drops, Cmod) ->
    Rp = xa_air_l_cmod_rev_param_types(
        al_nth(1, Sgi),
        xa_vecn_cw_drop_types(al_nth(2, Sgi), Drops, nil),
        nil,
        nil
    ),
    xa_air_l_strip_contracts(xa_vlin_wrap_param_guards(al_car(Rp), al_cdr(Rp), al_nth(0, Sgi), Cmod, al_nth(4, Sgi))).

%% True when single return guard list `rg` of a one-value definition is satisfied by its body kind `bk`.
xa_air_l_cw_ret_proven_p(Rg, Rc, Bk) ->
    case (is_list(Rg) andalso Rg =/= []) of
        true ->
            case al_null(al_cdr(Rg)) of
                true ->
                    case (Rc =:= 1) of
                        true ->
                            case (not (Bk =:= nil orelse Bk =:= [])) of
                                true ->
                                    xa_air_l_cw_sat_p(
                                        Bk,
                                        case is_list(al_car(Rg)) of
                                            true -> al_car(Rg);
                                            false -> xa_air_l_cw_desc_kind(al_car(Rg))
                                        end
                                    );
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% First `n` elements of a list.
xa_air_l_cw_first_n(Xs, N, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (N =< 0)) of
        true -> lists:reverse(Acc);
        false -> xa_air_l_cw_first_n(al_cdr(Xs), al_wrap((N - 1)), al_cons(al_car(Xs), Acc))
    end.

%% Append extra `kst` entries onto a 10..12-element def tail `(fbip-pn [kst])`.
xa_air_l_cw_append_kst(Tail, Extra) ->
    case (Extra =:= nil orelse Extra =:= []) of
        true -> Tail;
        false -> case (Tail =:= nil orelse Tail =:= []) of
            true -> [nil, Extra];
            false -> case al_null(al_cdr(Tail)) of
                true -> [al_car(Tail), Extra];
                false -> [al_car(Tail), xa_append_fast(al_nth(1, Tail), Extra)]
            end
        end
    end.

%% Rewrite non-escaped `def-` candidates (eliding proven scalar/struct/tuple/opt parameter guards and adding dropped
%% plain-vec/opt `kst` hints) and elide proven single return guards on all non-entry definitions; drops field 12.
xa_air_l_cw_rewrite_defs(Defs, Ctx, Bks, Cmod, Tfn, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Defs),
            Nm = al_nth(0, D),
            Live = case al_truthy(xa_sb_has_p(Nm, al_at(Ctx, 0))) of
                true ->
                    (not al_truthy(xa_sb_has_p(Nm, al_at(Ctx, 3))));
                false -> nil
            end,
            Pf = case al_truthy(Live) of
                true -> xa_sb_get_val(Nm, al_at(Ctx, 2));
                false -> nil
            end,
            D12 = xa_air_l_cw_first_n(D, 12, nil),
            RgElide = case al_null(al_nth(5, D)) of
                true ->
                    case (not (Nm =:= Tfn)) of
                        true ->
                            xa_air_l_cw_ret_proven_p(al_nth(7, D), al_nth(2, D), xa_sb_get_val(Nm, Bks));
                        false -> nil
                    end;
                false -> nil
            end,
            Rg = case al_truthy(RgElide) of
                true -> nil;
                false -> al_nth(7, D)
            end,
            Nd = case al_truthy(Live) of
                true -> Cg = xa_air_l_cw_guards(D),
                Pr = xa_air_l_cw_rewrite_params(al_nth(1, D), Cg, al_nth(6, D), Pf, nil, nil),
                Sgi = case (xa_list_len(D) > 12) of
                    true -> al_nth(12, D);
                    false -> nil
                end,
                Drops = xa_air_l_cw_st_drops(Cg, Pf, nil),
                Body = case ((not (Sgi =:= nil orelse Sgi =:= [])) andalso al_truthy(xa_air_l_has_nonnil_p(Drops))) of
                    true -> xa_air_l_cw_rewrap_body(Sgi, Drops, Cmod);
                    false -> al_nth(4, D)
                end,
                Ekst = xa_air_l_cw_dropped_kst(al_nth(9, D), Cg, Pf, nil),
                xa_append_fast(
                    [
                        al_nth(0, D),
                        al_car(Pr),
                        al_nth(2, D),
                        al_nth(3, D),
                        Body,
                        al_nth(5, D),
                        al_cdr(Pr),
                        Rg,
                        al_nth(8, D),
                        al_nth(9, D)
                    ],
                    xa_air_l_cw_append_kst(xa_air_l_def_tail(D12, 10), Ekst)
                );
                false -> case al_truthy(RgElide) of
                    true -> xa_append_fast(
                        [
                            al_nth(0, D),
                            al_nth(1, D),
                            al_nth(2, D),
                            al_nth(3, D),
                            al_nth(4, D),
                            al_nth(5, D),
                            al_nth(6, D),
                            nil,
                            al_nth(8, D),
                            al_nth(9, D)
                        ],
                        xa_air_l_def_tail(D12, 10)
                    );
                    false -> D12
                end
            end,
            xa_air_l_cw_rewrite_defs(al_cdr(Defs), Ctx, Bks, Cmod, Tfn, al_cons(xa_dws_def_keep(D, Nd), Acc))
    end.

%% True when an AST body contains a form the raw-return lowering does not handle (`catch-return`, `return-val`,
%% `with-arena`, `__xa_setq`, `__xa_while`) anywhere (worklist walk).
xa_air_l_rcc_body_bad_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (not al_pairp(al_car(Stk))) of
            true -> xa_air_l_rcc_body_bad_p(al_cdr(Stk));
            false -> E = al_car(Stk),
            Hd = al_car(E),
            case (is_atom(Hd) andalso
                al_truthy(begin
                    Hn = al_str(Hd),
                    ((Hn =:= "catch-return") orelse
                        (Hn =:= "return-val") orelse
                        (Hn =:= "with-arena") orelse
                        (Hn =:= "__xa_setq") orelse
                        (Hn =:= "__xa_while"))
                end)) of
                true -> true;
                false -> xa_air_l_rcc_body_bad_p(xa_air_l_rcc_push_items(E, al_cdr(Stk)))
            end
        end
    end.

%% Push the last body form of each `cond`/`case` clause (clauses with a body only).
xa_air_l_rcc_push_clauses(Cls, Stk) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false -> case (al_pairp(al_car(Cls)) andalso al_pairp(al_cdr(al_car(Cls)))) of
            true -> xa_air_l_rcc_push_clauses(al_cdr(Cls), xa_air_l_rcc_push_last(al_cdr(al_car(Cls)), Stk));
            false -> xa_air_l_rcc_push_clauses(al_cdr(Cls), Stk)
        end
    end.

%% Over-approximate the user functions an expression calls in tail position (`fn-sigs` names, shadowing ignored):
%% walks `if` branches, `cond`/`case` clause bodies, the last form of `let`/`let*`/`progn`/`bind`/`mv-let`/`and`/`or`/
%% `__xa_uniq`/`with-arena`/`catch-return` and the last `->>` step. Returns the name set.
xa_air_l_rcc_tails(Stk, FnSigs, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(E) andalso E =/= [])) of
                true -> xa_air_l_rcc_tails(Rem, FnSigs, Acc);
                false -> case (not is_atom(al_car(E))) of
                    true -> xa_air_l_rcc_tails(Rem, FnSigs, Acc);
                    false -> Hd = al_car(E),
                    Args = al_cdr(E),
                    case (Hd =:= 'if') of
                        true -> xa_air_l_rcc_tails(
                            case (is_list(Args) andalso Args =/= []) of
                                true -> xa_air_l_rcc_push_items(al_cdr(Args), Rem);
                                false -> Rem
                            end,
                            FnSigs,
                            Acc
                        );
                        false -> case ((Hd =:= 'cond') orelse (Hd =:= 'case')) of
                            true -> xa_air_l_rcc_tails(
                                xa_air_l_rcc_push_clauses(
                                    case (Hd =:= 'case') of
                                        true ->
                                            case (is_list(Args) andalso Args =/= []) of
                                                true -> al_cdr(Args);
                                                false -> nil
                                            end;
                                        false -> Args
                                    end,
                                    Rem
                                ),
                                FnSigs,
                                Acc
                            );
                            false -> case ((Hd =:= 'let') orelse (Hd =:= 'let*') orelse (Hd =:= bind) orelse (Hd =:= 'mv-let')) of
                                true -> xa_air_l_rcc_tails(
                                    case (is_list(Args) andalso Args =/= []) of
                                        true -> xa_air_l_rcc_push_last(al_cdr(Args), Rem);
                                        false -> Rem
                                    end,
                                    FnSigs,
                                    Acc
                                );
                                false -> case ((Hd =:= progn) orelse
                                    (Hd =:= 'and') orelse
                                    (Hd =:= 'or') orelse
                                    (Hd =:= 'with-arena') orelse
                                    (Hd =:= 'catch-return') orelse
                                    (Hd =:= '__xa_uniq')) of
                                    true -> xa_air_l_rcc_tails(xa_air_l_rcc_push_last(Args, Rem), FnSigs, Acc);
                                    false -> case (Hd =:= '->>') of
                                        true -> Ls = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                            true -> al_car(lists:reverse(Args));
                                            false -> nil
                                        end,
                                        Lh = case is_atom(Ls) of
                                            true -> Ls;
                                            false -> case ((is_list(Ls) andalso Ls =/= []) andalso is_atom(al_car(Ls))) of
                                                true -> al_car(Ls);
                                                false -> nil
                                            end
                                        end,
                                        xa_air_l_rcc_tails(
                                            Rem,
                                            FnSigs,
                                            case ((not (Lh =:= nil orelse Lh =:= [])) andalso al_truthy(xa_sb_has_p(al_str(Lh), FnSigs))) of
                                                true -> xa_sb_put(al_str(Lh), true, Acc);
                                                false -> Acc
                                            end
                                        );
                                        false -> Hn = al_str(Hd),
                                        xa_air_l_rcc_tails(
                                            Rem,
                                            FnSigs,
                                            case al_truthy(xa_sb_has_p(Hn, FnSigs)) of
                                                true -> xa_sb_put(Hn, true, Acc);
                                                false -> Acc
                                            end
                                        )
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Every `lambda` form inside an AST (worklist walk), as a list.
xa_air_l_rcc_lambdas(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case (not al_pairp(al_car(Stk))) of
            true -> xa_air_l_rcc_lambdas(al_cdr(Stk), Acc);
            false -> E = al_car(Stk),
            xa_air_l_rcc_lambdas(
                xa_air_l_rcc_push_items(E, al_cdr(Stk)),
                case (al_car(E) =:= lambda) of
                    true -> al_cons(E, Acc);
                    false -> Acc
                end
            )
        end
    end.

%% Tail-call map `callee -> (caller-set)` over all definitions; lambda bodies count as the caller "" (never raw).
%% A definition in set `skip` is only entered from outside (no tail-call cycle), so its own tail calls are left out.
xa_air_l_rcc_tail_map(Defs, FnSigs, Skip, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false ->
            D = al_car(Defs),
            Nm = al_nth(0, D),
            Body = al_nth(4, D),
            T1 = case al_truthy(xa_sb_has_p(Nm, Skip)) of
                true -> nil;
                false -> xa_air_l_rcc_tails(xa_air_l_rcc_push_last(Body, nil), FnSigs, #{})
            end,
            Acc1 = xa_air_l_rcc_add_callers(
                case (T1 =:= nil orelse T1 =:= []) of
                    true -> nil;
                    false -> maps:keys(T1)
                end,
                case is_list(Nm) of
                    true -> Nm;
                    false -> ""
                end,
                Acc
            ),
            Lams = xa_air_l_rcc_lambdas([Body], nil),
            xa_air_l_rcc_tail_map(al_cdr(Defs), FnSigs, Skip, xa_air_l_rcc_lam_tails(Lams, FnSigs, Acc1))
    end.

%% Record each lambda body's tail callees with caller "".
xa_air_l_rcc_lam_tails(Lams, FnSigs, Acc) ->
    case (Lams =:= nil orelse Lams =:= []) of
        true -> Acc;
        false ->
            Lm = al_car(Lams),
            Body = case (al_pairp(al_cdr(Lm)) andalso al_pairp(al_cdr(al_cdr(Lm)))) of
                true -> al_cdr(al_cdr(Lm));
                false -> nil
            end,
            T1 = xa_air_l_rcc_tails(xa_air_l_rcc_push_last(Body, nil), FnSigs, #{}),
            xa_air_l_rcc_lam_tails(
                al_cdr(Lams),
                FnSigs,
                xa_air_l_rcc_add_callers(
                    case (T1 =:= nil orelse T1 =:= []) of
                        true -> nil;
                        false -> maps:keys(T1)
                    end,
                    "",
                    Acc
                )
            )
    end.

%% Add `caller` to the caller set of every callee in `callees`.
xa_air_l_rcc_add_callers(Callees, Caller, Acc) ->
    case (Callees =:= nil orelse Callees =:= []) of
        true -> Acc;
        false ->
            Cs = xa_sb_get_val(al_car(Callees), Acc),
            xa_air_l_rcc_add_callers(
                al_cdr(Callees),
                Caller,
                xa_sb_put(
                    al_car(Callees),
                    xa_sb_put(
                        Caller,
                        true,
                        case (Cs =:= nil orelse Cs =:= []) of
                            true -> #{};
                            false -> Cs
                        end
                    ),
                    Acc
                )
            )
    end.

%% True when some caller in `callers` other than `self` is outside the raw-return set `rset`.
xa_air_l_rcc_bad_caller_p(Callers, Self, Rset) ->
    case (Callers =:= nil orelse Callers =:= []) of
        true -> nil;
        false -> case ((not (al_car(Callers) =:= Self)) andalso (not al_truthy(xa_sb_has_p(al_car(Callers), Rset)))) of
            true -> true;
            false -> xa_air_l_rcc_bad_caller_p(al_cdr(Callers), Self, Rset)
        end
    end.

%% One pass removing raw-return functions tail-called from outside the set; returns `(rset . changed)`.
xa_air_l_rcc_ret_pass(Names, Tmap, Rset, Changed) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Rset, Changed);
        false ->
            Nm = al_car(Names),
            Cs = xa_sb_get_val(Nm, Tmap),
            case ((not (Cs =:= nil orelse Cs =:= [])) andalso
                al_truthy(xa_air_l_rcc_bad_caller_p(maps:keys(Cs), Nm, Rset))) of
                true -> xa_air_l_rcc_ret_pass(al_cdr(Names), Tmap, maps:remove(Nm, Rset), true);
                false -> xa_air_l_rcc_ret_pass(al_cdr(Names), Tmap, Rset, Changed)
            end
    end.

%% Greatest fixpoint of the raw-return set (bounded; on exhaustion no function returns raw).
xa_air_l_rcc_ret_fix(Tmap, Rset, Iters) ->
    case (al_len(Rset) =:= 0) of
        true -> Rset;
        false -> case (Iters =< 0) of
            true -> #{};
            false -> R = xa_air_l_rcc_ret_pass(maps:keys(Rset), Tmap, Rset, nil),
            case al_truthy(al_cdr(R)) of
                true -> xa_air_l_rcc_ret_fix(Tmap, al_car(R), al_wrap((Iters - 1)));
                false -> al_car(R)
            end
        end
    end.

%% Parameter representation list of a live candidate: "f64" where its `f64` guard is proven at every call site and
%% the body never reassigns the parameter, else "val".
xa_air_l_rcc_ptys(Cg, Proofs, Rnames, Sq, Acc) ->
    case (Cg =:= nil orelse Cg =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ok = case (al_car(Cg) =:= "f64") of
                true ->
                    case (is_list(Proofs) andalso Proofs =/= []) of
                        true ->
                            case al_truthy(al_car(Proofs)) of
                                true ->
                                    ((is_list(Rnames) andalso Rnames =/= []) andalso
                                        is_list(al_car(Rnames)) andalso
                                        (not ((not (Sq =:= nil orelse Sq =:= [])) andalso al_truthy(xa_sb_has_p(al_car(Rnames), Sq)))));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_l_rcc_ptys(
                al_cdr(Cg),
                case (is_list(Proofs) andalso Proofs =/= []) of
                    true -> al_cdr(Proofs);
                    false -> nil
                end,
                case (is_list(Rnames) andalso Rnames =/= []) of
                    true -> al_cdr(Rnames);
                    false -> nil
                end,
                Sq,
                al_cons(case al_truthy(Ok) of
                    true -> "f64";
                    false -> "val"
                end, Acc)
            )
    end.

%% True when a representation list holds an "f64".
xa_air_l_rcc_any_f64_p(Ptys) ->
    case (Ptys =:= nil orelse Ptys =:= []) of
        true -> nil;
        false -> case (al_car(Ptys) =:= "f64") of
            true -> true;
            false -> xa_air_l_rcc_any_f64_p(al_cdr(Ptys))
        end
    end.

%% Raw `f64` parameter budget of the target: the FP argument registers every raw position must fit in, since raw
%% values never travel in the GC-scanned TC extra-argument area (xmm0..xmm5 on Windows x64, xmm0..xmm7 on x86-64
%% SysV, d0..d7 on AArch64; wasm32 passes every parameter natively). GPR (`val`) positions past the register limit
%% still use that area, so the total parameter count is not limited.
xa_air_l_rcc_fp_cap(Cmod) ->
    case al_truthy(xa_tgt_win64_abi_p(xa_cmod_target_desc(Cmod))) of
        true -> 6;
        false -> 8
    end.

%% Keeps the first `k` raw "f64" positions of a representation list and demotes the later ones to "val".
xa_air_l_rcc_cap_ptys(Ptys, K, Acc) ->
    case (Ptys =:= nil orelse Ptys =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Ptys) =:= "f64") of
            true -> xa_air_l_rcc_cap_ptys(
                al_cdr(Ptys),
                al_wrap((K - 1)),
                al_cons(case (K > 0) of
                    true -> "f64";
                    false -> "val"
                end, Acc)
            );
            false -> xa_air_l_rcc_cap_ptys(al_cdr(Ptys), K, al_cons(al_car(Ptys), Acc))
        end
    end.

%% Applies xa-air-l-rcc-cap-ptys to every entry of a ptys map, dropping entries left with no raw position.
xa_air_l_rcc_cap_map(Ks, Pm, K, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            Np = xa_air_l_rcc_cap_ptys(xa_sb_get_val(al_car(Ks), Pm), K, nil),
            xa_air_l_rcc_cap_map(
                al_cdr(Ks),
                Pm,
                K,
                case al_truthy(xa_air_l_rcc_any_f64_p(Np)) of
                    true -> xa_sb_put(al_car(Ks), Np, Acc);
                    false -> Acc
                end
            )
    end.

%% First pass over the original definitions: parameter representations of live candidates (any parameter count; the
%% FP register budget is applied afterwards by xa-air-l-rcc-cap-map), and the raw-return seed set (single `f64`
%% return guard, one result, a body the lowering supports). Returns `(ptys-map . rset)`.
xa_air_l_rcc_seed(Defs, Ctx, Pm, Rset) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_cons(Pm, Rset);
        false ->
            D = al_car(Defs),
            Nm = al_nth(0, D),
            Live = case is_list(Nm) of
                true ->
                    case al_truthy(xa_sb_has_p(Nm, al_at(Ctx, 0))) of
                        true ->
                            (not al_truthy(xa_sb_has_p(Nm, al_at(Ctx, 3))));
                        false -> nil
                    end;
                false -> nil
            end,
            Gs = case al_truthy(Live) of
                true -> xa_air_l_cw_guards(D);
                false -> nil
            end,
            Ptys = case (al_truthy(Live) andalso al_truthy(xa_air_l_rcc_any_f64_p(Gs))) of
                true ->
                    xa_air_l_rcc_ptys(
                        Gs,
                        xa_sb_get_val(Nm, al_at(Ctx, 2)),
                        al_nth(9, D),
                        xa_air_l_scan_setq_names(al_nth(4, D)),
                        nil
                    );
                false -> nil
            end,
            Rg = al_nth(7, D),
            Rraw = case al_truthy(Live) of
                true ->
                    ((al_nth(2, D) =:= 1) andalso
                        (is_list(Rg) andalso Rg =/= []) andalso
                        al_null(al_cdr(Rg)) andalso
                        (al_car(Rg) =:= "f64") andalso
                        (not al_truthy(xa_air_l_dual_noraw_p(Nm, Ctx))) andalso
                        (not al_truthy(xa_air_l_rcc_body_bad_p(al_nth(4, D)))));
                false -> nil
            end,
            xa_air_l_rcc_seed(
                al_cdr(Defs),
                Ctx,
                case ((not (Ptys =:= nil orelse Ptys =:= [])) andalso al_truthy(xa_air_l_rcc_any_f64_p(Ptys))) of
                    true -> xa_sb_put(Nm, Ptys, Pm);
                    false -> Pm
                end,
                case al_truthy(Rraw) of
                    true -> xa_sb_put(Nm, true, Rset);
                    false -> Rset
                end
            )
    end.

%% Canonical builtin name of a call head (`__xa_b_` alias prefix stripped), or nil when the head is not a symbol.
xa_air_l_rcc_head(E) ->
    case ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E))) of
        true -> xa_bi_name(al_str(al_car(E)));
        false -> nil
    end.

%% Arity of an f64 builtin H->L lowering consumes unboxed: ternary fused ops, binary arithmetic/comparison, or unary
%% (`f64sqrt`, `f64->str`, and the conversions `f64->int`, `int` and `f64->bits`), else 0 (user functions shadow
%% builtins).
xa_air_l_rcc_f64_op_class(Hn, FnSigs) ->
    case al_truthy(xa_sb_has_p(Hn, FnSigs)) of
        true -> 0;
        false -> case ((Hn =:= "f64-fma") orelse (Hn =:= "f32-fma")) of
            true -> 3;
            false -> case ((Hn =:= "f64+") orelse
                (Hn =:= "f64-") orelse
                (Hn =:= "f64*") orelse
                (Hn =:= "f64/") orelse
                (Hn =:= "f64<") orelse
                (Hn =:= "f64>") orelse
                (Hn =:= "f64=")) of
                true -> 2;
                false -> case ((Hn =:= "f64sqrt") orelse
                    (Hn =:= "f64-floor") orelse
                    (Hn =:= "f64-ceil") orelse
                    (Hn =:= "f64-trunc") orelse
                    (Hn =:= "f64->str") orelse
                    (Hn =:= "f64->int") orelse
                    (Hn =:= "int") orelse
                    (Hn =:= "f64->bits")) of
                    true -> 1;
                    false -> 0
                end
            end
        end
    end.

%% True when an expression is statically an f64: a literal, a proven-f64 parameter (`fpar`), an f64 builtin result, or
%% a call to a function with a single `f64` return guard.
xa_air_l_rcc_known_f64_p(E, Fpar, FnSigs) ->
    case is_float(E) of
        true -> true;
        false -> case is_atom(E) of
            true -> xa_sb_has_p(al_str(E), Fpar);
            false -> Hn = xa_air_l_rcc_head(E),
            case (Hn =:= nil orelse Hn =:= []) of
                true -> nil;
                false -> case (Hn =:= "quote") of
                    true -> (al_pairp(al_cdr(E)) andalso is_float(al_car(al_cdr(E))));
                    false -> case al_truthy(xa_sb_has_p(Hn, FnSigs)) of
                        true -> Rg = al_nth(3, xa_sb_get_val(Hn, FnSigs)),
                        ((is_list(Rg) andalso Rg =/= []) andalso al_null(al_cdr(Rg)) andalso (al_car(Rg) =:= "f64"));
                        false -> ((Hn =:= "f64-fma") orelse
                            (Hn =:= "f32-fma") orelse
                            (Hn =:= "f64+") orelse
                            (Hn =:= "f64-") orelse
                            (Hn =:= "f64*") orelse
                            (Hn =:= "f64/") orelse
                            (Hn =:= "f64sqrt") orelse
                            (Hn =:= "f64-floor") orelse
                            (Hn =:= "f64-ceil") orelse
                            (Hn =:= "f64-trunc") orelse
                            (Hn =:= "f64") orelse
                            (Hn =:= "f64-vec-ref") orelse
                            (Hn =:= "f32-vec-ref") orelse
                            (Hn =:= "f64-vec-dot") orelse
                            (Hn =:= "ffi-read-f64") orelse
                            (Hn =:= "ffi-read-f32") orelse
                            (Hn =:= "ffi-f64-dot-ptr") orelse
                            (Hn =:= "f32-vec-dot") orelse
                            (Hn =:= "f32-vec-dot-at") orelse
                            (Hn =:= "ext-bytes-f32-dot-at") orelse
                            (Hn =:= "ext-bytes-f32-l2-at"))
                    end
                end
            end
        end
    end.

%% Push each form of a body under lexical shadow map `shad`: the last with context `ctx`, the others with 'none.
xa_air_l_rcc_push_body(Forms, Ctx, Shad, Stk) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Stk;
        false -> case (not al_pairp(al_cdr(Forms))) of
            true -> al_cons([al_car(Forms) | al_cons(Ctx, Shad)], Stk);
            false -> xa_air_l_rcc_push_body(
                al_cdr(Forms),
                Ctx,
                Shad,
                al_cons([al_car(Forms) | al_cons(none, Shad)], Stk)
            )
        end
    end.

%% Push every element of a (possibly improper) list with context 'none under `shad`.
xa_air_l_rcc_push_none(Xs, Shad, Stk) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_air_l_rcc_push_none(al_cdr(Xs), Shad, al_cons([al_car(Xs) | al_cons(none, Shad)], Stk));
        false -> Stk
    end.

%% Push the bodies of `cond` clauses (tests 'none, bodies per `xa-air-l-rcc-push-body`), or of `case` clauses when
%% `case-p` (keys are data), under `shad`.
xa_air_l_rcc_push_clauses_ctx(Cls, Ctx, CaseP, Shad, Stk) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false -> case (not al_pairp(al_car(Cls))) of
            true -> xa_air_l_rcc_push_clauses_ctx(al_cdr(Cls), Ctx, CaseP, Shad, Stk);
            false -> C = al_car(Cls),
            S1 = case al_truthy(CaseP) of
                true -> Stk;
                false -> al_cons([al_car(C) | al_cons(none, Shad)], Stk)
            end,
            xa_air_l_rcc_push_clauses_ctx(
                al_cdr(Cls),
                Ctx,
                CaseP,
                Shad,
                xa_air_l_rcc_push_body(al_cdr(C), Ctx, Shad, S1)
            )
        end
    end.

%% True when every value `stk` can produce is statically an f64: the arms of `if`/`cond` and the last form of a
%% `let`/`let*`/`progn` are followed (worklist walk), each leaf passing `xa-air-l-rcc-known-f64-p`.
xa_air_l_rcc_known_f64_tails_p(Stk, Fpar, FnSigs) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            E = al_car(Stk),
            Hn0 = case ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E))) of
                true -> al_str(al_car(E));
                false -> ""
            end,
            case ((Hn0 =:= "if") andalso
                al_pairp(al_cdr(E)) andalso
                al_pairp(al_cdr(al_cdr(E))) andalso
                al_pairp(al_cdr(al_cdr(al_cdr(E))))) of
                true -> xa_air_l_rcc_known_f64_tails_p([al_nth(2, E) | al_cons(al_nth(3, E), al_cdr(Stk))], Fpar, FnSigs);
                false -> case (Hn0 =:= "cond") of
                    true -> xa_air_l_rcc_known_f64_tails_p(xa_air_l_rcc_cond_tails(al_cdr(E), al_cdr(Stk)), Fpar, FnSigs);
                    false -> case (((Hn0 =:= "let") orelse (Hn0 =:= "let*")) andalso
                        al_pairp(al_cdr(E)) andalso
                        al_pairp(al_cdr(al_cdr(E)))) of
                        true -> xa_air_l_rcc_known_f64_tails_p(xa_air_l_rcc_push_last(al_cdr(al_cdr(E)), al_cdr(Stk)), Fpar, FnSigs);
                        false -> case al_truthy(xa_air_l_rcc_known_f64_p(E, Fpar, FnSigs)) of
                            true -> xa_air_l_rcc_known_f64_tails_p(al_cdr(Stk), Fpar, FnSigs);
                            false -> nil
                        end
                    end
                end
            end
    end.

%% The last body form of every `cond` clause pushed onto `stk`; a clause without a body or a final clause other than
%% `t`/`else` makes the `cond` able to yield nil, so it pushes nil (never an f64).
xa_air_l_rcc_cond_tails(Cls, Stk) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> al_cons(nil, Stk);
        false -> case (not (al_pairp(al_car(Cls)) andalso al_pairp(al_cdr(al_car(Cls))))) of
            true -> al_cons(nil, Stk);
            false -> case (al_null(al_cdr(Cls)) andalso
                is_atom(al_car(al_car(Cls))) andalso
                ((al_str(al_car(al_car(Cls))) =:= "t") orelse (al_str(al_car(al_car(Cls))) =:= "else"))) of
                true -> xa_air_l_rcc_push_last(al_cdr(al_car(Cls)), Stk);
                false -> xa_air_l_rcc_cond_tails(al_cdr(Cls), xa_air_l_rcc_push_last(al_cdr(al_car(Cls)), Stk))
            end
        end
    end.

%% Push the operands of a binary/unary f64 builtin under `shad`: an operand H->L lowering consumes unboxed gets context
%% 'f64 (a binary operand needs every value of the other operand statically f64, else the cold runtime fallback reads
%% the box), the others 'none.
xa_air_l_rcc_push_f64_args(Args, Cls, Fpar, FnSigs, Shad, Stk) ->
    case ((Cls =:= 2) andalso
        (is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_null(al_cdr(al_cdr(Args)))) of
        true -> A = al_car(Args),
        B = al_car(al_cdr(Args)),
        [[B | al_cons(case al_truthy(xa_air_l_rcc_known_f64_tails_p([A], Fpar, FnSigs)) of
    true -> f64;
    false -> none
end, Shad)] | al_cons([A | al_cons(case al_truthy(xa_air_l_rcc_known_f64_tails_p([B], Fpar, FnSigs)) of
    true -> f64;
    false -> none
end, Shad)], Stk)];
        false -> case ((Cls =:= 3) andalso (xa_list_len(Args) =:= 3)) of
            true -> xa_air_l_rcc_push_none_ctx(Args, f64, Shad, Stk);
            false -> case ((Cls =:= 1) andalso (is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                true -> al_cons([al_car(Args) | al_cons(f64, Shad)], Stk);
                false -> xa_air_l_rcc_push_none(Args, Shad, Stk)
            end
        end
    end.

%% Push the arguments of a raw-convention call under `shad`: one at a raw-`f64` position gets context 'f64 (the caller
%% unboxes it), the others 'none.
xa_air_l_rcc_push_call_args(Args, Ptys, Shad, Stk) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> Stk;
        false ->
            xa_air_l_rcc_push_call_args(
                al_cdr(Args),
                case (is_list(Ptys) andalso Ptys =/= []) of
                    true -> al_cdr(Ptys);
                    false -> nil
                end,
                Shad,
                al_cons([al_car(Args) | al_cons(case ((is_list(Ptys) andalso Ptys =/= []) andalso (al_car(Ptys) =:= "f64")) of
                    true -> f64;
                    false -> none
                end, Shad)], Stk)
            )
    end.

%% Extends `shad` with every binder name introduced by `bs`, marking any rebinding of parameter `p` as `'rebound`.
% local
xa_air_l_rcc_bind_shad(Bs, P, Shad) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> N = xa_air_l_dual_binder_name(Bs),
        case is_list(N) of
            true ->
                xa_sb_put(
                    N,
                    case (N =:= P) of
                        true -> rebound;
                        false -> true
                    end,
                    Shad
                );
            false -> Shad
        end;
        false -> N_1 = xa_air_l_dual_binder_name(al_car(Bs)),
        xa_air_l_rcc_bind_shad(
            al_cdr(Bs),
            P,
            case is_list(N_1) of
                true ->
                    xa_sb_put(
                        N_1,
                        case (N_1 =:= P) of
                            true -> rebound;
                            false -> true
                        end,
                        Shad
                    );
                false -> Shad
            end
        )
    end.

%% Pushes `let`/`let*` binding initializers (sequentially updating `shad` when `star`) and body forms onto `stk`.
% local
xa_air_l_rcc_push_let(Bs, Star, Body, Tl, P, Shad, Oshad, Stk) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> xa_air_l_rcc_push_body(Body, Tl, Shad, Stk);
        false ->
            B = al_car(Bs),
            Isch = case al_truthy(Star) of
                true -> Shad;
                false -> Oshad
            end,
            S1 = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> xa_air_l_rcc_push_none(al_cdr(B), Isch, Stk);
                false -> Stk
            end,
            N = xa_air_l_dual_binder_name(B),
            Nshad = case is_list(N) of
                true ->
                    xa_sb_put(
                        N,
                        case (N =:= P) of
                            true -> rebound;
                            false -> true
                        end,
                        Shad
                    );
                false -> Shad
            end,
            xa_air_l_rcc_push_let(al_cdr(Bs), Star, Body, Tl, P, Nshad, Oshad, S1)
    end.

%% Soundness & profitability check for a raw `f64` parameter `p`: true when every unshadowed occurrence in the body is
%% consumed unboxed (an unshadowed f64 builtin operand, a raw-position argument of an unshadowed raw-convention call in
%% `pm`, an unshadowed packed setter lane, or a tail result of a raw-return function when `rraw`, also through the arms
%% of an `if`/`cond` and the tail of a `let` in such a position), so H->L lowering never re-boxes `p` and preserves `eq`
%% object identity. Worklist items are `(expr ctx . shad)`.
xa_air_l_rcc_uses_ok_p(Stk, P, Rraw, Fpar, Pm, FnSigs) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            It = al_car(Stk),
            E = al_car(It),
            Tl = al_car(al_cdr(It)),
            Shad = al_cdr(al_cdr(It)),
            Rem = al_cdr(Stk),
            case is_atom(E) of
                true -> case ((al_str(E) =:= P) andalso
                    (not (xa_sb_get_val(P, Shad) =:= rebound)) andalso
                    (not (Tl =:= f64)) andalso
                    (not (al_truthy(Rraw) andalso (Tl =:= tail)))) of
                    true -> nil;
                    false -> xa_air_l_rcc_uses_ok_p(Rem, P, Rraw, Fpar, Pm, FnSigs)
                end;
                false -> case (not (is_list(E) andalso E =/= [])) of
                    true -> xa_air_l_rcc_uses_ok_p(Rem, P, Rraw, Fpar, Pm, FnSigs);
                    false -> case (not is_atom(al_car(E))) of
                        true -> xa_air_l_rcc_uses_ok_p(xa_air_l_rcc_push_none(E, Shad, Rem), P, Rraw, Fpar, Pm, FnSigs);
                        false -> Hn0 = al_str(al_car(E)),
                        Hn = xa_bi_name(Hn0),
                        Args = al_cdr(E),
                        Shd = xa_sb_has_p(Hn0, Shad),
                        Cls = case al_truthy(Shd) of
                            true -> 0;
                            false -> xa_air_l_rcc_f64_op_class(Hn, FnSigs)
                        end,
                        xa_air_l_rcc_uses_ok_p(
                            case ((Hn0 =:= "quote") orelse (Hn0 =:= "__xa_vec_lit")) of
                                true -> Rem;
                                false -> case (Hn0 =:= "if") of
                                    true -> case (is_list(Args) andalso Args =/= []) of
                                        true -> al_cons([al_car(Args) | al_cons(none, Shad)], xa_air_l_rcc_push_none_ctx(al_cdr(Args), Tl, Shad, Rem));
                                        false -> Rem
                                    end;
                                    false -> case (Hn0 =:= "cond") of
                                        true -> xa_air_l_rcc_push_clauses_ctx(Args, Tl, nil, Shad, Rem);
                                        false -> case (Hn0 =:= "case") of
                                            true -> case (is_list(Args) andalso Args =/= []) of
                                                true -> al_cons([al_car(Args) | al_cons(none, Shad)], xa_air_l_rcc_push_clauses_ctx(al_cdr(Args), Tl, true, Shad, Rem));
                                                false -> Rem
                                            end;
                                            false -> case ((Hn0 =:= "let") orelse (Hn0 =:= "let*")) of
                                                true -> case (is_list(Args) andalso Args =/= []) of
                                                    true -> xa_air_l_rcc_push_let(al_car(Args), (Hn0 =:= "let*"), al_cdr(Args), Tl, P, Shad, Shad, Rem);
                                                    false -> Rem
                                                end;
                                                false -> case ((Hn0 =:= "bind") orelse (Hn0 =:= "mv-let")) of
                                                    true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                        true -> al_cons([al_nth(1, Args) | al_cons(none, Shad)], xa_air_l_rcc_push_body(al_cdr(al_cdr(Args)), Tl, xa_air_l_rcc_bind_shad(al_car(Args), P, Shad), Rem));
                                                        false -> Rem
                                                    end;
                                                    false -> case (Hn0 =:= "progn") of
                                                        true -> xa_air_l_rcc_push_body(Args, Tl, Shad, Rem);
                                                        false -> case ((Hn0 =:= "and") orelse (Hn0 =:= "or")) of
                                                            true -> xa_air_l_rcc_push_body(
                                                                Args,
                                                                case (Tl =:= f64) of
                                                                    true -> none;
                                                                    false -> Tl
                                                                end,
                                                                Shad,
                                                                Rem
                                                            );
                                                            false -> case (Hn0 =:= "lambda") of
                                                                true -> case (is_list(Args) andalso Args =/= []) of
                                                                    true ->
                                                                        Lbody = case (al_pairp(al_cdr(Args)) andalso
                                                                            is_atom(al_nth(1, Args)) andalso
                                                                            (al_str(al_nth(1, Args)) =:= "->")) of
                                                                            true -> al_cdr(al_cdr(al_cdr(Args)));
                                                                            false -> al_cdr(Args)
                                                                        end,
                                                                        xa_air_l_rcc_push_none(Lbody, xa_air_l_rcc_bind_shad(al_car(Args), P, Shad), Rem);
                                                                    false -> Rem
                                                                end;
                                                                false -> case (Cls > 0) of
                                                                    true -> xa_air_l_rcc_push_f64_args(Args, Cls, Fpar, FnSigs, Shad, Rem);
                                                                    false -> case ((not al_truthy(Shd)) andalso al_truthy(xa_air_l_rcc_fset_p(Hn, Args, FnSigs))) of
                                                                        true -> xa_air_l_rcc_push_set_args(Args, Shad, Rem);
                                                                        false -> case ((not al_truthy(Shd)) andalso al_truthy(xa_sb_has_p(Hn0, Pm))) of
                                                                            true -> xa_air_l_rcc_push_call_args(Args, xa_sb_get_val(Hn0, Pm), Shad, Rem);
                                                                            false -> xa_air_l_rcc_push_none(Args, Shad, Rem)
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
                            P,
                            Rraw,
                            Fpar,
                            Pm,
                            FnSigs
                        )
                    end
                end
            end
    end.

%% True for a 3-argument `f64-vec-set` / `f32-vec-set` builtin call, whose lane value H->L lowering stores unboxed
%% (the packed setter's cold path re-boxes it), so a raw `f64` parameter in that position needs no box.
xa_air_l_rcc_fset_p(Hn, Args, FnSigs) ->
    (((Hn =:= "f64-vec-set") orelse
            (Hn =:= "f32-vec-set") orelse
            (Hn =:= "ffi-write-f64") orelse
            (Hn =:= "ffi-write-f32")) andalso
        (not al_truthy(xa_sb_has_p(Hn, FnSigs))) andalso
        (is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_pairp(al_cdr(al_cdr(Args))) andalso
        al_null(al_cdr(al_cdr(al_cdr(Args))))).

%% Push the operands of a packed f64/f32 setter under `shad`: the vector and index with context 'none, the lane value 'f64.
xa_air_l_rcc_push_set_args(Args, Shad, Stk) ->
    [[al_nth(2, Args) | al_cons(f64, Shad)] | [[al_car(Args) | al_cons(none, Shad)] | al_cons([al_nth(1, Args) | al_cons(none, Shad)], Stk)]].

%% Push every element of a list with context `ctx` under `shad` (the branches of an `if`).
xa_air_l_rcc_push_none_ctx(Xs, Ctx, Shad, Stk) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_air_l_rcc_push_none_ctx(al_cdr(Xs), Ctx, Shad, al_cons([al_car(Xs) | al_cons(Ctx, Shad)], Stk));
        false -> Stk
    end.

%% Proven-f64 parameter names of a function: the source names at the `f64` positions of `ptys`.
xa_air_l_rcc_fpar(Names, Ptys, Acc) ->
    case ((Names =:= nil orelse Names =:= []) orelse (Ptys =:= nil orelse Ptys =:= [])) of
        true -> Acc;
        false ->
            xa_air_l_rcc_fpar(
                al_cdr(Names),
                al_cdr(Ptys),
                case ((al_car(Ptys) =:= "f64") andalso is_list(al_car(Names))) of
                    true -> xa_sb_put(al_car(Names), true, Acc);
                    false -> Acc
                end
            )
    end.

%% Re-check each raw position of one function's representation list under parameter shadow map `shad0`; returns the new list.
xa_air_l_rcc_recheck(Names, Ptys, Body, Rraw, Fpar, Pm, FnSigs, Shad0, Acc) ->
    case (Ptys =:= nil orelse Ptys =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ok = case (not (al_car(Ptys) =:= "f64")) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_l_rcc_uses_ok_p(
                        xa_air_l_rcc_push_body(Body, tail, Shad0, nil),
                        al_car(Names),
                        Rraw,
                        Fpar,
                        Pm,
                        FnSigs
                    )
            end,
            xa_air_l_rcc_recheck(
                al_cdr(Names),
                al_cdr(Ptys),
                Body,
                Rraw,
                Fpar,
                Pm,
                FnSigs,
                Shad0,
                al_cons(case al_truthy(Ok) of
                    true -> al_car(Ptys);
                    false -> "val"
                end, Acc)
            )
    end.

%% One pass of the raw-parameter profitability fixpoint over `defs`; returns `(pm . changed)`.
xa_air_l_rcc_param_pass(Defs, Pm0, Pm, Rset, Fpars, FnSigs, Changed) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_cons(Pm, Changed);
        false ->
            D = al_car(Defs),
            Nm = al_nth(0, D),
            Ptys = case is_list(Nm) of
                true -> xa_sb_get_val(Nm, Pm);
                false -> nil
            end,
            case (Ptys =:= nil orelse Ptys =:= []) of
                true -> xa_air_l_rcc_param_pass(al_cdr(Defs), Pm0, Pm, Rset, Fpars, FnSigs, Changed);
                false ->
                    Np = xa_air_l_rcc_recheck(
                        al_nth(9, D),
                        Ptys,
                        al_nth(4, D),
                        xa_sb_has_p(Nm, Rset),
                        xa_sb_get_val(Nm, Fpars),
                        Pm,
                        FnSigs,
                        xa_air_l_dual_bind_names(al_nth(9, D), #{}),
                        nil
                    ),
                    Same = (Np =:= Ptys),
                    xa_air_l_rcc_param_pass(
                        al_cdr(Defs),
                        Pm0,
                        case al_truthy(Same) of
                            true -> Pm;
                            false -> case al_truthy(xa_air_l_rcc_any_f64_p(Np)) of
                                true -> xa_sb_put(Nm, Np, Pm);
                                false -> maps:remove(Nm, Pm)
                            end
                        end,
                        Rset,
                        Fpars,
                        FnSigs,
                        case Changed of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                (not al_truthy(Same))
                        end
                    )
            end
    end.

%% Greatest fixpoint of raw parameter positions (bounded; on exhaustion no parameter is raw).
xa_air_l_rcc_param_fix(Defs, Pm, Rset, Fpars, FnSigs, Iters) ->
    case (al_len(Pm) =:= 0) of
        true -> Pm;
        false -> case (Iters =< 0) of
            true -> #{};
            false -> R = xa_air_l_rcc_param_pass(Defs, Pm, Pm, Rset, Fpars, FnSigs, nil),
            case al_truthy(al_cdr(R)) of
                true -> xa_air_l_rcc_param_fix(Defs, al_car(R), Rset, Fpars, FnSigs, al_wrap((Iters - 1)));
                false -> al_car(R)
            end
        end
    end.

%% Statically-f64 name sets of every function in `pm`: its proven-f64 parameters plus the let-bound names
%% xa-air-l-rcc-let-fpar finds through select chains up to 32 locals deep (a 4-way heap sift-down tournament is 6 deep).
xa_air_l_rcc_fpars(Defs, Pm, FnSigs, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false ->
            D = al_car(Defs),
            Nm = al_nth(0, D),
            Ptys = case is_list(Nm) of
                true -> xa_sb_get_val(Nm, Pm);
                false -> nil
            end,
            xa_air_l_rcc_fpars(
                al_cdr(Defs),
                Pm,
                FnSigs,
                case (Ptys =:= nil orelse Ptys =:= []) of
                    true -> Acc;
                    false ->
                        xa_sb_put(
                            Nm,
                            xa_air_l_rcc_let_fpar(al_nth(4, D), xa_air_l_rcc_fpar(al_nth(9, D), Ptys, #{}), FnSigs, 32),
                            Acc
                        )
                end
            )
    end.

%% `fpar` plus the `let` / `let*` names of `body` every binding of which is statically an f64 (an f64 builtin result, a
%% name already in the set, or an `if` / `cond` / `let` all of whose tails are), so a binary f64 operand paired with
%% such a local counts as an unboxed use. A bounded fixpoint follows chains of such locals one link per pass, stopping at
%% a pass that adds nothing; a name bound anywhere to something else stays out. Only profitability depends on it.
% -spec xa_air_l_rcc_let_fpar(any(), any(), any(), integer()) -> any().
xa_air_l_rcc_let_fpar(Body, Fpar, FnSigs, Iters) ->
    R = xa_air_l_rcc_let_scan([Body], Fpar, FnSigs, #{}, #{}),
    Nf = xa_air_l_rcc_let_merge(maps:keys(al_car(R)), al_cdr(R), Fpar),
    case ((Iters =< 0) orelse (al_len(Nf) =:= al_len(Fpar))) of
        true -> Nf;
        false -> xa_air_l_rcc_let_fpar(Body, Nf, FnSigs, al_wrap((Iters - 1)))
    end.

%% Adds the names of `ks` absent from `bad` to `fpar`.
xa_air_l_rcc_let_merge(Ks, Bad, Fpar) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Fpar;
        false -> case al_truthy(xa_sb_has_p(al_car(Ks), Bad)) of
            true -> xa_air_l_rcc_let_merge(al_cdr(Ks), Bad, Fpar);
            false -> xa_air_l_rcc_let_merge(al_cdr(Ks), Bad, xa_sb_put(al_car(Ks), true, Fpar))
        end
    end.

%% Worklist walk over expressions `stk` classifying every `let` / `let*` binding name as statically f64 (`good`) or
%% not (`bad`); returns `(good . bad)`.
xa_air_l_rcc_let_scan(Stk, Fpar, FnSigs, Good, Bad) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(Good, Bad);
        false ->
            E = al_car(Stk),
            Hn = case ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E))) of
                true -> al_str(al_car(E));
                false -> ""
            end,
            case (not (is_list(E) andalso E =/= [])) of
                true -> xa_air_l_rcc_let_scan(al_cdr(Stk), Fpar, FnSigs, Good, Bad);
                false -> case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                    true -> xa_air_l_rcc_let_scan(al_cdr(Stk), Fpar, FnSigs, Good, Bad);
                    false -> case (((Hn =:= "let") orelse (Hn =:= "let*")) andalso
                        al_pairp(al_cdr(E)) andalso
                        al_truthy(xa_air_proper_list_p(al_car(al_cdr(E))))) of
                        true -> R = xa_air_l_rcc_let_binds(al_car(al_cdr(E)), Fpar, FnSigs, Good, Bad, al_cdr(al_cdr(E)), al_cdr(Stk)),
                        xa_air_l_rcc_let_scan(al_nth(2, R), Fpar, FnSigs, al_nth(0, R), al_nth(1, R));
                        false -> xa_air_l_rcc_let_scan(xa_air_l_rcc_push_all(E, al_cdr(Stk)), Fpar, FnSigs, Good, Bad)
                    end
                end
            end
    end.

%% Classifies the bindings `bs` of one `let` (see xa-air-l-rcc-let-scan), pushing their inits and the body forms `body`
%% onto `stk`; returns `(good bad stk)`.
xa_air_l_rcc_let_binds(Bs, Fpar, FnSigs, Good, Bad, Body, Stk) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> [Good, Bad, xa_air_l_rcc_push_all(Body, Stk)];
        false ->
            B = al_car(Bs),
            V = case is_atom(B) of
                true -> B;
                false -> case ((is_list(B) andalso B =/= []) andalso al_pairp(al_car(B))) of
                    true -> al_car(al_car(B));
                    false -> case (is_list(B) andalso B =/= []) of
                        true -> al_car(B);
                        false -> nil
                    end
                end
            end,
            Nm = case is_atom(V) of
                true -> al_str(V);
                false -> nil
            end,
            Init = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_car(al_cdr(B));
                false -> nil
            end,
            Ok = case (not (Nm =:= nil orelse Nm =:= [])) of
                true ->
                    case (is_list(B) andalso B =/= []) of
                        true ->
                            case al_pairp(al_cdr(B)) of
                                true ->
                                    xa_air_l_rcc_known_f64_tails_p([Init], Fpar, FnSigs);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_l_rcc_let_binds(
                al_cdr(Bs),
                Fpar,
                FnSigs,
                case (al_truthy(Ok) andalso (not (Nm =:= nil orelse Nm =:= []))) of
                    true -> xa_sb_put(Nm, true, Good);
                    false -> Good
                end,
                case ((not al_truthy(Ok)) andalso (not (Nm =:= nil orelse Nm =:= []))) of
                    true -> xa_sb_put(Nm, true, Bad);
                    false -> Bad
                end,
                Body,
                case (is_list(B) andalso B =/= []) of
                    true -> xa_air_l_rcc_push_all(al_cdr(B), Stk);
                    false -> Stk
                end
            )
    end.

%% Pushes every element of a (possibly improper) list onto `stk`.
xa_air_l_rcc_push_all(Xs, Stk) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_air_l_rcc_push_all(al_cdr(Xs), al_cons(al_car(Xs), Stk));
        false -> Stk
    end.

%% Choose the unboxed-f64 representations (original definitions `defs`, final closed-world context `ctx`, at most
%% `fcap` raw parameters per function) and return the updated signature table.
xa_air_l_rcc_apply(Defs, Ctx, Fcap, FnSigs) ->
    Sr = xa_air_l_rcc_seed(Defs, Ctx, #{}, #{}),
    Pmu = al_car(Sr),
    Pm0 = xa_air_l_rcc_cap_map(maps:keys(Pmu), Pmu, Fcap, #{}),
    Rset0 = al_cdr(Sr),
    Rset = case (al_len(Rset0) =:= 0) of
        true -> Rset0;
        false ->
            xa_air_l_rcc_ret_fix(
                xa_air_l_rcc_tail_map(Defs, Rset0, xa_air_l_dual_skip(Ctx), #{}),
                Rset0,
                al_wrap((al_len(Rset0) + 2))
            )
    end,
    Pm = case (al_len(Pm0) =:= 0) of
        true -> Pm0;
        false ->
            Pdefs = xa_air_l_rcc_filter_defs(Defs, Pmu, nil),
            xa_air_l_rcc_param_fix(
                Pdefs,
                Pm0,
                Rset,
                xa_air_l_rcc_fpars(Pdefs, Pmu, FnSigs, #{}),
                FnSigs,
                al_wrap((al_len(Pm0) + 8))
            )
    end,
    Names = xa_air_l_rcc_union(maps:keys(Pm), Rset),
    case (Names =:= nil orelse Names =:= []) of
        true -> FnSigs;
        false -> xa_air_l_rcc_attach_direct(Names, Pm, Rset, FnSigs)
    end.

%% Names of `xs` plus the keys of `m` not already in `xs`.
xa_air_l_rcc_union(Xs, M) ->
    xa_air_l_rcc_union_loop(maps:keys(M), xa_air_l_rcc_name_set(Xs, #{}), Xs).

%% Set of names.
xa_air_l_rcc_name_set(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_air_l_rcc_name_set(al_cdr(Xs), xa_sb_put(al_car(Xs), true, Acc))
    end.

%% Append the names not in `seen`.
xa_air_l_rcc_union_loop(Ks, Seen, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> case al_truthy(xa_sb_has_p(al_car(Ks), Seen)) of
            true -> xa_air_l_rcc_union_loop(al_cdr(Ks), Seen, Acc);
            false -> xa_air_l_rcc_union_loop(al_cdr(Ks), xa_sb_put(al_car(Ks), true, Seen), al_cons(al_car(Ks), Acc))
        end
    end.

%% The `(ptys . rty)` representation of function `nm` in `fn-sigs`, or nil for the boxed convention.
xa_air_l_rcc_of(Nm, FnSigs) ->
    Sig = case is_list(Nm) of
        true -> xa_sb_get_val(Nm, FnSigs);
        false -> nil
    end,
    case ((is_list(Sig) andalso Sig =/= []) andalso (xa_list_len(Sig) > 5)) of
        true -> al_nth(5, Sig);
        false -> nil
    end.

%% True when at least one non-entry definition carries a single-value return guard eligible for return-guard elision.
xa_air_l_cw_any_retguard_p(Defs, Tfn) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            D = al_car(Defs),
            (al_null(al_nth(5, D)) andalso
                (not (al_nth(0, D) =:= Tfn)) andalso
                (al_nth(2, D) =:= 1) andalso
                al_pairp(al_nth(7, D)) andalso
                al_null(al_cdr(al_nth(7, D))))
        end) of
            true -> true;
            false -> xa_air_l_cw_any_retguard_p(al_cdr(Defs), Tfn)
        end
    end.

%% Closed-world guard elision and dual entries over resolved `(fn-sigs defs)`: off under `--trace` and `--no-typecheck`.
xa_air_l_cw_apply(Sd, Cmod, Tfn) ->
    FnSigs = case al_truthy(xa_tgt_wasm_p(xa_cmod_target_desc(Cmod))) of
        true -> xa_sb_put(" ?wasm", true, al_nth(0, Sd));
        false -> al_nth(0, Sd)
    end,
    Defs = al_nth(1, Sd),
    case ((not al_null(xa_cmod_trace_fn(Cmod))) orelse al_truthy(xa_cmod_no_typecheck_p(Cmod))) of
        true -> [FnSigs, xa_vlin_sv_strip_defs(Defs, Cmod)];
        false ->
            Locals = xa_cmod_xcmlocals(Cmod),
            Exports = xa_air_l_cw_export_set(xa_cmod_xcmexports(Cmod), #{}),
            Cands0 = xa_air_l_cw_cands(Defs, Locals, Exports, Tfn, #{}),
            Dset = case al_truthy(xa_air_l_dual_on_p(Cmod)) of
                true -> xa_air_l_dual_cands(Defs, Locals, Exports, FnSigs, Cmod, Tfn, Cands0, #{});
                false -> #{}
            end,
            Cands = xa_air_l_dual_merge(maps:keys(Dset), Dset, Cands0),
            case ((al_len(Cands) =:= 0) andalso (not al_truthy(xa_air_l_cw_any_retguard_p(Defs, Tfn)))) of
                true -> [FnSigs, xa_vlin_sv_strip_defs(Defs, Cmod)];
                false ->
                    Sqs = xa_air_l_cw_setq_sets(Defs, nil),
                    Sr = xa_air_l_cwh_solve_fast(Defs, Sqs, Cands, FnSigs, xa_cwh_elig(Defs, Locals, Exports, Tfn, #{})),
                    Res = case (al_len(Dset) > 0) of
                        true -> xa_air_l_dual_finish(Defs, Sqs, Sr, Dset, FnSigs, Cmod, Tfn);
                        false ->
                            [
                                xa_air_l_rcc_apply(Defs, al_car(Sr), xa_air_l_rcc_fp_cap(Cmod), FnSigs),
                                xa_cwh_apply_defs(
                                    xa_air_l_cw_rewrite_defs(Defs, al_car(Sr), al_cdr(Sr), Cmod, Tfn, nil),
                                    Sqs,
                                    al_at(al_car(Sr), 10),
                                    nil
                                )
                            ]
                    end,
                    al_cons(al_put(al_car(Res), 0, xa_air_l_cw_setq_map(Defs, Sqs, #{})), al_cdr(Res))
            end
    end.

%% True for a single return guard descriptor the inline accessor can test without trapping: none, or one descriptor
%% `xa-air-l-sacc-gk-ok-p` accepts.
xa_air_l_sacc_rg_ok_p(Rgs) ->
    case (Rgs =:= nil orelse Rgs =:= []) of
        true -> true;
        false -> case (not (is_list(Rgs) andalso Rgs =/= [])) of
            true -> nil;
            false -> case (not al_null(al_cdr(Rgs))) of
                true -> nil;
                false -> xa_air_l_sacc_gk_ok_p(al_car(Rgs))
            end
        end
    end.

%% True for a field guard descriptor that the non-trapping test (`xa-air-l-emit-guard-test-br`) and the trapping guard
%% (`xa-air-l-emit-one-retguard-nonopt`) both lower to the accessor's own return check: an `h.is`-testable kind, `int`
%% or `num`, a boxed or raw struct, an ADT, a `pvec`, a tuple, a typed length-indexed vector, a singleton symbol, or a
%% nullable or union of such descriptors. An untestable kind name stays excluded (the two forms would disagree).
xa_air_l_sacc_gk_ok_p(Gk) ->
    case is_list(Gk) of
        true -> case xa_air_l_gk_int_p(Gk) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                xa_air_l_kind_testable_p(xa_air_l_gk_expand(Gk))
        end;
        false -> case (not (is_list(Gk) andalso Gk =/= [])) of
            true -> nil;
            false -> case al_truthy(xa_air_l_gk_or_p(Gk)) of
                true -> xa_air_l_sacc_gks_ok_p(al_cdr(Gk));
                false -> case (al_car(Gk) =:= opt) of
                    true -> xa_air_l_sacc_gk_ok_p(xa_air_l_gk_opt_inner(Gk));
                    false -> case (al_car(Gk) =:= struct) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (al_car(Gk) =:= 'raw-f64-struct') of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (al_car(Gk) =:= 'raw-i64-struct') of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case (al_car(Gk) =:= adt) of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    case (al_car(Gk) =:= pvec) of
                                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                        _ ->
                                                            case (al_car(Gk) =:= tup) of
                                                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                _ ->
                                                                    case xa_air_l_gk_tvec_p(Gk) of
                                                                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                        _ ->
                                                                            xa_air_l_gk_symlit_p(Gk)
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

%% True when every member of a union guard's (proper) member list passes `xa-air-l-sacc-gk-ok-p`.
xa_air_l_sacc_gks_ok_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false -> case (not (is_list(Ms) andalso Ms =/= [])) of
            true -> nil;
            false -> case al_truthy(xa_air_l_sacc_gk_ok_p(al_car(Ms))) of
                true -> xa_air_l_sacc_gks_ok_p(al_cdr(Ms));
                false -> nil
            end
        end
    end.

%% Field slot `k` when the single-form body `body` of a one-parameter definition is `(vec-ref p k)` on its parameter
%% `p` (the builtin, unshadowed by a definition or the parameter of that name) with a fixnum literal `k`, else nil.
xa_air_l_sacc_body_slot(Params, Body, FnSigs) ->
    case ((not (is_list(Params) andalso Params =/= [])) orelse
        (not al_null(al_cdr(Params))) orelse
        (not (is_list(Body) andalso Body =/= [])) orelse
        (not al_null(al_cdr(Body)))) of
        true -> nil;
        false ->
            E = al_car(Body),
            case (al_truthy(xa_air_proper_list_p(E)) andalso
                (xa_list_len(E) =:= 3) andalso
                is_atom(al_car(E)) andalso
                is_atom(al_nth(1, E)) andalso
                (al_nth(1, E) =:= al_car(Params)) andalso
                (not (al_car(E) =:= al_car(Params))) andalso
                is_number(al_nth(2, E)) andalso
                (not is_float(al_nth(2, E))) andalso
                al_truthy(xa_air_l_fixnum_fits(al_nth(2, E)))) of
                true ->
                    Hn = al_str(al_car(E)),
                    case (((Hn =:= "vec-ref") andalso (not al_truthy(xa_sb_has_p(Hn, FnSigs)))) orelse
                        (al_truthy(xa_bi_alias_p(Hn)) andalso (xa_bi_name(Hn) =:= "vec-ref"))) of
                        true -> al_nth(2, E);
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Accessor descriptor `(k nf tag rguards)` of scanned definition `d`, or nil when it is not an inlinable boxed struct
%% field accessor (one struct parameter, `(vec-ref p k)` body with `1 <= k <= nf`, one pure return, no raw convention).
xa_air_l_sacc_entry(D, FnSigs, Cmod) ->
    Fname = al_nth(0, D),
    Fhit = xa_sb_get(Fname, xa_cmod_xcmfuns(Cmod)),
    Ftypes = al_car(xa_cmod_typtbl(Cmod)),
    Thit = case (Ftypes =:= nil orelse Ftypes =:= []) of
        true -> nil;
        false -> xa_sb_get(Fname, Ftypes)
    end,
    Sig = xa_sb_get_val(Fname, FnSigs),
    K = case (Fhit =:= nil orelse Fhit =:= []) of
        true -> nil;
        false -> xa_air_l_sacc_body_slot(al_nth(2, al_cdr(Fhit)), al_nth(3, al_cdr(Fhit)), FnSigs)
    end,
    Pts = case (Thit =:= nil orelse Thit =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Thit))
    end,
    Desc = case ((is_list(Pts) andalso Pts =/= []) andalso al_null(al_cdr(Pts))) of
        true -> xa_air_l_cmod_struct_ret_guard(al_car(Pts), Cmod);
        false -> nil
    end,
    case (is_number(K) andalso
        (is_list(Desc) andalso Desc =/= []) andalso
        (al_car(Desc) =:= struct) andalso
        (K >= 1) andalso
        (K =< al_nth(1, Desc)) andalso
        al_null(al_nth(5, D)) andalso
        (xa_list_len(al_nth(1, D)) =:= 1) andalso
        (al_nth(2, D) =:= 1) andalso
        (is_list(Sig) andalso Sig =/= []) andalso
        (xa_list_len(Sig) =< 6) andalso
        (al_nth(1, Sig) =:= 1) andalso
        (al_nth(2, Sig) =:= 0) andalso
        al_null(xa_air_l_nth_or_nil(Sig, 5)) andalso
        al_truthy(xa_air_l_sacc_rg_ok_p(al_nth(7, D)))) of
        true -> [K, al_nth(1, Desc), al_nth(2, Desc), al_nth(7, D)];
        false -> nil
    end.

%% Mark the signature of every inlinable boxed struct field accessor among `defs` with its descriptor.
xa_air_l_sacc_sigs(Defs, FnSigs, Cmod) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> FnSigs;
        false ->
            E = xa_air_l_sacc_entry(al_car(Defs), FnSigs, Cmod),
            Nm = al_nth(0, al_car(Defs)),
            Sig = case (E =:= nil orelse E =:= []) of
                true -> nil;
                false -> xa_sb_get_val(Nm, FnSigs)
            end,
            xa_air_l_sacc_sigs(
                al_cdr(Defs),
                case (E =:= nil orelse E =:= []) of
                    true -> FnSigs;
                    false ->
                        xa_sb_put(
                            Nm,
                            [
                                al_nth(0, Sig),
                                al_nth(1, Sig),
                                al_nth(2, Sig),
                                al_nth(3, Sig),
                                xa_air_l_nth_or_nil(Sig, 4),
                                nil,
                                sacc,
                                E
                            ],
                            FnSigs
                        )
                end,
                Cmod
            )
    end.

%% Add -O2 accessor descriptors to the `(fn-sigs defs)` scan result; unchanged without -O2 or types, and in
%% instrumented builds (`--trace`, `--profile`, `--check-contracts`), which keep every call as written.
xa_air_l_sacc_apply(Sd, Cmod) ->
    case ((not al_truthy(xa_cmod_o2_p(Cmod))) orelse
        al_null(xa_cmod_typtbl(Cmod)) orelse
        (not al_null(xa_cmod_trace_fn(Cmod))) orelse
        al_truthy(xa_cmod_no_typecheck_p(Cmod)) orelse
        (not al_null(xa_cmod_xcmprof(Cmod))) orelse
        al_truthy(xa_cmod_contracts_p(Cmod))) of
        true -> Sd;
        false -> [xa_air_l_sacc_sigs(al_nth(1, Sd), al_nth(0, Sd), Cmod), al_nth(1, Sd)]
    end.

%% Attach the `-O2` inter-procedural length facts (`bcetbl`, see `xa-o2-bce-rel-merge`) to the parameters of each
%% `def-` definition they hold for: `(range 0 MAX-FIXNUM)` on a parameter every call passes a non-negative fixnum,
%% `(len-is K)` on one every call passes exactly `K` elements, and one `(len-class "cI")` per group of parameters
%% every call passes equally long values. The facts reach the entry parameters and their `body_0` copies, and every
%% self call (the back edge into either) is one of the calls the analysis checked, so they hold on every entry.
xa_air_l_bce_apply(Sd, Cmod) ->
    Bt = case al_truthy(xa_cmod_o2_p(Cmod)) of
        true -> xa_lintbl_bce(xa_cmod_lintbl(Cmod));
        false -> nil
    end,
    case (Bt =:= nil orelse Bt =:= []) of
        true -> Sd;
        false -> [al_nth(0, Sd), xa_air_l_bce_defs(al_nth(1, Sd), Bt, nil)]
    end.

%% Rebuild every definition record that has a `bcetbl` entry.
xa_air_l_bce_defs(Defs, Bt, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Defs),
            Ent = case ((is_list(D) andalso D =/= []) andalso is_list(al_nth(0, D))) of
                true -> xa_sb_get_val(al_nth(0, D), Bt);
                false -> nil
            end,
            xa_air_l_bce_defs(
                al_cdr(Defs),
                Bt,
                al_cons(case (is_list(Ent) andalso Ent =/= []) of
                    true -> xa_air_l_bce_def(D, Ent);
                    false -> D
                end, Acc)
            )
    end.

%% One definition record with its parameter specs (slot 1) extended by entry `(ge0s lelens eqls lenks)`.
xa_air_l_bce_def(D, Ent) ->
    Groups = xa_air_l_bce_classes(al_nth(2, Ent), nil),
    [al_nth(0, D) | al_cons(xa_air_l_bce_params(al_nth(1, D), al_nth(0, Ent), al_nth(3, Ent), Groups, nil), al_cdr(al_cdr(D)))].

%% Group the parameter names linked by equal-length pairs `prs` into disjoint, transitively closed classes.
xa_air_l_bce_classes(Prs, Groups) ->
    case (Prs =:= nil orelse Prs =:= []) of
        true -> Groups;
        false ->
            xa_air_l_bce_classes(
                al_cdr(Prs),
                xa_air_l_bce_link(al_car(al_car(Prs)), al_cdr(al_car(Prs)), Groups)
            )
    end.

%% Merge the classes of names `a` and `b`.
xa_air_l_bce_link(A, B, Groups) ->
    Ga = xa_air_l_bce_group_of(A, Groups),
    Gb = xa_air_l_bce_group_of(B, Groups),
    case ((not (Ga =:= nil orelse Ga =:= [])) andalso (Ga =:= Gb)) of
        true -> Groups;
        false ->
            al_cons(xa_air_h2l_bce_union(
    case (Ga =:= nil orelse Ga =:= []) of
        true -> [A];
        false -> Ga
    end,
    case (Gb =:= nil orelse Gb =:= []) of
        true -> [B];
        false -> Gb
    end
), xa_air_l_bce_drop_groups(Groups, Ga, Gb, nil))
    end.

%% The class containing `nm`, else nil.
xa_air_l_bce_group_of(Nm, Groups) ->
    case (Groups =:= nil orelse Groups =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_h2l_bce_mem_p(Nm, al_car(Groups))) of
            true -> al_car(Groups);
            false -> xa_air_l_bce_group_of(Nm, al_cdr(Groups))
        end
    end.

%% `groups` without classes `ga` and `gb`.
xa_air_l_bce_drop_groups(Groups, Ga, Gb, Acc) ->
    case (Groups =:= nil orelse Groups =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((al_car(Groups) =:= Ga) orelse (al_car(Groups) =:= Gb)) of
            true -> xa_air_l_bce_drop_groups(al_cdr(Groups), Ga, Gb, Acc);
            false -> xa_air_l_bce_drop_groups(al_cdr(Groups), Ga, Gb, al_cons(al_car(Groups), Acc))
        end
    end.

%% Index of the class containing `nm` in `groups`, else nil.
xa_air_l_bce_group_idx(Nm, Groups, I) ->
    case (Groups =:= nil orelse Groups =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_h2l_bce_mem_p(Nm, al_car(Groups))) of
            true -> I;
            false -> xa_air_l_bce_group_idx(Nm, al_cdr(Groups), al_wrap((I + 1)))
        end
    end.

%% Value paired with name `nm` in an association list of `(name . value)` cells, else nil.
xa_air_l_bce_assoc(Nm, Al) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Al)) =:= Nm) of
            true -> al_cdr(al_car(Al));
            false -> xa_air_l_bce_assoc(Nm, al_cdr(Al))
        end
    end.

%% Parameter specs `(name type facts)` with the facts of each name added.
xa_air_l_bce_params(Ps, Ge0s, Lenks, Groups, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            Pn = case (is_list(P) andalso P =/= []) of
                true -> xa_air_ident_str(al_nth(0, P));
                false -> nil
            end,
            F0 = case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P)) andalso al_pairp(al_cdr(al_cdr(P)))) of
                true -> al_nth(2, P);
                false -> nil
            end,
            Lk = case is_list(Pn) of
                true -> xa_air_l_bce_assoc(Pn, Lenks);
                false -> nil
            end,
            Gi = case is_list(Pn) of
                true -> xa_air_l_bce_group_idx(Pn, Groups, 0);
                false -> nil
            end,
            F1 = case (is_list(Pn) andalso al_truthy(xa_air_h2l_bce_mem_p(Pn, Ge0s))) of
                true -> al_cons(["range", 0, 1152921504606846975], F0);
                false -> F0
            end,
            F2 = case is_number(Lk) of
                true -> al_cons(["len-is", Lk], F1);
                false -> F1
            end,
            F3 = case is_number(Gi) of
                true -> al_cons(["len-class", ("c" ++ al_str(Gi))], F2);
                false -> F2
            end,
            xa_air_l_bce_params(
                al_cdr(Ps),
                Ge0s,
                Lenks,
                Groups,
                al_cons(case ((F3 =:= F0) orelse (not al_pairp(al_cdr(P)))) of
                    true -> P;
                    false -> [al_nth(0, P), al_nth(1, P), F3]
                end, Acc)
            )
    end.

%% Extract function definitions and top-level forms from a compiler module (`cmod`), append `xa_main`,
%% and resolve return arities.
xa_air_l_scan_cmod(Cmod0, TopFn, ExtSigs) ->
    Cmod = xa_bor_cmod_with_ext(xa_rec_cmod_add_preds(xa_rstl_lower_cmod(Cmod0))),
    Tfn = case (TopFn =:= nil orelse TopFn =:= []) of
        true -> "xa_main";
        false -> case (is_list(TopFn) andalso (al_len(TopFn) > 0)) of
            true -> TopFn;
            false -> Ts = xa_air_ident_str(TopFn),
            case is_list(Ts) of
                true -> Ts;
                false -> "xa_main"
            end
        end
    end,
    Tt = xa_cmod_typtbl(Cmod),
    Ftypes = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    Ffi = xa_cmod_ffi(Cmod),
    Exts = case (is_list(Ffi) andalso Ffi =/= []) of
        true -> al_car(Ffi);
        false -> nil
    end,
    SigsSeed = xa_air_l_cmod_add_externs(
        Exts,
        case (ExtSigs =:= nil orelse ExtSigs =:= []) of
            true -> #{};
            false -> ExtSigs
        end
    ),
    Dr = xa_air_l_cmod_scan_defs_loop(
        xa_cmod_xcmfunord(Cmod),
        xa_cmod_xcmfuns(Cmod),
        Cmod,
        Ftypes,
        xa_cmod_fncaps(Cmod),
        xa_cmod_trace_fn(Cmod),
        SigsSeed,
        nil
    ),
    case al_truthy(xa_air_err_p(Dr)) of
        true -> Dr;
        false ->
            FnSigs0 = al_car(al_cdr(Dr)),
            DefsRev = al_cdr(al_cdr(Dr)),
            Tops = xa_cmod_xcmtops(Cmod),
            Sr = case (Tops =:= nil orelse Tops =:= []) of
                true -> xa_air_ok(xa_air_l_resolve_retcnts(lists:reverse(DefsRev), FnSigs0));
                false -> xa_air_l_scan_top_loop(Tops, FnSigs0, DefsRev, nil, Tfn)
            end,
            case al_truthy(xa_air_err_p(Sr)) of
                true -> Sr;
                false ->
                    xa_air_ok(
                        xa_air_l_loop_opt_apply(
                            xa_air_l_std_getor_apply(
                                xa_air_l_sacc_apply(xa_air_l_bce_apply(xa_air_l_cw_apply(al_cdr(Sr), Cmod, Tfn), Cmod), Cmod),
                                Cmod
                            ),
                            Cmod
                        )
                    )
            end
    end.

%% Marks every definition of an `-O2` module for the AIR-L loop pass (field 14: `'acr-preempt` under preemptive ACR,
%% else `t`, wasm32 included via SIMD128); lowering turns it into function attributes.
xa_air_l_loop_opt_apply(Sd, Cmod) ->
    Lo0 = case al_truthy(xa_cmod_o2_p(Cmod)) of
        true ->
            case al_truthy(xa_cmod_acr_preempt_p(Cmod)) of
                true -> 'acr-preempt';
                false -> true
            end;
        false -> nil
    end,
    Lo = case (al_truthy(Lo0) andalso al_truthy(xa_cmod_opt_size_p(Cmod))) of
        true -> al_cons(size, Lo0);
        false -> Lo0
    end,
    Fast = (xa_cmod_fp_contract_key(Cmod) =:= "fp-contract=fast"),
    case (al_truthy(Lo) orelse al_truthy(Fast)) of
        true ->
            [al_nth(0, Sd) | al_cons(xa_air_l_loop_opt_defs(
    al_nth(1, Sd),
    case al_truthy(Fast) of
        true -> al_cons('fp-contract-fast', Lo);
        false -> Lo
    end,
    nil
), al_cdr(al_cdr(Sd)))];
        false -> Sd
    end.

%% Tail-recursive definition loop of xa-air-l-loop-opt-apply.
xa_air_l_loop_opt_defs(Defs, Tag, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Defs),
            xa_air_l_loop_opt_defs(
                al_cdr(Defs),
                Tag,
                al_cons((xa_dws_pad13(
                    D,
                    0,
                    case (xa_list_len(D) > 13) of
                        true -> al_nth(13, D);
                        false -> nil
                    end,
                    nil
                ) ++ [Tag]), Acc)
            )
    end.

%% Determine module-wide `pureclop` for `cmod` lowering: true when requested because the capability
%% checker (`xa-check-fn-caps-mod`) already validated per-function `!dyn` requirements, so the
%% per-function declared-caps test in `xa-air-l-pure-clo-ok-p` is authoritative even when the
%% module has escaping effectful closures (`" ?xe " = 1`).
xa_air_l_cmod_pure_clo_p(Cmod, PureCloVerified) ->
    (not (PureCloVerified =:= nil orelse PureCloVerified =:= [])).

%% Lower an entire compiler module (`cmod`) into a target-independent AIR-H module with converged
%% interprocedural effects.
xa_air_l_lower_mod_cmod_opts(Cmod, TopFn, Opts) ->
    Op = xa_air_l_cmod_parse_opts(Opts),
    ModName = al_nth(0, Op),
    PureCloVerified = xa_air_l_cmod_pure_clo_p(Cmod, al_nth(1, Op)),
    ExtSigs = al_nth(2, Op),
    Mn = begin
        S = xa_air_ident_str(ModName),
        case is_list(S) of
            true -> S;
            false -> "module"
        end
    end,
    Tfn = case (TopFn =:= nil orelse TopFn =:= []) of
        true -> "xa_main";
        false -> case (is_list(TopFn) andalso (al_len(TopFn) > 0)) of
            true -> TopFn;
            false -> Ts = xa_air_ident_str(TopFn),
            case is_list(Ts) of
                true -> Ts;
                false -> "xa_main"
            end
        end
    end,
    Sr = xa_air_l_scan_cmod(Cmod, Tfn, ExtSigs),
    case al_truthy(xa_air_err_p(Sr)) of
        true -> Sr;
        false ->
            FnSigs = al_nth(0, al_cdr(Sr)),
            Defs = al_nth(1, al_cdr(Sr)),
            CbMap = xa_ffi_collect_callback_map(Cmod),
            HasCb = ((not (CbMap =:= nil orelse CbMap =:= [])) andalso (al_len(CbMap) > 0)),
            HasExt = case xa_air_l_has_extern_c_sigs_p(FnSigs) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    HasCb
            end,
            St0 = xa_air_l_mk_st(FnSigs, xa_air_l_cb_data_tbl(CbMap), nil, 0),
            St0a = xa_air_l_st_set_opts(St0, PureCloVerified, nil, nil, Tfn),
            Lr = xa_air_l_lower_defs_loop(Defs, St0a, nil),
            case al_truthy(xa_air_err_p(Lr)) of
                true -> Lr;
                false ->
                    Fns0 = al_car(al_cdr(Lr)),
                    Data = al_cdr(al_cdr(Lr)),
                    Fns = xa_air_l_tag_mod_locals(xa_air_l_fix_effects_opts(Fns0, nil), Cmod, Tfn, CbMap),
                    Mattrs = ["target-independent"],
                    xa_air_ok(xa_air_mk_mod(Mn, Data, Fns, Mattrs))
            end
    end.

%% Public API: lower module forms to AIR-H with a custom entry function name and pure-closure verification flag.
xa_air_lower_mod_forms_opts(ModName, Forms, TopFnName, PureCloVerified) ->
    xa_air_lower_mod_forms_ext(ModName, Forms, TopFnName, PureCloVerified, nil).

%% Public API: lower module forms to AIR-H with a custom entry function name.
xa_air_lower_mod_forms(ModName, Forms, TopFnName) ->
    xa_air_lower_mod_forms_opts(ModName, Forms, TopFnName, nil).

%% Public API: lower module forms to AIR-H using the default `xa_main` entry function name.
xa_air_lower_forms(ModName, Forms) ->
    xa_air_lower_mod_forms(ModName, Forms, "xa_main").

%% Public API: parse an ALIEN source string and lower it into an AIR-H module.
xa_air_lower_str(ModName, Src) ->
    case (not is_list(Src)) of
        true -> xa_air_err("air-lower: expected string source");
        false ->
            Forms = xa_std_parse_lisp(Src),
            xa_air_lower_forms(ModName, Forms)
    end.

%% Public API: parse, lower to AIR-H, verify, and pretty-print the module as AIR text.
xa_air_lower_to_text(ModName, Src) ->
    Lr = xa_air_lower_str(ModName, Src),
    case al_truthy(xa_air_err_p(Lr)) of
        true -> Lr;
        false ->
            Mod = al_cdr(Lr),
            PrivP = xa_air_v_has_attr_p(xa_air_mod_attrs(Mod), "privileged"),
            Vr = xa_air_verify_mod_opts(Mod, PrivP),
            case al_null(al_car(Vr)) of
                true -> xa_air_err(xa_air_l_join_errs(al_nth(1, Vr), ""));
                false -> xa_air_ok(xa_air_print_mod(Mod))
            end
    end.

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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

