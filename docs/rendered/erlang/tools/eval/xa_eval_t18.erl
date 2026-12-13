% [Alien pure view (erlang) | 114 fns, 0 structs | 10 effectful]
-module(alien_mod).
-export([xae_t18_dflt_tag/0, xae_t18_rec_pat_p/1, xae_t18_ty_pat_p/1, xae_t18_valid_var_sym_p/1, xae_t18_parse_rec_pat/4, xae_t18_parse_ty_pat/1, xae_t18_lenv_tpset/1, xae_t18_type_test_p/4, xae_t18_rt_type_valid_p/3, xae_t18_smv_type_valid_p/3, xae_t18_match_record/4, xae_t18_match_type/4, xae_t18_finish_arm_d/4, xae_t18_typed_match_p/2, xae_t18_smv_typed_match_p/2, xae_t18_pat_dups_rec/3, xae_t18_pat_or_vars_rec/3, xae_t18_validate_pat_rt/4, xae_t18_chk_no_dflt_in_or/2, xae_t18_smv_pt_chk_rec/4, xae_t18_smv_pt_chk_ty/4, xae_t18_smv_pt_chk_or/4, xae_t18_smv_pt_chk_or_list/4, xae_t18_rec_extract_items/3, xae_t18_smv_add_binders_dup/2, xae_t18_add_binders_set/2, xae_t18_walk_pat_dflts/2, xae_t18_walk_cls_dflts/2, xae_t18_parse_some/2, xae_t18_parse_ifmatch/2, xae_t18_eval_some_d/5, xae_t18_eval_ifmatch_d/5, xae_t18_smv_walk_some/3, xae_t18_smv_walk_ifmatch/3, xae_t18_smv_some_binders/2, xae_t18_pv_some/2, xae_t18_pv_ifmatch/2, xae_t18_validate_some_types/5, xae_t18_validate_ifmatch_types/5, xae_t18_mod_rw_rec_pat/5, xae_t18_mod_rw_some/5, xae_t18_mod_rw_ifmatch/5, xae_t18_mac_exp_pat/6, xae_t18_mac_exp_some/8, xae_t18_mac_exp_ifmatch/8, xae_t18_mac_uses_pat_dflts/3, xae_t18_mac_uses_some/4, xae_t18_mac_uses_ifmatch/4, xae_t18_smv_find_or_ty/2, xae_t18_smv_find_or_rec/2, xae_t18b_dyn_trait_in/4, xae_t18b_chk_bi_opaque/5, xae_t18b_chk_pat_opaque/6]).

%% Unique sentinel marking pending Phase 2 record defaults inside a Phase 1 lenv prefix.
xae_t18_dflt_tag() ->
    nil.

%% True when `pat` is a `(record ...)` pattern form.
% -spec xae_t18_rec_pat_p(any()) -> boolean().
xae_t18_rec_pat_p(Pat) ->
    ((is_list(Pat) andalso Pat =/= []) andalso
        is_atom(al_car(Pat)) andalso
        (not al_null(al_car(Pat))) andalso
        (string:lowercase(al_str(al_car(Pat))) =:= "record")).

%% True when `pat` is a `(: ...)` type pattern form.
% -spec xae_t18_ty_pat_p(any()) -> boolean().
xae_t18_ty_pat_p(Pat) ->
    ((is_list(Pat) andalso Pat =/= []) andalso
        is_atom(al_car(Pat)) andalso
        (not al_null(al_car(Pat))) andalso
        (string:lowercase(al_str(al_car(Pat))) =:= ":")).

%% True when `x` is a valid non-nil, non-t, non-`_`, non-keyword variable symbol for binding forms.
% -spec xae_t18_valid_var_sym_p(any()) -> boolean().
xae_t18_valid_var_sym_p(X) ->
    case ((X =:= nil orelse X =:= []) orelse (X =:= true) orelse (not is_atom(X))) of
        true -> nil;
        false ->
            S = string:lowercase(al_str(X)),
            ((not (S =:= "nil")) andalso
                (not (S =:= "t")) andalso
                (not (S =:= "_")) andalso
                (not al_truthy(xae_t15_kw_sym_p(S))))
    end.

%% True when `x` is the symbol `t` or `nil` (returns "t", "nil", or nil).
% local
xae_t18_bool_lit_name(X) ->
    case (X =:= nil orelse X =:= []) of
        true -> "nil";
        false -> case (X =:= true) of
            true -> "t";
            false -> case is_atom(X) of
                true -> S = string:lowercase(al_str(X)),
                case (S =:= "nil") of
                    true -> "nil";
                    false -> case (S =:= "t") of
                        true -> "t";
                        false -> nil
                    end
                end;
                false -> nil
            end
        end
    end.

%% Validates the binder slot of `(:k :opt x dflt)`, rejecting t/nil (pun diagnostic) and refutable patterns.
% local
% -spec xae_t18_chk_dflt_binder(any(), any(), any(), any(), any()) -> boolean().
xae_t18_chk_dflt_binder(Fp, K, X, AllowAdt, DvarP) ->
    Bl = xae_t18_bool_lit_name(X),
    case (not (Bl =:= nil orelse Bl =:= [])) of
        true -> xae_raise(("Match error: record pattern pun " ++ xae_format_sexp(Fp) ++ " cannot bind " ++ Bl ++ "; write (" ++ xae_format_sexp(K) ++ " name)"));
        false -> case (not is_atom(X)) of
            true -> xae_raise(("Match error: record pattern default for " ++ xae_format_sexp(K) ++ " needs a binder or _ (a refutable pattern cannot follow a default)"));
            false -> case al_truthy(begin
                Low = string:lowercase(al_str(X)),
                case (not (Low =:= "_")) of true -> DvarP(Low); false -> nil end
            end) of
                true -> xae_raise(("Match error: record pattern default for " ++ string:lowercase(al_str(K)) ++ " needs a binder or _ (a variant is not a binder)"));
                false -> true
            end
        end
    end.

%% Raises the canonical malformed record field pattern diagnostic for `fp`.
% local
xae_t18_bad_fpat(Fp) ->
    xae_raise(("Match error: malformed record field pattern " ++ xae_format_sexp(Fp) ++ ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)")).

%% True when `x` is the keyword symbol `:opt` (case-insensitive).
% local
% -spec xae_t18_opt_kw_p(any()) -> boolean().
xae_t18_opt_kw_p(X) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (string:lowercase(al_str(X)) =:= ":opt")).

%% Parses one record field pattern into `#(klow ksym mode subpat dflt fp)` with exact Section 6 diagnostics.
% local
% -spec xae_t18_parse_fpat(any(), any(), boolean(), boolean(), any()) -> any().
xae_t18_parse_fpat(Fp, Seen, InOr, AllowAdt, DvarP) ->
    N = case (is_list(Fp) andalso Fp =/= []) of
        true -> xae_proper_list_len_loop(Fp, 0);
        false -> -1
    end,
    case ((N < 1) orelse (N > 4)) of
        true -> xae_t18_bad_fpat(Fp);
        false ->
            K = al_car(Fp),
            Klow = case (is_atom(K) andalso (not (K =:= nil orelse K =:= []))) of
                true -> string:lowercase(al_str(K));
                false -> ""
            end,
            case (not al_truthy(xae_t15_kw_sym_p(Klow))) of
                true -> xae_raise(("Match error: record pattern key must be a keyword symbol, got " ++ xae_format_sexp(K)));
                false -> case maps:is_key(Klow, Seen) of
                    true -> xae_raise(("Match error: duplicate record pattern key " ++ xae_format_sexp(K)));
                    false -> case (N =:= 1) of
                        true -> Ks = al_str(K),
                        Bstr = al_sub(Ks, 1, al_len(Ks)),
                        Blow = string:lowercase(Bstr),
                        case ((Blow =:= "t") orelse (Blow =:= "nil")) of
                            true -> xae_raise(("Match error: record pattern pun " ++ xae_format_sexp(Fp) ++ " cannot bind " ++ Blow ++ "; write (" ++ xae_format_sexp(K) ++ " name)"));
                            false -> case ((not (Blow =:= "_")) andalso al_truthy(DvarP(Blow))) of
                                true -> xae_raise(("Match error: record pattern pun (" ++ Klow ++ ") names a variant; write (" ++ Klow ++ " name)"));
                                false -> al_vec([Klow, al_sym(Klow), pun, al_sym(Bstr), nil, Fp])
                            end
                        end;
                        false -> case (N =:= 2) of
                            true -> case al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(Fp)))) of
                                true -> xae_t18_bad_fpat(Fp);
                                false -> al_vec([Klow, al_sym(Klow), req, al_car(al_cdr(Fp)), nil, Fp])
                            end;
                            false -> case (N =:= 3) of
                                true -> case (not al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(Fp))))) of
                                    true -> xae_t18_bad_fpat(Fp);
                                    false -> al_vec([Klow, al_sym(Klow), opt, al_nth(2, Fp), nil, Fp])
                                end;
                                false -> case (not al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(Fp))))) of
                                    true -> xae_t18_bad_fpat(Fp);
                                    false -> case al_truthy(InOr) of
                                        true -> xae_raise("Match error: record pattern defaults are not allowed inside an or pattern");
                                        false -> xae_t18_chk_dflt_binder(Fp, K, al_nth(2, Fp), AllowAdt, DvarP),
                                        al_vec([Klow, al_sym(Klow), dflt, al_nth(2, Fp), al_nth(3, Fp), Fp])
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Walks `(cdr pat)` of a `(record ...)` pattern into `#(closed fields)` in written order.
% local
% -spec xae_t18_parse_rec_loop(any(), any(), any(), boolean(), boolean(), any()) -> any().
xae_t18_parse_rec_loop(Xs, Seen, Acc, InOr, AllowAdt, DvarP) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_vec([true, lists:reverse(Acc)]);
        false ->
            El = al_car(Xs),
            Rest = al_cdr(Xs),
            case (is_atom(El) andalso
                (not (El =:= nil orelse El =:= [])) andalso
                (string:lowercase(al_str(El)) =:= "&open")) of
                true ->
                    case (Rest =:= nil orelse Rest =:= []) of
                        true -> al_vec([nil, lists:reverse(Acc)]);
                        false -> xae_raise("Match error: &open must end a record pattern")
                    end;
                false ->
                    Fld = xae_t18_parse_fpat(El, Seen, InOr, AllowAdt, DvarP),
                    xae_t18_parse_rec_loop(
                        Rest,
                        al_put(Seen, al_at(Fld, 0), true),
                        al_cons(Fld, Acc),
                        InOr,
                        AllowAdt,
                        DvarP
                    )
            end
    end.

