% [Alien pure view (erlang) | 259 fns, 0 structs | 3 effectful]
-module(alien_mod).
-export([xa_tr_depth_cap/0, xa_tr_mangle_ok_p/1, xa_tr_hex_digit/1, xa_tr_zenc_loop/4, xa_tr_zenc/1, xa_tr_hex_val/1, xa_tr_zdec_loop/4, xa_tr_helper_trait_off/1, xa_tr_helper_trait/1, xa_tr_base_name/1, xa_tr_name_mod/1, xa_tr_qual_name_ok_p/1, xa_tr_impl_name_c/3, xa_tr_impl_name/3, xa_tr_bimpl_name/3, xa_tr_bimpl_name_p/1, xa_tr_spec_sfx/2, xa_tr_spec_name/2, xa_tr_chk_name/1, xa_tr_prim_type_p/1, xa_tr_struct_ref_p/1, xa_tr_tyname/1, xa_tr_ty_show/1, xa_tr_ty_key/1, xa_tr_rec_canon/1, xa_tr_has_rec_p/1, xa_tr_unstruct/2, xa_tr_unstruct_list/3, xa_tr_ty_ident/1, xa_tr_ty_comp/1, xa_tr_ty_comp_1/1, xa_tr_ty_comp_args/2, xa_tr_ty_arg_comp/1, xa_tr_ty_comp_join/2, xa_tr_ctor_arity/1, xa_tr_ctor_arity_err/4, xa_tr_chk_ctor/5, xa_tr_alias_env/2, xa_tr_exp_seeded/2, xa_tr_exp_ty/3, xa_tr_exp_params/4, xa_tr_exp_recs/4, xa_tr_hdr_tvs/2, xa_tr_has_bang_loop/1, xa_tr_has_bang_p/1, xa_tr_subst_tp/3, xa_tr_subst_tp1/3, xa_tr_subst_env/2, xa_tr_subst_one/2, xa_tr_norm_effs_loop/2, xa_tr_norm_effs/2, xa_tr_eff_member_p/2, xa_tr_eff_subset_p/2, xa_tr_eff_same_p/2, xa_tr_parse_param/3, xa_tr_params_bind_result_p/1, xa_tr_parse_params/5, xa_tr_disp_idx/3, xa_tr_builtin_name_p/1, xa_tr_cap_spec_p/1, xa_tr_chk_contracts/3, xa_tr_parse_method/3, xa_tr_dmethod_p/1, xa_tr_split_ctrs/2, xa_tr_parse_dmethod/3, xa_tr_trait_def_head_p/1, xa_tr_chk_trait_entry/2, xa_tr_parse_methods/6, xa_tr_add_methods/3, xa_tr_chk_method_mods/3, xa_tr_super_cap/0, xa_tr_super_kw_p/1, xa_tr_split_super/2, xa_tr_super_name/5, xa_tr_super_names/6, xa_tr_supers_of/2, xa_tr_super_close/5, xa_tr_all_supers/2, xa_tr_trait_disp/2, xa_tr_add_trait/2, xa_tr_add_trait_1/2, xa_tr_add_fields/4, xa_tr_add_variants/4, xa_tr_hdr_disp/1, xa_tr_collect_types/2, xa_tr_collect_traits/2, xa_tr_type_disp/2, xa_tr_find_method/2, xa_tr_hps_names/2, xa_tr_chk_params/10, xa_tr_method_sym/4, xa_tr_method_hdr/2, xa_tr_lower_method/10, xa_tr_ctr_binds/3, xa_tr_rev_onto/2, xa_tr_chk_ctr_capture/7, xa_tr_pname_set/2, xa_tr_ctr_capture_hit/5, xa_tr_capture_preds/5, xa_tr_ref_tn/1, xa_tr_capture_key/3, xa_tr_wrap_preds/3, xa_tr_carry_ctrs/3, xa_tr_lower_methods/11, xa_tr_default_params/4, xa_tr_dm_subst/3, xa_tr_dm_list/4, xa_tr_dm_expr/3, xa_tr_dm_bnds/4, xa_tr_dm_bnd/3, xa_tr_dm_binder/3, xa_tr_dm_binders/4, xa_tr_dm_lambda/3, xa_tr_dm_lam_rest/3, xa_tr_default_caps/1, xa_tr_default_def/7, xa_tr_inherit_methods/11, xa_tr_chk_impl_name_uniq/3, xa_tr_reg_impl_methods/5, xa_tr_note_impl/6, xa_tr_impl_notes/1, xa_tr_lower_impl/2, xa_tr_pimpl_form_p/1, xa_tr_pimpl_tps/4, xa_tr_pimpl_hps/2, xa_tr_targ_names/4, xa_tr_chk_pimpl_tps/3, xa_tr_lower_pimpl/2, xa_tr_cparam_list_p/1, xa_tr_cparam_hdr_p/1, xa_tr_def_name/1, xa_tr_reserved_name_p/1, xa_tr_field_names/2, xa_tr_variant_names/2, xa_tr_method_names/2, xa_tr_cons_method_name/2, xa_tr_binder_names/1, xa_tr_first_reserved/1, xa_tr_chk_reserved/1, xa_tr_prepared_p/1, xa_tr_needs_loop/1, xa_tr_needs_p/1, xa_tr_ifm_needs_p/1, xa_tr_impl_owner/1, xa_tr_impl_owner_loop/1, xa_tr_note_owners/3, xa_tr_note_inherited/3, xa_tr_lower_loop/3, xa_tr_has_any_impl_p/3, xa_tr_chk_super_list/3, xa_tr_super_ok_p/3, xa_tr_psuper_ok_p/4, xa_tr_entail_args/4, xa_tr_entail_one/4, xa_tr_cp_assoc/2, xa_tr_traits_cover_p/2, xa_tr_chk_supers/2, xa_tr_pass_a/2, xa_tr_meta_methods/2, xa_tr_meta_params/2, xa_tr_seed_params/2, xa_tr_trait_meta/2, xa_tr_impl_meta/4, xa_tr_impl_meta_methods/5, xa_tr_metas_loop/3, xa_tr_cons_meta/2, xa_tr_metas/1, xa_tr_decl_p/1, xa_tr_seed_trait/2, xa_tr_seed_supers/2, xa_tr_seed_methods/3, xa_tr_seed_impl/2, xa_tr_meta_str_p/1, xa_tr_valid_params_p/1, xa_tr_valid_effs_p/1, xa_tr_valid_ctrs_p/1, xa_tr_valid_supers_p/1, xa_tr_valid_methods_p/1, xa_tr_valid_impl_methods_p/1, xa_tr_valid_meta_p/1, xa_tr_seed_ctx/2, xa_tr_seed_variants/3, xa_tr_seed_loop/2, xa_tgx_unwrap/1, xa_tgx_def_name/1, xa_tgx_def_table/2, xa_tgx_pub_p/3, xa_tgx_tmpl_p/1, xa_tgx_push_elems/2, xa_tgx_syms/2, xa_tgx_def_syms/1, xa_tgx_classify/5, xa_tgx_closure/4, xa_tgx_linkable_p/3, xa_tgx_all_linkable_p/3, xa_tgx_union/2, xa_tgx_pub_roots/4, xa_tgx_plan_roots/6, xa_tgx_first_unlinkable/3, xa_tgx_none_records/2, xa_tgx_link_entry/3, xa_tgx_links/5, xa_tgx_records/4, xa_tgx_frees/2, xa_tgx_lower_set/2, xa_tgx_frees_keep/3, xa_tgx_private_fns/4, xa_tgx_plan/3, xa_tgx_maybe_p/1, xa_tgx_expand_plain/3, xa_tgx_iface_pre_b/3, xa_tgx_iface_records/5, xa_tgx_iface_records_core/4, xa_tgx_trigger_names/2, xa_tgx_pick_items/2, xa_tgx_meta_p/1, xa_tgx_none_p/1, xa_tgx_split_none/3, xa_tgx_chk_none/2, xa_tgx_valid_none_p/1, xa_tgx_priv_p/3, xa_tgx_chk_capture/2, xa_tgx_chk_capture_all/2, xa_tgx_link_privs/4, xa_tgx_link_stubs/2, xa_tgx_imports/5, xa_tgx_first_priv/2, xa_tgx_inject/3, xa_tgx_globalize/3, xa_tgx_mark_mod/2, xa_tgx_marked/1, xa_tgx_keep/1, xa_tgx_fx_in_p/3, xa_tgx_valid_tp_p/1, xa_tgx_all_syms_p/1, xa_tgx_valid_tps_p/1, xa_tgx_valid_name_p/1, xa_tgx_valid_def_p/2, xa_tgx_has_body_p/1, xa_tgx_valid_links_p/2, xa_tgx_valid_stub_tail_p/1, xa_tgx_cap_spec_p/1, xa_tgx_all_bang_p/1, xa_tgx_valid_stub_p/3, xa_tgx_valid_meta_p/1, xa_tgx_valid_frees_p/1, xa_tgx_drop_names/3, xa_tgx_chk_stubs/3, xa_tgx_chk_stubs_loop/4, xa_tgx_chk_stub/3, xa_tgx_ext_items/1, xa_tgx_sig_names/2, xa_tgx_link_sig_items/3, xa_tgx_link_sig_one/3, xa_tr_klen/1, xa_tr_k2/2, xa_tr_k3/3, xa_tr_k_num/4, xa_tr_k2_split/2]).

%% Caps the monomorphization chain so mutually instantiating constrained generics fail closed instead of
%% specializing forever.
xa_tr_depth_cap() ->
    16.

%% Tests whether a character code is ASCII lowercase or a digit, the bytes a z-encoded component keeps verbatim
%% (`z` itself excepted, which `xa-tr-zenc-loop` doubles).
xa_tr_mangle_ok_p(C) ->
    (((C >= 97) andalso (C =< 122)) orelse ((C >= 48) andalso (C =< 57))).

%% Lowercase hex digit of one nibble, the alphabet of the `z<hh>` byte escape.
xa_tr_hex_digit(V) ->
    al_sub("0123456789abcdef", V, (V + 1)).

%% Z-encodes a lowercased component byte by byte: `z` doubles to `zz`, `[a-y0-9]` is kept and any other byte
%% becomes `z` plus its two hex digits. Decoding is left to right and unambiguous (a `z` is followed by `z` or by
%% a hex digit), and the result never contains `_`, the separator of every generated name.
xa_tr_zenc_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            C = al_at(S, I),
            xa_tr_zenc_loop(
                S,
                (I + 1),
                N,
                (Acc ++ case (C =:= 122) of
                    true -> "zz";
                    false -> case al_truthy(xa_tr_mangle_ok_p(C)) of
                        true -> al_sub(S, I, (I + 1));
                        false -> ("z" ++ (xa_tr_hex_digit(al_div(C, 16)) ++ xa_tr_hex_digit((C - (16 * al_div(C, 16))))))
                    end
                end)
            )
    end.

%% Lowercases a trait, type or method name and z-encodes it into one component of a generated name.
xa_tr_zenc(S) ->
    Low = string:lowercase(S),
    xa_tr_zenc_loop(Low, 0, al_len(Low), "").

%% Value of one lowercase hex digit of a `z<hh>` escape, or -1 for any other byte.
xa_tr_hex_val(C) ->
    case ((C >= 48) andalso (C =< 57)) of
        true -> (C - 48);
        false -> case ((C >= 97) andalso (C =< 102)) of
            true -> (C - 87);
            false -> -1
        end
    end.

%% Decodes one z-encoded component left to right, the inverse of `xa-tr-zenc-loop` (`zz` is `z`, `z<hh>` the byte
%% with those hex digits, any other byte itself); nil when the component is not a well-formed encoding.
xa_tr_zdec_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> case (not (al_at(S, I) =:= 122)) of
            true -> xa_tr_zdec_loop(S, (I + 1), N, (Acc ++ al_sub(S, I, (I + 1))));
            false -> case (((I + 1) < N) andalso (al_at(S, (I + 1)) =:= 122)) of
                true -> xa_tr_zdec_loop(S, (I + 2), N, (Acc ++ "z"));
                false -> case ((I + 2) >= N) of
                    true -> nil;
                    false -> Hi = xa_tr_hex_val(al_at(S, (I + 1))),
                    Lo = xa_tr_hex_val(al_at(S, (I + 2))),
                    case ((Hi < 0) orelse (Lo < 0)) of
                        true -> nil;
                        false -> xa_tr_zdec_loop(S, (I + 3), N, (Acc ++ bytes_byte(((Hi * 16) + Lo))))
                    end
                end
            end
        end
    end.

%% Returns the trait-name start offset in an impl helper (`__xat_impl_` -> 11) or parameterized-impl template
%% (`__xat_bimpl_` -> 12), or 0 for any other symbol name.
xa_tr_helper_trait_off(Nm) ->
    case ((al_len(Nm) > 11) andalso
        (al_at(Nm, 0) =:= 95) andalso
        (al_at(Nm, 4) =:= 116) andalso
        (al_sub(Nm, 0, 11) =:= "__xat_impl_")) of
        true -> 11;
        false -> case ((al_len(Nm) > 12) andalso
            (al_at(Nm, 0) =:= 95) andalso
            (al_at(Nm, 4) =:= 116) andalso
            (al_sub(Nm, 0, 12) =:= "__xat_bimpl_")) of
            true -> 12;
            false -> 0
        end
    end.

%% Trait an impl helper `__xat_impl_<trait>_<type>_<method>` or parameterized-impl template
%% `__xat_bimpl_<trait>_<ctor>_<method>` implements a method of, decoded from the first component (`mz2ford` -> `m/ord`),
%% or nil for any other name. Module privacy checks a helper reference as this trait (`xa-mod-priv-fail`).
xa_tr_helper_trait(Nm) ->
    Off = xa_tr_helper_trait_off(Nm),
    case (Off == 0) of
        true -> nil;
        false ->
            E = string_find(Nm, "_", Off),
            case (E =< Off) of
                true -> nil;
                false -> xa_tr_zdec_loop(al_sub(Nm, Off, E), 0, (E - Off), "")
            end
    end.

%% Base name of a possibly module-qualified lowercase name: everything after the last `/`, the name itself when
%% it carries no module prefix.
xa_tr_base_name(Nm) ->
    Sl = xa_mod_last_slash(Nm, 0, -1),
    case (Sl < 0) of
        true -> Nm;
        false -> al_sub(Nm, (Sl + 1), al_len(Nm))
    end.

%% Module a qualified lowercase name belongs to, or nil for an unqualified one.
xa_tr_name_mod(Nm) ->
    Sl = xa_mod_last_slash(Nm, 0, -1),
    case (Sl =< 0) of
        true -> nil;
        false -> al_sub(Nm, 0, Sl)
    end.

%% Tests whether a declared trait or trait-method name is a plain name, or the `mod/name` form module flattening
%% gives a declaration written inside `(module ...)`: one `/`, a valid module name before it and a non-empty base
%% name after it. User source can spell neither (`xa-mod-rw-mem-name` rejects a `/` in a declared name), so this
%% keeps a forged qualified name out of the trait table.
xa_tr_qual_name_ok_p(Nm) ->
    Sl = xa_mod_last_slash(Nm, 0, -1),
    case (al_len(Nm) =:= 0) of
        true -> nil;
        false -> case (Sl < 0) of
            true -> true;
            false -> case ((Sl =:= 0) orelse (Sl =:= (al_len(Nm) - 1))) of
                true -> nil;
                false -> case (string_find(al_sub(Nm, 0, Sl), "/", 0) >= 0) of
                    true -> nil;
                    false -> xa_mod_valid_name_p(al_sub(Nm, 0, Sl))
                end
            end
        end
    end.

%% Builds the impl helper name `__xat_impl_<trait>_<type>_<method>` of the shared naming contract from an
%% already-mangled type component, which is one z-encoded name for a named target and the `_`-joined components
%% of the constructor and its arguments for a structured one (`list_i64`).
xa_tr_impl_name_c(Tr, Comp, M) ->
    ("__xat_impl_" ++ (xa_tr_zenc(Tr) ++ ("_" ++ (Comp ++ ("_" ++ xa_tr_zenc(xa_tr_base_name(M))))))).

%% Builds the impl helper name `__xat_impl_<trait>_<type>_<method>` of the shared naming contract. The method
%% component is the trait's own base name: a trait declared inside `(module m ...)` names its methods `m/cmp`
%% and an impl written inside another module defines them under its own prefix, while both describe the one
%% method `cmp` of the one trait `m/Ord`, whose qualified name already keeps the helper apart from every other
%% trait's.
xa_tr_impl_name(Tr, Ty, M) ->
    xa_tr_impl_name_c(Tr, xa_tr_zenc(Ty), M).

%% Name of the template definition one method of a parameterized impl lowers to. The template is an ordinary
%% constrained generic over the impl's own type parameters, from which Pass B monomorphizes the
%% `__xat_impl_<trait>_<target>_<method>` helper of each concrete target type it is asked for.
xa_tr_bimpl_name(Tr, Hcomp, M) ->
    ("__xat_bimpl_" ++ (xa_tr_zenc(Tr) ++ ("_" ++ (Hcomp ++ ("_" ++ xa_tr_zenc(xa_tr_base_name(M))))))).

%% Tests whether a lowered name is a parameterized impl's method template. Pass B registers one as a
%% constrained generic even when the impl constrains none of its type parameters, so an unconstrained blanket
%% impl is monomorphized through the same worklist as a constrained one.
xa_tr_bimpl_name_p(Nm) ->
    ((not (Nm =:= nil orelse Nm =:= [])) andalso
        (al_len(Nm) > 12) andalso
        (al_sub(Nm, 0, 12) =:= "__xat_bimpl_")).

%% Appends one `_<component>` per concrete type argument of a monomorphized instance.
xa_tr_spec_sfx(Comps, Acc) ->
    case (Comps =:= nil orelse Comps =:= []) of
        true -> Acc;
        false -> xa_tr_spec_sfx(al_cdr(Comps), (Acc ++ ("_" ++ al_car(Comps))))
    end.

%% Builds the specialization name `<fn>__xat_<type>...` of the shared naming contract from the mangled
%% components of its concrete type arguments.
xa_tr_spec_name(Fn, Comps) ->
    (string:lowercase(Fn) ++ ("__xat" ++ xa_tr_spec_sfx(Comps, ""))).

%% Builds the name `<fn>__xat__chk` of a template's abstract check copy. Its empty first type component sets it
%% apart from every specialization, whose components are never empty.
xa_tr_chk_name(Fn) ->
    (string:lowercase(Fn) ++ "__xat__chk").

%% Primitive types a trait may be implemented for, alongside named struct and ADT types. `int` and `num` are the
%% long-form spellings of the numeric builtins: an impl may target either, and a trait method signature or a
%% specialization may name either. Each keys as itself, so `int` and `i64` never share one impl.
xa_tr_prim_type_p(S) ->
    xa_str_in(S, "i64", "f64", "str", "sym", "bool", "int", "num").

%% Tests whether a type expression is a `(struct X)` reference, the spelling the alias expander gives a bare struct
%% or ADT name inside an alias body.
xa_tr_struct_ref_p(Ty) ->
    ((is_list(Ty) andalso Ty =/= []) andalso
        is_atom(al_car(Ty)) andalso
        (not al_null(al_car(Ty))) andalso
        (string:lowercase(al_str(al_car(Ty))) =:= "struct") andalso
        al_pairp(al_cdr(Ty)) andalso
        al_null(al_cdr(al_cdr(Ty))) andalso
        is_atom(al_car(al_cdr(Ty))) andalso
        (not al_null(al_car(al_cdr(Ty))))).

%% Returns the lowercase name of a named type expression (a `(struct X)` reference names `x`), or nil for compound
%% and non-type shapes.
xa_tr_tyname(Ty) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> nil;
        false -> case is_atom(Ty) of
            true -> string:lowercase(al_str(Ty));
            false -> case al_truthy(xa_tr_struct_ref_p(Ty)) of
                true -> string:lowercase(al_str(al_car(al_cdr(Ty))));
                false -> nil
            end
        end
    end.

%% Renders a type expression for an error message or for structural type comparison.
xa_tr_ty_show(Ty) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> "?";
        false -> case is_atom(Ty) of
            true -> al_str(Ty);
            false -> case is_list(Ty) of
                true -> Ty;
                false -> format_sexp(Ty)
            end
        end
    end.

%% Case-insensitive structural key of a type expression, the comparison used by every signature check. A
%% `(struct X)` reference left by alias expansion keys as `x`, the type it names, and every structural record keys
%% in its canonical field order, so two spellings of one record type share one key.
xa_tr_ty_key(Ty) ->
    string:lowercase(xa_tr_ty_show(xa_tr_unstruct(xa_tr_rec_canon(Ty), nil))).

%% Canonical spelling of a type expression: every `(record ...)` inside it with its fields sorted by key label
%% (`&open`, its row variable and `!record` kept, via Feature B's `xa-rec-sort-raw`); the identity when none.
xa_tr_rec_canon(Ty) ->
    case al_truthy(xa_tr_has_rec_p([Ty])) of
        true -> xa_rec_sort_raw(Ty);
        false -> Ty
    end.

%% Explicit-stack test for a `record` / `!record` head anywhere inside a type expression.
xa_tr_has_rec_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_null(al_pairp(al_car(Stk))) of
            true -> xa_tr_has_rec_p(al_cdr(Stk));
            false -> case al_truthy(xa_rec_type_p(al_car(Stk))) of
                true -> true;
                false -> xa_tr_has_rec_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))])
            end
        end
    end.

%% Replaces every `(struct X)` reference inside a type expression with `X` itself, unless `X` is one of the type
%% variables `tvs` in scope (there the reference is what keeps the struct apart from the variable).
xa_tr_unstruct(Ty, Tvs) ->
    case al_null((is_list(Ty) andalso Ty =/= [])) of
        true -> Ty;
        false -> case al_truthy(xa_tr_struct_ref_p(Ty)) of
            true -> case al_truthy(xa_str_in_list_p(string:lowercase(al_str(al_car(al_cdr(Ty)))), Tvs)) of
                true -> Ty;
                false -> al_car(al_cdr(Ty))
            end;
            false -> xa_tr_unstruct_list(Ty, Tvs, nil)
        end
    end.

%% Spine walk of `xa-tr-unstruct`, preserving a dotted tail.
xa_tr_unstruct_list(Xs, Tvs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> xa_tr_rev_onto(Acc, Xs);
            false -> xa_tr_unstruct_list(al_cdr(Xs), Tvs, al_cons(xa_tr_unstruct(al_car(Xs), Tvs), Acc))
        end
    end.

%% Canonical identity of an impl target type: the lowercase name of a named type, or the structural key of a
%% constructor application such as `(list i64)`. It keys the `i:` impl table and the `im:` method table, so a
%% concrete impl and the call site that dispatches to it always agree on one spelling for one type.
xa_tr_ty_ident(Ty) ->
    Nm = xa_tr_tyname(Ty),
    case (not (Nm =:= nil orelse Nm =:= [])) of
        true -> Nm;
        false -> case (is_list(Ty) andalso Ty =/= []) of
            true -> xa_tr_ty_key(Ty);
            false -> nil
        end
    end.

%% Mangled name component of a type expression: a named type gives its own z-encoding, and a constructor
%% application joins the z-encoded head and arguments with `_`, so `(list i64)` reads `list_i64` and
%% `(pair i64 str)` reads `pair_i64_str`. A `_` separator is the one byte a component may contain that a
%% z-encoded name may not, so two types of different nesting could in principle share a component;
%% `xa-tr-chk-impl-name-uniq` and `xa-tr-enqueue` compare the canonical owner key and reject that fail-closed,
%% which keeps one generated helper from silently answering two targets. Records mangle in canonical field order,
%% and the empty closed record `(record)` reads `record`. An argument no component spells gets one anyway
%% (`xa-tr-ty-arg-comp`), so `(list (fn (i64) i64))` reads `list_fn_z28i64z29_i64`. Every `(struct X)` reference is
%% read as `X` first, as `xa-tr-ty-key` reads it, so an alias-expanded `(fn ((struct Pt) i64) i64)` and the written
%% `(fn (Pt i64) i64)` share one component. nil for a non-type shape.
xa_tr_ty_comp(Ty) ->
    xa_tr_ty_comp_1(xa_tr_unstruct(xa_tr_rec_canon(Ty), nil)).

%% Worker of `xa-tr-ty-comp` over an already canonical type expression with no `(struct X)` reference.
xa_tr_ty_comp_1(Ty) ->
    Nm = xa_tr_tyname(Ty),
    case (not (Nm =:= nil orelse Nm =:= [])) of
        true -> xa_tr_zenc(Nm);
        false -> case (al_truthy(xa_rec_type_p(Ty)) andalso al_null(al_cdr(Ty))) of
            true -> xa_tr_zenc(string:lowercase(al_str(al_car(Ty))));
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                al_truthy(xa_proper_list_p(Ty)) andalso
                is_atom(al_car(Ty)) andalso
                (not al_null(al_car(Ty))) andalso
                al_pairp(al_cdr(Ty))) of
                true -> xa_tr_ty_comp_args(al_cdr(Ty), xa_tr_zenc(al_str(al_car(Ty))));
                false -> nil
            end
        end
    end.

