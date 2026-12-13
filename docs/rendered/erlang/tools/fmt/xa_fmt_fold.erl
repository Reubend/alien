% [Alien pure view (erlang) | 154 fns, 0 structs | 0 effectful]
% effects: pmap=2
-module(alien_mod).
-export([xaf_valid_macro_binder_p/1, xaf_has_trailing_hash_p/1, xaf_has_trailing_hash_node_p/1, xaf_is_gs_sym_p/1, xaf_is_gs_node_p/1, xaf_param_lhs_sym/1, xaf_qq_inner/1, xaf_unq_inner/1, xaf_is_unq_splice_p/1, xaf_is_any_qq_p/1, xaf_ast_node_count_items/2, xaf_ast_node_count/1, xaf_cst_cmts_append_triv/2, xaf_cst_item_cmts/2, xaf_cst_items_cmts/2, xaf_cst_node_cmts_acc/2, xaf_triv_has_cmt_p/1, xaf_cst_item_has_cmts_p/1, xaf_cst_items_has_cmts_p/1, xaf_cst_has_cmts_p/1, xaf_cst_node_cmts/1, xaf_core_unshadowed_p/3, xaf_pure_op_p/1, xaf_is_core_sym_p/1, xaf_tmpl_sym_mod_unsafe_p/2, xaf_binder_mod_unsafe_p/2, xaf_pat_binders_mod_ok_p/2, xaf_expr_pure_items_p/3, xaf_expr_pure_p/3, xaf_bind_pat_vars_items/2, xaf_bind_pat_vars/2, xaf_type_hdr_name/1, xaf_bind_tparams_map/2, xaf_type_hdr_tparams/1, xaf_is_builtin_type_node_p/2, xaf_add_struct_field/3, xaf_add_struct_topdefs/3, xaf_add_struct_form_defs/4, xaf_add_data_var_fields/3, xaf_add_data_topdefs/2, xaf_collect_scope_defs/3, xaf_put_str_list/2, xaf_macros_exports_list/0, xaf_valid_alias_sym_p/1, xaf_parse_only_syms/3, xaf_parse_macros_imp_opts/5, xaf_find_imp_alias/1, xaf_collect_alias_conflicts/3, xaf_t1_put_if_allowed/7, xaf_apply_import_to_fctx/5, xaf_t1_uses_name_p/2, xaf_is_t1_active_head_p/2, xaf_t1_target/3, xaf_list_mem_str/2, xaf_t2_reserved_name_p/1, xaf_t2_parse_params/3, xaf_t2_quote_literal_ok_items/1, xaf_t2_quote_literal_ok_p/1, xaf_t2_validate_let_bnds/8, xaf_t2_static_type_items_ok_p/2, xaf_t2_static_type_ok_p/2, xaf_t2_validate_sym_binders/8, xaf_t2_validate_case_cls/5, xaf_t2_validate_match_cls/6, xaf_t2_validate_items/5, xaf_t2_validate_tmpl/5, xaf_t2_all_params_used_p/2, xaf_t2_bad_tmpl_head_p/1, xaf_collect_t2_macros/5, xaf_build_fold_ctx_init/3, xaf_progn_unwrap_ok_p/4, xaf_try_fold_if_t1/2, xaf_try_fold_let_t1/3, xaf_gs_scope_collides_sym_p/3, xaf_gs_scope_captured_by_arg_p/3, xaf_match_gs_binder/5, xaf_match_literal_binder_node/4, xaf_match_let_bnds/8, xaf_match_sym_binders/8, xaf_match_case_cls/4, xaf_match_match_cls/5, xaf_match_tmpl_items/4, xaf_match_tmpl/5, xaf_inst_tmpl_items/4, xaf_inst_tmpl/3, xaf_build_t2_args/3, xaf_try_one_t2_core/8, xaf_try_one_t2/4, xaf_try_fold_t2_loop/7, xaf_try_fold_t2/3, xaf_finish_list_node/6, xaf_xform_thread_steps/5, xaf_defun_head_p/1, xaf_xform_type_decl_node/3, xaf_xform_decl_items/5, xaf_xform_scope_items/8, xaf_xform_let_bnds/7, xaf_bind_pat_specials/2, xaf_xform_match_cls/5, xaf_xform_let_form/4, xaf_xform_if_form/3, xaf_skip_defun_header/1, xaf_skip_lambda_header/1, xaf_skip_defun_contracts/2, xaf_xform_node/3, xaf_xform_node_inner/3, xaf_flatten_andor_items/6]).

%% Exact match with lib/macros.aln valid-binder-p on lowercased symbol name.
xaf_valid_macro_binder_p(Low) ->
    case (Low =:= nil orelse Low =:= []) of
        true -> nil;
        false ->
            N = al_len(Low),
            case (N =:= 0) of
                true -> nil;
                false -> case (Low =:= "nil") of
                    true -> nil;
                    false -> case (Low =:= "|nil") of
                        true -> nil;
                        false -> case (Low =:= "|") of
                            true -> nil;
                            false -> case (Low =:= "t") of
                                true -> nil;
                                false -> case (al_at(Low, 0) =:= 58) of
                                    true -> nil;
                                    false -> case (al_at(Low, 0) =:= 33) of
                                        true -> nil;
                                        false -> case (Low =:= "&rest") of
                                            true -> nil;
                                            false -> case (Low =:= "quote") of
                                                true -> nil;
                                                false -> case (Low =:= "quasiquote") of
                                                    true -> nil;
                                                    false -> case (Low =:= "unquote") of
                                                        true -> nil;
                                                        false -> case (Low =:= "unquote-splicing") of
                                                            true -> nil;
                                                            false -> case ((N >= 5) andalso (al_sub(Low, 0, 5) =:= "__xa_")) of
                                                                true -> nil;
                                                                false -> case ((N >= 6) andalso (al_sub(Low, 0, 6) =:= "__xam_")) of
                                                                    true -> nil;
                                                                    false -> case ((N >= 7) andalso (al_sub(Low, 0, 7) =:= "xa-std-")) of
                                                                        true -> nil;
                                                                        false -> case (bytes_find_byte(Low, 0, 47) >= 0) of
                                                                            true -> nil;
                                                                            false -> true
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

%% Check whether a lowercased symbol ends with `#` (auto-gensym suffix syntax).
xaf_has_trailing_hash_p(Low) ->
    case (Low =:= nil orelse Low =:= []) of
        true -> nil;
        false ->
            N = al_len(Low),
            ((N >= 2) andalso (al_at(Low, al_wrap((N - 1))) =:= 35))
    end.

%% Test whether a CST node is a symbol ending with `#`.
xaf_has_trailing_hash_node_p(Nd) ->
    case al_truthy(xaf_is_sym_node(Nd)) of
        true ->
            xaf_has_trailing_hash_p(al_at(Nd, 2));
        false -> nil
    end.

%% Identify valid auto-gensym names (`foo#`, excluding keywords, caps, and qualified paths).
xaf_is_gs_sym_p(Low) ->
    case (Low =:= nil orelse Low =:= []) of
        true -> nil;
        false ->
            N = al_len(Low),
            ((N >= 2) andalso
                (al_at(Low, al_wrap((N - 1))) =:= 35) andalso
                (not (al_at(Low, 0) =:= 58)) andalso
                (not (al_at(Low, 0) =:= 33)) andalso
                (bytes_find_byte(Low, 0, 47) < 0))
    end.

%% Test whether a CST node is a valid auto-gensym symbol.
xaf_is_gs_node_p(Nd) ->
    case al_truthy(xaf_is_sym_node(Nd)) of true -> xaf_is_gs_sym_p(al_at(Nd, 2)); false -> nil end.

%% Extract the parameter name from either a plain symbol or a typed `(name Type)` parameter.
xaf_param_lhs_sym(Nd) ->
    case al_truthy(xaf_is_sym_node(Nd)) of
        true -> al_at(Nd, 2);
        false -> case ((al_at(Nd, 0) =:= list) andalso
            al_pairp(al_at(Nd, 1)) andalso
            al_truthy(xaf_is_sym_node(xaf_item_node(al_car(al_at(Nd, 1)))))) of
            true -> al_at(xaf_item_node(al_car(al_at(Nd, 1))), 2);
            false -> nil
        end
    end.

%% Unwrap the template body of either `` `form `` or `(quasiquote form)`.
xaf_qq_inner(Nd) ->
    K = al_at(Nd, 0),
    case ((K =:= quote) andalso (al_at(Nd, 1) =:= "`")) of
        true -> xaf_item_node(al_at(Nd, 2));
        false -> case ((K =:= list) andalso
            (xaf_list_len(al_at(Nd, 1)) =:= 2) andalso
            (xaf_list_head_low(Nd) =:= "quasiquote")) of
            true -> xaf_item_node(al_car(al_cdr(al_at(Nd, 1))));
            false -> nil
        end
    end.

%% Unwrap the expression inside either `,expr` or `(unquote expr)`.
xaf_unq_inner(Nd) ->
    K = al_at(Nd, 0),
    case ((K =:= quote) andalso (al_at(Nd, 1) =:= ",")) of
        true -> xaf_item_node(al_at(Nd, 2));
        false -> case ((K =:= list) andalso
            (xaf_list_len(al_at(Nd, 1)) =:= 2) andalso
            (xaf_list_head_low(Nd) =:= "unquote")) of
            true -> xaf_item_node(al_car(al_cdr(al_at(Nd, 1))));
            false -> nil
        end
    end.

%% Detect unquote-splicing forms (`,@x` or `(unquote-splicing x)`), which Tier 2 templates forbid.
xaf_is_unq_splice_p(Nd) ->
    K = al_at(Nd, 0),
    (((K =:= quote) andalso (al_at(Nd, 1) =:= ",@")) orelse
        ((K =:= list) andalso (xaf_list_head_low(Nd) =:= "unquote-splicing"))).

%% Detect nested quasiquote forms, which Tier 2 template validation rejects.
xaf_is_any_qq_p(Nd) ->
    K = al_at(Nd, 0),
    (((K =:= quote) andalso (al_at(Nd, 1) =:= "`")) orelse
        ((K =:= list) andalso (xaf_list_head_low(Nd) =:= "quasiquote"))).

%% Sum AST node counts across a list of CST items for shrinkage gating.
xaf_ast_node_count_items(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            xaf_ast_node_count_items(
                al_cdr(Items),
                al_wrap((Acc + xaf_ast_node_count(xaf_item_node(al_car(Items)))))
            )
    end.

%% Count total CST nodes in a subtree to ensure macro folds strictly reduce AST size.
xaf_ast_node_count(Nd) ->
    K = al_at(Nd, 0),
    case (K =:= atom) of
        true -> 1;
        false -> case (K =:= quote) of
            true -> al_wrap((1 + xaf_ast_node_count(xaf_item_node(al_at(Nd, 2)))));
            false -> case ((K =:= list) orelse (K =:= vec)) of
                true -> xaf_ast_node_count_items(al_at(Nd, 1), 1);
                false -> case (K =:= dot) of
                    true -> al_wrap((xaf_ast_node_count_items(al_at(Nd, 1), 1) + xaf_ast_node_count(xaf_item_node(al_at(Nd, 2)))));
                    false -> 1
                end
            end
        end
    end.

%% Accumulate comment strings from a trivia list in source order.
xaf_cst_cmts_append_triv(Triv, Acc) ->
    case (Triv =:= nil orelse Triv =:= []) of
        true -> Acc;
        false ->
            T0 = al_car(Triv),
            xaf_cst_cmts_append_triv(
                al_cdr(Triv),
                case (al_car(T0) =:= cmt) of
                    true -> al_cons(al_cdr(T0), Acc);
                    false -> Acc
                end
            )
    end.

%% Collect all comments attached to a CST item (leading trivia, inner node, and EOL).
xaf_cst_item_cmts(It, Acc) ->
    A1 = xaf_cst_cmts_append_triv(xaf_item_triv(It), Acc),
    A2 = xaf_cst_node_cmts_acc(xaf_item_node(It), A1),
    Eol = xaf_item_eol(It),
    case (al_len(Eol) > 0) of
        true -> al_cons(Eol, A2);
        false -> A2
    end.

%% Collect all comments across a sequence of CST items in source order.
xaf_cst_items_cmts(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false -> xaf_cst_items_cmts(al_cdr(Items), xaf_cst_item_cmts(al_car(Items), Acc))
    end.

%% Recursively collect every comment inside a CST node to verify lossless preservation.
xaf_cst_node_cmts_acc(Nd, Acc) ->
    K = al_at(Nd, 0),
    case (K =:= atom) of
        true -> Acc;
        false -> case (K =:= quote) of
            true -> xaf_cst_item_cmts(al_at(Nd, 2), Acc);
            false -> case ((K =:= list) orelse (K =:= vec)) of
                true -> xaf_cst_cmts_append_triv(al_at(Nd, 2), xaf_cst_items_cmts(al_at(Nd, 1), Acc));
                false -> case (K =:= dot) of
                    true -> xaf_cst_cmts_append_triv(
                        al_at(Nd, 3),
                        xaf_cst_item_cmts(al_at(Nd, 2), xaf_cst_items_cmts(al_at(Nd, 1), Acc))
                    );
                    false -> Acc
                end
            end
        end
    end.

%% Fast-path check for whether a trivia list holds any `'cmt` entry so macro folding can skip comment-diffing when none exist.
xaf_triv_has_cmt_p(Triv) ->
    case (Triv =:= nil orelse Triv =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Triv)) =:= cmt) of
            true -> true;
            false -> xaf_triv_has_cmt_p(al_cdr(Triv))
        end
    end.

%% Check whether a CST item carries leading, end-of-line, or nested comments so lossless folding can short-circuit on comment-free nodes.
xaf_cst_item_has_cmts_p(It) ->
    case xaf_triv_has_cmt_p(xaf_item_triv(It)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (al_len(xaf_item_eol(It)) > 0) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xaf_cst_has_cmts_p(xaf_item_node(It))
            end
    end.

%% Return true on the first CST item in a list that contains any comment.
xaf_cst_items_has_cmts_p(Items) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> nil;
        false -> case al_truthy(xaf_cst_item_has_cmts_p(al_car(Items))) of
            true -> true;
            false -> xaf_cst_items_has_cmts_p(al_cdr(Items))
        end
    end.

%% Recursively detect whether any comment lives inside a CST node (quotes, lists, vectors, and dotted pairs).
xaf_cst_has_cmts_p(Nd) ->
    K = al_at(Nd, 0),
    case (K =:= atom) of
        true -> nil;
        false -> case (K =:= quote) of
            true -> xaf_cst_item_has_cmts_p(al_at(Nd, 2));
            false -> case ((K =:= list) orelse (K =:= vec)) of
                true -> case xaf_triv_has_cmt_p(al_at(Nd, 2)) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xaf_cst_items_has_cmts_p(al_at(Nd, 1))
                end;
                false -> case (K =:= dot) of
                    true -> case xaf_triv_has_cmt_p(al_at(Nd, 3)) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xaf_cst_item_has_cmts_p(al_at(Nd, 2)) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    xaf_cst_items_has_cmts_p(al_at(Nd, 1))
                            end
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Return the ordered list of all comment strings inside a CST node for equality checking.
xaf_cst_node_cmts(Nd) ->
    lists:reverse(xaf_cst_node_cmts_acc(Nd, nil)).

%% Check whether a trait method declaration or an impl member definition in this file binds a name.
%% This set only ever blocks a fold (a call to such a name resolves to the method, not to a macro);
%% it is deliberately separate from `topdefs`, which `xaf-tmpl-sym-mod-unsafe-p` also reads to permit folds.
% local
xaf_tim_shadowed_p(Sym, Bound) ->
    case ((Sym =:= nil orelse Sym =:= []) orelse (Bound =:= nil orelse Bound =:= [])) of
        true -> nil;
        false ->
            M = maps:get("__xaf_tim_defs__", Bound, nil),
            ((not (M =:= nil orelse M =:= [])) andalso (not al_null(maps:get(Sym, M, nil))))
    end.

%% Verify a core operator or target macro name is not shadowed by locals, top-level defs, or macros.
xaf_core_unshadowed_p(Sym, Bound, Fctx) ->
    Topdefs = al_at(Fctx, 2),
    Mcnts = al_at(Fctx, 3),
    (al_null(maps:get(Sym, Bound, nil)) andalso
        al_null(maps:get(Sym, Topdefs, nil)) andalso
        al_null(maps:get(Sym, Mcnts, nil)) andalso
        (not al_truthy(xaf_tim_shadowed_p(Sym, Bound))) andalso
        (not al_truthy(xaf_has_mac_p(Sym, Bound)))).

%% Whitelist side-effect-free pure operations safe to duplicate when collapsing repeated macro parameters.
xaf_pure_op_p(Hn) ->
    ((Hn =:= "+") orelse
        (Hn =:= "-") orelse
        (Hn =:= "*") orelse
        (Hn =:= "fx+") orelse
        (Hn =:= "fx-") orelse
        (Hn =:= "fx*") orelse
        (Hn =:= "f64+") orelse
        (Hn =:= "f64-") orelse
        (Hn =:= "f64*") orelse
        (Hn =:= "bitand") orelse
        (Hn =:= "bitor") orelse
        (Hn =:= "bitxor") orelse
        (Hn =:= "shl") orelse
        (Hn =:= "shr") orelse
        (Hn =:= "fxand") orelse
        (Hn =:= "fxor") orelse
        (Hn =:= "fxxor") orelse
        (Hn =:= "fxshl") orelse
        (Hn =:= "fxshr") orelse
        (Hn =:= "=") orelse
        (Hn =:= "<") orelse
        (Hn =:= ">") orelse
        (Hn =:= "<=") orelse
        (Hn =:= ">=") orelse
        (Hn =:= "fx=") orelse
        (Hn =:= "fx<") orelse
        (Hn =:= "fx>") orelse
        (Hn =:= "fx<=") orelse
        (Hn =:= "fx>=") orelse
        (Hn =:= "f64=") orelse
        (Hn =:= "f64<") orelse
        (Hn =:= "f64>") orelse
        (Hn =:= "f64<=") orelse
        (Hn =:= "f64>=") orelse
        (Hn =:= "eq") orelse
        (Hn =:= "equal") orelse
        (Hn =:= "null") orelse
        (Hn =:= "not") orelse
        (Hn =:= "pairp") orelse
        (Hn =:= "symbolp") orelse
        (Hn =:= "stringp") orelse
        (Hn =:= "numberp") orelse
        (Hn =:= "vecp") orelse
        (Hn =:= "mapp") orelse
        (Hn =:= "cons") orelse
        (Hn =:= "list") orelse
        (Hn =:= "vec") orelse
        (Hn =:= "len") orelse
        (Hn =:= "cat") orelse
        (Hn =:= "str") orelse
        (Hn =:= "string-downcase") orelse
        (Hn =:= "string-upcase") orelse
        (Hn =:= "reverse") orelse
        (Hn =:= "append") orelse
        (Hn =:= "and") orelse
        (Hn =:= "or") orelse
        (Hn =:= "if")).

%% Identify built-in core symbols and keywords that remain safe even in scopes with opaque imports.
xaf_is_core_sym_p(S) ->
    case (S =:= "t") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (S =:= "nil") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (S =:= "else") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (S =:= "otherwise") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (S =:= "_") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case ((al_len(S) > 0) andalso (al_at(S, 0) =:= 58)) of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case xaf_thread_bad_head_p(S) of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case xaf_is_core_fn_p(S) of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case xaf_pure_op_p(S) of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (S =:= "f64/") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (S =:= "bytes-concat") of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case (S =:= "bytes-find-byte") of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case (S =:= "string-find") of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case (S =:= "char-code-at") of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case (S =:= "read-file") of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            case (S =:= "write-file") of
                                                                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                _ ->
                                                                                                                                    case (S =:= "map-keys") of
                                                                                                                                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                                                                                        _ ->
                                                                                                                                            case (S =:= "map-len") of
                                                                                                                                                AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                                                                                                                                _ ->
                                                                                                                                                    case (S =:= "map-get") of
                                                                                                                                                        AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                                                                                                                                        _ ->
                                                                                                                                                            case (S =:= "map-has") of
                                                                                                                                                                AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                                                                                                                                                _ ->
                                                                                                                                                                    case (S =:= "map-put") of
                                                                                                                                                                        AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                                                                                                                                                        _ ->
                                                                                                                                                                            case (S =:= "map-del") of
                                                                                                                                                                                AlOr_22 when AlOr_22 =/= nil, AlOr_22 =/= false -> AlOr_22;
                                                                                                                                                                                _ ->
                                                                                                                                                                                    case (S =:= "make-map") of
                                                                                                                                                                                        AlOr_23 when AlOr_23 =/= nil, AlOr_23 =/= false -> AlOr_23;
                                                                                                                                                                                        _ ->
                                                                                                                                                                                            case (S =:= "vec-len") of
                                                                                                                                                                                                AlOr_24 when AlOr_24 =/= nil, AlOr_24 =/= false -> AlOr_24;
                                                                                                                                                                                                _ ->
                                                                                                                                                                                                    case (S =:= "vec-ref") of
                                                                                                                                                                                                        AlOr_25 when AlOr_25 =/= nil, AlOr_25 =/= false -> AlOr_25;
                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                            case xaf_t21_vec_builtin_p(S) of
                                                                                                                                                                                                                AlOr_26 when AlOr_26 =/= nil, AlOr_26 =/= false -> AlOr_26;
                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                    ((S =:= "pvecp") orelse
                                                                                                                                                                                                                        (S =:= "pvec-empty") orelse
                                                                                                                                                                                                                        (S =:= "pvec-len") orelse
                                                                                                                                                                                                                        (S =:= "pvec-ref") orelse
                                                                                                                                                                                                                        (S =:= "pvec-set") orelse
                                                                                                                                                                                                                        (S =:= "pvec-push") orelse
                                                                                                                                                                                                                        (S =:= "i64") orelse
                                                                                                                                                                                                                        (S =:= "f64") orelse
                                                                                                                                                                                                                        (S =:= "num") orelse
                                                                                                                                                                                                                        (S =:= "number") orelse
                                                                                                                                                                                                                        (S =:= "bool") orelse
                                                                                                                                                                                                                        (S =:= "any") orelse
                                                                                                                                                                                                                        (S =:= "pvec") orelse
                                                                                                                                                                                                                        (S =:= "f64-vec") orelse
                                                                                                                                                                                                                        (S =:= "i64-vec") orelse
                                                                                                                                                                                                                        (S =:= "f32-vec") orelse
                                                                                                                                                                                                                        (S =:= "i32-vec") orelse
                                                                                                                                                                                                                        (S =:= "u8-vec"))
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

%% Reject template symbols that module qualification or opaque imports could rebind at expansion time.
xaf_tmpl_sym_mod_unsafe_p(Sym, Fctx) ->
    case ((Fctx =:= nil orelse Fctx =:= []) orelse (Sym =:= nil orelse Sym =:= [])) of
        true -> nil;
        false ->
            Sl = xaf_find_last_slash(Sym, al_wrap((al_len(Sym) - 1))),
            case ((Sl > 0) andalso
                (not (Sym =:= "/")) andalso
                (not (Sym =:= "fx/")) andalso
                (not (Sym =:= "f64/"))) of
                true -> maps:is_key(al_sub(Sym, 0, Sl), al_at(Fctx, 6));
                false ->
                    ModLocals = al_at(Fctx, 4),
                    ImpSyms = al_at(Fctx, 5),
                    HasOpaque = al_at(Fctx, 7),
                    FileTopdefs = al_at(Fctx, 8),
                    case ((not (ModLocals =:= nil orelse ModLocals =:= [])) andalso maps:is_key(Sym, ModLocals)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case maps:is_key(Sym, ImpSyms) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case al_truthy(HasOpaque) of
                                        true ->
                                            ((not al_truthy(xaf_is_core_sym_p(Sym))) andalso (not maps:is_key(Sym, FileTopdefs)));
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

%% Reject literal binders in templates or `when-let` that would shadow module-local or imported symbols.
xaf_binder_mod_unsafe_p(V, Fctx) ->
    case ((Fctx =:= nil orelse Fctx =:= []) orelse (V =:= nil orelse V =:= [])) of
        true -> nil;
        false ->
            ModLocals = al_at(Fctx, 4),
            ImpSyms = al_at(Fctx, 5),
            HasOpaque = al_at(Fctx, 7),
            case HasOpaque of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (((not (ModLocals =:= nil orelse ModLocals =:= [])) andalso maps:is_key(V, ModLocals)) orelse
                        maps:is_key(V, ImpSyms))
            end
    end.

%% Verify a `match` pattern binds no symbol (including Wave-T18 record puns and typed patterns)
%% that collides with module-local or imported names.
xaf_pat_binders_mod_ok_p(PatNd, Fctx) ->
    case (Fctx =:= nil orelse Fctx =:= []) of
        true -> true;
        false ->
            xaf_all_p(
                maps:keys(xaf_bind_pat_vars(PatNd, #{})),
                fun(V) -> ((V =:= "t") orelse (not al_truthy(xaf_binder_mod_unsafe_p(V, Fctx)))) end
            )
    end.

%% Check that every argument item in a call is provably side-effect-free.
xaf_expr_pure_items_p(Items, Bound, Fctx) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> true;
        false -> case al_truthy(xaf_expr_pure_p(xaf_item_node(al_car(Items)), Bound, Fctx)) of
            true -> xaf_expr_pure_items_p(al_cdr(Items), Bound, Fctx);
            false -> nil
        end
    end.

%% Determine if an expression is provably pure so duplicating it across repeated macro parameters preserves semantics.
xaf_expr_pure_p(Nd, Bound, Fctx) ->
    K = al_at(Nd, 0),
    case (K =:= atom) of
        true -> true;
        false -> case (K =:= quote) of
            true -> (al_at(Nd, 1) =:= "'");
            false -> case (K =:= vec) of
                true -> true;
                false -> case (K =:= list) of
                    true -> Items = al_at(Nd, 1),
                    case (Items =:= nil orelse Items =:= []) of
                        true -> nil;
                        false ->
                            Hn = xaf_sym_low(xaf_item_node(al_car(Items))),
                            case (Hn =:= nil orelse Hn =:= []) of
                                true -> nil;
                                false -> case (Hn =:= "quote") of
                                    true -> xaf_core_unshadowed_p("quote", Bound, Fctx);
                                    false -> case (al_truthy(xaf_pure_op_p(Hn)) andalso
                                        al_truthy(xaf_core_unshadowed_p(Hn, Bound, Fctx)) andalso
                                        (not al_truthy(xaf_is_user_mac_p(Hn, Bound)))) of
                                        true -> xaf_expr_pure_items_p(al_cdr(Items), Bound, Fctx);
                                        false -> nil
                                    end
                                end
                            end
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Add all pattern-bound variables across a list of sub-patterns to the lexical bound map.
xaf_bind_pat_vars_items(Items, Bound) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Bound;
        false -> xaf_bind_pat_vars_items(al_cdr(Items), xaf_bind_pat_vars(xaf_item_node(al_car(Items)), Bound))
    end.

%% Collect variables bound by a `match` pattern into the lexical scope map.
xaf_bind_pat_vars(PatNd, Bound) ->
    K = al_at(PatNd, 0),
    case (K =:= atom) of
        true -> case al_truthy(xaf_is_sym_node(PatNd)) of
            true ->
                Low = al_at(PatNd, 2),
                case ((Low =:= "_") orelse (Low =:= "nil") orelse ((al_len(Low) > 0) andalso (al_at(Low, 0) =:= 58))) of
                    true -> Bound;
                    false -> al_put(Bound, Low, true)
                end;
            false -> Bound
        end;
        false -> case (K =:= quote) of
            true -> Bound;
            false -> case (K =:= vec) of
                true -> xaf_bind_pat_vars_items(al_at(PatNd, 1), Bound);
                false -> case (K =:= dot) of
                    true -> xaf_bind_pat_vars(xaf_item_node(al_at(PatNd, 2)), xaf_bind_pat_vars_items(al_at(PatNd, 1), Bound));
                    false -> case (K =:= list) of
                        true -> Items = al_at(PatNd, 1),
                        case (Items =:= nil orelse Items =:= []) of
                            true -> Bound;
                            false ->
                                Hn = xaf_sym_low(xaf_item_node(al_car(Items))),
                                case (Hn =:= "quote") of
                                    true -> Bound;
                                    false -> case ((Hn =:= ":") andalso al_pairp(al_cdr(Items))) of
                                        true -> xaf_bind_pat_vars(xaf_item_node(al_car(al_cdr(Items))), Bound);
                                        false -> case (Hn =:= "record") of
                                            true -> xaf_t18_bind_rec_pat_vars(al_cdr(Items), Bound);
                                            false -> xaf_bind_pat_vars_items(al_cdr(Items), Bound)
                                        end
                                    end
                                end
                        end;
                        false -> Bound
                    end
                end
            end
        end
    end.

%% Scope definition & macro harvesting for Tier 1 and Tier 2
%% Extract the type or field name from either a plain symbol or parameterized `(Name T...)` header.
xaf_type_hdr_name(Nd) ->
    case al_truthy(xaf_is_sym_node(Nd)) of
        true -> al_at(Nd, 2);
        false -> case ((al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1))) of
            true -> xaf_sym_low(xaf_item_node(al_car(al_at(Nd, 1))));
            false -> nil
        end
    end.

%% Resolve one generic header element to its type variable: bare `a` or constrained `(a Ord Show)`.
%% Returns nil for `!`-prefixed effect variables and anything that is not a type variable.
% local
xaf_tparam_name(Pn) ->
    Snd = case al_truthy(xaf_is_sym_node(Pn)) of
        true -> Pn;
        false -> case ((al_at(Pn, 0) =:= list) andalso al_pairp(al_at(Pn, 1))) of
            true -> H = xaf_item_node(al_car(al_at(Pn, 1))),
            case al_truthy(xaf_is_sym_node(H)) of
                true -> H;
                false -> nil
            end;
            false -> nil
        end
    end,
    case (Snd =:= nil orelse Snd =:= []) of
        true -> nil;
        false ->
            S = al_at(Snd, 2),
            case ((al_len(S) > 0) andalso (not (al_at(S, 0) =:= 33))) of
                true -> S;
                false -> nil
            end
    end.

%% Collect value type parameter names from a header list, stopping at `:where` and skipping `!`-prefixed effect variables.
xaf_bind_tparams_map(Pitems, Bmap) ->
    case ((Pitems =:= nil orelse Pitems =:= []) orelse
        (xaf_sym_low(xaf_item_node(al_car(Pitems))) =:= ":where")) of
        true -> Bmap;
        false ->
            Nm = xaf_tparam_name(xaf_item_node(al_car(Pitems))),
            case (Nm =:= nil orelse Nm =:= []) of
                true -> xaf_bind_tparams_map(al_cdr(Pitems), Bmap);
                false -> xaf_bind_tparams_map(al_cdr(Pitems), al_put(Bmap, Nm, true))
            end
    end.

%% Collect generic value type parameter names from a parameterized `def`/`struct`/`data` header (excluding `!e` effect vars).
xaf_type_hdr_tparams(Nd) ->
    case ((al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1)) andalso al_pairp(al_cdr(al_at(Nd, 1)))) of
        true -> xaf_bind_tparams_map(al_cdr(al_at(Nd, 1)), #{});
        false -> #{}
    end.

%% Recognize built-in, `!Type`, singleton, compound, or type-parameter annotations in struct field specs.
xaf_is_builtin_type_node_p(Nd, Tparams) ->
    case (al_at(Nd, 0) =:= list) of
        true -> true;
        false -> case al_truthy(xaf_is_singleton_type_p(Nd)) of
            true -> true;
            false -> case al_truthy(xaf_is_sym_node(Nd)) of
                true -> S = al_at(Nd, 2),
                (maps:is_key(S, Tparams) orelse
                    ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33)) orelse
                    (S =:= "int") orelse
                    (S =:= "i64") orelse
                    (S =:= "f64") orelse
                    (S =:= "num") orelse
                    (S =:= "number") orelse
                    (S =:= "str") orelse
                    (S =:= "string") orelse
                    (S =:= "bool") orelse
                    (S =:= "any") orelse
                    (S =:= "list") orelse
                    (S =:= "vec") orelse
                    (S =:= "pvec") orelse
                    (S =:= "map") orelse
                    (S =:= "pair") orelse
                    (S =:= "tuple") orelse
                    (S =:= "future") orelse
                    (S =:= "f64-vec") orelse
                    (S =:= "i64-vec") orelse
                    (S =:= "f32-vec") orelse
                    (S =:= "i32-vec") orelse
                    (S =:= "u8-vec") orelse
                    (S =:= "bytes") orelse
                    (S =:= "chan") orelse
                    (S =:= "pid") orelse
                    (S =:= "symbol") orelse
                    (S =:= "sym") orelse
                    (S =:= "fn"));
                false -> nil
            end
        end
    end.

%% Register generated `struct-field` accessor and `struct-with-field` updater names in topdefs.
xaf_add_struct_field(Sname, Fn, Topdefs) ->
    case (Fn =:= nil orelse Fn =:= []) of
        true -> Topdefs;
        false -> al_put(al_put(Topdefs, (Sname ++ "-" ++ Fn), true), (Sname ++ "-with-" ++ Fn), true)
    end.

%% Register field accessors/updaters for every field spec in a `struct` definition.
xaf_add_struct_topdefs(Sname, Fields, Topdefs) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Topdefs;
        false ->
            Fnd = xaf_item_node(al_car(Fields)),
            Fn = xaf_type_hdr_name(Fnd),
            xaf_add_struct_topdefs(Sname, al_cdr(Fields), xaf_add_struct_field(Sname, Fn, Topdefs))
    end.

%% Register constructor, predicate, and field helpers generated by a `struct`/`defstruct` form.
xaf_add_struct_form_defs(Sn, HdrNd, R2, Topdefs) ->
    T1 = al_put(al_put(al_put(Topdefs, Sn, true), ("make-" ++ Sn), true), (Sn ++ "-p"), true),
    case (R2 =:= nil orelse R2 =:= []) of
        true -> T1;
        false -> case (al_null(al_cdr(R2)) andalso (al_at(xaf_item_node(al_car(R2)), 0) =:= list)) of
            true -> F0its = al_at(xaf_item_node(al_car(R2)), 1),
            case (F0its =:= nil orelse F0its =:= []) of
                true -> T1;
                false -> case (al_at(xaf_item_node(al_car(F0its)), 0) =:= list) of
                    true -> xaf_add_struct_topdefs(Sn, F0its, T1);
                    false -> case (not (xaf_list_len(F0its) =:= 2)) of
                        true -> xaf_add_struct_topdefs(Sn, F0its, T1);
                        false -> Tparams = xaf_type_hdr_tparams(HdrNd),
                        A0 = xaf_sym_low(xaf_item_node(al_car(F0its))),
                        BNd = xaf_item_node(al_car(al_cdr(F0its))),
                        T2 = xaf_add_struct_field(Sn, A0, T1),
                        case al_truthy(xaf_is_builtin_type_node_p(BNd, Tparams)) of
                            true -> T2;
                            false -> xaf_add_struct_field(Sn, xaf_sym_low(BNd), T2)
                        end
                    end
                end
            end;
            false -> xaf_add_struct_topdefs(Sn, R2, T1)
        end
    end.

%% Register field accessor names generated for an ADT variant's payload fields.
xaf_add_data_var_fields(Vname, Fspecs, Topdefs) ->
    case (Fspecs =:= nil orelse Fspecs =:= []) of
        true -> Topdefs;
        false ->
            Fnd = xaf_item_node(al_car(Fspecs)),
            Fn = xaf_type_hdr_name(Fnd),
            xaf_add_data_var_fields(
                Vname,
                al_cdr(Fspecs),
                case (Fn =:= nil orelse Fn =:= []) of
                    true -> Topdefs;
                    false -> al_put(Topdefs, (Vname ++ "-" ++ Fn), true)
                end
            )
    end.

%% Register constructors, predicates, and field accessors for every variant of a `data` definition.
xaf_add_data_topdefs(Vars, Topdefs) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> Topdefs;
        false ->
            Vnd = xaf_item_node(al_car(Vars)),
            Vn = xaf_type_hdr_name(Vnd),
            case (Vn =:= nil orelse Vn =:= []) of
                true -> xaf_add_data_topdefs(al_cdr(Vars), Topdefs);
                false ->
                    T1 = al_put(al_put(Topdefs, Vn, true), (Vn ++ "-p"), true),
                    T2 = case ((al_at(Vnd, 0) =:= list) andalso al_pairp(al_cdr(al_at(Vnd, 1)))) of
                        true -> xaf_add_data_var_fields(Vn, al_cdr(al_at(Vnd, 1)), T1);
                        false -> T1
                    end,
                    xaf_add_data_topdefs(al_cdr(Vars), T2)
            end
    end.

%% Harvest all top-level/module value definitions and macro occurrence counts for shadowing checks.
xaf_collect_scope_defs(Items, Topdefs, Mcnts) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, Topdefs, Mcnts};
        false ->
            Nd = xaf_item_node(al_car(Items)),
            case ((al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1))) of
                true ->
                    Xs = al_at(Nd, 1),
                    Hn = xaf_sym_low(xaf_item_node(al_car(Xs))),
                    case ((Hn =:= "defmacro") andalso al_pairp(al_cdr(Xs))) of
                        true -> Mn = xaf_sym_low(xaf_item_node(al_car(al_cdr(Xs)))),
                        case (Mn =:= nil orelse Mn =:= []) of
                            true -> xaf_collect_scope_defs(al_cdr(Items), Topdefs, Mcnts);
                            false ->
                                xaf_collect_scope_defs(
                                    al_cdr(Items),
                                    Topdefs,
                                    al_put(Mcnts, Mn, al_wrap((al_map_get_or(Mcnts, Mn, 0) + 1)))
                                )
                        end;
                        false -> case (al_truthy(xaf_defun_head_p(Hn)) andalso al_pairp(al_cdr(Xs))) of
                            true -> Fn = xaf_type_hdr_name(xaf_item_node(al_car(al_cdr(Xs)))),
                            xaf_collect_scope_defs(
                                al_cdr(Items),
                                case (Fn =:= nil orelse Fn =:= []) of
                                    true -> Topdefs;
                                    false -> al_put(Topdefs, Fn, true)
                                end,
                                Mcnts
                            );
                            false -> case ((Hn =:= "defvar") andalso al_pairp(al_cdr(Xs))) of
                                true -> Fn_1 = xaf_sym_low(xaf_item_node(al_car(al_cdr(Xs)))),
                                xaf_collect_scope_defs(
                                    al_cdr(Items),
                                    case (Fn_1 =:= nil orelse Fn_1 =:= []) of
                                        true -> Topdefs;
                                        false -> al_put(Topdefs, Fn_1, true)
                                    end,
                                    Mcnts
                                );
                                false -> case (((Hn =:= "struct") orelse (Hn =:= "defstruct")) andalso al_pairp(al_cdr(Xs))) of
                                    true -> HdrNd = xaf_item_node(al_car(al_cdr(Xs))),
                                    Sn = xaf_type_hdr_name(HdrNd),
                                    T2 = case (Sn =:= nil orelse Sn =:= []) of
                                        true -> Topdefs;
                                        false -> xaf_add_struct_form_defs(Sn, HdrNd, al_cdr(al_cdr(Xs)), Topdefs)
                                    end,
                                    xaf_collect_scope_defs(al_cdr(Items), T2, Mcnts);
                                    false -> case ((Hn =:= "newtype") andalso al_pairp(al_cdr(Xs))) of
                                        true -> Sn_1 = xaf_type_hdr_name(xaf_item_node(al_car(al_cdr(Xs)))),
                                        T2_1 = case (Sn_1 =:= nil orelse Sn_1 =:= []) of
                                            true -> Topdefs;
                                            false -> xaf_t21a_add_newtype_defs(Sn_1, al_cdr(al_cdr(Xs)), Topdefs)
                                        end,
                                        xaf_collect_scope_defs(al_cdr(Items), T2_1, Mcnts);
                                        false -> case ((Hn =:= "data") andalso al_pairp(al_cdr(Xs))) of
                                            true -> Dn = xaf_type_hdr_name(xaf_item_node(al_car(al_cdr(Xs)))),
                                            T1 = case (Dn =:= nil orelse Dn =:= []) of
                                                true -> Topdefs;
                                                false -> al_put(al_put(Topdefs, Dn, true), (Dn ++ "-p"), true)
                                            end,
                                            T2_2 = xaf_add_data_topdefs(al_cdr(al_cdr(Xs)), T1),
                                            xaf_collect_scope_defs(al_cdr(Items), T2_2, Mcnts);
                                            false -> case ((Hn =:= "type") andalso al_pairp(al_cdr(Xs))) of
                                                true -> Tn = xaf_type_hdr_name(xaf_item_node(al_car(al_cdr(Xs)))),
                                                xaf_collect_scope_defs(
                                                    al_cdr(Items),
                                                    case (Tn =:= nil orelse Tn =:= []) of
                                                        true -> Topdefs;
                                                        false -> al_put(Topdefs, Tn, true)
                                                    end,
                                                    Mcnts
                                                );
                                                false -> xaf_collect_scope_defs(al_cdr(Items), Topdefs, Mcnts)
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end;
                false -> xaf_collect_scope_defs(al_cdr(Items), Topdefs, Mcnts)
            end
    end.

