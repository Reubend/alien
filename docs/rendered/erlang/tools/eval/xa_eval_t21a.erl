% [Alien pure view (erlang) | 213 fns, 0 structs | 1 effectful]
-module(alien_mod).
-export([xae_t21a_ntbase_tag/0, xae_t21a_ntbase_p/1, xae_t21a_carrier_r2_p/1, xae_t21a_carrier_args_p/1, xae_t21a_carrier_p/1, xae_t21a_unwrap_carrier_r2/1, xae_t21a_prescan_carrier/4, xae_t21a_desugar_forms/1, xae_t21a_finalize_prescan/2, xae_t21a_sym_amp_p/1, xae_t21a_qual_nt_head_p/2, xae_t21a_erased_name/2, xae_t21a_validate_qual_sym/4, xae_t21a_validate_qual_app/7, xae_t21a_mod_rw_qual_sym/3, xae_t21a_extract_bind_lhs/2, xae_t21a_bang_nt_ok_p/2, xae_t21a_qual_nt_ok_p/3, xae_t21a_is_newtype_p/2, xae_t21a_type_pat_test/3, xae_t21a_eval_nt_ok_p/4, xae_t21a_eval_newtype/2, xae_t21a_chk_helper_redefs/2, xae_t21a_chk_extern_name/2, xae_t21n_spec_pfx/0, xae_t21n_key_pfx/0, xae_t21n_norm/1, xae_t21n_ment_p/2, xae_t21n_unalias/3, xae_t21n_unalias_list/4, xae_t21n_ty/3, xae_t21n_tys/4, xae_t21n_decl_ty/2, xae_t21n_helper_ty/4, xae_t21n_with_ty/5, xae_t21n_rewrite/2, xae_t21n_need_p/1, xae_t21n_opt_impls_p/1, xae_t21n_name_set/2, xae_t21n_map_vals/3, xae_t21n_gens/3, xae_t21n_cs_tps/2, xae_t21n_bimpls/2, xae_t21n_top_forms/3, xae_t21n_top/2, xae_t21n_items/3, xae_t21n_def/2, xae_t21n_def_abs/2, xae_t21n_impl_cx/2, xae_t21n_abs_ctx/3, xae_t21n_abs_tps/2, xae_t21n_abs_where/4, xae_t21n_tr_name/1, xae_t21n_tr_names/2, xae_t21n_abs_close/4, xae_t21n_tr_closure/3, xae_t21n_fact_close/3, xae_t21n_fact_keys/3, xae_t21n_fact_key/2, xae_t21n_open_tvs/2, xae_t21n_param_env/3, xae_t21n_values_tys/1, xae_t21n_bind_env/4, xae_t21n_ex/3, xae_t21n_exs/4, xae_t21n_form/5, xae_t21n_let_bnds/6, xae_t21n_cls/6, xae_t21n_some/4, xae_t21n_some_bnds/4, xae_t21n_sp_method_p/2, xae_t21n_self_idx/3, xae_t21n_tcall/4, xae_t21n_conc_impl_p/3, xae_t21n_disp/4, xae_t21n_chk_p/3, xae_t21n_known_ty_p/3, xae_t21n_builtin_ty_p/1, xae_t21n_impl_ok_p/4, xae_t21n_tg_bind/3, xae_t21n_dist_tps_p/3, xae_t21n_cs_ok_p/5, xae_t21n_cs_walk/3, xae_t21n_wcs_walk/3, xae_t21n_trs_ok_p/5, xae_t21n_no_impl/2, xae_t21n_disp_ty/1, xae_t21n_chk_call/3, xae_t21n_sups_ok_p/4, xae_t21n_all_sups/2, xae_t21n_sup_list/2, xae_t21n_sups_walk/4, xae_t21n_chk_pack/3, xae_t21n_chk_calls/3, xae_t21n_abs_ment_p/2, xae_t21n_chk_entail/3, xae_t21n_ent_trs/3, xae_t21n_ent_open/3, xae_t21n_chk_entailed/3, xae_t21n_entailed_p/4, xae_t21n_ent_all_p/4, xae_t21n_chk_open_pack/3, xae_t21n_free_impls_p/3, xae_t21n_cs_free_p/1, xae_t21n_open_p/2, xae_t21n_binds_list/3, xae_t21n_bdef/4, xae_t21n_item_def/2, xae_t21n_gcall/5, xae_t21n_gspec/3, xae_t21n_fill_unbound/2, xae_t21n_gmatch/6, xae_t21n_gmatch_1/5, xae_t21n_anyb_p/2, xae_t21n_anysub/2, xae_t21n_gcons_p/3, xae_t21n_unopt/1, xae_t21n_unopt_list/2, xae_t21n_any_p/1, xae_t21n_gen_cs_chk/4, xae_t21n_gcs_walk/4, xae_t21n_pack/4, xae_t21n_pack_key/3, xae_t21n_pack_specs/3, xae_t21n_pack_tr_specs/5, xae_t21n_bare_tps/4, xae_t21n_chk_pfx/0, xae_t21n_pack_slot_chk/5, xae_t21n_trs_only/4, xae_t21n_str_mem_p/2, xae_t21n_par_chk_at/7, xae_t21n_pack_cs_ok_p/3, xae_t21n_sup_names/2, xae_t21n_pack_m_specs/7, xae_t21n_thr_name/0, xae_t21n_steps/5, xae_t21n_step_ty/4, xae_t21n_step_call/5, xae_t21n_spec_name/3, xae_t21n_spec_parse/1, xae_t21n_scan/2, xae_t21n_new_keys/3, xae_t21n_specs/5, xae_t21n_gen_all/3, xae_t21n_zip/3, xae_t21n_ghdr_tps/4, xae_t21n_split3/1, xae_t21n_gen/2, xae_t21n_uncap/2, xae_t21n_low_set/2, xae_t21n_syms/2, xae_t21n_spec_def/4, xae_t21n_dflts/3, xae_t21n_dflt_ms/7, xae_t21n_default_form/6, xae_t21n_pack_okey/1, xae_t21n_key_sym_p/1, xae_t21n_spec_syms_p/1, xae_t21n_pack_ospecs/1, xae_t21n_pack_slot_fn/4]).

%% Unforgeable marker function tagging the base type of a desugared newtype carrier `(struct Hdr (field (<tag> Base)))`.
xae_t21a_ntbase_tag() ->
    nil.

%% True when `x` is a carrier base wrapper `(<xae-t21a-ntbase-tag> Base)`.
% -spec xae_t21a_ntbase_p(any()) -> boolean().
xae_t21a_ntbase_p(X) ->
    ((is_list(X) andalso X =/= []) andalso
        (al_car(X) =:= fun xae_t21a_ntbase_tag/0) andalso
        al_pairp(al_cdr(X)) andalso
        al_null(al_cdr(al_cdr(X)))).

%% True when a struct field-spec list `r2` is a single newtype carrier field `((field (<tag> Base)))`.
% -spec xae_t21a_carrier_r2_p(any()) -> boolean().
xae_t21a_carrier_r2_p(R2) ->
    case (is_list(R2) andalso R2 =/= []) of
        true ->
            case al_null(al_cdr(R2)) of
                true ->
                    begin
                        F0 = al_car(R2),
                        case (is_list(F0) andalso F0 =/= []) of
                            true ->
                                case is_atom(al_car(F0)) of
                                    true ->
                                        case (not al_null(al_car(F0))) of
                                            true ->
                                                case al_pairp(al_cdr(F0)) of
                                                    true ->
                                                        case al_null(al_cdr(al_cdr(F0))) of
                                                            true ->
                                                                xae_t21a_ntbase_p(al_car(al_cdr(F0)));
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
    end.

%% True when `args` of a `(struct ...)` form is a desugared newtype carrier `(Hdr (field (<tag> Base)))`.
% -spec xae_t21a_carrier_args_p(any()) -> boolean().
xae_t21a_carrier_args_p(Args) ->
    case (is_list(Args) andalso Args =/= []) of
        true ->
            xae_t21a_carrier_r2_p(al_cdr(Args));
        false -> nil
    end.

%% True when top-level form `f` is a desugared newtype carrier `(struct Hdr (field (<tag> Base)))`.
% -spec xae_t21a_carrier_p(any()) -> boolean().
xae_t21a_carrier_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case is_atom(al_car(F)) of
                true ->
                    case (not al_null(al_car(F))) of
                        true ->
                            case (string:lowercase(al_str(al_car(F))) =:= "struct") of
                                true ->
                                    xae_t21a_carrier_args_p(al_cdr(F));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Unwrap a carrier field list `((field (<tag> Base)))` to `((field Base))` for generic struct field readers.
xae_t21a_unwrap_carrier_r2(R2) ->
    F0 = al_car(R2),
    [[al_car(F0), al_car(al_cdr(al_car(al_cdr(F0))))]].

%% Record newtype base metadata into `smap` during type prescanning when `f` is a desugared newtype carrier.
% -spec xae_t21a_prescan_carrier(any(), string(), any(), any()) -> any().
xae_t21a_prescan_carrier(F, Nm, Tps, Smap) ->
    case (not al_truthy(xae_t21a_carrier_p(F))) of
        true -> Smap;
        false ->
            F0 = al_nth(2, F),
            Field = al_car(F0),
            Base = al_car(al_cdr(al_car(al_cdr(F0)))),
            Prev = al_map_get_or(Smap, '__nt_names', nil),
            al_put(al_put(Smap, al_sym(("__nt_base:" ++ Nm)), al_vec([Tps, Base, Field])), '__nt_names', al_cons(Nm, Prev))
    end.

%% Rejects non-symbols, booleans, keywords, `!`-prefixed names, reader forms, and internal prefixes.
% local
% -spec xae_t21a_valid_sym_p(any()) -> boolean().
xae_t21a_valid_sym_p(S) ->
    case (al_null(is_atom(S)) orelse (S =:= nil orelse S =:= []) orelse (S =:= true)) of
        true -> nil;
        false ->
            Low = string:lowercase(al_str(S)),
            N = al_len(Low),
            case (N =:= 0) of
                true -> nil;
                false -> case ((Low =:= "nil") orelse (Low =:= "t")) of
                    true -> nil;
                    false -> case ((al_at(Low, 0) =:= 58) orelse (al_at(Low, 0) =:= 33)) of
                        true -> nil;
                        false -> case ((Low =:= "&rest") orelse
                            (Low =:= "quote") orelse
                            (Low =:= "quasiquote") orelse
                            (Low =:= "unquote") orelse
                            (Low =:= "unquote-splicing")) of
                            true -> nil;
                            false -> case (al_truthy(xae_str_pfx_p(Low, "__xa_")) orelse
                                al_truthy(xae_str_pfx_p(Low, "__xam_")) orelse
                                al_truthy(xae_str_pfx_p(Low, "xa-std-"))) of
                                true -> nil;
                                false -> true
                            end
                        end
                    end
                end
            end
    end.

%% Restricts `xae-t21a-valid-sym-p` to unqualified local binder names (no `/`).
% local
% -spec xae_t21a_valid_binder_p(any()) -> boolean().
xae_t21a_valid_binder_p(S) ->
    case al_truthy(xae_t21a_valid_sym_p(S)) of
        true ->
            (string_find(al_str(S), "/", 0) < 0);
        false -> nil
    end.

%% Legal user type or type-parameter identifier: excludes builtins, `_`, and declaration keywords.
% local
% -spec xae_t21a_valid_type_ident_p(any()) -> boolean().
xae_t21a_valid_type_ident_p(S) ->
    case al_truthy(xae_t21a_valid_binder_p(S)) of
        true ->
            begin
                Low = string:lowercase(al_str(S)),
                ((string_find(Low, "|", 0) >= 0) orelse
                    (string_find(
                        "|any|t|nil|_|?|or|tuple|future|i64|int|num|number|fixnum|f64|float|bool|boolean|str|string|sym|symbol|slice|strbuf|f64-vec|i64-vec|f32-vec|i32-vec|u8-vec|vec|vector|pvec|map|pid|pair|list|fn|function|values|struct|defstruct|data|type|newtype|trait|impl|record|dyn|pack-dyn|module|import|export|",
                        ("|" ++ Low ++ "|"),
                        0
                    ) < 0))
            end;
        false -> nil
    end.

%% Legal `!e` effect parameter in a newtype header (excludes capabilities, `!pure`, `!unique`, and FBIP bases).
% local
% -spec xae_t21a_valid_eff_param_p(any()) -> boolean().
xae_t21a_valid_eff_param_p(S) ->
    case is_atom(S) of
        true ->
            case (not (S =:= nil orelse S =:= [])) of
                true ->
                    case (not (S =:= true)) of
                        true ->
                            begin
                                Low = string:lowercase(al_str(S)),
                                N = al_len(Low),
                                case (N > 1) of
                                    true ->
                                        case (al_at(Low, 0) =:= 33) of
                                            true ->
                                                case (string_find(Low, "/", 0) < 0) of
                                                    true ->
                                                        begin
                                                            Tail = al_sub(Low, 1, N),
                                                            case (not (Tail =:= "pure")) of
                                                                true ->
                                                                    case (not (Tail =:= "unique")) of
                                                                        true ->
                                                                            case (not al_truthy(xae_cap_name_valid_p(Tail))) of
                                                                                true ->
                                                                                    case (not al_truthy(xae_type_fbip_base_p(Tail))) of
                                                                                        true ->
                                                                                            case (not (Tail =:= "record")) of
                                                                                                true ->
                                                                                                    case (not (Tail =:= "strbuf")) of
                                                                                                        true ->
                                                                                                            xae_t21a_valid_binder_p(al_sym(Tail));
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
                                                            end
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
    end.

%% Legal base-type symbol: plain or qualified non-reserved symbols, or `!`-prefixed valid symbols (rejecting `!nil`, `!123`).
% local
% -spec xae_t21a_valid_type_sym_p(any()) -> boolean().
xae_t21a_valid_type_sym_p(S) ->
    case is_atom(S) of
        true ->
            case (not (S =:= nil orelse S =:= [])) of
                true ->
                    case (not (S =:= true)) of
                        true ->
                            begin
                                Low = string:lowercase(al_str(S)),
                                N = al_len(Low),
                                case (N > 0) of
                                    true ->
                                        case (not (Low =:= "_")) of
                                            true ->
                                                case (not (al_at(Low, 0) =:= 47)) of
                                                    true ->
                                                        case (not (al_at(Low, al_wrap((N - 1))) =:= 47)) of
                                                            true ->
                                                                case (al_at(Low, 0) =:= 33) of
                                                                    true ->
                                                                        case (N > 1) of
                                                                            true ->
                                                                                begin
                                                                                    Base = al_sub(Low, 1, N),
                                                                                    P = al_try_parse_lisp(Base),
                                                                                    case (not (Base =:= "_")) of
                                                                                        true ->
                                                                                            case (not (al_at(Base, 0) =:= 47)) of
                                                                                                true ->
                                                                                                    case (al_at(P, 0) =:= ok) of
                                                                                                        true ->
                                                                                                            case (al_at(P, 1) =:= [al_sym(Base)]) of
                                                                                                                true ->
                                                                                                                    xae_t21a_valid_sym_p(al_sym(Base));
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
                                                                    false -> xae_t21a_valid_sym_p(S)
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
    end.

%% Validates newtype header parameters and rejects duplicates (case-insensitively, including the type name).
% local
xae_t21a_check_tparams(Ps, Seen, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Tp = al_car(Ps),
            Ok = case xae_t21a_valid_type_ident_p(Tp) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_t21a_valid_eff_param_p(Tp)
            end,
            Low = case al_truthy(Ok) of
                true -> string:lowercase(al_str(Tp));
                false -> xae_raise(("newtype: invalid type parameter " ++ xae_format_sexp(Tp)))
            end,
            case maps:is_key(Low, Seen) of
                true -> xae_raise(("newtype: duplicate type parameter " ++ xae_format_sexp(Tp)));
                false -> xae_t21a_check_tparams(al_cdr(Ps), al_put(Seen, Low, true), al_cons(Low, Acc))
            end
    end.

%% Validates a newtype header (`Name` or `(Name tp1 ...)`), returning the list of lowercased parameter names.
% local
xae_t21a_check_hdr(Hdr) ->
    case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= []))) of
        true -> case al_truthy(xae_t21a_valid_type_ident_p(Hdr)) of
            true -> nil;
            false -> xae_raise(("newtype: invalid type name " ++ xae_format_sexp(Hdr)))
        end;
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
            al_truthy(xae_proper_list_p(Hdr)) andalso
            al_truthy(xae_t21a_valid_type_ident_p(al_car(Hdr)))) of
            true -> case al_pairp(al_cdr(Hdr)) of
                true -> xae_t21a_check_tparams(al_cdr(Hdr), al_put(#{}, string:lowercase(al_str(al_car(Hdr))), true), nil);
                false -> xae_raise(("newtype: generic type header expects at least 1 type parameter " ++ xae_format_sexp(Hdr)))
            end;
            false -> xae_raise(("newtype: invalid type header " ++ xae_format_sexp(Hdr)))
        end
    end.

%% Raises message 17 if any symbol inside a vector length expression names a header type parameter in `tpset`.
% local
% -spec xae_t21a_chk_len_expr(any(), any()) -> boolean().
xae_t21a_chk_len_expr(E, Tpset) ->
    case (is_atom(E) andalso (not (E =:= nil orelse E =:= []))) of
        true -> Low = string:lowercase(al_str(E)),
        case maps:is_key(Low, Tpset) of
            true -> xae_raise(("newtype: length parameter " ++ Low ++ " is not supported in a newtype header"));
            false -> true
        end;
        false -> case (is_list(E) andalso E =/= []) of
            true -> xae_t21a_chk_len_expr(al_car(E), Tpset),
            xae_t21a_chk_len_expr(al_cdr(E), Tpset);
            false -> true
        end
    end.

%% Recursively scans a newtype base type for any header type parameter used as a vector length index (message 17).
% local
% -spec xae_t21a_chk_no_len_param(any(), any()) -> boolean().
xae_t21a_chk_no_len_param(Ty, Tpset) ->
    case (not ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xae_proper_list_p(Ty)) andalso
        is_atom(al_car(Ty)) andalso
        (not al_null(al_car(Ty))))) of
        true -> true;
        false ->
            Hs = xae_unbang_type_str(al_car(Ty)),
            Args = al_cdr(Ty),
            N = xae_proper_list_len_loop(Args, 0),
            case (((Hs =:= "vec") orelse (Hs =:= "vector")) andalso (N =:= 2)) of
                true -> xae_t21a_chk_no_len_param(al_car(Args), Tpset),
                xae_t21a_chk_len_expr(al_car(al_cdr(Args)), Tpset);
                false -> case (al_truthy(xae_typed_vec_head_p(Hs)) andalso (N =:= 1)) of
                    true -> xae_t21a_chk_len_expr(al_car(Args), Tpset);
                    false -> xae_t21a_chk_no_len_list(Args, Tpset)
                end
            end
    end.

%% Helper walking child type expressions for `xae-t21a-chk-no-len-param`.
% local
% -spec xae_t21a_chk_no_len_list(any(), any()) -> boolean().
xae_t21a_chk_no_len_list(Xs, Tpset) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> true;
        false ->
            xae_t21a_chk_no_len_param(al_car(Xs), Tpset),
            xae_t21a_chk_no_len_list(al_cdr(Xs), Tpset)
    end.

%% Validates a `(newtype Hdr Base [field])` form (messages 1-8 and 17) and emits `(struct Hdr (field (<tag> Base)))`.
% local
xae_t21a_desugar_one(F) ->
    case ((not al_truthy(xae_proper_list_p(F))) orelse
        (not al_pairp(al_cdr(F))) orelse
        (not al_pairp(al_cdr(al_cdr(F))))) of
        true -> xae_raise("newtype: expected (newtype Name BaseType [field-name])");
        false ->
            Hdr = al_car(al_cdr(F)),
            Base = al_nth(2, F),
            Rest = al_cdr(al_cdr(al_cdr(F))),
            Tps = xae_t21a_check_hdr(Hdr),
            _Bt = case (al_truthy(xae_t21a_valid_type_sym_p(Base)) orelse
                ((is_list(Base) andalso Base =/= []) andalso
                    al_truthy(xae_proper_list_p(Base)) andalso
                    al_truthy(xae_t21a_valid_type_sym_p(al_car(Base))) andalso
                    al_pairp(al_cdr(Base)))) of
                true -> true;
                false -> xae_raise(("newtype: invalid base type " ++ xae_format_sexp(Base)))
            end,
            Field = case (Rest =:= nil orelse Rest =:= []) of
                true -> val;
                false -> case ((is_list(Rest) andalso Rest =/= []) andalso al_null(al_cdr(Rest))) of
                    true -> Fn = al_car(Rest),
                    case (al_truthy(xae_t21a_valid_binder_p(Fn)) andalso
                        (not (al_str(Fn) =:= "_")) andalso
                        (not (string:lowercase(al_str(Fn)) =:= "p"))) of
                        true -> Fn;
                        false -> xae_raise(("newtype: invalid field name " ++ xae_format_sexp(Fn)))
                    end;
                    false -> xae_raise("newtype: expected (newtype Name BaseType [field-name])")
                end
            end,
            _Nl = case (Tps =:= nil orelse Tps =:= []) of
                true -> true;
                false -> xae_t21a_chk_no_len_param(Base, xae_tparam_set(Tps, #{}))
            end,
            [struct, Hdr, [Field, [fun xae_t21a_ntbase_tag/0, Base]]]
    end.

%% True when `hd` names `newtype`, `macros/newtype`, or `<alias>/newtype` for an active `macros` alias in `maliases`.
% local
% -spec xae_t21a_newtype_head_p(any(), any()) -> boolean().
xae_t21a_newtype_head_p(Hd, Maliases) ->
    case is_atom(Hd) of
        true ->
            case (not (Hd =:= nil orelse Hd =:= [])) of
                true ->
                    begin
                        S = string:lowercase(al_str(Hd)),
                        ((S =:= "newtype") orelse
                            ((al_len(S) > 8) andalso
                                (al_sub(S, al_wrap((al_len(S) - 8)), al_len(S)) =:= "/newtype") andalso
                                maps:is_key(al_sub(S, 0, al_wrap((al_len(S) - 8))), Maliases)))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when `forms` defines an explicit `(module macros ...)` declaration.
% local
% -spec xae_t21a_has_macros_mod_p(any()) -> boolean().
xae_t21a_has_macros_mod_p(Forms) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (not al_null(al_car(F))) andalso
                (string:lowercase(al_str(al_car(F))) =:= "module") andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F))) andalso
                (not al_null(al_car(al_cdr(F)))) andalso
                (string:lowercase(al_str(al_car(al_cdr(F)))) =:= "macros")) of
                true -> true;
                false -> xae_t21a_has_macros_mod_p(al_cdr(Forms))
            end
    end.

%% Extract the `:as` alias from an `(import macros ...)` form, returning `(is-macros-import . alias-or-nil)`.
% local
xae_t21a_parse_macros_import(F) ->
    case ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        (not al_null(al_car(F))) andalso
        (string:lowercase(al_str(al_car(F))) =:= "import") andalso
        al_pairp(al_cdr(F)) andalso
        is_atom(al_car(al_cdr(F))) andalso
        (not al_null(al_car(al_cdr(F)))) andalso
        (string:lowercase(al_str(al_car(al_cdr(F)))) =:= "macros") andalso
        al_truthy(xae_proper_list_p(F))) of
        true -> al_cons(true, xae_t21a_find_as_alias(al_cdr(al_cdr(F))));
        false -> [nil]
    end.

%% Scan import option list for `:as <sym>` and return the lowercased alias string or nil.
% local
xae_t21a_find_as_alias(Opts) ->
    case (not (is_list(Opts) andalso Opts =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(Opts)) andalso
            (not al_null(al_car(Opts))) andalso
            (string:lowercase(al_str(al_car(Opts))) =:= ":as") andalso
            al_pairp(al_cdr(Opts)) andalso
            is_atom(al_car(al_cdr(Opts))) andalso
            (not al_null(al_car(al_cdr(Opts))))) of
            true -> string:lowercase(al_str(al_car(al_cdr(Opts))));
            false -> xae_t21a_find_as_alias(al_cdr(Opts))
        end
    end.

%% Walk `let`/`let*`/`par-let` binding initializers (skipping binding pair heads like `(newtype 5)`) for `xae-t21a-chk-nested`.
% local
% -spec xae_t21a_chk_nested_bnds(any(), any()) -> boolean().
xae_t21a_chk_nested_bnds(Bnds, Maliases) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> true;
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> xae_t21a_chk_nested_list(al_cdr(B), Maliases);
                false -> true
            end,
            xae_t21a_chk_nested_bnds(al_cdr(Bnds), Maliases)
    end.

%% Reject any nested `(newtype Name Base ...)` declaration (2+ args) in expression position (message 9),
%% while allowing binders, parameters, and 1-arg forms named `newtype`.
% local
% -spec xae_t21a_chk_nested(any(), any()) -> boolean().
xae_t21a_chk_nested(E, Maliases) ->
    case (not (is_list(E) andalso E =/= [])) of
        true -> true;
        false ->
            Hd = al_car(E),
            case (is_atom(Hd) andalso (not (Hd =:= nil orelse Hd =:= []))) of
                true -> Hn = string:lowercase(al_str(Hd)),
                case ((Hn =:= "quote") orelse
                    (Hn =:= "quasiquote") orelse
                    (Hn =:= "__xa_vec_lit") orelse
                    (Hn =:= "defmacro") orelse
                    (Hn =:= "struct") orelse
                    (Hn =:= "defstruct") orelse
                    (Hn =:= "data") orelse
                    (Hn =:= "type")) of
                    true -> true;
                    false -> case (((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) andalso
                        al_pairp(al_cdr(E)) andalso
                        al_pairp(al_cdr(al_cdr(E)))) of
                        true -> xae_t21a_chk_nested_list(al_cdr(al_cdr(al_cdr(E))), Maliases);
                        false -> case ((Hn =:= "lambda") andalso al_pairp(al_cdr(E))) of
                            true -> xae_t21a_chk_nested_list(al_cdr(al_cdr(E)), Maliases);
                            false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso al_pairp(al_cdr(E))) of
                                true -> xae_t21a_chk_nested_bnds(al_car(al_cdr(E)), Maliases),
                                xae_t21a_chk_nested_list(al_cdr(al_cdr(E)), Maliases);
                                false -> case (al_truthy(xae_t21a_newtype_head_p(Hd, Maliases)) andalso
                                    al_pairp(al_cdr(E)) andalso
                                    al_pairp(al_cdr(al_cdr(E)))) of
                                    true -> xae_raise("newtype: a newtype declaration is only allowed at top level or directly inside a module");
                                    false -> xae_t21a_chk_nested_list(al_cdr(E), Maliases)
                                end
                            end
                        end
                    end
                end;
                false -> xae_t21a_chk_nested(Hd, Maliases),
                xae_t21a_chk_nested_list(al_cdr(E), Maliases)
            end
    end.