%% Appends one `_<component>` per type argument of a constructor application (`xa-tr-ty-arg-comp`).
xa_tr_ty_comp_args(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (al_null((is_list(Xs) andalso Xs =/= [])) orelse (Acc =:= nil orelse Acc =:= [])) of
            true -> nil;
            false -> xa_tr_ty_comp_args(al_cdr(Xs), xa_tr_ty_comp_join(Acc, xa_tr_ty_arg_comp(al_car(Xs))))
        end
    end.

%% Component of one constructor argument: its own (`xa-tr-ty-comp-1`), else the z-encoding of its printed form (`()`
%% for nil) for a shape no component spells, such as a `fn` type's parameter list `(i64)`, `()` or
%% `((list i64) str)`, a pure `()` effect set or a literal vector length. Printing is injective under the One Reader
%% rule and the encoding holds no `_`, so no two such arguments share a component; a printed form can still meet a type
%% name (`(i64)` and a struct named `|(i64)|`) or a `_` join, which the owner-key checks above and in
%% `xa-trdyn-thunk` reject.
xa_tr_ty_arg_comp(X) ->
    C = xa_tr_ty_comp_1(X),
    case (not (C =:= nil orelse C =:= [])) of
        true -> C;
        false -> case (X =:= nil orelse X =:= []) of
            true -> xa_tr_zenc("()");
            false -> xa_tr_zenc(format_sexp(X))
        end
    end.

%% Joins one more mangled component onto a constructor's; a nil component (none since `xa-tr-ty-arg-comp`) propagates.
xa_tr_ty_comp_join(Acc, C) ->
    case (C =:= nil orelse C =:= []) of
        true -> nil;
        false -> (Acc ++ ("_" ++ C))
    end.

%% Arity of a built-in impl target constructor, or -1 when the head names no built-in container. These are the
%% container types a parameterized or structured impl may target besides the program's own generic types.
xa_tr_ctor_arity(H) ->
    case al_truthy(xa_str_in(H, "list", "vec", "pvec", "?")) of
        true -> 1;
        false -> case (H =:= "pair") of
            true -> 2;
            false -> -1
        end
    end.

%% Diagnostic for a structured impl target whose constructor is applied to the wrong number of arguments.
xa_tr_ctor_arity_err(H, N, Tdisp, Tydisp) ->
    error(("Impl error: target " ++ (Tydisp ++ (" of trait " ++ (Tdisp ++ (" applies " ++ (H ++ (" to " ++ (al_str(N) ++ " type arguments"))))))))).

%% Validates the constructor of a structured impl target: one of the built-in containers at its own arity, or a
%% declared generic struct or ADT at its declared arity. A type seeded from a sibling interface publishes no
%% arity, so any non-empty one is accepted there and the typechecker reports a wrong one.
xa_tr_chk_ctor(H, N, Tdisp, Tydisp, Ctx) ->
    A = xa_tr_ctor_arity(H),
    Hit = xa_avl_get(("tyn:" ++ H), Ctx),
    case (A >= 0) of
        true -> case (A =:= N) of
            true -> true;
            false -> xa_tr_ctor_arity_err(H, N, Tdisp, Tydisp)
        end;
        false -> case al_null(xa_sb_has_p(("ty:" ++ H), Ctx)) of
            true -> error(("Impl error: unknown target constructor " ++ (H ++ (" in " ++ (Tydisp ++ (" for trait " ++ Tdisp))))));
            false -> case ((Hit =:= nil orelse Hit =:= []) orelse (al_cdr(Hit) =:= N)) of
                true -> true;
                false -> xa_tr_ctor_arity_err(H, N, Tdisp, Tydisp)
            end
        end
    end.

%% Records the program's type aliases in the trait table when it has any: its own `(type ...)` declarations and the
%% `__xa_type_meta` records of the sibling interface `xa-tr-seed-ctx` stashed, with the struct and ADT names they
%% may not shadow. Pass A runs before the alias pass, so it expands trait signatures, impl signatures and field
%% types with the same tables the alias pass then applies to the rest of the program.
xa_tr_alias_env(Forms, Ctx) ->
    Hit = xa_avl_get(" ?ifm", Ctx),
    Ifm = case (Hit =:= nil orelse Hit =:= []) of
        true -> nil;
        false -> al_cdr(Hit)
    end,
    case al_null(xa_ta_has_alias_p(Forms, Ifm)) of
        true -> Ctx;
        false ->
            Sdmap = xa_ta_collect_sd_loop(Ifm, xa_ta_collect_sd_loop(Forms, nil)),
            Tamap = al_car(xa_ta_collect_aliases(Forms, Sdmap, xa_ta_seed_metas(Ifm, Sdmap, nil), nil)),
            Ctx1 = xa_avl_put(" ?ta", al_cons(Sdmap, Tamap), Ctx),
            xa_tr_exp_seeded(xa_avl_keys_stk([Ctx1], nil), Ctx1)
    end.

%% Re-reads every trait seeded from a sibling interface through the alias tables, so a sibling's signature written
%% against an alias it exports compares like this unit's own (expansion is idempotent on expanded types).
xa_tr_exp_seeded(Ks, Ctx) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Ctx;
        false ->
            K = al_car(Ks),
            Hit = case (is_list(K) andalso (al_len(K) > 2) andalso (al_sub(K, 0, 2) =:= "t:")) of
                true -> xa_avl_get(K, Ctx);
                false -> nil
            end,
            xa_tr_exp_seeded(
                al_cdr(Ks),
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> Ctx;
                    false ->
                        Rec = al_cdr(Hit),
                        xa_avl_put(
                            K,
                            [al_nth(0, Rec) | [al_nth(1, Rec) | al_cons(xa_tr_exp_recs(al_nth(2, Rec), xa_trmp_trec_tps(Rec), Ctx, nil), al_cdr(al_cdr(al_cdr(Rec))))]],
                            Ctx
                        )
                end
            )
    end.

%% Expands the type aliases of one type expression the trait passes compare, the type variables `tvs` in scope
%% shadowing aliases of the same name, and unwraps the `(struct X)` references expansion writes. The identity
%% when the program declares no alias.
xa_tr_exp_ty(Ty, Tvs, Ctx) ->
    Ta = xa_avl_get(" ?ta", Ctx),
    case ((Ta =:= nil orelse Ta =:= []) orelse (Ty =:= nil orelse Ty =:= [])) of
        true -> Ty;
        false ->
            xa_tr_unstruct(
                xa_ta_rw_type(
                    Ty,
                    xa_ta_tpset_submap(Tvs, nil),
                    al_car(al_cdr(Ta)),
                    al_cdr(al_cdr(Ta)),
                    xa_ta_type_lim(0)
                ),
                Tvs
            )
    end.

%% Expands the declared type of every `(name . type)` parameter pair.
xa_tr_exp_params(Ps, Tvs, Ctx, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_tr_exp_params(
                al_cdr(Ps),
                Tvs,
                Ctx,
                al_cons(al_cons(al_car(al_car(Ps)), xa_tr_exp_ty(al_cdr(al_car(Ps)), Tvs, Ctx)), Acc)
            )
    end.

%% Re-reads a trait's method signatures after alias expansion (the trait parameter shadowing any alias of the same
%% name), so call sites, impl checks and interface metadata all see the types the alias pass gives the program: a
%% `(k Num)` parameter under `(type Num i64)` then accepts an `i64` argument as an ordinary function does. A
%% defaulted method keeps its body in the eighth slot untouched: only its signature is expanded.
xa_tr_exp_recs(Recs, Tp, Ctx, Acc) ->
    case al_null(xa_avl_get(" ?ta", Ctx)) of
        true -> Recs;
        false -> case (Recs =:= nil orelse Recs =:= []) of
            true -> lists:reverse(Acc);
            false -> R = al_car(Recs),
            Tvs = case (is_list(Tp) andalso Tp =/= []) of
                true -> Tp;
                false -> [Tp]
            end,
            xa_tr_exp_recs(
                al_cdr(Recs),
                Tp,
                Ctx,
                al_cons([
                    al_nth(0, R),
                    al_nth(1, R),
                    xa_tr_exp_params(al_nth(2, R), Tvs, Ctx, nil),
                    xa_tr_exp_ty(al_nth(3, R), Tvs, Ctx),
                    al_nth(4, R),
                    al_nth(5, R),
                    xa_nth_safe(6, R),
                    xa_nth_safe(7, R),
                    xa_nth_safe(8, R)
                ], Acc)
            )
        end
    end.

%% Lowercase names of the type parameters of a struct or ADT header `(Name a ...)`, nil for a plain name.
xa_tr_hdr_tvs(Hdr, Acc) ->
    case al_null((is_list(Hdr) andalso Hdr =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (is_atom(al_car(Hdr)) andalso (not al_null(al_car(Hdr)))) of
            true -> xa_tr_hdr_tvs(al_cdr(Hdr), al_cons(string:lowercase(al_str(al_car(Hdr))), Acc));
            false -> xa_tr_hdr_tvs(al_cdr(Hdr), Acc)
        end
    end.

%% Tests whether any `!`-prefixed uniqueness or effect token appears inside a type expression.
xa_tr_has_bang_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (X =:= nil orelse X =:= []) of
                true -> xa_tr_has_bang_loop(Rem);
                false -> case is_atom(X) of
                    true -> case (al_truthy(xa_sym_bang_p(X)) andalso al_null(xa_tref_efftok_p(X))) of
                        true -> true;
                        false -> xa_tr_has_bang_loop(Rem)
                    end;
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> xa_tr_has_bang_loop([al_car(X) | al_cons(al_cdr(X), Rem)]);
                        false -> xa_tr_has_bang_loop(Rem)
                    end
                end
            end
    end.

%% Entry point of the `!unique` / `!effect` ban inside trait method parameter and return types.
xa_tr_has_bang_p(X) ->
    xa_tr_has_bang_loop([X]).

%% Substitutes one type-parameter name with a concrete type inside a declared type expression.
xa_tr_subst_tp(Ty, Tp, Tysym) ->
    case (Tp =:= nil orelse Tp =:= []) of
        true -> xa_trmp_subst_mode(Ty, Tysym);
        false -> case (Ty =:= nil orelse Ty =:= []) of
            true -> Ty;
            false -> case is_atom(Ty) of
                true -> case (string:lowercase(al_str(Ty)) =:= Tp) of
                    true -> Tysym;
                    false -> Ty
                end;
                false -> case (is_list(Ty) andalso Ty =/= []) of
                    true -> al_cons(xa_tr_subst_tp1(al_car(Ty), Tp, Tysym), xa_tr_subst_tp1(al_cdr(Ty), Tp, Tysym));
                    false -> Ty
                end
            end
        end
    end.

%% Indirection keeping `xa-tr-subst-tp` free of non-tail direct self-recursion.
xa_tr_subst_tp1(Ty, Tp, Tysym) ->
    xa_tr_subst_tp(Ty, Tp, Tysym).

%% Substitutes a whole type-parameter environment inside a declared type expression.
xa_tr_subst_env(Ty, Tyenv) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> Ty;
        false -> case is_atom(Ty) of
            true -> Hit = xa_avl_get(string:lowercase(al_str(Ty)), Tyenv),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> Ty;
                false -> al_cdr(Hit)
            end;
            false -> case (is_list(Ty) andalso Ty =/= []) of
                true -> al_cons(xa_tr_subst_one(al_car(Ty), Tyenv), xa_tr_subst_one(al_cdr(Ty), Tyenv));
                false -> Ty
            end
        end
    end.

%% Indirection keeping `xa-tr-subst-env` free of non-tail direct self-recursion.
xa_tr_subst_one(Ty, Tyenv) ->
    xa_tr_subst_env(Ty, Tyenv).

%% Flattens a `(!io !fs)` capability list into lowercase names for order-insensitive comparison.
xa_tr_norm_effs_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xa_tr_norm_effs_loop(al_cdr(Xs), al_cons(string:lowercase(al_str(al_car(Xs))), Acc));
            false -> lists:reverse(Acc)
        end
    end.

%% Normalizes the optional effect clause of a trait or impl method into a comparable name list.
xa_tr_norm_effs(Has, Raw) ->
    case (Has =:= nil orelse Has =:= []) of
        true -> nil;
        false -> case is_atom(Raw) of
            true -> [string:lowercase(al_str(Raw))];
            false -> xa_tr_norm_effs_loop(Raw, nil)
        end
    end.

%% Tests membership of one effect name inside a normalized clause.
xa_tr_eff_member_p(E, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (E =:= al_car(Xs)) of
            true -> true;
            false -> xa_tr_eff_member_p(E, al_cdr(Xs))
        end
    end.

%% Tests that every effect of the first clause appears in the second.
xa_tr_eff_subset_p(As, Bs) ->
    case (As =:= nil orelse As =:= []) of
        true -> true;
        false -> case al_truthy(xa_tr_eff_member_p(al_car(As), Bs)) of
            true -> xa_tr_eff_subset_p(al_cdr(As), Bs);
            false -> nil
        end
    end.

%% Compares two effect clauses as sets so declaration order never changes acceptance.
xa_tr_eff_same_p(As, Bs) ->
    case al_truthy(xa_tr_eff_subset_p(As, Bs)) of
        true ->
            xa_tr_eff_subset_p(Bs, As);
        false -> nil
    end.

%% Validates one typed trait method parameter, returning `(name . type)`. A parameter may not be named `result`,
%% the name a contract gives the return value: carried onto an impl, an `ensures` clause would read the argument.
xa_tr_parse_param(P, Mdisp, Tdisp) ->
    case ((is_list(P) andalso P =/= []) andalso
        al_truthy(xa_proper_list_p(P)) andalso
        is_atom(al_car(P)) andalso
        al_pairp(al_cdr(P)) andalso
        al_null(al_cdr(al_cdr(P)))) of
        true ->
            case (string:lowercase(al_str(al_car(P))) =:= "result") of
                true -> error(("Trait error: method " ++ (Mdisp ++ (" of trait " ++ (Tdisp ++ " may not name a parameter result (result names the return value in contracts)")))));
                false -> al_cons(string:lowercase(al_str(al_car(P))), al_nth(1, P))
            end;
        false -> error(("Trait error: method " ++ (Mdisp ++ (" of trait " ++ (Tdisp ++ " requires typed parameters ((x a) ...)")))))
    end.

%% Tests whether a parameter list binds the name `result`.
xa_tr_params_bind_result_p(Ps) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(Ps)) andalso (string:lowercase(al_str(al_car(Ps))) =:= "result")) of
            true -> true;
            false -> case (al_pairp(al_car(Ps)) andalso
                is_atom(al_car(al_car(Ps))) andalso
                (string:lowercase(al_str(al_car(al_car(Ps)))) =:= "result")) of
                true -> true;
                false -> xa_tr_params_bind_result_p(al_cdr(Ps))
            end
        end
    end.

%% Collects and validates the typed parameter list of one trait method.
xa_tr_parse_params(Ps, Mdisp, Tdisp, Seen, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> error(("Trait error: method " ++ (Mdisp ++ (" of trait " ++ (Tdisp ++ " has a malformed parameter list")))));
            false -> Pr = xa_tr_parse_param(al_car(Ps), Mdisp, Tdisp),
            _Dup = case al_truthy(xa_sb_has_p(al_car(Pr), Seen)) of
                true -> error(("Trait error: duplicate parameter " ++ (al_car(Pr) ++ (" in method " ++ (Mdisp ++ (" of trait " ++ Tdisp))))));
                false -> true
            end,
            xa_tr_parse_params(al_cdr(Ps), Mdisp, Tdisp, xa_avl_put(al_car(Pr), true, Seen), al_cons(Pr, Acc))
        end
    end.

%% Index of the first parameter declared with the trait's own type parameter: the dispatch position.
xa_tr_disp_idx(Ps, Tp, I) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> -1;
        false -> case (xa_tr_tyname(al_cdr(al_car(Ps))) =:= Tp) of
            true -> I;
            false -> xa_tr_disp_idx(al_cdr(Ps), Tp, (I + 1))
        end
    end.

%% Tests whether a lowercase name belongs to the language itself: a runtime builtin, a special form or definition
%% keyword, a builtin type, a public embedded-stdlib helper, or a contract or declaration keyword. Calls resolve
%% by head name, so a trait method so named would redirect every ordinary call of the builtin (in this unit and in
%% every sibling seeded with the trait) to an impl of the trait author's choosing.
xa_tr_builtin_name_p(Nm) ->
    case (not al_null(xa_builtin_info(Nm))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_mac_thread_bad_head_p(Nm) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_chk_shape_special_p(Nm) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xa_builtin_type_name_p(Nm) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xa_pub_std_name_p(Nm) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            xa_str_in(
                                                Nm,
                                                "t",
                                                "nil",
                                                "result",
                                                "requires",
                                                "ensures",
                                                "decreases",
                                                "trait",
                                                "impl",
                                                "type",
                                                "extern-c",
                                                "export-c",
                                                "law",
                                                "bidi-law",
                                                "verify-theorem",
                                                "->"
                                            )
                                    end
                            end
                    end
            end
    end.

%% Tests whether a datum is a capability clause: a `!cap` symbol or a list headed by one.
xa_tr_cap_spec_p(X) ->
    case xa_sym_bang_p(X) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(X) andalso X =/= []) of true -> xa_sym_bang_p(al_car(X)); false -> nil end
    end.

%% Validates the contract clauses that may follow a trait method's return type and effect clause: each must be a
%% `(requires e)`, `(ensures e)` or `(decreases e ...)` form; anything else is a malformed effect clause.
xa_tr_chk_contracts(Cs, Mdisp, Tdisp) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> true;
        false -> case ((is_list(Cs) andalso Cs =/= []) andalso
            al_pairp(al_car(Cs)) andalso
            al_truthy(xa_proper_list_p(al_car(Cs))) andalso
            is_atom(al_car(al_car(Cs))) andalso
            al_pairp(al_cdr(al_car(Cs))) andalso
            al_truthy(xa_str_in(string:lowercase(al_str(al_car(al_car(Cs)))), "requires", "ensures", "decreases"))) of
            true -> xa_tr_chk_contracts(al_cdr(Cs), Mdisp, Tdisp);
            false -> error(("Trait error: method " ++ (Mdisp ++ (" of trait " ++ (Tdisp ++ " has a malformed effect clause")))))
        end
    end.

%% Validates one trait method form `(m ((x a) ...) -> R [!eff] [(requires ...) (ensures ...) ...])` into
%% `(mlow mdisp params ret effs dispatch-index contracts)`. The method name may not contain `/`, take a reserved
%% `__xat_` name, or name a builtin, so a trait can never capture a module helper or a builtin call.
xa_tr_parse_method(M, Tdisp, Tp) ->
    _Sh = case ((is_list(M) andalso M =/= []) andalso
        al_truthy(xa_proper_list_p(M)) andalso
        is_atom(al_car(M)) andalso
        (not al_null(al_car(M))) andalso
        al_pairp(al_cdr(M))) of
        true -> true;
        false -> error(("Trait error: malformed method in trait " ++ Tdisp))
    end,
    Mdisp = al_str(al_car(M)),
    Mlow = string:lowercase(Mdisp),
    _Nm = case ((al_len(Mdisp) =:= 0) orelse
        al_null(xa_tr_qual_name_ok_p(Mlow)) orelse
        al_truthy(xa_sym_bang_p(al_car(M)))) of
        true -> error(("Trait error: invalid method name " ++ (Mdisp ++ (" in trait " ++ Tdisp))));
        false -> case al_truthy(xa_tr_reserved_name_p(Mlow)) of
            true -> error(("Trait error: forbidden internal compiler name " ++ (Mlow ++ ": the __xat_ prefix is reserved for trait lowering")));
            false -> case al_truthy(xa_tr_builtin_name_p(xa_tr_base_name(Mlow))) of
                true -> error(("Trait error: method " ++ (Mdisp ++ (" of trait " ++ (Tdisp ++ " may not take the name of a builtin, special form or keyword")))));
                false -> true
            end
        end
    end,
    Ps = al_nth(1, M),
    Rest = al_cdr(al_cdr(M)),
    _Ret = case ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (al_str(al_car(Rest)) =:= "->") andalso
        al_pairp(al_cdr(Rest))) of
        true -> true;
        false -> error(("Trait error: method " ++ (Mdisp ++ (" of trait " ++ (Tdisp ++ " must declare a return type")))))
    end,
    Ret = al_nth(1, Rest),
    Tail = al_cdr(al_cdr(Rest)),
    Has = case (is_list(Tail) andalso Tail =/= []) of
        true ->
            xa_tr_cap_spec_p(al_car(Tail));
        false -> nil
    end,
    Ctrs = case al_truthy(Has) of
        true -> al_cdr(Tail);
        false -> Tail
    end,
    _Eok = xa_tr_chk_contracts(Ctrs, Mdisp, Tdisp),
    Effs = xa_tr_norm_effs(
        Has,
        case al_truthy(Has) of
            true -> al_car(Tail);
            false -> nil
        end
    ),
    _Bor = xa_bor_chk_trait_sig(Ps, Ret, Mdisp, Tdisp),
    _Bang = case (al_truthy(xa_tr_has_bang_p(Ps)) orelse al_truthy(xa_tr_has_bang_p(Ret))) of
        true -> error(("Trait error: uniqueness annotation ! is not supported in the signature of method " ++ (Mdisp ++ (" of trait " ++ Tdisp))));
        false -> true
    end,
    Params = xa_tr_parse_params(Ps, Mdisp, Tdisp, nil, nil),
    Idx = xa_tr_disp_idx(Params, Tp, 0),
    _Idx = case (al_truthy(Tp) andalso (Idx < 0)) of
        true -> error(("Trait error: method " ++ (Mdisp ++ (" of trait " ++ (Tdisp ++ (" must take a parameter of type " ++ Tp))))));
        false -> true
    end,
    [Mlow, Mdisp, Params, Ret, Effs, Idx, Ctrs].

%% Tests whether a trait body entry is a default method definition rather than a body-less method header. The
%% head is matched by base name: module flattening qualifies the method name (`m/le`) and leaves the `def`
%% keyword bare, but a lowered form carrying an older qualified head (`m/def`) still reads as a default.
xa_tr_dmethod_p(M) ->
    case (is_list(M) andalso M =/= []) of
        true ->
            case al_truthy(xa_proper_list_p(M)) of
                true ->
                    case is_atom(al_car(M)) of
                        true ->
                            case (not al_null(al_car(M))) of
                                true ->
                                    case al_truthy(xa_str_in(xa_tr_base_name(string:lowercase(al_str(al_car(M)))), "def", "defun")) of
                                        true ->
                                            (al_pairp(al_cdr(M)) andalso
                                                is_atom(al_nth(1, M)) andalso
                                                (not al_null(al_nth(1, M))) andalso
                                                al_pairp(al_cdr(al_cdr(M))));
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

%% Splits the leading `requires` / `ensures` / `decreases` clauses off a default method body, returning
%% `(contract-clauses . remaining-body)`.
xa_tr_split_ctrs(Body, Acc) ->
    case ((is_list(Body) andalso Body =/= []) andalso
        al_pairp(al_car(Body)) andalso
        is_atom(al_car(al_car(Body))) andalso
        (not al_null(al_car(al_car(Body)))) andalso
        al_truthy(xa_str_in(string:lowercase(al_str(al_car(al_car(Body)))), "requires", "ensures", "decreases"))) of
        true -> xa_tr_split_ctrs(al_cdr(Body), al_cons(al_car(Body), Acc));
        false -> al_cons(lists:reverse(Acc), Body)
    end.

%% Validates one default method `(def m ((x a) ...) -> R [!eff] [contracts] body ...)` written inside a trait.
%% Its signature is rebuilt into the body-less header shape and validated by `xa-tr-parse-method`, so a default
%% is held to the same rules as a required method (declared return type, typed parameters, no `!unique`, a
%% parameter at the trait's own type parameter). The record's eighth slot keeps the body, which an impl that
%% omits the method inherits at its own target type.
xa_tr_parse_dmethod(M, Tdisp, Tp) ->
    Mdisp = al_str(al_nth(1, M)),
    Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(M)))),
    _R = case al_truthy(al_nth(0, Sig)) of
        true -> true;
        false -> error(("Trait error: default method " ++ (Mdisp ++ (" of trait " ++ (Tdisp ++ " must declare a return type")))))
    end,
    Sp = xa_tr_split_ctrs(al_nth(4, Sig), nil),
    Body = al_cdr(Sp),
    _B = case (is_list(Body) andalso Body =/= []) of
        true -> true;
        false -> error(("Trait error: default method " ++ (Mdisp ++ (" of trait " ++ (Tdisp ++ " has no body")))))
    end,
    Hdr = xa_append_fast(
        [al_nth(1, M), al_nth(2, M), '->', al_nth(1, Sig)],
        xa_append_fast(
            case al_truthy(al_nth(2, Sig)) of
                true -> [al_nth(3, Sig)];
                false -> nil
            end,
            al_car(Sp)
        )
    ),
    xa_append_fast(xa_tr_parse_method(Hdr, Tdisp, Tp), [Body]).

%% Validates every method of one trait, rejecting duplicates and collisions with other traits in scope. A
%% `(def m ...)` entry declares a default method, a bare `(m ((x a) ...) -> R)` entry a required one.
%% True for the two definition heads a `(trait ...)` body may use to introduce a default method. A trait method
%% is always a member of the trait, so the private `def-` and `defun-local` heads are not among them. Module
%% flattening, the interface scanner, the CLI scanners, the self-test audit and Stage-0 all answer this same
%% question, so none of them ever reads an entry as a default method that Pass A then rejects.
xa_tr_trait_def_head_p(Hn) ->
    xa_str_in(xa_tr_base_name(Hn), "def", "defun").

%% Rejects a `def-` or `defun-local` entry in a trait body by name, instead of letting it fall through to the
%% bare-signature parser and be reported as a method called `def-`.
xa_tr_chk_trait_entry(M, Tdisp) ->
    case ((is_list(M) andalso M =/= []) andalso
        is_atom(al_car(M)) andalso
        (not al_null(al_car(M))) andalso
        al_truthy(xa_str_in(xa_tr_base_name(string:lowercase(al_str(al_car(M)))), "def-", "defun-local"))) of
        true -> error(("Trait error: trait " ++ (Tdisp ++ (" may not declare a private " ++ (al_str(al_car(M)) ++ " method; every method of a trait is a member of it, so a default method is written (def ...)")))));
        false -> true
    end.

