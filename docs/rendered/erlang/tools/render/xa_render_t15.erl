% [Alien pure view (erlang) | 347 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xar_t15_impl_params/1, xar_t15_param_impl_p/1, xar_t15_header_params/1, xar_t15_where/1, xar_t15_fn_hdr_tail_p/1, xar_t15_trait_params/1, xar_t15_impl_types/1, xar_t15_impl_trait/1, xar_t15_assoc_p/1, xar_t15_assocs/1, xar_t15_trait_p/1, xar_t15_impl_p/3, xar_t15_witness_raw/2, xar_t15_record_p/1, xar_t15_record_optional_p/1, xar_t15_record_field_type/1, xar_t15_record_info/3, xar_t15_record_field/2, xar_t15_type_in/6, xar_t15_render_record/6, xar_t15_call_formal_types/4, xar_t15_register_projections/3, xar_t15_projection_trait/2, xar_t15_render_projection/5, xar_t15_projection_param/1, xar_t15_pair_item_type/3, xar_t15_infer/2, xar_t15_register_record_return/3, xar_t15_prepare/2, xar_t15_nat_eq_map/2, xar_t15_nat_non_eq_where/1, xar_t15_nat_trait_form/3, xar_t15_nat_trait_assoc_names/1, xar_t15_nat_impl_assoc_binding/2, xar_t15_nat_impl_cons_vars/1, xar_t15_nat_impl_cons_where/1, xar_t15_nat_pattern_label/1, xar_t15_nat_zip_subst/3, xar_t15_nat_subst_ty/2, xar_t15_nat_find_impl_for/4, xar_t15_nat_quoted_kw/1, xar_t15_go_method_name/2, xar_t15_go_witness_name/4, xar_t15_go_proj_type/5, xar_t15_go_constraint_type/5, xar_t15_go_extra_proj_params/6, xar_t15_go_dict_params/8, xar_t15_go_defun_where/5, xar_t15_go_bind_dicts_env/2, xar_t15_go_render_trait/3, xar_t15_go_render_impl/3, xar_t15_go_witness_expr/4, xar_t15_go_render_typed_arg/4, xar_t15_nat_method_formal_tys/5, xar_t15_go_render_call/3, xar_t15_go_render_generic/3, xar_t15_go_record_param_atys/3, xar_t15_go_record_op_ty/4, xar_t15_go_render_map_read/4, xar_t15_go_render_ret_hook/4, xar_t15_go_let_inferred_ty/3, xar_t15_go_pair_field_access/4, xar_t15_erl_impl_fn_raw/4, xar_t15_erl_where_comment/3, xar_t15_erl_render_trait/5, xar_t15_erl_impl_renamed_members/3, xar_t15_erl_where_arity/1, xar_t15_erl_where_params/1, xar_t15_erl_collect_impl_funs/5, xar_t15_erl_render_impl/5, xar_t15_erl_witness_expr/3, xar_t15_erl_render_call/4, xar_t15_erl_render_generic/4, xar_t15_erl_record_safe_p/5, xar_t15_erl_record_tvar_used_p/2, xar_t15_cpp_render_trait/3, xar_t15_cpp_tparams_decl/7, xar_t15_cpp_impl_decl/3, xar_t15_cpp_collect_impl_decls/4, xar_t15_cpp_render_impl/3, xar_t15_cpp_render_call/3, xar_t15_cpp_generic_targs/4, xar_t15_sk_join_params/2, xar_t15_sk_merge_tpset/2, xar_t15_sk_bind_var_ty/5, xar_t15_sk_record_field_for/4, xar_t15_sw_record_get/4, xar_t15_sw_record_get_or/5, xar_t15_sw_render_projection/5, xar_t15_sw_render_trait/4, xar_t15_sw_render_impl/4, xar_t15_sw_prep_where/6, xar_t15_sw_render_call/3, xar_t15_sw_render_generic_call/3, xar_t15_kt_len_call_p/1, xar_t15_kt_record_get/4, xar_t15_kt_record_get_or/5, xar_t15_kt_render_projection/5, xar_t15_kt_render_trait/4, xar_t15_kt_render_impl/4, xar_t15_kt_prep_where/6, xar_t15_kt_render_call/3, xar_t15_kt_render_generic_call/3, xar_t15_pjtr_witness_name/6, xar_t15_pjtr_trait/4, xar_t15_pjtr_impl/4, xar_t15_pjtr_prepend_params/2, xar_t15_pjtr_defun_where/9, xar_t15_pjtr_witness_expr/4, xar_t15_pjtr_call/4, xar_t15_pjtr_generic/4, xar_t15_pjtr_seed_rust_stbl/2, xar_t15_pjtr_rust_where_fn_p/3, xar_t15_pjtr_seed_ts_stbl/2, xar_t15_pjtr_let_tys/5, xar_t15_pjtr_mvlet_tys/4, xar_t15_pjtr_lambda_tys/3, xar_t15_pjtr_render_carcdr/5, xar_t15_pjtr_render_get/4, xar_t15_pjtr_ts_accessors/3, xar_t15_pjtr_prelude/2]).

%% xa_render_t15.aln: surface grammar, structural record types and static witness selection.
%% Identify a reserved keyword without confusing it with a type or declaration name.
% local
% -spec xar_t15_keyword_p(any()) -> boolean().
xar_t15_keyword_p(X) ->
    case is_atom(X) of
        true ->
            case (not (X =:= nil orelse X =:= [])) of
                true ->
                    string_eq_at(al_str(X), 0, ":");
                false -> nil
            end;
        false -> nil
    end.

%% Recognize all four definition spellings, including private impl methods.
% local
% -spec xar_t15_def_head_p(any()) -> boolean().
xar_t15_def_head_p(X) ->
    case is_atom(X) of
        true ->
            begin
                S = xar_key_base(string:lowercase(al_str(X))),
                case xar_str_eq2(S, "def", "def-") of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xar_str_eq2(S, "defun", "defun-local")
                end
            end;
        false -> nil
    end.

%% Normalize bare impl parameters to one-element shorthand groups for unary-era render helpers.
xar_t15_impl_params(F) ->
    case al_truthy(xar_t15_param_impl_p(F)) of
        true ->
            xar_map_list(
                al_car(al_cdr(F)),
                fun(P) -> case (is_list(P) andalso P =/= []) of
                        true -> P;
                        false -> [P]
                    end end
            );
        false -> nil
    end.

%% Distinguish parameterized headers from ordinary definition and associated-type entries.
% -spec xar_t15_param_impl_p(any()) -> boolean().
xar_t15_param_impl_p(F) ->
    H = al_nth(2, F),
    case (is_list(H) andalso H =/= []) of
        true ->
            case al_truthy(xar_proper_list_p(H)) of
                true ->
                    (is_atom(al_car(H)) andalso
                        (not al_null(al_car(H))) andalso
                        (not al_truthy(xar_t15_keyword_p(al_car(H)))) andalso
                        (not al_truthy(xar_t15_def_head_p(al_car(H)))));
                false -> nil
            end;
        false -> nil
    end.

%% Stop header parameters at the first keyword, returning the separate constraint tail.
% local
xar_t15_split_where(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> {values, lists:reverse(Acc), nil};
        false -> case (al_car(Xs) =:= ':where') of
            true -> {values, lists:reverse(Acc), al_cdr(Xs)};
            false -> xar_t15_split_where(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Return just the old-style type parameter declarations in a function header.
xar_t15_header_params(Hdr) ->
    case (is_list(Hdr) andalso Hdr =/= []) of
        true ->
            {values, Ps, _Cs} = xar_t15_split_where(al_cdr(Hdr), nil),
            Ps;
        false -> nil
    end.

%% Return explicit constraints without treating their heads as type parameters.
xar_t15_where(Hdr) ->
    case (is_list(Hdr) andalso Hdr =/= []) of
        true ->
            {values, _Ps, Cs} = xar_t15_split_where(al_cdr(Hdr), nil),
            Cs;
        false -> nil
    end.

%% Check the whole header, including the optional, nonempty constraint tail.
% -spec xar_t15_fn_hdr_tail_p(any()) -> boolean().
xar_t15_fn_hdr_tail_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> (Xs =:= nil orelse Xs =:= []);
        false -> case (al_car(Xs) =:= ':where') of
            true -> case al_pairp(al_cdr(Xs)) of
                true ->
                    xar_all_p(
                        al_cdr(Xs),
                        fun(C) -> case (is_list(C) andalso C =/= []) of
                                true ->
                                    case al_truthy(xar_proper_list_p(C)) of
                                        true ->
                                            (is_atom(al_car(C)) andalso al_pairp(al_cdr(C)));
                                        false -> nil
                                    end;
                                false -> nil
                            end end
                    );
                false -> nil
            end;
            false -> case al_truthy(xar_t15_keyword_p(al_car(Xs))) of
                true -> nil;
                false -> case (is_atom(al_car(Xs)) orelse al_truthy(xar_tparam_constrained_p(al_car(Xs)))) of
                    true -> xar_t15_fn_hdr_tail_p(al_cdr(Xs));
                    false -> nil
                end
            end
        end
    end.

%% Keep native AST symbols in the declaration order used by the witness tuple.
xar_t15_trait_params(F) ->
    case al_pairp(al_car(al_cdr(F))) of
        true -> al_cdr(al_car(al_cdr(F)));
        false -> nil
    end.

%% Keep all target positions; the legacy unary accessor exposes only the first.
xar_t15_impl_types(F) ->
    al_cdr(case al_truthy(xar_t15_param_impl_p(F)) of
    true -> al_nth(2, F);
    false -> al_car(al_cdr(F))
end).

%% Find the trait name without throwing away the original casing.
xar_t15_impl_trait(F) ->
    al_car(case al_truthy(xar_t15_param_impl_p(F)) of
    true -> al_nth(2, F);
    false -> al_car(al_cdr(F))
end).

%% Recognize associated declarations and bindings independently of method headers.
% -spec xar_t15_assoc_p(any()) -> boolean().
xar_t15_assoc_p(X) ->
    ((is_list(X) andalso X =/= []) andalso
        (al_car(X) =:= ':type') andalso
        al_pairp(al_cdr(X)) andalso
        is_atom(al_car(al_cdr(X)))).

%% Extract associated entries in source order, preserving declaration bounds or impl types.
xar_t15_assocs(F) ->
    xar_filter(
        case ((al_car(F) =:= impl) andalso al_truthy(xar_t15_param_impl_p(F))) of
            true -> al_cdr(al_cdr(al_cdr(F)));
            false -> al_cdr(al_cdr(F))
        end,
        fun xar_t15_assoc_p/1
    ).

%% Select the T15 path while keeping unary traits without associated types on the old path.
% -spec xar_t15_trait_p(any()) -> boolean().
xar_t15_trait_p(F) ->
    case al_truthy(xar_trait_form_p(F)) of
        true ->
            (al_pairp(al_cdr(xar_t15_trait_params(F))) orelse al_pairp(xar_t15_assocs(F)));
        false -> nil
    end.

%% Identify impls which must never use the unary dispatcher or unary mangling.
% -spec xar_t15_impl_p(any(), any(), any()) -> boolean().
xar_t15_impl_p(F, Env, Stbl) ->
    case al_pairp(al_cdr(xar_t15_impl_types(F))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_pairp(xar_t15_assocs(F)) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case al_truthy(Stbl) of
                        true ->
                            xar_t15_trait_p(xar_trait_form_of(xar_resolve_trait_key_env(al_str(xar_t15_impl_trait(F)), Env, Stbl), Stbl));
                        false -> nil
                    end
            end
    end.

%% Label a constructor pattern by its head, not its local type variable names.
% local
% -spec xar_t15_pattern_label(any()) -> string().
xar_t15_pattern_label(Ty) ->
    xar_label_ident(
        string:lowercase(al_str(case (is_list(Ty) andalso Ty =/= []) of
            true -> al_car(Ty);
            false -> Ty
        end))
    ).

%% Build a stable witness stem from every impl target position.
% -spec xar_t15_witness_raw(any(), any()) -> string().
xar_t15_witness_raw(Trait, Patterns) ->
    (xar_label_ident(al_str(Trait)) ++ "_" ++ string_join(xar_map_list(Patterns, fun xar_t15_pattern_label/1), "_")).

%% Identify record type syntax before generic application handling or uniqueness erasure.
% -spec xar_t15_record_p(any()) -> boolean().
xar_t15_record_p(Ty) ->
    ((is_list(Ty) andalso Ty =/= []) andalso
        ((al_car(Ty) =:= record) orelse (al_car(Ty) =:= '!record') orelse (al_car(Ty) =:= '&record'))).

%% Distinguish an optional field from a required field whose value can be nil.
% -spec xar_t15_record_optional_p(any()) -> boolean().
xar_t15_record_optional_p(F) ->
    (al_car(al_cdr(F)) =:= ':opt').

%% Return the field's value type without interpreting an optional marker as a type.
xar_t15_record_field_type(F) ->
    case al_truthy(xar_t15_record_optional_p(F)) of
        true -> al_nth(2, F);
        false -> al_car(al_cdr(F))
    end.

%% Compare keyword labels bytewise for a stable field order independent of input order.
% local
% -spec xar_t15_key_less_p(string(), string(), integer()) -> boolean().
xar_t15_key_less_p(A, B, I) ->
    case (I >= al_len(A)) of
        true -> (I < al_len(B));
        false -> case (I >= al_len(B)) of
            true -> nil;
            false -> case (al_at(A, I) < al_at(B, I)) of
                true -> true;
                false -> case (al_at(A, I) > al_at(B, I)) of
                    true -> nil;
                    false -> xar_t15_key_less_p(A, B, al_wrap((I + 1)))
                end
            end
        end
    end.

%% Insert one field into canonical order, rejecting repeated runtime key labels.
% local
xar_t15_record_insert(F, Fields, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> xar_rev_append(Acc, [F]);
        false ->
            A = string:lowercase(al_str(al_car(F))),
            B = string:lowercase(al_str(caar(Fields))),
            case (A =:= B) of
                true -> error(("render: duplicate record key " ++ A));
                false -> case al_truthy(xar_t15_key_less_p(A, B, 0)) of
                    true -> xar_rev_append(Acc, al_cons(F, Fields));
                    false -> xar_t15_record_insert(F, al_cdr(Fields), al_cons(al_car(Fields), Acc))
                end
            end
    end.

%% Validate field shapes and split the optional row tail away from canonical field data.
% local
xar_t15_record_parts(Xs, Fields, Unique) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [Fields, nil, nil, Unique];
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> error("render: improper record type");
            false -> case (al_car(Xs) =:= '&open') of
                true -> case (al_null(al_cdr(Xs)) orelse
                    (al_pairp(al_cdr(Xs)) andalso is_atom(al_car(al_cdr(Xs))) andalso al_null(al_cdr(al_cdr(Xs))))) of
                    true -> [Fields, true, al_car(al_cdr(Xs)), Unique];
                    false -> error("render: &open must be the last record item, optionally followed by a row variable")
                end;
                false -> F = al_car(Xs),
                N = xar_proper_list_len(F),
                case ((is_list(F) andalso F =/= []) andalso
                    al_truthy(xar_t15_keyword_p(al_car(F))) andalso
                    (al_len(al_str(al_car(F))) > 1) andalso
                    al_truthy(case al_truthy(xar_t15_record_optional_p(F)) of
                        true -> (N =:= 3);
                        false -> (N =:= 2)
                    end)) of
                    true -> xar_t15_record_parts(al_cdr(Xs), xar_t15_record_insert(F, Fields, nil), Unique);
                    false -> error(("render: malformed record field " ++ format_sexp(F)))
                end
            end
        end
    end.

%% Resolve record aliases and return (sorted-fields open-p row-symbol unique-p).
xar_t15_record_info(Ty, Env, Stbl) ->
    Rt = case (al_truthy(Stbl) andalso is_atom(Ty)) of
        true -> xar_expand_ty_alias(Ty, Env, Stbl, 8);
        false -> Ty
    end,
    case al_truthy(xar_t15_record_p(Rt)) of
        true -> xar_t15_record_parts(al_cdr(Rt), nil, (al_car(Rt) =:= '!record'));
        false -> nil
    end.

%% Find a canonical field by its literal keyword label, or nil for a missing field.
xar_t15_record_field(Info, Key) ->
    xar_t15_record_field_loop(al_car(Info), string:lowercase(al_str(Key))).

%% Walk the canonical shape without sending labels through identifier sanitization.
% local
% -spec xar_t15_record_field_loop(any(), string()) -> any().
xar_t15_record_field_loop(Fs, Key) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> nil;
        false -> case (string:lowercase(al_str(caar(Fs))) =:= Key) of
            true -> al_car(Fs);
            false -> xar_t15_record_field_loop(al_cdr(Fs), Key)
        end
    end.

%% Render a field value with the same type printer used for normal parameters on its target.
% -spec xar_t15_type_in(any(), string(), any(), any(), any(), any()) -> string().
xar_t15_type_in(Ty, Lang, Kw, Env, Stbl, Tpset) ->
    case (Lang =:= "go") of
        true -> xar_go_render_type_tp(Ty, Kw, Env, Stbl, Tpset);
        false -> case (Lang =:= "cpp") of
            true -> xar_cpp_render_type_tp(Ty, Kw, Env, Stbl, Tpset);
            false -> case (Lang =:= "erl") of
                true -> xar_erl_render_type(Ty, Env, Stbl, Tpset);
                false -> case (Lang =:= "swift") of
                    true -> xar_sw_render_type_tp(Ty, Kw, Env, Stbl, Tpset);
                    false -> case (Lang =:= "kotlin") of
                        true -> xar_kt_render_type_tp(Ty, Kw, Env, Stbl, Tpset);
                        false -> xar_render_type_in(Ty, Lang, Kw, Env, Stbl)
                    end
                end
            end
        end
    end.

%% Keep embedded comment terminators, newlines and nested comments out of type comments.
% local
% -spec xar_t15_comment_safe(string()) -> string().
xar_t15_comment_safe(S) ->
    xar_cpp_sanitize_comment(xar_strip_blk_cmts(S), true).

%% Format one field with target-specific required/optional notation.
% local
% -spec xar_t15_record_field_text(any(), string(), any(), any(), any(), any()) -> string().
xar_t15_record_field_text(F, Lang, Kw, Env, Stbl, Tpset) ->
    Key = al_str(al_car(F)),
    Ty = xar_t15_record_field_type(F),
    Opt = xar_t15_record_optional_p(F),
    Rt = xar_t15_type_in(Ty, Lang, Kw, Env, Stbl, Tpset),
    case (Lang =:= "ts") of
        true -> (xar_escape_str(Key) ++ case al_truthy(Opt) of
    true -> "?: ";
    false -> ": "
end ++ Rt ++ case (al_truthy(Opt) andalso (not al_truthy(xar_ty_opt_p(Ty)))) of
    true -> " | null";
    false -> ""
end);
        false -> case (Lang =:= "py") of
            true -> case al_truthy(Opt) of
                true -> (xar_escape_str(Key) ++ "?: " ++ Rt);
                false -> (Key ++ " " ++ format_sexp(Ty))
            end;
            false -> case (Lang =:= "erl") of
                true -> (xar_erl_escape_atom_q(Key) ++ case al_truthy(Opt) of
    true -> " => ";
    false -> " := "
end ++ Rt);
                false -> (xar_t15_comment_safe(Key) ++ case al_truthy(Opt) of
    true -> "?: ";
    false -> case (Lang =:= "go") of
        true -> " ";
        false -> ": "
    end
end ++ xar_t15_comment_safe(Rt))
            end
        end
    end.

%% Project structural information while retaining the target's native heterogeneous map ABI.
% -spec xar_t15_render_record(any(), string(), any(), any(), any(), any()) -> string().
xar_t15_render_record(Ty, Lang, Kw, Env, Stbl, Tpset) ->
    Info = xar_t15_record_info(Ty, Env, Stbl),
    Open = al_car(al_cdr(Info)),
    Uq = al_nth(3, Info),
    case (Lang =:= "js") of
        true -> "Map<symbol, *>";
        false -> case (Lang =:= "compact") of
            true -> format_sexp(Ty);
            false -> case ((Lang =:= "ts") andalso al_truthy(Open)) of
                true -> (case al_truthy(Uq) of
    true -> "/** @unique */ ";
    false -> ""
end ++ "ReadonlyMap<unknown, unknown>");
                false -> Base = case (Lang =:= "go") of
                    true -> "map[any]any";
                    false -> case (Lang =:= "rust") of
                        true -> "HashMap<Val, Val>";
                        false -> case (Lang =:= "cpp") of
                            true -> "AlMap";
                            false -> case (Lang =:= "swift") of
                                true -> "[AnyHashable: Any]";
                                false -> "Map<Any, Any?>"
                            end
                        end
                    end
                end,
                Fs = xar_map_list(al_car(Info), fun(F) -> xar_t15_record_field_text(F, Lang, Kw, Env, Stbl, Tpset) end),
                S = string_join(
                    Fs,
                    case al_truthy(xar_str_eq2(Lang, "ts", "go")) of
                        true -> "; ";
                        false -> ", "
                    end
                ),
                case (Lang =:= "ts") of
                    true -> (case al_truthy(Uq) of
    true -> "/** @unique */ ";
    false -> ""
end ++ "AlRecord<{ " ++ S ++ " }>");
                    false -> case (Lang =:= "erl") of
                        true -> ("#{" ++ S ++ case al_truthy(Open) of
    true ->
        case al_truthy(Fs) of
            true -> ", _ => term()";
            false -> "_ => term()"
        end;
    false -> ""
end ++ "}");
                        false -> case (Lang =:= "py") of
                            true -> ("Annotated[dict[" ++ case al_truthy(Open) of
    true -> "Any";
    false -> "_AlSym"
end ++ ", Any], " ++ xar_escape_str(
    ("record " ++ S ++ case al_truthy(Open) of
        true -> " open";
        false -> ""
    end ++ case al_truthy(Uq) of
        true -> " @unique";
        false -> ""
    end)
) ++ "]");
                            false -> (Base ++ " /* record {" ++ S ++ "}" ++ case al_truthy(Open) of
    true -> " open";
    false -> ""
end ++ case (al_truthy(Uq) andalso (Lang =:= "swift")) of
    true -> " inout";
    false -> ""
end ++ " */")
                        end
                    end
                end
            end
        end
    end.

%% Collect row variables only from record row positions, never field labels or field types.
% local
xar_t15_row_vars(Todo, Acc) ->
    case (not (is_list(Todo) andalso Todo =/= [])) of
        true -> Acc;
        false ->
            X = al_car(Todo),
            Rest = al_cdr(Todo),
            case al_truthy(xar_t15_record_p(X)) of
                true -> Info = xar_t15_record_parts(al_cdr(X), nil, (al_car(X) =:= '!record')),
                xar_t15_row_vars(
                    xar_rev_append(xar_map_list(al_car(Info), fun xar_t15_record_field_type/1), Rest),
                    case al_truthy(al_nth(2, Info)) of
                        true -> al_put(Acc, al_str(al_nth(2, Info)), true);
                        false -> Acc
                    end
                );
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xar_t15_row_vars(xar_push_list_rev(X, Rest), Acc);
                    false -> xar_t15_row_vars(Rest, Acc)
                end
            end
    end.

%% Detect a row variable used in a value type before erasing its target-side generic.
% local
xar_t15_row_value_use(Xs, Rows) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false ->
            X = al_car(Xs),
            Rest = al_cdr(Xs),
            case al_truthy(xar_t15_record_p(X)) of
                true -> Fs = al_car(xar_t15_record_info(X, nil, nil)),
                xar_t15_row_value_use(xar_rev_append(xar_map_list(Fs, fun xar_t15_record_field_type/1), Rest), Rows);
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xar_t15_row_value_use(xar_push_list_rev(X, Rest), Rows);
                    false -> case (is_atom(X) andalso maps:is_key(string:lowercase(al_str(X)), Rows)) of
                        true -> X;
                        false -> xar_t15_row_value_use(Rest, Rows)
                    end
                end
            end
    end.

%% Remove runtime-erased row variables without reordering type variables or constraints.
% local
xar_t15_erase_row_header(Hdr, TypedForms) ->
    case (not (is_list(Hdr) andalso Hdr =/= [])) of
        true -> Hdr;
        false ->
            Rows = xar_t15_row_vars(TypedForms, #{}),
            Ps = xar_filter(
                xar_t15_header_params(Hdr),
                fun(X) -> (not maps:is_key(xar_tparam_elt_name(X), Rows)) end
            ),
            Cs = xar_t15_where(Hdr),
            Bad = case al_pairp(maps:keys(Rows)) of
                true -> xar_t15_row_value_use(TypedForms, Rows);
                false -> nil
            end,
            case al_truthy(Bad) of
                true -> error(("render: row variable " ++ al_str(Bad) ++ " also occurs as a value type"));
                false -> case al_truthy(Cs) of
                    true -> al_cons(al_car(Hdr), xar_append_fast(Ps, al_cons(':where', Cs)));
                    false -> case al_truthy(Ps) of
                        true -> al_cons(al_car(Hdr), Ps);
                        false -> al_car(Hdr)
                    end
                end
            end
    end.

%% Extract a shallow application head for the inference and registry passes.
% local
% -spec xar_t15_head(any()) -> string().
xar_t15_head(X) ->
    case ((is_list(X) andalso X =/= []) andalso is_atom(al_car(X))) of
        true -> string:lowercase(al_str(al_car(X)));
        false -> ""
    end.

%% Attach the lexical module to a local declaration key without double-qualifying imports.
% local
% -spec xar_t15_key(string(), any()) -> string().
xar_t15_key(Scope, X) ->
    Raw = string:lowercase(al_str(X)),
    case ((Scope =:= "") orelse al_truthy(xar_key_mod(Raw))) of
        true -> Raw;
        false -> (Scope ++ "/" ++ Raw)
    end.

%% Resolve the canonical declaration key through a scope's import aliases and unqualified imports.
% local
% -spec xar_t15_import_key(any(), string(), any(), string(), any()) -> string().
xar_t15_import_key(Rg, Ns, X, Scope, Ctx) ->
    Raw = string:lowercase(al_str(X)),
    Home = xar_key_mod(Raw),
    Local = xar_t15_key(Scope, X),
    Member = xar_key_base(Raw),
    case al_truthy(Home) of
        true -> (al_map_get_or(Ctx, ("__al_" ++ Home), Home) ++ "/" ++ Member);
        false -> case maps:is_key((Ns ++ Local), Rg) of
            true -> Local;
            false -> From = maps:get(("__uq_" ++ Raw), Ctx, nil),
            case (al_truthy(From) andalso maps:is_key((Ns ++ From ++ "/" ++ Raw), Rg)) of
                true -> (From ++ "/" ++ Raw);
                false -> Raw
            end
        end
    end.

%% Look up a declaration in the current scope through one common import-resolution rule.
% local
% -spec xar_t15_find(any(), string(), any(), string(), any()) -> any().
xar_t15_find(Rg, Ns, X, Scope, Ctx) ->
    maps:get((Ns ++ xar_t15_import_key(Rg, Ns, X, Scope, Ctx)), Rg, nil).

%% Read annotated parameter types without dropping untyped entries and their argument positions.
% local
xar_t15_formal_types(Ps) ->
    xar_map_list(
        xar_strip_rest_marker(Ps, nil),
        fun(P) -> {values, _Nm, _Ht, Ty} = xar_split_typed_item(P),
            Ty end
    ).

%% Read return annotations even on bodyless method forms.
% local
xar_t15_return(Xs) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso (al_car(Xs) =:= '->') andalso al_pairp(al_cdr(Xs))) of
        true -> al_car(al_cdr(Xs));
        false -> nil
    end.

%% Find a declaration header by method's unqualified source name.
% local
% -spec xar_t15_method_decl(any(), string()) -> any().
xar_t15_method_decl(Ds, Method) ->
    case (not (is_list(Ds) andalso Ds =/= [])) of
        true -> nil;
        false -> case (xar_t15_bind_key(caar(Ds)) =:= Method) of
            true -> al_car(Ds);
            false -> xar_t15_method_decl(al_cdr(Ds), Method)
        end
    end.

%% Instantiate call parameter types for target-specific argument adaptation (pairs, optionals, records).
xar_t15_call_formal_types(Info, Method, Env, Stbl) ->
    Key = xar_resolve_trait_key_env(al_str(al_car(Info)), Env, Stbl),
    Tf = xar_trait_form_of(Key, Stbl),
    D = xar_t15_method_decl(xar_trait_methods(Tf), xar_key_base(xar_t15_bind_key(Method))),
    Vars = xar_t15_zip_bindings(xar_t15_trait_params(Tf), al_nth(2, Info), #{}),
    case al_truthy(D) of
        true -> xar_map_list(xar_t15_formal_types(al_car(al_cdr(D))), fun(Ty) -> xar_t15_subst(Ty, Vars) end);
        false -> nil
    end.

%% Find a declaration's trait methods and the owner of each associated type for late resolution.
% local
% -spec xar_t15_index_trait(any(), string(), any()) -> any().
xar_t15_index_trait(F, Scope, Rg) ->
    {values, Raw, _Tp} = xar_trait_hdr(F),
    Key = xar_t15_key(Scope, Raw),
    _Th1 = F,
    _Th2 = al_put(Rg, ("trait/" ++ Key), _Th1),
    _Th3 = xar_t15_index_methods(xar_trait_methods(F), Key, Scope, _Th2),
    xar_t15_index_assocs(xar_t15_assocs(F), Key, Scope, _Th3).

%% Key trait methods separately from ordinary call sites.
% local
% -spec xar_t15_index_methods(any(), string(), string(), any()) -> any().
xar_t15_index_methods(Ds, Key, Scope, Rg) ->
    case (not (is_list(Ds) andalso Ds =/= [])) of
        true -> Rg;
        false ->
            D = al_car(Ds),
            xar_t15_index_methods(
                al_cdr(Ds),
                Key,
                Scope,
                al_put(Rg, ("method/" ++ xar_t15_key(Scope, al_car(D))), [Key, D])
            )
    end.

%% Key associated types in the same lexical scope as their declaring trait.
% local
% -spec xar_t15_index_assocs(any(), string(), string(), any()) -> any().
xar_t15_index_assocs(Ds, Key, Scope, Rg) ->
    case (not (is_list(Ds) andalso Ds =/= [])) of
        true -> Rg;
        false ->
            xar_t15_index_assocs(
                al_cdr(Ds),
                Key,
                Scope,
                al_put(Rg, ("assoc/" ++ xar_t15_key(Scope, al_car(al_cdr(al_car(Ds))))), Key)
            )
    end.

%% Index constructor parameter types so nested calls can use the enclosing field's expected type.
% local
% -spec xar_t15_index_ctor(any(), any(), string(), any()) -> any().
xar_t15_index_ctor(Hdr, Fs, Scope, Rg) ->
    Nm = case (is_list(Hdr) andalso Hdr =/= []) of
        true -> al_car(Hdr);
        false -> Hdr
    end,
    Sig = [Hdr, xar_t15_formal_types(Fs), Hdr],
    Key = xar_t15_key(Scope, Nm),
    Mk = xar_t15_key(Scope, ("make-" ++ al_str(Nm))),
    al_put(al_put(Rg, ("sig/" ++ Key), Sig), ("sig/" ++ Mk), Sig).

%% Record each ADT constructor with the owner type's annotated result.
% local
% -spec xar_t15_index_variants(any(), any(), string(), any()) -> any().
xar_t15_index_variants(Xs, Hdr, Scope, Rg) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Rg;
        false ->
            V = al_car(Xs),
            Nm = case (is_list(V) andalso V =/= []) of
                true -> al_car(V);
                false -> V
            end,
            Sig = [
                Hdr,
                case (is_list(V) andalso V =/= []) of
                    true -> xar_t15_formal_types(al_cdr(V));
                    false -> nil
                end,
                Hdr
            ],
            xar_t15_index_variants(al_cdr(Xs), Hdr, Scope, al_put(Rg, ("sig/" ++ xar_t15_key(Scope, Nm)), Sig))
    end.

%% Index one scope before rewriting expressions, so forward references resolve identically.
% local
% -spec xar_t15_index(any(), string(), any()) -> any().
xar_t15_index(Forms, Scope, Rg) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Rg;
        false ->
            F = al_car(Forms),
            H = xar_t15_head(F),
            Rg1 = case ((H =:= "module") andalso is_atom(al_car(al_cdr(F)))) of
                true -> xar_t15_index(al_cdr(al_cdr(F)), xar_t15_key(Scope, al_car(al_cdr(F))), Rg);
                false -> case al_truthy(xar_trait_form_p(F)) of
                    true -> xar_t15_index_trait(F, Scope, Rg);
                    false -> case al_truthy(xar_impl_form_p(F)) of
                        true -> Rg;
                        false -> case ((is_list(F) andalso F =/= []) andalso
                            al_truthy(xar_t15_def_head_p(al_car(F))) andalso
                            al_pairp(al_cdr(al_cdr(F))) andalso
                            al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
                            true -> Hdr = al_car(al_cdr(F)),
                            Nm = case (is_list(Hdr) andalso Hdr =/= []) of
                                true -> al_car(Hdr);
                                false -> Hdr
                            end,
                            al_put(Rg, ("sig/" ++ xar_t15_key(Scope, Nm)), [Hdr, xar_t15_formal_types(al_nth(2, F)), xar_t15_return(al_cdr(al_cdr(al_cdr(F))))]);
                            false -> case ((H =:= "type") andalso is_atom(al_car(al_cdr(F))) andalso al_pairp(al_cdr(al_cdr(F)))) of
                                true -> al_put(Rg, ("alias/" ++ xar_t15_key(Scope, al_car(al_cdr(F)))), al_nth(2, F));
                                false -> case (al_truthy(xar_str_eq2(H, "struct", "defstruct")) andalso al_pairp(al_cdr(F))) of
                                    true -> xar_t15_index_ctor(al_car(al_cdr(F)), al_cdr(al_cdr(F)), Scope, Rg);
                                    false -> case (al_truthy(xar_str_eq2(H, "data", "deftype")) andalso al_pairp(al_cdr(F))) of
                                        true -> xar_t15_index_variants(al_cdr(al_cdr(F)), al_car(al_cdr(F)), Scope, Rg);
                                        false -> Rg
                                    end
                                end
                            end
                        end
                    end
                end
            end,
            xar_t15_index(al_cdr(Forms), Scope, Rg1)
    end.

%% Build the ordinary stbl projection-owner entry during the renderer's trait prescan.
% -spec xar_t15_register_projections(any(), string(), any()) -> any().
xar_t15_register_projections(F, Key, Stbl) ->
    xar_t15_register_projections_loop(xar_t15_assocs(F), al_sym(Key), Stbl).

%% Preserve raw owner names in the lookup consumed by target type printers.
% local
xar_t15_register_projections_loop(As, Owner, Stbl) ->
    case (not (is_list(As) andalso As =/= [])) of
        true -> Stbl;
        false ->
            xar_t15_register_projections_loop(
                al_cdr(As),
                Owner,
                begin
                    Name = xar_t15_bind_key(al_car(al_cdr(al_car(As)))),
                    Home = xar_key_mod(al_str(Owner)),
                    Table = al_put(Stbl, ("__t15_assoc_" ++ Name), Owner),
                    case al_truthy(Home) of
                        true -> al_put(Table, ("__t15_assoc_" ++ Home ++ "/" ++ Name), Owner);
                        false -> Table
                    end
                end
            )
    end.

%% Identify a projection in a type, leaving ordinary generic constructors alone.
xar_t15_projection_trait(Ty, Stbl) ->
    case (al_truthy(Stbl) andalso (is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty))) of
        true -> maps:get(("__t15_assoc_" ++ string:lowercase(al_str(al_car(Ty)))), Stbl, nil);
        false -> nil
    end.

%% Spell projected types natively for Rust, as the in-scope trait assoc parameter when bound, else synthetic `ElemC`.
% -spec xar_t15_render_projection(any(), string(), any(), any(), any()) -> string().
xar_t15_render_projection(Ty, Lang, Kw, Env, Stbl) ->
    Owner = xar_t15_projection_trait(Ty, Stbl),
    Tpset = xar_eff_tpset(nil, Stbl),
    Bound = case (Tpset =:= nil orelse Tpset =:= []) of
        true -> nil;
        false -> maps:get(string:lowercase(al_str(al_car(Ty))), Tpset, nil)
    end,
    case ((Lang =:= "rust") andalso al_pairp(al_cdr(Ty))) of
        true -> Params = xar_render_type_list_in(al_cdr(Ty), Lang, Kw, Env, Stbl, nil),
        Name = xar_trait_pascal_in(al_str(Owner), Env, Stbl, Kw, Lang),
        Suffix = case al_pairp(al_cdr(Params)) of
            true -> ("<" ++ string_join(al_cdr(Params), ", ") ++ ">");
            false -> ""
        end,
        ("<" ++ al_car(Params) ++ " as " ++ Name ++ Suffix ++ ">::" ++ xar_pascal_ident(al_str(al_car(Ty)), Kw));
        false -> case (not (Bound =:= nil orelse Bound =:= [])) of
            true -> Bound;
            false -> xar_t15_projection_param(Ty)
        end
    end.

%% Name an unresolved abstract projection without confusing it with an application constructor.
% -spec xar_t15_projection_param(any()) -> string().
xar_t15_projection_param(Ty) ->
    bytes_concat(xar_map_list(Ty, fun(P) -> xar_pascal_ident(xar_ty_expr_label(P), #{}) end)).

%% Infer a declared field after a literal-key read, retaining the distinction between absence and nil.
% local
% -spec xar_t15_infer_field(any(), string(), any()) -> any().
xar_t15_infer_field(X, H, Stbl) ->
    Raw = xar_t15_infer(al_car(al_cdr(X)), Stbl),
    Info = xar_t15_record_info(Raw, nil, Stbl),
    K = xar_t15_quoted_key(al_nth(2, X)),
    F = case (al_truthy(Info) andalso al_truthy(K)) of
        true -> xar_t15_record_field(Info, K);
        false -> nil
    end,
    case (not al_truthy(F)) of
        true -> nil;
        false ->
            Ty = xar_t15_record_field_type(F),
            case (al_truthy(xar_str_eq2(H, "get", "map-get")) andalso
                al_truthy(xar_t15_record_optional_p(F)) andalso
                (not al_truthy(xar_ty_opt_p(Ty)))) of
                true -> ['?', Ty];
                false -> Ty
            end
    end.

%% Read a native pair element type while preserving dynamic fallback for proper lists.
% -spec xar_t15_pair_item_type(any(), integer(), any()) -> any().
xar_t15_pair_item_type(Expr, I, Stbl) ->
    Ty = xar_infer_arg_ty(Expr, Stbl),
    case (xar_t15_head(Ty) =:= "pair") of
        true -> al_nth(al_wrap((I + 1)), Ty);
        false -> nil
    end.

%% Read native returns and record field types for backends that need typed map operations.
xar_t15_infer(X, Stbl) ->
    H = xar_t15_head(X),
    case (H =:= "__xar_t15_call") of
        true -> al_nth(5, al_car(al_cdr(X)));
        false -> case (al_truthy(xar_str_eq2(H, "get", "map-get")) orelse
            al_truthy(xar_str_eq2(H, "get-or", "map-get-or"))) of
            true -> xar_t15_infer_field(X, H, Stbl);
            false -> case (al_truthy(xar_str_eq2(H, "put", "map-put")) orelse al_truthy(xar_str_eq2(H, "del", "map-del"))) of
                true -> xar_t15_infer(al_car(al_cdr(X)), Stbl);
                false -> case ((is_list(X) andalso X =/= []) andalso is_atom(al_car(X))) of
                    true -> case xar_infer_arg_ty(X, Stbl) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(Stbl) of
                                true -> maps:get(("__t15_ret_" ++ H), Stbl, nil);
                                false -> nil
                            end
                    end;
                    false -> xar_infer_arg_ty(X, Stbl)
                end
            end
        end
    end.

%% Keep known record returns available to later nested field reads.
xar_t15_register_record_return(F, Rt, Stbl) ->
    case (al_truthy(Rt) andalso al_truthy(xar_t15_record_info(Rt, nil, Stbl))) of
        true ->
            {values, _Sym, Raw, _Tps} = xar_split_fn_hdr(al_car(al_cdr(F))),
            al_put(Stbl, ("__t15_ret_" ++ string:lowercase(Raw)), Rt);
        false -> Stbl
    end.

%% Extract a declared variable name from either a bare declaration or shorthand bounds.
% local
xar_t15_tp_sym(X) ->
    case (is_list(X) andalso X =/= []) of
        true -> al_car(X);
        false -> X
    end.

%% Keep bound lookup case-insensitive while preserving source AST on reconstruction.
% local
% -spec xar_t15_bind_key(any()) -> string().
xar_t15_bind_key(X) ->
    string:lowercase(al_str(X)).

%% Treat dynamic and unparameterized container types as evidence-free, not as bindings.
% local
% -spec xar_t15_imprecise_p(any()) -> boolean().
xar_t15_imprecise_p(X) ->
    case (X =:= nil orelse X =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case is_atom(X) of
                true ->
                    begin
                        N = xar_t15_bind_key(X),
                        case xar_str_eq2(N, "any", "val") of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case xar_str_eq2(N, "map", "vec") of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        case xar_str_eq2(N, "list", "pvec") of
                                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                            _ ->
                                                (N =:= "pair")
                                        end
                                end
                        end
                    end;
                false -> nil
            end
    end.

%% Canonicalize only interchangeable primitive spellings, never erase their Alien distinctions.
% local
% -spec xar_t15_prim_key(any()) -> string().
xar_t15_prim_key(X) ->
    N = xar_t15_bind_key(X),
    case (N =:= "fixnum") of
        true -> "i64";
        false -> case (N =:= "string") of
            true -> "str";
            false -> case (N =:= "float") of
                true -> "f64";
                false -> case (N =:= "boolean") of
                    true -> "bool";
                    false -> case (N =:= "symbol") of
                        true -> "sym";
                        false -> N
                    end
                end
            end
        end
    end.

%% Transform record fields while preserving the row tail as syntax.
% local
xar_t15_map_record_items(Xs, F) ->
    case ((not (is_list(Xs) andalso Xs =/= [])) orelse (al_car(Xs) =:= '&open')) of
        true -> Xs;
        false -> al_cons(F(al_car(Xs)), xar_t15_map_record_items(al_cdr(Xs), F))
    end.

%% Apply an instance substitution through nested type expressions without replacing constructors.
% local
xar_t15_subst(Ty, Bs) ->
    case is_atom(Ty) of
        true -> al_map_get_or(Bs, xar_t15_bind_key(Ty), Ty);
        false -> case al_truthy(xar_t15_quoted_p(Ty)) of
            true -> Ty;
            false -> case al_truthy(xar_t15_record_p(Ty)) of
                true -> al_cons(al_car(Ty), xar_t15_map_record_items(al_cdr(Ty), fun(X) -> xar_t15_subst(X, Bs) end));
                false -> case (is_list(Ty) andalso Ty =/= []) of
                    true -> al_cons(case is_atom(al_car(Ty)) of
    true -> al_car(Ty);
    false -> xar_t15_subst(al_car(Ty), Bs)
end, xar_map_list(al_cdr(Ty), fun(X_1) -> xar_t15_subst(X_1, Bs) end));
                    false -> Ty
                end
            end
        end
    end.

%% Associate equal projections with their declared equality target.
% local
xar_t15_equality(Ty, Cs) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> nil;
        false -> case ((caar(Cs) =:= '=') andalso (Ty =:= al_car(al_cdr(al_car(Cs))))) of
            true -> al_nth(2, al_car(Cs));
            false -> xar_t15_equality(Ty, al_cdr(Cs))
        end
    end.

%% Normalize aliases and explicit projection equalities before matching shapes.
% local
% -spec xar_t15_resolve_type(any(), any(), integer()) -> any().
xar_t15_resolve_type(Ty, St, Depth) ->
    case ((Ty =:= nil orelse Ty =:= []) orelse (Depth >= 16)) of
        true -> Ty;
        false ->
            Rg = maps:get("registry", St, nil),
            Sc = maps:get("scope", St, nil),
            Ctx = maps:get("imports", St, nil),
            Alias = case is_atom(Ty) of
                true -> xar_t15_find(Rg, "alias/", Ty, Sc, Ctx);
                false -> nil
            end,
            Eqty = case (is_list(Ty) andalso Ty =/= []) of
                true -> xar_t15_equality(Ty, maps:get("where", St, nil));
                false -> nil
            end,
            Projection = case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty))) of
                true -> xar_t15_find(Rg, "assoc/", al_car(Ty), Sc, Ctx);
                false -> nil
            end,
            case al_truthy(xar_t12_refine_p(Ty, maps:get("renderer-stbl", St, nil), Ctx)) of
                true -> xar_t15_resolve_type(xar_t12_refine_base(Ty), St, al_wrap((Depth + 1)));
                false -> case al_truthy(Eqty) of
                    true -> xar_t15_resolve_type(Eqty, St, al_wrap((Depth + 1)));
                    false -> case al_truthy(Alias) of
                        true -> xar_t15_resolve_type(Alias, St, al_wrap((Depth + 1)));
                        false -> case (al_truthy(Projection) andalso (not maps:is_key("match-impl", St))) of
                            true -> Fs = xar_t15_known_impls(Projection, St),
                            Hit = xar_t15_select_impl(Fs, al_cdr(Ty), St, nil),
                            Binding = case (is_list(Hit) andalso Hit =/= []) of
                                true -> xar_t15_find_binding(xar_t15_assocs(al_car(Hit)), al_car(Ty));
                                false -> nil
                            end,
                            case al_truthy(Binding) of
                                true -> xar_t15_resolve_type(xar_t15_subst(Binding, al_car(al_cdr(Hit))), St, al_wrap((Depth + 1)));
                                false -> Ty
                            end;
                            false -> case al_truthy(xar_t15_record_p(Ty)) of
                                true -> al_cons(al_car(Ty), xar_t15_map_record_items(
    al_cdr(Ty),
    fun(X) -> xar_t15_resolve_type(X, St, al_wrap((Depth + 1))) end
));
                                false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                                    (not (al_car(Ty) =:= quote)) andalso
                                    al_truthy(xar_proper_list_p(Ty))) of
                                    true -> al_cons(case is_atom(al_car(Ty)) of
    true -> al_car(Ty);
    false -> xar_t15_resolve_type(al_car(Ty), St, al_wrap((Depth + 1)))
end, xar_map_list(al_cdr(Ty), fun(X_1) -> xar_t15_resolve_type(X_1, St, al_wrap((Depth + 1))) end));
                                    false -> Ty
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Read an associated type's binding from a selected impl.
% local
xar_t15_find_binding(Xs, Name) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (xar_t15_bind_key(al_car(al_cdr(al_car(Xs)))) =:= xar_key_base(xar_t15_bind_key(Name))) of
            true -> al_nth(2, al_car(Xs));
            false -> xar_t15_find_binding(al_cdr(Xs), Name)
        end
    end.

%% True for a quoted singleton symbol type `'circle`: a literal that names no alias or type variable, even when it
%% case-folds to an alias name (matching it as a reference recursed through `(type Circle (record (:kind 'circle)))`).
% local
% -spec xar_t15_quoted_p(any()) -> boolean().
xar_t15_quoted_p(X) ->
    ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= quote)).

%% Match checked constructor trees; nil is mismatch and a map is successful bindings.
% local
xar_t15_match(P, Actual, Vars, Bs, St) ->
    A = xar_t15_resolve_type(Actual, St, 0),
    P_1 = case (is_atom(P) andalso (not maps:is_key(xar_t15_bind_key(P), Vars))) of
        true -> xar_t15_resolve_type(P, St, 0);
        false -> P
    end,
    case (Bs =:= nil orelse Bs =:= []) of
        true -> nil;
        false -> case (al_truthy(xar_t15_imprecise_p(A)) orelse (P_1 =:= nil orelse P_1 =:= [])) of
            true -> Bs;
            false -> case (al_truthy(xar_t15_quoted_p(P_1)) orelse al_truthy(xar_t15_quoted_p(A))) of
                true -> case (P_1 =:= A) of
                    true -> Bs;
                    false -> nil
                end;
                false -> case (is_atom(P_1) andalso maps:is_key(xar_t15_bind_key(P_1), Vars)) of
                    true -> K = xar_t15_bind_key(P_1),
                    Old = maps:get(K, Bs, nil),
                    case (Old =:= nil orelse Old =:= []) of
                        true -> al_put(Bs, K, A);
                        false -> xar_t15_match(Old, A, #{}, Bs, St)
                    end;
                    false -> case (is_atom(P_1) andalso is_atom(A)) of
                        true -> case (xar_t15_prim_key(P_1) =:= xar_t15_prim_key(A)) of
                            true -> Bs;
                            false -> nil
                        end;
                        false -> case (al_truthy(xar_t15_record_p(P_1)) andalso al_truthy(xar_t15_record_p(A))) of
                            true -> Pi = xar_t15_record_info(P_1, nil, nil),
                            Ai = xar_t15_record_info(A, nil, nil),
                            case ((al_car(al_cdr(Pi)) =:= al_car(al_cdr(Ai))) andalso (al_nth(3, Pi) =:= al_nth(3, Ai))) of
                                true -> xar_t15_match_record_fields(al_car(Pi), al_car(Ai), Vars, Bs, St);
                                false -> nil
                            end;
                            false -> case ((is_list(P_1) andalso P_1 =/= []) andalso
                                al_truthy(xar_t15_find(
                                    maps:get("registry", St, nil),
                                    "assoc/",
                                    al_car(P_1),
                                    maps:get("scope", St, nil),
                                    maps:get("imports", St, nil)
                                ))) of
                                true -> Bs;
                                false -> case ((is_list(P_1) andalso P_1 =/= []) andalso
                                    (is_list(A) andalso A =/= []) andalso
                                    (xar_t15_head(P_1) =:= xar_t15_head(A))) of
                                    true -> xar_t15_match_list(al_cdr(P_1), al_cdr(A), Vars, Bs, St);
                                    false -> case (P_1 =:= A) of
                                        true -> Bs;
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

%% Match record fields canonically while ignoring the erased row and ownership metadata.
% local
xar_t15_match_record_fields(Ps, As, Vars, Bs, St) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> nil;
        false -> case ((Ps =:= nil orelse Ps =:= []) andalso (As =:= nil orelse As =:= [])) of
            true -> Bs;
            false -> case ((is_list(Ps) andalso Ps =/= []) andalso
                (is_list(As) andalso As =/= []) andalso
                (xar_t15_bind_key(caar(Ps)) =:= xar_t15_bind_key(caar(As))) andalso
                (xar_t15_record_optional_p(al_car(Ps)) =:= xar_t15_record_optional_p(al_car(As)))) of
                true -> xar_t15_match_record_fields(
                    al_cdr(Ps),
                    al_cdr(As),
                    Vars,
                    xar_t15_match(
                        xar_t15_record_field_type(al_car(Ps)),
                        xar_t15_record_field_type(al_car(As)),
                        Vars,
                        Bs,
                        St
                    ),
                    St
                );
                false -> nil
            end
        end
    end.

%% Check constructor arity and propagate repeated variable bindings across arguments.
% local
xar_t15_match_list(Ps, As, Vars, Bs, St) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> nil;
        false -> case ((Ps =:= nil orelse Ps =:= []) andalso (As =:= nil orelse As =:= [])) of
            true -> Bs;
            false -> case ((is_list(Ps) andalso Ps =/= []) andalso (is_list(As) andalso As =/= [])) of
                true -> xar_t15_match_list(
                    al_cdr(Ps),
                    al_cdr(As),
                    Vars,
                    xar_t15_match(al_car(Ps), al_car(As), Vars, Bs, St),
                    St
                );
                false -> nil
            end
        end
    end.

%% Build the type variable set shared by checked matching and expected-type substitution.
% local
xar_t15_binding_set(Tps) ->
    xar_tparam_strs_to_set(xar_tparam_strs(Tps, nil), #{}).

%% Use the renderer's prescanned impl records so module imports and external impl sites agree.
% local
% -spec xar_t15_known_impls(string(), any()) -> any().
xar_t15_known_impls(Key, St) ->
    xar_map_list(
        xar_trait_impl_recs(Key, maps:get("renderer-stbl", St, nil)),
        fun(R) -> al_at(R, 0) end
    ).

%% Only one checked impl may be selected for a fully determined tuple.
% local
xar_t15_select_impl(Fs, Tuple, St, Hit) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> Hit;
        false ->
            F = al_car(Fs),
            Ps = xar_t15_impl_types(F),
            Vars = xar_t15_binding_set(xar_impl_cons(F)),
            Bs = xar_t15_match_list(Ps, Tuple, Vars, #{}, al_put(al_put(St, "where", nil), "match-impl", true)),
            case (not al_truthy(Bs)) of
                true -> xar_t15_select_impl(al_cdr(Fs), Tuple, St, Hit);
                false -> case al_truthy(Hit) of
                    true -> nil;
                    false -> xar_t15_select_impl(al_cdr(Fs), Tuple, St, [F, Bs])
                end
            end
    end.

%% Assign deterministic witness argument names to actual trait constraints, skipping equalities.
% local
% -spec xar_t15_scope_constraints(any(), integer(), any()) -> any().
xar_t15_scope_constraints(Xs, I, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (caar(Xs) =:= '=') of
            true -> xar_t15_scope_constraints(al_cdr(Xs), I, Acc);
            false -> xar_t15_scope_constraints(
                al_cdr(Xs),
                al_wrap((I + 1)),
                al_cons(al_cons(al_sym(("__xar_w" ++ al_str(I))), al_car(Xs)), Acc)
            )
        end
    end.

%% Find a unique scope witness by checking every known tuple position against the constraint.
% local
% -spec xar_t15_scope_match(any(), string(), any(), any(), any()) -> any().
xar_t15_scope_match(Xs, Key, Tuple, St, Hit) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Hit;
        false ->
            Item = al_car(Xs),
            C = al_cdr(Item),
            case ((xar_t15_trait_key(al_car(C), St) =:= Key) andalso
                al_truthy(xar_t15_match_list(al_cdr(C), Tuple, #{}, #{}, St))) of
                true ->
                    case al_truthy(Hit) of
                        true -> nil;
                        false -> xar_t15_scope_match(al_cdr(Xs), Key, Tuple, St, Item)
                    end;
                false -> xar_t15_scope_match(al_cdr(Xs), Key, Tuple, St, Hit)
            end
    end.

%% Resolve a selected generic impl's own bound witnesses, with a recursion cap on cyclic bounds.
% local
xar_t15_impl_bound_info(Cs, Bs, St, Acc) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Cs),
            K = xar_t15_trait_key(al_car(C), St),
            Tuple = xar_map_list(al_cdr(C), fun(X) -> xar_t15_subst(X, Bs) end),
            Info = xar_t15_call_info(K, Tuple, nil, St),
            case al_truthy(Info) of
                true -> xar_t15_impl_bound_info(al_cdr(Cs), Bs, St, al_cons(Info, Acc));
                false -> xar_t15_witness_error(al_car(C), St)
            end
    end.

%% Tell target emitters exactly which dictionary or specialization to name.
% local
% -spec xar_t15_call_info(string(), any(), any(), any()) -> any().
xar_t15_call_info(Key, Tuple, Ret, St) ->
    Rg = maps:get("registry", St, nil),
    Tf = maps:get(("trait/" ++ Key), Rg, nil),
    Depth = al_map_get_or(St, "bound-depth", 0),
    Trait = case (maps:get("lang", St, nil) =:= "cpp") of
        true -> al_sym(Key);
        false -> case al_pairp(al_car(al_cdr(Tf))) of
            true -> al_car(al_car(al_cdr(Tf)));
            false -> al_car(al_cdr(Tf))
        end
    end,
    Scoped = xar_t15_scope_match(maps:get("dictionaries", St, nil), Key, Tuple, St, nil),
    Chosen = case al_truthy(Scoped) of
        true -> al_cdr(al_cdr(Scoped));
        false -> Tuple
    end,
    case ((Tf =:= nil orelse Tf =:= []) orelse (Depth >= 16)) of
        true -> nil;
        false -> case (al_truthy(Scoped) andalso al_truthy(al_car(Scoped))) of
            true -> [Trait, Chosen, Chosen, nil, al_car(Scoped), Ret, nil];
            false -> case al_truthy(xar_all_p(Chosen, fun(A) -> (not al_truthy(xar_t15_imprecise_p(A))) end)) of
                true -> Hit = xar_t15_select_impl(xar_t15_known_impls(Key, St), Chosen, St, nil),
                case al_truthy(Hit) of
                    true ->
                        F = al_car(Hit),
                        Bs = al_car(al_cdr(Hit)),
                        Ps = xar_impl_cons(F),
                        Inst = xar_map_list(Ps, fun(P) -> maps:get(xar_t15_bind_key(xar_t15_tp_sym(P)), Bs, nil) end),
                        Cs = xar_t15_shorthand_where(Ps, nil),
                        Sub = xar_t15_impl_bound_info(Cs, Bs, al_put(St, "bound-depth", al_wrap((Depth + 1))), nil),
                        [Trait, xar_t15_impl_types(F), Chosen, Inst, nil, Ret, Sub];
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Preserve a literal keyword AST for record element selection.
% local
xar_t15_quoted_key(X) ->
    case ((is_list(X) andalso X =/= []) andalso
        (al_car(X) =:= quote) andalso
        al_pairp(al_cdr(X)) andalso
        al_truthy(xar_t15_keyword_p(al_car(al_cdr(X))))) of
        true -> al_car(al_cdr(X));
        false -> nil
    end.

%% Supply every constructor argument's structural expected type where the syntax determines it.
% local
% -spec xar_t15_ctor_want(string(), any(), any(), integer()) -> any().
xar_t15_ctor_want(H, Args, Want, I) ->
    Want_1 = case (al_truthy(xar_ty_opt_p(Want)) andalso (not (H =:= "?"))) of
        true -> al_car(al_cdr(Want));
        false -> Want
    end,
    Wh = xar_t15_head(Want_1),
    case ((H =:= "cons") andalso (Wh =:= "pair")) of
        true -> al_nth(al_wrap((I + 1)), Want_1);
        false -> case ((H =:= "cons") andalso (Wh =:= "list")) of
            true -> case (I =:= 0) of
                true -> al_car(al_cdr(Want_1));
                false -> Want_1
            end;
            false -> case (((H =:= "list") orelse (H =:= "vec") orelse (H =:= "pvec")) andalso
                ((Wh =:= "list") orelse (Wh =:= "vec") orelse (Wh =:= "pvec"))) of
                true -> al_car(al_cdr(Want_1));
                false -> case (((H =:= "vec") orelse (H =:= "values") orelse (H =:= "tuple")) andalso
                    ((Wh =:= "tuple") orelse (Wh =:= "values"))) of
                    true -> al_nth(al_wrap((I + 1)), Want_1);
                    false -> case ((H =:= "map") andalso (al_mod(I, 2) =:= 1) andalso al_truthy(xar_t15_record_p(Want_1))) of
                        true -> K = xar_t15_quoted_key(al_nth(al_wrap((I - 1)), Args)),
                        F = case al_truthy(K) of
                            true -> xar_t15_record_field(xar_t15_record_info(Want_1, nil, nil), K);
                            false -> nil
                        end,
                        case al_truthy(F) of
                            true -> xar_t15_record_field_type(F);
                            false -> nil
                        end;
                        false -> case ((H =:= "map") andalso (Wh =:= "map")) of
                            true -> al_nth(al_wrap((al_mod(I, 2) + 1)), Want_1);
                            false -> case ((H =:= "?") andalso (Wh =:= "?")) of
                                true -> al_car(al_cdr(Want_1));
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Erase a callee's unbound variables before exposing its parameter type to a nested call.
% local
xar_t15_want_subst(Ty, Vars, Bs) ->
    case is_atom(Ty) of
        true -> K = xar_t15_bind_key(Ty),
        case maps:is_key(K, Vars) of
            true ->
                case is_map(Bs) of
                    true -> maps:get(K, Bs, nil);
                    false -> nil
                end;
            false -> Ty
        end;
        false -> case al_truthy(xar_t15_record_p(Ty)) of
            true -> al_cons(al_car(Ty), xar_t15_map_record_items(al_cdr(Ty), fun(X) -> xar_t15_want_subst(X, Vars, Bs) end));
            false -> case (is_list(Ty) andalso Ty =/= []) of
                true -> al_cons(al_car(Ty), xar_map_list(al_cdr(Ty), fun(X_1) -> xar_t15_want_subst(X_1, Vars, Bs) end));
                false -> Ty
            end
        end
    end.

%% Walk actual parameters once, checking each against the declared shape as information becomes available.
% local
% -spec xar_t15_walk_args(any(), any(), any(), any(), any(), any(), any(), integer(), any(), any()) -> any().
xar_t15_walk_args(Xs, Fs, Vars, Bs, St, Whole, Want, I, Ea, Ta) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> {values, lists:reverse(Ea), lists:reverse(Ta), Bs};
        false ->
            Formal = case (is_list(Fs) andalso Fs =/= []) of
                true -> al_car(Fs);
                false -> nil
            end,
            RawWant = case al_truthy(Formal) of
                true -> xar_t15_want_subst(Formal, Vars, Bs);
                false -> xar_t15_ctor_want(xar_t15_head(Whole), al_cdr(Whole), Want, I)
            end,
            {values, E, Ty} = xar_t15_expr(al_car(Xs), RawWant, St),
            Bs1 = case al_truthy(Formal) of
                true -> xar_t15_match(Formal, Ty, Vars, Bs, St);
                false -> Bs
            end,
            Bs2 = case is_map(Bs1) of
                true -> Bs1;
                false -> Bs
            end,
            xar_t15_walk_args(
                al_cdr(Xs),
                case (is_list(Fs) andalso Fs =/= []) of
                    true -> al_cdr(Fs);
                    false -> nil
                end,
                Vars,
                Bs2,
                St,
                Whole,
                Want,
                al_wrap((I + 1)),
                al_cons(E, Ea),
                al_cons(Ty, Ta)
            )
    end.

%% Expose return-only errors at the renderer boundary instead of guessing from implementation count.
% local
xar_t15_witness_error(Method, St) ->
    error(("render: return-only call to " ++ al_str(Method) ++ " needs an explicit witness in " ++ maps:get("lang", St, nil))).

%% Rewrite bare associated names in trait signatures into full projections before inference.
% local
xar_t15_method_assocs(Xs, Tps, Prefix, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false ->
            A = al_car(al_cdr(al_car(Xs))),
            Head = case al_truthy(Prefix) of
                true -> al_sym((Prefix ++ "/" ++ al_str(A)));
                false -> A
            end,
            xar_t15_method_assocs(al_cdr(Xs), Tps, Prefix, al_put(Acc, xar_t15_bind_key(A), al_cons(Head, Tps)))
    end.

%% Resolve T15 methods using argument evidence, then return evidence, then scoped constraints.
% local
xar_t15_walk_method(X, Info, Tf, Want, St) ->
    Key = al_car(Info),
    D = al_car(al_cdr(Info)),
    Tps = xar_t15_trait_params(Tf),
    Prefix = case (maps:get("lang", St, nil) =:= "cpp") of
        true -> xar_key_mod(al_str(al_car(X)));
        false -> nil
    end,
    Vars = xar_t15_binding_set(Tps),
    As = xar_t15_method_assocs(xar_t15_assocs(Tf), Tps, Prefix, #{}),
    R = xar_t15_subst(xar_t15_return(al_cdr(al_cdr(D))), As),
    Ps = xar_map_list(xar_t15_formal_types(al_car(al_cdr(D))), fun(P) -> xar_t15_subst(P, As) end),
    ResolvedWant = xar_t15_resolve_type(Want, St, 0),
    WantBase = case al_truthy(xar_ty_opt_p(ResolvedWant)) of
        true -> al_car(al_cdr(ResolvedWant));
        false -> ResolvedWant
    end,
    Expected = case ((not al_truthy(xar_ty_opt_p(R))) andalso al_truthy(xar_ty_opt_p(ResolvedWant))) of
        true -> WantBase;
        false -> ResolvedWant
    end,
    {values, Es, _Tys, Bs0} = xar_t15_walk_args(al_cdr(X), Ps, Vars, #{}, St, X, nil, 0, nil, nil),
    Bs = case (al_truthy(Bs0) andalso al_truthy(Expected)) of
        true -> xar_t15_match(R, Expected, Vars, Bs0, St);
        false -> Bs0
    end,
    Tuple = case al_truthy(Bs) of
        true -> xar_map_list(Tps, fun(P_1) -> maps:get(xar_t15_bind_key(P_1), Bs, nil) end);
        false -> nil
    end,
    Hit = case al_truthy(Bs) of
        true -> xar_t15_call_info(Key, Tuple, nil, St);
        false -> nil
    end,
    case al_truthy(Hit) of
        true ->
            Chosen = al_nth(2, Hit),
            Sub = xar_t15_zip_bindings(Tps, Chosen, #{}),
            Rr = xar_t15_resolve_type(xar_t15_subst(R, Sub), St, 0),
            Meta = [al_car(Hit), al_car(al_cdr(Hit)), Chosen, al_nth(3, Hit), al_nth(4, Hit), Rr, al_nth(6, Hit)],
            {values, ['__xar_t15_call' | [Meta | al_cons(al_car(X), Es)]], Rr};
        false -> xar_t15_witness_error(al_car(X), St)
    end.

%% Pair declaration-order parameters with their determined argument or return types.
% local
xar_t15_zip_bindings(Ps, Ts, Bs) ->
    case ((is_list(Ps) andalso Ps =/= []) andalso (is_list(Ts) andalso Ts =/= [])) of
        true -> xar_t15_zip_bindings(al_cdr(Ps), al_cdr(Ts), al_put(Bs, xar_t15_bind_key(al_car(Ps)), al_car(Ts)));
        false -> Bs
    end.

%% Determine every witness passed to a constrained generic without inventing a fallback.
% local
xar_t15_generic_witnesses(Cs, Vars, Bs, St, Fn, Acc) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (caar(Cs) =:= '=') of
            true -> xar_t15_generic_witnesses(al_cdr(Cs), Vars, Bs, St, Fn, Acc);
            false -> C = al_car(Cs),
            Key = xar_t15_trait_key(al_car(C), St),
            Tuple = xar_map_list(al_cdr(C), fun(V) -> xar_t15_want_subst(V, Vars, Bs) end),
            Hit = xar_t15_call_info(Key, Tuple, nil, St),
            case al_truthy(Hit) of
                true -> xar_t15_generic_witnesses(al_cdr(Cs), Vars, Bs, St, Fn, al_cons(Hit, Acc));
                false -> xar_t15_witness_error(Fn, St)
            end
        end
    end.

%% Locate the owning trait key behind a local or qualified constraint head.
% local
% -spec xar_t15_trait_key(any(), any()) -> string().
xar_t15_trait_key(X, St) ->
    xar_t15_import_key(
        maps:get("registry", St, nil),
        "trait/",
        X,
        maps:get("scope", St, nil),
        maps:get("imports", St, nil)
    ).

%% Classify backends which materialize runtime dictionary parameters on generic declarations.
% local
% -spec xar_t15_dictionary_target_p(string()) -> boolean().
xar_t15_dictionary_target_p(Lang) ->
    (not al_truthy(xar_str_eq2(Lang, "rust", "cpp"))).

%% Infer structural values and primitive operations not covered by the old local type inferencer.
% local
xar_t15_application_result(X, Tys, Want, St) ->
    H = xar_t15_head(X),
    Cty = al_car(Tys),
    Ch = xar_t15_head(Cty),
    Ctype = xar_t15_resolve_type(Cty, St, 0),
    case (H =:= "cons") of
        true -> case (xar_t15_head(Want) =:= "list") of
            true -> Want;
            false -> case (al_truthy(al_car(Tys)) andalso al_truthy(al_car(al_cdr(Tys)))) of
                true -> [pair, al_car(Tys), al_car(al_cdr(Tys))];
                false -> nil
            end
        end;
        false -> case (H =:= "values") of
            true -> al_cons(values, Tys);
            false -> case (((H =:= "list") orelse (H =:= "vec") orelse (H =:= "pvec")) andalso
                al_truthy(al_car(Tys)) andalso
                al_truthy(xar_all_p(al_cdr(Tys), fun(Ty) -> (Ty =:= al_car(Tys)) end))) of
                true -> [al_sym(H), al_car(Tys)];
                false -> case ((H =:= "car") andalso (Ch =:= "pair")) of
                    true -> al_car(al_cdr(Cty));
                    false -> case ((H =:= "cdr") andalso (Ch =:= "pair")) of
                        true -> al_nth(2, Cty);
                        false -> case ((H =:= "has") orelse (H =:= "map-has") orelse (H =:= "mapp")) of
                            true -> bool;
                            false -> case ((H =:= "number-to-string") orelse (H =:= "str")) of
                                true -> str;
                                false -> case (((H =:= "get") orelse (H =:= "map-get") orelse (H =:= "get-or") orelse (H =:= "map-get-or")) andalso
                                    al_truthy(xar_t15_record_p(Ctype))) of
                                    true -> Info = xar_t15_record_info(Ctype, nil, nil),
                                    K = xar_t15_quoted_key(al_nth(2, X)),
                                    F = case al_truthy(K) of
                                        true -> xar_t15_record_field(Info, K);
                                        false -> nil
                                    end,
                                    case al_truthy(F) of
                                        true ->
                                            Rt = xar_t15_record_field_type(F),
                                            Read = xar_str_eq2(H, "get", "map-get"),
                                            Fallback = al_nth(3, X),
                                            Dt = al_nth(2, Tys),
                                            case (al_truthy(xar_t15_record_optional_p(F)) andalso
                                                (not al_truthy(xar_ty_opt_p(Rt))) andalso
                                                (al_truthy(Read) orelse al_truthy(xar_ty_nil_member_p(Fallback)))) of
                                                true -> ['?', Rt];
                                                false -> case ((not al_truthy(Read)) andalso
                                                    al_truthy(xar_t15_record_optional_p(F)) andalso
                                                    al_truthy(Dt) andalso
                                                    (not (Dt =:= Rt))) of
                                                    true -> ['or', Rt, Dt];
                                                    false -> Rt
                                                end
                                            end;
                                        false -> nil
                                    end;
                                    false -> case ((H =:= "map") andalso al_truthy(xar_t15_record_p(Want))) of
                                        true -> Want;
                                        false -> xar_t15_infer(X, St)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Materialize owned string literals before native deduction would infer a borrowed string type.
% local
xar_t15_owned_args(Es, Formals, Vars, Bs, Acc) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(Es),
            Formal = case (is_list(Formals) andalso Formals =/= []) of
                true -> al_car(Formals);
                false -> nil
            end,
            Ty = xar_t15_want_subst(Formal, Vars, Bs),
            xar_t15_owned_args(
                al_cdr(Es),
                case (is_list(Formals) andalso Formals =/= []) of
                    true -> al_cdr(Formals);
                    false -> nil
                end,
                Vars,
                Bs,
                al_cons(case (is_list(E) andalso is_atom(Ty) andalso (xar_t15_prim_key(Ty) =:= "str")) of
                    true -> [str, E];
                    false -> E
                end, Acc)
            )
    end.

%% Keep an owned Rust value available when a later constructor argument also references it.
% local
xar_t15_rust_clone_constructor(X, Args, St) ->
    A = al_car(Args),
    case ((maps:get("lang", St, nil) =:= "rust") andalso
        (xar_t15_head(X) =:= "cons") andalso
        is_atom(A) andalso
        al_truthy(xar_t15_rust_needs_clone_p(A, al_car(al_cdr(Args)), St))) of
        true -> [cons | al_cons(['__xar_t15_clone', A], al_cdr(Args))];
        false -> al_cons(al_car(X), Args)
    end.

%% Clone only a generic receiver whose Rust where clause supplies Clone.
% local
% -spec xar_t15_rust_needs_clone_p(any(), any(), any()) -> boolean().
xar_t15_rust_needs_clone_p(X, Later, St) ->
    Ty = xar_infer_arg_ty(X, St),
    case al_truthy(Ty) of
        true ->
            case (is_list(Later) andalso Later =/= []) of
                true ->
                    case (xar_t15_head(Later) =:= "__xar_t15_call") of
                        true ->
                            case al_truthy(member(X, al_cdr(al_cdr(al_cdr(Later))))) of
                                true ->
                                    xar_t15_rust_type_bounded_p(Ty, maps:get("where", St, nil));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Look for the receiver type in an explicit trait constraint rather than in an equality.
% local
% -spec xar_t15_rust_type_bounded_p(any(), any()) -> boolean().
xar_t15_rust_type_bounded_p(Ty, Cs) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> nil;
        false ->
            case ((not (caar(Cs) =:= '=')) andalso (Ty =:= al_car(al_cdr(al_car(Cs))))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xar_t15_rust_type_bounded_p(Ty, al_cdr(Cs))
            end
    end.

%% Rewrite ordinary calls with instantiated argument expectations and optional witness arguments.
% local
xar_t15_walk_call(X, Sig, Want, St) ->
    Hdr = al_car(Sig),
    Decl = al_nth(2, Sig),
    Vars = xar_t15_binding_set(xar_t15_header_params(Hdr)),
    Needed = xar_t15_resolve_type(Want, St, 0),
    Constraints = xar_t15_where(Hdr),
    Bs0 = case case (al_truthy(Decl) andalso al_truthy(Needed)) of
        true -> xar_t15_match(Decl, Needed, Vars, #{}, St);
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            #{}
    end,
    {values, Es, Tys, Bs} = xar_t15_walk_args(al_cdr(X), al_car(al_cdr(Sig)), Vars, Bs0, St, X, Needed, 0, nil, nil),
    Native = case al_truthy(Constraints) of
        true ->
            xar_str_eq2(maps:get("lang", St, nil), "rust", "cpp");
        false -> nil
    end,
    Es1 = case al_truthy(Native) of
        true ->
            xar_t15_owned_args(
                Es,
                al_car(al_cdr(Sig)),
                Vars,
                case Bs of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Bs0 end,
                nil
            );
        false -> Es
    end,
    E = xar_t15_rust_clone_constructor(X, Es1, St),
    Rt = case al_truthy(Decl) of
        true ->
            xar_t15_resolve_type(
                xar_t15_subst(Decl, case Bs of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> Bs0 end),
                St,
                0
            );
        false -> xar_t15_application_result(E, Tys, Needed, St)
    end,
    case (al_truthy(Constraints) andalso
        al_truthy(xar_t15_dictionary_target_p(maps:get("lang", St, nil)))) of
        true ->
            Info = xar_t15_generic_witnesses(
                Constraints,
                Vars,
                case Bs of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> Bs0 end,
                St,
                al_car(X),
                nil
            ),
            {values, case al_truthy(Info) of
    true -> ['__xar_t15_generic' | [al_car(X) | al_cons(Info, Es)]];
    false -> E
end, Rt};
        false -> {values, E, Rt}
    end.

%% Rewrite a sequence with an expected type only at its tail position.
% local
xar_t15_walk_body(Xs, Want, St, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> {values, lists:reverse(Acc), nil};
        false -> case al_null(al_cdr(Xs)) of
            true -> {values, E, Ty} = xar_t15_expr(al_car(Xs), Want, St),
            {values, lists:reverse(al_cons(E, Acc)), Ty};
            false -> {values, E_1, _Ty} = xar_t15_expr(al_car(Xs), nil, St),
            xar_t15_walk_body(al_cdr(Xs), Want, St, al_cons(E_1, Acc))
        end
    end.

%% Record a new binder even when its annotation and inferred type are unknown.
% local
xar_t15_var(St, Name, Ty) ->
    Vt = al_map_get_or(St, "__cur_var_tys", #{}),
    al_put(St, "__cur_var_tys", al_put(Vt, xar_t15_bind_key(Name), Ty)).

%% Type a parallel or sequential set of let initializers and preserve their original binder syntax.
% local
xar_t15_walk_let(Xs, Outer, Inner, Star, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> {values, lists:reverse(Acc), Inner};
        false ->
            B = al_car(Xs),
            case (not ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)))) of
                true -> xar_t15_walk_let(al_cdr(Xs), Outer, Inner, Star, al_cons(B, Acc));
                false ->
                    {values, Nm, _Ht, Ty} = xar_split_let_lhs(al_car(B)),
                    {values, E, Inferred} = xar_t15_expr(
                        al_car(al_cdr(B)),
                        Ty,
                        case al_truthy(Star) of
                            true -> Inner;
                            false -> Outer
                        end
                    ),
                    xar_t15_walk_let(
                        al_cdr(Xs),
                        Outer,
                        xar_t15_var(
                            Inner,
                            Nm,
                            case Ty of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Inferred end
                        ),
                        Star,
                        al_cons([al_car(B), E], Acc)
                    )
            end
    end.

%% Project bind annotations onto the producer's result tuple without mistaking binders for expressions.
% local
xar_t15_bind_vars(Vs, Tys, St) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> St;
        false ->
            {values, Nm, _Ht, Ty} = xar_split_let_lhs(al_car(Vs)),
            xar_t15_bind_vars(
                al_cdr(Vs),
                case (is_list(Tys) andalso Tys =/= []) of
                    true -> al_cdr(Tys);
                    false -> nil
                end,
                xar_t15_var(
                    St,
                    Nm,
                    case Ty of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_car(Tys) end
                )
            )
    end.

%% Keep branch patterns and case keys data while typing their body results (shadowing match pattern binders).
% local
% -spec xar_t15_walk_clauses(any(), any(), any(), string(), any()) -> any().
xar_t15_walk_clauses(Xs, Want, St, Mode, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Xs),
            case (not (is_list(C) andalso C =/= [])) of
                true -> xar_t15_walk_clauses(al_cdr(Xs), Want, St, Mode, al_cons(C, Acc));
                false ->
                    {values, Hd, _Ty} = case (Mode =:= "cond") of
                        true -> xar_t15_expr(al_car(C), nil, St);
                        false -> {values, al_car(C), nil}
                    end,
                    Bst = case (Mode =:= "match") of
                        true -> xar_t15_match_pat_st(Hd, St);
                        false -> St
                    end,
                    {values, Body, _Rt} = xar_t15_walk_body(al_cdr(C), Want, Bst, nil),
                    xar_t15_walk_clauses(al_cdr(Xs), Want, St, Mode, al_cons(al_cons(Hd, Body), Acc))
            end
    end.

%% Check lexical binding before using a global function or method with the same name.
% local
% -spec xar_t15_shadowed_p(any(), any()) -> boolean().
xar_t15_shadowed_p(X, St) ->
    maps:is_key(xar_t15_bind_key(X), al_map_get_or(St, "__cur_var_tys", #{})).

%% Walk a typed lambda tail under its own parameters and return annotation.
% local
xar_t15_lambda(X, St) ->
    Ps = al_car(al_cdr(X)),
    Rest = al_cdr(al_cdr(X)),
    R = xar_t15_return(Rest),
    Bs = case al_truthy(R) of
        true -> al_cdr(al_cdr(Rest));
        false -> Rest
    end,
    {values, Es, Rt} = xar_t15_walk_body(Bs, R, xar_stbl_with_param_tys(St, Ps), nil),
    {values, [al_car(X) | al_cons(Ps, case al_truthy(R) of
    true -> ['->' | al_cons(R, Es)];
    false -> Es
end)], [
    fn,
    xar_t15_formal_types(Ps),
    case R of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Rt end
]}.

%% Carry constructor and lexical expected types without letting them leak to unrelated expressions.
% local
xar_t15_expr(X, Want, St) ->
    H = xar_t15_head(X),
    case ((not (is_list(X) andalso X =/= [])) orelse al_truthy(xar_str_eq2(H, "quote", "quasiquote"))) of
        true -> {values, X, xar_t15_infer(X, St)};
        false -> case (not al_truthy(xar_proper_list_p(X))) of
            true -> {values, X, nil};
            false -> case ((H =:= "let") orelse (H =:= "let*") orelse (H =:= "par-let")) of
                true -> {values, Bs, Inner} = xar_t15_walk_let(al_car(al_cdr(X)), St, St, (H =:= "let*"), nil),
                {values, Es, Ty} = xar_t15_walk_body(al_cdr(al_cdr(X)), Want, Inner, nil),
                {values, [al_car(X) | al_cons(Bs, Es)], Ty};
                false -> case ((H =:= "bind") orelse (H =:= "mv-let")) of
                    true -> Vs = al_car(al_cdr(X)),
                    Ts = xar_map_list(
                        Vs,
                        fun(V) -> {values, _N, _Ht, Ty_1} = xar_split_let_lhs(V),
                            Ty_1 end
                    ),
                    Wt = case ((is_list(Ts) andalso Ts =/= []) andalso al_null(al_cdr(Ts))) of
                        true -> al_car(Ts);
                        false -> al_cons(values, Ts)
                    end,
                    {values, Producer, Pt} = xar_t15_expr(al_nth(2, X), Wt, St),
                    Inner_1 = xar_t15_bind_vars(
                        Vs,
                        case (xar_t15_head(Pt) =:= "values") of
                            true -> al_cdr(Pt);
                            false -> [Pt]
                        end,
                        St
                    ),
                    {values, Es_1, Ty_2} = xar_t15_walk_body(al_cdr(al_cdr(al_cdr(X))), Want, Inner_1, nil),
                    {values, [al_car(X) | [Vs | al_cons(Producer, Es_1)]], Ty_2};
                    false -> case al_truthy(xar_str_eq2(H, "lambda", "fn")) of
                        true -> xar_t15_lambda(X, St);
                        false -> case (H =:= "progn") of
                            true -> {values, Es_2, Ty_3} = xar_t15_walk_body(al_cdr(X), Want, St, nil),
                            {values, al_cons(al_car(X), Es_2), Ty_3};
                            false -> case (H =:= "if") of
                                true -> {values, C, _Ct} = xar_t15_expr(al_car(al_cdr(X)), nil, St),
                                {values, Es_3, Ty_4} = xar_t15_walk_branches(al_cdr(al_cdr(X)), Want, St, nil, nil),
                                {values, [al_car(X) | al_cons(C, Es_3)], Ty_4};
                                false -> case (H =:= "cond") of
                                    true -> {values, al_cons(al_car(X), xar_t15_walk_clauses(al_cdr(X), Want, St, H, nil)), Want};
                                    false -> case ((H =:= "case") orelse (H =:= "match")) of
                                        true -> {values, E, _Ty} = xar_t15_expr(al_car(al_cdr(X)), nil, St),
                                        {values, [al_car(X) | al_cons(E, xar_t15_walk_clauses(al_cdr(al_cdr(X)), Want, St, H, nil))], Want};
                                        false -> case al_truthy(xar_t18b_dyn_form_p(H)) of
                                            true -> xar_t18b_walk_t15_dyn(
                                                X,
                                                fun(E_1) -> {values, E2, _T} = xar_t15_expr(E_1, nil, St),
                                                    E2 end
                                            );
                                            false -> xar_t15_ordinary_expr(X, Want, St)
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

%% Carry the same expected result into both branch values.
% local
xar_t15_walk_branches(Xs, Want, St, Acc, Ty) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> {values, lists:reverse(Acc), case Want of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Ty end};
        false ->
            {values, E, It} = xar_t15_expr(al_car(Xs), Want, St),
            xar_t15_walk_branches(
                al_cdr(Xs),
                Want,
                St,
                al_cons(E, Acc),
                case ((Acc =:= nil orelse Acc =:= []) orelse (Ty =:= It)) of
                    true -> It;
                    false -> nil
                end
            )
    end.

%% Apply trait resolution only to a known unshadowed method of a Wave-T15 declaration.
% local
xar_t15_ordinary_expr(X, Want, St) ->
    Rg = maps:get("registry", St, nil),
    Scope = maps:get("scope", St, nil),
    Fn = al_car(X),
    Free = (is_atom(Fn) andalso (not al_truthy(xar_t15_shadowed_p(Fn, St)))),
    Mi = case al_truthy(Free) of
        true -> xar_t15_find(Rg, "method/", Fn, Scope, maps:get("imports", St, nil));
        false -> nil
    end,
    Tf = case al_truthy(Mi) of
        true -> maps:get(("trait/" ++ al_car(Mi)), Rg, nil);
        false -> nil
    end,
    Fs = case al_truthy(Free) of
        true -> xar_t15_find(Rg, "sig/", Fn, Scope, maps:get("imports", St, nil));
        false -> nil
    end,
    case (al_truthy(Mi) andalso al_truthy(xar_t15_trait_p(Tf))) of
        true -> xar_t15_walk_method(X, Mi, Tf, Want, St);
        false -> xar_t15_walk_call(X, Fs, Want, St)
    end.

%% Keep the legacy path unchanged unless this file actually contains T15 syntax.
% local
% -spec xar_t15_active_p(any()) -> boolean().
xar_t15_active_p(Todo) ->
    case (not (is_list(Todo) andalso Todo =/= [])) of
        true -> nil;
        false ->
            X = al_car(Todo),
            H = xar_t15_head(X),
            case ((H =:= "quote") orelse (H =:= "quasiquote")) of
                true -> xar_t15_active_p(al_cdr(Todo));
                false -> case (al_truthy(xar_t15_record_p(X)) orelse
                    al_truthy(xar_t15_trait_p(X)) orelse
                    ((is_list(X) andalso X =/= []) andalso
                        al_truthy(xar_t15_def_head_p(al_car(X))) andalso
                        al_truthy(xar_t15_where(al_car(al_cdr(X)))))) of
                    true -> true;
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> xar_t15_active_p(xar_push_list_rev(X, al_cdr(Todo)));
                        false -> xar_t15_active_p(al_cdr(Todo))
                    end
                end
            end
    end.

%% Apply a trait impl's bare associated-type aliases to annotated parameter types.
% local
xar_t15_annotate_params(Ps, Aliases) ->
    xar_map_list(
        Ps,
        fun(P) -> case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                true -> [al_car(P) | al_cons(xar_t15_subst(al_car(al_cdr(P)), Aliases), al_cdr(al_cdr(P)))];
                false -> P
            end end
    ).

%% Index bare associated members within one impl without changing the declaration's bindings.
% local
xar_t15_assoc_aliases(Ds, Out) ->
    case (not (is_list(Ds) andalso Ds =/= [])) of
        true -> Out;
        false ->
            D = al_car(Ds),
            xar_t15_assoc_aliases(al_cdr(Ds), al_put(Out, xar_t15_bind_key(al_car(al_cdr(D))), al_nth(2, D)))
    end.

%% Read explicit or shorthand constraints on a parameterized impl's own variables.
% local
xar_t15_shorthand_where(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xar_t15_shorthand_where(
                al_cdr(Ps),
                case (is_list(P) andalso P =/= []) of
                    true -> xar_rev_append(xar_map_list(al_cdr(P), fun(Tr) -> [Tr, al_car(P)] end), Acc);
                    false -> Acc
                end
            )
    end.

%% Collect concrete self and supertrait tuples available inside an impl/default copy.
% local
xar_t15_impl_scope(F, Tf) ->
    case (not al_truthy(xar_t15_trait_p(Tf))) of
        true -> nil;
        false ->
            Ps = xar_t15_trait_params(Tf),
            Ts = xar_t15_impl_types(F),
            Bs = xar_t15_zip_bindings(Ps, Ts, #{}),
            Sup = xar_trait_supers(Tf),
            al_cons([nil | al_cons(xar_t15_impl_trait(F), Ts)], xar_map_list(Sup, fun(S) -> al_cons(nil, xar_t15_subst(S, Bs)) end))
    end.

%% Rewrite definition tails with typed parameters, declared constraints and the annotated result.
% local
xar_t15_walk_def(F, St, Aliases, Extra) ->
    Hdr = al_car(al_cdr(F)),
    Ps = xar_t15_annotate_params(al_nth(2, F), Aliases),
    Rest = al_cdr(al_cdr(al_cdr(F))),
    Rt = xar_t15_return(Rest),
    R = xar_t15_subst(Rt, Aliases),
    RawCs = xar_t15_where(Hdr),
    Cs = xar_append_fast(RawCs, Extra),
    Local = xar_stbl_with_param_tys(
        al_put(al_put(St, "where", Cs), "dictionaries", xar_append_fast(xar_t15_scope_constraints(RawCs, 0, nil), maps:get("impl-scope", St, nil))),
        Ps
    ),
    R2 = xar_t15_resolve_type(R, Local, 0),
    Xs = case al_truthy(Rt) of
        true -> al_cdr(al_cdr(Rest));
        false -> Rest
    end,
    Hd = xar_t15_erase_row_header(Hdr, al_cons(R, xar_t15_formal_types(Ps))),
    {values, Es, _Tr} = xar_t15_walk_body(Xs, R2, Local, nil),
    [al_car(F) | [Hd | al_cons(Ps, case al_truthy(Rt) of
    true -> ['->' | al_cons(R, Es)];
    false -> Es
end)]].

%% Specialize omitted default definitions against the concrete impl tuple before resolving their calls.
% local
xar_t15_fill_defaults(F, Tf) ->
    Ms = xar_map_list(xar_impl_members(F), fun(D) -> string:lowercase(xar_impl_member_name(D)) end),
    Sub = xar_t15_zip_bindings(xar_t15_trait_params(Tf), xar_t15_impl_types(F), #{}),
    Ds = xar_filter(
        xar_trait_defaults(Tf),
        fun(D_1) -> (not al_truthy(xar_str_in_list_p(xar_t15_bind_key(al_car(al_cdr(D_1))), Ms))) end
    ),
    xar_append_fast(F, xar_map_list(Ds, fun(D_2) -> xar_t15_subst_default(D_2, Sub) end)).

%% Bind type positions in a copied default without replacing unrelated variable references.
% local
xar_t15_subst_default(D, Sub) ->
    Ps = xar_t15_annotate_params(al_nth(2, D), Sub),
    Rest = al_cdr(al_cdr(al_cdr(D))),
    R = xar_t15_return(Rest),
    [al_car(D) | [al_car(al_cdr(D)) | al_cons(Ps, case al_truthy(R) of
    true -> ['->' | al_cons(xar_t15_subst(R, Sub), al_cdr(al_cdr(Rest)))];
    false -> Rest
end)]].

%% Keep T15 impl grammar intact, while making method bodies and missing defaults concrete enough to render.
% local
xar_t15_walk_impl(F, St) ->
    Key = xar_t15_trait_key(xar_t15_impl_trait(F), St),
    Tf = maps:get(("trait/" ++ Key), maps:get("registry", St, nil), nil),
    Full = case al_truthy(xar_t15_trait_p(Tf)) of
        true -> xar_t15_fill_defaults(F, Tf);
        false -> F
    end,
    Aliases = xar_t15_assoc_aliases(xar_t15_assocs(F), #{}),
    Extra = xar_t15_shorthand_where(xar_impl_cons(F), nil),
    Inner = al_put(St, "impl-scope", xar_t15_impl_scope(F, Tf)),
    [al_car(Full) | al_cons(al_car(al_cdr(Full)), xar_map_list(
    al_cdr(al_cdr(Full)),
    fun(D) -> case ((is_list(D) andalso D =/= []) andalso
            al_truthy(xar_t15_def_head_p(al_car(D))) andalso
            al_pairp(al_cdr(al_cdr(D)))) of
            true -> xar_t15_walk_def(D, Inner, Aliases, Extra);
            false -> D
        end end
))].

%% Erase row binders on data/type declaration headers while keeping full record shape annotations.
% local
xar_t15_walk_type_decl(F) ->
    [al_car(F) | al_cons(xar_t15_erase_row_header(al_car(al_cdr(F)), al_cdr(al_cdr(F))), al_cdr(al_cdr(F)))].

%% Rewrite one top-level form without mixing a module's imports into its parent scope.
% local
xar_t15_walk_form(F, St) ->
    H = xar_t15_head(F),
    case ((H =:= "module") andalso is_atom(al_car(al_cdr(F)))) of
        true -> Scope = xar_t15_key(maps:get("scope", St, nil), al_car(al_cdr(F))),
        Inner = al_put(al_put(St, "scope", Scope), "imports", xar_mod_ctx_empty(Scope)),
        [al_car(F) | al_cons(al_car(al_cdr(F)), xar_t15_walk_forms(al_cdr(al_cdr(F)), Inner, nil))];
        false -> case ((is_list(F) andalso F =/= []) andalso
            al_truthy(xar_t15_def_head_p(al_car(F))) andalso
            al_pairp(al_cdr(al_cdr(F))) andalso
            al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
            true -> xar_t15_walk_def(F, St, #{}, nil);
            false -> case al_truthy(xar_impl_form_p(F)) of
                true -> xar_t15_walk_impl(F, St);
                false -> case (al_truthy(xar_str_eq2(H, "struct", "defstruct")) orelse
                    al_truthy(xar_str_eq2(H, "data", "deftype")) orelse
                    (H =:= "type")) of
                    true -> xar_t15_walk_type_decl(F);
                    false -> case (al_truthy(xar_trait_form_p(F)) orelse
                        (H =:= "export") orelse
                        (H =:= "newtype") orelse
                        (H =:= "defmacro") orelse
                        al_truthy(xar_str_eq2(H, "defextern", "defvar"))) of
                        true -> F;
                        false -> {values, E, _Ty} = xar_t15_expr(F, nil, St),
                        E
                    end
                end
            end
        end
    end.

%% Thread source-order imports while retaining declaration and docblock positions.
% local
xar_t15_walk_forms(Forms, St, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case (xar_t15_head(F) =:= "import") of
                true ->
                    xar_t15_walk_forms(
                        al_cdr(Forms),
                        al_put(St, "imports", xar_mod_ctx_apply_import(maps:get("imports", St, nil), F, maps:get("renderer-stbl", St, nil))),
                        al_cons(F, Acc)
                    );
                false -> xar_t15_walk_forms(al_cdr(Forms), St, al_cons(xar_t15_walk_form(F, St), Acc))
            end
    end.

%% Compute language-sensitive signatures for native impls that lack explicit witness namespaces.
% local
% -spec xar_t15_erased_type(any(), any(), any()) -> string().
xar_t15_erased_type(Ty, Vars, St) ->
    Resolved = xar_t15_resolve_type(Ty, St, 0),
    Lang = maps:get("lang", St, nil),
    R = xar_t15_type_in(Resolved, Lang, #{}, nil, xar_stbl_with_tpset(#{}, Vars), Vars),
    xar_strip_blk_cmts(R).

%% Detect erasure in the namespace the backend actually emits; named witnesses keep tuple distinctions.
% local
% -spec xar_t15_erased_impl_key(any(), string(), any()) -> string().
xar_t15_erased_impl_key(Rec, Owner, St) ->
    F = xar_impl_rec_form(Rec),
    Lang = maps:get("lang", St, nil),
    Ts = xar_t15_impl_types(F),
    Stem = xar_t15_witness_raw(Owner, Ts),
    case (Lang =:= "cpp") of
        true -> xar_cpp_erased_t15_impl_key(Rec, Owner, St);
        false -> case (Lang =:= "rust") of
            true -> Vars = xar_t15_binding_set(xar_impl_cons(F)),
            (Owner ++ "/" ++ string_join(xar_map_list(Ts, fun(Ty) -> xar_t15_erased_type(Ty, Vars, St) end), ","));
            false -> case ((Lang =:= "go") orelse (Lang =:= "kotlin")) of
                true -> xar_name_norm(Stem);
                false -> string:lowercase(Stem)
            end
        end
    end.

%% Describe both source tuples when a target declaration would overwrite or duplicate another.
% local
% -spec xar_t15_erasure_error(any(), any(), string(), any()) -> any().
xar_t15_erasure_error(F, Other, Owner, St) ->
    error(("render: impls " ++ al_str(xar_t15_impl_trait(Other)) ++ " " ++ format_sexp(xar_t15_impl_types(Other)) ++ " and " ++ al_str(xar_t15_impl_trait(F)) ++ " " ++ format_sexp(xar_t15_impl_types(F)) ++ " collide after erasure in " ++ maps:get("lang", St, nil))).

%% Reject helper-name collisions before Python or Erlang can bind two methods to the same body.
% local
% -spec xar_t15_check_method_names(any(), any(), string(), any(), any()) -> any().
xar_t15_check_method_names(Ds, F, Owner, St, Seen) ->
    Lang = maps:get("lang", St, nil),
    case ((is_list(Ds) andalso Ds =/= []) andalso (Lang =:= "py")) of
        true ->
            Raw = xar_impl_member_name(al_car(Ds)),
            N = xar_sanitize_ident_base(Raw, "py", #{}),
            Previous = maps:get(N, Seen, nil),
            case al_truthy(Previous) of
                true -> error(("render: impls " ++ Owner ++ " " ++ format_sexp(xar_t15_impl_types(F)) ++ ": helpers " ++ Previous ++ " and " ++ Raw ++ " collide after erasure in " ++ Lang));
                false -> xar_t15_check_method_names(al_cdr(Ds), F, Owner, St, al_put(Seen, N, Raw))
            end;
        false -> Seen
    end.

%% Reject duplicate erased declarations before emitting code that cannot be compiled.
% local
% -spec xar_t15_check_impls(any(), string(), any(), any()) -> any().
xar_t15_check_impls(Fs, Owner, St, Seen) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> Seen;
        false ->
            F = xar_impl_rec_form(al_car(Fs)),
            K = xar_t15_erased_impl_key(al_car(Fs), Owner, St),
            Old = maps:get(K, Seen, nil),
            case al_truthy(Old) of
                true -> xar_t15_erasure_error(F, Old, Owner, St);
                false ->
                    Checked = xar_t15_check_method_names(xar_impl_members(F), F, Owner, St, #{}),
                    Next = case al_truthy(Checked) of
                        true -> al_put(Seen, K, F);
                        false -> Seen
                    end,
                    xar_t15_check_impls(
                        al_cdr(Fs),
                        Owner,
                        St,
                        case (maps:get("lang", St, nil) =:= "cpp") of
                            true -> xar_cpp_check_t15_labels(F, Owner, St, Next);
                            false -> Next
                        end
                    )
            end
    end.

%% Check T15 impl declarations by canonical owner while preserving legacy unary behavior.
% local
xar_t15_check_erasure(Ks, St, Seen) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> Seen;
        false ->
            K = al_car(Ks),
            Rg = maps:get("registry", St, nil),
            case al_truthy(string_eq_at(K, 0, "trait/")) of
                true ->
                    Owner = al_sub(K, 6, al_len(K)),
                    Tf = maps:get(K, Rg, nil),
                    Fs = xar_trait_impl_recs(Owner, maps:get("renderer-stbl", St, nil)),
                    OwnerSt = al_put(St, "scope", case xar_key_mod(Owner) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> "" end),
                    xar_t15_check_erasure(
                        al_cdr(Ks),
                        St,
                        case al_truthy(xar_t15_trait_p(Tf)) of
                            true -> xar_t15_check_impls(Fs, Owner, OwnerSt, Seen);
                            false -> Seen
                        end
                    );
                false -> xar_t15_check_erasure(al_cdr(Ks), St, Seen)
            end
    end.

%% Resolve T15-only calls before language output; compact is intentionally not lowered.
% -spec xar_t15_prepare(any(), string()) -> any().
xar_t15_prepare(Forms, Lang) ->
    case ((Lang =:= "compact") orelse (not al_truthy(xar_t15_active_p(Forms)))) of
        true -> Forms;
        false ->
            Rg = xar_t15_index(Forms, "", #{}),
            Stbl = al_at(xar_prescan_with_cases(Forms, #{}), 7),
            St = al_put(al_put(al_put(al_put(al_put(#{}, "scope", ""), "registry", Rg), "lang", Lang), "renderer-stbl", Stbl), "imports", xar_mod_ctx_empty(nil)),
            Checked = xar_t15_check_erasure(maps:keys(Rg), St, #{}),
            case al_truthy(Checked) of
                true -> xar_t15_walk_forms(Forms, St, nil);
                false -> Forms
            end
    end.

%% Collect `(= proj rhs)` equality constraints from a `:where` list into a `projection-param -> rhs` map.
xar_t15_nat_eq_map(Cs, Acc) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> Acc;
        false -> case (al_pairp(al_car(Cs)) andalso
            (al_car(al_car(Cs)) =:= '=') andalso
            al_pairp(al_cdr(al_car(Cs))) andalso
            al_pairp(al_cdr(al_cdr(al_car(Cs)))) andalso
            al_pairp(al_car(al_cdr(al_car(Cs))))) of
            true -> xar_t15_nat_eq_map(
                al_cdr(Cs),
                al_put(Acc, xar_t15_projection_param(al_car(al_cdr(al_car(Cs)))), al_nth(2, al_car(Cs)))
            );
            false -> xar_t15_nat_eq_map(al_cdr(Cs), Acc)
        end
    end.

%% Keep only trait constraints from a `:where` list, dropping `(= ...)` equality constraints.
xar_t15_nat_non_eq_where(Cs) ->
    xar_filter(Cs, fun(C) -> ((is_list(C) andalso C =/= []) andalso (not (al_car(C) =:= '='))) end).

%% Resolve a trait symbol in `env`/`stbl` and return its raw trait form, or `nil` when absent.
xar_t15_nat_trait_form(TraitSym, Env, Stbl) ->
    case ((Stbl =:= nil orelse Stbl =:= []) orelse (TraitSym =:= nil orelse TraitSym =:= [])) of
        true -> nil;
        false ->
            Tkey = xar_resolve_trait_key_env(al_str(TraitSym), Env, Stbl),
            xar_trait_form_of(Tkey, Stbl)
    end.

%% Return the raw associated-type name symbols declared in a trait or impl form in source order.
xar_t15_nat_trait_assoc_names(Tf) ->
    case (Tf =:= nil orelse Tf =:= []) of
        true -> nil;
        false -> xar_map_list(xar_t15_assocs(Tf), fun(A) -> al_car(al_cdr(A)) end)
    end.

%% Look up the RHS type bound to associated type `assoc-raw` in `impl-form`, or `nil` if unbound.
xar_t15_nat_impl_assoc_binding(ImplForm, AssocRaw) ->
    Want = string:lowercase(al_str(AssocRaw)),
    xar_t15_nat_find_assoc_loop(xar_t15_assocs(ImplForm), Want).

%% Tail-recursive search over raw `(:type Name T)` impl entries.
% local
% -spec xar_t15_nat_find_assoc_loop(any(), string()) -> any().
xar_t15_nat_find_assoc_loop(As, Want) ->
    case (not (is_list(As) andalso As =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(As)) andalso
            al_pairp(al_cdr(al_car(As))) andalso
            al_pairp(al_cdr(al_cdr(al_car(As)))) andalso
            (string:lowercase(al_str(al_car(al_cdr(al_car(As))))) =:= Want)) of
            true -> al_nth(2, al_car(As));
            false -> xar_t15_nat_find_assoc_loop(al_cdr(As), Want)
        end
    end.

%% Extract lowercased generic variable names declared on a parameterized impl in declaration order.
xar_t15_nat_impl_cons_vars(F) ->
    xar_map_list(
        xar_impl_cons(F),
        fun(C) -> string:lowercase(al_str(case (is_list(C) andalso C =/= []) of
            true -> al_car(C);
            false -> C
        end)) end
    ).

%% Extract shorthand trait constraints `((Show a) ...)` from a parameterized impl's variable header.
xar_t15_nat_impl_cons_where(F) ->
    xar_t15_nat_cons_where_loop(xar_impl_cons(F), nil).

%% Tail-recursive collector expanding `(a Show Eq)` impl headers into `((Show a) (Eq a))`.
% local
xar_t15_nat_cons_where_loop(Cs, Acc) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Cs),
            xar_t15_nat_cons_where_loop(
                al_cdr(Cs),
                case ((is_list(C) andalso C =/= []) andalso al_pairp(al_cdr(C))) of
                    true -> xar_rev_append(xar_map_list(al_cdr(C), fun(Tr) -> [Tr, al_car(C)] end), Acc);
                    false -> Acc
                end
            )
    end.

%% Label one impl target position by its head identifier for witness and Erlang helper naming.
% -spec xar_t15_nat_pattern_label(any()) -> string().
xar_t15_nat_pattern_label(Ty) ->
    xar_label_ident(
        string:lowercase(al_str(case (is_list(Ty) andalso Ty =/= []) of
            true -> al_car(Ty);
            false -> Ty
        end))
    ).

%% Pair lowercased variable names with replacement type ASTs into a substitution map.
xar_t15_nat_zip_subst(Vars, Vals, Acc) ->
    case ((is_list(Vars) andalso Vars =/= []) andalso (is_list(Vals) andalso Vals =/= [])) of
        true ->
            xar_t15_nat_zip_subst(
                al_cdr(Vars),
                al_cdr(Vals),
                al_put(Acc, string:lowercase(al_str(al_car(Vars))), al_car(Vals))
            );
        false -> Acc
    end.

%% Substitute lowercased type variable symbols throughout a raw Alien type expression.
xar_t15_nat_subst_ty(Ty, Bs) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Ty;
        false -> case is_atom(Ty) of
            true -> al_map_get_or(Bs, string:lowercase(al_str(Ty)), Ty);
            false -> case (is_list(Ty) andalso Ty =/= []) of
                true -> al_cons(case is_atom(al_car(Ty)) of
    true -> al_car(Ty);
    false -> xar_t15_nat_subst_ty(al_car(Ty), Bs)
end, xar_map_list(al_cdr(Ty), fun(X) -> xar_t15_nat_subst_ty(X, Bs) end));
                false -> Ty
            end
        end
    end.

%% Locate the impl form matching `(trait, patterns)` in `stbl`, or `nil` when not declared locally.
xar_t15_nat_find_impl_for(Trait, Patterns, Env, Stbl) ->
    case ((Stbl =:= nil orelse Stbl =:= []) orelse (Trait =:= nil orelse Trait =:= [])) of
        true -> nil;
        false ->
            Tkey = xar_resolve_trait_key_env(al_str(Trait), Env, Stbl),
            Want = string:lowercase(xar_t15_witness_raw(Trait, Patterns)),
            xar_t15_nat_find_impl_loop(xar_trait_impls(Tkey, Stbl), Trait, Want)
    end.

%% Tail-recursive search over a trait's impl forms by canonical witness stem.
% local
% -spec xar_t15_nat_find_impl_loop(any(), any(), string()) -> any().
xar_t15_nat_find_impl_loop(Impls, Trait, Want) ->
    case (not (is_list(Impls) andalso Impls =/= [])) of
        true -> nil;
        false -> case (string:lowercase(xar_t15_witness_raw(Trait, xar_t15_impl_types(al_car(Impls)))) =:= Want) of
            true -> al_car(Impls);
            false -> xar_t15_nat_find_impl_loop(al_cdr(Impls), Trait, Want)
        end
    end.

%% Check whether an AST expression is a quoted keyword literal `':k` and return its symbol, else `nil`.
xar_t15_nat_quoted_kw(X) ->
    case ((is_list(X) andalso X =/= []) andalso
        (al_car(X) =:= quote) andalso
        al_pairp(al_cdr(X)) andalso
        is_atom(al_car(al_cdr(X))) andalso
        (al_len(al_str(al_car(al_cdr(X)))) > 1) andalso
        (al_at(al_str(al_car(al_cdr(X))), 0) =:= 58)) of
        true -> al_car(al_cdr(X));
        false -> nil
    end.

%% Render a T15 trait method name in exported Go PascalCase (`convert` -> `Convert`, `seq-head` -> `SeqHead`).
% -spec xar_t15_go_method_name(string(), any()) -> string().
xar_t15_go_method_name(Mraw, Kw) ->
    xar_go_field_name(Mraw, Kw).

%% Convert an underscore-separated witness stem (`Convert_i64_str`) into lowerCamelCase Go identifier (`convertI64Str`).
% local
% -spec xar_t15_go_camel_loop(string(), integer(), integer(), boolean(), any()) -> string().
xar_t15_go_camel_loop(S, I, N, CapNext, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Cc = al_at(S, I),
            case ((Cc =:= 95) orelse (Cc =:= 45)) of
                true -> xar_t15_go_camel_loop(S, al_wrap((I + 1)), N, (not (Acc =:= nil orelse Acc =:= [])), Acc);
                false -> case (Acc =:= nil orelse Acc =:= []) of
                    true -> Ch = case ((Cc >= 65) andalso (Cc =< 90)) of
                        true -> bytes_byte(al_wrap((Cc + 32)));
                        false -> bytes_byte(Cc)
                    end,
                    xar_t15_go_camel_loop(S, al_wrap((I + 1)), N, nil, al_cons(Ch, Acc));
                    false -> case (al_truthy(CapNext) andalso (Cc >= 97) andalso (Cc =< 122)) of
                        true -> xar_t15_go_camel_loop(S, al_wrap((I + 1)), N, nil, al_cons(xar_cap_cc(Cc), Acc));
                        false -> xar_t15_go_camel_loop(S, al_wrap((I + 1)), N, nil, al_cons(bytes_byte(Cc), Acc))
                    end
                end
            end
    end.

%% Build a collision-free Go witness struct identifier for a T15 impl (`Convert_i64_str` -> `convertI64Str`).
% -spec xar_t15_go_witness_name(any(), any(), any(), any()) -> string().
xar_t15_go_witness_name(Trait, Patterns, Kw, Stbl) ->
    Raw = xar_t15_witness_raw(Trait, Patterns),
    Cam = xar_t15_go_camel_loop(Raw, 0, al_len(Raw), nil, nil),
    xar_t11_fresh(xar_go_fix_head(Cam, Kw), Stbl).

%% Render a Go projection type `(Elem c)`, using in-scope trait assoc param or `:where` equality target before `ElemC`.
% -spec xar_t15_go_proj_type(any(), any(), any(), any(), any()) -> string().
xar_t15_go_proj_type(Ty, Kw, Env, Stbl, Tpset) ->
    Bound = case (Tpset =:= nil orelse Tpset =:= []) of
        true -> nil;
        false -> maps:get(string:lowercase(al_str(al_car(Ty))), Tpset, nil)
    end,
    Pname = xar_t15_projection_param(Ty),
    Eqm = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get("__t15_go_eqs", Stbl, nil)
    end,
    Rhs = case (Eqm =:= nil orelse Eqm =:= []) of
        true -> nil;
        false -> maps:get(Pname, Eqm, nil)
    end,
    case (not (Bound =:= nil orelse Bound =:= [])) of
        true -> Bound;
        false -> case (not (Rhs =:= nil orelse Rhs =:= [])) of
            true -> xar_go_render_type_tp(Rhs, Kw, Env, Stbl, Tpset);
            false -> Pname
        end
    end.

%% Render a Go interface constraint type `Trait[Arg1, ..., Assoc1, ...]` for a `:where` or impl bound.
% -spec xar_t15_go_constraint_type(any(), any(), any(), any(), any()) -> string().
xar_t15_go_constraint_type(C, Kw, Env, Stbl, Tpset) ->
    Tr = al_car(C),
    Cargs = al_cdr(C),
    Tname = xar_go_trait_name_in(al_str(Tr), Env, Stbl, Kw),
    Rargs = xar_strip_blk_cmts_list(xar_go_render_type_list(Cargs, Kw, Env, Stbl, Tpset, nil), nil),
    Tf = xar_t15_nat_trait_form(Tr, Env, Stbl),
    Assocs = xar_t15_nat_trait_assoc_names(Tf),
    Aparms = xar_map_list(Assocs, fun(A) -> xar_t15_go_proj_type(al_cons(A, Cargs), Kw, Env, Stbl, Tpset) end),
    All = xar_append_fast(Rargs, Aparms),
    case (All =:= nil orelse All =:= []) of
        true -> Tname;
        false -> (Tname ++ "[" ++ string_join(All, ", ") ++ "]")
    end.

%% Collect synthetic Go projection type parameters (`ElemC`, ...) introduced by `:where` constraints not fixed by `=`.
xar_t15_go_extra_proj_params(Cs, Env, Stbl, Eqm, Seen, Acc) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Cs),
            Tf = case ((is_list(C) andalso C =/= []) andalso (not (al_car(C) =:= '='))) of
                true -> xar_t15_nat_trait_form(al_car(C), Env, Stbl);
                false -> nil
            end,
            Assocs = xar_t15_nat_trait_assoc_names(Tf),
            {values, Seen2, Acc2} = xar_t15_go_add_proj_params(Assocs, al_cdr(C), Eqm, Seen, Acc),
            xar_t15_go_extra_proj_params(al_cdr(Cs), Env, Stbl, Eqm, Seen2, Acc2)
    end.

%% Append unseen, non-equated projection parameter names for one trait constraint.
% local
xar_t15_go_add_proj_params(Assocs, Cargs, Eqm, Seen, Acc) ->
    case (not (is_list(Assocs) andalso Assocs =/= [])) of
        true -> {values, Seen, Acc};
        false ->
            Pn = xar_t15_projection_param(al_cons(al_car(Assocs), Cargs)),
            case (maps:is_key(Pn, Eqm) orelse maps:is_key(Pn, Seen)) of
                true -> xar_t15_go_add_proj_params(al_cdr(Assocs), Cargs, Eqm, Seen, Acc);
                false -> xar_t15_go_add_proj_params(al_cdr(Assocs), Cargs, Eqm, al_put(Seen, Pn, true), al_cons(Pn, Acc))
            end
    end.

%% Build Go witness parameter names (`__xar_w0`, ...) and interface types for non-equality `:where` constraints.
% -spec xar_t15_go_dict_params(any(), any(), any(), any(), any(), integer(), any(), any()) -> any().
xar_t15_go_dict_params(Cs, Kw, Env, Stbl, Tpset, Idx, AccN, AccT) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> {values, lists:reverse(AccN), lists:reverse(AccT)};
        false ->
            C = al_car(Cs),
            Nm = ("__xar_w" ++ al_str(Idx)),
            Ty = xar_t15_go_constraint_type(C, Kw, Env, Stbl, Tpset),
            xar_t15_go_dict_params(
                al_cdr(Cs),
                Kw,
                Env,
                Stbl,
                Tpset,
                al_wrap((Idx + 1)),
                al_cons(Nm, AccN),
                al_cons(Ty, AccT)
            )
    end.

%% Compute extra Go projection type params, witness parameter names/types, and equality-annotated `stbl` for a `:where` header.
xar_t15_go_defun_where(Hdr, Tvars, Tpset, Env, Stbl) ->
    Cs = xar_t15_where(Hdr),
    case (Cs =:= nil orelse Cs =:= []) of
        true -> {values, Tvars, nil, nil, Stbl};
        false ->
            Kw = xar_env_kw(Env),
            Eqm = xar_t15_nat_eq_map(Cs, #{}),
            Stbl1 = al_put(case (Stbl =:= nil orelse Stbl =:= []) of
    true -> #{};
    false -> Stbl
end, "__t15_go_eqs", Eqm),
            Extras = xar_t15_go_extra_proj_params(Cs, Env, Stbl1, Eqm, #{}, nil),
            AllTvars = xar_append_fast(Tvars, Extras),
            Tcs = xar_t15_nat_non_eq_where(Cs),
            {values, Dnames, Dtypes} = xar_t15_go_dict_params(Tcs, Kw, Env, Stbl1, Tpset, 0, nil, nil),
            {values, AllTvars, Dnames, Dtypes, Stbl1}
    end.

%% Bind Go dictionary parameter names into an environment's local `rmap` and `used` sets.
xar_t15_go_bind_dicts_env(Dnames, Env) ->
    case (not (is_list(Dnames) andalso Dnames =/= [])) of
        true -> Env;
        false ->
            Dn = al_car(Dnames),
            Nrm = al_put(xar_env_rmap(Env), Dn, Dn),
            Nused = al_put(xar_env_used(Env), Dn, true),
            Env2 = al_vec([
                Nrm,
                Nused,
                xar_env_kw(Env),
                xar_env_curmod(Env),
                xar_env_aliases(Env),
                xar_env_unqual(Env)
            ]),
            xar_t15_go_bind_dicts_env(al_cdr(Dnames), Env2)
    end.

%% Bind Go witness struct fields (`__xar_w0` -> `__xar_self.__xar_w0`) into `env` for parameterized impl methods.
% local
xar_t15_go_bind_self_dicts(Dnames, Env) ->
    case (not (is_list(Dnames) andalso Dnames =/= [])) of
        true -> Env;
        false ->
            Dn = al_car(Dnames),
            Nrm = al_put(xar_env_rmap(Env), Dn, ("__xar_self." ++ Dn)),
            Env2 = al_vec([
                Nrm,
                xar_env_used(Env),
                xar_env_kw(Env),
                xar_env_curmod(Env),
                xar_env_aliases(Env),
                xar_env_unqual(Env)
            ]),
            xar_t15_go_bind_self_dicts(al_cdr(Dnames), Env2)
    end.

%% Emit PascalCase method signatures for a Go Wave-T15 trait interface.
% local
% -spec xar_t15_go_trait_methods(any(), any(), any(), any(), any(), any()) -> string().
xar_t15_go_trait_methods(Ms, Env, Stbl, Kw, Tpset, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            {values, Mraw, Params, HasRet, Ret} = xar_trait_method_parts(al_car(Ms)),
            xar_t15_go_trait_methods(
                al_cdr(Ms),
                Env,
                Stbl,
                Kw,
                Tpset,
                al_cons(("\t" ++ xar_t15_go_method_name(Mraw, Kw) ++ "(" ++ xar_go_sig_params(Params, Env, Stbl, Kw, Tpset, nil) ++ ") " ++ case al_truthy(HasRet) of
                    true -> xar_go_render_ret_type_tp(Ret, Kw, Env, Stbl, Tpset);
                    false -> "any"
                end ++ "\n"), Acc)
            )
    end.

%% Format supertrait interface embeddings for a Go T15 trait, commenting out duplicate-method embeds that Go rejects.
% local
% -spec xar_t15_go_trait_supers(any(), any(), any(), any(), any(), any(), any()) -> string().
xar_t15_go_trait_supers(Supers, Env, Stbl, Kw, Tpset, SeenMs, Acc) ->
    case (not (is_list(Supers) andalso Supers =/= [])) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Sup = al_car(Supers),
            Stype = xar_t15_go_constraint_type(Sup, Kw, Env, Stbl, Tpset),
            Stf = xar_t15_nat_trait_form(al_car(Sup), Env, Stbl),
            Mlows = case (Stf =:= nil orelse Stf =:= []) of
                true -> nil;
                false -> xar_map_list(xar_trait_methods(Stf), fun(M) -> string:lowercase(al_str(al_car(M))) end)
            end,
            Clash = xar_t15_go_any_seen_p(Mlows, SeenMs),
            Seen2 = case al_truthy(Clash) of
                true -> SeenMs;
                false -> xar_t15_go_add_seen(Mlows, SeenMs)
            end,
            Line = case al_truthy(Clash) of
                true -> ("\t// super: " ++ Stype ++ "\n");
                false -> ("\t" ++ Stype ++ "\n")
            end,
            xar_t15_go_trait_supers(al_cdr(Supers), Env, Stbl, Kw, Tpset, Seen2, al_cons(Line, Acc))
    end.

%% Check whether any method name in `ms` is already present in `seen`.
% local
% -spec xar_t15_go_any_seen_p(any(), any()) -> boolean().
xar_t15_go_any_seen_p(Ms, Seen) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> nil;
        false -> case maps:is_key(al_car(Ms), Seen) of
            true -> true;
            false -> xar_t15_go_any_seen_p(al_cdr(Ms), Seen)
        end
    end.

%% Record a list of lowercased method names into `seen`.
% local
xar_t15_go_add_seen(Ms, Seen) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> Seen;
        false -> xar_t15_go_add_seen(al_cdr(Ms), al_put(Seen, al_car(Ms), true))
    end.

%% Render a Wave-T15 trait (multi-param or associated-type) as a parameterized Go interface.
% -spec xar_t15_go_render_trait(any(), any(), any()) -> string().
xar_t15_go_render_trait(F, Env, Stbl) ->
    {values, Traw, _Tyvar} = xar_trait_hdr(F),
    Kw = xar_env_kw(Env),
    Tname = xar_go_trait_name_in(Traw, Env, Stbl, Kw),
    Tps = xar_map_list(xar_t15_trait_params(F), fun(P) -> string:lowercase(al_str(P)) end),
    As = xar_map_list(xar_t15_nat_trait_assoc_names(F), fun(A) -> string:lowercase(al_str(A)) end),
    AllRaw = xar_append_fast(Tps, As),
    {values, Tvars, Tpset} = xar_disambig_tparams(AllRaw, Kw, true),
    StblTp = xar_stbl_with_tpset(Stbl, Tpset),
    Tdecl = xar_go_fmt_tparams_decl(Tvars, nil),
    Sups = xar_t15_go_trait_supers(xar_trait_supers(F), Env, StblTp, Kw, Tpset, #{}, nil),
    Body = xar_t15_go_trait_methods(xar_trait_methods(F), Env, StblTp, Kw, Tpset, nil),
    ("// Alien trait " ++ Tname ++ xar_go_fmt_tparams_use(Tvars) ++ "\n" ++ "type " ++ Tname ++ Tdecl ++ " interface {\n" ++ Sups ++ Body ++ "}\n\n").

%% Render one T15 impl member directly as a Go method on the witness struct receiver.
% local
% -spec xar_t15_go_render_impl_method(any(), string(), any(), any(), any()) -> string().
xar_t15_go_render_impl_method(D, Recv, Dnames, Env0, Stbl) ->
    Kw = xar_env_kw(Env0),
    Mname = xar_t15_go_method_name(xar_impl_member_name(D), Kw),
    Params = al_car(al_cdr(al_cdr(D))),
    Rest = al_cdr(al_cdr(al_cdr(D))),
    ModCtx = xar_env_to_mod_ctx(Env0),
    Tpset = xar_eff_tpset(nil, Stbl),
    {values, HasRet, RawRet, _Hc, _Cs, Reqs0, Ens0, Decs, Body} = xar_split_defun_parts_ev(Rest, nil),
    {values, RetTyExpr, HasRpred, Rpred} = case al_truthy(HasRet) of
        true -> xar_split_ret_refinement_tp(RawRet, Stbl, Tpset, ModCtx);
        false -> {values, nil, nil, nil}
    end,
    {values, Pnames, Ptypes, HasRest, ParamReqs, _Uniq, Env1Raw} = xar_go_bind_params(Params, nil, Env0, Stbl),
    Env1 = xar_t15_go_bind_self_dicts(Dnames, Env1Raw),
    StblFn0 = xar_go_record_param_types(Pnames, Ptypes, Stbl),
    StblFn = xar_t15_go_record_param_atys(Pnames, Params, StblFn0),
    Reqs = xar_append_fast(ParamReqs, Reqs0),
    Ens = case al_truthy(HasRpred) of
        true -> al_cons(Rpred, Ens0);
        false -> Ens0
    end,
    InferredMv = case al_truthy(HasRet) of
        true -> 0;
        false -> xar_go_body_values_arity(Body)
    end,
    MultiRet = case case al_truthy(HasRet) of true -> xar_go_multi_ret_ty_p(RetTyExpr); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (InferredMv >= 2)
    end,
    RetAnn = case al_truthy(HasRet) of
        true -> xar_go_render_ret_type_tp(RetTyExpr, Kw, Env1, StblFn, Tpset);
        false -> case (InferredMv >= 2) of
            true -> xar_go_any_tuple(InferredMv, nil);
            false -> "any"
        end
    end,
    RetMode = case ((RetAnn =:= "any") orelse (al_len(RetAnn) =:= 0)) of
        true -> "ret";
        false -> "ret-typed"
    end,
    StblBody = case ((RetMode =:= "ret-typed") andalso (not al_truthy(MultiRet))) of
        true -> al_put(StblFn, "__go_cur_ret_ty", RetAnn);
        false -> al_put(StblFn, "__go_cur_ret_ty", nil)
    end,
    RetSp = case (al_len(RetAnn) =:= 0) of
        true -> "";
        false -> (" " ++ RetAnn)
    end,
    DecS = xar_go_render_contract_comments(Decs, "decreases", Env1, StblFn, nil),
    ReqS = xar_go_render_contract_asserts(Reqs, "requires", Env1, StblFn, nil),
    Pstr = xar_go_fmt_params(Pnames, Ptypes, HasRest, nil),
    Bstr = xar_go_render_stmts(Body, RetMode, 1, Env1, StblBody, MultiRet, nil),
    ("func (" ++ Recv ++ ") " ++ Mname ++ "(" ++ Pstr ++ ")" ++ RetSp ++ " {\n" ++ DecS ++ ReqS ++ case (Ens =:= nil orelse Ens =:= []) of
    true -> "";
    false -> xar_go_render_contract_comments(Ens, "ensures", Env1, StblFn, nil)
end ++ Bstr ++ "}\n\n").

%% Render all methods of a Go T15 witness struct in declaration order.
% local
% -spec xar_t15_go_render_impl_methods(any(), string(), any(), any(), any(), any()) -> string().
xar_t15_go_render_impl_methods(Ds, Recv, Dnames, Env, Stbl, Acc) ->
    case (not (is_list(Ds) andalso Ds =/= [])) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xar_t15_go_render_impl_methods(
                al_cdr(Ds),
                Recv,
                Dnames,
                Env,
                Stbl,
                al_cons(xar_t15_go_render_impl_method(al_car(Ds), Recv, Dnames, Env, Stbl), Acc)
            )
    end.

%% Render `// type Elem = int64` comments for an impl's associated type bindings in Go.
% local
% -spec xar_t15_go_assoc_comments(any(), any(), any(), any(), any(), any()) -> string().
xar_t15_go_assoc_comments(As, Kw, Env, Stbl, Tpset, Acc) ->
    case (not (is_list(As) andalso As =/= [])) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            A = al_car(As),
            Anm = xar_go_pascal_ident(al_str(al_car(al_cdr(A))), Kw),
            Aty = xar_go_render_type_tp(al_nth(2, A), Kw, Env, Stbl, Tpset),
            xar_t15_go_assoc_comments(
                al_cdr(As),
                Kw,
                Env,
                Stbl,
                Tpset,
                al_cons(("// type " ++ Anm ++ " = " ++ xar_sanitize_comment(Aty, nil) ++ "\n"), Acc)
            )
    end.

%% Format dictionary fields inside a parameterized Go witness struct.
% local
% -spec xar_t15_go_dict_fields(any(), any(), any()) -> string().
xar_t15_go_dict_fields(Dnames, Dtypes, Acc) ->
    case (not (is_list(Dnames) andalso Dnames =/= [])) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xar_t15_go_dict_fields(
                al_cdr(Dnames),
                al_cdr(Dtypes),
                al_cons(("\t" ++ al_car(Dnames) ++ " " ++ al_car(Dtypes) ++ "\n"), Acc)
            )
    end.

%% Render a Wave-T15 impl in Go as a witness struct with methods and a compile-time interface check.
% -spec xar_t15_go_render_impl(any(), any(), any()) -> string().
xar_t15_go_render_impl(F, Env, Stbl) ->
    Kw = xar_env_kw(Env),
    Trait = xar_t15_impl_trait(F),
    Patterns = xar_t15_impl_types(F),
    Tname = xar_go_trait_name_in(al_str(Trait), Env, Stbl, Kw),
    Wname = xar_t15_go_witness_name(Trait, Patterns, Kw, Stbl),
    Ivars = xar_t15_nat_impl_cons_vars(F),
    Icons = xar_t15_nat_impl_cons_where(F),
    Tf = xar_t15_nat_trait_form(Trait, Env, Stbl),
    {values, Tvars0, Tpset} = xar_disambig_tparams(Ivars, Kw, true),
    StblIp = xar_stbl_with_tpset(Stbl, Tpset),
    Extras = xar_t15_go_extra_proj_params(Icons, Env, StblIp, #{}, #{}, nil),
    Tvars = xar_append_fast(Tvars0, Extras),
    {values, Dnames, Dtypes} = xar_t15_go_dict_params(Icons, Kw, Env, StblIp, Tpset, 0, nil, nil),
    Tdecl = xar_go_fmt_tparams_decl(Tvars, nil),
    Tuse = xar_go_fmt_tparams_use(Tvars),
    Recv = case (Dnames =:= nil orelse Dnames =:= []) of
        true -> (Wname ++ Tuse);
        false -> ("__xar_self " ++ Wname ++ Tuse)
    end,
    Sdef = case (Dnames =:= nil orelse Dnames =:= []) of
        true -> ("type " ++ Wname ++ Tdecl ++ " struct{}\n\n");
        false -> ("type " ++ Wname ++ Tdecl ++ " struct {\n" ++ xar_t15_go_dict_fields(Dnames, Dtypes, nil) ++ "}\n\n")
    end,
    Acmt = xar_t15_go_assoc_comments(xar_t15_assocs(F), Kw, Env, StblIp, Tpset, nil),
    Mcode = xar_t15_go_render_impl_methods(xar_impl_members(F), Recv, Dnames, Env, StblIp, nil),
    Conf = case ((Tf =:= nil orelse Tf =:= []) orelse (not (Tvars =:= nil orelse Tvars =:= []))) of
        true -> "";
        false ->
            Ptys = xar_strip_blk_cmts_list(xar_go_render_type_list(Patterns, Kw, Env, StblIp, Tpset, nil), nil),
            Atys = xar_map_list(
                xar_t15_nat_trait_assoc_names(Tf),
                fun(A) -> B = xar_t15_nat_impl_assoc_binding(F, A),
                    case (B =:= nil orelse B =:= []) of
                        true -> "any";
                        false -> xar_strip_blk_cmts(xar_go_render_type_tp(B, Kw, Env, StblIp, Tpset))
                    end end
            ),
            All = xar_append_fast(Ptys, Atys),
            ("var _ " ++ Tname ++ "[" ++ string_join(All, ", ") ++ "] = " ++ Wname ++ "{}\n\n")
    end,
    ("// Alien impl (" ++ Tname ++ " " ++ xar_sanitize_comment(string_join(xar_map_list(Patterns, 'xar-ty-expr-label'), " "), nil) ++ ")\n" ++ Acmt ++ Sdef ++ Mcode ++ Conf).

%% Compute the concrete Go interface type `Trait[Tuple..., Assocs...]` for wrapping a witness argument.
% local
% -spec xar_t15_go_iface_for_meta(any(), any(), any()) -> string().
xar_t15_go_iface_for_meta(Meta, Env, Stbl) ->
    Kw = xar_env_kw(Env),
    Trait = al_car(Meta),
    Patterns = al_car(al_cdr(Meta)),
    Tuple = al_nth(2, Meta),
    ImplTypes = al_nth(3, Meta),
    Tname = xar_go_trait_name_in(al_str(Trait), Env, Stbl, Kw),
    Ttys = xar_strip_blk_cmts_list(xar_go_render_type_list(Tuple, Kw, Env, Stbl, nil, nil), nil),
    Tf = xar_t15_nat_trait_form(Trait, Env, Stbl),
    Assocs = xar_t15_nat_trait_assoc_names(Tf),
    ImplF = case (Assocs =:= nil orelse Assocs =:= []) of
        true -> nil;
        false -> xar_t15_nat_find_impl_for(Trait, Patterns, Env, Stbl)
    end,
    Bs = case ((not (ImplF =:= nil orelse ImplF =:= [])) andalso
        (not (ImplTypes =:= nil orelse ImplTypes =:= []))) of
        true -> xar_t15_nat_zip_subst(xar_t15_nat_impl_cons_vars(ImplF), ImplTypes, #{});
        false -> nil
    end,
    Atys = xar_map_list(
        Assocs,
        fun(A) -> B = case (ImplF =:= nil orelse ImplF =:= []) of
                true -> nil;
                false -> xar_t15_nat_impl_assoc_binding(ImplF, A)
            end,
            case (B =:= nil orelse B =:= []) of
                true -> xar_t15_go_proj_type(al_cons(A, Tuple), Kw, Env, Stbl, nil);
                false -> xar_strip_blk_cmts(xar_go_render_type_tp(xar_t15_nat_subst_ty(B, Bs), Kw, Env, Stbl, nil))
            end end
    ),
    All = xar_append_fast(Ttys, Atys),
    case (All =:= nil orelse All =:= []) of
        true -> Tname;
        false -> (Tname ++ "[" ++ string_join(All, ", ") ++ "]")
    end.

%% Render a Go witness expression from a `__xar_t15_call` / `__xar_t15_generic` metadata tuple.
% -spec xar_t15_go_witness_expr(any(), any(), any(), boolean()) -> string().
xar_t15_go_witness_expr(Meta, Env, Stbl, WrapIface) ->
    Kw = xar_env_kw(Env),
    Trait = al_car(Meta),
    Patterns = al_car(al_cdr(Meta)),
    ImplTypes = al_nth(3, Meta),
    Dict = al_nth(4, Meta),
    case (not (Dict =:= nil orelse Dict =:= [])) of
        true -> xar_go_env_lookup(al_str(Dict), Env, Stbl);
        false ->
            Tf = xar_t15_nat_trait_form(Trait, Env, Stbl),
            IsT15 = case xar_t15_trait_p(Tf) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    al_pairp(al_cdr(Patterns))
            end,
            Wname = case al_truthy(IsT15) of
                true -> xar_t15_go_witness_name(Trait, Patterns, Kw, Stbl);
                false ->
                    xar_t11_fresh(
                        xar_go_fix_head(
                            (xar_go_trait_name_in(al_str(Trait), Env, Stbl, Kw) ++ xar_go_pascal_ident(xar_go_impl_ty_label(al_car(Patterns), Env, Stbl), Kw)),
                            Kw
                        ),
                        Stbl
                    )
            end,
            Targs = case (ImplTypes =:= nil orelse ImplTypes =:= []) of
                true -> "";
                false ->
                    ("[" ++ string_join(
    xar_strip_blk_cmts_list(xar_go_render_type_list(ImplTypes, Kw, Env, Stbl, nil, nil), nil),
    ", "
) ++ "]")
            end,
            Wits = case (xar_proper_list_len(Meta) >= 7) of
                true -> al_nth(6, Meta);
                false -> nil
            end,
            Wstrs = case (Wits =:= nil orelse Wits =:= []) of
                true -> nil;
                false -> xar_map_list(Wits, fun(W) -> xar_t15_go_witness_expr(W, Env, Stbl, nil) end)
            end,
            Lit = (Wname ++ Targs ++ "{" ++ string_join(Wstrs, ", ") ++ "}"),
            case al_truthy(WrapIface) of
                true -> (xar_t15_go_iface_for_meta(Meta, Env, Stbl) ++ "(" ++ Lit ++ ")");
                false -> Lit
            end
    end.

%% Render a Go expression adapted to an expected Go type string (`struct{ Head ... }` for `cons`, `[]T{...}` for `list`/`vec`).
% -spec xar_t15_go_render_typed_arg(any(), string(), any(), any()) -> string().
xar_t15_go_render_typed_arg(Arg, Gty, Env, Stbl) ->
    Gc = xar_strip_blk_cmts(Gty),
    case (al_truthy(string_eq_at(Gc, 0, "struct{ Head ")) andalso
        (is_list(Arg) andalso Arg =/= []) andalso
        is_atom(al_car(Arg)) andalso
        (al_str(al_car(Arg)) =:= "cons") andalso
        (xar_proper_list_len(al_cdr(Arg)) =:= 2)) of
        true -> (Gc ++ "{Head: " ++ xar_go_render_expr(al_car(al_cdr(Arg)), Env, Stbl) ++ ", Tail: " ++ xar_go_render_expr(al_car(al_cdr(al_cdr(Arg))), Env, Stbl) ++ "}");
        false -> case (al_truthy(string_eq_at(Gc, 0, "[]")) andalso
            (not (Gc =:= "[]any")) andalso
            (is_list(Arg) andalso Arg =/= []) andalso
            is_atom(al_car(Arg)) andalso
            ((al_str(al_car(Arg)) =:= "list") orelse
                (al_str(al_car(Arg)) =:= "vec") orelse
                (al_str(al_car(Arg)) =:= "__xa_vec_lit"))) of
            true -> Vals = xar_go_render_expr_list(al_cdr(Arg), Env, Stbl, nil),
            xar_fmt_delim((Gc ++ "{"), "}", Vals, "\t", true, 96);
            false -> xar_go_render_expr(Arg, Env, Stbl)
        end
    end.

%% Render a list of Go call arguments against optional expected Go type strings.
% local
xar_t15_go_render_typed_args(Args, Gtys, Env, Stbl, Acc) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Gt = case (is_list(Gtys) andalso Gtys =/= []) of
                true -> al_car(Gtys);
                false -> nil
            end,
            S = case (is_list(Gt) andalso (al_len(Gt) > 0)) of
                true -> xar_t15_go_render_typed_arg(al_car(Args), Gt, Env, Stbl);
                false -> xar_go_render_expr(al_car(Args), Env, Stbl)
            end,
            xar_t15_go_render_typed_args(
                al_cdr(Args),
                case (is_list(Gtys) andalso Gtys =/= []) of
                    true -> al_cdr(Gtys);
                    false -> nil
                end,
                Env,
                Stbl,
                al_cons(S, Acc)
            )
    end.

%% Look up the declaring trait method's formal parameter types substituted with the call's `tuple`.
xar_t15_nat_method_formal_tys(Trait, Tuple, Method, Env, Stbl) ->
    Tf = xar_t15_nat_trait_form(Trait, Env, Stbl),
    Mlow = string:lowercase(al_str(Method)),
    Decls = case (Tf =:= nil orelse Tf =:= []) of
        true -> nil;
        false -> xar_filter(xar_trait_methods(Tf), fun(D) -> (string:lowercase(al_str(al_car(D))) =:= Mlow) end)
    end,
    case (Decls =:= nil orelse Decls =:= []) of
        true -> nil;
        false ->
            {values, _Mr, Params, _Hr, _Rt} = xar_trait_method_parts(al_car(Decls)),
            Bs = xar_t15_nat_zip_subst(xar_t15_trait_params(Tf), Tuple, #{}),
            xar_map_list(
                Params,
                fun(P) -> {values, _Ps, HasTy, Ty} = xar_split_typed_item(P),
                    case al_truthy(HasTy) of
                        true -> xar_t15_nat_subst_ty(Ty, Bs);
                        false -> nil
                    end end
            )
    end.

%% Render a `(__xar_t15_call meta method arg...)` expression in Go via the resolved witness receiver.
% -spec xar_t15_go_render_call(any(), any(), any()) -> string().
xar_t15_go_render_call(Args, Env, Stbl) ->
    Meta = al_car(Args),
    Method = al_car(al_cdr(Args)),
    Cargs = al_cdr(al_cdr(Args)),
    Kw = xar_env_kw(Env),
    Trait = al_car(Meta),
    Patterns = al_car(al_cdr(Meta)),
    Tuple = al_nth(2, Meta),
    Tf = xar_t15_nat_trait_form(Trait, Env, Stbl),
    IsT15 = case xar_t15_trait_p(Tf) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            al_pairp(al_cdr(Patterns))
    end,
    Wexpr = xar_t15_go_witness_expr(Meta, Env, Stbl, nil),
    Mname = case al_truthy(IsT15) of
        true -> xar_t15_go_method_name(al_str(Method), Kw);
        false -> xar_go_sanitize_ident(al_str(Method), Kw)
    end,
    Ftys = xar_t15_nat_method_formal_tys(Trait, Tuple, Method, Env, Stbl),
    Gtys = xar_map_list(
        Ftys,
        fun(Ty) -> case (Ty =:= nil orelse Ty =:= []) of
                true -> "";
                false -> xar_go_render_type_tp(Ty, Kw, Env, Stbl, nil)
            end end
    ),
    Vals = xar_t15_go_render_typed_args(Cargs, Gtys, Env, Stbl, nil),
    (Wexpr ++ "." ++ Mname ++ "(" ++ string_join(Vals, ", ") ++ ")").

%% Build a type-variable substitution map for a `:where`-constrained callee from its witness `dinfos`.
% local
xar_t15_nat_generic_subst(WhereCs, Dinfos, Bs) ->
    case ((not (is_list(WhereCs) andalso WhereCs =/= [])) orelse
        (not (is_list(Dinfos) andalso Dinfos =/= []))) of
        true -> Bs;
        false ->
            C = al_car(WhereCs),
            Di = al_car(Dinfos),
            Tuple = al_nth(2, Di),
            xar_t15_nat_generic_subst(
                al_cdr(WhereCs),
                al_cdr(Dinfos),
                xar_t15_nat_zip_subst(al_cdr(C), Tuple, Bs)
            )
    end.

%% Render a `(__xar_t15_generic fn dict-infos orig-args...)` call in Go, injecting interface-typed witnesses first.
% -spec xar_t15_go_render_generic(any(), any(), any()) -> string().
xar_t15_go_render_generic(Args, Env, Stbl) ->
    Fn = al_car(Args),
    Dinfos = al_car(al_cdr(Args)),
    Oargs = al_cdr(al_cdr(Args)),
    Kw = xar_env_kw(Env),
    Wexprs = xar_map_list(Dinfos, fun(Di) -> xar_t15_go_witness_expr(Di, Env, Stbl, true) end),
    Cm = xar_env_curmod(Env),
    Low = string:lowercase(al_str(Fn)),
    Ptys = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false ->
            case case (Cm =:= nil orelse Cm =:= []) of
                true -> nil;
                false -> maps:get(("__go_fn_ptys_" ++ Cm ++ "/" ++ Low), Stbl, nil)
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    maps:get(("__go_fn_ptys_" ++ Low), Stbl, nil)
            end
    end,
    Wcs = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false ->
            case case (Cm =:= nil orelse Cm =:= []) of
                true -> nil;
                false -> maps:get(("__go_fn_where_" ++ Cm ++ "/" ++ Low), Stbl, nil)
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    maps:get(("__go_fn_where_" ++ Low), Stbl, nil)
            end
    end,
    Bs = xar_t15_nat_generic_subst(xar_t15_nat_non_eq_where(Wcs), Dinfos, #{}),
    Gtys = xar_map_list(
        Ptys,
        fun(Ty) -> case (Ty =:= nil orelse Ty =:= []) of
                true -> "";
                false -> xar_go_render_type_tp(xar_t15_nat_subst_ty(Ty, Bs), Kw, Env, Stbl, nil)
            end end
    ),
    Vals = xar_t15_go_render_typed_args(Oargs, Gtys, Env, Stbl, nil),
    FnStr = xar_go_env_lookup(al_str(Fn), Env, Stbl),
    xar_fmt_delim((FnStr ++ "("), ")", xar_append_fast(Wexprs, Vals), "\t", true, 96).

%% Record raw Alien parameter types in `stbl` so Go record `get` / `get-or` calls know their field types.
xar_t15_go_record_param_atys(Pnames, RawParams, Stbl) ->
    case ((not (is_list(Pnames) andalso Pnames =/= [])) orelse
        (not (is_list(RawParams) andalso RawParams =/= [])) orelse
        (Stbl =:= nil orelse Stbl =:= [])) of
        true -> Stbl;
        false -> case (is_atom(al_car(RawParams)) andalso (string:lowercase(al_str(al_car(RawParams))) =:= "&rest")) of
            true -> xar_t15_go_record_param_atys(Pnames, al_cdr(RawParams), Stbl);
            false -> {values, _Ps, HasTy, Ty, _Hp, _Pr} = xar_split_typed_param(al_car(RawParams)),
            Nm = al_car(Pnames),
            xar_t15_go_record_param_atys(
                al_cdr(Pnames),
                al_cdr(RawParams),
                case (al_truthy(HasTy) andalso (not (Nm =:= "_"))) of
                    true -> al_put(Stbl, ("__go_aty_" ++ Nm), Ty);
                    false -> Stbl
                end
            )
        end
    end.

%% Infer the concrete Go type of a record `get` / `get-or` call when the receiver is a known record binding.
% -spec xar_t15_go_record_op_ty(string(), any(), any(), any()) -> any().
xar_t15_go_record_op_ty(Hn, Args, Env, Stbl) ->
    case ((Stbl =:= nil orelse Stbl =:= []) orelse
        (not (is_list(Args) andalso Args =/= [])) orelse
        (not al_pairp(al_cdr(Args))) orelse
        (not is_atom(al_car(Args)))) of
        true -> nil;
        false ->
            Vnm = xar_go_env_lookup(al_str(al_car(Args)), Env, Stbl),
            Aty = maps:get(("__go_aty_" ++ Vnm), Stbl, nil),
            Info = case (Aty =:= nil orelse Aty =:= []) of
                true -> nil;
                false -> xar_t15_record_info(Aty, Env, Stbl)
            end,
            KwSym = case (Info =:= nil orelse Info =:= []) of
                true -> nil;
                false -> xar_t15_nat_quoted_kw(al_car(al_cdr(Args)))
            end,
            Fld = case (KwSym =:= nil orelse KwSym =:= []) of
                true -> nil;
                false -> xar_t15_record_field(Info, KwSym)
            end,
            case (Fld =:= nil orelse Fld =:= []) of
                true -> nil;
                false ->
                    Ft = xar_t15_record_field_type(Fld),
                    Opt = xar_t15_record_optional_p(Fld),
                    IsGet = xar_str_eq2(Hn, "get", "map-get"),
                    DefNil = ((not al_truthy(IsGet)) andalso
                        al_pairp(al_cdr(al_cdr(Args))) andalso
                        al_null(al_car(al_cdr(al_cdr(Args))))),
                    ResTy = case (al_truthy(Opt) andalso
                        (al_truthy(IsGet) orelse al_truthy(DefNil)) andalso
                        (not al_truthy(xar_ty_opt_p(Ft)))) of
                        true -> ['?', Ft];
                        false -> Ft
                    end,
                    Gty = xar_strip_blk_cmts(xar_go_render_type_tp(ResTy, xar_env_kw(Env), Env, Stbl, nil)),
                    case ((Gty =:= "any") orelse (al_len(Gty) =:= 0)) of
                        true -> nil;
                        false -> Gty
                    end
            end
    end.

%% Render a Go `get` / `map-get` / `get-or` / `map-get-or` call, supporting typed `map[K]V` reads and `alNarrow[T]` for records.
% -spec xar_t15_go_render_map_read(string(), any(), any(), any()) -> string().
xar_t15_go_render_map_read(Hn, Args, Env, Stbl) ->
    IsGet = xar_str_eq2(Hn, "get", "map-get"),
    Vals = xar_go_render_expr_list(Args, Env, Stbl, nil),
    Lt = case (al_truthy(IsGet) andalso
        (is_list(Args) andalso Args =/= []) andalso
        is_atom(al_car(Args)) andalso
        (not (Stbl =:= nil orelse Stbl =:= []))) of
        true -> maps:get(("__go_ltype_" ++ xar_go_env_lookup(al_str(al_car(Args)), Env, Stbl)), Stbl, nil);
        false -> nil
    end,
    LtC = case is_list(Lt) of
        true -> xar_strip_blk_cmts(Lt);
        false -> ""
    end,
    case (al_truthy(string_eq_at(LtC, 0, "map[")) andalso (not (LtC =:= "map[any]any"))) of
        true -> (al_car(Vals) ++ "[" ++ al_car(al_cdr(Vals)) ++ "]");
        false ->
            Helper = case al_truthy(IsGet) of
                true -> "alGet";
                false -> "alMapGetOr"
            end,
            Base = (Helper ++ "(" ++ string_join(Vals, ", ") ++ ")"),
            Gty = xar_t15_go_record_op_ty(Hn, Args, Env, Stbl),
            case (Gty =:= nil orelse Gty =:= []) of
                true -> Base;
                false -> ("alNarrow[" ++ Gty ++ "](" ++ Base ++ ")")
            end
    end.

%% Narrow a Go tail return expression for typed pairs, typed maps, optional pointers (`*T`), slice heads, and map ops.
% -spec xar_t15_go_render_ret_hook(any(), string(), any(), any()) -> any().
xar_t15_go_render_ret_hook(Expr, Rty, Env, Stbl) ->
    RtyC = xar_strip_blk_cmts(Rty),
    case (al_truthy(string_eq_at(RtyC, 0, "struct{ Head ")) andalso
        (is_list(Expr) andalso Expr =/= []) andalso
        is_atom(al_car(Expr)) andalso
        (al_str(al_car(Expr)) =:= "cons") andalso
        (xar_proper_list_len(al_cdr(Expr)) =:= 2)) of
        true -> (RtyC ++ "{Head: " ++ xar_go_render_expr(al_car(al_cdr(Expr)), Env, Stbl) ++ ", Tail: " ++ xar_go_render_expr(al_car(al_cdr(al_cdr(Expr))), Env, Stbl) ++ "}");
        false -> case (al_truthy(string_eq_at(RtyC, 0, "map[")) andalso
            (not (RtyC =:= "map[any]any")) andalso
            (is_list(Expr) andalso Expr =/= []) andalso
            is_atom(al_car(Expr)) andalso
            (al_str(al_car(Expr)) =:= "map")) of
            true -> case al_null(al_cdr(Expr)) of
                true -> (RtyC ++ "{}");
                false ->
                    Vals = xar_go_render_expr_list(al_cdr(Expr), Env, Stbl, nil),
                    Pairs = xar_go_render_map_pairs(Vals, nil),
                    xar_fmt_delim((RtyC ++ "{"), "}", Pairs, "\t", true, 96)
            end;
            false -> case (is_atom(Expr) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
                true -> Vnm = xar_go_env_lookup(al_str(Expr), Env, Stbl),
                Lt = maps:get(("__go_ltype_" ++ Vnm), Stbl, nil),
                case (is_list(Lt) andalso (Lt =:= ("*" ++ RtyC))) of
                    true -> ("*" ++ Vnm);
                    false -> nil
                end;
                false -> case (al_truthy(string_eq_at(RtyC, 0, "*")) andalso
                    (is_list(Expr) andalso Expr =/= []) andalso
                    is_atom(al_car(Expr)) andalso
                    (al_str(al_car(Expr)) =:= "car") andalso
                    (xar_proper_list_len(al_cdr(Expr)) =:= 1) andalso
                    is_atom(al_car(al_cdr(Expr))) andalso
                    (not (Stbl =:= nil orelse Stbl =:= [])) andalso
                    al_truthy(begin
                        Lt_1 = maps:get(("__go_ltype_" ++ xar_go_env_lookup(al_str(al_car(al_cdr(Expr))), Env, Stbl)), Stbl, nil),
                        case is_list(Lt_1) of true -> string_eq_at(Lt_1, 0, "[]"); false -> nil end
                    end)) of
                    true -> ("alSliceHeadOpt(" ++ xar_go_render_expr(al_car(al_cdr(Expr)), Env, Stbl) ++ ")");
                    false -> case ((al_len(RtyC) > 0) andalso
                        (not (RtyC =:= "any")) andalso
                        (is_list(Expr) andalso Expr =/= []) andalso
                        is_atom(al_car(Expr)) andalso
                        al_truthy(begin
                            Hn = al_str(al_car(Expr)),
                            case xar_str_eq2(Hn, "get", "map-get") of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case xar_str_eq2(Hn, "get-or", "map-get-or") of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            case xar_str_eq2(Hn, "put", "map-put") of
                                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                _ ->
                                                    case xar_str_eq2(Hn, "del", "map-del") of
                                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                        _ ->
                                                            case al_truthy(string_eq_at(RtyC, 0, "*")) of
                                                                true ->
                                                                    ((Hn =:= "at") orelse (Hn =:= "byte") orelse (Hn =:= "char-code-at"));
                                                                false -> nil
                                                            end
                                                    end
                                            end
                                    end
                            end
                        end)) of
                        true -> S = xar_go_render_expr(Expr, Env, Stbl),
                        case (al_truthy(string_eq_at(S, 0, "alNarrow[")) orelse
                            al_truthy(string_eq_at(S, 0, "alTypedGetOr(")) orelse
                            ((not al_truthy(string_eq_at(S, 0, "alGet("))) andalso
                                (not al_truthy(string_eq_at(S, 0, "alMapGetOr("))) andalso
                                (not al_truthy(string_eq_at(S, 0, "alPut("))) andalso
                                (not al_truthy(string_eq_at(S, 0, "alDel("))) andalso
                                (not al_truthy(string_eq_at(S, 0, "alAt("))))) of
                            true -> S;
                            false -> ("alNarrow[" ++ RtyC ++ "](" ++ S ++ ")")
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Infer the Go type string of a `let` RHS when it is a `__xar_t15_call` returning an optional type `(? T)`.
xar_t15_go_let_inferred_ty(Rhs, Env, Stbl) ->
    case ((is_list(Rhs) andalso Rhs =/= []) andalso
        is_atom(al_car(Rhs)) andalso
        (al_str(al_car(Rhs)) =:= "__xar_t15_call") andalso
        al_pairp(al_cdr(Rhs)) andalso
        al_pairp(al_car(al_cdr(Rhs)))) of
        true ->
            Rt = al_nth(5, al_car(al_cdr(Rhs))),
            case (Rt =:= nil orelse Rt =:= []) of
                true -> nil;
                false -> xar_strip_blk_cmts(xar_go_render_type_tp(Rt, xar_env_kw(Env), Env, Stbl, nil))
            end;
        false -> nil
    end.

%% Render `car`/`cdr` directly as `.Head`/`.Tail` on Go typed `struct{ Head A; Tail B }` pair variables.
% -spec xar_t15_go_pair_field_access(string(), any(), any(), any()) -> any().
xar_t15_go_pair_field_access(Hn, Arg, Env, Stbl) ->
    case (is_atom(Arg) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
        true ->
            Vnm = xar_go_env_lookup(al_str(Arg), Env, Stbl),
            Lt = maps:get(("__go_ltype_" ++ Vnm), Stbl, nil),
            case (is_list(Lt) andalso al_truthy(string_eq_at(Lt, 0, "struct{ Head "))) of
                true ->
                    (Vnm ++ case (Hn =:= "car") of
    true -> ".Head";
    false -> ".Tail"
end);
                false -> nil
            end;
        false -> nil
    end.

%% Build a collision-free injective Erlang function name `<mangled-method>_<tuple-labels>` for a T15 impl method.
% -spec xar_t15_erl_impl_fn_raw(any(), any(), any(), any()) -> string().
xar_t15_erl_impl_fn_raw(Method, Patterns, Kw, Stbl) ->
    xar_t11_fresh(
        (xar_erl_atom_ident(al_str(Method), Kw) ++ "_" ++ string_join(xar_map_list(Patterns, fun xar_t15_nat_pattern_label/1), "_")),
        Stbl
    ).

%% Format `% where Convert(A, B), Elem(C) = integer()` comments for Erlang generic functions.
% -spec xar_t15_erl_where_comment(any(), any(), any()) -> string().
xar_t15_erl_where_comment(Hdr, Env, Stbl) ->
    Cs = xar_t15_where(Hdr),
    case (Cs =:= nil orelse Cs =:= []) of
        true -> "";
        false ->
            ("% where " ++ xar_sanitize_comment(
    string_join(xar_map_list(Cs, fun(C) -> xar_t15_erl_fmt_constraint(C, Env, Stbl, nil) end), ", "),
    nil
) ++ "\n")
    end.

%% Format one `:where` constraint for an Erlang `% where` or `% requires` comment.
% local
% -spec xar_t15_erl_fmt_constraint(any(), any(), any(), any()) -> string().
xar_t15_erl_fmt_constraint(C, Env, Stbl, Tpset) ->
    case ((is_list(C) andalso C =/= []) andalso
        (al_car(C) =:= '=') andalso
        al_pairp(al_cdr(C)) andalso
        al_pairp(al_cdr(al_cdr(C)))) of
        true ->
            Lhs = al_car(al_cdr(C)),
            Rhs = al_nth(2, C),
            (case (is_list(Lhs) andalso Lhs =/= []) of
    true -> (xar_pascal_ident(al_str(al_car(Lhs)), #{}) ++ "(" ++ string_join(xar_map_list(al_cdr(Lhs), fun(X) -> xar_erl_render_type(X, Env, Stbl, Tpset) end), ", ") ++ ")");
    false -> xar_erl_render_type(Lhs, Env, Stbl, Tpset)
end ++ " = " ++ xar_erl_render_type(Rhs, Env, Stbl, Tpset));
        false ->
            (xar_pascal_ident(al_str(al_car(C)), #{}) ++ "(" ++ string_join(
    xar_map_list(al_cdr(C), fun(X_1) -> xar_erl_render_type(X_1, Env, Stbl, Tpset) end),
    ", "
) ++ ")")
    end.

%% Render a Wave-T15 trait in Erlang as `% trait Name(A, B)`, `% type Elem`, and `% -callback` comments.
% -spec xar_t15_erl_render_trait(any(), any(), any(), any(), any()) -> string().
xar_t15_erl_render_trait(F, Env, Stbl, Doc, Annotate) ->
    {values, Traw, _Tyvar} = xar_trait_hdr(F),
    Kw = xar_erl_env_kw(Env),
    Cm = xar_erl_env_curmod(Env),
    Tkey = xar_resolve_trait_key_raw(Traw, Cm, xar_erl_env_aliases(Env), xar_erl_env_unqual(Env), Stbl),
    Tbase = al_map_get_or(Stbl, ("__trait_pascal_" ++ Tkey), xar_trait_key_base(Tkey, Stbl)),
    Tname = case ((not (Cm =:= nil orelse Cm =:= [])) andalso (not al_truthy(xar_erl_is_single_mod_p(Cm, Stbl)))) of
        true -> (xar_erl_mod_atom(Cm, Kw) ++ "__" ++ Tbase);
        false -> Tbase
    end,
    Tps = xar_map_list(xar_t15_trait_params(F), fun(P) -> string:lowercase(al_str(P)) end),
    As = xar_map_list(xar_t15_nat_trait_assoc_names(F), fun(A) -> string:lowercase(al_str(A)) end),
    Tvs = xar_map_list(Tps, 'xar-erl-tvar-name'),
    Tpset = xar_tparam_strs_to_set(xar_append_fast(Tps, As), #{}),
    StblTp = xar_stbl_with_tpset(Stbl, Tpset),
    Ann = case al_truthy(Annotate) of
        true -> xar_erl_annotate_line(F);
        false -> ""
    end,
    Acmt = bytes_concat(
        xar_map_list(
            xar_t15_nat_trait_assoc_names(F),
            fun(A_1) -> ("% type " ++ xar_erl_tvar_name(string:lowercase(al_str(A_1))) ++ "\n") end
        )
    ),
    (Doc ++ Ann ++ "% trait " ++ Tname ++ "(" ++ string_join(Tvs, ", ") ++ ")\n" ++ xar_erl_trait_supers_note(F, Tname, Stbl) ++ Acmt ++ xar_erl_trait_callbacks(xar_trait_methods(F), Env, StblTp, Kw, Tpset, nil) ++ "\n").

%% Rename every member of a T15 impl to `<mangled-method>_<tuple-labels>`, preserving impl generic vars for `-spec` formatting.
xar_t15_erl_impl_renamed_members(F, Kw, Stbl) ->
    Patterns = xar_t15_impl_types(F),
    Ivars = xar_map_list(xar_t15_nat_impl_cons_vars(F), sym),
    xar_map_list(
        xar_impl_members(F),
        fun(D) -> Nsym = al_sym(xar_t15_erl_impl_fn_raw(xar_impl_member_name(D), Patterns, Kw, Stbl)),
            Nhdr = case (Ivars =:= nil orelse Ivars =:= []) of
                true -> Nsym;
                false -> al_cons(Nsym, Ivars)
            end,
            [al_car(D) | al_cons(Nhdr, al_cdr(al_cdr(D)))] end
    ).

%% Count non-equality `:where` constraints on a function header for Erlang witness parameter arity.
% -spec xar_t15_erl_where_arity(any()) -> integer().
xar_t15_erl_where_arity(Hdr) ->
    xar_proper_list_len(xar_t15_nat_non_eq_where(xar_t15_where(Hdr))).

%% Build typed `((__xar_w0 map) ...)` Erlang witness parameters for every non-equality `:where` constraint.
xar_t15_erl_where_params(Hdr) ->
    xar_t15_erl_where_params_loop(xar_t15_nat_non_eq_where(xar_t15_where(Hdr)), 0, nil).

%% Tail-recursive constructor for Erlang `__xar_wN` witness map parameter entries.
% local
% -spec xar_t15_erl_where_params_loop(any(), integer(), any()) -> any().
xar_t15_erl_where_params_loop(Cs, I, Acc) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xar_t15_erl_where_params_loop(
                al_cdr(Cs),
                al_wrap((I + 1)),
                al_cons([al_sym(("__xar_w" ++ al_str(I))), map], Acc)
            )
    end.

%% Collect T15 impl member defs for `xar-erl-collect-funs-loop` without synthesizing ambiguous bare dispatchers.
xar_t15_erl_collect_impl_funs(F, _Tkey, _Curmod, Kw, Stbl) ->
    {values, xar_t15_erl_impl_renamed_members(F, Kw, Stbl), nil}.

%% Render a Wave-T15 impl in Erlang with assoc/constraint comments and `<method>_<tuple>` functions.
% -spec xar_t15_erl_render_impl(any(), any(), any(), any(), any()) -> string().
xar_t15_erl_render_impl(F, Env, Stbl, Doc, Annotate) ->
    Cm = xar_erl_env_curmod(Env),
    Kw = xar_erl_env_kw(Env),
    Trait = xar_t15_impl_trait(F),
    Patterns = xar_t15_impl_types(F),
    Tkey = xar_resolve_trait_key_raw(
        al_str(Trait),
        Cm,
        xar_erl_env_aliases(Env),
        xar_erl_env_unqual(Env),
        Stbl
    ),
    Tmod = xar_trait_key_mod(Tkey, Stbl),
    Tbase = al_map_get_or(Stbl, ("__trait_pascal_" ++ Tkey), xar_trait_key_base(Tkey, Stbl)),
    Tname = case ((not (Tmod =:= nil orelse Tmod =:= [])) andalso
        (not al_truthy(xar_erl_is_single_mod_p(Tmod, Stbl)))) of
        true -> (xar_erl_mod_atom(Tmod, Kw) ++ "__" ++ Tbase);
        false -> Tbase
    end,
    Ann = case al_truthy(Annotate) of
        true -> xar_erl_annotate_line(F);
        false -> ""
    end,
    Mems = xar_t15_erl_impl_renamed_members(F, Kw, Stbl),
    Ivars = xar_t15_nat_impl_cons_vars(F),
    Tpset = case (Ivars =:= nil orelse Ivars =:= []) of
        true -> nil;
        false -> xar_tparam_strs_to_set(Ivars, #{})
    end,
    Icons = xar_t15_nat_impl_cons_where(F),
    ReqCmt = case (Icons =:= nil orelse Icons =:= []) of
        true -> "";
        false ->
            ("% requires: " ++ xar_sanitize_comment(
    string_join(
        xar_map_list(Icons, fun(C) -> xar_t15_erl_fmt_constraint(C, Env, Stbl, Tpset) end),
        ", "
    ),
    nil
) ++ "\n")
    end,
    Acmt = bytes_concat(
        xar_map_list(
            xar_t15_assocs(F),
            fun(A) -> ("% type " ++ xar_erl_tvar_name(string:lowercase(al_str(al_car(al_cdr(A))))) ++ " = " ++ xar_sanitize_comment(xar_erl_render_type(al_nth(2, A), Env, Stbl, Tpset), nil) ++ "\n") end
        )
    ),
    (Doc ++ Ann ++ "% Alien impl (" ++ Tname ++ " " ++ xar_sanitize_comment(string_join(xar_map_list(Patterns, 'xar-ty-expr-label'), " "), nil) ++ ") [" ++ string:lowercase(xar_t15_witness_raw(Trait, Patterns)) ++ "]\n" ++ ReqCmt ++ Acmt ++ xar_erl_render_impl_defs(Mems, Env, Stbl, Annotate, nil)).

%% Locate the impl record `(vec form mod al uq)` matching `(trait, patterns)` in `stbl`.
% local
% -spec xar_t15_erl_find_impl_rec(any(), any(), string()) -> any().
xar_t15_erl_find_impl_rec(Recs, Trait, Want) ->
    case (not (is_list(Recs) andalso Recs =/= [])) of
        true -> nil;
        false -> case (string:lowercase(xar_t15_witness_raw(Trait, xar_t15_impl_types(xar_impl_rec_form(al_car(Recs))))) =:= Want) of
            true -> al_car(Recs);
            false -> xar_t15_erl_find_impl_rec(al_cdr(Recs), Trait, Want)
        end
    end.

%% Format `method => fun impl_fn/arity` map entries for an Erlang runtime witness dictionary.
% local
% -spec xar_t15_erl_witness_entries(any(), string(), any(), any(), boolean(), any(), any(), any()) -> any().
xar_t15_erl_witness_entries(Ds, Tkey, Imod, Patterns, IsT15, Kw, Stbl, Acc) ->
    case (not (is_list(Ds) andalso Ds =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Ds),
            Mraw = xar_impl_member_name(D),
            Matom = xar_erl_atom_ident(Mraw, Kw),
            Arity = xar_erl_count_params_loop(al_car(al_cdr(al_cdr(D))), nil, 0),
            FnRaw = case al_truthy(IsT15) of
                true -> xar_t15_erl_impl_fn_raw(Mraw, Patterns, Kw, Stbl);
                false -> (xar_impl_base_raw_in(Tkey, Imod, al_car(Patterns)) ++ "-" ++ string:lowercase(Mraw))
            end,
            FnName = xar_erl_flat_fn_name(FnRaw, Imod, Kw, Stbl),
            xar_t15_erl_witness_entries(
                al_cdr(Ds),
                Tkey,
                Imod,
                Patterns,
                IsT15,
                Kw,
                Stbl,
                al_cons((Matom ++ " => fun " ++ FnName ++ "/" ++ al_str(Arity)), Acc)
            )
    end.

%% Render an Erlang runtime witness expression: scoped dict variable when forwarded, else `#{m => fun impl/N}`.
% -spec xar_t15_erl_witness_expr(any(), any(), any()) -> string().
xar_t15_erl_witness_expr(Meta, Env, Stbl) ->
    Kw = xar_erl_env_kw(Env),
    Cm = xar_erl_env_curmod(Env),
    Trait = al_car(Meta),
    Patterns = al_car(al_cdr(Meta)),
    Dict = al_nth(4, Meta),
    case (not (Dict =:= nil orelse Dict =:= [])) of
        true ->
            Lhit = maps:get(al_str(Dict), xar_erl_env_rmap(Env), nil),
            case (not (Lhit =:= nil orelse Lhit =:= [])) of
                true -> Lhit;
                false -> xar_erl_var_base(al_str(Dict))
            end;
        false ->
            Tkey = xar_resolve_trait_key_raw(
                al_str(Trait),
                Cm,
                xar_erl_env_aliases(Env),
                xar_erl_env_unqual(Env),
                Stbl
            ),
            Tf = xar_trait_form_of(Tkey, Stbl),
            IsT15 = case xar_t15_trait_p(Tf) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    al_pairp(al_cdr(Patterns))
            end,
            Want = string:lowercase(xar_t15_witness_raw(Trait, Patterns)),
            Rec = xar_t15_erl_find_impl_rec(xar_trait_impl_recs(Tkey, Stbl), Trait, Want),
            ImplF = case (Rec =:= nil orelse Rec =:= []) of
                true -> nil;
                false -> xar_impl_rec_form(Rec)
            end,
            Imod = case (Rec =:= nil orelse Rec =:= []) of
                true -> Cm;
                false -> xar_impl_rec_mod(Rec)
            end,
            Entries = case (not (ImplF =:= nil orelse ImplF =:= [])) of
                true -> xar_t15_erl_witness_entries(xar_impl_members(ImplF), Tkey, Imod, Patterns, IsT15, Kw, Stbl, nil);
                false -> nil
            end,
            ("#{" ++ string_join(Entries, ", ") ++ "}")
    end.

%% Render a `(__xar_t15_call meta method arg...)` call in Erlang via concrete impl or runtime witness map dispatch.
xar_t15_erl_render_call(Args, Env, Stbl, Lvl) ->
    Meta = al_car(Args),
    Method = al_car(al_cdr(Args)),
    Cargs = al_cdr(al_cdr(Args)),
    Kw = xar_erl_env_kw(Env),
    Patterns = al_car(al_cdr(Meta)),
    Dict = al_nth(4, Meta),
    {values, Avals, U1} = xar_erl_expr_list(Cargs, Env, Stbl, nil),
    case (Dict =:= nil orelse Dict =:= []) of
        true ->
            Target = xar_erl_resolve_call_target(xar_t15_erl_impl_fn_raw(Method, Patterns, Kw, Stbl), Env, Stbl),
            {values, xar_erl_fmt_delim((Target ++ "("), ")", Avals, Lvl, 100), U1};
        false ->
            Lhit = maps:get(al_str(Dict), xar_erl_env_rmap(Env), nil),
            Dvar = case (not (Lhit =:= nil orelse Lhit =:= [])) of
                true -> Lhit;
                false -> xar_erl_var_base(al_str(Dict))
            end,
            Matom = xar_erl_atom_ident(al_str(Method), Kw),
            {values, xar_erl_fmt_delim(("(maps:get(" ++ Matom ++ ", " ++ Dvar ++ "))("), ")", Avals, Lvl, 100), U1}
    end.

%% Render a `(__xar_t15_generic fn dict-infos orig-args...)` call in Erlang, prepending runtime witness maps.
xar_t15_erl_render_generic(Args, Env, Stbl, Lvl) ->
    Fn = al_car(Args),
    Dinfos = al_car(al_cdr(Args)),
    Oargs = al_cdr(al_cdr(Args)),
    Wvals = xar_map_list(Dinfos, fun(Di) -> xar_t15_erl_witness_expr(Di, Env, Stbl) end),
    Target = xar_erl_resolve_call_target(al_str(Fn), Env, Stbl),
    {values, Avals, U1} = xar_erl_expr_list(Oargs, Env, Stbl, nil),
    {values, xar_erl_fmt_delim((Target ++ "("), ")", xar_append_fast(Wvals, Avals), Lvl, 100), U1}.

%% Validate that every field value type of an Alien record is `erlc`-safe inside a real Erlang `-type` attribute.
% -spec xar_t15_erl_record_safe_p(any(), any(), any(), any(), any()) -> boolean().
xar_t15_erl_record_safe_p(Ty, Env, Stbl, Tpset, SafeSet) ->
    Info = xar_t15_record_info(Ty, Env, Stbl),
    case (Info =:= nil orelse Info =:= []) of
        true -> nil;
        false ->
            xar_all_p(
                al_car(Info),
                fun(F) -> xar_erl_type_safe_p(xar_t15_record_field_type(F), Env, Stbl, Tpset, SafeSet) end
            )
    end.

%% Check whether a generic type parameter appears inside any field value type of an Alien record type.
% -spec xar_t15_erl_record_tvar_used_p(any(), any()) -> boolean().
xar_t15_erl_record_tvar_used_p(Tp, Ty) ->
    Info = xar_t15_record_info(Ty, nil, nil),
    case (Info =:= nil orelse Info =:= []) of
        true -> nil;
        false -> xar_t15_erl_any_field_uses_p(Tp, al_car(Info))
    end.

%% Tail-recursive check over record fields for type variable usage.
% local
% -spec xar_t15_erl_any_field_uses_p(any(), any()) -> boolean().
xar_t15_erl_any_field_uses_p(Tp, Fs) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> nil;
        false -> case al_truthy(xar_erl_tvar_used_p(Tp, xar_t15_record_field_type(al_car(Fs)))) of
            true -> true;
            false -> xar_t15_erl_any_field_uses_p(Tp, al_cdr(Fs))
        end
    end.

%% Render a Wave-T15 trait in C++20 as a primary class template declaration `template <typename ...> struct Trait;`.
% -spec xar_t15_cpp_render_trait(any(), any(), any()) -> string().
xar_t15_cpp_render_trait(F, Env, Stbl) ->
    {values, Traw, _Tyvar} = xar_trait_hdr(F),
    Kw = xar_env_kw(Env),
    Cname = xar_cpp_trait_name_in(Traw, Env, Stbl, Kw),
    Tps = xar_map_list(xar_t15_trait_params(F), fun(P) -> string:lowercase(al_str(P)) end),
    As = xar_t15_nat_trait_assoc_names(F),
    {values, Tvars, _Tpset} = xar_cpp_disambig_tparams(Tps, Kw, Env, Stbl, [Cname]),
    Acmt = case (As =:= nil orelse As =:= []) of
        true -> "";
        false -> (" (associated types: " ++ string_join(xar_map_list(As, fun(A) -> xar_cpp_pascal_ident(al_str(A), Kw) end), ", ") ++ ")")
    end,
    ("// Alien trait " ++ Cname ++ xar_cpp_fmt_tparams_use(Tvars) ++ Acmt ++ "\n" ++ xar_cpp_fmt_tparams_decl(Tvars, nil) ++ "struct " ++ Cname ++ ";\n\n").

%% Build C++20 `requires` terms for a single T15 trait constraint `(Trait arg1 ... argN)` using `std::declval`.
% local
% -spec xar_t15_cpp_t15_constraint_req(any(), any(), any(), any(), any(), any()) -> string().
xar_t15_cpp_t15_constraint_req(C, Tf, Kw, Env, Stbl, Tpset) ->
    Tname = xar_cpp_trait_name_in(al_str(al_car(C)), Env, Stbl, Kw),
    Cargs = al_cdr(C),
    Rargs = xar_strip_blk_cmts_list(xar_cpp_render_type_list(Cargs, Kw, Env, Stbl, Tpset, nil), nil),
    Spec = (Tname ++ "<" ++ string_join(Rargs, ", ") ++ ">"),
    Tps = case (Tf =:= nil orelse Tf =:= []) of
        true -> nil;
        false -> xar_t15_trait_params(Tf)
    end,
    As = xar_t15_nat_trait_assoc_names(Tf),
    Bs0 = xar_t15_nat_zip_subst(Tps, Cargs, #{}),
    Bs = xar_t15_cpp_add_assoc_subst(As, Cargs, Bs0),
    Areqs = xar_map_list(
        As,
        fun(A) -> ("typename " ++ Spec ++ "::" ++ xar_cpp_pascal_ident(al_str(A), Kw) ++ ";") end
    ),
    Mreqs = case (Tf =:= nil orelse Tf =:= []) of
        true -> nil;
        false ->
            xar_map_list(
                xar_trait_methods(Tf),
                fun(M) -> xar_t15_cpp_method_req(Spec, M, Bs, Kw, Env, Stbl, Tpset) end
            )
    end,
    All = xar_append_fast(Areqs, Mreqs),
    case (All =:= nil orelse All =:= []) of
        true -> ("requires { sizeof(" ++ Spec ++ ") > 0; }");
        false -> ("requires { " ++ string_join(All, " ") ++ " }")
    end.

%% Map bare assoc names `elem` -> `(Elem cargs...)` so trait method signatures inside `requires` resolve cleanly.
% local
xar_t15_cpp_add_assoc_subst(As, Cargs, Bs) ->
    case (not (is_list(As) andalso As =/= [])) of
        true -> Bs;
        false ->
            xar_t15_cpp_add_assoc_subst(
                al_cdr(As),
                Cargs,
                al_put(Bs, string:lowercase(al_str(al_car(As))), al_cons(al_car(As), Cargs))
            )
    end.

%% Format one static method call check `Spec::m(std::declval<T1>(), ...);` for a C++20 `requires` expression.
% local
% -spec xar_t15_cpp_method_req(string(), any(), any(), any(), any(), any(), any()) -> string().
xar_t15_cpp_method_req(Spec, M, Bs, Kw, Env, Stbl, Tpset) ->
    {values, Mraw, Params, _Hr, _Rt} = xar_trait_method_parts(M),
    Mnm = xar_cpp_sanitize_ident(Mraw, Kw),
    Dargs = xar_map_list(
        Params,
        fun(P) -> {values, _Ps, HasTy, Ty} = xar_split_typed_item(P),
            Ct = case al_truthy(HasTy) of
                true -> xar_strip_blk_cmts(xar_cpp_render_type_tp(xar_t15_nat_subst_ty(Ty, Bs), Kw, Env, Stbl, Tpset));
                false -> "AlVal"
            end,
            ("std::declval<" ++ Ct ++ ">()") end
    ),
    (Spec ++ "::" ++ Mnm ++ "(" ++ string_join(Dargs, ", ") ++ ");").

%% Render one `:where` constraint (equality or trait) into a C++20 boolean requirement term.
% local
% -spec xar_t15_cpp_where_term(any(), any(), any(), any(), any()) -> string().
xar_t15_cpp_where_term(C, Kw, Env, Stbl, Tpset) ->
    case ((is_list(C) andalso C =/= []) andalso
        (al_car(C) =:= '=') andalso
        al_pairp(al_cdr(C)) andalso
        al_pairp(al_cdr(al_cdr(C)))) of
        true -> ("std::same_as<" ++ xar_strip_blk_cmts(xar_cpp_render_type_tp(al_car(al_cdr(C)), Kw, Env, Stbl, Tpset)) ++ ", " ++ xar_strip_blk_cmts(xar_cpp_render_type_tp(al_nth(2, C), Kw, Env, Stbl, Tpset)) ++ ">");
        false -> case (is_list(C) andalso C =/= []) of
            true -> Tf = xar_t15_nat_trait_form(al_car(C), Env, Stbl),
            case (al_truthy(xar_t15_trait_p(Tf)) orelse al_pairp(al_cdr(al_cdr(C)))) of
                true -> xar_t15_cpp_t15_constraint_req(C, Tf, Kw, Env, Stbl, Tpset);
                false -> (xar_cpp_trait_name_in(al_str(al_car(C)), Env, Stbl, Kw) ++ "<" ++ xar_strip_blk_cmts(xar_cpp_render_type_tp(al_car(al_cdr(C)), Kw, Env, Stbl, Tpset)) ++ ">")
            end;
            false -> "true"
        end
    end.

%% Format a C++20 template header with `:where` and shorthand constraints, identical for both prototype and definition.
% -spec xar_t15_cpp_tparams_decl(any(), any(), any(), any(), any(), any(), any()) -> string().
xar_t15_cpp_tparams_decl(Hdr, Tvars, Bounds, Env, Stbl, Kw, Tpset) ->
    Cs = xar_t15_where(Hdr),
    Bterms = case al_truthy(xar_any_bounds_p(Bounds)) of
        true -> xar_cpp_requires_terms(Tvars, Bounds, Env, Stbl, Kw, nil);
        false -> nil
    end,
    Wterms = xar_map_list(Cs, fun(C) -> xar_t15_cpp_where_term(C, Kw, Env, Stbl, Tpset) end),
    AllTerms = xar_append_fast(Bterms, Wterms),
    Tdecl = xar_cpp_fmt_tparams_decl(Tvars, nil),
    case (AllTerms =:= nil orelse AllTerms =:= []) of
        true -> Tdecl;
        false -> (Tdecl ++ "requires (" ++ string_join(AllTerms, " && ") ++ ")\n")
    end.

%% Compute shared C++20 specialization header pieces for a T15 impl declaration and its out-of-line method definitions.
% local
xar_t15_cpp_impl_parts(F, Env, Stbl) ->
    Kw = xar_env_kw(Env),
    Cm = case (Env =:= nil orelse Env =:= []) of
        true -> nil;
        false -> xar_env_curmod(Env)
    end,
    Trait = xar_t15_impl_trait(F),
    Patterns = xar_t15_impl_types(F),
    Tkey = xar_resolve_trait_key_env(al_str(Trait), Env, Stbl),
    Tmod = xar_trait_key_mod(Tkey, Stbl),
    NsWrap = case ((Cm =:= nil orelse Cm =:= []) andalso (not (Tmod =:= nil orelse Tmod =:= []))) of
        true -> xar_cpp_fmt_mod_path(Tmod, Kw);
        false -> nil
    end,
    Tname = case (not (NsWrap =:= nil orelse NsWrap =:= [])) of
        true ->
            xar_pascal_ident(
                al_map_get_or(Stbl, ("__trait_pascal_" ++ Tkey), xar_trait_key_base(Tkey, Stbl)),
                Kw
            );
        false -> xar_cpp_trait_name_in(al_str(Trait), Env, Stbl, Kw)
    end,
    Ivars = xar_t15_nat_impl_cons_vars(F),
    Icons = xar_t15_nat_impl_cons_where(F),
    {values, Tvars, Tpset} = xar_cpp_disambig_tparams(Ivars, Kw, Env, Stbl, [Tname]),
    StblIp = xar_stbl_with_tpset(Stbl, Tpset),
    Rterms = case (Icons =:= nil orelse Icons =:= []) of
        true -> nil;
        false -> xar_map_list(Icons, fun(C) -> xar_t15_cpp_where_term(C, Kw, Env, StblIp, Tpset) end)
    end,
    TplHdr = case (Tvars =:= nil orelse Tvars =:= []) of
        true -> "template <>\n";
        false -> case (Rterms =:= nil orelse Rterms =:= []) of
            true -> xar_cpp_fmt_tparams_decl(Tvars, nil);
            false -> (xar_cpp_fmt_tparams_decl(Tvars, nil) ++ "requires (" ++ string_join(Rterms, " && ") ++ ")\n")
        end
    end,
    Ptys = xar_strip_blk_cmts_list(xar_cpp_render_type_list(Patterns, Kw, Env, StblIp, Tpset, nil), nil),
    SpecTy = (Tname ++ "<" ++ string_join(Ptys, ", ") ++ ">"),
    {values, TplHdr, SpecTy, Tvars, Tpset, StblIp, NsWrap}.

%% Format one `[[nodiscard]] static Ret method(Params...);` prototype inside a C++20 T15 specialization struct.
% local
% -spec xar_t15_cpp_impl_member_proto(any(), any(), any(), any()) -> string().
xar_t15_cpp_impl_member_proto(D, Env, Stbl, Tpset) ->
    Kw = xar_env_kw(Env),
    Mnm = xar_cpp_sanitize_ident(xar_impl_member_name(D), Kw),
    Params = al_car(al_cdr(al_cdr(D))),
    Rest = al_cdr(al_cdr(al_cdr(D))),
    ModCtx = xar_env_to_mod_ctx(Env),
    {values, HasRet, RawRet, _Hc, _Cs, _Rq, _En, _Dc, Body} = xar_split_defun_parts_ev(Rest, nil),
    {values, RetTyExpr, _Hrp, _Rpred} = case al_truthy(HasRet) of
        true -> xar_split_ret_refinement_tp(RawRet, Stbl, Tpset, ModCtx);
        false -> {values, nil, nil, nil}
    end,
    {values, Pnames, Ptypes, HasRest, _Pr, _Up, Env1} = xar_cpp_bind_params(Params, nil, Env, Stbl),
    InferredMv = case al_truthy(HasRet) of
        true -> 0;
        false -> xar_cpp_body_values_arity(Body)
    end,
    RetAnn = case al_truthy(HasRet) of
        true -> xar_cpp_render_ret_type_tp(RetTyExpr, Kw, Env1, Stbl, Tpset);
        false -> case (InferredMv >= 2) of
            true -> xar_cpp_tuple_alval_loop(InferredMv, nil);
            false -> "AlVal"
        end
    end,
    Pstr = xar_cpp_fmt_params(Pnames, Ptypes, HasRest, nil),
    ("  [[nodiscard]] static " ++ RetAnn ++ " " ++ Mnm ++ "(" ++ Pstr ++ ");\n").

%% Emit the C++20 specialization struct declaration (with `using Assoc = ...;` and static method prototypes) before `fn-fwds`.
% -spec xar_t15_cpp_impl_decl(any(), any(), any()) -> string().
xar_t15_cpp_impl_decl(F, Env, Stbl) ->
    Kw = xar_env_kw(Env),
    {values, TplHdr, SpecTy, _Tvars, Tpset, StblIp, NsWrap} = xar_t15_cpp_impl_parts(F, Env, Stbl),
    Usings = bytes_concat(
        xar_map_list(
            xar_t15_assocs(F),
            fun(A) -> ("  using " ++ xar_cpp_pascal_ident(al_str(al_car(al_cdr(A))), Kw) ++ " = " ++ xar_cpp_render_type_tp(al_nth(2, A), Kw, Env, StblIp, Tpset) ++ ";\n") end
        )
    ),
    Protos = bytes_concat(
        xar_map_list(
            xar_impl_members(F),
            fun(D) -> xar_t15_cpp_impl_member_proto(D, Env, StblIp, Tpset) end
        )
    ),
    Blk = (TplHdr ++ "struct " ++ SpecTy ++ " {\n" ++ Usings ++ Protos ++ "};\n\n"),
    case (NsWrap =:= nil orelse NsWrap =:= []) of
        true -> Blk;
        false -> ("namespace " ++ NsWrap ++ " {\n\n" ++ Blk ++ "}  // namespace " ++ NsWrap ++ "\n\n")
    end.

%% Emit C++20 T15 specialization struct declarations for every T15 impl in a scope before function forward decls.
% -spec xar_t15_cpp_collect_impl_decls(any(), any(), any(), any()) -> string().
xar_t15_cpp_collect_impl_decls(Forms, Env, Stbl, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            F = al_car(Forms),
            xar_t15_cpp_collect_impl_decls(
                al_cdr(Forms),
                Env,
                Stbl,
                case (al_truthy(xar_impl_form_p(F)) andalso al_truthy(xar_t15_impl_p(F, Env, Stbl))) of
                    true -> al_cons(xar_t15_cpp_impl_decl(F, Env, Stbl), Acc);
                    false -> Acc
                end
            )
    end.

%% Render one out-of-line static member definition `Spec::method(...) { ... }` for a C++20 T15 impl.
% local
% -spec xar_t15_cpp_impl_member_def(any(), string(), string(), boolean(), any(), any(), any()) -> string().
xar_t15_cpp_impl_member_def(D, TplHdr, SpecTy, IsParam, Env0, Stbl, Tpset) ->
    Kw = xar_env_kw(Env0),
    Mnm = xar_cpp_sanitize_ident(xar_impl_member_name(D), Kw),
    Params = al_car(al_cdr(al_cdr(D))),
    Rest = al_cdr(al_cdr(al_cdr(D))),
    ModCtx = xar_env_to_mod_ctx(Env0),
    {values, HasRet, RawRet, _Hc, _Cs, Reqs0, Ens0, Decs, Body} = xar_split_defun_parts_ev(Rest, nil),
    {values, RetTyExpr, HasRpred, Rpred} = case al_truthy(HasRet) of
        true -> xar_split_ret_refinement_tp(RawRet, Stbl, Tpset, ModCtx);
        false -> {values, nil, nil, nil}
    end,
    {values, Pnames, Ptypes, HasRest, ParamReqs, _Uniq, Env1} = xar_cpp_bind_params(Params, nil, Env0, Stbl),
    Reqs = xar_append_fast(ParamReqs, Reqs0),
    Ens = case al_truthy(HasRpred) of
        true -> al_cons(Rpred, Ens0);
        false -> Ens0
    end,
    WantPs = case (Params =:= nil orelse Params =:= []) of
        true -> nil;
        false -> xar_cpp_param_raw_set(Params, nil, #{})
    end,
    {values, Muts0, Used0} = xar_cpp_collect_muts_and_used(Body, WantPs, #{}, #{}),
    Muts = case (al_len(maps:keys(Muts0)) =:= 0) of
        true -> nil;
        false -> Muts0
    end,
    StblIn = al_put(al_put(xar_cpp_stbl_in_fn(Stbl), "__cpp_muts", Muts), "__cpp_cur_ret_ty", nil),
    StblFn0 = xar_cpp_record_param_types(Pnames, Ptypes, StblIn),
    StblFn = xar_cpp_record_param_lists(Pnames, Params, nil, Env1, StblFn0),
    InferredMv = case al_truthy(HasRet) of
        true -> 0;
        false -> xar_cpp_body_values_arity(Body)
    end,
    MultiRet = case case al_truthy(HasRet) of true -> xar_cpp_multi_ret_ty_p(RetTyExpr); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (InferredMv >= 2)
    end,
    RetAnn = case al_truthy(HasRet) of
        true -> xar_cpp_render_ret_type_tp(RetTyExpr, Kw, Env1, StblFn, Tpset);
        false -> case (InferredMv >= 2) of
            true -> xar_cpp_tuple_alval_loop(InferredMv, nil);
            false -> "AlVal"
        end
    end,
    RetMode = case ((RetAnn =:= "AlVal") orelse (al_len(RetAnn) =:= 0)) of
        true -> "ret";
        false -> "ret-typed"
    end,
    StblBody = case (RetMode =:= "ret-typed") of
        true -> al_put(StblFn, "__cpp_cur_ret_ty", RetAnn);
        false -> al_put(StblFn, "__cpp_cur_ret_ty", nil)
    end,
    Used1 = case ((WantPs =:= nil orelse WantPs =:= []) orelse (Reqs =:= nil orelse Reqs =:= [])) of
        true -> Used0;
        false -> xar_cpp_collect_form_refs_in(Reqs, WantPs, Used0)
    end,
    Used2 = case ((WantPs =:= nil orelse WantPs =:= []) orelse (Ens =:= nil orelse Ens =:= [])) of
        true -> Used1;
        false -> xar_cpp_collect_form_refs_in(Ens, WantPs, Used1)
    end,
    UsedSyms = case ((WantPs =:= nil orelse WantPs =:= []) orelse (Decs =:= nil orelse Decs =:= [])) of
        true -> Used2;
        false -> xar_cpp_collect_form_refs_in(Decs, WantPs, Used2)
    end,
    DecS = xar_cpp_render_contract_comments(Decs, "decreases", Env1, StblFn, nil),
    ReqS = xar_cpp_render_contract_asserts(Reqs, "requires", Env1, StblFn, nil),
    Pstr = xar_cpp_fmt_params_def(Pnames, Ptypes, Params, HasRest, UsedSyms, nil),
    Bstr = xar_cpp_render_stmts(Body, RetMode, 1, Env1, StblBody, MultiRet, nil),
    HdrPfx = case al_truthy(IsParam) of
        true -> TplHdr;
        false -> ""
    end,
    (HdrPfx ++ "[[nodiscard]] inline " ++ RetAnn ++ " " ++ SpecTy ++ "::" ++ Mnm ++ "(" ++ Pstr ++ ") {\n" ++ DecS ++ ReqS ++ case (Ens =:= nil orelse Ens =:= []) of
    true -> "";
    false -> xar_cpp_render_contract_comments(Ens, "ensures", Env1, StblFn, nil)
end ++ Bstr ++ "}\n\n").

%% Render the Pass-2 out-of-line static method definitions for a C++20 Wave-T15 impl specialization.
% -spec xar_t15_cpp_render_impl(any(), any(), any()) -> string().
xar_t15_cpp_render_impl(F, Env, Stbl) ->
    {values, TplHdr, SpecTy, Tvars, Tpset, StblIp, NsWrap} = xar_t15_cpp_impl_parts(F, Env, Stbl),
    IsParam = (not (Tvars =:= nil orelse Tvars =:= [])),
    Defs = bytes_concat(
        xar_map_list(
            xar_impl_members(F),
            fun(D) -> xar_t15_cpp_impl_member_def(D, TplHdr, SpecTy, IsParam, Env, StblIp, Tpset) end
        )
    ),
    case (NsWrap =:= nil orelse NsWrap =:= []) of
        true -> Defs;
        false -> ("namespace " ++ NsWrap ++ " {\n\n" ++ Defs ++ "}  // namespace " ++ NsWrap ++ "\n\n")
    end.

%% Render a C++20 call argument list against expected raw Alien types when known.
% local
xar_t15_cpp_render_typed_args(Args, Ftys, Env, Stbl, Acc) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Ft = case (is_list(Ftys) andalso Ftys =/= []) of
                true -> al_car(Ftys);
                false -> nil
            end,
            Rty = case (Ft =:= nil orelse Ft =:= []) of
                true -> nil;
                false -> xar_cpp_render_type(Ft, xar_env_kw(Env), Env, Stbl)
            end,
            S = case (is_list(Rty) andalso (al_len(Rty) > 0)) of
                true -> xar_cpp_render_typed_expr(al_car(Args), Rty, Env, Stbl);
                false -> xar_cpp_render_expr(al_car(Args), Env, Stbl)
            end,
            xar_t15_cpp_render_typed_args(
                al_cdr(Args),
                case (is_list(Ftys) andalso Ftys =/= []) of
                    true -> al_cdr(Ftys);
                    false -> nil
                end,
                Env,
                Stbl,
                al_cons(S, Acc)
            )
    end.

%% Render a `(__xar_t15_call meta method arg...)` call in C++20 as `Trait<T1, ...>::method(args...)`.
% -spec xar_t15_cpp_render_call(any(), any(), any()) -> string().
xar_t15_cpp_render_call(Args, Env, Stbl) ->
    Meta = al_car(Args),
    Method = al_car(al_cdr(Args)),
    Cargs = al_cdr(al_cdr(Args)),
    Kw = xar_env_kw(Env),
    Trait = al_car(Meta),
    Tuple = al_nth(2, Meta),
    Tname = xar_cpp_trait_name_in(al_str(Trait), Env, Stbl, Kw),
    Ttys = xar_strip_blk_cmts_list(xar_cpp_render_type_list(Tuple, Kw, Env, Stbl, nil, nil), nil),
    Raw = xar_key_base(al_str(Method)),
    Mname = xar_cpp_sanitize_ident(Raw, Kw),
    Ftys = xar_t15_nat_method_formal_tys(Trait, Tuple, Raw, Env, Stbl),
    Vals = xar_t15_cpp_render_typed_args(Cargs, Ftys, Env, Stbl, nil),
    (Tname ++ "<" ++ string_join(Ttys, ", ") ++ ">::" ++ Mname ++ "(" ++ string_join(Vals, ", ") ++ ")").

%% Match a declared return type AST against a rendered C++20 type string to bind template type variables.
% local
% -spec xar_t15_cpp_match_ret_ty(any(), string(), any(), any()) -> any().
xar_t15_cpp_match_ret_ty(Pat, Actual, Vset, Bs) ->
    Ac = xar_strip_blk_cmts(Actual),
    case (is_atom(Pat) andalso maps:is_key(string:lowercase(al_str(Pat)), Vset)) of
        true -> al_put(Bs, string:lowercase(al_str(Pat)), Ac);
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso is_atom(al_car(Pat))) of
            true -> Hn = string:lowercase(al_str(al_car(Pat))),
            Lb = string_find(Ac, "<", 0),
            case ((Lb > 0) andalso (al_at(Ac, al_wrap((al_len(Ac) - 1))) =:= 62)) of
                true -> xar_t15_cpp_match_ret_list(al_cdr(Pat), xar_cpp_split_targs(al_sub(Ac, Lb, al_len(Ac))), Vset, Bs);
                false -> Bs
            end;
            false -> Bs
        end
    end.

%% Pairwise match of return-type AST arguments against split C++20 template argument strings.
% local
xar_t15_cpp_match_ret_list(Ps, As, Vset, Bs) ->
    case ((is_list(Ps) andalso Ps =/= []) andalso (is_list(As) andalso As =/= [])) of
        true ->
            xar_t15_cpp_match_ret_list(
                al_cdr(Ps),
                al_cdr(As),
                Vset,
                xar_t15_cpp_match_ret_ty(al_car(Ps), al_car(As), Vset, Bs)
            );
        false -> Bs
    end.

%% Deduce explicit `<T1, T2>` template arguments for a C++20 call to a `:where` generic with return-only type params.
% -spec xar_t15_cpp_generic_targs(string(), string(), any(), any()) -> any().
xar_t15_cpp_generic_targs(Hn, RtyRes, Env, Stbl) ->
    case ((Stbl =:= nil orelse Stbl =:= []) orelse (not is_list(RtyRes)) orelse (al_len(RtyRes) =:= 0)) of
        true -> nil;
        false ->
            Rmap = maps:get("__cpp_fn_t15_ret", Stbl, nil),
            Cm = case (Env =:= nil orelse Env =:= []) of
                true -> nil;
                false -> xar_env_curmod(Env)
            end,
            Low = string:lowercase(Hn),
            Entry = case (Rmap =:= nil orelse Rmap =:= []) of
                true -> nil;
                false ->
                    case case (Cm =:= nil orelse Cm =:= []) of
                        true -> nil;
                        false -> maps:get((Cm ++ "/" ++ Low), Rmap, nil)
                    end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            maps:get(Low, Rmap, nil)
                    end
            end,
            case (Entry =:= nil orelse Entry =:= []) of
                true -> nil;
                false ->
                    Vtps = al_at(Entry, 0),
                    RetAst = al_at(Entry, 1),
                    Vset = xar_tparam_strs_to_set(Vtps, #{}),
                    Bs = xar_t15_cpp_match_ret_ty(RetAst, RtyRes, Vset, #{}),
                    Resolved = xar_map_list(Vtps, fun(V) -> maps:get(V, Bs, nil) end),
                    case al_truthy(xar_all_p(Resolved, fun(X) -> (is_list(X) andalso (al_len(X) > 0)) end)) of
                        true -> ("<" ++ string_join(Resolved, ", ") ++ ">");
                        false -> nil
                    end
            end
    end.

%% ---- Shared Swift/Kotlin Wave-T15 Helpers ----
%% Locate the last `.` byte in a qualified target type name, or `-1` when unqualified.
% local
% -spec xar_t15_sk_last_dot(string(), integer(), integer(), integer()) -> integer().
xar_t15_sk_last_dot(S, I, N, Best) ->
    case (I >= N) of
        true -> Best;
        false ->
            xar_t15_sk_last_dot(
                S,
                al_wrap((I + 1)),
                N,
                case (al_at(S, I) =:= 46) of
                    true -> I;
                    false -> Best
                end
            )
    end.

%% Split a possibly module-qualified target type name into `(values "Mod." "Bare")` or `(values "" "Bare")`.
% local
% -spec xar_t15_sk_split_qual(string()) -> any().
xar_t15_sk_split_qual(S) ->
    N = al_len(S),
    D = xar_t15_sk_last_dot(S, 0, N, -1),
    case (D < 0) of
        true -> {values, "", S};
        false -> {values, al_sub(S, 0, al_wrap((D + 1))), al_sub(S, al_wrap((D + 1)), N)}
    end.

%% Join leading witness parameter declarations with an optional rendered user parameter string.
% -spec xar_t15_sk_join_params(any(), string()) -> string().
xar_t15_sk_join_params(Wparams, Ustr) ->
    case (Wparams =:= nil orelse Wparams =:= []) of
        true -> Ustr;
        false -> case (al_len(Ustr) =:= 0) of
            true -> string_join(Wparams, ", ");
            false -> (string_join(Wparams, ", ") ++ ", " ++ Ustr)
        end
    end.

%% Trim one trailing blank line from a rendered method block inside a witness `enum`/`struct`/`object`/`class`.
% local
% -spec xar_t15_sk_trim_trail_nl(string()) -> string().
xar_t15_sk_trim_trail_nl(S) ->
    N = al_len(S),
    case ((N >= 2) andalso
        (al_at(S, al_wrap((N - 1))) =:= 10) andalso
        (al_at(S, al_wrap((N - 2))) =:= 10)) of
        true -> al_sub(S, 0, al_wrap((N - 1)));
        false -> S
    end.

%% Count non-equality trait constraints in a `:where` tail to size witness names cleanly.
% local
% -spec xar_t15_sk_count_where_traits(any(), integer()) -> integer().
xar_t15_sk_count_where_traits(Cs, Acc) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> Acc;
        false -> case (caar(Cs) =:= '=') of
            true -> xar_t15_sk_count_where_traits(al_cdr(Cs), Acc);
            false -> xar_t15_sk_count_where_traits(al_cdr(Cs), al_wrap((Acc + 1)))
        end
    end.

%% Collect lowercased raw parameter names of a function so witness value params never shadow them.
% local
% -spec xar_t15_sk_raw_param_set(any(), any()) -> map().
xar_t15_sk_raw_param_set(Params, Acc) ->
    case (not (is_list(Params) andalso Params =/= [])) of
        true -> Acc;
        false -> case (is_atom(al_car(Params)) andalso (string:lowercase(al_str(al_car(Params))) =:= "&rest")) of
            true -> xar_t15_sk_raw_param_set(al_cdr(Params), Acc);
            false -> {values, Psym, _Ht, _Ty, _Hp, _Pr} = xar_split_typed_param(al_car(Params)),
            xar_t15_sk_raw_param_set(
                al_cdr(Params),
                case is_atom(Psym) of
                    true -> al_put(Acc, string:lowercase(al_str(Psym)), true);
                    false -> Acc
                end
            )
        end
    end.

%% Pick the first numbered candidate `<base><k>` absent from `taken`.
% local
% -spec xar_t15_sk_fresh_num(string(), integer(), any()) -> string().
xar_t15_sk_fresh_num(Base, K, Taken) ->
    Cand = (Base ++ al_str(K)),
    case maps:is_key(Cand, Taken) of
        true -> xar_t15_sk_fresh_num(Base, al_wrap((K + 1)), Taken);
        false -> Cand
    end.

%% Allocate a fresh witness type or value identifier (`base` when sole constraint, else `<base><wi>`).
% local
% -spec xar_t15_sk_fresh_w(string(), integer(), integer(), any()) -> string().
xar_t15_sk_fresh_w(Base, Wi, Nw, Taken) ->
    case ((Nw =:= 1) andalso (not maps:is_key(Base, Taken))) of
        true -> Base;
        false -> xar_t15_sk_fresh_num(Base, Wi, Taken)
    end.

%% Compare two raw Alien type ASTs structurally with case-insensitive symbol matching.
% local
% -spec xar_t15_sk_ty_eq_p(any(), any()) -> boolean().
xar_t15_sk_ty_eq_p(A, B) ->
    case (is_atom(A) andalso is_atom(B)) of
        true -> (string:lowercase(al_str(A)) =:= string:lowercase(al_str(B)));
        false -> case ((is_list(A) andalso A =/= []) andalso (is_list(B) andalso B =/= [])) of
            true -> case al_truthy(xar_t15_sk_ty_eq_p(al_car(A), al_car(B))) of
                true ->
                    xar_t15_sk_ty_eq_p(al_cdr(A), al_cdr(B));
                false -> nil
            end;
            false -> (A =:= B)
        end
    end.

%% Collect `(= proj target)` equality pairs from a `:where` constraint list.
% local
xar_t15_sk_collect_eqs(Cs, Acc) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Cs)) andalso
            (caar(Cs) =:= '=') andalso
            al_pairp(cdar(Cs)) andalso
            al_pairp(al_cdr(al_cdr(al_car(Cs))))) of
            true -> xar_t15_sk_collect_eqs(
                al_cdr(Cs),
                al_cons(al_cons(al_car(al_cdr(al_car(Cs))), al_nth(2, al_car(Cs))), Acc)
            );
            false -> xar_t15_sk_collect_eqs(al_cdr(Cs), Acc)
        end
    end.

%% Look up an equality constraint binding for projection AST `ty`, or return `nil`.
% local
xar_t15_sk_find_eq(Ty, Eqs) ->
    case (not (is_list(Eqs) andalso Eqs =/= [])) of
        true -> nil;
        false -> case al_truthy(xar_t15_sk_ty_eq_p(Ty, caar(Eqs))) of
            true -> cdar(Eqs);
            false -> xar_t15_sk_find_eq(Ty, al_cdr(Eqs))
        end
    end.

%% Merge an enclosing `stbl` type-parameter map with a declaration's own map (inner wins).
xar_t15_sk_merge_tpset(Outer, Inner) ->
    case (Outer =:= nil orelse Outer =:= []) of
        true -> Inner;
        false -> case (Inner =:= nil orelse Inner =:= []) of
            true -> Outer;
            false -> xar_merge_map(Outer, Inner)
        end
    end.

%% Record a `let`/`let*` binding's declared or inferred raw Alien type in `stbl["__cur_var_tys"]`.
xar_t15_sk_bind_var_ty(Stbl, Sym, HasTy, Ty, Rhs) ->
    case ((Stbl =:= nil orelse Stbl =:= []) orelse (not is_atom(Sym)) orelse (al_str(Sym) =:= "_")) of
        true -> Stbl;
        false ->
            Ity = case al_truthy(HasTy) of
                true -> Ty;
                false -> xar_t15_infer(Rhs, Stbl)
            end,
            Vt = al_map_get_or(Stbl, "__cur_var_tys", #{}),
            al_put(Stbl, "__cur_var_tys", al_put(Vt, string:lowercase(al_str(Sym)), Ity))
    end.

%% Resolve the canonical record field entry for `(get m ':k)` / `(get-or m ':k d)`, expanding aliases.
xar_t15_sk_record_field_for(MExpr, KExpr, Env, Stbl) ->
    case (not ((is_list(KExpr) andalso KExpr =/= []) andalso
        (al_car(KExpr) =:= quote) andalso
        al_pairp(al_cdr(KExpr)) andalso
        is_atom(al_car(al_cdr(KExpr))) andalso
        al_truthy(string_eq_at(al_str(al_car(al_cdr(KExpr))), 0, ":")))) of
        true -> nil;
        false ->
            Mty0 = xar_t15_infer(MExpr, Stbl),
            Mty = case (al_truthy(Stbl) andalso is_atom(Mty0)) of
                true -> xar_expand_ty_alias(Mty0, Env, Stbl, 8);
                false -> Mty0
            end,
            Rinfo = case (Mty =:= nil orelse Mty =:= []) of
                true -> nil;
                false -> xar_t15_record_info(Mty, Env, Stbl)
            end,
            case (Rinfo =:= nil orelse Rinfo =:= []) of
                true -> nil;
                false -> xar_t15_record_field(Rinfo, al_car(al_cdr(KExpr)))
            end
    end.

%% Format a single-line comment describing a T15 trait's `:super` constraints, or `""` when none exist.
% local
% -spec xar_t15_sk_supers_cmt(any(), string()) -> string().
xar_t15_sk_supers_cmt(Supers, Pad) ->
    case (Supers =:= nil orelse Supers =:= []) of
        true -> "";
        false ->
            Items = xar_map_list(
                Supers,
                fun(S) -> (al_str(al_car(S)) ++ "(" ++ string_join(xar_map_list(al_cdr(S), fun(X) -> al_str(X) end), ", ") ++ ")") end
            ),
            (Pad ++ "// supertraits: " ++ xar_sanitize_comment(string_join(Items, ", "), nil) ++ "\n")
    end.

%% Find an impl's `(:type Name T)` entry matching lowercased associated type name `alow`.
% local
% -spec xar_t15_sk_find_assoc_entry(string(), any()) -> any().
xar_t15_sk_find_assoc_entry(Alow, Entries) ->
    case (not (is_list(Entries) andalso Entries =/= [])) of
        true -> nil;
        false -> case (string:lowercase(al_str(al_car(al_cdr(al_car(Entries))))) =:= Alow) of
            true -> al_car(Entries);
            false -> xar_t15_sk_find_assoc_entry(Alow, al_cdr(Entries))
        end
    end.

%% Order an impl's associated type bindings to match its trait's declaration order.
% local
xar_t15_sk_ordered_assocs(Tf, ImplAssocs) ->
    Decls = case (Tf =:= nil orelse Tf =:= []) of
        true -> nil;
        false -> xar_t15_assocs(Tf)
    end,
    case (Decls =:= nil orelse Decls =:= []) of
        true -> ImplAssocs;
        false -> xar_t15_sk_order_assocs_loop(Decls, ImplAssocs, nil)
    end.

%% Tail-recursive alignment loop for `xar-t15-sk-ordered-assocs`.
% local
xar_t15_sk_order_assocs_loop(Decls, ImplAssocs, Acc) ->
    case (not (is_list(Decls) andalso Decls =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Hit = xar_t15_sk_find_assoc_entry(string:lowercase(al_str(al_car(al_cdr(al_car(Decls))))), ImplAssocs),
            xar_t15_sk_order_assocs_loop(
                al_cdr(Decls),
                ImplAssocs,
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> Acc;
                    false -> al_cons(Hit, Acc)
                end
            )
    end.

%% Seed a set map from a list of string keys.
% local
% -spec xar_t15_sk_str_set(any(), any()) -> map().
xar_t15_sk_str_set(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> xar_t15_sk_str_set(al_cdr(Xs), al_put(Acc, al_car(Xs), true))
    end.

%% Extract a module qualifier prefix from a method symbol like `m/convert` when the trait name lacked one.
% local
% -spec xar_t15_sk_method_mod_pfx(any(), string(), any(), any()) -> string().
xar_t15_sk_method_mod_pfx(Method, Lang, Env, Kw) ->
    case (not is_atom(Method)) of
        true -> "";
        false ->
            Ms = al_str(Method),
            Sl = xar_last_slash_loop(Ms, 0, al_len(Ms), -1),
            case (Sl =< 0) of
                true -> "";
                false ->
                    Mlow = string:lowercase(al_sub(Ms, 0, Sl)),
                    Cm = xar_env_curmod(Env),
                    case ((not (Cm =:= nil orelse Cm =:= [])) andalso (Cm =:= Mlow)) of
                        true -> "";
                        false ->
                            (case (Lang =:= "swift") of
    true -> xar_sw_mod_ns(Mlow, Kw);
    false -> xar_kt_mod_ns(Mlow, Kw)
end ++ ".")
                    end
            end
    end.

%% Extract the base symbol name from a raw `impl` constraint entry (`a` or `(a Show ...)`).
% local
xar_t15_sk_cons_sym(C) ->
    case (is_list(C) andalso C =/= []) of
        true -> al_car(C);
        false -> C
    end.

%% Format a `// requires: ...` note for parameterized impl shorthand bounds, or `""` when unconstrained.
% local
% -spec xar_t15_sk_requires_cmt(any(), any(), string()) -> string().
xar_t15_sk_requires_cmt(ConsList, Tpset, Pad) ->
    Parts = xar_t15_sk_req_parts(ConsList, Tpset, nil),
    case (Parts =:= nil orelse Parts =:= []) of
        true -> "";
        false -> (Pad ++ "// requires: " ++ xar_sanitize_comment(string_join(Parts, ", "), nil) ++ "\n")
    end.

%% Collect `A: Show` constraint strings from a parameterized impl's constraint list.
% local
xar_t15_sk_req_parts(Cs, Tpset, Acc) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Cs),
            case ((is_list(C) andalso C =/= []) andalso al_pairp(al_cdr(C))) of
                true ->
                    Tv = al_map_get_or(Tpset, string:lowercase(al_str(al_car(C))), al_str(al_car(C))),
                    Bs = string_join(xar_map_list(al_cdr(C), fun(B) -> al_str(B) end), " & "),
                    xar_t15_sk_req_parts(al_cdr(Cs), Tpset, al_cons((Tv ++ ": " ++ Bs), Acc));
                false -> xar_t15_sk_req_parts(al_cdr(Cs), Tpset, Acc)
            end
    end.

%% ---- Swift Wave-T15 Support ----
%% Render a typed Swift record field read (`(c[":host"] as! String)` or `(c[":timeout"] as? Int64)`), or `nil`.
xar_t15_sw_record_get(MExpr, KExpr, Env, Stbl) ->
    Fld = xar_t15_sk_record_field_for(MExpr, KExpr, Env, Stbl),
    case (Fld =:= nil orelse Fld =:= []) of
        true -> nil;
        false ->
            Opt = xar_t15_record_optional_p(Fld),
            Fty = xar_t15_record_field_type(Fld),
            IsOptTy = xar_ty_opt_p(Fty),
            Bty = case al_truthy(IsOptTy) of
                true -> al_car(al_cdr(Fty));
                false -> Fty
            end,
            Rty = xar_strip_blk_cmts(xar_sw_render_type_tp(Bty, xar_env_kw(Env), Env, Stbl, nil)),
            Recv = xar_sw_wrap_recv(xar_sw_render_expr(MExpr, Env, Stbl)),
            Ks = xar_sw_render_expr(KExpr, Env, Stbl),
            Base = (Recv ++ "[" ++ Ks ++ "]"),
            case ((Rty =:= "Any") orelse (Rty =:= "Any?")) of
                true -> Base;
                false -> case (al_truthy(Opt) orelse al_truthy(IsOptTy)) of
                    true -> ("(" ++ Base ++ " as? " ++ Rty ++ ")");
                    false -> ("(" ++ Base ++ " as! " ++ Rty ++ ")")
                end
            end
    end.

%% Render a typed Swift record `get-or` read preserving presence semantics for optional nullable fields, or `nil`.
xar_t15_sw_record_get_or(MExpr, KExpr, DExpr, Env, Stbl) ->
    Fld = xar_t15_sk_record_field_for(MExpr, KExpr, Env, Stbl),
    case (Fld =:= nil orelse Fld =:= []) of
        true -> nil;
        false ->
            Fty = xar_t15_record_field_type(Fld),
            IsOptTy = xar_ty_opt_p(Fty),
            Bty = case al_truthy(IsOptTy) of
                true -> al_car(al_cdr(Fty));
                false -> Fty
            end,
            Rty = xar_strip_blk_cmts(xar_sw_render_type_tp(Bty, xar_env_kw(Env), Env, Stbl, nil)),
            Recv = xar_sw_wrap_recv(xar_sw_render_expr(MExpr, Env, Stbl)),
            Ks = xar_sw_render_expr(KExpr, Env, Stbl),
            Ds = xar_sw_render_expr(DExpr, Env, Stbl),
            case ((Rty =:= "Any") orelse (Rty =:= "Any?")) of
                true -> nil;
                false -> case al_truthy(IsOptTy) of
                    true -> ("(" ++ Recv ++ ".index(forKey: " ++ Ks ++ ") != nil ? (" ++ Recv ++ "[" ++ Ks ++ "] as? " ++ Rty ++ ") : " ++ Ds ++ ")");
                    false -> ("(" ++ Recv ++ "[" ++ Ks ++ "] as? " ++ Rty ++ " ?? " ++ Ds ++ ")")
                end
            end
    end.

%% Build the Swift witness type name (`Convert_i64_str` concrete, `ConvertPairStr` parameterized) with optional module prefix.
% local
% -spec xar_t15_sw_witness_name(any(), any(), boolean(), boolean(), any(), any(), any()) -> string().
xar_t15_sw_witness_name(Trait, Patterns, IsParam, DeclP, Method, Env, Stbl) ->
    Kw = xar_env_kw(Env),
    BareTr = al_sym(xar_key_base(al_str(Trait))),
    Tqual = xar_sw_lookup_pascal(al_str(Trait), Env, Stbl, Kw),
    Raw = xar_t15_witness_raw(BareTr, Patterns),
    {values, Mpfx0, Bare} = xar_t15_sk_split_qual(Tqual),
    Mpfx = case al_truthy(DeclP) of
        true -> "";
        false -> case (al_len(Mpfx0) > 0) of
            true -> Mpfx0;
            false -> xar_t15_sk_method_mod_pfx(Method, "swift", Env, Kw)
        end
    end,
    case al_truthy(IsParam) of
        true -> (Mpfx ++ xar_sw_pascal_ident(Raw, Kw));
        false ->
            Plen = al_len(xar_label_ident(al_str(BareTr))),
            Suf = case (Plen < al_len(Raw)) of
                true -> al_sub(Raw, Plen, al_len(Raw));
                false -> ""
            end,
            (Mpfx ++ Bare ++ Suf)
    end.

%% Render a Swift concrete or generic witness type expression (`Convert_i64_str` or `ConvertPairStr<Int64, String>`).
% local
% -spec xar_t15_sw_witness_type(any(), any(), any(), any(), any(), any()) -> string().
xar_t15_sw_witness_type(Trait, Patterns, ImplTypes, Method, Env, Stbl) ->
    Base = xar_t15_sw_witness_name(
        Trait,
        Patterns,
        (is_list(ImplTypes) andalso ImplTypes =/= []),
        nil,
        Method,
        Env,
        Stbl
    ),
    case (is_list(ImplTypes) andalso ImplTypes =/= []) of
        true ->
            Targs = xar_sw_render_type_list(ImplTypes, xar_env_kw(Env), Env, Stbl, nil, nil),
            (Base ++ "<" ++ string_join(Targs, ", ") ++ ">");
        false -> Base
    end.

%% Match a projection's owning trait and arguments against active Swift witness constraints in `stbl`.
% local
% -spec xar_t15_sw_match_witness(any(), string(), any(), any()) -> any().
xar_t15_sw_match_witness(Wlist, Owner, ProjArgs, ExactOnly) ->
    case (not (is_list(Wlist) andalso Wlist =/= [])) of
        true -> nil;
        false ->
            W = al_car(Wlist),
            Wkey = al_at(W, 1),
            SameTr = ((Wkey =:= Owner) orelse (xar_key_base(Wkey) =:= xar_key_base(Owner))),
            case (al_truthy(SameTr) andalso
                ((not al_truthy(ExactOnly)) orelse al_truthy(xar_t15_sk_ty_eq_p(al_at(W, 2), ProjArgs)))) of
                true -> al_at(W, 0);
                false -> xar_t15_sw_match_witness(al_cdr(Wlist), Owner, ProjArgs, ExactOnly)
            end
    end.

%% Render a Wave-T15 associated type projection in Swift (`Elem` inside its protocol, `W.Elem` in generic scope).
% -spec xar_t15_sw_render_projection(any(), any(), any(), any(), any()) -> string().
xar_t15_sw_render_projection(Ty, Kw, Env, Stbl, EffTp) ->
    Alow = xar_key_base(string:lowercase(al_str(al_car(Ty)))),
    Apas = xar_sw_pascal_ident(xar_key_base(al_str(al_car(Ty))), Kw),
    case ((not (EffTp =:= nil orelse EffTp =:= [])) andalso maps:is_key(Alow, EffTp)) of
        true -> maps:get(Alow, EffTp, nil);
        false ->
            Owner = xar_t15_projection_trait(Ty, Stbl),
            Okey = case (Owner =:= nil orelse Owner =:= []) of
                true -> "";
                false -> string:lowercase(al_str(Owner))
            end,
            Wlist = case (Stbl =:= nil orelse Stbl =:= []) of
                true -> nil;
                false -> maps:get("__sw_t15_wlist", Stbl, nil)
            end,
            Hit = case xar_t15_sw_match_witness(Wlist, Okey, al_cdr(Ty), true) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xar_t15_sw_match_witness(Wlist, Okey, al_cdr(Ty), nil)
            end,
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> (Hit ++ "." ++ Apas);
                false -> xar_t15_projection_param(Ty)
            end
    end.

%% Emit `associatedtype` lines for a Swift T15 protocol's own type parameters.
% local
% -spec xar_t15_sw_tp_assoc_lines(any(), integer(), any()) -> string().
xar_t15_sw_tp_assoc_lines(Tvars, Lvl, Acc) ->
    case (not (is_list(Tvars) andalso Tvars =/= [])) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xar_t15_sw_tp_assoc_lines(
                al_cdr(Tvars),
                Lvl,
                al_cons((xar_sw_indent(Lvl) ++ "associatedtype " ++ al_car(Tvars) ++ "\n"), Acc)
            )
    end.

%% Emit `associatedtype` lines (with optional protocol bounds) for a trait's `(:type ...)` entries.
% local
% -spec xar_t15_sw_assoc_lines(any(), integer(), any(), any(), any(), any()) -> string().
xar_t15_sw_assoc_lines(Assocs, Lvl, Env, Stbl, Kw, Acc) ->
    case (not (is_list(Assocs) andalso Assocs =/= [])) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            A = al_car(Assocs),
            Aname = xar_sw_pascal_ident(al_str(al_car(al_cdr(A))), Kw),
            Bs = xar_map_list(al_cdr(al_cdr(A)), fun(B) -> xar_sw_lookup_pascal(al_str(B), Env, Stbl, Kw) end),
            Bsuf = case (Bs =:= nil orelse Bs =:= []) of
                true -> "";
                false -> (": " ++ string_join(Bs, " & "))
            end,
            xar_t15_sw_assoc_lines(
                al_cdr(Assocs),
                Lvl,
                Env,
                Stbl,
                Kw,
                al_cons((xar_sw_indent(Lvl) ++ "associatedtype " ++ Aname ++ Bsuf ++ "\n"), Acc)
            )
    end.

%% Register a trait's associated type names in `tpset` so bare `Elem` resolves inside protocol method signatures.
% local
% -spec xar_t15_sw_bind_assocs_tp(any(), any(), any()) -> map().
xar_t15_sw_bind_assocs_tp(Assocs, Kw, Tpset) ->
    case (not (is_list(Assocs) andalso Assocs =/= [])) of
        true -> Tpset;
        false ->
            Nm = al_str(al_car(al_cdr(al_car(Assocs)))),
            Apas = xar_sw_pascal_ident(Nm, Kw),
            xar_t15_sw_bind_assocs_tp(al_cdr(Assocs), Kw, al_put(Tpset, string:lowercase(Nm), Apas))
    end.

%% Render `static func` requirement lines for a Swift T15 witness protocol.
% local
% -spec xar_t15_sw_trait_methods(any(), integer(), any(), any(), any(), any(), any()) -> string().
xar_t15_sw_trait_methods(Ms, Lvl, Env, Stbl, Kw, Tpset, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            {values, Mraw, Params, HasRet, Ret} = xar_trait_method_parts(al_car(Ms)),
            {values, Pn, Pt, _Hr, _Pr, _Uq, _E2} = xar_sw_bind_params(Params, nil, Env, Stbl),
            Rty = case al_truthy(HasRet) of
                true -> xar_sw_render_type_tp(Ret, Kw, Env, Stbl, Tpset);
                false -> "Any"
            end,
            xar_t15_sw_trait_methods(
                al_cdr(Ms),
                Lvl,
                Env,
                Stbl,
                Kw,
                Tpset,
                al_cons((xar_sw_indent(Lvl) ++ "static func " ++ xar_sw_sanitize_ident(Mraw, Kw) ++ "(" ++ xar_sw_fmt_fn_params(Pn, Pt, nil, nil) ++ ") -> " ++ Rty ++ "\n"), Acc)
            )
    end.

%% Render a multi-parameter or associated-type `(trait ...)` as a Swift witness `protocol`.
% -spec xar_t15_sw_render_trait(any(), integer(), any(), any()) -> string().
xar_t15_sw_render_trait(F, Lvl, Env, Stbl) ->
    {values, Traw, _Tv} = xar_trait_hdr(F),
    Kw = xar_env_kw(Env),
    Pad = xar_sw_indent(Lvl),
    Tname = xar_sw_lookup_pascal(Traw, Env, Stbl, Kw),
    Tps = xar_tparam_strs(xar_t15_trait_params(F), nil),
    Assocs = xar_t15_assocs(F),
    Scmt = xar_t15_sk_supers_cmt(xar_trait_supers(F), Pad),
    {values, Tvars, Tpset0} = xar_disambig_tparams(Tps, Kw, true),
    Tpset = xar_t15_sw_bind_assocs_tp(
        Assocs,
        Kw,
        case (Tpset0 =:= nil orelse Tpset0 =:= []) of
            true -> #{};
            false -> Tpset0
        end
    ),
    StblTp = xar_stbl_with_tpset(Stbl, Tpset),
    Blvl = al_wrap((Lvl + 1)),
    (Scmt ++ Pad ++ "protocol " ++ Tname ++ " {\n" ++ xar_t15_sw_tp_assoc_lines(Tvars, Blvl, nil) ++ xar_t15_sw_assoc_lines(Assocs, Blvl, Env, Stbl, Kw, nil) ++ xar_t15_sw_trait_methods(xar_trait_methods(F), Blvl, Env, StblTp, Kw, Tpset, nil) ++ Pad ++ "}\n\n").

%% Keep only non-T15 protocol bounds for Swift generic witness struct constraints (`A: Show`).
% local
xar_t15_sw_filter_proto_bounds(Bs, Env, Stbl, Kw, Acc) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Braw = al_str(al_car(Bs)),
            Tf = xar_trait_form_of(xar_resolve_trait_key_env(Braw, Env, Stbl), Stbl),
            xar_t15_sw_filter_proto_bounds(
                al_cdr(Bs),
                Env,
                Stbl,
                Kw,
                case ((not (Tf =:= nil orelse Tf =:= [])) andalso al_truthy(xar_t15_trait_p(Tf))) of
                    true -> Acc;
                    false -> al_cons(xar_sw_lookup_pascal(Braw, Env, Stbl, Kw), Acc)
                end
            )
    end.

%% Build disambiguated Swift generic parameter declarations for a parameterized witness `struct`.
% local
xar_t15_sw_impl_tparams_loop(Cs, Taken, Kw, Env, Stbl, AccD, AccTp) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> {values, lists:reverse(AccD), AccTp};
        false ->
            C = al_car(Cs),
            Low = string:lowercase(al_str(xar_t15_sk_cons_sym(C))),
            Base = xar_sw_pascal_ident(Low, Kw),
            Tv = case maps:is_key(Base, Taken) of
                true -> xar_tparam_fresh(Base, 2, Taken);
                false -> Base
            end,
            Bs = case ((is_list(C) andalso C =/= []) andalso al_pairp(al_cdr(C))) of
                true -> xar_t15_sw_filter_proto_bounds(al_cdr(C), Env, Stbl, Kw, nil);
                false -> nil
            end,
            Decl = case (Bs =:= nil orelse Bs =:= []) of
                true -> Tv;
                false -> (Tv ++ ": " ++ string_join(Bs, " & "))
            end,
            xar_t15_sw_impl_tparams_loop(
                al_cdr(Cs),
                al_put(Taken, Tv, true),
                Kw,
                Env,
                Stbl,
                al_cons(Decl, AccD),
                al_put(AccTp, Low, Tv)
            )
    end.

%% Emit `typealias Name = Type` lines pairing protocol associatedtype names with impl types.
% local
% -spec xar_t15_sw_typealias_lines(any(), any(), integer(), any(), any(), any(), any(), any()) -> string().
xar_t15_sw_typealias_lines(Anames, Tys, Lvl, Kw, Env, Stbl, Tpset, Acc) ->
    case ((not (is_list(Anames) andalso Anames =/= [])) orelse (not (is_list(Tys) andalso Tys =/= []))) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Rhs = xar_sw_render_type_tp(al_car(Tys), Kw, Env, Stbl, Tpset),
            xar_t15_sw_typealias_lines(
                al_cdr(Anames),
                al_cdr(Tys),
                Lvl,
                Kw,
                Env,
                Stbl,
                Tpset,
                al_cons((xar_sw_indent(Lvl) ++ "typealias " ++ al_car(Anames) ++ " = " ++ Rhs ++ "\n"), Acc)
            )
    end.

%% Emit `typealias Elem = Type` lines for an impl's `(:type Name T)` bindings.
% local
% -spec xar_t15_sw_assoc_bindings(any(), integer(), any(), any(), any(), any(), any()) -> string().
xar_t15_sw_assoc_bindings(Assocs, Lvl, Kw, Env, Stbl, Tpset, Acc) ->
    case (not (is_list(Assocs) andalso Assocs =/= [])) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            A = al_car(Assocs),
            Aname = xar_sw_pascal_ident(al_str(al_car(al_cdr(A))), Kw),
            Rhs = xar_sw_render_type_tp(al_nth(2, A), Kw, Env, Stbl, Tpset),
            xar_t15_sw_assoc_bindings(
                al_cdr(Assocs),
                Lvl,
                Kw,
                Env,
                Stbl,
                Tpset,
                al_cons((xar_sw_indent(Lvl) ++ "typealias " ++ Aname ++ " = " ++ Rhs ++ "\n"), Acc)
            )
    end.

%% Render each method of a Swift T15 witness `enum`/`struct` as a `static func`.
% local
% -spec xar_t15_sw_impl_methods(any(), integer(), any(), any(), any()) -> string().
xar_t15_sw_impl_methods(Ds, Lvl, Env, Stbl, Acc) ->
    case (not (is_list(Ds) andalso Ds =/= [])) of
        true -> xar_t15_sk_trim_trail_nl(bytes_concat(lists:reverse(Acc)));
        false ->
            xar_t15_sw_impl_methods(
                al_cdr(Ds),
                Lvl,
                Env,
                Stbl,
                al_cons(xar_sw_render_defun_env(al_car(Ds), "pub", Lvl, true, Env, Stbl), Acc)
            )
    end.

%% Render a Wave-T15 `(impl ...)` as a Swift witness `enum` (concrete) or generic `struct` (parameterized).
% -spec xar_t15_sw_render_impl(any(), integer(), any(), any()) -> string().
xar_t15_sw_render_impl(F, Lvl, Env, Stbl) ->
    Kw = xar_env_kw(Env),
    Pad = xar_sw_indent(Lvl),
    TraitSym = xar_t15_impl_trait(F),
    Tname = xar_sw_lookup_pascal(al_str(TraitSym), Env, Stbl, Kw),
    Tf = xar_trait_form_of(xar_resolve_trait_key_env(al_str(TraitSym), Env, Stbl), Stbl),
    ImplTys = xar_t15_impl_types(F),
    ConsList = xar_impl_cons(F),
    IsParam = (is_list(ConsList) andalso ConsList =/= []),
    Wname = xar_t15_sw_witness_name(TraitSym, ImplTys, IsParam, true, nil, Env, Stbl),
    TfTps = case (Tf =:= nil orelse Tf =:= []) of
        true -> nil;
        false -> xar_tparam_strs(xar_t15_trait_params(Tf), nil)
    end,
    Assocs = xar_t15_sk_ordered_assocs(Tf, xar_t15_assocs(F)),
    Blvl = al_wrap((Lvl + 1)),
    {values, ProtoTvs, _Ptm} = xar_disambig_tparams(TfTps, Kw, true),
    Taken0 = xar_t15_sk_str_set(
        xar_append_fast(
            ProtoTvs,
            xar_map_list(Assocs, fun(A) -> xar_sw_pascal_ident(al_str(al_car(al_cdr(A))), Kw) end)
        ),
        #{}
    ),
    {values, Idecls, ImplTp} = case al_truthy(IsParam) of
        true -> xar_t15_sw_impl_tparams_loop(ConsList, Taken0, Kw, Env, Stbl, nil, #{});
        false -> {values, nil, nil}
    end,
    Tdecl = case (Idecls =:= nil orelse Idecls =:= []) of
        true -> "";
        false -> ("<" ++ string_join(Idecls, ", ") ++ ">")
    end,
    KwDecl = case al_truthy(IsParam) of
        true -> "struct ";
        false -> "enum "
    end,
    StblIm = xar_stbl_with_tpset(Stbl, ImplTp),
    (Pad ++ KwDecl ++ Wname ++ Tdecl ++ ": " ++ Tname ++ " {\n" ++ xar_t15_sw_typealias_lines(ProtoTvs, ImplTys, Blvl, Kw, Env, StblIm, ImplTp, nil) ++ xar_t15_sw_assoc_bindings(Assocs, Blvl, Kw, Env, StblIm, ImplTp, nil) ++ xar_t15_sw_impl_methods(xar_impl_members(F), Blvl, Env, StblIm, nil) ++ Pad ++ "}\n\n").

%% Build `W.A == A`, `W.B == B` Swift `where` equalities pairing a protocol's associatedtypes with constraint args.
% local
% -spec xar_t15_sw_where_trait_eqs(string(), any(), any(), any(), any(), any(), any(), any()) -> any().
xar_t15_sw_where_trait_eqs(Wname, ProtoTvs, Cargs, Kw, Env, Stbl, Tpset, Acc) ->
    case ((not (is_list(ProtoTvs) andalso ProtoTvs =/= [])) orelse
        (not (is_list(Cargs) andalso Cargs =/= []))) of
        true -> lists:reverse(Acc);
        false ->
            Rhs = xar_sw_render_type_tp(al_car(Cargs), Kw, Env, Stbl, Tpset),
            xar_t15_sw_where_trait_eqs(
                Wname,
                al_cdr(ProtoTvs),
                al_cdr(Cargs),
                Kw,
                Env,
                Stbl,
                Tpset,
                al_cons((Wname ++ "." ++ al_car(ProtoTvs) ++ " == " ++ Rhs), Acc)
            )
    end.

%% Walk `:where` trait constraints to synthesize Swift witness type/value parameters, `where` clauses, and lookup tables.
% local
% -spec xar_t15_sw_prep_where_loop(any(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xar_t15_sw_prep_where_loop(Cs, Wi, Nw, TakenT, TakenV, Tpset, Env, Stbl, Wtps, Wps, Wcls, Dmap, Wlist) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> {values, lists:reverse(Wtps), lists:reverse(Wps), lists:reverse(Wcls), Dmap, lists:reverse(Wlist)};
        false ->
            C = al_car(Cs),
            case (al_car(C) =:= '=') of
                true ->
                    xar_t15_sw_prep_where_loop(
                        al_cdr(Cs),
                        Wi,
                        Nw,
                        TakenT,
                        TakenV,
                        Tpset,
                        Env,
                        Stbl,
                        Wtps,
                        Wps,
                        Wcls,
                        Dmap,
                        Wlist
                    );
                false ->
                    Kw = xar_env_kw(Env),
                    Traw = al_str(al_car(C)),
                    Pname = xar_sw_lookup_pascal(Traw, Env, Stbl, Kw),
                    Tkey = xar_resolve_trait_key_env(Traw, Env, Stbl),
                    Tf = xar_trait_form_of(Tkey, Stbl),
                    Wty = xar_t15_sk_fresh_w("W", Wi, Nw, TakenT),
                    Wval = xar_t15_sk_fresh_w("w", Wi, Nw, TakenV),
                    TfTps = case (Tf =:= nil orelse Tf =:= []) of
                        true -> nil;
                        false -> xar_tparam_strs(xar_t15_trait_params(Tf), nil)
                    end,
                    {values, ProtoTvs, _Ptm} = xar_disambig_tparams(TfTps, Kw, true),
                    Eqs = xar_t15_sw_where_trait_eqs(Wty, ProtoTvs, al_cdr(C), Kw, Env, Stbl, Tpset, nil),
                    Wcls2 = xar_rev_append(Eqs, Wcls),
                    Dmap2 = al_put(Dmap, ("__xar_w" ++ al_str(Wi)), al_vec([Wty, Wval])),
                    Wlist2 = al_cons(al_vec([Wty, Tkey, al_cdr(C)]), Wlist),
                    xar_t15_sw_prep_where_loop(
                        al_cdr(Cs),
                        al_wrap((Wi + 1)),
                        Nw,
                        al_put(TakenT, Wty, true),
                        al_put(TakenV, Wval, true),
                        Tpset,
                        Env,
                        Stbl,
                        al_cons((Wty ++ ": " ++ Pname), Wtps),
                        al_cons(("_ " ++ Wval ++ ": " ++ Wty ++ ".Type"), Wps),
                        Wcls2,
                        Dmap2,
                        Wlist2
                    )
            end
    end.

%% Append rendered `(= proj target)` equalities (`W.Elem == Int64`) to a Swift `where` clause list.
% local
xar_t15_sw_eq_clauses(Eqs, Kw, Env, Stbl, Tpset, Acc) ->
    case (not (is_list(Eqs) andalso Eqs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Eqs),
            Ls = xar_sw_render_type_tp(al_car(P), Kw, Env, Stbl, Tpset),
            Rs = xar_sw_render_type_tp(al_cdr(P), Kw, Env, Stbl, Tpset),
            xar_t15_sw_eq_clauses(al_cdr(Eqs), Kw, Env, Stbl, Tpset, al_cons((Ls ++ " == " ++ Rs), Acc))
    end.

%% Prepare Swift `:where` witness generics, leading witness parameters, `where` clause suffix, and scoped `stbl`.
xar_t15_sw_prep_where(WhereCs, Tvars, RawParams, Tpset, Env, Stbl) ->
    case (WhereCs =:= nil orelse WhereCs =:= []) of
        true -> {values, Tvars, nil, "", Stbl};
        false ->
            Nw = xar_t15_sk_count_where_traits(WhereCs, 0),
            TakenT = xar_t15_sk_str_set(Tvars, #{}),
            TakenV = xar_t15_sk_raw_param_set(RawParams, #{}),
            {values, Wtps, Wps, Wcls0, Dmap, Wlist} = xar_t15_sw_prep_where_loop(
                WhereCs,
                0,
                Nw,
                TakenT,
                TakenV,
                Tpset,
                Env,
                Stbl,
                nil,
                nil,
                nil,
                #{},
                nil
            ),
            StblW = al_put(al_put(Stbl, "__sw_t15_dict_map", Dmap), "__sw_t15_wlist", Wlist),
            Eqs = xar_t15_sk_collect_eqs(WhereCs, nil),
            EqCls = xar_t15_sw_eq_clauses(Eqs, xar_env_kw(Env), Env, StblW, Tpset, nil),
            AllCls = xar_append_fast(Wcls0, EqCls),
            Wstr = case (AllCls =:= nil orelse AllCls =:= []) of
                true -> "";
                false -> (" where " ++ string_join(AllCls, ", "))
            end,
            {values, xar_append_fast(Tvars, Wtps), Wps, Wstr, StblW}
    end.

%% Render a Wave-T15 static or scoped witness method call in Swift (`Convert_i64_str.convert(x)` or `W.convert(x)`).
% -spec xar_t15_sw_render_call(any(), any(), any()) -> string().
xar_t15_sw_render_call(Args, Env, Stbl) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args)))) of
        true -> "nil";
        false ->
            Info = al_car(Args),
            Method = al_car(al_cdr(Args)),
            Cargs = xar_sw_render_expr_list(al_cdr(al_cdr(Args)), Env, Stbl, nil),
            Kw = xar_env_kw(Env),
            Mname = xar_sw_sanitize_ident(xar_key_base(al_str(Method)), Kw),
            Dict = al_nth(4, Info),
            Dmap = case (Stbl =:= nil orelse Stbl =:= []) of
                true -> nil;
                false -> maps:get("__sw_t15_dict_map", Stbl, nil)
            end,
            Recv = case (not (Dict =:= nil orelse Dict =:= [])) of
                true ->
                    Hit = case (Dmap =:= nil orelse Dmap =:= []) of
                        true -> nil;
                        false -> maps:get(al_str(Dict), Dmap, nil)
                    end,
                    case (not (Hit =:= nil orelse Hit =:= [])) of
                        true -> al_at(Hit, 0);
                        false -> xar_sw_pascal_ident(al_str(Dict), Kw)
                    end;
                false -> xar_t15_sw_witness_type(al_nth(0, Info), al_nth(1, Info), al_nth(3, Info), Method, Env, Stbl)
            end,
            xar_fmt_delim((Recv ++ "." ++ Mname ++ "("), ")", Cargs, "    ", nil, 96)
    end.

%% Render one Swift witness metatype argument (`Convert_i64_str.self`, `SeqList<Int64>.self`, or scoped `w`).
% local
% -spec xar_t15_sw_witness_arg(any(), any(), any(), any()) -> string().
xar_t15_sw_witness_arg(Wi, Fn, Env, Stbl) ->
    Dict = al_nth(4, Wi),
    Dmap = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get("__sw_t15_dict_map", Stbl, nil)
    end,
    case (not (Dict =:= nil orelse Dict =:= [])) of
        true ->
            Hit = case (Dmap =:= nil orelse Dmap =:= []) of
                true -> nil;
                false -> maps:get(al_str(Dict), Dmap, nil)
            end,
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> al_at(Hit, 1);
                false -> xar_sw_sanitize_ident(al_str(Dict), xar_env_kw(Env))
            end;
        false -> (xar_t15_sw_witness_type(al_nth(0, Wi), al_nth(1, Wi), al_nth(3, Wi), Fn, Env, Stbl) ++ ".self")
    end.

%% Render a call to a Swift constrained generic injecting witness metatype arguments before user arguments.
% -spec xar_t15_sw_render_generic_call(any(), any(), any()) -> string().
xar_t15_sw_render_generic_call(Args, Env, Stbl) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args)))) of
        true -> "nil";
        false ->
            Fn = al_car(Args),
            Infos = al_car(al_cdr(Args)),
            Wargs = xar_map_list(Infos, fun(Wi) -> xar_t15_sw_witness_arg(Wi, Fn, Env, Stbl) end),
            Uargs = xar_sw_render_expr_list(al_cdr(al_cdr(Args)), Env, Stbl, nil),
            Fname = xar_sw_env_lookup(al_str(Fn), Env, Stbl),
            xar_fmt_delim((Fname ++ "("), ")", xar_append_fast(Wargs, Uargs), "    ", nil, 96)
    end.

%% ---- Kotlin Wave-T15 Support ----
%% Check whether an expression is a Kotlin `Int`-returning length call needing `.toLong()` in `Long` return position.
% -spec xar_t15_kt_len_call_p(any()) -> boolean().
xar_t15_kt_len_call_p(Expr) ->
    case (is_list(Expr) andalso Expr =/= []) of
        true ->
            case is_atom(al_car(Expr)) of
                true ->
                    case (xar_proper_list_len(al_cdr(Expr)) =:= 1) of
                        true ->
                            begin
                                Hn = al_str(al_car(Expr)),
                                ((Hn =:= "len") orelse
                                    (Hn =:= "string-length") orelse
                                    (Hn =:= "vec-len") orelse
                                    (Hn =:= "map-len") orelse
                                    (Hn =:= "length") orelse
                                    (Hn =:= "i64-vec-len") orelse
                                    (Hn =:= "f64-vec-len") orelse
                                    (Hn =:= "i32-vec-len") orelse
                                    (Hn =:= "f32-vec-len") orelse
                                    (Hn =:= "u8-vec-len"))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Render a typed Kotlin record field read (`(c[":host"] as String)` or `(c[":timeout"] as? Long)`), or `nil`.
xar_t15_kt_record_get(MExpr, KExpr, Env, Stbl) ->
    Fld = xar_t15_sk_record_field_for(MExpr, KExpr, Env, Stbl),
    case (Fld =:= nil orelse Fld =:= []) of
        true -> nil;
        false ->
            Opt = xar_t15_record_optional_p(Fld),
            Fty = xar_t15_record_field_type(Fld),
            IsOptTy = xar_ty_opt_p(Fty),
            Bty = case al_truthy(IsOptTy) of
                true -> al_car(al_cdr(Fty));
                false -> Fty
            end,
            Rty = xar_strip_blk_cmts(xar_kt_render_type_tp(Bty, xar_env_kw(Env), Env, Stbl, nil)),
            Recv = xar_kt_wrap_recv(xar_kt_render_expr(MExpr, Env, Stbl)),
            Ks = xar_kt_render_expr(KExpr, Env, Stbl),
            Base = (Recv ++ "[" ++ Ks ++ "]"),
            case ((Rty =:= "Any") orelse (Rty =:= "Any?")) of
                true -> Base;
                false -> case (al_truthy(Opt) orelse al_truthy(IsOptTy)) of
                    true -> ("(" ++ Base ++ " as? " ++ Rty ++ ")");
                    false -> ("(" ++ Base ++ " as " ++ Rty ++ ")")
                end
            end
    end.

%% Render a typed Kotlin record `get-or` read preserving presence semantics for optional fields, or `nil`.
xar_t15_kt_record_get_or(MExpr, KExpr, DExpr, Env, Stbl) ->
    Fld = xar_t15_sk_record_field_for(MExpr, KExpr, Env, Stbl),
    case (Fld =:= nil orelse Fld =:= []) of
        true -> nil;
        false ->
            Fty = xar_t15_record_field_type(Fld),
            IsOptTy = xar_ty_opt_p(Fty),
            Bty = case al_truthy(IsOptTy) of
                true -> al_car(al_cdr(Fty));
                false -> Fty
            end,
            Rty = xar_strip_blk_cmts(xar_kt_render_type_tp(Bty, xar_env_kw(Env), Env, Stbl, nil)),
            Recv = xar_kt_wrap_recv(xar_kt_render_expr(MExpr, Env, Stbl)),
            Ks = xar_kt_render_expr(KExpr, Env, Stbl),
            Ds = xar_kt_render_expr(DExpr, Env, Stbl),
            case ((Rty =:= "Any") orelse (Rty =:= "Any?")) of
                true -> nil;
                false -> case al_truthy(IsOptTy) of
                    true -> ("(if (" ++ Recv ++ ".containsKey(" ++ Ks ++ ")) (" ++ Recv ++ "[" ++ Ks ++ "] as? " ++ Rty ++ ") else " ++ Ds ++ ")");
                    false -> ("(if (" ++ Recv ++ ".containsKey(" ++ Ks ++ ")) (" ++ Recv ++ "[" ++ Ks ++ "] as " ++ Rty ++ ") else " ++ Ds ++ ")")
                end
            end
    end.

%% Build the Kotlin witness type name (`ConvertI64Str`, `ConvertPairStr`, `SeqList`) with optional module prefix.
% local
% -spec xar_t15_kt_witness_name(any(), any(), boolean(), any(), any(), any()) -> string().
xar_t15_kt_witness_name(Trait, Patterns, DeclP, Method, Env, Stbl) ->
    Kw = xar_env_kw(Env),
    BareTr = al_sym(xar_key_base(al_str(Trait))),
    Tqual = xar_kt_lookup_pascal(al_str(Trait), Env, Stbl, Kw),
    Raw = xar_t15_witness_raw(BareTr, Patterns),
    {values, Mpfx0, _Bare} = xar_t15_sk_split_qual(Tqual),
    Mpfx = case al_truthy(DeclP) of
        true -> "";
        false -> case (al_len(Mpfx0) > 0) of
            true -> Mpfx0;
            false -> xar_t15_sk_method_mod_pfx(Method, "kotlin", Env, Kw)
        end
    end,
    (Mpfx ++ xar_kt_pascal_ident(Raw, Kw)).

%% Render a Kotlin witness expression (`ConvertI64Str`, `SeqList<Long>()`, or scoped `w`).
% local
% -spec xar_t15_kt_witness_expr(any(), any(), any(), any()) -> string().
xar_t15_kt_witness_expr(Wi, Method, Env, Stbl) ->
    Dict = al_nth(4, Wi),
    Kw = xar_env_kw(Env),
    Dmap = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get("__kt_t15_dict_map", Stbl, nil)
    end,
    case (not (Dict =:= nil orelse Dict =:= [])) of
        true ->
            Hit = case (Dmap =:= nil orelse Dmap =:= []) of
                true -> nil;
                false -> maps:get(al_str(Dict), Dmap, nil)
            end,
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> Hit;
                false -> xar_kt_sanitize_ident(al_str(Dict), Kw)
            end;
        false ->
            Base = xar_t15_kt_witness_name(al_nth(0, Wi), al_nth(1, Wi), nil, Method, Env, Stbl),
            Ity = al_nth(3, Wi),
            case (is_list(Ity) andalso Ity =/= []) of
                true ->
                    Targs = xar_kt_render_type_list(Ity, Kw, Env, Stbl, nil, nil),
                    (Base ++ "<" ++ string_join(Targs, ", ") ++ ">()");
                false -> Base
            end
    end.

%% Render a Wave-T15 associated type projection in Kotlin (`Elem` inside interface, target on `=`, else `ElemC`).
% -spec xar_t15_kt_render_projection(any(), any(), any(), any(), any()) -> string().
xar_t15_kt_render_projection(Ty, Kw, Env, Stbl, EffTp) ->
    Alow = xar_key_base(string:lowercase(al_str(al_car(Ty)))),
    case ((not (EffTp =:= nil orelse EffTp =:= [])) andalso maps:is_key(Alow, EffTp)) of
        true -> maps:get(Alow, EffTp, nil);
        false ->
            Eqs = case (Stbl =:= nil orelse Stbl =:= []) of
                true -> nil;
                false -> maps:get("__kt_t15_eqs", Stbl, nil)
            end,
            Hit = case (Eqs =:= nil orelse Eqs =:= []) of
                true -> nil;
                false -> xar_t15_sk_find_eq(Ty, Eqs)
            end,
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> xar_kt_render_type_tp(Hit, Kw, Env, Stbl, EffTp);
                false -> xar_t15_projection_param(Ty)
            end
    end.

%% Format a comment noting any bounds declared on a trait's `(:type ...)` entries for Kotlin.
% local
% -spec xar_t15_kt_assoc_bounds_cmt(any(), string(), any()) -> string().
xar_t15_kt_assoc_bounds_cmt(Assocs, Pad, Acc) ->
    case (not (is_list(Assocs) andalso Assocs =/= [])) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            A = al_car(Assocs),
            Bs = al_cdr(al_cdr(A)),
            xar_t15_kt_assoc_bounds_cmt(
                al_cdr(Assocs),
                Pad,
                case (Bs =:= nil orelse Bs =:= []) of
                    true -> Acc;
                    false -> al_cons((Pad ++ "// assoc " ++ xar_sanitize_comment(al_str(al_car(al_cdr(A))), nil) ++ ": " ++ xar_sanitize_comment(string_join(xar_map_list(Bs, fun(B) -> al_str(B) end), ", "), nil) ++ "\n"), Acc)
                end
            )
    end.

%% Render a multi-parameter or associated-type `(trait ...)` as a Kotlin `interface<A, B, Elem>`.
% -spec xar_t15_kt_render_trait(any(), integer(), any(), any()) -> string().
xar_t15_kt_render_trait(F, Lvl, Env, Stbl) ->
    {values, Traw, _Tv} = xar_trait_hdr(F),
    Kw = xar_env_kw(Env),
    Pad = xar_kt_indent(Lvl),
    Tname = xar_kt_lookup_pascal(Traw, Env, Stbl, Kw),
    Tps = xar_tparam_strs(xar_t15_trait_params(F), nil),
    Assocs = xar_t15_assocs(F),
    Atps = xar_map_list(Assocs, fun(A) -> string:lowercase(al_str(al_car(al_cdr(A)))) end),
    Scmt = xar_t15_sk_supers_cmt(xar_trait_supers(F), Pad),
    Acmt = xar_t15_kt_assoc_bounds_cmt(Assocs, Pad, nil),
    {values, Tvars, Tpset} = xar_disambig_tparams(xar_append_fast(Tps, Atps), Kw, true),
    StblTp = xar_stbl_with_tpset(Stbl, Tpset),
    Tdecl = case (Tvars =:= nil orelse Tvars =:= []) of
        true -> "";
        false -> ("<" ++ string_join(Tvars, ", ") ++ ">")
    end,
    (Scmt ++ Acmt ++ Pad ++ "interface " ++ Tname ++ Tdecl ++ " {\n" ++ xar_kt_trait_methods(xar_trait_methods(F), al_wrap((Lvl + 1)), Env, StblTp, Kw, Tpset, nil) ++ Pad ++ "}\n\n").

%% Render each method of a Kotlin T15 witness `object`/`class` as an `override fun`.
% local
% -spec xar_t15_kt_impl_methods(any(), integer(), any(), any(), any()) -> string().
xar_t15_kt_impl_methods(Ds, Lvl, Env, Stbl, Acc) ->
    case (not (is_list(Ds) andalso Ds =/= [])) of
        true -> xar_t15_sk_trim_trail_nl(bytes_concat(lists:reverse(Acc)));
        false ->
            xar_t15_kt_impl_methods(
                al_cdr(Ds),
                Lvl,
                Env,
                Stbl,
                al_cons(xar_kt_render_defun_env(al_car(Ds), "override", Lvl, Env, Stbl), Acc)
            )
    end.

%% Render a Wave-T15 `(impl ...)` as a Kotlin `object` (concrete) or generic `class` (parameterized).
% -spec xar_t15_kt_render_impl(any(), integer(), any(), any()) -> string().
xar_t15_kt_render_impl(F, Lvl, Env, Stbl) ->
    Kw = xar_env_kw(Env),
    Pad = xar_kt_indent(Lvl),
    TraitSym = xar_t15_impl_trait(F),
    Tname = xar_kt_lookup_pascal(al_str(TraitSym), Env, Stbl, Kw),
    Tf = xar_trait_form_of(xar_resolve_trait_key_env(al_str(TraitSym), Env, Stbl), Stbl),
    ImplTys = xar_t15_impl_types(F),
    ConsList = xar_impl_cons(F),
    IsParam = (is_list(ConsList) andalso ConsList =/= []),
    Wname = xar_t15_kt_witness_name(TraitSym, ImplTys, true, nil, Env, Stbl),
    Assocs = xar_t15_sk_ordered_assocs(Tf, xar_t15_assocs(F)),
    Atys = xar_map_list(Assocs, fun(A) -> al_nth(2, A) end),
    RawTps = case al_truthy(IsParam) of
        true -> xar_tparam_strs(xar_map_list(ConsList, fun xar_t15_sk_cons_sym/1), nil);
        false -> nil
    end,
    {values, Tvars, ImplTp} = xar_disambig_tparams(RawTps, Kw, true),
    StblIm = xar_stbl_with_tpset(Stbl, ImplTp),
    Iargs = xar_kt_render_type_list(xar_append_fast(ImplTys, Atys), Kw, Env, StblIm, ImplTp, nil),
    Tdecl = case (Tvars =:= nil orelse Tvars =:= []) of
        true -> "";
        false -> ("<" ++ string_join(Tvars, ", ") ++ ">")
    end,
    Rcmt = case al_truthy(IsParam) of
        true ->
            xar_t15_sk_requires_cmt(
                ConsList,
                case (ImplTp =:= nil orelse ImplTp =:= []) of
                    true -> #{};
                    false -> ImplTp
                end,
                Pad
            );
        false -> ""
    end,
    KwDecl = case al_truthy(IsParam) of
        true -> "class ";
        false -> "object "
    end,
    (Rcmt ++ Pad ++ KwDecl ++ Wname ++ Tdecl ++ " : " ++ Tname ++ "<" ++ string_join(Iargs, ", ") ++ "> {\n" ++ xar_t15_kt_impl_methods(xar_impl_members(F), al_wrap((Lvl + 1)), Env, StblIm, nil) ++ Pad ++ "}\n\n").

%% Render a constraint's associated type arguments for Kotlin, adding unresolved projections as synthetic type params.
% local
xar_t15_kt_constraint_assocs(Assocs, Cargs, Eqs, TakenT, Kw, Env, Stbl, Tpset, AccArgs, AccExtra) ->
    case (not (is_list(Assocs) andalso Assocs =/= [])) of
        true -> {values, lists:reverse(AccArgs), lists:reverse(AccExtra), TakenT};
        false ->
            Asym = al_car(al_cdr(al_car(Assocs))),
            Proj = al_cons(Asym, Cargs),
            EqHit = xar_t15_sk_find_eq(Proj, Eqs),
            case (not (EqHit =:= nil orelse EqHit =:= [])) of
                true ->
                    Ts = xar_kt_render_type_tp(EqHit, Kw, Env, Stbl, Tpset),
                    xar_t15_kt_constraint_assocs(
                        al_cdr(Assocs),
                        Cargs,
                        Eqs,
                        TakenT,
                        Kw,
                        Env,
                        Stbl,
                        Tpset,
                        al_cons(Ts, AccArgs),
                        AccExtra
                    );
                false ->
                    Sp = xar_t15_projection_param(Proj),
                    AddP = (not maps:is_key(Sp, TakenT)),
                    xar_t15_kt_constraint_assocs(
                        al_cdr(Assocs),
                        Cargs,
                        Eqs,
                        al_put(TakenT, Sp, true),
                        Kw,
                        Env,
                        Stbl,
                        Tpset,
                        al_cons(Sp, AccArgs),
                        case al_truthy(AddP) of
                            true -> al_cons(Sp, AccExtra);
                            false -> AccExtra
                        end
                    )
            end
    end.

%% Walk `:where` trait constraints to synthesize Kotlin dictionary parameters, synthetic projection type params, and dict map.
% local
% -spec xar_t15_kt_prep_where_loop(any(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xar_t15_kt_prep_where_loop(Cs, Wi, Nw, Eqs, TakenT, TakenV, Tpset, Env, Stbl, ExtraT, Wps, Dmap) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> {values, lists:reverse(ExtraT), lists:reverse(Wps), Dmap};
        false ->
            C = al_car(Cs),
            case (al_car(C) =:= '=') of
                true ->
                    xar_t15_kt_prep_where_loop(
                        al_cdr(Cs),
                        Wi,
                        Nw,
                        Eqs,
                        TakenT,
                        TakenV,
                        Tpset,
                        Env,
                        Stbl,
                        ExtraT,
                        Wps,
                        Dmap
                    );
                false ->
                    Kw = xar_env_kw(Env),
                    Traw = al_str(al_car(C)),
                    Tname = xar_kt_lookup_pascal(Traw, Env, Stbl, Kw),
                    Tf = xar_trait_form_of(xar_resolve_trait_key_env(Traw, Env, Stbl), Stbl),
                    Assocs = case (Tf =:= nil orelse Tf =:= []) of
                        true -> nil;
                        false -> xar_t15_assocs(Tf)
                    end,
                    Wval = xar_t15_sk_fresh_w("w", Wi, Nw, TakenV),
                    Rargs = xar_kt_render_type_list(al_cdr(C), Kw, Env, Stbl, Tpset, nil),
                    {values, Aargs, Ex2, TakenT2} = xar_t15_kt_constraint_assocs(Assocs, al_cdr(C), Eqs, TakenT, Kw, Env, Stbl, Tpset, nil, nil),
                    AllArgs = xar_append_fast(Rargs, Aargs),
                    Wdecl = (Wval ++ ": " ++ Tname ++ "<" ++ string_join(AllArgs, ", ") ++ ">"),
                    Dmap2 = al_put(Dmap, ("__xar_w" ++ al_str(Wi)), Wval),
                    xar_t15_kt_prep_where_loop(
                        al_cdr(Cs),
                        al_wrap((Wi + 1)),
                        Nw,
                        Eqs,
                        TakenT2,
                        al_put(TakenV, Wval, true),
                        Tpset,
                        Env,
                        Stbl,
                        xar_rev_append(Ex2, ExtraT),
                        al_cons(Wdecl, Wps),
                        Dmap2
                    )
            end
    end.

%% Prepare Kotlin `:where` synthetic projection type params, leading dictionary params, and scoped `stbl`.
xar_t15_kt_prep_where(WhereCs, Tvars, RawParams, Tpset, Env, Stbl) ->
    case (WhereCs =:= nil orelse WhereCs =:= []) of
        true -> {values, Tvars, nil, Stbl};
        false ->
            Nw = xar_t15_sk_count_where_traits(WhereCs, 0),
            Eqs = xar_t15_sk_collect_eqs(WhereCs, nil),
            TakenT = xar_t15_sk_str_set(Tvars, #{}),
            TakenV = xar_t15_sk_raw_param_set(RawParams, #{}),
            {values, ExtraT, Wps, Dmap} = xar_t15_kt_prep_where_loop(WhereCs, 0, Nw, Eqs, TakenT, TakenV, Tpset, Env, Stbl, nil, nil, #{}),
            StblW = al_put(al_put(Stbl, "__kt_t15_dict_map", Dmap), "__kt_t15_eqs", Eqs),
            {values, xar_append_fast(Tvars, ExtraT), Wps, StblW}
    end.

%% Render a Wave-T15 static or scoped witness method call in Kotlin (`ConvertI64Str.convert(x)` or `w.convert(x)`).
% -spec xar_t15_kt_render_call(any(), any(), any()) -> string().
xar_t15_kt_render_call(Args, Env, Stbl) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args)))) of
        true -> "null";
        false ->
            Info = al_car(Args),
            Method = al_car(al_cdr(Args)),
            Cargs = xar_kt_render_expr_list(al_cdr(al_cdr(Args)), Env, Stbl, nil),
            Mname = xar_kt_sanitize_ident(xar_key_base(al_str(Method)), xar_env_kw(Env)),
            Recv = xar_t15_kt_witness_expr(Info, Method, Env, Stbl),
            xar_fmt_delim((Recv ++ "." ++ Mname ++ "("), ")", Cargs, "    ", nil, 96)
    end.

%% Render a call to a Kotlin constrained generic injecting witness arguments before user arguments.
% -spec xar_t15_kt_render_generic_call(any(), any(), any()) -> string().
xar_t15_kt_render_generic_call(Args, Env, Stbl) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args)))) of
        true -> "null";
        false ->
            Fn = al_car(Args),
            Infos = al_car(al_cdr(Args)),
            Wargs = xar_map_list(Infos, fun(Wi) -> xar_t15_kt_witness_expr(Wi, Fn, Env, Stbl) end),
            Uargs = xar_kt_render_expr_list(al_cdr(al_cdr(Args)), Env, Stbl, nil),
            Fname = xar_kt_env_lookup(al_str(Fn), Env, Stbl),
            xar_fmt_delim((Fname ++ "("), ")", xar_append_fast(Wargs, Uargs), "    ", nil, 96)
    end.

%% Extract the lowercase identifier stem of one impl pattern position (constructor head or type).
% local
% -spec xar_t15_pjtr_pat_label(any()) -> string().
xar_t15_pjtr_pat_label(Ty) ->
    xar_label_ident(
        string:lowercase(al_str(case (is_list(Ty) andalso Ty =/= []) of
            true -> al_car(Ty);
            false -> Ty
        end))
    ).

%% Build a target-cased witness name (`Convert_i64_str`, `Convert_pair_str`, `Seq_list`) preserving
%% module scoping and PascalCase trait spelling across Python, JS, and TypeScript.
% -spec xar_t15_pjtr_witness_name(string(), any(), any(), any(), any(), string()) -> string().
xar_t15_pjtr_witness_name(Traw, Patterns, Env, Stbl, Kw, Lang) ->
    Tkey = xar_resolve_trait_key_env(Traw, Env, Stbl),
    Tmod = xar_trait_key_mod(Tkey, Stbl),
    Tbase = xar_trait_key_base(Tkey, Stbl),
    Tname = xar_trait_pascal_in(Traw, Env, Stbl, Kw, Lang),
    Stem = case ((Lang =:= "ts") andalso
        (not (Tmod =:= nil orelse Tmod =:= [])) andalso
        (not (xar_env_curmod(Env) =:= Tmod))) of
        true ->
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
            xar_fix_ident_head((xar_mod_pascal_pfx(Tmod, Kw) ++ "__" ++ Pbase), Kw);
        false -> Tname
    end,
    Psfx = string_join(xar_map_list(Patterns, fun xar_t15_pjtr_pat_label/1), "_"),
    xar_t11_fresh((Stem ++ "_" ++ Psfx), Stbl).

%% Build the lowercase dashed function-name stem for a T15 impl's hoisted member helpers.
% local
% -spec xar_t15_pjtr_impl_fn_base(string(), any(), any()) -> string().
xar_t15_pjtr_impl_fn_base(Tkey, Imod, Patterns) ->
    Tmod = xar_key_mod(Tkey),
    Tbase = xar_key_base(Tkey),
    Tstem = case ((Tmod =:= nil orelse Tmod =:= []) orelse (Tmod =:= Imod)) of
        true -> Tbase;
        false -> xar_slash_to_dash(Tkey)
    end,
    Psfx = string_join(xar_map_list(Patterns, fun xar_t15_pjtr_pat_label/1), "-"),
    (Tstem ++ "-" ++ Psfx).

%% Extract raw `:super` applications `(Super tp1 ...)` from a trait form, supporting both single
%% `(Super a b)` and list `((Super1 a b) (Super2 b a))` forms.
% local
xar_t15_pjtr_trait_supers_loop(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(Xs)) andalso
            (string:lowercase(al_str(al_car(Xs))) =:= ":super") andalso
            al_pairp(al_cdr(Xs))) of
            true -> S = al_car(al_cdr(Xs)),
            case ((is_list(S) andalso S =/= []) andalso al_pairp(al_car(S))) of
                true -> S;
                false -> case (is_list(S) andalso S =/= []) of
                    true -> [S];
                    false -> nil
                end
            end;
            false -> xar_t15_pjtr_trait_supers_loop(al_cdr(Xs))
        end
    end.

%% Return the list of `:super` trait applications declared on trait form `f`.
% local
xar_t15_pjtr_trait_supers(F) ->
    case al_pairp(al_cdr(al_cdr(F))) of
        true -> xar_t15_pjtr_trait_supers_loop(al_cdr(al_cdr(F)));
        false -> nil
    end.

%% Extract the lowercased name of one impl parameter declaration (`a` or `(a Show ...)`).
% local
% -spec xar_t15_pjtr_impl_tp_low(any()) -> string().
xar_t15_pjtr_impl_tp_low(C) ->
    string:lowercase(al_str(case (is_list(C) andalso C =/= []) of
    true -> al_car(C);
    false -> C
end)).

%% Extract the lowercased constraint list of one impl parameter declaration (`nil` for bare `a`).
% local
xar_t15_pjtr_impl_tp_bounds(C) ->
    case (is_list(C) andalso C =/= []) of
        true -> xar_map_list(al_cdr(C), fun(B) -> string:lowercase(al_str(B)) end);
        false -> nil
    end.

%% Build `(values tvars bounds stbl-ip tpset)` for a T15 parameterized impl, handling bare and
%% constrained type variables uniformly.
% local
xar_t15_pjtr_impl_tparams(F, Stbl, Kw) ->
    Cs = xar_impl_cons(F),
    Tvars = xar_map_list(Cs, fun(C) -> xar_pascal_ident(xar_t15_pjtr_impl_tp_low(C), Kw) end),
    Bounds = xar_map_list(Cs, fun xar_t15_pjtr_impl_tp_bounds/1),
    Tpset = xar_t15_pjtr_tpset_from_zip(xar_map_list(Cs, fun xar_t15_pjtr_impl_tp_low/1), Tvars, #{}),
    {values, Tvars, Bounds, case (Cs =:= nil orelse Cs =:= []) of
    true -> Stbl;
    false -> xar_stbl_with_tpset(Stbl, Tpset)
end, Tpset}.

%% Insert paired lowercase keys and rendered type names into a `tpset` map.
% local
xar_t15_pjtr_tpset_from_zip(Ks, Vs, M) ->
    case ((not (is_list(Ks) andalso Ks =/= [])) orelse (not (is_list(Vs) andalso Vs =/= []))) of
        true -> M;
        false -> xar_t15_pjtr_tpset_from_zip(al_cdr(Ks), al_cdr(Vs), al_put(M, al_car(Ks), al_car(Vs)))
    end.

%% Strip shorthand bounds from impl constraint entries so TS impl member functions stay assignable
%% to unconstrained generic factory signatures.
% local
xar_t15_pjtr_bare_cons(Cs) ->
    xar_map_list(
        Cs,
        fun(C) -> case (is_list(C) andalso C =/= []) of
                true -> al_car(C);
                false -> C
            end end
    ).

%% Rename a T15 impl's member functions under a collision-free tuple stem so sibling impls and user defs never collide.
% local
% -spec xar_t15_pjtr_renamed_members(any(), string(), any(), string(), any(), any()) -> any().
xar_t15_pjtr_renamed_members(F, Tkey, Cm, Lang, Kw, Stbl) ->
    Base = xar_t15_pjtr_impl_fn_base(Tkey, Cm, xar_t15_impl_types(F)),
    Cs0 = xar_impl_cons(F),
    Cs = case (Lang =:= "ts") of
        true -> xar_t15_pjtr_bare_cons(Cs0);
        false -> Cs0
    end,
    xar_map_list(
        xar_impl_members(F),
        fun(D) -> Raw = (Base ++ "-" ++ string:lowercase(xar_impl_member_name(D))),
            Fnm = xar_impl_fn_name_for(Raw, Cm, Cm, Lang, Kw),
            Safe = xar_t11_fresh(Fnm, Stbl),
            xar_impl_member_rename(
                case (Safe =:= Fnm) of
                    true -> Base;
                    false -> (Base ++ "-xat")
                end,
                D,
                Cs
            ) end
    ).

%% Build the collision-free rendered helper function names corresponding to a T15 impl's members.
% local
% -spec xar_t15_pjtr_member_names(any(), string(), any(), string(), any(), any()) -> xar_strlist().
xar_t15_pjtr_member_names(F, Tkey, Env, Lang, Kw, Stbl) ->
    Cm = case (Env =:= nil orelse Env =:= []) of
        true -> nil;
        false -> xar_env_curmod(Env)
    end,
    Base = xar_t15_pjtr_impl_fn_base(Tkey, Cm, xar_t15_impl_types(F)),
    xar_map_list(
        xar_impl_members(F),
        fun(D) -> Mlow = string:lowercase(xar_impl_member_name(D)),
            Fnm = xar_impl_fn_name_for((Base ++ "-" ++ Mlow), Cm, Cm, Lang, Kw),
            Safe = xar_t11_fresh(Fnm, Stbl),
            case (Safe =:= Fnm) of
                true -> Fnm;
                false -> xar_impl_fn_name_for((Base ++ "-xat-" ++ Mlow), Cm, Cm, Lang, Kw)
            end end
    ).

%% Build the scoped `tpset` and rendered parameter/associated-type lists for a T15 trait body.
% local
% -spec xar_t15_pjtr_trait_scope(any(), any(), string(), any()) -> any().
xar_t15_pjtr_trait_scope(RawTps, Assocs, Lang, Kw) ->
    IsRs = (Lang =:= "rust"),
    TpLows = xar_map_list(RawTps, fun(S) -> string:lowercase(al_str(S)) end),
    Tvars = case (al_truthy(IsRs) andalso (is_list(TpLows) andalso TpLows =/= [])) of
        true -> al_cons("Self", xar_map_list(al_cdr(TpLows), fun(S_1) -> xar_pascal_ident(S_1, Kw) end));
        false -> xar_map_list(TpLows, fun(S_2) -> xar_pascal_ident(S_2, Kw) end)
    end,
    ALows = xar_map_list(Assocs, fun(A) -> string:lowercase(al_str(al_car(al_cdr(A)))) end),
    Avars = xar_map_list(ALows, fun(S_3) -> xar_pascal_ident(S_3, Kw) end),
    AVals = case al_truthy(IsRs) of
        true -> xar_map_list(Avars, fun(V) -> ("Self::" ++ V) end);
        false -> Avars
    end,
    M0 = xar_t15_pjtr_tpset_from_zip(TpLows, Tvars, #{}),
    M1 = xar_t15_pjtr_tpset_from_zip(ALows, AVals, M0),
    {values, Tvars, Avars, M1}.

%% Render one supertrait application `(Super a b)` for Python (`Super[A, B]`) or JS/TS (`Super<A, B>`).
% local
% -spec xar_t15_pjtr_render_super_app(any(), any(), any(), any(), string()) -> string().
xar_t15_pjtr_render_super_app(Sup, Env, StblTp, Kw, Lang) ->
    Sname = xar_trait_pascal_in(al_str(al_car(Sup)), Env, StblTp, Kw, Lang),
    Args = xar_render_type_list_in(al_cdr(Sup), Lang, Kw, Env, StblTp, nil),
    Op = case (Lang =:= "py") of
        true -> "[";
        false -> "<"
    end,
    Cl = case (Lang =:= "py") of
        true -> "]";
        false -> ">"
    end,
    case (Args =:= nil orelse Args =:= []) of
        true -> Sname;
        false -> (Sname ++ Op ++ string_join(Args, ", ") ++ Cl)
    end.

%% Partition Rust supertrait applications into `Self`-headed trait superbounds and `where` predicates.
% local
xar_t15_pjtr_rust_supers(Sups, Env, StblTp, Kw, SelfAcc, WhereAcc) ->
    case (not (is_list(Sups) andalso Sups =/= [])) of
        true -> {values, lists:reverse(SelfAcc), lists:reverse(WhereAcc)};
        false ->
            Sup = al_car(Sups),
            Sname = xar_trait_pascal_in(al_str(al_car(Sup)), Env, StblTp, Kw, "rust"),
            Args = xar_render_type_list_in(al_cdr(Sup), "rust", Kw, Env, StblTp, nil),
            A0 = case (is_list(Args) andalso Args =/= []) of
                true -> al_car(Args);
                false -> "Self"
            end,
            Arest = case (is_list(Args) andalso Args =/= []) of
                true -> al_cdr(Args);
                false -> nil
            end,
            Tapp = case (Arest =:= nil orelse Arest =:= []) of
                true -> Sname;
                false -> (Sname ++ "<" ++ string_join(Arest, ", ") ++ ">")
            end,
            case (A0 =:= "Self") of
                true -> xar_t15_pjtr_rust_supers(al_cdr(Sups), Env, StblTp, Kw, al_cons(Tapp, SelfAcc), WhereAcc);
                false ->
                    xar_t15_pjtr_rust_supers(
                        al_cdr(Sups),
                        Env,
                        StblTp,
                        Kw,
                        SelfAcc,
                        al_cons((A0 ++ ": " ++ Tapp), WhereAcc)
                    )
            end
    end.

%% Filter TS supertrait applications to distinct base trait names so conflicting same-trait extends
%% (like `Bijection` extending both `Convert<A, B>` and `Convert<B, A>`) stay valid under `tsc`.
% local
xar_t15_pjtr_ts_distinct_supers(Sups, Seen, Acc) ->
    case (not (is_list(Sups) andalso Sups =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            K = string:lowercase(al_str(al_car(al_car(Sups)))),
            case maps:is_key(K, Seen) of
                true -> xar_t15_pjtr_ts_distinct_supers(al_cdr(Sups), Seen, Acc);
                false -> xar_t15_pjtr_ts_distinct_supers(al_cdr(Sups), al_put(Seen, K, true), al_cons(al_car(Sups), Acc))
            end
    end.

%% Render Rust `type Elem;` or `type Elem: Show + Eq;` items for a trait's associated types.
% local
% -spec xar_t15_pjtr_rust_assoc_decls(any(), any(), any(), any(), any()) -> string().
xar_t15_pjtr_rust_assoc_decls(Assocs, Env, Stbl, Kw, Acc) ->
    case (not (is_list(Assocs) andalso Assocs =/= [])) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            A = al_car(Assocs),
            Aname = xar_pascal_ident(string:lowercase(al_str(al_car(al_cdr(A)))), Kw),
            Bnds = xar_map_list(al_cdr(al_cdr(A)), fun(B) -> xar_trait_pascal_in(al_str(B), Env, Stbl, Kw, "rust") end),
            Line = ("    type " ++ Aname ++ case (Bnds =:= nil orelse Bnds =:= []) of
    true -> "";
    false -> (": " ++ string_join(Bnds, " + "))
end ++ ";\n"),
            xar_t15_pjtr_rust_assoc_decls(al_cdr(Assocs), Env, Stbl, Kw, al_cons(Line, Acc))
    end.

%% Format TypeScript trait type parameters with `= unknown` defaults on trailing associated types.
% local
% -spec xar_t15_pjtr_ts_trait_tparams(any(), any()) -> string().
xar_t15_pjtr_ts_trait_tparams(Tvars, Avars) ->
    All = xar_append_fast(Tvars, xar_map_list(Avars, fun(V) -> (V ++ " = unknown") end)),
    case (All =:= nil orelse All =:= []) of
        true -> "";
        false -> ("<" ++ string_join(All, ", ") ++ ">")
    end.

%% Render a Wave-T15 multi-parameter or associated-type trait across Python, JS, TypeScript, and Rust.
% -spec xar_t15_pjtr_trait(any(), any(), any(), string()) -> string().
xar_t15_pjtr_trait(F, Env, Stbl, Lang) ->
    Kw = xar_env_kw(Env),
    Traw = al_str(al_car(al_car(al_cdr(F)))),
    Tname = xar_trait_pascal_in(Traw, Env, Stbl, Kw, Lang),
    RawTps = xar_t15_trait_params(F),
    Assocs = xar_t15_assocs(F),
    Ms = xar_trait_methods(F),
    Sups = xar_t15_pjtr_trait_supers(F),
    Note = xar_sanitize_comment(xar_trait_note(Tname), true),
    {values, Tvars, Avars, Tpset} = xar_t15_pjtr_trait_scope(RawTps, Assocs, Lang, Kw),
    StblTp = xar_stbl_with_tpset(Stbl, Tpset),
    Tp0Low = case (is_list(RawTps) andalso RawTps =/= []) of
        true -> string:lowercase(al_str(al_car(RawTps)));
        false -> ""
    end,
    Body = xar_pjtr_m_trait_methods(Ms, Tp0Low, Env, StblTp, Lang, Kw, nil),
    AllTvs = xar_append_fast(Tvars, Avars),
    case (Lang =:= "py") of
        true -> SupS = xar_map_list(Sups, fun(S) -> xar_t15_pjtr_render_super_app(S, Env, StblTp, Kw, "py") end),
        Proto = ("Protocol[" ++ string_join(AllTvs, ", ") ++ "]"),
        Bases = string_join(xar_append_fast(SupS, [Proto]), ", "),
        ("# " ++ Note ++ "\nclass " ++ Tname ++ "(" ++ Bases ++ "):\n" ++ case (al_len(Body) =:= 0) of
    true -> "    pass\n";
    false -> Body
end ++ "\n");
        false -> case (Lang =:= "js") of
            true -> SupLines = bytes_concat(
                xar_map_list(
                    Sups,
                    fun(S_1) -> Sn = xar_trait_pascal_in(al_str(al_car(S_1)), Env, StblTp, Kw, "js"),
                        Sa = xar_t15_pjtr_render_super_app(S_1, Env, StblTp, Kw, "js"),
                        (" * @see " ++ Sn ++ " supertrait: every " ++ Tname ++ " impl also implements " ++ xar_sanitize_comment(Sa, true) ++ "\n") end
                )
            ),
            ("/**\n * " ++ Note ++ "\n" ++ case (AllTvs =:= nil orelse AllTvs =:= []) of
    true -> "";
    false -> (" * @template " ++ string_join(AllTvs, ", ") ++ "\n")
end ++ " * @typedef {Object} " ++ Tname ++ "\n" ++ SupLines ++ Body ++ " */\n\n");
            false -> case (Lang =:= "ts") of
                true -> UniqSups = xar_t15_pjtr_ts_distinct_supers(Sups, #{}, nil),
                ExtS = case (UniqSups =:= nil orelse UniqSups =:= []) of
                    true -> "";
                    false ->
                        (" extends " ++ string_join(
    xar_map_list(UniqSups, fun(S_2) -> xar_t15_pjtr_render_super_app(S_2, Env, StblTp, Kw, "ts") end),
    ", "
))
                end,
                ("/** " ++ Note ++ " */\nexport interface " ++ Tname ++ xar_t15_pjtr_ts_trait_tparams(Tvars, Avars) ++ ExtS ++ " {\n" ++ Body ++ "}\n\n");
                false -> {values, RsSups, RsWheres} = xar_t15_pjtr_rust_supers(Sups, Env, StblTp, Kw, nil, nil),
                Rtps = case (is_list(Tvars) andalso Tvars =/= []) of
                    true -> al_cdr(Tvars);
                    false -> nil
                end,
                Tgen = case (Rtps =:= nil orelse Rtps =:= []) of
                    true -> "";
                    false -> ("<" ++ string_join(Rtps, ", ") ++ ">")
                end,
                SupP = case (RsSups =:= nil orelse RsSups =:= []) of
                    true -> "";
                    false -> (": " ++ string_join(RsSups, " + "))
                end,
                WhP = case (RsWheres =:= nil orelse RsWheres =:= []) of
                    true -> "";
                    false -> (" where " ++ string_join(RsWheres, ", "))
                end,
                Adecls = xar_t15_pjtr_rust_assoc_decls(Assocs, Env, StblTp, Kw, nil),
                ("// " ++ Note ++ "\npub trait " ++ Tname ++ Tgen ++ SupP ++ WhP ++ " {\n" ++ Adecls ++ Body ++ "}\n\n")
            end
        end
    end.

%% Order an impl's associated-type bindings to match its trait's declaration order when available.
% local
xar_t15_pjtr_ordered_assocs(F, Tf) ->
    Iassocs = xar_t15_assocs(F),
    case (Tf =:= nil orelse Tf =:= []) of
        true -> Iassocs;
        false ->
            Tassocs = xar_t15_assocs(Tf),
            xar_filter(
                xar_map_list(
                    Tassocs,
                    fun(Ta) -> Want = string:lowercase(al_str(al_car(al_cdr(Ta)))),
                        al_car(xar_filter(Iassocs, fun(Ia) -> (string:lowercase(al_str(al_car(al_cdr(Ia)))) =:= Want) end)) end
                ),
                fun(X) -> (not (X =:= nil orelse X =:= [])) end
            )
    end.

%% Render Rust `type Name = Ty;` associated-type bindings inside an `impl` block.
% local
% -spec xar_t15_pjtr_rust_assoc_impls(any(), any(), any(), any(), any()) -> string().
xar_t15_pjtr_rust_assoc_impls(Assocs, Env, Stbl, Kw, Acc) ->
    case (not (is_list(Assocs) andalso Assocs =/= [])) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            A = al_car(Assocs),
            Aname = xar_pascal_ident(string:lowercase(al_str(al_car(al_cdr(A)))), Kw),
            TyS = xar_render_type_in(al_nth(2, A), "rust", Kw, Env, xar_stbl_rust_dyn(Stbl, "rust")),
            xar_t15_pjtr_rust_assoc_impls(
                al_cdr(Assocs),
                Env,
                Stbl,
                Kw,
                al_cons(("    type " ++ Aname ++ " = " ++ TyS ++ ";\n"), Acc)
            )
    end.

%% Render the type-argument list of a T15 impl's trait annotation (target types plus assoc bindings).
% local
% -spec xar_t15_pjtr_impl_targs(any(), any(), any(), any(), any(), string()) -> xar_strlist().
xar_t15_pjtr_impl_targs(Patterns, Assocs, Env, StblIp, Kw, Lang) ->
    St = xar_stbl_rust_dyn(StblIp, Lang),
    Tlist = xar_render_type_list_in(Patterns, Lang, Kw, Env, St, nil),
    Alist = xar_map_list(Assocs, fun(A) -> xar_render_type_in(al_nth(2, A), Lang, Kw, Env, St) end),
    xar_append_fast(Tlist, Alist).

%% Format the human-readable comment header describing a T15 impl's full target tuple.
% local
% -spec xar_t15_pjtr_impl_note(string(), any()) -> string().
xar_t15_pjtr_impl_note(Tname, Patterns) ->
    xar_sanitize_comment(
        ("Alien impl (" ++ Tname ++ " " ++ string_join(xar_map_list(Patterns, fun(P) -> format_sexp(P) end), " ") ++ ")"),
        true
    ).

%% Render a Wave-T15 impl declaration across Python, JS, TypeScript, and Rust without legacy
%% unary forwarders.
% -spec xar_t15_pjtr_impl(any(), any(), any(), string()) -> string().
xar_t15_pjtr_impl(F, Env, Stbl, Lang) ->
    Kw = xar_env_kw(Env),
    Cm = xar_env_curmod(Env),
    Traw = al_str(xar_t15_impl_trait(F)),
    Patterns = xar_t15_impl_types(F),
    Tkey = xar_resolve_trait_key_env(Traw, Env, Stbl),
    Tf = xar_trait_form_of(Tkey, Stbl),
    HasTrait = (not (Tf =:= nil orelse Tf =:= [])),
    Tname = xar_trait_pascal_in(Traw, Env, Stbl, Kw, Lang),
    Label = xar_t15_pjtr_witness_name(Traw, Patterns, Env, Stbl, Kw, Lang),
    Ds = xar_impl_members(F),
    Renamed = xar_t15_pjtr_renamed_members(F, Tkey, Cm, Lang, Kw, Stbl),
    Nms = xar_t15_pjtr_member_names(F, Tkey, Env, Lang, Kw, Stbl),
    Tbl = xar_impl_member_table(Ds, Nms, Lang, Kw, nil),
    Assocs = xar_t15_pjtr_ordered_assocs(F, Tf),
    Note = xar_t15_pjtr_impl_note(Tname, Patterns),
    {values, Tvars, Bounds, StblIp, _Tpset} = xar_t15_pjtr_impl_tparams(F, Stbl, Kw),
    Targs = xar_t15_pjtr_impl_targs(Patterns, Assocs, Env, StblIp, Kw, Lang),
    TargsS = string_join(Targs, ", "),
    Cnote = case ((not (Tvars =:= nil orelse Tvars =:= [])) andalso al_truthy(xar_any_bounds_p(Bounds))) of
        true -> (" requires " ++ xar_bounds_note_in(Tvars, Bounds, Env, Stbl, Kw, Lang, nil));
        false -> ""
    end,
    case (Lang =:= "py") of
        true -> Bodies = xar_render_impl_bodies(Renamed, Env, Stbl, "py", nil),
        Hdr = case (Tvars =:= nil orelse Tvars =:= []) of
            true ->
                ("class " ++ Label ++ case al_truthy(HasTrait) of
    true -> ("(" ++ Tname ++ "[" ++ TargsS ++ "])");
    false -> ""
end ++ ":\n");
            false -> ("class " ++ Label ++ xar_py_tgen(Tvars, Bounds, Env, Stbl, Kw, nil) ++ ":\n")
        end,
        (Bodies ++ "# " ++ Note ++ Cnote ++ "\n" ++ Hdr ++ case (Tbl =:= nil orelse Tbl =:= []) of
    true -> "    pass\n";
    false -> xar_impl_py_binds(Tbl, nil)
end ++ "\n");
        false -> case (Lang =:= "js") of
            true -> Bodies_1 = xar_render_impl_bodies(Renamed, Env, Stbl, "js", nil),
            Obj = ("Object.freeze({" ++ case (Tbl =:= nil orelse Tbl =:= []) of
    true -> "";
    false -> (" " ++ xar_impl_obj_entries(Tbl, nil) ++ " ")
end ++ "})"),
            case (Tvars =:= nil orelse Tvars =:= []) of
                true -> (Bodies_1 ++ "/** " ++ Note ++ " @type {" ++ Tname ++ "<" ++ xar_sanitize_comment(TargsS, true) ++ ">} */\n" ++ "const " ++ Label ++ " = " ++ Obj ++ ";\n\n");
                false -> (Bodies_1 ++ "/** " ++ Note ++ xar_sanitize_comment(Cnote, true) ++ " @template " ++ string_join(Tvars, ", ") ++ " @returns {" ++ Tname ++ "<" ++ xar_sanitize_comment(TargsS, true) ++ ">} */\n" ++ "const " ++ Label ++ " = () => " ++ Obj ++ ";\n\n")
            end;
            false -> case (Lang =:= "ts") of
                true -> Bodies_2 = xar_render_impl_bodies(Renamed, Env, Stbl, "ts", nil),
                Ents = case (Tbl =:= nil orelse Tbl =:= []) of
                    true -> "";
                    false -> (" " ++ xar_impl_obj_entries(Tbl, nil) ++ " ")
                end,
                Tann = case al_truthy(HasTrait) of
                    true -> (": " ++ Tname ++ "<" ++ TargsS ++ ">");
                    false -> ""
                end,
                case (Tvars =:= nil orelse Tvars =:= []) of
                    true -> (Bodies_2 ++ "/** " ++ Note ++ " */\nexport const " ++ Label ++ Tann ++ " = {" ++ Ents ++ "};\n\n");
                    false -> (Bodies_2 ++ "/** " ++ Note ++ xar_sanitize_comment(Cnote, true) ++ " */\nexport const " ++ Label ++ " = <" ++ string_join(Tvars, ", ") ++ ">()" ++ Tann ++ " => ({" ++ Ents ++ "});\n\n")
                end;
                false -> case al_truthy(HasTrait) of
                    true -> StD = xar_stbl_rust_dyn(StblIp, "rust"),
                    SelfTy = xar_render_type_in(al_car(Patterns), "rust", Kw, Env, StD),
                    RestTys = xar_render_type_list_in(al_cdr(Patterns), "rust", Kw, Env, StD, nil),
                    Tapp = case (RestTys =:= nil orelse RestTys =:= []) of
                        true -> Tname;
                        false -> (Tname ++ "<" ++ string_join(RestTys, ", ") ++ ">")
                    end,
                    Aitems = xar_t15_pjtr_rust_assoc_impls(Assocs, Env, StblIp, Kw, nil),
                    Cs = xar_impl_cons(F),
                    StM = case (Cs =:= nil orelse Cs =:= []) of
                        true -> Stbl;
                        false ->
                            al_put(case (Stbl =:= nil orelse Stbl =:= []) of
    true -> #{};
    false -> Stbl
end, "__outer_tparams", Cs)
                    end,
                    Mitems = xar_render_impl_rust_items(Ds, Env, StM, nil),
                    ("// " ++ Note ++ "\nimpl" ++ xar_br_tgen(Tvars, Bounds, Env, Stbl, Kw, "rust", nil) ++ " " ++ Tapp ++ " for " ++ SelfTy ++ " {\n" ++ Aitems ++ xar_trim_trailing_blank(Mitems) ++ "}\n\n");
                    false -> ("// " ++ Note ++ " (trait " ++ Tname ++ " not declared in this unit)\n" ++ xar_render_impl_bodies(Renamed, Env, Stbl, "rust", nil))
                end
            end
        end
    end.

%% Split raw `:where` constraints into trait constraints `(Trait T...)` and equality constraints
%% `(= (Assoc T...) Target)`.
% local
xar_t15_pjtr_split_where_cs(Cs, TrAcc, EqAcc) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> {values, lists:reverse(TrAcc), lists:reverse(EqAcc)};
        false ->
            C = al_car(Cs),
            case ((is_list(C) andalso C =/= []) andalso (al_car(C) =:= '=')) of
                true -> xar_t15_pjtr_split_where_cs(al_cdr(Cs), TrAcc, al_cons(C, EqAcc));
                false -> xar_t15_pjtr_split_where_cs(al_cdr(Cs), al_cons(C, TrAcc), EqAcc)
            end
    end.

%% Look up an explicit `(= proj Target)` equality constraint matching projection `proj`, or `nil`.
% local
xar_t15_pjtr_find_eq(Proj, EqCs) ->
    case (not (is_list(EqCs) andalso EqCs =/= [])) of
        true -> nil;
        false -> case (al_car(al_cdr(al_car(EqCs))) =:= Proj) of
            true -> al_nth(2, al_car(EqCs));
            false -> xar_t15_pjtr_find_eq(Proj, al_cdr(EqCs))
        end
    end.

%% Compute rendered associated-type arguments and synthetic type parameters for one `:where` trait
%% constraint `(Trait T1 ... Tn)` in Py/JS/TS.
% local
% -spec xar_t15_pjtr_dict_assocs(any(), any(), any(), any(), any(), any(), string(), any(), any()) -> any().
xar_t15_pjtr_dict_assocs(Assocs, Cargs, EqCs, Env, Stbl, Kw, Lang, ArgAcc, SynthAcc) ->
    case (not (is_list(Assocs) andalso Assocs =/= [])) of
        true -> {values, lists:reverse(ArgAcc), lists:reverse(SynthAcc)};
        false ->
            Aname = al_car(al_cdr(al_car(Assocs))),
            Proj = al_cons(Aname, Cargs),
            Eqty = xar_t15_pjtr_find_eq(Proj, EqCs),
            case al_truthy(Eqty) of
                true ->
                    xar_t15_pjtr_dict_assocs(
                        al_cdr(Assocs),
                        Cargs,
                        EqCs,
                        Env,
                        Stbl,
                        Kw,
                        Lang,
                        al_cons(xar_render_type_in(Eqty, Lang, Kw, Env, Stbl), ArgAcc),
                        SynthAcc
                    );
                false ->
                    Synth = xar_t15_projection_param(Proj),
                    xar_t15_pjtr_dict_assocs(
                        al_cdr(Assocs),
                        Cargs,
                        EqCs,
                        Env,
                        Stbl,
                        Kw,
                        Lang,
                        al_cons(Synth, ArgAcc),
                        al_cons(Synth, SynthAcc)
                    )
            end
    end.

%% Append elements of `xs` into `acc` only when not already present, preserving order.
% local
xar_t15_pjtr_dedup_add(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false ->
            xar_t15_pjtr_dedup_add(
                al_cdr(Xs),
                case al_truthy(xar_str_in_list_p(al_car(Xs), Acc)) of
                    true -> Acc;
                    false -> xar_append_fast(Acc, [al_car(Xs)])
                end
            )
    end.

%% Build dictionary parameters `(__xar_w0 ...)` and synthetic projection type variables for `:where`
%% trait constraints on Py, JS, and TS.
% local
% -spec xar_t15_pjtr_where_dicts(any(), any(), integer(), any(), any(), any(), string(), any(), any(), any()) -> any().
xar_t15_pjtr_where_dicts(TrCs, EqCs, Idx, Env, Stbl, Kw, Lang, PAcc, DocAcc, SynthAcc) ->
    case (not (is_list(TrCs) andalso TrCs =/= [])) of
        true -> {values, lists:reverse(PAcc), lists:reverse(DocAcc), SynthAcc};
        false ->
            C = al_car(TrCs),
            Traw = al_str(al_car(C)),
            Tkey = xar_resolve_trait_key_env(Traw, Env, Stbl),
            Tf = xar_trait_form_of(Tkey, Stbl),
            Tname = xar_trait_pascal_in(Traw, Env, Stbl, Kw, Lang),
            Cargs = al_cdr(C),
            Targs = xar_render_type_list_in(Cargs, Lang, Kw, Env, Stbl, nil),
            Assocs = case (Tf =:= nil orelse Tf =:= []) of
                true -> nil;
                false -> xar_t15_assocs(Tf)
            end,
            Wname = ("__xar_w" ++ al_str(Idx)),
            {values, Aargs, Synths} = xar_t15_pjtr_dict_assocs(Assocs, Cargs, EqCs, Env, Stbl, Kw, Lang, nil, nil),
            AllArgs = xar_append_fast(Targs, Aargs),
            Op = case (Lang =:= "py") of
                true -> "[";
                false -> "<"
            end,
            Cl = case (Lang =:= "py") of
                true -> "]";
                false -> ">"
            end,
            Dty = case (AllArgs =:= nil orelse AllArgs =:= []) of
                true -> Tname;
                false -> (Tname ++ Op ++ string_join(AllArgs, ", ") ++ Cl)
            end,
            Param = case (Lang =:= "js") of
                true -> Wname;
                false -> (Wname ++ ": " ++ Dty)
            end,
            Doc = ("@param {" ++ Dty ++ "} " ++ Wname),
            xar_t15_pjtr_where_dicts(
                al_cdr(TrCs),
                EqCs,
                al_wrap((Idx + 1)),
                Env,
                Stbl,
                Kw,
                Lang,
                al_cons(Param, PAcc),
                al_cons(Doc, DocAcc),
                xar_t15_pjtr_dedup_add(Synths, SynthAcc)
            )
    end.

%% Build Rust `Elem = i64` equality bindings belonging to trait constraint `(Tr T1 ... Tn)`.
% local
xar_t15_pjtr_rust_eq_binds(Assocs, Cargs, EqCs, Env, Stbl, Kw, Acc) ->
    case (not (is_list(Assocs) andalso Assocs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Aname = al_car(al_cdr(al_car(Assocs))),
            Eqty = xar_t15_pjtr_find_eq(al_cons(Aname, Cargs), EqCs),
            xar_t15_pjtr_rust_eq_binds(
                al_cdr(Assocs),
                Cargs,
                EqCs,
                Env,
                Stbl,
                Kw,
                case al_truthy(Eqty) of
                    true -> al_cons((xar_pascal_ident(string:lowercase(al_str(Aname)), Kw) ++ " = " ++ xar_render_type_in(Eqty, "rust", Kw, Env, xar_stbl_rust_dyn(Stbl, "rust"))), Acc);
                    false -> Acc
                end
            )
    end.

%% Build the Rust ` where ...` clause for `:where` trait and associated-type equality constraints.
% local
% -spec xar_t15_pjtr_rust_where(any(), any(), any(), any(), any(), any(), any()) -> string().
xar_t15_pjtr_rust_where(TrCs, EqCs, Env, Stbl, Kw, Tpset, Acc) ->
    case (not (is_list(TrCs) andalso TrCs =/= [])) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> "";
                false -> (" where " ++ string_join(lists:reverse(Acc), ", "))
            end;
        false ->
            C = al_car(TrCs),
            Traw = al_str(al_car(C)),
            Tkey = xar_resolve_trait_key_env(Traw, Env, Stbl),
            Tf = xar_trait_form_of(Tkey, Stbl),
            Tname = xar_trait_pascal_in(Traw, Env, Stbl, Kw, "rust"),
            Cargs = al_cdr(C),
            StD = xar_stbl_rust_dyn(Stbl, "rust"),
            A0Raw = al_car(Cargs),
            A0 = xar_render_type_in(A0Raw, "rust", Kw, Env, StD),
            IsTv = (is_atom(A0Raw) andalso
                (not (Tpset =:= nil orelse Tpset =:= [])) andalso
                maps:is_key(string:lowercase(al_str(A0Raw)), Tpset)),
            RestTys = xar_render_type_list_in(al_cdr(Cargs), "rust", Kw, Env, StD, nil),
            EqBinds = case (Tf =:= nil orelse Tf =:= []) of
                true -> nil;
                false -> xar_t15_pjtr_rust_eq_binds(xar_t15_assocs(Tf), Cargs, EqCs, Env, Stbl, Kw, nil)
            end,
            Targs = xar_append_fast(RestTys, EqBinds),
            Tapp = case (Targs =:= nil orelse Targs =:= []) of
                true -> Tname;
                false -> (Tname ++ "<" ++ string_join(Targs, ", ") ++ ">")
            end,
            Pred = (A0 ++ ": " ++ Tapp ++ case al_truthy(IsTv) of
    true -> " + Clone";
    false -> ""
end),
            xar_t15_pjtr_rust_where(al_cdr(TrCs), EqCs, Env, Stbl, Kw, Tpset, al_cons(Pred, Acc))
    end.

%% Append synthetic projection type parameters (`ElemC`) to an existing Python or TS generic header.
% local
% -spec xar_t15_pjtr_append_tgen(string(), any(), string()) -> string().
xar_t15_pjtr_append_tgen(Tgen, Synths, Lang) ->
    case (Synths =:= nil orelse Synths =:= []) of
        true -> Tgen;
        false ->
            Op = case (Lang =:= "py") of
                true -> "[";
                false -> "<"
            end,
            Cl = case (Lang =:= "py") of
                true -> "]";
                false -> ">"
            end,
            Extra = string_join(Synths, ", "),
            case (al_len(Tgen) =:= 0) of
                true -> (Op ++ Extra ++ Cl);
                false -> (al_sub(Tgen, 0, al_wrap((al_len(Tgen) - 1))) ++ ", " ++ Extra ++ Cl)
            end
    end.

%% Prepend dictionary parameters `w-ps` before an existing rendered parameter list `pstr`.
% -spec xar_t15_pjtr_prepend_params(any(), string()) -> string().
xar_t15_pjtr_prepend_params(WPs, Pstr) ->
    case (WPs =:= nil orelse WPs =:= []) of
        true -> Pstr;
        false ->
            Ws = string_join(WPs, ", "),
            case (al_len(Pstr) =:= 0) of
                true -> Ws;
                false -> (Ws ++ ", " ++ Pstr)
            end
    end.

%% Return true when any parameter annotation in `params` uses a `(pair ...)` type.
% local
% -spec xar_t15_pjtr_params_pair_p(any()) -> boolean().
xar_t15_pjtr_params_pair_p(Params) ->
    case (not (is_list(Params) andalso Params =/= [])) of
        true -> nil;
        false ->
            {values, _S, HasTy, Ty} = xar_split_typed_item(al_car(Params)),
            case (al_truthy(HasTy) andalso
                (is_list(Ty) andalso Ty =/= []) andalso
                is_atom(al_car(Ty)) andalso
                (string:lowercase(al_str(al_car(Ty))) =:= "pair")) of
                true -> true;
                false -> xar_t15_pjtr_params_pair_p(al_cdr(Params))
            end
    end.

%% Compute Wave-T15 `:where` additions for `xar-render-defun-env-ex`: updated generic parameter
%% lists, leading dictionary parameters, JS JSDoc tags, Rust `where` clause, and param-typed `stbl`.
% -spec xar_t15_pjtr_defun_where(any(), any(), any(), any(), string(), any(), string(), string(), any()) -> any().
xar_t15_pjtr_defun_where(Hdr, Params, Env, Stbl, Lang, Kw, TgenPy, TgenTs, Tpset) ->
    Wcs = xar_t15_where(Hdr),
    Stbl2 = case ((Lang =:= "ts") orelse
        (not (Wcs =:= nil orelse Wcs =:= [])) orelse
        ((Lang =:= "rust") andalso
            (not (Stbl =:= nil orelse Stbl =:= [])) andalso
            maps:is_key("__in_trait_impl", Stbl)) orelse
        al_truthy(xar_t15_pjtr_params_pair_p(Params))) of
        true -> xar_stbl_with_param_tys(Stbl, Params);
        false -> Stbl
    end,
    case (Wcs =:= nil orelse Wcs =:= []) of
        true -> {values, TgenPy, TgenTs, nil, nil, "", Stbl2};
        false ->
            {values, TrCs, EqCs} = xar_t15_pjtr_split_where_cs(Wcs, nil, nil),
            case (Lang =:= "rust") of
                true -> {values, TgenPy, TgenTs, nil, nil, xar_t15_pjtr_rust_where(TrCs, EqCs, Env, Stbl2, Kw, Tpset, nil), Stbl2};
                false ->
                    {values, WPs, WDocs, Synths} = xar_t15_pjtr_where_dicts(TrCs, EqCs, 0, Env, Stbl2, Kw, Lang, nil, nil, nil),
                    {values, xar_t15_pjtr_append_tgen(TgenPy, Synths, "py"), xar_t15_pjtr_append_tgen(TgenTs, Synths, "ts"), WPs, case (Synths =:= nil orelse Synths =:= []) of
    true -> WDocs;
    false -> al_cons(("@template " ++ string_join(Synths, ", ")), WDocs)
end, "", Stbl2}
            end
    end.

%% Render a witness expression for Python, JS, or TS from a 6/7-slot T15 call metadata list.
% -spec xar_t15_pjtr_witness_expr(any(), any(), any(), string()) -> string().
xar_t15_pjtr_witness_expr(Meta, Env, Stbl, Lang) ->
    Trait = al_nth(0, Meta),
    Patterns = al_nth(1, Meta),
    ImplTypes = al_nth(3, Meta),
    Dict = al_nth(4, Meta),
    case (not (Dict =:= nil orelse Dict =:= [])) of
        true -> al_str(Dict);
        false ->
            Kw = xar_env_kw(Env),
            Wname = xar_t15_pjtr_witness_name(al_str(Trait), Patterns, Env, Stbl, Kw, Lang),
            case (ImplTypes =:= nil orelse ImplTypes =:= []) of
                true -> Wname;
                false -> case (Lang =:= "py") of
                    true -> Wname;
                    false -> case (Lang =:= "js") of
                        true -> (Wname ++ "()");
                        false -> (Wname ++ "<" ++ string_join(xar_render_type_list_in(ImplTypes, "ts", Kw, Env, Stbl, nil), ", ") ++ ">()")
                    end
                end
            end
    end.

%% Coerce Rust arguments for a T15 trait method call: `.to_string()` on string literals matching
%% `String`, and `.clone()` only on bare bounded type-parameter identifiers (not projections).
% local
% -spec xar_t15_pjtr_rust_call_args(any(), any(), boolean(), any(), any()) -> xar_strlist().
xar_t15_pjtr_rust_call_args(RawArgs, Vals, IsScoped, Stbl, Acc) ->
    case (not (is_list(Vals) andalso Vals =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            V = al_car(Vals),
            HasR = (is_list(RawArgs) andalso RawArgs =/= []),
            R = case al_truthy(HasR) of
                true -> al_car(RawArgs);
                false -> nil
            end,
            Rty = case al_truthy(HasR) of
                true -> xar_infer_arg_ty(R, Stbl);
                false -> nil
            end,
            Tpset = xar_eff_tpset(nil, Stbl),
            IsTp = (is_atom(Rty) andalso
                (not (Tpset =:= nil orelse Tpset =:= [])) andalso
                maps:is_key(string:lowercase(al_str(Rty)), Tpset)),
            Out = case (al_truthy(HasR) andalso is_list(R)) of
                true -> (V ++ ".to_string()");
                false -> case (al_truthy(IsScoped) andalso
                    al_truthy(xar_ident_like_p(V)) andalso
                    al_truthy(xar_ty_is_fn_p(Rty))) of
                    true -> ("&" ++ V);
                    false -> case (al_truthy(IsScoped) andalso al_truthy(xar_ident_like_p(V)) andalso al_truthy(IsTp)) of
                        true -> (V ++ ".clone()");
                        false -> V
                    end
                end
            end,
            xar_t15_pjtr_rust_call_args(
                case al_truthy(HasR) of
                    true -> al_cdr(RawArgs);
                    false -> nil
                end,
                al_cdr(Vals),
                IsScoped,
                Stbl,
                al_cons(Out, Acc)
            )
    end.

%% Render `(__xar_t15_call meta method arg...)` as `<Witness>.<method>(...)` in Py/JS/TS or
%% `<SelfTy as Trait<...>>::<method>(...)` in Rust.
% -spec xar_t15_pjtr_call(any(), any(), any(), string()) -> string().
xar_t15_pjtr_call(Args, Env, Stbl, Lang) ->
    Meta = al_car(Args),
    Method = al_car(al_cdr(Args)),
    Margs = al_cdr(al_cdr(Args)),
    Kw = xar_env_kw(Env),
    Mnm = xar_sanitize_ident(al_str(Method), Lang, Kw),
    Vals0 = xar_render_expr_list(Margs, Env, Stbl, Lang, nil),
    case (Lang =:= "rust") of
        true ->
            Trait = al_nth(0, Meta),
            Tuple = al_nth(2, Meta),
            IsScoped = (not al_null(al_nth(4, Meta))),
            StD = xar_stbl_rust_dyn(Stbl, "rust"),
            T0 = xar_render_type_in(al_car(Tuple), "rust", Kw, Env, StD),
            Trest = xar_render_type_list_in(al_cdr(Tuple), "rust", Kw, Env, StD, nil),
            Tname = xar_trait_pascal_in(al_str(Trait), Env, Stbl, Kw, "rust"),
            Tapp = case (Trest =:= nil orelse Trest =:= []) of
                true -> Tname;
                false -> (Tname ++ "<" ++ string_join(Trest, ", ") ++ ">")
            end,
            Vals = xar_t15_pjtr_rust_call_args(Margs, Vals0, IsScoped, Stbl, nil),
            xar_fmt_delim(
                ("<" ++ T0 ++ " as " ++ Tapp ++ ">::" ++ Mnm ++ "("),
                ")",
                Vals,
                xar_lang_unit("rust"),
                nil,
                100
            );
        false ->
            Wexpr = xar_t15_pjtr_witness_expr(Meta, Env, Stbl, Lang),
            xar_fmt_delim((Wexpr ++ "." ++ Mnm ++ "("), ")", Vals0, xar_lang_unit(Lang), nil, 100)
    end.

%% Render `(__xar_t15_generic fn (meta...) arg...)` by injecting resolved witness expressions before
%% the call's original arguments.
% -spec xar_t15_pjtr_generic(any(), any(), any(), string()) -> string().
xar_t15_pjtr_generic(Args, Env, Stbl, Lang) ->
    FnSym = al_car(Args),
    Infos = al_car(al_cdr(Args)),
    Cargs = al_cdr(al_cdr(Args)),
    FnStr = xar_env_lookup_in_opt(al_str(FnSym), Env, Stbl, Lang, nil),
    Wstrs = xar_map_list(Infos, fun(M) -> xar_t15_pjtr_witness_expr(M, Env, Stbl, Lang) end),
    Astrs = xar_render_expr_list(Cargs, Env, Stbl, Lang, nil),
    xar_fmt_delim((FnStr ++ "("), ")", xar_append_fast(Wstrs, Astrs), xar_lang_unit(Lang), nil, 100).

%% Resolve a record type or alias to `(sorted-fields open-p row unique)` expanding aliases up to depth 8.
% local
xar_t15_pjtr_rec_info(Ty, Env, Stbl) ->
    Rt = case (al_truthy(Stbl) andalso is_atom(Ty)) of
        true -> xar_expand_ty_alias(Ty, Env, Stbl, 8);
        false -> Ty
    end,
    xar_t15_record_info(Rt, Env, Stbl).

%% Seed `:where`-constrained generic function names into `stbl` for Rust string-literal coercion.
xar_t15_pjtr_seed_rust_stbl(Forms, Stbl) ->
    xar_t15_pjtr_seed_rust_loop(
        Forms,
        "",
        case (Stbl =:= nil orelse Stbl =:= []) of
            true -> #{};
            false -> Stbl
        end
    ).

%% Walk top-level and module defs recording `__t15_wfn_<k>` for every `:where`-constrained function.
% local
% -spec xar_t15_pjtr_seed_rust_loop(any(), string(), any()) -> any().
xar_t15_pjtr_seed_rust_loop(Forms, Scope, Stbl) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Stbl;
        false ->
            F = al_car(Forms),
            Hn = case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true -> string:lowercase(al_str(al_car(F)));
                false -> ""
            end,
            St2 = case ((Hn =:= "module") andalso al_pairp(al_cdr(F)) andalso is_atom(al_car(al_cdr(F)))) of
                true -> Ns = case (Scope =:= "") of
                    true -> string:lowercase(al_str(al_car(al_cdr(F))));
                    false -> (Scope ++ "/" ++ string:lowercase(al_str(al_car(al_cdr(F)))))
                end,
                xar_t15_pjtr_seed_rust_loop(al_cdr(al_cdr(F)), Ns, Stbl);
                false -> case ((al_truthy(xar_str_eq2(Hn, "def", "def-")) orelse
                        al_truthy(xar_str_eq2(Hn, "defun", "defun-local"))) andalso
                    al_pairp(al_cdr(al_cdr(F))) andalso
                    al_truthy(xar_fn_hdr_p(al_car(al_cdr(F)))) andalso
                    al_truthy(xar_t15_where(al_car(al_cdr(F))))) of
                    true -> Nm = string:lowercase(al_str(al_car(al_car(al_cdr(F))))),
                    K = case (Scope =:= "") of
                        true -> Nm;
                        false -> (Scope ++ "/" ++ Nm)
                    end,
                    al_put(Stbl, ("__t15_wfn_" ++ K), true);
                    false -> Stbl
                end
            end,
            xar_t15_pjtr_seed_rust_loop(al_cdr(Forms), Scope, St2)
    end.

%% Return true when `raw-hd` resolves to a `:where`-constrained generic function in `stbl`.
% -spec xar_t15_pjtr_rust_where_fn_p(string(), any(), any()) -> boolean().
xar_t15_pjtr_rust_where_fn_p(RawHd, Env, Stbl) ->
    case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false ->
            Low = string:lowercase(RawHd),
            Cm = case (Env =:= nil orelse Env =:= []) of
                true -> nil;
                false -> xar_env_curmod(Env)
            end,
            (((not (Cm =:= nil orelse Cm =:= [])) andalso
                    maps:is_key(("__t15_wfn_" ++ Cm ++ "/" ++ Low), Stbl)) orelse
                maps:is_key(("__t15_wfn_" ++ Low), Stbl))
    end.

%% Seed function parameter and return type annotations into `stbl` for TypeScript record-type
%% inference across function calls and row-preserving updates.
xar_t15_pjtr_seed_ts_stbl(Forms, Stbl) ->
    xar_t15_pjtr_seed_ts_loop(
        Forms,
        "",
        case (Stbl =:= nil orelse Stbl =:= []) of
            true -> #{};
            false -> Stbl
        end
    ).

%% Walk top-level and inline-module definitions to record `__t15_fn_ret_<k>` and `__t15_fn_ps_<k>`.
% local
% -spec xar_t15_pjtr_seed_ts_loop(any(), string(), any()) -> any().
xar_t15_pjtr_seed_ts_loop(Forms, Scope, Stbl) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Stbl;
        false ->
            F = al_car(Forms),
            Hn = case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true -> string:lowercase(al_str(al_car(F)));
                false -> ""
            end,
            St2 = case ((Hn =:= "module") andalso al_pairp(al_cdr(F)) andalso is_atom(al_car(al_cdr(F)))) of
                true -> Ns = case (Scope =:= "") of
                    true -> string:lowercase(al_str(al_car(al_cdr(F))));
                    false -> (Scope ++ "/" ++ string:lowercase(al_str(al_car(al_cdr(F)))))
                end,
                xar_t15_pjtr_seed_ts_loop(al_cdr(al_cdr(F)), Ns, Stbl);
                false -> case ((al_truthy(xar_str_eq2(Hn, "def", "def-")) orelse
                        al_truthy(xar_str_eq2(Hn, "defun", "defun-local"))) andalso
                    al_pairp(al_cdr(al_cdr(F))) andalso
                    al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
                    true -> Hdr = al_car(al_cdr(F)),
                    Nm = string:lowercase(al_str(case (is_list(Hdr) andalso Hdr =/= []) of
    true -> al_car(Hdr);
    false -> Hdr
end)),
                    K = case (Scope =:= "") of
                        true -> Nm;
                        false -> (Scope ++ "/" ++ Nm)
                    end,
                    Ps = xar_map_list(
                        xar_strip_rest_marker(al_nth(2, F), nil),
                        fun(P) -> {values, _N, _H, Ty} = xar_split_typed_item(P),
                            Ty end
                    ),
                    Rest = al_cdr(al_cdr(al_cdr(F))),
                    Rt = case ((is_list(Rest) andalso Rest =/= []) andalso
                        (al_car(Rest) =:= '->') andalso
                        al_pairp(al_cdr(Rest))) of
                        true -> al_car(al_cdr(Rest));
                        false -> nil
                    end,
                    case al_truthy(Rt) of
                        true -> al_put(al_put(Stbl, ("__t15_fn_ret_" ++ K), Rt), ("__t15_fn_ps_" ++ K), Ps);
                        false -> Stbl
                    end;
                    false -> Stbl
                end
            end,
            xar_t15_pjtr_seed_ts_loop(al_cdr(Forms), Scope, St2)
    end.

%% Track `let`/`let*`/`par-let` binding types in `stbl` for TypeScript (extending the Rust-only
%% `xar-stbl-let-tys` helper so record-typed locals propagate to `(get ...)` call sites).
% -spec xar_t15_pjtr_let_tys(any(), any(), boolean(), any(), string()) -> any().
xar_t15_pjtr_let_tys(Stbl, Bnds, IsStar, Env, Lang) ->
    case ((Lang =:= "ts") andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
        true ->
            case al_truthy(IsStar) of
                true -> xar_t15_pjtr_letstar_tys_loop(Bnds, Env, Stbl);
                false ->
                    Vt = al_map_get_or(Stbl, "__cur_var_tys", #{}),
                    al_put(Stbl, "__cur_var_tys", xar_t15_pjtr_let_tys_loop(Bnds, Env, Stbl, Vt))
            end;
        false -> xar_stbl_let_tys(Stbl, Bnds, IsStar, Lang)
    end.

%% Update `__cur_var_tys` in parallel for TS `let`/`par-let` bindings using record-aware inference.
% local
xar_t15_pjtr_let_tys_loop(Bnds, Env, OuterStbl, Acc) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> Acc;
        false ->
            B = al_car(Bnds),
            Lhs = case (is_list(B) andalso B =/= []) of
                true -> al_car(B);
                false -> B
            end,
            Rhs = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_car(al_cdr(B));
                false -> nil
            end,
            {values, Sym, HasTy, Ty} = xar_split_let_lhs(Lhs),
            Ity = case al_truthy(HasTy) of
                true -> Ty;
                false -> xar_t15_pjtr_infer_ty(Rhs, Env, OuterStbl)
            end,
            xar_t15_pjtr_let_tys_loop(
                al_cdr(Bnds),
                Env,
                OuterStbl,
                al_put(Acc, string:lowercase(al_str(Sym)), Ity)
            )
    end.

%% Update `__cur_var_tys` sequentially for TS `let*` bindings using record-aware inference.
% local
xar_t15_pjtr_letstar_tys_loop(Bnds, Env, Stbl) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> Stbl;
        false ->
            B = al_car(Bnds),
            Lhs = case (is_list(B) andalso B =/= []) of
                true -> al_car(B);
                false -> B
            end,
            Rhs = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_car(al_cdr(B));
                false -> nil
            end,
            {values, Sym, HasTy, Ty} = xar_split_let_lhs(Lhs),
            Ity = case al_truthy(HasTy) of
                true -> Ty;
                false -> xar_t15_pjtr_infer_ty(Rhs, Env, Stbl)
            end,
            Vt = al_map_get_or(Stbl, "__cur_var_tys", #{}),
            St2 = al_put(Stbl, "__cur_var_tys", al_put(Vt, string:lowercase(al_str(Sym)), Ity)),
            xar_t15_pjtr_letstar_tys_loop(al_cdr(Bnds), Env, St2)
    end.

%% Track `mv-let`/`bind` binding types in `stbl` for TypeScript alongside Rust.
% -spec xar_t15_pjtr_mvlet_tys(any(), any(), any(), string()) -> any().
xar_t15_pjtr_mvlet_tys(Stbl, Vars, Prod, Lang) ->
    case ((Lang =:= "ts") andalso
        (not (Stbl =:= nil orelse Stbl =:= [])) andalso
        al_truthy(xar_proper_list_p(Vars))) of
        true ->
            Vals = case ((is_list(Prod) andalso Prod =/= []) andalso
                is_atom(al_car(Prod)) andalso
                (string:lowercase(al_str(al_car(Prod))) =:= "values")) of
                true -> al_cdr(Prod);
                false -> case ((is_list(Vars) andalso Vars =/= []) andalso al_null(al_cdr(Vars))) of
                    true -> [Prod];
                    false -> nil
                end
            end,
            Vt = al_map_get_or(Stbl, "__cur_var_tys", #{}),
            al_put(Stbl, "__cur_var_tys", xar_stbl_mvlet_tys_loop(Vars, Vals, Stbl, Vt));
        false -> xar_stbl_mvlet_tys(Stbl, Vars, Prod, Lang)
    end.

%% Track lambda parameter types in `stbl` for TypeScript alongside Rust.
% -spec xar_t15_pjtr_lambda_tys(any(), any(), string()) -> any().
xar_t15_pjtr_lambda_tys(Stbl, Params, Lang) ->
    case ((Lang =:= "ts") andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
        true -> xar_stbl_with_param_tys(Stbl, Params);
        false -> xar_stbl_lambda_tys(Stbl, Params, Lang)
    end.

%% Match a row-polymorphic function return against an actual argument sharing the same row variable.
% local
xar_t15_pjtr_row_ret(Rty, FormalPs, ActualArgs, Env, Stbl) ->
    Rinfo = xar_t15_pjtr_rec_info(Rty, Env, Stbl),
    case (al_truthy(Rinfo) andalso al_truthy(al_nth(2, Rinfo))) of
        true ->
            Rv = string:lowercase(al_str(al_nth(2, Rinfo))),
            xar_t15_pjtr_row_ret_loop(FormalPs, ActualArgs, Rv, Rty, Env, Stbl);
        false -> Rty
    end.

%% Scan formal/actual parameter pairs to inherit a concrete record type when row variables match.
% local
% -spec xar_t15_pjtr_row_ret_loop(any(), any(), string(), any(), any(), any()) -> any().
xar_t15_pjtr_row_ret_loop(Fps, Args, Rv, Fallback, Env, Stbl) ->
    case ((not (is_list(Fps) andalso Fps =/= [])) orelse (not (is_list(Args) andalso Args =/= []))) of
        true -> Fallback;
        false ->
            Pinfo = xar_t15_pjtr_rec_info(al_car(Fps), Env, Stbl),
            case (al_truthy(Pinfo) andalso
                al_truthy(al_nth(2, Pinfo)) andalso
                (string:lowercase(al_str(al_nth(2, Pinfo))) =:= Rv)) of
                true ->
                    Aty = xar_t15_pjtr_infer_ty(al_car(Args), Env, Stbl),
                    case (al_truthy(Aty) andalso al_truthy(xar_t15_pjtr_rec_info(Aty, Env, Stbl))) of
                        true -> Aty;
                        false -> Fallback
                    end;
                false -> xar_t15_pjtr_row_ret_loop(al_cdr(Fps), al_cdr(Args), Rv, Fallback, Env, Stbl)
            end
    end.

%% Infer the raw Alien type of an expression for TS record accessor dispatch, handling variables,
%% seeded function returns, row-preserving calls, `put`/`del`, nested `get`, and `if`/`progn`.
% local
xar_t15_pjtr_infer_ty(E, Env, Stbl) ->
    case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> case ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E))) of
            true -> Hn = string:lowercase(al_str(al_car(E))),
            Args = al_cdr(E),
            case (Hn =:= "__xar_t15_call") of
                true -> al_nth(5, al_car(al_cdr(E)));
                false -> case ((al_truthy(xar_str_eq2(Hn, "put", "map-put")) orelse
                        al_truthy(xar_str_eq2(Hn, "del", "map-del"))) andalso
                    (is_list(Args) andalso Args =/= [])) of
                    true -> xar_t15_pjtr_infer_ty(al_car(Args), Env, Stbl);
                    false -> case (al_truthy(xar_str_eq2(Hn, "get", "map-get")) andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        al_pairp(al_cdr(Args))) of
                        true -> Mty = xar_t15_pjtr_infer_ty(al_car(Args), Env, Stbl),
                        Info = case al_truthy(Mty) of
                            true -> xar_t15_pjtr_rec_info(Mty, Env, Stbl);
                            false -> nil
                        end,
                        K = al_car(al_cdr(Args)),
                        case (al_truthy(Info) andalso
                            (is_list(K) andalso K =/= []) andalso
                            (al_car(K) =:= quote) andalso
                            al_pairp(al_cdr(K)) andalso
                            is_atom(al_car(al_cdr(K)))) of
                            true ->
                                Fld = xar_t15_record_field(Info, al_car(al_cdr(K))),
                                case al_truthy(Fld) of
                                    true -> xar_t15_record_field_type(Fld);
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case ((Hn =:= "if") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                            true -> case xar_t15_pjtr_infer_ty(al_car(al_cdr(Args)), Env, Stbl) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_pairp(al_cdr(al_cdr(Args))) of
                                        true -> xar_t15_pjtr_infer_ty(al_car(al_cdr(al_cdr(Args))), Env, Stbl);
                                        false -> nil
                                    end
                            end;
                            false -> case ((Hn =:= "progn") andalso (is_list(Args) andalso Args =/= [])) of
                                true -> xar_t15_pjtr_infer_ty(xar_list_last(Args), Env, Stbl);
                                false -> Cm = case (Env =:= nil orelse Env =:= []) of
                                    true -> nil;
                                    false -> xar_env_curmod(Env)
                                end,
                                K1 = case (Cm =:= nil orelse Cm =:= []) of
                                    true -> Hn;
                                    false -> (Cm ++ "/" ++ Hn)
                                end,
                                Rt = case maps:get(("__t15_fn_ret_" ++ K1), Stbl, nil) of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        maps:get(("__t15_fn_ret_" ++ Hn), Stbl, nil)
                                end,
                                Ps = case maps:get(("__t15_fn_ps_" ++ K1), Stbl, nil) of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        maps:get(("__t15_fn_ps_" ++ Hn), Stbl, nil)
                                end,
                                case al_truthy(Rt) of
                                    true -> xar_t15_pjtr_row_ret(Rt, Ps, Args, Env, Stbl);
                                    false -> xar_t15_infer(E, Stbl)
                                end
                            end
                        end
                    end
                end
            end;
            false -> xar_t15_infer(E, Stbl)
        end
    end.

%% Deterministic 8-hex FNV-1a hash used to name inline TS record accessors without collisions.
% local
% -spec xar_t15_pjtr_fnv_loop(string(), integer(), integer(), integer()) -> integer().
xar_t15_pjtr_fnv_loop(S, I, N, H) ->
    case (I >= N) of
        true -> H;
        false ->
            xar_t15_pjtr_fnv_loop(
                S,
                al_wrap((I + 1)),
                N,
                (al_wrap(((H bxor al_at(S, I)) * 16777619)) band 4294967295)
            )
    end.

%% Format one 4-bit nibble as a lowercase hex digit.
% local
% -spec xar_t15_pjtr_hex1(integer()) -> string().
xar_t15_pjtr_hex1(D) ->
    al_sub("0123456789abcdef", D, al_wrap((D + 1))).

%% Convert a 32-bit hash integer into an 8-character lowercase hex string.
% local
% -spec xar_t15_pjtr_hex8(integer(), integer(), any()) -> string().
xar_t15_pjtr_hex8(H, K, Acc) ->
    case (K =< 0) of
        true -> bytes_concat(Acc);
        false -> xar_t15_pjtr_hex8((H bsr 4), al_wrap((K - 1)), al_cons(xar_t15_pjtr_hex1((H band 15)), Acc))
    end.

%% Compute an 8-character lowercase hex digest for `s`.
% local
% -spec xar_t15_pjtr_hash8(string()) -> string().
xar_t15_pjtr_hash8(S) ->
    xar_t15_pjtr_hex8(xar_t15_pjtr_fnv_loop(S, 0, al_len(S), 2166136261), 8, nil).

%% Test whether a raw type expression mentions any active generic type variable in `tpset`.
% local
% -spec xar_t15_pjtr_has_tvar_p(any(), any()) -> boolean().
xar_t15_pjtr_has_tvar_p(Ty, Tpset) ->
    case (Tpset =:= nil orelse Tpset =:= []) of
        true -> nil;
        false -> case is_atom(Ty) of
            true -> maps:is_key(string:lowercase(al_str(Ty)), Tpset);
            false -> case (is_list(Ty) andalso Ty =/= []) of
                true -> case xar_t15_pjtr_has_tvar_p(al_car(Ty), Tpset) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xar_t15_pjtr_has_tvar_p(al_cdr(Ty), Tpset)
                end;
                false -> nil
            end
        end
    end.

%% Build the TS typed record accessor descriptor `#(inline-p name rec-ts key-str ret-ts nullable-p)`
%% for a `(get r ':k)` call, or `nil` when `r` is not a statically known record with declared `:k`.
% local
xar_t15_pjtr_ts_get_spec(Args, Env, Stbl) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args)))) of
        true -> nil;
        false ->
            Karg = al_car(al_cdr(Args)),
            case (not ((is_list(Karg) andalso Karg =/= []) andalso
                (al_car(Karg) =:= quote) andalso
                al_pairp(al_cdr(Karg)) andalso
                is_atom(al_car(al_cdr(Karg))) andalso
                al_truthy(string_eq_at(al_str(al_car(al_cdr(Karg))), 0, ":")))) of
                true -> nil;
                false ->
                    Mty = xar_t15_pjtr_infer_ty(al_car(Args), Env, Stbl),
                    Info = case al_truthy(Mty) of
                        true -> xar_t15_pjtr_rec_info(Mty, Env, Stbl);
                        false -> nil
                    end,
                    Ksym = al_car(al_cdr(Karg)),
                    Fld = case al_truthy(Info) of
                        true -> xar_t15_record_field(Info, Ksym);
                        false -> nil
                    end,
                    case (Fld =:= nil orelse Fld =:= []) of
                        true -> nil;
                        false ->
                            Kw = xar_env_kw(Env),
                            Kstr = al_str(Ksym),
                            Klow = string:lowercase(Kstr),
                            Kstem0 = xar_pascal_ident(al_sub(Kstr, 1, al_len(Kstr)), Kw),
                            Kcoll = xar_t15_kstem_coll_p(al_car(Info), Klow, Kstem0, Kw),
                            Kstem = case al_truthy(Kcoll) of
                                true -> (Kstem0 ++ "_" ++ al_sub(xar_t15_pjtr_hash8(Klow), 0, 4));
                                false -> Kstem0
                            end,
                            Fty = xar_t15_record_field_type(Fld),
                            Opt = xar_t15_record_optional_p(Fld),
                            IsNull = case Opt of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> xar_ty_opt_p(Fty) end,
                            Rt0 = xar_render_type_in(Fty, "ts", Kw, Env, Stbl),
                            RetTs = case (al_truthy(Opt) andalso (not al_truthy(xar_ty_opt_p(Fty)))) of
                                true ->
                                    case (al_truthy(xar_str_contains_p(Rt0, "=>")) andalso (not al_truthy(xar_paren_wrapped_p(Rt0)))) of
                                        true -> ("(" ++ Rt0 ++ ") | null");
                                        false -> (Rt0 ++ " | null")
                                    end;
                                false -> Rt0
                            end,
                            InMod = (not al_null(xar_env_curmod(Env))),
                            RecTs = case (is_atom(Mty) andalso (not al_truthy(InMod))) of
                                true -> xar_render_type_in(Mty, "ts", Kw, Env, Stbl);
                                false -> xar_t15_render_record(Mty, "ts", Kw, Env, Stbl, nil)
                            end,
                            Tpset = xar_eff_tpset(nil, Stbl),
                            IsGen = case xar_t15_pjtr_has_tvar_p(Fty, Tpset) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xar_t15_pjtr_has_tvar_p(Mty, Tpset)
                            end,
                            Nm0 = case (is_atom(Mty) andalso (not al_truthy(InMod))) of
                                true -> (xar_sanitize_ident(al_str(Mty), "ts", Kw) ++ "Get" ++ Kstem);
                                false -> ("alRec" ++ xar_t15_pjtr_hash8((RecTs ++ "|" ++ Klow ++ "|" ++ RetTs)) ++ "Get" ++ Kstem)
                            end,
                            Nm = xar_t11_fresh(Nm0, Stbl),
                            al_vec([IsGen, Nm, RecTs, Kstr, RetTs, IsNull])
                    end
            end
    end.

%% Render `(car x)` or `(cdr x)` using tuple indexing (`.0`/`.1` in Rust, `[0]`/`[1]` in Py/JS/TS)
%% when `x` is statically typed as `(pair ...)`, preserving legacy `head(...)`/`tail(...)` otherwise.
% -spec xar_t15_pjtr_render_carcdr(string(), any(), any(), any(), string()) -> string().
xar_t15_pjtr_render_carcdr(Hn, Arg, Env, Stbl, Lang) ->
    E = xar_render_expr(Arg, Env, Stbl, Lang),
    Ty = xar_infer_arg_ty(Arg, Stbl),
    IsPair = ((is_list(Ty) andalso Ty =/= []) andalso
        is_atom(al_car(Ty)) andalso
        (string:lowercase(al_str(al_car(Ty))) =:= "pair")),
    case (al_truthy(IsPair) andalso (Lang =:= "rust")) of
        true -> (xar_wrap_recv(E) ++ case (Hn =:= "car") of
    true -> ".0";
    false -> ".1"
end);
        false -> case al_truthy(IsPair) of
            true -> (xar_wrap_recv(E) ++ case (Hn =:= "car") of
    true -> "[0]";
    false -> "[1]"
end);
            false -> (case (Hn =:= "car") of
    true -> "head(";
    false -> "tail("
end ++ E ++ ")")
        end
    end.

%% Render `(get m k)` / `(map-get m k)` across Python, JS, TypeScript, and Rust: TypeScript routes
%% statically known record reads through typed accessors, and JS/TS normalize missing keys to `null`.
% -spec xar_t15_pjtr_render_get(any(), any(), any(), string()) -> string().
xar_t15_pjtr_render_get(Args, Env, Stbl, Lang) ->
    Spec = case (Lang =:= "ts") of
        true -> xar_t15_pjtr_ts_get_spec(Args, Env, Stbl);
        false -> nil
    end,
    case (not (Spec =:= nil orelse Spec =:= [])) of
        true -> Mstr = xar_render_expr(al_car(Args), Env, Stbl, "ts"),
        case al_truthy(al_at(Spec, 0)) of
            true ->
                AccExpr = (xar_wrap_recv(Mstr) ++ ".get(sym(" ++ xar_escape_str(al_at(Spec, 3)) ++ "))"),
                case al_truthy(al_at(Spec, 5)) of
                    true -> ("((" ++ AccExpr ++ " ?? null) as " ++ al_at(Spec, 4) ++ ")");
                    false -> ("(" ++ AccExpr ++ " as " ++ al_at(Spec, 4) ++ ")")
                end;
            false -> (al_at(Spec, 1) ++ "(" ++ Mstr ++ ")")
        end;
        false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
            true -> ("(" ++ xar_wrap_recv(xar_render_expr(al_car(Args), Env, Stbl, Lang)) ++ ".get(" ++ xar_render_expr(al_car(al_cdr(Args)), Env, Stbl, Lang) ++ ") ?? null)");
            false -> (xar_wrap_recv(xar_render_expr(al_car(Args), Env, Stbl, Lang)) ++ ".get(" ++ xar_render_expr(al_car(al_cdr(Args)), Env, Stbl, Lang) ++ ")")
        end
    end.

%% Emit one TypeScript typed record accessor function from its descriptor vector.
% local
% -spec xar_t15_pjtr_fmt_ts_accessor(list()) -> string().
xar_t15_pjtr_fmt_ts_accessor(Spec) ->
    Nm = al_at(Spec, 1),
    RecTs = al_at(Spec, 2),
    Kstr = al_at(Spec, 3),
    RetTs = al_at(Spec, 4),
    IsNull = al_at(Spec, 5),
    GetE = ("r.get(sym(" ++ xar_escape_str(Kstr) ++ "))"),
    Body = case al_truthy(IsNull) of
        true -> ("(" ++ GetE ++ " ?? null) as " ++ RetTs);
        false -> (GetE ++ " as " ++ RetTs)
    end,
    ("function " ++ Nm ++ "(r: " ++ RecTs ++ "): " ++ RetTs ++ " {\n  return " ++ Body ++ ";\n}\n\n").

%% Walk a list of expressions collecting deduplicated TS typed record accessor descriptors.
% local
xar_t15_pjtr_ts_collect_list(Xs, Env, Stbl, Seen, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> {values, Seen, Acc};
        false ->
            {values, S1, A1} = xar_t15_pjtr_ts_collect_expr(al_car(Xs), Env, Stbl, Seen, Acc),
            xar_t15_pjtr_ts_collect_list(al_cdr(Xs), Env, Stbl, S1, A1)
    end.

%% Walk `let` / `let*` / `par-let` binding initializers while updating `stbl` identically to rendering.
% local
% -spec xar_t15_pjtr_ts_collect_let(any(), boolean(), any(), any(), any(), any(), any()) -> any().
xar_t15_pjtr_ts_collect_let(Bnds, IsStar, Env, Outer, Cur, Seen, Acc) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> {values, Cur, Seen, Acc};
        false ->
            B = al_car(Bnds),
            Rhs = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_car(al_cdr(B));
                false -> nil
            end,
            EvalSt = case al_truthy(IsStar) of
                true -> Cur;
                false -> Outer
            end,
            {values, S1, A1} = xar_t15_pjtr_ts_collect_expr(Rhs, Env, EvalSt, Seen, Acc),
            Cur2 = xar_t15_pjtr_let_tys(Cur, [B], true, Env, "ts"),
            xar_t15_pjtr_ts_collect_let(al_cdr(Bnds), IsStar, Env, Outer, Cur2, S1, A1)
    end.

%% Walk `cond` / `case` / `match` clauses collecting TS record accessors from guards and bodies.
% local
% -spec xar_t15_pjtr_ts_collect_clauses(any(), boolean(), any(), any(), any(), any()) -> any().
xar_t15_pjtr_ts_collect_clauses(Cls, IsCond, Env, Stbl, Seen, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> {values, Seen, Acc};
        false ->
            C = al_car(Cls),
            case (not (is_list(C) andalso C =/= [])) of
                true -> xar_t15_pjtr_ts_collect_clauses(al_cdr(Cls), IsCond, Env, Stbl, Seen, Acc);
                false ->
                    {values, S1, A1} = case al_truthy(IsCond) of
                        true -> xar_t15_pjtr_ts_collect_expr(al_car(C), Env, Stbl, Seen, Acc);
                        false -> {values, Seen, Acc}
                    end,
                    {values, S2, A2} = xar_t15_pjtr_ts_collect_list(al_cdr(C), Env, Stbl, S1, A1),
                    xar_t15_pjtr_ts_collect_clauses(al_cdr(Cls), IsCond, Env, Stbl, S2, A2)
            end
    end.

%% Collect TS record accessor descriptors from one expression AST, matching `xar-t15-pjtr-render-get`.
% local
xar_t15_pjtr_ts_collect_expr(E, Env, Stbl, Seen, Acc) ->
    case ((not (is_list(E) andalso E =/= [])) orelse (not is_atom(al_car(E)))) of
        true ->
            case (is_list(E) andalso E =/= []) of
                true -> xar_t15_pjtr_ts_collect_list(E, Env, Stbl, Seen, Acc);
                false -> {values, Seen, Acc}
            end;
        false ->
            Hn = string:lowercase(al_str(al_car(E))),
            Args = al_cdr(E),
            case al_truthy(xar_str_eq2(Hn, "quote", "quasiquote")) of
                true -> {values, Seen, Acc};
                false -> case (al_truthy(xar_str_eq2(Hn, "get", "map-get")) andalso (xar_proper_list_len(Args) =:= 2)) of
                    true -> Spec = xar_t15_pjtr_ts_get_spec(Args, Env, Stbl),
                    Add = case al_truthy(Spec) of
                        true ->
                            ((not al_truthy(al_at(Spec, 0))) andalso (not maps:is_key(al_at(Spec, 1), Seen)));
                        false -> nil
                    end,
                    S1 = case al_truthy(Add) of
                        true -> al_put(Seen, al_at(Spec, 1), true);
                        false -> Seen
                    end,
                    A1 = case al_truthy(Add) of
                        true -> al_cons(Spec, Acc);
                        false -> Acc
                    end,
                    xar_t15_pjtr_ts_collect_list(Args, Env, Stbl, S1, A1);
                    false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
                        (is_list(Args) andalso Args =/= [])) of
                        true -> {values, St2, S1_1, A1_1} = xar_t15_pjtr_ts_collect_let(al_car(Args), (Hn =:= "let*"), Env, Stbl, Stbl, Seen, Acc),
                        xar_t15_pjtr_ts_collect_list(al_cdr(Args), Env, St2, S1_1, A1_1);
                        false -> case (al_truthy(xar_str_eq2(Hn, "bind", "mv-let")) andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            al_pairp(al_cdr(Args))) of
                            true -> {values, S1_2, A1_2} = xar_t15_pjtr_ts_collect_expr(al_car(al_cdr(Args)), Env, Stbl, Seen, Acc),
                            St2_1 = xar_t15_pjtr_mvlet_tys(Stbl, al_car(Args), al_car(al_cdr(Args)), "ts"),
                            xar_t15_pjtr_ts_collect_list(al_cdr(al_cdr(Args)), Env, St2_1, S1_2, A1_2);
                            false -> case (al_truthy(xar_str_eq2(Hn, "lambda", "fn")) andalso (is_list(Args) andalso Args =/= [])) of
                                true -> St2_2 = xar_t15_pjtr_lambda_tys(Stbl, al_car(Args), "ts"),
                                xar_t15_pjtr_ts_collect_list(al_cdr(Args), Env, St2_2, Seen, Acc);
                                false -> case (Hn =:= "cond") of
                                    true -> xar_t15_pjtr_ts_collect_clauses(Args, true, Env, Stbl, Seen, Acc);
                                    false -> case (al_truthy(xar_str_eq2(Hn, "case", "match")) andalso (is_list(Args) andalso Args =/= [])) of
                                        true -> {values, S1_3, A1_3} = xar_t15_pjtr_ts_collect_expr(al_car(Args), Env, Stbl, Seen, Acc),
                                        xar_t15_pjtr_ts_collect_clauses(al_cdr(Args), nil, Env, Stbl, S1_3, A1_3);
                                        false -> case (Hn =:= "__xar_t15_call") of
                                            true -> xar_t15_pjtr_ts_collect_list(al_cdr(al_cdr(Args)), Env, Stbl, Seen, Acc);
                                            false -> case (Hn =:= "__xar_t15_generic") of
                                                true -> xar_t15_pjtr_ts_collect_list(al_cdr(al_cdr(Args)), Env, Stbl, Seen, Acc);
                                                false -> xar_t15_pjtr_ts_collect_list(Args, Env, Stbl, Seen, Acc)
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

%% Collect TS record accessors from one `def`/`def-`/`defun`/`defun-local` body under its param types.
% local
xar_t15_pjtr_ts_collect_def(F, Env, Stbl, Seen, Acc) ->
    {values, _Fs, _Fr, Tparams0} = xar_split_fn_hdr(al_car(al_cdr(F))),
    {values, Tparams, _Ev} = xar_partition_tparams(Tparams0),
    {values, _Tvs, Tpset} = xar_disambig_tparams(Tparams, xar_env_kw(Env), nil),
    St1 = xar_stbl_with_param_tys(xar_stbl_with_tpset(Stbl, Tpset), al_nth(2, F)),
    Rest = al_cdr(al_cdr(al_cdr(F))),
    Body = case ((is_list(Rest) andalso Rest =/= []) andalso
        (al_car(Rest) =:= '->') andalso
        al_pairp(al_cdr(Rest))) of
        true -> al_cdr(al_cdr(Rest));
        false -> Rest
    end,
    xar_t15_pjtr_ts_collect_list(Body, Env, St1, Seen, Acc).

%% Collect TS record accessors across top-level forms, inline modules, and impl member bodies.
% local
xar_t15_pjtr_ts_collect_forms(Forms, Env, Stbl, Seen, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> {values, Seen, Acc};
        false ->
            F = al_car(Forms),
            Hn = case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true -> string:lowercase(al_str(al_car(F)));
                false -> ""
            end,
            {values, S1, A1} = case ((Hn =:= "module") andalso al_pairp(al_cdr(F)) andalso is_atom(al_car(al_cdr(F)))) of
                true -> Cm = xar_env_curmod(Env),
                Nm = string:lowercase(al_str(al_car(al_cdr(F)))),
                Nmod = case (Cm =:= nil orelse Cm =:= []) of
                    true -> Nm;
                    false -> (Cm ++ "/" ++ Nm)
                end,
                Menv = xar_env_with_mod(Env, Nmod, xar_env_aliases(Env), xar_env_unqual(Env)),
                xar_t15_pjtr_ts_collect_forms(al_cdr(al_cdr(F)), Menv, Stbl, Seen, Acc);
                false -> case ((al_truthy(xar_str_eq2(Hn, "def", "def-")) orelse
                        al_truthy(xar_str_eq2(Hn, "defun", "defun-local"))) andalso
                    al_pairp(al_cdr(al_cdr(F))) andalso
                    al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
                    true -> xar_t15_pjtr_ts_collect_def(F, Env, Stbl, Seen, Acc);
                    false -> case al_truthy(xar_impl_form_p(F)) of
                        true -> xar_t15_pjtr_ts_collect_forms(xar_impl_members(F), Env, Stbl, Seen, Acc);
                        false -> case (al_truthy(xar_trait_form_p(F)) orelse
                            al_truthy(xar_str_eq2(Hn, "struct", "defstruct")) orelse
                            al_truthy(xar_str_eq2(Hn, "data", "type")) orelse
                            al_truthy(xar_str_eq2(Hn, "import", "export"))) of
                            true -> {values, Seen, Acc};
                            false -> xar_t15_pjtr_ts_collect_expr(F, Env, Stbl, Seen, Acc)
                        end
                    end
                end
            end,
            xar_t15_pjtr_ts_collect_forms(al_cdr(Forms), Env, Stbl, S1, A1)
    end.

%% Emit all deduplicated TypeScript typed record accessor functions needed by `forms`.
% -spec xar_t15_pjtr_ts_accessors(any(), any(), any()) -> string().
xar_t15_pjtr_ts_accessors(Forms, Env, Stbl) ->
    {values, _Seen, Specs} = xar_t15_pjtr_ts_collect_forms(Forms, Env, Stbl, #{}, nil),
    case (Specs =:= nil orelse Specs =:= []) of
        true -> "";
        false -> bytes_concat(xar_map_list(lists:reverse(Specs), fun xar_t15_pjtr_fmt_ts_accessor/1))
    end.

%% Scan `body` for `Protocol[...]` clauses and collect the distinct TypeVar names they reference.
% local
% -spec xar_t15_pjtr_py_proto_tvars_loop(string(), integer(), any()) -> any().
xar_t15_pjtr_py_proto_tvars_loop(Body, Pos, Acc) ->
    I = string_find(Body, "Protocol[", Pos),
    case (I < 0) of
        true -> Acc;
        false ->
            J = string_find(Body, "]", al_wrap((I + 9))),
            case (J < 0) of
                true -> Acc;
                false ->
                    Inner = al_sub(Body, al_wrap((I + 9)), J),
                    Parts = xar_t15_pjtr_split_csv(Inner, 0, al_len(Inner), 0, nil),
                    xar_t15_pjtr_py_proto_tvars_loop(Body, al_wrap((J + 1)), xar_t15_pjtr_dedup_add(Parts, Acc))
            end
    end.

%% Strip leading ASCII whitespace from `s` so comma-separated Python TypeVar names never start with spaces.
% local
% -spec xar_t15_pjtr_ltrim(string(), integer(), integer()) -> string().
xar_t15_pjtr_ltrim(S, I, N) ->
    case (I >= N) of
        true -> "";
        false -> case (al_at(S, I) =< 32) of
            true -> xar_t15_pjtr_ltrim(S, al_wrap((I + 1)), N);
            false -> al_sub(S, I, N)
        end
    end.

%% Split a comma-separated identifier list (`"A, B, Elem"`) trimming spaces around each entry.
% local
% -spec xar_t15_pjtr_split_csv(string(), integer(), integer(), integer(), any()) -> any().
xar_t15_pjtr_split_csv(S, I, N, St, Acc) ->
    case (I >= N) of
        true -> Tok = xar_trim(xar_t15_pjtr_ltrim(al_sub(S, St, N), 0, al_wrap((N - St)))),
        lists:reverse(case (al_len(Tok) > 0) of
    true -> al_cons(Tok, Acc);
    false -> Acc
end);
        false -> case (al_at(S, I) =:= 44) of
            true -> Tok_1 = xar_trim(xar_t15_pjtr_ltrim(al_sub(S, St, I), 0, al_wrap((I - St)))),
            xar_t15_pjtr_split_csv(
                S,
                al_wrap((I + 1)),
                N,
                al_wrap((I + 1)),
                case (al_len(Tok_1) > 0) of
                    true -> al_cons(Tok_1, Acc);
                    false -> Acc
                end
            );
            false -> xar_t15_pjtr_split_csv(S, al_wrap((I + 1)), N, St, Acc)
        end
    end.

%% Emit Python `TypeVar`, `Annotated`, `Any`, and T15 helpers only when referenced in `body`.
% local
% -spec xar_t15_pjtr_prelude_py(string()) -> string().
xar_t15_pjtr_prelude_py(Body) ->
    Tvs = xar_t15_pjtr_py_proto_tvars_loop(Body, 0, nil),
    HasRec = xar_str_contains_p(Body, "Annotated[dict["),
    HasT15 = case (not (Tvs =:= nil orelse Tvs =:= [])) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case HasRec of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xar_str_contains_p(Body, "__xar_w0")
            end
    end,
    TvS = case (Tvs =:= nil orelse Tvs =:= []) of
        true -> "";
        false -> ("from typing import TypeVar\n" ++ bytes_concat(xar_map_list(Tvs, fun(V) -> (V ++ " = TypeVar(\"" ++ V ++ "\")\n") end)))
    end,
    AnnS = case al_truthy(HasRec) of
        true -> "from typing import Annotated, Any\n";
        false -> ""
    end,
    Mput = case (al_truthy(HasRec) andalso
        al_truthy(xar_str_contains_p(Body, "map_put(")) andalso
        (not al_truthy(xar_str_contains_p(Body, "def map_put(")))) of
        true -> "def map_put(m, k, v): return {**m, k: v}\n";
        false -> ""
    end,
    Mdel = case (al_truthy(HasRec) andalso
        al_truthy(xar_str_contains_p(Body, "map_del(")) andalso
        (not al_truthy(xar_str_contains_p(Body, "def map_del(")))) of
        true -> "def map_del(m, k): return {kk: vv for kk, vv in m.items() if kk != k}\n";
        false -> ""
    end,
    ConsS = case (al_truthy(HasT15) andalso
        al_truthy(xar_str_contains_p(Body, "cons(")) andalso
        (not al_truthy(xar_str_contains_p(Body, "def cons(")))) of
        true -> "def cons(a, b): return (a, b)\n";
        false -> ""
    end,
    (TvS ++ AnnS ++ Mput ++ Mdel ++ ConsS).

%% Emit TS `AlRecord<T>` alias and JS/TS T15 record/pair helpers only when referenced.
% local
% -spec xar_t15_pjtr_prelude_jsts(string(), boolean()) -> string().
xar_t15_pjtr_prelude_jsts(Body, IsTs) ->
    HasAlrec = case al_truthy(IsTs) of true -> xar_str_contains_p(Body, "AlRecord<"); false -> nil end,
    HasRec = case HasAlrec of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case case al_truthy(IsTs) of
                true ->
                    xar_str_contains_p(Body, "ReadonlyMap<unknown, unknown>");
                false -> nil
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (not al_truthy(IsTs)) of
                        true ->
                            xar_str_contains_p(Body, "Map<symbol, *>");
                        false -> nil
                    end
            end
    end,
    HasT15 = case HasRec of
        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
        _ ->
            case xar_str_contains_p(Body, "__xar_w0") of
                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                _ ->
                    case xar_str_contains_p(Body, "Object.freeze({") of
                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                        _ ->
                            xar_str_contains_p(Body, "export const ")
                    end
            end
    end,
    AlrecS = case al_truthy(HasAlrec) of
        true -> "type AlRecord<T> = ReadonlyMap<symbol, T[keyof T]>;\n";
        false -> ""
    end,
    A = case al_truthy(IsTs) of
        true -> ": any";
        false -> ""
    end,
    Mput = case (al_truthy(HasRec) andalso
        al_truthy(xar_str_contains_p(Body, "mapPut(")) andalso
        (not al_truthy(xar_str_contains_p(Body, "function mapPut(")))) of
        true -> ("function mapPut(m" ++ A ++ ", k" ++ A ++ ", v" ++ A ++ ")" ++ A ++ " { const out = new Map(m); out.set(k, v); return out; }\n");
        false -> ""
    end,
    Mdel = case (al_truthy(HasRec) andalso
        al_truthy(xar_str_contains_p(Body, "mapDel(")) andalso
        (not al_truthy(xar_str_contains_p(Body, "function mapDel(")))) of
        true -> ("function mapDel(m" ++ A ++ ", k" ++ A ++ ")" ++ A ++ " { const out = new Map(m); out.delete(k); return out; }\n");
        false -> ""
    end,
    ConsS = case (al_truthy(HasT15) andalso
        al_truthy(xar_str_contains_p(Body, "cons(")) andalso
        (not al_truthy(xar_str_contains_p(Body, "function cons")))) of
        true ->
            case al_truthy(IsTs) of
                true -> "function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }\n";
                false -> "function cons(a, b) { return [a, b]; }\n"
            end;
        false -> ""
    end,
    (AlrecS ++ Mput ++ Mdel ++ ConsS).

%% Emit Rust T15 `cons` and `concat` helpers only when T15 traits/impls reference them.
% local
% -spec xar_t15_pjtr_prelude_rust(string()) -> string().
xar_t15_pjtr_prelude_rust(Body) ->
    HasT15 = case xar_str_contains_p(Body, " where ") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xar_str_contains_p(Body, "> for ") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xar_str_contains_p(Body, ">::")
            end
    end,
    ConsS = case (al_truthy(HasT15) andalso
        al_truthy(xar_str_contains_p(Body, "cons(")) andalso
        (not al_truthy(xar_str_contains_p(Body, "fn cons")))) of
        true -> "fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }\n";
        false -> ""
    end,
    CatS = case (al_truthy(HasT15) andalso
        al_truthy(xar_str_contains_p(Body, "concat(")) andalso
        (not al_truthy(xar_str_contains_p(Body, "fn concat")))) of
        true -> "fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!(\"{}{}\", a.as_ref(), b.as_ref()) }\n";
        false -> ""
    end,
    (ConsS ++ CatS).

%% Emit Wave-T15 target prelude additions needed by `body` (`AlRecord<T>`, Python `TypeVar`/`Annotated`/`Any`).
% -spec xar_t15_pjtr_prelude(string(), string()) -> string().
xar_t15_pjtr_prelude(Body, Lang) ->
    case (Lang =:= "py") of
        true -> xar_t15_pjtr_prelude_py(Body);
        false -> case (Lang =:= "ts") of
            true -> xar_t15_pjtr_prelude_jsts(Body, true);
            false -> case (Lang =:= "js") of
                true -> xar_t15_pjtr_prelude_jsts(Body, nil);
                false -> case (Lang =:= "rust") of
                    true -> xar_t15_pjtr_prelude_rust(Body);
                    false -> ""
                end
            end
        end
    end.

%% Format wrapped `(record ...)` / `(!record ...)` items with one field per line, keeping `&open [r]` together at the end.
% local
% -spec xar_t15_compact_record_items(any(), integer(), string(), any()) -> string().
xar_t15_compact_record_items(Items, Col, Sep, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> case ((al_car(Items) =:= '&open') andalso al_pairp(al_cdr(Items))) of
            true -> bytes_concat(lists:reverse(al_cons((Sep ++ "&open " ++ xar_fmt_compact_flat(al_car(al_cdr(Items)))), Acc)));
            false -> xar_t15_compact_record_items(
                al_cdr(Items),
                Col,
                Sep,
                [xar_fmt_compact_node(al_car(Items), Col) | al_cons(Sep, Acc)]
            )
        end
    end.

%% Emit the generic Go `alNarrow[T]` helper for typed record field reads and optional pointer wrapping.
% local
% -spec xar_t15_go_prelude_narrow(map()) -> string().
xar_t15_go_prelude_narrow(Used) ->
    xar_cge_m_prelude(
        Used,
        ("alNarrow")("func alNarrow[T any](x any) T {\n", "\tvar zero T\n", "\tif x == nil { return zero }\n", "\tif v, ok := x.(T); ok { return v }\n", "\tswitch any(zero).(type) {\n", "\tcase int64:\n", "\t\tif n, ok := x.(int); ok { return any(int64(n)).(T) }\n", "\t\tif p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }\n", "\tcase *int64:\n", "\t\tswitch n := x.(type) {\n", "\t\tcase int64: return any(&n).(T)\n", "\t\tcase int: v := int64(n); return any(&v).(T)\n", "\t\t}\n", "\tcase *string:\n", "\t\tif s, ok := x.(string); ok { return any(&s).(T) }\n", "\tcase *bool:\n", "\t\tif b, ok := x.(bool); ok { return any(&b).(T) }\n", "\tcase *float64:\n", "\t\tif f, ok := x.(float64); ok { return any(&f).(T) }\n", "\t}\n", "\treturn x.(T)\n", "}\n"),
        ("alSliceHeadOpt")("func alSliceHeadOpt[T any](xs []T) *T {\n", "\tif len(xs) == 0 { return nil }\n", "\tv := xs[0]\n", "\treturn &v\n", "}\n")
    ).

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