%% Validates and parses `(record fpat ... [&open])` into `#(closed fields)`.
% -spec xae_t18_parse_rec_pat(any(), boolean(), boolean(), any()) -> any().
xae_t18_parse_rec_pat(Pat, InOr, AllowAdt, DvarP) ->
    case (not al_truthy(xae_proper_list_p(al_cdr(Pat)))) of
        true -> xae_raise("match: invalid pattern list");
        false -> xae_t18_parse_rec_loop(al_cdr(Pat), #{}, nil, InOr, AllowAdt, DvarP)
    end.

%% Validates and parses `(: p T)` into `(p . T)`, raising the exact Section 6 diagnostic if malformed.
xae_t18_parse_ty_pat(Pat) ->
    case ((is_list(Pat) andalso Pat =/= []) andalso
        al_truthy(xae_proper_list_p(al_cdr(Pat))) andalso
        (xae_proper_list_len_loop(al_cdr(Pat), 0) =:= 2)) of
        true -> al_cons(al_car(al_cdr(Pat)), al_nth(2, Pat));
        false -> xae_raise(("Match error: type pattern expects (: pattern type), got " ++ xae_format_sexp(Pat)))
    end.

%% Extracts the active generic type-parameter map from an evaluator lexical environment, or an empty map.
xae_t18_lenv_tpset(Lenv) ->
    Hit = xae_lenv_find('__xa_tscope', Lenv),
    case ((is_list(Hit) andalso Hit =/= []) andalso al_pairp(al_cdr(Hit))) of
        true -> al_car(al_cdr(Hit));
        false -> #{}
    end.

%% Evaluates a builtin leaf type name against `val`, returning `(ok . bool)` or `'unknown` if not a builtin leaf.
% local
% -spec xae_t18_leaf_test(string(), any()) -> any().
xae_t18_leaf_test(S, Val) ->
    case ((S =:= "i64") orelse (S =:= "fixnum")) of
        true -> al_cons(ok, case is_number(Val) of
    true ->
        case (not is_float(Val)) of true -> xae_fix61p(Val); false -> nil end;
    false -> nil
end);
        false -> case ((S =:= "int") orelse (S =:= "integer")) of
            true -> al_cons(ok, (is_number(Val) andalso (not is_float(Val))));
            false -> case ((S =:= "num") orelse (S =:= "number")) of
                true -> al_cons(ok, (is_number(Val) orelse is_float(Val)));
                false -> case ((S =:= "f64") orelse (S =:= "float")) of
                    true -> al_cons(ok, is_float(Val));
                    false -> case ((S =:= "str") orelse (S =:= "string")) of
                        true -> al_cons(ok, is_list(Val));
                        false -> case ((S =:= "sym") orelse (S =:= "symbol")) of
                            true -> al_cons(ok, (is_atom(Val) andalso (not (Val =:= nil orelse Val =:= []))));
                            false -> case ((S =:= "bool") orelse (S =:= "boolean")) of
                                true -> al_cons(ok, ((Val =:= true) orelse (Val =:= nil orelse Val =:= [])));
                                false -> case (S =:= "nil") of
                                    true -> al_cons(ok, (Val =:= nil orelse Val =:= []));
                                    false -> case (S =:= "any") of
                                        true -> al_cons(ok, true);
                                        false -> case (S =:= "list") of
                                            true -> al_cons(ok, ((Val =:= nil orelse Val =:= []) orelse (is_list(Val) andalso Val =/= [])));
                                            false -> case (S =:= "pair") of
                                                true -> al_cons(ok, (is_list(Val) andalso Val =/= []));
                                                false -> case ((S =:= "vec") orelse (S =:= "vector") orelse (S =:= "tuple")) of
                                                    true -> al_cons(ok, xae_vecp(Val));
                                                    false -> case (S =:= "pvec") of
                                                        true -> al_cons(ok, case al_truthy(xae_plain_vec_p(Val)) of true -> al_vecp(Val); false -> nil end);
                                                        false -> case (S =:= "map") of
                                                            true -> al_cons(ok, xae_mapp(Val));
                                                            false -> case (S =:= "strbuf") of
                                                                true -> al_cons(ok, strbufp(Val));
                                                                false -> case (S =:= "slice") of
                                                                    true -> al_cons(ok, slicep(Val));
                                                                    false -> case ((S =:= "fn") orelse (S =:= "function")) of
                                                                        true -> al_cons(ok, case al_truthy(functionp(Val)) of true -> (not al_truthy(xae_futurep(Val))); false -> nil end);
                                                                        false -> case (S =:= "pid") of
                                                                            true -> al_cons(ok, is_pid(Val));
                                                                            false -> case (S =:= "future") of
                                                                                true -> al_cons(ok, xae_futurep(Val));
                                                                                false -> case (S =:= "i64-vec") of
                                                                                    true -> al_cons(ok, (is_tuple(Val) andalso element(1, Val) =:= al_vec));
                                                                                    false -> case (S =:= "f64-vec") of
                                                                                        true -> al_cons(ok, (is_tuple(Val) andalso element(1, Val) =:= al_vec));
                                                                                        false -> case (S =:= "f32-vec") of
                                                                                            true -> al_cons(ok, (is_tuple(Val) andalso element(1, Val) =:= al_vec));
                                                                                            false -> case (S =:= "i32-vec") of
                                                                                                true -> al_cons(ok, (is_tuple(Val) andalso element(1, Val) =:= al_vec));
                                                                                                false -> case (S =:= "u8-vec") of
                                                                                                    true -> al_cons(ok, (is_tuple(Val) andalso element(1, Val) =:= al_vec));
                                                                                                    false -> unknown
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

%% True when `s` is a testable builtin leaf type name.
% local
% -spec xae_t18_builtin_leaf_p(string()) -> boolean().
xae_t18_builtin_leaf_p(S) ->
    al_pairp(xae_t18_leaf_test(S, nil)).

%% Tests `val` against a nominal struct, newtype, or ADT name in `smap`, returning `(ok . bool)` or `'unknown`.
% local
xae_t18_nominal_test(Nm, Val, Smap) ->
    St = xae_struct_lookup(Nm, Smap),
    case (not (St =:= nil orelse St =:= [])) of
        true -> al_cons(ok, (not al_null(xae_pattern_payload(Val, al_car(St), al_wrap((al_cdr(St) + 1)), Smap))));
        false ->
            Low = string:lowercase(al_str(Nm)),
            Dt = maps:get(al_sym(("__dtype:" ++ Low)), Smap, nil),
            case al_truthy(xae_t21a_is_newtype_p(Low, Smap)) of
                true -> al_cons(ok, xae_t21a_type_pat_test(Low, Val, Smap));
                false -> case (Dt =:= nil orelse Dt =:= []) of
                    true -> unknown;
                    false -> al_cons(ok, case al_truthy(xae_plain_vec_p(Val)) of
    true ->
        case (al_len(Val) >= 1) of
            true ->
                begin
                    Tg = al_at(Val, 0),
                    case is_number(Tg) of
                        true ->
                            case (not is_float(Tg)) of
                                true ->
                                    case al_truthy(xae_fix61p(Tg)) of
                                        true ->
                                            ((Tg >= al_car(Dt)) andalso (Tg < al_wrap((al_car(Dt) + al_cdr(Dt)))));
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
end)
                end
            end
    end.

%% Tests every field of a parsed record type against map value `val` using strict T18 field tests.
% local
% -spec xae_t18_rectype_fields_test(any(), any(), any(), any(), integer()) -> any().
xae_t18_rectype_fields_test(Fields, Val, Smap, Tpset, PresentCnt) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> {values, true, PresentCnt};
        false ->
            F = al_car(Fields),
            Ksym = al_sym(al_at(F, 0)),
            Optp = al_at(F, 1),
            Ft = al_at(F, 2),
            Fv = maps:get(Ksym, Val, nil),
            Pres = case al_truthy(Fv) of
                true -> true;
                false -> maps:is_key(Ksym, Val)
            end,
            case ((not al_truthy(Optp)) andalso (not al_truthy(Pres))) of
                true -> {values, nil, 0};
                false -> case (not al_truthy(Pres)) of
                    true -> xae_t18_rectype_fields_test(al_cdr(Fields), Val, Smap, Tpset, PresentCnt);
                    false -> case (not al_truthy(xae_t18_type_test_p(Ft, Fv, Smap, Tpset))) of
                        true -> {values, nil, 0};
                        false -> xae_t18_rectype_fields_test(al_cdr(Fields), Val, Smap, Tpset, al_wrap((PresentCnt + 1)))
                    end
                end
            end
    end.

%% Tests an `(or T1 ...)` type pattern member list against `val`.
% local
% -spec xae_t18_or_type_test(any(), any(), any(), any()) -> boolean().
xae_t18_or_type_test(Ts, Val, Smap, Tpset) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> nil;
        false -> case al_truthy(xae_t18_type_test_p(al_car(Ts), Val, Smap, Tpset)) of
            true -> true;
            false -> xae_t18_or_type_test(al_cdr(Ts), Val, Smap, Tpset)
        end
    end.

%% Tests a compound expanded type `(hs ...)` against `val` per Contract Section 3.
% local
% -spec xae_t18_compound_type_test(any(), any(), any(), any(), any()) -> boolean().
xae_t18_compound_type_test(Ty, RawTy, Val, Smap, Tpset) ->
    Hd = al_car(Ty),
    Args = al_cdr(Ty),
    Hs = string:lowercase(al_str(Hd)),
    N = xae_proper_list_len_loop(Args, 0),
    case (N < 0) of
        true -> xae_raise(("Match error: type pattern cannot test " ++ xae_format_sexp(RawTy)));
        false -> case ((Hs =:= "quote") andalso (N =:= 1)) of
            true -> Qv = al_car(Args),
            case (is_atom(Qv) andalso
                (not (Qv =:= nil orelse Qv =:= [])) andalso
                (not (Qv =:= true)) andalso
                (al_len(al_str(Qv)) > 0)) of
                true -> (Val =:= Qv);
                false -> xae_raise(("Type error: invalid quoted type '" ++ xae_format_sexp(Qv) ++ ", expected a symbol literal"))
            end;
            false -> case ((Hs =:= "?") andalso (N =:= 1)) of
                true -> case (Val =:= nil orelse Val =:= []) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xae_t18_type_test_p(al_car(Args), Val, Smap, Tpset)
                end;
                false -> case ((Hs =:= "or") andalso (N >= 1)) of
                    true -> xae_t18_or_type_test(Args, Val, Smap, Tpset);
                    false -> case al_truthy(xae_t15_record_head_p(Hs)) of
                        true -> case (not al_truthy(xae_mapp(Val))) of
                            true -> nil;
                            false ->
                                Rec = xae_t15_parse_record(Ty),
                                Bv = case al_truthy(xae_nan_map_p(Val)) of
                                    true -> xae_nan_map_base(Val);
                                    false -> Val
                                end,
                                {values, Ok, Pcnt} = xae_t18_rectype_fields_test(al_at(Rec, 1), Bv, Smap, Tpset, 0),
                                case al_truthy(Ok) of
                                    true ->
                                        ((not al_truthy(al_at(Rec, 0))) orelse (xae_map_len_val(Val) =:= Pcnt));
                                    false -> nil
                                end
                        end;
                        false -> case ((Hs =:= "struct") andalso (N =:= 1) andalso is_atom(al_car(Args))) of
                            true -> xae_t18_type_test_p(al_car(Args), Val, Smap, Tpset);
                            false -> case ((Hs =:= "list") andalso (N =:= 1)) of
                                true -> ((Val =:= nil orelse Val =:= []) orelse (is_list(Val) andalso Val =/= []));
                                false -> case ((Hs =:= "pair") andalso (N =:= 2)) of
                                    true -> (is_list(Val) andalso Val =/= []);
                                    false -> case (((Hs =:= "vec") orelse (Hs =:= "vector")) andalso ((N =:= 1) orelse (N =:= 2))) of
                                        true -> xae_vecp(Val);
                                        false -> case ((Hs =:= "tuple") andalso (N >= 1)) of
                                            true -> xae_vecp(Val);
                                            false -> case ((Hs =:= "pvec") andalso (N =:= 1)) of
                                                true -> case al_truthy(xae_plain_vec_p(Val)) of true -> al_vecp(Val); false -> nil end;
                                                false -> case ((Hs =:= "map") andalso (N =:= 2)) of
                                                    true -> xae_mapp(Val);
                                                    false -> case (((Hs =:= "fn") orelse (Hs =:= "function")) andalso ((N =:= 2) orelse (N =:= 3))) of
                                                        true -> case al_truthy(functionp(Val)) of true -> (not al_truthy(xae_futurep(Val))); false -> nil end;
                                                        false -> case ((Hs =:= "pid") andalso (N =:= 1)) of
                                                            true -> is_pid(Val);
                                                            false -> case ((Hs =:= "future") andalso (N =:= 1)) of
                                                                true -> xae_futurep(Val);
                                                                false -> case ((Hs =:= "i64-vec") andalso (N =:= 1)) of
                                                                    true -> (is_tuple(Val) andalso element(1, Val) =:= al_vec);
                                                                    false -> case ((Hs =:= "f64-vec") andalso (N =:= 1)) of
                                                                        true -> (is_tuple(Val) andalso element(1, Val) =:= al_vec);
                                                                        false -> case ((Hs =:= "f32-vec") andalso (N =:= 1)) of
                                                                            true -> (is_tuple(Val) andalso element(1, Val) =:= al_vec);
                                                                            false -> case ((Hs =:= "i32-vec") andalso (N =:= 1)) of
                                                                                true -> (is_tuple(Val) andalso element(1, Val) =:= al_vec);
                                                                                false -> case ((Hs =:= "u8-vec") andalso (N =:= 1)) of
                                                                                    true -> (is_tuple(Val) andalso element(1, Val) =:= al_vec);
                                                                                    false -> case ((Hs =:= "dyn") andalso (N =:= 1)) of
                                                                                        true -> Sp = xae_t18b_try_parse_dyn_spec(al_car(Args)),
                                                                                        xae_raise(
                                                                                            ("Match error: type pattern cannot test (dyn " ++ case (Sp =:= nil orelse Sp =:= []) of
                                                                                                true -> xae_format_sexp(al_car(Args));
                                                                                                false -> al_at(Sp, 0)
                                                                                            end ++ "); call a trait method instead")
                                                                                        );
                                                                                        false -> case al_truthy(xae_t12_refine_p(Ty, Smap, Tpset)) of
                                                                                            true -> xae_t18_type_test_p(al_car(Ty), Val, Smap, Tpset);
                                                                                            false -> Nr = xae_t18_nominal_test(Hd, Val, Smap),
                                                                                            case (is_list(Nr) andalso Nr =/= []) of
                                                                                                true -> al_cdr(Nr);
                                                                                                false -> xae_raise(("Match error: type pattern cannot test " ++ xae_format_sexp(RawTy)))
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

%% Evaluates runtime type test `test(T, val)` for `(: p T)` after expanding type aliases.
% -spec xae_t18_type_test_p(any(), any(), any(), any()) -> boolean().
xae_t18_type_test_p(RawTy, Val, Smap, Tpset) ->
    Ty = xae_expand_type(RawTy, Smap, Tpset, #{}, #{}),
    case (Ty =:= nil orelse Ty =:= []) of
        true -> (Val =:= nil orelse Val =:= []);
        false -> case is_atom(Ty) of
            true -> Low = string:lowercase(al_str(Ty)),
            case maps:is_key(Low, Tpset) of
                true -> xae_raise(("Match error: type pattern cannot test " ++ xae_format_sexp(RawTy)));
                false ->
                    Lr = xae_t18_leaf_test(Low, Val),
                    case (is_list(Lr) andalso Lr =/= []) of
                        true -> al_cdr(Lr);
                        false ->
                            Nr = xae_t18_nominal_test(Ty, Val, Smap),
                            case (is_list(Nr) andalso Nr =/= []) of
                                true -> al_cdr(Nr);
                                false -> xae_raise(("Match error: type pattern cannot test " ++ xae_format_sexp(RawTy)))
                            end
                    end
            end;
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty)) andalso (not al_null(al_car(Ty)))) of
                true -> xae_t18_compound_type_test(Ty, RawTy, Val, Smap, Tpset);
                false -> xae_raise(("Match error: type pattern cannot test " ++ xae_format_sexp(RawTy)))
            end
        end
    end.

%% Validates every field type of a parsed record type using `chk-fn`.
% local
% -spec xae_t18_chk_rec_ftypes(any(), any()) -> boolean().
xae_t18_chk_rec_ftypes(Fields, ChkFn) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> true;
        false ->
            ChkFn(al_at(al_car(Fields), 2)),
            xae_t18_chk_rec_ftypes(al_cdr(Fields), ChkFn)
    end.

%% Validates every member of a type list using `chk-fn`.
% local
% -spec xae_t18_chk_ty_list(any(), any()) -> boolean().
xae_t18_chk_ty_list(Ts, ChkFn) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> true;
        false ->
            ChkFn(al_car(Ts)),
            xae_t18_chk_ty_list(al_cdr(Ts), ChkFn)
    end.

%% Validates a compound expanded type is testable, parameterized by nominal-exists predicate and recursive checker.
% local
% -spec xae_t18_chk_compound_ty(any(), any(), any(), any(), any()) -> boolean().
xae_t18_chk_compound_ty(Ty, RawTy, NomP, RefineP, RecChk) ->
    Hd = al_car(Ty),
    Args = al_cdr(Ty),
    Hs = string:lowercase(al_str(Hd)),
    N = xae_proper_list_len_loop(Args, 0),
    case (N < 0) of
        true -> xae_raise(("Match error: type pattern cannot test " ++ xae_format_sexp(RawTy)));
        false -> case ((Hs =:= "quote") andalso (N =:= 1)) of
            true -> Qv = al_car(Args),
            case (is_atom(Qv) andalso
                (not (Qv =:= nil orelse Qv =:= [])) andalso
                (not (Qv =:= true)) andalso
                (al_len(al_str(Qv)) > 0)) of
                true -> true;
                false -> xae_raise(("Type error: invalid quoted type '" ++ xae_format_sexp(Qv) ++ ", expected a symbol literal"))
            end;
            false -> case ((Hs =:= "?") andalso (N =:= 1)) of
                true -> RecChk(al_car(Args));
                false -> case ((Hs =:= "or") andalso (N >= 1)) of
                    true -> xae_t18_chk_ty_list(Args, RecChk);
                    false -> case al_truthy(xae_t15_record_head_p(Hs)) of
                        true -> xae_t18_chk_rec_ftypes(al_at(xae_t15_parse_record(Ty), 1), RecChk);
                        false -> case ((Hs =:= "struct") andalso (N =:= 1) andalso is_atom(al_car(Args))) of
                            true -> RecChk(al_car(Args));
                            false -> case (((Hs =:= "list") andalso (N =:= 1)) orelse
                                ((Hs =:= "pair") andalso (N =:= 2)) orelse
                                (((Hs =:= "vec") orelse (Hs =:= "vector")) andalso ((N =:= 1) orelse (N =:= 2))) orelse
                                ((Hs =:= "tuple") andalso (N >= 1)) orelse
                                ((Hs =:= "pvec") andalso (N =:= 1)) orelse
                                ((Hs =:= "map") andalso (N =:= 2)) orelse
                                (((Hs =:= "fn") orelse (Hs =:= "function")) andalso ((N =:= 2) orelse (N =:= 3))) orelse
                                ((Hs =:= "pid") andalso (N =:= 1)) orelse
                                ((Hs =:= "future") andalso (N =:= 1)) orelse
                                (((Hs =:= "i64-vec") orelse
                                        (Hs =:= "f64-vec") orelse
                                        (Hs =:= "f32-vec") orelse
                                        (Hs =:= "i32-vec") orelse
                                        (Hs =:= "u8-vec")) andalso
                                    (N =:= 1))) of
                                true -> true;
                                false -> case ((Hs =:= "dyn") andalso (N =:= 1)) of
                                    true -> Sp = xae_t18b_try_parse_dyn_spec(al_car(Args)),
                                    xae_raise(
                                        ("Match error: type pattern cannot test (dyn " ++ case (Sp =:= nil orelse Sp =:= []) of
                                            true -> xae_format_sexp(al_car(Args));
                                            false -> al_at(Sp, 0)
                                        end ++ "); call a trait method instead")
                                    );
                                    false -> case al_truthy(RefineP(Ty)) of
                                        true -> RecChk(al_car(Ty));
                                        false -> case al_truthy(NomP(Hs)) of
                                            true -> true;
                                            false -> xae_raise(("Match error: type pattern cannot test " ++ xae_format_sexp(RawTy)))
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

%% Validates at runtime that `raw-ty` in `(: p T)` is a testable type (even when an arm is not reached).
% -spec xae_t18_rt_type_valid_p(any(), any(), any()) -> boolean().
xae_t18_rt_type_valid_p(RawTy, Smap, Tpset) ->
    Ty = xae_expand_type(RawTy, Smap, Tpset, #{}, #{}),
    case (Ty =:= nil orelse Ty =:= []) of
        true -> true;
        false -> case is_atom(Ty) of
            true -> Low = string:lowercase(al_str(Ty)),
            case maps:is_key(Low, Tpset) of
                true -> xae_raise(("Match error: type pattern cannot test " ++ xae_format_sexp(RawTy)));
                false -> case al_truthy(xae_t18_builtin_leaf_p(Low)) of
                    true -> true;
                    false -> case ((not al_null(xae_struct_lookup(Ty, Smap))) orelse
                        al_truthy(xae_t21a_is_newtype_p(Low, Smap)) orelse
                        (not al_null(maps:get(al_sym(("__dtype:" ++ Low)), Smap, nil)))) of
                        true -> true;
                        false -> xae_raise(("Match error: type pattern cannot test " ++ xae_format_sexp(RawTy)))
                    end
                end
            end;
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty)) andalso (not al_null(al_car(Ty)))) of
                true -> xae_t18_chk_compound_ty(
                    Ty,
                    RawTy,
                    fun(Hs) -> case (not al_null(xae_struct_lookup(al_sym(Hs), Smap))) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case xae_t21a_is_newtype_p(Hs, Smap) of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        (not al_null(maps:get(al_sym(("__dtype:" ++ Hs)), Smap, nil)))
                                end
                        end end,
                    fun(X) -> xae_t12_refine_p(X, Smap, Tpset) end,
                    fun(Sub) -> xae_t18_rt_type_valid_p(Sub, Smap, Tpset) end
                );
                false -> xae_raise(("Match error: type pattern cannot test " ++ xae_format_sexp(RawTy)))
            end
        end
    end.

%% Static-audit counterpart checking that `raw-ty` in `(: p T)` is testable using `tbl` and enclosing `fntps`.
% -spec xae_t18_smv_type_valid_p(any(), any(), any()) -> boolean().
xae_t18_smv_type_valid_p(RawTy, Tbl, Fntps) ->
    Smap = al_map_get_or(Tbl, " smap", #{}),
    Sub = xae_smv_id_sub(maps:keys(Fntps), #{}),
    Ty0 = xae_smv_expand_type(RawTy, Sub, Tbl),
    Ty = case ((Ty0 =:= RawTy) andalso (al_len(Smap) > 0)) of
        true -> xae_expand_type(RawTy, Smap, Fntps, #{}, #{});
        false -> Ty0
    end,
    case (Ty =:= nil orelse Ty =:= []) of
        true -> true;
        false -> case is_atom(Ty) of
            true -> Low = string:lowercase(al_str(Ty)),
            case maps:is_key(Low, Fntps) of
                true -> xae_raise(("Match error: type pattern cannot test " ++ xae_format_sexp(RawTy)));
                false -> case al_truthy(xae_t18_builtin_leaf_p(Low)) of
                    true -> true;
                    false -> case ((not al_null(maps:get(("s:" ++ Low), Tbl, nil))) orelse
                        (not al_null(maps:get(("d:" ++ Low), Tbl, nil))) orelse
                        (not al_null(xae_struct_lookup(Ty, Smap))) orelse
                        al_truthy(xae_t21a_is_newtype_p(Low, Smap)) orelse
                        (not al_null(maps:get(al_sym(("__dtype:" ++ Low)), Smap, nil)))) of
                        true -> true;
                        false -> xae_raise(("Match error: type pattern cannot test " ++ xae_format_sexp(RawTy)))
                    end
                end
            end;
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty)) andalso (not al_null(al_car(Ty)))) of
                true -> xae_t18_chk_compound_ty(
                    Ty,
                    RawTy,
                    fun(Hs) -> case (not al_null(maps:get(("s:" ++ Hs), Tbl, nil))) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case (not al_null(maps:get(("d:" ++ Hs), Tbl, nil))) of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        case (not al_null(xae_struct_lookup(al_sym(Hs), Smap))) of
                                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                            _ ->
                                                case xae_t21a_is_newtype_p(Hs, Smap) of
                                                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                    _ ->
                                                        (not al_null(maps:get(al_sym(("__dtype:" ++ Hs)), Smap, nil)))
                                                end
                                        end
                                end
                        end end,
                    fun(X) -> case (al_len(Smap) > 0) of true -> xae_t12_refine_p(X, Smap, Fntps); false -> nil end end,
                    fun(Subt) -> xae_t18_smv_type_valid_p(Subt, Tbl, Fntps) end
                );
                false -> xae_raise(("Match error: type pattern cannot test " ++ xae_format_sexp(RawTy)))
            end
        end
    end.