%% Parses and validates all required and default method entries of a trait declaration, rejecting duplicates.
xa_tr_parse_methods(Ms, Tdisp, Tp, Ctx, Seen, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Ms) andalso Ms =/= [])) of
            true -> error(("Trait error: malformed trait " ++ Tdisp));
            false -> _Pv = xa_tr_chk_trait_entry(al_car(Ms), Tdisp),
            Rec = case al_truthy(xa_tr_dmethod_p(al_car(Ms))) of
                true -> xa_tr_parse_dmethod(al_car(Ms), Tdisp, Tp);
                false -> xa_tr_parse_method(al_car(Ms), Tdisp, Tp)
            end,
            Mlow = al_nth(0, Rec),
            _Bal = xa_bor_chk_trait_rec(Rec, Tdisp, Ctx),
            _Dup = case al_truthy(xa_sb_has_p(Mlow, Seen)) of
                true -> error(("Trait error: duplicate method " ++ (al_nth(1, Rec) ++ (" in trait " ++ Tdisp))));
                false -> true
            end,
            Hit = case al_truthy(xa_sb_has_p(("at:" ++ Mlow), Ctx)) of
                true -> xa_avl_get(("at:" ++ Mlow), Ctx);
                false -> xa_avl_get(("m:" ++ Mlow), Ctx)
            end,
            _Col = case (Hit =:= nil orelse Hit =:= []) of
                true -> true;
                false -> error(("Trait error: method " ++ (al_nth(1, Rec) ++ (" of trait " ++ (Tdisp ++ (" collides with trait " ++ al_cdr(Hit)))))))
            end,
            xa_tr_parse_methods(al_cdr(Ms), Tdisp, Tp, Ctx, xa_avl_put(Mlow, true, Seen), al_cons(Rec, Acc))
        end
    end.

%% Registers each method of a trait in the global method-to-trait index.
xa_tr_add_methods(Recs, Tlow, Ctx) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> Ctx;
        false -> xa_tr_add_methods(al_cdr(Recs), Tlow, xa_avl_put(("m:" ++ al_nth(0, al_car(Recs))), Tlow, Ctx))
    end.

%% Fails closed when a trait method is not owned by the trait's own module: module flattening qualifies every
%% method of a trait declared inside `(module m ...)` with that module, so a record naming another module (or a
%% qualified method on an unqualified trait) could only come from a forged lowered form. A default method is
%% the one exception: module flattening puts the module prefix on the `def` keyword that heads its entry
%% rather than on the method name, so its name arrives unqualified and stays a plain global call name.
xa_tr_chk_method_mods(Recs, Tmod, Tdisp) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> true;
        false -> case (xa_tr_name_mod(al_nth(0, al_car(Recs))) =:= Tmod) of
            true -> xa_tr_chk_method_mods(al_cdr(Recs), Tmod, Tdisp);
            false -> case ((not al_null(xa_nth_safe(7, al_car(Recs)))) andalso
                al_null(xa_tr_name_mod(al_nth(0, al_car(Recs))))) of
                true -> xa_tr_chk_method_mods(al_cdr(Recs), Tmod, Tdisp);
                false -> error(("Trait error: method " ++ (al_nth(1, al_car(Recs)) ++ (" of trait " ++ (Tdisp ++ " is not owned by the module declaring the trait")))))
            end
        end
    end.

%% Bound on the supertrait closure walk, so a forged or future cyclic trait table stops instead of looping.
xa_tr_super_cap() ->
    256.

%% Tests whether a trait body entry is the `:super` keyword introducing the supertrait clause.
xa_tr_super_kw_p(X) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (string:lowercase(al_str(X)) =:= ":super")).

%% Splits an optional `:super <spec>` clause off a trait body, returning `(spec-entries . remaining-methods)`.
%% A single supertrait may be written `(Eq a)` and several `((Eq a) (Show a))`; the two are told apart by
%% whether the first element of the spec is the trait name or a nested clause.
xa_tr_split_super(Xs, Disp) ->
    case al_null(case (is_list(Xs) andalso Xs =/= []) of true -> xa_tr_super_kw_p(al_car(Xs)); false -> nil end) of
        true -> al_cons(nil, Xs);
        false ->
            _P = case al_pairp(al_cdr(Xs)) of
                true -> true;
                false -> error(("Trait error: trait " ++ (Disp ++ " declares :super with no supertrait")))
            end,
            Spec = al_nth(1, Xs),
            _S = case ((is_list(Spec) andalso Spec =/= []) andalso al_truthy(xa_proper_list_p(Spec))) of
                true -> true;
                false -> error(("Trait error: trait " ++ (Disp ++ " has a malformed :super clause")))
            end,
            Entries = case is_atom(al_car(Spec)) of
                true -> [Spec];
                false -> Spec
            end,
            al_cons(Entries, al_cdr(al_cdr(Xs)))
    end.

%% Validates one `(Super a)` entry of a `:super` clause into the supertrait's lowercase name: the name must be
%% a trait already declared (a module-qualified `m/Eq` included) and must be applied to the declaring trait's
%% own type parameter, so a supertrait can never constrain an unrelated type.
xa_tr_super_name(E, Disp, Tp, Low, Ctx) ->
    _Sh = case ((is_list(E) andalso E =/= []) andalso
        al_truthy(xa_proper_list_p(E)) andalso
        is_atom(al_car(E)) andalso
        (not al_null(al_car(E))) andalso
        al_pairp(al_cdr(E)) andalso
        al_null(al_cdr(al_cdr(E))) andalso
        is_atom(al_nth(1, E)) andalso
        (not al_null(al_nth(1, E)))) of
        true -> true;
        false -> error(("Trait error: trait " ++ (Disp ++ " has a malformed :super clause")))
    end,
    Sdisp = al_str(al_car(E)),
    Slow = string:lowercase(Sdisp),
    _Tv = case (string:lowercase(al_str(al_nth(1, E))) =:= Tp) of
        true -> true;
        false -> error(("Trait error: supertrait " ++ (Sdisp ++ (" of trait " ++ (Disp ++ (" must be applied to the type parameter " ++ Tp))))))
    end,
    _Self = case (Slow =:= Low) of
        true -> error(("Trait error: trait " ++ (Disp ++ " is its own supertrait")));
        false -> true
    end,
    _K = case al_truthy(xa_sb_has_p(("t:" ++ Slow), Ctx)) of
        true -> true;
        false -> error(("Trait error: unknown supertrait " ++ (Sdisp ++ (" of trait " ++ Disp))))
    end,
    _Cy = case al_truthy(xa_tr_eff_member_p(Low, xa_tr_all_supers(Slow, Ctx))) of
        true -> error(("Trait error: supertrait cycle between " ++ (Disp ++ (" and " ++ Sdisp))));
        false -> true
    end,
    Slow.

%% Validates every entry of a `:super` clause, dropping a repeated supertrait.
xa_tr_super_names(Es, Disp, Tp, Low, Ctx, Acc) ->
    case al_null((is_list(Es) andalso Es =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            S = xa_tr_super_name(al_car(Es), Disp, Tp, Low, Ctx),
            xa_tr_super_names(
                al_cdr(Es),
                Disp,
                Tp,
                Low,
                Ctx,
                case al_truthy(xa_tr_eff_member_p(S, Acc)) of
                    true -> Acc;
                    false -> al_cons(S, Acc)
                end
            )
    end.

%% Direct supertraits recorded for one trait, nil for a trait with none and for one seeded from a sibling
%% interface (the XIF1 metadata carries no supertrait slot, so a seeded trait is read as having none).
xa_tr_supers_of(Tlow, Ctx) ->
    H = xa_avl_get(("t:" ++ Tlow), Ctx),
    case (H =:= nil orelse H =:= []) of
        true -> nil;
        false -> xa_nth_safe(3, al_cdr(H))
    end.

%% Breadth-first supertrait closure of a work list, each trait visited once and the walk bounded.
xa_tr_super_close(Work, Ctx, Seen, Acc, N) ->
    case (al_null((is_list(Work) andalso Work =/= [])) orelse (N > xa_tr_super_cap())) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_sb_has_p(al_car(Work), Seen)) of
            true -> xa_tr_super_close(al_cdr(Work), Ctx, Seen, Acc, (N + 1));
            false -> xa_tr_super_close(
                xa_append_fast(al_cdr(Work), xa_tr_supers_of(al_car(Work), Ctx)),
                Ctx,
                xa_avl_put(al_car(Work), true, Seen),
                al_cons(al_car(Work), Acc),
                (N + 1)
            )
        end
    end.

%% Every supertrait of one trait, transitively and without the trait itself: the constraints a `(a Ord)` bound
%% implies and the impls an `(impl (Ord T) ...)` must find for `T`.
xa_tr_all_supers(Tlow, Ctx) ->
    xa_tr_super_close(xa_tr_supers_of(Tlow, Ctx), Ctx, xa_avl_put(Tlow, true, nil), nil, 0).

%% Display name of a declared trait, falling back to its lowercase name for one seeded without a record.
xa_tr_trait_disp(Tlow, Ctx) ->
    H = xa_avl_get(("t:" ++ Tlow), Ctx),
    case (H =:= nil orelse H =:= []) of
        true -> Tlow;
        false -> al_nth(0, al_cdr(H))
    end.

%% Validates one `(trait (Name a) [:super ...] (method ...) ...)` declaration into the shared trait table.
xa_tr_add_trait(F, Ctx) ->
    case al_truthy(xa_trmp_trait_form_p(F)) of
        true -> xa_trmp_add_trait(F, Ctx);
        false -> xa_tr_add_trait_1(F, Ctx)
    end.

%% The Wave-T11 single-parameter path of `xa-tr-add-trait`.
xa_tr_add_trait_1(F, Ctx) ->
    Hdr = case al_pairp(al_cdr(F)) of
        true -> al_nth(1, F);
        false -> nil
    end,
    _Sh = case (al_truthy(xa_proper_list_p(F)) andalso
        (is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xa_proper_list_p(Hdr)) andalso
        is_atom(al_car(Hdr))) of
        true -> true;
        false -> error("Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...)")
    end,
    Disp = al_str(al_car(Hdr)),
    Low = string:lowercase(Disp),
    _Sp = xa_rec_chk_decl_name(Disp),
    Tps = al_cdr(Hdr),
    _Np = case ((is_list(Tps) andalso Tps =/= []) andalso al_null(al_cdr(Tps)) andalso is_atom(al_car(Tps))) of
        true -> true;
        false -> error(("Trait error: trait " ++ (Disp ++ " expects exactly 1 type parameter")))
    end,
    _Eff = case al_null(xa_sym_bang_p(al_car(Tps))) of
        true -> true;
        false -> case al_truthy(xa_tref_evar_name(al_car(Tps))) of
            true -> error(("Trait error: trait " ++ (Disp ++ " expects at least 1 type parameter")));
            false -> error(("Trait error: invalid effect parameter " ++ (al_str(al_car(Tps)) ++ (" in the header of trait " ++ Disp))))
        end
    end,
    Tpraw = al_str(al_car(Tps)),
    Tp = string:lowercase(Tpraw),
    _Tpok = case (al_truthy(xa_prim_type_name_p(Tp)) orelse (string_find(Tpraw, "/", 0) >= 0)) of
        true -> error(("Trait error: invalid type parameter " ++ (Tpraw ++ (" in trait " ++ Disp))));
        false -> true
    end,
    _Nmok = case (al_truthy(xa_builtin_type_name_p(xa_tr_base_name(Low))) orelse
        al_null(xa_tr_qual_name_ok_p(Low)) orelse
        al_truthy(xa_decl_name_bad_p(al_car(Hdr)))) of
        true -> error(("Trait error: invalid trait name " ++ Disp));
        false -> true
    end,
    _Dup = case al_truthy(xa_sb_has_p(("t:" ++ Low), Ctx)) of
        true -> error(("Trait error: duplicate trait " ++ Disp));
        false -> true
    end,
    Sp = xa_tr_split_super(al_cdr(al_cdr(F)), Disp),
    Supers = xa_tr_super_names(al_car(Sp), Disp, Tp, Low, Ctx, nil),
    Ms = al_cdr(Sp),
    _M0 = case (is_list(Ms) andalso Ms =/= []) of
        true -> true;
        false -> error(("Trait error: trait " ++ (Disp ++ " declares no methods")))
    end,
    Recs = xa_tr_exp_recs(xa_tr_parse_methods(Ms, Disp, Tp, Ctx, nil, nil), Tp, Ctx, nil),
    _Mm = xa_tr_chk_method_mods(Recs, xa_tr_name_mod(Low), Disp),
    _Ef = xa_tref_chk_trait(Recs, nil, Disp),
    Ctx1 = xa_avl_put(("t:" ++ Low), [Disp, Tp, Recs, Supers], Ctx),
    xa_tr_add_methods(Recs, Low, Ctx1).

%% Records a struct or variant field accessor so monomorphization can infer the type it reads back (after alias
%% expansion, the owner's type parameters `tvs` shadowing aliases of the same name).
xa_tr_add_fields(Owner, Fields, Tvs, Ctx) ->
    case al_null((is_list(Fields) andalso Fields =/= [])) of
        true -> Ctx;
        false ->
            Fl = al_car(Fields),
            Fname = case is_atom(Fl) of
                true -> string:lowercase(al_str(Fl));
                false -> case ((is_list(Fl) andalso Fl =/= []) andalso is_atom(al_car(Fl))) of
                    true -> string:lowercase(al_str(al_car(Fl)));
                    false -> nil
                end
            end,
            Fty = case ((is_list(Fl) andalso Fl =/= []) andalso al_pairp(al_cdr(Fl))) of
                true -> xa_tr_exp_ty(xa_nt_strip_marker(al_nth(1, Fl)), Tvs, Ctx);
                false -> nil
            end,
            Ctx1 = case (Fname =:= nil orelse Fname =:= []) of
                true -> Ctx;
                false -> xa_avl_put(("acc:" ++ (Owner ++ ("-" ++ Fname))), Fty, Ctx)
            end,
            xa_tr_add_fields(Owner, al_cdr(Fields), Tvs, Ctx1)
    end.

%% Records every ADT variant constructor and its accessors under the owning data type.
xa_tr_add_variants(Tlow, Vars, Tvs, Ctx) ->
    case al_null((is_list(Vars) andalso Vars =/= [])) of
        true -> Ctx;
        false ->
            V = al_car(Vars),
            Vlow = case is_atom(V) of
                true -> string:lowercase(al_str(V));
                false -> case ((is_list(V) andalso V =/= []) andalso is_atom(al_car(V))) of
                    true -> string:lowercase(al_str(al_car(V)));
                    false -> nil
                end
            end,
            Ctx1 = case (Vlow =:= nil orelse Vlow =:= []) of
                true -> Ctx;
                false -> xa_avl_put(("var:" ++ Vlow), Tlow, Ctx)
            end,
            Ctx2 = case (al_truthy(Vlow) andalso (is_list(V) andalso V =/= [])) of
                true ->
                    xa_trmp_note_fields(
                        ("vf:" ++ Vlow),
                        Tlow,
                        Tvs,
                        al_cdr(V),
                        xa_tr_add_fields(Vlow, al_cdr(V), Tvs, Ctx1)
                    );
                false -> Ctx1
            end,
            xa_tr_add_variants(Tlow, al_cdr(Vars), Tvs, Ctx2)
    end.

%% Display name of a user type header, or nil when the header is malformed.
xa_tr_hdr_disp(Hdr) ->
    case (Hdr =:= nil orelse Hdr =:= []) of
        true -> nil;
        false -> case is_atom(Hdr) of
            true -> al_str(Hdr);
            false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso is_atom(al_car(Hdr))) of
                true -> al_str(al_car(Hdr));
                false -> nil
            end
        end
    end.

%% Collects every user type name, constructor and accessor a trait impl or type inference may name.
xa_tr_collect_types(Forms, Ctx) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Ctx;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    Disp = xa_tr_hdr_disp(al_nth(1, F)),
                    case (al_truthy(Disp) andalso ((Hn =:= "struct") orelse (Hn =:= "defstruct"))) of
                        true -> Low = string:lowercase(Disp),
                        Tvs = xa_tr_hdr_tvs(
                            case al_pairp(al_nth(1, F)) of
                                true -> al_cdr(al_nth(1, F));
                                false -> nil
                            end,
                            nil
                        ),
                        C1 = xa_avl_put(("ty:" ++ Low), Disp, Ctx),
                        C2 = xa_avl_put(("tyn:" ++ Low), xa_list_len(Tvs), xa_avl_put(("mk:make-" ++ Low), Low, C1)),
                        xa_tr_collect_types(
                            al_cdr(Forms),
                            xa_trmp_note_fields(
                                ("mkf:make-" ++ Low),
                                Low,
                                Tvs,
                                al_cdr(al_cdr(F)),
                                xa_tr_add_fields(Low, al_cdr(al_cdr(F)), Tvs, C2)
                            )
                        );
                        false -> case (al_truthy(Disp) andalso (Hn =:= "data")) of
                            true -> Low_1 = string:lowercase(Disp),
                            Tvs_1 = xa_tr_hdr_tvs(
                                case al_pairp(al_nth(1, F)) of
                                    true -> al_cdr(al_nth(1, F));
                                    false -> nil
                                end,
                                nil
                            ),
                            C1_1 = xa_avl_put(("tyn:" ++ Low_1), xa_list_len(Tvs_1), xa_avl_put(("ty:" ++ Low_1), Disp, Ctx)),
                            xa_tr_collect_types(al_cdr(Forms), xa_tr_add_variants(Low_1, al_cdr(al_cdr(F)), Tvs_1, C1_1));
                            false -> case ((Hn =:= "__xa_struct_meta") andalso is_list(al_nth(1, F))) of
                                true -> Low_2 = string:lowercase(al_nth(1, F)),
                                xa_tr_collect_types(
                                    al_cdr(Forms),
                                    xa_avl_put(("mk:make-" ++ Low_2), Low_2, xa_avl_put(("ty:" ++ Low_2), Low_2, Ctx))
                                );
                                false -> case ((Hn =:= "__xa_data_meta") andalso is_list(al_nth(1, F))) of
                                    true -> Low_3 = string:lowercase(al_nth(1, F)),
                                    xa_tr_collect_types(al_cdr(Forms), xa_avl_put(("ty:" ++ Low_3), Low_3, Ctx));
                                    false -> case (al_truthy(Disp) andalso (Hn =:= "type")) of
                                        true -> xa_tr_collect_types(al_cdr(Forms), xa_trat_note_alias(F, Disp, Ctx));
                                        false -> xa_tr_collect_types(al_cdr(Forms), Ctx)
                                    end
                                end
                            end
                        end
                    end;
                false -> xa_tr_collect_types(al_cdr(Forms), Ctx)
            end
    end.

%% Collects and validates every `(trait ...)` declaration of the program.
xa_tr_collect_traits(Forms, Ctx) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Ctx;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "trait")) of
                true -> xa_tr_collect_traits(al_cdr(Forms), xa_tr_add_trait(F, Ctx));
                false -> xa_tr_collect_traits(al_cdr(Forms), Ctx)
            end
    end.

%% Display name of an impl target type, falling back to the lowercase name for primitives.
xa_tr_type_disp(Tylow, Ctx) ->
    Hit = case (Tylow =:= nil orelse Tylow =:= []) of
        true -> nil;
        false -> xa_avl_get(("ty:" ++ Tylow), Ctx)
    end,
    case (Hit =:= nil orelse Hit =:= []) of
        true ->
            case (Tylow =:= nil orelse Tylow =:= []) of
                true -> "?";
                false -> Tylow
            end;
        false -> al_cdr(Hit)
    end.

%% Looks up one declared method of a trait by its lowercase name.
xa_tr_find_method(Recs, Mlow) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> nil;
        false -> case (al_nth(0, al_car(Recs)) =:= Mlow) of
            true -> al_car(Recs);
            false -> case (xa_tr_base_name(al_nth(0, al_car(Recs))) =:= xa_tr_base_name(Mlow)) of
                true -> al_car(Recs);
                false -> xa_tr_find_method(al_cdr(Recs), Mlow)
            end
        end
    end.

%% Lowercase names of a parameterized impl's type parameters, read from its lowered header parameters `hps` (`a` or
%% `(a Trait ...)`), so the impl's method signatures expand aliases with those variables shadowing same-named aliases.
xa_tr_hps_names(Hps, Acc) ->
    case al_null((is_list(Hps) andalso Hps =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_pairp(al_car(Hps)) of
            true -> xa_tr_hps_names(al_cdr(Hps), al_cons(string:lowercase(al_str(al_car(al_car(Hps)))), Acc));
            false -> xa_tr_hps_names(al_cdr(Hps), al_cons(string:lowercase(al_str(al_car(Hps))), Acc))
        end
    end.

%% Validates that an impl method's declared parameters match the trait signature at the target type, both sides
%% compared after type alias expansion (the impl's type variables `tvs` shadowing aliases of the same name).
xa_tr_chk_params(Ips, Tps, Tp, Tysym, Mdisp, Tdisp, Tydisp, I, Ctx, Tvs) ->
    case ((Ips =:= nil orelse Ips =:= []) andalso (Tps =:= nil orelse Tps =:= [])) of
        true -> true;
        false -> case ((Ips =:= nil orelse Ips =:= []) orelse (Tps =:= nil orelse Tps =:= [])) of
            true -> error(("Impl error: method " ++ (Mdisp ++ (" of trait " ++ (Tdisp ++ (" for " ++ (Tydisp ++ " has the wrong parameter count")))))));
            false -> Ip = al_car(Ips),
            Want = xa_tr_subst_tp(al_cdr(al_car(Tps)), Tp, Tysym),
            _Sh = case ((is_list(Ip) andalso Ip =/= []) andalso
                al_truthy(xa_proper_list_p(Ip)) andalso
                is_atom(al_car(Ip)) andalso
                al_pairp(al_cdr(Ip))) of
                true -> true;
                false -> error(("Impl error: method " ++ (Mdisp ++ (" of trait " ++ (Tdisp ++ (" for " ++ (Tydisp ++ " requires typed parameters")))))))
            end,
            _Ty = case (xa_tr_ty_key(xa_tr_exp_ty(al_nth(1, Ip), Tvs, Ctx)) =:= xa_tr_ty_key(Want)) of
                true -> true;
                false -> error(("Impl error: parameter " ++ (al_str(al_car(Ip)) ++ (" of method " ++ (Mdisp ++ (" of trait " ++ (Tdisp ++ (" for " ++ (Tydisp ++ (" must have type " ++ xa_tr_ty_show(Want)))))))))))
            end,
            xa_tr_chk_params(al_cdr(Ips), al_cdr(Tps), Tp, Tysym, Mdisp, Tdisp, Tydisp, (I + 1), Ctx, Tvs)
        end
    end.

%% Generated name of one lowered impl method: the shared `__xat_impl_` contract for a concrete target, or the
%% `__xat_bimpl_` template name when `hps` names the type parameters of a parameterized impl.
xa_tr_method_sym(Tlow, Tycomp, Mlow, Hps) ->
    al_sym(case (Hps =:= nil orelse Hps =:= []) of
    true -> xa_tr_impl_name_c(Tlow, Tycomp, Mlow);
    false -> xa_tr_bimpl_name(Tlow, Tycomp, Mlow)
end).

%% Header of one lowered impl method: the bare helper name, or a constrained generic header over the type
%% parameters of a parameterized impl.
xa_tr_method_hdr(Nm, Hps) ->
    case (Hps =:= nil orelse Hps =:= []) of
        true -> Nm;
        false -> al_cons(Nm, Hps)
    end.

%% Lowers one impl method `def` to its mangled definition after checking it against the trait signature.
xa_tr_lower_method(D, Trec, Tlow, Tdisp, Tycomp, Tydisp, Tysym, Hps, Seen, Ctx) ->
    _Sh = case ((is_list(D) andalso D =/= []) andalso
        is_atom(al_car(D)) andalso
        al_truthy(xa_proper_list_p(D)) andalso
        al_truthy(xa_str_in(string:lowercase(al_str(al_car(D))), "def", "defun", "def-", "defun-local")) andalso
        al_pairp(al_cdr(D)) andalso
        is_atom(al_nth(1, D)) andalso
        al_pairp(al_cdr(al_cdr(D)))) of
        true -> true;
        false -> error(("Impl error: expected (def method ((x T) ...) -> R body) in impl of trait " ++ (Tdisp ++ (" for " ++ Tydisp))))
    end,
    Mdisp = al_str(al_nth(1, D)),
    Mlow0 = string:lowercase(Mdisp),
    Tp = al_nth(1, Trec),
    Mrec = xa_tr_find_method(al_nth(2, Trec), Mlow0),
    Mlow = case (Mrec =:= nil orelse Mrec =:= []) of
        true -> Mlow0;
        false -> al_nth(0, Mrec)
    end,
    _Known = case (Mrec =:= nil orelse Mrec =:= []) of
        true -> error(("Impl error: trait " ++ (Tdisp ++ (" has no method " ++ Mdisp))));
        false -> true
    end,
    _Dup = case al_truthy(xa_sb_has_p(Mlow, Seen)) of
        true -> error(("Impl error: duplicate method " ++ (Mdisp ++ (" in impl of trait " ++ (Tdisp ++ (" for " ++ Tydisp))))));
        false -> true
    end,
    Ips = al_nth(2, D),
    Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(D)))),
    Hasret = al_nth(0, Sig),
    Rawret = al_nth(1, Sig),
    Hascap = al_nth(2, Sig),
    Rawcap = al_nth(3, Sig),
    Body = al_nth(4, Sig),
    _R = case al_truthy(Hasret) of
        true -> true;
        false -> error(("Impl error: method " ++ (Mdisp ++ (" of trait " ++ (Tdisp ++ (" for " ++ (Tydisp ++ " must declare a return type")))))))
    end,
    _B = case (is_list(Body) andalso Body =/= []) of
        true -> true;
        false -> error(("Impl error: method " ++ (Mdisp ++ (" of trait " ++ (Tdisp ++ (" for " ++ (Tydisp ++ " has no body")))))))
    end,
    _Res = case al_truthy(xa_tr_params_bind_result_p(Ips)) of
        true -> error(("Impl error: method " ++ (Mdisp ++ (" of trait " ++ (Tdisp ++ (" for " ++ (Tydisp ++ " may not name a parameter result (result names the return value in contracts)")))))));
        false -> true
    end,
    Tvs = xa_tr_hps_names(Hps, nil),
    _P = xa_tr_chk_params(Ips, al_nth(2, Mrec), Tp, Tysym, Mdisp, Tdisp, Tydisp, 0, Ctx, Tvs),
    _Cc = xa_tr_chk_ctr_capture(
        xa_nth_safe(6, Mrec),
        al_nth(2, Mrec),
        Ips,
        Mdisp,
        Tdisp,
        Tydisp,
        xa_tr_ref_tn(Ctx)
    ),
    Want = xa_tr_subst_tp(al_nth(3, Mrec), Tp, Tysym),
    _Rt = case (xa_tr_ty_key(xa_tr_exp_ty(Rawret, Tvs, Ctx)) =:= xa_tr_ty_key(Want)) of
        true -> true;
        false -> error(("Impl error: method " ++ (Mdisp ++ (" of trait " ++ (Tdisp ++ (" for " ++ (Tydisp ++ (" must return " ++ xa_tr_ty_show(Want)))))))))
    end,
    _Ef = case al_truthy(xa_tref_set_eq_p(
        xa_tref_norm(
            case al_truthy(Hascap) of
                true -> Rawcap;
                false -> nil
            end,
            nil
        ),
        xa_tref_norm(al_nth(4, Mrec), nil)
    )) of
        true -> true;
        false -> error(("Impl error: method " ++ (Mdisp ++ (" of trait " ++ (Tdisp ++ (" for " ++ (Tydisp ++ " declares effects that differ from the trait")))))))
    end,
    Nm = xa_tr_method_sym(Tlow, Tycomp, Mlow, Hps),
    Tctr = xa_tr_carry_ctrs(xa_nth_safe(6, Mrec), xa_tr_ctr_binds(al_nth(2, Mrec), Ips, nil), nil),
    Body2 = xa_append_fast(Tctr, Body),
    Tail = case al_truthy(Hascap) of
        true -> al_cons(Rawcap, Body2);
        false -> Body2
    end,
    [Mlow | [def | [xa_tr_method_hdr(Nm, Hps) | [Ips | ['->' | al_cons(Rawret, Tail)]]]]].

