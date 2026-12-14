% [Alien pure view (erlang) | 149 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_tref_pure_tok_p/1, xa_tref_evar_name/1, xa_tref_efftok_p/1, xa_tref_efflist_p/1, xa_tref_efflist_p1/1, xa_tref_effarg_p/1, xa_tref_split_args/1, xa_tref_split_args_loop/2, xa_tref_str_lt/2, xa_tref_str_lt_loop/5, xa_tref_ins/3, xa_tref_norm/2, xa_tref_norm_loop/3, xa_tref_union/2, xa_tref_set_eq_p/2, xa_tref_show/1, xa_tref_var_ok_p/3, xa_tref_var_word/1, xa_tref_hdr_eps/4, xa_tref_hdr_types/2, xa_tref_hdr_evars/2, xa_tref_eff_ok_p/2, xa_tref_chk_clause/4, xa_tref_chk_sig_vars/4, xa_tref_occ_loop/3, xa_tref_strs_p/1, xa_tref_cov_head_p/1, xa_tref_occ_fn/3, xa_tref_occ_seed/2, xa_tref_variances/4, xa_tref_chk_trait/3, xa_tref_chk_recs/3, xa_tref_trec_eff/1, xa_tref_trec_eps/1, xa_tref_trec_vars/1, xa_tref_trec_with_eff/2, xa_tref_subst/2, xa_tref_subst_elems/3, xa_tref_pure_sym_p/1, xa_tref_drop_pure_clause/2, xa_tref_subst1/2, xa_tref_mentions_p/2, xa_tref_mentions_p1/2, xa_tref_subst_ps/3, xa_tref_put_nth/4, xa_tref_sigma_recs/3, xa_tref_sig_tail/2, xa_tref_mk_sigma/3, xa_tref_impl_raw_hdr/1, xa_tref_strip_app/1, xa_tref_impl_effargs/1, xa_tref_where_kw_p/1, xa_tref_pimpl_split/5, xa_tref_effarg_set/5, xa_tref_chk_set_vars/6, xa_tref_effarg_sets/6, xa_tref_pad/3, xa_tref_wcons/5, xa_tref_wc_sets/5, xa_tref_first_undeclared/2, xa_tref_determined_p/2, xa_tref_in_sets_p/2, xa_tref_chk_determined/3, xa_tref_chk_shorthand/3, xa_tref_chk_short_1/4, xa_tref_merge_ivars/3, xa_tref_unary_traits/3, xa_tref_impl_eff/8, xa_tref_pimpl_hps/3, xa_tref_reg/7, xa_tref_inst_effs/4, xa_tref_pimpl_effs/5, xa_tref_norm_sets/3, xa_tref_det_sigma/6, xa_tref_det_union/6, xa_tref_inst_effs1/4, xa_tref_union_at/4, xa_tref_subst_tys/3, xa_tref_bang_names/2, xa_tref_undet/3, xa_tref_spec_effenv/5, xa_tref_det_only/3, xa_tref_chk_econs/5, xa_tref_chk_positions/8, xa_tref_hdr_econs/4, xa_tref_spec_parts/2, xa_tref_subst_body/2, xa_tref_subst_params/3, xa_tref_subst_body_elems/3, xa_tref_subst_body1/2, xa_tref_subst_bnds/3, xa_tref_scope_sets/4, xa_tref_find_econ/3, xa_tref_stub/10, xa_tref_wrap_charge/2, xa_tref_gen_charge/4, xa_tref_gen_sigma/5, xa_tref_pos_map/3, xa_tref_keep_mapped/4, xa_tref_stub_fn/7, xa_tref_open_syms/3, xa_tref_sym_names/2, xa_tref_evar_syms/2, xa_tref_meta2_trait_slot/1, xa_tref_meta_wcons/2, xa_tref_meta_tyargs/2, xa_tref_meta_sets/2, xa_tref_meta2_impl_slot/1, xa_tref_pimpl_split_raw/3, xa_tref_pimpl_tparams/1, xa_tref_xif_t18_p/1, xa_tref_meta_eff_p/1, xa_tref_eff_kw_p/1, xa_tref_meta_ep_p/1, xa_tref_meta_eps_p/2, xa_tref_meta_vars_p/2, xa_tref_valid_trait_slot_p/1, xa_tref_valid_meth_effs_p/2, xa_tref_set_ok_p/2, xa_tref_meta_earg_p/2, xa_tref_meta_eargs_p/2, xa_tref_meta_wcon_p/3, xa_tref_meta_tyarg_p/2, xa_tref_meta_wcon_args_p/4, xa_tref_meta_det_p/2, xa_tref_meta_named_p/2, xa_tref_meta_arg_names_p/2, xa_tref_valid_impl_slot_p/2, xa_tref_meta_wcons_p/3, xa_tref_any_in_p/2, xa_tref_ivars_clean_p/1, xa_tref_unpub_set/1, xa_tref_unpub_sets/2, xa_tref_unpub_wcon/1, xa_tref_unpub_wcon_loop/4, xa_tref_unpub_wcons/2, xa_tref_seed_impl/6, xa_tref_read_type/1, xa_tref_chk_items_t18/3, xa_tref_super_effs/5, xa_tref_chk_super_args/3, xa_tref_eff_ok_all_p/2, xa_tref_with_super_effs/2, xa_tref_inv_mapped/4, xa_tref_seffs_mention_p/2, xa_tref_mentions_name_p/2, xa_tref_trec_seffs/1, xa_tref_super_scope/5, xa_tref_effarg_sets_s/3]).

%% Tests whether a lowercase effect token is the explicit empty effect set, which the effect normal form drops.
xa_tref_pure_tok_p(E) ->
    (E =:= "!pure").

%% Lowercase name (without `!`) of a symbol that is a valid effect variable, the def-header classifier's rule:
%% not `!pure`, `!unique`, a capability or an FBIP base; nil for anything else.
xa_tref_evar_name(X) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
        true ->
            Raw = al_str(X),
            case ((al_len(Raw) < 2) orelse
                al_null((al_at(Raw, 0) =:= 33)) orelse
                (string_find(Raw, "/", 0) >= 0)) of
                true -> nil;
                false ->
                    Low = string:lowercase(al_sub(Raw, 1, al_len(Raw))),
                    case ((Low =:= "pure") orelse
                        (Low =:= "unique") orelse
                        al_truthy(xa_cap_name_valid_p(Low)) orelse
                        al_truthy(xa_type_fbip_base_p(Low))) of
                        true -> nil;
                        false -> Low
                    end
            end;
        false -> nil
    end.

%% Tests whether a datum is an effect token symbol: a capability, `!pure` or an effect variable (never an FBIP base).
xa_tref_efftok_p(X) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (not al_null(xa_eff_token_name(X))) andalso
        al_null((string:lowercase(al_str(X)) =:= "!unique"))).

%% Tests whether every element of a proper list is an effect token or a nested effect list.
xa_tref_efflist_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case al_truthy(xa_tref_efftok_p(al_car(Xs))) of
                true -> xa_tref_efflist_p(al_cdr(Xs));
                false -> case (al_pairp(al_car(Xs)) andalso al_truthy(xa_tref_efflist_p1(al_car(Xs)))) of
                    true -> xa_tref_efflist_p(al_cdr(Xs));
                    false -> nil
                end
            end
        end
    end.

%% Indirection keeping `xa-tref-efflist-p` free of non-tail direct self-recursion.
xa_tref_efflist_p1(Xs) ->
    xa_tref_efflist_p(Xs).

%% Tests whether a datum is an effect argument of an impl head or a constraint: an effect token, or a non-empty
%% list of them (`(!io !fs)`). A type target never qualifies (uniqueness-annotated types are not effect tokens).
xa_tref_effarg_p(X) ->
    case is_atom(X) of
        true -> xa_tref_efftok_p(X);
        false -> case (is_list(X) andalso X =/= []) of
            true -> case al_truthy(xa_asm_proper_list_p(X)) of true -> xa_tref_efflist_p(X); false -> nil end;
            false -> nil
        end
    end.

%% Splits trailing effect arguments off an application's argument list, returning `(types . effect-args)`.
xa_tref_split_args(Xs) ->
    xa_tref_split_args_loop(lists:reverse(Xs), nil).

%% Walk of `xa-tref-split-args` over the reversed list, collecting effect arguments from the end.
xa_tref_split_args_loop(Rxs, Effs) ->
    case ((is_list(Rxs) andalso Rxs =/= []) andalso al_truthy(xa_tref_effarg_p(al_car(Rxs)))) of
        true -> xa_tref_split_args_loop(al_cdr(Rxs), al_cons(al_car(Rxs), Effs));
        false -> al_cons(lists:reverse(Rxs), Effs)
    end.

%% Tests whether string `a` sorts strictly before string `b` by byte value.
xa_tref_str_lt(A, B) ->
    xa_tref_str_lt_loop(A, B, 0, al_len(A), al_len(B)).

%% Byte walk of `xa-tref-str-lt`.
xa_tref_str_lt_loop(A, B, I, Na, Nb) ->
    case (I >= Nb) of
        true -> nil;
        false -> case (I >= Na) of
            true -> true;
            false -> case (al_at(A, I) < al_at(B, I)) of
                true -> true;
                false -> case (al_at(A, I) > al_at(B, I)) of
                    true -> nil;
                    false -> xa_tref_str_lt_loop(A, B, (I + 1), Na, Nb)
                end
            end
        end
    end.

%% Inserts one string into a sorted, duplicate-free list.
xa_tref_ins(S, Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_obj_wasm_bs(Acc, [S]);
        false -> case (S =:= al_car(Xs)) of
            true -> xa_obj_wasm_bs(Acc, Xs);
            false -> case al_truthy(xa_tref_str_lt(S, al_car(Xs))) of
                true -> xa_obj_wasm_bs(Acc, al_cons(S, Xs));
                false -> xa_tref_ins(S, al_cdr(Xs), al_cons(al_car(Xs), Acc))
            end
        end
    end.

%% Normal form of a raw effect clause under the substitution `sigma` (an AVL from `"!e"` to a normal-form set):
%% symbols, strings and nested lists are flattened, each variable in `sigma` replaced by its (already normal) set,
%% which is never substituted again, `!pure` dropped, duplicates removed and the result sorted. A variable `sigma`
%% does not bind stays as its own `"!e"` atom.
xa_tref_norm(Raw, Sigma) ->
    xa_tref_norm_loop([Raw], Sigma, nil).

%% Explicit-stack walk of `xa-tref-norm`.
xa_tref_norm_loop(Stk, Sigma, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (X =:= nil orelse X =:= []) of
                true -> xa_tref_norm_loop(Rem, Sigma, Acc);
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_tref_norm_loop([al_car(X) | al_cons(al_cdr(X), Rem)], Sigma, Acc);
                    false -> case (is_atom(X) orelse is_list(X)) of
                        true -> S = string:lowercase(al_str(X)),
                        H = case (Sigma =:= nil orelse Sigma =:= []) of
                            true -> nil;
                            false -> xa_avl_get(S, Sigma)
                        end,
                        case al_truthy(xa_tref_pure_tok_p(S)) of
                            true -> xa_tref_norm_loop(Rem, Sigma, Acc);
                            false -> case (not (H =:= nil orelse H =:= [])) of
                                true -> xa_tref_norm_loop(Rem, Sigma, xa_tref_union(al_cdr(H), Acc));
                                false -> xa_tref_norm_loop(Rem, Sigma, xa_tref_ins(S, Acc, nil))
                            end
                        end;
                        false -> xa_tref_norm_loop(Rem, Sigma, Acc)
                    end
                end
            end
    end.

%% Union of two normal-form sets.
xa_tref_union(As, Bs) ->
    case (As =:= nil orelse As =:= []) of
        true -> Bs;
        false -> xa_tref_union(al_cdr(As), xa_tref_ins(al_car(As), Bs, nil))
    end.

%% Tests whether two normal-form sets are equal.
xa_tref_set_eq_p(As, Bs) ->
    (format_sexp(As) =:= format_sexp(Bs)).

%% Display text of a normal-form set for diagnostics: `!pure`, `!fs` or `(!fs !io)`.
xa_tref_show(Set) ->
    case (Set =:= nil orelse Set =:= []) of
        true -> "!pure";
        false -> case al_null(al_cdr(Set)) of
            true -> al_car(Set);
            false -> ("(" ++ (xa_trmp_join(Set, " ", "") ++ ")"))
        end
    end.

%% Tests whether a normal-form set satisfies a required set under a variance: subset (covariant), superset
%% (contravariant) or equality (invariant).
xa_tref_var_ok_p(Var, Eff, Req) ->
    case (Var =:= "co") of
        true -> xa_tr_eff_subset_p(Eff, Req);
        false -> case (Var =:= "contra") of
            true -> xa_tr_eff_subset_p(Req, Eff);
            false -> xa_tref_set_eq_p(Eff, Req)
        end
    end.

%% Diagnostic word of a variance string.
xa_tref_var_word(Var) ->
    case (Var =:= "co") of
        true -> "covariant";
        false -> case (Var =:= "contra") of
            true -> "contravariant";
            false -> "invariant"
        end
    end.

%% Effect parameters of a trait header `(T a ... !e ...)` as lowercase `"!e"` strings, validated: an effect
%% parameter carries no constraints, is a valid effect variable name and is declared once.
xa_tref_hdr_eps(Xs, Disp, Seen, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Xs)) andalso al_truthy(xa_sym_bang_p(al_car(al_car(Xs))))) of
            true -> error(("Trait error: effect parameter " ++ (al_str(al_car(al_car(Xs))) ++ (" of trait " ++ (Disp ++ " cannot carry trait constraints")))));
            false -> case al_null(xa_sym_bang_p(al_car(Xs))) of
                true -> xa_tref_hdr_eps(al_cdr(Xs), Disp, Seen, Acc);
                false -> Nm = xa_tref_evar_name(al_car(Xs)),
                S = string:lowercase(al_str(al_car(Xs))),
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> error(("Trait error: invalid effect parameter " ++ (al_str(al_car(Xs)) ++ (" in the header of trait " ++ Disp))));
                    false -> case al_truthy(xa_sb_has_p(S, Seen)) of
                        true -> error(("Trait error: trait " ++ (Disp ++ (" declares effect parameter " ++ (al_str(al_car(Xs)) ++ " twice")))));
                        false -> xa_tref_hdr_eps(al_cdr(Xs), Disp, xa_avl_put(S, true, Seen), al_cons(S, Acc))
                    end
                end
            end
        end
    end.