%% Matches parsed record fields left-to-right in Phase 1 against host map `bv` (total key count `mlen`), deferring absent defaults into `lenv`.
% local
% -spec xae_t18_match_rec_fields(any(), any(), integer(), any(), any(), integer(), boolean()) -> any().
xae_t18_match_rec_fields(Fields, Bv, Mlen, Lenv, Genv, Pcnt, Closed) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true ->
            case (al_truthy(Closed) andalso (not (Mlen =:= Pcnt))) of
                true -> nil;
                false -> al_cons(true, Lenv)
            end;
        false ->
            F = al_car(Fields),
            Ksym = al_at(F, 1),
            Mode = al_at(F, 2),
            Sub = al_at(F, 3),
            Dflt = al_at(F, 4),
            Rv = maps:get(Ksym, Bv, nil),
            Pres = case al_truthy(Rv) of
                true -> true;
                false -> maps:is_key(Ksym, Bv)
            end,
            Np = case al_truthy(Pres) of
                true -> al_wrap((Pcnt + 1));
                false -> Pcnt
            end,
            case (Mode =:= pun) of
                true -> case (not al_truthy(Pres)) of
                    true -> nil;
                    false ->
                        Nl = case (Sub =:= '_') of
                            true -> Lenv;
                            false -> al_cons(al_cons(Sub, Rv), Lenv)
                        end,
                        xae_t18_match_rec_fields(al_cdr(Fields), Bv, Mlen, Nl, Genv, Np, Closed)
                end;
                false -> case (Mode =:= req) of
                    true -> case (not al_truthy(Pres)) of
                        true -> nil;
                        false ->
                            R1 = xae_match_pat(Sub, Rv, Lenv, Genv),
                            case (R1 =:= nil orelse R1 =:= []) of
                                true -> nil;
                                false -> xae_t18_match_rec_fields(al_cdr(Fields), Bv, Mlen, al_cdr(R1), Genv, Np, Closed)
                            end
                    end;
                    false -> case (Mode =:= opt) of
                        true -> R1_1 = xae_match_pat(
                            Sub,
                            case al_truthy(Pres) of
                                true -> Rv;
                                false -> nil
                            end,
                            Lenv,
                            Genv
                        ),
                        case (R1_1 =:= nil orelse R1_1 =:= []) of
                            true -> nil;
                            false -> xae_t18_match_rec_fields(al_cdr(Fields), Bv, Mlen, al_cdr(R1_1), Genv, Np, Closed)
                        end;
                        false -> case al_truthy(Pres) of
                            true ->
                                Nl_1 = case (Sub =:= '_') of
                                    true -> Lenv;
                                    false -> al_cons(al_cons(Sub, Rv), Lenv)
                                end,
                                xae_t18_match_rec_fields(al_cdr(Fields), Bv, Mlen, Nl_1, Genv, Np, Closed);
                            false ->
                                Nl_2 = al_cons([fun xae_t18_dflt_tag/0 | al_cons(Sub, Dflt)], Lenv),
                                xae_t18_match_rec_fields(al_cdr(Fields), Bv, Mlen, Nl_2, Genv, Np, Closed)
                        end
                    end
                end
            end
    end.

%% Phase 1 match handler for `(record fpat ... [&open])`.
xae_t18_match_record(Pat, Val, Lenv, Genv) ->
    Smap = xae_genv_structs(Genv),
    Rec = xae_t18_parse_rec_pat(
        Pat,
        nil,
        true,
        fun(Low) -> (not al_null(xae_dvar_lookup(al_sym(Low), Smap))) end
    ),
    case (not al_truthy(xae_mapp(Val))) of
        true -> nil;
        false ->
            Bv = case al_truthy(xae_nan_map_p(Val)) of
                true -> xae_nan_map_base(Val);
                false -> Val
            end,
            xae_t18_match_rec_fields(al_at(Rec, 1), Bv, xae_map_len_val(Val), Lenv, Genv, 0, al_at(Rec, 0))
    end.

%% Phase 1 match handler for `(: p T)`.
xae_t18_match_type(Pat, Val, Lenv, Genv) ->
    Pr = xae_t18_parse_ty_pat(Pat),
    Sub = al_car(Pr),
    RawTy = al_cdr(Pr),
    Smap = xae_genv_structs(Genv),
    Tpset = xae_t18_lenv_tpset(Lenv),
    case al_truthy(xae_t18_type_test_p(RawTy, Val, Smap, Tpset)) of
        true -> xae_match_pat(Sub, Val, Lenv, Genv);
        false -> nil
    end.

%% Returns true iff any entry between `cur` and `base` (by pointer identity) is a deferred Phase 2 default.
% local
% -spec xae_t18_has_dflt_p(any(), any()) -> boolean().
xae_t18_has_dflt_p(Cur, Base) ->
    case ((Cur =:= nil orelse Cur =:= []) orelse (Cur =:= Base)) of
        true -> nil;
        false -> case (al_pairp(al_car(Cur)) andalso (al_car(al_car(Cur)) =:= fun xae_t18_dflt_tag/0)) of
            true -> true;
            false -> xae_t18_has_dflt_p(al_cdr(Cur), Base)
        end
    end.

%% Splits the Phase 1 prefix `cur..base` into `(regular-bindings . written-order-defaults)`.
% local
xae_t18_split_arm_env(Cur, Base, Reg, Dflts) ->
    case ((Cur =:= nil orelse Cur =:= []) orelse (Cur =:= Base)) of
        true -> al_cons(Reg, Dflts);
        false -> case (al_pairp(al_car(Cur)) andalso (al_car(al_car(Cur)) =:= fun xae_t18_dflt_tag/0)) of
            true -> xae_t18_split_arm_env(al_cdr(Cur), Base, Reg, al_cons(al_cdr(al_car(Cur)), Dflts));
            false -> xae_t18_split_arm_env(al_cdr(Cur), Base, al_cons(al_car(Cur), Reg), Dflts)
        end
    end.

%% Prepends reversed regular bindings onto `base` while preserving original binding order.
% local
xae_t18_prepend_reg(Reg, Base) ->
    case (Reg =:= nil orelse Reg =:= []) of
        true -> Base;
        false -> xae_t18_prepend_reg(al_cdr(Reg), al_cons(al_car(Reg), Base))
    end.

%% Evaluates pending absent defaults in written order in the enclosing `base-lenv`, adding non-_ binders.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_t18_eval_dflts_d(any(), any(), any(), any(), integer()) -> any().
xae_t18_eval_dflts_d(Dflts, BaseLenv, OutLenv, Genv, D) ->
    case (Dflts =:= nil orelse Dflts =:= []) of
        true -> {values, OutLenv, Genv};
        false ->
            Entry = al_car(Dflts),
            Bsym = al_car(Entry),
            Dexpr = al_cdr(Entry),
            {values, Dv, Ng} = xae_eval_nt_d(Dexpr, BaseLenv, Genv, D),
            Nl = case (Bsym =:= '_') of
                true -> OutLenv;
                false -> al_cons(al_cons(Bsym, Dv), OutLenv)
            end,
            xae_t18_eval_dflts_d(al_cdr(Dflts), BaseLenv, Nl, Ng, D)
    end.

%% Runs Phase 2 for a matched arm: evaluates any deferred record defaults in enclosing `base-lenv`.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_t18_finish_arm_d(any(), any(), any(), integer()) -> any().
xae_t18_finish_arm_d(ArmLenv, BaseLenv, Genv, D) ->
    case (not al_truthy(xae_t18_has_dflt_p(ArmLenv, BaseLenv))) of
        true -> {values, ArmLenv, Genv};
        false ->
            Sp = xae_t18_split_arm_env(ArmLenv, BaseLenv, nil, nil),
            RegLenv = xae_t18_prepend_reg(al_car(Sp), BaseLenv),
            xae_t18_eval_dflts_d(al_cdr(Sp), BaseLenv, RegLenv, Genv, D)
    end.

%% Scans top-level pattern alternatives (flattening top-level `or`), tracking record/type arms, nil arms, and ADT owners.
% local
% -spec xae_t18_scan_top_pats(any(), any(), any(), any()) -> boolean().
xae_t18_scan_top_pats(Stk, DtFn, HasNil, FirstDt) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            P = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((P =:= nil orelse P =:= []) orelse
                (is_atom(P) andalso (string:lowercase(al_str(P)) =:= "nil"))) of
                true -> case (not (FirstDt =:= nil orelse FirstDt =:= [])) of
                    true -> true;
                    false -> xae_t18_scan_top_pats(Rem, DtFn, true, FirstDt)
                end;
                false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
                    true -> Hn = string:lowercase(al_str(al_car(P))),
                    case ((Hn =:= "record") orelse (Hn =:= ":")) of
                        true -> true;
                        false -> case (Hn =:= "or") of
                            true -> xae_t18_scan_top_pats(
                                (case al_truthy(xae_proper_list_p(al_cdr(P))) of
                                    true -> al_cdr(P);
                                    false -> nil
                                end ++ Rem),
                                DtFn,
                                HasNil,
                                FirstDt
                            );
                            false -> Dt = DtFn(Hn),
                            case (Dt =:= nil orelse Dt =:= []) of
                                true -> xae_t18_scan_top_pats(Rem, DtFn, HasNil, FirstDt);
                                false -> case al_truthy(HasNil) of
                                    true -> true;
                                    false -> case (FirstDt =:= nil orelse FirstDt =:= []) of
                                        true -> xae_t18_scan_top_pats(Rem, DtFn, HasNil, Dt);
                                        false -> case (not (Dt =:= FirstDt)) of
                                            true -> true;
                                            false -> xae_t18_scan_top_pats(Rem, DtFn, HasNil, FirstDt)
                                        end
                                    end
                                end
                            end
                        end
                    end;
                    false -> case is_atom(P) of
                        true -> Sn = string:lowercase(al_str(P)),
                        case ((Sn =:= "_") orelse (Sn =:= "else") orelse (Sn =:= "t")) of
                            true -> xae_t18_scan_top_pats(Rem, DtFn, HasNil, FirstDt);
                            false ->
                                Dt_1 = DtFn(Sn),
                                case (Dt_1 =:= nil orelse Dt_1 =:= []) of
                                    true -> xae_t18_scan_top_pats(Rem, DtFn, HasNil, FirstDt);
                                    false -> case al_truthy(HasNil) of
                                        true -> true;
                                        false -> case (FirstDt =:= nil orelse FirstDt =:= []) of
                                            true -> xae_t18_scan_top_pats(Rem, DtFn, HasNil, Dt_1);
                                            false -> case (not (Dt_1 =:= FirstDt)) of
                                                true -> true;
                                                false -> xae_t18_scan_top_pats(Rem, DtFn, HasNil, FirstDt)
                                            end
                                        end
                                    end
                                end
                        end;
                        false -> xae_t18_scan_top_pats(Rem, DtFn, HasNil, FirstDt)
                    end
                end
            end
    end.

%% Collects raw top-level arm patterns from raw match clauses.
% local
xae_t18_cls_pats(Cls, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_pairp(al_car(Cls)) of
            true -> xae_t18_cls_pats(al_cdr(Cls), al_cons(al_car(al_car(Cls)), Acc));
            false -> xae_t18_cls_pats(al_cdr(Cls), Acc)
        end
    end.

%% Collects top-level arm patterns from split SMV clauses `#(pat hasg guard body)`.
% local
xae_t18_scls_pats(Scls, Acc) ->
    case (Scls =:= nil orelse Scls =:= []) of
        true -> lists:reverse(Acc);
        false -> xae_t18_scls_pats(al_cdr(Scls), al_cons(al_at(al_car(Scls), 0), Acc))
    end.

%% Runtime typed-match detector per Contract Section 4 (record/: arm, nil beside variant, or >=2 data types).
% -spec xae_t18_typed_match_p(any(), any()) -> boolean().
xae_t18_typed_match_p(Cls, Smap) ->
    xae_t18_scan_top_pats(
        xae_t18_cls_pats(Cls, nil),
        fun(Hn) -> maps:get(al_sym(("__dvar_dt:" ++ Hn)), Smap, nil) end,
        nil,
        nil
    ).

%% Static-audit typed-match detector using `tbl`'s `"v:<name>"` variant-to-ADT map.
% -spec xae_t18_smv_typed_match_p(any(), any()) -> boolean().
xae_t18_smv_typed_match_p(Scls, Tbl) ->
    xae_t18_scan_top_pats(
        xae_t18_scls_pats(Scls, nil),
        fun(Hn) -> V = xae_smv_var(Tbl, Hn),
            case (V =:= nil orelse V =:= []) of
                true -> nil;
                false -> al_at(V, 0)
            end end,
        nil,
        nil
    ).

%% Adds a binder symbol (skipping `_`) to a runtime duplicate-check `seen` map.
% local
xae_t18_rt_add_binder(Sym0, Seen) ->
    case ((Sym0 =:= nil orelse Sym0 =:= []) orelse (Sym0 =:= '_')) of
        true -> Seen;
        false -> case maps:is_key(Sym0, Seen) of
            true -> xae_raise(("Match error: duplicate pattern variable " ++ al_str(Sym0)));
            false -> al_put(Seen, Sym0, true)
        end
    end.

%% Runtime duplicate-variable checker for `(record ...)` patterns.
xae_t18_pat_dups_rec(Pat, Genv, Seen) ->
    Smap = xae_genv_structs(Genv),
    Rec = xae_t18_parse_rec_pat(
        Pat,
        nil,
        true,
        fun(Low) -> (not al_null(xae_dvar_lookup(al_sym(Low), Smap))) end
    ),
    xae_t18_pat_dups_rec_loop(al_at(Rec, 1), Genv, Seen).

%% Helper folding runtime duplicate checks across parsed record fields.
% local
xae_t18_pat_dups_rec_loop(Fields, Genv, Seen) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Seen;
        false ->
            F = al_car(Fields),
            Mode = al_at(F, 2),
            Sub = al_at(F, 3),
            Ns = case ((Mode =:= pun) orelse (Mode =:= dflt)) of
                true -> xae_t18_rt_add_binder(Sub, Seen);
                false -> xae_pat_check_dups(Sub, Genv, Seen)
            end,
            xae_t18_pat_dups_rec_loop(al_cdr(Fields), Genv, Ns)
    end.

%% Runtime `or`-variable collector for `(record ...)` patterns.
xae_t18_pat_or_vars_rec(Pat, Genv, Acc) ->
    Smap = xae_genv_structs(Genv),
    Rec = xae_t18_parse_rec_pat(
        Pat,
        nil,
        true,
        fun(Low) -> (not al_null(xae_dvar_lookup(al_sym(Low), Smap))) end
    ),
    xae_t18_pat_or_vars_rec_loop(al_at(Rec, 1), Genv, Acc).

%% Helper collecting bound variables across parsed record fields.
% local
xae_t18_pat_or_vars_rec_loop(Fields, Genv, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Acc;
        false ->
            F = al_car(Fields),
            Mode = al_at(F, 2),
            Sub = al_at(F, 3),
            Na = case ((Mode =:= pun) orelse (Mode =:= dflt)) of
                true -> case ((Sub =:= nil orelse Sub =:= []) orelse (Sub =:= '_')) of
                    true -> Acc;
                    false -> al_put(Acc, Sub, true)
                end;
                false -> xae_pat_or_vars(Sub, Genv, Acc)
            end,
            xae_t18_pat_or_vars_rec_loop(al_cdr(Fields), Genv, Na)
    end.

%% Runtime validator for record patterns, type patterns, and defaults-inside-or across any pattern tree.
% -spec xae_t18_validate_pat_rt(any(), any(), any(), boolean()) -> boolean().
xae_t18_validate_pat_rt(Pat, Smap, Tpset, InOr) ->
    case ((not (is_list(Pat) andalso Pat =/= [])) orelse (not is_atom(al_car(Pat)))) of
        true -> true;
        false -> case ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit')) of
            true -> true;
            false -> case al_truthy(xae_t18_ty_pat_p(Pat)) of
                true -> Pr = xae_t18_parse_ty_pat(Pat),
                xae_t18_rt_type_valid_p(al_cdr(Pr), Smap, Tpset),
                xae_t18_validate_pat_rt(al_car(Pr), Smap, Tpset, InOr);
                false -> case al_truthy(xae_t18_rec_pat_p(Pat)) of
                    true -> Rec = xae_t18_parse_rec_pat(
                        Pat,
                        InOr,
                        true,
                        fun(Low) -> (not al_null(xae_dvar_lookup(al_sym(Low), Smap))) end
                    ),
                    xae_t18_validate_rec_subs_rt(al_at(Rec, 1), Smap, Tpset, InOr);
                    false -> case (al_car(Pat) =:= 'or') of
                        true -> xae_t18_validate_pats_rt(al_cdr(Pat), Smap, Tpset, true);
                        false -> xae_t18_validate_pats_rt(al_cdr(Pat), Smap, Tpset, InOr)
                    end
                end
            end
        end
    end.

%% Applies `xae-t18-validate-pat-rt` to each sub-pattern of a list.
% local
% -spec xae_t18_validate_pats_rt(any(), any(), any(), boolean()) -> boolean().
xae_t18_validate_pats_rt(Pats, Smap, Tpset, InOr) ->
    case (is_list(Pats) andalso Pats =/= []) of
        true ->
            xae_t18_validate_pat_rt(al_car(Pats), Smap, Tpset, InOr),
            xae_t18_validate_pats_rt(al_cdr(Pats), Smap, Tpset, InOr);
        false -> true
    end.

%% Applies `xae-t18-validate-pat-rt` to each `req`/`opt` field sub-pattern of a parsed record pattern.
% local
% -spec xae_t18_validate_rec_subs_rt(any(), any(), any(), boolean()) -> boolean().
xae_t18_validate_rec_subs_rt(Fields, Smap, Tpset, InOr) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> true;
        false ->
            F = al_car(Fields),
            case ((al_at(F, 2) =:= req) orelse (al_at(F, 2) =:= opt)) of
                true -> xae_t18_validate_pat_rt(al_at(F, 3), Smap, Tpset, InOr);
                false -> true
            end,
            xae_t18_validate_rec_subs_rt(al_cdr(Fields), Smap, Tpset, InOr)
    end.

%% Rejects any record pattern default nested inside an `or` pattern (checked before `or`-distribution strips `or`).
% -spec xae_t18_chk_no_dflt_in_or(any(), boolean()) -> boolean().
xae_t18_chk_no_dflt_in_or(Pat, InOr) ->
    case ((not (is_list(Pat) andalso Pat =/= [])) orelse (not is_atom(al_car(Pat)))) of
        true -> true;
        false -> case ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit')) of
            true -> true;
            false -> case al_truthy(xae_t18_ty_pat_p(Pat)) of
                true -> case (al_pairp(al_cdr(Pat)) andalso al_pairp(al_cdr(al_cdr(Pat)))) of
                    true -> xae_t18_chk_no_dflt_in_or(al_car(al_cdr(Pat)), InOr);
                    false -> true
                end;
                false -> case al_truthy(xae_t18_rec_pat_p(Pat)) of
                    true -> xae_t18_chk_rec_no_dflt_in_or(al_cdr(Pat), InOr);
                    false -> case (string:lowercase(al_str(al_car(Pat))) =:= "or") of
                        true -> xae_t18_chk_list_no_dflt_in_or(al_cdr(Pat), true);
                        false -> xae_t18_chk_list_no_dflt_in_or(al_cdr(Pat), InOr)
                    end
                end
            end
        end
    end.

%% Helper rejecting defaults inside record fields when `in-or` is true and recursing on sub-patterns.
% local
% -spec xae_t18_chk_rec_no_dflt_in_or(any(), boolean()) -> boolean().
xae_t18_chk_rec_no_dflt_in_or(Args, InOr) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> true;
        false ->
            El = al_car(Args),
            case ((is_list(El) andalso El =/= []) andalso al_truthy(xae_proper_list_p(El))) of
                true ->
                    N = xae_proper_list_len_loop(El, 0),
                    case ((N =:= 2) andalso (not al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(El)))))) of
                        true -> xae_t18_chk_no_dflt_in_or(al_car(al_cdr(El)), InOr);
                        false -> case ((N =:= 3) andalso al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(El))))) of
                            true -> xae_t18_chk_no_dflt_in_or(al_nth(2, El), InOr);
                            false -> case ((N =:= 4) andalso al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(El)))) andalso al_truthy(InOr)) of
                                true -> xae_raise("Match error: record pattern defaults are not allowed inside an or pattern");
                                false -> true
                            end
                        end
                    end;
                false -> true
            end,
            xae_t18_chk_rec_no_dflt_in_or(al_cdr(Args), InOr)
    end.