%% Positional `let` bindings carrying a trait method's parameters onto one impl's: `(x n)` binds the trait's name
%% `x` to the impl parameter `n` in the same slot. Slots whose names agree, and `result`, need no binding.
xa_tr_ctr_binds(Tps, Ips, Acc) ->
    case (al_null((is_list(Tps) andalso Tps =/= [])) orelse al_null((is_list(Ips) andalso Ips =/= []))) of
        true -> lists:reverse(Acc);
        false ->
            Tn = al_car(al_car(Tps)),
            Ip = al_car(Ips),
            In = case ((is_list(Ip) andalso Ip =/= []) andalso is_atom(al_car(Ip)) andalso (not al_null(al_car(Ip)))) of
                true -> al_car(Ip);
                false -> nil
            end,
            xa_tr_ctr_binds(
                al_cdr(Tps),
                al_cdr(Ips),
                case ((In =:= nil orelse In =:= []) orelse
                    (Tn =:= nil orelse Tn =:= []) orelse
                    (Tn =:= string:lowercase(al_str(In))) orelse
                    (Tn =:= "result")) of
                    true -> Acc;
                    false -> al_cons([al_sym(Tn), In], Acc)
                end
            )
    end.

%% Pushes the reversed prefix back onto a list tail, rebuilding a list in source order.
xa_tr_rev_onto(Acc, Tail) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> Tail;
        false -> xa_tr_rev_onto(al_cdr(Acc), al_cons(al_car(Acc), Tail))
    end.

%% Rejects an impl method parameter named like a function the trait's carried `requires` / `ensures` clauses call, or
%% like any other free name they read. The clauses run inside the impl method, where that parameter shadows the name: a
%% trait method refined with `Even`, or written `(requires (even-p y))` or `(requires (funcall even-p y))`, reached an
%% impl parameter `even-p` instead, waiving the contract or trapping "Not callable" on valid data. A trait parameter's
%% name is exempt, since the carried clause rebinds it to the impl argument in its slot (`xa-tr-ctr-binds`). `tn` holds
%% the unit's ADT variants (`xa-tr-ref-tn`), so a nullary variant `F1` in a carried `match` arm is a constructor, not a
%% pattern variable that hid the arm's `(F1)` call from the check.
xa_tr_chk_ctr_capture(Cs, Tps, Ips, Mdisp, Tdisp, Tydisp, Tn) ->
    Tset = xa_tr_pname_set(Tps, nil),
    Iset = xa_ref_fv_add_names(Ips, nil),
    Hit = xa_tr_ctr_capture_hit(Cs, Tset, Iset, nil, Tn),
    Vhit = case (Hit =:= nil orelse Hit =:= []) of
        true -> xa_tr_ctr_capture_hit(Cs, Tset, Iset, true, Tn);
        false -> nil
    end,
    case ((Hit =:= nil orelse Hit =:= []) andalso (Vhit =:= nil orelse Vhit =:= [])) of
        true -> true;
        false ->
            error(("Impl error: a contract of method " ++ (Mdisp ++ (" of trait " ++ (Tdisp ++ (" carried onto its impl for " ++ (Tydisp ++ (case (Hit =:= nil orelse Hit =:= []) of
    true -> " references ";
    false -> " calls "
end ++ (case (Hit =:= nil orelse Hit =:= []) of
    true -> Vhit;
    false -> Hit
end ++ ", which an impl parameter of the same name shadows there; rename that parameter")))))))))
    end.

%% Lowercase names of a trait method's parsed `(name . type)` parameters as a lookup set.
xa_tr_pname_set(Tps, Acc) ->
    case al_null((is_list(Tps) andalso Tps =/= [])) of
        true -> Acc;
        false -> xa_tr_pname_set(al_cdr(Tps), xa_avl_put(al_car(al_car(Tps)), true, Acc))
    end.

%% First function name a `requires` / `ensures` clause of `cs` calls (or, with `refs`, first free name it calls or reads)
%% that an impl parameter of `iset` binds and no trait parameter of `tset` does, or nil.
xa_tr_ctr_capture_hit(Cs, Tset, Iset, Refs, Tn) ->
    case al_null((is_list(Cs) andalso Cs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Cs)) andalso
            is_atom(al_car(al_car(Cs))) andalso
            al_truthy(xa_str_in(string:lowercase(al_str(al_car(al_car(Cs)))), "requires", "ensures"))) of
            true -> Hit = xa_tr_capture_preds(al_cdr(al_car(Cs)), Tset, Iset, Refs, Tn),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_tr_ctr_capture_hit(al_cdr(Cs), Tset, Iset, Refs, Tn);
                false -> Hit
            end;
            false -> xa_tr_ctr_capture_hit(al_cdr(Cs), Tset, Iset, Refs, Tn)
        end
    end.

%% `xa-tr-ctr-capture-hit` over the predicates of one clause, each read for its free call heads (`xa-ref-hy-heads`) or,
%% with `refs`, for every free name, a function passed by value included (`xa-ref-free-refs`).
xa_tr_capture_preds(Ps, Tset, Iset, Refs, Tn) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false ->
            Ns = case al_truthy(Refs) of
                true -> xa_ref_free_refs(al_car(Ps), Tn);
                false -> xa_ref_hy_heads(al_car(Ps), Tn)
            end,
            Hit = xa_tr_capture_key(xa_avl_keys_stk([Ns], nil), Tset, Iset),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_tr_capture_preds(al_cdr(Ps), Tset, Iset, Refs, Tn);
                false -> Hit
            end
    end.

%% The unit's ADT variant names under `__data_var:`, the key the refinement scans read (`xa-ref-collect-vars`), as Pass
%% A records them under `" ?rtn"`, or nil.
xa_tr_ref_tn(Ctx) ->
    H = xa_avl_get(" ?rtn", Ctx),
    case (H =:= nil orelse H =:= []) of
        true -> nil;
        false -> al_cdr(H)
    end.

%% First key of `ks` that `iset` binds and `tset` does not, or nil.
xa_tr_capture_key(Ks, Tset, Iset) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case ((not al_null(xa_sb_has_p(al_car(Ks), Iset))) andalso al_null(xa_sb_has_p(al_car(Ks), Tset))) of
            true -> al_car(Ks);
            false -> xa_tr_capture_key(al_cdr(Ks), Tset, Iset)
        end
    end.

