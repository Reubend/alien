% [Alien pure view (erlang) | 114 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_trxu_tdef_name/2, xa_trxu_tdef_name_p/1, xa_trxu_pimpl_head_p/1, xa_trxu_tdef_head_p/1, xa_trxu_seed_vfields/3, xa_trxu_note_vfields/4, xa_trxu_meta_vdecls/3, xa_trxu_zip_fields/3, xa_trxu_meta_p/1, xa_trxu_own_traits/2, xa_trxu_pass_a_post/2, xa_trxu_tdef_traits/4, xa_trxu_tdef_methods/5, xa_trxu_tdef_def/4, xa_trxu_drop_tdefs/2, xa_trxu_has_tdefs_p/1, xa_trxu_strip_tdefs/1, xa_trxu_maybe_form_p/2, xa_trxu_any_dmethod_p/1, xa_trxu_spec_table/2, xa_trxu_local_pimpls/3, xa_trxu_pp_recs/3, xa_trxu_p_rec/4, xa_trxu_pub_ivars/2, xa_trxu_pick_defs/3, xa_trxu_bimpl_names/4, xa_trxu_roots_closure/4, xa_trxu_group_links/3, xa_trxu_group_frees/3, xa_trxu_plan_pimpls/8, xa_trxu_refusal/1, xa_trxu_plan_tdefs/7, xa_trxu_plan_xu/6, xa_trxu_seed_tdef/2, xa_trxu_inherit_x/9, xa_trxu_fwd_mrec/2, xa_trxu_param_syms/2, xa_trxu_tdef_known_p/3, xa_trxu_norm_recs/2, xa_trxu_norm_defs/4, xa_trxu_seed_b/2, xa_trxu_owners/3, xa_trxu_seed_pimpl/2, xa_trxu_seed_p1/4, xa_trxu_sym_list_p/1, xa_trxu_seed_pp/3, xa_trxu_find_old_pimpl/3, xa_trxu_seed_pp_old/3, xa_trxu_split_pp/4, xa_trxu_pimpl_refusal/3, xa_trxu_refused/3, xa_trxu_gen_owner/2, xa_trxu_tname_p/1, xa_trxu_comp_p/1, xa_trxu_comp_loop/3, xa_trxu_owner_p/1, xa_trxu_ivars_p/2, xa_trxu_strs_p/1, xa_trxu_targets_p/1, xa_trxu_bdef_p/2, xa_trxu_bdefs_p/3, xa_trxu_links_p/2, xa_trxu_valid_meta_p/1, xa_trxu_meth_p/1, xa_trxu_iface_inh/3, xa_trxu_inh_walk/4, xa_trxu_find_trait_meta/2, xa_trxu_tdef_methods_of/3, xa_trxu_xinh_stubs/4, xa_trxu_xinh_sigma/2, xa_trxu_impl_sigma/2, xa_trxu_xinh_loop/9, xa_trxu_xinh_stub/5, xa_trxu_stub_params/5, xa_trxu_subst/3, xa_trxu_subst1/3, xa_trxu_bind_of/2, xa_trxu_metas_inh/4, xa_trxu_meta_inh/3, xa_trxu_defaulted_of/3, xa_trxu_form_defaults/2, xa_trxu_mangled_pfx/1, xa_trxu_add_inh/4, xa_trxu_gid_ctx/4, xa_trxu_gid/4, xa_trxu_gen_list/5, xa_trxu_gen_set/2, xa_trxu_ref_map/3, xa_trxu_mentions/3, xa_trxu_reach/3, xa_trxu_push_new/3, xa_trxu_group_loop/4, xa_trxu_all_gen/2, xa_trxu_scc_members/5, xa_trxu_group_put/2, xa_trxu_order/1, xa_trxu_order_keys/3, xa_trxu_anon/3, xa_trxu_replace/5, xa_trxu_delim_p/2, xa_trxu_group_text/4, xa_trxu_index_refs/3, xa_trxu_group_assign/4, xa_trxu_tnames_p/1, xa_trxu_ivars_in_p/2, xa_trxu_targets_comp/3, xa_trxu_pimpl_shape_ok_p/3, xa_trxu_pub_recs/4, xa_trxu_chk_pub_link/3, xa_trxu_seed_sigs/3, xa_trxu_seed_sig/4, xa_trxu_stub_sig/2, xa_trxu_plain_hdr_p/1, xa_trxu_xf_ty/4]).

%% Name of the template one default method of a trait is published under: the shared naming contract's z-encoded
%% trait and method base name, in the reserved `__xat_` namespace no source definition can take.
xa_trxu_tdef_name(Tlow, M) ->
    ("__xat_tdef_" ++ (xa_tr_zenc(Tlow) ++ ("_" ++ xa_tr_zenc(xa_tr_base_name(string:lowercase(M)))))).

%% Tests whether a lowered name is a default-method template.
xa_trxu_tdef_name_p(Nm) ->
    (is_list(Nm) andalso (al_len(Nm) > 11) andalso (al_sub(Nm, 0, 11) =:= "__xat_tdef_")).

%% Tests whether a head names a parameterized-impl transport record or its refusal.
xa_trxu_pimpl_head_p(H) ->
    xa_str_in(H, "__xa_pimpl_meta", "__xa_pimpl_none").

%% Tests whether a head names a default-method transport record or its refusal.
xa_trxu_tdef_head_p(H) ->
    xa_str_in(H, "__xa_tdef_meta", "__xa_tdef_none").

%% Records the variant field types of a sibling ADT from its `__xa_data_meta` (`vf:` entries, as a local `data`
%% declaration does): slot 3 names each variant's fields, slot 6 keeps their raw types under the slot 5 type
%% parameters. Pass B then types a sibling's variant arguments and wraps its nullary `(C)` at an expected instance
%% (`xa-trdyn-null-wrap`); the checker still proves the callee a generated constructor. No `acc:` entry is added: a
%% sibling accessor's result is instantiated from its interface stub (`xa-trxu-xf-ty`), never read as an open `a`.
xa_trxu_seed_vfields(F, Tlow, Ctx) ->
    Vs = xa_nth_safe(3, F),
    Raws = xa_nth_safe(6, F),
    Tps = xa_nth_safe(5, F),
    case (al_null((is_list(Vs) andalso Vs =/= [])) orelse
        al_null((is_list(Raws) andalso Raws =/= [])) orelse
        al_null(xa_asm_proper_list_p(Tps)) orelse
        al_null(xa_trxu_strs_p(Tps))) of
        true -> Ctx;
        false -> xa_trxu_note_vfields(Tlow, xa_trxu_meta_vdecls(Vs, Raws, nil), xa_tr_low_list(Tps, nil), Ctx)
    end.

%% `vf:<variant>` field records of rebuilt sibling variant declarations `(C (field T) ...)`.
xa_trxu_note_vfields(Tlow, Vds, Tvs, Ctx) ->
    case (Vds =:= nil orelse Vds =:= []) of
        true -> Ctx;
        false ->
            xa_trxu_note_vfields(
                Tlow,
                al_cdr(Vds),
                Tvs,
                xa_trmp_note_fields(
                    ("vf:" ++ string:lowercase(al_str(al_car(al_car(Vds))))),
                    Tlow,
                    Tvs,
                    al_cdr(al_car(Vds)),
                    Ctx
                )
            )
    end.

%% Variant declarations `(C (field T) ...)` rebuilt from a data meta's descriptors `("c" tag (field ...) ...)` and raw
%% variants `("c" T ...)`, pairing them by name; a variant whose field names and types disagree in count is skipped.
xa_trxu_meta_vdecls(Vs, Raws, Acc) ->
    case (al_null((is_list(Vs) andalso Vs =/= [])) orelse al_null((is_list(Raws) andalso Raws =/= []))) of
        true -> lists:reverse(Acc);
        false ->
            V = al_car(Vs),
            R = al_car(Raws),
            Ok = case (is_list(V) andalso V =/= []) of
                true ->
                    case is_list(al_car(V)) of
                        true ->
                            case al_pairp(al_cdr(V)) of
                                true ->
                                    case (is_list(R) andalso R =/= []) of
                                        true ->
                                            case is_list(al_car(R)) of
                                                true ->
                                                    case (al_car(V) =:= al_car(R)) of
                                                        true ->
                                                            case al_truthy(xa_asm_proper_list_p(xa_nth_safe(2, V))) of
                                                                true ->
                                                                    case al_truthy(xa_asm_proper_list_p(al_cdr(R))) of
                                                                        true ->
                                                                            (xa_list_len(xa_nth_safe(2, V)) =:= xa_list_len(al_cdr(R)));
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
            end,
            xa_trxu_meta_vdecls(
                al_cdr(Vs),
                al_cdr(Raws),
                case al_truthy(Ok) of
                    true -> al_cons(al_cons(al_sym(al_car(V)), xa_trxu_zip_fields(xa_nth_safe(2, V), al_cdr(R), nil)), Acc);
                    false -> Acc
                end
            )
    end.

%% `(name type)` field entries from parallel name and raw type lists.
xa_trxu_zip_fields(Ns, Ts, Acc) ->
    case ((Ns =:= nil orelse Ns =:= []) orelse (Ts =:= nil orelse Ts =:= [])) of
        true -> lists:reverse(Acc);
        false -> xa_trxu_zip_fields(al_cdr(Ns), al_cdr(Ts), al_cons([al_car(Ns), al_car(Ts)], Acc))
    end.

%% Tests whether a metadata form is any Wave-T18E transport record.
xa_trxu_meta_p(M) ->
    H = xa_mpat_hn(M),
    case xa_trxu_pimpl_head_p(H) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_trxu_tdef_head_p(H)
    end.

%% Lowercase names of the traits a unit declares at its top level (module flattening already ran).
xa_trxu_own_traits(Forms, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Forms)) andalso
            is_atom(al_car(al_car(Forms))) andalso
            (xa_mpat_hn(al_car(Forms)) =:= "trait") andalso
            al_pairp(al_cdr(al_car(Forms))) andalso
            al_pairp(al_nth(1, al_car(Forms))) andalso
            is_atom(al_car(al_nth(1, al_car(Forms)))) andalso
            (not al_null(al_car(al_nth(1, al_car(Forms)))))) of
            true -> xa_trxu_own_traits(
                al_cdr(Forms),
                al_cons(string:lowercase(al_str(al_car(al_nth(1, al_car(Forms))))), Acc)
            );
            false -> xa_trxu_own_traits(al_cdr(Forms), Acc)
        end
    end.

%% Pass A result `(forms . ctx)` extended with one default-method template per defaulted method of every trait the
%% unit declares, and the `" ?tdefs"` list `((trait method template) ...)` the template planner reads back.
xa_trxu_pass_a_post(Forms, R) ->
    Ts = xa_trxu_own_traits(Forms, nil),
    case (Ts =:= nil orelse Ts =:= []) of
        true -> R;
        false ->
            Tr = xa_trxu_tdef_traits(Ts, al_cdr(R), nil, nil),
            case al_null(al_car(Tr)) of
                true -> R;
                false -> al_cons(xa_append_fast(al_car(R), al_car(Tr)), xa_avl_put(" ?tdefs", al_cdr(Tr), al_cdr(R)))
            end
    end.

