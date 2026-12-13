% [Alien pure view (erlang) | 115 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_trat_skolem_pfx/0, xa_trat_proj_p/2, xa_trat_owner/2, xa_trat_add_names/3, xa_trat_bounds/5, xa_trat_collide/3, xa_trat_chk_name/6, xa_trat_parse_decls/7, xa_trat_bare_env/4, xa_trat_bind_of/2, xa_trat_bare_ty/2, xa_trat_bare_list/3, xa_trat_bare_ty1/2, xa_trat_expand_bare_ms/4, xa_trat_bare_ms_loop/3, xa_trat_bare_entry/2, xa_trat_bare_sig/3, xa_trat_find_decl/2, xa_trat_parse_bindings/7, xa_trat_chk_all_bound/4, xa_trat_refined_alias_p/2, xa_trat_chk_binding/4, xa_trat_undeclared/2, xa_trat_chk_bind_loop/5, xa_trat_bind_kids/5, xa_trat_bind_rec_kids/2, xa_trat_bind_dyn_kids/4, xa_trat_dyn_val_kids/2, xa_trat_dyn_eff_kids/2, xa_trat_fn_tail/1, xa_trat_chk_bind_sym/5, xa_trat_note_alias/3, xa_trat_budget_err/2, xa_trat_normalize/3, xa_trat_has_proj_p/2, xa_trat_has_proj_loop/2, xa_trat_norm/5, xa_trat_norm_list/6, xa_trat_norm1/5, xa_trat_norm_proj/5, xa_trat_lookup/5, xa_trat_must_bind/5, xa_trat_lookup_pp/4, xa_trat_bound_in/3, xa_trat_bind_of_base/2, xa_trat_fix_ty/3, xa_trat_skolemize/3, xa_trat_skolem_list/4, xa_trat_skolemize1/3, xa_trat_eq_lookup/2, xa_trat_skolem_name/1, xa_trat_skolem_args/2, xa_trat_collect_projs/5, xa_trat_add_skolems/4, xa_trat_add_skolems_1/4, xa_trat_sym_names/2, xa_trat_assoc_bounds/2, xa_trat_subst_sub/2, xa_trat_rec_ref_kids/2, xa_trat_ty_has_ref_p/4, xa_trat_ref_collect/3, xa_trat_ref_step/4, xa_trat_ref_fp/3, xa_trat_refined_seed_into/2, xa_trat_refined_seed/1, xa_trat_refined_put/2, xa_trat_mac_assoc_loop/3, xa_trat_mac_assoc_map/2, xa_trat_mod_assoc_types/2, xa_trat_mod_assoc_loop/3, xa_trat_chk_def_collisions/2, xa_trat_iface_names/2, xa_trat_iface_decl_names/2, xa_trat_iface_meta_names/2, xa_trat_iface_proj_p/2, xa_trat_iface_strip/3, xa_trat_strip_def/2, xa_trat_strip_params/3, xa_trmp_strs_p/1, xa_trmp_valid_methods2_p/1, xa_trmp_valid_smaps_p/2, xa_trmp_idxs_p/2, xa_trmp_valid_assocs_p/1, xa_trmp_valid_trait2_p/1, xa_trmp_tgx_where_p/2, xa_trmp_tgx_cons_p/1, xa_trmp_tgx_tyx_p/1, xa_trmp_meta_name_p/1, xa_trmp_lows_of/2, xa_trmp_self_super_p/2, xa_trmp_ivars_used_p/2, xa_trmp_valid_pats_p/4, xa_trmp_fresh_p/2, xa_trmp_valid_impl2_p/1, xa_trmp_valid_ivars_p/1, xa_trmp_ivar_names/2, xa_trmp_valid_binds_p/1, xa_trmp_valid_meta_p/1, xa_trmp_impls_last/3, xa_trmp_iface_mp_impl_p/1, xa_trmp_iface_lower_impl/1, xa_trmp_iface_lower_ms/4, xa_trmp_iface_impl_trigs/2, xa_trmp_trig_heads/2, xa_trmp_fnv/4, xa_trmp_gen_ident/1, xa_trmp_fmt_gen_idents/5, xa_trmp_gid_of/4, xa_trmp_trait_meta_head_p/1, xa_trmp_fmt_cap_gid/4, xa_trmp_gid_sigs/1, xa_trmp_cexp_gid/3, xa_trmp_gen_ident_put/5, xa_trmp_fn_body_rec/1, xa_trmp_unprefix/4]).

%% Prefix of every synthetic rigid parameter a projection over template variables becomes in a check copy.
xa_trat_skolem_pfx() ->
    "__xat_at_".

%% Tests whether a type expression is a projection: a list headed by a declared associated type name.
xa_trat_proj_p(X, Ctx) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case is_atom(al_car(X)) of
                true ->
                    case (not al_null(al_car(X))) of
                        true ->
                            xa_sb_has_p(("at:" ++ string:lowercase(al_str(al_car(X)))), Ctx);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Owning trait of an associated type name, or nil.
xa_trat_owner(Alow, Ctx) ->
    H = xa_avl_get(("at:" ++ Alow), Ctx),
    case (H =:= nil orelse H =:= []) of
        true -> nil;
        false -> al_cdr(H)
    end.

%% Registers each associated type of a trait in the program-wide member namespace.
xa_trat_add_names(Assocs, Tlow, Ctx) ->
    case al_null((is_list(Assocs) andalso Assocs =/= [])) of
        true -> Ctx;
        false ->
            xa_trat_add_names(
                al_cdr(Assocs),
                Tlow,
                xa_avl_put(" ?hasat", true, xa_avl_put(("at:" ++ al_car(al_car(Assocs))), Tlow, Ctx))
            )
    end.