%% The header of a trait with its effect parameters removed (the type parameter part `xa-trmp-chk-tparams` reads).
xa_tref_hdr_types(Xs, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_sym_bang_p(al_car(Xs))) of
            true -> xa_tref_hdr_types(al_cdr(Xs), Acc);
            false -> case (al_pairp(al_car(Xs)) andalso al_truthy(xa_sym_bang_p(al_car(al_car(Xs))))) of
                true -> xa_tref_hdr_types(al_cdr(Xs), Acc);
                false -> xa_tref_hdr_types(al_cdr(Xs), al_cons(al_car(Xs), Acc))
            end
        end
    end.

%% Effect parameters `("!e" ...)` of a trait header read from the form alone (declaration-only: Pass A validates
%% them with `xa-tref-hdr-eps`), so a unit's interface instantiates them without the trait record.
xa_tref_hdr_evars(Xs, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_tref_evar_name(al_car(Xs))) of
            true -> xa_tref_hdr_evars(al_cdr(Xs), al_cons(string:lowercase(al_str(al_car(Xs))), Acc));
            false -> xa_tref_hdr_evars(al_cdr(Xs), Acc)
        end
    end.

%% Tests whether a normalized effect name is acceptable in a method clause: a capability, `!pure` or a declared
%% effect parameter of the trait.
xa_tref_eff_ok_p(E, Eps) ->
    case xa_tref_pure_tok_p(E) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_str_in_list_p(E, Eps) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (al_len(E) > 1) of
                        true ->
                            case (al_at(E, 0) =:= 33) of
                                true ->
                                    xa_cap_name_valid_p(al_sub(E, 1, al_len(E)));
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Rule 2: every entry of a method effect clause is a capability, `!pure` or a declared effect parameter.
xa_tref_chk_clause(Effs, Eps, Mdisp, Tdisp) ->
    case al_null((is_list(Effs) andalso Effs =/= [])) of
        true -> true;
        false -> case al_truthy(xa_tref_eff_ok_p(al_car(Effs), Eps)) of
            true -> xa_tref_chk_clause(al_cdr(Effs), Eps, Mdisp, Tdisp);
            false -> error(("Trait error: undeclared effect variable " ++ (al_car(Effs) ++ (" in method " ++ (Mdisp ++ (" of trait " ++ Tdisp))))))
        end
    end.

%% Rule 3 companion: every effect variable written inside a method signature type (a `fn` effect slot) is a
%% declared effect parameter of the trait.
xa_tref_chk_sig_vars(Stk, Eps, Mdisp, Tdisp) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false -> case al_pairp(al_car(Stk)) of
            true -> xa_tref_chk_sig_vars(
                [al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))],
                Eps,
                Mdisp,
                Tdisp
            );
            false -> case (al_truthy(xa_tref_evar_name(al_car(Stk))) andalso
                al_null(xa_str_in_list_p(string:lowercase(al_str(al_car(Stk))), Eps))) of
                true -> error(("Trait error: undeclared effect variable " ++ (string:lowercase(al_str(al_car(Stk))) ++ (" in method " ++ (Mdisp ++ (" of trait " ++ Tdisp))))));
                false -> xa_tref_chk_sig_vars(al_cdr(Stk), Eps, Mdisp, Tdisp)
            end
        end
    end.

%% Polarity walk of rule 5 over `((type . polarity) ...)`: an effect parameter in a `fn` effect slot or a method
%% clause is recorded at the current polarity, a `fn` parameter flips it. Returns the AVL `"!e|+"` / `"!e|-"`.
xa_tref_occ_loop(Stk, Eps, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            Ty = al_car(al_car(Stk)),
            Pol = al_cdr(al_car(Stk)),
            Rem = al_cdr(Stk),
            case (Ty =:= nil orelse Ty =:= []) of
                true -> xa_tref_occ_loop(Rem, Eps, Acc);
                false -> case (is_atom(Ty) orelse is_list(Ty)) of
                    true -> S = string:lowercase(al_str(Ty)),
                    xa_tref_occ_loop(
                        Rem,
                        Eps,
                        case al_truthy(xa_str_in_list_p(S, Eps)) of
                            true ->
                                xa_avl_put(
                                    (S ++ case al_truthy(Pol) of
                                        true -> "|+";
                                        false -> "|-"
                                    end),
                                    true,
                                    Acc
                                );
                            false -> Acc
                        end
                    );
                    false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                        is_atom(al_car(Ty)) andalso
                        (string:lowercase(al_str(al_car(Ty))) =:= "fn") andalso
                        al_pairp(al_cdr(Ty))) of
                        true -> xa_tref_occ_loop(xa_tref_occ_fn(Ty, Pol, Rem), Eps, Acc);
                        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                            (al_truthy(xa_tref_cov_head_p(al_car(Ty))) orelse
                                al_truthy(xa_tref_strs_p(Ty)) orelse
                                al_truthy(xa_tref_efflist_p(Ty)))) of
                            true -> xa_tref_occ_loop(xa_ffi_push_env_exprs(Ty, Pol, Rem), Eps, Acc);
                            false -> case (is_list(Ty) andalso Ty =/= []) of
                                true -> xa_tref_occ_loop(
                                    xa_ffi_push_env_exprs(al_cdr(Ty), Pol, xa_ffi_push_env_exprs(al_cdr(Ty), (not al_truthy(Pol)), Rem)),
                                    Eps,
                                    Acc
                                );
                                false -> xa_tref_occ_loop(Rem, Eps, Acc)
                            end
                        end
                    end
                end
            end
    end.

%% Tests whether a list holds only strings (a parsed method effect clause).
xa_tref_strs_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso is_list(al_car(Xs))) of
            true -> xa_tref_strs_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Tests whether a type constructor head is a builtin container whose element types are read only (covariant
%% positions). Every other applied type, a user struct or data type or a dyn nominal whose own effect parameters
%% may be contravariant, counts its arguments at both polarities, so an effect parameter there is invariant.
xa_tref_cov_head_p(H) ->
    case is_atom(H) of
        true ->
            case (not (H =:= nil orelse H =:= [])) of
                true ->
                    xa_str_in(
                        string:lowercase(al_str(H)),
                        "list",
                        "vec",
                        "pvec",
                        "?",
                        "or",
                        "tuple",
                        "values",
                        "map",
                        "record",
                        "future"
                    );
                false -> nil
            end;
        false -> nil
    end.

%% Pushes the parts of a `(fn (A ...) R [E])` type: arguments at the flipped polarity, result and effect slot at
%% the current one.
xa_tref_occ_fn(Ty, Pol, Rem) ->
    Args = al_nth(1, Ty),
    Tail = al_cdr(al_cdr(Ty)),
    xa_ffi_push_env_exprs(
        case al_truthy(xa_asm_proper_list_p(Args)) of
            true -> Args;
            false -> [Args]
        end,
        (not al_truthy(Pol)),
        xa_ffi_push_env_exprs(Tail, Pol, Rem)
    ).

