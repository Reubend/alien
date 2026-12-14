% [Alien pure view (erlang) | 218 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xar_num_type_uses/1, xar_np_expr/4, xar_np_def/4, xar_t11_num_pass/2, xar_num_impls_last/2, xar_t11_prepare/2, xar_t11_stbl/3, xar_t11_fresh/2, xar_t11_int_name/2, xar_t11_num_name/1, xar_t11_num_prelude/2, xar_t11_erl_num_helpers/1, xar_def_sig_parts/1, xar_bang_sym_p/1, xar_bang_sym_name/1, xar_cap_type_arg_p/1, xar_evset_eff_arg_p/3, xar_builtin_type_ctor_p/1, xar_eff_type_arg_p/3, xar_strip_eff_args_loop/4, xar_any_eff_shaped_arg_p/1, xar_strip_eff_type_args/4, xar_vec_len_lit/1, xar_vec_tail_len/1, xar_prim_vec_len/1, xar_prim_vec_head_p/1, xar_len_cmt/1, xar_prim_vec_elem/2, xar_go_prim_vec_elem/1, xar_cpp_prim_vec_elem/1, xar_erl_prim_vec_elem/1, xar_disambig_tparams/3, xar_known_prim_type_p/1, xar_all_tparams_has_p/2, xar_resolve_type_tparams/3, xar_has_zero_type_in_ctx_p/3, xar_is_type_expr_list_ctx_p/4, xar_is_type_expr_ctx_p/4, xar_is_type_expr_in_p/3, xar_is_type_expr_p/2, xar_split_typed_param/1, xar_split_typed_item/1, xar_split_let_lhs/1, xar_paren_close_idx/4, xar_paren_wrapped_p/1, xar_flatten_or_args_loop/2, xar_flatten_or_args/1, xar_ty_nil_member_p/1, xar_or_split_nil_loop/3, xar_ty_opt_p/1, xar_canon_or_nil_ty/1, xar_type_alias_target/3, xar_expand_ty_alias/4, xar_dedup_strs_loop/3, xar_dedup_strs/1, xar_strip_blk_cmts/1, xar_strip_blk_cmts_list/2, xar_render_type_list_in/6, xar_render_type_list/5, xar_ts_fn_args_loop/3, xar_render_type_in/5, xar_render_type/4, xar_tparam_strs_to_set/2, xar_ext_type_app_p/2, xar_any_eff_arg_for_evset_p/2, xar_struct_fields_ctx/4, xar_struct_fields_with/3, xar_struct_fields/2, xar_field_names_loop/2, xar_field_tys_loop/3, xar_split_contracts_loop/4, xar_cap_name_valid_p/1, xar_cap_sym_valid_p/1, xar_cap_sym_valid_ev_p/2, xar_cap_list_valid_p/1, xar_cap_list_valid_ev_p/2, xar_cap_spec_valid_p/1, xar_cap_spec_valid_ev_p/2, xar_eff_sym_valid_p/1, xar_eff_spec_valid_p/1, xar_cap_spec_pure_p/1, xar_split_defun_cap_ev/2, xar_split_defun_cap/1, xar_fmt_cap_spec_list/2, xar_fmt_cap_spec/1, xar_split_ret_refinement_tp/4, xar_split_ret_refinement_ctx/3, xar_split_ret_refinement/2, xar_split_defun_body/1, xar_split_defun_parts_ev/2, xar_split_defun_parts_ex/1, xar_split_defun_parts/1, xar_push_list_rev/2, xar_is_io_builtin_p/1, xar_prescan_expr_loop/6, xar_data_fields_have_name_p/3, xar_data_variants_have_field_p/3, xar_data_pick_dtag_loop/3, xar_data_pick_dtag/1, xar_data_self_flags/3, xar_scan_decl_cases/1, xar_doc_strip_semi/3, xar_doc_strip_cr/3, xar_doc_divider_loop/4, xar_doc_add_comment_line/4, xar_doc_blank_loop/3, xar_doc_blank_line_p/1, xar_doc_trim_head/1, xar_doc_finalize/1, xar_doc_put/3, xar_doc_skip_ws/5, xar_scan_docblocks_loop/11, xar_scan_docblocks/1, xar_pascal_base_for/2, xar_add_tparams_map/2, xar_mod_add_struct_def_names/3, xar_mod_add_data_var_defs/2, xar_mod_add_variant_field_defs/3, xar_prescan_mod_exps/3, xar_mod_put_def/3, xar_data_var_raws/2, xar_prescan_data_variants/5, xar_impl_rec_form/1, xar_impl_rec_mod/1, xar_impl_rec_al/1, xar_impl_rec_uq/1, xar_impl_rec_env/2, xar_ctx_extract_pfx_loop/5, xar_ctx_aliases/1, xar_ctx_unqual/1, xar_resolve_trait_key_raw/5, xar_resolve_trait_key_env/3, xar_resolve_trait_key_ctx/3, xar_method_trait_in/3, xar_prescan_trait_methods/5, xar_prescan_trait/4, xar_put_exp_list/2, xar_prescan_expand_trait_exps_loop/4, xar_prescan_expand_trait_exps/2, xar_prescan_impl_names/3, xar_prescan_impl_ctx/4, xar_trait_form_of/2, xar_trait_impl_recs/2, xar_trait_impls/2, xar_impl_is_last_rec_p/3, xar_impl_is_last_in_mod_p/4, xar_trait_has_impl_in_mod_p/2, xar_method_trait/2, xar_trait_key_mod/2, xar_trait_key_base/2, xar_trait_owns_method_p/3, xar_trait_pascal_in/5, xar_trait_pascal/3, xar_prescan_type_hdrs_loop/4, xar_mod_ctx_empty/1, xar_mod_ctx_add_only/3, xar_mod_ctx_add_all_mod/3, xar_mod_ctx_add_only_keys/3, xar_mod_ctx_apply_import/3, xar_prescan_type_fields_loop/4, xar_prescan_param_preds/2, xar_prescan_top_loop_mod/13, xar_prescan_varfns_loop/3, xar_lambda_rest_k/1, xar_prescan_lamvars_put/3, xar_prescan_lamvars_binds/2, xar_prescan_lamvars_params/2, xar_prescan_lamvars_push/2, xar_prescan_lamvars_loop/2, xar_lamvar_call_k/2, xar_sized_vec_push/3, xar_sized_vec_child_tpset/2, xar_sized_vec_form_p/3, xar_prescan_sized_vec_loop/2, xar_prescan_top_loop/11, xar_prescan_with_cases/2, xar_prescan/1, xar_format_effects/1, xar_render_py_tvar_names/2, xar_render_banner/2]).

%% Walk every form for an `int`, `num` or `number` symbol outside call-head and quoted positions,
%% returning `(values uses-int uses-num)` straight from the AST (comments and strings never count).
xar_num_type_uses(Forms) ->
    xar_num_uses_loop(Forms, nil, nil).

%% Worklist walk of `xar-num-type-uses`.
% local
xar_num_uses_loop(Todo, Ui, Un) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true -> {values, Ui, Un};
        false -> case (not (is_list(Todo) andalso Todo =/= [])) of
            true -> {values, Ui, Un};
            false -> X = al_car(Todo),
            case is_atom(X) of
                true -> K = xar_num_kind_of_type(X),
                xar_num_uses_loop(
                    al_cdr(Todo),
                    case Ui of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (K =:= int) end,
                    case Un of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> (K =:= num) end
                );
                false -> case ((is_list(X) andalso X =/= []) andalso
                    is_atom(al_car(X)) andalso
                    al_truthy(xar_str_eq2(al_str(al_car(X)), "quote", "quasiquote"))) of
                    true -> xar_num_uses_loop(al_cdr(Todo), Ui, Un);
                    false -> case ((is_list(X) andalso X =/= []) andalso is_atom(al_car(X))) of
                        true -> xar_num_uses_loop(xar_append_fast(xar_strip_nonlist0(al_cdr(X)), al_cdr(Todo)), Ui, Un);
                        false -> case (is_list(X) andalso X =/= []) of
                            true -> xar_num_uses_loop(xar_append_fast(xar_strip_nonlist0(X), al_cdr(Todo)), Ui, Un);
                            false -> xar_num_uses_loop(al_cdr(Todo), Ui, Un)
                        end
                    end
                end
            end
        end
    end.

%% Proper-list prefix of a possibly dotted list.
% local
xar_strip_nonlist0(Xs) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> al_cons(al_car(Xs), xar_strip_nonlist0(al_cdr(Xs)));
        false -> nil
    end.

%% Header name of a definition form, lowercased, or `""`.
% local
% -spec xar_np_def_name(any()) -> string().
xar_np_def_name(F) ->
    H = al_car(al_cdr(F)),
    case is_atom(H) of
        true -> string:lowercase(al_str(H));
        false -> case ((is_list(H) andalso H =/= []) andalso is_atom(al_car(H))) of
            true -> string:lowercase(al_str(al_car(H)));
            false -> ""
        end
    end.

%% True for a `def`/`def-`/`defun`/`defun-local` form with a parameter list.
% local
% -spec xar_np_def_p(any()) -> boolean().
xar_np_def_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case is_atom(al_car(F)) of
                true ->
                    case (al_truthy(xar_str_eq2(al_str(al_car(F)), "def", "def-")) orelse
                        al_truthy(xar_str_eq2(al_str(al_car(F)), "defun", "defun-local"))) of
                        true ->
                            (al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F))));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Return kind and per-parameter kinds of a definition, the call-site facts the pass needs.
% local
xar_np_sig(F) ->
    Params = al_car(al_cdr(al_cdr(F))),
    Rest = al_cdr(al_cdr(al_cdr(F))),
    Rk = case ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        al_truthy(xar_str_eq2(al_str(al_car(Rest)), "->", "|->|")) andalso
        al_pairp(al_cdr(Rest))) of
        true -> xar_num_kind_of_type(al_car(al_cdr(Rest)));
        false -> nil
    end,
    al_vec([Rk, xar_np_param_kinds(Params, nil)]).

%% Kinds of a parameter list (stopping at `&rest`, whose collected list is never numeric).
% local
xar_np_param_kinds(Params, Acc) ->
    case (not (is_list(Params) andalso Params =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (is_atom(al_car(Params)) andalso (string:lowercase(al_str(al_car(Params))) =:= "&rest")) of
            true -> lists:reverse(Acc);
            false -> case (al_pairp(al_car(Params)) andalso al_pairp(al_cdr(al_car(Params)))) of
                true -> xar_np_param_kinds(
                    al_cdr(Params),
                    al_cons(xar_num_kind_of_type(al_car(al_cdr(al_car(Params)))), Acc)
                );
                false -> xar_np_param_kinds(al_cdr(Params), al_cons(nil, Acc))
            end
        end
    end.

%% Collect `fn-low -> #(ret-kind param-kinds)` for every definition (top level and in modules).
% local
xar_np_ftbl(Forms, Tbl) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Tbl;
        false -> case al_truthy(xar_np_def_p(al_car(Forms))) of
            true -> xar_np_ftbl(al_cdr(Forms), al_put(Tbl, xar_np_def_name(al_car(Forms)), xar_np_sig(al_car(Forms))));
            false -> case (al_pairp(al_car(Forms)) andalso
                is_atom(al_car(al_car(Forms))) andalso
                (al_str(al_car(al_car(Forms))) =:= "module")) of
                true -> xar_np_ftbl(al_cdr(Forms), xar_np_ftbl(al_cdr(al_cdr(al_car(Forms))), Tbl));
                false -> xar_np_ftbl(al_cdr(Forms), Tbl)
            end
        end
    end.

%% Bind typed parameters to their numeric kinds and shadow untyped ones.
% local
xar_np_bind_params(Params, Env) ->
    case (not (is_list(Params) andalso Params =/= [])) of
        true -> Env;
        false -> case is_atom(al_car(Params)) of
            true -> xar_np_bind_params(al_cdr(Params), maps:remove(string:lowercase(al_str(al_car(Params))), Env));
            false -> case (al_pairp(al_car(Params)) andalso
                is_atom(al_car(al_car(Params))) andalso
                al_pairp(al_cdr(al_car(Params)))) of
                true -> K = xar_num_kind_of_type(al_car(al_cdr(al_car(Params)))),
                Nm = string:lowercase(al_str(al_car(al_car(Params)))),
                xar_np_bind_params(
                    al_cdr(Params),
                    case (K =:= nil orelse K =:= []) of
                        true -> maps:remove(Nm, Env);
                        false -> al_put(Env, Nm, K)
                    end
                );
                false -> xar_np_bind_params(al_cdr(Params), Env)
            end
        end
    end.

%% Helper symbol for one checked operation (`al-int-add`, `al-num-mul`, ...).
% local
% -spec xar_np_op_sym(string(), string()) -> any().
xar_np_op_sym(Kind, Op) ->
    al_sym(("al-" ++ Kind ++ "-" ++ xar_np_op_name(Op))).

%% Name of an arithmetic operator inside a helper symbol.
% local
% -spec xar_np_op_name(string()) -> string().
xar_np_op_name(Op) ->
    case (Op =:= "+") of
        true -> "add";
        false -> case (Op =:= "-") of
            true -> "sub";
            false -> "mul"
        end
    end.

%% Fold operands left-associatively into nested binary helper calls.
% local
xar_np_fold(Hs, Args) ->
    case al_null(al_cdr(Args)) of
        true -> al_car(Args);
        false -> xar_np_fold(Hs, al_cons([Hs, al_car(Args), al_car(al_cdr(Args))], al_cdr(al_cdr(Args))))
    end.

%% Wrap a Rust value bound for a `num` slot in `al-num-from` unless it is already a `num`.
% local
% -spec xar_np_num_arg(any(), any(), string()) -> any().
xar_np_num_arg(E, K, Lang) ->
    case ((Lang =:= "rust") andalso (not (K =:= num))) of
        true -> [al_sym("al-num-from"), E];
        false -> E
    end.

%% Rewrite a list of expressions, returning `(values exprs kinds)`.
% local
% -spec xar_np_list(any(), any(), any(), string(), any(), any()) -> any().
xar_np_list(Xs, Env, Ftbl, Lang, AccE, AccK) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> {values, lists:reverse(AccE), lists:reverse(AccK)};
        false ->
            {values, E, K} = xar_np_expr(al_car(Xs), Env, Ftbl, Lang),
            xar_np_list(al_cdr(Xs), Env, Ftbl, Lang, al_cons(E, AccE), al_cons(K, AccK))
    end.

%% Rewrite call arguments for a callee whose parameters have numeric kinds (Rust `num` slots).
% local
% -spec xar_np_call_args(any(), any(), any(), string(), any()) -> any().
xar_np_call_args(Es, Ks, Pks, Lang, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false -> xar_np_call_args(
            al_cdr(Es),
            al_cdr(Ks),
            case (is_list(Pks) andalso Pks =/= []) of
                true -> al_cdr(Pks);
                false -> nil
            end,
            Lang,
            al_cons(case ((is_list(Pks) andalso Pks =/= []) andalso (al_car(Pks) =:= num)) of
                true -> xar_np_num_arg(al_car(Es), al_car(Ks), Lang);
                false -> al_car(Es)
            end, Acc)
        )
    end.

%% Rewrite `let`/`let*`/`par-let` bindings, threading numeric kinds into the body environment.
% local
% -spec xar_np_bindings(any(), any(), any(), any(), string(), boolean(), any()) -> any().
xar_np_bindings(Bs, Env0, Env, Ftbl, Lang, Seq, Acc) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> {values, lists:reverse(Acc), Env};
        false ->
            B = al_car(Bs),
            case (not ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)))) of
                true -> xar_np_bindings(al_cdr(Bs), Env0, Env, Ftbl, Lang, Seq, al_cons(B, Acc));
                false ->
                    Lhs = al_car(B),
                    Typed = ((is_list(Lhs) andalso Lhs =/= []) andalso is_atom(al_car(Lhs)) andalso al_pairp(al_cdr(Lhs))),
                    Nm = case al_truthy(Typed) of
                        true -> string:lowercase(al_str(al_car(Lhs)));
                        false -> case is_atom(Lhs) of
                            true -> string:lowercase(al_str(Lhs));
                            false -> ""
                        end
                    end,
                    Dk = case al_truthy(Typed) of
                        true -> xar_num_kind_of_type(al_car(al_cdr(Lhs)));
                        false -> nil
                    end,
                    {values, Ie, Ik} = xar_np_expr(
                        al_car(al_cdr(B)),
                        case al_truthy(Seq) of
                            true -> Env;
                            false -> Env0
                        end,
                        Ftbl,
                        Lang
                    ),
                    K = case al_truthy(Typed) of
                        true -> Dk;
                        false -> Ik
                    end,
                    Ie2 = case (Dk =:= num) of
                        true -> xar_np_num_arg(Ie, Ik, Lang);
                        false -> Ie
                    end,
                    Env2 = case (Nm =:= "") of
                        true -> Env;
                        false -> case (K =:= nil orelse K =:= []) of
                            true -> maps:remove(Nm, Env);
                            false -> al_put(Env, Nm, K)
                        end
                    end,
                    xar_np_bindings(
                        al_cdr(Bs),
                        Env0,
                        Env2,
                        Ftbl,
                        Lang,
                        Seq,
                        al_cons([Lhs | al_cons(Ie2, al_cdr(al_cdr(B)))], Acc)
                    )
            end
    end.

%% Rewrite one expression, returning `(values expr kind)`: arithmetic touching a `num` operand calls
%% the checked `al-num-*` helpers in every non-JS target, arithmetic touching an `int` operand calls the
%% checked `al-int-*` helpers in the fixed-width targets (Rust, Go, C++20), and Rust `num` slots get
%% explicit conversions. JavaScript and TypeScript need none: BigInt and Number already behave so.
% -spec xar_np_expr(any(), any(), any(), string()) -> any().
xar_np_expr(E, Env, Ftbl, Lang) ->
    case (is_atom(E) andalso (not (E =:= nil orelse E =:= [])) andalso (not (E =:= true))) of
        true -> {values, E, al_map_get_or(Env, string:lowercase(al_str(E)), nil)};
        false -> case (not (is_list(E) andalso E =/= [])) of
            true -> {values, E, nil};
            false -> case (not is_atom(al_car(E))) of
                true -> {values, Es, _Ks} = xar_np_list(E, Env, Ftbl, Lang, nil, nil),
                {values, Es, nil};
                false -> Hn = string:lowercase(al_str(al_car(E))),
                case al_truthy(xar_str_eq2(Hn, "quote", "quasiquote")) of
                    true -> {values, E, nil};
                    false -> case (((Hn =:= "+") orelse (Hn =:= "-") orelse (Hn =:= "*")) andalso
                        al_pairp(al_cdr(E)) andalso
                        al_truthy(xar_proper_list_p(E))) of
                        true -> {values, Es_1, Ks} = xar_np_list(al_cdr(E), Env, Ftbl, Lang, nil, nil),
                        HasNum = xar_str_in_list_p(
                            "num",
                            xar_map_list(
                                Ks,
                                fun(K) -> case (K =:= nil orelse K =:= []) of
                                        true -> "";
                                        false -> al_str(K)
                                    end end
                            )
                        ),
                        HasInt = xar_str_in_list_p(
                            "int",
                            xar_map_list(
                                Ks,
                                fun(K_1) -> case (K_1 =:= nil orelse K_1 =:= []) of
                                        true -> "";
                                        false -> al_str(K_1)
                                    end end
                            )
                        ),
                        Fixed = xar_str_eq2(Lang, "rust", "go"),
                        IntOk = case Fixed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (Lang =:= "cpp") end,
                        Args = case ((Hn =:= "-") andalso al_null(al_cdr(Es_1))) of
                            true -> al_cons(0, Es_1);
                            false -> Es_1
                        end,
                        case al_truthy(HasNum) of
                            true -> {values, xar_np_fold(xar_np_op_sym("num", Hn), Args), num};
                            false -> case (al_truthy(HasInt) andalso al_truthy(IntOk)) of
                                true -> {values, xar_np_fold(xar_np_op_sym("int", Hn), Args), int};
                                false -> case al_truthy(HasInt) of
                                    true -> {values, al_cons(al_car(E), Es_1), int};
                                    false -> {values, al_cons(al_car(E), Es_1), nil}
                                end
                            end
                        end;
                        false -> case ((Lang =:= "go") andalso
                            (al_truthy(xar_str_eq2(Hn, "<", ">")) orelse al_truthy(xar_str_eq2(Hn, "<=", ">="))) andalso
                            al_pairp(al_cdr(E)) andalso
                            al_pairp(al_cdr(al_cdr(E))) andalso
                            al_null(al_cdr(al_cdr(al_cdr(E))))) of
                            true -> {values, Es_2, Ks_1} = xar_np_list(al_cdr(E), Env, Ftbl, Lang, nil, nil),
                            case ((al_car(Ks_1) =:= num) orelse (al_car(al_cdr(Ks_1)) =:= num)) of
                                true ->
                                    {values, al_cons(al_sym(("al-num-" ++ case (Hn =:= "<") of
    true -> "lt";
    false -> case (Hn =:= ">") of
        true -> "gt";
        false -> case (Hn =:= "<=") of
            true -> "le";
            false -> "ge"
        end
    end
end)), Es_2), nil};
                                false -> {values, al_cons(al_car(E), Es_2), nil}
                            end;
                            false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
                                al_pairp(al_cdr(E)) andalso
                                al_truthy(xar_proper_list_p(al_car(al_cdr(E))))) of
                                true -> {values, Bs, Env2} = xar_np_bindings(al_car(al_cdr(E)), Env, Env, Ftbl, Lang, (Hn =:= "let*"), nil),
                                {values, Body, Ks_2} = xar_np_list(al_cdr(al_cdr(E)), Env2, Ftbl, Lang, nil, nil),
                                {values, [al_car(E) | al_cons(Bs, Body)], case (Ks_2 =:= nil orelse Ks_2 =:= []) of
    true -> nil;
    false -> xar_list_last(Ks_2)
end};
                                false -> case ((Hn =:= "lambda") andalso al_pairp(al_cdr(E))) of
                                    true -> {values, Body_1, _Ks_1} = xar_np_list(al_cdr(al_cdr(E)), xar_np_bind_params(al_car(al_cdr(E)), Env), Ftbl, Lang, nil, nil),
                                    {values, [al_car(E) | al_cons(al_car(al_cdr(E)), Body_1)], nil};
                                    false -> case al_truthy(xar_np_def_p(E)) of
                                        true -> {values, xar_np_def(E, Env, Ftbl, Lang), nil};
                                        false -> case ((Hn =:= "if") andalso al_pairp(al_cdr(E))) of
                                            true -> {values, Es_3, Ks_3} = xar_np_list(al_cdr(E), Env, Ftbl, Lang, nil, nil),
                                            {values, al_cons(al_car(E), Es_3), case al_pairp(al_cdr(Ks_3)) of
    true ->
        case al_car(al_cdr(Ks_3)) of
            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
            _ ->
                case al_pairp(al_cdr(al_cdr(Ks_3))) of
                    true -> al_car(al_cdr(al_cdr(Ks_3)));
                    false -> nil
                end
        end;
    false -> nil
end};
                                            false -> case (Hn =:= "progn") of
                                                true -> {values, Es_4, Ks_4} = xar_np_list(al_cdr(E), Env, Ftbl, Lang, nil, nil),
                                                {values, al_cons(al_car(E), Es_4), case (Ks_4 =:= nil orelse Ks_4 =:= []) of
    true -> nil;
    false -> xar_list_last(Ks_4)
end};
                                                false -> case maps:is_key(Hn, Ftbl) of
                                                    true -> {values, Es_5, Ks_5} = xar_np_list(al_cdr(E), Env, Ftbl, Lang, nil, nil),
                                                    Sig = maps:get(Hn, Ftbl, nil),
                                                    {values, al_cons(al_car(E), xar_np_call_args(Es_5, Ks_5, al_at(Sig, 1), Lang, nil)), al_at(Sig, 0)};
                                                    false -> case al_truthy(xar_proper_list_p(E)) of
                                                        true -> {values, Es_6, _Ks_2} = xar_np_list(al_cdr(E), Env, Ftbl, Lang, nil, nil),
                                                        {values, al_cons(al_car(E), Es_6), nil};
                                                        false -> {values, E, nil}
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

%% Rewrite one definition's body under its typed parameters, converting a Rust `num` function's
%% non-`num` tail value with `al-num-from`.
% -spec xar_np_def(any(), any(), any(), string()) -> any().
xar_np_def(F, Env, Ftbl, Lang) ->
    Params = al_car(al_cdr(al_cdr(F))),
    Rest = al_cdr(al_cdr(al_cdr(F))),
    HasRet = case (is_list(Rest) andalso Rest =/= []) of
        true ->
            case is_atom(al_car(Rest)) of
                true ->
                    case al_truthy(xar_str_eq2(al_str(al_car(Rest)), "->", "|->|")) of
                        true ->
                            al_pairp(al_cdr(Rest));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Rk = case al_truthy(HasRet) of
        true -> xar_num_kind_of_type(al_car(al_cdr(Rest)));
        false -> nil
    end,
    Pre = case al_truthy(HasRet) of
        true -> [al_car(Rest), al_car(al_cdr(Rest))];
        false -> nil
    end,
    Tail = case al_truthy(HasRet) of
        true -> al_cdr(al_cdr(Rest));
        false -> Rest
    end,
    Env2 = xar_np_bind_params(Params, Env),
    {values, Es, Ks} = xar_np_list(Tail, Env2, Ftbl, Lang, nil, nil),
    Es2 = case ((Rk =:= num) andalso
        (Lang =:= "rust") andalso
        (is_list(Es) andalso Es =/= []) andalso
        (not (xar_list_last(Ks) =:= num))) of
        true -> xar_append_fast(xar_np_butlast(Es, nil), [[al_sym("al-num-from"), xar_list_last(Es)]]);
        false -> Es
    end,
    [al_car(F) | [al_car(al_cdr(F)) | al_cons(Params, xar_append_fast(Pre, Es2))]].

