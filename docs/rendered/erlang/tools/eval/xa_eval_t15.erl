% [Alien pure view (erlang) | 228 fns, 0 structs | 1 effectful]
-module(alien_mod).
-export([xae_t15_kw_sym_p/1, xae_t15_record_head_p/1, xae_t15_record_form_p/1, xae_t15_assoc_form_p/1, xae_t15_chk_no_lead_space/1, xae_t15_chk_decl_type_name/2, xae_t15_impl_par_form_p/1, xae_t15_parse_where_tail/3, xae_t15_merge_unary_wcons/3, xae_t15_parse_record/1, xae_t15_validate_record/7, xae_t15_record_type_expr_p/3, xae_t15_alias_refs_record/4, xae_t15_expand_record_in/6, xae_t15_norm_record/3, xae_t15_rec_ok_p/3, xae_t15_rec_refine_preds/4, xae_t15_mod_add_trait_assocs/2, xae_t15_mod_rw_record/4, xae_t15_mod_rw_assoc_decl/4, xae_t15_mod_rw_assoc_bind/2, xae_t15_mod_rw_where_list/3, xae_t15_mp_trait_p/1, xae_t15_trec_tps/1, xae_t15_trec_assocs/1, xae_t15_trait_needs_mp_p/1, xae_t15_impl_needs_mp_p/2, xae_t15_prescan_assocs/2, xae_t15_lookup_assoc/2, xae_t15_assoc_proj_valid_p/5, xae_t15_assoc_proj_shape_p/4, xae_t15_eval_trait/2, xae_t15_tuple_key/1, xae_t15_eval_impl/2, xae_t15_disp_mp/7, xae_t15_validate_where_cons/4, xae_t15_chk_def_hdr_and_body/9, xae_t15_static_and_rewrite/2, xae_t15_ty_norm_str/1, xae_t15_infer_arg_tys/4, xae_t15_eval_assoc_proj/3, xae_t15_all_tps_bound_p/2]).

%% True when `s` is a keyword symbol name (`:foo`, length >= 2).
% -spec xae_t15_kw_sym_p(string()) -> boolean().
xae_t15_kw_sym_p(S) ->
    ((al_len(S) > 1) andalso (al_at(S, 0) =:= 58)).

%% True when `s` is a structural record type head (`record` or `!record`).
% -spec xae_t15_record_head_p(string()) -> boolean().
xae_t15_record_head_p(S) ->
    ((S =:= "record") orelse (S =:= "!record")).

%% True when `texpr` is a `(record ...)` or `(!record ...)` list form.
% -spec xae_t15_record_form_p(any()) -> boolean().
xae_t15_record_form_p(Texpr) ->
    case (is_list(Texpr) andalso Texpr =/= []) of
        true ->
            case is_atom(al_car(Texpr)) of
                true ->
                    case (not al_null(al_car(Texpr))) of
                        true ->
                            xae_t15_record_head_p(string:lowercase(al_str(al_car(Texpr))));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when `x` is a `(:type ...)` associated-type declaration or binding entry.
% -spec xae_t15_assoc_form_p(any()) -> boolean().
xae_t15_assoc_form_p(X) ->
    ((is_list(X) andalso X =/= []) andalso
        is_atom(al_car(X)) andalso
        (not al_null(al_car(X))) andalso
        (string:lowercase(al_str(al_car(X))) =:= ":type")).

%% Rejects a declared type, trait, or associated-type name whose raw spelling (or module base name) starts with a space.
% -spec xae_t15_chk_no_lead_space(string()) -> boolean().
xae_t15_chk_no_lead_space(Raw) ->
    Base = al_cdr(xae_split_mod_prefix(Raw)),
    case (((al_len(Raw) > 0) andalso (al_at(Raw, 0) =:= 32)) orelse
        ((al_len(Base) > 0) andalso (al_at(Base, 0) =:= 32))) of
        true -> xae_raise(("Type error: type name |" ++ Raw ++ "| is reserved: names may not start with a space"));
        false -> true
    end.

%% Validates a struct/data declared type name against leading spaces, keywords, and the reserved `record` builtin.
% -spec xae_t15_chk_decl_type_name(string(), string()) -> boolean().
xae_t15_chk_decl_type_name(Raw, Errpfx) ->
    _Sp = xae_t15_chk_no_lead_space(Raw),
    Low = string:lowercase(Raw),
    Base = al_cdr(xae_split_mod_prefix(Low)),
    case ((Base =:= "record") orelse (Base =:= "dyn") orelse al_truthy(xae_t15_kw_sym_p(Base))) of
        true -> xae_raise((Errpfx ++ ": invalid type name " ++ Raw));
        false -> true
    end.

%% Shared Section 2.2 parameterized-impl predicate: parameterized iff the second element is a proper list
%% whose head is a symbol whose base name is none of def/defun/def-/defun-local and is not a keyword.
% -spec xae_t15_impl_par_form_p(any()) -> boolean().
xae_t15_impl_par_form_p(Args) ->
    case (is_list(Args) andalso Args =/= []) of
        true ->
            case al_pairp(al_cdr(Args)) of
                true ->
                    case al_truthy(xae_proper_list_p(Args)) of
                        true ->
                            case al_truthy(xae_proper_list_p(al_car(Args))) of
                                true ->
                                    begin
                                        Y = al_car(al_cdr(Args)),
                                        case (is_list(Y) andalso Y =/= []) of
                                            true ->
                                                case al_truthy(xae_proper_list_p(Y)) of
                                                    true ->
                                                        case al_pairp(al_cdr(Y)) of
                                                            true ->
                                                                case is_atom(al_car(Y)) of
                                                                    true ->
                                                                        case (not al_null(al_car(Y))) of
                                                                            true ->
                                                                                begin
                                                                                    Bn = xae_base_name(string:lowercase(al_str(al_car(Y)))),
                                                                                    ((not al_truthy(xae_impl_def_head_p(al_sym(Bn)))) andalso (not al_truthy(xae_t15_kw_sym_p(Bn))))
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
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Parses one constraint inside a `:where` tail: `(Trait T1 ... Tn)` or `(= (Assoc T1 ... Tn) T)`.
% local
% -spec xae_t15_parse_where_one(any(), string()) -> any().
xae_t15_parse_where_one(C, Nstr) ->
    case (not ((is_list(C) andalso C =/= []) andalso
        al_truthy(xae_proper_list_p(C)) andalso
        is_atom(al_car(C)) andalso
        (not al_null(al_car(C))))) of
        true -> xae_raise(("Type error: malformed :where constraint " ++ xae_format_sexp(C) ++ " in " ++ Nstr));
        false ->
            Hd = string:lowercase(al_str(al_car(C))),
            N = xae_proper_list_len_loop(C, 0),
            case (Hd =:= "=") of
                true -> case ((N =:= 3) andalso
                    al_pairp(al_car(al_cdr(C))) andalso
                    al_truthy(xae_proper_list_p(al_car(al_cdr(C)))) andalso
                    is_atom(al_car(al_car(al_cdr(C)))) andalso
                    (not al_null(al_car(al_car(al_cdr(C))))) andalso
                    al_pairp(al_cdr(al_car(al_cdr(C))))) of
                    true ->
                        al_vec([
                            eq,
                            string:lowercase(al_str(al_car(al_car(al_cdr(C))))),
                            al_cdr(al_car(al_cdr(C))),
                            al_nth(2, C)
                        ]);
                    false -> xae_raise(("Type error: malformed equality constraint " ++ xae_format_sexp(C) ++ " in " ++ Nstr))
                end;
                false -> case ((N < 2) orelse al_truthy(xae_sym_bang_p(al_car(C))) orelse al_truthy(xae_t15_kw_sym_p(Hd))) of
                    true -> xae_raise(("Type error: malformed :where constraint " ++ xae_format_sexp(C) ++ " in " ++ Nstr));
                    false -> al_vec([trait, Hd, al_cdr(C)])
                end
            end
    end.

%% Parses a non-empty `:where` tail inside a generic function header.
% -spec xae_t15_parse_where_tail(any(), string(), any()) -> any().
xae_t15_parse_where_tail(Ps, Nstr, Seen) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> xae_raise("Type error: :where needs at least one constraint");
        false -> xae_t15_parse_where_loop(Ps, Nstr, nil)
    end.

%% Merges single-parameter `:where (Trait a)` constraints on header type variables into the shorthand constraint alist `cns`.
xae_t15_merge_unary_wcons(Wcons, Tpset, Cns) ->
    case (not (is_list(Wcons) andalso Wcons =/= [])) of
        true -> Cns;
        false ->
            W = al_car(Wcons),
            Tp = xae_t18b_unary_wcon_tp(W, Tpset),
            xae_t15_merge_unary_wcons(
                al_cdr(Wcons),
                Tpset,
                case (Tp =:= nil orelse Tp =:= []) of
                    true -> Cns;
                    false -> xae_t15_add_cns_trait(Tp, al_at(W, 1), Cns)
                end
            )
    end.

%% Adds trait `tr` to `tp`'s constraint list inside `cns`.
% local
% -spec xae_t15_add_cns_trait(string(), string(), any()) -> any().
xae_t15_add_cns_trait(Tp, Tr, Cns) ->
    case (not (is_list(Cns) andalso Cns =/= [])) of
        true -> [[Tp, Tr]];
        false -> case (al_car(al_car(Cns)) =:= Tp) of
            true -> case al_truthy(xae_eff_member_p(Tr, al_cdr(al_car(Cns)))) of
                true -> Cns;
                false -> al_cons([Tp | al_cons(Tr, al_cdr(al_car(Cns)))], al_cdr(Cns))
            end;
            false -> al_cons(al_car(Cns), xae_t15_add_cns_trait(Tp, Tr, al_cdr(Cns)))
        end
    end.

%% Accumulates parsed `:where` constraints in declaration order.
% local
% -spec xae_t15_parse_where_loop(any(), string(), any()) -> any().
xae_t15_parse_where_loop(Ps, Nstr, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_t15_parse_where_loop(al_cdr(Ps), Nstr, al_cons(xae_t15_parse_where_one(al_car(Ps), Nstr), Acc))
    end.

%% Lexicographic byte comparison `a < b` on strings.
% local
% -spec xae_t15_str_lt_loop(string(), string(), integer(), integer(), integer()) -> boolean().
xae_t15_str_lt_loop(A, B, I, Na, Nb) ->
    case (I >= Na) of
        true -> (I < Nb);
        false -> case (I >= Nb) of
            true -> nil;
            false -> case (al_at(A, I) =:= al_at(B, I)) of
                true -> xae_t15_str_lt_loop(A, B, al_wrap((I + 1)), Na, Nb);
                false -> (al_at(A, I) < al_at(B, I))
            end
        end
    end.

%% True when string `a` sorts lexicographically before string `b`.
% local
% -spec xae_t15_str_lt_p(string(), string()) -> boolean().
xae_t15_str_lt_p(A, B) ->
    xae_t15_str_lt_loop(A, B, 0, al_len(A), al_len(B)).

%% Inserts one parsed field `#(key opt-p ftype)` into an ascending-by-key sorted list.
% local
xae_t15_insert_field(Fld, Sorted) ->
    case (Sorted =:= nil orelse Sorted =:= []) of
        true -> [Fld];
        false -> case al_truthy(xae_t15_str_lt_p(al_at(Fld, 0), al_at(al_car(Sorted), 0))) of
            true -> al_cons(Fld, Sorted);
            false -> al_cons(al_car(Sorted), xae_t15_insert_field(Fld, al_cdr(Sorted)))
        end
    end.

%% Parses one field spec `(:key T)` or `(:key :opt T)` into `#(key-str opt-p ftype)`.
% local
xae_t15_parse_rec_field(F) ->
    N = case (is_list(F) andalso F =/= []) of
        true -> xae_proper_list_len_loop(F, 0);
        false -> -1
    end,
    case ((N =:= 2) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F)))) of
        true -> Ks = string:lowercase(al_str(al_car(F))),
        case (not al_truthy(xae_t15_kw_sym_p(Ks))) of
            true -> xae_raise(("Type error: record key must be a keyword symbol, got " ++ al_str(al_car(F))));
            false -> al_vec([Ks, nil, al_car(al_cdr(F))])
        end;
        false -> case ((N =:= 3) andalso
            is_atom(al_car(F)) andalso
            (not al_null(al_car(F))) andalso
            is_atom(al_car(al_cdr(F))) andalso
            (not al_null(al_car(al_cdr(F)))) andalso
            (string:lowercase(al_str(al_car(al_cdr(F)))) =:= ":opt")) of
            true -> Ks_1 = string:lowercase(al_str(al_car(F))),
            case (not al_truthy(xae_t15_kw_sym_p(Ks_1))) of
                true -> xae_raise(("Type error: record key must be a keyword symbol, got " ++ al_str(al_car(F))));
                false -> al_vec([Ks_1, true, al_nth(2, F)])
            end;
            false -> xae_raise(("Type error: malformed record field " ++ xae_format_sexp(F) ++ ", expected (:key T) or (:key :opt T)"))
        end
    end.

%% Walks record arguments after `record`/`!record`, collecting sorted fields, openness, and optional row variable.
% local
xae_t15_parse_rec_args(Args, Seen, Sorted) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> {values, true, Sorted, nil};
        false -> case (not (is_list(Args) andalso Args =/= [])) of
            true -> xae_raise(("Type error: malformed record type tail " ++ xae_format_sexp(Args)));
            false -> A = al_car(Args),
            Rest = al_cdr(Args),
            case (is_atom(A) andalso
                (not (A =:= nil orelse A =:= [])) andalso
                (string:lowercase(al_str(A)) =:= "&open")) of
                true -> case (Rest =:= nil orelse Rest =:= []) of
                    true -> {values, nil, Sorted, nil};
                    false -> case ((is_list(Rest) andalso Rest =/= []) andalso
                        al_null(al_cdr(Rest)) andalso
                        is_atom(al_car(Rest)) andalso
                        (not al_null(al_car(Rest)))) of
                        true -> {values, nil, Sorted, string:lowercase(al_str(al_car(Rest)))};
                        false -> xae_raise("Type error: &open must end a record type")
                    end
                end;
                false -> case (is_list(A) andalso A =/= []) of
                    true -> Fld = xae_t15_parse_rec_field(A),
                    Ks = al_at(Fld, 0),
                    case maps:is_key(Ks, Seen) of
                        true -> xae_raise(("Type error: duplicate record key " ++ Ks));
                        false -> xae_t15_parse_rec_args(Rest, al_put(Seen, Ks, true), xae_t15_insert_field(Fld, Sorted))
                    end;
                    false -> xae_raise(("Type error: malformed record field " ++ xae_format_sexp(A) ++ ", expected (:key T) or (:key :opt T)"))
                end
            end
        end
    end.