%% Helper mapping `xae-t18-chk-no-dflt-in-or` over a sub-pattern list.
% local
% -spec xae_t18_chk_list_no_dflt_in_or(any(), boolean()) -> boolean().
xae_t18_chk_list_no_dflt_in_or(Ps, InOr) ->
    case (is_list(Ps) andalso Ps =/= []) of
        true ->
            xae_t18_chk_no_dflt_in_or(al_car(Ps), InOr),
            xae_t18_chk_list_no_dflt_in_or(al_cdr(Ps), InOr);
        false -> true
    end.

%% Static-audit `xae-smv-pt-chk` handler for `(record ...)` and `(: ...)` patterns (with `in-or` tracking).
% -spec xae_t18_smv_pt_chk_rec(any(), any(), any(), boolean()) -> boolean().
xae_t18_smv_pt_chk_rec(Pat, AllowAdt, Tbl, InOr) ->
    Rec = xae_t18_parse_rec_pat(Pat, InOr, AllowAdt, fun(Low) -> (not al_null(xae_smv_var(Tbl, Low))) end),
    xae_t18_smv_pt_chk_rec_subs(al_at(Rec, 1), AllowAdt, Tbl, InOr).

%% Recursively checks `req`/`opt` sub-patterns of a parsed record pattern in static audit.
% local
% -spec xae_t18_smv_pt_chk_rec_subs(any(), any(), any(), boolean()) -> boolean().
xae_t18_smv_pt_chk_rec_subs(Fields, AllowAdt, Tbl, InOr) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> true;
        false ->
            F = al_car(Fields),
            case ((al_at(F, 2) =:= req) orelse (al_at(F, 2) =:= opt)) of
                true -> xae_t18_smv_pt_chk_or(al_at(F, 3), AllowAdt, Tbl, InOr);
                false -> true
            end,
            xae_t18_smv_pt_chk_rec_subs(al_cdr(Fields), AllowAdt, Tbl, InOr)
    end.

%% Static-audit `xae-smv-pt-chk` handler for `(: p T)` patterns.
% -spec xae_t18_smv_pt_chk_ty(any(), any(), any(), boolean()) -> boolean().
xae_t18_smv_pt_chk_ty(Pat, AllowAdt, Tbl, InOr) ->
    Pr = xae_t18_parse_ty_pat(Pat),
    Fntps = al_map_get_or(Tbl, " fntps", #{}),
    xae_t18_smv_type_valid_p(al_cdr(Pr), Tbl, Fntps),
    xae_t18_smv_pt_chk_or(al_car(Pr), AllowAdt, Tbl, InOr).

%% In-or-aware static pattern checker delegating back to `xae-smv-pt-chk` outside `or` contexts.
% -spec xae_t18_smv_pt_chk_or(any(), any(), any(), boolean()) -> boolean().
xae_t18_smv_pt_chk_or(Pat, AllowAdt, Tbl, InOr) ->
    case (not al_truthy(InOr)) of
        true -> xae_smv_pt_chk(Pat, AllowAdt, Tbl);
        false -> case (not (is_list(Pat) andalso Pat =/= [])) of
            true -> xae_smv_pt_chk(Pat, AllowAdt, Tbl);
            false -> case (not is_atom(al_car(Pat))) of
                true -> xae_raise("match: invalid pattern");
                false -> Hn = string:lowercase(al_str(al_car(Pat))),
                case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                    true -> true;
                    false -> case (Hn =:= "record") of
                        true -> xae_t18_smv_pt_chk_rec(Pat, AllowAdt, Tbl, true);
                        false -> case (Hn =:= ":") of
                            true -> xae_t18_smv_pt_chk_ty(Pat, AllowAdt, Tbl, true);
                            false -> case ((Hn =:= "list") orelse (Hn =:= "vec") orelse (Hn =:= "or")) of
                                true -> xae_t18_smv_pt_chk_or_list(al_cdr(Pat), AllowAdt, Tbl, true);
                                false -> case (Hn =:= "cons") of
                                    true -> case (xae_proper_list_len_loop(al_cdr(Pat), 0) =:= 2) of
                                        true -> xae_t18_smv_pt_chk_or_list(al_cdr(Pat), AllowAdt, Tbl, true);
                                        false -> xae_raise("match: cons pattern expects 2 args")
                                    end;
                                    false -> case (not al_null(maps:get(("s:" ++ Hn), Tbl, nil))) of
                                        true -> case (xae_proper_list_len_loop(al_cdr(Pat), 0) =:= maps:get(("s:" ++ Hn), Tbl, nil)) of
                                            true -> xae_t18_smv_pt_chk_or_list(al_cdr(Pat), AllowAdt, Tbl, true);
                                            false -> xae_raise(("match: wrong arity for struct " ++ Hn))
                                        end;
                                        false -> V = xae_smv_var(Tbl, Hn),
                                        case (V =:= nil orelse V =:= []) of
                                            true -> xae_raise(("match: unknown pattern head: " ++ Hn));
                                            false ->
                                                xae_smv_chk_arity(Hn, V, xae_proper_list_len_loop(al_cdr(Pat), 0)),
                                                xae_t18_smv_pt_chk_or_list(al_cdr(Pat), AllowAdt, Tbl, true)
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

%% Maps `xae-t18-smv-pt-chk-or` across a sub-pattern list.
% -spec xae_t18_smv_pt_chk_or_list(any(), any(), any(), boolean()) -> boolean().
xae_t18_smv_pt_chk_or_list(Xs, AllowAdt, Tbl, InOr) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true ->
            xae_t18_smv_pt_chk_or(al_car(Xs), AllowAdt, Tbl, InOr),
            xae_t18_smv_pt_chk_or_list(al_cdr(Xs), AllowAdt, Tbl, InOr);
        false -> true
    end.

%% Extracts binders and sub-patterns from raw record pattern args leniently (syntax errors checked by pt-chk).
xae_t18_rec_extract_items(Args, BindersAcc, SubpatsAcc) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> al_cons(lists:reverse(BindersAcc), lists:reverse(SubpatsAcc));
        false ->
            El = al_car(Args),
            case ((is_list(El) andalso El =/= []) andalso al_truthy(xae_proper_list_p(El))) of
                true ->
                    N = xae_proper_list_len_loop(El, 0),
                    K = al_car(El),
                    case ((N =:= 1) andalso
                        is_atom(K) andalso
                        (not (K =:= nil orelse K =:= [])) andalso
                        al_truthy(xae_t15_kw_sym_p(string:lowercase(al_str(K))))) of
                        true -> Ks = al_str(K),
                        Bstr = al_sub(Ks, 1, al_len(Ks)),
                        Blow = string:lowercase(Bstr),
                        case ((Blow =:= "_") orelse (Blow =:= "t") orelse (Blow =:= "nil")) of
                            true -> xae_t18_rec_extract_items(al_cdr(Args), BindersAcc, SubpatsAcc);
                            false -> xae_t18_rec_extract_items(al_cdr(Args), al_cons(al_sym(Bstr), BindersAcc), SubpatsAcc)
                        end;
                        false -> case ((N =:= 2) andalso (not al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(El)))))) of
                            true -> xae_t18_rec_extract_items(al_cdr(Args), BindersAcc, al_cons(al_car(al_cdr(El)), SubpatsAcc));
                            false -> case ((N =:= 3) andalso al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(El))))) of
                                true -> xae_t18_rec_extract_items(al_cdr(Args), BindersAcc, al_cons(al_nth(2, El), SubpatsAcc));
                                false -> case ((N =:= 4) andalso
                                    al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(El)))) andalso
                                    is_atom(al_nth(2, El)) andalso
                                    (not al_null(al_nth(2, El)))) of
                                    true -> Bx = al_nth(2, El),
                                    Blow_1 = string:lowercase(al_str(Bx)),
                                    case ((Blow_1 =:= "_") orelse (Blow_1 =:= "t") orelse (Blow_1 =:= "nil")) of
                                        true -> xae_t18_rec_extract_items(al_cdr(Args), BindersAcc, SubpatsAcc);
                                        false -> xae_t18_rec_extract_items(al_cdr(Args), al_cons(Bx, BindersAcc), SubpatsAcc)
                                    end;
                                    false -> xae_t18_rec_extract_items(al_cdr(Args), BindersAcc, SubpatsAcc)
                                end
                            end
                        end
                    end;
                false -> xae_t18_rec_extract_items(al_cdr(Args), BindersAcc, SubpatsAcc)
            end
    end.

%% Adds extracted record-pattern binders (puns and default binders) into a duplicate-check `seen` set.
xae_t18_smv_add_binders_dup(Bs, Seen) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Seen;
        false ->
            Low = string:lowercase(al_str(al_car(Bs))),
            case maps:is_key(Low, Seen) of
                true -> xae_raise(("Match error: duplicate pattern variable " ++ al_str(al_car(Bs))));
                false -> xae_t18_smv_add_binders_dup(al_cdr(Bs), al_put(Seen, Low, true))
            end
    end.

%% Adds extracted record-pattern binders into a lowercase string set without duplicate errors.
xae_t18_add_binders_set(Bs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Acc;
        false -> xae_t18_add_binders_set(al_cdr(Bs), al_put(Acc, string:lowercase(al_str(al_car(Bs))), true))
    end.

%% Walks default expressions inside any record pattern nested in `pat`, invoking `walk-fn` on each default.
% -spec xae_t18_walk_pat_dflts(any(), any()) -> boolean().
xae_t18_walk_pat_dflts(Pat, WalkFn) ->
    case ((not (is_list(Pat) andalso Pat =/= [])) orelse (not is_atom(al_car(Pat)))) of
        true -> true;
        false -> case ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit')) of
            true -> true;
            false -> case al_truthy(xae_t18_ty_pat_p(Pat)) of
                true -> case (al_pairp(al_cdr(Pat)) andalso al_pairp(al_cdr(al_cdr(Pat)))) of
                    true -> xae_t18_walk_pat_dflts(al_car(al_cdr(Pat)), WalkFn);
                    false -> true
                end;
                false -> case al_truthy(xae_t18_rec_pat_p(Pat)) of
                    true -> xae_t18_walk_rec_dflts_loop(al_cdr(Pat), WalkFn);
                    false -> xae_t18_walk_pats_dflts_loop(al_cdr(Pat), WalkFn)
                end
            end
        end
    end.

%% Helper walking record field patterns for default expressions and nested sub-pattern defaults.
% local
% -spec xae_t18_walk_rec_dflts_loop(any(), any()) -> boolean().
xae_t18_walk_rec_dflts_loop(Args, WalkFn) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> true;
        false ->
            El = al_car(Args),
            case ((is_list(El) andalso El =/= []) andalso al_truthy(xae_proper_list_p(El))) of
                true ->
                    N = xae_proper_list_len_loop(El, 0),
                    case (N =:= 2) of
                        true -> xae_t18_walk_pat_dflts(al_car(al_cdr(El)), WalkFn);
                        false -> case ((N =:= 3) andalso al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(El))))) of
                            true -> xae_t18_walk_pat_dflts(al_nth(2, El), WalkFn);
                            false -> case ((N =:= 4) andalso al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(El))))) of
                                true -> WalkFn(al_nth(3, El));
                                false -> true
                            end
                        end
                    end;
                false -> true
            end,
            xae_t18_walk_rec_dflts_loop(al_cdr(Args), WalkFn)
    end.

%% Helper walking a list of sub-patterns for nested record defaults.
% local
% -spec xae_t18_walk_pats_dflts_loop(any(), any()) -> boolean().
xae_t18_walk_pats_dflts_loop(Ps, WalkFn) ->
    case (is_list(Ps) andalso Ps =/= []) of
        true ->
            xae_t18_walk_pat_dflts(al_car(Ps), WalkFn),
            xae_t18_walk_pats_dflts_loop(al_cdr(Ps), WalkFn);
        false -> true
    end.

%% Walks default expressions across all match clauses (called from SMV, prevalidation, and type validation).
% -spec xae_t18_walk_cls_dflts(any(), any()) -> boolean().
xae_t18_walk_cls_dflts(Cls, WalkFn) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false ->
            case al_pairp(al_car(Cls)) of
                true -> xae_t18_walk_pat_dflts(al_car(al_car(Cls)), WalkFn);
                false -> true
            end,
            xae_t18_walk_cls_dflts(al_cdr(Cls), WalkFn)
    end.