%% Walks the declared traits: `(templates . infos)`.
xa_trxu_tdef_traits(Ts, Ctx, Defs, Infos) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> al_cons(lists:reverse(Defs), lists:reverse(Infos));
        false ->
            Trec = xa_trmp_trec(al_car(Ts), Ctx),
            R = case (Trec =:= nil orelse Trec =:= []) of
                true -> al_cons(Defs, Infos);
                false -> xa_trxu_tdef_methods(al_nth(2, Trec), al_car(Ts), Trec, Defs, Infos)
            end,
            xa_trxu_tdef_traits(al_cdr(Ts), Ctx, al_car(R), al_cdr(R))
    end.

%% Adds the template of each defaulted method record of one trait.
xa_trxu_tdef_methods(Recs, Tlow, Trec, Defs, Infos) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> al_cons(Defs, Infos);
        false -> case al_null(xa_nth_safe(7, al_car(Recs))) of
            true -> xa_trxu_tdef_methods(al_cdr(Recs), Tlow, Trec, Defs, Infos);
            false -> M = xa_tr_base_name(al_nth(0, al_car(Recs))),
            Nm = xa_trxu_tdef_name(Tlow, M),
            xa_trxu_tdef_methods(
                al_cdr(Recs),
                Tlow,
                Trec,
                al_cons(xa_trxu_tdef_def(Nm, Tlow, Trec, al_car(Recs)), Defs),
                al_cons([Tlow, M, Nm], Infos)
            )
        end
    end.

%% The default-method template of one method record: a constrained generic over the trait's own parameters (`(a T)`
%% for one parameter, `a b :where (T a b)` for several or when the trait declares effect parameters, which then
%% follow its type parameters, `a !e :where (T a !e)`, as rule 10 requires), with the method's parameters, return
%% type, capability clause, `requires`/`ensures` clauses and body exactly as the trait declares them.
xa_trxu_tdef_def(Nm, Tlow, Trec, Mrec) ->
    Tps = xa_trmp_trec_tps(Trec),
    Eps = xa_tref_trec_eps(Trec),
    Vs = xa_append_fast(xa_mac_strs_to_syms(Tps, nil), xa_mac_strs_to_syms(Eps, nil)),
    Hdr = case (al_null(al_cdr(Tps)) andalso (Eps =:= nil orelse Eps =:= [])) of
        true -> [al_sym(Nm), [al_sym(al_car(Tps)), al_sym(Tlow)]];
        false -> xa_append_fast(al_cons(al_sym(Nm), Vs), [al_sym(":where"), al_cons(al_sym(Tlow), Vs)])
    end,
    Ps = xa_tr_default_params(al_nth(2, Mrec), nil, nil, nil),
    Cap = xa_tr_default_caps(al_nth(4, Mrec)),
    Body = xa_append_fast(xa_tr_carry_ctrs(xa_nth_safe(6, Mrec), nil, nil), al_nth(7, Mrec)),
    Tail = case (Cap =:= nil orelse Cap =:= []) of
        true -> Body;
        false -> al_cons(Cap, Body)
    end,
    [defun | [Hdr | [Ps | ['->' | al_cons(al_nth(3, Mrec), Tail)]]]].

%% Drops the default-method templates from a unit's forms before its own Pass B: they exist only to be published
%% (and planned), never compiled or checked in the declaring unit, whose impls inherit defaults through Pass A.
xa_trxu_drop_tdefs(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_trxu_tdef_name_p(xa_tgx_def_name(xa_tgx_unwrap(al_car(Forms))))) of
            true -> xa_trxu_drop_tdefs(al_cdr(Forms), Acc);
            false -> xa_trxu_drop_tdefs(al_cdr(Forms), al_cons(al_car(Forms), Acc))
        end
    end.

%% Tests whether any form of a list is a default-method template.
xa_trxu_has_tdefs_p(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false -> case al_truthy(xa_trxu_tdef_name_p(xa_tgx_def_name(xa_tgx_unwrap(al_car(Forms))))) of
            true -> true;
            false -> xa_trxu_has_tdefs_p(al_cdr(Forms))
        end
    end.

%% Forms without default-method templates, sharing the input list when it holds none.
xa_trxu_strip_tdefs(Forms) ->
    case al_truthy(xa_trxu_has_tdefs_p(Forms)) of
        true -> xa_trxu_drop_tdefs(Forms, nil);
        false -> Forms
    end.

%% Cheap gate extension of `xa-tgx-maybe-p`: a parameterized impl or a trait with a default method may need
%% publishing.
xa_trxu_maybe_form_p(Hn, F) ->
    case (Hn =:= "impl") of
        true -> xa_tr_pimpl_form_p(F);
        false -> case (Hn =:= "trait") of
            true -> xa_trxu_any_dmethod_p(al_cdr(al_cdr(F)));
            false -> nil
        end
    end.

%% Tests whether a trait body holds a default method entry.
xa_trxu_any_dmethod_p(Ms) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_tr_dmethod_p(al_car(Ms))) of
            true -> true;
            false -> xa_trxu_any_dmethod_p(al_cdr(Ms))
        end
    end.