%% Wraps every predicate of one contract clause in the `let` of `binds`.
xa_tr_wrap_preds(Ps, Binds, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_tr_wrap_preds(al_cdr(Ps), Binds, al_cons(['let', Binds, al_car(Ps)], Acc))
    end.

%% The `requires`/`ensures` clauses of a trait method carried onto one impl, in declaration order, every predicate
%% in scope of the trait's parameter names bound to the impl's: capture-free by construction (a local binder of the
%% contract shadows nothing it should not), the meaning alien-lean's capture-avoiding substitution gives the same
%% contract. They precede the impl's own contracts in its lowered body, so `--check-contracts` checks every impl
%% against the trait; a `decreases` clause only describes the trait and is skipped.
xa_tr_carry_ctrs(Cs, Binds, Acc) ->
    case al_null((is_list(Cs) andalso Cs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_str_in(string:lowercase(al_str(al_car(al_car(Cs)))), "requires", "ensures")) of
            true -> xa_tr_carry_ctrs(
                al_cdr(Cs),
                Binds,
                al_cons(case (Binds =:= nil orelse Binds =:= []) of
                    true -> al_car(Cs);
                    false -> al_cons(al_car(al_car(Cs)), xa_tr_wrap_preds(al_cdr(al_car(Cs)), Binds, nil))
                end, Acc)
            );
            false -> xa_tr_carry_ctrs(al_cdr(Cs), Binds, Acc)
        end
    end.

%% Lowers each method of one impl, returning `(lowered-defs . implemented-method-set)`.
xa_tr_lower_methods(Ds, Trec, Tlow, Tdisp, Tycomp, Tydisp, Tysym, Hps, Seen, Acc, Ctx) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> al_cons(lists:reverse(Acc), Seen);
        false ->
            R = xa_tr_lower_method(al_car(Ds), Trec, Tlow, Tdisp, Tycomp, Tydisp, Tysym, Hps, Seen, Ctx),
            xa_tr_lower_methods(
                al_cdr(Ds),
                Trec,
                Tlow,
                Tdisp,
                Tycomp,
                Tydisp,
                Tysym,
                Hps,
                xa_avl_put(al_car(R), true, Seen),
                al_cons(al_cdr(R), Acc),
                Ctx
            )
    end.

%% Typed parameters of an inherited default method at one impl's target type: the trait's own parameter names
%% keep their spelling, so the default body binds exactly the names it was written against.
xa_tr_default_params(Ps, Tp, Tysym, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_tr_default_params(
                al_cdr(Ps),
                Tp,
                Tysym,
                al_cons([al_sym(al_car(al_car(Ps))), xa_tr_subst_tp(al_cdr(al_car(Ps)), Tp, Tysym)], Acc)
            )
    end.

%% Substitutes the trait's type parameter `tp` with one impl's target type inside every type annotation of an
%% inherited default method body. Module flattening already qualified the body's member references when the
%% trait was declared inside `(module m ...)` (`xa-mod-rw-trait-method` rewrites a default entry exactly as an
%% impl method), so nothing here touches a call head, a binder name or quoted data: re-qualifying them here
%% renamed the `cmp` of `(let ((cmp ...)) ...)` into a module member and unbound the body's own local.
xa_tr_dm_subst(Xs, Tp, Tysym) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> Xs;
        false -> xa_tr_dm_list(Xs, Tp, Tysym, nil)
    end.

%% Rewrites each element of a form's spine, preserving a dotted tail.
xa_tr_dm_list(Xs, Tp, Tysym, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> xa_tr_rev_onto(Acc, Xs);
            false -> xa_tr_dm_list(al_cdr(Xs), Tp, Tysym, al_cons(xa_tr_dm_expr(al_car(Xs), Tp, Tysym), Acc))
        end
    end.

%% Rewrites one expression, descending into the binding forms that carry type annotations and stopping at
%% quoted data.
xa_tr_dm_expr(X, Tp, Tysym) ->
    case al_null((is_list(X) andalso X =/= [])) of
        true -> X;
        false ->
            Hn = case is_atom(al_car(X)) of
                true -> string:lowercase(al_str(al_car(X)));
                false -> nil
            end,
            case (Hn =:= nil orelse Hn =:= []) of
                true -> xa_tr_dm_list(X, Tp, Tysym, nil);
                false -> case al_truthy(xa_str_in(Hn, "quote", "quasiquote", "__xa_vec_lit")) of
                    true -> X;
                    false -> case (al_truthy(xa_str_in(Hn, "let", "let*", "par-let")) andalso
                        al_pairp(al_cdr(X)) andalso
                        al_pairp(al_nth(1, X))) of
                        true -> [al_car(X) | al_cons(xa_tr_dm_bnds(al_nth(1, X), Tp, Tysym, nil), xa_tr_dm_list(al_cdr(al_cdr(X)), Tp, Tysym, nil))];
                        false -> case ((Hn =:= "lambda") andalso al_pairp(al_cdr(X))) of
                            true -> xa_tr_dm_lambda(X, Tp, Tysym);
                            false -> case (al_truthy(xa_str_in(Hn, "bind", "mv-let")) andalso
                                al_pairp(al_cdr(X)) andalso
                                al_pairp(al_cdr(al_cdr(X)))) of
                                true -> [al_car(X) | al_cons(xa_tr_dm_binders(al_nth(1, X), Tp, Tysym, nil), xa_tr_dm_list(al_cdr(al_cdr(X)), Tp, Tysym, nil))];
                                false -> xa_tr_dm_list(X, Tp, Tysym, nil)
                            end
                        end
                    end
                end
            end
    end.

%% Rewrites one `let`/`let*`/`par-let` binding list: a typed `((x T) init)` binder substitutes `T` and every
%% initializer is rewritten, while the binder's own name is left exactly as written.
xa_tr_dm_bnds(Bs, Tp, Tysym, Acc) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_tr_dm_bnds(al_cdr(Bs), Tp, Tysym, al_cons(xa_tr_dm_bnd(al_car(Bs), Tp, Tysym), Acc))
    end.

%% Rewrites one binding entry's binder and initializer.
xa_tr_dm_bnd(B, Tp, Tysym) ->
    case al_null((is_list(B) andalso B =/= [])) of
        true -> B;
        false -> al_cons(xa_tr_dm_binder(al_car(B), Tp, Tysym), xa_tr_dm_list(al_cdr(B), Tp, Tysym, nil))
    end.

%% Rewrites one binder: `(x T)` and `(x T pred)` substitute `T` (and rewrite the refinement predicate); a bare
%% `x` is a value name and is never substituted, so a local spelled like the type parameter keeps its name.
xa_tr_dm_binder(V, Tp, Tysym) ->
    case ((is_list(V) andalso V =/= []) andalso al_pairp(al_cdr(V))) of
        true -> [al_car(V) | al_cons(xa_tr_subst_tp(al_nth(1, V), Tp, Tysym), xa_tr_dm_list(al_cdr(al_cdr(V)), Tp, Tysym, nil))];
        false -> V
    end.

%% Rewrites a typed binder list (`lambda` parameters, `bind` and `mv-let` binders).
xa_tr_dm_binders(Ps, Tp, Tysym, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> xa_tr_rev_onto(Acc, Ps);
            false -> xa_tr_dm_binders(al_cdr(Ps), Tp, Tysym, al_cons(xa_tr_dm_binder(al_car(Ps), Tp, Tysym), Acc))
        end
    end.

%% Rewrites a nested `lambda`: its typed parameters, then its optional `-> R` return annotation and body.
xa_tr_dm_lambda(X, Tp, Tysym) ->
    [al_car(X) | al_cons(xa_tr_dm_binders(al_nth(1, X), Tp, Tysym, nil), xa_tr_dm_lam_rest(al_cdr(al_cdr(X)), Tp, Tysym))].

%% Rewrites a lambda's optional `-> R` return annotation and then everything after it.
xa_tr_dm_lam_rest(Rest, Tp, Tysym) ->
    case ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (al_str(al_car(Rest)) =:= "->") andalso
        al_pairp(al_cdr(Rest))) of
        true -> [al_car(Rest) | al_cons(xa_tr_subst_tp(al_nth(1, Rest), Tp, Tysym), xa_tr_dm_list(al_cdr(al_cdr(Rest)), Tp, Tysym, nil))];
        false -> xa_tr_dm_list(Rest, Tp, Tysym, nil)
    end.

%% Capability clause of an inherited default method, or nil when the trait declares it pure: the clause a `def`
%% takes, which names no capability at all for a pure method.
xa_tr_default_caps(Effs) ->
    case (Effs =:= nil orelse Effs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Effs)) of
            true -> al_sym(al_car(Effs));
            false -> xa_tr_syms(Effs, nil)
        end
    end.

%% Builds the lowered definition one impl inherits for a defaulted trait method it omits: the trait's own
%% parameter names, signature, contracts and body at the impl's target type, under the impl helper name of the
%% shared naming contract. Every parameter is concrete there, so Pass B resolves the sibling and supertrait
%% method calls of the body to the target's own impls and the inherited method dispatches no more than a
%% written one. The trait's `requires`/`ensures`/`decreases` clauses travel with the body, exactly as
%% `xa-tr-lower-method` carries them onto a written impl method, and the trait's type parameter is substituted
%% through every type annotation the body declares.
xa_tr_default_def(Mrec, Tlow, Tp, Tycomp, Tysym, Hps, Ctx) ->
    Nm = xa_tr_method_sym(Tlow, Tycomp, al_nth(0, Mrec), Hps),
    Ps = xa_tr_default_params(al_nth(2, Mrec), Tp, Tysym, nil),
    Ret = xa_tr_subst_tp(al_nth(3, Mrec), Tp, Tysym),
    Cap = xa_tr_default_caps(al_nth(4, Mrec)),
    Ctrs = xa_tr_dm_subst(xa_tr_carry_ctrs(xa_nth_safe(6, Mrec), nil, nil), Tp, Tysym),
    Body = xa_tr_dm_subst(al_nth(7, Mrec), Tp, Tysym),
    Body2 = xa_append_fast(Ctrs, Body),
    Tail = case (Cap =:= nil orelse Cap =:= []) of
        true -> Body2;
        false -> al_cons(Cap, Body2)
    end,
    [def | [xa_tr_method_hdr(Nm, Hps) | [Ps | ['->' | al_cons(Ret, Tail)]]]].

%% Fails closed when an impl leaves a required trait method unimplemented, and generates the inherited
%% definition of every defaulted method it omits.
xa_tr_inherit_methods(Recs, Seen, Tlow, Tp, Tdisp, Tycomp, Tydisp, Tysym, Hps, Ctx, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_sb_has_p(al_nth(0, al_car(Recs)), Seen)) of
            true -> xa_tr_inherit_methods(al_cdr(Recs), Seen, Tlow, Tp, Tdisp, Tycomp, Tydisp, Tysym, Hps, Ctx, Acc);
            false -> case al_null(xa_nth_safe(7, al_car(Recs))) of
                true -> xa_tr_inherit_methods(
                    al_cdr(Recs),
                    Seen,
                    Tlow,
                    Tp,
                    Tdisp,
                    Tycomp,
                    Tydisp,
                    Tysym,
                    Hps,
                    Ctx,
                    al_cons(xa_trxu_inherit_x(al_car(Recs), Tlow, Tp, Tdisp, Tycomp, Tydisp, Tysym, Hps, Ctx), Acc)
                );
                false -> xa_tr_inherit_methods(
                    al_cdr(Recs),
                    Seen,
                    Tlow,
                    Tp,
                    Tdisp,
                    Tycomp,
                    Tydisp,
                    Tysym,
                    Hps,
                    Ctx,
                    al_cons(xa_tr_default_def(al_car(Recs), Tlow, Tp, Tycomp, Tysym, Hps, Ctx), Acc)
                )
            end
        end
    end.

%% Fail-closed backstop for the naming contract: rejects two distinct `(trait, type, method)` triples that would
%% generate one `__xat_impl_` name. The z-encoding of `xa-tr-zenc` is injective, so `(impl (Ord A-B) ...)` and
%% `(impl (Ord A_B) ...)` lower to `__xat_impl_ord_az2db_cmp` and `__xat_impl_ord_az5fb_cmp` and this never fires;
%% it keeps a later generated `def` from silently answering both dispatch sites should the encoding ever regress.
xa_tr_chk_impl_name_uniq(Mangled, Owner, Ctx) ->
    Prev = xa_avl_get(("mn:" ++ Mangled), Ctx),
    case ((Prev =:= nil orelse Prev =:= []) orelse (al_cdr(Prev) =:= Owner)) of
        true -> xa_avl_put(("mn:" ++ Mangled), Owner, Ctx);
        false -> error(("Impl error: trait impl methods " ++ (al_cdr(Prev) ++ (" and " ++ (Owner ++ (" both generate " ++ (Mangled ++ "; rename one so the generated names stay distinct")))))))
    end.

%% Binds each of a trait's methods for one impl target to its generated helper name, checking first that no
%% other impl method already claims that name.
xa_tr_reg_impl_methods(Recs, Tlow, Tyident, Tycomp, Ctx) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> Ctx;
        false ->
            M = al_nth(0, al_car(Recs)),
            Owner = xa_tr_k3(Tlow, Tyident, M),
            Mangled = xa_tr_impl_name_c(Tlow, Tycomp, M),
            Ctx1 = xa_tr_chk_impl_name_uniq(Mangled, Owner, Ctx),
            xa_tr_reg_impl_methods(
                al_cdr(Recs),
                Tlow,
                Tyident,
                Tycomp,
                xa_avl_put(("im:" ++ Owner), Mangled, Ctx1)
            )
    end.

%% Records one impl of the program for the supertrait check that runs once the whole top level is lowered.
xa_tr_note_impl(Tlow, Tdisp, Tysym, Tydisp, Pat, Ctx) ->
    xa_avl_put(" ?impls", al_cons([Tlow, Tdisp, Tysym, Tydisp, Pat], xa_tr_impl_notes(Ctx)), Ctx).

%% The impl records noted so far, in reverse declaration order.
xa_tr_impl_notes(Ctx) ->
    H = xa_avl_get(" ?impls", Ctx),
    case (H =:= nil orelse H =:= []) of
        true -> nil;
        false -> al_cdr(H)
    end.

%% Validates one `(impl (Trait Type) (def method ...) ...)` and returns `(lowered-defs . ctx)`. The target is a
%% named type: a structured one such as `(list i64)` is implemented through a parameterized impl of its
%% constructor (`xa-tr-lower-pimpl`), which keeps one impl per trait and constructor and so keeps coherence
%% decidable without an overlap search.
xa_tr_lower_impl(F, Ctx) ->
    Hdr = case al_pairp(al_cdr(F)) of
        true -> al_nth(1, F);
        false -> nil
    end,
    _Sh = case (al_truthy(xa_proper_list_p(F)) andalso
        (is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xa_proper_list_p(Hdr)) andalso
        is_atom(al_car(Hdr)) andalso
        al_pairp(al_cdr(Hdr)) andalso
        al_null(al_cdr(al_cdr(Hdr)))) of
        true -> true;
        false -> error("Impl error: expected (impl (Trait Type) (def method ((x T) ...) -> R body) ...)")
    end,
    Tdisp = al_str(al_car(Hdr)),
    Tlow = string:lowercase(Tdisp),
    Trhit = xa_avl_get(("t:" ++ Tlow), Ctx),
    _Tk = case (Trhit =:= nil orelse Trhit =:= []) of
        true -> error(("Impl error: unknown trait " ++ Tdisp));
        false -> true
    end,
    Trec = al_cdr(Trhit),
    Tysym = al_nth(1, Hdr),
    Tydisp = xa_tr_ty_show(Tysym),
    Tylow = xa_tr_tyname(Tysym),
    Tyhit = case (Tylow =:= nil orelse Tylow =:= []) of
        true -> nil;
        false -> xa_avl_get(("ty:" ++ Tylow), Ctx)
    end,
    _Tyk = case ((al_truthy(Tylow) andalso al_truthy(xa_tr_prim_type_p(Tylow))) orelse
        (not (Tyhit =:= nil orelse Tyhit =:= []))) of
        true -> true;
        false -> error(("Impl error: invalid target type " ++ (Tydisp ++ (" for trait " ++ (Tdisp ++ "; a structured target is implemented by (impl ((a Trait) ...) (Trait (C a ...)) ...)")))))
    end,
    Tycomp = xa_tr_zenc(Tylow),
    Ikey = ("i:" ++ xa_tr_k2(Tlow, Tylow)),
    _Dup = case al_truthy(xa_sb_has_p(Ikey, Ctx)) of
        true -> error(("Impl error: duplicate impl of trait " ++ (Tdisp ++ (" for " ++ Tydisp))));
        false -> true
    end,
    Ds = al_cdr(al_cdr(F)),
    _D0 = case (is_list(Ds) andalso Ds =/= []) of
        true -> true;
        false -> error(("Impl error: impl of trait " ++ (Tdisp ++ (" for " ++ (Tydisp ++ " has no methods")))))
    end,
    Lr = xa_tr_lower_methods(Ds, Trec, Tlow, Tdisp, Tycomp, Tydisp, Tysym, nil, nil, nil, Ctx),
    Inh = xa_tr_inherit_methods(
        al_nth(2, Trec),
        al_cdr(Lr),
        Tlow,
        al_nth(1, Trec),
        Tdisp,
        Tycomp,
        Tydisp,
        Tysym,
        nil,
        Ctx,
        nil
    ),
    Ctx1 = xa_avl_put(Ikey, Tydisp, Ctx),
    al_cons(xa_append_fast(al_car(Lr), Inh), xa_tr_reg_impl_methods(
    al_nth(2, Trec),
    Tlow,
    Tylow,
    Tycomp,
    xa_tr_note_impl(
        Tlow,
        Tdisp,
        Tysym,
        Tydisp,
        nil,
        xa_tr_note_inherited(Inh, xa_tr_name_mod(Tlow), Ctx1)
    )
)).

%% Tests whether an `(impl ...)` form is parameterized: its second element is the trait application and its
%% first the type-parameter list, where a concrete impl already holds a method definition.
xa_tr_pimpl_form_p(F) ->
    xa_trmp_pimpl_form_p(F).

%% Parses the type-parameter list of a parameterized impl into `((name Trait ...) ...)` in declaration order,
%% accepting a bare `a` for an unconstrained parameter and `(a Ord ...)` for a constrained one.
xa_tr_pimpl_tps(Xs, Disp, Seen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> error(("Impl error: malformed type parameter list of impl of trait " ++ Disp));
            false -> P = al_car(Xs),
            S = case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                true -> P;
                false -> case ((is_list(P) andalso P =/= []) andalso
                    al_truthy(xa_proper_list_p(P)) andalso
                    is_atom(al_car(P)) andalso
                    (not al_null(al_car(P)))) of
                    true -> al_car(P);
                    false -> error(("Impl error: malformed type parameter list of impl of trait " ++ Disp))
                end
            end,
            Nm = string:lowercase(al_str(S)),
            _V = case (al_truthy(xa_prim_type_name_p(Nm)) orelse
                al_truthy(xa_sym_bang_p(S)) orelse
                (string_find(al_str(S), "/", 0) >= 0) orelse
                al_truthy(xa_sb_has_p(Nm, Seen))) of
                true -> error(("Impl error: invalid type parameter " ++ (al_str(S) ++ (" of impl of trait " ++ Disp))));
                false -> true
            end,
            Ts = case (is_list(P) andalso P =/= []) of
                true -> xa_tr_cnames(al_cdr(P), ("impl of trait " ++ Disp), al_str(S), nil);
                false -> nil
            end,
            xa_tr_pimpl_tps(al_cdr(Xs), Disp, xa_avl_put(Nm, true, Seen), al_cons(al_cons(Nm, Ts), Acc))
        end
    end.

%% Header type parameters of the templates one parameterized impl lowers to, mirroring its own declaration.
xa_tr_pimpl_hps(Tps, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Tps),
            xa_tr_pimpl_hps(
                al_cdr(Tps),
                al_cons(case al_null(al_cdr(P)) of
                    true -> al_sym(al_car(P));
                    false -> al_cons(al_sym(al_car(P)), xa_tr_syms(al_cdr(P), nil))
                end, Acc)
            )
    end.

%% Lowercase names of the target arguments of a parameterized impl `(C a b)`, or nil when any argument is not a
%% distinct type parameter the impl declares: a blanket impl abstracts over its whole target, never over part.
xa_tr_targ_names(Xs, Tps, Seen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case al_null((is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs))))) of
                true -> nil;
                false -> Nm = string:lowercase(al_str(al_car(Xs))),
                case (al_null(xa_tr_cp_member_p(Nm, Tps)) orelse al_truthy(xa_sb_has_p(Nm, Seen))) of
                    true -> nil;
                    false -> xa_tr_targ_names(al_cdr(Xs), Tps, xa_avl_put(Nm, true, Seen), al_cons(Nm, Acc))
                end
            end
        end
    end.

%% Validates every constraint of a parameterized impl's type parameters against the declared traits.
xa_tr_chk_pimpl_tps(Tps, Disp, Ctx) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> true;
        false ->
            _C = xa_tr_chk_traits(al_cdr(al_car(Tps)), al_car(al_car(Tps)), ("impl of trait " ++ Disp), Ctx),
            xa_tr_chk_pimpl_tps(al_cdr(Tps), Disp, Ctx)
    end.

%% Validates one `(impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)` and returns
%% `(method-templates . ctx)`. Coherence is enforced here: one parameterized impl per trait and constructor,
%% and never alongside a concrete impl of the same trait for a target of that constructor.
xa_tr_lower_pimpl(F, Ctx) ->
    Tpsraw = al_nth(1, F),
    Hdr = al_nth(2, F),
    _Sh = case (al_truthy(xa_proper_list_p(F)) andalso
        al_truthy(xa_proper_list_p(Hdr)) andalso
        is_atom(al_car(Hdr)) andalso
        al_pairp(al_cdr(Hdr)) andalso
        al_null(al_cdr(al_cdr(Hdr)))) of
        true -> true;
        false -> error("Impl error: expected (impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)")
    end,
    Tdisp = al_str(al_car(Hdr)),
    Tlow = string:lowercase(Tdisp),
    Trhit = xa_avl_get(("t:" ++ Tlow), Ctx),
    _Tk = case (Trhit =:= nil orelse Trhit =:= []) of
        true -> error(("Impl error: unknown trait " ++ Tdisp));
        false -> true
    end,
    Trec = al_cdr(Trhit),
    Psplit = xa_tref_pimpl_split(Tpsraw, Tdisp, nil, nil, nil),
    Tps0 = xa_tr_pimpl_tps(al_car(Psplit), Tdisp, nil, nil),
    _Ct = xa_tr_chk_pimpl_tps(Tps0, Tdisp, Ctx),
    _Cs = xa_tref_chk_shorthand(Tps0, ("impl of trait " ++ Tdisp), Ctx),
    Wcons = xa_tref_wcons(al_nth(2, Psplit), al_nth(1, Psplit), ("impl of trait " ++ Tdisp), Ctx, nil),
    _Dt = xa_tref_chk_determined(al_nth(1, Psplit), Wcons, Tdisp),
    Tps = xa_tref_merge_ivars(Tps0, Wcons, nil),
    Tysym = al_nth(1, Hdr),
    Tydisp = xa_tr_ty_show(Tysym),
    _Tc = case ((is_list(Tysym) andalso Tysym =/= []) andalso
        al_truthy(xa_proper_list_p(Tysym)) andalso
        is_atom(al_car(Tysym)) andalso
        (not al_null(al_car(Tysym))) andalso
        al_pairp(al_cdr(Tysym))) of
        true -> true;
        false -> error(("Impl error: invalid target type " ++ (Tydisp ++ (" for trait " ++ Tdisp))))
    end,
    Chead = string:lowercase(al_str(al_car(Tysym))),
    Targs = xa_tr_targ_names(al_cdr(Tysym), Tps, nil, nil),
    _Ta = case (al_truthy(Targs) andalso (xa_list_len(Targs) =:= xa_list_len(Tps))) of
        true -> true;
        false -> error(("Impl error: target " ++ (Tydisp ++ (" of trait " ++ (Tdisp ++ " must apply its constructor to each declared type parameter exactly once")))))
    end,
    _Ca = xa_tr_chk_ctor(Chead, xa_list_len(Targs), Tdisp, Tydisp, Ctx),
    Pkey = ("p:" ++ xa_tr_k2(Tlow, Chead)),
    _Dup = case al_truthy(xa_sb_has_p(Pkey, Ctx)) of
        true -> error(("Impl error: overlapping impls of trait " ++ (Tdisp ++ (" for " ++ (Tydisp ++ " and for an earlier target of the same constructor")))));
        false -> true
    end,
    Hps = xa_tref_pimpl_hps(xa_tr_pimpl_hps(Tps0, nil), al_nth(1, Psplit), al_nth(2, Psplit)),
    Hcomp = xa_tr_zenc(Chead),
    Ds = al_cdr(al_cdr(al_cdr(F))),
    _D0 = case (is_list(Ds) andalso Ds =/= []) of
        true -> true;
        false -> error(("Impl error: impl of trait " ++ (Tdisp ++ (" for " ++ (Tydisp ++ " has no methods")))))
    end,
    Lr = xa_tr_lower_methods(Ds, Trec, Tlow, Tdisp, Hcomp, Tydisp, Tysym, Hps, nil, nil, Ctx),
    Inh = xa_tr_inherit_methods(
        al_nth(2, Trec),
        al_cdr(Lr),
        Tlow,
        al_nth(1, Trec),
        Tdisp,
        Hcomp,
        Tydisp,
        Tysym,
        Hps,
        Ctx,
        nil
    ),
    Ctx1 = xa_avl_put(Pkey, [Tps, Targs, Tysym, Tydisp], Ctx),
    al_cons(xa_append_fast(al_car(Lr), Inh), xa_tr_note_impl(
    Tlow,
    Tdisp,
    Tysym,
    Tydisp,
    Tps,
    xa_tr_note_inherited(Inh, xa_tr_name_mod(Tlow), Ctx1)
)).

%% Tests whether any header parameter carries a `(a Trait ...)` constraint list.
xa_tr_cparam_list_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> nil;
            false -> case al_pairp(al_car(Ps)) of
                true -> true;
                false -> case (is_atom(al_car(Ps)) andalso
                    (not al_null(al_car(Ps))) andalso
                    (string:lowercase(al_str(al_car(Ps))) =:= ":where")) of
                    true -> true;
                    false -> xa_tr_cparam_list_p(al_cdr(Ps))
                end
            end
        end
    end.

%% Tests whether a `def` header declares at least one trait-constrained type parameter.
xa_tr_cparam_hdr_p(Hdr) ->
    case ((is_list(Hdr) andalso Hdr =/= []) andalso al_truthy(xa_proper_list_p(Hdr))) of
        true -> xa_tr_cparam_list_p(al_cdr(Hdr));
        false -> nil
    end.

%% Lowercase name a `def`/`def-`/`defun`/`defun-local` header declares, or nil for a malformed header; both the
%% plain `(def f ...)` and the generic `(def (f a) ...)` spellings are accepted without validating them yet.
xa_tr_def_name(F) ->
    Nm = xa_def_hdr_name(al_nth(1, F)),
    case ((Nm =:= nil orelse Nm =:= []) orelse al_null(is_atom(Nm))) of
        true -> nil;
        false -> string:lowercase(al_str(Nm))
    end.

%% Tests whether a name intrudes on the `__xat_` namespace the trait lowering owns (impl helpers
%% `__xat_impl_<trait>_<type>_<method>`, specializations `<fn>__xat_<type>...` and template checks).
xa_tr_reserved_name_p(Nm) ->
    case (Nm =:= nil orelse Nm =:= []) of
        true -> nil;
        false -> (string_find(Nm, "__xat_", 0) >= 0)
    end.

%% Lowercase names of the fields of a struct or of one ADT variant (`f` or `(f T)` entries): every generated
%% accessor and updater name is derived from one of them.
xa_tr_field_names(Fields, Acc) ->
    case al_null((is_list(Fields) andalso Fields =/= [])) of
        true -> Acc;
        false ->
            Fl = al_car(Fields),
            Nm = case (is_atom(Fl) andalso (not (Fl =:= nil orelse Fl =:= []))) of
                true -> string:lowercase(al_str(Fl));
                false -> case ((is_list(Fl) andalso Fl =/= []) andalso is_atom(al_car(Fl)) andalso (not al_null(al_car(Fl)))) of
                    true -> string:lowercase(al_str(al_car(Fl)));
                    false -> nil
                end
            end,
            xa_tr_field_names(
                al_cdr(Fields),
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Acc;
                    false -> al_cons(Nm, Acc)
                end
            )
    end.

%% Lowercase names the variants of one `data` declaration bind: each constructor and its field names.
xa_tr_variant_names(Vars, Acc) ->
    case al_null((is_list(Vars) andalso Vars =/= [])) of
        true -> Acc;
        false ->
            V = al_car(Vars),
            xa_tr_variant_names(
                al_cdr(Vars),
                case (is_atom(V) andalso (not (V =:= nil orelse V =:= []))) of
                    true -> al_cons(string:lowercase(al_str(V)), Acc);
                    false -> case ((is_list(V) andalso V =/= []) andalso is_atom(al_car(V)) andalso (not al_null(al_car(V)))) of
                        true -> xa_tr_field_names(al_cdr(V), al_cons(string:lowercase(al_str(al_car(V))), Acc));
                        false -> Acc
                    end
                end
            )
    end.

%% Lowercase names of the methods a trait declaration introduces as global call names, a default method's own
%% name included (its entry is headed by the `def` keyword, not by the method name).
xa_tr_method_names(Ms, Acc) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> Acc;
        false -> xa_tr_method_names(al_cdr(Ms), xa_tr_cons_method_name(al_car(Ms), Acc))
    end.

%% Name one trait body entry binds as a global call name, or the accumulator unchanged for an entry that binds
%% none (the `:super` keyword and the supertrait clauses that follow it).
xa_tr_cons_method_name(M, Acc) ->
    case al_truthy(xa_tr_dmethod_p(M)) of
        true -> al_cons(string:lowercase(al_str(al_nth(1, M))), Acc);
        false -> case ((is_list(M) andalso M =/= []) andalso is_atom(al_car(M)) andalso (not al_null(al_car(M)))) of
            true -> al_cons(string:lowercase(al_str(al_car(M))), Acc);
            false -> Acc
        end
    end.

%% Lowercase names one top-level form binds: a definition, macro, FFI import or `defvar` name, a struct or ADT
%% with its fields, variants and variant fields, a type alias, or a trait with its methods. A form left wrapped
%% by module flattening is read through its `__xa_mod_top` wrapper. Every name a generated helper (`make-`, `-p`,
%% accessor, updater, constructor) can be derived from is included.
xa_tr_binder_names(F) ->
    case al_null(((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F)))) of
        true -> nil;
        false ->
            Hn = string:lowercase(al_str(al_car(F))),
            Disp = xa_tr_hdr_disp(al_nth(1, F)),
            case (Hn =:= "__xa_mod_top") of
                true -> case al_pairp(al_cdr(al_cdr(F))) of
                    true -> xa_tr_binder_names(al_nth(2, F));
                    false -> nil
                end;
                false -> case al_truthy(xa_str_in(Hn, "def", "def-", "defun", "defun-local")) of
                    true -> Nm = xa_tr_def_name(F),
                    case (Nm =:= nil orelse Nm =:= []) of
                        true -> nil;
                        false -> [Nm]
                    end;
                    false -> case al_truthy(xa_str_in(Hn, "defmacro", "extern-c", "defvar")) of
                        true -> case (is_atom(al_nth(1, F)) andalso (not al_null(al_nth(1, F)))) of
                            true -> [string:lowercase(al_str(al_nth(1, F)))];
                            false -> nil
                        end;
                        false -> case (Disp =:= nil orelse Disp =:= []) of
                            true -> nil;
                            false -> case al_truthy(xa_str_in(Hn, "struct", "defstruct")) of
                                true -> xa_tr_field_names(al_cdr(al_cdr(F)), [string:lowercase(Disp)]);
                                false -> case (Hn =:= "data") of
                                    true -> xa_tr_variant_names(al_cdr(al_cdr(F)), [string:lowercase(Disp)]);
                                    false -> case (Hn =:= "type") of
                                        true -> [string:lowercase(Disp)];
                                        false -> case (Hn =:= "trait") of
                                            true -> xa_tr_method_names(al_cdr(al_cdr(F)), [string:lowercase(Disp)]);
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

%% First name of a list that intrudes on the reserved `__xat_` namespace, or nil.
xa_tr_first_reserved(Nms) ->
    case (Nms =:= nil orelse Nms =:= []) of
        true -> nil;
        false -> case al_truthy(xa_tr_reserved_name_p(al_car(Nms))) of
            true -> al_car(Nms);
            false -> xa_tr_first_reserved(al_cdr(Nms))
        end
    end.

%% Fails closed before the trait passes lower anything when user source binds a `__xat_` name at the top level:
%% a definition, an ADT constructor or field, a struct, macro, FFI import or alias so named would otherwise
%% silently take the place of a generated impl helper or specialization. Only binders are rejected, so a program
%% may still call a generated name by the shared naming contract.
xa_tr_chk_reserved(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> true;
        false ->
            Bad = xa_tr_first_reserved(xa_tr_binder_names(al_car(Forms))),
            case (Bad =:= nil orelse Bad =:= []) of
                true -> xa_tr_chk_reserved(al_cdr(Forms));
                false -> error(("Trait error: forbidden internal compiler name " ++ (Bad ++ ": the __xat_ prefix is reserved for trait lowering")))
            end
    end.

%% Detects forms the compiler itself prepared: the embedded stdlib region `(__xa_std_begin)` is only added by
%% `xa-prep-std-forms` after a full expansion, and user source can never spell an `__xa_` form. The sandbox and
%% JIT front ends re-scan their own expansion through `xa-scan-top-loop`, so this marks a second run in which
%% every `__xat_` definition is a helper the first run generated.
xa_tr_prepared_p(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Forms)) andalso (al_car(al_car(Forms)) =:= '__xa_std_begin')) of
            true -> true;
            false -> xa_tr_prepared_p(al_cdr(Forms))
        end
    end.

%% Scans the top level for trait syntax, constrained generic headers, or a binder taking a reserved name.
xa_tr_needs_loop(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "trait") orelse (Hn =:= "impl")) of
                        true -> true;
                        false -> case (al_truthy(xa_str_in(Hn, "def", "def-", "defun", "defun-local")) andalso
                            al_truthy(xa_tr_cparam_hdr_p(al_nth(1, F)))) of
                            true -> true;
                            false -> case (not al_null(xa_tr_first_reserved(xa_tr_binder_names(F)))) of
                                true -> true;
                                false -> case al_truthy(xa_trdyn_needs_p([F], 0)) of
                                    true -> true;
                                    false -> xa_tr_needs_loop(al_cdr(Forms))
                                end
                            end
                        end
                    end;
                false -> xa_tr_needs_loop(al_cdr(Forms))
            end
    end.

%% Whole-program gate: both trait passes are skipped unless the program uses the feature at all. A binder taking
%% a reserved `__xat_` name counts, so Pass A reaches it and rejects it even in a trait-free program. Forms the
%% compiler already expanded (`xa-tr-prepared-p`) never need the passes again: re-running Pass A there would
%% reject the impl helpers and specializations the first run generated, so the passes are idempotent.
xa_tr_needs_p(Forms) ->
    case al_truthy(xa_tr_prepared_p(Forms)) of
        true -> nil;
        false -> xa_tr_needs_loop(Forms)
    end.

%% Separate-compilation gate: a unit with no trait syntax of its own still needs both passes when a sibling's
%% XIF1 preamble carries trait or impl metadata, which is the only way its trait-method calls resolve.
xa_tr_ifm_needs_p(Ifm) ->
    case (Ifm =:= nil orelse Ifm =:= []) of
        true -> nil;
        false ->
            F = al_car(Ifm),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                al_truthy(xa_str_in(
                    string:lowercase(al_str(al_car(F))),
                    "__xa_trait_meta",
                    "__xa_impl_meta",
                    "__xa_trait_meta2",
                    "__xa_impl_meta2"
                ))) of
                true -> true;
                false -> xa_tr_ifm_needs_p(al_cdr(Ifm))
            end
    end.

%% Module a surface `(impl ...)` block was written in: the prefix module flattening gave its method definitions,
%% or nil for an impl written at the top level. The lowered helpers of a module's impl keep that module's
%% privacy, so its methods may call the module's own private helpers exactly as its functions do.
xa_tr_impl_owner(F) ->
    xa_tr_impl_owner_loop(al_cdr(F)).

%% First module prefix a method definition inside an impl block carries, skipping the header forms that
%% precede it (a parameterized impl writes its type parameters and target before the first `def`).
xa_tr_impl_owner_loop(Xs) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Xs)) andalso
            is_atom(al_car(al_car(Xs))) andalso
            (not al_null(al_car(al_car(Xs)))) andalso
            al_truthy(xa_str_in(string:lowercase(al_str(al_car(al_car(Xs)))), "def", "defun", "def-", "defun-local")) andalso
            al_pairp(al_cdr(al_car(Xs))) andalso
            is_atom(al_nth(1, al_car(Xs))) andalso
            (not al_null(al_nth(1, al_car(Xs))))) of
            true -> xa_tr_name_mod(string:lowercase(al_str(al_nth(1, al_car(Xs)))));
            false -> xa_tr_impl_owner_loop(al_cdr(Xs))
        end
    end.

%% Records the module that wrote one impl against each helper its methods lowered to, under the `io:` keys
%% `xa-tr-own-privs` reads back. The helpers carry the shared global naming contract, so their own names cannot
%% say which module's private helpers their bodies may call.
xa_tr_note_owners(Ds, Owner, Ctx) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Ctx;
        false ->
            Nm = xa_tr_def_name(al_car(Ds)),
            xa_tr_note_owners(
                al_cdr(Ds),
                Owner,
                case ((Nm =:= nil orelse Nm =:= []) orelse al_truthy(xa_sb_has_p(("io:" ++ Nm), Ctx))) of
                    true -> Ctx;
                    false -> xa_avl_put(("io:" ++ Nm), Owner, Ctx)
                end
            )
    end.

%% Records the trait's own module as the owner of every default method body an impl inherits. That body is the
%% trait declaration's code, copied verbatim from inside `(module m ...)`, so it keeps the privacy of the
%% module that wrote it and may call that module's `def-` helpers even when the impl itself is written outside
%% `m`. A written impl method records the module that wrote the impl instead, which `xa-tr-lower-loop` does
%% afterwards and which never overwrites an owner recorded here.
xa_tr_note_inherited(Ds, Tmod, Ctx) ->
    case (Tmod =:= nil orelse Tmod =:= []) of
        true -> Ctx;
        false -> xa_tr_note_owners(Ds, Tmod, Ctx)
    end.

%% Rewrites the program, dropping trait declarations and replacing each impl with its lowered methods.
xa_tr_lower_loop(Forms, Ctx, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(lists:reverse(Acc), Ctx);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "trait") of
                        true -> xa_tr_lower_loop(al_cdr(Forms), Ctx, Acc);
                        false -> case (Hn =:= "impl") of
                            true -> _Rt = xa_trmp_chk_rec_targets(F, Ctx),
                            R = case al_truthy(xa_trmp_impl_form_p(F, Ctx)) of
                                true -> xa_trmp_lower_impl(F, Ctx);
                                false -> case al_truthy(xa_tr_pimpl_form_p(F)) of
                                    true -> xa_tr_lower_pimpl(F, Ctx);
                                    false -> xa_tr_lower_impl(F, Ctx)
                                end
                            end,
                            Own = xa_tr_impl_owner(F),
                            Ctx1 = case (Own =:= nil orelse Own =:= []) of
                                true -> al_cdr(R);
                                false -> xa_tr_note_owners(al_car(R), Own, al_cdr(R))
                            end,
                            xa_tr_lower_loop(al_cdr(Forms), Ctx1, xa_append_fast(lists:reverse(al_car(R)), Acc));
                            false -> xa_tr_lower_loop(al_cdr(Forms), Ctx, al_cons(F, Acc))
                        end
                    end;
                false -> xa_tr_lower_loop(al_cdr(Forms), Ctx, al_cons(F, Acc))
            end
    end.

%% Tests whether a type implements a trait through a registered impl of its exact shape, or through the
%% parameterized impl of its constructor: the structural coherence question a supertrait obligation asks.
xa_tr_has_any_impl_p(Tlow, Ty, Ctx) ->
    Ident = xa_tr_ty_ident(Ty),
    Head = xa_tr_ty_head(Ty),
    case case al_truthy(Ident) of
        true ->
            xa_sb_has_p(("i:" ++ xa_tr_k2(Tlow, Ident)), Ctx);
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(Ty) andalso Ty =/= []) of
                true ->
                    case al_truthy(Head) of
                        true ->
                            xa_sb_has_p(("p:" ++ xa_tr_k2(Tlow, Head)), Ctx);
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Fails closed when one impl's target type implements the trait but not every supertrait the trait requires.
xa_tr_chk_super_list(Ss, Rec, Ctx) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case al_truthy(xa_tr_super_ok_p(al_car(Ss), Rec, Ctx)) of
            true -> xa_tr_chk_super_list(al_cdr(Ss), Rec, Ctx);
            false -> error(("Impl error: type " ++ (al_nth(3, Rec) ++ (" must implement supertrait " ++ (xa_tr_trait_disp(al_car(Ss), Ctx) ++ (" required by " ++ al_nth(1, Rec)))))))
        end
    end.

%% Tests one supertrait obligation of one impl. A concrete impl asks only whether its target implements the
%% supertrait; a parameterized impl is held to the same obligation structurally, over its whole constructor.
xa_tr_super_ok_p(Slow, Rec, Ctx) ->
    Ty = al_nth(2, Rec),
    Cps = xa_nth_safe(4, Rec),
    case (Cps =:= nil orelse Cps =:= []) of
        true -> xa_tr_has_any_impl_p(Slow, Ty, Ctx);
        false -> xa_tr_psuper_ok_p(Slow, Ty, Cps, Ctx)
    end.

