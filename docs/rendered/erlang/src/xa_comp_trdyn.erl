% [Alien pure view (erlang) | 177 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_trdyn_reserved_name_p/1, xa_trdyn_head_p/2, xa_trdyn_name_p/1, xa_trdyn_ty_name/1, xa_trdyn_unref/1, xa_trdyn_name_trait/1, xa_trdyn_spec_parse/1, xa_trdyn_spec_parse_x/2, xa_trdyn_chk_no_borrow/1, xa_trdyn_exp_binds/3, xa_trdyn_spec_args/4, xa_trdyn_has_dyn_p/1, xa_trdyn_spec_sets/4, xa_trdyn_binds_key/1, xa_trdyn_sort_binds/2, xa_trdyn_ins_bind/3, xa_trdyn_nom_name/2, xa_trdyn_plain_trait_p/1, xa_trdyn_nom_type/2, xa_trdyn_render_all/2, xa_trdyn_slot_order/2, xa_trdyn_order_loop/5, xa_trdyn_push_ms/3, xa_trdyn_unsafe/2, xa_trdyn_mentions_p/2, xa_trdyn_has_nom_p/1, xa_trdyn_chk_safe/4, xa_trdyn_chk_supers/5, xa_trdyn_safe_try/4, xa_trdyn_methods_ok_p/5, xa_trdyn_chk_methods/6, xa_trdyn_method_why/5, xa_trdyn_bind_ty/3, xa_trdyn_bind_ty1/3, xa_trdyn_bind_tys/4, xa_trdyn_bind_of/2, xa_trdyn_unbound_assoc/3, xa_trdyn_proj_in/4, xa_trdyn_assoc_declared_p/2, xa_trdyn_tag_mode/3, xa_trdyn_push_mode/3, xa_trdyn_col_params/2, xa_trdyn_col_bnds/2, xa_trdyn_col_some/2, xa_trdyn_col_sig_tail/2, xa_trdyn_col_sfields1/2, xa_trdyn_col_sfields/2, xa_trdyn_col_dvars/2, xa_trdyn_col_case_cls/2, xa_trdyn_col_mcls/3, xa_trdyn_col_rec_items/2, xa_trdyn_col_impl/2, xa_trdyn_col_expr_step/4, xa_trdyn_collect_m/3, xa_trdyn_collect/3, xa_trdyn_collect_ty/3, xa_trdyn_dyn_ty_p/2, xa_trdyn_pack_form_p/1, xa_trdyn_qq_form_p/1, xa_trdyn_qq_holes/2, xa_trdyn_push_elems/2, xa_trdyn_chk_forge/1, xa_trdyn_gen_name_p/1, xa_trdyn_needs_p/2, xa_trdyn_forms_use_p/1, xa_trdyn_spec_type/2, xa_trdyn_metas/4, xa_trdyn_struct_meta/4, xa_trdyn_fn_kinds/2, xa_trdyn_field_types/5, xa_trdyn_method_fty/5, xa_trdyn_rw_ty/2, xa_trdyn_rw_ty_elems/3, xa_trdyn_rw_ty1/2, xa_trdyn_rw_params/3, xa_trdyn_rw_bnds/3, xa_trdyn_rw_some/2, xa_trdyn_rw_sig_tail/2, xa_trdyn_rw_sfields1/2, xa_trdyn_rw_sfields/3, xa_trdyn_rw_dvars/3, xa_trdyn_rw_case_cls/3, xa_trdyn_rw_pat/2, xa_trdyn_rw_pat1/2, xa_trdyn_rw_pat_elems/3, xa_trdyn_rw_rec_items/3, xa_trdyn_rw_mcls/4, xa_trdyn_rw_impl/3, xa_trdyn_rw/2, xa_trdyn_rw_elems/3, xa_trdyn_rw1/2, xa_trdyn_rw_qq/3, xa_trdyn_rw_qq_elems/4, xa_trdyn_rw_qq1/3, xa_trdyn_pass_a/2, xa_trdyn_trait_names/3, xa_trdyn_trec_specs/3, xa_trdyn_trec_types/1, xa_trdyn_mrec_types/2, xa_trdyn_ptypes/2, xa_trdyn_rw_trec/2, xa_trdyn_rw_mrecs/3, xa_trdyn_rw_ps/3, xa_trdyn_rw_trecs/3, xa_trdyn_ab_specs/3, xa_trdyn_ab_bind_specs/3, xa_trdyn_rw_ab_binds/3, xa_trdyn_rw_pp_recs/3, xa_trdyn_rw_ab_all/3, xa_trdyn_rw_ab_loop/5, xa_trdyn_nom_info/2, xa_trdyn_note_noms/2, xa_trdyn_ty_sets/1, xa_trdyn_show/2, xa_trdyn_show_binds/2, xa_trdyn_show_sets/2, xa_trdyn_bad_recv_p/2, xa_trdyn_chk_pack_effs/7, xa_trdyn_chk_pack_binds/7, xa_trdyn_proj_bind/3, xa_trdyn_thunk_name/4, xa_trdyn_thunk_ps/3, xa_trdyn_thunk/7, xa_trdyn_thunks/8, xa_trdyn_thunk_forms/1, xa_trdyn_rw_pack/5, xa_trdyn_erasable_p/5, xa_trdyn_free_impls_p/3, xa_trdyn_cps_free_p/1, xa_trdyn_mark/1, xa_trdyn_marks/2, xa_trdyn_mark_p/1, xa_trdyn_unmark/1, xa_trdyn_some_mark_p/1, xa_trdyn_unmarks/2, xa_trdyn_disp_ty/4, xa_trdyn_marked_vars/3, xa_trdyn_unmark_env/2, xa_trdyn_rw_pack_c/9, xa_trdyn_slot_of/3, xa_trdyn_recv_p/1, xa_trdyn_nominal/2, xa_trdyn_rw_call/5, xa_trdyn_null_wrap/6, xa_trdyn_mspec/1, xa_trdyn_mkind/1, xa_trdyn_rw_marker/3, xa_trdyn_raw/2, xa_trdyn_eval_marker/5, xa_trdyn_eval_pack/6, xa_trdyn_eval_null/6, xa_trdyn_null_ok_p/5, xa_trdyn_null_xctor_p/3, xa_trdyn_null_ctor_p/3, xa_trdyn_chk_recv/5, xa_trdyn_cty_name/1, xa_trdyn_cty_find/2, xa_trdyn_opaque_chk/3, xa_trdyn_bi_opaque/4, xa_trdyn_opaque_args/6, xa_trdyn_opaque_keys/4, xa_trdyn_eq_chk/3, xa_trdyn_thunk_fn_p/1, xa_trdyn_drop_thunks/2, xa_trdyn_keep_thunks/2, xa_trdyn_dynm_callee_p/1, xa_trdyn_stub_fix/3, xa_trdyn_reg_structs/3, xa_trdyn_post_alias/2, xa_trdyn_declared/2, xa_trdyn_canon/1, xa_trdyn_canon_elems/2, xa_trdyn_canon1/1, xa_trdyn_canon_args/2, xa_trdyn_pat_untestable/1, xa_trdyn_mty_opaque_p/2, xa_trdyn_mty_trait/1]).

%% Tests whether a lowercase name is one of the two Wave-T18 dyn names a definition, macro or type may not take.
xa_trdyn_reserved_name_p(Nm) ->
    xa_str_in(Nm, "dyn", "pack-dyn").

%% Tests whether a datum is a list headed by the symbol named `nm` (case-insensitive).
xa_trdyn_head_p(X, Nm) ->
    ((is_list(X) andalso X =/= []) andalso
        is_atom(al_car(X)) andalso
        (not al_null(al_car(X))) andalso
        (string:lowercase(al_str(al_car(X))) =:= Nm)).

%% Tests whether a lowercase struct or type name is a dyn nominal (`" dyn:..."`).
xa_trdyn_name_p(Nm) ->
    (is_list(Nm) andalso (al_len(Nm) > 5) andalso (al_sub(Nm, 0, 5) =:= " dyn:")).

%% Name of the dyn nominal a raw type denotes (`| dyn:t|`, `(| dyn:t| E ...)` or the `(struct | dyn:t|)` reference
%% alias expansion writes for `(type A (dyn T))`), or nil.
xa_trdyn_ty_name(Ty) ->
    U = xa_trdyn_unref(Ty),
    H = case is_atom(U) of
        true -> U;
        false -> case ((is_list(U) andalso U =/= []) andalso is_atom(al_car(U))) of
            true -> al_car(U);
            false -> nil
        end
    end,
    case (al_truthy(H) andalso al_truthy(xa_trdyn_name_p(string:lowercase(al_str(H))))) of
        true -> string:lowercase(al_str(H));
        false -> nil
    end.

%% Strips the `(struct X)` reference alias expansion wraps around a dyn nominal `X`, so an alias of a dyn type
%% dispatches, packs and stays opaque exactly as the spelled `(dyn T)`; any other type is returned unchanged.
xa_trdyn_unref(Ty) ->
    case (al_truthy(xa_tr_struct_ref_p(Ty)) andalso
        al_truthy(xa_trdyn_name_p(string:lowercase(al_str(al_nth(1, Ty)))))) of
        true -> al_nth(1, Ty);
        false -> Ty
    end.

%% Trait of a dyn nominal name (`xa-trdyn-nom-name` inverted): after `" dyn:"`, a `|<len>:` prefix gives the trait's
%% byte length; otherwise the trait runs up to an optional `|(...)` binding suffix (a plain trait name holds no `|(`,
%% and a binding list always starts with `(`).
xa_trdyn_name_trait(Nm) ->
    case ((al_len(Nm) > 6) andalso (al_at(Nm, 5) =:= 124)) of
        true ->
            C = string_find(Nm, ":", 6),
            N = case (C > 6) of
                true -> xa_tr_k_num(Nm, 6, C, 0);
                false -> -1
            end,
            E = (C + (1 + N)),
            case ((N < 0) orelse (E > al_len(Nm))) of
                true -> al_sub(Nm, 5, al_len(Nm));
                false -> al_sub(Nm, (C + 1), E)
            end;
        false ->
            Bar = string_find(Nm, "|(", 5),
            case (Bar < 0) of
                true -> al_sub(Nm, 5, al_len(Nm));
                false -> al_sub(Nm, 5, Bar)
            end
    end.

%% Parses a dyn spec `T` or `(T E ... (= (A) Ty) ...)` into `(tlow effect-args bindings)`.
xa_trdyn_spec_parse(Spec) ->
    case (is_atom(Spec) andalso (not (Spec =:= nil orelse Spec =:= []))) of
        true -> [string:lowercase(al_str(Spec)), nil, nil];
        false -> case ((is_list(Spec) andalso Spec =/= []) andalso
            al_truthy(xa_proper_list_p(Spec)) andalso
            is_atom(al_car(Spec)) andalso
            (not al_null(al_car(Spec)))) of
            true -> xa_trdyn_spec_args(al_cdr(Spec), string:lowercase(al_str(al_car(Spec))), nil, nil);
            false -> error(("Type error: malformed dyn type " ++ format_sexp(Spec)))
        end
    end.

%% `xa-trdyn-spec-parse` with every binding's type expanded through the unit's type aliases, so a binding names
%% one nominal however the alias is spelled.
xa_trdyn_spec_parse_x(Spec, Ctx) ->
    P = xa_trdyn_spec_parse(Spec),
    _B = xa_trdyn_chk_no_borrow([al_nth(2, P)]),
    [al_nth(0, P), al_nth(1, P), xa_trdyn_exp_binds(al_nth(2, P), Ctx, nil)].

%% Fails on a read-only borrow type anywhere inside a dyn spec's bindings (Wave-T18C allows `&` only at the top
%% level of a `def` parameter; a binding would otherwise erase it into the nominal's name).
xa_trdyn_chk_no_borrow(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false -> case al_truthy(xa_bor_type_p(al_car(Stk))) of
            true -> error(xa_bor_pos_msg());
            false -> case al_pairp(al_car(Stk)) of
                true -> xa_trdyn_chk_no_borrow(xa_trdyn_push_elems(al_car(Stk), al_cdr(Stk)));
                false -> xa_trdyn_chk_no_borrow(al_cdr(Stk))
            end
        end
    end.

%% Alias-expanded `(name . type)` bindings.
xa_trdyn_exp_binds(Bs, Ctx, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_trdyn_exp_binds(
                al_cdr(Bs),
                Ctx,
                al_cons(al_cons(al_car(al_car(Bs)), xa_tr_exp_ty(al_cdr(al_car(Bs)), nil, Ctx)), Acc)
            )
    end.

%% Argument walk of `xa-trdyn-spec-parse`: `(= (A) Ty)` entries are bindings, everything else an effect argument.
xa_trdyn_spec_args(Xs, Tlow, Effs, Binds) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [Tlow, lists:reverse(Effs), lists:reverse(Binds)];
        false -> case al_truthy(xa_trmp_eq_con_p(al_car(Xs))) of
            true -> C = al_car(Xs),
            case (al_truthy(xa_proper_list_p(C)) andalso
                (xa_list_len(C) =:= 3) andalso
                al_pairp(al_nth(1, C)) andalso
                al_null(al_cdr(al_nth(1, C))) andalso
                is_atom(al_car(al_nth(1, C))) andalso
                (not al_null(al_car(al_nth(1, C))))) of
                true ->
                    Anm = string:lowercase(al_str(al_car(al_nth(1, C)))),
                    case al_truthy(xa_trdyn_bind_of(xa_tr_base_name(Anm), Binds)) of
                        true -> error(("Type error: duplicate associated type binding " ++ (Anm ++ (" in (dyn " ++ (Tlow ++ ")")))));
                        false -> xa_trdyn_spec_args(al_cdr(Xs), Tlow, Effs, al_cons(al_cons(Anm, al_nth(2, C)), Binds))
                    end;
                false -> error(("Type error: malformed associated type binding " ++ (format_sexp(C) ++ " in a dyn type")))
            end;
            false -> case al_truthy(xa_tref_effarg_p(al_car(Xs))) of
                true -> xa_trdyn_spec_args(al_cdr(Xs), Tlow, al_cons(al_car(Xs), Effs), Binds);
                false -> error(("Type error: invalid argument " ++ (format_sexp(al_car(Xs)) ++ (" of (dyn " ++ (Tlow ++ ")")))))
            end
        end
    end.

%% Tests whether a raw effect argument names `!dyn`.
xa_trdyn_has_dyn_p(X) ->
    xa_str_in_list_p("!dyn", xa_tref_norm(X, nil)).

%% Normal-form effect sets of a spec's effect arguments, padded with pure sets to the trait's arity.
xa_trdyn_spec_sets(Effs, N, Tdisp, Acc) ->
    case (Effs =:= nil orelse Effs =:= []) of
        true -> xa_tref_pad(lists:reverse(Acc), N, nil);
        false -> case al_truthy(xa_trdyn_has_dyn_p(al_car(Effs))) of
            true -> error(("Type error: !dyn is not an effect argument of (dyn " ++ (Tdisp ++ ")")));
            false -> xa_trdyn_spec_sets(al_cdr(Effs), N, Tdisp, al_cons(xa_tref_norm(al_car(Effs), nil), Acc))
        end
    end.

%% Canonical text of a binding list, sorted by associated type name (the struct-name suffix).
xa_trdyn_binds_key(Binds) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> "";
        false -> ("|" ++ string:lowercase(format_sexp(xa_trdyn_sort_binds(Binds, nil))))
    end.

%% Sorts `(name . type)` bindings by name.
xa_trdyn_sort_binds(Bs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Acc;
        false -> xa_trdyn_sort_binds(al_cdr(Bs), xa_trdyn_ins_bind(al_car(Bs), Acc, nil))
    end.

%% Inserts one binding into a name-sorted list.
xa_trdyn_ins_bind(B, Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_tr_rev_onto(Acc, [B]);
        false -> case al_truthy(xa_tref_str_lt(al_car(B), al_car(al_car(Xs)))) of
            true -> xa_tr_rev_onto(Acc, al_cons(B, Xs));
            false -> xa_trdyn_ins_bind(B, al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Nominal struct name of a parsed spec, injective in (trait, bindings): `" dyn:<trait><bindings-key>"` for a plain
%% trait name, else `" dyn:|<len>:<trait><bindings-key>"`. A trait name may hold any bytes, so without the length
%% prefix trait `|tt\|(("a" . i64))|` spelled the nominal of `(dyn (TT (= (A) i64)))` and one dyn type packed or
%% dispatched as the other. The two forms never overlap: only the prefixed one has a `|` right after `" dyn:"`.
xa_trdyn_nom_name(Tlow, Binds) ->
    case al_truthy(xa_trdyn_plain_trait_p(Tlow)) of
        true -> (" dyn:" ++ (Tlow ++ xa_trdyn_binds_key(Binds)));
        false -> (" dyn:|" ++ (xa_tr_klen(Tlow) ++ xa_trdyn_binds_key(Binds)))
    end.

%% Tests whether a trait name keeps the readable nominal spelling `xa-trdyn-name-trait` splits back at the first
%% `|(`: non-empty, not `|`-led and holding no `|(` (`a|b` qualifies, `a|(b` does not).
xa_trdyn_plain_trait_p(Tlow) ->
    ((al_len(Tlow) > 0) andalso
        (not (al_at(Tlow, 0) =:= 124)) andalso
        (string_find(Tlow, "|(", 0) < 0)).

%% The nominal type of a struct name at effect arguments (rendered sets, or bare variable symbols).
xa_trdyn_nom_type(Nm, Args) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_sym(Nm);
        false -> al_cons(al_sym(Nm), Args)
    end.

%% Rendered clauses of a list of normal-form sets.
xa_trdyn_render_all(Sets, Acc) ->
    case (Sets =:= nil orelse Sets =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_trdyn_render_all(al_cdr(Sets), al_cons(xa_tref_render(al_car(Sets)), Acc))
    end.

%% Methods of a trait and its supertraits in depth-first pre-order with first-visit de-duplication, as
%% `((tlow . method-record) ...)`: the canonical vtable slot order every unit agrees on.
xa_trdyn_slot_order(Tlow, Ctx) ->
    xa_trdyn_order_loop([Tlow], Ctx, nil, nil, 0).

%% Explicit-stack walk of `xa-trdyn-slot-order` (supertraits pushed in reverse so the first is visited next).
xa_trdyn_order_loop(Stk, Ctx, Seen, Acc, N) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (N > xa_tr_super_cap())) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_sb_has_p(al_car(Stk), Seen)) of
            true -> xa_trdyn_order_loop(al_cdr(Stk), Ctx, Seen, Acc, (N + 1));
            false -> Trec = xa_trmp_trec(al_car(Stk), Ctx),
            xa_trdyn_order_loop(
                xa_append_fast(lists:reverse(xa_trmp_smap_names(xa_trmp_trec_smaps(Trec), nil)), al_cdr(Stk)),
                Ctx,
                xa_avl_put(al_car(Stk), true, Seen),
                xa_trdyn_push_ms(
                    al_car(Stk),
                    case (Trec =:= nil orelse Trec =:= []) of
                        true -> nil;
                        false -> al_nth(2, Trec)
                    end,
                    Acc
                ),
                (N + 1)
            )
        end
    end.

%% Pushes `(tlow . rec)` for each method record onto a reversed list.
xa_trdyn_push_ms(Tlow, Recs, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> Acc;
        false -> xa_trdyn_push_ms(Tlow, al_cdr(Recs), al_cons(al_cons(Tlow, al_car(Recs)), Acc))
    end.

%% Fails with the object-safety diagnostic of Section 4.2.
xa_trdyn_unsafe(Tdisp, Why) ->
    error(("Trait error: trait " ++ (Tdisp ++ (" is not object safe: " ++ Why)))).

%% Tests whether a type mentions the symbol named `tp` at any depth.
xa_trdyn_mentions_p(Stk, Tp) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_pairp(al_car(Stk)) of
            true -> xa_trdyn_mentions_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Tp);
            false -> case (is_atom(al_car(Stk)) andalso
                (not al_null(al_car(Stk))) andalso
                (string:lowercase(al_str(al_car(Stk))) =:= Tp)) of
                true -> true;
                false -> xa_trdyn_mentions_p(al_cdr(Stk), Tp)
            end
        end
    end.

%% Tests whether a type mentions a dyn nominal (`| dyn:t|`) at any depth.
xa_trdyn_has_nom_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_pairp(al_car(Stk)) of
            true -> xa_trdyn_has_nom_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))]);
            false -> case (is_atom(al_car(Stk)) andalso
                (not al_null(al_car(Stk))) andalso
                al_truthy(xa_trdyn_name_p(string:lowercase(al_str(al_car(Stk)))))) of
                true -> true;
                false -> xa_trdyn_has_nom_p(al_cdr(Stk))
            end
        end
    end.