%% All elements of a proper list except its last.
% local
xar_np_butlast(Xs, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> lists:reverse(Acc);
        false -> xar_np_butlast(al_cdr(Xs), al_cons(al_car(Xs), Acc))
    end.

%% Rewrite the definitions of one scope: top-level and module definitions, impl members and trait
%% default bodies.
% local
% -spec xar_np_forms(any(), any(), string()) -> any().
xar_np_forms(Forms, Ftbl, Lang) ->
    xar_map_list(
        Forms,
        fun(F) -> case al_truthy(xar_np_def_p(F)) of
                true -> xar_np_def(F, #{}, Ftbl, Lang);
                false -> case ((is_list(F) andalso F =/= []) andalso
                    is_atom(al_car(F)) andalso
                    al_truthy(xar_str_eq2(al_str(al_car(F)), "impl", "trait")) andalso
                    al_pairp(al_cdr(F)) andalso
                    al_truthy(xar_proper_list_p(al_cdr(al_cdr(F))))) of
                    true -> [al_car(F) | al_cons(al_car(al_cdr(F)), xar_map_list(
            al_cdr(al_cdr(F)),
            fun(D) -> case al_truthy(xar_np_def_p(D)) of
                    true -> xar_np_def(D, #{}, Ftbl, Lang);
                    false -> D
                end end
        ))];
                    false -> case ((is_list(F) andalso F =/= []) andalso
                        is_atom(al_car(F)) andalso
                        (al_str(al_car(F)) =:= "module") andalso
                        al_pairp(al_cdr(F)) andalso
                        al_truthy(xar_proper_list_p(al_cdr(al_cdr(F))))) of
                        true -> [al_car(F) | al_cons(al_car(al_cdr(F)), xar_np_forms(al_cdr(al_cdr(F)), Ftbl, Lang))];
                        false -> F
                    end
                end
            end end
    ).

%% Wave-T11 numeric pass: route arithmetic on `int` / `num` values through checked helpers so no
%% target silently wraps or mixes an exact integer with an f64 (only when the program uses them).
% -spec xar_t11_num_pass(any(), string()) -> any().
xar_t11_num_pass(Forms, Lang) ->
    case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
        true -> Forms;
        false ->
            {values, Ui, Un} = xar_num_type_uses(Forms),
            case (not (al_truthy(Ui) orelse al_truthy(Un))) of
                true -> Forms;
                false -> xar_np_forms(Forms, xar_np_ftbl(Forms, #{}), Lang)
            end
    end.

%% Stable reorder moving dispatch entries whose head label (read by `label-of`) is `num`/`number`
%% after all others, so the any-number impl never shadows an `int`, `i64` or `f64` impl.
xar_num_impls_last(Xs, LabelOf) ->
    xar_append_fast(
        xar_filter(Xs, fun(X) -> (not al_truthy(xar_str_eq2(LabelOf(X), "num", "number"))) end),
        xar_filter(Xs, fun(X_1) -> xar_str_eq2(LabelOf(X_1), "num", "number") end)
    ).

%% Prepare a program for one target: desugar default methods, route `int`/`num` arithmetic through
%% checked helpers, and return `(values forms info)`, where `info` maps `norms` (user names), `ui` /
%% `un` (whether `int` / `num` types appear) and `helpers` (checked helpers called) read off the AST.
% -spec xar_t11_prepare(any(), string()) -> any().
xar_t11_prepare(Forms, Lang) ->
    Norms = xar_user_norms(Forms),
    Pre = xar_t18b_prepare_pre(Forms, Lang),
    {values, Ui, Un} = xar_num_type_uses(Pre),
    Out = xar_t21_prepare_vecops(
        xar_t15_prepare(
            xar_t18b_prepare_dyn(xar_t11_num_pass(xar_t11_desugar(Pre, Lang), Lang), Lang),
            Lang
        ),
        Lang
    ),
    {values, Out, al_put(al_put(al_put(al_put(#{}, "norms", Norms), "ui", Ui), "un", Un), "helpers", xar_t11_helper_uses(Out, #{}))}.

%% Set of checked-helper stems (`int_add`, `num_from`, ...) called anywhere in the prepared forms,
%% read from call heads only, so a string or comment naming a helper never emits it.
% local
xar_t11_helper_uses(Todo, Acc) ->
    case (not (is_list(Todo) andalso Todo =/= [])) of
        true -> Acc;
        false -> case (not al_pairp(al_car(Todo))) of
            true -> xar_t11_helper_uses(al_cdr(Todo), Acc);
            false -> X = al_car(Todo),
            Hd = al_car(X),
            Acc2 = case (is_atom(Hd) andalso (not al_null(xar_t11_helper_op(al_str(Hd))))) of
                true -> al_put(Acc, xar_t11_helper_stem(al_str(Hd)), true);
                false -> Acc
            end,
            case (is_atom(Hd) andalso al_truthy(xar_str_eq2(al_str(Hd), "quote", "quasiquote"))) of
                true -> xar_t11_helper_uses(al_cdr(Todo), Acc2);
                false -> xar_t11_helper_uses(xar_append_fast(xar_strip_nonlist0(X), al_cdr(Todo)), Acc2)
            end
        end
    end.

%% Helper stem of a checked helper symbol (`al-int-add` -> `int_add`).
% local
% -spec xar_t11_helper_stem(string()) -> string().
xar_t11_helper_stem(Nm) ->
    Rest = al_sub(Nm, 3, al_len(Nm)),
    D = string_find(Rest, "-", 0),
    (al_sub(Rest, 0, D) ++ "_" ++ al_sub(Rest, al_wrap((D + 1)), al_len(Rest))).

%% Record the user-name set, the AST facts and the collision-free numeric type names of one target.
% -spec xar_t11_stbl(any(), any(), string()) -> any().
xar_t11_stbl(Stbl, Info, Lang) ->
    Norms = maps:get("norms", Info, nil),
    S0 = al_put(al_put(al_put(al_put(case (Stbl =:= nil orelse Stbl =:= []) of
    true -> #{};
    false -> Stbl
end, "__user_norms", Norms), "__t11_uses_int", maps:get("ui", Info, nil)), "__t11_uses_num", maps:get("un", Info, nil)), "__t11_helpers", maps:get("helpers", Info, nil)),
    IntBase = case (Lang =:= "rust") of
        true -> "AlienInt";
        false -> "AlInt"
    end,
    al_put(al_put(S0, "__t11_int_name", xar_fresh_name(IntBase, Norms)), "__t11_num_name", xar_fresh_name("AlienNum", Norms)).

%% Collision-free spelling of a synthesized top-level name in the target (`OrdDefaults`, `Ord_i64`).
% -spec xar_t11_fresh(string(), any()) -> string().
xar_t11_fresh(Base, Stbl) ->
    xar_fresh_name(
        Base,
        case (Stbl =:= nil orelse Stbl =:= []) of
            true -> nil;
            false -> maps:get("__user_norms", Stbl, nil)
        end
    ).

%% Rendered name of the exact-integer type alias in Rust, Go and C++20.
% -spec xar_t11_int_name(any(), string()) -> string().
xar_t11_int_name(Stbl, Lang) ->
    al_map_get_or(case (Stbl =:= nil orelse Stbl =:= []) of
    true -> #{};
    false -> Stbl
end, "__t11_int_name", case (Lang =:= "rust") of
    true -> "AlienInt";
    false -> "AlInt"
end).

%% Rendered name of the Rust any-number type.
% -spec xar_t11_num_name(any()) -> string().
xar_t11_num_name(Stbl) ->
    al_map_get_or(case (Stbl =:= nil orelse Stbl =:= []) of
    true -> #{};
    false -> Stbl
end, "__t11_num_name", "AlienNum").

%% Exact-numeric preamble of one target: the `int`/`num` type aliases the program's types use and the
%% checked helpers the prepared AST calls, each stating the target's limit so no answer is silently wrong.
% -spec xar_t11_num_prelude(string(), any()) -> string().
xar_t11_num_prelude(Lang, Stbl) ->
    Used = al_map_get_or(case (Stbl =:= nil orelse Stbl =:= []) of
    true -> #{};
    false -> Stbl
end, "__t11_helpers", #{}),
    AnyNum = (maps:is_key("num_add", Used) orelse
        maps:is_key("num_sub", Used) orelse
        maps:is_key("num_mul", Used) orelse
        maps:is_key("num_from", Used) orelse
        maps:is_key("num_lt", Used) orelse
        maps:is_key("num_gt", Used) orelse
        maps:is_key("num_le", Used) orelse
        maps:is_key("num_ge", Used)),
    AnyInt = (maps:is_key("int_add", Used) orelse
        maps:is_key("int_sub", Used) orelse
        maps:is_key("int_mul", Used)),
    Ui = case AnyInt of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case AnyNum of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (not (Stbl =:= nil orelse Stbl =:= [])) of
                        true ->
                            maps:get("__t11_uses_int", Stbl, nil);
                        false -> nil
                    end
            end
    end,
    Un = case AnyNum of
        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
        _ ->
            case (not (Stbl =:= nil orelse Stbl =:= [])) of
                true ->
                    maps:get("__t11_uses_num", Stbl, nil);
                false -> nil
            end
    end,
    case (Lang =:= "rust") of
        true -> xar_t11_rust_prelude(Stbl, Ui, Un, AnyInt, AnyNum);
        false -> case (Lang =:= "cpp") of
            true -> xar_t11_cpp_prelude(Stbl, Ui, AnyInt, AnyNum);
            false -> case (Lang =:= "go") of
                true -> xar_t11_go_prelude(Stbl, Ui, AnyInt, AnyNum, Used);
                false -> case (Lang =:= "py") of
                    true -> case al_truthy(AnyNum) of
                        true -> xar_t11_py_num_helpers();
                        false -> ""
                    end;
                    false -> ""
                end
            end
        end
    end.

%% Rust `int`/`num` aliases and checked helpers: `int` is `i128`, `num` an enum of exact integer or f64.
% local
% -spec xar_t11_rust_prelude(any(), any(), any(), any(), any()) -> string().
xar_t11_rust_prelude(Stbl, Ui, Un, AnyInt, AnyNum) ->
    Iname = xar_t11_int_name(Stbl, "rust"),
    Nname = xar_t11_num_name(Stbl),
    (case (al_truthy(Ui) orelse al_truthy(Un)) of
    true -> ("// Alien `int` is an exact integer; this Rust view spells it i128 (" ++ Iname ++ "): int arithmetic is checked and\n" ++ "// panics past the i128 range, and an integer literal outside it is a compile error.\n" ++ "pub type " ++ Iname ++ " = i128;\n");
    false -> ""
end ++ case (al_truthy(AnyInt) orelse al_truthy(AnyNum) orelse al_truthy(Un)) of
    true -> (xar_t11_rust_int_fn("add", "checked_add", Iname) ++ xar_t11_rust_int_fn("sub", "checked_sub", Iname) ++ xar_t11_rust_int_fn("mul", "checked_mul", Iname));
    false -> ""
end ++ case al_truthy(Un) of
    true -> ("// Alien `num` is any number: an exact integer or an f64; mixing the two in arithmetic or a comparison panics,\n" ++ "// as Alien raises a type error.\n" ++ "#[derive(Debug, Clone, Copy, PartialEq)]\n" ++ "pub enum " ++ Nname ++ " {\n    Int(" ++ Iname ++ "),\n    F64(f64),\n}\n" ++ xar_t11_rust_from(Nname, "i32", ("Int(x as " ++ Iname ++ ")")) ++ xar_t11_rust_from(Nname, "i64", ("Int(x as " ++ Iname ++ ")")) ++ xar_t11_rust_from(Nname, "i128", "Int(x)") ++ xar_t11_rust_from(Nname, "f64", "F64(x)") ++ "impl PartialOrd for " ++ Nname ++ " {\n" ++ "    fn partial_cmp(&self, o: &Self) -> Option<std::cmp::Ordering> {\n" ++ "        match (self, o) {\n" ++ "            (" ++ Nname ++ "::Int(a), " ++ Nname ++ "::Int(b)) => a.partial_cmp(b),\n" ++ "            (" ++ Nname ++ "::F64(a), " ++ Nname ++ "::F64(b)) => a.partial_cmp(b),\n" ++ "            _ => panic!(\"Alien num comparison: cannot mix int and f64\"),\n" ++ "        }\n    }\n}\n" ++ "impl std::fmt::Display for " ++ Nname ++ " {\n" ++ "    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {\n" ++ "        match self {\n            " ++ Nname ++ "::Int(v) => write!(f, \"{}\", v),\n            " ++ Nname ++ "::F64(v) => write!(f, \"{:?}\", v),\n        }\n    }\n}\n" ++ "pub fn al_num_from<T: Into<" ++ Nname ++ ">>(x: T) -> " ++ Nname ++ " {\n    x.into()\n}\n" ++ "pub fn al_num_arith(a: " ++ Nname ++ ", b: " ++ Nname ++ ", op: char) -> " ++ Nname ++ " {\n" ++ "    match (a, b) {\n" ++ "        (" ++ Nname ++ "::Int(x), " ++ Nname ++ "::Int(y)) => " ++ Nname ++ "::Int(match op { '+' => al_int_add(x, y), '-' => al_int_sub(x, y), _ => al_int_mul(x, y) }),\n" ++ "        (" ++ Nname ++ "::F64(x), " ++ Nname ++ "::F64(y)) => " ++ Nname ++ "::F64(match op { '+' => x + y, '-' => x - y, _ => x * y }),\n" ++ "        _ => panic!(\"Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)\"),\n" ++ "    }\n}\n" ++ xar_t11_rust_num_fn("add", "+", "Add", Nname) ++ xar_t11_rust_num_fn("sub", "-", "Sub", Nname) ++ xar_t11_rust_num_fn("mul", "*", "Mul", Nname));
    false -> ""
end ++ case (al_truthy(Ui) orelse al_truthy(Un)) of
    true -> "\n";
    false -> ""
end).

%% One checked Rust `int` helper.
% local
% -spec xar_t11_rust_int_fn(string(), string(), string()) -> string().
xar_t11_rust_int_fn(Op, Chk, Iname) ->
    ("pub fn al_int_" ++ Op ++ "(a: impl Into<" ++ Iname ++ ">, b: impl Into<" ++ Iname ++ ">) -> " ++ Iname ++ " {\n" ++ "    a.into()." ++ Chk ++ "(b.into()).expect(\"Alien int overflow: exceeds the Rust view's i128 range\")\n}\n").

%% One `From` conversion into the Rust `num` enum.
% local
% -spec xar_t11_rust_from(string(), string(), string()) -> string().
xar_t11_rust_from(Nname, Src, A) ->
    ("impl From<" ++ Src ++ "> for " ++ Nname ++ " {\n    fn from(x: " ++ Src ++ ") -> Self {\n        " ++ Nname ++ "::" ++ A ++ "\n    }\n}\n").

%% One Rust `num` helper plus its operator impl.
% local
% -spec xar_t11_rust_num_fn(string(), string(), string(), string()) -> string().
xar_t11_rust_num_fn(Op, SymOp, Tr, Nname) ->
    ("pub fn al_num_" ++ Op ++ "(a: impl Into<" ++ Nname ++ ">, b: impl Into<" ++ Nname ++ ">) -> " ++ Nname ++ " {\n" ++ "    al_num_arith(a.into(), b.into(), '" ++ SymOp ++ "')\n}\n" ++ "impl std::ops::" ++ Tr ++ " for " ++ Nname ++ " {\n    type Output = " ++ Nname ++ ";\n" ++ "    fn " ++ Op ++ "(self, o: " ++ Nname ++ ") -> " ++ Nname ++ " {\n        al_num_arith(self, o, '" ++ SymOp ++ "')\n    }\n}\n").

%% C++20 `int` alias and checked helpers: `int` is a 64-bit `AlInt`, `num` an `AlVal`.
% local
% -spec xar_t11_cpp_prelude(any(), any(), any(), any()) -> string().
xar_t11_cpp_prelude(Stbl, Ui, AnyInt, AnyNum) ->
    Iname = xar_t11_int_name(Stbl, "cpp"),
    (case al_truthy(Ui) of
    true -> ("// Alien `int` is an exact integer; this C++20 view spells it as 64-bit " ++ Iname ++ ": int arithmetic is checked and\n" ++ "// throws std::overflow_error past the int64_t range, as does evaluating an integer literal beyond it.\n" ++ "using " ++ Iname ++ " = int64_t;\n");
    false -> ""
end ++ case (al_truthy(AnyInt) orelse al_truthy(AnyNum)) of
    true -> (xar_t11_cpp_int_fn("add", Iname) ++ xar_t11_cpp_int_fn("sub", Iname) ++ xar_t11_cpp_int_fn("mul", Iname));
    false -> ""
end ++ case al_truthy(AnyNum) of
    true -> ("// Alien `num` (any number) is an AlVal holding an int64_t or a double; mixing the two in arithmetic\n" ++ "// throws std::domain_error, as Alien raises a type error.\n" ++ "[[nodiscard]] inline AlVal al_num_arith(const AlVal& a, const AlVal& b, char op) {\n" ++ "  if (a.is_int() && b.is_int()) return AlVal(op == '+' ? al_int_add(a.iv, b.iv) : op == '-' ? al_int_sub(a.iv, b.iv) : al_int_mul(a.iv, b.iv));\n" ++ "  if (a.is_f64() && b.is_f64()) return AlVal(op == '+' ? a.fv + b.fv : op == '-' ? a.fv - b.fv : a.fv * b.fv);\n" ++ "  throw std::domain_error(\"Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)\");\n" ++ "}\n" ++ "[[nodiscard]] inline AlVal al_num_add(const AlVal& a, const AlVal& b) { return al_num_arith(a, b, '+'); }\n" ++ "[[nodiscard]] inline AlVal al_num_sub(const AlVal& a, const AlVal& b) { return al_num_arith(a, b, '-'); }\n" ++ "[[nodiscard]] inline AlVal al_num_mul(const AlVal& a, const AlVal& b) { return al_num_arith(a, b, '*'); }\n");
    false -> ""
end ++ case al_truthy(Ui) of
    true -> "\n";
    false -> ""
end).

%% One checked C++20 `int` helper.
% local
% -spec xar_t11_cpp_int_fn(string(), string()) -> string().
xar_t11_cpp_int_fn(Op, Iname) ->
    ("[[nodiscard]] inline " ++ Iname ++ " al_int_" ++ Op ++ "(" ++ Iname ++ " a, " ++ Iname ++ " b) {\n" ++ "  " ++ Iname ++ " r;\n" ++ "  if (__builtin_" ++ Op ++ "_overflow(a, b, &r)) throw std::overflow_error(\"Alien int overflow: exceeds the C++20 view's 64-bit range\");\n" ++ "  return r;\n}\n").

%% Go `int` alias and checked helpers: `int` is a 64-bit `AlInt`, `num` an `any`.
% local
% -spec xar_t11_go_prelude(any(), any(), any(), any(), any()) -> string().
xar_t11_go_prelude(Stbl, Ui, AnyInt, AnyNum, Used) ->
    Iname = xar_t11_int_name(Stbl, "go"),
    (case al_truthy(Ui) of
    true -> ("// Alien `int` is an exact integer; this Go view spells it as 64-bit " ++ Iname ++ ": int arithmetic is checked and\n" ++ "// panics past the int64 range, and an integer literal beyond it is a compile error.\n" ++ "type " ++ Iname ++ " = int64\n\n");
    false -> ""
end ++ case (al_truthy(AnyInt) orelse al_truthy(AnyNum)) of
    true -> ("func alIntAdd(a, b " ++ Iname ++ ") " ++ Iname ++ " {\n\tr := a + b\n\tif (b > 0 && r < a) || (b < 0 && r > a) {\n\t\tpanic(\"Alien int overflow: exceeds the Go view's 64-bit range\")\n\t}\n\treturn r\n}\n\n" ++ "func alIntSub(a, b " ++ Iname ++ ") " ++ Iname ++ " {\n\tr := a - b\n\tif (b < 0 && r < a) || (b > 0 && r > a) {\n\t\tpanic(\"Alien int overflow: exceeds the Go view's 64-bit range\")\n\t}\n\treturn r\n}\n\n" ++ "func alIntMul(a, b " ++ Iname ++ ") " ++ Iname ++ " {\n\tif a == 0 || b == 0 {\n\t\treturn 0\n\t}\n\tr := a * b\n" ++ "\tif r/b != a || (a == -1 && b == -1<<63) || (b == -1 && a == -1<<63) {\n\t\tpanic(\"Alien int overflow: exceeds the Go view's 64-bit range\")\n\t}\n\treturn r\n}\n\n");
    false -> ""
end ++ case al_truthy(AnyNum) of
    true -> ("// Alien `num` (any number) is an any holding an int64 or a float64; mixing the two panics, as Alien raises a type error.\n" ++ "func alNumInt(x any) (" ++ Iname ++ ", bool) {\n\tswitch v := x.(type) {\n\tcase int64:\n\t\treturn v, true\n\tcase int:\n\t\treturn " ++ Iname ++ "(v), true\n\t}\n\treturn 0, false\n}\n\n" ++ "func alNumArith(a, b any, op byte) any {\n\tai, aok := alNumInt(a)\n\tbi, bok := alNumInt(b)\n\tif aok && bok {\n\t\tswitch op {\n\t\tcase '+':\n\t\t\treturn alIntAdd(ai, bi)\n\t\tcase '-':\n\t\t\treturn alIntSub(ai, bi)\n\t\t}\n\t\treturn alIntMul(ai, bi)\n\t}\n" ++ "\taf, afok := a.(float64)\n\tbf, bfok := b.(float64)\n\tif afok && bfok {\n\t\tswitch op {\n\t\tcase '+':\n\t\t\treturn af + bf\n\t\tcase '-':\n\t\t\treturn af - bf\n\t\t}\n\t\treturn af * bf\n\t}\n" ++ "\tpanic(\"Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)\")\n}\n\n" ++ "func alNumAdd(a, b any) any { return alNumArith(a, b, '+') }\n\n" ++ "func alNumSub(a, b any) any { return alNumArith(a, b, '-') }\n\n" ++ "func alNumMul(a, b any) any { return alNumArith(a, b, '*') }\n\n");
    false -> ""
end ++ case (maps:is_key("num_lt", Used) orelse
    maps:is_key("num_gt", Used) orelse
    maps:is_key("num_le", Used) orelse
    maps:is_key("num_ge", Used)) of
    true -> ("func alNumCmp(a, b any) int {\n\tai, aok := alNumInt(a)\n\tbi, bok := alNumInt(b)\n\tif aok && bok {\n\t\tif ai < bi {\n\t\t\treturn -1\n\t\t} else if ai > bi {\n\t\t\treturn 1\n\t\t}\n\t\treturn 0\n\t}\n" ++ "\taf, afok := a.(float64)\n\tbf, bfok := b.(float64)\n\tif afok && bfok {\n\t\tif af < bf {\n\t\t\treturn -1\n\t\t} else if af > bf {\n\t\t\treturn 1\n\t\t}\n\t\treturn 0\n\t}\n" ++ "\tpanic(\"Alien num comparison: cannot mix int and f64\")\n}\n\n" ++ "func alNumLt(a, b any) bool { return alNumCmp(a, b) < 0 }\n\n" ++ "func alNumGt(a, b any) bool { return alNumCmp(a, b) > 0 }\n\n" ++ "func alNumLe(a, b any) bool { return alNumCmp(a, b) <= 0 }\n\n" ++ "func alNumGe(a, b any) bool { return alNumCmp(a, b) >= 0 }\n\n");
    false -> ""
end).

%% Python checked `num` helpers: mixing an int with a float raises TypeError, as Alien does.
% local
% -spec xar_t11_py_num_helpers() -> string().
xar_t11_py_num_helpers() ->
    ("def _al_num_chk(a, b):  # Alien `num`: an exact int or a float; mixing the two is a type error as in Alien\n" ++ "    if isinstance(a, bool) or isinstance(b, bool) or (type(a) is float) != (type(b) is float):\n" ++ "        raise TypeError(\"Alien num arithmetic: cannot mix int and f64\")\n" ++ "def al_num_add(a, b): _al_num_chk(a, b); return a + b\n" ++ "def al_num_sub(a, b): _al_num_chk(a, b); return a - b\n" ++ "def al_num_mul(a, b): _al_num_chk(a, b); return a * b\n").

%% Erlang checked `num` helpers appended after the module's functions when the prepared AST calls them.
% -spec xar_t11_erl_num_helpers(any()) -> string().
xar_t11_erl_num_helpers(Info) ->
    case (not al_truthy(begin
        H = maps:get("helpers", Info, nil),
        (maps:is_key("num_add", H) orelse maps:is_key("num_sub", H) orelse maps:is_key("num_mul", H))
    end)) of
        true -> "";
        false -> ("%% Alien `num`: an exact integer or a float; mixing the two is a type error as in Alien\n" ++ "al_num_add(A, B) when is_integer(A), is_integer(B); is_float(A), is_float(B) -> A + B;\n" ++ "al_num_add(A, B) -> erlang:error({badarith, {cannot_mix_int_and_f64, A, B}}).\n\n" ++ "al_num_sub(A, B) when is_integer(A), is_integer(B); is_float(A), is_float(B) -> A - B;\n" ++ "al_num_sub(A, B) -> erlang:error({badarith, {cannot_mix_int_and_f64, A, B}}).\n\n" ++ "al_num_mul(A, B) when is_integer(A), is_integer(B); is_float(A), is_float(B) -> A * B;\n" ++ "al_num_mul(A, B) -> erlang:error({badarith, {cannot_mix_int_and_f64, A, B}}).\n\n")
    end.

%% Parameter list, return marker and return type of a definition, the pieces a generated forwarder or
%% interface method reuses verbatim.
xar_def_sig_parts(D) ->
    Params = xar_strip_rest_marker(al_car(al_cdr(al_cdr(D))), nil),
    Rest = al_cdr(al_cdr(al_cdr(D))),
    {values, HasRet, RawRet, _Hc, _Cs, _Rq, _En, _Dc, _Body} = xar_split_defun_parts_ev(Rest, nil),
    {values, Params, HasRet, RawRet}.

%% Recognize a `!`-prefixed symbol in a type-argument position (a static capability `!io`, a declared
%% `!e` effect variable, or a `!Type` uniqueness sigil), which is the only shape an effect argument takes.
% -spec xar_bang_sym_p(any()) -> boolean().
xar_bang_sym_p(X) ->
    case is_atom(X) of
        true ->
            begin
                S = al_str(X),
                ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33))
            end;
        false -> nil
    end.

%% Lowercased name of a `!`-prefixed symbol with the sigil removed (`!fs-ro` -> `fs-ro`).
% -spec xar_bang_sym_name(any()) -> string().
xar_bang_sym_name(X) ->
    S = al_str(X),
    string:lowercase(al_sub(S, 1, al_len(S))).

%% Recognize a static capability argument (`!io`, `!fs-ro`, ...) applied to an effect-parameterized type.
% -spec xar_cap_type_arg_p(any()) -> boolean().
xar_cap_type_arg_p(X) ->
    case al_truthy(xar_bang_sym_p(X)) of
        true ->
            xar_cap_name_valid_p(xar_bang_sym_name(X));
        false -> nil
    end.

%% Recognize an effect argument filling a slot the applied header does not resolve: when the type constructor is
%% imported or otherwise unknown, a `!`-symbol naming one of the enclosing function's declared effect variables is
%% an effect argument, never a value type (a `!Node` uniqueness sigil names no effect variable and stays a value).
% -spec xar_evset_eff_arg_p(any(), any(), any()) -> boolean().
xar_evset_eff_arg_p(A, Tp, Evset) ->
    case (Tp =:= "") of
        true ->
            case (not (Evset =:= nil orelse Evset =:= [])) of
                true ->
                    case al_truthy(xar_bang_sym_p(A)) of
                        true ->
                            maps:is_key(string:lowercase(al_str(A)), Evset);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Recognize built-in Alien type constructors whose arguments must never be stripped as user effect arguments.
% -spec xar_builtin_type_ctor_p(string()) -> boolean().
xar_builtin_type_ctor_p(Hn) ->
    case (Hn =:= "?") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Hn =:= "or") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Hn =:= "tuple") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Hn =:= "values") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Hn =:= "future") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (Hn =:= "pid") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (Hn =:= "list") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (Hn =:= "vec") of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (Hn =:= "pvec") of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (Hn =:= "map") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (Hn =:= "pair") of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case (Hn =:= "fn") of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case (Hn =:= "function") of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case (Hn =:= "struct") of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    xar_prim_vec_head_p(Hn)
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

%% Recognize one erased effect argument of a type application: a capability (`!io`), a capability set
%% (`(!io !fs)`), the pure spec `()` (on declared effect slots or unresolved constructors), any `!`-symbol
%% filling a declared `!e` slot of the applied header, or a declared effect variable applied to an unresolved constructor.
% -spec xar_eff_type_arg_p(any(), any(), any()) -> boolean().
xar_eff_type_arg_p(A, Tp, Evset) ->
    TpEff = case is_list(Tp) of true -> xar_eff_var_str_p(Tp); false -> nil end,
    case al_truthy(xar_bang_sym_p(A)) of
        true -> case xar_cap_type_arg_p(A) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case TpEff of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        xar_evset_eff_arg_p(A, Tp, Evset)
                end
        end;
        false -> case (A =:= nil orelse A =:= []) of
            true -> case TpEff of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> (Tp =:= "") end;
            false -> case ((is_list(A) andalso A =/= []) andalso
                al_truthy(xar_proper_list_p(A)) andalso
                al_truthy(xar_all_p(A, fun xar_eff_sym_valid_p/1))) of
                true -> true;
                false -> nil
            end
        end
    end.

%% Walk a type application's arguments against the applied declaration's header parameters in
%% lockstep, dropping every argument that fills an `!e` effect slot (or names a capability directly).
xar_strip_eff_args_loop(Args, Tps, Evset, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Args),
            Tp = case (is_list(Tps) andalso Tps =/= []) of
                true -> al_car(Tps);
                false -> ""
            end,
            RemTps = case (is_list(Tps) andalso Tps =/= []) of
                true -> al_cdr(Tps);
                false -> nil
            end,
            case al_truthy(xar_eff_type_arg_p(A, Tp, Evset)) of
                true -> xar_strip_eff_args_loop(al_cdr(Args), RemTps, Evset, Acc);
                false -> xar_strip_eff_args_loop(al_cdr(Args), RemTps, Evset, al_cons(A, Acc))
            end
    end.

%% Cheap guard: could any argument be an effect spec at all (so the applied header is resolved only
%% for the rare effect-parameterized application)?
% -spec xar_any_eff_shaped_arg_p(any()) -> boolean().
xar_any_eff_shaped_arg_p(Args) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> nil;
        false -> case (al_null(al_car(Args)) orelse
            al_truthy(xar_bang_sym_p(al_car(Args))) orelse
            (al_pairp(al_car(Args)) andalso
                al_truthy(xar_proper_list_p(al_car(Args))) andalso
                al_truthy(xar_all_p(al_car(Args), fun xar_eff_sym_valid_p/1)))) of
            true -> true;
            false -> xar_any_eff_shaped_arg_p(al_cdr(Args))
        end
    end.

%% Erase effect arguments from `(Router !io)` / `(Route str i64 !io)` / `(Router ())` so every target's
%% type parameter list carries value types only; built-in constructors, uniqueness sigils (`!vec`, `!Node`),
%% and the `compact` view are untouched.
xar_strip_eff_type_args(Args, Hn, Stbl, ModCtx) ->
    case (al_truthy(xar_builtin_type_ctor_p(Hn)) orelse (not al_truthy(xar_any_eff_shaped_arg_p(Args)))) of
        true -> Args;
        false -> xar_strip_eff_args_loop(Args, xar_resolve_type_tparams(Hn, Stbl, ModCtx), xar_cur_evset(Stbl), nil)
    end.

%% Literal natural-number length of a length-indexed vector annotation, or -1 when the argument is
%% missing, is not an integer literal, is negative, or exceeds i64 (`(vec T n)` with a symbolic `n`
%% stays unindexed).
% -spec xar_vec_len_lit(any()) -> integer().
xar_vec_len_lit(X) ->
    case (is_number(X) andalso (not is_float(X)) andalso (X >= 0) andalso (X =< 9223372036854775807)) of
        true -> X;
        false -> -1
    end.

%% Declared length of `(vec T N)` / `(pvec T N)`, or -1 for a plain one-argument vector annotation.
% -spec xar_vec_tail_len(any()) -> integer().
xar_vec_tail_len(Args) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_null(al_cdr(al_cdr(Args)))) of
        true -> xar_vec_len_lit(al_car(al_cdr(Args)));
        false -> -1
    end.

%% Declared length of a primitive `(f64-vec N)`-style annotation, or -1 when it carries no literal length.
% -spec xar_prim_vec_len(any()) -> integer().
xar_prim_vec_len(Args) ->
    case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
        true -> xar_vec_len_lit(al_car(Args));
        false -> -1
    end.

%% Recognize the five length-indexable primitive vector heads (`f64-vec`, `i64-vec`, `f32-vec`, `i32-vec`, `u8-vec`).
% -spec xar_prim_vec_head_p(string()) -> boolean().
xar_prim_vec_head_p(Nm) ->
    ((Nm =:= "f64-vec") orelse
        (Nm =:= "i64-vec") orelse
        (Nm =:= "f32-vec") orelse
        (Nm =:= "i32-vec") orelse
        (Nm =:= "u8-vec")).

%% `/* len=N */` provenance comment appended to targets whose type system cannot carry the length itself.
% -spec xar_len_cmt(integer()) -> string().
xar_len_cmt(N) ->
    (" /* len=" ++ al_str(N) ++ " */").

%% Element type of a primitive length-indexed vector in Python, JS/TS, or Rust (Rust uses it to build `[T; N]`).
% -spec xar_prim_vec_elem(string(), string()) -> string().
xar_prim_vec_elem(Nm, Lang) ->
    case (Nm =:= "f64-vec") of
        true -> xar_lang_case(Lang, "float", "number", "f64");
        false -> case (Nm =:= "f32-vec") of
            true -> xar_lang_case(Lang, "float", "number", "f32");
            false -> case (Nm =:= "i64-vec") of
                true -> xar_lang_case(Lang, "int", "bigint", "i64");
                false -> case (Nm =:= "i32-vec") of
                    true -> xar_lang_case(Lang, "int", "number", "i32");
                    false -> xar_lang_case(Lang, "int", "number", "u8")
                end
            end
        end
    end.

%% Go element type of a primitive length-indexed vector, used to build `[]T /* len=N */`.
% -spec xar_go_prim_vec_elem(string()) -> string().
xar_go_prim_vec_elem(Nm) ->
    case (Nm =:= "f64-vec") of
        true -> "float64";
        false -> case (Nm =:= "f32-vec") of
            true -> "float32";
            false -> case (Nm =:= "i64-vec") of
                true -> "int64";
                false -> case (Nm =:= "i32-vec") of
                    true -> "int32";
                    false -> "uint8"
                end
            end
        end
    end.

%% C++20 element type of a primitive length-indexed vector, used to build `std::vector<T> /* len=N */`.
% -spec xar_cpp_prim_vec_elem(string()) -> string().
xar_cpp_prim_vec_elem(Nm) ->
    case (Nm =:= "f64-vec") of
        true -> "double";
        false -> case (Nm =:= "f32-vec") of
            true -> "float";
            false -> case (Nm =:= "i64-vec") of
                true -> "int64_t";
                false -> case (Nm =:= "i32-vec") of
                    true -> "int32_t";
                    false -> "uint8_t"
                end
            end
        end
    end.

%% Erlang element type of a primitive length-indexed vector: Erlang lists carry no length, so
%% `(f64-vec N)` is the same `list(float())` its unindexed spelling renders as.
% -spec xar_erl_prim_vec_elem(string()) -> string().
xar_erl_prim_vec_elem(Nm) ->
    case ((Nm =:= "f64-vec") orelse (Nm =:= "f32-vec")) of
        true -> "float()";
        false -> "integer()"
    end.

%% Convert a declaration's generic type parameters (excluding `!`-prefixed effect variables) into collision-free target identifiers and a scoped lookup map.
xar_disambig_tparams(Tps, Kw, IsGo) ->
    {values, Vtps, _Evs} = xar_partition_tparams(Tps),
    case (Vtps =:= nil orelse Vtps =:= []) of
        true -> {values, nil, nil};
        false -> xar_disambig_tparams_loop(Vtps, Kw, IsGo, #{}, nil, #{})
    end.

%% Recognize Alien's built-in primitive and container type names (ignoring any leading `!` uniqueness
%% sigil).
xar_known_prim_type_p(Nm0) ->
    {values, _Ub, Nm} = xar_strip_bang(Nm0),
    ((Nm =:= "i64") orelse
        (Nm =:= "int") orelse
        (Nm =:= "fixnum") orelse
        (Nm =:= "num") orelse
        (Nm =:= "number") orelse
        (Nm =:= "f64") orelse
        (Nm =:= "float") orelse
        (Nm =:= "bool") orelse
        (Nm =:= "boolean") orelse
        (Nm =:= "str") orelse
        (Nm =:= "string") orelse
        (Nm =:= "sym") orelse
        (Nm =:= "symbol") orelse
        (Nm =:= "slice") orelse
        (Nm =:= "f64-vec") orelse
        (Nm =:= "i64-vec") orelse
        (Nm =:= "f32-vec") orelse
        (Nm =:= "i32-vec") orelse
        (Nm =:= "u8-vec") orelse
        (Nm =:= "vec") orelse
        (Nm =:= "vector") orelse
        (Nm =:= "pvec") orelse
        (Nm =:= "map") orelse
        (Nm =:= "pid") orelse
        (Nm =:= "any") orelse
        (Nm =:= "val") orelse
        (Nm =:= "list") orelse
        (Nm =:= "pair") orelse
        (Nm =:= "tuple") orelse
        (Nm =:= "future") orelse
        (Nm =:= "fn") orelse
        (Nm =:= "function") orelse
        (Nm =:= "values") orelse
        (Nm =:= "struct")).

%% Check whether a lowercased symbol was declared as a generic type parameter anywhere in the file.
xar_all_tparams_has_p(Nm, Stbl) ->
    case (not (Stbl =:= nil orelse Stbl =:= [])) of
        true ->
            begin
                Atp = maps:get("__all_tparams", Stbl, nil),
                ((not (Atp =:= nil orelse Atp =:= [])) andalso maps:is_key(Nm, Atp))
            end;
        false -> nil
    end.

%% Look up the declared type-parameter list for a generic type across qualified, module-local,
%% imported, and top-level scopes.
xar_resolve_type_tparams(Hn, Stbl, ModCtx) ->
    case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false ->
            Sl = xar_last_slash_loop(Hn, 0, al_len(Hn), -1),
            case ((Sl > 0) andalso (al_wrap((Sl + 1)) < al_len(Hn))) of
                true ->
                    Pfx = al_sub(Hn, 0, Sl),
                    Mem = al_sub(Hn, al_wrap((Sl + 1)), al_len(Hn)),
                    Al = case (ModCtx =:= nil orelse ModCtx =:= []) of
                        true -> nil;
                        false -> maps:get(("__al_" ++ Pfx), ModCtx, nil)
                    end,
                    Tm = case (Al =:= nil orelse Al =:= []) of
                        true -> Pfx;
                        false -> Al
                    end,
                    maps:get(("__type_tparams_" ++ Tm ++ "/" ++ Mem), Stbl, nil);
                false ->
                    HitCm = case (ModCtx =:= nil orelse ModCtx =:= []) of
                        true -> nil;
                        false ->
                            Cm = maps:get("__curmod", ModCtx, nil),
                            case (Cm =:= nil orelse Cm =:= []) of
                                true -> nil;
                                false -> maps:get(("__type_tparams_" ++ Cm ++ "/" ++ Hn), Stbl, nil)
                            end
                    end,
                    case (not (HitCm =:= nil orelse HitCm =:= [])) of
                        true -> HitCm;
                        false ->
                            Uq = case (ModCtx =:= nil orelse ModCtx =:= []) of
                                true -> nil;
                                false -> maps:get(("__uq_" ++ Hn), ModCtx, nil)
                            end,
                            HitUq = case (Uq =:= nil orelse Uq =:= []) of
                                true -> nil;
                                false -> maps:get(("__type_tparams_" ++ Uq ++ "/" ++ Hn), Stbl, nil)
                            end,
                            case (not (HitUq =:= nil orelse HitUq =:= [])) of
                                true -> HitUq;
                                false -> maps:get(("__type_tparams_" ++ Hn), Stbl, nil)
                            end
                    end
            end
    end.

%% Check whether a type name resolves to a known non-generic (0-arity) struct or ADT in the current
%% module context.
xar_has_zero_type_in_ctx_p(Nm, Stbl, ModCtx) ->
    case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false ->
            Sl = xar_last_slash_loop(Nm, 0, al_len(Nm), -1),
            case ((Sl > 0) andalso (al_wrap((Sl + 1)) < al_len(Nm))) of
                true ->
                    Pfx = al_sub(Nm, 0, Sl),
                    Mem = al_sub(Nm, al_wrap((Sl + 1)), al_len(Nm)),
                    Al = case (ModCtx =:= nil orelse ModCtx =:= []) of
                        true -> nil;
                        false -> maps:get(("__al_" ++ Pfx), ModCtx, nil)
                    end,
                    Tm = case (Al =:= nil orelse Al =:= []) of
                        true -> Pfx;
                        false -> Al
                    end,
                    (maps:is_key(("__type_" ++ Tm ++ "/" ++ Mem), Stbl) andalso
                        al_null(maps:get(("__type_tparams_" ++ Tm ++ "/" ++ Mem), Stbl, nil)));
                false ->
                    HitCm = case (ModCtx =:= nil orelse ModCtx =:= []) of
                        true -> nil;
                        false ->
                            Cm = maps:get("__curmod", ModCtx, nil),
                            ((not (Cm =:= nil orelse Cm =:= [])) andalso
                                maps:is_key(("__type_" ++ Cm ++ "/" ++ Nm), Stbl) andalso
                                al_null(maps:get(("__type_tparams_" ++ Cm ++ "/" ++ Nm), Stbl, nil)))
                    end,
                    case al_truthy(HitCm) of
                        true -> true;
                        false ->
                            Uq = case (ModCtx =:= nil orelse ModCtx =:= []) of
                                true -> nil;
                                false -> maps:get(("__uq_" ++ Nm), ModCtx, nil)
                            end,
                            case ((not (Uq =:= nil orelse Uq =:= [])) andalso
                                maps:is_key(("__type_" ++ Uq ++ "/" ++ Nm), Stbl) andalso
                                al_null(maps:get(("__type_tparams_" ++ Uq ++ "/" ++ Nm), Stbl, nil))) of
                                true -> true;
                                false ->
                                    ((maps:is_key(Nm, Stbl) orelse maps:is_key(("__type_" ++ Nm), Stbl)) andalso
                                        al_null(maps:get(("__type_tparams_" ++ Nm), Stbl, nil)))
                            end
                    end
            end
    end.

%% Return true when every element of a list is a valid Alien type expression in the current module
%% context.
xar_is_type_expr_list_ctx_p(Xs, Stbl, Tpset, ModCtx) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            al_truthy(xar_is_type_expr_ctx_p(al_car(Xs), Stbl, Tpset, ModCtx))) of
            true -> xar_is_type_expr_list_ctx_p(al_cdr(Xs), Stbl, Tpset, ModCtx);
            false -> nil
        end
    end.

%% Validate whether an S-expression is a well-formed Alien type annotation (primitive, generic param,
%% compound, or user type).
xar_is_type_expr_ctx_p(Ty, Stbl, Tpset, ModCtx) ->
    case (al_truthy(xar_t15_record_p(Ty)) orelse
        al_truthy(xar_t15_projection_trait(Ty, Stbl)) orelse
        al_truthy(xar_t18b_dyn_type_p(Ty))) of
        true -> true;
        false -> case al_truthy(xar_t12_sym_lit_p(Ty)) of
            true -> true;
            false -> case al_truthy(xar_t12_refine_p(Ty, Stbl, ModCtx)) of
                true -> true;
                false -> case is_atom(Ty) of
                    true -> {values, Isb, Nm} = xar_strip_bang(string:lowercase(al_str(Ty))),
                    case al_truthy(Isb) of
                        true ->
                            case xar_known_prim_type_p(Nm) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case ((not (Tpset =:= nil orelse Tpset =:= [])) andalso maps:is_key(Nm, Tpset)) of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            xar_all_tparams_has_p(Nm, Stbl)
                                    end
                            end;
                        false ->
                            case xar_known_prim_type_p(Nm) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case ((not (Tpset =:= nil orelse Tpset =:= [])) andalso maps:is_key(Nm, Tpset)) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case xar_all_tparams_has_p(Nm, Stbl) of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    xar_has_zero_type_in_ctx_p(Nm, Stbl, ModCtx)
                                            end
                                    end
                            end
                    end;
                    false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                        al_truthy(xar_proper_list_p(Ty)) andalso
                        is_atom(al_car(Ty)) andalso
                        (not al_null(al_car(Ty))) andalso
                        (not (al_car(Ty) =:= true))) of
                        true -> {values, Isb_1, Hn} = xar_strip_bang(string:lowercase(al_str(al_car(Ty)))),
                        Args = al_cdr(Ty),
                        N = xar_proper_list_len(Args),
                        case (al_truthy(Isb_1) andalso (Hn =:= "vec")) of
                            true -> case ((N =:= 1) orelse
                                ((N =:= 2) andalso
                                    ((xar_vec_tail_len(Args) >= 0) orelse
                                        al_truthy(xar_t12_len_var_p(al_car(al_cdr(Args)), Stbl, Tpset)) orelse
                                        al_truthy(xar_t21_compound_len_p(al_car(al_cdr(Args)), Stbl, Tpset))))) of
                                true ->
                                    xar_is_type_expr_ctx_p(al_car(Args), Stbl, Tpset, ModCtx);
                                false -> nil
                            end;
                            false -> case (al_truthy(Isb_1) andalso (Hn =:= "map")) of
                                true -> case (N =:= 2) of
                                    true ->
                                        xar_is_type_expr_list_ctx_p(Args, Stbl, Tpset, ModCtx);
                                    false -> nil
                                end;
                                false -> case al_truthy(xar_prim_vec_head_p(Hn)) of
                                    true -> case (N =:= 1) of
                                        true ->
                                            case (xar_prim_vec_len(Args) >= 0) of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case xar_t12_len_var_p(al_car(Args), Stbl, Tpset) of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            xar_t21_compound_len_p(al_car(Args), Stbl, Tpset)
                                                    end
                                            end;
                                        false -> nil
                                    end;
                                    false -> case al_truthy(Isb_1) of
                                        true -> nil;
                                        false -> case ((Hn =:= "vec") orelse (Hn =:= "pvec")) of
                                            true -> case ((N =:= 1) orelse
                                                ((N =:= 2) andalso
                                                    ((xar_vec_tail_len(Args) >= 0) orelse
                                                        al_truthy(xar_t12_len_var_p(al_car(al_cdr(Args)), Stbl, Tpset)) orelse
                                                        al_truthy(xar_t21_compound_len_p(al_car(al_cdr(Args)), Stbl, Tpset))))) of
                                                true ->
                                                    xar_is_type_expr_ctx_p(al_car(Args), Stbl, Tpset, ModCtx);
                                                false -> nil
                                            end;
                                            false -> case ((Hn =:= "list") orelse (Hn =:= "?") orelse (Hn =:= "future")) of
                                                true -> case (N =:= 1) of
                                                    true ->
                                                        xar_is_type_expr_ctx_p(al_car(Args), Stbl, Tpset, ModCtx);
                                                    false -> nil
                                                end;
                                                false -> case al_truthy(xar_str_eq2(Hn, "map", "pair")) of
                                                    true -> case (N =:= 2) of
                                                        true ->
                                                            xar_is_type_expr_list_ctx_p(Args, Stbl, Tpset, ModCtx);
                                                        false -> nil
                                                    end;
                                                    false -> case al_truthy(xar_str_eq2(Hn, "values", "tuple")) of
                                                        true -> xar_is_type_expr_list_ctx_p(Args, Stbl, Tpset, ModCtx);
                                                        false -> case (Hn =:= "struct") of
                                                            true -> case (N =:= 1) of
                                                                true ->
                                                                    xar_is_type_expr_ctx_p(al_car(Args), Stbl, Tpset, ModCtx);
                                                                false -> nil
                                                            end;
                                                            false -> case (Hn =:= "or") of
                                                                true -> case (N >= 2) of
                                                                    true ->
                                                                        xar_is_type_expr_list_ctx_p(Args, Stbl, Tpset, ModCtx);
                                                                    false -> nil
                                                                end;
                                                                false -> case (Hn =:= "pid") of
                                                                    true -> case (N =:= 1) of
                                                                        true ->
                                                                            xar_is_type_expr_ctx_p(al_car(Args), Stbl, Tpset, ModCtx);
                                                                        false -> nil
                                                                    end;
                                                                    false -> case al_truthy(xar_str_eq2(Hn, "fn", "function")) of
                                                                        true -> case ((N =:= 2) orelse
                                                                            ((N =:= 3) andalso al_truthy(xar_eff_spec_valid_p(al_car(al_cdr(al_cdr(Args))))))) of
                                                                            true ->
                                                                                case al_truthy(xar_proper_list_p(al_car(Args))) of
                                                                                    true ->
                                                                                        case al_truthy(xar_is_type_expr_list_ctx_p(al_car(Args), Stbl, Tpset, ModCtx)) of
                                                                                            true ->
                                                                                                xar_is_type_expr_ctx_p(al_car(al_cdr(Args)), Stbl, Tpset, ModCtx);
                                                                                            false -> nil
                                                                                        end;
                                                                                    false -> nil
                                                                                end;
                                                                            false -> nil
                                                                        end;
                                                                        false -> Lowhd = string:lowercase(al_str(al_car(Ty))),
                                                                        Tps = xar_resolve_type_tparams(Lowhd, Stbl, ModCtx),
                                                                        Vargs = xar_strip_eff_type_args(Args, Lowhd, Stbl, ModCtx),
                                                                        case (not (Tps =:= nil orelse Tps =:= [])) of
                                                                            true ->
                                                                                case (xar_proper_list_len(Vargs) =:= xar_proper_list_len(xar_value_tparams(Tps))) of
                                                                                    true ->
                                                                                        xar_is_type_expr_list_ctx_p(Vargs, Stbl, Tpset, ModCtx);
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
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Convenience wrapper validating a type expression with local type parameters and no module context.
xar_is_type_expr_in_p(Ty, Stbl, Tpset) ->
    xar_is_type_expr_ctx_p(Ty, Stbl, Tpset, nil).

%% Convenience wrapper validating a type expression against the top-level symbol table.
xar_is_type_expr_p(Ty, Stbl) ->
    xar_is_type_expr_ctx_p(Ty, Stbl, nil, nil).

%% Destructure a parameter or field item into `(values sym has-ty ty has-pred pred)` supporting `(x
%% T)` and `(x T pred)` refinements.
xar_split_typed_param(Item) ->
    case ((is_list(Item) andalso Item =/= []) andalso
        is_atom(al_car(Item)) andalso
        al_pairp(al_cdr(Item))) of
        true -> case al_null(al_cdr(al_cdr(Item))) of
            true -> {values, al_car(Item), true, al_car(al_cdr(Item)), nil, nil};
            false -> case (al_pairp(al_cdr(al_cdr(Item))) andalso al_null(al_cdr(al_cdr(al_cdr(Item))))) of
                true -> {values, al_car(Item), true, al_car(al_cdr(Item)), true, al_car(al_cdr(al_cdr(Item)))};
                false -> {values, '_', nil, nil, nil, nil}
            end
        end;
        false -> case is_atom(Item) of
            true -> {values, Item, nil, nil, nil, nil};
            false -> {values, '_', nil, nil, nil, nil}
        end
    end.

%% Destructure a possibly typed field/parameter `(name Type)` into `(values sym has-ty ty)`.
xar_split_typed_item(Item) ->
    {values, Sym, HasTy, Ty, _Hp, _P} = xar_split_typed_param(Item),
    {values, Sym, HasTy, Ty}.

%% Split a `let` binder into `(values lhs has-ty ty)` when written with a gradual type annotation `(x
%% Type)`.
xar_split_let_lhs(Lhs) ->
    case ((is_list(Lhs) andalso Lhs =/= []) andalso
        is_atom(al_car(Lhs)) andalso
        al_pairp(al_cdr(Lhs)) andalso
        al_null(al_cdr(al_cdr(Lhs)))) of
        true -> {values, al_car(Lhs), true, al_car(al_cdr(Lhs))};
        false -> {values, Lhs, nil, nil}
    end.

%% Find the index closing the parenthesis opened at index 0, or -1 when it is never closed.
xar_paren_close_idx(S, I, N, Depth) ->
    case (I >= N) of
        true -> -1;
        false -> case (al_at(S, I) =:= 40) of
            true -> xar_paren_close_idx(S, al_wrap((I + 1)), N, al_wrap((Depth + 1)));
            false -> case (al_at(S, I) =:= 41) of
                true -> case (Depth =< 1) of
                    true -> I;
                    false -> xar_paren_close_idx(S, al_wrap((I + 1)), N, al_wrap((Depth - 1)))
                end;
                false -> xar_paren_close_idx(S, al_wrap((I + 1)), N, Depth)
            end
        end
    end.

%% True only when a rendered type string is wrapped in ONE outer parenthesis pair, so a union of two
%% parenthesized function types is still parenthesized before `[]` or `| null` is appended.
xar_paren_wrapped_p(S) ->
    N = al_len(S),
    ((N >= 2) andalso
        (al_at(S, 0) =:= 40) andalso
        (xar_paren_close_idx(S, 0, N, 0) =:= al_wrap((N - 1)))).

%% Splice a nested closed union's members into its parent so `(or i64 (or str bool))` renders as one
%% flat set of alternatives on every target (unions are associative, and Go block comments cannot
%% nest).
xar_flatten_or_args_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Xs)) andalso
            is_atom(al_car(al_car(Xs))) andalso
            al_truthy(xar_proper_list_p(al_car(Xs))) andalso
            (string:lowercase(al_str(al_car(al_car(Xs)))) =:= "or")) of
            true -> xar_flatten_or_args_loop(al_cdr(Xs), xar_rev_append(xar_flatten_or_args(al_cdr(al_car(Xs))), Acc));
            false -> xar_flatten_or_args_loop(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Flatten the member list of a closed union, recursively splicing nested `(or ...)` members.
xar_flatten_or_args(Xs) ->
    case al_truthy(xar_proper_list_p(Xs)) of
        true -> xar_flatten_or_args_loop(Xs, nil);
        false -> Xs
    end.

%% Recognize the `nil` member of a closed union, written either as the empty list or as the bare
%% symbol `nil`, so `(or T nil)` can be hoisted into the nullable wrapper every target spells itself.
xar_ty_nil_member_p(X) ->
    ((X =:= nil orelse X =:= []) orelse
        (is_atom(X) andalso (string:lowercase(al_str(X)) =:= "nil"))).

%% Partition a flattened union member list into "saw a nil member" plus the surviving members.
xar_or_split_nil_loop(Xs, Has, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> {values, Has, lists:reverse(Acc)};
        false -> case al_truthy(xar_ty_nil_member_p(al_car(Xs))) of
            true -> xar_or_split_nil_loop(al_cdr(Xs), true, Acc);
            false -> xar_or_split_nil_loop(al_cdr(Xs), Has, al_cons(al_car(Xs), Acc))
        end
    end.

%% Recognize the nullable wrapper `(? T)` so a canonicalized union never nests two of them.
xar_ty_opt_p(Ty) ->
    ((is_list(Ty) andalso Ty =/= []) andalso
        is_atom(al_car(Ty)) andalso
        (not al_null(al_car(Ty))) andalso
        (al_str(al_car(Ty)) =:= "?") andalso
        al_pairp(al_cdr(Ty))).

%% Canonicalize a closed union that lists `nil` among its members into the nullable wrapper `(? T)`,
%% so every target emits its own idiomatic nullable spelling instead of falling back to the dynamic
%% `Any`/`unknown`/`AlienVal`/`any` type that a literal `nil` alternative would otherwise force.
xar_canon_or_nil_ty(Ty) ->
    case (not ((is_list(Ty) andalso Ty =/= []) andalso
        is_atom(al_car(Ty)) andalso
        (not al_null(al_car(Ty))) andalso
        al_truthy(xar_proper_list_p(Ty)))) of
        true -> Ty;
        false ->
            Hn = string:lowercase(al_str(al_car(Ty))),
            case (Hn =:= "or") of
                true -> {values, HasNil, Mems} = xar_or_split_nil_loop(xar_flatten_or_args(al_cdr(Ty)), nil, nil),
                case (not al_truthy(HasNil)) of
                    true -> Ty;
                    false ->
                        Base = case (Mems =:= nil orelse Mems =:= []) of
                            true -> nil;
                            false -> case al_null(al_cdr(Mems)) of
                                true -> al_car(Mems);
                                false -> al_cons('or', Mems)
                            end
                        end,
                        case (Base =:= nil orelse Base =:= []) of
                            true -> nil;
                            false -> ['?', xar_canon_or_nil_ty(Base)]
                        end
                end;
                false -> case ((Hn =:= "?") andalso al_pairp(al_cdr(Ty))) of
                    true -> Inner = xar_canon_or_nil_ty(al_car(al_cdr(Ty))),
                    case al_truthy(xar_ty_opt_p(Inner)) of
                        true -> Inner;
                        false -> case (Inner =:= al_car(al_cdr(Ty))) of
                            true -> Ty;
                            false -> ['?', Inner]
                        end
                    end;
                    false -> Ty
                end
            end
    end.

%% Resolve a bare, non-generic type-alias name to the type expression it was declared with, honoring
%% module-qualified names, the enclosing module, and unqualified imports; nil when it names no alias.
xar_type_alias_target(Ty, Env, Stbl) ->
    case ((Stbl =:= nil orelse Stbl =:= []) orelse
        (Ty =:= nil orelse Ty =:= []) orelse
        (not is_atom(Ty))) of
        true -> nil;
        false ->
            Raw = al_str(Ty),
            N = al_len(Raw),
            Sl = xar_last_slash_loop(Raw, 0, N, -1),
            case ((Sl > 0) andalso (al_wrap((Sl + 1)) < N)) of
                true ->
                    Pfx = string:lowercase(al_sub(Raw, 0, Sl)),
                    Meml = string:lowercase(al_sub(Raw, al_wrap((Sl + 1)), N)),
                    Al = case (Env =:= nil orelse Env =:= []) of
                        true -> nil;
                        false -> xar_env_aliases(Env)
                    end,
                    Tm = case (Al =:= nil orelse Al =:= []) of
                        true -> Pfx;
                        false -> al_map_get_or(Al, Pfx, Pfx)
                    end,
                    maps:get(("__type_target_" ++ Tm ++ "/" ++ Meml), Stbl, nil);
                false ->
                    Low = string:lowercase(Raw),
                    Cm = case (Env =:= nil orelse Env =:= []) of
                        true -> nil;
                        false -> xar_env_curmod(Env)
                    end,
                    HitCm = case (Cm =:= nil orelse Cm =:= []) of
                        true -> nil;
                        false -> maps:get(("__type_target_" ++ Cm ++ "/" ++ Low), Stbl, nil)
                    end,
                    case (not (HitCm =:= nil orelse HitCm =:= [])) of
                        true -> HitCm;
                        false ->
                            Uq = case (Env =:= nil orelse Env =:= []) of
                                true -> nil;
                                false -> xar_env_unqual(Env)
                            end,
                            Tm_1 = case (Uq =:= nil orelse Uq =:= []) of
                                true -> nil;
                                false -> maps:get(Low, Uq, nil)
                            end,
                            HitUq = case (Tm_1 =:= nil orelse Tm_1 =:= []) of
                                true -> nil;
                                false -> maps:get(("__type_target_" ++ Tm_1 ++ "/" ++ Low), Stbl, nil)
                            end,
                            case (not (HitUq =:= nil orelse HitUq =:= [])) of
                                true -> HitUq;
                                false -> maps:get(("__type_target_" ++ Low), Stbl, nil)
                            end
                    end
            end
    end.

%% Follow a chain of bare type aliases to the underlying type expression, bounded so a cyclic
%% declaration can never spin, and returning the original expression when nothing resolves.
xar_expand_ty_alias(Ty, Env, Stbl, Depth) ->
    case (Depth =< 0) of
        true -> Ty;
        false ->
            Tgt = xar_type_alias_target(Ty, Env, Stbl),
            case (Tgt =:= nil orelse Tgt =:= []) of
                true -> Ty;
                false -> xar_expand_ty_alias(Tgt, Env, Stbl, al_wrap((Depth - 1)))
            end
    end.

%% Drop duplicate rendered union alternatives, preserving first-occurrence order, so targets that
%% collapse several Alien types onto one spelling (`sym` and `str` both become `str` in Python) do
%% not print that spelling twice.
xar_dedup_strs_loop(Xs, Seen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case maps:is_key(al_car(Xs), Seen) of
            true -> xar_dedup_strs_loop(al_cdr(Xs), Seen, Acc);
            false -> xar_dedup_strs_loop(al_cdr(Xs), al_put(Seen, al_car(Xs), true), al_cons(al_car(Xs), Acc))
        end
    end.

%% Deduplicate a list of rendered type strings in declaration order.
xar_dedup_strs(Xs) ->
    xar_dedup_strs_loop(Xs, #{}, nil).

%% Skip ASCII spaces and tabs forward from `i` inside `s[0..end)` for O(N) block-comment stripping.
% local
% -spec xar_strip_ws_fwd(string(), integer(), integer()) -> integer().
xar_strip_ws_fwd(S, I, End) ->
    case ((I < End) andalso
        al_truthy(begin
            C = al_at(S, I),
            ((C =:= 32) orelse (C =:= 9) orelse (C =:= 10) orelse (C =:= 13))
        end)) of
        true -> xar_strip_ws_fwd(S, al_wrap((I + 1)), End);
        false -> I
    end.

%% Skip ASCII spaces and tabs backward from `end` inside `s[lo..end)` for O(N) block-comment stripping.
% local
% -spec xar_strip_ws_bwd(string(), integer(), integer()) -> integer().
xar_strip_ws_bwd(S, Lo, End) ->
    case ((End > Lo) andalso
        al_truthy(begin
            C = al_at(S, al_wrap((End - 1))),
            ((C =:= 32) orelse (C =:= 9) orelse (C =:= 10) orelse (C =:= 13))
        end)) of
        true -> xar_strip_ws_bwd(S, Lo, al_wrap((End - 1)));
        false -> End
    end.

%% Single-pass O(N) scanner stripping every closed `/* ... */` span while matching iterative prefix trimming.
% local
% -spec xar_strip_blk_cmts_loop(string(), integer(), integer(), boolean(), any()) -> string().
xar_strip_blk_cmts_loop(S, Pos, N, HaveText, Acc) ->
    I = string_find(S, "/*", Pos),
    case (I < 0) of
        true ->
            case ((Acc =:= nil orelse Acc =:= []) andalso (Pos =:= 0)) of
                true -> S;
                false ->
                    bytes_concat(
                        lists:reverse(case (Pos < N) of
                            true -> al_cons(al_sub(S, Pos, N), Acc);
                            false -> Acc
                        end)
                    )
            end;
        false ->
            E = string_find(S, "*/", al_wrap((I + 2))),
            case (E < 0) of
                true ->
                    case ((Acc =:= nil orelse Acc =:= []) andalso (Pos =:= 0)) of
                        true -> S;
                        false ->
                            bytes_concat(
                                lists:reverse(case (Pos < N) of
                                    true -> al_cons(al_sub(S, Pos, N), Acc);
                                    false -> Acc
                                end)
                            )
                    end;
                false ->
                    Lo = case al_truthy(HaveText) of
                        true -> Pos;
                        false -> xar_strip_ws_fwd(S, Pos, I)
                    end,
                    Hi = xar_strip_ws_bwd(S, Lo, I),
                    Acc1 = case (Lo < Hi) of
                        true -> al_cons(al_sub(S, Lo, Hi), Acc);
                        false -> Acc
                    end,
                    xar_strip_blk_cmts_loop(
                        S,
                        al_wrap((E + 2)),
                        N,
                        case HaveText of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (Lo < Hi) end,
                        Acc1
                    )
            end
    end.

%% Remove `/* ... */` spans from a rendered type string so a nested union comment never lands inside
%% an enclosing union comment (block comments nest in neither Go nor C++).
xar_strip_blk_cmts(S) ->
    xar_strip_blk_cmts_loop(S, 0, al_len(S), nil, nil).

%% Strip embedded block comments from every rendered union alternative in order.
xar_strip_blk_cmts_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xar_strip_blk_cmts_list(al_cdr(Xs), al_cons(xar_strip_blk_cmts(al_car(Xs)), Acc))
    end.

%% Render a list of Alien type expressions into target-language type strings in order.
xar_render_type_list_in(Tys, Lang, Kw, Env, Stbl, Acc) ->
    case (not (is_list(Tys) andalso Tys =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xar_render_type_list_in(
                al_cdr(Tys),
                Lang,
                Kw,
                Env,
                Stbl,
                al_cons(xar_render_type_in(al_car(Tys), Lang, Kw, Env, Stbl), Acc)
            )
    end.

%% Render a list of Alien type expressions without a lexical/module scope environment.
xar_render_type_list(Tys, Lang, Kw, Stbl, Acc) ->
    xar_render_type_list_in(Tys, Lang, Kw, nil, Stbl, Acc).

%% Synthesize positional TypeScript function-type parameter lists (`a0: T0, a1: T1`).
xar_ts_fn_args_loop(Tys, Idx, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            xar_ts_fn_args_loop(
                al_cdr(Tys),
                al_wrap((Idx + 1)),
                al_cons(("a" ++ al_str(Idx) ++ ": " ++ al_car(Tys)), Acc)
            )
    end.

%% Render atomic types, resolving type parameters before primitive and scoped names.
% local
% -spec xar_render_type_symbol(any(), string(), any(), any(), any()) -> string().
xar_render_type_symbol(Ty, Lang, Kw, Env, Stbl) ->
    IsJs = xar_str_eq2(Lang, "js", "ts"),
    {values, Isb, Nm0} = xar_strip_bang(string:lowercase(al_str(Ty))),
    Nm = Nm0,
    RawSym = case al_truthy(Isb) of
        true -> al_sub(al_str(Ty), 1, al_len(al_str(Ty)));
        false -> al_str(Ty)
    end,
    EffTp = xar_eff_tpset(nil, Stbl),
    case ((not (EffTp =:= nil orelse EffTp =:= [])) andalso maps:is_key(Nm, EffTp)) of
        true -> Hit = maps:get(Nm, EffTp, nil),
        case is_list(Hit) of
            true -> Hit;
            false -> xar_pascal_ident(Nm, Kw)
        end;
        false -> case al_truthy(xar_str_eq2(Nm, "i64", "fixnum")) of
            true -> xar_lang_case(Lang, "int", "bigint", "i64");
            false -> case (Nm =:= "int") of
                true -> xar_lang_case(Lang, "int", "bigint", xar_t11_int_name(Stbl, "rust"));
                false -> case al_truthy(xar_str_eq2(Nm, "num", "number")) of
                    true -> xar_lang_case(Lang, "int | float", "(bigint | number)", xar_t11_num_name(Stbl));
                    false -> case al_truthy(xar_str_eq2(Nm, "f64", "float")) of
                        true -> xar_lang_case(Lang, "float", "number", "f64");
                        false -> case al_truthy(xar_str_eq2(Nm, "bool", "boolean")) of
                            true -> case al_truthy(IsJs) of
                                true -> "boolean";
                                false -> "bool"
                            end;
                            false -> case al_truthy(xar_str_eq2(Nm, "str", "string")) of
                                true -> xar_lang_case(Lang, "str", "string", "String");
                                false -> case al_truthy(xar_str_eq2(Nm, "sym", "symbol")) of
                                    true -> xar_lang_case(Lang, "str", "string", "Symbol");
                                    false -> case (Nm =:= "slice") of
                                        true -> xar_lang_case(Lang, "str", "string", "&str");
                                        false -> case (Nm =:= "f64-vec") of
                                            true -> xar_lang_case(Lang, "list[float]", "Float64Array", "Vec<f64>");
                                            false -> case (Nm =:= "i64-vec") of
                                                true -> xar_lang_case(Lang, "list[int]", "bigint[]", "Vec<i64>");
                                                false -> case (Nm =:= "f32-vec") of
                                                    true -> xar_lang_case(Lang, "list[float]", "Float32Array", "Vec<f32>");
                                                    false -> case (Nm =:= "i32-vec") of
                                                        true -> xar_lang_case(Lang, "list[int]", "Int32Array", "Vec<i32>");
                                                        false -> case (Nm =:= "u8-vec") of
                                                            true -> xar_lang_case(Lang, "list[int]", "Uint8Array", "Vec<u8>");
                                                            false -> case (Nm =:= "pid") of
                                                                true -> "Pid";
                                                                false -> case ((Nm =:= "any") orelse (Nm =:= "val") orelse (Nm =:= "t")) of
                                                                    true -> xar_lang_case(Lang, "Any", "unknown", "Val");
                                                                    false -> case ((Nm =:= "list") orelse (Nm =:= "vec") orelse (Nm =:= "vector") orelse (Nm =:= "pvec")) of
                                                                        true -> xar_lang_case(Lang, "list[Any]", "readonly unknown[]", "Vec<Val>");
                                                                        false -> case (Nm =:= "map") of
                                                                            true -> xar_lang_case(Lang, "dict[Any, Any]", "ReadonlyMap<unknown, unknown>", "HashMap<Val, Val>");
                                                                            false -> case (Nm =:= "pair") of
                                                                                true -> xar_lang_case(Lang, "tuple[Any, Any]", "[unknown, unknown]", "(Val, Val)");
                                                                                false -> case (Nm =:= "future") of
                                                                                    true -> xar_lang_case(Lang, "Future[Any]", "Promise<any>", "Future<Value>");
                                                                                    false -> case (Nm =:= "tuple") of
                                                                                        true -> xar_lang_case(Lang, "tuple[Any, ...]", "readonly unknown[]", "Vec<Val>");
                                                                                        false -> case (Env =:= nil orelse Env =:= []) of
                                                                                            true -> xar_lookup_pascal(RawSym, Stbl, Kw);
                                                                                            false -> xar_lookup_pascal_in(RawSym, Env, Stbl, Kw, Lang)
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

%% Render a normalized type application with effect arguments erased.
% local
% -spec xar_render_type_application(any(), string(), any(), any(), any()) -> string().
xar_render_type_application(Ty, Lang, Kw, Env, Stbl) ->
    {values, _Isb, Hn} = xar_strip_bang(string:lowercase(al_str(al_car(Ty)))),
    Args = xar_strip_eff_type_args(al_cdr(Ty), Hn, Stbl, xar_env_to_mod_ctx(Env)),
    StblSub = xar_stbl_rust_dyn(Stbl, Lang),
    case (Hn =:= "?") of
        true -> Inner = case (is_list(Args) andalso Args =/= []) of
            true -> xar_render_type_in(al_car(Args), Lang, Kw, Env, StblSub);
            false -> xar_render_type_in(any, Lang, Kw, Env, StblSub)
        end,
        case (Lang =:= "py") of
            true -> (Inner ++ " | None");
            false -> case (Lang =:= "js") of
                true -> ("(" ++ Inner ++ " | null)");
                false -> case (Lang =:= "ts") of
                    true -> case (al_truthy(xar_str_contains_p(Inner, "=>")) andalso (not al_truthy(xar_paren_wrapped_p(Inner)))) of
                        true -> ("(" ++ Inner ++ ") | null");
                        false -> (Inner ++ " | null")
                    end;
                    false -> ("Option<" ++ Inner ++ ">")
                end
            end
        end;
        false -> case (Hn =:= "tuple") of
            true -> Ts = xar_render_type_list_in(Args, Lang, Kw, Env, StblSub, nil),
            xar_lang_case(
                Lang,
                case (Ts =:= nil orelse Ts =:= []) of
                    true -> "tuple[()]";
                    false -> ("tuple[" ++ string_join(Ts, ", ") ++ "]")
                end,
                ("[" ++ string_join(Ts, ", ") ++ "]"),
                case (Ts =:= nil orelse Ts =:= []) of
                    true -> "()";
                    false -> case al_null(al_cdr(Ts)) of
                        true -> ("(" ++ al_car(Ts) ++ ",)");
                        false -> ("(" ++ string_join(Ts, ", ") ++ ")")
                    end
                end
            );
            false -> case (Hn =:= "future") of
                true -> Elem = case (is_list(Args) andalso Args =/= []) of
                    true -> xar_render_type_in(al_car(Args), Lang, Kw, Env, StblSub);
                    false -> xar_lang_case(Lang, "Any", "any", "Value")
                end,
                xar_lang_case(
                    Lang,
                    ("Future[" ++ Elem ++ "]"),
                    ("Promise<" ++ Elem ++ ">"),
                    ("Future<" ++ Elem ++ ">")
                );
                false -> case ((Hn =:= "list") orelse (Hn =:= "vec") orelse (Hn =:= "pvec")) of
                    true -> Elem_1 = case (is_list(Args) andalso Args =/= []) of
                        true -> xar_render_type_in(al_car(Args), Lang, Kw, Env, StblSub);
                        false -> xar_render_type_in(any, Lang, Kw, Env, StblSub)
                    end,
                    Vlen = case (Hn =:= "list") of
                        true -> -1;
                        false -> xar_vec_tail_len(Args)
                    end,
                    Slen = xar_t12_len_ident(
                        case (Hn =:= "list") of
                            true -> "";
                            false -> xar_t12_vec_tail_len_sym(Args, Stbl, xar_eff_tpset(nil, Stbl))
                        end,
                        Kw
                    ),
                    TsArr = case ((al_truthy(xar_str_contains_p(Elem_1, "=>")) orelse
                            al_truthy(xar_str_contains_p(Elem_1, " | ")) orelse
                            al_truthy(xar_str_contains_p(Elem_1, "/*")) orelse
                            ((al_len(Elem_1) >= 9) andalso (al_sub(Elem_1, 0, 9) =:= "readonly "))) andalso
                        (not al_truthy(xar_paren_wrapped_p(Elem_1)))) of
                        true -> ("readonly (" ++ Elem_1 ++ ")[]");
                        false -> ("readonly " ++ Elem_1 ++ "[]")
                    end,
                    case (al_len(Slen) > 0) of
                        true -> xar_t12_sym_len_str("", Elem_1, TsArr, Slen, Lang, nil);
                        false -> case (Vlen < 0) of
                            true -> xar_lang_case(Lang, ("list[" ++ Elem_1 ++ "]"), TsArr, ("Vec<" ++ Elem_1 ++ ">"));
                            false -> case (Lang =:= "py") of
                                true -> ("Annotated[list[" ++ Elem_1 ++ "], " ++ al_str(Vlen) ++ "]");
                                false -> case (Lang =:= "js") of
                                    true -> ("Array<" ++ Elem_1 ++ ">");
                                    false -> case (Lang =:= "ts") of
                                        true -> (TsArr ++ xar_len_cmt(Vlen));
                                        false -> ("[" ++ Elem_1 ++ "; " ++ al_str(Vlen) ++ "]")
                                    end
                                end
                            end
                        end
                    end;
                    false -> case al_truthy(xar_prim_vec_head_p(Hn)) of
                        true -> Vlen_1 = xar_prim_vec_len(Args),
                        Slen_1 = xar_t12_len_ident(xar_t12_prim_vec_len_sym(Args, Stbl, xar_eff_tpset(nil, Stbl)), Kw),
                        Base = xar_render_type_in(al_car(Ty), Lang, Kw, Env, Stbl),
                        case (al_len(Slen_1) > 0) of
                            true -> xar_t12_sym_len_str(Base, "", "", Slen_1, Lang, true);
                            false -> case (Vlen_1 < 0) of
                                true -> Base;
                                false -> case (Lang =:= "py") of
                                    true -> ("Annotated[" ++ Base ++ ", " ++ al_str(Vlen_1) ++ "]");
                                    false -> case (Lang =:= "js") of
                                        true -> Base;
                                        false -> case (Lang =:= "ts") of
                                            true -> (Base ++ xar_len_cmt(Vlen_1));
                                            false -> ("[" ++ xar_prim_vec_elem(Hn, Lang) ++ "; " ++ al_str(Vlen_1) ++ "]")
                                        end
                                    end
                                end
                            end
                        end;
                        false -> case (Hn =:= "map") of
                            true -> Kt = case (is_list(Args) andalso Args =/= []) of
                                true -> xar_render_type_in(al_car(Args), Lang, Kw, Env, StblSub);
                                false -> xar_render_type_in(any, Lang, Kw, Env, StblSub)
                            end,
                            Vt = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                true -> xar_render_type_in(al_car(al_cdr(Args)), Lang, Kw, Env, StblSub);
                                false -> xar_render_type_in(any, Lang, Kw, Env, StblSub)
                            end,
                            xar_lang_case(
                                Lang,
                                ("dict[" ++ Kt ++ ", " ++ Vt ++ "]"),
                                ("ReadonlyMap<" ++ Kt ++ ", " ++ Vt ++ ">"),
                                ("HashMap<" ++ Kt ++ ", " ++ Vt ++ ">")
                            );
                            false -> case (Hn =:= "pair") of
                                true -> At = case (is_list(Args) andalso Args =/= []) of
                                    true -> xar_render_type_in(al_car(Args), Lang, Kw, Env, StblSub);
                                    false -> xar_render_type_in(any, Lang, Kw, Env, StblSub)
                                end,
                                Bt = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                    true -> xar_render_type_in(al_car(al_cdr(Args)), Lang, Kw, Env, StblSub);
                                    false -> xar_render_type_in(any, Lang, Kw, Env, StblSub)
                                end,
                                xar_lang_case(
                                    Lang,
                                    ("tuple[" ++ At ++ ", " ++ Bt ++ "]"),
                                    ("[" ++ At ++ ", " ++ Bt ++ "]"),
                                    ("(" ++ At ++ ", " ++ Bt ++ ")")
                                );
                                false -> case (Hn =:= "values") of
                                    true -> Ts_1 = xar_render_type_list_in(Args, Lang, Kw, Env, StblSub, nil),
                                    xar_lang_case(
                                        Lang,
                                        case (Ts_1 =:= nil orelse Ts_1 =:= []) of
                                            true -> "tuple[()]";
                                            false -> case al_null(al_cdr(Ts_1)) of
                                                true -> al_car(Ts_1);
                                                false -> ("tuple[" ++ string_join(Ts_1, ", ") ++ "]")
                                            end
                                        end,
                                        case ((is_list(Ts_1) andalso Ts_1 =/= []) andalso al_null(al_cdr(Ts_1))) of
                                            true -> al_car(Ts_1);
                                            false -> ("[" ++ string_join(Ts_1, ", ") ++ "]")
                                        end,
                                        case (Ts_1 =:= nil orelse Ts_1 =:= []) of
                                            true -> "()";
                                            false -> case al_null(al_cdr(Ts_1)) of
                                                true -> al_car(Ts_1);
                                                false -> ("(" ++ string_join(Ts_1, ", ") ++ ")")
                                            end
                                        end
                                    );
                                    false -> case al_truthy(xar_str_eq2(Hn, "fn", "function")) of
                                        true -> Ps = case ((is_list(Args) andalso Args =/= []) andalso al_truthy(xar_proper_list_p(al_car(Args)))) of
                                            true -> xar_render_type_list_in(al_car(Args), Lang, Kw, Env, StblSub, nil);
                                            false -> nil
                                        end,
                                        Rt = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                            true -> xar_render_type_in(al_car(al_cdr(Args)), Lang, Kw, Env, StblSub);
                                            false -> xar_render_type_in(any, Lang, Kw, Env, StblSub)
                                        end,
                                        RsDyn = ((Lang =:= "rust") andalso
                                            (not (Stbl =:= nil orelse Stbl =:= [])) andalso
                                            maps:is_key("__rust_dyn_fn", Stbl)),
                                        xar_lang_case(
                                            Lang,
                                            ("Callable[[" ++ string_join(Ps, ", ") ++ "], " ++ Rt ++ "]"),
                                            ("((" ++ xar_ts_fn_args_loop(Ps, 0, nil) ++ ") => " ++ Rt ++ ")"),
                                            case al_truthy(RsDyn) of
                                                true -> ("Box<dyn Fn(" ++ string_join(Ps, ", ") ++ ") -> " ++ Rt ++ ">");
                                                false -> ("impl Fn(" ++ string_join(Ps, ", ") ++ ") -> " ++ Rt)
                                            end
                                        );
                                        false -> case (Hn =:= "struct") of
                                            true -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                                                true -> xar_render_type_in(al_car(Args), Lang, Kw, Env, Stbl);
                                                false -> xar_render_type_in(any, Lang, Kw, Env, Stbl)
                                            end;
                                            false -> case (Hn =:= "or") of
                                                true -> xar_t12_or_str(Args, Lang, Kw, Env, StblSub);
                                                false -> case (Hn =:= "pid") of
                                                    true -> case (is_list(Args) andalso Args =/= []) of
                                                        true ->
                                                            M = xar_render_type_in(al_car(Args), Lang, Kw, Env, StblSub),
                                                            case (Lang =:= "py") of
                                                                true -> ("Pid[" ++ M ++ "]");
                                                                false -> ("Pid<" ++ M ++ ">")
                                                            end;
                                                        false -> "Pid"
                                                    end;
                                                    false -> Cname = case (Env =:= nil orelse Env =:= []) of
                                                        true -> xar_lookup_pascal(al_str(al_car(Ty)), Stbl, Kw);
                                                        false -> xar_lookup_pascal_in(al_str(al_car(Ty)), Env, Stbl, Kw, Lang)
                                                    end,
                                                    Ts_2 = xar_render_type_list_in(Args, Lang, Kw, Env, StblSub, nil),
                                                    case (Ts_2 =:= nil orelse Ts_2 =:= []) of
                                                        true -> Cname;
                                                        false -> case (Lang =:= "py") of
                                                            true -> (Cname ++ "[" ++ string_join(Ts_2, ", ") ++ "]");
                                                            false -> (Cname ++ "<" ++ string_join(Ts_2, ", ") ++ ">")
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

%% Normalize Alien type syntax and select the shared target's atomic or applied type renderer.
xar_render_type_in(Ty0, Lang, Kw, Env, Stbl) ->
    Ty = xar_canon_or_nil_ty(Ty0),
    case al_truthy(xar_t15_record_p(Ty)) of
        true -> xar_t15_render_record(Ty, Lang, Kw, Env, Stbl, nil);
        false -> case al_truthy(xar_t18b_dyn_type_p(Ty)) of
            true -> xar_t18b_render_dyn_type(Ty, Lang, Kw, Env, Stbl, nil);
            false -> case al_truthy(xar_t15_projection_trait(Ty, Stbl)) of
                true -> xar_t15_render_projection(Ty, Lang, Kw, Env, Stbl);
                false -> case al_truthy(xar_t12_sym_lit_p(Ty)) of
                    true -> xar_t12_sym_union_str([xar_t12_sym_lit_name(Ty)], Lang);
                    false -> case al_truthy(xar_t12_refine_p(Ty, Stbl, xar_env_to_mod_ctx(Env))) of
                        true -> xar_t12_refine_decorate(
                            xar_render_type_in(xar_t12_refine_base(Ty), Lang, Kw, Env, Stbl),
                            xar_t12_refine_note(Ty),
                            Lang
                        );
                        false -> case is_atom(Ty) of
                            true -> xar_render_type_symbol(Ty, Lang, Kw, Env, Stbl);
                            false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty))) of
                                true -> xar_render_type_application(Ty, Lang, Kw, Env, Stbl);
                                false -> xar_render_type_in(any, Lang, Kw, Env, Stbl)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Translate an Alien type expression into target syntax without an active module scope.
xar_render_type(Ty, Lang, Kw, Stbl) ->
    xar_render_type_in(Ty, Lang, Kw, nil, Stbl).

%% Insert a list of generic type-parameter names into a lookup set.
% -spec xar_tparam_strs_to_set(xar_strlist(), xar_strset()) -> xar_strset().
xar_tparam_strs_to_set(Tps, M) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> M;
        false -> xar_tparam_strs_to_set(al_cdr(Tps), al_put(M, al_car(Tps), true))
    end.

%% Check whether a compound type application carries a module-qualified constructor or an effect-shaped argument
%% (e.g. `(ExtRouter !e)`, `(ExtRouter !io)`, `(ExtRouter ())`, `(m/ExtBox i64)`) so single-field structs using
%% imported/external parameterized types are never split into two untyped fields.
% -spec xar_ext_type_app_p(any(), any()) -> boolean().
xar_ext_type_app_p(Ty, Evset) ->
    case (is_list(Ty) andalso Ty =/= []) of
        true ->
            case is_atom(al_car(Ty)) of
                true ->
                    case (not al_null(al_car(Ty))) of
                        true ->
                            case (not (al_car(Ty) =:= true)) of
                                true ->
                                    case al_truthy(xar_proper_list_p(Ty)) of
                                        true ->
                                            case al_pairp(al_cdr(Ty)) of
                                                true ->
                                                    begin
                                                        Hs = al_str(al_car(Ty)),
                                                        case (string_find(Hs, "/", 0) >= 0) of
                                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                            _ ->
                                                                xar_any_eff_arg_for_evset_p(al_cdr(Ty), Evset)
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

%% True when any argument of a type application is a concrete capability, `()`, capability list, or active `!e`.
% -spec xar_any_eff_arg_for_evset_p(any(), any()) -> boolean().
xar_any_eff_arg_for_evset_p(Args, Evset) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> nil;
        false -> case al_truthy(begin
            A = al_car(Args),
            case (A =:= nil orelse A =:= []) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xar_cap_type_arg_p(A) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xar_evset_eff_arg_p(A, "", Evset) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (is_list(A) andalso A =/= []) of
                                        true ->
                                            case al_truthy(xar_proper_list_p(A)) of
                                                true ->
                                                    xar_all_p(A, fun xar_eff_sym_valid_p/1);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end
                    end
            end
        end) of
            true -> true;
            false -> xar_any_eff_arg_for_evset_p(al_cdr(Args), Evset)
        end
    end.

%% Stats vec: (vec defuns structs eff-fns sys-exec jit spawn pmap stbl io)
%% Normalize both `(struct S f1 f2)` and `(struct S (f1 f2))` field syntax, distinguishing a single
%% typed field `(x i64)` (including imported effect-parameterized types) from a field list.
xar_struct_fields_ctx(Form, Stbl, Tpset, ModCtx) ->
    R2 = al_cdr(al_cdr(Form)),
    case (R2 =:= nil orelse R2 =:= []) of
        true -> nil;
        false -> case al_pairp(al_cdr(R2)) of
            true -> R2;
            false -> F0 = al_car(R2),
            case (F0 =:= nil orelse F0 =:= []) of
                true -> nil;
                false -> case is_atom(F0) of
                    true -> R2;
                    false -> case (is_list(F0) andalso F0 =/= []) of
                        true -> case (is_atom(al_car(F0)) andalso
                            al_pairp(al_cdr(F0)) andalso
                            al_null(al_cdr(al_cdr(F0))) andalso
                            (al_truthy(xar_is_type_expr_ctx_p(al_car(al_cdr(F0)), Stbl, Tpset, ModCtx)) orelse
                                al_truthy(xar_ext_type_app_p(al_car(al_cdr(F0)), xar_cur_evset(Stbl))))) of
                            true -> R2;
                            false -> F0
                        end;
                        false -> R2
                    end
                end
            end
        end
    end.

%% Extract normalized struct field specs using a local type-parameter set and no module context.
xar_struct_fields_with(Form, Stbl, Tpset) ->
    xar_struct_fields_ctx(Form, Stbl, Tpset, nil).

%% Extract normalized struct field specs by deriving the type- and effect-parameter sets from the struct header.
xar_struct_fields(Form, Stbl) ->
    {values, _Sym, _Raw, Tps} = xar_split_type_hdr(al_car(al_cdr(Form))),
    Tpset = xar_tparam_strs_to_set(xar_value_tparams(Tps), #{}),
    StblTp = xar_stbl_with_hdr_params(Stbl, Tpset, Tps),
    xar_struct_fields_with(Form, StblTp, Tpset).

%% Strip optional type annotations from struct/variant field specs, returning bare field name symbols.
xar_field_names_loop(Fields, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            {values, Fnm, _Has, _Ty} = xar_split_typed_item(al_car(Fields)),
            xar_field_names_loop(al_cdr(Fields), al_cons(Fnm, Acc))
    end.

%% Extract raw field type expressions (`nil` for untyped or type-parameterized fields) from struct/variant specs.
xar_field_tys_loop(Fields, Tpset, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            {values, _Fnm, HasTy, Ty} = xar_split_typed_item(al_car(Fields)),
            Keep = case al_truthy(HasTy) of
                true ->
                    case (not is_atom(Ty)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (Tpset =:= nil orelse Tpset =:= []) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    begin
                                        {values, _Isb, Nm} = xar_strip_bang(string:lowercase(al_str(Ty))),
                                        (not maps:is_key(Nm, Tpset))
                                    end
                            end
                    end;
                false -> nil
            end,
            xar_field_tys_loop(
                al_cdr(Fields),
                Tpset,
                al_cons(case al_truthy(Keep) of
                    true -> Ty;
                    false -> nil
                end, Acc)
            )
    end.

%% Peel leading `(requires ...)`, `(ensures ...)`, and `(decreases ...)` contract clauses off a
%% function body.
xar_split_contracts_loop(Forms, ReqsRev, EnsRev, DecsRev) ->
    case ((is_list(Forms) andalso Forms =/= []) andalso
        al_pairp(al_cdr(Forms)) andalso
        al_pairp(al_car(Forms)) andalso
        al_truthy(xar_proper_list_p(al_car(Forms))) andalso
        is_atom(al_car(al_car(Forms)))) of
        true ->
            Hn = string:lowercase(al_str(al_car(al_car(Forms)))),
            case (Hn =:= "requires") of
                true -> xar_split_contracts_loop(
                    al_cdr(Forms),
                    xar_rev_append(al_cdr(al_car(Forms)), ReqsRev),
                    EnsRev,
                    DecsRev
                );
                false -> case (Hn =:= "ensures") of
                    true -> xar_split_contracts_loop(
                        al_cdr(Forms),
                        ReqsRev,
                        xar_rev_append(al_cdr(al_car(Forms)), EnsRev),
                        DecsRev
                    );
                    false -> case (Hn =:= "decreases") of
                        true -> xar_split_contracts_loop(
                            al_cdr(Forms),
                            ReqsRev,
                            EnsRev,
                            xar_rev_append(al_cdr(al_car(Forms)), DecsRev)
                        );
                        false -> {values, lists:reverse(ReqsRev), lists:reverse(EnsRev), lists:reverse(DecsRev), Forms}
                    end
                end
            end;
        false ->
            {values, lists:reverse(ReqsRev), lists:reverse(EnsRev), lists:reverse(DecsRev), case (Forms =:= nil orelse Forms =:= []) of
    true -> [nil];
    false -> Forms
end}
    end.

%% Recognize the twelve static capability/effect names (`io`, `fs-ro`, `fs-rw`, `fs`, `net`, `exec`,
%% `actors`, `jit`, `try`, `dyn`, `ffi`, `pure`).
xar_cap_name_valid_p(Low) ->
    ((Low =:= "io") orelse
        (Low =:= "fs-ro") orelse
        (Low =:= "fs-rw") orelse
        (Low =:= "fs") orelse
        (Low =:= "net") orelse
        (Low =:= "exec") orelse
        (Low =:= "actors") orelse
        (Low =:= "jit") orelse
        (Low =:= "try") orelse
        (Low =:= "dyn") orelse
        (Low =:= "ffi") orelse
        (Low =:= "pure")).

%% Validate a single static `!cap` capability annotation symbol.
xar_cap_sym_valid_p(X) ->
    case is_atom(X) of
        true ->
            begin
                S = al_str(X),
                case (al_len(S) > 1) of
                    true ->
                        case (al_at(S, 0) =:= 33) of
                            true ->
                                xar_cap_name_valid_p(string:lowercase(al_sub(S, 1, al_len(S))));
                            false -> nil
                        end;
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Validate a single `!`-prefixed capability or declared effect-variable symbol in a `def` header.
xar_cap_sym_valid_ev_p(X, Evset) ->
    case xar_cap_sym_valid_p(X) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((not (Evset =:= nil orelse Evset =:= [])) andalso
                is_atom(X) andalso
                maps:is_key(string:lowercase(al_str(X)), Evset))
    end.

%% Validate that every element of a capability list `(!io !fs ...)` is a valid static capability symbol.
% -spec xar_cap_list_valid_p(any()) -> boolean().
xar_cap_list_valid_p(Xs) ->
    case al_truthy(xar_proper_list_p(Xs)) of
        true ->
            xar_all_p(Xs, fun xar_cap_sym_valid_p/1);
        false -> nil
    end.

%% Validate that every element of a capability/effect list is a static capability or declared effect variable.
% -spec xar_cap_list_valid_ev_p(any(), any()) -> boolean().
xar_cap_list_valid_ev_p(Xs, Evset) ->
    case al_truthy(xar_proper_list_p(Xs)) of
        true ->
            xar_all_p(Xs, fun(X) -> xar_cap_sym_valid_ev_p(X, Evset) end);
        false -> nil
    end.

%% Check whether a form is a valid static capability spec (`!cap` or non-empty proper list `(!cap ...)`).
xar_cap_spec_valid_p(C0) ->
    case xar_cap_sym_valid_p(C0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(C0) andalso C0 =/= []) of
                true ->
                    case al_truthy(xar_proper_list_p(C0)) of true -> xar_cap_list_valid_p(C0); false -> nil end;
                false -> nil
            end
    end.

%% Check whether a form is a valid `def` capability/effect spec under the function's declared effect-variable set.
xar_cap_spec_valid_ev_p(C0, Evset) ->
    case xar_cap_sym_valid_ev_p(C0, Evset) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(C0) andalso C0 =/= []) of
                true ->
                    case al_truthy(xar_proper_list_p(C0)) of
                        true ->
                            xar_cap_list_valid_ev_p(C0, Evset);
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Validate a single `!`-prefixed effect/capability symbol in `(fn (A ...) R eff)` type position.
xar_eff_sym_valid_p(X) ->
    case is_atom(X) of
        true ->
            begin
                S = al_str(X),
                ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33))
            end;
        false -> nil
    end.

%% Check whether a form is a valid 3rd-argument `(fn ...)` effect spec (`()`, `!pure`, `!cap`, `!e`, or `(!cap !e ...)`).
xar_eff_spec_valid_p(C0) ->
    case (C0 =:= nil orelse C0 =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xar_eff_sym_valid_p(C0) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (is_list(C0) andalso C0 =/= []) of
                        true ->
                            case al_truthy(xar_proper_list_p(C0)) of
                                true ->
                                    xar_all_p(C0, fun xar_eff_sym_valid_p/1);
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Return true if a capability spec denotes pure-only (`!pure` or `(!pure ...)`).
xar_cap_spec_pure_p(C0) ->
    case is_atom(C0) of
        true -> (string:lowercase(al_str(C0)) =:= "!pure");
        false -> case ((is_list(C0) andalso C0 =/= []) andalso al_truthy(xar_proper_list_p(C0))) of
            true -> xar_all_p(C0, fun(X) -> (is_atom(X) andalso (string:lowercase(al_str(X)) =:= "!pure")) end);
            false -> nil
        end
    end.

%% Peel an optional static capability or declared effect-variable spec from a function header when followed by a body.
xar_split_defun_cap_ev(Rest, Evset) ->
    case ((is_list(Rest) andalso Rest =/= []) andalso al_pairp(al_cdr(Rest))) of
        true ->
            C0 = al_car(Rest),
            case al_truthy(xar_cap_spec_valid_ev_p(C0, Evset)) of
                true -> {values, true, C0, al_cdr(Rest)};
                false -> {values, nil, nil, Rest}
            end;
        false -> {values, nil, nil, Rest}
    end.

%% Peel an optional static capability annotation (`!io` or `(!io !fs)`) from a function's header when
%% followed by a body.
xar_split_defun_cap(Rest) ->
    xar_split_defun_cap_ev(Rest, nil).

%% Format a multi-capability spec list back into `(!a !b)` text for rendered doc comments.
xar_fmt_cap_spec_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> ("(" ++ string_join(lists:reverse(Acc), " ") ++ ")");
        false -> xar_fmt_cap_spec_list(al_cdr(Xs), al_cons(al_str(al_car(Xs)), Acc))
    end.

%% Render a single or list capability spec as readable Alien text for header comments.
xar_fmt_cap_spec(C0) ->
    case is_atom(C0) of
        true -> al_str(C0);
        false -> case (is_list(C0) andalso C0 =/= []) of
            true -> xar_fmt_cap_spec_list(C0, nil);
            false -> ""
        end
    end.

%% Split a refined return type `(T pred)` from a compound type expression while honoring local type parameters.
xar_split_ret_refinement_tp(Rawret, Stbl, Tpset, ModCtx) ->
    case ((is_list(Rawret) andalso Rawret =/= []) andalso
        al_truthy(xar_proper_list_p(Rawret)) andalso
        al_pairp(al_cdr(Rawret)) andalso
        al_null(al_cdr(al_cdr(Rawret)))) of
        true ->
            T0 = al_car(Rawret),
            P0 = al_car(al_cdr(Rawret)),
            case (P0 =:= result) of
                true -> {values, T0, true, P0};
                false -> case ((not (is_list(P0) andalso P0 =/= [])) orelse
                    al_truthy(xar_is_type_expr_ctx_p(Rawret, Stbl, Tpset, ModCtx))) of
                    true -> {values, Rawret, nil, nil};
                    false -> {values, T0, true, P0}
                end
            end;
        false -> {values, Rawret, nil, nil}
    end.

%% Split a refined return type `(T pred)` from a compound type expression (such as `(list i64)`) in
%% function signatures.
xar_split_ret_refinement_ctx(Rawret, Stbl, ModCtx) ->
    xar_split_ret_refinement_tp(Rawret, Stbl, nil, ModCtx).

%% Top-level wrapper splitting a refined return type `(T pred)` without a module context.
xar_split_ret_refinement(Rawret, Stbl) ->
    xar_split_ret_refinement_ctx(Rawret, Stbl, nil).

%% Peel an optional `-> RetType` annotation off the start of a function's body forms.
xar_split_defun_body(Rest) ->
    case ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (al_car(Rest) =:= '->') andalso
        al_pairp(al_cdr(Rest)) andalso
        al_pairp(al_cdr(al_cdr(Rest)))) of
        true -> {values, true, al_car(al_cdr(Rest)), al_cdr(al_cdr(Rest))};
        false ->
            {values, nil, nil, case (Rest =:= nil orelse Rest =:= []) of
    true -> [nil];
    false -> Rest
end}
    end.

%% Parse a function header's optional return type, capability/effect spec (honoring declared `evset`), contract clauses, and body.
xar_split_defun_parts_ev(Rest, Evset) ->
    {values, HasRet, RetTy, AfterRet} = xar_split_defun_body(Rest),
    {values, HasCap, CapSpec, Rem} = xar_split_defun_cap_ev(AfterRet, Evset),
    {values, Reqs, Ens, Decs, Body} = xar_split_contracts_loop(Rem, nil, nil, nil),
    {values, HasRet, RetTy, HasCap, CapSpec, Reqs, Ens, Decs, Body}.

%% Parse a function header's optional return type, static capability spec, contract clauses
%% (`requires`/`ensures`/`decreases`), and body.
xar_split_defun_parts_ex(Rest) ->
    xar_split_defun_parts_ev(Rest, nil).

%% Parse a function's return type, contracts, and body while ignoring its capability annotation.
xar_split_defun_parts(Rest) ->
    {values, HasRet, RetTy, _Hc, _Cs, Reqs, Ens, Decs, Body} = xar_split_defun_parts_ex(Rest),
    {values, HasRet, RetTy, Reqs, Ens, Decs, Body}.

%% Push elements of a (possibly dotted) S-expression onto an explicit worklist stack for
%% tail-recursive traversal.
xar_push_list_rev(Xs, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xar_push_list_rev(al_cdr(Xs), al_cons(al_car(Xs), Stk));
            false -> al_cons(Xs, Stk)
        end
    end.

%% Test whether a callee name is an mmap, Unix-socket, or streaming subprocess pipe I/O primitive
%% counted in the render summary banner.
xar_is_io_builtin_p(Hn) ->
    ((Hn =:= "mmap-file") orelse
        (Hn =:= "unix-listen") orelse
        (Hn =:= "unix-accept") orelse
        (Hn =:= "unix-connect") orelse
        (Hn =:= "unix-read-line") orelse
        (Hn =:= "unix-write") orelse
        (Hn =:= "unix-close") orelse
        (Hn =:= "proc-spawn") orelse
        (Hn =:= "proc-write") orelse
        (Hn =:= "proc-read-line") orelse
        (Hn =:= "proc-wait")).

%% Tail-recursive AST walk counting effectful primitives (`sys-exec`, JIT, `spawn`, `pmap`,
%% mmap/socket I/O) outside quotes.
xar_prescan_expr_loop(Stk, Sx, Jt, Sp, Pm, Io) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> {values, Sx, Jt, Sp, Pm, Io};
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(E) andalso E =/= [])) of
                true -> xar_prescan_expr_loop(Rem, Sx, Jt, Sp, Pm, Io);
                false ->
                    Hd = al_car(E),
                    case (not is_atom(Hd)) of
                        true -> xar_prescan_expr_loop(xar_push_list_rev(E, Rem), Sx, Jt, Sp, Pm, Io);
                        false ->
                            Hn = al_str(Hd),
                            case al_truthy(xar_str_eq2(Hn, "quote", "__xa_vec_lit")) of
                                true -> xar_prescan_expr_loop(Rem, Sx, Jt, Sp, Pm, Io);
                                false ->
                                    Nsx = case (Hn =:= "sys-exec") of
                                        true -> al_wrap((Sx + 1));
                                        false -> Sx
                                    end,
                                    Njt = case ((Hn =:= "xa-jit-call") orelse
                                        (Hn =:= "xa-jit-sandbox") orelse
                                        (Hn =:= "xa-jit-sandbox-stats") orelse
                                        (Hn =:= "xa-jit-sandbox-isolated")) of
                                        true -> al_wrap((Jt + 1));
                                        false -> Jt
                                    end,
                                    Nsp = case (Hn =:= "spawn") of
                                        true -> al_wrap((Sp + 1));
                                        false -> Sp
                                    end,
                                    Npm = case (Hn =:= "pmap") of
                                        true -> al_wrap((Pm + 1));
                                        false -> Pm
                                    end,
                                    Nio = case al_truthy(xar_is_io_builtin_p(Hn)) of
                                        true -> al_wrap((Io + 1));
                                        false -> Io
                                    end,
                                    xar_prescan_expr_loop(xar_push_list_rev(al_cdr(E), Rem), Nsx, Njt, Nsp, Npm, Nio)
                            end
                    end
            end
    end.

%% Check whether any field of a `data` variant sanitizes to a candidate JS/TS discriminant property
%% name.
xar_data_fields_have_name_p(Fields, Target, Kw) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> nil;
        false ->
            {values, Fsym, _Has, _Ty} = xar_split_typed_item(al_car(Fields)),
            Fnm = xar_sanitize_ident(al_str(Fsym), "js", Kw),
            case (Fnm =:= Target) of
                true -> true;
                false -> xar_data_fields_have_name_p(al_cdr(Fields), Target, Kw)
            end
    end.

%% Check whether any variant of an ADT already uses a candidate discriminant property name.
xar_data_variants_have_field_p(Variants, Target, Kw) ->
    case (not (is_list(Variants) andalso Variants =/= [])) of
        true -> nil;
        false ->
            V = al_car(Variants),
            case ((is_list(V) andalso V =/= []) andalso
                al_truthy(xar_data_fields_have_name_p(al_cdr(V), Target, Kw))) of
                true -> true;
                false -> xar_data_variants_have_field_p(al_cdr(Variants), Target, Kw)
            end
    end.

%% Prepend `_` to the JS/TS ADT discriminant tag (`tag`, `_tag`, ...) until it avoids every variant
%% field name.
xar_data_pick_dtag_loop(Variants, Cand, Kw) ->
    case al_truthy(xar_data_variants_have_field_p(Variants, Cand, Kw)) of
        true -> xar_data_pick_dtag_loop(Variants, ("_" ++ Cand), Kw);
        false -> Cand
    end.

%% Choose a collision-free discriminant property name (`tag` by default) for a JS/TS tagged-union ADT.
xar_data_pick_dtag(Variants) ->
    xar_data_pick_dtag_loop(Variants, "tag", xar_kw_js()).

%% Mark which variant fields recursively reference the enclosing ADT so Rust rendering wraps them in
%% `Box<T>`.
xar_data_self_flags(Fields, Tlow, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            {values, _Fsym, HasTy, Ty} = xar_split_typed_item(al_car(Fields)),
            IsSelf = case al_truthy(HasTy) of
                true ->
                    ((is_atom(Ty) andalso (string:lowercase(al_str(Ty)) =:= Tlow)) orelse
                        ((is_list(Ty) andalso Ty =/= []) andalso
                            is_atom(al_car(Ty)) andalso
                            (string:lowercase(al_str(al_car(Ty))) =:= Tlow)));
                false -> nil
            end,
            xar_data_self_flags(al_cdr(Fields), Tlow, al_cons(IsSelf, Acc))
    end.

%% Record the original spelling only for tokens that contribute to the casing map.
% local
% -spec xar_decl_case_put(string(), integer(), integer(), map()) -> map().
xar_decl_case_put(Src, Start, End, Cases) ->
    Tok = al_sub(Src, Start, End),
    al_put(Cases, string:lowercase(Tok), Tok).

%% Single-pass raw-source scanner capturing original declaration casing of `data`, `struct`, and
%% variant names before reader case-folding.
% local
% -spec xar_scan_decl_cases_loop(string(), integer(), integer(), integer(), integer(), boolean(), boolean(), map()) -> map().
xar_scan_decl_cases_loop(Src, Idx, N, Depth, Kind, Inmod, Quoted, Cases) ->
    P = xar_skip_ws(Src, Idx, N),
    case (P >= N) of
        true -> Cases;
        false ->
            Cc = al_at(Src, P),
            DTop = case al_truthy(Inmod) of
                true -> 2;
                false -> 1
            end,
            DHdr = case al_truthy(Inmod) of
                true -> 3;
                false -> 2
            end,
            case (Cc =:= 39) of
                true -> xar_scan_decl_cases_loop(
                    Src,
                    al_wrap((P + 1)),
                    N,
                    Depth,
                    Kind,
                    Inmod,
                    case (Depth =:= 0) of
                        true -> true;
                        false -> Quoted
                    end,
                    Cases
                );
                false -> case (Cc =:= 34) of
                    true -> End = xar_cs_skip_str(Src, al_wrap((P + 1)), N),
                    Nkind = case ((Depth =:= DTop) andalso ((Kind =:= 1) orelse (Kind =:= 2) orelse (Kind =:= 3))) of
                        true -> 0;
                        false -> Kind
                    end,
                    xar_scan_decl_cases_loop(Src, End, N, Depth, Nkind, Inmod, nil, Cases);
                    false -> case ((Cc =:= 35) andalso (al_wrap((P + 1)) < N) andalso (al_at(Src, al_wrap((P + 1))) =:= 40)) of
                        true -> case (Depth =:= 0) of
                            true ->
                                xar_scan_decl_cases_loop(
                                    Src,
                                    xar_fast_skip_sexpr(Src, al_wrap((P + 2)), N, 1),
                                    N,
                                    0,
                                    0,
                                    nil,
                                    nil,
                                    Cases
                                );
                            false ->
                                Nkind_1 = case ((Depth =:= DTop) andalso (Kind =:= 4)) of
                                    true -> 6;
                                    false -> case ((Depth =:= DTop) andalso ((Kind =:= 1) orelse (Kind =:= 2) orelse (Kind =:= 3))) of
                                        true -> 0;
                                        false -> Kind
                                    end
                                end,
                                xar_scan_decl_cases_loop(Src, al_wrap((P + 2)), N, al_wrap((Depth + 1)), Nkind_1, Inmod, nil, Cases)
                        end;
                        false -> case (Cc =:= 40) of
                            true -> case ((Depth =:= 0) andalso al_truthy(Quoted)) of
                                true ->
                                    xar_scan_decl_cases_loop(
                                        Src,
                                        xar_fast_skip_sexpr(Src, al_wrap((P + 1)), N, 1),
                                        N,
                                        0,
                                        0,
                                        nil,
                                        nil,
                                        Cases
                                    );
                                false ->
                                    Nkind_2 = case (Depth =:= 0) of
                                        true -> 1;
                                        false -> case ((Depth =:= 1) andalso (Kind =:= 11)) of
                                            true -> 1;
                                            false -> case ((Depth =:= DTop) andalso (Kind =:= 2)) of
                                                true -> 7;
                                                false -> case ((Depth =:= DTop) andalso (Kind =:= 3)) of
                                                    true -> 8;
                                                    false -> case ((Depth =:= DTop) andalso (Kind =:= 4)) of
                                                        true -> 5;
                                                        false -> case ((Depth =:= DTop) andalso ((Kind =:= 1) orelse (Kind =:= 2) orelse (Kind =:= 3))) of
                                                            true -> 0;
                                                            false -> case ((Depth =:= DHdr) andalso (Kind =:= 5)) of
                                                                true -> 6;
                                                                false -> Kind
                                                            end
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end,
                                    xar_scan_decl_cases_loop(Src, al_wrap((P + 1)), N, al_wrap((Depth + 1)), Nkind_2, Inmod, nil, Cases)
                            end;
                            false -> case (Cc =:= 41) of
                                true -> case (Depth =< 0) of
                                    true -> xar_scan_decl_cases_loop(Src, al_wrap((P + 1)), N, 0, 0, nil, nil, Cases);
                                    false ->
                                        Nd = al_wrap((Depth - 1)),
                                        Ninmod = case (Nd =:= 0) of
                                            true -> nil;
                                            false -> Inmod
                                        end,
                                        NdTop = case al_truthy(Ninmod) of
                                            true -> 2;
                                            false -> 1
                                        end,
                                        Nkind_3 = case (Nd =:= 0) of
                                            true -> 0;
                                            false -> case (al_truthy(Ninmod) andalso (Nd =:= 1)) of
                                                true -> 11;
                                                false -> case ((Nd =:= NdTop) andalso
                                                    ((Kind =:= 5) orelse (Kind =:= 6) orelse (Kind =:= 7) orelse (Kind =:= 9))) of
                                                    true -> 4;
                                                    false -> Kind
                                                end
                                            end
                                        end,
                                        xar_scan_decl_cases_loop(Src, al_wrap((P + 1)), N, Nd, Nkind_3, Ninmod, nil, Cases)
                                end;
                                false -> End0 = xar_atom_end(Src, P, N, P),
                                End_1 = case (End0 =< P) of
                                    true -> al_wrap((P + 1));
                                    false -> End0
                                end,
                                case ((Depth =:= DTop) andalso (Kind =:= 1)) of
                                    true -> Low = string:lowercase(al_sub(Src, P, End_1)),
                                    Nk = case (Low =:= "data") of
                                        true -> 2;
                                        false -> case ((Low =:= "struct") orelse
                                            (Low =:= "defstruct") orelse
                                            (Low =:= "type") orelse
                                            (Low =:= "newtype") orelse
                                            (Low =:= "trait")) of
                                            true -> 3;
                                            false -> case ((Depth =:= 1) andalso (Low =:= "module")) of
                                                true -> 10;
                                                false -> 0
                                            end
                                        end
                                    end,
                                    case (Nk =:= 0) of
                                        true ->
                                            xar_scan_decl_cases_loop(
                                                Src,
                                                xar_fast_skip_sexpr(Src, End_1, N, 1),
                                                N,
                                                case al_truthy(Inmod) of
                                                    true -> 1;
                                                    false -> 0
                                                end,
                                                case al_truthy(Inmod) of
                                                    true -> 11;
                                                    false -> 0
                                                end,
                                                Inmod,
                                                nil,
                                                Cases
                                            );
                                        false -> xar_scan_decl_cases_loop(Src, End_1, N, Depth, Nk, Inmod, nil, Cases)
                                    end;
                                    false -> case ((Depth =:= 1) andalso (Kind =:= 10)) of
                                        true -> xar_scan_decl_cases_loop(Src, End_1, N, Depth, 11, true, nil, Cases);
                                        false -> case ((Depth =:= DTop) andalso (Kind =:= 2)) of
                                            true -> xar_scan_decl_cases_loop(
                                                Src,
                                                End_1,
                                                N,
                                                Depth,
                                                4,
                                                Inmod,
                                                nil,
                                                xar_decl_case_put(Src, P, End_1, Cases)
                                            );
                                            false -> case ((Depth =:= DTop) andalso (Kind =:= 3)) of
                                                true -> xar_scan_decl_cases_loop(
                                                    Src,
                                                    xar_fast_skip_sexpr(Src, End_1, N, 1),
                                                    N,
                                                    case al_truthy(Inmod) of
                                                        true -> 1;
                                                        false -> 0
                                                    end,
                                                    case al_truthy(Inmod) of
                                                        true -> 11;
                                                        false -> 0
                                                    end,
                                                    Inmod,
                                                    nil,
                                                    xar_decl_case_put(Src, P, End_1, Cases)
                                                );
                                                false -> case ((Depth =:= DHdr) andalso (Kind =:= 7)) of
                                                    true -> xar_scan_decl_cases_loop(
                                                        Src,
                                                        End_1,
                                                        N,
                                                        Depth,
                                                        9,
                                                        Inmod,
                                                        nil,
                                                        xar_decl_case_put(Src, P, End_1, Cases)
                                                    );
                                                    false -> case ((Depth =:= DHdr) andalso (Kind =:= 8)) of
                                                        true -> xar_scan_decl_cases_loop(
                                                            Src,
                                                            xar_fast_skip_sexpr(Src, End_1, N, 2),
                                                            N,
                                                            case al_truthy(Inmod) of
                                                                true -> 1;
                                                                false -> 0
                                                            end,
                                                            case al_truthy(Inmod) of
                                                                true -> 11;
                                                                false -> 0
                                                            end,
                                                            Inmod,
                                                            nil,
                                                            xar_decl_case_put(Src, P, End_1, Cases)
                                                        );
                                                        false -> case ((Depth =:= DTop) andalso (Kind =:= 4)) of
                                                            true -> xar_scan_decl_cases_loop(
                                                                Src,
                                                                End_1,
                                                                N,
                                                                Depth,
                                                                4,
                                                                Inmod,
                                                                nil,
                                                                xar_decl_case_put(Src, P, End_1, Cases)
                                                            );
                                                            false -> case ((Depth =:= DHdr) andalso (Kind =:= 5)) of
                                                                true -> xar_scan_decl_cases_loop(
                                                                    Src,
                                                                    End_1,
                                                                    N,
                                                                    Depth,
                                                                    6,
                                                                    Inmod,
                                                                    nil,
                                                                    xar_decl_case_put(Src, P, End_1, Cases)
                                                                );
                                                                false -> xar_scan_decl_cases_loop(Src, End_1, N, Depth, Kind, Inmod, nil, Cases)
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

%% Build a lowercased-to-original-case map for type and variant declarations from raw Alien source
%% text.
xar_scan_decl_cases(Src) ->
    case ((Src =:= nil orelse Src =:= []) orelse (not is_list(Src))) of
        true -> #{};
        false ->
            N = al_len(Src),
            xar_scan_decl_cases_loop(Src, xar_skip_shebang(Src, N), N, 0, 0, nil, nil, #{})
    end.

%% Advance past leading `;` comment delimiters so extracted docblock text begins at the comment body.
xar_doc_strip_semi(S, I, End) ->
    case ((I < End) andalso (al_at(S, I) =:= 59)) of
        true -> xar_doc_strip_semi(S, al_wrap((I + 1)), End);
        false -> I
    end.

%% Trim trailing CR bytes from CRLF comment lines so scanned docblocks stay LF-normalized.
xar_doc_strip_cr(S, I, End) ->
    case ((End > I) andalso (al_at(S, al_wrap((End - 1))) =:= 13)) of
        true -> xar_doc_strip_cr(S, I, al_wrap((End - 1)));
        false -> End
    end.

%% Detect decorative divider lines (`===`, `---`, `***`, etc.) so section rules never attach as docblocks.
xar_doc_divider_loop(S, I, N, Cnt) ->
    case (I >= N) of
        true -> (Cnt >= 3);
        false ->
            C = al_at(S, I),
            case ((C =:= 32) orelse (C =:= 9)) of
                true -> xar_doc_divider_loop(S, al_wrap((I + 1)), N, Cnt);
                false -> case ((C =:= 61) orelse
                    (C =:= 45) orelse
                    (C =:= 95) orelse
                    (C =:= 42) orelse
                    (C =:= 126) orelse
                    (C =:= 35)) of
                    true -> xar_doc_divider_loop(S, al_wrap((I + 1)), N, al_wrap((Cnt + 1)));
                    false -> nil
                end
            end
    end.

%% Strip comment delimiters and one optional space from a comment line, resetting pending lines on divider banners.
xar_doc_add_comment_line(Src, I, End, Pending) ->
    E = xar_doc_strip_cr(Src, I, End),
    S0 = xar_doc_strip_semi(Src, I, E),
    S1 = case ((S0 < E) andalso (al_at(Src, S0) =:= 32)) of
        true -> al_wrap((S0 + 1));
        false -> S0
    end,
    Line = al_sub(Src, S1, E),
    case al_truthy(xar_doc_divider_loop(Line, 0, al_len(Line), 0)) of
        true -> nil;
        false -> al_cons(Line, Pending)
    end.

%% Tail-recursively check whether a slice contains only spaces, tabs, or CR bytes for docblock trimming.
xar_doc_blank_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            C = al_at(S, I),
            case ((C =:= 32) orelse (C =:= 9) orelse (C =:= 13)) of
                true -> xar_doc_blank_loop(S, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% Check whether a scanned docblock line is whitespace-only so outer blank lines can be stripped.
xar_doc_blank_line_p(S) ->
    xar_doc_blank_loop(S, 0, al_len(S)).

%% Drop leading blank lines from an accumulated docblock line list before finalizing it.
xar_doc_trim_head(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(xar_doc_blank_line_p(al_car(Xs))) of
            true -> xar_doc_trim_head(al_cdr(Xs));
            false -> Xs
        end
    end.

%% Trim outer blank lines and restore top-to-bottom order for a collected docblock, returning nil if empty.
xar_doc_finalize(Pending) ->
    T1 = xar_doc_trim_head(Pending),
    case (T1 =:= nil orelse T1 =:= []) of
        true -> nil;
        false -> xar_doc_trim_head(lists:reverse(T1))
    end.

%% Finalize pending docblock lines and store them under a form's positional key when non-empty.
xar_doc_put(Docmap, Key, Pending) ->
    Lines = xar_doc_finalize(Pending),
    case (Lines =:= nil orelse Lines =:= []) of
        true -> Docmap;
        false -> al_put(Docmap, Key, Lines)
    end.

%% Advance past whitespace and comments at docblock-eligible depths, collecting contiguous comment lines and resetting on blank lines.
xar_doc_skip_ws(Src, I, N, AtBol, Pending) ->
    case (I >= N) of
        true -> {values, N, Pending};
        false ->
            Cc = al_at(Src, I),
            case ((Cc =:= 32) orelse (Cc =:= 9) orelse (Cc =:= 13) orelse (Cc =:= 11) orelse (Cc =:= 12)) of
                true -> xar_doc_skip_ws(Src, al_wrap((I + 1)), N, AtBol, Pending);
                false -> case (Cc =:= 10) of
                    true -> xar_doc_skip_ws(
                        Src,
                        al_wrap((I + 1)),
                        N,
                        true,
                        case al_truthy(AtBol) of
                            true -> nil;
                            false -> Pending
                        end
                    );
                    false -> case (Cc =:= 59) of
                        true -> Nl = bytes_find_byte(Src, al_wrap((I + 1)), 10),
                        End = case (Nl < 0) of
                            true -> N;
                            false -> Nl
                        end,
                        Nxt = case (Nl < 0) of
                            true -> N;
                            false -> al_wrap((Nl + 1))
                        end,
                        Npend = case al_truthy(AtBol) of
                            true -> xar_doc_add_comment_line(Src, I, End, Pending);
                            false -> Pending
                        end,
                        xar_doc_skip_ws(Src, Nxt, N, true, Npend);
                        false -> {values, I, Pending}
                    end
                end
            end
    end.

%% Walk raw Alien source tracking paren depth and top-level `(module ...)` state to index contiguous docblocks
%% under `t:<idx>` (top-level) and `m:<mod>:<subidx>` (module-level) positional keys.
xar_scan_docblocks_loop(Src, Idx, N, Depth, ModSt, TopIdx, SubIdx, Quoted, AtBol, Pending, Docmap) ->
    CollectP = ((not al_truthy(Quoted)) andalso ((Depth =:= 0) orelse ((Depth =:= 1) andalso (ModSt =:= 3)))),
    {values, P, Pend} = case al_truthy(CollectP) of
        true -> xar_doc_skip_ws(Src, Idx, N, AtBol, Pending);
        false -> {values, xar_skip_ws(Src, Idx, N), nil}
    end,
    case (P >= N) of
        true -> Docmap;
        false ->
            Cc = al_at(Src, P),
            case ((Cc =:= 39) orelse (Cc =:= 96) orelse (Cc =:= 44)) of
                true -> Step = case ((Cc =:= 44) andalso (al_wrap((P + 1)) < N) andalso (al_at(Src, al_wrap((P + 1))) =:= 64)) of
                    true -> 2;
                    false -> 1
                end,
                Nmod = case ((Depth =:= 1) andalso ((ModSt =:= 1) orelse (ModSt =:= 2))) of
                    true -> 0;
                    false -> ModSt
                end,
                Nq = case ((Depth =:= 0) orelse ((Depth =:= 1) andalso (ModSt =:= 3))) of
                    true -> true;
                    false -> Quoted
                end,
                xar_scan_docblocks_loop(
                    Src,
                    al_wrap((P + Step)),
                    N,
                    Depth,
                    Nmod,
                    TopIdx,
                    SubIdx,
                    Nq,
                    nil,
                    nil,
                    Docmap
                );
                false -> case (Cc =:= 34) of
                    true -> Nxt = xar_cs_skip_str(Src, al_wrap((P + 1)), N),
                    Nmod_1 = case ((Depth =:= 1) andalso ((ModSt =:= 1) orelse (ModSt =:= 2))) of
                        true -> 0;
                        false -> ModSt
                    end,
                    Ntop = case (Depth =:= 0) of
                        true -> al_wrap((TopIdx + 1));
                        false -> TopIdx
                    end,
                    Nsub = case ((Depth =:= 1) andalso (ModSt =:= 3)) of
                        true -> al_wrap((SubIdx + 1));
                        false -> SubIdx
                    end,
                    xar_scan_docblocks_loop(Src, Nxt, N, Depth, Nmod_1, Ntop, Nsub, nil, nil, nil, Docmap);
                    false -> case ((Cc =:= 35) andalso (al_wrap((P + 1)) < N) andalso (al_at(Src, al_wrap((P + 1))) =:= 40)) of
                        true -> case (Depth =:= 0) of
                            true -> xar_scan_docblocks_loop(
                                Src,
                                xar_fast_skip_sexpr(Src, al_wrap((P + 2)), N, 1),
                                N,
                                0,
                                0,
                                al_wrap((TopIdx + 1)),
                                0,
                                nil,
                                nil,
                                nil,
                                Docmap
                            );
                            false -> case ((Depth =:= 1) andalso (ModSt =:= 3)) of
                                true -> xar_scan_docblocks_loop(
                                    Src,
                                    xar_fast_skip_sexpr(Src, al_wrap((P + 2)), N, 1),
                                    N,
                                    1,
                                    3,
                                    TopIdx,
                                    al_wrap((SubIdx + 1)),
                                    nil,
                                    nil,
                                    nil,
                                    Docmap
                                );
                                false -> Nmod_2 = case ((Depth =:= 1) andalso ((ModSt =:= 1) orelse (ModSt =:= 2))) of
                                    true -> 0;
                                    false -> ModSt
                                end,
                                xar_scan_docblocks_loop(
                                    Src,
                                    al_wrap((P + 2)),
                                    N,
                                    al_wrap((Depth + 1)),
                                    Nmod_2,
                                    TopIdx,
                                    SubIdx,
                                    nil,
                                    nil,
                                    nil,
                                    Docmap
                                )
                            end
                        end;
                        false -> case (Cc =:= 40) of
                            true -> case (Depth =:= 0) of
                                true -> case al_truthy(Quoted) of
                                    true ->
                                        xar_scan_docblocks_loop(
                                            Src,
                                            xar_fast_skip_sexpr(Src, al_wrap((P + 1)), N, 1),
                                            N,
                                            0,
                                            0,
                                            al_wrap((TopIdx + 1)),
                                            0,
                                            nil,
                                            nil,
                                            nil,
                                            Docmap
                                        );
                                    false ->
                                        Dm2 = xar_doc_put(Docmap, ("t:" ++ al_str(TopIdx)), Pend),
                                        xar_scan_docblocks_loop(Src, al_wrap((P + 1)), N, 1, 1, TopIdx, 0, nil, nil, nil, Dm2)
                                end;
                                false -> case ((Depth =:= 1) andalso (ModSt =:= 3)) of
                                    true -> Dm2_1 = case al_truthy(Quoted) of
                                        true -> Docmap;
                                        false -> xar_doc_put(Docmap, ("m:" ++ al_str(TopIdx) ++ ":" ++ al_str(SubIdx)), Pend)
                                    end,
                                    xar_scan_docblocks_loop(
                                        Src,
                                        xar_fast_skip_sexpr(Src, al_wrap((P + 1)), N, 1),
                                        N,
                                        1,
                                        3,
                                        TopIdx,
                                        al_wrap((SubIdx + 1)),
                                        nil,
                                        nil,
                                        nil,
                                        Dm2_1
                                    );
                                    false -> Nmod_3 = case ((Depth =:= 1) andalso ((ModSt =:= 1) orelse (ModSt =:= 2))) of
                                        true -> 0;
                                        false -> ModSt
                                    end,
                                    xar_scan_docblocks_loop(
                                        Src,
                                        al_wrap((P + 1)),
                                        N,
                                        al_wrap((Depth + 1)),
                                        Nmod_3,
                                        TopIdx,
                                        SubIdx,
                                        nil,
                                        nil,
                                        nil,
                                        Docmap
                                    )
                                end
                            end;
                            false -> case (Cc =:= 41) of
                                true -> case (Depth =< 0) of
                                    true -> xar_scan_docblocks_loop(Src, al_wrap((P + 1)), N, 0, 0, TopIdx, 0, nil, nil, nil, Docmap);
                                    false -> case (Depth =:= 1) of
                                        true -> xar_scan_docblocks_loop(
                                            Src,
                                            al_wrap((P + 1)),
                                            N,
                                            0,
                                            0,
                                            al_wrap((TopIdx + 1)),
                                            0,
                                            nil,
                                            nil,
                                            nil,
                                            Docmap
                                        );
                                        false -> case ((Depth =:= 2) andalso (ModSt =:= 3)) of
                                            true -> xar_scan_docblocks_loop(
                                                Src,
                                                al_wrap((P + 1)),
                                                N,
                                                1,
                                                3,
                                                TopIdx,
                                                al_wrap((SubIdx + 1)),
                                                nil,
                                                nil,
                                                nil,
                                                Docmap
                                            );
                                            false -> xar_scan_docblocks_loop(
                                                Src,
                                                al_wrap((P + 1)),
                                                N,
                                                al_wrap((Depth - 1)),
                                                ModSt,
                                                TopIdx,
                                                SubIdx,
                                                nil,
                                                nil,
                                                nil,
                                                Docmap
                                            )
                                        end
                                    end
                                end;
                                false -> End0 = xar_atom_end(Src, P, N, P),
                                End = case (End0 =< P) of
                                    true -> al_wrap((P + 1));
                                    false -> End0
                                end,
                                case (Depth =:= 0) of
                                    true -> xar_scan_docblocks_loop(Src, End, N, 0, 0, al_wrap((TopIdx + 1)), 0, nil, nil, nil, Docmap);
                                    false -> case ((Depth =:= 1) andalso (ModSt =:= 1)) of
                                        true -> Tok = al_sub(Src, P, End),
                                        Low = string:lowercase(Tok),
                                        case ((Low =:= "module") orelse (Tok =:= "|module|")) of
                                            true -> xar_scan_docblocks_loop(Src, End, N, 1, 2, TopIdx, 0, nil, nil, nil, Docmap);
                                            false ->
                                                xar_scan_docblocks_loop(
                                                    Src,
                                                    xar_fast_skip_sexpr(Src, End, N, 1),
                                                    N,
                                                    0,
                                                    0,
                                                    al_wrap((TopIdx + 1)),
                                                    0,
                                                    nil,
                                                    nil,
                                                    nil,
                                                    Docmap
                                                )
                                        end;
                                        false -> case ((Depth =:= 1) andalso (ModSt =:= 2)) of
                                            true -> xar_scan_docblocks_loop(Src, End, N, 1, 3, TopIdx, 0, nil, nil, nil, Docmap);
                                            false -> case ((Depth =:= 1) andalso (ModSt =:= 3)) of
                                                true -> xar_scan_docblocks_loop(Src, End, N, 1, 3, TopIdx, al_wrap((SubIdx + 1)), nil, nil, nil, Docmap);
                                                false -> xar_scan_docblocks_loop(Src, End, N, Depth, ModSt, TopIdx, SubIdx, nil, nil, nil, Docmap)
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

%% Build a positional docblock map from raw Alien source text, returning an empty map for non-string or nil input.
xar_scan_docblocks(Src) ->
    case ((Src =:= nil orelse Src =:= []) orelse (not is_list(Src))) of
        true -> #{};
        false ->
            N = al_len(Src),
            xar_scan_docblocks_loop(Src, xar_skip_shebang(Src, N), N, 0, 0, 0, 0, nil, true, nil, #{})
    end.

%% Compute the base PascalCase identifier for a type or variant, honoring original source casing when
%% scanned.
xar_pascal_base_for(Raw, Cases) ->
    Low = string:lowercase(Raw),
    Orig = begin
        C = case (Cases =:= nil orelse Cases =:= []) of
            true -> nil;
            false -> maps:get(Low, Cases, nil)
        end,
        case (C =:= nil orelse C =:= []) of
            true -> Raw;
            false -> C
        end
    end,
    xar_pascal_loop(Orig, 0, al_len(Orig), true, nil).

%% Record declared generic value type parameters (excluding `!e` effect vars) and their Python TypeVar names in the symbol table.
xar_add_tparams_map(Tps, Stbl) ->
    {values, Vtps, _Evs} = xar_partition_tparams(Tps),
    case (Vtps =:= nil orelse Vtps =:= []) of
        true -> Stbl;
        false ->
            {values, Tvars, _Tpm} = xar_disambig_tparams(Vtps, xar_kw_py(), nil),
            Old = maps:get("__all_tparams", Stbl, nil),
            M0 = case (Old =:= nil orelse Old =:= []) of
                true -> #{};
                false -> Old
            end,
            M1 = xar_tparam_strs_to_set(Vtps, M0),
            Oldv = maps:get("__all_tvar_names", Stbl, nil),
            V0 = case (Oldv =:= nil orelse Oldv =:= []) of
                true -> #{};
                false -> Oldv
            end,
            V1 = xar_tparam_strs_to_set(Tvars, V0),
            al_put(al_put(al_put(Stbl, "__all_tparams", M1), "__all_tvar_names", V1), "__has_generics", true)
    end.

%% Register generated `<struct>-<field>` getters and `<struct>-with-<field>` updaters in an inline
%% module's definition set.
xar_mod_add_struct_def_names(Mdefs, Slow, Fnames) ->
    case (Fnames =:= nil orelse Fnames =:= []) of
        true -> Mdefs;
        false ->
            Fn = string:lowercase(al_str(al_car(Fnames))),
            D1 = al_put(al_put(Mdefs, (Slow ++ "-" ++ Fn), true), (Slow ++ "-with-" ++ Fn), true),
            xar_mod_add_struct_def_names(D1, Slow, al_cdr(Fnames))
    end.

%% Register ADT variant constructors, `-p` predicates, and `<variant>-<field>` accessors in an inline
%% module's definition set.
xar_mod_add_data_var_defs(Mdefs, Variants) ->
    case (not (is_list(Variants) andalso Variants =/= [])) of
        true -> Mdefs;
        false ->
            V = al_car(Variants),
            case is_atom(V) of
                true -> Vlow = string:lowercase(al_str(V)),
                xar_mod_add_data_var_defs(al_put(al_put(Mdefs, Vlow, true), (Vlow ++ "-p"), true), al_cdr(Variants));
                false -> case ((is_list(V) andalso V =/= []) andalso is_atom(al_car(V))) of
                    true -> Vlow_1 = string:lowercase(al_str(al_car(V))),
                    Fnames = xar_field_names_loop(al_cdr(V), nil),
                    D0 = al_put(al_put(Mdefs, Vlow_1, true), (Vlow_1 ++ "-p"), true),
                    D1 = xar_mod_add_variant_field_defs(D0, Vlow_1, Fnames),
                    xar_mod_add_data_var_defs(D1, al_cdr(Variants));
                    false -> xar_mod_add_data_var_defs(Mdefs, al_cdr(Variants))
                end
            end
    end.

%% Register `<variant>-<field>` accessor names for one ADT variant in an inline module's definition
%% set.
xar_mod_add_variant_field_defs(Mdefs, Vlow, Fnames) ->
    case (Fnames =:= nil orelse Fnames =:= []) of
        true -> Mdefs;
        false ->
            Fn = string:lowercase(al_str(al_car(Fnames))),
            xar_mod_add_variant_field_defs(al_put(Mdefs, (Vlow ++ "-" ++ Fn), true), Vlow, al_cdr(Fnames))
    end.

%% Record an inline module's `(export ...)` symbols (or `*`/`:all` wildcard export) in the symbol
%% table.
xar_prescan_mod_exps(Args, Stbl, Mlow) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Stbl;
        false ->
            A = al_car(Args),
            case is_atom(A) of
                true ->
                    Low = string:lowercase(al_str(A)),
                    case al_truthy(xar_str_eq2(Low, "*", ":all")) of
                        true -> xar_prescan_mod_exps(al_cdr(Args), al_put(Stbl, ("__mod_exp_all_" ++ Mlow), true), Mlow);
                        false ->
                            Cur = maps:get(("__mod_exps_" ++ Mlow), Stbl, nil),
                            M1 = al_put(case (Cur =:= nil orelse Cur =:= []) of
    true -> #{};
    false -> Cur
end, Low, true),
                            xar_prescan_mod_exps(al_cdr(Args), al_put(Stbl, ("__mod_exps_" ++ Mlow), M1), Mlow)
                    end;
                false -> xar_prescan_mod_exps(al_cdr(Args), Stbl, Mlow)
            end
    end.

%% Add a lowercased value/function name to an inline module's `__mod_defs_<mod>` registry when inside
%% a module.
xar_mod_put_def(Stbl, ModPfx, SymLow) ->
    case (ModPfx =:= nil orelse ModPfx =:= []) of
        true -> Stbl;
        false ->
            Cur = maps:get(("__mod_defs_" ++ ModPfx), Stbl, nil),
            al_put(Stbl, ("__mod_defs_" ++ ModPfx), al_put(case (Cur =:= nil orelse Cur =:= []) of
    true -> #{};
    false -> Cur
end, SymLow, true))
    end.

%% Collect raw variant names of a `(data ...)` declaration in source order so renderers can emit
%% tag/class runtime dispatch checks across multi-impl trait forwarders.
xar_data_var_raws(Vs, Acc) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            V = al_car(Vs),
            xar_data_var_raws(
                al_cdr(Vs),
                case is_atom(V) of
                    true -> al_cons(al_str(V), Acc);
                    false -> case ((is_list(V) andalso V =/= []) andalso is_atom(al_car(V))) of
                        true -> al_cons(al_str(al_car(V)), Acc);
                        false -> Acc
                    end
                end
            )
    end.

%% Register every variant of a `data` ADT in the symbol table with its fields, owning ADT, recursion
%% flags, and PascalCase base.
xar_prescan_data_variants(Tlow, Variants, Stbl, Cases, ModPfx) ->
    case (not (is_list(Variants) andalso Variants =/= [])) of
        true -> Stbl;
        false ->
            V = al_car(Variants),
            case is_atom(V) of
                true -> Vraw = al_str(V),
                Vlow = string:lowercase(Vraw),
                Pbase = xar_pascal_base_for(Vraw, Cases),
                Key = case (ModPfx =:= nil orelse ModPfx =:= []) of
                    true -> Vlow;
                    false -> (ModPfx ++ "/" ++ Vlow)
                end,
                St00 = al_put(al_put(al_put(al_put(Stbl, Key, nil), ("__adt_" ++ Key), Tlow), ("__adt_self_" ++ Key), nil), ("__pascal_" ++ Key), Pbase),
                St0 = al_put(St00, (case (ModPfx =:= nil orelse ModPfx =:= []) of
    true -> "__top_type_";
    false -> "__mod_type_"
end ++ Key), true),
                xar_prescan_data_variants(Tlow, al_cdr(Variants), St0, Cases, ModPfx);
                false -> case ((is_list(V) andalso V =/= []) andalso is_atom(al_car(V))) of
                    true -> Vraw_1 = al_str(al_car(V)),
                    Vlow_1 = string:lowercase(Vraw_1),
                    Pbase_1 = xar_pascal_base_for(Vraw_1, Cases),
                    Fnames = xar_field_names_loop(al_cdr(V), nil),
                    Tkey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                        true -> Tlow;
                        false -> (ModPfx ++ "/" ++ Tlow)
                    end,
                    Ttps = maps:get(("__type_tparams_" ++ Tkey), Stbl, nil),
                    Ttpset = case (Ttps =:= nil orelse Ttps =:= []) of
                        true -> nil;
                        false -> xar_tparam_strs_to_set(Ttps, #{})
                    end,
                    Ftys = xar_field_tys_loop(al_cdr(V), Ttpset, nil),
                    Sflags = xar_data_self_flags(al_cdr(V), Tlow, nil),
                    Key_1 = case (ModPfx =:= nil orelse ModPfx =:= []) of
                        true -> Vlow_1;
                        false -> (ModPfx ++ "/" ++ Vlow_1)
                    end,
                    St00_1 = al_put(al_put(al_put(al_put(al_put(Stbl, Key_1, Fnames), ("__ftys_" ++ Key_1), Ftys), ("__adt_" ++ Key_1), Tlow), ("__adt_self_" ++ Key_1), Sflags), ("__pascal_" ++ Key_1), Pbase_1),
                    St0_1 = al_put(St00_1, (case (ModPfx =:= nil orelse ModPfx =:= []) of
    true -> "__top_type_";
    false -> "__mod_type_"
end ++ Key_1), true),
                    xar_prescan_data_variants(Tlow, al_cdr(Variants), St0_1, Cases, ModPfx);
                    false -> xar_prescan_data_variants(Tlow, al_cdr(Variants), Stbl, Cases, ModPfx)
                end
            end
    end.

%% Extract the `(impl ...)` form from a prescanned impl record vector `#(form impl-mod aliases unqual)`.
xar_impl_rec_form(R) ->
    case (is_tuple(R) andalso element(1, R) =:= al_vec) of
        true -> al_at(R, 0);
        false -> R
    end.

%% Extract the enclosing inline module name (or `nil`) from a prescanned impl record.
xar_impl_rec_mod(R) ->
    case (is_tuple(R) andalso element(1, R) =:= al_vec) of
        true -> al_at(R, 1);
        false -> nil
    end.

%% Extract the import-alias map from a prescanned impl record.
xar_impl_rec_al(R) ->
    case (is_tuple(R) andalso element(1, R) =:= al_vec) of
        true -> al_at(R, 2);
        false -> #{}
    end.

%% Extract the unqualified-import map from a prescanned impl record.
xar_impl_rec_uq(R) ->
    case (is_tuple(R) andalso element(1, R) =:= al_vec) of
        true -> al_at(R, 3);
        false -> #{}
    end.

%% Rebuild a scope env matching the module and import scope where impl record `r` was written.
xar_impl_rec_env(R, Env) ->
    al_vec([#{}, #{}, xar_env_kw(Env), xar_impl_rec_mod(R), xar_impl_rec_al(R), xar_impl_rec_uq(R)]).

%% Extract alias (`__al_*`) or unqualified-import (`__uq_*`) submaps from a prescan `mod-ctx` map.
% -spec xar_ctx_extract_pfx_loop(any(), any(), string(), integer(), any()) -> any().
xar_ctx_extract_pfx_loop(Ks, ModCtx, Pfx, Plen, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xar_ctx_extract_pfx_loop(
                al_cdr(Ks),
                ModCtx,
                Pfx,
                Plen,
                case ((al_len(K) > Plen) andalso (al_sub(K, 0, Plen) =:= Pfx)) of
                    true -> al_put(Acc, al_sub(K, Plen, al_len(K)), maps:get(K, ModCtx, nil));
                    false -> Acc
                end
            )
    end.

%% Extract the alias map (`alias -> mod`) from a prescan `mod-ctx`.
xar_ctx_aliases(ModCtx) ->
    case (ModCtx =:= nil orelse ModCtx =:= []) of
        true -> #{};
        false -> xar_ctx_extract_pfx_loop(maps:keys(ModCtx), ModCtx, "__al_", 5, #{})
    end.

%% Extract the unqualified-import map (`sym -> mod`) from a prescan `mod-ctx`.
xar_ctx_unqual(ModCtx) ->
    case (ModCtx =:= nil orelse ModCtx =:= []) of
        true -> #{};
        false -> xar_ctx_extract_pfx_loop(maps:keys(ModCtx), ModCtx, "__uq_", 5, #{})
    end.

%% Resolve a surface trait name (`Ord`, `m/Ord`, `o/Ord`, or a bare slash-containing trait `|S/a|`) to its canonical key.
% -spec xar_resolve_trait_key_raw(string(), any(), any(), any(), any()) -> string().
xar_resolve_trait_key_raw(Traw, Curmod, Aliases, Unqual, Stbl) ->
    Low = string:lowercase(Traw),
    UqM = case (Unqual =:= nil orelse Unqual =:= []) of
        true -> nil;
        false -> maps:get(Low, Unqual, nil)
    end,
    case ((not (Curmod =:= nil orelse Curmod =:= [])) andalso
        (not (Stbl =:= nil orelse Stbl =:= [])) andalso
        maps:is_key(("__trait_" ++ Curmod ++ "/" ++ Low), Stbl)) of
        true -> (Curmod ++ "/" ++ Low);
        false -> case ((not (UqM =:= nil orelse UqM =:= [])) andalso
            (not (Stbl =:= nil orelse Stbl =:= [])) andalso
            maps:is_key(("__trait_" ++ UqM ++ "/" ++ Low), Stbl)) of
            true -> (UqM ++ "/" ++ Low);
            false -> case ((not (Stbl =:= nil orelse Stbl =:= [])) andalso maps:is_key(("__trait_" ++ Low), Stbl)) of
                true -> Low;
                false -> N = al_len(Traw),
                Fsl = bytes_find_byte(Traw, 0, 47),
                Sl = xar_last_slash_loop(Traw, 0, N, -1),
                case ((Fsl > 0) andalso
                    (al_wrap((Fsl + 1)) < N) andalso
                    (not (Stbl =:= nil orelse Stbl =:= [])) andalso
                    al_truthy(begin
                        Pfx0 = string:lowercase(al_sub(Traw, 0, Fsl)),
                        Mem0 = string:lowercase(al_sub(Traw, al_wrap((Fsl + 1)), N)),
                        Tm0 = case (Aliases =:= nil orelse Aliases =:= []) of
                            true -> Pfx0;
                            false -> al_map_get_or(Aliases, Pfx0, Pfx0)
                        end,
                        maps:is_key(("__trait_" ++ Tm0 ++ "/" ++ Mem0), Stbl)
                    end)) of
                    true -> Pfx0_1 = string:lowercase(al_sub(Traw, 0, Fsl)),
                    Mem0_1 = string:lowercase(al_sub(Traw, al_wrap((Fsl + 1)), N)),
                    Tm0_1 = case (Aliases =:= nil orelse Aliases =:= []) of
                        true -> Pfx0_1;
                        false -> al_map_get_or(Aliases, Pfx0_1, Pfx0_1)
                    end,
                    (Tm0_1 ++ "/" ++ Mem0_1);
                    false -> case ((Sl > 0) andalso (al_wrap((Sl + 1)) < N)) of
                        true -> Pfx = string:lowercase(al_sub(Traw, 0, Sl)),
                        Mem = string:lowercase(al_sub(Traw, al_wrap((Sl + 1)), N)),
                        Tm = case (Aliases =:= nil orelse Aliases =:= []) of
                            true -> Pfx;
                            false -> al_map_get_or(Aliases, Pfx, Pfx)
                        end,
                        (Tm ++ "/" ++ Mem);
                        false -> case ((not (UqM =:= nil orelse UqM =:= [])) andalso
                            (not (Stbl =:= nil orelse Stbl =:= [])) andalso
                            al_truthy(xar_inline_mod_p(UqM, Stbl))) of
                            true -> (UqM ++ "/" ++ Low);
                            false -> Low
                        end
                    end
                end
            end
        end
    end.

%% Resolve a surface trait name in a rendering scope `env` to its canonical trait key.
% -spec xar_resolve_trait_key_env(string(), any(), any()) -> string().
xar_resolve_trait_key_env(Traw, Env, Stbl) ->
    case (Env =:= nil orelse Env =:= []) of
        true -> xar_resolve_trait_key_raw(Traw, nil, nil, nil, Stbl);
        false ->
            xar_resolve_trait_key_raw(
                Traw,
                xar_env_curmod(Env),
                xar_env_aliases(Env),
                xar_env_unqual(Env),
                Stbl
            )
    end.

%% Resolve a surface trait name in a prescan `mod-ctx` to its canonical trait key.
% -spec xar_resolve_trait_key_ctx(string(), any(), any()) -> string().
xar_resolve_trait_key_ctx(Traw, ModCtx, Stbl) ->
    case (ModCtx =:= nil orelse ModCtx =:= []) of
        true -> xar_resolve_trait_key_raw(Traw, nil, nil, nil, Stbl);
        false ->
            Low = string:lowercase(Traw),
            Cm = maps:get("__curmod", ModCtx, nil),
            UqM = maps:get(("__uq_" ++ Low), ModCtx, nil),
            case ((not (Cm =:= nil orelse Cm =:= [])) andalso
                (not (Stbl =:= nil orelse Stbl =:= [])) andalso
                maps:is_key(("__trait_" ++ Cm ++ "/" ++ Low), Stbl)) of
                true -> (Cm ++ "/" ++ Low);
                false -> case ((not (UqM =:= nil orelse UqM =:= [])) andalso
                    (not (Stbl =:= nil orelse Stbl =:= [])) andalso
                    maps:is_key(("__trait_" ++ UqM ++ "/" ++ Low), Stbl)) of
                    true -> (UqM ++ "/" ++ Low);
                    false -> case ((not (Stbl =:= nil orelse Stbl =:= [])) andalso maps:is_key(("__trait_" ++ Low), Stbl)) of
                        true -> Low;
                        false -> N = al_len(Traw),
                        Fsl = bytes_find_byte(Traw, 0, 47),
                        Sl = xar_last_slash_loop(Traw, 0, N, -1),
                        case ((Fsl > 0) andalso
                            (al_wrap((Fsl + 1)) < N) andalso
                            (not (Stbl =:= nil orelse Stbl =:= [])) andalso
                            al_truthy(begin
                                Pfx0 = string:lowercase(al_sub(Traw, 0, Fsl)),
                                Mem0 = string:lowercase(al_sub(Traw, al_wrap((Fsl + 1)), N)),
                                Tm0 = al_map_get_or(ModCtx, ("__al_" ++ Pfx0), Pfx0),
                                maps:is_key(("__trait_" ++ Tm0 ++ "/" ++ Mem0), Stbl)
                            end)) of
                            true -> Pfx0_1 = string:lowercase(al_sub(Traw, 0, Fsl)),
                            Mem0_1 = string:lowercase(al_sub(Traw, al_wrap((Fsl + 1)), N)),
                            Tm0_1 = al_map_get_or(ModCtx, ("__al_" ++ Pfx0_1), Pfx0_1),
                            (Tm0_1 ++ "/" ++ Mem0_1);
                            false -> case ((Sl > 0) andalso (al_wrap((Sl + 1)) < N)) of
                                true -> Pfx = string:lowercase(al_sub(Traw, 0, Sl)),
                                Mem = string:lowercase(al_sub(Traw, al_wrap((Sl + 1)), N)),
                                Tm = al_map_get_or(ModCtx, ("__al_" ++ Pfx), Pfx),
                                (Tm ++ "/" ++ Mem);
                                false -> case ((not (UqM =:= nil orelse UqM =:= [])) andalso
                                    (not (Stbl =:= nil orelse Stbl =:= [])) andalso
                                    al_truthy(xar_inline_mod_p(UqM, Stbl))) of
                                    true -> (UqM ++ "/" ++ Low);
                                    false -> Low
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Resolve a surface method call head (`cmp`, `m/cmp`, `o/cmp`, or a bare slash method) to `(values canonical-trait-key bare-method-low)`.
% -spec xar_method_trait_in(string(), any(), any()) -> any().
xar_method_trait_in(Raw, Env, Stbl) ->
    case (Stbl =:= nil orelse Stbl =:= []) of
        true -> {values, nil, string:lowercase(Raw)};
        false ->
            Low = string:lowercase(Raw),
            Cm = case (Env =:= nil orelse Env =:= []) of
                true -> nil;
                false -> xar_env_curmod(Env)
            end,
            Uq = case (Env =:= nil orelse Env =:= []) of
                true -> nil;
                false -> xar_env_unqual(Env)
            end,
            TmUq = case (Uq =:= nil orelse Uq =:= []) of
                true -> nil;
                false -> maps:get(Low, Uq, nil)
            end,
            HitCm = case (Cm =:= nil orelse Cm =:= []) of
                true -> nil;
                false -> maps:get(("__trait_of_" ++ Cm ++ "/" ++ Low), Stbl, nil)
            end,
            HitUq = case (TmUq =:= nil orelse TmUq =:= []) of
                true -> nil;
                false -> maps:get(("__trait_of_" ++ TmUq ++ "/" ++ Low), Stbl, nil)
            end,
            HitTop = maps:get(("__trait_of_" ++ Low), Stbl, nil),
            case (not (HitCm =:= nil orelse HitCm =:= [])) of
                true -> {values, HitCm, Low};
                false -> case (not (HitUq =:= nil orelse HitUq =:= [])) of
                    true -> {values, HitUq, Low};
                    false -> case (not (HitTop =:= nil orelse HitTop =:= [])) of
                        true -> {values, HitTop, Low};
                        false -> N = al_len(Raw),
                        Fsl = case ((Raw =:= "/") orelse (Raw =:= "fx/") orelse (Raw =:= "f64/")) of
                            true -> -1;
                            false -> bytes_find_byte(Raw, 0, 47)
                        end,
                        Sl = case ((Raw =:= "/") orelse (Raw =:= "fx/") orelse (Raw =:= "f64/")) of
                            true -> -1;
                            false -> xar_last_slash_loop(Raw, 0, N, -1)
                        end,
                        Al = case (Env =:= nil orelse Env =:= []) of
                            true -> nil;
                            false -> xar_env_aliases(Env)
                        end,
                        case ((Fsl > 0) andalso
                            (al_wrap((Fsl + 1)) < N) andalso
                            al_truthy(begin
                                Pfx0 = string:lowercase(al_sub(Raw, 0, Fsl)),
                                Mem0 = string:lowercase(al_sub(Raw, al_wrap((Fsl + 1)), N)),
                                Tm0 = case (Al =:= nil orelse Al =:= []) of
                                    true -> Pfx0;
                                    false -> al_map_get_or(Al, Pfx0, Pfx0)
                                end,
                                (not al_null(maps:get(("__trait_of_" ++ Tm0 ++ "/" ++ Mem0), Stbl, nil)))
                            end)) of
                            true -> Pfx0_1 = string:lowercase(al_sub(Raw, 0, Fsl)),
                            Mem0_1 = string:lowercase(al_sub(Raw, al_wrap((Fsl + 1)), N)),
                            Tm0_1 = case (Al =:= nil orelse Al =:= []) of
                                true -> Pfx0_1;
                                false -> al_map_get_or(Al, Pfx0_1, Pfx0_1)
                            end,
                            {values, maps:get(("__trait_of_" ++ Tm0_1 ++ "/" ++ Mem0_1), Stbl, nil), Mem0_1};
                            false -> case ((Sl > 0) andalso (al_wrap((Sl + 1)) < N)) of
                                true -> Pfx = string:lowercase(al_sub(Raw, 0, Sl)),
                                Mem = string:lowercase(al_sub(Raw, al_wrap((Sl + 1)), N)),
                                Tm = case (Al =:= nil orelse Al =:= []) of
                                    true -> Pfx;
                                    false -> al_map_get_or(Al, Pfx, Pfx)
                                end,
                                {values, maps:get(("__trait_of_" ++ Tm ++ "/" ++ Mem), Stbl, nil), Mem};
                                false -> {values, nil, Low}
                            end
                        end
                    end
                end
            end
    end.

%% Record each trait method's owning canonical trait key, module def entry, and lowercased name list.
% -spec xar_prescan_trait_methods(string(), any(), any(), any(), any()) -> any().
xar_prescan_trait_methods(Tkey, ModPfx, Ms, Stbl, Macc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> al_put(Stbl, ("__trait_methods_" ++ Tkey), lists:reverse(Macc));
        false ->
            Mlow = string:lowercase(al_str(al_car(al_car(Ms)))),
            Mkey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                true -> Mlow;
                false -> (ModPfx ++ "/" ++ Mlow)
            end,
            K = ("__trait_of_" ++ Mkey),
            S1 = case maps:is_key(K, Stbl) of
                true -> Stbl;
                false -> al_put(Stbl, K, Tkey)
            end,
            S2 = xar_mod_put_def(S1, ModPfx, Mlow),
            xar_prescan_trait_methods(Tkey, ModPfx, al_cdr(Ms), S2, al_cons(Mlow, Macc))
    end.

%% Register a Wave-T9C `trait` declaration under its canonical key (`ord` or `m/ord`), its PascalCase
%% base, its method index, and its enclosing module's definition table.
xar_prescan_trait(F, Stbl, Cases, ModPfx) ->
    {values, Traw, _Tv} = xar_trait_hdr(F),
    Tlow = string:lowercase(Traw),
    Tkey = case (ModPfx =:= nil orelse ModPfx =:= []) of
        true -> Tlow;
        false -> (ModPfx ++ "/" ++ Tlow)
    end,
    S0 = al_put(al_put(al_put(al_put(al_put(al_put(xar_mod_put_def(Stbl, ModPfx, Tlow), ("__trait_" ++ Tkey), F), ("__trait_pascal_" ++ Tkey), xar_pascal_base_for(Traw, Cases)), ("__trait_mod_" ++ Tkey), case (ModPfx =:= nil orelse ModPfx =:= []) of
    true -> "";
    false -> ModPfx
end), ("__trait_base_" ++ Tkey), Tlow), "__has_traits", true), "__has_trait_decl", true),
    Syn = xar_trait_synth_names(F),
    S1 = case (Syn =:= nil orelse Syn =:= []) of
        true -> S0;
        false -> al_put(S0, "__synth_defs", xar_rev_set_add(Syn, al_map_get_or(S0, "__synth_defs", #{})))
    end,
    xar_prescan_trait_methods(
        Tkey,
        ModPfx,
        xar_trait_methods(F),
        xar_t15_register_projections(F, Tkey, S1),
        nil
    ).

%% Add every string of a list to a set map, the shape `__synth_defs` keeps its names in.
% local
xar_rev_set_add(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> xar_rev_set_add(al_cdr(Xs), al_put(M, al_car(Xs), true))
    end.

%% Add a list of lowercased method names into an inline module's export map `exps`.
xar_put_exp_list(Ms, Exps) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Exps;
        false -> xar_put_exp_list(al_cdr(Ms), al_put(Exps, al_car(Ms), true))
    end.

%% Extend `__mod_exps_<mpfx>` with the methods of every exported trait declared in `mpfx`, matching
%% the compiler rule that `(export Ord)` exports `Ord`'s methods with it.
% -spec xar_prescan_expand_trait_exps_loop(any(), string(), any(), any()) -> any().
xar_prescan_expand_trait_exps_loop(Ks, Mpfx, Stbl, Exps) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Exps;
        false ->
            Ms = maps:get(("__trait_methods_" ++ Mpfx ++ "/" ++ al_car(Ks)), Stbl, nil),
            xar_prescan_expand_trait_exps_loop(
                al_cdr(Ks),
                Mpfx,
                Stbl,
                case (Ms =:= nil orelse Ms =:= []) of
                    true -> Exps;
                    false -> xar_put_exp_list(Ms, Exps)
                end
            )
    end.

%% Apply trait-method export expansion to `__mod_exps_<mpfx>` after a module body finishes Pass 1.
% -spec xar_prescan_expand_trait_exps(any(), string()) -> any().
xar_prescan_expand_trait_exps(Stbl, Mpfx) ->
    Exps = maps:get(("__mod_exps_" ++ Mpfx), Stbl, nil),
    case (Exps =:= nil orelse Exps =:= []) of
        true -> Stbl;
        false -> al_put(Stbl, ("__mod_exps_" ++ Mpfx), xar_prescan_expand_trait_exps_loop(maps:keys(Exps), Mpfx, Stbl, Exps))
    end.

%% Register the per-impl function names an impl expands into, so module-scope resolution and name
%% mangling treat them exactly like hand-written top-level definitions.
xar_prescan_impl_names(Ds, Stbl, ModPfx) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Stbl;
        false ->
            {values, _Fs, Fraw, _Tps} = xar_split_fn_hdr(al_car(al_cdr(al_car(Ds)))),
            xar_prescan_impl_names(al_cdr(Ds), xar_mod_put_def(Stbl, ModPfx, string:lowercase(Fraw)), ModPfx)
    end.

%% Append one `impl` record (carrying its source module and import context) to its canonical trait's
%% implementation list, mark the synthesized default stubs it inherits, and register its expanded
%% member names in `mod-pfx`.
xar_prescan_impl_ctx(F, Stbl, ModCtx, ModPfx) ->
    {values, Traw, Ty} = xar_impl_hdr(F),
    Tkey = xar_resolve_trait_key_ctx(Traw, ModCtx, Stbl),
    K = ("__impls_" ++ Tkey),
    Prev = al_map_get_or(Stbl, K, nil),
    Rec = al_vec([F, ModPfx, xar_ctx_aliases(ModCtx), xar_ctx_unqual(ModCtx)]),
    S0 = al_put(al_put(Stbl, K, xar_append_fast(Prev, [Rec])), "__has_traits", true),
    S1 = xar_mark_stub_defs(xar_impl_default_stub_lows(F), xar_impl_base_raw_in(Tkey, ModPfx, Ty), S0),
    xar_prescan_impl_names(xar_impl_renamed_members_in(F, Tkey, ModPfx), S1, ModPfx).

%% Record the expanded names of an impl's synthesized default stubs (`ord-i64-le`) under
%% `__stub_def_<name>`, so annotations can leave them out.
% local
% -spec xar_mark_stub_defs(any(), string(), any()) -> any().
xar_mark_stub_defs(Lows, Base, Stbl) ->
    case (Lows =:= nil orelse Lows =:= []) of
        true -> Stbl;
        false ->
            xar_mark_stub_defs(
                al_cdr(Lows),
                Base,
                al_put(Stbl, ("__stub_def_" ++ Base ++ "-" ++ al_car(Lows)), true)
            )
    end.

%% Trait declaration form registered under a canonical trait key (`"ord"` or `"m/ord"`), or `nil`.
xar_trait_form_of(Tkey, Stbl) ->
    case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get(("__trait_" ++ Tkey), Stbl, nil)
    end.

%% Impl records `#(form impl-mod aliases unqual)` registered for a canonical trait key, in source order.
xar_trait_impl_recs(Tkey, Stbl) ->
    case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> al_map_get_or(Stbl, ("__impls_" ++ Tkey), nil)
    end.

%% Impl AST forms registered for a canonical trait key, in source order.
xar_trait_impls(Tkey, Stbl) ->
    xar_map_list(xar_trait_impl_recs(Tkey, Stbl), fun(R) -> xar_impl_rec_form(R) end).

%% True when `(f, impl-mod)` is the last registered impl record in `recs`.
% -spec xar_impl_is_last_rec_p(any(), any(), any()) -> boolean().
xar_impl_is_last_rec_p(F, ImplMod, Recs) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> true;
        false -> case al_null(al_cdr(Recs)) of
            true -> ((F =:= xar_impl_rec_form(al_car(Recs))) andalso (ImplMod =:= xar_impl_rec_mod(al_car(Recs))));
            false -> xar_impl_is_last_rec_p(F, ImplMod, al_cdr(Recs))
        end
    end.

%% Accept a `struct`/`type`/`data` header that is a bare name symbol or a `(Name tparam ...)` list.
% local
% -spec xar_core_m_type_hdr_p(any()) -> boolean().
xar_core_m_type_hdr_p(Hdr) ->
    (is_atom(Hdr) orelse ((is_list(Hdr) andalso Hdr =/= []) andalso is_atom(al_car(Hdr)))).

%% True when `(f, impl-mod)` is the last impl record in `recs` that belongs to module `want-mod`.
% -spec xar_impl_is_last_in_mod_p(any(), any(), any(), any()) -> boolean().
xar_impl_is_last_in_mod_p(F, ImplMod, WantMod, Recs) ->
    InMod = xar_filter(Recs, fun(R) -> (xar_impl_rec_mod(R) =:= WantMod) end),
    case (not (InMod =:= nil orelse InMod =:= [])) of
        true ->
            xar_impl_is_last_rec_p(F, ImplMod, InMod);
        false -> nil
    end.

%% True when `recs` contains at least one impl record written inside `want-mod`.
% -spec xar_trait_has_impl_in_mod_p(any(), any()) -> boolean().
xar_trait_has_impl_in_mod_p(WantMod, Recs) ->
    (not al_null(xar_filter(Recs, fun(R) -> (xar_impl_rec_mod(R) =:= WantMod) end))).

%% Lowercased canonical trait key declaring a method key (`"cmp"` or `"m/cmp"`), or `nil`.
xar_method_trait(Mkey, Stbl) ->
    case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get(("__trait_of_" ++ Mkey), Stbl, nil)
    end.

%% Enclosing inline module of canonical trait key `tkey` (nil for top-level traits, even when the trait name contains `/`).
% -spec xar_trait_key_mod(string(), any()) -> any().
xar_trait_key_mod(Tkey, Stbl) ->
    case ((not (Stbl =:= nil orelse Stbl =:= [])) andalso maps:is_key(("__trait_mod_" ++ Tkey), Stbl)) of
        true ->
            M = maps:get(("__trait_mod_" ++ Tkey), Stbl, nil),
            case (M =:= "") of
                true -> nil;
                false -> M
            end;
        false -> xar_key_mod(Tkey)
    end.

%% Unqualified base name of canonical trait key `tkey`, preserving literal `/` inside a declared trait name.
% -spec xar_trait_key_base(string(), any()) -> string().
xar_trait_key_base(Tkey, Stbl) ->
    case ((not (Stbl =:= nil orelse Stbl =:= [])) andalso maps:is_key(("__trait_base_" ++ Tkey), Stbl)) of
        true -> maps:get(("__trait_base_" ++ Tkey), Stbl, nil);
        false -> xar_key_base(Tkey)
    end.

%% True when a trait `tkey` may own the monomorphic forwarder of method `mlow` in its declaring module:
%% that module must not define `mlow` as an ordinary function, and no earlier trait in that module
%% may declare the same method.
% -spec xar_trait_owns_method_p(string(), string(), any()) -> boolean().
xar_trait_owns_method_p(Tkey, Mlow, Stbl) ->
    Tmod = xar_trait_key_mod(Tkey, Stbl),
    Mkey = case (Tmod =:= nil orelse Tmod =:= []) of
        true -> Mlow;
        false -> (Tmod ++ "/" ++ Mlow)
    end,
    case (not maps:is_key(("__def_name_" ++ Mkey), Stbl)) of
        true ->
            begin
                Owner = xar_method_trait(Mkey, Stbl),
                ((Owner =:= nil orelse Owner =:= []) orelse (Owner =:= Tkey))
            end;
        false -> nil
    end.

%% Rendered trait name for a target identifier namespace, honoring module qualification in Py/JS
%% (`M__Ord`), TS (`Ord` / `m.Ord`), and Rust (`Ord` / `crate::m::Ord` / `crate::Ord`).
% -spec xar_trait_pascal_in(string(), any(), any(), any(), string()) -> string().
xar_trait_pascal_in(Traw, Env, Stbl, Kw, Lang) ->
    Tkey = xar_resolve_trait_key_env(Traw, Env, Stbl),
    Tmod = xar_trait_key_mod(Tkey, Stbl),
    Tbase = xar_trait_key_base(Tkey, Stbl),
    Hit = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get(("__trait_pascal_" ++ Tkey), Stbl, nil)
    end,
    Pbase = xar_fix_ident_head(
        case (Hit =:= nil orelse Hit =:= []) of
            true -> xar_pascal_loop(Tbase, 0, al_len(Tbase), true, nil);
            false -> Hit
        end,
        Kw
    ),
    Cm = case (Env =:= nil orelse Env =:= []) of
        true -> nil;
        false -> xar_env_curmod(Env)
    end,
    case ((Tmod =:= nil orelse Tmod =:= []) andalso
        (Lang =:= "rust") andalso
        (not (Cm =:= nil orelse Cm =:= []))) of
        true -> ("crate::" ++ Pbase);
        false -> case (Tmod =:= nil orelse Tmod =:= []) of
            true -> Pbase;
            false -> case al_truthy(xar_str_eq2(Lang, "py", "js")) of
                true -> xar_fix_ident_head((xar_mod_pascal_pfx(Tmod, Kw) ++ "__" ++ Pbase), Kw);
                false -> case (Lang =:= "ts") of
                    true -> case (Cm =:= Tmod) of
                        true -> Pbase;
                        false -> (xar_fmt_mod_path(Tmod, "ts", Kw) ++ "." ++ Pbase)
                    end;
                    false -> case (Lang =:= "rust") of
                        true -> case (Cm =:= Tmod) of
                            true -> Pbase;
                            false -> ("crate::" ++ xar_fmt_mod_path(Tmod, "rust", Kw) ++ "::" ++ Pbase)
                        end;
                        false -> Pbase
                    end
                end
            end
        end
    end.

%% Rendered trait name without module scope (falls back to raw spelling for external traits).
% -spec xar_trait_pascal(any(), any(), any()) -> string().
xar_trait_pascal(Traw, Stbl, Kw) ->
    Tlow = string:lowercase(Traw),
    Hit = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get(("__trait_pascal_" ++ Tlow), Stbl, nil)
    end,
    xar_fix_ident_head(
        case (Hit =:= nil orelse Hit =:= []) of
            true -> xar_pascal_loop(Traw, 0, al_len(Traw), true, nil);
            false -> Hit
        end,
        Kw
    ).

%% First pre-scan pass registering inline modules, exports, defs, `struct`/`data` headers, type
%% parameters, and ADT variants.
xar_prescan_type_hdrs_loop(Forms, Stbl, Cases, ModPfx) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Stbl;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> xar_prescan_type_hdrs_loop(Rem, Stbl, Cases, ModPfx);
                false ->
                    Hn = al_str(al_car(F)),
                    case ((Hn =:= "module") andalso al_pairp(al_cdr(F)) andalso is_atom(al_car(al_cdr(F)))) of
                        true -> Mpfx = string:lowercase(al_str(al_car(al_cdr(F)))),
                        Mroot = al_car(xar_split_dot_loop(Mpfx, 0, al_len(Mpfx), 0, nil)),
                        S0 = al_put(al_put(Stbl, ("__inline_mod_" ++ Mpfx), true), ("__inline_mod_root_" ++ Mroot), true),
                        S1 = xar_prescan_type_hdrs_loop(al_cdr(al_cdr(F)), S0, Cases, Mpfx),
                        S2 = xar_prescan_expand_trait_exps(S1, Mpfx),
                        xar_prescan_type_hdrs_loop(Rem, S2, Cases, ModPfx);
                        false -> case ((Hn =:= "export") andalso (not (ModPfx =:= nil orelse ModPfx =:= []))) of
                            true -> xar_prescan_type_hdrs_loop(Rem, xar_prescan_mod_exps(al_cdr(F), Stbl, ModPfx), Cases, ModPfx);
                            false -> case al_truthy(xar_trait_form_p(F)) of
                                true -> xar_prescan_type_hdrs_loop(Rem, xar_prescan_trait(F, Stbl, Cases, ModPfx), Cases, ModPfx);
                                false -> case al_truthy(xar_impl_form_p(F)) of
                                    true -> xar_prescan_type_hdrs_loop(Rem, al_put(Stbl, "__has_traits", true), Cases, ModPfx);
                                    false -> case (((Hn =:= "defun") orelse (Hn =:= "defun-local") orelse (Hn =:= "def") orelse (Hn =:= "def-")) andalso
                                        al_pairp(al_cdr(F)) andalso
                                        al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
                                        true -> {values, _Fsym, Fraw, _Tps} = xar_split_fn_hdr(al_car(al_cdr(F))),
                                        Low = string:lowercase(Fraw),
                                        Dkey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                            true -> Low;
                                            false -> (ModPfx ++ "/" ++ Low)
                                        end,
                                        xar_prescan_type_hdrs_loop(
                                            Rem,
                                            al_put(xar_mod_put_def(Stbl, ModPfx, Low), ("__def_name_" ++ Dkey), true),
                                            Cases,
                                            ModPfx
                                        );
                                        false -> case ((Hn =:= "type") andalso
                                            al_pairp(al_cdr(F)) andalso
                                            al_pairp(al_cdr(al_cdr(F))) andalso
                                            al_truthy(xar_core_m_type_hdr_p(al_car(al_cdr(F))))) of
                                            true -> {values, _Tsym, Traw, Tps} = xar_split_type_hdr(al_car(al_cdr(F))),
                                            Tlow = string:lowercase(Traw),
                                            Tpbase = xar_pascal_base_for(Traw, Cases),
                                            Key = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                                true -> Tlow;
                                                false -> (ModPfx ++ "/" ++ Tlow)
                                            end,
                                            St00 = al_put(al_put(al_put(Stbl, ("__type_" ++ Key), true), ("__pascal_" ++ Key), Tpbase), "__has_type_alias", true),
                                            St0a = al_put(St00, (case (ModPfx =:= nil orelse ModPfx =:= []) of
    true -> "__top_type_";
    false -> "__mod_type_"
end ++ Key), true),
                                            St0 = case (Tps =:= nil orelse Tps =:= []) of
                                                true -> al_put(St0a, ("__type_target_" ++ Key), al_car(al_cdr(al_cdr(F))));
                                                false -> St0a
                                            end,
                                            St1 = case (Tps =:= nil orelse Tps =:= []) of
                                                true -> St0;
                                                false -> al_put(St0, ("__type_tparams_" ++ Key), Tps)
                                            end,
                                            St2 = xar_mod_put_def(St1, ModPfx, Tlow),
                                            xar_prescan_type_hdrs_loop(Rem, St2, Cases, ModPfx);
                                            false -> case al_truthy(xar_t21a_newtype_form_p(F)) of
                                                true -> xar_prescan_type_hdrs_loop(Rem, xar_t21a_prescan_newtype(F, Stbl, Cases, ModPfx), Cases, ModPfx);
                                                false -> case (al_truthy(xar_str_eq2(Hn, "defstruct", "struct")) andalso
                                                    al_pairp(al_cdr(F)) andalso
                                                    al_truthy(xar_core_m_type_hdr_p(al_car(al_cdr(F))))) of
                                                    true -> {values, _Ssym, Sname, Tps_1} = xar_split_type_hdr(al_car(al_cdr(F))),
                                                    Slow = string:lowercase(Sname),
                                                    Pbase = xar_pascal_base_for(Sname, Cases),
                                                    Key_1 = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                                        true -> Slow;
                                                        false -> (ModPfx ++ "/" ++ Slow)
                                                    end,
                                                    St00_1 = al_put(al_put(al_put(Stbl, ("__type_" ++ Key_1), true), ("__is_struct_" ++ Key_1), true), ("__pascal_" ++ Key_1), Pbase),
                                                    St0_1 = al_put(St00_1, (case (ModPfx =:= nil orelse ModPfx =:= []) of
    true -> "__top_type_";
    false -> "__mod_type_"
end ++ Key_1), true),
                                                    St1_1 = case (Tps_1 =:= nil orelse Tps_1 =:= []) of
                                                        true -> St0_1;
                                                        false -> xar_add_tparams_map(Tps_1, al_put(St0_1, ("__type_tparams_" ++ Key_1), Tps_1))
                                                    end,
                                                    St2_1 = xar_mod_put_def(
                                                        xar_mod_put_def(xar_mod_put_def(St1_1, ModPfx, Slow), ModPfx, ("make-" ++ Slow)),
                                                        ModPfx,
                                                        (Slow ++ "-p")
                                                    ),
                                                    xar_prescan_type_hdrs_loop(Rem, St2_1, Cases, ModPfx);
                                                    false -> case ((Hn =:= "data") andalso
                                                        al_pairp(al_cdr(F)) andalso
                                                        al_truthy(xar_core_m_type_hdr_p(al_car(al_cdr(F))))) of
                                                        true -> {values, _Tsym_1, Traw_1, Tps_2} = xar_split_type_hdr(al_car(al_cdr(F))),
                                                        Tlow_1 = string:lowercase(Traw_1),
                                                        Tpbase_1 = xar_pascal_base_for(Traw_1, Cases),
                                                        Dtag = xar_data_pick_dtag(al_cdr(al_cdr(F))),
                                                        Vraws = xar_data_var_raws(al_cdr(al_cdr(F)), nil),
                                                        Key_2 = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                                            true -> Tlow_1;
                                                            false -> (ModPfx ++ "/" ++ Tlow_1)
                                                        end,
                                                        St00_2 = al_put(al_put(al_put(al_put(Stbl, ("__type_" ++ Key_2), true), ("__adt_dtag_" ++ Key_2), Dtag), ("__adt_vraws_" ++ Key_2), Vraws), ("__pascal_" ++ Key_2), Tpbase_1),
                                                        St0_2 = al_put(St00_2, (case (ModPfx =:= nil orelse ModPfx =:= []) of
    true -> "__top_type_";
    false -> "__mod_type_"
end ++ Key_2), true),
                                                        St1_2 = case (Tps_2 =:= nil orelse Tps_2 =:= []) of
                                                            true -> St0_2;
                                                            false -> xar_add_tparams_map(Tps_2, al_put(St0_2, ("__type_tparams_" ++ Key_2), Tps_2))
                                                        end,
                                                        St2_2 = xar_mod_put_def(xar_mod_put_def(St1_2, ModPfx, Tlow_1), ModPfx, (Tlow_1 ++ "-p")),
                                                        Md0 = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                                            true -> #{};
                                                            false -> al_map_get_or(St2_2, ("__mod_defs_" ++ ModPfx), #{})
                                                        end,
                                                        Md1 = xar_mod_add_data_var_defs(Md0, al_cdr(al_cdr(F))),
                                                        St3 = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                                            true -> St2_2;
                                                            false -> al_put(St2_2, ("__mod_defs_" ++ ModPfx), Md1)
                                                        end,
                                                        St4 = xar_prescan_data_variants(Tlow_1, al_cdr(al_cdr(F)), St3, Cases, ModPfx),
                                                        xar_prescan_type_hdrs_loop(Rem, al_put(St4, "__has_adt", true), Cases, ModPfx);
                                                        false -> xar_prescan_type_hdrs_loop(Rem, Stbl, Cases, ModPfx)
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

%% Create a module-resolution context map seeded with the current inline module name (if any).
xar_mod_ctx_empty(Curmod) ->
    case (Curmod =:= nil orelse Curmod =:= []) of
        true -> #{};
        false -> al_put(#{}, "__curmod", Curmod)
    end.

%% Bind explicitly listed `:only` imported symbols to their source module in a pre-scan module
%% context.
xar_mod_ctx_add_only(Ctx, Tm, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Ctx;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xar_mod_ctx_add_only(
                al_put(Ctx, ("__uq_" ++ string:lowercase(al_str(al_car(Xs)))), Tm),
                Tm,
                al_cdr(Xs)
            );
            false -> Ctx
        end
    end.

%% Bind all exported or defined symbols of an imported inline module into a pre-scan module context.
xar_mod_ctx_add_all_mod(Ctx, Tm, Mdefs) ->
    case (Mdefs =:= nil orelse Mdefs =:= []) of
        true -> Ctx;
        false -> xar_mod_ctx_add_only_keys(Ctx, Tm, maps:keys(Mdefs))
    end.

%% Tail-recursively register a list of lowercased member keys as unqualified imports from a target
%% module.
xar_mod_ctx_add_only_keys(Ctx, Tm, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Ctx;
        false -> xar_mod_ctx_add_only_keys(al_put(Ctx, ("__uq_" ++ al_car(Ks)), Tm), Tm, al_cdr(Ks))
    end.

%% Update a pre-scan module context with an `(import ...)` form's alias (`:as`), `:only` filter, or
%% whole-module exports.
xar_mod_ctx_apply_import(Ctx, F, Stbl) ->
    case (not (al_pairp(al_cdr(F)) andalso is_atom(al_car(al_cdr(F))))) of
        true -> Ctx;
        false ->
            Tm = string:lowercase(al_str(al_car(al_cdr(F)))),
            {values, HasAl, Alias, HasOn, Onlys} = xar_parse_import_opts(al_cdr(al_cdr(F)), nil, nil, nil, nil),
            Apfx = case al_truthy(HasAl) of
                true -> string:lowercase(al_str(Alias));
                false -> Tm
            end,
            C1 = al_put(Ctx, ("__al_" ++ Apfx), Tm),
            case al_truthy(HasAl) of
                true -> C1;
                false -> case (al_truthy(HasOn) andalso al_truthy(xar_proper_list_p(Onlys))) of
                    true -> xar_mod_ctx_add_only(C1, Tm, Onlys);
                    false -> Exps = case (Stbl =:= nil orelse Stbl =:= []) of
                        true -> nil;
                        false -> maps:get(("__mod_exps_" ++ Tm), Stbl, nil)
                    end,
                    case (not (Exps =:= nil orelse Exps =:= [])) of
                        true -> xar_mod_ctx_add_all_mod(C1, Tm, Exps);
                        false ->
                            xar_mod_ctx_add_all_mod(
                                C1,
                                Tm,
                                case (Stbl =:= nil orelse Stbl =:= []) of
                                    true -> nil;
                                    false -> maps:get(("__mod_defs_" ++ Tm), Stbl, nil)
                                end
                            )
                    end
                end
            end
    end.

%% Second pre-scan pass resolving `struct` field lists (now that all type headers are known) and
%% registering struct accessors.
xar_prescan_type_fields_loop(Forms, Stbl, ModCtx, ModPfx) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Stbl;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> xar_prescan_type_fields_loop(Rem, Stbl, ModCtx, ModPfx);
                false ->
                    Hn = al_str(al_car(F)),
                    case ((Hn =:= "module") andalso al_pairp(al_cdr(F)) andalso is_atom(al_car(al_cdr(F)))) of
                        true -> Mpfx = string:lowercase(al_str(al_car(al_cdr(F)))),
                        S1 = xar_prescan_type_fields_loop(al_cdr(al_cdr(F)), Stbl, xar_mod_ctx_empty(Mpfx), Mpfx),
                        xar_prescan_type_fields_loop(Rem, S1, ModCtx, ModPfx);
                        false -> case (Hn =:= "import") of
                            true -> xar_prescan_type_fields_loop(Rem, Stbl, xar_mod_ctx_apply_import(ModCtx, F, Stbl), ModPfx);
                            false -> case al_truthy(xar_impl_form_p(F)) of
                                true -> xar_prescan_type_fields_loop(Rem, xar_prescan_impl_ctx(F, Stbl, ModCtx, ModPfx), ModCtx, ModPfx);
                                false -> case (al_truthy(xar_str_eq2(Hn, "defstruct", "struct")) andalso
                                    al_pairp(al_cdr(F)) andalso
                                    al_truthy(xar_core_m_type_hdr_p(al_car(al_cdr(F))))) of
                                    true -> {values, _Ssym, Sname, Tps} = xar_split_type_hdr(al_car(al_cdr(F))),
                                    Slow = string:lowercase(Sname),
                                    Tpset = xar_tparam_strs_to_set(xar_value_tparams(Tps), #{}),
                                    StblTp = xar_stbl_with_hdr_params(Stbl, Tpset, Tps),
                                    Fields = xar_struct_fields_ctx(F, StblTp, Tpset, ModCtx),
                                    Fnames = xar_field_names_loop(Fields, nil),
                                    Ftys = xar_field_tys_loop(Fields, Tpset, nil),
                                    St0 = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                        true -> al_put(al_put(al_put(Stbl, Sname, Fnames), Slow, Fnames), ("__ftys_" ++ Slow), Ftys);
                                        false ->
                                            Qlow = (ModPfx ++ "/" ++ Slow),
                                            Md0 = al_map_get_or(Stbl, ("__mod_defs_" ++ ModPfx), #{}),
                                            al_put(al_put(al_put(al_put(Stbl, (ModPfx ++ "/" ++ Sname), Fnames), Qlow, Fnames), ("__ftys_" ++ Qlow), Ftys), ("__mod_defs_" ++ ModPfx), xar_mod_add_struct_def_names(Md0, Slow, Fnames))
                                    end,
                                    xar_prescan_type_fields_loop(Rem, St0, ModCtx, ModPfx);
                                    false -> xar_prescan_type_fields_loop(Rem, Stbl, ModCtx, ModPfx)
                                end
                            end
                        end
                    end
            end
    end.

%% Extract refinement predicate expressions from typed function parameters so effect pre-scanning
%% inspects them too.
xar_prescan_param_preds(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_list(Ps) andalso Ps =/= []) of
            true -> {values, _Sym, _Ht, _Ty, Hp, Pred} = xar_split_typed_param(al_car(Ps)),
            xar_prescan_param_preds(
                al_cdr(Ps),
                case al_truthy(Hp) of
                    true -> al_cons(Pred, Acc);
                    false -> Acc
                end
            );
            false -> lists:reverse(Acc)
        end
    end.

%% Third pre-scan pass counting functions, types, effectful definitions, and effectful primitives
%% across top-level and module bodies.
xar_prescan_top_loop_mod(Forms, Df, St, Ef, Sx, Jt, Sp, Pm, Io, Stbl, Cases, ModCtx, ModPfx) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> al_vec([Df, St, Ef, Sx, Jt, Sp, Pm, Stbl, Io]);
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case (not (is_list(F) andalso F =/= [])) of
                true -> xar_prescan_top_loop_mod(Rem, Df, St, Ef, Sx, Jt, Sp, Pm, Io, Stbl, Cases, ModCtx, ModPfx);
                false ->
                    Hd = al_car(F),
                    case (not is_atom(Hd)) of
                        true ->
                            {values, Nsx, Njt, Nsp, Npm, Nio} = xar_prescan_expr_loop([F], Sx, Jt, Sp, Pm, Io),
                            xar_prescan_top_loop_mod(Rem, Df, St, Ef, Nsx, Njt, Nsp, Npm, Nio, Stbl, Cases, ModCtx, ModPfx);
                        false ->
                            Hn = al_str(Hd),
                            case ((Hn =:= "module") andalso al_pairp(al_cdr(F)) andalso is_atom(al_car(al_cdr(F)))) of
                                true -> Mpfx = string:lowercase(al_str(al_car(al_cdr(F)))),
                                Mres = xar_prescan_top_loop_mod(
                                    al_cdr(al_cdr(F)),
                                    Df,
                                    St,
                                    Ef,
                                    Sx,
                                    Jt,
                                    Sp,
                                    Pm,
                                    Io,
                                    Stbl,
                                    Cases,
                                    xar_mod_ctx_empty(Mpfx),
                                    Mpfx
                                ),
                                xar_core_m_prescan_resume(Rem, Mres, Cases, ModCtx, ModPfx);
                                false -> case (Hn =:= "import") of
                                    true -> xar_prescan_top_loop_mod(
                                        Rem,
                                        Df,
                                        St,
                                        Ef,
                                        Sx,
                                        Jt,
                                        Sp,
                                        Pm,
                                        Io,
                                        Stbl,
                                        Cases,
                                        xar_mod_ctx_apply_import(ModCtx, F, Stbl),
                                        ModPfx
                                    );
                                    false -> case (Hn =:= "export") of
                                        true -> xar_prescan_top_loop_mod(Rem, Df, St, Ef, Sx, Jt, Sp, Pm, Io, Stbl, Cases, ModCtx, ModPfx);
                                        false -> case al_truthy(xar_trait_form_p(F)) of
                                            true -> xar_prescan_top_loop_mod(Rem, Df, St, Ef, Sx, Jt, Sp, Pm, Io, Stbl, Cases, ModCtx, ModPfx);
                                            false -> case al_truthy(xar_impl_form_p(F)) of
                                                true -> {values, Traw, _Ty} = xar_impl_hdr(F),
                                                Tkey = xar_resolve_trait_key_ctx(Traw, ModCtx, Stbl),
                                                Mres_1 = xar_prescan_top_loop_mod(
                                                    xar_impl_renamed_members_in(F, Tkey, ModPfx),
                                                    Df,
                                                    St,
                                                    Ef,
                                                    Sx,
                                                    Jt,
                                                    Sp,
                                                    Pm,
                                                    Io,
                                                    Stbl,
                                                    Cases,
                                                    ModCtx,
                                                    ModPfx
                                                ),
                                                xar_core_m_prescan_resume(Rem, Mres_1, Cases, ModCtx, ModPfx);
                                                false -> case ((Hn =:= "defun") orelse (Hn =:= "defun-local") orelse (Hn =:= "def") orelse (Hn =:= "def-")) of
                                                    true -> Tps0 = case (al_pairp(al_cdr(F)) andalso al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
                                                        true ->
                                                            {values, _Fs, _Fr, Ts} = xar_split_fn_hdr(al_car(al_cdr(F))),
                                                            Ts;
                                                        false -> nil
                                                    end,
                                                    {values, Tps, Evars} = xar_partition_tparams(Tps0),
                                                    Tpset = case (Tps =:= nil orelse Tps =:= []) of
                                                        true -> nil;
                                                        false -> xar_tparam_strs_to_set(Tps, #{})
                                                    end,
                                                    Evset = case (Evars =:= nil orelse Evars =:= []) of
                                                        true -> nil;
                                                        false -> xar_tparam_strs_to_set(Evars, #{})
                                                    end,
                                                    Rest = case (al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
                                                        true -> al_cdr(al_cdr(al_cdr(F)));
                                                        false -> nil
                                                    end,
                                                    Ppreds = case (al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
                                                        true -> xar_prescan_param_preds(al_car(al_cdr(al_cdr(F))), nil);
                                                        false -> nil
                                                    end,
                                                    {values, Hr, Rty, Hc, Cs, Reqs, Ens, Decs, Body} = xar_split_defun_parts_ev(Rest, Evset),
                                                    {values, _Rbase, Hrp, Rpred} = case al_truthy(Hr) of
                                                        true -> xar_split_ret_refinement_tp(Rty, Stbl, Tpset, ModCtx);
                                                        false -> {values, nil, nil, nil}
                                                    end,
                                                    E0 = xar_push_list_rev(
                                                        Ppreds,
                                                        xar_push_list_rev(
                                                            Reqs,
                                                            xar_push_list_rev(Ens, xar_push_list_rev(Decs, xar_push_list_rev(Body, nil)))
                                                        )
                                                    ),
                                                    AllE = case al_truthy(Hrp) of
                                                        true -> al_cons(Rpred, E0);
                                                        false -> E0
                                                    end,
                                                    IsEff = case al_truthy(Hc) of true -> (not al_truthy(xar_cap_spec_pure_p(Cs))); false -> nil end,
                                                    {values, Nsx_1, Njt_1, Nsp_1, Npm_1, Nio_1} = xar_prescan_expr_loop(AllE, Sx, Jt, Sp, Pm, Io),
                                                    xar_prescan_top_loop_mod(
                                                        Rem,
                                                        al_wrap((Df + 1)),
                                                        St,
                                                        case al_truthy(IsEff) of
                                                            true -> al_wrap((Ef + 1));
                                                            false -> Ef
                                                        end,
                                                        Nsx_1,
                                                        Njt_1,
                                                        Nsp_1,
                                                        Npm_1,
                                                        Nio_1,
                                                        xar_t15_register_record_return(F, Rty, Stbl),
                                                        Cases,
                                                        ModCtx,
                                                        ModPfx
                                                    );
                                                    false -> case ((Hn =:= "type") andalso al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
                                                        true -> xar_prescan_top_loop_mod(Rem, Df, St, Ef, Sx, Jt, Sp, Pm, Io, Stbl, Cases, ModCtx, ModPfx);
                                                        false -> case ((Hn =:= "defstruct") orelse (Hn =:= "struct") orelse (Hn =:= "data")) of
                                                            true -> case (al_pairp(al_cdr(F)) andalso al_truthy(xar_core_m_type_hdr_p(al_car(al_cdr(F))))) of
                                                                true ->
                                                                    xar_prescan_top_loop_mod(
                                                                        Rem,
                                                                        Df,
                                                                        al_wrap((St + 1)),
                                                                        Ef,
                                                                        Sx,
                                                                        Jt,
                                                                        Sp,
                                                                        Pm,
                                                                        Io,
                                                                        Stbl,
                                                                        Cases,
                                                                        ModCtx,
                                                                        ModPfx
                                                                    );
                                                                false -> xar_prescan_top_loop_mod(Rem, Df, St, Ef, Sx, Jt, Sp, Pm, Io, Stbl, Cases, ModCtx, ModPfx)
                                                            end;
                                                            false -> {values, Nsx_2, Njt_2, Nsp_2, Npm_2, Nio_2} = xar_prescan_expr_loop([F], Sx, Jt, Sp, Pm, Io),
                                                            xar_prescan_top_loop_mod(
                                                                Rem,
                                                                Df,
                                                                St,
                                                                Ef,
                                                                Nsx_2,
                                                                Njt_2,
                                                                Nsp_2,
                                                                Npm_2,
                                                                Nio_2,
                                                                Stbl,
                                                                Cases,
                                                                ModCtx,
                                                                ModPfx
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
    end.

%% Continue the top-level pre-scan over REM from the counters and symbol table a nested module or
%% impl-body pre-scan returned as #(df st ef sx jt sp pm stbl io).
% local
xar_core_m_prescan_resume(Rem, Mres, Cases, ModCtx, ModPfx) ->
    xar_prescan_top_loop_mod(
        Rem,
        al_at(Mres, 0),
        al_at(Mres, 1),
        al_at(Mres, 2),
        al_at(Mres, 3),
        al_at(Mres, 4),
        al_at(Mres, 5),
        al_at(Mres, 6),
        al_at(Mres, 8),
        al_at(Mres, 7),
        Cases,
        ModCtx,
        ModPfx
    ).

%% Record every variadic `&rest` function as `__varfn_<key>` -> fixed leading parameter count, so a
%% target without variadics (Rust) can pack a call's trailing arguments into the single tail argument
%% its rendered parameter list declares.
xar_prescan_varfns_loop(Forms, Stbl, ModPfx) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Stbl;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> xar_prescan_varfns_loop(Rem, Stbl, ModPfx);
                false ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    Flen = xar_proper_list_len(F),
                    case ((Hn =:= "module") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                        true -> xar_prescan_varfns_loop(
                            Rem,
                            xar_prescan_varfns_loop(al_cdr(al_cdr(F)), Stbl, string:lowercase(al_str(al_car(al_cdr(F))))),
                            ModPfx
                        );
                        false -> case ((Flen >= 3) andalso
                            ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) andalso
                            al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
                            true -> {values, _Fsym, Fraw, _Tps} = xar_split_fn_hdr(al_car(al_cdr(F))),
                            K = xar_fn_fixed_arity(al_car(al_cdr(al_cdr(F))), nil, 0),
                            Low = string:lowercase(Fraw),
                            Key = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                true -> Low;
                                false -> (ModPfx ++ "/" ++ Low)
                            end,
                            xar_prescan_varfns_loop(
                                Rem,
                                case (K >= 0) of
                                    true -> al_put(Stbl, ("__varfn_" ++ Key), K);
                                    false -> Stbl
                                end,
                                ModPfx
                            );
                            false -> xar_prescan_varfns_loop(Rem, Stbl, ModPfx)
                        end
                    end
            end
    end.

%% Fixed leading parameter count of a `(lambda (... &rest tail) ...)` form, or -1 when the
%% expression is not a variadic lambda, so a target without variadic closures can pack its tail.
xar_lambda_rest_k(E) ->
    case ((is_list(E) andalso E =/= []) andalso
        is_atom(al_car(E)) andalso
        (not al_null(al_car(E))) andalso
        (string:lowercase(al_str(al_car(E))) =:= "lambda") andalso
        al_pairp(al_cdr(E)) andalso
        al_pairp(al_car(al_cdr(E)))) of
        true -> xar_fn_fixed_arity(al_car(al_cdr(E)), nil, 0);
        false -> -1
    end.

%% Record one local binder in the `__lamvar_` table, poisoning the entry to -1 as soon as the same
%% name is bound twice with different shapes so no call site is ever packed on a guess.
xar_prescan_lamvars_put(Stbl, Nm, K) ->
    Key = ("__lamvar_" ++ string:lowercase(Nm)),
    Prev = maps:get(Key, Stbl, nil),
    case (Prev =:= nil orelse Prev =:= []) of
        true -> al_put(Stbl, Key, K);
        false -> case (Prev =:= K) of
            true -> Stbl;
            false -> al_put(Stbl, Key, -1)
        end
    end.

%% Record every `let`/`let*`/`bind` binder, mapping a name bound to a variadic `&rest` lambda to its
%% fixed arity and poisoning every other binder of that name.
xar_prescan_lamvars_binds(Bs, Stbl) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Stbl;
        false ->
            B = al_car(Bs),
            S1 = case ((is_list(B) andalso B =/= []) andalso
                is_atom(al_car(B)) andalso
                (not al_null(al_car(B))) andalso
                al_pairp(al_cdr(B))) of
                true -> xar_prescan_lamvars_put(Stbl, al_str(al_car(B)), xar_lambda_rest_k(al_car(al_cdr(B))));
                false -> case (is_atom(B) andalso (not (B =:= nil orelse B =:= []))) of
                    true -> xar_prescan_lamvars_put(Stbl, al_str(B), -1);
                    false -> Stbl
                end
            end,
            xar_prescan_lamvars_binds(al_cdr(Bs), S1)
    end.

%% Poison every function or lambda parameter name, since a parameter holding a closure carries no
%% statically known rest arity.
xar_prescan_lamvars_params(Ps, Stbl) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true ->
            case (is_atom(Ps) andalso (not (Ps =:= nil orelse Ps =:= []))) of
                true -> xar_prescan_lamvars_put(Stbl, al_str(Ps), -1);
                false -> Stbl
            end;
        false ->
            P = al_car(Ps),
            Nm = case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                true -> al_str(P);
                false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
                    true -> al_str(al_car(P));
                    false -> nil
                end
            end,
            S1 = case (Nm =:= nil orelse Nm =:= []) of
                true -> Stbl;
                false -> xar_prescan_lamvars_put(Stbl, Nm, -1)
            end,
            xar_prescan_lamvars_params(al_cdr(Ps), S1)
    end.

%% Push a form's children onto the pre-scan work list, skipping the improper lists the typed
%% append rejects (quoted dotted pairs reach this walk as ordinary data).
xar_prescan_lamvars_push(Xs, Rem) ->
    case al_truthy(xar_proper_list_p(Xs)) of
        true -> xar_append_fast(Xs, Rem);
        false -> Rem
    end.

%% Walk every form recording which local names always hold a variadic `&rest` lambda, so Rust, C++20
%% and Erlang can pack the trailing arguments of a `funcall` on such a name into the single list or
%% vector parameter their rendered closure signature declares.
xar_prescan_lamvars_loop(Stk, Stbl) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> Stbl;
        false ->
            F = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(F) andalso F =/= [])) of
                true -> xar_prescan_lamvars_loop(Rem, Stbl);
                false -> case (not (is_atom(al_car(F)) andalso (not al_null(al_car(F))))) of
                    true -> xar_prescan_lamvars_loop(xar_prescan_lamvars_push(F, Rem), Stbl);
                    false -> Hn = string:lowercase(al_str(al_car(F))),
                    case (al_pairp(al_cdr(F)) andalso
                        ((Hn =:= "let") orelse
                            (Hn =:= "let*") orelse
                            (Hn =:= "par-let") orelse
                            (Hn =:= "bind") orelse
                            (Hn =:= "mv-let"))) of
                        true -> xar_prescan_lamvars_loop(
                            xar_prescan_lamvars_push(al_cdr(al_cdr(F)), Rem),
                            xar_prescan_lamvars_binds(al_car(al_cdr(F)), Stbl)
                        );
                        false -> case ((Hn =:= "lambda") andalso al_pairp(al_cdr(F))) of
                            true -> xar_prescan_lamvars_loop(
                                xar_prescan_lamvars_push(al_cdr(al_cdr(F)), Rem),
                                xar_prescan_lamvars_params(al_car(al_cdr(F)), Stbl)
                            );
                            false -> case (al_pairp(al_cdr(F)) andalso
                                al_pairp(al_cdr(al_cdr(F))) andalso
                                ((Hn =:= "def") orelse
                                    (Hn =:= "def-") orelse
                                    (Hn =:= "defun") orelse
                                    (Hn =:= "defun-local") orelse
                                    (Hn =:= "defmacro"))) of
                                true -> xar_prescan_lamvars_loop(
                                    xar_prescan_lamvars_push(al_cdr(al_cdr(al_cdr(F))), Rem),
                                    xar_prescan_lamvars_params(al_car(al_cdr(al_cdr(F))), Stbl)
                                );
                                false -> case al_truthy(xar_str_eq2(Hn, "quote", "quasiquote")) of
                                    true -> xar_prescan_lamvars_loop(Rem, Stbl);
                                    false -> xar_prescan_lamvars_loop(xar_prescan_lamvars_push(al_cdr(F), Rem), Stbl)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Fixed leading parameter count of the variadic `&rest` lambda a `funcall` targets, whether written
%% inline or named by a local binding the pre-scan proved always holds one; -1 when neither applies.
xar_lamvar_call_k(Callee, Stbl) ->
    K = xar_lambda_rest_k(Callee),
    case (K >= 0) of
        true -> K;
        false -> case ((Stbl =:= nil orelse Stbl =:= []) orelse
            (Callee =:= nil orelse Callee =:= []) orelse
            (not is_atom(Callee))) of
            true -> -1;
            false -> Hit = maps:get(("__lamvar_" ++ string:lowercase(al_str(Callee))), Stbl, nil),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> -1;
                false -> Hit
            end
        end
    end.

%% Push every element of a form onto the length-indexed-vector scan worklist paired with its active type-param set.
xar_sized_vec_push(F, Tpset, Stk) ->
    case (not (is_list(F) andalso F =/= [])) of
        true -> Stk;
        false -> xar_sized_vec_push(al_cdr(F), Tpset, al_cons(al_cons(al_car(F), Tpset), Stk))
    end.

%% Extract the enclosing declaration's value type-parameter set when a form introduces a generic header,
%% so `(vec a 4)` inside `(def (f a) ...)` / `(struct (S a) ...)` / `(data (D a) ...)` / `(type (T a) ...)`
%% is recognized as a length-indexed vector and emits Python's `from typing import Annotated`.
xar_sized_vec_child_tpset(F, CurTpset) ->
    case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
        true ->
            Hn = string:lowercase(al_str(al_car(F))),
            case ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) of
                true -> case al_truthy(xar_fn_hdr_p(al_car(al_cdr(F)))) of
                    true ->
                        {values, _Fs, _Fr, Tps} = xar_split_fn_hdr(al_car(al_cdr(F))),
                        Vtps = xar_value_tparams(Tps),
                        case (Vtps =:= nil orelse Vtps =:= []) of
                            true -> CurTpset;
                            false ->
                                xar_tparam_strs_to_set(
                                    Vtps,
                                    case (CurTpset =:= nil orelse CurTpset =:= []) of
                                        true -> #{};
                                        false -> CurTpset
                                    end
                                )
                        end;
                    false -> CurTpset
                end;
                false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data") orelse (Hn =:= "type")) of
                    true -> case al_pairp(al_car(al_cdr(F))) of
                        true ->
                            {values, _Ts, _Tr, Tps_1} = xar_split_type_hdr(al_car(al_cdr(F))),
                            Vtps_1 = xar_value_tparams(Tps_1),
                            case (Vtps_1 =:= nil orelse Vtps_1 =:= []) of
                                true -> CurTpset;
                                false ->
                                    xar_tparam_strs_to_set(
                                        Vtps_1,
                                        case (CurTpset =:= nil orelse CurTpset =:= []) of
                                            true -> #{};
                                            false -> CurTpset
                                        end
                                    )
                            end;
                        false -> CurTpset
                    end;
                    false -> CurTpset
                end
            end;
        false -> CurTpset
    end.

%% Recognize a length-indexed vector annotation (`(vec T N)`, `(pvec T N)`, `(f64-vec N)`, ...), using
%% the element type (under the active generic `tpset`) to reject value forms such as `(vec 1 2)`.
xar_sized_vec_form_p(F, Stbl, Tpset) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case is_atom(al_car(F)) of
                true ->
                    case (not al_null(al_car(F))) of
                        true ->
                            case (not (al_car(F) =:= true)) of
                                true ->
                                    case al_truthy(xar_proper_list_p(F)) of
                                        true ->
                                            begin
                                                {values, _Isb, Hn} = xar_strip_bang(string:lowercase(al_str(al_car(F)))),
                                                Args = al_cdr(F),
                                                case al_truthy(xar_prim_vec_head_p(Hn)) of
                                                    true -> ((xar_prim_vec_len(Args) >= 0) orelse (al_len(xar_t12_prim_vec_len_sym(Args, Stbl, Tpset)) > 0));
                                                    false -> case ((Hn =:= "vec") orelse (Hn =:= "pvec")) of
                                                        true -> case ((xar_vec_tail_len(Args) >= 0) orelse (al_len(xar_t12_vec_tail_len_sym(Args, Stbl, Tpset)) > 0)) of
                                                            true ->
                                                                xar_is_type_expr_ctx_p(
                                                                    al_car(Args),
                                                                    Stbl,
                                                                    case (Tpset =:= nil orelse Tpset =:= []) of
                                                                        true -> #{};
                                                                        false -> Tpset
                                                                    end,
                                                                    nil
                                                                );
                                                            false -> nil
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
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Flag programs that annotate a length-indexed vector anywhere, so the Python view imports
%% `Annotated` exactly when its `Annotated[list[T], N]` annotations need the name.
xar_prescan_sized_vec_loop(Stk, Stbl) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> Stbl;
        false ->
            It = al_car(Stk),
            F = al_car(It),
            Tpset = al_cdr(It),
            Rem = al_cdr(Stk),
            case (not (is_list(F) andalso F =/= [])) of
                true -> xar_prescan_sized_vec_loop(Rem, Stbl);
                false -> case al_truthy(xar_sized_vec_form_p(F, Stbl, Tpset)) of
                    true -> al_put(Stbl, "__has_sized_vec", true);
                    false -> xar_prescan_sized_vec_loop(xar_sized_vec_push(F, xar_sized_vec_child_tpset(F, Tpset), Rem), Stbl)
                end
            end
    end.

%% Run the four-phase pre-scan (type headers, struct fields, variadic functions, effect/def counts)
%% and return the summary stats vector.
xar_prescan_top_loop(Forms, Df, St, Ef, Sx, Jt, Sp, Pm, Io, Stbl, Cases) ->
    S1 = xar_prescan_type_hdrs_loop(Forms, Stbl, Cases, nil),
    S1b = case maps:is_key("__has_adt", S1) of
        true -> S1;
        false -> al_put(S1, "__no_adt", true)
    end,
    S2 = xar_prescan_type_fields_loop(Forms, S1b, #{}, nil),
    S3 = xar_prescan_varfns_loop(Forms, S2, nil),
    S4 = xar_prescan_lamvars_loop(Forms, S3),
    S5 = xar_prescan_sized_vec_loop([[Forms]], S4),
    S6 = xar_t12_prescan_flags(Forms, S5),
    xar_prescan_top_loop_mod(Forms, Df, St, Ef, Sx, Jt, Sp, Pm, Io, S6, Cases, #{}, nil).

%% Pre-scan parsed forms using a pre-extracted raw-source declaration casing table.
xar_prescan_with_cases(Forms, Cases) ->
    xar_prescan_top_loop(Forms, 0, 0, 0, 0, 0, 0, 0, 0, #{}, Cases).

%% Pre-scan parsed forms with an empty casing table when original source text is unavailable.
xar_prescan(Forms) ->
    xar_prescan_with_cases(Forms, #{}).

%% Format non-zero effect counts (`sys-exec`, `xa-jit-call`, `spawn`, `pmap`, `io`) into a
%% comma-separated banner summary.
% -spec xar_format_effects(list()) -> any().
xar_format_effects(Stats) ->
    Sx = al_at(Stats, 3),
    Jt = al_at(Stats, 4),
    Sp = al_at(Stats, 5),
    Pm = al_at(Stats, 6),
    Io = al_vec_get_or(Stats, 8, 0),
    P5 = case (Io > 0) of
        true -> [("io=" ++ al_str(Io))];
        false -> nil
    end,
    P4 = case (Pm > 0) of
        true -> al_cons(("pmap=" ++ al_str(Pm)), P5);
        false -> P5
    end,
    P3 = case (Sp > 0) of
        true -> al_cons(("spawn=" ++ al_str(Sp)), P4);
        false -> P4
    end,
    P2 = case (Jt > 0) of
        true -> al_cons(("xa-jit-call=" ++ al_str(Jt)), P3);
        false -> P3
    end,
    P1 = case (Sx > 0) of
        true -> al_cons(("sys-exec=" ++ al_str(Sx)), P2);
        false -> P2
    end,
    case (P1 =:= nil orelse P1 =:= []) of
        true -> nil;
        false -> string_join(P1, ", ")
    end.

%% Emit deduplicated `T = TypeVar("T")` declarations for all generic TypeVar names used in a Python rendering.
% -spec xar_render_py_tvar_names(xar_strlist(), xar_strlist()) -> string().
xar_render_py_tvar_names(Vs, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Tv = al_car(Vs),
            xar_render_py_tvar_names(al_cdr(Vs), al_cons((Tv ++ " = TypeVar(\"" ++ Tv ++ "\")\n"), Acc))
    end.

%% Emit the target-language file header banner (summary stats, effects, JS BigInt note, and Python
%% dataclass/typing imports).
xar_render_banner(Stats, Lang) ->
    Df = al_at(Stats, 0),
    St = al_at(Stats, 1),
    Ef = al_at(Stats, 2),
    Stbl = al_at(Stats, 7),
    HasGen = ((not (Stbl =:= nil orelse Stbl =:= [])) andalso maps:is_key("__has_generics", Stbl)),
    Cmt = case (Lang =:= "py") of
        true -> "# ";
        false -> "// "
    end,
    Lname = case (Lang =:= "py") of
        true -> "python";
        false -> Lang
    end,
    Head = (Cmt ++ "[Alien pure view (" ++ Lname ++ ") | " ++ al_str(Df) ++ " fns, " ++ al_str(St) ++ " structs | " ++ al_str(Ef) ++ " effectful]\n"),
    Eff = xar_format_effects(Stats),
    EffLine = case (Eff =:= nil orelse Eff =:= []) of
        true -> "";
        false -> (Cmt ++ "effects: " ++ Eff ++ "\n")
    end,
    IntLine = case ((Lang =:= "js") orelse (Lang =:= "ts")) of
        true -> (Cmt ++ "integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;\n" ++ Cmt ++ "mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.\n");
        false -> ""
    end,
    PyDc = case ((Lang =:= "py") andalso (St > 0)) of
        true -> "from __future__ import annotations\nfrom dataclasses import dataclass\n";
        false -> ""
    end,
    PyGen = case ((Lang =:= "py") andalso al_truthy(HasGen)) of
        true ->
            Atv = maps:get("__all_tvar_names", Stbl, nil),
            Vs = case (Atv =:= nil orelse Atv =:= []) of
                true -> nil;
                false -> maps:keys(Atv)
            end,
            (case (St > 0) of
    true -> "";
    false -> "from __future__ import annotations\n"
end ++ "from typing import Generic, TypeVar\n" ++ xar_render_py_tvar_names(Vs, nil));
        false -> ""
    end,
    PyAnn = case ((Lang =:= "py") andalso
        (not (Stbl =:= nil orelse Stbl =:= [])) andalso
        (maps:is_key("__has_sized_vec", Stbl) orelse maps:is_key("__has_refine", Stbl))) of
        true ->
            (case ((St > 0) orelse al_truthy(HasGen)) of
    true -> "";
    false -> "from __future__ import annotations\n"
end ++ "from typing import Annotated\n");
        false -> ""
    end,
    PyLit = case ((Lang =:= "py") andalso
        (not (Stbl =:= nil orelse Stbl =:= [])) andalso
        maps:is_key("__has_sym_lit", Stbl)) of
        true ->
            (case ((St > 0) orelse al_truthy(HasGen) orelse (al_len(PyAnn) > 0)) of
    true -> "";
    false -> "from __future__ import annotations\n"
end ++ "from typing import Literal\n");
        false -> ""
    end,
    PyTr = case ((Lang =:= "py") andalso
        (not (Stbl =:= nil orelse Stbl =:= [])) andalso
        maps:is_key("__has_trait_decl", Stbl)) of
        true ->
            (case ((St > 0) orelse al_truthy(HasGen) orelse (al_len(PyAnn) > 0) orelse (al_len(PyLit) > 0)) of
    true -> "";
    false -> "from __future__ import annotations\n"
end ++ "from typing import Protocol\n");
        false -> ""
    end,
    PyNt = case ((Lang =:= "py") andalso
        (not (Stbl =:= nil orelse Stbl =:= [])) andalso
        maps:is_key("__has_newtype", Stbl)) of
        true ->
            (case ((St > 0) orelse
    al_truthy(HasGen) orelse
    (al_len(PyAnn) > 0) orelse
    (al_len(PyLit) > 0) orelse
    (al_len(PyTr) > 0)) of
    true -> "";
    false -> "from __future__ import annotations\n"
end ++ "from typing import Any, NewType\n");
        false -> ""
    end,
    (Head ++ EffLine ++ IntLine ++ PyDc ++ PyGen ++ PyAnn ++ PyLit ++ PyTr ++ PyNt).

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

al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    case K >= 0 andalso K < Len of
        true -> lists:nth(K + 1, L);
        false -> D
    end;
al_vec_get_or(_, _, _) -> erlang:error(badarg).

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