%% Tests the supertrait obligation of a parameterized impl `(impl ((a Bounds) ...) (Trait (C a ...)) ...)`.
%% A concrete impl of the exact target satisfies it; otherwise the supertrait needs a parameterized impl of
%% the same constructor whose own element constraints this impl's bounds already entail. That is what rejects
%% `(impl (a) (Ord (list a)) ...)` beside `(impl ((a Eq)) (Eq (list a)) ...)`: the unconstrained `a` cannot
%% promise the `Eq a` the supertrait's impl demands, so no `Eq (list a)` exists for every `a`.
xa_tr_psuper_ok_p(Slow, Ty, Cps, Ctx) ->
    Ident = xa_tr_ty_ident(Ty),
    Head = case ((is_list(Ty) andalso Ty =/= []) andalso al_truthy(xa_proper_list_p(Ty))) of
        true -> xa_tr_ty_head(Ty);
        false -> nil
    end,
    Hit = case (Head =:= nil orelse Head =:= []) of
        true -> nil;
        false -> xa_avl_get(("p:" ++ xa_tr_k2(Slow, Head)), Ctx)
    end,
    case (al_truthy(Ident) andalso al_truthy(xa_sb_has_p(("i:" ++ xa_tr_k2(Slow, Ident)), Ctx))) of
        true -> true;
        false -> case (Hit =:= nil orelse Hit =:= []) of
            true -> nil;
            false -> xa_tr_entail_args(al_nth(0, al_cdr(Hit)), al_cdr(Ty), Cps, Ctx)
        end
    end.

%% Tests that every element constraint the supertrait's parameterized impl places on its type argument in one
%% position is already carried by the bound this impl declares on the parameter in that position.
xa_tr_entail_args(Stps, Targs, Cps, Ctx) ->
    case (Stps =:= nil orelse Stps =:= []) of
        true -> true;
        false -> case al_null((is_list(Targs) andalso Targs =/= [])) of
            true -> nil;
            false -> case al_truthy(xa_tr_entail_one(al_cdr(al_car(Stps)), al_car(Targs), Cps, Ctx)) of
                true -> xa_tr_entail_args(al_cdr(Stps), al_cdr(Targs), Cps, Ctx);
                false -> nil
            end
        end
    end.

%% Tests that the bounds this impl declares on one of its type parameters cover every trait `need` lists, the
%% supertrait closure of those bounds included.
xa_tr_entail_one(Need, A, Cps, Ctx) ->
    Nm = case (is_atom(A) andalso (not (A =:= nil orelse A =:= []))) of
        true -> string:lowercase(al_str(A));
        false -> nil
    end,
    Hit = case (Nm =:= nil orelse Nm =:= []) of
        true -> nil;
        false -> xa_tr_cp_assoc(Nm, Cps)
    end,
    Have = case (Hit =:= nil orelse Hit =:= []) of
        true -> nil;
        false -> xa_tr_low_list(xa_tr_close_bounds(al_cdr(Hit), Ctx), nil)
    end,
    xa_tr_traits_cover_p(xa_tr_low_list(Need, nil), Have).

%% The `(name . bounds)` entry one type parameter has in a constraint list, or nil when it is not there.
xa_tr_cp_assoc(Nm, Cps) ->
    case (Cps =:= nil orelse Cps =:= []) of
        true -> nil;
        false -> case (Nm =:= al_car(al_car(Cps))) of
            true -> al_car(Cps);
            false -> xa_tr_cp_assoc(Nm, al_cdr(Cps))
        end
    end.

%% Tests that every lowercase trait name of `need` occurs in `have`.
xa_tr_traits_cover_p(Need, Have) ->
    case (Need =:= nil orelse Need =:= []) of
        true -> true;
        false -> case al_truthy(xa_tr_eff_member_p(al_car(Need), Have)) of
            true -> xa_tr_traits_cover_p(al_cdr(Need), Have);
            false -> nil
        end
    end.

%% Checks the supertrait obligation of every impl the unit lowered, concrete and parameterized alike. It runs
%% once the whole top level is lowered, so an `(impl (Eq T) ...)` may be written after the `(impl (Ord T) ...)`
%% whose supertrait it satisfies, and a parameterized target is satisfied by a parameterized supertrait impl of
%% the same constructor.
xa_tr_chk_supers(Notes, Ctx) ->
    case (Notes =:= nil orelse Notes =:= []) of
        true -> true;
        false ->
            _C = xa_tr_chk_super_list(xa_tr_all_supers(al_nth(0, al_car(Notes)), Ctx), al_car(Notes), Ctx),
            xa_tr_chk_supers(al_cdr(Notes), Ctx)
    end.

%% Pass A entry point: `(forms . ctx)` with traits validated, impls lowered and declarations removed. The unit's ADT
%% variants ride in the context for the carried-contract capture check (`xa-tr-ref-tn`).
xa_tr_pass_a(Forms, Seedctx) ->
    _Rsv = xa_tr_chk_reserved(Forms),
    Ctx00 = xa_tr_alias_env(Forms, Seedctx),
    Ctx0 = xa_avl_put(" ?rtn", xa_ref_collect_vars(Forms, nil), Ctx00),
    R = xa_trdyn_pass_a(
        Forms,
        xa_tr_lower_loop(Forms, xa_tr_collect_traits(Forms, xa_tr_collect_types(Forms, Ctx0)), nil)
    ),
    _Sup = xa_tr_chk_supers(xa_tr_impl_notes(al_cdr(R)), al_cdr(R)),
    _Msup = xa_trmp_chk_supers(xa_trmp_notes(al_cdr(R)), al_cdr(R)),
    xa_trxu_pass_a_post(Forms, R).

%% Renders one trait method as its metadata tuple `(<method> ((<param> <type>) ...) <ret> (<effect> ...))`, with a
%% fifth `((requires ...) (ensures ...) ...)` slot when the method declares contracts, so an impl in a sibling
%% unit carries the trait's contracts exactly as an impl in the declaring unit does.
xa_tr_meta_methods(Recs, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            R = al_car(Recs),
            Ctrs = xa_nth_safe(6, R),
            Base = [al_nth(1, R), xa_tr_meta_params(al_nth(2, R), nil), al_nth(3, R), al_nth(4, R)],
            xa_tr_meta_methods(
                al_cdr(Recs),
                al_cons(case (Ctrs =:= nil orelse Ctrs =:= []) of
                    true -> Base;
                    false -> xa_append_fast(Base, [Ctrs])
                end, Acc)
            )
    end.

%% Renders a trait method's parameters as `(<name> <type>)` lists, the one shape the XIF1 line protocol, the
%% linker's validator and `xa-tr-seed-params` all agree on (the trait table's own `(name . type)` pairs never
%% cross a unit boundary).
xa_tr_meta_params(Ps, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_tr_meta_params(al_cdr(Ps), al_cons([al_car(al_car(Ps)), al_cdr(al_car(Ps))], Acc))
    end.

%% Rebuilds the `(name . type)` parameter pairs of a seeded trait method from its metadata tuple.
xa_tr_seed_params(Ps, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_tr_seed_params(al_cdr(Ps), al_cons(al_cons(al_nth(0, al_car(Ps)), al_nth(1, al_car(Ps))), Acc))
    end.

%% Metadata record of one trait the unit declares itself, read back from the validated trait table. A trait
%% with supertraits carries them in a sixth slot, so a sibling unit's `(impl (Ord T) ...)` is held to the same
%% supertrait obligation as one written beside the declaration; a trait with none keeps the five-slot record.
xa_tr_trait_meta(Tlow, Ctx) ->
    Hit = xa_avl_get(("t:" ++ Tlow), Ctx),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> nil;
        false ->
            V = al_cdr(Hit),
            Sup = xa_nth_safe(3, V),
            Base = ['__xa_trait_meta', Tlow, al_nth(0, V), al_nth(1, V), xa_tr_meta_methods(al_nth(2, V), nil)],
            case (Sup =:= nil orelse Sup =:= []) of
                true -> Base;
                false -> xa_append_fast(Base, [Sup])
            end
    end.

%% Metadata record of one impl the unit provides, naming each method it defines under the shared mangling contract,
%% read from the impl block itself rather than the trait table. A parameterized impl passes its type-parameter list as `bp`: its record names the target CONSTRUCTOR, lists the `__xat_bimpl_` templates and carries a fifth constraint slot, so the linker rejects two units implementing one trait for one whole constructor.
xa_tr_impl_meta(F, Tlow, Tylow, Bp) ->
    Ms = case (Tylow =:= nil orelse Tylow =:= []) of
        true -> nil;
        false ->
            xa_tr_impl_meta_methods(
                case al_truthy(Bp) of
                    true -> al_cdr(al_cdr(al_cdr(F)));
                    false -> al_cdr(al_cdr(F))
                end,
                Tlow,
                Tylow,
                Bp,
                nil
            )
    end,
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case al_truthy(Bp) of
            true -> ['__xa_impl_meta', Tlow, Tylow, Ms, xa_tr_bimpl_cons(Bp, nil)];
            false -> ['__xa_impl_meta', Tlow, Tylow, Ms]
        end
    end.

%% Collects the `(<method> <mangled>)` pairs of the methods one impl block defines.
xa_tr_impl_meta_methods(Ds, Tlow, Tylow, Bp, Acc) ->
    case al_null((is_list(Ds) andalso Ds =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Ds),
            Nm = case ((is_list(D) andalso D =/= []) andalso
                is_atom(al_car(D)) andalso
                al_pairp(al_cdr(D)) andalso
                is_atom(al_nth(1, D)) andalso
                al_truthy(xa_str_in(string:lowercase(al_str(al_car(D))), "def", "defun", "def-", "defun-local"))) of
                true -> xa_tr_base_name(string:lowercase(al_str(al_nth(1, D))));
                false -> nil
            end,
            xa_tr_impl_meta_methods(
                al_cdr(Ds),
                Tlow,
                Tylow,
                Bp,
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Acc;
                    false ->
                        al_cons([
                    Nm,
                    case al_truthy(Bp) of
                        true -> xa_tr_bimpl_name(Tlow, xa_tr_zenc(Tylow), Nm);
                        false -> xa_tr_impl_name(Tlow, Tylow, Nm)
                    end
                ], Acc)
                end
            )
    end.

%% Walks the unit's own top level, emitting one metadata record per `trait` and per `impl` it declares. A trait
%% or impl seeded from a sibling's interface is deliberately not re-emitted: exactly one unit owns each, which
%% is what lets the linker reject a duplicate across units.
xa_tr_metas_loop(Forms, Ctx, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    Hdr = al_nth(1, F),
                    Hok = ((is_list(Hdr) andalso Hdr =/= []) andalso is_atom(al_car(Hdr))),
                    case ((Hn =:= "trait") andalso al_truthy(Hok)) of
                        true -> xa_tr_metas_loop(
                            al_cdr(Forms),
                            Ctx,
                            xa_tr_cons_meta(xa_trmp_trait_meta_any(string:lowercase(al_str(al_car(Hdr))), Ctx), Acc)
                        );
                        false -> case (Hn =:= "impl") of
                            true -> xa_tr_metas_loop(al_cdr(Forms), Ctx, xa_tr_cons_meta(xa_trmp_impl_meta_any(F, Hdr, Ctx), Acc));
                            false -> xa_tr_metas_loop(al_cdr(Forms), Ctx, Acc)
                        end
                    end;
                false -> xa_tr_metas_loop(al_cdr(Forms), Ctx, Acc)
            end
    end.

%% Accumulates one metadata record, dropping the nil a malformed declaration yields (the unit's own compile
%% reports it; interface derivation never turns a diagnostic into a crash).
xa_tr_cons_meta(M, Acc) ->
    case (M =:= nil orelse M =:= []) of
        true -> Acc;
        false -> al_cons(M, Acc)
    end.

%% Exposes a unit's own trait and impl metadata for cross-unit seeding, nil for the common unit that declares
%% neither. `xa-xao-iface` emits each record as an XIF1 `M` line.
xa_tr_metas(Forms) ->
    case al_null(xa_tr_decl_p(Forms)) of
        true -> nil;
        false ->
            xa_tr_metas_loop(
                Forms,
                xa_tr_collect_traits(Forms, xa_avl_put(" ?iface", true, xa_tr_alias_env(Forms, nil))),
                nil
            )
    end.

%% Cheap gate: does the unit declare any `trait` or `impl` of its own?
xa_tr_decl_p(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Forms)) andalso
            is_atom(al_car(al_car(Forms))) andalso
            al_pairp(al_cdr(al_car(Forms))) andalso
            al_truthy(xa_str_in(string:lowercase(al_str(al_car(al_car(Forms)))), "trait", "impl"))) of
            true -> true;
            false -> xa_tr_decl_p(al_cdr(Forms))
        end
    end.

%% Rebuilds the trait table of a sibling unit from its `__xa_trait_meta` records, the supertraits of its
%% optional sixth slot included, so a supertrait obligation a sibling unit declared is enforced on an impl
%% written here exactly as on one written beside the declaration.
xa_tr_seed_trait(F, Ctx) ->
    Tlow = al_nth(1, F),
    Recs = xa_tr_seed_methods(al_nth(4, F), al_nth(3, F), nil),
    Sup = xa_tr_seed_supers(xa_nth_safe(5, F), nil),
    Ctx1 = xa_avl_put(("t:" ++ Tlow), [al_nth(2, F), al_nth(3, F), Recs, Sup], Ctx),
    xa_tr_add_methods(Recs, Tlow, Ctx1).

%% Lowercases the supertrait names of a seeded trait record; the trait table holds every trait name lowercased.
xa_tr_seed_supers(Ss, Acc) ->
    case al_null((is_list(Ss) andalso Ss =/= [])) of
        true -> lists:reverse(Acc);
        false -> case is_list(al_car(Ss)) of
            true -> xa_tr_seed_supers(al_cdr(Ss), al_cons(string:lowercase(al_car(Ss)), Acc));
            false -> xa_tr_seed_supers(al_cdr(Ss), Acc)
        end
    end.

%% Rebuilds the method records of a seeded trait, recomputing each dispatch index and keeping the contracts its
%% optional fifth slot carries.
xa_tr_seed_methods(Ms, Tp, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            M = al_car(Ms),
            Ps = xa_tr_seed_params(al_nth(1, M), nil),
            xa_tr_seed_methods(
                al_cdr(Ms),
                Tp,
                al_cons([
                    string:lowercase(al_nth(0, M)),
                    al_nth(0, M),
                    Ps,
                    al_nth(2, M),
                    al_nth(3, M),
                    xa_tr_disp_idx(Ps, Tp, 0),
                    xa_nth_safe(4, M)
                ], Acc)
            )
    end.

%% Registers one seeded `__xa_impl_meta` record so its methods dispatch like a local impl. Seeded impls always name a
%% plain type, so the mangled component is that name's own z-encoding; a 5-slot blanket-impl coherence record names a constructor, not a type, and seeds nothing (the linker alone enforces it).
xa_tr_seed_impl(F, Ctx) ->
    Trhit = xa_avl_get(("t:" ++ al_nth(1, F)), Ctx),
    case ((Trhit =:= nil orelse Trhit =:= []) orelse (xa_list_len(F) =:= 5)) of
        true -> Ctx;
        false ->
            xa_trmp_seed_note_old(
                F,
                al_cdr(Trhit),
                xa_tr_reg_impl_methods(
                    al_nth(2, al_cdr(Trhit)),
                    al_nth(1, F),
                    al_nth(2, F),
                    xa_tr_zenc(al_nth(2, F)),
                    xa_avl_put(("i:" ++ xa_tr_k2(al_nth(1, F), al_nth(2, F))), al_nth(2, F), Ctx)
                )
            )
    end.

%% Tests whether a metadata slot holds a non-empty string, the shape every name slot of a trait or impl record
%% must take before it may seed this unit's trait table.
xa_tr_meta_str_p(X) ->
    (is_list(X) andalso (al_len(X) > 0)).

%% Validates the `(("<param>" <type>) ...)` parameter list of one seeded trait method.
xa_tr_valid_params_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(Ps)) andalso
                al_truthy(xa_proper_list_p(al_car(Ps))) andalso
                (xa_list_len(al_car(Ps)) =:= 2) andalso
                al_truthy(xa_tr_meta_str_p(al_car(al_car(Ps))))) of
                true -> xa_tr_valid_params_p(al_cdr(Ps));
                false -> nil
            end
        end
    end.

%% Validates the effect clause of one seeded trait method: a list of lowercase effect names.
xa_tr_valid_effs_p(Es) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> true;
        false -> case al_null((is_list(Es) andalso Es =/= [])) of
            true -> nil;
            false -> case al_truthy(xa_tr_meta_str_p(al_car(Es))) of
                true -> xa_tr_valid_effs_p(al_cdr(Es));
                false -> nil
            end
        end
    end.

%% Validates the optional contract slot of a seeded trait method: a non-empty proper list of `requires` / `ensures`
%% / `decreases` clauses, each a proper list with at least one predicate.
xa_tr_valid_ctrs_p(Cs) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> true;
        false -> case al_null((is_list(Cs) andalso Cs =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(Cs)) andalso
                al_truthy(xa_proper_list_p(al_car(Cs))) andalso
                is_atom(al_car(al_car(Cs))) andalso
                al_pairp(al_cdr(al_car(Cs))) andalso
                al_truthy(xa_str_in(string:lowercase(al_str(al_car(al_car(Cs)))), "requires", "ensures", "decreases"))) of
                true -> xa_tr_valid_ctrs_p(al_cdr(Cs));
                false -> nil
            end
        end
    end.

%% Validates the optional supertrait slot of a seeded `__xa_trait_meta` record: a proper list of non-empty
%% trait names. It mirrors `xal-xif-trait-supers-p` in `tools/xa_xao_linker.aln` exactly, so both ends of the
%% XIF1 interface accept the same records.
xa_tr_valid_supers_p(Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case al_null((is_list(Ss) andalso Ss =/= [])) of
            true -> nil;
            false -> case al_truthy(xa_tr_meta_str_p(al_car(Ss))) of
                true -> xa_tr_valid_supers_p(al_cdr(Ss));
                false -> nil
            end
        end
    end.

%% Validates the method list of a seeded `__xa_trait_meta` record (four slots, or five with contracts).
xa_tr_valid_methods_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false -> case al_null((is_list(Ms) andalso Ms =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(Ms)) andalso
                al_truthy(xa_proper_list_p(al_car(Ms))) andalso
                ((xa_list_len(al_car(Ms)) =:= 4) orelse
                    ((xa_list_len(al_car(Ms)) =:= 5) andalso
                        al_pairp(al_nth(4, al_car(Ms))) andalso
                        al_truthy(xa_tr_valid_ctrs_p(al_nth(4, al_car(Ms)))))) andalso
                al_truthy(xa_tr_meta_str_p(al_nth(0, al_car(Ms)))) andalso
                al_truthy(xa_tr_valid_params_p(al_nth(1, al_car(Ms)))) andalso
                (not al_null(al_nth(2, al_car(Ms)))) andalso
                al_truthy(xa_tr_valid_effs_p(al_nth(3, al_car(Ms))))) of
                true -> xa_tr_valid_methods_p(al_cdr(Ms));
                false -> nil
            end
        end
    end.

%% Validates the `(("<method>" "<mangled>") ...)` list of a seeded `__xa_impl_meta` record.
xa_tr_valid_impl_methods_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false -> case al_null((is_list(Ms) andalso Ms =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(Ms)) andalso
                al_truthy(xa_proper_list_p(al_car(Ms))) andalso
                (xa_list_len(al_car(Ms)) =:= 2) andalso
                al_truthy(xa_tr_meta_str_p(al_nth(0, al_car(Ms)))) andalso
                al_truthy(xa_tr_meta_str_p(al_nth(1, al_car(Ms))))) of
                true -> xa_tr_valid_impl_methods_p(al_cdr(Ms));
                false -> nil
            end
        end
    end.

%% Tests whether a sibling unit's interface record is a well-formed trait or impl record; `xa-xao-chk-ifitems`
%% fails closed on anything else, so `xa-tr-seed-ctx` only ever walks shapes it can trust. The checks mirror
%% `xal-xif-valid-meta-p` in `tools/xa_xao_linker.aln` exactly, so both ends accept the same records.
xa_tr_valid_meta_p(M) ->
    H = string:lowercase(al_str(al_car(M))),
    case al_truthy(xa_str_in(H, "__xa_trait_meta2", "__xa_impl_meta2", "__xa_xif_feat")) of
        true -> xa_trmp_valid_meta_p(M);
        false -> case (H =:= "__xa_trait_meta") of
            true -> case al_truthy(xa_proper_list_p(M)) of
                true ->
                    case (xa_list_len(M) >= 5) of
                        true ->
                            case (xa_list_len(M) =< 6) of
                                true ->
                                    case al_truthy(xa_tr_meta_str_p(al_nth(1, M))) of
                                        true ->
                                            case al_truthy(xa_tr_meta_str_p(al_nth(2, M))) of
                                                true ->
                                                    case al_truthy(xa_tr_meta_str_p(al_nth(3, M))) of
                                                        true ->
                                                            case al_pairp(al_nth(4, M)) of
                                                                true ->
                                                                    case al_truthy(xa_proper_list_p(al_nth(4, M))) of
                                                                        true ->
                                                                            case al_truthy(xa_tr_valid_methods_p(al_nth(4, M))) of
                                                                                true ->
                                                                                    case (xa_list_len(M) =:= 5) of
                                                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                        _ ->
                                                                                            case al_truthy(xa_proper_list_p(al_nth(5, M))) of
                                                                                                true ->
                                                                                                    xa_tr_valid_supers_p(al_nth(5, M));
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
            false -> case (H =:= "__xa_impl_meta") of
                true -> case al_truthy(xa_proper_list_p(M)) of
                    true ->
                        case (xa_list_len(M) >= 4) of
                            true ->
                                case (xa_list_len(M) =< 5) of
                                    true ->
                                        case al_truthy(xa_tr_meta_str_p(al_nth(1, M))) of
                                            true ->
                                                case al_truthy(xa_tr_meta_str_p(al_nth(2, M))) of
                                                    true ->
                                                        case al_pairp(al_nth(3, M)) of
                                                            true ->
                                                                case al_truthy(xa_proper_list_p(al_nth(3, M))) of
                                                                    true ->
                                                                        case al_truthy(xa_tr_valid_impl_methods_p(al_nth(3, M))) of
                                                                            true ->
                                                                                case (xa_list_len(M) =:= 4) of
                                                                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                                    _ ->
                                                                                        xa_tr_valid_impl_cons_p(al_nth(4, M))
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
        end
    end.

%% Seeds the trait table from a sibling unit's interface metadata before Pass A validates this unit, stashing the
%% interface forms themselves so `xa-tr-alias-env` can read the type aliases they export.
xa_tr_seed_ctx(Forms, Ctx) ->
    xa_tr_seed_loop(xa_trmp_impls_last(Forms, nil, nil), xa_avl_put(" ?ifm", Forms, Ctx)).

%% Records the variant constructors of a sibling ADT (`(("<variant>" tag (field ...) ...) ...)` of its
%% `__xa_data_meta`) so a constructor call there infers the data type, as for a local `data` declaration.
xa_tr_seed_variants(Vs, Tlow, Ctx) ->
    case al_null((is_list(Vs) andalso Vs =/= [])) of
        true -> Ctx;
        false -> case (al_pairp(al_car(Vs)) andalso is_list(al_car(al_car(Vs)))) of
            true -> xa_tr_seed_variants(
                al_cdr(Vs),
                Tlow,
                xa_avl_put(("var:" ++ string:lowercase(al_car(al_car(Vs)))), Tlow, Ctx)
            );
            false -> xa_tr_seed_variants(al_cdr(Vs), Tlow, Ctx)
        end
    end.

%% Seeds the trait table with every trait and impl the sibling interface exports, and with the struct and ADT types
%% its `__xa_struct_meta` / `__xa_data_meta` records declare, so this unit may implement a trait for a sibling's type.
xa_tr_seed_loop(Forms, Ctx) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Ctx;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "__xa_trait_meta") of
                        true -> xa_tr_seed_loop(al_cdr(Forms), xa_tr_seed_trait(F, Ctx));
                        false -> case (Hn =:= "__xa_impl_meta") of
                            true -> xa_tr_seed_loop(al_cdr(Forms), xa_tr_seed_impl(F, Ctx));
                            false -> case (Hn =:= "__xa_trait_meta2") of
                                true -> xa_tr_seed_loop(al_cdr(Forms), xa_trmp_seed_trait2(F, Ctx));
                                false -> case (Hn =:= "__xa_impl_meta2") of
                                    true -> xa_tr_seed_loop(al_cdr(Forms), xa_trmp_seed_impl2(F, Ctx));
                                    false -> case al_truthy(xa_trxu_tdef_head_p(Hn)) of
                                        true -> xa_tr_seed_loop(al_cdr(Forms), xa_trxu_seed_tdef(F, Ctx));
                                        false -> case ((Hn =:= "__xa_struct_meta") andalso is_list(al_nth(1, F))) of
                                            true -> Low = string:lowercase(al_nth(1, F)),
                                            xa_tr_seed_loop(
                                                al_cdr(Forms),
                                                xa_avl_put(("mk:make-" ++ Low), Low, xa_avl_put(("ty:" ++ Low), Low, Ctx))
                                            );
                                            false -> case ((Hn =:= "__xa_data_meta") andalso is_list(al_nth(1, F))) of
                                                true -> Low_1 = string:lowercase(al_nth(1, F)),
                                                xa_tr_seed_loop(
                                                    al_cdr(Forms),
                                                    xa_trxu_seed_vfields(
                                                        F,
                                                        Low_1,
                                                        xa_tr_seed_variants(
                                                            case al_pairp(al_cdr(al_cdr(al_cdr(F)))) of
                                                                true -> al_nth(3, F);
                                                                false -> nil
                                                            end,
                                                            Low_1,
                                                            xa_avl_put(("ty:" ++ Low_1), Low_1, xa_tr_collect_dmeta(F, Ctx))
                                                        )
                                                    )
                                                );
                                                false -> xa_tr_seed_loop(al_cdr(Forms), Ctx)
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end;
                false -> xa_tr_seed_loop(al_cdr(Forms), Ctx)
            end
    end.

%% Unwraps a definition module flattening left inside a `__xa_mod_top` wrapper.
xa_tgx_unwrap(F) ->
    case ((is_list(F) andalso F =/= []) andalso
        (al_car(F) =:= '__xa_mod_top') andalso
        al_pairp(al_cdr(F)) andalso
        al_pairp(al_cdr(al_cdr(F)))) of
        true -> al_nth(2, F);
        false -> F
    end.

%% Lowercase name of a well-formed `def`/`def-`/`defun`/`defun-local` form, or nil for any other form.
xa_tgx_def_name(F) ->
    case ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        al_pairp(al_cdr(F)) andalso
        al_pairp(al_cdr(al_cdr(F))) andalso
        al_truthy(xa_str_in(string:lowercase(al_str(al_car(F))), "def", "def-", "defun", "defun-local"))) of
        true -> xa_tr_def_name(F);
        false -> nil
    end.