%% Insert a list of string keys into a HAMT map with value `t`.
% -spec xaf_put_str_list(xaf_strlist(), xaf_strset()) -> xaf_strset().
xaf_put_str_list(Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false -> xaf_put_str_list(al_cdr(Ks), al_put(M, al_car(Ks), true))
    end.

%% Return the canonical list of macro names exported by standard `lib/macros.aln`.
% -spec xaf_macros_exports_list() -> xaf_strlist().
xaf_macros_exports_list() ->
    [
        "when",
        "unless",
        "if-let",
        "when-let",
        "->",
        "doto",
        "let-ok",
        "cond-let",
        "some->",
        "as->",
        "cond->",
        "and-let*",
        "let-result",
        "let-some",
        "do-with"
    ].

%% Validate a module alias or `:only` symbol name (non-keyword, non-cap, unqualified).
xaf_valid_alias_sym_p(Low) ->
    ((not (Low =:= nil orelse Low =:= [])) andalso
        (al_len(Low) > 0) andalso
        (not (al_at(Low, 0) =:= 58)) andalso
        (not (al_at(Low, 0) =:= 33)) andalso
        (bytes_find_byte(Low, 0, 47) < 0)).

%% Parse the symbol list following `:only` in an `(import ...)` form.
xaf_parse_only_syms(Items, Acc, Ks) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, true, Acc, lists:reverse(Ks)};
        false ->
            S = xaf_sym_low(xaf_item_node(al_car(Items))),
            case ((not (S =:= nil orelse S =:= [])) andalso al_truthy(xaf_valid_alias_sym_p(S))) of
                true -> xaf_parse_only_syms(al_cdr(Items), al_put(Acc, S, true), al_cons(S, Ks));
                false -> {values, nil, nil, nil}
            end
    end.

%% Parse `:as` and `:only` options on an `(import ...)` form, failing closed on unknown options.
xaf_parse_macros_imp_opts(Opts, Alias, Onlymap, Onlykeys, HasOnly) ->
    case (Opts =:= nil orelse Opts =:= []) of
        true -> {values, true, Alias, Onlymap, Onlykeys, HasOnly};
        false ->
            Kw = xaf_sym_low(xaf_item_node(al_car(Opts))),
            case (Kw =:= ":as") of
                true -> case ((not (Alias =:= nil orelse Alias =:= [])) orelse al_null(al_cdr(Opts))) of
                    true -> {values, nil, nil, nil, nil, nil};
                    false ->
                        Al = xaf_sym_low(xaf_item_node(al_car(al_cdr(Opts)))),
                        case (not al_truthy(xaf_valid_alias_sym_p(Al))) of
                            true -> {values, nil, nil, nil, nil, nil};
                            false -> xaf_parse_macros_imp_opts(al_cdr(al_cdr(Opts)), Al, Onlymap, Onlykeys, HasOnly)
                        end
                end;
                false -> case (Kw =:= ":only") of
                    true -> case (al_truthy(HasOnly) orelse al_null(al_cdr(Opts))) of
                        true -> {values, nil, nil, nil, nil, nil};
                        false ->
                            Ond = xaf_item_node(al_car(al_cdr(Opts))),
                            case (not (al_at(Ond, 0) =:= list)) of
                                true -> {values, nil, nil, nil, nil, nil};
                                false ->
                                    {values, Ok, Om, Oks} = xaf_parse_only_syms(al_at(Ond, 1), #{}, nil),
                                    case (Ok =:= nil orelse Ok =:= []) of
                                        true -> {values, nil, nil, nil, nil, nil};
                                        false -> xaf_parse_macros_imp_opts(al_cdr(al_cdr(Opts)), Alias, Om, Oks, true)
                                    end
                            end
                    end;
                    false -> {values, nil, nil, nil, nil, nil}
                end
            end
    end.

%% Extract the `:as` alias symbol from an import option list, if present.
xaf_find_imp_alias(Opts) ->
    case (Opts =:= nil orelse Opts =:= []) of
        true -> nil;
        false ->
            Kw = xaf_sym_low(xaf_item_node(al_car(Opts))),
            case ((Kw =:= ":as") andalso al_pairp(al_cdr(Opts))) of
                true -> xaf_sym_low(xaf_item_node(al_car(al_cdr(Opts))));
                false -> xaf_find_imp_alias(al_cdr(Opts))
            end
    end.

%% Detect module alias collisions across imports so Tier 1 folding never emits an ambiguous prefix.
xaf_collect_alias_conflicts(Items, Mmods, Amap) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Amap;
        false ->
            Nd = xaf_item_node(al_car(Items)),
            case ((al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1))) of
                true ->
                    Xs = al_at(Nd, 1),
                    Hn = xaf_sym_low(xaf_item_node(al_car(Xs))),
                    case ((Hn =:= "import") andalso al_pairp(al_cdr(Xs))) of
                        true ->
                            Modn = xaf_sym_low(xaf_item_node(al_car(al_cdr(Xs)))),
                            case (Modn =:= nil orelse Modn =:= []) of
                                true -> xaf_collect_alias_conflicts(al_cdr(Items), Mmods, Amap);
                                false ->
                                    Al0 = xaf_find_imp_alias(al_cdr(al_cdr(Xs))),
                                    Al = case (Al0 =:= nil orelse Al0 =:= []) of
                                        true -> Modn;
                                        false -> Al0
                                    end,
                                    Prev = maps:get(Al, Amap, nil),
                                    Val = case (maps:is_key(Al, Mmods) andalso (not (Al =:= Modn))) of
                                        true -> "__conflict__";
                                        false -> case ((not (Prev =:= nil orelse Prev =:= [])) andalso (not (Prev =:= Modn))) of
                                            true -> "__conflict__";
                                            false -> Modn
                                        end
                                    end,
                                    xaf_collect_alias_conflicts(al_cdr(Items), Mmods, al_put(Amap, Al, Val))
                            end;
                        false -> xaf_collect_alias_conflicts(al_cdr(Items), Mmods, Amap)
                    end;
                false -> xaf_collect_alias_conflicts(al_cdr(Items), Mmods, Amap)
            end
    end.

%% Activate a Tier 1 macro (`when`/`unless`/`when-let`/`if-let`) in the fold table unless shadowed or filtered.
% -spec xaf_t1_put_if_allowed(xaf_strmap(), string(), string(), any(), any(), xaf_strset(), any()) -> xaf_strmap().
xaf_t1_put_if_allowed(T1Map, Cname, Pfx, Onlymap, HasOnly, ImpSyms, Alias) ->
    case (maps:is_key(Cname, T1Map) orelse
        ((Alias =:= nil orelse Alias =:= []) andalso maps:is_key(Cname, ImpSyms)) orelse
        (al_truthy(HasOnly) andalso al_null(maps:get(Cname, Onlymap, nil)))) of
        true -> T1Map;
        false -> al_put(T1Map, Cname, (Pfx ++ Cname))
    end.

%% Update the fold context in source order upon encountering an `(import ...)` form.
xaf_apply_import_to_fctx(Nd, Fctx, Mmods, ModExports, Aconf) ->
    case ((Fctx =:= nil orelse Fctx =:= []) orelse (not (al_at(Nd, 0) =:= list))) of
        true -> Fctx;
        false ->
            Xs = al_at(Nd, 1),
            case ((Xs =:= nil orelse Xs =:= []) orelse
                al_null(al_cdr(Xs)) orelse
                (not (xaf_sym_low(xaf_item_node(al_car(Xs))) =:= "import"))) of
                true -> Fctx;
                false ->
                    T1Map = al_at(Fctx, 0),
                    T2List = al_at(Fctx, 1),
                    Topdefs = al_at(Fctx, 2),
                    Mcnts = al_at(Fctx, 3),
                    ModLocals = al_at(Fctx, 4),
                    ImpSyms = al_at(Fctx, 5),
                    ImpAliases = al_at(Fctx, 6),
                    HasOpaque = al_at(Fctx, 7),
                    FileTopdefs = al_at(Fctx, 8),
                    Modn = xaf_sym_low(xaf_item_node(al_car(al_cdr(Xs)))),
                    case (Modn =:= nil orelse Modn =:= []) of
                        true -> al_vec([T1Map, T2List, Topdefs, Mcnts, ModLocals, ImpSyms, ImpAliases, true, FileTopdefs]);
                        false ->
                            {values, Ok, Alias, Onlymap, Onlykeys, HasOnly} = xaf_parse_macros_imp_opts(al_cdr(al_cdr(Xs)), nil, nil, nil, nil),
                            case (Ok =:= nil orelse Ok =:= []) of
                                true ->
                                    Al0 = xaf_find_imp_alias(al_cdr(al_cdr(Xs))),
                                    Aliases2 = case (Al0 =:= nil orelse Al0 =:= []) of
                                        true -> ImpAliases;
                                        false -> al_put(ImpAliases, Al0, true)
                                    end,
                                    al_vec([T1Map, T2List, Topdefs, Mcnts, ModLocals, ImpSyms, Aliases2, true, FileTopdefs]);
                                false ->
                                    Aliases2_1 = case (Alias =:= nil orelse Alias =:= []) of
                                        true -> ImpAliases;
                                        false -> al_put(ImpAliases, Alias, true)
                                    end,
                                    IsLocalMod = maps:is_key(Modn, ModExports),
                                    IsStdMacros = ((Modn =:= "macros") andalso
                                        (not maps:is_key("macros", Mmods)) andalso
                                        (not al_truthy(IsLocalMod))),
                                    T1New = case (al_truthy(IsStdMacros) andalso
                                        ((Alias =:= nil orelse Alias =:= []) orelse (maps:get(Alias, Aconf, nil) =:= "macros"))) of
                                        true ->
                                            Pfx = case (Alias =:= nil orelse Alias =:= []) of
                                                true -> "";
                                                false -> (Alias ++ "/")
                                            end,
                                            M1 = xaf_t1_put_if_allowed(T1Map, "when", Pfx, Onlymap, HasOnly, ImpSyms, Alias),
                                            M2 = xaf_t1_put_if_allowed(M1, "unless", Pfx, Onlymap, HasOnly, ImpSyms, Alias),
                                            M3 = xaf_t1_put_if_allowed(M2, "when-let", Pfx, Onlymap, HasOnly, ImpSyms, Alias),
                                            M4 = xaf_t1_put_if_allowed(M3, "if-let", Pfx, Onlymap, HasOnly, ImpSyms, Alias),
                                            M4;
                                        false -> T1Map
                                    end,
                                    case (not (Alias =:= nil orelse Alias =:= [])) of
                                        true -> al_vec([T1New, T2List, Topdefs, Mcnts, ModLocals, ImpSyms, Aliases2_1, HasOpaque, FileTopdefs]);
                                        false -> case al_truthy(HasOnly) of
                                            true -> al_vec([
                                                T1New,
                                                T2List,
                                                Topdefs,
                                                Mcnts,
                                                ModLocals,
                                                xaf_put_str_list(Onlykeys, ImpSyms),
                                                Aliases2_1,
                                                HasOpaque,
                                                FileTopdefs
                                            ]);
                                            false -> case al_truthy(IsLocalMod) of
                                                true -> al_vec([
                                                    T1New,
                                                    T2List,
                                                    Topdefs,
                                                    Mcnts,
                                                    ModLocals,
                                                    xaf_put_str_list(maps:get(Modn, ModExports, nil), ImpSyms),
                                                    Aliases2_1,
                                                    HasOpaque,
                                                    FileTopdefs
                                                ]);
                                                false -> case al_truthy(IsStdMacros) of
                                                    true -> al_vec([
                                                        T1New,
                                                        T2List,
                                                        Topdefs,
                                                        Mcnts,
                                                        ModLocals,
                                                        xaf_put_str_list(xaf_macros_exports_list(), ImpSyms),
                                                        Aliases2_1,
                                                        HasOpaque,
                                                        FileTopdefs
                                                    ]);
                                                    false -> al_vec([T1New, T2List, Topdefs, Mcnts, ModLocals, ImpSyms, Aliases2_1, true, FileTopdefs])
                                                end
                                            end
                                        end
                                    end
                            end
                    end
            end
    end.

%% Check whether a head symbol matches any currently active Tier 1 macro name (bare or aliased).
% -spec xaf_t1_uses_name_p(xaf_strmap(), string()) -> boolean().
xaf_t1_uses_name_p(T1Map, Nm) ->
    ((maps:get("when", T1Map, nil) =:= Nm) orelse
        (maps:get("unless", T1Map, nil) =:= Nm) orelse
        (maps:get("when-let", T1Map, nil) =:= Nm) orelse
        (maps:get("if-let", T1Map, nil) =:= Nm)).

%% Test whether a list head is an active Tier 1 macro in the current lexical scope.
xaf_is_t1_active_head_p(Hn, Bound) ->
    Fctx = maps:get("__xaf_fold_ctx__", Bound, nil),
    case ((Fctx =:= nil orelse Fctx =:= []) orelse (Hn =:= nil orelse Hn =:= [])) of
        true -> nil;
        false -> xaf_t1_uses_name_p(al_at(Fctx, 0), Hn)
    end.

%% Resolve the emitted name for a Tier 1 macro if imported and unshadowed in the current scope.
xaf_t1_target(Cname, Bound, Fctx) ->
    Target = maps:get(Cname, al_at(Fctx, 0), nil),
    case (Target =:= nil orelse Target =:= []) of
        true -> nil;
        false -> case al_truthy(xaf_core_unshadowed_p(Target, Bound, Fctx)) of
            true -> Target;
            false -> nil
        end
    end.

%% Tier 2 harvesting: validate pure quasiquote template macros
%% Check string membership in a list (used for gensym scope tracking).
% -spec xaf_list_mem_str(xaf_strlist(), string()) -> boolean().
xaf_list_mem_str(Xs, S) ->
    xaf_any_p(Xs, fun(X) -> (X =:= S) end).

%% Reject special forms, contracts, and proof directives as Tier 2 foldable macro names.
xaf_t2_reserved_name_p(Nm) ->
    case xaf_thread_bad_head_p(Nm) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Nm =:= "requires") orelse
                (Nm =:= "ensures") orelse
                (Nm =:= "decreases") orelse
                (Nm =:= "invariant") orelse
                (Nm =:= "law") orelse
                (Nm =:= "bidi-law") orelse
                (Nm =:= "verify-theorem") orelse
                (Nm =:= "nil") orelse
                (Nm =:= "t"))
    end.