%% Rules O1 to O4 for one trait (supertraits included): one type parameter, every method dispatching on Self in
%% its first parameter, Self nowhere else once bound associated types are substituted, object-safe supertraits.
xa_trdyn_chk_safe(Tlow, Binds, Ctx, D) ->
    Trec = xa_trmp_trec(Tlow, Ctx),
    Tdisp = xa_tr_trait_disp(Tlow, Ctx),
    _K = case (Trec =:= nil orelse Trec =:= []) of
        true -> error(("Type error: unknown trait " ++ (Tlow ++ " in a dyn type")));
        false -> true
    end,
    Tps = xa_trmp_trec_tps(Trec),
    _O1 = case (xa_list_len(Tps) =:= 1) of
        true -> true;
        false ->
            xa_trdyn_unsafe(
                Tdisp,
                ("it has " ++ (al_str(xa_list_len(Tps)) ++ " type parameters (dyn needs exactly one)"))
            )
    end,
    _Ms = xa_trdyn_chk_methods(al_nth(2, Trec), al_car(Tps), Binds, Tlow, Tdisp, Ctx),
    xa_trdyn_chk_supers(al_cdr(xa_trmp_super_names_close([Tlow], Ctx)), Tdisp, Binds, Ctx, D).

%% O4: every supertrait, transitively, is object safe (and takes no effect parameters of its own this wave).
xa_trdyn_chk_supers(Ss, Tdisp, Binds, Ctx, D) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case ((D > xa_tr_super_cap()) orelse al_pairp(xa_tref_trec_eps(xa_trmp_trec(al_car(Ss), Ctx)))) of
            true -> xa_trdyn_unsafe(
                Tdisp,
                ("supertrait " ++ (xa_tr_trait_disp(al_car(Ss), Ctx) ++ " is not object safe"))
            );
            false -> Ok = xa_trdyn_safe_try(al_car(Ss), Binds, Ctx, (D + 1)),
            case al_truthy(Ok) of
                true -> xa_trdyn_chk_supers(al_cdr(Ss), Tdisp, Binds, Ctx, D);
                false ->
                    xa_trdyn_unsafe(
                        Tdisp,
                        ("supertrait " ++ (xa_tr_trait_disp(al_car(Ss), Ctx) ++ " is not object safe"))
                    )
            end
        end
    end.

%% Object safety of a supertrait as a boolean: one type parameter and every method passing O2 and O3.
xa_trdyn_safe_try(Tlow, Binds, Ctx, D) ->
    Trec = xa_trmp_trec(Tlow, Ctx),
    Tps = xa_trmp_trec_tps(Trec),
    case al_truthy(Trec) of
        true ->
            case (xa_list_len(Tps) =:= 1) of
                true ->
                    xa_trdyn_methods_ok_p(al_nth(2, Trec), al_car(Tps), Binds, Tlow, Ctx);
                false -> nil
            end;
        false -> nil
    end.

%% Boolean form of the O2 / O3 method checks.
xa_trdyn_methods_ok_p(Recs, Tp, Binds, Tlow, Ctx) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> true;
        false -> case al_null(xa_trdyn_method_why(al_car(Recs), Tp, Binds, Tlow, Ctx)) of
            true -> xa_trdyn_methods_ok_p(al_cdr(Recs), Tp, Binds, Tlow, Ctx);
            false -> nil
        end
    end.

%% O2 / O3 with the Section 4.2 reason for each method of a trait.
xa_trdyn_chk_methods(Recs, Tp, Binds, Tlow, Tdisp, Ctx) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> true;
        false ->
            Why = xa_trdyn_method_why(al_car(Recs), Tp, Binds, Tlow, Ctx),
            case (Why =:= nil orelse Why =:= []) of
                true -> xa_trdyn_chk_methods(al_cdr(Recs), Tp, Binds, Tlow, Tdisp, Ctx);
                false -> xa_trdyn_unsafe(Tdisp, Why)
            end
    end.

%% Reason one method breaks O2 or O3, or nil.
xa_trdyn_method_why(R, Tp, Binds, Tlow, Ctx) ->
    Ps = al_nth(2, R),
    P0 = case (is_list(Ps) andalso Ps =/= []) of
        true -> al_cdr(al_car(Ps));
        false -> nil
    end,
    case al_null(((is_list(Ps) andalso Ps =/= []) andalso
        is_atom(P0) andalso
        (not (P0 =:= nil orelse P0 =:= [])) andalso
        (string:lowercase(al_str(P0)) =:= Tp))) of
        true -> ("method " ++ (al_nth(1, R) ++ " does not take Self as its first parameter"));
        false -> case al_truthy(xa_trdyn_mentions_p(
            [
                xa_trdyn_bind_tys(xa_tref_ptys(al_cdr(Ps), nil), Binds, Tp, nil),
                xa_trdyn_bind_ty(al_nth(3, R), Binds, Tp)
            ],
            Tp
        )) of
            true -> ("method " ++ (al_nth(1, R) ++ " mentions Self outside its receiver"));
            false -> nil
        end
    end.

%% Substitutes bound associated type projections `(A self)` in one type (unbound ones are left for the check).
xa_trdyn_bind_ty(Ty, Binds, Tp) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> Ty;
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
            is_atom(al_car(Ty)) andalso
            (not al_null(al_car(Ty))) andalso
            al_pairp(al_cdr(Ty)) andalso
            al_null(al_cdr(al_cdr(Ty))) andalso
            is_atom(al_nth(1, Ty)) andalso
            (string:lowercase(al_str(al_nth(1, Ty))) =:= Tp) andalso
            al_truthy(xa_trdyn_bind_of(xa_tr_base_name(string:lowercase(al_str(al_car(Ty)))), Binds))) of
            true -> al_cdr(xa_trdyn_bind_of(xa_tr_base_name(string:lowercase(al_str(al_car(Ty)))), Binds));
            false -> case (is_list(Ty) andalso Ty =/= []) of
                true -> al_cons(xa_trdyn_bind_ty1(al_car(Ty), Binds, Tp), xa_trdyn_bind_ty1(al_cdr(Ty), Binds, Tp));
                false -> Ty
            end
        end
    end.

%% Indirection keeping `xa-trdyn-bind-ty` free of non-tail direct self-recursion.
xa_trdyn_bind_ty1(Ty, Binds, Tp) ->
    xa_trdyn_bind_ty(Ty, Binds, Tp).

%% Substitutes bindings in each type of a list.
xa_trdyn_bind_tys(Tys, Binds, Tp, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_trdyn_bind_tys(al_cdr(Tys), Binds, Tp, al_cons(xa_trdyn_bind_ty(al_car(Tys), Binds, Tp), Acc))
    end.

%% The binding of one associated type name, or nil.
xa_trdyn_bind_of(Nm, Binds) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> nil;
        false -> case (xa_tr_base_name(al_car(al_car(Binds))) =:= Nm) of
            true -> al_car(Binds);
            false -> xa_trdyn_bind_of(Nm, al_cdr(Binds))
        end
    end.

%% First associated type projection over Self that a slot-order method uses and the spec leaves unbound, as
%% `(assoc . method)`, or nil.
xa_trdyn_unbound_assoc(Order, Binds, Ctx) ->
    case (Order =:= nil orelse Order =:= []) of
        true -> nil;
        false -> Tlow = al_car(al_car(Order)),
        R = al_cdr(al_car(Order)),
        Tp = al_car(xa_trmp_trec_tps(xa_trmp_trec(Tlow, Ctx))),
        Hit = xa_trdyn_proj_in(
            [xa_tref_ptys(al_nth(2, R), nil), al_nth(3, R)],
            Tp,
            xa_trmp_trec_assocs(xa_trmp_trec(Tlow, Ctx)),
            Binds
        ),
        case al_truthy(Hit) of
            true -> al_cons(Hit, al_nth(1, R));
            false -> xa_trdyn_unbound_assoc(al_cdr(Order), Binds, Ctx)
        end
    end.

%% First projection `(A self)` in a type list naming a declared associated type with no binding, or nil.
xa_trdyn_proj_in(Stk, Tp, Assocs, Binds) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_null(al_pairp(al_car(Stk))) of
            true -> xa_trdyn_proj_in(al_cdr(Stk), Tp, Assocs, Binds);
            false -> case al_truthy(begin
                Ty = al_car(Stk),
                case is_atom(al_car(Ty)) of
                    true ->
                        case (not al_null(al_car(Ty))) of
                            true ->
                                case al_pairp(al_cdr(Ty)) of
                                    true ->
                                        case al_null(al_cdr(al_cdr(Ty))) of
                                            true ->
                                                case is_atom(al_nth(1, Ty)) of
                                                    true ->
                                                        case (string:lowercase(al_str(al_nth(1, Ty))) =:= Tp) of
                                                            true ->
                                                                case al_truthy(xa_trdyn_assoc_declared_p(xa_tr_base_name(string:lowercase(al_str(al_car(Ty)))), Assocs)) of
                                                                    true ->
                                                                        al_null(xa_trdyn_bind_of(xa_tr_base_name(string:lowercase(al_str(al_car(Ty)))), Binds));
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
            end) of
                true -> al_str(al_car(al_car(Stk)));
                false -> xa_trdyn_proj_in(xa_trdyn_push_elems(al_car(Stk), al_cdr(Stk)), Tp, Assocs, Binds)
            end
        end
    end.

%% Tests whether an associated type name is declared by a trait record's assoc list.
xa_trdyn_assoc_declared_p(Nm, Assocs) ->
    case (Assocs =:= nil orelse Assocs =:= []) of
        true -> nil;
        false -> case (xa_tr_base_name(al_car(al_car(Assocs))) =:= Nm) of
            true -> true;
            false -> xa_trdyn_assoc_declared_p(Nm, al_cdr(Assocs))
        end
    end.

%% Tags every element of `xs` with walk mode `mode` onto stack `acc` (preserving order via reverse).
xa_trdyn_tag_mode(Xs, Mode, Acc) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_trdyn_tag_mode(al_cdr(Xs), Mode, al_cons(al_cons(al_car(Xs), Mode), Acc));
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> lists:reverse(Acc);
            false -> lists:reverse(al_cons(al_cons(Xs, Mode), Acc))
        end
    end.

%% Prepends `(el . mode)` for every element of proper list `xs` (or car/cdr for dotted pair) onto `rem`.
xa_trdyn_push_mode(Xs, Mode, Rem) ->
    case al_truthy(xa_proper_list_p(Xs)) of
        true -> xa_append_fast(xa_trdyn_tag_mode(Xs, Mode, nil), Rem);
        false -> [al_cons(al_car(Xs), Mode) | al_cons(al_cons(al_cdr(Xs), Mode), Rem)]
    end.

%% Pushes typed parameter entries `((x T [pred...]) x ...)` onto the collect worklist (`T` as `'ty`, preds as `'expr`).
xa_trdyn_col_params(Ps, Rem) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Rem;
        false ->
            P = al_car(Ps),
            R1 = case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                true -> al_cons(al_cons(al_nth(1, P), ty), xa_trdyn_push_mode(al_cdr(al_cdr(P)), expr, Rem));
                false -> Rem
            end,
            xa_trdyn_col_params(al_cdr(Ps), R1)
    end.

%% Pushes `let`/`let*`/`par-let` bindings onto the collect worklist (plain `(v rhs)` walks only `rhs` as `'expr`,
%% typed `((v T [pred...]) rhs)` walks `T` as `'ty` and preds/`rhs` as `'expr`).
xa_trdyn_col_bnds(Bs, Rem) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Rem;
        false ->
            B = al_car(Bs),
            R1 = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)) andalso al_null(al_cdr(al_cdr(B)))) of
                true -> R0 = al_cons(al_cons(al_nth(1, B), expr), Rem),
                case (al_pairp(al_car(B)) andalso al_pairp(al_cdr(al_car(B)))) of
                    true -> al_cons(al_cons(al_nth(1, al_car(B)), ty), xa_trdyn_push_mode(al_cdr(al_cdr(al_car(B))), expr, R0));
                    false -> R0
                end;
                false -> al_cons(al_cons(B, expr), Rem)
            end,
            xa_trdyn_col_bnds(al_cdr(Bs), R1)
    end.

%% Pushes `if-some`/`when-some` binding spec (single `(v e)` / `((v T) e)` or list of bindings) onto `rem`.
xa_trdyn_col_some(Spec, Rem) ->
    case (not (is_list(Spec) andalso Spec =/= [])) of
        true -> Rem;
        false -> case is_atom(al_car(Spec)) of
            true -> xa_trdyn_col_bnds([Spec], Rem);
            false -> case (al_pairp(al_car(Spec)) andalso
                al_pairp(al_cdr(Spec)) andalso
                al_null(al_cdr(al_cdr(Spec))) andalso
                is_atom(al_car(al_car(Spec))) andalso
                al_pairp(al_cdr(al_car(Spec))) andalso
                al_null(al_cdr(al_cdr(al_car(Spec)))) andalso
                (not (al_pairp(al_nth(1, Spec)) andalso
                    al_pairp(al_cdr(al_nth(1, Spec))) andalso
                    al_null(al_cdr(al_cdr(al_nth(1, Spec))))))) of
                true -> xa_trdyn_col_bnds([Spec], Rem);
                false -> xa_trdyn_col_bnds(Spec, Rem)
            end
        end
    end.

%% Pushes `[-> ret] body...` tail of `def`/`lambda` onto `rem` (`ret` as `'ty`, rest as `'expr`).
xa_trdyn_col_sig_tail(Xs, Rem) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        is_atom(al_car(Xs)) andalso
        (not al_null(al_car(Xs))) andalso
        (al_str(al_car(Xs)) =:= "->") andalso
        al_pairp(al_cdr(Xs))) of
        true -> al_cons(al_cons(al_nth(1, Xs), ty), xa_trdyn_push_mode(al_cdr(al_cdr(Xs)), expr, Rem));
        false -> xa_trdyn_push_mode(Xs, expr, Rem)
    end.

%% Indirection keeping `xa-trdyn-col-sfields` free of non-tail direct self-recursion on wrapped field lists.
xa_trdyn_col_sfields1(Fs, Rem) ->
    xa_trdyn_col_sfields(Fs, Rem).

%% Pushes `struct`/`defstruct` or `data`-variant field specs onto `rem` (`T` as `'ty`, preds as `'expr`).
xa_trdyn_col_sfields(Fs, Rem) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> Rem;
        false ->
            F = al_car(Fs),
            R1 = case (not (is_list(F) andalso F =/= [])) of
                true -> Rem;
                false -> case al_pairp(al_car(F)) of
                    true -> xa_trdyn_col_sfields1(F, Rem);
                    false -> case al_pairp(al_cdr(F)) of
                        true -> al_cons(al_cons(al_nth(1, F), ty), xa_trdyn_push_mode(al_cdr(al_cdr(F)), expr, Rem));
                        false -> Rem
                    end
                end
            end,
            xa_trdyn_col_sfields(al_cdr(Fs), R1)
    end.

%% Pushes `data` variant specs `(V field...)` onto `rem`.
xa_trdyn_col_dvars(Vs, Rem) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Rem;
        false ->
            V = al_car(Vs),
            xa_trdyn_col_dvars(
                al_cdr(Vs),
                case (is_list(V) andalso V =/= []) of
                    true -> xa_trdyn_col_sfields(al_cdr(V), Rem);
                    false -> Rem
                end
            )
    end.

%% Pushes `case` clause bodies onto `rem`, skipping every clause's literal datum key head.
xa_trdyn_col_case_cls(Cls, Rem) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Rem;
        false ->
            Cl = al_car(Cls),
            xa_trdyn_col_case_cls(
                al_cdr(Cls),
                case (is_list(Cl) andalso Cl =/= []) of
                    true -> xa_trdyn_push_mode(al_cdr(Cl), expr, Rem);
                    false -> Rem
                end
            )
    end.

%% Pushes `match` (`recv-p` nil) or `recv-match` (`recv-p` t) clauses onto `rem`.
xa_trdyn_col_mcls(Cls, RecvP, Rem) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Rem;
        false ->
            Cl = al_car(Cls),
            R1 = case (is_list(Cl) andalso Cl =/= []) of
                true ->
                    Pat = al_car(Cl),
                    R0 = xa_trdyn_push_mode(al_cdr(Cl), expr, Rem),
                    case (al_truthy(RecvP) andalso al_truthy(xa_trdyn_head_p(Pat, ":after"))) of
                        true -> xa_trdyn_push_mode(al_cdr(Pat), expr, R0);
                        false -> al_cons(al_cons(Pat, pat), R0)
                    end;
                false -> Rem
            end,
            xa_trdyn_col_mcls(al_cdr(Cls), RecvP, R1)
    end.

%% Pushes `(record ...)` pattern field items onto `rem` (defaults as `'expr`, sub-patterns as `'pat`).
xa_trdyn_col_rec_items(Its, Rem) ->
    case (not (is_list(Its) andalso Its =/= [])) of
        true -> Rem;
        false ->
            It = al_car(Its),
            R1 = case (not ((is_list(It) andalso It =/= []) andalso al_truthy(xa_proper_list_p(It)))) of
                true -> Rem;
                false ->
                    N = xa_list_len(It),
                    case (N =:= 4) of
                        true -> al_cons(al_cons(al_nth(3, It), expr), Rem);
                        false -> case (N =:= 3) of
                            true -> al_cons(al_cons(al_nth(2, It), pat), Rem);
                            false -> case (N =:= 2) of
                                true -> al_cons(al_cons(al_nth(1, It), pat), Rem);
                                false -> Rem
                            end
                        end
                    end
            end,
            xa_trdyn_col_rec_items(al_cdr(Its), R1)
    end.

