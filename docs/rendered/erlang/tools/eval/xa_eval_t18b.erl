% [Alien pure view (erlang) | 227 fns, 0 structs | 2 effectful]
-module(alien_mod).
-export([xae_t18b_dyn_form_p/1, xae_t18b_eff_atom_p/1, xae_t18b_eff_arg_p/1, xae_t18b_hdr_tp_count/1, xae_t18b_strip_eff_syms/1, xae_t18b_split_eff_args/1, xae_t18b_strip_eff_args/1, xae_t18b_unary_wcon_tp/2, xae_t18b_norm_eff/2, xae_t18b_fmt_eff/1, xae_t18b_eff_var_ok_p/3, xae_t18b_trait_eff_rec/2, xae_t18b_trait_eps/2, xae_t18b_trait_vars/2, xae_t18b_trait_has_eff_p/1, xae_t18b_chk_method_eff/4, xae_t18b_eval_trait/2, xae_t18b_chk_hdr_shorthand/3, xae_t18b_validate_where_cons/5, xae_t18b_impl_needs_p/2, xae_t18b_eval_impl/2, xae_t18b_parse_dyn_spec/1, xae_t18b_try_parse_dyn_spec/1, xae_t18b_validate_dyn_bangs/2, xae_t18b_dyn_has_unique_p/1, xae_t18b_dyn_type_expr_p/3, xae_t18b_alias_refs_dyn/4, xae_t18b_expand_dyn_in/6, xae_t18b_mod_rw_dyn_spec/3, xae_t18b_mod_rw_dyn_type/3, xae_t18b_mod_rw_pack_dyn/4, xae_t18b_chk_object_safe/2, xae_t18b_dyn_slots/2, xae_t18b_dyn_method_slot/4, xae_t18b_chk_dyn_assocs/3, xae_t18b_validate_dyn_type/4, xae_t18b_validate_pack_dyn_expr/4, xae_t18b_norm_dyn/2, xae_t18b_dyn_nom/1, xae_t18b_dyn_unnom/1, xae_t18b_dyn_ok_p/3, xae_t18b_dyn_val_p/1, xae_t18b_disp_dyn/7, xae_t18b_eval_pack_dyn_d/4, xae_t18b_zip_binds/3, xae_t18b_eff_of/4, xae_t18b_audit_top_impl/2, xae_t18b_has_forged_dyn_p/1, xae_t18b_infer_ty/4, xae_t18b_rec_fty/3, xae_t18b_reg_struct_ctor/2, xae_t18b_infer_t15_gctor/4, xae_t18b_audit_program/2, xae_t18b_caps_wspec/4, xae_t18b_param_of_type/3, xae_t18b_caps_wspec_ub/3, xae_t18b_caps_lists_concrete_p/1, xae_t18b_caps_names_p/1, xae_t18b_caps_lists_mask/2, xae_t18b_caps_names_mask/2, xae_t18b_trait_caps_ub/2, xae_t18b_impl_effs_ub/4, xae_t18b_caps_raw_mask/2]).

%% True when `texpr` is a `(dyn ...)` proper list form.
% -spec xae_t18b_dyn_form_p(any()) -> boolean().
xae_t18b_dyn_form_p(Texpr) ->
    case (is_list(Texpr) andalso Texpr =/= []) of
        true ->
            case al_truthy(xae_case_proper_p(Texpr)) of
                true ->
                    (is_atom(al_car(Texpr)) andalso
                        (not al_null(al_car(Texpr))) andalso
                        (string:lowercase(al_str(al_car(Texpr))) =:= "dyn"));
                false -> nil
            end;
        false -> nil
    end.

%% True when `x` is a `!`-prefixed effect symbol (excluding FBIP uniqueness bases like `!vec`).
% -spec xae_t18b_eff_atom_p(any()) -> boolean().
xae_t18b_eff_atom_p(X) ->
    xae_eff_sym_shape_p(X).

%% True when every element of a non-empty proper list `xs` is a `!`-prefixed effect atom (or nested effect list).
% local
% -spec xae_t18b_eff_list_elems_p(any()) -> boolean().
xae_t18b_eff_list_elems_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> case (al_truthy(xae_t18b_eff_atom_p(al_car(Xs))) orelse
                (al_pairp(al_car(Xs)) andalso al_truthy(xae_t18b_eff_list_elems_p(al_car(Xs))))) of
                true ->
                    xae_t18b_eff_list_elems_p(al_cdr(Xs));
                false -> nil
            end;
            false -> nil
        end
    end.

%% True when `x` has the syntactic shape of an effect argument: `!cap`, `!pure`, `!e`, or `(!cap ...)`.
% -spec xae_t18b_eff_arg_p(any()) -> boolean().
xae_t18b_eff_arg_p(X) ->
    case xae_t18b_eff_atom_p(X) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(X) andalso X =/= []) of true -> xae_t18b_eff_list_elems_p(X); false -> nil end
    end.

%% Counts the non-effect type parameters in a raw trait header parameter list.
% -spec xae_t18b_hdr_tp_count(any()) -> integer().
xae_t18b_hdr_tp_count(Ps) ->
    xae_t18b_hdr_tp_count_loop(Ps, 0).