%% Seeds the polarity walk with each method: its clause and result positive, its parameters negative.
xa_tref_occ_seed(Recs, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> Acc;
        false ->
            R = al_car(Recs),
            xa_tref_occ_seed(
                al_cdr(Recs),
                [al_cons(al_nth(4, R), true) | al_cons(al_cons(al_nth(3, R), true), xa_ffi_push_env_exprs(xa_trmp_pair_tys(al_nth(2, R), nil), nil, Acc))]
            )
    end.

%% Variance strings of each effect parameter from the polarity table, failing on a parameter no method uses.
xa_tref_variances(Eps, Occ, Tdisp, Acc) ->
    case (Eps =:= nil orelse Eps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(Eps),
            P = xa_sb_has_p((E ++ "|+"), Occ),
            N = xa_sb_has_p((E ++ "|-"), Occ),
            case ((P =:= nil orelse P =:= []) andalso (N =:= nil orelse N =:= [])) of
                true -> error(("Trait error: effect parameter " ++ (E ++ (" of trait " ++ (Tdisp ++ " is not used by any method")))));
                false -> xa_tref_variances(
                    al_cdr(Eps),
                    Occ,
                    Tdisp,
                    al_cons(case (al_truthy(P) andalso al_truthy(N)) of
                        true -> "inv";
                        false -> case al_truthy(P) of
                            true -> "co";
                            false -> "contra"
                        end
                    end, Acc)
                )
            end
    end.

%% Rules 2 to 5 over the parsed method records of one trait: validates every clause and signature effect variable
%% and returns the record slot `(eps variances)`, or nil for a trait without effect parameters.
xa_tref_chk_trait(Recs, Eps, Tdisp) ->
    _C = xa_tref_chk_recs(Recs, Eps, Tdisp),
    case (Eps =:= nil orelse Eps =:= []) of
        true -> nil;
        false -> [Eps, xa_tref_variances(Eps, xa_tref_occ_loop(xa_tref_occ_seed(Recs, nil), Eps, nil), Tdisp, nil)]
    end.

%% Clause and signature checks of every method record.
xa_tref_chk_recs(Recs, Eps, Tdisp) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> true;
        false ->
            R = al_car(Recs),
            _C = xa_tref_chk_clause(al_nth(4, R), Eps, al_nth(1, R), Tdisp),
            _S = xa_tref_chk_sig_vars([xa_trmp_pair_tys(al_nth(2, R), nil), al_nth(3, R)], Eps, al_nth(1, R), Tdisp),
            xa_tref_chk_recs(al_cdr(Recs), Eps, Tdisp)
    end.

%% Effect slot `(eps variances)` of a trait record, or nil.
xa_tref_trec_eff(Trec) ->
    xa_nth_safe(8, Trec).

%% Effect parameters `("!e" ...)` of a trait record.
xa_tref_trec_eps(Trec) ->
    S = xa_tref_trec_eff(Trec),
    case (is_list(S) andalso S =/= []) of
        true -> al_car(S);
        false -> nil
    end.

%% Variances of a trait record's effect parameters, in header order.
xa_tref_trec_vars(Trec) ->
    S = xa_tref_trec_eff(Trec),
    case (is_list(S) andalso S =/= []) of
        true -> al_nth(1, S);
        false -> nil
    end.

%% A Wave-T15 trait record extended with its effect slot (slot 7 keeps the seeded defaulted list or nil).
xa_tref_trec_with_eff(Rec, Eff) ->
    case (Eff =:= nil orelse Eff =:= []) of
        true -> Rec;
        false ->
            xa_append_fast(
                Rec,
                case (xa_list_len(Rec) =:= 7) of
                    true -> [nil, Eff];
                    false -> [Eff]
                end
            )
    end.

%% Substitutes the effect variables of `sigma` (an AVL `"!e"` -> normal-form set) inside a type or body: a bare
%% variable becomes its rendered set, an effect list mentioning one is re-normalized; quoted data is left alone.
xa_tref_subst(X, Sigma) ->
    case (Sigma =:= nil orelse Sigma =:= []) of
        true -> X;
        false -> case (X =:= nil orelse X =:= []) of
            true -> X;
            false -> case is_atom(X) of
                true -> H = xa_avl_get(string:lowercase(al_str(X)), Sigma),
                case (al_truthy(H) andalso al_truthy(xa_sym_bang_p(X))) of
                    true -> xa_tr_stub_caps(al_cdr(H));
                    false -> X
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> case (is_atom(al_car(X)) andalso
                        (not al_null(al_car(X))) andalso
                        (string:lowercase(al_str(al_car(X))) =:= "quote")) of
                        true -> X;
                        false -> case (al_truthy(xa_asm_proper_list_p(X)) andalso
                            al_truthy(xa_tref_efflist_p(X)) andalso
                            al_truthy(xa_tref_mentions_p(X, Sigma))) of
                            true -> xa_tr_stub_caps(xa_tref_norm(X, Sigma));
                            false -> case (is_atom(al_car(X)) andalso
                                (not al_null(al_car(X))) andalso
                                (string:lowercase(al_str(al_car(X))) =:= "lambda")) of
                                true -> xa_tref_drop_pure_clause(xa_tref_subst_elems(X, Sigma, nil), nil);
                                false -> xa_tref_subst_elems(X, Sigma, nil)
                            end
                        end
                    end;
                    false -> X
                end
            end
        end
    end.

%% Substitutes inside each element of a list (an improper tail is kept as written), so only a whole list in an
%% element position is ever read as an effect list, never the tail of an enclosing one.
xa_tref_subst_elems(Xs, Sigma, Acc) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_tref_subst_elems(al_cdr(Xs), Sigma, al_cons(xa_tref_subst1(al_car(Xs), Sigma), Acc));
        false -> xa_obj_wasm_bs(Acc, Xs)
    end.

%% Tests whether a datum is the `!pure` symbol, which a definition or lambda clause may not spell out.
xa_tref_pure_sym_p(X) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (string:lowercase(al_str(X)) =:= "!pure")).

%% Removes a `!pure` clause written right after `-> R` in a lambda form (left there by substituting a pure set).
xa_tref_drop_pure_clause(Xs, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> xa_obj_wasm_bs(Acc, Xs);
        false -> case (is_atom(al_car(Xs)) andalso
            (al_str(al_car(Xs)) =:= "->") andalso
            al_pairp(al_cdr(Xs)) andalso
            al_pairp(al_cdr(al_cdr(Xs))) andalso
            al_truthy(xa_tref_pure_sym_p(al_nth(2, Xs)))) of
            true -> xa_obj_wasm_bs(Acc, [al_car(Xs) | al_cons(al_nth(1, Xs), al_cdr(al_cdr(al_cdr(Xs))))]);
            false -> xa_tref_drop_pure_clause(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Indirection keeping `xa-tref-subst` free of non-tail direct self-recursion.
xa_tref_subst1(X, Sigma) ->
    xa_tref_subst(X, Sigma).

%% Tests whether a flat or nested effect list names a variable bound by `sigma`.
xa_tref_mentions_p(X, Sigma) ->
    case (X =:= nil orelse X =:= []) of
        true -> nil;
        false -> case (is_list(X) andalso X =/= []) of
            true -> case xa_tref_mentions_p1(al_car(X), Sigma) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_tref_mentions_p1(al_cdr(X), Sigma)
            end;
            false -> case is_atom(X) of
                true -> (not al_null(xa_avl_get(string:lowercase(al_str(X)), Sigma)));
                false -> nil
            end
        end
    end.

%% Indirection keeping `xa-tref-mentions-p` free of non-tail direct self-recursion.
xa_tref_mentions_p1(X, Sigma) ->
    xa_tref_mentions_p(X, Sigma).

%% Substitutes `sigma` in the declared types of a parsed parameter list `((name . type) ...)`.
xa_tref_subst_ps(Ps, Sigma, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_tref_subst_ps(
                al_cdr(Ps),
                Sigma,
                al_cons(al_cons(al_car(al_car(Ps)), xa_tref_subst(al_cdr(al_car(Ps)), Sigma)), Acc)
            )
    end.

%% Replaces element `i` of a list.
xa_tref_put_nth(Xs, I, V, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (I =:= 0) of
            true -> xa_obj_wasm_bs(Acc, al_cons(V, al_cdr(Xs)));
            false -> xa_tref_put_nth(al_cdr(Xs), (I - 1), V, al_cons(al_car(Xs), Acc))
        end
    end.

%% Trait method records instantiated at one impl's effect substitution (rules 8 and 15): parameter and result
%% types, the effect clause (in normal form) and a default body all see `sigma`.
xa_tref_sigma_recs(Recs, Sigma, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            R = al_car(Recs),
            R2 = xa_tref_put_nth(R, 2, xa_tref_subst_ps(al_nth(2, R), Sigma, nil), nil),
            R3 = xa_tref_put_nth(R2, 3, xa_tref_subst(al_nth(3, R), Sigma), nil),
            R4 = xa_tref_put_nth(R3, 4, xa_tref_norm(al_nth(4, R), Sigma), nil),
            R7 = case al_null(xa_nth_safe(7, R)) of
                true -> R4;
                false -> xa_tref_put_nth(R4, 7, xa_tref_subst(al_nth(7, R), Sigma), nil)
            end,
            xa_tref_sigma_recs(al_cdr(Recs), Sigma, al_cons(R7, Acc))
    end.

%% A `def` tail `(params [-> R] [clause] body ...)` instantiated at `sigma` as `xa-tref-sigma-recs` instantiates a
%% method record: parameter and result types substituted, the clause in normal form (a pure one dropped, as a `def`
%% may not spell `!pure`) and the body kept as written. A nil `sigma` keeps the tail unchanged.
xa_tref_sig_tail(Tl, Sigma) ->
    case ((Sigma =:= nil orelse Sigma =:= []) orelse al_null((is_list(Tl) andalso Tl =/= []))) of
        true -> Tl;
        false ->
            Sig = xa_split_defun_sig(al_cdr(Tl)),
            Set = case al_truthy(al_nth(2, Sig)) of
                true -> xa_tref_norm(al_nth(3, Sig), Sigma);
                false -> nil
            end,
            Rest = case (Set =:= nil orelse Set =:= []) of
                true -> al_nth(4, Sig);
                false -> al_cons(xa_tr_stub_caps(Set), al_nth(4, Sig))
            end,
            al_cons(xa_tref_subst(al_car(Tl), Sigma), case al_truthy(al_car(Sig)) of
    true -> ['->' | al_cons(xa_tref_subst(al_nth(1, Sig), Sigma), Rest)];
    false -> Rest
end)
    end.

%% Builds the substitution AVL from parallel lists of effect parameter names and normal-form sets.
xa_tref_mk_sigma(Eps, Sets, Acc) ->
    case (Eps =:= nil orelse Eps =:= []) of
        true -> Acc;
        false ->
            xa_tref_mk_sigma(
                al_cdr(Eps),
                case (is_list(Sets) andalso Sets =/= []) of
                    true -> al_cdr(Sets);
                    false -> nil
                end,
                xa_avl_put(
                    al_car(Eps),
                    case (is_list(Sets) andalso Sets =/= []) of
                        true -> al_car(Sets);
                        false -> nil
                    end,
                    Acc
                )
            )
    end.

%% The trait application of an impl form exactly as written (effect arguments included).
xa_tref_impl_raw_hdr(F) ->
    case al_truthy(xa_trmp_pimpl_form_p(F)) of
        true -> al_nth(2, F);
        false -> case al_pairp(al_cdr(F)) of
            true -> al_nth(1, F);
            false -> nil
        end
    end.

%% Strips trailing effect arguments from a trait application `(Trait T ... E ...)`.
xa_tref_strip_app(H) ->
    case ((is_list(H) andalso H =/= []) andalso al_pairp(al_cdr(H))) of
        true -> al_cons(al_car(H), al_car(xa_tref_split_args(al_cdr(H))));
        false -> H
    end.

%% Trailing effect arguments of an impl form's trait application.
xa_tref_impl_effargs(F) ->
    H = xa_tref_impl_raw_hdr(F),
    case ((is_list(H) andalso H =/= []) andalso al_pairp(al_cdr(H))) of
        true -> al_cdr(xa_tref_split_args(al_cdr(H)));
        false -> nil
    end.

%% Tests whether a datum is the `:where` keyword.
xa_tref_where_kw_p(X) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (string:lowercase(al_str(X)) =:= ":where")).

%% Splits a parameterized impl's parameter list into `(type-params effect-params where-constraints)`, the effect
%% parameters as validated lowercase `"!e"` strings.
xa_tref_pimpl_split(Xs, Tdisp, Tps, Eps, Seen) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> [lists:reverse(Tps), lists:reverse(Eps), nil];
        false -> case al_truthy(xa_tref_where_kw_p(al_car(Xs))) of
            true -> [lists:reverse(Tps), lists:reverse(Eps), al_cdr(Xs)];
            false -> case al_truthy(xa_sym_bang_p(al_car(Xs))) of
                true -> Nm = xa_tref_evar_name(al_car(Xs)),
                S = string:lowercase(al_str(al_car(Xs))),
                case ((Nm =:= nil orelse Nm =:= []) orelse al_truthy(xa_sb_has_p(S, Seen))) of
                    true -> error(("Impl error: invalid effect parameter " ++ (al_str(al_car(Xs)) ++ (" of impl of trait " ++ Tdisp))));
                    false -> xa_tref_pimpl_split(al_cdr(Xs), Tdisp, Tps, al_cons(S, Eps), xa_avl_put(S, true, Seen))
                end;
                false -> xa_tref_pimpl_split(al_cdr(Xs), Tdisp, al_cons(al_car(Xs), Tps), Eps, Seen)
            end
        end
    end.

%% Normal form of one effect argument, every variable it names checked against the declared effect parameters
%% `ieps` (a concrete impl declares none, so any variable fails with the rule 7 message).
xa_tref_effarg_set(A, Ieps, Tdisp, Tydisp, Pimpl) ->
    Set = xa_tref_norm(A, nil),
    xa_tref_chk_set_vars(Set, Set, Ieps, Tdisp, Tydisp, Pimpl).

%% Variable check of `xa-tref-effarg-set`, returning the set.
xa_tref_chk_set_vars(Xs, Set, Ieps, Tdisp, Tydisp, Pimpl) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Set;
        false -> case (al_truthy(xa_tref_eff_ok_p(al_car(Xs), nil)) orelse
            al_truthy(xa_str_in_list_p(al_car(Xs), Ieps))) of
            true -> xa_tref_chk_set_vars(al_cdr(Xs), Set, Ieps, Tdisp, Tydisp, Pimpl);
            false -> case (Pimpl =:= nil orelse Pimpl =:= []) of
                true -> error(("Impl error: concrete impl of trait " ++ (Tdisp ++ (" for " ++ (Tydisp ++ (" cannot use effect variable " ++ al_car(Xs)))))));
                false -> error(("Impl error: impl of trait " ++ (Tdisp ++ (" for " ++ (Tydisp ++ (" uses undeclared effect variable " ++ al_car(Xs)))))))
            end
        end
    end.

%% Normal-form sets of a list of effect arguments.
xa_tref_effarg_sets(As, Ieps, Tdisp, Tydisp, Pimpl, Acc) ->
    case al_null((is_list(As) andalso As =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_tref_effarg_sets(
                al_cdr(As),
                Ieps,
                Tdisp,
                Tydisp,
                Pimpl,
                al_cons(xa_tref_effarg_set(al_car(As), Ieps, Tdisp, Tydisp, Pimpl), Acc)
            )
    end.

%% Pads a list of sets with pure sets up to length n.
xa_tref_pad(Sets, N, Acc) ->
    case (N =< 0) of
        true -> lists:reverse(Acc);
        false -> case (is_list(Sets) andalso Sets =/= []) of
            true -> xa_tref_pad(al_cdr(Sets), (N - 1), al_cons(al_car(Sets), Acc));
            false -> xa_tref_pad(nil, (N - 1), al_cons(nil, Acc))
        end
    end.

%% Parses the `:where` effect constraints of a parameterized impl or a generic header into
%% `((trait-low (type ...) (set ...)) ...)`; equality constraints are skipped and every variable a set names
%% must be one of `ieps`.
xa_tref_wcons(Cs, Ieps, Ctxname, Ctx, Acc) ->
    case al_null((is_list(Cs) andalso Cs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_null(al_pairp(al_car(Cs))) orelse
            al_truthy(xa_trmp_eq_con_p(al_car(Cs))) orelse
            al_null(is_atom(al_car(al_car(Cs))))) of
            true -> xa_tref_wcons(al_cdr(Cs), Ieps, Ctxname, Ctx, Acc);
            false -> C = al_car(Cs),
            Tlow = string:lowercase(al_str(al_car(C))),
            Sp = xa_tref_split_args(al_cdr(C)),
            Trec = xa_trmp_trec(Tlow, Ctx),
            N = xa_list_len(xa_tref_trec_eps(Trec)),
            _N = case (xa_list_len(al_cdr(Sp)) > N) of
                true -> error(("Type error: constraint " ++ (format_sexp(C) ++ (" in " ++ (Ctxname ++ (" gives more effect arguments than trait " ++ (al_str(al_car(C)) ++ " declares")))))));
                false -> true
            end,
            Sets = xa_tref_pad(xa_tref_wc_sets(al_cdr(Sp), Ieps, C, Ctxname, nil), N, nil),
            xa_tref_wcons(al_cdr(Cs), Ieps, Ctxname, Ctx, al_cons([Tlow, al_car(Sp), Sets], Acc))
        end
    end.

%% Normal-form effect arguments of one constraint, variables checked against `ieps`.
xa_tref_wc_sets(As, Ieps, C, Ctxname, Acc) ->
    case al_null((is_list(As) andalso As =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Set = xa_tref_norm(al_car(As), nil),
            Bad = xa_tref_first_undeclared(Set, Ieps),
            case al_truthy(Bad) of
                true -> error(("Type error: undeclared effect variable " ++ (Bad ++ (" in constraint " ++ (format_sexp(C) ++ (" of " ++ Ctxname))))));
                false -> xa_tref_wc_sets(al_cdr(As), Ieps, C, Ctxname, al_cons(Set, Acc))
            end
    end.

%% First entry of a set that is neither a capability nor one of `ieps`, or nil.
xa_tref_first_undeclared(Set, Ieps) ->
    case (Set =:= nil orelse Set =:= []) of
        true -> nil;
        false -> case (al_truthy(xa_tref_eff_ok_p(al_car(Set), nil)) orelse
            al_truthy(xa_str_in_list_p(al_car(Set), Ieps))) of
            true -> xa_tref_first_undeclared(al_cdr(Set), Ieps);
            false -> al_car(Set)
        end
    end.

%% Tests whether an effect parameter occurs in the effect position of a parsed constraint list.
xa_tref_determined_p(E, Wcons) ->
    case (Wcons =:= nil orelse Wcons =:= []) of
        true -> nil;
        false -> case al_truthy(xa_tref_in_sets_p(E, al_nth(2, al_car(Wcons)))) of
            true -> true;
            false -> xa_tref_determined_p(E, al_cdr(Wcons))
        end
    end.

%% Tests whether a name occurs in any set of a list.
xa_tref_in_sets_p(E, Sets) ->
    case (Sets =:= nil orelse Sets =:= []) of
        true -> nil;
        false -> case al_truthy(xa_str_in_list_p(E, al_car(Sets))) of
            true -> true;
            false -> xa_tref_in_sets_p(E, al_cdr(Sets))
        end
    end.

%% Rule 9: every effect parameter of a parameterized impl is determined by one of its `:where` constraints.
xa_tref_chk_determined(Ieps, Wcons, Tdisp) ->
    case (Ieps =:= nil orelse Ieps =:= []) of
        true -> true;
        false -> case al_truthy(xa_tref_determined_p(al_car(Ieps), Wcons)) of
            true -> xa_tref_chk_determined(al_cdr(Ieps), Wcons, Tdisp);
            false -> error(("Impl error: effect parameter " ++ (al_car(Ieps) ++ (" of impl of trait " ++ (Tdisp ++ " is not determined by a :where constraint")))))
        end
    end.

%% Rule 10: a constraint shorthand `(a Trait)` naming an effect-parameterized trait is rejected.
xa_tref_chk_shorthand(Cps, Ctxname, Ctx) ->
    case (Cps =:= nil orelse Cps =:= []) of
        true -> true;
        false -> _C = xa_tref_chk_short_1(al_car(al_car(Cps)), al_cdr(al_car(Cps)), Ctxname, Ctx),
        xa_tref_chk_shorthand(al_cdr(Cps), Ctxname, Ctx)
    end.

%% Checks the traits of one shorthand-constrained parameter.
xa_tref_chk_short_1(V, Ts, Ctxname, Ctx) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> true;
        false -> case al_pairp(xa_tref_trec_eps(xa_trmp_trec(string:lowercase(al_str(al_car(Ts))), Ctx))) of
            true -> Tn = al_str(al_car(Ts)),
            error(("Type error: constraint (" ++ (V ++ (" " ++ (Tn ++ (") in " ++ (Ctxname ++ (" must give the effect arguments of trait " ++ (Tn ++ ("; write :where (" ++ (Tn ++ (" " ++ (V ++ " !e)")))))))))))));
            false -> xa_tref_chk_short_1(V, al_cdr(Ts), Ctxname, Ctx)
        end
    end.

%% Adds the traits of every unary `:where` constraint `(Trait v)` to the matching impl variable's bound list, so
%% instance selection checks them like shorthand bounds.
xa_tref_merge_ivars(Ivars, Wcons, Acc) ->
    case (Ivars =:= nil orelse Ivars =:= []) of
        true -> lists:reverse(Acc);
        false ->
            V = al_car(Ivars),
            xa_tref_merge_ivars(
                al_cdr(Ivars),
                Wcons,
                al_cons(al_cons(al_car(V), xa_append_fast(al_cdr(V), xa_tref_unary_traits(al_car(V), Wcons, nil))), Acc)
            )
    end.

%% Trait names of the unary constraints naming one variable.
xa_tref_unary_traits(V, Wcons, Acc) ->
    case (Wcons =:= nil orelse Wcons =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_null(al_cdr(al_nth(1, al_car(Wcons)))) andalso
            is_atom(al_car(al_nth(1, al_car(Wcons)))) andalso
            (string:lowercase(al_str(al_car(al_nth(1, al_car(Wcons))))) =:= V)) of
            true -> xa_tref_unary_traits(V, al_cdr(Wcons), al_cons(al_car(al_car(Wcons)), Acc));
            false -> xa_tref_unary_traits(V, al_cdr(Wcons), Acc)
        end
    end.

%% Effect analysis of one impl: validates its effect arguments, effect parameters and `:where` constraints and
%% returns `(sigma sets ieps wcons)`, `sigma` binding the trait's effect parameters to the impl's arguments.
xa_tref_impl_eff(F, Trec, Tdisp, Tydisp, Pimpl, Ieps, Wcs, Ctx) ->
    Teps = xa_tref_trec_eps(Trec),
    Eargs = xa_tref_impl_effargs(F),
    _K = case (xa_list_len(Eargs) > xa_list_len(Teps)) of
        true -> error(("Impl error: impl of trait " ++ (Tdisp ++ (" for " ++ (Tydisp ++ (" gives " ++ (al_str(xa_list_len(Eargs)) ++ (" effect arguments, but the trait declares " ++ (al_str(xa_list_len(Teps)) ++ " effect parameters")))))))));
        false -> true
    end,
    Sets = xa_tref_pad(xa_tref_effarg_sets(Eargs, Ieps, Tdisp, Tydisp, Pimpl, nil), xa_list_len(Teps), nil),
    Wcons = xa_tref_wcons(Wcs, Ieps, ("impl of trait " ++ Tdisp), Ctx, nil),
    _D = xa_tref_chk_determined(Ieps, Wcons, Tdisp),
    [xa_tref_mk_sigma(Teps, Sets, nil), Sets, Ieps, Wcons].

%% Header symbols a parameterized impl's templates take: its type parameters (shorthand bounds kept), its effect
%% parameters and its `:where` tail, so Pass B checks the constraints like any constrained generic.
xa_tref_pimpl_hps(Hps, Ieps, Wcs) ->
    xa_append_fast(
        Hps,
        xa_append_fast(
            xa_mac_strs_to_syms(Ieps, nil),
            case (is_list(Wcs) andalso Wcs =/= []) of
                true -> al_cons(':where', Wcs);
                false -> nil
            end
        )
    ).

%% Registers one impl's effect record: `ie:<trait>|<ident>` -> sets for a concrete impl, `pe:<trait>|<comp>` ->
%% `(ieps sets wcons)` for a parameterized one; an impl of a trait without effect parameters records nothing.
xa_tref_reg(Tlow, Trec, Pimpl, Ident, Comp, Ie, Ctx) ->
    case al_null(xa_tref_trec_eps(Trec)) of
        true -> Ctx;
        false -> case al_truthy(Pimpl) of
            true -> xa_avl_put(("pe:" ++ xa_tr_k2(Tlow, Comp)), [al_nth(2, Ie), al_nth(1, Ie), al_nth(3, Ie)], Ctx);
            false -> xa_avl_put(("ie:" ++ xa_tr_k2(Tlow, Ident)), al_nth(1, Ie), Ctx)
        end
    end.

%% Normal-form effect sets of the instance of a trait at a concrete tuple, one per effect parameter: a concrete
%% impl's recorded arguments, a parameterized impl's arguments with its determined parameters bound to the union
%% of their constraints' instance effects, and pure sets for an impl with no record (Wave-T11 seeding).
xa_tref_inst_effs(Tlow, Tys, Ctx, D) ->
    Trec = xa_trmp_trec(Tlow, Ctx),
    N = xa_list_len(xa_tref_trec_eps(Trec)),
    Ident = xa_trmp_tuple_ident(Tys),
    Ie = case (al_truthy(Ident) andalso (N > 0)) of
        true -> xa_avl_get(("ie:" ++ xa_tr_k2(Tlow, Ident)), Ctx);
        false -> nil
    end,
    case (N =:= 0) of
        true -> nil;
        false -> case (not (Ie =:= nil orelse Ie =:= [])) of
            true -> al_cdr(Ie);
            false -> case ((D > xa_tr_depth_cap()) orelse
                (al_truthy(Ident) andalso al_truthy(xa_sb_has_p(("i:" ++ xa_tr_k2(Tlow, Ident)), Ctx)))) of
                true -> xa_tref_pad(nil, N, nil);
                false -> xa_tref_pimpl_effs(Tlow, Tys, N, Ctx, D)
            end
        end
    end.

%% The parameterized-impl case of `xa-tref-inst-effs`.
xa_tref_pimpl_effs(Tlow, Tys, N, Ctx, D) ->
    Pm = xa_trmp_match_pimpl(Tys, xa_trmp_pp_of(Tlow, Ctx)),
    Pe = case (Pm =:= nil orelse Pm =:= []) of
        true -> nil;
        false -> xa_avl_get(("pe:" ++ xa_tr_k2(Tlow, xa_trmp_patterns_comp(al_car(al_car(Pm)), nil))), Ctx)
    end,
    case (Pe =:= nil orelse Pe =:= []) of
        true -> xa_tref_pad(nil, N, nil);
        false ->
            Info = al_cdr(Pe),
            Sigma = xa_tref_det_sigma(al_nth(0, Info), al_nth(2, Info), al_cdr(Pm), Ctx, D, nil),
            xa_tref_pad(xa_tref_norm_sets(al_nth(1, Info), Sigma, nil), N, nil)
    end.

%% Normal forms of a list of sets under a substitution.
xa_tref_norm_sets(Sets, Sigma, Acc) ->
    case (Sets =:= nil orelse Sets =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_tref_norm_sets(al_cdr(Sets), Sigma, al_cons(xa_tref_norm(al_car(Sets), Sigma), Acc))
    end.

%% Binds each determined effect parameter to the union, over the constraints naming it, of the constraint
%% instance's effects at that position; `env` instantiates the constraints' type arguments.
xa_tref_det_sigma(Eps, Wcons, Env, Ctx, D, Acc) ->
    case (Eps =:= nil orelse Eps =:= []) of
        true -> Acc;
        false ->
            xa_tref_det_sigma(
                al_cdr(Eps),
                Wcons,
                Env,
                Ctx,
                D,
                xa_avl_put(al_car(Eps), xa_tref_det_union(al_car(Eps), Wcons, Env, Ctx, D, nil), Acc)
            )
    end.

%% Union of the instance effects at every constraint position naming one parameter.
xa_tref_det_union(E, Wcons, Env, Ctx, D, Acc) ->
    case (Wcons =:= nil orelse Wcons =:= []) of
        true -> Acc;
        false ->
            W = al_car(Wcons),
            Sets = al_nth(2, W),
            Hit = xa_tref_in_sets_p(E, Sets),
            Inst = case al_truthy(Hit) of
                true -> xa_tref_inst_effs1(al_car(W), xa_tref_subst_tys(al_nth(1, W), Env, nil), Ctx, (D + 1));
                false -> nil
            end,
            xa_tref_det_union(
                E,
                al_cdr(Wcons),
                Env,
                Ctx,
                D,
                case al_truthy(Hit) of
                    true -> xa_tref_union_at(E, Sets, Inst, Acc);
                    false -> Acc
                end
            )
    end.

%% Indirection keeping `xa-tref-inst-effs` free of direct self-recursion through the determination walk.
xa_tref_inst_effs1(Tlow, Tys, Ctx, D) ->
    xa_tref_inst_effs(Tlow, Tys, Ctx, D).

%% Adds to `acc` the instance set of each position whose constraint set names `e`.
xa_tref_union_at(E, Sets, Inst, Acc) ->
    case (Sets =:= nil orelse Sets =:= []) of
        true -> Acc;
        false -> case al_truthy(xa_str_in_list_p(E, al_car(Sets))) of
            true -> xa_tref_union_at(
                E,
                al_cdr(Sets),
                case (is_list(Inst) andalso Inst =/= []) of
                    true -> al_cdr(Inst);
                    false -> nil
                end,
                xa_tref_union(
                    case (is_list(Inst) andalso Inst =/= []) of
                        true -> al_car(Inst);
                        false -> nil
                    end,
                    Acc
                )
            );
            false -> xa_tref_union_at(
                E,
                al_cdr(Sets),
                case (is_list(Inst) andalso Inst =/= []) of
                    true -> al_cdr(Inst);
                    false -> nil
                end,
                Acc
            )
        end
    end.

%% Instantiates a list of types at a substitution.
xa_tref_subst_tys(Tys, Env, Acc) ->
    case al_null((is_list(Tys) andalso Tys =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_tref_subst_tys(al_cdr(Tys), Env, al_cons(xa_tr_subst_env(al_car(Tys), Env), Acc))
    end.

%% `"!e"` strings of a list of bare effect parameter names (`xa-parse-fn-hdr` reports them without the `!`).
xa_tref_bang_names(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_tref_bang_names(al_cdr(Xs), al_cons(("!" ++ al_car(Xs)), Acc))
    end.

%% Bare names of the header effect parameters `effenv` does not determine (they stay in a specialized header).
xa_tref_undet(Names, Effenv, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_sb_has_p(("!" ++ al_car(Names)), Effenv)) of
            true -> xa_tref_undet(al_cdr(Names), Effenv, Acc);
            false -> xa_tref_undet(al_cdr(Names), Effenv, al_cons(al_car(Names), Acc))
        end
    end.

%% The determined effect parameters of one specialization (rule 13) as an AVL `"!e"` -> set, after checking every
%% effect constraint by variance (rule 12) at the specialization's types.
xa_tref_spec_effenv(Econs, Eps, Tyenv, Fname, Ctx) ->
    case (Econs =:= nil orelse Econs =:= []) of
        true -> nil;
        false ->
            Det = xa_tref_det_sigma(xa_tref_det_only(Eps, Econs, nil), Econs, Tyenv, Ctx, 0, nil),
            _C = xa_tref_chk_econs(Econs, Tyenv, Det, Fname, Ctx),
            Det
    end.

%% The effect parameters of a list that some constraint determines.
xa_tref_det_only(Eps, Econs, Acc) ->
    case (Eps =:= nil orelse Eps =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_tref_determined_p(al_car(Eps), Econs)) of
            true -> xa_tref_det_only(al_cdr(Eps), Econs, al_cons(al_car(Eps), Acc));
            false -> xa_tref_det_only(al_cdr(Eps), Econs, Acc)
        end
    end.

%% Rule 12 over every effect constraint of a specialization.
xa_tref_chk_econs(Econs, Tyenv, Det, Fname, Ctx) ->
    case (Econs =:= nil orelse Econs =:= []) of
        true -> true;
        false ->
            W = al_car(Econs),
            Tys = xa_tref_subst_tys(al_nth(1, W), Tyenv, nil),
            Trec = xa_trmp_trec(al_car(W), Ctx),
            Inst = xa_tref_inst_effs(al_car(W), Tys, Ctx, 0),
            _C = xa_tref_chk_positions(
                xa_tref_trec_eps(Trec),
                xa_tref_trec_vars(Trec),
                Inst,
                al_nth(2, W),
                Det,
                xa_tr_trait_disp(al_car(W), Ctx),
                Tys,
                Fname
            ),
            xa_tref_chk_econs(al_cdr(Econs), Tyenv, Det, Fname, Ctx)
    end.

%% Variance check of each effect position of one constraint at its instance effects.
xa_tref_chk_positions(Teps, Vars, Inst, Sets, Det, Tdisp, Tys, Fname) ->
    case ((Teps =:= nil orelse Teps =:= []) orelse al_null((is_list(Sets) andalso Sets =/= []))) of
        true -> true;
        false -> Eff = case (is_list(Inst) andalso Inst =/= []) of
            true -> al_car(Inst);
            false -> nil
        end,
        Req = xa_tref_norm(al_car(Sets), Det),
        Var = case (is_list(Vars) andalso Vars =/= []) of
            true -> al_car(Vars);
            false -> "inv"
        end,
        case al_truthy(xa_tref_var_ok_p(Var, Eff, Req)) of
            true ->
                xa_tref_chk_positions(
                    al_cdr(Teps),
                    case (is_list(Vars) andalso Vars =/= []) of
                        true -> al_cdr(Vars);
                        false -> nil
                    end,
                    case (is_list(Inst) andalso Inst =/= []) of
                        true -> al_cdr(Inst);
                        false -> nil
                    end,
                    al_cdr(Sets),
                    Det,
                    Tdisp,
                    Tys,
                    Fname
                );
            false ->
                error(xa_ffi_join_strs(
    [
        "Type error: impl ",
        Tdisp,
        " for ",
        case al_null(al_cdr(Tys)) of
            true -> xa_tr_ty_show(al_car(Tys));
            false -> xa_trmp_tuple_show(Tys)
        end,
        " has effects ",
        xa_tref_show(Eff),
        " incompatible with ",
        xa_tref_show(Req),
        " required by ",
        Fname,
        " (",
        xa_tref_var_word(Var),
        " effect parameter ",
        al_car(Teps),
        ")"
    ],
    ""
))
        end
    end.

%% Effect constraints `((trait (type ...) (set ...)) ...)` of a definition header's `:where` tail, the variables
%% checked against the header's own effect parameters.
xa_tref_hdr_econs(Hdr, Eps, Fname, Ctx) ->
    Where = case (is_list(Hdr) andalso Hdr =/= []) of
        true -> xa_trmp_split_where(al_cdr(Hdr));
        false -> nil
    end,
    case (Where =:= nil orelse Where =:= []) of
        true -> nil;
        false -> xa_tref_wcons(Where, xa_tref_bang_names(Eps, nil), Fname, Ctx, nil)
    end.

%% One specialization's pieces with the determined effects substituted: `(params ret-spec clause body)`.
xa_tref_spec_parts(G, Effenv) ->
    [
        xa_tref_subst(al_nth(2, G), Effenv),
        xa_tref_subst(al_nth(4, G), Effenv),
        xa_tref_subst(al_nth(6, G), Effenv),
        xa_tref_subst_body(al_nth(7, G), Effenv)
    ].

%% Substitutes determined effects inside a body's type positions only: lambda headers (parameter types, result
%% type and effect clause), `pack-dyn` specs, and typed `let`/`let*`/`par-let`/`bind`/`mv-let` binders.
%% Expressions are walked but never rewritten, so a variable that happens to be spelled `!e` keeps its name.
xa_tref_subst_body(X, Sigma) ->
    case ((Sigma =:= nil orelse Sigma =:= []) orelse al_null((is_list(X) andalso X =/= []))) of
        true -> X;
        false -> case al_truthy(xa_trdyn_head_p(X, "quote")) of
            true -> X;
            false -> case (al_truthy(xa_trdyn_head_p(X, "pack-dyn")) andalso
                al_pairp(al_cdr(X)) andalso
                al_truthy(xa_asm_proper_list_p(X))) of
                true -> [al_car(X) | al_cons(xa_tref_subst(al_nth(1, X), Sigma), xa_tref_subst_body_elems(al_cdr(al_cdr(X)), Sigma, nil))];
                false -> case (al_truthy(xa_trdyn_head_p(X, "lambda")) andalso
                    al_pairp(al_cdr(X)) andalso
                    al_truthy(xa_asm_proper_list_p(X))) of
                    true -> Body = al_nth(4, xa_parse_lambda_hdr(al_cdr(X))),
                    Nh = (xa_list_len(X) - xa_list_len(Body)),
                    xa_tref_drop_pure_clause(
                        xa_append_fast(
                            xa_tref_subst(xa_list_head_n_acc(X, Nh, nil), Sigma),
                            xa_tref_subst_body_elems(Body, Sigma, nil)
                        ),
                        nil
                    );
                    false -> case ((al_truthy(xa_trdyn_head_p(X, "let")) orelse
                            al_truthy(xa_trdyn_head_p(X, "let*")) orelse
                            al_truthy(xa_trdyn_head_p(X, "par-let"))) andalso
                        al_pairp(al_cdr(X)) andalso
                        al_truthy(xa_asm_proper_list_p(al_nth(1, X)))) of
                        true -> [al_car(X) | al_cons(xa_tref_subst_bnds(al_nth(1, X), Sigma, nil), xa_tref_subst_body_elems(al_cdr(al_cdr(X)), Sigma, nil))];
                        false -> case ((al_truthy(xa_trdyn_head_p(X, "bind")) orelse al_truthy(xa_trdyn_head_p(X, "mv-let"))) andalso
                            al_pairp(al_cdr(X)) andalso
                            al_truthy(xa_asm_proper_list_p(al_nth(1, X)))) of
                            true -> [al_car(X) | al_cons(xa_tref_subst_params(al_nth(1, X), Sigma, nil), xa_tref_subst_body_elems(al_cdr(al_cdr(X)), Sigma, nil))];
                            false -> xa_tref_subst_body_elems(X, Sigma, nil)
                        end
                    end
                end
            end
        end
    end.

%% Typed `bind` / `mv-let` parameter entries `(name T ...)` with `T` substituted and refinement predicates walked.
xa_tref_subst_params(Ps, Sigma, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> xa_rev_prepend(Acc, Ps);
        false ->
            P = al_car(Ps),
            xa_tref_subst_params(
                al_cdr(Ps),
                Sigma,
                al_cons(case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                    true -> [al_car(P) | al_cons(xa_tref_subst(al_nth(1, P), Sigma), xa_tref_subst_body_elems(al_cdr(al_cdr(P)), Sigma, nil))];
                    false -> P
                end, Acc)
            )
    end.

%% `xa-tref-subst-body` over each element of a list (a dotted tail kept as written).
xa_tref_subst_body_elems(Xs, Sigma, Acc) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_tref_subst_body_elems(al_cdr(Xs), Sigma, al_cons(xa_tref_subst_body1(al_car(Xs), Sigma), Acc));
        false -> xa_rev_prepend(Acc, Xs)
    end.

%% Indirection keeping `xa-tref-subst-body` free of non-tail direct self-recursion.
xa_tref_subst_body1(X, Sigma) ->
    xa_tref_subst_body(X, Sigma).

%% Typed `let` binders `((name T) init)` with `T` substituted; every init walked as a body.
xa_tref_subst_bnds(Bs, Sigma, Acc) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> xa_rev_prepend(Acc, Bs);
        false ->
            B = al_car(Bs),
            xa_tref_subst_bnds(
                al_cdr(Bs),
                Sigma,
                al_cons(case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                    true ->
                        [
                            case (al_pairp(al_car(B)) andalso al_pairp(al_cdr(al_car(B)))) of
                                true -> [al_car(al_car(B)), xa_tref_subst(al_nth(1, al_car(B)), Sigma)];
                                false -> al_car(B)
                            end,
                            xa_tref_subst_body1(al_nth(1, B), Sigma)
                        ];
                    false -> B
                end, Acc)
            )
    end.

%% Effect sets the in-scope constraint of the current template gives an effect-parameterized trait at a tuple
%% (rule 14), or `'none` when no constraint of the template matches it.
xa_tref_scope_sets(Tlow, Tuple, Tps, Ctx) ->
    G = xa_avl_get(("g:" ++ xa_trmp_cur_fn(Tps)), Ctx),
    case (G =:= nil orelse G =:= []) of
        true -> none;
        false ->
            Keys = xa_trmp_keys(Tuple, nil),
            Econs = xa_nth_safe(14, al_cdr(G)),
            R = xa_tref_find_econ(Tlow, Keys, Econs),
            case (R =:= none) of
                true -> xa_tref_super_scope(Tlow, Keys, Econs, Econs, Ctx);
                false -> R
            end
    end.

%% Sets of the first constraint of a list naming `tlow` at the type keys `keys`, or `'none`.
xa_tref_find_econ(Tlow, Keys, Econs) ->
    case (Econs =:= nil orelse Econs =:= []) of
        true -> none;
        false -> case ((al_car(al_car(Econs)) =:= Tlow) andalso
            (Keys =:= xa_trmp_keys(al_nth(1, al_car(Econs)), nil))) of
            true -> al_nth(2, al_car(Econs));
            false -> xa_tref_find_econ(Tlow, Keys, al_cdr(Econs))
        end
    end.

%% Stub of a trait call on an open tuple inside a check copy (rule 14), with the method's effects and signature
%% instantiated at the in-scope constraint's effect arguments, as `(form type state)`. The call goes to a generated
%% private polymorphic stub function (`xa-tref-stub-fn`), so a callback carrying the template's effect variable is
%% an effect-checked argument of a direct call. When no constraint matches, the trait's own variables stay and the
%% capability checker rejects them (fail closed).
xa_tref_stub(Tlow, Trec, Mrec, Ptys, Rty, Args, Tuple, Tps, Ctx, St) ->
    Teps = xa_tref_trec_eps(Trec),
    Sets = case (Teps =:= nil orelse Teps =:= []) of
        true -> none;
        false -> xa_tref_scope_sets(Tlow, Tuple, Tps, Ctx)
    end,
    case (Sets =:= none) of
        true -> [xa_trmp_stub_call(Mrec, Ptys, Rty, Args), Rty, St];
        false ->
            Sigma = xa_tref_mk_sigma(Teps, Sets, nil),
            Effs = xa_tref_norm(al_nth(4, Mrec), Sigma),
            R = xa_tref_stub_fn(
                Tlow,
                al_nth(1, Mrec),
                xa_tref_subst(Ptys, Sigma),
                xa_tref_subst(Rty, Sigma),
                Effs,
                Tps,
                St
            ),
            [xa_tref_wrap_charge(Effs, al_cons(al_sym(al_car(R)), Args)), xa_tref_subst(Rty, Sigma), al_cdr(R)]
    end.

%% Wraps a check-copy call so the copy is charged `effs` (rule 14): a zero-argument typed stub of type
%% `(fn () i64 effs)` is called first, so a template that does not declare the instantiated effect variables
%% fails the capability check however the wrapped call binds its own effect parameters.
xa_tref_wrap_charge(Effs, Form) ->
    case (Effs =:= nil orelse Effs =:= []) of
        true -> Form;
        false ->
            Fty = [fn, nil, i64, xa_tr_stub_caps(Effs)],
            Lam = [lambda, nil, '->', i64, [error, "unreachable effect charge"]],
            [
                progn,
                ['let', [['__xat_stub', ['__xa_uniq', nil, Lam, [quote, Fty]]]], [funcall, '__xat_stub']],
                Form
            ]
    end.

%% Effects a constrained generic call inside a check copy is charged (rule 14): the callee's declared clause with
%% each of its determined effect parameters mapped to the caller's in-scope constraint sets at the call's types;
%% parameters no in-scope constraint determines are left to the callee's own call-site binding.
xa_tref_gen_charge(G, Benv, Tps, Ctx) ->
    Econs = xa_nth_safe(14, G),
    Sigma = case (Econs =:= nil orelse Econs =:= []) of
        true -> nil;
        false -> xa_tref_gen_sigma(Econs, Benv, Tps, Ctx, nil)
    end,
    case (Sigma =:= nil orelse Sigma =:= []) of
        true -> nil;
        false ->
            xa_tref_norm(
                xa_tref_keep_mapped(
                    xa_tref_norm(al_nth(6, G), nil),
                    xa_tref_bang_names(al_nth(11, G), nil),
                    Sigma,
                    nil
                ),
                Sigma
            )
    end.

%% Maps each callee effect parameter a constraint position names alone to the caller's set at that position.
xa_tref_gen_sigma(Econs, Benv, Tps, Ctx, Acc) ->
    case (Econs =:= nil orelse Econs =:= []) of
        true -> Acc;
        false ->
            W = al_car(Econs),
            Tys = xa_tref_subst_tys(al_nth(1, W), Benv, nil),
            Sets = xa_tref_scope_sets(al_car(W), Tys, Tps, Ctx),
            xa_tref_gen_sigma(
                al_cdr(Econs),
                Benv,
                Tps,
                Ctx,
                case (Sets =:= none) of
                    true -> Acc;
                    false -> xa_tref_pos_map(al_nth(2, W), Sets, Acc)
                end
            )
    end.

%% Binds `"!e"` -> caller set for each position whose callee set is exactly one variable.
xa_tref_pos_map(Csets, Sets, Acc) ->
    case ((Csets =:= nil orelse Csets =:= []) orelse al_null((is_list(Sets) andalso Sets =/= []))) of
        true -> Acc;
        false -> case (al_pairp(al_car(Csets)) andalso
            al_null(al_cdr(al_car(Csets))) andalso
            al_truthy(xa_tref_evar_name(al_sym(al_car(al_car(Csets)))))) of
            true -> xa_tref_pos_map(
                al_cdr(Csets),
                al_cdr(Sets),
                xa_avl_put(
                    al_car(al_car(Csets)),
                    xa_tref_union(
                        al_car(Sets),
                        begin
                            H = xa_avl_get(al_car(al_car(Csets)), Acc),
                            case al_truthy(H) of
                                true -> al_cdr(H);
                                false -> nil
                            end
                        end
                    ),
                    Acc
                )
            );
            false -> xa_tref_pos_map(al_cdr(Csets), al_cdr(Sets), Acc)
        end
    end.

%% Drops the callee's own effect parameters that `sigma` does not map from a set (before substitution, so a
%% caller variable spelled like a callee one is never dropped).
xa_tref_keep_mapped(Set, Ceps, Sigma, Acc) ->
    case (Set =:= nil orelse Set =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_truthy(xa_str_in_list_p(al_car(Set), Ceps)) andalso
            al_null(xa_sb_has_p(al_car(Set), Sigma))) of
            true -> xa_tref_keep_mapped(al_cdr(Set), Ceps, Sigma, Acc);
            false -> xa_tref_keep_mapped(al_cdr(Set), Ceps, Sigma, al_cons(al_car(Set), Acc))
        end
    end.

%% The private stub function for one instantiated method signature, built once per signature: header type
%% parameters are the template variables the signature mentions, header effect parameters its effect variables,
%% and its body never runs (check copies are dead code). Returns `(name . state)`.
xa_tref_stub_fn(Tlow, M, Ptys, Rty, Effs, Tps, St) ->
    Key = ("stb:" ++ format_sexp([Tlow, M, Ptys, Rty, Effs])),
    Hit = xa_avl_get(Key, al_nth(0, St)),
    case al_truthy(Hit) of
        true -> al_cons(al_cdr(Hit), St);
        false ->
            Old = xa_avl_get(" ?dynths", al_nth(0, St)),
            Name = ("__xat_stub_" ++ (xa_tr_zenc(Tlow) ++ ("_" ++ (xa_tr_zenc(xa_tr_base_name(M)) ++ ("_" ++ al_str(xa_list_len(
    case (Old =:= nil orelse Old =:= []) of
        true -> nil;
        false -> al_cdr(Old)
    end
))))))),
            Tvs = xa_tref_open_syms([Ptys, Rty], Tps, nil),
            Evs = xa_tref_evar_syms([Ptys, Rty, Effs], nil),
            Hdr = case ((Tvs =:= nil orelse Tvs =:= []) andalso (Evs =:= nil orelse Evs =:= [])) of
                true -> al_sym(Name);
                false -> al_cons(al_sym(Name), xa_append_fast(Tvs, Evs))
            end,
            Body = [[error, ("unreachable trait method stub " ++ M)]],
            Tail = case (Effs =:= nil orelse Effs =:= []) of
                true -> Body;
                false -> al_cons(xa_tr_stub_caps(Effs), Body)
            end,
            F = ['defun-local' | [Hdr | [xa_tr_stub_params(Ptys, 0, nil) | ['->' | al_cons(Rty, Tail)]]]],
            S0 = xa_avl_put(Key, Name, al_nth(0, St)),
            [Name | [
    xa_avl_put(
        " ?dynths",
        al_cons(F, case (Old =:= nil orelse Old =:= []) of
            true -> nil;
            false -> al_cdr(Old)
        end),
        S0
    ),
    al_nth(1, St),
    al_nth(2, St)
]]
    end.

%% Template type-variable symbols (keys of the abstract mode map) a type list mentions, in first-seen order.
xa_tref_open_syms(Stk, Tps, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_pairp(al_car(Stk)) of
            true -> xa_tref_open_syms([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Tps, Acc);
            false -> case (is_atom(al_car(Stk)) andalso
                (not al_null(al_car(Stk))) andalso
                al_null(xa_sym_bang_p(al_car(Stk))) andalso
                al_truthy(xa_sb_has_p(string:lowercase(al_str(al_car(Stk))), Tps)) andalso
                al_null(xa_str_in_list_p(string:lowercase(al_str(al_car(Stk))), xa_tref_sym_names(Acc, nil)))) of
                true -> xa_tref_open_syms(al_cdr(Stk), Tps, al_cons(al_sym(string:lowercase(al_str(al_car(Stk)))), Acc));
                false -> xa_tref_open_syms(al_cdr(Stk), Tps, Acc)
            end
        end
    end.

%% Lowercase names of a symbol list.
xa_tref_sym_names(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_tref_sym_names(al_cdr(Xs), al_cons(string:lowercase(al_str(al_car(Xs))), Acc))
    end.

%% Effect-variable symbols (`!e`, as symbols or strings) a list of types and sets mentions, without repeats.
xa_tref_evar_syms(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_pairp(al_car(Stk)) of
            true -> xa_tref_evar_syms([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Acc);
            false -> case ((is_atom(al_car(Stk)) orelse is_list(al_car(Stk))) andalso
                (not al_null(al_car(Stk))) andalso
                al_truthy(xa_tref_evar_name(al_sym(al_str(al_car(Stk))))) andalso
                al_null(xa_str_in_list_p(string:lowercase(al_str(al_car(Stk))), xa_tref_sym_names(Acc, nil)))) of
                true -> xa_tref_evar_syms(al_cdr(Stk), al_cons(al_sym(string:lowercase(al_str(al_car(Stk)))), Acc));
                false -> xa_tref_evar_syms(al_cdr(Stk), Acc)
            end
        end
    end.

%% Optional 9th element of a trait's `__xa_trait_meta2` record: `(:eff ("!e" ...) ("co" ...))`, nil without effects.
xa_tref_meta2_trait_slot(Trec) ->
    S = xa_tref_trec_eff(Trec),
    case (is_list(S) andalso S =/= []) of
        true -> [[':eff', al_car(S), al_nth(1, S)]];
        false -> nil
    end.

%% Constraint entries `("<trait>" "<tyarg>" ... (set ...) ...)` of a `:where` tail for an impl's meta2 record.
xa_tref_meta_wcons(Cs, Acc) ->
    case al_null((is_list(Cs) andalso Cs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_null(al_pairp(al_car(Cs))) orelse
            al_truthy(xa_trmp_eq_con_p(al_car(Cs))) orelse
            al_null(is_atom(al_car(al_car(Cs))))) of
            true -> xa_tref_meta_wcons(al_cdr(Cs), Acc);
            false -> Sp = xa_tref_split_args(al_cdr(al_car(Cs))),
            xa_tref_meta_wcons(
                al_cdr(Cs),
                al_cons(al_cons(string:lowercase(al_str(al_car(al_car(Cs)))), xa_append_fast(xa_tref_meta_tyargs(al_car(Sp), nil), xa_tref_meta_sets(al_cdr(Sp), nil))), Acc)
            )
        end
    end.

%% Lowercase strings of constraint type arguments.
xa_tref_meta_tyargs(Tys, Acc) ->
    case al_null((is_list(Tys) andalso Tys =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_tref_meta_tyargs(
                al_cdr(Tys),
                al_cons(case is_atom(al_car(Tys)) of
                    true -> string:lowercase(al_str(al_car(Tys)));
                    false -> string:lowercase(format_sexp(al_car(Tys)))
                end, Acc)
            )
    end.

%% Normal-form sets of raw effect arguments (declaration-only: no validation, that is Pass A's job).
xa_tref_meta_sets(As, Acc) ->
    case al_null((is_list(As) andalso As =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_tref_meta_sets(al_cdr(As), al_cons(xa_tref_norm(al_car(As), nil), Acc))
    end.

%% Optional 7th element of an impl's `__xa_impl_meta2` record, read from the impl form alone:
%% `(:eff ("!e" ...) (set ...) (constraint ...))` when the impl declares an effect parameter or writes an effect
%% argument, else nil.
xa_tref_meta2_impl_slot(F) ->
    Pimpl = xa_trmp_pimpl_form_p(F),
    Ps = case al_truthy(Pimpl) of
        true -> xa_tref_pimpl_split_raw(al_nth(1, F), nil, nil);
        false -> [nil, nil, nil]
    end,
    Eargs = xa_tref_impl_effargs(F),
    case (al_null(al_nth(1, Ps)) andalso (Eargs =:= nil orelse Eargs =:= [])) of
        true -> nil;
        false -> [[':eff', al_nth(1, Ps), xa_tref_meta_sets(Eargs, nil), xa_tref_meta_wcons(al_nth(2, Ps), nil)]]
    end.

%% Declaration-only split of a parameterized impl's parameter list into `(type-params effect-params where-tail)`.
xa_tref_pimpl_split_raw(Xs, Tps, Eps) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> [lists:reverse(Tps), lists:reverse(Eps), nil];
        false -> case al_truthy(xa_tref_where_kw_p(al_car(Xs))) of
            true -> [lists:reverse(Tps), lists:reverse(Eps), al_cdr(Xs)];
            false -> case al_truthy(xa_sym_bang_p(al_car(Xs))) of
                true -> xa_tref_pimpl_split_raw(al_cdr(Xs), Tps, al_cons(string:lowercase(al_str(al_car(Xs))), Eps));
                false -> xa_tref_pimpl_split_raw(al_cdr(Xs), al_cons(al_car(Xs), Tps), Eps)
            end
        end
    end.

%% Type-parameter part of a parameterized impl's parameter list (for slot 4 of its meta2 record).
xa_tref_pimpl_tparams(Xs) ->
    al_car(xa_tref_pimpl_split_raw(Xs, nil, nil)).

%% Tests whether interface records need the `(__xa_xif_feat "t18")` marker: a meta2 record carrying an effect slot.
xa_tref_xif_t18_p(Ms) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_tref_meta_eff_p(al_car(Ms))) of
            true -> true;
            false -> xa_tref_xif_t18_p(al_cdr(Ms))
        end
    end.

%% Tests whether one interface record is a meta2 record with its Wave-T18 effect slot.
xa_tref_meta_eff_p(M) ->
    ((is_list(M) andalso M =/= []) andalso
        is_atom(al_car(M)) andalso
        (not al_null(al_car(M))) andalso
        (((string:lowercase(al_str(al_car(M))) =:= "__xa_trait_meta2") andalso (xa_list_len(M) =:= 9)) orelse
            ((string:lowercase(al_str(al_car(M))) =:= "__xa_impl_meta2") andalso (xa_list_len(M) =:= 7)))).

%% Tests whether a datum is the `:eff` keyword heading an effect slot.
xa_tref_eff_kw_p(X) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (string:lowercase(al_str(X)) =:= ":eff")).

%% Tests whether a string is a published effect parameter `"!name"` with a valid effect variable name.
xa_tref_meta_ep_p(S) ->
    (is_list(S) andalso (not al_null(xa_tref_evar_name(al_sym(S))))).

%% Tests whether every element of a list satisfies `xa-tref-meta-ep-p`, without repeats.
xa_tref_meta_eps_p(Xs, Seen) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case (al_truthy(xa_tref_meta_ep_p(al_car(Xs))) andalso al_null(xa_sb_has_p(al_car(Xs), Seen))) of
                true -> xa_tref_meta_eps_p(al_cdr(Xs), xa_avl_put(al_car(Xs), true, Seen));
                false -> nil
            end
        end
    end.

%% Tests whether a list of variance strings is well formed and as long as the parameter list.
xa_tref_meta_vars_p(Vs, Eps) ->
    case ((Vs =:= nil orelse Vs =:= []) andalso (Eps =:= nil orelse Eps =:= [])) of
        true -> true;
        false -> case (al_null((is_list(Vs) andalso Vs =/= [])) orelse al_null((is_list(Eps) andalso Eps =/= []))) of
            true -> nil;
            false -> case al_truthy(xa_str_in(al_car(Vs), "co", "contra", "inv")) of
                true -> xa_tref_meta_vars_p(al_cdr(Vs), al_cdr(Eps));
                false -> nil
            end
        end
    end.

%% Validates the 9th element of a `__xa_trait_meta2` record and every method effect entry against it.
xa_tref_valid_trait_slot_p(M) ->
    case (xa_list_len(M) =:= 8) of
        true -> xa_tref_valid_meth_effs_p(al_nth(4, M), nil);
        false ->
            S = al_nth(8, M),
            case (is_list(S) andalso S =/= []) of
                true ->
                    case al_truthy(xa_asm_proper_list_p(S)) of
                        true ->
                            case (xa_list_len(S) =:= 3) of
                                true ->
                                    case al_truthy(xa_tref_eff_kw_p(al_car(S))) of
                                        true ->
                                            case al_pairp(al_nth(1, S)) of
                                                true ->
                                                    case al_truthy(xa_tref_meta_eps_p(al_nth(1, S), nil)) of
                                                        true ->
                                                            case al_truthy(xa_tref_meta_vars_p(al_nth(2, S), al_nth(1, S))) of
                                                                true ->
                                                                    xa_tref_valid_meth_effs_p(al_nth(4, M), al_nth(1, S));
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
            end
    end.

%% Tests whether every method tuple's effect list holds only capabilities, `"!pure"` and declared parameters.
xa_tref_valid_meth_effs_p(Ms, Eps) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> true;
        false -> case (al_pairp(al_car(Ms)) andalso al_truthy(xa_tref_set_ok_p(xa_nth_safe(3, al_car(Ms)), Eps))) of
            true -> xa_tref_valid_meth_effs_p(al_cdr(Ms), Eps);
            false -> nil
        end
    end.

%% Tests whether a list of strings holds only capabilities, `"!pure"` and listed parameters.
xa_tref_set_ok_p(Xs, Eps) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case (is_list(al_car(Xs)) andalso
                (al_car(Xs) =:= string:lowercase(al_car(Xs))) andalso
                al_truthy(xa_tref_eff_ok_p(al_car(Xs), Eps))) of
                true -> xa_tref_set_ok_p(al_cdr(Xs), Eps);
                false -> nil
            end
        end
    end.

%% Tests whether one published effect argument is a capability list (listed parameters allowed) or a listed
%% parameter string.
xa_tref_meta_earg_p(E, Eps) ->
    case is_list(E) of
        true -> xa_str_in_list_p(E, Eps);
        false -> case al_truthy(xa_asm_proper_list_p(E)) of
            true ->
                case al_truthy(xa_tref_set_ok_p(E, Eps)) of
                    true ->
                        case al_null(xa_str_in_list_p("!pure", E)) of
                            true ->
                                xa_tref_set_eq_p(E, xa_tref_norm(E, nil));
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end
    end.

%% Tests whether every published effect argument of a list is well formed.
xa_tref_meta_eargs_p(Es, Eps) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> true;
        false -> case al_null((is_list(Es) andalso Es =/= [])) of
            true -> nil;
            false -> case al_truthy(xa_tref_meta_earg_p(al_car(Es), Eps)) of
                true -> xa_tref_meta_eargs_p(al_cdr(Es), Eps);
                false -> nil
            end
        end
    end.

%% Tests whether one published constraint names a trait, then type-variable strings of slot 4, then effect args.
xa_tref_meta_wcon_p(C, Eps, Ivs) ->
    case (is_list(C) andalso C =/= []) of
        true ->
            case al_truthy(xa_asm_proper_list_p(C)) of
                true ->
                    case al_truthy(xa_trmp_meta_name_p(al_car(C))) of
                        true ->
                            case al_pairp(al_cdr(C)) of
                                true ->
                                    case al_truthy(xa_tref_meta_tyarg_p(al_nth(1, C), Ivs)) of
                                        true ->
                                            xa_tref_meta_wcon_args_p(al_cdr(C), Eps, Ivs, nil);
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

%% Tests whether a published constraint type argument is a slot-4 type variable name or a printed compound type
%% over them (a `"(ctor ...)"` string).
xa_tref_meta_tyarg_p(X, Ivs) ->
    case is_list(X) of
        true ->
            case (al_len(X) > 0) of
                true ->
                    case (X =:= string:lowercase(X)) of
                        true ->
                            case xa_str_in_list_p(X, Ivs) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    (al_at(X, 0) =:= 40)
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Argument walk of `xa-tref-meta-wcon-p`: type arguments (slot-4 variables) then, once one effect argument is
%% seen, only effect arguments.
xa_tref_meta_wcon_args_p(Xs, Eps, Ivs, InEffs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((InEffs =:= nil orelse InEffs =:= []) andalso al_truthy(xa_tref_meta_tyarg_p(al_car(Xs), Ivs))) of
            true -> xa_tref_meta_wcon_args_p(al_cdr(Xs), Eps, Ivs, nil);
            false -> case al_truthy(xa_tref_meta_earg_p(al_car(Xs), Eps)) of
                true -> xa_tref_meta_wcon_args_p(al_cdr(Xs), Eps, Ivs, true);
                false -> nil
            end
        end
    end.

%% Tests whether every listed effect parameter occurs in the effect position of at least one constraint.
xa_tref_meta_det_p(Eps, Cs) ->
    case (Eps =:= nil orelse Eps =:= []) of
        true -> true;
        false -> case al_truthy(xa_tref_meta_named_p(al_car(Eps), Cs)) of
            true -> xa_tref_meta_det_p(al_cdr(Eps), Cs);
            false -> nil
        end
    end.

%% Tests whether some constraint's effect argument names a parameter.
xa_tref_meta_named_p(E, Cs) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_tref_meta_arg_names_p(E, al_cdr(al_car(Cs)))) of
            true -> true;
            false -> xa_tref_meta_named_p(E, al_cdr(Cs))
        end
    end.

%% Tests whether one constraint's argument list names a parameter in an effect argument.
xa_tref_meta_arg_names_p(E, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (is_list(al_car(Xs)) andalso (al_car(Xs) =:= E)) of
            true -> true;
            false -> case (al_pairp(al_car(Xs)) andalso al_truthy(xa_str_in_list_p(E, al_car(Xs)))) of
                true -> true;
                false -> xa_tref_meta_arg_names_p(E, al_cdr(Xs))
            end
        end
    end.

%% Validates the optional 7th element of a `__xa_impl_meta2` record (slot 4 type variables `ivs`).
xa_tref_valid_impl_slot_p(M, Ivs) ->
    case (xa_list_len(M) =:= 6) of
        true -> true;
        false ->
            S = al_nth(6, M),
            case (is_list(S) andalso S =/= []) of
                true ->
                    case al_truthy(xa_asm_proper_list_p(S)) of
                        true ->
                            case (xa_list_len(S) =:= 4) of
                                true ->
                                    case al_truthy(xa_tref_eff_kw_p(al_car(S))) of
                                        true ->
                                            case al_truthy(xa_asm_proper_list_p(al_nth(1, S))) of
                                                true ->
                                                    case al_truthy(xa_tref_meta_eps_p(al_nth(1, S), nil)) of
                                                        true ->
                                                            case al_null(xa_tref_any_in_p(al_nth(1, S), Ivs)) of
                                                                true ->
                                                                    case (al_pairp(al_nth(1, S)) orelse al_pairp(al_nth(2, S))) of
                                                                        true ->
                                                                            case al_truthy(xa_asm_proper_list_p(al_nth(2, S))) of
                                                                                true ->
                                                                                    case al_truthy(xa_tref_meta_eargs_p(al_nth(2, S), al_nth(1, S))) of
                                                                                        true ->
                                                                                            case al_truthy(xa_asm_proper_list_p(al_nth(3, S))) of
                                                                                                true ->
                                                                                                    case al_truthy(xa_tref_meta_wcons_p(al_nth(3, S), al_nth(1, S), Ivs)) of
                                                                                                        true ->
                                                                                                            xa_tref_meta_det_p(al_nth(1, S), al_nth(3, S));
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
    end.

%% Tests whether every published constraint of a list is well formed.
xa_tref_meta_wcons_p(Cs, Eps, Ivs) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> true;
        false -> case al_null((is_list(Cs) andalso Cs =/= [])) of
            true -> nil;
            false -> case al_truthy(xa_tref_meta_wcon_p(al_car(Cs), Eps, Ivs)) of
                true -> xa_tref_meta_wcons_p(al_cdr(Cs), Eps, Ivs);
                false -> nil
            end
        end
    end.

%% Tests whether any string of a list is in another.
xa_tref_any_in_p(Xs, Ys) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_str_in_list_p(al_car(Xs), Ys)) of
            true -> true;
            false -> xa_tref_any_in_p(al_cdr(Xs), Ys)
        end
    end.

%% Tests whether slot 4 of an impl record names no effect parameter and no keyword.
xa_tref_ivars_clean_p(Es) ->
    case al_null((is_list(Es) andalso Es =/= [])) of
        true -> true;
        false -> case (al_pairp(al_car(Es)) andalso
            is_list(al_car(al_car(Es))) andalso
            (al_len(al_car(al_car(Es))) > 0) andalso
            al_null((al_at(al_car(al_car(Es)), 0) =:= 33)) andalso
            al_null((al_at(al_car(al_car(Es)), 0) =:= 58))) of
            true -> xa_tref_ivars_clean_p(al_cdr(Es));
            false -> nil
        end
    end.

%% Normal-form set of one published effect argument.
xa_tref_unpub_set(E) ->
    case is_list(E) of
        true -> [E];
        false -> xa_tref_norm(E, nil)
    end.

%% Normal-form sets of published effect arguments.
xa_tref_unpub_sets(Es, Acc) ->
    case al_null((is_list(Es) andalso Es =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_tref_unpub_sets(al_cdr(Es), al_cons(xa_tref_unpub_set(al_car(Es)), Acc))
    end.

%% Internal constraint `(trait (type-sym ...) (set ...))` of a published one.
xa_tref_unpub_wcon(C) ->
    xa_tref_unpub_wcon_loop(al_cdr(C), al_car(C), nil, nil).

%% Argument walk of `xa-tref-unpub-wcon`.
xa_tref_unpub_wcon_loop(Xs, Tlow, Tys, Sets) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [Tlow, lists:reverse(Tys), lists:reverse(Sets)];
        false -> case (is_list(al_car(Xs)) andalso (al_at(al_car(Xs), 0) =:= 40)) of
            true -> xa_tref_unpub_wcon_loop(al_cdr(Xs), Tlow, al_cons(xa_tref_read_type(al_car(Xs)), Tys), Sets);
            false -> case (is_list(al_car(Xs)) andalso al_null((al_at(al_car(Xs), 0) =:= 33))) of
                true -> xa_tref_unpub_wcon_loop(al_cdr(Xs), Tlow, al_cons(al_sym(al_car(Xs)), Tys), Sets);
                false -> xa_tref_unpub_wcon_loop(al_cdr(Xs), Tlow, Tys, al_cons(xa_tref_unpub_set(al_car(Xs)), Sets))
            end
        end
    end.

%% Internal constraints of a published constraint list.
xa_tref_unpub_wcons(Cs, Acc) ->
    case al_null((is_list(Cs) andalso Cs =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_tref_unpub_wcons(al_cdr(Cs), al_cons(xa_tref_unpub_wcon(al_car(Cs)), Acc))
    end.

%% Seeds a sibling impl's effect record from its meta2 slot 6 (absent: every effect parameter pure).
xa_tref_seed_impl(F, Tlow, Trec, Pats, Tys, Ctx) ->
    S = xa_nth_safe(6, F),
    N = xa_list_len(xa_tref_trec_eps(Trec)),
    case (al_null((is_list(S) andalso S =/= [])) orelse (N =:= 0)) of
        true -> Ctx;
        false -> case al_pairp(al_nth(4, F)) of
            true -> xa_avl_put(
                ("pe:" ++ xa_tr_k2(Tlow, xa_trmp_patterns_comp(Pats, nil))),
                [
                    al_nth(1, S),
                    xa_tref_pad(xa_tref_unpub_sets(al_nth(2, S), nil), N, nil),
                    xa_tref_unpub_wcons(al_nth(3, S), nil)
                ],
                Ctx
            );
            false -> xa_avl_put(
                ("ie:" ++ xa_tr_k2(Tlow, xa_trmp_tuple_ident(Tys))),
                xa_tref_pad(xa_tref_unpub_sets(al_nth(2, S), nil), N, nil),
                Ctx
            )
        end
    end.

%% Reads a published compound constraint type argument back into a type datum (nil when it does not parse).
xa_tref_read_type(S) ->
    Fs = xa_std_parse_lisp(S),
    case (is_list(Fs) andalso Fs =/= []) of
        true -> al_car(Fs);
        false -> nil
    end.

%% Interface-wide Wave-T18 marker rule: interface items carrying a 9-element `__xa_trait_meta2` or 7-element
%% `__xa_impl_meta2` record must also carry `(__xa_xif_feat "t18")` (a pre-Wave-T18 producer never writes one).
xa_tref_chk_items_t18(Items, Need, Have) ->
    case al_null((is_list(Items) andalso Items =/= [])) of
        true -> case (al_truthy(Need) andalso (Have =:= nil orelse Have =:= [])) of
            true -> error("Malformed XAO interface meta item");
            false -> true
        end;
        false -> It = al_car(Items),
        M = case (al_truthy(xa_xif_item_kind_p(It, "xif-meta")) andalso al_pairp(al_cdr(It))) of
            true -> al_nth(1, It);
            false -> nil
        end,
        xa_tref_chk_items_t18(
            al_cdr(Items),
            case Need of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_tref_meta_eff_p(M)
            end,
            case Have of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case al_truthy(xa_trdyn_head_p(M, "__xa_xif_feat")) of
                        true ->
                            (al_cdr(M) =:= ["t18"]);
                        false -> nil
                    end
            end
        )
    end.

%% Effect arguments a trait's `:super` entries pass, `((super-low E ...) ...)` (entries without any omitted): each
%% argument is a capability set or one of the declaring trait's effect parameters, at most the supertrait's own
%% effect parameter count. A missing trailing argument is `!pure`.
xa_tref_super_effs(Es, Eps, Disp, Ctx, Acc) ->
    case al_null((is_list(Es) andalso Es =/= [])) of
        true -> lists:reverse(Acc);
        false -> E = al_car(Es),
        Effs = case ((is_list(E) andalso E =/= []) andalso al_pairp(al_cdr(E))) of
            true -> al_cdr(xa_tref_split_args(al_cdr(E)));
            false -> nil
        end,
        case (Effs =:= nil orelse Effs =:= []) of
            true -> xa_tref_super_effs(al_cdr(Es), Eps, Disp, Ctx, Acc);
            false ->
                Slow = string:lowercase(al_str(al_car(E))),
                Srec = xa_trmp_trec(Slow, Ctx),
                _N = case (xa_list_len(Effs) > xa_list_len(xa_tref_trec_eps(Srec))) of
                    true ->
                        error(xa_ffi_join_strs(
    [
        "Trait error: supertrait ",
        Slow,
        " of trait ",
        string:lowercase(Disp),
        " gives more effect arguments than trait ",
        Slow,
        " declares"
    ],
    ""
));
                    false -> true
                end,
                _V = xa_tref_chk_super_args(Effs, Eps, Disp),
                xa_tref_super_effs(al_cdr(Es), Eps, Disp, Ctx, al_cons(al_cons(Slow, Effs), Acc))
        end
    end.

%% Fails unless every supertrait effect argument names only capabilities and the declaring trait's parameters.
xa_tref_chk_super_args(Effs, Eps, Disp) ->
    case (Effs =:= nil orelse Effs =:= []) of
        true -> true;
        false -> case al_null(xa_tref_effarg_p(al_car(Effs))) of
            true -> error(("Trait error: malformed supertrait effect argument in trait " ++ string:lowercase(Disp)));
            false -> case al_null(xa_tref_eff_ok_all_p(
                case al_pairp(al_car(Effs)) of
                    true -> al_car(Effs);
                    false -> [al_car(Effs)]
                end,
                Eps
            )) of
                true -> error(("Trait error: supertrait effect argument names an undeclared effect variable in trait " ++ string:lowercase(Disp)));
                false -> xa_tref_chk_super_args(al_cdr(Effs), Eps, Disp)
            end
        end
    end.

%% Tests whether every token of an effect list is a capability, `!pure` or one of `eps`.
xa_tref_eff_ok_all_p(Xs, Eps) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(xa_tref_eff_ok_p(string:lowercase(al_str(al_car(Xs))), Eps)) of
            true -> xa_tref_eff_ok_all_p(al_cdr(Xs), Eps);
            false -> nil
        end
    end.

%% The trait effect slot `(eps variances)` extended with its supertrait effect arguments: a parameter passed to
%% a supertrait becomes invariant (its variance there is the supertrait's, composed conservatively).
xa_tref_with_super_effs(Eff, Seffs) ->
    case ((Eff =:= nil orelse Eff =:= []) orelse (Seffs =:= nil orelse Seffs =:= [])) of
        true -> Eff;
        false -> [al_car(Eff), xa_tref_inv_mapped(al_car(Eff), al_nth(1, Eff), Seffs, nil), Seffs]
    end.

%% Variances with every parameter a supertrait entry mentions set to `inv`.
xa_tref_inv_mapped(Eps, Vars, Seffs, Acc) ->
    case ((Eps =:= nil orelse Eps =:= []) orelse (Vars =:= nil orelse Vars =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_tref_inv_mapped(
                al_cdr(Eps),
                al_cdr(Vars),
                Seffs,
                al_cons(case al_truthy(xa_tref_seffs_mention_p(Seffs, string:lowercase(al_str(al_car(Eps))))) of
                    true -> "inv";
                    false -> al_car(Vars)
                end, Acc)
            )
    end.

%% Tests whether any supertrait effect argument mentions one parameter name.
xa_tref_seffs_mention_p(Seffs, Nm) ->
    case (Seffs =:= nil orelse Seffs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_tref_mentions_name_p(al_cdr(al_car(Seffs)), Nm)) of
            true -> true;
            false -> xa_tref_seffs_mention_p(al_cdr(Seffs), Nm)
        end
    end.

%% Tests whether a datum mentions a bang symbol or string spelled `nm`.
xa_tref_mentions_name_p(X, Nm) ->
    xa_str_in_list_p(Nm, xa_tref_evar_syms([X], nil)).

%% Supertrait effect arguments a trait record carries, `((super-low E ...) ...)`.
xa_tref_trec_seffs(Trec) ->
    S = xa_tref_trec_eff(Trec),
    case ((is_list(S) andalso S =/= []) andalso al_pairp(al_cdr(S))) of
        true -> xa_nth_safe(2, S);
        false -> nil
    end.

%% Sets of a supertrait `tlow` at `keys` derived from an in-scope constraint on one of its subtraits (rule 15): the
%% subtrait's constraint sets substituted into the effect arguments its `:super` entry passes; `'none` when no
%% in-scope constraint reaches it.
xa_tref_super_scope(Tlow, Keys, Econs, All, Ctx) ->
    case (Econs =:= nil orelse Econs =:= []) of
        true -> none;
        false ->
            W = al_car(Econs),
            Trec = xa_trmp_trec(al_car(W), Ctx),
            Hit = case (Trec =:= nil orelse Trec =:= []) of
                true -> nil;
                false -> xa_air_h2l_trap_find(Tlow, xa_tref_trec_seffs(Trec))
            end,
            Srec = case al_truthy(Hit) of
                true -> xa_trmp_trec(Tlow, Ctx);
                false -> nil
            end,
            Ok = case al_truthy(Hit) of
                true ->
                    case al_truthy(Srec) of true -> (Keys =:= xa_trmp_keys(al_nth(1, W), nil)); false -> nil end;
                false -> nil
            end,
            case al_truthy(Ok) of
                true ->
                    Sigma = xa_tref_mk_sigma(xa_tref_trec_eps(Trec), al_nth(2, W), nil),
                    xa_tref_pad(
                        xa_tref_effarg_sets_s(al_cdr(Hit), Sigma, nil),
                        xa_list_len(xa_tref_trec_eps(Srec)),
                        nil
                    );
                false -> xa_tref_super_scope(Tlow, Keys, al_cdr(Econs), All, Ctx)
            end
    end.

%% Normal-form sets of raw effect arguments under `sigma`.
xa_tref_effarg_sets_s(Es, Sigma, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_tref_effarg_sets_s(
                al_cdr(Es),
                Sigma,
                al_cons(xa_tref_norm(
                    case al_pairp(al_car(Es)) of
                        true -> al_car(Es);
                        false -> [al_car(Es)]
                    end,
                    Sigma
                ), Acc)
            )
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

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

