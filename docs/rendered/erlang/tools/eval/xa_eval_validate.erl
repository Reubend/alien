% [Alien pure view (erlang) | 149 fns, 0 structs | 18 effectful]
-module(alien_mod).
-export([xae_pv_plen/2, xae_pv_member/2, xae_pv_internal_op_p/1, xae_pv_xa_pfx_p/1, xae_pv_licm_pfx_p/1, xae_pv_bad_bind_p/2, xae_pv_bad_val_sym_p/1, xae_pv_bad_op_head_p/1, xae_pv_forbid/1, xae_pv_case_else_p/1, xae_pv_shape_special_p/1, xae_pv_shape_let_bnds/2, xae_pv_shape_params/1, xae_pv_shape_lambda_params/1, xae_pv_shape_lambda_bind_params/1, xae_pv_shape_case_cls/2, xae_pv_shape_cond_cls/1, xae_pv_shape_match_cls/1, xae_pv_shape_form_b/3, xae_pv_shape_form_a/3, xae_pv_shape_form/2, xae_pv_shape_form_c/2, xae_pv_decl/1, xae_pv_decl_vec/3, xae_pv_decl_list/1, xae_pv_exprs/2, xae_pv_clauses_bodies/1, xae_pv_clauses_all/1, xae_pv_recv_clauses/1, xae_pv_let_bnds/1, xae_pv_syms_or_exprs/2, xae_pv_typed_params/1, xae_pv_param_list_p/1, xae_pv_chk_xat_name/1, xae_pv_def_form/1, xae_pv_chk_dotted_params/1, xae_pv_chk_dotted_entries/1, xae_pv_impl_body/1, xae_pv_impl_clauses/1, xae_pv_trait_form/2, xae_pv_def_items/2, xae_pv_form_b/3, xae_pv_qq_list/2, xae_pv_qq_vec/4, xae_pv_qq_walk/2, xae_pv_binder_name/1, xae_pv_dup_binders/4, xae_pv_dup_let_bnds/3, xae_pv_case_key_tag/1, xae_pv_case_keys/2, xae_pv_case_dups/2, xae_pv_dup_form/2, xae_pv_form/4, xae_pv_expr/2, xae_prevalidate/1, xae_pvi_qq_list/2, xae_pvi_qq_vec/4, xae_pvi_qq_walk/2, xae_pvi_let_bnds/1, xae_pvi_list/1, xae_pvi_mac_params/1, xae_pvi_def_params/1, xae_pvi_expr/1, xae_pvi_top/1, xae_pvi_top_list/1, xae_pvi_forms/1, xae_eval_forms_loop/3, xae_mac_bind_one/2, xae_mac_bind_ps/2, xae_has_defmacro_p/1, xae_mac_cap_spec_p/1, xae_mac_xam_pfx_p/1, xae_mac_reserved_p/1, xae_mac_mgid_loop/4, xae_mac_mg_collect/2, xae_mac_ids_put/2, xae_mac_derived_p/4, xae_mac_sym_in_loop/2, xae_mac_chk_out_loop/8, xae_mac_tag_forms/3, xae_mac_flat_progns/2, xae_progn_decl_head_p/2, xae_top_def_names/2, xae_chk_top_progn_decls/2, xae_chk_progn_body/2, xae_mac_chk_progn_defmacro/1, xae_mac_chk_no_xam/1, xae_mac_parse_params/4, xae_mac_rw_gs_vec/5, xae_mac_rw_gs/3, xae_mac_parse_mg_id/4, xae_mac_mg_ids/2, xae_mac_max_mg/2, xae_mac_uses_code_qq_vec/6, xae_mac_uses_code_qq/4, xae_mac_push_lex/3, xae_mac_uses_let_bnds/5, xae_mac_uses_case_cls/3, xae_mac_uses_match_cls/4, xae_mac_uses_code/2, xae_mac_uses_any/2, xae_mac_collect_set/2, xae_mac_bind_args/5, xae_mac_apply/5, xae_mac_exp_list/7, xae_mac_exp_qq_vec/10, xae_mac_exp_qq/7, xae_mac_exp_let_bnds/9, xae_mac_exp_cond/7, xae_mac_exp_case/7, xae_mac_push_any/2, xae_mac_pat_lex/2, xae_mac_clause_pat_lex/2, xae_mac_exp_match/8, xae_mac_exp_tsteps/7, xae_mac_exp_expr/7, xae_mac_exp_top_mac/7, xae_mac_exp_params/7, xae_mac_wrap_mtop_onto/3, xae_mac_ret_refinement_p/1, xae_mac_exp_impl_members/8, xae_mac_exp_top_loop/8, xae_mac_def_has_cap_p/1, xae_mac_blocked_pass/3, xae_mac_blocked_closure/2, xae_mac_try_eval/2, xae_mac_prep_wave/7, xae_mac_chk_fn_clash/2, xae_mac_run_waves_acc/8, xae_mod_chk_export_priv/2, xae_nfl_has_f64/1, xae_nfl_push_vec_elems/4, xae_nfl_rev_kids/2, xae_nfl_pk3/6, xae_nfl_list_len/2, xae_nfl_list_tail/1, xae_nfl_pop_n/3, xae_nfl_same_p/2, xae_nfl_vec_same_p/3, xae_nfl_f64_atom/2, xae_nfl_vec_mode/1, xae_nfl_modes/2, xae_nfl_visit_qq_pair/4, xae_nfl_visit_pair/4, xae_nfl_visit/4, xae_nfl_loop/2, xae_norm_f64_lits/1, xae_mh_copy_form_p/1, xae_mh_strip_loop/2]).

%% Up-front program validation (parity with the compiler's xa-check-no-internal-ops): the whole program is walked
%% before anything runs, so malformed special-form shapes (let/case/cond/lambda/... anywhere in a body, reachable or not),
%% duplicate else clauses and forbidden internal compiler names are rejected exactly like the compilers do.
%% Returns proper list length or -1 for improper tails during up-front AST validation.
xae_pv_plen(Xs, N) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xae_pv_plen(al_cdr(Xs), (N + 1));
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> N;
            false -> -1
        end
    end.

%% String-equality membership check over small fixed keyword and internal-op lists.
% -spec xae_pv_member(string(), xae_str_list()) -> boolean().
xae_pv_member(S, Names) ->
    xae_list_any_p(fun(Nm) -> (S =:= Nm) end, Names).

%% Recognizes compiler-internal __xa_* operator names forbidden in user code.
xae_pv_internal_op_p(Hn) ->
    xae_pv_member(
        Hn,
        [
            "__xa_raw_f64_struct",
            "__xa_raw_f64_ref",
            "__xa_raw_i64_struct",
            "__xa_raw_i64_ref",
            "__xa_recv_stash_take",
            "__xa_recv_stash_put",
            "__xa_recv_deadline",
            "__xa_recv_mbox_raw",
            "__xa_uniq",
            "__xa_while",
            "__xa_setq",
            "__xa_str_range_to_sym",
            "__xa_map_get_str_range",
            "__xa_mod_priv_meta",
            "__xa_mod_top",
            "__xa_contract_fail",
            "__xa_contract_nonnegative",
            "__xa_str_range_eq",
            "__xa_str_range_to_str",
            "__xa_slice_chk",
            "__xa_struct_meta",
            "__xa_data_meta",
            "__xa_par_run",
            "__xa_future",
            "__xa_par_vec",
            "__xa_par_ref"
        ]
    ).

%% Checks whether a symbol name carries the reserved __xa_ compiler prefix.
xae_pv_xa_pfx_p(S) ->
    ((al_len(S) >= 5) andalso (al_sub(string:lowercase(S), 0, 5) =:= "__xa_")).

%% Checks whether a symbol name carries the __xa_licm_ loop-invariant code motion prefix allowed in let/setq.
xae_pv_licm_pfx_p(S) ->
    ((al_len(S) >= 10) andalso (al_sub(string:lowercase(S), 0, 10) =:= "__xa_licm_")).

%% Rejects forbidden internal names (__xa_*, __xae_b_*, __xam_*, quote, __xa_vec_lit) in binder positions.
xae_pv_bad_bind_p(S, AllowLicm) ->
    Low = string:lowercase(S),
    case ((Low =:= "quote") orelse (Low =:= "__xa_vec_lit")) of
        true -> true;
        false -> case al_truthy(xae_pv_internal_op_p(Low)) of
            true -> true;
            false -> case al_truthy(xae_mac_xam_pfx_p(Low)) of
                true -> true;
                false -> case ((al_len(Low) >= 8) andalso (al_sub(Low, 0, 8) =:= "__xae_b_")) of
                    true -> true;
                    false -> case al_truthy(xae_pv_xa_pfx_p(Low)) of
                        true -> case al_truthy(AllowLicm) of
                            true -> al_null(xae_pv_licm_pfx_p(Low));
                            false -> true
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Rejects forbidden internal compiler symbols appearing in expression value positions.
xae_pv_bad_val_sym_p(S) ->
    Low = string:lowercase(S),
    case (Low =:= "__xa_vec_lit") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xae_pv_internal_op_p(Low) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xae_mac_xam_pfx_p(Low) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case ((al_len(Low) >= 8) andalso (al_sub(Low, 0, 8) =:= "__xae_b_")) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case al_truthy(xae_pv_xa_pfx_p(Low)) of
                                        true ->
                                            al_null(xae_pv_licm_pfx_p(Low));
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

%% Rejects forbidden internal compiler symbols in call-head position (permitting __xa_vec_lit and shielded hygienic builtin aliases).
xae_pv_bad_op_head_p(S) ->
    Low = string:lowercase(S),
    case xae_pv_internal_op_p(Low) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xae_mac_xam_pfx_p(Low) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case ((al_len(Low) >= 8) andalso (al_sub(Low, 0, 8) =:= "__xae_b_")) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case al_truthy(xae_pv_xa_pfx_p(Low)) of
                                true ->
                                    ((not (Low =:= "__xa_vec_lit")) andalso al_null(xae_shielded_bi_alias_name(Low)));
                                false -> nil
                            end
                    end
            end
    end.

%% Raises the compiler-parity error for forbidden internal compiler operators in user code.
xae_pv_forbid(S) ->
    xae_raise(("Forbidden internal compiler op in user code: " ++ S)).

%% Recognizes case default clause heads else and t for duplicate-else detection.
xae_pv_case_else_p(Hd) ->
    case al_null(is_atom(Hd)) of
        true -> nil;
        false ->
            Nm = al_str(Hd),
            ((Nm =:= "else") orelse (Nm =:= "t"))
    end.

%% Identifies special forms whose argument list shape is validated up front before execution.
xae_pv_shape_special_p(Hn) ->
    xae_pv_member(
        Hn,
        [
            "if",
            "let",
            "par-let",
            "let*",
            "quote",
            "setq",
            "while",
            "lambda",
            "bind",
            "mv-let",
            "case",
            "cond",
            "defvar",
            "match",
            "recv-match",
            "if-some",
            "when-some",
            "if-match",
            "when-match",
            "def",
            "defun",
            "def-",
            "defun-local",
            "return-val",
            "progn",
            "and",
            "or",
            "with-arena",
            "catch-return",
            "values",
            "future",
            "->>"
        ]
    ).

%% Validates that every let/par-let/let* binding entry is a proper 2-element (lhs init) pair.
xae_pv_shape_let_bnds(Bnds, Hn) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> true;
        false -> case al_null((is_list(Bnds) andalso Bnds =/= [])) of
            true -> xae_raise(("Malformed " ++ Hn ++ " bindings list"));
            false -> B = al_car(Bnds),
            N = case (is_list(B) andalso B =/= []) of
                true -> xae_pv_plen(B, 0);
                false -> -1
            end,
            case ((N =:= 2) andalso
                al_null(al_null(al_car(B))) andalso
                (is_atom(al_car(B)) orelse (al_pairp(al_car(B)) andalso is_atom(al_car(al_car(B)))))) of
                true -> xae_pv_shape_let_bnds(al_cdr(Bnds), Hn);
                false -> xae_raise(("Invalid " ++ Hn ++ " binding: " ++ xae_format_sexp(B)))
            end
        end
    end.

%% Validates that a parameter/binder list is a proper list of non-nil symbols or (name ...) pairs.
xae_pv_shape_params(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> xae_raise("Malformed argument list");
            false -> P = al_car(Ps),
            case ((is_atom(P) andalso al_null((P =:= nil orelse P =:= []))) orelse
                ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)))) of
                true -> xae_pv_shape_params(al_cdr(Ps));
                false -> xae_raise("Malformed argument list")
            end
        end
    end.