%% Validates and parses one multi-binding entry `(x e)` or `((x T) e)` into `#(x raw-ty init)`.
% local
% -spec xae_t18_parse_one_some_bnd(any(), string()) -> any().
xae_t18_parse_one_some_bnd(B, Hn) ->
    N = case (is_list(B) andalso B =/= []) of
        true -> xae_proper_list_len_loop(B, 0);
        false -> -1
    end,
    case (not (N =:= 2)) of
        true -> xae_raise((Hn ++ ": expected (var expr) or ((var expr) ...) with valid variable symbols"));
        false ->
            Lhs = al_car(B),
            Init = al_car(al_cdr(B)),
            case al_truthy(xae_t18_valid_var_sym_p(Lhs)) of
                true -> al_vec([Lhs, nil, Init]);
                false -> case ((is_list(Lhs) andalso Lhs =/= []) andalso
                    (xae_proper_list_len_loop(Lhs, 0) =:= 2) andalso
                    al_truthy(xae_t18_valid_var_sym_p(al_car(Lhs)))) of
                    true -> al_vec([al_car(Lhs), al_car(al_cdr(Lhs)), Init]);
                    false -> xae_raise((Hn ++ ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
                end
            end
    end.

%% Parses a multi-binding list `((x e) ...)` of `if-some`/`when-some`.
% local
% -spec xae_t18_parse_some_bnds_list(any(), string(), any()) -> any().
xae_t18_parse_some_bnds_list(Bnds, Hn, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xae_t18_parse_some_bnds_list(
                al_cdr(Bnds),
                Hn,
                al_cons(xae_t18_parse_one_some_bnd(al_car(Bnds), Hn), Acc)
            )
    end.

%% Parses `(if-some bnds then [else])` or `(when-some bnds body ...)` into `#(bnds then/body has-else else)`.
% -spec xae_t18_parse_some(string(), any()) -> any().
xae_t18_parse_some(Hn, Args) ->
    N = xae_proper_list_len_loop(Args, 0),
    IsIf = (Hn =:= "if-some"),
    case (N < 2) of
        true -> xae_raise((Hn ++ ": expected (var expr) or ((var expr) ...) with valid variable symbols"));
        false -> case (al_truthy(IsIf) andalso (N > 3)) of
            true -> xae_raise("if-some: expected at most 1 else expression");
            false -> Bnds = al_car(Args),
            case ((not (is_list(Bnds) andalso Bnds =/= [])) orelse (not al_truthy(xae_proper_list_p(Bnds)))) of
                true -> xae_raise((Hn ++ ": expected (var expr) or ((var expr) ...) with valid variable symbols"));
                false ->
                    Pb = case is_atom(al_car(Bnds)) of
                        true -> case ((xae_proper_list_len_loop(Bnds, 0) =:= 2) andalso
                            al_truthy(xae_t18_valid_var_sym_p(al_car(Bnds)))) of
                            true -> [al_vec([al_car(Bnds), nil, al_car(al_cdr(Bnds))])];
                            false -> xae_raise((Hn ++ ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
                        end;
                        false -> case al_pairp(al_car(Bnds)) of
                            true -> xae_t18_parse_some_bnds_list(Bnds, Hn, nil);
                            false -> xae_raise((Hn ++ ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
                        end
                    end,
                    case al_truthy(IsIf) of
                        true ->
                            al_vec([
                                Pb,
                                al_car(al_cdr(Args)),
                                (N =:= 3),
                                case (N =:= 3) of
                                    true -> al_nth(2, Args);
                                    false -> nil
                                end
                            ]);
                        false -> al_vec([Pb, al_cdr(Args), nil, nil])
                    end
            end
        end
    end.

%% Parses `(if-match pat e then [else])` or `(when-match pat e body ...)` into `#(pat e then/body has-else else)`.
% -spec xae_t18_parse_ifmatch(string(), any()) -> any().
xae_t18_parse_ifmatch(Hn, Args) ->
    N = xae_proper_list_len_loop(Args, 0),
    IsIf = (Hn =:= "if-match"),
    case (al_truthy(IsIf) andalso ((N < 3) orelse (N > 4))) of
        true -> xae_raise("if-match: expected (if-match pattern expr then [else])");
        false -> case ((not al_truthy(IsIf)) andalso (N < 3)) of
            true -> xae_raise("when-match: expected (when-match pattern expr body ...)");
            false -> case al_truthy(IsIf) of
                true -> al_vec([
                    al_car(Args),
                    al_car(al_cdr(Args)),
                    al_nth(2, Args),
                    (N =:= 4),
                    case (N =:= 4) of
                        true -> al_nth(3, Args);
                        false -> nil
                    end
                ]);
                false -> al_vec([al_car(Args), al_car(al_cdr(Args)), al_cdr(al_cdr(Args)), nil, nil])
            end
        end
    end.

%% Evaluates sequential `if-some`/`when-some` bindings, short-circuiting to `else` (or nil) on the first nil.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_t18_eval_some_loop(any(), any(), any(), any(), boolean(), any(), boolean(), any(), integer()) -> any().
xae_t18_eval_some_loop(Bnds, CurLenv, BaseLenv, Genv, IsIf, Body, HasElse, ElseE, D) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true ->
            Mg = case ((xae_genv_hot_redef(Genv) =:= 0) andalso al_truthy(xae_lenv_has_hot_bi_p(CurLenv, BaseLenv))) of
                true -> al_put(Genv, 16, 1);
                false -> Genv
            end,
            case al_truthy(IsIf) of
                true -> xae_eval_raw_d(Body, CurLenv, Mg, D);
                false -> xae_eval_seq_d(Body, CurLenv, Mg, D)
            end;
        false ->
            B = al_car(Bnds),
            Var = al_at(B, 0),
            Rawt = al_at(B, 1),
            Init = al_at(B, 2),
            {values, V, Ng} = xae_eval_nt_d(Init, CurLenv, Genv, D),
            case (V =:= nil orelse V =:= []) of
                true ->
                    case (al_truthy(IsIf) andalso al_truthy(HasElse)) of
                        true -> xae_eval_raw_d(ElseE, BaseLenv, Ng, D);
                        false -> {values, nil, Ng}
                    end;
                false ->
                    Nl = al_cons(al_cons(Var, V), CurLenv),
                    Ng2 = case ((xae_genv_hot_redef(Ng) =:= 0) andalso al_truthy(xae_hot_bi_p(Var))) of
                        true -> al_put(Ng, 16, 1);
                        false -> Ng
                    end,
                    case (Rawt =:= nil orelse Rawt =:= []) of
                        true -> xae_t18_eval_some_loop(al_cdr(Bnds), Nl, BaseLenv, Ng2, IsIf, Body, HasElse, ElseE, D);
                        false ->
                            {values, _Ok, Ng3} = xae_t12_check_typed_binder(
                                [Var, Rawt],
                                Nl,
                                Ng2,
                                case al_truthy(IsIf) of
                                    true -> "if-some";
                                    false -> "when-some"
                                end
                            ),
                            xae_t18_eval_some_loop(al_cdr(Bnds), Nl, BaseLenv, Ng3, IsIf, Body, HasElse, ElseE, D)
                    end
            end
    end.

%% Evaluates `(if-some ...)` or `(when-some ...)` in tail position.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_t18_eval_some_d(string(), any(), any(), any(), integer()) -> any().
xae_t18_eval_some_d(Hn, Args, Lenv, Genv, D) ->
    Sp = xae_t18_parse_some(Hn, Args),
    xae_t18_eval_some_loop(
        al_at(Sp, 0),
        Lenv,
        Lenv,
        Genv,
        (Hn =:= "if-some"),
        al_at(Sp, 1),
        al_at(Sp, 2),
        al_at(Sp, 3),
        D
    ).

%% Evaluates `(if-match ...)` or `(when-match ...)` in tail position with two-phase record defaults.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_t18_eval_ifmatch_d(string(), any(), any(), any(), integer()) -> any().
xae_t18_eval_ifmatch_d(Hn, Args, Lenv, Genv, D) ->
    Sp = xae_t18_parse_ifmatch(Hn, Args),
    Npat = xae_norm_top_pat(al_at(Sp, 0), nil),
    IsIf = (Hn =:= "if-match"),
    Smap = xae_genv_structs(Genv),
    Tpset = xae_t18_lenv_tpset(Lenv),
    xae_pat_check_dups(Npat, Genv, #{}),
    xae_pat_check_ors(Npat, Genv),
    xae_t18_validate_pat_rt(Npat, Smap, Tpset, nil),
    {values, Scrut, Ng1} = xae_eval_nt_d(al_at(Sp, 1), Lenv, Genv, D),
    Res = xae_match_pat(Npat, Scrut, Lenv, Ng1),
    case (Res =:= nil orelse Res =:= []) of
        true ->
            case (al_truthy(IsIf) andalso al_truthy(al_at(Sp, 3))) of
                true -> xae_eval_raw_d(al_at(Sp, 4), Lenv, Ng1, D);
                false -> {values, nil, Ng1}
            end;
        false ->
            {values, Alenv, Ng2} = xae_t18_finish_arm_d(al_cdr(Res), Lenv, Ng1, D),
            Mg = case ((xae_genv_hot_redef(Ng2) =:= 0) andalso al_truthy(xae_lenv_has_hot_bi_p(Alenv, Lenv))) of
                true -> al_put(Ng2, 16, 1);
                false -> Ng2
            end,
            case al_truthy(IsIf) of
                true -> xae_eval_raw_d(al_at(Sp, 2), Alenv, Mg, D);
                false -> xae_eval_seq_d(al_at(Sp, 2), Alenv, Mg, D)
            end
    end.

%% Validates `if-some`/`when-some` bindings and bodies in `xae-smv-walk`.
% -spec xae_t18_smv_walk_some(string(), any(), any()) -> boolean().
xae_t18_smv_walk_some(Hn, Args, Ctx) ->
    Sp = xae_t18_parse_some(Hn, Args),
    xae_t18_smv_walk_some_bnds(al_at(Sp, 0), Ctx),
    case (Hn =:= "if-some") of
        true ->
            xae_smv_walk(al_at(Sp, 1), Ctx),
            case al_truthy(al_at(Sp, 2)) of
                true -> xae_smv_walk(al_at(Sp, 3), Ctx);
                false -> true
            end;
        false -> xae_smv_walk_list(al_at(Sp, 1), Ctx)
    end.

%% Walks initializers of parsed `if-some`/`when-some` bindings in `xae-smv-walk`.
% local
% -spec xae_t18_smv_walk_some_bnds(any(), any()) -> boolean().
xae_t18_smv_walk_some_bnds(Bnds, Ctx) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> true;
        false ->
            xae_smv_walk(al_at(al_car(Bnds), 2), Ctx),
            xae_t18_smv_walk_some_bnds(al_cdr(Bnds), Ctx)
    end.

%% Validates `if-match`/`when-match` expressions and patterns in `xae-smv-walk`.
% -spec xae_t18_smv_walk_ifmatch(string(), any(), any()) -> boolean().
xae_t18_smv_walk_ifmatch(Hn, Args, Ctx) ->
    Sp = xae_t18_parse_ifmatch(Hn, Args),
    Npat = xae_norm_top_pat(al_at(Sp, 0), nil),
    Tbl = al_put(al_at(Ctx, 0), " fntps", al_at(Ctx, 1)),
    AllowAdt = xae_smv_any_adt_pat([Npat], Tbl),
    xae_smv_walk(al_at(Sp, 1), Ctx),
    xae_t18_walk_pat_dflts(Npat, fun(E) -> xae_smv_walk(E, Ctx) end),
    case (Hn =:= "if-match") of
        true ->
            xae_smv_walk(al_at(Sp, 2), Ctx),
            case al_truthy(al_at(Sp, 3)) of
                true -> xae_smv_walk(al_at(Sp, 4), Ctx);
                false -> true
            end;
        false -> xae_smv_walk_list(al_at(Sp, 2), Ctx)
    end,
    xae_smv_dup_loop([Npat], #{}, nil, AllowAdt, Tbl, 1, 0, 0),
    xae_smv_check_or_vars(Npat, AllowAdt, Tbl),
    xae_smv_arm_chk(Npat, AllowAdt, Tbl).

%% Collects binder names from `if-some`/`when-some` for `xae-smv-binders`.
xae_t18_smv_some_binders(Args, Acc) ->
    case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_car(Args))) of
        true ->
            Bnds = al_car(Args),
            case is_atom(al_car(Bnds)) of
                true -> al_put(Acc, string:lowercase(al_str(al_car(Bnds))), true);
                false -> xae_smv_bnd_names(Bnds, Acc)
            end;
        false -> Acc
    end.

%% Prevalidates `if-some`/`when-some` bindings and bodies for forbidden symbols.
% -spec xae_t18_pv_some(string(), any()) -> boolean().
xae_t18_pv_some(Hn, Args) ->
    Sp = xae_t18_parse_some(Hn, Args),
    xae_t18_pv_some_bnds(al_at(Sp, 0)),
    case (Hn =:= "if-some") of
        true ->
            xae_pv_expr(al_at(Sp, 1), nil),
            case al_truthy(al_at(Sp, 2)) of
                true -> xae_pv_expr(al_at(Sp, 3), nil);
                false -> true
            end;
        false -> xae_pv_exprs(al_at(Sp, 1), nil)
    end.

%% Checks forbidden binder names and initializer expressions in `if-some`/`when-some`.
% local
% -spec xae_t18_pv_some_bnds(any()) -> boolean().
xae_t18_pv_some_bnds(Bnds) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> true;
        false ->
            B = al_car(Bnds),
            V = al_at(B, 0),
            case al_truthy(xae_pv_bad_bind_p(al_str(V), true)) of
                true -> xae_pv_forbid(al_str(V));
                false -> true
            end,
            case (not al_null(al_at(B, 1))) of
                true -> xae_pv_decl(al_at(B, 1));
                false -> true
            end,
            xae_pv_expr(al_at(B, 2), nil),
            xae_t18_pv_some_bnds(al_cdr(Bnds))
    end.

%% Prevalidates `if-match`/`when-match` expressions and record defaults (leaving patterns unwalked as calls).
% -spec xae_t18_pv_ifmatch(string(), any()) -> boolean().
xae_t18_pv_ifmatch(Hn, Args) ->
    Sp = xae_t18_parse_ifmatch(Hn, Args),
    xae_pv_expr(al_at(Sp, 1), nil),
    xae_t18_walk_pat_dflts(al_at(Sp, 0), fun(E) -> xae_pv_expr(E, nil) end),
    case (Hn =:= "if-match") of
        true ->
            xae_pv_expr(al_at(Sp, 2), nil),
            case al_truthy(al_at(Sp, 3)) of
                true -> xae_pv_expr(al_at(Sp, 4), nil);
                false -> true
            end;
        false -> xae_pv_exprs(al_at(Sp, 2), nil)
    end.

%% Validates type annotations in `if-some`/`when-some` (typed binders and sub-expressions).
% -spec xae_t18_validate_some_types(string(), any(), any(), any(), any()) -> boolean().
xae_t18_validate_some_types(Hn, Args, Smap, Tpset, Effset) ->
    Sp = xae_t18_parse_some(Hn, Args),
    xae_t18_validate_some_bnds_types(al_at(Sp, 0), Smap, Tpset, Effset),
    case (Hn =:= "if-some") of
        true ->
            xae_validate_expr_types(al_at(Sp, 1), Smap, Tpset, Effset),
            case al_truthy(al_at(Sp, 2)) of
                true -> xae_validate_expr_types(al_at(Sp, 3), Smap, Tpset, Effset);
                false -> true
            end;
        false -> xae_validate_exprs_types(al_at(Sp, 1), Smap, Tpset, Effset)
    end.

%% Validates optional type annotations and initializers of `if-some`/`when-some` bindings.
% local
% -spec xae_t18_validate_some_bnds_types(any(), any(), any(), any()) -> boolean().
xae_t18_validate_some_bnds_types(Bnds, Smap, Tpset, Effset) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> true;
        false ->
            B = al_car(Bnds),
            case (not al_null(al_at(B, 1))) of
                true -> xae_chk_not_values_type(xae_validate_and_expand_type(al_at(B, 1), Smap, Tpset, Effset));
                false -> true
            end,
            xae_validate_expr_types(al_at(B, 2), Smap, Tpset, Effset),
            xae_t18_validate_some_bnds_types(al_cdr(Bnds), Smap, Tpset, Effset)
    end.

%% Validates type annotations in `if-match`/`when-match` expressions and pattern defaults.
% -spec xae_t18_validate_ifmatch_types(string(), any(), any(), any(), any()) -> boolean().
xae_t18_validate_ifmatch_types(Hn, Args, Smap, Tpset, Effset) ->
    Sp = xae_t18_parse_ifmatch(Hn, Args),
    xae_validate_expr_types(al_at(Sp, 1), Smap, Tpset, Effset),
    xae_t18_walk_pat_dflts(al_at(Sp, 0), fun(E) -> xae_validate_expr_types(E, Smap, Tpset, Effset) end),
    case (Hn =:= "if-match") of
        true ->
            xae_validate_expr_types(al_at(Sp, 2), Smap, Tpset, Effset),
            case al_truthy(al_at(Sp, 3)) of
                true -> xae_validate_expr_types(al_at(Sp, 4), Smap, Tpset, Effset);
                false -> true
            end;
        false -> xae_validate_exprs_types(al_at(Sp, 2), Smap, Tpset, Effset)
    end.

%% Module-rewrites a `(record ...)` pattern: qualifies defaults in enclosing `base-lex`, leaves keys literal, binds puns/vars.
xae_t18_mod_rw_rec_pat(Args, BaseLex, Env, Pvars, Acc) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> al_cons(lists:reverse(Acc), Pvars);
        false ->
            El = al_car(Args),
            case ((is_list(El) andalso El =/= []) andalso al_truthy(xae_proper_list_p(El))) of
                true ->
                    N = xae_proper_list_len_loop(El, 0),
                    K = al_car(El),
                    case ((N =:= 1) andalso
                        is_atom(K) andalso
                        (not (K =:= nil orelse K =:= [])) andalso
                        al_truthy(xae_t15_kw_sym_p(string:lowercase(al_str(K))))) of
                        true -> Ks = al_str(K),
                        Blow = string:lowercase(al_sub(Ks, 1, al_len(Ks))),
                        xae_t18_mod_rw_rec_pat(
                            al_cdr(Args),
                            BaseLex,
                            Env,
                            case ((Blow =:= "_") orelse (Blow =:= "t") orelse (Blow =:= "nil")) of
                                true -> Pvars;
                                false -> al_put(Pvars, Blow, true)
                            end,
                            al_cons(El, Acc)
                        );
                        false -> case ((N =:= 2) andalso (not al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(El)))))) of
                            true -> R1 = xae_mod_subpat_eval(al_car(al_cdr(El)), nil, Env, Pvars, BaseLex),
                            xae_t18_mod_rw_rec_pat(al_cdr(Args), BaseLex, Env, al_cdr(R1), al_cons([K, al_car(R1)], Acc));
                            false -> case ((N =:= 3) andalso al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(El))))) of
                                true -> R1_1 = xae_mod_subpat_eval(al_nth(2, El), nil, Env, Pvars, BaseLex),
                                xae_t18_mod_rw_rec_pat(
                                    al_cdr(Args),
                                    BaseLex,
                                    Env,
                                    al_cdr(R1_1),
                                    al_cons([K, al_car(al_cdr(El)), al_car(R1_1)], Acc)
                                );
                                false -> case ((N =:= 4) andalso al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(El))))) of
                                    true -> Bx = al_nth(2, El),
                                    Ndflt = xae_mod_rw_expr(al_nth(3, El), BaseLex, Env),
                                    Np = case (is_atom(Bx) andalso (not (Bx =:= nil orelse Bx =:= []))) of
                                        true ->
                                            Blow_1 = string:lowercase(al_str(Bx)),
                                            case ((Blow_1 =:= "_") orelse (Blow_1 =:= "t") orelse (Blow_1 =:= "nil")) of
                                                true -> Pvars;
                                                false -> al_put(Pvars, Blow_1, true)
                                            end;
                                        false -> Pvars
                                    end,
                                    xae_t18_mod_rw_rec_pat(
                                        al_cdr(Args),
                                        BaseLex,
                                        Env,
                                        Np,
                                        al_cons([K, al_car(al_cdr(El)), Bx, Ndflt], Acc)
                                    );
                                    false -> xae_t18_mod_rw_rec_pat(al_cdr(Args), BaseLex, Env, Pvars, al_cons(El, Acc))
                                end
                            end
                        end
                    end;
                false -> xae_t18_mod_rw_rec_pat(al_cdr(Args), BaseLex, Env, Pvars, al_cons(El, Acc))
            end
    end.