%% Validate a Tier 2 macro's parameter list (unique plain binders, no `&rest` or `#` suffix).
xaf_t2_parse_params(Pitems, Seen, Acc) ->
    case (Pitems =:= nil orelse Pitems =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> {values, nil, nil, nil};
                false -> {values, true, lists:reverse(Acc), Seen}
            end;
        false ->
            Pnd = xaf_item_node(al_car(Pitems)),
            case (not al_truthy(xaf_is_sym_node(Pnd))) of
                true -> {values, nil, nil, nil};
                false ->
                    Low = al_at(Pnd, 2),
                    case ((not al_truthy(xaf_valid_macro_binder_p(Low))) orelse
                        al_truthy(xaf_has_trailing_hash_p(Low)) orelse
                        maps:is_key(Low, Seen)) of
                        true -> {values, nil, nil, nil};
                        false -> xaf_t2_parse_params(al_cdr(Pitems), al_put(Seen, Low, true), al_cons(Low, Acc))
                    end
            end
    end.

%% Check that all items inside a quoted list literal in a template contain no unquotes or `#` symbols.
% -spec xaf_t2_quote_literal_ok_items(list(list())) -> boolean().
xaf_t2_quote_literal_ok_items(Items) ->
    xaf_all_p(Items, fun(It) -> xaf_t2_quote_literal_ok_p(xaf_item_node(It)) end).

%% Verify a quoted datum inside a Tier 2 template is a pure constant without unquotes or gensym suffixes.
xaf_t2_quote_literal_ok_p(Nd) ->
    K = al_at(Nd, 0),
    case (K =:= atom) of
        true -> (not al_truthy(xaf_has_trailing_hash_node_p(Nd)));
        false -> case (K =:= quote) of
            true -> case (al_at(Nd, 1) =:= "'") of
                true ->
                    xaf_t2_quote_literal_ok_p(xaf_item_node(al_at(Nd, 2)));
                false -> nil
            end;
            false -> case (K =:= list) of
                true -> case (not al_truthy(xaf_is_unq_splice_p(Nd))) of
                    true ->
                        case (not al_truthy(xaf_is_any_qq_p(Nd))) of
                            true ->
                                case al_null(xaf_unq_inner(Nd)) of
                                    true ->
                                        xaf_t2_quote_literal_ok_items(al_at(Nd, 1));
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

%% Validate `let`/`let*` bindings in a Tier 2 template, tracking in-scope auto-gensyms and module safety.
xaf_t2_validate_let_bnds(Bitems, Pset, GsScope, SeqP, Used, SeenLhs, NewGs, Fctx) ->
    case (Bitems =:= nil orelse Bitems =:= []) of
        true ->
            {values, true, Used, case al_truthy(SeqP) of
    true -> GsScope;
    false -> xaf_append(NewGs, GsScope)
end};
        false ->
            Bnd = xaf_item_node(al_car(Bitems)),
            case ((not (al_at(Bnd, 0) =:= list)) orelse (not (xaf_list_len(al_at(Bnd, 1)) =:= 2))) of
                true -> {values, nil, nil, nil};
                false ->
                    Lhs = xaf_item_node(al_car(al_at(Bnd, 1))),
                    Rhs = xaf_item_node(al_car(al_cdr(al_at(Bnd, 1)))),
                    {values, Ok1, U1} = xaf_t2_validate_tmpl(Rhs, Pset, GsScope, Used, Fctx),
                    case (Ok1 =:= nil orelse Ok1 =:= []) of
                        true -> {values, nil, nil, nil};
                        false -> case al_truthy(xaf_is_gs_node_p(Lhs)) of
                            true -> Gs = al_at(Lhs, 2),
                            case (al_truthy(xaf_list_mem_str(GsScope, Gs)) orelse al_truthy(xaf_list_mem_str(SeenLhs, Gs))) of
                                true -> {values, nil, nil, nil};
                                false ->
                                    xaf_t2_validate_let_bnds(
                                        al_cdr(Bitems),
                                        Pset,
                                        case al_truthy(SeqP) of
                                            true -> al_cons(Gs, GsScope);
                                            false -> GsScope
                                        end,
                                        SeqP,
                                        U1,
                                        al_cons(Gs, SeenLhs),
                                        al_cons(Gs, NewGs),
                                        Fctx
                                    )
                            end;
                            false -> {values, Ok2, U2} = xaf_t2_validate_binder_node(Lhs, Pset, GsScope, U1, Fctx),
                            case (Ok2 =:= nil orelse Ok2 =:= []) of
                                true -> {values, nil, nil, nil};
                                false -> xaf_t2_validate_let_bnds(al_cdr(Bitems), Pset, GsScope, SeqP, U2, SeenLhs, NewGs, Fctx)
                            end
                        end
                    end
            end
    end.

%% Verify that a list of CST items inside a Tier-2 static type position is static and module-safe.
xaf_t2_static_type_items_ok_p(Items, Fctx) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> true;
        false -> case al_truthy(xaf_t2_static_type_ok_p(xaf_item_node(al_car(Items)), Fctx)) of
            true -> xaf_t2_static_type_items_ok_p(al_cdr(Items), Fctx);
            false -> nil
        end
    end.

%% Verify that a Tier-2 template static type CST node (lambda return type or typed binder annotation)
%% is purely static (allowing singleton `'sym` types, rejecting `,`, `,@`, `` ` ``, or `x#`) and module-safe.
xaf_t2_static_type_ok_p(Nd, Fctx) ->
    case (not al_null(xaf_unq_inner(Nd))) of
        true -> nil;
        false -> case al_truthy(xaf_is_unq_splice_p(Nd)) of
            true -> nil;
            false -> case al_truthy(xaf_is_any_qq_p(Nd)) of
                true -> nil;
                false -> case al_truthy(xaf_has_trailing_hash_node_p(Nd)) of
                    true -> nil;
                    false -> case (al_at(Nd, 0) =:= quote) of
                        true -> case (al_at(Nd, 1) =:= "'") of
                            true ->
                                begin
                                    Inner = xaf_item_node(al_at(Nd, 2)),
                                    case al_truthy(xaf_is_sym_node(Inner)) of
                                        true ->
                                            (not al_truthy(xaf_has_trailing_hash_node_p(Inner)));
                                        false -> nil
                                    end
                                end;
                            false -> nil
                        end;
                        false -> case (al_at(Nd, 0) =:= atom) of
                            true -> case al_truthy(xaf_is_sym_node(Nd)) of
                                true -> (not al_truthy(xaf_tmpl_sym_mod_unsafe_p(al_at(Nd, 2), Fctx)));
                                false -> true
                            end;
                            false -> case (al_at(Nd, 0) =:= list) of
                                true -> case (xaf_list_head_low(Nd) =:= "quote") of
                                    true ->
                                        Xs = al_at(Nd, 1),
                                        case al_pairp(al_cdr(Xs)) of
                                            true ->
                                                case al_null(al_cdr(al_cdr(Xs))) of
                                                    true ->
                                                        begin
                                                            Inner_1 = xaf_item_node(al_car(al_cdr(Xs))),
                                                            case al_truthy(xaf_is_sym_node(Inner_1)) of
                                                                true ->
                                                                    (not al_truthy(xaf_has_trailing_hash_node_p(Inner_1)));
                                                                false -> nil
                                                            end
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> xaf_t2_static_type_items_ok_p(al_at(Nd, 1), Fctx)
                                end;
                                false -> case (al_at(Nd, 0) =:= vec) of
                                    true -> xaf_t2_static_type_items_ok_p(al_at(Nd, 1), Fctx);
                                    false -> case (al_at(Nd, 0) =:= dot) of
                                        true -> case al_truthy(xaf_t2_static_type_items_ok_p(al_at(Nd, 1), Fctx)) of
                                            true ->
                                                xaf_t2_static_type_ok_p(xaf_item_node(al_at(Nd, 2)), Fctx);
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
    end.

%% Validate a non-gensym, non-&rest Tier-2 binder (unquoted param, plain sym, or typed `(var Type)` with static type).
% local
xaf_t2_validate_binder_node(Nd, Pset, GsScope, Used, Fctx) ->
    case (not al_null(xaf_unq_inner(Nd))) of
        true -> xaf_t2_validate_tmpl(Nd, Pset, GsScope, Used, Fctx);
        false -> case al_truthy(xaf_is_sym_node(Nd)) of
            true -> Bnm = al_at(Nd, 2),
            case (al_truthy(xaf_valid_macro_binder_p(Bnm)) andalso
                (not al_truthy(xaf_has_trailing_hash_p(Bnm))) andalso
                (not al_truthy(xaf_binder_mod_unsafe_p(Bnm, Fctx))) andalso
                (not al_truthy(xaf_tmpl_sym_mod_unsafe_p(Bnm, Fctx)))) of
                true -> {values, true, Used};
                false -> {values, nil, nil}
            end;
            false -> case ((al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1)) andalso al_pairp(al_cdr(al_at(Nd, 1)))) of
                true -> V0 = xaf_item_node(al_car(al_at(Nd, 1))),
                case (not al_truthy(xaf_is_sym_node(V0))) of
                    true -> {values, nil, nil};
                    false ->
                        Bnm_1 = al_at(V0, 2),
                        case (al_truthy(xaf_valid_macro_binder_p(Bnm_1)) andalso
                            (not al_truthy(xaf_has_trailing_hash_p(Bnm_1))) andalso
                            (not al_truthy(xaf_binder_mod_unsafe_p(Bnm_1, Fctx))) andalso
                            (not al_truthy(xaf_tmpl_sym_mod_unsafe_p(Bnm_1, Fctx))) andalso
                            al_truthy(xaf_t2_static_type_items_ok_p(al_cdr(al_at(Nd, 1)), Fctx))) of
                            true -> {values, true, Used};
                            false -> {values, nil, nil}
                        end
                end;
                false -> {values, nil, nil}
            end
        end
    end.

%% Validate `lambda`/`bind` parameter lists in a Tier 2 template for unique gensyms, static typed binders, and trailing `&rest`.
xaf_t2_validate_sym_binders(Vitems, Pset, GsScope, Used, SeenLhs, NewGs, Fctx, AllowRest) ->
    case (Vitems =:= nil orelse Vitems =:= []) of
        true -> {values, true, Used, xaf_append(NewGs, GsScope)};
        false ->
            Vnd = xaf_item_node(al_car(Vitems)),
            case (al_truthy(xaf_is_sym_node(Vnd)) andalso (al_at(Vnd, 2) =:= "&rest")) of
                true -> case (al_truthy(AllowRest) andalso al_pairp(al_cdr(Vitems)) andalso al_null(al_cdr(al_cdr(Vitems)))) of
                    true -> xaf_t2_validate_sym_binders(al_cdr(Vitems), Pset, GsScope, Used, SeenLhs, NewGs, Fctx, nil);
                    false -> {values, nil, nil, nil}
                end;
                false -> case al_truthy(xaf_is_gs_node_p(Vnd)) of
                    true -> Gs = al_at(Vnd, 2),
                    case (al_truthy(xaf_list_mem_str(GsScope, Gs)) orelse al_truthy(xaf_list_mem_str(SeenLhs, Gs))) of
                        true -> {values, nil, nil, nil};
                        false ->
                            xaf_t2_validate_sym_binders(
                                al_cdr(Vitems),
                                Pset,
                                GsScope,
                                Used,
                                al_cons(Gs, SeenLhs),
                                al_cons(Gs, NewGs),
                                Fctx,
                                AllowRest
                            )
                    end;
                    false -> {values, Ok1, U1} = xaf_t2_validate_binder_node(Vnd, Pset, GsScope, Used, Fctx),
                    case (Ok1 =:= nil orelse Ok1 =:= []) of
                        true -> {values, nil, nil, nil};
                        false -> xaf_t2_validate_sym_binders(al_cdr(Vitems), Pset, GsScope, U1, SeenLhs, NewGs, Fctx, AllowRest)
                    end
                end
            end
    end.

%% Validate `case` clauses in a Tier 2 template, allowing constant tags or unquoted parameter tags.
xaf_t2_validate_case_cls(Cls, Pset, GsScope, Used, Fctx) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> {values, true, Used};
        false ->
            Cnd = xaf_item_node(al_car(Cls)),
            case ((not (al_at(Cnd, 0) =:= list)) orelse al_null(al_at(Cnd, 1))) of
                true -> {values, nil, nil};
                false ->
                    Tag = xaf_item_node(al_car(al_at(Cnd, 1))),
                    Body = al_cdr(al_at(Cnd, 1)),
                    case (not al_null(xaf_unq_inner(Tag))) of
                        true -> {values, Okt, Ut} = xaf_t2_validate_tmpl(Tag, Pset, GsScope, Used, Fctx),
                        case (Okt =:= nil orelse Okt =:= []) of
                            true -> {values, nil, nil};
                            false ->
                                {values, Okb, Ub} = xaf_t2_validate_items(Body, Pset, GsScope, Ut, Fctx),
                                case (Okb =:= nil orelse Okb =:= []) of
                                    true -> {values, nil, nil};
                                    false -> xaf_t2_validate_case_cls(al_cdr(Cls), Pset, GsScope, Ub, Fctx)
                                end
                        end;
                        false -> case (not al_truthy(xaf_t2_quote_literal_ok_p(Tag))) of
                            true -> {values, nil, nil};
                            false -> {values, Okb_1, Ub_1} = xaf_t2_validate_items(Body, Pset, GsScope, Used, Fctx),
                            case (Okb_1 =:= nil orelse Okb_1 =:= []) of
                                true -> {values, nil, nil};
                                false -> xaf_t2_validate_case_cls(al_cdr(Cls), Pset, GsScope, Ub_1, Fctx)
                            end
                        end
                    end
            end
    end.

%% Validate `match`/`recv-match` clauses in a Tier 2 template, checking pattern binder safety.
xaf_t2_validate_match_cls(Cls, Pset, GsScope, Used, Fctx, IsRecv) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> {values, true, Used};
        false ->
            Cnd = xaf_item_node(al_car(Cls)),
            case ((not (al_at(Cnd, 0) =:= list)) orelse
                al_null(al_at(Cnd, 1)) orelse
                al_null(al_cdr(al_at(Cnd, 1)))) of
                true -> {values, nil, nil};
                false ->
                    Pat = xaf_item_node(al_car(al_at(Cnd, 1))),
                    Rest = al_cdr(al_at(Cnd, 1)),
                    IsAfter = case al_truthy(IsRecv) of
                        true ->
                            ((al_at(Pat, 0) =:= list) andalso
                                al_pairp(al_at(Pat, 1)) andalso
                                (xaf_sym_low(xaf_item_node(al_car(al_at(Pat, 1)))) =:= ":after"));
                        false -> nil
                    end,
                    case ((not al_truthy(IsAfter)) andalso (not al_truthy(xaf_pat_binders_mod_ok_p(Pat, Fctx)))) of
                        true -> {values, nil, nil};
                        false ->
                            {values, Okp, Up} = xaf_t2_validate_tmpl(Pat, Pset, GsScope, Used, Fctx),
                            case (Okp =:= nil orelse Okp =:= []) of
                                true -> {values, nil, nil};
                                false ->
                                    {values, Okb, Ub} = xaf_t2_validate_items(Rest, Pset, GsScope, Up, Fctx),
                                    case (Okb =:= nil orelse Okb =:= []) of
                                        true -> {values, nil, nil};
                                        false -> xaf_t2_validate_match_cls(al_cdr(Cls), Pset, GsScope, Ub, Fctx, IsRecv)
                                    end
                            end
                    end
            end
    end.

%% Validate every item in a Tier 2 template list and accumulate which macro parameters are referenced.
xaf_t2_validate_items(Items, Pset, GsScope, Used, Fctx) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, true, Used};
        false ->
            {values, Ok1, U1} = xaf_t2_validate_tmpl(xaf_item_node(al_car(Items)), Pset, GsScope, Used, Fctx),
            case (Ok1 =:= nil orelse Ok1 =:= []) of
                true -> {values, nil, nil};
                false -> xaf_t2_validate_items(al_cdr(Items), Pset, GsScope, U1, Fctx)
            end
    end.

%% Certify that a quasiquoted `defmacro` body is a pure, hygienic Tier 2 template safe for anti-unification.
xaf_t2_validate_tmpl(Nd, Pset, GsScope, Used, Fctx) ->
    case (al_truthy(xaf_is_unq_splice_p(Nd)) orelse al_truthy(xaf_is_any_qq_p(Nd))) of
        true -> {values, nil, nil};
        false -> case (not al_null(xaf_unq_inner(Nd))) of
            true -> U = xaf_unq_inner(Nd),
            case (al_truthy(xaf_is_sym_node(U)) andalso maps:is_key(al_at(U, 2), Pset)) of
                true -> {values, true, al_put(Used, al_at(U, 2), true)};
                false -> {values, nil, nil}
            end;
            false -> K = al_at(Nd, 0),
            case (K =:= atom) of
                true -> case al_truthy(xaf_is_gs_node_p(Nd)) of
                    true -> case al_truthy(xaf_list_mem_str(GsScope, al_at(Nd, 2))) of
                        true -> {values, true, Used};
                        false -> {values, nil, nil}
                    end;
                    false -> case al_truthy(xaf_has_trailing_hash_node_p(Nd)) of
                        true -> {values, nil, nil};
                        false -> case (al_truthy(xaf_is_sym_node(Nd)) andalso
                            al_truthy(xaf_tmpl_sym_mod_unsafe_p(al_at(Nd, 2), Fctx))) of
                            true -> {values, nil, nil};
                            false -> {values, true, Used}
                        end
                    end
                end;
                false -> case (K =:= quote) of
                    true -> case ((al_at(Nd, 1) =:= "'") andalso
                        al_truthy(xaf_t2_quote_literal_ok_p(xaf_item_node(al_at(Nd, 2))))) of
                        true -> {values, true, Used};
                        false -> {values, nil, nil}
                    end;
                    false -> case (K =:= list) of
                        true -> Items = al_at(Nd, 1),
                        case (Items =:= nil orelse Items =:= []) of
                            true -> {values, true, Used};
                            false ->
                                Hd = xaf_item_node(al_car(Items)),
                                Hn = xaf_sym_low(Hd),
                                case (Hn =:= "quote") of
                                    true -> case ((xaf_list_len(Items) =:= 2) andalso
                                        al_truthy(xaf_t2_quote_literal_ok_p(xaf_item_node(al_car(al_cdr(Items)))))) of
                                        true -> {values, true, Used};
                                        false -> {values, nil, nil}
                                    end;
                                    false -> case (((Hn =:= "let") orelse
                                            (Hn =:= "let*") orelse
                                            ((Hn =:= "par-let") andalso
                                                (xaf_list_len(Items) >= 3) andalso
                                                (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list) andalso
                                                al_truthy(xaf_all_bnds_valid_p(al_at(xaf_item_node(al_car(al_cdr(Items))), 1))))) andalso
                                        (xaf_list_len(Items) >= 3) andalso
                                        (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
                                        true -> {values, Okb, Ub, Gs2} = xaf_t2_validate_let_bnds(
                                            al_at(xaf_item_node(al_car(al_cdr(Items))), 1),
                                            Pset,
                                            GsScope,
                                            (Hn =:= "let*"),
                                            Used,
                                            nil,
                                            nil,
                                            Fctx
                                        ),
                                        case (Okb =:= nil orelse Okb =:= []) of
                                            true -> {values, nil, nil};
                                            false -> xaf_t2_validate_items(al_cdr(al_cdr(Items)), Pset, Gs2, Ub, Fctx)
                                        end;
                                        false -> case ((Hn =:= "lambda") andalso
                                            (xaf_list_len(Items) >= 3) andalso
                                            (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
                                            true -> {values, Okp, Up, Gs2_1} = xaf_t2_validate_sym_binders(
                                                al_at(xaf_item_node(al_car(al_cdr(Items))), 1),
                                                Pset,
                                                GsScope,
                                                Used,
                                                nil,
                                                nil,
                                                Fctx,
                                                true
                                            ),
                                            case (Okp =:= nil orelse Okp =:= []) of
                                                true -> {values, nil, nil};
                                                false ->
                                                    {values, Lhdr, Lbody} = xaf_skip_lambda_header(al_cdr(al_cdr(Items))),
                                                    case (not al_truthy(xaf_t2_static_type_items_ok_p(Lhdr, Fctx))) of
                                                        true -> {values, nil, nil};
                                                        false -> xaf_t2_validate_items(Lbody, Pset, Gs2_1, Up, Fctx)
                                                    end
                                            end;
                                            false -> case (((Hn =:= "mv-let") orelse (Hn =:= "bind")) andalso
                                                (xaf_list_len(Items) >= 4) andalso
                                                (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
                                                true -> {values, Okpr, Upr} = xaf_t2_validate_tmpl(xaf_item_node(al_nth(2, Items)), Pset, GsScope, Used, Fctx),
                                                case (Okpr =:= nil orelse Okpr =:= []) of
                                                    true -> {values, nil, nil};
                                                    false ->
                                                        {values, Okv, Uv, Gs2_2} = xaf_t2_validate_sym_binders(
                                                            al_at(xaf_item_node(al_car(al_cdr(Items))), 1),
                                                            Pset,
                                                            GsScope,
                                                            Upr,
                                                            nil,
                                                            nil,
                                                            Fctx,
                                                            nil
                                                        ),
                                                        case (Okv =:= nil orelse Okv =:= []) of
                                                            true -> {values, nil, nil};
                                                            false -> xaf_t2_validate_items(al_cdr(al_cdr(al_cdr(Items))), Pset, Gs2_2, Uv, Fctx)
                                                        end
                                                end;
                                                false -> case ((Hn =:= "case") andalso (xaf_list_len(Items) >= 2)) of
                                                    true -> {values, Okk, Uk} = xaf_t2_validate_tmpl(xaf_item_node(al_car(al_cdr(Items))), Pset, GsScope, Used, Fctx),
                                                    case (Okk =:= nil orelse Okk =:= []) of
                                                        true -> {values, nil, nil};
                                                        false -> xaf_t2_validate_case_cls(al_cdr(al_cdr(Items)), Pset, GsScope, Uk, Fctx)
                                                    end;
                                                    false -> case ((Hn =:= "match") andalso (xaf_list_len(Items) >= 2)) of
                                                        true -> {values, Oks, Us} = xaf_t2_validate_tmpl(xaf_item_node(al_car(al_cdr(Items))), Pset, GsScope, Used, Fctx),
                                                        case (Oks =:= nil orelse Oks =:= []) of
                                                            true -> {values, nil, nil};
                                                            false -> xaf_t2_validate_match_cls(al_cdr(al_cdr(Items)), Pset, GsScope, Us, Fctx, nil)
                                                        end;
                                                        false -> case (Hn =:= "recv-match") of
                                                            true -> xaf_t2_validate_match_cls(al_cdr(Items), Pset, GsScope, Used, Fctx, true);
                                                            false -> xaf_t2_validate_items(Items, Pset, GsScope, Used, Fctx)
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                        end;
                        false -> {values, nil, nil}
                    end
                end
            end
        end
    end.

%% Ensure every declared Tier 2 macro parameter appears at least once in its template.
xaf_t2_all_params_used_p(Params, Used) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Params), Used) of
            true -> xaf_t2_all_params_used_p(al_cdr(Params), Used);
            false -> nil
        end
    end.

%% Recognize a bare type-variable symbol valid in a parameterized `impl` constraint list
%% (plain non-builtin, non-keyword, non-`!`, unqualified identifier).
% local
% -spec xaf_impl_tyvar_sym_p(list()) -> boolean().
xaf_impl_tyvar_sym_p(Nd) ->
    case al_truthy(xaf_is_sym_node(Nd)) of
        true ->
            begin
                S = al_at(Nd, 2),
                ((al_len(S) > 0) andalso
                    (not (al_at(S, 0) =:= 58)) andalso
                    (not (al_at(S, 0) =:= 33)) andalso
                    (bytes_find_byte(S, 0, 47) < 0) andalso
                    (not al_truthy(xaf_is_builtin_type_name_p(S))))
            end;
        false -> nil
    end.

%% Recognize a trait name symbol inside a `(tyvar Trait ...)` constraint clause.
% local
% -spec xaf_impl_trait_sym_p(list()) -> boolean().
xaf_impl_trait_sym_p(Nd) ->
    case al_truthy(xaf_is_sym_node(Nd)) of
        true ->
            begin
                S = al_at(Nd, 2),
                ((al_len(S) > 0) andalso (not (al_at(S, 0) =:= 58)) andalso (not (al_at(S, 0) =:= 33)))
            end;
        false -> nil
    end.

%% Check whether one element of an `impl` constraint list is `(tyvar Trait ...)`, a bare tyvar, or an `!e` effect var.
% local
% -spec xaf_impl_cons_elem_p(list()) -> boolean().
xaf_impl_cons_elem_p(It) ->
    Nd = xaf_item_node(It),
    case ((al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1))) of
        true -> Xs = al_at(Nd, 1),
        case al_truthy(xaf_impl_tyvar_sym_p(xaf_item_node(al_car(Xs)))) of
            true ->
                xaf_all_p(al_cdr(Xs), fun(TIt) -> xaf_impl_trait_sym_p(xaf_item_node(TIt)) end);
            false -> nil
        end;
        false -> case al_truthy(xaf_impl_tyvar_sym_p(Nd)) of
            true -> true;
            false -> case al_truthy(xaf_is_sym_node(Nd)) of
                true -> S = al_at(Nd, 2),
                ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33) andalso (not al_truthy(xaf_cap_sym_p(S))));
                false -> nil
            end
        end
    end.

%% Recognize the leading constraint list `((a Ord) ...)` (or single bare tyvar `(a)`) of a parameterized `impl`,
%% distinguishing it from concrete `(Trait Type ...)` headers even when the first body form is a macro call.
% local
% -spec xaf_impl_cons_shape_p(list()) -> boolean().
xaf_impl_cons_shape_p(Nd) ->
    case (al_at(Nd, 0) =:= list) of
        true ->
            case al_pairp(al_at(Nd, 1)) of
                true ->
                    begin
                        Xs = al_at(Nd, 1),
                        X0 = xaf_item_node(al_car(Xs)),
                        case ((al_at(X0, 0) =:= list) orelse al_null(al_cdr(Xs))) of
                            true ->
                                xaf_all_p(Xs, fun(It) -> xaf_impl_cons_elem_p(It) end);
                            false -> nil
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Split the arguments after `trait` or `impl` into `(values hdr-items member-items)`, keeping
%% `:super <arg>` on `trait` and a leading `<constraints> <trait-app>` pair on parameterized `impl` as header.
% local
% -spec xaf_split_trait_impl_hdr(string(), list(list())) -> any().
xaf_split_trait_impl_hdr(Hn, Args) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> {values, nil, nil};
        false ->
            A0 = al_car(Args),
            Rest = al_cdr(Args),
            case ((Hn =:= "trait") andalso
                (is_list(Rest) andalso Rest =/= []) andalso
                (xaf_sym_low(xaf_item_node(al_car(Rest))) =:= ":super") andalso
                al_pairp(al_cdr(Rest))) of
                true -> {values, [A0, al_car(Rest), al_car(al_cdr(Rest))], al_cdr(al_cdr(Rest))};
                false -> case ((Hn =:= "impl") andalso
                    (is_list(Rest) andalso Rest =/= []) andalso
                    al_truthy(xaf_t15_pimpl_hdr_p(xaf_item_node(A0), xaf_item_node(al_car(Rest))))) of
                    true -> {values, [A0, al_car(Rest)], al_cdr(Rest)};
                    false -> {values, [A0], Rest}
                end
            end
    end.

%% Name bound by one `trait` or `impl` member: the head of a bodyless method declaration, an associated
%% type `(:type Name ...)`, or the defined name of a `def`/`def-`/`defun`/`defun-local` member.
% local
xaf_trait_impl_member_name(Nd) ->
    case (not ((al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1)))) of
        true -> nil;
        false ->
            Xs = al_at(Nd, 1),
            Hn = xaf_sym_low(xaf_item_node(al_car(Xs))),
            case (Hn =:= nil orelse Hn =:= []) of
                true -> nil;
                false -> case (Hn =:= ":type") of
                    true -> xaf_t15_assoc_member_name(Nd);
                    false -> case al_truthy(xaf_defun_head_p(Hn)) of
                        true -> case al_pairp(al_cdr(Xs)) of
                            true -> xaf_type_hdr_name(xaf_item_node(al_car(al_cdr(Xs))));
                            false -> nil
                        end;
                        false -> Hn
                    end
                end
            end
    end.