%% Pushes `impl` body entries onto `rem`: `(:type A T)` walks `T` as `'ty`, method definitions as `'expr`.
xa_trdyn_col_impl(Es, Rem) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> Rem;
        false ->
            E = al_car(Es),
            R1 = case (al_truthy(xa_trdyn_head_p(E, ":type")) andalso
                al_pairp(al_cdr(E)) andalso
                al_pairp(al_cdr(al_cdr(E)))) of
                true -> al_cons(al_cons(al_nth(2, E), ty), Rem);
                false -> al_cons(al_cons(E, expr), Rem)
            end,
            xa_trdyn_col_impl(al_cdr(Es), R1)
    end.

%% Dispatches one expression/form node `x` for `xa-trdyn-collect-m` in `'expr` mode.
xa_trdyn_col_expr_step(X, Rem, Acc, Ctx) ->
    case (not (is_atom(al_car(X)) andalso (not al_null(al_car(X))))) of
        true -> xa_trdyn_collect_m(xa_trdyn_push_mode(X, expr, Rem), Acc, Ctx);
        false ->
            Hn = string:lowercase(al_str(al_car(X))),
            Args = al_cdr(X),
            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                true -> xa_trdyn_collect_m(Rem, Acc, Ctx);
                false -> case al_truthy(xa_trdyn_qq_form_p(X)) of
                    true -> xa_trdyn_collect_m(xa_trdyn_push_mode(xa_trdyn_qq_holes(X, nil), expr, Rem), Acc, Ctx);
                    false -> case al_truthy(xa_trdyn_pack_form_p(X)) of
                        true -> xa_trdyn_collect_m(
                            xa_trdyn_push_mode(al_cdr(Args), expr, Rem),
                            case al_truthy(xa_trdyn_ty_name(al_car(Args))) of
                                true -> Acc;
                                false -> al_cons(al_car(Args), Acc)
                            end,
                            Ctx
                        );
                        false -> case ((Hn =:= "case") andalso (is_list(Args) andalso Args =/= [])) of
                            true -> xa_trdyn_collect_m(
                                al_cons(al_cons(al_car(Args), expr), xa_trdyn_col_case_cls(al_cdr(Args), Rem)),
                                Acc,
                                Ctx
                            );
                            false -> case (al_truthy(xa_str_in(Hn, "let", "let*", "par-let")) andalso (is_list(Args) andalso Args =/= [])) of
                                true -> xa_trdyn_collect_m(
                                    xa_trdyn_col_bnds(al_car(Args), xa_trdyn_push_mode(al_cdr(Args), expr, Rem)),
                                    Acc,
                                    Ctx
                                );
                                false -> case (al_truthy(xa_str_in(Hn, "mv-let", "bind")) andalso (is_list(Args) andalso Args =/= [])) of
                                    true -> xa_trdyn_collect_m(
                                        xa_trdyn_col_params(al_car(Args), xa_trdyn_push_mode(al_cdr(Args), expr, Rem)),
                                        Acc,
                                        Ctx
                                    );
                                    false -> case (al_truthy(xa_str_in(Hn, "if-some", "when-some")) andalso (is_list(Args) andalso Args =/= [])) of
                                        true -> xa_trdyn_collect_m(
                                            xa_trdyn_col_some(al_car(Args), xa_trdyn_push_mode(al_cdr(Args), expr, Rem)),
                                            Acc,
                                            Ctx
                                        );
                                        false -> case ((Hn =:= "match") andalso (is_list(Args) andalso Args =/= [])) of
                                            true -> xa_trdyn_collect_m(
                                                al_cons(al_cons(al_car(Args), expr), xa_trdyn_col_mcls(al_cdr(Args), nil, Rem)),
                                                Acc,
                                                Ctx
                                            );
                                            false -> case (Hn =:= "recv-match") of
                                                true -> xa_trdyn_collect_m(xa_trdyn_col_mcls(Args, true, Rem), Acc, Ctx);
                                                false -> case (al_truthy(xa_str_in(Hn, "if-match", "when-match")) andalso (is_list(Args) andalso Args =/= [])) of
                                                    true -> xa_trdyn_collect_m(
                                                        al_cons(al_cons(al_car(Args), pat), xa_trdyn_push_mode(al_cdr(Args), expr, Rem)),
                                                        Acc,
                                                        Ctx
                                                    );
                                                    false -> case ((Hn =:= "lambda") andalso (is_list(Args) andalso Args =/= [])) of
                                                        true -> xa_trdyn_collect_m(
                                                            xa_trdyn_col_params(al_car(Args), xa_trdyn_col_sig_tail(al_cdr(Args), Rem)),
                                                            Acc,
                                                            Ctx
                                                        );
                                                        false -> case (al_truthy(xa_str_in(Hn, "def", "def-", "defun", "defun-local")) andalso
                                                            (is_list(Args) andalso Args =/= []) andalso
                                                            al_pairp(al_cdr(Args))) of
                                                            true -> R1 = xa_trdyn_col_params(al_nth(1, Args), xa_trdyn_col_sig_tail(al_cdr(al_cdr(Args)), Rem)),
                                                            R2 = case al_pairp(al_car(Args)) of
                                                                true -> xa_trdyn_push_mode(al_cdr(al_car(Args)), ty, R1);
                                                                false -> R1
                                                            end,
                                                            xa_trdyn_collect_m(R2, Acc, Ctx);
                                                            false -> case (al_truthy(xa_str_in(Hn, "struct", "defstruct")) andalso (is_list(Args) andalso Args =/= [])) of
                                                                true -> xa_trdyn_collect_m(xa_trdyn_col_sfields(al_cdr(Args), Rem), Acc, Ctx);
                                                                false -> case ((Hn =:= "data") andalso (is_list(Args) andalso Args =/= [])) of
                                                                    true -> xa_trdyn_collect_m(xa_trdyn_col_dvars(al_cdr(Args), Rem), Acc, Ctx);
                                                                    false -> case (al_truthy(xa_str_in(Hn, "type", "newtype")) andalso
                                                                        (is_list(Args) andalso Args =/= []) andalso
                                                                        al_pairp(al_cdr(Args))) of
                                                                        true -> xa_trdyn_collect_m(al_cons(al_cons(al_nth(1, Args), ty), Rem), Acc, Ctx);
                                                                        false -> case ((Hn =:= "impl") andalso (is_list(Args) andalso Args =/= [])) of
                                                                            true -> xa_trdyn_collect_m(xa_trdyn_col_impl(al_cdr(Args), Rem), Acc, Ctx);
                                                                            false -> case ((Hn =:= "__xa_mod_top") andalso
                                                                                (is_list(Args) andalso Args =/= []) andalso
                                                                                al_pairp(al_cdr(Args))) of
                                                                                true -> xa_trdyn_collect_m(al_cons(al_cons(al_nth(1, Args), expr), Rem), Acc, Ctx);
                                                                                false -> case al_truthy(xa_str_in(
                                                                                    Hn,
                                                                                    "__xa_struct_meta",
                                                                                    "__xa_data_meta",
                                                                                    "__xa_type_meta",
                                                                                    "__xa_newtype_meta",
                                                                                    "__xa_trait_meta",
                                                                                    "__xa_trait_meta2"
                                                                                )) of
                                                                                    true -> xa_trdyn_collect_m(xa_trdyn_push_mode(Args, ty, Rem), Acc, Ctx);
                                                                                    false -> case ((Hn =:= "__xa_uniq") andalso
                                                                                        (is_list(Args) andalso Args =/= []) andalso
                                                                                        al_pairp(al_cdr(Args))) of
                                                                                        true -> Q = xa_nth_safe(2, Args),
                                                                                        R1_1 = case (al_truthy(xa_trdyn_head_p(Q, "quote")) andalso al_pairp(al_cdr(Q))) of
                                                                                            true -> al_cons(al_cons(al_nth(1, Q), ty), Rem);
                                                                                            false -> Rem
                                                                                        end,
                                                                                        xa_trdyn_collect_m(al_cons(al_cons(al_nth(1, Args), expr), R1_1), Acc, Ctx);
                                                                                        false -> case (al_truthy(xa_str_in(Hn, "law", "bidi-law", "verify-theorem")) andalso
                                                                                            (is_list(Args) andalso Args =/= []) andalso
                                                                                            al_pairp(al_cdr(Args))) of
                                                                                            true -> xa_trdyn_collect_m(
                                                                                                xa_trdyn_col_params(al_nth(1, Args), xa_trdyn_push_mode(al_cdr(al_cdr(Args)), expr, Rem)),
                                                                                                Acc,
                                                                                                Ctx
                                                                                            );
                                                                                            false -> xa_trdyn_collect_m(xa_trdyn_push_mode(Args, expr, Rem), Acc, Ctx)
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

%% Mode-tagged collector of dyn specs: `'ty` recognizes `(dyn spec)` types, `'pat` walks pattern type/default slots,
%% and `'expr` walks declarations/expressions without treating local `(dyn ...)` calls, `let` bindings, or `case`
%% datum lists as dyn types.
xa_trdyn_collect_m(Stk, Acc, Ctx) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            It = al_car(Stk),
            X = al_car(It),
            Mode = al_cdr(It),
            Rem = al_cdr(Stk),
            case al_null((is_list(X) andalso X =/= [])) of
                true -> xa_trdyn_collect_m(Rem, Acc, Ctx);
                false -> case (Mode =:= ty) of
                    true -> case (al_truthy(xa_trdyn_head_p(X, "quote")) orelse al_truthy(xa_trdyn_head_p(X, "__xa_vec_lit"))) of
                        true -> xa_trdyn_collect_m(Rem, Acc, Ctx);
                        false -> case al_truthy(xa_trdyn_qq_form_p(X)) of
                            true -> xa_trdyn_collect_m(xa_trdyn_push_mode(xa_trdyn_qq_holes(X, nil), expr, Rem), Acc, Ctx);
                            false -> case al_truthy(xa_trdyn_dyn_ty_p(X, Ctx)) of
                                true -> xa_trdyn_collect_m(Rem, al_cons(al_nth(1, X), Acc), Ctx);
                                false -> case al_truthy(xa_trdyn_pack_form_p(X)) of
                                    true -> xa_trdyn_collect_m(
                                        xa_trdyn_push_mode(al_cdr(al_cdr(X)), expr, Rem),
                                        case al_truthy(xa_trdyn_ty_name(al_nth(1, X))) of
                                            true -> Acc;
                                            false -> al_cons(al_nth(1, X), Acc)
                                        end,
                                        Ctx
                                    );
                                    false -> xa_trdyn_collect_m(xa_trdyn_push_mode(X, ty, Rem), Acc, Ctx)
                                end
                            end
                        end
                    end;
                    false -> case (Mode =:= pat) of
                        true -> case (al_truthy(xa_trdyn_head_p(X, "quote")) orelse al_truthy(xa_trdyn_head_p(X, "__xa_vec_lit"))) of
                            true -> xa_trdyn_collect_m(Rem, Acc, Ctx);
                            false -> case (al_truthy(xa_trdyn_head_p(X, ":")) andalso
                                al_truthy(xa_proper_list_p(X)) andalso
                                (xa_list_len(X) =:= 3)) of
                                true -> xa_trdyn_collect_m([al_cons(al_nth(1, X), pat) | al_cons(al_cons(al_nth(2, X), ty), Rem)], Acc, Ctx);
                                false -> case al_truthy(xa_trdyn_head_p(X, "record")) of
                                    true -> xa_trdyn_collect_m(xa_trdyn_col_rec_items(al_cdr(X), Rem), Acc, Ctx);
                                    false -> xa_trdyn_collect_m(xa_trdyn_push_mode(al_cdr(X), pat, Rem), Acc, Ctx)
                                end
                            end
                        end;
                        false -> xa_trdyn_col_expr_step(X, Rem, Acc, Ctx)
                    end
                end
            end
    end.

%% Every dyn spec written in type positions or `(pack-dyn spec e)` coercions of a form list, quoted data and
%% non-type positions (`let` bindings, `case` keys, expression calls) excluded.
xa_trdyn_collect(Stk, Acc, Ctx) ->
    xa_trdyn_collect_m(xa_trdyn_tag_mode(Stk, expr, nil), Acc, Ctx).

%% Every dyn spec written inside a list of pure type expressions (e.g. trait record signatures).
xa_trdyn_collect_ty(Stk, Acc, Ctx) ->
    xa_trdyn_collect_m(xa_trdyn_tag_mode(Stk, ty, nil), Acc, Ctx).

%% Tests whether a form is a `(dyn spec)` type: the spec names a declared or seeded trait (with `ctx` the symbol
%% `all`, any spec). A list headed by a variable named `dyn`, such as the binding `(dyn (if ...))`, names none.
xa_trdyn_dyn_ty_p(X, Ctx) ->
    case al_truthy(xa_trdyn_head_p(X, "dyn")) of
        true ->
            case al_pairp(al_cdr(X)) of
                true ->
                    case al_null(al_cdr(al_cdr(X))) of
                        true ->
                            case (Ctx =:= all) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    begin
                                        Sp = al_nth(1, X),
                                        case (is_atom(Sp) andalso (not (Sp =:= nil orelse Sp =:= []))) of
                                            true -> (not al_null(xa_trmp_trec(string:lowercase(al_str(Sp)), Ctx)));
                                            false -> case ((is_list(Sp) andalso Sp =/= []) andalso is_atom(al_car(Sp)) andalso (not al_null(al_car(Sp)))) of
                                                true -> (not al_null(xa_trmp_trec(string:lowercase(al_str(al_car(Sp))), Ctx)));
                                                false -> nil
                                            end
                                        end
                                    end
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Tests whether a form is a `(pack-dyn spec expr)` coercion: exactly two operands, so a `case` clause such as
%% `(pack-dyn t)` that merely names the symbol is never read as one.
xa_trdyn_pack_form_p(X) ->
    case al_truthy(xa_trdyn_head_p(X, "pack-dyn")) of
        true ->
            (al_pairp(al_cdr(X)) andalso
                al_pairp(al_cdr(al_cdr(X))) andalso
                al_null(al_cdr(al_cdr(al_cdr(X)))));
        false -> nil
    end.

%% Tests whether a form is a one-operand `quasiquote` template: its body is data, and only its depth-0 `,` and `,@`
%% holes are code, so a macro emitting `(pack-dyn Trait ,e)` names no trait of the unit that defines the macro.
xa_trdyn_qq_form_p(X) ->
    case al_truthy(xa_trdyn_head_p(X, "quasiquote")) of
        true ->
            (al_pairp(al_cdr(X)) andalso al_null(al_cdr(al_cdr(X))));
        false -> nil
    end.

%% Pushes the depth-0 hole expressions of a `quasiquote` template onto a walk stack (the template itself is data).
xa_trdyn_qq_holes(X, Rest) ->
    xa_append_fast(xa_chk_push_qq_unq_raw([al_cons(al_nth(1, X), 0)], nil), Rest).

%% Pushes the elements of a list onto a walk stack (a list's tail is never itself treated as a form, so
%% `(f x dyn (g))` names no dyn type); a dotted tail is pushed as one item.
xa_trdyn_push_elems(X, Rest) ->
    case al_truthy(xa_proper_list_p(X)) of
        true -> xa_append_fast(X, Rest);
        false -> [al_car(X) | al_cons(al_cdr(X), Rest)]
    end.

%% Fails on a quoted dyn struct tag written in source (`'|__struct_ dyn:t|`): dyn values are built only by
%% pack-dyn, whose lowering Pass B emits after this check; source naming a generated thunk or stub fails too.
xa_trdyn_chk_forge(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false -> case al_pairp(al_car(Stk)) of
            true -> xa_trdyn_chk_forge([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))]);
            false -> case (is_atom(al_car(Stk)) andalso
                (not al_null(al_car(Stk))) andalso
                (al_len(al_str(al_car(Stk))) > 13) andalso
                (string:lowercase(al_sub(al_str(al_car(Stk)), 0, 14)) =:= "__struct_ dyn:")) of
                true -> error("Type error: dyn values are built only by pack-dyn");
                false -> case (is_atom(al_car(Stk)) andalso
                    (not al_null(al_car(Stk))) andalso
                    al_truthy(xa_trdyn_gen_name_p(string:lowercase(al_str(al_car(Stk)))))) of
                    true -> error(("Type error: " ++ (al_str(al_car(Stk)) ++ " names a compiler-generated dyn thunk or stub")));
                    false -> xa_trdyn_chk_forge(al_cdr(Stk))
                end
            end
        end
    end.

%% Tests whether a name is one Pass B generates for dyn thunks (`__xat_dyn_`) or check-copy stubs (`__xat_stub_`).
xa_trdyn_gen_name_p(Nm) ->
    (((al_len(Nm) > 10) andalso (al_sub(Nm, 0, 10) =:= "__xat_dyn_")) orelse
        ((al_len(Nm) > 11) andalso (al_sub(Nm, 0, 11) =:= "__xat_stub_"))).