%% Module-rewrites `if-some`/`when-some` bindings sequentially and scopes binders over then/body only (not else).
% -spec xae_t18_mod_rw_some(any(), string(), any(), any(), any()) -> any().
xae_t18_mod_rw_some(Hd, Hn, Args, Lex, Env) ->
    Bnds = al_car(Args),
    IsIf = (Hn =:= "if-some"),
    case (not ((is_list(Bnds) andalso Bnds =/= []) andalso al_truthy(xae_proper_list_p(Bnds)))) of
        true -> al_cons(Hd, xae_mod_rw_exprs(Args, Lex, Env));
        false -> case is_atom(al_car(Bnds)) of
            true -> case (xae_proper_list_len_loop(Bnds, 0) =:= 2) of
                true ->
                    Ne = xae_mod_rw_expr(al_car(al_cdr(Bnds)), Lex, Env),
                    Nlex = al_put(Lex, string:lowercase(al_str(al_car(Bnds))), true),
                    Nb = [al_car(Bnds), Ne],
                    case al_truthy(IsIf) of
                        true ->
                            Nt = xae_mod_rw_expr(al_car(al_cdr(Args)), Nlex, Env),
                            case al_pairp(al_cdr(al_cdr(Args))) of
                                true -> [Hd, Nb, Nt, xae_mod_rw_expr(al_nth(2, Args), Lex, Env)];
                                false -> [Hd, Nb, Nt]
                            end;
                        false -> [Hd | al_cons(Nb, xae_mod_rw_exprs(al_cdr(Args), Nlex, Env))]
                    end;
                false -> al_cons(Hd, xae_mod_rw_exprs(Args, Lex, Env))
            end;
            false -> Br = xae_mod_rw_let_bnds(Bnds, Lex, Lex, true, Env, nil),
            Rbnds = al_car(Br),
            Blex = al_cdr(Br),
            case al_truthy(IsIf) of
                true ->
                    Nt_1 = xae_mod_rw_expr(al_car(al_cdr(Args)), Blex, Env),
                    case al_pairp(al_cdr(al_cdr(Args))) of
                        true -> [Hd, Rbnds, Nt_1, xae_mod_rw_expr(al_nth(2, Args), Lex, Env)];
                        false -> [Hd, Rbnds, Nt_1]
                    end;
                false -> [Hd | al_cons(Rbnds, xae_mod_rw_exprs(al_cdr(Args), Blex, Env))]
            end
        end
    end.

%% Module-rewrites `if-match`/`when-match` (pat binders scope over then/body only, never else).
% -spec xae_t18_mod_rw_ifmatch(any(), string(), any(), any(), any()) -> any().
xae_t18_mod_rw_ifmatch(Hd, Hn, Args, Lex, Env) ->
    IsIf = (Hn =:= "if-match"),
    Pr = xae_mod_pat_eval(al_car(Args), nil, Env, Lex),
    Npat = al_car(Pr),
    Clex = al_cdr(Pr),
    Ne = xae_mod_rw_expr(al_car(al_cdr(Args)), Lex, Env),
    case al_truthy(IsIf) of
        true ->
            Nt = xae_mod_rw_expr(al_nth(2, Args), Clex, Env),
            case al_pairp(al_cdr(al_cdr(al_cdr(Args)))) of
                true -> [Hd, Npat, Ne, Nt, xae_mod_rw_expr(al_nth(3, Args), Lex, Env)];
                false -> [Hd, Npat, Ne, Nt]
            end;
        false -> [Hd | [Npat | al_cons(Ne, xae_mod_rw_exprs(al_cdr(al_cdr(Args)), Clex, Env))]]
    end.

%% Macro-expands record pattern defaults in `pat` under enclosing `lex` without touching keys or types.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_t18_mac_exp_pat(Pat, Mmap, Lex, Mid, Tot, Menv) ->
    case ((not (is_list(Pat) andalso Pat =/= [])) orelse (not is_atom(al_car(Pat)))) of
        true -> {values, Pat, Mid, Tot};
        false -> case ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit')) of
            true -> {values, Pat, Mid, Tot};
            false -> case al_truthy(xae_t18_ty_pat_p(Pat)) of
                true -> case (al_pairp(al_cdr(Pat)) andalso al_pairp(al_cdr(al_cdr(Pat)))) of
                    true ->
                        {values, Np, M1, T1} = xae_t18_mac_exp_pat(al_car(al_cdr(Pat)), Mmap, Lex, Mid, Tot, Menv),
                        {values, [al_car(Pat) | al_cons(Np, al_cdr(al_cdr(Pat)))], M1, T1};
                    false -> {values, Pat, Mid, Tot}
                end;
                false -> case al_truthy(xae_t18_rec_pat_p(Pat)) of
                    true -> {values, Nf, M1_1, T1_1} = xae_t18_mac_exp_rec_args(al_cdr(Pat), Mmap, Lex, Mid, Tot, Menv, nil),
                    {values, al_cons(al_car(Pat), Nf), M1_1, T1_1};
                    false -> {values, Ns, M1_2, T1_2} = xae_t18_mac_exp_pat_list(al_cdr(Pat), Mmap, Lex, Mid, Tot, Menv, nil),
                    {values, al_cons(al_car(Pat), Ns), M1_2, T1_2}
                end
            end
        end
    end.

%% Helper macro-expanding record field sub-patterns and default expressions.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_t18_mac_exp_rec_args(Args, Mmap, Lex, Mid, Tot, Menv, Acc) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> {values, lists:reverse(Acc), Mid, Tot};
        false ->
            El = al_car(Args),
            case ((is_list(El) andalso El =/= []) andalso al_truthy(xae_proper_list_p(El))) of
                true ->
                    N = xae_proper_list_len_loop(El, 0),
                    case ((N =:= 2) andalso (not al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(El)))))) of
                        true -> {values, Np, M1, T1} = xae_t18_mac_exp_pat(al_car(al_cdr(El)), Mmap, Lex, Mid, Tot, Menv),
                        xae_t18_mac_exp_rec_args(al_cdr(Args), Mmap, Lex, M1, T1, Menv, al_cons([al_car(El), Np], Acc));
                        false -> case ((N =:= 3) andalso al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(El))))) of
                            true -> {values, Np_1, M1_1, T1_1} = xae_t18_mac_exp_pat(al_nth(2, El), Mmap, Lex, Mid, Tot, Menv),
                            xae_t18_mac_exp_rec_args(
                                al_cdr(Args),
                                Mmap,
                                Lex,
                                M1_1,
                                T1_1,
                                Menv,
                                al_cons([al_car(El), al_car(al_cdr(El)), Np_1], Acc)
                            );
                            false -> case ((N =:= 4) andalso al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(El))))) of
                                true -> {values, Nd, M1_2, T1_2} = xae_mac_exp_expr(al_nth(3, El), Mmap, Lex, 0, Mid, Tot, Menv),
                                xae_t18_mac_exp_rec_args(
                                    al_cdr(Args),
                                    Mmap,
                                    Lex,
                                    M1_2,
                                    T1_2,
                                    Menv,
                                    al_cons([al_car(El), al_car(al_cdr(El)), al_nth(2, El), Nd], Acc)
                                );
                                false -> xae_t18_mac_exp_rec_args(al_cdr(Args), Mmap, Lex, Mid, Tot, Menv, al_cons(El, Acc))
                            end
                        end
                    end;
                false -> xae_t18_mac_exp_rec_args(al_cdr(Args), Mmap, Lex, Mid, Tot, Menv, al_cons(El, Acc))
            end
    end.

%% Helper macro-expanding a list of sub-patterns.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_t18_mac_exp_pat_list(Ps, Mmap, Lex, Mid, Tot, Menv, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> {values, lists:reverse(Acc), Mid, Tot};
        false ->
            {values, Np, M1, T1} = xae_t18_mac_exp_pat(al_car(Ps), Mmap, Lex, Mid, Tot, Menv),
            xae_t18_mac_exp_pat_list(al_cdr(Ps), Mmap, Lex, M1, T1, Menv, al_cons(Np, Acc))
    end.

%% Macro-expands `if-some`/`when-some` bindings and branches with proper sequential lexical shadowing.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_t18_mac_exp_some(any(), string(), any(), any(), any(), any(), any(), any()) -> any().
xae_t18_mac_exp_some(Hd, Hn, Args, Mmap, Lex, Mid, Tot, Menv) ->
    Bnds = al_car(Args),
    IsIf = (Hn =:= "if-some"),
    case (not ((is_list(Bnds) andalso Bnds =/= []) andalso al_truthy(xae_proper_list_p(Bnds)))) of
        true -> {values, Na, M1, T1} = xae_mac_exp_list(Args, Mmap, Lex, Mid, Tot, Menv, nil),
        {values, al_cons(Hd, Na), M1, T1};
        false -> case (is_atom(al_car(Bnds)) andalso (xae_proper_list_len_loop(Bnds, 0) =:= 2)) of
            true -> {values, Ne, M1_1, T1_1} = xae_mac_exp_expr(al_car(al_cdr(Bnds)), Mmap, Lex, 0, Mid, Tot, Menv),
            Nlex = al_put(Lex, string:lowercase(al_str(al_car(Bnds))), true),
            Nb = [al_car(Bnds), Ne],
            case al_truthy(IsIf) of
                true ->
                    {values, Nt, M2, T2} = xae_mac_exp_expr(al_car(al_cdr(Args)), Mmap, Nlex, 0, M1_1, T1_1, Menv),
                    case al_pairp(al_cdr(al_cdr(Args))) of
                        true ->
                            {values, Nel, M3, T3} = xae_mac_exp_expr(al_nth(2, Args), Mmap, Lex, 0, M2, T2, Menv),
                            {values, [Hd, Nb, Nt, Nel], M3, T3};
                        false -> {values, [Hd, Nb, Nt], M2, T2}
                    end;
                false ->
                    {values, Nbody, M2_1, T2_1} = xae_mac_exp_list(al_cdr(Args), Mmap, Nlex, M1_1, T1_1, Menv, nil),
                    {values, [Hd | al_cons(Nb, Nbody)], M2_1, T2_1}
            end;
            false -> {values, Nb_1, Blex, M1_2, T1_2} = xae_mac_exp_let_bnds(Bnds, Mmap, Lex, Lex, true, Mid, Tot, Menv, nil),
            case al_truthy(IsIf) of
                true ->
                    {values, Nt_1, M2_2, T2_2} = xae_mac_exp_expr(al_car(al_cdr(Args)), Mmap, Blex, 0, M1_2, T1_2, Menv),
                    case al_pairp(al_cdr(al_cdr(Args))) of
                        true ->
                            {values, Nel_1, M3_1, T3_1} = xae_mac_exp_expr(al_nth(2, Args), Mmap, Lex, 0, M2_2, T2_2, Menv),
                            {values, [Hd, Nb_1, Nt_1, Nel_1], M3_1, T3_1};
                        false -> {values, [Hd, Nb_1, Nt_1], M2_2, T2_2}
                    end;
                false ->
                    {values, Nbody_1, M2_3, T2_3} = xae_mac_exp_list(al_cdr(Args), Mmap, Blex, M1_2, T1_2, Menv, nil),
                    {values, [Hd | al_cons(Nb_1, Nbody_1)], M2_3, T2_3}
            end
        end
    end.

%% Macro-expands `if-match`/`when-match` scrutinee, pattern defaults, and branches under pattern shadowing.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_t18_mac_exp_ifmatch(any(), string(), any(), any(), any(), any(), any(), any()) -> any().
xae_t18_mac_exp_ifmatch(Hd, Hn, Args, Mmap, Lex, Mid, Tot, Menv) ->
    IsIf = (Hn =:= "if-match"),
    {values, Npat, M0, T0} = xae_t18_mac_exp_pat(al_car(Args), Mmap, Lex, Mid, Tot, Menv),
    {values, Ne, M1, T1} = xae_mac_exp_expr(al_car(al_cdr(Args)), Mmap, Lex, 0, M0, T0, Menv),
    Nlex = xae_mac_clause_pat_lex(Npat, Lex),
    case al_truthy(IsIf) of
        true ->
            {values, Nt, M2, T2} = xae_mac_exp_expr(al_nth(2, Args), Mmap, Nlex, 0, M1, T1, Menv),
            case al_pairp(al_cdr(al_cdr(al_cdr(Args)))) of
                true ->
                    {values, Nel, M3, T3} = xae_mac_exp_expr(al_nth(3, Args), Mmap, Lex, 0, M2, T2, Menv),
                    {values, [Hd, Npat, Ne, Nt, Nel], M3, T3};
                false -> {values, [Hd, Npat, Ne, Nt], M2, T2}
            end;
        false ->
            {values, Nbody, M2_1, T2_1} = xae_mac_exp_list(al_cdr(al_cdr(Args)), Mmap, Nlex, M1, T1, Menv, nil),
            {values, [Hd | [Npat | al_cons(Ne, Nbody)]], M2_1, T2_1}
    end.

%% Pushes macro-use work items for record defaults nested in `pat` onto `stk` under enclosing `lex`.
xae_t18_mac_uses_pat_dflts(Pat, Lex, Stk) ->
    case ((not (is_list(Pat) andalso Pat =/= [])) orelse (not is_atom(al_car(Pat)))) of
        true -> Stk;
        false -> case ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit')) of
            true -> Stk;
            false -> case al_truthy(xae_t18_ty_pat_p(Pat)) of
                true -> case (al_pairp(al_cdr(Pat)) andalso al_pairp(al_cdr(al_cdr(Pat)))) of
                    true -> xae_t18_mac_uses_pat_dflts(al_car(al_cdr(Pat)), Lex, Stk);
                    false -> Stk
                end;
                false -> case al_truthy(xae_t18_rec_pat_p(Pat)) of
                    true -> xae_t18_mac_uses_rec_dflts(al_cdr(Pat), Lex, Stk);
                    false -> xae_t18_mac_uses_pats_dflts(al_cdr(Pat), Lex, Stk)
                end
            end
        end
    end.

%% Helper pushing default expressions from record field patterns onto the macro-use stack.
% local
xae_t18_mac_uses_rec_dflts(Args, Lex, Stk) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> Stk;
        false ->
            El = al_car(Args),
            S1 = case ((is_list(El) andalso El =/= []) andalso al_truthy(xae_proper_list_p(El))) of
                true ->
                    N = xae_proper_list_len_loop(El, 0),
                    case ((N =:= 2) andalso (not al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(El)))))) of
                        true -> xae_t18_mac_uses_pat_dflts(al_car(al_cdr(El)), Lex, Stk);
                        false -> case ((N =:= 3) andalso al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(El))))) of
                            true -> xae_t18_mac_uses_pat_dflts(al_nth(2, El), Lex, Stk);
                            false -> case ((N =:= 4) andalso al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(El))))) of
                                true -> al_cons(al_cons(al_nth(3, El), Lex), Stk);
                                false -> Stk
                            end
                        end
                    end;
                false -> Stk
            end,
            xae_t18_mac_uses_rec_dflts(al_cdr(Args), Lex, S1)
    end.