%% Collect the member names declared by every `trait` and defined by every `impl` in top-level and direct
%% `(module ...)` bodies (capped at one module level) so folding never emits a call those methods would capture.
% local
% -spec xaf_collect_trait_impl_defs_in(any(), any(), boolean()) -> any().
xaf_collect_trait_impl_defs_in(Items, Acc, InMod) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            Nd = xaf_item_node(al_car(Items)),
            case (not ((al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1)))) of
                true -> xaf_collect_trait_impl_defs_in(al_cdr(Items), Acc, InMod);
                false ->
                    Xs = al_at(Nd, 1),
                    Hn = xaf_sym_low(xaf_item_node(al_car(Xs))),
                    case ((not al_truthy(InMod)) andalso (Hn =:= "module") andalso al_pairp(al_cdr(Xs))) of
                        true -> xaf_collect_trait_impl_defs_in(
                            al_cdr(Items),
                            xaf_collect_trait_impl_defs_in(al_cdr(al_cdr(Xs)), Acc, true),
                            nil
                        );
                        false -> case (al_truthy(xaf_trait_impl_head_p(Hn)) andalso al_pairp(al_cdr(Xs))) of
                            true -> {values, _Hdr, Members} = xaf_split_trait_impl_hdr(Hn, al_cdr(Xs)),
                            xaf_collect_trait_impl_defs_in(al_cdr(Items), xaf_collect_member_names(Members, Acc), InMod);
                            false -> xaf_collect_trait_impl_defs_in(al_cdr(Items), Acc, InMod)
                        end
                    end
            end
    end.

%% Entry point collecting trait/impl member names for fold-shadowing checks.
% local
xaf_collect_trait_impl_defs(Items, Acc) ->
    xaf_collect_trait_impl_defs_in(Items, Acc, nil).

%% Fold one trait/impl body into the shadow set, skipping members that declare no name.
% local
xaf_collect_member_names(Members, Acc) ->
    case (Members =:= nil orelse Members =:= []) of
        true -> Acc;
        false ->
            Nm = xaf_trait_impl_member_name(xaf_item_node(al_car(Members))),
            xaf_collect_member_names(
                al_cdr(Members),
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, Nm, true)
                end
            )
    end.

%% Recognize the `trait` and `impl` declaration heads, whose headers and method declarations
%% are never expression sites for rewriting, folding, or discovery.
% local
xaf_trait_impl_head_p(Name) ->
    ((Name =:= "trait") orelse (Name =:= "impl")).