%% Maps every definition name of an expanded unit to its form (a later definition wins, as it does when compiled);
%% generated `__xat_` names (impl helpers, blanket templates) never cross a unit boundary this way.
xa_tgx_def_table(Forms, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = xa_tgx_unwrap(al_car(Forms)),
            Nm = xa_tgx_def_name(F),
            xa_tgx_def_table(
                al_cdr(Forms),
                case ((Nm =:= nil orelse Nm =:= []) orelse al_truthy(xa_tr_reserved_name_p(Nm))) of
                    true -> Acc;
                    false -> xa_avl_put(Nm, F, Acc)
                end
            )
    end.

%% Tests whether a definition is public: a `def`/`defun` head the module privacy map does not mark private.
xa_tgx_pub_p(F, Nm, Privmap) ->
    case al_truthy(xa_str_in(string:lowercase(al_str(al_car(F))), "def", "defun")) of
        true ->
            ((Privmap =:= nil orelse Privmap =:= []) orelse al_null(xa_mod_priv_hit(Nm, Privmap)));
        false -> nil
    end.

%% Tests whether a definition is a trait-constrained generic template.
xa_tgx_tmpl_p(F) ->
    xa_tr_cparam_hdr_p(al_nth(1, F)).

%% Pushes every element of a (possibly dotted) list onto a walk stack, a non-nil dotted tail included.
xa_tgx_push_elems(Xs, Stk) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_tgx_push_elems(al_cdr(Xs), al_cons(al_car(Xs), Stk));
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> Stk;
            false -> al_cons(Xs, Stk)
        end
    end.

%% Explicit-stack walk collecting the lowercase names of every symbol a form mentions outside quoted data.
xa_tgx_syms(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
                true -> xa_tgx_syms(Rem, xa_avl_put(string:lowercase(al_str(X)), true, Acc));
                false -> case al_null((is_list(X) andalso X =/= [])) of
                    true -> xa_tgx_syms(Rem, Acc);
                    false -> case (is_atom(al_car(X)) andalso
                        (not al_null(al_car(X))) andalso
                        (string:lowercase(al_str(al_car(X))) =:= "quote")) of
                        true -> xa_tgx_syms(Rem, Acc);
                        false -> xa_tgx_syms(xa_tgx_push_elems(X, Rem), Acc)
                    end
                end
            end
    end.

%% Sorted lowercase names one definition's parameters, signature and body mention.
xa_tgx_def_syms(F) ->
    xa_avl_keys_stk([xa_tgx_syms([al_cdr(al_cdr(F))], nil)], nil).

%% Sorts the names one template body mentions into templates still to visit and ordinary unit functions.
xa_tgx_classify(Ks, Self, Dtab, Work, Fs) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Work, Fs);
        false ->
            K = al_car(Ks),
            Hit = case (K =:= Self) of
                true -> nil;
                false -> xa_avl_get(K, Dtab)
            end,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_tgx_classify(al_cdr(Ks), Self, Dtab, Work, Fs);
                false -> case al_truthy(xa_tgx_tmpl_p(al_cdr(Hit))) of
                    true -> xa_tgx_classify(al_cdr(Ks), Self, Dtab, al_cons(K, Work), Fs);
                    false -> xa_tgx_classify(al_cdr(Ks), Self, Dtab, Work, xa_avl_put(K, true, Fs))
                end
            end
    end.

%% Template closure of a worklist: `(templates . functions)`, the templates reachable through template bodies and
%% the ordinary unit functions those bodies name, both as AVL name sets.
xa_tgx_closure(Work, Dtab, Ts, Fs) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> al_cons(Ts, Fs);
        false ->
            Nm = al_car(Work),
            case al_truthy(xa_sb_has_p(Nm, Ts)) of
                true -> xa_tgx_closure(al_cdr(Work), Dtab, Ts, Fs);
                false ->
                    R = xa_tgx_classify(xa_tgx_def_syms(al_cdr(xa_avl_get(Nm, Dtab))), Nm, Dtab, al_cdr(Work), Fs),
                    xa_tgx_closure(al_car(R), Dtab, xa_avl_put(Nm, true, Ts), al_cdr(R))
            end
    end.

%% Tests whether an ordinary function a template calls can be linked from a sibling unit: a private one only when
%% module-qualified, and never a variadic or effect-polymorphic definition whose calling convention an untyped
%% extern call cannot reproduce (its `&rest` packing and effect instantiation live in the defining unit).
xa_tgx_linkable_p(Nm, F, Privmap) ->
    Hdr = al_nth(1, F),
    Ps = al_nth(2, F),
    case al_truthy(xa_proper_list_p(Ps)) of
        true ->
            case (xa_rest_marker_idx(Ps, 0) < 0) of
                true ->
                    case (al_null((is_list(Hdr) andalso Hdr =/= [])) orelse
                        al_null(xa_xif_hdr_has_effvar_p(al_cdr(Hdr)))) of
                        true ->
                            case xa_tgx_pub_p(F, Nm, Privmap) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    (string_find(Nm, "/", 0) > 0)
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Tests every function of a closure with `xa-tgx-linkable-p`.
xa_tgx_all_linkable_p(Ks, Dtab, Privmap) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case al_truthy(xa_tgx_linkable_p(al_car(Ks), al_cdr(xa_avl_get(al_car(Ks), Dtab)), Privmap)) of
            true -> xa_tgx_all_linkable_p(al_cdr(Ks), Dtab, Privmap);
            false -> nil
        end
    end.

%% Adds every name of a list to an AVL set.
xa_tgx_union(Ks, Set) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Set;
        false -> xa_tgx_union(al_cdr(Ks), xa_avl_put(al_car(Ks), true, Set))
    end.

%% Names of the public constrained generics of a unit, the roots of everything it publishes.
xa_tgx_pub_roots(Ks, Dtab, Privmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_cdr(xa_avl_get(al_car(Ks), Dtab)),
            xa_tgx_pub_roots(
                al_cdr(Ks),
                Dtab,
                Privmap,
                case (al_truthy(xa_tgx_tmpl_p(F)) andalso al_truthy(xa_tgx_pub_p(F, al_car(Ks), Privmap))) of
                    true -> al_cons(al_car(Ks), Acc);
                    false -> Acc
                end
            )
    end.

%% Unions the closures of the roots whose closure is entirely linkable: `(templates functions refused)`, where
%% `refused` pairs every other root with the first function of its closure a sibling unit cannot link.
xa_tgx_plan_roots(Roots, Dtab, Privmap, Ts, Fs, Bad) ->
    case (Roots =:= nil orelse Roots =:= []) of
        true -> [Ts, Fs, lists:reverse(Bad)];
        false ->
            C = xa_tgx_closure([al_car(Roots)], Dtab, nil, nil),
            Fks = xa_avl_keys_stk([al_cdr(C)], nil),
            Nk = xa_tgx_first_unlinkable(Fks, Dtab, Privmap),
            xa_tgx_plan_roots(
                al_cdr(Roots),
                Dtab,
                Privmap,
                case (Nk =:= nil orelse Nk =:= []) of
                    true -> xa_tgx_union(xa_avl_keys_stk([al_car(C)], nil), Ts);
                    false -> Ts
                end,
                case (Nk =:= nil orelse Nk =:= []) of
                    true -> xa_tgx_union(Fks, Fs);
                    false -> Fs
                end,
                case (Nk =:= nil orelse Nk =:= []) of
                    true -> Bad;
                    false -> al_cons(al_cons(al_car(Roots), Nk), Bad)
                end
            )
    end.

%% First function of a closure that fails `xa-tgx-linkable-p`, or nil when all of them link.
xa_tgx_first_unlinkable(Ks, Dtab, Privmap) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(xa_tgx_linkable_p(al_car(Ks), al_cdr(xa_avl_get(al_car(Ks), Dtab)), Privmap)) of
            true -> xa_tgx_first_unlinkable(al_cdr(Ks), Dtab, Privmap);
            false -> al_car(Ks)
        end
    end.

%% `(__xa_tgen_none "<name>" "<reason>")` records for the public constrained generics a unit cannot publish, so a
%% sibling that calls one gets this diagnostic at compile time instead of an unresolved symbol at link time.
xa_tgx_none_records(Bad, Acc) ->
    case (Bad =:= nil orelse Bad =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_tgx_none_records(
                al_cdr(Bad),
                al_cons([
                    '__xa_tgen_none',
                    al_car(al_car(Bad)),
                    ("it calls " ++ (al_cdr(al_car(Bad)) ++ ", which no sibling unit can link (a private top-level helper, or a variadic or effect-polymorphic one)"))
                ], Acc)
            )
    end.

%% Link-list entry `("<fn>" <arity> <umask> <cmask> <pub> <stub>)` of one ordinary function a published template
%% calls: the arity, unique-parameter mask and declared capability mask its compiled export carries, and its
%% body-less signature stub (parameters, return type and capability spec), from which a caller's Pass B infers the
%% types the call returns and its compile records the unique, typed and effectful signature, exactly as a sibling's
%% `S` line would (`xa-tgx-ext-items`).
xa_tgx_link_entry(Nm, F, Privmap) ->
    Ps = al_nth(2, F),
    Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
    Caps = case al_truthy(al_nth(2, Sig)) of
        true -> al_car(al_car(xa_parse_fn_cap_spec_in(al_nth(3, Sig), nil)));
        false -> nil
    end,
    Sp = xa_xif_strip_params(Ps, nil),
    Ctail = case al_truthy(al_nth(2, Sig)) of
        true -> [al_nth(3, Sig), nil];
        false -> [nil]
    end,
    Stub = [defun | [al_nth(1, F) | al_cons(Sp, case al_truthy(al_nth(0, Sig)) of
    true -> ['->' | al_cons(al_nth(1, Sig), Ctail)];
    false -> Ctail
end)]],
    [
        Nm,
        xa_xif_param_count(Ps, 0),
        xa_xao_pu_mask(al_car(xa_parse_param_uniques(Ps, nil, nil)), 0, 0),
        xa_caps_to_mask(Caps),
        case al_truthy(xa_tgx_pub_p(F, Nm, Privmap)) of
            true -> true;
            false -> nil
        end,
        Stub
    ].

%% Link list of one template: an entry for every ordinary unit function its body names.
xa_tgx_links(Ks, Self, Dtab, Privmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Hit = case (al_car(Ks) =:= Self) of
                true -> nil;
                false -> xa_avl_get(al_car(Ks), Dtab)
            end,
            xa_tgx_links(
                al_cdr(Ks),
                Self,
                Dtab,
                Privmap,
                case ((Hit =:= nil orelse Hit =:= []) orelse al_truthy(xa_tgx_tmpl_p(al_cdr(Hit)))) of
                    true -> Acc;
                    false -> al_cons(xa_tgx_link_entry(al_car(Ks), al_cdr(Hit), Privmap), Acc)
                end
            )
    end.

%% Builds the `__xa_tgen_meta` records of a set of template names.
xa_tgx_records(Ks, Dtab, Privmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_cdr(xa_avl_get(al_car(Ks), Dtab)),
            xa_tgx_records(
                al_cdr(Ks),
                Dtab,
                Privmap,
                al_cons([
                    '__xa_tgen_meta',
                    al_car(Ks),
                    case al_truthy(xa_tgx_pub_p(F, al_car(Ks), Privmap)) of
                        true -> true;
                        false -> nil
                    end,
                    F,
                    xa_tgx_links(xa_tgx_def_syms(F), al_car(Ks), Dtab, Privmap, nil),
                    xa_tgx_frees(F, Dtab)
                ], Acc)
            )
    end.

%% Free references of a template outside its own unit's definitions, sorted and lowercased: the stdlib, builtin
%% and sibling-unit names its instances call in the caller's scope. The linker turns exactly these (with the link
%% list) into the caller's candidate references, and the caller refuses to define any of them, so every instance of
%% one specialization resolves them to the same symbols whichever unit emits it.
xa_tgx_frees(F, Dtab) ->
    Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
    Bnd = xa_sym_set_add_list(xa_pure_param_names(al_nth(2, F), nil), nil),
    Fv = xa_free_vars_loop(xa_push_exprs_with(Bnd, nil, al_nth(4, Sig)), nil, nil, nil),
    xa_tgx_frees_keep(xa_avl_keys_stk([xa_tgx_lower_set(al_cdr(Fv), nil)], nil), Dtab, nil).

%% Lowercases a list of names into an AVL set.
xa_tgx_lower_set(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_tgx_lower_set(al_cdr(Xs), xa_avl_put(string:lowercase(al_str(al_car(Xs))), true, Acc))
    end.

%% Keeps the free names that are not definitions of the template's own unit (templates and linked functions
%% travel by their own records), nor the reserved `__xat_` names Pass B generates.
xa_tgx_frees_keep(Ks, Dtab, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((not al_null(xa_avl_get(al_car(Ks), Dtab))) orelse
            al_truthy(xa_tr_reserved_name_p(al_car(Ks))) orelse
            (al_car(Ks) =:= "")) of
            true -> xa_tgx_frees_keep(al_cdr(Ks), Dtab, Acc);
            false -> xa_tgx_frees_keep(al_cdr(Ks), Dtab, al_cons(al_car(Ks), Acc))
        end
    end.

%% The private functions of a set, which the defining unit must compile as linkable symbols.
xa_tgx_private_fns(Ks, Dtab, Privmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_tgx_private_fns(
                al_cdr(Ks),
                Dtab,
                Privmap,
                case al_truthy(xa_tgx_pub_p(al_cdr(xa_avl_get(al_car(Ks), Dtab)), al_car(Ks), Privmap)) of
                    true -> Acc;
                    false -> al_cons(al_car(Ks), Acc)
                end
            )
    end.

%% Plans a unit's cross-unit templates from its forms before Pass B: `(records linked private)`, the published
%% records, every unit function they call and the private ones among those. Interface derivation and the unit's
%% own compile both call it on the same expansion, so the interface promises exactly the symbols the object defines.
%% `ctx` is the unit's Pass A trait table, from which the Wave-T18E parameterized impls and default methods are
%% planned too (`xa-trxu-plan-xu`).
xa_tgx_plan(Forms, Privmap, Ctx) ->
    Dtab = xa_tgx_def_table(Forms, nil),
    Roots = xa_tgx_pub_roots(xa_avl_keys_stk([Dtab], nil), Dtab, Privmap, nil),
    Pr = xa_tgx_plan_roots(Roots, Dtab, Privmap, nil, nil, nil),
    Xu = xa_trxu_plan_xu(Forms, Dtab, Privmap, Ctx, al_nth(0, Pr), al_nth(1, Pr)),
    case ((Roots =:= nil orelse Roots =:= []) andalso al_null(al_nth(0, Xu))) of
        true -> [nil, nil, nil];
        false ->
            Fks = xa_avl_keys_stk([al_nth(2, Xu)], nil),
            [
                xa_append_fast(
                    xa_tgx_records(xa_avl_keys_stk([al_nth(1, Xu)], nil), Dtab, Privmap, nil),
                    xa_append_fast(xa_tgx_none_records(al_nth(2, Pr), nil), al_nth(0, Xu))
                ),
                Fks,
                xa_tgx_private_fns(Fks, Dtab, Privmap, nil)
            ]
    end.

%% Cheap gate: does a unit's source (a `module` body included) define any public constrained generic?
xa_tgx_maybe_p(Forms) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Forms)) andalso
            is_atom(al_car(al_car(Forms))) andalso
            al_pairp(al_cdr(al_car(Forms)))) of
            true -> Hn = string:lowercase(al_str(al_car(al_car(Forms)))),
            case (al_truthy(xa_str_in(Hn, "def", "defun")) andalso
                al_truthy(xa_tr_cparam_hdr_p(al_nth(1, al_car(Forms))))) of
                true -> true;
                false -> case al_truthy(xa_trxu_maybe_form_p(Hn, al_car(Forms))) of
                    true -> true;
                    false -> case ((Hn =:= "module") andalso al_truthy(xa_proper_list_p(al_car(Forms)))) of
                        true -> xa_tgx_maybe_p(xa_append_fast(al_cdr(al_cdr(al_car(Forms))), al_cdr(Forms)));
                        false -> xa_tgx_maybe_p(al_cdr(Forms))
                    end
                end
            end;
            false -> xa_tgx_maybe_p(al_cdr(Forms))
        end
    end.

%% Whole-program (sibling-free) expansion entry of a unit compile: `(forms . linked)` as
%% `xa-expand-macros-seeded-x` returns it.
xa_tgx_expand_plain(Forms, Privmap, PlanP) ->
    case (al_null(xa_mac_top_needs_p(Forms)) andalso al_null(xa_tr_needs_p(Forms))) of
        true -> [Forms];
        false -> case ((PlanP =:= nil orelse PlanP =:= []) orelse al_null(xa_tgx_maybe_p(Forms))) of
            true -> [xa_expand_macros_body(Forms, 0)];
            false -> Pre = xa_expand_macros_pre_b(Forms, 0),
            al_cons(xa_expand_macros_post_b(Pre, 0), case al_null(al_nth(1, Pre)) of
    true -> nil;
    false -> al_cdr(xa_tgx_plan(al_nth(0, Pre), Privmap, al_cdr(al_nth(1, Pre))))
end)
        end
    end.

%% Expanded forms of a unit before Pass B for interface derivation, through the same front end its compile runs
%% (`xa-expand-program-if`, module flattening, seeded or whole-program expansion), paired with its Pass A trait
%% table as `(forms . ctx)`, or nil when it uses no traits.
% !caps: !jit
xa_tgx_iface_pre_b(Forms0, Ifm, Pins) ->
    Mf0 = xa_expand_program_if(Forms0, Ifm),
    Mf = case al_truthy(xa_mod_has_forms_p(Mf0)) of
        true -> xa_expand_modules_if(Mf0, Ifm);
        false -> Mf0
    end,
    Ifa = xa_append_fast(Ifm, Pins),
    case (al_null(xa_mac_top_needs_p(Mf)) andalso al_null(xa_tr_needs_p(Mf))) of
        true -> nil;
        false -> case (Ifa =:= nil orelse Ifa =:= []) of
            true -> Pre = xa_expand_macros_pre_b(Mf, 0),
            case al_null(al_nth(1, Pre)) of
                true -> nil;
                false -> al_cons(al_nth(0, Pre), al_cdr(al_nth(1, Pre)))
            end;
            false -> Pre_1 = xa_expand_seeded_pre_b(Mf, Ifa, nil),
            case al_null(al_cdr(Pre_1)) of
                true -> nil;
                false -> al_cons(al_car(Pre_1), al_cdr(al_cdr(Pre_1)))
            end
        end
    end.

%% The `__xa_tgen_meta` records a unit publishes. Without sibling metas (interface phase 1, `partial`) a unit whose
%% templates need sibling declarations cannot expand yet: the attempt is trapped, and the unit publishes the
%% `(__xa_tgen_retry)` marker instead, which makes the linker re-derive its interface with sibling metas (phase 2),
%% where any failure is the real diagnostic its own compile would report.
% !caps: (!jit !try)
xa_tgx_iface_records(Forms0, Ifm, Pins, Privmap, Partial) ->
    case al_null(xa_tgx_maybe_p(Forms0)) of
        true -> nil;
        false -> case al_truthy(Partial) of
            true -> R = al_try(fun() -> xa_tgx_iface_records_core(Forms0, Ifm, Pins, Privmap) end),
            case (al_at(R, 0) =:= ok) of
                true -> al_at(R, 1);
                false -> [['__xa_tgen_retry']]
            end;
            false -> xa_tgx_iface_records_core(Forms0, Ifm, Pins, Privmap)
        end
    end.

%% Untrapped body of `xa-tgx-iface-records`.
% !caps: !jit
xa_tgx_iface_records_core(Forms0, Ifm, Pins, Privmap) ->
    Pre = xa_tgx_iface_pre_b(Forms0, Ifm, Pins),
    case (Pre =:= nil orelse Pre =:= []) of
        true -> nil;
        false -> al_car(xa_tgx_plan(al_car(Pre), Privmap, al_cdr(Pre)))
    end.

%% Lowercase names of the published templates of a record list, the extra `T` triggers of their unit.
xa_tgx_trigger_names(Recs, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> Acc;
        false -> case (al_truthy(xa_str_in(string:lowercase(al_str(al_car(al_car(Recs)))), "__xa_tgen_meta", "__xa_tgen_none")) andalso
            is_list(al_nth(1, al_car(Recs)))) of
            true -> xa_tgx_trigger_names(al_cdr(Recs), al_cons(al_nth(1, al_car(Recs)), Acc));
            false -> xa_tgx_trigger_names(al_cdr(Recs), Acc)
        end
    end.

%% The `__xa_tgen_meta` records of a list of interface items, the template imports of a unit compile.
xa_tgx_pick_items(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Items),
            M = case (al_truthy(xa_xif_item_kind_p(It, "xif-meta")) andalso al_pairp(al_cdr(It))) of
                true -> al_nth(1, It);
                false -> nil
            end,
            xa_tgx_pick_items(
                al_cdr(Items),
                case (al_truthy(xa_tgx_meta_p(M)) orelse al_truthy(xa_trxu_tdef_head_p(xa_trxu_head(M)))) of
                    true -> al_cons(M, Acc);
                    false -> Acc
                end
            )
    end.

%% Tests whether a metadata form is a Wave-T14 record (`__xa_tgen_meta`, `__xa_tgen_none` or the
%% `__xa_tgen_retry` marker) or a Wave-T18E parameterized-impl record, case-insensitively: the records that reach
%% Pass B only, never the trait table seeding (`xa-xif-pick-item-metas`).
xa_tgx_meta_p(M) ->
    case (is_list(M) andalso M =/= []) of
        true ->
            case is_atom(al_car(M)) of
                true ->
                    case (not al_null(al_car(M))) of
                        true ->
                            case xa_str_in(
                                string:lowercase(al_str(al_car(M))),
                                "__xa_tgen_meta",
                                "__xa_tgen_none",
                                "__xa_tgen_retry"
                            ) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_trxu_pimpl_head_p(string:lowercase(al_str(al_car(M))))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Tests whether a Wave-T14 record is a refusal (`__xa_tgen_none`).
xa_tgx_none_p(M) ->
    (string:lowercase(al_str(al_car(M))) =:= "__xa_tgen_none").

%% Splits Wave-T14 records into `(templates . refusals)`.
xa_tgx_split_none(Recs, Ts, Ns) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> al_cons(lists:reverse(Ts), lists:reverse(Ns));
        false -> case al_truthy(xa_tgx_none_p(al_car(Recs))) of
            true -> xa_tgx_split_none(al_cdr(Recs), Ts, al_cons(al_car(Recs), Ns));
            false -> xa_tgx_split_none(al_cdr(Recs), al_cons(al_car(Recs), Ts), Ns)
        end
    end.

%% Rejects this unit's call of a constrained generic its defining unit could not publish, with that unit's reason.
xa_tgx_chk_none(Ns, Used) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> true;
        false -> case al_truthy(xa_sb_has_p(al_nth(1, al_car(Ns)), Used)) of
            true -> error(("Trait error: constrained generic " ++ (al_nth(1, al_car(Ns)) ++ (" of a separately compiled unit cannot be instantiated across units: " ++ al_nth(2, al_car(Ns))))));
            false -> xa_tgx_chk_none(al_cdr(Ns), Used)
        end
    end.

%% Validates a `(__xa_tgen_none "<name>" "<reason>")` record.
xa_tgx_valid_none_p(M) ->
    case (is_list(M) andalso M =/= []) of
        true ->
            case al_truthy(xa_proper_list_p(M)) of
                true ->
                    case (xa_list_len(M) =:= 3) of
                        true ->
                            case is_atom(al_car(M)) of
                                true ->
                                    case al_truthy(xa_tgx_none_p(M)) of
                                        true ->
                                            case al_truthy(xa_tgx_valid_name_p(al_nth(1, M))) of
                                                true ->
                                                    (is_list(al_nth(2, M)) andalso (al_len(al_nth(2, M)) > 0));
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

%% Tests whether an imported template or linked function is private to its unit: its record says so, or it is
%% module-qualified and its module's `__xa_mod_meta` (when this unit sees it) does not export it, which wins over a
%% record claiming otherwise.
xa_tgx_priv_p(Nm, Pub, Mods) ->
    case (Pub =:= nil orelse Pub =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                M = xa_tr_name_mod(Nm),
                case (M =:= nil orelse M =:= []) of
                    true -> nil;
                    false ->
                        Hit = xa_avl_get(M, Mods),
                        ((not (Hit =:= nil orelse Hit =:= [])) andalso
                            al_null(xa_sb_has_p(al_cdr(xa_split_mod_prefix(Nm)), al_nth(0, al_cdr(Hit)))))
                end
            end
    end.

%% Rejects an imported template or linked function name this unit defines itself: the unit's definition would stand
%% in for the one the template calls, capturing every instance (a public twin is a duplicate definition anyway).
xa_tgx_chk_capture(Nm, Own) ->
    case al_truthy(xa_sb_has_p(Nm, Own)) of
        true -> error(("Trait error: this unit defines " ++ (Nm ++ ", which a constrained generic of a separately compiled unit calls; rename the local definition")));
        false -> true
    end.

%% Rejects every free reference of an imported template that this unit defines privately (`def-`, `defun-local`, a
%% private module member, a private stdlib override): the instance would call this unit's local definition instead
%% of the one every other instance of the same specialization calls. A public definition is the one global symbol of
%% that name in the manifest, so it is exactly what the reference means in every unit.
xa_tgx_chk_capture_all(Names, Own) ->
    case al_null((is_list(Names) andalso Names =/= [])) of
        true -> true;
        false ->
            Hit = xa_avl_get(al_car(Names), Own),
            _C = case (al_truthy(Hit) andalso al_null(xa_tgx_pub_p(al_cdr(Hit), al_car(Names), nil))) of
                true -> xa_tgx_chk_capture(al_car(Names), Own);
                false -> true
            end,
            xa_tgx_chk_capture_all(al_cdr(Names), Own)
    end.

%% Folds one template's link list into the private-name set, rejecting any linked name this unit redefines and any
%% entry that claims a module function public which its module does not export (`xa-trxu-chk-pub-link`).
xa_tgx_link_privs(Ls, Own, Mods, Priv) ->
    case al_null((is_list(Ls) andalso Ls =/= [])) of
        true -> Priv;
        false ->
            E = al_car(Ls),
            _Cap = xa_tgx_chk_capture(al_nth(0, E), Own),
            _Pub = xa_trxu_chk_pub_link(al_nth(0, E), al_nth(4, E), Mods),
            xa_tgx_link_privs(
                al_cdr(Ls),
                Own,
                Mods,
                case al_truthy(xa_tgx_priv_p(al_nth(0, E), al_nth(4, E), Mods)) of
                    true -> xa_avl_put(al_nth(0, E), true, Priv);
                    false -> Priv
                end
            )
    end.

%% Prepends the signature stubs of one template's link list onto `acc`.
xa_tgx_link_stubs(Ls, Acc) ->
    case al_null((is_list(Ls) andalso Ls =/= [])) of
        true -> Acc;
        false -> xa_tgx_link_stubs(al_cdr(Ls), al_cons(al_nth(5, al_car(Ls)), Acc))
    end.

%% Collects the imported template definitions with the signature stubs of the functions they link, and the private
%% names among them: `(defs . private-set)`.
xa_tgx_imports(Recs, Own, Mods, Defs, Priv) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> al_cons(lists:reverse(Defs), Priv);
        false ->
            R = al_car(Recs),
            Nm = al_nth(1, R),
            _Cap = xa_tgx_chk_capture(Nm, Own),
            _Fcap = xa_tgx_chk_capture_all(al_nth(5, R), Own),
            Priv1 = case al_truthy(xa_tgx_priv_p(Nm, al_nth(2, R), Mods)) of
                true -> xa_avl_put(Nm, true, Priv);
                false -> Priv
            end,
            xa_tgx_imports(
                al_cdr(Recs),
                Own,
                Mods,
                xa_tgx_link_stubs(al_nth(4, R), al_cons(al_nth(3, R), Defs)),
                xa_tgx_link_privs(al_nth(4, R), Own, Mods, Priv1)
            )
    end.

%% First name of a sorted list that a private set holds, or nil.
xa_tgx_first_priv(Ks, Priv) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(xa_sb_has_p(al_car(Ks), Priv)) of
            true -> al_car(Ks);
            false -> xa_tgx_first_priv(al_cdr(Ks), Priv)
        end
    end.

%% Templates imported from sibling units for Pass B (`xa-tr-pass-b-x`). This unit's own code (`forms`, before the
%% templates join it) may name neither a private template nor a private linked function, exactly as module privacy
%% forbids in a whole-program build, while the instances Pass B builds from a template keep its module-qualified
%% name and so belong to the template's own module.
xa_tgx_inject(Forms, Ifm, Tgen) ->
    case (Tgen =:= nil orelse Tgen =:= []) of
        true -> nil;
        false ->
            Own = xa_tgx_def_table(Forms, nil),
            Sp = xa_tgx_split_none(xa_trxu_norm_recs(Tgen, nil), nil, nil),
            Used = xa_tgx_syms([Forms], nil),
            _None = xa_tgx_chk_none(al_cdr(Sp), Used),
            R = xa_tgx_imports(al_car(Sp), Own, xa_mod_ifm_mods(Ifm, nil), nil, nil),
            Hit = case al_null(al_cdr(R)) of
                true -> nil;
                false -> xa_tgx_first_priv(xa_avl_keys_stk([Used], nil), al_cdr(R))
            end,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> al_car(R);
                false -> error(("Module error: " ++ (Hit ++ " is private to the separately compiled unit that defines it")))
            end
    end.

%% Rewrites the definitions of a unit's linked private functions to the public `defun` head, after privacy checks
%% and module-private localization ran, so the object defines them as linkable symbols with the ordinary calling
%% convention and guards (no closed-world assumption about their callers).
xa_tgx_globalize(Forms, Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Forms;
        false -> case (Forms =:= nil orelse Forms =:= []) of
            true -> lists:reverse(Acc);
            false -> F = al_car(Forms),
            Nm = xa_tgx_def_name(F),
            xa_tgx_globalize(
                al_cdr(Forms),
                Names,
                al_cons(case (al_truthy(Nm) andalso al_truthy(xa_sb_has_p(Nm, Names))) of
                    true -> al_cons(defun, al_cdr(F));
                    false -> F
                end, Acc)
            )
        end
    end.

%% Records a unit's linked functions `(linked private)` in its globals: every one under `" ?tgx-keep"`, the roots tree
%% shaking keeps (`xa-shake-mod-opts`), and the private ones under `" ?tgx"`, which the name-addressable export table
%% leaves out (`xa-export-names-for`).
xa_tgx_mark_mod(Lk, Mod) ->
    case al_null(al_car(Lk)) of
        true -> Mod;
        false ->
            xa_cmod_upd(
                Mod,
                ':globs',
                xa_sb_put(" ?tgx-keep", al_car(Lk), xa_sb_put(" ?tgx", al_nth(1, Lk), xa_cmod_xcmglobs(Mod)))
            )
    end.

%% The linked private functions recorded by `xa-tgx-mark-mod` (left out of the export table), or nil.
xa_tgx_marked(Mod) ->
    Globs = xa_cmod_xcmglobs(Mod),
    case (Globs =:= nil orelse Globs =:= []) of
        true -> nil;
        false -> xa_sb_get_val(" ?tgx", Globs)
    end.

%% Every linked function recorded by `xa-tgx-mark-mod`, public ones included (tree-shaking roots), or nil.
xa_tgx_keep(Mod) ->
    Globs = xa_cmod_xcmglobs(Mod),
    case (Globs =:= nil orelse Globs =:= []) of
        true -> nil;
        false -> xa_sb_get_val(" ?tgx-keep", Globs)
    end.

%% Tests whether a value is an integer in `[lo, hi)` (fixnum bounds, so the value is a fixnum).
xa_tgx_fx_in_p(X, Lo, Hi) ->
    (is_number(X) andalso al_null(is_float(X)) andalso (X >= Lo) andalso (X < Hi)).

%% Validates one generic header entry of a published template: a bare type or effect parameter, or a constrained
%% `(a Trait ...)` list of symbols.
xa_tgx_valid_tp_p(X) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(X) andalso X =/= []) of
                true ->
                    case al_truthy(xa_proper_list_p(X)) of
                        true ->
                            case al_pairp(al_cdr(X)) of true -> xa_tgx_all_syms_p(X); false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Tests whether a proper list holds only non-nil symbols.
xa_tgx_all_syms_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs)))) of
            true -> xa_tgx_all_syms_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Tests every entry of a generic header tail with `xa-tgx-valid-tp-p`.