%% Walk a list of sub-expressions for `xae-t21a-chk-nested`.
% local
% -spec xae_t21a_chk_nested_list(any(), any()) -> boolean().
xae_t21a_chk_nested_list(Xs, Maliases) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> true;
        false ->
            xae_t21a_chk_nested(al_car(Xs), Maliases),
            xae_t21a_chk_nested_list(al_cdr(Xs), Maliases)
    end.

%% Desugar one scope's forms (top level or module body), returning `(values out-forms found-newtype-p)`.
% local
% -spec xae_t21a_desugar_scope(any(), any(), boolean(), boolean(), any(), boolean()) -> any().
xae_t21a_desugar_scope(Forms, Maliases, HasMm, InMod, Acc, Found) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> {values, lists:reverse(Acc), Found};
        false ->
            F = al_car(Forms),
            case (not (is_list(F) andalso F =/= [])) of
                true -> xae_t21a_desugar_scope(al_cdr(Forms), Maliases, HasMm, InMod, al_cons(F, Acc), Found);
                false -> case al_truthy(xae_t21a_newtype_head_p(al_car(F), Maliases)) of
                    true -> xae_t21a_desugar_scope(
                        al_cdr(Forms),
                        Maliases,
                        HasMm,
                        InMod,
                        al_cons(xae_t21a_desugar_one(F), Acc),
                        true
                    );
                    false -> case ((not al_truthy(InMod)) andalso
                        is_atom(al_car(F)) andalso
                        (not al_null(al_car(F))) andalso
                        (string:lowercase(al_str(al_car(F))) =:= "module") andalso
                        al_pairp(al_cdr(F)) andalso
                        al_truthy(xae_proper_list_p(F))) of
                        true -> {values, Mbody, Mfound} = xae_t21a_desugar_scope(al_cdr(al_cdr(F)), al_put(#{}, "macros", true), HasMm, true, nil, nil),
                        Mbody2 = case (al_truthy(Mfound) andalso (not al_truthy(HasMm))) of
                            true -> xae_t21a_strip_macros_imports(Mbody, nil);
                            false -> Mbody
                        end,
                        xae_t21a_desugar_scope(
                            al_cdr(Forms),
                            Maliases,
                            HasMm,
                            InMod,
                            al_cons([al_car(F) | al_cons(al_car(al_cdr(F)), Mbody2)], Acc),
                            case Found of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Mfound end
                        );
                        false -> Mi = xae_t21a_parse_macros_import(F),
                        case al_truthy(al_car(Mi)) of
                            true ->
                                Ma2 = case al_null(al_cdr(Mi)) of
                                    true -> Maliases;
                                    false -> al_put(Maliases, al_cdr(Mi), true)
                                end,
                                xae_t21a_desugar_scope(al_cdr(Forms), Ma2, HasMm, InMod, al_cons(F, Acc), Found);
                            false ->
                                xae_t21a_chk_nested(F, Maliases),
                                xae_t21a_desugar_scope(al_cdr(Forms), Maliases, HasMm, InMod, al_cons(F, Acc), Found)
                        end
                    end
                end
            end
    end.

%% Drop synthetic `(import macros ...)` directives when no `(module macros ...)` is defined and newtype was used.
% local
xae_t21a_strip_macros_imports(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Mi = xae_t21a_parse_macros_import(al_car(Forms)),
            xae_t21a_strip_macros_imports(
                al_cdr(Forms),
                case al_truthy(al_car(Mi)) of
                    true -> Acc;
                    false -> al_cons(al_car(Forms), Acc)
                end
            )
    end.

%% Entry point called by `xae-eval-program` to desugar compiler-native `newtype` declarations across top level and modules.
xae_t21a_desugar_forms(Forms) ->
    HasMm = xae_t21a_has_macros_mod_p(Forms),
    {values, Out, Found} = xae_t21a_desugar_scope(Forms, al_put(#{}, "macros", true), HasMm, nil, nil, nil),
    case (al_truthy(Found) andalso (not al_truthy(HasMm))) of
        true -> xae_t21a_strip_macros_imports(Out, nil);
        false -> Out
    end.

%% Extract the base target newtype name of `ty` (unwrapping refinements, `!`, and type aliases), or nil if non-newtype.
% local
% -spec xae_t21a_base_target(any(), any(), any(), integer()) -> any().
xae_t21a_base_target(Ty, Tpset, Smap, Depth) ->
    case (Depth > 32) of
        true -> nil;
        false -> case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
            true -> S = xae_unbang_type_str(Ty),
            case maps:is_key(S, Tpset) of
                true -> nil;
                false -> case maps:is_key(al_sym(("__nt_base:" ++ S)), Smap) of
                    true -> S;
                    false -> case (not al_null(xae_lookup_alias(S, Smap))) of
                        true -> Ar = xae_lookup_alias(S, Smap),
                        case al_null(al_at(Ar, 0)) of
                            true -> xae_t21a_base_target(al_at(Ar, 1), #{}, Smap, al_wrap((Depth + 1)));
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end;
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty)) andalso (not al_null(al_car(Ty)))) of
                true -> Hs = xae_unbang_type_str(al_car(Ty)),
                case maps:is_key(al_sym(("__nt_base:" ++ Hs)), Smap) of
                    true -> Hs;
                    false -> case al_truthy(xae_t12_refine_p(Ty, Smap, Tpset)) of
                        true -> xae_t21a_base_target(al_car(Ty), Tpset, Smap, al_wrap((Depth + 1)));
                        false -> case (not al_null(xae_lookup_alias(Hs, Smap))) of
                            true -> Ar_1 = xae_lookup_alias(Hs, Smap),
                            xae_t21a_base_target(
                                al_at(Ar_1, 1),
                                xae_tparam_set(al_at(Ar_1, 0), #{}),
                                Smap,
                                al_wrap((Depth + 1))
                            );
                            false -> nil
                        end
                    end
                end;
                false -> nil
            end
        end
    end.

%% Slice an ordered cycle path starting at `target`, returning `("a" "b" ... "a")`.
% local
% -spec xae_t21a_cycle_slice(xae_str_list(), string()) -> xae_str_list().
xae_t21a_cycle_slice(Path, Target) ->
    case (not (is_list(Path) andalso Path =/= [])) of
        true -> [Target];
        false -> case (al_car(Path) =:= Target) of
            true -> (Path ++ [Target]);
            false -> xae_t21a_cycle_slice(al_cdr(Path), Target)
        end
    end.

%% True when `target` already appears in `path`.
% local
% -spec xae_t21a_in_path_p(xae_str_list(), string()) -> boolean().
xae_t21a_in_path_p(Path, Target) ->
    case (is_list(Path) andalso Path =/= []) of
        true ->
            case (al_car(Path) =:= Target) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_t21a_in_path_p(al_cdr(Path), Target)
            end;
        false -> nil
    end.

%% Follow newtype base links from `nm`, raising message 16 on any cycle.
% local
% -spec xae_t21a_check_one_cycle(string(), xae_str_list(), any()) -> boolean().
xae_t21a_check_one_cycle(Nm, Path, Smap) ->
    Rec = maps:get(al_sym(("__nt_base:" ++ Nm)), Smap, nil),
    case (Rec =:= nil orelse Rec =:= []) of
        true -> true;
        false ->
            Tpset = xae_tparam_set(al_at(Rec, 0), #{}),
            Nxt = xae_t21a_base_target(al_at(Rec, 1), Tpset, Smap, 0),
            case (Nxt =:= nil orelse Nxt =:= []) of
                true -> true;
                false -> case al_truthy(xae_t21a_in_path_p(Path, Nxt)) of
                    true -> xae_raise(("newtype: cyclic newtype definition " ++ string_join(xae_t21a_cycle_slice(Path, Nxt), " -> ")));
                    false -> xae_t21a_check_one_cycle(Nxt, (Path ++ [Nxt]), Smap)
                end
            end
    end.

%% True when a newtype's raw base (or chain target) is `!`-prefixed (affine newtype), following newtype chains with the
%% type aliases of each base expanded as the compiler expands them before it collects newtype bases.
% local
% -spec xae_t21a_base_affine_p(any(), any(), any(), integer()) -> boolean().
xae_t21a_base_affine_p(Ty, Tpset, Smap, Depth) ->
    case (Depth > 32) of
        true -> nil;
        false ->
            Ex = xae_t21a_unwrap_nt(xae_t21a_ta_exp(Ty, Tpset, #{}, nil, Smap, 0), Tpset, Smap),
            Hd = case (is_atom(Ex) andalso (not (Ex =:= nil orelse Ex =:= []))) of
                true -> Ex;
                false -> case ((is_list(Ex) andalso Ex =/= []) andalso is_atom(al_car(Ex)) andalso (not al_null(al_car(Ex)))) of
                    true -> al_car(Ex);
                    false -> nil
                end
            end,
            S = case (Hd =:= nil orelse Hd =:= []) of
                true -> "";
                false -> string:lowercase(al_str(Hd))
            end,
            case (Hd =:= nil orelse Hd =:= []) of
                true -> nil;
                false -> case al_truthy(xae_sym_bang_p(Hd)) of
                    true -> true;
                    false -> case (is_atom(Ex) andalso maps:is_key(S, Tpset)) of
                        true -> nil;
                        false -> case maps:is_key(al_sym(("__nt_base:" ++ S)), Smap) of
                            true -> Rec = maps:get(al_sym(("__nt_base:" ++ S)), Smap, nil),
                            xae_t21a_base_affine_p(
                                al_at(Rec, 1),
                                xae_tparam_set(al_at(Rec, 0), #{}),
                                Smap,
                                al_wrap((Depth + 1))
                            );
                            false -> nil
                        end
                    end
                end
            end
    end.

%% The nominal `N` for a `(struct N)` the alias expansion wrote for newtype `N`, unless the header parameters `tpset`
%% shadow `N`, as the compiler's `xa-ta-unwrap-nt` gives it back at every use site; any other type is unchanged.
% local
xae_t21a_unwrap_nt(Ty, Tpset, Smap) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        is_atom(al_car(Ty)) andalso
        (string:lowercase(al_str(al_car(Ty))) =:= "struct") andalso
        al_pairp(al_cdr(Ty)) andalso
        al_null(al_cdr(al_cdr(Ty))) andalso
        is_atom(al_car(al_cdr(Ty))) andalso
        (not al_null(al_car(al_cdr(Ty))))) of
        true ->
            S = string:lowercase(al_str(al_car(al_cdr(Ty)))),
            case (maps:is_key(al_sym(("__nt_base:" ++ S)), Smap) andalso (not maps:is_key(S, Tpset))) of
                true -> al_car(al_cdr(Ty));
                false -> Ty
            end;
        false -> Ty
    end.

%% Type `ty` with its aliases expanded like the compiler's `xa-ta-exp-eval`: an alias becomes its target with the
%% (already expanded) arguments substituted (`sub`), the header parameters `tpset` shadow aliases, and inside an alias
%% body (`inbody`) a bare name of a 0-arity struct, ADT or newtype becomes the capture-free `(struct Name)`, which
%% `xae-t21a-unwrap-nt` turns back into a newtype, so an alias that names a newtype stands for that newtype.
% local
% -spec xae_t21a_ta_exp(any(), any(), any(), boolean(), any(), integer()) -> any().
xae_t21a_ta_exp(Ty, Tpset, Sub, Inbody, Smap, Depth) ->
    case (Depth > 32) of
        true -> Ty;
        false -> case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
            true -> S = string:lowercase(al_str(Ty)),
            Ar = case (maps:is_key(S, Sub) orelse maps:is_key(S, Tpset)) of
                true -> nil;
                false -> xae_lookup_alias(S, Smap)
            end,
            case maps:is_key(S, Sub) of
                true -> maps:get(S, Sub, nil);
                false -> case maps:is_key(S, Tpset) of
                    true -> Ty;
                    false -> case ((not (Ar =:= nil orelse Ar =:= [])) andalso al_null(al_at(Ar, 0))) of
                        true -> xae_t21a_ta_exp(al_at(Ar, 1), #{}, #{}, true, Smap, al_wrap((Depth + 1)));
                        false -> case (al_truthy(Inbody) andalso
                            (Ar =:= nil orelse Ar =:= []) andalso
                            (xae_lookup_tdecl_arity(S, Smap) =:= 0)) of
                            true -> [struct, Ty];
                            false -> Ty
                        end
                    end
                end
            end;
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                al_truthy(xae_proper_list_p(Ty)) andalso
                is_atom(al_car(Ty)) andalso
                (not al_null(al_car(Ty)))) of
                true -> Hs = string:lowercase(al_str(al_car(Ty))),
                case ((Hs =:= "struct") orelse (Hs =:= "quote")) of
                    true -> Ty;
                    false ->
                        Ar_1 = xae_lookup_alias(Hs, Smap),
                        Args = xae_t21a_ta_exp_list(al_cdr(Ty), Tpset, Sub, Inbody, Smap, Depth, nil),
                        case ((not (Ar_1 =:= nil orelse Ar_1 =:= [])) andalso
                            (xae_proper_list_len_loop(al_at(Ar_1, 0), 0) =:= xae_proper_list_len_loop(Args, 0))) of
                            true ->
                                xae_t21a_ta_exp(
                                    al_at(Ar_1, 1),
                                    #{},
                                    xae_t15r_zip_map(al_at(Ar_1, 0), Args, #{}),
                                    true,
                                    Smap,
                                    al_wrap((Depth + 1))
                                );
                            false -> al_cons(al_car(Ty), Args)
                        end
                end;
                false -> Ty
            end
        end
    end.

%% Each element of type list `ts` expanded by `xae-t21a-ta-exp`, in order.
% local
% -spec xae_t21a_ta_exp_list(any(), any(), any(), boolean(), any(), integer(), any()) -> any().
xae_t21a_ta_exp_list(Ts, Tpset, Sub, Inbody, Smap, Depth, Acc) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_t21a_ta_exp_list(
                al_cdr(Ts),
                Tpset,
                Sub,
                Inbody,
                Smap,
                Depth,
                al_cons(xae_t21a_ta_exp(al_car(Ts), Tpset, Sub, Inbody, Smap, al_wrap((Depth + 1))), Acc)
            )
    end.

%% Compute and memoize the erased runtime descriptor `__nt_erased:<nm>` for one newtype (after cycle checks).
% local
% -spec xae_t21a_erase_one(string(), any()) -> any().
xae_t21a_erase_one(Nm, Smap) ->
    Ek = al_sym(("__nt_erased:" ++ Nm)),
    case maps:is_key(Ek, Smap) of
        true -> Smap;
        false ->
            Rec = maps:get(al_sym(("__nt_base:" ++ Nm)), Smap, nil),
            case (Rec =:= nil orelse Rec =:= []) of
                true -> Smap;
                false ->
                    Tpset = xae_tparam_set(al_at(Rec, 0), #{}),
                    Base = al_at(Rec, 1),
                    Nxt = xae_t21a_base_target(Base, Tpset, Smap, 0),
                    Sm1 = case (Nxt =:= nil orelse Nxt =:= []) of
                        true -> Smap;
                        false -> xae_t21a_erase_one(Nxt, Smap)
                    end,
                    Pt = xae_norm_type(Base, Tpset, Sm1),
                    Aff = xae_t21a_base_affine_p(Base, Tpset, Sm1, 0),
                    al_put(al_put(Sm1, Ek, Pt), al_sym(("__nt_affine:" ++ Nm)), Aff)
            end
    end.

%% Check all prescanned newtypes for cycles (message 16) and populate `__nt_erased:<n>` and `__nt_affine:<n>`.
xae_t21a_finalize_prescan(NtNames, Smap) ->
    case (NtNames =:= nil orelse NtNames =:= []) of
        true -> Smap;
        false ->
            _Chk = xae_t21a_check_cycles_all(NtNames, Smap),
            xae_t21a_erase_all(NtNames, Smap)
    end.

%% Helper running cycle detection over all prescanned newtype names.
% local
% -spec xae_t21a_check_cycles_all(any(), any()) -> boolean().
xae_t21a_check_cycles_all(Nms, Smap) ->
    case (not (is_list(Nms) andalso Nms =/= [])) of
        true -> true;
        false ->
            xae_t21a_check_one_cycle(al_car(Nms), [al_car(Nms)], Smap),
            xae_t21a_check_cycles_all(al_cdr(Nms), Smap)
    end.

%% Helper computing erased runtime descriptors for all prescanned newtype names.
% local
xae_t21a_erase_all(Nms, Smap) ->
    case (not (is_list(Nms) andalso Nms =/= [])) of
        true -> Smap;
        false -> xae_t21a_erase_all(al_cdr(Nms), xae_t21a_erase_one(al_car(Nms), Smap))
    end.

%% True when `x` is a `&`-prefixed borrow type symbol (`&Buf`, `&Ids`), excluding `&rest` and `&open`.
% -spec xae_t21a_sym_amp_p(any()) -> boolean().
xae_t21a_sym_amp_p(X) ->
    case is_atom(X) of
        true ->
            case (not (X =:= nil orelse X =:= [])) of
                true ->
                    begin
                        S = string:lowercase(al_str(X)),
                        ((al_len(S) > 1) andalso
                            (al_at(S, 0) =:= 38) andalso
                            (not (S =:= "&rest")) andalso
                            (not (S =:= "&open")))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when `hd` is a `!`- or `&`-prefixed symbol whose tail names a declared newtype in `smap`.
% -spec xae_t21a_qual_nt_head_p(any(), any()) -> boolean().
xae_t21a_qual_nt_head_p(Hd, Smap) ->
    case (al_truthy(xae_sym_bang_p(Hd)) orelse al_truthy(xae_t21a_sym_amp_p(Hd))) of
        true ->
            begin
                S = string:lowercase(al_str(Hd)),
                ((al_len(S) > 1) andalso maps:is_key(al_sym(("__nt_erased:" ++ al_sub(S, 1, al_len(S)))), Smap))
            end;
        false -> nil
    end.

%% Human-readable erased base name of declared newtype `nm` in `smap` for diagnostics 14 and 15.
% -spec xae_t21a_erased_name(string(), any()) -> string().
xae_t21a_erased_name(Nm, Smap) ->
    Pt = maps:get(al_sym(("__nt_erased:" ++ Nm)), Smap, nil),
    case (Pt =:= 1) of
        true -> "i64";
        false -> case (Pt =:= 0) of
            true -> "any";
            false -> case (is_list(Pt) andalso Pt =/= []) of
                true -> case al_truthy(xae_or_pt_p(Pt)) of
                    true -> "or";
                    false -> case al_truthy(xae_opt_pt_p(Pt)) of
                        true -> "?";
                        false -> al_str(al_car(Pt))
                    end
                end;
                false -> case is_list(Pt) of
                    true -> case al_truthy(xae_str_pfx_p(Pt, "opt:")) of
                        true -> ("(? " ++ al_sub(Pt, 4, al_len(Pt)) ++ ")");
                        false -> case al_truthy(xae_str_pfx_p(Pt, "tup:")) of
                            true -> "tuple";
                            false -> case al_truthy(xae_str_pfx_p(Pt, "sym:")) of
                                true -> ("'" ++ al_sub(Pt, 4, al_len(Pt)));
                                false -> Pt
                            end
                        end
                    end;
                    false -> "any"
                end
            end
        end
    end.

%% Raise diagnostic 14 (`!N`) or 15 (`&N`) when newtype `tail` does not erase to an FBIP container base.
% local
% -spec xae_t21a_raise_bad_qual(boolean(), string(), any()) -> any().
xae_t21a_raise_bad_qual(IsAmp, Tail, Smap) ->
    Bn = xae_t21a_erased_name(Tail, Smap),
    case al_truthy(IsAmp) of
        true -> xae_raise(("Type error: &" ++ Tail ++ " is not a borrow type: newtype " ++ Tail ++ " erases to " ++ Bn ++ ", which has no borrowed form"));
        false -> xae_raise(("Type error: !" ++ Tail ++ " is not a unique type: newtype " ++ Tail ++ " erases to " ++ Bn ++ ", which has no unique form"))
    end.

%% Validate a bare `!N` or `&N` newtype annotation, enforcing FBIP base eligibility, top-level placement, and 0-arity.
% -spec xae_t21a_validate_qual_sym(boolean(), string(), any(), any()) -> boolean().
xae_t21a_validate_qual_sym(IsAmp, Tail, Smap, Intarg) ->
    case ((not al_truthy(IsAmp)) andalso al_truthy(Intarg)) of
        true -> xae_raise("Type error: uniqueness annotation ! is only allowed at top level");
        false -> case (al_truthy(IsAmp) andalso al_truthy(Intarg)) of
            true -> xae_raise(("Type error: unknown type &" ++ Tail));
            false -> case (not al_truthy(xae_t21a_qual_nt_ok_p(IsAmp, Tail, Smap))) of
                true -> xae_t21a_raise_bad_qual(IsAmp, Tail, Smap);
                false -> Ar = xae_lookup_tdecl_arity(Tail, Smap),
                case ((not (Ar =:= nil orelse Ar =:= [])) andalso (Ar =:= 0)) of
                    true -> true;
                    false ->
                        xae_raise(
                            ("Type error: type " ++ Tail ++ " expects " ++ al_str(Ar) ++ case (Ar =:= 1) of
                                true -> " type argument, got 0";
                                false -> " type arguments, got 0"
                            end)
                        )
                end
            end
        end
    end.

%% Validate a parameterized `(!N a ...)` or `(&N a ...)` newtype annotation, enforcing FBIP base, arity, and args.
% -spec xae_t21a_validate_qual_app(boolean(), string(), any(), any(), any(), any(), any()) -> boolean().
xae_t21a_validate_qual_app(IsAmp, Tail, Args, Smap, Tpset, Effset, Intarg) ->
    case ((not al_truthy(IsAmp)) andalso al_truthy(Intarg)) of
        true -> xae_raise("Type error: uniqueness annotation ! is only allowed at top level");
        false -> case (al_truthy(IsAmp) andalso al_truthy(Intarg)) of
            true -> xae_raise(("Type error: unknown parameterized type &" ++ Tail));
            false -> case (not al_truthy(xae_t21a_qual_nt_ok_p(IsAmp, Tail, Smap))) of
                true -> xae_t21a_raise_bad_qual(IsAmp, Tail, Smap);
                false -> Ar = xae_lookup_tdecl_arity(Tail, Smap),
                N = xae_proper_list_len_loop(Args, 0),
                case ((Ar =:= nil orelse Ar =:= []) orelse (not (N =:= Ar))) of
                    true ->
                        xae_raise(
                            ("Type error: type " ++ Tail ++ " expects " ++ al_str(Ar) ++ case (Ar =:= 1) of
                                true -> " type argument, got ";
                                false -> " type arguments, got "
                            end ++ al_str(N))
                        );
                    false ->
                        xae_validate_targ_list_pos(
                            Args,
                            xae_lookup_tdecl_params(Tail, Smap),
                            nil,
                            Tail,
                            Smap,
                            Tpset,
                            Effset
                        )
                end
            end
        end
    end.

%% Rewrite a `!`- or `&`-prefixed type symbol inside a module, qualifying non-builtin user newtype names.
xae_t21a_mod_rw_qual_sym(Texpr, Tpset, Env) ->
    S = al_str(Texpr),
    Low = string:lowercase(S),
    N = al_len(S),
    case ((N =< 1) orelse maps:is_key(Low, Tpset)) of
        true -> Texpr;
        false ->
            Pfx = al_sub(S, 0, 1),
            Tail = al_sub(S, 1, N),
            Tlow = al_sub(Low, 1, N),
            case (al_truthy(xae_type_fbip_base_p(Tlow)) orelse
                (Tlow =:= "record") orelse
                (Tlow =:= "strbuf") orelse
                (Tlow =:= "rest") orelse
                (Tlow =:= "open") orelse
                (Tlow =:= "pure") orelse
                al_truthy(xae_cap_name_valid_p(Tlow))) of
                true -> Texpr;
                false ->
                    Rw = xae_mod_rw_sym(al_sym(Tail), Tpset, true, Env),
                    case (string:lowercase(al_str(Rw)) =:= Tlow) of
                        true -> Texpr;
                        false -> al_sym((Pfx ++ al_str(Rw)))
                    end
            end
    end.

%% Extract a let/let* typed binding variable while permitting `!N` / `(!N ...)` newtypes validated by `smap`.
xae_t21a_extract_bind_lhs(Lhs, Smap) ->
    case is_atom(Lhs) of
        true -> Lhs;
        false -> case ((is_list(Lhs) andalso Lhs =/= []) andalso
            is_atom(al_car(Lhs)) andalso
            al_pairp(al_cdr(Lhs)) andalso
            al_null(al_cdr(al_cdr(Lhs)))) of
            true -> Ty = al_car(al_cdr(Lhs)),
            case ((is_atom(Ty) andalso al_truthy(xae_t21a_qual_nt_head_p(Ty, Smap))) orelse
                ((is_list(Ty) andalso Ty =/= []) andalso
                    is_atom(al_car(Ty)) andalso
                    al_truthy(xae_t21a_qual_nt_head_p(al_car(Ty), Smap)))) of
                true -> al_car(Lhs);
                false -> xae_extract_bind_lhs(Lhs)
            end;
            false -> nil
        end
    end.

%% True when `s` (without leading `!`) names a declared newtype whose erased base is an FBIP container type.
% -spec xae_t21a_bang_nt_ok_p(string(), any()) -> boolean().
xae_t21a_bang_nt_ok_p(S, Smap) ->
    case (not maps:is_key(al_sym(("__nt_erased:" ++ S)), Smap)) of
        true -> nil;
        false ->
            Pt = maps:get(al_sym(("__nt_erased:" ++ S)), Smap, nil),
            case is_list(Pt) of
                true ->
                    case xae_type_fbip_base_p(Pt) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (Pt =:= "strbuf") of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case xae_str_pfx_p(Pt, "rec:") of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            case xae_str_pfx_p(Pt, "vecn:") of
                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                _ ->
                                                    case xae_str_pfx_p(Pt, "i64vn:") of
                                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                        _ ->
                                                            case xae_str_pfx_p(Pt, "f64vn:") of
                                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                                _ ->
                                                                    case xae_str_pfx_p(Pt, "f32vn:") of
                                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                        _ ->
                                                                            case xae_str_pfx_p(Pt, "i32vn:") of
                                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                                _ ->
                                                                                    xae_str_pfx_p(Pt, "u8vn:")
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
    end.

%% True when `!N` (an affine container base) or `&N` (any container base with a borrowed form, affine or plain)
%% is admissible for newtype `s`, matching the compiler's messages 14 and 15.
% -spec xae_t21a_qual_nt_ok_p(boolean(), string(), any()) -> boolean().
xae_t21a_qual_nt_ok_p(IsAmp, S, Smap) ->
    case al_truthy(xae_t21a_bang_nt_ok_p(S, Smap)) of
        true ->
            case IsAmp of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not al_null(al_map_get_or(Smap, al_sym(("__nt_affine:" ++ S)), nil)))
            end;
        false -> nil
    end.

%% True when lowercase name `low` is a declared newtype in `smap`.
% -spec xae_t21a_is_newtype_p(string(), any()) -> boolean().
xae_t21a_is_newtype_p(Low, Smap) ->
    maps:is_key(al_sym(("__nt_erased:" ++ Low)), Smap).

%% Evaluates a type-pattern runtime test `(: p N)` for declared newtype `low` using its erased base representation
%% (strict `bool` matching `xae-t18-leaf-test`, `t` when base erases to `any`, else `xae-type-ok-p`).
% -spec xae_t21a_type_pat_test(string(), any(), any()) -> boolean().
xae_t21a_type_pat_test(Low, Val, Smap) ->
    Pt = maps:get(al_sym(("__nt_erased:" ++ Low)), Smap, nil),
    case ((Pt =:= "bool") orelse (Pt =:= "opt:bool")) of
        true -> ((Val =:= true) orelse (Val =:= nil orelse Val =:= []));
        false -> xae_type_ok_p(Pt, Val, Smap)
    end.

%% Internal evaluator form `(__xae_b_nt_ok_p base-pt expr)` implementing `<n>-p` as the base representation test.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_t21a_eval_nt_ok_p(any(), any(), any(), integer()) -> any().
xae_t21a_eval_nt_ok_p(Args, Lenv, Genv, D) ->
    {values, V, Ng1} = xae_eval_nt_d(al_car(al_cdr(Args)), Lenv, Genv, D),
    {values, xae_type_ok_p(al_car(Args), V, xae_genv_structs(Ng1)), Ng1}.

%% Evaluates a desugared newtype carrier `(struct Hdr (field (<tag> Base)))`, binding erased guarded identity helpers.
xae_t21a_eval_newtype(Args, Genv) ->
    Hinfo = xae_parse_type_hdr(al_car(Args), "Struct error"),
    Nstr = al_at(Hinfo, 0),
    _Dchk = xae_chk_struct_redecl(Nstr, xae_genv_structs(Genv)),
    Ntparams = al_at(Hinfo, 1),
    Tparams = al_at(Hinfo, 2),
    Tpset = xae_tparam_set(Tparams, #{}),
    Sname = al_sym(Nstr),
    F0 = al_car(al_cdr(Args)),
    FieldSym = al_car(F0),
    Fstr = string:lowercase(al_str(FieldSym)),
    Base = al_car(al_cdr(al_car(al_cdr(F0)))),
    Smap = xae_genv_structs(Genv),
    Smap0 = xae_smap_add_all_tparams(
        al_put(al_put(al_put(Smap, al_sym(("__typ_decl:" ++ Nstr)), Ntparams), al_sym(("__typ_params:" ++ Nstr)), Tparams), al_sym(("__stype:" ++ Nstr)), true),
        Tparams
    ),
    RawFields = [[FieldSym, Base]],
    _Vbase = xae_strip_param_types(RawFields, "newtype", Smap0, Tpset),
    BasePt = case maps:is_key(al_sym(("__nt_erased:" ++ Nstr)), Smap0) of
        true -> maps:get(al_sym(("__nt_erased:" ++ Nstr)), Smap0, nil);
        false -> xae_norm_type(Base, Tpset, Smap0)
    end,
    IsAff = al_map_get_or(Smap0, al_sym(("__nt_affine:" ++ Nstr)), xae_t21a_base_affine_p(Base, Tpset, Smap0, 0)),
    Freqs = xae_t12_field_reqs(RawFields, [FieldSym], Smap0, Tpset),
    Fupds = xae_t12_field_upd_reqs(RawFields, Smap0, Tpset),
    Fens = xae_t12_preds_for(Base, Smap0, Tpset, result),
    Tsc = xae_t12_tscope(Tpset),
    Mp = xae_split_mod_prefix(Nstr),
    Mksym = al_sym((al_car(Mp) ++ "make-" ++ al_cdr(Mp))),
    Accsym = al_sym((Nstr ++ "-" ++ Fstr)),
    Updsym = al_sym((Nstr ++ "-with-" ++ Fstr)),
    Predsym = al_sym((Nstr ++ "-p")),
    _Rm = xae_chk_reserved_name(Mksym),
    _Ra = xae_chk_reserved_name(Accsym),
    _Ru = xae_chk_reserved_name(Updsym),
    _Rp = xae_chk_reserved_name(Predsym),
    G1 = xae_genv_with_structs(Genv, Smap0),
    G2 = xae_env_define_global(
        Mksym,
        xae_make_clo_t(
            [FieldSym],
            [FieldSym],
            Tsc,
            G1,
            al_str(Mksym),
            Freqs,
            nil,
            nil,
            xae_opt_pts([BasePt]),
            nil
        ),
        G1
    ),
    G3 = xae_env_define_global(
        Accsym,
        xae_make_clo_t(
            ['__xa_sv'],
            ['__xa_sv'],
            Tsc,
            G2,
            al_str(Accsym),
            nil,
            Fens,
            nil,
            xae_opt_pts([BasePt]),
            nil
        ),
        G2
    ),
    G4 = xae_env_define_global(
        Updsym,
        xae_make_clo_t(
            ['__xa_sv', '__xa_snv'],
            ['__xa_snv'],
            Tsc,
            G3,
            al_str(Updsym),
            case (is_list(Fupds) andalso Fupds =/= []) of
                true -> al_car(Fupds);
                false -> nil
            end,
            nil,
            nil,
            xae_opt_pts([BasePt, BasePt]),
            nil
        ),
        G3
    ),
    G5 = case al_truthy(IsAff) of
        true -> G4;
        false ->
            xae_env_define_global(
                Predsym,
                xae_make_clo([v], [['__xae_b_nt_ok_p', BasePt, v]], nil, G4, al_str(Predsym)),
                G4
            )
    end,
    {values, Sname, G5}.

%% Generated helper names of newtype `nm` in the finalized prescan `smap`: `make-<n>`, `<n>-p` (not for an affine
%% newtype), `<n>-<field>` and `<n>-with-<field>`, exactly the globals `xae-t21a-eval-newtype` binds.
% local
% -spec xae_t21a_helper_names(string(), any()) -> any().
xae_t21a_helper_names(Nm, Smap) ->
    Rec = maps:get(al_sym(("__nt_base:" ++ Nm)), Smap, nil),
    case (Rec =:= nil orelse Rec =:= []) of
        true -> nil;
        false ->
            Fstr = string:lowercase(al_str(al_at(Rec, 2))),
            Mp = xae_split_mod_prefix(Nm),
            Tl = [(Nm ++ "-" ++ Fstr), (Nm ++ "-with-" ++ Fstr)],
            al_cons((al_car(Mp) ++ "make-" ++ al_cdr(Mp)), case al_truthy(maps:get(al_sym(("__nt_affine:" ++ Nm)), Smap, nil)) of
    true -> Tl;
    false -> al_cons((Nm ++ "-p"), Tl)
end)
    end.

%% Raises the helper collision diagnostic the compiler raises for generated name `h` of newtype `nm`.
% local
% -spec xae_t21a_helper_clash(string(), string()) -> any().
xae_t21a_helper_clash(H, Nm) ->
    xae_raise(("newtype: helper " ++ H ++ " of newtype " ++ Nm ++ " collides with another definition of " ++ H ++ " in this unit")).

%% Adds helper names `hs` of newtype `nm` to map `hm` (`helper -> newtype`); a name another newtype or an earlier helper
%% of `nm` itself generates raises (`(newtype Make i64 make)` names its constructor and accessor `make-make`).
% local
% -spec xae_t21a_helper_put(any(), string(), any()) -> any().
xae_t21a_helper_put(Hs, Nm, Hm) ->
    case (not (is_list(Hs) andalso Hs =/= [])) of
        true -> Hm;
        false -> case maps:is_key(al_car(Hs), Hm) of
            true -> xae_t21a_helper_clash(al_car(Hs), Nm);
            false -> xae_t21a_helper_put(al_cdr(Hs), Nm, al_put(Hm, al_car(Hs), Nm))
        end
    end.

%% Helper map of the newtype names `nms` in declaration order; a repeated name (`seen`) is skipped, so a redeclared
%% newtype is the duplicate type evaluation reports.
% local
xae_t21a_helper_map(Nms, Smap, Hm, Seen) ->
    case (not (is_list(Nms) andalso Nms =/= [])) of
        true -> Hm;
        false -> case maps:is_key(al_car(Nms), Seen) of
            true -> xae_t21a_helper_map(al_cdr(Nms), Smap, Hm, Seen);
            false -> xae_t21a_helper_map(
                al_cdr(Nms),
                Smap,
                xae_t21a_helper_put(xae_t21a_helper_names(al_car(Nms), Smap), al_car(Nms), Hm),
                al_put(Seen, al_car(Nms), true)
            )
        end
    end.

%% Lowercase name of a field or variant spec (a symbol, or the head of a list spec), or "" when it has none.
% local
% -spec xae_t21a_spec_name(any()) -> string().
xae_t21a_spec_name(Spec) ->
    X = case (is_list(Spec) andalso Spec =/= []) of
        true -> al_car(Spec);
        false -> Spec
    end,
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
        true -> string:lowercase(al_str(X));
        false -> ""
    end.

%% Accessor `<s>-<f>` and updater `<s>-with-<f>` names of struct fields `fields`, newest first onto `acc`.
% local
% -spec xae_t21a_field_names(string(), any(), any()) -> any().
xae_t21a_field_names(S, Fields, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Acc;
        false ->
            Fnm = xae_t21a_spec_name(al_car(Fields)),
            xae_t21a_field_names(
                S,
                al_cdr(Fields),
                case (Fnm =:= "") of
                    true -> Acc;
                    false -> [(S ++ "-with-" ++ Fnm) | al_cons((S ++ "-" ++ Fnm), Acc)]
                end
            )
    end.

%% Constructor `<v>`, predicate `<v>-p` and accessor `<v>-<field>` names of ADT variants `vars`, newest first onto `acc`.
% local
xae_t21a_variant_names(Vars, Acc) ->
    case (not (is_list(Vars) andalso Vars =/= [])) of
        true -> Acc;
        false ->
            V = al_car(Vars),
            Vn = xae_t21a_spec_name(V),
            xae_t21a_variant_names(
                al_cdr(Vars),
                case (Vn =:= "") of
                    true -> Acc;
                    false ->
                        xae_t21a_vfield_names(
                            Vn,
                            case (is_list(V) andalso V =/= []) of
                                true -> al_cdr(V);
                                false -> nil
                            end,
                            [(Vn ++ "-p") | al_cons(Vn, Acc)]
                        )
                end
            )
    end.

%% Accessor names `<v>-<field>` of one variant's fields, newest first onto `acc`.
% local
% -spec xae_t21a_vfield_names(string(), any(), any()) -> any().
xae_t21a_vfield_names(V, Fields, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Acc;
        false ->
            Fnm = xae_t21a_spec_name(al_car(Fields)),
            xae_t21a_vfield_names(
                V,
                al_cdr(Fields),
                case (Fnm =:= "") of
                    true -> Acc;
                    false -> al_cons((V ++ "-" ++ Fnm), Acc)
                end
            )
    end.

%% Helper names a struct or data declaration `f` (head `hn`) binds, in the compiler's emission order (struct: `make-<s>`,
%% `<s>-p`, then each field's accessor and updater; data: `<t>-p`, then each variant's constructor, predicate and
%% accessors), its fields read as `xae-eval-defstruct` reads them (`xae-defstruct-raw-fields` under the header's type
%% parameters); nil for a malformed header or a type named like a newtype, whose redeclaration evaluation reports.
% local
% -spec xae_t21a_decl_names(string(), any(), any()) -> any().
xae_t21a_decl_names(Hn, F, Smap) ->
    Hdr = al_car(al_cdr(F)),
    H = xae_def_hdr_name(Hdr),
    Nm = case (H =:= nil orelse H =:= []) of
        true -> "";
        false -> string:lowercase(al_str(H))
    end,
    case ((Nm =:= "") orelse (not al_null(maps:get(al_sym(("__nt_base:" ++ Nm)), Smap, nil)))) of
        true -> nil;
        false -> case (Hn =:= "data") of
            true -> lists:reverse(xae_t21a_variant_names(al_cdr(al_cdr(F)), [(Nm ++ "-p")]));
            false -> Mp = xae_split_mod_prefix(Nm),
            Tps = case (is_list(Hdr) andalso Hdr =/= []) of
                true -> xae_collect_sym_strs(al_cdr(Hdr), nil);
                false -> nil
            end,
            lists:reverse(xae_t21a_field_names(
    Nm,
    xae_defstruct_raw_fields(al_cdr(al_cdr(F)), xae_tparam_set(Tps, #{}), Smap),
    [(Nm ++ "-p"), (al_car(Mp) ++ "make-" ++ al_cdr(Mp))]
))
        end
    end.

%% Global names top-level form `f` (head `hn`) binds other than newtype helpers: a `def` family name, or the helpers
%% of a struct or ADT declaration.
% local
% -spec xae_t21a_form_names(string(), any(), any()) -> any().
xae_t21a_form_names(Hn, F, Smap) ->
    case ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) of
        true -> Nm = xae_def_hdr_name(al_car(al_cdr(F))),
        case (Nm =:= nil orelse Nm =:= []) of
            true -> nil;
            false -> [string:lowercase(al_str(Nm))]
        end;
        false -> case al_truthy(xae_t21a_carrier_p(F)) of
            true -> nil;
            false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data")) of
                true -> xae_t21a_decl_names(Hn, F, Smap);
                false -> nil
            end
        end
    end.

%% Raises when one of `names` is a generated helper of map `hm`.
% local
% -spec xae_t21a_chk_names(any(), any()) -> boolean().
xae_t21a_chk_names(Names, Hm) ->
    case (not (is_list(Names) andalso Names =/= [])) of
        true -> true;
        false -> case maps:is_key(al_car(Names), Hm) of
            true -> xae_t21a_helper_clash(al_car(Names), maps:get(al_car(Names), Hm, nil));
            false -> xae_t21a_chk_names(al_cdr(Names), Hm)
        end
    end.

%% Checks every top-level form of `forms` (module wrappers removed, `progn` bodies spliced) against helper map `hm`.
% local
% -spec xae_t21a_chk_defs(any(), any(), any()) -> boolean().
xae_t21a_chk_defs(Forms, Hm, Smap) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> true;
        false ->
            F = al_car(Forms),
            Hn = case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (not al_null(al_car(F))) andalso
                al_pairp(al_cdr(F))) of
                true -> string:lowercase(al_str(al_car(F)));
                false -> ""
            end,
            case ((Hn =:= "__xa_mod_top") andalso al_pairp(al_cdr(al_cdr(F)))) of
                true -> xae_t21a_chk_defs(al_cons(al_nth(2, F), al_cdr(Forms)), Hm, Smap);
                false -> case ((Hn =:= "progn") andalso al_truthy(xae_proper_list_p(F))) of
                    true -> xae_t21a_chk_defs((al_cdr(F) ++ al_cdr(Forms)), Hm, Smap);
                    false -> _C = xae_t21a_chk_names(xae_t21a_form_names(Hn, F, Smap), Hm),
                    xae_t21a_chk_defs(al_cdr(Forms), Hm, Smap)
                end
            end
    end.

%% Rejects a program in which a generated newtype helper shares its name with another top-level definition (a `def`,
%% a struct or ADT helper, or another newtype's helper), like the compiler: compiled code erases every call of such a
%% name to the helper while its checker would type the call with the other definition. Every extern-c binding is then
%% checked against all defined functions (`xae-t21a-chk-externs`). `smap` is the finalized prescan.
% -spec xae_t21a_chk_helper_redefs(any(), any()) -> boolean().
xae_t21a_chk_helper_redefs(Forms, Smap) ->
    Nms = al_map_get_or(Smap, '__nt_names', nil),
    Hm = case (Nms =:= nil orelse Nms =:= []) of
        true -> #{};
        false -> xae_t21a_helper_map(lists:reverse(Nms), Smap, #{}, #{})
    end,
    _H = case (Nms =:= nil orelse Nms =:= []) of
        true -> true;
        false -> xae_t21a_chk_defs(Forms, Hm, Smap)
    end,
    xae_t21a_chk_externs(Forms, Hm, Smap).

%% Raises the compiler's `--out-obj` diagnostic for the first extern-c binding (source order) whose name a top-level
%% definition also takes, as FFI validation finds it among the defined functions: a `def`, a struct, ADT or newtype
%% helper (`hm`), or a public function of the embedded stdlib.
% local
% -spec xae_t21a_chk_externs(any(), any(), any()) -> boolean().
xae_t21a_chk_externs(Forms, Hm, Smap) ->
    Ext = al_at(xae_t21a_top_names(Forms, Smap, al_vec([nil, Hm]), nil), 0),
    case (Ext =:= nil orelse Ext =:= []) of
        true -> true;
        false ->
            xae_t21a_chk_extern_hits(
                lists:reverse(Ext),
                al_at(xae_t21a_top_names(Forms, Smap, al_vec([nil, Hm]), true), 1)
            )
    end.

%% Folds top-level `forms` (module wrappers removed, `progn` bodies spliced) into `#(externs defined)`: the extern-c
%% binding names, newest first, and (only when `defs-p`) the set of every other defined function name.
% local
% -spec xae_t21a_top_names(any(), any(), any(), boolean()) -> any().
xae_t21a_top_names(Forms, Smap, Acc, DefsP) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            Hn = case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (not al_null(al_car(F))) andalso
                al_pairp(al_cdr(F))) of
                true -> string:lowercase(al_str(al_car(F)));
                false -> ""
            end,
            case ((Hn =:= "__xa_mod_top") andalso al_pairp(al_cdr(al_cdr(F)))) of
                true -> xae_t21a_top_names(al_cons(al_nth(2, F), al_cdr(Forms)), Smap, Acc, DefsP);
                false -> case ((Hn =:= "progn") andalso al_truthy(xae_proper_list_p(F))) of
                    true -> xae_t21a_top_names((al_cdr(F) ++ al_cdr(Forms)), Smap, Acc, DefsP);
                    false -> case ((Hn =:= "extern-c") andalso
                        is_atom(al_car(al_cdr(F))) andalso
                        (not al_null(al_car(al_cdr(F))))) of
                        true -> xae_t21a_top_names(
                            al_cdr(Forms),
                            Smap,
                            al_vec([al_cons(al_car(al_cdr(F)), al_at(Acc, 0)), al_at(Acc, 1)]),
                            DefsP
                        );
                        false -> case (not al_truthy(DefsP)) of
                            true -> xae_t21a_top_names(al_cdr(Forms), Smap, Acc, DefsP);
                            false -> xae_t21a_top_names(
                                al_cdr(Forms),
                                Smap,
                                al_vec([al_at(Acc, 0), xae_t21a_put_names(xae_t21a_form_names(Hn, F, Smap), al_at(Acc, 1))]),
                                DefsP
                            )
                        end
                    end
                end
            end
    end.

%% Adds each name of `names` to set `m`.
% local
xae_t21a_put_names(Names, M) ->
    case (not (is_list(Names) andalso Names =/= [])) of
        true -> M;
        false -> xae_t21a_put_names(al_cdr(Names), al_put(M, al_car(Names), true))
    end.

%% Raises for the first extern-c binding of `exts` named like a member of `defs` or a public stdlib function.
% local
% -spec xae_t21a_chk_extern_hits(any(), any()) -> boolean().
xae_t21a_chk_extern_hits(Exts, Defs) ->
    case (not (is_list(Exts) andalso Exts =/= [])) of
        true -> true;
        false -> case al_truthy(begin
            Low = string:lowercase(al_str(al_car(Exts))),
            case maps:is_key(Low, Defs) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_t21a_std_fn_p(Low)
            end
        end) of
            true -> xae_raise(("FFI error: extern-c binding " ++ al_str(al_car(Exts)) ++ " collides with a defined function"));
            false -> xae_t21a_chk_extern_hits(al_cdr(Exts), Defs)
        end
    end.

%% True for a public function the compiler's embedded stdlib defines in every unit (the `src/xa_stdlib_embed.aln`
%% defuns without an `xa-` prefix), which FFI validation counts among the defined functions.
% local
% -spec xae_t21a_std_fn_p(string()) -> boolean().
xae_t21a_std_fn_p(Low) ->
    xae_t21a_str_in_p(
        Low,
        [
            "pvec-empty",
            "pvecp",
            "pvec-len",
            "pvec-ref",
            "pvec-set",
            "pvec-push",
            "map-get-or",
            "get-or",
            "vec-get-or",
            "pvec-get-or",
            "list-head-or",
            "try-parse-lisp"
        ]
    ).

%% Raises the compiler's `--out-obj` diagnostic when extern-c binding `aname` takes the name of a generated newtype
%% helper of the program (FFI validation finds every helper among the defined functions); returns t otherwise.
% -spec xae_t21a_chk_extern_name(any(), any()) -> boolean().
xae_t21a_chk_extern_name(Aname, Smap) ->
    case al_truthy(xae_t21a_helper_of_p(string:lowercase(al_str(Aname)), al_map_get_or(Smap, '__nt_names', nil), Smap)) of
        true -> xae_raise(("FFI error: extern-c binding " ++ al_str(Aname) ++ " collides with a defined function"));
        false -> true
    end.

%% True when lowercase name `h` is a generated helper of one of the newtype names `nms`.
% local
% -spec xae_t21a_helper_of_p(string(), any(), any()) -> boolean().
xae_t21a_helper_of_p(H, Nms, Smap) ->
    case (is_list(Nms) andalso Nms =/= []) of
        true ->
            case xae_t21a_str_in_p(H, xae_t21a_helper_names(al_car(Nms), Smap)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_t21a_helper_of_p(H, al_cdr(Nms), Smap)
            end;
        false -> nil
    end.

%% True when string `s` is an element of list `xs`.
% local
% -spec xae_t21a_str_in_p(string(), any()) -> boolean().
xae_t21a_str_in_p(S, Xs) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true ->
            case (al_car(Xs) =:= S) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_t21a_str_in_p(S, al_cdr(Xs))
            end;
        false -> nil
    end.

%% Prefix of the unforgeable specialization names this pass generates (`__xae_b_` is rejected in user source).
% -spec xae_t21n_spec_pfx() -> string().
xae_t21n_spec_pfx() ->
    "__xae_b_nts:".

%% Prefix of the unforgeable `pack-dyn` impl-key marker symbol appended as a third `pack-dyn` operand.
% -spec xae_t21n_key_pfx() -> string().
xae_t21n_key_pfx() ->
    "__xae_b_ntkey:".

%% Lowercases every symbol of a raw surface type so newtype names compare by their declared lowercase spelling.
xae_t21n_norm(Ty) ->
    case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
        true -> al_sym(string:lowercase(al_str(Ty)));
        false -> case (is_list(Ty) andalso Ty =/= []) of
            true -> al_cons(xae_t21n_norm(al_car(Ty)), xae_t21n_norm(al_cdr(Ty)));
            false -> Ty
        end
    end.

%% True when normalized type `ty` mentions a declared newtype anywhere.
% -spec xae_t21n_ment_p(any(), any()) -> boolean().
xae_t21n_ment_p(Ty, Nts) ->
    case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
        true -> maps:is_key(al_str(Ty), Nts);
        false -> case (is_list(Ty) andalso Ty =/= []) of
            true -> case xae_t21n_ment_p(al_car(Ty), Nts) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_t21n_ment_p(al_cdr(Ty), Nts)
            end;
            false -> nil
        end
    end.

%% Expands type aliases (plain and parameterized, at most 16 levels) inside raw type `ty`, so an alias of a newtype
%% is recognized as that newtype.
% -spec xae_t21n_unalias(any(), any(), integer()) -> any().
xae_t21n_unalias(Ty, Smap, D) ->
    case (D > 16) of
        true -> Ty;
        false -> case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
            true -> A = xae_lookup_alias(string:lowercase(al_str(Ty)), Smap),
            case ((is_tuple(A) andalso element(1, A) =:= al_vec) andalso (not al_pairp(al_at(A, 0)))) of
                true -> xae_t21n_unalias(al_at(A, 1), Smap, al_wrap((D + 1)));
                false -> Ty
            end;
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                is_atom(al_car(Ty)) andalso
                (not al_null(al_car(Ty))) andalso
                al_truthy(xae_proper_list_p(Ty))) of
                true -> A_1 = xae_lookup_alias(string:lowercase(al_str(al_car(Ty))), Smap),
                case ((is_tuple(A_1) andalso element(1, A_1) =:= al_vec) andalso
                    al_pairp(al_at(A_1, 0)) andalso
                    (xae_proper_list_len_loop(al_at(A_1, 0), 0) =:= xae_proper_list_len_loop(al_cdr(Ty), 0))) of
                    true ->
                        xae_t21n_unalias(
                            xae_t15_subst_many(al_at(A_1, 1), xae_t21n_zip(al_at(A_1, 0), al_cdr(Ty), #{})),
                            Smap,
                            al_wrap((D + 1))
                        );
                    false -> al_cons(al_car(Ty), xae_t21n_unalias_list(al_cdr(Ty), Smap, D, nil))
                end;
                false -> Ty
            end
        end
    end.

%% Maps `xae-t21n-unalias` over a list of types.
% -spec xae_t21n_unalias_list(any(), any(), integer(), any()) -> any().
xae_t21n_unalias_list(Xs, Smap, D, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_t21n_unalias_list(al_cdr(Xs), Smap, D, al_cons(xae_t21n_unalias(al_car(Xs), Smap, D), Acc))
    end.

%% Static type of expression `e` under `env` (normalized, aliases expanded, specialization substitution applied), or nil.
xae_t21n_ty(E, Env, Cx) ->
    Ty = xae_t15_infer_raw_ty(E, Env, al_at(Cx, 0)),
    case (Ty =:= nil orelse Ty =:= []) of
        true -> nil;
        false -> xae_t21n_norm(xae_t21n_unalias(xae_t15_subst_many(Ty, al_at(Cx, 4)), al_at(al_at(Cx, 0), 0), 0))
    end.

%% Static types of a list of expressions.
xae_t21n_tys(Es, Env, Cx, Acc) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_t21n_tys(al_cdr(Es), Env, Cx, al_cons(xae_t21n_ty(al_car(Es), Env, Cx), Acc))
    end.

%% Declared parameter or binder type `texpr` as an environment entry (normalized, aliases expanded, substitution applied).
xae_t21n_decl_ty(Texpr, Cx) ->
    xae_t21n_norm(xae_t21n_unalias(xae_t15_subst_many(Texpr, al_at(Cx, 4)), al_at(al_at(Cx, 0), 0), 0)).

%% Newtype result of a `[mod/]make-<n>` or `<n>-with-<field>` helper call (`(<n> ...)` of its first operand for a
%% generic newtype), or nil when `h` is no such helper.
% -spec xae_t21n_helper_ty(string(), any(), any(), any()) -> any().
xae_t21n_helper_ty(H, Args, Env, Ctx) ->
    Smap = al_at(Ctx, 0),
    Mp = xae_split_mod_prefix(H),
    Mk = case al_truthy(xae_str_pfx_p(al_cdr(Mp), "make-")) of
        true -> (al_car(Mp) ++ al_sub(al_cdr(Mp), 5, al_len(al_cdr(Mp))));
        false -> ""
    end,
    case ((not (Mk =:= "")) andalso maps:is_key(al_sym(("__nt_base:" ++ Mk)), Smap)) of
        true ->
            case al_pairp(al_at(maps:get(al_sym(("__nt_base:" ++ Mk)), Smap, nil), 0)) of
                true -> nil;
                false -> al_sym(Mk)
            end;
        false -> xae_t21n_with_ty(H, string_find(H, "-with-", 0), Args, Env, Ctx)
    end.

%% Tries each `-with-` split point of `h` from index `i` for a newtype updater `<n>-with-<field>`.
% -spec xae_t21n_with_ty(string(), integer(), any(), any(), any()) -> any().
xae_t21n_with_ty(H, I, Args, Env, Ctx) ->
    case (I < 0) of
        true -> nil;
        false ->
            Smap = al_at(Ctx, 0),
            N = al_sub(H, 0, I),
            Nb = maps:get(al_sym(("__nt_base:" ++ N)), Smap, nil),
            case ((not (Nb =:= nil orelse Nb =:= [])) andalso
                (al_sub(H, al_wrap((I + 6)), al_len(H)) =:= string:lowercase(al_str(al_at(Nb, 2))))) of
                true -> case al_pairp(al_at(Nb, 0)) of
                    true ->
                        case (is_list(Args) andalso Args =/= []) of
                            true -> xae_t15_infer_raw_ty(al_car(Args), Env, Ctx);
                            false -> nil
                        end;
                    false -> al_sym(N)
                end;
                false -> xae_t21n_with_ty(H, string_find(H, "-with-", al_wrap((I + 1))), Args, Env, Ctx)
            end
    end.

%% Entry point from `xae-eval-program`: returns `#(forms default-bodies)`, the rewritten program (generated
%% specializations first) and the map of pre-stamped inherited default method bodies (nil when nothing applies).
xae_t21n_rewrite(Forms, Smap) ->
    Nl = al_map_get_or(Smap, '__nt_names', nil),
    case (not (al_truthy(xae_has_trait_p(Forms)) andalso
        ((is_list(Nl) andalso Nl =/= []) orelse al_truthy(xae_t21n_need_p(Forms))))) of
        true -> al_vec([Forms, nil]);
        false ->
            T15 = xae_t15_collect_prog_ctx(Forms, Smap),
            Heads = xae_t21n_name_set(
                Nl,
                case al_truthy(xae_t21n_opt_impls_p(Forms)) of
                    true -> al_put(#{}, "?", true);
                    false -> #{}
                end
            ),
            Cx = al_vec([
                T15,
                Heads,
                xae_t21n_gens(al_at(T15, 4), maps:keys(al_at(T15, 4)), #{}),
                xae_t21n_bimpls(Forms, #{}),
                #{},
                #{},
                nil
            ]),
            Out = xae_t21n_top_forms(Forms, Cx, nil),
            Dfl = xae_t21n_dflts(Forms, Cx, #{}),
            Roots = xae_t21n_scan([Out, xae_t21n_map_vals(Dfl, maps:keys(Dfl), nil)], #{}),
            Specs = xae_t21n_specs(Roots, 1, Cx, #{}, nil),
            al_vec([
                (Specs ++ Out),
                case (al_len(Dfl) =:= 0) of
                    true -> nil;
                    false -> Dfl
                end
            ])
    end.

%% True when a top-level form needs this pass even without newtypes: a parameterized impl (its methods are templates
%% the compiler checks abstractly) or a definition with a generic header.
% -spec xae_t21n_need_p(any()) -> boolean().
xae_t21n_need_p(Forms) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false -> case al_truthy(begin
            F = xae_unwrap_mod_top(al_car(Forms)),
            case (is_list(F) andalso F =/= []) of
                true ->
                    case case (xae_top_head(F) =:= "impl") of
                        true ->
                            xae_t15_impl_par_form_p(al_cdr(F));
                        false -> nil
                    end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(xae_impl_def_head_p(al_car(F))) of
                                true ->
                                    (al_pairp(al_cdr(F)) andalso
                                        al_pairp(al_car(al_cdr(F))) andalso
                                        al_pairp(al_cdr(al_car(al_cdr(F)))));
                                false -> nil
                            end
                    end;
                false -> nil
            end
        end) of
            true -> true;
            false -> xae_t21n_need_p(al_cdr(Forms))
        end
    end.

%% True when a top-level parameterized impl targets the option constructor, `(impl (...) (Trait (? a)) ...)`: run-time
%% dispatch keys on the value, which never shows its option type, so calls at `(? T)` must resolve statically.
% -spec xae_t21n_opt_impls_p(any()) -> boolean().
xae_t21n_opt_impls_p(Forms) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false -> case al_truthy(begin
            F = xae_unwrap_mod_top(al_car(Forms)),
            Args = case (is_list(F) andalso F =/= []) of
                true -> al_cdr(F);
                false -> nil
            end,
            Hdr = case ((xae_top_head(F) =:= "impl") andalso al_truthy(xae_t15_impl_par_form_p(Args))) of
                true -> al_car(al_cdr(Args));
                false -> nil
            end,
            Tg = case ((is_list(Hdr) andalso Hdr =/= []) andalso
                al_pairp(al_cdr(Hdr)) andalso
                al_null(al_cdr(al_cdr(Hdr)))) of
                true -> al_car(al_cdr(Hdr));
                false -> nil
            end,
            ((is_list(Tg) andalso Tg =/= []) andalso
                is_atom(al_car(Tg)) andalso
                (not al_null(al_car(Tg))) andalso
                (al_str(al_car(Tg)) =:= "?"))
        end) of
            true -> true;
            false -> xae_t21n_opt_impls_p(al_cdr(Forms))
        end
    end.

%% Set of declared newtype names.
xae_t21n_name_set(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> xae_t21n_name_set(al_cdr(Xs), al_put(Acc, al_car(Xs), true))
    end.

%% Values of map `m` for keys `ks`.
xae_t21n_map_vals(M, Ks, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> Acc;
        false -> xae_t21n_map_vals(M, al_cdr(Ks), al_cons(maps:get(al_car(Ks), M, nil), Acc))
    end.

%% Constrained generics (a constraint or `:where` clause) of the T15 signature map, by lowercase name.
xae_t21n_gens(Fsigs, Ks, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> Acc;
        false ->
            Sig = maps:get(al_car(Ks), Fsigs, nil),
            xae_t21n_gens(
                Fsigs,
                al_cdr(Ks),
                case (al_pairp(al_at(Sig, 1)) andalso (al_pairp(al_at(Sig, 6)) orelse al_pairp(al_at(Sig, 4)))) of
                    true -> al_put(Acc, al_car(Ks), Sig);
                    false -> Acc
                end
            )
    end.

%% Ordered type-parameter names of a parameterized impl's `(a (b Ord) ...)` list.
xae_t21n_cs_tps(Cs, Acc) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (is_atom(al_car(Cs)) andalso
            (not al_null(al_car(Cs))) andalso
            (string:lowercase(al_str(al_car(Cs))) =:= ":where")) of
            true -> lists:reverse(Acc);
            false -> case (is_atom(al_car(Cs)) andalso (not al_null(al_car(Cs)))) of
                true -> xae_t21n_cs_tps(al_cdr(Cs), al_cons(string:lowercase(al_str(al_car(Cs))), Acc));
                false -> case (al_pairp(al_car(Cs)) andalso
                    is_atom(al_car(al_car(Cs))) andalso
                    (not al_null(al_car(al_car(Cs))))) of
                    true -> xae_t21n_cs_tps(al_cdr(Cs), al_cons(string:lowercase(al_str(al_car(al_car(Cs)))), Acc));
                    false -> xae_t21n_cs_tps(al_cdr(Cs), Acc)
                end
            end
        end
    end.

%% Indexes every top-level parameterized impl over one constructor target as `trait|ctor` ->
%% `#(type-params targets items type-param-set constraints)`, `constraints` the raw `(a (b Ord) ...)` list.
xae_t21n_bimpls(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = xae_unwrap_mod_top(al_car(Forms)),
            Args = case (is_list(F) andalso F =/= []) of
                true -> al_cdr(F);
                false -> nil
            end,
            Hdr = case ((xae_top_head(F) =:= "impl") andalso al_truthy(xae_t15_impl_par_form_p(Args))) of
                true -> al_car(al_cdr(Args));
                false -> nil
            end,
            Tg = case ((is_list(Hdr) andalso Hdr =/= []) andalso
                al_pairp(al_cdr(Hdr)) andalso
                al_null(al_cdr(al_cdr(Hdr)))) of
                true -> al_car(al_cdr(Hdr));
                false -> nil
            end,
            xae_t21n_bimpls(
                al_cdr(Forms),
                case ((is_list(Hdr) andalso Hdr =/= []) andalso
                    is_atom(al_car(Hdr)) andalso
                    (not al_null(al_car(Hdr))) andalso
                    (is_list(Tg) andalso Tg =/= []) andalso
                    is_atom(al_car(Tg)) andalso
                    (not al_null(al_car(Tg)))) of
                    true ->
                        al_put(Acc, (string:lowercase(al_str(al_car(Hdr))) ++ "|" ++ string:lowercase(al_str(al_car(Tg)))), al_vec([
                    xae_t21n_cs_tps(al_car(Args), nil),
                    [Tg],
                    al_cdr(al_cdr(Args)),
                    xae_mod_cs_tp_set(al_car(Args), #{}),
                    al_car(Args)
                ]));
                    false -> Acc
                end
            )
    end.

%% Rewrites every top-level form: definitions and impl methods under their typed parameters, expressions as is.
xae_t21n_top_forms(Forms, Cx, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_t21n_top_forms(al_cdr(Forms), Cx, al_cons(xae_t21n_top(al_car(Forms), Cx), Acc))
    end.

%% Rewrites one top-level form; declarations other than definitions and impls are kept verbatim. A parameterized impl's
%% methods are rewritten under the impl's abstract context (xae-t21n-impl-cx).
xae_t21n_top(F, Cx) ->
    H = xae_top_head(F),
    case al_truthy(xae_impl_def_head_p(
        case (is_list(F) andalso F =/= []) of
            true -> al_car(F);
            false -> nil
        end
    )) of
        true -> xae_t21n_def(F, Cx);
        false -> case ((H =:= "impl") andalso al_truthy(xae_proper_list_p(F)) andalso al_pairp(al_cdr(F))) of
            true -> case al_truthy(xae_t15_impl_par_form_p(al_cdr(F))) of
                true -> [al_car(F) | [al_car(al_cdr(F)) | al_cons(al_nth(2, F), xae_t21n_items(al_cdr(al_cdr(al_cdr(F))), xae_t21n_impl_cx(F, Cx), nil))]];
                false -> [al_car(F) | al_cons(al_car(al_cdr(F)), xae_t21n_items(al_cdr(al_cdr(F)), Cx, nil))]
            end;
            false -> case ((H =:= "__xa_mod_top") andalso
                al_truthy(xae_proper_list_p(F)) andalso
                (xae_proper_list_len_loop(F, 0) =:= 3)) of
                true -> [al_car(F), al_car(al_cdr(F)), xae_t21n_top(al_nth(2, F), Cx)];
                false -> case ((H =:= "struct") orelse
                    (H =:= "defstruct") orelse
                    (H =:= "data") orelse
                    (H =:= "type") orelse
                    (H =:= "trait") orelse
                    (H =:= "export") orelse
                    (H =:= "extern-c") orelse
                    (H =:= "export-c") orelse
                    (H =:= "law") orelse
                    (H =:= "bidi-law") orelse
                    (H =:= "verify-theorem") orelse
                    al_truthy(xae_str_pfx_p(H, "__xa_"))) of
                    true -> F;
                    false -> xae_t21n_ex(F, #{}, Cx)
                end
            end
        end
    end.

%% Rewrites the method definitions among an impl's items (associated-type bindings are kept).
xae_t21n_items(Items, Cx, Acc) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Items),
            xae_t21n_items(
                al_cdr(Items),
                Cx,
                al_cons(case ((is_list(It) andalso It =/= []) andalso al_truthy(xae_impl_def_head_p(al_car(It)))) of
                    true -> xae_t21n_def(It, Cx);
                    false -> It
                end, Acc)
            )
    end.

%% Rewrites one `(def name params [-> ret] ...)`: the body, effect clause and contracts are walked under the typed
%% parameters (and, for an unconstrained generic, its open type variables, xae-t21n-open-tvs, or for a template its
%% abstract context, xae-t21n-def-abs), while the header, parameter list and return type stay verbatim.
xae_t21n_def(F, Cx0) ->
    case (not (al_truthy(xae_proper_list_p(F)) andalso (xae_proper_list_len_loop(F, 0) >= 3))) of
        true -> F;
        false ->
            Cx = al_vec([
                al_at(Cx0, 0),
                al_at(Cx0, 1),
                al_at(Cx0, 2),
                al_at(Cx0, 3),
                al_at(Cx0, 4),
                case al_pairp(al_car(al_cdr(F))) of
                    true -> xae_t21n_open_tvs(al_cdr(al_car(al_cdr(F))), #{});
                    false -> #{}
                end,
                xae_t21n_def_abs(al_car(al_cdr(F)), Cx0)
            ]),
            Ps = al_nth(2, F),
            Env = xae_t21n_param_env(Ps, #{}, Cx),
            After = al_cdr(al_cdr(al_cdr(F))),
            [al_car(F) | [al_car(al_cdr(F)) | al_cons(Ps, case (al_truthy(xae_return_arrow_p(After)) andalso al_pairp(al_cdr(After))) of
    true -> [al_car(After) | al_cons(al_car(al_cdr(After)), xae_t21n_exs(al_cdr(al_cdr(After)), Env, Cx, nil))];
    false -> xae_t21n_exs(After, Env, Cx, nil)
end)]]
    end.

%% Abstract context (context slot 6) of a definition with header `hdr`: none inside a specialization (its types are
%% concrete), a constrained generic's own (xae-t21n-abs-ctx), else, for a method of a parameterized impl, the impl's
%% context renamed after the method's template `__xat_bimpl_<trait>_<ctor>_<method>` (xae-t21n-impl-cx).
xae_t21n_def_abs(Hdr, Cx) ->
    A = al_at(Cx, 6),
    case (al_len(al_at(Cx, 4)) > 0) of
        true -> nil;
        false -> case (is_list(Hdr) andalso Hdr =/= []) of
            true -> case (is_atom(al_car(Hdr)) andalso
                (not al_null(al_car(Hdr))) andalso
                (al_len(xae_t21n_open_tvs(al_cdr(Hdr), #{})) =:= 0)) of
                true -> xae_t21n_abs_ctx(string:lowercase(al_str(al_car(Hdr))), al_cdr(Hdr), Cx);
                false -> nil
            end;
            false -> case ((not (A =:= nil orelse A =:= [])) andalso
                is_atom(Hdr) andalso
                (not (Hdr =:= nil orelse Hdr =:= []))) of
                true -> al_vec([
                    (al_at(A, 0) ++ xae_xat_sanitize(xae_base_name(string:lowercase(al_str(Hdr))))),
                    al_at(A, 1),
                    al_at(A, 2),
                    al_at(A, 3)
                ]);
                false -> nil
            end
        end
    end.

%% Context under which the methods of parameterized impl `f` are rewritten: every type variable of the impl is
%% abstract, bounded by the impl's own constraints, and the context name is the template prefix of its methods.
xae_t21n_impl_cx(F, Cx) ->
    Hdr = al_nth(2, F),
    Tg = case ((is_list(Hdr) andalso Hdr =/= []) andalso
        al_pairp(al_cdr(Hdr)) andalso
        al_null(al_cdr(al_cdr(Hdr)))) of
        true -> al_car(al_cdr(Hdr));
        false -> nil
    end,
    Pfx = case ((is_list(Hdr) andalso Hdr =/= []) andalso
        is_atom(al_car(Hdr)) andalso
        (not al_null(al_car(Hdr))) andalso
        (is_list(Tg) andalso Tg =/= []) andalso
        is_atom(al_car(Tg)) andalso
        (not al_null(al_car(Tg)))) of
        true -> ("__xat_bimpl_" ++ xae_xat_sanitize(string:lowercase(al_str(al_car(Hdr)))) ++ "_" ++ xae_xat_sanitize(string:lowercase(al_str(al_car(Tg)))) ++ "_");
        false -> nil
    end,
    al_vec([
        al_at(Cx, 0),
        al_at(Cx, 1),
        al_at(Cx, 2),
        al_at(Cx, 3),
        al_at(Cx, 4),
        al_at(Cx, 5),
        case (Pfx =:= nil orelse Pfx =:= []) of
            true -> nil;
            false -> xae_t21n_abs_ctx(Pfx, al_car(al_cdr(F)), Cx)
        end
    ]).

%% Abstract context `#(name bounds facts eqs)` of the template `name` over type-parameter list `xs`: `bounds` maps each
%% type variable (effect parameters skipped) to the supertrait closure of its inline and unary `:where` traits,
%% `facts` keys each other unary `:where` constraint `(Trait T)` (closed the same way) as `trait|t`, and `eqs` maps
%% each `:where` equality `(= Proj Ty)` from normalized projection key to normalized target type.
% -spec xae_t21n_abs_ctx(string(), any(), any()) -> any().
xae_t21n_abs_ctx(Name, Xs, Cx) ->
    {values, Bs, Ws} = xae_t21n_abs_tps(Xs, #{}),
    {values, Bs2, Fs, Eqs} = xae_t21n_abs_where(Ws, Bs, nil, #{}),
    al_vec([
        Name,
        xae_t21n_abs_close(maps:keys(Bs2), Bs2, Cx, #{}),
        xae_t21n_fact_close(Fs, Cx, nil),
        Eqs
    ]).

%% Raw bounds of the type parameters before `:where` in `xs`: `(values bounds where-tail)`.
xae_t21n_abs_tps(Xs, Bs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> {values, Bs, nil};
        false -> case (is_atom(al_car(Xs)) andalso
            (not al_null(al_car(Xs))) andalso
            (string:lowercase(al_str(al_car(Xs))) =:= ":where")) of
            true -> {values, Bs, al_cdr(Xs)};
            false -> case (is_atom(al_car(Xs)) andalso
                (not al_null(al_car(Xs))) andalso
                (not al_truthy(xae_sym_bang_p(al_car(Xs))))) of
                true -> V = string:lowercase(al_str(al_car(Xs))),
                xae_t21n_abs_tps(al_cdr(Xs), al_put(Bs, V, al_map_get_or(Bs, V, nil)));
                false -> case (al_pairp(al_car(Xs)) andalso
                    is_atom(al_car(al_car(Xs))) andalso
                    (not al_null(al_car(al_car(Xs))))) of
                    true -> V_1 = string:lowercase(al_str(al_car(al_car(Xs)))),
                    xae_t21n_abs_tps(
                        al_cdr(Xs),
                        al_put(Bs, V_1, (xae_t21n_tr_names(al_cdr(al_car(Xs)), nil) ++ al_map_get_or(Bs, V_1, nil)))
                    );
                    false -> xae_t21n_abs_tps(al_cdr(Xs), Bs)
                end
            end
        end
    end.

%% Adds the unary trait constraints `(Trait T)` and equality constraints `(= Proj Ty)` of `:where` tail `ws`:
%% unary bounds onto a type variable `T` or `(trait . T)` facts, and equalities into `eqs`. Returns `(values bs fs eqs)`.
xae_t21n_abs_where(Ws, Bs, Fs, Eqs) ->
    case (not (is_list(Ws) andalso Ws =/= [])) of
        true -> {values, Bs, Fs, Eqs};
        false ->
            W = al_car(Ws),
            IsEq = case (is_list(W) andalso W =/= []) of
                true ->
                    case al_truthy(xae_proper_list_p(W)) of
                        true ->
                            ((xae_proper_list_len_loop(W, 0) =:= 3) andalso
                                is_atom(al_car(W)) andalso
                                (not al_null(al_car(W))) andalso
                                (al_str(al_car(W)) =:= "="));
                        false -> nil
                    end;
                false -> nil
            end,
            Ta = case ((not al_truthy(IsEq)) andalso
                (is_list(W) andalso W =/= []) andalso
                al_truthy(xae_proper_list_p(W)) andalso
                is_atom(al_car(W)) andalso
                (not al_null(al_car(W)))) of
                true -> xae_t18b_strip_eff_args(al_cdr(W));
                false -> nil
            end,
            Tn = case ((is_list(Ta) andalso Ta =/= []) andalso al_null(al_cdr(Ta))) of
                true -> xae_t21n_tr_name(al_car(W));
                false -> ""
            end,
            Ty = case (Tn =:= "") of
                true -> nil;
                false -> xae_t21n_norm(al_car(Ta))
            end,
            case al_truthy(IsEq) of
                true -> Lhs = xae_t21n_norm(al_car(al_cdr(W))),
                Rhs = xae_t21n_norm(al_nth(2, W)),
                xae_t21n_abs_where(al_cdr(Ws), Bs, Fs, al_put(Eqs, string:lowercase(xae_format_sexp(Lhs)), Rhs));
                false -> case (Tn =:= "") of
                    true -> xae_t21n_abs_where(al_cdr(Ws), Bs, Fs, Eqs);
                    false -> case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= [])) andalso maps:is_key(al_str(Ty), Bs)) of
                        true -> xae_t21n_abs_where(
                            al_cdr(Ws),
                            al_put(Bs, al_str(Ty), al_cons(Tn, maps:get(al_str(Ty), Bs, nil))),
                            Fs,
                            Eqs
                        );
                        false -> xae_t21n_abs_where(al_cdr(Ws), Bs, al_cons(al_cons(Tn, Ty), Fs), Eqs)
                    end
                end
            end
    end.

%% Lowercase name of one trait entry of a constraint (a symbol or lowercase string), or "" for an effect or a malformed
%% entry.
% -spec xae_t21n_tr_name(any()) -> string().
xae_t21n_tr_name(X) ->
    case is_list(X) of
        true -> case al_truthy(xae_str_pfx_p(X, "!")) of
            true -> "";
            false -> X
        end;
        false -> case (is_atom(X) andalso
            (not (X =:= nil orelse X =:= [])) andalso
            (not al_truthy(xae_sym_bang_p(X)))) of
            true -> string:lowercase(al_str(X));
            false -> ""
        end
    end.

%% Trait names of the entries `trs` (effects and malformed entries dropped), onto `acc`.
xae_t21n_tr_names(Trs, Acc) ->
    case (not (is_list(Trs) andalso Trs =/= [])) of
        true -> Acc;
        false -> case (xae_t21n_tr_name(al_car(Trs)) =:= "") of
            true -> xae_t21n_tr_names(al_cdr(Trs), Acc);
            false -> xae_t21n_tr_names(al_cdr(Trs), al_cons(xae_t21n_tr_name(al_car(Trs)), Acc))
        end
    end.

%% Bounds map with each trait list of the keys `ks` replaced by its supertrait closure (xae-t21n-tr-closure).
xae_t21n_abs_close(Ks, Bs, Cx, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> Acc;
        false ->
            xae_t21n_abs_close(
                al_cdr(Ks),
                Bs,
                Cx,
                al_put(Acc, al_car(Ks), xae_t21n_tr_closure(maps:get(al_car(Ks), Bs, nil), Cx, nil))
            )
    end.

%% Every trait of `trs` and every supertrait of each, onto `acc`.
xae_t21n_tr_closure(Trs, Cx, Acc) ->
    case (not (is_list(Trs) andalso Trs =/= [])) of
        true -> Acc;
        false ->
            xae_t21n_tr_closure(
                al_cdr(Trs),
                Cx,
                al_cons(al_car(Trs), (xae_t21n_all_sups(al_car(Trs), Cx) ++ Acc))
            )
    end.

%% `trait|type` keys of the `(trait . type)` facts `fs` under the supertrait closure of each trait.
xae_t21n_fact_close(Fs, Cx, Acc) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> Acc;
        false ->
            xae_t21n_fact_close(
                al_cdr(Fs),
                Cx,
                xae_t21n_fact_keys(xae_t21n_tr_closure([al_car(al_car(Fs))], Cx, nil), al_cdr(al_car(Fs)), Acc)
            )
    end.

%% `trait|type` key of each trait of `trs` at type `ty`, onto `acc`.
xae_t21n_fact_keys(Trs, Ty, Acc) ->
    case (not (is_list(Trs) andalso Trs =/= [])) of
        true -> Acc;
        false -> xae_t21n_fact_keys(al_cdr(Trs), Ty, al_cons(xae_t21n_fact_key(al_car(Trs), Ty), Acc))
    end.

%% Key of constraint `(tn ty)` among an abstract context's facts.
% -spec xae_t21n_fact_key(string(), any()) -> string().
xae_t21n_fact_key(Tn, Ty) ->
    (Tn ++ "|" ++ string:lowercase(xae_format_sexp(Ty))).

%% Type variables of an unconstrained generic header's parameter list `(tp ...)` (effect parameters skipped) as a set
%% of lowercase names; an empty map when any parameter carries a constraint or a `:where` clause follows (a constrained
%% generic, whose variables its declared bounds cover). The compiler gives such a variable no trait bounds, so the
%% static checks judge it as a type that implements nothing (xae-t21n-known-ty-p) and never specialize at it.
xae_t21n_open_tvs(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> case (not (is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs))))) of
            true -> #{};
            false -> case (string:lowercase(al_str(al_car(Xs))) =:= ":where") of
                true -> #{};
                false -> case al_truthy(xae_sym_bang_p(al_car(Xs))) of
                    true -> xae_t21n_open_tvs(al_cdr(Xs), Acc);
                    false -> xae_t21n_open_tvs(al_cdr(Xs), al_put(Acc, string:lowercase(al_str(al_car(Xs))), true))
                end
            end
        end
    end.

%% Extends `env` with a parameter list: `(x T)` binds the declared type, a bare name or `&rest` binder binds nil.
xae_t21n_param_env(Ps, Env, Cx) ->
    case (is_atom(Ps) andalso (not (Ps =:= nil orelse Ps =:= []))) of
        true -> al_put(Env, string:lowercase(al_str(Ps)), nil);
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> Env;
            false -> P = al_car(Ps),
            xae_t21n_param_env(
                al_cdr(Ps),
                case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
                    true -> al_put(Env, string:lowercase(al_str(al_car(P))), case al_pairp(al_cdr(P)) of
                    true -> xae_t21n_decl_ty(al_car(al_cdr(P)), Cx);
                    false -> nil
                end);
                    false -> case (is_atom(P) andalso
                        (not (P =:= nil orelse P =:= [])) andalso
                        (not al_truthy(xae_rest_marker_p(P)))) of
                        true -> al_put(Env, string:lowercase(al_str(P)), nil);
                        false -> Env
                    end
                end,
                Cx
            )
        end
    end.

%% Positional types from a normalized `bind`/`mv-let` producer type (`(values T1 ...)` -> `(T1 ...)`, else `(T)`).
xae_t21n_values_tys(Pty) ->
    case (Pty =:= nil orelse Pty =:= []) of
        true -> nil;
        false -> case ((is_list(Pty) andalso Pty =/= []) andalso
            al_truthy(xae_proper_list_p(Pty)) andalso
            is_atom(al_car(Pty)) andalso
            (string:lowercase(al_str(al_car(Pty))) =:= "values")) of
            true -> al_cdr(Pty);
            false -> [Pty]
        end
    end.

%% Extends `env` with `bind`/`mv-let` parameters, filling bare binders from positional producer types `ptys`.
xae_t21n_bind_env(Ps, Ptys, Env, Cx) ->
    case (is_atom(Ps) andalso (not (Ps =:= nil orelse Ps =:= []))) of
        true -> al_put(Env, string:lowercase(al_str(Ps)), case (is_list(Ptys) andalso Ptys =/= []) of
    true -> al_car(Ptys);
    false -> nil
end);
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> Env;
            false -> P = al_car(Ps),
            Pty = case (is_list(Ptys) andalso Ptys =/= []) of
                true -> al_car(Ptys);
                false -> nil
            end,
            xae_t21n_bind_env(
                al_cdr(Ps),
                case (is_list(Ptys) andalso Ptys =/= []) of
                    true -> al_cdr(Ptys);
                    false -> nil
                end,
                case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
                    true -> al_put(Env, string:lowercase(al_str(al_car(P))), case al_pairp(al_cdr(P)) of
                    true -> xae_t21n_decl_ty(al_car(al_cdr(P)), Cx);
                    false -> Pty
                end);
                    false -> case (is_atom(P) andalso
                        (not (P =:= nil orelse P =:= [])) andalso
                        (not al_truthy(xae_rest_marker_p(P)))) of
                        true -> al_put(Env, string:lowercase(al_str(P)), Pty);
                        false -> Env
                    end
                end,
                Cx
            )
        end
    end.

%% Rewrites one expression (see T21A.6).
xae_t21n_ex(E, Env, Cx) ->
    case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xae_proper_list_p(E)))) of
        true -> E;
        false -> case (is_atom(al_car(E)) andalso (not al_null(al_car(E)))) of
            true -> xae_t21n_form(string:lowercase(al_str(al_car(E))), E, al_cdr(E), Env, Cx);
            false -> xae_t21n_exs(E, Env, Cx, nil)
        end
    end.

%% Rewrites every expression of a list in order.
xae_t21n_exs(Es, Env, Cx, Acc) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_t21n_exs(al_cdr(Es), Env, Cx, al_cons(xae_t21n_ex(al_car(Es), Env, Cx), Acc))
    end.

%% Dispatches one symbol-headed form: binders extend or shadow the environment, a single-parameter trait call or a
%% constrained generic call may be resolved, and every other form has its operands rewritten.
% -spec xae_t21n_form(string(), any(), any(), any(), any()) -> any().
xae_t21n_form(H, E, Args, Env, Cx) ->
    case ((H =:= "quote") orelse (H =:= "quasiquote") orelse (H =:= "__xa_vec_lit")) of
        true -> E;
        false -> case ((H =:= "let") orelse (H =:= "let*") orelse (H =:= "par-let")) of
            true -> case (is_list(Args) andalso Args =/= []) of
                true ->
                    {values, Nb, Env2} = xae_t21n_let_bnds(al_car(Args), Env, Env, (H =:= "let*"), Cx, nil),
                    [al_car(E) | al_cons(Nb, xae_t21n_exs(al_cdr(Args), Env2, Cx, nil))];
                false -> E
            end;
            false -> case ((H =:= "bind") orelse (H =:= "mv-let")) of
                true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                    true ->
                        Ptys = xae_t21n_values_tys(xae_t21n_ty(al_car(al_cdr(Args)), Env, Cx)),
                        Env2_1 = xae_t21n_bind_env(al_car(Args), Ptys, Env, Cx),
                        [al_car(E) | [al_car(Args) | al_cons(xae_t21n_ex(al_car(al_cdr(Args)), Env, Cx), xae_t21n_exs(al_cdr(al_cdr(Args)), Env2_1, Cx, nil))]];
                    false -> E
                end;
                false -> case (H =:= "lambda") of
                    true -> case (is_list(Args) andalso Args =/= []) of
                        true ->
                            Env2_2 = xae_t21n_param_env(al_car(Args), Env, Cx),
                            After = al_cdr(Args),
                            [al_car(E) | al_cons(al_car(Args), case (al_truthy(xae_return_arrow_p(After)) andalso al_pairp(al_cdr(After))) of
    true -> [al_car(After) | al_cons(al_car(al_cdr(After)), xae_t21n_exs(al_cdr(al_cdr(After)), Env2_2, Cx, nil))];
    false -> xae_t21n_exs(After, Env2_2, Cx, nil)
end)];
                        false -> E
                    end;
                    false -> case (H =:= "match") of
                        true -> case (is_list(Args) andalso Args =/= []) of
                            true -> [al_car(E) | al_cons(xae_t21n_ex(al_car(Args), Env, Cx), xae_t21n_cls(al_cdr(Args), Env, Cx, pat, xae_t21n_ty(al_car(Args), Env, Cx), nil))];
                            false -> E
                        end;
                        false -> case (H =:= "recv-match") of
                            true -> al_cons(al_car(E), xae_t21n_cls(Args, Env, Cx, pat, nil, nil));
                            false -> case (H =:= "case") of
                                true -> case (is_list(Args) andalso Args =/= []) of
                                    true -> [al_car(E) | al_cons(xae_t21n_ex(al_car(Args), Env, Cx), xae_t21n_cls(al_cdr(Args), Env, Cx, key, nil, nil))];
                                    false -> E
                                end;
                                false -> case (H =:= "cond") of
                                    true -> al_cons(al_car(E), xae_t21n_cls(Args, Env, Cx, 'cond', nil, nil));
                                    false -> case ((H =:= "if-some") orelse (H =:= "when-some")) of
                                        true -> xae_t21n_some(E, Args, Env, Cx);
                                        false -> case ((H =:= "if-match") orelse (H =:= "when-match")) of
                                            true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                true ->
                                                    Env2_3 = xae_t21n_pat_env(al_car(Args), xae_t21n_ty(al_car(al_cdr(Args)), Env, Cx), Env, Cx),
                                                    [al_car(E) | [al_car(Args) | al_cons(xae_t21n_ex(al_car(al_cdr(Args)), Env, Cx), case ((H =:= "if-match") andalso al_pairp(al_cdr(al_cdr(Args)))) of
    true -> al_cons(xae_t21n_ex(al_nth(2, Args), Env2_3, Cx), xae_t21n_exs(al_cdr(al_cdr(al_cdr(Args))), Env, Cx, nil));
    false -> xae_t21n_exs(al_cdr(al_cdr(Args)), Env2_3, Cx, nil)
end)]];
                                                false -> E
                                            end;
                                            false -> case (H =:= "->>") of
                                                true -> case (is_list(Args) andalso Args =/= []) of
                                                    true -> [al_car(E) | al_cons(xae_t21n_ex(al_car(Args), Env, Cx), xae_t21n_steps(al_cdr(Args), xae_t21n_ty(al_car(Args), Env, Cx), Env, Cx, nil))];
                                                    false -> E
                                                end;
                                                false -> case (H =:= "pack-dyn") of
                                                    true -> xae_t21n_pack(E, Args, Env, Cx);
                                                    false -> case maps:is_key(H, Env) of
                                                        true -> al_cons(al_car(E), xae_t21n_exs(Args, Env, Cx, nil));
                                                        false -> case al_truthy(xae_t21n_sp_method_p(H, Cx)) of
                                                            true -> xae_t21n_tcall(E, Args, Env, Cx);
                                                            false -> case maps:is_key(H, al_at(Cx, 2)) of
                                                                true -> xae_t21n_gcall(H, E, Args, Env, Cx);
                                                                false -> al_cons(al_car(E), xae_t21n_exs(Args, Env, Cx, nil))
                                                            end
                                                        end
                                                    end
                                                end
                                            end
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

%% Rewrites `let`/`let*`/`par-let` bindings, returning `(values bindings body-env)`; a typed binder takes its declared
%% type and an untyped one the static type of its (unrewritten) initializer.
% -spec xae_t21n_let_bnds(any(), any(), any(), boolean(), any(), any()) -> any().
xae_t21n_let_bnds(Bnds, Outer, Cur, IsStar, Cx, Acc) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> {values, lists:reverse(Acc), Cur};
        false ->
            B = al_car(Bnds),
            Renv = case al_truthy(IsStar) of
                true -> Cur;
                false -> Outer
            end,
            case ((is_list(B) andalso B =/= []) andalso
                al_pairp(al_cdr(B)) andalso
                al_pairp(al_car(B)) andalso
                is_atom(al_car(al_car(B))) andalso
                (not al_null(al_car(al_car(B))))) of
                true -> xae_t21n_let_bnds(
                    al_cdr(Bnds),
                    Outer,
                    al_put(Cur, string:lowercase(al_str(al_car(al_car(B)))), case al_pairp(al_cdr(al_car(B))) of
                        true -> xae_t21n_decl_ty(al_car(al_cdr(al_car(B))), Cx);
                        false -> nil
                    end),
                    IsStar,
                    Cx,
                    al_cons(al_cons(al_car(B), xae_t21n_exs(al_cdr(B), Renv, Cx, nil)), Acc)
                );
                false -> case ((is_list(B) andalso B =/= []) andalso
                    al_pairp(al_cdr(B)) andalso
                    is_atom(al_car(B)) andalso
                    (not al_null(al_car(B)))) of
                    true -> xae_t21n_let_bnds(
                        al_cdr(Bnds),
                        Outer,
                        al_put(Cur, string:lowercase(al_str(al_car(B))), xae_t21n_ty(al_car(al_cdr(B)), Renv, Cx)),
                        IsStar,
                        Cx,
                        al_cons(al_cons(al_car(B), xae_t21n_exs(al_cdr(B), Renv, Cx, nil)), Acc)
                    );
                    false -> case ((is_list(B) andalso B =/= []) andalso is_atom(al_car(B)) andalso (not al_null(al_car(B)))) of
                        true -> xae_t21n_let_bnds(
                            al_cdr(Bnds),
                            Outer,
                            al_put(Cur, string:lowercase(al_str(al_car(B))), nil),
                            IsStar,
                            Cx,
                            al_cons(B, Acc)
                        );
                        false -> case (is_atom(B) andalso (not (B =:= nil orelse B =:= []))) of
                            true -> xae_t21n_let_bnds(
                                al_cdr(Bnds),
                                Outer,
                                al_put(Cur, string:lowercase(al_str(B)), nil),
                                IsStar,
                                Cx,
                                al_cons(B, Acc)
                            );
                            false -> xae_t21n_let_bnds(al_cdr(Bnds), Outer, Cur, IsStar, Cx, al_cons(B, Acc))
                        end
                    end
                end
            end
    end.

%% Normalizes newly bound raw surface types in `env1` (differing from `env0`) under `cx`.
% local
xae_t21n_norm_env(Ks, Env0, Env1, Cx, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            V = maps:get(K, Env1, nil),
            xae_t21n_norm_env(
                al_cdr(Ks),
                Env0,
                Env1,
                Cx,
                case ((not (V =:= nil orelse V =:= [])) andalso
                    (not (maps:is_key(K, Env0) andalso (maps:get(K, Env0, nil) =:= V)))) of
                    true -> al_put(Acc, K, xae_t21n_decl_ty(V, Cx));
                    false -> Acc
                end
            )
    end.

%% Binds pattern variables of `pat` against normalized scrutinee type `scr-ty` under `cx`.
% local
xae_t21n_pat_env(Pat, ScrTy, Env, Cx) ->
    Env1 = xae_t15_bind_pat_env(Pat, ScrTy, Env, al_at(Cx, 0)),
    xae_t21n_norm_env(maps:keys(Env1), Env, Env1, Cx, Env1).

%% Rewrites `match`/`recv-match` (`'pat`: pattern variables bind from `scr-ty`), `case` (`'key`: datum keys kept) or `cond`
%% (`'cond`: every element rewritten) clauses.
% -spec xae_t21n_cls(any(), any(), any(), atom(), any(), any()) -> any().
xae_t21n_cls(Cls, Env, Cx, Mode, ScrTy, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Cl = al_car(Cls),
            xae_t21n_cls(
                al_cdr(Cls),
                Env,
                Cx,
                Mode,
                ScrTy,
                al_cons(case (not (is_list(Cl) andalso Cl =/= [])) of
                    true -> Cl;
                    false -> case (Mode =:= 'cond') of
                        true -> xae_t21n_exs(Cl, Env, Cx, nil);
                        false -> case (Mode =:= key) of
                            true -> al_cons(al_car(Cl), xae_t21n_exs(al_cdr(Cl), Env, Cx, nil));
                            false -> al_cons(al_car(Cl), xae_t21n_exs(al_cdr(Cl), xae_t21n_pat_env(al_car(Cl), ScrTy, Env, Cx), Cx, nil))
                        end
                    end
                end, Acc)
            )
    end.

%% Rewrites `(if-some (x e) then [else])` / `(when-some ((x e) ...) body ...)`: binders unwrap `(? T) -> T` sequentially.
xae_t21n_some(E, Args, Env, Cx) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_car(Args)))) of
        true -> al_cons(al_car(E), xae_t21n_exs(Args, Env, Cx, nil));
        false ->
            Spec = al_car(Args),
            Single = ((is_atom(al_car(Spec)) andalso (not al_null(al_car(Spec)))) orelse
                (al_pairp(al_car(Spec)) andalso
                    is_atom(al_car(al_car(Spec))) andalso
                    al_pairp(al_cdr(al_car(Spec))) andalso
                    al_null(al_cdr(al_cdr(al_car(Spec)))) andalso
                    al_pairp(al_cdr(Spec)) andalso
                    al_null(al_cdr(al_cdr(Spec))))),
            Bs = case al_truthy(Single) of
                true -> [Spec];
                false -> Spec
            end,
            {values, Nbs, Env2} = xae_t21n_some_bnds(Bs, Env, Cx, nil),
            Nspec = case al_truthy(Single) of
                true -> al_car(Nbs);
                false -> Nbs
            end,
            case ((string:lowercase(al_str(al_car(E))) =:= "if-some") andalso al_pairp(al_cdr(Args))) of
                true -> [al_car(E) | [Nspec | al_cons(xae_t21n_ex(al_car(al_cdr(Args)), Env2, Cx), xae_t21n_exs(al_cdr(al_cdr(Args)), Env, Cx, nil))]];
                false -> [al_car(E) | al_cons(Nspec, xae_t21n_exs(al_cdr(Args), Env2, Cx, nil))]
            end
    end.

%% Rewrites `if-some`/`when-some` bindings sequentially while extending `env` with declared or unwrapped `(? T)` types.
xae_t21n_some_bnds(Bs, Env, Cx, Acc) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> {values, lists:reverse(Acc), Env};
        false ->
            B = al_car(Bs),
            case (not ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)))) of
                true -> xae_t21n_some_bnds(al_cdr(Bs), Env, Cx, al_cons(B, Acc));
                false ->
                    Lhs = al_car(B),
                    Rhs = al_car(al_cdr(B)),
                    Nrhs = xae_t21n_exs(al_cdr(B), Env, Cx, nil),
                    Env2 = case ((is_list(Lhs) andalso Lhs =/= []) andalso
                        is_atom(al_car(Lhs)) andalso
                        (not al_null(al_car(Lhs))) andalso
                        al_pairp(al_cdr(Lhs))) of
                        true -> al_put(Env, string:lowercase(al_str(al_car(Lhs))), xae_t21n_decl_ty(al_car(al_cdr(Lhs)), Cx));
                        false -> case (is_atom(Lhs) andalso (not (Lhs =:= nil orelse Lhs =:= []))) of
                            true -> Rty = xae_t21n_ty(Rhs, Env, Cx),
                            Uty = xae_t15_unwrap_opt_ty(Rty, al_at(al_at(Cx, 0), 0), 0),
                            al_put(Env, string:lowercase(al_str(Lhs)), case (Uty =:= nil orelse Uty =:= []) of
    true -> nil;
    false -> xae_t21n_decl_ty(Uty, Cx)
end);
                            false -> Env
                        end
                    end,
                    xae_t21n_some_bnds(al_cdr(Bs), Env2, Cx, al_cons(al_cons(Lhs, Nrhs), Acc))
            end
    end.

%% True when `h` names a method of a declared single-parameter trait.
% -spec xae_t21n_sp_method_p(string(), any()) -> boolean().
xae_t21n_sp_method_p(H, Cx) ->
    T15 = al_at(Cx, 0),
    Msig = maps:get(H, al_at(T15, 3), nil),
    Tr = case (Msig =:= nil orelse Msig =:= []) of
        true -> nil;
        false -> maps:get(al_at(Msig, 0), al_at(T15, 1), nil)
    end,
    ((not (Tr =:= nil orelse Tr =:= [])) andalso
        al_pairp(al_at(Tr, 1)) andalso
        al_null(al_cdr(al_at(Tr, 1)))).

%% Index of the first parameter declared with the trait's own type variable `tp` (the dispatch receiver), or -1.
% -spec xae_t21n_self_idx(any(), string(), integer()) -> integer().
xae_t21n_self_idx(Ptys, Tp, I) ->
    case (not (is_list(Ptys) andalso Ptys =/= [])) of
        true -> -1;
        false -> case (is_atom(al_car(Ptys)) andalso
            (not al_null(al_car(Ptys))) andalso
            (string:lowercase(al_str(al_car(Ptys))) =:= Tp)) of
            true -> I;
            false -> xae_t21n_self_idx(al_cdr(Ptys), Tp, al_wrap((I + 1)))
        end
    end.

%% Rewrites a single-parameter trait call `(m arg ...)`: the receiver's static type picks the impl closure (or a
%% parameterized-impl specialization) the compiler would call; an unresolved receiver keeps run-time dispatch.
xae_t21n_tcall(E, Args, Env, Cx) ->
    T15 = al_at(Cx, 0),
    Msig = maps:get(string:lowercase(al_str(al_car(E))), al_at(T15, 3), nil),
    Tnm = al_at(Msig, 0),
    Tp = string:lowercase(al_str(al_car(al_at(maps:get(Tnm, al_at(T15, 1), nil), 1)))),
    Ptys = al_at(Msig, 2),
    Sargs = xae_t21n_exs(Args, Env, Cx, nil),
    Si = xae_t21n_self_idx(Ptys, Tp, 0),
    case ((Si < 0) orelse
        (not (xae_proper_list_len_loop(Args, 0) =:= xae_proper_list_len_loop(Ptys, 0)))) of
        true -> al_cons(al_car(E), Sargs);
        false ->
            Hit = xae_t21n_disp(Tnm, al_at(Msig, 1), xae_t21n_ty(al_nth(Si, Args), Env, Cx), Cx),
            al_cons(case (Hit =:= nil orelse Hit =:= []) of
    true -> al_car(E);
    false -> Hit
end, Sargs)
    end.

%% True when trait `tnm` has a concrete (non-parameterized) impl registered under key `k`.
% -spec xae_t21n_conc_impl_p(string(), string(), any()) -> boolean().
xae_t21n_conc_impl_p(Tnm, K, Entries) ->
    case (not (is_list(Entries) andalso Entries =/= [])) of
        true -> nil;
        false -> case ((al_at(al_car(Entries), 0) =:= K) andalso (not al_truthy(al_at(al_car(Entries), 2)))) of
            true -> true;
            false -> xae_t21n_conc_impl_p(Tnm, K, al_cdr(Entries))
        end
    end.

%% Callee symbol of trait method `m` of `tnm` at static receiver type `d`: the newtype's impl closure (a missing impl
%% is the compiler's type error), a specialization of a parameterized impl whose binding mentions an erased head or
%% whose constructor is one (a generic newtype or `?`, so even an inherited default method body resolves at the
%% receiver's type), that impl's closure when the method has no template, or nil to keep run-time dispatch. A
%% structured `d` that mentions an erased head is first checked as the compiler checks the call (xae-t21n-chk-call),
%% since the erased value can no longer show its elements, and one inside a template as the compiler's check copy
%% does (xae-t21n-chk-entail).
% -spec xae_t21n_disp(string(), string(), any(), any()) -> any().
xae_t21n_disp(Tnm, M, D, Cx) ->
    _Ab = case al_truthy(xae_t21n_abs_ment_p(D, Cx)) of
        true -> xae_t21n_chk_entail(Tnm, D, Cx);
        false -> true
    end,
    case (is_atom(D) andalso
        (not (D =:= nil orelse D =:= [])) andalso
        maps:is_key(al_str(D), al_at(Cx, 1))) of
        true -> case al_truthy(xae_t21n_conc_impl_p(Tnm, al_str(D), al_map_get_or(al_at(al_at(Cx, 0), 2), Tnm, nil))) of
            true -> xae_impl_fn_sym(Tnm, al_str(D), M);
            false -> xae_raise(("Type error: type " ++ al_str(D) ++ " does not implement trait " ++ Tnm ++ " (calling trait method " ++ M ++ ")"))
        end;
        false -> case ((is_list(D) andalso D =/= []) andalso is_atom(al_car(D)) andalso (not al_null(al_car(D)))) of
            true -> Hn = al_str(al_car(D)),
            Bi = maps:get((Tnm ++ "|" ++ Hn), al_at(Cx, 3), nil),
            _Ck = case al_truthy(xae_t21n_chk_p(D, Tnm, Cx)) of
                true -> xae_t21n_chk_call(Tnm, D, Cx);
                false -> true
            end,
            case (Bi =:= nil orelse Bi =:= []) of
                true -> nil;
                false ->
                    {values, Ok, B} = xae_t21n_tg_bind(Bi, D, Cx),
                    Bl = xae_t21n_binds_list(al_at(Bi, 0), B, nil),
                    case ((not al_truthy(Ok)) orelse (Bl =:= nil orelse Bl =:= [])) of
                        true -> nil;
                        false -> case ((al_truthy(xae_t21n_ment_p(Bl, al_at(Cx, 1))) orelse maps:is_key(Hn, al_at(Cx, 1))) andalso
                            (not al_null(xae_t21n_bdef(Bi, Tnm, M, Cx)))) of
                            true -> al_sym(xae_t21n_spec_name("b", (Tnm ++ " " ++ Hn ++ " " ++ M), Bl));
                            false -> case maps:is_key(Hn, al_at(Cx, 1)) of
                                true -> xae_impl_fn_sym(Tnm, Hn, M);
                                false -> nil
                            end
                        end
                    end
            end;
            false -> nil
        end
    end.

%% True when static type `d` is one whose constraints for trait `tn` the static pass checks: it mentions an erased head
%% (a run-time element check cannot see it) or a type variable of the enclosing unconstrained generic (which implements
%% nothing, as in the compiler), has a shape the checks judge (xae-t21n-known-ty-p) and is no `dyn` type (a call on one
%% dispatches through its vtable).
% -spec xae_t21n_chk_p(any(), string(), any()) -> boolean().
xae_t21n_chk_p(D, Tn, Cx) ->
    case (not (D =:= nil orelse D =:= [])) of
        true ->
            case (al_truthy(xae_t21n_ment_p(D, al_at(Cx, 1))) orelse al_truthy(xae_t21n_open_p(D, al_at(Cx, 5)))) of
                true ->
                    case al_truthy(xae_t21n_known_ty_p(D, Tn, Cx)) of
                        true ->
                            (not ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= dyn)));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when normalized type `ty` is one the static checks for trait `tn` judge as the compiler does: every constructor
%% application `(ctor arg ...)` (Alien has no higher-kinded type variables, so `fn`, option, tuple, record, `dyn` and
%% `future` types are concrete too), a declared newtype, primitive, struct or data name, a type with an impl of `tn` at
%% its key, a built-in type name (xae-t21n-builtin-ty-p), or a type variable of the enclosing unconstrained generic.
%% Only nil (unknown) and the type variables of a constrained generic or impl (covered by their declared bounds) are
%% left to run-time dispatch.
% -spec xae_t21n_known_ty_p(any(), string(), any()) -> boolean().
xae_t21n_known_ty_p(Ty, Tn, Cx) ->
    case (is_list(Ty) andalso Ty =/= []) of
        true -> case is_atom(al_car(Ty)) of
            true ->
                case (not al_null(al_car(Ty))) of true -> xae_proper_list_p(Ty); false -> nil end;
            false -> nil
        end;
        false -> case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
            true -> H = al_str(Ty),
            case maps:is_key(H, al_at(Cx, 1)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xae_impl_target_ok_p(H, al_at(al_at(Cx, 0), 0)) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xae_t21n_conc_impl_p(Tn, H, al_map_get_or(al_at(al_at(Cx, 0), 2), Tn, nil)) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case xae_t21n_builtin_ty_p(H) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            maps:is_key(H, al_at(Cx, 5))
                                    end
                            end
                    end
            end;
            false -> nil
        end
    end.

%% True for a bare built-in type name, including the compiler's `| dyn:<trait>|` nominal. None is an impl target (an
%% impl targets a primitive, struct or data name), so such a type implements no trait, as in the compiler.
% -spec xae_t21n_builtin_ty_p(string()) -> boolean().
xae_t21n_builtin_ty_p(H) ->
    case xae_str_pfx_p(H, " dyn:") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xae_str_pfx_p(H, "__struct_ dyn:") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    (not al_null(member(
    H,
    [
        "any",
        "list",
        "vec",
        "pvec",
        "map",
        "pair",
        "fn",
        "function",
        "tuple",
        "record",
        "future",
        "chan",
        "ref",
        "pid",
        "slice",
        "strbuf",
        "bytes",
        "i64-vec",
        "f64-vec",
        "i32-vec",
        "f32-vec",
        "u8-vec"
    ]
)))
            end
    end.

%% True when normalized type `ty` has an impl of trait `tn` as the compiler's `xa-tr-has-impl-p` resolves one: a
%% concrete impl at its key, or the parameterized impl of its constructor whose every constraint holds at the types its
%% target binds (xae-t21n-cs-ok-p, one level deeper); past the compiler's depth cap (16) it has none, and neither has a
%% type variable of the enclosing unconstrained generic. A type the static pass cannot judge (xae-t21n-known-ty-p)
%% passes and is left to run-time dispatch.
% -spec xae_t21n_impl_ok_p(string(), any(), any(), integer()) -> boolean().
xae_t21n_impl_ok_p(Tn, Ty, Cx, D) ->
    Ents = al_map_get_or(al_at(al_at(Cx, 0), 2), Tn, nil),
    case (D > 16) of
        true -> nil;
        false -> case (not al_truthy(xae_t21n_known_ty_p(Ty, Tn, Cx))) of
            true -> true;
            false -> case is_atom(Ty) of
                true -> case (not maps:is_key(al_str(Ty), al_at(Cx, 5))) of
                    true ->
                        xae_t21n_conc_impl_p(Tn, al_str(Ty), Ents);
                    false -> nil
                end;
                false -> case al_truthy(xae_t21n_conc_impl_p(Tn, al_str(al_car(Ty)), Ents)) of
                    true -> true;
                    false -> Bi = maps:get((Tn ++ "|" ++ al_str(al_car(Ty))), al_at(Cx, 3), nil),
                    case (not (Bi =:= nil orelse Bi =:= [])) of
                        true ->
                            begin
                                {values, Ok, Bm} = xae_t21n_tg_bind(Bi, Ty, Cx),
                                case al_truthy(Ok) of
                                    true ->
                                        xae_t21n_cs_ok_p(al_at(Bi, 4), Bm, Cx, al_wrap((D + 1)), nil);
                                    false -> nil
                                end
                            end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Binding of the type parameters of parameterized impl `bi` at normalized type `ty`, as the compiler's
%% `xa-tr-has-pimpl-p` zips a target `(ctor p ...)` of distinct parameters with the type's arguments, so a parameter at
%% an `any` argument binds `any` (the pattern matcher leaves it unbound, which would skip its constraints). Any other
%% target shape goes through the pattern matcher. Returns `(values ok binding)`.
xae_t21n_tg_bind(Bi, Ty, Cx) ->
    Tg = al_car(al_at(Bi, 1)),
    case ((is_list(Tg) andalso Tg =/= []) andalso
        al_truthy(xae_proper_list_p(Ty)) andalso
        al_truthy(xae_t21n_dist_tps_p(al_cdr(Tg), al_at(Bi, 3), #{})) andalso
        (xae_proper_list_len_loop(al_cdr(Tg), 0) =:= xae_proper_list_len_loop(al_cdr(Ty), 0))) of
        true -> {values, true, xae_t21n_zip(al_cdr(Tg), al_cdr(Ty), #{})};
        false -> xae_t15_match_ty_list(al_at(Bi, 1), [Ty], al_at(Bi, 3), al_at(al_at(Cx, 0), 0), #{})
    end.

%% True when `xs` is a proper list of distinct type parameters of `tpset` (`seen` those already met).
% -spec xae_t21n_dist_tps_p(any(), any(), any()) -> boolean().
xae_t21n_dist_tps_p(Xs, Tpset, Seen) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not ((is_list(Xs) andalso Xs =/= []) andalso is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs))))) of
            true -> nil;
            false -> S = string:lowercase(al_str(al_car(Xs))),
            case maps:is_key(S, Tpset) of
                true ->
                    case (not maps:is_key(S, Seen)) of
                        true ->
                            xae_t21n_dist_tps_p(al_cdr(Xs), Tpset, al_put(Seen, S, true));
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% True when every constraint of a parameterized impl's raw constraint list `cs` holds at binding `bm` (type-parameter
%% name to normalized type) at depth `d` (xae-t21n-impl-ok-p, through xae-t21n-cs-walk). With `raise-p` a failing trait
%% raises the compiler's element diagnostic (xae-t21n-no-impl) instead.
% -spec xae_t21n_cs_ok_p(any(), any(), any(), integer(), boolean()) -> boolean().
xae_t21n_cs_ok_p(Cs, Bm, Cx, D, RaiseP) ->
    xae_t21n_cs_walk(Cs, Bm, fun(Trs, Bt) -> xae_t21n_trs_ok_p(Trs, Bt, Cx, D, RaiseP) end).

%% Walks a parameterized impl's raw constraint list `cs` at binding `bm` (type-parameter name to normalized type),
%% calling `chk` with each trait list and the type it constrains: each inline `(tp Trait ...)` and, after `:where`,
%% each constraint `(Trait T)` on one type `T` with the impl's parameters substituted (multi-parameter and equality
%% constraints are left to the impl's own checks). True when every call is.
% -spec xae_t21n_cs_walk(any(), any(), any()) -> boolean().
xae_t21n_cs_walk(Cs, Bm, Chk) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> true;
        false -> case (is_atom(al_car(Cs)) andalso
            (not al_null(al_car(Cs))) andalso
            (string:lowercase(al_str(al_car(Cs))) =:= ":where")) of
            true -> xae_t21n_wcs_walk(al_cdr(Cs), Bm, Chk);
            false -> case (al_pairp(al_car(Cs)) andalso
                is_atom(al_car(al_car(Cs))) andalso
                (not al_null(al_car(al_car(Cs))))) of
                true -> case al_truthy(Chk(al_cdr(al_car(Cs)), al_map_get_or(Bm, string:lowercase(al_str(al_car(al_car(Cs)))), nil))) of
                    true ->
                        xae_t21n_cs_walk(al_cdr(Cs), Bm, Chk);
                    false -> nil
                end;
                false -> xae_t21n_cs_walk(al_cdr(Cs), Bm, Chk)
            end
        end
    end.

%% xae-t21n-cs-walk over the constraints `ws` of a `:where` tail.
% -spec xae_t21n_wcs_walk(any(), any(), any()) -> boolean().
xae_t21n_wcs_walk(Ws, Bm, Chk) ->
    case (not (is_list(Ws) andalso Ws =/= [])) of
        true -> true;
        false ->
            W = al_car(Ws),
            Ta = case ((is_list(W) andalso W =/= []) andalso
                al_truthy(xae_proper_list_p(W)) andalso
                is_atom(al_car(W)) andalso
                (not al_null(al_car(W))) andalso
                (not (al_str(al_car(W)) =:= "="))) of
                true -> xae_t18b_strip_eff_args(al_cdr(W));
                false -> nil
            end,
            case ((not ((is_list(Ta) andalso Ta =/= []) andalso al_null(al_cdr(Ta)))) orelse
                al_truthy(Chk([al_car(W)], xae_t21n_norm(xae_t15_subst_many(al_car(Ta), Bm))))) of
                true ->
                    xae_t21n_wcs_walk(al_cdr(Ws), Bm, Chk);
                false -> nil
            end
    end.

%% True when every trait named in `trs` (symbols or lowercase strings; effect names skipped, xae-t21n-tr-name) has an
%% impl at bound type `bt` (xae-t21n-impl-ok-p at depth `d`); with `raise-p` a missing one raises the compiler's element
%% diagnostic.
% -spec xae_t21n_trs_ok_p(any(), any(), any(), integer(), boolean()) -> boolean().
xae_t21n_trs_ok_p(Trs, Bt, Cx, D, RaiseP) ->
    case (not (is_list(Trs) andalso Trs =/= [])) of
        true -> true;
        false ->
            Tn = xae_t21n_tr_name(al_car(Trs)),
            case ((Tn =:= "") orelse al_truthy(xae_t21n_impl_ok_p(Tn, Bt, Cx, D))) of
                true -> xae_t21n_trs_ok_p(al_cdr(Trs), Bt, Cx, D, RaiseP);
                false -> case al_truthy(RaiseP) of
                    true -> xae_t21n_no_impl(Bt, Tn);
                    false -> nil
                end
            end
    end.

%% Raises the compiler's diagnostic for type `ty` lacking an impl of trait `tn`, spelled as the compiler shows it: a
%% type name as itself, any other type as its s-expression, each plain `(dyn T)` as the nominal `| dyn:t|`.
% -spec xae_t21n_no_impl(any(), string()) -> boolean().
xae_t21n_no_impl(Ty, Tn) ->
    Dt = xae_t21n_disp_ty(Ty),
    xae_raise(
        ("Type error: type " ++ string:lowercase(case is_atom(Dt) of
            true -> al_str(Dt);
            false -> xae_format_sexp(Dt)
        end) ++ " does not implement trait " ++ Tn)
    ).

%% Normalized type `ty` with each `(dyn T)` of a plain trait name `T` replaced by the compiler's nominal `| dyn:t|`.
xae_t21n_disp_ty(Ty) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        (al_car(Ty) =:= dyn) andalso
        al_pairp(al_cdr(Ty)) andalso
        al_null(al_cdr(al_cdr(Ty))) andalso
        is_atom(al_car(al_cdr(Ty))) andalso
        (not al_null(al_car(al_cdr(Ty))))) of
        true -> al_sym((" dyn:" ++ xae_t18b_dyn_nom(al_str(al_car(al_cdr(Ty))))));
        false -> case (is_list(Ty) andalso Ty =/= []) of
            true -> al_cons(xae_t21n_disp_ty(al_car(Ty)), xae_t21n_disp_ty(al_cdr(Ty)));
            false -> Ty
        end
    end.

%% Checks a call of a method of trait `tn` at static receiver type `d` = `(ctor arg ...)` as the compiler's
%% `xa-tr-rw-bmethod` does: a concrete impl over the constructor needs nothing more; else the constructor's
%% parameterized impl must match `d`, every constraint must hold at the types its target binds (the diagnostic names the
%% element type), and every supertrait of `tn` must have an impl at `d` (`xa-tr-chk-conc-supers`). Raises the
%% compiler's type error.
% -spec xae_t21n_chk_call(string(), any(), any()) -> boolean().
xae_t21n_chk_call(Tn, D, Cx) ->
    Hn = al_str(al_car(D)),
    case al_truthy(xae_t21n_conc_impl_p(Tn, Hn, al_map_get_or(al_at(al_at(Cx, 0), 2), Tn, nil))) of
        true -> true;
        false ->
            Bi = maps:get((Tn ++ "|" ++ Hn), al_at(Cx, 3), nil),
            case (Bi =:= nil orelse Bi =:= []) of
                true -> xae_t21n_no_impl(D, Tn);
                false ->
                    {values, Ok, Bm} = xae_t21n_tg_bind(Bi, D, Cx),
                    case (not al_truthy(Ok)) of
                        true -> xae_t21n_no_impl(D, Tn);
                        false ->
                            case al_truthy(xae_t21n_cs_ok_p(al_at(Bi, 4), Bm, Cx, 0, true)) of
                                true ->
                                    xae_t21n_sups_ok_p(xae_t21n_all_sups(Tn, Cx), D, Tn, Cx);
                                false -> nil
                            end
                    end
            end
    end.

%% Requires an impl at `d` of every supertrait in `ss` of trait `tn`, raising the compiler's supertrait diagnostic.
% -spec xae_t21n_sups_ok_p(any(), any(), string(), any()) -> boolean().
xae_t21n_sups_ok_p(Ss, D, Tn, Cx) ->
    case (not (is_list(Ss) andalso Ss =/= [])) of
        true -> true;
        false -> case al_truthy(xae_t21n_impl_ok_p(al_car(Ss), D, Cx, 0)) of
            true -> xae_t21n_sups_ok_p(al_cdr(Ss), D, Tn, Cx);
            false -> xae_raise(("Type error: type " ++ string:lowercase(xae_format_sexp(D)) ++ " must implement supertrait " ++ al_car(Ss) ++ " required by " ++ Tn))
        end
    end.

%% Every supertrait of trait `tn`, transitively and once each (`tn` excluded), by lowercase name.
% -spec xae_t21n_all_sups(string(), any()) -> any().
xae_t21n_all_sups(Tn, Cx) ->
    xae_t21n_sups_walk(xae_t21n_sup_list(Tn, Cx), Cx, al_put(#{}, Tn, true), nil).

%% Lowercase names of the direct supertraits of trait `tn` (nil for an unknown trait).
% -spec xae_t21n_sup_list(string(), any()) -> any().
xae_t21n_sup_list(Tn, Cx) ->
    Tr = maps:get(Tn, al_at(al_at(Cx, 0), 1), nil),
    case (Tr =:= nil orelse Tr =:= []) of
        true -> nil;
        false -> xae_t21n_sup_names(al_at(Tr, 3), nil)
    end.

%% Breadth-first walk of supertrait work list `wl` (`vis` the traits seen), accumulating each new trait in `acc`.
xae_t21n_sups_walk(Wl, Cx, Vis, Acc) ->
    case (not (is_list(Wl) andalso Wl =/= [])) of
        true -> lists:reverse(Acc);
        false -> case maps:is_key(al_car(Wl), Vis) of
            true -> xae_t21n_sups_walk(al_cdr(Wl), Cx, Vis, Acc);
            false -> xae_t21n_sups_walk(
                (al_cdr(Wl) ++ xae_t21n_sup_list(al_car(Wl), Cx)),
                Cx,
                al_put(Vis, al_car(Wl), true),
                al_cons(al_car(Wl), Acc)
            )
        end
    end.

%% Checks a `pack-dyn` for trait `tn` at static type `d` as compiled code does: `d` must have an impl of `tn`
%% (xae-t21n-impl-ok-p, the compiler's `xa-trmp-has-impl-p`), and a structured `d` must pass the call check of `tn` and
%% of every supertrait (xae-t21n-chk-call), whose methods its vtable slots instantiate at `d`.
% -spec xae_t21n_chk_pack(string(), any(), any()) -> boolean().
xae_t21n_chk_pack(Tn, D, Cx) ->
    case (not al_truthy(xae_t21n_impl_ok_p(Tn, D, Cx, 0))) of
        true -> xae_t21n_no_impl(D, Tn);
        false -> case (is_list(D) andalso D =/= []) of
            true -> xae_t21n_chk_calls(al_cons(Tn, xae_t21n_all_sups(Tn, Cx)), D, Cx);
            false -> true
        end
    end.

%% xae-t21n-chk-call of each trait of `trs` at `d`.
% -spec xae_t21n_chk_calls(any(), any(), any()) -> boolean().
xae_t21n_chk_calls(Trs, D, Cx) ->
    case (not (is_list(Trs) andalso Trs =/= [])) of
        true -> true;
        false ->
            case al_truthy(xae_t21n_chk_call(al_car(Trs), D, Cx)) of
                true ->
                    xae_t21n_chk_calls(al_cdr(Trs), D, Cx);
                false -> nil
            end
    end.

%% True when static type `d` mentions a type variable of the template being rewritten (context slot 6).
% -spec xae_t21n_abs_ment_p(any(), any()) -> boolean().
xae_t21n_abs_ment_p(D, Cx) ->
    case (not al_null(al_at(Cx, 6))) of
        true ->
            xae_t21n_open_p(D, al_at(al_at(Cx, 6), 1));
        false -> nil
    end.

%% Checks a call of a method of trait `tn` at receiver `d` over the template's own type variables as the compiler's
%% check copy does: first resolves `:where` projection equalities `(= (Assoc a) Ty)`, accepts `(dyn ...)` vtable
%% receivers, and otherwise verifies type-variable bounds or parameterized-impl entailment. Raises the compiler's error.
% -spec xae_t21n_chk_entail(string(), any(), any()) -> boolean().
xae_t21n_chk_entail(Tn, D0, Cx) ->
    Eqs = case ((not al_null(al_at(Cx, 6))) andalso (al_len(al_at(Cx, 6)) > 3)) of
        true -> al_at(al_at(Cx, 6), 3);
        false -> #{}
    end,
    Dk = case (is_list(D0) andalso D0 =/= []) of
        true -> string:lowercase(xae_format_sexp(D0));
        false -> ""
    end,
    D = case ((not (Dk =:= "")) andalso maps:is_key(Dk, Eqs)) of
        true -> maps:get(Dk, Eqs, nil);
        false -> D0
    end,
    case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= dyn)) of
        true -> true;
        false -> case is_atom(D) of
            true -> xae_t21n_ent_trs([Tn], D, Cx);
            false -> case (not (is_atom(al_car(D)) andalso (not al_null(al_car(D))) andalso al_truthy(xae_proper_list_p(D)))) of
                true -> true;
                false -> case al_truthy(xae_t21n_conc_impl_p(Tn, al_str(al_car(D)), al_map_get_or(al_at(al_at(Cx, 0), 2), Tn, nil))) of
                    true -> true;
                    false -> Bi = maps:get((Tn ++ "|" ++ al_str(al_car(D))), al_at(Cx, 3), nil),
                    case (Bi =:= nil orelse Bi =:= []) of
                        true -> xae_t21n_no_impl(D, Tn);
                        false ->
                            {values, Ok, Bm} = xae_t21n_tg_bind(Bi, D, Cx),
                            case al_truthy(Ok) of
                                true -> xae_t21n_cs_walk(al_at(Bi, 4), Bm, fun(Trs, Bt) -> xae_t21n_ent_trs(Trs, Bt, Cx) end);
                                false -> xae_t21n_no_impl(D, Tn)
                            end
                    end
                end
            end
        end
    end.

%% Entailment of the traits `trs` at type `bt` inside a template, as the compiler's `xa-tr-chk-entail` judges an element
%% binding there: a type variable of the template must carry each trait among its bounds, a named type must implement
%% it (xae-t21n-impl-ok-p) and a constructor type needs a parameterized impl of it over its constructor (whose own
%% element constraints are checked where an instance is built). Raises the compiler's error for the first that fails.
% -spec xae_t21n_ent_trs(any(), any(), any()) -> boolean().
xae_t21n_ent_trs(Trs, Bt, Cx) ->
    case (not (is_list(Trs) andalso Trs =/= [])) of
        true -> true;
        false ->
            Tn = xae_t21n_tr_name(al_car(Trs)),
            Bs = al_at(al_at(Cx, 6), 1),
            case al_truthy(case (Tn =:= "") of
                true -> true;
                false -> case (is_atom(Bt) andalso (not (Bt =:= nil orelse Bt =:= [])) andalso maps:is_key(al_str(Bt), Bs)) of
                    true -> case xae_eff_member_p(Tn, maps:get(al_str(Bt), Bs, nil)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xae_raise(("Type error: type parameter " ++ al_str(Bt) ++ " lacks required trait constraint " ++ Tn))
                    end;
                    false -> case (is_atom(Bt) andalso (not (Bt =:= nil orelse Bt =:= []))) of
                        true -> case xae_t21n_impl_ok_p(Tn, Bt, Cx, 0) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                xae_t21n_no_impl(Bt, Tn)
                        end;
                        false -> case ((is_list(Bt) andalso Bt =/= []) andalso is_atom(al_car(Bt)) andalso (not al_null(al_car(Bt)))) of
                            true -> case maps:is_key((Tn ++ "|" ++ al_str(al_car(Bt))), al_at(Cx, 3)) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    xae_t21n_no_impl(Bt, Tn)
                            end;
                            false -> true
                        end
                    end
                end
            end) of
                true ->
                    xae_t21n_ent_trs(al_cdr(Trs), Bt, Cx);
                false -> nil
            end
    end.

%% xae-t21n-ent-trs at a constrained generic's binding `bt` when it mentions a type variable of the template; a closed
%% binding is checked when the call runs.
% -spec xae_t21n_ent_open(any(), any(), any()) -> boolean().
xae_t21n_ent_open(Trs, Bt, Cx) ->
    case (not al_truthy(xae_t21n_open_p(Bt, al_at(al_at(Cx, 6), 1)))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xae_t21n_ent_trs(Trs, Bt, Cx)
    end.

%% Checks a `pack-dyn` for trait `tn` at receiver `d` over the template's own type variables, as the compiler's
%% `xa-trmp-chk-entailed` does: the constraint `(tn d)` must be entailed (xae-t21n-entailed-p).
% -spec xae_t21n_chk_entailed(string(), any(), any()) -> boolean().
xae_t21n_chk_entailed(Tn, D, Cx) ->
    case xae_t21n_entailed_p(Tn, D, Cx, 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xae_raise(("Type error: constraint (" ++ Tn ++ " " ++ string:lowercase(xae_format_sexp(xae_t21n_disp_ty(D))) ++ ") is not entailed in " ++ al_at(al_at(Cx, 6), 0)))
    end.

%% Entailment of constraint `(tn ty)` inside the template being rewritten, as the compiler's `xa-trmp-entailed-p`
%% decides it: an in-scope `:where` fact or a type variable's bounds, a closed type through its impls
%% (xae-t21n-impl-ok-p), or an open constructor type through the parameterized impl of its constructor whose element
%% constraints are entailed in turn (at most 16 levels deep, the compiler's depth cap).
% -spec xae_t21n_entailed_p(string(), any(), any(), integer()) -> boolean().
xae_t21n_entailed_p(Tn, Ty, Cx, D) ->
    Bs = al_at(al_at(Cx, 6), 1),
    case (D > 16) of
        true -> nil;
        false -> case al_truthy(xae_eff_member_p(xae_t21n_fact_key(Tn, Ty), al_at(al_at(Cx, 6), 2))) of
            true -> true;
            false -> case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= [])) andalso maps:is_key(al_str(Ty), Bs)) of
                true -> xae_eff_member_p(Tn, maps:get(al_str(Ty), Bs, nil));
                false -> case (not al_truthy(xae_t21n_open_p(Ty, Bs))) of
                    true -> xae_t21n_impl_ok_p(Tn, Ty, Cx, 0);
                    false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                        is_atom(al_car(Ty)) andalso
                        (not al_null(al_car(Ty))) andalso
                        al_truthy(xae_proper_list_p(Ty))) of
                        true -> Bi = maps:get((Tn ++ "|" ++ al_str(al_car(Ty))), al_at(Cx, 3), nil),
                        case (not (Bi =:= nil orelse Bi =:= [])) of
                            true ->
                                begin
                                    {values, Ok, Bm} = xae_t21n_tg_bind(Bi, Ty, Cx),
                                    case al_truthy(Ok) of
                                        true ->
                                            xae_t21n_cs_walk(
                                                al_at(Bi, 4),
                                                Bm,
                                                fun(Trs, Bt) -> xae_t21n_ent_all_p(Trs, Bt, Cx, al_wrap((D + 1))) end
                                            );
                                        false -> nil
                                    end
                                end;
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% xae-t21n-entailed-p of every trait of `trs` at type `bt` (effects skipped).
% -spec xae_t21n_ent_all_p(any(), any(), any(), integer()) -> boolean().
xae_t21n_ent_all_p(Trs, Bt, Cx, D) ->
    case (not (is_list(Trs) andalso Trs =/= [])) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                Tn = xae_t21n_tr_name(al_car(Trs)),
                case ((Tn =:= "") orelse al_truthy(xae_t21n_entailed_p(Tn, Bt, Cx, D))) of
                    true ->
                        xae_t21n_ent_all_p(al_cdr(Trs), Bt, Cx, D);
                    false -> nil
                end
            end
    end.

%% Rejects a `pack-dyn` (dyn spec `sp`) whose receiver `d` mentions a type variable of the enclosing unconstrained
%% generic with the compiler's diagnostic (`xa-trdyn-bad-recv-p`), unless it may pack through the one generic instance
%% of blanket impls (`xa-trdyn-erasable-p`): a constructor application whose constructor has, for the trait and every
%% supertrait, a parameterized impl that constrains no element, and a spec with no associated-type binding.
% -spec xae_t21n_chk_open_pack(any(), any(), any()) -> boolean().
xae_t21n_chk_open_pack(Sp, D, Cx) ->
    case ((not al_truthy(xae_t21n_open_p(D, al_at(Cx, 5)))) orelse
        (al_null(al_at(Sp, 2)) andalso
            (is_list(D) andalso D =/= []) andalso
            al_truthy(xae_t21n_free_impls_p(
                al_cons(al_at(Sp, 0), xae_t21n_all_sups(al_at(Sp, 0), Cx)),
                al_str(al_car(D)),
                Cx
            )))) of
        true -> true;
        false -> xae_raise(("Type error: pack-dyn needs a statically known receiver type for trait " ++ al_at(Sp, 0) ++ "; annotate the operand"))
    end.

%% True when each trait of `trs` has a parameterized impl over constructor `hn` that constrains no element.
% -spec xae_t21n_free_impls_p(any(), string(), any()) -> boolean().
xae_t21n_free_impls_p(Trs, Hn, Cx) ->
    case (not (is_list(Trs) andalso Trs =/= [])) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                Bi = maps:get((al_car(Trs) ++ "|" ++ Hn), al_at(Cx, 3), nil),
                case (not (Bi =:= nil orelse Bi =:= [])) of
                    true ->
                        case al_truthy(xae_t21n_cs_free_p(al_at(Bi, 4))) of
                            true ->
                                xae_t21n_free_impls_p(al_cdr(Trs), Hn, Cx);
                            false -> nil
                        end;
                    false -> nil
                end
            end
    end.

%% True when a parameterized impl's raw constraint list `cs` names no trait or effect: bare type parameters (or `(tp)`)
%% and no `:where` constraint.
% -spec xae_t21n_cs_free_p(any()) -> boolean().
xae_t21n_cs_free_p(Cs) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> true;
        false -> case (is_atom(al_car(Cs)) andalso
            (not al_null(al_car(Cs))) andalso
            (string:lowercase(al_str(al_car(Cs))) =:= ":where")) of
            true -> (not al_pairp(al_cdr(Cs)));
            false -> case (is_atom(al_car(Cs)) orelse (al_pairp(al_car(Cs)) andalso al_null(al_cdr(al_car(Cs))))) of
                true -> xae_t21n_cs_free_p(al_cdr(Cs));
                false -> nil
            end
        end
    end.

%% True when normalized type `ty` mentions a name of set `tvs` (a type variable of the enclosing unconstrained generic).
% -spec xae_t21n_open_p(any(), any()) -> boolean().
xae_t21n_open_p(Ty, Tvs) ->
    case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
        true -> maps:is_key(al_str(Ty), Tvs);
        false -> case (is_list(Ty) andalso Ty =/= []) of
            true -> case xae_t21n_open_p(al_car(Ty), Tvs) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_t21n_open_p(al_cdr(Ty), Tvs)
            end;
            false -> nil
        end
    end.

%% Bound types of type parameters `tps` (in order) from binding map `b`, or nil when one is unbound.
xae_t21n_binds_list(Tps, B, Acc) ->
    case (not (is_list(Tps) andalso Tps =/= [])) of
        true -> lists:reverse(Acc);
        false -> case maps:is_key(al_car(Tps), B) of
            true -> xae_t21n_binds_list(al_cdr(Tps), B, al_cons(xae_t21n_norm(maps:get(al_car(Tps), B, nil)), Acc));
            false -> nil
        end
    end.

%% Template of method `m` of parameterized impl `bi` of trait `tnm`: the impl's own clause, else the trait's default
%% with the trait's type variable bound to the impl target (the clause the impl inherits), or nil.
% -spec xae_t21n_bdef(any(), string(), string(), any()) -> any().
xae_t21n_bdef(Bi, Tnm, M, Cx) ->
    Own = xae_t21n_item_def(al_at(Bi, 2), M),
    case (not (Own =:= nil orelse Own =:= [])) of
        true -> Own;
        false ->
            Tr = maps:get(Tnm, al_at(al_at(Cx, 0), 1), nil),
            D = case (Tr =:= nil orelse Tr =:= []) of
                true -> nil;
                false -> xae_t21n_item_def(al_at(Tr, 4), M)
            end,
            case ((D =:= nil orelse D =:= []) orelse (not al_pairp(al_cdr(al_cdr(D))))) of
                true -> nil;
                false ->
                    Tp = string:lowercase(al_str(al_car(al_at(Tr, 1)))),
                    Tg = al_car(al_at(Bi, 1)),
                    After = al_cdr(al_cdr(al_cdr(D))),
                    [al_car(D) | [al_car(al_cdr(D)) | al_cons(xae_subst_param_types(al_nth(2, D), Tp, Tg, nil), case (al_truthy(xae_return_arrow_p(After)) andalso al_pairp(al_cdr(After))) of
    true -> [al_car(After) | al_cons(xae_subst_tparam(al_car(al_cdr(After)), Tp, Tg), al_cdr(al_cdr(After)))];
    false -> After
end)]]
            end
    end.

%% The `(def m ...)` method item of an impl named `m` (by base name), or nil.
% -spec xae_t21n_item_def(any(), string()) -> any().
xae_t21n_item_def(Items, M) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> nil;
        false -> case al_truthy(begin
            It = al_car(Items),
            case (is_list(It) andalso It =/= []) of
                true ->
                    case al_truthy(xae_impl_def_head_p(al_car(It))) of
                        true ->
                            (al_pairp(al_cdr(It)) andalso
                                is_atom(al_car(al_cdr(It))) andalso
                                (not al_null(al_car(al_cdr(It)))) andalso
                                (xae_base_name(string:lowercase(al_str(al_car(al_cdr(It))))) =:= xae_base_name(M)));
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> al_car(Items);
            false -> xae_t21n_item_def(al_cdr(Items), M)
        end
    end.

%% Rewrites a call of constrained generic `h`: a type-parameter binding that mentions a newtype selects a
%% specialization whose body resolves trait calls at those types, as the compiler's monomorphizer does.
% -spec xae_t21n_gcall(string(), any(), any(), any(), any()) -> any().
xae_t21n_gcall(H, E, Args, Env, Cx) ->
    Sargs = xae_t21n_exs(Args, Env, Cx, nil),
    G = xae_t21n_gspec(H, xae_t21n_tys(Args, Env, Cx, nil), Cx),
    al_cons(case (G =:= nil orelse G =:= []) of
    true -> al_car(E);
    false -> G
end, Sargs).

%% Specialization callee of constrained generic `h` at argument types `atys`, when the type-parameter binding they
%% give mentions an erased head (nil otherwise, or when the argument count differs from the signature). The binding is
%% matched argument by argument (xae-t21n-gmatch: an unknown or mismatched argument binds nothing but leaves the others,
%% and an `any` argument binds `any`, as the compiler infers it). When it, or the argument types alone, mention an
%% erased head (`(? str)` or `(Id str)` at a parameter `(? b)` or `(Id b)`, which cannot show the `str` it binds at run
%% time), every bound parameter is checked against the generic's constraints (xae-t21n-gen-cs-chk), as the compiler
%% checks the instantiation; inside a template, a binding over the template's own type variables must be entailed by
%% their bounds (xae-t21n-ent-open), as in the compiler's check copy. Only a complete binding that mentions an erased
%% head specializes (its header keeps the constraints of the parameters still dispatched at run time,
%% xae-t21n-ghdr-tps); otherwise the template's run-time dispatch sees the elements.
% -spec xae_t21n_gspec(string(), any(), any()) -> any().
xae_t21n_gspec(H, Atys, Cx) ->
    Sig = maps:get(H, al_at(Cx, 2), nil),
    Tps = al_at(Sig, 1),
    Ptys = al_at(Sig, 2),
    case (not (xae_proper_list_len_loop(Atys, 0) =:= xae_proper_list_len_loop(Ptys, 0))) of
        true -> nil;
        false ->
            {values, Ok, B} = xae_t21n_gmatch(Ptys, Atys, xae_tparam_set(Tps, #{}), al_at(al_at(Cx, 0), 0), true, #{}),
            Bl = case al_truthy(Ok) of
                true -> xae_t21n_binds_list(Tps, B, nil);
                false -> nil
            end,
            Bc = xae_t21n_fill_unbound(Tps, B),
            _Ab = case (not al_null(al_at(Cx, 6))) of
                true ->
                    xae_t21n_gcs_walk(
                        al_at(Sig, 6),
                        al_at(Sig, 4),
                        Bc,
                        fun(Trs, Bt) -> xae_t21n_ent_open(Trs, Bt, Cx) end
                    );
                false -> true
            end,
            case (al_truthy(xae_t21n_ment_p(Bl, al_at(Cx, 1))) orelse
                al_truthy(xae_t21n_ment_p(Atys, al_at(Cx, 1)))) of
                true ->
                    xae_t21n_gen_cs_chk(al_at(Sig, 6), al_at(Sig, 4), Bc, Cx),
                    case al_truthy(xae_t21n_ment_p(Bl, al_at(Cx, 1))) of
                        true -> al_sym(xae_t21n_spec_name("g", H, Bl));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Binding `b` with each type parameter of `tps` it leaves unbound mapped to the unknown type `__xae_b_unbound`, which
%% every check skips: a `:where` constraint substituted with it keeps no bare parameter name, which could otherwise
%% read as a type variable of the caller.
xae_t21n_fill_unbound(Tps, B) ->
    case (not (is_list(Tps) andalso Tps =/= [])) of
        true -> B;
        false -> case maps:is_key(al_car(Tps), B) of
            true -> xae_t21n_fill_unbound(al_cdr(Tps), B);
            false -> xae_t21n_fill_unbound(al_cdr(Tps), al_put(B, al_car(Tps), '__xae_b_unbound'))
        end
    end.

%% Binding of a constrained generic's type parameters `tpset` from its parameter types `ps` and argument types `as`,
%% matched pair by pair (xae-t21n-gmatch-1) so one unknown (nil) or mismatched argument binds nothing and drops no other
%% argument's binding. Returns `(values ok binding)`, `ok` when every pair matched.
% -spec xae_t21n_gmatch(any(), any(), any(), any(), boolean(), any()) -> any().
xae_t21n_gmatch(Ps, As, Tpset, Smap, Ok, B) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> {values, Ok, B};
        false ->
            {values, Ok1, B1} = xae_t21n_gmatch_1(al_car(Ps), al_car(As), Tpset, Smap, B),
            xae_t21n_gmatch(
                al_cdr(Ps),
                al_cdr(As),
                Tpset,
                Smap,
                case al_truthy(Ok) of true -> Ok1; false -> nil end,
                case al_truthy(Ok1) of
                    true -> B1;
                    false -> B
                end
            )
    end.

%% xae-t15-match-ty of parameter type `p` at argument type `a`, except where `any` meets a type parameter, which
%% binds as the compiler's inference does (the first argument type reaching it wins): an unbound one met at a type
%% mentioning `any` (`any`, `(? any)`, or `any` inside `(Id any)` or `(pair (Id i64) any)`) binds that type, and a bound
%% one keeps its binding at a later type consistent with it when either mentions `any` (xae-t21n-gcons-p; the pattern
%% matcher would compare them as plain types, or leave `any` unbound and skip its constraints). Any other parameter type
%% is matched with such bindings substituted and `(? any)` read as `any`, so `(? c)` at `c := any` accepts an `i64`.
%% A failed pair keeps `b`.
xae_t21n_gmatch_1(P, A, Tpset, Smap, B) ->
    Pn = xae_t21n_norm(xae_t21n_unalias(P, Smap, 0)),
    case (not (al_truthy(xae_t21n_any_p(A)) orelse al_truthy(xae_t21n_anyb_p(Pn, B)))) of
        true -> xae_t15_match_ty(P, A, Tpset, Smap, B);
        false -> case (is_atom(Pn) andalso (not (Pn =:= nil orelse Pn =:= [])) andalso maps:is_key(al_str(Pn), Tpset)) of
            true -> case maps:is_key(al_str(Pn), B) of
                true -> {values, xae_t21n_gcons_p(maps:get(al_str(Pn), B, nil), A, Smap), B};
                false -> {values, true, al_put(B, al_str(Pn), A)}
            end;
            false -> case ((is_list(Pn) andalso Pn =/= []) andalso
                (is_list(A) andalso A =/= []) andalso
                al_truthy(xae_proper_list_p(Pn)) andalso
                al_truthy(xae_proper_list_p(A)) andalso
                is_atom(al_car(Pn)) andalso
                (not al_null(al_car(Pn))) andalso
                (al_car(Pn) =:= al_car(A)) andalso
                (al_len(Pn) =:= al_len(A)) andalso
                (not maps:is_key(al_str(al_car(Pn)), Tpset)) andalso
                al_null(xae_t15_lookup_assoc(al_str(al_car(Pn)), Smap)) andalso
                (not al_truthy(xae_t15_record_form_p(Pn)))) of
                true -> {values, Ok1, B1} = xae_t21n_gmatch(al_cdr(Pn), al_cdr(A), Tpset, Smap, true, B),
                {values, Ok1, case al_truthy(Ok1) of
    true -> B1;
    false -> B
end};
                false -> Ps = xae_t21n_unopt(xae_t21n_anysub(Pn, B)),
                xae_t15_match_ty(
                    case (Ps =:= Pn) of
                        true -> P;
                        false -> Ps
                    end,
                    A,
                    Tpset,
                    Smap,
                    B
                )
            end
        end
    end.

%% True when normalized type `ty` mentions a type parameter that binding `b` binds to a type mentioning `any`.
% -spec xae_t21n_anyb_p(any(), any()) -> boolean().
xae_t21n_anyb_p(Ty, B) ->
    case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
        true -> xae_t21n_any_p(al_map_get_or(B, al_str(Ty), nil));
        false -> case (is_list(Ty) andalso Ty =/= []) of
            true -> case xae_t21n_anyb_p(al_car(Ty), B) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_t21n_anyb_p(al_cdr(Ty), B)
            end;
            false -> nil
        end
    end.

%% Normalized type `ty` with each type parameter that binding `b` binds to a type mentioning `any` replaced by it.
xae_t21n_anysub(Ty, B) ->
    case (is_atom(Ty) andalso
        (not (Ty =:= nil orelse Ty =:= [])) andalso
        al_truthy(xae_t21n_any_p(al_map_get_or(B, al_str(Ty), nil)))) of
        true -> maps:get(al_str(Ty), B, nil);
        false -> case (is_list(Ty) andalso Ty =/= []) of
            true -> al_cons(xae_t21n_anysub(al_car(Ty), B), xae_t21n_anysub(al_cdr(Ty), B));
            false -> Ty
        end
    end.

%% Gradual consistency of argument type `a` with binding `bt`, as compiled code's argument check reads them: `any` and
%% `(? any)` (a nullable `any`) match any type at any depth, so `(f u (? any) 2)` and `(f u 2 (? any))` both run.
% -spec xae_t21n_gcons_p(any(), any(), any()) -> boolean().
xae_t21n_gcons_p(Bt, A, Smap) ->
    {values, Ok, _B} = xae_t15_match_ty(xae_t21n_unopt(Bt), xae_t21n_unopt(A), #{}, Smap, #{}),
    Ok.

%% Normalized type `ty` with every `(? any)` inside it read as `any`.
xae_t21n_unopt(Ty) ->
    case (not ((is_list(Ty) andalso Ty =/= []) andalso al_truthy(xae_proper_list_p(Ty)))) of
        true -> Ty;
        false -> case (is_atom(al_car(Ty)) andalso
            (al_str(al_car(Ty)) =:= "?") andalso
            (al_len(Ty) =:= 2) andalso
            (xae_t21n_unopt(al_car(al_cdr(Ty))) =:= any)) of
            true -> any;
            false -> xae_t21n_unopt_list(Ty, nil)
        end
    end.

%% Maps `xae-t21n-unopt` over a list of types.
xae_t21n_unopt_list(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_t21n_unopt_list(al_cdr(Xs), al_cons(xae_t21n_unopt(al_car(Xs)), Acc))
    end.

%% True when normalized type `ty` mentions the type `any`.
% -spec xae_t21n_any_p(any()) -> boolean().
xae_t21n_any_p(Ty) ->
    case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
        true -> (Ty =:= any);
        false -> case (is_list(Ty) andalso Ty =/= []) of
            true -> case xae_t21n_any_p(al_car(Ty)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_t21n_any_p(al_cdr(Ty))
            end;
            false -> nil
        end
    end.

%% Checks a constrained generic's constraints at binding `b` as the compiler's `xa-tr-chk-impls` does, raising the
%% compiler's diagnostic for the first type without an impl (xae-t21n-impl-ok-p, through xae-t21n-gcs-walk).
% -spec xae_t21n_gen_cs_chk(any(), any(), any(), any()) -> boolean().
xae_t21n_gen_cs_chk(Cns, Wcons, B, Cx) ->
    xae_t21n_gcs_walk(Cns, Wcons, B, fun(Trs, Bt) -> xae_t21n_trs_ok_p(Trs, Bt, Cx, 0, true) end).

%% Walks a constrained generic's constraints at binding `b` (type-parameter name to normalized type), calling `chk` with
%% each trait list and the type it constrains: each `(tp trait ...)` entry of `cns` (inline and unary `:where`
%% constraints, lowercase), then each `:where` trait constraint on one type in `wcons` with the binding substituted.
%% True when every call is.
% -spec xae_t21n_gcs_walk(any(), any(), any(), any()) -> boolean().
xae_t21n_gcs_walk(Cns, Wcons, B, Chk) ->
    case (is_list(Cns) andalso Cns =/= []) of
        true -> case ((not al_pairp(al_car(Cns))) orelse
            al_truthy(Chk(al_cdr(al_car(Cns)), al_map_get_or(B, al_str(al_car(al_car(Cns))), nil)))) of
            true ->
                xae_t21n_gcs_walk(al_cdr(Cns), Wcons, B, Chk);
            false -> nil
        end;
        false -> case (not (is_list(Wcons) andalso Wcons =/= [])) of
            true -> true;
            false -> case al_truthy(begin
                W = al_car(Wcons),
                ((is_tuple(W) andalso element(1, W) =:= al_vec) andalso
                    (al_at(W, 0) =:= trait) andalso
                    al_pairp(xae_t18b_strip_eff_args(al_at(W, 2))) andalso
                    al_null(al_cdr(xae_t18b_strip_eff_args(al_at(W, 2)))))
            end) of
                true -> case al_truthy(Chk([al_at(al_car(Wcons), 1)], xae_t21n_norm(xae_t15_subst_many(al_car(xae_t18b_strip_eff_args(al_at(al_car(Wcons), 2))), B)))) of
                    true ->
                        xae_t21n_gcs_walk(nil, al_cdr(Wcons), B, Chk);
                    false -> nil
                end;
                false -> xae_t21n_gcs_walk(nil, al_cdr(Wcons), B, Chk)
            end
        end
    end.

%% Rewrites `(pack-dyn spec expr)`: an operand whose parameterized impl binds an erased head (`(Box UserId)`,
%% `(list UserId)`) or has one as its constructor (`(Id i64)`, `(? i64)`) gets the marker list `(key-marker spec ...)` of
%% the specializations its vtable methods call (xae-t21n-pack-specs), as the compiler's monomorphized vtable does;
%% any other newtype or erased-constructor operand with its own impl gets the unforgeable impl-key marker, so its vtable
%% is built from that impl instead of the base type's. An operand type that mentions an erased head is checked first as
%% the compiler checks the pack (xae-t21n-chk-open-pack, then xae-t21n-chk-pack), so a marker always names a statically
%% verified instantiation, and one inside a template must be entailed there (xae-t21n-chk-entailed).
xae_t21n_pack(E, Args, Env, Cx) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_null(al_cdr(al_cdr(Args))))) of
        true -> al_cons(al_car(E), xae_t21n_exs(Args, Env, Cx, nil));
        false ->
            Sx = xae_t21n_ex(al_car(al_cdr(Args)), Env, Cx),
            Sp = xae_t18b_try_parse_dyn_spec(al_car(Args)),
            D = case (Sp =:= nil orelse Sp =:= []) of
                true -> nil;
                false -> xae_t21n_ty(al_car(al_cdr(Args)), Env, Cx)
            end,
            _Ab = case ((not (Sp =:= nil orelse Sp =:= [])) andalso al_truthy(xae_t21n_abs_ment_p(D, Cx))) of
                true -> xae_t21n_chk_entailed(al_at(Sp, 0), D, Cx);
                false -> true
            end,
            _Ck = case ((not (Sp =:= nil orelse Sp =:= [])) andalso al_truthy(xae_t21n_chk_p(D, al_at(Sp, 0), Cx))) of
                true ->
                    case al_truthy(xae_t21n_chk_open_pack(Sp, D, Cx)) of
                        true ->
                            xae_t21n_chk_pack(al_at(Sp, 0), D, Cx);
                        false -> nil
                    end;
                false -> true
            end,
            K = case (Sp =:= nil orelse Sp =:= []) of
                true -> "";
                false -> xae_t21n_pack_key(al_at(Sp, 0), D, Cx)
            end,
            Ss = case ((not (Sp =:= nil orelse Sp =:= [])) andalso (is_list(D) andalso D =/= [])) of
                true -> xae_t21n_pack_specs(al_at(Sp, 0), D, Cx);
                false -> nil
            end,
            case (is_list(Ss) andalso Ss =/= []) of
                true -> [al_car(E), al_car(Args), Sx, al_cons(al_sym((xae_t21n_key_pfx() ++ al_str(al_car(D)))), Ss)];
                false -> case (not (K =:= "")) of
                    true -> [al_car(E), al_car(Args), Sx, al_sym((xae_t21n_key_pfx() ++ K))];
                    false -> [al_car(E), al_car(Args), Sx]
                end
            end
    end.

%% Impl key a `pack-dyn` of static type `d` must use for trait `tnm`, or "" to keep run-time resolution.
% -spec xae_t21n_pack_key(string(), any(), any()) -> string().
xae_t21n_pack_key(Tnm, D, Cx) ->
    case (is_atom(D) andalso
        (not (D =:= nil orelse D =:= [])) andalso
        maps:is_key(al_str(D), al_at(Cx, 1)) andalso
        al_truthy(xae_t21n_conc_impl_p(Tnm, al_str(D), al_map_get_or(al_at(al_at(Cx, 0), 2), Tnm, nil)))) of
        true -> al_str(D);
        false -> case ((is_list(D) andalso D =/= []) andalso
            is_atom(al_car(D)) andalso
            (not al_null(al_car(D))) andalso
            maps:is_key(al_str(al_car(D)), al_at(Cx, 1)) andalso
            maps:is_key((Tnm ++ "|" ++ al_str(al_car(D))), al_at(Cx, 3)) andalso
            (not al_truthy(xae_t21n_ment_p(al_cdr(D), al_at(Cx, 1))))) of
            true -> al_str(al_car(D));
            false -> ""
        end
    end.

%% Specializations the vtable of a `pack-dyn` at static type `d` = `(ctor arg ...)` calls: for trait `tnm` and each of
%% its supertraits with a parameterized impl `trait|ctor` whose type binding at `d` mentions an erased head (or whose
%% constructor is one), one per method with a template (xae-t21n-bdef). Nil when there is none, so the operand keeps
%% its impl-key marker or run-time resolution.
% -spec xae_t21n_pack_specs(string(), any(), any()) -> any().
xae_t21n_pack_specs(Tnm, D, Cx) ->
    case (not (is_atom(al_car(D)) andalso (not al_null(al_car(D))))) of
        true -> nil;
        false -> xae_t21n_pack_tr_specs([Tnm], D, Cx, #{}, nil)
    end.

%% Walks the trait names `trs` (supertraits appended, `vis` the traits seen) collecting method specializations at `d`.
%% A trait's binding `bl` (xae-t21n-tg-bind, so a parameter at an `any` argument binds `any` as for a direct call)
%% emits them only when closed, mentioning no type variable of the enclosing unconstrained generic (slot 5) and none of
%% the enclosing template (slot 6) outside an erased head, or when its impl constrains no element:
%% `xae-t18b-build-thunks` skips the run-time element check of a specialized slot, so every one must name a statically
%% verified instantiation (xae-t21n-pack-cs-ok-p). A template's `(pack-dyn W x)` for an `x` of type `(? b)` therefore
%% keeps the impl-key marker, whose run-time check sees the element `b` stands for; an erased `(? (Id b))` element
%% cannot be seen and is resolved statically (entailed by the template's bounds, xae-t21n-chk-entailed). A binding that
%% mixes both, `((Id a) b)` for an `x` of type `(pair (Id a) b)`, specializes (the erased element must dispatch at
%% `(Id a)`) and adds a check marker naming the impl parameters bound to such bare template variables
%% (xae-t21n-bare-tps), whose elements the specialized slots still check at run time (xae-t21n-pack-slot-chk).
xae_t21n_pack_tr_specs(Trs, D, Cx, Vis, Acc) ->
    case (not (is_list(Trs) andalso Trs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case maps:is_key(al_car(Trs), Vis) of
            true -> xae_t21n_pack_tr_specs(al_cdr(Trs), D, Cx, Vis, Acc);
            false -> Tn = al_car(Trs),
            Tr = maps:get(Tn, al_at(al_at(Cx, 0), 1), nil),
            Hn = al_str(al_car(D)),
            Bi = maps:get((Tn ++ "|" ++ Hn), al_at(Cx, 3), nil),
            Bl = case (Bi =:= nil orelse Bi =:= []) of
                true -> nil;
                false ->
                    {values, Ok, B} = xae_t21n_tg_bind(Bi, D, Cx),
                    case al_truthy(Ok) of
                        true -> xae_t21n_binds_list(al_at(Bi, 0), B, nil);
                        false -> nil
                    end
            end,
            xae_t21n_pack_tr_specs(
                (case (Tr =:= nil orelse Tr =:= []) of
                    true -> nil;
                    false -> xae_t21n_sup_names(al_at(Tr, 3), nil)
                end ++ al_cdr(Trs)),
                D,
                Cx,
                al_put(Vis, Tn, true),
                case ((not (Tr =:= nil orelse Tr =:= [])) andalso
                    (not (Bl =:= nil orelse Bl =:= [])) andalso
                    (al_truthy(xae_t21n_ment_p(Bl, al_at(Cx, 1))) orelse maps:is_key(Hn, al_at(Cx, 1))) andalso
                    ((not (al_truthy(xae_t21n_open_p(Bl, al_at(Cx, 5))) orelse
                            (al_truthy(xae_t21n_abs_ment_p(Bl, Cx)) andalso
                                (not al_truthy(xae_t21n_ment_p(Bl, al_at(Cx, 1))))))) orelse
                        al_truthy(xae_t21n_cs_free_p(al_at(Bi, 4)))) andalso
                    al_truthy(xae_t21n_pack_cs_ok_p(al_at(Bi, 4), xae_t21n_zip(al_at(Bi, 0), Bl, #{}), Cx))) of
                    true ->
                        Ms = xae_t21n_pack_m_specs(al_at(Tr, 2), Bi, Tn, Hn, Bl, Cx, Acc),
                        Cps = case al_truthy(xae_t21n_cs_free_p(al_at(Bi, 4))) of
                            true -> nil;
                            false -> xae_t21n_bare_tps(al_at(Bi, 0), Bl, Cx, nil)
                        end,
                        case ((Ms =:= Acc) orelse (not (is_list(Cps) andalso Cps =/= []))) of
                            true -> Ms;
                            false -> al_cons(al_sym(xae_t21n_spec_name("c", (Tn ++ " " ++ Hn), Cps)), Ms)
                        end;
                    false -> Acc
                end
            )
        end
    end.

%% Names of the impl parameters `tps` whose binding in `bl` mentions a type variable of the enclosing template (slot 6)
%% and no erased head, so a run-time element check sees exactly the value it stands for.
xae_t21n_bare_tps(Tps, Bl, Cx, Acc) ->
    case (not ((is_list(Tps) andalso Tps =/= []) andalso (is_list(Bl) andalso Bl =/= []))) of
        true -> lists:reverse(Acc);
        false ->
            xae_t21n_bare_tps(
                al_cdr(Tps),
                al_cdr(Bl),
                Cx,
                case (al_truthy(xae_t21n_abs_ment_p(al_car(Bl), Cx)) andalso
                    (not al_truthy(xae_t21n_ment_p(al_car(Bl), al_at(Cx, 1))))) of
                    true -> al_cons(string:lowercase(al_str(al_car(Tps))), Acc);
                    false -> Acc
                end
            )
    end.

%% Prefix of the check markers among a `pack-dyn` operand's specializations (kind "c", never generated as a definition).
% -spec xae_t21n_chk_pfx() -> string().
xae_t21n_chk_pfx() ->
    (xae_t21n_spec_pfx() ++ "c:").

%% Run-time element check of a specialized `pack-dyn` vtable slot (called by `xae-t18b-build-thunks`): when `specs`
%% holds the check marker of trait `otr`'s parameterized impl under key `key` (xae-t21n-pack-tr-specs), the impl's
%% element constraints at the parameters it names are checked at value `v` as xae-trait-par-chk checks them, every other
%% position (an erased element, verified statically) being skipped. True when there is no such marker.
% -spec xae_t21n_pack_slot_chk(any(), string(), string(), any(), any()) -> boolean().
xae_t21n_pack_slot_chk(Specs, Otr, Key, V, Smap) ->
    case (not (is_list(Specs) andalso Specs =/= [])) of
        true -> true;
        false -> case (not al_truthy(xae_str_pfx_p(al_str(al_car(Specs)), xae_t21n_chk_pfx()))) of
            true -> xae_t21n_pack_slot_chk(al_cdr(Specs), Otr, Key, V, Smap);
            false -> Pr = xae_t21n_spec_parse(al_str(al_car(Specs))),
            Par = maps:get(xae_impl_par_key(Otr, Key), Smap, nil),
            case (not (al_at(Pr, 1) =:= (Otr ++ " " ++ Key))) of
                true -> xae_t21n_pack_slot_chk(al_cdr(Specs), Otr, Key, V, Smap);
                false -> case (Par =:= nil orelse Par =:= []) of
                    true -> true;
                    false -> xae_t21n_par_chk_at(
                        al_at(Par, 0),
                        V,
                        al_at(Par, 1),
                        xae_t21n_trs_only(al_at(Par, 1), al_at(Par, 2), al_at(Pr, 2), nil),
                        Otr,
                        Key,
                        Smap
                    )
                end
            end
        end
    end.

%% The per-position trait lists `trss` of a parameterized impl's element constraints with every position not named in
%% `ps` emptied (no check there).
xae_t21n_trs_only(Names, Trss, Ps, Acc) ->
    case (not ((is_list(Names) andalso Names =/= []) andalso (is_list(Trss) andalso Trss =/= []))) of
        true -> lists:reverse(Acc);
        false ->
            xae_t21n_trs_only(
                al_cdr(Names),
                al_cdr(Trss),
                Ps,
                al_cons(case al_truthy(xae_t21n_str_mem_p(al_car(Names), Ps)) of
                    true -> al_car(Trss);
                    false -> nil
                end, Acc)
            )
    end.

%% True when string `s` is an element of the list of strings `xs`.
% -spec xae_t21n_str_mem_p(string(), any()) -> boolean().
xae_t21n_str_mem_p(S, Xs) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true ->
            case (S =:= al_car(Xs)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_t21n_str_mem_p(S, al_cdr(Xs))
            end;
        false -> nil
    end.

%% xae-trait-par-chk's descriptor walk of value `v` for an impl of constructor kind `kind` at positions `names` with
%% trait lists `trss`, without its supertrait pass (each supertrait's slot is checked on its own).
% -spec xae_t21n_par_chk_at(string(), any(), any(), any(), string(), string(), any()) -> boolean().
xae_t21n_par_chk_at(Kind, V, Names, Trss, Tr, Key, Smap) ->
    case (Kind =:= "list") of
        true -> xae_trait_desc_chk(V, al_cons(list, 0), Names, Trss, Tr, Key, Smap);
        false -> case ((Kind =:= "vec") orelse (Kind =:= "pvec")) of
            true -> xae_trait_desc_chk(V, al_cons(vec, 0), Names, Trss, Tr, Key, Smap);
            false -> case (Kind =:= "?") of
                true -> xae_trait_desc_chk(V, al_cons(opt, 0), Names, Trss, Tr, Key, Smap);
                false -> case (Kind =:= "pair") of
                    true -> xae_trait_desc_chk(V, [pair | al_cons(0, 1)], Names, Trss, Tr, Key, Smap);
                    false -> xae_trait_user_par_chk(V, Key, Names, Trss, Tr, Smap)
                end
            end
        end
    end.

%% True when every constraint of a parameterized impl's raw constraint list `cs` holds at binding `bm`: the inline
%% `(tp Trait ...)` entries and the `:where` constraints, each bound type checked to any depth (newtype or not,
%% structured ones through their own parameterized impls, xae-t21n-cs-ok-p); a failing one raises the compiler's
%% diagnostic (as the compiler rejects the instantiation).
% -spec xae_t21n_pack_cs_ok_p(any(), any(), any()) -> boolean().
xae_t21n_pack_cs_ok_p(Cs, Bm, Cx) ->
    xae_t21n_cs_ok_p(Cs, Bm, Cx, 0, true).

%% Lowercase trait names of raw `(Super a)` supertrait entries.
xae_t21n_sup_names(Es, Acc) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Es)) andalso
            is_atom(al_car(al_car(Es))) andalso
            (not al_null(al_car(al_car(Es))))) of
            true -> xae_t21n_sup_names(al_cdr(Es), al_cons(string:lowercase(al_str(al_car(al_car(Es)))), Acc));
            false -> xae_t21n_sup_names(al_cdr(Es), Acc)
        end
    end.

%% Specialization symbols, at binding `bl`, of the methods `ms` (T15 `#(name ptys ret)` descriptors) of trait `tn`
%% that parameterized impl `bi` over constructor `hn` defines or inherits.
% -spec xae_t21n_pack_m_specs(any(), any(), string(), string(), any(), any(), any()) -> any().
xae_t21n_pack_m_specs(Ms, Bi, Tn, Hn, Bl, Cx, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> Acc;
        false ->
            xae_t21n_pack_m_specs(
                al_cdr(Ms),
                Bi,
                Tn,
                Hn,
                Bl,
                Cx,
                case al_null(xae_t21n_bdef(Bi, Tn, al_at(al_car(Ms), 0), Cx)) of
                    true -> Acc;
                    false -> al_cons(al_sym(xae_t21n_spec_name("b", (Tn ++ " " ++ Hn ++ " " ++ al_at(al_car(Ms), 0)), Bl)), Acc)
                end
            )
    end.

%% Unforgeable local `xae-t21n-step-ty` binds the value a `->>` pipeline threads into a step.
% -spec xae_t21n_thr_name() -> string().
xae_t21n_thr_name() ->
    "__xae_b_t21n_thr".

%% Rewrites the steps of a `->>` pipeline whose prior value has static type `ct`: a trait-method step receiving it
%% resolves like a direct call, a constrained-generic step instantiated at a newtype becomes its specialization
%% (xae-t21n-gspec), and the step's result type (a trait method's declared result, else xae-t21n-step-ty) feeds the
%% next step.
xae_t21n_steps(Steps, Ct, Env, Cx, Acc) ->
    case (not (is_list(Steps) andalso Steps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            S = al_car(Steps),
            Hd = case (is_atom(S) andalso (not (S =:= nil orelse S =:= []))) of
                true -> S;
                false -> case ((is_list(S) andalso S =/= []) andalso
                    al_truthy(xae_proper_list_p(S)) andalso
                    is_atom(al_car(S)) andalso
                    (not al_null(al_car(S)))) of
                    true -> al_car(S);
                    false -> nil
                end
            end,
            H = case (Hd =:= nil orelse Hd =:= []) of
                true -> "";
                false -> string:lowercase(al_str(Hd))
            end,
            Sargs0 = case (is_list(S) andalso S =/= []) of
                true -> al_cdr(S);
                false -> nil
            end,
            Sargs = case (is_list(S) andalso S =/= []) of
                true -> xae_t21n_exs(Sargs0, Env, Cx, nil);
                false -> nil
            end,
            Glob = ((not (H =:= "")) andalso (not maps:is_key(H, Env))),
            Tc = case (al_truthy(Glob) andalso al_truthy(xae_t21n_sp_method_p(H, Cx))) of
                true -> xae_t21n_step_call(H, Sargs0, Ct, Env, Cx);
                false -> nil
            end,
            Gs = case (al_truthy(Glob) andalso (Tc =:= nil orelse Tc =:= []) andalso maps:is_key(H, al_at(Cx, 2))) of
                true -> xae_t21n_gspec(H, (xae_t21n_tys(Sargs0, Env, Cx, nil) ++ [Ct]), Cx);
                false -> nil
            end,
            Callee = case (Tc =:= nil orelse Tc =:= []) of
                true -> Gs;
                false -> al_car(Tc)
            end,
            xae_t21n_steps(
                al_cdr(Steps),
                case (Tc =:= nil orelse Tc =:= []) of
                    true -> xae_t21n_step_ty(S, Ct, Env, Cx);
                    false -> al_cdr(Tc)
                end,
                Env,
                Cx,
                al_cons(case (not (Callee =:= nil orelse Callee =:= [])) of
                    true -> case (is_list(S) andalso S =/= []) of
                        true -> al_cons(Callee, Sargs);
                        false -> Callee
                    end;
                    false -> case (is_list(S) andalso S =/= []) of
                        true -> case (Hd =:= nil orelse Hd =:= []) of
                            true -> xae_t21n_exs(S, Env, Cx, nil);
                            false -> al_cons(Hd, Sargs)
                        end;
                        false -> S
                    end
                end, Acc)
            )
    end.

%% Static type of the `->>` step `s` (a function symbol or a call form) applied to a threaded value of type `ct`: the
%% step call with that value appended as its last operand, typed with the value bound to an unforgeable local.
xae_t21n_step_ty(S, Ct, Env, Cx) ->
    V = al_sym(xae_t21n_thr_name()),
    Env2 = al_put(Env, xae_t21n_thr_name(), Ct),
    case (is_atom(S) andalso (not (S =:= nil orelse S =:= []))) of
        true -> xae_t21n_ty([S, V], Env2, Cx);
        false -> case ((is_list(S) andalso S =/= []) andalso
            al_truthy(xae_proper_list_p(S)) andalso
            is_atom(al_car(S)) andalso
            (not al_null(al_car(S)))) of
            true -> xae_t21n_ty((S ++ [V]), Env2, Cx);
            false -> nil
        end
    end.

%% Resolution of one trait-method `->>` step `(m a ...)` threaded with a value of type `ct`: `(callee-or-nil . result-type)`.
% -spec xae_t21n_step_call(string(), any(), any(), any(), any()) -> any().
xae_t21n_step_call(H, Sargs0, Ct, Env, Cx) ->
    T15 = al_at(Cx, 0),
    Msig = maps:get(H, al_at(T15, 3), nil),
    Tnm = al_at(Msig, 0),
    Tp = string:lowercase(al_str(al_car(al_at(maps:get(Tnm, al_at(T15, 1), nil), 1)))),
    Ptys = al_at(Msig, 2),
    K = xae_proper_list_len_loop(Sargs0, 0),
    Si = xae_t21n_self_idx(Ptys, Tp, 0),
    case ((Si < 0) orelse (not (al_wrap((K + 1)) =:= xae_proper_list_len_loop(Ptys, 0)))) of
        true -> [nil];
        false ->
            D = case (Si =:= K) of
                true -> Ct;
                false -> xae_t21n_ty(al_nth(Si, Sargs0), Env, Cx)
            end,
            al_cons(xae_t21n_disp(Tnm, al_at(Msig, 1), D, Cx), case ((D =:= nil orelse D =:= []) orelse al_null(al_at(Msig, 3))) of
    true -> nil;
    false -> xae_t21n_norm(xae_t15_subst_many(al_at(Msig, 3), al_put(#{}, Tp, D)))
end)
    end.

%% Unforgeable name of the specialization of template `id` at type binding `bl` (kind "g": constrained generic `id`;
%% kind "b": the method `"<trait> <ctor> <method>"` of a parameterized impl). The template name is length-prefixed
%% and the binding printed last, so `xae-t21n-spec-parse` recovers all three.
% -spec xae_t21n_spec_name(string(), string(), any()) -> string().
xae_t21n_spec_name(Kind, Id, Bl) ->
    (xae_t21n_spec_pfx() ++ Kind ++ ":" ++ al_str(al_len(Id)) ++ ":" ++ Id ++ ":" ++ xae_format_sexp(Bl)).

%% Parses a specialization name into `#(kind id binding)`.
% -spec xae_t21n_spec_parse(string()) -> any().
xae_t21n_spec_parse(S) ->
    P = al_len(xae_t21n_spec_pfx()),
    C = string_find(S, ":", al_wrap((P + 2))),
    N = al_int(al_sub(S, al_wrap((P + 2)), C)),
    B = al_wrap((al_wrap((C + 1)) + N)),
    al_vec([
        al_sub(S, P, al_wrap((P + 1))),
        al_sub(S, al_wrap((C + 1)), B),
        al_car(parse_lisp(al_sub(S, al_wrap((B + 1)), al_len(S))))
    ]).

%% Collects into set `acc` every specialization name referenced in the work list `stk` of form trees (check markers,
%% xae-t21n-chk-pfx, name no definition).
xae_t21n_scan(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_list(X) andalso X =/= []) of
                true -> xae_t21n_scan([al_car(X) | al_cons(al_cdr(X), Rem)], Acc);
                false -> case (is_atom(X) andalso
                    (not (X =:= nil orelse X =:= [])) andalso
                    al_truthy(xae_str_pfx_p(al_str(X), xae_t21n_spec_pfx())) andalso
                    (not al_truthy(xae_str_pfx_p(al_str(X), xae_t21n_chk_pfx())))) of
                    true -> xae_t21n_scan(Rem, al_put(Acc, al_str(X), true));
                    false -> xae_t21n_scan(Rem, Acc)
                end
            end
    end.

%% Names of `ks` not yet in `done`.
xae_t21n_new_keys(Ks, Done, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> lists:reverse(Acc);
        false -> case maps:is_key(al_car(Ks), Done) of
            true -> xae_t21n_new_keys(al_cdr(Ks), Done, Acc);
            false -> xae_t21n_new_keys(al_cdr(Ks), Done, al_cons(al_car(Ks), Acc))
        end
    end.

%% Generates, round by round, every specialization reachable from the names in set `todo`; a chain deeper than the
%% compiler's monomorphization cap (16) fails with its diagnostic.
% -spec xae_t21n_specs(any(), integer(), any(), any(), any()) -> any().
xae_t21n_specs(Todo, D, Cx, Done, Acc) ->
    Ks = xae_t21n_new_keys(maps:keys(Todo), Done, nil),
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (D > 16) of
            true -> xae_raise(("Type error: trait specialization depth exceeded while instantiating " ++ al_at(xae_t21n_spec_parse(al_car(Ks)), 1)));
            false -> Defs = xae_t21n_gen_all(Ks, Cx, nil),
            xae_t21n_specs(
                xae_t21n_scan(Defs, #{}),
                al_wrap((D + 1)),
                Cx,
                xae_t21n_name_set(Ks, Done),
                (lists:reverse(Defs) ++ Acc)
            )
        end
    end.

%% Generates the specialization definitions named by `ks`.
xae_t21n_gen_all(Ks, Cx, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_t21n_gen_all(al_cdr(Ks), Cx, al_cons(xae_t21n_gen(al_car(Ks), Cx), Acc))
    end.

%% Binding map of type-parameter names `tps` to the types of `bl`.
xae_t21n_zip(Tps, Bl, Acc) ->
    case ((not (is_list(Tps) andalso Tps =/= [])) orelse (not (is_list(Bl) andalso Bl =/= []))) of
        true -> Acc;
        false ->
            xae_t21n_zip(
                al_cdr(Tps),
                al_cdr(Bl),
                al_put(Acc, string:lowercase(al_str(al_car(Tps))), al_car(Bl))
            )
    end.

%% Header parameters of a `"g"` specialization at binding `bm`: the generic's type and effect parameters `xs`, each
%% inline constraint `(tp Trait ...)` kept for a parameter bound to a type that mentions no erased head (its calls
%% still dispatch at run time, so the entry check and the definition audit need it) and dropped for one bound at an
%% erased head (the specialization resolves its trait calls statically); `:where` and what follows are dropped.
xae_t21n_ghdr_tps(Xs, Bm, Cx, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (is_atom(al_car(Xs)) andalso
            (not al_null(al_car(Xs))) andalso
            (string:lowercase(al_str(al_car(Xs))) =:= ":where")) of
            true -> lists:reverse(Acc);
            false -> case (is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs)))) of
                true -> xae_t21n_ghdr_tps(al_cdr(Xs), Bm, Cx, al_cons(al_car(Xs), Acc));
                false -> case (al_pairp(al_car(Xs)) andalso
                    is_atom(al_car(al_car(Xs))) andalso
                    (not al_null(al_car(al_car(Xs))))) of
                    true -> xae_t21n_ghdr_tps(
                        al_cdr(Xs),
                        Bm,
                        Cx,
                        al_cons(case al_truthy(xae_t21n_ment_p(al_map_get_or(Bm, string:lowercase(al_str(al_car(al_car(Xs)))), nil), al_at(Cx, 1))) of
                            true -> al_car(al_car(Xs));
                            false -> al_car(Xs)
                        end, Acc)
                    );
                    false -> xae_t21n_ghdr_tps(al_cdr(Xs), Bm, Cx, Acc)
                end
            end
        end
    end.

%% Splits `"<trait> <ctor> <method>"` at its spaces.
% -spec xae_t21n_split3(string()) -> any().
xae_t21n_split3(S) ->
    I = string_find(S, " ", 0),
    J = string_find(S, " ", al_wrap((I + 1))),
    [al_sub(S, 0, I), al_sub(S, al_wrap((I + 1)), J), al_sub(S, al_wrap((J + 1)), al_len(S))].

%% Builds one specialization `(def (name tp ...) params ... body)` whose body is rewritten at its type binding (renamed
%% apart from the template's own type parameters, xae-t21n-uncap).
% -spec xae_t21n_gen(string(), any()) -> any().
xae_t21n_gen(Name, Cx) ->
    Pr = xae_t21n_spec_parse(Name),
    Bl = al_at(Pr, 2),
    case (al_at(Pr, 0) =:= "g") of
        true ->
            Sig = maps:get(al_at(Pr, 1), al_at(Cx, 2), nil),
            F = al_at(Sig, 5),
            xae_t21n_spec_def(
                al_sym(Name),
                xae_t21n_ghdr_tps(al_cdr(al_car(al_cdr(F))), xae_t21n_zip(al_at(Sig, 1), Bl, #{}), Cx, nil),
                F,
                al_vec([
                    al_at(Cx, 0),
                    al_at(Cx, 1),
                    al_at(Cx, 2),
                    al_at(Cx, 3),
                    xae_t21n_zip(al_at(Sig, 1), xae_t21n_uncap(Bl, xae_t21n_low_set(al_at(Sig, 1), #{})), #{}),
                    #{},
                    nil
                ])
            );
        false ->
            Ps = xae_t21n_split3(al_at(Pr, 1)),
            Bi = maps:get((al_car(Ps) ++ "|" ++ al_car(al_cdr(Ps))), al_at(Cx, 3), nil),
            xae_t21n_spec_def(
                al_sym(Name),
                xae_t21n_syms(al_at(Bi, 0), nil),
                xae_t21n_bdef(Bi, al_car(Ps), al_nth(2, Ps), Cx),
                al_vec([
                    al_at(Cx, 0),
                    al_at(Cx, 1),
                    al_at(Cx, 2),
                    al_at(Cx, 3),
                    xae_t21n_zip(al_at(Bi, 0), xae_t21n_uncap(Bl, xae_t21n_low_set(al_at(Bi, 0), #{})), #{}),
                    #{},
                    nil
                ])
            )
    end.

%% Type binding `ty` with every symbol in set `ks` (the specialized template's own type parameters) renamed apart as
%% `__xae_b_tv:<name>`. Such a symbol is a type variable of the template whose body asked for the specialization (the
%% binding is open over it), and the body's environment holds its types already substituted (xae-t21n-decl-ty) while
%% xae-t21n-ty substitutes again: `a` bound to `(? a)` would grow `(? (? a))` without end. The renamed variable stays
%% an unknown type, left to run-time dispatch as before.
xae_t21n_uncap(Ty, Ks) ->
    case (is_atom(Ty) andalso
        (not (Ty =:= nil orelse Ty =:= [])) andalso
        maps:is_key(string:lowercase(al_str(Ty)), Ks)) of
        true -> al_sym(("__xae_b_tv:" ++ string:lowercase(al_str(Ty))));
        false -> case (is_list(Ty) andalso Ty =/= []) of
            true -> al_cons(xae_t21n_uncap(al_car(Ty), Ks), xae_t21n_uncap(al_cdr(Ty), Ks));
            false -> Ty
        end
    end.

%% Set of the lowercase names of `xs` (symbols or strings).
xae_t21n_low_set(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> xae_t21n_low_set(al_cdr(Xs), al_put(Acc, string:lowercase(al_str(al_car(Xs))), true))
    end.

%% Symbols of a list of names.
xae_t21n_syms(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_t21n_syms(al_cdr(Xs), al_cons(al_sym(al_car(Xs)), Acc))
    end.

%% Renames template definition `f` to `nm` (generic over `tps`) after rewriting its body under `cx`.
xae_t21n_spec_def(Nm, Tps, F, Cx) ->
    G = xae_t21n_def(F, Cx),
    [def | al_cons(case (is_list(Tps) andalso Tps =/= []) of
    true -> al_cons(Nm, Tps);
    false -> Nm
end, al_cdr(al_cdr(G)))].

%% Pre-stamps, for each top-level concrete impl of a single-parameter trait at a newtype, the body of every default
%% method the impl inherits, keyed `trait|type|method` (the runtime builds that default with this body).
xae_t21n_dflts(Forms, Cx, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = xae_unwrap_mod_top(al_car(Forms)),
            Args = case (is_list(F) andalso F =/= []) of
                true -> al_cdr(F);
                false -> nil
            end,
            Hdr = case ((xae_top_head(F) =:= "impl") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (not al_truthy(xae_t15_impl_par_form_p(Args)))) of
                true -> al_car(Args);
                false -> nil
            end,
            Tnm = case ((is_list(Hdr) andalso Hdr =/= []) andalso
                is_atom(al_car(Hdr)) andalso
                (not al_null(al_car(Hdr)))) of
                true -> string:lowercase(al_str(al_car(Hdr)));
                false -> ""
            end,
            Tg = case ((is_list(Hdr) andalso Hdr =/= []) andalso
                al_pairp(al_cdr(Hdr)) andalso
                al_null(al_cdr(al_cdr(Hdr)))) of
                true -> al_car(al_cdr(Hdr));
                false -> nil
            end,
            Tr = case (Tnm =:= "") of
                true -> nil;
                false -> maps:get(Tnm, al_at(al_at(Cx, 0), 1), nil)
            end,
            xae_t21n_dflts(
                al_cdr(Forms),
                Cx,
                case ((not (Tr =:= nil orelse Tr =:= [])) andalso
                    is_atom(Tg) andalso
                    (not (Tg =:= nil orelse Tg =:= [])) andalso
                    maps:is_key(string:lowercase(al_str(Tg)), al_at(Cx, 1)) andalso
                    al_pairp(al_at(Tr, 1)) andalso
                    al_null(al_cdr(al_at(Tr, 1)))) of
                    true ->
                        xae_t21n_dflt_ms(
                            al_at(Tr, 4),
                            Tnm,
                            string:lowercase(al_str(al_car(al_at(Tr, 1)))),
                            xae_t21n_norm(Tg),
                            al_cdr(Args),
                            Cx,
                            Acc
                        );
                    false -> Acc
                end
            )
    end.

%% Pre-stamps the inherited defaults among `ds` (raw trait default forms) of one newtype impl with items `items`.
% -spec xae_t21n_dflt_ms(any(), string(), string(), any(), any(), any(), any()) -> any().
xae_t21n_dflt_ms(Ds, Tnm, Tp, Tg, Items, Cx, Acc) ->
    case (not (is_list(Ds) andalso Ds =/= [])) of
        true -> Acc;
        false ->
            D = al_car(Ds),
            M = case (al_pairp(al_cdr(D)) andalso
                is_atom(al_car(al_cdr(D))) andalso
                (not al_null(al_car(al_cdr(D))))) of
                true -> string:lowercase(al_str(al_car(al_cdr(D))));
                false -> ""
            end,
            xae_t21n_dflt_ms(
                al_cdr(Ds),
                Tnm,
                Tp,
                Tg,
                Items,
                Cx,
                case ((M =:= "") orelse
                    (not al_null(xae_t21n_item_def(Items, M))) orelse
                    (not al_pairp(al_cdr(al_cdr(D))))) of
                    true -> Acc;
                    false ->
                        Cx2 = al_vec([al_at(Cx, 0), al_at(Cx, 1), al_at(Cx, 2), al_at(Cx, 3), al_put(#{}, Tp, Tg), #{}, nil]),
                        After = al_cdr(al_cdr(al_cdr(D))),
                        Tail = case ((is_list(After) andalso After =/= []) andalso al_pairp(al_cdr(After))) of
                            true -> al_cdr(al_cdr(After));
                            false -> nil
                        end,
                        Rest = case ((is_list(Tail) andalso Tail =/= []) andalso al_truthy(xae_trait_cap_form_p(al_car(Tail)))) of
                            true -> al_cdr(Tail);
                            false -> Tail
                        end,
                        {values, _Ctrs, Body} = xae_trait_split_ctrs(Rest, nil),
                        al_put(Acc, (Tnm ++ "|" ++ al_str(Tg) ++ "|" ++ M), xae_t21n_exs(Body, xae_t21n_param_env(al_nth(2, D), #{}, Cx2), Cx2, nil))
                end
            )
    end.

%% Default method clause an impl inherits: `xae-trait-default-form`, with the body pre-stamped by T21A.6 when the impl
%% target is a newtype, so trait calls inside the inherited body resolve at the newtype as compiled code does.
% -spec xae_t21n_default_form(any(), string(), any(), string(), string(), any()) -> any().
xae_t21n_default_form(Rec, Tp, Tysym, Tname, Ty, Smap) ->
    Sb = al_map_get_or(al_map_get_or(Smap, '__t21n_dflt', #{}), (Tname ++ "|" ++ Ty ++ "|" ++ al_at(Rec, 0)), nil),
    case (Sb =:= nil orelse Sb =:= []) of
        true -> xae_trait_default_form(Rec, Tp, Tysym);
        false ->
            ([
    def,
    al_sym(al_at(Rec, 0)),
    xae_subst_param_types(al_at(Rec, 1), Tp, Tysym, nil),
    '->',
    xae_subst_tparam(al_at(Rec, 2), Tp, Tysym)
] ++ (al_at(al_at(Rec, 7), 0) ++ Sb))
    end.

%% Impl key carried by a `pack-dyn` operand list's unforgeable third marker (a key-marker symbol, or the marker list
%% `(key-marker spec ...)` of xae-t21n-pack), or "" when it has none.
% -spec xae_t21n_pack_okey(any()) -> string().
xae_t21n_pack_okey(Args) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_pairp(al_cdr(al_cdr(Args))) andalso
        al_null(al_cdr(al_cdr(al_cdr(Args))))) of
        true ->
            M = al_car(al_cdr(al_cdr(Args))),
            case al_truthy(xae_t21n_key_sym_p(M)) of
                true -> S = al_str(M),
                al_sub(S, al_len(xae_t21n_key_pfx()), al_len(S));
                false -> case ((is_list(M) andalso M =/= []) andalso
                    al_truthy(xae_t21n_key_sym_p(al_car(M))) andalso
                    al_truthy(xae_t21n_spec_syms_p(al_cdr(M)))) of
                    true -> S_1 = al_str(al_car(M)),
                    al_sub(S_1, al_len(xae_t21n_key_pfx()), al_len(S_1));
                    false -> ""
                end
            end;
        false -> ""
    end.

%% True for an unforgeable `pack-dyn` impl-key marker symbol.
% -spec xae_t21n_key_sym_p(any()) -> boolean().
xae_t21n_key_sym_p(X) ->
    case is_atom(X) of
        true ->
            case (not (X =:= nil orelse X =:= [])) of
                true ->
                    xae_str_pfx_p(al_str(X), xae_t21n_key_pfx());
                false -> nil
            end;
        false -> nil
    end.

%% True when `xs` is a non-empty proper list of unforgeable specialization symbols.
% -spec xae_t21n_spec_syms_p(any()) -> boolean().
xae_t21n_spec_syms_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case (not (is_atom(al_car(Xs)) andalso
                (not al_null(al_car(Xs))) andalso
                al_truthy(xae_str_pfx_p(al_str(al_car(Xs)), xae_t21n_spec_pfx())))) of
                true -> nil;
                false -> case al_null(al_cdr(Xs)) of
                    true -> true;
                    false -> xae_t21n_spec_syms_p(al_cdr(Xs))
                end
            end
        end
    end.

%% Specialization symbols of a `pack-dyn` operand list's marker list (xae-t21n-pack), or nil for any other operand list.
xae_t21n_pack_ospecs(Args) ->
    case (xae_t21n_pack_okey(Args) =:= "") of
        true -> nil;
        false ->
            M = al_car(al_cdr(al_cdr(Args))),
            case (is_list(M) andalso M =/= []) of
                true -> al_cdr(M);
                false -> nil
            end
    end.

%% The specialization among `specs` of method `mnm` of trait `otr`'s parameterized impl under impl key `key` (the
%% method a vtable slot calls), or nil.
% -spec xae_t21n_pack_slot_fn(any(), string(), string(), string()) -> any().
xae_t21n_pack_slot_fn(Specs, Otr, Key, Mnm) ->
    case (not (is_list(Specs) andalso Specs =/= [])) of
        true -> nil;
        false -> case al_truthy(begin
            Pr = xae_t21n_spec_parse(al_str(al_car(Specs))),
            ((al_at(Pr, 0) =:= "b") andalso (al_at(Pr, 1) =:= (Otr ++ " " ++ Key ++ " " ++ Mnm)))
        end) of
            true -> al_car(Specs);
            false -> xae_t21n_pack_slot_fn(al_cdr(Specs), Otr, Key, Mnm)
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

al_try_parse_lisp(S) when is_list(S) -> alien_rt:try_parse_lisp(S);
al_try_parse_lisp(_) -> erlang:error(badarg).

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

al_int(X) when is_integer(X) -> X;
al_int(X) when is_float(X) -> trunc(X);
al_int(S) when is_list(S) ->
    case string:to_integer(string:trim(S, leading)) of
        {N, _} when is_integer(N) -> N;
        _ -> 0
    end.

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