%% Trait-pass gate (`xa-tr-needs-loop`): a form needs Pass A when it writes a `pack-dyn` or a forged dyn tag, so
%% a trait-free unit still gets the unknown-trait and forging diagnostics (a `(dyn T)` type with no trait in
%% scope is left to the type checker, as a list headed by a variable named `dyn` is not a type).
xa_trdyn_needs_p(Stk, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_pairp(al_car(Stk)) of
            true -> case al_truthy(xa_trdyn_pack_form_p(al_car(Stk))) of
                true -> true;
                false -> xa_trdyn_needs_p(xa_trdyn_push_elems(al_car(Stk), al_cdr(Stk)), (N + 1))
            end;
            false -> case (is_atom(al_car(Stk)) andalso
                (not al_null(al_car(Stk))) andalso
                (al_len(al_str(al_car(Stk))) > 13) andalso
                (string:lowercase(al_sub(al_str(al_car(Stk)), 0, 14)) =:= "__struct_ dyn:")) of
                true -> true;
                false -> xa_trdyn_needs_p(al_cdr(Stk), (N + 1))
            end
        end
    end.

%% Tests whether a form list uses any dyn type or pack-dyn (Pass A's fast-path gate).
xa_trdyn_forms_use_p(Forms) ->
    al_pairp(xa_trdyn_collect([Forms], nil, all)).

%% Nominal type of one dyn spec, validating its trait, effect arguments and bindings.
xa_trdyn_spec_type(Spec, Ctx) ->
    P = xa_trdyn_spec_parse_x(Spec, Ctx),
    Trec = xa_trmp_trec(al_nth(0, P), Ctx),
    Tdisp = xa_tr_trait_disp(al_nth(0, P), Ctx),
    _K = case (Trec =:= nil orelse Trec =:= []) of
        true -> error(("Type error: unknown trait " ++ (al_nth(0, P) ++ " in a dyn type")));
        false -> true
    end,
    N = xa_list_len(xa_tref_trec_eps(Trec)),
    _N = case (xa_list_len(al_nth(1, P)) > N) of
        true -> error(("Type error: (dyn " ++ (Tdisp ++ (") gives more effect arguments than trait " ++ (Tdisp ++ " declares")))));
        false -> true
    end,
    Sets = xa_trdyn_spec_sets(al_nth(1, P), N, Tdisp, nil),
    xa_trdyn_nom_type(xa_trdyn_nom_name(al_nth(0, P), al_nth(2, P)), xa_trdyn_render_all(Sets, nil)).

%% One metadata-only struct record per distinct dyn nominal the specs name, after the object-safety and binding
%% checks; returns `(names-avl . metas)`.
xa_trdyn_metas(Specs, Ctx, Seen, Acc) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> al_cons(Seen, lists:reverse(Acc));
        false ->
            P = xa_trdyn_spec_parse_x(al_car(Specs), Ctx),
            Nm = xa_trdyn_nom_name(al_nth(0, P), al_nth(2, P)),
            case al_truthy(xa_sb_has_p(Nm, Seen)) of
                true -> xa_trdyn_metas(al_cdr(Specs), Ctx, Seen, Acc);
                false ->
                    _T = xa_trdyn_spec_type(al_car(Specs), Ctx),
                    xa_trdyn_metas(
                        al_cdr(Specs),
                        Ctx,
                        xa_avl_put(Nm, true, Seen),
                        al_cons(xa_trdyn_struct_meta(al_nth(0, P), al_nth(2, P), Nm, Ctx), Acc)
                    )
            end
    end.

%% The `(__xa_struct_meta " dyn:<t>" ...)` record of one nominal: slot 1 the receiver (`any`), then one field per
%% slot-order method typed `(fn (any A2 ...) R E)`, the trait's effect parameters its own. The thunk's own dyn
%% parameter is written `any` here so it adds no negative occurrence: the effect variance is the trait's.
xa_trdyn_struct_meta(Tlow, Binds, Nm, Ctx) ->
    Trec = xa_trmp_trec(Tlow, Ctx),
    Tdisp = xa_tr_trait_disp(Tlow, Ctx),
    Order = xa_trdyn_slot_order(Tlow, Ctx),
    Ub = xa_trdyn_unbound_assoc(Order, Binds, Ctx),
    _Ub = case (Ub =:= nil orelse Ub =:= []) of
        true -> true;
        false -> error(("Type error: (dyn " ++ (Tdisp ++ (") must bind associated type " ++ (al_car(Ub) ++ (" used by method " ++ (al_cdr(Ub) ++ ("; write (dyn (" ++ (Tdisp ++ (" (= (" ++ (al_car(Ub) ++ ") T)))")))))))))))
    end,
    _S = xa_trdyn_chk_safe(Tlow, Binds, Ctx, 0),
    Eps = xa_tref_trec_eps(Trec),
    Raws = al_cons(any, xa_trdyn_field_types(Order, any, Binds, Ctx, nil)),
    [
        '__xa_struct_meta',
        Nm,
        xa_list_len(Raws),
        al_cons("any", xa_trdyn_fn_kinds(al_cdr(Raws), nil)),
        xa_list_len(Eps),
        Raws,
        Eps
    ].

%% `"fn"` kind strings, one per thunk field.
xa_trdyn_fn_kinds(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_trdyn_fn_kinds(al_cdr(Xs), al_cons("fn", Acc))
    end.

%% Thunk field types of the slot-order methods.
xa_trdyn_field_types(Order, Selft, Binds, Ctx, Acc) ->
    case (Order =:= nil orelse Order =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_trdyn_field_types(
                al_cdr(Order),
                Selft,
                Binds,
                Ctx,
                al_cons(xa_trdyn_method_fty(al_car(Order), Selft, Binds, Ctx, nil), Acc)
            )
    end.

%% Function type of one slot's thunk: the dyn value, then the method's other parameters, its result and clause,
%% all with bound associated types substituted and the effect clause under `sigma` (nil keeps variables).
xa_trdyn_method_fty(Ent, Selft, Binds, Ctx, Sigma) ->
    R = al_cdr(Ent),
    Tp = al_car(xa_trmp_trec_tps(xa_trmp_trec(al_car(Ent), Ctx))),
    Ps = xa_tref_subst(xa_trdyn_bind_tys(xa_tref_ptys(al_cdr(al_nth(2, R)), nil), Binds, Tp, nil), Sigma),
    Ret = xa_tref_subst(xa_trdyn_bind_ty(al_nth(3, R), Binds, Tp), Sigma),
    [fn, al_cons(Selft, Ps), Ret, xa_tref_render(xa_tref_norm(al_nth(4, R), Sigma))].

%% Rewrites `(dyn spec)` to its nominal type inside a pure type expression.
xa_trdyn_rw_ty(X, Ctx) ->
    case al_null((is_list(X) andalso X =/= [])) of
        true -> X;
        false -> case (al_truthy(xa_trdyn_head_p(X, "quote")) orelse al_truthy(xa_trdyn_head_p(X, "__xa_vec_lit"))) of
            true -> X;
            false -> case al_truthy(xa_trdyn_qq_form_p(X)) of
                true -> [al_car(X), xa_trdyn_rw_qq(al_nth(1, X), 0, Ctx)];
                false -> case al_truthy(xa_trdyn_dyn_ty_p(X, Ctx)) of
                    true -> xa_trdyn_spec_type(al_nth(1, X), Ctx);
                    false -> case al_truthy(xa_trdyn_pack_form_p(X)) of
                        true -> [al_car(X) | al_cons(xa_trdyn_nominal(al_nth(1, X), Ctx), xa_trdyn_rw_elems(al_cdr(al_cdr(X)), Ctx, nil))];
                        false -> xa_trdyn_rw_ty_elems(X, Ctx, nil)
                    end
                end
            end
        end
    end.

%% Rewrites each element of a type list in `'ty` mode, preserving dotted tails.
xa_trdyn_rw_ty_elems(Xs, Ctx, Acc) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_trdyn_rw_ty_elems(al_cdr(Xs), Ctx, al_cons(xa_trdyn_rw_ty1(al_car(Xs), Ctx), Acc));
        false -> xa_rev_prepend(Acc, Xs)
    end.

%% Indirection keeping `xa-trdyn-rw-ty` free of non-tail direct self-recursion.
xa_trdyn_rw_ty1(X, Ctx) ->
    xa_trdyn_rw_ty(X, Ctx).

%% Rewrites typed parameter entries `((x T [pred...]) x ...)` (`T` as type, preds as expr).
xa_trdyn_rw_params(Ps, Ctx, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> xa_rev_prepend(Acc, Ps);
        false ->
            P = al_car(Ps),
            Np = case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                true -> [al_car(P) | al_cons(xa_trdyn_rw_ty1(al_nth(1, P), Ctx), xa_trdyn_rw_elems(al_cdr(al_cdr(P)), Ctx, nil))];
                false -> P
            end,
            xa_trdyn_rw_params(al_cdr(Ps), Ctx, al_cons(Np, Acc))
    end.

%% Rewrites `let`/`let*`/`par-let` bindings (plain `(v rhs)` keeps `v` verbatim; typed `((v T [pred...]) rhs)` rewrites `T`).
xa_trdyn_rw_bnds(Bs, Ctx, Acc) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> xa_rev_prepend(Acc, Bs);
        false ->
            B = al_car(Bs),
            Nb = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)) andalso al_null(al_cdr(al_cdr(B)))) of
                true -> Nlhs = case (al_pairp(al_car(B)) andalso al_pairp(al_cdr(al_car(B)))) of
                    true -> [al_car(al_car(B)) | al_cons(xa_trdyn_rw_ty1(al_nth(1, al_car(B)), Ctx), xa_trdyn_rw_elems(al_cdr(al_cdr(al_car(B))), Ctx, nil))];
                    false -> al_car(B)
                end,
                [Nlhs, xa_trdyn_rw1(al_nth(1, B), Ctx)];
                false -> xa_trdyn_rw1(B, Ctx)
            end,
            xa_trdyn_rw_bnds(al_cdr(Bs), Ctx, al_cons(Nb, Acc))
    end.

%% Rewrites `if-some`/`when-some` binding spec.
xa_trdyn_rw_some(Spec, Ctx) ->
    case (not (is_list(Spec) andalso Spec =/= [])) of
        true -> Spec;
        false -> case is_atom(al_car(Spec)) of
            true -> al_car(xa_trdyn_rw_bnds([Spec], Ctx, nil));
            false -> case (al_pairp(al_car(Spec)) andalso
                al_pairp(al_cdr(Spec)) andalso
                al_null(al_cdr(al_cdr(Spec))) andalso
                is_atom(al_car(al_car(Spec))) andalso
                al_pairp(al_cdr(al_car(Spec))) andalso
                al_null(al_cdr(al_cdr(al_car(Spec)))) andalso
                (not (al_pairp(al_nth(1, Spec)) andalso
                    al_pairp(al_cdr(al_nth(1, Spec))) andalso
                    al_null(al_cdr(al_cdr(al_nth(1, Spec))))))) of
                true -> al_car(xa_trdyn_rw_bnds([Spec], Ctx, nil));
                false -> xa_trdyn_rw_bnds(Spec, Ctx, nil)
            end
        end
    end.

%% Rewrites `[-> ret] body...` tail of `def`/`lambda`.
xa_trdyn_rw_sig_tail(Xs, Ctx) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        is_atom(al_car(Xs)) andalso
        (not al_null(al_car(Xs))) andalso
        (al_str(al_car(Xs)) =:= "->") andalso
        al_pairp(al_cdr(Xs))) of
        true -> [al_car(Xs) | al_cons(xa_trdyn_rw_ty1(al_nth(1, Xs), Ctx), xa_trdyn_rw_elems(al_cdr(al_cdr(Xs)), Ctx, nil))];
        false -> xa_trdyn_rw_elems(Xs, Ctx, nil)
    end.

%% Indirection keeping `xa-trdyn-rw-sfields` free of non-tail direct self-recursion on wrapped field lists.
xa_trdyn_rw_sfields1(Fs, Ctx) ->
    xa_trdyn_rw_sfields(Fs, Ctx, nil).

%% Rewrites `struct`/`defstruct` or `data`-variant field specs.
xa_trdyn_rw_sfields(Fs, Ctx, Acc) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> xa_rev_prepend(Acc, Fs);
        false ->
            F = al_car(Fs),
            Nf = case (not (is_list(F) andalso F =/= [])) of
                true -> F;
                false -> case al_pairp(al_car(F)) of
                    true -> xa_trdyn_rw_sfields1(F, Ctx);
                    false -> case al_pairp(al_cdr(F)) of
                        true -> [al_car(F) | al_cons(xa_trdyn_rw_ty1(al_nth(1, F), Ctx), xa_trdyn_rw_elems(al_cdr(al_cdr(F)), Ctx, nil))];
                        false -> F
                    end
                end
            end,
            xa_trdyn_rw_sfields(al_cdr(Fs), Ctx, al_cons(Nf, Acc))
    end.

%% Rewrites `data` variant specs `(V field...)`.
xa_trdyn_rw_dvars(Vs, Ctx, Acc) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> xa_rev_prepend(Acc, Vs);
        false ->
            V = al_car(Vs),
            Nv = case (is_list(V) andalso V =/= []) of
                true -> al_cons(al_car(V), xa_trdyn_rw_sfields(al_cdr(V), Ctx, nil));
                false -> V
            end,
            xa_trdyn_rw_dvars(al_cdr(Vs), Ctx, al_cons(Nv, Acc))
    end.

%% Rewrites `case` clause bodies while keeping each clause's literal datum key head verbatim.
xa_trdyn_rw_case_cls(Cls, Ctx, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> xa_rev_prepend(Acc, Cls);
        false ->
            Cl = al_car(Cls),
            Ncl = case (is_list(Cl) andalso Cl =/= []) of
                true -> al_cons(al_car(Cl), xa_trdyn_rw_elems(al_cdr(Cl), Ctx, nil));
                false -> Cl
            end,
            xa_trdyn_rw_case_cls(al_cdr(Cls), Ctx, al_cons(Ncl, Acc))
    end.

%% Rewrites a pattern: `(: inner T)` rewrites `T` as type, `(record ...)` defaults as expr, sub-patterns as pat.
xa_trdyn_rw_pat(P, Ctx) ->
    case (not (is_list(P) andalso P =/= [])) of
        true -> P;
        false -> case (al_truthy(xa_trdyn_head_p(P, "quote")) orelse al_truthy(xa_trdyn_head_p(P, "__xa_vec_lit"))) of
            true -> P;
            false -> case (al_truthy(xa_trdyn_head_p(P, ":")) andalso
                al_truthy(xa_proper_list_p(P)) andalso
                (xa_list_len(P) =:= 3)) of
                true -> [al_car(P), xa_trdyn_rw_pat1(al_nth(1, P), Ctx), xa_trdyn_rw_ty1(al_nth(2, P), Ctx)];
                false -> case al_truthy(xa_trdyn_head_p(P, "record")) of
                    true -> al_cons(al_car(P), xa_trdyn_rw_rec_items(al_cdr(P), Ctx, nil));
                    false -> al_cons(al_car(P), xa_trdyn_rw_pat_elems(al_cdr(P), Ctx, nil))
                end
            end
        end
    end.

%% Indirection keeping `xa-trdyn-rw-pat` free of non-tail direct self-recursion.
xa_trdyn_rw_pat1(P, Ctx) ->
    xa_trdyn_rw_pat(P, Ctx).

%% Rewrites sub-pattern list elements in `'pat` mode.
xa_trdyn_rw_pat_elems(Xs, Ctx, Acc) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_trdyn_rw_pat_elems(al_cdr(Xs), Ctx, al_cons(xa_trdyn_rw_pat1(al_car(Xs), Ctx), Acc));
        false -> xa_rev_prepend(Acc, Xs)
    end.

%% Rewrites `(record ...)` pattern field items.
xa_trdyn_rw_rec_items(Its, Ctx, Acc) ->
    case (not (is_list(Its) andalso Its =/= [])) of
        true -> xa_rev_prepend(Acc, Its);
        false ->
            It = al_car(Its),
            Nit = case (not ((is_list(It) andalso It =/= []) andalso al_truthy(xa_proper_list_p(It)))) of
                true -> It;
                false ->
                    N = xa_list_len(It),
                    case (N =:= 4) of
                        true -> [al_nth(0, It), al_nth(1, It), al_nth(2, It), xa_trdyn_rw1(al_nth(3, It), Ctx)];
                        false -> case (N =:= 3) of
                            true -> [al_nth(0, It), al_nth(1, It), xa_trdyn_rw_pat1(al_nth(2, It), Ctx)];
                            false -> case (N =:= 2) of
                                true -> [al_nth(0, It), xa_trdyn_rw_pat1(al_nth(1, It), Ctx)];
                                false -> It
                            end
                        end
                    end
            end,
            xa_trdyn_rw_rec_items(al_cdr(Its), Ctx, al_cons(Nit, Acc))
    end.

%% Rewrites `match` / `recv-match` clauses.
xa_trdyn_rw_mcls(Cls, RecvP, Ctx, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> xa_rev_prepend(Acc, Cls);
        false ->
            Cl = al_car(Cls),
            Ncl = case (is_list(Cl) andalso Cl =/= []) of
                true ->
                    Pat = al_car(Cl),
                    al_cons(case (al_truthy(RecvP) andalso al_truthy(xa_trdyn_head_p(Pat, ":after"))) of
    true -> al_cons(al_car(Pat), xa_trdyn_rw_elems(al_cdr(Pat), Ctx, nil));
    false -> xa_trdyn_rw_pat1(Pat, Ctx)
end, xa_trdyn_rw_elems(al_cdr(Cl), Ctx, nil));
                false -> Cl
            end,
            xa_trdyn_rw_mcls(al_cdr(Cls), RecvP, Ctx, al_cons(Ncl, Acc))
    end.

%% Rewrites `impl` body entries (`(:type A T)` rewrites `T` as type, methods as forms).
xa_trdyn_rw_impl(Es, Ctx, Acc) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> xa_rev_prepend(Acc, Es);
        false ->
            E = al_car(Es),
            Ne = case (al_truthy(xa_trdyn_head_p(E, ":type")) andalso
                al_pairp(al_cdr(E)) andalso
                al_pairp(al_cdr(al_cdr(E)))) of
                true -> [al_nth(0, E), al_nth(1, E), xa_trdyn_rw_ty1(al_nth(2, E), Ctx)];
                false -> xa_trdyn_rw1(E, Ctx)
            end,
            xa_trdyn_rw_impl(al_cdr(Es), Ctx, al_cons(Ne, Acc))
    end.

%% Rewrites `(dyn spec)` in type positions and `(pack-dyn spec e)` in expressions of a form/expression tree,
%% leaving quoted data, quasiquote templates (outside holes), `case` datum lists, `let` binder pairs, and
%% expression calls `(dyn ...)` untouched.
xa_trdyn_rw(X, Ctx) ->
    case al_null((is_list(X) andalso X =/= [])) of
        true -> X;
        false -> case (not (is_atom(al_car(X)) andalso (not al_null(al_car(X))))) of
            true -> xa_trdyn_rw_elems(X, Ctx, nil);
            false -> Hd = al_car(X),
            Hn = string:lowercase(al_str(al_car(X))),
            Args = al_cdr(X),
            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                true -> X;
                false -> case al_truthy(xa_trdyn_qq_form_p(X)) of
                    true -> [Hd, xa_trdyn_rw_qq(al_car(Args), 0, Ctx)];
                    false -> case al_truthy(xa_trdyn_pack_form_p(X)) of
                        true -> [Hd | al_cons(xa_trdyn_nominal(al_car(Args), Ctx), xa_trdyn_rw_elems(al_cdr(Args), Ctx, nil))];
                        false -> case ((Hn =:= "case") andalso (is_list(Args) andalso Args =/= [])) of
                            true -> [Hd | al_cons(xa_trdyn_rw1(al_car(Args), Ctx), xa_trdyn_rw_case_cls(al_cdr(Args), Ctx, nil))];
                            false -> case (al_truthy(xa_str_in(Hn, "let", "let*", "par-let")) andalso (is_list(Args) andalso Args =/= [])) of
                                true -> [Hd | al_cons(xa_trdyn_rw_bnds(al_car(Args), Ctx, nil), xa_trdyn_rw_elems(al_cdr(Args), Ctx, nil))];
                                false -> case (al_truthy(xa_str_in(Hn, "mv-let", "bind")) andalso (is_list(Args) andalso Args =/= [])) of
                                    true -> [Hd | al_cons(xa_trdyn_rw_params(al_car(Args), Ctx, nil), xa_trdyn_rw_elems(al_cdr(Args), Ctx, nil))];
                                    false -> case (al_truthy(xa_str_in(Hn, "if-some", "when-some")) andalso (is_list(Args) andalso Args =/= [])) of
                                        true -> [Hd | al_cons(xa_trdyn_rw_some(al_car(Args), Ctx), xa_trdyn_rw_elems(al_cdr(Args), Ctx, nil))];
                                        false -> case ((Hn =:= "match") andalso (is_list(Args) andalso Args =/= [])) of
                                            true -> [Hd | al_cons(xa_trdyn_rw1(al_car(Args), Ctx), xa_trdyn_rw_mcls(al_cdr(Args), nil, Ctx, nil))];
                                            false -> case (Hn =:= "recv-match") of
                                                true -> al_cons(Hd, xa_trdyn_rw_mcls(Args, true, Ctx, nil));
                                                false -> case (al_truthy(xa_str_in(Hn, "if-match", "when-match")) andalso (is_list(Args) andalso Args =/= [])) of
                                                    true -> [Hd | al_cons(xa_trdyn_rw_pat1(al_car(Args), Ctx), xa_trdyn_rw_elems(al_cdr(Args), Ctx, nil))];
                                                    false -> case ((Hn =:= "lambda") andalso (is_list(Args) andalso Args =/= [])) of
                                                        true -> [Hd | al_cons(xa_trdyn_rw_params(al_car(Args), Ctx, nil), xa_trdyn_rw_sig_tail(al_cdr(Args), Ctx))];
                                                        false -> case (al_truthy(xa_str_in(Hn, "def", "def-", "defun", "defun-local")) andalso
                                                            (is_list(Args) andalso Args =/= []) andalso
                                                            al_pairp(al_cdr(Args))) of
                                                            true -> Nhdr = case al_pairp(al_car(Args)) of
                                                                true -> al_cons(al_car(al_car(Args)), xa_trdyn_rw_ty_elems(al_cdr(al_car(Args)), Ctx, nil));
                                                                false -> al_car(Args)
                                                            end,
                                                            [Hd | [Nhdr | al_cons(xa_trdyn_rw_params(al_nth(1, Args), Ctx, nil), xa_trdyn_rw_sig_tail(al_cdr(al_cdr(Args)), Ctx))]];
                                                            false -> case (al_truthy(xa_str_in(Hn, "struct", "defstruct")) andalso (is_list(Args) andalso Args =/= [])) of
                                                                true -> [Hd | al_cons(al_car(Args), xa_trdyn_rw_sfields(al_cdr(Args), Ctx, nil))];
                                                                false -> case ((Hn =:= "data") andalso (is_list(Args) andalso Args =/= [])) of
                                                                    true -> [Hd | al_cons(al_car(Args), xa_trdyn_rw_dvars(al_cdr(Args), Ctx, nil))];
                                                                    false -> case (al_truthy(xa_str_in(Hn, "type", "newtype")) andalso
                                                                        (is_list(Args) andalso Args =/= []) andalso
                                                                        al_pairp(al_cdr(Args))) of
                                                                        true -> [Hd | [al_car(Args) | al_cons(xa_trdyn_rw_ty1(al_nth(1, Args), Ctx), al_cdr(al_cdr(Args)))]];
                                                                        false -> case ((Hn =:= "impl") andalso (is_list(Args) andalso Args =/= [])) of
                                                                            true -> [Hd | al_cons(al_car(Args), xa_trdyn_rw_impl(al_cdr(Args), Ctx, nil))];
                                                                            false -> case ((Hn =:= "__xa_mod_top") andalso
                                                                                (is_list(Args) andalso Args =/= []) andalso
                                                                                al_pairp(al_cdr(Args))) of
                                                                                true -> [Hd, al_car(Args), xa_trdyn_rw1(al_nth(1, Args), Ctx)];
                                                                                false -> case al_truthy(xa_str_in(
                                                                                    Hn,
                                                                                    "__xa_struct_meta",
                                                                                    "__xa_data_meta",
                                                                                    "__xa_type_meta",
                                                                                    "__xa_newtype_meta",
                                                                                    "__xa_trait_meta",
                                                                                    "__xa_trait_meta2"
                                                                                )) of
                                                                                    true -> al_cons(Hd, xa_trdyn_rw_ty_elems(Args, Ctx, nil));
                                                                                    false -> case ((Hn =:= "__xa_uniq") andalso
                                                                                        (is_list(Args) andalso Args =/= []) andalso
                                                                                        al_pairp(al_cdr(Args))) of
                                                                                        true -> Q = xa_nth_safe(2, Args),
                                                                                        Nq = case (al_truthy(xa_trdyn_head_p(Q, "quote")) andalso al_pairp(al_cdr(Q))) of
                                                                                            true -> [al_car(Q), xa_trdyn_rw_ty1(al_nth(1, Q), Ctx)];
                                                                                            false -> Q
                                                                                        end,
                                                                                        case al_pairp(al_cdr(al_cdr(Args))) of
                                                                                            true -> [Hd | [al_car(Args) | [xa_trdyn_rw1(al_nth(1, Args), Ctx) | al_cons(Nq, al_cdr(al_cdr(al_cdr(Args))))]]];
                                                                                            false -> [Hd, al_car(Args), xa_trdyn_rw1(al_nth(1, Args), Ctx)]
                                                                                        end;
                                                                                        false -> case (al_truthy(xa_str_in(Hn, "law", "bidi-law", "verify-theorem")) andalso
                                                                                            (is_list(Args) andalso Args =/= []) andalso
                                                                                            al_pairp(al_cdr(Args))) of
                                                                                            true -> [Hd | [al_car(Args) | al_cons(xa_trdyn_rw_params(al_nth(1, Args), Ctx, nil), xa_trdyn_rw_elems(al_cdr(al_cdr(Args)), Ctx, nil))]];
                                                                                            false -> al_cons(Hd, xa_trdyn_rw_elems(Args, Ctx, nil))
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

%% Rewrites each element of a list (never its tails as forms), keeping a dotted tail as written.
xa_trdyn_rw_elems(Xs, Ctx, Acc) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_trdyn_rw_elems(al_cdr(Xs), Ctx, al_cons(xa_trdyn_rw1(al_car(Xs), Ctx), Acc));
        false -> xa_rev_prepend(Acc, Xs)
    end.

%% Indirection keeping `xa-trdyn-rw` free of non-tail direct self-recursion.
xa_trdyn_rw1(X, Ctx) ->
    xa_trdyn_rw(X, Ctx).

%% Rebuilds a quasiquote template at nesting `depth`, rewriting only its depth-0 `,` / `,@` holes as code; nested
%% templates step the depth exactly as `xa-chk-push-qq-unq-raw` does, and `__xa_vec_lit` elements stay elements.
xa_trdyn_rw_qq(X, Depth, Ctx) ->
    case al_null((is_list(X) andalso X =/= [])) of
        true -> X;
        false -> case ((al_truthy(xa_trdyn_head_p(X, "unquote")) orelse
                al_truthy(xa_trdyn_head_p(X, "unquote-splicing"))) andalso
            al_pairp(al_cdr(X)) andalso
            al_null(al_cdr(al_cdr(X)))) of
            true -> [
                al_car(X),
                case (Depth =:= 0) of
                    true -> xa_trdyn_rw1(al_nth(1, X), Ctx);
                    false -> xa_trdyn_rw_qq1(al_nth(1, X), (Depth - 1), Ctx)
                end
            ];
            false -> case al_truthy(xa_trdyn_qq_form_p(X)) of
                true -> [al_car(X), xa_trdyn_rw_qq1(al_nth(1, X), (Depth + 1), Ctx)];
                false -> case al_truthy(xa_trdyn_head_p(X, "__xa_vec_lit")) of
                    true -> al_cons(al_car(X), xa_trdyn_rw_qq_elems(al_cdr(X), Depth, Ctx, nil));
                    false -> al_cons(xa_trdyn_rw_qq1(al_car(X), Depth, Ctx), xa_trdyn_rw_qq1(al_cdr(X), Depth, Ctx))
                end
            end
        end
    end.

%% Rebuilds each element of a quasiquoted `__xa_vec_lit` element list, keeping a dotted tail as written.
xa_trdyn_rw_qq_elems(Xs, Depth, Ctx, Acc) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_trdyn_rw_qq_elems(al_cdr(Xs), Depth, Ctx, al_cons(xa_trdyn_rw_qq1(al_car(Xs), Depth, Ctx), Acc));
        false -> xa_rev_prepend(Acc, Xs)
    end.

%% Indirection keeping `xa-trdyn-rw-qq` free of non-tail direct self-recursion.
xa_trdyn_rw_qq1(X, Depth, Ctx) ->
    xa_trdyn_rw_qq(X, Depth, Ctx).

%% Pass A entry (Section 4.2): checks object safety for every trait a dyn type or pack-dyn names, prepends one
%% metadata-only struct record per nominal (no constructor, predicate or accessor) and rewrites dyn types; takes
%% and returns Pass A's `(forms . ctx)`, recording each nominal's spec in `ctx` for Pass B.
xa_trdyn_pass_a(Forms0, R) ->
    Forms = al_car(R),
    Ctx0 = al_cdr(R),
    _Fg = xa_trdyn_chk_forge([Forms]),
    Tns = xa_trdyn_trait_names(
        Forms0,
        begin
            H = xa_avl_get(" ?ifm", Ctx0),
            case al_truthy(H) of
                true -> al_cdr(H);
                false -> nil
            end
        end,
        nil
    ),
    Notes = xa_trmp_notes(Ctx0),
    Specs = xa_trdyn_collect([Forms], xa_trdyn_ab_specs(Notes, Ctx0, xa_trdyn_trec_specs(Tns, Ctx0, nil)), Ctx0),
    case (Specs =:= nil orelse Specs =:= []) of
        true -> R;
        false ->
            Ctx = xa_trdyn_rw_ab_all(Notes, Ctx0, xa_trdyn_rw_trecs(Tns, Ctx0, Ctx0)),
            Mr = xa_trdyn_metas(lists:reverse(Specs), Ctx, nil, nil),
            al_cons(xa_append_fast(al_cdr(Mr), xa_trdyn_rw(Forms, Ctx)), xa_trdyn_note_noms(Specs, Ctx))
    end.

%% Lowercase names of the traits a unit declares (its `trait` forms) and seeds (sibling trait records).
xa_trdyn_trait_names(Forms, Ifm, Acc) ->
    case (is_list(Forms) andalso Forms =/= []) of
        true -> F = al_car(Forms),
        H = case (al_truthy(xa_trdyn_head_p(F, "trait")) andalso al_pairp(al_cdr(F))) of
            true -> al_nth(1, F);
            false -> nil
        end,
        Nm = case (is_atom(H) andalso (not (H =:= nil orelse H =:= []))) of
            true -> H;
            false -> case ((is_list(H) andalso H =/= []) andalso is_atom(al_car(H))) of
                true -> al_car(H);
                false -> nil
            end
        end,
        xa_trdyn_trait_names(
            al_cdr(Forms),
            Ifm,
            case al_truthy(Nm) of
                true -> al_cons(string:lowercase(al_str(Nm)), Acc);
                false -> Acc
            end
        );
        false -> case (is_list(Ifm) andalso Ifm =/= []) of
            true -> M = al_car(Ifm),
            xa_trdyn_trait_names(
                nil,
                al_cdr(Ifm),
                case ((al_truthy(xa_trdyn_head_p(M, "__xa_trait_meta2")) orelse
                        al_truthy(xa_trdyn_head_p(M, "__xa_trait_meta"))) andalso
                    al_pairp(al_cdr(M)) andalso
                    is_list(al_nth(1, M))) of
                    true -> al_cons(string:lowercase(al_nth(1, M)), Acc);
                    false -> Acc
                end
            );
            false -> Acc
        end
    end.

%% Dyn specs written in the trait records' method signatures (Pass A lowers trait forms into records before
%% the dyn rewrite, so their dyn types need the nominal structs too).
xa_trdyn_trec_specs(Tns, Ctx, Acc) ->
    case (Tns =:= nil orelse Tns =:= []) of
        true -> Acc;
        false ->
            xa_trdyn_trec_specs(
                al_cdr(Tns),
                Ctx,
                xa_trdyn_collect_ty(xa_trdyn_trec_types(xa_trmp_trec(al_car(Tns), Ctx)), Acc, Ctx)
            )
    end.

%% Every method parameter and result type of a trait record (slot 2 holds the method records
%% `(_ name ((param . type) ...) ret ...)`).
xa_trdyn_trec_types(Trec) ->
    xa_trdyn_mrec_types(
        case (is_list(Trec) andalso Trec =/= []) of
            true -> xa_nth_safe(2, Trec);
            false -> nil
        end,
        nil
    ).

%% Parameter and result types of a list of method records.
xa_trdyn_mrec_types(Recs, Acc) ->
    case al_null((is_list(Recs) andalso Recs =/= [])) of
        true -> Acc;
        false ->
            R = al_car(Recs),
            xa_trdyn_mrec_types(
                al_cdr(Recs),
                case ((is_list(R) andalso R =/= []) andalso al_pairp(al_cdr(R)) andalso al_pairp(al_cdr(al_cdr(R)))) of
                    true -> al_cons(xa_nth_safe(3, R), xa_trdyn_ptypes(al_nth(2, R), Acc));
                    false -> Acc
                end
            )
    end.

%% Types of `(param . type)` pairs.
xa_trdyn_ptypes(Ps, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false ->
            xa_trdyn_ptypes(
                al_cdr(Ps),
                case al_pairp(al_car(Ps)) of
                    true -> al_cons(al_cdr(al_car(Ps)), Acc);
                    false -> Acc
                end
            )
    end.

%% A trait record with the dyn types of its method parameters and results rewritten to nominals.
xa_trdyn_rw_trec(Trec, Ctx) ->
    xa_tref_put_nth(Trec, 2, xa_trdyn_rw_mrecs(al_nth(2, Trec), Ctx, nil), nil).

%% Method records with their parameter types and result rewritten.
xa_trdyn_rw_mrecs(Recs, Ctx, Acc) ->
    case al_null((is_list(Recs) andalso Recs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            R = al_car(Recs),
            xa_trdyn_rw_mrecs(
                al_cdr(Recs),
                Ctx,
                al_cons(case ((is_list(R) andalso R =/= []) andalso
                    al_pairp(al_cdr(R)) andalso
                    al_pairp(al_cdr(al_cdr(R))) andalso
                    al_pairp(al_cdr(al_cdr(al_cdr(R))))) of
                    true ->
                        xa_tref_put_nth(
                            xa_tref_put_nth(R, 2, xa_trdyn_rw_ps(al_nth(2, R), Ctx, nil), nil),
                            3,
                            xa_trdyn_rw_ty(al_nth(3, R), Ctx),
                            nil
                        );
                    false -> R
                end, Acc)
            )
    end.

%% `(param . type)` pairs with each type rewritten.
xa_trdyn_rw_ps(Ps, Ctx, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_trdyn_rw_ps(
                al_cdr(Ps),
                Ctx,
                al_cons(case al_pairp(al_car(Ps)) of
                    true -> al_cons(al_car(al_car(Ps)), xa_trdyn_rw_ty(al_cdr(al_car(Ps)), Ctx));
                    false -> al_car(Ps)
                end, Acc)
            )
    end.

%% Rewrites the dyn types inside every listed trait record that has one, so trait method signatures compare
%% against the nominal types callers use.
xa_trdyn_rw_trecs(Tns, Ctx0, Ctx) ->
    case (Tns =:= nil orelse Tns =:= []) of
        true -> Ctx;
        false ->
            Tr = xa_trmp_trec(al_car(Tns), Ctx0),
            xa_trdyn_rw_trecs(
                al_cdr(Tns),
                Ctx0,
                case ((Tr =:= nil orelse Tr =:= []) orelse
                    al_null(xa_trdyn_collect_ty(xa_trdyn_trec_types(Tr), nil, Ctx0))) of
                    true -> Ctx;
                    false -> xa_avl_put(("t:" ++ al_car(Tns)), xa_trdyn_rw_trec(Tr, Ctx0), Ctx)
                end
            )
    end.

%% Collects dyn specs written in local impls' associated-type bindings (`(:type A (dyn T))`), which Pass A lowered
%% into `ctx` before `xa-trdyn-pass-a` ran.
xa_trdyn_ab_specs(Notes, Ctx, Acc) ->
    case (Notes =:= nil orelse Notes =:= []) of
        true -> Acc;
        false -> xa_trdyn_ab_specs(al_cdr(Notes), Ctx, xa_trdyn_ab_bind_specs(al_nth(6, al_car(Notes)), Ctx, Acc))
    end.

%% Collects dyn specs from one `(name . type)` associated-type binding list.
xa_trdyn_ab_bind_specs(Bs, Ctx, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Acc;
        false -> xa_trdyn_ab_bind_specs(al_cdr(Bs), Ctx, xa_trdyn_collect_ty([al_cdr(al_car(Bs))], Acc, Ctx))
    end.

%% Rewrites `(dyn ...)` inside a `(name . type)` associated-type binding list.
xa_trdyn_rw_ab_binds(Bs, Ctx, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_trdyn_rw_ab_binds(
                al_cdr(Bs),
                Ctx,
                al_cons(al_cons(al_car(al_car(Bs)), xa_trdyn_rw_ty(al_cdr(al_car(Bs)), Ctx)), Acc)
            )
    end.

%% Rewrites associated-type bindings inside `pp:<trait>` parameterized impl records.
xa_trdyn_rw_pp_recs(Recs, Ctx, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Rec = al_car(Recs),
            xa_trdyn_rw_pp_recs(
                al_cdr(Recs),
                Ctx,
                al_cons(case al_null(al_nth(3, Rec)) of
                    true -> Rec;
                    false -> xa_tref_put_nth(Rec, 3, xa_trdyn_rw_ab_binds(al_nth(3, Rec), Ctx, nil), nil)
                end, Acc)
            )
    end.

%% Rewrites associated-type bindings inside `ab:`, `pp:`, `p:`, and ` ?mpimpls` entries of `ctx`.
xa_trdyn_rw_ab_all(Notes, Ctx0, Ctx) ->
    case (Notes =:= nil orelse Notes =:= []) of
        true -> Ctx;
        false -> xa_trdyn_rw_ab_loop(Notes, Ctx0, Ctx, nil, nil)
    end.

%% Worker of `xa-trdyn-rw-ab-all` updating concrete `ab:`, parameterized `pp:`/`p:`, and ` ?mpimpls` notes.
xa_trdyn_rw_ab_loop(Notes, Ctx0, Ctx, Ppseen, Nacc) ->
    case (Notes =:= nil orelse Notes =:= []) of
        true -> xa_avl_put(" ?mpimpls", lists:reverse(Nacc), Ctx);
        false ->
            Info = al_car(Notes),
            Bs = al_nth(6, Info),
            case ((Bs =:= nil orelse Bs =:= []) orelse al_null(xa_trdyn_ab_bind_specs(Bs, Ctx0, nil))) of
                true -> xa_trdyn_rw_ab_loop(al_cdr(Notes), Ctx0, Ctx, Ppseen, al_cons(Info, Nacc));
                false ->
                    Tlow = al_nth(0, Info),
                    Nbs = xa_trdyn_rw_ab_binds(Bs, Ctx0, nil),
                    Ninfo = xa_tref_put_nth(Info, 6, Nbs, nil),
                    Ivars = al_nth(5, Info),
                    case (Ivars =:= nil orelse Ivars =:= []) of
                        true ->
                            Ident = xa_trmp_tuple_ident(al_nth(3, Info)),
                            xa_trdyn_rw_ab_loop(
                                al_cdr(Notes),
                                Ctx0,
                                xa_avl_put(("ab:" ++ xa_tr_k2(Tlow, Ident)), Nbs, Ctx),
                                Ppseen,
                                al_cons(Ninfo, Nacc)
                            );
                        false ->
                            P0 = al_car(al_nth(2, Info)),
                            Ctx1 = case (al_null(al_cdr(al_nth(2, Info))) andalso (al_car(P0) =:= k) andalso al_truthy(al_nth(7, Info))) of
                                true ->
                                    Pk = ("p:" ++ xa_tr_k2(Tlow, al_nth(1, P0))),
                                    Ph = xa_avl_get(Pk, Ctx),
                                    case (Ph =:= nil orelse Ph =:= []) of
                                        true -> Ctx;
                                        false -> xa_avl_put(Pk, xa_tref_put_nth(al_cdr(Ph), 4, Nbs, nil), Ctx)
                                    end;
                                false -> Ctx
                            end,
                            Ctx2 = case al_truthy(xa_sb_has_p(Tlow, Ppseen)) of
                                true -> Ctx1;
                                false ->
                                    Pph = xa_avl_get(("pp:" ++ Tlow), Ctx1),
                                    case (Pph =:= nil orelse Pph =:= []) of
                                        true -> Ctx1;
                                        false -> xa_avl_put(("pp:" ++ Tlow), xa_trdyn_rw_pp_recs(al_cdr(Pph), Ctx0, nil), Ctx1)
                                    end
                            end,
                            xa_trdyn_rw_ab_loop(al_cdr(Notes), Ctx0, Ctx2, xa_avl_put(Tlow, true, Ppseen), al_cons(Ninfo, Nacc))
                    end
            end
    end.

%% Parsed spec `(tlow bindings)` of a dyn nominal name, recorded by Pass A under `dyn:<name>`.
xa_trdyn_nom_info(Nm, Ctx) ->
    H = xa_avl_get(("dyn:" ++ Nm), Ctx),
    case (H =:= nil orelse H =:= []) of
        true -> [xa_trdyn_name_trait(Nm), nil];
        false -> al_cdr(H)
    end.

%% Records the parsed spec of every nominal a spec list names, for Pass B.
xa_trdyn_note_noms(Specs, Ctx) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> Ctx;
        false ->
            P = xa_trdyn_spec_parse_x(al_car(Specs), Ctx),
            xa_trdyn_note_noms(
                al_cdr(Specs),
                xa_avl_put(
                    ("dyn:" ++ xa_trdyn_nom_name(al_nth(0, P), al_nth(2, P))),
                    [al_nth(0, P), al_nth(2, P)],
                    Ctx
                )
            )
    end.

%% Effect sets a dyn nominal type carries (its effect arguments in normal form).
xa_trdyn_ty_sets(Ty) ->
    case (is_list(Ty) andalso Ty =/= []) of
        true -> xa_tref_norm_sets(al_cdr(Ty), nil, nil);
        false -> nil
    end.

%% Display of a dyn nominal type as its source spec, `(source !fs)`.
xa_trdyn_show(Ty, Ctx) ->
    Nm = xa_trdyn_ty_name(Ty),
    ("(" ++ (xa_tr_trait_disp(xa_trdyn_name_trait(Nm), Ctx) ++ (xa_trdyn_show_sets(xa_trdyn_ty_sets(Ty), "") ++ (xa_trdyn_show_binds(al_nth(1, xa_trdyn_nom_info(Nm, Ctx)), "") ++ ")")))).

%% Space-led display of `(= (A) T)` bindings.
xa_trdyn_show_binds(Bs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Acc;
        false ->
            xa_trdyn_show_binds(
                al_cdr(Bs),
                (Acc ++ (" (= (" ++ (al_car(al_car(Bs)) ++ (") " ++ (xa_tr_ty_show(al_cdr(al_car(Bs))) ++ ")")))))
            )
    end.

%% Space-led display of a list of sets.
xa_trdyn_show_sets(Sets, Acc) ->
    case (Sets =:= nil orelse Sets =:= []) of
        true -> Acc;
        false -> xa_trdyn_show_sets(al_cdr(Sets), (Acc ++ (" " ++ xa_tref_show(al_car(Sets)))))
    end.

%% Tests whether an inferred receiver type is unusable for packing: unknown, `any`, open or itself dyn.
xa_trdyn_bad_recv_p(C, Tps) ->
    case (C =:= nil orelse C =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (xa_tr_ty_key(C) =:= "any") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (not al_null(xa_trdyn_ty_name(C))) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xa_tr_ty_open_p(C, Tps)
                    end
            end
    end.

%% Variance check of a pack's effect arguments against the receiver's instance effects (Section 4.4).
xa_trdyn_chk_pack_effs(Teps, Vars, Eff, Req, Tdisp, Cshow, Spec) ->
    case ((Teps =:= nil orelse Teps =:= []) orelse
        (Eff =:= nil orelse Eff =:= []) orelse
        (al_null((is_list(Eff) andalso Eff =/= [])) andalso al_null((is_list(Req) andalso Req =/= [])))) of
        true -> true;
        false -> Var = case (is_list(Vars) andalso Vars =/= []) of
            true -> al_car(Vars);
            false -> "inv"
        end,
        E = case (is_list(Eff) andalso Eff =/= []) of
            true -> al_car(Eff);
            false -> nil
        end,
        R = case (is_list(Req) andalso Req =/= []) of
            true -> al_car(Req);
            false -> nil
        end,
        case al_truthy(xa_tref_var_ok_p(Var, E, R)) of
            true ->
                xa_trdyn_chk_pack_effs(
                    al_cdr(Teps),
                    case (is_list(Vars) andalso Vars =/= []) of
                        true -> al_cdr(Vars);
                        false -> nil
                    end,
                    case (is_list(Eff) andalso Eff =/= []) of
                        true -> al_cdr(Eff);
                        false -> nil
                    end,
                    case (is_list(Req) andalso Req =/= []) of
                        true -> al_cdr(Req);
                        false -> nil
                    end,
                    Tdisp,
                    Cshow,
                    Spec
                );
            false ->
                error(xa_tref_cat_all(
    [
        "Type error: pack-dyn: impl ",
        Tdisp,
        " for ",
        Cshow,
        " has effects ",
        xa_tref_show(E),
        " incompatible with (dyn ",
        Spec,
        ") (",
        xa_tref_var_word(Var),
        " effect parameter ",
        al_car(Teps),
        ")"
    ],
    ""
))
        end
    end.

%% Associated-type equality of a pack (Section 4.4): every binding of the spec equals the impl's own.
xa_trdyn_chk_pack_binds(Binds, Tlow, C, Tdisp, Cshow, Spec, Ctx) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> true;
        false ->
            Ident = xa_tr_ty_ident(C),
            Ab = case (Ident =:= nil orelse Ident =:= []) of
                true -> nil;
                false -> xa_avl_get(("ab:" ++ xa_tr_k2(Tlow, Ident)), Ctx)
            end,
            Hit0 = case (Ab =:= nil orelse Ab =:= []) of
                true -> nil;
                false -> xa_trdyn_bind_of(al_car(al_car(Binds)), al_cdr(Ab))
            end,
            Hit = case al_truthy(Hit0) of
                true -> Hit0;
                false -> xa_trdyn_proj_bind(al_car(al_car(Binds)), C, Ctx)
            end,
            Want = al_cdr(al_car(Binds)),
            case (al_truthy(Hit) andalso (xa_tr_ty_key(al_cdr(Hit)) =:= xa_tr_ty_key(Want))) of
                true -> xa_trdyn_chk_pack_binds(al_cdr(Binds), Tlow, C, Tdisp, Cshow, Spec, Ctx);
                false ->
                    error(xa_tref_cat_all(
    [
        "Type error: pack-dyn: impl ",
        Tdisp,
        " for ",
        Cshow,
        " binds ",
        al_car(al_car(Binds)),
        " to ",
        case al_truthy(Hit) of
            true -> xa_tr_ty_show(al_cdr(Hit));
            false -> "nothing"
        end,
        ", but (dyn ",
        Spec,
        ") requires ",
        xa_tr_ty_show(Want)
    ],
    ""
))
            end
    end.

%% Binding of an associated type at receiver `c` that no concrete `ab:` record holds directly (a parameterized
%% impl's binding, or one an object-safe supertrait's impl makes): the projection `(A c)` normalized through
%% every impl, as `(name . type)`, or nil when no impl selects it.
xa_trdyn_proj_bind(Aname, C, Ctx) ->
    Proj = [al_sym(Aname), C],
    Nt = case al_truthy(xa_trat_proj_p(Proj, Ctx)) of
        true -> xa_trat_normalize(Proj, Ctx, nil);
        false -> Proj
    end,
    case (Nt =:= Proj) of
        true -> nil;
        false -> al_cons(Aname, Nt)
    end.

%% Name of the thunk serving slot method `m` of trait `tlow` in a pack of receiver component `comp` into nominal `nm`.
%% The thunk's first parameter has the nominal's type, so the name keys on it: the plain nominal of `tlow` keeps
%% `__xat_dyn_<t>_<c>_<m>`, and any other one (a subtrait's, or one binding associated types) is prefixed as
%% `__xat_dyn__<nominal>_<t>_<c>_<m>`. z-encoded components hold no `_` and are never empty, so the forms never meet.
xa_trdyn_thunk_name(Nm, Tlow, Comp, M) ->
    Tail = (xa_tr_zenc(Tlow) ++ ("_" ++ (xa_tr_zenc(Comp) ++ ("_" ++ xa_tr_zenc(xa_tr_base_name(M)))))),
    case (Nm =:= xa_trdyn_nom_name(Tlow, nil)) of
        true -> ("__xat_dyn_" ++ Tail);
        false -> ("__xat_dyn__" ++ (xa_tr_zenc(al_sub(Nm, 5, al_len(Nm))) ++ ("_" ++ Tail)))
    end.

%% Typed thunk parameters `((p1 A1) ...)`.
xa_trdyn_thunk_ps(Tys, I, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_trdyn_thunk_ps(
                al_cdr(Tys),
                (I + 1),
                al_cons([al_sym(("__xa_dyn_p" ++ al_str(I))), al_car(Tys)], Acc)
            )
    end.

%% Builds (once per unit and nominal) and rewrites the thunk of one slot: a private `def-` taking the dyn value and
%% the method's other parameters, declaring only the method's own effects under the receiver's impl, and calling the
%% receiver's impl through a `__xa_dynself` read of slot 1. A receiver the naming contract cannot spell (`xa-tr-ty-comp`
%% nil) is refused with `xa-tr-rw-bmethod`'s diagnostic instead of reaching the name encoder. `dth:<name>` records the
%% canonical key (`xa-tr-ty-key`) of the receiver the thunk was built for: two receivers whose components meet (a `_`
%% join, or a printed-form argument against a type name) would otherwise share one thunk, which calls the first
%% receiver's impl on the second one's value, so a different key fails closed as in `xa-tr-enqueue`. Returns
%% `(name . state)`.
xa_trdyn_thunk(Ent, C, Dt, Nm, Binds, Ctx, St) ->
    Comp = xa_trmp_tuple_comp([C], nil),
    _C = case (Comp =:= nil orelse Comp =:= []) of
        true -> error(("Type error: type " ++ (xa_tr_ty_show(xa_trdyn_unmark(C)) ++ (" cannot instantiate trait " ++ xa_tr_trait_disp(al_car(Ent), Ctx)))));
        false -> true
    end,
    Name = xa_trdyn_thunk_name(Nm, al_car(Ent), Comp, al_nth(0, al_cdr(Ent))),
    Key = ("dth:" ++ Name),
    Okey = xa_tr_ty_key(C),
    Prev = xa_avl_get(Key, al_nth(0, St)),
    case ((not (Prev =:= nil orelse Prev =:= [])) andalso (al_cdr(Prev) =:= Okey)) of
        true -> al_cons(Name, St);
        false -> case (not (Prev =:= nil orelse Prev =:= [])) of
            true -> error(("Impl error: pack-dyn receivers " ++ (al_cdr(Prev) ++ (" and " ++ (Okey ++ (" both generate " ++ (Name ++ "; rename one so the generated names stay distinct")))))));
            false -> Trec = xa_trmp_trec(al_car(Ent), Ctx),
            Sigma = xa_tref_mk_sigma(xa_tref_trec_eps(Trec), xa_tref_inst_effs(al_car(Ent), [C], Ctx, 0), nil),
            Fty = xa_trdyn_method_fty(Ent, Dt, Binds, Ctx, Sigma),
            Ps = xa_trdyn_thunk_ps(al_cdr(al_nth(1, Fty)), 1, nil),
            Recv = [
                '__xa_uniq',
                nil,
                ['__xa_b_vec-ref', '__xa_dyn_d', 1],
                nil,
                [quote, ['__xa_dynself', xa_trdyn_unmark(C), Dt, C]]
            ],
            Body = [al_sym(al_nth(1, al_cdr(Ent))) | al_cons(Recv, xa_tr_binder_syms(Ps, nil))],
            Eff = al_nth(3, Fty),
            Tail = case al_truthy(xa_tref_pure_sym_p(Eff)) of
                true -> [Body];
                false -> [Eff, Body]
            end,
            F = ['defun-local' | [al_sym(Name) | [al_cons(['__xa_dyn_d', Dt], Ps) | ['->' | al_cons(al_nth(2, Fty), Tail)]]]],
            R = xa_tr_rw_def(F, xa_parse_fn_hdr(al_sym(Name), "Function error"), Ctx, St),
            S0 = al_nth(0, al_nth(1, R)),
            Old = xa_avl_get(" ?dynths", S0),
            [Name | [
    xa_avl_put(
        " ?dynths",
        al_cons(al_nth(0, R), case (Old =:= nil orelse Old =:= []) of
            true -> nil;
            false -> al_cdr(Old)
        end),
        xa_avl_put(Key, Okey, S0)
    ),
    al_nth(1, al_nth(1, R)),
    al_nth(2, al_nth(1, R))
]]
        end
    end.

%% Thunks of every slot-order method, returning `(names . state)`.
xa_trdyn_thunks(Order, C, Dt, Nm, Binds, Ctx, St, Acc) ->
    case (Order =:= nil orelse Order =:= []) of
        true -> al_cons(lists:reverse(Acc), St);
        false ->
            R = xa_trdyn_thunk(al_car(Order), C, Dt, Nm, Binds, Ctx, St),
            xa_trdyn_thunks(al_cdr(Order), C, Dt, Nm, Binds, Ctx, al_cdr(R), al_cons(al_sym(al_car(R)), Acc))
    end.

%% Every thunk definition built during Pass B, in creation order.
xa_trdyn_thunk_forms(Seen) ->
    H = xa_avl_get(" ?dynths", Seen),
    case (H =:= nil orelse H =:= []) of
        true -> nil;
        false -> lists:reverse(al_cdr(H))
    end.

%% Rewrites `(pack-dyn <nominal> e)`: types the operand with Pass B's inferencer, checks the receiver's impl, its
%% effects by variance and its associated-type bindings, builds the slot thunks and lowers to
%% `(__xa_uniq nil (__xa_b_vec '|__struct_ dyn:t| e th ...) nil '(__xa_dynpack <nominal> C))`. Inside a
%% template's check copy the operand is only typed (`__xa_dynabs`); each specialization packs concretely.
xa_trdyn_rw_pack(Args, Env, Tps, Ctx, St) ->
    Nt = xa_trdyn_nominal(al_car(Args), Ctx),
    Nm = xa_trdyn_ty_name(Nt),
    Info = xa_trdyn_nom_info(Nm, Ctx),
    Tlow = al_nth(0, Info),
    Tdisp = xa_tr_trait_disp(Tlow, Ctx),
    Re = xa_tr_rw_expr(al_nth(1, Args), Env, xa_trmp_want_clear(Tps), Ctx, St),
    C = al_nth(1, Re),
    case (al_truthy(xa_tr_abs_p(Tps)) andalso al_truthy(C) andalso al_truthy(xa_tr_ty_open_p(C, Tps))) of
        true -> _E = xa_trmp_chk_entailed(Tlow, Tdisp, [C], Tps, Ctx),
        [['__xa_uniq', nil, al_nth(0, Re), nil, [quote, ['__xa_dynabs', Nt]]], Nt, al_nth(2, Re)];
        false -> case al_truthy(xa_trdyn_erasable_p(C, al_nth(1, Info), Tlow, Tps, Ctx)) of
            true -> xa_trdyn_rw_pack_c(Nt, Nm, Info, Tlow, Tdisp, al_nth(0, Re), xa_trdyn_mark(C), Ctx, al_nth(2, Re));
            false -> case al_truthy(xa_trdyn_bad_recv_p(C, Tps)) of
                true -> error(("Type error: pack-dyn needs a statically known receiver type for trait " ++ (Tdisp ++ "; annotate the operand")));
                false -> xa_trdyn_rw_pack_c(Nt, Nm, Info, Tlow, Tdisp, al_nth(0, Re), C, Ctx, al_nth(2, Re))
            end
        end
    end.

%% Tests whether a pack receiver that mentions type variables of an unconstrained generic may pack through the one
%% generic instance of a blanket impl (`xa-trdyn-mark`): outside a template's check copy, a structured receiver whose
%% trait and every supertrait resolve through a blanket impl of its constructor with no element constraint (so no
%% impl body or effect depends on its arguments), and no associated-type binding on the dyn spec (so no slot type
%% mentions them).
xa_trdyn_erasable_p(C, Binds, Tlow, Tps, Ctx) ->
    case al_truthy(C) of
        true ->
            case (Binds =:= nil orelse Binds =:= []) of
                true ->
                    case al_null(xa_tr_abs_p(Tps)) of
                        true ->
                            case (is_list(C) andalso C =/= []) of
                                true ->
                                    case al_truthy(xa_proper_list_p(C)) of
                                        true ->
                                            case al_truthy(xa_tr_ty_open_p(C, Tps)) of
                                                true ->
                                                    case (not al_null(xa_tr_ty_head(C))) of
                                                        true ->
                                                            xa_trdyn_free_impls_p(al_cons(Tlow, xa_tr_all_supers(Tlow, Ctx)), xa_tr_ty_head(C), Ctx);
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

%% True when each trait has a blanket impl for constructor `head` whose element constraints are all empty.
xa_trdyn_free_impls_p(Tls, Head, Ctx) ->
    case (Tls =:= nil orelse Tls =:= []) of
        true -> true;
        false ->
            Pr = xa_avl_get(("p:" ++ xa_tr_k2(al_car(Tls), Head)), Ctx),
            case al_truthy(Pr) of
                true ->
                    case al_truthy(xa_trdyn_cps_free_p(al_nth(0, al_cdr(Pr)))) of
                        true ->
                            xa_trdyn_free_impls_p(al_cdr(Tls), Head, Ctx);
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when no `(tvar trait ...)` element constraint of a blanket impl names a trait or effect.
xa_trdyn_cps_free_p(Cps) ->
    case (Cps =:= nil orelse Cps =:= []) of
        true -> true;
        false -> case (al_pairp(al_car(Cps)) andalso al_null(al_cdr(al_car(Cps)))) of
            true -> xa_trdyn_cps_free_p(al_cdr(Cps));
            false -> nil
        end
    end.

%% The receiver of a free blanket impl's generic instance: every argument of the constructor application `c`
%% replaced by the marker `__xat_any`, so the instance (`xa-tr-make-spec`) keeps the impl's type variables as its
%% own header parameters instead of fixing them, and its name differs from every concrete instance.
xa_trdyn_mark(C) ->
    al_cons(al_car(C), xa_trdyn_marks(al_cdr(C), nil)).

%% One `__xat_any` marker per element of a list.
xa_trdyn_marks(Xs, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> xa_trdyn_marks(al_cdr(Xs), al_cons('__xat_any', Acc))
    end.

%% Tests whether a type is the `__xat_any` marker.
xa_trdyn_mark_p(X) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (string:lowercase(al_str(X)) =:= "__xat_any")).

%% The checker's view of a marked receiver: each `__xat_any` argument read as gradual `any` (identity otherwise).
xa_trdyn_unmark(C) ->
    case ((is_list(C) andalso C =/= []) andalso
        al_truthy(xa_proper_list_p(C)) andalso
        al_truthy(xa_trdyn_some_mark_p(al_cdr(C)))) of
        true -> al_cons(al_car(C), xa_trdyn_unmarks(al_cdr(C), nil));
        false -> C
    end.

%% Tests whether a list holds a `__xat_any` marker.
xa_trdyn_some_mark_p(Xs) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_trdyn_mark_p(al_car(Xs))) of
            true -> true;
            false -> xa_trdyn_some_mark_p(al_cdr(Xs))
        end
    end.

%% Each marker of a list replaced by `any`.
xa_trdyn_unmarks(Xs, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_trdyn_unmarks(
                al_cdr(Xs),
                al_cons(case al_truthy(xa_trdyn_mark_p(al_car(Xs))) of
                    true -> any;
                    false -> al_car(Xs)
                end, Acc)
            )
    end.

%% The receiver a blanket-impl method call dispatches on: outside a check copy, a structured receiver open in
%% `tps` whose constructor's impl of `tlow` constrains no element goes to the impl's generic instance (marked);
%% any other receiver is returned unchanged.
xa_trdyn_disp_ty(Dty, Tlow, Tps, Ctx) ->
    Pr = case ((is_list(Dty) andalso Dty =/= []) andalso
        al_truthy(xa_proper_list_p(Dty)) andalso
        al_null(xa_tr_abs_p(Tps)) andalso
        al_truthy(xa_tr_ty_open_p(Dty, Tps)) andalso
        (not al_null(xa_tr_ty_head(Dty)))) of
        true -> xa_avl_get(("p:" ++ xa_tr_k2(Tlow, xa_tr_ty_head(Dty))), Ctx);
        false -> nil
    end,
    case (al_truthy(Pr) andalso
        al_truthy(xa_trdyn_cps_free_p(al_nth(0, al_cdr(Pr)))) andalso
        (xa_list_len(al_nth(1, al_cdr(Pr))) =:= xa_list_len(al_cdr(Dty)))) of
        true -> xa_trdyn_mark(Dty);
        false -> Dty
    end.

%% Type variables of a blanket-impl template that an instance binds to the marker (its generic header parameters).
xa_trdyn_marked_vars(Tvs, Benv, Acc) ->
    case (Tvs =:= nil orelse Tvs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(begin
            H = xa_avl_get(al_car(Tvs), Benv),
            case al_truthy(H) of true -> xa_trdyn_mark_p(al_cdr(H)); false -> nil end
        end) of
            true -> xa_trdyn_marked_vars(al_cdr(Tvs), Benv, al_cons(al_car(Tvs), Acc));
            false -> xa_trdyn_marked_vars(al_cdr(Tvs), Benv, Acc)
        end
    end.

%% An instance substitution with each marker-bound type variable mapped to itself, so it stays generic.
xa_trdyn_unmark_env(Tvs, Benv) ->
    case (Tvs =:= nil orelse Tvs =:= []) of
        true -> Benv;
        false -> case al_truthy(begin
            H = xa_avl_get(al_car(Tvs), Benv),
            case al_truthy(H) of true -> xa_trdyn_mark_p(al_cdr(H)); false -> nil end
        end) of
            true -> xa_trdyn_unmark_env(al_cdr(Tvs), xa_avl_put(al_car(Tvs), al_sym(al_car(Tvs)), Benv));
            false -> xa_trdyn_unmark_env(al_cdr(Tvs), Benv)
        end
    end.

%% The concrete-receiver half of `xa-trdyn-rw-pack`.
xa_trdyn_rw_pack_c(Nt, Nm, Info, Tlow, Tdisp, E, C, Ctx, St) ->
    Cshow = xa_tr_ty_show(xa_trdyn_unmark(C)),
    Spec = al_sub(xa_trdyn_show(Nt, Ctx), 1, (al_len(xa_trdyn_show(Nt, Ctx)) - 1)),
    _Im = case al_truthy(xa_trmp_has_impl_p(Tlow, [C], Ctx, 0)) of
        true -> true;
        false -> xa_trmp_no_impl(Tdisp, [C], Ctx)
    end,
    Trec = xa_trmp_trec(Tlow, Ctx),
    Eff = xa_tref_inst_effs(Tlow, [C], Ctx, 0),
    _Ef = xa_trdyn_chk_pack_effs(
        xa_tref_trec_eps(Trec),
        xa_tref_trec_vars(Trec),
        Eff,
        xa_trdyn_ty_sets(Nt),
        Tdisp,
        Cshow,
        Spec
    ),
    _Bd = xa_trdyn_chk_pack_binds(al_nth(1, Info), Tlow, C, Tdisp, Cshow, Spec, Ctx),
    Dt = xa_trdyn_nom_type(Nm, xa_trdyn_render_all(Eff, nil)),
    Tr = xa_trdyn_thunks(xa_trdyn_slot_order(Tlow, Ctx), C, Dt, Nm, al_nth(1, Info), Ctx, St, nil),
    Vecf = ['__xa_b_vec' | [[quote, al_sym(("__struct_" ++ Nm))] | al_cons(E, al_car(Tr))]],
    [
        [
            '__xa_uniq',
            nil,
            Vecf,
            nil,
            [
                quote,
                [
                    '__xa_dynpack',
                    Nt,
                    xa_trdyn_unmark(C),
                    case al_truthy(xa_str_in_list_p("contra", xa_tref_trec_vars(Trec))) of
                        true -> nil;
                        false -> Dt
                    end
                ]
            ]
        ],
        Nt,
        al_cdr(Tr)
    ].

%% Index of a method in a slot order, or -1.
xa_trdyn_slot_of(M, Order, I) ->
    case (Order =:= nil orelse Order =:= []) of
        true -> -1;
        false -> case (al_nth(0, al_cdr(al_car(Order))) =:= M) of
            true -> I;
            false -> xa_trdyn_slot_of(M, al_cdr(Order), (I + 1))
        end
    end.

%% Tests whether a trait method call's receiver (its first argument type) is a dyn value.
xa_trdyn_recv_p(Tys) ->
    case (is_list(Tys) andalso Tys =/= []) of
        true ->
            case (not al_null(xa_trdyn_ty_name(al_car(Tys)))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_trdyn_head_p(al_car(Tys), "dyn")
            end;
        false -> nil
    end.

%% The nominal type of a dyn spec or type, accepting both Pass A's nominal and a raw `(dyn spec)` / bare spec a
%% sibling's transported template still spells in source form.
xa_trdyn_nominal(X, Ctx) ->
    case (not al_null(xa_trdyn_ty_name(X))) of
        true -> xa_trdyn_unref(X);
        false -> case (al_truthy(xa_trdyn_head_p(X, "dyn")) andalso al_pairp(al_cdr(X))) of
            true -> xa_trdyn_spec_type(al_nth(1, X), Ctx);
            false -> xa_trdyn_spec_type(X, Ctx)
        end
    end.

%% Rewrites a trait method call on a dyn receiver (Section 4.5):
%%   (let ((__xa_dyn_r d)) (funcall (__xa_uniq nil (__xa_b_vec-ref __xa_dyn_r <2+i>) nil '(__xa_dynm <nominal> <fn-type>)) __xa_dyn_r x ...))
%% the `fn` type being the slot's method at the receiver's effect arguments. Returns `(form type state)`.
xa_trdyn_rw_call(Hn, Args, Tys, Ctx, St) ->
    Nt = xa_trdyn_nominal(al_car(Tys), Ctx),
    Nm = xa_trdyn_ty_name(Nt),
    Info = xa_trdyn_nom_info(Nm, Ctx),
    Tlow = al_nth(0, Info),
    Order = xa_trdyn_slot_order(Tlow, Ctx),
    I = xa_trdyn_slot_of(Hn, Order, 0),
    _I = case (I < 0) of
        true -> error(("Type error: trait method " ++ (Hn ++ (" is not a method of (dyn " ++ (xa_tr_trait_disp(Tlow, Ctx) ++ ")")))));
        false -> true
    end,
    Ent = al_nth(I, Order),
    _Ar = case (xa_list_len(Args) =:= xa_list_len(al_nth(2, al_cdr(Ent)))) of
        true -> true;
        false -> error(("Type error: trait method " ++ (Hn ++ (" expects " ++ (al_str(xa_list_len(al_nth(2, al_cdr(Ent)))) ++ " arguments")))))
    end,
    Sigma = case (al_car(Ent) =:= Tlow) of
        true -> xa_tref_mk_sigma(xa_tref_trec_eps(xa_trmp_trec(Tlow, Ctx)), xa_trdyn_ty_sets(Nt), nil);
        false -> nil
    end,
    Fty = xa_trdyn_method_fty(Ent, Nt, al_nth(1, Info), Ctx, Sigma),
    Callee = ['__xa_uniq', nil, ['__xa_b_vec-ref', '__xa_dyn_r', (I + 2)], nil, [quote, ['__xa_dynm', Nt, Fty]]],
    [
        ['let', [['__xa_dyn_r', al_car(Args)]], [funcall | [Callee | al_cons('__xa_dyn_r', al_cdr(Args))]]],
        al_nth(2, Fty),
        St
    ].

%% Types a nullary variant of a generic ADT at its expected type (Wave-T20): the checker gives `(LNil)` the type
%% `(LSeq any)`, which no dyn element or claiming type parameter accepts, so a call `(C)` whose expected type is
%% `(Owner T ...)` mentioning a dyn nominal or an open type variable is wrapped in
%% `(__xa_uniq nil (C) nil '(__xa_dynnull (Owner T ...)))`. Sound because a nullary variant holds no value, so it
%% inhabits every instance. Otherwise returns the plain call's `(form type state)` built from the rewritten
%% arguments `r0`.
xa_trdyn_null_wrap(Hn, R0, E, Env, Tps, Ctx) ->
    R = [
        al_cons(al_car(E), al_nth(0, R0)),
        xa_tr_call_ty(Hn, al_nth(1, R0), al_nth(0, R0), Tps, Ctx),
        al_nth(2, R0)
    ],
    Vf = case (al_pairp(al_cdr(E)) orelse al_truthy(xa_tr_env_has_p(Hn, Env))) of
        true -> nil;
        false -> xa_avl_get(("vf:" ++ Hn), Ctx)
    end,
    W = case (Vf =:= nil orelse Vf =:= []) of
        true -> nil;
        false -> xa_trmp_unopt(xa_trmp_want_get(Tps))
    end,
    case (al_truthy(Vf) andalso
        al_null(al_cdr(al_cdr(al_cdr(Vf)))) andalso
        al_pairp(al_car(al_cdr(al_cdr(Vf)))) andalso
        (is_list(W) andalso W =/= []) andalso
        is_atom(al_car(W)) andalso
        (string:lowercase(al_str(al_car(W))) =:= al_car(al_cdr(Vf))) andalso
        (xa_list_len(al_cdr(W)) =:= xa_list_len(al_car(al_cdr(al_cdr(Vf))))) andalso
        al_null(xa_trdyn_mentions_p([W], "__xat_w")) andalso
        al_null(xa_trat_has_proj_p(W, Ctx)) andalso
        (al_truthy(xa_tr_ty_open_p(W, Tps)) orelse al_truthy(xa_trdyn_has_nom_p([W])))) of
        true -> [['__xa_uniq', nil, al_nth(0, R), nil, [quote, ['__xa_dynnull', W]]], W, al_nth(2, R)];
        false -> R
    end.

%% The dyn marker spec `(__xa_dynpack ...)` / `(__xa_dynm ...)` / `(__xa_dynself ...)` / `(__xa_dynabs ...)` /
%% `(__xa_dynnull ...)` of a 4-slot `__xa_uniq` argument list `(nil X nil 'spec)`, or nil.
xa_trdyn_mspec(Args) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_null(al_car(Args)) andalso
        al_pairp(al_cdr(Args)) andalso
        al_pairp(al_cdr(al_cdr(Args))) andalso
        al_null(al_nth(2, Args)) andalso
        al_pairp(al_cdr(al_cdr(al_cdr(Args)))) andalso
        al_null(al_cdr(al_cdr(al_cdr(al_cdr(Args)))))) of
        true ->
            Q = al_nth(3, Args),
            case (al_truthy(xa_trdyn_head_p(Q, "quote")) andalso
                al_pairp(al_cdr(Q)) andalso
                al_pairp(al_nth(1, Q)) andalso
                is_atom(al_car(al_nth(1, Q))) andalso
                (not al_null(al_car(al_nth(1, Q)))) andalso
                al_truthy(xa_str_in(
                    string:lowercase(al_str(al_car(al_nth(1, Q)))),
                    "__xa_dynpack",
                    "__xa_dynm",
                    "__xa_dynself",
                    "__xa_dynabs",
                    "__xa_dynnull"
                ))) of
                true -> al_nth(1, Q);
                false -> nil
            end;
        false -> nil
    end.

%% Lowercase kind of a marker spec (`"__xa_dynm"`, ...).
xa_trdyn_mkind(Spec) ->
    string:lowercase(al_str(al_car(Spec))).

%% Pass B's local type of a dyn marker form (the form itself is already lowered): the packed nominal, the slot's
%% `fn` type, the receiver type of a `__xa_dynself` read (its marked dispatch type when it records one), the abstract
%% nominal, or a nullary variant's expected type.
xa_trdyn_rw_marker(Hd, Args, St) ->
    Spec = xa_trdyn_mspec(Args),
    K = xa_trdyn_mkind(Spec),
    [
        al_cons(Hd, Args),
        case (K =:= "__xa_dynabs") of
            true -> al_nth(1, Spec);
            false -> case (K =:= "__xa_dynm") of
                true -> al_nth(2, Spec);
                false -> case ((K =:= "__xa_dynself") andalso al_pairp(al_cdr(al_cdr(al_cdr(Spec))))) of
                    true -> al_nth(3, Spec);
                    false -> al_nth(1, Spec)
                end
            end
        end,
        St
    ].

%% Checker raw-type evaluation of a quoted type.
xa_trdyn_raw(Rawt, State) ->
    xa_gtyp_raw_eval(Rawt, al_at(State, 7), al_at(State, 3), nil).

%% Types a dyn marker in the generic checker (Section 4.5): the receiver of a pack is checked against `C` like
%% an argument (Pass B's inference is re-checked, never trusted) and the pack has its nominal type; a slot read
%% checks the dyn value against the marker's nominal and has the slot's `fn` type; a `__xa_dynself` read checks
%% the thunk's dyn parameter and has the receiver type; the wrapped vector operation itself is never evaluated.
xa_trdyn_eval_marker(Args, Env, Kstk, State, Dyn) ->
    Spec = xa_trdyn_mspec(Args),
    K = xa_trdyn_mkind(Spec),
    Rhs = al_nth(1, Args),
    case (K =:= "__xa_dynpack") of
        true -> xa_trdyn_eval_pack(Spec, Rhs, Env, Kstk, State, Dyn);
        false -> case (K =:= "__xa_dynnull") of
            true -> xa_trdyn_eval_null(Spec, Rhs, Env, Kstk, State, Dyn);
            false -> case (K =:= "__xa_dynm") of
                true -> xa_gtyp_cont(
                    xa_trdyn_raw(al_nth(2, Spec), State),
                    Env,
                    Kstk,
                    State,
                    xa_trdyn_chk_recv(al_nth(1, Rhs), xa_trdyn_raw(al_nth(1, Spec), State), Env, State, Dyn)
                );
                false -> case (K =:= "__xa_dynself") of
                    true -> xa_gtyp_cont(
                        xa_trdyn_raw(al_nth(1, Spec), State),
                        Env,
                        Kstk,
                        State,
                        xa_trdyn_chk_recv(al_nth(1, Rhs), xa_trdyn_raw(al_nth(2, Spec), State), Env, State, Dyn)
                    );
                    false -> xa_gtyp_cont(
                        xa_trdyn_raw(al_nth(1, Spec), State),
                        Env,
                        Kstk,
                        State,
                        al_cdr(xa_gtyp_eval(Rhs, Env, nil, State, Dyn))
                    )
                end
            end
        end
    end.

%% A pack in the checker: the receiver is checked against `C` in check mode (a possibly-`nil` or `any` operand is
%% refused exactly as at a typed return), and the impl's own dyn type (its instance effects) must flow into the
%% packed nominal through the metadata struct's effect variance (re-checking Pass B's variance check whenever the
%% checker can express it: it has no contravariance, so a trait with a contravariant parameter records no impl
%% type); the result is the packed nominal.
xa_trdyn_eval_pack(Spec, Rhs, Env, Kstk, State, Dyn) ->
    Nt = xa_trdyn_raw(al_nth(1, Spec), State),
    D1 = xa_gtyp_chk_loop([[al_nth(2, Rhs), Env, xa_trdyn_raw(al_nth(2, Spec), State)]], State, Dyn),
    Dt = case al_null(xa_nth_safe(3, Spec)) of
        true -> Nt;
        false -> xa_trdyn_raw(al_nth(3, Spec), State)
    end,
    Ur = xa_gtyp_unify_one(Dt, Nt, D1),
    case al_truthy(al_car(Ur)) of
        true -> xa_gtyp_cont(Nt, Env, Kstk, State, al_cdr(Ur));
        false -> error(("Type error in " ++ (al_at(State, 0) ++ (": pack-dyn: the receiver's dyn type " ++ (xa_gtyp_fmt_eval(Dt, al_car(D1), nil) ++ (" does not flow into " ++ xa_gtyp_fmt_eval(Nt, al_car(D1), nil)))))))
    end.

%% A `__xa_dynnull` marker in the checker: the call is typed as usual, then re-checked to be an unshadowed nullary
%% variant of the ADT the recorded type applies (`xa-trdyn-null-ok-p`); only then does it take the recorded type,
%% so a marker on anything else keeps the call's own type and the ordinary checks apply.
xa_trdyn_eval_null(Spec, Rhs, Env, Kstk, State, Dyn) ->
    R = xa_gtyp_eval(Rhs, Env, nil, State, Dyn),
    Dt = xa_trdyn_raw(al_nth(1, Spec), State),
    Ct = xa_gtyp_deref(al_car(R), al_car(al_cdr(R))),
    xa_gtyp_cont(
        case al_truthy(xa_trdyn_null_ok_p(Rhs, Ct, Dt, Env, State)) of
            true -> Dt;
            false -> al_car(R)
        end,
        Env,
        Kstk,
        State,
        al_cdr(R)
    ).

%% Tests whether `rhs` is a call `(C)`, `C` not lexically bound, whose checker type `ct` and the recorded type `dt`
%% are instances of one ADT and whose callee is that ADT's generated nullary constructor: no parameters and the
%% single body form `(__xa_vec_lit k)` (a tag-only vector no source can spell), `k` a tag of the same ADT. A user
%% definition replacing the constructor's name never matches. With no local body for `C` (none, or the body-less record
%% of an extern), a sibling unit's constructor qualifies when its interface stub carried that generated body
%% (`" ?xnull:<C>"`, `xa-xif-record-xnull`).
xa_trdyn_null_ok_p(Rhs, Ct, Dt, Env, State) ->
    Tname = case ((is_list(Dt) andalso Dt =/= []) andalso
        (al_car(Dt) =:= "g") andalso
        al_pairp(al_cdr(Dt)) andalso
        is_list(al_nth(1, Dt))) of
        true -> al_nth(1, Dt);
        false -> nil
    end,
    case al_truthy(Tname) of
        true ->
            case (is_list(Rhs) andalso Rhs =/= []) of
                true ->
                    case is_atom(al_car(Rhs)) of
                        true ->
                            case (not al_null(al_car(Rhs))) of
                                true ->
                                    case al_null(al_cdr(Rhs)) of
                                        true ->
                                            case al_null(xa_avl_get(al_str(al_car(Rhs)), al_car(Env))) of
                                                true ->
                                                    case ((Ct =:= ("struct:" ++ Tname)) orelse
                                                        ((is_list(Ct) andalso Ct =/= []) andalso (al_car(Ct) =:= "g") andalso (al_nth(1, Ct) =:= Tname))) of
                                                        true ->
                                                            begin
                                                                Frec = case al_null(al_at(State, 1)) of
                                                                    true -> nil;
                                                                    false -> maps:get(al_str(al_car(Rhs)), al_at(State, 1), nil)
                                                                end,
                                                                case ((Frec =:= nil orelse Frec =:= []) orelse
                                                                    ((is_list(Frec) andalso Frec =/= []) andalso
                                                                        (xa_list_len(Frec) =:= 4) andalso
                                                                        al_null(al_nth(3, Frec)))) of
                                                                    true -> xa_trdyn_null_xctor_p(al_str(al_car(Rhs)), Tname, al_at(State, 3));
                                                                    false -> xa_trdyn_null_ctor_p(Frec, Tname, al_at(State, 3))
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
            end;
        false -> nil
    end.

%% Tests whether a sibling interface proved `nm` a generated nullary constructor whose tag belongs to ADT `tname`.
xa_trdyn_null_xctor_p(Nm, Tname, St0) ->
    K = xa_sb_get_val((" ?xnull:" ++ string:lowercase(Nm)), St0),
    (is_number(K) andalso (xa_sb_get_val(("datatag:" ++ al_str(K)), St0) =:= ("struct:" ++ Tname))).

%% Tests whether a function record `(idx n params body)` is a generated nullary constructor of ADT `tname`.
xa_trdyn_null_ctor_p(Frec, Tname, St0) ->
    B = case ((is_list(Frec) andalso Frec =/= []) andalso
        (xa_list_len(Frec) =:= 4) andalso
        al_null(al_nth(2, Frec)) andalso
        al_pairp(al_nth(3, Frec)) andalso
        al_null(al_cdr(al_nth(3, Frec)))) of
        true -> al_car(al_nth(3, Frec));
        false -> nil
    end,
    ((is_list(B) andalso B =/= []) andalso
        is_atom(al_car(B)) andalso
        (al_str(al_car(B)) =:= "__xa_vec_lit") andalso
        al_pairp(al_cdr(B)) andalso
        al_null(al_cdr(al_cdr(B))) andalso
        is_number(al_nth(1, B)) andalso
        (not is_float(al_nth(1, B))) andalso
        (xa_sb_get_val(("datatag:" ++ al_str(al_nth(1, B))), St0) =:= ("struct:" ++ Tname))).

%% Checks a marker's receiver expression against the type the marker records, like an argument against a
%% parameter: its static type must unify with the expected one (an unknown type is absorbed). Returns the state.
xa_trdyn_chk_recv(E, Exp, Env, State, Dyn) ->
    R = xa_gtyp_eval(E, Env, nil, State, Dyn),
    Ur = xa_gtyp_unify_one(al_car(R), Exp, al_cdr(R)),
    case al_truthy(al_car(Ur)) of
        true -> al_cdr(Ur);
        false -> error(("Type error in " ++ (al_at(State, 0) ++ (": expected " ++ (xa_gtyp_fmt_eval(Exp, al_car(al_cdr(R)), nil) ++ (", got " ++ xa_gtyp_fmt_eval(al_car(R), al_car(al_cdr(R)), nil)))))))
    end.

%% Dyn nominal name of a checker type (`"struct: dyn:t"` or `("g" " dyn:t" ...)`), or nil.
xa_trdyn_cty_name(T0) ->
    case (is_list(T0) andalso
        (al_len(T0) > 12) andalso
        (al_sub(T0, 0, 7) =:= "struct:") andalso
        al_truthy(xa_trdyn_name_p(al_sub(T0, 7, al_len(T0))))) of
        true -> al_sub(T0, 7, al_len(T0));
        false -> case ((is_list(T0) andalso T0 =/= []) andalso
            (al_car(T0) =:= "g") andalso
            al_pairp(al_cdr(T0)) andalso
            al_truthy(xa_trdyn_name_p(al_nth(1, T0)))) of
            true -> al_nth(1, T0);
            false -> nil
        end
    end.

%% Dyn nominal name inside a checker type, looking through closed unions `("or" (m ...))`, join unions
%% `("ja" (m ...))`, two-sided joins `("u" a b)` and optionals `("?" t)` (bounded walk), or nil.
xa_trdyn_cty_find(Stk, N) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (N > 256)) of
        true -> nil;
        false -> case (not al_null(xa_trdyn_cty_name(al_car(Stk)))) of
            true -> xa_trdyn_cty_name(al_car(Stk));
            false -> case (al_pairp(al_car(Stk)) andalso
                al_truthy(xa_str_in(al_car(al_car(Stk)), "or", "ja")) andalso
                al_pairp(al_cdr(al_car(Stk))) andalso
                al_pairp(al_nth(1, al_car(Stk)))) of
                true -> xa_trdyn_cty_find(xa_append_fast(al_nth(1, al_car(Stk)), al_cdr(Stk)), (N + 1));
                false -> case (al_pairp(al_car(Stk)) andalso al_truthy(xa_str_in(al_car(al_car(Stk)), "u", "?"))) of
                    true -> xa_trdyn_cty_find(xa_append_fast(al_cdr(al_car(Stk)), al_cdr(Stk)), (N + 1));
                    false -> xa_trdyn_cty_find(al_cdr(Stk), (N + 1))
                end
            end
        end
    end.

%% Opacity (Section 4.4): fails when a vector read, write or comparison receives a dyn value.
xa_trdyn_opaque_chk(Hn, T0, State) ->
    Nm = xa_trdyn_cty_find([T0], 0),
    case (Nm =:= nil orelse Nm =:= []) of
        true -> true;
        false -> error(("Type error in " ++ (al_at(State, 0) ++ (": dyn values are opaque; call a trait method of " ++ xa_trdyn_name_trait(Nm)))))
    end.

%% Opacity over a builtin call (Section 4.4, Decision B11): structural readers, comparisons and hashing reject a
%% dyn value in any argument, keyed collection operations in their target or key position, and a `map` literal
%% in a key position; storing a dyn value (a list or vector element, a map value) and passing it stay legal.
xa_trdyn_bi_opaque(Hn, ArgVals, State, Dyn) ->
    case al_truthy(xa_str_in(
        Hn,
        "at",
        "vec-ref",
        "elt",
        "nth",
        "len",
        "vec-len",
        "length",
        "equal",
        "eq",
        "=",
        "hash",
        "vec->list",
        "vec-slice",
        "vec-sub",
        "vec-append",
        "vec-take",
        "vec-drop",
        "vec-tail",
        "vec-copy",
        "vec-concat",
        "pvec-ref",
        "pvec-get",
        "pvec-get-or",
        "pvec-len",
        "slice",
        "sub",
        "car",
        "cdr",
        "first",
        "rest",
        "reverse",
        "string-length",
        "aref"
    )) of
        true -> xa_trdyn_opaque_args(Hn, ArgVals, State, Dyn, 0, 1000);
        false -> case al_truthy(xa_str_in(
            Hn,
            "put",
            "get",
            "get-or",
            "map-get",
            "map-get-or",
            "map-put",
            "has",
            "map-has",
            "del",
            "map-del",
            "vec-set",
            "vec-get-or"
        )) of
            true -> xa_trdyn_opaque_args(Hn, ArgVals, State, Dyn, 0, 2);
            false -> case al_truthy(xa_str_in(Hn, "vec-push", "pvec-push", "pvec-set")) of
                true -> xa_trdyn_opaque_args(Hn, ArgVals, State, Dyn, 0, 1);
                false -> case (Hn =:= "pmap-vec") of
                    true -> case ((is_list(ArgVals) andalso ArgVals =/= []) andalso al_pairp(al_cdr(ArgVals))) of
                        true -> xa_trdyn_opaque_chk(Hn, xa_gtyp_deref_raw(al_nth(1, ArgVals), al_car(Dyn)), State);
                        false -> true
                    end;
                    false -> case (Hn =:= "pfold") of
                        true -> case ((is_list(ArgVals) andalso ArgVals =/= []) andalso
                            al_pairp(al_cdr(ArgVals)) andalso
                            al_pairp(al_cdr(al_cdr(ArgVals))) andalso
                            al_pairp(al_cdr(al_cdr(al_cdr(ArgVals))))) of
                            true -> xa_trdyn_opaque_chk(Hn, xa_gtyp_deref_raw(al_nth(3, ArgVals), al_car(Dyn)), State);
                            false -> true
                        end;
                        false -> case (Hn =:= "map") of
                            true -> xa_trdyn_opaque_keys(Hn, ArgVals, State, Dyn);
                            false -> true
                        end
                    end
                end
            end
        end
    end.

%% Opacity check of argument positions `i` up to (not including) `lim`.
xa_trdyn_opaque_args(Hn, Vals, State, Dyn, I, Lim) ->
    case (al_null((is_list(Vals) andalso Vals =/= [])) orelse (I >= Lim)) of
        true -> true;
        false -> _C = xa_trdyn_opaque_chk(Hn, xa_gtyp_deref_raw(al_car(Vals), al_car(Dyn)), State),
        xa_trdyn_opaque_args(Hn, al_cdr(Vals), State, Dyn, (I + 1), Lim)
    end.

%% Opacity check of the key positions (even indices) of a `map` literal.
xa_trdyn_opaque_keys(Hn, Vals, State, Dyn) ->
    case al_null((is_list(Vals) andalso Vals =/= [])) of
        true -> true;
        false -> _C = xa_trdyn_opaque_chk(Hn, xa_gtyp_deref_raw(al_car(Vals), al_car(Dyn)), State),
        xa_trdyn_opaque_keys(
            Hn,
            case al_pairp(al_cdr(Vals)) of
                true -> al_cdr(al_cdr(Vals));
                false -> nil
            end,
            State,
            Dyn
        )
    end.

%% `equal` / `eq` over two argument types: fails on a dyn operand, else answers the builtin's `bool`.
xa_trdyn_eq_chk(ArgVals, State, Res) ->
    _A = xa_trdyn_opaque_chk("equal", al_car(ArgVals), State),
    _B = xa_trdyn_opaque_chk("equal", al_nth(1, ArgVals), State),
    Res.

%% Tests whether an escaping function is a dyn thunk (Section 4.5): taken only by a pack, effect-tracked through
%% the dyn type, so it needs no `!dyn`; an effectful one still sets the module's escape flag.
xa_trdyn_thunk_fn_p(Nm) ->
    (is_list(Nm) andalso (al_len(Nm) > 10) andalso (al_sub(Nm, 0, 10) =:= "__xat_dyn_")).

%% Escaping functions minus the dyn thunks: a pack does not inherit its thunks' effects (each dyn call is
%% charged them through the dyn type instead).
xa_trdyn_drop_thunks(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_trdyn_thunk_fn_p(al_car(Xs))) of
            true -> xa_trdyn_drop_thunks(al_cdr(Xs), Acc);
            false -> xa_trdyn_drop_thunks(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% The dyn thunks among escaping function names.
xa_trdyn_keep_thunks(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_trdyn_thunk_fn_p(al_car(Xs))) of
            true -> xa_trdyn_keep_thunks(al_cdr(Xs), al_cons(al_car(Xs), Acc));
            false -> xa_trdyn_keep_thunks(al_cdr(Xs), Acc)
        end
    end.

%% Tests whether a dynamic call target is a `__xa_dynm` slot read (an effect-tracked call charged the method's
%% effects by the checker, never a pure indirect call).
xa_trdyn_dynm_callee_p(E) ->
    ((is_list(E) andalso E =/= []) andalso
        is_atom(al_car(E)) andalso
        (al_str(al_car(E)) =:= "__xa_uniq") andalso
        (not al_null(xa_trdyn_mspec(al_cdr(E)))) andalso
        (xa_trdyn_mkind(xa_trdyn_mspec(al_cdr(E))) =:= "__xa_dynm")).

%% A sibling's signature stub with every dyn type rewritten to this unit's nominal, as `(stub . mod)`: the trait
%% comes from the sibling's seeded metadata, and a nominal this unit has not declared itself gets its
%% metadata-only struct registered here (the struct is never published, so each importer synthesizes its own;
%% layout and slot order depend only on the trait, so values cross units unchanged).
xa_trdyn_stub_fix(Stub, Ifm, Mod) ->
    case al_null(xa_trdyn_collect([Stub], nil, all)) of
        true -> al_cons(Stub, Mod);
        false ->
            Ctx = xa_tr_seed_ctx(Ifm, nil),
            Specs = xa_trdyn_collect([Stub], nil, Ctx),
            al_cons(xa_trdyn_rw(Stub, Ctx), xa_trdyn_reg_structs(Specs, Ctx, Mod))
    end.

%% Registers the metadata-only struct of each spec's nominal unless the module's type table already has it.
xa_trdyn_reg_structs(Specs, Ctx, Mod) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> Mod;
        false ->
            P = xa_trdyn_spec_parse_x(al_car(Specs), Ctx),
            Nm = xa_trdyn_nom_name(al_nth(0, P), al_nth(2, P)),
            Tt = xa_cmod_typtbl(Mod),
            St = case (Tt =:= nil orelse Tt =:= []) of
                true -> nil;
                false -> al_car(al_cdr(Tt))
            end,
            Have = xa_sb_get_val(("struct:" ++ Nm), St),
            xa_trdyn_reg_structs(
                al_cdr(Specs),
                Ctx,
                case al_truthy(Have) of
                    true -> Mod;
                    false -> xa_scan_pre_struct_meta(xa_trdyn_struct_meta(al_nth(0, P), al_nth(2, P), Nm, Ctx), Mod)
                end
            )
    end.

%% Rewrites the dyn types that expanding a sibling's type aliases exposed (Pass A ran before the seeded aliases
%% were expanded), prepending the metadata struct of every nominal the unit did not already declare.
xa_trdyn_post_alias(Forms, Ctx) ->
    Specs = case (Ctx =:= nil orelse Ctx =:= []) of
        true -> nil;
        false -> xa_trdyn_collect([Forms], nil, Ctx)
    end,
    case (Specs =:= nil orelse Specs =:= []) of
        true -> Forms;
        false ->
            Mr = xa_trdyn_metas(lists:reverse(Specs), Ctx, xa_trdyn_declared(Forms, nil), nil),
            xa_append_fast(al_cdr(Mr), xa_trdyn_rw(Forms, Ctx))
    end.

%% Names of the dyn metadata structs a form list already declares, as an AVL set.
xa_trdyn_declared(Forms, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false -> case (al_truthy(xa_trdyn_head_p(al_car(Forms), "__xa_struct_meta")) andalso
            al_truthy(xa_trdyn_name_p(xa_nth_safe(1, al_car(Forms))))) of
            true -> xa_trdyn_declared(al_cdr(Forms), xa_avl_put(al_nth(1, al_car(Forms)), true, Acc));
            false -> xa_trdyn_declared(al_cdr(Forms), Acc)
        end
    end.

%% A published signature with every dyn type's effect arguments in normal form (sorted, de-duplicated capability
%% lists, `!pure` written explicitly), so equal dyn types print identically in XIF1 (Section 9.1).
xa_trdyn_canon(X) ->
    case al_null((is_list(X) andalso X =/= [])) of
        true -> X;
        false -> case al_truthy(xa_trdyn_head_p(X, "quote")) of
            true -> X;
            false -> case (al_truthy(xa_trdyn_head_p(X, "dyn")) andalso
                al_pairp(al_cdr(X)) andalso
                al_null(al_cdr(al_cdr(X))) andalso
                al_pairp(al_nth(1, X)) andalso
                is_atom(al_car(al_nth(1, X)))) of
                true -> [al_car(X), al_cons(al_car(al_nth(1, X)), xa_trdyn_canon_args(al_cdr(al_nth(1, X)), nil))];
                false -> xa_trdyn_canon_elems(X, nil)
            end
        end
    end.

%% `xa-trdyn-canon` over each element of a list.
xa_trdyn_canon_elems(Xs, Acc) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_trdyn_canon_elems(al_cdr(Xs), al_cons(xa_trdyn_canon1(al_car(Xs)), Acc));
        false -> xa_rev_prepend(Acc, Xs)
    end.

%% Indirection keeping `xa-trdyn-canon` free of non-tail direct self-recursion.
xa_trdyn_canon1(X) ->
    xa_trdyn_canon(X).

%% Normal-form effect arguments of a dyn spec (bindings kept as written).
xa_trdyn_canon_args(Xs, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_tref_effarg_p(al_car(Xs))) of
            true -> xa_trdyn_canon_args(
                al_cdr(Xs),
                al_cons(begin
                    N = xa_tref_norm(al_car(Xs), nil),
                    case (N =:= nil orelse N =:= []) of
                        true -> '!pure';
                        false -> xa_tref_render(N)
                    end
                end, Acc)
            );
            false -> xa_trdyn_canon_args(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Fails on a `(: x (dyn T))` type pattern: a dyn value's effect arguments are erased at run time, so no runtime
%% test can tell `(dyn (T !io))` from `(dyn (T !pure))`; dispatch through a trait method instead.
xa_trdyn_pat_untestable(Nm) ->
    error(("Match error: type pattern cannot test (dyn " ++ (xa_trdyn_name_trait(Nm) ++ "); call a trait method instead"))).

%% Tests whether a typed-match pattern member would take a dyn scrutinee member apart as a vector (Section 4.4
%% opacity): a `vec` / `tuple` pattern against a dyn member.
xa_trdyn_mty_opaque_p(Tm, M) ->
    case (not al_null(xa_trdyn_cty_find([M], 0))) of
        true ->
            case case is_list(Tm) of true -> xa_str_in(Tm, "vec", "tuple", "vector"); false -> nil end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (is_list(Tm) andalso Tm =/= []) of
                        true ->
                            case (al_car(Tm) =:= "g") of
                                true ->
                                    xa_str_in(al_nth(1, Tm), "vec", "tuple", "vector");
                                false -> nil
                            end;
                        false -> nil
                    end
            end;
        false -> nil
    end.

%% Trait of the dyn nominal inside a checker member, for diagnostics.
xa_trdyn_mty_trait(M) ->
    Nm = xa_trdyn_cty_find([M], 0),
    case (Nm =:= nil orelse Nm =:= []) of
        true -> "?";
        false -> xa_trdyn_name_trait(Nm)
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