%% Helper pushing default expressions from a list of sub-patterns onto the macro-use stack.
% local
xae_t18_mac_uses_pats_dflts(Ps, Lex, Stk) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Stk;
        false -> xae_t18_mac_uses_pats_dflts(al_cdr(Ps), Lex, xae_t18_mac_uses_pat_dflts(al_car(Ps), Lex, Stk))
    end.

%% Pushes macro-use work items for `if-some`/`when-some` onto `rem`.
% -spec xae_t18_mac_uses_some(string(), any(), any(), any()) -> any().
xae_t18_mac_uses_some(Hn, Tl, Lex, Rem) ->
    Bnds = al_car(Tl),
    IsIf = (Hn =:= "if-some"),
    case (not ((is_list(Bnds) andalso Bnds =/= []) andalso al_truthy(xae_proper_list_p(Bnds)))) of
        true -> xae_mac_push_lex(Tl, Lex, Rem);
        false -> case (is_atom(al_car(Bnds)) andalso (xae_proper_list_len_loop(Bnds, 0) =:= 2)) of
            true -> Nlex = al_put(Lex, string:lowercase(al_str(al_car(Bnds))), true),
            R1 = al_cons(al_cons(al_car(al_cdr(Bnds)), Lex), Rem),
            case al_truthy(IsIf) of
                true ->
                    R2 = al_cons(al_cons(al_car(al_cdr(Tl)), Nlex), R1),
                    case al_pairp(al_cdr(al_cdr(Tl))) of
                        true -> al_cons(al_cons(al_nth(2, Tl), Lex), R2);
                        false -> R2
                    end;
                false -> xae_mac_push_lex(al_cdr(Tl), Nlex, R1)
            end;
            false -> Pr = xae_mac_uses_let_bnds(Bnds, Lex, Lex, true, Rem),
            case al_truthy(IsIf) of
                true ->
                    R1_1 = al_cons(al_cons(al_car(al_cdr(Tl)), al_cdr(Pr)), al_car(Pr)),
                    case al_pairp(al_cdr(al_cdr(Tl))) of
                        true -> al_cons(al_cons(al_nth(2, Tl), Lex), R1_1);
                        false -> R1_1
                    end;
                false -> xae_mac_push_lex(al_cdr(Tl), al_cdr(Pr), al_car(Pr))
            end
        end
    end.

%% Pushes macro-use work items for `if-match`/`when-match` (including record defaults) onto `rem`.
% -spec xae_t18_mac_uses_ifmatch(string(), any(), any(), any()) -> any().
xae_t18_mac_uses_ifmatch(Hn, Tl, Lex, Rem) ->
    Pat = al_car(Tl),
    IsIf = (Hn =:= "if-match"),
    Nlex = xae_mac_clause_pat_lex(Pat, Lex),
    R0 = xae_t18_mac_uses_pat_dflts(Pat, Lex, al_cons(al_cons(al_car(al_cdr(Tl)), Lex), Rem)),
    case al_truthy(IsIf) of
        true ->
            R1 = al_cons(al_cons(al_nth(2, Tl), Nlex), R0),
            case al_pairp(al_cdr(al_cdr(al_cdr(Tl)))) of
                true -> al_cons(al_cons(al_nth(3, Tl), Lex), R1);
                false -> R1
            end;
        false -> xae_mac_push_lex(al_cdr(al_cdr(Tl)), Nlex, R0)
    end.

%% Maps `xae-smv-plug` over expanded `or` alternatives of a `(: p T)` sub-pattern without touching `T`.
% local
xae_t18_plug_ty_alts(Hd, Alts, Tail, Ctx, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xae_t18_plug_ty_alts(
                Hd,
                al_cdr(Alts),
                Tail,
                Ctx,
                al_cons(xae_smv_plug([Hd | al_cons(al_car(Alts), Tail)], Ctx), Acc)
            )
    end.

%% Finds the leftmost `or` inside `(: p T)`'s `p` only (ignoring `T`), else continues `xae-smv-find-or-cont`.
xae_t18_smv_find_or_ty(Cur, Ctx) ->
    case (al_pairp(al_cdr(Cur)) andalso al_pairp(al_cdr(al_cdr(Cur)))) of
        true ->
            Alts = xae_smv_find_or(al_car(al_cdr(Cur)), nil),
            case (Alts =:= nil orelse Alts =:= []) of
                true -> xae_smv_find_or_cont(Cur, Ctx);
                false -> xae_t18_plug_ty_alts(al_car(Cur), Alts, al_cdr(al_cdr(Cur)), Ctx, nil)
            end;
        false -> xae_smv_find_or_cont(Cur, Ctx)
    end.

%% Rebuilds a record pattern for each expanded `or` alternative in one field slot and plugs into `ctx`.
% local
xae_t18_plug_rec_alts(Hd, PrevRev, FieldFn, Alts, Rest, Ctx, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nrec = al_cons(Hd, xae_rev_onto(PrevRev, al_cons(FieldFn(al_car(Alts)), Rest))),
            xae_t18_plug_rec_alts(
                Hd,
                PrevRev,
                FieldFn,
                al_cdr(Alts),
                Rest,
                Ctx,
                al_cons(xae_smv_plug(Nrec, Ctx), Acc)
            )
    end.

%% Searches `req`/`opt` sub-patterns of a `(record ...)` pattern for a leftmost `or`, skipping keys and defaults.
% local
xae_t18_smv_find_or_rec_loop(Hd, Xs, PrevRev, Cur, Ctx) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> xae_smv_find_or_cont(Cur, Ctx);
        false ->
            El = al_car(Xs),
            Rest = al_cdr(Xs),
            case ((is_list(El) andalso El =/= []) andalso al_truthy(xae_proper_list_p(El))) of
                true ->
                    N = xae_proper_list_len_loop(El, 0),
                    case ((N =:= 2) andalso (not al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(El)))))) of
                        true -> Alts = xae_smv_find_or(al_car(al_cdr(El)), nil),
                        case (Alts =:= nil orelse Alts =:= []) of
                            true -> xae_t18_smv_find_or_rec_loop(Hd, Rest, al_cons(El, PrevRev), Cur, Ctx);
                            false -> xae_t18_plug_rec_alts(Hd, PrevRev, fun(A) -> [al_car(El), A] end, Alts, Rest, Ctx, nil)
                        end;
                        false -> case ((N =:= 3) andalso al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(El))))) of
                            true -> Alts_1 = xae_smv_find_or(al_nth(2, El), nil),
                            case (Alts_1 =:= nil orelse Alts_1 =:= []) of
                                true -> xae_t18_smv_find_or_rec_loop(Hd, Rest, al_cons(El, PrevRev), Cur, Ctx);
                                false ->
                                    xae_t18_plug_rec_alts(
                                        Hd,
                                        PrevRev,
                                        fun(A_1) -> [al_car(El), al_car(al_cdr(El)), A_1] end,
                                        Alts_1,
                                        Rest,
                                        Ctx,
                                        nil
                                    )
                            end;
                            false -> xae_t18_smv_find_or_rec_loop(Hd, Rest, al_cons(El, PrevRev), Cur, Ctx)
                        end
                    end;
                false -> xae_t18_smv_find_or_rec_loop(Hd, Rest, al_cons(El, PrevRev), Cur, Ctx)
            end
    end.

%% Entry point for `xae-smv-find-or` on `(record ...)` patterns.
xae_t18_smv_find_or_rec(Cur, Ctx) ->
    xae_t18_smv_find_or_rec_loop(al_car(Cur), al_cdr(Cur), nil, Cur, Ctx).

%% Finds the first dyn trait name inside `raw-ty`, looking through type aliases, `?`, `or`, and `u` (never into containers).
% -spec xae_t18b_dyn_trait_in(any(), any(), any(), integer()) -> any().
xae_t18b_dyn_trait_in(RawTy, Smap, Tpset, Depth) ->
    case ((RawTy =:= nil orelse RawTy =:= []) orelse (Depth > 32)) of
        true -> nil;
        false ->
            Ty = xae_expand_type(RawTy, Smap, Tpset, #{}, #{}),
            case al_truthy(xae_t18b_dyn_form_p(Ty)) of
                true -> Sp = case al_pairp(al_cdr(Ty)) of
                    true -> xae_t18b_try_parse_dyn_spec(al_car(al_cdr(Ty)));
                    false -> nil
                end,
                case (Sp =:= nil orelse Sp =:= []) of
                    true -> nil;
                    false -> al_at(Sp, 0)
                end;
                false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty)) andalso (not al_null(al_car(Ty)))) of
                    true -> Hs = string:lowercase(al_str(al_car(Ty))),
                    case ((Hs =:= "?") andalso al_pairp(al_cdr(Ty))) of
                        true -> xae_t18b_dyn_trait_in(al_car(al_cdr(Ty)), Smap, Tpset, al_wrap((Depth + 1)));
                        false -> case ((Hs =:= "or") orelse (Hs =:= "u")) of
                            true -> xae_t18b_dyn_trait_in_list(al_cdr(Ty), Smap, Tpset, al_wrap((Depth + 1)));
                            false -> nil
                        end
                    end;
                    false -> nil
                end
            end
    end.

%% Scans union member types for the first dyn trait name.
% local
% -spec xae_t18b_dyn_trait_in_list(any(), any(), any(), integer()) -> any().
xae_t18b_dyn_trait_in_list(Ts, Smap, Tpset, Depth) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> nil;
        false ->
            Hit = xae_t18b_dyn_trait_in(al_car(Ts), Smap, Tpset, Depth),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> Hit;
                false -> xae_t18b_dyn_trait_in_list(al_cdr(Ts), Smap, Tpset, Depth)
            end
    end.

%% Returns the trait name when `raw-ty` is purely `(dyn T)` (or nullable `(? (dyn T))`), never a multi-member union.
% local
% -spec xae_t18b_pure_dyn_trait(any(), any(), any(), integer()) -> any().
xae_t18b_pure_dyn_trait(RawTy, Smap, Tpset, Depth) ->
    case ((RawTy =:= nil orelse RawTy =:= []) orelse (Depth > 32)) of
        true -> nil;
        false ->
            Ty = xae_expand_type(RawTy, Smap, Tpset, #{}, #{}),
            case al_truthy(xae_t18b_dyn_form_p(Ty)) of
                true -> Sp = case al_pairp(al_cdr(Ty)) of
                    true -> xae_t18b_try_parse_dyn_spec(al_car(al_cdr(Ty)));
                    false -> nil
                end,
                case (Sp =:= nil orelse Sp =:= []) of
                    true -> nil;
                    false -> al_at(Sp, 0)
                end;
                false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                    is_atom(al_car(Ty)) andalso
                    (not al_null(al_car(Ty))) andalso
                    (string:lowercase(al_str(al_car(Ty))) =:= "?") andalso
                    al_pairp(al_cdr(Ty))) of
                    true -> xae_t18b_pure_dyn_trait(al_car(al_cdr(Ty)), Smap, Tpset, al_wrap((Depth + 1)));
                    false -> nil
                end
            end
    end.

%% Raises the compiler-parity static opacity diagnostic naming the current function (when inside one) and trait `tn`.
% local
% -spec xae_t18b_opaque_err(string(), any()) -> any().
xae_t18b_opaque_err(Tn, Ctx) ->
    Fnm = al_vec_get_or(Ctx, 4, nil),
    xae_raise(
        ("Type error" ++ case (Fnm =:= nil orelse Fnm =:= []) of
            true -> "";
            false -> (" in " ++ Fnm)
        end ++ ": dyn values are opaque; call a trait method of " ++ Tn)
    ).

%% Checks that no argument at index `i < lim` has a statically dyn type.
% local
% -spec xae_t18b_chk_opaque_args(any(), integer(), integer(), any(), any(), any()) -> boolean().
xae_t18b_chk_opaque_args(Args, I, Lim, Env, Tpset, Ctx) ->
    case ((not (is_list(Args) andalso Args =/= [])) orelse (I >= Lim)) of
        true -> true;
        false ->
            Ty = xae_t18b_infer_ty(al_car(Args), Env, Tpset, Ctx),
            Tn = xae_t18b_dyn_trait_in(Ty, al_at(Ctx, 0), Tpset, 0),
            case (not (Tn =:= nil orelse Tn =:= [])) of
                true -> xae_t18b_opaque_err(Tn, Ctx);
                false -> xae_t18b_chk_opaque_args(al_cdr(Args), al_wrap((I + 1)), Lim, Env, Tpset, Ctx)
            end
    end.

%% Checks that no key argument (even positions) of a `(map k v ...)` literal has a statically dyn type.
% local
% -spec xae_t18b_chk_opaque_keys(any(), any(), any(), any()) -> boolean().
xae_t18b_chk_opaque_keys(Args, Env, Tpset, Ctx) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> true;
        false ->
            Ty = xae_t18b_infer_ty(al_car(Args), Env, Tpset, Ctx),
            Tn = xae_t18b_dyn_trait_in(Ty, al_at(Ctx, 0), Tpset, 0),
            case (not (Tn =:= nil orelse Tn =:= [])) of
                true -> xae_t18b_opaque_err(Tn, Ctx);
                false ->
                    xae_t18b_chk_opaque_keys(
                        case al_pairp(al_cdr(Args)) of
                            true -> al_cdr(al_cdr(Args));
                            false -> nil
                        end,
                        Env,
                        Tpset,
                        Ctx
                    )
            end
    end.

%% Enforces `(dyn Trait)` opacity on builtin calls, mirroring the compiler's `xa-trdyn-bi-opaque`.
% -spec xae_t18b_chk_bi_opaque(string(), any(), any(), any(), any()) -> boolean().
xae_t18b_chk_bi_opaque(H, Args, Env, Tpset, Ctx) ->
    case (maps:is_key(H, Env) orelse
        maps:is_key(H, al_at(Ctx, 1)) orelse
        maps:is_key(H, al_at(Ctx, 2)) orelse
        maps:is_key(H, al_at(Ctx, 3)) orelse
        (not al_null(xae_trait_of_method(H, al_at(Ctx, 0))))) of
        true -> true;
        false -> case ((H =:= "funcall") andalso
            (is_list(Args) andalso Args =/= []) andalso
            is_atom(al_car(Args)) andalso
            (not al_null(al_car(Args)))) of
            true -> xae_t18b_chk_bi_opaque(string:lowercase(al_str(al_car(Args))), al_cdr(Args), Env, Tpset, Ctx);
            false -> case ((H =:= "at") orelse
                (H =:= "vec-ref") orelse
                (H =:= "elt") orelse
                (H =:= "nth") orelse
                (H =:= "len") orelse
                (H =:= "vec-len") orelse
                (H =:= "length") orelse
                (H =:= "equal") orelse
                (H =:= "eq") orelse
                (H =:= "=") orelse
                (H =:= "hash") orelse
                (H =:= "vec->list") orelse
                (H =:= "vec-slice") orelse
                (H =:= "vec-sub") orelse
                (H =:= "vec-append") orelse
                (H =:= "vec-take") orelse
                (H =:= "vec-drop") orelse
                (H =:= "vec-tail") orelse
                (H =:= "vec-copy") orelse
                (H =:= "vec-concat") orelse
                (H =:= "pvec-ref") orelse
                (H =:= "pvec-get") orelse
                (H =:= "pvec-get-or") orelse
                (H =:= "pvec-len") orelse
                (H =:= "slice") orelse
                (H =:= "sub") orelse
                (H =:= "car") orelse
                (H =:= "cdr") orelse
                (H =:= "first") orelse
                (H =:= "rest") orelse
                (H =:= "reverse") orelse
                (H =:= "string-length") orelse
                (H =:= "aref")) of
                true -> xae_t18b_chk_opaque_args(Args, 0, 1000, Env, Tpset, Ctx);
                false -> case ((H =:= "put") orelse
                    (H =:= "get") orelse
                    (H =:= "get-or") orelse
                    (H =:= "map-get") orelse
                    (H =:= "map-get-or") orelse
                    (H =:= "map-put") orelse
                    (H =:= "has") orelse
                    (H =:= "map-has") orelse
                    (H =:= "del") orelse
                    (H =:= "map-del") orelse
                    (H =:= "vec-set") orelse
                    (H =:= "vec-get-or")) of
                    true -> xae_t18b_chk_opaque_args(Args, 0, 2, Env, Tpset, Ctx);
                    false -> case ((H =:= "vec-push") orelse (H =:= "pvec-push") orelse (H =:= "pvec-set")) of
                        true -> xae_t18b_chk_opaque_args(Args, 0, 1, Env, Tpset, Ctx);
                        false -> case (H =:= "pmap-vec") of
                            true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                true -> xae_t18b_chk_opaque_args(al_cdr(Args), 0, 1, Env, Tpset, Ctx);
                                false -> true
                            end;
                            false -> case (H =:= "pfold") of
                                true -> case ((is_list(Args) andalso Args =/= []) andalso
                                    al_pairp(al_cdr(Args)) andalso
                                    al_pairp(al_cdr(al_cdr(Args))) andalso
                                    al_pairp(al_cdr(al_cdr(al_cdr(Args))))) of
                                    true -> xae_t18b_chk_opaque_args(al_cdr(al_cdr(al_cdr(Args))), 0, 1, Env, Tpset, Ctx);
                                    false -> true
                                end;
                                false -> case (H =:= "map") of
                                    true -> xae_t18b_chk_opaque_keys(Args, Env, Tpset, Ctx);
                                    false -> true
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when `raw-ty` (expanded, peeling `?` and `or`) contains a `vec`, `vector`, or `tuple` type pattern member.
% local
% -spec xae_t18b_ty_vec_like_p(any(), any(), any(), integer()) -> boolean().
xae_t18b_ty_vec_like_p(RawTy, Smap, Tpset, Depth) ->
    case ((RawTy =:= nil orelse RawTy =:= []) orelse (Depth > 32)) of
        true -> nil;
        false ->
            Ty = xae_expand_type(RawTy, Smap, Tpset, #{}, #{}),
            case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
                true -> S = string:lowercase(al_str(Ty)),
                ((S =:= "vec") orelse (S =:= "vector") orelse (S =:= "tuple"));
                false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty)) andalso (not al_null(al_car(Ty)))) of
                    true -> Hs = string:lowercase(al_str(al_car(Ty))),
                    case ((Hs =:= "vec") orelse (Hs =:= "vector") orelse (Hs =:= "tuple")) of
                        true -> true;
                        false -> case ((Hs =:= "?") andalso al_pairp(al_cdr(Ty))) of
                            true -> xae_t18b_ty_vec_like_p(al_car(al_cdr(Ty)), Smap, Tpset, al_wrap((Depth + 1)));
                            false -> case (Hs =:= "or") of
                                true -> xae_t18b_ty_vec_like_list_p(al_cdr(Ty), Smap, Tpset, al_wrap((Depth + 1)));
                                false -> nil
                            end
                        end
                    end;
                    false -> nil
                end
            end
    end.