%% Every `__xat_bimpl_` and `__xat_tdef_` template of an expanded unit, by name.
xa_trxu_spec_table(Forms, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = xa_tgx_unwrap(al_car(Forms)),
            Nm = xa_tgx_def_name(F),
            xa_trxu_spec_table(
                al_cdr(Forms),
                case (al_truthy(Nm) andalso
                    (al_truthy(xa_tr_bimpl_name_p(Nm)) orelse al_truthy(xa_trxu_tdef_name_p(Nm)))) of
                    true -> xa_avl_put(Nm, F, Acc);
                    false -> Acc
                end
            )
    end.

%% The parameterized impls the unit lowered itself, `((trait comp targets ivars) ...)`: Wave-T15 records with a
%% mangled component (seeded ones have none) and Wave-T11 `p:` records of single-parameter traits.
xa_trxu_local_pimpls(Ks, Ctx, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_car(Ks),
            xa_trxu_local_pimpls(
                al_cdr(Ks),
                Ctx,
                case ((al_len(K) > 3) andalso (al_sub(K, 0, 3) =:= "pp:")) of
                    true -> xa_trxu_pp_recs(al_sub(K, 3, al_len(K)), al_cdr(xa_avl_get(K, Ctx)), Acc);
                    false -> case ((al_len(K) > 2) andalso (al_sub(K, 0, 2) =:= "p:")) of
                        true -> xa_trxu_p_rec(K, al_cdr(xa_avl_get(K, Ctx)), Ctx, Acc);
                        false -> Acc
                    end
                end
            )
    end.

%% Adds the local records of one `pp:` entry.
xa_trxu_pp_recs(Tlow, Recs, Acc) ->
    case al_null((is_list(Recs) andalso Recs =/= [])) of
        true -> Acc;
        false -> case is_list(al_nth(4, al_car(Recs))) of
            true -> xa_trxu_pp_recs(
                Tlow,
                al_cdr(Recs),
                al_cons([Tlow, al_nth(4, al_car(Recs)), al_nth(5, al_car(Recs)), al_nth(1, al_car(Recs))], Acc)
            );
            false -> xa_trxu_pp_recs(Tlow, al_cdr(Recs), Acc)
        end
    end.

%% Adds one Wave-T11 `p:<xa-tr-k2 trait ctor>` record (a Wave-T15 trait's `p:` twin of a `pp:` record is skipped).
xa_trxu_p_rec(K, Rec, Ctx, Acc) ->
    Parts = xa_tr_k2_split(K, 2),
    Tlow = case (Parts =:= nil orelse Parts =:= []) of
        true -> "";
        false -> al_car(Parts)
    end,
    Trec = xa_trmp_trec(Tlow, Ctx),
    case ((Parts =:= nil orelse Parts =:= []) orelse
        (Trec =:= nil orelse Trec =:= []) orelse
        al_truthy(xa_trmp_mp_trec_p(Trec)) orelse
        al_null(al_pairp(al_nth(2, Rec)))) of
        true -> Acc;
        false -> al_cons([Tlow, xa_tr_zenc(al_cdr(Parts)), [al_nth(2, Rec)], al_nth(0, Rec)], Acc)
    end.

%% Lowercase, list-shaped impl variables `(("a" "ord") ...)` of a `((name . traits) ...)` declaration.
xa_trxu_pub_ivars(Ivs, Acc) ->
    case al_null((is_list(Ivs) andalso Ivs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_trxu_pub_ivars(
                al_cdr(Ivs),
                al_cons(al_cons(string:lowercase(al_car(al_car(Ivs))), xa_tr_low_list(al_cdr(al_car(Ivs)), nil)), Acc)
            )
    end.

%% Looks up the templates of a list of names, skipping absent ones.
xa_trxu_pick_defs(Names, Stab, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Hit = xa_avl_get(al_car(Names), Stab),
            xa_trxu_pick_defs(
                al_cdr(Names),
                Stab,
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> Acc;
                    false -> al_cons(al_cdr(Hit), Acc)
                end
            )
    end.

%% Method template names of one parameterized impl: one per method of its trait.
xa_trxu_bimpl_names(Recs, Tlow, Comp, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_trxu_bimpl_names(
                al_cdr(Recs),
                Tlow,
                Comp,
                al_cons(xa_tr_bimpl_name(Tlow, Comp, al_nth(0, al_car(Recs))), Acc)
            )
    end.

%% Template closure of several root templates: `(templates . functions)` as `xa-tgx-closure` returns it.
xa_trxu_roots_closure(Defs, Dtab, Work, Fs) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> xa_tgx_closure(Work, Dtab, nil, Fs);
        false ->
            R = xa_tgx_classify(xa_tgx_def_syms(al_car(Defs)), "", Dtab, Work, Fs),
            xa_trxu_roots_closure(al_cdr(Defs), Dtab, al_car(R), al_cdr(R))
    end.

%% Link list of a group of templates: one entry per ordinary unit function any of their bodies names.
xa_trxu_group_links(Defs, Dtab, Privmap) ->
    xa_tgx_links(
        xa_avl_keys_stk([xa_tgx_syms(xa_std_undeco_rev(Defs, nil), nil)], nil),
        "",
        Dtab,
        Privmap,
        nil
    ).

%% Sorted union of the free references of a group of templates.
xa_trxu_group_frees(Defs, Dtab, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> xa_avl_keys_stk([Acc], nil);
        false -> xa_trxu_group_frees(al_cdr(Defs), Dtab, xa_str_list_to_avl(xa_tgx_frees(al_car(Defs), Dtab), Acc))
    end.

%% Plans the parameterized impls of a unit: `(records templates functions)`, the transport (or refusal) records and
%% the template and function sets grown by the closures of the published ones.
xa_trxu_plan_pimpls(Pis, Stab, Dtab, Privmap, Ctx, Ts, Fs, Acc) ->
    case (Pis =:= nil orelse Pis =:= []) of
        true -> [lists:reverse(Acc), Ts, Fs];
        false ->
            Pi = al_car(Pis),
            Trec = xa_trmp_trec(al_nth(0, Pi), Ctx),
            Names = case (Trec =:= nil orelse Trec =:= []) of
                true -> nil;
                false -> xa_trxu_bimpl_names(al_nth(2, Trec), al_nth(0, Pi), al_nth(1, Pi), nil)
            end,
            Defs = xa_trxu_pick_defs(Names, Stab, nil),
            case (Defs =:= nil orelse Defs =:= []) of
                true -> xa_trxu_plan_pimpls(al_cdr(Pis), Stab, Dtab, Privmap, Ctx, Ts, Fs, Acc);
                false ->
                    C = xa_trxu_roots_closure(Defs, Dtab, nil, nil),
                    Fks = xa_avl_keys_stk([al_cdr(C)], nil),
                    Nk = xa_tgx_first_unlinkable(Fks, Dtab, Privmap),
                    Own = xa_avl_get(("io:" ++ al_car(Names)), Ctx),
                    xa_trxu_plan_pimpls(
                        al_cdr(Pis),
                        Stab,
                        Dtab,
                        Privmap,
                        Ctx,
                        case (Nk =:= nil orelse Nk =:= []) of
                            true -> xa_str_list_to_avl(xa_avl_keys_stk([al_car(C)], nil), Ts);
                            false -> Ts
                        end,
                        case (Nk =:= nil orelse Nk =:= []) of
                            true -> xa_str_list_to_avl(Fks, Fs);
                            false -> Fs
                        end,
                        al_cons(case al_null(xa_trxu_pimpl_shape_ok_p(al_nth(1, Pi), al_nth(2, Pi), al_nth(3, Pi))) of
                            true -> ['__xa_pimpl_none', al_nth(0, Pi), al_nth(1, Pi), "its target types have no transportable shape"];
                            false -> case (Nk =:= nil orelse Nk =:= []) of
                                true -> [
                                    '__xa_pimpl_meta',
                                    al_nth(0, Pi),
                                    al_nth(1, Pi),
                                    al_nth(2, Pi),
                                    xa_trxu_pub_ivars(al_nth(3, Pi), nil),
                                    case (Own =:= nil orelse Own =:= []) of
                                        true -> "";
                                        false -> al_cdr(Own)
                                    end,
                                    Defs,
                                    xa_trxu_group_links(Defs, Dtab, Privmap),
                                    xa_trxu_group_frees(Defs, Dtab, nil)
                                ];
                                false -> ['__xa_pimpl_none', al_nth(0, Pi), al_nth(1, Pi), xa_trxu_refusal(Nk)]
                            end
                        end, Acc)
                    )
            end
    end.

%% Reason a template cannot be published: the first function of its closure no sibling unit can link.
xa_trxu_refusal(Nk) ->
    ("it calls " ++ (Nk ++ ", which no sibling unit can link (a private top-level helper, or a variadic or effect-polymorphic one)")).

%% Plans the default-method templates of a unit (`" ?tdefs"` infos): `(records templates functions)`.
xa_trxu_plan_tdefs(Tds, Stab, Dtab, Privmap, Ts, Fs, Acc) ->
    case (Tds =:= nil orelse Tds =:= []) of
        true -> [lists:reverse(Acc), Ts, Fs];
        false ->
            Td = al_car(Tds),
            Hit = xa_avl_get(al_nth(2, Td), Stab),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_trxu_plan_tdefs(al_cdr(Tds), Stab, Dtab, Privmap, Ts, Fs, Acc);
                false ->
                    Defs = [al_cdr(Hit)],
                    C = xa_trxu_roots_closure(Defs, Dtab, nil, nil),
                    Fks = xa_avl_keys_stk([al_cdr(C)], nil),
                    Nk = xa_tgx_first_unlinkable(Fks, Dtab, Privmap),
                    Own = xa_tr_name_mod(al_nth(0, Td)),
                    xa_trxu_plan_tdefs(
                        al_cdr(Tds),
                        Stab,
                        Dtab,
                        Privmap,
                        case (Nk =:= nil orelse Nk =:= []) of
                            true -> xa_str_list_to_avl(xa_avl_keys_stk([al_car(C)], nil), Ts);
                            false -> Ts
                        end,
                        case (Nk =:= nil orelse Nk =:= []) of
                            true -> xa_str_list_to_avl(Fks, Fs);
                            false -> Fs
                        end,
                        al_cons(case (Nk =:= nil orelse Nk =:= []) of
                            true ->
                                [
                                    '__xa_tdef_meta',
                                    al_nth(0, Td),
                                    al_nth(1, Td),
                                    case (Own =:= nil orelse Own =:= []) of
                                        true -> "";
                                        false -> Own
                                    end,
                                    al_cdr(Hit),
                                    xa_trxu_group_links(Defs, Dtab, Privmap),
                                    xa_trxu_group_frees(Defs, Dtab, nil)
                                ];
                            false -> ['__xa_tdef_none', al_nth(0, Td), al_nth(1, Td), xa_trxu_refusal(Nk)]
                        end, Acc)
                    )
            end
    end.

%% Wave-T18E part of `xa-tgx-plan`: `(records templates functions)` for the unit's parameterized impls and default
%% methods, given the Wave-T14 template and function sets `ts` / `fs` (AVL name sets) it extends.
xa_trxu_plan_xu(Forms, Dtab, Privmap, Ctx, Ts, Fs) ->
    case (Ctx =:= nil orelse Ctx =:= []) of
        true -> [nil, Ts, Fs];
        false ->
            Stab = xa_trxu_spec_table(Forms, nil),
            Pis = case (Stab =:= nil orelse Stab =:= []) of
                true -> nil;
                false -> xa_trxu_local_pimpls(xa_avl_keys_stk([Ctx], nil), Ctx, nil)
            end,
            R1 = xa_trxu_plan_pimpls(Pis, Stab, Dtab, Privmap, Ctx, Ts, Fs, nil),
            Tdh = xa_avl_get(" ?tdefs", Ctx),
            R2 = xa_trxu_plan_tdefs(
                case ((Tdh =:= nil orelse Tdh =:= []) orelse (Stab =:= nil orelse Stab =:= [])) of
                    true -> nil;
                    false -> al_cdr(Tdh)
                end,
                Stab,
                Dtab,
                Privmap,
                al_nth(1, R1),
                al_nth(2, R1),
                nil
            ),
            [xa_append_fast(al_nth(0, R1), al_nth(0, R2)), al_nth(1, R2), al_nth(2, R2)]
    end.

%% Seeds one sibling default-method record into Pass A's trait table: `td:<trait>|<method>` -> `(template owner)`,
%% or for a refusal `tdn:<trait>|<method>` -> reason, read by `xa-trxu-inherit-x`.
xa_trxu_seed_tdef(F, Ctx) ->
    K = xa_tr_k2(al_nth(1, F), al_nth(2, F)),
    case (xa_mpat_hn(F) =:= "__xa_tdef_meta") of
        true -> xa_avl_put(("td:" ++ K), [xa_trxu_tdef_name(al_nth(1, F), al_nth(2, F)), al_nth(3, F)], Ctx);
        false -> xa_avl_put(("tdn:" ++ K), al_nth(3, F), Ctx)
    end.

%% Inherited definition of a defaulted method an impl omits, when its trait comes from a sibling unit: a forwarding
%% helper under the impl helper name whose body calls the sibling's published default template with the method's
%% own parameters, so Pass B instantiates the template at the impl's types and every instance is checked like local
%% code. A refused default and a defaulted method no record covers are errors.
xa_trxu_inherit_x(Mrec, Tlow, Tp, Tdisp, Tycomp, Tydisp, Tysym, Hps, Ctx) ->
    K = xa_tr_k2(Tlow, xa_tr_base_name(al_nth(0, Mrec))),
    Hit = xa_avl_get(("td:" ++ K), Ctx),
    Nh = case (Hit =:= nil orelse Hit =:= []) of
        true -> xa_avl_get(("tdn:" ++ K), Ctx);
        false -> nil
    end,
    case al_truthy(Hit) of
        true -> xa_tr_default_def(xa_trxu_fwd_mrec(Mrec, al_nth(0, al_cdr(Hit))), Tlow, Tp, Tycomp, Tysym, Hps, Ctx);
        false -> case al_truthy(Nh) of
            true -> error(("Impl error: default method " ++ (al_nth(1, Mrec) ++ (" of trait " ++ (Tdisp ++ (" cannot be inherited from its separately compiled unit: " ++ (al_cdr(Nh) ++ "; define it in this impl")))))));
            false -> error(("Impl error: impl of trait " ++ (Tdisp ++ (" for " ++ (Tydisp ++ (" is missing method " ++ al_nth(1, Mrec)))))))
        end
    end.

%% A method record whose default body is one call of the published template with the method's parameters.
xa_trxu_fwd_mrec(Mrec, Tname) ->
    [
        al_nth(0, Mrec),
        al_nth(1, Mrec),
        al_nth(2, Mrec),
        al_nth(3, Mrec),
        al_nth(4, Mrec),
        al_nth(5, Mrec),
        nil,
        [al_cons(al_sym(Tname), xa_trxu_param_syms(al_nth(2, Mrec), nil))]
    ].

%% Parameter name symbols of a `(name . type)` list.
xa_trxu_param_syms(Ps, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_trxu_param_syms(al_cdr(Ps), al_cons(al_sym(al_car(al_car(Ps))), Acc))
    end.

%% Tests whether a defaulted method of a seeded trait is covered by a sibling default-method record.
xa_trxu_tdef_known_p(Tlow, M, Ctx) ->
    xa_sb_has_p(("td:" ++ xa_tr_k2(Tlow, xa_tr_base_name(M))), Ctx).

%% Rewrites a list of Wave-T14/T18E records into the Wave-T14 import shape `(__xa_tgen_meta <name> t <def> <links>
%% <frees>)`, one per transported template (the link list rides on a group's first template); refusals are dropped
%% (Pass B seeding turns them into diagnostics) and Wave-T14 records pass through.
xa_trxu_norm_recs(Recs, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            R = al_car(Recs),
            H = xa_mpat_hn(R),
            xa_trxu_norm_recs(
                al_cdr(Recs),
                case (H =:= "__xa_pimpl_meta") of
                    true -> xa_trxu_norm_defs(al_nth(6, R), al_nth(7, R), al_nth(8, R), Acc);
                    false -> case (H =:= "__xa_tdef_meta") of
                        true -> al_cons(['__xa_tgen_meta', xa_tgx_def_name(al_nth(4, R)), true, al_nth(4, R), al_nth(5, R), al_nth(6, R)], Acc);
                        false -> case ((H =:= "__xa_pimpl_none") orelse (H =:= "__xa_tdef_none")) of
                            true -> Acc;
                            false -> al_cons(R, Acc)
                        end
                    end
                end
            )
    end.

%% One import-shape record per template of a group.
xa_trxu_norm_defs(Defs, Links, Frees, Acc) ->
    case al_null((is_list(Defs) andalso Defs =/= [])) of
        true -> Acc;
        false ->
            xa_trxu_norm_defs(
                al_cdr(Defs),
                nil,
                Frees,
                al_cons(['__xa_tgen_meta', xa_tgx_def_name(al_car(Defs)), true, al_car(Defs), Links, Frees], Acc)
            )
    end.

%% Pass B trait table extended with a sibling's transported impls and defaults: each parameterized impl becomes
%% instantiable here (a Wave-T11 `p:` record, or the mangled component of the seeded Wave-T15 `pp:` record), its
%% refusal is kept for the diagnostic, and every transported template records its owning module (`io:`), so the
%% instances it yields keep that module's privacy.
xa_trxu_seed_b(Recs, Ctx) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> Ctx;
        false ->
            R = al_car(Recs),
            H = xa_mpat_hn(R),
            xa_trxu_seed_b(
                al_cdr(Recs),
                case (H =:= "__xa_pimpl_meta") of
                    true -> xa_trxu_owners(al_nth(6, R), al_nth(5, R), xa_trxu_seed_pimpl(R, Ctx));
                    false -> case (H =:= "__xa_pimpl_none") of
                        true -> xa_avl_put(("pn:" ++ xa_tr_k2(al_nth(1, R), al_nth(2, R))), al_nth(3, R), Ctx);
                        false -> case ((H =:= "__xa_tdef_meta") andalso (al_len(al_nth(3, R)) > 0)) of
                            true -> xa_avl_put(("io:" ++ xa_tgx_def_name(al_nth(4, R))), al_nth(3, R), Ctx);
                            false -> Ctx
                        end
                    end
                end
            )
    end.

%% Records the owning module of each template of a group (none for a top-level impl).
xa_trxu_owners(Defs, Own, Ctx) ->
    case (al_null((is_list(Defs) andalso Defs =/= [])) orelse (Own =:= "")) of
        true -> Ctx;
        false -> xa_trxu_owners(al_cdr(Defs), Own, xa_avl_put(("io:" ++ xa_tgx_def_name(al_car(Defs))), Own, Ctx))
    end.

%% Makes one sibling parameterized impl instantiable here.
xa_trxu_seed_pimpl(R, Ctx) ->
    Tlow = al_nth(1, R),
    Trec = xa_trmp_trec(Tlow, Ctx),
    case (Trec =:= nil orelse Trec =:= []) of
        true -> Ctx;
        false -> case al_truthy(xa_trmp_mp_trec_p(Trec)) of
            true -> xa_trxu_seed_pp(Tlow, R, Ctx);
            false -> xa_trxu_seed_p1(Tlow, al_nth(3, R), al_nth(4, R), Ctx)
        end
    end.

%% Wave-T11 path: registers `p:<trait>|<ctor>` exactly as `xa-tr-lower-pimpl` would for a local impl.
xa_trxu_seed_p1(Tlow, Targets, Ivars, Ctx) ->
    Tysym = al_car(Targets),
    Chead = xa_tr_ty_head(Tysym),
    Pkey = ("p:" ++ xa_tr_k2(
    Tlow,
    case (Chead =:= nil orelse Chead =:= []) of
        true -> "";
        false -> Chead
    end
)),
    case ((Chead =:= nil orelse Chead =:= []) orelse
        al_null((is_list(Tysym) andalso Tysym =/= [])) orelse
        al_null(xa_trxu_sym_list_p(al_cdr(Tysym))) orelse
        al_null((xa_list_len(al_cdr(Tysym)) =:= xa_list_len(Ivars)))) of
        true -> error(("Impl error: malformed parameterized impl record of trait " ++ Tlow));
        false -> case al_truthy(xa_sb_has_p(Pkey, Ctx)) of
            true -> error(("Impl error: overlapping impls of trait " ++ (Tlow ++ (" for " ++ (xa_tr_ty_show(Tysym) ++ " and for an impl of the same constructor in a separately compiled unit")))));
            false -> xa_avl_put(Pkey, [Ivars, xa_tr_lows(al_cdr(Tysym), nil), Tysym, xa_tr_ty_show(Tysym)], Ctx)
        end
    end.

%% Tests whether a list holds only non-nil symbols.
xa_trxu_sym_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs)))) of
            true -> xa_trxu_sym_list_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Wave-T15 path: the seeded `pp:` record whose patterns mangle to the transport's component gets that component
%% (making it instantiable) and is re-registered through `xa-trmp-reg-pimpl`, so a single-parameter trait gets its `p:`
%% twin. A trait this unit declares itself seeds no sibling impl records (they are read before its own traits), so the
%% transport is left unused there. For a sibling trait, a pure impl its unit published as the 5-slot Wave-T11 record
%% seeds its record from the transport (`xa-trxu-seed-pp-old`); a transport without any impl record is malformed.
xa_trxu_seed_pp(Tlow, R, Ctx) ->
    Comp = al_nth(2, R),
    Old = xa_avl_get(("pp:" ++ Tlow), Ctx),
    Sp = xa_trxu_split_pp(
        case (Old =:= nil orelse Old =:= []) of
            true -> nil;
            false -> al_cdr(Old)
        end,
        Comp,
        nil,
        nil
    ),
    Ifm = xa_avl_get(" ?ifm", Ctx),
    Ms = case (Ifm =:= nil orelse Ifm =:= []) of
        true -> nil;
        false -> al_cdr(Ifm)
    end,
    case (al_null(al_car(Sp)) andalso al_null(xa_trxu_find_trait_meta(Tlow, Ms))) of
        true -> Ctx;
        false -> case (al_null(al_car(Sp)) andalso
            al_truthy(xa_trxu_find_old_pimpl(Tlow, xa_tr_bimpl_chead(al_car(al_nth(3, R))), Ms))) of
            true -> xa_trxu_seed_pp_old(Tlow, R, Ctx);
            false -> case al_null(al_car(Sp)) of
                true -> error(("Impl error: parameterized impl record of trait " ++ (Tlow ++ " has no matching impl record")));
                false -> Rec = al_car(Sp),
                xa_trmp_reg_pimpl(
                    [Tlow, Tlow, al_nth(0, Rec), al_nth(5, Rec), al_nth(2, Rec), al_nth(1, Rec), al_nth(3, Rec), Comp],
                    xa_avl_put(("pp:" ++ Tlow), al_cdr(Sp), Ctx)
                )
            end
        end
    end.

%% The 5-slot Wave-T11 `__xa_impl_meta` record a sibling published for a parameterized impl of `tlow` at the
%% constructor `chead`, among interface metas, or nil.
xa_trxu_find_old_pimpl(Tlow, Chead, Ifm) ->
    case ((Chead =:= nil orelse Chead =:= []) orelse al_null((is_list(Ifm) andalso Ifm =/= []))) of
        true -> nil;
        false -> case ((xa_mpat_hn(al_car(Ifm)) =:= "__xa_impl_meta") andalso
            (xa_list_len(al_car(Ifm)) =:= 5) andalso
            (al_nth(1, al_car(Ifm)) =:= Tlow) andalso
            (al_nth(2, al_car(Ifm)) =:= Chead)) of
            true -> al_car(Ifm);
            false -> xa_trxu_find_old_pimpl(Tlow, Chead, al_cdr(Ifm))
        end
    end.

%% Seeds the `pp:` record of a sibling's pure parameterized impl of a Wave-T15 trait, which its unit, not seeing the
%% trait, published as the effect-free 5-slot Wave-T11 record that `xa-tr-seed-impl` skips (`xa-trmp-seed-note-old`
%% covers the concrete case): the transport's one target `(C v ...)`, whose arguments must be exactly its impl
%% variables, becomes the `(k c v ...)` pattern a local impl yields, instantiable at the transport's component and
%% joined to the overlap check. No `pe:` record is written, so `xa-tref-inst-effs` reads every instance as pure.
xa_trxu_seed_pp_old(Tlow, R, Ctx) ->
    Targets = al_nth(3, R),
    Ty = al_car(Targets),
    Ivars = al_nth(4, R),
    Vs = case (is_list(Ty) andalso Ty =/= []) of
        true -> xa_tr_lows(al_cdr(Ty), nil);
        false -> nil
    end,
    Pats = [[k | al_cons(xa_tr_bimpl_chead(Ty), Vs)]],
    Tydisp = xa_tr_ty_show(Ty),
    case (al_pairp(al_cdr(Targets)) orelse
        (Vs =:= nil orelse Vs =:= []) orelse
        al_null(xa_trxu_sym_list_p(al_cdr(Ty))) orelse
        al_null((xa_list_len(Vs) =:= xa_list_len(Ivars))) orelse
        al_null(xa_trmp_all_in_p(xa_tr_binder_syms(Ivars, nil), Vs)) orelse
        al_null((xa_trmp_patterns_comp(Pats, nil) =:= al_nth(2, R)))) of
        true -> error(("Impl error: malformed parameterized impl record of trait " ++ Tlow));
        false ->
            _Ov = xa_trmp_chk_overlap(Pats, Tydisp, Tlow, xa_trmp_ip_of(Tlow, Ctx)),
            xa_trmp_reg_pimpl(
                [Tlow, Tlow, Pats, Targets, Tydisp, Ivars, nil, al_nth(2, R)],
                xa_trmp_note_ip(Tlow, Pats, Tydisp, Ctx)
            )
    end.

%% Splits a `pp:` list into `(matching-seeded-record . others)`.
xa_trxu_split_pp(Recs, Comp, Hit, Acc) ->
    case al_null((is_list(Recs) andalso Recs =/= [])) of
        true -> al_cons(Hit, lists:reverse(Acc));
        false -> case ((Hit =:= nil orelse Hit =:= []) andalso
            al_null(al_nth(4, al_car(Recs))) andalso
            (xa_trmp_patterns_comp(al_nth(0, al_car(Recs)), nil) =:= Comp)) of
            true -> xa_trxu_split_pp(al_cdr(Recs), Comp, al_car(Recs), Acc);
            false -> xa_trxu_split_pp(al_cdr(Recs), Comp, Hit, al_cons(al_car(Recs), Acc))
        end
    end.

%% The refusal reason a sibling recorded for its parameterized impl of a trait at a component, or nil.
xa_trxu_pimpl_refusal(Tlow, Comp, Ctx) ->
    H = xa_avl_get(("pn:" ++ xa_tr_k2(Tlow, Comp)), Ctx),
    case (H =:= nil orelse H =:= []) of
        true -> nil;
        false -> al_cdr(H)
    end.

%% Error for an instantiation of a sibling parameterized impl its unit could not publish.
xa_trxu_refused(Tdisp, Tydisp, Reason) ->
    error(("Type error: " ++ (Tdisp ++ (" " ++ (Tydisp ++ (" from a separately compiled unit cannot be instantiated across units: " ++ Reason)))))).

%% Owning module of a transported default-method template (Pass B worklist owner), or nil.
xa_trxu_gen_owner(Hn, Ctx) ->
    case al_truthy(xa_trxu_tdef_name_p(Hn)) of
        true ->
            H = xa_avl_get(("io:" ++ Hn), Ctx),
            case (H =:= nil orelse H =:= []) of
                true -> nil;
                false -> al_cdr(H)
            end;
        false -> nil
    end.

%% Validates a published trait name: a non-empty lowercase string, a plain or `mod/name` name outside `__xat_`.
xa_trxu_tname_p(S) ->
    case is_list(S) of
        true ->
            case (al_len(S) > 0) of
                true ->
                    case (S =:= string:lowercase(S)) of
                        true ->
                            case al_truthy(xa_tr_qual_name_ok_p(S)) of
                                true ->
                                    al_null(xa_tr_reserved_name_p(S));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Validates a mangled component: a non-empty string of lowercase letters, digits and `_`.
xa_trxu_comp_p(S) ->
    case is_list(S) of
        true ->
            case (al_len(S) > 0) of true -> xa_trxu_comp_loop(S, 0, al_len(S)); false -> nil end;
        false -> nil
    end.

%% Byte loop of `xa-trxu-comp-p`.
xa_trxu_comp_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case (al_truthy(xa_tr_mangle_ok_p(al_at(S, I))) orelse (al_at(S, I) =:= 95)) of
            true -> xa_trxu_comp_loop(S, (I + 1), N);
            false -> nil
        end
    end.

%% Validates an owner slot: "" or a valid module name.
xa_trxu_owner_p(S) ->
    case is_list(S) of
        true ->
            case (S =:= "") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_mod_valid_name_p(S)
            end;
        false -> nil
    end.

%% Validates the impl variable slot: proper lists of non-empty lowercase strings, distinct variable names without a
%% module qualifier, each constraint a valid trait name.
xa_trxu_ivars_p(Es, Seen) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> true;
        false -> case al_null((is_list(Es) andalso Es =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(Es)) andalso
                al_truthy(xa_asm_proper_list_p(al_car(Es))) andalso
                al_truthy(xa_trxu_strs_p(al_car(Es))) andalso
                al_truthy(xa_trxu_meth_p(al_car(al_car(Es)))) andalso
                al_truthy(xa_trxu_tnames_p(al_cdr(al_car(Es)))) andalso
                al_null(xa_sb_has_p(al_car(al_car(Es)), Seen))) of
                true -> xa_trxu_ivars_p(al_cdr(Es), xa_avl_put(al_car(al_car(Es)), true, Seen));
                false -> nil
            end
        end
    end.

%% Tests whether a proper list holds only non-empty lowercase strings.
xa_trxu_strs_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            is_list(al_car(Xs)) andalso
            (al_len(al_car(Xs)) > 0) andalso
            (al_car(Xs) =:= string:lowercase(al_car(Xs)))) of
            true -> xa_trxu_strs_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Validates the target slot: a non-empty proper list of type expressions.
xa_trxu_targets_p(Ts) ->
    case (is_list(Ts) andalso Ts =/= []) of
        true ->
            case al_truthy(xa_asm_proper_list_p(Ts)) of true -> xa_trmp_tgx_tyx_p([Ts]); false -> nil end;
        false -> nil
    end.

%% Validates one parameterized-impl method template: a proper definition whose header names a template of this
%% impl (`__xat_bimpl_<trait>_<comp>_<m>`) over valid generic parameters, with proper parameters and a body.
xa_trxu_bdef_p(F, Pfx) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case al_truthy(xa_asm_proper_list_p(F)) of
                true ->
                    case (xa_list_len(F) >= 4) of
                        true ->
                            case is_atom(al_car(F)) of
                                true ->
                                    case (not al_null(al_car(F))) of
                                        true ->
                                            case al_truthy(xa_str_in(string:lowercase(al_str(al_car(F))), "def", "def-", "defun", "defun-local")) of
                                                true ->
                                                    case al_pairp(al_nth(1, F)) of
                                                        true ->
                                                            case al_truthy(xa_asm_proper_list_p(al_nth(1, F))) of
                                                                true ->
                                                                    case is_atom(al_car(al_nth(1, F))) of
                                                                        true ->
                                                                            case (not al_null(al_car(al_nth(1, F)))) of
                                                                                true ->
                                                                                    case al_truthy(begin
                                                                                        Nm = string:lowercase(al_str(al_car(al_nth(1, F)))),
                                                                                        case (al_len(Nm) > al_len(Pfx)) of
                                                                                            true ->
                                                                                                case (al_sub(Nm, 0, al_len(Pfx)) =:= Pfx) of
                                                                                                    true ->
                                                                                                        xa_trxu_comp_p(al_sub(Nm, al_len(Pfx), al_len(Nm)));
                                                                                                    false -> nil
                                                                                                end;
                                                                                            false -> nil
                                                                                        end
                                                                                    end) of
                                                                                        true ->
                                                                                            case al_pairp(al_cdr(al_nth(1, F))) of
                                                                                                true ->
                                                                                                    case al_truthy(xa_tgx_valid_tps_p(al_cdr(al_nth(1, F)))) of
                                                                                                        true ->
                                                                                                            case al_truthy(xa_asm_proper_list_p(al_nth(2, F))) of
                                                                                                                true ->
                                                                                                                    xa_tgx_has_body_p(al_cdr(al_cdr(al_cdr(F))));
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
            end;
        false -> nil
    end.

%% Validates every template of a group, with distinct names.
xa_trxu_bdefs_p(Ds, Pfx, Seen) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> true;
        false -> case al_null((is_list(Ds) andalso Ds =/= [])) of
            true -> nil;
            false -> case (al_truthy(xa_trxu_bdef_p(al_car(Ds), Pfx)) andalso
                al_null(xa_sb_has_p(xa_tgx_def_name(al_car(Ds)), Seen))) of
                true -> xa_trxu_bdefs_p(al_cdr(Ds), Pfx, xa_avl_put(xa_tgx_def_name(al_car(Ds)), true, Seen));
                false -> nil
            end
        end
    end.

%% Validates a transported group's link list: Wave-T14 entry shapes (`xa-tgx-valid-links-p` per entry, against the
%% entry's own module), and a private entry only for a module-qualified function of the owning module.
xa_trxu_links_p(Ls, Own) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> true;
        false -> case al_null((is_list(Ls) andalso Ls =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(Ls)) andalso
                al_truthy(xa_asm_proper_list_p(al_car(Ls))) andalso
                (xa_list_len(al_car(Ls)) =:= 6) andalso
                al_truthy(xa_tgx_valid_name_p(al_nth(0, al_car(Ls)))) andalso
                al_truthy(xa_tgx_valid_links_p([al_car(Ls)], xa_tr_name_mod(al_nth(0, al_car(Ls))))) andalso
                ((al_nth(4, al_car(Ls)) =:= true) orelse
                    ((al_len(Own) > 0) andalso (xa_tr_name_mod(al_nth(0, al_car(Ls))) =:= Own)))) of
                true -> xa_trxu_links_p(al_cdr(Ls), Own);
                false -> nil
            end
        end
    end.

%% Validates a sibling's Wave-T18E record before it may seed this unit (`xa-xao-chk-ifitems`): every slot well
%% formed, and a transport's component exactly the one its targets mangle to, with every impl variable used in them
%% and constrained only by valid trait names. The linker's `xal-xu-valid-p` applies the same rules to the record text
%% (whose head spelling it also checks: this reader folds symbol case), and its `xal-xu-unit` ties each record to
%% the unit that publishes the trait or impl.
xa_trxu_valid_meta_p(M) ->
    H = xa_mpat_hn(M),
    case al_truthy(xa_asm_proper_list_p(M)) of
        true ->
            case al_truthy(xa_trxu_tname_p(al_nth(1, M))) of
                true ->
                    case (H =:= "__xa_pimpl_meta") of
                        true -> case (xa_list_len(M) =:= 9) of
                            true ->
                                case al_truthy(xa_trxu_comp_p(al_nth(2, M))) of
                                    true ->
                                        case al_truthy(xa_trxu_targets_p(al_nth(3, M))) of
                                            true ->
                                                case al_truthy(xa_asm_proper_list_p(al_nth(4, M))) of
                                                    true ->
                                                        case al_truthy(xa_trxu_ivars_p(al_nth(4, M), nil)) of
                                                            true ->
                                                                case al_truthy(xa_trxu_owner_p(al_nth(5, M))) of
                                                                    true ->
                                                                        case al_truthy(xa_trxu_ivars_in_p(al_nth(4, M), al_nth(3, M))) of
                                                                            true ->
                                                                                case (xa_trxu_targets_comp(al_nth(3, M), xa_tr_binder_syms(al_nth(4, M), nil), nil) =:= al_nth(2, M)) of
                                                                                    true ->
                                                                                        case al_pairp(al_nth(6, M)) of
                                                                                            true ->
                                                                                                case al_truthy(xa_trxu_bdefs_p(al_nth(6, M), xa_tr_bimpl_name(al_nth(1, M), al_nth(2, M), ""), nil)) of
                                                                                                    true ->
                                                                                                        case al_truthy(xa_trxu_links_p(al_nth(7, M), al_nth(5, M))) of
                                                                                                            true ->
                                                                                                                xa_tgx_valid_frees_p(al_nth(8, M));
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
                        false -> case (H =:= "__xa_tdef_meta") of
                            true -> case (xa_list_len(M) =:= 7) of
                                true ->
                                    case al_truthy(xa_trxu_meth_p(al_nth(2, M))) of
                                        true ->
                                            case al_truthy(xa_trxu_owner_p(al_nth(3, M))) of
                                                true ->
                                                    case (al_nth(3, M) =:= begin
                                                        Md = xa_tr_name_mod(al_nth(1, M)),
                                                        case (Md =:= nil orelse Md =:= []) of
                                                            true -> "";
                                                            false -> Md
                                                        end
                                                    end) of
                                                        true ->
                                                            case al_truthy(xa_tgx_valid_def_p(al_nth(4, M), xa_trxu_tdef_name(al_nth(1, M), al_nth(2, M)))) of
                                                                true ->
                                                                    case al_truthy(xa_trxu_links_p(al_nth(5, M), al_nth(3, M))) of
                                                                        true ->
                                                                            xa_tgx_valid_frees_p(al_nth(6, M));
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
                            false -> case (H =:= "__xa_pimpl_none") of
                                true -> case (xa_list_len(M) =:= 4) of
                                    true ->
                                        case al_truthy(xa_trxu_comp_p(al_nth(2, M))) of
                                            true ->
                                                (is_list(al_nth(3, M)) andalso (al_len(al_nth(3, M)) > 0));
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                                false -> case (H =:= "__xa_tdef_none") of
                                    true -> case (xa_list_len(M) =:= 4) of
                                        true ->
                                            case al_truthy(xa_trxu_meth_p(al_nth(2, M))) of
                                                true ->
                                                    (is_list(al_nth(3, M)) andalso (al_len(al_nth(3, M)) > 0));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                    false -> nil
                                end
                            end
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Validates a published default-method name: a non-empty lowercase base name outside `__xat_`.
xa_trxu_meth_p(S) ->
    (is_list(S) andalso
        (al_len(S) > 0) andalso
        (S =:= string:lowercase(S)) andalso
        (string_find(S, "/", 0) < 0) andalso
        al_null(xa_tr_reserved_name_p(S))).

%% Interface `def`s of a unit's impls extended with one `def` per default method a concrete impl inherits that no
%% earlier pass published: from a trait the unit declares itself (a single-parameter trait; `xa-trmp-inh-defs`
%% covers the Wave-T15 impls) or from a sibling trait whose default the sibling published (`__xa_tdef_meta` in
%% `ifm`), so a third unit calling the inherited method links against a published `S` stub.
xa_trxu_iface_inh(Forms, Ifm, Defs) ->
    xa_trxu_inh_walk(Forms, Forms, Ifm, Defs).

%% Walk of `xa-trxu-iface-inh`.
xa_trxu_inh_walk(Fs, Forms, Ifm, Acc) ->
    case al_null((is_list(Fs) andalso Fs =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Fs),
            Ok = case al_truthy(xa_trm_impl_form_p(F)) of
                true ->
                    al_null(xa_trmp_pimpl_form_p(F));
                false -> nil
            end,
            H = case al_truthy(Ok) of
                true -> xa_trmp_impl_hdr(F);
                false -> nil
            end,
            Tlow = case ((is_list(H) andalso H =/= []) andalso
                is_atom(al_car(H)) andalso
                (not al_null(al_car(H))) andalso
                al_pairp(al_cdr(H))) of
                true -> string:lowercase(al_str(al_car(H)));
                false -> nil
            end,
            Tf = case (Tlow =:= nil orelse Tlow =:= []) of
                true -> nil;
                false -> xa_trmp_find_trait_form(Tlow, Forms)
            end,
            xa_trxu_inh_walk(
                al_cdr(Fs),
                Forms,
                Ifm,
                case (Tlow =:= nil orelse Tlow =:= []) of
                    true -> Acc;
                    false -> case al_truthy(Tf) of
                        true -> case al_truthy(xa_trmp_iface_mp_impl_p(F)) of
                            true -> Acc;
                            false -> xa_append_fast(Acc, xa_trmp_inh_stubs(F, H, Tf))
                        end;
                        false -> xa_append_fast(Acc, xa_trxu_xinh_stubs(F, H, Tlow, Ifm))
                    end
                end
            )
    end.

%% The sibling trait record of `tlow` among interface metas, or nil.
xa_trxu_find_trait_meta(Tlow, Ifm) ->
    case al_null((is_list(Ifm) andalso Ifm =/= [])) of
        true -> nil;
        false -> case (al_truthy(xa_str_in(xa_mpat_hn(al_car(Ifm)), "__xa_trait_meta", "__xa_trait_meta2")) andalso
            (al_nth(1, al_car(Ifm)) =:= Tlow)) of
            true -> al_car(Ifm);
            false -> xa_trxu_find_trait_meta(Tlow, al_cdr(Ifm))
        end
    end.

%% Method names whose defaults a sibling published for `tlow`.
xa_trxu_tdef_methods_of(Tlow, Ifm, Acc) ->
    case al_null((is_list(Ifm) andalso Ifm =/= [])) of
        true -> Acc;
        false -> case ((xa_mpat_hn(al_car(Ifm)) =:= "__xa_tdef_meta") andalso (al_nth(1, al_car(Ifm)) =:= Tlow)) of
            true -> xa_trxu_tdef_methods_of(Tlow, al_cdr(Ifm), al_cons(al_nth(2, al_car(Ifm)), Acc));
            false -> xa_trxu_tdef_methods_of(Tlow, al_cdr(Ifm), Acc)
        end
    end.

%% Stubs of the sibling defaults one concrete impl inherits: the trait's method signature with its parameters
%% instantiated at the impl's targets and its projections at the impl's associated type bindings. An impl whose
%% targets are not all named types is invalid (its compile reports why), so it publishes none.
xa_trxu_xinh_stubs(F, H, Tlow, Ifm) ->
    Tm = case al_truthy(xa_trxu_sym_list_p(al_cdr(H))) of
        true -> xa_trxu_find_trait_meta(Tlow, Ifm);
        false -> nil
    end,
    Dms = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_trxu_tdef_methods_of(Tlow, Ifm, nil)
    end,
    case (Dms =:= nil orelse Dms =:= []) of
        true -> nil;
        false ->
            Mp = (xa_mpat_hn(Tm) =:= "__xa_trait_meta2"),
            Tps = case al_truthy(Mp) of
                true -> al_nth(3, Tm);
                false -> [al_nth(3, Tm)]
            end,
            Env = xa_tr_bind_ty_args(xa_tr_low_list(Tps, nil), al_cdr(H), nil),
            Body = al_cdr(al_cdr(F)),
            Bm = xa_trmp_iface_binds(al_car(xa_trmp_split_assocs(Body, nil, nil)), nil),
            Comp = case al_truthy(Mp) of
                true -> xa_trmp_tuple_comp(al_cdr(H), nil);
                false -> xa_tr_zenc(xa_tr_tyname(al_nth(1, H)))
            end,
            Have = xa_trmp_iface_methods(Body, Tlow, Comp, nil, nil),
            Sg = xa_trxu_xinh_sigma(
                F,
                case al_truthy(Mp) of
                    true -> xa_nth_safe(8, Tm);
                    false -> nil
                end
            ),
            case (Comp =:= nil orelse Comp =:= []) of
                true -> nil;
                false -> xa_trxu_xinh_loop(al_nth(4, Tm), Dms, Have, Tlow, Comp, Env, Bm, Sg, nil)
            end
    end.

%% Effect substitution of the inherited stubs of a concrete impl: each effect parameter of the trait's meta2 `:eff`
%% slot `s` bound to the impl's effect argument (pure when omitted), or nil for a trait without effect parameters.
xa_trxu_xinh_sigma(F, S) ->
    xa_trxu_impl_sigma(
        F,
        case (is_list(S) andalso S =/= []) of
            true -> al_nth(1, S);
            false -> nil
        end
    ).

%% Effect substitution of a concrete impl `f` of a trait with the effect parameters `eps` (`"!e"` strings in header
%% order), read from the impl form alone: the substitution `xa-tref-impl-eff` builds in Pass A, nil without any.
xa_trxu_impl_sigma(F, Eps) ->
    case (is_list(Eps) andalso Eps =/= []) of
        true ->
            xa_tref_mk_sigma(
                Eps,
                xa_tref_pad(xa_tref_meta_sets(xa_tref_impl_effargs(F), nil), xa_list_len(Eps), nil),
                nil
            );
        false -> nil
    end.

%% One stub per published default method the impl does not define.
xa_trxu_xinh_loop(Ms, Dms, Have, Tlow, Comp, Env, Bm, Sg, Acc) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Nm = xa_tr_base_name(string:lowercase(al_nth(0, al_car(Ms)))),
            xa_trxu_xinh_loop(
                al_cdr(Ms),
                Dms,
                Have,
                Tlow,
                Comp,
                Env,
                Bm,
                Sg,
                case (al_null(xa_str_in_list_p(Nm, Dms)) orelse al_truthy(xa_trmp_ms_has_p(Nm, Have))) of
                    true -> Acc;
                    false -> al_cons(xa_trxu_xinh_stub(al_car(Ms), al_sym(xa_tr_impl_name_c(Tlow, Comp, Nm)), Env, Bm, Sg), Acc)
                end
            )
    end.

%% Body-less `def` of one inherited method from its trait metadata tuple `("<m>" (("<p>" T) ...) R (eff ...) ...)`,
%% the trait's effect parameters instantiated at the impl's effect arguments (`sg`) in its clause and in its parameter
%% and return types (a callback's `fn` effects, a `dyn` effect argument), as `xa-tref-sigma-recs` instantiates the
%% helper the impl's unit compiles.
xa_trxu_xinh_stub(Mt, Nm, Env, Bm, Sg) ->
    Ps = xa_trxu_stub_params(al_nth(1, Mt), Env, Bm, Sg, nil),
    Cap = xa_tr_default_caps(
        case (Sg =:= nil orelse Sg =:= []) of
            true -> al_nth(3, Mt);
            false -> xa_tref_norm(al_nth(3, Mt), Sg)
        end
    ),
    Tail = case (Cap =:= nil orelse Cap =:= []) of
        true -> [nil];
        false -> [Cap, nil]
    end,
    [def | [Nm | [Ps | ['->' | al_cons(xa_tref_subst(xa_trxu_subst(al_nth(2, Mt), Env, Bm), Sg), Tail)]]]].

%% Typed parameters `((x T) ...)` of a stub.
xa_trxu_stub_params(Ps, Env, Bm, Sg, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_trxu_stub_params(
                al_cdr(Ps),
                Env,
                Bm,
                Sg,
                al_cons([al_sym(al_nth(0, al_car(Ps))), xa_tref_subst(xa_trxu_subst(al_nth(1, al_car(Ps)), Env, Bm), Sg)], Acc)
            )
    end.

%% Substitutes trait parameters (`env`) and associated type projections (`bm`, `(("<assoc>" T) ...)` matched by
%% base name) inside a published type expression.
xa_trxu_subst(Ty, Env, Bm) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> Ty;
        false -> case is_atom(Ty) of
            true -> Hit = xa_avl_get(string:lowercase(al_str(Ty)), Env),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> Ty;
                false -> al_cdr(Hit)
            end;
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                is_atom(al_car(Ty)) andalso
                (not al_null(al_car(Ty))) andalso
                al_truthy(xa_trxu_bind_of(al_car(Ty), Bm))) of
                true -> al_nth(1, xa_trxu_bind_of(al_car(Ty), Bm));
                false -> case (is_list(Ty) andalso Ty =/= []) of
                    true -> al_cons(xa_trxu_subst1(al_car(Ty), Env, Bm), xa_trxu_subst1(al_cdr(Ty), Env, Bm));
                    false -> Ty
                end
            end
        end
    end.

%% Indirection keeping `xa-trxu-subst` free of non-tail direct self-recursion.
xa_trxu_subst1(Ty, Env, Bm) ->
    xa_trxu_subst(Ty, Env, Bm).

%% Binding entry of an associated type name, matched by lowercase base name.
xa_trxu_bind_of(S, Bm) ->
    case al_null((is_list(Bm) andalso Bm =/= [])) of
        true -> nil;
        false -> case (xa_tr_base_name(string:lowercase(al_car(al_car(Bm)))) =:= xa_tr_base_name(string:lowercase(al_str(S)))) of
            true -> al_car(Bm);
            false -> xa_trxu_bind_of(S, al_cdr(Bm))
        end
    end.

%% A unit's trait and impl metadata records with each concrete impl record's method list extended by the default
%% methods it inherits (from a trait the unit declares or a sibling default published in `ifm`), so a sibling
%% seeding the impl dispatches those methods to helpers the unit publishes.
xa_trxu_metas_inh(Metas, Forms, Ifm, Acc) ->
    case al_null((is_list(Metas) andalso Metas =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_trxu_metas_inh(
                al_cdr(Metas),
                Forms,
                Ifm,
                al_cons(xa_trxu_meta_inh(al_car(Metas), Forms, Ifm), Acc)
            )
    end.

%% One record of `xa-trxu-metas-inh`.
xa_trxu_meta_inh(M, Forms, Ifm) ->
    H = xa_mpat_hn(M),
    Conc = (((H =:= "__xa_impl_meta") andalso (xa_list_len(M) =:= 4)) orelse
        ((H =:= "__xa_impl_meta2") andalso al_null(al_nth(4, M)))),
    Ms = case al_truthy(Conc) of
        true -> al_nth(3, M);
        false -> nil
    end,
    Dms = case (is_list(Ms) andalso Ms =/= []) of
        true -> xa_trxu_defaulted_of(al_nth(1, M), Forms, Ifm);
        false -> nil
    end,
    Pfx = case (Dms =:= nil orelse Dms =:= []) of
        true -> nil;
        false -> xa_trxu_mangled_pfx(al_car(Ms))
    end,
    case (Pfx =:= nil orelse Pfx =:= []) of
        true -> M;
        false ->
            Ms2 = xa_trxu_add_inh(Dms, Ms, Pfx, Ms),
            case (xa_list_len(Ms2) =:= xa_list_len(Ms)) of
                true -> M;
                false -> [al_nth(0, M) | [al_nth(1, M) | [al_nth(2, M) | al_cons(Ms2, al_cdr(al_cdr(al_cdr(al_cdr(M)))))]]]
            end
    end.

%% Default method base names of a trait: from the unit's own trait form, else from sibling default records.
xa_trxu_defaulted_of(Tlow, Forms, Ifm) ->
    Tf = xa_trmp_find_trait_form(Tlow, Forms),
    case al_truthy(Tf) of
        true -> xa_trxu_form_defaults(al_cdr(al_cdr(Tf)), nil);
        false -> xa_trxu_tdef_methods_of(Tlow, Ifm, nil)
    end.

%% Base names of the default method entries of a trait body.
xa_trxu_form_defaults(Ms, Acc) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> Acc;
        false -> case al_truthy(xa_tr_dmethod_p(al_car(Ms))) of
            true -> xa_trxu_form_defaults(
                al_cdr(Ms),
                al_cons(xa_tr_base_name(string:lowercase(al_str(al_nth(1, al_car(Ms))))), Acc)
            );
            false -> xa_trxu_form_defaults(al_cdr(Ms), Acc)
        end
    end.

%% Mangled-name prefix `__xat_impl_<trait>_<comp>_` of an impl record, from one `("<m>" "<mangled>")` entry.
xa_trxu_mangled_pfx(E) ->
    M = xa_tr_zenc(xa_tr_base_name(al_nth(0, E))),
    Mg = al_nth(1, E),
    case (is_list(Mg) andalso
        (al_len(Mg) > al_len(M)) andalso
        (al_sub(Mg, (al_len(Mg) - al_len(M)), al_len(Mg)) =:= M)) of
        true -> al_sub(Mg, 0, (al_len(Mg) - al_len(M)));
        false -> nil
    end.

%% Appends `("<m>" "<prefix><m>")` for each defaulted method the list does not name.
xa_trxu_add_inh(Dms, Ms, Pfx, Acc) ->
    case (Dms =:= nil orelse Dms =:= []) of
        true -> Acc;
        false -> case al_truthy(xa_trmp_ms_has_p(al_car(Dms), Ms)) of
            true -> xa_trxu_add_inh(al_cdr(Dms), Ms, Pfx, Acc);
            false -> xa_trxu_add_inh(
                al_cdr(Dms),
                Ms,
                Pfx,
                xa_append_fast(Acc, [[al_car(Dms), (Pfx ++ xa_tr_zenc(al_car(Dms)))]])
            )
        end
    end.

%% Identity context of a unit's generated functions, `(sigs . table)`: `table` maps the lowercase name of every
%% member of a self- or mutually recursive group of generated (`__xat_`) functions to its group identity; any other
%% generated function keeps its own identity (`xa-trmp-gid-of`).
xa_trxu_gid_ctx(Names, Funs, Sigs, Objid) ->
    Gen = xa_trxu_gen_list(Names, Funs, Sigs, Objid, nil),
    Gset = xa_trxu_gen_set(Gen, nil),
    Rmap = xa_trxu_ref_map(Gen, Gset, nil),
    al_cons(Sigs, xa_trxu_group_loop(Gen, Rmap, nil, nil)).

%% Generated identity of one function from an identity context.
xa_trxu_gid(Nm, Hit, Gctx, Objid) ->
    H = xa_avl_get(string:lowercase(Nm), al_cdr(Gctx)),
    case (H =:= nil orelse H =:= []) of
        true -> xa_trmp_gid_of(Nm, Hit, al_car(Gctx), Objid);
        false -> al_cdr(H)
    end.

%% `((low name text sig-text body) ...)` of every generated function of a unit, its text normalized as
%% `xa-trmp-gid-of` normalizes it.
xa_trxu_gen_list(Names, Funs, Sigs, Objid, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nm = al_car(Names),
            Low = string:lowercase(Nm),
            Hit = case (string_find(Low, "__xat_", 0) >= 0) of
                true -> xa_sb_get(Nm, Funs);
                false -> nil
            end,
            xa_trxu_gen_list(
                al_cdr(Names),
                Funs,
                Sigs,
                Objid,
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> Acc;
                    false ->
                        Sh = case (Sigs =:= nil orelse Sigs =:= []) of
                            true -> nil;
                            false -> xa_sb_get(Nm, Sigs)
                        end,
                        Stx = case (Sh =:= nil orelse Sh =:= []) of
                            true -> "-";
                            false -> format_sexp(al_cdr(Sh))
                        end,
                        Body = xa_trmp_fn_body_rec(Hit),
                        al_cons([Low, Nm, xa_trmp_unprefix(format_sexp(Body), Objid, 0, ""), Stx, Body], Acc)
                end
            )
    end.

%% Lowercase name set of a generated list.
xa_trxu_gen_set(Gen, Acc) ->
    case (Gen =:= nil orelse Gen =:= []) of
        true -> Acc;
        false -> xa_trxu_gen_set(al_cdr(Gen), xa_avl_put(al_nth(0, al_car(Gen)), true, Acc))
    end.

%% Maps each generated function to the sorted generated names its body mentions.
xa_trxu_ref_map(Gen, Gset, Acc) ->
    case (Gen =:= nil orelse Gen =:= []) of
        true -> Acc;
        false ->
            Ms = xa_trxu_mentions([al_nth(4, al_car(Gen))], Gset, nil),
            xa_trxu_ref_map(
                al_cdr(Gen),
                Gset,
                xa_avl_put(al_nth(0, al_car(Gen)), xa_avl_keys_stk([Ms], nil), Acc)
            )
    end.

%% Explicit-stack walk collecting the lowercase symbol and string atoms of a form that name generated functions.
xa_trxu_mentions(Stk, Gset, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            case (is_list(X) andalso X =/= []) of
                true -> xa_trxu_mentions([al_car(X) | al_cons(al_cdr(X), al_cdr(Stk))], Gset, Acc);
                false -> case ((is_atom(X) andalso (not (X =:= nil orelse X =:= []))) orelse is_list(X)) of
                    true -> L = string:lowercase(al_str(X)),
                    xa_trxu_mentions(
                        al_cdr(Stk),
                        Gset,
                        case al_truthy(xa_sb_has_p(L, Gset)) of
                            true -> xa_avl_put(L, true, Acc);
                            false -> Acc
                        end
                    );
                    false -> xa_trxu_mentions(al_cdr(Stk), Gset, Acc)
                end
            end
    end.

%% Names reachable from a worklist through at least one reference edge, as an AVL set.
xa_trxu_reach(Work, Rmap, Seen) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> Seen;
        false ->
            H = xa_avl_get(al_car(Work), Rmap),
            xa_trxu_reach(
                xa_trxu_push_new(
                    case (H =:= nil orelse H =:= []) of
                        true -> nil;
                        false -> al_cdr(H)
                    end,
                    Seen,
                    al_cdr(Work)
                ),
                Rmap,
                xa_str_list_to_avl(
                    case (H =:= nil orelse H =:= []) of
                        true -> nil;
                        false -> al_cdr(H)
                    end,
                    Seen
                )
            )
    end.

%% Pushes the names of a list not yet in `seen` onto a worklist.
xa_trxu_push_new(Xs, Seen, Work) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Work;
        false -> case al_truthy(xa_sb_has_p(al_car(Xs), Seen)) of
            true -> xa_trxu_push_new(al_cdr(Xs), Seen, Work);
            false -> xa_trxu_push_new(al_cdr(Xs), Seen, al_cons(al_car(Xs), Work))
        end
    end.

%% Assigns the group identity of every recursive generated function not yet assigned.
xa_trxu_group_loop(Gen, Rmap, All, Tbl) ->
    case (Gen =:= nil orelse Gen =:= []) of
        true -> Tbl;
        false -> case al_truthy(xa_sb_has_p(al_nth(0, al_car(Gen)), Tbl)) of
            true -> xa_trxu_group_loop(al_cdr(Gen), Rmap, All, Tbl);
            false -> V = al_nth(0, al_car(Gen)),
            Rv = xa_trxu_reach([V], Rmap, nil),
            case al_null(xa_sb_has_p(V, Rv)) of
                true ->
                    xa_trxu_group_loop(
                        al_cdr(Gen),
                        Rmap,
                        case (All =:= nil orelse All =:= []) of
                            true -> xa_trxu_all_gen(Gen, nil);
                            false -> All
                        end,
                        Tbl
                    );
                false ->
                    Full = case (All =:= nil orelse All =:= []) of
                        true -> xa_trxu_all_gen(Gen, nil);
                        false -> All
                    end,
                    Mem = xa_trxu_scc_members(xa_avl_keys_stk([Rv], nil), V, Rmap, Full, nil),
                    xa_trxu_group_loop(al_cdr(Gen), Rmap, Full, xa_trxu_group_put(Mem, Tbl))
            end
        end
    end.

%% Index `low -> entry` of the generated list (built once, at the first function it is needed for).
xa_trxu_all_gen(Gen, Acc) ->
    case (Gen =:= nil orelse Gen =:= []) of
        true -> Acc;
        false -> xa_trxu_all_gen(al_cdr(Gen), xa_avl_put(al_nth(0, al_car(Gen)), al_car(Gen), Acc))
    end.

%% Entries of the strongly connected component of `v`: `v` and every name it reaches that reaches it back.
xa_trxu_scc_members(Ks, V, Rmap, Full, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> case ((al_car(Ks) =:= V) orelse al_truthy(xa_sb_has_p(V, xa_trxu_reach([al_car(Ks)], Rmap, nil)))) of
            true -> H = xa_avl_get(al_car(Ks), Full),
            xa_trxu_scc_members(
                al_cdr(Ks),
                V,
                Rmap,
                Full,
                case (H =:= nil orelse H =:= []) of
                    true -> Acc;
                    false -> al_cons(al_cdr(H), Acc)
                end
            );
            false -> xa_trxu_scc_members(al_cdr(Ks), V, Rmap, Full, Acc)
        end
    end.

%% Gives every member of one group its identity: members ordered by canonical signature, then by body text with
%% member references made anonymous, then by name; member references replaced by their local index; the group
%% text hashed with the member's own index, so two units' groups fold member by member exactly when the whole
%% groups agree.
xa_trxu_group_put(Mem, Tbl) ->
    Ord = xa_trxu_order(Mem),
    Txt = xa_trxu_group_text(Ord, Ord, 0, ""),
    xa_trxu_group_assign(Ord, Txt, 0, Tbl).

%% Members sorted by `(signature, anonymized body, name)`. Each key renders a member's text once per group member,
%% which is quadratic in the group size; trait instances form small groups.
xa_trxu_order(Mem) ->
    Km = xa_trxu_order_keys(Mem, Mem, nil),
    xa_trmp_env_vals(xa_avl_keys_stk([Km], nil), Km, nil).

%% AVL map from each member's sort key to its entry.
xa_trxu_order_keys(Ms, All, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Acc;
        false ->
            E = al_car(Ms),
            xa_trxu_order_keys(
                al_cdr(Ms),
                All,
                xa_avl_put(
                    (al_nth(3, E) ++ (" |b " ++ (xa_trxu_anon(al_nth(2, E), All, "#<grp>") ++ (" |n " ++ al_nth(0, E))))),
                    E,
                    Acc
                )
            )
    end.

%% A text with every whole-token occurrence of each member's name replaced by `rep`.
xa_trxu_anon(S, Ms, Rep) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> S;
        false -> xa_trxu_anon(xa_trxu_replace(S, al_nth(1, al_car(Ms)), Rep, 0, ""), al_cdr(Ms), Rep)
    end.

%% Replaces every whole-token occurrence of `pat` in `s` (delimited by start, end, space, quote or a paren).
xa_trxu_replace(S, Pat, Rep, I, Acc) ->
    J = case (al_len(Pat) =:= 0) of
        true -> -1;
        false -> string_find(S, Pat, I)
    end,
    case (J < 0) of
        true -> (Acc ++ al_sub(S, I, al_len(S)));
        false -> case (al_truthy(xa_trxu_delim_p(S, (J - 1))) andalso
            al_truthy(xa_trxu_delim_p(S, (J + al_len(Pat))))) of
            true -> xa_trxu_replace(S, Pat, Rep, (J + al_len(Pat)), (Acc ++ (al_sub(S, I, J) ++ Rep)));
            false -> xa_trxu_replace(S, Pat, Rep, (J + al_len(Pat)), (Acc ++ al_sub(S, I, (J + al_len(Pat)))))
        end
    end.

%% Tests whether position `k` of `s` is outside it or a token delimiter.
xa_trxu_delim_p(S, K) ->
    case (K < 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (K >= al_len(S)) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    begin
                        C = al_at(S, K),
                        ((C =:= 32) orelse
                            (C =:= 34) orelse
                            (C =:= 40) orelse
                            (C =:= 41) orelse
                            (C =:= 10) orelse
                            (C =:= 58))
                    end
            end
    end.

%% Canonical text of an ordered group: each member's name, signature and body with member references as local
%% indices. The names keep two groups whose bodies agree but whose members are different symbols (`{even, odd1}`
%% against `{even, odd2}`) apart; references outside the group stay spelled by name in the bodies.
xa_trxu_group_text(Ord, All, I, Acc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> Acc;
        false ->
            xa_trxu_group_text(
                al_cdr(Ord),
                All,
                (I + 1),
                (Acc ++ (" |m " ++ (al_nth(0, al_car(Ord)) ++ (" |s " ++ (al_nth(3, al_car(Ord)) ++ (" |b " ++ xa_trxu_index_refs(al_nth(2, al_car(Ord)), All, 0)))))))
            )
    end.

%% A member text with each member name replaced by `#<grp:i>`, `i` its position in the order.
xa_trxu_index_refs(S, All, I) ->
    case (All =:= nil orelse All =:= []) of
        true -> S;
        false ->
            xa_trxu_index_refs(
                xa_trxu_replace(S, al_nth(1, al_car(All)), ("#<grp:" ++ (al_str(I) ++ ">")), 0, ""),
                al_cdr(All),
                (I + 1)
            )
    end.

%% Records `low -> identity` for each ordered member.
xa_trxu_group_assign(Ord, Txt, I, Tbl) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> Tbl;
        false ->
            xa_trxu_group_assign(
                al_cdr(Ord),
                Txt,
                (I + 1),
                xa_avl_put(
                    al_nth(0, al_car(Ord)),
                    (1 bor xa_trmp_gen_ident((Txt ++ (" |self " ++ al_str(I))))),
                    Tbl
                )
            )
    end.

%% Tests whether every string of a list is a valid published trait name.
xa_trxu_tnames_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(xa_trxu_tname_p(al_car(Xs))) of
            true -> xa_trxu_tnames_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Tests whether every impl variable of a slot occurs in the targets.
xa_trxu_ivars_in_p(Es, Ts) ->
    case al_null((is_list(Es) andalso Es =/= [])) of
        true -> true;
        false -> case al_truthy(xa_sb_has_p(al_car(al_car(Es)), xa_tgx_syms([Ts], nil))) of
            true -> xa_trxu_ivars_in_p(al_cdr(Es), Ts);
            false -> nil
        end
    end.

%% The mangled component a target list stands for under the parameterized-impl naming contract: per position `zv`
%% for an impl variable, the z-encoded name of a named type, the z-encoded head of a constructor pattern, joined by
%% `__`; nil for any other shape. It mirrors `xa-trmp-patterns-comp` (and `xa-tr-zenc` of the constructor for a
%% single-parameter trait), and the linker's `xal-xu-targets-comp`.
xa_trxu_targets_comp(Ts, Ivs, Acc) ->
    case al_null((is_list(Ts) andalso Ts =/= [])) of
        true -> Acc;
        false ->
            T0 = al_car(Ts),
            C = case (is_atom(T0) andalso
                (not (T0 =:= nil orelse T0 =:= [])) andalso
                al_truthy(xa_str_in_list_p(string:lowercase(al_str(T0)), Ivs))) of
                true -> "zv";
                false -> case (is_atom(T0) andalso (not (T0 =:= nil orelse T0 =:= []))) of
                    true -> xa_tr_zenc(al_str(T0));
                    false -> case ((is_list(T0) andalso T0 =/= []) andalso is_atom(al_car(T0)) andalso (not al_null(al_car(T0)))) of
                        true -> xa_tr_zenc(al_str(al_car(T0)));
                        false -> nil
                    end
                end
            end,
            case (C =:= nil orelse C =:= []) of
                true -> nil;
                false ->
                    xa_trxu_targets_comp(
                        al_cdr(Ts),
                        Ivs,
                        case (Acc =:= nil orelse Acc =:= []) of
                            true -> C;
                            false -> (Acc ++ ("__" ++ C))
                        end
                    )
            end
    end.

%% Tests whether a parameterized impl can be transported: its targets mangle to its own component under
%% `xa-trxu-targets-comp` (an exotic target such as a record type is refused instead).
xa_trxu_pimpl_shape_ok_p(Comp, Targets, Ivars) ->
    (xa_trxu_targets_comp(Targets, xa_tr_low_list(xa_tr_binder_syms(Ivars, nil), nil), nil) =:= Comp).

%% Drops the Wave-T18E records of traits a module keeps private, exactly as `xa-xif-pub-trait-metas` drops their
%% trait and impl records (the linker ties every such record to a published trait or impl record), keeping every
%% Wave-T14 record.
xa_trxu_pub_recs(Recs, Privmap, SigTypes, Acc) ->
    case (Privmap =:= nil orelse Privmap =:= []) of
        true -> Recs;
        false -> case al_null((is_list(Recs) andalso Recs =/= [])) of
            true -> lists:reverse(Acc);
            false -> case al_null(xa_trxu_meta_p(al_car(Recs))) of
                true -> xa_trxu_pub_recs(al_cdr(Recs), Privmap, SigTypes, al_cons(al_car(Recs), Acc));
                false -> Nm = string:lowercase(al_nth(1, al_car(Recs))),
                xa_trxu_pub_recs(
                    al_cdr(Recs),
                    Privmap,
                    SigTypes,
                    case (al_null(xa_mod_priv_hit(Nm, Privmap)) orelse al_truthy(xa_sb_has_p(Nm, SigTypes))) of
                        true -> al_cons(al_car(Recs), Acc);
                        false -> Acc
                    end
                )
            end
        end
    end.

%% Rejects a link entry of an imported template that claims a module-qualified function public (`pub` = t) while
%% that module, as this unit sees its `__xa_mod_meta`, does not export it, or while this unit sees no such module:
%% a forged claim would let the instance link another module's private helper. A private entry is tied to the
%% record's own module by validation, and the linker checks the same claims against the publishing unit.
xa_trxu_chk_pub_link(Nm, Pub, Mods) ->
    M = xa_tr_name_mod(Nm),
    case ((Pub =:= nil orelse Pub =:= []) orelse (M =:= nil orelse M =:= [])) of
        true -> true;
        false -> case al_truthy(begin
            Hit = xa_avl_get(M, Mods),
            case al_truthy(Hit) of
                true ->
                    xa_sb_has_p(al_cdr(xa_split_mod_prefix(Nm)), al_nth(0, al_cdr(Hit)));
                false -> nil
            end
        end) of
            true -> true;
            false -> error(("Module error: " ++ (Nm ++ " is linked as a public function by a template of a separately compiled unit, but its module does not export it")))
        end
    end.

%% Pass B call-result types of sibling functions (Wave-T20): each plain `xif-sig` stub, its aliases expanded and its
%% dyn types rewritten to this unit's nominals, is recorded as `xf:<name>`, a fallback `xa-tr-call-ty` reads only
%% when no local definition answers, so `(read-key (mk-mem) "k")` dispatches on a sibling's `(dyn Source)` result.
xa_trxu_seed_sigs(Items, Ifm, Ctx) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Ctx;
        false ->
            It = al_car(Items),
            xa_trxu_seed_sigs(
                al_cdr(Items),
                Ifm,
                case (al_truthy(xa_xif_item_kind_p(It, "xif-sig")) andalso
                    is_list(al_nth(1, It)) andalso
                    al_pairp(al_cdr(al_cdr(al_cdr(It))))) of
                    true -> xa_trxu_seed_sig(al_nth(1, It), al_nth(3, It), Ifm, Ctx);
                    false -> Ctx
                end
            )
    end.

%% Records one sibling stub `(def hdr params -> ret ...)` under its interface name and its header name.
xa_trxu_seed_sig(Nm, Stub0, Ifm, Ctx) ->
    Stub1 = case (Ifm =:= nil orelse Ifm =:= []) of
        true -> Stub0;
        false ->
            Ex = xa_expand_type_aliases_if([Stub0], Ifm),
            case (is_list(Ex) andalso Ex =/= []) of
                true -> al_car(Ex);
                false -> Stub0
            end
    end,
    Specs = xa_trdyn_collect([Stub1], nil, all),
    Ctx0 = case (Specs =:= nil orelse Specs =:= []) of
        true -> Ctx;
        false -> xa_trdyn_note_noms(xa_trdyn_collect([Stub1], nil, Ctx), Ctx)
    end,
    Stub = case (Specs =:= nil orelse Specs =:= []) of
        true -> Stub1;
        false -> xa_trdyn_rw(Stub1, Ctx0)
    end,
    Hdr = case ((is_list(Stub) andalso Stub =/= []) andalso al_pairp(al_cdr(Stub))) of
        true -> al_nth(1, Stub);
        false -> nil
    end,
    Sig = case ((is_list(Hdr) andalso Hdr =/= []) andalso al_null(xa_trxu_plain_hdr_p(al_cdr(Hdr)))) of
        true -> nil;
        false -> xa_trxu_stub_sig(Stub, Hdr)
    end,
    case (Sig =:= nil orelse Sig =:= []) of
        true -> Ctx0;
        false ->
            C1 = xa_avl_put(("xf:" ++ string:lowercase(Nm)), Sig, Ctx0),
            Hn = xa_def_hdr_name(Hdr),
            case (is_atom(Hn) andalso (not (Hn =:= nil orelse Hn =:= []))) of
                true -> xa_avl_put(("xf:" ++ string:lowercase(al_str(Hn))), Sig, C1);
                false -> C1
            end
    end.

%% `(params ret-or-nil tpset ret)` of a stub with a declared return, the `f:` record shape; nil otherwise.
xa_trxu_stub_sig(Stub, Hdr) ->
    Sig = case al_pairp(al_cdr(al_cdr(Stub))) of
        true -> xa_split_defun_sig(al_cdr(al_cdr(al_cdr(Stub))));
        false -> nil
    end,
    Tpset = case (is_list(Hdr) andalso Hdr =/= []) of
        true -> xa_str_list_to_avl(xa_fev_sym_names(al_cdr(Hdr), nil), nil);
        false -> nil
    end,
    Ret = case (al_truthy(Sig) andalso al_truthy(al_nth(0, Sig))) of
        true -> al_nth(1, Sig);
        false -> nil
    end,
    case (Ret =:= nil orelse Ret =:= []) of
        true -> nil;
        false ->
            [
                al_nth(2, Stub),
                case al_truthy(xa_tr_ty_open_p(Ret, Tpset)) of
                    true -> nil;
                    false -> Ret
                end,
                Tpset,
                Ret
            ]
    end.

%% True when a generic stub header lists only type and effect parameter names (no constraint, no keyword).
xa_trxu_plain_hdr_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_atom(al_car(Xs)) andalso
            (not al_null(al_car(Xs))) andalso
            (not (al_at(al_str(al_car(Xs)), 0) =:= 58))) of
            true -> xa_trxu_plain_hdr_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% `xa-tr-call-ty` fallback for a name no local definition, constructor or accessor answers: a sibling function's
%% recorded result (instantiated at the call's argument types when generic), else the builtin's type.
xa_trxu_xf_ty(Hn0, Hn, Tys, Ctx) ->
    Xf = xa_avl_get(("xf:" ++ Hn0), Ctx),
    case (Xf =:= nil orelse Xf =:= []) of
        true -> xa_tr_builtin_ty(Hn, Tys);
        false -> case al_null(al_nth(2, al_cdr(Xf))) of
            true -> al_nth(1, al_cdr(Xf));
            false -> xa_tr_inst_ret(al_nth(3, al_cdr(Xf)), al_nth(0, al_cdr(Xf)), Tys, al_nth(2, al_cdr(Xf)))
        end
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