%% Reject top-level definition forms, quotes, and unquoted heads as Tier 2 template roots.
xaf_t2_bad_tmpl_head_p(Hd) ->
    case (not al_null(xaf_unq_inner(Hd))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xaf_is_unq_splice_p(Hd) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xaf_is_any_qq_p(Hd) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xaf_has_trailing_hash_node_p(Hd) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    begin
                                        Hn = xaf_sym_low(Hd),
                                        case (Hn =:= "def") of
                                            AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                            _ ->
                                                case (Hn =:= "defun") of
                                                    AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                    _ ->
                                                        case (Hn =:= "def-") of
                                                            AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                            _ ->
                                                                case (Hn =:= "defun-local") of
                                                                    AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                    _ ->
                                                                        case (Hn =:= "defmacro") of
                                                                            AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                            _ ->
                                                                                case (Hn =:= "defvar") of
                                                                                    AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                    _ ->
                                                                                        case (Hn =:= "struct") of
                                                                                            AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                            _ ->
                                                                                                case (Hn =:= "defstruct") of
                                                                                                    AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                    _ ->
                                                                                                        case (Hn =:= "data") of
                                                                                                            AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                            _ ->
                                                                                                                case (Hn =:= "module") of
                                                                                                                    AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                    _ ->
                                                                                                                        case (Hn =:= "import") of
                                                                                                                            AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                            _ ->
                                                                                                                                case (Hn =:= "export") of
                                                                                                                                    AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                    _ ->
                                                                                                                                        case (Hn =:= "extern-c") of
                                                                                                                                            AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                                                                                            _ ->
                                                                                                                                                case (Hn =:= "export-c") of
                                                                                                                                                    AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                                                                                                                                    _ ->
                                                                                                                                                        case xaf_trait_impl_head_p(Hn) of
                                                                                                                                                            AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                                                                                                                                            _ ->
                                                                                                                                                                ((Hn =:= "pack-dyn") orelse
                                                                                                                                                                    (Hn =:= "quote") orelse
                                                                                                                                                                    (Hn =:= "quasiquote") orelse
                                                                                                                                                                    (Hn =:= "unquote") orelse
                                                                                                                                                                    (Hn =:= "unquote-splicing"))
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

%% Harvest unique, unshadowed pure quasiquote `defmacro` definitions in a scope as Tier 2 fold specs.
xaf_collect_t2_macros(Items, Topdefs, Mcnts, Fctx0, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nd = xaf_item_node(al_car(Items)),
            case ((al_at(Nd, 0) =:= list) andalso
                (xaf_list_len(al_at(Nd, 1)) =:= 4) andalso
                (xaf_list_head_low(Nd) =:= "defmacro")) of
                true ->
                    Xs = al_at(Nd, 1),
                    Mnd = xaf_item_node(al_car(al_cdr(Xs))),
                    Pnd = xaf_item_node(al_nth(2, Xs)),
                    Bnd = xaf_item_node(al_nth(3, Xs)),
                    Mlow = xaf_sym_low(Mnd),
                    case ((not (Mlow =:= nil orelse Mlow =:= [])) andalso
                        al_truthy(xaf_valid_macro_binder_p(Mlow)) andalso
                        (not al_truthy(xaf_t2_reserved_name_p(Mlow))) andalso
                        (maps:get(Mlow, Mcnts, nil) =:= 1) andalso
                        al_null(maps:get(Mlow, Topdefs, nil)) andalso
                        (al_at(Pnd, 0) =:= list)) of
                        true ->
                            {values, Okp, Params, Pset} = xaf_t2_parse_params(al_at(Pnd, 1), #{}, nil),
                            Tmpl = case al_truthy(Okp) of
                                true -> xaf_qq_inner(Bnd);
                                false -> nil
                            end,
                            case (al_truthy(Okp) andalso
                                (not (Tmpl =:= nil orelse Tmpl =:= [])) andalso
                                (al_at(Tmpl, 0) =:= list) andalso
                                al_pairp(al_at(Tmpl, 1)) andalso
                                (not al_truthy(xaf_t2_bad_tmpl_head_p(xaf_item_node(al_car(al_at(Tmpl, 1))))))) of
                                true ->
                                    {values, Okt, Used} = xaf_t2_validate_tmpl(Tmpl, Pset, nil, #{}, Fctx0),
                                    case (al_truthy(Okt) andalso al_truthy(xaf_t2_all_params_used_p(Params, Used))) of
                                        true ->
                                            xaf_collect_t2_macros(
                                                al_cdr(Items),
                                                Topdefs,
                                                Mcnts,
                                                Fctx0,
                                                al_cons(al_vec([al_at(Mnd, 1), Mlow, Params, Tmpl, xaf_disc_tmpl_free_syms(Tmpl, #{}, nil)]), Acc)
                                            );
                                        false -> xaf_collect_t2_macros(al_cdr(Items), Topdefs, Mcnts, Fctx0, Acc)
                                    end;
                                false -> xaf_collect_t2_macros(al_cdr(Items), Topdefs, Mcnts, Fctx0, Acc)
                            end;
                        false -> xaf_collect_t2_macros(al_cdr(Items), Topdefs, Mcnts, Fctx0, Acc)
                    end;
                false -> xaf_collect_t2_macros(al_cdr(Items), Topdefs, Mcnts, Fctx0, Acc)
            end
    end.

%% Initialize a scope's fold context with harvested definitions, module-local tables, and Tier 2 macro specs.
xaf_build_fold_ctx_init(Items, IsMod, FileTopdefs) ->
    {values, Topdefs, Mcnts} = xaf_collect_scope_defs(Items, #{}, #{}),
    ModLocals = case al_truthy(IsMod) of
        true -> xaf_put_str_list(maps:keys(Mcnts), Topdefs);
        false -> nil
    end,
    Ftd = case (FileTopdefs =:= nil orelse FileTopdefs =:= []) of
        true -> Topdefs;
        false -> FileTopdefs
    end,
    Fctx0 = al_vec([#{}, nil, Topdefs, Mcnts, ModLocals, #{}, #{}, nil, Ftd]),
    T2List = xaf_collect_t2_macros(Items, Topdefs, Mcnts, Fctx0, nil),
    al_vec([#{}, T2List, Topdefs, Mcnts, ModLocals, #{}, #{}, nil, Ftd]).

%% Tier 1 Folding: when, unless, when-let, if-let
%% Check whether a `(progn ...)` branch can be spliced into `when`/`unless`/`when-let` without losing comments.
xaf_progn_unwrap_ok_p(Nd, It, Nb, Fctx) ->
    case (al_at(Nd, 0) =:= list) of
        true ->
            case (xaf_list_head_low(Nd) =:= "progn") of
                true ->
                    case al_pairp(al_cdr(al_at(Nd, 1))) of
                        true ->
                            case al_truthy(xaf_core_unshadowed_p("progn", Nb, Fctx)) of
                                true ->
                                    ((not al_truthy(xaf_item_has_cmts_p(al_car(al_at(Nd, 1))))) andalso
                                        al_null(xaf_strip_blank_triv(al_at(Nd, 2), nil)) andalso
                                        (al_len(xaf_item_eol(It)) =:= 0));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Tier 1 fold: rewrite `(if c body nil)` to `when` and `(if c nil body)` to `unless` with shrinkage/comment checks.
xaf_try_fold_if_t1(Nd, Bound) ->
    Fctx = maps:get("__xaf_fold_ctx__", Bound, nil),
    case ((Fctx =:= nil orelse Fctx =:= []) orelse
        (not (al_at(Nd, 0) =:= list)) orelse
        (not (xaf_list_len(al_at(Nd, 1)) =:= 4))) of
        true -> {values, nil, Nd};
        false ->
            Items = al_at(Nd, 1),
            HdIt = al_car(Items),
            CIt = al_car(al_cdr(Items)),
            ThnIt = al_nth(2, Items),
            ElsIt = al_nth(3, Items),
            ThnNd = xaf_item_node(ThnIt),
            ElsNd = xaf_item_node(ElsIt),
            ThnNil = (xaf_sym_low(ThnNd) =:= "nil"),
            ElsNil = (xaf_sym_low(ElsNd) =:= "nil"),
            case ((not (xaf_sym_low(xaf_item_node(HdIt)) =:= "if")) orelse
                al_truthy(xaf_item_has_cmts_p(HdIt)) orelse
                (not al_truthy(xaf_core_unshadowed_p("if", Bound, Fctx))) orelse
                (not al_truthy(xaf_core_unshadowed_p("nil", Bound, Fctx)))) of
                true -> {values, nil, Nd};
                false -> case (al_truthy(ElsNil) andalso (not al_truthy(ThnNil))) of
                    true -> Tgt = xaf_t1_target("when", Bound, Fctx),
                    case ((Tgt =:= nil orelse Tgt =:= []) orelse al_truthy(xaf_item_has_cmts_p(ElsIt))) of
                        true -> {values, nil, Nd};
                        false ->
                            BodyIts = case al_truthy(xaf_progn_unwrap_ok_p(ThnNd, ThnIt, Bound, Fctx)) of
                                true ->
                                    Pargs = al_cdr(al_at(ThnNd, 1)),
                                    Plead = xaf_strip_blank_triv(xaf_item_triv(ThnIt), nil),
                                    case (Plead =:= nil orelse Plead =:= []) of
                                        true -> Pargs;
                                        false -> al_cons(xaf_prepend_triv_to_item(Plead, al_car(Pargs)), al_cdr(Pargs))
                                    end;
                                false -> [ThnIt]
                            end,
                            Res = xaf_mk_list_node([xaf_mk_sym_item(Tgt) | al_cons(CIt, BodyIts)], al_at(Nd, 2)),
                            case ((xaf_ast_node_count(Res) < xaf_ast_node_count(Nd)) andalso
                                (xaf_cst_node_cmts(Nd) =:= xaf_cst_node_cmts(Res))) of
                                true -> {values, true, Res};
                                false -> {values, nil, Nd}
                            end
                    end;
                    false -> case (al_truthy(ThnNil) andalso (not al_truthy(ElsNil))) of
                        true -> Tgt_1 = xaf_t1_target("unless", Bound, Fctx),
                        case ((Tgt_1 =:= nil orelse Tgt_1 =:= []) orelse al_truthy(xaf_item_has_cmts_p(ThnIt))) of
                            true -> {values, nil, Nd};
                            false ->
                                BodyIts_1 = case al_truthy(xaf_progn_unwrap_ok_p(ElsNd, ElsIt, Bound, Fctx)) of
                                    true ->
                                        Pargs_1 = al_cdr(al_at(ElsNd, 1)),
                                        Plead_1 = xaf_strip_blank_triv(xaf_item_triv(ElsIt), nil),
                                        case (Plead_1 =:= nil orelse Plead_1 =:= []) of
                                            true -> Pargs_1;
                                            false -> al_cons(xaf_prepend_triv_to_item(Plead_1, al_car(Pargs_1)), al_cdr(Pargs_1))
                                        end;
                                    false -> [ElsIt]
                                end,
                                Res_1 = xaf_mk_list_node([xaf_mk_sym_item(Tgt_1) | al_cons(CIt, BodyIts_1)], al_at(Nd, 2)),
                                case ((xaf_ast_node_count(Res_1) < xaf_ast_node_count(Nd)) andalso
                                    (xaf_cst_node_cmts(Nd) =:= xaf_cst_node_cmts(Res_1))) of
                                    true -> {values, true, Res_1};
                                    false -> {values, nil, Nd}
                                end
                        end;
                        false -> {values, nil, Nd}
                    end
                end
            end
    end.

%% Tier 1 fold: rewrite `(let ((v expr)) (if v then else))` to `when-let` or `if-let` when hygiene and comments hold.
xaf_try_fold_let_t1(Nd, Bound, Flags) ->
    Fctx = maps:get("__xaf_fold_ctx__", Bound, nil),
    case ((Fctx =:= nil orelse Fctx =:= []) orelse
        (not (al_at(Nd, 0) =:= list)) orelse
        (not (xaf_list_len(al_at(Nd, 1)) =:= 3))) of
        true -> {values, nil, Nd};
        false ->
            Items = al_at(Nd, 1),
            HdIt = al_car(Items),
            BndsIt = al_car(al_cdr(Items)),
            BodyIt = al_nth(2, Items),
            BndsNd = xaf_item_node(BndsIt),
            BodyNd = xaf_item_node(BodyIt),
            case ((not (xaf_sym_low(xaf_item_node(HdIt)) =:= "let")) orelse
                (not (al_at(BndsNd, 0) =:= list)) orelse
                (not (xaf_list_len(al_at(BndsNd, 1)) =:= 1)) orelse
                (not (al_at(BodyNd, 0) =:= list)) orelse
                (not (xaf_list_len(al_at(BodyNd, 1)) =:= 4)) orelse
                (not (xaf_list_head_low(BodyNd) =:= "if")) orelse
                al_truthy(xaf_item_has_cmts_p(HdIt)) orelse
                al_truthy(xaf_item_has_cmts_p(BndsIt)) orelse
                (not al_null(xaf_strip_blank_triv(al_at(BndsNd, 2), nil))) orelse
                (al_len(xaf_item_eol(BodyIt)) > 0) orelse
                (not al_null(xaf_strip_blank_triv(al_at(BodyNd, 2), nil))) orelse
                (not al_truthy(xaf_core_unshadowed_p("let", Bound, Fctx))) orelse
                (not al_truthy(xaf_core_unshadowed_p("if", Bound, Fctx))) orelse
                (not al_truthy(xaf_core_unshadowed_p("nil", Bound, Fctx)))) of
                true -> {values, nil, Nd};
                false ->
                    Bi = al_car(al_at(BndsNd, 1)),
                    BndNd = xaf_item_node(Bi),
                    V = xaf_bnd_plain_sym(BndNd),
                    IfIts = al_at(BodyNd, 1),
                    IfHdIt = al_car(IfIts),
                    CondIt = al_car(al_cdr(IfIts)),
                    ThnIt = al_nth(2, IfIts),
                    ElsIt = al_nth(3, IfIts),
                    CondSym = xaf_sym_low(xaf_item_node(CondIt)),
                    ThnNd = xaf_item_node(ThnIt),
                    ElsNd = xaf_item_node(ElsIt),
                    ThnNil = (xaf_sym_low(ThnNd) =:= "nil"),
                    ElsNil = (xaf_sym_low(ElsNd) =:= "nil"),
                    case ((V =:= nil orelse V =:= []) orelse
                        (not al_truthy(xaf_valid_macro_binder_p(V))) orelse
                        al_truthy(xaf_binder_mod_unsafe_p(V, Fctx)) orelse
                        (V =:= "if") orelse
                        (V =:= "let") orelse
                        (not (CondSym =:= V)) orelse
                        al_truthy(xaf_item_has_cmts_p(IfHdIt)) orelse
                        al_truthy(xaf_item_has_cmts_p(CondIt))) of
                        true -> {values, nil, Nd};
                        false ->
                            Nb = al_put(Bound, V, true),
                            LhsIt = al_car(al_at(BndNd, 1)),
                            RhsIt = al_car(al_cdr(al_at(BndNd, 1))),
                            BodyLead = xaf_strip_blank_triv(xaf_item_triv(BodyIt), nil),
                            case (al_truthy(ElsNil) andalso (not al_truthy(ThnNil))) of
                                true -> Tgt = xaf_t1_target("when-let", Bound, Fctx),
                                case ((Tgt =:= nil orelse Tgt =:= []) orelse al_truthy(xaf_item_has_cmts_p(ElsIt))) of
                                    true -> {values, nil, Nd};
                                    false ->
                                        {values, Rchg, Rhs2} = xaf_xform_node(xaf_item_node(RhsIt), Bound, Flags),
                                        Bi2 = case al_truthy(Rchg) of
                                            true -> xaf_item_with_node(Bi, xaf_mk_list_node([LhsIt, xaf_item_with_node(RhsIt, Rhs2)], al_at(BndNd, 2)));
                                            false -> Bi
                                        end,
                                        case al_truthy(xaf_progn_unwrap_ok_p(ThnNd, ThnIt, Nb, Fctx)) of
                                            true ->
                                                {values, Pchg, Pbody2} = xaf_xform_items(al_cdr(al_at(ThnNd, 1)), Nb, Flags),
                                                Lead = xaf_append(BodyLead, xaf_strip_blank_triv(xaf_item_triv(ThnIt), nil)),
                                                BIts = case (Lead =:= nil orelse Lead =:= []) of
                                                    true -> Pbody2;
                                                    false -> al_cons(xaf_prepend_triv_to_item(Lead, al_car(Pbody2)), al_cdr(Pbody2))
                                                end,
                                                Res = xaf_mk_list_node([xaf_mk_sym_item(Tgt) | al_cons(Bi2, BIts)], al_at(Nd, 2)),
                                                PostCnt = al_wrap((9 + al_wrap((xaf_ast_node_count(xaf_item_node(Bi2)) + xaf_ast_node_count_items(Pbody2, 0))))),
                                                case ((xaf_ast_node_count(Res) < PostCnt) andalso (xaf_cst_node_cmts(Nd) =:= xaf_cst_node_cmts(Res))) of
                                                    true -> {values, true, Res};
                                                    false -> {values, nil, Nd}
                                                end;
                                            false ->
                                                {values, Tchg, Thn2} = xaf_xform_node(ThnNd, Nb, Flags),
                                                ThnIt2 = xaf_prepend_triv_to_item(
                                                    BodyLead,
                                                    case al_truthy(Tchg) of
                                                        true -> xaf_item_with_node(ThnIt, Thn2);
                                                        false -> ThnIt
                                                    end
                                                ),
                                                Res_1 = xaf_mk_list_node([xaf_mk_sym_item(Tgt), Bi2, ThnIt2], al_at(Nd, 2)),
                                                PostCnt_1 = al_wrap((7 + al_wrap((xaf_ast_node_count(xaf_item_node(Bi2)) + xaf_ast_node_count(Thn2))))),
                                                case ((not (xaf_sym_low(Thn2) =:= "nil")) andalso
                                                    (xaf_ast_node_count(Res_1) < PostCnt_1) andalso
                                                    (xaf_cst_node_cmts(Nd) =:= xaf_cst_node_cmts(Res_1))) of
                                                    true -> {values, true, Res_1};
                                                    false -> {values, nil, Nd}
                                                end
                                        end
                                end;
                                false -> case (not al_truthy(ElsNil)) of
                                    true -> Tgt_1 = xaf_t1_target("if-let", Bound, Fctx),
                                    case ((Tgt_1 =:= nil orelse Tgt_1 =:= []) orelse
                                        al_truthy(xaf_mentions_sym(ElsNd, V)) orelse
                                        al_truthy(xaf_has_user_mac_call_p(ElsNd, Bound))) of
                                        true -> {values, nil, Nd};
                                        false ->
                                            {values, Rchg_1, Rhs2_1} = xaf_xform_node(xaf_item_node(RhsIt), Bound, Flags),
                                            {values, Tchg_1, Thn2_1} = xaf_xform_node(ThnNd, Nb, Flags),
                                            {values, Echg, Els2} = xaf_xform_node(ElsNd, Nb, Flags),
                                            case ((xaf_sym_low(Els2) =:= "nil") orelse al_truthy(xaf_mentions_sym(Els2, V))) of
                                                true -> {values, nil, Nd};
                                                false ->
                                                    Bi2_1 = case al_truthy(Rchg_1) of
                                                        true ->
                                                            xaf_item_with_node(
                                                                Bi,
                                                                xaf_mk_list_node([LhsIt, xaf_item_with_node(RhsIt, Rhs2_1)], al_at(BndNd, 2))
                                                            );
                                                        false -> Bi
                                                    end,
                                                    ThnIt2_1 = xaf_prepend_triv_to_item(
                                                        BodyLead,
                                                        case al_truthy(Tchg_1) of
                                                            true -> xaf_item_with_node(ThnIt, Thn2_1);
                                                            false -> ThnIt
                                                        end
                                                    ),
                                                    ElsIt2 = case al_truthy(Echg) of
                                                        true -> xaf_item_with_node(ElsIt, Els2);
                                                        false -> ElsIt
                                                    end,
                                                    Res_2 = xaf_mk_list_node([xaf_mk_sym_item(Tgt_1), Bi2_1, ThnIt2_1, ElsIt2], al_at(Nd, 2)),
                                                    PostCnt_2 = al_wrap((6 + al_wrap((xaf_ast_node_count(xaf_item_node(Bi2_1)) + al_wrap((xaf_ast_node_count(Thn2_1) + xaf_ast_node_count(Els2))))))),
                                                    case ((xaf_ast_node_count(Res_2) < PostCnt_2) andalso
                                                        (xaf_cst_node_cmts(Nd) =:= xaf_cst_node_cmts(Res_2))) of
                                                        true -> {values, true, Res_2};
                                                        false -> {values, nil, Nd}
                                                    end
                                            end
                                    end;
                                    false -> {values, nil, Nd}
                                end
                            end
                    end
            end
    end.

%% Tier 2 Folding: Pure Template Macro Anti-Unification + Self-Certifying Round-Trip
%% menv = #(bound fctx gs-scope tloc)
%% mst  = #(pmap gsmap revgs)  (pmap maps param -> (cons nd bound))
%% Check whether a template literal symbol is shadowed by an in-scope auto-gensym binding.
xaf_gs_scope_collides_sym_p(Sym, GsScope, Gsmap) ->
    case (GsScope =:= nil orelse GsScope =:= []) of
        true -> nil;
        false -> case (maps:get(al_car(GsScope), Gsmap, nil) =:= Sym) of
            true -> true;
            false -> xaf_gs_scope_collides_sym_p(Sym, al_cdr(GsScope), Gsmap)
        end
    end.

%% Check whether a matched macro argument references a local variable bound by an enclosing template gensym.
xaf_gs_scope_captured_by_arg_p(ArgNd, GsScope, Gsmap) ->
    case (GsScope =:= nil orelse GsScope =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Mapped = maps:get(al_car(GsScope), Gsmap, nil),
            case (not (Mapped =:= nil orelse Mapped =:= [])) of
                true ->
                    xaf_mentions_sym(ArgNd, Mapped);
                false -> nil
            end
        end) of
            true -> true;
            false -> xaf_gs_scope_captured_by_arg_p(ArgNd, al_cdr(GsScope), Gsmap)
        end
    end.

%% Match a template auto-gensym binder against a source symbol, enforcing a 1-to-1 bijection across bindings.
xaf_match_gs_binder(Gs, CandNd, Gsmap, Revgs, NewGs) ->
    case ((not al_truthy(xaf_is_sym_node(CandNd))) orelse al_truthy(xaf_list_mem_str(NewGs, Gs))) of
        true -> {values, nil, nil, nil, nil};
        false ->
            Sym = al_at(CandNd, 2),
            case (not al_truthy(xaf_valid_macro_binder_p(Sym))) of
                true -> {values, nil, nil, nil, nil};
                false ->
                    Prev = maps:get(Gs, Gsmap, nil),
                    case (not (Prev =:= nil orelse Prev =:= [])) of
                        true -> case (Prev =:= Sym) of
                            true -> {values, true, Gsmap, Revgs, al_cons(Gs, NewGs)};
                            false -> {values, nil, nil, nil, nil}
                        end;
                        false -> case maps:is_key(Sym, Revgs) of
                            true -> {values, nil, nil, nil, nil};
                            false -> {values, true, al_put(Gsmap, Gs, Sym), al_put(Revgs, Sym, Gs), al_cons(Gs, NewGs)}
                        end
                    end
            end
    end.

%% Match a non-gensym template binder (plain, typed, or unquoted param) against a source binding LHS.
xaf_match_literal_binder_node(Tlhs, Nlhs, EvalMenv, Mst) ->
    case (not al_null(xaf_unq_inner(Tlhs))) of
        true -> Name = xaf_sym_low(Nlhs),
        Fctx = al_at(EvalMenv, 1),
        case ((al_truthy(xaf_valid_macro_binder_p(Name)) andalso
                (not al_truthy(xaf_has_trailing_hash_p(Name)))) orelse
            ((al_at(Nlhs, 0) =:= list) andalso
                al_pairp(al_at(Nlhs, 1)) andalso
                al_pairp(al_cdr(al_at(Nlhs, 1))) andalso
                al_truthy(begin
                    Pnm = xaf_param_lhs_sym(Nlhs),
                    case al_truthy(xaf_valid_macro_binder_p(Pnm)) of
                        true ->
                            (not al_truthy(xaf_has_trailing_hash_p(Pnm)));
                        false -> nil
                    end
                end) andalso
                al_truthy(xaf_t2_static_type_items_ok_p(al_cdr(al_at(Nlhs, 1)), Fctx)) andalso
                al_null(al_at(Fctx, 4)) andalso
                al_null(al_at(Fctx, 7)) andalso
                al_null(maps:keys(al_at(Fctx, 5))) andalso
                al_null(maps:keys(al_at(Fctx, 6))))) of
            true -> xaf_match_tmpl(Tlhs, Nlhs, EvalMenv, Mst, nil);
            false -> nil
        end;
        false -> case ((al_at(Tlhs, 0) =:= list) andalso
            (al_at(Nlhs, 0) =:= list) andalso
            al_pairp(al_at(Tlhs, 1)) andalso
            al_pairp(al_at(Nlhs, 1)) andalso
            (xaf_list_len(al_at(Tlhs, 1)) =:= xaf_list_len(al_at(Nlhs, 1)))) of
            true -> Mst1 = xaf_match_tmpl(
                xaf_item_node(al_car(al_at(Tlhs, 1))),
                xaf_item_node(al_car(al_at(Nlhs, 1))),
                EvalMenv,
                Mst,
                nil
            ),
            case ((not (Mst1 =:= nil orelse Mst1 =:= [])) andalso
                al_truthy(xaf_node_struct_eq_list(al_cdr(al_at(Tlhs, 1)), al_cdr(al_at(Nlhs, 1))))) of
                true -> Mst1;
                false -> nil
            end;
            false -> xaf_match_tmpl(Tlhs, Nlhs, EvalMenv, Mst, nil)
        end
    end.

%% Unify `let`/`let*`/`par-let` binding lists between a Tier 2 template and candidate AST while updating scope.
xaf_match_let_bnds(Titems, Nitems, OuterMenv, CurMenv, Mst, SeqP, NewGs, SeenPar) ->
    case ((Titems =:= nil orelse Titems =:= []) andalso (Nitems =:= nil orelse Nitems =:= [])) of
        true -> Ogs = al_at(OuterMenv, 2),
        Cbound = al_at(CurMenv, 0),
        Fctx = al_at(CurMenv, 1),
        Cgs = al_at(CurMenv, 2),
        Ctloc = al_at(CurMenv, 3),
        FinGs = case al_truthy(SeqP) of
            true -> Cgs;
            false -> xaf_append(NewGs, Ogs)
        end,
        {values, Mst, al_vec([Cbound, Fctx, FinGs, Ctloc])};
        false -> case ((Titems =:= nil orelse Titems =:= []) orelse (Nitems =:= nil orelse Nitems =:= [])) of
            true -> {values, nil, nil};
            false -> Tb = xaf_item_node(al_car(Titems)),
            Nb = xaf_item_node(al_car(Nitems)),
            case ((not (al_at(Tb, 0) =:= list)) orelse
                (not (al_at(Nb, 0) =:= list)) orelse
                (not (xaf_list_len(al_at(Tb, 1)) =:= 2)) orelse
                (not (xaf_list_len(al_at(Nb, 1)) =:= 2))) of
                true -> {values, nil, nil};
                false ->
                    Tlhs = xaf_item_node(al_car(al_at(Tb, 1))),
                    Trhs = xaf_item_node(al_car(al_cdr(al_at(Tb, 1)))),
                    Nlhs = xaf_item_node(al_car(al_at(Nb, 1))),
                    Nrhs = xaf_item_node(al_car(al_cdr(al_at(Nb, 1)))),
                    Bnm = xaf_bnd_lhs_sym(Nb),
                    Fctx_1 = al_at(CurMenv, 1),
                    case ((not al_truthy(SeqP)) andalso
                        (not (Bnm =:= nil orelse Bnm =:= [])) andalso
                        maps:is_key(Bnm, SeenPar)) of
                        true -> {values, nil, nil};
                        false ->
                            SeenPar2 = case (al_truthy(SeqP) orelse (Bnm =:= nil orelse Bnm =:= [])) of
                                true -> SeenPar;
                                false -> al_put(SeenPar, Bnm, true)
                            end,
                            EvalMenv = case al_truthy(SeqP) of
                                true -> CurMenv;
                                false -> OuterMenv
                            end,
                            Mst1 = xaf_match_tmpl(Trhs, Nrhs, EvalMenv, Mst, nil),
                            case (Mst1 =:= nil orelse Mst1 =:= []) of
                                true -> {values, nil, nil};
                                false ->
                                    Cbound_1 = al_at(CurMenv, 0),
                                    Cgs_1 = al_at(CurMenv, 2),
                                    Ctloc_1 = al_at(CurMenv, 3),
                                    case al_truthy(xaf_is_gs_node_p(Tlhs)) of
                                        true ->
                                            {values, Ok2, G2, R2, Ng2} = xaf_match_gs_binder(al_at(Tlhs, 2), Nlhs, al_at(Mst1, 1), al_at(Mst1, 2), NewGs),
                                            case (Ok2 =:= nil orelse Ok2 =:= []) of
                                                true -> {values, nil, nil};
                                                false ->
                                                    Mst2 = al_vec([al_at(Mst1, 0), G2, R2]),
                                                    Cbound2 = case (Bnm =:= nil orelse Bnm =:= []) of
                                                        true -> Cbound_1;
                                                        false -> al_put(Cbound_1, Bnm, true)
                                                    end,
                                                    Cgs2 = case al_truthy(SeqP) of
                                                        true -> al_cons(al_at(Tlhs, 2), Cgs_1);
                                                        false -> Cgs_1
                                                    end,
                                                    Cur2 = al_vec([Cbound2, Fctx_1, Cgs2, Ctloc_1]),
                                                    xaf_match_let_bnds(al_cdr(Titems), al_cdr(Nitems), OuterMenv, Cur2, Mst2, SeqP, Ng2, SeenPar2)
                                            end;
                                        false ->
                                            Tbnm = xaf_bnd_lhs_sym(Tb),
                                            case ((al_null(xaf_unq_inner(Tlhs)) andalso
                                                    (not (Tbnm =:= nil orelse Tbnm =:= [])) andalso
                                                    al_truthy(xaf_binder_mod_unsafe_p(Tbnm, Fctx_1))) orelse
                                                ((not al_null(xaf_unq_inner(Tlhs))) andalso
                                                    (not (Bnm =:= nil orelse Bnm =:= [])) andalso
                                                    al_truthy(xaf_binder_mod_unsafe_p(Bnm, Fctx_1)))) of
                                                true -> {values, nil, nil};
                                                false ->
                                                    Mst2_1 = xaf_match_literal_binder_node(Tlhs, Nlhs, EvalMenv, Mst1),
                                                    case (Mst2_1 =:= nil orelse Mst2_1 =:= []) of
                                                        true -> {values, nil, nil};
                                                        false ->
                                                            Cbound2_1 = case (Bnm =:= nil orelse Bnm =:= []) of
                                                                true -> Cbound_1;
                                                                false -> al_put(Cbound_1, Bnm, true)
                                                            end,
                                                            Ctloc2 = case (al_null(xaf_unq_inner(Tlhs)) andalso (not (Tbnm =:= nil orelse Tbnm =:= []))) of
                                                                true -> al_put(Ctloc_1, Tbnm, true);
                                                                false -> Ctloc_1
                                                            end,
                                                            Cur2_1 = al_vec([Cbound2_1, Fctx_1, Cgs_1, Ctloc2]),
                                                            xaf_match_let_bnds(al_cdr(Titems), al_cdr(Nitems), OuterMenv, Cur2_1, Mst2_1, SeqP, NewGs, SeenPar2)
                                                    end
                                            end
                                    end
                            end
                    end
            end
        end
    end.

%% Unify `lambda`/`mv-let`/`bind` parameter lists between a Tier 2 template and candidate AST.
xaf_match_sym_binders(Titems, Nitems, OuterMenv, CurMenv, Mst, NewGs, SeenPar, AllowRest) ->
    case ((Titems =:= nil orelse Titems =:= []) andalso (Nitems =:= nil orelse Nitems =:= [])) of
        true -> Cbound = al_at(CurMenv, 0),
        Fctx = al_at(CurMenv, 1),
        Ctloc = al_at(CurMenv, 3),
        {values, Mst, al_vec([Cbound, Fctx, xaf_append(NewGs, al_at(OuterMenv, 2)), Ctloc])};
        false -> case ((Titems =:= nil orelse Titems =:= []) orelse (Nitems =:= nil orelse Nitems =:= [])) of
            true -> {values, nil, nil};
            false -> Tn = xaf_item_node(al_car(Titems)),
            Nn = xaf_item_node(al_car(Nitems)),
            TRest = case al_truthy(xaf_is_sym_node(Tn)) of true -> (al_at(Tn, 2) =:= "&rest"); false -> nil end,
            NRest = case al_truthy(xaf_is_sym_node(Nn)) of true -> (al_at(Nn, 2) =:= "&rest"); false -> nil end,
            case (al_truthy(TRest) orelse al_truthy(NRest)) of
                true -> case (al_truthy(AllowRest) andalso
                    al_truthy(TRest) andalso
                    al_truthy(NRest) andalso
                    al_pairp(al_cdr(Titems)) andalso
                    al_null(al_cdr(al_cdr(Titems))) andalso
                    al_pairp(al_cdr(Nitems)) andalso
                    al_null(al_cdr(al_cdr(Nitems)))) of
                    true -> xaf_match_sym_binders(al_cdr(Titems), al_cdr(Nitems), OuterMenv, CurMenv, Mst, NewGs, SeenPar, nil);
                    false -> {values, nil, nil}
                end;
                false -> Bnm = xaf_param_lhs_sym(Nn),
                Cbound_1 = al_at(CurMenv, 0),
                Fctx_1 = al_at(CurMenv, 1),
                Cgs = al_at(CurMenv, 2),
                Ctloc_1 = al_at(CurMenv, 3),
                case ((not (Bnm =:= nil orelse Bnm =:= [])) andalso maps:is_key(Bnm, SeenPar)) of
                    true -> {values, nil, nil};
                    false ->
                        SeenPar2 = case (Bnm =:= nil orelse Bnm =:= []) of
                            true -> SeenPar;
                            false -> al_put(SeenPar, Bnm, true)
                        end,
                        case al_truthy(xaf_is_gs_node_p(Tn)) of
                            true ->
                                {values, Ok1, G1, R1, Ng1} = xaf_match_gs_binder(al_at(Tn, 2), Nn, al_at(Mst, 1), al_at(Mst, 2), NewGs),
                                case (Ok1 =:= nil orelse Ok1 =:= []) of
                                    true -> {values, nil, nil};
                                    false ->
                                        Mst1 = al_vec([al_at(Mst, 0), G1, R1]),
                                        Cbound2 = case (Bnm =:= nil orelse Bnm =:= []) of
                                            true -> Cbound_1;
                                            false -> al_put(Cbound_1, Bnm, true)
                                        end,
                                        Cur2 = al_vec([Cbound2, Fctx_1, Cgs, Ctloc_1]),
                                        xaf_match_sym_binders(
                                            al_cdr(Titems),
                                            al_cdr(Nitems),
                                            OuterMenv,
                                            Cur2,
                                            Mst1,
                                            Ng1,
                                            SeenPar2,
                                            AllowRest
                                        )
                                end;
                            false ->
                                Tbnm = xaf_param_lhs_sym(Tn),
                                case ((al_null(xaf_unq_inner(Tn)) andalso
                                        (not (Tbnm =:= nil orelse Tbnm =:= [])) andalso
                                        al_truthy(xaf_binder_mod_unsafe_p(Tbnm, Fctx_1))) orelse
                                    ((not al_null(xaf_unq_inner(Tn))) andalso
                                        (not (Bnm =:= nil orelse Bnm =:= [])) andalso
                                        al_truthy(xaf_binder_mod_unsafe_p(Bnm, Fctx_1)))) of
                                    true -> {values, nil, nil};
                                    false ->
                                        Mst1_1 = xaf_match_literal_binder_node(Tn, Nn, OuterMenv, Mst),
                                        case (Mst1_1 =:= nil orelse Mst1_1 =:= []) of
                                            true -> {values, nil, nil};
                                            false ->
                                                Cbound2_1 = case (Bnm =:= nil orelse Bnm =:= []) of
                                                    true -> Cbound_1;
                                                    false -> al_put(Cbound_1, Bnm, true)
                                                end,
                                                Ctloc2 = case (al_null(xaf_unq_inner(Tn)) andalso (not (Tbnm =:= nil orelse Tbnm =:= []))) of
                                                    true -> al_put(Ctloc_1, Tbnm, true);
                                                    false -> Ctloc_1
                                                end,
                                                Cur2_1 = al_vec([Cbound2_1, Fctx_1, Cgs, Ctloc2]),
                                                xaf_match_sym_binders(
                                                    al_cdr(Titems),
                                                    al_cdr(Nitems),
                                                    OuterMenv,
                                                    Cur2_1,
                                                    Mst1_1,
                                                    NewGs,
                                                    SeenPar2,
                                                    AllowRest
                                                )
                                        end
                                end
                        end
                end
            end
        end
    end.

%% Unify `case` clauses between a Tier 2 template and candidate AST.
xaf_match_case_cls(Tcls, Ncls, Menv, Mst) ->
    case ((Tcls =:= nil orelse Tcls =:= []) andalso (Ncls =:= nil orelse Ncls =:= [])) of
        true -> Mst;
        false -> case ((Tcls =:= nil orelse Tcls =:= []) orelse (Ncls =:= nil orelse Ncls =:= [])) of
            true -> nil;
            false -> Tc = xaf_item_node(al_car(Tcls)),
            Nc = xaf_item_node(al_car(Ncls)),
            case ((not (al_at(Tc, 0) =:= list)) orelse
                (not (al_at(Nc, 0) =:= list)) orelse
                al_null(al_at(Tc, 1)) orelse
                al_null(al_at(Nc, 1)) orelse
                (not (xaf_list_len(al_at(Tc, 1)) =:= xaf_list_len(al_at(Nc, 1))))) of
                true -> nil;
                false ->
                    Ttag = xaf_item_node(al_car(al_at(Tc, 1))),
                    Ntag = xaf_item_node(al_car(al_at(Nc, 1))),
                    Tbody = al_cdr(al_at(Tc, 1)),
                    Nbody = al_cdr(al_at(Nc, 1)),
                    Mst1 = case (not al_null(xaf_unq_inner(Ttag))) of
                        true -> xaf_match_tmpl(Ttag, Ntag, Menv, Mst, nil);
                        false -> case (al_truthy(xaf_t2_quote_literal_ok_p(Ttag)) andalso al_truthy(xaf_node_struct_eq(Ttag, Ntag))) of
                            true -> Mst;
                            false -> nil
                        end
                    end,
                    case (Mst1 =:= nil orelse Mst1 =:= []) of
                        true -> nil;
                        false ->
                            Mst2 = xaf_match_tmpl_items(Tbody, Nbody, Menv, Mst1),
                            case (Mst2 =:= nil orelse Mst2 =:= []) of
                                true -> nil;
                                false -> xaf_match_case_cls(al_cdr(Tcls), al_cdr(Ncls), Menv, Mst2)
                            end
                    end
            end
        end
    end.

%% Unify `match`/`recv-match` clauses between a Tier 2 template and candidate AST, binding pattern vars.
xaf_match_match_cls(Tcls, Ncls, Menv, Mst, IsRecv) ->
    case ((Tcls =:= nil orelse Tcls =:= []) andalso (Ncls =:= nil orelse Ncls =:= [])) of
        true -> Mst;
        false -> case ((Tcls =:= nil orelse Tcls =:= []) orelse (Ncls =:= nil orelse Ncls =:= [])) of
            true -> nil;
            false -> Tc = xaf_item_node(al_car(Tcls)),
            Nc = xaf_item_node(al_car(Ncls)),
            case ((not (al_at(Tc, 0) =:= list)) orelse
                (not (al_at(Nc, 0) =:= list)) orelse
                al_null(al_at(Tc, 1)) orelse
                al_null(al_at(Nc, 1)) orelse
                al_null(al_cdr(al_at(Tc, 1))) orelse
                al_null(al_cdr(al_at(Nc, 1))) orelse
                (not (xaf_list_len(al_at(Tc, 1)) =:= xaf_list_len(al_at(Nc, 1))))) of
                true -> nil;
                false ->
                    Tpat = xaf_item_node(al_car(al_at(Tc, 1))),
                    Npat = xaf_item_node(al_car(al_at(Nc, 1))),
                    Trest = al_cdr(al_at(Tc, 1)),
                    Nrest = al_cdr(al_at(Nc, 1)),
                    Fctx = al_at(Menv, 1),
                    IsAfter = case al_truthy(IsRecv) of
                        true ->
                            ((al_at(Tpat, 0) =:= list) andalso
                                al_pairp(al_at(Tpat, 1)) andalso
                                (xaf_sym_low(xaf_item_node(al_car(al_at(Tpat, 1)))) =:= ":after"));
                        false -> nil
                    end,
                    case ((not al_truthy(IsAfter)) andalso
                        ((not al_truthy(xaf_pat_binders_mod_ok_p(Tpat, Fctx))) orelse
                            (not al_truthy(xaf_pat_binders_mod_ok_p(Npat, Fctx))))) of
                        true -> nil;
                        false ->
                            Mst1 = xaf_match_tmpl(Tpat, Npat, Menv, Mst, nil),
                            case (Mst1 =:= nil orelse Mst1 =:= []) of
                                true -> nil;
                                false ->
                                    Bmenv = case al_truthy(IsAfter) of
                                        true -> Menv;
                                        false ->
                                            al_vec([
                                                xaf_bind_pat_vars(Npat, al_at(Menv, 0)),
                                                Fctx,
                                                al_at(Menv, 2),
                                                xaf_bind_pat_vars(Tpat, al_at(Menv, 3))
                                            ])
                                    end,
                                    Mst2 = xaf_match_tmpl_items(Trest, Nrest, Bmenv, Mst1),
                                    case (Mst2 =:= nil orelse Mst2 =:= []) of
                                        true -> nil;
                                        false -> xaf_match_match_cls(al_cdr(Tcls), al_cdr(Ncls), Menv, Mst2, IsRecv)
                                    end
                            end
                    end
            end
        end
    end.

%% Sequentially unify corresponding items of a template list and candidate list.
xaf_match_tmpl_items(Titems, Nitems, Menv, Mst) ->
    case ((Titems =:= nil orelse Titems =:= []) andalso (Nitems =:= nil orelse Nitems =:= [])) of
        true -> Mst;
        false -> case ((Titems =:= nil orelse Titems =:= []) orelse (Nitems =:= nil orelse Nitems =:= [])) of
            true -> nil;
            false -> Mst1 = xaf_match_tmpl(xaf_item_node(al_car(Titems)), xaf_item_node(al_car(Nitems)), Menv, Mst, nil),
            case (Mst1 =:= nil orelse Mst1 =:= []) of
                true -> nil;
                false -> xaf_match_tmpl_items(al_cdr(Titems), al_cdr(Nitems), Menv, Mst1)
            end
        end
    end.

%% Match an atom template node against a candidate atom node, checking gensyms, shadowing, and literals.
% local
xaf_match_tmpl_atom(Tnd, Nd, Menv, Mst, IsHead) ->
    Bound = al_at(Menv, 0),
    Fctx = al_at(Menv, 1),
    GsScope = al_at(Menv, 2),
    Tloc = al_at(Menv, 3),
    Gsmap = al_at(Mst, 1),
    case al_truthy(xaf_is_gs_node_p(Tnd)) of
        true -> Gs = al_at(Tnd, 2),
        case (al_truthy(xaf_list_mem_str(GsScope, Gs)) andalso
            al_truthy(xaf_is_sym_node(Nd)) andalso
            ((not al_truthy(IsHead)) orelse (not al_truthy(xaf_is_core_sym_p(al_at(Nd, 2))))) andalso
            (al_at(Nd, 2) =:= maps:get(Gs, Gsmap, nil))) of
            true -> Mst;
            false -> nil
        end;
        false -> case al_truthy(xaf_has_trailing_hash_node_p(Tnd)) of
            true -> nil;
            false -> case al_truthy(xaf_is_sym_node(Tnd)) of
                true -> Sym = al_at(Tnd, 2),
                case (al_truthy(xaf_is_sym_node(Nd)) andalso
                    (Sym =:= al_at(Nd, 2)) andalso
                    (not al_truthy(xaf_gs_scope_collides_sym_p(Sym, GsScope, Gsmap))) andalso
                    ((not al_truthy(IsHead)) orelse
                        al_null(maps:get(Sym, Bound, nil)) orelse
                        maps:is_key(Sym, Tloc)) andalso
                    (maps:is_key(Sym, Tloc) orelse (not al_truthy(xaf_tmpl_sym_mod_unsafe_p(Sym, Fctx))))) of
                    true -> Mst;
                    false -> nil
                end;
                false -> case ((not al_truthy(xaf_is_sym_node(Nd))) andalso (al_at(Tnd, 2) =:= al_at(Nd, 2))) of
                    true -> Mst;
                    false -> nil
                end
            end
        end
    end.

%% Match a list template node against a candidate list node, extending binder scopes on special forms.
% local
xaf_match_tmpl_list(Tnd, Nd, Menv, Mst) ->
    Bound = al_at(Menv, 0),
    Fctx = al_at(Menv, 1),
    Tits = al_at(Tnd, 1),
    Nits = al_at(Nd, 1),
    case ((Tits =:= nil orelse Tits =:= []) andalso (Nits =:= nil orelse Nits =:= [])) of
        true -> Mst;
        false -> case ((Tits =:= nil orelse Tits =:= []) orelse (Nits =:= nil orelse Nits =:= [])) of
            true -> nil;
            false -> Tlen = xaf_list_len(Tits),
            case (not (Tlen =:= xaf_list_len(Nits))) of
                true -> nil;
                false ->
                    Thd = xaf_item_node(al_car(Tits)),
                    Nhd = xaf_item_node(al_car(Nits)),
                    Thn = xaf_sym_low(Thd),
                    case (Thn =:= "quote") of
                        true ->
                            case ((Tlen =:= 2) andalso
                                al_truthy(xaf_core_unshadowed_p("quote", Bound, Fctx)) andalso
                                al_truthy(xaf_t2_quote_literal_ok_p(xaf_item_node(al_car(al_cdr(Tits))))) andalso
                                al_truthy(xaf_node_struct_eq(Tnd, Nd))) of
                                true -> Mst;
                                false -> nil
                            end;
                        false ->
                            Mst1 = xaf_match_tmpl(Thd, Nhd, Menv, Mst, true),
                            case (Mst1 =:= nil orelse Mst1 =:= []) of
                                true -> nil;
                                false -> case (((Thn =:= "let") orelse
                                        (Thn =:= "let*") orelse
                                        ((Thn =:= "par-let") andalso
                                            (Tlen >= 3) andalso
                                            (al_at(xaf_item_node(al_car(al_cdr(Tits))), 0) =:= list) andalso
                                            (al_at(xaf_item_node(al_car(al_cdr(Nits))), 0) =:= list) andalso
                                            al_truthy(xaf_all_bnds_valid_p(al_at(xaf_item_node(al_car(al_cdr(Tits))), 1))) andalso
                                            al_truthy(xaf_all_bnds_valid_p(al_at(xaf_item_node(al_car(al_cdr(Nits))), 1))))) andalso
                                    (Tlen >= 3) andalso
                                    (al_at(xaf_item_node(al_car(al_cdr(Tits))), 0) =:= list) andalso
                                    (al_at(xaf_item_node(al_car(al_cdr(Nits))), 0) =:= list) andalso
                                    al_truthy(xaf_core_unshadowed_p(Thn, Bound, Fctx))) of
                                    true -> {values, Mst2, Bmenv} = xaf_match_let_bnds(
                                        al_at(xaf_item_node(al_car(al_cdr(Tits))), 1),
                                        al_at(xaf_item_node(al_car(al_cdr(Nits))), 1),
                                        Menv,
                                        Menv,
                                        Mst1,
                                        (Thn =:= "let*"),
                                        nil,
                                        #{}
                                    ),
                                    case (Mst2 =:= nil orelse Mst2 =:= []) of
                                        true -> nil;
                                        false -> xaf_match_tmpl_items(al_cdr(al_cdr(Tits)), al_cdr(al_cdr(Nits)), Bmenv, Mst2)
                                    end;
                                    false -> case ((Thn =:= "lambda") andalso
                                        (Tlen >= 3) andalso
                                        (al_at(xaf_item_node(al_car(al_cdr(Tits))), 0) =:= list) andalso
                                        (al_at(xaf_item_node(al_car(al_cdr(Nits))), 0) =:= list) andalso
                                        al_truthy(xaf_core_unshadowed_p("lambda", Bound, Fctx))) of
                                        true -> {values, LhdrT, LbodyT} = xaf_skip_lambda_header(al_cdr(al_cdr(Tits))),
                                        {values, LhdrN, LbodyN} = xaf_skip_lambda_header(al_cdr(al_cdr(Nits))),
                                        case (not al_truthy(xaf_node_struct_eq_list(LhdrT, LhdrN))) of
                                            true -> nil;
                                            false ->
                                                {values, Mst2_1, Bmenv_1} = xaf_match_sym_binders(
                                                    al_at(xaf_item_node(al_car(al_cdr(Tits))), 1),
                                                    al_at(xaf_item_node(al_car(al_cdr(Nits))), 1),
                                                    Menv,
                                                    Menv,
                                                    Mst1,
                                                    nil,
                                                    #{},
                                                    true
                                                ),
                                                case (Mst2_1 =:= nil orelse Mst2_1 =:= []) of
                                                    true -> nil;
                                                    false -> xaf_match_tmpl_items(LbodyT, LbodyN, Bmenv_1, Mst2_1)
                                                end
                                        end;
                                        false -> case (((Thn =:= "mv-let") orelse (Thn =:= "bind")) andalso
                                            (Tlen >= 4) andalso
                                            (al_at(xaf_item_node(al_car(al_cdr(Tits))), 0) =:= list) andalso
                                            (al_at(xaf_item_node(al_car(al_cdr(Nits))), 0) =:= list) andalso
                                            al_truthy(xaf_core_unshadowed_p(Thn, Bound, Fctx))) of
                                            true -> Mst2_2 = xaf_match_tmpl(xaf_item_node(al_nth(2, Tits)), xaf_item_node(al_nth(2, Nits)), Menv, Mst1, nil),
                                            case (Mst2_2 =:= nil orelse Mst2_2 =:= []) of
                                                true -> nil;
                                                false ->
                                                    {values, Mst3, Bmenv_2} = xaf_match_sym_binders(
                                                        al_at(xaf_item_node(al_car(al_cdr(Tits))), 1),
                                                        al_at(xaf_item_node(al_car(al_cdr(Nits))), 1),
                                                        Menv,
                                                        Menv,
                                                        Mst2_2,
                                                        nil,
                                                        #{},
                                                        nil
                                                    ),
                                                    case (Mst3 =:= nil orelse Mst3 =:= []) of
                                                        true -> nil;
                                                        false -> xaf_match_tmpl_items(al_cdr(al_cdr(al_cdr(Tits))), al_cdr(al_cdr(al_cdr(Nits))), Bmenv_2, Mst3)
                                                    end
                                            end;
                                            false -> case ((Thn =:= "case") andalso
                                                (Tlen >= 2) andalso
                                                al_truthy(xaf_core_unshadowed_p("case", Bound, Fctx))) of
                                                true -> Mst2_3 = xaf_match_tmpl(
                                                    xaf_item_node(al_car(al_cdr(Tits))),
                                                    xaf_item_node(al_car(al_cdr(Nits))),
                                                    Menv,
                                                    Mst1,
                                                    nil
                                                ),
                                                case (Mst2_3 =:= nil orelse Mst2_3 =:= []) of
                                                    true -> nil;
                                                    false -> xaf_match_case_cls(al_cdr(al_cdr(Tits)), al_cdr(al_cdr(Nits)), Menv, Mst2_3)
                                                end;
                                                false -> case ((Thn =:= "match") andalso
                                                    (Tlen >= 2) andalso
                                                    al_truthy(xaf_core_unshadowed_p("match", Bound, Fctx))) of
                                                    true -> Mst2_4 = xaf_match_tmpl(
                                                        xaf_item_node(al_car(al_cdr(Tits))),
                                                        xaf_item_node(al_car(al_cdr(Nits))),
                                                        Menv,
                                                        Mst1,
                                                        nil
                                                    ),
                                                    case (Mst2_4 =:= nil orelse Mst2_4 =:= []) of
                                                        true -> nil;
                                                        false -> xaf_match_match_cls(al_cdr(al_cdr(Tits)), al_cdr(al_cdr(Nits)), Menv, Mst2_4, nil)
                                                    end;
                                                    false -> case ((Thn =:= "recv-match") andalso al_truthy(xaf_core_unshadowed_p("recv-match", Bound, Fctx))) of
                                                        true -> xaf_match_match_cls(al_cdr(Tits), al_cdr(Nits), Menv, Mst1, true);
                                                        false -> xaf_match_tmpl_items(al_cdr(Tits), al_cdr(Nits), Menv, Mst1)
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

%% Anti-unify a Tier 2 macro template against a candidate CST node with capture, purity, and shadowing guards.
xaf_match_tmpl(Tnd, Nd, Menv, Mst, IsHead) ->
    Unq = xaf_unq_inner(Tnd),
    Bound = al_at(Menv, 0),
    Fctx = al_at(Menv, 1),
    GsScope = al_at(Menv, 2),
    case (not (Unq =:= nil orelse Unq =:= [])) of
        true ->
            P = al_at(Unq, 2),
            Pmap = al_at(Mst, 0),
            Gsmap = al_at(Mst, 1),
            Revgs = al_at(Mst, 2),
            case (al_truthy(xaf_gs_scope_captured_by_arg_p(Nd, GsScope, Gsmap)) orelse
                ((not (GsScope =:= nil orelse GsScope =:= [])) andalso
                    al_truthy(xaf_has_user_mac_call_p(Nd, Bound)))) of
                true -> nil;
                false -> case maps:is_key(P, Pmap) of
                    true -> Prev = maps:get(P, Pmap, nil),
                    case (al_truthy(xaf_node_struct_eq(al_car(Prev), Nd)) andalso
                        al_truthy(xaf_expr_pure_p(al_car(Prev), al_cdr(Prev), Fctx)) andalso
                        al_truthy(xaf_expr_pure_p(Nd, Bound, Fctx))) of
                        true -> Mst;
                        false -> nil
                    end;
                    false -> al_vec([al_put(Pmap, P, al_cons(Nd, Bound)), Gsmap, Revgs])
                end
            end;
        false ->
            Tk = al_at(Tnd, 0),
            Nk = al_at(Nd, 0),
            case (not (Tk =:= Nk)) of
                true -> nil;
                false -> case (Tk =:= atom) of
                    true -> xaf_match_tmpl_atom(Tnd, Nd, Menv, Mst, IsHead);
                    false -> case (Tk =:= quote) of
                        true -> case ((al_at(Tnd, 1) =:= "'") andalso
                            al_truthy(xaf_t2_quote_literal_ok_p(xaf_item_node(al_at(Tnd, 2)))) andalso
                            al_truthy(xaf_node_struct_eq(Tnd, Nd))) of
                            true -> Mst;
                            false -> nil
                        end;
                        false -> case (Tk =:= list) of
                            true -> xaf_match_tmpl_list(Tnd, Nd, Menv, Mst);
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Instantiate every item of a template list for round-trip certification.
xaf_inst_tmpl_items(Titems, Pmap, Gsmap, Acc) ->
    case (Titems =:= nil orelse Titems =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nd2 = xaf_inst_tmpl(xaf_item_node(al_car(Titems)), Pmap, Gsmap),
            xaf_inst_tmpl_items(al_cdr(Titems), Pmap, Gsmap, al_cons(xaf_mk_item(nil, Nd2, ""), Acc))
    end.

%% Re-expand a matched Tier 2 template with its captured arguments and gensyms to certify structural equality.
xaf_inst_tmpl(Tnd, Pmap, Gsmap) ->
    Unq = xaf_unq_inner(Tnd),
    case (not (Unq =:= nil orelse Unq =:= [])) of
        true -> al_car(maps:get(al_at(Unq, 2), Pmap, nil));
        false ->
            K = al_at(Tnd, 0),
            case (K =:= atom) of
                true -> case al_truthy(xaf_is_gs_node_p(Tnd)) of
                    true ->
                        Mapped = maps:get(al_at(Tnd, 2), Gsmap, nil),
                        al_vec([atom, Mapped, Mapped, -1, -1, -1, true]);
                    false -> Tnd
                end;
                false -> case (K =:= quote) of
                    true -> Tnd;
                    false -> case (K =:= list) of
                        true -> case (xaf_list_head_low(Tnd) =:= "quote") of
                            true -> Tnd;
                            false -> xaf_mk_list_node(xaf_inst_tmpl_items(al_at(Tnd, 1), Pmap, Gsmap, nil), nil)
                        end;
                        false -> Tnd
                    end
                end
            end
    end.

%% Assemble the ordered macro call argument items from a matched parameter map.
xaf_build_t2_args(Params, Pmap, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> {values, true, lists:reverse(Acc)};
        false ->
            P = al_car(Params),
            case (not maps:is_key(P, Pmap)) of
                true -> {values, nil, nil};
                false ->
                    xaf_build_t2_args(
                        al_cdr(Params),
                        Pmap,
                        al_cons(xaf_mk_item(nil, al_car(maps:get(P, Pmap, nil)), ""), Acc)
                    )
            end
    end.

%% Core Tier 2 macro-folding matcher that checks shadowing, opaque imports, hygiene, AST shrinkage, comment preservation, and round-trip structural equality.
xaf_try_one_t2_core(Spec, Nd, Bound, Fctx, SkipTmplInt, FileHasInt, SiteHasCmts, KnownSz) ->
    MRaw = al_at(Spec, 0),
    MLow = al_at(Spec, 1),
    Params = al_at(Spec, 2),
    Tmpl = al_at(Spec, 3),
    case ((not al_null(maps:get(MLow, Bound, nil))) orelse
        al_truthy(xaf_tim_shadowed_p(MLow, Bound)) orelse
        al_truthy(al_at(Fctx, 7)) orelse
        al_truthy(xaf_t1_uses_name_p(al_at(Fctx, 0), MLow)) orelse
        maps:is_key(MLow, al_at(Fctx, 5))) of
        true -> {values, nil, nil, 0};
        false ->
            Em = #{},
            Menv0 = al_vec([Bound, Fctx, nil, Em]),
            Mst0 = al_vec([Em, Em, Em]),
            Mst = xaf_match_tmpl(Tmpl, Nd, Menv0, Mst0, nil),
            case ((Mst =:= nil orelse Mst =:= []) orelse
                al_truthy(xaf_has_user_mac_call_p(Tmpl, Bound)) orelse
                ((not al_truthy(SkipTmplInt)) andalso al_truthy(xaf_has_internal_sym_loop([Tmpl])))) of
                true -> {values, nil, nil, 0};
                false ->
                    Pmap = al_at(Mst, 0),
                    Gsmap = al_at(Mst, 1),
                    {values, Oka, ArgIts} = xaf_build_t2_args(Params, Pmap, nil),
                    case ((Oka =:= nil orelse Oka =:= []) orelse
                        (al_truthy(FileHasInt) andalso al_truthy(xaf_items_have_internal_sym_p(ArgIts)))) of
                        true -> {values, nil, nil, 0};
                        false ->
                            OldCnt = case (KnownSz > 0) of
                                true -> KnownSz;
                                false -> xaf_ast_node_count(Nd)
                            end,
                            NewCnt = al_wrap((2 + xaf_ast_node_count_items(ArgIts, 0))),
                            case (not (NewCnt < OldCnt)) of
                                true -> {values, nil, nil, 0};
                                false ->
                                    CallNd = xaf_mk_list_node(al_cons(xaf_mk_sym_item(MRaw), ArgIts), al_at(Nd, 2)),
                                    case (al_truthy(SiteHasCmts) andalso
                                        al_truthy(xaf_cst_has_cmts_p(Nd)) andalso
                                        (not (xaf_cst_node_cmts(Nd) =:= xaf_cst_node_cmts(CallNd)))) of
                                        true -> {values, nil, nil, 0};
                                        false ->
                                            Inst = xaf_inst_tmpl(Tmpl, Pmap, Gsmap),
                                            case al_truthy(xaf_node_struct_eq(Inst, Nd)) of
                                                true -> {values, true, CallNd, NewCnt};
                                                false -> {values, nil, nil, 0}
                                            end
                                    end
                            end
                    end
            end
    end.

%% Attempt to fold a CST node with one Tier 2 macro spec and verify round-trip equality, shrinkage, and comments.
xaf_try_one_t2(Spec, Nd, Bound, Fctx) ->
    xaf_try_one_t2_core(Spec, Nd, Bound, Fctx, nil, true, true, 0).

%% Try all candidate Tier 2 macros against a node and pick the smallest valid fold.
xaf_try_fold_t2_loop(Specs, Nd, Bound, Fctx, DiscoveryP, BestNd, BestCnt) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true ->
            case (BestNd =:= nil orelse BestNd =:= []) of
                true -> {values, nil, Nd};
                false -> {values, true, BestNd}
            end;
        false ->
            Spec = al_car(Specs),
            case (al_truthy(DiscoveryP) andalso al_truthy(xaf_disc_captures_bound_p(al_at(Spec, 4), Bound))) of
                true -> xaf_try_fold_t2_loop(al_cdr(Specs), Nd, Bound, Fctx, DiscoveryP, BestNd, BestCnt);
                false ->
                    {values, Ok, Cand, Cnt} = xaf_try_one_t2(Spec, Nd, Bound, Fctx),
                    case (al_truthy(Ok) andalso ((BestNd =:= nil orelse BestNd =:= []) orelse (Cnt < BestCnt))) of
                        true -> xaf_try_fold_t2_loop(al_cdr(Specs), Nd, Bound, Fctx, DiscoveryP, Cand, Cnt);
                        false -> xaf_try_fold_t2_loop(al_cdr(Specs), Nd, Bound, Fctx, DiscoveryP, BestNd, BestCnt)
                    end
            end
    end.

%% Entry point attempting Tier 2 macro folding on a list node when a fold context is active.
xaf_try_fold_t2(Nd, Bound, DiscoveryP) ->
    Fctx = maps:get("__xaf_fold_ctx__", Bound, nil),
    case ((Fctx =:= nil orelse Fctx =:= []) orelse
        (not (al_at(Nd, 0) =:= list)) orelse
        al_null(al_at(Fctx, 1))) of
        true -> {values, nil, Nd};
        false -> xaf_try_fold_t2_loop(al_at(Fctx, 1), Nd, Bound, Fctx, DiscoveryP, nil, 0)
    end.

%% Finalize a transformed list node and optionally run Tier 2 macro folding when enabled.
xaf_finish_list_node(Chg, Items, Trail, Orig, Bound, Flags) ->
    Cur = case al_truthy(Chg) of
        true -> xaf_mk_list_node(Items, Trail);
        false -> Orig
    end,
    case (al_truthy(al_at(Flags, 4)) andalso (not al_truthy(al_at(Flags, 5)))) of
        true ->
            {values, Fchg, Fnd} = xaf_try_fold_t2(Cur, Bound, nil),
            case al_truthy(Fchg) of
                true -> {values, true, Fnd};
                false -> {values, Chg, Cur}
            end;
        false -> {values, Chg, Cur}
    end.

%% ->> steps: a symbol-headed step is never macro-expanded by the expander, so only
%% transform its arguments, never the step node itself (no fold of the step head).
xaf_xform_thread_steps(Items, Bound, Flags, Acc, AnyChg) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, AnyChg, lists:reverse(Acc)};
        false ->
            It = al_car(Items),
            Snd = xaf_item_node(It),
            case ((al_at(Snd, 0) =:= list) andalso
                al_pairp(al_at(Snd, 1)) andalso
                al_truthy(xaf_is_sym_node(xaf_item_node(al_car(al_at(Snd, 1)))))) of
                true ->
                    {values, Chg, Args2} = xaf_xform_items(al_cdr(al_at(Snd, 1)), Bound, Flags),
                    It2 = case al_truthy(Chg) of
                        true -> xaf_item_with_node(It, xaf_mk_list_node(al_cons(al_car(al_at(Snd, 1)), Args2), al_at(Snd, 2)));
                        false -> It
                    end,
                    xaf_xform_thread_steps(
                        al_cdr(Items),
                        Bound,
                        Flags,
                        al_cons(It2, Acc),
                        case AnyChg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg end
                    );
                false ->
                    {values, Chg_1, Nd2} = xaf_xform_node(Snd, Bound, Flags),
                    It2_1 = case al_truthy(Chg_1) of
                        true -> xaf_item_with_node(It, Nd2);
                        false -> It
                    end,
                    xaf_xform_thread_steps(
                        al_cdr(Items),
                        Bound,
                        Flags,
                        al_cons(It2_1, Acc),
                        case AnyChg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Chg_1 end
                    )
            end
    end.

%% Transform siblings bottom-up, then reverse the rebuilt list after the first edit.
% local
% -spec xaf_xform_items_changed(list(list()), map(), list(), list(list())) -> any().
xaf_xform_items_changed(Items, Bound, Flags, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, true, lists:reverse(Acc)};
        false ->
            It = al_car(Items),
            Nd = xaf_item_node(It),
            case (al_at(Nd, 0) =:= list) of
                true ->
                    {values, Chg, Nd2} = xaf_xform_node(Nd, Bound, Flags),
                    xaf_xform_items_changed(
                        al_cdr(Items),
                        Bound,
                        Flags,
                        al_cons(case al_truthy(Chg) of
                            true -> xaf_item_with_node(It, Nd2);
                            false -> It
                        end, Acc)
                    );
                false -> xaf_xform_items_changed(al_cdr(Items), Bound, Flags, al_cons(It, Acc))
            end
    end.

%% Copy only the prefix that precedes an actual rewrite.
% local
% -spec xaf_xform_items_prefix(list(list()), integer(), list(list())) -> list(list()).
xaf_xform_items_prefix(Items, N, Acc) ->
    case (N =:= 0) of
        true -> Acc;
        false -> xaf_xform_items_prefix(al_cdr(Items), al_wrap((N - 1)), al_cons(al_car(Items), Acc))
    end.

%% Scan unchanged siblings without allocating; only list nodes are transformable.
% local
% -spec xaf_xform_items_loop(list(list()), map(), list(), list(list()), integer()) -> any().
xaf_xform_items_loop(Items, Bound, Flags, Orig, N) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, nil, Orig};
        false ->
            It = al_car(Items),
            Nd = xaf_item_node(It),
            case (al_at(Nd, 0) =:= list) of
                true ->
                    {values, Chg, Nd2} = case al_truthy(al_at(Flags, 4)) of
                        true -> xaf_xform_node(Nd, Bound, Flags);
                        false -> xaf_xform_node_inner(Nd, Bound, Flags)
                    end,
                    case al_truthy(Chg) of
                        true ->
                            xaf_xform_items_changed(
                                al_cdr(Items),
                                Bound,
                                Flags,
                                al_cons(xaf_item_with_node(It, Nd2), xaf_xform_items_prefix(Orig, N, nil))
                            );
                        false -> xaf_xform_items_loop(al_cdr(Items), Bound, Flags, Orig, al_wrap((N + 1)))
                    end;
                false -> xaf_xform_items_loop(al_cdr(Items), Bound, Flags, Orig, al_wrap((N + 1)))
            end
    end.

%% Transform siblings under one lexical scope, sharing the input list when no node changed.
% local
% -spec xaf_xform_items(list(list()), map(), list()) -> any().
xaf_xform_items(Items, Bound, Flags) ->
    xaf_xform_items_loop(Items, Bound, Flags, Items, 0).

%% Recognize function definition heads (`def`, `defun`, `def-`, `defun-local`).
xaf_defun_head_p(Name) ->
    ((Name =:= "def") orelse
        (Name =:= "defun") orelse
        (Name =:= "def-") orelse
        (Name =:= "defun-local")).

%% Mark single-line predicate list items that exceed the column budget as synthetic so the emitter wraps them.
% local
xaf_mark_over_col_items(Items, Src, Limit, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Items),
            Nd = xaf_item_node(It),
            It2 = case ((al_at(Nd, 0) =:= list) andalso
                al_pairp(al_at(Nd, 1)) andalso
                al_pairp(al_cdr(al_at(Nd, 1))) andalso
                al_truthy(xaf_node_over_col_p(Nd, Src, Limit))) of
                true -> xaf_item_with_node(It, xaf_mk_list_node(al_at(Nd, 1), al_at(Nd, 2)));
                false -> It
            end,
            xaf_mark_over_col_items(al_cdr(Items), Src, Limit, al_cons(It2, Acc))
    end.

%% Transform predicate expressions inside a refinement type `(Base b p1 p2 ...)` using ordinary expression rules.
% local
xaf_xform_refinement_type(Nd, Items, Bound, Flags, Src) ->
    BaseIt = al_car(Items),
    BIt = al_car(al_cdr(Items)),
    Preds = al_cdr(al_cdr(Items)),
    Bnm = al_at(xaf_item_node(BIt), 2),
    Pbound = al_put(Bound, Bnm, true),
    Pflags = al_vec([al_at(Flags, 0), al_at(Flags, 1), al_at(Flags, 2), al_at(Flags, 3), nil, nil]),
    {values, Pchg, Preds2} = xaf_xform_items(Preds, Pbound, Pflags),
    Over = case (not al_truthy(Pchg)) of true -> xaf_node_over_col_p(Nd, Src, 88); false -> nil end,
    case (al_truthy(Pchg) orelse al_truthy(Over)) of
        true ->
            Preds3 = case al_truthy(Over) of
                true -> xaf_mark_over_col_items(Preds2, Src, 88, nil);
                false -> Preds2
            end,
            {values, true, xaf_mk_list_node([BaseIt | al_cons(BIt, Preds3)], al_at(Nd, 2))};
        false -> {values, nil, Nd}
    end.

%% Transform a list of sibling type-expression items, preserving unchanged items verbatim.
% local
xaf_xform_type_items(Items, Bound, Flags, Acc, AnyChg) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, AnyChg, lists:reverse(Acc)};
        false ->
            It = al_car(Items),
            Nd = xaf_item_node(It),
            case (al_at(Nd, 0) =:= list) of
                true ->
                    {values, Chg, Nd2} = xaf_xform_type_node(Nd, Bound, Flags),
                    It2 = case al_truthy(Chg) of
                        true -> xaf_item_with_node(It, Nd2);
                        false -> It
                    end,
                    xaf_xform_type_items(
                        al_cdr(Items),
                        Bound,
                        Flags,
                        al_cons(It2, Acc),
                        case AnyChg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg end
                    );
                false -> xaf_xform_type_items(al_cdr(Items), Bound, Flags, al_cons(It, Acc), AnyChg)
            end
    end.

%% Transform parameter and return types inside a `(fn (A ...) R [eff])` function type.
% local
xaf_xform_fn_type(Nd, Items, Bound, Flags) ->
    PIt = al_car(al_cdr(Items)),
    PNd = xaf_item_node(PIt),
    Rest = al_cdr(al_cdr(Items)),
    {values, Pchg, PIt2} = case (al_at(PNd, 0) =:= list) of
        true ->
            {values, C, Ps2} = xaf_xform_type_items(al_at(PNd, 1), Bound, Flags, nil, nil),
            case al_truthy(C) of
                true -> {values, true, xaf_item_with_node(PIt, xaf_mk_list_node(Ps2, al_at(PNd, 2)))};
                false -> {values, nil, PIt}
            end;
        false -> {values, nil, PIt}
    end,
    {values, Rchg, Rest2} = case (is_list(Rest) andalso Rest =/= []) of
        true ->
            {values, C_1, R2} = xaf_xform_type_node(xaf_item_node(al_car(Rest)), Bound, Flags),
            case al_truthy(C_1) of
                true -> {values, true, al_cons(xaf_item_with_node(al_car(Rest), R2), al_cdr(Rest))};
                false -> {values, nil, Rest}
            end;
        false -> {values, nil, Rest}
    end,
    xaf_ret_list_if(
        case Pchg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Rchg end,
        [al_car(Items) | al_cons(PIt2, Rest2)],
        al_at(Nd, 2),
        Nd
    ).

%% Transform a type expression: format refinement predicates and wrap over-wide singleton unions at 88 cols.
% local
xaf_xform_type_node(Nd, Bound, Flags) ->
    case (al_truthy(al_at(Flags, 5)) orelse (not (al_at(Nd, 0) =:= list))) of
        true -> {values, nil, Nd};
        false ->
            Items = al_at(Nd, 1),
            case (Items =:= nil orelse Items =:= []) of
                true -> {values, nil, Nd};
                false ->
                    Tmap = maps:get("__xaf_types__", Bound, nil),
                    Src = maps:get("__xaf_src__", Bound, nil),
                    HdIt = al_car(Items),
                    Hn = xaf_sym_low(xaf_item_node(HdIt)),
                    case al_truthy(xaf_is_refinement_type_p(Nd, Tmap)) of
                        true -> xaf_xform_refinement_type(Nd, Items, Bound, Flags, Src);
                        false -> case ((Hn =:= "or") andalso al_pairp(al_cdr(Items))) of
                            true -> {values, Chg, Args2} = xaf_xform_type_items(al_cdr(Items), Bound, Flags, nil, nil),
                            NewArgs = case al_truthy(Chg) of
                                true -> Args2;
                                false -> al_cdr(Items)
                            end,
                            HasSing = xaf_items_have_singleton_type_p(NewArgs),
                            WrapP = case (not al_truthy(Chg)) of
                                true ->
                                    case al_pairp(al_cdr(al_cdr(Items))) of
                                        true ->
                                            case al_truthy(HasSing) of true -> xaf_node_over_col_p(Nd, Src, 88); false -> nil end;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            case (al_truthy(Chg) orelse al_truthy(WrapP)) of
                                true ->
                                    {values, true, case al_truthy(HasSing) of
    true -> xaf_mk_type_or_node(al_cons(HdIt, NewArgs), al_at(Nd, 2));
    false -> xaf_mk_list_node(al_cons(HdIt, NewArgs), al_at(Nd, 2))
end};
                                false -> {values, nil, Nd}
                            end;
                            false -> case al_truthy(xaf_t15_record_head_p(Hn)) of
                                true -> xaf_t15_xform_record_type(Nd, Items, Bound, Flags, Src);
                                false -> case ((not (Hn =:= nil orelse Hn =:= [])) andalso al_truthy(xaf_t21_vecn_head_p(Hn))) of
                                    true -> xaf_t21_xform_vecn_type(Nd, Items, Bound, Flags, Src);
                                    false -> case (((Hn =:= "fn") orelse (Hn =:= "function")) andalso al_pairp(al_cdr(Items))) of
                                        true -> xaf_xform_fn_type(Nd, Items, Bound, Flags);
                                        false -> case (Hn =:= "quote") of
                                            true -> {values, nil, Nd};
                                            false -> {values, Chg_1, Args2_1} = xaf_xform_type_items(al_cdr(Items), Bound, Flags, nil, nil),
                                            xaf_ret_list_if(Chg_1, al_cons(HdIt, Args2_1), al_at(Nd, 2), Nd)
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Transform the RHS type of a top-level or module `(type Name RHS)` alias declaration.
xaf_xform_type_decl_node(Nd, Bound, Flags) ->
    case (al_truthy(al_at(Flags, 5)) orelse
        (not (al_at(Nd, 0) =:= list)) orelse
        (not (xaf_list_len(al_at(Nd, 1)) =:= 3))) of
        true -> {values, nil, Nd};
        false ->
            Items = al_at(Nd, 1),
            HdrNd = xaf_item_node(al_car(al_cdr(Items))),
            RhsIt = al_nth(2, Items),
            B1 = case ((al_at(HdrNd, 0) =:= list) andalso
                al_pairp(al_at(HdrNd, 1)) andalso
                al_pairp(al_cdr(al_at(HdrNd, 1)))) of
                true -> al_put(Bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(al_cdr(al_at(HdrNd, 1)), al_map_get_or(Bound, "__xaf_fn_tparams__", #{})));
                false -> Bound
            end,
            {values, Chg, Rhs2} = xaf_xform_type_node(xaf_item_node(RhsIt), B1, Flags),
            xaf_ret_list_if(
                Chg,
                [al_car(Items), al_car(al_cdr(Items)), xaf_item_with_node(RhsIt, Rhs2)],
                al_at(Nd, 2),
                Nd
            )
    end.

%% Transform the type annotation inside a single `(var Type)` binder item when present.
% local
xaf_xform_typed_binder_item(It, Bound, Flags) ->
    Nd = xaf_item_node(It),
    case ((al_at(Nd, 0) =:= list) andalso
        al_truthy(begin
            Xs = al_at(Nd, 1),
            case (is_list(Xs) andalso Xs =/= []) of
                true ->
                    case al_pairp(al_cdr(Xs)) of
                        true ->
                            case al_null(al_cdr(al_cdr(Xs))) of
                                true ->
                                    xaf_is_sym_node(xaf_item_node(al_car(Xs)));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end)) of
        true ->
            Xs_1 = al_at(Nd, 1),
            TyIt = al_car(al_cdr(Xs_1)),
            {values, Chg, Ty2} = xaf_xform_type_node(xaf_item_node(TyIt), Bound, Flags),
            case al_truthy(Chg) of
                true ->
                    {values, true, xaf_item_with_node(
    It,
    xaf_mk_list_node([al_car(Xs_1), xaf_item_with_node(TyIt, Ty2)], al_at(Nd, 2))
)};
                false -> {values, nil, It}
            end;
        false -> {values, nil, It}
    end.

%% Transform type annotations across a list of parameter or `bind` binder items.
% local
xaf_xform_typed_binders_loop(Items, Bound, Flags, Acc, AnyChg) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, AnyChg, lists:reverse(Acc)};
        false ->
            {values, Chg, It2} = xaf_xform_typed_binder_item(al_car(Items), Bound, Flags),
            xaf_xform_typed_binders_loop(
                al_cdr(Items),
                Bound,
                Flags,
                al_cons(It2, Acc),
                case AnyChg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg end
            )
    end.

%% Transform type annotations inside a parenthesized parameter or `bind` binder list node.
% local
xaf_xform_typed_binders_node(Nd, Bound, Flags) ->
    case (not (al_at(Nd, 0) =:= list)) of
        true -> {values, nil, Nd};
        false ->
            {values, Chg, Xs2} = xaf_xform_typed_binders_loop(al_at(Nd, 1), Bound, Flags, nil, nil),
            xaf_ret_list_if(Chg, Xs2, al_at(Nd, 2), Nd)
    end.

%% Detect whether a return-type CST node contains a singleton union or refinement under the active scope `tmap`.
% local
xaf_type_has_wrap_p(Nd, Tmap) ->
    case (not (al_at(Nd, 0) =:= list)) of
        true -> nil;
        false ->
            Items = al_at(Nd, 1),
            case (Items =:= nil orelse Items =:= []) of
                true -> nil;
                false ->
                    Hn = xaf_sym_low(xaf_item_node(al_car(Items))),
                    case ((Hn =:= "or") andalso
                        al_pairp(al_cdr(Items)) andalso
                        al_truthy(xaf_items_have_singleton_type_p(al_cdr(Items)))) of
                        true -> true;
                        false -> case al_truthy(xaf_is_refinement_type_p(Nd, Tmap)) of
                            true -> true;
                            false -> case al_truthy(xaf_t15_record_head_p(Hn)) of
                                true -> true;
                                false -> case ((not (Hn =:= nil orelse Hn =:= [])) andalso al_truthy(xaf_t21_vecn_head_p(Hn))) of
                                    true -> case al_truthy(xaf_t21_poly_vec_head_p(Hn)) of
                                        true ->
                                            case al_pairp(al_cdr(Items)) of
                                                true ->
                                                    xaf_type_has_wrap_p(xaf_item_node(al_car(al_cdr(Items))), Tmap);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                    false -> xaf_any_p(al_cdr(Items), fun(It) -> xaf_type_has_wrap_p(xaf_item_node(It), Tmap) end)
                                end
                            end
                        end
                    end
            end
    end.

%% Tag the `->` atom of a rebuilt `def`/`lambda` return header when its return type follows the 88-col budget.
% local
xaf_tag_t12_ret_hdr(Hdr, Tmap) ->
    case ((is_list(Hdr) andalso Hdr =/= []) andalso
        al_pairp(al_cdr(Hdr)) andalso
        (xaf_sym_low(xaf_item_node(al_car(Hdr))) =:= "->") andalso
        al_truthy(xaf_type_has_wrap_p(xaf_item_node(al_car(al_cdr(Hdr))), Tmap))) of
        true ->
            AIt = al_car(Hdr),
            ANd = xaf_item_node(AIt),
            Tagged = al_vec([
                atom,
                al_at(ANd, 1),
                al_at(ANd, 2),
                al_at(ANd, 3),
                al_at(ANd, 4),
                al_at(ANd, 5),
                al_at(ANd, 6),
                't12-ret'
            ]),
            al_cons(xaf_item_with_node(AIt, Tagged), al_cdr(Hdr));
        false -> Hdr
    end.

%% Test whether a declaration head (`struct`/`defstruct`/`data`) is shadowed by a local binder or top-level def.
% local
% -spec xaf_decl_shadowed_p(string(), map()) -> boolean().
xaf_decl_shadowed_p(Hn, Bound) ->
    case (not al_null(maps:get(Hn, Bound, nil))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                Ls = maps:get("__xaf_ldef_set__", Bound, nil),
                ((not (Ls =:= nil orelse Ls =:= [])) andalso maps:is_key(Hn, Ls))
            end
    end.

%% Transform the return type inside an optional `(-> RetType [!caps])` header list.
% local
xaf_xform_ret_hdr(Hdr, Bound, Flags) ->
    case ((is_list(Hdr) andalso Hdr =/= []) andalso
        al_pairp(al_cdr(Hdr)) andalso
        (xaf_sym_low(xaf_item_node(al_car(Hdr))) =:= "->")) of
        true ->
            RIt = al_car(al_cdr(Hdr)),
            {values, Chg, R2} = xaf_xform_type_node(xaf_item_node(RIt), Bound, Flags),
            case al_truthy(Chg) of
                true -> {values, true, [al_car(Hdr) | al_cons(xaf_item_with_node(RIt, R2), al_cdr(al_cdr(Hdr)))]};
                false -> {values, nil, Hdr}
            end;
        false -> {values, nil, Hdr}
    end.

%% Transform field type annotations inside a `struct` or `data` variant field list.
% local
xaf_xform_struct_fields(Fields, Bound, Flags, Acc, AnyChg) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> {values, AnyChg, lists:reverse(Acc)};
        false ->
            {values, Chg, It2} = xaf_xform_typed_binder_item(al_car(Fields), Bound, Flags),
            xaf_xform_struct_fields(
                al_cdr(Fields),
                Bound,
                Flags,
                al_cons(It2, Acc),
                case AnyChg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg end
            )
    end.

%% Transform field type annotations inside a `struct`/`defstruct` declaration without touching field names.
% local
xaf_xform_struct_form(Nd, Items, Bound, Flags) ->
    case (al_null(al_cdr(Items)) orelse al_null(al_cdr(al_cdr(Items)))) of
        true -> {values, nil, Nd};
        false ->
            HdrNd = xaf_item_node(al_car(al_cdr(Items))),
            Fields = al_cdr(al_cdr(Items)),
            B1 = case ((al_at(HdrNd, 0) =:= list) andalso
                al_pairp(al_at(HdrNd, 1)) andalso
                al_pairp(al_cdr(al_at(HdrNd, 1)))) of
                true -> al_put(Bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(al_cdr(al_at(HdrNd, 1)), al_map_get_or(Bound, "__xaf_fn_tparams__", #{})));
                false -> Bound
            end,
            case (al_null(al_cdr(Fields)) andalso
                al_truthy(begin
                    F0 = xaf_item_node(al_car(Fields)),
                    ((al_at(F0, 0) =:= list) andalso
                        al_pairp(al_at(F0, 1)) andalso
                        (al_at(xaf_item_node(al_car(al_at(F0, 1))), 0) =:= list))
                end)) of
                true ->
                    F0It = al_car(Fields),
                    F0Nd = xaf_item_node(al_car(Fields)),
                    {values, Chg, Fs2} = xaf_xform_struct_fields(al_at(F0Nd, 1), B1, Flags, nil, nil),
                    xaf_ret_list_if(
                        Chg,
                        [
                            al_car(Items),
                            al_car(al_cdr(Items)),
                            xaf_item_with_node(F0It, xaf_mk_list_node(Fs2, al_at(F0Nd, 2)))
                        ],
                        al_at(Nd, 2),
                        Nd
                    );
                false ->
                    {values, Chg_1, Fs2_1} = xaf_xform_struct_fields(Fields, B1, Flags, nil, nil),
                    xaf_ret_list_if(Chg_1, [al_car(Items) | al_cons(al_car(al_cdr(Items)), Fs2_1)], al_at(Nd, 2), Nd)
            end
    end.

%% Transform payload field types across all variants of a `data` declaration.
% local
xaf_xform_data_variants(Vars, Bound, Flags, Acc, AnyChg) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> {values, AnyChg, lists:reverse(Acc)};
        false ->
            It = al_car(Vars),
            Vnd = xaf_item_node(It),
            case ((al_at(Vnd, 0) =:= list) andalso
                al_pairp(al_at(Vnd, 1)) andalso
                al_pairp(al_cdr(al_at(Vnd, 1)))) of
                true ->
                    Xs = al_at(Vnd, 1),
                    {values, Chg, Fs2} = xaf_xform_struct_fields(al_cdr(Xs), Bound, Flags, nil, nil),
                    It2 = case al_truthy(Chg) of
                        true -> xaf_item_with_node(It, xaf_mk_list_node(al_cons(al_car(Xs), Fs2), al_at(Vnd, 2)));
                        false -> It
                    end,
                    xaf_xform_data_variants(
                        al_cdr(Vars),
                        Bound,
                        Flags,
                        al_cons(It2, Acc),
                        case AnyChg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg end
                    );
                false -> xaf_xform_data_variants(al_cdr(Vars), Bound, Flags, al_cons(It, Acc), AnyChg)
            end
    end.

%% Transform variant field type annotations inside a `data` ADT declaration.
% local
xaf_xform_data_form(Nd, Items, Bound, Flags) ->
    case (al_null(al_cdr(Items)) orelse al_null(al_cdr(al_cdr(Items)))) of
        true -> {values, nil, Nd};
        false ->
            HdrNd = xaf_item_node(al_car(al_cdr(Items))),
            B1 = case ((al_at(HdrNd, 0) =:= list) andalso
                al_pairp(al_at(HdrNd, 1)) andalso
                al_pairp(al_cdr(al_at(HdrNd, 1)))) of
                true -> al_put(Bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(al_cdr(al_at(HdrNd, 1)), al_map_get_or(Bound, "__xaf_fn_tparams__", #{})));
                false -> Bound
            end,
            {values, Chg, Vs2} = xaf_xform_data_variants(al_cdr(al_cdr(Items)), B1, Flags, nil, nil),
            xaf_ret_list_if(Chg, [al_car(Items) | al_cons(al_car(al_cdr(Items)), Vs2)], al_at(Nd, 2), Nd)
    end.

%% Transform top-level or direct `(module ...)` declaration items, formatting `(type ...)` RHS refinements and unions.
xaf_xform_decl_items(Items, Bound, Flags, Acc, AnyChg) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, AnyChg, lists:reverse(Acc)};
        false ->
            It = al_car(Items),
            Nd = xaf_item_node(It),
            case al_truthy(xaf_node_depth_gt_p(Nd, 2048)) of
                true -> xaf_xform_decl_items(al_cdr(Items), Bound, Flags, al_cons(It, Acc), AnyChg);
                false -> case (xaf_list_head_low(Nd) =:= "type") of
                    true -> {values, Chg, Nd2} = xaf_xform_type_decl_node(Nd, Bound, Flags),
                    It2 = case al_truthy(Chg) of
                        true -> xaf_item_with_node(It, Nd2);
                        false -> It
                    end,
                    xaf_xform_decl_items(
                        al_cdr(Items),
                        Bound,
                        Flags,
                        al_cons(It2, Acc),
                        case AnyChg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg end
                    );
                    false -> {values, Chg_1, Nd2_1} = xaf_xform_node(Nd, Bound, Flags),
                    It2_1 = case al_truthy(Chg_1) of
                        true -> xaf_item_with_node(It, Nd2_1);
                        false -> It
                    end,
                    xaf_xform_decl_items(
                        al_cdr(Items),
                        Bound,
                        Flags,
                        al_cons(It2_1, Acc),
                        case AnyChg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Chg_1 end
                    )
                end
            end
    end.

%% Transform top-level or module items in source order, updating the fold context at each `import`.
xaf_xform_scope_items(Items, Bound, Flags, Mmods, Mexports, Aconf, Acc, AnyChg) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, AnyChg, lists:reverse(Acc)};
        false ->
            It = al_car(Items),
            Nd = xaf_item_node(It),
            Name = xaf_list_head_low(Nd),
            case (Name =:= "import") of
                true -> Fctx2 = xaf_apply_import_to_fctx(Nd, maps:get("__xaf_fold_ctx__", Bound, nil), Mmods, Mexports, Aconf),
                B2 = al_put(Bound, "__xaf_fold_ctx__", Fctx2),
                xaf_xform_scope_items(al_cdr(Items), B2, Flags, Mmods, Mexports, Aconf, al_cons(It, Acc), AnyChg);
                false -> case al_truthy(xaf_node_depth_gt_p(Nd, 2048)) of
                    true -> xaf_xform_scope_items(al_cdr(Items), Bound, Flags, Mmods, Mexports, Aconf, al_cons(It, Acc), AnyChg);
                    false -> case (Name =:= "type") of
                        true -> case al_truthy(al_at(Flags, 5)) of
                            true -> xaf_xform_scope_items(al_cdr(Items), Bound, Flags, Mmods, Mexports, Aconf, al_cons(It, Acc), AnyChg);
                            false ->
                                {values, Chg, Nd2} = xaf_xform_type_decl_node(Nd, Bound, Flags),
                                It2 = case al_truthy(Chg) of
                                    true -> xaf_item_with_node(It, Nd2);
                                    false -> It
                                end,
                                xaf_xform_scope_items(
                                    al_cdr(Items),
                                    Bound,
                                    Flags,
                                    Mmods,
                                    Mexports,
                                    Aconf,
                                    al_cons(It2, Acc),
                                    case AnyChg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg end
                                )
                        end;
                        false -> case (al_truthy(al_at(Flags, 5)) andalso (not al_truthy(xaf_defun_head_p(Name)))) of
                            true -> xaf_xform_scope_items(al_cdr(Items), Bound, Flags, Mmods, Mexports, Aconf, al_cons(It, Acc), AnyChg);
                            false -> {values, Chg_1, Nd2_1} = xaf_xform_node(Nd, Bound, Flags),
                            It2_1 = case al_truthy(Chg_1) of
                                true -> xaf_item_with_node(It, Nd2_1);
                                false -> It
                            end,
                            xaf_xform_scope_items(
                                al_cdr(Items),
                                Bound,
                                Flags,
                                Mmods,
                                Mexports,
                                Aconf,
                                al_cons(It2_1, Acc),
                                case AnyChg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Chg_1 end
                            )
                        end
                    end
                end
            end
    end.

%% Transform typed LHS annotations and RHS expressions of `let`/`let*`/`par-let` bindings under lexical scope.
xaf_xform_let_bnds(Bitems, EvalBound, CurBound, SeqP, Flags, Acc, AnyChg) ->
    case (Bitems =:= nil orelse Bitems =:= []) of
        true -> {values, AnyChg, lists:reverse(Acc), CurBound};
        false ->
            Bi = al_car(Bitems),
            Bnd = xaf_item_node(Bi),
            case ((al_at(Bnd, 0) =:= list) andalso
                al_truthy(begin
                    Bs = al_at(Bnd, 1),
                    ((is_list(Bs) andalso Bs =/= []) andalso
                        al_pairp(al_cdr(Bs)) andalso
                        al_null(al_cdr(al_cdr(Bs))))
                end)) of
                true ->
                    Bs_1 = al_at(Bnd, 1),
                    LhsIt = al_car(Bs_1),
                    RhsIt = al_car(al_cdr(Bs_1)),
                    LhsNd = xaf_item_node(LhsIt),
                    RhsNd = xaf_item_node(RhsIt),
                    Nm = case al_truthy(xaf_is_sym_node(LhsNd)) of
                        true -> al_at(LhsNd, 2);
                        false -> case ((al_at(LhsNd, 0) =:= list) andalso
                            al_pairp(al_at(LhsNd, 1)) andalso
                            al_truthy(xaf_is_sym_node(xaf_item_node(al_car(al_at(LhsNd, 1)))))) of
                            true -> al_at(xaf_item_node(al_car(al_at(LhsNd, 1))), 2);
                            false -> nil
                        end
                    end,
                    Tag = case ((al_at(LhsNd, 0) =:= list) andalso al_truthy(xaf_lhs_is_uniq_p(LhsNd, CurBound))) of
                        true -> uniq;
                        false -> true
                    end,
                    Eb = case al_truthy(SeqP) of
                        true -> CurBound;
                        false -> EvalBound
                    end,
                    Nb = case (Nm =:= nil orelse Nm =:= []) of
                        true -> CurBound;
                        false -> al_put(CurBound, Nm, Tag)
                    end,
                    {values, Lchg, LhsIt2} = xaf_xform_typed_binder_item(LhsIt, Eb, Flags),
                    {values, Rchg, Rhs2} = case (al_at(RhsNd, 0) =:= list) of
                        true -> xaf_xform_node(RhsNd, Eb, Flags);
                        false -> {values, nil, RhsNd}
                    end,
                    Chg = case Lchg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Rchg end,
                    Bi2 = case al_truthy(Chg) of
                        true ->
                            xaf_item_with_node(
                                Bi,
                                xaf_mk_list_node(
                                    [
                                        LhsIt2,
                                        case al_truthy(Rchg) of
                                            true -> xaf_item_with_node(RhsIt, Rhs2);
                                            false -> RhsIt
                                        end
                                    ],
                                    al_at(Bnd, 2)
                                )
                            );
                        false -> Bi
                    end,
                    xaf_xform_let_bnds(
                        al_cdr(Bitems),
                        EvalBound,
                        Nb,
                        SeqP,
                        Flags,
                        al_cons(Bi2, Acc),
                        case AnyChg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Chg end
                    );
                false -> xaf_xform_let_bnds(al_cdr(Bitems), EvalBound, CurBound, SeqP, Flags, al_cons(Bi, Acc), AnyChg)
            end
    end.

%% Transform clause expressions, skipping the literal key in `case` but visiting the test in `cond`.
% local
% -spec xaf_xform_clauses(boolean(), list(list()), map(), list(), list(list()), boolean()) -> any().
xaf_xform_clauses(KeepKey, Cls, Bound, Flags, Acc, AnyChg) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> {values, AnyChg, lists:reverse(Acc)};
        false ->
            Ci = al_car(Cls),
            Cnd = xaf_item_node(Ci),
            case ((al_at(Cnd, 0) =:= list) andalso ((not al_truthy(KeepKey)) orelse al_pairp(al_at(Cnd, 1)))) of
                true ->
                    Items = al_at(Cnd, 1),
                    {values, Chg, Body} = xaf_xform_items(
                        case al_truthy(KeepKey) of
                            true -> al_cdr(Items);
                            false -> Items
                        end,
                        Bound,
                        Flags
                    ),
                    Ci2 = case al_truthy(Chg) of
                        true ->
                            xaf_item_with_node(
                                Ci,
                                xaf_mk_list_node(
                                    case al_truthy(KeepKey) of
                                        true -> al_cons(al_car(Items), Body);
                                        false -> Body
                                    end,
                                    al_at(Cnd, 2)
                                )
                            );
                        false -> Ci
                    end,
                    xaf_xform_clauses(
                        KeepKey,
                        al_cdr(Cls),
                        Bound,
                        Flags,
                        al_cons(Ci2, Acc),
                        case AnyChg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg end
                    );
                false -> xaf_xform_clauses(KeepKey, al_cdr(Cls), Bound, Flags, al_cons(Ci, Acc), AnyChg)
            end
    end.

%% Mark rewrite targets found in a pattern as shadowed in its clause.
% local
% -spec xaf_bind_pat_specials_loop(any(), map(), xaf_strlist()) -> map().
xaf_bind_pat_specials_loop(PatNd, Bound, Names) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Bound;
        false ->
            Name = al_car(Names),
            xaf_bind_pat_specials_loop(
                PatNd,
                case al_truthy(xaf_mentions_sym(PatNd, Name)) of
                    true -> al_put(Bound, Name, true);
                    false -> Bound
                end,
                al_cdr(Names)
            )
    end.

%% Keep formatter-introduced special forms from capturing pattern variables (including record puns).
xaf_bind_pat_specials(PatNd, Bound) ->
    xaf_t18_bind_pat_pun_specials(
        PatNd,
        xaf_bind_pat_specials_loop(PatNd, Bound, ["t", "cond", "and", "or", "->>", "let*"])
    ).

%% Transform `match`/`recv-match` clause patterns (record/type/defaults), guards, and bodies with pattern variables bound.
xaf_xform_match_cls(Cls, Bound, Flags, Acc, AnyChg) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> {values, AnyChg, lists:reverse(Acc)};
        false ->
            Ci = al_car(Cls),
            Cnd = xaf_item_node(Ci),
            case ((al_at(Cnd, 0) =:= list) andalso
                al_pairp(al_at(Cnd, 1)) andalso
                al_pairp(al_cdr(al_at(Cnd, 1)))) of
                true ->
                    PatIt = al_car(al_at(Cnd, 1)),
                    PatNd = xaf_item_node(PatIt),
                    B1 = xaf_bind_pat_specials(PatNd, Bound),
                    B2 = case al_truthy(al_at(Flags, 4)) of
                        true -> xaf_bind_pat_vars(PatNd, B1);
                        false -> B1
                    end,
                    Rest = al_cdr(al_at(Cnd, 1)),
                    {values, Pchg, PatNd2} = xaf_t18_xform_pat(PatNd, Bound, Flags),
                    PatIt2 = case al_truthy(Pchg) of
                        true -> xaf_item_with_node(PatIt, PatNd2);
                        false -> PatIt
                    end,
                    case ((xaf_sym_low(xaf_item_node(al_car(Rest))) =:= ":when") andalso
                        al_pairp(al_cdr(Rest)) andalso
                        al_pairp(al_cdr(al_cdr(Rest)))) of
                        true ->
                            {values, Chg1, G2} = xaf_xform_node(xaf_item_node(al_car(al_cdr(Rest))), B2, Flags),
                            {values, Chg2, Bd2} = xaf_xform_items(al_cdr(al_cdr(Rest)), B2, Flags),
                            Chg = case Pchg of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case Chg1 of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Chg2 end
                            end,
                            Ci2 = case al_truthy(Chg) of
                                true ->
                                    xaf_item_with_node(
                                        Ci,
                                        xaf_mk_list_node(
                                            [PatIt2 | [al_car(Rest) | al_cons(xaf_item_with_node(al_car(al_cdr(Rest)), G2), Bd2)]],
                                            al_at(Cnd, 2)
                                        )
                                    );
                                false -> Ci
                            end,
                            xaf_xform_match_cls(
                                al_cdr(Cls),
                                Bound,
                                Flags,
                                al_cons(Ci2, Acc),
                                case AnyChg of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> Chg end
                            );
                        false ->
                            {values, Chg0, Bd2_1} = xaf_xform_items(Rest, B2, Flags),
                            Chg_1 = case Pchg of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> Chg0 end,
                            Ci2_1 = case al_truthy(Chg_1) of
                                true -> xaf_item_with_node(Ci, xaf_mk_list_node(al_cons(PatIt2, Bd2_1), al_at(Cnd, 2)));
                                false -> Ci
                            end,
                            xaf_xform_match_cls(
                                al_cdr(Cls),
                                Bound,
                                Flags,
                                al_cons(Ci2_1, Acc),
                                case AnyChg of AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5; _ -> Chg_1 end
                            )
                    end;
                false -> xaf_xform_match_cls(al_cdr(Cls), Bound, Flags, al_cons(Ci, Acc), AnyChg)
            end
    end.

%% Orchestrate Tier 1 let-folding, iterative `let`/`let*` flattening, `->>` threading, and Tier 2 folding on let forms.
xaf_xform_let_form(Nd, Hn, Bound, Flags) ->
    Items = al_at(Nd, 1),
    BndsIt = al_car(al_cdr(Items)),
    BndsNd = xaf_item_node(BndsIt),
    Body = al_cdr(al_cdr(Items)),
    IsStar = (Hn =:= "let*"),
    case (not (al_at(BndsNd, 0) =:= list)) of
        true -> {values, nil, Nd};
        false ->
            {values, Lt1Chg, Lt1Nd} = case (al_truthy(al_at(Flags, 4)) andalso (not al_truthy(al_at(Flags, 5))) andalso (Hn =:= "let")) of
                true -> xaf_try_fold_let_t1(Nd, Bound, Flags);
                false -> {values, nil, Nd}
            end,
            case al_truthy(Lt1Chg) of
                true -> {values, true, Lt1Nd};
                false ->
                    {values, FlatChg, Fnd} = case (al_truthy(al_at(Flags, 0)) andalso
                        (not maps:is_key("let*", Bound)) andalso
                        ((Hn =:= "let") orelse (Hn =:= "let*"))) of
                        true -> xaf_flatten_let_loop(Nd, nil, nil, nil, Bound);
                        false -> {values, nil, Nd}
                    end,
                    Fitems = al_at(Fnd, 1),
                    Fhn = xaf_sym_low(xaf_item_node(al_car(Fitems))),
                    FbndsIt = al_car(al_cdr(Fitems)),
                    FbndsNd = xaf_item_node(FbndsIt),
                    Fbody = al_cdr(al_cdr(Fitems)),
                    Fstar = (Fhn =:= "let*"),
                    {values, Bchg, B2, Nb} = xaf_xform_let_bnds(al_at(FbndsNd, 1), Bound, Bound, Fstar, Flags, nil, nil),
                    {values, Bdchg, Bd2} = xaf_xform_items(Fbody, Nb, Flags),
                    Any1 = case FlatChg of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case Bchg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Bdchg end
                    end,
                    Cur = case al_truthy(Any1) of
                        true ->
                            xaf_mk_list_node(
                                [al_car(Fitems) | al_cons(xaf_item_with_node(
                                    FbndsIt,
                                    case al_truthy(Bchg) of
                                        true -> xaf_mk_list_node(B2, al_at(FbndsNd, 2));
                                        false -> FbndsNd
                                    end
                                ), Bd2)],
                                al_at(Fnd, 2)
                            );
                        false -> Nd
                    end,
                    {values, Flat2, Fnd2} = case (al_truthy(Bdchg) andalso
                        al_truthy(al_at(Flags, 0)) andalso
                        (not maps:is_key("let*", Bound)) andalso
                        ((Fhn =:= "let") orelse (Fhn =:= "let*"))) of
                        true -> xaf_flatten_let_loop(Cur, nil, nil, nil, Bound);
                        false -> {values, nil, Cur}
                    end,
                    Any2 = case Any1 of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> Flat2 end,
                    C2items = al_at(Fnd2, 1),
                    C2hn = xaf_sym_low(xaf_item_node(al_car(C2items))),
                    C2bnds = xaf_item_node(al_car(al_cdr(C2items))),
                    C2body = al_cdr(al_cdr(C2items)),
                    {values, ResChg, ResNd} = case (al_truthy(al_at(Flags, 1)) andalso
                        (C2hn =:= "let*") andalso
                        (is_list(C2body) andalso C2body =/= []) andalso
                        al_null(al_cdr(C2body)) andalso
                        (al_at(C2bnds, 0) =:= list)) of
                        true ->
                            {values, Tchg, Tnd} = xaf_try_thread_letstar(
                                al_car(C2items),
                                al_car(al_cdr(C2items)),
                                al_car(C2body),
                                al_at(Fnd2, 2),
                                Bound
                            ),
                            case al_truthy(Tchg) of
                                true -> {values, true, Tnd};
                                false -> {values, Any2, Fnd2}
                            end;
                        false -> {values, Any2, Fnd2}
                    end,
                    case (al_truthy(al_at(Flags, 4)) andalso (not al_truthy(al_at(Flags, 5)))) of
                        true ->
                            {values, M2chg, M2nd} = xaf_try_fold_t2(ResNd, Bound, nil),
                            case al_truthy(M2chg) of
                                true -> {values, true, M2nd};
                                false -> {values, ResChg, ResNd}
                            end;
                        false -> {values, ResChg, ResNd}
                    end
            end
    end.

%% Orchestrate then-guard `and` folding, else-if `cond` flattening, and Tier 1/Tier 2 folding on `if` forms.
xaf_xform_if_form(Nd, Bound, Flags) ->
    Items = al_at(Nd, 1),
    {values, Achg, A2} = xaf_xform_items(al_cdr(Items), Bound, Flags),
    Cur = case al_truthy(Achg) of
        true -> xaf_mk_list_node(al_cons(al_car(Items), A2), al_at(Nd, 2));
        false -> Nd
    end,
    {values, Gchg, Gnd} = case al_truthy(al_at(Flags, 3)) of
        true -> xaf_try_then_guard(Cur, Bound);
        false -> {values, nil, Cur}
    end,
    Cur2 = case al_truthy(Gchg) of
        true -> Gnd;
        false -> Cur
    end,
    {values, Cchg, Cnd} = case al_truthy(al_at(Flags, 2)) of
        true -> xaf_try_elseif_to_cond(Cur2, Bound);
        false -> {values, nil, Cur2}
    end,
    Cur3 = case al_truthy(Cchg) of
        true -> Cnd;
        false -> Cur2
    end,
    Any1 = case Achg of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case Gchg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Cchg end
    end,
    case ((not al_truthy(al_at(Flags, 4))) orelse al_truthy(al_at(Flags, 5))) of
        true -> {values, Any1, Cur3};
        false ->
            {values, T1chg, T1nd} = case (xaf_list_head_low(Cur3) =:= "if") of
                true -> xaf_try_fold_if_t1(Cur3, Bound);
                false -> {values, nil, Cur3}
            end,
            case al_truthy(T1chg) of
                true -> {values, true, T1nd};
                false ->
                    {values, T2chg, T2nd} = xaf_try_fold_t2(Cur3, Bound, nil),
                    case al_truthy(T2chg) of
                        true -> {values, true, T2nd};
                        false -> {values, Any1, Cur3}
                    end
            end
    end.

%% Partition optional `-> RetType` and `!cap` annotations from a function definition's body items.
xaf_skip_defun_header(Rest) ->
    H1 = case ((is_list(Rest) andalso Rest =/= []) andalso
        (xaf_sym_low(xaf_item_node(al_car(Rest))) =:= "->") andalso
        al_pairp(al_cdr(Rest)) andalso
        al_pairp(al_cdr(al_cdr(Rest)))) of
        true -> [al_car(Rest), al_car(al_cdr(Rest))];
        false -> nil
    end,
    R1 = case (H1 =:= nil orelse H1 =:= []) of
        true -> Rest;
        false -> al_cdr(al_cdr(Rest))
    end,
    C0 = case ((is_list(R1) andalso R1 =/= []) andalso al_pairp(al_cdr(R1))) of
        true -> xaf_item_node(al_car(R1));
        false -> nil
    end,
    IsCap = case (not (C0 =:= nil orelse C0 =:= [])) of
        true ->
            case case al_truthy(xaf_is_sym_node(C0)) of
                true ->
                    ((al_len(al_at(C0, 2)) > 0) andalso (al_at(al_at(C0, 2), 0) =:= 33));
                false -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (al_at(C0, 0) =:= list) of
                        true ->
                            case al_pairp(al_at(C0, 1)) of
                                true ->
                                    begin
                                        S = xaf_sym_low(xaf_item_node(al_car(al_at(C0, 1)))),
                                        ((not (S =:= nil orelse S =:= [])) andalso (al_len(S) > 0) andalso (al_at(S, 0) =:= 33))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
            end;
        false -> nil
    end,
    case al_truthy(IsCap) of
        true -> {values, xaf_append(H1, [al_car(R1)]), al_cdr(R1)};
        false -> {values, H1, R1}
    end.

%% Partition an optional `-> RetType` return-type annotation from a `lambda` body list.
xaf_skip_lambda_header(Rest) ->
    case ((is_list(Rest) andalso Rest =/= []) andalso
        (xaf_sym_low(xaf_item_node(al_car(Rest))) =:= "->") andalso
        al_pairp(al_cdr(Rest)) andalso
        al_pairp(al_cdr(al_cdr(Rest)))) of
        true -> {values, [al_car(Rest), al_car(al_cdr(Rest))], al_cdr(al_cdr(Rest))};
        false -> {values, nil, Rest}
    end.

%% Separate leading `requires`/`ensures`/`decreases`/`invariant` contracts so formatting does not rewrite them.
xaf_skip_defun_contracts(Rest, Acc) ->
    case ((is_list(Rest) andalso Rest =/= []) andalso al_pairp(al_cdr(Rest))) of
        true ->
            Hn = xaf_list_head_low(xaf_item_node(al_car(Rest))),
            case ((Hn =:= "requires") orelse
                (Hn =:= "ensures") orelse
                (Hn =:= "decreases") orelse
                (Hn =:= "invariant")) of
                true -> xaf_skip_defun_contracts(al_cdr(Rest), al_cons(al_car(Rest), Acc));
                false -> {values, lists:reverse(Acc), Rest}
            end;
        false -> {values, lists:reverse(Acc), Rest}
    end.

%% Transform parameter and return type annotations inside a bodyless trait method declaration.
% local
xaf_xform_trait_method_decl(Nd, Bound, Flags) ->
    Xs = al_at(Nd, 1),
    case (al_null(al_cdr(Xs)) orelse (not (al_at(xaf_item_node(al_car(al_cdr(Xs))), 0) =:= list))) of
        true -> {values, nil, Nd};
        false ->
            {values, Pchg, Ps2} = xaf_xform_typed_binders_node(xaf_item_node(al_car(al_cdr(Xs))), Bound, Flags),
            {values, Hchg, Rest2} = xaf_xform_ret_hdr(al_cdr(al_cdr(Xs)), Bound, Flags),
            xaf_ret_list_if(
                case Pchg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Hchg end,
                [al_car(Xs) | al_cons(case al_truthy(Pchg) of
                    true -> xaf_item_with_node(al_car(al_cdr(Xs)), Ps2);
                    false -> al_car(al_cdr(Xs))
                end, Rest2)],
                al_at(Nd, 2),
                Nd
            )
    end.

%% Transform member definitions (`def`, `def-`, `defun`, `defun-local`) and bodyless `trait` method type
%% signatures while leaving `impl` non-def forms untouched.
% local
xaf_xform_trait_members(Items, IsTrait, Bound, Flags, Acc, AnyChg) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, AnyChg, lists:reverse(Acc)};
        false ->
            It = al_car(Items),
            Nd = xaf_item_node(It),
            Xs = case ((al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1))) of
                true -> al_at(Nd, 1);
                false -> nil
            end,
            Defp = case (not (Xs =:= nil orelse Xs =:= [])) of
                true ->
                    case al_truthy(xaf_defun_head_p(xaf_sym_low(xaf_item_node(al_car(Xs))))) of
                        true ->
                            case (xaf_list_len(Xs) >= 4) of
                                true ->
                                    xaf_param_spec_node_p(xaf_item_node(al_nth(2, Xs)));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case al_truthy(xaf_t15_assoc_entry_p(Nd)) of
                true -> xaf_xform_trait_members(al_cdr(Items), IsTrait, Bound, Flags, al_cons(It, Acc), AnyChg);
                false -> case al_truthy(Defp) of
                    true -> {values, Chg, Nd2} = xaf_xform_node(Nd, Bound, Flags),
                    It2 = case al_truthy(Chg) of
                        true -> xaf_item_with_node(It, Nd2);
                        false -> It
                    end,
                    xaf_xform_trait_members(
                        al_cdr(Items),
                        IsTrait,
                        Bound,
                        Flags,
                        al_cons(It2, Acc),
                        case AnyChg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg end
                    );
                    false -> case (al_truthy(IsTrait) andalso (not (Xs =:= nil orelse Xs =:= []))) of
                        true -> {values, Chg_1, Nd2_1} = xaf_xform_trait_method_decl(Nd, Bound, Flags),
                        It2_1 = case al_truthy(Chg_1) of
                            true -> xaf_item_with_node(It, Nd2_1);
                            false -> It
                        end,
                        xaf_xform_trait_members(
                            al_cdr(Items),
                            IsTrait,
                            Bound,
                            Flags,
                            al_cons(It2_1, Acc),
                            case AnyChg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Chg_1 end
                        );
                        false -> xaf_xform_trait_members(al_cdr(Items), IsTrait, Bound, Flags, al_cons(It, Acc), AnyChg)
                    end
                end
            end
    end.

%% Declaration-level handler for `(trait (C a) [:super ...] ...)` and `(impl [<constraints>] (C T) ...)`:
%% never rewrite or fold the form itself, its header, or a bodyless method declaration; only descend into member bodies.
% local
xaf_xform_trait_impl_form(Nd, Hn, Items, Bound, Flags) ->
    {values, Hdr, Members} = xaf_split_trait_impl_hdr(Hn, al_cdr(Items)),
    H0 = xaf_item_node(al_car(Hdr)),
    B0 = case ((Hn =:= "trait") andalso
        (al_at(H0, 0) =:= list) andalso
        al_pairp(al_at(H0, 1)) andalso
        al_pairp(al_cdr(al_at(H0, 1)))) of
        true -> al_put(Bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(al_cdr(al_at(H0, 1)), al_map_get_or(Bound, "__xaf_fn_tparams__", #{})));
        false -> case ((Hn =:= "impl") andalso
            al_pairp(al_cdr(Hdr)) andalso
            (al_at(H0, 0) =:= list) andalso
            al_pairp(al_at(H0, 1))) of
            true -> al_put(Bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(al_at(H0, 1), al_map_get_or(Bound, "__xaf_fn_tparams__", #{})));
            false -> Bound
        end
    end,
    {values, Chg, Ms} = xaf_xform_trait_members(
        Members,
        (Hn =:= "trait"),
        B0,
        case al_truthy(xaf_t15_no_fold_trait_impl_p(Hn, Hdr, Members)) of
            true -> xaf_t15_flags_no_fold(Flags);
            false -> Flags
        end,
        nil,
        nil
    ),
    xaf_ret_list_if(
        case Chg of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                xaf_t18b_trait_hdr_change_p(Hdr, Bound)
        end,
        al_cons(al_car(Items), xaf_append(Hdr, Ms)),
        al_at(Nd, 2),
        Nd
    ).

%% Top-level CST node transformer; folds discovered templates in preorder before descending.
xaf_xform_node(Nd, Bound, Flags) ->
    case (al_truthy(al_at(Flags, 5)) andalso (al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1))) of
        true ->
            Head = xaf_item_node(al_car(al_at(Nd, 1))),
            Name = xaf_sym_low(Head),
            case ((Name =:= nil orelse Name =:= []) orelse
                al_truthy(xaf_disc_skip_form_p(Name, Bound)) orelse
                al_truthy(xaf_t2_bad_tmpl_head_p(Head))) of
                true -> xaf_xform_node_inner(Nd, Bound, Flags);
                false ->
                    {values, Folded, Result} = xaf_try_fold_t2(Nd, Bound, true),
                    case al_truthy(Folded) of
                        true -> {values, true, Result};
                        false -> xaf_xform_node_inner(Nd, Bound, Flags)
                    end
            end;
        false -> xaf_xform_node_inner(Nd, Bound, Flags)
    end.

%% Check whether a head symbol belongs to the skip-untouched special/declaration forms (fast first-byte dispatch).
% local
% -spec xaf_skip_head_p(string(), integer()) -> boolean().
xaf_skip_head_p(Hn, C0) ->
    case C0 of
        113 -> ((Hn =:= "quote") orelse (Hn =:= "quasiquote"));
        117 -> ((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing"));
        100 -> (Hn =:= "defmacro");
        95 -> (Hn =:= "__xa_vec_lit");
        101 -> ((Hn =:= "export") orelse (Hn =:= "extern-c") orelse (Hn =:= "export-c"));
        105 -> (Hn =:= "import");
        108 -> (Hn =:= "law");
        98 -> (Hn =:= "bidi-law");
        118 -> (Hn =:= "verify-theorem");
        _ -> nil
    end.

%% Transform a normal function-call list node, skipping head inspection and `xaf-finish-list-node` in standard mode.
% local
xaf_xform_call_default(Nd, Items, Bound, Flags) ->
    case ((not al_truthy(al_at(Flags, 4))) andalso
        (not (al_at(xaf_item_node(al_car(Items)), 0) =:= list))) of
        true ->
            {values, Chg, Xs2} = xaf_xform_items(al_cdr(Items), Bound, Flags),
            case al_truthy(Chg) of
                true -> {values, true, xaf_mk_list_node(al_cons(al_car(Items), Xs2), al_at(Nd, 2))};
                false -> {values, nil, Nd}
            end;
        false ->
            {values, Chg_1, Xs2_1} = xaf_xform_items(Items, Bound, Flags),
            xaf_finish_list_node(Chg_1, Xs2_1, al_at(Nd, 2), Nd, Bound, Flags)
    end.

%% Recognize a `def` or `lambda` parameter-list node: a parenthesized list, `nil`, or a bare rest symbol.
% local
xaf_param_spec_node_p(Nd) ->
    case (al_at(Nd, 0) =:= list) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xaf_is_sym_node(Nd)
    end.

%% Extend `bmap` with all parameter names from a list, empty `nil`, or bare rest-symbol parameter spec.
% local
xaf_bind_param_spec(Nd, Bmap) ->
    case (al_at(Nd, 0) =:= list) of
        true -> xaf_bind_params_map(al_at(Nd, 1), Bmap);
        false -> case al_truthy(xaf_is_sym_node(Nd)) of
            true -> S = al_at(Nd, 2),
            case (S =:= "nil") of
                true -> Bmap;
                false -> al_put(Bmap, S, true)
            end;
            false -> Bmap
        end
    end.

%% Transform a `def`/`def-`/`defun`/`defun-local` parameter types, return type, and body after binding tparams/params.
% local
xaf_xform_defun_form(Nd, Items, Bound, Flags) ->
    HdrNd = xaf_item_node(al_car(al_cdr(Items))),
    PIt = al_nth(2, Items),
    PNd = xaf_item_node(PIt),
    B1 = case ((al_at(HdrNd, 0) =:= list) andalso
        al_pairp(al_at(HdrNd, 1)) andalso
        al_pairp(al_cdr(al_at(HdrNd, 1)))) of
        true -> al_put(Bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(al_cdr(al_at(HdrNd, 1)), al_map_get_or(Bound, "__xaf_fn_tparams__", #{})));
        false -> Bound
    end,
    B2 = xaf_bind_param_spec(PNd, B1),
    {values, Wchg, HdrNd2} = xaf_t15_xform_where_hdr(HdrNd, Bound),
    {values, Pchg, PNd2} = xaf_xform_typed_binders_node(PNd, B1, Flags),
    {values, Hdr, Rest1} = xaf_skip_defun_header(al_cdr(al_cdr(al_cdr(Items)))),
    {values, Hchg, Hdr2} = xaf_xform_ret_hdr(Hdr, B1, Flags),
    {values, Ctrs, Body} = xaf_skip_defun_contracts(Rest1, nil),
    {values, Bchg, Body2} = xaf_xform_items(Body, B2, Flags),
    xaf_ret_list_if(
        case Wchg of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case Pchg of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        case Hchg of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> Bchg end
                end
        end,
        [al_car(Items) | [case al_truthy(Wchg) of
            true -> xaf_item_with_node(al_car(al_cdr(Items)), HdrNd2);
            false -> al_car(al_cdr(Items))
        end | al_cons(case al_truthy(Pchg) of
            true -> xaf_item_with_node(PIt, PNd2);
            false -> PIt
        end, xaf_append(xaf_tag_t12_ret_hdr(Hdr2, maps:get("__xaf_types__", B1, nil)), xaf_append(Ctrs, Body2)))]],
        al_at(Nd, 2),
        Nd
    ).

%% Transform a `(module name ...)` body with module-scoped macros, types, and optional fold context.
% local
xaf_xform_module_form(Nd, Items, Bound, Flags) ->
    Modn = xaf_sym_low(xaf_item_node(al_car(al_cdr(Items)))),
    Mmacs = xaf_collect_mod_macs(al_cdr(al_cdr(Items)), nil),
    Mtypes = maps:get("__xaf_mtypes__", Bound, nil),
    Mb00 = xaf_add_mac_names(nil, Mmacs, Bound),
    Mb0 = case ((not (Modn =:= nil orelse Modn =:= [])) andalso
        (not (Mtypes =:= nil orelse Mtypes =:= [])) andalso
        maps:is_key(Modn, Mtypes)) of
        true -> al_put(Mb00, "__xaf_types__", maps:get(Modn, Mtypes, nil));
        false -> Mb00
    end,
    case al_truthy(al_at(Flags, 4)) of
        true ->
            Mmods = maps:get("__xaf_mmods__", Bound, nil),
            Mexports = maps:get("__xaf_mexports__", Bound, nil),
            Ftd = maps:get("__xaf_file_topdefs__", Bound, nil),
            Mfctx = xaf_build_fold_ctx_init(al_cdr(al_cdr(Items)), true, Ftd),
            Maconf = xaf_collect_alias_conflicts(al_cdr(al_cdr(Items)), Mmods, #{}),
            Mb = al_put(Mb0, "__xaf_fold_ctx__", Mfctx),
            {values, Chg, B2} = xaf_xform_scope_items(al_cdr(al_cdr(Items)), Mb, Flags, Mmods, Mexports, Maconf, nil, nil),
            xaf_ret_list_if(Chg, [al_car(Items) | al_cons(al_car(al_cdr(Items)), B2)], al_at(Nd, 2), Nd);
        false ->
            {values, Chg_1, B2_1} = xaf_xform_decl_items(al_cdr(al_cdr(Items)), Mb0, Flags, nil, nil),
            xaf_ret_list_if(Chg_1, [al_car(Items) | al_cons(al_car(al_cdr(Items)), B2_1)], al_at(Nd, 2), Nd)
    end.

%% Transform a `(mv-let ...)` or `(bind ...)` form, formatting typed binders and extending bound for the body.
% local
xaf_xform_mvlet_form(Nd, Items, Bound, Flags) ->
    VIt = al_car(al_cdr(Items)),
    VNd = xaf_item_node(VIt),
    B2 = xaf_bind_params_map(al_at(VNd, 1), Bound),
    {values, Vchg, VNd2} = xaf_xform_typed_binders_node(VNd, Bound, Flags),
    {values, Chg1, P2} = xaf_xform_node(xaf_item_node(al_nth(2, Items)), Bound, Flags),
    {values, Chg2, Bd2} = xaf_xform_items(al_cdr(al_cdr(al_cdr(Items))), B2, Flags),
    xaf_finish_list_node(
        case Vchg of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case Chg1 of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Chg2 end
        end,
        [al_car(Items) | [case al_truthy(Vchg) of
            true -> xaf_item_with_node(VIt, VNd2);
            false -> VIt
        end | al_cons(case al_truthy(Chg1) of
            true -> xaf_item_with_node(al_nth(2, Items), P2);
            false -> al_nth(2, Items)
        end, Bd2)]],
        al_at(Nd, 2),
        Nd,
        Bound,
        Flags
    ).

%% Dispatch lexical-scope-aware AST transformations across all Alien special forms and function calls.
xaf_xform_node_inner(Nd, Bound, Flags) ->
    K = al_at(Nd, 0),
    case (not (K =:= list)) of
        true -> {values, nil, Nd};
        false -> Items = al_at(Nd, 1),
        case (Items =:= nil orelse Items =:= []) of
            true -> {values, nil, Nd};
            false ->
                Hn = xaf_sym_low(xaf_item_node(al_car(Items))),
                case ((Hn =:= nil orelse Hn =:= []) orelse (al_len(Hn) =:= 0)) of
                    true -> xaf_xform_call_default(Nd, Items, Bound, Flags);
                    false ->
                        C0 = al_at(Hn, 0),
                        case (al_truthy(xaf_skip_head_p(Hn, C0)) orelse
                            al_truthy(xaf_is_user_mac_p(Hn, Bound)) orelse
                            (al_truthy(al_at(Flags, 4)) andalso
                                ((Hn =:= "requires") orelse
                                    (Hn =:= "ensures") orelse
                                    (Hn =:= "decreases") orelse
                                    (Hn =:= "invariant") orelse
                                    al_truthy(xaf_is_t1_active_head_p(Hn, Bound))))) of
                            true -> {values, nil, Nd};
                            false ->
                                case C0 of
                                    100 -> case (al_truthy(xaf_defun_head_p(Hn)) andalso
                                        (xaf_list_len(Items) >= 4) andalso
                                        al_truthy(xaf_param_spec_node_p(xaf_item_node(al_nth(2, Items))))) of
                                        true -> xaf_xform_defun_form(Nd, Items, Bound, Flags);
                                        false -> case (Hn =:= "defstruct") of
                                            true -> case al_truthy(xaf_decl_shadowed_p(Hn, Bound)) of
                                                true -> {values, nil, Nd};
                                                false -> xaf_xform_struct_form(Nd, Items, Bound, Flags)
                                            end;
                                            false -> case (Hn =:= "data") of
                                                true -> case al_truthy(xaf_decl_shadowed_p(Hn, Bound)) of
                                                    true -> {values, nil, Nd};
                                                    false -> xaf_xform_data_form(Nd, Items, Bound, Flags)
                                                end;
                                                false -> xaf_xform_call_default(Nd, Items, Bound, Flags)
                                            end
                                        end
                                    end;
                                    110 -> case (Hn =:= "newtype") of
                                        true ->
                                            case al_truthy(xaf_decl_shadowed_p(Hn, Bound)) of
                                                true -> {values, nil, Nd};
                                                false -> xaf_t21a_xform_newtype(Nd, Items, Bound, Flags)
                                            end;
                                        false -> xaf_xform_call_default(Nd, Items, Bound, Flags)
                                    end;
                                    115 -> case (Hn =:= "struct") of
                                        true ->
                                            case al_truthy(xaf_decl_shadowed_p(Hn, Bound)) of
                                                true -> {values, nil, Nd};
                                                false -> xaf_xform_struct_form(Nd, Items, Bound, Flags)
                                            end;
                                        false -> xaf_xform_call_default(Nd, Items, Bound, Flags)
                                    end;
                                    109 -> case ((Hn =:= "module") andalso (xaf_list_len(Items) >= 3)) of
                                        true -> xaf_xform_module_form(Nd, Items, Bound, Flags);
                                        false -> case ((Hn =:= "mv-let") andalso
                                            (xaf_list_len(Items) >= 4) andalso
                                            (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
                                            true -> xaf_xform_mvlet_form(Nd, Items, Bound, Flags);
                                            false -> case ((Hn =:= "match") andalso (xaf_list_len(Items) >= 2)) of
                                                true -> {values, Chg1, S2} = xaf_xform_node(xaf_item_node(al_car(al_cdr(Items))), Bound, Flags),
                                                {values, Chg2, C2} = xaf_xform_match_cls(al_cdr(al_cdr(Items)), Bound, Flags, nil, nil),
                                                xaf_finish_list_node(
                                                    case Chg1 of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg2 end,
                                                    [al_car(Items) | al_cons(xaf_item_with_node(al_car(al_cdr(Items)), S2), C2)],
                                                    al_at(Nd, 2),
                                                    Nd,
                                                    Bound,
                                                    Flags
                                                );
                                                false -> xaf_xform_call_default(Nd, Items, Bound, Flags)
                                            end
                                        end
                                    end;
                                    108 -> case (((Hn =:= "let") orelse (Hn =:= "let*")) andalso (xaf_list_len(Items) >= 3)) of
                                        true -> xaf_xform_let_form(Nd, Hn, Bound, Flags);
                                        false -> case ((Hn =:= "lambda") andalso
                                            (xaf_list_len(Items) >= 3) andalso
                                            al_truthy(xaf_param_spec_node_p(xaf_item_node(al_car(al_cdr(Items)))))) of
                                            true -> PIt = al_car(al_cdr(Items)),
                                            PNd = xaf_item_node(PIt),
                                            B2 = xaf_bind_param_spec(PNd, Bound),
                                            {values, Pchg, PNd2} = xaf_xform_typed_binders_node(PNd, Bound, Flags),
                                            {values, Lhdr, Lbody} = xaf_skip_lambda_header(al_cdr(al_cdr(Items))),
                                            {values, Hchg, Lhdr2} = xaf_xform_ret_hdr(Lhdr, Bound, Flags),
                                            {values, Chg, Bd2} = xaf_xform_items(Lbody, B2, Flags),
                                            Any = case Pchg of
                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                _ ->
                                                    case Hchg of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> Chg end
                                            end,
                                            xaf_finish_list_node(
                                                Any,
                                                [al_car(Items) | al_cons(case al_truthy(Pchg) of
                                                    true -> xaf_item_with_node(PIt, PNd2);
                                                    false -> PIt
                                                end, xaf_append(
                                                    case al_truthy(Any) of
                                                        true -> xaf_tag_t12_ret_hdr(Lhdr2, maps:get("__xaf_types__", Bound, nil));
                                                        false -> Lhdr2
                                                    end,
                                                    Bd2
                                                ))],
                                                al_at(Nd, 2),
                                                Nd,
                                                Bound,
                                                Flags
                                            );
                                            false -> xaf_xform_call_default(Nd, Items, Bound, Flags)
                                        end
                                    end;
                                    112 -> case (Hn =:= "pack-dyn") of
                                        true -> xaf_t18b_xform_pack(Nd, Items, Bound, Flags);
                                        false -> case ((Hn =:= "par-let") andalso (xaf_list_len(Items) >= 3)) of
                                            true -> xaf_xform_let_form(Nd, Hn, Bound, Flags);
                                            false -> xaf_xform_call_default(Nd, Items, Bound, Flags)
                                        end
                                    end;
                                    98 -> case ((Hn =:= "bind") andalso
                                        (xaf_list_len(Items) >= 4) andalso
                                        (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
                                        true -> xaf_xform_mvlet_form(Nd, Items, Bound, Flags);
                                        false -> xaf_xform_call_default(Nd, Items, Bound, Flags)
                                    end;
                                    105 -> case (Hn =:= "if") of
                                        true -> xaf_xform_if_form(Nd, Bound, Flags);
                                        false -> case ((Hn =:= "if-some") orelse (Hn =:= "if-match")) of
                                            true -> xaf_t18_xform_form(Nd, Hn, Items, Bound, Flags);
                                            false -> case ((Hn =:= "impl") andalso al_null(maps:get(Hn, Bound, nil)) andalso (xaf_list_len(Items) >= 2)) of
                                                true -> xaf_xform_trait_impl_form(Nd, Hn, Items, Bound, Flags);
                                                false -> xaf_xform_call_default(Nd, Items, Bound, Flags)
                                            end
                                        end
                                    end;
                                    119 -> case ((Hn =:= "when-some") orelse (Hn =:= "when-match")) of
                                        true -> xaf_t18_xform_form(Nd, Hn, Items, Bound, Flags);
                                        false -> xaf_xform_call_default(Nd, Items, Bound, Flags)
                                    end;
                                    116 -> case ((Hn =:= "trait") andalso al_null(maps:get(Hn, Bound, nil)) andalso (xaf_list_len(Items) >= 2)) of
                                        true -> xaf_xform_trait_impl_form(Nd, Hn, Items, Bound, Flags);
                                        false -> xaf_xform_call_default(Nd, Items, Bound, Flags)
                                    end;
                                    99 -> case (Hn =:= "cond") of
                                        true -> {values, Chg_1, Cls2} = xaf_xform_clauses(nil, al_cdr(Items), Bound, Flags, nil, nil),
                                        xaf_finish_list_node(Chg_1, al_cons(al_car(Items), Cls2), al_at(Nd, 2), Nd, Bound, Flags);
                                        false -> case ((Hn =:= "case") andalso (xaf_list_len(Items) >= 2)) of
                                            true -> {values, Chg1_1, K2} = xaf_xform_node(xaf_item_node(al_car(al_cdr(Items))), Bound, Flags),
                                            {values, Chg2_1, C2_1} = xaf_xform_clauses(true, al_cdr(al_cdr(Items)), Bound, Flags, nil, nil),
                                            xaf_finish_list_node(
                                                case Chg1_1 of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> Chg2_1 end,
                                                [al_car(Items) | al_cons(xaf_item_with_node(al_car(al_cdr(Items)), K2), C2_1)],
                                                al_at(Nd, 2),
                                                Nd,
                                                Bound,
                                                Flags
                                            );
                                            false -> xaf_xform_call_default(Nd, Items, Bound, Flags)
                                        end
                                    end;
                                    114 -> case (Hn =:= "recv-match") of
                                        true ->
                                            {values, Chg_2, C2_2} = xaf_xform_match_cls(al_cdr(Items), Bound, Flags, nil, nil),
                                            xaf_finish_list_node(Chg_2, al_cons(al_car(Items), C2_2), al_at(Nd, 2), Nd, Bound, Flags);
                                        false -> xaf_xform_call_default(Nd, Items, Bound, Flags)
                                    end;
                                    45 -> case ((Hn =:= "->>") andalso al_pairp(al_cdr(Items))) of
                                        true ->
                                            {values, Chg1_2, Init2} = xaf_xform_node(xaf_item_node(al_car(al_cdr(Items))), Bound, Flags),
                                            {values, Chg2_2, Steps2} = xaf_xform_thread_steps(al_cdr(al_cdr(Items)), Bound, Flags, nil, nil),
                                            xaf_finish_list_node(
                                                case Chg1_2 of AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5; _ -> Chg2_2 end,
                                                [al_car(Items) | al_cons(case al_truthy(Chg1_2) of
                                                    true -> xaf_item_with_node(al_car(al_cdr(Items)), Init2);
                                                    false -> al_car(al_cdr(Items))
                                                end, Steps2)],
                                                al_at(Nd, 2),
                                                Nd,
                                                Bound,
                                                Flags
                                            );
                                        false -> xaf_xform_call_default(Nd, Items, Bound, Flags)
                                    end;
                                    AlCase_1 when AlCase_1 =:= 97; AlCase_1 =:= 111 -> case (al_truthy(al_at(Flags, 3)) andalso
                                        ((Hn =:= "and") orelse (Hn =:= "or")) andalso
                                        (not maps:is_key(Hn, Bound)) andalso
                                        al_pairp(al_cdr(Items))) of
                                        true ->
                                            {values, Achg, A2} = xaf_xform_items(al_cdr(Items), Bound, Flags),
                                            {values, Fchg, FlatA, Ftrail} = xaf_flatten_andor_items(A2, Hn, nil, nil, al_at(Nd, 2), nil),
                                            xaf_finish_list_node(
                                                case Achg of AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6; _ -> Fchg end,
                                                al_cons(al_car(Items), FlatA),
                                                Ftrail,
                                                Nd,
                                                Bound,
                                                Flags
                                            );
                                        false -> xaf_xform_call_default(Nd, Items, Bound, Flags)
                                    end;
                                    _ -> xaf_xform_call_default(Nd, Items, Bound, Flags)
                                end
                        end
                end
        end
    end.

%% Splice nested same-operator `(and ...)` or `(or ...)` children while preserving comments and skipping 0-arg forms.
xaf_flatten_andor_items(Items, Op, Acc, AccTrail, OrigTrail, Chg) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, Chg, lists:reverse(Acc), xaf_append(AccTrail, OrigTrail)};
        false ->
            It = al_car(Items),
            Nd = xaf_item_node(It),
            case ((xaf_list_head_low(Nd) =:= Op) andalso al_pairp(al_cdr(al_at(Nd, 1)))) of
                true ->
                    Cargs = al_cdr(al_at(Nd, 1)),
                    Lead = xaf_append(xaf_strip_blank_triv(xaf_item_triv(It), nil), xaf_item_extra_cmts(al_car(al_at(Nd, 1)))),
                    Eol = xaf_item_eol(It),
                    Cargs2 = case (Lead =:= nil orelse Lead =:= []) of
                        true -> Cargs;
                        false -> al_cons(xaf_prepend_triv_to_item(Lead, al_car(Cargs)), al_cdr(Cargs))
                    end,
                    Ctrail0 = xaf_strip_blank_triv(al_at(Nd, 2), nil),
                    Ctrail = case (al_len(Eol) > 0) of
                        true -> xaf_append(Ctrail0, [al_cons(cmt, Eol)]);
                        false -> Ctrail0
                    end,
                    Rem = al_cdr(Items),
                    case ((is_list(Rem) andalso Rem =/= []) andalso (not (Ctrail =:= nil orelse Ctrail =:= []))) of
                        true ->
                            xaf_flatten_andor_items(
                                al_cons(xaf_prepend_triv_to_item(Ctrail, al_car(Rem)), al_cdr(Rem)),
                                Op,
                                xaf_rev_append(Cargs2, Acc),
                                AccTrail,
                                OrigTrail,
                                true
                            );
                        false ->
                            xaf_flatten_andor_items(
                                Rem,
                                Op,
                                xaf_rev_append(Cargs2, Acc),
                                xaf_append(AccTrail, Ctrail),
                                OrigTrail,
                                true
                            )
                    end;
                false -> xaf_flatten_andor_items(al_cdr(Items), Op, al_cons(It, Acc), AccTrail, OrigTrail, Chg)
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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