%% Scans a union member list for any vec/vector/tuple member.
% local
% -spec xae_t18b_ty_vec_like_list_p(any(), any(), any(), integer()) -> boolean().
xae_t18b_ty_vec_like_list_p(Ts, Smap, Tpset, Depth) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> nil;
        false -> case al_truthy(xae_t18b_ty_vec_like_p(al_car(Ts), Smap, Tpset, Depth)) of
            true -> true;
            false -> xae_t18b_ty_vec_like_list_p(al_cdr(Ts), Smap, Tpset, Depth)
        end
    end.

%% True when `raw-ty` expands to a structural `(record ...)` or `map` type that can never match a pure `(dyn T)`.
% local
% -spec xae_t18b_ty_rec_or_map_p(any(), any(), any()) -> boolean().
xae_t18b_ty_rec_or_map_p(RawTy, Smap, Tpset) ->
    Ty = xae_expand_type(RawTy, Smap, Tpset, #{}, #{}),
    case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
        true -> (string:lowercase(al_str(Ty)) =:= "map");
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty)) andalso (not al_null(al_car(Ty)))) of
            true -> Hs = string:lowercase(al_str(al_car(Ty))),
            case xae_t15_record_head_p(Hs) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (Hs =:= "map")
            end;
            false -> nil
        end
    end.

%% Recursively checks `pat` against scrutinee type `sty` for forged dyn tags, opaque vector/literal patterns,
%% impossible record patterns, and nested sub-pattern opacity (`cons`, `list`, `vec`, `record`, struct/ADT, `:`, `or`).
% -spec xae_t18b_chk_pat_opaque(any(), any(), integer(), any(), any(), any()) -> boolean().
xae_t18b_chk_pat_opaque(Pat, Sty, ArmIdx, Smap, Tpset, Ctx) ->
    DynTn = xae_t18b_dyn_trait_in(Sty, Smap, Tpset, 0),
    PureTn = xae_t18b_pure_dyn_trait(Sty, Smap, Tpset, 0),
    case (is_tuple(Pat) andalso element(1, Pat) =:= al_vec) of
        true -> case al_truthy(xae_t18b_has_forged_dyn_p(Pat)) of
            true -> xae_raise("Type error: dyn values are built only by pack-dyn");
            false -> case (not (DynTn =:= nil orelse DynTn =:= [])) of
                true -> xae_t18b_opaque_err(DynTn, Ctx);
                false -> true
            end
        end;
        false -> case (not ((is_list(Pat) andalso Pat =/= []) andalso
            is_atom(al_car(Pat)) andalso
            (not al_null(al_car(Pat))))) of
            true -> true;
            false -> Hn = string:lowercase(al_str(al_car(Pat))),
            Fnm = al_vec_get_or(Ctx, 4, nil),
            case (Hn =:= "quote") of
                true -> case al_truthy(xae_t18b_has_forged_dyn_p(al_cdr(Pat))) of
                    true -> xae_raise("Type error: dyn values are built only by pack-dyn");
                    false -> true
                end;
                false -> case (Hn =:= "__xa_vec_lit") of
                    true -> case al_truthy(xae_t18b_has_forged_dyn_p(al_cdr(Pat))) of
                        true -> xae_raise("Type error: dyn values are built only by pack-dyn");
                        false -> case (not (DynTn =:= nil orelse DynTn =:= [])) of
                            true -> xae_t18b_opaque_err(DynTn, Ctx);
                            false -> true
                        end
                    end;
                    false -> case (Hn =:= "or") of
                        true -> xae_t18b_chk_pats_opaque(al_cdr(Pat), Sty, ArmIdx, Smap, Tpset, Ctx);
                        false -> case (Hn =:= "vec") of
                            true -> case (not (DynTn =:= nil orelse DynTn =:= [])) of
                                true -> xae_t18b_opaque_err(DynTn, Ctx);
                                false -> xae_t18b_chk_vec_subpats(al_cdr(Pat), Sty, ArmIdx, Smap, Tpset, Ctx)
                            end;
                            false -> case ((Hn =:= ":") andalso al_pairp(al_cdr(Pat)) andalso al_pairp(al_cdr(al_cdr(Pat)))) of
                                true -> Sub = al_car(al_cdr(Pat)),
                                Rty = al_nth(2, Pat),
                                case ((not (DynTn =:= nil orelse DynTn =:= [])) andalso
                                    al_truthy(xae_t18b_ty_vec_like_p(Rty, Smap, Tpset, 0))) of
                                    true -> xae_t18b_opaque_err(DynTn, Ctx);
                                    false -> case ((not (PureTn =:= nil orelse PureTn =:= [])) andalso
                                        al_truthy(xae_t18b_ty_rec_or_map_p(Rty, Smap, Tpset))) of
                                        true -> xae_raise(
                                            ("Type error" ++ case (Fnm =:= nil orelse Fnm =:= []) of
                                                true -> "";
                                                false -> (" in " ++ Fnm)
                                            end ++ ": match arm " ++ al_str(ArmIdx) ++ " (" ++ xae_format_sexp(Pat) ++ ") can never match struct: dyn:" ++ xae_t18b_dyn_nom(PureTn))
                                        );
                                        false -> xae_t18b_chk_pat_opaque(Sub, Sty, ArmIdx, Smap, Tpset, Ctx)
                                    end
                                end;
                                false -> case (Hn =:= "record") of
                                    true -> case (not (PureTn =:= nil orelse PureTn =:= [])) of
                                        true ->
                                            xae_raise(
                                                ("Type error" ++ case (Fnm =:= nil orelse Fnm =:= []) of
                                                    true -> "";
                                                    false -> (" in " ++ Fnm)
                                                end ++ ": match arm " ++ al_str(ArmIdx) ++ " (" ++ xae_format_sexp(Pat) ++ ") can never match struct: dyn:" ++ xae_t18b_dyn_nom(PureTn))
                                            );
                                        false -> xae_t18b_chk_rec_subpats(al_cdr(Pat), Sty, ArmIdx, Smap, Tpset, Ctx)
                                    end;
                                    false -> xae_t18b_chk_nested_pat(Hn, al_cdr(Pat), Sty, ArmIdx, Smap, Tpset, Ctx)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Applies `xae-t18b-chk-pat-opaque` across every alternative of an `or` pattern.
% local
% -spec xae_t18b_chk_pats_opaque(any(), any(), integer(), any(), any(), any()) -> boolean().
xae_t18b_chk_pats_opaque(Ps, Sty, ArmIdx, Smap, Tpset, Ctx) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> true;
        false ->
            xae_t18b_chk_pat_opaque(al_car(Ps), Sty, ArmIdx, Smap, Tpset, Ctx),
            xae_t18b_chk_pats_opaque(al_cdr(Ps), Sty, ArmIdx, Smap, Tpset, Ctx)
    end.

%% Checks paired sub-patterns against corresponding element types (or nil when the type list ends).
% local
% -spec xae_t18b_chk_zip_pats(any(), any(), integer(), any(), any(), any()) -> boolean().
xae_t18b_chk_zip_pats(Ps, Ts, ArmIdx, Smap, Tpset, Ctx) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> true;
        false ->
            xae_t18b_chk_pat_opaque(
                al_car(Ps),
                case (is_list(Ts) andalso Ts =/= []) of
                    true -> al_car(Ts);
                    false -> nil
                end,
                ArmIdx,
                Smap,
                Tpset,
                Ctx
            ),
            xae_t18b_chk_zip_pats(
                al_cdr(Ps),
                case (is_list(Ts) andalso Ts =/= []) of
                    true -> al_cdr(Ts);
                    false -> nil
                end,
                ArmIdx,
                Smap,
                Tpset,
                Ctx
            )
    end.

%% Checks every sub-pattern in `ps` against one uniform element type `ety`.
% local
% -spec xae_t18b_chk_all_pats(any(), any(), integer(), any(), any(), any()) -> boolean().
xae_t18b_chk_all_pats(Ps, Ety, ArmIdx, Smap, Tpset, Ctx) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> true;
        false ->
            xae_t18b_chk_pat_opaque(al_car(Ps), Ety, ArmIdx, Smap, Tpset, Ctx),
            xae_t18b_chk_all_pats(al_cdr(Ps), Ety, ArmIdx, Smap, Tpset, Ctx)
    end.

%% Descends into `(vec p ...)` sub-patterns using element/tuple types from expanded `sty`.
% local
% -spec xae_t18b_chk_vec_subpats(any(), any(), integer(), any(), any(), any()) -> boolean().
xae_t18b_chk_vec_subpats(Ps, Sty, ArmIdx, Smap, Tpset, Ctx) ->
    U = case (Sty =:= nil orelse Sty =:= []) of
        true -> nil;
        false -> xae_expand_type(xae_t12_unwrap_opt(Sty), Smap, Tpset, #{}, #{})
    end,
    Ch = case ((is_list(U) andalso U =/= []) andalso is_atom(al_car(U)) andalso (not al_null(al_car(U)))) of
        true -> xae_unbang_type_str(al_car(U));
        false -> ""
    end,
    case (((Ch =:= "vec") orelse (Ch =:= "vector")) andalso al_pairp(al_cdr(U))) of
        true -> xae_t18b_chk_all_pats(Ps, al_car(al_cdr(U)), ArmIdx, Smap, Tpset, Ctx);
        false -> case (Ch =:= "tuple") of
            true -> xae_t18b_chk_zip_pats(Ps, al_cdr(U), ArmIdx, Smap, Tpset, Ctx);
            false -> xae_t18b_chk_all_pats(Ps, nil, ArmIdx, Smap, Tpset, Ctx)
        end
    end.

%% Descends into `(record f ...)` field sub-patterns using field types from an expanded record or map `sty`.
% local
% -spec xae_t18b_chk_rec_subpats(any(), any(), integer(), any(), any(), any()) -> boolean().
xae_t18b_chk_rec_subpats(Fargs, Sty, ArmIdx, Smap, Tpset, Ctx) ->
    case (not (is_list(Fargs) andalso Fargs =/= [])) of
        true -> true;
        false ->
            U = case (Sty =:= nil orelse Sty =:= []) of
                true -> nil;
                false -> xae_expand_type(xae_t12_unwrap_opt(Sty), Smap, Tpset, #{}, #{})
            end,
            Ch = case ((is_list(U) andalso U =/= []) andalso is_atom(al_car(U)) andalso (not al_null(al_car(U)))) of
                true -> xae_unbang_type_str(al_car(U));
                false -> ""
            end,
            Rfs = case al_truthy(xae_t15_record_head_p(Ch)) of
                true -> al_at(xae_t15_parse_record(U), 1);
                false -> nil
            end,
            Mvt = case ((Ch =:= "map") andalso al_pairp(al_cdr(al_cdr(U)))) of
                true -> ['?', al_nth(2, U)];
                false -> nil
            end,
            xae_t18b_chk_rec_fargs(Fargs, Rfs, Mvt, ArmIdx, Smap, Tpset, Ctx)
    end.

%% Walks raw record pattern entries checking `(:k sub)` and `(:k :opt sub)` sub-patterns against their field types.
% local
% -spec xae_t18b_chk_rec_fargs(any(), any(), any(), integer(), any(), any(), any()) -> boolean().
xae_t18b_chk_rec_fargs(Fargs, Rfs, Mvt, ArmIdx, Smap, Tpset, Ctx) ->
    case (not (is_list(Fargs) andalso Fargs =/= [])) of
        true -> true;
        false ->
            El = al_car(Fargs),
            case ((is_list(El) andalso El =/= []) andalso
                al_truthy(xae_proper_list_p(El)) andalso
                is_atom(al_car(El)) andalso
                (not al_null(al_car(El)))) of
                true ->
                    N = xae_proper_list_len_loop(El, 0),
                    Kw = string:lowercase(al_str(al_car(El))),
                    Ft0 = case (Rfs =:= nil orelse Rfs =:= []) of
                        true -> Mvt;
                        false -> xae_t18b_rec_fty(Rfs, Kw, nil)
                    end,
                    case ((N =:= 2) andalso (not al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(El)))))) of
                        true -> xae_t18b_chk_pat_opaque(al_car(al_cdr(El)), Ft0, ArmIdx, Smap, Tpset, Ctx);
                        false -> case ((N =:= 3) andalso al_truthy(xae_t18_opt_kw_p(al_car(al_cdr(El))))) of
                            true -> xae_t18b_chk_pat_opaque(
                                al_nth(2, El),
                                case (Ft0 =:= nil orelse Ft0 =:= []) of
                                    true -> nil;
                                    false -> ['?', Ft0]
                                end,
                                ArmIdx,
                                Smap,
                                Tpset,
                                Ctx
                            );
                            false -> true
                        end
                    end;
                false -> true
            end,
            xae_t18b_chk_rec_fargs(al_cdr(Fargs), Rfs, Mvt, ArmIdx, Smap, Tpset, Ctx)
    end.

%% Descends into `cons`, `list`, and struct/ADT constructor sub-patterns using component types from expanded `sty`.
% local
% -spec xae_t18b_chk_nested_pat(string(), any(), any(), integer(), any(), any(), any()) -> boolean().
xae_t18b_chk_nested_pat(Hn, Args, Sty, ArmIdx, Smap, Tpset, Ctx) ->
    U = case (Sty =:= nil orelse Sty =:= []) of
        true -> nil;
        false -> xae_expand_type(xae_t12_unwrap_opt(Sty), Smap, Tpset, #{}, #{})
    end,
    Ch = case ((is_list(U) andalso U =/= []) andalso is_atom(al_car(U)) andalso (not al_null(al_car(U)))) of
        true -> xae_unbang_type_str(al_car(U));
        false -> ""
    end,
    case ((Hn =:= "cons") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
        true -> case ((Ch =:= "list") andalso al_pairp(al_cdr(U))) of
            true -> xae_t18b_chk_pat_opaque(al_car(Args), al_car(al_cdr(U)), ArmIdx, Smap, Tpset, Ctx),
            xae_t18b_chk_pat_opaque(al_car(al_cdr(Args)), U, ArmIdx, Smap, Tpset, Ctx);
            false -> case ((Ch =:= "pair") andalso al_pairp(al_cdr(al_cdr(U)))) of
                true -> xae_t18b_chk_pat_opaque(al_car(Args), al_car(al_cdr(U)), ArmIdx, Smap, Tpset, Ctx),
                xae_t18b_chk_pat_opaque(al_car(al_cdr(Args)), al_nth(2, U), ArmIdx, Smap, Tpset, Ctx);
                false -> xae_t18b_chk_all_pats(Args, nil, ArmIdx, Smap, Tpset, Ctx)
            end
        end;
        false -> case (Hn =:= "list") of
            true -> xae_t18b_chk_all_pats(
                Args,
                case ((Ch =:= "list") andalso al_pairp(al_cdr(U))) of
                    true -> al_car(al_cdr(U));
                    false -> nil
                end,
                ArmIdx,
                Smap,
                Tpset,
                Ctx
            );
            false -> Sctors = al_at(Ctx, 2),
            Mp = xae_split_mod_prefix(Hn),
            Crec = case maps:get((al_car(Mp) ++ "make-" ++ al_cdr(Mp)), Sctors, nil) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    maps:get(Hn, Sctors, nil)
            end,
            Ftys = case (Crec =:= nil orelse Crec =:= []) of
                true -> nil;
                false -> case (al_pairp(al_at(Crec, 1)) andalso
                    (is_list(U) andalso U =/= []) andalso
                    (Ch =:= al_at(Crec, 0)) andalso
                    (xae_proper_list_len_loop(al_at(Crec, 1), 0) =:= xae_proper_list_len_loop(al_cdr(U), 0))) of
                    true -> xae_t15_subst_many_list(al_at(Crec, 2), xae_t18b_zip_binds(al_at(Crec, 1), al_cdr(U), #{}), nil);
                    false -> al_at(Crec, 2)
                end
            end,
            xae_t18b_chk_zip_pats(Args, Ftys, ArmIdx, Smap, Tpset, Ctx)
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