%% Tail-recursive counter skipping `!`-prefixed effect parameters in a trait header.
% local
% -spec xae_t18b_hdr_tp_count_loop(any(), integer()) -> integer().
xae_t18b_hdr_tp_count_loop(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false ->
            P = al_car(Ps),
            xae_t18b_hdr_tp_count_loop(
                al_cdr(Ps),
                case (al_truthy(xae_sym_bang_p(P)) orelse
                    ((is_list(P) andalso P =/= []) andalso al_truthy(xae_sym_bang_p(al_car(P))))) of
                    true -> Acc;
                    false -> al_wrap((Acc + 1))
                end
            )
    end.

%% Extracts lowercased non-effect type parameter names from a trait header parameter list.
xae_t18b_strip_eff_syms(Ps) ->
    xae_t18b_strip_eff_syms_loop(Ps, nil).

%% Accumulates lowercased non-effect symbols from `ps`.
% local
xae_t18b_strip_eff_syms_loop(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            case (is_atom(P) andalso
                (not (P =:= nil orelse P =:= [])) andalso
                (not al_truthy(xae_sym_bang_p(P)))) of
                true -> xae_t18b_strip_eff_syms_loop(al_cdr(Ps), al_cons(string:lowercase(al_str(P)), Acc));
                false -> xae_t18b_strip_eff_syms_loop(al_cdr(Ps), Acc)
            end
    end.

%% Splits an impl target or `:where` argument list into `(values type-args eff-args bad-order-p)`.
xae_t18b_split_eff_args(Xs) ->
    xae_t18b_split_eff_loop(Xs, nil, nil, nil).

%% Walks `xs`, collecting leading type arguments and trailing effect arguments; flags any type after an effect.
% local
% -spec xae_t18b_split_eff_loop(any(), any(), any(), boolean()) -> any().
xae_t18b_split_eff_loop(Xs, Tacc, Eacc, InEff) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> {values, lists:reverse(Tacc), lists:reverse(Eacc), nil};
        false ->
            X = al_car(Xs),
            case al_truthy(xae_t18b_eff_arg_p(X)) of
                true -> xae_t18b_split_eff_loop(al_cdr(Xs), Tacc, al_cons(X, Eacc), true);
                false -> case al_truthy(InEff) of
                    true -> {values, lists:reverse(Tacc), lists:reverse(Eacc), true};
                    false -> xae_t18b_split_eff_loop(al_cdr(Xs), al_cons(X, Tacc), Eacc, nil)
                end
            end
    end.

%% Strips trailing effect arguments from an impl target list or `:where` constraint argument list.
xae_t18b_strip_eff_args(Xs) ->
    {values, Targs, _Eargs, _Bad} = xae_t18b_split_eff_args(Xs),
    Targs.

%% Returns the lowercase type-parameter name when `:where` trait constraint `w` has one bare type arg in `tpset`.
xae_t18b_unary_wcon_tp(W, Tpset) ->
    case (not (al_at(W, 0) =:= trait)) of
        true -> nil;
        false ->
            Targs = xae_t18b_strip_eff_args(al_at(W, 2)),
            case ((is_list(Targs) andalso Targs =/= []) andalso
                al_null(al_cdr(Targs)) andalso
                is_atom(al_car(Targs)) andalso
                (not al_null(al_car(Targs))) andalso
                maps:is_key(string:lowercase(al_str(al_car(Targs))), Tpset)) of
                true -> string:lowercase(al_str(al_car(Targs)));
                false -> nil
            end
    end.

%% Lexicographic byte comparison `a < b` on strings for canonical effect sorting.
% local
% -spec xae_t18b_str_lt_loop(string(), string(), integer(), integer(), integer()) -> boolean().
xae_t18b_str_lt_loop(A, B, I, Na, Nb) ->
    case ((I >= Na) andalso (I >= Nb)) of
        true -> nil;
        false -> case (I >= Na) of
            true -> true;
            false -> case (I >= Nb) of
                true -> nil;
                false -> case (al_at(A, I) < al_at(B, I)) of
                    true -> true;
                    false -> case (al_at(A, I) > al_at(B, I)) of
                        true -> nil;
                        false -> xae_t18b_str_lt_loop(A, B, al_wrap((I + 1)), Na, Nb)
                    end
                end
            end
        end
    end.

%% True when string `a` sorts strictly before string `b`.
% local
% -spec xae_t18b_str_lt_p(string(), string()) -> boolean().
xae_t18b_str_lt_p(A, B) ->
    xae_t18b_str_lt_loop(A, B, 0, al_len(A), al_len(B)).

%% Inserts string `s` into a sorted, deduplicated list of strings.
% local
% -spec xae_t18b_insert_sorted(string(), any()) -> any().
xae_t18b_insert_sorted(S, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [S];
        false -> case (S =:= al_car(Xs)) of
            true -> Xs;
            false -> case al_truthy(xae_t18b_str_lt_p(S, al_car(Xs))) of
                true -> al_cons(S, Xs);
                false -> al_cons(al_car(Xs), xae_t18b_insert_sorted(S, al_cdr(Xs)))
            end
        end
    end.

%% Inserts every string from `items` into sorted deduplicated list `acc`.
% local
xae_t18b_insert_all(Items, Acc) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> Acc;
        false -> xae_t18b_insert_all(al_cdr(Items), xae_t18b_insert_sorted(al_car(Items), Acc))
    end.

%% Flattens an effect expression with substitution map `sub` (`"!e"` -> list of cap/var strings) into raw strings.
% local
xae_t18b_flatten_eff(E, Sub, Acc) ->
    case (E =:= nil orelse E =:= []) of
        true -> Acc;
        false -> case is_atom(E) of
            true -> Low = string:lowercase(al_str(E)),
            case (Low =:= "!pure") of
                true -> Acc;
                false -> case maps:is_key(Low, Sub) of
                    true -> xae_t18b_insert_all(maps:get(Low, Sub, nil), Acc);
                    false -> xae_t18b_insert_sorted(Low, Acc)
                end
            end;
            false -> case (is_list(E) andalso E =/= []) of
                true -> xae_t18b_flatten_eff(al_cdr(E), Sub, xae_t18b_flatten_eff(al_car(E), Sub, Acc));
                false -> Acc
            end
        end
    end.

%% Normalizes an effect specification under substitution `sub`: substituted, flattened, `!pure` dropped, deduped, sorted.
xae_t18b_norm_eff(E, Sub) ->
    xae_t18b_flatten_eff(E, Sub, nil).

%% Formats a normalized effect list (`nil` -> `"!pure"`, singleton -> `"!fs"`, multi -> `"(!fs !io)"`).
% -spec xae_t18b_fmt_eff(any()) -> string().
xae_t18b_fmt_eff(Nf) ->
    case (Nf =:= nil orelse Nf =:= []) of
        true -> "!pure";
        false -> case al_null(al_cdr(Nf)) of
            true -> al_car(Nf);
            false -> ("(" ++ string_join(Nf, " ") ++ ")")
        end
    end.

%% Converts a normalized effect list back to surface syntax (`!pure`, `!cap`, or `(!cap1 !cap2)`).
% local
xae_t18b_nf_to_sexp(Nf) ->
    case (Nf =:= nil orelse Nf =:= []) of
        true -> '!pure';
        false -> case al_null(al_cdr(Nf)) of
            true -> al_sym(al_car(Nf));
            false -> xae_syms_of(Nf, nil)
        end
    end.

%% Checks whether normalized impl effects `eff-nf` satisfy required `req-nf` under variance `v` (`'co`, `'contra`, `'inv`).
% -spec xae_t18b_eff_var_ok_p(any(), any(), atom()) -> boolean().
xae_t18b_eff_var_ok_p(EffNf, ReqNf, V) ->
    case (V =:= co) of
        true -> xae_eff_subset_p(EffNf, ReqNf);
        false -> case (V =:= contra) of
            true -> xae_eff_subset_p(ReqNf, EffNf);
            false -> (EffNf =:= ReqNf)
        end
    end.

%% Renders variance symbol `'co` / `'contra` / `'inv` as diagnostic prose (`covariant` / `contravariant` / `invariant`).
% local
% -spec xae_t18b_var_name(atom()) -> string().
xae_t18b_var_name(V) ->
    case (V =:= co) of
        true -> "covariant";
        false -> case (V =:= contra) of
            true -> "contravariant";
            false -> "invariant"
        end
    end.

%% Reads the Wave-T18B trait effect metadata `#(eps vars super-effs)` from `smap`, or nil if none.
% -spec xae_t18b_trait_eff_rec(string(), any()) -> any().
xae_t18b_trait_eff_rec(Tname, Smap) ->
    maps:get(al_sym(("__trait_eff:" ++ Tname)), Smap, nil).

%% Returns the declared effect parameter list of trait `tname` (or nil).
% -spec xae_t18b_trait_eps(string(), any()) -> any().
xae_t18b_trait_eps(Tname, Smap) ->
    R = xae_t18b_trait_eff_rec(Tname, Smap),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> al_at(R, 0)
    end.

%% Returns the per-effect-parameter variance list of trait `tname` (or nil).
% -spec xae_t18b_trait_vars(string(), any()) -> any().
xae_t18b_trait_vars(Tname, Smap) ->
    R = xae_t18b_trait_eff_rec(Tname, Smap),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> al_at(R, 1)
    end.

%% True when any element in normalized effect list `nf` is an effect variable (not a builtin capability).
% local
% -spec xae_t18b_nf_has_var_p(any()) -> boolean().
xae_t18b_nf_has_var_p(Nf) ->
    case (not (is_list(Nf) andalso Nf =/= [])) of
        true -> nil;
        false -> case al_truthy(begin
            S = al_car(Nf),
            B = case (al_len(S) > 1) of
                true -> al_sub(S, 1, al_len(S));
                false -> ""
            end,
            (not al_truthy(xae_cap_name_valid_p(B)))
        end) of
            true -> true;
            false -> xae_t18b_nf_has_var_p(al_cdr(Nf))
        end
    end.

%% Returns the first effect variable in a raw effect expression (not `!pure` and not a valid capability), or nil.
% local
xae_t18b_first_eff_var(E) ->
    case (E =:= nil orelse E =:= []) of
        true -> nil;
        false -> case is_atom(E) of
            true -> Low = string:lowercase(al_str(E)),
            Base = case ((al_len(Low) > 1) andalso (al_at(Low, 0) =:= 33)) of
                true -> al_sub(Low, 1, al_len(Low));
                false -> ""
            end,
            case ((Base =:= "pure") orelse al_truthy(xae_cap_name_valid_p(Base))) of
                true -> nil;
                false -> Low
            end;
            false -> case (is_list(E) andalso E =/= []) of
                true -> H = xae_t18b_first_eff_var(al_car(E)),
                case (not (H =:= nil orelse H =:= [])) of
                    true -> H;
                    false -> xae_t18b_first_eff_var(al_cdr(E))
                end;
                false -> nil
            end
        end
    end.

%% Pads trailing missing effect arguments up to `want` with `'!pure`.
% local
% -spec xae_t18b_pad_effs(any(), integer()) -> any().
xae_t18b_pad_effs(Es, Want) ->
    Got = xae_proper_list_len_loop(Es, 0),
    case (Got >= Want) of
        true -> Es;
        false -> (Es ++ xae_t18b_repeat_pure(al_wrap((Want - Got)), nil))
    end.

%% Builds a list of `n` `'!pure` symbols.
% local
% -spec xae_t18b_repeat_pure(integer(), any()) -> any().
xae_t18b_repeat_pure(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xae_t18b_repeat_pure(al_wrap((N - 1)), al_cons('!pure', Acc))
    end.

%% True when a raw `(trait (Name ...) ...)` header includes any `!`-prefixed effect parameter or `(!e ...)` form.
% -spec xae_t18b_trait_has_eff_p(any()) -> boolean().
xae_t18b_trait_has_eff_p(Args) ->
    case (is_list(Args) andalso Args =/= []) of
        true ->
            case al_pairp(al_car(Args)) of
                true ->
                    case al_truthy(xae_case_proper_p(al_car(Args))) of
                        true ->
                            xae_t18b_list_has_eff_param_p(al_cdr(al_car(Args)));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Scans header parameter list `ps` for any `!`-prefixed symbol or pair headed by one.
% local
% -spec xae_t18b_list_has_eff_param_p(any()) -> boolean().
xae_t18b_list_has_eff_param_p(Ps) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case (al_truthy(xae_sym_bang_p(al_car(Ps))) orelse
            (al_pairp(al_car(Ps)) andalso al_truthy(xae_sym_bang_p(al_car(al_car(Ps)))))) of
            true -> true;
            false -> xae_t18b_list_has_eff_param_p(al_cdr(Ps))
        end
    end.

%% Validates a single effect token in a trait method's effect clause against capabilities, `!pure`, and `effset`.
% local
% -spec xae_t18b_chk_method_eff_atom(any(), any(), string(), string()) -> boolean().
xae_t18b_chk_method_eff_atom(X, Effset, Mlow, Tname) ->
    case (not (is_atom(X) andalso (not (X =:= nil orelse X =:= [])) andalso al_truthy(xae_sym_bang_p(X)))) of
        true -> xae_raise(("Trait error: method " ++ Mlow ++ " of trait " ++ Tname ++ " has a malformed effect clause"));
        false ->
            Low = string:lowercase(al_str(X)),
            Base = case (al_len(Low) > 1) of
                true -> al_sub(Low, 1, al_len(Low));
                false -> ""
            end,
            case ((Base =:= "pure") orelse al_truthy(xae_cap_name_valid_p(Base)) orelse maps:is_key(Low, Effset)) of
                true -> true;
                false -> xae_raise(("Trait error: undeclared effect variable " ++ Low ++ " in method " ++ Mlow ++ " of trait " ++ Tname))
            end
    end.

%% Validates every element of a parenthesized method effect list.
% local
% -spec xae_t18b_chk_method_eff_list(any(), any(), string(), string()) -> boolean().
xae_t18b_chk_method_eff_list(Xs, Effset, Mlow, Tname) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> xae_raise(("Trait error: method " ++ Mlow ++ " of trait " ++ Tname ++ " has a malformed effect clause"));
            false -> case al_pairp(al_car(Xs)) of
                true -> xae_t18b_chk_method_eff_list(al_car(Xs), Effset, Mlow, Tname);
                false -> xae_t18b_chk_method_eff_atom(al_car(Xs), Effset, Mlow, Tname)
            end,
            xae_t18b_chk_method_eff_list(al_cdr(Xs), Effset, Mlow, Tname)
        end
    end.

%% Validates a trait method's effect clause for any trait (with or without effect parameters), rejecting undeclared `!e`.
% -spec xae_t18b_chk_method_eff(any(), any(), string(), string()) -> boolean().
xae_t18b_chk_method_eff(Eff, Effset, Mlow, Tname) ->
    case (Eff =:= nil orelse Eff =:= []) of
        true -> true;
        false -> case is_atom(Eff) of
            true -> xae_t18b_chk_method_eff_atom(Eff, Effset, Mlow, Tname);
            false -> case ((is_list(Eff) andalso Eff =/= []) andalso al_truthy(xae_case_proper_p(Eff))) of
                true -> xae_t18b_chk_method_eff_list(Eff, Effset, Mlow, Tname);
                false -> xae_raise(("Trait error: method " ++ Mlow ++ " of trait " ++ Tname ++ " has a malformed effect clause"))
            end
        end
    end.

%% Partitions trait header parameters into `(values tps eps)` with Wave-T18B rule 1 diagnostics.
% local
% -spec xae_t18b_parse_trait_params(any(), string(), any(), any(), any()) -> any().
xae_t18b_parse_trait_params(Ps, Tname, Seen, Tpacc, Epacc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true ->
            case (Tpacc =:= nil orelse Tpacc =:= []) of
                true -> xae_raise(("Trait error: trait " ++ Tname ++ " expects at least 1 type parameter"));
                false -> {values, lists:reverse(Tpacc), lists:reverse(Epacc)}
            end;
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso
                is_atom(al_car(P)) andalso
                (not al_null(al_car(P))) andalso
                al_truthy(xae_sym_bang_p(al_car(P)))) of
                true -> xae_raise(("Trait error: effect parameter " ++ string:lowercase(al_str(al_car(P))) ++ " of trait " ++ Tname ++ " cannot carry trait constraints"));
                false -> case (not (is_atom(P) andalso (not (P =:= nil orelse P =:= [])))) of
                    true -> xae_raise(("Trait error: invalid type parameter in trait " ++ Tname));
                    false -> Raw = al_str(P),
                    Low = string:lowercase(Raw),
                    case al_truthy(xae_sym_bang_p(P)) of
                        true -> Base = case (al_len(Low) > 1) of
                            true -> al_sub(Low, 1, al_len(Low));
                            false -> ""
                        end,
                        case ((al_len(Base) =:= 0) orelse
                            (Base =:= "pure") orelse
                            (Base =:= "unique") orelse
                            al_truthy(xae_cap_name_valid_p(Base)) orelse
                            al_truthy(xae_type_fbip_base_p(Base)) orelse
                            (string_find(Raw, "/", 0) >= 0)) of
                            true -> xae_raise(("Trait error: invalid effect parameter " ++ Low ++ " in the header of trait " ++ Tname));
                            false -> case maps:is_key(Low, Seen) of
                                true -> xae_raise(("Trait error: trait " ++ Tname ++ " declares effect parameter " ++ Low ++ " twice"));
                                false -> xae_t18b_parse_trait_params(al_cdr(Ps), Tname, al_put(Seen, Low, true), Tpacc, al_cons(Low, Epacc))
                            end
                        end;
                        false -> case al_truthy(xae_t15_kw_sym_p(Low)) of
                            true -> xae_raise(("Type error: keyword " ++ Low ++ " is not a type parameter"));
                            false -> case (al_truthy(xae_known_type_sym_p(P)) orelse (string_find(Raw, "/", 0) >= 0)) of
                                true -> xae_raise(("Trait error: invalid type parameter " ++ Low ++ " in trait " ++ Tname));
                                false -> case maps:is_key(Low, Seen) of
                                    true -> xae_raise(("Trait error: trait " ++ Tname ++ " declares type parameter " ++ Low ++ " twice"));
                                    false -> xae_t18b_parse_trait_params(al_cdr(Ps), Tname, al_put(Seen, Low, true), al_cons(Low, Tpacc), Epacc)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Parses a Wave-T18B trait header `(Name tp ... ep ...)` into `(values tname tps eps)`.
% local
xae_t18b_parse_trait_hdr(Hdr, Smap) ->
    case ((not (is_list(Hdr) andalso Hdr =/= [])) orelse
        (not al_truthy(xae_case_proper_p(Hdr))) orelse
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
                        false -> {values, Tps, Eps} = xae_t18b_parse_trait_params(al_cdr(Hdr), Low, #{}, nil, nil),
                        {values, Low, Tps, Eps}
                    end
                end
            end
    end.

%% Validates an effect argument expression against capabilities, `!pure`, and declared `effset`.
% local
% -spec xae_t18b_chk_eff_arg(any(), any(), string()) -> boolean().
xae_t18b_chk_eff_arg(E, Effset, Ctx) ->
    case (E =:= nil orelse E =:= []) of
        true -> true;
        false -> case is_atom(E) of
            true -> case (not al_truthy(xae_t18b_eff_atom_p(E))) of
                true -> xae_raise(("Type error: invalid effect argument " ++ xae_format_sexp(E) ++ " in " ++ Ctx));
                false ->
                    Low = string:lowercase(al_str(E)),
                    Base = al_sub(Low, 1, al_len(Low)),
                    case ((Base =:= "pure") orelse al_truthy(xae_cap_name_valid_p(Base)) orelse maps:is_key(Low, Effset)) of
                        true -> true;
                        false -> xae_raise(("Type error: unknown effect " ++ Low))
                    end
            end;
            false -> case ((is_list(E) andalso E =/= []) andalso al_truthy(xae_case_proper_p(E))) of
                true -> xae_t18b_chk_eff_arg_list(E, Effset, Ctx);
                false -> xae_raise(("Type error: invalid effect argument " ++ xae_format_sexp(E) ++ " in " ++ Ctx))
            end
        end
    end.

%% Validates each effect argument in a list against `effset`.
% local
% -spec xae_t18b_chk_eff_arg_list(any(), any(), string()) -> boolean().
xae_t18b_chk_eff_arg_list(Es, Effset, Ctx) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> true;
        false ->
            xae_t18b_chk_eff_arg(al_car(Es), Effset, Ctx),
            xae_t18b_chk_eff_arg_list(al_cdr(Es), Effset, Ctx)
    end.

%% Parses `:super` entries that may carry trailing effect arguments into `(values sups smaps seffs)`.
% local
% -spec xae_t18b_parse_supers(any(), string(), any(), any(), any(), any(), any(), any(), any()) -> any().
xae_t18b_parse_supers(Es, Tname, Tps, Effset, Smap, Seen, Nacc, Macc, Eacc) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> {values, lists:reverse(Nacc), lists:reverse(Macc), lists:reverse(Eacc)};
        false ->
            E = al_car(Es),
            case (not ((is_list(E) andalso E =/= []) andalso
                al_truthy(xae_case_proper_p(E)) andalso
                is_atom(al_car(E)) andalso
                (not al_null(al_car(E))) andalso
                al_pairp(al_cdr(E)))) of
                true -> xae_raise(("Trait error: malformed supertrait " ++ xae_format_sexp(E) ++ " in trait " ++ Tname));
                false ->
                    Sn = string:lowercase(al_str(al_car(E))),
                    Strec = xae_lookup_trait(Sn, Smap),
                    case (Sn =:= Tname) of
                        true -> xae_raise(("Trait error: supertrait cycle: " ++ Tname ++ " -> " ++ Tname));
                        false -> case (Strec =:= nil orelse Strec =:= []) of
                            true -> xae_raise(("Trait error: unknown supertrait " ++ Sn ++ " of trait " ++ Tname));
                            false -> {values, Targs, Eargs, Bad} = xae_t18b_split_eff_args(al_cdr(E)),
                            WantT = xae_proper_list_len_loop(xae_t15_trec_tps(Strec), 0),
                            GotT = xae_proper_list_len_loop(Targs, 0),
                            WantE = xae_proper_list_len_loop(xae_t18b_trait_eps(Sn, Smap), 0),
                            GotE = xae_proper_list_len_loop(Eargs, 0),
                            case al_truthy(Bad) of
                                true -> xae_raise(("Trait error: malformed supertrait " ++ xae_format_sexp(E) ++ " in trait " ++ Tname));
                                false -> case (not (WantT =:= GotT)) of
                                    true -> xae_raise(("Type error: trait " ++ Sn ++ " expects " ++ al_str(WantT) ++ " type arguments, got " ++ al_str(GotT)));
                                    false -> case (GotE > WantE) of
                                        true -> xae_raise(("Trait error: supertrait " ++ Sn ++ " of trait " ++ Tname ++ " expects at most " ++ al_str(WantE) ++ " effect arguments, got " ++ al_str(GotE)));
                                        false -> _Ec = xae_t18b_chk_eff_arg_list(Eargs, Effset, ("supertrait " ++ Sn)),
                                        Idxs = xae_t15_super_arg_idxs(Targs, Tps, Sn, Tname, nil),
                                        Skey = (Sn ++ ":" ++ xae_format_sexp(Idxs)),
                                        Padded = xae_t18b_pad_effs(Eargs, WantE),
                                        case maps:is_key(Skey, Seen) of
                                            true -> xae_raise(("Trait error: duplicate supertrait " ++ Sn ++ " in trait " ++ Tname));
                                            false ->
                                                xae_t18b_parse_supers(
                                                    al_cdr(Es),
                                                    Tname,
                                                    Tps,
                                                    Effset,
                                                    Smap,
                                                    al_put(Seen, Skey, true),
                                                    case al_truthy(xae_eff_member_p(Sn, Nacc)) of
                                                        true -> Nacc;
                                                        false -> al_cons(Sn, Nacc)
                                                    end,
                                                    al_cons(al_cons(Sn, Idxs), Macc),
                                                    al_cons(al_cons(Sn, Padded), Eacc)
                                                )
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Validates every `(name type)` entry of a trait method signature under both `tpset` and `effset`.
% local
% -spec xae_t18b_chk_method_params(any(), string(), string(), any(), any(), any()) -> boolean().
xae_t18b_chk_method_params(Ps, Mlow, Tname, Smap, Tpset, Effset) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> xae_raise(("Trait error: malformed parameter list of method " ++ Mlow ++ " in trait " ++ Tname));
            false -> P = al_car(Ps),
            case ((not (is_list(P) andalso P =/= [])) orelse
                (not (xae_proper_list_len_loop(P, 0) =:= 2)) orelse
                (not is_atom(al_car(P))) orelse
                al_null(al_car(P))) of
                true -> xae_raise(("Trait error: method " ++ Mlow ++ " of trait " ++ Tname ++ " requires typed parameters ((x a) ...)"));
                false ->
                    xae_validate_and_expand_ret_type(al_car(al_cdr(P)), Smap, Tpset, Effset),
                    xae_t18b_chk_method_params(al_cdr(Ps), Mlow, Tname, Smap, Tpset, Effset)
            end
        end
    end.

%% Parses one method signature or default method of an effect-parameterized trait.
% local
% -spec xae_t18b_parse_trait_method(any(), string(), any(), any(), any(), any(), any(), any()) -> any().
xae_t18b_parse_trait_method(Item, Tname, Tps, Tpset, Effset, Amap, Seen, Smap) ->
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
                                _Ef = xae_t18b_chk_method_eff(Eff, Effset, Mlow, Tname),
                                Params = xae_t15_expand_params_assoc(Params0, Amap, Tps, nil),
                                Ret = xae_t15_expand_bare_assoc(Ret0, Amap, Tps),
                                _Uq = xae_trait_chk_unique(Params, Ret, Mlow, Tname),
                                _Pc = xae_t18b_chk_method_params(Params, Mlow, Tname, Smap, Tpset, Effset),
                                _Rc = xae_validate_and_expand_ret_type(
                                    al_car(xae_split_ret_refinement(Ret, Smap, Tpset)),
                                    Smap,
                                    Tpset,
                                    Effset
                                ),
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
                                            true -> xae_raise(("Trait error: default method " ++ Mlow ++ " of trait " ++ Tname ++ " has no body"));
                                            false ->
                                                _Bv = xae_validate_exprs_types(Body, Smap, Tpset, Effset),
                                                al_vec([
                                                    Mlow,
                                                    Params,
                                                    Ret,
                                                    Eff,
                                                    Self,
                                                    Ar,
                                                    Ctrs,
                                                    al_vec([
                                                        case al_truthy(HasEff) of
                                                            true -> [Eff];
                                                            false -> nil
                                                        end,
                                                        Body
                                                    ])
                                                ])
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

%% Parses all methods of an effect-parameterized trait in declaration order.
% local
% -spec xae_t18b_parse_trait_methods(any(), string(), any(), any(), any(), any(), any(), any(), any()) -> any().
xae_t18b_parse_trait_methods(Ms, Tname, Tps, Tpset, Effset, Amap, Seen, Smap, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Rec = xae_t18b_parse_trait_method(al_car(Ms), Tname, Tps, Tpset, Effset, Amap, Seen, Smap),
            xae_t18b_parse_trait_methods(
                al_cdr(Ms),
                Tname,
                Tps,
                Tpset,
                Effset,
                Amap,
                al_put(Seen, al_at(Rec, 0), true),
                Smap,
                al_cons(Rec, Acc)
            )
    end.

%% True when any method in `ms` mentions effect parameter `ep` in its params, return type, or effect clause.
% local
% -spec xae_t18b_ms_use_ep_p(any(), string()) -> boolean().
xae_t18b_ms_use_ep_p(Ms, Ep) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> nil;
        false -> case al_truthy(begin
            M = al_car(Ms),
            case xae_t12_mentions_p(al_at(M, 3), Ep) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xae_t12_mentions_p(al_at(M, 2), Ep) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xae_t12_mentions_p(al_at(M, 1), Ep)
                    end
            end
        end) of
            true -> true;
            false -> xae_t18b_ms_use_ep_p(al_cdr(Ms), Ep)
        end
    end.

%% True when any supertrait effect argument list in `seffs` mentions effect parameter `ep`.
% local
% -spec xae_t18b_seffs_use_ep_p(any(), string()) -> boolean().
xae_t18b_seffs_use_ep_p(Seffs, Ep) ->
    case (not (is_list(Seffs) andalso Seffs =/= [])) of
        true -> nil;
        false -> case al_truthy(xae_t12_mentions_p(al_cdr(al_car(Seffs)), Ep)) of
            true -> true;
            false -> xae_t18b_seffs_use_ep_p(al_cdr(Seffs), Ep)
        end
    end.

%% Rejects any declared trait effect parameter not mentioned by any method or supertrait effect argument.
% local
% -spec xae_t18b_chk_eparams_used(any(), any(), any(), string()) -> boolean().
xae_t18b_chk_eparams_used(Eps, Ms, Seffs, Tname) ->
    case (not (is_list(Eps) andalso Eps =/= [])) of
        true -> true;
        false -> case (al_truthy(xae_t18b_ms_use_ep_p(Ms, al_car(Eps))) orelse
            al_truthy(xae_t18b_seffs_use_ep_p(Seffs, al_car(Eps)))) of
            true -> xae_t18b_chk_eparams_used(al_cdr(Eps), Ms, Seffs, Tname);
            false -> xae_raise(("Trait error: effect parameter " ++ al_car(Eps) ++ " of trait " ++ Tname ++ " is not used by any method"))
        end
    end.

%% Polarity walk for trait effect-parameter variance, supporting `fn`, `dyn`, `record`, containers, and user types.
% local
% -spec xae_t18b_evar_walk(any(), integer(), any(), any(), any()) -> any().
xae_t18b_evar_walk(Ty, Pol, Effps, Smap, Acc) ->
    case al_truthy(xae_sym_bang_p(Ty)) of
        true -> xae_evar_mark(Ty, Pol, Effps, Acc);
        false -> case (not (is_list(Ty) andalso Ty =/= [])) of
            true -> Acc;
            false -> case (not al_truthy(xae_case_proper_p(Ty))) of
                true -> Acc;
                false -> case al_truthy(xae_t18b_eff_arg_p(Ty)) of
                    true -> xae_t18b_evar_walk_list(Ty, Pol, Effps, Smap, Acc);
                    false -> case (not (is_atom(al_car(Ty)) andalso (not al_null(al_car(Ty))))) of
                        true -> xae_t18b_evar_walk_list(Ty, 3, Effps, Smap, Acc);
                        false -> H = xae_unbang_type_str(al_car(Ty)),
                        As = al_cdr(Ty),
                        case ((H =:= "fn") orelse (H =:= "function")) of
                            true -> A1 = xae_t18b_evar_walk_list(
                                case ((is_list(As) andalso As =/= []) andalso al_pairp(al_car(As))) of
                                    true -> al_car(As);
                                    false -> nil
                                end,
                                xae_evar_flip(Pol),
                                Effps,
                                Smap,
                                Acc
                            ),
                            A2 = case ((is_list(As) andalso As =/= []) andalso al_pairp(al_cdr(As))) of
                                true -> xae_t18b_evar_walk(al_car(al_cdr(As)), Pol, Effps, Smap, A1);
                                false -> A1
                            end,
                            case ((is_list(As) andalso As =/= []) andalso
                                al_pairp(al_cdr(As)) andalso
                                al_pairp(al_cdr(al_cdr(As)))) of
                                true -> xae_t18b_evar_walk(al_nth(2, As), Pol, Effps, Smap, A2);
                                false -> A2
                            end;
                            false -> case (H =:= "dyn") of
                                true -> xae_t18b_evar_walk_dyn(As, Pol, Effps, Smap, Acc);
                                false -> case (H =:= "record") of
                                    true -> xae_t18b_evar_walk_rec(As, Pol, Effps, Smap, Acc);
                                    false -> case ((H =:= "vec") orelse (H =:= "map")) of
                                        true -> xae_t18b_evar_walk_list(As, 3, Effps, Smap, Acc);
                                        false -> case al_truthy(xae_builtin_type_ctor_p(H)) of
                                            true -> xae_t18b_evar_walk_list(As, Pol, Effps, Smap, Acc);
                                            false -> xae_t18b_evar_walk_uargs(As, maps:get(xae_evar_key(H), Smap, nil), Pol, Effps, Smap, Acc)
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

%% Walks a list of type expressions at one polarity.
% local
% -spec xae_t18b_evar_walk_list(any(), integer(), any(), any(), any()) -> any().
xae_t18b_evar_walk_list(Ts, Pol, Effps, Smap, Acc) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> Acc;
        false ->
            xae_t18b_evar_walk_list(
                al_cdr(Ts),
                Pol,
                Effps,
                Smap,
                xae_t18b_evar_walk(al_car(Ts), Pol, Effps, Smap, Acc)
            )
    end.

%% Walks user-type arguments using recorded variance list `vl`.
% local
% -spec xae_t18b_evar_walk_uargs(any(), any(), integer(), any(), any(), any()) -> any().
xae_t18b_evar_walk_uargs(As, Vl, Pol, Effps, Smap, Acc) ->
    case (not (is_list(As) andalso As =/= [])) of
        true -> Acc;
        false ->
            P = case (al_truthy(xae_t18b_eff_arg_p(al_car(As))) andalso
                (is_list(Vl) andalso Vl =/= []) andalso
                (al_car(Vl) =:= co)) of
                true -> Pol;
                false -> 3
            end,
            xae_t18b_evar_walk_uargs(
                al_cdr(As),
                case (is_list(Vl) andalso Vl =/= []) of
                    true -> al_cdr(Vl);
                    false -> nil
                end,
                Pol,
                Effps,
                Smap,
                xae_t18b_evar_walk(al_car(As), P, Effps, Smap, Acc)
            )
    end.

%% Walks `(record (:k T) ...)` field types at polarity `pol`.
% local
% -spec xae_t18b_evar_walk_rec(any(), integer(), any(), any(), any()) -> any().
xae_t18b_evar_walk_rec(As, Pol, Effps, Smap, Acc) ->
    case (not (is_list(As) andalso As =/= [])) of
        true -> Acc;
        false ->
            F = al_car(As),
            Ft = case ((is_list(F) andalso F =/= []) andalso (xae_proper_list_len_loop(F, 0) =:= 2)) of
                true -> al_car(al_cdr(F));
                false -> case ((is_list(F) andalso F =/= []) andalso (xae_proper_list_len_loop(F, 0) =:= 3)) of
                    true -> al_nth(2, F);
                    false -> nil
                end
            end,
            xae_t18b_evar_walk_rec(
                al_cdr(As),
                Pol,
                Effps,
                Smap,
                case (Ft =:= nil orelse Ft =:= []) of
                    true -> Acc;
                    false -> xae_t18b_evar_walk(Ft, Pol, Effps, Smap, Acc)
                end
            )
    end.

%% Walks `(dyn (Tr E ... (= (A) T) ...))` using `Tr`'s own effect variances and invariant associated types.
% local
% -spec xae_t18b_evar_walk_dyn(any(), integer(), any(), any(), any()) -> any().
xae_t18b_evar_walk_dyn(As, Pol, Effps, Smap, Acc) ->
    case (not (is_list(As) andalso As =/= [])) of
        true -> Acc;
        false ->
            Sp = xae_t18b_try_parse_dyn_spec(al_car(As)),
            case (Sp =:= nil orelse Sp =:= []) of
                true -> Acc;
                false ->
                    Vars = xae_t18b_trait_vars(al_at(Sp, 0), Smap),
                    A1 = xae_t18b_evar_walk_seff_args(al_at(Sp, 1), Vars, Pol, Effps, Smap, Acc),
                    xae_t18b_evar_walk_assoc_binds(al_at(Sp, 2), Effps, Smap, A1)
            end
    end.

%% Walks effect arguments against a trait's variance list (`'co`, `'contra`, `'inv`).
% local
% -spec xae_t18b_evar_walk_seff_args(any(), any(), integer(), any(), any(), any()) -> any().
xae_t18b_evar_walk_seff_args(Es, Vars, Pol, Effps, Smap, Acc) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> Acc;
        false ->
            V = case (is_list(Vars) andalso Vars =/= []) of
                true -> al_car(Vars);
                false -> inv
            end,
            P = case (V =:= co) of
                true -> Pol;
                false -> case (V =:= contra) of
                    true -> xae_evar_flip(Pol);
                    false -> 3
                end
            end,
            xae_t18b_evar_walk_seff_args(
                al_cdr(Es),
                case (is_list(Vars) andalso Vars =/= []) of
                    true -> al_cdr(Vars);
                    false -> nil
                end,
                Pol,
                Effps,
                Smap,
                xae_t18b_evar_walk(al_car(Es), P, Effps, Smap, Acc)
            )
    end.

%% Walks bound associated types in a `dyn` spec at invariant polarity `3`.
% local
xae_t18b_evar_walk_assoc_binds(Abinds, Effps, Smap, Acc) ->
    case (not (is_list(Abinds) andalso Abinds =/= [])) of
        true -> Acc;
        false ->
            xae_t18b_evar_walk_assoc_binds(
                al_cdr(Abinds),
                Effps,
                Smap,
                xae_t18b_evar_walk(al_cdr(al_car(Abinds)), 3, Effps, Smap, Acc)
            )
    end.

%% Walks all methods of a trait to accumulate per-effect-parameter polarities.
% local
xae_t18b_evar_walk_methods(Ms, Effps, Tpset, Smap, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> Acc;
        false ->
            M = al_car(Ms),
            Ptys = xae_evar_expand(xae_t15_param_tys(al_at(M, 1), nil), Smap, Tpset, nil),
            Rty = xae_expand_type(al_at(M, 2), Smap, Tpset, #{}, #{}),
            _Th1 = Acc,
            _Th2 = xae_t18b_evar_walk_list(Ptys, 2, Effps, Smap, _Th1),
            _Th3 = xae_t18b_evar_walk(Rty, 1, Effps, Smap, _Th2),
            _Th4 = xae_t18b_evar_walk(al_at(M, 3), 1, Effps, Smap, _Th3),
            xae_t18b_evar_walk_methods(al_cdr(Ms), Effps, Tpset, Smap, _Th4)
    end.

%% Propagates supertrait effect variances onto a subtrait's effect parameters.
% local
xae_t18b_evar_walk_supers(Seffs, Effps, Smap, Acc) ->
    case (not (is_list(Seffs) andalso Seffs =/= [])) of
        true -> Acc;
        false ->
            Se = al_car(Seffs),
            Svars = xae_t18b_trait_vars(al_car(Se), Smap),
            xae_t18b_evar_walk_supers(
                al_cdr(Seffs),
                Effps,
                Smap,
                xae_t18b_evar_walk_seff_args(al_cdr(Se), Svars, 1, Effps, Smap, Acc)
            )
    end.

%% Converts recorded polarities (1 -> `'co`, 2 -> `'contra`, 3 -> `'inv`) into a variance list matching `eps`.
% local
xae_t18b_pols_to_vars(Eps, Pols, Acc) ->
    case (not (is_list(Eps) andalso Eps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_map_get_or(Pols, al_car(Eps), 0),
            xae_t18b_pols_to_vars(
                al_cdr(Eps),
                Pols,
                al_cons(case (P =:= 2) of
                    true -> contra;
                    false -> case (P =:= 3) of
                        true -> inv;
                        false -> co
                    end
                end, Acc)
            )
    end.

%% Computes the variance list (`'co`, `'contra`, `'inv`) for each effect parameter of a trait.
% local
xae_t18b_compute_trait_vars(Eps, Ms, Seffs, Tpset, Smap) ->
    Effps = xae_tparam_set(Eps, #{}),
    P1 = xae_t18b_evar_walk_methods(Ms, Effps, Tpset, Smap, #{}),
    P2 = xae_t18b_evar_walk_supers(Seffs, Effps, Smap, P1),
    xae_t18b_pols_to_vars(Eps, P2, nil).

%% Evaluates an effect-parameterized `(trait (Name tp ... !e ...) [:super ...] ...)` declaration.
xae_t18b_eval_trait(Args, Genv) ->
    Smap = xae_genv_structs(Genv),
    {values, Tname, Tps, Eps} = xae_t18b_parse_trait_hdr(al_car(Args), Smap),
    Tpset = xae_tparam_set(Tps, #{}),
    Effset = xae_tparam_set(Eps, #{}),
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
    {values, Sups, Smaps, Seffs} = xae_t18b_parse_supers(SupEs, Tname, Tps, Effset, Smap, #{}, nil, nil, nil),
    {values, Aes, Mitems} = xae_t15_split_trait_items(RawItems, nil, nil),
    case ((Mitems =:= nil orelse Mitems =:= []) andalso
        (Sups =:= nil orelse Sups =:= []) andalso
        (Aes =:= nil orelse Aes =:= [])) of
        true -> xae_raise(("Trait error: trait " ++ Tname ++ " declares no methods"));
        false ->
            Assocs = xae_t15_parse_assocs(Aes, Tname, Tps, Tpset, Smap, #{}, nil),
            Smap1 = xae_t15_reg_assocs(Assocs, Tname, xae_proper_list_len_loop(Tps, 0), Smap),
            Amap = xae_t15_assoc_map(Assocs, #{}),
            Ms = xae_t18b_parse_trait_methods(Mitems, Tname, Tps, Tpset, Effset, Amap, #{}, Smap1, nil),
            _Eu = xae_t18b_chk_eparams_used(Eps, Ms, Seffs, Tname),
            _Mm = xae_trait_chk_method_mods(Ms, Tname),
            _Fr = xae_trait_chk_free(Ms, Tname, Genv),
            Vars = xae_t18b_compute_trait_vars(Eps, Ms, Seffs, Tpset, Smap1),
            Trec = al_vec([Tname, al_car(Tps), Ms, Sups, Tps, Assocs, Smaps]),
            Smap2 = al_put(al_put(al_put(Smap1, '__xat_any_trait', true), xae_trait_key(Tname), Trec), al_sym(("__trait_eff:" ++ Tname)), al_vec([Eps, Vars, Seffs])),
            G1 = xae_genv_with_structs(Genv, Smap2),
            G2 = xae_trait_register_methods(Ms, Tname, G1),
            _Dc = case al_null(al_cdr(Tps)) of
                true -> xae_trait_chk_defaults(Ms, Tname, al_car(Tps), Sups, xae_genv_structs(G2));
                false -> true
            end,
            {values, al_sym(Tname), G2}
    end.

%% Rejects shorthand `(a Tr ...)` constraints on an effect-parameterized trait in a `def` or `impl` header.
% -spec xae_t18b_chk_hdr_shorthand(any(), string(), any()) -> boolean().
xae_t18b_chk_hdr_shorthand(Hdr, Ctx, Smap) ->
    case (not (is_list(Hdr) andalso Hdr =/= [])) of
        true -> true;
        false ->
            Ps = case (is_atom(al_car(Hdr)) andalso (not al_null(al_car(Hdr)))) of
                true -> al_cdr(Hdr);
                false -> Hdr
            end,
            xae_t18b_chk_shorthand_list(Ps, Ctx, Smap)
    end.

%% Walks raw header items before `:where`, rejecting `(a Tr)` when `Tr` declares effect parameters.
% local
% -spec xae_t18b_chk_shorthand_list(any(), string(), any()) -> boolean().
xae_t18b_chk_shorthand_list(Ps, Ctx, Smap) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> true;
        false ->
            P = al_car(Ps),
            case (is_atom(P) andalso
                (not (P =:= nil orelse P =:= [])) andalso
                (string:lowercase(al_str(P)) =:= ":where")) of
                true -> true;
                false -> case ((is_list(P) andalso P =/= []) andalso
                    is_atom(al_car(P)) andalso
                    (not al_null(al_car(P))) andalso
                    al_pairp(al_cdr(P))) of
                    true -> xae_t18b_chk_shorthand_traits(al_cdr(P), string:lowercase(al_str(al_car(P))), Ctx, Smap),
                    xae_t18b_chk_shorthand_list(al_cdr(Ps), Ctx, Smap);
                    false -> xae_t18b_chk_shorthand_list(al_cdr(Ps), Ctx, Smap)
                end
            end
    end.

%% Rejects any trait in `trs` that declares effect parameters with the Section 3.2 rule 10 diagnostic.
% local
% -spec xae_t18b_chk_shorthand_traits(any(), string(), string(), any()) -> boolean().
xae_t18b_chk_shorthand_traits(Trs, Tp, Ctx, Smap) ->
    case (not (is_list(Trs) andalso Trs =/= [])) of
        true -> true;
        false ->
            Tr = al_car(Trs),
            case (is_atom(Tr) andalso
                (not (Tr =:= nil orelse Tr =:= [])) andalso
                al_pairp(xae_t18b_trait_eps(string:lowercase(al_str(Tr)), Smap))) of
                true ->
                    Tn = string:lowercase(al_str(Tr)),
                    xae_raise(("Type error: constraint (" ++ Tp ++ " " ++ Tn ++ ") in " ++ Ctx ++ " must give the effect arguments of trait " ++ Tn ++ "; write :where (" ++ Tn ++ " " ++ Tp ++ " !e)"));
                false -> xae_t18b_chk_shorthand_traits(al_cdr(Trs), Tp, Ctx, Smap)
            end
    end.

%% Validates `:where` constraints of a `def` or parameterized `impl` header, accepting trailing effect arguments.
% -spec xae_t18b_validate_where_cons(any(), string(), any(), any(), any()) -> boolean().
xae_t18b_validate_where_cons(Wcons, Ctx, Tpset, Effset, Smap) ->
    case (not (is_list(Wcons) andalso Wcons =/= [])) of
        true -> true;
        false ->
            C = al_car(Wcons),
            case (al_at(C, 0) =:= trait) of
                true ->
                    Tr = al_at(C, 1),
                    Trec = xae_lookup_trait(Tr, Smap),
                    case (Trec =:= nil orelse Trec =:= []) of
                        true -> xae_raise(("Type error: unknown trait " ++ Tr ++ " in :where of " ++ Ctx));
                        false ->
                            {values, Targs, Eargs, Bad} = xae_t18b_split_eff_args(al_at(C, 2)),
                            WantT = xae_proper_list_len_loop(xae_t15_trec_tps(Trec), 0),
                            GotT = xae_proper_list_len_loop(Targs, 0),
                            WantE = xae_proper_list_len_loop(xae_t18b_trait_eps(Tr, Smap), 0),
                            GotE = xae_proper_list_len_loop(Eargs, 0),
                            case al_truthy(Bad) of
                                true -> xae_raise(("Type error: malformed :where constraint for trait " ++ Tr ++ " in " ++ Ctx));
                                false -> case (not (GotT =:= WantT)) of
                                    true -> xae_raise(("Type error: trait " ++ Tr ++ " expects " ++ al_str(WantT) ++ " type arguments, got " ++ al_str(GotT)));
                                    false -> case (GotE > WantE) of
                                        true -> xae_raise(("Type error: trait " ++ Tr ++ " expects at most " ++ al_str(WantE) ++ " effect arguments, got " ++ al_str(GotE)));
                                        false -> xae_t18b_chk_eff_arg_list(Eargs, Effset, Ctx),
                                        xae_t18b_validate_where_cons(al_cdr(Wcons), Ctx, Tpset, Effset, Smap)
                                    end
                                end
                            end
                    end;
                false ->
                    Anm = al_at(C, 1),
                    Arec = xae_t15_lookup_assoc(Anm, Smap),
                    case (Arec =:= nil orelse Arec =:= []) of
                        true -> xae_raise(("Type error: unknown associated type " ++ Anm ++ " in :where of " ++ Ctx));
                        false -> xae_t18b_validate_where_cons(al_cdr(Wcons), Ctx, Tpset, Effset, Smap)
                    end
            end
    end.

%% True when an `(impl ...)` form involves Wave-T18B effect traits, impl effect args, impl effect params, or `:where`.
% -spec xae_t18b_impl_needs_p(any(), any()) -> boolean().
xae_t18b_impl_needs_p(Args, Smap) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso al_truthy(xae_case_proper_p(Args)))) of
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
            Tname = case ((is_list(Hdr) andalso Hdr =/= []) andalso
                is_atom(al_car(Hdr)) andalso
                (not al_null(al_car(Hdr)))) of
                true -> string:lowercase(al_str(al_car(Hdr)));
                false -> ""
            end,
            case ((not (Tname =:= "")) andalso (not al_null(xae_t18b_trait_eff_rec(Tname, Smap)))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case (is_list(Hdr) andalso Hdr =/= []) of
                        true ->
                            xae_t18b_list_has_eff_arg_p(al_cdr(Hdr));
                        false -> nil
                    end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case al_truthy(Isp) of
                                true ->
                                    case al_pairp(al_car(Args)) of
                                        true ->
                                            xae_t18b_par_hdr_has_t18b_p(al_car(Args));
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end
            end
    end.

%% True when `xs` contains any effect argument shape.
% local
% -spec xae_t18b_list_has_eff_arg_p(any()) -> boolean().
xae_t18b_list_has_eff_arg_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xae_t18b_eff_arg_p(al_car(Xs))) of
            true -> true;
            false -> xae_t18b_list_has_eff_arg_p(al_cdr(Xs))
        end
    end.

%% True when a parameterized impl parameter list declares an `!e` effect parameter or a `:where` tail.
% local
% -spec xae_t18b_par_hdr_has_t18b_p(any()) -> boolean().
xae_t18b_par_hdr_has_t18b_p(Ps) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case al_truthy(xae_sym_bang_p(al_car(Ps))) of
            true -> true;
            false -> case (is_atom(al_car(Ps)) andalso
                (not al_null(al_car(Ps))) andalso
                (string:lowercase(al_str(al_car(Ps))) =:= ":where")) of
                true -> true;
                false -> xae_t18b_par_hdr_has_t18b_p(al_cdr(Ps))
            end
        end
    end.

%% Builds an effect substitution map `ep_i -> norm(earg_i)`.
% local
xae_t18b_build_esub(Eps, Eargs, Acc) ->
    case ((not (is_list(Eps) andalso Eps =/= [])) orelse (not (is_list(Eargs) andalso Eargs =/= []))) of
        true -> Acc;
        false ->
            xae_t18b_build_esub(
                al_cdr(Eps),
                al_cdr(Eargs),
                al_put(Acc, al_car(Eps), xae_t18b_norm_eff(al_car(Eargs), #{}))
            )
    end.

%% Normalizes every effect argument in `eargs` into a list of sorted capability-name lists.
% local
xae_t18b_norm_eff_list(Eargs, Acc) ->
    case (not (is_list(Eargs) andalso Eargs =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_t18b_norm_eff_list(al_cdr(Eargs), al_cons(xae_t18b_norm_eff(al_car(Eargs), #{}), Acc))
    end.

%% Substitutes effect variables in `esub` inside `fn`, `dyn`, and user-type effect slots of surface type `texpr`.
% local
xae_t18b_subst_eff_type(Texpr, Esub) ->
    case (al_len(Esub) =:= 0) of
        true -> Texpr;
        false -> case al_truthy(xae_sym_bang_p(Texpr)) of
            true -> Low = string:lowercase(al_str(Texpr)),
            case maps:is_key(Low, Esub) of
                true -> xae_t18b_nf_to_sexp(maps:get(Low, Esub, nil));
                false -> Texpr
            end;
            false -> case (not (is_list(Texpr) andalso Texpr =/= [])) of
                true -> Texpr;
                false -> case (not al_truthy(xae_case_proper_p(Texpr))) of
                    true -> Texpr;
                    false -> case al_truthy(xae_t18b_eff_arg_p(Texpr)) of
                        true -> xae_t18b_nf_to_sexp(xae_t18b_norm_eff(Texpr, Esub));
                        false -> case (is_atom(al_car(Texpr)) andalso (not al_null(al_car(Texpr)))) of
                            true -> Hs = string:lowercase(al_str(al_car(Texpr))),
                            As = al_cdr(Texpr),
                            case (((Hs =:= "fn") orelse (Hs =:= "function")) andalso
                                (is_list(As) andalso As =/= []) andalso
                                al_pairp(al_cdr(As))) of
                                true -> Nps = xae_t18b_subst_eff_type_list(al_car(As), Esub, nil),
                                Nr = xae_t18b_subst_eff_type(al_car(al_cdr(As)), Esub),
                                case al_pairp(al_cdr(al_cdr(As))) of
                                    true ->
                                        Nf = xae_t18b_norm_eff(al_nth(2, As), Esub),
                                        case (Nf =:= nil orelse Nf =:= []) of
                                            true -> [al_car(Texpr), Nps, Nr];
                                            false -> [al_car(Texpr), Nps, Nr, xae_t18b_nf_to_sexp(Nf)]
                                        end;
                                    false -> [al_car(Texpr), Nps, Nr]
                                end;
                                false -> case (Hs =:= "dyn") of
                                    true -> al_cons(al_car(Texpr), xae_t18b_subst_eff_type_list(As, Esub, nil));
                                    false -> al_cons(al_car(Texpr), xae_t18b_subst_eff_type_list(As, Esub, nil))
                                end
                            end;
                            false -> xae_t18b_subst_eff_type_list(Texpr, Esub, nil)
                        end
                    end
                end
            end
        end
    end.

%% Maps `xae-t18b-subst-eff-type` across a list.
% local
xae_t18b_subst_eff_type_list(Xs, Esub, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_t18b_subst_eff_type_list(
                al_cdr(Xs),
                Esub,
                al_cons(xae_t18b_subst_eff_type(al_car(Xs), Esub), Acc)
            )
    end.

%% Checks that every effect variable in `eps` appears in the effect position of at least one `:where` trait constraint.
% local
% -spec xae_t18b_chk_impl_det(any(), any(), string()) -> boolean().
xae_t18b_chk_impl_det(Eps, Wcons, Tname) ->
    case (not (is_list(Eps) andalso Eps =/= [])) of
        true -> true;
        false -> case al_truthy(xae_t18b_wcons_det_ep_p(Wcons, al_car(Eps))) of
            true -> xae_t18b_chk_impl_det(al_cdr(Eps), Wcons, Tname);
            false -> xae_raise(("Impl error: effect parameter " ++ al_car(Eps) ++ " of impl of trait " ++ Tname ++ " is not determined by a :where constraint"))
        end
    end.

%% True when `ep` occurs in the trailing effect arguments of some `:where` trait constraint in `wcons`.
% local
% -spec xae_t18b_wcons_det_ep_p(any(), string()) -> boolean().
xae_t18b_wcons_det_ep_p(Wcons, Ep) ->
    case (not (is_list(Wcons) andalso Wcons =/= [])) of
        true -> nil;
        false ->
            C = al_car(Wcons),
            case (al_at(C, 0) =:= trait) of
                true ->
                    {values, _Ta, Ea, _B} = xae_t18b_split_eff_args(al_at(C, 2)),
                    case al_truthy(xae_t12_mentions_p(Ea, Ep)) of
                        true -> true;
                        false -> xae_t18b_wcons_det_ep_p(al_cdr(Wcons), Ep)
                    end;
                false -> xae_t18b_wcons_det_ep_p(al_cdr(Wcons), Ep)
            end
    end.

%% Compiles and installs each `(def m ...)` of a Wave-T18B impl, enforcing normalized effect agreement under `esub`.
% local
% -spec xae_t18b_install_impl_defs(any(), any(), string(), string(), any(), any(), any(), any(), any(), any()) -> any().
xae_t18b_install_impl_defs(Dfs, Trec, Tname, Key, Tpset, Effset, Esub, Abinds, Genv, Tbl) ->
    case (not (is_list(Dfs) andalso Dfs =/= [])) of
        true -> {values, Tbl, Genv};
        false ->
            D = al_car(Dfs),
            case (not ((is_list(D) andalso D =/= []) andalso
                al_truthy(xae_case_proper_p(D)) andalso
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
                        false -> case maps:is_key(al_sym(al_at(Rec, 0)), Tbl) of
                            true -> xae_raise(("Impl error: duplicate method " ++ al_at(Rec, 0) ++ " in impl of trait " ++ Tname ++ " for " ++ Key));
                            false -> Mnm = al_at(Rec, 0),
                            ParamsRaw = al_nth(2, D),
                            _Ar = xae_impl_chk_arity(ParamsRaw, Rec, Mnm, Tname, Key),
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
                            ImplEff = xae_defun_cap_spec(After1),
                            Rem = xae_split_defun_cap(After1, Effset),
                            ExpNf = xae_t18b_norm_eff(al_at(Rec, 3), Esub),
                            GotNf = xae_t18b_norm_eff(ImplEff, #{}),
                            _Ec = case (ExpNf =:= GotNf) of
                                true -> true;
                                false -> xae_raise(("Impl error: method " ++ Mnm ++ " of trait " ++ Tname ++ " for " ++ Key ++ " declares effects that differ from the trait"))
                            end,
                            Cinfo = xae_split_contracts_loop(Rem, nil, nil, nil),
                            Body = al_at(Cinfo, 3),
                            Smap = xae_genv_structs(Genv),
                            Pinfo = xae_parse_params_with_reqs(ParamsRaw, "impl", Smap, Tpset, Effset),
                            _Rv = case (al_at(Pinfo, 2) >= 0) of
                                true -> xae_raise(("Impl error: method " ++ Mnm ++ " of trait " ++ Tname ++ " cannot take &rest parameters"));
                                false -> true
                            end,
                            _Rtv = case al_truthy(HasRet) of
                                true ->
                                    xae_validate_and_expand_ret_type(
                                        al_car(xae_split_ret_refinement(Rawret, Smap, Tpset)),
                                        Smap,
                                        Tpset,
                                        Effset
                                    );
                                false -> true
                            end,
                            _Bv = xae_validate_exprs_types(Body, Smap, Tpset, Effset),
                            Binds = xae_trait_ctr_binds(al_at(Rec, 1), ParamsRaw, nil),
                            Tctrs = case (al_len(Rec) >= 7) of
                                true -> al_at(Rec, 6);
                                false -> nil
                            end,
                            Treqs = xae_trait_ctr_preds(Tctrs, "requires", Binds, nil),
                            Tens = xae_trait_ctr_preds(Tctrs, "ensures", Binds, nil),
                            Preqs = (al_at(Pinfo, 1) ++ (Treqs ++ al_at(Cinfo, 0))),
                            Pens = (Tens ++ al_at(Cinfo, 1)),
                            Clenv = case ((al_len(Tpset) > 0) orelse (al_len(Effset) > 0)) of
                                true -> [['__xa_tscope' | al_cons(Tpset, Effset)]];
                                false -> nil
                            end,
                            Clo = xae_make_clo_tr(
                                al_at(Pinfo, 0),
                                Body,
                                Clenv,
                                Genv,
                                (Tname ++ ":" ++ Key ++ ":" ++ Mnm),
                                Preqs,
                                Pens,
                                al_at(Cinfo, 2),
                                xae_opt_pts(xae_params_ptypes(ParamsRaw, Tpset, Smap)),
                                case al_truthy(HasRet) of
                                    true -> xae_ret_marker(al_car(xae_split_ret_refinement(Rawret, Smap, Tpset)), Tpset, Smap);
                                    false -> nil
                                end,
                                -1
                            ),
                            Ng = xae_env_define_global(
                                al_sym(xae_xat_impl_name(Tname, Key, Mnm)),
                                Clo,
                                xae_env_define_global(xae_impl_fn_sym(Tname, Key, Mnm), Clo, Genv)
                            ),
                            xae_t18b_install_impl_defs(
                                al_cdr(Dfs),
                                Trec,
                                Tname,
                                Key,
                                Tpset,
                                Effset,
                                Esub,
                                Abinds,
                                Ng,
                                al_put(Tbl, al_sym(Mnm), true)
                            )
                        end
                    end
            end
    end.

%% Installs omitted default methods on a Wave-T18B impl after substituting type targets, assocs, and effects.
% local
% -spec xae_t18b_fill_defaults(any(), string(), string(), any(), any(), any(), any(), any(), any()) -> any().
xae_t18b_fill_defaults(Ms, Tname, Key, Submap, Esub, Tpset, Effset, Genv, Tbl) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> {values, Tbl, Genv};
        false ->
            Rec = al_car(Ms),
            Mnm = al_at(Rec, 0),
            case ((not al_null(maps:get(al_sym(Mnm), Tbl, nil))) orelse
                (al_len(Rec) < 8) orelse
                (not al_vecp(al_at(Rec, 7)))) of
                true -> xae_t18b_fill_defaults(al_cdr(Ms), Tname, Key, Submap, Esub, Tpset, Effset, Genv, Tbl);
                false ->
                    Dvec = al_at(Rec, 7),
                    ParamsRaw = xae_t18b_subst_eff_type(xae_t15_subst_many(al_at(Rec, 1), Submap), Esub),
                    RetRaw = xae_t18b_subst_eff_type(xae_t15_subst_many(al_at(Rec, 2), Submap), Esub),
                    Smap = xae_genv_structs(Genv),
                    Pinfo = xae_parse_params_with_reqs(ParamsRaw, "impl", Smap, Tpset, Effset),
                    Clo = xae_make_clo_tr(
                        al_at(Pinfo, 0),
                        al_at(Dvec, 1),
                        nil,
                        Genv,
                        (Tname ++ ":" ++ Key ++ ":" ++ Mnm),
                        al_at(Pinfo, 1),
                        nil,
                        nil,
                        xae_opt_pts(xae_params_ptypes(ParamsRaw, Tpset, Smap)),
                        xae_ret_marker(RetRaw, Tpset, Smap),
                        -1
                    ),
                    Ng = xae_env_define_global(
                        al_sym(xae_xat_impl_name(Tname, Key, Mnm)),
                        Clo,
                        xae_env_define_global(xae_impl_fn_sym(Tname, Key, Mnm), Clo, Genv)
                    ),
                    xae_t18b_fill_defaults(
                        al_cdr(Ms),
                        Tname,
                        Key,
                        Submap,
                        Esub,
                        Tpset,
                        Effset,
                        Ng,
                        al_put(Tbl, al_sym(Mnm), true)
                    )
            end
    end.

%% Evaluates a Wave-T18B concrete or parameterized `(impl ...)` with effect arguments and/or `:where`.
xae_t18b_eval_impl(Args, Genv) ->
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
        al_truthy(xae_case_proper_p(Hdr)) andalso
        is_atom(al_car(Hdr)) andalso
        (not al_null(al_car(Hdr))))) of
        true -> xae_raise("Impl error: expected (impl (Trait Type ...) ...)");
        false ->
            Tname = string:lowercase(al_str(al_car(Hdr))),
            Trec = xae_lookup_trait(Tname, Smap),
            case (Trec =:= nil orelse Trec =:= []) of
                true -> xae_raise(("Impl error: unknown trait " ++ Tname));
                false ->
                    {values, Targets, Eargs, Bad} = xae_t18b_split_eff_args(al_cdr(Hdr)),
                    Tps = xae_t15_trec_tps(Trec),
                    Eps = xae_t18b_trait_eps(Tname, Smap),
                    WantT = xae_proper_list_len_loop(Tps, 0),
                    GotT = xae_proper_list_len_loop(Targets, 0),
                    WantE = xae_proper_list_len_loop(Eps, 0),
                    GotE = xae_proper_list_len_loop(Eargs, 0),
                    case al_truthy(Bad) of
                        true -> xae_raise(("Impl error: malformed impl header for trait " ++ Tname));
                        false -> case (not (WantT =:= GotT)) of
                            true -> xae_raise(("Type error: trait " ++ Tname ++ " expects " ++ al_str(WantT) ++ " type arguments, got " ++ al_str(GotT)));
                            false -> case (GotE > WantE) of
                                true -> xae_raise(("Impl error: trait " ++ Tname ++ " expects at most " ++ al_str(WantE) ++ " effect arguments, got " ++ al_str(GotE)));
                                false -> case al_truthy(Isp) of
                                    true -> xae_t18b_eval_impl_par(
                                        al_car(Args),
                                        Targets,
                                        xae_t18b_pad_effs(Eargs, WantE),
                                        Items,
                                        Trec,
                                        Tname,
                                        Eps,
                                        Smap,
                                        Genv
                                    );
                                    false -> xae_t18b_eval_impl_conc(
                                        Targets,
                                        xae_t18b_pad_effs(Eargs, WantE),
                                        Items,
                                        Trec,
                                        Tname,
                                        Eps,
                                        Smap,
                                        Genv
                                    )
                                end
                            end
                        end
                    end
            end
    end.

%% Checks concrete impl effect arguments for forbidden effect variables before normalizing.
% local
% -spec xae_t18b_chk_conc_effs(any(), string(), string()) -> boolean().
xae_t18b_chk_conc_effs(Eargs, Tname, Key) ->
    case (not (is_list(Eargs) andalso Eargs =/= [])) of
        true -> true;
        false ->
            Fv = xae_t18b_first_eff_var(al_car(Eargs)),
            case (not (Fv =:= nil orelse Fv =:= [])) of
                true -> xae_raise(("Impl error: concrete impl of trait " ++ Tname ++ " for " ++ Key ++ " cannot use effect variable " ++ Fv));
                false -> xae_t18b_chk_conc_effs(al_cdr(Eargs), Tname, Key)
            end
    end.

%% Evaluates a concrete Wave-T18B impl `(impl (Trait T1 ... [E1 ...]) ...)`.
% local
% -spec xae_t18b_eval_impl_conc(any(), any(), any(), any(), string(), any(), any(), any()) -> any().
xae_t18b_eval_impl_conc(Targets, Eargs, Items, Trec, Tname, Eps, Smap, Genv) ->
    Tys = xae_t15_chk_conc_targets(Targets, Tname, Smap, nil),
    Key = xae_t15_tuple_key(Tys),
    _Ce = xae_t18b_chk_conc_effs(Eargs, Tname, Key),
    Pats = xae_t15_conc_pats(Tys, nil),
    _Ov = xae_t15_chk_overlap(Pats, Key, Tname, Smap),
    _Dp = case al_null(xae_lookup_impl(Tname, Key, Smap)) of
        true -> true;
        false -> xae_raise(("Impl error: duplicate impl of trait " ++ Tname ++ " for " ++ Key))
    end,
    Esub = xae_t18b_build_esub(Eps, Eargs, #{}),
    Neffs = xae_t18b_norm_eff_list(Eargs, nil),
    {values, Abs, Dfs} = xae_t15_split_trait_items(Items, nil, nil),
    Abinds = xae_t15_parse_impl_assocs(Abs, Trec, Tname, Key, #{}, Smap, #{}),
    Submap = xae_t15_build_submap(xae_t15_trec_tps(Trec), Targets, Abinds, #{}),
    {values, Tbl1, G1} = xae_t18b_install_impl_defs(Dfs, Trec, Tname, Key, #{}, #{}, Esub, Abinds, Genv, #{}),
    {values, Tbl2, G2} = xae_t18b_fill_defaults(al_at(Trec, 2), Tname, Key, Submap, Esub, #{}, #{}, G1, Tbl1),
    _Cm = xae_impl_chk_complete(al_at(Trec, 2), Tbl2, Tname, Key),
    Sm0 = xae_genv_structs(G2),
    OldPs = al_map_get_or(Sm0, al_sym(("__impl_pats:" ++ Tname)), nil),
    Ent = al_vec([Key, Pats, nil, Abinds, Targets]),
    Pend = al_vec([Tname, Key, Targets, #{}, nil, Abinds, Trec]),
    Sm1 = al_put(al_put(al_put(al_put(al_put(Sm0, xae_impl_key(Tname, Key), Tbl2), al_sym(("__impl_pats:" ++ Tname)), al_cons(Ent, OldPs)), al_sym(("__impl_at:" ++ Tname ++ ":" ++ Key)), Abinds), al_sym(("__impl_eff:" ++ Tname ++ ":" ++ Key)), al_vec([conc, Neffs])), '__xat_t15_pending', al_cons(Pend, al_map_get_or(Sm0, '__xat_t15_pending', nil))),
    {values, al_sym((Tname ++ ":" ++ Key)), xae_genv_with_structs(G2, Sm1)}.

%% Evaluates a parameterized Wave-T18B impl `(impl (iparam ... [:where ...]) (Trait P ... [E ...]) ...)`.
% local
% -spec xae_t18b_eval_impl_par(any(), any(), any(), any(), any(), string(), any(), any(), any()) -> any().
xae_t18b_eval_impl_par(Tpdecls, Targets, Eargs, Items, Trec, Tname, TraitEps, Smap, Genv) ->
    _Sh = xae_t18b_chk_shorthand_list(Tpdecls, ("impl " ++ Tname), Smap),
    {values, Tps, Eps, Cns, Wcons} = xae_parse_fn_tparams_loop(Tpdecls, ("impl " ++ Tname), #{}, nil, nil, nil),
    case (Tps =:= nil orelse Tps =:= []) of
        true -> xae_raise(("Impl error: parameterized impl of trait " ++ Tname ++ " declares no type parameters"));
        false ->
            Tpset = xae_tparam_set(Tps, #{}),
            Effset = xae_tparam_set(Eps, #{}),
            Cns2 = xae_t15_merge_unary_wcons(Wcons, Tpset, Cns),
            _Wc = xae_t18b_validate_where_cons(Wcons, ("impl " ++ Tname), Tpset, Effset, Smap),
            _Dt = xae_t18b_chk_impl_det(Eps, Wcons, Tname),
            _Ea = xae_t18b_chk_eff_arg_list(Eargs, Effset, ("impl " ++ Tname)),
            {values, Pats, _Seen} = xae_t15_parse_pat_tuple(Targets, Tpset, Tname, Smap, #{}, nil, nil),
            Key = xae_t15_pat_key(Pats, nil),
            _Ov = xae_t15_chk_overlap(Pats, Key, Tname, Smap),
            _Dp = case al_null(xae_lookup_impl(Tname, Key, Smap)) of
                true -> true;
                false -> xae_raise(("Impl error: duplicate impl of trait " ++ Tname ++ " for " ++ Key))
            end,
            _Cv = xae_impl_par_chk_cons(Cns2, Tname, Key, Smap),
            Esub = xae_t18b_build_esub(TraitEps, Eargs, #{}),
            {values, Abs, Dfs} = xae_t15_split_trait_items(Items, nil, nil),
            Abinds = xae_t15_parse_impl_assocs(Abs, Trec, Tname, Key, Tpset, Smap, #{}),
            Submap = xae_t15_build_submap(xae_t15_trec_tps(Trec), Targets, Abinds, #{}),
            {values, Tbl1, G1} = xae_t18b_install_impl_defs(Dfs, Trec, Tname, Key, Tpset, Effset, Esub, Abinds, Genv, #{}),
            {values, Tbl2, G2} = xae_t18b_fill_defaults(al_at(Trec, 2), Tname, Key, Submap, Esub, Tpset, Effset, G1, Tbl1),
            _Cm = xae_impl_chk_complete(al_at(Trec, 2), Tbl2, Tname, Key),
            Sm0 = xae_genv_structs(G2),
            OldPs = al_map_get_or(Sm0, al_sym(("__impl_pats:" ++ Tname)), nil),
            Ent = al_vec([Key, Pats, Cns2, Abinds, Targets]),
            Pend = al_vec([Tname, Key, Targets, Tpset, Cns2, Abinds, Trec]),
            Sm1 = al_put(al_put(al_put(al_put(al_put(Sm0, xae_impl_key(Tname, Key), Tbl2), al_sym(("__impl_pats:" ++ Tname)), al_cons(Ent, OldPs)), al_sym(("__impl_at:" ++ Tname ++ ":" ++ Key)), Abinds), al_sym(("__impl_eff:" ++ Tname ++ ":" ++ Key)), al_vec([par, Tps, Eps, Wcons, Eargs, Pats])), '__xat_t15_pending', al_cons(Pend, al_map_get_or(Sm0, '__xat_t15_pending', nil))),
            {values, al_sym((Tname ++ ":" ++ Key)), xae_genv_with_structs(G2, Sm1)}
    end.

%% Rejects `!dyn` anywhere inside a `dyn` effect argument with the Section 4.2 diagnostic.
% local
% -spec xae_t18b_chk_no_dyn_eff(any(), string()) -> boolean().
xae_t18b_chk_no_dyn_eff(E, Tname) ->
    case (E =:= nil orelse E =:= []) of
        true -> true;
        false -> case is_atom(E) of
            true -> case (string:lowercase(al_str(E)) =:= "!dyn") of
                true -> xae_raise(("Type error: !dyn is not an effect argument of (dyn " ++ Tname ++ ")"));
                false -> true
            end;
            false -> case (is_list(E) andalso E =/= []) of
                true -> xae_t18b_chk_no_dyn_eff(al_car(E), Tname),
                xae_t18b_chk_no_dyn_eff(al_cdr(E), Tname);
                false -> true
            end
        end
    end.

%% Parses `(= (Assoc) T)` inside a `dyn` spec into `(anm . T)`, or raises a malformed dyn diagnostic.
% local
% -spec xae_t18b_parse_dyn_assoc(any(), string()) -> any().
xae_t18b_parse_dyn_assoc(X, Tname) ->
    case ((is_list(X) andalso X =/= []) andalso
        al_truthy(xae_case_proper_p(X)) andalso
        (xae_proper_list_len_loop(X, 0) =:= 3) andalso
        is_atom(al_car(X)) andalso
        (not al_null(al_car(X))) andalso
        (string:lowercase(al_str(al_car(X))) =:= "=") andalso
        al_pairp(al_car(al_cdr(X))) andalso
        al_truthy(xae_case_proper_p(al_car(al_cdr(X)))) andalso
        (xae_proper_list_len_loop(al_car(al_cdr(X)), 0) =:= 1) andalso
        is_atom(al_car(al_car(al_cdr(X)))) andalso
        (not al_null(al_car(al_car(al_cdr(X)))))) of
        true -> al_cons(string:lowercase(al_str(al_car(al_car(al_cdr(X))))), al_nth(2, X));
        false -> xae_raise(("Type error: malformed dyn binding " ++ xae_format_sexp(X) ++ " in (dyn " ++ Tname ++ ")"))
    end.

%% Walks `(cdr spec)` of `(Trait E ... (= (Assoc) T) ...)` into `(values eff-args assoc-binds)`.
% local
% -spec xae_t18b_parse_dyn_items(any(), string(), any(), any(), any(), boolean()) -> any().
xae_t18b_parse_dyn_items(Xs, Tname, Eacc, Aacc, Seen, InAssoc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> {values, lists:reverse(Eacc), lists:reverse(Aacc)};
        false ->
            X = al_car(Xs),
            case ((not al_truthy(InAssoc)) andalso al_truthy(xae_t18b_eff_arg_p(X))) of
                true -> xae_t18b_chk_no_dyn_eff(X, Tname),
                xae_t18b_parse_dyn_items(al_cdr(Xs), Tname, al_cons(X, Eacc), Aacc, Seen, nil);
                false -> case ((is_list(X) andalso X =/= []) andalso
                    is_atom(al_car(X)) andalso
                    (not al_null(al_car(X))) andalso
                    (string:lowercase(al_str(al_car(X))) =:= "=")) of
                    true -> Ab = xae_t18b_parse_dyn_assoc(X, Tname),
                    case maps:is_key(al_car(Ab), Seen) of
                        true -> xae_raise(("Type error: duplicate associated type binding " ++ al_car(Ab) ++ " in (dyn " ++ Tname ++ ")"));
                        false ->
                            xae_t18b_parse_dyn_items(
                                al_cdr(Xs),
                                Tname,
                                Eacc,
                                al_cons(Ab, Aacc),
                                al_put(Seen, al_car(Ab), true),
                                true
                            )
                    end;
                    false -> xae_raise(("Type error: malformed dyn type (dyn (" ++ Tname ++ " ...))"))
                end
            end
    end.

%% Parses a `dyn-spec` (`Trait` or `(Trait E ... (= (Assoc) T) ...)`) into `#(tname eff-args assoc-binds)`.
xae_t18b_parse_dyn_spec(Spec) ->
    case (is_atom(Spec) andalso (not (Spec =:= nil orelse Spec =:= []))) of
        true -> al_vec([string:lowercase(al_str(Spec)), nil, nil]);
        false -> case ((is_list(Spec) andalso Spec =/= []) andalso
            al_truthy(xae_case_proper_p(Spec)) andalso
            is_atom(al_car(Spec)) andalso
            (not al_null(al_car(Spec)))) of
            true -> Tname = string:lowercase(al_str(al_car(Spec))),
            {values, Eargs, Abinds} = xae_t18b_parse_dyn_items(al_cdr(Spec), Tname, nil, nil, #{}, nil),
            al_vec([Tname, Eargs, Abinds]);
            false -> xae_raise(("Type error: malformed dyn type (dyn " ++ xae_format_sexp(Spec) ++ ")"))
        end
    end.

%% Non-throwing version of `xae-t18b-parse-dyn-spec` for predicate and variance walkers; returns nil if malformed.
xae_t18b_try_parse_dyn_spec(Spec) ->
    case (is_atom(Spec) andalso (not (Spec =:= nil orelse Spec =:= []))) of
        true -> al_vec([string:lowercase(al_str(Spec)), nil, nil]);
        false -> case ((is_list(Spec) andalso Spec =/= []) andalso
            al_truthy(xae_case_proper_p(Spec)) andalso
            is_atom(al_car(Spec)) andalso
            (not al_null(al_car(Spec)))) of
            true -> xae_t18b_try_dyn_items(al_cdr(Spec), string:lowercase(al_str(al_car(Spec))), nil, nil, nil);
            false -> nil
        end
    end.

%% Non-throwing parser for `dyn-spec` trailing items.
% local
% -spec xae_t18b_try_dyn_items(any(), string(), any(), any(), boolean()) -> any().
xae_t18b_try_dyn_items(Xs, Tname, Eacc, Aacc, InAssoc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> al_vec([Tname, lists:reverse(Eacc), lists:reverse(Aacc)]);
        false ->
            X = al_car(Xs),
            case ((not al_truthy(InAssoc)) andalso al_truthy(xae_t18b_eff_arg_p(X))) of
                true -> xae_t18b_try_dyn_items(al_cdr(Xs), Tname, al_cons(X, Eacc), Aacc, nil);
                false -> case ((is_list(X) andalso X =/= []) andalso
                    al_truthy(xae_case_proper_p(X)) andalso
                    (xae_proper_list_len_loop(X, 0) =:= 3) andalso
                    is_atom(al_car(X)) andalso
                    (not al_null(al_car(X))) andalso
                    (string:lowercase(al_str(al_car(X))) =:= "=") andalso
                    al_pairp(al_car(al_cdr(X))) andalso
                    al_truthy(xae_case_proper_p(al_car(al_cdr(X)))) andalso
                    (xae_proper_list_len_loop(al_car(al_cdr(X)), 0) =:= 1) andalso
                    is_atom(al_car(al_car(al_cdr(X)))) andalso
                    (not al_null(al_car(al_car(al_cdr(X)))))) of
                    true -> xae_t18b_try_dyn_items(
                        al_cdr(Xs),
                        Tname,
                        Eacc,
                        al_cons(al_cons(string:lowercase(al_str(al_car(al_car(al_cdr(X))))), al_nth(2, X)), Aacc),
                        true
                    );
                    false -> nil
                end
            end
    end.

%% Validates bangs inside `(dyn ...)` for `xae-validate-type-expr-bangs-in`.
% -spec xae_t18b_validate_dyn_bangs(any(), any()) -> boolean().
xae_t18b_validate_dyn_bangs(Texpr, Args) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args)))) of
        true -> xae_raise("Type error: dyn expects 1 type argument");
        false ->
            Sp = xae_t18b_parse_dyn_spec(al_car(Args)),
            xae_t18b_validate_dyn_abinds_bangs(al_at(Sp, 2))
    end.

%% Validates bangs on every bound associated type `T` of a `dyn` spec (disallowing `!` inside).
% local
% -spec xae_t18b_validate_dyn_abinds_bangs(any()) -> boolean().
xae_t18b_validate_dyn_abinds_bangs(Abinds) ->
    case (not (is_list(Abinds) andalso Abinds =/= [])) of
        true -> true;
        false ->
            xae_validate_type_expr_bangs_in(al_cdr(al_car(Abinds)), nil, nil),
            xae_t18b_validate_dyn_abinds_bangs(al_cdr(Abinds))
    end.

%% True when any bound associated type in `(dyn ...)` carries a `!` uniqueness annotation.
% -spec xae_t18b_dyn_has_unique_p(any()) -> boolean().
xae_t18b_dyn_has_unique_p(Texpr) ->
    case (not (al_pairp(al_cdr(Texpr)) andalso al_null(al_cdr(al_cdr(Texpr))))) of
        true -> nil;
        false ->
            Sp = xae_t18b_try_parse_dyn_spec(al_car(al_cdr(Texpr))),
            case (Sp =:= nil orelse Sp =:= []) of
                true -> nil;
                false -> xae_t18b_abinds_have_unique_p(al_at(Sp, 2))
            end
    end.

%% Walks bound associated types checking `xae-type-has-unique-p`.
% local
% -spec xae_t18b_abinds_have_unique_p(any()) -> boolean().
xae_t18b_abinds_have_unique_p(Abinds) ->
    case (not (is_list(Abinds) andalso Abinds =/= [])) of
        true -> nil;
        false -> case al_truthy(xae_type_has_unique_p(al_cdr(al_car(Abinds)))) of
            true -> true;
            false -> xae_t18b_abinds_have_unique_p(al_cdr(Abinds))
        end
    end.

%% Shape check for `(dyn ...)` inside `xae-type-expr-p`.
% -spec xae_t18b_dyn_type_expr_p(any(), any(), any()) -> boolean().
xae_t18b_dyn_type_expr_p(Args, Smap, Tpset) ->
    case (is_list(Args) andalso Args =/= []) of
        true ->
            case al_null(al_cdr(Args)) of
                true ->
                    begin
                        Sp = xae_t18b_try_parse_dyn_spec(al_car(Args)),
                        case (not (Sp =:= nil orelse Sp =:= [])) of
                            true ->
                                xae_t18b_abinds_type_expr_p(al_at(Sp, 2), Smap, Tpset);
                            false -> nil
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Checks every bound associated type in `abinds` satisfies `xae-type-expr-p`.
% local
% -spec xae_t18b_abinds_type_expr_p(any(), any(), any()) -> boolean().
xae_t18b_abinds_type_expr_p(Abinds, Smap, Tpset) ->
    case (not (is_list(Abinds) andalso Abinds =/= [])) of
        true -> true;
        false -> case al_truthy(xae_type_expr_p(al_cdr(al_car(Abinds)), Smap, Tpset)) of
            true -> xae_t18b_abinds_type_expr_p(al_cdr(Abinds), Smap, Tpset);
            false -> nil
        end
    end.

%% Collects alias references inside bound associated types of `(dyn ...)`.
xae_t18b_alias_refs_dyn(Texpr, Tpset, Smap, Acc) ->
    case (not (al_pairp(al_cdr(Texpr)) andalso al_null(al_cdr(al_cdr(Texpr))))) of
        true -> Acc;
        false ->
            Sp = xae_t18b_try_parse_dyn_spec(al_car(al_cdr(Texpr))),
            case (Sp =:= nil orelse Sp =:= []) of
                true -> Acc;
                false -> xae_t18b_alias_refs_abinds(al_at(Sp, 2), Tpset, Smap, Acc)
            end
    end.

%% Accumulates alias references across `abinds`.
% local
xae_t18b_alias_refs_abinds(Abinds, Tpset, Smap, Acc) ->
    case (not (is_list(Abinds) andalso Abinds =/= [])) of
        true -> Acc;
        false ->
            xae_t18b_alias_refs_abinds(
                al_cdr(Abinds),
                Tpset,
                Smap,
                xae_alias_refs_loop(al_cdr(al_car(Abinds)), Tpset, Smap, Acc)
            )
    end.

%% Expands type aliases and effect-parameter substitutions inside `(dyn ...)` for `xae-expand-type-in`.
% -spec xae_t18b_expand_dyn_in(any(), any(), any(), any(), any(), integer()) -> any().
xae_t18b_expand_dyn_in(Texpr, Smap, Tpset, Submap, Visiting, Budget) ->
    Args = al_cdr(Texpr),
    case (not ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args)))) of
        true -> {values, Texpr, 1, Budget};
        false ->
            Spec = al_car(Args),
            case is_atom(Spec) of
                true -> {values, Texpr, 1, Budget};
                false -> case (not ((is_list(Spec) andalso Spec =/= []) andalso
                    al_truthy(xae_case_proper_p(Spec)) andalso
                    is_atom(al_car(Spec)))) of
                    true -> {values, Texpr, 1, Budget};
                    false -> {values, Nitems, Sz, B1} = xae_t18b_expand_dyn_items(al_cdr(Spec), Smap, Tpset, Submap, Visiting, Budget, nil, 1),
                    {values, [al_car(Texpr), al_cons(al_car(Spec), Nitems)], al_wrap((1 + Sz)), B1}
                end
            end
    end.

%% Expands effect arguments and `(= (A) T)` entries inside a `dyn` spec.
% local
% -spec xae_t18b_expand_dyn_items(any(), any(), any(), any(), any(), integer(), any(), integer()) -> any().
xae_t18b_expand_dyn_items(Xs, Smap, Tpset, Submap, Visiting, Budget, Acc, Sz) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> {values, lists:reverse(Acc), Sz, Budget};
        false ->
            X = al_car(Xs),
            case al_truthy(xae_t18b_eff_arg_p(X)) of
                true -> Se0 = case is_atom(X) of
                    true -> xae_subst_eff(X, Submap);
                    false -> xae_subst_eff_elems(X, Submap, nil)
                end,
                Se = case (Se0 =:= nil orelse Se0 =:= []) of
                    true -> '!pure';
                    false -> Se0
                end,
                xae_t18b_expand_dyn_items(
                    al_cdr(Xs),
                    Smap,
                    Tpset,
                    Submap,
                    Visiting,
                    Budget,
                    al_cons(Se, Acc),
                    al_wrap((Sz + 1))
                );
                false -> case ((is_list(X) andalso X =/= []) andalso
                    (xae_proper_list_len_loop(X, 0) =:= 3) andalso
                    is_atom(al_car(X)) andalso
                    (string:lowercase(al_str(al_car(X))) =:= "=")) of
                    true -> {values, Et, Esz, B1} = xae_expand_type_in(al_nth(2, X), Smap, Tpset, Submap, Visiting, Budget),
                    xae_t18b_expand_dyn_items(
                        al_cdr(Xs),
                        Smap,
                        Tpset,
                        Submap,
                        Visiting,
                        B1,
                        al_cons([al_car(X), al_car(al_cdr(X)), Et], Acc),
                        al_wrap((Sz + Esz))
                    );
                    false -> xae_t18b_expand_dyn_items(
                        al_cdr(Xs),
                        Smap,
                        Tpset,
                        Submap,
                        Visiting,
                        Budget,
                        al_cons(X, Acc),
                        al_wrap((Sz + 1))
                    )
                end
            end
    end.

%% Module-flattens a `dyn-spec` (`Trait` or `(Trait E ... (= (Assoc) T) ...)`).
xae_t18b_mod_rw_dyn_spec(Spec, Tpset, Env) ->
    case (is_atom(Spec) andalso (not (Spec =:= nil orelse Spec =:= []))) of
        true -> xae_mod_rw_sym(Spec, #{}, nil, Env);
        false -> case ((is_list(Spec) andalso Spec =/= []) andalso
            al_truthy(xae_case_proper_p(Spec)) andalso
            is_atom(al_car(Spec)) andalso
            (not al_null(al_car(Spec)))) of
            true -> al_cons(xae_mod_rw_sym(al_car(Spec), #{}, nil, Env), xae_t18b_mod_rw_dyn_items(al_cdr(Spec), Tpset, Env, nil));
            false -> Spec
        end
    end.

%% Module-flattens the effect and associated-type binding items of a `dyn-spec`.
% local
xae_t18b_mod_rw_dyn_items(Xs, Tpset, Env, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(Xs),
            xae_t18b_mod_rw_dyn_items(
                al_cdr(Xs),
                Tpset,
                Env,
                al_cons(case ((is_list(X) andalso X =/= []) andalso
                    (xae_proper_list_len_loop(X, 0) =:= 3) andalso
                    is_atom(al_car(X)) andalso
                    (string:lowercase(al_str(al_car(X))) =:= "=") andalso
                    al_pairp(al_car(al_cdr(X))) andalso
                    is_atom(al_car(al_car(al_cdr(X))))) of
                    true ->
                        [
                            al_car(X),
                            [xae_mod_rw_sym(al_car(al_car(al_cdr(X))), #{}, nil, Env)],
                            xae_mod_rw_type(al_nth(2, X), Tpset, Env)
                        ];
                    false -> X
                end, Acc)
            )
    end.

%% Module-flattens a `(dyn ...)` type expression.
xae_t18b_mod_rw_dyn_type(Texpr, Tpset, Env) ->
    case (al_pairp(al_cdr(Texpr)) andalso al_null(al_cdr(al_cdr(Texpr)))) of
        true -> [al_car(Texpr), xae_t18b_mod_rw_dyn_spec(al_car(al_cdr(Texpr)), Tpset, Env)];
        false -> Texpr
    end.

%% Module-flattens a `(pack-dyn spec expr)` expression.
xae_t18b_mod_rw_pack_dyn(Hd, Args, Lex, Env) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_null(al_cdr(al_cdr(Args)))) of
        true ->
            [
                Hd,
                xae_t18b_mod_rw_dyn_spec(al_car(Args), xae_mod_env_tpset(Env), Env),
                xae_mod_rw_expr(al_car(al_cdr(Args)), Lex, Env)
            ];
        false -> al_cons(Hd, xae_mod_rw_exprs(Args, Lex, Env))
    end.

%% True when `texpr` mentions type parameter `tp` outside direct `(Assoc tp)` associated-type projections.
% local
% -spec xae_t18b_mentions_self_p(any(), string(), any()) -> boolean().
xae_t18b_mentions_self_p(Texpr, Tp, Smap) ->
    case (is_atom(Texpr) andalso (not (Texpr =:= nil orelse Texpr =:= []))) of
        true -> (string:lowercase(al_str(Texpr)) =:= Tp);
        false -> case (al_truthy(xae_t12_quote_type_p(Texpr)) orelse al_truthy(xae_sym_bang_p(Texpr))) of
            true -> nil;
            false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso
                is_atom(al_car(Texpr)) andalso
                (not al_null(al_car(Texpr)))) of
                true -> Hs = string:lowercase(al_str(al_car(Texpr))),
                case ((not al_null(xae_t15_lookup_assoc(Hs, Smap))) andalso
                    al_pairp(al_cdr(Texpr)) andalso
                    al_null(al_cdr(al_cdr(Texpr))) andalso
                    is_atom(al_car(al_cdr(Texpr))) andalso
                    (not al_null(al_car(al_cdr(Texpr)))) andalso
                    (string:lowercase(al_str(al_car(al_cdr(Texpr)))) =:= Tp)) of
                    true -> nil;
                    false -> case al_truthy(xae_t15_record_head_p(Hs)) of
                        true -> xae_t18b_rec_mentions_self_p(al_cdr(Texpr), Tp, Smap);
                        false -> case ((Hs =:= "fn") orelse (Hs =:= "function")) of
                            true -> case case al_pairp(al_cdr(Texpr)) of
                                true ->
                                    xae_t18b_list_mentions_self_p(al_car(al_cdr(Texpr)), Tp, Smap);
                                false -> nil
                            end of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_pairp(al_cdr(Texpr)) of
                                        true ->
                                            case al_pairp(al_cdr(al_cdr(Texpr))) of
                                                true ->
                                                    xae_t18b_mentions_self_p(al_nth(2, Texpr), Tp, Smap);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end;
                            false -> xae_t18b_list_mentions_self_p(al_cdr(Texpr), Tp, Smap)
                        end
                    end
                end;
                false -> case (is_list(Texpr) andalso Texpr =/= []) of
                    true -> case xae_t18b_mentions_self_p(al_car(Texpr), Tp, Smap) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xae_t18b_mentions_self_p(al_cdr(Texpr), Tp, Smap)
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Checks whether any field type in a raw `(record ...)` body mentions `tp`.
% local
% -spec xae_t18b_rec_mentions_self_p(any(), string(), any()) -> boolean().
xae_t18b_rec_mentions_self_p(Xs, Tp, Smap) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false ->
            F = al_car(Xs),
            Ft = case ((is_list(F) andalso F =/= []) andalso (xae_proper_list_len_loop(F, 0) =:= 2)) of
                true -> al_car(al_cdr(F));
                false -> case ((is_list(F) andalso F =/= []) andalso (xae_proper_list_len_loop(F, 0) =:= 3)) of
                    true -> al_nth(2, F);
                    false -> nil
                end
            end,
            case ((not (Ft =:= nil orelse Ft =:= [])) andalso al_truthy(xae_t18b_mentions_self_p(Ft, Tp, Smap))) of
                true -> true;
                false -> xae_t18b_rec_mentions_self_p(al_cdr(Xs), Tp, Smap)
            end
    end.

%% Checks whether any element in `xs` mentions `tp` outside direct associated-type projections.
% local
% -spec xae_t18b_list_mentions_self_p(any(), string(), any()) -> boolean().
xae_t18b_list_mentions_self_p(Xs, Tp, Smap) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xae_t18b_mentions_self_p(al_car(Xs), Tp, Smap)) of
            true -> true;
            false -> xae_t18b_list_mentions_self_p(al_cdr(Xs), Tp, Smap)
        end
    end.

%% Returns nil when trait `tname` is object safe, or the exact Section 4.2 reason string when it is not.
% local
% -spec xae_t18b_obj_safe_reason(string(), any(), any()) -> any().
xae_t18b_obj_safe_reason(Tname, Smap, Seen) ->
    Trec = xae_lookup_trait(Tname, Smap),
    case (Trec =:= nil orelse Trec =:= []) of
        true -> nil;
        false -> case maps:is_key(Tname, Seen) of
            true -> nil;
            false -> Own = xae_t18b_own_safe_reason(Trec, Smap),
            case (not (Own =:= nil orelse Own =:= [])) of
                true -> Own;
                false -> xae_t18b_supers_obj_safe_reason(al_at(Trec, 3), Smap, al_put(Seen, Tname, true))
            end
        end
    end.

%% Rules O1 to O3 for one trait record alone (one type parameter, every method dispatching on Self and mentioning it
%% nowhere else), or nil when it passes them.
% local
xae_t18b_own_safe_reason(Trec, Smap) ->
    Tps = xae_t15_trec_tps(Trec),
    Ntps = xae_proper_list_len_loop(Tps, 0),
    case (not (Ntps =:= 1)) of
        true -> ("it has " ++ al_str(Ntps) ++ " type parameters (dyn needs exactly one)");
        false -> xae_t18b_methods_obj_safe_reason(al_at(Trec, 2), al_car(Tps), Smap)
    end.

%% Checks rules O2 and O3 across every method of a 1-parameter trait, returning the first failure reason or nil.
% local
% -spec xae_t18b_methods_obj_safe_reason(any(), string(), any()) -> any().
xae_t18b_methods_obj_safe_reason(Ms, Tp, Smap) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> nil;
        false ->
            M = al_car(Ms),
            Mnm = al_at(M, 0),
            Ps = al_at(M, 1),
            Ret = al_at(M, 2),
            P0ok = ((is_list(Ps) andalso Ps =/= []) andalso
                al_pairp(al_car(Ps)) andalso
                al_pairp(al_cdr(al_car(Ps))) andalso
                is_atom(al_car(al_cdr(al_car(Ps)))) andalso
                (not al_null(al_car(al_cdr(al_car(Ps))))) andalso
                (string:lowercase(al_str(al_car(al_cdr(al_car(Ps))))) =:= Tp)),
            RestPtys = case (is_list(Ps) andalso Ps =/= []) of
                true -> xae_t15_param_tys(al_cdr(Ps), nil);
                false -> nil
            end,
            case (not al_truthy(P0ok)) of
                true -> ("method " ++ Mnm ++ " does not take Self as its first parameter");
                false -> case (al_truthy(xae_t18b_list_mentions_self_p(RestPtys, Tp, Smap)) orelse
                    al_truthy(xae_t18b_mentions_self_p(Ret, Tp, Smap))) of
                    true -> ("method " ++ Mnm ++ " mentions Self outside its receiver");
                    false -> xae_t18b_methods_obj_safe_reason(al_cdr(Ms), Tp, Smap)
                end
            end
    end.

%% Checks rule O4 as the compiler does (`xa-trdyn-chk-supers`): every transitive supertrait, breadth-first with first-visit
%% de-duplication, must take no effect parameters and pass O1 to O3 itself; the reason names the first one that fails.
% local
xae_t18b_supers_obj_safe_reason(Sups, Smap, Seen) ->
    case (not (is_list(Sups) andalso Sups =/= [])) of
        true -> nil;
        false ->
            S = al_car(Sups),
            Trec = xae_lookup_trait(S, Smap),
            case maps:is_key(S, Seen) of
                true -> xae_t18b_supers_obj_safe_reason(al_cdr(Sups), Smap, Seen);
                false -> case (al_pairp(xae_t18b_trait_eps(S, Smap)) orelse
                    (al_truthy(Trec) andalso (not al_null(xae_t18b_own_safe_reason(Trec, Smap))))) of
                    true -> ("supertrait " ++ S ++ " is not object safe");
                    false -> xae_t18b_supers_obj_safe_reason(
                        (al_cdr(Sups) ++ case (Trec =:= nil orelse Trec =:= []) of
                            true -> nil;
                            false -> al_at(Trec, 3)
                        end),
                        Smap,
                        al_put(Seen, S, true)
                    )
                end
            end
    end.

%% Enforces Section 4.2 object safety (O1-O4) on trait `tname`, raising the exact Trait error on failure.
% -spec xae_t18b_chk_object_safe(string(), any()) -> boolean().
xae_t18b_chk_object_safe(Tname, Smap) ->
    Trec = xae_lookup_trait(Tname, Smap),
    case (Trec =:= nil orelse Trec =:= []) of
        true -> xae_raise(("Type error: unknown trait " ++ Tname ++ " in a dyn type"));
        false ->
            Reason = xae_t18b_obj_safe_reason(Tname, Smap, #{}),
            case (Reason =:= nil orelse Reason =:= []) of
                true -> true;
                false -> xae_raise(("Trait error: trait " ++ Tname ++ " is not object safe: " ++ Reason))
            end
    end.

%% Returns canonical DFS pre-order trait list with first-visit deduplication starting from `tname`.
% local
% -spec xae_t18b_dfs_traits(string(), any()) -> any().
xae_t18b_dfs_traits(Tname, Smap) ->
    {values, Ord, _Vis} = xae_t18b_dfs_visit(Tname, Smap, #{}, nil),
    lists:reverse(Ord).

%% Recursive DFS pre-order visitor collecting trait names in `acc` (reversed) with visited set `vis`.
% local
% -spec xae_t18b_dfs_visit(string(), any(), any(), any()) -> any().
xae_t18b_dfs_visit(Tname, Smap, Vis, Acc) ->
    case maps:is_key(Tname, Vis) of
        true -> {values, Acc, Vis};
        false ->
            Trec = xae_lookup_trait(Tname, Smap),
            case (Trec =:= nil orelse Trec =:= []) of
                true -> {values, Acc, Vis};
                false -> xae_t18b_dfs_visit_list(al_at(Trec, 3), Smap, al_put(Vis, Tname, true), al_cons(Tname, Acc))
            end
    end.

%% Visits each supertrait in `:super` declaration order, threading `vis` and `acc`.
% local
xae_t18b_dfs_visit_list(Sups, Smap, Vis, Acc) ->
    case (not (is_list(Sups) andalso Sups =/= [])) of
        true -> {values, Acc, Vis};
        false ->
            {values, A1, V1} = xae_t18b_dfs_visit(al_car(Sups), Smap, Vis, Acc),
            xae_t18b_dfs_visit_list(al_cdr(Sups), Smap, V1, A1)
    end.

%% Returns canonical DFS pre-order vtable method slots `#(owner-tr mname arity)` for `(dyn tname)`.
% -spec xae_t18b_dyn_slots(string(), any()) -> any().
xae_t18b_dyn_slots(Tname, Smap) ->
    xae_t18b_collect_slots(xae_t18b_dfs_traits(Tname, Smap), Smap, nil).

%% Appends each trait's methods in declaration order across canonical trait list `trs`.
% local
xae_t18b_collect_slots(Trs, Smap, Acc) ->
    case (not (is_list(Trs) andalso Trs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Trec = xae_lookup_trait(al_car(Trs), Smap),
            xae_t18b_collect_slots(
                al_cdr(Trs),
                Smap,
                case (Trec =:= nil orelse Trec =:= []) of
                    true -> Acc;
                    false -> xae_t18b_append_mslots(al_car(Trs), al_at(Trec, 2), Acc)
                end
            )
    end.

%% Prepends `#(owner-tr mname arity)` for each method record in `ms` onto `acc`.
% local
% -spec xae_t18b_append_mslots(string(), any(), any()) -> any().
xae_t18b_append_mslots(Tr, Ms, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> Acc;
        false ->
            M = al_car(Ms),
            xae_t18b_append_mslots(Tr, al_cdr(Ms), al_cons(al_vec([Tr, al_at(M, 0), al_at(M, 5)]), Acc))
    end.

%% Finds the 0-based vtable slot index of method `(want-tr, mname)` in `(dyn dyn-tr)`, or -1 if absent.
% -spec xae_t18b_dyn_method_slot(string(), string(), string(), any()) -> integer().
xae_t18b_dyn_method_slot(DynTr, WantTr, Mname, Smap) ->
    xae_t18b_find_slot(xae_t18b_dyn_slots(DynTr, Smap), WantTr, Mname, 0).

%% Linear search over canonical vtable slots for `(want-tr, mname)`.
% local
% -spec xae_t18b_find_slot(any(), string(), string(), integer()) -> integer().
xae_t18b_find_slot(Slots, WantTr, Mname, Idx) ->
    case (not (is_list(Slots) andalso Slots =/= [])) of
        true -> -1;
        false ->
            S = al_car(Slots),
            case ((al_at(S, 0) =:= WantTr) andalso (al_at(S, 1) =:= Mname)) of
                true -> Idx;
                false -> xae_t18b_find_slot(al_cdr(Slots), WantTr, Mname, al_wrap((Idx + 1)))
            end
    end.

%% Collects map `anm -> owner-tr` of all associated types declared by `tname` and its transitive supertraits.
% local
% -spec xae_t18b_all_dyn_assocs(string(), any()) -> any().
xae_t18b_all_dyn_assocs(Tname, Smap) ->
    xae_t18b_all_assocs_loop(xae_t18b_dfs_traits(Tname, Smap), Smap, #{}).

%% Inserts each trait's associated types into `acc`.
% local
xae_t18b_all_assocs_loop(Trs, Smap, Acc) ->
    case (not (is_list(Trs) andalso Trs =/= [])) of
        true -> Acc;
        false ->
            Trec = xae_lookup_trait(al_car(Trs), Smap),
            xae_t18b_all_assocs_loop(
                al_cdr(Trs),
                Smap,
                case (Trec =:= nil orelse Trec =:= []) of
                    true -> Acc;
                    false -> xae_t18b_put_assocs(xae_t15_trec_assocs(Trec), al_car(Trs), Acc)
                end
            )
    end.

%% Records each associated type vector `#(anm bounds)` under `anm -> owner-tr`.
% local
% -spec xae_t18b_put_assocs(any(), string(), any()) -> any().
xae_t18b_put_assocs(As, Tr, Acc) ->
    case (not (is_list(As) andalso As =/= [])) of
        true -> Acc;
        false -> xae_t18b_put_assocs(al_cdr(As), Tr, al_put(Acc, al_at(al_car(As), 0), Tr))
    end.

%% Builds lowercase lookup map from `((anm . T) ...)` assoc bindings.
% local
xae_t18b_abind_map(Abinds, Acc) ->
    case (not (is_list(Abinds) andalso Abinds =/= [])) of
        true -> Acc;
        false -> xae_t18b_abind_map(al_cdr(Abinds), al_put(Acc, al_car(al_car(Abinds)), al_cdr(al_car(Abinds))))
    end.

%% Checks that every associated type in `abinds` belongs to `amap` and every used associated type is bound.
% -spec xae_t18b_chk_dyn_assocs(string(), any(), any()) -> boolean().
xae_t18b_chk_dyn_assocs(Tname, Abinds, Smap) ->
    Amap = xae_t18b_all_dyn_assocs(Tname, Smap),
    Bmap = xae_t18b_abind_map(Abinds, #{}),
    xae_t18b_chk_abinds_known(Abinds, Amap, Tname),
    xae_t18b_chk_dyn_assocs_trs(xae_t18b_dfs_traits(Tname, Smap), Tname, Amap, Bmap, Smap).

%% Rejects any `(= (Assoc) T)` binding in `(dyn tname)` whose `Assoc` is not declared by `tname` or a supertrait.
% local
% -spec xae_t18b_chk_abinds_known(any(), any(), string()) -> boolean().
xae_t18b_chk_abinds_known(Abinds, Amap, Tname) ->
    case (not (is_list(Abinds) andalso Abinds =/= [])) of
        true -> true;
        false -> case (not maps:is_key(al_car(al_car(Abinds)), Amap)) of
            true -> xae_raise(("Type error: trait " ++ Tname ++ " has no associated type " ++ al_car(al_car(Abinds))));
            false -> xae_t18b_chk_abinds_known(al_cdr(Abinds), Amap, Tname)
        end
    end.

%% Checks every method across `trs` binds every associated type it mentions in `bmap`.
% local
% -spec xae_t18b_chk_dyn_assocs_trs(any(), string(), any(), any(), any()) -> boolean().
xae_t18b_chk_dyn_assocs_trs(Trs, Root, Amap, Bmap, Smap) ->
    case (not (is_list(Trs) andalso Trs =/= [])) of
        true -> true;
        false ->
            Trec = xae_lookup_trait(al_car(Trs), Smap),
            case (Trec =:= nil orelse Trec =:= []) of
                true -> true;
                false -> xae_t18b_chk_dyn_assocs_ms(al_at(Trec, 2), Root, Amap, Bmap)
            end,
            xae_t18b_chk_dyn_assocs_trs(al_cdr(Trs), Root, Amap, Bmap, Smap)
    end.

%% Checks every method record in `ms` for unbound associated types referenced in params or return type.
% local
% -spec xae_t18b_chk_dyn_assocs_ms(any(), string(), any(), any()) -> boolean().
xae_t18b_chk_dyn_assocs_ms(Ms, Root, Amap, Bmap) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> true;
        false ->
            M = al_car(Ms),
            Mnm = al_at(M, 0),
            U1 = xae_t18b_first_unbound_assoc(xae_t15_param_tys(al_at(M, 1), nil), Amap, Bmap),
            U2 = case (U1 =:= nil orelse U1 =:= []) of
                true -> xae_t18b_first_unbound_assoc(al_at(M, 2), Amap, Bmap);
                false -> U1
            end,
            case (not (U2 =:= nil orelse U2 =:= [])) of
                true -> xae_raise(("Type error: (dyn " ++ Root ++ ") must bind associated type " ++ U2 ++ " used by method " ++ Mnm ++ "; write (dyn (" ++ Root ++ " (= (" ++ U2 ++ ") T)))"));
                false -> xae_t18b_chk_dyn_assocs_ms(al_cdr(Ms), Root, Amap, Bmap)
            end
    end.

%% Finds the first associated type in `amap` referenced in `x` that is absent from `bmap`.
% local
xae_t18b_first_unbound_assoc(X, Amap, Bmap) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
        true -> Low = string:lowercase(al_str(X)),
        case (maps:is_key(Low, Amap) andalso (not maps:is_key(Low, Bmap))) of
            true -> Low;
            false -> nil
        end;
        false -> case (is_list(X) andalso X =/= []) of
            true -> H = xae_t18b_first_unbound_assoc(al_car(X), Amap, Bmap),
            case (not (H =:= nil orelse H =:= [])) of
                true -> H;
                false -> xae_t18b_first_unbound_assoc(al_cdr(X), Amap, Bmap)
            end;
            false -> nil
        end
    end.

%% Validates a `(dyn ...)` type expression (syntax, `!dyn` ban, effect vars, bound types, and when traits are loaded,
%% object safety, effect arg count, and associated type bindings).
% -spec xae_t18b_validate_dyn_type(any(), any(), any(), any()) -> boolean().
xae_t18b_validate_dyn_type(Args, Smap, Tpset, Effset) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args)))) of
        true -> xae_raise("Type error: dyn expects 1 type argument");
        false ->
            Sp = xae_t18b_parse_dyn_spec(al_car(Args)),
            Tname = al_at(Sp, 0),
            Eargs = al_at(Sp, 1),
            Abinds = al_at(Sp, 2),
            _Ea = xae_t18b_chk_eff_arg_list(Eargs, Effset, ("(dyn " ++ Tname ++ ")")),
            _Ab = xae_t18b_validate_abind_tys(Abinds, Smap, Tpset, Effset),
            Trec = xae_lookup_trait(Tname, Smap),
            case (Trec =:= nil orelse Trec =:= []) of
                true -> true;
                false ->
                    WantE = xae_proper_list_len_loop(xae_t18b_trait_eps(Tname, Smap), 0),
                    GotE = xae_proper_list_len_loop(Eargs, 0),
                    case (GotE > WantE) of
                        true -> xae_raise(("Type error: (dyn " ++ Tname ++ ") expects at most " ++ al_str(WantE) ++ " effect arguments, got " ++ al_str(GotE)));
                        false ->
                            xae_t18b_chk_object_safe(Tname, Smap),
                            xae_t18b_chk_dyn_assocs(Tname, Abinds, Smap)
                    end
            end
    end.

%% Validates each bound type `T` in `abinds` with `xae-validate-type-expr`.
% local
% -spec xae_t18b_validate_abind_tys(any(), any(), any(), any()) -> boolean().
xae_t18b_validate_abind_tys(Abinds, Smap, Tpset, Effset) ->
    case (not (is_list(Abinds) andalso Abinds =/= [])) of
        true -> true;
        false ->
            xae_validate_type_expr(al_cdr(al_car(Abinds)), Smap, Tpset, Effset, true, nil),
            xae_t18b_validate_abind_tys(al_cdr(Abinds), Smap, Tpset, Effset)
    end.

%% Validates a `(pack-dyn spec expr)` expression during `xae-validate-expr-types` (a T21A.6 impl-key marker may follow).
% -spec xae_t18b_validate_pack_dyn_expr(any(), any(), any(), any()) -> boolean().
xae_t18b_validate_pack_dyn_expr(Args, Smap, Tpset, Effset) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        (al_null(al_cdr(al_cdr(Args))) orelse (not (xae_t21n_pack_okey(Args) =:= ""))))) of
        true -> xae_raise("Type error: pack-dyn expects (pack-dyn dyn-spec expr)");
        false ->
            xae_t18b_validate_dyn_type([al_car(Args)], Smap, Tpset, Effset),
            xae_validate_expr_types(al_car(al_cdr(Args)), Smap, Tpset, Effset)
    end.

%% Normalizes `(dyn spec)` into runtime guard descriptor `"dyn:<tname>"`.
% -spec xae_t18b_norm_dyn(any(), any()) -> string().
xae_t18b_norm_dyn(Typ, Smap) ->
    case (al_pairp(al_cdr(Typ)) andalso al_null(al_cdr(al_cdr(Typ)))) of
        true ->
            Sp = xae_t18b_try_parse_dyn_spec(al_car(al_cdr(Typ))),
            case (Sp =:= nil orelse Sp =:= []) of
                true -> "vec";
                false -> ("dyn:" ++ al_at(Sp, 0))
            end;
        false -> "vec"
    end.

%% Tag text after `__struct_ dyn:` of a dyn over trait `tname`, the compiler's nominal (`xa-trdyn-nom-name`): a plain
%% name (non-empty, not `|`-led, no `|(`) as is, any other length-prefixed as `|<len>:<tname>`, so a printed dyn value
%% is identical in both engines.
% -spec xae_t18b_dyn_nom(string()) -> string().
xae_t18b_dyn_nom(Tname) ->
    case ((al_len(Tname) > 0) andalso
        (not (al_at(Tname, 0) =:= 124)) andalso
        (string_find(Tname, "|(", 0) < 0)) of
        true -> Tname;
        false -> ("|" ++ al_str(al_len(Tname)) ++ ":" ++ Tname)
    end.

%% Trait name of the tag text after `__struct_ dyn:` (`xae-t18b-dyn-nom` inverted).
% -spec xae_t18b_dyn_unnom(string()) -> string().
xae_t18b_dyn_unnom(S) ->
    C = case ((al_len(S) > 2) andalso (al_at(S, 0) =:= 124)) of
        true -> string_find(S, ":", 1);
        false -> -1
    end,
    N = case (C > 1) of
        true -> xae_parse_uint_loop(S, 1, C, 0);
        false -> -1
    end,
    case ((N >= 0) andalso (N =< al_wrap((al_len(S) - al_wrap((C + 1)))))) of
        true -> al_sub(S, al_wrap((C + 1)), al_wrap((C + al_wrap((1 + N)))));
        false -> S
    end.

%% Runtime guard for `"dyn:<tname>"`: plain vector of length `N + 2` with exact slot-0 tag
%% `|__struct_ dyn:<nom>|`, `<nom>` the `xae-t18b-dyn-nom` spelling of `tname`.
% -spec xae_t18b_dyn_ok_p(string(), any(), any()) -> boolean().
xae_t18b_dyn_ok_p(Pt, V, Smap) ->
    Tname = al_sub(Pt, 4, al_len(Pt)),
    Slots = xae_t18b_dyn_slots(Tname, Smap),
    Tag = al_sym(("__struct_ dyn:" ++ xae_t18b_dyn_nom(Tname))),
    case al_truthy(xae_plain_vec_p(V)) of
        true ->
            ((al_len(V) =:= al_wrap((xae_proper_list_len_loop(Slots, 0) + 2))) andalso
                (al_at(V, 0) =:= Tag));
        false -> nil
    end.

%% True when runtime value `v` is a plain vector carrying a `|__struct_ dyn:<trait>|` tag in slot 0.
% -spec xae_t18b_dyn_val_p(any()) -> boolean().
xae_t18b_dyn_val_p(V) ->
    case al_truthy(xae_plain_vec_p(V)) of
        true ->
            case (al_len(V) >= 2) of
                true ->
                    case is_atom(al_at(V, 0)) of
                        true ->
                            xae_str_pfx_p(string:lowercase(al_str(al_at(V, 0))), "__struct_ dyn:");
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Runtime dispatch for calling trait method `(tr, m)` on a `dyn` value `dval`.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_t18b_disp_dyn(any(), string(), string(), any(), any(), any(), integer()) -> any().
xae_t18b_disp_dyn(Dval, Tr, M, ArgVals, Smap, Genv, D) ->
    Tags = string:lowercase(al_str(al_at(Dval, 0))),
    DynTr = xae_t18b_dyn_unnom(al_sub(Tags, 14, al_len(Tags))),
    Sidx = xae_t18b_dyn_method_slot(DynTr, Tr, M, Smap),
    case (Sidx < 0) of
        true -> xae_raise(("Type error: type (dyn " ++ DynTr ++ ") does not implement trait " ++ Tr ++ " (calling trait method " ++ M ++ ")"));
        false -> case (al_wrap((2 + Sidx)) >= al_len(Dval)) of
            true -> xae_raise("Runtime type error");
            false -> xae_apply_tail_d(al_at(Dval, al_wrap((2 + Sidx))), ArgVals, Genv, D)
        end
    end.

%% Generates thunk parameter symbols `(_a1 _a2 ...)` for the `k` non-receiver parameters of a method.
% local
% -spec xae_t18b_thunk_arg_syms(integer(), integer(), any()) -> any().
xae_t18b_thunk_arg_syms(K, I, Acc) ->
    case (I > K) of
        true -> lists:reverse(Acc);
        false -> xae_t18b_thunk_arg_syms(K, al_wrap((I + 1)), al_cons(al_sym(("_a" ++ al_str(I))), Acc))
    end.

%% Generates a list of `k` zeros (unconstrained parameter guard slots for thunk extra args).
% local
% -spec xae_t18b_zero_list(integer(), any()) -> any().
xae_t18b_zero_list(K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xae_t18b_zero_list(al_wrap((K - 1)), al_cons(0, Acc))
    end.

%% Builds the interpreter closure thunks for every canonical DFS vtable slot of `(dyn tname)` on receiver `self-val`;
%% a non-empty `okey` (the static impl key of a newtype operand, T21A.6) replaces run-time impl resolution, and a slot
%% whose parameterized-impl method has a specialization in `ospecs` (xae-t21n-pack-slot-fn) calls it instead of the
%% generic impl method. Such a slot runs only the run-time element check of its check marker (xae-t21n-pack-slot-chk,
%% the positions bound to bare template variables): the static pass emits the specialization list only after checking
%% every constraint of the instantiation at the operand's static type (xae-t21n-chk-pack) at a closed binding or over
%% an erased element (xae-t21n-pack-tr-specs), while the erased value would show a run-time check only the newtype's
%% base type (wrongly rejecting `(pack-dyn W (list u))` for a `UserId` u when only `UserId`, not `i64`, implements W).
% local
% -spec xae_t18b_build_thunks(any(), string(), any(), any(), any(), string(), any(), any()) -> any().
xae_t18b_build_thunks(Slots, Tname, SelfVal, Smap, Genv, Okey, Ospecs, Acc) ->
    case (not (is_list(Slots) andalso Slots =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Sl = al_car(Slots),
            Otr = al_at(Sl, 0),
            Mnm = al_at(Sl, 1),
            Ar = al_at(Sl, 2),
            Rkey = case (Okey =:= "") of
                true -> xae_trait_resolve_val(Otr, SelfVal, Smap);
                false -> Okey
            end,
            Sfn = case ((Rkey =:= nil orelse Rkey =:= []) orelse (not (is_list(Ospecs) andalso Ospecs =/= []))) of
                true -> nil;
                false -> xae_t21n_pack_slot_fn(Ospecs, Otr, Rkey, Mnm)
            end,
            case (Rkey =:= nil orelse Rkey =:= []) of
                true -> xae_raise(("Type error: type " ++ xae_trait_val_tyname(SelfVal, Smap) ++ " does not implement trait " ++ Otr));
                false ->
                    _Pc = case (Sfn =:= nil orelse Sfn =:= []) of
                        true -> xae_trait_par_chk(Otr, Rkey, SelfVal, Smap);
                        false -> xae_t21n_pack_slot_chk(Ospecs, Otr, Rkey, SelfVal, Smap)
                    end,
                    Callee = case (Sfn =:= nil orelse Sfn =:= []) of
                        true -> xae_impl_fn_sym(Otr, Rkey, Mnm);
                        false -> Sfn
                    end,
                    Fn = maps:get(Callee, xae_genv_bindings(Genv), nil),
                    case (not al_truthy(functionp(Fn))) of
                        true -> xae_raise(("Type error: impl of trait " ++ Otr ++ " for type " ++ Rkey ++ " defines no method " ++ Mnm));
                        false ->
                            Extras = xae_t18b_thunk_arg_syms(al_wrap((Ar - 1)), 1, nil),
                            Params = al_cons('_d', Extras),
                            Body = [[Callee | al_cons(['__xae_b_vec-ref', '_d', 1], Extras)]],
                            Ptypes = al_cons(("dyn:" ++ Tname), xae_t18b_zero_list(al_wrap((Ar - 1)), nil)),
                            Clo = xae_make_clo_t(
                                Params,
                                Body,
                                nil,
                                Genv,
                                ("__xat_dyn_" ++ Tname ++ "_" ++ Rkey ++ "_" ++ Mnm),
                                nil,
                                nil,
                                nil,
                                Ptypes,
                                nil
                            ),
                            xae_t18b_build_thunks(al_cdr(Slots), Tname, SelfVal, Smap, Genv, Okey, Ospecs, al_cons(Clo, Acc))
                    end
            end
    end.

%% Runtime check on concrete impl effects and associated types at `pack-dyn` (catches top-level mismatches pre-call).
% local
% -spec xae_t18b_rt_chk_pack(string(), any(), any(), any(), any(), any(), string()) -> boolean().
xae_t18b_rt_chk_pack(Tname, Spec, Eargs, Abinds, SelfVal, Smap, Okey) ->
    Rkey = case (Okey =:= "") of
        true -> xae_trait_resolve_val(Tname, SelfVal, Smap);
        false -> Okey
    end,
    Eps = xae_t18b_trait_eps(Tname, Smap),
    Vars = xae_t18b_trait_vars(Tname, Smap),
    Padded = xae_t18b_pad_effs(Eargs, xae_proper_list_len_loop(Eps, 0)),
    Ierec = case (Rkey =:= nil orelse Rkey =:= []) of
        true -> nil;
        false -> maps:get(al_sym(("__impl_eff:" ++ Tname ++ ":" ++ Rkey)), Smap, nil)
    end,
    SpecStr = string:lowercase(xae_format_sexp([dyn, Spec])),
    case ((not (Ierec =:= nil orelse Ierec =:= [])) andalso (al_at(Ierec, 0) =:= conc)) of
        true -> xae_t18b_chk_pack_effs_loop(Eps, Vars, al_at(Ierec, 1), Padded, Tname, Rkey, SpecStr);
        false -> true
    end,
    case ((not (Rkey =:= nil orelse Rkey =:= [])) andalso (is_list(Abinds) andalso Abinds =/= [])) of
        true ->
            Amap = xae_t18b_all_dyn_assocs(Tname, Smap),
            xae_t18b_rt_chk_pack_assocs(Abinds, Amap, Tname, Rkey, SpecStr, Smap);
        false -> true
    end.

%% Checks concrete impl associated-type bindings against `abinds` at runtime `pack-dyn`.
% local
% -spec xae_t18b_rt_chk_pack_assocs(any(), any(), string(), string(), string(), any()) -> boolean().
xae_t18b_rt_chk_pack_assocs(Abinds, Amap, Tname, Rkey, SpecStr, Smap) ->
    case (not (is_list(Abinds) andalso Abinds =/= [])) of
        true -> true;
        false ->
            Anm = al_car(al_car(Abinds)),
            ReqTy = xae_expand_type(al_cdr(al_car(Abinds)), Smap, #{}, #{}, #{}),
            Otr = al_map_get_or(Amap, Anm, Tname),
            Ikey = xae_trait_resolve_name(Otr, Rkey, Smap),
            Im = case (Ikey =:= nil orelse Ikey =:= []) of
                true -> nil;
                false -> maps:get(al_sym(("__impl_at:" ++ Otr ++ ":" ++ Ikey)), Smap, nil)
            end,
            GotRaw = case (Im =:= nil orelse Im =:= []) of
                true -> nil;
                false -> maps:get(Anm, Im, nil)
            end,
            case ((not (GotRaw =:= nil orelse GotRaw =:= [])) andalso
                (not al_truthy(xae_t15_has_open_ty_p(GotRaw, #{}, Smap)))) of
                true ->
                    GotTy = xae_expand_type(GotRaw, Smap, #{}, #{}, #{}),
                    case (not (string:lowercase(xae_format_sexp(GotTy)) =:= string:lowercase(xae_format_sexp(ReqTy)))) of
                        true -> xae_raise(("Type error: pack-dyn: impl " ++ Tname ++ " for " ++ Rkey ++ " binds " ++ Anm ++ " to " ++ string:lowercase(xae_format_sexp(GotTy)) ++ ", but " ++ SpecStr ++ " requires " ++ string:lowercase(xae_format_sexp(ReqTy))));
                        false -> xae_t18b_rt_chk_pack_assocs(al_cdr(Abinds), Amap, Tname, Rkey, SpecStr, Smap)
                    end;
                false -> xae_t18b_rt_chk_pack_assocs(al_cdr(Abinds), Amap, Tname, Rkey, SpecStr, Smap)
            end
    end.

%% Evaluates `(pack-dyn dyn-spec expr)` into `#(|__struct_ dyn:<trait>| self th1 ... thN)`; the T21A.6 pass may
%% append an unforgeable impl-key marker for a newtype operand (`xae-t21n-pack-okey`).
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_t18b_eval_pack_dyn_d(any(), any(), any(), integer()) -> any().
xae_t18b_eval_pack_dyn_d(Args, Lenv, Genv, D) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        (al_null(al_cdr(al_cdr(Args))) orelse (not (xae_t21n_pack_okey(Args) =:= ""))))) of
        true -> xae_raise("Type error: pack-dyn expects (pack-dyn dyn-spec expr)");
        false ->
            Smap = xae_genv_structs(Genv),
            Spec = al_car(Args),
            Sp = xae_t18b_parse_dyn_spec(Spec),
            Tname = al_at(Sp, 0),
            Eargs = al_at(Sp, 1),
            Abinds = al_at(Sp, 2),
            _Os = xae_t18b_chk_object_safe(Tname, Smap),
            _Ab = xae_t18b_chk_dyn_assocs(Tname, Abinds, Smap),
            WantE = xae_proper_list_len_loop(xae_t18b_trait_eps(Tname, Smap), 0),
            case (xae_proper_list_len_loop(Eargs, 0) > WantE) of
                true -> xae_raise(("Type error: (dyn " ++ Tname ++ ") expects at most " ++ al_str(WantE) ++ " effect arguments"));
                false ->
                    {values, SelfVal, Ng1} = xae_eval_nt_d(al_car(al_cdr(Args)), Lenv, Genv, D),
                    Smap1 = xae_genv_structs(Ng1),
                    Slots = xae_t18b_dyn_slots(Tname, Smap1),
                    Okey = xae_t21n_pack_okey(Args),
                    Thunks = xae_t18b_build_thunks(Slots, Tname, SelfVal, Smap1, Ng1, Okey, xae_t21n_pack_ospecs(Args), nil),
                    _Rc = xae_t18b_rt_chk_pack(Tname, Spec, Eargs, Abinds, SelfVal, Smap1, Okey),
                    Tag = al_sym(("__struct_ dyn:" ++ xae_t18b_dyn_nom(Tname))),
                    {values, al_apply(vec, [Tag | al_cons(SelfVal, Thunks)]), Ng1}
            end
    end.

%% Checks impl effect list `got-nfs` against required `req-es` per effect parameter and variance for `pack-dyn`.
% local
% -spec xae_t18b_chk_pack_effs_loop(any(), any(), any(), any(), string(), string(), string()) -> boolean().
xae_t18b_chk_pack_effs_loop(Eps, Vars, GotNfs, ReqEs, Tname, Cstr, SpecStr) ->
    case ((not (is_list(Eps) andalso Eps =/= [])) orelse (not (is_list(ReqEs) andalso ReqEs =/= []))) of
        true -> true;
        false ->
            Ep = al_car(Eps),
            V = case (is_list(Vars) andalso Vars =/= []) of
                true -> al_car(Vars);
                false -> inv
            end,
            Gnf = case (is_list(GotNfs) andalso GotNfs =/= []) of
                true -> al_car(GotNfs);
                false -> nil
            end,
            Rnf = xae_t18b_norm_eff(al_car(ReqEs), #{}),
            case (al_truthy(xae_t18b_nf_has_var_p(Gnf)) orelse
                al_truthy(xae_t18b_nf_has_var_p(Rnf)) orelse
                al_truthy(xae_t18b_eff_var_ok_p(Gnf, Rnf, V))) of
                true ->
                    xae_t18b_chk_pack_effs_loop(
                        al_cdr(Eps),
                        case (is_list(Vars) andalso Vars =/= []) of
                            true -> al_cdr(Vars);
                            false -> nil
                        end,
                        case (is_list(GotNfs) andalso GotNfs =/= []) of
                            true -> al_cdr(GotNfs);
                            false -> nil
                        end,
                        al_cdr(ReqEs),
                        Tname,
                        Cstr,
                        SpecStr
                    );
                false -> xae_raise(("Type error: pack-dyn: impl " ++ Tname ++ " for " ++ Cstr ++ " has effects " ++ xae_t18b_fmt_eff(Gnf) ++ " incompatible with " ++ SpecStr ++ " (" ++ xae_t18b_var_name(V) ++ " effect parameter " ++ Ep ++ ")"))
            end
    end.

%% Checks impl effect list `got-nfs` against required `req-es` for a `:where` call constraint (Section 3.2 rule 12).
% local
% -spec xae_t18b_chk_where_effs_loop(any(), any(), any(), any(), string(), string(), string()) -> boolean().
xae_t18b_chk_where_effs_loop(Eps, Vars, GotNfs, ReqEs, Tname, Cstr, Fnm) ->
    case ((not (is_list(Eps) andalso Eps =/= [])) orelse (not (is_list(ReqEs) andalso ReqEs =/= []))) of
        true -> true;
        false ->
            Ep = al_car(Eps),
            V = case (is_list(Vars) andalso Vars =/= []) of
                true -> al_car(Vars);
                false -> inv
            end,
            Gnf = case (is_list(GotNfs) andalso GotNfs =/= []) of
                true -> al_car(GotNfs);
                false -> nil
            end,
            Rnf = xae_t18b_norm_eff(al_car(ReqEs), #{}),
            case (al_truthy(xae_t18b_nf_has_var_p(Gnf)) orelse
                al_truthy(xae_t18b_nf_has_var_p(Rnf)) orelse
                al_truthy(xae_t18b_eff_var_ok_p(Gnf, Rnf, V))) of
                true ->
                    xae_t18b_chk_where_effs_loop(
                        al_cdr(Eps),
                        case (is_list(Vars) andalso Vars =/= []) of
                            true -> al_cdr(Vars);
                            false -> nil
                        end,
                        case (is_list(GotNfs) andalso GotNfs =/= []) of
                            true -> al_cdr(GotNfs);
                            false -> nil
                        end,
                        al_cdr(ReqEs),
                        Tname,
                        Cstr,
                        Fnm
                    );
                false -> xae_raise(("Type error: impl " ++ Tname ++ " for " ++ Cstr ++ " has effects " ++ xae_t18b_fmt_eff(Gnf) ++ " incompatible with " ++ xae_t18b_fmt_eff(Rnf) ++ " required by " ++ Fnm ++ " (" ++ xae_t18b_var_name(V) ++ " effect parameter " ++ Ep ++ ")"))
            end
    end.

%% Matches concrete raw type `cty` against a single impl pattern `pat`, returning `(values ok binds)`.
% local
xae_t18b_match_pat(Pat, Cty, Binds) ->
    K = al_at(Pat, 0),
    case (K =:= var) of
        true -> {values, true, al_put(Binds, al_at(Pat, 1), Cty)};
        false -> case (K =:= conc) of
            true -> case (is_atom(Cty) andalso
                (not (Cty =:= nil orelse Cty =:= [])) andalso
                (string:lowercase(al_str(Cty)) =:= al_at(Pat, 1))) of
                true -> {values, true, Binds};
                false -> {values, nil, Binds}
            end;
            false -> case (K =:= ctor) of
                true -> case ((is_list(Cty) andalso Cty =/= []) andalso
                    is_atom(al_car(Cty)) andalso
                    (not al_null(al_car(Cty))) andalso
                    (string:lowercase(al_str(al_car(Cty))) =:= al_at(Pat, 1)) andalso
                    (xae_proper_list_len_loop(al_cdr(Cty), 0) =:= xae_proper_list_len_loop(al_at(Pat, 2), 0))) of
                    true -> {values, true, xae_t18b_zip_binds(al_at(Pat, 2), al_cdr(Cty), Binds)};
                    false -> {values, nil, Binds}
                end;
                false -> {values, nil, Binds}
            end
        end
    end.

%% Binds each pattern variable name in `vars` to the corresponding concrete type argument in `args`.
xae_t18b_zip_binds(Vars, Args, Binds) ->
    case ((not (is_list(Vars) andalso Vars =/= [])) orelse (not (is_list(Args) andalso Args =/= []))) of
        true -> Binds;
        false -> xae_t18b_zip_binds(al_cdr(Vars), al_cdr(Args), al_put(Binds, al_car(Vars), al_car(Args)))
    end.

%% Matches a tuple of concrete types `ctys` against pattern tuple `pats`.
% local
xae_t18b_match_pats(Pats, Ctys, Binds) ->
    case ((Pats =:= nil orelse Pats =:= []) andalso (Ctys =:= nil orelse Ctys =:= [])) of
        true -> {values, true, Binds};
        false -> case ((Pats =:= nil orelse Pats =:= []) orelse (Ctys =:= nil orelse Ctys =:= [])) of
            true -> {values, nil, Binds};
            false -> {values, Ok, B1} = xae_t18b_match_pat(al_car(Pats), al_car(Ctys), Binds),
            case al_truthy(Ok) of
                true -> xae_t18b_match_pats(al_cdr(Pats), al_cdr(Ctys), B1);
                false -> {values, nil, Binds}
            end
        end
    end.

%% Finds the matching registered impl entry `(values key binds abinds)` for `(tname, ctys)` in `smap`.
% local
% -spec xae_t18b_find_impl_entry(string(), any(), any()) -> any().
xae_t18b_find_impl_entry(Tname, Ctys, Smap) ->
    Hit = xae_t18b_find_in_pats(al_map_get_or(Smap, al_sym(("__impl_pats:" ++ Tname)), nil), Ctys),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> Hit;
        false -> case ((is_list(Ctys) andalso Ctys =/= []) andalso
            al_null(al_cdr(Ctys)) andalso
            is_atom(al_car(Ctys)) andalso
            (not al_null(al_car(Ctys)))) of
            true -> Rk = xae_trait_resolve_name(Tname, string:lowercase(al_str(al_car(Ctys))), Smap),
            case (Rk =:= nil orelse Rk =:= []) of
                true -> nil;
                false -> al_vec([Rk, #{}, al_map_get_or(Smap, al_sym(("__impl_at:" ++ Tname ++ ":" ++ Rk)), #{})])
            end;
            false -> case ((is_list(Ctys) andalso Ctys =/= []) andalso
                al_null(al_cdr(Ctys)) andalso
                al_pairp(al_car(Ctys)) andalso
                is_atom(al_car(al_car(Ctys)))) of
                true -> Hd = string:lowercase(al_str(al_car(al_car(Ctys)))),
                Rk_1 = xae_trait_resolve_name(Tname, Hd, Smap),
                case (Rk_1 =:= nil orelse Rk_1 =:= []) of
                    true -> nil;
                    false -> al_vec([Rk_1, #{}, al_map_get_or(Smap, al_sym(("__impl_at:" ++ Tname ++ ":" ++ Rk_1)), #{})])
                end;
                false -> nil
            end
        end
    end.

%% Scans `__impl_pats` entries for one matching `ctys`, returning `#(key binds abinds)` or nil.
% local
xae_t18b_find_in_pats(Entries, Ctys) ->
    case (not (is_list(Entries) andalso Entries =/= [])) of
        true -> nil;
        false ->
            E = al_car(Entries),
            {values, Ok, B} = xae_t18b_match_pats(al_at(E, 1), Ctys, #{}),
            case al_truthy(Ok) of
                true -> al_vec([al_at(E, 0), B, al_at(E, 3)]);
                false -> xae_t18b_find_in_pats(al_cdr(Entries), Ctys)
            end
    end.

%% Resolves `Eff(tname, ctys)` as `(t . norm-eff-list)` when an impl matches, or `nil` when no impl exists.
% -spec xae_t18b_eff_of(string(), any(), any(), integer()) -> any().
xae_t18b_eff_of(Tname, Ctys, Smap, Depth) ->
    case (Depth > 16) of
        true -> nil;
        false ->
            Hit = xae_t18b_find_impl_entry(Tname, Ctys, Smap),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> nil;
                false ->
                    Key = al_at(Hit, 0),
                    Tbinds = al_at(Hit, 1),
                    Ierec = maps:get(al_sym(("__impl_eff:" ++ Tname ++ ":" ++ Key)), Smap, nil),
                    Want = xae_proper_list_len_loop(xae_t18b_trait_eps(Tname, Smap), 0),
                    case (Ierec =:= nil orelse Ierec =:= []) of
                        true -> al_cons(true, xae_t18b_empty_eff_lists(Want, nil));
                        false -> case (al_at(Ierec, 0) =:= conc) of
                            true -> al_cons(true, al_at(Ierec, 1));
                            false -> Wcons = al_at(Ierec, 3),
                            RawEa = al_at(Ierec, 4),
                            Esub = xae_t18b_solve_par_esub(Wcons, Tbinds, Smap, al_wrap((Depth + 1)), #{}),
                            al_cons(true, xae_t18b_eval_eff_list(RawEa, Esub, nil))
                        end
                    end
            end
    end.

%% Builds a list of `n` empty (`!pure`) normalized effect lists.
% local
% -spec xae_t18b_empty_eff_lists(integer(), any()) -> any().
xae_t18b_empty_eff_lists(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xae_t18b_empty_eff_lists(al_wrap((N - 1)), al_cons(nil, Acc))
    end.

%% Evaluates each effect argument in `eargs` under `esub` into normalized cap lists.
% local
xae_t18b_eval_eff_list(Eargs, Esub, Acc) ->
    case (not (is_list(Eargs) andalso Eargs =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_t18b_eval_eff_list(al_cdr(Eargs), Esub, al_cons(xae_t18b_norm_eff(al_car(Eargs), Esub), Acc))
    end.

%% Solves determined effect parameters of a parameterized impl from its `:where` constraints via `xae-t18b-eff-of`.
% local
% -spec xae_t18b_solve_par_esub(any(), any(), any(), integer(), any()) -> any().
xae_t18b_solve_par_esub(Wcons, Tbinds, Smap, Depth, Acc) ->
    case (not (is_list(Wcons) andalso Wcons =/= [])) of
        true -> Acc;
        false ->
            C = al_car(Wcons),
            case (not (al_at(C, 0) =:= trait)) of
                true -> xae_t18b_solve_par_esub(al_cdr(Wcons), Tbinds, Smap, Depth, Acc);
                false ->
                    {values, Targs, Eargs, _B} = xae_t18b_split_eff_args(al_at(C, 2)),
                    Tr = al_at(C, 1),
                    SubTargs = xae_t15_subst_many_list(Targs, Tbinds, nil),
                    Effs = xae_t18b_eff_of(Tr, SubTargs, Smap, Depth),
                    xae_t18b_solve_par_esub(
                        al_cdr(Wcons),
                        Tbinds,
                        Smap,
                        Depth,
                        case (Effs =:= nil orelse Effs =:= []) of
                            true -> Acc;
                            false -> xae_t18b_bind_eff_vars(Eargs, al_cdr(Effs), Acc)
                        end
                    )
            end
    end.

%% Unions resolved effect lists into `acc` for each bare effect variable in `eargs`.
% local
xae_t18b_bind_eff_vars(Eargs, Effs, Acc) ->
    case ((not (is_list(Eargs) andalso Eargs =/= [])) orelse (not (is_list(Effs) andalso Effs =/= []))) of
        true -> Acc;
        false ->
            Ea = al_car(Eargs),
            xae_t18b_bind_eff_vars(
                al_cdr(Eargs),
                al_cdr(Effs),
                case al_truthy(xae_t18b_eff_atom_p(Ea)) of
                    true ->
                        Low = string:lowercase(al_str(Ea)),
                        Base = al_sub(Low, 1, al_len(Low)),
                        case ((Base =:= "pure") orelse al_truthy(xae_cap_name_valid_p(Base))) of
                            true -> Acc;
                            false -> al_put(Acc, Low, xae_t18b_insert_all(al_car(Effs), al_map_get_or(Acc, Low, nil)))
                        end;
                    false -> Acc
                end
            )
    end.

%% Audits a parameterized or plain `impl` during `xae-xat-audit-top-form`, passing the impl's `effset` to its methods.
% -spec xae_t18b_audit_top_impl(any(), any()) -> boolean().
xae_t18b_audit_top_impl(Args, Smap) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> true;
        false ->
            Isp = case al_truthy(xae_t15_impl_par_form_p(Args)) of
                true ->
                    (not al_truthy(xae_impl_plain_hdr_p(al_car(Args), Smap)));
                false -> nil
            end,
            Items = case al_truthy(Isp) of
                true -> al_cdr(al_cdr(Args));
                false -> al_cdr(Args)
            end,
            case al_truthy(Isp) of
                true ->
                    {values, _Tps, Eps, _Cns, _Wc} = xae_parse_fn_tparams_loop(al_car(Args), "impl", #{}, nil, nil, nil),
                    xae_t18b_audit_impl_defs(Items, xae_tparam_set(Eps, #{}), Smap);
                false -> xae_t18b_audit_impl_defs(Items, #{}, Smap)
            end
    end.

%% Audits each `(def ...)` inside an impl using the enclosing impl's `effset`.
% local
% -spec xae_t18b_audit_impl_defs(any(), any(), any()) -> boolean().
xae_t18b_audit_impl_defs(Dfs, Effset, Smap) ->
    case (not (is_list(Dfs) andalso Dfs =/= [])) of
        true -> true;
        false ->
            D = al_car(Dfs),
            case ((is_list(D) andalso D =/= []) andalso
                al_truthy(xae_impl_def_head_p(al_car(D))) andalso
                al_pairp(al_cdr(D)) andalso
                al_pairp(al_cdr(al_cdr(D))) andalso
                al_pairp(al_cdr(al_cdr(al_cdr(D))))) of
                true ->
                    Dargs = al_cdr(D),
                    Params = al_car(al_cdr(Dargs)),
                    Tpset = xae_implicit_tpset(Smap),
                    After = al_cdr(al_cdr(Dargs)),
                    HasRet = xae_return_arrow_p(After),
                    Rpair = case al_truthy(HasRet) of
                        true -> xae_split_ret_refinement(al_car(al_cdr(After)), Smap, Tpset);
                        false -> [nil]
                    end,
                    Rty = case al_truthy(HasRet) of
                        true -> xae_xat_decl_tyname(al_car(Rpair), Tpset, Smap);
                        false -> ""
                    end,
                    After1 = case al_truthy(HasRet) of
                        true -> al_cdr(al_cdr(After));
                        false -> After
                    end,
                    Rem = xae_split_defun_cap(After1, Effset),
                    Cinfo = xae_split_contracts_loop(Rem, nil, nil, nil),
                    Reqs = (xae_xat_param_preds(Params, nil) ++ al_at(Cinfo, 0)),
                    Ens = case al_null(al_cdr(Rpair)) of
                        true -> al_at(Cinfo, 1);
                        false -> al_cons(al_cdr(Rpair), al_at(Cinfo, 1))
                    end,
                    Sh0 = xae_xat_shadow_params(Params, #{}, Tpset, Smap),
                    xae_xat_audit_def_parts(al_at(Cinfo, 3), Reqs, Ens, al_at(Cinfo, 2), Sh0, Rty, Smap, true);
                false -> true
            end,
            xae_t18b_audit_impl_defs(al_cdr(Dfs), Effset, Smap)
    end.

%% Fast-path gate: true only when the program mentions `dyn`, `pack-dyn`, or any effect-parameterized trait.
% local
% -spec xae_t18b_prog_needs_audit_p(any(), any()) -> boolean().
xae_t18b_prog_needs_audit_p(Forms, Smap) ->
    case xae_t18b_smap_has_eff_trait_p(maps:keys(Smap)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xae_t18b_forms_mention_dyn_p(Forms)
    end.

%% Checks whether `smap` holds any `__trait_eff:*` key.
% local
% -spec xae_t18b_smap_has_eff_trait_p(any()) -> boolean().
xae_t18b_smap_has_eff_trait_p(Ks) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> nil;
        false -> case al_truthy(xae_str_pfx_p(al_str(al_car(Ks)), "__trait_eff:")) of
            true -> true;
            false -> xae_t18b_smap_has_eff_trait_p(al_cdr(Ks))
        end
    end.

%% Scans forms for any `dyn`, `pack-dyn`, or `|__struct_ dyn:...|` symbol (inside pairs or vectors).
% local
% -spec xae_t18b_forms_mention_dyn_p(any()) -> boolean().
xae_t18b_forms_mention_dyn_p(X) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
        true -> Low = string:lowercase(al_str(X)),
        case (Low =:= "dyn") of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case (Low =:= "pack-dyn") of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        xae_str_pfx_p(Low, "__struct_ dyn:")
                end
        end;
        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
            true -> xae_t18b_vec_mention_dyn_p(X, 0, al_len(X));
            false -> case (is_list(X) andalso X =/= []) of
                true -> case (is_atom(al_car(X)) andalso
                    (not al_null(al_car(X))) andalso
                    al_truthy(begin
                        H = string:lowercase(al_str(al_car(X))),
                        ((H =:= "quote") orelse (H =:= "quasiquote"))
                    end)) of
                    true -> xae_t18b_has_forged_dyn_p(al_cdr(X));
                    false ->
                        case xae_t18b_forms_mention_dyn_p(al_car(X)) of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                xae_t18b_forms_mention_dyn_p(al_cdr(X))
                        end
                end;
                false -> nil
            end
        end
    end.

%% Scans vector elements for `dyn`, `pack-dyn`, or `|__struct_ dyn:...|`.
% local
% -spec xae_t18b_vec_mention_dyn_p(any(), integer(), integer()) -> boolean().
xae_t18b_vec_mention_dyn_p(V, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xae_t18b_forms_mention_dyn_p(al_at(V, I))) of
            true -> true;
            false -> xae_t18b_vec_mention_dyn_p(V, al_wrap((I + 1)), N)
        end
    end.

%% True when `x` (symbol, vector, or pair tree) contains a forged `|__struct_ dyn:...|` tag symbol.
% -spec xae_t18b_has_forged_dyn_p(any()) -> boolean().
xae_t18b_has_forged_dyn_p(X) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
        true -> xae_str_pfx_p(string:lowercase(al_str(X)), "__struct_ dyn:");
        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
            true -> xae_t18b_vec_forged_dyn_p(X, 0, al_len(X));
            false -> case (is_list(X) andalso X =/= []) of
                true -> case xae_t18b_has_forged_dyn_p(al_car(X)) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xae_t18b_has_forged_dyn_p(al_cdr(X))
                end;
                false -> nil
            end
        end
    end.

%% Scans vector elements for a forged `|__struct_ dyn:...|` tag symbol.
% local
% -spec xae_t18b_vec_forged_dyn_p(any(), integer(), integer()) -> boolean().
xae_t18b_vec_forged_dyn_p(V, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xae_t18b_has_forged_dyn_p(al_at(V, I))) of
            true -> true;
            false -> xae_t18b_vec_forged_dyn_p(V, al_wrap((I + 1)), N)
        end
    end.

%% Collects function signatures, struct constructors/accessors, and ADT constructors into `#(smap fsigs sctors saccs)`.
% local
xae_t18b_collect_ctx(Forms, Smap) ->
    xae_t18b_collect_ctx_loop(Forms, Smap, #{}, #{}, #{}).

%% Spine loop populating static audit context maps from top-level forms.
% local
xae_t18b_collect_ctx_loop(Forms, Smap, Fsigs, Sctors, Saccs) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> al_vec([Smap, Fsigs, Sctors, Saccs, nil]);
        false ->
            F = al_car(Forms),
            H = case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F)))) of
                true -> string:lowercase(al_str(al_car(F)));
                false -> ""
            end,
            case (H =:= "progn") of
                true -> xae_t18b_collect_ctx_loop((al_cdr(F) ++ al_cdr(Forms)), Smap, Fsigs, Sctors, Saccs);
                false -> case (((H =:= "struct") orelse (H =:= "defstruct")) andalso al_pairp(al_cdr(F))) of
                    true -> Hi = xae_parse_type_hdr(al_car(al_cdr(F)), "Struct error"),
                    Sn = al_at(Hi, 0),
                    Tps = al_at(Hi, 2),
                    Mp = xae_split_mod_prefix(Sn),
                    Mk = (al_car(Mp) ++ "make-" ++ al_cdr(Mp)),
                    Rfs = xae_defstruct_raw_fields(al_cdr(al_cdr(F)), xae_tparam_set(Tps, #{}), Smap),
                    Ftys = xae_t18b_struct_ftys(Rfs, nil),
                    Sa2 = xae_t18b_add_struct_accs(Sn, Tps, Rfs, Saccs),
                    xae_t18b_collect_ctx_loop(
                        al_cdr(Forms),
                        Smap,
                        Fsigs,
                        al_put(Sctors, Mk, al_vec([Sn, Tps, Ftys])),
                        Sa2
                    );
                    false -> case ((H =:= "data") andalso al_pairp(al_cdr(F))) of
                        true -> Hi_1 = xae_parse_type_hdr(al_car(al_cdr(F)), "Data error"),
                        Dn = al_at(Hi_1, 0),
                        Tps_1 = al_at(Hi_1, 2),
                        Sc2 = xae_t18b_add_data_ctors(al_cdr(al_cdr(F)), Dn, Tps_1, Sctors),
                        xae_t18b_collect_ctx_loop(al_cdr(Forms), Smap, Fsigs, Sc2, Saccs);
                        false -> case (al_truthy(xae_impl_def_head_p(
                                case (is_list(F) andalso F =/= []) of
                                    true -> al_car(F);
                                    false -> nil
                                end
                            )) andalso
                            al_pairp(al_cdr(F)) andalso
                            al_pairp(al_cdr(al_cdr(F)))) of
                            true -> Hi_2 = xae_parse_fn_hdr(al_car(al_cdr(F))),
                            Fnm = string:lowercase(al_str(al_at(Hi_2, 0))),
                            Ptys = xae_t15_param_tys(al_nth(2, F), nil),
                            After = al_cdr(al_cdr(al_cdr(F))),
                            Rty = case al_truthy(xae_return_arrow_p(After)) of
                                true -> al_car(al_cdr(After));
                                false -> nil
                            end,
                            xae_t18b_collect_ctx_loop(
                                al_cdr(Forms),
                                Smap,
                                al_put(Fsigs, Fnm, al_vec([
                                    Fnm,
                                    al_at(Hi_2, 1),
                                    al_at(Hi_2, 3),
                                    Ptys,
                                    Rty,
                                    al_at(Hi_2, 5),
                                    al_vec_get_or(Hi_2, 6, nil)
                                ])),
                                Sctors,
                                Saccs
                            );
                            false -> xae_t18b_collect_ctx_loop(al_cdr(Forms), Smap, Fsigs, Sctors, Saccs)
                        end
                    end
                end
            end
    end.

%% Extracts raw field types (defaulting untyped fields to `nil`) from normalized struct raw fields.
% local
xae_t18b_struct_ftys(Rfs, Acc) ->
    case (not (is_list(Rfs) andalso Rfs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Rfs),
            xae_t18b_struct_ftys(
                al_cdr(Rfs),
                al_cons(case ((is_list(F) andalso F =/= []) andalso al_pairp(al_cdr(F))) of
                    true -> al_car(al_cdr(F));
                    false -> nil
                end, Acc)
            )
    end.

%% Registers struct field accessors `<sn>-<field>` -> `#(sn tps fty)` in `saccs`.
% local
% -spec xae_t18b_add_struct_accs(string(), any(), any(), any()) -> any().
xae_t18b_add_struct_accs(Sn, Tps, Rfs, Acc) ->
    case (not (is_list(Rfs) andalso Rfs =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Rfs),
            Fnm = case (is_list(F) andalso F =/= []) of
                true -> string:lowercase(al_str(al_car(F)));
                false -> string:lowercase(al_str(F))
            end,
            Fty = case ((is_list(F) andalso F =/= []) andalso al_pairp(al_cdr(F))) of
                true -> al_car(al_cdr(F));
                false -> nil
            end,
            xae_t18b_add_struct_accs(
                Sn,
                Tps,
                al_cdr(Rfs),
                case (Fty =:= nil orelse Fty =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, (Sn ++ "-" ++ Fnm), al_vec([Sn, Tps, Fty]))
                end
            )
    end.

%% Registers ADT variant constructors into `sctors`.
% local
% -spec xae_t18b_add_data_ctors(any(), string(), any(), any()) -> any().
xae_t18b_add_data_ctors(Vs, Dn, Tps, Acc) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Acc;
        false ->
            V = al_car(Vs),
            case (is_atom(V) andalso (not (V =:= nil orelse V =:= []))) of
                true -> xae_t18b_add_data_ctors(
                    al_cdr(Vs),
                    Dn,
                    Tps,
                    al_put(Acc, string:lowercase(al_str(V)), al_vec([Dn, Tps, nil]))
                );
                false -> case ((is_list(V) andalso V =/= []) andalso is_atom(al_car(V)) andalso (not al_null(al_car(V)))) of
                    true -> Ftys = xae_t18b_struct_ftys(al_cdr(V), nil),
                    xae_t18b_add_data_ctors(
                        al_cdr(Vs),
                        Dn,
                        Tps,
                        al_put(Acc, string:lowercase(al_str(al_car(V))), al_vec([Dn, Tps, Ftys]))
                    );
                    false -> xae_t18b_add_data_ctors(al_cdr(Vs), Dn, Tps, Acc)
                end
            end
    end.

%% Walks any surface type expression and validates every nested `(dyn ...)` against loaded traits in `smap`.
% local
% -spec xae_t18b_audit_ty_expr(any(), any(), any(), any()) -> boolean().
xae_t18b_audit_ty_expr(Texpr, Smap, Tpset, Effset) ->
    case (not (is_list(Texpr) andalso Texpr =/= [])) of
        true -> true;
        false -> case al_truthy(xae_t18b_dyn_form_p(Texpr)) of
            true -> xae_t18b_validate_dyn_type(al_cdr(Texpr), Smap, Tpset, Effset),
            Sp = xae_t18b_try_parse_dyn_spec(al_car(al_cdr(Texpr))),
            case (Sp =:= nil orelse Sp =:= []) of
                true -> true;
                false -> xae_t18b_audit_abind_tys(al_at(Sp, 2), Smap, Tpset, Effset)
            end;
            false -> case al_truthy(xae_t12_quote_type_p(Texpr)) of
                true -> true;
                false -> xae_t18b_audit_ty_list(Texpr, Smap, Tpset, Effset)
            end
        end
    end.

%% Walks a list of type subexpressions checking nested `(dyn ...)` forms.
% local
% -spec xae_t18b_audit_ty_list(any(), any(), any(), any()) -> boolean().
xae_t18b_audit_ty_list(Xs, Smap, Tpset, Effset) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> true;
        false ->
            xae_t18b_audit_ty_expr(al_car(Xs), Smap, Tpset, Effset),
            xae_t18b_audit_ty_list(al_cdr(Xs), Smap, Tpset, Effset)
    end.

%% Walks bound types in `abinds` for nested `(dyn ...)` checks.
% local
% -spec xae_t18b_audit_abind_tys(any(), any(), any(), any()) -> boolean().
xae_t18b_audit_abind_tys(Abinds, Smap, Tpset, Effset) ->
    case (not (is_list(Abinds) andalso Abinds =/= [])) of
        true -> true;
        false ->
            xae_t18b_audit_ty_expr(al_cdr(al_car(Abinds)), Smap, Tpset, Effset),
            xae_t18b_audit_abind_tys(al_cdr(Abinds), Smap, Tpset, Effset)
    end.

%% Infers a conservative raw surface type for expression `e` under `env`, `tpset`, and audit `ctx`.
xae_t18b_infer_ty(E, Env, Tpset, Ctx) ->
    case (E =:= nil orelse E =:= []) of
        true -> nil;
        false -> case (E =:= true) of
            true -> bool;
            false -> case is_list(E) of
                true -> str;
                false -> case is_float(E) of
                    true -> f64;
                    false -> case is_number(E) of
                        true -> case al_truthy(xae_fix61p(E)) of
                            true -> i64;
                            false -> int
                        end;
                        false -> case is_atom(E) of
                            true -> al_map_get_or(Env, string:lowercase(al_str(E)), nil);
                            false -> case ((is_list(E) andalso E =/= []) andalso
                                al_truthy(xae_case_proper_p(E)) andalso
                                is_atom(al_car(E)) andalso
                                (not al_null(al_car(E)))) of
                                true -> xae_t18b_infer_call(string:lowercase(al_str(al_car(E))), al_cdr(E), Env, Tpset, Ctx);
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Joins two branch types, preserving an `(or ...)` union whenever either branch carries a `(dyn Trait)` type so
%% opacity checks still see dyn values flowing through mixed-type conditionals.
% local
xae_t18b_join_dyn(T1, T2, Smap, Tpset) ->
    case ((not (T1 =:= nil orelse T1 =:= [])) andalso
        (not (T2 =:= nil orelse T2 =:= [])) andalso
        (string:lowercase(xae_format_sexp(T1)) =:= string:lowercase(xae_format_sexp(T2)))) of
        true -> T1;
        false -> case ((not al_null(xae_t18b_dyn_trait_in(T1, Smap, Tpset, 0))) orelse
            (not al_null(xae_t18b_dyn_trait_in(T2, Smap, Tpset, 0)))) of
            true -> [
                'or',
                case (T1 =:= nil orelse T1 =:= []) of
                    true -> any;
                    false -> T1
                end,
                case (T2 =:= nil orelse T2 =:= []) of
                    true -> any;
                    false -> T2
                end
            ];
            false -> nil
        end
    end.

%% Infers the shared raw surface type of an exhaustive `cond` under `xae-t18b-infer-ty`, keeping dyn unions.
% local
xae_t18b_infer_cond(Cls, Env, Tpset, Ctx, First) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> nil;
        false ->
            Cl = al_car(Cls),
            Rem = al_cdr(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xae_case_proper_p(Cl)) andalso
                al_pairp(al_cdr(Cl)))) of
                true -> nil;
                false ->
                    Ty = xae_t18b_infer_seq(al_cdr(Cl), Env, Tpset, Ctx),
                    Acc = case (First =:= nil orelse First =:= []) of
                        true -> Ty;
                        false -> xae_t18b_join_dyn(First, Ty, al_at(Ctx, 0), Tpset)
                    end,
                    case (Acc =:= nil orelse Acc =:= []) of
                        true -> nil;
                        false -> case (Rem =:= nil orelse Rem =:= []) of
                            true -> case (is_atom(al_car(Cl)) andalso
                                (not al_null(al_car(Cl))) andalso
                                al_truthy(begin
                                    S = string:lowercase(al_str(al_car(Cl))),
                                    (((S =:= "t") orelse (S =:= "else")) andalso (not maps:is_key(S, Env)))
                                end)) of
                                true -> Acc;
                                false -> case (not al_null(xae_t18b_dyn_trait_in(Acc, al_at(Ctx, 0), Tpset, 0))) of
                                    true -> ['?', Acc];
                                    false -> nil
                                end
                            end;
                            false -> xae_t18b_infer_cond(Rem, Env, Tpset, Ctx, Acc)
                        end
                    end
            end
    end.

%% Infers the shared raw surface type of a `match` under `xae-t18b-infer-ty`, keeping dyn unions.
% local
xae_t18b_infer_match(Cls, Env, Tpset, Ctx, First) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> First;
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xae_case_proper_p(Cl)) andalso
                al_pairp(al_cdr(Cl)))) of
                true -> nil;
                false ->
                    Env2 = xae_t18b_shadow_pat(al_car(Cl), Env),
                    Rest = al_cdr(Cl),
                    Body = case ((is_list(Rest) andalso Rest =/= []) andalso
                        is_atom(al_car(Rest)) andalso
                        (not al_null(al_car(Rest))) andalso
                        (string:lowercase(al_str(al_car(Rest))) =:= ":when") andalso
                        al_pairp(al_cdr(Rest))) of
                        true -> al_cdr(al_cdr(Rest));
                        false -> Rest
                    end,
                    Ty = xae_t18b_infer_seq(Body, Env2, Tpset, Ctx),
                    Acc = case (First =:= nil orelse First =:= []) of
                        true -> Ty;
                        false -> xae_t18b_join_dyn(First, Ty, al_at(Ctx, 0), Tpset)
                    end,
                    case (Acc =:= nil orelse Acc =:= []) of
                        true -> nil;
                        false -> xae_t18b_infer_match(al_cdr(Cls), Env, Tpset, Ctx, Acc)
                    end
            end
    end.

%% Infers the joined raw surface type of a `case` form under `xae-t18b-infer-ty`, keeping dyn unions.
% local
xae_t18b_infer_case(Cls, Env, Tpset, Ctx, First) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> First;
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xae_case_proper_p(Cl)) andalso
                al_pairp(al_cdr(Cl)))) of
                true -> nil;
                false ->
                    Ty = xae_t18b_infer_seq(al_cdr(Cl), Env, Tpset, Ctx),
                    Acc = case (First =:= nil orelse First =:= []) of
                        true -> Ty;
                        false -> xae_t18b_join_dyn(First, Ty, al_at(Ctx, 0), Tpset)
                    end,
                    case (Acc =:= nil orelse Acc =:= []) of
                        true -> nil;
                        false -> xae_t18b_infer_case(al_cdr(Cls), Env, Tpset, Ctx, Acc)
                    end
            end
    end.

%% Infers the raw surface type of a call or special form for `pack-dyn` and `:where` auditing.
% local
% -spec xae_t18b_infer_call(string(), any(), any(), any(), any()) -> any().
xae_t18b_infer_call(H, Args, Env, Tpset, Ctx) ->
    Smap = al_at(Ctx, 0),
    case (H =:= "quote") of
        true -> case (not (is_list(Args) andalso Args =/= [])) of
            true -> nil;
            false -> case (al_car(Args) =:= true) of
                true -> bool;
                false -> case (is_atom(al_car(Args)) andalso (not al_null(al_car(Args)))) of
                    true -> sym;
                    false -> case is_float(al_car(Args)) of
                        true -> f64;
                        false -> case is_list(al_car(Args)) of
                            true -> str;
                            false -> case (is_number(al_car(Args)) andalso al_truthy(xae_fix61p(al_car(Args)))) of
                                true -> i64;
                                false -> nil
                            end
                        end
                    end
                end
            end
        end;
        false -> case ((H =:= "pack-dyn") andalso (is_list(Args) andalso Args =/= [])) of
            true -> [dyn, al_car(Args)];
            false -> case ((H =:= "let") orelse (H =:= "let*") orelse (H =:= "par-let")) of
                true -> case (is_list(Args) andalso Args =/= []) of
                    true ->
                        xae_t18b_infer_seq(
                            al_cdr(Args),
                            xae_t18b_bind_let_env(al_car(Args), Env, Env, (H =:= "let*"), Tpset, Ctx),
                            Tpset,
                            Ctx
                        );
                    false -> nil
                end;
                false -> case ((H =:= "progn") orelse (H =:= "with-arena") orelse (H =:= "catch-return")) of
                    true -> xae_t18b_infer_seq(Args, Env, Tpset, Ctx);
                    false -> case ((H =:= "if") andalso (xae_proper_list_len_loop(Args, 0) =:= 3)) of
                        true -> T1 = xae_t18b_infer_ty(al_car(al_cdr(Args)), Env, Tpset, Ctx),
                        T2 = xae_t18b_infer_ty(al_nth(2, Args), Env, Tpset, Ctx),
                        case ((not (T1 =:= nil orelse T1 =:= [])) andalso al_null(al_nth(2, Args))) of
                            true -> ['?', T1];
                            false -> case (al_null(al_car(al_cdr(Args))) andalso (not (T2 =:= nil orelse T2 =:= []))) of
                                true -> ['?', T2];
                                false -> xae_t18b_join_dyn(T1, T2, Smap, Tpset)
                            end
                        end;
                        false -> case ((H =:= "if") andalso (xae_proper_list_len_loop(Args, 0) =:= 2)) of
                            true -> T1_1 = xae_t18b_infer_ty(al_car(al_cdr(Args)), Env, Tpset, Ctx),
                            case (not al_null(xae_t18b_dyn_trait_in(T1_1, Smap, Tpset, 0))) of
                                true -> ['?', T1_1];
                                false -> nil
                            end;
                            false -> case (H =:= "cond") of
                                true -> xae_t18b_infer_cond(Args, Env, Tpset, Ctx, nil);
                                false -> case ((H =:= "case") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                    true -> xae_t18b_infer_case(al_cdr(Args), Env, Tpset, Ctx, nil);
                                    false -> case ((H =:= "match") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                        true -> xae_t18b_infer_match(al_cdr(Args), Env, Tpset, Ctx, nil);
                                        false -> case ((H =:= "car") orelse
                                            (H =:= "first") orelse
                                            (H =:= "list-head-or") orelse
                                            (H =:= "cadr") orelse
                                            (H =:= "cdr") orelse
                                            (H =:= "rest") orelse
                                            (H =:= "cddr") orelse
                                            (H =:= "at") orelse
                                            (H =:= "vec-ref") orelse
                                            (H =:= "vec-get-or") orelse
                                            (H =:= "elt") orelse
                                            (H =:= "nth") orelse
                                            (H =:= "pvec-ref") orelse
                                            (H =:= "pvec-get") orelse
                                            (H =:= "pvec-get-or") orelse
                                            (H =:= "get") orelse
                                            (H =:= "map-get") orelse
                                            (H =:= "get-or") orelse
                                            (H =:= "map-get-or") orelse
                                            (H =:= "vec-set") orelse
                                            (H =:= "pvec-set") orelse
                                            (H =:= "pvec-push") orelse
                                            (H =:= "put") orelse
                                            (H =:= "map-put")) of
                                            true -> case maps:is_key(H, Env) of
                                                true -> nil;
                                                false -> xae_t18b_infer_coll(H, Args, Env, Tpset, Ctx)
                                            end;
                                            false -> case maps:is_key(H, Env) of
                                                true -> nil;
                                                false -> case maps:is_key(H, al_at(Ctx, 2)) of
                                                    true -> xae_t18b_infer_ctor(maps:get(H, al_at(Ctx, 2), nil), Args, Env, Tpset, Ctx);
                                                    false -> case maps:is_key(H, al_at(Ctx, 3)) of
                                                        true -> xae_t18b_infer_acc(maps:get(H, al_at(Ctx, 3), nil), Args, Env, Tpset, Ctx);
                                                        false -> case maps:is_key(H, al_at(Ctx, 1)) of
                                                            true -> xae_t18b_infer_fn_call(maps:get(H, al_at(Ctx, 1), nil), Args, Env, Tpset, Ctx);
                                                            false -> xae_t18b_infer_bi(H, Args, Env, Tpset, Ctx)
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

%% Result type of an unshadowed builtin call, the table of the compiler's `xa-tr-builtin-ty` (trait Pass B), so a
%% `pack-dyn` operand such as `(+ n 1)` or `(< a b)` (one a macro template often splices in) resolves the same
%% receiver in both engines; nil for any other builtin.
% local
% -spec xae_t18b_infer_bi(string(), any(), any(), any(), any()) -> any().
xae_t18b_infer_bi(H, Args, Env, Tpset, Ctx) ->
    case (xae_str_index(H, ["len", "fx+", "fx-", "fx*", "fx/", "string-find", "int", "byte"], 0) >= 0) of
        true -> i64;
        false -> case (xae_str_index(H, ["cat", "str", "sub", "string-downcase", "string-upcase", "format-sexp"], 0) >= 0) of
            true -> str;
            false -> case (H =:= "sym") of
                true -> sym;
                false -> case (xae_str_index(
                    H,
                    [
                        "null",
                        "pairp",
                        "vecp",
                        "mapp",
                        "numberp",
                        "stringp",
                        "symbolp",
                        "f64p",
                        "not",
                        "equal",
                        "eq",
                        "<",
                        ">",
                        "<=",
                        ">=",
                        "=",
                        "fx<",
                        "fx>",
                        "fx<=",
                        "fx>=",
                        "fx=",
                        "f64<",
                        "f64>",
                        "f64="
                    ],
                    0
                ) >= 0) of
                    true -> bool;
                    false -> case (xae_str_index(H, ["f64+", "f64-", "f64*", "f64/", "float"], 0) >= 0) of
                        true -> f64;
                        false -> case (H =:= "list") of
                            true -> xae_t18b_uniform_list_ty(xae_t18b_infer_list(Args, Env, Tpset, Ctx, nil), nil);
                            false -> case (xae_str_index(H, ["+", "-", "*"], 0) >= 0) of
                                true -> Tys = xae_t18b_infer_list(Args, Env, Tpset, Ctx, nil),
                                case al_truthy(xae_t18b_all_named_p(Tys, "i64")) of
                                    true -> i64;
                                    false -> case al_truthy(xae_t18b_all_named_p(Tys, "f64")) of
                                        true -> f64;
                                        false -> nil
                                    end
                                end;
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when every inferred type of `tys` is the named type `want` (case-insensitive), as `xa-tr-all-ty-p`.
% local
% -spec xae_t18b_all_named_p(any(), string()) -> boolean().
xae_t18b_all_named_p(Tys, Want) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> true;
        false -> case (is_atom(al_car(Tys)) andalso
            (not al_null(al_car(Tys))) andalso
            (string:lowercase(al_str(al_car(Tys))) =:= Want)) of
            true -> xae_t18b_all_named_p(al_cdr(Tys), Want);
            false -> nil
        end
    end.

%% `(list T)` when every element type of `tys` is known and they all agree, else nil, as `xa-tr-uniform-ty`.
% local
xae_t18b_uniform_list_ty(Tys, First) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> case (First =:= nil orelse First =:= []) of
            true -> nil;
            false -> [list, First]
        end;
        false -> case al_null(al_car(Tys)) of
            true -> nil;
            false -> case (First =:= nil orelse First =:= []) of
                true -> xae_t18b_uniform_list_ty(al_cdr(Tys), al_car(Tys));
                false -> case (string:lowercase(xae_format_sexp(al_car(Tys))) =:= string:lowercase(xae_format_sexp(First))) of
                    true -> xae_t18b_uniform_list_ty(al_cdr(Tys), First);
                    false -> nil
                end
            end
        end
    end.

%% Looks up the field type of keyword `klow` in a parsed `(record ...)` field list, wrapping optional fields when `wrap-opt`.
% -spec xae_t18b_rec_fty(any(), string(), boolean()) -> any().
xae_t18b_rec_fty(Fields, Klow, WrapOpt) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> nil;
        false -> case (al_at(al_car(Fields), 0) =:= Klow) of
            true -> case (al_truthy(WrapOpt) andalso al_truthy(al_at(al_car(Fields), 1))) of
                true -> ['?', al_at(al_car(Fields), 2)];
                false -> al_at(al_car(Fields), 2)
            end;
            false -> xae_t18b_rec_fty(al_cdr(Fields), Klow, WrapOpt)
        end
    end.

%% Extracts a lowercase keyword string from a literal `':k` or `:k` expression, or "".
% local
% -spec xae_t18b_lit_kw(any()) -> string().
xae_t18b_lit_kw(E) ->
    K = case ((is_list(E) andalso E =/= []) andalso
        is_atom(al_car(E)) andalso
        (string:lowercase(al_str(al_car(E))) =:= "quote") andalso
        al_pairp(al_cdr(E)) andalso
        al_null(al_cdr(al_cdr(E)))) of
        true -> al_car(al_cdr(E));
        false -> E
    end,
    case (is_atom(K) andalso
        (not (K =:= nil orelse K =:= [])) andalso
        al_truthy(xae_t15_kw_sym_p(string:lowercase(al_str(K))))) of
        true -> string:lowercase(al_str(K));
        false -> ""
    end.

%% Infers element/container result type for standard collection read/update builtins after expanding aliases.
% local
% -spec xae_t18b_infer_coll(string(), any(), any(), any(), any()) -> any().
xae_t18b_infer_coll(H, Args, Env, Tpset, Ctx) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> nil;
        false ->
            Ct0 = xae_t18b_infer_ty(al_car(Args), Env, Tpset, Ctx),
            Ct = case (Ct0 =:= nil orelse Ct0 =:= []) of
                true -> nil;
                false -> xae_expand_type(Ct0, al_at(Ctx, 0), Tpset, #{}, #{})
            end,
            Ch = case ((is_list(Ct) andalso Ct =/= []) andalso is_atom(al_car(Ct)) andalso (not al_null(al_car(Ct)))) of
                true -> xae_unbang_type_str(al_car(Ct));
                false -> ""
            end,
            case (Ct =:= nil orelse Ct =:= []) of
                true -> nil;
                false -> case ((H =:= "car") orelse (H =:= "first") orelse (H =:= "list-head-or") orelse (H =:= "cadr")) of
                    true -> case (((Ch =:= "list") orelse (Ch =:= "pair")) andalso al_pairp(al_cdr(Ct))) of
                        true -> al_car(al_cdr(Ct));
                        false -> nil
                    end;
                    false -> case ((H =:= "cdr") orelse (H =:= "rest") orelse (H =:= "cddr")) of
                        true -> case (Ch =:= "list") of
                            true -> Ct;
                            false -> case ((Ch =:= "pair") andalso al_pairp(al_cdr(al_cdr(Ct)))) of
                                true -> al_nth(2, Ct);
                                false -> nil
                            end
                        end;
                        false -> case ((H =:= "at") orelse
                            (H =:= "vec-ref") orelse
                            (H =:= "vec-get-or") orelse
                            (H =:= "elt") orelse
                            (H =:= "nth") orelse
                            (H =:= "pvec-ref") orelse
                            (H =:= "pvec-get") orelse
                            (H =:= "pvec-get-or")) of
                            true -> case (((Ch =:= "vec") orelse (Ch =:= "vector") orelse (Ch =:= "pvec") orelse (Ch =:= "list")) andalso
                                al_pairp(al_cdr(Ct))) of
                                true -> al_car(al_cdr(Ct));
                                false -> case (((Ch =:= "tuple") orelse (Ch =:= "pair")) andalso
                                    al_pairp(al_cdr(Args)) andalso
                                    al_truthy(integerp(al_car(al_cdr(Args)))) andalso
                                    (al_car(al_cdr(Args)) >= 0)) of
                                    true -> Slots = al_cdr(Ct),
                                    case (al_car(al_cdr(Args)) < xae_proper_list_len_loop(Slots, 0)) of
                                        true -> al_nth(al_car(al_cdr(Args)), Slots);
                                        false -> nil
                                    end;
                                    false -> nil
                                end
                            end;
                            false -> case ((H =:= "get") orelse (H =:= "map-get") orelse (H =:= "get-or") orelse (H =:= "map-get-or")) of
                                true -> IsOr = ((H =:= "get-or") orelse (H =:= "map-get-or")),
                                case ((Ch =:= "map") andalso al_pairp(al_cdr(al_cdr(Ct)))) of
                                    true -> case al_truthy(IsOr) of
                                        true -> al_nth(2, Ct);
                                        false -> ['?', al_nth(2, Ct)]
                                    end;
                                    false -> case (al_truthy(xae_t15_record_head_p(Ch)) andalso al_pairp(al_cdr(Args))) of
                                        true -> Kw = xae_t18b_lit_kw(al_car(al_cdr(Args))),
                                        case (Kw =:= "") of
                                            true -> nil;
                                            false -> xae_t18b_rec_fty(al_at(xae_t15_parse_record(Ct), 1), Kw, (not al_truthy(IsOr)))
                                        end;
                                        false -> nil
                                    end
                                end;
                                false -> case ((H =:= "vec-set") orelse
                                    (H =:= "pvec-set") orelse
                                    (H =:= "pvec-push") orelse
                                    (H =:= "put") orelse
                                    (H =:= "map-put")) of
                                    true -> Ct0;
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
    end.

% local
xae_t18b_infer_ctor(Crec, Args, Env, Tpset, Ctx) ->
    Sn = al_at(Crec, 0),
    Tps = al_at(Crec, 1),
    Ftys = al_at(Crec, 2),
    case (Tps =:= nil orelse Tps =:= []) of
        true -> al_sym(Sn);
        false ->
            Ctpset = xae_tparam_set(Tps, #{}),
            Atys = xae_t18b_infer_list(Args, Env, Tpset, Ctx, nil),
            {values, Ok, B} = xae_t15_match_ty_list(Ftys, Atys, Ctpset, al_at(Ctx, 0), #{}),
            case (al_truthy(Ok) andalso al_truthy(xae_t12s_subset_map_p(Tps, B))) of
                true -> al_cons(al_sym(Sn), xae_t18b_lookup_tps(Tps, B, nil));
                false -> nil
            end
    end.

%% Infers the field type of a struct accessor call `(Box-v b)`.
% local
xae_t18b_infer_acc(Arec, Args, Env, Tpset, Ctx) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args)))) of
        true -> nil;
        false ->
            Sn = al_at(Arec, 0),
            Tps = al_at(Arec, 1),
            Fty = al_at(Arec, 2),
            case (Tps =:= nil orelse Tps =:= []) of
                true -> Fty;
                false ->
                    Vt = xae_t18b_infer_ty(al_car(Args), Env, Tpset, Ctx),
                    case ((is_list(Vt) andalso Vt =/= []) andalso
                        is_atom(al_car(Vt)) andalso
                        (string:lowercase(al_str(al_car(Vt))) =:= Sn) andalso
                        (xae_proper_list_len_loop(al_cdr(Vt), 0) =:= xae_proper_list_len_loop(Tps, 0))) of
                        true -> xae_t15_subst_many(Fty, xae_t18b_zip_binds(Tps, al_cdr(Vt), #{}));
                        false -> nil
                    end
            end
    end.

%% Infers the return type of a call to a top-level typed `def`.
% local
xae_t18b_infer_fn_call(Sig, Args, Env, Tpset, Ctx) ->
    Tps = al_at(Sig, 1),
    Rty = al_at(Sig, 4),
    case (Rty =:= nil orelse Rty =:= []) of
        true -> nil;
        false -> case (Tps =:= nil orelse Tps =:= []) of
            true -> Rty;
            false -> Ftpset = xae_tparam_set(Tps, #{}),
            Atys = xae_t18b_infer_list(Args, Env, Tpset, Ctx, nil),
            {values, Ok, B} = xae_t15_match_ty_list(al_at(Sig, 3), Atys, Ftpset, al_at(Ctx, 0), #{}),
            case (al_truthy(Ok) andalso al_truthy(xae_t12s_subset_map_p(Tps, B))) of
                true -> xae_t15_subst_many(Rty, B);
                false -> nil
            end
        end
    end.

%% Looks up each type parameter in `b`, preserving order.
% local
xae_t18b_lookup_tps(Tps, B, Acc) ->
    case (not (is_list(Tps) andalso Tps =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_t18b_lookup_tps(al_cdr(Tps), B, al_cons(maps:get(al_car(Tps), B, nil), Acc))
    end.

%% Infers raw types across an argument list.
% local
xae_t18b_infer_list(Es, Env, Tpset, Ctx, Acc) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_t18b_infer_list(
                al_cdr(Es),
                Env,
                Tpset,
                Ctx,
                al_cons(xae_t18b_infer_ty(al_car(Es), Env, Tpset, Ctx), Acc)
            )
    end.

%% Infers the type of the last expression in a sequence.
% local
xae_t18b_infer_seq(Es, Env, Tpset, Ctx) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> nil;
        false -> case al_null(al_cdr(Es)) of
            true -> xae_t18b_infer_ty(al_car(Es), Env, Tpset, Ctx);
            false -> xae_t18b_infer_seq(al_cdr(Es), Env, Tpset, Ctx)
        end
    end.

%% Extends `env` with raw types from `let`/`let*`/`par-let` bindings.
% local
% -spec xae_t18b_bind_let_env(any(), any(), any(), boolean(), any(), any()) -> any().
xae_t18b_bind_let_env(Bnds, Outer, Cur, IsStar, Tpset, Ctx) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> Cur;
        false ->
            B = al_car(Bnds),
            Renv = case al_truthy(IsStar) of
                true -> Cur;
                false -> Outer
            end,
            case (not ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)))) of
                true -> xae_t18b_bind_let_env(al_cdr(Bnds), Outer, Cur, IsStar, Tpset, Ctx);
                false ->
                    Lhs = al_car(B),
                    case ((is_list(Lhs) andalso Lhs =/= []) andalso
                        is_atom(al_car(Lhs)) andalso
                        (not al_null(al_car(Lhs))) andalso
                        al_pairp(al_cdr(Lhs))) of
                        true -> xae_t18b_bind_let_env(
                            al_cdr(Bnds),
                            Outer,
                            al_put(Cur, string:lowercase(al_str(al_car(Lhs))), al_car(al_cdr(Lhs))),
                            IsStar,
                            Tpset,
                            Ctx
                        );
                        false -> case (is_atom(Lhs) andalso (not (Lhs =:= nil orelse Lhs =:= []))) of
                            true -> xae_t18b_bind_let_env(
                                al_cdr(Bnds),
                                Outer,
                                al_put(Cur, string:lowercase(al_str(Lhs)), xae_t18b_infer_ty(al_car(al_cdr(B)), Renv, Tpset, Ctx)),
                                IsStar,
                                Tpset,
                                Ctx
                            );
                            false -> xae_t18b_bind_let_env(al_cdr(Bnds), Outer, Cur, IsStar, Tpset, Ctx)
                        end
                    end
            end
    end.

%% Extends `env` with parameter types from a `((x T) ...)` parameter list (untyped params shadow with `nil`).
% local
xae_t18b_bind_params_env(Ps, Env) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Env;
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso
                is_atom(al_car(P)) andalso
                (not al_null(al_car(P))) andalso
                al_pairp(al_cdr(P))) of
                true -> xae_t18b_bind_params_env(
                    al_cdr(Ps),
                    al_put(Env, string:lowercase(al_str(al_car(P))), al_car(al_cdr(P)))
                );
                false -> case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                    true -> xae_t18b_bind_params_env(al_cdr(Ps), al_put(Env, string:lowercase(al_str(P)), nil));
                    false -> xae_t18b_bind_params_env(al_cdr(Ps), Env)
                end
            end
    end.

%% Checks whether generic type variable `tp` is constrained by trait `want-tr` (directly or via supertrait).
% local
% -spec xae_t18b_tp_has_trait_p(string(), string(), any(), any(), any()) -> boolean().
xae_t18b_tp_has_trait_p(Tp, WantTr, Cns, Wcons, Smap) ->
    case xae_t18b_traits_cover_p(xae_tcon_traits_of(Cns, Tp), WantTr, Smap, 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xae_t18b_wcons_cover_p(Wcons, Tp, WantTr, Smap)
    end.

%% True when any trait in `trs` equals `want` or inherits `want` as a supertrait.
% local
% -spec xae_t18b_traits_cover_p(any(), string(), any(), integer()) -> boolean().
xae_t18b_traits_cover_p(Trs, Want, Smap, Depth) ->
    case ((not (is_list(Trs) andalso Trs =/= [])) orelse (Depth > 16)) of
        true -> nil;
        false -> case (al_car(Trs) =:= Want) of
            true -> true;
            false -> Trec = xae_lookup_trait(al_car(Trs), Smap),
            Sups = case (Trec =:= nil orelse Trec =:= []) of
                true -> nil;
                false -> al_at(Trec, 3)
            end,
            case al_truthy(xae_t18b_traits_cover_p(Sups, Want, Smap, al_wrap((Depth + 1)))) of
                true -> true;
                false -> xae_t18b_traits_cover_p(al_cdr(Trs), Want, Smap, Depth)
            end
        end
    end.

%% True when any `:where` trait constraint on bare `tp` covers `want-tr`.
% local
% -spec xae_t18b_wcons_cover_p(any(), string(), string(), any()) -> boolean().
xae_t18b_wcons_cover_p(Wcons, Tp, WantTr, Smap) ->
    case (not (is_list(Wcons) andalso Wcons =/= [])) of
        true -> nil;
        false ->
            C = al_car(Wcons),
            case ((al_at(C, 0) =:= trait) andalso
                al_truthy(begin
                    Ta = xae_t18b_strip_eff_args(al_at(C, 2)),
                    ((is_list(Ta) andalso Ta =/= []) andalso
                        al_null(al_cdr(Ta)) andalso
                        is_atom(al_car(Ta)) andalso
                        (string:lowercase(al_str(al_car(Ta))) =:= Tp))
                end) andalso
                al_truthy(xae_t18b_traits_cover_p([al_at(C, 1)], WantTr, Smap, 0))) of
                true -> true;
                false -> xae_t18b_wcons_cover_p(al_cdr(Wcons), Tp, WantTr, Smap)
            end
    end.

%% Finds concrete `:where (tname tp E ...)` effect args for generic type variable `tp`, or nil if none.
% local
% -spec xae_t18b_wcon_effs_of(any(), string(), string()) -> any().
xae_t18b_wcon_effs_of(Wcons, Tp, Tname) ->
    case (not (is_list(Wcons) andalso Wcons =/= [])) of
        true -> nil;
        false ->
            C = al_car(Wcons),
            case ((al_at(C, 0) =:= trait) andalso (al_at(C, 1) =:= Tname)) of
                true ->
                    {values, Ta, Ea, _B} = xae_t18b_split_eff_args(al_at(C, 2)),
                    case ((is_list(Ta) andalso Ta =/= []) andalso
                        al_null(al_cdr(Ta)) andalso
                        is_atom(al_car(Ta)) andalso
                        (string:lowercase(al_str(al_car(Ta))) =:= Tp)) of
                        true -> al_cons(true, Ea);
                        false -> xae_t18b_wcon_effs_of(al_cdr(Wcons), Tp, Tname)
                    end;
                false -> xae_t18b_wcon_effs_of(al_cdr(Wcons), Tp, Tname)
            end
    end.

%% Checks static `pack-dyn` rules (known receiver type, impl existence, effect variance, assoc type equality).
% local
% -spec xae_t18b_audit_pack_dyn(any(), any(), any(), any(), any(), any(), any()) -> boolean().
xae_t18b_audit_pack_dyn(Args, Env, Tpset, Effset, Cns, Wcons, Ctx) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_null(al_cdr(al_cdr(Args))))) of
        true -> xae_raise("Type error: pack-dyn expects (pack-dyn dyn-spec expr)");
        false ->
            Smap = al_at(Ctx, 0),
            Spec = al_car(Args),
            Sp = xae_t18b_parse_dyn_spec(Spec),
            Tname = al_at(Sp, 0),
            Eargs = al_at(Sp, 1),
            Abinds = al_at(Sp, 2),
            _Kt = case al_null(xae_lookup_trait(Tname, Smap)) of
                true -> xae_raise(("Type error: unknown trait " ++ Tname ++ " in a dyn type"));
                false -> true
            end,
            _Vd = xae_t18b_validate_dyn_type([Spec], Smap, Tpset, Effset),
            _Ea = xae_t18b_audit_expr(al_car(al_cdr(Args)), Env, Tpset, Effset, Cns, Wcons, Ctx),
            Cty0 = xae_t18b_infer_ty(al_car(al_cdr(Args)), Env, Tpset, Ctx),
            case ((Cty0 =:= nil orelse Cty0 =:= []) orelse
                (is_atom(Cty0) andalso (string:lowercase(al_str(Cty0)) =:= "any"))) of
                true -> xae_raise(("Type error: pack-dyn needs a statically known receiver type for trait " ++ Tname ++ "; annotate the operand"));
                false ->
                    Cty = xae_expand_type(Cty0, Smap, Tpset, #{}, #{}),
                    case (is_atom(Cty) andalso maps:is_key(string:lowercase(al_str(Cty)), Tpset)) of
                        true ->
                            Tp = string:lowercase(al_str(Cty)),
                            case (not al_truthy(xae_t18b_tp_has_trait_p(Tp, Tname, Cns, Wcons, Smap))) of
                                true -> xae_raise(("Type error: type " ++ Tp ++ " does not implement trait " ++ Tname));
                                false ->
                                    Wres = xae_t18b_wcon_effs_of(Wcons, Tp, Tname),
                                    case (Wres =:= nil orelse Wres =:= []) of
                                        true -> true;
                                        false ->
                                            Eps = xae_t18b_trait_eps(Tname, Smap),
                                            Vars = xae_t18b_trait_vars(Tname, Smap),
                                            Want = xae_proper_list_len_loop(Eps, 0),
                                            Gnfs = xae_t18b_norm_eff_list(xae_t18b_pad_effs(al_cdr(Wres), Want), nil),
                                            Req = xae_t18b_pad_effs(Eargs, Want),
                                            SpecStr = string:lowercase(xae_format_sexp([dyn, Spec])),
                                            xae_t18b_chk_pack_effs_loop(Eps, Vars, Gnfs, Req, Tname, Tp, SpecStr)
                                    end
                            end;
                        false -> xae_t18b_chk_pack_conc(Tname, Spec, Eargs, Abinds, Cty, Smap)
                    end
            end
    end.

%% Checks concrete receiver type `cty` against `(dyn spec)`: impls (incl. supers), effect variance, and assoc types.
% local
% -spec xae_t18b_chk_pack_conc(string(), any(), any(), any(), any(), any()) -> boolean().
xae_t18b_chk_pack_conc(Tname, Spec, Eargs, Abinds, Cty, Smap) ->
    Cstr = string:lowercase(xae_format_sexp(Cty)),
    SpecStr = string:lowercase(xae_format_sexp([dyn, Spec])),
    Eps = xae_t18b_trait_eps(Tname, Smap),
    Vars = xae_t18b_trait_vars(Tname, Smap),
    Padded = xae_t18b_pad_effs(Eargs, xae_proper_list_len_loop(Eps, 0)),
    Effs = xae_t18b_eff_of(Tname, [Cty], Smap, 0),
    case (Effs =:= nil orelse Effs =:= []) of
        true -> xae_raise(("Type error: type " ++ Cstr ++ " does not implement trait " ++ Tname));
        false ->
            xae_t18b_chk_pack_effs_loop(Eps, Vars, al_cdr(Effs), Padded, Tname, Cstr, SpecStr),
            xae_t18b_chk_pack_supers(xae_t18b_dfs_traits(Tname, Smap), Cty, Cstr, Smap),
            xae_t18b_chk_pack_assocs(
                Abinds,
                xae_t18b_all_dyn_assocs(Tname, Smap),
                Tname,
                Cty,
                Cstr,
                SpecStr,
                Smap
            )
    end.

%% Checks that concrete type `cty` implements every supertrait in `trs`.
% local
% -spec xae_t18b_chk_pack_supers(any(), any(), string(), any()) -> boolean().
xae_t18b_chk_pack_supers(Trs, Cty, Cstr, Smap) ->
    case (not (is_list(Trs) andalso Trs =/= [])) of
        true -> true;
        false -> case al_null(xae_t18b_find_impl_entry(al_car(Trs), [Cty], Smap)) of
            true -> xae_raise(("Type error: type " ++ Cstr ++ " does not implement trait " ++ al_car(Trs)));
            false -> xae_t18b_chk_pack_supers(al_cdr(Trs), Cty, Cstr, Smap)
        end
    end.

%% Checks every `(= (A) T)` binding in `abinds` matches `cty`'s impl binding for `A`.
% local
% -spec xae_t18b_chk_pack_assocs(any(), any(), string(), any(), string(), string(), any()) -> boolean().
xae_t18b_chk_pack_assocs(Abinds, Amap, Tname, Cty, Cstr, SpecStr, Smap) ->
    case (not (is_list(Abinds) andalso Abinds =/= [])) of
        true -> true;
        false ->
            Anm = al_car(al_car(Abinds)),
            ReqTy = xae_expand_type(al_cdr(al_car(Abinds)), Smap, #{}, #{}, #{}),
            Otr = al_map_get_or(Amap, Anm, Tname),
            Hit = xae_t18b_find_impl_entry(Otr, [Cty], Smap),
            RawGot = case (Hit =:= nil orelse Hit =:= []) of
                true -> nil;
                false -> maps:get(Anm, al_at(Hit, 2), nil)
            end,
            case (RawGot =:= nil orelse RawGot =:= []) of
                true -> xae_t18b_chk_pack_assocs(al_cdr(Abinds), Amap, Tname, Cty, Cstr, SpecStr, Smap);
                false ->
                    SubGot = xae_t15_subst_many(RawGot, al_at(Hit, 1)),
                    GotTy = xae_expand_type(SubGot, Smap, #{}, #{}, #{}),
                    Gs = string:lowercase(xae_format_sexp(GotTy)),
                    Rs = string:lowercase(xae_format_sexp(ReqTy)),
                    case (not (Gs =:= Rs)) of
                        true -> xae_raise(("Type error: pack-dyn: impl " ++ Tname ++ " for " ++ Cstr ++ " binds " ++ Anm ++ " to " ++ Gs ++ ", but " ++ SpecStr ++ " requires " ++ Rs));
                        false -> xae_t18b_chk_pack_assocs(al_cdr(Abinds), Amap, Tname, Cty, Cstr, SpecStr, Smap)
                    end
            end
    end.

%% Checks concrete `:where (Tr ... E ...)` effect bounds on a call to a constrained generic `fnm`.
% local
% -spec xae_t18b_audit_where_call(string(), any(), any(), any(), any(), any()) -> boolean().
xae_t18b_audit_where_call(Fnm, Sig, Args, Env, Tpset, Ctx) ->
    Wcons = al_at(Sig, 6),
    case (Wcons =:= nil orelse Wcons =:= []) of
        true -> true;
        false ->
            Smap = al_at(Ctx, 0),
            Ftps = al_at(Sig, 1),
            Ftpset = xae_tparam_set(Ftps, #{}),
            Atys = xae_t18b_infer_list(Args, Env, Tpset, Ctx, nil),
            {values, Ok, B} = xae_t15_match_ty_list(al_at(Sig, 3), Atys, Ftpset, Smap, #{}),
            case (not al_truthy(Ok)) of
                true -> true;
                false -> xae_t18b_chk_where_list(Wcons, B, Fnm, Tpset, Smap)
            end
    end.

%% Walks `:where` constraints checking each trait constraint whose target types are concrete against concrete `E`.
% local
% -spec xae_t18b_chk_where_list(any(), any(), string(), any(), any()) -> boolean().
xae_t18b_chk_where_list(Wcons, Binds, Fnm, OuterTpset, Smap) ->
    case (not (is_list(Wcons) andalso Wcons =/= [])) of
        true -> true;
        false ->
            C = al_car(Wcons),
            case (al_at(C, 0) =:= trait) of
                true ->
                    {values, Targs, Eargs, _B} = xae_t18b_split_eff_args(al_at(C, 2)),
                    Tr = al_at(C, 1),
                    Eps = xae_t18b_trait_eps(Tr, Smap),
                    Vars = xae_t18b_trait_vars(Tr, Smap),
                    case (is_list(Eps) andalso Eps =/= []) of
                        true ->
                            Stargs = xae_t15_subst_many_list(Targs, Binds, nil),
                            Ctys = xae_t18b_expand_ty_list(Stargs, Smap, OuterTpset, nil),
                            case al_truthy(xae_t18b_all_conc_tys_p(Ctys, OuterTpset)) of
                                true ->
                                    Padded = xae_t18b_pad_effs(Eargs, xae_proper_list_len_loop(Eps, 0)),
                                    Effs = xae_t18b_eff_of(Tr, Ctys, Smap, 0),
                                    Cstr = case ((is_list(Ctys) andalso Ctys =/= []) andalso al_null(al_cdr(Ctys))) of
                                        true -> string:lowercase(xae_format_sexp(al_car(Ctys)));
                                        false -> string:lowercase(xae_format_sexp(Ctys))
                                    end,
                                    case (Effs =:= nil orelse Effs =:= []) of
                                        true -> true;
                                        false -> xae_t18b_chk_where_effs_loop(Eps, Vars, al_cdr(Effs), Padded, Tr, Cstr, Fnm)
                                    end;
                                false -> true
                            end;
                        false -> true
                    end;
                false -> true
            end,
            xae_t18b_chk_where_list(al_cdr(Wcons), Binds, Fnm, OuterTpset, Smap)
    end.

%% Expands aliases across a list of types for concrete `:where` checking.
% local
xae_t18b_expand_ty_list(Xs, Smap, Tpset, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_t18b_expand_ty_list(
                al_cdr(Xs),
                Smap,
                Tpset,
                al_cons(xae_expand_type(al_car(Xs), Smap, Tpset, #{}, #{}), Acc)
            )
    end.

%% True when every type in `xs` is non-nil and not an open type parameter in `tpset`.
% local
% -spec xae_t18b_all_conc_tys_p(any(), any()) -> boolean().
xae_t18b_all_conc_tys_p(Xs, Tpset) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> true;
        false -> case (al_null(al_car(Xs)) orelse
            (is_atom(al_car(Xs)) andalso maps:is_key(string:lowercase(al_str(al_car(Xs))), Tpset))) of
            true -> nil;
            false -> xae_t18b_all_conc_tys_p(al_cdr(Xs), Tpset)
        end
    end.

%% Conservatively shadows pattern-bound variable symbols in `env` so a match arm body never inherits a shadowed outer type.
% local
xae_t18b_shadow_pat(Pat, Env) ->
    case (is_atom(Pat) andalso (not (Pat =:= nil orelse Pat =:= []))) of
        true -> S = string:lowercase(al_str(Pat)),
        case ((S =:= "_") orelse (S =:= "t") orelse (S =:= "nil") orelse al_truthy(xae_t15_kw_sym_p(S))) of
            true -> Env;
            false -> al_put(Env, S, nil)
        end;
        false -> case (not ((is_list(Pat) andalso Pat =/= []) andalso
            is_atom(al_car(Pat)) andalso
            (not al_null(al_car(Pat))))) of
            true -> Env;
            false -> Hn = string:lowercase(al_str(al_car(Pat))),
            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                true -> Env;
                false -> case ((Hn =:= ":") andalso al_pairp(al_cdr(Pat))) of
                    true -> xae_t18b_shadow_pat(al_car(al_cdr(Pat)), Env);
                    false -> case (Hn =:= "record") of
                        true -> It = xae_t18_rec_extract_items(al_cdr(Pat), nil, nil),
                        xae_t18b_shadow_pat_list(al_cdr(It), xae_t18b_shadow_pat_list(al_car(It), Env));
                        false -> xae_t18b_shadow_pat_list(al_cdr(Pat), Env)
                    end
                end
            end
        end
    end.

%% Applies `xae-t18b-shadow-pat` across a list of sub-patterns or binder symbols.
% local
xae_t18b_shadow_pat_list(Ps, Env) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Env;
        false -> xae_t18b_shadow_pat_list(al_cdr(Ps), xae_t18b_shadow_pat(al_car(Ps), Env))
    end.

%% Audits `if-some`/`when-some` bindings and branches in `xae-t18b-audit-expr`, peeling `(? T)` on bound values.
% local
% -spec xae_t18b_audit_some(string(), any(), any(), any(), any(), any(), any(), any()) -> boolean().
xae_t18b_audit_some(H, Args, Env, Tpset, Effset, Cns, Wcons, Ctx) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args)))) of
        true -> true;
        false ->
            Sp = xae_t18_parse_some(H, Args),
            Env2 = xae_t18b_audit_some_bnds(al_at(Sp, 0), Env, Tpset, Effset, Cns, Wcons, Ctx),
            case (H =:= "if-some") of
                true ->
                    xae_t18b_audit_expr(al_at(Sp, 1), Env2, Tpset, Effset, Cns, Wcons, Ctx),
                    case al_truthy(al_at(Sp, 2)) of
                        true -> xae_t18b_audit_expr(al_at(Sp, 3), Env, Tpset, Effset, Cns, Wcons, Ctx);
                        false -> true
                    end;
                false -> xae_t18b_audit_exprs(al_at(Sp, 1), Env2, Tpset, Effset, Cns, Wcons, Ctx)
            end
    end.

%% Audits sequential `if-some`/`when-some` bindings and extends `env` with non-nil inferred or declared types.
% local
xae_t18b_audit_some_bnds(Bnds, Env, Tpset, Effset, Cns, Wcons, Ctx) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> Env;
        false ->
            B = al_car(Bnds),
            Var = string:lowercase(al_str(al_at(B, 0))),
            Dty = al_at(B, 1),
            Init = al_at(B, 2),
            _A = case (Dty =:= nil orelse Dty =:= []) of
                true -> true;
                false -> xae_t18b_audit_ty_expr(Dty, al_at(Ctx, 0), Tpset, Effset)
            end,
            _E = xae_t18b_audit_expr(Init, Env, Tpset, Effset, Cns, Wcons, Ctx),
            Ity = case (not (Dty =:= nil orelse Dty =:= [])) of
                true -> Dty;
                false -> xae_t18b_infer_ty(Init, Env, Tpset, Ctx)
            end,
            Nt = case ((is_list(Ity) andalso Ity =/= []) andalso
                is_atom(al_car(Ity)) andalso
                (not al_null(al_car(Ity))) andalso
                (string:lowercase(al_str(al_car(Ity))) =:= "?") andalso
                al_pairp(al_cdr(Ity))) of
                true -> al_car(al_cdr(Ity));
                false -> Ity
            end,
            xae_t18b_audit_some_bnds(al_cdr(Bnds), al_put(Env, Var, Nt), Tpset, Effset, Cns, Wcons, Ctx)
    end.

%% Audits `if-match`/`when-match` scrutinee, pattern opacity, record defaults, and branches.
% local
% -spec xae_t18b_audit_ifmatch(string(), any(), any(), any(), any(), any(), any(), any()) -> boolean().
xae_t18b_audit_ifmatch(H, Args, Env, Tpset, Effset, Cns, Wcons, Ctx) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_pairp(al_cdr(al_cdr(Args))))) of
        true -> true;
        false ->
            Sp = xae_t18_parse_ifmatch(H, Args),
            Pat = al_at(Sp, 0),
            Scrut = al_at(Sp, 1),
            _S = xae_t18b_audit_expr(Scrut, Env, Tpset, Effset, Cns, Wcons, Ctx),
            Sty = xae_t18b_infer_ty(Scrut, Env, Tpset, Ctx),
            _Op = xae_t18b_chk_pat_opaque(Pat, Sty, 1, al_at(Ctx, 0), Tpset, Ctx),
            _Df = xae_t18_walk_pat_dflts(
                Pat,
                fun(De) -> xae_t18b_audit_expr(De, Env, Tpset, Effset, Cns, Wcons, Ctx) end
            ),
            Env2 = xae_t18b_shadow_pat(Pat, Env),
            case (H =:= "if-match") of
                true ->
                    xae_t18b_audit_expr(al_at(Sp, 2), Env2, Tpset, Effset, Cns, Wcons, Ctx),
                    case al_truthy(al_at(Sp, 3)) of
                        true -> xae_t18b_audit_expr(al_at(Sp, 4), Env, Tpset, Effset, Cns, Wcons, Ctx);
                        false -> true
                    end;
                false -> xae_t18b_audit_exprs(al_at(Sp, 2), Env2, Tpset, Effset, Cns, Wcons, Ctx)
            end
    end.

%% Walks one expression checking `(pack-dyn ...)`, forged `|__struct_ dyn:...|` tags (quoted or quasiquoted data
%% included, as the compiler's `xa-trdyn-chk-forge`), opacity, `:where` calls, nested `(dyn ...)` and quasiquote holes.
% local
% -spec xae_t18b_audit_expr(any(), any(), any(), any(), any(), any(), any()) -> boolean().
xae_t18b_audit_expr(E, Env, Tpset, Effset, Cns, Wcons, Ctx) ->
    case (is_tuple(E) andalso element(1, E) =:= al_vec) of
        true -> case al_truthy(xae_t18b_has_forged_dyn_p(E)) of
            true -> xae_raise("Type error: dyn values are built only by pack-dyn");
            false -> true
        end;
        false -> case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xae_case_proper_p(E)))) of
            true -> true;
            false -> Hd = al_car(E),
            Args = al_cdr(E),
            case (not (is_atom(Hd) andalso (not (Hd =:= nil orelse Hd =:= [])))) of
                true -> xae_t18b_audit_exprs(E, Env, Tpset, Effset, Cns, Wcons, Ctx);
                false ->
                    H = string:lowercase(al_str(Hd)),
                    case ((H =:= "quote") orelse (H =:= "quasiquote")) of
                        true -> case al_truthy(xae_t18b_has_forged_dyn_p(Args)) of
                            true -> xae_raise("Type error: dyn values are built only by pack-dyn");
                            false -> case (H =:= "quasiquote") of
                                true -> xae_t18b_audit_exprs(xae_t12_qq_code(E), Env, Tpset, Effset, Cns, Wcons, Ctx);
                                false -> true
                            end
                        end;
                        false -> case (H =:= "__xa_vec_lit") of
                            true -> case al_truthy(xae_t18b_has_forged_dyn_p(Args)) of
                                true -> xae_raise("Type error: dyn values are built only by pack-dyn");
                                false -> true
                            end;
                            false -> case (H =:= "pack-dyn") of
                                true -> xae_t18b_audit_pack_dyn(Args, Env, Tpset, Effset, Cns, Wcons, Ctx);
                                false -> case ((H =:= "vec") andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    al_pairp(al_car(Args)) andalso
                                    is_atom(al_car(al_car(Args))) andalso
                                    (string:lowercase(al_str(al_car(al_car(Args)))) =:= "quote") andalso
                                    al_pairp(al_cdr(al_car(Args))) andalso
                                    is_atom(al_car(al_cdr(al_car(Args)))) andalso
                                    al_truthy(xae_str_pfx_p(string:lowercase(al_str(al_car(al_cdr(al_car(Args))))), "__struct_ dyn:"))) of
                                    true -> xae_raise("Type error: dyn values are built only by pack-dyn");
                                    false -> case ((H =:= "let") orelse (H =:= "let*") orelse (H =:= "par-let")) of
                                        true -> case (is_list(Args) andalso Args =/= []) of
                                            true ->
                                                Env2 = xae_t18b_audit_let_bnds(al_car(Args), Env, Env, (H =:= "let*"), Tpset, Effset, Cns, Wcons, Ctx),
                                                xae_t18b_audit_exprs(al_cdr(Args), Env2, Tpset, Effset, Cns, Wcons, Ctx);
                                            false -> true
                                        end;
                                        false -> case (H =:= "lambda") of
                                            true -> xae_t18b_audit_lambda(Args, Env, Tpset, Effset, Cns, Wcons, Ctx);
                                            false -> case ((H =:= "bind") orelse (H =:= "mv-let")) of
                                                true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                    true ->
                                                        xae_t18b_audit_param_tys(al_car(Args), al_at(Ctx, 0), Tpset, Effset),
                                                        xae_t18b_audit_expr(al_car(al_cdr(Args)), Env, Tpset, Effset, Cns, Wcons, Ctx),
                                                        xae_t18b_audit_exprs(
                                                            al_cdr(al_cdr(Args)),
                                                            xae_t18b_bind_params_env(al_car(Args), Env),
                                                            Tpset,
                                                            Effset,
                                                            Cns,
                                                            Wcons,
                                                            Ctx
                                                        );
                                                    false -> true
                                                end;
                                                false -> case (H =:= "cond") of
                                                    true -> xae_t18b_audit_cond(Args, Env, Tpset, Effset, Cns, Wcons, Ctx);
                                                    false -> case (H =:= "case") of
                                                        true -> case (is_list(Args) andalso Args =/= []) of
                                                            true ->
                                                                xae_t18b_audit_expr(al_car(Args), Env, Tpset, Effset, Cns, Wcons, Ctx),
                                                                xae_t18b_audit_case_cls(al_cdr(Args), Env, Tpset, Effset, Cns, Wcons, Ctx);
                                                            false -> true
                                                        end;
                                                        false -> case (H =:= "match") of
                                                            true -> case (is_list(Args) andalso Args =/= []) of
                                                                true ->
                                                                    _S = xae_t18b_audit_expr(al_car(Args), Env, Tpset, Effset, Cns, Wcons, Ctx),
                                                                    Sty = xae_t18b_infer_ty(al_car(Args), Env, Tpset, Ctx),
                                                                    xae_t18b_audit_match_cls(al_cdr(Args), Sty, 1, Env, Tpset, Effset, Cns, Wcons, Ctx);
                                                                false -> true
                                                            end;
                                                            false -> case (H =:= "recv-match") of
                                                                true -> xae_t18b_audit_match_cls(Args, nil, 1, Env, Tpset, Effset, Cns, Wcons, Ctx);
                                                                false -> case ((H =:= "if-some") orelse (H =:= "when-some")) of
                                                                    true -> xae_t18b_audit_some(H, Args, Env, Tpset, Effset, Cns, Wcons, Ctx);
                                                                    false -> case ((H =:= "if-match") orelse (H =:= "when-match")) of
                                                                        true -> xae_t18b_audit_ifmatch(H, Args, Env, Tpset, Effset, Cns, Wcons, Ctx);
                                                                        false -> xae_t18b_audit_exprs(Args, Env, Tpset, Effset, Cns, Wcons, Ctx),
                                                                        xae_t18b_chk_bi_opaque(H, Args, Env, Tpset, Ctx),
                                                                        case ((not maps:is_key(H, Env)) andalso maps:is_key(H, al_at(Ctx, 1))) of
                                                                            true -> xae_t18b_audit_where_call(H, maps:get(H, al_at(Ctx, 1), nil), Args, Env, Tpset, Ctx);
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

%% Audits a sequence of expressions.
% local
% -spec xae_t18b_audit_exprs(any(), any(), any(), any(), any(), any(), any()) -> boolean().
xae_t18b_audit_exprs(Es, Env, Tpset, Effset, Cns, Wcons, Ctx) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> true;
        false ->
            xae_t18b_audit_expr(al_car(Es), Env, Tpset, Effset, Cns, Wcons, Ctx),
            xae_t18b_audit_exprs(al_cdr(Es), Env, Tpset, Effset, Cns, Wcons, Ctx)
    end.

%% Audits `let`/`let*`/`par-let` binding annotations and initializers, returning the extended type env.
% local
% -spec xae_t18b_audit_let_bnds(any(), any(), any(), boolean(), any(), any(), any(), any(), any()) -> any().
xae_t18b_audit_let_bnds(Bnds, Outer, Cur, IsStar, Tpset, Effset, Cns, Wcons, Ctx) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> Cur;
        false ->
            B = al_car(Bnds),
            Renv = case al_truthy(IsStar) of
                true -> Cur;
                false -> Outer
            end,
            case (not ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)))) of
                true -> xae_t18b_audit_let_bnds(al_cdr(Bnds), Outer, Cur, IsStar, Tpset, Effset, Cns, Wcons, Ctx);
                false ->
                    Lhs = al_car(B),
                    case ((is_list(Lhs) andalso Lhs =/= []) andalso al_pairp(al_cdr(Lhs))) of
                        true -> xae_t18b_audit_ty_expr(al_car(al_cdr(Lhs)), al_at(Ctx, 0), Tpset, Effset);
                        false -> true
                    end,
                    xae_t18b_audit_exprs(al_cdr(B), Renv, Tpset, Effset, Cns, Wcons, Ctx),
                    Next = case ((is_list(Lhs) andalso Lhs =/= []) andalso
                        is_atom(al_car(Lhs)) andalso
                        (not al_null(al_car(Lhs))) andalso
                        al_pairp(al_cdr(Lhs))) of
                        true -> al_put(Cur, string:lowercase(al_str(al_car(Lhs))), al_car(al_cdr(Lhs)));
                        false -> case (is_atom(Lhs) andalso (not (Lhs =:= nil orelse Lhs =:= []))) of
                            true -> al_put(Cur, string:lowercase(al_str(Lhs)), xae_t18b_infer_ty(al_car(al_cdr(B)), Renv, Tpset, Ctx));
                            false -> Cur
                        end
                    end,
                    xae_t18b_audit_let_bnds(al_cdr(Bnds), Outer, Next, IsStar, Tpset, Effset, Cns, Wcons, Ctx)
            end
    end.

%% Audits a `lambda` form's parameter/return type annotations and body expressions.
% local
% -spec xae_t18b_audit_lambda(any(), any(), any(), any(), any(), any(), any()) -> boolean().
xae_t18b_audit_lambda(Args, Env, Tpset, Effset, Cns, Wcons, Ctx) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> true;
        false ->
            Ps = al_car(Args),
            After = al_cdr(Args),
            HasRet = xae_return_arrow_p(After),
            Body = case al_truthy(HasRet) of
                true -> al_cdr(al_cdr(After));
                false -> After
            end,
            xae_t18b_audit_param_tys(Ps, al_at(Ctx, 0), Tpset, Effset),
            case al_truthy(HasRet) of
                true -> xae_t18b_audit_ty_expr(al_car(al_cdr(After)), al_at(Ctx, 0), Tpset, Effset);
                false -> true
            end,
            xae_t18b_audit_exprs(Body, xae_t18b_bind_params_env(Ps, Env), Tpset, Effset, Cns, Wcons, Ctx)
    end.

%% Audits `cond` clause lists.
% local
% -spec xae_t18b_audit_cond(any(), any(), any(), any(), any(), any(), any()) -> boolean().
xae_t18b_audit_cond(Cls, Env, Tpset, Effset, Cns, Wcons, Ctx) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false ->
            case al_pairp(al_car(Cls)) of
                true -> xae_t18b_audit_exprs(al_car(Cls), Env, Tpset, Effset, Cns, Wcons, Ctx);
                false -> true
            end,
            xae_t18b_audit_cond(al_cdr(Cls), Env, Tpset, Effset, Cns, Wcons, Ctx)
    end.

%% Audits `case` clause bodies.
% local
% -spec xae_t18b_audit_case_cls(any(), any(), any(), any(), any(), any(), any()) -> boolean().
xae_t18b_audit_case_cls(Cls, Env, Tpset, Effset, Cns, Wcons, Ctx) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false ->
            case al_pairp(al_car(Cls)) of
                true -> xae_t18b_audit_exprs(al_cdr(al_car(Cls)), Env, Tpset, Effset, Cns, Wcons, Ctx);
                false -> true
            end,
            xae_t18b_audit_case_cls(al_cdr(Cls), Env, Tpset, Effset, Cns, Wcons, Ctx)
    end.

%% Audits `match` / `recv-match` clause patterns (for dyn opacity), record defaults, guards, and bodies.
% local
% -spec xae_t18b_audit_match_cls(any(), any(), integer(), any(), any(), any(), any(), any(), any()) -> boolean().
xae_t18b_audit_match_cls(Cls, Sty, ArmIdx, Env, Tpset, Effset, Cns, Wcons, Ctx) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false ->
            Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true ->
                    Pat = al_car(Cl),
                    _Op = xae_t18b_chk_pat_opaque(Pat, Sty, ArmIdx, al_at(Ctx, 0), Tpset, Ctx),
                    _Df = xae_t18_walk_pat_dflts(
                        Pat,
                        fun(De) -> xae_t18b_audit_expr(De, Env, Tpset, Effset, Cns, Wcons, Ctx) end
                    ),
                    Aenv = xae_t18b_shadow_pat(Pat, Env),
                    Rest = al_cdr(Cl),
                    case ((is_list(Rest) andalso Rest =/= []) andalso
                        is_atom(al_car(Rest)) andalso
                        (string:lowercase(al_str(al_car(Rest))) =:= ":when") andalso
                        al_pairp(al_cdr(Rest))) of
                        true ->
                            xae_t18b_audit_expr(al_car(al_cdr(Rest)), Aenv, Tpset, Effset, Cns, Wcons, Ctx),
                            xae_t18b_audit_exprs(al_cdr(al_cdr(Rest)), Aenv, Tpset, Effset, Cns, Wcons, Ctx);
                        false -> xae_t18b_audit_exprs(Rest, Aenv, Tpset, Effset, Cns, Wcons, Ctx)
                    end;
                false -> true
            end,
            xae_t18b_audit_match_cls(
                al_cdr(Cls),
                Sty,
                al_wrap((ArmIdx + 1)),
                Env,
                Tpset,
                Effset,
                Cns,
                Wcons,
                Ctx
            )
    end.

%% Audits parameter type annotations in `((x T) ...)` for nested `(dyn ...)` types.
% local
% -spec xae_t18b_audit_param_tys(any(), any(), any(), any()) -> boolean().
xae_t18b_audit_param_tys(Ps, Smap, Tpset, Effset) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> true;
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                true -> xae_t18b_audit_ty_expr(al_car(al_cdr(P)), Smap, Tpset, Effset);
                false -> true
            end,
            xae_t18b_audit_param_tys(al_cdr(Ps), Smap, Tpset, Effset)
    end.

%% Audits one top-level `def` or impl method form under extra `tpset`/`effset`/`cns`/`wcons`.
% local
% -spec xae_t18b_audit_def(any(), any(), any(), any(), any(), any()) -> boolean().
xae_t18b_audit_def(F, ExtraTpset, ExtraEffset, ExtraCns, ExtraWcons, Ctx) ->
    case ((not al_pairp(al_cdr(F))) orelse
        (not al_pairp(al_cdr(al_cdr(F)))) orelse
        (not al_pairp(al_cdr(al_cdr(al_cdr(F)))))) of
        true -> true;
        false ->
            Smap = al_at(Ctx, 0),
            Hinfo = xae_parse_fn_hdr(al_car(al_cdr(F))),
            Tpset = map_merge(ExtraTpset, al_at(Hinfo, 2)),
            Effset = map_merge(ExtraEffset, al_at(Hinfo, 4)),
            Cns = (ExtraCns ++ al_at(Hinfo, 5)),
            Wcons = (ExtraWcons ++ al_vec_get_or(Hinfo, 6, nil)),
            Ps = al_nth(2, F),
            After = al_cdr(al_cdr(al_cdr(F))),
            HasRet = xae_return_arrow_p(After),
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
            Cinfo = xae_split_contracts_loop(Rem, nil, nil, nil),
            Env0 = xae_t18b_bind_params_env(Ps, #{}),
            Fnm = string:lowercase(al_str(al_at(Hinfo, 0))),
            Ctx1 = al_put(Ctx, 4, Fnm),
            xae_t18b_audit_param_tys(Ps, Smap, Tpset, Effset),
            case al_truthy(HasRet) of
                true -> xae_t18b_audit_ty_expr(al_car(al_cdr(After)), Smap, Tpset, Effset);
                false -> true
            end,
            xae_t18b_audit_exprs(al_at(Cinfo, 3), Env0, Tpset, Effset, Cns, Wcons, Ctx1)
    end.

%% Audits one top-level form for Wave-T18B static rules (`dyn` object safety in decls, `pack-dyn`, `:where` effects).
% local
% -spec xae_t18b_audit_top(any(), any()) -> boolean().
xae_t18b_audit_top(F, Ctx) ->
    case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F))))) of
        true -> xae_t18b_audit_expr(F, #{}, #{}, #{}, nil, nil, Ctx);
        false ->
            H = string:lowercase(al_str(al_car(F))),
            Smap = al_at(Ctx, 0),
            case (H =:= "progn") of
                true -> xae_t18b_audit_forms(al_cdr(F), Ctx);
                false -> case ((H =:= "struct") orelse (H =:= "defstruct")) of
                    true -> Hi = xae_parse_type_hdr(al_car(al_cdr(F)), "Struct error"),
                    Tpset = xae_tparam_set(al_at(Hi, 2), #{}),
                    Effset = xae_evar_effps(al_at(Hi, 2), #{}),
                    xae_t18b_audit_ty_list(al_cdr(al_cdr(F)), Smap, Tpset, Effset);
                    false -> case (H =:= "data") of
                        true -> Hi_1 = xae_parse_type_hdr(al_car(al_cdr(F)), "Data error"),
                        Tpset_1 = xae_tparam_set(al_at(Hi_1, 2), #{}),
                        Effset_1 = xae_evar_effps(al_at(Hi_1, 2), #{}),
                        xae_t18b_audit_ty_list(al_cdr(al_cdr(F)), Smap, Tpset_1, Effset_1);
                        false -> case (H =:= "type") of
                            true -> case (al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
                                true ->
                                    Hi_2 = xae_parse_type_alias_hdr(al_car(al_cdr(F))),
                                    Tps = al_at(Hi_2, 2),
                                    Tpset_2 = xae_tparam_set(Tps, #{}),
                                    Effset_2 = xae_evar_effps(Tps, #{}),
                                    xae_t18b_audit_ty_expr(al_nth(2, F), Smap, Tpset_2, Effset_2);
                                false -> true
                            end;
                            false -> case (H =:= "trait") of
                                true -> true;
                                false -> case (H =:= "impl") of
                                    true -> xae_t18b_audit_impl(al_cdr(F), Ctx);
                                    false -> case al_truthy(xae_impl_def_head_p(al_car(F))) of
                                        true -> xae_t18b_audit_def(F, #{}, #{}, nil, nil, Ctx);
                                        false -> case ((H =:= "export") orelse
                                            (H =:= "extern-c") orelse
                                            (H =:= "export-c") orelse
                                            (H =:= "defmacro") orelse
                                            (H =:= "__xa_mod_priv_meta") orelse
                                            (H =:= "__xa_type_meta")) of
                                            true -> true;
                                            false -> xae_t18b_audit_expr(F, #{}, #{}, #{}, nil, nil, Ctx)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Audits all method definitions inside an `impl` form under its impl-level type/effect parameters and constraints.
% local
% -spec xae_t18b_audit_impl(any(), any()) -> boolean().
xae_t18b_audit_impl(Args, Ctx) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> true;
        false ->
            Smap = al_at(Ctx, 0),
            Isp = case al_truthy(xae_t15_impl_par_form_p(Args)) of
                true ->
                    (not al_truthy(xae_impl_plain_hdr_p(al_car(Args), Smap)));
                false -> nil
            end,
            Items = case al_truthy(Isp) of
                true -> al_cdr(al_cdr(Args));
                false -> al_cdr(Args)
            end,
            case al_truthy(Isp) of
                true ->
                    {values, Tps, Eps, Cns, Wcons} = xae_parse_fn_tparams_loop(al_car(Args), "impl", #{}, nil, nil, nil),
                    Tpset = xae_tparam_set(Tps, #{}),
                    Effset = xae_tparam_set(Eps, #{}),
                    Cns2 = xae_t15_merge_unary_wcons(Wcons, Tpset, Cns),
                    xae_t18b_audit_impl_items(Items, Tpset, Effset, Cns2, Wcons, Ctx);
                false -> xae_t18b_audit_impl_items(Items, #{}, #{}, nil, nil, Ctx)
            end
    end.

%% Audits each `(def ...)` and `(:type ...)` entry inside an `impl` block.
% local
% -spec xae_t18b_audit_impl_items(any(), any(), any(), any(), any(), any()) -> boolean().
xae_t18b_audit_impl_items(Items, Tpset, Effset, Cns, Wcons, Ctx) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> true;
        false ->
            It = al_car(Items),
            case ((is_list(It) andalso It =/= []) andalso al_truthy(xae_impl_def_head_p(al_car(It)))) of
                true -> xae_t18b_audit_def(It, Tpset, Effset, Cns, Wcons, Ctx);
                false -> case (al_truthy(xae_t15_assoc_form_p(It)) andalso (xae_proper_list_len_loop(It, 0) =:= 3)) of
                    true -> xae_t18b_audit_ty_expr(al_nth(2, It), al_at(Ctx, 0), Tpset, Effset);
                    false -> true
                end
            end,
            xae_t18b_audit_impl_items(al_cdr(Items), Tpset, Effset, Cns, Wcons, Ctx)
    end.

%% Audits every top-level form in `forms`.
% local
% -spec xae_t18b_audit_forms(any(), any()) -> boolean().
xae_t18b_audit_forms(Forms, Ctx) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> true;
        false ->
            xae_t18b_audit_top(al_car(Forms), Ctx),
            xae_t18b_audit_forms(al_cdr(Forms), Ctx)
    end.

%% Registers both plain and generic struct constructors into `smap` for Wave-T15 raw type inference.
xae_t18b_reg_struct_ctor(F, Smap) ->
    Hdr = al_car(al_cdr(F)),
    case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= []))) of
        true -> Sn = string:lowercase(al_str(Hdr)),
        Mp = xae_split_mod_prefix(Sn),
        Mk = (al_car(Mp) ++ "make-" ++ al_cdr(Mp)),
        al_put(Smap, al_sym(("__t15_ctor:" ++ Mk)), al_sym(Sn));
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
            is_atom(al_car(Hdr)) andalso
            (not al_null(al_car(Hdr)))) of
            true -> Hi = xae_parse_type_hdr(Hdr, "Struct error"),
            Sn_1 = al_at(Hi, 0),
            Tps = al_at(Hi, 2),
            Mp_1 = xae_split_mod_prefix(Sn_1),
            Mk_1 = (al_car(Mp_1) ++ "make-" ++ al_cdr(Mp_1)),
            Rfs = xae_defstruct_raw_fields(al_cdr(al_cdr(F)), xae_tparam_set(Tps, #{}), Smap),
            Ftys = xae_t18b_struct_ftys(Rfs, nil),
            al_put(Smap, al_sym(("__t15_gctor:" ++ Mk_1)), al_vec([Sn_1, Tps, Ftys]));
            false -> Smap
        end
    end.

%% Infers an instantiated generic struct type for `(make-S arg ...)` during Wave-T15 raw type inference.
xae_t18b_infer_t15_gctor(Grec, Args, Env, Ctx) ->
    Sn = al_at(Grec, 0),
    Tps = al_at(Grec, 1),
    Ftys = al_at(Grec, 2),
    Ctpset = xae_tparam_set(Tps, #{}),
    Atys = xae_t15_infer_arg_tys(Args, Env, Ctx, nil),
    {values, Ok, B} = xae_t15_match_ty_list(Ftys, Atys, Ctpset, al_at(Ctx, 0), #{}),
    case (al_truthy(Ok) andalso al_truthy(xae_t12s_subset_map_p(Tps, B))) of
        true -> al_cons(al_sym(Sn), xae_t18b_lookup_tps(Tps, B, nil));
        false -> nil
    end.

%% Post-load Wave-T18B static audit over `forms` once all traits and impls are registered in `smap`.
% -spec xae_t18b_audit_program(any(), any()) -> boolean().
xae_t18b_audit_program(Forms, Smap) ->
    case (not al_truthy(xae_t18b_prog_needs_audit_p(Forms, Smap))) of
        true -> true;
        false -> xae_t18b_audit_forms(Forms, xae_t18b_collect_ctx(Forms, Smap))
    end.

%% Constraint entries `#(trait param-index)` of a definition's `:where` clause that determine an effect variable
%% of its capability clause: the constraint's first type argument must be the declared type of a parameter
%% (index -1 when none is, so the call is charged the trait's upper bound).
xae_t18b_caps_wspec(Wcons, Params, Effset, Acc) ->
    case (not (is_list(Wcons) andalso Wcons =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Wcons),
            case ((is_tuple(C) andalso element(1, C) =:= al_vec) andalso
                (al_at(C, 0) =:= trait) andalso
                al_pairp(al_at(C, 2)) andalso
                al_truthy(xae_caps_mentions_p(al_cdr(al_at(C, 2)), Effset))) of
                true ->
                    xae_t18b_caps_wspec(
                        al_cdr(Wcons),
                        Params,
                        Effset,
                        al_cons(al_vec([
                            string:lowercase(al_str(al_at(C, 1))),
                            xae_t18b_param_of_type(Params, al_car(al_at(C, 2)), 0)
                        ]), Acc)
                    );
                false -> xae_t18b_caps_wspec(al_cdr(Wcons), Params, Effset, Acc)
            end
    end.

%% Index of the first parameter annotated exactly with type `ty`, or -1.
% -spec xae_t18b_param_of_type(any(), any(), integer()) -> integer().
xae_t18b_param_of_type(Ps, Ty, I) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> -1;
        false -> case (al_pairp(al_car(Ps)) andalso
            al_pairp(al_cdr(al_car(Ps))) andalso
            (xae_format_sexp(al_car(al_cdr(al_car(Ps)))) =:= xae_format_sexp(Ty))) of
            true -> I;
            false -> xae_t18b_param_of_type(al_cdr(Ps), Ty, al_wrap((I + 1)))
        end
    end.

%% Capabilities the instances selected by constraint entries may use: the exact effects of the impl a concrete
%% argument selects, else the trait's upper bound (every capability any of its impls names), which bounds every
%% instance, parameterized impls included.
% -spec xae_t18b_caps_wspec_ub(any(), any(), any()) -> integer().
xae_t18b_caps_wspec_ub(Ws, ArgVals, Genv) ->
    case (not (is_list(Ws) andalso Ws =/= [])) of
        true -> 0;
        false ->
            W = al_car(Ws),
            Tr = al_at(W, 0),
            I = al_at(W, 1),
            Smap = xae_genv_structs(Genv),
            V = case ((I >= 0) andalso (I < xae_proper_list_len_loop(ArgVals, 0))) of
                true -> al_nth(I, ArgVals);
                false -> nil
            end,
            Ty = case (I >= 0) of
                true -> xae_trait_val_tyname(V, Smap);
                false -> nil
            end,
            R = case (Ty =:= nil orelse Ty =:= []) of
                true -> nil;
                false -> xae_t18b_eff_of(Tr, [al_sym(Ty)], Smap, 0)
            end,
            M = case (al_truthy(R) andalso al_truthy(xae_t18b_caps_lists_concrete_p(al_cdr(R)))) of
                true -> xae_t18b_caps_lists_mask(al_cdr(R), 0);
                false -> xae_t18b_trait_caps_ub(Tr, Smap)
            end,
            (M bor xae_t18b_caps_wspec_ub(al_cdr(Ws), ArgVals, Genv))
    end.

%% True when normalized effect lists name only capabilities (no effect variable left open).
% -spec xae_t18b_caps_lists_concrete_p(any()) -> boolean().
xae_t18b_caps_lists_concrete_p(Ls) ->
    case (not (is_list(Ls) andalso Ls =/= [])) of
        true -> true;
        false -> case al_truthy(xae_t18b_caps_names_p(al_car(Ls))) of
            true -> xae_t18b_caps_lists_concrete_p(al_cdr(Ls));
            false -> nil
        end
    end.

%% True when every `"!cap"` of a normalized effect list is a capability name.
% -spec xae_t18b_caps_names_p(any()) -> boolean().
xae_t18b_caps_names_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> true;
        false -> case (is_list(al_car(Xs)) andalso
            (al_len(al_car(Xs)) > 1) andalso
            al_truthy(xae_cap_name_valid_p(al_sub(al_car(Xs), 1, al_len(al_car(Xs)))))) of
            true -> xae_t18b_caps_names_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% OR of the capability masks of normalized effect lists.
% -spec xae_t18b_caps_lists_mask(any(), integer()) -> integer().
xae_t18b_caps_lists_mask(Ls, Acc) ->
    case (not (is_list(Ls) andalso Ls =/= [])) of
        true -> Acc;
        false -> xae_t18b_caps_lists_mask(al_cdr(Ls), (Acc bor xae_t18b_caps_names_mask(al_car(Ls), 0)))
    end.

%% OR of the capability masks of one normalized effect list.
% -spec xae_t18b_caps_names_mask(any(), integer()) -> integer().
xae_t18b_caps_names_mask(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> case (is_list(al_car(Xs)) andalso (al_len(al_car(Xs)) > 1)) of
            true -> M = xae_cap_name_mask(al_sub(al_car(Xs), 1, al_len(al_car(Xs)))),
            xae_t18b_caps_names_mask(
                al_cdr(Xs),
                case (M > 0) of
                    true -> (Acc bor M);
                    false -> Acc
                end
            );
            false -> xae_t18b_caps_names_mask(al_cdr(Xs), Acc)
        end
    end.

%% Upper bound on any instance's effects for trait `tr`: every capability named in an effect argument of any impl.
% -spec xae_t18b_trait_caps_ub(string(), any()) -> integer().
xae_t18b_trait_caps_ub(Tr, Smap) ->
    xae_t18b_impl_effs_ub(maps:keys(Smap), ("__impl_eff:" ++ (Tr ++ ":")), Smap, 0).

%% Worker of `xae-t18b-trait-caps-ub` over the type registry keys.
% -spec xae_t18b_impl_effs_ub(any(), string(), any(), integer()) -> integer().
xae_t18b_impl_effs_ub(Ks, Pfx, Smap, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            Ks2 = case is_atom(K) of
                true -> al_str(K);
                false -> ""
            end,
            Hit = ((al_len(Ks2) >= al_len(Pfx)) andalso (al_sub(Ks2, 0, al_len(Pfx)) =:= Pfx)),
            Rec = case al_truthy(Hit) of
                true -> maps:get(K, Smap, nil);
                false -> nil
            end,
            M = case (not (is_tuple(Rec) andalso element(1, Rec) =:= al_vec)) of
                true -> 0;
                false -> case (al_at(Rec, 0) =:= conc) of
                    true -> xae_t18b_caps_lists_mask(al_at(Rec, 1), 0);
                    false -> xae_t18b_caps_raw_mask(al_at(Rec, 4), 0)
                end
            end,
            xae_t18b_impl_effs_ub(al_cdr(Ks), Pfx, Smap, (Acc bor M))
    end.

%% Capability mask of the concrete capabilities in raw impl effect arguments (variables skipped).
% -spec xae_t18b_caps_raw_mask(any(), integer()) -> integer().
xae_t18b_caps_raw_mask(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> case (is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs)))) of
            true -> S = string:lowercase(al_str(al_car(Xs))),
            M = case (al_len(S) > 1) of
                true -> xae_cap_name_mask(al_sub(S, 1, al_len(S)));
                false -> 0
            end,
            xae_t18b_caps_raw_mask(
                al_cdr(Xs),
                case (M > 0) of
                    true -> (Acc bor M);
                    false -> Acc
                end
            );
            false -> case al_pairp(al_car(Xs)) of
                true -> xae_t18b_caps_raw_mask(al_cdr(Xs), xae_t18b_caps_raw_mask(al_car(Xs), Acc));
                false -> xae_t18b_caps_raw_mask(al_cdr(Xs), Acc)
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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