%% Validates the bounds of an associated type declaration: single-parameter traits already declared.
xa_trat_bounds(Xs, Adisp, Disp, Ctx, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(((is_list(Xs) andalso Xs =/= []) andalso
            is_atom(al_car(Xs)) andalso
            (not al_null(al_car(Xs))) andalso
            al_null(xa_trmp_kw_p(al_car(Xs))))) of
            true -> error(("Trait error: malformed bound of associated type " ++ (Adisp ++ (" in trait " ++ Disp))));
            false -> Blow = string:lowercase(al_str(al_car(Xs))),
            Br = xa_trmp_trec(Blow, Ctx),
            case ((Br =:= nil orelse Br =:= []) andalso al_truthy(xa_sb_has_p(" ?iface", Ctx))) of
                true -> xa_trat_bounds(al_cdr(Xs), Adisp, Disp, Ctx, al_cons(Blow, Acc));
                false -> case (Br =:= nil orelse Br =:= []) of
                    true -> error(("Trait error: unknown trait " ++ (al_str(al_car(Xs)) ++ (" bounding associated type " ++ Adisp))));
                    false -> _A = xa_trmp_chk_arity(al_str(al_car(Xs)), xa_trmp_trec_n(Br), 1),
                    xa_trat_bounds(al_cdr(Xs), Adisp, Disp, Ctx, al_cons(Blow, Acc))
                end
            end
        end
    end.

%% Diagnostic for an associated type name that collides with another declaration.
xa_trat_collide(Adisp, Disp, What) ->
    error(("Trait error: associated type " ++ (Adisp ++ (" of trait " ++ (Disp ++ (" collides with " ++ What)))))).

%% Validates the name of one associated type against the Section 3.2 namespace rule.
xa_trat_chk_name(Nm, Adisp, Disp, Tps, Ctx, Seen) ->
    Base = xa_tr_base_name(Nm),
    Mh = xa_avl_get(("m:" ++ Nm), Ctx),
    Ah = xa_avl_get(("at:" ++ Nm), Ctx),
    case (al_null(xa_tr_qual_name_ok_p(Nm)) orelse
        al_truthy(xa_tr_reserved_name_p(Nm)) orelse
        (al_at(Adisp, 0) =:= 33)) of
        true -> error(("Trait error: invalid associated type name " ++ (Adisp ++ (" in trait " ++ Disp))));
        false -> case (al_truthy(xa_prim_type_name_p(Base)) orelse (Base =:= "record")) of
            true -> xa_trat_collide(Adisp, Disp, ("builtin type " ++ Base));
            false -> case al_truthy(xa_str_in_list_p(Nm, Tps)) of
                true -> xa_trat_collide(Adisp, Disp, ("type parameter " ++ Nm));
                false -> case (al_truthy(xa_sb_has_p(("ty:" ++ Nm), Ctx)) orelse al_truthy(xa_sb_has_p(("tya:" ++ Nm), Ctx))) of
                    true -> xa_trat_collide(Adisp, Disp, ("type " ++ Nm));
                    false -> case (not (Mh =:= nil orelse Mh =:= [])) of
                        true -> xa_trat_collide(Adisp, Disp, ("trait " ++ al_cdr(Mh)));
                        false -> case (not (Ah =:= nil orelse Ah =:= [])) of
                            true -> xa_trat_collide(Adisp, Disp, ("trait " ++ al_cdr(Ah)));
                            false -> case al_truthy(xa_sb_has_p(Nm, Seen)) of
                                true -> error(("Trait error: duplicate associated type " ++ (Adisp ++ (" in trait " ++ Disp))));
                                false -> true
                            end
                        end
                    end
                end
            end
        end
    end.

%% Validates every `(:type Name Bound ...)` entry of a trait into `((name-low disp (bound-low ...)) ...)`.
xa_trat_parse_decls(Es, Disp, Tlow, Tps, Ctx, Seen, Acc) ->
    case al_null((is_list(Es) andalso Es =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(Es),
            _Sh = case (al_truthy(xa_proper_list_p(E)) andalso
                al_pairp(al_cdr(E)) andalso
                is_atom(al_nth(1, E)) andalso
                (not al_null(al_nth(1, E))) andalso
                al_null(xa_trmp_kw_p(al_nth(1, E))) andalso
                al_null(xa_decl_name_bad_p(al_nth(1, E)))) of
                true -> true;
                false -> error(("Trait error: malformed associated type declaration " ++ (format_sexp(E) ++ (" in trait " ++ Disp))))
            end,
            Adisp = al_str(al_nth(1, E)),
            Nm = string:lowercase(Adisp),
            _N = xa_trat_chk_name(Nm, Adisp, Disp, Tps, Ctx, Seen),
            Bs = xa_trat_bounds(al_cdr(al_cdr(E)), Adisp, Disp, Ctx, nil),
            xa_trat_parse_decls(
                al_cdr(Es),
                Disp,
                Tlow,
                Tps,
                Ctx,
                xa_avl_put(Nm, true, Seen),
                al_cons([Nm, Adisp, Bs], Acc)
            )
    end.

%% Replacement map of the bare associated type names of a trait (`elem` -> `(Elem a b)`) when `binds` is nil, or
%% of an impl's bindings (`elem` -> its bound type) otherwise.
xa_trat_bare_env(Assocs, Tps, Binds, Acc) ->
    case al_null((is_list(Assocs) andalso Assocs =/= [])) of
        true -> Acc;
        false ->
            A = al_car(Assocs),
            Rep = case (Binds =:= nil orelse Binds =:= []) of
                true -> al_cons(al_sym(al_nth(1, A)), xa_tr_syms(Tps, nil));
                false -> xa_trat_bind_of(al_car(A), Binds)
            end,
            xa_trat_bare_env(
                al_cdr(Assocs),
                Tps,
                Binds,
                case (Rep =:= nil orelse Rep =:= []) of
                    true -> Acc;
                    false -> xa_avl_put(al_car(A), Rep, Acc)
                end
            )
    end.

%% Bound type of one associated type in an impl's `((name . type) ...)` bindings, or nil.
xa_trat_bind_of(Nm, Binds) ->
    case al_null((is_list(Binds) andalso Binds =/= [])) of
        true -> nil;
        false -> case (Nm =:= al_car(al_car(Binds))) of
            true -> al_cdr(al_car(Binds));
            false -> xa_trat_bind_of(Nm, al_cdr(Binds))
        end
    end.

%% Rewrites the bare associated type names of a type expression through `env`, leaving the head of an explicit
%% projection in place so `(Elem c)` stays a projection.
xa_trat_bare_ty(Ty, Env) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> Ty;
        false -> case is_atom(Ty) of
            true -> H = xa_avl_get(string:lowercase(al_str(Ty)), Env),
            case (H =:= nil orelse H =:= []) of
                true -> Ty;
                false -> al_cdr(H)
            end;
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                is_atom(al_car(Ty)) andalso
                (not al_null(al_car(Ty))) andalso
                al_truthy(xa_sb_has_p(string:lowercase(al_str(al_car(Ty))), Env))) of
                true -> al_cons(al_car(Ty), xa_trat_bare_list(al_cdr(Ty), Env, nil));
                false -> case (is_list(Ty) andalso Ty =/= []) of
                    true -> xa_trat_bare_list(Ty, Env, nil);
                    false -> Ty
                end
            end
        end
    end.

%% Spine walk of `xa-trat-bare-ty`, preserving a dotted tail.
xa_trat_bare_list(Xs, Env, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> xa_tr_rev_onto(Acc, xa_trat_bare_ty1(Xs, Env));
            false -> xa_trat_bare_list(al_cdr(Xs), Env, al_cons(xa_trat_bare_ty1(al_car(Xs), Env), Acc))
        end
    end.

%% Indirection keeping `xa-trat-bare-ty` free of non-tail direct self-recursion.
xa_trat_bare_ty1(Ty, Env) ->
    xa_trat_bare_ty(Ty, Env).

%% Rewrites bare associated type names inside the method entries of a trait (`binds` nil) or the method
%% definitions of an impl: signature types directly, and the type annotations of a default body through the
%% `xa-tr-dm-subst` walker in its environment mode.
xa_trat_expand_bare_ms(Ms, Assocs, Tps, Binds) ->
    Env = xa_trat_bare_env(Assocs, Tps, Binds, nil),
    case (Env =:= nil orelse Env =:= []) of
        true -> Ms;
        false -> xa_trat_bare_ms_loop(Ms, Env, nil)
    end.

%% Rewrites each method entry of `xa-trat-expand-bare-ms`.
xa_trat_bare_ms_loop(Ms, Env, Acc) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_trat_bare_ms_loop(al_cdr(Ms), Env, al_cons(xa_trat_bare_entry(al_car(Ms), Env), Acc))
    end.

%% Rewrites one method entry: `(def m params -> R body ...)` (default or impl method) or `(m params -> R ...)`.
xa_trat_bare_entry(M, Env) ->
    case al_null(case (is_list(M) andalso M =/= []) of
        true ->
            case al_truthy(xa_proper_list_p(M)) of
                true ->
                    (is_atom(al_car(M)) andalso al_pairp(al_cdr(M)));
                false -> nil
            end;
        false -> nil
    end) of
        true -> M;
        false -> case (al_truthy(xa_str_in(xa_tr_base_name(string:lowercase(al_str(al_car(M)))), "def", "defun")) andalso
            al_pairp(al_cdr(al_cdr(M)))) of
            true -> [al_car(M) | al_cons(al_nth(1, M), xa_trat_bare_sig(al_cdr(al_cdr(M)), Env, true))];
            false -> al_cons(al_car(M), xa_trat_bare_sig(al_cdr(M), Env, nil))
        end
    end.

%% Rewrites `(params -> R rest ...)`: parameter types, the return type and, with `body`, the rest through the
%% annotation walker; without it the rest (effects and contracts) is kept.
xa_trat_bare_sig(Xs, Env, Body) ->
    Ps = al_car(Xs),
    Nps = case al_truthy(xa_proper_list_p(Ps)) of
        true -> xa_tr_dm_binders(Ps, nil, xa_avl_put(" ?bare", Env, nil), nil);
        false -> Ps
    end,
    Rest = al_cdr(Xs),
    case ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (al_str(al_car(Rest)) =:= "->") andalso
        al_pairp(al_cdr(Rest))) of
        true ->
            [Nps | [al_car(Rest) | al_cons(xa_trat_bare_ty(al_nth(1, Rest), Env), case al_truthy(Body) of
    true -> xa_tr_dm_subst(al_cdr(al_cdr(Rest)), nil, xa_avl_put(" ?bare", Env, nil));
    false -> al_cdr(al_cdr(Rest))
end)]];
        false ->
            al_cons(Nps, case al_truthy(Body) of
    true -> xa_tr_dm_subst(Rest, nil, xa_avl_put(" ?bare", Env, nil));
    false -> Rest
end)
    end.

%% The declaration of the associated type a binding names (matched by base name, so a module-qualified trait's
%% `m/elem` and an impl's bare `Elem` agree), or nil.
xa_trat_find_decl(Nm, Assocs) ->
    case (Assocs =:= nil orelse Assocs =:= []) of
        true -> nil;
        false -> case (xa_tr_base_name(al_car(al_car(Assocs))) =:= xa_tr_base_name(Nm)) of
            true -> al_car(Assocs);
            false -> xa_trat_find_decl(Nm, al_cdr(Assocs))
        end
    end.

%% Validates every `(:type Name T)` entry of an impl into `((name-low . T) ...)`: each associated type of the trait
%% bound exactly once, by a closed type over the impl's own variables (Section 3.3).
xa_trat_parse_bindings(Es, Trec, Tdisp, Tydisp, Ivs, Ctx, Acc) ->
    case al_null((is_list(Es) andalso Es =/= [])) of
        true -> xa_trat_chk_all_bound(xa_trmp_trec_assocs(Trec), Acc, Tdisp, Tydisp);
        false ->
            E = al_car(Es),
            _Sh = case (al_truthy(xa_proper_list_p(E)) andalso
                (xa_list_len(E) =:= 3) andalso
                is_atom(al_nth(1, E)) andalso
                (not al_null(al_nth(1, E)))) of
                true -> true;
                false -> error(("Impl error: malformed associated type binding " ++ (format_sexp(E) ++ (" in impl of trait " ++ (Tdisp ++ (" for " ++ Tydisp))))))
            end,
            D = xa_trat_find_decl(string:lowercase(al_str(al_nth(1, E))), xa_trmp_trec_assocs(Trec)),
            _K = case (D =:= nil orelse D =:= []) of
                true -> error(("Impl error: trait " ++ (Tdisp ++ (" has no associated type " ++ al_str(al_nth(1, E))))));
                false -> true
            end,
            _Dup = case al_null(xa_trat_bind_of(al_car(D), Acc)) of
                true -> true;
                false -> error(("Impl error: duplicate binding of associated type " ++ (al_nth(1, D) ++ (" in impl of trait " ++ (Tdisp ++ (" for " ++ Tydisp))))))
            end,
            Ty = xa_tr_exp_ty(al_nth(2, E), Ivs, Ctx),
            _V = xa_trat_chk_binding(al_nth(2, E), al_nth(1, D), Ivs, Ctx),
            _Ve = xa_trat_chk_binding(Ty, al_nth(1, D), Ivs, Ctx),
            xa_trat_parse_bindings(
                al_cdr(Es),
                Trec,
                Tdisp,
                Tydisp,
                Ivs,
                Ctx,
                al_cons(al_cons(al_car(D), Ty), Acc)
            )
    end.

%% Fails when an impl leaves an associated type of its trait unbound.
xa_trat_chk_all_bound(Assocs, Binds, Tdisp, Tydisp) ->
    case (Assocs =:= nil orelse Assocs =:= []) of
        true -> lists:reverse(Binds);
        false -> case al_null(xa_trat_bind_of(al_car(al_car(Assocs)), Binds)) of
            true -> error(("Impl error: impl of trait " ++ (Tdisp ++ (" for " ++ (Tydisp ++ (" does not bind associated type " ++ al_nth(1, al_car(Assocs))))))));
            false -> xa_trat_chk_all_bound(al_cdr(Assocs), Binds, Tdisp, Tydisp)
        end
    end.

%% Tests whether a type alias name is a refinement alias `(type Port (i64 p pred))`.
xa_trat_refined_alias_p(Nm, Ctx) ->
    H = xa_avl_get(("tyar:" ++ Nm), Ctx),
    case al_truthy(H) of true -> al_cdr(H); false -> nil end.

%% Validates the shape of one associated type binding: no uniqueness annotation, no effect, length or row
%% variable the impl does not declare (it declares none), and no refined alias.
xa_trat_chk_binding(Ty, Adisp, Ivs, Ctx) ->
    xa_trat_chk_bind_loop([Ty], Ty, Adisp, Ivs, Ctx).

%% Diagnostic for a binding naming an undeclared variable.
xa_trat_undeclared(Whole, X) ->
    error(("Type error: associated type binding " ++ (format_sexp(Whole) ++ (" names undeclared variable " ++ al_str(X))))).

%% Explicit-stack walk of `xa-trat-chk-binding` over the type positions of a binding.
xa_trat_chk_bind_loop(Stk, Whole, Adisp, Ivs, Ctx) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((X =:= nil orelse X =:= []) orelse is_number(X) orelse is_list(X)) of
                true -> xa_trat_chk_bind_loop(Rem, Whole, Adisp, Ivs, Ctx);
                false -> case is_atom(X) of
                    true -> _S = xa_trat_chk_bind_sym(X, Whole, Adisp, Ivs, Ctx),
                    xa_trat_chk_bind_loop(Rem, Whole, Adisp, Ivs, Ctx);
                    false -> case al_null(case (is_list(X) andalso X =/= []) of
                        true ->
                            case al_truthy(xa_proper_list_p(X)) of
                                true ->
                                    (is_atom(al_car(X)) andalso (not al_null(al_car(X))));
                                false -> nil
                            end;
                        false -> nil
                    end) of
                        true -> xa_trat_undeclared(Whole, format_sexp(X));
                        false -> xa_trat_chk_bind_loop(
                            xa_append_fast(xa_trat_bind_kids(X, Whole, Adisp, Ivs, Ctx), Rem),
                            Whole,
                            Adisp,
                            Ivs,
                            Ctx
                        )
                    end
                end
            end
    end.

%% Pushes the type positions of one compound binding type onto the walk stack, after checking its head.
xa_trat_bind_kids(X, Whole, Adisp, Ivs, Ctx) ->
    H = string:lowercase(al_str(al_car(X))),
    case (al_at(H, 0) =:= 33) of
        true -> error(("Type error: associated type " ++ (Adisp ++ " cannot be bound to a unique type")));
        false -> case (H =:= "quote") of
            true -> nil;
            false -> case (H =:= "record") of
                true -> xa_trat_bind_rec_kids(X, Whole);
                false -> case ((H =:= "dyn") andalso (xa_list_len(X) =:= 2)) of
                    true -> xa_trat_bind_dyn_kids(al_nth(1, X), Whole, Adisp, Ctx);
                    false -> case al_truthy(xa_trdyn_name_p(H)) of
                        true -> xa_trat_dyn_eff_kids(al_cdr(X), nil);
                        false -> case (not al_null(xa_vecn_parse(X))) of
                            true -> Pr = xa_vecn_parse(X),
                            case al_null(xa_vecn_len_ok_p(al_nth(2, Pr))) of
                                true -> xa_trat_undeclared(Whole, al_nth(2, Pr));
                                false -> case (al_nth(0, Pr) =:= "vec") of
                                    true -> [al_nth(1, Pr)];
                                    false -> nil
                                end
                            end;
                            false -> case ((H =:= "fn") andalso al_pairp(al_cdr(X)) andalso al_truthy(xa_proper_list_p(al_nth(1, X)))) of
                                true -> xa_append_fast(al_nth(1, X), xa_trat_fn_tail(al_cdr(al_cdr(X))));
                                false -> case al_truthy(xa_trat_refined_alias_p(H, Ctx)) of
                                    true -> error(("Type error: associated type " ++ (Adisp ++ (" cannot be bound to the refined alias " ++ (al_str(al_car(X)) ++ "; bind its base type")))));
                                    false -> case (al_truthy(xa_builtin_type_ctor_p(H)) orelse
                                        al_truthy(xa_sb_has_p(("ty:" ++ H), Ctx)) orelse
                                        al_truthy(xa_sb_has_p(("tya:" ++ H), Ctx)) orelse
                                        al_truthy(xa_sb_has_p(("at:" ++ H), Ctx))) of
                                        true -> al_cdr(X);
                                        false -> xa_trat_undeclared(Whole, format_sexp(al_car(X)))
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Wave-T15 A+B: type positions of a structural record binding `(record (:k T) ... [&open])`: its field types (the
%% field grammar checked by `xa-rec-parse`). A binding names no row variable (Section 3.3), not even an impl variable.
xa_trat_bind_rec_kids(X, Whole) ->
    Rv = xa_rec_p_row(xa_rec_parse(X)),
    case (not (Rv =:= nil orelse Rv =:= [])) of
        true -> xa_trat_undeclared(Whole, Rv);
        false -> xa_rec_raw_field_types(X)
    end.

%% Type positions of a `(dyn spec)` associated type binding: validates the spec's trait and collects its effect
%% arguments and associated-type binding values for the binding walk.
xa_trat_bind_dyn_kids(Spec, Whole, Adisp, Ctx) ->
    P = xa_trdyn_spec_parse(Spec),
    Tlow = al_nth(0, P),
    _K = case al_null(xa_trmp_trec(Tlow, Ctx)) of
        true -> error(("Type error: unknown trait " ++ (Tlow ++ " in a dyn type")));
        false -> true
    end,
    xa_trat_dyn_eff_kids(al_nth(1, P), xa_trat_dyn_val_kids(al_nth(2, P), nil)).

%% Collects the value types of `(name . type)` associated-type bindings inside a `(dyn ...)` spec.
xa_trat_dyn_val_kids(Bs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Acc;
        false -> xa_trat_dyn_val_kids(al_cdr(Bs), al_cons(al_cdr(al_car(Bs)), Acc))
    end.

%% Flattens `(dyn ...)` effect arguments (bare `!cap` or `(!cap1 !cap2)`) onto `acc` for symbol validation.
xa_trat_dyn_eff_kids(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Acc;
        false -> case al_pairp(al_car(Es)) of
            true -> xa_trat_dyn_eff_kids(al_cdr(Es), xa_append_fast(al_car(Es), Acc));
            false -> xa_trat_dyn_eff_kids(al_cdr(Es), al_cons(al_car(Es), Acc))
        end
    end.

%% Type positions of a function type's tail `(R [effects])`: the return type, and each effect token of a
%% concrete effect list on its own (so `(!io !fs)` is read as effects, never as a unique type).
xa_trat_fn_tail(Xs) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_cdr(Xs)) andalso
            al_pairp(al_nth(1, Xs)) andalso
            al_truthy(xa_proper_list_p(al_nth(1, Xs))) andalso
            is_atom(al_car(al_nth(1, Xs))) andalso
            al_truthy(xa_sym_bang_p(al_car(al_nth(1, Xs))))) of
            true -> al_cons(al_car(Xs), xa_append_fast(al_nth(1, Xs), al_cdr(al_cdr(Xs))));
            false -> Xs
        end
    end.

%% Checks one symbol in a type position of a binding: a declared or builtin type, an impl variable, a projection
%% head or a concrete capability; a uniqueness annotation or any other name is rejected.
xa_trat_chk_bind_sym(X, Whole, Adisp, Ivs, Ctx) ->
    Raw = al_str(X),
    Low = string:lowercase(Raw),
    case (al_at(Raw, 0) =:= 33) of
        true -> K = xa_eff_token_name(X),
        case (K =:= cap) of
            true -> true;
            false -> case (K =:= nil orelse K =:= []) of
                true -> error(("Type error: associated type " ++ (Adisp ++ " cannot be bound to a unique type")));
                false -> xa_trat_undeclared(Whole, Raw)
            end
        end;
        false -> case al_truthy(xa_trat_refined_alias_p(Low, Ctx)) of
            true -> error(("Type error: associated type " ++ (Adisp ++ (" cannot be bound to the refined alias " ++ (Raw ++ "; bind its base type")))));
            false -> case (al_truthy(xa_str_in_list_p(Low, Ivs)) orelse
                al_truthy(xa_prim_type_name_p(Low)) orelse
                al_truthy(xa_sb_has_p(("ty:" ++ Low), Ctx)) orelse
                al_truthy(xa_sb_has_p(("tya:" ++ Low), Ctx)) orelse
                al_truthy(xa_sb_has_p(("at:" ++ Low), Ctx)) orelse
                al_truthy(xa_trdyn_name_p(Low)) orelse
                al_truthy(xa_str_in(Low, "t", "nil"))) of
                true -> true;
                false -> xa_trat_undeclared(Whole, Raw)
            end
        end
    end.

%% Records a `(type Name body)` alias name for the namespace checks (`tya:`), and `tyar:` when its body is a
%% refinement `(Base var pred)` or mentions any refined alias, which an associated type binding may not name.
xa_trat_note_alias(F, Disp, Ctx) ->
    Low = string:lowercase(Disp),
    Hdr = al_nth(1, F),
    Tps = case (is_list(Hdr) andalso Hdr =/= []) of
        true -> xa_str_list_to_avl(xa_tr_hdr_tvs(al_cdr(Hdr), nil), nil);
        false -> nil
    end,
    B = case al_pairp(al_cdr(al_cdr(F))) of
        true -> al_nth(2, F);
        false -> nil
    end,
    Ref = case (is_list(B) andalso B =/= []) of
        true ->
            case al_truthy(xa_proper_list_p(B)) of
                true ->
                    ((xa_list_len(B) =:= 3) andalso is_atom(al_nth(1, B)) andalso al_pairp(al_nth(2, B)));
                false -> nil
            end;
        false -> nil
    end,
    xa_avl_put(
        ("tyar:" ++ Low),
        case Ref of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case xa_trat_refined_alias_p(Low, Ctx) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        xa_trat_ty_has_ref_p([B], Tps, nil, Ctx)
                end
        end,
        xa_avl_put(("tya:" ++ Low), Disp, Ctx)
    ).

%% Diagnostic of an exhausted shared work budget.
xa_trat_budget_err(Tlow, Ctx) ->
    error(("Type error: trait resolution for " ++ (xa_tr_trait_disp(Tlow, Ctx) ++ " exceeded its work budget"))).

%% Normalizes every projection inside a type expression whose arguments select an impl: `self` (an impl's own
%% `(trait patterns bindings)` while it is being lowered) first, then the concrete `ab:` bindings and the
%% parameterized `pp:` records. A projection no impl selects is kept (abstract), with normalized arguments.
%% Returns the normalized type; the work budget and the active-path visited set fail closed on a cycle.
xa_trat_normalize(Ty, Ctx, Self) ->
    case (al_null((is_list(Ty) andalso Ty =/= [])) orelse al_null(xa_trat_has_proj_p(Ty, Ctx))) of
        true -> Ty;
        false -> al_car(xa_trat_norm(Ty, Ctx, Self, xa_trmp_budget(), nil))
    end.

%% Tests whether a type expression contains any projection.
xa_trat_has_proj_p(Ty, Ctx) ->
    xa_trat_has_proj_loop([Ty], Ctx).

%% Explicit-stack walk of `xa-trat-has-proj-p`.
xa_trat_has_proj_loop(Stk, Ctx) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_null(al_pairp(al_car(Stk))) of
            true -> xa_trat_has_proj_loop(al_cdr(Stk), Ctx);
            false -> case al_truthy(xa_trat_proj_p(al_car(Stk), Ctx)) of
                true -> true;
                false -> xa_trat_has_proj_loop([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Ctx)
            end
        end
    end.

%% Normalizes one type under a budget and a visited path, returning `(type . budget)`.
xa_trat_norm(Ty, Ctx, Self, Bud, Path) ->
    case al_null((is_list(Ty) andalso Ty =/= [])) of
        true -> al_cons(Ty, Bud);
        false -> case al_truthy(xa_trat_proj_p(Ty, Ctx)) of
            true -> Ra = xa_trat_norm_list(al_cdr(Ty), Ctx, Self, Bud, Path, nil),
            xa_trat_norm_proj(al_cons(al_car(Ty), al_car(Ra)), Ctx, Self, al_cdr(Ra), Path);
            false -> Ra_1 = xa_trat_norm_list(Ty, Ctx, Self, Bud, Path, nil),
            al_cons(al_car(Ra_1), al_cdr(Ra_1))
        end
    end.

%% Normalizes each element of a list, threading the budget; returns `(list . budget)` (a dotted tail is kept).
xa_trat_norm_list(Xs, Ctx, Self, Bud, Path, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Acc), Bud);
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> al_cons(xa_tr_rev_onto(Acc, Xs), Bud);
            false -> R = xa_trat_norm1(al_car(Xs), Ctx, Self, Bud, Path),
            xa_trat_norm_list(al_cdr(Xs), Ctx, Self, al_cdr(R), Path, al_cons(al_car(R), Acc))
        end
    end.

%% Indirection keeping `xa-trat-norm` free of non-tail direct self-recursion.
xa_trat_norm1(Ty, Ctx, Self, Bud, Path) ->
    xa_trat_norm(Ty, Ctx, Self, Bud, Path).

%% Resolves one projection whose arguments are already normalized: the bound type of the impl its arguments
%% select, normalized in turn; the projection itself when no impl is selected.
xa_trat_norm_proj(P, Ctx, Self, Bud, Path) ->
    Alow = string:lowercase(al_str(al_car(P))),
    Tlow = xa_trat_owner(Alow, Ctx),
    Trec = xa_trmp_trec(Tlow, Ctx),
    _Ar = xa_trmp_chk_arity(al_str(al_car(P)), xa_trmp_trec_n(Trec), xa_list_len(al_cdr(P))),
    Key = ("normalize|" ++ xa_tr_k3(Tlow, format_sexp(xa_trmp_keys(al_cdr(P), nil)), Alow)),
    _B = case (Bud =< 0) of
        true -> xa_trat_budget_err(Tlow, Ctx);
        false -> true
    end,
    _C = case al_truthy(xa_str_in_list_p(Key, Path)) of
        true -> error(("Type error: trait resolution for " ++ (xa_tr_trait_disp(Tlow, Ctx) ++ " is cyclic")));
        false -> true
    end,
    Hit = xa_trat_lookup(Alow, Tlow, al_cdr(P), Ctx, Self),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> al_cons(P, (Bud - 1));
        false -> xa_trat_norm1(Hit, Ctx, Self, (Bud - 1), al_cons(Key, Path))
    end.

%% Bound type of associated type `alow` at the argument tuple `tys` of trait `tlow`, or nil when no impl matches.
xa_trat_lookup(Alow, Tlow, Tys, Ctx, Self) ->
    Sh = case (al_truthy(Self) andalso (al_nth(0, Self) =:= Tlow)) of
        true -> xa_trmp_pats_match(al_nth(1, Self), Tys, nil);
        false -> fail
    end,
    Ident = case al_truthy(xa_trmp_closed_tuple_p(Tys)) of
        true -> xa_trmp_tuple_ident(Tys);
        false -> nil
    end,
    Ab = case (Ident =:= nil orelse Ident =:= []) of
        true -> nil;
        false -> xa_avl_get(("ab:" ++ xa_tr_k2(Tlow, Ident)), Ctx)
    end,
    case al_null((Sh =:= fail)) of
        true -> xa_trat_bound_in(Alow, al_nth(2, Self), Sh);
        false -> case (not (Ab =:= nil orelse Ab =:= [])) of
            true -> xa_trat_must_bind(Alow, Tlow, Tys, xa_trat_bound_in(Alow, al_cdr(Ab), nil), Ctx);
            false -> case (al_truthy(Ident) andalso al_truthy(xa_sb_has_p(("i:" ++ xa_tr_k2(Tlow, Ident)), Ctx))) of
                true -> xa_trat_must_bind(Alow, Tlow, Tys, nil, Ctx);
                false -> xa_trat_lookup_pp(Alow, Tys, xa_trmp_pp_of(Tlow, Ctx), Ctx)
            end
        end
    end.

%% A selected impl that lacks the binding (an impl seeded from a sibling unit whose own compile rejects it) fails
%% with the same diagnostic that compile reports, whichever unit is built first.
xa_trat_must_bind(Alow, Tlow, Tys, B, Ctx) ->
    case (B =:= nil orelse B =:= []) of
        true ->
            error(("Impl error: impl of trait " ++ (xa_tr_trait_disp(Tlow, Ctx) ++ (" for " ++ (case al_null(al_cdr(Tys)) of
    true -> xa_tr_ty_show(al_car(Tys));
    false -> xa_trmp_tuple_show(Tys)
end ++ (" does not bind associated type " ++ Alow))))));
        false -> B
    end.

%% Searches the parameterized impls of a trait for one whose patterns match a tuple.
xa_trat_lookup_pp(Alow, Tys, Pps, Ctx) ->
    case (Pps =:= nil orelse Pps =:= []) of
        true -> nil;
        false ->
            Env = xa_trmp_pats_match(al_car(al_car(Pps)), Tys, nil),
            case (Env =:= fail) of
                true -> xa_trat_lookup_pp(Alow, Tys, al_cdr(Pps), Ctx);
                false -> case (al_truthy(xa_trmp_closed_tuple_p(Tys)) andalso
                    al_null(xa_tr_has_cps_p(al_nth(1, al_car(Pps)), xa_tr_env_tys(al_nth(1, al_car(Pps)), Env, nil), Ctx, 1))) of
                    true -> error(("Type error: types " ++ (xa_trmp_tuple_show(Tys) ++ (" do not satisfy the element constraints of the impl that would bind associated type " ++ Alow))));
                    false -> xa_trat_bound_in(Alow, al_nth(3, al_car(Pps)), Env)
                end
            end
    end.

%% One binding of an impl's bindings, instantiated at the pattern environment `env` (nil when none).
xa_trat_bound_in(Alow, Binds, Env) ->
    B = xa_trat_bind_of_base(Alow, Binds),
    case (B =:= nil orelse B =:= []) of
        true -> nil;
        false -> case (Env =:= nil orelse Env =:= []) of
            true -> B;
            false -> xa_tr_subst_env(B, Env)
        end
    end.

%% One binding by base name.
xa_trat_bind_of_base(Nm, Binds) ->
    case al_null((is_list(Binds) andalso Binds =/= [])) of
        true -> nil;
        false -> case (xa_tr_base_name(al_car(al_car(Binds))) =:= xa_tr_base_name(Nm)) of
            true -> al_cdr(al_car(Binds));
            false -> xa_trat_bind_of_base(Nm, al_cdr(Binds))
        end
    end.

%% Normalizes the projections of a type the rewriter computed; inside a template's abstract check copy (`" ?abs"`)
%% a projection still open over the template's variables becomes its synthetic rigid parameter, or the type an
%% equality constraint (`" ?eqs"`) fixes it to. The identity when the program declares no associated type. The
%% type parameters still bound in `tps` are protected while impls are selected (`xa-trmp-norm-prot`).
xa_trat_fix_ty(Ty, Tps, Ctx) ->
    case (al_null((is_list(Ty) andalso Ty =/= [])) orelse al_null(xa_sb_has_p(" ?hasat", Ctx))) of
        true -> Ty;
        false ->
            N = xa_trmp_norm_prot(Ty, Tps, Ctx),
            case al_truthy(xa_tr_abs_p(Tps)) of
                true -> xa_trat_skolemize(N, Tps, Ctx);
                false -> N
            end
    end.

%% Replaces every open projection of a normalized type by its equality-constrained type or synthetic parameter.
xa_trat_skolemize(Ty, Tps, Ctx) ->
    case al_null((is_list(Ty) andalso Ty =/= [])) of
        true -> Ty;
        false -> case (al_truthy(xa_trat_proj_p(Ty, Ctx)) andalso al_truthy(xa_tr_ty_open_p(Ty, Tps))) of
            true -> Eh = xa_avl_get(" ?eqs", Tps),
            Hit = case (Eh =:= nil orelse Eh =:= []) of
                true -> nil;
                false -> xa_trat_eq_lookup(xa_tr_ty_key(Ty), al_cdr(Eh))
            end,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> al_sym(xa_trat_skolem_name(Ty));
                false -> case al_truthy(xa_avl_get(" ?eqv", Tps)) of
                    true -> Hit;
                    false -> xa_trat_skolemize1(Hit, xa_avl_put(" ?eqv", true, Tps), Ctx)
                end
            end;
            false -> xa_trat_skolem_list(Ty, Tps, Ctx, nil)
        end
    end.

%% Spine walk of `xa-trat-skolemize`.
xa_trat_skolem_list(Xs, Tps, Ctx, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> xa_tr_rev_onto(Acc, Xs);
            false -> xa_trat_skolem_list(al_cdr(Xs), Tps, Ctx, al_cons(xa_trat_skolemize1(al_car(Xs), Tps, Ctx), Acc))
        end
    end.

%% Indirection keeping `xa-trat-skolemize` free of non-tail direct self-recursion.
xa_trat_skolemize1(Ty, Tps, Ctx) ->
    xa_trat_skolemize(Ty, Tps, Ctx).

%% Type an equality constraint `((projection-key . T) ...)` fixes a projection to, or nil.
xa_trat_eq_lookup(K, Eqs) ->
    case (Eqs =:= nil orelse Eqs =:= []) of
        true -> nil;
        false -> case (K =:= al_car(al_car(Eqs))) of
            true -> al_cdr(al_car(Eqs));
            false -> xa_trat_eq_lookup(K, al_cdr(Eqs))
        end
    end.

%% Name of the synthetic rigid parameter of a projection: `__xat_at_<name>_<arg>...` (z-encoded components), so
%% equal projections share one name and no user name can take it (`__xat_` is reserved).
xa_trat_skolem_name(P) ->
    (xa_trat_skolem_pfx() ++ (xa_tr_zenc(al_str(al_car(P))) ++ xa_trat_skolem_args(al_cdr(P), ""))).

%% Appends `_<component>` per projection argument.
xa_trat_skolem_args(Xs, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false ->
            C = xa_tr_ty_comp(al_car(Xs)),
            xa_trat_skolem_args(
                al_cdr(Xs),
                (Acc ++ ("_" ++ case (C =:= nil orelse C =:= []) of
                    true -> xa_tr_zenc(format_sexp(al_car(Xs)));
                    false -> C
                end))
            )
    end.

%% Open projections of a form (signature and body), deduplicated by key: the synthetic parameters a check copy
%% declares.
xa_trat_collect_projs(Stk, Tps, Ctx, Seen, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_pairp(al_car(Stk))) of
            true -> xa_trat_collect_projs(al_cdr(Stk), Tps, Ctx, Seen, Acc);
            false -> case (al_truthy(xa_trat_proj_p(al_car(Stk), Ctx)) andalso
                al_truthy(xa_tr_ty_open_p(al_car(Stk), Tps))) of
                true -> K = xa_tr_ty_key(al_car(Stk)),
                xa_trat_collect_projs(
                    al_cdr(Stk),
                    Tps,
                    Ctx,
                    xa_avl_put(K, true, Seen),
                    case al_truthy(xa_sb_has_p(K, Seen)) of
                        true -> Acc;
                        false -> al_cons(al_car(Stk), Acc)
                    end
                );
                false -> case (is_atom(al_car(al_car(Stk))) andalso
                    (string:lowercase(al_str(al_car(al_car(Stk)))) =:= "__xa_uniq") andalso
                    al_pairp(al_cdr(al_car(Stk))) andalso
                    al_pairp(al_cdr(al_cdr(al_car(Stk)))) andalso
                    al_pairp(al_cdr(al_cdr(al_cdr(al_car(Stk)))))) of
                    true -> Q = al_nth(3, al_car(Stk)),
                    xa_trat_collect_projs(
                        al_cons(al_nth(2, al_car(Stk)), case ((is_list(Q) andalso Q =/= []) andalso
                            is_atom(al_car(Q)) andalso
                            (string:lowercase(al_str(al_car(Q))) =:= "quote") andalso
                            al_pairp(al_cdr(Q))) of
                            true -> al_cons(al_nth(1, Q), al_cdr(Stk));
                            false -> al_cdr(Stk)
                        end),
                        Tps,
                        Ctx,
                        Seen,
                        Acc
                    );
                    false -> case (is_atom(al_car(al_car(Stk))) andalso
                        (string:lowercase(al_str(al_car(al_car(Stk)))) =:= "quote")) of
                        true -> xa_trat_collect_projs(al_cdr(Stk), Tps, Ctx, Seen, Acc);
                        false -> xa_trat_collect_projs(
                            [al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))],
                            Tps,
                            Ctx,
                            Seen,
                            Acc
                        )
                    end
                end
            end
        end
    end.

%% Adds each synthetic parameter of `projs` (not fixed by an equality constraint) to the abstract mode map with the
%% bounds its associated type declares, returning `(mode-map . header-symbols)`. A projection that normalized to a
%% plain type (the binding of the parameterized impl a default method's check copy belongs to) needs none.
xa_trat_add_skolems(Projs, Tps, Ctx, Hs) ->
    case (Projs =:= nil orelse Projs =:= []) of
        true -> al_cons(Tps, lists:reverse(Hs));
        false -> case al_null(al_pairp(al_car(Projs))) of
            true -> xa_trat_add_skolems(al_cdr(Projs), Tps, Ctx, Hs);
            false -> xa_trat_add_skolems_1(Projs, Tps, Ctx, Hs)
        end
    end.

%% One projection of `xa-trat-add-skolems`.
xa_trat_add_skolems_1(Projs, Tps, Ctx, Hs) ->
    P = al_car(Projs),
    Eh = xa_avl_get(" ?eqs", Tps),
    Fixed = case al_truthy(Eh) of true -> xa_trat_eq_lookup(xa_tr_ty_key(P), al_cdr(Eh)); false -> nil end,
    Nm = xa_trat_skolem_name(P),
    Bs = xa_trat_assoc_bounds(string:lowercase(al_str(al_car(P))), Ctx),
    case (al_truthy(Fixed) orelse al_truthy(xa_str_in_list_p(Nm, xa_trat_sym_names(Hs, nil)))) of
        true -> xa_trat_add_skolems(al_cdr(Projs), Tps, Ctx, Hs);
        false -> xa_trat_add_skolems(al_cdr(Projs), xa_avl_put(Nm, Bs, Tps), Ctx, al_cons(al_sym(Nm), Hs))
    end.

%% Lowercase names of a symbol list.
xa_trat_sym_names(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_trat_sym_names(al_cdr(Xs), al_cons(string:lowercase(al_str(al_car(Xs))), Acc))
    end.

%% Declared bounds of an associated type (lowercase trait names), from its owning trait's record.
xa_trat_assoc_bounds(Alow, Ctx) ->
    Tlow = xa_trat_owner(Alow, Ctx),
    Trec = case (Tlow =:= nil orelse Tlow =:= []) of
        true -> nil;
        false -> xa_trmp_trec(Tlow, Ctx)
    end,
    D = case (Trec =:= nil orelse Trec =:= []) of
        true -> nil;
        false -> xa_trat_find_decl(Alow, xa_trmp_trec_assocs(Trec))
    end,
    case (D =:= nil orelse D =:= []) of
        true -> nil;
        false -> al_nth(2, D)
    end.

%% Substitution through a specialization's or check copy's `" ?sub"` map, then projection fixing through its
%% `" ?fix"` entry `(ctx . mode-map)`: the instantiation of every local annotation of a rewritten body.
xa_trat_subst_sub(Ty, Sub) ->
    R = xa_tr_subst_env(Ty, Sub),
    Fx = xa_avl_get(" ?fix", Sub),
    case (Fx =:= nil orelse Fx =:= []) of
        true -> R;
        false -> xa_trat_fix_ty(R, al_cdr(al_cdr(Fx)), al_car(al_cdr(Fx)))
    end.

%% Pushes the field value types of a `(record ...)` / `(!record ...)` form onto `stk`, stopping at `&open` so a
%% row variable is never mistaken for a refined alias.
xa_trat_rec_ref_kids(Items, Stk) ->
    case al_null((is_list(Items) andalso Items =/= [])) of
        true -> Stk;
        false -> case al_truthy(xa_rec_sym_is_p(al_car(Items), "&open")) of
            true -> Stk;
            false -> It = al_car(Items),
            xa_trat_rec_ref_kids(
                al_cdr(Items),
                case al_null(((is_list(It) andalso It =/= []) andalso al_pairp(al_cdr(It)))) of
                    true -> Stk;
                    false -> case al_pairp(al_cdr(al_cdr(It))) of
                        true -> al_cons(al_nth(2, It), Stk);
                        false -> al_cons(al_nth(1, It), Stk)
                    end
                end
            )
        end
    end.

%% Explicit-stack test of whether a type expression mentions any refined alias in `ctx` (outside `tps` and
%% quoted singleton symbols) or contains an inline refinement `(Base var pred)` when `tnames` is provided.
xa_trat_ty_has_ref_p(Stk, Tps, Tnames, Ctx) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((X =:= nil orelse X =:= []) orelse is_number(X) orelse is_list(X)) of
                true -> xa_trat_ty_has_ref_p(Rem, Tps, Tnames, Ctx);
                false -> case is_atom(X) of
                    true -> Low = string:lowercase(al_str(X)),
                    case (al_null(case al_truthy(Tps) of true -> xa_sb_has_p(Low, Tps); false -> nil end) andalso
                        al_truthy(xa_trat_refined_alias_p(Low, Ctx))) of
                        true -> true;
                        false -> xa_trat_ty_has_ref_p(Rem, Tps, Tnames, Ctx)
                    end;
                    false -> case al_null(case (is_list(X) andalso X =/= []) of
                        true ->
                            case al_truthy(xa_proper_list_p(X)) of
                                true ->
                                    (is_atom(al_car(X)) andalso (not al_null(al_car(X))));
                                false -> nil
                            end;
                        false -> nil
                    end) of
                        true -> xa_trat_ty_has_ref_p(Rem, Tps, Tnames, Ctx);
                        false -> H = string:lowercase(al_str(al_car(X))),
                        case ((H =:= "quote") orelse (H =:= "struct")) of
                            true -> xa_trat_ty_has_ref_p(Rem, Tps, Tnames, Ctx);
                            false -> case (al_truthy(Tnames) andalso (xa_ref_spec_kind(X, Tnames, Tps) =:= 2)) of
                                true -> true;
                                false -> case (al_null(case al_truthy(Tps) of true -> xa_sb_has_p(H, Tps); false -> nil end) andalso
                                    al_truthy(xa_trat_refined_alias_p(H, Ctx))) of
                                    true -> true;
                                    false -> case al_truthy(xa_rec_type_p(X)) of
                                        true -> xa_trat_ty_has_ref_p(xa_trat_rec_ref_kids(al_cdr(X), Rem), Tps, Tnames, Ctx);
                                        false -> case ((H =:= "fn") andalso al_pairp(al_cdr(X)) andalso al_truthy(xa_proper_list_p(al_nth(1, X)))) of
                                            true -> xa_trat_ty_has_ref_p(
                                                xa_append_fast(al_nth(1, X), xa_append_fast(xa_trat_fn_tail(al_cdr(al_cdr(X))), Rem)),
                                                Tps,
                                                Tnames,
                                                Ctx
                                            );
                                            false -> xa_trat_ty_has_ref_p(xa_append_fast(al_cdr(X), Rem), Tps, Tnames, Ctx)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Collects `(name-low tpset body)` for every `(type ...)` and `__xa_type_meta` in `forms`, seeding `tyar:` for
%% any foreign `__xa_type_meta` already marked refined. Returns `(aliases . ctx)`.
xa_trat_ref_collect(Forms, Acc, Ctx) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> al_cons(Acc, Ctx);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "type") andalso
                al_truthy(xa_proper_list_p(F)) andalso
                (xa_list_len(F) =:= 3)) of
                true -> Disp = xa_tr_hdr_disp(al_nth(1, F)),
                case (Disp =:= nil orelse Disp =:= []) of
                    true -> xa_trat_ref_collect(al_cdr(Forms), Acc, Ctx);
                    false ->
                        Tps = case al_pairp(al_nth(1, F)) of
                            true -> xa_str_list_to_avl(xa_tr_hdr_tvs(al_cdr(al_nth(1, F)), nil), nil);
                            false -> nil
                        end,
                        xa_trat_ref_collect(al_cdr(Forms), al_cons([string:lowercase(Disp), Tps, al_nth(2, F)], Acc), Ctx)
                end;
                false -> case ((is_list(F) andalso F =/= []) andalso
                    is_atom(al_car(F)) andalso
                    (string:lowercase(al_str(al_car(F))) =:= "__xa_type_meta") andalso
                    al_truthy(xa_proper_list_p(F)) andalso
                    (xa_list_len(F) >= 5) andalso
                    is_list(al_nth(1, F))) of
                    true -> Low = string:lowercase(al_nth(1, F)),
                    Tps_1 = xa_str_list_to_avl(xa_tr_meta_tps(al_nth(3, F), nil), nil),
                    Ctx1 = case ((xa_list_len(F) =:= 6) andalso (not al_null(al_nth(5, F)))) of
                        true -> xa_avl_put(("tyar:" ++ Low), true, Ctx);
                        false -> Ctx
                    end,
                    xa_trat_ref_collect(al_cdr(Forms), al_cons([Low, Tps_1, al_nth(4, F)], Acc), Ctx1);
                    false -> xa_trat_ref_collect(al_cdr(Forms), Acc, Ctx)
                end
            end
    end.

%% One pass of the `tyar:` fixed point over `aliases`, returning `(changed-p . ctx)`.
xa_trat_ref_step(Aliases, Tnames, Ctx, Chg) ->
    case (Aliases =:= nil orelse Aliases =:= []) of
        true -> al_cons(Chg, Ctx);
        false ->
            A = al_car(Aliases),
            Low = al_nth(0, A),
            case (al_truthy(xa_trat_refined_alias_p(Low, Ctx)) orelse
                al_null(xa_trat_ty_has_ref_p([al_nth(2, A)], al_nth(1, A), Tnames, Ctx))) of
                true -> xa_trat_ref_step(al_cdr(Aliases), Tnames, Ctx, Chg);
                false -> xa_trat_ref_step(al_cdr(Aliases), Tnames, xa_avl_put(("tyar:" ++ Low), true, Ctx), true)
            end
    end.

%% Iterates `xa-trat-ref-step` until no new alias becomes refined, making `tyar:` independent of declaration order.
xa_trat_ref_fp(Aliases, Tnames, Ctx) ->
    R = xa_trat_ref_step(Aliases, Tnames, Ctx, nil),
    case al_truthy(al_car(R)) of
        true -> xa_trat_ref_fp(Aliases, Tnames, al_cdr(R));
        false -> al_cdr(R)
    end.

%% Seeds `ctx` with `tyar:` for every direct and transitive refined alias in `forms00` (and any seeded `ifm`
%% stashed under `" ?ifm"`), computed as a fixed point before `xa-ref-desugar` strips refinement predicates.
xa_trat_refined_seed_into(Forms00, Ctx) ->
    Tnames = xa_ref_collect_tnames(Forms00, nil),
    C0 = xa_trat_refined_put(xa_ref_refined_names(Forms00), Ctx),
    Ifmh = case (Ctx =:= nil orelse Ctx =:= []) of
        true -> nil;
        false -> xa_avl_get(" ?ifm", Ctx)
    end,
    Col0 = case (Ifmh =:= nil orelse Ifmh =:= []) of
        true -> al_cons(nil, C0);
        false -> xa_trat_ref_collect(al_cdr(Ifmh), nil, C0)
    end,
    Col = xa_trat_ref_collect(Forms00, al_car(Col0), al_cdr(Col0)),
    case al_null(al_car(Col)) of
        true -> al_cdr(Col);
        false -> xa_trat_ref_fp(al_car(Col), Tnames, al_cdr(Col))
    end.

%% Seed context marking the program's refined aliases (`tyar:`), read from the forms before `xa-ref-desugar`
%% rewrites each into a plain alias, so Pass A can reject an associated type bound to one; nil when there is none.
xa_trat_refined_seed(Forms00) ->
    xa_trat_refined_seed_into(Forms00, nil).

%% Puts `tyar:<name>` for each refined alias name.
xa_trat_refined_put(Ns, Ctx) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Ctx;
        false -> xa_trat_refined_put(al_cdr(Ns), xa_avl_put(("tyar:" ++ al_car(Ns)), true, Ctx))
    end.

%% Collects `assoc-name -> trait-arity` from Pass A's context keys into an AVL map for macro-time validation.
xa_trat_mac_assoc_loop(Ks, Ctx, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> case ((al_len(al_car(Ks)) > 3) andalso (al_sub(al_car(Ks), 0, 3) =:= "at:")) of
            true -> Nm = al_sub(al_car(Ks), 3, al_len(al_car(Ks))),
            Tlow = al_cdr(xa_avl_get(al_car(Ks), Ctx)),
            Trec = xa_trmp_trec(Tlow, Ctx),
            Ar = case (Trec =:= nil orelse Trec =:= []) of
                true -> 0;
                false -> xa_trmp_trec_n(Trec)
            end,
            xa_trat_mac_assoc_loop(al_cdr(Ks), Ctx, xa_avl_put(Nm, Ar, Acc));
            false -> xa_trat_mac_assoc_loop(al_cdr(Ks), Ctx, Acc)
        end
    end.

%% Attaches Pass A's declared associated types (`__assoc_types`) to macro table `stbl` so `let` binder
%% validation defers associated-type projections `(Assoc T ...)` until Pass B normalizes or skolemizes them.
xa_trat_mac_assoc_map(Pa, Stbl) ->
    case ((Pa =:= nil orelse Pa =:= []) orelse al_null(xa_sb_has_p(" ?hasat", al_cdr(Pa)))) of
        true -> Stbl;
        false ->
            Atmap = xa_trat_mac_assoc_loop(xa_avl_keys_stk([al_cdr(Pa)], nil), al_cdr(Pa), nil),
            case (Atmap =:= nil orelse Atmap =:= []) of
                true -> Stbl;
                false -> xa_avl_put("__assoc_types", Atmap, Stbl)
            end
    end.

%% Adds the associated type names a module trait declares to the module's type scope (arity: the trait's own
%% parameter count), so a bare `Elem` or a projection `(Elem c)` written in the module or by an importer
%% resolves to the one member `m/elem`, as a module struct or alias name does.
xa_trat_mod_assoc_types(F, Typmap) ->
    N = case (al_pairp(al_cdr(F)) andalso al_pairp(al_nth(1, F))) of
        true -> xa_list_len(al_cdr(al_nth(1, F)));
        false -> 0
    end,
    xa_trat_mod_assoc_loop(
        case al_pairp(al_cdr(F)) of
            true -> al_cdr(al_cdr(F));
            false -> nil
        end,
        N,
        Typmap
    ).

%% Walks the trait body entries of `xa-trat-mod-assoc-types`.
xa_trat_mod_assoc_loop(Es, N, Typmap) ->
    case al_null((is_list(Es) andalso Es =/= [])) of
        true -> Typmap;
        false -> case (al_truthy(xa_trmp_assoc_entry_p(al_car(Es))) andalso
            al_pairp(al_cdr(al_car(Es))) andalso
            is_atom(al_nth(1, al_car(Es))) andalso
            (not al_null(al_nth(1, al_car(Es))))) of
            true -> xa_trat_mod_assoc_loop(
                al_cdr(Es),
                N,
                xa_avl_put(string:lowercase(al_str(al_nth(1, al_car(Es)))), N, Typmap)
            );
            false -> xa_trat_mod_assoc_loop(al_cdr(Es), N, Typmap)
        end
    end.

%% Fails closed when an associated type takes the name of a definition, macro or FFI import of this unit, exactly
%% as a trait method may not (`xa-tr-chk-collisions`).
xa_trat_chk_def_collisions(Ks, Ctx) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case ((al_len(al_car(Ks)) > 3) andalso (al_sub(al_car(Ks), 0, 3) =:= "at:")) of
            true -> Nm = al_sub(al_car(Ks), 3, al_len(al_car(Ks))),
            case (al_truthy(xa_sb_has_p(("f:" ++ Nm), Ctx)) orelse
                al_truthy(xa_sb_has_p(("g:" ++ Nm), Ctx)) orelse
                al_truthy(xa_sb_has_p(("x:" ++ Nm), Ctx))) of
                true -> error(("Trait error: associated type " ++ (Nm ++ (" of trait " ++ (al_cdr(xa_avl_get(al_car(Ks), Ctx)) ++ (" collides with the definition of " ++ (Nm ++ " in this unit")))))));
                false -> xa_trat_chk_def_collisions(al_cdr(Ks), Ctx)
            end;
            false -> xa_trat_chk_def_collisions(al_cdr(Ks), Ctx)
        end
    end.

%% Associated type names declared by the unit's own trait forms and by the meta2 records of its sibling interface,
%% as an AVL set: a projection over one of them in an `S` line is a template detail no sibling can resolve.
xa_trat_iface_names(Forms, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false -> case (al_pairp(al_car(Forms)) andalso
            is_atom(al_car(al_car(Forms))) andalso
            (string:lowercase(al_str(al_car(al_car(Forms)))) =:= "trait")) of
            true -> xa_trat_iface_names(al_cdr(Forms), xa_trat_iface_decl_names(al_cdr(al_cdr(al_car(Forms))), Acc));
            false -> case (al_pairp(al_car(Forms)) andalso
                is_atom(al_car(al_car(Forms))) andalso
                (string:lowercase(al_str(al_car(al_car(Forms)))) =:= "__xa_trait_meta2")) of
                true -> xa_trat_iface_names(al_cdr(Forms), xa_trat_iface_meta_names(xa_nth_safe(6, al_car(Forms)), Acc));
                false -> xa_trat_iface_names(al_cdr(Forms), Acc)
            end
        end
    end.

%% Names of the `(:type Name ...)` entries of a trait body.
xa_trat_iface_decl_names(Es, Acc) ->
    case al_null((is_list(Es) andalso Es =/= [])) of
        true -> Acc;
        false -> case (al_truthy(xa_trmp_assoc_entry_p(al_car(Es))) andalso
            al_pairp(al_cdr(al_car(Es))) andalso
            is_atom(al_nth(1, al_car(Es)))) of
            true -> xa_trat_iface_decl_names(
                al_cdr(Es),
                xa_avl_put(string:lowercase(al_str(al_nth(1, al_car(Es)))), true, Acc)
            );
            false -> xa_trat_iface_decl_names(al_cdr(Es), Acc)
        end
    end.

%% Names of the associated type slot of a meta2 record.
xa_trat_iface_meta_names(As, Acc) ->
    case al_null((is_list(As) andalso As =/= [])) of
        true -> Acc;
        false -> xa_trat_iface_meta_names(al_cdr(As), xa_avl_put(string:lowercase(al_car(al_car(As))), true, Acc))
    end.

%% Tests whether a type mentions a projection over a name of `atset`. The left side of a dyn binding
%% `(= (Elem) T)` names an associated type, not a projection, so only its right side is scanned.
xa_trat_iface_proj_p(Stk, Atset) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_null(al_pairp(al_car(Stk))) of
            true -> xa_trat_iface_proj_p(al_cdr(Stk), Atset);
            false -> case (is_atom(al_car(al_car(Stk))) andalso
                (al_str(al_car(al_car(Stk))) =:= "=") andalso
                al_pairp(al_cdr(al_car(Stk))) andalso
                al_pairp(al_cdr(al_cdr(al_car(Stk))))) of
                true -> xa_trat_iface_proj_p(al_cons(al_cdr(al_cdr(al_car(Stk))), al_cdr(Stk)), Atset);
                false -> case (is_atom(al_car(al_car(Stk))) andalso
                    (not al_null(al_car(al_car(Stk)))) andalso
                    al_truthy(xa_sb_has_p(string:lowercase(al_str(al_car(al_car(Stk)))), Atset))) of
                    true -> true;
                    false -> xa_trat_iface_proj_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Atset)
                end
            end
        end
    end.

%% Drops every parameter or return annotation that mentions a projection from the definitions an interface
%% publishes `S` lines for (the parameter stays, untyped), so a sibling never meets an unresolvable type.
xa_trat_iface_strip(Defs, Atset, Acc) ->
    case (Atset =:= nil orelse Atset =:= []) of
        true -> Defs;
        false -> case al_null((is_list(Defs) andalso Defs =/= [])) of
            true -> lists:reverse(Acc);
            false -> xa_trat_iface_strip(al_cdr(Defs), Atset, al_cons(xa_trat_strip_def(al_car(Defs), Atset), Acc))
        end
    end.

%% One definition of `xa-trat-iface-strip`.
xa_trat_strip_def(F, Atset) ->
    case al_null(case (is_list(F) andalso F =/= []) of
        true ->
            case al_pairp(al_cdr(F)) of
                true ->
                    case al_pairp(al_cdr(al_cdr(F))) of true -> xa_proper_list_p(al_nth(2, F)); false -> nil end;
                false -> nil
            end;
        false -> nil
    end) of
        true -> F;
        false ->
            Ps = xa_trat_strip_params(al_nth(2, F), Atset, nil),
            Rest = al_cdr(al_cdr(al_cdr(F))),
            Nrest = case ((is_list(Rest) andalso Rest =/= []) andalso
                is_atom(al_car(Rest)) andalso
                (al_str(al_car(Rest)) =:= "->") andalso
                al_pairp(al_cdr(Rest)) andalso
                al_truthy(xa_trat_iface_proj_p([al_nth(1, Rest)], Atset))) of
                true -> al_cdr(al_cdr(Rest));
                false -> Rest
            end,
            [al_car(F) | [al_nth(1, F) | al_cons(Ps, Nrest)]]
    end.

%% Parameters with projection-typed annotations reduced to bare names.
xa_trat_strip_params(Ps, Atset, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xa_trat_strip_params(
                al_cdr(Ps),
                Atset,
                al_cons(case ((is_list(P) andalso P =/= []) andalso
                    al_pairp(al_cdr(P)) andalso
                    al_truthy(xa_trat_iface_proj_p([al_nth(1, P)], Atset))) of
                    true -> al_car(P);
                    false -> P
                end, Acc)
            )
    end.

%% Tests whether a list is a proper list of non-empty strings.
xa_trmp_strs_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case al_truthy(xa_tr_meta_str_p(al_car(Xs))) of
                true -> xa_trmp_strs_p(al_cdr(Xs));
                false -> nil
            end
        end
    end.

%% Validates the method tuples of a meta2 trait record.
xa_trmp_valid_methods2_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false -> case al_null((is_list(Ms) andalso Ms =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(Ms)) andalso
                al_truthy(xa_proper_list_p(al_car(Ms))) andalso
                (xa_list_len(al_car(Ms)) =:= 5) andalso
                al_truthy(xa_tr_meta_str_p(al_nth(0, al_car(Ms)))) andalso
                al_truthy(xa_tr_valid_params_p(al_nth(1, al_car(Ms)))) andalso
                (not al_null(al_nth(2, al_car(Ms)))) andalso
                al_truthy(xa_tr_valid_effs_p(al_nth(3, al_car(Ms)))) andalso
                al_truthy(xa_tr_valid_ctrs_p(al_nth(4, al_car(Ms))))) of
                true -> xa_trmp_valid_methods2_p(al_cdr(Ms));
                false -> nil
            end
        end
    end.

%% Validates the `(("<super>" idx ...) ...)` slot against the trait's arity.
xa_trmp_valid_smaps_p(Sm, N) ->
    case (Sm =:= nil orelse Sm =:= []) of
        true -> true;
        false -> case al_null((is_list(Sm) andalso Sm =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(Sm)) andalso
                al_truthy(xa_proper_list_p(al_car(Sm))) andalso
                al_truthy(xa_tr_meta_str_p(al_car(al_car(Sm)))) andalso
                al_pairp(al_cdr(al_car(Sm))) andalso
                al_truthy(xa_trmp_idxs_p(al_cdr(al_car(Sm)), N))) of
                true -> xa_trmp_valid_smaps_p(al_cdr(Sm), N);
                false -> nil
            end
        end
    end.

%% Tests whether every element is a fixnum index below `n`.
xa_trmp_idxs_p(Xs, N) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_number(al_car(Xs)) andalso
            al_null(is_float(al_car(Xs))) andalso
            (al_car(Xs) >= 0) andalso
            (al_car(Xs) < N)) of
            true -> xa_trmp_idxs_p(al_cdr(Xs), N);
            false -> nil
        end
    end.

%% Validates the associated type slot `(("<assoc>" ("<bound>" ...)) ...)`.
xa_trmp_valid_assocs_p(As) ->
    case (As =:= nil orelse As =:= []) of
        true -> true;
        false -> case al_null((is_list(As) andalso As =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(As)) andalso
                al_truthy(xa_proper_list_p(al_car(As))) andalso
                (xa_list_len(al_car(As)) =:= 2) andalso
                al_truthy(xa_tr_meta_str_p(al_car(al_car(As)))) andalso
                al_truthy(xa_trmp_strs_p(al_nth(1, al_car(As))))) of
                true -> xa_trmp_valid_assocs_p(al_cdr(As));
                false -> nil
            end
        end
    end.

%% Validates a `__xa_trait_meta2` record (mirrored by `xal-xif-valid-meta2-p` in the linker).
xa_trmp_valid_trait2_p(M) ->
    case al_truthy(xa_proper_list_p(M)) of
        true ->
            case al_truthy(xa_str_in(al_str(xa_list_len(M)), "8", "9")) of
                true ->
                    case al_truthy(xa_tref_valid_trait_slot_p(M)) of
                        true ->
                            case al_truthy(xa_trmp_meta_name_p(al_nth(1, M))) of
                                true ->
                                    case al_truthy(xa_tr_meta_str_p(al_nth(2, M))) of
                                        true ->
                                            case al_pairp(al_nth(3, M)) of
                                                true ->
                                                    case al_truthy(xa_trmp_strs_p(al_nth(3, M))) of
                                                        true ->
                                                            case al_truthy(xa_trmp_fresh_p(xa_trmp_lows_of(al_nth(3, M), nil), nil)) of
                                                                true ->
                                                                    case al_pairp(al_nth(4, M)) of
                                                                        true ->
                                                                            case al_truthy(xa_trmp_valid_methods2_p(al_nth(4, M))) of
                                                                                true ->
                                                                                    case al_truthy(xa_trmp_valid_smaps_p(al_nth(5, M), xa_list_len(al_nth(3, M)))) of
                                                                                        true ->
                                                                                            case al_null(xa_trmp_self_super_p(al_nth(5, M), al_nth(1, M))) of
                                                                                                true ->
                                                                                                    case al_truthy(xa_trmp_valid_assocs_p(al_nth(6, M))) of
                                                                                                        true ->
                                                                                                            xa_trmp_strs_p(al_nth(7, M));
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
            end;
        false -> nil
    end.

%% A published template header's `:where` tail: the keyword is `:where` and at least one constraint follows,
%% each a proper list `(Trait T ...)` or `(= (Assoc T ...) T)` of type expressions (symbols and proper lists).
xa_trmp_tgx_where_p(Kw, Cs) ->
    case (string:lowercase(al_str(Kw)) =:= ":where") of
        true ->
            case (is_list(Cs) andalso Cs =/= []) of true -> xa_trmp_tgx_cons_p(Cs); false -> nil end;
        false -> nil
    end.

%% Each constraint of a published `:where` tail.
xa_trmp_tgx_cons_p(Cs) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> true;
        false -> case ((is_list(Cs) andalso Cs =/= []) andalso
            al_pairp(al_car(Cs)) andalso
            al_truthy(xa_proper_list_p(al_car(Cs))) andalso
            is_atom(al_car(al_car(Cs))) andalso
            (not al_null(al_car(al_car(Cs)))) andalso
            al_pairp(al_cdr(al_car(Cs))) andalso
            al_truthy(xa_trmp_tgx_tyx_p([al_cdr(al_car(Cs))]))) of
            true -> xa_trmp_tgx_cons_p(al_cdr(Cs));
            false -> nil
        end
    end.

%% Explicit-stack test that a list of type expressions holds only non-nil symbols, non-negative integers and
%% proper lists (accepting length-indexed vector counts such as `(f64-vec 4)` in `:where` constraints).
xa_trmp_tgx_tyx_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false -> case al_null(al_car(Stk)) of
            true -> xa_trmp_tgx_tyx_p(al_cdr(Stk));
            false -> case is_atom(al_car(Stk)) of
                true -> xa_trmp_tgx_tyx_p(al_cdr(Stk));
                false -> case (is_number(al_car(Stk)) andalso al_null(is_float(al_car(Stk))) andalso (al_car(Stk) >= 0)) of
                    true -> xa_trmp_tgx_tyx_p(al_cdr(Stk));
                    false -> case (al_pairp(al_car(Stk)) andalso al_truthy(xa_proper_list_p(al_car(Stk)))) of
                        true -> xa_trmp_tgx_tyx_p(xa_append_fast(al_car(Stk), al_cdr(Stk)));
                        false -> nil
                    end
                end
            end
        end
    end.

%% A published trait name: a non-empty string that is neither space-led (reserved) nor a keyword.
xa_trmp_meta_name_p(S) ->
    case al_truthy(xa_tr_meta_str_p(S)) of
        true ->
            (al_null((al_at(S, 0) =:= 32)) andalso al_null((al_at(S, 0) =:= 58)));
        false -> nil
    end.

%% Lowercase copies of a list of strings.
xa_trmp_lows_of(Xs, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_trmp_lows_of(al_cdr(Xs), al_cons(string:lowercase(al_car(Xs)), Acc))
    end.

%% Tests whether a supertrait slot names the trait itself.
xa_trmp_self_super_p(Sm, Tlow) ->
    case al_null((is_list(Sm) andalso Sm =/= [])) of
        true -> nil;
        false -> case (string:lowercase(al_car(al_car(Sm))) =:= string:lowercase(Tlow)) of
            true -> true;
            false -> xa_trmp_self_super_p(al_cdr(Sm), Tlow)
        end
    end.

%% Tests whether every declared impl variable occurs in the published patterns.
xa_trmp_ivars_used_p(Ivs, Pats) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> true;
        false -> case al_truthy(xa_trmp_ty_mentions_p([Pats], al_car(Ivs))) of
            true -> xa_trmp_ivars_used_p(al_cdr(Ivs), Pats);
            false -> nil
        end
    end.

%% Validates one published pattern against the impl's variable names (each variable at most once overall).
xa_trmp_valid_pats_p(Ps, Ivs, Seen, Anchored) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> case Anchored of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                (Ivs =:= nil orelse Ivs =:= [])
        end;
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> nil;
            false -> case al_truthy(xa_tr_meta_str_p(al_car(Ps))) of
                true -> xa_trmp_valid_pats_p(al_cdr(Ps), Ivs, Seen, true);
                false -> case (is_atom(al_car(Ps)) andalso (not al_null(al_car(Ps)))) of
                    true -> V = string:lowercase(al_str(al_car(Ps))),
                    case al_truthy(xa_str_in_list_p(V, Ivs)) of
                        true ->
                            case al_null(xa_sb_has_p(V, Seen)) of
                                true ->
                                    xa_trmp_valid_pats_p(al_cdr(Ps), Ivs, xa_avl_put(V, true, Seen), Anchored);
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case (al_pairp(al_car(Ps)) andalso
                        al_truthy(xa_proper_list_p(al_car(Ps))) andalso
                        is_atom(al_car(al_car(Ps))) andalso
                        al_pairp(al_cdr(al_car(Ps)))) of
                        true -> Vs = xa_tr_lows(al_cdr(al_car(Ps)), nil),
                        case (xa_list_len(Vs) =:= xa_list_len(al_cdr(al_car(Ps)))) of
                            true ->
                                case al_truthy(xa_trmp_all_in_p(Vs, Ivs)) of
                                    true ->
                                        case al_truthy(xa_trmp_fresh_p(Vs, Seen)) of
                                            true ->
                                                xa_trmp_valid_pats_p(al_cdr(Ps), Ivs, xa_str_list_to_avl(Vs, Seen), true);
                                            false -> nil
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

%% Tests whether no name of a list is in `seen` and none repeats.
xa_trmp_fresh_p(Vs, Seen) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> true;
        false -> case al_truthy(xa_sb_has_p(al_car(Vs), Seen)) of
            true -> nil;
            false -> xa_trmp_fresh_p(al_cdr(Vs), xa_avl_put(al_car(Vs), true, Seen))
        end
    end.

%% Validates a `__xa_impl_meta2` record: arity-free patterns that are linear and anchored, method pairs,
%% variable constraint lists and binding pairs.
xa_trmp_valid_impl2_p(M) ->
    case al_truthy(xa_proper_list_p(M)) of
        true ->
            case al_truthy(xa_str_in(al_str(xa_list_len(M)), "6", "7")) of
                true ->
                    case al_truthy(xa_trmp_meta_name_p(al_nth(1, M))) of
                        true ->
                            case al_pairp(al_nth(2, M)) of
                                true ->
                                    case al_truthy(xa_proper_list_p(al_nth(2, M))) of
                                        true ->
                                            case al_truthy(xa_proper_list_p(al_nth(4, M))) of
                                                true ->
                                                    case al_truthy(xa_trmp_valid_ivars_p(al_nth(4, M))) of
                                                        true ->
                                                            case al_truthy(xa_tref_ivars_clean_p(al_nth(4, M))) of
                                                                true ->
                                                                    case al_truthy(xa_tref_valid_impl_slot_p(M, xa_trmp_ivar_names(al_nth(4, M), nil))) of
                                                                        true ->
                                                                            case al_truthy(xa_trmp_valid_pats_p(al_nth(2, M), xa_trmp_ivar_names(al_nth(4, M), nil), nil, nil)) of
                                                                                true ->
                                                                                    case al_truthy(xa_trmp_ivars_used_p(xa_trmp_ivar_names(al_nth(4, M), nil), al_nth(2, M))) of
                                                                                        true ->
                                                                                            case al_truthy(xa_proper_list_p(al_nth(3, M))) of
                                                                                                true ->
                                                                                                    case al_truthy(xa_tr_valid_impl_methods_p(al_nth(3, M))) of
                                                                                                        true ->
                                                                                                            xa_trmp_valid_binds_p(al_nth(5, M));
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
            end;
        false -> nil
    end.

%% Validates `(("<var>" "<trait>" ...) ...)`.
xa_trmp_valid_ivars_p(Es) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> true;
        false -> case (al_pairp(al_car(Es)) andalso al_truthy(xa_trmp_strs_p(al_car(Es)))) of
            true -> xa_trmp_valid_ivars_p(al_cdr(Es));
            false -> nil
        end
    end.

%% Variable names of a validated variable list.
xa_trmp_ivar_names(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_trmp_ivar_names(al_cdr(Es), al_cons(string:lowercase(al_car(al_car(Es))), Acc))
    end.

%% Validates `(("<assoc>" <type>) ...)`.
xa_trmp_valid_binds_p(Bs) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> true;
        false -> case al_null((is_list(Bs) andalso Bs =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(Bs)) andalso
                al_truthy(xa_proper_list_p(al_car(Bs))) andalso
                (xa_list_len(al_car(Bs)) =:= 2) andalso
                al_truthy(xa_tr_meta_str_p(al_car(al_car(Bs)))) andalso
                (not al_null(al_nth(1, al_car(Bs))))) of
                true -> xa_trmp_valid_binds_p(al_cdr(Bs));
                false -> nil
            end
        end
    end.

%% Tests whether an interface record is a well-formed meta2 record or an accepted XIF1 feature marker.
xa_trmp_valid_meta_p(M) ->
    H = string:lowercase(al_str(al_car(M))),
    case (H =:= "__xa_trait_meta2") of
        true -> xa_trmp_valid_trait2_p(M);
        false -> case (H =:= "__xa_impl_meta2") of
            true -> xa_trmp_valid_impl2_p(M);
            false -> case (H =:= "__xa_xif_feat") of
                true -> case al_truthy(xa_proper_list_p(M)) of
                    true ->
                        case (xa_list_len(M) =:= 2) of
                            true ->
                                xa_str_in(al_nth(1, M), "t15", "t18", "t21");
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Orders interface records so every trait record (and every other declaration) is seeded before any impl
%% record, whichever unit's records came first: an impl is registered against its trait's record.
xa_trmp_impls_last(Forms, Pre, Post) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> xa_append_fast(lists:reverse(Pre), lists:reverse(Post));
        false -> case (al_pairp(al_car(Forms)) andalso
            is_atom(al_car(al_car(Forms))) andalso
            al_truthy(xa_str_in(string:lowercase(al_str(al_car(al_car(Forms)))), "__xa_impl_meta", "__xa_impl_meta2"))) of
            true -> xa_trmp_impls_last(al_cdr(Forms), Pre, al_cons(al_car(Forms), Post));
            false -> xa_trmp_impls_last(al_cdr(Forms), al_cons(al_car(Forms), Pre), Post)
        end
    end.

%% Tests whether an impl form is lowered for the interface the Wave-T15 way: several target positions or an
%% associated type binding (a single-position impl without one keeps the Wave-T11 path byte for byte).
xa_trmp_iface_mp_impl_p(F) ->
    H = xa_trmp_impl_hdr(F),
    case (is_list(H) andalso H =/= []) of
        true ->
            case al_pairp(al_cdr(H)) of
                true ->
                    case al_pairp(al_cdr(al_cdr(H))) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_trmp_has_assoc_p(
                                case al_truthy(xa_trmp_pimpl_form_p(F)) of
                                    true -> al_cdr(al_cdr(al_cdr(F)));
                                    false -> al_cdr(al_cdr(F))
                                end
                            )
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Interface lowering of a Wave-T15 impl: a concrete impl's methods become `def`s of their shared-contract helper
%% names (the `S` stubs siblings link against); a parameterized impl publishes no callable helper.
xa_trmp_iface_lower_impl(F) ->
    H = xa_trmp_impl_hdr(F),
    Tlow = case is_atom(al_car(H)) of
        true -> string:lowercase(al_str(al_car(H)));
        false -> nil
    end,
    Comp = case (Tlow =:= nil orelse Tlow =:= []) of
        true -> nil;
        false -> xa_trmp_tuple_comp(al_cdr(H), nil)
    end,
    case ((Comp =:= nil orelse Comp =:= []) orelse al_truthy(xa_trmp_pimpl_form_p(F))) of
        true -> nil;
        false -> xa_trmp_iface_lower_ms(al_cdr(al_cdr(F)), Tlow, Comp, nil)
    end.

%% Rewrites each method definition of a concrete Wave-T15 impl to its helper name, skipping `(:type ...)` entries.
xa_trmp_iface_lower_ms(Ds, Tlow, Comp, Acc) ->
    case al_null((is_list(Ds) andalso Ds =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Ds),
            Nm = case ((is_list(D) andalso D =/= []) andalso
                is_atom(al_car(D)) andalso
                al_truthy(xa_proper_list_p(D)) andalso
                al_pairp(al_cdr(D)) andalso
                al_pairp(al_cdr(al_cdr(D))) andalso
                al_truthy(xa_trm_def_head_p(string:lowercase(al_str(al_car(D)))))) of
                true -> xa_def_hdr_name(al_nth(1, D));
                false -> nil
            end,
            xa_trmp_iface_lower_ms(
                al_cdr(Ds),
                Tlow,
                Comp,
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Acc;
                    false -> al_cons([al_car(D) | al_cons(al_sym(xa_tr_impl_name_c(Tlow, Comp, xa_tr_base_name(string:lowercase(al_str(Nm))))), al_cdr(al_cdr(D)))], Acc)
                end
            )
    end.

%% Interface triggers of an impl's other target positions (the Wave-T11 path names only the first).
xa_trmp_iface_impl_trigs(F, Acc) ->
    H = xa_trmp_impl_hdr(F),
    case ((is_list(H) andalso H =/= []) andalso al_pairp(al_cdr(H))) of
        true -> xa_trmp_trig_heads(al_cdr(al_cdr(H)), Acc);
        false -> Acc
    end.

%% Lowercase head names of a list of target types.
xa_trmp_trig_heads(Tys, Acc) ->
    case al_null((is_list(Tys) andalso Tys =/= [])) of
        true -> Acc;
        false ->
            Hd = xa_tr_ty_head(al_car(Tys)),
            xa_trmp_trig_heads(
                al_cdr(Tys),
                case (Hd =:= nil orelse Hd =:= []) of
                    true -> Acc;
                    false -> al_cons(Hd, Acc)
                end
            )
    end.

%% 28-bit FNV-1a style hash of a string's bytes from `h`, kept in fixnum range on every target.
xa_trmp_fnv(S, I, N, H) ->
    case (I >= N) of
        true -> H;
        false -> xa_trmp_fnv(S, (I + 1), N, al_mod(((H bxor al_at(S, I)) * 16777619), 268435399))
    end.

%% Generated-body identity of one compiled function: two independent hashes of its normalized definition record,
%% combined into one 56-bit value (never zero).
xa_trmp_gen_ident(Txt) ->
    N = al_len(Txt),
    ((xa_trmp_fnv(Txt, 0, N, 2166136261) * 268435456) bxor xa_trmp_fnv(Txt, 0, N, 84696351)).

%% `CAP_EXPORT __xat_gid:<fn> <identity>` object lines for every compiler-generated (`__xat_`) function of a unit:
%% the generated-body identity the linker requires to agree before it folds two units' definitions of one
%% generated symbol (carried in the CAP_EXPORT table under a name no function can take). `gctx` is the identity
%% context of `xa-trxu-gid-ctx`, which gives the members of a recursive generated group their group identity.
xa_trmp_fmt_gen_idents(Names, Funs, Gctx, Objid, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(Names),
            Low = string:lowercase(Nm),
            Hit = case (string_find(Low, "__xat_", 0) >= 0) of
                true -> xa_sb_get(Nm, Funs);
                false -> nil
            end,
            xa_trmp_fmt_gen_idents(
                al_cdr(Names),
                Funs,
                Gctx,
                Objid,
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> Acc;
                    false ->
                        al_cons(xa_cat5(
                    "CAP_EXPORT ",
                    xa_xao_esc(("__xat_gid:" ++ Low)),
                    " ",
                    al_str(xa_trxu_gid(Nm, Hit, Gctx, Objid)),
                    "\n"
                ), Acc)
                end
            )
    end.

%% Identity of one generated function: its arity, parameters and body, then its declared parameter and return
%% types (the instance signature, which drives its runtime guards), with the unit's own prefix removed.
xa_trmp_gid_of(Nm, Hit, Sigs, Objid) ->
    Sh = case (Sigs =:= nil orelse Sigs =:= []) of
        true -> nil;
        false -> xa_sb_get(Nm, Sigs)
    end,
    Txt = (format_sexp(xa_trmp_fn_body_rec(Hit)) ++ (" |sig " ++ case (Sh =:= nil orelse Sh =:= []) of
    true -> "-";
    false -> format_sexp(al_cdr(Sh))
end)),
    (1 bor xa_trmp_gen_ident(xa_trmp_unprefix(Txt, Objid, 0, ""))).

%% True for the head of a trait-system interface record a sibling interface may carry (Wave-T11 and Wave-T15).
xa_trmp_trait_meta_head_p(Mh) ->
    xa_str_in(
        Mh,
        "__xa_trait_meta",
        "__xa_impl_meta",
        "__xa_trait_meta2",
        "__xa_impl_meta2",
        "__xa_xif_feat"
    ).

%% XAO1 CAP_EXPORT lines of a unit's public functions followed by its generated-body identities.
xa_trmp_fmt_cap_gid(Pubs, Mod, Objid, Acc) ->
    xa_trmp_fmt_gen_idents(
        xa_cmod_xcmfunord(Mod),
        xa_cmod_xcmfuns(Mod),
        xa_trxu_gid_ctx(xa_cmod_xcmfunord(Mod), xa_cmod_xcmfuns(Mod), xa_trmp_gid_sigs(Mod), Objid),
        Objid,
        xa_xao_fmt_cap_exports(Pubs, Mod, Acc)
    ).

%% Function signature table of a unit (`xa-cmod-typtbl`), whose parameter and return types join each identity.
xa_trmp_gid_sigs(Mod) ->
    Tt = xa_cmod_typtbl(Mod),
    case (is_list(Tt) andalso Tt =/= []) of
        true -> al_car(Tt);
        false -> nil
    end.

%% XAO7 CAP_EXPORT map of a unit: its public functions' capability masks plus its generated-body identities.
xa_trmp_cexp_gid(Pubs, Mod, Objid) ->
    xa_trmp_gen_ident_put(
        xa_cmod_xcmfunord(Mod),
        xa_cmod_xcmfuns(Mod),
        xa_trxu_gid_ctx(xa_cmod_xcmfunord(Mod), xa_cmod_xcmfuns(Mod), xa_trmp_gid_sigs(Mod), Objid),
        Objid,
        xa_xao6_collect_cexp(Pubs, Mod, #{})
    ).

%% Puts the generated-body identity of every compiler-generated (`__xat_`) function of a unit into an XAO7
%% CAP_EXPORT map under `__xat_gid:<fn>` (the binary-object twin of `xa-trmp-fmt-gen-idents`).
xa_trmp_gen_ident_put(Names, Funs, Gctx, Objid, Mp) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Mp;
        false ->
            Nm = al_car(Names),
            Low = string:lowercase(Nm),
            Hit = case (string_find(Low, "__xat_", 0) >= 0) of
                true -> xa_sb_get(Nm, Funs);
                false -> nil
            end,
            xa_trmp_gen_ident_put(
                al_cdr(Names),
                Funs,
                Gctx,
                Objid,
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> Mp;
                    false -> al_put(Mp, ("__xat_gid:" ++ Low), xa_trxu_gid(Nm, Hit, Gctx, Objid))
                end
            )
    end.

%% The part of a compiled function record that describes the function itself: its arity, parameters and body,
%% without the unit-local function index that leads the record.
xa_trmp_fn_body_rec(Hit) ->
    R = al_cdr(Hit),
    case (is_list(R) andalso R =/= []) of
        true -> al_cdr(R);
        false -> R
    end.

%% The definition text with every occurrence of the unit's own object id (the prefix of its unit-local symbols)
%% removed, so the identity of one generated body is the same in every unit that generates it.
xa_trmp_unprefix(S, Pfx, I, Acc) ->
    J = case (al_len(Pfx) =:= 0) of
        true -> -1;
        false -> string_find(S, Pfx, I)
    end,
    case (J < 0) of
        true -> (Acc ++ al_sub(S, I, al_len(S)));
        false -> xa_trmp_unprefix(S, Pfx, (J + al_len(Pfx)), (Acc ++ al_sub(S, I, J)))
    end.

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