%% Validates lambda binders (bare non-nil symbol, 2-elem (sym Type), or 3-elem (sym Type pred)) while rejecting top-level ! unique types.
xae_pv_shape_lambda_params(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> xae_raise("Malformed argument list");
            false -> P = al_car(Ps),
            case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                true -> case (string:lowercase(al_str(P)) =:= "&rest") of
                    true -> xae_pv_shape_lambda_bind_params(al_cdr(Ps));
                    false -> xae_pv_shape_lambda_params(al_cdr(Ps))
                end;
                false -> case ((is_list(P) andalso P =/= []) andalso
                    is_atom(al_car(P)) andalso
                    (not al_null(al_car(P))) andalso
                    al_pairp(al_cdr(P)) andalso
                    (al_null(al_cdr(al_cdr(P))) orelse
                        (al_pairp(al_cdr(al_cdr(P))) andalso
                            al_null(al_cdr(al_cdr(al_cdr(P)))) andalso
                            al_pairp(al_nth(2, P))))) of
                    true -> case al_truthy(xae_type_has_top_bang_p(al_car(al_cdr(P)))) of
                        true -> xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind");
                        false -> xae_pv_shape_lambda_params(al_cdr(Ps))
                    end;
                    false -> xae_raise("Malformed argument list")
                end
            end
        end
    end.

%% Validates bind/mv-let binders (bare non-nil symbol or 2-elem (sym Type)) while rejecting top-level ! unique types.
xae_pv_shape_lambda_bind_params(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> xae_raise("Malformed argument list");
            false -> P = al_car(Ps),
            case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                true -> xae_pv_shape_lambda_bind_params(al_cdr(Ps));
                false -> case ((is_list(P) andalso P =/= []) andalso
                    is_atom(al_car(P)) andalso
                    (not al_null(al_car(P))) andalso
                    al_pairp(al_cdr(P)) andalso
                    al_null(al_cdr(al_cdr(P)))) of
                    true -> case al_truthy(xae_type_has_top_bang_p(al_car(al_cdr(P)))) of
                        true -> xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind");
                        false -> xae_pv_shape_lambda_bind_params(al_cdr(Ps))
                    end;
                    false -> xae_raise("Malformed argument list")
                end
            end
        end
    end.

%% Validates case clause shapes, proper datum lists, and rejects duplicate else/t clauses.
xae_pv_shape_case_cls(Cls, Seen) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> true;
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> xae_raise("Malformed case clauses");
                false -> case (xae_pv_plen(Cl, 0) < 1) of
                    true -> xae_raise("Malformed case clauses");
                    false -> case (al_pairp(al_car(Cl)) andalso (xae_pv_plen(al_car(Cl), 0) < 0)) of
                        true -> xae_raise("Malformed case datum list");
                        false -> case al_truthy(xae_pv_case_else_p(al_car(Cl))) of
                            true -> case al_truthy(Seen) of
                                true -> xae_raise("Duplicate else clause in case");
                                false -> xae_pv_shape_case_cls(al_cdr(Cls), true)
                            end;
                            false -> xae_pv_shape_case_cls(al_cdr(Cls), Seen)
                        end
                    end
                end
            end
    end.

%% Validates that every cond clause is a non-empty proper list.
xae_pv_shape_cond_cls(Cls) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> true;
        false ->
            Cl = al_car(Cls),
            case (Cl =:= nil orelse Cl =:= []) of
                true -> xae_raise("Empty cond clause");
                false -> case (xae_pv_plen(Cl, 0) < 1) of
                    true -> xae_raise("Malformed cond clauses");
                    false -> xae_pv_shape_cond_cls(al_cdr(Cls))
                end
            end
    end.

%% Validates that every match clause is a non-empty proper list.
xae_pv_shape_match_cls(Cls) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> true;
        false -> case (xae_pv_plen(al_car(Cls), 0) < 1) of
            true -> xae_raise("Malformed match clauses");
            false -> case (is_atom(al_car(al_car(Cls))) andalso
                (not al_null(al_car(al_car(Cls)))) andalso
                (string:lowercase(al_str(al_car(al_car(Cls)))) =:= "quote")) of
                true -> xae_pv_forbid("quote");
                false -> xae_pv_shape_match_cls(al_cdr(Cls))
            end
        end
    end.

%% Validates arity and sub-clause structure for case, cond, defvar, match, recv-match, def*, return-val, future, and ->>.
xae_pv_shape_form_b(Hn, Args, N) ->
    case (Hn =:= "case") of
        true -> case (N < 1) of
            true -> xae_raise("case requires a key expression");
            false -> xae_pv_shape_case_cls(al_cdr(Args), nil)
        end;
        false -> case (Hn =:= "cond") of
            true -> xae_pv_shape_cond_cls(Args);
            false -> case (Hn =:= "defvar") of
                true -> case ((N =:= 2) andalso is_atom(al_car(Args)) andalso al_null(al_null(al_car(Args)))) of
                    true -> true;
                    false -> xae_raise("defvar requires name and value")
                end;
                false -> case (Hn =:= "match") of
                    true -> case (N < 1) of
                        true -> xae_raise("match requires a scrutinee expression");
                        false -> xae_pv_shape_match_cls(al_cdr(Args))
                    end;
                    false -> case (Hn =:= "recv-match") of
                        true -> case (N < 1) of
                            true -> xae_raise("recv-match: expected at least one clause");
                            false -> xae_pv_shape_match_cls(Args)
                        end;
                        false -> case ((Hn =:= "if-some") orelse (Hn =:= "when-some")) of
                            true -> xae_t18_parse_some(Hn, Args),
                            true;
                            false -> case ((Hn =:= "if-match") orelse (Hn =:= "when-match")) of
                                true -> xae_t18_parse_ifmatch(Hn, Args),
                                true;
                                false -> case ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) of
                                    true -> case (N < 3) of
                                        true -> xae_raise("defun requires name, params, and body");
                                        false ->
                                            _H = xae_parse_fn_hdr(al_car(Args)),
                                            xae_pv_shape_params(al_nth(1, Args))
                                    end;
                                    false -> case (Hn =:= "return-val") of
                                        true -> case (N > 1) of
                                            true -> xae_raise("return-val expects at most 1 arg");
                                            false -> true
                                        end;
                                        false -> case (Hn =:= "future") of
                                            true -> case (N =:= 1) of
                                                true -> true;
                                                false -> xae_raise("future expects 1 arg")
                                            end;
                                            false -> case (Hn =:= "->>") of
                                                true -> case (N < 1) of
                                                    true -> xae_raise("Syntax error: ->> requires at least 1 argument");
                                                    false -> xae_thread_validate_steps(al_cdr(Args))
                                                end;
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
    end.

%% Validates arity and binder structure for if, let*, quote, setq, while, lambda, and bind/mv-let.
xae_pv_shape_form_a(Hn, Args, N) ->
    case (Hn =:= "if") of
        true -> case ((N < 2) orelse (N > 3)) of
            true -> xae_raise("Malformed if");
            false -> true
        end;
        false -> case ((Hn =:= "let") orelse (Hn =:= "par-let") orelse (Hn =:= "let*")) of
            true -> case (N < 2) of
                true -> xae_raise(("Malformed " ++ Hn));
                false -> xae_pv_shape_let_bnds(al_car(Args), Hn)
            end;
            false -> case (Hn =:= "quote") of
                true -> case (N =:= 1) of
                    true -> true;
                    false -> xae_raise("quote expects 1 arg")
                end;
                false -> case (Hn =:= "setq") of
                    true -> case al_null((N =:= 2)) of
                        true -> xae_raise("Malformed setq");
                        false -> case (is_atom(al_car(Args)) andalso al_null(al_null(al_car(Args)))) of
                            true -> true;
                            false -> xae_raise(("setq target must be symbol: " ++ xae_format_sexp(al_car(Args))))
                        end
                    end;
                    false -> case (Hn =:= "while") of
                        true -> case (N < 1) of
                            true -> xae_raise("Malformed while");
                            false -> true
                        end;
                        false -> case (Hn =:= "lambda") of
                            true -> case (N < 2) of
                                true -> xae_raise("lambda requires params and body");
                                false ->
                                    _P = xae_pv_shape_lambda_params(al_car(Args)),
                                    After = al_cdr(Args),
                                    HasRet = ((is_list(After) andalso After =/= []) andalso
                                        is_atom(al_car(After)) andalso
                                        (string:lowercase(al_str(al_car(After))) =:= "->")),
                                    case al_truthy(HasRet) of
                                        true ->
                                            case (N < 4) of
                                                true -> xae_raise("lambda -> requires return type and body");
                                                false -> case al_truthy(xae_type_has_top_bang_p(al_car(al_cdr(After)))) of
                                                    true -> xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind");
                                                    false -> true
                                                end
                                            end;
                                        false -> true
                                    end
                            end;
                            false -> case ((Hn =:= "bind") orelse (Hn =:= "mv-let")) of
                                true -> case (N < 3) of
                                    true -> xae_raise("mv-let requires vars, producer, and body");
                                    false -> xae_pv_shape_lambda_bind_params(al_car(Args))
                                end;
                                false -> xae_pv_shape_form_b(Hn, Args, N)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Rejects impure setq/while/defvar up front and delegates remaining special-form shape checks.
xae_pv_shape_form(Hn, Args) ->
    case ((Hn =:= "setq") orelse (Hn =:= "while") orelse (Hn =:= "defvar")) of
        true -> xae_raise(("Pure error: Alien is strictly pure; " ++ Hn ++ " is not supported"));
        false -> xae_pv_shape_form_c(Hn, Args)
    end.

%% Verifies proper argument lists on recognized special forms before dispatching shape validation.
xae_pv_shape_form_c(Hn, Args) ->
    case al_truthy(xae_pv_shape_special_p(Hn)) of
        true ->
            N = xae_pv_plen(Args, 0),
            case (N < 0) of
                true -> xae_raise(("Malformed " ++ Hn ++ ": improper argument list"));
                false -> xae_pv_shape_form_a(Hn, Args, N)
            end;
        false -> true
    end.

%% declarations (type names, binder heads, and vector literals inside refinement predicates): every symbol is checked
%% as a binder name, skipping quoted payloads (a normalized `(quote <f64>)` literal and a Wave-T12 singleton symbol type).
xae_pv_decl(D) ->
    case is_atom(D) of
        true -> case al_truthy(xae_pv_bad_bind_p(al_str(D), nil)) of
            true -> xae_pv_forbid(al_str(D));
            false -> true
        end;
        false -> case (is_tuple(D) andalso element(1, D) =:= al_vec) of
            true -> xae_pv_decl_vec(D, 0, al_len(D));
            false -> case ((is_list(D) andalso D =/= []) andalso
                (al_car(D) =:= quote) andalso
                al_pairp(al_cdr(D)) andalso
                al_null(al_cdr(al_cdr(D)))) of
                true -> true;
                false -> case (is_list(D) andalso D =/= []) of
                    true -> xae_pv_decl_list(D);
                    false -> true
                end
            end
        end
    end.

%% Walks elements of a vector literal inside a declaration with xae-pv-decl.
% -spec xae_pv_decl_vec(any(), integer(), integer()) -> any().
xae_pv_decl_vec(V, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            _A = xae_pv_decl(al_at(V, I)),
            xae_pv_decl_vec(V, al_wrap((I + 1)), N)
    end.

%% Walks a declaration list or dotted pair validating every symbol with xae-pv-decl.
xae_pv_decl_list(D) ->
    case (is_list(D) andalso D =/= []) of
        true -> _A = xae_pv_decl(al_car(D)),
        xae_pv_decl_list(al_cdr(D));
        false -> case (D =:= nil orelse D =:= []) of
            true -> true;
            false -> xae_pv_decl(D)
        end
    end.

%% Recursively runs up-front program validation over every expression in a list.
xae_pv_exprs(Xs, Istop) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> _A = xae_pv_expr(al_car(Xs), Istop),
        xae_pv_exprs(al_cdr(Xs), Istop);
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> true;
            false -> xae_pv_expr(Xs, Istop)
        end
    end.

%% Validates only the body expressions of case/match clauses (skipping literal keys/patterns).
xae_pv_clauses_bodies(Cls) ->
    case (is_list(Cls) andalso Cls =/= []) of
        true ->
            Cl = al_car(Cls),
            _A = case (is_list(Cl) andalso Cl =/= []) of
                true -> xae_pv_exprs(al_cdr(Cl), nil);
                false -> xae_pv_expr(Cl, nil)
            end,
            xae_pv_clauses_bodies(al_cdr(Cls));
        false -> true
    end.

%% Validates both test and body expressions of every cond clause.
xae_pv_clauses_all(Cls) ->
    case (is_list(Cls) andalso Cls =/= []) of
        true ->
            Cl = al_car(Cls),
            _A = case (is_list(Cl) andalso Cl =/= []) of
                true -> xae_pv_exprs(Cl, nil);
                false -> xae_pv_expr(Cl, nil)
            end,
            xae_pv_clauses_all(al_cdr(Cls));
        false -> true
    end.

%% Validates recv-match clause timeouts (:after), guards (:when), and bodies while skipping pattern heads.
xae_pv_recv_clauses(Cls) ->
    case (is_list(Cls) andalso Cls =/= []) of
        true ->
            Cl = al_car(Cls),
            _A = case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> xae_pv_expr(Cl, nil);
                false ->
                    Pat = al_car(Cl),
                    case ((is_list(Pat) andalso Pat =/= []) andalso
                        is_atom(al_car(Pat)) andalso
                        (string:lowercase(al_str(al_car(Pat))) =:= ":after")) of
                        true ->
                            _B = xae_pv_exprs(al_cdr(Pat), nil),
                            xae_pv_exprs(al_cdr(Cl), nil);
                        false ->
                            Rest = al_cdr(Cl),
                            xae_pv_exprs(
                                case ((is_list(Rest) andalso Rest =/= []) andalso
                                    is_atom(al_car(Rest)) andalso
                                    (string:lowercase(al_str(al_car(Rest))) =:= ":when")) of
                                    true -> al_cdr(Rest);
                                    false -> Rest
                                end,
                                nil
                            )
                    end
            end,
            xae_pv_recv_clauses(al_cdr(Cls));
        false -> true
    end.

%% Validates let/par-let/let* binding names against forbidden internal symbols and checks initializer expressions.
xae_pv_let_bnds(Bnds) ->
    case (is_list(Bnds) andalso Bnds =/= []) of
        true ->
            B = al_car(Bnds),
            _A = case (is_list(B) andalso B =/= []) of
                true -> V = al_car(B),
                _N = case is_atom(V) of
                    true -> case al_truthy(xae_pv_bad_bind_p(al_str(V), true)) of
                        true -> xae_pv_forbid(al_str(V));
                        false -> true
                    end;
                    false -> case ((is_list(V) andalso V =/= []) andalso is_atom(al_car(V))) of
                        true -> _H = case al_truthy(xae_pv_bad_bind_p(al_str(al_car(V)), true)) of
                            true -> xae_pv_forbid(al_str(al_car(V)));
                            false -> true
                        end,
                        xae_pv_decl_list(al_cdr(V));
                        false -> case (is_list(V) andalso V =/= []) of
                            true -> xae_pv_decl(V);
                            false -> true
                        end
                    end
                end,
                xae_pv_exprs(al_cdr(B), nil);
                false -> case (is_atom(B) andalso al_truthy(xae_pv_bad_bind_p(al_str(B), true))) of
                    true -> xae_pv_forbid(al_str(B));
                    false -> true
                end
            end,
            xae_pv_let_bnds(al_cdr(Bnds));
        false -> true
    end.

%% Validates lambda/mv-let/bind/export binder lists against forbidden internal symbols.
xae_pv_syms_or_exprs(Xs, AllowLicm) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> case is_atom(Xs) of
                true ->
                    case al_truthy(xae_pv_bad_bind_p(al_str(Xs), AllowLicm)) of
                        true -> xae_pv_forbid(al_str(Xs));
                        false -> true
                    end;
                false -> xae_pv_expr(Xs, nil)
            end;
            false -> X = al_car(Xs),
            _A = case is_atom(X) of
                true ->
                    case al_truthy(xae_pv_bad_bind_p(al_str(X), AllowLicm)) of
                        true -> xae_pv_forbid(al_str(X));
                        false -> true
                    end;
                false -> xae_pv_expr(X, nil)
            end,
            xae_pv_syms_or_exprs(al_cdr(Xs), AllowLicm)
        end
    end.

%% Validates def/defun typed parameter lists (plain, (name type), or (name type pred)) against forbidden internal names.
xae_pv_typed_params(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> case (is_atom(Ps) andalso al_truthy(xae_pv_bad_bind_p(al_str(Ps), nil))) of
                true -> xae_pv_forbid(al_str(Ps));
                false -> true
            end;
            false -> P = al_car(Ps),
            _A = case is_atom(P) of
                true -> case al_truthy(xae_pv_bad_bind_p(al_str(P), nil)) of
                    true -> xae_pv_forbid(al_str(P));
                    false -> true
                end;
                false -> case ((is_list(P) andalso P =/= []) andalso
                    al_pairp(al_cdr(P)) andalso
                    al_pairp(al_cdr(al_cdr(P))) andalso
                    al_null(al_cdr(al_cdr(al_cdr(P))))) of
                    true -> _N = case is_atom(al_car(P)) of
                        true ->
                            case al_truthy(xae_pv_bad_bind_p(al_str(al_car(P)), nil)) of
                                true -> xae_pv_forbid(al_str(al_car(P)));
                                false -> true
                            end;
                        false -> xae_pv_decl(al_car(P))
                    end,
                    _T = xae_pv_decl(al_car(al_cdr(P))),
                    xae_pv_expr(al_nth(2, P), nil);
                    false -> case (is_list(P) andalso P =/= []) of
                        true -> xae_pv_decl(P);
                        false -> true
                    end
                end
            end,
            xae_pv_typed_params(al_cdr(Ps))
        end
    end.

%% Checks whether a def parameter list has valid bare-symbol, (name type), or (name type pred) entries.
xae_pv_param_list_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> nil;
            false -> P = al_car(Ps),
            case (is_atom(P) orelse
                ((is_list(P) andalso P =/= []) andalso
                    is_atom(al_car(P)) andalso
                    al_pairp(al_cdr(P)) andalso
                    al_null(al_cdr(al_cdr(P)))) orelse
                ((is_list(P) andalso P =/= []) andalso
                    is_atom(al_car(P)) andalso
                    al_pairp(al_cdr(P)) andalso
                    al_pairp(al_cdr(al_cdr(P))) andalso
                    al_null(al_cdr(al_cdr(al_cdr(P)))))) of
                true -> xae_pv_param_list_p(al_cdr(Ps));
                false -> nil
            end
        end
    end.

%% Fails closed when user source defines a name inside the `__xat_` namespace the trait lowering owns: such a
%% definition would silently take the place of a generated impl helper or specialization. Calls stay legal.
% -spec xae_pv_chk_xat_name(string()) -> boolean().
xae_pv_chk_xat_name(S) ->
    Low = string:lowercase(S),
    case (string_find(Low, "__xat_", 0) >= 0) of
        true -> xae_raise(("Trait error: forbidden internal compiler name " ++ Low ++ ": the __xat_ prefix is reserved for trait lowering"));
        false -> true
    end.

%% Validates a top-level def/defun name (or generic header), parameter list, optional -> return type, and body expressions;
%% a dotted parameter entry such as `(x i64 . 3)` gets the compiler frontend scan's improper-list diagnostic.
xae_pv_def_form(Args) ->
    Fn = case (is_list(Args) andalso Args =/= []) of
        true -> xae_def_hdr_name(al_car(Args));
        false -> nil
    end,
    _X = case (Fn =:= nil orelse Fn =:= []) of
        true -> true;
        false -> xae_pv_chk_xat_name(al_str(Fn))
    end,
    case ((not (Fn =:= nil orelse Fn =:= [])) andalso
        al_pairp(al_cdr(Args)) andalso
        al_truthy(xae_pv_param_list_p(al_nth(1, Args)))) of
        true ->
            _F = case al_truthy(xae_pv_bad_bind_p(al_str(Fn), nil)) of
                true -> xae_pv_forbid(al_str(Fn));
                false -> true
            end,
            _Tp = case al_pairp(al_car(Args)) of
                true -> xae_pv_decl_list(al_cdr(al_car(Args)));
                false -> true
            end,
            _P = xae_pv_typed_params(al_nth(1, Args)),
            Rest = al_cdr(al_cdr(Args)),
            case ((is_list(Rest) andalso Rest =/= []) andalso
                is_atom(al_car(Rest)) andalso
                (al_str(al_car(Rest)) =:= "->") andalso
                al_pairp(al_cdr(Rest))) of
                true ->
                    _R = xae_pv_decl(al_nth(1, Rest)),
                    xae_pv_exprs(al_cdr(al_cdr(Rest)), nil);
                false -> xae_pv_exprs(Rest, nil)
            end;
        false ->
            _D = case (is_list(Args) andalso Args =/= []) of
                true -> xae_pv_chk_dotted_params(al_cdr(Args));
                false -> true
            end,
            xae_pv_exprs(Args, nil)
    end.

%% Rejects a dotted entry in a proper def parameter list (the head of the forms after the def name) with the compiler's message.
xae_pv_chk_dotted_params(Rest) ->
    case ((is_list(Rest) andalso Rest =/= []) andalso al_truthy(xae_proper_list_p(al_car(Rest)))) of
        true -> xae_pv_chk_dotted_entries(al_car(Rest));
        false -> true
    end.

%% Walks parameter entries, raising "Malformed expression: improper argument list" at the first improper pair.
xae_pv_chk_dotted_entries(Ps) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> true;
        false -> case (al_pairp(al_car(Ps)) andalso (not al_truthy(xae_proper_list_p(al_car(Ps))))) of
            true -> xae_raise("Malformed expression: improper argument list");
            false -> xae_pv_chk_dotted_entries(al_cdr(Ps))
        end
    end.

%% Body forms of one impl method clause, skipping its `-> Type` return annotation.
xae_pv_impl_body(After) ->
    case ((is_list(After) andalso After =/= []) andalso
        is_atom(al_car(After)) andalso
        (string:lowercase(al_str(al_car(After))) =:= "->") andalso
        al_pairp(al_cdr(After))) of
        true -> al_cdr(al_cdr(After));
        false -> After
    end.

%% Validates the executable bodies of every impl method clause up front, like any other top-level code.
xae_pv_impl_clauses(Cls) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false ->
            case (al_pairp(al_car(Cls)) andalso (xae_pv_plen(al_car(Cls), 0) >= 4)) of
                true -> xae_pv_exprs(xae_pv_impl_body(al_cdr(al_cdr(al_cdr(al_car(Cls))))), nil);
                false -> true
            end,
            xae_pv_impl_clauses(al_cdr(Cls))
    end.

%% Up-front validation of a Wave-T9C declaration: a trait block holds signatures and (Wave-T11) default method
%% bodies, an impl holds method bodies; every body is validated like any other top-level code.
xae_pv_trait_form(Hn, Args) ->
    case (Hn =:= "trait") of
        true ->
            xae_pv_impl_clauses(
                xae_pv_def_items(
                    xae_trait_body_items(
                        case (is_list(Args) andalso Args =/= []) of
                            true -> al_cdr(Args);
                            false -> nil
                        end
                    ),
                    nil
                )
            );
        false ->
            xae_pv_impl_clauses(
                xae_pv_def_items(
                    case (is_list(Args) andalso Args =/= []) of
                        true -> al_cdr(Args);
                        false -> nil
                    end,
                    nil
                )
            )
    end.

%% The `(def ...)` default-method items of a trait body.
xae_pv_def_items(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Xs)) andalso al_truthy(xae_impl_def_head_p(al_car(al_car(Xs))))) of
            true -> xae_pv_def_items(al_cdr(Xs), al_cons(al_car(Xs), Acc));
            false -> xae_pv_def_items(al_cdr(Xs), Acc)
        end
    end.

%% Dispatches AST validation for lambda, bind, setq/defvar, top-level defs, struct/data/type, export, and module forms.
xae_pv_form_b(Hn, Args, Istop) ->
    case (Hn =:= "lambda") of
        true -> case (is_list(Args) andalso Args =/= []) of
            true ->
                _A = xae_pv_typed_params(al_car(Args)),
                After = al_cdr(Args),
                case ((is_list(After) andalso After =/= []) andalso
                    is_atom(al_car(After)) andalso
                    (string:lowercase(al_str(al_car(After))) =:= "->") andalso
                    al_pairp(al_cdr(After))) of
                    true ->
                        _R = xae_pv_decl(al_car(al_cdr(After))),
                        xae_pv_exprs(al_cdr(al_cdr(After)), nil);
                    false -> xae_pv_exprs(After, nil)
                end;
            false -> xae_pv_exprs(Args, nil)
        end;
        false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind")) of
            true -> case (is_list(Args) andalso Args =/= []) of
                true ->
                    _A_1 = xae_pv_typed_params(al_car(Args)),
                    xae_pv_exprs(al_cdr(Args), nil);
                false -> xae_pv_exprs(Args, nil)
            end;
            false -> case ((Hn =:= "setq") orelse (Hn =:= "defvar")) of
                true -> case ((is_list(Args) andalso Args =/= []) andalso is_atom(al_car(Args))) of
                    true ->
                        case al_truthy(xae_pv_bad_bind_p(al_str(al_car(Args)), (Hn =:= "setq"))) of
                            true -> xae_pv_forbid(al_str(al_car(Args)));
                            false -> xae_pv_exprs(al_cdr(Args), nil)
                        end;
                    false -> xae_pv_exprs(Args, nil)
                end;
                false -> case (al_truthy(Istop) andalso (Hn =:= "progn")) of
                    true -> xae_pv_exprs(Args, true);
                    false -> case (al_truthy(Istop) andalso
                        ((Hn =:= "defun") orelse (Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local"))) of
                        true -> xae_pv_def_form(Args);
                        false -> case (al_truthy(Istop) andalso
                            ((Hn =:= "defstruct") orelse (Hn =:= "struct") orelse (Hn =:= "data"))) of
                            true -> xae_pv_decl_list(Args);
                            false -> case (al_truthy(Istop) andalso ((Hn =:= "trait") orelse (Hn =:= "impl"))) of
                                true -> xae_pv_trait_form(Hn, Args);
                                false -> case ((Hn =:= "pack-dyn") andalso (is_list(Args) andalso Args =/= [])) of
                                    true -> xae_pv_decl(al_car(Args)),
                                    xae_pv_exprs(al_cdr(Args), nil);
                                    false -> case (al_truthy(Istop) andalso (Hn =:= "type")) of
                                        true -> N = xae_pv_plen(Args, 0),
                                        case (not (N =:= 2)) of
                                            true -> xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))");
                                            false ->
                                                _H = xae_parse_type_alias_hdr(al_car(Args)),
                                                xae_pv_decl_list(Args)
                                        end;
                                        false -> case (al_truthy(Istop) andalso (Hn =:= "export")) of
                                            true -> xae_pv_syms_or_exprs(Args, nil);
                                            false -> case (al_truthy(Istop) andalso (Hn =:= "module")) of
                                                true -> xae_pv_exprs(
                                                    case (is_list(Args) andalso Args =/= []) of
                                                        true -> al_cdr(Args);
                                                        false -> Args
                                                    end,
                                                    true
                                                );
                                                false -> xae_pv_exprs(Args, nil)
                                            end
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

%% Walks elements of a quasiquote list during up-front program validation.
xae_pv_qq_list(Xs, Depth) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> _A = xae_pv_qq_walk(al_car(Xs), Depth),
        xae_pv_qq_list(al_cdr(Xs), Depth);
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> true;
            false -> xae_pv_qq_walk(Xs, Depth)
        end
    end.

%% Walks elements of a quasiquote vector during up-front program validation.
xae_pv_qq_vec(V, I, N, Depth) ->
    case (I >= N) of
        true -> true;
        false ->
            _A = xae_pv_qq_walk(al_at(V, I), Depth),
            xae_pv_qq_vec(V, al_wrap((I + 1)), N, Depth)
    end.

%% Tracks quasiquote nesting depth so only depth-0 unquote/unquote-splicing holes are validated as code.
xae_pv_qq_walk(E, Depth) ->
    case (is_tuple(E) andalso element(1, E) =:= al_vec) of
        true -> xae_pv_qq_vec(E, 0, al_len(E), Depth);
        false -> case al_null((is_list(E) andalso E =/= [])) of
            true -> true;
            false -> Hd = al_car(E),
            Tl = al_cdr(E),
            case is_atom(Hd) of
                true ->
                    Hn = string:lowercase(al_str(Hd)),
                    case (((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing")) andalso
                        (is_list(Tl) andalso Tl =/= []) andalso
                        al_null(al_cdr(Tl))) of
                        true -> case (Depth =:= 0) of
                            true -> xae_pv_expr(al_car(Tl), nil);
                            false -> xae_pv_qq_walk(al_car(Tl), al_wrap((Depth - 1)))
                        end;
                        false -> case ((Hn =:= "quasiquote") andalso (is_list(Tl) andalso Tl =/= []) andalso al_null(al_cdr(Tl))) of
                            true -> xae_pv_qq_walk(al_car(Tl), al_wrap((Depth + 1)));
                            false -> _A = xae_pv_qq_walk(Hd, Depth),
                            xae_pv_qq_list(Tl, Depth)
                        end
                    end;
                false ->
                    _A_1 = xae_pv_qq_walk(Hd, Depth),
                    xae_pv_qq_list(Tl, Depth)
            end
        end
    end.

%% Duplicate binder / case-key checks (mirror of the compiler's xa-chk-dup-form; same messages)
%% Extracts the bare symbol name from a plain or (name ...) binder form for duplicate-binder checking.
xae_pv_binder_name(B) ->
    case is_atom(B) of
        true -> B;
        false -> case ((is_list(B) andalso B =/= []) andalso is_atom(al_car(B))) of
            true -> al_car(B);
            false -> nil
        end
    end.

%% Rejects case-insensitive duplicate parameter or variable names in def/lambda/bind/mv-let forms.
xae_pv_dup_binders(Xs, Seen, What, Ctx) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> true;
        false ->
            Nm = xae_pv_binder_name(al_car(Xs)),
            case (Nm =:= nil orelse Nm =:= []) of
                true -> xae_pv_dup_binders(al_cdr(Xs), Seen, What, Ctx);
                false ->
                    Key = string:lowercase(al_str(Nm)),
                    case maps:is_key(Key, Seen) of
                        true -> xae_raise(("Duplicate " ++ What ++ " " ++ al_str(Nm) ++ " in " ++ Ctx));
                        false -> xae_pv_dup_binders(al_cdr(Xs), al_put(Seen, Key, true), What, Ctx)
                    end
            end
    end.

%% Rejects case-insensitive duplicate binding names in let and par-let forms.
xae_pv_dup_let_bnds(Bnds, Seen, Hn) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> true;
        false ->
            B = al_car(Bnds),
            Nm = case (is_list(B) andalso B =/= []) of
                true -> xae_pv_binder_name(al_car(B));
                false -> xae_pv_binder_name(B)
            end,
            case (Nm =:= nil orelse Nm =:= []) of
                true -> xae_pv_dup_let_bnds(al_cdr(Bnds), Seen, Hn);
                false ->
                    Key = string:lowercase(al_str(Nm)),
                    case maps:is_key(Key, Seen) of
                        true -> xae_raise(("Duplicate binding " ++ al_str(Nm) ++ " in " ++ Hn));
                        false -> xae_pv_dup_let_bnds(al_cdr(Bnds), al_put(Seen, Key, true), Hn)
                    end
            end
    end.

%% Encodes a case datum with a type prefix (y:/n:/s:/o:) so distinct types with matching string forms do not collide.
xae_pv_case_key_tag(K) ->
    case (K =:= nil orelse K =:= []) of
        true -> "o:nil";
        false -> case is_atom(K) of
            true -> ("y:" ++ string:lowercase(al_str(K)));
            false -> case is_number(K) of
                true -> ("n:" ++ al_str(K));
                false -> case is_list(K) of
                    true -> ("s:" ++ K);
                    false -> ("o:" ++ al_str(K))
                end
            end
        end
    end.

%% Checks a clause's case keys against already-seen tags, raising on duplicate case keys.
xae_pv_case_keys(Ks, Seen) ->
    case al_null((is_list(Ks) andalso Ks =/= [])) of
        true -> Seen;
        false ->
            Tag = xae_pv_case_key_tag(al_car(Ks)),
            case maps:is_key(Tag, Seen) of
                true ->
                    xae_raise(
                        ("Duplicate case key " ++ case al_null(al_car(Ks)) of
                            true -> "nil";
                            false -> al_str(al_car(Ks))
                        end)
                    );
                false -> xae_pv_case_keys(al_cdr(Ks), al_put(Seen, Tag, true))
            end
    end.

%% Scans all non-else clauses of a case form to reject duplicate datum keys across arms.
xae_pv_case_dups(Cls, Seen) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_null(xae_pv_case_else_p(al_car(Cl)))) of
                true ->
                    Hd = al_car(Cl),
                    xae_pv_case_dups(
                        al_cdr(Cls),
                        xae_pv_case_keys(
                            case (is_list(Hd) andalso Hd =/= []) of
                                true -> Hd;
                                false -> case (Hd =:= nil orelse Hd =:= []) of
                                    true -> nil;
                                    false -> [Hd]
                                end
                            end,
                            Seen
                        )
                    );
                false -> xae_pv_case_dups(al_cdr(Cls), Seen)
            end
    end.

%% Dispatches up-front duplicate binder and duplicate case-key checks for binding and case forms.
xae_pv_dup_form(Hn, Args) ->
    case ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) of
        true -> Fn = case (is_list(Args) andalso Args =/= []) of
            true -> xae_def_hdr_name(al_car(Args));
            false -> nil
        end,
        case ((not (Fn =:= nil orelse Fn =:= [])) andalso al_pairp(al_cdr(Args))) of
            true -> xae_pv_dup_binders(al_nth(1, Args), #{}, "parameter", al_str(Fn));
            false -> true
        end;
        false -> case (Hn =:= "lambda") of
            true -> case (is_list(Args) andalso Args =/= []) of
                true -> xae_pv_dup_binders(al_car(Args), #{}, "parameter", "lambda");
                false -> true
            end;
            false -> case ((Hn =:= "bind") orelse (Hn =:= "mv-let")) of
                true -> case (is_list(Args) andalso Args =/= []) of
                    true -> xae_pv_dup_binders(al_car(Args), #{}, "variable", Hn);
                    false -> true
                end;
                false -> case ((Hn =:= "let") orelse (Hn =:= "par-let")) of
                    true -> case (is_list(Args) andalso Args =/= []) of
                        true -> xae_pv_dup_let_bnds(al_car(Args), #{}, Hn);
                        false -> true
                    end;
                    false -> case ((Hn =:= "case") andalso (is_list(Args) andalso Args =/= [])) of
                        true -> xae_pv_case_dups(al_cdr(Args), #{});
                        false -> true
                    end
                end
            end
        end
    end.

%% Validates one special form or call expression for shape, duplicates, forbidden ops, and sub-expressions.
xae_pv_form(Hd, Hn, Args, Istop) ->
    _Shape = xae_pv_shape_form(Hn, Args),
    _Dup = case (Hn =:= "quote") of
        true -> true;
        false -> xae_pv_dup_form(Hn, Args)
    end,
    case (Hn =:= "quote") of
        true -> true;
        false -> case (Hn =:= "quasiquote") of
            true -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                true -> xae_pv_qq_walk(al_car(Args), 0);
                false -> xae_raise("quasiquote expects 1 arg")
            end;
            false -> case (Hn =:= "__xa_vec_lit") of
                true -> case (xae_pv_plen(Args, 0) < 0) of
                    true -> xae_raise("Malformed vector literal: improper argument list");
                    false -> true
                end;
                false -> case al_truthy(xae_pv_bad_op_head_p(Hn)) of
                    true -> xae_pv_forbid(al_str(Hd));
                    false -> case ((Hn =:= "let") orelse (Hn =:= "par-let") orelse (Hn =:= "let*")) of
                        true -> case (is_list(Args) andalso Args =/= []) of
                            true ->
                                _A = xae_pv_let_bnds(al_car(Args)),
                                xae_pv_exprs(al_cdr(Args), nil);
                            false -> xae_pv_exprs(Args, nil)
                        end;
                        false -> case (Hn =:= "cond") of
                            true -> xae_pv_clauses_all(Args);
                            false -> case (Hn =:= "case") of
                                true -> case (is_list(Args) andalso Args =/= []) of
                                    true ->
                                        _A_1 = xae_pv_expr(al_car(Args), nil),
                                        xae_pv_clauses_bodies(al_cdr(Args));
                                    false -> xae_pv_exprs(Args, nil)
                                end;
                                false -> case (Hn =:= "match") of
                                    true -> case (is_list(Args) andalso Args =/= []) of
                                        true ->
                                            _A_2 = xae_pv_expr(al_car(Args), nil),
                                            _D = xae_t18_walk_cls_dflts(al_cdr(Args), fun(E) -> xae_pv_expr(E, nil) end),
                                            xae_pv_clauses_bodies(al_cdr(Args));
                                        false -> xae_pv_exprs(Args, nil)
                                    end;
                                    false -> case (Hn =:= "recv-match") of
                                        true -> xae_t18_walk_cls_dflts(Args, fun(E_1) -> xae_pv_expr(E_1, nil) end),
                                        xae_pv_recv_clauses(Args);
                                        false -> case ((Hn =:= "if-some") orelse (Hn =:= "when-some")) of
                                            true -> xae_t18_pv_some(Hn, Args);
                                            false -> case ((Hn =:= "if-match") orelse (Hn =:= "when-match")) of
                                                true -> xae_t18_pv_ifmatch(Hn, Args);
                                                false -> xae_pv_form_b(Hn, Args, Istop)
                                            end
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

%% Recursively validates a single expression node for forbidden symbols and malformed special forms.
xae_pv_expr(E, Istop) ->
    case is_atom(E) of
        true -> case (al_null((E =:= nil orelse E =:= [])) andalso al_truthy(xae_pv_bad_val_sym_p(al_str(E)))) of
            true -> xae_pv_forbid(al_str(E));
            false -> true
        end;
        false -> case al_null((is_list(E) andalso E =/= [])) of
            true -> true;
            false -> case is_atom(al_car(E)) of
                true -> xae_pv_form(al_car(E), string:lowercase(al_str(al_car(E))), al_cdr(E), Istop);
                false -> xae_pv_exprs(E, nil)
            end
        end
    end.

%% Entry point running full up-front compiler-parity program validation across top-level forms.
xae_prevalidate(Forms) ->
    xae_pv_exprs(Forms, true).

%% Pre-macro internal-op scan (runs even when defmacro is present so unexpanded
%% defmacro bodies, discarded macro args, and def/def- __xam_* names are checked).
%% Walks a quasiquote list during the pre-macro internal-op scan.
xae_pvi_qq_list(Xs, Depth) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> _A = xae_pvi_qq_walk(al_car(Xs), Depth),
        xae_pvi_qq_list(al_cdr(Xs), Depth);
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> true;
            false -> xae_pvi_qq_walk(Xs, Depth)
        end
    end.

%% Walks a quasiquote vector during the pre-macro internal-op scan.
xae_pvi_qq_vec(V, I, N, Depth) ->
    case (I >= N) of
        true -> true;
        false ->
            _A = xae_pvi_qq_walk(al_at(V, I), Depth),
            xae_pvi_qq_vec(V, al_wrap((I + 1)), N, Depth)
    end.

%% Tracks quasiquote nesting depth during the pre-macro scan to check depth-0 unquote holes for forbidden ops.
xae_pvi_qq_walk(E, Depth) ->
    case (is_tuple(E) andalso element(1, E) =:= al_vec) of
        true -> xae_pvi_qq_vec(E, 0, al_len(E), Depth);
        false -> case al_null((is_list(E) andalso E =/= [])) of
            true -> true;
            false -> Hd = al_car(E),
            Tl = al_cdr(E),
            case is_atom(Hd) of
                true ->
                    Hn = string:lowercase(al_str(Hd)),
                    case (((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing")) andalso
                        (is_list(Tl) andalso Tl =/= []) andalso
                        al_null(al_cdr(Tl))) of
                        true -> case (Depth =:= 0) of
                            true -> xae_pvi_expr(al_car(Tl));
                            false -> xae_pvi_qq_walk(al_car(Tl), al_wrap((Depth - 1)))
                        end;
                        false -> case ((Hn =:= "quasiquote") andalso (is_list(Tl) andalso Tl =/= []) andalso al_null(al_cdr(Tl))) of
                            true -> xae_pvi_qq_walk(al_car(Tl), al_wrap((Depth + 1)));
                            false -> _A = xae_pvi_qq_walk(Hd, Depth),
                            xae_pvi_qq_list(Tl, Depth)
                        end
                    end;
                false ->
                    _A_1 = xae_pvi_qq_walk(Hd, Depth),
                    xae_pvi_qq_list(Tl, Depth)
            end
        end
    end.

%% Checks let/par-let/let* bindings for forbidden __xa_/__xam_ symbols before macro expansion runs.
xae_pvi_let_bnds(Bnds) ->
    case (is_list(Bnds) andalso Bnds =/= []) of
        true ->
            B = al_car(Bnds),
            _A = case (is_list(B) andalso B =/= []) of
                true -> V = al_car(B),
                _N = case is_atom(V) of
                    true -> case al_truthy(xae_pv_bad_bind_p(al_str(V), true)) of
                        true -> xae_pv_forbid(al_str(V));
                        false -> true
                    end;
                    false -> case ((is_list(V) andalso V =/= []) andalso is_atom(al_car(V))) of
                        true -> _H = case al_truthy(xae_pv_bad_bind_p(al_str(al_car(V)), true)) of
                            true -> xae_pv_forbid(al_str(al_car(V)));
                            false -> true
                        end,
                        xae_pv_decl_list(al_cdr(V));
                        false -> case (is_list(V) andalso V =/= []) of
                            true -> xae_pv_decl(V);
                            false -> true
                        end
                    end
                end,
                xae_pvi_list(al_cdr(B));
                false -> case (is_atom(B) andalso al_truthy(xae_pv_bad_bind_p(al_str(B), true))) of
                    true -> xae_pv_forbid(al_str(B));
                    false -> true
                end
            end,
            xae_pvi_let_bnds(al_cdr(Bnds));
        false -> true
    end.

%% Runs the pre-macro internal-op scan across every form in a list.
xae_pvi_list(Xs) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> _A = xae_pvi_expr(al_car(Xs)),
        xae_pvi_list(al_cdr(Xs));
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> true;
            false -> xae_pvi_expr(Xs)
        end
    end.

%% Rejects forbidden internal prefixes in defmacro parameter lists before macro registration.
xae_pvi_mac_params(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case is_atom(Ps) of
            true -> Low = string:lowercase(al_str(Ps)),
            case (al_truthy(xae_pv_xa_pfx_p(Low)) orelse
                al_truthy(xae_mac_xam_pfx_p(Low)) orelse
                al_truthy(xae_pv_internal_op_p(Low))) of
                true -> xae_pv_forbid(al_str(Ps));
                false -> true
            end;
            false -> case (is_list(Ps) andalso Ps =/= []) of
                true -> _A = xae_pvi_mac_params(al_car(Ps)),
                xae_pvi_mac_params(al_cdr(Ps));
                false -> true
            end
        end
    end.

%% Rejects forbidden internal prefixes in def/defun parameter names, types, and refinement predicates pre-macro.
xae_pvi_def_params(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case is_atom(Ps) of
            true -> case al_truthy(xae_pv_bad_bind_p(al_str(Ps), nil)) of
                true -> xae_pv_forbid(al_str(Ps));
                false -> true
            end;
            false -> case (is_list(Ps) andalso Ps =/= []) of
                true -> P = al_car(Ps),
                _A = case is_atom(P) of
                    true -> case al_truthy(xae_pv_bad_bind_p(al_str(P), nil)) of
                        true -> xae_pv_forbid(al_str(P));
                        false -> true
                    end;
                    false -> case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P)) andalso al_pairp(al_cdr(al_cdr(P)))) of
                        true -> _N = case is_atom(al_car(P)) of
                            true ->
                                case al_truthy(xae_pv_bad_bind_p(al_str(al_car(P)), nil)) of
                                    true -> xae_pv_forbid(al_str(al_car(P)));
                                    false -> true
                                end;
                            false -> xae_pv_decl(al_car(P))
                        end,
                        _T = xae_pv_decl(al_car(al_cdr(P))),
                        xae_pvi_list(al_cdr(al_cdr(P)));
                        false -> case (is_list(P) andalso P =/= []) of
                            true -> xae_pv_decl(P);
                            false -> true
                        end
                    end
                end,
                xae_pvi_def_params(al_cdr(Ps));
                false -> true
            end
        end
    end.

%% Pre-macro AST walker rejecting forbidden internal ops and malformed quote/quasiquote/vector literals even in unexpanded code.
xae_pvi_expr(E) ->
    case is_atom(E) of
        true -> case ((not (E =:= nil orelse E =:= [])) andalso al_truthy(xae_pv_bad_val_sym_p(al_str(E)))) of
            true -> xae_pv_forbid(al_str(E));
            false -> true
        end;
        false -> case (not (is_list(E) andalso E =/= [])) of
            true -> true;
            false -> case is_atom(al_car(E)) of
                true -> Hd = al_car(E),
                Hn = string:lowercase(al_str(Hd)),
                Tl = al_cdr(E),
                case (Hn =:= "quote") of
                    true -> case ((is_list(Tl) andalso Tl =/= []) andalso al_null(al_cdr(Tl))) of
                        true -> true;
                        false -> xae_raise("Malformed quote: expects 1 argument")
                    end;
                    false -> case (Hn =:= "__xa_vec_lit") of
                        true -> case (xae_pv_plen(Tl, 0) < 0) of
                            true -> xae_raise("Malformed vector literal: improper argument list");
                            false -> true
                        end;
                        false -> case (Hn =:= "quasiquote") of
                            true -> case ((is_list(Tl) andalso Tl =/= []) andalso al_null(al_cdr(Tl))) of
                                true -> xae_pvi_qq_walk(al_car(Tl), 0);
                                false -> xae_raise("quasiquote expects 1 arg")
                            end;
                            false -> case al_truthy(xae_pv_bad_op_head_p(Hn)) of
                                true -> xae_pv_forbid(al_str(Hd));
                                false -> case ((Hn =:= "let") orelse (Hn =:= "par-let") orelse (Hn =:= "let*")) of
                                    true -> case (is_list(Tl) andalso Tl =/= []) of
                                        true ->
                                            _A = xae_pvi_let_bnds(al_car(Tl)),
                                            xae_pvi_list(al_cdr(Tl));
                                        false -> xae_pvi_list(Tl)
                                    end;
                                    false -> case (Hn =:= "defmacro") of
                                        true -> _N = case ((is_list(Tl) andalso Tl =/= []) andalso
                                            is_atom(al_car(Tl)) andalso
                                            al_truthy(xae_pv_bad_bind_p(al_str(al_car(Tl)), nil))) of
                                            true -> xae_pv_forbid(al_str(al_car(Tl)));
                                            false -> true
                                        end,
                                        case ((is_list(Tl) andalso Tl =/= []) andalso al_pairp(al_cdr(Tl))) of
                                            true ->
                                                _P = xae_pvi_mac_params(al_car(al_cdr(Tl))),
                                                xae_pvi_list(al_cdr(al_cdr(Tl)));
                                            false ->
                                                xae_pvi_list(
                                                    case (is_list(Tl) andalso Tl =/= []) of
                                                        true -> al_cdr(Tl);
                                                        false -> Tl
                                                    end
                                                )
                                        end;
                                        false -> case ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) of
                                            true -> Fn = case (is_list(Tl) andalso Tl =/= []) of
                                                true -> xae_def_hdr_name(al_car(Tl));
                                                false -> nil
                                            end,
                                            _N_1 = case ((not (Fn =:= nil orelse Fn =:= [])) andalso al_truthy(xae_pv_bad_bind_p(al_str(Fn), nil))) of
                                                true -> xae_pv_forbid(al_str(Fn));
                                                false -> true
                                            end,
                                            _Tp = case ((is_list(Tl) andalso Tl =/= []) andalso al_pairp(al_car(Tl))) of
                                                true -> xae_pv_decl_list(al_cdr(al_car(Tl)));
                                                false -> true
                                            end,
                                            case ((is_list(Tl) andalso Tl =/= []) andalso al_pairp(al_cdr(Tl))) of
                                                true ->
                                                    _P_1 = xae_pvi_def_params(al_car(al_cdr(Tl))),
                                                    xae_pvi_list(al_cdr(al_cdr(Tl)));
                                                false ->
                                                    xae_pvi_list(
                                                        case (is_list(Tl) andalso Tl =/= []) of
                                                            true -> al_cdr(Tl);
                                                            false -> Tl
                                                        end
                                                    )
                                            end;
                                            false -> xae_pvi_list(Tl)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> xae_pvi_list(E)
            end
        end
    end.

%% Pre-macro internal-op scan for one top-level form, treating only top-level/module/progn `(type ...)` as declarations.
xae_pvi_top(E) ->
    case ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E))) of
        true ->
            Hn = string:lowercase(al_str(al_car(E))),
            Tl = al_cdr(E),
            case (Hn =:= "type") of
                true -> xae_pv_decl_list(Tl);
                false -> case (Hn =:= "progn") of
                    true -> xae_pvi_top_list(Tl);
                    false -> case ((Hn =:= "module") andalso (is_list(Tl) andalso Tl =/= [])) of
                        true -> xae_pvi_top_list(al_cdr(Tl));
                        false -> xae_pvi_expr(E)
                    end
                end
            end;
        false -> xae_pvi_expr(E)
    end.

%% Runs the top-level pre-macro internal-op scan across a sequence of top-level forms.
xae_pvi_top_list(Xs) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> _A = xae_pvi_top(al_car(Xs)),
        xae_pvi_top_list(al_cdr(Xs));
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> true;
            false -> xae_pvi_expr(Xs)
        end
    end.

%% Entry point running the pre-macro internal-op scan over a raw program before defmacro expansion.
xae_pvi_forms(Forms) ->
    xae_pvi_top_list(Forms).

%% Evaluates a sequence of top-level forms in order, threading genv and returning the final form's value.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_eval_forms_loop(Forms, Genv, Last) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> {values, Last, Genv};
        false ->
            {values, V, Ng} = xae_eval(al_car(Forms), Genv),
            xae_eval_forms_loop(al_cdr(Forms), Ng, V)
    end.

%% Adds one non-&rest parameter or binding symbol into a macro-shadowing lexical map.
xae_mac_bind_one(P, Lex) ->
    S = case (is_list(P) andalso P =/= []) of
        true -> al_car(P);
        false -> P
    end,
    case (is_atom(S) andalso (not (S =:= nil orelse S =:= [])) andalso (not (S =:= '&rest'))) of
        true -> al_put(Lex, string:lowercase(al_str(S)), true);
        false -> Lex
    end.

%% Adds a proper or dotted parameter list into a macro-shadowing lexical map.
xae_mac_bind_ps(Ps, Lex) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Lex;
        false -> case (is_list(Ps) andalso Ps =/= []) of
            true -> xae_mac_bind_ps(al_cdr(Ps), xae_mac_bind_one(al_car(Ps), Lex));
            false -> xae_mac_bind_one(Ps, Lex)
        end
    end.

%% Fast-path check testing whether a program (including inside modules) defines any defmacro.
xae_has_defmacro_p(Forms) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Forms)) andalso is_atom(al_car(al_car(Forms)))) of
            true -> Hn = string:lowercase(al_str(al_car(al_car(Forms)))),
            case (Hn =:= "defmacro") of
                true -> true;
                false -> case ((Hn =:= "module") andalso
                    al_pairp(al_cdr(al_car(Forms))) andalso
                    al_pairp(al_cdr(al_cdr(al_car(Forms))))) of
                    true -> case xae_has_defmacro_p(al_cdr(al_cdr(al_car(Forms)))) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xae_has_defmacro_p(al_cdr(Forms))
                    end;
                    false -> xae_has_defmacro_p(al_cdr(Forms))
                end
            end;
            false -> xae_has_defmacro_p(al_cdr(Forms))
        end
    end.

%% Detects !cap annotations on defmacro bodies so impure macros can be rejected.
xae_mac_cap_spec_p(X) ->
    case xae_sym_bang_p(X) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(X) andalso X =/= []) of true -> xae_sym_bang_p(al_car(X)); false -> nil end
    end.

%% Checks whether a symbol carries the reserved __xam_ internal macro-expander prefix.
xae_mac_xam_pfx_p(S) ->
    Low = string:lowercase(S),
    ((al_len(Low) >= 6) andalso (al_sub(Low, 0, 6) =:= "__xam_")).

%% Lists special forms, contract/proof keywords, and reserved prefixes that cannot be named by defmacro.
xae_mac_reserved_p(Hn) ->
    ((Hn =:= "nil") orelse
        (Hn =:= "t") orelse
        (Hn =:= "quote") orelse
        (Hn =:= "quasiquote") orelse
        (Hn =:= "unquote") orelse
        (Hn =:= "unquote-splicing") orelse
        (Hn =:= "if") orelse
        (Hn =:= "cond") orelse
        (Hn =:= "case") orelse
        (Hn =:= "match") orelse
        (Hn =:= "recv-match") orelse
        (Hn =:= "if-some") orelse
        (Hn =:= "when-some") orelse
        (Hn =:= "if-match") orelse
        (Hn =:= "when-match") orelse
        (Hn =:= "let") orelse
        (Hn =:= "let*") orelse
        (Hn =:= "par-let") orelse
        (Hn =:= "mv-let") orelse
        (Hn =:= "bind") orelse
        (Hn =:= "lambda") orelse
        (Hn =:= "progn") orelse
        (Hn =:= "and") orelse
        (Hn =:= "or") orelse
        (Hn =:= "def") orelse
        (Hn =:= "defun") orelse
        (Hn =:= "def-") orelse
        (Hn =:= "defun-local") orelse
        (Hn =:= "defmacro") orelse
        (Hn =:= "struct") orelse
        (Hn =:= "defstruct") orelse
        (Hn =:= "data") orelse
        (Hn =:= "newtype") orelse
        (Hn =:= "type") orelse
        (Hn =:= "trait") orelse
        (Hn =:= "impl") orelse
        (Hn =:= "pack-dyn") orelse
        (Hn =:= "module") orelse
        (Hn =:= "import") orelse
        (Hn =:= "export") orelse
        (Hn =:= "law") orelse
        (Hn =:= "bidi-law") orelse
        (Hn =:= "verify-theorem") orelse
        (Hn =:= "requires") orelse
        (Hn =:= "ensures") orelse
        (Hn =:= "decreases") orelse
        (Hn =:= "setq") orelse
        (Hn =:= "defvar") orelse
        (Hn =:= "while") orelse
        (Hn =:= "with-arena") orelse
        (Hn =:= "catch-return") orelse
        (Hn =:= "return-val") orelse
        (Hn =:= "values") orelse
        (Hn =:= "future") orelse
        (Hn =:= "map") orelse
        (Hn =:= "->>") orelse
        ((al_len(Hn) >= 5) andalso (al_sub(Hn, 0, 5) =:= "__xa_")) orelse
        ((al_len(Hn) >= 6) andalso (al_sub(Hn, 0, 6) =:= "__xam_")) orelse
        ((al_len(Hn) >= 7) andalso (al_sub(Hn, 0, 7) =:= "xa-std-")) orelse
        ((al_len(Hn) >= 8) andalso (al_sub(Hn, 0, 8) =:= "xa-pvec-"))).

%% Parses the numeric expansion id out of a __mg_<id>_... gensym name (bounded 61-bit fixnum), returning -1 if malformed or overflow.
% -spec xae_mac_mgid_loop(string(), integer(), integer(), integer()) -> integer().
xae_mac_mgid_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> -1;
        false ->
            C = al_at(S, I),
            case (C =:= 95) of
                true -> case (I > 5) of
                    true -> Acc;
                    false -> -1
                end;
                false -> case ((C >= 48) andalso (C =< 57)) of
                    true -> D = al_wrap((C - 48)),
                    case ((Acc > 115292150460684697) orelse ((Acc =:= 115292150460684697) andalso (D > 5))) of
                        true -> -1;
                        false -> xae_mac_mgid_loop(S, al_wrap((I + 1)), N, al_wrap((al_wrap((Acc * 10)) + D)))
                    end;
                    false -> -1
                end
            end
    end.

%% Collects all __mg_<id>_... gensym symbols passed into a macro via its arguments as legitimate pass-throughs.
% -spec xae_mac_mg_collect(list(any()), xae_str_set()) -> xae_str_set().
xae_mac_mg_collect(Stk, Am) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Am;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> S = string:lowercase(al_str(X)),
                case ((al_len(S) >= 7) andalso
                    (al_sub(S, 0, 5) =:= "__mg_") andalso
                    (xae_mac_mgid_loop(S, 5, al_len(S), 0) >= 0)) of
                    true -> xae_mac_mg_collect(Rem, al_put(Am, S, true));
                    false -> xae_mac_mg_collect(Rem, Am)
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xae_mac_mg_collect([al_car(X) | al_cons(al_cdr(X), Rem)], Am);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xae_mac_mg_collect(xae_push_vec_work(X, al_wrap((al_len(X) - 1)), Rem), Am);
                        false -> xae_mac_mg_collect(Rem, Am)
                    end
                end
            end
    end.

%% Macro output may only contain gensym-prefixed (__mg_<id>_...) symbols that this expansion generated itself
%% (id == its own expansion id) or that were handed to it in its arguments; anything else is a forged name.
%% Inserts a list of allowed keys into a membership set map.
% -spec xae_mac_ids_put(list(K), #{K => boolean()}) -> #{K => boolean()}.
xae_mac_ids_put(Ids, Am) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> Am;
        false -> xae_mac_ids_put(al_cdr(Ids), al_put(Am, al_car(Ids), true))
    end.

%% a name derived from a received/defined gensym: the full name followed by a suffix whose first character is not alphanumeric
% -spec xae_mac_derived_p(string(), xae_str_set(), integer(), integer()) -> boolean().
xae_mac_derived_p(S, Am, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            C = al_at(S, I),
            (not (((C >= 48) andalso (C =< 57)) orelse
            ((C >= 97) andalso (C =< 122)) orelse
            ((C >= 65) andalso (C =< 90))))
        end) of
            true -> case maps:is_key(al_sub(S, 0, I), Am) of
                true -> true;
                false -> xae_mac_derived_p(S, Am, al_wrap((I + 1)), N)
            end;
            false -> xae_mac_derived_p(S, Am, al_wrap((I + 1)), N)
        end
    end.

%% Checks whether a lowercased symbol name already appears anywhere in a macro's call arguments (pass-through check).
% -spec xae_mac_sym_in_loop(list(any()), string()) -> boolean().
xae_mac_sym_in_loop(Stk, Target) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> case (string:lowercase(al_str(X)) =:= Target) of
                    true -> true;
                    false -> xae_mac_sym_in_loop(Rem, Target)
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xae_mac_sym_in_loop([al_car(X) | al_cons(al_cdr(X), Rem)], Target);
                    false -> case al_truthy(xae_raw_struct_p(X)) of
                        true -> xae_mac_sym_in_loop(al_cons(xae_raw_struct_inner(X), Rem), Target);
                        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                            true -> xae_mac_sym_in_loop(xae_push_vec_work(X, al_wrap((al_len(X) - 1)), Rem), Target);
                            false -> xae_mac_sym_in_loop(Rem, Target)
                        end
                    end
                end
            end
    end.

%% Audits macro expansion output, rejecting emitted __xa_/__xam_ internals, another module's private symbols not passed
%% in args, forged/colliding __mg_ gensyms and values with no source syntax; returns the gensym map.
% -spec xae_mac_chk_out_loop(list(any()), any(), any(), any(), xae_str_list(), #{string() => any()}, xae_str_map(), any()) -> #{string() => any()}.
xae_mac_chk_out_loop(Stk, Args, Mid, Am, Dids, Gm, Privmap, MacOwn) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Gm;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> S = string:lowercase(al_str(X)),
                case (((al_len(S) >= 5) andalso (al_sub(S, 0, 5) =:= "__xa_")) orelse
                    ((al_len(S) >= 6) andalso (al_sub(S, 0, 6) =:= "__xam_"))) of
                    true -> xae_raise(("Macro output cannot emit internal symbol " ++ al_str(X)));
                    false -> case ((al_len(Privmap) > 0) andalso
                        al_truthy(begin
                            Pm = maps:get(S, Privmap, nil),
                            ((not (Pm =:= nil orelse Pm =:= [])) andalso
                                ((MacOwn =:= nil orelse MacOwn =:= []) orelse (not (Pm =:= MacOwn))) andalso
                                (not al_truthy(xae_mac_sym_in_loop([Args], S))))
                        end)) of
                        true -> Pm_1 = maps:get(S, Privmap, nil),
                        xae_raise(("Module error: symbol " ++ al_sub(S, al_wrap((al_len(Pm_1) + 1)), al_len(S)) ++ " is not exported by module " ++ Pm_1));
                        false -> case ((al_len(S) >= 7) andalso (al_sub(S, 0, 5) =:= "__mg_")) of
                            true -> Id = xae_mac_mgid_loop(S, 5, al_len(S), 0),
                            case (Id < 0) of
                                true -> xae_mac_chk_out_loop(Rem, Args, Mid, Am, Dids, Gm, Privmap, MacOwn);
                                false -> case (Id == Mid) of
                                    true -> xae_mac_chk_out_loop(Rem, Args, Mid, Am, Dids, al_put(Gm, S, Mid), Privmap, MacOwn);
                                    false -> Am2 = case is_number(Am) of
                                        true -> xae_mac_ids_put(Dids, xae_mac_mg_collect([Args], #{}));
                                        false -> Am
                                    end,
                                    case maps:is_key(S, Am2) of
                                        true -> xae_mac_chk_out_loop(Rem, Args, Mid, Am2, Dids, Gm, Privmap, MacOwn);
                                        false -> case (al_truthy(xae_mac_derived_p(S, Am2, 7, al_len(S))) andalso
                                            al_truthy(begin
                                                Ow = maps:get(S, Gm, nil),
                                                ((Ow =:= nil orelse Ow =:= []) orelse (Ow =:= Mid))
                                            end)) of
                                            true -> xae_mac_chk_out_loop(Rem, Args, Mid, Am2, Dids, al_put(Gm, S, Mid), Privmap, MacOwn);
                                            false -> xae_raise(("Macro output cannot emit reserved gensym symbol " ++ al_str(X)))
                                        end
                                    end
                                end
                            end;
                            false -> xae_mac_chk_out_loop(Rem, Args, Mid, Am, Dids, Gm, Privmap, MacOwn)
                        end
                    end
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> case (is_atom(al_car(X)) andalso
                        al_truthy(begin
                            Sh = string:lowercase(al_str(al_car(X))),
                            ((Sh =:= "__xa_vec_lit") orelse (not al_null(xae_shielded_bi_alias_name(Sh))))
                        end)) of
                        true -> xae_mac_chk_out_loop(al_cons(al_cdr(X), Rem), Args, Mid, Am, Dids, Gm, Privmap, MacOwn);
                        false ->
                            xae_mac_chk_out_loop(
                                [al_car(X) | al_cons(al_cdr(X), Rem)],
                                Args,
                                Mid,
                                Am,
                                Dids,
                                Gm,
                                Privmap,
                                MacOwn
                            )
                    end;
                    false -> case al_truthy(xae_raw_struct_p(X)) of
                        true -> xae_mac_chk_out_loop(
                            al_cons(xae_raw_struct_inner(X), Rem),
                            Args,
                            Mid,
                            Am,
                            Dids,
                            Gm,
                            Privmap,
                            MacOwn
                        );
                        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                            true -> xae_mac_chk_out_loop(
                                xae_push_vec_work(X, al_wrap((al_len(X) - 1)), Rem),
                                Args,
                                Mid,
                                Am,
                                Dids,
                                Gm,
                                Privmap,
                                MacOwn
                            );
                            false -> case ((X =:= nil orelse X =:= []) orelse is_number(X) orelse is_float(X) orelse is_list(X)) of
                                true -> xae_mac_chk_out_loop(Rem, Args, Mid, Am, Dids, Gm, Privmap, MacOwn);
                                false -> xae_raise(
                                    ("Macro output cannot contain a value with no source syntax: " ++ case al_truthy(xae_futurep(X)) of
                                        true -> "#<future>";
                                        false -> format_sexp(X)
                                    end)
                                )
                            end
                        end
                    end
                end
            end
    end.

%% Push each form of a proper or dotted list onto `stk` as `(in-progn . form)` for `xae-mac-chk-progn-defmacro`.
xae_mac_tag_forms(Xs, InPg, Stk) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xae_mac_tag_forms(al_cdr(Xs), InPg, al_cons(al_cons(InPg, al_car(Xs)), Stk));
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> Stk;
            false -> al_cons(al_cons(InPg, Xs), Stk)
        end
    end.

%% Splices every proper `progn` nested in forms the macro expander walks, as the compiler's walker splices each progn
%% it reaches (`__xam_tl`); only a top-level progn mentioning a macro of the current wave enters it (a user progn that
%% mentions none stays one top-level expression, see `xae-chk-top-progn-decls`).
xae_mac_flat_progns(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case ((xae_top_head(al_car(Xs)) =:= "progn") andalso al_truthy(xae_proper_list_p(al_car(Xs)))) of
            true -> xae_mac_flat_progns((al_cdr(al_car(Xs)) ++ al_cdr(Xs)), Acc);
            false -> xae_mac_flat_progns(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Top-level-only declaration heads: one directly inside a top-level progn that is no macro-expansion container is
%% compiled as a call of that unbound name (a top-level user function of the same name is called instead).
% -spec xae_progn_decl_head_p(string(), xae_str_set()) -> boolean().
xae_progn_decl_head_p(Hn, Defs) ->
    ((not maps:is_key(Hn, Defs)) andalso
        ((Hn =:= "def") orelse
            (Hn =:= "def-") orelse
            (Hn =:= "defun") orelse
            (Hn =:= "defun-local") orelse
            (Hn =:= "struct") orelse
            (Hn =:= "defstruct") orelse
            (Hn =:= "data") orelse
            (Hn =:= "type") orelse
            (Hn =:= "export") orelse
            (Hn =:= "extern-c") orelse
            (Hn =:= "export-c"))).

%% Names of the top-level definitions among `forms` (module-wrapped ones included), lowercased.
% -spec xae_top_def_names(any(), xae_str_set()) -> xae_str_set().
xae_top_def_names(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = xae_unwrap_mod_top(al_car(Forms)),
            Nm = case (al_truthy(xae_impl_def_head_p(
                    case (is_list(F) andalso F =/= []) of
                        true -> al_car(F);
                        false -> nil
                    end
                )) andalso
                al_pairp(al_cdr(F))) of
                true -> xae_def_hdr_name(al_car(al_cdr(F)));
                false -> nil
            end,
            xae_top_def_names(
                al_cdr(Forms),
                case (is_atom(Nm) andalso (not (Nm =:= nil orelse Nm =:= []))) of
                    true -> al_put(Acc, string:lowercase(al_str(Nm)), true);
                    false -> Acc
                end
            )
    end.

%% Rejects a declaration inside a user-written top-level or module-level `(progn ...)` left after macro expansion. The
%% compiler splices a progn only when its macro expander walks it (it mentions a macro); any other progn is one
%% top-level expression, so `(progn (def f () 1))` fails with `Unbound variable: def` instead of defining `f`.
% -spec xae_chk_top_progn_decls(any(), xae_str_set()) -> boolean().
xae_chk_top_progn_decls(Forms, Defs) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> true;
        false ->
            F = xae_unwrap_mod_top(al_car(Forms)),
            case ((xae_top_head(F) =:= "progn") andalso al_truthy(xae_proper_list_p(F))) of
                true -> xae_chk_progn_body(al_cdr(F), Defs);
                false -> true
            end,
            xae_chk_top_progn_decls(al_cdr(Forms), Defs)
    end.

%% Walks the elements of a non-spliced progn, nested progns included, for a top-level-only declaration head.
% -spec xae_chk_progn_body(any(), xae_str_set()) -> boolean().
xae_chk_progn_body(Xs, Defs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> true;
        false ->
            X = al_car(Xs),
            Hn = xae_top_head(X),
            case ((Hn =:= "progn") andalso al_truthy(xae_proper_list_p(X))) of
                true -> xae_chk_progn_body((al_cdr(X) ++ al_cdr(Xs)), Defs);
                false -> case al_truthy(xae_progn_decl_head_p(Hn, Defs)) of
                    true -> xae_raise(("Unbound variable: " ++ Hn));
                    false -> xae_chk_progn_body(al_cdr(Xs), Defs)
                end
            end
    end.

%% Rejects a user `defmacro`, `trait`, or `impl` inside a top-level or module-level `(progn ...)` with the compiler's
%% diagnostic (`xa-umac-chk-progn-defmacro-loop`); macro-emitted progns are spliced and collected later.
xae_mac_chk_progn_defmacro(Stk) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> true;
        false ->
            It = al_car(Stk),
            F = al_cdr(It),
            Rem = al_cdr(Stk),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (al_truthy(al_car(It)) andalso (Hn =:= "defmacro")) of
                        true -> xae_raise(("defmacro must be a top-level form, not inside (progn ...): " ++ format_sexp(al_car(al_cdr(F)))));
                        false -> case (al_truthy(al_car(It)) andalso ((Hn =:= "trait") orelse (Hn =:= "impl"))) of
                            true -> xae_raise(("Trait error: " ++ Hn ++ " must be a top-level form, not inside (progn ...)"));
                            false -> case ((Hn =:= "module") andalso al_pairp(al_cdr(al_cdr(F)))) of
                                true -> xae_mac_chk_progn_defmacro(xae_mac_tag_forms(al_cdr(al_cdr(F)), al_car(It), Rem));
                                false -> case (Hn =:= "progn") of
                                    true -> xae_mac_chk_progn_defmacro(xae_mac_tag_forms(al_cdr(F), true, Rem));
                                    false -> xae_mac_chk_progn_defmacro(Rem)
                                end
                            end
                        end
                    end;
                false -> xae_mac_chk_progn_defmacro(Rem)
            end
    end.

%% Verifies user source code contains no forbidden __xam_ internal macro symbols.
xae_mac_chk_no_xam(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> case al_truthy(xae_mac_xam_pfx_p(al_str(X))) of
                    true -> xae_raise(("Forbidden internal macro symbol in user code: " ++ al_str(X)));
                    false -> xae_mac_chk_no_xam(Rem)
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xae_mac_chk_no_xam([al_car(X) | al_cons(al_cdr(X), Rem)]);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xae_mac_chk_no_xam(xae_push_vec_work(X, al_wrap((al_len(X) - 1)), Rem));
                        false -> xae_mac_chk_no_xam(Rem)
                    end
                end
            end
    end.

%% Parses defmacro fixed and &rest/dotted parameters, rejecting reserved, internal, and duplicate names.
xae_mac_parse_params(Ps, Seen, Fixed, Mname) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [lists:reverse(Fixed)];
        false -> case is_atom(Ps) of
            true -> Pn = string:lowercase(al_str(Ps)),
            case ((Pn =:= "nil") orelse
                (Pn =:= "t") orelse
                (Pn =:= "&rest") orelse
                al_truthy(xae_mac_xam_pfx_p(Pn)) orelse
                al_truthy(xae_pv_bad_bind_p(Pn, nil))) of
                true -> xae_raise(("Invalid defmacro rest parameter in " ++ Mname));
                false -> case maps:is_key(Pn, Seen) of
                    true -> xae_raise(("Duplicate defmacro parameter " ++ Pn ++ " in " ++ Mname));
                    false -> al_cons(lists:reverse(Fixed), Ps)
                end
            end;
            false -> case (is_list(Ps) andalso Ps =/= []) of
                true -> P = al_car(Ps),
                Tl = al_cdr(Ps),
                case (al_null(is_atom(P)) orelse (P =:= nil orelse P =:= []) orelse (P =:= true)) of
                    true -> xae_raise(("Invalid defmacro parameter in " ++ Mname));
                    false ->
                        Pn_1 = string:lowercase(al_str(P)),
                        case (Pn_1 =:= "&rest") of
                            true -> case ((not (is_list(Tl) andalso Tl =/= [])) orelse
                                (not al_null(al_cdr(Tl))) orelse
                                (not is_atom(al_car(Tl))) orelse
                                al_null(al_car(Tl)) orelse
                                (al_car(Tl) =:= true)) of
                                true -> xae_raise(("Malformed &rest parameter in defmacro " ++ Mname));
                                false ->
                                    Rn = string:lowercase(al_str(al_car(Tl))),
                                    case ((Rn =:= "&rest") orelse
                                        al_truthy(xae_mac_xam_pfx_p(Rn)) orelse
                                        al_truthy(xae_pv_bad_bind_p(Rn, nil))) of
                                        true -> xae_raise(("Invalid &rest parameter name in defmacro " ++ Mname));
                                        false -> case maps:is_key(Rn, Seen) of
                                            true -> xae_raise(("Duplicate defmacro parameter " ++ Rn ++ " in " ++ Mname));
                                            false -> al_cons(lists:reverse(Fixed), al_car(Tl))
                                        end
                                    end
                            end;
                            false -> case (al_truthy(xae_mac_xam_pfx_p(Pn_1)) orelse al_truthy(xae_pv_bad_bind_p(Pn_1, nil))) of
                                true -> xae_raise(("Invalid defmacro parameter " ++ Pn_1 ++ " in " ++ Mname));
                                false -> case maps:is_key(Pn_1, Seen) of
                                    true -> xae_raise(("Duplicate defmacro parameter " ++ Pn_1 ++ " in " ++ Mname));
                                    false -> xae_mac_parse_params(Tl, al_put(Seen, Pn_1, true), al_cons(P, Fixed), Mname)
                                end
                            end
                        end
                end;
                false -> xae_raise(("Malformed parameter list in defmacro " ++ Mname))
            end
        end
    end.

%% Rewrites auto-gensym foo# symbols inside quasiquoted vectors within a defmacro body.
xae_mac_rw_gs_vec(V, I, N, Depth, Acc) ->
    case (I >= N) of
        true -> al_apply(vec, lists:reverse(Acc));
        false ->
            xae_mac_rw_gs_vec(
                V,
                al_wrap((I + 1)),
                N,
                Depth,
                al_cons(xae_mac_rw_gs(al_at(V, I), true, Depth), Acc)
            )
    end.

%% Rewrites depth-0 quasiquoted foo# symbols into ,(sym (cat "__mg_" (str __xam_mid) "_foo")) hygiene forms.
xae_mac_rw_gs(Form, InQq, Depth) ->
    case is_atom(Form) of
        true -> case (al_truthy(InQq) andalso (Depth =:= 0)) of
            true ->
                St = al_str(Form),
                N = al_len(St),
                case ((N >= 2) andalso (al_at(St, al_wrap((N - 1))) =:= 35)) of
                    true -> [unquote, [sym, [cat, "__mg_", [str, '__xam_mid'], ("_" ++ al_sub(St, 0, al_wrap((N - 1))))]]];
                    false -> Form
                end;
            false -> Form
        end;
        false -> case (is_tuple(Form) andalso element(1, Form) =:= al_vec) of
            true -> case al_truthy(InQq) of
                true -> xae_mac_rw_gs_vec(Form, 0, al_len(Form), Depth, nil);
                false -> Form
            end;
            false -> case (not (is_list(Form) andalso Form =/= [])) of
                true -> Form;
                false -> Hd = al_car(Form),
                Tl = al_cdr(Form),
                case (not al_truthy(InQq)) of
                    true -> case (is_atom(Hd) andalso
                        al_truthy(begin
                            Hn = string:lowercase(al_str(Hd)),
                            ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit"))
                        end)) of
                        true -> Form;
                        false -> case (is_atom(Hd) andalso
                            (string:lowercase(al_str(Hd)) =:= "quasiquote") andalso
                            (is_list(Tl) andalso Tl =/= []) andalso
                            al_null(al_cdr(Tl))) of
                            true -> [Hd, xae_mac_rw_gs(al_car(Tl), true, 0)];
                            false -> al_cons(xae_mac_rw_gs(Hd, nil, 0), xae_mac_rw_gs(Tl, nil, 0))
                        end
                    end;
                    false -> case (is_atom(Hd) andalso
                        al_truthy(begin
                            Hn_1 = string:lowercase(al_str(Hd)),
                            ((Hn_1 =:= "unquote") orelse (Hn_1 =:= "unquote-splicing"))
                        end) andalso
                        (is_list(Tl) andalso Tl =/= []) andalso
                        al_null(al_cdr(Tl))) of
                        true -> case (Depth =:= 0) of
                            true -> [Hd, xae_mac_rw_gs(al_car(Tl), nil, 0)];
                            false -> [Hd, xae_mac_rw_gs(al_car(Tl), true, al_wrap((Depth - 1)))]
                        end;
                        false -> case (is_atom(Hd) andalso
                            (string:lowercase(al_str(Hd)) =:= "quasiquote") andalso
                            (is_list(Tl) andalso Tl =/= []) andalso
                            al_null(al_cdr(Tl))) of
                            true -> [Hd, xae_mac_rw_gs(al_car(Tl), true, al_wrap((Depth + 1)))];
                            false -> al_cons(xae_mac_rw_gs(Hd, true, Depth), xae_mac_rw_gs(Tl, true, Depth))
                        end
                    end
                end
            end
        end
    end.

%% Parses the numeric expansion id from a __mg_<id>_... symbol (bounded 61-bit fixnum), returning -1 on overflow.
% -spec xae_mac_parse_mg_id(string(), integer(), integer(), integer()) -> integer().
xae_mac_parse_mg_id(S, I, N, Acc) ->
    xae_mac_mgid_loop(S, I, N, Acc).

%% Collects all pre-existing __mg_<id>_... symbol names embedded in a defmacro's own definition body.
xae_mac_mg_ids(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> S = string:lowercase(al_str(X)),
                N = al_len(S),
                V = case ((N > 6) andalso (al_sub(S, 0, 5) =:= "__mg_")) of
                    true -> xae_mac_parse_mg_id(S, 5, N, 0);
                    false -> -1
                end,
                xae_mac_mg_ids(
                    Rem,
                    case (V >= 0) of
                        true -> al_cons(S, Acc);
                        false -> Acc
                    end
                );
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xae_mac_mg_ids([al_car(X) | al_cons(al_cdr(X), Rem)], Acc);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xae_mac_mg_ids(xae_push_vec_work(X, al_wrap((al_len(X) - 1)), Rem), Acc);
                        false -> xae_mac_mg_ids(Rem, Acc)
                    end
                end
            end
    end.

%% Finds the highest __mg_<id>_... expansion id already present in source so fresh gensym ids never collide.
xae_mac_max_mg(Stk, Best) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Best;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> S = string:lowercase(al_str(X)),
                N = al_len(S),
                case ((N > 6) andalso (al_sub(S, 0, 5) =:= "__mg_")) of
                    true ->
                        V = xae_mac_parse_mg_id(S, 5, N, 0),
                        xae_mac_max_mg(
                            Rem,
                            case (V > Best) of
                                true -> V;
                                false -> Best
                            end
                        );
                    false -> xae_mac_max_mg(Rem, Best)
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xae_mac_max_mg([al_car(X) | al_cons(al_cdr(X), Rem)], Best);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xae_mac_max_mg(xae_push_vec_work(X, al_wrap((al_len(X) - 1)), Rem), Best);
                        false -> xae_mac_max_mg(Rem, Best)
                    end
                end
            end
    end.

%% Checks whether any depth-0 unquote hole inside a quasiquoted vector references a macro in mset.
xae_mac_uses_code_qq_vec(V, I, N, Depth, Mset, Lex) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xae_mac_uses_code_qq(al_at(V, I), Depth, Mset, Lex)) of
            true -> true;
            false -> xae_mac_uses_code_qq_vec(V, al_wrap((I + 1)), N, Depth, Mset, Lex)
        end
    end.

%% Walks a quasiquote template to detect unshadowed macro references inside evaluated unquote holes.
xae_mac_uses_code_qq(Form, Depth, Mset, Lex) ->
    case (is_tuple(Form) andalso element(1, Form) =:= al_vec) of
        true -> xae_mac_uses_code_qq_vec(Form, 0, al_len(Form), Depth, Mset, Lex);
        false -> case (not (is_list(Form) andalso Form =/= [])) of
            true -> nil;
            false -> Hd = al_car(Form),
            Tl = al_cdr(Form),
            case (is_atom(Hd) andalso
                al_truthy(begin
                    Hn = string:lowercase(al_str(Hd)),
                    ((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing"))
                end) andalso
                (is_list(Tl) andalso Tl =/= []) andalso
                al_null(al_cdr(Tl))) of
                true -> case (Depth =:= 0) of
                    true -> xae_mac_uses_code([al_cons(al_car(Tl), Lex)], Mset);
                    false -> xae_mac_uses_code_qq(al_car(Tl), al_wrap((Depth - 1)), Mset, Lex)
                end;
                false -> case (is_atom(Hd) andalso
                    (string:lowercase(al_str(Hd)) =:= "quasiquote") andalso
                    (is_list(Tl) andalso Tl =/= []) andalso
                    al_null(al_cdr(Tl))) of
                    true -> xae_mac_uses_code_qq(al_car(Tl), al_wrap((Depth + 1)), Mset, Lex);
                    false -> case xae_mac_uses_code_qq(Hd, Depth, Mset, Lex) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xae_mac_uses_code_qq(Tl, Depth, Mset, Lex)
                    end
                end
            end
        end
    end.

%% Pushes each sub-expression paired with the current lexical map onto the macro-usage search work stack.
xae_mac_push_lex(Xs, Lex, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xae_mac_push_lex(al_cdr(Xs), Lex, al_cons(al_cons(al_car(Xs), Lex), Stk));
            false -> al_cons(al_cons(Xs, Lex), Stk)
        end
    end.

%% Pushes let/let*/par-let initializers with appropriate shadowing maps onto the macro-usage work stack.
xae_mac_uses_let_bnds(Bnds, Lex, Blex, IsStar, Stk) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> al_cons(Stk, Blex);
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)) andalso al_null(al_cdr(al_cdr(B)))) of
                true ->
                    xae_mac_uses_let_bnds(
                        al_cdr(Bnds),
                        Lex,
                        xae_mac_bind_one(al_car(B), Blex),
                        IsStar,
                        al_cons(al_cons(al_car(al_cdr(B)), case al_truthy(IsStar) of
                            true -> Blex;
                            false -> Lex
                        end), Stk)
                    );
                false ->
                    Nb = case (is_list(B) andalso B =/= []) of
                        true -> xae_mac_bind_one(al_car(B), Blex);
                        false -> xae_mac_bind_one(B, Blex)
                    end,
                    xae_mac_uses_let_bnds(al_cdr(Bnds), Lex, Nb, IsStar, Stk)
            end
    end.

%% Pushes case clause bodies (skipping literal keys) onto the macro-usage work stack.
xae_mac_uses_case_cls(Cls, Lex, Stk) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            xae_mac_uses_case_cls(
                al_cdr(Cls),
                Lex,
                case (is_list(Cl) andalso Cl =/= []) of
                    true -> xae_mac_push_lex(al_cdr(Cl), Lex, Stk);
                    false -> Stk
                end
            )
    end.

%% Pushes match/recv-match arm bodies (and :after timeouts) with pattern-bound shadowing onto the work stack.
xae_mac_uses_match_cls(Cls, Isrecv, Lex, Stk) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xae_mac_uses_match_cls(al_cdr(Cls), Isrecv, Lex, Stk);
                false ->
                    Pat = al_car(Cl),
                    Crem = al_cdr(Cl),
                    case (al_truthy(Isrecv) andalso
                        (is_list(Pat) andalso Pat =/= []) andalso
                        is_atom(al_car(Pat)) andalso
                        (string:lowercase(al_str(al_car(Pat))) =:= ":after") andalso
                        al_pairp(al_cdr(Pat))) of
                        true ->
                            xae_mac_uses_match_cls(
                                al_cdr(Cls),
                                Isrecv,
                                Lex,
                                al_cons(al_cons(al_car(al_cdr(Pat)), Lex), xae_mac_push_lex(Crem, Lex, Stk))
                            );
                        false ->
                            Nlex = xae_mac_clause_pat_lex(Pat, Lex),
                            S0 = xae_t18_mac_uses_pat_dflts(Pat, Lex, Stk),
                            xae_mac_uses_match_cls(al_cdr(Cls), Isrecv, Lex, xae_mac_push_lex(Crem, Nlex, S0))
                    end
            end
    end.

%% Scope-aware check testing whether an AST contains any unshadowed reference to a macro in mset.
xae_mac_uses_code(Stk, Mset) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            X = al_car(It),
            Lex = al_cdr(It),
            case is_atom(X) of
                true -> Sn = string:lowercase(al_str(X)),
                case (maps:is_key(Sn, Mset) andalso (not maps:is_key(Sn, Lex))) of
                    true -> true;
                    false -> xae_mac_uses_code(Rem, Mset)
                end;
                false -> case (not (is_list(X) andalso X =/= [])) of
                    true -> xae_mac_uses_code(Rem, Mset);
                    false -> case (not is_atom(al_car(X))) of
                        true -> xae_mac_uses_code(xae_mac_push_lex(X, Lex, Rem), Mset);
                        false -> Hd = al_car(X),
                        Tl = al_cdr(X),
                        Hn = string:lowercase(al_str(al_car(X))),
                        case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                            true -> xae_mac_uses_code(Rem, Mset);
                            false -> case ((Hn =:= "quasiquote") andalso (is_list(Tl) andalso Tl =/= []) andalso al_null(al_cdr(Tl))) of
                                true -> case al_truthy(xae_mac_uses_code_qq(al_car(Tl), 0, Mset, Lex)) of
                                    true -> true;
                                    false -> xae_mac_uses_code(Rem, Mset)
                                end;
                                false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
                                    (is_list(Tl) andalso Tl =/= [])) of
                                    true -> Pr = xae_mac_uses_let_bnds(al_car(Tl), Lex, Lex, (Hn =:= "let*"), Rem),
                                    xae_mac_uses_code(xae_mac_push_lex(al_cdr(Tl), al_cdr(Pr), al_car(Pr)), Mset);
                                    false -> case (((Hn =:= "mv-let") orelse (Hn =:= "bind")) andalso
                                        (is_list(Tl) andalso Tl =/= []) andalso
                                        al_pairp(al_cdr(Tl))) of
                                        true -> Nlex = xae_mac_bind_ps(al_car(Tl), Lex),
                                        xae_mac_uses_code(
                                            al_cons(al_cons(al_car(al_cdr(Tl)), Lex), xae_mac_push_lex(al_cdr(al_cdr(Tl)), Nlex, Rem)),
                                            Mset
                                        );
                                        false -> case ((Hn =:= "lambda") andalso (is_list(Tl) andalso Tl =/= [])) of
                                            true -> After = al_cdr(Tl),
                                            Body = case ((is_list(After) andalso After =/= []) andalso
                                                is_atom(al_car(After)) andalso
                                                (string:lowercase(al_str(al_car(After))) =:= "->") andalso
                                                al_pairp(al_cdr(After))) of
                                                true -> al_cdr(al_cdr(After));
                                                false -> After
                                            end,
                                            xae_mac_uses_code(xae_mac_push_lex(Body, xae_mac_bind_ps(al_car(Tl), Lex), Rem), Mset);
                                            false -> case ((Hn =:= "case") andalso (is_list(Tl) andalso Tl =/= [])) of
                                                true -> xae_mac_uses_code(
                                                    al_cons(al_cons(al_car(Tl), Lex), xae_mac_uses_case_cls(al_cdr(Tl), Lex, Rem)),
                                                    Mset
                                                );
                                                false -> case ((Hn =:= "match") andalso (is_list(Tl) andalso Tl =/= [])) of
                                                    true -> xae_mac_uses_code(
                                                        al_cons(al_cons(al_car(Tl), Lex), xae_mac_uses_match_cls(al_cdr(Tl), nil, Lex, Rem)),
                                                        Mset
                                                    );
                                                    false -> case (Hn =:= "recv-match") of
                                                        true -> xae_mac_uses_code(xae_mac_uses_match_cls(Tl, true, Lex, Rem), Mset);
                                                        false -> case (((Hn =:= "if-some") orelse (Hn =:= "when-some")) andalso (is_list(Tl) andalso Tl =/= [])) of
                                                            true -> xae_mac_uses_code(xae_t18_mac_uses_some(Hn, Tl, Lex, Rem), Mset);
                                                            false -> case (((Hn =:= "if-match") orelse (Hn =:= "when-match")) andalso
                                                                (is_list(Tl) andalso Tl =/= []) andalso
                                                                al_pairp(al_cdr(Tl)) andalso
                                                                al_pairp(al_cdr(al_cdr(Tl)))) of
                                                                true -> xae_mac_uses_code(xae_t18_mac_uses_ifmatch(Hn, Tl, Lex, Rem), Mset);
                                                                false -> xae_mac_uses_code(al_cons(al_cons(Hd, Lex), xae_mac_push_lex(Tl, Lex, Rem)), Mset)
                                                            end
                                                        end
                                                    end
                                                end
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

%% Fast syntactic pre-check testing whether any symbol in an AST matches a registered macro name.
% -spec xae_mac_uses_any(list(any()), xae_str_set()) -> boolean().
xae_mac_uses_any(Stk, Mset) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> case maps:is_key(string:lowercase(al_str(X)), Mset) of
                    true -> true;
                    false -> xae_mac_uses_any(Rem, Mset)
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xae_mac_uses_any([al_car(X) | al_cons(al_cdr(X), Rem)], Mset);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xae_mac_uses_any(xae_push_vec_work(X, al_wrap((al_len(X) - 1)), Rem), Mset);
                        false -> xae_mac_uses_any(Rem, Mset)
                    end
                end
            end
    end.

%% Pre-scans top-level defmacro forms to validate names, purity, uniqueness, and parameters before expansion.
% -spec xae_mac_collect_set(list(any()), xae_str_set()) -> xae_str_set().
xae_mac_collect_set(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "defmacro")) of
                true ->
                    case ((not al_truthy(xae_proper_list_p(F))) orelse
                        (xae_proper_list_len_loop(F, 0) < 4) orelse
                        (not is_atom(al_car(al_cdr(F))))) of
                        true -> xae_raise("Malformed defmacro");
                        false ->
                            Mn = string:lowercase(al_str(al_car(al_cdr(F)))),
                            Body = al_cdr(al_cdr(al_cdr(F))),
                            case al_truthy(xae_mac_reserved_p(Mn)) of
                                true -> xae_raise(("Cannot define defmacro with reserved name: " ++ Mn));
                                false -> case maps:is_key(Mn, Acc) of
                                    true -> xae_raise(("Duplicate defmacro: " ++ Mn));
                                    false -> case (al_pairp(al_cdr(Body)) andalso al_truthy(xae_mac_cap_spec_p(al_car(Body)))) of
                                        true -> xae_raise(("defmacro must be pure; capability annotations are not allowed on " ++ Mn));
                                        false -> _P = xae_mac_parse_params(al_nth(2, F), #{}, nil, Mn),
                                        xae_mac_collect_set(al_cdr(Forms), al_put(Acc, Mn, true))
                                    end
                                end
                            end
                    end;
                false -> xae_mac_collect_set(al_cdr(Forms), Acc)
            end
    end.

%% Binds macro call arguments to fixed parameters and an optional &rest parameter, raising on arity mismatch.
xae_mac_bind_args(Fixed, RestSym, Args, Lenv, Mname) ->
    case (Fixed =:= nil orelse Fixed =:= []) of
        true -> case (RestSym =:= nil orelse RestSym =:= []) of
            true ->
                case (Args =:= nil orelse Args =:= []) of
                    true -> Lenv;
                    false -> xae_raise(("Macro " ++ Mname ++ " arity mismatch"))
                end;
            false -> al_cons(al_cons(RestSym, Args), Lenv)
        end;
        false -> case (not (is_list(Args) andalso Args =/= [])) of
            true -> xae_raise(("Macro " ++ Mname ++ " expects more arguments"));
            false -> xae_mac_bind_args(
                al_cdr(Fixed),
                RestSym,
                al_cdr(Args),
                al_cons(al_cons(al_car(Fixed), al_car(Args)), Lenv),
                Mname
            )
        end
    end.

%% Executes one defmacro invocation in the sandboxed macro env with a fresh __xam_mid and audits its output against gm.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_mac_apply(Mrec, Args, Mid, Menv, Gm) ->
    Mname = al_at(Mrec, 0),
    Fixed = al_at(Mrec, 1),
    RestSym = al_at(Mrec, 2),
    Body = al_at(Mrec, 3),
    Lenv0 = [al_cons('__xam_mid', Mid)],
    Nargs = xae_proper_list_len_loop(Args, 0),
    Nfix = xae_proper_list_len_loop(Fixed, 0),
    _Arity = case (Nargs < 0) of
        true -> true;
        false -> case ((RestSym =:= nil orelse RestSym =:= []) andalso (not (Nargs =:= Nfix))) of
            true -> xae_raise(("Macro " ++ Mname ++ " expects " ++ al_str(Nfix) ++ " arg(s)"));
            false -> case ((not (RestSym =:= nil orelse RestSym =:= [])) andalso (Nargs < Nfix)) of
                true -> xae_raise(("Macro " ++ Mname ++ " expects at least " ++ al_str(Nfix) ++ " arg(s)"));
                false -> true
            end
        end
    end,
    Lenv = xae_mac_bind_args(Fixed, RestSym, Args, Lenv0, Mname),
    {values, Res, _Ng} = xae_eval_nt(Body, Lenv, Menv),
    Gm2 = xae_mac_chk_out_loop(
        [Res],
        Args,
        Mid,
        0,
        al_vec_get_or(Mrec, 4, nil),
        Gm,
        al_vec_get_or(Mrec, 5, #{}),
        al_vec_get_or(Mrec, 6, nil)
    ),
    {values, Res, Gm2}.

%% Macro-expands a list of expressions left-to-right, preserving any improper tail for downstream validation.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_mac_exp_list(Xs, Mmap, Lex, Mid, Tot, Menv, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> {values, xae_rev_append_tail(Acc, Xs), Mid, Tot};
        false ->
            {values, V, M1, T1} = xae_mac_exp_expr(al_car(Xs), Mmap, Lex, 0, Mid, Tot, Menv),
            xae_mac_exp_list(al_cdr(Xs), Mmap, Lex, M1, T1, Menv, al_cons(V, Acc))
    end.

%% Macro-expands unquote holes inside a quasiquoted vector literal.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_mac_exp_qq_vec(V, I, N, Depth, Mmap, Lex, Mid, Tot, Menv, Acc) ->
    case (I >= N) of
        true -> {values, al_apply(vec, lists:reverse(Acc)), Mid, Tot};
        false ->
            {values, Ev, M1, T1} = xae_mac_exp_qq(al_at(V, I), Depth, Mmap, Lex, Mid, Tot, Menv),
            xae_mac_exp_qq_vec(V, al_wrap((I + 1)), N, Depth, Mmap, Lex, M1, T1, Menv, al_cons(Ev, Acc))
    end.

%% Macro-expands only depth-0 unquote/unquote-splicing holes inside quasiquote templates.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_mac_exp_qq(Form, Depth, Mmap, Lex, Mid, Tot, Menv) ->
    case (is_tuple(Form) andalso element(1, Form) =:= al_vec) of
        true -> xae_mac_exp_qq_vec(Form, 0, al_len(Form), Depth, Mmap, Lex, Mid, Tot, Menv, nil);
        false -> case (not (is_list(Form) andalso Form =/= [])) of
            true -> {values, Form, Mid, Tot};
            false -> Hd = al_car(Form),
            Tl = al_cdr(Form),
            case (is_atom(Hd) andalso
                al_truthy(begin
                    Hn = string:lowercase(al_str(Hd)),
                    ((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing"))
                end) andalso
                (is_list(Tl) andalso Tl =/= []) andalso
                al_null(al_cdr(Tl))) of
                true -> case (Depth =:= 0) of
                    true ->
                        {values, V, M1, T1} = xae_mac_exp_expr(al_car(Tl), Mmap, Lex, 0, Mid, Tot, Menv),
                        {values, [Hd, V], M1, T1};
                    false ->
                        {values, V_1, M1_1, T1_1} = xae_mac_exp_qq(al_car(Tl), al_wrap((Depth - 1)), Mmap, Lex, Mid, Tot, Menv),
                        {values, [Hd, V_1], M1_1, T1_1}
                end;
                false -> case (is_atom(Hd) andalso
                    (string:lowercase(al_str(Hd)) =:= "quasiquote") andalso
                    (is_list(Tl) andalso Tl =/= []) andalso
                    al_null(al_cdr(Tl))) of
                    true -> {values, V_2, M1_2, T1_2} = xae_mac_exp_qq(al_car(Tl), al_wrap((Depth + 1)), Mmap, Lex, Mid, Tot, Menv),
                    {values, [Hd, V_2], M1_2, T1_2};
                    false -> {values, A, M1_3, T1_3} = xae_mac_exp_qq(Hd, Depth, Mmap, Lex, Mid, Tot, Menv),
                    {values, D, M2, T2} = xae_mac_exp_qq(Tl, Depth, Mmap, Lex, M1_3, T1_3, Menv),
                    {values, al_cons(A, D), M2, T2}
                end
            end
        end
    end.

%% Macro-expands let/let*/par-let initializers while tracking shadowing and preserving any improper tail for validation.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_mac_exp_let_bnds(Bnds, Mmap, Lex, Blex, IsStar, Mid, Tot, Menv, Acc) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> {values, xae_rev_append_tail(Acc, Bnds), Blex, Mid, Tot};
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)) andalso al_null(al_cdr(al_cdr(B)))) of
                true -> {values, V, M1, T1} = xae_mac_exp_expr(
                    al_car(al_cdr(B)),
                    Mmap,
                    case al_truthy(IsStar) of
                        true -> Blex;
                        false -> Lex
                    end,
                    0,
                    Mid,
                    Tot,
                    Menv
                ),
                xae_mac_exp_let_bnds(
                    al_cdr(Bnds),
                    Mmap,
                    Lex,
                    xae_mac_bind_one(al_car(B), Blex),
                    IsStar,
                    M1,
                    T1,
                    Menv,
                    al_cons([al_car(B), V], Acc)
                );
                false -> case ((is_list(B) andalso B =/= []) andalso al_null(al_cdr(B))) of
                    true -> xae_mac_exp_let_bnds(
                        al_cdr(Bnds),
                        Mmap,
                        Lex,
                        xae_mac_bind_one(al_car(B), Blex),
                        IsStar,
                        Mid,
                        Tot,
                        Menv,
                        al_cons(B, Acc)
                    );
                    false -> case is_atom(B) of
                        true -> xae_mac_exp_let_bnds(
                            al_cdr(Bnds),
                            Mmap,
                            Lex,
                            xae_mac_bind_one(B, Blex),
                            IsStar,
                            Mid,
                            Tot,
                            Menv,
                            al_cons(B, Acc)
                        );
                        false -> xae_mac_exp_let_bnds(al_cdr(Bnds), Mmap, Lex, Blex, IsStar, Mid, Tot, Menv, al_cons(B, Acc))
                    end
                end
            end
    end.

%% Macro-expands test and body forms across all clauses of a cond expression, preserving any improper tail.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_mac_exp_cond(Cls, Mmap, Lex, Mid, Tot, Menv, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> {values, xae_rev_append_tail(Acc, Cls), Mid, Tot};
        false ->
            Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true ->
                    {values, Ncl, M1, T1} = xae_mac_exp_list(Cl, Mmap, Lex, Mid, Tot, Menv, nil),
                    xae_mac_exp_cond(al_cdr(Cls), Mmap, Lex, M1, T1, Menv, al_cons(Ncl, Acc));
                false -> xae_mac_exp_cond(al_cdr(Cls), Mmap, Lex, Mid, Tot, Menv, al_cons(Cl, Acc))
            end
    end.

%% Macro-expands body expressions of case clauses while leaving datum keys unexpanded and preserving improper tails.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_mac_exp_case(Cls, Mmap, Lex, Mid, Tot, Menv, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> {values, xae_rev_append_tail(Acc, Cls), Mid, Tot};
        false ->
            Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true ->
                    {values, Nb, M1, T1} = xae_mac_exp_list(al_cdr(Cl), Mmap, Lex, Mid, Tot, Menv, nil),
                    xae_mac_exp_case(al_cdr(Cls), Mmap, Lex, M1, T1, Menv, al_cons(al_cons(al_car(Cl), Nb), Acc));
                false -> xae_mac_exp_case(al_cdr(Cls), Mmap, Lex, Mid, Tot, Menv, al_cons(Cl, Acc))
            end
    end.

%% Pushes all elements (and dotted tail) of a pattern list onto the pattern-binder extraction stack.
xae_mac_push_any(Xs, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xae_mac_push_any(al_cdr(Xs), al_cons(al_car(Xs), Stk));
            false -> al_cons(Xs, Stk)
        end
    end.

%% Extracts pattern-bound variable names into the lexical map so macro calls shadowed by match vars are skipped; a
%% nested `else` binds like any name (a bare top-level `else` head is handled by `xae-mac-clause-pat-lex`).
xae_mac_pat_lex(Stk, Lex) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Lex;
        false ->
            P = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((P =:= nil orelse P =:= []) orelse (P =:= true) orelse is_number(P) orelse is_list(P)) of
                true -> xae_mac_pat_lex(Rem, Lex);
                false -> case is_atom(P) of
                    true -> S = string:lowercase(al_str(P)),
                    case (S =:= "_") of
                        true -> xae_mac_pat_lex(Rem, Lex);
                        false -> xae_mac_pat_lex(Rem, al_put(Lex, S, true))
                    end;
                    false -> case (is_list(P) andalso P =/= []) of
                        true -> case (is_atom(al_car(P)) andalso ((al_car(P) =:= quote) orelse (al_car(P) =:= '__xa_vec_lit'))) of
                            true -> xae_mac_pat_lex(Rem, Lex);
                            false -> case al_truthy(xae_t18_ty_pat_p(P)) of
                                true -> xae_mac_pat_lex(
                                    case al_pairp(al_cdr(P)) of
                                        true -> al_cons(al_car(al_cdr(P)), Rem);
                                        false -> Rem
                                    end,
                                    Lex
                                );
                                false -> case al_truthy(xae_t18_rec_pat_p(P)) of
                                    true -> It = xae_t18_rec_extract_items(al_cdr(P), nil, nil),
                                    xae_mac_pat_lex(xae_mac_push_any(al_cdr(It), Rem), xae_t18_add_binders_set(al_car(It), Lex));
                                    false -> xae_mac_pat_lex(xae_mac_push_any(al_cdr(P), Rem), Lex)
                                end
                            end
                        end;
                        false -> xae_mac_pat_lex(Rem, Lex)
                    end
                end
            end
    end.

%% Shadowing scope of one clause pattern: a bare top-level `else` catch-all binds nothing, mirroring the compiler.
xae_mac_clause_pat_lex(Pat, Lex) ->
    case (is_atom(Pat) andalso
        (not (Pat =:= nil orelse Pat =:= [])) andalso
        (string:lowercase(al_str(Pat)) =:= "else")) of
        true -> Lex;
        false -> xae_mac_pat_lex([Pat], Lex)
    end.

%% Macro-expands match/recv-match guards, bodies, and :after timeouts under per-arm scopes, preserving improper tails.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_mac_exp_match(Cls, Isrecv, Mmap, Lex, Mid, Tot, Menv, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> {values, xae_rev_append_tail(Acc, Cls), Mid, Tot};
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_pairp(al_cdr(Cl)))) of
                true -> xae_mac_exp_match(al_cdr(Cls), Isrecv, Mmap, Lex, Mid, Tot, Menv, al_cons(Cl, Acc));
                false ->
                    Pat = al_car(Cl),
                    Crem = al_cdr(Cl),
                    case (al_truthy(Isrecv) andalso
                        (is_list(Pat) andalso Pat =/= []) andalso
                        is_atom(al_car(Pat)) andalso
                        (string:lowercase(al_str(al_car(Pat))) =:= ":after") andalso
                        al_pairp(al_cdr(Pat))) of
                        true ->
                            {values, Nt, M1, T1} = xae_mac_exp_expr(al_car(al_cdr(Pat)), Mmap, Lex, 0, Mid, Tot, Menv),
                            {values, Nb, M2, T2} = xae_mac_exp_list(Crem, Mmap, Lex, M1, T1, Menv, nil),
                            xae_mac_exp_match(
                                al_cdr(Cls),
                                Isrecv,
                                Mmap,
                                Lex,
                                M2,
                                T2,
                                Menv,
                                al_cons(al_cons([al_car(Pat), Nt], Nb), Acc)
                            );
                        false ->
                            {values, Npat, M0, T0} = xae_t18_mac_exp_pat(Pat, Mmap, Lex, Mid, Tot, Menv),
                            Nlex = xae_mac_clause_pat_lex(Npat, Lex),
                            case (is_atom(al_car(Crem)) andalso
                                (string:lowercase(al_str(al_car(Crem))) =:= ":when") andalso
                                al_pairp(al_cdr(Crem)) andalso
                                al_pairp(al_cdr(al_cdr(Crem)))) of
                                true ->
                                    {values, Ng, M1_1, T1_1} = xae_mac_exp_expr(al_car(al_cdr(Crem)), Mmap, Nlex, 0, M0, T0, Menv),
                                    {values, Nb_1, M2_1, T2_1} = xae_mac_exp_list(al_cdr(al_cdr(Crem)), Mmap, Nlex, M1_1, T1_1, Menv, nil),
                                    xae_mac_exp_match(
                                        al_cdr(Cls),
                                        Isrecv,
                                        Mmap,
                                        Lex,
                                        M2_1,
                                        T2_1,
                                        Menv,
                                        al_cons([Npat | [al_car(Crem) | al_cons(Ng, Nb_1)]], Acc)
                                    );
                                false ->
                                    {values, Nb_2, M1_2, T1_2} = xae_mac_exp_list(Crem, Mmap, Nlex, M0, T0, Menv, nil),
                                    xae_mac_exp_match(
                                        al_cdr(Cls),
                                        Isrecv,
                                        Mmap,
                                        Lex,
                                        M1_2,
                                        T1_2,
                                        Menv,
                                        al_cons(al_cons(Npat, Nb_2), Acc)
                                    )
                            end
                    end
            end
    end.

%% Macro-expands ->> pipeline steps, preserving any improper tail for downstream validation.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_mac_exp_tsteps(Sts, Mmap, Lex, Mid, Tot, Menv, Acc) ->
    case (not (is_list(Sts) andalso Sts =/= [])) of
        true -> {values, xae_rev_append_tail(Acc, Sts), Mid, Tot};
        false ->
            St = al_car(Sts),
            case ((is_list(St) andalso St =/= []) andalso is_atom(al_car(St))) of
                true -> {values, Na, M1, T1} = xae_mac_exp_list(al_cdr(St), Mmap, Lex, Mid, Tot, Menv, nil),
                xae_mac_exp_tsteps(al_cdr(Sts), Mmap, Lex, M1, T1, Menv, al_cons(al_cons(al_car(St), Na), Acc));
                false -> case ((is_list(St) andalso St =/= []) andalso
                    al_pairp(al_car(St)) andalso
                    al_truthy(xae_proper_list_p(St))) of
                    true -> {values, Ns, M1_1, T1_1} = xae_mac_exp_list(St, Mmap, Lex, Mid, Tot, Menv, nil),
                    xae_mac_exp_tsteps(al_cdr(Sts), Mmap, Lex, M1_1, T1_1, Menv, al_cons(Ns, Acc));
                    false -> xae_mac_exp_tsteps(al_cdr(Sts), Mmap, Lex, Mid, Tot, Menv, al_cons(St, Acc))
                end
            end
    end.

%% Core recursive macro expander enforcing lexical shadowing, depth limit (256), and total count limit (200,000).
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_mac_exp_expr(Expr, Mmap, Lex, Step, Mid, Tot, Menv) ->
    case (not (is_list(Expr) andalso Expr =/= [])) of
        true -> {values, Expr, Mid, Tot};
        false -> case ((Step =:= 0) andalso (not al_truthy(xae_mac_uses_any([Expr], Mmap)))) of
            true -> {values, Expr, Mid, Tot};
            false -> case (not al_truthy(xae_proper_list_p(Expr))) of
                true -> case (is_atom(al_car(Expr)) andalso
                    al_truthy(begin
                        Hn = string:lowercase(al_str(al_car(Expr))),
                        (maps:is_key(Hn, Mmap) andalso (not maps:is_key(Hn, Lex)))
                    end)) of
                    true -> xae_raise(("Malformed macro call: improper argument list in " ++ al_str(al_car(Expr))));
                    false -> {values, Expr, Mid, Tot}
                end;
                false -> Hd = al_car(Expr),
                Args = al_cdr(Expr),
                case (not is_atom(Hd)) of
                    true -> xae_mac_exp_list(Expr, Mmap, Lex, Mid, Tot, Menv, nil);
                    false ->
                        Hn_1 = string:lowercase(al_str(Hd)),
                        case ((Hn_1 =:= "quote") orelse (Hn_1 =:= "__xa_vec_lit")) of
                            true -> {values, Expr, Mid, Tot};
                            false -> case ((Hn_1 =:= "quasiquote") andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_null(al_cdr(Args))) of
                                true -> {values, V, M1, T1} = xae_mac_exp_qq(al_car(Args), 0, Mmap, Lex, Mid, Tot, Menv),
                                {values, [Hd, V], M1, T1};
                                false -> case (((Hn_1 =:= "let") orelse (Hn_1 =:= "let*") orelse (Hn_1 =:= "par-let")) andalso
                                    (is_list(Args) andalso Args =/= [])) of
                                    true -> {values, Nb, Blex, M1_1, T1_1} = xae_mac_exp_let_bnds(al_car(Args), Mmap, Lex, Lex, (Hn_1 =:= "let*"), Mid, Tot, Menv, nil),
                                    {values, Nbody, M2, T2} = xae_mac_exp_list(al_cdr(Args), Mmap, Blex, M1_1, T1_1, Menv, nil),
                                    {values, [Hd | al_cons(Nb, Nbody)], M2, T2};
                                    false -> case (((Hn_1 =:= "bind") orelse (Hn_1 =:= "mv-let")) andalso
                                        (is_list(Args) andalso Args =/= []) andalso
                                        al_pairp(al_cdr(Args))) of
                                        true -> {values, Np, M1_2, T1_2} = xae_mac_exp_expr(al_car(al_cdr(Args)), Mmap, Lex, 0, Mid, Tot, Menv),
                                        {values, Nbody_1, M2_1, T2_1} = xae_mac_exp_list(
                                            al_cdr(al_cdr(Args)),
                                            Mmap,
                                            xae_mac_bind_ps(al_car(Args), Lex),
                                            M1_2,
                                            T1_2,
                                            Menv,
                                            nil
                                        ),
                                        {values, [Hd | [al_car(Args) | al_cons(Np, Nbody_1)]], M2_1, T2_1};
                                        false -> case ((Hn_1 =:= "lambda") andalso (is_list(Args) andalso Args =/= [])) of
                                            true -> After = al_cdr(Args),
                                            Hasret = ((is_list(After) andalso After =/= []) andalso
                                                is_atom(al_car(After)) andalso
                                                (string:lowercase(al_str(al_car(After))) =:= "->") andalso
                                                al_pairp(al_cdr(After))),
                                            Nlex = xae_mac_bind_ps(al_car(Args), Lex),
                                            case al_truthy(Hasret) of
                                                true ->
                                                    {values, Nbody_2, M1_3, T1_3} = xae_mac_exp_list(al_cdr(al_cdr(After)), Mmap, Nlex, Mid, Tot, Menv, nil),
                                                    {values, [Hd | [al_car(Args) | [al_car(After) | al_cons(al_car(al_cdr(After)), Nbody_2)]]], M1_3, T1_3};
                                                false ->
                                                    {values, Nbody_3, M1_4, T1_4} = xae_mac_exp_list(After, Mmap, Nlex, Mid, Tot, Menv, nil),
                                                    {values, [Hd | al_cons(al_car(Args), Nbody_3)], M1_4, T1_4}
                                            end;
                                            false -> case (Hn_1 =:= "cond") of
                                                true -> {values, Ncls, M1_5, T1_5} = xae_mac_exp_cond(Args, Mmap, Lex, Mid, Tot, Menv, nil),
                                                {values, al_cons(Hd, Ncls), M1_5, T1_5};
                                                false -> case ((Hn_1 =:= "case") andalso (is_list(Args) andalso Args =/= [])) of
                                                    true -> {values, Nk, M1_6, T1_6} = xae_mac_exp_expr(al_car(Args), Mmap, Lex, 0, Mid, Tot, Menv),
                                                    {values, Ncls_1, M2_2, T2_2} = xae_mac_exp_case(al_cdr(Args), Mmap, Lex, M1_6, T1_6, Menv, nil),
                                                    {values, [Hd | al_cons(Nk, Ncls_1)], M2_2, T2_2};
                                                    false -> case ((Hn_1 =:= "match") andalso (is_list(Args) andalso Args =/= [])) of
                                                        true -> {values, Ns, M1_7, T1_7} = xae_mac_exp_expr(al_car(Args), Mmap, Lex, 0, Mid, Tot, Menv),
                                                        {values, Ncls_2, M2_3, T2_3} = xae_mac_exp_match(al_cdr(Args), nil, Mmap, Lex, M1_7, T1_7, Menv, nil),
                                                        {values, [Hd | al_cons(Ns, Ncls_2)], M2_3, T2_3};
                                                        false -> case (Hn_1 =:= "recv-match") of
                                                            true -> {values, Ncls_3, M1_8, T1_8} = xae_mac_exp_match(Args, true, Mmap, Lex, Mid, Tot, Menv, nil),
                                                            {values, al_cons(Hd, Ncls_3), M1_8, T1_8};
                                                            false -> case (((Hn_1 =:= "if-some") orelse (Hn_1 =:= "when-some")) andalso
                                                                (is_list(Args) andalso Args =/= [])) of
                                                                true -> xae_t18_mac_exp_some(Hd, Hn_1, Args, Mmap, Lex, Mid, Tot, Menv);
                                                                false -> case (((Hn_1 =:= "if-match") orelse (Hn_1 =:= "when-match")) andalso
                                                                    (is_list(Args) andalso Args =/= []) andalso
                                                                    al_pairp(al_cdr(Args)) andalso
                                                                    al_pairp(al_cdr(al_cdr(Args)))) of
                                                                    true -> xae_t18_mac_exp_ifmatch(Hd, Hn_1, Args, Mmap, Lex, Mid, Tot, Menv);
                                                                    false -> case ((Hn_1 =:= "->>") andalso (is_list(Args) andalso Args =/= [])) of
                                                                        true -> {values, Nf, M1_9, T1_9} = xae_mac_exp_expr(al_car(Args), Mmap, Lex, 0, Mid, Tot, Menv),
                                                                        {values, Nsts, M2_4, T2_4} = xae_mac_exp_tsteps(al_cdr(Args), Mmap, Lex, M1_9, T1_9, Menv, nil),
                                                                        {values, [Hd | al_cons(Nf, Nsts)], M2_4, T2_4};
                                                                        false -> case (maps:is_key(Hn_1, Mmap) andalso (not maps:is_key(Hn_1, Lex))) of
                                                                            true -> case (Step >= 256) of
                                                                                true -> xae_raise(("Macro expansion depth limit exceeded in " ++ Hn_1));
                                                                                false -> case (al_car(Tot) >= 200000) of
                                                                                    true -> xae_raise("Macro expansion count limit exceeded");
                                                                                    false -> {values, Ex, Gm2} = xae_mac_apply(maps:get(Hn_1, Mmap, nil), Args, Mid, Menv, al_cdr(Tot)),
                                                                                    xae_mac_exp_expr(
                                                                                        xae_mres_out(Ex, maps:get(Hn_1, Mmap, nil), Lex),
                                                                                        Mmap,
                                                                                        Lex,
                                                                                        al_wrap((Step + 1)),
                                                                                        (Mid + 1),
                                                                                        al_cons(al_wrap((al_car(Tot) + 1)), Gm2),
                                                                                        Menv
                                                                                    )
                                                                                end
                                                                            end;
                                                                            false -> {values, Na, M1_10, T1_10} = xae_mac_exp_list(Args, Mmap, Lex, Mid, Tot, Menv, nil),
                                                                            {values, al_cons(Hd, Na), M1_10, T1_10}
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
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

%% Repeatedly expands a top-level macro call until its head is no longer a macro, enforcing depth/count limits; each
%% output of a macro of the module the call sits in resolves against `lex` (xae-mres-out).
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_mac_exp_top_mac(F, Mmap, Step, Mid, Tot, Menv, Lex) ->
    case ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        maps:is_key(string:lowercase(al_str(al_car(F))), Mmap)) of
        true ->
            Hn = string:lowercase(al_str(al_car(F))),
            case (not al_truthy(xae_proper_list_p(F))) of
                true -> xae_raise(("Malformed macro call in " ++ Hn));
                false -> case (Step >= 256) of
                    true -> xae_raise(("Macro expansion depth limit exceeded in " ++ Hn));
                    false -> case (al_car(Tot) >= 200000) of
                        true -> xae_raise("Macro expansion count limit exceeded");
                        false -> {values, Ex, Gm2} = xae_mac_apply(maps:get(Hn, Mmap, nil), al_cdr(F), Mid, Menv, al_cdr(Tot)),
                        xae_mac_exp_top_mac(
                            xae_mres_out(Ex, maps:get(Hn, Mmap, nil), Lex),
                            Mmap,
                            al_wrap((Step + 1)),
                            (Mid + 1),
                            al_cons(al_wrap((al_car(Tot) + 1)), Gm2),
                            Menv,
                            Lex
                        )
                    end
                end
            end;
        false -> {values, F, Mid, Tot}
    end.

%% Macro-expands inline refinement predicates on typed (name type pred) parameters.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_mac_exp_params(Ps, Mmap, Lex, Mid, Tot, Menv, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> {values, lists:reverse(Acc), Mid, Tot};
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso (xae_proper_list_len_loop(P, 0) =:= 3)) of
                true ->
                    {values, Np, M1, T1} = xae_mac_exp_expr(al_nth(2, P), Mmap, Lex, 0, Mid, Tot, Menv),
                    xae_mac_exp_params(
                        al_cdr(Ps),
                        Mmap,
                        Lex,
                        M1,
                        T1,
                        Menv,
                        al_cons([al_car(P), al_car(al_cdr(P)), Np], Acc)
                    );
                false -> xae_mac_exp_params(al_cdr(Ps), Mmap, Lex, Mid, Tot, Menv, al_cons(P, Acc))
            end
    end.

%% Re-wraps macro-expanded forms emitted inside a module body with __xa_mod_top ownership tags.
xae_mac_wrap_mtop_onto(Own, Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xae_mac_wrap_mtop_onto(Own, al_cdr(Xs), al_cons(['__xa_mod_top', Own, al_car(Xs)], Acc))
    end.

%% Checks whether a 2-element return-type form (t0 p0) carries a refinement predicate eligible for macro expansion rather than a compound type constructor.
% -spec xae_mac_ret_refinement_p(any()) -> boolean().
xae_mac_ret_refinement_p(Rawret) ->
    case ((is_list(Rawret) andalso Rawret =/= []) andalso
        (xae_proper_list_len_loop(Rawret, 0) =:= 2) andalso
        al_pairp(al_car(al_cdr(Rawret)))) of
        true ->
            T0 = al_car(Rawret),
            P0 = al_car(al_cdr(Rawret)),
            case (is_atom(T0) andalso (not (T0 =:= nil orelse T0 =:= []))) of
                true ->
                    Ts = string:lowercase(al_str(T0)),
                    case ((Ts =:= "values") orelse
                        (Ts =:= "fn") orelse
                        (Ts =:= "function") orelse
                        (Ts =:= "struct") orelse
                        (Ts =:= "?") orelse
                        (Ts =:= "tuple")) of
                        true -> nil;
                        false -> case ((Ts =:= "list") orelse
                            (Ts =:= "vec") orelse
                            (Ts =:= "pvec") orelse
                            (Ts =:= "!vec") orelse
                            (Ts =:= "map") orelse
                            (Ts =:= "!map") orelse
                            (Ts =:= "pair") orelse
                            (Ts =:= "future")) of
                            true -> case xae_ret_mentions_result_p(P0) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xae_ret_pred_head_p(P0)
                            end;
                            false -> true
                        end
                    end;
                false -> true
            end;
        false -> nil
    end.

%% Expands user macros inside every `def` member of an impl block (its parameters, return refinement and body),
%% leaving any other member for the impl validation to reject, as the compiler expands an impl method once Pass A
%% has lowered it to an ordinary definition.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_mac_exp_impl_members(Ms, Mmap, Mid, Tot, Menv, Acc, Own, Cmap) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> {values, lists:reverse(Acc), Mid, Tot};
        false ->
            M = al_car(Ms),
            case ((is_list(M) andalso M =/= []) andalso al_truthy(xae_impl_def_head_p(al_car(M)))) of
                true ->
                    {values, Out, M1, T1} = xae_mac_exp_top_loop([M], Mmap, Mid, Tot, Menv, nil, Own, Cmap),
                    xae_mac_exp_impl_members(al_cdr(Ms), Mmap, M1, T1, Menv, xae_rev_append(Out, Acc), Own, Cmap);
                false -> xae_mac_exp_impl_members(al_cdr(Ms), Mmap, Mid, Tot, Menv, al_cons(M, Acc), Own, Cmap)
            end
    end.

%% Expands top-level forms (splicing progn outputs, rejecting emitted modules and imports, and expanding defs/laws).
%% `own` names the module whose `__xa_mod_top` form is being expanded (nil elsewhere) and `cmap` is the wave's
%% resolution candidate map (xae-mres-cands): together they seed the module context of each definition and expression.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_mac_exp_top_loop(Todo, Mmap, Mid, Tot, Menv, Acc, Own, Cmap) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true -> {values, lists:reverse(Acc), Mid, Tot};
        false ->
            F = al_car(Todo),
            Rem = al_cdr(Todo),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "module") of
                        true -> xae_raise("Macro expansion cannot emit (module ...) declarations");
                        false -> case (Hn =:= "import") of
                            true -> xae_raise("Macro expansion cannot emit (import ...) declarations");
                            false -> case (Hn =:= "defmacro") of
                                true -> case (al_pairp(al_cdr(F)) andalso
                                    is_atom(al_car(al_cdr(F))) andalso
                                    maps:is_key(string:lowercase(al_str(al_car(al_cdr(F)))), Mmap)) of
                                    true -> xae_mac_exp_top_loop(Rem, Mmap, Mid, Tot, Menv, Acc, Own, Cmap);
                                    false -> case (al_truthy(xae_mac_uses_any([F], Mmap)) andalso (xae_proper_list_len_loop(F, 0) >= 4)) of
                                        true -> Mlex = xae_mac_bind_ps(al_nth(2, F), #{}),
                                        {values, Nb, M1, T1} = xae_mac_exp_list(al_cdr(al_cdr(al_cdr(F))), Mmap, Mlex, Mid, Tot, Menv, nil),
                                        xae_mac_exp_top_loop(
                                            Rem,
                                            Mmap,
                                            M1,
                                            T1,
                                            Menv,
                                            al_cons([al_car(F) | [al_car(al_cdr(F)) | al_cons(al_nth(2, F), Nb)]], Acc),
                                            Own,
                                            Cmap
                                        );
                                        false -> xae_mac_exp_top_loop(Rem, Mmap, Mid, Tot, Menv, al_cons(F, Acc), Own, Cmap)
                                    end
                                end;
                                false -> case maps:is_key(Hn, Mmap) of
                                    true -> {values, Ef, M1_1, T1_1} = xae_mac_exp_top_mac(F, Mmap, 0, Mid, Tot, Menv, xae_mres_ctx(Own, Cmap)),
                                    case ((is_list(Ef) andalso Ef =/= []) andalso
                                        is_atom(al_car(Ef)) andalso
                                        (string:lowercase(al_str(al_car(Ef))) =:= "progn") andalso
                                        al_truthy(xae_proper_list_p(Ef))) of
                                        true ->
                                            xae_mac_exp_top_loop(
                                                (xae_mac_flat_progns(al_cdr(Ef), nil) ++ Rem),
                                                Mmap,
                                                M1_1,
                                                T1_1,
                                                Menv,
                                                Acc,
                                                Own,
                                                Cmap
                                            );
                                        false -> xae_mac_exp_top_loop(al_cons(Ef, Rem), Mmap, M1_1, T1_1, Menv, Acc, Own, Cmap)
                                    end;
                                    false -> case ((Hn =:= "progn") andalso
                                        al_truthy(xae_proper_list_p(F)) andalso
                                        al_truthy(xae_mac_uses_any([F], Mmap))) of
                                        true -> xae_mac_exp_top_loop(
                                            (xae_mac_flat_progns(al_cdr(F), nil) ++ Rem),
                                            Mmap,
                                            Mid,
                                            Tot,
                                            Menv,
                                            Acc,
                                            Own,
                                            Cmap
                                        );
                                        false -> case (((Hn =:= "impl") orelse (Hn =:= "trait")) andalso
                                            al_truthy(xae_proper_list_p(F)) andalso
                                            al_pairp(al_cdr(F)) andalso
                                            al_truthy(xae_mac_uses_any([F], Mmap))) of
                                            true -> {values, Ms, M1_2, T1_2} = xae_mac_exp_impl_members(al_cdr(al_cdr(F)), Mmap, Mid, Tot, Menv, nil, Own, Cmap),
                                            xae_mac_exp_top_loop(
                                                Rem,
                                                Mmap,
                                                M1_2,
                                                T1_2,
                                                Menv,
                                                al_cons([al_car(F) | al_cons(al_car(al_cdr(F)), Ms)], Acc),
                                                Own,
                                                Cmap
                                            );
                                            false -> case ((Hn =:= "struct") orelse
                                                (Hn =:= "defstruct") orelse
                                                (Hn =:= "data") orelse
                                                (Hn =:= "type") orelse
                                                (Hn =:= "export") orelse
                                                (Hn =:= "extern-c") orelse
                                                (Hn =:= "export-c") orelse
                                                (Hn =:= "trait") orelse
                                                (Hn =:= "impl")) of
                                                true -> xae_mac_exp_top_loop(Rem, Mmap, Mid, Tot, Menv, al_cons(F, Acc), Own, Cmap);
                                                false -> case (not al_truthy(xae_mac_uses_any([F], Mmap))) of
                                                    true -> xae_mac_exp_top_loop(Rem, Mmap, Mid, Tot, Menv, al_cons(F, Acc), Own, Cmap);
                                                    false -> case ((Hn =:= "__xa_mod_top") andalso (xae_proper_list_len_loop(F, 0) =:= 3)) of
                                                        true -> Own2 = al_car(al_cdr(F)),
                                                        Inn = al_nth(2, F),
                                                        {values, Eout, M1_3, T1_3} = xae_mac_exp_top_loop([Inn], Mmap, Mid, Tot, Menv, nil, Own2, Cmap),
                                                        xae_mac_exp_top_loop(
                                                            Rem,
                                                            Mmap,
                                                            M1_3,
                                                            T1_3,
                                                            Menv,
                                                            xae_mac_wrap_mtop_onto(Own2, Eout, Acc),
                                                            Own,
                                                            Cmap
                                                        );
                                                        false -> case (((Hn =:= "law") orelse (Hn =:= "bidi-law") orelse (Hn =:= "verify-theorem")) andalso
                                                            (xae_proper_list_len_loop(F, 0) =:= 5)) of
                                                            true -> Lex = xae_mac_bind_ps(al_nth(2, F), xae_mres_ctx(Own, Cmap)),
                                                            {values, E1, M1_4, T1_4} = xae_mac_exp_expr(al_nth(3, F), Mmap, Lex, 0, Mid, Tot, Menv),
                                                            {values, E2, M2, T2} = xae_mac_exp_expr(al_nth(4, F), Mmap, Lex, 0, M1_4, T1_4, Menv),
                                                            xae_mac_exp_top_loop(
                                                                Rem,
                                                                Mmap,
                                                                M2,
                                                                T2,
                                                                Menv,
                                                                al_cons([al_car(F), al_car(al_cdr(F)), al_nth(2, F), E1, E2], Acc),
                                                                Own,
                                                                Cmap
                                                            );
                                                            false -> case (((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) andalso
                                                                al_pairp(al_cdr(F)) andalso
                                                                al_pairp(al_cdr(al_cdr(F))) andalso
                                                                al_pairp(al_cdr(al_cdr(al_cdr(F))))) of
                                                                true -> Ps = al_nth(2, F),
                                                                Lex_1 = xae_mac_bind_ps(Ps, xae_mres_ctx(xae_mres_def_mod(Own, al_car(al_cdr(F))), Cmap)),
                                                                After = al_cdr(al_cdr(al_cdr(F))),
                                                                HasRet = ((is_list(After) andalso After =/= []) andalso
                                                                    is_atom(al_car(After)) andalso
                                                                    (string:lowercase(al_str(al_car(After))) =:= "->") andalso
                                                                    al_pairp(al_cdr(After)) andalso
                                                                    al_pairp(al_cdr(al_cdr(After)))),
                                                                After1 = case al_truthy(HasRet) of
                                                                    true -> al_cdr(al_cdr(After));
                                                                    false -> After
                                                                end,
                                                                HasCap = case (is_list(After1) andalso After1 =/= []) of
                                                                    true ->
                                                                        case al_pairp(al_cdr(After1)) of true -> xae_mac_cap_spec_p(al_car(After1)); false -> nil end;
                                                                    false -> nil
                                                                end,
                                                                Body = case al_truthy(HasCap) of
                                                                    true -> al_cdr(After1);
                                                                    false -> After1
                                                                end,
                                                                {values, Nps, M0, T0} = xae_mac_exp_params(Ps, Mmap, Lex_1, Mid, Tot, Menv, nil),
                                                                {values, Nret, M1_5, T1_5} = case (al_truthy(HasRet) andalso al_truthy(xae_mac_ret_refinement_p(al_car(al_cdr(After))))) of
                                                                    true ->
                                                                        {values, Rp, Mr, Tr} = xae_mac_exp_expr(
                                                                            al_car(al_cdr(al_car(al_cdr(After)))),
                                                                            Mmap,
                                                                            al_put(Lex_1, "result", true),
                                                                            0,
                                                                            M0,
                                                                            T0,
                                                                            Menv
                                                                        ),
                                                                        {values, [al_car(al_car(al_cdr(After))), Rp], Mr, Tr};
                                                                    false ->
                                                                        {values, case al_truthy(HasRet) of
    true -> al_car(al_cdr(After));
    false -> nil
end, M0, T0}
                                                                end,
                                                                {values, Nb_1, M2_1, T2_1} = xae_mac_exp_list(Body, Mmap, Lex_1, M1_5, T1_5, Menv, nil),
                                                                Wcap = case al_truthy(HasCap) of
                                                                    true -> al_cons(al_car(After1), Nb_1);
                                                                    false -> Nb_1
                                                                end,
                                                                Wret = case al_truthy(HasRet) of
                                                                    true -> [al_car(After) | al_cons(Nret, Wcap)];
                                                                    false -> Wcap
                                                                end,
                                                                Nf = [al_car(F) | [al_car(al_cdr(F)) | al_cons(Nps, Wret)]],
                                                                xae_mac_exp_top_loop(Rem, Mmap, M2_1, T2_1, Menv, al_cons(Nf, Acc), Own, Cmap);
                                                                false -> {values, Ef_1, M1_6, T1_6} = xae_mac_exp_expr(F, Mmap, xae_mres_ctx(Own, Cmap), 0, Mid, Tot, Menv),
                                                                xae_mac_exp_top_loop(Rem, Mmap, M1_6, T1_6, Menv, al_cons(Ef_1, Acc), Own, Cmap)
                                                            end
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
                false -> xae_mac_exp_top_loop(Rem, Mmap, Mid, Tot, Menv, al_cons(F, Acc), Own, Cmap)
            end
    end.

%% Checks whether a def/defun carries a capability annotation so impure helpers are excluded from the macro env.
xae_mac_def_has_cap_p(F) ->
    After = al_cdr(al_cdr(al_cdr(F))),
    HasRet = ((is_list(After) andalso After =/= []) andalso
        is_atom(al_car(After)) andalso
        (string:lowercase(al_str(al_car(After))) =:= "->") andalso
        al_pairp(al_cdr(After)) andalso
        al_pairp(al_cdr(al_cdr(After)))),
    After1 = case al_truthy(HasRet) of
        true -> al_cdr(al_cdr(After));
        false -> After
    end,
    case (is_list(After1) andalso After1 =/= []) of
        true ->
            case al_pairp(al_cdr(After1)) of true -> xae_mac_cap_spec_p(al_car(After1)); false -> nil end;
        false -> nil
    end.

%% Single pass marking helper functions as blocked if they reference any currently blocked macro or helper.
xae_mac_blocked_pass(Forms, Blocked, Changed) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Blocked, Changed);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                al_pairp(al_cdr(F)) andalso
                (not al_null(xae_def_hdr_name(al_car(al_cdr(F)))))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) andalso
                        al_pairp(al_cdr(al_cdr(F))) andalso
                        al_pairp(al_cdr(al_cdr(al_cdr(F))))) of
                        true ->
                            Nm = string:lowercase(al_str(xae_def_hdr_name(al_car(al_cdr(F))))),
                            Hlex = xae_mac_bind_ps(al_nth(2, F), #{}),
                            case ((not maps:is_key(Nm, Blocked)) andalso
                                al_truthy(xae_mac_uses_code(xae_mac_push_lex(al_cdr(al_cdr(al_cdr(F))), Hlex, nil), Blocked))) of
                                true -> xae_mac_blocked_pass(al_cdr(Forms), al_put(Blocked, Nm, true), true);
                                false -> xae_mac_blocked_pass(al_cdr(Forms), Blocked, Changed)
                            end;
                        false -> xae_mac_blocked_pass(al_cdr(Forms), Blocked, Changed)
                    end;
                false -> xae_mac_blocked_pass(al_cdr(Forms), Blocked, Changed)
            end
    end.

%% Computes the transitive closure of definitions depending on active macros so wave expansion orders dependencies.
xae_mac_blocked_closure(Forms, Blocked) ->
    R = xae_mac_blocked_pass(Forms, Blocked, nil),
    case al_truthy(al_cdr(R)) of
        true -> xae_mac_blocked_closure(Forms, al_car(R));
        false -> al_car(R)
    end.

%% Evaluates a pure helper or type form into the sandboxed macro env, skipping forms that depend on unexpanded macro types.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_mac_try_eval(F, Menv) ->
    Res = try
        {values, _V, Ng} = xae_eval(F, Menv),
        al_cons('xae-ok-sentinel', Ng)
    catch
        throw:{al_return, AlRv_1} -> AlRv_1
    end,
    case ((is_list(Res) andalso Res =/= []) andalso (al_car(Res) =:= 'xae-ok-sentinel')) of
        true -> al_cdr(Res);
        false -> Menv
    end.

%% Registers unblocked defmacros (consuming `mac:` authcounts and rejecting forged `/` macros) and evaluates pure helpers into the macro env.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_mac_prep_wave(Forms, Blocked, Menv, Mmap, Privmap, Hasauth, Authcounts) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> {values, Menv, Mmap, Authcounts};
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "defmacro") of
                        true -> Mname = string:lowercase(al_str(al_car(al_cdr(F)))),
                        RawBody = al_cdr(al_cdr(al_cdr(F))),
                        Body0 = case al_null(al_cdr(RawBody)) of
                            true -> al_car(RawBody);
                            false -> al_cons(progn, RawBody)
                        end,
                        Mlex = xae_mac_bind_ps(al_nth(2, F), #{}),
                        case al_truthy(xae_mac_uses_code([al_cons(Body0, Mlex)], Blocked)) of
                            true -> xae_mac_prep_wave(al_cdr(Forms), Blocked, Menv, Mmap, Privmap, Hasauth, Authcounts);
                            false ->
                                _Nx = xae_mac_chk_no_xam([F]),
                                Ps = xae_mac_parse_params(al_nth(2, F), #{}, nil, Mname),
                                Body1 = xae_mac_rw_gs(Body0, nil, 0),
                                Own0 = xae_mod_priv_of_fn(Mname),
                                Mkey = case ((not (Own0 =:= nil orelse Own0 =:= [])) andalso al_truthy(Hasauth)) of
                                    true -> ("mac:" ++ Mname);
                                    false -> ""
                                end,
                                HasMkey = ((al_len(Mkey) > 0) andalso maps:is_key(Mkey, Authcounts)),
                                Mcnt = case al_truthy(HasMkey) of
                                    true -> maps:get(Mkey, Authcounts, nil);
                                    false -> 0
                                end,
                                _Redef = case (al_truthy(HasMkey) andalso (Mcnt =< 0)) of
                                    true -> xae_raise(("Module error: identifier cannot contain '/': " ++ al_str(al_car(al_cdr(F)))));
                                    false -> true
                                end,
                                MacOwn = case (al_truthy(HasMkey) andalso (Mcnt > 0)) of
                                    true -> Own0;
                                    false -> nil
                                end,
                                Ac2 = case (MacOwn =:= nil orelse MacOwn =:= []) of
                                    true -> Authcounts;
                                    false -> al_put(Authcounts, Mkey, al_wrap((Mcnt - 1)))
                                end,
                                xae_mac_prep_wave(
                                    al_cdr(Forms),
                                    Blocked,
                                    Menv,
                                    al_put(Mmap, Mname, al_vec([Mname, al_car(Ps), al_cdr(Ps), Body1, xae_mac_mg_ids([Body0], nil), Privmap, MacOwn])),
                                    Privmap,
                                    Hasauth,
                                    Ac2
                                )
                        end;
                        false -> case ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) of
                            true -> Fnm = case al_pairp(al_cdr(F)) of
                                true -> xae_def_hdr_name(al_car(al_cdr(F)));
                                false -> nil
                            end,
                            Nm = case (not (Fnm =:= nil orelse Fnm =:= [])) of
                                true -> string:lowercase(al_str(Fnm));
                                false -> ""
                            end,
                            case (al_truthy(xae_mac_xam_pfx_p(Nm)) orelse
                                al_truthy(xae_mac_def_has_cap_p(F)) orelse
                                (al_pairp(al_cdr(al_cdr(F))) andalso
                                    al_pairp(al_cdr(al_cdr(al_cdr(F)))) andalso
                                    al_truthy(xae_mac_uses_code(
                                        xae_mac_push_lex(al_cdr(al_cdr(al_cdr(F))), xae_mac_bind_ps(al_nth(2, F), #{}), nil),
                                        Blocked
                                    )))) of
                                true -> xae_mac_prep_wave(al_cdr(Forms), Blocked, Menv, Mmap, Privmap, Hasauth, Authcounts);
                                false ->
                                    xae_mac_prep_wave(
                                        al_cdr(Forms),
                                        Blocked,
                                        xae_mac_try_eval(F, Menv),
                                        Mmap,
                                        Privmap,
                                        Hasauth,
                                        Authcounts
                                    )
                            end;
                            false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data") orelse (Hn =:= "type")) of
                                true -> case al_truthy(xae_mac_uses_code([al_cons(F, #{})], Blocked)) of
                                    true -> xae_mac_prep_wave(al_cdr(Forms), Blocked, Menv, Mmap, Privmap, Hasauth, Authcounts);
                                    false ->
                                        xae_mac_prep_wave(
                                            al_cdr(Forms),
                                            Blocked,
                                            xae_mac_try_eval(F, Menv),
                                            Mmap,
                                            Privmap,
                                            Hasauth,
                                            Authcounts
                                        )
                                end;
                                false -> xae_mac_prep_wave(al_cdr(Forms), Blocked, Menv, Mmap, Privmap, Hasauth, Authcounts)
                            end
                        end
                    end;
                false -> xae_mac_prep_wave(al_cdr(Forms), Blocked, Menv, Mmap, Privmap, Hasauth, Authcounts)
            end
    end.

%% Rejects programs that define the same symbol as both a function and a defmacro.
xae_mac_chk_fn_clash(Forms, Mset) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> true;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                al_pairp(al_cdr(F)) andalso
                (not al_null(xae_def_hdr_name(al_car(al_cdr(F)))))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    Nm = string:lowercase(al_str(xae_def_hdr_name(al_car(al_cdr(F))))),
                    case (((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) andalso
                        maps:is_key(Nm, Mset)) of
                        true -> xae_raise(("Name defined as both a function and a macro: " ++ Nm));
                        false -> xae_mac_chk_fn_clash(al_cdr(Forms), Mset)
                    end;
                false -> xae_mac_chk_fn_clash(al_cdr(Forms), Mset)
            end
    end.

%% Iterates multi-wave macro expansion (up to 16 meta-passes), consuming `mac:` authcounts per wave, enforcing
%% per-expansion module privacy, and returning `(values final-forms remaining-authcounts)`.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_mac_run_waves_acc(Forms, StartId, PassNum, SeenMacs, Unqual, Privmap, Hasauth, Authcounts) ->
    Seen2 = xae_trait_macro_names(Forms, SeenMacs),
    _Tchk = case al_truthy(xae_has_trait_p(Forms)) of
        true ->
            case (al_len(Seen2) > 0) of
                true -> xae_trait_chk_macros(Forms, Seen2);
                false -> true
            end,
            case (al_len(Unqual) > 0) of
                true -> xae_trait_chk_unqual_imports(Forms, Unqual);
                false -> true
            end,
            case (al_len(Unqual) > 0) of
                true -> xae_trait_chk_unqual_names(Forms, Unqual);
                false -> true
            end;
        false -> true
    end,
    case (not al_truthy(xae_has_defmacro_p(Forms))) of
        true -> {values, Forms, Authcounts};
        false -> case (PassNum >= 16) of
            true -> xae_raise("Macro expansion meta-pass limit exceeded (max 16)");
            false -> AllMset = xae_mac_collect_set(Forms, #{}),
            _Clash = xae_mac_chk_fn_clash(Forms, AllMset),
            Blocked = xae_mac_blocked_closure(Forms, AllMset),
            Menv0 = xae_make_pure_env(),
            Menv1 = xae_genv_with_structs(Menv0, xae_prescan_type_decls_soft(Forms, xae_genv_structs(Menv0))),
            {values, Menv, Mmap, Ac2} = xae_mac_prep_wave(Forms, Blocked, Menv1, #{}, Privmap, Hasauth, Authcounts),
            case (al_len(Mmap) =:= 0) of
                true -> xae_raise("Macro dependency cycle: no defmacro can expand without another active defmacro");
                false ->
                    {values, Nforms, Nid, _Tot} = xae_mac_exp_top_loop(
                        Forms,
                        Mmap,
                        StartId,
                        al_cons(0, xae_mac_mg_collect([Forms], #{})),
                        Menv,
                        nil,
                        nil,
                        xae_mres_cands(Forms)
                    ),
                    xae_mac_run_waves_acc(Nforms, Nid, al_wrap((PassNum + 1)), Seen2, Unqual, Privmap, Hasauth, Ac2)
            end
        end
    end.

%% Rejects a top-level `(export ...)` of a private module symbol (impl helpers and specializations included, through
%% `xae-mod-priv-hit`) with the compiler's `xa-mod-chk-export-priv` diagnostic.
% -spec xae_mod_chk_export_priv(any(), xae_str_map()) -> boolean().
xae_mod_chk_export_priv(Syms, Privmap) ->
    case (not (is_list(Syms) andalso Syms =/= [])) of
        true -> true;
        false -> case (is_atom(al_car(Syms)) andalso
            (not al_null(al_car(Syms))) andalso
            (not al_null(xae_mod_priv_hit(string:lowercase(al_str(al_car(Syms))), Privmap)))) of
            true -> xae_raise(("Module error: cannot export private module symbol " ++ al_str(al_car(Syms))));
            false -> xae_mod_chk_export_priv(al_cdr(Syms), Privmap)
        end
    end.

%% Normalize f64 literals in code position -> (quote <f64>) before macro expansion
%% (matching the compiler's xa-norm-vec-lits AST view while keeping vecp as vecp).
%% Iteratively scans an AST to check whether any f64 literal is present before running normalization.
xae_nfl_has_f64(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            case (is_list(X) andalso X =/= []) of
                true -> xae_nfl_has_f64([al_car(X) | al_cons(al_cdr(X), al_cdr(Stk))]);
                false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                    true -> xae_nfl_has_f64(xae_push_vec_work(X, al_wrap((al_len(X) - 1)), al_cdr(Stk)));
                    false -> case is_float(X) of
                        true -> true;
                        false -> xae_nfl_has_f64(al_cdr(Stk))
                    end
                end
            end
    end.

%% Pushes vector elements in index order paired with their normalization mode onto the iterative f64-literal stack.
xae_nfl_push_vec_elems(V, I, Mode, Acc) ->
    case (I < 0) of
        true -> Acc;
        false -> xae_nfl_push_vec_elems(V, al_wrap((I - 1)), Mode, al_cons(al_cons(Mode, al_at(V, I)), Acc))
    end.

%% Collects pair-chain elements in reverse order for iterative f64-literal AST traversal.
xae_nfl_rev_kids(X, Acc) ->
    case (is_list(X) andalso X =/= []) of
        true -> xae_nfl_rev_kids(al_cdr(X), al_cons(al_car(X), Acc));
        false -> Acc
    end.

%% Pushes reversed list children onto the f64-literal normalization stack with distinct modes for positions 0, 1, and >=2.
xae_nfl_pk3(Rev, I, Ma, Mb, Mc, Stk) ->
    case (Rev =:= nil orelse Rev =:= []) of
        true -> Stk;
        false ->
            M = case (I =:= 0) of
                true -> Ma;
                false -> case (I =:= 1) of
                    true -> Mb;
                    false -> Mc
                end
            end,
            xae_nfl_pk3(al_cdr(Rev), al_wrap((I - 1)), Ma, Mb, Mc, al_cons(al_cons(M, al_car(Rev)), Stk))
    end.

%% Counts cons cells along the spine of a possibly improper list for iterative f64-literal reconstruction.
xae_nfl_list_len(X, N) ->
    case (is_list(X) andalso X =/= []) of
        true -> xae_nfl_list_len(al_cdr(X), al_wrap((N + 1)));
        false -> N
    end.

%% Returns the terminating tail (nil or dotted cdr) of a pair chain for f64-literal reconstruction.
xae_nfl_list_tail(X) ->
    case (is_list(X) andalso X =/= []) of
        true -> xae_nfl_list_tail(al_cdr(X));
        false -> X
    end.

%% Pops n reconstructed child values from a value stack onto a target tail (list or dotted atom).
% -spec xae_nfl_pop_n(integer(), list(), any()) -> {any(), any()}.
xae_nfl_pop_n(N, Vals, Acc) ->
    case (N =:= 0) of
        true -> al_cons(Acc, Vals);
        false -> xae_nfl_pop_n(al_wrap((N - 1)), al_cdr(Vals), al_cons(al_car(Vals), Acc))
    end.

%% True when rebuilt spine `a` has every element and its terminal tail `eq` to `b` (for O(n) copy-on-write).
xae_nfl_same_p(A, B) ->
    case (A =:= B) of
        true -> true;
        false -> case ((is_list(A) andalso A =/= []) andalso
            (is_list(B) andalso B =/= []) andalso
            (al_car(A) =:= al_car(B))) of
            true -> xae_nfl_same_p(al_cdr(A), al_cdr(B));
            false -> nil
        end
    end.

%% True when rebuilt element list `xs` matches vector `v` from index `i` elementwise by `eq`.
xae_nfl_vec_same_p(Xs, V, I) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            case (al_car(Xs) =:= al_at(V, I)) of
                true ->
                    xae_nfl_vec_same_p(al_cdr(Xs), V, al_wrap((I + 1)));
                false -> nil
            end
    end.

%% Wraps an f64 literal as (quote x) in code position, leaves it bare in quoted data and quasiquote templates, and rejects it as a case key.
xae_nfl_f64_atom(Kind, X) ->
    case ((Kind =:= 4) orelse (Kind >= 10)) of
        true -> X;
        false -> case (Kind =:= 6) of
            true -> xae_raise("Float literal not allowed as a case key (case keys are symbols, integers and strings; compare floats with f64= in an if)");
            false -> [quote, X]
        end
    end.

%% Keeps case-key rejection mode and quasiquote nesting mode inside vectors while treating other vector contents as quoted data.
xae_nfl_vec_mode(Kind) ->
    case (Kind =:= 6) of
        true -> Kind;
        false -> case (Kind >= 10) of
            true -> Kind;
            false -> 4
        end
    end.

%% Selects child traversal modes (code, quoted data, quasiquote template, case clause, case key) based on parent mode and head symbol.
xae_nfl_modes(Kind, Hn) ->
    case (Kind =:= 4) of
        true -> [4, 4, 4];
        false -> case (Kind =:= 6) of
            true -> [6, 6, 6];
            false -> case (Kind =:= 5) of
                true -> [6, 1, 1];
                false -> case (Hn =:= "quote") of
                    true -> [1, 4, 4];
                    false -> case (Hn =:= "quasiquote") of
                        true -> [1, 10, 10];
                        false -> case (Hn =:= "case") of
                            true -> [1, 1, 5];
                            false -> case (Hn =:= "__xa_vec_lit") of
                                true -> [4, 4, 4];
                                false -> [1, 1, 1]
                            end
                        end
                    end
                end
            end
        end
    end.

%% Schedules child normalization for a pair inside a quasiquote template (kind >= 10), keeping __xa_vec_lit
%% elements at kind, stepping depth on 1-arg unquote/unquote-splicing/quasiquote, and walking ordinary pairs cons-by-cons.
xae_nfl_visit_qq_pair(Kind, X, Stk, Vals) ->
    Hd = al_car(X),
    Tl = al_cdr(X),
    Hn = case is_atom(Hd) of
        true -> string:lowercase(al_str(Hd));
        false -> ""
    end,
    case (Hn =:= "__xa_vec_lit") of
        true -> N = xae_nfl_list_len(X, 0),
        Dtl = xae_nfl_list_tail(X),
        Stk1 = case (not (Dtl =:= nil orelse Dtl =:= [])) of
            true -> [al_cons(Kind, Dtl) | al_cons([7 | al_cons(N, X)], Stk)];
            false -> al_cons([2 | [N, nil, X]], Stk)
        end,
        xae_nfl_loop(xae_nfl_pk3(xae_nfl_rev_kids(X, nil), al_wrap((N - 1)), Kind, Kind, Kind, Stk1), Vals);
        false -> case (((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing")) andalso
            (is_list(Tl) andalso Tl =/= []) andalso
            al_null(al_cdr(Tl))) of
            true -> Nk = case (Kind =:= 10) of
                true -> 1;
                false -> al_wrap((Kind - 1))
            end,
            xae_nfl_loop([al_cons(1, Hd) | [al_cons(Nk, al_car(Tl)) | al_cons([2 | [2, nil, X]], Stk)]], Vals);
            false -> case ((Hn =:= "quasiquote") andalso (is_list(Tl) andalso Tl =/= []) andalso al_null(al_cdr(Tl))) of
                true -> xae_nfl_loop(
                    [al_cons(1, Hd) | [al_cons(al_wrap((Kind + 1)), al_car(Tl)) | al_cons([2 | [2, nil, X]], Stk)]],
                    Vals
                );
                false -> xae_nfl_loop([al_cons(Kind, Hd) | [al_cons(Kind, Tl) | al_cons(al_cons(8, X), Stk)]], Vals)
            end
        end
    end.

%% Expands a pair node into child work items and a reconstruction frame on the iterative f64-literal normalizer stack.
xae_nfl_visit_pair(Kind, X, Stk, Vals) ->
    case (Kind >= 10) of
        true -> xae_nfl_visit_qq_pair(Kind, X, Stk, Vals);
        false ->
            N = xae_nfl_list_len(X, 0),
            Tl = xae_nfl_list_tail(X),
            Hn = case is_atom(al_car(X)) of
                true -> string:lowercase(al_str(al_car(X)));
                false -> ""
            end,
            Md = xae_nfl_modes(Kind, Hn),
            Stk1 = case ((not (Tl =:= nil orelse Tl =:= [])) andalso
                ((Kind =:= 4) orelse ((Kind =:= 6) andalso is_float(Tl)))) of
                true -> [al_cons(al_nth(2, Md), Tl) | al_cons([7 | al_cons(N, X)], Stk)];
                false -> al_cons([2 | [N, Tl, X]], Stk)
            end,
            xae_nfl_loop(
                xae_nfl_pk3(
                    xae_nfl_rev_kids(X, nil),
                    al_wrap((N - 1)),
                    al_car(Md),
                    al_nth(1, Md),
                    al_nth(2, Md),
                    Stk1
                ),
                Vals
            )
    end.

%% Dispatches a single node (pair, vector, f64, or other atom) during iterative f64-literal normalization.
xae_nfl_visit(Kind, X, Stk, Vals) ->
    case (is_list(X) andalso X =/= []) of
        true -> xae_nfl_visit_pair(Kind, X, Stk, Vals);
        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
            true -> N = al_len(X),
            xae_nfl_loop(
                xae_nfl_push_vec_elems(
                    X,
                    al_wrap((N - 1)),
                    xae_nfl_vec_mode(Kind),
                    al_cons([3 | al_cons(N, X)], Stk)
                ),
                Vals
            );
            false -> case is_float(X) of
                true -> xae_nfl_loop(Stk, al_cons(xae_nfl_f64_atom(Kind, X), Vals));
                false -> xae_nfl_loop(Stk, al_cons(X, Vals))
            end
        end
    end.

%% Iterative stack machine normalizing code-position f64 literals to (quote <f64>) and rejecting float case keys,
%% reusing unchanged pairs and vectors by identity (`eq`) so shared datums never split.
xae_nfl_loop(Stk, Vals) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_car(Vals);
        false ->
            Fr = al_car(Stk),
            Kind = al_car(Fr),
            X = al_cdr(Fr),
            case (Kind =:= 2) of
                true -> Pr = xae_nfl_pop_n(al_car(X), Vals, al_nth(1, X)),
                xae_nfl_loop(
                    al_cdr(Stk),
                    al_cons(case al_truthy(xae_nfl_same_p(al_car(Pr), al_nth(2, X))) of
                        true -> al_nth(2, X);
                        false -> al_car(Pr)
                    end, al_cdr(Pr))
                );
                false -> case (Kind =:= 3) of
                    true -> Pr_1 = xae_nfl_pop_n(al_car(X), Vals, nil),
                    xae_nfl_loop(
                        al_cdr(Stk),
                        al_cons(case al_truthy(xae_nfl_vec_same_p(al_car(Pr_1), al_cdr(X), 0)) of
                            true -> al_cdr(X);
                            false -> al_apply(vec, al_car(Pr_1))
                        end, al_cdr(Pr_1))
                    );
                    false -> case (Kind =:= 7) of
                        true -> Pr_2 = xae_nfl_pop_n(al_car(X), al_cdr(Vals), al_car(Vals)),
                        xae_nfl_loop(
                            al_cdr(Stk),
                            al_cons(case al_truthy(xae_nfl_same_p(al_car(Pr_2), al_cdr(X))) of
                                true -> al_cdr(X);
                                false -> al_car(Pr_2)
                            end, al_cdr(Pr_2))
                        );
                        false -> case (Kind =:= 8) of
                            true -> A = al_car(al_cdr(Vals)),
                            D = al_car(Vals),
                            xae_nfl_loop(
                                al_cdr(Stk),
                                al_cons(case ((A =:= al_car(X)) andalso (D =:= al_cdr(X))) of
                                    true -> X;
                                    false -> al_cons(A, D)
                                end, al_cdr(al_cdr(Vals)))
                            );
                            false -> xae_nfl_visit(Kind, X, al_cdr(Stk), Vals)
                        end
                    end
                end
            end
    end.

%% Fast-path entry normalizing code-position f64 literals only when the program actually contains an f64 value.
xae_norm_f64_lits(Forms) ->
    case al_truthy(xae_nfl_has_f64([Forms])) of
        true -> xae_nfl_loop([al_cons(1, Forms)], nil);
        false -> Forms
    end.

%% macro-time helper copies only serve the macro expansion: drop them from the expanded program
xae_mh_copy_form_p(F) ->
    Fnm = case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
        true -> xae_def_hdr_name(al_car(al_cdr(F)));
        false -> nil
    end,
    case (not (Fnm =:= nil orelse Fnm =:= [])) of
        true ->
            case al_truthy(begin
                Hn = string:lowercase(al_str(al_car(F))),
                ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local"))
            end) of
                true ->
                    (string_find(string:lowercase(al_str(Fnm)), "/__xa_mh_", 0) >= 0);
                false -> nil
            end;
        false -> nil
    end.

%% Strips temporary /__xa_mh_* macro-time helper copies out of the form list after macro expansion completes.
xae_mh_strip_loop(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xae_mh_copy_form_p(al_car(Forms))) of
            true -> xae_mh_strip_loop(al_cdr(Forms), Acc);
            false -> xae_mh_strip_loop(al_cdr(Forms), al_cons(al_car(Forms), Acc))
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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