%% Parses a `(record ...)` or `(!record ...)` form into `#(closed fields rowvar is-bang)`.
xae_t15_parse_record(Texpr) ->
    Hd = al_car(Texpr),
    Isb = xae_sym_bang_p(Hd),
    {values, Closed, Fields, Rvar} = xae_t15_parse_rec_args(al_cdr(Texpr), #{}, nil),
    al_vec([Closed, Fields, Rvar, Isb]).

%% Checks record nesting depth (including through expanded aliases) against the 16-level cap.
% local
% -spec xae_t15_chk_rec_depth(any(), any(), any(), integer()) -> boolean().
xae_t15_chk_rec_depth(Texpr, Smap, Tpset, Depth) ->
    case (Depth > 16) of
        true -> xae_raise("Type error: record type nests deeper than 16 levels");
        false ->
            Et = xae_expand_type(Texpr, Smap, Tpset, #{}, #{}),
            case al_truthy(xae_t15_record_form_p(Et)) of
                true -> case (Depth >= 16) of
                    true -> xae_raise("Type error: record type nests deeper than 16 levels");
                    false ->
                        Rec = xae_t15_parse_record(Et),
                        xae_t15_chk_rec_fields_depth(al_at(Rec, 1), Smap, Tpset, al_wrap((Depth + 1)))
                end;
                false -> case al_truthy(xae_t12_refine_p(Et, Smap, Tpset)) of
                    true -> xae_t15_chk_rec_depth(al_car(Et), Smap, Tpset, Depth);
                    false -> case al_truthy(xae_t12_quote_type_p(Et)) of
                        true -> true;
                        false -> case ((is_list(Et) andalso Et =/= []) andalso
                            al_truthy(xae_proper_list_p(Et)) andalso
                            is_atom(al_car(Et)) andalso
                            (not al_null(al_car(Et))) andalso
                            al_truthy(begin
                                Hs = string:lowercase(al_str(al_car(Et))),
                                ((Hs =:= "fn") orelse (Hs =:= "function"))
                            end)) of
                            true -> case (al_pairp(al_cdr(Et)) andalso al_pairp(al_cdr(al_cdr(Et)))) of
                                true ->
                                    case (al_pairp(al_car(al_cdr(Et))) andalso al_truthy(xae_proper_list_p(al_car(al_cdr(Et))))) of
                                        true -> xae_t15_chk_list_depth(al_car(al_cdr(Et)), Smap, Tpset, Depth);
                                        false -> true
                                    end,
                                    xae_t15_chk_rec_depth(al_nth(2, Et), Smap, Tpset, Depth);
                                false -> true
                            end;
                            false -> case ((is_list(Et) andalso Et =/= []) andalso al_truthy(xae_proper_list_p(Et))) of
                                true -> xae_t15_chk_list_depth(al_cdr(Et), Smap, Tpset, Depth);
                                false -> true
                            end
                        end
                    end
                end
            end
    end.

%% Checks nesting depth across all parsed field types of a record.
% local
% -spec xae_t15_chk_rec_fields_depth(any(), any(), any(), integer()) -> boolean().
xae_t15_chk_rec_fields_depth(Fields, Smap, Tpset, Depth) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> true;
        false ->
            xae_t15_chk_rec_depth(al_at(al_car(Fields), 2), Smap, Tpset, Depth),
            xae_t15_chk_rec_fields_depth(al_cdr(Fields), Smap, Tpset, Depth)
    end.

%% Checks nesting depth across elements of a compound non-record type expression.
% local
% -spec xae_t15_chk_list_depth(any(), any(), any(), integer()) -> boolean().
xae_t15_chk_list_depth(Xs, Smap, Tpset, Depth) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            xae_t15_chk_rec_depth(al_car(Xs), Smap, Tpset, Depth),
            xae_t15_chk_list_depth(al_cdr(Xs), Smap, Tpset, Depth)
    end.

%% Validates every field type inside a parsed record field list.
% local
% -spec xae_t15_validate_rec_fields(any(), any(), any(), any(), integer()) -> boolean().
xae_t15_validate_rec_fields(Fields, Smap, Tpset, Effset, Depth) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> true;
        false ->
            Ft = al_at(al_car(Fields), 2),
            xae_t21_chk_rec_field_no_lin(Ft),
            xae_validate_type_expr(Ft, Smap, Tpset, Effset, true, nil),
            xae_t15_chk_rec_depth(Ft, Smap, Tpset, al_wrap((Depth + 1))),
            xae_t15_validate_rec_fields(al_cdr(Fields), Smap, Tpset, Effset, Depth)
    end.

%% Validates `(record ...)` and `(!record ...)` syntax, uniqueness placement, row variable scope, field types, and depth.
% -spec xae_t15_validate_record(any(), any(), any(), any(), any(), any(), integer()) -> boolean().
xae_t15_validate_record(Texpr, Smap, Tpset, Effset, Intarg, Isb, Depth) ->
    case (al_truthy(Isb) andalso al_truthy(Intarg)) of
        true -> xae_raise("Type error: uniqueness annotation ! is only allowed at top level");
        false ->
            Rec = xae_t15_parse_record(Texpr),
            Fields = al_at(Rec, 1),
            Rvar = al_at(Rec, 2),
            case ((not (Rvar =:= nil orelse Rvar =:= [])) andalso (not al_truthy(xae_lr_tp_p(Tpset, Rvar)))) of
                true -> xae_raise(("Type error: row variable " ++ Rvar ++ " is not declared in the header"));
                false -> xae_t15_validate_rec_fields(Fields, Smap, Tpset, Effset, Depth)
            end
    end.

%% Shape predicate for `xae-type-expr-p` recognizing `(record ...)` and `(!record ...)` without raising.
% -spec xae_t15_record_type_expr_p(any(), any(), any()) -> boolean().
xae_t15_record_type_expr_p(Expr, Smap, Tpset) ->
    xae_t15_rec_args_shape_p(al_cdr(Expr)).

%% Checks whether record argument items have the syntactic shape of field specs plus optional trailing `&open [r]`.
% local
% -spec xae_t15_rec_args_shape_p(any()) -> boolean().
xae_t15_rec_args_shape_p(Args) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false -> case (is_atom(al_car(Args)) andalso
            (not al_null(al_car(Args))) andalso
            (string:lowercase(al_str(al_car(Args))) =:= "&open")) of
            true -> (al_null(al_cdr(Args)) orelse
                (al_null(al_cdr(al_cdr(Args))) andalso
                    is_atom(al_car(al_cdr(Args))) andalso
                    (not al_null(al_car(al_cdr(Args))))));
            false -> case (al_pairp(al_car(Args)) andalso
                al_truthy(xae_proper_list_p(al_car(Args))) andalso
                is_atom(al_car(al_car(Args))) andalso
                (not al_null(al_car(al_car(Args)))) andalso
                al_truthy(xae_t15_kw_sym_p(string:lowercase(al_str(al_car(al_car(Args))))))) of
                true -> N = xae_proper_list_len_loop(al_car(Args), 0),
                case ((N =:= 2) orelse
                    ((N =:= 3) andalso
                        is_atom(al_car(al_cdr(al_car(Args)))) andalso
                        (string:lowercase(al_str(al_car(al_cdr(al_car(Args))))) =:= ":opt"))) of
                    true ->
                        xae_t15_rec_args_shape_p(al_cdr(Args));
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Collects alias references inside a `(record ...)` / `(!record ...)` type expression for cycle checks.
xae_t15_alias_refs_record(Texpr, Tpset, Smap, Acc) ->
    xae_t15_alias_refs_rec_args(al_cdr(Texpr), Tpset, Smap, Acc).

%% Walks record field specs collecting alias names from field value types.
% local
xae_t15_alias_refs_rec_args(Args, Tpset, Smap, Acc) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> Acc;
        false ->
            A = al_car(Args),
            case ((is_list(A) andalso A =/= []) andalso al_truthy(xae_proper_list_p(A))) of
                true ->
                    N = xae_proper_list_len_loop(A, 0),
                    case (N =:= 2) of
                        true -> xae_t15_alias_refs_rec_args(
                            al_cdr(Args),
                            Tpset,
                            Smap,
                            xae_alias_refs_loop(al_car(al_cdr(A)), Tpset, Smap, Acc)
                        );
                        false -> case (N =:= 3) of
                            true -> xae_t15_alias_refs_rec_args(
                                al_cdr(Args),
                                Tpset,
                                Smap,
                                xae_alias_refs_loop(al_nth(2, A), Tpset, Smap, Acc)
                            );
                            false -> xae_t15_alias_refs_rec_args(al_cdr(Args), Tpset, Smap, Acc)
                        end
                    end;
                false -> xae_t15_alias_refs_rec_args(al_cdr(Args), Tpset, Smap, Acc)
            end
    end.

%% Expands type aliases inside the field types of `(record ...)` / `(!record ...)` while keeping keys and `&open` intact.
xae_t15_expand_record_in(Texpr, Smap, Tpset, Submap, Visiting, Budget) ->
    {values, Eargs, Asz, B1} = xae_t15_expand_rec_args(al_cdr(Texpr), Smap, Tpset, Submap, Visiting, Budget, nil, 0),
    {values, al_cons(al_car(Texpr), Eargs), al_wrap((1 + Asz)), B1}.

%% Expands field types across the argument list of a record type expression.
% local
xae_t15_expand_rec_args(Args, Smap, Tpset, Submap, Visiting, Budget, Acc, Sz) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> {values, lists:reverse(Acc), Sz, Budget};
        false ->
            A = al_car(Args),
            case ((is_list(A) andalso A =/= []) andalso
                al_truthy(xae_proper_list_p(A)) andalso
                is_atom(al_car(A)) andalso
                (not al_null(al_car(A))) andalso
                al_truthy(xae_t15_kw_sym_p(string:lowercase(al_str(al_car(A)))))) of
                true ->
                    N = xae_proper_list_len_loop(A, 0),
                    case (N =:= 2) of
                        true -> {values, Et, Esz, B1} = xae_expand_type_in(al_car(al_cdr(A)), Smap, Tpset, Submap, Visiting, Budget),
                        xae_t15_expand_rec_args(
                            al_cdr(Args),
                            Smap,
                            Tpset,
                            Submap,
                            Visiting,
                            B1,
                            al_cons([al_car(A), Et], Acc),
                            al_wrap((Sz + al_wrap((1 + Esz))))
                        );
                        false -> case ((N =:= 3) andalso
                            is_atom(al_car(al_cdr(A))) andalso
                            (string:lowercase(al_str(al_car(al_cdr(A)))) =:= ":opt")) of
                            true -> {values, Et_1, Esz_1, B1_1} = xae_expand_type_in(al_nth(2, A), Smap, Tpset, Submap, Visiting, Budget),
                            xae_t15_expand_rec_args(
                                al_cdr(Args),
                                Smap,
                                Tpset,
                                Submap,
                                Visiting,
                                B1_1,
                                al_cons([al_car(A), al_car(al_cdr(A)), Et_1], Acc),
                                al_wrap((Sz + al_wrap((2 + Esz_1))))
                            );
                            false -> xae_t15_expand_rec_args(
                                al_cdr(Args),
                                Smap,
                                Tpset,
                                Submap,
                                Visiting,
                                Budget,
                                al_cons(A, Acc),
                                al_wrap((Sz + 1))
                            )
                        end
                    end;
                false ->
                    xae_t15_expand_rec_args(
                        al_cdr(Args),
                        Smap,
                        Tpset,
                        Submap,
                        Visiting,
                        Budget,
                        al_cons(A, Acc),
                        al_wrap((Sz + 1))
                    )
            end
    end.

%% Converts a normalized field descriptor into a canonical printable type token for `"rec:..."` encoding.
% local
xae_t15_pt_to_sexp(Pt) ->
    case (Pt =:= 0) of
        true -> any;
        false -> case (Pt =:= 1) of
            true -> i64;
            false -> case al_truthy(xae_or_pt_p(Pt)) of
                true -> al_cons('or', xae_t15_pts_to_sexp(al_cdr(Pt), nil));
                false -> case al_truthy(xae_opt_pt_p(Pt)) of
                    true -> ['?', xae_t15_pt_to_sexp(al_cdr(Pt))];
                    false -> case (is_list(Pt) andalso Pt =/= []) of
                        true -> [struct, al_car(Pt)];
                        false -> case al_truthy(xae_str_pfx_p(Pt, "rec:")) of
                            true -> al_car(parse_lisp(al_sub(Pt, 4, al_len(Pt))));
                            false -> case al_truthy(xae_str_pfx_p(Pt, "sym:")) of
                                true -> [quote, al_sym(al_sub(Pt, 4, al_len(Pt)))];
                                false -> case al_truthy(xae_str_pfx_p(Pt, "tup:")) of
                                    true -> al_cons(tuple, xae_t15_repeat_any(xae_parse_uint_loop(Pt, 4, al_len(Pt), 0), nil));
                                    false -> case al_truthy(xae_str_pfx_p(Pt, "vecn:")) of
                                        true -> [vec, any, xae_parse_uint_loop(Pt, 5, al_len(Pt), 0)];
                                        false -> case al_truthy(xae_str_pfx_p(Pt, "f64vn:")) of
                                            true -> ['f64-vec', xae_parse_uint_loop(Pt, 6, al_len(Pt), 0)];
                                            false -> case al_truthy(xae_str_pfx_p(Pt, "i64vn:")) of
                                                true -> ['i64-vec', xae_parse_uint_loop(Pt, 6, al_len(Pt), 0)];
                                                false -> case al_truthy(xae_str_pfx_p(Pt, "f32vn:")) of
                                                    true -> ['f32-vec', xae_parse_uint_loop(Pt, 6, al_len(Pt), 0)];
                                                    false -> case al_truthy(xae_str_pfx_p(Pt, "i32vn:")) of
                                                        true -> ['i32-vec', xae_parse_uint_loop(Pt, 6, al_len(Pt), 0)];
                                                        false -> case al_truthy(xae_str_pfx_p(Pt, "u8vn:")) of
                                                            true -> ['u8-vec', xae_parse_uint_loop(Pt, 5, al_len(Pt), 0)];
                                                            false -> case al_truthy(xae_t12_lenvar_pt_p(Pt)) of
                                                                true -> xae_t21_lenvar_to_sexp(Pt);
                                                                false -> case al_truthy(xae_str_pfx_p(Pt, "opt:")) of
                                                                    true -> Inn = xae_opt_inner_pt(Pt),
                                                                    ['?', xae_t15_pt_to_sexp(Inn)];
                                                                    false -> case is_list(Pt) of
                                                                        true -> al_sym(Pt);
                                                                        false -> any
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

%% Builds a list of `n` `'any` symbols for canonical `(tuple any ...)` field guard reconstruction.
% local
% -spec xae_t15_repeat_any(integer(), any()) -> any().
xae_t15_repeat_any(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xae_t15_repeat_any(al_wrap((N - 1)), al_cons(any, Acc))
    end.

%% Maps `xae-t15-pt-to-sexp` over a list of union member descriptors.
% local
xae_t15_pts_to_sexp(Pts, Acc) ->
    case (Pts =:= nil orelse Pts =:= []) of
        true -> lists:reverse(Acc);
        false -> xae_t15_pts_to_sexp(al_cdr(Pts), al_cons(xae_t15_pt_to_sexp(al_car(Pts)), Acc))
    end.

%% Builds canonical sorted field sexps from parsed record fields for `"rec:<canon>"` runtime guard descriptors.
% local
xae_t15_norm_rec_fields(Fields, Tpset, Smap, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fields),
            Ksym = al_sym(al_at(F, 0)),
            Optp = al_at(F, 1),
            Fpt = xae_norm_type(al_at(F, 2), Tpset, Smap),
            Fsexp = xae_t15_pt_to_sexp(Fpt),
            Entry = case al_truthy(Optp) of
                true -> [Ksym, ':opt', Fsexp];
                false -> [Ksym, Fsexp]
            end,
            xae_t15_norm_rec_fields(al_cdr(Fields), Tpset, Smap, al_cons(Entry, Acc))
    end.

%% Normalizes `(record ...)` / `(!record ...)` to its canonical runtime guard descriptor `"rec:(record ...)"`.
% -spec xae_t15_norm_record(any(), any(), any()) -> string().
xae_t15_norm_record(Typ, Tpset, Smap) ->
    Rec = xae_t15_parse_record(Typ),
    Closed = al_at(Rec, 0),
    Fsexps = xae_t15_norm_rec_fields(al_at(Rec, 1), Tpset, Smap, nil),
    Body = case al_truthy(Closed) of
        true -> Fsexps;
        false -> (Fsexps ++ ['&open'])
    end,
    ("rec:" ++ xae_format_sexp(al_cons(record, Body))).

%% Checks all fields of a canonical record guard against map value `v`, counting required and present optional keys.
% local
% -spec xae_t15_rec_fields_ok_p(any(), any(), any(), integer(), integer()) -> any().
xae_t15_rec_fields_ok_p(Fields, V, Smap, Nreq, Nopt) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> {values, true, Nreq, Nopt};
        false ->
            F = al_car(Fields),
            Ksym = al_sym(al_at(F, 0)),
            Optp = al_at(F, 1),
            Fpt = xae_norm_type(al_at(F, 2), #{}, Smap),
            Present = maps:is_key(Ksym, V),
            case ((not al_truthy(Optp)) andalso (not al_truthy(Present))) of
                true -> {values, nil, 0, 0};
                false -> case (not al_truthy(Present)) of
                    true -> xae_t15_rec_fields_ok_p(al_cdr(Fields), V, Smap, Nreq, Nopt);
                    false -> case (not al_truthy(xae_type_ok_p(Fpt, maps:get(Ksym, V, nil), Smap))) of
                        true -> {values, nil, 0, 0};
                        false -> case al_truthy(Optp) of
                            true -> xae_t15_rec_fields_ok_p(al_cdr(Fields), V, Smap, Nreq, al_wrap((Nopt + 1)));
                            false -> xae_t15_rec_fields_ok_p(al_cdr(Fields), V, Smap, al_wrap((Nreq + 1)), Nopt)
                        end
                    end
                end
            end
    end.

%% Evaluates a `"rec:(record ...)"` runtime guard against `v`: checks `mapp`, required keys, present optional keys,
%% and exact key count for closed records (handling both host maps and wrapped nan-maps).
% -spec xae_t15_rec_ok_p(string(), any(), any()) -> boolean().
xae_t15_rec_ok_p(Pt, V, Smap) ->
    case (not al_truthy(xae_mapp(V))) of
        true -> nil;
        false ->
            Parsed = parse_lisp(al_sub(Pt, 4, al_len(Pt))),
            Rec = case ((is_list(Parsed) andalso Parsed =/= []) andalso
                al_truthy(xae_t15_record_form_p(al_car(Parsed)))) of
                true -> xae_t15_parse_record(al_car(Parsed));
                false -> nil
            end,
            case (Rec =:= nil orelse Rec =:= []) of
                true -> nil;
                false ->
                    Bv = case al_truthy(xae_nan_map_p(V)) of
                        true -> xae_nan_map_base(V);
                        false -> V
                    end,
                    {values, Ok, Nreq, Nopt} = xae_t15_rec_fields_ok_p(al_at(Rec, 1), Bv, Smap, 0, 0),
                    case al_truthy(Ok) of
                        true ->
                            ((not al_truthy(al_at(Rec, 0))) orelse (xae_map_len_val(V) =:= al_wrap((Nreq + Nopt))));
                        false -> nil
                    end
            end
    end.

%% Collects refinement predicates for every required and optional field of a record type bound to expression `to`.
% local
xae_t15_rec_field_preds(Fields, Smap, Tpset, To, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fields),
            Ksym = al_sym(al_at(F, 0)),
            Optp = al_at(F, 1),
            Ft = al_at(F, 2),
            GetE = ['map-get', To, [quote, Ksym]],
            Fps = xae_t12_preds_for(Ft, Smap, Tpset, GetE),
            case (Fps =:= nil orelse Fps =:= []) of
                true -> xae_t15_rec_field_preds(al_cdr(Fields), Smap, Tpset, To, Acc);
                false -> case al_truthy(Optp) of
                    true -> Guarded = ['or', ['not', ['map-has', To, [quote, Ksym]]], xae_t12_conj(Fps)],
                    xae_t15_rec_field_preds(al_cdr(Fields), Smap, Tpset, To, al_cons(Guarded, Acc));
                    false -> xae_t15_rec_field_preds(al_cdr(Fields), Smap, Tpset, To, xae_rev_append(Fps, Acc))
                end
            end
    end.

%% True when `texpr` can expand to a record type without raising on an under-applied generic alias.
% local
% -spec xae_t15_maybe_rec_p(any(), any(), any()) -> boolean().
xae_t15_maybe_rec_p(Texpr, Smap, Tpset) ->
    case al_truthy(xae_t15_record_form_p(Texpr)) of
        true -> true;
        false -> case (is_atom(Texpr) andalso (not (Texpr =:= nil orelse Texpr =:= []))) of
            true -> Low = string:lowercase(al_str(Texpr)),
            Arec = case maps:is_key(Low, Tpset) of
                true -> nil;
                false -> xae_lookup_alias(Low, Smap)
            end,
            ((not (Arec =:= nil orelse Arec =:= [])) andalso al_null(al_at(Arec, 0)));
            false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso
                is_atom(al_car(Texpr)) andalso
                (not al_null(al_car(Texpr))) andalso
                al_truthy(xae_proper_list_p(Texpr))) of
                true -> Low_1 = string:lowercase(al_str(al_car(Texpr))),
                Arec_1 = xae_lookup_alias(Low_1, Smap),
                ((not (Arec_1 =:= nil orelse Arec_1 =:= [])) andalso
                    (xae_proper_list_len_loop(al_at(Arec_1, 0), 0) =:= xae_proper_list_len_loop(al_cdr(Texpr), 0)));
                false -> nil
            end
        end
    end.

%% Extracts `--check-contracts` refinement predicates from a record type (including plain and nullable record aliases).
xae_t15_rec_refine_preds(Texpr, Smap, Tpset, To) ->
    case (not al_truthy(xae_t15_maybe_rec_p(Texpr, Smap, Tpset))) of
        true -> nil;
        false ->
            Et = xae_expand_type(Texpr, Smap, Tpset, #{}, #{}),
            case al_truthy(xae_t15_record_form_p(Et)) of
                true -> Rec = xae_t15_parse_record(Et),
                xae_t15_rec_field_preds(al_at(Rec, 1), Smap, Tpset, To, nil);
                false -> case (al_truthy(xae_t12_opt_type_p(Et)) andalso
                    al_truthy(xae_t15_record_form_p(xae_t12_unwrap_opt(Et)))) of
                    true -> Rec_1 = xae_t15_parse_record(xae_t12_unwrap_opt(Et)),
                    Fps = xae_t15_rec_field_preds(al_at(Rec_1, 1), Smap, Tpset, To, nil),
                    case (Fps =:= nil orelse Fps =:= []) of
                        true -> nil;
                        false -> [['if', [null, To], true, xae_t12_conj(Fps)]]
                    end;
                    false -> nil
                end
            end
    end.

%% Registers a module trait's associated type names in `typmap` (with the trait's arity) so module type rewriting
%% qualifies both bare `Elem` and `(Elem c)` projections to `m/Elem` inside and outside the module.
xae_t15_mod_add_trait_assocs(F, Typmap) ->
    Hdr = case al_pairp(al_cdr(F)) of
        true -> al_car(al_cdr(F));
        false -> nil
    end,
    Ar = case ((is_list(Hdr) andalso Hdr =/= []) andalso al_truthy(xae_proper_list_p(Hdr))) of
        true -> xae_t18b_hdr_tp_count(al_cdr(Hdr));
        false -> 1
    end,
    Items = case al_pairp(al_cdr(F)) of
        true -> xae_trait_body_items(al_cdr(al_cdr(F)));
        false -> nil
    end,
    xae_t15_mod_add_assocs_loop(Items, Ar, Typmap).

%% Spine loop registering each `(:type Name ...)` entry into `typmap`.
% local
% -spec xae_t15_mod_add_assocs_loop(any(), integer(), any()) -> any().
xae_t15_mod_add_assocs_loop(Items, Ar, Typmap) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> Typmap;
        false ->
            It = al_car(Items),
            case (al_truthy(xae_t15_assoc_form_p(It)) andalso
                al_pairp(al_cdr(It)) andalso
                is_atom(al_car(al_cdr(It))) andalso
                (not al_null(al_car(al_cdr(It))))) of
                true ->
                    xae_t15_mod_add_assocs_loop(
                        al_cdr(Items),
                        Ar,
                        al_put(Typmap, string:lowercase(al_str(al_car(al_cdr(It)))), Ar)
                    );
                false -> xae_t15_mod_add_assocs_loop(al_cdr(Items), Ar, Typmap)
            end
    end.

%% Rewrites field types inside `(record ...)` / `(!record ...)` during module flattening, each through
%% `xae-mod-rw-type-lex` under the lexical scope `lex` the record's own check sees (a parameter `lim` stays the local).
xae_t15_mod_rw_record(Texpr, Tpset, Env, Lex) ->
    al_cons(al_car(Texpr), xae_t15_mod_rw_rec_args(al_cdr(Texpr), Tpset, Env, Lex, nil)).

%% Rewrites each record field entry while leaving keyword names, `:opt`, `&open`, and row variables unqualified.
% local
xae_t15_mod_rw_rec_args(Args, Tpset, Env, Lex, Acc) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Args),
            case ((is_list(A) andalso A =/= []) andalso al_truthy(xae_proper_list_p(A))) of
                true ->
                    N = xae_proper_list_len_loop(A, 0),
                    case (N =:= 2) of
                        true -> xae_t15_mod_rw_rec_args(
                            al_cdr(Args),
                            Tpset,
                            Env,
                            Lex,
                            al_cons([al_car(A), xae_mod_rw_type_lex(al_car(al_cdr(A)), Tpset, Env, Lex)], Acc)
                        );
                        false -> case ((N =:= 3) andalso
                            is_atom(al_car(al_cdr(A))) andalso
                            (string:lowercase(al_str(al_car(al_cdr(A)))) =:= ":opt")) of
                            true -> xae_t15_mod_rw_rec_args(
                                al_cdr(Args),
                                Tpset,
                                Env,
                                Lex,
                                al_cons([al_car(A), al_car(al_cdr(A)), xae_mod_rw_type_lex(al_nth(2, A), Tpset, Env, Lex)], Acc)
                            );
                            false -> xae_t15_mod_rw_rec_args(al_cdr(Args), Tpset, Env, Lex, al_cons(A, Acc))
                        end
                    end;
                false -> xae_t15_mod_rw_rec_args(al_cdr(Args), Tpset, Env, Lex, al_cons(A, Acc))
            end
    end.

%% Rewrites a trait associated-type declaration `(:type Name Bound ...)` in module scope.
% -spec xae_t15_mod_rw_assoc_decl(any(), any(), any(), string()) -> any().
xae_t15_mod_rw_assoc_decl(M, Curmod, Env, Tdisp) ->
    case (not (al_truthy(xae_proper_list_p(M)) andalso
        al_pairp(al_cdr(M)) andalso
        is_atom(al_car(al_cdr(M))) andalso
        (not al_null(al_car(al_cdr(M)))))) of
        true -> M;
        false ->
            Nm = xae_mod_qualify_trait_binder(al_car(al_cdr(M)), Curmod, Tdisp),
            Bnds = xae_mod_rw_hdr_tnames(al_cdr(al_cdr(M)), Env, nil),
            [al_car(M) | al_cons(Nm, Bnds)]
    end.

%% Rewrites an impl associated-type binding `(:type Name T)` in module scope.
xae_t15_mod_rw_assoc_bind(D, Env) ->
    case (not (al_truthy(xae_proper_list_p(D)) andalso
        (xae_proper_list_len_loop(D, 0) =:= 3) andalso
        is_atom(al_car(al_cdr(D))) andalso
        (not al_null(al_car(al_cdr(D)))))) of
        true -> D;
        false ->
            Nm = xae_mod_rw_sym(al_car(al_cdr(D)), #{}, nil, Env),
            Ty = xae_mod_rw_type(al_nth(2, D), xae_mod_env_tpset(Env), Env),
            [al_car(D), Nm, Ty]
    end.

%% Rewrites constraints after `:where` in a generic `def` header during module flattening.
xae_t15_mod_rw_where_list(Cs, Env, Acc) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Cs),
            xae_t15_mod_rw_where_list(
                al_cdr(Cs),
                Env,
                al_cons(case ((is_list(C) andalso C =/= []) andalso
                    al_truthy(xae_proper_list_p(C)) andalso
                    is_atom(al_car(C)) andalso
                    (not al_null(al_car(C)))) of
                    true ->
                        H = string:lowercase(al_str(al_car(C))),
                        case ((H =:= "=") andalso
                            (xae_proper_list_len_loop(C, 0) =:= 3) andalso
                            al_pairp(al_car(al_cdr(C))) andalso
                            is_atom(al_car(al_car(al_cdr(C))))) of
                            true ->
                                [
                                    al_car(C),
                                    al_cons(xae_mod_rw_sym(al_car(al_car(al_cdr(C))), #{}, nil, Env), xae_mod_rw_type_list(al_cdr(al_car(al_cdr(C))), xae_mod_env_tpset(Env), Env, nil)),
                                    xae_mod_rw_type(al_nth(2, C), xae_mod_env_tpset(Env), Env)
                                ];
                            false -> al_cons(xae_mod_rw_sym(al_car(C), #{}, nil, Env), xae_mod_rw_type_list(al_cdr(C), xae_mod_env_tpset(Env), Env, nil))
                        end;
                    false -> C
                end, Acc)
            )
    end.

%% True when a trait record has >= 2 type parameters (multi-parameter trait).
% -spec xae_t15_mp_trait_p(any()) -> boolean().
xae_t15_mp_trait_p(Trec) ->
    ((al_len(Trec) >= 5) andalso al_pairp(al_at(Trec, 4)) andalso al_pairp(al_cdr(al_at(Trec, 4)))).

%% Returns the full type parameter list of a trait record (compatible with Wave-T11 4-slot records).
xae_t15_trec_tps(Trec) ->
    case (al_len(Trec) >= 5) of
        true -> al_at(Trec, 4);
        false -> [al_at(Trec, 1)]
    end.

%% Returns the associated type declarations list of a trait record, or nil.
xae_t15_trec_assocs(Trec) ->
    case (al_len(Trec) >= 6) of
        true -> al_at(Trec, 5);
        false -> nil
    end.

%% Returns true when a trait body list contains any `(:type ...)` entry.
% local
% -spec xae_t15_has_assoc_entry_p(any()) -> boolean().
xae_t15_has_assoc_entry_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xae_t15_assoc_form_p(al_car(Xs))) of
            true -> true;
            false -> xae_t15_has_assoc_entry_p(al_cdr(Xs))
        end
    end.

%% True when a `(trait ...)` declaration uses Wave-T15 features (N >= 2 params, `(:type ...)`, or N-ary supertraits).
% -spec xae_t15_trait_needs_mp_p(any()) -> boolean().
xae_t15_trait_needs_mp_p(Args) ->
    Hdr = case (is_list(Args) andalso Args =/= []) of
        true -> al_car(Args);
        false -> nil
    end,
    Body = case (is_list(Args) andalso Args =/= []) of
        true -> al_cdr(Args);
        false -> nil
    end,
    HasSup = case (is_list(Body) andalso Body =/= []) of
        true ->
            case al_truthy(xae_super_kw_p(al_car(Body))) of true -> al_pairp(al_cdr(Body)); false -> nil end;
        false -> nil
    end,
    Items = case al_truthy(HasSup) of
        true -> al_cdr(al_cdr(Body));
        false -> Body
    end,
    case case (is_list(Hdr) andalso Hdr =/= []) of
        true ->
            case al_truthy(xae_proper_list_p(Hdr)) of
                true ->
                    (xae_proper_list_len_loop(Hdr, 0) >= 3);
                false -> nil
            end;
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xae_t15_has_assoc_entry_p(Items)
    end.

%% True when an `(impl ...)` declaration must be handled by the Wave-T15 N-ary / associated-type impl evaluator.
% -spec xae_t15_impl_needs_mp_p(any(), any()) -> boolean().
xae_t15_impl_needs_mp_p(Args, Smap) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso al_truthy(xae_proper_list_p(Args)))) of
        true -> nil;
        false ->
            Isp = case al_truthy(xae_t15_impl_par_form_p(Args)) of
                true ->
                    (not al_truthy(xae_impl_plain_hdr_p(al_car(Args), Smap)));
                false -> nil
            end,
            Hdr = case al_truthy(Isp) of
                true -> al_car(al_cdr(Args));
                false -> al_car(Args)
            end,
            Body = case al_truthy(Isp) of
                true -> al_cdr(al_cdr(Args));
                false -> al_cdr(Args)
            end,
            Tname = case ((is_list(Hdr) andalso Hdr =/= []) andalso
                is_atom(al_car(Hdr)) andalso
                (not al_null(al_car(Hdr)))) of
                true -> string:lowercase(al_str(al_car(Hdr)));
                false -> ""
            end,
            Trec = case (Tname =:= "") of
                true -> nil;
                false -> xae_lookup_trait(Tname, Smap)
            end,
            case case (is_list(Hdr) andalso Hdr =/= []) of
                true ->
                    case al_truthy(xae_proper_list_p(Hdr)) of
                        true ->
                            (xae_proper_list_len_loop(Hdr, 0) >= 3);
                        false -> nil
                    end;
                false -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xae_t15_has_assoc_entry_p(Body) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case case (not (Trec =:= nil orelse Trec =:= [])) of
                                true ->
                                    case xae_t15_mp_trait_p(Trec) of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            (not al_null(xae_t15_trec_assocs(Trec)))
                                    end;
                                false -> nil
                            end of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (not al_truthy(Isp)) of
                                        true ->
                                            case (is_list(Hdr) andalso Hdr =/= []) of
                                                true ->
                                                    case al_pairp(al_cdr(Hdr)) of
                                                        true ->
                                                            begin
                                                                Et = xae_expand_type(al_car(al_cdr(Hdr)), Smap, #{}, #{}, #{}),
                                                                xae_t15_record_form_p(Et)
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

%% Prescans all `(:type Name ...)` declarations inside top-level traits so type validation knows projection heads.
xae_t15_prescan_assocs(Forms, Smap) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Smap;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "trait") andalso
                al_pairp(al_cdr(F)) andalso
                al_pairp(al_car(al_cdr(F))) andalso
                is_atom(al_car(al_car(al_cdr(F))))) of
                true ->
                    Tname = string:lowercase(al_str(al_car(al_car(al_cdr(F))))),
                    Ar = xae_t18b_hdr_tp_count(al_cdr(al_car(al_cdr(F)))),
                    Items = xae_trait_body_items(al_cdr(al_cdr(F))),
                    xae_t15_prescan_assocs(al_cdr(Forms), xae_t15_prescan_trait_assocs(Items, Tname, Ar, Smap));
                false -> xae_t15_prescan_assocs(al_cdr(Forms), Smap)
            end
    end.

%% Registers prescanned associated-type projection arities in `smap` under `__trait_at_pre:<name>`.
% local
% -spec xae_t15_prescan_trait_assocs(any(), string(), integer(), any()) -> any().
xae_t15_prescan_trait_assocs(Items, Tname, Ar, Smap) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> Smap;
        false ->
            It = al_car(Items),
            case (al_truthy(xae_t15_assoc_form_p(It)) andalso
                al_pairp(al_cdr(It)) andalso
                is_atom(al_car(al_cdr(It))) andalso
                (not al_null(al_car(al_cdr(It))))) of
                true ->
                    Anm = string:lowercase(al_str(al_car(al_cdr(It)))),
                    xae_t15_prescan_trait_assocs(
                        al_cdr(Items),
                        Tname,
                        Ar,
                        al_put(Smap, al_sym(("__trait_at_pre:" ++ Anm)), al_vec([Tname, Ar]))
                    );
                false -> xae_t15_prescan_trait_assocs(al_cdr(Items), Tname, Ar, Smap)
            end
    end.

%% Looks up an associated-type projection record from live or prescanned metadata.
% -spec xae_t15_lookup_assoc(string(), any()) -> any().
xae_t15_lookup_assoc(Nm, Smap) ->
    R = maps:get(al_sym(("__trait_at:" ++ Nm)), Smap, nil),
    case (not (R =:= nil orelse R =:= [])) of
        true -> R;
        false -> maps:get(al_sym(("__trait_at_pre:" ++ Nm)), Smap, nil)
    end.

%% Validates an associated-type projection `(Assoc T1 ... Tn)` in `xae-validate-type-expr`.
% -spec xae_t15_assoc_proj_valid_p(string(), any(), any(), any(), any()) -> boolean().
xae_t15_assoc_proj_valid_p(S, Args, Smap, Tpset, Effset) ->
    Arec = xae_t15_lookup_assoc(S, Smap),
    case (Arec =:= nil orelse Arec =:= []) of
        true -> nil;
        false ->
            Ar = al_at(Arec, 1),
            N = xae_proper_list_len_loop(Args, 0),
            case (not (N =:= Ar)) of
                true -> xae_raise(("Type error: associated type " ++ S ++ " expects " ++ al_str(Ar) ++ " arguments, got " ++ al_str(N)));
                false -> case (al_len(Tpset) =:= 0) of
                    true -> xae_raise(("Type error: projection " ++ xae_format_sexp(al_cons(al_sym(S), Args)) ++ " used outside a trait-constrained scope"));
                    false -> xae_validate_type_list(Args, Smap, Tpset, Effset, true),
                    true
                end
            end
    end.

%% Shape check for associated-type projections inside `xae-type-expr-p`.
% -spec xae_t15_assoc_proj_shape_p(string(), any(), any(), any()) -> boolean().
xae_t15_assoc_proj_shape_p(S, Args, Smap, Tpset) ->
    Arec = xae_t15_lookup_assoc(S, Smap),
    case (not (Arec =:= nil orelse Arec =:= [])) of
        true ->
            case (xae_proper_list_len_loop(Args, 0) =:= al_at(Arec, 1)) of
                true ->
                    xae_type_expr_list_p(Args, Smap, Tpset);
                false -> nil
            end;
        false -> nil
    end.

%% Parses N >= 1 trait type parameters, rejecting duplicates, keywords, `!`-effects, builtins, and slashes.
% local
% -spec xae_t15_parse_trait_tparams(any(), string(), any(), any()) -> any().
xae_t15_parse_trait_tparams(Ps, Tname, Seen, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            case (not (is_atom(P) andalso (not (P =:= nil orelse P =:= [])))) of
                true -> xae_raise(("Trait error: invalid type parameter in trait " ++ Tname));
                false ->
                    Raw = al_str(P),
                    Low = string:lowercase(Raw),
                    case al_truthy(xae_sym_bang_p(P)) of
                        true -> xae_raise(("Trait error: effect parameters are not supported in the header of trait " ++ Tname));
                        false -> case al_truthy(xae_t15_kw_sym_p(Low)) of
                            true -> xae_raise(("Type error: keyword " ++ Low ++ " is not a type parameter"));
                            false -> case (al_truthy(xae_known_type_sym_p(P)) orelse (string_find(Raw, "/", 0) >= 0)) of
                                true -> xae_raise(("Trait error: invalid type parameter " ++ Low ++ " in trait " ++ Tname));
                                false -> case maps:is_key(Low, Seen) of
                                    true -> xae_raise(("Trait error: trait " ++ Tname ++ " declares type parameter " ++ Low ++ " twice"));
                                    false -> xae_t15_parse_trait_tparams(al_cdr(Ps), Tname, al_put(Seen, Low, true), al_cons(Low, Acc))
                                end
                            end
                        end
                    end
            end
    end.

%% Parses a multi-parameter trait header `(Name tp1 tp2 ...)` into `(values tname tps)`.
% local
xae_t15_parse_trait_hdr(Hdr, Smap) ->
    case ((not (is_list(Hdr) andalso Hdr =/= [])) orelse
        (not al_truthy(xae_proper_list_p(Hdr))) orelse
        (not is_atom(al_car(Hdr))) orelse
        al_null(al_car(Hdr)) orelse
        (not al_pairp(al_cdr(Hdr)))) of
        true -> xae_raise("Trait error: expected (trait (Name a ...) ...)");
        false ->
            Raw = al_str(al_car(Hdr)),
            _Sp = xae_t15_chk_no_lead_space(Raw),
            Low = string:lowercase(Raw),
            case (al_truthy(xae_sym_bang_p(al_car(Hdr))) orelse
                al_truthy(xae_user_type_name_clash_p(al_sym(xae_base_name(Low)))) orelse
                al_truthy(xae_t15_kw_sym_p(xae_base_name(Low))) orelse
                (not al_truthy(xae_qual_name_ok_p(Low)))) of
                true -> xae_raise(("Trait error: invalid trait name " ++ Low));
                false -> case (not al_null(xae_lookup_trait(Low, Smap))) of
                    true -> xae_raise(("Trait error: duplicate trait " ++ Low));
                    false -> case ((not al_null(maps:get(al_sym(("__stype:" ++ Low)), Smap, nil))) orelse
                        (not al_null(maps:get(al_sym(("__dtype:" ++ Low)), Smap, nil))) orelse
                        (not al_null(xae_lookup_alias(Low, Smap)))) of
                        true -> xae_raise(("Trait error: trait " ++ Low ++ " conflicts with an existing type"));
                        false -> {values, Low, xae_t15_parse_trait_tparams(al_cdr(Hdr), Low, #{}, nil)}
                    end
                end
            end
    end.

%% Maps each argument symbol of a supertrait entry `(Super tp1 ...)` to its 0-based index in `tps`.
% local
% -spec xae_t15_super_arg_idxs(any(), any(), string(), string(), any()) -> any().
xae_t15_super_arg_idxs(Args, Tps, Sn, Tname, Acc) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Args),
            Alow = case (is_atom(A) andalso (not (A =:= nil orelse A =:= []))) of
                true -> string:lowercase(al_str(A));
                false -> ""
            end,
            Idx = xae_str_index(Alow, Tps, 0),
            case (Idx < 0) of
                true -> xae_raise(("Trait error: supertrait " ++ Sn ++ " of trait " ++ Tname ++ " must be applied to type parameters of " ++ Tname));
                false -> xae_t15_super_arg_idxs(al_cdr(Args), Tps, Sn, Tname, al_cons(Idx, Acc))
            end
    end.

%% Parses multi-parameter `:super` entries into `(values super-names super-maps)` where each map is `(super . idx-list)`.
% local
% -spec xae_t15_parse_supers(any(), string(), any(), any(), any(), any(), any()) -> any().
xae_t15_parse_supers(Es, Tname, Tps, Smap, Seen, Nacc, Macc) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> {values, lists:reverse(Nacc), lists:reverse(Macc)};
        false ->
            E = al_car(Es),
            case (not ((is_list(E) andalso E =/= []) andalso
                al_truthy(xae_proper_list_p(E)) andalso
                is_atom(al_car(E)) andalso
                (not al_null(al_car(E))) andalso
                al_pairp(al_cdr(E)))) of
                true -> xae_raise(("Trait error: malformed supertrait " ++ xae_format_sexp(E) ++ " in trait " ++ Tname));
                false ->
                    Sn = string:lowercase(al_str(al_car(E))),
                    Strec = xae_lookup_trait(Sn, Smap),
                    Want = case (Strec =:= nil orelse Strec =:= []) of
                        true -> 0;
                        false -> xae_proper_list_len_loop(xae_t15_trec_tps(Strec), 0)
                    end,
                    Got = xae_proper_list_len_loop(al_cdr(E), 0),
                    case (Sn =:= Tname) of
                        true -> xae_raise(("Trait error: supertrait cycle: " ++ Tname ++ " -> " ++ Tname));
                        false -> case (Strec =:= nil orelse Strec =:= []) of
                            true -> xae_raise(("Trait error: unknown supertrait " ++ Sn ++ " of trait " ++ Tname));
                            false -> case (not (Want =:= Got)) of
                                true -> xae_raise(("Type error: trait " ++ Sn ++ " expects " ++ al_str(Want) ++ " type arguments, got " ++ al_str(Got)));
                                false -> Idxs = xae_t15_super_arg_idxs(al_cdr(E), Tps, Sn, Tname, nil),
                                Skey = (Sn ++ ":" ++ xae_format_sexp(Idxs)),
                                case maps:is_key(Skey, Seen) of
                                    true -> xae_raise(("Trait error: duplicate supertrait " ++ Sn ++ " in trait " ++ Tname));
                                    false ->
                                        xae_t15_parse_supers(
                                            al_cdr(Es),
                                            Tname,
                                            Tps,
                                            Smap,
                                            al_put(Seen, Skey, true),
                                            case al_truthy(xae_eff_member_p(Sn, Nacc)) of
                                                true -> Nacc;
                                                false -> al_cons(Sn, Nacc)
                                            end,
                                            al_cons(al_cons(Sn, Idxs), Macc)
                                        )
                                end
                            end
                        end
                    end
            end
    end.

%% Splits a trait's body items into `(values assoc-entries method-entries)`.
% local
xae_t15_split_trait_items(Items, Aacc, Macc) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> {values, lists:reverse(Aacc), lists:reverse(Macc)};
        false -> case al_truthy(xae_t15_assoc_form_p(al_car(Items))) of
            true -> xae_t15_split_trait_items(al_cdr(Items), al_cons(al_car(Items), Aacc), Macc);
            false -> xae_t15_split_trait_items(al_cdr(Items), Aacc, al_cons(al_car(Items), Macc))
        end
    end.

%% Parses and validates `(:type Name Bound ...)` entries against the program-wide trait member namespace.
% local
% -spec xae_t15_parse_assocs(any(), string(), any(), any(), any(), any(), any()) -> any().
xae_t15_parse_assocs(Aes, Tname, Tps, Tpset, Smap, Seen, Acc) ->
    case (not (is_list(Aes) andalso Aes =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Aes),
            case (not (al_truthy(xae_proper_list_p(A)) andalso
                al_pairp(al_cdr(A)) andalso
                is_atom(al_car(al_cdr(A))) andalso
                (not al_null(al_car(al_cdr(A)))))) of
                true -> xae_raise(("Trait error: malformed associated type " ++ xae_format_sexp(A) ++ " in trait " ++ Tname));
                false ->
                    Raw = al_str(al_car(al_cdr(A))),
                    _Sp = xae_t15_chk_no_lead_space(Raw),
                    Anm = string:lowercase(Raw),
                    Base = xae_base_name(Anm),
                    Bnds = xae_t15_parse_assoc_bounds(al_cdr(al_cdr(A)), Anm, Tname, Smap, nil),
                    case (al_truthy(xae_sym_bang_p(al_car(al_cdr(A)))) orelse
                        al_truthy(xae_t15_kw_sym_p(Base)) orelse
                        (not al_truthy(xae_qual_name_ok_p(Anm)))) of
                        true -> xae_raise(("Trait error: invalid associated type name " ++ Anm ++ " in trait " ++ Tname));
                        false -> case (not al_truthy(xae_t15r_assoc_clash(Anm, Tname, Tpset, Smap, Seen))) of
                            true -> nil;
                            false -> xae_t15_parse_assocs(
                                al_cdr(Aes),
                                Tname,
                                Tps,
                                Tpset,
                                Smap,
                                al_put(Seen, Anm, true),
                                al_cons(al_vec([Anm, Bnds]), Acc)
                            )
                        end
                    end
            end
    end.

%% Validates single-parameter trait bounds listed on `(:type Name Bound ...)`.
% local
% -spec xae_t15_parse_assoc_bounds(any(), string(), string(), any(), any()) -> any().
xae_t15_parse_assoc_bounds(Bs, Anm, Tname, Smap, Acc) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Bs),
            case (not (is_atom(B) andalso (not (B =:= nil orelse B =:= [])))) of
                true -> xae_raise(("Trait error: invalid bound on associated type " ++ Anm ++ " in trait " ++ Tname));
                false ->
                    Bn = string:lowercase(al_str(B)),
                    Btrec = xae_lookup_trait(Bn, Smap),
                    case ((Btrec =:= nil orelse Btrec =:= []) orelse al_truthy(xae_t15_mp_trait_p(Btrec))) of
                        true -> xae_raise(("Trait error: associated type bound " ++ Bn ++ " on " ++ Anm ++ " must be a 1-parameter trait"));
                        false -> xae_t15_parse_assoc_bounds(al_cdr(Bs), Anm, Tname, Smap, al_cons(Bn, Acc))
                    end
            end
    end.

%% Rewrites bare associated type names `Elem` inside a trait into explicit projections `(Elem tp1 ... tpN)`.
% local
xae_t15_expand_bare_assoc(Texpr, Amap, Tps) ->
    case (is_atom(Texpr) andalso
        (not (Texpr =:= nil orelse Texpr =:= [])) andalso
        maps:is_key(string:lowercase(al_str(Texpr)), Amap)) of
        true -> al_cons(Texpr, xae_t15_syms_of_strs(Tps, nil));
        false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso al_truthy(xae_proper_list_p(Texpr))) of
            true -> H = al_car(Texpr),
            case (is_atom(H) andalso
                (not (H =:= nil orelse H =:= [])) andalso
                maps:is_key(string:lowercase(al_str(H)), Amap)) of
                true -> al_cons(H, xae_t15_expand_bare_assoc_list(al_cdr(Texpr), Amap, Tps, nil));
                false -> al_cons(xae_t15_expand_bare_assoc(H, Amap, Tps), xae_t15_expand_bare_assoc_list(al_cdr(Texpr), Amap, Tps, nil))
            end;
            false -> Texpr
        end
    end.

%% Helper mapping `xae-t15-expand-bare-assoc` over a list.
% local
xae_t15_expand_bare_assoc_list(Xs, Amap, Tps, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_t15_expand_bare_assoc_list(
                al_cdr(Xs),
                Amap,
                Tps,
                al_cons(xae_t15_expand_bare_assoc(al_car(Xs), Amap, Tps), Acc)
            )
    end.

%% Converts a list of lowercase strings into symbols.
% local
xae_t15_syms_of_strs(Ss, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> lists:reverse(Acc);
        false -> xae_t15_syms_of_strs(al_cdr(Ss), al_cons(al_sym(al_car(Ss)), Acc))
    end.

%% Builds a lowercase-name map of associated types declared by a trait (plus its supertraits).
% local
xae_t15_assoc_map(Assocs, Acc) ->
    case (not (is_list(Assocs) andalso Assocs =/= [])) of
        true -> Acc;
        false -> xae_t15_assoc_map(al_cdr(Assocs), al_put(Acc, al_at(al_car(Assocs), 0), true))
    end.

%% True when `tp` appears in `texpr` outside associated-type projection arguments.
% local
% -spec xae_t15_mentions_tp_outside_proj_p(any(), string(), any()) -> boolean().
xae_t15_mentions_tp_outside_proj_p(Texpr, Tp, Smap) ->
    case (is_atom(Texpr) andalso (not (Texpr =:= nil orelse Texpr =:= []))) of
        true -> (string:lowercase(al_str(Texpr)) =:= Tp);
        false -> case al_truthy(xae_t15_quote_or_eff_p(Texpr)) of
            true -> nil;
            false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso
                is_atom(al_car(Texpr)) andalso
                (not al_null(al_car(Texpr)))) of
                true -> Hs = string:lowercase(al_str(al_car(Texpr))),
                case (not al_null(xae_t15_lookup_assoc(Hs, Smap))) of
                    true -> nil;
                    false -> case al_truthy(xae_t15_record_head_p(Hs)) of
                        true -> xae_t15_rec_fields_mention_tp_p(al_at(xae_t15_parse_record(Texpr), 1), Tp, Smap);
                        false -> xae_t15_list_mentions_tp_p(al_cdr(Texpr), Tp, Smap)
                    end
                end;
                false -> case (is_list(Texpr) andalso Texpr =/= []) of
                    true -> case xae_t15_mentions_tp_outside_proj_p(al_car(Texpr), Tp, Smap) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xae_t15_mentions_tp_outside_proj_p(al_cdr(Texpr), Tp, Smap)
                    end;
                    false -> nil
                end
            end
        end
    end.

%% True for a quoted singleton or capability list that carries no type variables.
% local
% -spec xae_t15_quote_or_eff_p(any()) -> boolean().
xae_t15_quote_or_eff_p(X) ->
    case xae_t12_quote_type_p(X) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xae_sym_bang_p(X)
    end.

%% Checks whether any field type of a parsed record mentions `tp` outside projections.
% local
% -spec xae_t15_rec_fields_mention_tp_p(any(), string(), any()) -> boolean().
xae_t15_rec_fields_mention_tp_p(Fields, Tp, Smap) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> nil;
        false -> case al_truthy(xae_t15_mentions_tp_outside_proj_p(al_at(al_car(Fields), 2), Tp, Smap)) of
            true -> true;
            false -> xae_t15_rec_fields_mention_tp_p(al_cdr(Fields), Tp, Smap)
        end
    end.

%% Checks whether any element of `xs` mentions `tp` outside projections.
% local
% -spec xae_t15_list_mentions_tp_p(any(), string(), any()) -> boolean().
xae_t15_list_mentions_tp_p(Xs, Tp, Smap) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xae_t15_mentions_tp_outside_proj_p(al_car(Xs), Tp, Smap)) of
            true -> true;
            false -> xae_t15_list_mentions_tp_p(al_cdr(Xs), Tp, Smap)
        end
    end.

%% Checks that a trait method mentions every trait type parameter outside projection arguments.
% local
% -spec xae_t15_chk_method_mentions_all(any(), any(), any(), string(), string(), any()) -> boolean().
xae_t15_chk_method_mentions_all(Tps, Params, Ret, Mlow, Tname, Smap) ->
    case (not (is_list(Tps) andalso Tps =/= [])) of
        true -> true;
        false ->
            Tp = al_car(Tps),
            Ptys = xae_t15_param_tys(Params, nil),
            Ok = case xae_t15_list_mentions_tp_p(Ptys, Tp, Smap) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_t15_mentions_tp_outside_proj_p(Ret, Tp, Smap)
            end,
            case (not al_truthy(Ok)) of
                true -> xae_raise(("Trait error: method " ++ Mlow ++ " of trait " ++ Tname ++ " does not mention type parameter " ++ Tp));
                false -> xae_t15_chk_method_mentions_all(al_cdr(Tps), Params, Ret, Mlow, Tname, Smap)
            end
    end.

%% Extracts raw parameter type expressions from `((x T) ...)`.
% local
xae_t15_param_tys(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_t15_param_tys(
                al_cdr(Ps),
                al_cons(case (al_pairp(al_car(Ps)) andalso al_pairp(al_cdr(al_car(Ps)))) of
                    true -> al_car(al_cdr(al_car(Ps)));
                    false -> any
                end, Acc)
            )
    end.

%% Rewrites bare associated type names across a `((x T) ...)` parameter list.
% local
xae_t15_expand_params_assoc(Ps, Amap, Tps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xae_t15_expand_params_assoc(
                al_cdr(Ps),
                Amap,
                Tps,
                al_cons(case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                    true -> [al_car(P), xae_t15_expand_bare_assoc(al_car(al_cdr(P)), Amap, Tps)];
                    false -> P
                end, Acc)
            )
    end.

%% Parses one Wave-T15 trait method (signature or default body) under N >= 1 type parameters and associated types.
% local
% -spec xae_t15_parse_trait_method(any(), string(), any(), any(), any(), any(), any()) -> any().
xae_t15_parse_trait_method(Item, Tname, Tps, Tpset, Amap, Seen, Smap) ->
    IsDef = case (is_list(Item) andalso Item =/= []) of
        true ->
            xae_impl_def_head_p(al_car(Item));
        false -> nil
    end,
    Msig = case al_truthy(IsDef) of
        true -> al_cdr(Item);
        false -> Item
    end,
    N = case (is_list(Msig) andalso Msig =/= []) of
        true -> xae_proper_list_len_loop(Msig, 0);
        false -> -1
    end,
    case ((not (is_list(Msig) andalso Msig =/= [])) orelse
        (not is_atom(al_car(Msig))) orelse
        al_null(al_car(Msig))) of
        true -> xae_raise(("Trait error: malformed method signature in trait " ++ Tname));
        false ->
            Mraw = al_str(al_car(Msig)),
            Mlow = string:lowercase(Mraw),
            Params0 = case (N >= 2) of
                true -> al_car(al_cdr(Msig));
                false -> nil
            end,
            Arrow = case (N >= 3) of
                true -> al_nth(2, Msig);
                false -> nil
            end,
            Ret0 = case (N >= 4) of
                true -> al_nth(3, Msig);
                false -> nil
            end,
            Tail = case (N >= 4) of
                true -> al_cdr(al_cdr(al_cdr(al_cdr(Msig))));
                false -> nil
            end,
            HasEff = case (is_list(Tail) andalso Tail =/= []) of
                true ->
                    xae_trait_cap_form_p(al_car(Tail));
                false -> nil
            end,
            Eff = case al_truthy(HasEff) of
                true -> al_car(Tail);
                false -> nil
            end,
            Rest = case al_truthy(HasEff) of
                true -> al_cdr(Tail);
                false -> Tail
            end,
            Owner = xae_trait_of_method(Mlow, Smap),
            case ((al_len(Mraw) =:= 0) orelse
                (not al_truthy(xae_qual_name_ok_p(Mlow))) orelse
                al_truthy(xae_sym_bang_p(al_car(Msig)))) of
                true -> xae_raise(("Trait error: invalid method name " ++ Mlow ++ " in trait " ++ Tname));
                false -> case (maps:is_key(Mlow, Seen) orelse
                    (not (Owner =:= nil orelse Owner =:= [])) orelse
                    (not al_null(maps:get(al_sym(("__trait_at:" ++ Mlow)), Smap, nil)))) of
                    true -> xae_raise(("Trait error: method " ++ Mlow ++ " of trait " ++ Tname ++ " collides with an existing trait member"));
                    false -> case ((N < 4) orelse (not is_atom(Arrow)) orelse (not (string:lowercase(al_str(Arrow)) =:= "->"))) of
                        true -> xae_raise(("Trait error: method " ++ Mlow ++ " of trait " ++ Tname ++ " must declare a return type"));
                        false -> case (xae_proper_list_len_loop(Params0, 0) < 1) of
                            true -> xae_raise(("Trait error: method " ++ Mlow ++ " of trait " ++ Tname ++ " requires at least 1 parameter"));
                            false -> case al_truthy(xae_params_bind_result_p(Params0)) of
                                true -> xae_raise(("Trait error: method " ++ Mlow ++ " of trait " ++ Tname ++ " may not name a parameter result"));
                                false -> _Rn = xae_chk_reserved_name(al_sym(Mlow)),
                                _Ef = xae_t18b_chk_method_eff(Eff, #{}, Mlow, Tname),
                                Params = xae_t15_expand_params_assoc(Params0, Amap, Tps, nil),
                                Ret = xae_t15_expand_bare_assoc(Ret0, Amap, Tps),
                                _Pc = xae_trait_chk_params(Params, Mlow, Tname, Smap, Tpset),
                                _Rc = xae_validate_and_expand_ret_type(Ret, Smap, Tpset, #{}),
                                _Uq = xae_trait_chk_unique(Params, Ret, Mlow, Tname),
                                _Mn = xae_t15_chk_method_mentions_all(Tps, Params, Ret, Mlow, Tname, Smap),
                                Self = begin
                                    Si = xae_trait_self_idx(Params, al_car(Tps), 0),
                                    case (Si < 0) of
                                        true -> 0;
                                        false -> Si
                                    end
                                end,
                                Ar = xae_proper_list_len_loop(Params, 0),
                                case al_truthy(IsDef) of
                                    true ->
                                        {values, Ctrs, Body} = xae_trait_split_ctrs(Rest, nil),
                                        case (not (is_list(Body) andalso Body =/= [])) of
                                            true -> xae_raise(("Trait error: default method " ++ Mlow ++ " of trait " ++ Tname ++ " has an empty body"));
                                            false -> al_vec([Mlow, Params, Ret, Eff, Self, Ar, Ctrs, al_vec([al_car(Item), Body])])
                                        end;
                                    false ->
                                        xae_trait_chk_contracts(Rest, Mlow, Tname),
                                        al_vec([Mlow, Params, Ret, Eff, Self, Ar, Rest])
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Parses all method entries of a Wave-T15 trait.
% local
% -spec xae_t15_parse_trait_methods(any(), string(), any(), any(), any(), any(), any(), any()) -> any().
xae_t15_parse_trait_methods(Ms, Tname, Tps, Tpset, Amap, Seen, Smap, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Rec = xae_t15_parse_trait_method(al_car(Ms), Tname, Tps, Tpset, Amap, Seen, Smap),
            xae_t15_parse_trait_methods(
                al_cdr(Ms),
                Tname,
                Tps,
                Tpset,
                Amap,
                al_put(Seen, al_at(Rec, 0), true),
                Smap,
                al_cons(Rec, Acc)
            )
    end.

%% Registers each associated type of a trait in `smap` under `__trait_at:<name>`.
% local
% -spec xae_t15_reg_assocs(any(), string(), integer(), any()) -> any().
xae_t15_reg_assocs(Assocs, Tname, Ar, Smap) ->
    case (not (is_list(Assocs) andalso Assocs =/= [])) of
        true -> Smap;
        false ->
            A = al_car(Assocs),
            xae_t15_reg_assocs(
                al_cdr(Assocs),
                Tname,
                Ar,
                al_put(Smap, al_sym(("__trait_at:" ++ al_at(A, 0))), al_vec([Tname, Ar, al_at(A, 1)]))
            )
    end.

%% Evaluates a Wave-T15 multi-parameter or associated-type `(trait (Name tp1 ...) [:super ...] ...)` declaration.
xae_t15_eval_trait(Args, Genv) ->
    Smap = xae_genv_structs(Genv),
    {values, Tname, Tps} = xae_t15_parse_trait_hdr(al_car(Args), Smap),
    Tpset = xae_tparam_set(Tps, #{}),
    Body = al_cdr(Args),
    HasSup = case (is_list(Body) andalso Body =/= []) of
        true ->
            xae_super_kw_p(al_car(Body));
        false -> nil
    end,
    SupEs = case al_truthy(HasSup) of
        true ->
            case (not al_pairp(al_cdr(Body))) of
                true -> xae_raise(("Trait error: :super of trait " ++ Tname ++ " names no supertrait"));
                false ->
                    Es = xae_super_spec_entries(al_car(al_cdr(Body))),
                    case (Es =:= nil orelse Es =:= []) of
                        true -> xae_raise(("Trait error: malformed :super clause in trait " ++ Tname));
                        false -> Es
                    end
            end;
        false -> nil
    end,
    RawItems = case al_truthy(HasSup) of
        true -> al_cdr(al_cdr(Body));
        false -> Body
    end,
    {values, Sups, Smaps} = xae_t15_parse_supers(SupEs, Tname, Tps, Smap, #{}, nil, nil),
    {values, Aes, Mitems} = xae_t15_split_trait_items(RawItems, nil, nil),
    case ((Mitems =:= nil orelse Mitems =:= []) andalso
        (Sups =:= nil orelse Sups =:= []) andalso
        (Aes =:= nil orelse Aes =:= [])) of
        true -> xae_raise(("Trait error: trait " ++ Tname ++ " declares no methods"));
        false ->
            Assocs = xae_t15_parse_assocs(Aes, Tname, Tps, Tpset, Smap, #{}, nil),
            Smap1 = xae_t15_reg_assocs(Assocs, Tname, xae_proper_list_len_loop(Tps, 0), Smap),
            Amap = xae_t15_assoc_map(Assocs, #{}),
            Ms = xae_t15_parse_trait_methods(Mitems, Tname, Tps, Tpset, Amap, #{}, Smap1, nil),
            _Mm = xae_trait_chk_method_mods(Ms, Tname),
            _Fr = xae_trait_chk_free(Ms, Tname, Genv),
            Trec = al_vec([Tname, al_car(Tps), Ms, Sups, Tps, Assocs, Smaps]),
            G1 = xae_genv_with_structs(
                Genv,
                al_put(al_put(Smap1, '__xat_any_trait', true), xae_trait_key(Tname), Trec)
            ),
            G2 = xae_trait_register_methods(Ms, Tname, G1),
            {values, al_sym(Tname), G2}
    end.

%% Canonical tuple key string for an N-ary concrete impl target tuple (`(i64 str)` -> `"(i64 str)"`).
% -spec xae_t15_tuple_key(any()) -> string().
xae_t15_tuple_key(Tys) ->
    case ((is_list(Tys) andalso Tys =/= []) andalso al_null(al_cdr(Tys))) of
        true -> al_car(Tys);
        false -> ("(" ++ string_join(Tys, " ") ++ ")")
    end.

%% Splits an impl's member forms into `(values assoc-bindings def-forms)`.
% local
xae_t15_split_impl_items(Items, Bacc, Dacc) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> {values, lists:reverse(Bacc), lists:reverse(Dacc)};
        false -> case al_truthy(xae_t15_assoc_form_p(al_car(Items))) of
            true -> xae_t15_split_impl_items(al_cdr(Items), al_cons(al_car(Items), Bacc), Dacc);
            false -> xae_t15_split_impl_items(al_cdr(Items), Bacc, al_cons(al_car(Items), Dacc))
        end
    end.

%% True when `texpr` contains any `!`-prefixed uniqueness annotation (ignoring concrete effects in `(fn ... eff)`).
% local
% -spec xae_t15_has_uniq_bang_p(any()) -> boolean().
xae_t15_has_uniq_bang_p(Texpr) ->
    case is_atom(Texpr) of
        true -> case al_truthy(xae_sym_bang_p(Texpr)) of
            true ->
                ((not al_truthy(xae_cap_name_valid_p(al_sub(string:lowercase(al_str(Texpr)), 1, al_len(al_str(Texpr)))))) andalso
                    (not (string:lowercase(al_str(Texpr)) =:= "!pure")));
            false -> nil
        end;
        false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso
            is_atom(al_car(Texpr)) andalso
            (not al_null(al_car(Texpr)))) of
            true -> Hs = string:lowercase(al_str(al_car(Texpr))),
            case al_truthy(xae_sym_bang_p(al_car(Texpr))) of
                true -> true;
                false -> case ((Hs =:= "fn") orelse (Hs =:= "function")) of
                    true -> case al_pairp(al_cdr(Texpr)) of
                        true ->
                            case al_pairp(al_cdr(al_cdr(Texpr))) of
                                true ->
                                    case xae_t15_list_has_uniq_p(al_car(al_cdr(Texpr))) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            xae_t15_has_uniq_bang_p(al_nth(2, Texpr))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case (Hs =:= "quote") of
                        true -> nil;
                        false -> xae_t15_list_has_uniq_p(al_cdr(Texpr))
                    end
                end
            end;
            false -> case (is_list(Texpr) andalso Texpr =/= []) of
                true -> case xae_t15_has_uniq_bang_p(al_car(Texpr)) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        xae_t15_has_uniq_bang_p(al_cdr(Texpr))
                end;
                false -> nil
            end
        end
    end.

%% Checks `xae-t15-has-uniq-bang-p` over a list of type expressions.
% local
% -spec xae_t15_list_has_uniq_p(any()) -> boolean().
xae_t15_list_has_uniq_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xae_t15_has_uniq_bang_p(al_car(Xs))) of
            true -> true;
            false -> xae_t15_list_has_uniq_p(al_cdr(Xs))
        end
    end.

%% Rejects any refined alias or inline refinement inside an associated type binding.
% local
% -spec xae_t15_chk_assoc_no_refine(any(), string(), any(), any()) -> boolean().
xae_t15_chk_assoc_no_refine(Texpr, Anm, Smap, Tpset) ->
    case is_atom(Texpr) of
        true -> Low = string:lowercase(al_str(Texpr)),
        case ((not maps:is_key(Low, Tpset)) andalso (not al_null(xae_t12_refine_of(Texpr, Smap, Tpset)))) of
            true -> xae_raise(("Type error: associated type " ++ Anm ++ " cannot be bound to the refined alias " ++ al_str(Texpr) ++ "; bind its base type"));
            false -> true
        end;
        false -> case al_truthy(xae_t12_refine_p(Texpr, Smap, Tpset)) of
            true -> xae_raise(("Type error: associated type " ++ Anm ++ " cannot be bound to a refined type; bind its base type"));
            false -> case (is_list(Texpr) andalso Texpr =/= []) of
                true -> xae_t15_chk_assoc_no_refine(al_car(Texpr), Anm, Smap, Tpset),
                xae_t15_chk_assoc_no_refine(al_cdr(Texpr), Anm, Smap, Tpset);
                false -> true
            end
        end
    end.

%% Validates and collects `(:type Name T)` bindings for an impl, checking completeness, no `!`, no undeclared vars, no refinements.
% local
% -spec xae_t15_parse_impl_assocs(any(), any(), string(), string(), any(), any(), any()) -> any().
xae_t15_parse_impl_assocs(Bs, Trec, Tname, Key, Tpset, Smap, Acc) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> xae_t15_chk_all_assocs_bound(xae_t15_trec_assocs(Trec), Acc, Tname, Key);
        false ->
            B = al_car(Bs),
            case (not (al_truthy(xae_proper_list_p(B)) andalso
                (xae_proper_list_len_loop(B, 0) =:= 3) andalso
                is_atom(al_car(al_cdr(B))) andalso
                (not al_null(al_car(al_cdr(B)))))) of
                true -> xae_raise(("Impl error: malformed associated type binding " ++ xae_format_sexp(B) ++ " in impl " ++ Tname));
                false ->
                    Anm = string:lowercase(al_str(al_car(al_cdr(B)))),
                    Ty = al_nth(2, B),
                    Decl = xae_t15_find_assoc(xae_t15_trec_assocs(Trec), Anm),
                    case (Decl =:= nil orelse Decl =:= []) of
                        true -> xae_raise(("Impl error: trait " ++ Tname ++ " has no associated type " ++ Anm));
                        false -> case maps:is_key(Anm, Acc) of
                            true -> xae_raise(("Impl error: duplicate binding for associated type " ++ Anm ++ " in impl " ++ Tname));
                            false -> case (al_truthy(xae_t15r_chk_binding(Ty, Ty, Smap)) andalso al_truthy(xae_t15_has_uniq_bang_p(Ty))) of
                                true -> xae_raise(("Type error: associated type " ++ Anm ++ " cannot be bound to a unique type"));
                                false -> xae_validate_type_expr(Ty, Smap, Tpset, #{}, nil, nil),
                                xae_t15_chk_assoc_no_refine(Ty, Anm, Smap, Tpset),
                                xae_t15_parse_impl_assocs(al_cdr(Bs), Trec, Tname, Key, Tpset, Smap, al_put(Acc, Anm, Ty))
                            end
                        end
                    end
            end
    end.

%% Finds an associated type record `#(name bounds)` in a trait's assoc list, or nil.
% local
% -spec xae_t15_find_assoc(any(), string()) -> any().
xae_t15_find_assoc(Assocs, Nm) ->
    case (not (is_list(Assocs) andalso Assocs =/= [])) of
        true -> nil;
        false -> case ((al_at(al_car(Assocs), 0) =:= Nm) orelse
            (xae_base_name(al_at(al_car(Assocs), 0)) =:= xae_base_name(Nm))) of
            true -> al_car(Assocs);
            false -> xae_t15_find_assoc(al_cdr(Assocs), Nm)
        end
    end.

%% Verifies every associated type declared by `tname` is bound in `bmap`.
% local
% -spec xae_t15_chk_all_assocs_bound(any(), any(), string(), string()) -> any().
xae_t15_chk_all_assocs_bound(Assocs, Bmap, Tname, Key) ->
    case (not (is_list(Assocs) andalso Assocs =/= [])) of
        true -> Bmap;
        false ->
            Anm = al_at(al_car(Assocs), 0),
            case (maps:is_key(Anm, Bmap) orelse maps:is_key(xae_base_name(Anm), Bmap)) of
                true -> xae_t15_chk_all_assocs_bound(al_cdr(Assocs), Bmap, Tname, Key);
                false -> xae_raise(("Impl error: impl of trait " ++ Tname ++ " for " ++ Key ++ " does not bind associated type " ++ Anm))
            end
    end.

%% Validates concrete impl target types `T1 ... Tn`, rejecting structural records and unknown types.
% local
% -spec xae_t15_chk_conc_targets(any(), string(), any(), any()) -> any().
xae_t15_chk_conc_targets(Ts, Tname, Smap, Acc) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            T0 = al_car(Ts),
            Et = xae_expand_type(T0, Smap, #{}, #{}, #{}),
            case al_truthy(xae_t15_record_form_p(Et)) of
                true -> xae_raise("Impl error: a structural record type cannot be an impl target; wrap it in a struct");
                false -> case (not (is_atom(T0) andalso (not (T0 =:= nil orelse T0 =:= [])))) of
                    true -> xae_raise(("Impl error: invalid target type " ++ xae_format_sexp(T0) ++ " for trait " ++ Tname));
                    false -> Ty = string:lowercase(al_str(T0)),
                    case (not al_truthy(xae_impl_target_ok_p(Ty, Smap))) of
                        true -> xae_raise(("Impl error: invalid target type " ++ Ty ++ " for trait " ++ Tname));
                        false -> xae_t15_chk_conc_targets(al_cdr(Ts), Tname, Smap, al_cons(Ty, Acc))
                    end
                end
            end
    end.

%% Parses one position of a parameterized impl target tuple into `(conc ty)`, `(ctor head vars)`, or `(var v)`.
% local
% -spec xae_t15_parse_pat_pos(any(), any(), string(), any(), any()) -> any().
xae_t15_parse_pat_pos(P, Tpset, Tname, Smap, Seen) ->
    case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
        true -> Low = string:lowercase(al_str(P)),
        case maps:is_key(Low, Tpset) of
            true -> case maps:is_key(Low, Seen) of
                true -> xae_raise(("Impl error: impl variable " ++ Low ++ " occurs twice in the target of trait " ++ Tname));
                false -> {values, al_vec([var, Low]), al_put(Seen, Low, true), nil}
            end;
            false -> case al_truthy(xae_t15_record_form_p(xae_expand_type(P, Smap, #{}, #{}, #{}))) of
                true -> xae_raise("Impl error: a structural record type cannot be an impl target; wrap it in a struct");
                false -> case al_truthy(xae_impl_target_ok_p(Low, Smap)) of
                    true -> {values, al_vec([conc, Low]), Seen, true};
                    false -> xae_raise(("Impl error: invalid target type " ++ Low ++ " for trait " ++ Tname))
                end
            end
        end;
        false -> case ((is_list(P) andalso P =/= []) andalso
            al_truthy(xae_proper_list_p(P)) andalso
            is_atom(al_car(P)) andalso
            (not al_null(al_car(P)))) of
            true -> Ctor = string:lowercase(al_str(al_car(P))),
            case al_truthy(xae_t15_record_head_p(Ctor)) of
                true -> xae_raise("Impl error: a structural record type cannot be an impl target; wrap it in a struct");
                false ->
                    {values, Kind, Arity} = xae_impl_par_ctor(Ctor, Smap),
                    case (Kind =:= "") of
                        true -> xae_raise(("Impl error: invalid target type " ++ xae_format_sexp(P) ++ " for trait " ++ Tname));
                        false -> case (not (xae_proper_list_len_loop(al_cdr(P), 0) =:= Arity)) of
                            true -> xae_raise(("Impl error: target type " ++ xae_format_sexp(P) ++ " of impl " ++ Tname ++ " expects " ++ al_str(Arity) ++ " type arguments"));
                            false -> {values, Vars, Seen2} = xae_t15_parse_ctor_vars(al_cdr(P), Tpset, Tname, Seen, nil),
                            {values, al_vec([ctor, Ctor, Vars]), Seen2, true}
                        end
                    end
            end;
            false -> xae_raise(("Impl error: invalid target type " ++ xae_format_sexp(P) ++ " for trait " ++ Tname))
        end
    end.

%% Validates constructor pattern arguments are distinct impl type variables.
% local
% -spec xae_t15_parse_ctor_vars(any(), any(), string(), any(), any()) -> any().
xae_t15_parse_ctor_vars(Args, Tpset, Tname, Seen, Acc) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> {values, lists:reverse(Acc), Seen};
        false ->
            A = al_car(Args),
            case (not (is_atom(A) andalso (not (A =:= nil orelse A =:= [])))) of
                true -> xae_raise(("Impl error: invalid pattern argument " ++ xae_format_sexp(A) ++ " in impl " ++ Tname));
                false ->
                    Low = string:lowercase(al_str(A)),
                    case (not maps:is_key(Low, Tpset)) of
                        true -> xae_raise(("Impl error: undeclared impl variable " ++ Low ++ " in target of trait " ++ Tname));
                        false -> case maps:is_key(Low, Seen) of
                            true -> xae_raise(("Impl error: impl variable " ++ Low ++ " occurs twice in the target of trait " ++ Tname));
                            false -> xae_t15_parse_ctor_vars(al_cdr(Args), Tpset, Tname, al_put(Seen, Low, true), al_cons(Low, Acc))
                        end
                    end
            end
    end.

%% Parses all target positions of a parameterized impl, verifying linearity and at least one anchored position.
% local
% -spec xae_t15_parse_pat_tuple(any(), any(), string(), any(), any(), any(), any()) -> any().
xae_t15_parse_pat_tuple(Ps, Tpset, Tname, Smap, Seen, Anchored, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true ->
            case (not al_truthy(Anchored)) of
                true -> xae_raise(("Impl error: impl of " ++ Tname ++ " must anchor at least one position"));
                false -> {values, lists:reverse(Acc), Seen}
            end;
        false ->
            {values, Pat, Seen2, Anch2} = xae_t15_parse_pat_pos(al_car(Ps), Tpset, Tname, Smap, Seen),
            xae_t15_parse_pat_tuple(
                al_cdr(Ps),
                Tpset,
                Tname,
                Smap,
                Seen2,
                case Anchored of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Anch2 end,
                al_cons(Pat, Acc)
            )
    end.

%% True when two target pattern positions unify (var with anything, conc with equal conc, ctor with equal head).
% local
% -spec xae_t15_pat_pos_overlap_p(any(), any()) -> boolean().
xae_t15_pat_pos_overlap_p(P1, P2) ->
    K1 = al_at(P1, 0),
    K2 = al_at(P2, 0),
    case ((K1 =:= var) orelse (K2 =:= var)) of
        true -> true;
        false -> case ((K1 =:= conc) andalso (K2 =:= conc)) of
            true -> (al_at(P1, 1) =:= al_at(P2, 1));
            false -> case ((K1 =:= ctor) andalso (K2 =:= ctor)) of
                true -> (al_at(P1, 1) =:= al_at(P2, 1));
                false -> nil
            end
        end
    end.

%% True when two target pattern tuples of equal arity overlap position-wise.
% local
% -spec xae_t15_pat_tuple_overlap_p(any(), any()) -> boolean().
xae_t15_pat_tuple_overlap_p(Ts1, Ts2) ->
    case ((Ts1 =:= nil orelse Ts1 =:= []) andalso (Ts2 =:= nil orelse Ts2 =:= [])) of
        true -> true;
        false -> case ((Ts1 =:= nil orelse Ts1 =:= []) orelse (Ts2 =:= nil orelse Ts2 =:= [])) of
            true -> nil;
            false -> case al_truthy(xae_t15_pat_pos_overlap_p(al_car(Ts1), al_car(Ts2))) of
                true -> xae_t15_pat_tuple_overlap_p(al_cdr(Ts1), al_cdr(Ts2));
                false -> nil
            end
        end
    end.

%% Checks that a new impl's pattern tuple does not overlap any previously registered impl of `tname` (`key` is the
%% new impl's target display, used only in the diagnostic).
% local
% -spec xae_t15_chk_overlap(any(), string(), string(), any()) -> boolean().
xae_t15_chk_overlap(Pats, Key, Tname, Smap) ->
    xae_t15_chk_overlap_loop(
        al_map_get_or(Smap, al_sym(("__impl_pats:" ++ Tname)), nil),
        Pats,
        Key,
        Tname
    ).

%% Walks existing registered impl entries `#(key pats ...)` checking for position-wise overlap.
% local
% -spec xae_t15_chk_overlap_loop(any(), any(), string(), string()) -> boolean().
xae_t15_chk_overlap_loop(Entries, Pats, Key, Tname) ->
    case (not (is_list(Entries) andalso Entries =/= [])) of
        true -> true;
        false ->
            E = al_car(Entries),
            case al_truthy(xae_t15_pat_tuple_overlap_p(Pats, al_at(E, 1))) of
                true -> xae_raise(("Impl error: overlapping impls of trait " ++ Tname ++ " for " ++ xae_t15r_tgt_disp(al_at(E, 4)) ++ " and " ++ Key));
                false -> xae_t15_chk_overlap_loop(al_cdr(Entries), Pats, Key, Tname)
            end
    end.

%% Formats a pattern tuple into a unique canonical key string (N = 1 constructor uses bare head for Wave-T11 parity).
% local
% -spec xae_t15_pat_key(any(), any()) -> string().
xae_t15_pat_key(Pats, Acc) ->
    case ((Acc =:= nil orelse Acc =:= []) andalso
        (is_list(Pats) andalso Pats =/= []) andalso
        al_null(al_cdr(Pats)) andalso
        (al_at(al_car(Pats), 0) =:= ctor)) of
        true -> al_at(al_car(Pats), 1);
        false -> case (not (is_list(Pats) andalso Pats =/= [])) of
            true -> xae_t15_tuple_key(lists:reverse(Acc));
            false -> P = al_car(Pats),
            xae_t15_pat_key(
                al_cdr(Pats),
                al_cons(case (al_at(P, 0) =:= conc) of
                    true -> al_at(P, 1);
                    false -> case (al_at(P, 0) =:= var) of
                        true -> "_";
                        false -> ("(" ++ al_at(P, 1) ++ ")")
                    end
                end, Acc)
            )
        end
    end.

%% Substitutes multiple trait type parameters and associated type bindings inside a surface type expression.
% local
xae_t15_subst_many(Texpr, Submap) ->
    case (is_atom(Texpr) andalso (not (Texpr =:= nil orelse Texpr =:= []))) of
        true -> Low = string:lowercase(al_str(Texpr)),
        case maps:is_key(Low, Submap) of
            true -> maps:get(Low, Submap, nil);
            false -> Texpr
        end;
        false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso
            is_atom(al_car(Texpr)) andalso
            (not al_null(al_car(Texpr)))) of
            true -> H = string:lowercase(al_str(al_car(Texpr))),
            case maps:is_key(("at:" ++ H), Submap) of
                true -> maps:get(("at:" ++ H), Submap, nil);
                false -> al_cons(al_car(Texpr), xae_t15_subst_many_list(al_cdr(Texpr), Submap, nil))
            end;
            false -> case (is_list(Texpr) andalso Texpr =/= []) of
                true -> al_cons(xae_t15_subst_many(al_car(Texpr), Submap), xae_t15_subst_many(al_cdr(Texpr), Submap));
                false -> Texpr
            end
        end
    end.

%% Helper mapping `xae-t15-subst-many` over a list.
% local
xae_t15_subst_many_list(Xs, Submap, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_t15_subst_many_list(al_cdr(Xs), Submap, al_cons(xae_t15_subst_many(al_car(Xs), Submap), Acc))
    end.

%% Builds a substitution map from trait parameter names + associated type bindings to target types.
% local
xae_t15_build_submap(Tps, Targets, Abinds, Acc) ->
    case ((not (is_list(Tps) andalso Tps =/= [])) orelse (not (is_list(Targets) andalso Targets =/= []))) of
        true -> xae_t15_add_assoc_subs(maps:keys(Abinds), Abinds, Acc);
        false ->
            xae_t15_build_submap(
                al_cdr(Tps),
                al_cdr(Targets),
                Abinds,
                al_put(Acc, al_car(Tps), al_car(Targets))
            )
    end.

%% Adds `at:<assoc>` and bare `<assoc>` entries from an impl's associated type binding map.
% local
xae_t15_add_assoc_subs(Ks, Abinds, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            V = maps:get(K, Abinds, nil),
            B = xae_base_name(K),
            xae_t15_add_assoc_subs(
                al_cdr(Ks),
                Abinds,
                al_put(al_put(al_put(al_put(Acc, K, V), ("at:" ++ K), V), B, V), ("at:" ++ B), V)
            )
    end.

%% Compiles and installs each `(def m ...)` method of a Wave-T15 impl into `genv`, returning `(values tbl genv)`.
% local
% -spec xae_t15_install_impl_defs(any(), any(), string(), string(), any(), any(), any(), any()) -> any().
xae_t15_install_impl_defs(Dfs, Trec, Tname, Key, Btp, Abinds, Genv, Tbl) ->
    case (not (is_list(Dfs) andalso Dfs =/= [])) of
        true -> {values, Tbl, Genv};
        false ->
            D = al_car(Dfs),
            case (not ((is_list(D) andalso D =/= []) andalso
                al_truthy(xae_proper_list_p(D)) andalso
                al_truthy(xae_impl_def_head_p(al_car(D))) andalso
                al_pairp(al_cdr(D)) andalso
                is_atom(al_car(al_cdr(D))) andalso
                (not al_null(al_car(al_cdr(D)))))) of
                true -> xae_raise(("Impl error: malformed method definition in impl of trait " ++ Tname));
                false ->
                    Mlow = string:lowercase(al_str(al_car(al_cdr(D)))),
                    Rec = xae_trait_method_rec(al_at(Trec, 2), Mlow),
                    case (Rec =:= nil orelse Rec =:= []) of
                        true -> xae_raise(("Impl error: trait " ++ Tname ++ " has no method " ++ Mlow));
                        false ->
                            Mnm = al_at(Rec, 0),
                            ParamsRaw = al_nth(2, D),
                            After = al_cdr(al_cdr(al_cdr(D))),
                            HasRet = xae_return_arrow_p(After),
                            Rawret = case al_truthy(HasRet) of
                                true -> xae_return_type_with_body(After, "impl");
                                false -> nil
                            end,
                            After1 = case al_truthy(HasRet) of
                                true -> al_cdr(al_cdr(After));
                                false -> After
                            end,
                            Rem = xae_split_defun_cap(After1, #{}),
                            Cinfo = xae_split_contracts_loop(Rem, nil, nil, nil),
                            Body = al_at(Cinfo, 3),
                            Smap = xae_genv_structs(Genv),
                            Pinfo = xae_parse_params_with_reqs(ParamsRaw, "impl", Smap, Btp, #{}),
                            Params = al_at(Pinfo, 0),
                            Preqs = (al_at(Pinfo, 1) ++ al_at(Cinfo, 0)),
                            Clo = xae_make_clo_trc(
                                Params,
                                Body,
                                nil,
                                Genv,
                                (Tname ++ ":" ++ Key ++ ":" ++ Mnm),
                                Preqs,
                                al_at(Cinfo, 1),
                                al_at(Cinfo, 2),
                                xae_opt_pts(xae_params_ptypes(ParamsRaw, Btp, Smap)),
                                case al_truthy(HasRet) of
                                    true -> xae_ret_marker(Rawret, Btp, Smap);
                                    false -> nil
                                end,
                                al_at(Pinfo, 2),
                                xae_caps_of_def(
                                    After1,
                                    #{},
                                    nil,
                                    case HasRet of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            xae_caps_typed_params_p(ParamsRaw)
                                    end,
                                    ParamsRaw,
                                    nil
                                )
                            ),
                            Ng = xae_env_define_global(xae_impl_fn_sym(Tname, Key, Mnm), Clo, Genv),
                            xae_t15_install_impl_defs(
                                al_cdr(Dfs),
                                Trec,
                                Tname,
                                Key,
                                Btp,
                                Abinds,
                                Ng,
                                al_put(Tbl, al_sym(Mnm), true)
                            )
                    end
            end
    end.

%% Installs trait default methods omitted by a Wave-T15 impl after substituting target types and associated bindings.
% local
% -spec xae_t15_fill_defaults(any(), string(), string(), any(), any(), any(), any()) -> any().
xae_t15_fill_defaults(Ms, Tname, Key, Submap, Btp, Genv, Tbl) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> {values, Tbl, Genv};
        false ->
            Rec = al_car(Ms),
            Mnm = al_at(Rec, 0),
            case ((not al_null(maps:get(al_sym(Mnm), Tbl, nil))) orelse
                (al_len(Rec) < 8) orelse
                (not al_vecp(al_at(Rec, 7)))) of
                true -> xae_t15_fill_defaults(al_cdr(Ms), Tname, Key, Submap, Btp, Genv, Tbl);
                false ->
                    Dvec = al_at(Rec, 7),
                    ParamsRaw = xae_t15_subst_many(al_at(Rec, 1), Submap),
                    RetRaw = xae_t15_subst_many(al_at(Rec, 2), Submap),
                    Smap = xae_genv_structs(Genv),
                    Pinfo = xae_parse_params_with_reqs(ParamsRaw, "impl", Smap, Btp, #{}),
                    Clo = xae_make_clo_trc(
                        al_at(Pinfo, 0),
                        al_at(Dvec, 1),
                        nil,
                        Genv,
                        (Tname ++ ":" ++ Key ++ ":" ++ Mnm),
                        al_at(Pinfo, 1),
                        nil,
                        nil,
                        xae_opt_pts(xae_params_ptypes(ParamsRaw, Btp, Smap)),
                        xae_ret_marker(RetRaw, Btp, Smap),
                        al_at(Pinfo, 2),
                        xae_caps_spec_mask(
                            case al_pairp(al_at(Dvec, 0)) of
                                true -> al_car(al_at(Dvec, 0));
                                false -> nil
                            end,
                            #{},
                            true
                        )
                    ),
                    Ng = xae_env_define_global(xae_impl_fn_sym(Tname, Key, Mnm), Clo, Genv),
                    xae_t15_fill_defaults(al_cdr(Ms), Tname, Key, Submap, Btp, Ng, al_put(Tbl, al_sym(Mnm), true))
            end
    end.

%% Evaluates a Wave-T15 concrete or parameterized N-ary / associated-type `(impl ...)` declaration.
xae_t15_eval_impl(Args, Genv) ->
    Smap = xae_genv_structs(Genv),
    Isp = case al_truthy(xae_t15_impl_par_form_p(Args)) of
        true ->
            (not al_truthy(xae_impl_plain_hdr_p(al_car(Args), Smap)));
        false -> nil
    end,
    Hdr = case al_truthy(Isp) of
        true -> al_car(al_cdr(Args));
        false -> al_car(Args)
    end,
    Items = case al_truthy(Isp) of
        true -> al_cdr(al_cdr(Args));
        false -> al_cdr(Args)
    end,
    case (not ((is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xae_proper_list_p(Hdr)) andalso
        is_atom(al_car(Hdr)) andalso
        (not al_null(al_car(Hdr))))) of
        true -> xae_raise("Impl error: expected (impl (Trait Type ...) ...)");
        false ->
            Tname = string:lowercase(al_str(al_car(Hdr))),
            Trec = xae_lookup_trait(Tname, Smap),
            case (Trec =:= nil orelse Trec =:= []) of
                true -> xae_raise(("Impl error: unknown trait " ++ Tname));
                false ->
                    Tps = xae_t15_trec_tps(Trec),
                    Want = xae_proper_list_len_loop(Tps, 0),
                    Got = xae_proper_list_len_loop(al_cdr(Hdr), 0),
                    case (not (Want =:= Got)) of
                        true -> xae_raise(("Type error: trait " ++ Tname ++ " expects " ++ al_str(Want) ++ " type arguments, got " ++ al_str(Got)));
                        false -> case al_truthy(Isp) of
                            true -> xae_t15_eval_impl_par(al_car(Args), al_cdr(Hdr), Items, Trec, Tname, Smap, Genv);
                            false -> xae_t15_eval_impl_conc(al_cdr(Hdr), Items, Trec, Tname, Smap, Genv)
                        end
                    end
            end
    end.

%% Evaluates a concrete Wave-T15 impl `(impl (Trait T1 ... Tn) [:type ...] (def ...) ...)`.
% local
% -spec xae_t15_eval_impl_conc(any(), any(), any(), string(), any(), any()) -> any().
xae_t15_eval_impl_conc(Targets, Items, Trec, Tname, Smap, Genv) ->
    Tys = xae_t15_chk_conc_targets(Targets, Tname, Smap, nil),
    Key = xae_t15_tuple_key(Tys),
    Pats = xae_t15_conc_pats(Tys, nil),
    _Ov = xae_t15_chk_overlap(Pats, xae_t15r_tgt_disp(Targets), Tname, Smap),
    {values, Abs, Dfs} = xae_t15_split_impl_items(Items, nil, nil),
    Abinds = xae_t15_parse_impl_assocs(Abs, Trec, Tname, Key, #{}, Smap, #{}),
    Submap = xae_t15_build_submap(xae_t15_trec_tps(Trec), Targets, Abinds, #{}),
    _Sg = xae_t15r_chk_mp_sigs(Dfs, Trec, Tname, xae_t15r_tgt_disp(Targets), Submap, #{}, Smap),
    {values, Tbl1, G1} = xae_t15_install_impl_defs(Dfs, Trec, Tname, Key, #{}, Abinds, Genv, #{}),
    {values, Tbl2, G2} = xae_t15_fill_defaults(al_at(Trec, 2), Tname, Key, Submap, #{}, G1, Tbl1),
    _Cm = xae_impl_chk_complete(al_at(Trec, 2), Tbl2, Tname, Key),
    Sm0 = xae_genv_structs(G2),
    OldPs = al_map_get_or(Sm0, al_sym(("__impl_pats:" ++ Tname)), nil),
    Ent = al_vec([Key, Pats, nil, Abinds, Targets]),
    Pend = al_vec([Tname, Key, Targets, #{}, nil, Abinds, Trec]),
    Sm1 = al_put(al_put(al_put(al_put(Sm0, xae_impl_key(Tname, Key), Tbl2), al_sym(("__impl_pats:" ++ Tname)), al_cons(Ent, OldPs)), al_sym(("__impl_at:" ++ Tname ++ ":" ++ Key)), Abinds), '__xat_t15_pending', al_cons(Pend, al_map_get_or(Sm0, '__xat_t15_pending', nil))),
    {values, al_sym((Tname ++ ":" ++ Key)), xae_genv_with_structs(G2, Sm1)}.

%% Wraps each concrete type name as a `(conc ty)` pattern entry for overlap checking.
% local
xae_t15_conc_pats(Tys, Acc) ->
    case (not (is_list(Tys) andalso Tys =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_t15_conc_pats(al_cdr(Tys), al_cons(al_vec([conc, al_car(Tys)]), Acc))
    end.

%% Evaluates a parameterized Wave-T15 impl `(impl (tpdecl ...) (Trait P1 ... Pn) [:type ...] (def ...) ...)`.
% local
% -spec xae_t15_eval_impl_par(any(), any(), any(), any(), string(), any(), any()) -> any().
xae_t15_eval_impl_par(Tpdecls, Targets, Items, Trec, Tname, Smap, Genv) ->
    {values, Tps, Eps, Cns, _Wc} = xae_parse_fn_tparams_loop(Tpdecls, ("impl " ++ Tname), #{}, nil, nil, nil),
    case (is_list(Eps) andalso Eps =/= []) of
        true -> xae_raise(("Impl error: effect parameters are not supported in impl " ++ Tname));
        false -> case (Tps =:= nil orelse Tps =:= []) of
            true -> xae_raise(("Impl error: parameterized impl of trait " ++ Tname ++ " declares no type parameters"));
            false -> Tpset = xae_tparam_set(Tps, #{}),
            {values, Pats, _Seen} = xae_t15_parse_pat_tuple(Targets, Tpset, Tname, Smap, #{}, nil, nil),
            Key = xae_t15_pat_key(Pats, nil),
            _Ov = xae_t15_chk_overlap(Pats, xae_t15r_tgt_disp(Targets), Tname, Smap),
            _Cv = xae_impl_par_chk_cons(Cns, Tname, Key, Smap),
            {values, Abs, Dfs} = xae_t15_split_impl_items(Items, nil, nil),
            Abinds = xae_t15_parse_impl_assocs(Abs, Trec, Tname, xae_t15r_tgt_disp(Targets), Tpset, Smap, #{}),
            Submap = xae_t15_build_submap(xae_t15_trec_tps(Trec), Targets, Abinds, #{}),
            _Sg = xae_t15r_chk_mp_sigs(Dfs, Trec, Tname, xae_t15r_tgt_disp(Targets), Submap, Tpset, Smap),
            {values, Tbl1, G1} = xae_t15_install_impl_defs(Dfs, Trec, Tname, Key, Tpset, Abinds, Genv, #{}),
            {values, Tbl2, G2} = xae_t15_fill_defaults(al_at(Trec, 2), Tname, Key, Submap, Tpset, G1, Tbl1),
            _Cm = xae_impl_chk_complete(al_at(Trec, 2), Tbl2, Tname, Key),
            Sm0 = xae_genv_structs(G2),
            OldPs = al_map_get_or(Sm0, al_sym(("__impl_pats:" ++ Tname)), nil),
            Ent = al_vec([Key, Pats, Cns, Abinds, Targets]),
            Pend = al_vec([Tname, Key, Targets, Tpset, Cns, Abinds, Trec]),
            Sm1 = al_put(al_put(al_put(al_put(Sm0, xae_impl_key(Tname, Key), Tbl2), al_sym(("__impl_pats:" ++ Tname)), al_cons(Ent, OldPs)), al_sym(("__impl_at:" ++ Tname ++ ":" ++ Key)), Abinds), '__xat_t15_pending', al_cons(Pend, al_map_get_or(Sm0, '__xat_t15_pending', nil))),
            {values, al_sym((Tname ++ ":" ++ Key)), xae_genv_with_structs(G2, Sm1)}
        end
    end.

%% Runtime dispatch for multi-parameter trait methods whose trait parameters are determined by argument values.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_t15_disp_mp(any(), string(), string(), any(), any(), any(), integer()) -> any().
xae_t15_disp_mp(Trec, Tr, M, ArgVals, Smap, Genv, D) ->
    Tps = xae_t15_trec_tps(Trec),
    Mrec = xae_trait_method_rec(al_at(Trec, 2), M),
    Ps = case (Mrec =:= nil orelse Mrec =:= []) of
        true -> nil;
        false -> al_at(Mrec, 1)
    end,
    Vmap = xae_t15_rt_bind_args(Ps, ArgVals, Tps, Smap, #{}),
    Entries = al_map_get_or(Smap, al_sym(("__impl_pats:" ++ Tr)), nil),
    Hit = xae_t15_rt_find_impl(Entries, Tps, Vmap, Smap),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> xae_raise(("Type error: types " ++ xae_t15_rt_tuple_str(Tps, Vmap, Smap, nil) ++ " do not implement trait " ++ Tr));
        false ->
            Key = al_at(Hit, 0),
            Fn = maps:get(xae_impl_fn_sym(Tr, Key, M), xae_genv_bindings(Genv), nil),
            case (not al_truthy(functionp(Fn))) of
                true -> xae_raise(("Type error: impl of trait " ++ Tr ++ " for " ++ Key ++ " defines no method " ++ M));
                false -> xae_apply_tail_d(Fn, ArgVals, Genv, D)
            end
    end.

%% Maps each trait type parameter that directly types a parameter to its runtime argument value.
% local
xae_t15_rt_bind_args(Ps, Args, Tps, Smap, Acc) ->
    case ((not (is_list(Ps) andalso Ps =/= [])) orelse (not (is_list(Args) andalso Args =/= []))) of
        true -> Acc;
        false ->
            Pty = al_car(al_cdr(al_car(Ps))),
            V = al_car(Args),
            case (is_atom(Pty) andalso
                (not (Pty =:= nil orelse Pty =:= [])) andalso
                al_truthy(xae_eff_member_p(string:lowercase(al_str(Pty)), Tps))) of
                true ->
                    xae_t15_rt_bind_args(
                        al_cdr(Ps),
                        al_cdr(Args),
                        Tps,
                        Smap,
                        al_put(Acc, string:lowercase(al_str(Pty)), V)
                    );
                false -> xae_t15_rt_bind_args(al_cdr(Ps), al_cdr(Args), Tps, Smap, Acc)
            end
    end.

%% Formats runtime argument type names for a multi-parameter missing-impl diagnostic.
% local
% -spec xae_t15_rt_tuple_str(any(), any(), any(), any()) -> string().
xae_t15_rt_tuple_str(Tps, Vmap, Smap, Acc) ->
    case (not (is_list(Tps) andalso Tps =/= [])) of
        true -> ("(" ++ string_join(lists:reverse(Acc), " ") ++ ")");
        false ->
            Tp = al_car(Tps),
            xae_t15_rt_tuple_str(
                al_cdr(Tps),
                Vmap,
                Smap,
                al_cons(case maps:is_key(Tp, Vmap) of
                    true -> xae_trait_val_tyname(maps:get(Tp, Vmap, nil), Smap);
                    false -> "?"
                end, Acc)
            )
    end.

%% Scores how specifically runtime value `v` matches pattern position `pat` (-1 = no match, higher = more specific:
%% exact concrete 4 > proper list/vec/pvec/struct 3 > pair 2 > nullable `?` 1 > blanket var 0).
% local
% -spec xae_t15_rt_pos_score(any(), any(), any()) -> integer().
xae_t15_rt_pos_score(Pat, V, Smap) ->
    K = al_at(Pat, 0),
    case (K =:= var) of
        true -> 0;
        false -> case (K =:= conc) of
            true -> case (xae_trait_val_tyname(V, Smap) =:= al_at(Pat, 1)) of
                true -> 4;
                false -> -1
            end;
            false -> case (K =:= ctor) of
                true -> C = al_at(Pat, 1),
                case (C =:= "list") of
                    true -> case ((V =:= nil orelse V =:= []) orelse
                        ((is_list(V) andalso V =/= []) andalso al_truthy(xae_proper_list_p(V)))) of
                        true -> 3;
                        false -> -1
                    end;
                    false -> case (C =:= "pair") of
                        true -> case (is_list(V) andalso V =/= []) of
                            true -> 2;
                            false -> -1
                        end;
                        false -> case (C =:= "vec") of
                            true -> case al_truthy(xae_vecp(V)) of
                                true -> 3;
                                false -> -1
                            end;
                            false -> case (C =:= "pvec") of
                                true -> case (al_truthy(xae_plain_vec_p(V)) andalso al_truthy(al_vecp(V))) of
                                    true -> 3;
                                    false -> -1
                                end;
                                false -> case (C =:= "?") of
                                    true -> 1;
                                    false -> case (xae_trait_val_tyname(V, Smap) =:= C) of
                                        true -> 3;
                                        false -> -1
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> -1
            end
        end
    end.

%% Sums per-position specificity scores for an impl entry, returning -1 if any position fails to match.
% local
% -spec xae_t15_rt_entry_score(any(), any(), any(), any(), integer()) -> integer().
xae_t15_rt_entry_score(Pats, Tps, Vmap, Smap, Acc) ->
    case ((not (is_list(Pats) andalso Pats =/= [])) orelse (not (is_list(Tps) andalso Tps =/= []))) of
        true -> Acc;
        false -> case (not maps:is_key(al_car(Tps), Vmap)) of
            true -> -1;
            false -> Sc = xae_t15_rt_pos_score(al_car(Pats), maps:get(al_car(Tps), Vmap, nil), Smap),
            case (Sc < 0) of
                true -> -1;
                false -> xae_t15_rt_entry_score(al_cdr(Pats), al_cdr(Tps), Vmap, Smap, al_wrap((Acc + Sc)))
            end
        end
    end.

%% Finds the most-specific registered impl entry matching all bound argument positions of a multi-parameter call.
% local
xae_t15_rt_find_impl(Entries, Tps, Vmap, Smap) ->
    xae_t15_rt_find_best(Entries, Tps, Vmap, Smap, nil, -1).

%% Tracks the highest-scoring matching impl entry across `entries`.
% local
% -spec xae_t15_rt_find_best(any(), any(), any(), any(), any(), integer()) -> any().
xae_t15_rt_find_best(Entries, Tps, Vmap, Smap, Best, BestSc) ->
    case (not (is_list(Entries) andalso Entries =/= [])) of
        true -> Best;
        false ->
            Sc = xae_t15_rt_entry_score(al_at(al_car(Entries), 1), Tps, Vmap, Smap, 0),
            case (Sc > BestSc) of
                true -> xae_t15_rt_find_best(al_cdr(Entries), Tps, Vmap, Smap, al_car(Entries), Sc);
                false -> xae_t15_rt_find_best(al_cdr(Entries), Tps, Vmap, Smap, Best, BestSc)
            end
    end.

%% Validates `:where` constraints of a `def` header against declared traits and associated types in `smap`.
% -spec xae_t15_validate_where_cons(any(), string(), any(), any()) -> boolean().
xae_t15_validate_where_cons(Wcons, Fname, Tpset, Smap) ->
    case (not (is_list(Wcons) andalso Wcons =/= [])) of
        true -> true;
        false ->
            C = al_car(Wcons),
            case (al_at(C, 0) =:= trait) of
                true ->
                    Tr = al_at(C, 1),
                    Args = al_at(C, 2),
                    Trec = xae_lookup_trait(Tr, Smap),
                    case (Trec =:= nil orelse Trec =:= []) of
                        true -> xae_raise(("Type error: unknown trait " ++ Tr ++ " in :where of " ++ Fname));
                        false -> case (not (xae_proper_list_len_loop(Args, 0) =:= xae_proper_list_len_loop(xae_t15_trec_tps(Trec), 0))) of
                            true -> xae_raise(("Type error: trait " ++ Tr ++ " expects " ++ al_str(xae_proper_list_len_loop(xae_t15_trec_tps(Trec), 0)) ++ " type arguments, got " ++ al_str(xae_proper_list_len_loop(Args, 0))));
                            false -> xae_t15_validate_where_cons(al_cdr(Wcons), Fname, Tpset, Smap)
                        end
                    end;
                false ->
                    Anm = al_at(C, 1),
                    Arec = xae_t15_lookup_assoc(Anm, Smap),
                    case (Arec =:= nil orelse Arec =:= []) of
                        true -> xae_raise(("Type error: unknown associated type " ++ Anm ++ " in :where of " ++ Fname));
                        false -> xae_t15_validate_where_cons(al_cdr(Wcons), Fname, Tpset, Smap)
                    end
            end
    end.

%% Rejects any constrained generic header variable that appears only in `:where` or inside projection arguments.
% -spec xae_t15_chk_def_hdr_and_body(string(), any(), any(), any(), any(), any(), any(), any(), any()) -> boolean().
xae_t15_chk_def_hdr_and_body(Fname, Tps, Cns, Wcons, Params, HasRet, Rawret, Body, Smap) ->
    Ptys = xae_t15_param_tys(Params, nil),
    xae_t15_chk_hdr_det_loop(
        Tps,
        Fname,
        Ptys,
        case al_truthy(HasRet) of
            true -> Rawret;
            false -> nil
        end,
        Smap
    ).

%% Checks each header type variable is determined by parameter types or return type outside projections.
% local
% -spec xae_t15_chk_hdr_det_loop(any(), string(), any(), any(), any()) -> boolean().
xae_t15_chk_hdr_det_loop(Tps, Fname, Ptys, Rawret, Smap) ->
    case (not (is_list(Tps) andalso Tps =/= [])) of
        true -> true;
        false ->
            Tp = al_car(Tps),
            case (al_truthy(xae_t15_list_mentions_tp_p(Ptys, Tp, Smap)) orelse
                ((not (Rawret =:= nil orelse Rawret =:= [])) andalso
                    al_truthy(xae_t15_mentions_tp_outside_proj_p(Rawret, Tp, Smap)))) of
                true -> xae_t15_chk_hdr_det_loop(al_cdr(Tps), Fname, Ptys, Rawret, Smap);
                false -> xae_raise(("Type error: type parameter " ++ Tp ++ " of " ++ Fname ++ " is not determined by its parameters or result (it appears only in :where or inside projections)"))
            end
    end.

%% Fast-path gate: true only when the program contains Wave-T15 traits, `:where`, `:type`, or `record`/`!record`.
% local
% -spec xae_t15_forms_need_p(any()) -> boolean().
xae_t15_forms_need_p(Forms) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false -> case al_truthy(xae_t15_form_uses_p(al_car(Forms))) of
            true -> true;
            false -> xae_t15_forms_need_p(al_cdr(Forms))
        end
    end.

%% Bounded recursive scan for any Wave-T15 construct in one top-level form.
% local
% -spec xae_t15_form_uses_p(any()) -> boolean().
xae_t15_form_uses_p(X) ->
    case is_atom(X) of
        true -> Low = string:lowercase(al_str(X)),
        ((Low =:= "record") orelse
            (Low =:= "!record") orelse
            (Low =:= ":where") orelse
            (Low =:= ":type"));
        false -> case (is_list(X) andalso X =/= []) of
            true -> H = case (is_atom(al_car(X)) andalso (not al_null(al_car(X)))) of
                true -> string:lowercase(al_str(al_car(X)));
                false -> ""
            end,
            case ((H =:= "trait") andalso
                al_pairp(al_cdr(X)) andalso
                al_pairp(al_car(al_cdr(X))) andalso
                (xae_proper_list_len_loop(al_car(al_cdr(X)), 0) >= 3)) of
                true -> true;
                false -> case ((H =:= "quote") orelse (H =:= "quasiquote")) of
                    true -> nil;
                    false -> case xae_t15_form_uses_p(al_car(X)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xae_t15_form_uses_p(al_cdr(X))
                    end
                end
            end;
            false -> nil
        end
    end.

%% Runs the Wave-T15 static record audit and return-only trait call resolution / stamping pass.
%% Programs using no Wave-T15 features bypass this pass immediately with zero overhead.
xae_t15_static_and_rewrite(Forms, Smap) ->
    case (not al_truthy(xae_t15_forms_need_p(Forms))) of
        true -> Forms;
        false ->
            Ctx = xae_t15_collect_prog_ctx(Forms, Smap),
            _Ra = xae_t15_rec_audit_forms(Forms, Ctx),
            Rw = xae_t15_stamp_forms(Forms, Ctx, nil),
            Rw
    end.

%% Indexes traits, impls, associated-type bindings, and function signatures for the Wave-T15 static pass.
% local
xae_t15_collect_prog_ctx(Forms, Smap) ->
    xae_t15_collect_loop(Forms, Smap, #{}, #{}, #{}, #{}).

%% Spine walk collecting top-level traits, impls, and typed function signatures into `#(smap traits impls methods fsigs)`.
% local
xae_t15_collect_loop(Forms, Smap, Traits, Impls, Methods, Fsigs) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> al_vec([Smap, Traits, Impls, Methods, Fsigs]);
        false ->
            F = al_car(Forms),
            H = case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F)))) of
                true -> string:lowercase(al_str(al_car(F)));
                false -> ""
            end,
            case ((H =:= "trait") andalso
                al_pairp(al_cdr(F)) andalso
                al_pairp(al_car(al_cdr(F))) andalso
                is_atom(al_car(al_car(al_cdr(F))))) of
                true -> Tnm = string:lowercase(al_str(al_car(al_car(al_cdr(F))))),
                Tps = xae_t18b_strip_eff_syms(al_cdr(al_car(al_cdr(F)))),
                Body = al_cdr(al_cdr(F)),
                HasSup = case (is_list(Body) andalso Body =/= []) of
                    true ->
                        case al_truthy(xae_super_kw_p(al_car(Body))) of true -> al_pairp(al_cdr(Body)); false -> nil end;
                    false -> nil
                end,
                SupEs = case al_truthy(HasSup) of
                    true -> xae_super_spec_entries(al_car(al_cdr(Body)));
                    false -> nil
                end,
                Items = case al_truthy(HasSup) of
                    true -> al_cdr(al_cdr(Body));
                    false -> Body
                end,
                Amap = xae_t15_scan_trait_assocs(Items, #{}),
                Ms = xae_t15_scan_trait_ms(Items, Tnm, Tps, Amap, nil),
                Dflts = xae_t15_scan_trait_dflts(Items, nil),
                Mm2 = xae_t15_reg_method_sigs(Ms, Tnm, Methods),
                xae_t15_collect_loop(
                    al_cdr(Forms),
                    Smap,
                    al_put(Traits, Tnm, al_vec([Tnm, Tps, Ms, SupEs, Dflts])),
                    Impls,
                    Mm2,
                    Fsigs
                );
                false -> case ((H =:= "impl") andalso al_pairp(al_cdr(F))) of
                    true -> Ni = xae_t15_scan_impl_rec(xae_t15r_chk_rec_targets(al_cdr(F), Smap), Smap, Impls),
                    xae_t15_collect_loop(al_cdr(Forms), Smap, Traits, Ni, Methods, Fsigs);
                    false -> case (((H =:= "struct") orelse (H =:= "defstruct")) andalso al_pairp(al_cdr(F))) of
                        true -> xae_t15_collect_loop(
                            al_cdr(Forms),
                            xae_t15r_reg_struct(F, xae_t18b_reg_struct_ctor(F, Smap)),
                            Traits,
                            Impls,
                            Methods,
                            Fsigs
                        );
                        false -> case ((H =:= "data") andalso al_pairp(al_cdr(F))) of
                            true -> xae_t15_collect_loop(al_cdr(Forms), xae_t15_reg_data_form(F, Smap), Traits, Impls, Methods, Fsigs);
                            false -> case (al_truthy(xae_impl_def_head_p(
                                    case (is_list(F) andalso F =/= []) of
                                        true -> al_car(F);
                                        false -> nil
                                    end
                                )) andalso
                                al_pairp(al_cdr(F)) andalso
                                al_pairp(al_cdr(al_cdr(F)))) of
                                true -> Hinfo = xae_parse_fn_hdr(al_car(al_cdr(F))),
                                Fnm = string:lowercase(al_str(al_at(Hinfo, 0))),
                                Ptys = xae_t15_param_tys(al_nth(2, F), nil),
                                After = al_cdr(al_cdr(al_cdr(F))),
                                Rty = case al_truthy(xae_return_arrow_p(After)) of
                                    true -> al_car(al_cdr(After));
                                    false -> nil
                                end,
                                xae_t15_collect_loop(
                                    al_cdr(Forms),
                                    Smap,
                                    Traits,
                                    Impls,
                                    Methods,
                                    al_put(Fsigs, Fnm, al_vec([Fnm, al_at(Hinfo, 1), Ptys, Rty, al_vec_get_or(Hinfo, 6, nil), F, al_at(Hinfo, 5)]))
                                );
                                false -> xae_t15_collect_loop(al_cdr(Forms), Smap, Traits, Impls, Methods, Fsigs)
                            end
                        end
                    end
                end
            end
    end.

%% Collects lowercase associated-type names declared by `(:type Name ...)` in a raw trait body.
% local
xae_t15_scan_trait_assocs(Items, Acc) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> Acc;
        false ->
            It = al_car(Items),
            xae_t15_scan_trait_assocs(
                al_cdr(Items),
                case (al_truthy(xae_t15_assoc_form_p(It)) andalso
                    al_pairp(al_cdr(It)) andalso
                    is_atom(al_car(al_cdr(It))) andalso
                    (not al_null(al_car(al_cdr(It))))) of
                    true -> al_put(Acc, string:lowercase(al_str(al_car(al_cdr(It)))), true);
                    false -> Acc
                end
            )
    end.

%% Lowercases a list of symbols into strings.
% local
xae_t15_syms_low(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_t15_syms_low(
                al_cdr(Xs),
                case (is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs)))) of
                    true -> al_cons(string:lowercase(al_str(al_car(Xs))), Acc);
                    false -> Acc
                end
            )
    end.

%% Extracts lightweight `#(mname ptys ret)` method descriptors from raw trait body items, expanding bare assocs.
% local
% -spec xae_t15_scan_trait_ms(any(), string(), any(), any(), any()) -> any().
xae_t15_scan_trait_ms(Items, Tnm, Tps, Amap, Acc) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Items),
            case al_truthy(xae_t15_assoc_form_p(It)) of
                true -> xae_t15_scan_trait_ms(al_cdr(Items), Tnm, Tps, Amap, Acc);
                false -> case ((is_list(It) andalso It =/= []) andalso
                    al_truthy(xae_impl_def_head_p(al_car(It))) andalso
                    al_pairp(al_cdr(It)) andalso
                    al_pairp(al_cdr(al_cdr(It)))) of
                    true -> Mlow = string:lowercase(al_str(al_car(al_cdr(It)))),
                    Ptys = xae_t15_expand_bare_assoc_list(xae_t15_param_tys(al_nth(2, It), nil), Amap, Tps, nil),
                    After = al_cdr(al_cdr(al_cdr(It))),
                    Rty = case al_truthy(xae_return_arrow_p(After)) of
                        true -> xae_t15_expand_bare_assoc(al_car(al_cdr(After)), Amap, Tps);
                        false -> nil
                    end,
                    xae_t15_scan_trait_ms(al_cdr(Items), Tnm, Tps, Amap, al_cons(al_vec([Mlow, Ptys, Rty]), Acc));
                    false -> case ((is_list(It) andalso It =/= []) andalso
                        is_atom(al_car(It)) andalso
                        (not al_null(al_car(It))) andalso
                        al_pairp(al_cdr(It))) of
                        true -> Mlow_1 = string:lowercase(al_str(al_car(It))),
                        Ptys_1 = xae_t15_expand_bare_assoc_list(xae_t15_param_tys(al_car(al_cdr(It)), nil), Amap, Tps, nil),
                        After_1 = al_cdr(al_cdr(It)),
                        Rty_1 = case al_truthy(xae_return_arrow_p(After_1)) of
                            true -> xae_t15_expand_bare_assoc(al_car(al_cdr(After_1)), Amap, Tps);
                            false -> nil
                        end,
                        xae_t15_scan_trait_ms(al_cdr(Items), Tnm, Tps, Amap, al_cons(al_vec([Mlow_1, Ptys_1, Rty_1]), Acc));
                        false -> xae_t15_scan_trait_ms(al_cdr(Items), Tnm, Tps, Amap, Acc)
                    end
                end
            end
    end.

%% Collects raw default `(def ...)` method forms from a trait's body items for impl-time stamping.
% local
xae_t15_scan_trait_dflts(Items, Acc) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Items),
            xae_t15_scan_trait_dflts(
                al_cdr(Items),
                case ((is_list(It) andalso It =/= []) andalso al_truthy(xae_impl_def_head_p(al_car(It)))) of
                    true -> al_cons(It, Acc);
                    false -> Acc
                end
            )
    end.

%% Registers each method descriptor under its lowercase method name in `methods`.
% local
% -spec xae_t15_reg_method_sigs(any(), string(), any()) -> any().
xae_t15_reg_method_sigs(Ms, Tnm, Methods) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> Methods;
        false ->
            M = al_car(Ms),
            xae_t15_reg_method_sigs(
                al_cdr(Ms),
                Tnm,
                al_put(Methods, al_at(M, 0), al_vec([Tnm, al_at(M, 0), al_at(M, 1), al_at(M, 2)]))
            )
    end.

%% Indexes one raw `(impl ...)` form into `impls` under its lowercase trait name, recording its exact impl tyvar set.
% local
xae_t15_scan_impl_rec(Args, Smap, Impls) ->
    Isp = xae_t15_impl_par_form_p(Args),
    Hdr = case al_truthy(Isp) of
        true -> al_car(al_cdr(Args));
        false -> al_car(Args)
    end,
    Items = case al_truthy(Isp) of
        true -> al_cdr(al_cdr(Args));
        false -> al_cdr(Args)
    end,
    Itpset = case al_truthy(Isp) of
        true -> xae_mod_cs_tp_set(al_car(Args), #{});
        false -> #{}
    end,
    case (not ((is_list(Hdr) andalso Hdr =/= []) andalso
        is_atom(al_car(Hdr)) andalso
        (not al_null(al_car(Hdr))))) of
        true -> Impls;
        false ->
            Tnm = string:lowercase(al_str(al_car(Hdr))),
            Targs = xae_t18b_strip_eff_args(al_cdr(Hdr)),
            Abinds = xae_t15_scan_assoc_binds(Items, #{}),
            Key = xae_t15_raw_impl_key(Targs, Itpset, nil),
            Old = al_map_get_or(Impls, Tnm, nil),
            al_put(Impls, Tnm, al_cons(al_vec([Key, Targs, Isp, Abinds, Itpset]), Old))
    end.

%% Computes the canonical key string for a scanned impl target tuple (matching `xae-t15-eval-impl` exactly).
% local
% -spec xae_t15_raw_impl_key(any(), any(), any()) -> string().
xae_t15_raw_impl_key(Targs, Itpset, Acc) ->
    case ((Acc =:= nil orelse Acc =:= []) andalso
        (is_list(Targs) andalso Targs =/= []) andalso
        al_null(al_cdr(Targs)) andalso
        al_pairp(al_car(Targs)) andalso
        is_atom(al_car(al_car(Targs)))) of
        true -> string:lowercase(al_str(al_car(al_car(Targs))));
        false -> case (not (is_list(Targs) andalso Targs =/= [])) of
            true -> xae_t15_tuple_key(lists:reverse(Acc));
            false -> A = al_car(Targs),
            xae_t15_raw_impl_key(
                al_cdr(Targs),
                Itpset,
                al_cons(case ((is_list(A) andalso A =/= []) andalso is_atom(al_car(A))) of
                    true -> ("(" ++ string:lowercase(al_str(al_car(A))) ++ ")");
                    false -> case (is_atom(A) andalso (not (A =:= nil orelse A =:= []))) of
                        true -> Low = string:lowercase(al_str(A)),
                        case maps:is_key(Low, Itpset) of
                            true -> "_";
                            false -> Low
                        end;
                        false -> "_"
                    end
                end, Acc)
            )
        end
    end.

%% Extracts `(:type Name T)` bindings from raw impl items into a lowercase map.
% local
xae_t15_scan_assoc_binds(Items, Acc) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> Acc;
        false ->
            It = al_car(Items),
            case (al_truthy(xae_t15_assoc_form_p(It)) andalso
                (xae_proper_list_len_loop(It, 0) =:= 3) andalso
                is_atom(al_car(al_cdr(It)))) of
                true ->
                    xae_t15_scan_assoc_binds(
                        al_cdr(Items),
                        al_put(Acc, string:lowercase(al_str(al_car(al_cdr(It)))), al_nth(2, It))
                    );
                false -> xae_t15_scan_assoc_binds(al_cdr(Items), Acc)
            end
    end.

%% Audits top-level forms for Feature B structural record typing rules (R-list and Section 4.8 diagnostics).
% local
% -spec xae_t15_rec_audit_forms(any(), any()) -> boolean().
xae_t15_rec_audit_forms(Forms, Ctx) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> true;
        false ->
            xae_t15_rec_audit_top(al_car(Forms), Ctx),
            xae_t15_rec_audit_forms(al_cdr(Forms), Ctx)
    end.

%% Audits one top-level form under an empty local type environment.
% local
% -spec xae_t15_rec_audit_top(any(), any()) -> boolean().
xae_t15_rec_audit_top(F, Ctx) ->
    case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F))))) of
        true ->
            xae_t15_rec_expr_ty(F, #{}, nil, Ctx),
            true;
        false ->
            H = string:lowercase(al_str(al_car(F))),
            case ((H =:= "type") orelse
                (H =:= "struct") orelse
                (H =:= "defstruct") orelse
                (H =:= "data") orelse
                (H =:= "trait")) of
                true -> true;
                false -> case (H =:= "impl") of
                    true -> Isp = xae_t15_impl_par_form_p(al_cdr(F)),
                    Items = case al_truthy(Isp) of
                        true -> al_cdr(al_cdr(al_cdr(F)));
                        false -> al_cdr(al_cdr(F))
                    end,
                    xae_t15_rec_audit_impl_items(
                        Items,
                        xae_t15r_ctx_ivs(
                            Ctx,
                            case al_truthy(Isp) of
                                true -> al_car(al_cdr(F));
                                false -> nil
                            end
                        )
                    );
                    false -> case al_truthy(xae_impl_def_head_p(al_car(F))) of
                        true -> xae_t15_rec_audit_def(F, Ctx);
                        false -> xae_t15_rec_expr_ty(F, #{}, nil, Ctx),
                        true
                    end
                end
            end
    end.

%% Audits method bodies inside an `impl` form.
% local
% -spec xae_t15_rec_audit_impl_items(any(), any()) -> boolean().
xae_t15_rec_audit_impl_items(Items, Ctx) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> true;
        false ->
            case (al_pairp(al_car(Items)) andalso al_truthy(xae_impl_def_head_p(al_car(al_car(Items))))) of
                true -> xae_t15_rec_audit_def(al_car(Items), Ctx);
                false -> true
            end,
            xae_t15_rec_audit_impl_items(al_cdr(Items), Ctx)
    end.

%% Converts a surface type expression into a lightweight static record/map/scalar descriptor.
%% Records become `#(rec closed fields-map rowvar rigidp)`; maps become `#(map k v)`; unknown/any is `'any`.
% local
xae_t15_static_ty(Texpr, Smap, Tpset) ->
    case (Texpr =:= nil orelse Texpr =:= []) of
        true -> any;
        false ->
            Et = xae_expand_type(Texpr, Smap, Tpset, #{}, #{}),
            case al_truthy(xae_t15_record_form_p(Et)) of
                true -> R = xae_t15_parse_record(Et),
                Fmap = xae_t15_fields_to_map(al_at(R, 1), Smap, Tpset, #{}),
                al_vec([rec, al_at(R, 0), Fmap, al_at(R, 2), true]);
                false -> case ((is_list(Et) andalso Et =/= []) andalso is_atom(al_car(Et)) andalso (not al_null(al_car(Et)))) of
                    true -> Hs = xae_unbang_type_str(al_car(Et)),
                    case al_truthy(xae_t12_refine_p(Et, Smap, Tpset)) of
                        true -> xae_t15_static_ty(al_car(Et), Smap, Tpset);
                        false -> case ((Hs =:= "map") andalso (xae_proper_list_len_loop(al_cdr(Et), 0) =:= 2)) of
                            true -> al_vec([
                                map,
                                xae_t15_static_ty(al_car(al_cdr(Et)), Smap, Tpset),
                                xae_t15_static_ty(al_nth(2, Et), Smap, Tpset)
                            ]);
                            false -> case ((Hs =:= "list") orelse (Hs =:= "vec") orelse (Hs =:= "pvec")) of
                                true -> al_vec([
                                    cont,
                                    Hs,
                                    case al_pairp(al_cdr(Et)) of
                                        true -> xae_t15_static_ty(al_car(al_cdr(Et)), Smap, Tpset);
                                        false -> any
                                    end
                                ]);
                                false -> case (Hs =:= "?") of
                                    true -> al_vec([
                                        opt,
                                        case al_pairp(al_cdr(Et)) of
                                            true -> xae_t15_static_ty(al_car(al_cdr(Et)), Smap, Tpset);
                                            false -> any
                                        end
                                    ]);
                                    false -> case ((Hs =:= "fn") orelse (Hs =:= "function")) of
                                        true -> al_vec([fn, ((xae_proper_list_len_loop(al_cdr(Et), 0) =:= 3) andalso (not al_null(al_nth(3, Et))))]);
                                        false -> any
                                    end
                                end
                            end
                        end
                    end;
                    false -> case is_atom(Et) of
                        true -> S = string:lowercase(al_str(Et)),
                        case (S =:= "map") of
                            true -> 'bare-map';
                            false -> case (S =:= "any") of
                                true -> any;
                                false -> case ((S =:= "i64") orelse
                                    (S =:= "int") orelse
                                    (S =:= "f64") orelse
                                    (S =:= "num") orelse
                                    (S =:= "str") orelse
                                    (S =:= "bool") orelse
                                    (S =:= "sym")) of
                                    true -> S;
                                    false -> any
                                end
                            end
                        end;
                        false -> any
                    end
                end
            end
    end.

%% Builds a key -> `#(optp fty)` map from parsed record field records.
% local
xae_t15_fields_to_map(Fields, Smap, Tpset, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Acc;
        false ->
            F = al_car(Fields),
            xae_t15_fields_to_map(
                al_cdr(Fields),
                Smap,
                Tpset,
                al_put(Acc, al_at(F, 0), al_vec([al_at(F, 1), xae_t15_static_ty(al_at(F, 2), Smap, Tpset)]))
            )
    end.

%% True when `st` is a static record type `#(rec ...)`.
% local
% -spec xae_t15_rec_ty_p(any()) -> boolean().
xae_t15_rec_ty_p(St) ->
    ((is_tuple(St) andalso element(1, St) =:= al_vec) andalso
        (al_len(St) >= 5) andalso
        (al_at(St, 0) =:= rec)).

%% True when `st` (or any field of `st`) carries a definite function effect claim (`!pure`, `!io`, ...).
% local
% -spec xae_t15_ty_has_eff_claim_p(any()) -> boolean().
xae_t15_ty_has_eff_claim_p(St) ->
    case ((is_tuple(St) andalso element(1, St) =:= al_vec) andalso (al_at(St, 0) =:= fn)) of
        true -> al_at(St, 1);
        false -> case al_truthy(xae_t15_rec_ty_p(St)) of
            true -> xae_t15_rec_fields_have_eff_p(maps:keys(al_at(St, 2)), al_at(St, 2));
            false -> nil
        end
    end.

%% Checks whether any field in a record's field map has an effect claim.
% local
% -spec xae_t15_rec_fields_have_eff_p(any(), any()) -> boolean().
xae_t15_rec_fields_have_eff_p(Ks, Fmap) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(xae_t15_ty_has_eff_claim_p(al_at(maps:get(al_car(Ks), Fmap, nil), 1))) of
            true -> true;
            false -> xae_t15_rec_fields_have_eff_p(al_cdr(Ks), Fmap)
        end
    end.

%% True when `st` is a container `(list ...)` / `(vec ...)` / `(pvec ...)` / `(map K V)` containing a record type.
% local
% -spec xae_t15_nested_rec_cont_p(any()) -> boolean().
xae_t15_nested_rec_cont_p(St) ->
    case ((is_tuple(St) andalso element(1, St) =:= al_vec) andalso (al_at(St, 0) =:= cont)) of
        true -> case xae_t15_rec_ty_p(al_at(St, 2)) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                xae_t15_nested_rec_cont_p(al_at(St, 2))
        end;
        false -> case ((is_tuple(St) andalso element(1, St) =:= al_vec) andalso (al_at(St, 0) =:= map)) of
            true -> case xae_t15_rec_ty_p(al_at(St, 2)) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xae_t15_nested_rec_cont_p(al_at(St, 2))
            end;
            false -> nil
        end
    end.

%% Formats declared keys of a record field map as `:a, :b, :c`.
% local
% -spec xae_t15_declared_keys_str(any()) -> string().
xae_t15_declared_keys_str(Fmap) ->
    string_join(maps:keys(Fmap), ", ").

%% Checks whether static type `act` flows into expected type `exp` (`ctx-kind` is `'let`, `'setq`, or `'boundary`).
% local
% -spec xae_t15_chk_flow(any(), any(), atom()) -> boolean().
xae_t15_chk_flow(Act, Exp, CtxKind) ->
    case ((Exp =:= nil orelse Exp =:= []) orelse (Exp =:= any)) of
        true -> true;
        false -> case al_truthy(xae_t15_nested_rec_cont_p(Exp)) of
            true -> case ((Act =:= any) orelse (Act =:= 'bare-map')) of
                true -> xae_raise("Type error: cannot cast an untyped value into a container holding a record");
                false -> true
            end;
            false -> case al_truthy(xae_t15_rec_ty_p(Exp)) of
                true -> case al_truthy(xae_t15_rec_ty_p(Act)) of
                    true -> xae_t15_chk_rec_sub(Act, Exp);
                    false -> case ((is_tuple(Act) andalso element(1, Act) =:= al_vec) andalso (al_at(Act, 0) =:= map)) of
                        true -> xae_raise("Type error: (map ...) does not prove the keys of (record ...)");
                        false -> case ((Act =:= any) orelse (Act =:= 'bare-map')) of
                            true -> case ((CtxKind =:= 'let') orelse (CtxKind =:= setq) orelse (CtxKind =:= bind)) of
                                true -> xae_raise(("Type error: cannot cast an untyped value into (record ...) at a " ++ xae_t15r_binder_word(CtxKind) ++ "; pass it through a typed function parameter"));
                                false -> case (not al_null(al_at(Exp, 3))) of
                                    true -> xae_raise("Type error: cannot cast an untyped value into a record with a named row variable");
                                    false -> case al_truthy(xae_t15_ty_has_eff_claim_p(Exp)) of
                                        true -> xae_raise("Type error: cannot cast an untyped value into (record ...), whose fields make an effect claim");
                                        false -> true
                                    end
                                end
                            end;
                            false -> xae_raise("Type error: expected (record ...)")
                        end
                    end
                end;
                false -> case (is_list(Act) andalso is_list(Exp)) of
                    true -> case ((Act =:= Exp) orelse
                        ((Act =:= "i64") andalso ((Exp =:= "int") orelse (Exp =:= "num"))) orelse
                        ((Act =:= "int") andalso (Exp =:= "num")) orelse
                        ((Act =:= "f64") andalso (Exp =:= "num"))) of
                        true -> true;
                        false -> xae_raise(("Type error: expected " ++ Exp ++ ", got " ++ Act))
                    end;
                    false -> true
                end
            end
        end
    end.

%% Checks record subtyping `act <: exp` per Section 4.3 (closed/open, required/optional, field covariance), raising
%% the first failure in the compiler's order (`xa-gtrec-why-rr`): optional-for-required, missing or open-ambiguous keys,
%% extra keys of a closed expectation, an open actual into a closed expectation, then field types.
% local
% -spec xae_t15_chk_rec_sub(any(), any()) -> boolean().
xae_t15_chk_rec_sub(Act, Exp) ->
    ACl = al_at(Act, 1),
    AFm = al_at(Act, 2),
    ECl = al_at(Exp, 1),
    EFm = al_at(Exp, 2),
    xae_t15r_chk_optreq(maps:keys(EFm), AFm, EFm),
    xae_t15r_chk_missing(maps:keys(EFm), ACl, AFm, EFm),
    case al_truthy(ECl) of
        true -> xae_t15_chk_rec_no_extra(maps:keys(AFm), EFm);
        false -> true
    end,
    case (al_truthy(ECl) andalso (not al_truthy(ACl))) of
        true -> xae_raise("Type error: open record does not fit a closed record");
        false -> true
    end,
    xae_t15_chk_rec_exp_keys(maps:keys(EFm), ACl, AFm, EFm).

%% Checks every expected key against actual record `a-fm` (requiredness, optional absent-on-open, field types).
% local
% -spec xae_t15_chk_rec_exp_keys(any(), any(), any(), any()) -> boolean().
xae_t15_chk_rec_exp_keys(Ks, ACl, AFm, EFm) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false ->
            K = al_car(Ks),
            Ef = maps:get(K, EFm, nil),
            EOpt = al_at(Ef, 0),
            ETy = al_at(Ef, 1),
            Af = maps:get(K, AFm, nil),
            case (Af =:= nil orelse Af =:= []) of
                true -> case (not al_truthy(EOpt)) of
                    true -> xae_raise(("Type error: record is missing required key " ++ K));
                    false -> case (not al_truthy(ACl)) of
                        true -> xae_raise(("Type error: open record may hold key " ++ K ++ " at another type"));
                        false -> xae_t15_chk_rec_exp_keys(al_cdr(Ks), ACl, AFm, EFm)
                    end
                end;
                false -> case (al_truthy(al_at(Af, 0)) andalso (not al_truthy(EOpt))) of
                    true -> xae_raise(("Type error: optional record key " ++ K ++ " cannot satisfy required key " ++ K));
                    false -> begin
                        Aty = al_at(Af, 1),
                        case (is_list(Aty) andalso
                            is_list(ETy) andalso
                            (not ((Aty =:= ETy) orelse
                                ((Aty =:= "i64") andalso ((ETy =:= "int") orelse (ETy =:= "num"))) orelse
                                ((Aty =:= "int") andalso (ETy =:= "num")) orelse
                                ((Aty =:= "f64") andalso (ETy =:= "num"))))) of
                            true -> xae_raise(("Type error: record key " ++ K ++ " expects " ++ ETy ++ ", got " ++ Aty));
                            false -> xae_t15_chk_flow(Aty, ETy, boundary)
                        end
                    end,
                    xae_t15_chk_rec_exp_keys(al_cdr(Ks), ACl, AFm, EFm)
                end
            end
    end.

%% Rejects any extra key present in `a-fm` that is not declared in closed expected record `e-fm`.
% local
% -spec xae_t15_chk_rec_no_extra(any(), any()) -> boolean().
xae_t15_chk_rec_no_extra(Ks, EFm) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case (not maps:is_key(al_car(Ks), EFm)) of
            true -> xae_raise(("Type error: closed record does not accept key " ++ al_car(Ks)));
            false -> xae_t15_chk_rec_no_extra(al_cdr(Ks), EFm)
        end
    end.

%% Extracts a lowercase keyword string from a quoted literal key `':kw`, or nil if not a literal keyword.
% local
xae_t15_lit_kw(E) ->
    case ((is_list(E) andalso E =/= []) andalso
        is_atom(al_car(E)) andalso
        (string:lowercase(al_str(al_car(E))) =:= "quote") andalso
        al_pairp(al_cdr(E)) andalso
        al_null(al_cdr(al_cdr(E))) andalso
        is_atom(al_car(al_cdr(E))) andalso
        (not al_null(al_car(al_cdr(E))))) of
        true ->
            Ks = string:lowercase(al_str(al_car(al_cdr(E)))),
            case al_truthy(xae_t15_kw_sym_p(Ks)) of
                true -> Ks;
                false -> nil
            end;
        false -> nil
    end.

%% Infers a closed literal-mode record type for `(map ':k1 v1 ... ':kn vn)` when all keys are distinct quoted keywords.
% local
xae_t15_infer_map_lit(Args, Env, Want, Ctx) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> 'bare-map';
        false ->
            xae_t15_infer_map_lit_loop(
                Args,
                Env,
                case al_truthy(xae_t15_rec_ty_p(Want)) of
                    true -> al_at(Want, 2);
                    false -> nil
                end,
                Ctx,
                #{}
            )
    end.

%% Walks key/value pairs of a `map` literal, building a literal-mode record field map or falling back to `'bare-map`.
% local
xae_t15_infer_map_lit_loop(Args, Env, Wfmap, Ctx, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_vec([rec, true, Acc, nil, nil]);
        false -> case (not al_pairp(al_cdr(Args))) of
            true -> 'bare-map';
            false -> K = xae_t15_lit_kw(al_car(Args)),
            case ((K =:= nil orelse K =:= []) orelse maps:is_key(K, Acc)) of
                true -> 'bare-map';
                false ->
                    Fwant = case ((not (Wfmap =:= nil orelse Wfmap =:= [])) andalso maps:is_key(K, Wfmap)) of
                        true -> al_at(maps:get(K, Wfmap, nil), 1);
                        false -> nil
                    end,
                    Vty = xae_t15_rec_expr_ty(al_car(al_cdr(Args)), Env, Fwant, Ctx),
                    xae_t15_infer_map_lit_loop(
                        al_cdr(al_cdr(Args)),
                        Env,
                        Wfmap,
                        Ctx,
                        al_put(Acc, K, al_vec([nil, Vty]))
                    )
            end
        end
    end.

%% Audits one `def` form's body with its declared parameter types and expected return type.
% local
% -spec xae_t15_rec_audit_def(any(), any()) -> boolean().
xae_t15_rec_audit_def(F, Ctx) ->
    Smap = al_at(Ctx, 0),
    Hinfo = xae_parse_fn_hdr(al_car(al_cdr(F))),
    Tpset = xae_t15r_def_tpset(al_at(Hinfo, 2), Ctx),
    Ps = al_nth(2, F),
    Env0 = xae_t15_bind_rec_params(Ps, Smap, Tpset, #{}),
    After = al_cdr(al_cdr(al_cdr(F))),
    HasRet = xae_return_arrow_p(After),
    Want = case al_truthy(HasRet) of
        true -> xae_t15_static_ty(al_car(al_cdr(After)), Smap, Tpset);
        false -> nil
    end,
    After1 = case al_truthy(HasRet) of
        true -> al_cdr(al_cdr(After));
        false -> After
    end,
    Rem = case ((is_list(After1) andalso After1 =/= []) andalso
        al_pairp(al_cdr(After1)) andalso
        al_truthy(xae_trait_cap_form_p(al_car(After1)))) of
        true -> al_cdr(After1);
        false -> After1
    end,
    Cinfo = xae_split_contracts_loop(Rem, nil, nil, nil),
    Body = al_at(Cinfo, 3),
    begin
        Bty = xae_t15_rec_seq_ty(Body, Env0, Want, Ctx),
        case (al_truthy(xae_t15_rec_ty_p(Want)) andalso al_truthy(xae_t15_rec_ty_p(Bty))) of
            true -> xae_t15_chk_flow(Bty, Want, boundary);
            false -> xae_t15r_chk_rigid_ret(Want, Body, Env0, Tpset, Ctx)
        end
    end,
    true.

%% Records `vn -> rty` (or deletes `vn` when `rty` is nil) in the shadow-safe raw-type map stored inside `env`.
% local
% -spec xae_t15_env_put_raw(any(), string(), any()) -> any().
xae_t15_env_put_raw(Env, Vn, Rty) ->
    Re = al_map_get_or(Env, '__raw_env', #{}),
    al_put(Env, '__raw_env', case (Rty =:= nil orelse Rty =:= []) of
    true -> maps:remove(Vn, Re);
    false -> al_put(Re, Vn, Rty)
end).

%% Binds parameter static types and declared raw surface types from `((x T) ...)` into `env`.
% local
xae_t15_bind_rec_params(Ps, Smap, Tpset, Env) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Env;
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso
                is_atom(al_car(P)) andalso
                (not al_null(al_car(P))) andalso
                al_pairp(al_cdr(P))) of
                true ->
                    Vn = string:lowercase(al_str(al_car(P))),
                    xae_t15_bind_rec_params(
                        al_cdr(Ps),
                        Smap,
                        Tpset,
                        xae_t15_env_put_raw(
                            al_put(Env, Vn, xae_t15_static_ty(al_car(al_cdr(P)), Smap, Tpset)),
                            Vn,
                            al_car(al_cdr(P))
                        )
                    );
                false ->
                    xae_t15_bind_rec_params(
                        al_cdr(Ps),
                        Smap,
                        Tpset,
                        case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                            true ->
                                Vn_1 = string:lowercase(al_str(P)),
                                xae_t15_env_put_raw(al_put(Env, Vn_1, any), Vn_1, nil);
                            false -> Env
                        end
                    )
            end
    end.

%% Audits a sequence of expressions, threading expected type `want` only to the final expression.
% local
xae_t15_rec_seq_ty(Es, Env, Want, Ctx) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> any;
        false -> case al_null(al_cdr(Es)) of
            true -> xae_t15_rec_expr_ty(al_car(Es), Env, Want, Ctx);
            false -> xae_t15_rec_expr_ty(al_car(Es), Env, nil, Ctx),
            xae_t15_rec_seq_ty(al_cdr(Es), Env, Want, Ctx)
        end
    end.

%% Detects `(has r ':k)` / `(map-has r ':k)` on a local record binder `r`, returning `(r-name . key-str)` or nil.
% local
xae_t15_has_cond_pair(C, Env) ->
    case ((is_list(C) andalso C =/= []) andalso
        (xae_proper_list_len_loop(C, 0) =:= 3) andalso
        is_atom(al_car(C)) andalso
        al_truthy(begin
            H = string:lowercase(al_str(al_car(C))),
            ((H =:= "has") orelse (H =:= "map-has"))
        end) andalso
        is_atom(al_car(al_cdr(C))) andalso
        (not al_null(al_car(al_cdr(C))))) of
        true ->
            Rn = string:lowercase(al_str(al_car(al_cdr(C)))),
            Rt = al_map_get_or(Env, Rn, any),
            Ks = xae_t15_lit_kw(al_nth(2, C)),
            case (al_truthy(xae_t15_rec_ty_p(Rt)) andalso
                (not (Ks =:= nil orelse Ks =:= [])) andalso
                maps:is_key(Ks, al_at(Rt, 2))) of
                true -> al_cons(Rn, Ks);
                false -> nil
            end;
        false -> nil
    end.

%% Narrows optional key `ks` on local record binder `rn` to required inside the true branch of `(if (has r ':k) ...)`.
% local
xae_t15_narrow_has_env(Pair, Env) ->
    case (Pair =:= nil orelse Pair =:= []) of
        true -> Env;
        false ->
            Rn = al_car(Pair),
            Ks = al_cdr(Pair),
            Rt = maps:get(Rn, Env, nil),
            Fmap = al_at(Rt, 2),
            Fld = maps:get(Ks, Fmap, nil),
            al_put(Env, Rn, al_vec([
    rec,
    al_at(Rt, 1),
    al_put(Fmap, Ks, al_vec([nil, al_at(Fld, 1)])),
    al_at(Rt, 3),
    al_at(Rt, 4)
]))
    end.

%% Audits one expression for structural record rules, returning its lightweight static type.
% local
xae_t15_rec_expr_ty(E, Env, Want, Ctx) ->
    case (E =:= nil orelse E =:= []) of
        true -> "bool";
        false -> case (E =:= true) of
            true -> "bool";
            false -> case is_list(E) of
                true -> "str";
                false -> case is_float(E) of
                    true -> "f64";
                    false -> case is_number(E) of
                        true -> case al_truthy(xae_fix61p(E)) of
                            true -> "i64";
                            false -> "int"
                        end;
                        false -> case is_atom(E) of
                            true -> al_map_get_or(Env, string:lowercase(al_str(E)), any);
                            false -> case (not ((is_list(E) andalso E =/= []) andalso
                                al_truthy(xae_proper_list_p(E)) andalso
                                is_atom(al_car(E)) andalso
                                (not al_null(al_car(E))))) of
                                true -> any;
                                false -> H = string:lowercase(al_str(al_car(E))),
                                Args = al_cdr(E),
                                case (H =:= "quote") of
                                    true -> "sym";
                                    false -> case (H =:= "pack-dyn") of
                                        true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                            true -> xae_t15_rec_expr_ty(al_car(al_cdr(Args)), Env, nil, Ctx);
                                            false -> any
                                        end,
                                        any;
                                        false -> case ((H =:= "quasiquote") orelse (H =:= "__xa_vec_lit")) of
                                            true -> any;
                                            false -> case (H =:= "map") of
                                                true -> Lt = xae_t15_infer_map_lit(Args, Env, Want, Ctx),
                                                case (al_truthy(xae_t15_rec_ty_p(Want)) andalso al_truthy(xae_t15_rec_ty_p(Lt))) of
                                                    true ->
                                                        xae_t15_chk_flow(Lt, Want, boundary),
                                                        Lt;
                                                    false -> Lt
                                                end;
                                                false -> case ((H =:= "let") orelse (H =:= "let*") orelse (H =:= "par-let")) of
                                                    true -> case (is_list(Args) andalso Args =/= []) of
                                                        true ->
                                                            Env2 = xae_t15_rec_let_bnds(al_car(Args), Env, Env, (H =:= "let*"), Ctx),
                                                            xae_t15_rec_seq_ty(al_cdr(Args), Env2, Want, Ctx);
                                                        false -> any
                                                    end;
                                                    false -> case ((H =:= "bind") orelse (H =:= "mv-let")) of
                                                        true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                            true ->
                                                                Vs = al_car(Args),
                                                                Prod = al_car(al_cdr(Args)),
                                                                Ptys = xae_t15_rec_mv_prod_tys(Prod, Env, Ctx),
                                                                Env2_1 = xae_t15_rec_bind_vars(Vs, Ptys, Env, Ctx),
                                                                xae_t15_rec_seq_ty(al_cdr(al_cdr(Args)), Env2_1, Want, Ctx);
                                                            false -> any
                                                        end;
                                                        false -> case (H =:= "setq") of
                                                            true -> case (xae_proper_list_len_loop(Args, 0) =:= 2) of
                                                                true ->
                                                                    Vn = case is_atom(al_car(Args)) of
                                                                        true -> string:lowercase(al_str(al_car(Args)));
                                                                        false -> ""
                                                                    end,
                                                                    Vt = al_map_get_or(Env, Vn, any),
                                                                    Rt = xae_t15_rec_expr_ty(al_car(al_cdr(Args)), Env, Vt, Ctx),
                                                                    case al_truthy(xae_t15_rec_ty_p(Vt)) of
                                                                        true -> xae_t15_chk_flow(Rt, Vt, setq);
                                                                        false -> true
                                                                    end,
                                                                    Rt;
                                                                false -> any
                                                            end;
                                                            false -> case (H =:= "if") of
                                                                true -> case (xae_proper_list_len_loop(Args, 0) >= 2) of
                                                                    true ->
                                                                        _C = xae_t15_rec_expr_ty(al_car(Args), Env, nil, Ctx),
                                                                        Hp = xae_t15_has_cond_pair(al_car(Args), Env),
                                                                        TTy = xae_t15_rec_expr_ty(al_car(al_cdr(Args)), xae_t15_narrow_has_env(Hp, Env), Want, Ctx),
                                                                        ETy = case al_pairp(al_cdr(al_cdr(Args))) of
                                                                            true -> xae_t15_rec_expr_ty(al_nth(2, Args), Env, Want, Ctx);
                                                                            false -> "bool"
                                                                        end,
                                                                        case (TTy =:= ETy) of
                                                                            true -> TTy;
                                                                            false -> any
                                                                        end;
                                                                    false -> any
                                                                end;
                                                                false -> case (H =:= "progn") of
                                                                    true -> xae_t15_rec_seq_ty(Args, Env, Want, Ctx);
                                                                    false -> case ((H =:= "get") orelse (H =:= "map-get")) of
                                                                        true -> xae_t15_rec_op_get(Args, Env, Ctx);
                                                                        false -> case ((H =:= "get-or") orelse (H =:= "map-get-or")) of
                                                                            true -> xae_t15_rec_op_get_or(Args, Env, Ctx);
                                                                            false -> case ((H =:= "put") orelse (H =:= "map-put")) of
                                                                                true -> xae_t15_rec_op_put(Args, Env, Ctx);
                                                                                false -> case ((H =:= "del") orelse (H =:= "map-del")) of
                                                                                    true -> xae_t15_rec_op_del(Args, Env, Ctx);
                                                                                    false -> case (H =:= "map-merge") of
                                                                                        true -> xae_t15_rec_op_merge(Args, Env, Ctx);
                                                                                        false -> case ((H =:= "has") orelse (H =:= "map-has")) of
                                                                                            true -> xae_t15_rec_walk_args(Args, Env, Ctx),
                                                                                            "bool";
                                                                                            false -> case ((H =:= "len") orelse (H =:= "map-len")) of
                                                                                                true -> xae_t15_rec_walk_args(Args, Env, Ctx),
                                                                                                "i64";
                                                                                                false -> case (((H =:= "list") orelse (H =:= "vec") orelse (H =:= "pvec")) andalso
                                                                                                    (is_tuple(Want) andalso element(1, Want) =:= al_vec) andalso
                                                                                                    (al_at(Want, 0) =:= cont) andalso
                                                                                                    (al_at(Want, 1) =:= H) andalso
                                                                                                    al_truthy(xae_t15_rec_ty_p(al_at(Want, 2))) andalso
                                                                                                    al_truthy(xae_t15_builtin_head_p(H, Env, Ctx))) of
                                                                                                    true -> xae_t15_rec_cont_lit(Args, Env, Want, Ctx);
                                                                                                    false -> case al_truthy(xae_t15r_static_hook_p(H, Env, Ctx)) of
                                                                                                        true -> xae_t15r_static_hook(H, Args, Env, Ctx);
                                                                                                        false -> xae_t15_rec_audit_call(H, Args, Env, Ctx)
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

%% True when a call head names the builtin itself: neither a local binding nor a user definition shadows it.
% local
% -spec xae_t15_builtin_head_p(string(), any(), any()) -> boolean().
xae_t15_builtin_head_p(H, Env, Ctx) ->
    ((not maps:is_key(H, Env)) andalso (not maps:is_key(H, al_at(Ctx, 4)))).

%% A `(list e ...)` / `(vec ...)` / `(pvec ...)` literal checked against an expected container of records: every
%% element must itself be a record that flows into the element type (as the compiler's bidirectional check reads
%% it), giving the expected container type; any untyped element leaves the literal untyped (`'any`), which the
%% caller's container flow check then rejects.
% local
xae_t15_rec_cont_lit(Args, Env, Want, Ctx) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> Want;
        false -> Aty = xae_t15_rec_expr_ty(al_car(Args), Env, al_at(Want, 2), Ctx),
        case al_truthy(xae_t15_rec_ty_p(Aty)) of
            true ->
                xae_t15_chk_flow(Aty, al_at(Want, 2), boundary),
                xae_t15_rec_cont_lit(al_cdr(Args), Env, Want, Ctx);
            false ->
                xae_t15_rec_walk_args(al_cdr(Args), Env, Ctx),
                any
        end
    end.

%% Infers per-slot static types for a `bind`/`mv-let` producer (`(values e1 e2 ...)` or single expression).
% local
xae_t15_rec_mv_prod_tys(Prod, Env, Ctx) ->
    case ((is_list(Prod) andalso Prod =/= []) andalso
        is_atom(al_car(Prod)) andalso
        (string:lowercase(al_str(al_car(Prod))) =:= "values")) of
        true -> xae_t15_rec_expr_list_tys(al_cdr(Prod), Env, Ctx, nil);
        false -> [xae_t15_rec_expr_ty(Prod, Env, nil, Ctx)]
    end.

%% Audits a list of expressions returning their static types in order.
% local
xae_t15_rec_expr_list_tys(Es, Env, Ctx, Acc) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_t15_rec_expr_list_tys(
                al_cdr(Es),
                Env,
                Ctx,
                al_cons(xae_t15_rec_expr_ty(al_car(Es), Env, nil, Ctx), Acc)
            )
    end.

%% Checks each `bind`/`mv-let` binder against its producer slot type using `'let` (no-unguarded-cast) context.
% local
xae_t15_rec_bind_vars(Vs, Ptys, Env, Ctx) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Env;
        false ->
            V = al_car(Vs),
            Pty = case (is_list(Ptys) andalso Ptys =/= []) of
                true -> al_car(Ptys);
                false -> any
            end,
            RestPtys = case (is_list(Ptys) andalso Ptys =/= []) of
                true -> al_cdr(Ptys);
                false -> nil
            end,
            case ((is_list(V) andalso V =/= []) andalso is_atom(al_car(V)) andalso al_pairp(al_cdr(V))) of
                true ->
                    Vn = string:lowercase(al_str(al_car(V))),
                    Want = xae_t15_static_ty(al_car(al_cdr(V)), al_at(Ctx, 0), #{}),
                    xae_t15_chk_flow(Pty, Want, bind),
                    xae_t15_rec_bind_vars(
                        al_cdr(Vs),
                        RestPtys,
                        xae_t15_env_put_raw(al_put(Env, Vn, Want), Vn, al_car(al_cdr(V))),
                        Ctx
                    );
                false ->
                    Vn_1 = case (is_atom(V) andalso (not (V =:= nil orelse V =:= []))) of
                        true -> string:lowercase(al_str(V));
                        false -> ""
                    end,
                    xae_t15_rec_bind_vars(
                        al_cdr(Vs),
                        RestPtys,
                        case (Vn_1 =:= "") of
                            true -> Env;
                            false -> xae_t15_env_put_raw(al_put(Env, Vn_1, Pty), Vn_1, nil)
                        end,
                        Ctx
                    )
            end
    end.

%% Audits `let`/`let*`/`par-let` binders, enforcing the Section 4.3 no-unguarded-cast rule on typed record binders.
% local
% -spec xae_t15_rec_let_bnds(any(), any(), any(), boolean(), any()) -> any().
xae_t15_rec_let_bnds(Bnds, Outer, Cur, IsStar, Ctx) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> Cur;
        false ->
            B = al_car(Bnds),
            RhsEnv = case al_truthy(IsStar) of
                true -> Cur;
                false -> Outer
            end,
            case (not ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)))) of
                true -> xae_t15_rec_let_bnds(al_cdr(Bnds), Outer, Cur, IsStar, Ctx);
                false ->
                    Lhs = al_car(B),
                    Rhs = al_car(al_cdr(B)),
                    case ((is_list(Lhs) andalso Lhs =/= []) andalso is_atom(al_car(Lhs)) andalso al_pairp(al_cdr(Lhs))) of
                        true ->
                            Vn = string:lowercase(al_str(al_car(Lhs))),
                            Want = xae_t15_static_ty(al_car(al_cdr(Lhs)), al_at(Ctx, 0), #{}),
                            Rty = xae_t15_rec_expr_ty(Rhs, RhsEnv, Want, Ctx),
                            xae_t15_chk_flow(Rty, Want, 'let'),
                            xae_t15_rec_let_bnds(
                                al_cdr(Bnds),
                                Outer,
                                xae_t15_env_put_raw(al_put(Cur, Vn, Want), Vn, al_car(al_cdr(Lhs))),
                                IsStar,
                                Ctx
                            );
                        false ->
                            Vn_1 = case is_atom(Lhs) of
                                true -> string:lowercase(al_str(Lhs));
                                false -> ""
                            end,
                            Rty_1 = xae_t15_rec_expr_ty(Rhs, RhsEnv, nil, Ctx),
                            RawTy = case (Vn_1 =:= "") of
                                true -> nil;
                                false -> xae_t15_infer_raw_ty(Rhs, al_map_get_or(RhsEnv, '__raw_env', #{}), Ctx)
                            end,
                            xae_t15_rec_let_bnds(
                                al_cdr(Bnds),
                                Outer,
                                case (Vn_1 =:= "") of
                                    true -> Cur;
                                    false -> xae_t15_env_put_raw(al_put(Cur, Vn_1, Rty_1), Vn_1, RawTy)
                                end,
                                IsStar,
                                Ctx
                            )
                    end
            end
    end.

%% Audits `(get r k)` / `(map-get r k)` on rigid and literal record types.
% local
xae_t15_rec_op_get(Args, Env, Ctx) ->
    case (not (xae_proper_list_len_loop(Args, 0) =:= 2)) of
        true -> any;
        false ->
            Rt = xae_t15_rec_expr_ty(al_car(Args), Env, nil, Ctx),
            K = xae_t15_lit_kw(al_car(al_cdr(Args))),
            case (al_truthy(xae_t15_rec_ty_p(Rt)) andalso (not (K =:= nil orelse K =:= []))) of
                true ->
                    Fmap = al_at(Rt, 2),
                    case maps:is_key(K, Fmap) of
                        true -> Fld = maps:get(K, Fmap, nil),
                        case al_truthy(al_at(Fld, 0)) of
                            true -> al_vec([opt, al_at(Fld, 1)]);
                            false -> al_at(Fld, 1)
                        end;
                        false -> case al_truthy(al_at(Rt, 4)) of
                            true -> xae_raise(("Type error: record has no key " ++ K ++ " (declared keys: " ++ xae_t15_declared_keys_str(Fmap) ++ ")"));
                            false -> "bool"
                        end
                    end;
                false -> any
            end
    end.

%% Audits `(get-or r k d)` / `(map-get-or r k d)` on rigid and literal record types.
% local
xae_t15_rec_op_get_or(Args, Env, Ctx) ->
    case (not (xae_proper_list_len_loop(Args, 0) =:= 3)) of
        true -> any;
        false ->
            Rt = xae_t15_rec_expr_ty(al_car(Args), Env, nil, Ctx),
            K = xae_t15_lit_kw(al_car(al_cdr(Args))),
            Dty = xae_t15_rec_expr_ty(al_nth(2, Args), Env, nil, Ctx),
            case (al_truthy(xae_t15_rec_ty_p(Rt)) andalso (not (K =:= nil orelse K =:= []))) of
                true ->
                    Fmap = al_at(Rt, 2),
                    case maps:is_key(K, Fmap) of
                        true -> Fty = al_at(maps:get(K, Fmap, nil), 1),
                        case ((not al_null(al_nth(2, Args))) andalso
                            is_list(Fty) andalso
                            is_list(Dty) andalso
                            (not (Fty =:= Dty))) of
                            true -> xae_raise(("Type error: default for record key " ++ K ++ " expects " ++ Fty ++ ", got " ++ Dty));
                            false -> Fty
                        end;
                        false -> case al_truthy(al_at(Rt, 4)) of
                            true -> xae_raise(("Type error: record has no key " ++ K ++ " (declared keys: " ++ xae_t15_declared_keys_str(Fmap) ++ ")"));
                            false -> Dty
                        end
                    end;
                false -> any
            end
    end.

%% Audits `(put r k v)` / `(map-put r k v)` on rigid and literal record types.
% local
xae_t15_rec_op_put(Args, Env, Ctx) ->
    case (not (xae_proper_list_len_loop(Args, 0) =:= 3)) of
        true -> any;
        false ->
            Rt = xae_t15_rec_expr_ty(al_car(Args), Env, nil, Ctx),
            K = xae_t15_lit_kw(al_car(al_cdr(Args))),
            Vty = xae_t15_rec_expr_ty(al_nth(2, Args), Env, nil, Ctx),
            case (al_truthy(xae_t15_rec_ty_p(Rt)) andalso (not (K =:= nil orelse K =:= []))) of
                true ->
                    Fmap = al_at(Rt, 2),
                    case maps:is_key(K, Fmap) of
                        true -> Fty = al_at(maps:get(K, Fmap, nil), 1),
                        case al_truthy(al_at(Rt, 4)) of
                            true ->
                                case (is_list(Fty) andalso is_list(Vty) andalso (not (Fty =:= Vty))) of
                                    true -> xae_raise(("Type error: record key " ++ K ++ " expects " ++ Fty ++ ", got " ++ Vty));
                                    false -> xae_t15_chk_flow(Vty, Fty, boundary)
                                end,
                                Rt;
                            false -> al_vec([rec, al_at(Rt, 1), al_put(Fmap, K, al_vec([nil, Vty])), al_at(Rt, 3), nil])
                        end;
                        false -> case al_truthy(al_at(Rt, 4)) of
                            true -> xae_raise(("Type error: record has no key " ++ K ++ " (declared keys: " ++ xae_t15_declared_keys_str(Fmap) ++ ")"));
                            false -> al_vec([rec, al_at(Rt, 1), al_put(Fmap, K, al_vec([nil, Vty])), al_at(Rt, 3), nil])
                        end
                    end;
                false -> any
            end
    end.

%% Audits `(del r k)` / `(map-del r k)` on rigid and literal record types, rejecting deletion of required rigid keys.
% local
xae_t15_rec_op_del(Args, Env, Ctx) ->
    case (not (xae_proper_list_len_loop(Args, 0) =:= 2)) of
        true -> any;
        false ->
            Rt = xae_t15_rec_expr_ty(al_car(Args), Env, nil, Ctx),
            K = xae_t15_lit_kw(al_car(al_cdr(Args))),
            case (al_truthy(xae_t15_rec_ty_p(Rt)) andalso (not (K =:= nil orelse K =:= []))) of
                true ->
                    Fmap = al_at(Rt, 2),
                    case (not maps:is_key(K, Fmap)) of
                        true -> case al_truthy(al_at(Rt, 4)) of
                            true -> xae_raise(("Type error: record has no key " ++ K ++ " (declared keys: " ++ xae_t15_declared_keys_str(Fmap) ++ ")"));
                            false -> Rt
                        end;
                        false -> case (al_truthy(al_at(Rt, 4)) andalso (not al_truthy(al_at(maps:get(K, Fmap, nil), 0)))) of
                            true -> xae_raise(("Type error: cannot delete required record key " ++ K));
                            false -> case al_truthy(al_at(Rt, 4)) of
                                true -> Rt;
                                false -> al_vec([rec, al_at(Rt, 1), maps:remove(K, Fmap), al_at(Rt, 3), nil])
                            end
                        end
                    end;
                false -> any
            end
    end.

%% Audits `(map-merge r1 r2)` on two closed records per Section 4.4.
% local
xae_t15_rec_op_merge(Args, Env, Ctx) ->
    case (not (xae_proper_list_len_loop(Args, 0) =:= 2)) of
        true -> any;
        false ->
            R1 = xae_t15_rec_expr_ty(al_car(Args), Env, nil, Ctx),
            R2 = xae_t15_rec_expr_ty(al_car(al_cdr(Args)), Env, nil, Ctx),
            case (al_truthy(xae_t15_rec_ty_p(R1)) andalso
                al_truthy(xae_t15_rec_ty_p(R2)) andalso
                al_truthy(al_at(R1, 1)) andalso
                al_truthy(al_at(R2, 1))) of
                true ->
                    al_vec([
                        rec,
                        true,
                        xae_t15_merge_fmaps(maps:keys(al_at(R2, 2)), al_at(R1, 2), al_at(R2, 2)),
                        nil,
                        case al_truthy(al_at(R1, 4)) of true -> al_at(R2, 4); false -> nil end
                    ]);
                false -> 'bare-map'
            end
    end.

%% Merges two closed record field maps with right-hand precedence for required keys and join for optional right keys.
% local
xae_t15_merge_fmaps(Ks, F1, F2) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> F1;
        false ->
            K = al_car(Ks),
            Fld2 = maps:get(K, F2, nil),
            case ((not maps:is_key(K, F1)) orelse (not al_truthy(al_at(Fld2, 0)))) of
                true -> xae_t15_merge_fmaps(al_cdr(Ks), al_put(F1, K, Fld2), F2);
                false ->
                    Fld1 = maps:get(K, F1, nil),
                    Opt = case al_truthy(al_at(Fld1, 0)) of true -> al_at(Fld2, 0); false -> nil end,
                    Ty = case (al_at(Fld1, 1) =:= al_at(Fld2, 1)) of
                        true -> al_at(Fld1, 1);
                        false -> any
                    end,
                    xae_t15_merge_fmaps(al_cdr(Ks), al_put(F1, K, al_vec([Opt, Ty])), F2)
            end
    end.

%% Walks argument expressions without expecting a specific record type.
% local
xae_t15_rec_walk_args(Args, Env, Ctx) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> true;
        false ->
            xae_t15_rec_expr_ty(al_car(Args), Env, nil, Ctx),
            xae_t15_rec_walk_args(al_cdr(Args), Env, Ctx)
    end.

%% Removes bound keys of `binds` from `tpset`, leaving only still-open variables (such as row variables).
% local
xae_t15_rem_tpset(Tpset, Binds) ->
    xae_t15_rem_keys(maps:keys(Binds), Tpset).

%% Deletes each key of `ks` from map `m`.
% local
xae_t15_rem_keys(Ks, M) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> M;
        false -> xae_t15_rem_keys(al_cdr(Ks), maps:remove(al_car(Ks), M))
    end.

%% Audits a call to a known top-level function or trait method, substituting type vars and associated-type
%% projections in formal parameter and return types before checking record flows and instantiating row variables.
% local
% -spec xae_t15_rec_audit_call(string(), any(), any(), any()) -> any().
xae_t15_rec_audit_call(H, Args, Env, Ctx) ->
    case maps:is_key(H, Env) of
        true ->
            xae_t15_rec_walk_args(Args, Env, Ctx),
            any;
        false ->
            Smap = al_at(Ctx, 0),
            Renv = al_map_get_or(Env, '__raw_env', #{}),
            Sig = maps:get(H, al_at(Ctx, 4), nil),
            Msig = case (Sig =:= nil orelse Sig =:= []) of
                true -> maps:get(H, al_at(Ctx, 3), nil);
                false -> nil
            end,
            case (not (Sig =:= nil orelse Sig =:= [])) of
                true -> Tps = al_at(Sig, 1),
                Tpset = xae_tparam_set(Tps, #{}),
                Ptys = al_at(Sig, 2),
                RtyRaw = al_at(Sig, 3),
                case (not (is_list(Tps) andalso Tps =/= [])) of
                    true ->
                        Rmap = xae_t15_rec_audit_call_args(Args, Ptys, Env, Smap, Tpset, Ctx, #{}),
                        Rty = xae_t15_static_ty(RtyRaw, Smap, Tpset),
                        xae_t15_subst_row_ret(Rty, Rmap);
                    false ->
                        Atys = xae_t15_infer_arg_tys(Args, Renv, Ctx, nil),
                        {values, _Ok, B1} = xae_t15_match_ty_list(Ptys, Atys, Tpset, Smap, #{}),
                        Ptys2 = case (al_len(B1) > 0) of
                            true -> xae_t15_subst_proj_list(Ptys, B1, Ctx, 0, nil);
                            false -> Ptys
                        end,
                        Rty2 = case ((not (RtyRaw =:= nil orelse RtyRaw =:= [])) andalso (al_len(B1) > 0)) of
                            true -> xae_t15_subst_and_proj(RtyRaw, B1, Ctx, 0);
                            false -> RtyRaw
                        end,
                        Tpset2 = xae_t15_rem_tpset(Tpset, B1),
                        Rmap_1 = xae_t15_rec_audit_call_args(Args, Ptys2, Env, Smap, Tpset2, Ctx, #{}),
                        Rty_1 = xae_t15_static_ty(Rty2, Smap, Tpset2),
                        xae_t15_subst_row_ret(Rty_1, Rmap_1)
                end;
                false -> case (not (Msig =:= nil orelse Msig =:= [])) of
                    true -> Trec = maps:get(al_at(Msig, 0), al_at(Ctx, 1), nil),
                    Tps_1 = case (Trec =:= nil orelse Trec =:= []) of
                        true -> nil;
                        false -> al_at(Trec, 1)
                    end,
                    Tpset_1 = xae_tparam_set(Tps_1, #{}),
                    Ptys_1 = al_at(Msig, 2),
                    RtyRaw_1 = al_at(Msig, 3),
                    Atys_1 = xae_t15_infer_arg_tys(Args, Renv, Ctx, nil),
                    {values, _Ok_1, B1_1} = xae_t15_match_ty_list(Ptys_1, Atys_1, Tpset_1, Smap, #{}),
                    Ptys2_1 = case (al_len(B1_1) > 0) of
                        true -> xae_t15_subst_proj_list(Ptys_1, B1_1, Ctx, 0, nil);
                        false -> Ptys_1
                    end,
                    Rty2_1 = case ((not (RtyRaw_1 =:= nil orelse RtyRaw_1 =:= [])) andalso (al_len(B1_1) > 0)) of
                        true -> xae_t15_subst_and_proj(RtyRaw_1, B1_1, Ctx, 0);
                        false -> RtyRaw_1
                    end,
                    Tpset2_1 = xae_t15_rem_tpset(Tpset_1, B1_1),
                    xae_t15_rec_audit_call_args(Args, Ptys2_1, Env, Smap, Tpset2_1, Ctx, #{}),
                    xae_t15_static_ty(Rty2_1, Smap, Tpset2_1);
                    false -> xae_t15_rec_walk_args(Args, Env, Ctx),
                    any
                end
            end
    end.

%% Collects fields of `a-fm` not declared in `e-fm` into a row binding `#(closed rem-fmap)` for row variable `rvar`.
% local
xae_t15_row_rem_fields(Ks, AFm, EFm, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xae_t15_row_rem_fields(
                al_cdr(Ks),
                AFm,
                EFm,
                case maps:is_key(K, EFm) of
                    true -> Acc;
                    false -> al_put(Acc, K, maps:get(K, AFm, nil))
                end
            )
    end.

%% Instantiates a row variable on a record return type from `rmap`, reconstructing the caller's exact record shape.
% local
xae_t15_subst_row_ret(Rty, Rmap) ->
    case (al_truthy(xae_t15_rec_ty_p(Rty)) andalso
        (not al_null(al_at(Rty, 3))) andalso
        maps:is_key(al_at(Rty, 3), Rmap)) of
        true ->
            Rb = maps:get(al_at(Rty, 3), Rmap, nil),
            RCl = al_at(Rb, 0),
            RFm = al_at(Rb, 1),
            Merged = xae_t15_add_row_fields(maps:keys(RFm), RFm, al_at(Rty, 2)),
            al_vec([rec, RCl, Merged, nil, al_at(Rty, 4)]);
        false -> Rty
    end.

%% Copies disjoint row fields `r-fm` into declared output record field map `out-fm`.
% local
xae_t15_add_row_fields(Ks, RFm, OutFm) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> OutFm;
        false ->
            K = al_car(Ks),
            xae_t15_add_row_fields(
                al_cdr(Ks),
                RFm,
                case maps:is_key(K, OutFm) of
                    true -> OutFm;
                    false -> al_put(OutFm, K, maps:get(K, RFm, nil))
                end
            )
    end.

%% Checks each actual argument against its formal parameter static type and records row variable bindings in `rmap`.
% local
xae_t15_rec_audit_call_args(Args, Ptys, Env, Smap, Tpset, Ctx, Rmap) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> Rmap;
        false ->
            Want = case (is_list(Ptys) andalso Ptys =/= []) of
                true -> xae_t15_static_ty(al_car(Ptys), Smap, Tpset);
                false -> nil
            end,
            Aty = xae_t15_rec_expr_ty(al_car(Args), Env, Want, Ctx),
            _Ok = case (not (Want =:= nil orelse Want =:= [])) of
                true -> xae_t15_chk_flow(Aty, Want, boundary);
                false -> true
            end,
            Rmap2 = case (al_truthy(xae_t15_rec_ty_p(Want)) andalso
                (not al_null(al_at(Want, 3))) andalso
                al_truthy(xae_t15_rec_ty_p(Aty))) of
                true ->
                    al_put(Rmap, al_at(Want, 3), al_vec([
    al_at(Aty, 1),
    xae_t15_row_rem_fields(maps:keys(al_at(Aty, 2)), al_at(Aty, 2), al_at(Want, 2), #{})
]));
                false -> Rmap
            end,
            xae_t15_rec_audit_call_args(
                al_cdr(Args),
                case (is_list(Ptys) andalso Ptys =/= []) of
                    true -> al_cdr(Ptys);
                    false -> nil
                end,
                Env,
                Smap,
                Tpset,
                Ctx,
                Rmap2
            )
    end.

%% Walks top-level forms stamping resolved multi-parameter / return-only trait calls with their `__xae_b_impl:` helper.
% local
xae_t15_stamp_forms(Forms, Ctx, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_t15_stamp_forms(al_cdr(Forms), Ctx, al_cons(xae_t15_stamp_top(al_car(Forms), Ctx), Acc))
    end.

%% Stamps calls inside one top-level form (skipping type/trait declarations and rewriting def/impl bodies).
% local
xae_t15_stamp_top(F, Ctx) ->
    case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F))))) of
        true -> xae_t15_stamp_expr(F, #{}, nil, nil, Ctx);
        false ->
            H = string:lowercase(al_str(al_car(F))),
            case ((H =:= "type") orelse
                (H =:= "struct") orelse
                (H =:= "defstruct") orelse
                (H =:= "data") orelse
                (H =:= "trait")) of
                true -> F;
                false -> case (H =:= "impl") of
                    true -> Isp = xae_t15_impl_par_form_p(al_cdr(F)),
                    HdrPart = case al_truthy(Isp) of
                        true -> [al_car(F), al_car(al_cdr(F)), al_nth(2, F)];
                        false -> [al_car(F), al_car(al_cdr(F))]
                    end,
                    Ihdr = case al_truthy(Isp) of
                        true -> al_nth(2, F);
                        false -> al_car(al_cdr(F))
                    end,
                    Items = case al_truthy(Isp) of
                        true -> al_cdr(al_cdr(al_cdr(F)));
                        false -> al_cdr(al_cdr(F))
                    end,
                    Dflts = case (not al_truthy(Isp)) of
                        true -> xae_t15_impl_synth_dflts(Ihdr, Items, Ctx);
                        false -> nil
                    end,
                    case al_truthy(Isp) of
                        true -> F;
                        false -> (HdrPart ++ xae_t15_stamp_impl_items((Items ++ Dflts), Ctx, nil))
                    end;
                    false -> case al_truthy(xae_impl_def_head_p(al_car(F))) of
                        true -> xae_t15_stamp_def(F, Ctx);
                        false -> xae_t15_stamp_expr(F, #{}, nil, nil, Ctx)
                    end
                end
            end
    end.

%% Synthesizes stamped concrete default methods omitted by a concrete multi-parameter impl (e.g. Bijection).
% local
xae_t15_impl_synth_dflts(Ihdr, Items, Ctx) ->
    case (not ((is_list(Ihdr) andalso Ihdr =/= []) andalso
        is_atom(al_car(Ihdr)) andalso
        (not al_null(al_car(Ihdr))))) of
        true -> nil;
        false ->
            Tnm = string:lowercase(al_str(al_car(Ihdr))),
            Trec = maps:get(Tnm, al_at(Ctx, 1), nil),
            case ((Trec =:= nil orelse Trec =:= []) orelse
                (not al_pairp(al_cdr(al_at(Trec, 1)))) orelse
                al_null(al_at(Trec, 4))) of
                true -> nil;
                false ->
                    Tps = al_at(Trec, 1),
                    Submap = xae_t15_build_submap(Tps, al_cdr(Ihdr), xae_t15_scan_assoc_binds(Items, #{}), #{}),
                    Scope = xae_t15_subst_supers(al_at(Trec, 3), Submap, nil),
                    Defined = xae_t15_impl_def_names(Items, #{}),
                    xae_t15_synth_dflts_loop(al_at(Trec, 4), Defined, Submap, Scope, Ctx, nil)
            end
    end.

%% Collects lowercase names of `def` members already present in an impl body.
% local
xae_t15_impl_def_names(Items, Acc) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> Acc;
        false ->
            It = al_car(Items),
            xae_t15_impl_def_names(
                al_cdr(Items),
                case ((is_list(It) andalso It =/= []) andalso
                    al_truthy(xae_impl_def_head_p(al_car(It))) andalso
                    al_pairp(al_cdr(It)) andalso
                    is_atom(al_car(al_cdr(It)))) of
                    true -> al_put(Acc, string:lowercase(al_str(al_car(al_cdr(It)))), true);
                    false -> Acc
                end
            )
    end.

%% Substitutes target types into a trait's `:super` specs to build concrete in-scope `(trait name args)` entries.
% local
xae_t15_subst_supers(Sups, Submap, Acc) ->
    case (not (is_list(Sups) andalso Sups =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            S = al_car(Sups),
            case ((is_list(S) andalso S =/= []) andalso is_atom(al_car(S))) of
                true ->
                    xae_t15_subst_supers(
                        al_cdr(Sups),
                        Submap,
                        al_cons(al_vec([
                            trait,
                            string:lowercase(al_str(al_car(S))),
                            xae_t15_subst_many_list(al_cdr(S), Submap, nil)
                        ]), Acc)
                    );
                false -> xae_t15_subst_supers(al_cdr(Sups), Submap, Acc)
            end
    end.

%% Instantiates each omitted default method with concrete parameter/return types and stamped body.
% local
xae_t15_synth_dflts_loop(Dflts, Defined, Submap, Scope, Ctx, Acc) ->
    case (not (is_list(Dflts) andalso Dflts =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Dflts),
            Mnm = string:lowercase(al_str(al_car(al_cdr(D)))),
            case maps:is_key(Mnm, Defined) of
                true -> xae_t15_synth_dflts_loop(al_cdr(Dflts), Defined, Submap, Scope, Ctx, Acc);
                false ->
                    Ps = xae_t15_subst_param_specs(al_nth(2, D), Submap, nil),
                    After = al_cdr(al_cdr(al_cdr(D))),
                    HasRet = xae_return_arrow_p(After),
                    Ret = case al_truthy(HasRet) of
                        true -> xae_t15_subst_many(al_car(al_cdr(After)), Submap);
                        false -> nil
                    end,
                    Body = case al_truthy(HasRet) of
                        true -> al_cdr(al_cdr(After));
                        false -> After
                    end,
                    Env0 = xae_t15_stamp_bind_params(Ps, #{}),
                    Sbody = xae_t15_stamp_seq(Body, Env0, Ret, Scope, Ctx, nil),
                    Nd = [al_car(D) | [al_car(al_cdr(D)) | al_cons(Ps, case al_truthy(HasRet) of
    true -> ['->' | al_cons(Ret, Sbody)];
    false -> Sbody
end)]],
                    xae_t15_synth_dflts_loop(al_cdr(Dflts), Defined, Submap, Scope, Ctx, al_cons(Nd, Acc))
            end
    end.

%% Substitutes type variables inside a `((x T) ...)` parameter list without renaming parameter identifiers.
% local
xae_t15_subst_param_specs(Ps, Submap, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xae_t15_subst_param_specs(
                al_cdr(Ps),
                Submap,
                al_cons(case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                    true -> [al_car(P), xae_t15_subst_many(al_car(al_cdr(P)), Submap)];
                    false -> P
                end, Acc)
            )
    end.

%% Splits raw `(requires ...)` / `(ensures ...)` / `(decreases ...)` contract forms without stripping their heads.
% local
xae_t15_split_raw_contracts(Forms, Cacc) ->
    case ((is_list(Forms) andalso Forms =/= []) andalso
        al_pairp(al_cdr(Forms)) andalso
        al_pairp(al_car(Forms)) andalso
        is_atom(al_car(al_car(Forms))) andalso
        al_truthy(begin
            H = string:lowercase(al_str(al_car(al_car(Forms)))),
            ((H =:= "requires") orelse (H =:= "ensures") orelse (H =:= "decreases"))
        end)) of
        true -> xae_t15_split_raw_contracts(al_cdr(Forms), al_cons(al_car(Forms), Cacc));
        false -> {values, lists:reverse(Cacc), Forms}
    end.

%% Stamps calls inside each `def` member of an `impl` form.
% local
xae_t15_stamp_impl_items(Items, Ctx, Acc) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Items),
            xae_t15_stamp_impl_items(
                al_cdr(Items),
                Ctx,
                al_cons(case ((is_list(It) andalso It =/= []) andalso al_truthy(xae_impl_def_head_p(al_car(It)))) of
                    true -> xae_t15_stamp_def(It, Ctx);
                    false -> It
                end, Acc)
            )
    end.

%% Stamps calls inside a `def` body using its parameter types and declared return type as `" ?want"`,
%% preserving all `(requires ...)` / `(ensures ...)` / `(decreases ...)` contract wrappers intact.
% local
xae_t15_stamp_def(F, Ctx) ->
    Hinfo = xae_parse_fn_hdr(al_car(al_cdr(F))),
    Tps = al_at(Hinfo, 1),
    Wcons = al_vec_get_or(Hinfo, 6, nil),
    Ps = al_nth(2, F),
    Env0 = xae_t15_stamp_bind_params(Ps, #{}),
    After = al_cdr(al_cdr(al_cdr(F))),
    HasRet = xae_return_arrow_p(After),
    Want = case al_truthy(HasRet) of
        true -> al_car(al_cdr(After));
        false -> nil
    end,
    After1 = case al_truthy(HasRet) of
        true -> al_cdr(al_cdr(After));
        false -> After
    end,
    HasCap = case (is_list(After1) andalso After1 =/= []) of
        true ->
            case al_pairp(al_cdr(After1)) of true -> xae_trait_cap_form_p(al_car(After1)); false -> nil end;
        false -> nil
    end,
    Rem = case al_truthy(HasCap) of
        true -> al_cdr(After1);
        false -> After1
    end,
    case (is_list(Tps) andalso Tps =/= []) of
        true -> F;
        false ->
            {values, RawCtrs, Body} = xae_t15_split_raw_contracts(Rem, nil),
            Nbody = xae_t15_stamp_seq(Body, Env0, Want, Wcons, Ctx, nil),
            Tail = (RawCtrs ++ Nbody),
            Tail2 = case al_truthy(HasCap) of
                true -> al_cons(al_car(After1), Tail);
                false -> Tail
            end,
            Tail3 = case al_truthy(HasRet) of
                true -> [al_car(After) | al_cons(Want, Tail2)];
                false -> Tail2
            end,
            [al_car(F) | [al_car(al_cdr(F)) | al_cons(Ps, Tail3)]]
    end.

%% Binds parameter raw surface type expressions into `env` (mapping untyped params to nil so they still shadow globals).
% local
xae_t15_stamp_bind_params(Ps, Env) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Env;
        false ->
            P = al_car(Ps),
            case al_truthy(xae_rest_marker_p(P)) of
                true -> xae_t15_stamp_bind_params(al_cdr(Ps), Env);
                false -> case ((is_list(P) andalso P =/= []) andalso
                    is_atom(al_car(P)) andalso
                    (not al_null(al_car(P))) andalso
                    al_pairp(al_cdr(P))) of
                    true -> xae_t15_stamp_bind_params(
                        al_cdr(Ps),
                        al_put(Env, string:lowercase(al_str(al_car(P))), al_car(al_cdr(P)))
                    );
                    false -> case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                        true -> xae_t15_stamp_bind_params(al_cdr(Ps), al_put(Env, string:lowercase(al_str(P)), nil));
                        false -> xae_t15_stamp_bind_params(al_cdr(Ps), Env)
                    end
                end
            end
    end.

%% Threads expected type `want` through a sequence of expressions.
% local
xae_t15_stamp_seq(Es, Env, Want, Scope, Ctx, Acc) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Es)) of
            true -> lists:reverse(al_cons(xae_t15_stamp_expr(al_car(Es), Env, Want, Scope, Ctx), Acc));
            false -> xae_t15_stamp_seq(
                al_cdr(Es),
                Env,
                Want,
                Scope,
                Ctx,
                al_cons(xae_t15_stamp_expr(al_car(Es), Env, nil, Scope, Ctx), Acc)
            )
        end
    end.

%% Lowercase normalized string key for comparing two surface type expressions.
% -spec xae_t15_ty_norm_str(any()) -> string().
xae_t15_ty_norm_str(T0) ->
    string:lowercase(xae_format_sexp(xae_t15_canon_ty(T0))).

%% Canonical spelling of a type for comparison: every `(record ...)` / `(!record ...)` inside it lists its fields
%% sorted by key (records are field-order insensitive, as in the compiler), keeping `&open` and its row variable last.
% local
xae_t15_canon_ty(T0) ->
    case al_truthy(xae_t15_record_form_p(T0)) of
        true -> R = xae_t15_parse_record(T0),
        al_cons(al_car(T0), (xae_t15_canon_fields(al_at(R, 1), nil) ++ case al_truthy(al_at(R, 0)) of
    true -> nil;
    false -> case al_null(al_at(R, 2)) of
        true -> ['&open'];
        false -> ['&open', al_sym(al_at(R, 2))]
    end
end));
        false -> case ((is_list(T0) andalso T0 =/= []) andalso al_truthy(xae_proper_list_p(T0))) of
            true -> xae_t15_canon_list(T0, nil);
            false -> T0
        end
    end.

%% Canonicalizes each element of a proper list type form.
% local
xae_t15_canon_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xae_t15_canon_list(al_cdr(Xs), al_cons(xae_t15_canon_ty(al_car(Xs)), Acc))
    end.

%% Rebuilds sorted parsed record fields `#(key opt-p ftype)` as `(:key [:opt] T)` forms with canonical field types.
% local
xae_t15_canon_fields(Fields, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fields),
            Ft = xae_t15_canon_ty(al_at(F, 2)),
            Form = case al_truthy(al_at(F, 1)) of
                true -> [al_sym(al_at(F, 0)), ':opt', Ft];
                false -> [al_sym(al_at(F, 0)), Ft]
            end,
            xae_t15_canon_fields(al_cdr(Fields), al_cons(Form, Acc))
    end.

%% Finds the unique registered impl matching concrete type tuple `targets` for `tnm` (with 1-arg numeric widening).
% local
xae_t15_select_impl(Tnm, Targets, Ctx) ->
    Entries = al_map_get_or(al_at(Ctx, 2), Tnm, nil),
    Hit = xae_t15_select_impl_loop(Entries, Targets),
    case ((not (Hit =:= nil orelse Hit =:= [])) orelse
        (not (is_list(Targets) andalso Targets =/= [])) orelse
        (not al_null(al_cdr(Targets))) orelse
        (not is_atom(al_car(Targets)))) of
        true -> Hit;
        false ->
            S = string:lowercase(al_str(al_car(Targets))),
            case (S =:= "i64") of
                true -> H1 = xae_t15_select_impl_loop(Entries, [int]),
                case (not (H1 =:= nil orelse H1 =:= [])) of
                    true -> H1;
                    false -> xae_t15_select_impl_loop(Entries, [num])
                end;
                false -> case ((S =:= "int") orelse (S =:= "f64")) of
                    true -> xae_t15_select_impl_loop(Entries, [num]);
                    false -> nil
                end
            end
    end.

%% Searches scanned impl entries for an exact concrete or parameterized pattern match using each impl's exact `itpset`.
% local
xae_t15_select_impl_loop(Entries, Targets) ->
    case (not (is_list(Entries) andalso Entries =/= [])) of
        true -> nil;
        false ->
            E = al_car(Entries),
            Itargs = al_at(E, 1),
            Itpset = al_at(E, 4),
            case al_truthy(xae_t15_impl_tuple_match_p(Itargs, Targets, Itpset)) of
                true -> E;
                false -> xae_t15_select_impl_loop(al_cdr(Entries), Targets)
            end
    end.

%% True when impl target tuple `itargs` matches concrete tuple `targets` (only declared impl tyvars act as wildcards).
% local
% -spec xae_t15_impl_tuple_match_p(any(), any(), any()) -> boolean().
xae_t15_impl_tuple_match_p(Itargs, Targets, Itpset) ->
    case ((Itargs =:= nil orelse Itargs =:= []) andalso (Targets =:= nil orelse Targets =:= [])) of
        true -> true;
        false -> case ((Itargs =:= nil orelse Itargs =:= []) orelse (Targets =:= nil orelse Targets =:= [])) of
            true -> nil;
            false -> P = al_car(Itargs),
            A = al_car(Targets),
            case ((is_list(P) andalso P =/= []) andalso
                (is_list(A) andalso A =/= []) andalso
                is_atom(al_car(P)) andalso
                is_atom(al_car(A)) andalso
                (string:lowercase(al_str(al_car(P))) =:= string:lowercase(al_str(al_car(A))))) of
                true -> xae_t15_impl_tuple_match_p(al_cdr(Itargs), al_cdr(Targets), Itpset);
                false -> case (is_atom(P) andalso
                    is_atom(A) andalso
                    (string:lowercase(al_str(P)) =:= string:lowercase(al_str(A)))) of
                    true -> xae_t15_impl_tuple_match_p(al_cdr(Itargs), al_cdr(Targets), Itpset);
                    false -> case (is_atom(P) andalso
                        (not (P =:= nil orelse P =:= [])) andalso
                        maps:is_key(string:lowercase(al_str(P)), Itpset)) of
                        true -> xae_t15_impl_tuple_match_p(al_cdr(Itargs), al_cdr(Targets), Itpset);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Resolves still-unbound trait parameters from a unique matching in-scope constraint (Section 2.6 step 3).
% local
% -spec xae_t15_scope_fill_binds(any(), string(), any(), any()) -> any().
xae_t15_scope_fill_binds(Scope, Tnm, Tps, Binds) ->
    Hits = xae_t15_scope_matches(Scope, Tnm, Tps, Binds, nil),
    case ((is_list(Hits) andalso Hits =/= []) andalso al_null(al_cdr(Hits))) of
        true -> xae_t15_bind_tuple(Tps, al_car(Hits), Binds);
        false -> Binds
    end.

%% Collects all in-scope constraint tuples for `tnm` whose already-bound positions agree with `binds`.
% local
% -spec xae_t15_scope_matches(any(), string(), any(), any(), any()) -> any().
xae_t15_scope_matches(Scope, Tnm, Tps, Binds, Acc) ->
    case (not (is_list(Scope) andalso Scope =/= [])) of
        true -> Acc;
        false ->
            C = al_car(Scope),
            case ((al_at(C, 0) =:= trait) andalso
                (al_at(C, 1) =:= Tnm) andalso
                al_truthy(xae_t15_tuple_agrees_p(Tps, al_at(C, 2), Binds))) of
                true -> xae_t15_scope_matches(al_cdr(Scope), Tnm, Tps, Binds, al_cons(al_at(C, 2), Acc));
                false -> xae_t15_scope_matches(al_cdr(Scope), Tnm, Tps, Binds, Acc)
            end
    end.

%% True when every already-bound parameter in `tps` matches the corresponding position of `cargs`.
% local
% -spec xae_t15_tuple_agrees_p(any(), any(), any()) -> boolean().
xae_t15_tuple_agrees_p(Tps, Cargs, Binds) ->
    case ((Tps =:= nil orelse Tps =:= []) andalso (Cargs =:= nil orelse Cargs =:= [])) of
        true -> true;
        false -> case ((Tps =:= nil orelse Tps =:= []) orelse (Cargs =:= nil orelse Cargs =:= [])) of
            true -> nil;
            false -> case (maps:is_key(al_car(Tps), Binds) andalso
                (not (xae_t15_ty_norm_str(maps:get(al_car(Tps), Binds, nil)) =:= xae_t15_ty_norm_str(al_car(Cargs))))) of
                true -> nil;
                false -> xae_t15_tuple_agrees_p(al_cdr(Tps), al_cdr(Cargs), Binds)
            end
        end
    end.

%% Copies all positions of `cargs` into `binds` for each parameter in `tps`.
% local
xae_t15_bind_tuple(Tps, Cargs, Binds) ->
    case ((not (is_list(Tps) andalso Tps =/= [])) orelse (not (is_list(Cargs) andalso Cargs =/= []))) of
        true -> Binds;
        false -> xae_t15_bind_tuple(al_cdr(Tps), al_cdr(Cargs), al_put(Binds, al_car(Tps), al_car(Cargs)))
    end.

%% Collects bound types for each trait parameter in `tps`, reporting the Section 2.9 determinacy error if any is unbound.
% local
% -spec xae_t15_extract_bound_tuple(any(), any(), string(), string(), any()) -> any().
xae_t15_extract_bound_tuple(Tps, Binds, Tnm, M, Acc) ->
    case (not (is_list(Tps) andalso Tps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Tp = al_car(Tps),
            case (not maps:is_key(Tp, Binds)) of
                true -> xae_raise(("Type error: cannot determine type parameter " ++ Tp ++ " of trait " ++ Tnm ++ " at call to " ++ M ++ "; annotate the expected result type"));
                false -> xae_t15_extract_bound_tuple(al_cdr(Tps), Binds, Tnm, M, al_cons(maps:get(Tp, Binds, nil), Acc))
            end
    end.

%% Resolves a multi-parameter trait call using argument types, expected type `want`, and in-scope constraints,
%% stamping the selected impl helper.
% local
% -spec xae_t15_stamp_trait_call(string(), any(), any(), any(), any(), any()) -> any().
xae_t15_stamp_trait_call(H, Args, Env, Want, Scope, Ctx) ->
    Smap = al_at(Ctx, 0),
    Msig = maps:get(H, al_at(Ctx, 3), nil),
    Tnm = al_at(Msig, 0),
    Trec = maps:get(Tnm, al_at(Ctx, 1), nil),
    Tps = al_at(Trec, 1),
    Tpset = xae_tparam_set(Tps, #{}),
    Ptys = al_at(Msig, 2),
    Rty = al_at(Msig, 3),
    Sargs = xae_t15_stamp_call_args(Args, nil, Env, Scope, Ctx, nil),
    Atys = xae_t15_infer_arg_tys(Sargs, Env, Ctx, nil),
    {values, Ok1, B1} = xae_t15_match_ty_list(Ptys, Atys, Tpset, Smap, #{}),
    case (not al_truthy(Ok1)) of
        true -> xae_raise(("Type error: argument mismatch in call to trait method " ++ H));
        false ->
            {values, Ok2, B2} = case ((not (Want =:= nil orelse Want =:= [])) andalso (not (Rty =:= nil orelse Rty =:= []))) of
                true -> xae_t15_match_ty(Rty, Want, Tpset, Smap, B1);
                false -> {values, true, B1}
            end,
            case (not al_truthy(Ok2)) of
                true -> xae_raise(("Type error: expected result type " ++ xae_format_sexp(Want) ++ " does not match trait method " ++ H));
                false ->
                    B3 = xae_t15_scope_fill_binds(Scope, Tnm, Tps, B2),
                    Targets = xae_t15_extract_bound_tuple(Tps, B3, Tnm, H, nil),
                    Hit = xae_t15_select_impl(Tnm, Targets, Ctx),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> xae_raise(("Type error: types " ++ xae_format_sexp(Targets) ++ " do not implement trait " ++ Tnm));
                        false -> al_cons(xae_impl_fn_sym(Tnm, al_at(Hit, 0), H), Sargs)
                    end
            end
    end.

%% Infers surface types for a list of stamped call argument expressions.
xae_t15_infer_arg_tys(Args, Env, Ctx, Acc) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_t15_infer_arg_tys(
                al_cdr(Args),
                Env,
                Ctx,
                al_cons(xae_t15_infer_raw_ty(al_car(Args), Env, Ctx), Acc)
            )
    end.

%% Stamps call arguments, threading declared callee parameter types as expected types.
% local
xae_t15_stamp_call_args(Args, Ptys, Env, Scope, Ctx, Acc) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            W = case (is_list(Ptys) andalso Ptys =/= []) of
                true -> al_car(Ptys);
                false -> nil
            end,
            xae_t15_stamp_call_args(
                al_cdr(Args),
                case (is_list(Ptys) andalso Ptys =/= []) of
                    true -> al_cdr(Ptys);
                    false -> nil
                end,
                Env,
                Scope,
                Ctx,
                al_cons(xae_t15_stamp_expr(al_car(Args), Env, W, Scope, Ctx), Acc)
            )
    end.

%% Extracts element expected type from `(? T)` or `(list T)` or `(vec T)`.
% local
xae_t15_unwrap_opt_want(Want) ->
    case ((is_list(Want) andalso Want =/= []) andalso
        is_atom(al_car(Want)) andalso
        (string:lowercase(al_str(al_car(Want))) =:= "?") andalso
        al_pairp(al_cdr(Want))) of
        true -> al_car(al_cdr(Want));
        false -> Want
    end.

%% Stamps `cond` clauses, threading expected type `want` into each clause's tail expression.
% local
xae_t15_stamp_cond_cls(Cls, Env, Want, Scope, Ctx, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Cl = al_car(Cls),
            xae_t15_stamp_cond_cls(
                al_cdr(Cls),
                Env,
                Want,
                Scope,
                Ctx,
                al_cons(case ((is_list(Cl) andalso Cl =/= []) andalso al_pairp(al_cdr(Cl))) of
                    true -> al_cons(xae_t15_stamp_expr(al_car(Cl), Env, nil, Scope, Ctx), xae_t15_stamp_seq(al_cdr(Cl), Env, Want, Scope, Ctx, nil));
                    false -> Cl
                end, Acc)
            )
    end.

%% Stamps `case` arms, threading expected type `want` into each arm's body while leaving key heads untouched.
% local
xae_t15_stamp_case_cls(Cls, Env, Want, Scope, Ctx, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Cl = al_car(Cls),
            xae_t15_stamp_case_cls(
                al_cdr(Cls),
                Env,
                Want,
                Scope,
                Ctx,
                al_cons(case ((is_list(Cl) andalso Cl =/= []) andalso al_pairp(al_cdr(Cl))) of
                    true -> al_cons(al_car(Cl), xae_t15_stamp_seq(al_cdr(Cl), Env, Want, Scope, Ctx, nil));
                    false -> Cl
                end, Acc)
            )
    end.

%% Stamps `match`/`recv-match` arms, binding pattern variables against `scr-ty` and threading `want` into each arm body.
% local
xae_t15_stamp_match_cls(ScrTy, Cls, Env, Want, Scope, Ctx, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Cl = al_car(Cls),
            xae_t15_stamp_match_cls(
                ScrTy,
                al_cdr(Cls),
                Env,
                Want,
                Scope,
                Ctx,
                al_cons(case ((is_list(Cl) andalso Cl =/= []) andalso al_pairp(al_cdr(Cl))) of
                    true ->
                        Env2 = xae_t15_bind_pat_env(al_car(Cl), ScrTy, Env, Ctx),
                        al_cons(al_car(Cl), xae_t15_stamp_seq(al_cdr(Cl), Env2, Want, Scope, Ctx, nil));
                    false -> Cl
                end, Acc)
            )
    end.

%% Shadows pattern-bound variable names in `env` as untyped so outer types or globals do not leak inside match arms.
% local
xae_t15_shadow_pat_vars(Pat, Env) ->
    case (is_atom(Pat) andalso (not (Pat =:= nil orelse Pat =:= []))) of
        true -> al_put(Env, string:lowercase(al_str(Pat)), nil);
        false -> case (is_list(Pat) andalso Pat =/= []) of
            true -> xae_t15_shadow_pat_vars(al_cdr(Pat), xae_t15_shadow_pat_vars(al_car(Pat), Env));
            false -> Env
        end
    end.

%% Extracts `(values T1 ...)` expected producer type and extended `env` from `bind`/`mv-let` binders.
% local
xae_t15_stamp_bind_vars(Vs, Env, Tacc) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> {values, al_cons(values, lists:reverse(Tacc)), Env};
        false ->
            V = al_car(Vs),
            case ((is_list(V) andalso V =/= []) andalso is_atom(al_car(V)) andalso al_pairp(al_cdr(V))) of
                true ->
                    xae_t15_stamp_bind_vars(
                        al_cdr(Vs),
                        al_put(Env, string:lowercase(al_str(al_car(V))), al_car(al_cdr(V))),
                        al_cons(al_car(al_cdr(V)), Tacc)
                    );
                false ->
                    Vn = case (is_atom(V) andalso (not (V =:= nil orelse V =:= []))) of
                        true -> string:lowercase(al_str(V));
                        false -> ""
                    end,
                    xae_t15_stamp_bind_vars(
                        al_cdr(Vs),
                        case (Vn =:= "") of
                            true -> Env;
                            false -> al_put(Env, Vn, nil)
                        end,
                        al_cons(any, Tacc)
                    )
            end
    end.

%% Evaluates a projection `(Assoc T1 ... Tn)` at concrete argument tuple `cargs`, returning the bound type or nil.
% -spec xae_t15_eval_assoc_proj(string(), any(), any()) -> any().
xae_t15_eval_assoc_proj(Anm, Cargs, Ctx) ->
    Smap = al_at(Ctx, 0),
    Arec = xae_t15_lookup_assoc(Anm, Smap),
    case (Arec =:= nil orelse Arec =:= []) of
        true -> nil;
        false ->
            Tnm = al_at(Arec, 0),
            Hit = xae_t15_select_impl(Tnm, Cargs, Ctx),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> nil;
                false ->
                    Abinds = al_at(Hit, 3),
                    RawB = case maps:is_key(Anm, Abinds) of
                        true -> maps:get(Anm, Abinds, nil);
                        false -> maps:get(xae_base_name(Anm), Abinds, nil)
                    end,
                    Itpset = al_at(Hit, 4),
                    case (RawB =:= nil orelse RawB =:= []) of
                        true -> nil;
                        false -> case (al_len(Itpset) =:= 0) of
                            true -> RawB;
                            false -> {values, _Ok, Sub} = xae_t15_match_ty_list(al_at(Hit, 1), Cargs, Itpset, Smap, #{}),
                            xae_t15_subst_many(RawB, Sub)
                        end
                    end
            end
    end.

%% Checks all `:where` equality constraints `(= (Assoc ...) T)` and trait constraints for a concrete generic call.
% local
% -spec xae_t15_chk_where_call(any(), any(), string(), any()) -> boolean().
xae_t15_chk_where_call(Wcons, Binds, Fnm, Ctx) ->
    case (not (is_list(Wcons) andalso Wcons =/= [])) of
        true -> true;
        false ->
            C = al_car(Wcons),
            case (al_at(C, 0) =:= eq) of
                true ->
                    Anm = al_at(C, 1),
                    Cargs = xae_t15_subst_proj_list(al_at(C, 2), Binds, Ctx, 0, nil),
                    WantTy = xae_t15_subst_and_proj(al_at(C, 3), Binds, Ctx, 0),
                    GotTy = xae_t15_eval_assoc_proj(Anm, Cargs, Ctx),
                    case ((not (GotTy =:= nil orelse GotTy =:= [])) andalso
                        (not (xae_t15_ty_norm_str(GotTy) =:= xae_t15_ty_norm_str(WantTy)))) of
                        true -> xae_raise(("Type error: (" ++ Anm ++ " " ++ xae_format_sexp(al_car(Cargs)) ++ ") is " ++ xae_format_sexp(GotTy) ++ ", but " ++ Fnm ++ " requires " ++ xae_format_sexp(WantTy)));
                        false -> xae_t15_chk_where_call(al_cdr(Wcons), Binds, Fnm, Ctx)
                    end;
                false ->
                    Tnm = al_at(C, 1),
                    Cargs_1 = xae_t15_subst_proj_list(xae_t18b_strip_eff_args(al_at(C, 2)), Binds, Ctx, 0, nil),
                    Hit = xae_t15_select_impl(Tnm, Cargs_1, Ctx),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> xae_raise(("Type error: types " ++ xae_format_sexp(Cargs_1) ++ " do not implement trait " ++ Tnm));
                        false -> xae_t15_chk_where_call(al_cdr(Wcons), Binds, Fnm, Ctx)
                    end
            end
    end.

%% Checks shorthand `(tp Trait ...)` constraints against concrete bindings in `binds`.
% local
% -spec xae_t15_chk_cns_call(any(), any(), any()) -> boolean().
xae_t15_chk_cns_call(Cns, Binds, Ctx) ->
    case (not (is_list(Cns) andalso Cns =/= [])) of
        true -> true;
        false ->
            Tp = al_car(al_car(Cns)),
            Trs = al_cdr(al_car(Cns)),
            Ty = maps:get(Tp, Binds, nil),
            case (not (Ty =:= nil orelse Ty =:= [])) of
                true -> xae_t15_chk_cns_traits(Trs, Ty, Ctx);
                false -> true
            end,
            xae_t15_chk_cns_call(al_cdr(Cns), Binds, Ctx)
    end.

%% Checks each single-parameter trait in `trs` has an impl for `ty`.
% local
% -spec xae_t15_chk_cns_traits(any(), any(), any()) -> boolean().
xae_t15_chk_cns_traits(Trs, Ty, Ctx) ->
    case (not (is_list(Trs) andalso Trs =/= [])) of
        true -> true;
        false -> case al_null(xae_t15_select_impl(al_car(Trs), [Ty], Ctx)) of
            true -> xae_raise(("Type error: type " ++ xae_format_sexp(Ty) ++ " does not implement trait " ++ al_car(Trs)));
            false -> xae_t15_chk_cns_traits(al_cdr(Trs), Ty, Ctx)
        end
    end.

%% True when `tp` appears in `cns` or in any constraint of `wcons`.
% local
% -spec xae_t15_tp_constrained_p(string(), any(), any()) -> boolean().
xae_t15_tp_constrained_p(Tp, Cns, Wcons) ->
    case (not al_null(xae_tcon_traits_of(Cns, Tp))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xae_t15_wcons_mentions_tp_p(Wcons, Tp)
    end.

%% Checks whether any constraint in `wcons` mentions lowercase symbol `tp`.
% local
% -spec xae_t15_wcons_mentions_tp_p(any(), string()) -> boolean().
xae_t15_wcons_mentions_tp_p(Wcons, Tp) ->
    case (not (is_list(Wcons) andalso Wcons =/= [])) of
        true -> nil;
        false -> case al_truthy(begin
            C = al_car(Wcons),
            case (al_at(C, 0) =:= eq) of
                true ->
                    case xae_t15_sexp_has_sym_p(al_at(C, 2), Tp) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xae_t15_sexp_has_sym_p(al_at(C, 3), Tp)
                    end;
                false -> xae_t15_sexp_has_sym_p(al_at(C, 2), Tp)
            end
        end) of
            true -> true;
            false -> xae_t15_wcons_mentions_tp_p(al_cdr(Wcons), Tp)
        end
    end.

%% True when `x` contains a symbol matching lowercase `tp`.
% local
% -spec xae_t15_sexp_has_sym_p(any(), string()) -> boolean().
xae_t15_sexp_has_sym_p(X, Tp) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
        true -> (string:lowercase(al_str(X)) =:= Tp);
        false -> case (is_list(X) andalso X =/= []) of
            true -> case xae_t15_sexp_has_sym_p(al_car(X), Tp) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_t15_sexp_has_sym_p(al_cdr(X), Tp)
            end;
            false -> nil
        end
    end.

%% Returns the first constrained type parameter in `tps` that `binds` leaves unbound, or nil.
% local
xae_t15_first_unbound_ctps(Tps, Cns, Wcons, Binds) ->
    case (not (is_list(Tps) andalso Tps =/= [])) of
        true -> nil;
        false -> case (al_truthy(xae_t15_tp_constrained_p(al_car(Tps), Cns, Wcons)) andalso
            (not maps:is_key(al_car(Tps), Binds))) of
            true -> al_car(Tps);
            false -> xae_t15_first_unbound_ctps(al_cdr(Tps), Cns, Wcons, Binds)
        end
    end.

%% True when `wcons` carries any equality constraint or non-unary trait constraint (allowing full expected-type fixing).
% local
% -spec xae_t15_wcons_has_multi_or_eq_p(any(), any()) -> boolean().
xae_t15_wcons_has_multi_or_eq_p(Wcons, Tpset) ->
    case (not (is_list(Wcons) andalso Wcons =/= [])) of
        true -> nil;
        false -> case al_truthy(begin
            C = al_car(Wcons),
            ((al_at(C, 0) =:= eq) orelse
                (not (al_pairp(al_at(C, 2)) andalso
                    al_null(al_cdr(al_at(C, 2))) andalso
                    is_atom(al_car(al_at(C, 2))) andalso
                    (not al_null(al_car(al_at(C, 2)))) andalso
                    maps:is_key(string:lowercase(al_str(al_car(al_at(C, 2)))), Tpset))))
        end) of
            true -> true;
            false -> xae_t15_wcons_has_multi_or_eq_p(al_cdr(Wcons), Tpset)
        end
    end.

%% Builds the set of return-only type parameters in `tps` (not mentioned in `ptys` outside projections).
% local
xae_t15_ret_only_tpset(Tps, Ptys, Smap, Acc) ->
    case (not (is_list(Tps) andalso Tps =/= [])) of
        true -> Acc;
        false ->
            xae_t15_ret_only_tpset(
                al_cdr(Tps),
                Ptys,
                Smap,
                case al_truthy(xae_t15_list_mentions_tp_p(Ptys, al_car(Tps), Smap)) of
                    true -> Acc;
                    false -> al_put(Acc, al_car(Tps), true)
                end
            )
    end.

%% True when parameter list `ps` includes `&rest`.
% local
% -spec xae_t15_has_rest_p(any()) -> boolean().
xae_t15_has_rest_p(Ps) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case al_truthy(xae_rest_marker_p(al_car(Ps))) of
            true -> true;
            false -> xae_t15_has_rest_p(al_cdr(Ps))
        end
    end.

%% Substitutes and projects parameter specs `((x T) ...)` using `b2`, optionally renaming to fresh `__xat_p<i>` binders.
% local
% -spec xae_t15_guard_param_specs(any(), any(), any(), any(), boolean(), integer(), any(), any()) -> any().
xae_t15_guard_param_specs(Ps, B2, Tpset, Ctx, Fresh, Idx, Acc, Nacc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> {values, lists:reverse(Acc), lists:reverse(Nacc)};
        false ->
            P = al_car(Ps),
            Nm = case al_truthy(Fresh) of
                true -> al_sym(("__xae_g" ++ al_str(Idx)));
                false -> case (is_list(P) andalso P =/= []) of
                    true -> al_car(P);
                    false -> P
                end
            end,
            RawT = case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                true -> al_car(al_cdr(P));
                false -> nil
            end,
            SubT = case (RawT =:= nil orelse RawT =:= []) of
                true -> nil;
                false -> xae_t15_subst_and_proj(RawT, B2, Ctx, 0)
            end,
            Smap = al_at(Ctx, 0),
            OkT = ((not (SubT =:= nil orelse SubT =:= [])) andalso
                (not al_truthy(xae_t15_has_open_ty_p(SubT, Tpset, Smap)))),
            Spec = case al_truthy(OkT) of
                true -> [Nm, xae_t15_strip_bang_ty(SubT)];
                false -> Nm
            end,
            xae_t15_guard_param_specs(
                al_cdr(Ps),
                B2,
                Tpset,
                Ctx,
                Fresh,
                al_wrap((Idx + 1)),
                al_cons(Spec, Acc),
                al_cons(Nm, Nacc)
            )
    end.

%% Builds a typed `(funcall (lambda <gsps> [-> <gret>] <body...>) <sargs...>)` enforcing specialized runtime guards.
% local
xae_t15_make_guard_call(Gsps, HasRet, RetSub, BodyForms, Sargs, Tpset, Smap) ->
    OkR = case al_truthy(HasRet) of
        true ->
            ((not (RetSub =:= nil orelse RetSub =:= [])) andalso
                (not al_truthy(xae_t15_has_open_ty_p(RetSub, Tpset, Smap))));
        false -> nil
    end,
    LamTail = case al_truthy(OkR) of
        true -> ['->' | al_cons(xae_t15_strip_bang_ty(RetSub), BodyForms)];
        false -> BodyForms
    end,
    [funcall | al_cons([lambda | al_cons(Gsps, LamTail)], Sargs)].

%% Resolves and specializes a call to a constrained generic, rejecting undetermined type arguments, checking `:where`
%% constraints, stamping multi-param calls, and enforcing specialized record/projection runtime guards.
% local
% -spec xae_t15_stamp_where_call(string(), any(), any(), any(), any(), any(), any()) -> any().
xae_t15_stamp_where_call(H, Sig, Args, Env, Want, Scope, Ctx) ->
    Smap = al_at(Ctx, 0),
    Tps = al_at(Sig, 1),
    Tpset = xae_tparam_set(Tps, #{}),
    Ptys = al_at(Sig, 2),
    Rty = al_at(Sig, 3),
    Wcons = al_at(Sig, 4),
    DefF = al_at(Sig, 5),
    Cns = al_at(Sig, 6),
    WantAr = xae_proper_list_len_loop(Ptys, 0),
    GotAr = xae_proper_list_len_loop(Args, 0),
    case (not (WantAr =:= GotAr)) of
        true -> xae_raise(("Type error: constrained generic " ++ H ++ " expects " ++ al_str(WantAr) ++ " arguments"));
        false ->
            Sargs = xae_t15_stamp_call_args(Args, nil, Env, Scope, Ctx, nil),
            Atys = xae_t15_infer_arg_tys(Sargs, Env, Ctx, nil),
            {values, Ok1, B1} = xae_t15_match_ty_list(Ptys, Atys, Tpset, Smap, #{}),
            case (not al_truthy(Ok1)) of
                true -> xae_raise(("Type error: argument mismatch in call to constrained generic " ++ H));
                false ->
                    Wset = case al_truthy(xae_t15_wcons_has_multi_or_eq_p(Wcons, Tpset)) of
                        true -> Tpset;
                        false -> xae_t15_ret_only_tpset(Tps, Ptys, Smap, #{})
                    end,
                    {values, _Ok2, B2} = case ((not (Want =:= nil orelse Want =:= [])) andalso
                        (not (Rty =:= nil orelse Rty =:= [])) andalso
                        (al_len(Wset) > 0)) of
                        true -> xae_t15_match_ty(Rty, Want, Wset, Smap, B1);
                        false -> {values, true, B1}
                    end,
                    Miss = xae_t15_first_unbound_ctps(Tps, Cns, Wcons, B2),
                    case (not (Miss =:= nil orelse Miss =:= [])) of
                        true -> xae_raise(("Type error: cannot infer type argument " ++ Miss ++ " of constrained generic " ++ H));
                        false ->
                            _Wc = xae_t15_chk_where_call(Wcons, B2, H, Ctx),
                            _Cc = xae_t15_chk_cns_call(Cns, B2, Ctx),
                            Ps = al_nth(2, DefF),
                            After = al_cdr(al_cdr(al_cdr(DefF))),
                            HasRet = xae_return_arrow_p(After),
                            RawRet = case al_truthy(HasRet) of
                                true -> al_car(al_cdr(After));
                                false -> nil
                            end,
                            RetSub = case al_truthy(HasRet) of
                                true -> xae_t15_subst_and_proj(RawRet, B2, Ctx, 0);
                                false -> nil
                            end,
                            After1 = case al_truthy(HasRet) of
                                true -> al_cdr(al_cdr(After));
                                false -> After
                            end,
                            HasCap = case (is_list(After1) andalso After1 =/= []) of
                                true ->
                                    case al_pairp(al_cdr(After1)) of true -> xae_trait_cap_form_p(al_car(After1)); false -> nil end;
                                false -> nil
                            end,
                            Rem = case al_truthy(HasCap) of
                                true -> al_cdr(After1);
                                false -> After1
                            end,
                            NeedG = case (not al_truthy(xae_t15_has_rest_p(Ps))) of
                                true ->
                                    case xae_t15_list_needs_guard_p(Ptys, Tpset, Smap) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case al_truthy(HasRet) of
                                                true ->
                                                    xae_t15_needs_guard_ty_p(RawRet, Tpset, Smap);
                                                false -> nil
                                            end
                                    end;
                                false -> nil
                            end,
                            {values, RawCtrs, Body} = xae_t15_split_raw_contracts(Rem, nil),
                            case (al_truthy(xae_t15_body_has_mp_call_p(Body, Ctx)) andalso
                                (not al_truthy(xae_t15_body_calls_fn_p(Body, H)))) of
                                true -> {values, Sps, _Pns} = xae_t15_guard_param_specs(Ps, B2, Tpset, Ctx, nil, 0, nil, nil),
                                Benv = xae_t15_stamp_bind_params(Sps, #{}),
                                Cscope = xae_t15_subst_wcons_scope(Wcons, B2, nil),
                                Sbody = xae_t15_stamp_seq(Body, Benv, RetSub, Cscope, Ctx, nil),
                                case (al_truthy(NeedG) andalso (RawCtrs =:= nil orelse RawCtrs =:= [])) of
                                    true -> xae_t15_make_guard_call(Sps, HasRet, RetSub, Sbody, Sargs, Tpset, Smap);
                                    false -> ['let' | al_cons(xae_t15_zip_let_bnds(Ps, Sargs, nil), Sbody)]
                                end;
                                false -> case al_truthy(NeedG) of
                                    true -> {values, Gsps, Gpns} = xae_t15_guard_param_specs(Ps, B2, Tpset, Ctx, true, 0, nil, nil),
                                    xae_t15_make_guard_call(Gsps, HasRet, RetSub, [al_cons(al_sym(H), Gpns)], Sargs, Tpset, Smap);
                                    false -> al_cons(al_sym(H), Sargs)
                                end
                            end
                    end
            end
    end.

%% True when every type parameter in `tps` has a concrete binding in `binds`.
% -spec xae_t15_all_tps_bound_p(any(), any()) -> boolean().
xae_t15_all_tps_bound_p(Tps, Binds) ->
    case (not (is_list(Tps) andalso Tps =/= [])) of
        true -> true;
        false -> case maps:is_key(al_car(Tps), Binds) of
            true -> xae_t15_all_tps_bound_p(al_cdr(Tps), Binds);
            false -> nil
        end
    end.

%% Substitutes concrete bindings into `:where` trait constraints for in-body scope resolution.
% local
xae_t15_subst_wcons_scope(Wcons, Binds, Acc) ->
    case (not (is_list(Wcons) andalso Wcons =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Wcons),
            xae_t15_subst_wcons_scope(
                al_cdr(Wcons),
                Binds,
                case (al_at(C, 0) =:= trait) of
                    true -> al_cons(al_vec([trait, al_at(C, 1), xae_t15_subst_many_list(al_at(C, 2), Binds, nil)]), Acc);
                    false -> Acc
                end
            )
    end.

%% True when `expr` mentions any multi-parameter trait method in `ctx`.
% local
% -spec xae_t15_body_has_mp_call_p(any(), any()) -> boolean().
xae_t15_body_has_mp_call_p(Expr, Ctx) ->
    case ((is_list(Expr) andalso Expr =/= []) andalso
        is_atom(al_car(Expr)) andalso
        (not al_null(al_car(Expr)))) of
        true -> H = string:lowercase(al_str(al_car(Expr))),
        case case maps:is_key(H, al_at(Ctx, 3)) of
            true ->
                begin
                    Tr = maps:get(al_at(maps:get(H, al_at(Ctx, 3), nil), 0), al_at(Ctx, 1), nil),
                    ((not (Tr =:= nil orelse Tr =:= [])) andalso al_pairp(al_cdr(al_at(Tr, 1))))
                end;
            false -> nil
        end of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                xae_t15_body_has_mp_call_p(al_cdr(Expr), Ctx)
        end;
        false -> case (is_list(Expr) andalso Expr =/= []) of
            true -> case xae_t15_body_has_mp_call_p(al_car(Expr), Ctx) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xae_t15_body_has_mp_call_p(al_cdr(Expr), Ctx)
            end;
            false -> nil
        end
    end.

%% True when `expr` calls `fnm` recursively.
% local
% -spec xae_t15_body_calls_fn_p(any(), string()) -> boolean().
xae_t15_body_calls_fn_p(Expr, Fnm) ->
    case (is_atom(Expr) andalso (not (Expr =:= nil orelse Expr =:= []))) of
        true -> (string:lowercase(al_str(Expr)) =:= Fnm);
        false -> case (is_list(Expr) andalso Expr =/= []) of
            true -> case xae_t15_body_calls_fn_p(al_car(Expr), Fnm) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_t15_body_calls_fn_p(al_cdr(Expr), Fnm)
            end;
            false -> nil
        end
    end.

%% Pairs parameter binder names from `ps` with evaluated argument expressions `sargs` into `let` bindings.
% local
xae_t15_zip_let_bnds(Ps, Sargs, Acc) ->
    case ((not (is_list(Ps) andalso Ps =/= [])) orelse (not (is_list(Sargs) andalso Sargs =/= []))) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            Nm = case (is_list(P) andalso P =/= []) of
                true -> al_car(P);
                false -> P
            end,
            xae_t15_zip_let_bnds(al_cdr(Ps), al_cdr(Sargs), al_cons([Nm, al_car(Sargs)], Acc))
    end.

%% Stamps expressions, threading `" ?want"` through `let`/`let*`, `bind`/`mv-let`, `if`, `cond`, `case`, `match`, `when`, `progn`, `cons`, `list`, `vec`, `values`, and calls.
% local
xae_t15_stamp_expr(E, Env, Want, Scope, Ctx) ->
    case (not ((is_list(E) andalso E =/= []) andalso
        al_truthy(xae_proper_list_p(E)) andalso
        is_atom(al_car(E)) andalso
        (not al_null(al_car(E))))) of
        true -> E;
        false ->
            H = string:lowercase(al_str(al_car(E))),
            Args = al_cdr(E),
            W = xae_t15_unwrap_opt_want(Want),
            case ((H =:= "quote") orelse (H =:= "quasiquote") orelse (H =:= "__xa_vec_lit")) of
                true -> E;
                false -> case ((H =:= "pack-dyn") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                    true -> [al_car(E), al_car(Args), xae_t15_stamp_expr(al_car(al_cdr(Args)), Env, nil, Scope, Ctx)];
                    false -> case ((H =:= "let") orelse (H =:= "let*") orelse (H =:= "par-let")) of
                        true -> case (is_list(Args) andalso Args =/= []) of
                            true ->
                                {values, Nb, Env2} = xae_t15_stamp_let_bnds(al_car(Args), Env, Env, (H =:= "let*"), Scope, Ctx, nil),
                                [al_car(E) | al_cons(Nb, xae_t15_stamp_seq(al_cdr(Args), Env2, Want, Scope, Ctx, nil))];
                            false -> E
                        end;
                        false -> case ((H =:= "bind") orelse (H =:= "mv-let")) of
                            true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                true ->
                                    {values, Pwant, Env2_1} = xae_t15_stamp_bind_vars(al_car(Args), Env, nil),
                                    [al_car(E) | [al_car(Args) | al_cons(xae_t15_stamp_expr(al_car(al_cdr(Args)), Env, Pwant, Scope, Ctx), xae_t15_stamp_seq(al_cdr(al_cdr(Args)), Env2_1, Want, Scope, Ctx, nil))]];
                                false -> E
                            end;
                            false -> case (H =:= "if") of
                                true -> case (xae_proper_list_len_loop(Args, 0) >= 2) of
                                    true ->
                                        C2 = xae_t15_stamp_expr(al_car(Args), Env, nil, Scope, Ctx),
                                        T2 = xae_t15_stamp_expr(al_car(al_cdr(Args)), Env, Want, Scope, Ctx),
                                        case al_pairp(al_cdr(al_cdr(Args))) of
                                            true -> [al_car(E), C2, T2, xae_t15_stamp_expr(al_nth(2, Args), Env, Want, Scope, Ctx)];
                                            false -> [al_car(E), C2, T2]
                                        end;
                                    false -> E
                                end;
                                false -> case (H =:= "cond") of
                                    true -> al_cons(al_car(E), xae_t15_stamp_cond_cls(Args, Env, Want, Scope, Ctx, nil));
                                    false -> case (H =:= "case") of
                                        true -> case (is_list(Args) andalso Args =/= []) of
                                            true -> [al_car(E) | al_cons(xae_t15_stamp_expr(al_car(Args), Env, nil, Scope, Ctx), xae_t15_stamp_case_cls(al_cdr(Args), Env, Want, Scope, Ctx, nil))];
                                            false -> E
                                        end;
                                        false -> case (H =:= "match") of
                                            true -> case (is_list(Args) andalso Args =/= []) of
                                                true ->
                                                    Sscr = xae_t15_stamp_expr(al_car(Args), Env, nil, Scope, Ctx),
                                                    ScrTy = xae_t15_infer_raw_ty(Sscr, Env, Ctx),
                                                    [al_car(E) | al_cons(Sscr, xae_t15_stamp_match_cls(ScrTy, al_cdr(Args), Env, Want, Scope, Ctx, nil))];
                                                false -> E
                                            end;
                                            false -> case (H =:= "recv-match") of
                                                true -> al_cons(al_car(E), xae_t15_stamp_match_cls(nil, Args, Env, Want, Scope, Ctx, nil));
                                                false -> case ((H =:= "if-some") orelse (H =:= "when-some")) of
                                                    true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_car(Args))) of
                                                        true ->
                                                            Spec = al_car(Args),
                                                            Env2_2 = xae_t15_bind_some_env(Spec, Env, Ctx),
                                                            case ((H =:= "if-some") andalso al_pairp(al_cdr(Args))) of
                                                                true -> [al_car(E) | [Spec | al_cons(xae_t15_stamp_expr(al_car(al_cdr(Args)), Env2_2, Want, Scope, Ctx), xae_t15_stamp_seq(al_cdr(al_cdr(Args)), Env, Want, Scope, Ctx, nil))]];
                                                                false -> [al_car(E) | al_cons(Spec, xae_t15_stamp_seq(al_cdr(Args), Env2_2, W, Scope, Ctx, nil))]
                                                            end;
                                                        false -> E
                                                    end;
                                                    false -> case ((H =:= "if-match") orelse (H =:= "when-match")) of
                                                        true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                            true ->
                                                                Sscr_1 = xae_t15_stamp_expr(al_car(al_cdr(Args)), Env, nil, Scope, Ctx),
                                                                ScrTy_1 = xae_t15_infer_raw_ty(Sscr_1, Env, Ctx),
                                                                Env2_3 = xae_t15_bind_pat_env(al_car(Args), ScrTy_1, Env, Ctx),
                                                                case ((H =:= "if-match") andalso al_pairp(al_cdr(al_cdr(Args)))) of
                                                                    true -> [al_car(E) | [al_car(Args) | [Sscr_1 | al_cons(xae_t15_stamp_expr(al_nth(2, Args), Env2_3, Want, Scope, Ctx), xae_t15_stamp_seq(al_cdr(al_cdr(al_cdr(Args))), Env, Want, Scope, Ctx, nil))]]];
                                                                    false -> [al_car(E) | [al_car(Args) | al_cons(Sscr_1, xae_t15_stamp_seq(al_cdr(al_cdr(Args)), Env2_3, W, Scope, Ctx, nil))]]
                                                                end;
                                                            false -> E
                                                        end;
                                                        false -> case ((H =:= "when") orelse (H =:= "unless")) of
                                                            true -> case (is_list(Args) andalso Args =/= []) of
                                                                true -> [al_car(E) | al_cons(xae_t15_stamp_expr(al_car(Args), Env, nil, Scope, Ctx), xae_t15_stamp_seq(al_cdr(Args), Env, Want, Scope, Ctx, nil))];
                                                                false -> E
                                                            end;
                                                            false -> case (H =:= "progn") of
                                                                true -> al_cons(al_car(E), xae_t15_stamp_seq(Args, Env, Want, Scope, Ctx, nil));
                                                                false -> case ((H =:= "cons") andalso
                                                                    (xae_proper_list_len_loop(Args, 0) =:= 2) andalso
                                                                    (is_list(W) andalso W =/= []) andalso
                                                                    is_atom(al_car(W))) of
                                                                    true -> Wh = string:lowercase(al_str(al_car(W))),
                                                                    case ((Wh =:= "pair") andalso (xae_proper_list_len_loop(al_cdr(W), 0) =:= 2)) of
                                                                        true -> [
                                                                            al_car(E),
                                                                            xae_t15_stamp_expr(al_car(Args), Env, al_car(al_cdr(W)), Scope, Ctx),
                                                                            xae_t15_stamp_expr(al_car(al_cdr(Args)), Env, al_nth(2, W), Scope, Ctx)
                                                                        ];
                                                                        false -> case ((Wh =:= "list") andalso al_pairp(al_cdr(W))) of
                                                                            true -> [
                                                                                al_car(E),
                                                                                xae_t15_stamp_expr(al_car(Args), Env, al_car(al_cdr(W)), Scope, Ctx),
                                                                                xae_t15_stamp_expr(al_car(al_cdr(Args)), Env, W, Scope, Ctx)
                                                                            ];
                                                                            false -> al_cons(al_car(E), xae_t15_stamp_call_args(Args, nil, Env, Scope, Ctx, nil))
                                                                        end
                                                                    end;
                                                                    false -> case (((H =:= "list") orelse (H =:= "vec")) andalso
                                                                        (is_list(W) andalso W =/= []) andalso
                                                                        is_atom(al_car(W)) andalso
                                                                        ((string:lowercase(al_str(al_car(W))) =:= "list") orelse
                                                                            (string:lowercase(al_str(al_car(W))) =:= "vec")) andalso
                                                                        al_pairp(al_cdr(W))) of
                                                                        true -> al_cons(al_car(E), xae_t15_stamp_all_want(Args, al_car(al_cdr(W)), Env, Scope, Ctx, nil));
                                                                        false -> case ((H =:= "values") andalso
                                                                            (is_list(W) andalso W =/= []) andalso
                                                                            is_atom(al_car(W)) andalso
                                                                            (string:lowercase(al_str(al_car(W))) =:= "values")) of
                                                                            true -> al_cons(al_car(E), xae_t15_stamp_call_args(Args, al_cdr(W), Env, Scope, Ctx, nil));
                                                                            false -> case ((H =:= "lambda") andalso (is_list(Args) andalso Args =/= [])) of
                                                                                true -> Ps = al_car(Args),
                                                                                After = al_cdr(Args),
                                                                                HasRet = xae_return_arrow_p(After),
                                                                                Lwant = case al_truthy(HasRet) of
                                                                                    true -> al_car(al_cdr(After));
                                                                                    false -> nil
                                                                                end,
                                                                                Body = case al_truthy(HasRet) of
                                                                                    true -> al_cdr(al_cdr(After));
                                                                                    false -> After
                                                                                end,
                                                                                Env2_4 = xae_t15_stamp_bind_params(Ps, Env),
                                                                                Nbody = xae_t15_stamp_seq(Body, Env2_4, Lwant, Scope, Ctx, nil),
                                                                                [al_car(E) | al_cons(Ps, case al_truthy(HasRet) of
    true -> [al_car(After) | al_cons(Lwant, Nbody)];
    false -> Nbody
end)];
                                                                                false -> case ((not maps:is_key(H, Env)) andalso
                                                                                    maps:is_key(H, al_at(Ctx, 3)) andalso
                                                                                    al_truthy(begin
                                                                                        Tr = maps:get(al_at(maps:get(H, al_at(Ctx, 3), nil), 0), al_at(Ctx, 1), nil),
                                                                                        ((not (Tr =:= nil orelse Tr =:= [])) andalso al_pairp(al_cdr(al_at(Tr, 1))))
                                                                                    end)) of
                                                                                    true -> xae_t15_stamp_trait_call(H, Args, Env, W, Scope, Ctx);
                                                                                    false -> Sig = case maps:is_key(H, Env) of
                                                                                        true -> nil;
                                                                                        false -> maps:get(H, al_at(Ctx, 4), nil)
                                                                                    end,
                                                                                    case ((not (Sig =:= nil orelse Sig =:= [])) andalso
                                                                                        (al_pairp(al_at(Sig, 4)) orelse al_pairp(al_at(Sig, 6)))) of
                                                                                        true -> xae_t15_stamp_where_call(H, Sig, Args, Env, W, Scope, Ctx);
                                                                                        false -> Ptys = case ((not (Sig =:= nil orelse Sig =:= [])) andalso al_null(al_at(Sig, 1))) of
                                                                                            true -> al_at(Sig, 2);
                                                                                            false -> nil
                                                                                        end,
                                                                                        al_cons(al_car(E), xae_t15_stamp_call_args(Args, Ptys, Env, Scope, Ctx, nil))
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

%% Stamps all items in a list with one shared expected element type `ewant`.
% local
xae_t15_stamp_all_want(Args, Ewant, Env, Scope, Ctx, Acc) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_t15_stamp_all_want(
                al_cdr(Args),
                Ewant,
                Env,
                Scope,
                Ctx,
                al_cons(xae_t15_stamp_expr(al_car(Args), Env, Ewant, Scope, Ctx), Acc)
            )
    end.

%% Stamps `let`/`let*` bindings, threading annotated binder types as expected types into their initializers.
% local
% -spec xae_t15_stamp_let_bnds(any(), any(), any(), boolean(), any(), any(), any()) -> any().
xae_t15_stamp_let_bnds(Bnds, Outer, Cur, IsStar, Scope, Ctx, Acc) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> {values, lists:reverse(Acc), Cur};
        false ->
            B = al_car(Bnds),
            RhsEnv = case al_truthy(IsStar) of
                true -> Cur;
                false -> Outer
            end,
            case (not ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)))) of
                true -> xae_t15_stamp_let_bnds(al_cdr(Bnds), Outer, Cur, IsStar, Scope, Ctx, al_cons(B, Acc));
                false ->
                    Lhs = al_car(B),
                    Rhs = al_car(al_cdr(B)),
                    case ((is_list(Lhs) andalso Lhs =/= []) andalso is_atom(al_car(Lhs)) andalso al_pairp(al_cdr(Lhs))) of
                        true ->
                            Vn = string:lowercase(al_str(al_car(Lhs))),
                            Bty = al_car(al_cdr(Lhs)),
                            Nrhs = xae_t15_stamp_expr(Rhs, RhsEnv, Bty, Scope, Ctx),
                            xae_t15_stamp_let_bnds(
                                al_cdr(Bnds),
                                Outer,
                                al_put(Cur, Vn, Bty),
                                IsStar,
                                Scope,
                                Ctx,
                                al_cons([Lhs, Nrhs], Acc)
                            );
                        false ->
                            Vn_1 = case (is_atom(Lhs) andalso (not (Lhs =:= nil orelse Lhs =:= []))) of
                                true -> string:lowercase(al_str(Lhs));
                                false -> ""
                            end,
                            Nrhs_1 = xae_t15_stamp_expr(Rhs, RhsEnv, nil, Scope, Ctx),
                            Ity = case (Vn_1 =:= "") of
                                true -> nil;
                                false -> xae_t15_infer_raw_ty(Nrhs_1, RhsEnv, Ctx)
                            end,
                            xae_t15_stamp_let_bnds(
                                al_cdr(Bnds),
                                Outer,
                                case (Vn_1 =:= "") of
                                    true -> Cur;
                                    false -> al_put(Cur, Vn_1, Ity)
                                end,
                                IsStar,
                                Scope,
                                Ctx,
                                al_cons([Lhs, Nrhs_1], Acc)
                            )
                    end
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

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