xa_tgx_valid_tps_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso al_truthy(xa_trmp_kw_p(al_car(Xs)))) of
            true -> xa_trmp_tgx_where_p(al_car(Xs), al_cdr(Xs));
            false -> case ((is_list(Xs) andalso Xs =/= []) andalso al_truthy(xa_tgx_valid_tp_p(al_car(Xs)))) of
                true -> xa_tgx_valid_tps_p(al_cdr(Xs));
                false -> nil
            end
        end
    end.

%% Validates a published name: a non-empty lowercase string outside the reserved `__xat_` namespace.
xa_tgx_valid_name_p(Nm) ->
    (is_list(Nm) andalso
        (al_len(Nm) > 0) andalso
        (Nm =:= string:lowercase(Nm)) andalso
        al_null(xa_tr_reserved_name_p(Nm))).

%% Validates the template definition of a `__xa_tgen_meta` record: a proper `def`/`def-`/`defun`/`defun-local`
%% form defining exactly `nm` under a constrained generic header, with a proper parameter list and a body.
xa_tgx_valid_def_p(F, Nm) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case al_truthy(xa_proper_list_p(F)) of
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
                                                            case al_truthy(xa_proper_list_p(al_nth(1, F))) of
                                                                true ->
                                                                    case is_atom(al_car(al_nth(1, F))) of
                                                                        true ->
                                                                            case (not al_null(al_car(al_nth(1, F)))) of
                                                                                true ->
                                                                                    case (string:lowercase(al_str(al_car(al_nth(1, F)))) =:= Nm) of
                                                                                        true ->
                                                                                            case al_truthy(xa_tgx_valid_tps_p(al_cdr(al_nth(1, F)))) of
                                                                                                true ->
                                                                                                    case al_truthy(xa_tr_cparam_hdr_p(al_nth(1, F))) of
                                                                                                        true ->
                                                                                                            case al_truthy(xa_proper_list_p(al_nth(2, F))) of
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

%% Tests whether a body follows a definition's parameters, an optional `-> <ret>` and an optional capability spec,
%% mirroring the linker's `xal-tgen-has-body-p`.
xa_tgx_has_body_p(Xs) ->
    R1 = case ((is_list(Xs) andalso Xs =/= []) andalso (al_car(Xs) =:= '->') andalso al_pairp(al_cdr(Xs))) of
        true -> al_cdr(al_cdr(Xs));
        false -> Xs
    end,
    R2 = case ((is_list(R1) andalso R1 =/= []) andalso
        al_pairp(al_cdr(R1)) andalso
        al_truthy(xa_tgx_cap_spec_p(al_car(R1)))) of
        true -> al_cdr(R1);
        false -> R1
    end,
    (is_list(R2) andalso R2 =/= []).

%% Validates a template's link list: `("<fn>" <arity> <umask> <cmask> <pub> <stub>)` entries naming functions of the
%% template's own module (a top-level template may link only public top-level functions), with an in-range arity,
%% a unique mask of at most 60 parameter bits, a capability mask of defined bits (0..9) and a body-less `defun` stub
%% of exactly that name and arity.
xa_tgx_valid_links_p(Ls, Mod) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> true;
        false -> case al_null((is_list(Ls) andalso Ls =/= [])) of
            true -> nil;
            false -> E = al_car(Ls),
            case (is_list(E) andalso E =/= []) of
                true ->
                    case al_truthy(xa_proper_list_p(E)) of
                        true ->
                            case (xa_list_len(E) =:= 6) of
                                true ->
                                    case al_truthy(xa_tgx_valid_name_p(al_nth(0, E))) of
                                        true ->
                                            case (xa_tr_name_mod(al_nth(0, E)) =:= Mod) of
                                                true ->
                                                    case al_truthy(xa_tgx_fx_in_p(al_nth(1, E), 0, 4096)) of
                                                        true ->
                                                            case is_number(al_nth(2, E)) of
                                                                true ->
                                                                    case al_null(is_float(al_nth(2, E))) of
                                                                        true ->
                                                                            case al_truthy(xa_fixnum_fits(al_nth(2, E))) of
                                                                                true ->
                                                                                    case (al_nth(2, E) >= 0) of
                                                                                        true ->
                                                                                            case al_truthy(xa_tgx_fx_in_p(al_nth(3, E), 0, 1024)) of
                                                                                                true ->
                                                                                                    case (al_null(al_nth(4, E)) orelse (al_nth(4, E) =:= true)) of
                                                                                                        true ->
                                                                                                            case ((not (Mod =:= nil orelse Mod =:= [])) orelse (al_nth(4, E) =:= true)) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xa_tgx_valid_stub_p(al_nth(5, E), al_nth(0, E), al_nth(1, E))) of
                                                                                                                        true ->
                                                                                                                            xa_tgx_valid_links_p(al_cdr(Ls), Mod);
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
            end
        end
    end.

%% Validates a link-list signature stub: `(defun <hdr> (<params>) [-> <ret>] [<caps>] nil)` defining exactly `nm` (a
%% plain or generic header without trait constraints) with `ar` parameters and no `&rest` tail.
%% Validates the tail of a signature stub after its parameter list: an optional `-> <ret>`, an optional capability
%% spec (a `!cap` symbol or a proper list of them), then the `nil` body and nothing else.
xa_tgx_valid_stub_tail_p(Xs) ->
    R1 = case ((is_list(Xs) andalso Xs =/= []) andalso (al_car(Xs) =:= '->') andalso al_pairp(al_cdr(Xs))) of
        true -> al_cdr(al_cdr(Xs));
        false -> Xs
    end,
    R2 = case ((is_list(R1) andalso R1 =/= []) andalso
        al_pairp(al_cdr(R1)) andalso
        al_truthy(xa_tgx_cap_spec_p(al_car(R1)))) of
        true -> al_cdr(R1);
        false -> R1
    end,
    ((is_list(R2) andalso R2 =/= []) andalso al_null(al_car(R2)) andalso al_null(al_cdr(R2))).

%% A capability spec: a `!cap` symbol or a non-empty proper list of them.
xa_tgx_cap_spec_p(X) ->
    case xa_sym_bang_p(X) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(X) andalso X =/= []) of
                true ->
                    case al_truthy(xa_proper_list_p(X)) of true -> xa_tgx_all_bang_p(X); false -> nil end;
                false -> nil
            end
    end.

%% Tests whether a proper list holds only `!`-prefixed symbols.
xa_tgx_all_bang_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(xa_sym_bang_p(al_car(Xs))) of
            true -> xa_tgx_all_bang_p(al_cdr(Xs));
            false -> nil
        end
    end.

xa_tgx_valid_stub_p(St, Nm, Ar) ->
    case (is_list(St) andalso St =/= []) of
        true ->
            case al_truthy(xa_proper_list_p(St)) of
                true ->
                    case is_atom(al_car(St)) of
                        true ->
                            case (al_car(St) =:= defun) of
                                true ->
                                    case (xa_list_len(St) >= 4) of
                                        true ->
                                            case al_truthy(xa_tgx_valid_stub_tail_p(al_cdr(al_cdr(al_cdr(St))))) of
                                                true ->
                                                    case al_truthy(begin
                                                        Hdr = al_nth(1, St),
                                                        case (is_atom(Hdr) andalso
                                                            (not (Hdr =:= nil orelse Hdr =:= [])) andalso
                                                            (string:lowercase(al_str(Hdr)) =:= Nm)) of
                                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                            _ ->
                                                                case (is_list(Hdr) andalso Hdr =/= []) of
                                                                    true ->
                                                                        case al_truthy(xa_proper_list_p(Hdr)) of
                                                                            true ->
                                                                                case is_atom(al_car(Hdr)) of
                                                                                    true ->
                                                                                        case (not al_null(al_car(Hdr))) of
                                                                                            true ->
                                                                                                case (string:lowercase(al_str(al_car(Hdr))) =:= Nm) of
                                                                                                    true ->
                                                                                                        xa_tgx_all_syms_p(al_cdr(Hdr));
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
                                                        end
                                                    end) of
                                                        true ->
                                                            case al_truthy(xa_proper_list_p(al_nth(2, St))) of
                                                                true ->
                                                                    ((xa_rest_marker_idx(al_nth(2, St), 0) < 0) andalso
                                                                        (xa_xif_param_count(al_nth(2, St), 0) =:= Ar));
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

%% Validates a sibling's `__xa_tgen_meta` record before it may join this unit's Pass B, mirroring
%% `xal-tgen-valid-p` in `tools/xao_linker/xa_xao_build.aln`, so both ends accept the same records.
xa_tgx_valid_meta_p(M) ->
    case (is_list(M) andalso M =/= []) of
        true ->
            case al_truthy(xa_proper_list_p(M)) of
                true ->
                    case (xa_list_len(M) =:= 6) of
                        true ->
                            case is_atom(al_car(M)) of
                                true ->
                                    case (string:lowercase(al_str(al_car(M))) =:= "__xa_tgen_meta") of
                                        true ->
                                            case al_truthy(xa_tgx_valid_name_p(al_nth(1, M))) of
                                                true ->
                                                    case (al_null(al_nth(2, M)) orelse (al_nth(2, M) =:= true)) of
                                                        true ->
                                                            case al_truthy(xa_tgx_valid_def_p(al_nth(3, M), al_nth(1, M))) of
                                                                true ->
                                                                    case al_truthy(xa_tgx_valid_links_p(al_nth(4, M), xa_tr_name_mod(al_nth(1, M)))) of
                                                                        true ->
                                                                            xa_tgx_valid_frees_p(al_nth(5, M));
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

%% Validates a template's free-reference list: a proper list of non-empty lowercase names outside `__xat_`.
xa_tgx_valid_frees_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso al_truthy(xa_tgx_valid_name_p(al_car(Xs)))) of
            true -> xa_tgx_valid_frees_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Drops every name an AVL set holds from a list, keeping order.
xa_tgx_drop_names(Names, Set, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_sb_has_p(al_car(Names), Set)) of
            true -> xa_tgx_drop_names(al_cdr(Names), Set, Acc);
            false -> xa_tgx_drop_names(al_cdr(Names), Set, al_cons(al_car(Names), Acc))
        end
    end.

%% Check-copy stubs for the imported templates this unit's own template check copies call. A check copy rewrites a
%% call of another template to that template's `<fn>__xat__chk` copy (`xa-tr-rw-generic`), which an imported
%% template never gets here (its defining unit checked it), so each one named is declared as a never-called
%% `defun-local` with the template's abstract header, parameters, return type and capability spec, enough for the
%% caller's check copy to typecheck and capability-check against.
xa_tgx_chk_stubs(Out, Extra, Ctx) ->
    Used = xa_tgx_syms([Out], nil),
    xa_tgx_chk_stubs_loop(Extra, Used, Ctx, nil).

%% Builds one stub per imported template definition whose check-copy name `used` holds.
xa_tgx_chk_stubs_loop(Defs, Used, Ctx, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nm = xa_tgx_def_name(al_car(Defs)),
            Hit = case ((Nm =:= nil orelse Nm =:= []) orelse al_null(xa_tgx_tmpl_p(al_car(Defs)))) of
                true -> nil;
                false -> xa_avl_get(("g:" ++ Nm), Ctx)
            end,
            xa_tgx_chk_stubs_loop(
                al_cdr(Defs),
                Used,
                Ctx,
                case (al_truthy(Hit) andalso al_truthy(xa_sb_has_p(xa_tr_chk_name(Nm), Used))) of
                    true -> al_cons(xa_tgx_chk_stub(Nm, al_cdr(Hit), Ctx), Acc);
                    false -> Acc
                end
            )
    end.

%% The check-copy stub of one imported template from its Pass B signature record `g`.
xa_tgx_chk_stub(Nm, G, Ctx) ->
    Ab = xa_trmp_chk_tps(
        Nm,
        G,
        xa_avl_put(" ?abs", true, xa_tr_abs_tps(al_nth(10, G), al_nth(8, G), nil)),
        Ctx
    ),
    Hps = xa_append_fast(
        xa_tr_syms(al_nth(10, G), nil),
        xa_append_fast(al_cdr(Ab), xa_tr_eff_syms(al_nth(11, G), nil))
    ),
    Nhdr = al_cons(al_sym(xa_tr_chk_name(Nm)), Hps),
    Body = [[error, "unreachable: cross-unit template check stub"]],
    Tail = case al_truthy(al_nth(5, G)) of
        true -> al_cons(al_nth(6, G), Body);
        false -> Body
    end,
    Ret = xa_trat_fix_ty(al_nth(4, G), al_car(Ab), Ctx),
    Full = case al_truthy(al_nth(3, G)) of
        true -> ['->' | al_cons(al_car(xa_tr_split_ret(Ret)), Tail)];
        false -> Tail
    end,
    ['defun-local' | [Nhdr | al_cons(xa_trmp_fix_params(al_nth(2, G), al_car(Ab), Ctx, nil), Full)]].

%% Interface items of a unit compile extended with one `(xif-sig "<fn>" <arity> <stub>)` item per function the link
%% lists of its imported templates name that no sibling `S` line already covers, so a linked private helper's unique
%% return, typed parameters and capability spec reach the unit's signature tables like any sibling function's.
xa_tgx_ext_items(Items) ->
    Recs = xa_trxu_norm_recs(xa_tgx_pick_items(Items, nil), nil),
    case (Recs =:= nil orelse Recs =:= []) of
        true -> Items;
        false -> xa_append_fast(Items, xa_tgx_link_sig_items(Recs, xa_tgx_sig_names(Items, nil), nil))
    end.

%% Names the `xif-sig` items of an item list declare, as an AVL set.
xa_tgx_sig_names(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false -> case (al_truthy(xa_xif_item_kind_p(al_car(Items), "xif-sig")) andalso
            is_list(al_nth(1, al_car(Items)))) of
            true -> xa_tgx_sig_names(al_cdr(Items), xa_avl_put(string:lowercase(al_nth(1, al_car(Items))), true, Acc));
            false -> xa_tgx_sig_names(al_cdr(Items), Acc)
        end
    end.

%% Builds the `xif-sig` items of the link lists of a record list, skipping names `seen` already holds.
xa_tgx_link_sig_items(Recs, Seen, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_tgx_none_p(al_car(Recs))) of
            true -> xa_tgx_link_sig_items(al_cdr(Recs), Seen, Acc);
            false -> R = xa_tgx_link_sig_one(al_nth(4, al_car(Recs)), Seen, Acc),
            xa_tgx_link_sig_items(al_cdr(Recs), al_car(R), al_cdr(R))
        end
    end.

%% Adds one link list's `xif-sig` items: `(seen . acc)`.
xa_tgx_link_sig_one(Ls, Seen, Acc) ->
    case al_null((is_list(Ls) andalso Ls =/= [])) of
        true -> al_cons(Seen, Acc);
        false -> case al_truthy(xa_sb_has_p(al_nth(0, al_car(Ls)), Seen)) of
            true -> xa_tgx_link_sig_one(al_cdr(Ls), Seen, Acc);
            false -> xa_tgx_link_sig_one(
                al_cdr(Ls),
                xa_avl_put(al_nth(0, al_car(Ls)), true, Seen),
                al_cons(['xif-sig', al_nth(0, al_car(Ls)), al_nth(1, al_car(Ls)), al_nth(5, al_car(Ls))], Acc)
            )
        end
    end.

%% Key part `<len>:<s>`, whose byte-length prefix delimits `s` whatever bytes it holds.
xa_tr_klen(S) ->
    (al_str(al_len(S)) ++ (":" ++ S)).

%% Injective trait-table key of two components, `<len a>:<a>|<b>`. `|` is legal inside a symbol (`a|b` reads as one
%% name), so the old `<a>|<b>` spelling let trait `a|b` at type `c` and trait `a` at type `b|c` share one key (a false
%% duplicate impl, or one impl's method helper answering another impl's call); the length prefix rules that out.
xa_tr_k2(A, B) ->
    (xa_tr_klen(A) ++ ("|" ++ B)).

%% Injective key of three components (`im:` method helpers, `normalize|` paths): `xa-tr-k2` nested on the last two.
xa_tr_k3(A, B, C) ->
    xa_tr_k2(A, xa_tr_k2(B, C)).

%% Decimal value of the bytes of `k` in [i, e), or -1 when one of them is not a digit.
xa_tr_k_num(K, I, E, Acc) ->
    case (I >= E) of
        true -> Acc;
        false -> case ((al_at(K, I) >= 48) andalso (al_at(K, I) =< 57)) of
            true -> xa_tr_k_num(K, (I + 1), E, ((Acc * 10) + (al_at(K, I) - 48)));
            false -> -1
        end
    end.

%% Components `(a . b)` of the `xa-tr-k2` key that starts at byte `off` of `k` (after its table tag), or nil when the
%% text there is not one.
xa_tr_k2_split(K, Off) ->
    C = string_find(K, ":", Off),
    N = case (C > Off) of
        true -> xa_tr_k_num(K, Off, C, 0);
        false -> -1
    end,
    E = (C + (1 + N)),
    case ((N < 0) orelse (E >= al_len(K)) orelse (not (al_at(K, E) =:= 124))) of
        true -> nil;
        false -> al_cons(al_sub(K, (C + 1), E), al_sub(K, (E + 1), al_len(K)))
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_div(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    Q = A div B,
    case (A rem B =/= 0) andalso ((A < 0) =/= (B < 0)) of
        true -> Q - 1;
        false -> Q
    end;
al_div(A, B) when is_float(A), is_float(B) ->
    A / B.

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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

