% [Alien pure view (erlang) | 225 fns, 0 structs | 23 effectful]
% effects: sys-exec=1, io=4
-module(alien_mod).
-export([xae_smv_table/2, xae_smv_decl_loop/2, xae_smv_table_loop/3, xae_smv_table_form/3, xae_smv_type_hdr/1, xae_smv_add_tps/2, xae_smv_table_struct/4, xae_smv_table_data/3, xae_smv_variants/4, xae_smv_bare_prom_p/3, xae_smv_raw_ftypes/4, xae_smv_put_vars/3, xae_smv_id_sub/2, xae_smv_expand_type/3, xae_smv_ta/5, xae_smv_ta_list/5, xae_smv_bind_sub/3, xae_smv_var/2, xae_smv_pvar_p/3, xae_smv_dup_loop/8, xae_smv_dup_push_or/5, xae_smv_flat_vars/4, xae_smv_collect_ors/2, xae_smv_check_or_vars/3, xae_smv_check_or_list/3, xae_smv_check_or_alts/4, xae_smv_split_all/2, xae_smv_check_dups/3, xae_smv_detect_pat/2, xae_smv_detect/2, xae_smv_any_adt_pat/2, xae_smv_any_adt/2, xae_smv_simple_fields_p/2, xae_smv_member_p/2, xae_smv_chk_arity/3, xae_smv_or_check/8, xae_smv_adt_validate/6, xae_smv_sub_or/3, xae_smv_ung_rows/3, xae_smv_targ_for/4, xae_smv_subst/3, xae_smv_domains/3, xae_smv_resolve/3, xae_smv_wild_p/2, xae_smv_wild_row_p/2, xae_smv_all_wild_p/2, xae_smv_wilds/2, xae_smv_replace_col/4, xae_smv_flat_ors/2, xae_smv_expand_rows/3, xae_smv_expand_alts/4, xae_smv_find_col/4, xae_smv_col_nonwild_p/3, xae_smv_spec_rows/6, xae_smv_push_vars/8, xae_smv_exhaust/3, xae_smv_check_exhaust/8, xae_smv_pt_chk/3, xae_smv_pt_chk_list/3, xae_smv_has_or_vars/3, xae_smv_find_or/2, xae_smv_find_or_cont/2, xae_smv_plug_alts/3, xae_smv_plug/2, xae_smv_dist_ors/3, xae_smv_arm_chk/3, xae_smv_arms_chk/3, xae_smv_norm_adt/2, xae_smv_scrut_targs/3, xae_smv_adt_pat_chk/2, xae_smv_adt_pat_chk_list/2, xae_smv_adt_arm_chk/2, xae_smv_adt_arms_chk/2, xae_smv_match/3, xae_smv_parse_recv/4, xae_smv_detect_recv/2, xae_smv_any_adt_recv/2, xae_smv_recv_loop/3, xae_smv_chk_bnd/1, xae_smv_walk/2, xae_smv_walk_list/2, xae_smv_walk_cond/2, xae_smv_walk_bodies/2, xae_smv_walk_recv_bodies/2, xae_smv_walk_bnds/2, xae_smv_chk_bnds/1, xae_smv_walk_bnd_inits/2, xae_smv_walk_qq_vec/5, xae_smv_walk_qq/3, xae_smv_lambda_body/1, xae_smv_binders/2, xae_smv_push_any/2, xae_smv_param_names/2, xae_smv_bnd_names/2, xae_smv_cls_pat_syms/2, xae_smv_pat_syms/2, xae_smv_typed_params/5, xae_smv_scope/4, xae_smv_def/2, xae_smv_walk_param_preds/2, xae_smv_top_form/2, xae_smv_top/2, xae_smv_program/2, xae_unwrap_mod_top/1, xae_has_trait_p/1, xae_top_head/1, xae_trait_order_loop/4, xae_trait_form_name/1, xae_trait_form_supers/1, xae_trait_entry_names/2, xae_trait_name_map/2, xae_trait_cycle_str/3, xae_trait_topo_visit/5, xae_trait_topo_supers/5, xae_trait_topo_loop/4, xae_trait_topo/1, xae_trait_order/1, xae_xat_bind_chk/1, xae_xat_chk_params/1, xae_xat_chk_bnds/1, xae_xat_chk_pat/1, xae_xat_chk_clauses/1, xae_xat_bnd_inits/2, xae_xat_push_param_preds/2, xae_xat_cls_exprs/2, xae_xat_chk_locals/1, xae_trait_macro_names/2, xae_trait_macro_hit_ms/3, xae_trait_macro_hit_l/3, xae_trait_chk_macros/2, xae_trait_chk_unqual_imports/2, xae_sym_set_loop/2, xae_eval_program/2, xae_b_xa_jit_call/2, xae_b_sys_exec/2, xae_b_proc_spawn/2, xae_b_proc_write/2, xae_b_proc_read_line/2, xae_b_proc_wait/2, xae_pmap_loop/4, xae_b_pmap/2, xae_b_force/2, xae_pmap_vec_loop/6, xae_b_pmap_vec/2, xae_pfold_step/5, xae_pfold_list_loop/5, xae_pfold_elem/3, xae_pfold_idx_loop/8, xae_pfold_k/1, xae_pfold_chunks/11, xae_pfold_run/7, xae_b_pfold/2, xae_b_byte_scan/3, xae_b_bytes_skip_ws/2, xae_b_bytes_scan_atom/2, xae_b_bytes_find_byte/2, xae_b_bytes_find_html_special/2, xae_html_special_at/3, xae_b_bytes_find_non_ascii/2, xae_b_bounded_scan/3, xae_b_slice/2, xae_b_slice_eq/2, xae_check_alist/1, xae_map_from_pairs_loop/3, xae_b_map_from_pairs/2, xae_map_merge_loop/4, xae_map_merge_entries/3, xae_b_map_merge/2, xae_b_map_fold/2, xae_check_f64num_list/2, xae_expect_f64vec/2, xae_b_f64_vec_from_list/2, xae_b_f64_vec_axpy/2, xae_expect_i64vec/2, xae_expect_i64_elem/1, xae_check_i64_list/1, xae_b_i64_vec_make/2, xae_b_i64_vec_from_list/2, xae_b_i64_vec_set/2, xae_expect_f32vec/2, xae_expect_i32vec/2, xae_expect_u8vec/2, xae_expect_i32/2, xae_expect_u8/2, xae_check_i32_list/3, xae_check_u8_list/3, xae_check_f32_list/3, xae_b_f32_vec_make/2, xae_b_f32_vec_from_list/2, xae_b_i32_vec_make/2, xae_b_i32_vec_from_list/2, xae_i32_dot_loop/5, xae_b_i32_vec_dot/2, xae_b_u8_vec_make/2, xae_b_u8_vec_from_list/2, xae_b_u8_vec_copy_str/2, xae_arity_exact/3, xae_span2d_ok/5, xae_b_u8_vec_copy_str_2d/2, xae_b_u8_vec_blit_2d/2, xae_b_u8_vec_find/2, xae_b_f64/2, xae_expect_pvec/2, xae_b_xa_pvec_ok_p/2, xae_b_xa_pvec_len/2, xae_b_xa_pvec_ref/2, xae_map_kv_loop/3, xae_b_map/2, xae_b_len/2, xae_b_at/2, xae_b_put/2, xae_b_str/2, xae_b_sym/2, xae_b_int/2, xae_b_byte/2, xae_b_map_get_or/2, xae_b_vec_get_or/2, xae_b_pvec_get_or/2, xae_b_list_head_or/2, xae_probe_native_nest_try/0, xae_try_unwrap/2, xae_b_xa_try/2, al_toplevel/0]).

%% Builds the struct/ADT table the compiler's xa-mac-collect-structs gives match expansion, from top-level forms only:
%% "s:<name>" -> struct field count, "v:<variant>" -> #(type nfields), "d:<type>" -> #(type variants tparams) with
%% variants #(name nfields field-types) in declaration order, " tp" -> every generic struct/data tparam, and for the
%% alias pass "n:<name>" -> struct/data tparam count, "t:<alias>" -> #(tparams target), " al" -> t when aliases exist.
xae_smv_table(Forms, Smap) ->
    xae_smv_table_loop(
        Forms,
        Smap,
        xae_smv_decl_loop(Forms, al_put(al_put(#{}, " tp", #{}), " smap", Smap))
    ).

%% Pass 1: records struct/data tparam counts and generic tparams, and top-level type aliases (xa-ta-collect-sd-loop,
%% xa-ta-collect-aliases); malformed declarations are skipped, their own validation reports them.
xae_smv_decl_loop(Forms, Tbl) ->
    case (is_list(Forms) andalso Forms =/= []) of
        true ->
            F = al_car(Forms),
            Hn = case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                al_pairp(al_cdr(F)) andalso
                al_truthy(xae_proper_list_p(F))) of
                true -> string:lowercase(al_str(al_car(F)));
                false -> ""
            end,
            Hdr = case (Hn =:= "") of
                true -> nil;
                false -> xae_smv_type_hdr(al_car(al_cdr(F)))
            end,
            xae_smv_decl_loop(
                al_cdr(Forms),
                case (Hdr =:= nil orelse Hdr =:= []) of
                    true -> Tbl;
                    false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data") orelse (Hn =:= "newtype")) of
                        true -> xae_smv_add_tps(
                            al_put(Tbl, ("n:" ++ al_car(Hdr)), xae_proper_list_len_loop(al_cdr(Hdr), 0)),
                            al_cdr(Hdr)
                        );
                        false -> case ((Hn =:= "type") andalso (xae_proper_list_len_loop(F, 0) =:= 3)) of
                            true -> al_put(al_put(Tbl, ("t:" ++ al_car(Hdr)), al_vec([al_cdr(Hdr), al_nth(2, F)])), " al", true);
                            false -> Tbl
                        end
                    end
                end
            );
        false -> Tbl
    end.

%% Pass 2: folds xae-smv-table-form over the top-level forms.
xae_smv_table_loop(Forms, Smap, Tbl) ->
    case (is_list(Forms) andalso Forms =/= []) of
        true -> xae_smv_table_loop(al_cdr(Forms), Smap, xae_smv_table_form(al_car(Forms), Smap, Tbl));
        false -> Tbl
    end.

%% Adds one top-level struct or data declaration; a malformed one is skipped (its own validation reports it) and the
%% first declaration of a name wins.
xae_smv_table_form(F, Smap, Tbl) ->
    case ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        al_pairp(al_cdr(F)) andalso
        al_truthy(xae_proper_list_p(F))) of
        true ->
            Hn = string:lowercase(al_str(al_car(F))),
            Hdr = xae_smv_type_hdr(al_car(al_cdr(F))),
            case (Hdr =:= nil orelse Hdr =:= []) of
                true -> Tbl;
                false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                    true -> xae_smv_table_struct(F, Hdr, Smap, Tbl);
                    false -> case (Hn =:= "data") of
                        true -> xae_smv_table_data(F, Hdr, Tbl);
                        false -> Tbl
                    end
                end
            end;
        false -> Tbl
    end.

%% Leniently parses a struct/data/alias header into (lowercase-name . lowercase-tparams), or nil when malformed.
xae_smv_type_hdr(Hdr) ->
    case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= []))) of
        true -> [string:lowercase(al_str(Hdr))];
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
            is_atom(al_car(Hdr)) andalso
            (not al_null(al_car(Hdr))) andalso
            al_pairp(al_cdr(Hdr)) andalso
            al_truthy(xae_proper_list_p(Hdr))) of
            true -> al_cons(string:lowercase(al_str(al_car(Hdr))), lists:reverse(xae_collect_sym_strs(al_cdr(Hdr), nil)));
            false -> nil
        end
    end.

%% Records every generic type parameter name in the table's " tp" set (the compiler's __all_tparams).
xae_smv_add_tps(Tbl, Tps) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> Tbl;
        false -> al_put(Tbl, " tp", xae_tparam_set(Tps, maps:get(" tp", Tbl, nil)))
    end.

%% Registers a struct's field count, using the evaluator's struct field-list reading (one `(f T)` spec vs a field list).
xae_smv_table_struct(F, Hdr, Smap, Tbl) ->
    Key = ("s:" ++ al_car(Hdr)),
    Fields = xae_defstruct_raw_fields(al_cdr(al_cdr(F)), xae_tparam_set(al_cdr(Hdr), #{}), Smap),
    Nf = xae_proper_list_len_loop(Fields, 0),
    case (maps:is_key(Key, Tbl) orelse (Nf < 0)) of
        true -> Tbl;
        false -> al_put(Tbl, Key, Nf)
    end.

%% Registers an ADT with its variants (field counts and alias-expanded field types); a declaration with a malformed
%% variant or field spec is skipped.
xae_smv_table_data(F, Hdr, Tbl) ->
    Tname = al_car(Hdr),
    Vs = case maps:is_key(("d:" ++ Tname), Tbl) of
        true -> bad;
        false -> xae_smv_variants(al_cdr(al_cdr(F)), xae_smv_id_sub(al_cdr(Hdr), #{}), Tbl, nil)
    end,
    case (Vs =:= bad) of
        true -> Tbl;
        false -> xae_smv_put_vars(Vs, Tname, al_put(Tbl, ("d:" ++ Tname), al_vec([Tname, Vs, al_cdr(Hdr)])))
    end.

%% Parses the variant specs of a data declaration into #(name nfields field-types), or the symbol `bad`.
xae_smv_variants(Vars, Sub, Tbl, Acc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Vars) andalso Vars =/= [])) of
            true -> bad;
            false -> V = al_car(Vars),
            case (is_atom(V) andalso (not (V =:= nil orelse V =:= []))) of
                true -> xae_smv_variants(
                    al_cdr(Vars),
                    Sub,
                    Tbl,
                    al_cons(al_vec([string:lowercase(al_str(V)), 0, nil]), Acc)
                );
                false -> case ((is_list(V) andalso V =/= []) andalso
                    is_atom(al_car(V)) andalso
                    (not al_null(al_car(V))) andalso
                    al_truthy(xae_proper_list_p(V))) of
                    true -> Raws = xae_smv_raw_ftypes(al_cdr(V), Sub, Tbl, nil),
                    case (Raws =:= bad) of
                        true -> bad;
                        false ->
                            xae_smv_variants(
                                al_cdr(Vars),
                                Sub,
                                Tbl,
                                al_cons(al_vec([string:lowercase(al_str(al_car(V))), xae_proper_list_len_loop(Raws, 0), Raws]), Acc)
                            )
                    end;
                    false -> bad
                end
            end
        end
    end.

%% True when bare variant field symbol `sp` auto-promotes to a typed field (0-arity declared type, in-scope value
%% generic parameter, or nullary builtin value type), matching `xae-rewrite-fields-type-promote` and the AOT compiler.
% -spec xae_smv_bare_prom_p(any(), any(), any()) -> boolean().
xae_smv_bare_prom_p(Sp, Sub, Tbl) ->
    case ((Sp =:= nil orelse Sp =:= []) orelse (Sp =:= true)) of
        true -> nil;
        false ->
            Low = string:lowercase(al_str(Sp)),
            Nar = maps:get(("n:" ++ Low), Tbl, nil),
            Tal = maps:get(("t:" ++ Low), Tbl, nil),
            Sar = xae_lookup_tdecl_arity(Low, maps:get(" smap", Tbl, nil)),
            case (not (Nar =:= nil orelse Nar =:= [])) of
                true -> (Nar =:= 0);
                false -> case (not (Tal =:= nil orelse Tal =:= [])) of
                    true -> al_null(al_at(Tal, 0));
                    false -> case (not (Sar =:= nil orelse Sar =:= [])) of
                        true -> (Sar =:= 0);
                        false -> case (maps:is_key(Low, Sub) andalso (al_len(Low) > 0) andalso (not (al_at(Low, 0) =:= 33))) of
                            true -> true;
                            false -> xae_promotable_builtin_p(Sp)
                        end
                    end
                end
            end
    end.

%% Field types of a variant's field specs (0 for an untyped field, as xa-mac-struct-rawftypes) after bare-symbol
%% auto-promotion and the compiler's alias pass, or `bad` for a malformed spec.
xae_smv_raw_ftypes(Specs, Sub, Tbl, Acc) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Sp = al_car(Specs),
            case (is_atom(Sp) andalso (not (Sp =:= nil orelse Sp =:= []))) of
                true -> xae_smv_raw_ftypes(
                    al_cdr(Specs),
                    Sub,
                    Tbl,
                    al_cons(case al_truthy(xae_smv_bare_prom_p(Sp, Sub, Tbl)) of
                        true -> xae_smv_expand_type(Sp, Sub, Tbl);
                        false -> 0
                    end, Acc)
                );
                false -> case ((is_list(Sp) andalso Sp =/= []) andalso
                    is_atom(al_car(Sp)) andalso
                    al_pairp(al_cdr(Sp)) andalso
                    al_null(al_cdr(al_cdr(Sp)))) of
                    true -> xae_smv_raw_ftypes(
                        al_cdr(Specs),
                        Sub,
                        Tbl,
                        al_cons(xae_smv_expand_type(al_car(al_cdr(Sp)), Sub, Tbl), Acc)
                    );
                    false -> bad
                end
            end
    end.

%% Registers each variant name of an ADT as "v:<name>" -> #(type nfields), keeping the first owner of a name.
xae_smv_put_vars(Vs, Tname, Tbl) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Tbl;
        false ->
            Key = ("v:" ++ al_at(al_car(Vs), 0)),
            xae_smv_put_vars(
                al_cdr(Vs),
                Tname,
                case maps:is_key(Key, Tbl) of
                    true -> Tbl;
                    false -> al_put(Tbl, Key, al_vec([Tname, al_at(al_car(Vs), 1)]))
                end
            )
    end.

%% Identity substitution of enclosing type parameters, which shadow aliases (xa-ta-tpset-submap).
xae_smv_id_sub(Tps, Acc) ->
    case (is_list(Tps) andalso Tps =/= []) of
        true -> xae_smv_id_sub(al_cdr(Tps), al_put(Acc, al_car(Tps), al_sym(al_car(Tps))));
        false -> Acc
    end.

%% Applies the compiler's alias pass to a declared type when the program has aliases (it skips the pass otherwise).
xae_smv_expand_type(Te, Sub, Tbl) ->
    case al_truthy(maps:get(" al", Tbl, nil)) of
        true -> xae_smv_ta(Te, Sub, #{}, Tbl, 64);
        false -> Te
    end.

%% Mirrors the compiler's type-alias expansion (xa-ta-exp-eval), which rewrites declared types before match expansion:
%% aliases are substituted (`submap` binds shadowing type parameters and alias parameters) and, inside an alias body, a
%% bare non-generic struct/data name becomes `(struct Name)`, an opaque domain for exhaustiveness. Expansion errors
%% (arity, cycles) keep the type as written; the evaluator's alias validation reports them.
% -spec xae_smv_ta(any(), any(), any(), any(), integer()) -> any().
xae_smv_ta(Te, Submap, Vis, Tbl, Fuel) ->
    case (Fuel =< 0) of
        true -> Te;
        false -> case (is_atom(Te) andalso (not (Te =:= nil orelse Te =:= []))) of
            true -> Low = string:lowercase(al_str(Te)),
            Ent = maps:get(("t:" ++ Low), Tbl, nil),
            case maps:is_key(Low, Submap) of
                true -> maps:get(Low, Submap, nil);
                false -> case (Ent =:= nil orelse Ent =:= []) of
                    true -> case ((al_len(Vis) > 0) andalso (maps:get(("n:" ++ Low), Tbl, nil) =:= 0)) of
                        true -> [struct, Te];
                        false -> Te
                    end;
                    false -> case ((not al_null(al_at(Ent, 0))) orelse maps:is_key(Low, Vis)) of
                        true -> Te;
                        false -> xae_smv_ta(al_at(Ent, 1), #{}, al_put(Vis, Low, true), Tbl, al_wrap((Fuel - 1)))
                    end
                end
            end;
            false -> case ((is_list(Te) andalso Te =/= []) andalso
                is_atom(al_car(Te)) andalso
                (not al_null(al_car(Te))) andalso
                al_truthy(xae_proper_list_p(Te))) of
                true -> Hs = string:lowercase(al_str(al_car(Te))),
                Ent_1 = maps:get(("t:" ++ Hs), Tbl, nil),
                case ((Hs =:= "struct") orelse (Hs =:= "fn")) of
                    true -> Te;
                    false -> case (Ent_1 =:= nil orelse Ent_1 =:= []) of
                        true -> case al_null(al_cdr(Te)) of
                            true -> Te;
                            false -> al_cons(al_car(Te), xae_smv_ta_list(al_cdr(Te), Submap, Vis, Tbl, Fuel))
                        end;
                        false -> case (maps:is_key(Hs, Vis) orelse
                            (not (xae_proper_list_len_loop(al_at(Ent_1, 0), 0) =:= xae_proper_list_len_loop(al_cdr(Te), 0)))) of
                            true -> Te;
                            false -> xae_smv_ta(
                                al_at(Ent_1, 1),
                                xae_smv_bind_sub(al_at(Ent_1, 0), xae_smv_ta_list(al_cdr(Te), Submap, Vis, Tbl, Fuel), #{}),
                                al_put(Vis, Hs, true),
                                Tbl,
                                al_wrap((Fuel - 1))
                            )
                        end
                    end
                end;
                false -> Te
            end
        end
    end.

%% Expands each type of a list (alias arguments or constructor arguments) under the current substitution.
% -spec xae_smv_ta_list(any(), any(), any(), any(), integer()) -> any().
xae_smv_ta_list(Xs, Submap, Vis, Tbl, Fuel) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> al_cons(xae_smv_ta(al_car(Xs), Submap, Vis, Tbl, Fuel), xae_smv_ta_list(al_cdr(Xs), Submap, Vis, Tbl, Fuel));
        false -> nil
    end.

%% Binds alias parameters to their expanded argument types (xa-ta-bind-submap).
xae_smv_bind_sub(Tps, Vals, Acc) ->
    case ((is_list(Tps) andalso Tps =/= []) andalso (is_list(Vals) andalso Vals =/= [])) of
        true -> xae_smv_bind_sub(al_cdr(Tps), al_cdr(Vals), al_put(Acc, al_car(Tps), al_car(Vals)));
        false -> Acc
    end.

%% Variant record #(type nfields) of a lowercase name, or nil.
% -spec xae_smv_var(any(), string()) -> any().
xae_smv_var(Tbl, Nm) ->
    maps:get(("v:" ++ Nm), Tbl, nil).

%% Mirrors xa-mac-pat-var-sym-p: a symbol other than `_`, `nil` and `t` binds a variable unless, in an ADT match, it
%% names a variant.
% -spec xae_smv_pvar_p(any(), any(), any()) -> boolean().
xae_smv_pvar_p(P, AllowAdt, Tbl) ->
    case is_atom(P) of
        true ->
            begin
                Nm = string:lowercase(al_str(P)),
                ((not (Nm =:= "_")) andalso
                    (not (Nm =:= "nil")) andalso
                    (not (Nm =:= "t")) andalso
                    ((not al_truthy(AllowAdt)) orelse al_null(xae_smv_var(Tbl, Nm))))
            end;
        false -> nil
    end.

%% Mirrors xa-mac-pat-dup-loop: no pattern binds a variable twice along any `or` path, within the compiler's limits
%% (65536 steps, 512 `or` patterns, 64 queued alternatives).
% -spec xae_smv_dup_loop(any(), any(), any(), any(), any(), integer(), integer(), integer()) -> any().
xae_smv_dup_loop(Stk, Seen, Alts, AllowAdt, Tbl, Brcnt, Orsteps, Steps) ->
    case (Steps > 65536) of
        true -> xae_raise("Match pattern complexity limit exceeded");
        false ->
            Nsteps = al_wrap((Steps + 1)),
            case (Stk =:= nil orelse Stk =:= []) of
                true -> case (Alts =:= nil orelse Alts =:= []) of
                    true -> true;
                    false ->
                        xae_smv_dup_loop(
                            al_car(al_car(Alts)),
                            al_cdr(al_car(Alts)),
                            al_cdr(Alts),
                            AllowAdt,
                            Tbl,
                            Brcnt,
                            Orsteps,
                            Nsteps
                        )
                end;
                false -> case al_truthy(xae_smv_pvar_p(al_car(Stk), AllowAdt, Tbl)) of
                    true -> Low = string:lowercase(al_str(al_car(Stk))),
                    case maps:is_key(Low, Seen) of
                        true -> xae_raise(("Match error: duplicate pattern variable " ++ al_str(al_car(Stk))));
                        false -> xae_smv_dup_loop(al_cdr(Stk), al_put(Seen, Low, true), Alts, AllowAdt, Tbl, Brcnt, Orsteps, Nsteps)
                    end;
                    false -> case ((not al_pairp(al_car(Stk))) orelse (not is_atom(al_car(al_car(Stk))))) of
                        true -> xae_smv_dup_loop(al_cdr(Stk), Seen, Alts, AllowAdt, Tbl, Brcnt, Orsteps, Nsteps);
                        false -> P = al_car(Stk),
                        Rem = al_cdr(Stk),
                        Hn = string:lowercase(al_str(al_car(P))),
                        case (not al_truthy(xae_proper_list_p(al_cdr(P)))) of
                            true -> xae_raise(
                                case (Hn =:= "or") of
                                    true -> "match: invalid or pattern";
                                    false -> "match: invalid pattern list"
                                end
                            );
                            false -> case (Hn =:= "quote") of
                                true -> case (al_pairp(al_cdr(P)) andalso al_null(al_cdr(al_cdr(P)))) of
                                    true -> xae_smv_dup_loop(Rem, Seen, Alts, AllowAdt, Tbl, Brcnt, Orsteps, Nsteps);
                                    false -> xae_raise("Match error: quote pattern expects 1 argument")
                                end;
                                false -> case (Hn =:= "__xa_vec_lit") of
                                    true -> xae_smv_dup_loop(Rem, Seen, Alts, AllowAdt, Tbl, Brcnt, Orsteps, Nsteps);
                                    false -> case (Hn =:= ":") of
                                        true -> Sub = case al_pairp(al_cdr(P)) of
                                            true -> al_cons(al_car(al_cdr(P)), Rem);
                                            false -> Rem
                                        end,
                                        xae_smv_dup_loop(Sub, Seen, Alts, AllowAdt, Tbl, Brcnt, Orsteps, Nsteps);
                                        false -> case (Hn =:= "record") of
                                            true -> It = xae_t18_rec_extract_items(al_cdr(P), nil, nil),
                                            Ns = xae_t18_smv_add_binders_dup(al_car(It), Seen),
                                            xae_smv_dup_loop(xae_rev_onto(al_cdr(It), Rem), Ns, Alts, AllowAdt, Tbl, Brcnt, Orsteps, Nsteps);
                                            false -> case (Hn =:= "or") of
                                                true -> Nos = al_wrap((Orsteps + 1)),
                                                case (Nos > 512) of
                                                    true -> xae_raise("Match error: pattern or-expansion limit exceeded");
                                                    false -> case al_null(al_cdr(P)) of
                                                        true -> xae_smv_dup_loop(Rem, Seen, Alts, AllowAdt, Tbl, Brcnt, Nos, Nsteps);
                                                        false -> Pr = xae_smv_dup_push_or(al_cdr(al_cdr(P)), Rem, Seen, Alts, Brcnt),
                                                        xae_smv_dup_loop(
                                                            al_cons(al_car(al_cdr(P)), Rem),
                                                            Seen,
                                                            al_car(Pr),
                                                            AllowAdt,
                                                            Tbl,
                                                            al_cdr(Pr),
                                                            Nos,
                                                            Nsteps
                                                        )
                                                    end
                                                end;
                                                false -> xae_smv_dup_loop(xae_rev_onto(al_cdr(P), Rem), Seen, Alts, AllowAdt, Tbl, Brcnt, Orsteps, Nsteps)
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

%% Mirrors xa-mac-pat-dup-push-or: queues the other `or` alternatives with the current binder set (64-branch cap).
% -spec xae_smv_dup_push_or(any(), any(), any(), any(), integer()) -> any().
xae_smv_dup_push_or(Args, Rem, Seen, Alts, Brcnt) ->
    case (is_list(Args) andalso Args =/= []) of
        true ->
            Nb = al_wrap((Brcnt + 1)),
            case (Nb > 64) of
                true -> xae_raise("Match error: pattern or-expansion limit exceeded");
                false ->
                    xae_smv_dup_push_or(
                        al_cdr(Args),
                        Rem,
                        Seen,
                        al_cons(al_cons(al_cons(al_car(Args), Rem), Seen), Alts),
                        Nb
                    )
            end;
        false -> al_cons(Alts, Brcnt)
    end.

%% Mirrors xa-mac-pat-flat-vars-loop: the set of variables a pattern binds (the first alternative of each `or`).
xae_smv_flat_vars(Stk, AllowAdt, Tbl, Vset) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Vset;
        false -> case al_truthy(xae_smv_pvar_p(al_car(Stk), AllowAdt, Tbl)) of
            true -> xae_smv_flat_vars(
                al_cdr(Stk),
                AllowAdt,
                Tbl,
                al_put(Vset, string:lowercase(al_str(al_car(Stk))), true)
            );
            false -> case ((not al_pairp(al_car(Stk))) orelse (not is_atom(al_car(al_car(Stk))))) of
                true -> xae_smv_flat_vars(al_cdr(Stk), AllowAdt, Tbl, Vset);
                false -> P = al_car(Stk),
                Hn = string:lowercase(al_str(al_car(P))),
                case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                    true -> xae_smv_flat_vars(al_cdr(Stk), AllowAdt, Tbl, Vset);
                    false -> case (Hn =:= ":") of
                        true -> xae_smv_flat_vars(
                            case al_pairp(al_cdr(P)) of
                                true -> al_cons(al_car(al_cdr(P)), al_cdr(Stk));
                                false -> al_cdr(Stk)
                            end,
                            AllowAdt,
                            Tbl,
                            Vset
                        );
                        false -> case (Hn =:= "record") of
                            true -> It = xae_t18_rec_extract_items(al_cdr(P), nil, nil),
                            xae_smv_flat_vars(
                                xae_rev_onto(al_cdr(It), al_cdr(Stk)),
                                AllowAdt,
                                Tbl,
                                xae_t18_add_binders_set(al_car(It), Vset)
                            );
                            false -> case (Hn =:= "or") of
                                true -> xae_smv_flat_vars(
                                    case al_pairp(al_cdr(P)) of
                                        true -> al_cons(al_car(al_cdr(P)), al_cdr(Stk));
                                        false -> al_cdr(Stk)
                                    end,
                                    AllowAdt,
                                    Tbl,
                                    Vset
                                );
                                false -> xae_smv_flat_vars(xae_rev_onto(al_cdr(P), al_cdr(Stk)), AllowAdt, Tbl, Vset)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Mirrors xa-mac-collect-ors-loop: the alternative lists of every `or` subpattern, nested ones included.
xae_smv_collect_ors(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case ((not al_pairp(al_car(Stk))) orelse (not is_atom(al_car(al_car(Stk))))) of
            true -> xae_smv_collect_ors(al_cdr(Stk), Acc);
            false -> P = al_car(Stk),
            Hn = string:lowercase(al_str(al_car(P))),
            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                true -> xae_smv_collect_ors(al_cdr(Stk), Acc);
                false -> case (Hn =:= ":") of
                    true -> xae_smv_collect_ors(
                        case al_pairp(al_cdr(P)) of
                            true -> al_cons(al_car(al_cdr(P)), al_cdr(Stk));
                            false -> al_cdr(Stk)
                        end,
                        Acc
                    );
                    false -> case (Hn =:= "record") of
                        true -> It = xae_t18_rec_extract_items(al_cdr(P), nil, nil),
                        xae_smv_collect_ors(xae_rev_onto(al_cdr(It), al_cdr(Stk)), Acc);
                        false -> xae_smv_collect_ors(
                            xae_rev_onto(al_cdr(P), al_cdr(Stk)),
                            case (Hn =:= "or") of
                                true -> al_cons(al_cdr(P), Acc);
                                false -> Acc
                            end
                        )
                    end
                end
            end
        end
    end.

%% Mirrors xa-mac-check-or-vars-pat: every `or` subpattern is a non-empty proper list whose alternatives all bind the
%% variables of its first alternative.
xae_smv_check_or_vars(Pat, AllowAdt, Tbl) ->
    xae_smv_check_or_list(xae_smv_collect_ors([Pat], nil), AllowAdt, Tbl).

%% Checks each collected `or` alternative list in turn (xa-mac-check-one-or).
xae_smv_check_or_list(Ors, AllowAdt, Tbl) ->
    case (Ors =:= nil orelse Ors =:= []) of
        true -> true;
        false -> case (al_null(al_car(Ors)) orelse (not al_truthy(xae_proper_list_p(al_car(Ors))))) of
            true -> xae_raise("Match error: invalid or-pattern");
            false -> Alts = al_car(Ors),
            Ref = xae_smv_flat_vars([al_car(Alts)], AllowAdt, Tbl, #{}),
            _Ok = xae_smv_check_or_alts(al_cdr(Alts), Ref, AllowAdt, Tbl),
            xae_smv_check_or_list(al_cdr(Ors), AllowAdt, Tbl)
        end
    end.

%% Rejects an `or` alternative whose binder set differs from the first alternative's (xa-mac-check-or-alts-loop).
xae_smv_check_or_alts(Alts, Ref, AllowAdt, Tbl) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> true;
        false -> case al_truthy(begin
            Vs = xae_smv_flat_vars([al_car(Alts)], AllowAdt, Tbl, #{}),
            case (al_len(Vs) =:= al_len(Ref)) of
                true ->
                    xae_var_keys_in_p(maps:keys(Vs), Ref);
                false -> nil
            end
        end) of
            true -> xae_smv_check_or_alts(al_cdr(Alts), Ref, AllowAdt, Tbl);
            false -> xae_raise("Match error: or-pattern alternatives must bind identical variables")
        end
    end.

%% Mirrors xa-mac-split-all-clauses: #(pat hasg guard body) per clause, with a bare top-level `else` read as `_`.
xae_smv_split_all(Cls, Acc) ->
    case (is_list(Cls) andalso Cls =/= []) of
        true ->
            Sc = xae_split_match_clause(al_car(Cls)),
            xae_smv_split_all(
                al_cdr(Cls),
                al_cons(al_vec([xae_norm_top_pat(al_at(Sc, 0), nil), al_at(Sc, 1), al_at(Sc, 2), al_at(Sc, 3)]), Acc)
            );
        false -> lists:reverse(Acc)
    end.

%% Mirrors xa-mac-check-clause-dups: binder uniqueness then `or` consistency for every split clause, in order.
xae_smv_check_dups(Scls, AllowAdt, Tbl) ->
    case (Scls =:= nil orelse Scls =:= []) of
        true -> true;
        false ->
            Pat = al_at(al_car(Scls), 0),
            _D = xae_smv_dup_loop([Pat], #{}, nil, AllowAdt, Tbl, 1, 0, 0),
            _O = xae_smv_check_or_vars(Pat, AllowAdt, Tbl),
            xae_smv_check_dups(al_cdr(Scls), AllowAdt, Tbl)
    end.

%% Mirrors xa-mac-adt-detect-pat: the data record of the first variant a top-level pattern (or a top-level `or`
%% alternative) names, or nil.
xae_smv_detect_pat(Stk, Tbl) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Stk)) andalso is_atom(al_car(al_car(Stk)))) of
            true -> Pat = al_car(Stk),
            Hn = string:lowercase(al_str(al_car(Pat))),
            case (Hn =:= "or") of
                true ->
                    xae_smv_detect_pat(
                        (case al_truthy(xae_proper_list_p(al_cdr(Pat))) of
                            true -> al_cdr(Pat);
                            false -> nil
                        end ++ al_cdr(Stk)),
                        Tbl
                    );
                false ->
                    V = xae_smv_var(Tbl, Hn),
                    case (V =:= nil orelse V =:= []) of
                        true -> xae_smv_detect_pat(al_cdr(Stk), Tbl);
                        false -> maps:get(("d:" ++ al_at(V, 0)), Tbl, nil)
                    end
            end;
            false -> case is_atom(al_car(Stk)) of
                true -> Sn = string:lowercase(al_str(al_car(Stk))),
                case ((Sn =:= "_") orelse (Sn =:= "else") orelse (Sn =:= "t") orelse (Sn =:= "nil")) of
                    true -> xae_smv_detect_pat(al_cdr(Stk), Tbl);
                    false ->
                        V_1 = xae_smv_var(Tbl, Sn),
                        case (V_1 =:= nil orelse V_1 =:= []) of
                            true -> xae_smv_detect_pat(al_cdr(Stk), Tbl);
                            false -> maps:get(("d:" ++ al_at(V_1, 0)), Tbl, nil)
                        end
                end;
                false -> xae_smv_detect_pat(al_cdr(Stk), Tbl)
            end
        end
    end.

%% Mirrors xa-mac-adt-detect: the data record of the first clause whose top-level pattern names a variant.
xae_smv_detect(Cls, Tbl) ->
    case (is_list(Cls) andalso Cls =/= []) of
        true ->
            Hit = case al_pairp(al_car(Cls)) of
                true -> xae_smv_detect_pat([al_car(al_car(Cls))], Tbl);
                false -> nil
            end,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xae_smv_detect(al_cdr(Cls), Tbl);
                false -> Hit
            end;
        false -> nil
    end.

%% Mirrors xa-mac-has-any-adt-pat: does a variant name appear at any depth of a pattern (outside quoted data)?
xae_smv_any_adt_pat(Stk, Tbl) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Stk)) andalso is_atom(al_car(al_car(Stk)))) of
            true -> Pat = al_car(Stk),
            Hn = string:lowercase(al_str(al_car(Pat))),
            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                true -> xae_smv_any_adt_pat(al_cdr(Stk), Tbl);
                false -> case (Hn =:= ":") of
                    true -> xae_smv_any_adt_pat(
                        case al_pairp(al_cdr(Pat)) of
                            true -> al_cons(al_car(al_cdr(Pat)), al_cdr(Stk));
                            false -> al_cdr(Stk)
                        end,
                        Tbl
                    );
                    false -> case (Hn =:= "record") of
                        true -> It = xae_t18_rec_extract_items(al_cdr(Pat), nil, nil),
                        xae_smv_any_adt_pat((al_cdr(It) ++ al_cdr(Stk)), Tbl);
                        false -> case (not al_null(xae_smv_var(Tbl, Hn))) of
                            true -> true;
                            false -> xae_smv_any_adt_pat(
                                (case al_truthy(xae_proper_list_p(al_cdr(Pat))) of
                                    true -> al_cdr(Pat);
                                    false -> nil
                                end ++ al_cdr(Stk)),
                                Tbl
                            )
                        end
                    end
                end
            end;
            false -> case is_atom(al_car(Stk)) of
                true -> Sn = string:lowercase(al_str(al_car(Stk))),
                case ((Sn =:= "_") orelse (Sn =:= "else") orelse (Sn =:= "t") orelse (Sn =:= "nil")) of
                    true -> xae_smv_any_adt_pat(al_cdr(Stk), Tbl);
                    false -> case (not al_null(xae_smv_var(Tbl, Sn))) of
                        true -> true;
                        false -> xae_smv_any_adt_pat(al_cdr(Stk), Tbl)
                    end
                end;
                false -> xae_smv_any_adt_pat(al_cdr(Stk), Tbl)
            end
        end
    end.

%% Mirrors xa-mac-has-any-adt-p over raw match clauses.
xae_smv_any_adt(Cls, Tbl) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Cls)) andalso al_truthy(xae_smv_any_adt_pat([al_car(al_car(Cls))], Tbl))) of
            true -> true;
            false -> xae_smv_any_adt(al_cdr(Cls), Tbl)
        end
    end.

%% Mirrors xa-mac-adt-simple-fields-p: every field pattern is a plain variable or `_` (no literal or variant).
xae_smv_simple_fields_p(Pats, Tbl) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> true;
        false -> case is_atom(al_car(Pats)) of
            true -> Nm = string:lowercase(al_str(al_car(Pats))),
            case ((Nm =:= "nil") orelse (Nm =:= "t") orelse (not al_null(xae_smv_var(Tbl, Nm)))) of
                true -> nil;
                false -> xae_smv_simple_fields_p(al_cdr(Pats), Tbl)
            end;
            false -> nil
        end
    end.

%% Structural membership (`equal`) of a pattern among earlier unguarded arm patterns (xa-mac-adt-pat-in-list-p).
xae_smv_member_p(P, Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (P =:= al_car(Ps)) of
            true -> true;
            false -> xae_smv_member_p(P, al_cdr(Ps))
        end
    end.

%% Field-count check shared by ADT arm validation: raises the compiler's "expects N fields" message on a mismatch.
% -spec xae_smv_chk_arity(string(), any(), integer()) -> any().
xae_smv_chk_arity(Hn, V, Got) ->
    case (Got =:= al_at(V, 1)) of
        true -> true;
        false -> xae_raise(("Match error: variant " ++ Hn ++ " expects " ++ al_str(al_at(V, 1)) ++ " fields, got " ++ al_str(Got)))
    end.

%% Mirrors xa-mac-adt-or-check2: validates the alternatives of a top-level ADT `or` arm (variant membership, field
%% counts, duplicates against earlier arms) and returns #(seen seenpats owild).
xae_smv_or_check(Stk, Tname, Tbl, Hasg, Preseen, Seen, Seenpats, Owild) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_vec([Seen, Seenpats, Owild]);
        false ->
            P = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((P =:= nil orelse P =:= []) orelse
                (is_atom(P) andalso (string:lowercase(al_str(P)) =:= "nil"))) of
                true -> xae_raise("Match error: invalid nil pattern in data match");
                false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P))) of
                    true -> Hn = string:lowercase(al_str(al_car(P))),
                    Fargs = al_cdr(P),
                    case (not al_truthy(xae_proper_list_p(Fargs))) of
                        true -> xae_raise("Match error: invalid pattern list in data match");
                        false -> case (Hn =:= "or") of
                            true -> case (Fargs =:= nil orelse Fargs =:= []) of
                                true -> xae_raise("Match error: empty or-pattern in data match");
                                false -> xae_smv_or_check((Fargs ++ Rem), Tname, Tbl, Hasg, Preseen, Seen, Seenpats, Owild)
                            end;
                            false -> V = xae_smv_var(Tbl, Hn),
                            case (V =:= nil orelse V =:= []) of
                                true -> xae_raise(("Match error: unknown variant " ++ Hn));
                                false -> case (not (al_at(V, 0) =:= Tname)) of
                                    true -> xae_raise(("Match error: variant " ++ Hn ++ " does not belong to data type " ++ Tname));
                                    false -> case (not al_truthy(xae_smv_chk_arity(Hn, V, xae_proper_list_len_loop(Fargs, 0)))) of
                                        true -> nil;
                                        false -> case maps:is_key(Hn, Preseen) of
                                            true -> xae_raise(("Match error: duplicate pattern for variant " ++ Hn));
                                            false -> case ((not al_truthy(Hasg)) andalso al_truthy(xae_smv_member_p(P, Seenpats))) of
                                                true -> xae_raise(("Match error: duplicate pattern for variant " ++ Hn));
                                                false -> xae_smv_or_check(
                                                    Rem,
                                                    Tname,
                                                    Tbl,
                                                    Hasg,
                                                    Preseen,
                                                    case ((not al_truthy(Hasg)) andalso al_truthy(xae_smv_simple_fields_p(Fargs, Tbl))) of
                                                        true -> al_put(Seen, Hn, true);
                                                        false -> Seen
                                                    end,
                                                    case al_truthy(Hasg) of
                                                        true -> Seenpats;
                                                        false -> al_cons(P, Seenpats)
                                                    end,
                                                    Owild
                                                )
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end;
                    false -> case is_atom(P) of
                        true -> Sn = string:lowercase(al_str(P)),
                        V_1 = case (Sn =:= "t") of
                            true -> nil;
                            false -> xae_smv_var(Tbl, Sn)
                        end,
                        case (Sn =:= "t") of
                            true -> xae_smv_or_check(Rem, Tname, Tbl, Hasg, Preseen, Seen, Seenpats, Owild);
                            false -> case (V_1 =:= nil orelse V_1 =:= []) of
                                true -> xae_smv_or_check(Rem, Tname, Tbl, Hasg, Preseen, Seen, Seenpats, true);
                                false -> case (not (al_at(V_1, 0) =:= Tname)) of
                                    true -> xae_raise(("Match error: variant " ++ Sn ++ " does not belong to data type " ++ Tname));
                                    false -> case (not (al_at(V_1, 1) =:= 0)) of
                                        true -> xae_raise(("Match error: variant " ++ Sn ++ " expects " ++ al_str(al_at(V_1, 1)) ++ " fields, got 0"));
                                        false -> case maps:is_key(Sn, Preseen) of
                                            true -> xae_raise(("Match error: duplicate pattern for variant " ++ Sn));
                                            false -> case ((not al_truthy(Hasg)) andalso al_truthy(xae_smv_member_p(P, Seenpats))) of
                                                true -> xae_raise(("Match error: duplicate pattern for variant " ++ Sn));
                                                false -> xae_smv_or_check(
                                                    Rem,
                                                    Tname,
                                                    Tbl,
                                                    Hasg,
                                                    Preseen,
                                                    case al_truthy(Hasg) of
                                                        true -> Seen;
                                                        false -> al_put(Seen, Sn, true)
                                                    end,
                                                    case al_truthy(Hasg) of
                                                        true -> Seenpats;
                                                        false -> al_cons(P, Seenpats)
                                                    end,
                                                    Owild
                                                )
                                            end
                                        end
                                    end
                                end
                            end
                        end;
                        false -> xae_raise("Match error: invalid pattern in data match")
                    end
                end
            end
    end.

%% Mirrors xa-mac-adt-validate-scls over clauses whose top-level `t`/`else` read as `_`: rejects `nil` patterns,
%% unknown or foreign variants, wrong field counts, duplicate variant arms and arms after an unguarded wildcard, and
%% returns #(seen haswild) for the exhaustiveness check.
xae_smv_adt_validate(Scls, Tname, Tbl, Seen, Seenpats, Haswild) ->
    case (Scls =:= nil orelse Scls =:= []) of
        true -> al_vec([Seen, Haswild]);
        false -> case al_truthy(Haswild) of
            true -> xae_raise("Match error: unreachable arm after wildcard");
            false -> Sc = al_car(Scls),
            Pat = al_at(Sc, 0),
            Hasg = al_at(Sc, 1),
            case ((Pat =:= nil orelse Pat =:= []) orelse
                (is_atom(Pat) andalso (string:lowercase(al_str(Pat)) =:= "nil"))) of
                true -> xae_raise("Match error: invalid nil pattern in data match");
                false -> case ((is_list(Pat) andalso Pat =/= []) andalso is_atom(al_car(Pat))) of
                    true -> Hn = string:lowercase(al_str(al_car(Pat))),
                    Fargs = al_cdr(Pat),
                    case (not al_truthy(xae_proper_list_p(Fargs))) of
                        true -> xae_raise("Match error: invalid pattern list in data match");
                        false -> case (Hn =:= "or") of
                            true -> case (Fargs =:= nil orelse Fargs =:= []) of
                                true -> xae_raise("Match error: empty or-pattern in data match");
                                false ->
                                    Ores = xae_smv_or_check(Fargs, Tname, Tbl, Hasg, Seen, Seen, Seenpats, nil),
                                    xae_smv_adt_validate(
                                        al_cdr(Scls),
                                        Tname,
                                        Tbl,
                                        al_at(Ores, 0),
                                        al_at(Ores, 1),
                                        case ((not al_truthy(Hasg)) andalso al_truthy(al_at(Ores, 2))) of
                                            true -> true;
                                            false -> Haswild
                                        end
                                    )
                            end;
                            false -> V = xae_smv_var(Tbl, Hn),
                            case (V =:= nil orelse V =:= []) of
                                true -> xae_raise(("Match error: unknown variant " ++ Hn));
                                false -> case (not (al_at(V, 0) =:= Tname)) of
                                    true -> xae_raise(("Match error: variant " ++ Hn ++ " does not belong to data type " ++ Tname));
                                    false -> case (not al_truthy(xae_smv_chk_arity(Hn, V, xae_proper_list_len_loop(Fargs, 0)))) of
                                        true -> nil;
                                        false -> case maps:is_key(Hn, Seen) of
                                            true -> xae_raise(("Match error: duplicate pattern for variant " ++ Hn));
                                            false -> case ((not al_truthy(Hasg)) andalso al_truthy(xae_smv_member_p(Pat, Seenpats))) of
                                                true -> xae_raise(("Match error: duplicate pattern for variant " ++ Hn));
                                                false -> xae_smv_adt_validate(
                                                    al_cdr(Scls),
                                                    Tname,
                                                    Tbl,
                                                    case ((not al_truthy(Hasg)) andalso al_truthy(xae_smv_simple_fields_p(Fargs, Tbl))) of
                                                        true -> al_put(Seen, Hn, true);
                                                        false -> Seen
                                                    end,
                                                    case al_truthy(Hasg) of
                                                        true -> Seenpats;
                                                        false -> al_cons(Pat, Seenpats)
                                                    end,
                                                    Haswild
                                                )
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end;
                    false -> case is_atom(Pat) of
                        true -> Sn = string:lowercase(al_str(Pat)),
                        Wild = ((Sn =:= "_") orelse (Sn =:= "else") orelse (Sn =:= "t")),
                        V_1 = case al_truthy(Wild) of
                            true -> nil;
                            false -> xae_smv_var(Tbl, Sn)
                        end,
                        case (V_1 =:= nil orelse V_1 =:= []) of
                            true -> xae_smv_adt_validate(
                                al_cdr(Scls),
                                Tname,
                                Tbl,
                                Seen,
                                Seenpats,
                                case al_truthy(Hasg) of
                                    true -> Haswild;
                                    false -> true
                                end
                            );
                            false -> case (not (al_at(V_1, 0) =:= Tname)) of
                                true -> xae_raise(("Match error: variant " ++ Sn ++ " does not belong to data type " ++ Tname));
                                false -> case (not (al_at(V_1, 1) =:= 0)) of
                                    true -> xae_raise(("Match error: variant " ++ Sn ++ " expects " ++ al_str(al_at(V_1, 1)) ++ " fields, got 0"));
                                    false -> case maps:is_key(Sn, Seen) of
                                        true -> xae_raise(("Match error: duplicate pattern for variant " ++ Sn));
                                        false -> case ((not al_truthy(Hasg)) andalso al_truthy(xae_smv_member_p(Pat, Seenpats))) of
                                            true -> xae_raise(("Match error: duplicate pattern for variant " ++ Sn));
                                            false -> xae_smv_adt_validate(
                                                al_cdr(Scls),
                                                Tname,
                                                Tbl,
                                                case al_truthy(Hasg) of
                                                    true -> Seen;
                                                    false -> al_put(Seen, Sn, true)
                                                end,
                                                case al_truthy(Hasg) of
                                                    true -> Seenpats;
                                                    false -> al_cons(Pat, Seenpats)
                                                end,
                                                Haswild
                                            )
                                        end
                                    end
                                end
                            end
                        end;
                        false -> xae_raise("Match error: invalid pattern in data match")
                    end
                end
            end
        end
    end.

%% Mirrors xa-mac-adt-collect-sub-or for one variant: the field-pattern lists of the matching `or` alternatives.
% -spec xae_smv_sub_or(any(), string(), any()) -> any().
xae_smv_sub_or(Alts, Vn, Acc) ->
    case (is_list(Alts) andalso Alts =/= []) of
        true ->
            P = al_car(Alts),
            case ((is_list(P) andalso P =/= []) andalso
                is_atom(al_car(P)) andalso
                (string:lowercase(al_str(al_car(P))) =:= "or")) of
                true -> xae_smv_sub_or((al_cdr(P) ++ al_cdr(Alts)), Vn, Acc);
                false -> case ((is_list(P) andalso P =/= []) andalso
                    is_atom(al_car(P)) andalso
                    (string:lowercase(al_str(al_car(P))) =:= Vn)) of
                    true -> xae_smv_sub_or(al_cdr(Alts), Vn, al_cons(al_cdr(P), Acc));
                    false -> case (is_atom(P) andalso (string:lowercase(al_str(P)) =:= Vn)) of
                        true -> xae_smv_sub_or(al_cdr(Alts), Vn, al_cons(nil, Acc));
                        false -> xae_smv_sub_or(al_cdr(Alts), Vn, Acc)
                    end
                end
            end;
        false -> Acc
    end.

%% Mirrors xa-mac-adt-ung-vrows: the field-pattern rows of the unguarded arms naming variant `vn` (in any order).
% -spec xae_smv_ung_rows(any(), string(), any()) -> any().
xae_smv_ung_rows(Scls, Vn, Acc) ->
    case (Scls =:= nil orelse Scls =:= []) of
        true -> Acc;
        false ->
            Pat = al_at(al_car(Scls), 0),
            xae_smv_ung_rows(
                al_cdr(Scls),
                Vn,
                case al_truthy(al_at(al_car(Scls), 1)) of
                    true -> Acc;
                    false -> case ((is_list(Pat) andalso Pat =/= []) andalso is_atom(al_car(Pat))) of
                        true -> Hn = string:lowercase(al_str(al_car(Pat))),
                        case (Hn =:= "or") of
                            true -> xae_smv_sub_or(al_cdr(Pat), Vn, Acc);
                            false -> case (Hn =:= Vn) of
                                true -> al_cons(al_cdr(Pat), Acc);
                                false -> Acc
                            end
                        end;
                        false -> case (is_atom(Pat) andalso (string:lowercase(al_str(Pat)) =:= Vn)) of
                            true -> al_cons(nil, Acc);
                            false -> Acc
                        end
                    end
                end
            )
    end.

%% Mirrors xa-mac-mat-targ-for: the type argument bound to ADT type parameter `s` (0 when unknown), else `rt`.
% -spec xae_smv_targ_for(string(), any(), any(), any()) -> any().
xae_smv_targ_for(S, Rt, Tps, Targs) ->
    case (not (is_list(Tps) andalso Tps =/= [])) of
        true -> Rt;
        false -> case (S =:= al_car(Tps)) of
            true -> case (is_list(Targs) andalso Targs =/= []) of
                true -> al_car(Targs);
                false -> 0
            end;
            false -> xae_smv_targ_for(
                S,
                Rt,
                al_cdr(Tps),
                case (is_list(Targs) andalso Targs =/= []) of
                    true -> al_cdr(Targs);
                    false -> nil
                end
            )
        end
    end.

%% Mirrors xa-mac-mat-subst-eval: substitutes an ADT's type parameters in a raw field type (heads are kept).
xae_smv_subst(Rt, Tps, Targs) ->
    case (is_atom(Rt) andalso (not (Rt =:= nil orelse Rt =:= []))) of
        true -> xae_smv_targ_for(string:lowercase(al_str(Rt)), Rt, Tps, Targs);
        false -> case ((is_list(Rt) andalso Rt =/= []) andalso
            al_pairp(al_cdr(Rt)) andalso
            al_truthy(xae_proper_list_p(Rt))) of
            true -> al_cons(al_car(Rt), xae_smv_domains(al_cdr(Rt), Tps, Targs));
            false -> Rt
        end
    end.

%% Mirrors xa-mac-mat-field-domains for source declarations: raw field types instantiated with type arguments.
xae_smv_domains(Raws, Tps, Targs) ->
    case (is_list(Raws) andalso Raws =/= []) of
        true -> al_cons(xae_smv_subst(al_car(Raws), Tps, Targs), xae_smv_domains(al_cdr(Raws), Tps, Targs));
        false -> nil
    end.

%% Mirrors xa-mac-mat-resolve: (data-record . type-args) for a column type naming a declared ADT; a type parameter
%% (the definition's own, or a generic struct/data tparam no declared nullary type of the same name shadows), a builtin,
%% a struct, an alias-wrapped `(struct Name)` or an unknown (0) type is an open domain (nil).
xae_smv_resolve(Rt, Tbl, Fntps) ->
    case (Rt =:= nil orelse Rt =:= []) of
        true -> nil;
        false -> case is_atom(Rt) of
            true -> S = string:lowercase(al_str(Rt)),
            case ((maps:is_key(S, maps:get(" tp", Tbl, nil)) andalso
                    (not (maps:get(("n:" ++ S), Tbl, nil) =:= 0))) orelse
                maps:is_key(S, Fntps)) of
                true -> nil;
                false ->
                    D = maps:get(("d:" ++ S), Tbl, nil),
                    case (D =:= nil orelse D =:= []) of
                        true -> nil;
                        false -> [D]
                    end
            end;
            false -> case ((is_list(Rt) andalso Rt =/= []) andalso
                is_atom(al_car(Rt)) andalso
                (not al_null(al_car(Rt))) andalso
                al_truthy(xae_proper_list_p(Rt))) of
                true -> D_1 = maps:get(("d:" ++ string:lowercase(al_str(al_car(Rt)))), Tbl, nil),
                case (D_1 =:= nil orelse D_1 =:= []) of
                    true -> nil;
                    false -> al_cons(D_1, al_cdr(Rt))
                end;
                false -> nil
            end
        end
    end.

%% Mirrors xa-mac-mat-is-wild-p: `_` and binder symbols are wildcards; `nil`, `t`, literals and variants are not.
% -spec xae_smv_wild_p(any(), any()) -> boolean().
xae_smv_wild_p(P, Tbl) ->
    case is_atom(P) of
        true ->
            Sn = string:lowercase(al_str(P)),
            case (Sn =:= "_") of
                true -> true;
                false -> case ((Sn =:= "nil") orelse (Sn =:= "t")) of
                    true -> nil;
                    false -> al_null(xae_smv_var(Tbl, Sn))
                end
            end;
        false -> nil
    end.

%% Tests whether some matrix row holds only wildcards (xa-mac-mat-any-wild-row-p).
xae_smv_wild_row_p(Rows, Tbl) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> nil;
        false -> case al_truthy(xae_smv_all_wild_p(al_car(Rows), Tbl)) of
            true -> true;
            false -> xae_smv_wild_row_p(al_cdr(Rows), Tbl)
        end
    end.

%% Tests whether every cell of a matrix row is a wildcard (xa-mac-mat-row-wild-p).
xae_smv_all_wild_p(Row, Tbl) ->
    case (not (is_list(Row) andalso Row =/= [])) of
        true -> true;
        false -> case al_truthy(xae_smv_wild_p(al_car(Row), Tbl)) of
            true -> xae_smv_all_wild_p(al_cdr(Row), Tbl);
            false -> nil
        end
    end.

%% Builds `n` wildcard cells (xa-mac-mat-mk-wilds).
% -spec xae_smv_wilds(integer(), any()) -> any().
xae_smv_wilds(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xae_smv_wilds(al_wrap((N - 1)), al_cons('_', Acc))
    end.

%% Mirrors xa-mac-mat-replace-col: replaces column `c` of a row with the spliced list `sub`.
% -spec xae_smv_replace_col(any(), integer(), any(), any()) -> any().
xae_smv_replace_col(Row, C, Sub, Acc) ->
    case (not (is_list(Row) andalso Row =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (C =:= 0) of
            true -> xae_smv_replace_col(al_cdr(Row), al_wrap((C - 1)), Sub, xae_rev_onto(Sub, Acc));
            false -> xae_smv_replace_col(al_cdr(Row), al_wrap((C - 1)), Sub, al_cons(al_car(Row), Acc))
        end
    end.

%% Mirrors xa-mac-mat-flat-ors: nested `or` cells flattened into one alternative list.
xae_smv_flat_ors(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Stk)) andalso
            is_atom(al_car(al_car(Stk))) andalso
            (string:lowercase(al_str(al_car(al_car(Stk)))) =:= "or")) of
            true -> xae_smv_flat_ors((al_cdr(al_car(Stk)) ++ al_cdr(Stk)), Acc);
            false -> xae_smv_flat_ors(al_cdr(Stk), al_cons(al_car(Stk), Acc))
        end
    end.

%% Mirrors xa-mac-mat-expand-col-rows: one row per `or` alternative in column `c`.
% -spec xae_smv_expand_rows(any(), integer(), any()) -> any().
xae_smv_expand_rows(Rows, C, Acc) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Pc = al_nth(C, al_car(Rows)),
            case ((is_list(Pc) andalso Pc =/= []) andalso
                is_atom(al_car(Pc)) andalso
                (string:lowercase(al_str(al_car(Pc))) =:= "or")) of
                true ->
                    xae_smv_expand_rows(
                        al_cdr(Rows),
                        C,
                        xae_smv_expand_alts(al_car(Rows), C, xae_smv_flat_ors(al_cdr(Pc), nil), Acc)
                    );
                false -> xae_smv_expand_rows(al_cdr(Rows), C, al_cons(al_car(Rows), Acc))
            end
    end.

%% Pushes one copy of `row` per alternative placed in column `c` (xa-mac-mat-expand-col-alts).
% -spec xae_smv_expand_alts(any(), integer(), any(), any()) -> any().
xae_smv_expand_alts(Row, C, Alts, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> Acc;
        false ->
            xae_smv_expand_alts(
                Row,
                C,
                al_cdr(Alts),
                al_cons(xae_smv_replace_col(Row, C, [al_car(Alts)], nil), Acc)
            )
    end.

%% Mirrors xa-mac-mat-find-col: the leftmost column holding a non-wildcard cell, or -1.
% -spec xae_smv_find_col(any(), integer(), integer(), any()) -> any().
xae_smv_find_col(Rows, C, Ncols, Tbl) ->
    case (C >= Ncols) of
        true -> -1;
        false -> case al_truthy(xae_smv_col_nonwild_p(Rows, C, Tbl)) of
            true -> C;
            false -> xae_smv_find_col(Rows, al_wrap((C + 1)), Ncols, Tbl)
        end
    end.

%% Tests whether column `c` holds a non-wildcard cell in some row (xa-mac-mat-col-has-nonwild-p).
% -spec xae_smv_col_nonwild_p(any(), integer(), any()) -> any().
xae_smv_col_nonwild_p(Rows, C, Tbl) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> nil;
        false -> case al_truthy(xae_smv_wild_p(al_nth(C, al_car(Rows)), Tbl)) of
            true -> xae_smv_col_nonwild_p(al_cdr(Rows), C, Tbl);
            false -> true
        end
    end.

%% Mirrors xa-mac-mat-spec-rows: specializes column `c` on variant `vname` of arity `varity`; a nil `vname` keeps
%% only the wildcard rows (the default matrix of an open domain).
% -spec xae_smv_spec_rows(any(), integer(), any(), integer(), any(), any()) -> any().
xae_smv_spec_rows(Rows, C, Vname, Varity, Tbl, Acc) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Row = al_car(Rows),
            Pc = al_nth(C, Row),
            case al_truthy(xae_smv_wild_p(Pc, Tbl)) of
                true -> xae_smv_spec_rows(
                    al_cdr(Rows),
                    C,
                    Vname,
                    Varity,
                    Tbl,
                    al_cons(xae_smv_replace_col(Row, C, xae_smv_wilds(Varity, nil), nil), Acc)
                );
                false -> case (al_truthy(Vname) andalso
                    (is_list(Pc) andalso Pc =/= []) andalso
                    is_atom(al_car(Pc)) andalso
                    (string:lowercase(al_str(al_car(Pc))) =:= Vname) andalso
                    (xae_proper_list_len_loop(al_cdr(Pc), 0) =:= Varity)) of
                    true -> xae_smv_spec_rows(
                        al_cdr(Rows),
                        C,
                        Vname,
                        Varity,
                        Tbl,
                        al_cons(xae_smv_replace_col(Row, C, al_cdr(Pc), nil), Acc)
                    );
                    false -> case (al_truthy(Vname) andalso
                        is_atom(Pc) andalso
                        (string:lowercase(al_str(Pc)) =:= Vname) andalso
                        (Varity =:= 0)) of
                        true -> xae_smv_spec_rows(
                            al_cdr(Rows),
                            C,
                            Vname,
                            Varity,
                            Tbl,
                            al_cons(xae_smv_replace_col(Row, C, nil, nil), Acc)
                        );
                        false -> xae_smv_spec_rows(al_cdr(Rows), C, Vname, Varity, Tbl, Acc)
                    end
                end
            end
    end.

%% Mirrors xa-mac-mat-push-vmeta: one specialized sub-problem per constructor of the resolved column ADT.
% -spec xae_smv_push_vars(any(), any(), any(), any(), any(), integer(), any(), any()) -> any().
xae_smv_push_vars(Vs, Drec, Targs, Rows, Types, C, Tbl, Work) ->
    case (is_list(Vs) andalso Vs =/= []) of
        true ->
            Fields = xae_smv_domains(al_at(al_car(Vs), 2), al_at(Drec, 2), Targs),
            Srows = xae_smv_spec_rows(Rows, C, al_at(al_car(Vs), 0), xae_proper_list_len_loop(Fields, 0), Tbl, nil),
            xae_smv_push_vars(
                al_cdr(Vs),
                Drec,
                Targs,
                Rows,
                Types,
                C,
                Tbl,
                al_cons(al_cons(Srows, xae_smv_replace_col(Types, C, Fields, nil)), Work)
            );
        false -> Work
    end.

%% Mirrors xa-mac-mat-exhaust-loop: proves coverage of declared field domains over a pattern-matrix worklist.
xae_smv_exhaust(Work, Tbl, Fntps) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> true;
        false ->
            Rows = al_car(al_car(Work)),
            Types = al_cdr(al_car(Work)),
            Rem = al_cdr(Work),
            case (Rows =:= nil orelse Rows =:= []) of
                true -> nil;
                false -> case al_truthy(xae_smv_wild_row_p(Rows, Tbl)) of
                    true -> xae_smv_exhaust(Rem, Tbl, Fntps);
                    false -> C = xae_smv_find_col(Rows, 0, xae_proper_list_len_loop(Types, 0), Tbl),
                    Erows = xae_smv_expand_rows(Rows, C, nil),
                    Dr = xae_smv_resolve(al_nth(C, Types), Tbl, Fntps),
                    case al_truthy(Dr) of
                        true ->
                            xae_smv_exhaust(
                                xae_smv_push_vars(al_at(al_car(Dr), 1), al_car(Dr), al_cdr(Dr), Erows, Types, C, Tbl, Rem),
                                Tbl,
                                Fntps
                            );
                        false ->
                            xae_smv_exhaust(
                                al_cons(al_cons(xae_smv_spec_rows(Erows, C, nil, 0, Tbl, nil), xae_smv_replace_col(Types, C, nil, nil)), Rem),
                                Tbl,
                                Fntps
                            )
                    end
                end
            end
    end.

%% Mirrors xa-mac-adt-check-exhaust: every variant of the matched ADT is covered by a simple unguarded arm or by a
%% matrix proof over its field domains instantiated with the scrutinee's type arguments.
% -spec xae_smv_check_exhaust(any(), any(), string(), any(), any(), any(), any(), any()) -> any().
xae_smv_check_exhaust(Vs, Seen, Tname, Scls, Targs, Drec, Tbl, Fntps) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> true;
        false -> case maps:is_key(al_at(al_car(Vs), 0), Seen) of
            true -> xae_smv_check_exhaust(al_cdr(Vs), Seen, Tname, Scls, Targs, Drec, Tbl, Fntps);
            false -> Vn = al_at(al_car(Vs), 0),
            Rows = xae_smv_ung_rows(Scls, Vn, nil),
            case ((not (Rows =:= nil orelse Rows =:= [])) andalso
                al_truthy(xae_smv_exhaust(
                    [al_cons(Rows, xae_smv_domains(al_at(al_car(Vs), 2), al_at(Drec, 2), Targs))],
                    Tbl,
                    Fntps
                ))) of
                true -> xae_smv_check_exhaust(al_cdr(Vs), Seen, Tname, Scls, Targs, Drec, Tbl, Fntps);
                false -> xae_raise(("Non-exhaustive match on " ++ Tname ++ ": missing variant " ++ Vn))
            end
        end
    end.

%% Mirrors the error behavior of xa-mac-pt-eval: walks a pattern as the compiler lowers it, rejecting a non-symbol
%% head, a `cons` without exactly 2 parts, an unknown head and wrong struct or variant field counts.
xae_smv_pt_chk(Pat, AllowAdt, Tbl) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_list(Pat)) of
        true -> true;
        false -> case is_atom(Pat) of
            true -> Nm = string:lowercase(al_str(Pat)),
            V = case ((not al_truthy(AllowAdt)) orelse (Nm =:= "nil") orelse (Nm =:= "t")) of
                true -> nil;
                false -> xae_smv_var(Tbl, Nm)
            end,
            case ((V =:= nil orelse V =:= []) orelse (al_at(V, 1) =:= 0)) of
                true -> true;
                false -> xae_raise(("Match error: variant " ++ Nm ++ " expects " ++ al_str(al_at(V, 1)) ++ " fields, got 0"))
            end;
            false -> case (not (is_list(Pat) andalso Pat =/= [])) of
                true -> true;
                false -> case (not is_atom(al_car(Pat))) of
                    true -> xae_raise("match: invalid pattern");
                    false -> Hn = string:lowercase(al_str(al_car(Pat))),
                    Args = al_cdr(Pat),
                    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> true;
                        false -> case (Hn =:= "record") of
                            true -> xae_t18_smv_pt_chk_rec(Pat, AllowAdt, Tbl, nil);
                            false -> case (Hn =:= ":") of
                                true -> xae_t18_smv_pt_chk_ty(Pat, AllowAdt, Tbl, nil);
                                false -> case ((Hn =:= "list") orelse (Hn =:= "vec")) of
                                    true -> xae_smv_pt_chk_list(Args, AllowAdt, Tbl);
                                    false -> case (Hn =:= "or") of
                                        true -> xae_t18_smv_pt_chk_or_list(Args, AllowAdt, Tbl, true);
                                        false -> case (Hn =:= "cons") of
                                            true -> case (xae_proper_list_len_loop(Args, 0) =:= 2) of
                                                true -> xae_smv_pt_chk_list(Args, AllowAdt, Tbl);
                                                false -> xae_raise("match: cons pattern expects 2 args")
                                            end;
                                            false -> case (not al_null(maps:get(("s:" ++ Hn), Tbl, nil))) of
                                                true -> case (xae_proper_list_len_loop(Args, 0) =:= maps:get(("s:" ++ Hn), Tbl, nil)) of
                                                    true -> xae_smv_pt_chk_list(Args, AllowAdt, Tbl);
                                                    false -> xae_raise(("match: wrong arity for struct " ++ Hn))
                                                end;
                                                false -> V_1 = xae_smv_var(Tbl, Hn),
                                                case (V_1 =:= nil orelse V_1 =:= []) of
                                                    true -> xae_raise(("match: unknown pattern head: " ++ Hn));
                                                    false ->
                                                        xae_smv_chk_arity(Hn, V_1, xae_proper_list_len_loop(Args, 0)),
                                                        xae_smv_pt_chk_list(Args, AllowAdt, Tbl)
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

%% Applies xae-smv-pt-chk to each subpattern in order.
xae_smv_pt_chk_list(Xs, AllowAdt, Tbl) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true ->
            xae_smv_pt_chk(al_car(Xs), AllowAdt, Tbl),
            xae_smv_pt_chk_list(al_cdr(Xs), AllowAdt, Tbl);
        false -> true
    end.

%% Mirrors xa-mac-pat-has-or-vars-p: does some `or` subpattern bind variables (its arm then lowers per disjunct)?
xae_smv_has_or_vars(Stk, AllowAdt, Tbl) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case ((not al_pairp(al_car(Stk))) orelse (not is_atom(al_car(al_car(Stk))))) of
            true -> xae_smv_has_or_vars(al_cdr(Stk), AllowAdt, Tbl);
            false -> P = al_car(Stk),
            Hn = string:lowercase(al_str(al_car(P))),
            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                true -> xae_smv_has_or_vars(al_cdr(Stk), AllowAdt, Tbl);
                false -> case (Hn =:= ":") of
                    true -> xae_smv_has_or_vars(
                        case al_pairp(al_cdr(P)) of
                            true -> al_cons(al_car(al_cdr(P)), al_cdr(Stk));
                            false -> al_cdr(Stk)
                        end,
                        AllowAdt,
                        Tbl
                    );
                    false -> case (Hn =:= "record") of
                        true -> It = xae_t18_rec_extract_items(al_cdr(P), nil, nil),
                        xae_smv_has_or_vars(xae_rev_onto(al_cdr(It), al_cdr(Stk)), AllowAdt, Tbl);
                        false -> case (Hn =:= "or") of
                            true -> case (al_len(xae_smv_flat_vars([P], AllowAdt, Tbl, #{})) > 0) of
                                true -> true;
                                false -> xae_smv_has_or_vars(al_cdr(Stk), AllowAdt, Tbl)
                            end;
                            false -> xae_smv_has_or_vars(xae_rev_onto(al_cdr(P), al_cdr(Stk)), AllowAdt, Tbl)
                        end
                    end
                end
            end
        end
    end.

%% Mirrors xa-mac-pat-find-or: the one-step expansion of the leftmost `or` subpattern (nil when there is none).
xae_smv_find_or(Cur, Ctx) ->
    case (is_list(Cur) andalso Cur =/= []) of
        true ->
            Hd = al_car(Cur),
            case (is_atom(Hd) andalso
                ((string:lowercase(al_str(Hd)) =:= "quote") orelse (al_str(Hd) =:= "__xa_vec_lit"))) of
                true -> xae_smv_find_or_cont(Cur, Ctx);
                false -> case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= ":")) of
                    true -> xae_t18_smv_find_or_ty(Cur, Ctx);
                    false -> case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "record")) of
                        true -> xae_t18_smv_find_or_rec(Cur, Ctx);
                        false -> case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "or")) of
                            true -> xae_smv_plug_alts(al_cdr(Cur), Ctx, nil);
                            false -> xae_smv_find_or(al_car(Cur), al_cons(al_cons(nil, al_cdr(Cur)), Ctx))
                        end
                    end
                end
            end;
        false -> xae_smv_find_or_cont(Cur, Ctx)
    end.

%% Continuation of xae-smv-find-or across sibling elements and enclosing zipper frames (xa-mac-pat-find-or-cont).
xae_smv_find_or_cont(Val, Ctx) ->
    case (Ctx =:= nil orelse Ctx =:= []) of
        true -> nil;
        false ->
            Ndone = al_cons(Val, al_car(al_car(Ctx))),
            Todo = al_cdr(al_car(Ctx)),
            case (is_list(Todo) andalso Todo =/= []) of
                true -> xae_smv_find_or(al_car(Todo), al_cons(al_cons(Ndone, al_cdr(Todo)), al_cdr(Ctx)));
                false -> xae_smv_find_or_cont(lists:reverse(Ndone), al_cdr(Ctx))
            end
    end.

%% Plugs each `or` alternative back into its zipper context (xa-mac-pat-plug-or-alts).
xae_smv_plug_alts(Alts, Ctx, Acc) ->
    case (is_list(Alts) andalso Alts =/= []) of
        true -> xae_smv_plug_alts(al_cdr(Alts), Ctx, al_cons(xae_smv_plug(al_car(Alts), Ctx), Acc));
        false -> lists:reverse(Acc)
    end.

%% Rebuilds a pattern around a replacement subpattern through its zipper frames (xa-mac-pat-plug-ctx).
xae_smv_plug(Val, Ctx) ->
    case (Ctx =:= nil orelse Ctx =:= []) of
        true -> Val;
        false -> xae_smv_plug(xae_rev_onto(al_car(al_car(Ctx)), al_cons(Val, al_cdr(al_car(Ctx)))), al_cdr(Ctx))
    end.

%% Mirrors xa-mac-pat-dist-ors: distributes nested `or` patterns into disjuncts, rejecting more than 128 branches.
% -spec xae_smv_dist_ors(any(), any(), integer()) -> any().
xae_smv_dist_ors(Todo, Done, Cnt) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true -> lists:reverse(Done);
        false ->
            Ex = xae_smv_find_or(al_car(Todo), nil),
            case (Ex =:= nil orelse Ex =:= []) of
                true -> xae_smv_dist_ors(al_cdr(Todo), al_cons(al_car(Todo), Done), Cnt);
                false ->
                    Nc = al_wrap((Cnt + xae_proper_list_len_loop(Ex, 0))),
                    case (Nc > 128) of
                        true -> xae_raise("Match error: or-pattern expansion exceeds 128 branches");
                        false -> xae_smv_dist_ors((Ex ++ al_cdr(Todo)), Done, Nc)
                    end
            end
    end.

%% Mirrors one arm's lowering (xa-mac-match-clause-one): an arm whose `or` subpatterns bind variables is distributed
%% into disjuncts lowered last-first, any other pattern is lowered as is.
xae_smv_arm_chk(Pat, AllowAdt, Tbl) ->
    xae_t18_chk_no_dflt_in_or(Pat, nil),
    case al_truthy(xae_smv_has_or_vars([Pat], AllowAdt, Tbl)) of
        true -> xae_smv_pt_chk_list(lists:reverse(xae_smv_dist_ors([Pat], nil, 0)), AllowAdt, Tbl);
        false -> xae_smv_pt_chk(Pat, AllowAdt, Tbl)
    end.

%% Lowers the split arms in the compiler's order (xa-mac-match-scls-loop folds them from the last one).
xae_smv_arms_chk(Rscls, AllowAdt, Tbl) ->
    case (Rscls =:= nil orelse Rscls =:= []) of
        true -> true;
        false ->
            xae_smv_arm_chk(al_at(al_car(Rscls), 0), AllowAdt, Tbl),
            xae_smv_arms_chk(al_cdr(Rscls), AllowAdt, Tbl)
    end.

%% Rewrites top-level `t`/`else` arm patterns of an ADT match to `_` (xa-mac-adt-norm-scls).
xae_smv_norm_adt(Scls, Acc) ->
    case (Scls =:= nil orelse Scls =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Sc = al_car(Scls),
            Pat = al_at(Sc, 0),
            Low = case is_atom(Pat) of
                true -> string:lowercase(al_str(Pat));
                false -> ""
            end,
            xae_smv_norm_adt(
                al_cdr(Scls),
                al_cons(al_vec([
                    case ((Low =:= "t") orelse (Low =:= "else")) of
                        true -> '_';
                        false -> Pat
                    end,
                    al_at(Sc, 1),
                    al_at(Sc, 2),
                    al_at(Sc, 3)
                ]), Acc)
            )
    end.

%% Mirrors xa-mac-scrut-targs: the declared type arguments of a scrutinee naming a typed, never-rebound parameter
%% whose (alias-pass) type is the matched ADT, else nil (type-parameter fields then stay open domains).
% -spec xae_smv_scrut_targs(any(), string(), any()) -> any().
xae_smv_scrut_targs(Scrut, Tname, Mtp) ->
    case (is_atom(Scrut) andalso
        (not (Scrut =:= nil orelse Scrut =:= [])) andalso
        (not (Mtp =:= nil orelse Mtp =:= []))) of
        true ->
            Rt = maps:get(string:lowercase(al_str(Scrut)), Mtp, nil),
            case ((is_list(Rt) andalso Rt =/= []) andalso
                is_atom(al_car(Rt)) andalso
                (not al_null(al_car(Rt))) andalso
                (string:lowercase(al_str(al_car(Rt))) =:= Tname)) of
                true -> al_cdr(Rt);
                false -> nil
            end;
        false -> nil
    end.

%% Checks the subpatterns of a validated ADT match arm (variant heads are already validated against the ADT, not structs).
xae_smv_adt_pat_chk(Pat, Tbl) ->
    case (not (is_list(Pat) andalso Pat =/= [])) of
        true -> true;
        false -> case (not is_atom(al_car(Pat))) of
            true -> xae_raise("match: invalid pattern");
            false -> case (string:lowercase(al_str(al_car(Pat))) =:= "or") of
                true -> xae_smv_adt_pat_chk_list(al_cdr(Pat), Tbl);
                false -> xae_smv_pt_chk_list(al_cdr(Pat), true, Tbl)
            end
        end
    end.

%% Applies xae-smv-adt-pat-chk to every disjunct of a top-level ADT `or` pattern.
xae_smv_adt_pat_chk_list(Pats, Tbl) ->
    case (is_list(Pats) andalso Pats =/= []) of
        true ->
            xae_smv_adt_pat_chk(al_car(Pats), Tbl),
            xae_smv_adt_pat_chk_list(al_cdr(Pats), Tbl);
        false -> true
    end.

%% Lowers a single ADT match arm: distributes variable-binding `or` subpatterns then checks each variant's field subpatterns.
xae_smv_adt_arm_chk(Pat, Tbl) ->
    case al_truthy(xae_smv_has_or_vars([Pat], true, Tbl)) of
        true -> xae_smv_adt_pat_chk_list(lists:reverse(xae_smv_dist_ors([Pat], nil, 0)), Tbl);
        false -> xae_smv_adt_pat_chk(Pat, Tbl)
    end.

%% Lowers the validated arms of an ADT match in the compiler's last-first order without letting same-name structs shadow variants.
xae_smv_adt_arms_chk(Rscls, Tbl) ->
    case (Rscls =:= nil orelse Rscls =:= []) of
        true -> true;
        false ->
            xae_smv_adt_arm_chk(al_at(al_car(Rscls), 0), Tbl),
            xae_smv_adt_arms_chk(al_cdr(Rscls), Tbl)
    end.

%% Mirrors the checks of xa-mac-expand-match for one `match` (ctx #(table fn-tparams scoped-typed-params)): clause
%% shapes, binder rules, ADT arm validation and exhaustiveness (when no unguarded wildcard arm), then pattern lowering.
xae_smv_match(Scrut, Cls, Ctx) ->
    Tbl = al_put(al_at(Ctx, 0), " fntps", al_at(Ctx, 1)),
    Scls0 = xae_smv_split_all(Cls, nil),
    IsTyped = xae_t18_smv_typed_match_p(Scls0, Tbl),
    Drec = case al_truthy(IsTyped) of
        true -> nil;
        false -> xae_smv_detect(Cls, Tbl)
    end,
    AllowAdt = case (not (Drec =:= nil orelse Drec =:= [])) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xae_smv_any_adt(Cls, Tbl)
    end,
    _D = xae_smv_check_dups(Scls0, AllowAdt, Tbl),
    case (Drec =:= nil orelse Drec =:= []) of
        true -> xae_smv_arms_chk(lists:reverse(Scls0), AllowAdt, Tbl);
        false ->
            Tname = al_at(Drec, 0),
            Scls = xae_smv_norm_adt(Scls0, nil),
            Vr = xae_smv_adt_validate(Scls, Tname, Tbl, #{}, nil, nil),
            _E = case al_truthy(al_at(Vr, 1)) of
                true -> true;
                false ->
                    xae_smv_check_exhaust(
                        al_at(Drec, 1),
                        al_at(Vr, 0),
                        Tname,
                        Scls,
                        xae_smv_scrut_targs(Scrut, Tname, al_at(Ctx, 2)),
                        Drec,
                        Tbl,
                        al_at(Ctx, 1)
                    )
            end,
            xae_smv_adt_arms_chk(lists:reverse(Scls), Tbl)
    end.

%% Mirrors xa-mac-parse-recv-raw: #(clauses has-after after-spec) of a recv-match (clauses #(pat hasg guard body),
%% after-spec (timeout-expr . body)), raising its syntax errors.
xae_smv_parse_recv(Cls, SeenAfter, Pcls, After) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> case ((Pcls =:= nil orelse Pcls =:= []) andalso (not al_truthy(SeenAfter))) of
            true -> xae_raise("recv-match: expected at least one clause");
            false -> al_vec([lists:reverse(Pcls), SeenAfter, After])
        end;
        false -> case (not (is_list(Cls) andalso Cls =/= [])) of
            true -> xae_raise("Malformed recv-match: improper argument list");
            false -> case ((not al_pairp(al_car(Cls))) orelse (not al_truthy(xae_proper_list_p(al_car(Cls))))) of
                true -> xae_raise("recv-match: invalid clause");
                false -> case al_truthy(SeenAfter) of
                    true -> xae_raise("recv-match: :after clause must be last");
                    false -> Cl = al_car(Cls),
                    C0 = al_car(Cl),
                    Crest = al_cdr(Cl),
                    case (is_atom(C0) andalso (string:lowercase(al_str(C0)) =:= ":after")) of
                        true -> xae_raise("recv-match: :after clause must be ((:after timeout-ms) body...)");
                        false -> case ((is_list(C0) andalso C0 =/= []) andalso
                            is_atom(al_car(C0)) andalso
                            (string:lowercase(al_str(al_car(C0))) =:= ":after")) of
                            true -> case ((not al_pairp(al_cdr(C0))) orelse (not al_null(al_cdr(al_cdr(C0))))) of
                                true -> xae_raise("recv-match: :after expects 1 timeout expression");
                                false -> xae_smv_parse_recv(al_cdr(Cls), true, Pcls, al_cons(al_car(al_cdr(C0)), Crest))
                            end;
                            false -> case ((is_list(Crest) andalso Crest =/= []) andalso
                                is_atom(al_car(Crest)) andalso
                                (string:lowercase(al_str(al_car(Crest))) =:= ":when")) of
                                true -> case al_pairp(al_cdr(Crest)) of
                                    true ->
                                        xae_smv_parse_recv(
                                            al_cdr(Cls),
                                            nil,
                                            al_cons(al_vec([xae_norm_top_pat(C0, nil), true, al_car(al_cdr(Crest)), al_cdr(al_cdr(Crest))]), Pcls),
                                            After
                                        );
                                    false -> xae_raise("recv-match: :when expects guard expression")
                                end;
                                false -> xae_smv_parse_recv(
                                    al_cdr(Cls),
                                    nil,
                                    al_cons(al_vec([xae_norm_top_pat(C0, nil), nil, true, Crest]), Pcls),
                                    After
                                )
                            end
                        end
                    end
                end
            end
        end
    end.

%% Mirrors xa-mac-adt-detect-recv: the ADT named by the first recv-match clause whose top-level pattern is a variant.
xae_smv_detect_recv(Pcls, Tbl) ->
    case (Pcls =:= nil orelse Pcls =:= []) of
        true -> nil;
        false ->
            Hit = xae_smv_detect_pat([al_at(al_car(Pcls), 0)], Tbl),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xae_smv_detect_recv(al_cdr(Pcls), Tbl);
                false -> Hit
            end
    end.

%% Mirrors xa-mac-has-any-adt-recv: checks whether any parsed recv-match clause mentions an ADT variant at any depth.
xae_smv_any_adt_recv(Pcls, Tbl) ->
    case (Pcls =:= nil orelse Pcls =:= []) of
        true -> nil;
        false -> case al_truthy(xae_smv_any_adt_pat([al_at(al_car(Pcls), 0)], Tbl)) of
            true -> true;
            false -> xae_smv_any_adt_recv(al_cdr(Pcls), Tbl)
        end
    end.

%% Mirrors the per-clause checks of xa-mac-expand-recv-match from the last clause: binder rules, then pattern lowering
%% (unmatched messages stay queued, so there is no exhaustiveness check).
xae_smv_recv_loop(Rcls, AllowAdt, Tbl) ->
    case (Rcls =:= nil orelse Rcls =:= []) of
        true -> true;
        false ->
            Pat = al_at(al_car(Rcls), 0),
            _D = xae_smv_dup_loop([Pat], #{}, nil, AllowAdt, Tbl, 1, 0, 0),
            _O = xae_smv_check_or_vars(Pat, AllowAdt, Tbl),
            _P = xae_smv_arm_chk(Pat, AllowAdt, Tbl),
            xae_smv_recv_loop(al_cdr(Rcls), AllowAdt, Tbl)
    end.

%% Mirrors the shape check of xa-mac-rw-bnd-type-in: a typed let binder `(name T)` needs a symbol name and one type.
xae_smv_chk_bnd(B) ->
    case ((is_list(B) andalso B =/= []) andalso al_pairp(al_car(B))) of
        true ->
            Lhs = al_car(B),
            case ((not is_atom(al_car(Lhs))) orelse
                (not al_pairp(al_cdr(Lhs))) orelse
                (not al_null(al_cdr(al_cdr(Lhs))))) of
                true -> xae_raise("Invalid typed binding in let/let*");
                false -> true
            end;
        false -> true
    end.

%% Walks one expression in the compiler macro pass's order: every match/recv-match is validated after its scrutinee,
%% guards and bodies, typed let binders before their initializers; quoted data and quasiquote templates are skipped.
xae_smv_walk(E, Ctx) ->
    case (not (is_list(E) andalso E =/= [])) of
        true -> true;
        false ->
            Args = al_cdr(E),
            case (not is_atom(al_car(E))) of
                true -> xae_smv_walk_list(E, Ctx);
                false ->
                    Hn = string:lowercase(al_str(al_car(E))),
                    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> true;
                        false -> case (Hn =:= "pack-dyn") of
                            true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                true -> xae_smv_walk(al_car(al_cdr(Args)), Ctx);
                                false -> true
                            end;
                            false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                                true -> case (is_list(Args) andalso Args =/= []) of
                                    true ->
                                        xae_smv_walk_bnds(al_car(Args), Ctx),
                                        xae_smv_walk_list(al_cdr(Args), Ctx);
                                    false -> true
                                end;
                                false -> case (Hn =:= "par-let") of
                                    true -> case (is_list(Args) andalso Args =/= []) of
                                        true ->
                                            xae_smv_chk_bnds(al_car(Args)),
                                            xae_smv_walk_bnd_inits(al_car(Args), Ctx),
                                            xae_smv_walk_list(al_cdr(Args), Ctx);
                                        false -> true
                                    end;
                                    false -> case (Hn =:= "quasiquote") of
                                        true -> case (is_list(Args) andalso Args =/= []) of
                                            true -> xae_smv_walk_qq(al_car(Args), 0, Ctx);
                                            false -> true
                                        end;
                                        false -> case (Hn =:= "cond") of
                                            true -> xae_smv_walk_cond(Args, Ctx);
                                            false -> case (Hn =:= "lambda") of
                                                true -> xae_smv_walk_list(xae_smv_lambda_body(Args), Ctx);
                                                false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind") orelse (Hn =:= "__xa_setq")) of
                                                    true -> case (is_list(Args) andalso Args =/= []) of
                                                        true -> xae_smv_walk_list(al_cdr(Args), Ctx);
                                                        false -> true
                                                    end;
                                                    false -> case (Hn =:= "case") of
                                                        true -> case (is_list(Args) andalso Args =/= []) of
                                                            true ->
                                                                xae_smv_walk(al_car(Args), Ctx),
                                                                xae_smv_walk_bodies(al_cdr(Args), Ctx);
                                                            false -> true
                                                        end;
                                                        false -> case (Hn =:= "match") of
                                                            true -> case (is_list(Args) andalso Args =/= []) of
                                                                true ->
                                                                    xae_smv_walk(al_car(Args), Ctx),
                                                                    xae_t18_walk_cls_dflts(al_cdr(Args), fun(X) -> xae_smv_walk(X, Ctx) end),
                                                                    xae_smv_walk_bodies(al_cdr(Args), Ctx),
                                                                    xae_smv_match(al_car(Args), al_cdr(Args), Ctx);
                                                                false -> true
                                                            end;
                                                            false -> case (Hn =:= "recv-match") of
                                                                true -> Pr = xae_smv_parse_recv(Args, nil, nil, nil),
                                                                Rtbl = al_put(al_at(Ctx, 0), " fntps", al_at(Ctx, 1)),
                                                                xae_t18_walk_cls_dflts(Args, fun(X_1) -> xae_smv_walk(X_1, Ctx) end),
                                                                xae_smv_walk_recv_bodies(al_at(Pr, 0), Ctx),
                                                                xae_smv_walk_list(al_at(Pr, 2), Ctx),
                                                                xae_smv_recv_loop(
                                                                    lists:reverse(al_at(Pr, 0)),
                                                                    case (not al_null(xae_smv_detect_recv(al_at(Pr, 0), Rtbl))) of
                                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                        _ ->
                                                                            xae_smv_any_adt_recv(al_at(Pr, 0), Rtbl)
                                                                    end,
                                                                    Rtbl
                                                                );
                                                                false -> case ((Hn =:= "if-some") orelse (Hn =:= "when-some")) of
                                                                    true -> xae_t18_smv_walk_some(Hn, Args, Ctx);
                                                                    false -> case ((Hn =:= "if-match") orelse (Hn =:= "when-match")) of
                                                                        true -> xae_t18_smv_walk_ifmatch(Hn, Args, Ctx);
                                                                        false -> xae_smv_walk_list(Args, Ctx)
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

%% Walks every element of a list as an expression.
xae_smv_walk_list(Xs, Ctx) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true ->
            xae_smv_walk(al_car(Xs), Ctx),
            xae_smv_walk_list(al_cdr(Xs), Ctx);
        false -> true
    end.

%% Walks `cond` clauses, each clause's test and body being expressions (xa-mac-rw-cond).
xae_smv_walk_cond(Cls, Ctx) ->
    case (is_list(Cls) andalso Cls =/= []) of
        true ->
            case al_pairp(al_car(Cls)) of
                true -> xae_smv_walk_list(al_car(Cls), Ctx);
                false -> xae_smv_walk(al_car(Cls), Ctx)
            end,
            xae_smv_walk_cond(al_cdr(Cls), Ctx);
        false -> true
    end.

%% Walks the bodies of case/match clauses (guards included), leaving keys and patterns alone (xa-mac-rw-clauses).
xae_smv_walk_bodies(Cls, Ctx) ->
    case (is_list(Cls) andalso Cls =/= []) of
        true ->
            case al_pairp(al_car(Cls)) of
                true -> xae_smv_walk_list(al_cdr(al_car(Cls)), Ctx);
                false -> true
            end,
            xae_smv_walk_bodies(al_cdr(Cls), Ctx);
        false -> true
    end.

%% Walks the guards and bodies of parsed recv-match clauses.
xae_smv_walk_recv_bodies(Pcls, Ctx) ->
    case (Pcls =:= nil orelse Pcls =:= []) of
        true -> true;
        false ->
            xae_smv_walk(al_at(al_car(Pcls), 2), Ctx),
            xae_smv_walk_list(al_at(al_car(Pcls), 3), Ctx),
            xae_smv_walk_recv_bodies(al_cdr(Pcls), Ctx)
    end.

%% Mirrors xa-mac-rw-let: checks each typed binder, then walks its initializer, binding by binding.
xae_smv_walk_bnds(Bnds, Ctx) ->
    case (is_list(Bnds) andalso Bnds =/= []) of
        true ->
            xae_smv_chk_bnd(al_car(Bnds)),
            case (al_pairp(al_car(Bnds)) andalso al_pairp(al_cdr(al_car(Bnds)))) of
                true -> xae_smv_walk(al_car(al_cdr(al_car(Bnds))), Ctx);
                false -> true
            end,
            xae_smv_walk_bnds(al_cdr(Bnds), Ctx);
        false -> true
    end.

%% Checks every typed binder of a binding list (par-let validates all of them before its initializers).
xae_smv_chk_bnds(Bnds) ->
    case (is_list(Bnds) andalso Bnds =/= []) of
        true ->
            xae_smv_chk_bnd(al_car(Bnds)),
            xae_smv_chk_bnds(al_cdr(Bnds));
        false -> true
    end.

%% Walks the initializers of a binding list.
xae_smv_walk_bnd_inits(Bnds, Ctx) ->
    case (is_list(Bnds) andalso Bnds =/= []) of
        true ->
            case (al_pairp(al_car(Bnds)) andalso al_pairp(al_cdr(al_car(Bnds)))) of
                true -> xae_smv_walk(al_car(al_cdr(al_car(Bnds))), Ctx);
                false -> true
            end,
            xae_smv_walk_bnd_inits(al_cdr(Bnds), Ctx);
        false -> true
    end.

%% Walks elements of a quasiquoted vector literal `#(...)` to validate depth-0 unquote holes.
% -spec xae_smv_walk_qq_vec(any(), integer(), integer(), integer(), any()) -> any().
xae_smv_walk_qq_vec(V, I, N, Depth, Ctx) ->
    case (I >= N) of
        true -> true;
        false ->
            xae_smv_walk_qq(al_at(V, I), Depth, Ctx),
            xae_smv_walk_qq_vec(V, al_wrap((I + 1)), N, Depth, Ctx)
    end.

%% Walks the depth-0 unquote holes of a quasiquote template (lists and vector literals; the template itself is data).
% -spec xae_smv_walk_qq(any(), integer(), any()) -> any().
xae_smv_walk_qq(E, Depth, Ctx) ->
    case (is_tuple(E) andalso element(1, E) =:= al_vec) of
        true -> xae_smv_walk_qq_vec(E, 0, al_len(E), Depth, Ctx);
        false -> case (not (is_list(E) andalso E =/= [])) of
            true -> true;
            false -> case (is_atom(al_car(E)) andalso
                al_pairp(al_cdr(E)) andalso
                al_null(al_cdr(al_cdr(E))) andalso
                ((string:lowercase(al_str(al_car(E))) =:= "unquote") orelse
                    (string:lowercase(al_str(al_car(E))) =:= "unquote-splicing"))) of
                true -> case (Depth =:= 0) of
                    true -> xae_smv_walk(al_car(al_cdr(E)), Ctx);
                    false -> xae_smv_walk_qq(al_car(al_cdr(E)), al_wrap((Depth - 1)), Ctx)
                end;
                false -> case (is_atom(al_car(E)) andalso
                    al_pairp(al_cdr(E)) andalso
                    al_null(al_cdr(al_cdr(E))) andalso
                    (string:lowercase(al_str(al_car(E))) =:= "quasiquote")) of
                    true -> xae_smv_walk_qq(al_car(al_cdr(E)), al_wrap((Depth + 1)), Ctx);
                    false -> xae_smv_walk_qq(al_car(E), Depth, Ctx),
                    xae_smv_walk_qq(al_cdr(E), Depth, Ctx)
                end
            end
        end
    end.

%% The body of a `lambda` after its parameter list and optional `-> T` (xa-parse-lambda-hdr).
xae_smv_lambda_body(Args) ->
    case (is_list(Args) andalso Args =/= []) of
        true ->
            Rest = al_cdr(Args),
            case ((is_list(Rest) andalso Rest =/= []) andalso
                is_atom(al_car(Rest)) andalso
                (al_str(al_car(Rest)) =:= "->") andalso
                al_pairp(al_cdr(Rest)) andalso
                al_pairp(al_cdr(al_cdr(Rest)))) of
                true -> al_cdr(al_cdr(Rest));
                false -> Rest
            end;
        false -> nil
    end.

%% Mirrors xa-mac-body-binders: every name a definition body may rebind (let/lambda/bind binders, nested definition
%% names and parameters, setq/defvar targets, and every symbol of a match/recv-match pattern).
xae_smv_binders(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case (not al_pairp(al_car(Stk))) of
            true -> xae_smv_binders(al_cdr(Stk), Acc);
            false -> E = al_car(Stk),
            Args = al_cdr(E),
            Hn = case (is_atom(al_car(E)) andalso (not al_null(al_car(E)))) of
                true -> string:lowercase(al_str(al_car(E)));
                false -> ""
            end,
            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                true -> xae_smv_binders(al_cdr(Stk), Acc);
                false ->
                    xae_smv_binders(
                        xae_smv_push_any(E, al_cdr(Stk)),
                        case (not (is_list(Args) andalso Args =/= [])) of
                            true -> Acc;
                            false -> case ((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) of
                                true -> xae_smv_bnd_names(al_car(Args), Acc);
                                false -> case ((Hn =:= "lambda") orelse (Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                                    true -> xae_smv_param_names(al_car(Args), Acc);
                                    false -> case ((Hn =:= "def") orelse
                                        (Hn =:= "defun") orelse
                                        (Hn =:= "def-") orelse
                                        (Hn =:= "defun-local") orelse
                                        (Hn =:= "defmacro")) of
                                        true -> xae_smv_param_names(
                                            case al_pairp(al_cdr(Args)) of
                                                true -> al_car(al_cdr(Args));
                                                false -> nil
                                            end,
                                            xae_smv_param_names([al_car(Args)], Acc)
                                        );
                                        false -> case ((Hn =:= "setq") orelse (Hn =:= "defvar")) of
                                            true -> xae_smv_param_names([al_car(Args)], Acc);
                                            false -> case (Hn =:= "match") of
                                                true -> xae_smv_cls_pat_syms(al_cdr(Args), Acc);
                                                false -> case (Hn =:= "recv-match") of
                                                    true -> xae_smv_cls_pat_syms(Args, Acc);
                                                    false -> case ((Hn =:= "if-some") orelse (Hn =:= "when-some")) of
                                                        true -> xae_t18_smv_some_binders(Args, Acc);
                                                        false -> case ((Hn =:= "if-match") orelse (Hn =:= "when-match")) of
                                                            true -> xae_smv_pat_syms([al_car(Args)], Acc);
                                                            false -> Acc
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    )
            end
        end
    end.

%% Pushes every element of a list, an improper tail included, onto a worklist (xa-mod-push-any).
xae_smv_push_any(Xs, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xae_smv_push_any(al_cdr(Xs), al_cons(al_car(Xs), Stk));
            false -> al_cons(Xs, Stk)
        end
    end.

%% Adds the names a parameter list binds (bare symbols, `(name T ...)` entries, a dotted rest name) to a set.
xae_smv_param_names(Ps, Acc) ->
    case (is_list(Ps) andalso Ps =/= []) of
        true -> P = al_car(Ps),
        xae_smv_param_names(
            al_cdr(Ps),
            case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                true -> al_put(Acc, string:lowercase(al_str(P)), true);
                false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
                    true -> al_put(Acc, string:lowercase(al_str(al_car(P))), true);
                    false -> Acc
                end
            end
        );
        false -> case (is_atom(Ps) andalso (not (Ps =:= nil orelse Ps =:= []))) of
            true -> al_put(Acc, string:lowercase(al_str(Ps)), true);
            false -> Acc
        end
    end.

%% Adds the binder names of a let/let*/par-let binding list (plain or typed binders) to a set.
xae_smv_bnd_names(Bnds, Acc) ->
    case (is_list(Bnds) andalso Bnds =/= []) of
        true ->
            B = al_car(Bnds),
            V = case is_atom(B) of
                true -> B;
                false -> case (is_list(B) andalso B =/= []) of
                    true -> case al_pairp(al_car(B)) of
                        true -> al_car(al_car(B));
                        false -> al_car(B)
                    end;
                    false -> nil
                end
            end,
            xae_smv_bnd_names(
                al_cdr(Bnds),
                case (is_atom(V) andalso (not (V =:= nil orelse V =:= []))) of
                    true -> al_put(Acc, string:lowercase(al_str(V)), true);
                    false -> Acc
                end
            );
        false -> Acc
    end.

%% Adds every symbol of the patterns of match/recv-match clauses to a set (any of them may be a binder).
xae_smv_cls_pat_syms(Cls, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Acc;
        false -> case al_pairp(al_car(Cls)) of
            true -> xae_smv_cls_pat_syms(al_cdr(Cls), xae_smv_pat_syms([al_car(al_car(Cls))], Acc));
            false -> xae_smv_cls_pat_syms(al_cdr(Cls), Acc)
        end
    end.

%% Adds every binder symbol of a pattern tree to a set (skipping types in `(: p T)` and keys/defaults in `(record ...)`).
xae_smv_pat_syms(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case al_pairp(al_car(Stk)) of
            true -> P = al_car(Stk),
            case al_truthy(xae_t18_ty_pat_p(P)) of
                true -> xae_smv_pat_syms(
                    case al_pairp(al_cdr(P)) of
                        true -> al_cons(al_car(al_cdr(P)), al_cdr(Stk));
                        false -> al_cdr(Stk)
                    end,
                    Acc
                );
                false -> case al_truthy(xae_t18_rec_pat_p(P)) of
                    true -> It = xae_t18_rec_extract_items(al_cdr(P), nil, nil),
                    xae_smv_pat_syms(xae_rev_onto(al_cdr(It), al_cdr(Stk)), xae_t18_add_binders_set(al_car(It), Acc));
                    false -> xae_smv_pat_syms([al_car(P) | al_cons(al_cdr(P), al_cdr(Stk))], Acc)
                end
            end;
            false -> case (is_atom(al_car(Stk)) andalso (not al_null(al_car(Stk)))) of
                true -> xae_smv_pat_syms(al_cdr(Stk), al_put(Acc, string:lowercase(al_str(al_car(Stk))), true));
                false -> xae_smv_pat_syms(al_cdr(Stk), Acc)
            end
        end
    end.

%% Mirrors xa-mac-typed-params: name -> alias-pass type of each `(name T ...)` parameter whose name is not in `rebound`.
xae_smv_typed_params(Params, Rebound, Acc, Sub, Tbl) ->
    case (is_list(Params) andalso Params =/= []) of
        true ->
            P = al_car(Params),
            xae_smv_typed_params(
                al_cdr(Params),
                Rebound,
                case ((is_list(P) andalso P =/= []) andalso
                    is_atom(al_car(P)) andalso
                    (not al_null(al_car(P))) andalso
                    al_pairp(al_cdr(P)) andalso
                    (not maps:is_key(string:lowercase(al_str(al_car(P))), Rebound))) of
                    true -> al_put(Acc, string:lowercase(al_str(al_car(P))), xae_smv_expand_type(al_car(al_cdr(P)), Sub, Tbl));
                    false -> Acc
                end,
                Sub,
                Tbl
            );
        false -> Acc
    end.

%% Mirrors xa-mac-def-scope-stbl: the typed parameters a definition body never rebinds (nil when none is typed, so
%% untyped definitions skip the binder scan); `sub` shadows aliases with the definition's own type parameters.
xae_smv_scope(Params, Body, Sub, Tbl) ->
    Typed = xae_smv_typed_params(Params, #{}, #{}, Sub, Tbl),
    case (al_len(Typed) =:= 0) of
        true -> nil;
        false ->
            Rebound = xae_smv_binders(Body, #{}),
            case (al_len(Rebound) =:= 0) of
                true -> Typed;
                false -> xae_smv_typed_params(Params, Rebound, #{}, Sub, Tbl)
            end
    end.

%% Walks a top-level definition like xa-mac-expand-top-counted: parameter refinement predicates and a return
%% refinement under the definition's type parameters, then the body with its never-rebound typed parameters.
xae_smv_def(F, Tbl) ->
    case (al_pairp(al_cdr(F)) andalso
        al_pairp(al_cdr(al_cdr(F))) andalso
        al_truthy(xae_proper_list_p(F))) of
        true ->
            Hinfo = case al_pairp(al_car(al_cdr(F))) of
                true -> xae_parse_fn_hdr(al_car(al_cdr(F)));
                false -> nil
            end,
            Fntps = case (Hinfo =:= nil orelse Hinfo =:= []) of
                true -> #{};
                false -> al_at(Hinfo, 2)
            end,
            Params = al_nth(2, F),
            After = al_cdr(al_cdr(al_cdr(F))),
            HasRet = ((is_list(After) andalso After =/= []) andalso
                is_atom(al_car(After)) andalso
                (al_str(al_car(After)) =:= "->") andalso
                al_pairp(al_cdr(After)) andalso
                al_pairp(al_cdr(al_cdr(After)))),
            After1 = case al_truthy(HasRet) of
                true -> al_cdr(al_cdr(After));
                false -> After
            end,
            Body = case ((is_list(After1) andalso After1 =/= []) andalso
                al_pairp(al_cdr(After1)) andalso
                al_truthy(xae_mac_cap_spec_p(al_car(After1)))) of
                true -> al_cdr(After1);
                false -> After1
            end,
            Pctx = al_vec([Tbl, Fntps, nil]),
            _P = xae_smv_walk_param_preds(Params, Pctx),
            _R = case (al_truthy(HasRet) andalso al_truthy(xae_mac_ret_refinement_p(al_car(al_cdr(After))))) of
                true -> xae_smv_walk(al_car(al_cdr(al_car(al_cdr(After)))), Pctx);
                false -> true
            end,
            xae_smv_walk_list(
                Body,
                al_vec([
                    Tbl,
                    Fntps,
                    xae_smv_scope(
                        Params,
                        Body,
                        xae_smv_id_sub(
                            case (Hinfo =:= nil orelse Hinfo =:= []) of
                                true -> nil;
                                false -> al_at(Hinfo, 1)
                            end,
                            #{}
                        ),
                        Tbl
                    )
                ])
            );
        false -> xae_smv_walk_list(al_cdr(F), al_vec([Tbl, #{}, nil]))
    end.

%% Walks the refinement predicate of every `(name T pred ...)` parameter (xa-mac-rw-param-preds).
xae_smv_walk_param_preds(Ps, Ctx) ->
    case (is_list(Ps) andalso Ps =/= []) of
        true ->
            case (al_pairp(al_car(Ps)) andalso
                al_pairp(al_cdr(al_car(Ps))) andalso
                al_pairp(al_cdr(al_cdr(al_car(Ps))))) of
                true -> xae_smv_walk(al_nth(2, al_car(Ps)), Ctx);
                false -> true
            end,
            xae_smv_walk_param_preds(al_cdr(Ps), Ctx);
        false -> true
    end.

%% Validates one top-level form as xa-mac-expand-top-counted dispatches it (declarations hold no code to check).
xae_smv_top_form(F, Tbl) ->
    Hn = case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
        true -> al_str(al_car(F));
        false -> ""
    end,
    case ((Hn =:= "defstruct") orelse
        (Hn =:= "struct") orelse
        (Hn =:= "data") orelse
        (Hn =:= "export") orelse
        (Hn =:= "type") orelse
        (Hn =:= "extern-c") orelse
        (Hn =:= "export-c") orelse
        (Hn =:= "trait") orelse
        (Hn =:= "impl") orelse
        (Hn =:= "defmacro") orelse
        (Hn =:= "__xa_mod_priv_meta") orelse
        (Hn =:= "__xa_type_meta")) of
        true -> true;
        false -> case (Hn =:= "__xa_mod_top") of
            true -> case (al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
                true -> xae_smv_walk(al_nth(2, F), al_vec([Tbl, #{}, nil]));
                false -> true
            end;
            false -> case ((Hn =:= "defun") orelse (Hn =:= "defun-local") orelse (Hn =:= "def") orelse (Hn =:= "def-")) of
                true -> xae_smv_def(F, Tbl);
                false -> xae_smv_walk(F, al_vec([Tbl, #{}, nil]))
            end
        end
    end.

%% Validates every top-level form in order.
xae_smv_top(Forms, Tbl) ->
    case (is_list(Forms) andalso Forms =/= []) of
        true ->
            xae_smv_top_form(al_car(Forms), Tbl),
            xae_smv_top(al_cdr(Forms), Tbl);
        false -> true
    end.

%% Entry point of the static macro-pass validation: builds the struct/ADT table from the expanded program and checks
%% every top-level form before anything is evaluated.
xae_smv_program(Forms, Smap) ->
    xae_smv_top(Forms, xae_smv_table(Forms, Smap)).

%% A closed CLI program can only obtain a raw wrapper by constructing one, by receiving a wire value,
%% or by evaluating dynamically supplied code. Scan expanded code and its first-class builtin references;
%% any internal builtin alias is conservatively treated as a possible ingress.
% local
% -spec xae_plain_map_program_p(list(any())) -> boolean().
xae_plain_map_program_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            X = al_car(Stk),
            Rest = al_cdr(Stk),
            case (is_list(X) andalso X =/= []) of
                true -> xae_plain_map_program_p([al_car(X) | al_cons(al_cdr(X), Rest)]);
                false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                    true -> xae_plain_map_program_p(xae_push_vec_work(X, al_wrap((al_len(X) - 1)), Rest));
                    false -> case is_atom(X) of
                        true -> case X of
                            AlCase_1 when AlCase_1 =:= struct; AlCase_1 =:= defstruct; AlCase_1 =:= recv; AlCase_1 =:= 'recv-timeout'; AlCase_1 =:= 'recv-match'; AlCase_1 =:= 'xa-jit-call' -> nil;
                            _ -> Name = al_str(X),
                            case (not ((al_len(Name) >= 2) andalso (al_at(Name, 0) =:= 95) andalso (al_at(Name, 1) =:= 95))) of
                                true ->
                                    xae_plain_map_program_p(Rest);
                                false -> nil
                            end
                        end;
                        false -> xae_plain_map_program_p(Rest)
                    end
                end
            end
    end.

%% Strips an internal `(__xa_mod_top mod form)` ownership wrapper when present, returning the inner form.
xae_unwrap_mod_top(F) ->
    case ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        (string:lowercase(al_str(al_car(F))) =:= "__xa_mod_top") andalso
        al_pairp(al_cdr(F)) andalso
        al_pairp(al_cdr(al_cdr(F))) andalso
        al_null(al_cdr(al_cdr(al_cdr(F))))) of
        true -> al_nth(2, F);
        false -> F
    end.

%% Tests whether a program declares any trait or impl at its top level (or inside a `__xa_mod_top` wrapper).
% -spec xae_has_trait_p(any()) -> boolean().
xae_has_trait_p(Forms) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false -> case al_truthy(begin
            H = xae_top_head(xae_unwrap_mod_top(al_car(Forms))),
            ((H =:= "trait") orelse (H =:= "impl"))
        end) of
            true -> true;
            false -> xae_has_trait_p(al_cdr(Forms))
        end
    end.

%% Lowercase head name of a top-level form, or "" when it is not a symbol-headed list.
% -spec xae_top_head(any()) -> string().
xae_top_head(F) ->
    case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F)))) of
        true -> string:lowercase(al_str(al_car(F)));
        false -> ""
    end.

%% Partitions top-level forms into type declarations, traits, and everything else, each kept in source order.
xae_trait_order_loop(Forms, Decls, Traits, Rest) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> (lists:reverse(Decls) ++ (xae_trait_topo(lists:reverse(Traits)) ++ lists:reverse(Rest)));
        false ->
            F = al_car(Forms),
            H = xae_top_head(F),
            case ((H =:= "struct") orelse (H =:= "defstruct") orelse (H =:= "data") orelse (H =:= "type")) of
                true -> xae_trait_order_loop(al_cdr(Forms), al_cons(F, Decls), Traits, Rest);
                false -> case (H =:= "trait") of
                    true -> xae_trait_order_loop(al_cdr(Forms), Decls, al_cons(F, Traits), Rest);
                    false -> xae_trait_order_loop(al_cdr(Forms), Decls, Traits, al_cons(F, Rest))
                end
            end
    end.

%% Lowercase name a top-level trait form declares, or "" when its header is malformed (eval reports that).
% -spec xae_trait_form_name(any()) -> string().
xae_trait_form_name(F) ->
    Hdr = case al_pairp(al_cdr(F)) of
        true -> al_car(al_cdr(F));
        false -> nil
    end,
    case ((is_list(Hdr) andalso Hdr =/= []) andalso
        is_atom(al_car(Hdr)) andalso
        (not al_null(al_car(Hdr)))) of
        true -> string:lowercase(al_str(al_car(Hdr)));
        false -> ""
    end.

%% Lowercase direct supertrait names of a top-level trait form, read loosely (xae-eval-trait validates the clause).
xae_trait_form_supers(F) ->
    Body = case al_pairp(al_cdr(F)) of
        true -> al_cdr(al_cdr(F));
        false -> nil
    end,
    case ((is_list(Body) andalso Body =/= []) andalso
        al_truthy(xae_super_kw_p(al_car(Body))) andalso
        al_pairp(al_cdr(Body))) of
        true -> xae_trait_entry_names(xae_super_spec_entries(al_car(al_cdr(Body))), nil);
        false -> nil
    end.

%% Lowercase head names of well-shaped `(Name a)` supertrait entries.
xae_trait_entry_names(Es, Acc) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_trait_entry_names(
                al_cdr(Es),
                case (al_pairp(al_car(Es)) andalso
                    is_atom(al_car(al_car(Es))) andalso
                    (not al_null(al_car(al_car(Es))))) of
                    true -> al_cons(string:lowercase(al_str(al_car(al_car(Es)))), Acc);
                    false -> Acc
                end
            )
    end.

%% Maps each trait name to its first declaring form.
xae_trait_name_map(Fs, Acc) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> Acc;
        false ->
            Nm = xae_trait_form_name(al_car(Fs)),
            xae_trait_name_map(
                al_cdr(Fs),
                case ((Nm =:= "") orelse maps:is_key(Nm, Acc)) of
                    true -> Acc;
                    false -> al_put(Acc, Nm, al_car(Fs))
                end
            )
    end.

%% Renders the supertrait cycle that closes on `nm` from the active visit path (most recent first).
% -spec xae_trait_cycle_str(any(), string(), string()) -> string().
xae_trait_cycle_str(Path, Nm, Acc) ->
    case (not (is_list(Path) andalso Path =/= [])) of
        true -> Acc;
        false -> case (al_car(Path) =:= Nm) of
            true -> (Nm ++ " -> " ++ Acc);
            false -> xae_trait_cycle_str(al_cdr(Path), Nm, (al_car(Path) ++ " -> " ++ Acc))
        end
    end.

%% Depth-first visit of one trait name: its supertraits are emitted first, and meeting a name already on the visit
%% path is the cycle error. Returns (values done emitted-reversed).
% -spec xae_trait_topo_visit(string(), any(), any(), any(), any()) -> any().
xae_trait_topo_visit(Nm, Nmap, Path, Done, Acc) ->
    case maps:is_key(Nm, Done) of
        true -> {values, Done, Acc};
        false -> case al_truthy(xae_eff_member_p(Nm, Path)) of
            true -> xae_raise(("Trait error: supertrait cycle: " ++ xae_trait_cycle_str(Path, Nm, Nm)));
            false -> case (not maps:is_key(Nm, Nmap)) of
                true -> {values, Done, Acc};
                false -> F = maps:get(Nm, Nmap, nil),
                {values, D2, A2} = xae_trait_topo_supers(xae_trait_form_supers(F), Nmap, al_cons(Nm, Path), Done, Acc),
                {values, al_put(D2, Nm, true), al_cons(F, A2)}
            end
        end
    end.

%% Visits every supertrait of one trait in declaration order.
xae_trait_topo_supers(Sups, Nmap, Path, Done, Acc) ->
    case (not (is_list(Sups) andalso Sups =/= [])) of
        true -> {values, Done, Acc};
        false ->
            {values, D2, A2} = xae_trait_topo_visit(al_car(Sups), Nmap, Path, Done, Acc),
            xae_trait_topo_supers(al_cdr(Sups), Nmap, Path, D2, A2)
    end.

%% Walks the trait forms in source order; a malformed or duplicate declaration is kept in place for eval to reject.
xae_trait_topo_loop(Fs, Nmap, Done, Acc) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fs),
            Nm = xae_trait_form_name(F),
            case ((Nm =:= "") orelse (not (maps:get(Nm, Nmap, nil) =:= F))) of
                true -> xae_trait_topo_loop(al_cdr(Fs), Nmap, Done, al_cons(F, Acc));
                false ->
                    {values, D2, A2} = xae_trait_topo_visit(Nm, Nmap, nil, Done, Acc),
                    xae_trait_topo_loop(al_cdr(Fs), Nmap, D2, A2)
            end
    end.

%% Orders trait declarations so every supertrait precedes the traits extending it (a stable topological sort that
%% keeps source order otherwise), rejecting a supertrait cycle of any length with the names on the cycle.
xae_trait_topo(Fs) ->
    xae_trait_topo_loop(Fs, xae_trait_name_map(Fs, #{}), #{}, nil).

%% Gives a trait program the compiler's whole-program view: every struct, ADT, alias and trait is declared before
%% any impl, definition or expression runs, so an impl may precede the trait or type it names, and a trait's
%% methods are checked against every struct and ADT helper. Local binders taking the reserved `__xat_` namespace
%% are refused first, as the compiler refuses them in a trait program. Programs without traits keep their order.
xae_trait_order(Forms) ->
    case al_truthy(xae_has_trait_p(Forms)) of
        true ->
            _Lb = xae_xat_chk_locals(Forms),
            xae_trait_order_loop(Forms, nil, nil, nil);
        false -> Forms
    end.

%% Rejects one local binder taking the reserved `__xat_` namespace with the compiler's diagnostic: in the compiled
%% program such a binder would shadow the impl helper or specialization calls Pass B writes inside its scope.
% -spec xae_xat_bind_chk(any()) -> boolean().
xae_xat_bind_chk(X) ->
    case (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (string_find(string:lowercase(al_str(X)), "__xat_", 0) >= 0)) of
        true -> xae_raise(("Trait error: forbidden internal compiler name " ++ string:lowercase(al_str(X)) ++ ": the __xat_ prefix is reserved for trait lowering"));
        false -> true
    end.

%% Checks a parameter or binder list: plain symbols, `(name type ...)` entries, and a dotted or bare rest symbol.
% -spec xae_xat_chk_params(any()) -> boolean().
xae_xat_chk_params(Ps) ->
    case is_atom(Ps) of
        true -> xae_xat_bind_chk(Ps);
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> true;
            false -> P = al_car(Ps),
            _C = case is_atom(P) of
                true -> xae_xat_bind_chk(P);
                false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P))) of
                    true -> xae_xat_bind_chk(al_car(P));
                    false -> true
                end
            end,
            xae_xat_chk_params(al_cdr(Ps))
        end
    end.

%% Checks `let`-style bindings: `name`, `(name init)` and `((name type) init)`.
% -spec xae_xat_chk_bnds(any()) -> boolean().
xae_xat_chk_bnds(Bs) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> true;
        false ->
            B = al_car(Bs),
            _C = case is_atom(B) of
                true -> xae_xat_bind_chk(B);
                false -> case ((is_list(B) andalso B =/= []) andalso is_atom(al_car(B))) of
                    true -> xae_xat_bind_chk(al_car(B));
                    false -> case ((is_list(B) andalso B =/= []) andalso al_pairp(al_car(B)) andalso is_atom(al_car(al_car(B)))) of
                        true -> xae_xat_bind_chk(al_car(al_car(B)));
                        false -> true
                    end
                end
            end,
            xae_xat_chk_bnds(al_cdr(Bs))
    end.

%% Checks every symbol a `match` pattern binds (quoted literals excepted).
% -spec xae_xat_chk_pat(any()) -> boolean().
xae_xat_chk_pat(Stk) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> true;
        false ->
            P = al_car(Stk),
            case is_atom(P) of
                true -> xae_xat_bind_chk(P),
                xae_xat_chk_pat(al_cdr(Stk));
                false -> case ((is_list(P) andalso P =/= []) andalso
                    al_truthy(begin
                        Ph = xae_top_head(P),
                        ((Ph =:= "quote") orelse (Ph =:= "quasiquote"))
                    end)) of
                    true -> xae_xat_chk_pat(al_cdr(Stk));
                    false -> case (is_list(P) andalso P =/= []) of
                        true -> xae_xat_chk_pat([al_car(P) | al_cons(al_cdr(P), al_cdr(Stk))]);
                        false -> xae_xat_chk_pat(al_cdr(Stk))
                    end
                end
            end
    end.

%% Checks the pattern of every clause of a `match` / `recv-match`.
% -spec xae_xat_chk_clauses(any()) -> boolean().
xae_xat_chk_clauses(Cls) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false ->
            _P = case al_pairp(al_car(Cls)) of
                true -> xae_xat_chk_pat([al_car(al_car(Cls))]);
                false -> true
            end,
            xae_xat_chk_clauses(al_cdr(Cls))
    end.

%% Pushes the initializer expressions of `let`-style bindings onto a worklist.
xae_xat_bnd_inits(Bs, Stk) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Stk;
        false -> case (al_pairp(al_car(Bs)) andalso al_pairp(al_cdr(al_car(Bs)))) of
            true -> xae_xat_bnd_inits(al_cdr(Bs), (al_cdr(al_car(Bs)) ++ Stk));
            false -> xae_xat_bnd_inits(al_cdr(Bs), Stk)
        end
    end.

%% Pushes the refinement predicates of `(x T pred)` parameters onto a worklist.
xae_xat_push_param_preds(Ps, Stk) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Stk;
        false -> case (al_pairp(al_car(Ps)) andalso
            al_pairp(al_cdr(al_car(Ps))) andalso
            al_pairp(al_cdr(al_cdr(al_car(Ps))))) of
            true -> xae_xat_push_param_preds(al_cdr(Ps), (al_cdr(al_cdr(al_car(Ps))) ++ Stk));
            false -> xae_xat_push_param_preds(al_cdr(Ps), Stk)
        end
    end.

%% Checks the binders of every `match` / `recv-match` clause pattern and pushes each clause's guard and body
%% expressions onto a worklist.
xae_xat_cls_exprs(Cls, Stk) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false -> case al_pairp(al_car(Cls)) of
            true -> _P = xae_xat_chk_pat([al_car(al_car(Cls))]),
            xae_xat_cls_exprs(al_cdr(Cls), (al_cdr(al_car(Cls)) ++ Stk));
            false -> xae_xat_cls_exprs(al_cdr(Cls), Stk)
        end
    end.

%% Walks a trait program (a worklist of forms) structurally, checking the binders of every `let`, `let*`,
%% `par-let`, `lambda`, `bind`, `mv-let`, definition parameter and `match` / `recv-match` pattern, and walking
%% initializers, refinements, guards and bodies as expressions; quoted data is skipped. Mirrors the binders the
%% compiler's Pass B checks.
% -spec xae_xat_chk_locals(any()) -> boolean().
xae_xat_chk_locals(Stk) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> true;
        false ->
            F = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(F) andalso F =/= [])) of
                true -> xae_xat_chk_locals(Rem);
                false ->
                    H = xae_top_head(F),
                    Args = case al_truthy(xae_proper_list_p(F)) of
                        true -> al_cdr(F);
                        false -> nil
                    end,
                    case ((H =:= "quote") orelse (H =:= "quasiquote")) of
                        true -> xae_xat_chk_locals(Rem);
                        false -> case ((H =:= "let") orelse (H =:= "let*") orelse (H =:= "par-let")) of
                            true -> _B = case (is_list(Args) andalso Args =/= []) of
                                true -> xae_xat_chk_bnds(al_car(Args));
                                false -> true
                            end,
                            xae_xat_chk_locals(
                                case (is_list(Args) andalso Args =/= []) of
                                    true -> xae_xat_bnd_inits(al_car(Args), (al_cdr(Args) ++ Rem));
                                    false -> Rem
                                end
                            );
                            false -> case ((H =:= "lambda") orelse (H =:= "bind") orelse (H =:= "mv-let")) of
                                true -> _B_1 = case (is_list(Args) andalso Args =/= []) of
                                    true -> xae_xat_chk_params(al_car(Args));
                                    false -> true
                                end,
                                xae_xat_chk_locals(
                                    case (is_list(Args) andalso Args =/= []) of
                                        true -> xae_xat_push_param_preds(al_car(Args), (al_cdr(Args) ++ Rem));
                                        false -> Rem
                                    end
                                );
                                false -> case ((H =:= "def") orelse (H =:= "def-") orelse (H =:= "defun") orelse (H =:= "defun-local")) of
                                    true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                        true ->
                                            _B_2 = xae_xat_chk_params(al_car(al_cdr(Args))),
                                            xae_xat_chk_locals(xae_xat_push_param_preds(al_car(al_cdr(Args)), (al_cdr(al_cdr(Args)) ++ Rem)));
                                        false -> xae_xat_chk_locals(Rem)
                                    end;
                                    false -> case (H =:= "match") of
                                        true -> xae_xat_chk_locals(
                                            case (is_list(Args) andalso Args =/= []) of
                                                true -> al_cons(al_car(Args), xae_xat_cls_exprs(al_cdr(Args), Rem));
                                                false -> Rem
                                            end
                                        );
                                        false -> case (H =:= "recv-match") of
                                            true -> xae_xat_chk_locals(xae_xat_cls_exprs(Args, Rem));
                                            false -> xae_xat_chk_locals(
                                                (case al_truthy(xae_proper_list_p(F)) of
                                                    true -> F;
                                                    false -> nil
                                                end ++ Rem)
                                            )
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Lowercase names of the top-level `defmacro` forms of a program (unwrapping `__xa_mod_top`).
xae_trait_macro_names(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = xae_unwrap_mod_top(al_car(Forms)),
            case ((xae_top_head(F) =:= "defmacro") andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F))) andalso
                (not al_null(al_car(al_cdr(F))))) of
                true -> xae_trait_macro_names(al_cdr(Forms), al_put(Acc, string:lowercase(al_str(al_car(al_cdr(F)))), true));
                false -> xae_trait_macro_names(al_cdr(Forms), Acc)
            end
    end.

%% First method of one trait body (signatures and default methods, a `:super` clause skipped) named like a macro,
%% as `(method . trait)`, or nil.
% -spec xae_trait_macro_hit_ms(any(), string(), any()) -> any().
xae_trait_macro_hit_ms(Ms0, Tlow, Mset) ->
    xae_trait_macro_hit_l(xae_trait_body_items(Ms0), Tlow, Mset).

%% Spine walk of xae-trait-macro-hit-ms over the method items.
% -spec xae_trait_macro_hit_l(any(), string(), any()) -> any().
xae_trait_macro_hit_l(Ms, Tlow, Mset) ->
    H = case (is_list(Ms) andalso Ms =/= []) of
        true -> xae_trait_item_head(al_car(Ms));
        false -> nil
    end,
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> nil;
        false -> case (is_atom(H) andalso
            (not (H =:= nil orelse H =:= [])) andalso
            maps:is_key(string:lowercase(al_str(H)), Mset)) of
            true -> al_cons(string:lowercase(al_str(H)), Tlow);
            false -> xae_trait_macro_hit_l(al_cdr(Ms), Tlow, Mset)
        end
    end.

%% Rejects a trait method named like a user macro before the macros expand, with the compiler's diagnostic: the
%% macro would silently rewrite every call of the method into its expansion.
% -spec xae_trait_chk_macros(any(), any()) -> boolean().
xae_trait_chk_macros(Forms, Mset) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> true;
        false ->
            F = xae_unwrap_mod_top(al_car(Forms)),
            case ((xae_top_head(F) =:= "trait") andalso
                al_pairp(al_cdr(F)) andalso
                al_pairp(al_car(al_cdr(F))) andalso
                is_atom(al_car(al_car(al_cdr(F))))) of
                true ->
                    Hit = xae_trait_macro_hit_ms(al_cdr(al_cdr(F)), string:lowercase(al_str(al_car(al_car(al_cdr(F))))), Mset),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> xae_trait_chk_macros(al_cdr(Forms), Mset);
                        false -> xae_raise(("Trait error: method " ++ al_car(Hit) ++ " of trait " ++ al_cdr(Hit) ++ " collides with the definition of " ++ al_car(Hit) ++ " in this unit"))
                    end;
                false -> xae_trait_chk_macros(al_cdr(Forms), Mset)
            end
    end.

%% Rejects any top-level `trait` whose method name is bound by an unqualified top-level `(import ...)` in `unqual`.
% -spec xae_trait_chk_unqual_imports(any(), any()) -> boolean().
xae_trait_chk_unqual_imports(Forms, Unqual) ->
    case ((not (is_list(Forms) andalso Forms =/= [])) orelse (al_len(Unqual) =:= 0)) of
        true -> true;
        false ->
            F = xae_unwrap_mod_top(al_car(Forms)),
            case ((xae_top_head(F) =:= "trait") andalso
                al_pairp(al_cdr(F)) andalso
                al_pairp(al_car(al_cdr(F))) andalso
                is_atom(al_car(al_car(al_cdr(F))))) of
                true ->
                    Hit = xae_trait_macro_hit_ms(
                        al_cdr(al_cdr(F)),
                        string:lowercase(al_str(al_car(al_car(al_cdr(F))))),
                        Unqual
                    ),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> xae_trait_chk_unqual_imports(al_cdr(Forms), Unqual);
                        false ->
                            Qn = al_cdr(maps:get(al_car(Hit), Unqual, nil)),
                            xae_raise(("Trait error: method " ++ al_car(Hit) ++ " of trait " ++ al_cdr(Hit) ++ " collides with imported " ++ Qn ++ " in this unit"))
                    end;
                false -> xae_trait_chk_unqual_imports(al_cdr(Forms), Unqual)
            end
    end.

%% Every lowercase symbol of a work list of forms (vectors included), as a set (the compiler's `xa-mpm-sym-set-loop`).
% -spec xae_sym_set_loop(list(any()), xae_str_set()) -> xae_str_set().
xae_sym_set_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> xae_sym_set_loop(
                    Rem,
                    case (X =:= nil orelse X =:= []) of
                        true -> Acc;
                        false -> al_put(Acc, string:lowercase(al_str(X)), true)
                    end
                );
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xae_sym_set_loop([al_car(X) | al_cons(al_cdr(X), Rem)], Acc);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xae_sym_set_loop(xae_push_vec_work(X, al_wrap((al_len(X) - 1)), Rem), Acc);
                        false -> xae_sym_set_loop(Rem, Acc)
                    end
                end
            end
    end.

%% Full program pipeline: normalize f64 lits, prevalidate, expand modules & macros, enforce privacy, prescan types, run the
%% compiler's static macro-pass checks (match/recv-match/typed binders, dead code included), and eval.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_eval_program(Forms0, Genv) ->
    Forms0a = xae_t18c_erase_forms(xae_norm_f64_lits(Forms0), nil),
    _Pgdm = xae_mac_chk_progn_defmacro(xae_mac_tag_forms(Forms0a, nil, nil)),
    _Nxam = case al_truthy(xae_has_defmacro_p(Forms0a)) of
        true -> xae_mac_chk_no_xam(Forms0a);
        false -> true
    end,
    Hasmac = xae_has_defmacro_p(Forms0a),
    _Pv0 = case al_truthy(Hasmac) of
        true -> xae_pvi_forms(Forms0a);
        false -> xae_prevalidate(Forms0a)
    end,
    Forms = xae_t21a_desugar_forms(Forms0a),
    Hasm = xae_mod_has_forms_p(Forms),
    Mres = case al_truthy(Hasm) of
        true -> xae_expand_modules_with_privs_u(Forms);
        false -> al_vec([Forms, #{}, #{}, #{}, #{}])
    end,
    Expanded0 = al_at(Mres, 0),
    Privmap = al_at(Mres, 1),
    Unqual = al_at(Mres, 2),
    Authcounts = al_at(Mres, 3),
    _Pchk0 = case (al_truthy(Hasm) orelse (al_len(Privmap) > 0)) of
        true -> xae_mod_chk_all_privs_pre(Expanded0, Privmap);
        false -> true
    end,
    _Tic = case ((al_len(Unqual) > 0) andalso al_truthy(xae_has_trait_p(Expanded0))) of
        true -> xae_trait_chk_unqual_imports(Expanded0, Unqual);
        false -> true
    end,
    Scope = case (al_truthy(Hasm) andalso (al_len(al_at(Mres, 4)) > 0)) of
        true -> xae_mod_scope_binds_all(Forms, al_at(Mres, 4), #{});
        false -> #{}
    end,
    _Msc = case al_truthy(xae_has_trait_p(Forms)) of
        true -> xae_mod_chk_scope_binds(Forms, Scope);
        false -> true
    end,
    _Tmac = case (al_truthy(Hasmac) andalso al_truthy(xae_has_trait_p(Expanded0))) of
        true -> xae_trait_chk_macros(Expanded0, xae_trait_macro_names(Expanded0, #{}));
        false -> true
    end,
    {values, Expanded1, Authcounts2} = case al_truthy(xae_has_defmacro_p(Expanded0)) of
        true ->
            {values, Wout, Wac} = xae_mac_run_waves_acc(
                Expanded0,
                (xae_mac_max_mg([Expanded0], 0) + 1),
                0,
                #{},
                Unqual,
                Privmap,
                Hasm,
                Authcounts
            ),
            {values, xae_norm_f64_lits(Wout), Wac};
        false -> {values, Expanded0, Authcounts}
    end,
    _Mscw = case (al_len(Scope) > 0) of
        true -> xae_mod_chk_scope_binds(Expanded1, Scope);
        false -> true
    end,
    Stripped = case (al_truthy(Hasm) orelse (al_len(Privmap) > 0)) of
        true -> xae_mh_strip_loop(Expanded1, nil);
        false -> Expanded1
    end,
    _Gcol = case (al_truthy(Hasm) orelse (al_len(Privmap) > 0)) of
        true -> xae_mod_chk_gen_collisions(Stripped, #{});
        false -> true
    end,
    _Tpd = xae_chk_top_progn_decls(Stripped, xae_top_def_names(Stripped, #{})),
    ExpandedPre = case (al_truthy(Hasm) orelse (al_len(Privmap) > 0)) of
        true -> xae_mod_enforce_privs_loop(Stripped, Privmap, true, Authcounts2, nil);
        false -> Expanded1
    end,
    _Pv1 = case al_truthy(Hasmac) of
        true -> xae_prevalidate(ExpandedPre);
        false -> true
    end,
    Expanded = case al_truthy(Hasmac) of
        true -> xae_t21a_desugar_forms(ExpandedPre);
        false -> ExpandedPre
    end,
    Smap1 = xae_t15_prescan_assocs(Expanded, xae_prescan_type_decls_loop(Expanded, xae_genv_structs(Genv))),
    _Smv = xae_smv_program(Expanded, Smap1),
    _Tchk = xae_validate_top_types(Expanded, Smap1),
    _T21h = xae_t21a_chk_helper_redefs(Expanded, Smap1),
    _T12 = xae_t12_static_program(Expanded, Smap1, Privmap),
    ExpandedT15 = xae_t15_static_and_rewrite(Expanded, Smap1),
    Smap1d = xae_xat_prescan_defs(ExpandedT15, Smap1),
    Ntr = xae_t21n_rewrite(ExpandedT15, Smap1),
    G1 = xae_genv_with_structs(
        Genv,
        case al_null(al_at(Ntr, 1)) of
            true -> Smap1d;
            false -> al_put(Smap1d, '__t21n_dflt', al_at(Ntr, 1))
        end
    ),
    EvalForms = case al_truthy(xae_genv_ctr(Genv)) of
        true -> xae_t12e_wr_program(al_at(Ntr, 0), Smap1);
        false -> al_at(Ntr, 0)
    end,
    G2 = case (al_at(Genv, 17) =:= 'check-maps') of
        true -> al_put(G1, 17, 'plain-maps');
        false -> G1
    end,
    {values, V, Ng} = xae_eval_forms_loop(xae_trait_order(EvalForms), G2, nil),
    Smap2 = xae_genv_structs(Ng),
    xae_impl_chk_pending(lists:reverse(al_map_get_or(Smap2, '__xat_pending_sup', nil)), Smap2),
    xae_t15_chk_pending(lists:reverse(al_map_get_or(Smap2, '__xat_t15_pending', nil)), Smap2),
    case ((not al_null(maps:get('__xat_any_gen', Smap2, nil))) orelse
        (not al_null(maps:get('__xat_any_trait', Smap2, nil)))) of
        true -> xae_xat_audit_program(ExpandedT15, Smap2);
        false -> true
    end,
    xae_t18b_audit_program(ExpandedT15, Smap2),
    {values, V, Ng}.

%% Builtin handler for xa-jit-call evaluating forms in a fresh isolated env and invoking only a newly defined user closure.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_b_xa_jit_call(Args, Genv) ->
    xae_arity3(Args, "xa-jit-call"),
    Forms = al_car(Args),
    FnName = xae_expect_str(al_car(al_cdr(Args)), "xa-jit-call"),
    CallArgs = al_nth(2, Args),
    xae_check_proper_list(Forms, "xa-jit-call"),
    xae_check_proper_list(CallArgs, "xa-jit-call"),
    JitEnv0 = xae_genv_with_nest_try(
        xae_genv_with_try_depth(xae_make_env(), xae_genv_try_depth(Genv)),
        xae_genv_nest_try(Genv)
    ),
    FnSym = al_sym(FnName),
    Bm0 = xae_genv_bindings(JitEnv0),
    PreVal = al_map_get_or(Bm0, FnSym, 'xae-ok-sentinel'),
    {values, _Res, JitEnv1} = xae_eval_program(Forms, JitEnv0),
    Bm1 = xae_genv_bindings(JitEnv1),
    case (not maps:is_key(FnSym, Bm1)) of
        true -> xae_raise(("Unknown user function in xa-jit-call: " ++ FnName));
        false ->
            Fn = maps:get(FnSym, Bm1, nil),
            case ((Fn =:= PreVal) orelse
                (not al_truthy(functionp(Fn))) orelse
                (not ((al_at(Fn(), 0) =:= 'xae-clo') orelse (al_at(Fn(), 0) =:= 'xae-raw-ctor')))) of
                true -> xae_raise(("Unknown user function in xa-jit-call: " ++ FnName));
                false ->
                    {values, Cres, _JitEnv2} = xae_apply_tail(Fn, CallArgs, JitEnv1),
                    xae_single(Cres)
            end
    end.

%% Builtin handler for sys-exec delegating stdin and argv validation to the host runtime so every error message
%% (Expected string, Expected pair, NUL byte, argv over 1048576 entries or 16 MiB) is byte-identical to the compiled
%% backends, which check stdin first; it also walks a long argv once instead of twice.
% !caps: !exec
xae_b_sys_exec(Args, Genv) ->
    xae_arity2(Args, "sys-exec"),
    sys_exec(al_car(Args), al_car(al_cdr(Args))).

%% Builtin handler for proc-spawn delegating argv validation to the host runtime so every error message (Expected pair,
%% Expected string, NUL byte, argv over 1048576 entries or 16 MiB) is byte-identical to the compiled backends.
% !caps: !exec
xae_b_proc_spawn(Args, Genv) ->
    proc_spawn(xae_arity1(Args, "proc-spawn")).

%% Builtin handler for proc-write delegating to the host runtime, which validates the handle before the data argument
%% exactly like the compiled backends (binary-safe string write, or nil to close the child's stdin).
% !caps: !exec
xae_b_proc_write(Args, Genv) ->
    xae_arity2(Args, "proc-write"),
    proc_write(al_car(Args), al_car(al_cdr(Args))).

%% Builtin handler for proc-read-line reading one dynamic newline-delimited line from child stdout.
% !caps: !exec
xae_b_proc_read_line(Args, Genv) ->
    H = xae_arity1(Args, "proc-read-line"),
    proc_read_line(H).

%% Builtin handler for proc-wait closing stdin, draining stdout to EOF, reaping the child, and returning normalized exit status.
% !caps: !exec
xae_b_proc_wait(Args, Genv) ->
    H = xae_arity1(Args, "proc-wait"),
    proc_wait(H).

%% Sequentially evaluates pmap over a proper list under the non-tail task barrier, preserving compiled error parity.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_pmap_loop(Fn, Xs, Genv, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, lists:reverse(Acc), Genv};
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> {values, V, Ng} = xae_apply_task_nt(Fn, [al_car(Xs)], Genv),
            xae_pmap_loop(Fn, al_cdr(Xs), Ng, al_cons(V, Acc));
            false -> xae_raise("Expected pair")
        end
    end.

%% Builtin handler for pmap: rejects a non-callable (or future) function, then, like compiled code, raises "Expected pair"
%% for anything but a proper list before any element runs.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_b_pmap(Args, Genv) ->
    xae_arity2(Args, "pmap"),
    Fn = al_car(Args),
    Xs = al_car(al_cdr(Args)),
    case ((not al_truthy(functionp(Fn))) orelse al_truthy(xae_futurep(Fn))) of
        true -> xae_raise("Not callable");
        false -> case (xae_proper_list_len_loop(Xs, 0) < 0) of
            true -> xae_raise("Expected pair");
            false -> xae_pmap_loop(Fn, Xs, Genv, nil)
        end
    end.

%% Builtin handler for force evaluating a future thunk under the task barrier and memoizing the result by future id.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_b_force(Args, Genv) ->
    F = xae_arity1(Args, "force"),
    case al_truthy(xae_futurep(F)) of
        true ->
            Desc = F(),
            Thunk = al_at(Desc, 1),
            Fid = al_vec_get_or(Desc, 2, -1),
            Fc = xae_genv_fcache(Genv),
            Cmap = al_cdr(Fc),
            case ((Fid >= 0) andalso maps:is_key(Fid, Cmap)) of
                true -> {values, maps:get(Fid, Cmap, nil), Genv};
                false ->
                    {values, V, Ng} = xae_apply_task(Thunk, nil, Genv),
                    Sv = xae_single(V),
                    Fc2 = xae_genv_fcache(Ng),
                    Ng2 = case (Fid >= 0) of
                        true -> xae_genv_with_fcache(Ng, al_cons(al_car(Fc2), al_put(al_cdr(Fc2), Fid, Sv)));
                        false -> Ng
                    end,
                    {values, Sv, Ng2}
            end;
        false -> xae_raise(("force expects future, got " ++ xae_format_sexp(F)))
    end.

%% Maps a callable across vector elements under the task barrier, returning a new immutable vector. Each element call
%% is non-tail (`xae-apply-task-nt`, like `pmap`): a typed callee's `-> T` checks its own element result, never the
%% enclosing definition's pending typed tail return (that is the result vector).
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_pmap_vec_loop(Fn, V, I, N, Genv, Acc) ->
    case (I >= N) of
        true -> {values, al_apply(vec, lists:reverse(Acc)), Genv};
        false ->
            {values, Val, Ng} = xae_apply_task_nt(Fn, [al_at(V, I)], Genv),
            xae_pmap_vec_loop(Fn, V, al_wrap((I + 1)), N, Ng, al_cons(Val, Acc))
    end.

%% Builtin handler for pmap-vec validating callable and boxed-vector arguments (rejecting raw structs for AOT parity) before task-isolated mapping.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_b_pmap_vec(Args, Genv) ->
    xae_arity2(Args, "pmap-vec"),
    Fn = al_car(Args),
    V = al_car(al_cdr(Args)),
    case ((not al_truthy(functionp(Fn))) orelse al_truthy(xae_futurep(Fn))) of
        true -> xae_raise("Not callable");
        false -> case (not al_truthy(xae_plain_vec_p(V))) of
            true -> xae_raise("Runtime type error");
            false -> xae_pmap_vec_loop(Fn, V, 0, al_len(V), Genv, nil)
        end
    end.

%% Evaluates one pfold element by applying fn then combine under the task barrier, both non-tail so a typed callee's
%% `-> T` checks its own result rather than joining the caller's pending typed tail return.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_pfold_step(Fn, Combine, El, Acc, Genv) ->
    {values, Mapped, Ng1} = xae_apply_task_nt(Fn, [El], Genv),
    {values, Nacc, Ng2} = xae_apply_task_nt(Combine, [Acc, Mapped], Ng1),
    {values, Nacc, Ng2}.

%% Folds a proper list left-to-right with xae-pfold-step under the task barrier.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_pfold_list_loop(Fn, Combine, Xs, Acc, Genv) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, Acc, Genv};
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> {values, Nacc, Ng} = xae_pfold_step(Fn, Combine, al_car(Xs), Acc, Genv),
            xae_pfold_list_loop(Fn, Combine, al_cdr(Xs), Nacc, Ng);
            false -> xae_raise("pfold expects proper list")
        end
    end.

%% Reads element i from a generic or packed typed vector (vec, i64, f64, f32, i32, u8) for pfold.
xae_pfold_elem(Coll, Kind, I) ->
    case Kind of
        vec -> al_at(Coll, I);
        i64 -> al_at(Coll, I);
        f64 -> al_at(Coll, I);
        f32 -> al_at(Coll, I);
        i32 -> al_at(Coll, I);
        _ -> al_at(Coll, I)
    end.

%% Folds a contiguous chunk [i, n) of an indexed collection using xae-pfold-step.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_pfold_idx_loop(Fn, Combine, Coll, Kind, I, N, Acc, Genv) ->
    case (I >= N) of
        true -> {values, Acc, Genv};
        false ->
            {values, Nacc, Ng} = xae_pfold_step(Fn, Combine, xae_pfold_elem(Coll, Kind, I), Acc, Genv),
            xae_pfold_idx_loop(Fn, Combine, Coll, Kind, al_wrap((I + 1)), N, Nacc, Ng)
    end.

%% Computes the chunk count floor(n/32) clamped to [1, 4096], matching the compiled runtime's pfold reduction tree.
xae_pfold_k(N) ->
    K = al_div(N, 32),
    case (K < 1) of
        true -> 1;
        false -> case (K > 4096) of
            true -> 4096;
            false -> K
        end
    end.

%% Reduces chunks independently from init and merges chunk totals with combine to mirror compiled pfold associativity.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_pfold_chunks(Fn, Combine, Init, Coll, Kind, N, K, J, Lo, Total, Genv) ->
    case (J >= K) of
        true -> {values, Total, Genv};
        false ->
            Hi = al_div(((J + 1) * N), K),
            {values, R, G1} = xae_pfold_idx_loop(Fn, Combine, Coll, Kind, Lo, Hi, Init, Genv),
            case (J == 0) of
                true -> xae_pfold_chunks(Fn, Combine, Init, Coll, Kind, N, K, (J + 1), Hi, R, G1);
                false ->
                    {values, Nt, G2} = xae_apply_task_nt(Combine, [Total, xae_single(R)], G1),
                    xae_pfold_chunks(Fn, Combine, Init, Coll, Kind, N, K, (J + 1), Hi, Nt, G2)
            end
    end.

%% Dispatches chunked pfold reduction over an indexed collection, returning init directly when empty.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_pfold_run(Fn, Combine, Init, Coll, Kind, N, Genv) ->
    case (N =< 0) of
        true -> {values, Init, Genv};
        false -> xae_pfold_chunks(Fn, Combine, Init, Coll, Kind, N, xae_pfold_k(N), 0, 0, nil, Genv)
    end.

%% Builtin handler for pfold validating callables and dispatching across vec, packed vectors, and proper lists; as in
%% compiled code an improper list raises "Expected pair" and any other collection "Runtime type error".
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_b_pfold(Args, Genv) ->
    xae_arity4(Args, "pfold"),
    Fn = al_car(Args),
    Combine = al_car(al_cdr(Args)),
    Init = al_nth(2, Args),
    Coll = al_nth(3, Args),
    case ((not al_truthy(functionp(Fn))) orelse al_truthy(xae_futurep(Fn))) of
        true -> xae_raise("Not callable");
        false -> case ((not al_truthy(functionp(Combine))) orelse al_truthy(xae_futurep(Combine))) of
            true -> xae_raise("Not callable");
            false -> case al_truthy(xae_raw_struct_p(Coll)) of
                true -> xae_raise("Runtime type error");
                false -> case al_truthy(xae_vecp(Coll)) of
                    true -> xae_pfold_run(Fn, Combine, Init, Coll, vec, al_len(Coll), Genv);
                    false -> case (is_tuple(Coll) andalso element(1, Coll) =:= al_vec) of
                        true -> xae_pfold_run(Fn, Combine, Init, Coll, i64, al_len(Coll), Genv);
                        false -> case (is_tuple(Coll) andalso element(1, Coll) =:= al_vec) of
                            true -> xae_pfold_run(Fn, Combine, Init, Coll, f32, al_len(Coll), Genv);
                            false -> case (is_tuple(Coll) andalso element(1, Coll) =:= al_vec) of
                                true -> xae_pfold_run(Fn, Combine, Init, Coll, i32, al_len(Coll), Genv);
                                false -> case (is_tuple(Coll) andalso element(1, Coll) =:= al_vec) of
                                    true -> xae_pfold_run(Fn, Combine, Init, Coll, u8, al_len(Coll), Genv);
                                    false -> case (is_tuple(Coll) andalso element(1, Coll) =:= al_vec) of
                                        true -> xae_pfold_run(Fn, Combine, Init, Coll, f64, al_len(Coll), Genv);
                                        false -> case ((Coll =:= nil orelse Coll =:= []) orelse (is_list(Coll) andalso Coll =/= [])) of
                                            true -> case (xae_proper_list_len_loop(Coll, 0) < 0) of
                                                true -> xae_raise("Expected pair");
                                                false -> xae_pfold_run(Fn, Combine, Init, al_apply(vec, Coll), vec, al_len(Coll), Genv)
                                            end;
                                            false -> xae_raise("Runtime type error")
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

%% Scan only after native-style fixnum checks (scanner positions are clamped, not bounds-checked).
xae_b_byte_scan(Args, Name, Op) ->
    xae_arity2(Args, Name),
    S = xae_expect_str(al_car(Args), Name),
    I = al_car(al_cdr(Args)),
    case (is_number(I) andalso al_truthy(xae_fix61p(I))) of
        true -> Op(S, I);
        false -> xae_raise("Index out of bounds")
    end.

%% Dispatch the ASCII-whitespace scanner with native offset errors.
xae_b_bytes_skip_ws(Args, Genv) ->
    xae_b_byte_scan(Args, "bytes-skip-ws", 'bytes-skip-ws').

%% Dispatch the atom-delimiter scanner with native offset errors.
xae_b_bytes_scan_atom(Args, Genv) ->
    xae_b_byte_scan(Args, "bytes-scan-atom", 'bytes-scan-atom').

%% Check both fixnum arguments before searching; a valid fixnum needle is masked to a byte.
xae_b_bytes_find_byte(Args, Genv) ->
    xae_arity3(Args, "bytes-find-byte"),
    S = xae_expect_str(al_car(Args), "bytes-find-byte"),
    I = al_car(al_cdr(Args)),
    B = al_nth(2, Args),
    case (is_number(I) andalso
        al_truthy(xae_fix61p(I)) andalso
        is_number(B) andalso
        al_truthy(xae_fix61p(B))) of
        true -> bytes_find_byte(S, I, B);
        false -> xae_raise("Index out of bounds")
    end.

%% Native checks in native order (a string, then a fixnum start; a negative start scans from 0), then the reference
%% scan below rather than the native kernel, so alien-eval parity independently checks the SIMD paths.
xae_b_bytes_find_html_special(Args, Genv) ->
    xae_arity2(Args, "bytes-find-html-special"),
    S = xae_expect_str(al_car(Args), "bytes-find-html-special"),
    I = al_car(al_cdr(Args)),
    case (is_number(I) andalso al_truthy(xae_fix61p(I))) of
        true ->
            xae_html_special_at(
                S,
                case (I < 0) of
                    true -> 0;
                    false -> I
                end,
                al_len(S)
            );
        false -> xae_raise("Index out of bounds")
    end.

%% Reference HTML special scan: the first index >= i of `"` (34), `&` (38), `'` (39), `<` (60) or `>` (62), else -1.
xae_html_special_at(S, I, N) ->
    case (I >= N) of
        true -> -1;
        false ->
            B = al_at(S, I),
            case ((B =:= 34) orelse (B =:= 38) orelse (B =:= 39) orelse (B =:= 60) orelse (B =:= 62)) of
                true -> I;
                false -> xae_html_special_at(S, al_wrap((I + 1)), N)
            end
    end.

%% Mirror the runtime's checked start offset and end-of-string sentinel.
xae_b_bytes_find_non_ascii(Args, Genv) ->
    xae_arity2(Args, "bytes-find-non-ascii"),
    S = xae_expect_str(al_car(Args), "bytes-find-non-ascii"),
    I = xae_expect_cidx(al_car(al_cdr(Args)), "bytes-find-non-ascii"),
    case ((I < 0) orelse (I > al_len(S))) of
        true -> xae_raise("Index out of bounds");
        false -> bytes_find_non_ascii(S, I)
    end.

%% Dispatch bounded scans after checking offsets with native fixnum semantics.
xae_b_bounded_scan(Args, Name, Mode) ->
    case (Mode =:= find) of
        true -> xae_arity4(Args, Name);
        false -> xae_arity3(Args, Name)
    end,
    B = case (Mode =:= find) of
        true -> xae_expect_cidx(al_nth(3, Args), Name);
        false -> 0
    end,
    S = xae_expect_str(al_car(Args), Name),
    I = xae_expect_cidx(al_car(al_cdr(Args)), Name),
    End = xae_expect_cidx(al_nth(2, Args), Name),
    case (Mode =:= find) of
        true -> bytes_find_byte_in(S, I, End, B);
        false -> case (Mode =:= special) of
            true -> bytes_find_json_special(S, I, End);
            false -> bytes_skip_json_ws(S, I, End)
        end
    end.

%% Builtin handler for slice: fixnum start/end (else out of bounds), then a string/slice source, then 0 <= start <= end <= len,
%% in compiled code's order.
xae_b_slice(Args, Genv) ->
    xae_arity3(Args, "slice"),
    Src = al_car(Args),
    St = xae_expect_cidx(al_car(al_cdr(Args)), "slice"),
    En = xae_expect_cidx(al_nth(2, Args), "slice"),
    N = case is_list(Src) of
        true -> al_len(Src);
        false -> case al_truthy(slicep(Src)) of
            true -> al_len(Src);
            false -> xae_raise("Expected string")
        end
    end,
    case ((St < 0) orelse (St > En) orelse (En > N)) of
        true -> xae_raise("Index out of bounds");
        false -> al_sub(Src, St, En)
    end.

%% Builtin handler for slice-eq comparing byte contents of any combination of strings and slices.
xae_b_slice_eq(Args, Genv) ->
    xae_arity2(Args, "slice-eq"),
    A = al_car(Args),
    B = al_car(al_cdr(Args)),
    case ((is_list(A) orelse al_truthy(slicep(A))) andalso (is_list(B) orelse al_truthy(slicep(B)))) of
        true -> slice_eq(A, B);
        false -> xae_raise("Expected string")
    end.

%% Checks that every map-from-pairs element is a cons pair ("Expected pair"); like compiled code, a non-list tail ends the walk.
xae_check_alist(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> true;
        false -> case al_pairp(al_car(Xs)) of
            true -> xae_check_alist(al_cdr(Xs));
            false -> xae_raise("Expected pair")
        end
    end.

%% Inserts key-value pairs from a validated alist into acc with raw-struct and NaN key equivalence (stopping on any non-pair tail).
% -spec xae_map_from_pairs_loop(any(), any(), boolean()) -> any().
xae_map_from_pairs_loop(Ps, Acc, Plain) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false ->
            P = al_car(Ps),
            xae_map_from_pairs_loop(al_cdr(Ps), xae_map_put_eq(Acc, al_car(P), al_cdr(P), Plain), Plain)
    end.

%% Builtin handler for map-from-pairs returning an empty map for non-list inputs and validating alists otherwise.
xae_b_map_from_pairs(Args, Genv) ->
    Ps = xae_arity1(Args, "map-from-pairs"),
    case ((Ps =:= nil orelse Ps =:= []) orelse (is_list(Ps) andalso Ps =/= [])) of
        true ->
            xae_check_alist(Ps),
            xae_map_from_pairs_loop(Ps, #{}, xae_genv_plain_maps_p(Genv));
        false -> #{}
    end.

%% Merges entries of host map b over acc with raw-struct and NaN key equivalence.
% -spec xae_map_merge_loop(map(), list(any()), any(), boolean()) -> any().
xae_map_merge_loop(B, Ks, Acc, Plain) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xae_map_merge_loop(B, al_cdr(Ks), xae_map_put_eq(Acc, K, maps:get(K, B, nil), Plain), Plain)
    end.

%% Merges a list of (key . val) NaN-key entries into acc without host map get lookups.
% -spec xae_map_merge_entries(list(any()), any(), boolean()) -> any().
xae_map_merge_entries(Entries, Acc, Plain) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> Acc;
        false ->
            E = al_car(Entries),
            xae_map_merge_entries(al_cdr(Entries), xae_map_put_eq(Acc, al_car(E), al_cdr(E), Plain), Plain)
    end.

%% Builtin handler for map-merge overlaying b's entries (including NaN-key entries) onto a.
xae_b_map_merge(Args, Genv) ->
    xae_arity2(Args, "map-merge"),
    A = xae_expect_map(al_car(Args), "map-merge"),
    B = xae_expect_map(al_car(al_cdr(Args)), "map-merge"),
    Bbase = case al_truthy(xae_nan_map_p(B)) of
        true -> xae_nan_map_base(B);
        false -> B
    end,
    Plain = xae_genv_plain_maps_p(Genv),
    Acc1 = xae_map_merge_loop(Bbase, maps:keys(Bbase), A, Plain),
    case al_truthy(xae_nan_map_p(B)) of
        true -> xae_map_merge_entries(xae_nan_map_entries(B), Acc1, Plain);
        false -> Acc1
    end.

%% Folds host-map entries `(fn acc k v)` over keys ks, threading updated global env.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_map_fold_keys(Fn, M, Ks, Acc, Genv) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> {values, Acc, Genv};
        false ->
            K = al_car(Ks),
            {values, Nacc, Ng} = xae_apply_nt(Fn, [Acc, K, maps:get(K, M, nil)], Genv),
            xae_map_fold_keys(Fn, M, al_cdr(Ks), xae_single(Nacc), Ng)
    end.

%% Folds a list of NaN-key `(k . v)` entries `(fn acc k v)`, threading updated global env.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_map_fold_entries(Fn, Entries, Acc, Genv) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> {values, Acc, Genv};
        false ->
            E = al_car(Entries),
            {values, Nacc, Ng} = xae_apply_nt(Fn, [Acc, al_car(E), al_cdr(E)], Genv),
            xae_map_fold_entries(Fn, al_cdr(Entries), xae_single(Nacc), Ng)
    end.

%% Builtin handler for unordered `(map-fold fn init m)` validating callable fn and map m, including NaN-key entries.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_b_map_fold(Args, Genv) ->
    xae_arity3(Args, "map-fold"),
    Fn = al_car(Args),
    Init = al_car(al_cdr(Args)),
    M = al_nth(2, Args),
    case ((not al_truthy(functionp(Fn))) orelse al_truthy(xae_futurep(Fn))) of
        true -> xae_raise("Not callable");
        false ->
            Mv = xae_expect_map(M, "map-fold"),
            Mbase = case al_truthy(xae_nan_map_p(Mv)) of
                true -> xae_nan_map_base(Mv);
                false -> Mv
            end,
            {values, Acc1, G1} = xae_map_fold_keys(Fn, Mbase, maps:keys(Mbase), Init, Genv),
            case al_truthy(xae_nan_map_p(Mv)) of
                true -> xae_map_fold_entries(Fn, xae_nan_map_entries(Mv), Acc1, G1);
                false -> {values, Acc1, G1}
            end
    end.

%% Validates a proper list of f64 or integer values for f64-vec-from-list.
xae_check_f64num_list(Xs, Who) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xae_expect_f64num(al_car(Xs), Who),
            xae_check_f64num_list(al_cdr(Xs), Who);
            false -> xae_raise("Expected pair")
        end
    end.

%% Validates that a builtin argument is a packed f64-vec.
xae_expect_f64vec(V, Name) ->
    case (is_tuple(V) andalso element(1, V) =:= al_vec) of
        true -> V;
        false -> xae_raise(("f64-vec operation expects an f64-vec, got " ++ xae_type_name(V)))
    end.

%% Builtin handler for f64-vec-from-list checking numeric list elements before constructing a packed f64-vec.
xae_b_f64_vec_from_list(Args, Genv) ->
    Xs = xae_arity1(Args, "f64-vec-from-list"),
    xae_check_f64num_list(Xs, "f64-vec-from-list"),
    al_vec(Xs).

%% Builtin handler for f64-vec-axpy verifying scalar f64 and matching vector lengths before computing a*x + y.
xae_b_f64_vec_axpy(Args, Genv) ->
    xae_arity3(Args, "f64-vec-axpy"),
    A = xae_expect_f64(al_car(Args), "f64-vec-axpy"),
    X = xae_expect_f64vec(al_car(al_cdr(Args)), "f64-vec-axpy"),
    Y = xae_expect_f64vec(al_car(al_cdr(al_cdr(Args))), "f64-vec-axpy"),
    case (not (al_len(X) =:= al_len(Y))) of
        true -> xae_raise("Index out of bounds");
        false -> f64_vec_axpy(A, X, Y)
    end.

%% Validates that a builtin argument is a packed i64-vec.
xae_expect_i64vec(V, Name) ->
    case (is_tuple(V) andalso element(1, V) =:= al_vec) of
        true -> V;
        false -> xae_raise(("i64-vec operation expects an i64-vec, got " ++ xae_type_name(V)))
    end.

%% Checks a packed i64 lane before calling the native builtin, preserving its integer error.
xae_expect_i64_elem(V) ->
    case al_truthy(xae_fix64p(V)) of
        true -> V;
        false -> xae_raise("Expected integer")
    end.

%% Validates a proper list of signed 64-bit integers for i64-vec-from-list.
xae_check_i64_list(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xae_expect_i64_elem(al_car(Xs)),
            xae_check_i64_list(al_cdr(Xs));
            false -> xae_raise("Expected pair")
        end
    end.

%% Builtin handler for i64-vec-make enforcing size 0..33554432 and a signed 64-bit fill value.
xae_b_i64_vec_make(Args, Genv) ->
    xae_arity2(Args, "i64-vec-make"),
    N = xae_expect_idx(al_car(Args), "i64-vec-make"),
    case ((N < 0) orelse (N > 33554432)) of
        true -> xae_raise("Vector size out of range (valid sizes are 0 to 33554432 elements)");
        false ->
            Fill = xae_expect_i64_elem(al_car(al_cdr(Args))),
            al_vec(lists:duplicate(N, Fill))
    end.

%% Builtin handler for i64-vec-from-list checking signed 64-bit elements before constructing a packed i64-vec.
xae_b_i64_vec_from_list(Args, Genv) ->
    Xs = xae_arity1(Args, "i64-vec-from-list"),
    xae_check_i64_list(Xs),
    al_vec(Xs).

%% Builtin handler for i64-vec-set supporting negative fixnum indices and signed 64-bit elements.
xae_b_i64_vec_set(Args, Genv) ->
    xae_arity3(Args, "i64-vec-set"),
    V = xae_expect_i64vec(al_car(Args), "i64-vec-set"),
    Idx = xae_expect_cidx(al_car(al_cdr(Args)), "i64-vec-set"),
    N = al_len(V),
    Ridx = case (Idx < 0) of
        true -> (Idx + N);
        false -> Idx
    end,
    case ((Ridx < 0) orelse (Ridx >= N)) of
        true -> xae_raise("Index out of bounds");
        false ->
            Val = xae_expect_i64_elem(al_nth(2, Args)),
            i64_vec_set(V, Ridx, Val)
    end.

%% Validates that a builtin argument is a packed f32-vec.
xae_expect_f32vec(V, Name) ->
    case (is_tuple(V) andalso element(1, V) =:= al_vec) of
        true -> V;
        false -> xae_raise(("f32-vec operation expects an f32-vec, got " ++ xae_type_name(V)))
    end.

%% Validates that a builtin argument is a packed i32-vec.
xae_expect_i32vec(V, Name) ->
    case (is_tuple(V) andalso element(1, V) =:= al_vec) of
        true -> V;
        false -> xae_raise(("i32-vec operation expects an i32-vec, got " ++ xae_type_name(V)))
    end.

%% Validates that a builtin argument is a packed u8-vec.
xae_expect_u8vec(V, Name) ->
    case (is_tuple(V) andalso element(1, V) =:= al_vec) of
        true -> V;
        false -> xae_raise(("u8-vec operation expects a u8-vec, got " ++ xae_type_name(V)))
    end.

%% Validates that a value is an integer within signed 32-bit range (-2^31..2^31-1).
xae_expect_i32(V, Name) ->
    N = xae_expect_int(V, Name),
    case ((N >= -2147483648) andalso (N =< 2147483647)) of
        true -> N;
        false -> xae_raise("i32 element out of range (expected -2147483648..2147483647)")
    end.

%% Validates that a value is an integer within unsigned byte range (0..255).
xae_expect_u8(V, Name) ->
    N = xae_expect_int(V, Name),
    case ((N >= 0) andalso (N =< 255)) of
        true -> N;
        false -> xae_raise("u8 element out of range (expected 0..255)")
    end.

%% Validates a proper list of i32 elements within the 134,217,724-element i32-vec cap.
xae_check_i32_list(Xs, Who, Cnt) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> case (Cnt >= 134217724) of
                true -> xae_raise((Who ++ ": list exceeds max i32-vec length"));
                false ->
                    xae_expect_i32(al_car(Xs), Who),
                    xae_check_i32_list(al_cdr(Xs), Who, (Cnt + 1))
            end;
            false -> xae_raise("Expected pair")
        end
    end.

%% Validates a proper list of u8 bytes within the 268,435,456-element u8-vec cap.
xae_check_u8_list(Xs, Who, Cnt) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> case (Cnt >= 268435456) of
                true -> xae_raise((Who ++ ": list exceeds max u8-vec length"));
                false ->
                    xae_expect_u8(al_car(Xs), Who),
                    xae_check_u8_list(al_cdr(Xs), Who, (Cnt + 1))
            end;
            false -> xae_raise("Expected pair")
        end
    end.

%% Validates a proper list of numeric f32 elements within the 134,217,724-element f32-vec cap.
xae_check_f32_list(Xs, Who, Cnt) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> case (Cnt >= 134217724) of
                true -> xae_raise((Who ++ ": list exceeds max f32-vec length"));
                false ->
                    xae_expect_f64num(al_car(Xs), Who),
                    xae_check_f32_list(al_cdr(Xs), Who, (Cnt + 1))
            end;
            false -> xae_raise("Expected pair")
        end
    end.

%% Builtin handler for f32-vec-make enforcing size 0..134217724 and numeric fill value.
xae_b_f32_vec_make(Args, Genv) ->
    xae_arity2(Args, "f32-vec-make"),
    N = xae_expect_idx(al_car(Args), "f32-vec-make"),
    case ((N < 0) orelse (N > 134217724)) of
        true -> xae_raise("Vector size out of range (valid sizes are 0 to 134217724 elements)");
        false ->
            Fill = xae_expect_f64num(al_car(al_cdr(Args)), "f32-vec-make"),
            al_vec(lists:duplicate(N, Fill))
    end.

%% Builtin handler for f32-vec-from-list checking list length and element types before building an f32-vec.
xae_b_f32_vec_from_list(Args, Genv) ->
    Xs = xae_arity1(Args, "f32-vec-from-list"),
    xae_check_f32_list(Xs, "f32-vec-from-list", 0),
    al_vec(Xs).

%% Builtin handler for i32-vec-make enforcing size 0..134217724 and signed 32-bit fill value.
xae_b_i32_vec_make(Args, Genv) ->
    xae_arity2(Args, "i32-vec-make"),
    N = xae_expect_idx(al_car(Args), "i32-vec-make"),
    case ((N < 0) orelse (N > 134217724)) of
        true -> xae_raise("Vector size out of range (valid sizes are 0 to 134217724 elements)");
        false ->
            Fill = xae_expect_i32(al_car(al_cdr(Args)), "i32-vec-make"),
            al_vec(lists:duplicate(N, Fill))
    end.

%% Builtin handler for i32-vec-from-list checking list length and i32 element range before building an i32-vec.
xae_b_i32_vec_from_list(Args, Genv) ->
    Xs = xae_arity1(Args, "i32-vec-from-list"),
    xae_check_i32_list(Xs, "i32-vec-from-list", 0),
    al_vec(Xs).

%% i32-vec-dot is exact (mathematical integer, BigInt when needed).
xae_i32_dot_loop(A, B, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> xae_i32_dot_loop(A, B, al_wrap((I + 1)), N, (Acc + (al_at(A, I) * al_at(B, I))))
    end.

%% Builtin handler for i32-vec-dot checking equal lengths and computing an exact arbitrary-precision dot product.
xae_b_i32_vec_dot(Args, Genv) ->
    xae_arity2(Args, "i32-vec-dot"),
    A = xae_expect_i32vec(al_car(Args), "i32-vec-dot"),
    B = xae_expect_i32vec(al_car(al_cdr(Args)), "i32-vec-dot"),
    case (not (al_len(A) =:= al_len(B))) of
        true -> xae_raise("Index out of bounds");
        false -> xae_i32_dot_loop(A, B, 0, al_len(A), 0)
    end.

%% Builtin handler for u8-vec-make enforcing size 0..268435456 and byte fill value in 0..255.
xae_b_u8_vec_make(Args, Genv) ->
    xae_arity2(Args, "u8-vec-make"),
    N = xae_expect_idx(al_car(Args), "u8-vec-make"),
    case ((N < 0) orelse (N > 268435456)) of
        true -> xae_raise("Vector size out of range (valid sizes are 0 to 268435456 elements)");
        false ->
            Fill = xae_expect_u8(al_car(al_cdr(Args)), "u8-vec-make"),
            al_vec(lists:duplicate(N, Fill))
    end.

%% Builtin handler for u8-vec-from-list checking list length and byte element range before building a u8-vec.
xae_b_u8_vec_from_list(Args, Genv) ->
    Xs = xae_arity1(Args, "u8-vec-from-list"),
    xae_check_u8_list(Xs, "u8-vec-from-list", 0),
    al_vec(Xs).

%% Copy string bytes with the same bounds and persistent semantics as compiled code.
xae_b_u8_vec_copy_str(Args, Genv) ->
    xae_arity3(Args, "u8-vec-copy-str"),
    V = xae_expect_u8vec(al_car(Args), "u8-vec-copy-str"),
    S = xae_expect_str(al_nth(2, Args), "u8-vec-copy-str"),
    I = xae_expect_cidx(al_car(al_cdr(Args)), "u8-vec-copy-str"),
    case ((I < 0) orelse (I > (al_len(V) - al_len(S)))) of
        true -> xae_raise("Index out of bounds");
        false -> u8_vec_copy_str(V, I, S)
    end.

%% Enforces an exact argument count for the wide byte-buffer builtins, returning args.
% -spec xae_arity_exact(any(), integer(), any()) -> any().
xae_arity_exact(Args, N, Name) ->
    Got = xae_proper_list_len_loop(Args, 0),
    case (Got =:= N) of
        true -> Args;
        false -> xae_raise_arity("function", N, Got)
    end.

%% True when a 2D rectangle (rows rows of w bytes, row r at off + r * st) fits a len-byte vector, by the compiled
%% runtime's rule: off <= len always, and with rows > 0 and w > 0 also w <= len - off and, compared by division so
%% no product can overflow, (rows - 1) * st <= len - off - w. All arguments are non-negative fixnums.
% -spec xae_span2d_ok(integer(), integer(), integer(), integer(), integer()) -> boolean().
xae_span2d_ok(Vlen, Off, St, W, Rows) ->
    case (Off > Vlen) of
        true -> nil;
        false -> case ((Rows == 0) orelse (W == 0)) of
            true -> true;
            false -> case (W > (Vlen - Off)) of
                true -> nil;
                false -> case ((Rows == 1) orelse (St == 0)) of
                    true -> true;
                    false -> ((Rows - 1) =< al_wrap(al_div(((Vlen - Off) - W), St)))
                end
            end
        end
    end.

%% Copy a string into rows of a u8-vec with the compiled checks and error order (u8-vec, string, fixnum offset,
%% stride and row count, all non-negative, rectangle inside the vector), then the native copy.
xae_b_u8_vec_copy_str_2d(Args, Genv) ->
    xae_arity_exact(Args, 5, "u8-vec-copy-str-2d"),
    V = xae_expect_u8vec(al_car(Args), "u8-vec-copy-str-2d"),
    S = xae_expect_str(al_nth(4, Args), "u8-vec-copy-str-2d"),
    Off = xae_expect_cidx(al_nth(1, Args), "u8-vec-copy-str-2d"),
    St = xae_expect_cidx(al_nth(2, Args), "u8-vec-copy-str-2d"),
    Rows = xae_expect_cidx(al_nth(3, Args), "u8-vec-copy-str-2d"),
    case ((Off < 0) orelse
        (St < 0) orelse
        (Rows < 0) orelse
        (not al_truthy(xae_span2d_ok(al_len(V), Off, St, al_len(S), Rows)))) of
        true -> xae_raise("Index out of bounds");
        false -> u8_vec_copy_str_2d(V, Off, St, Rows, S)
    end.

%% Blit a rectangle between u8-vecs with the compiled checks and error order (destination then source u8-vec, six
%% non-negative fixnum counts, both rectangles inside their vectors), then the native blit, which reads the source as
%% it was before the call even when it is the destination itself.
xae_b_u8_vec_blit_2d(Args, Genv) ->
    xae_arity_exact(Args, 8, "u8-vec-blit-2d"),
    D = xae_expect_u8vec(al_car(Args), "u8-vec-blit-2d"),
    S = xae_expect_u8vec(al_nth(3, Args), "u8-vec-blit-2d"),
    Doff = xae_expect_cidx(al_nth(1, Args), "u8-vec-blit-2d"),
    Dst = xae_expect_cidx(al_nth(2, Args), "u8-vec-blit-2d"),
    Soff = xae_expect_cidx(al_nth(4, Args), "u8-vec-blit-2d"),
    Sst = xae_expect_cidx(al_nth(5, Args), "u8-vec-blit-2d"),
    W = xae_expect_cidx(al_nth(6, Args), "u8-vec-blit-2d"),
    Rows = xae_expect_cidx(al_nth(7, Args), "u8-vec-blit-2d"),
    case ((Doff < 0) orelse
        (Dst < 0) orelse
        (Soff < 0) orelse
        (Sst < 0) orelse
        (W < 0) orelse
        (Rows < 0) orelse
        (not al_truthy(xae_span2d_ok(al_len(D), Doff, Dst, W, Rows))) orelse
        (not al_truthy(xae_span2d_ok(al_len(S), Soff, Sst, W, Rows)))) of
        true -> xae_raise("Index out of bounds");
        false -> u8_vec_blit_2d(D, Doff, Dst, S, Soff, Sst, W, Rows)
    end.

%% Builtin handler for u8-vec-find checking target byte range and start offset in 0..len before scanning.
xae_b_u8_vec_find(Args, Genv) ->
    xae_arity3(Args, "u8-vec-find"),
    V = xae_expect_u8vec(al_car(Args), "u8-vec-find"),
    B = xae_expect_u8(al_car(al_cdr(Args)), "u8-vec-find"),
    St = xae_expect_cidx(al_nth(2, Args), "u8-vec-find"),
    N = al_len(V),
    case ((St < 0) orelse (St > N)) of
        true -> xae_raise("Index out of bounds");
        false -> u8_vec_find(V, B, St)
    end.

%% Builtin handler for f64 converting an integer, f64, or numeric string into an IEEE-754 f64.
xae_b_f64(Args, Genv) ->
    V = xae_arity1(Args, "f64"),
    case (is_number(V) orelse is_float(V) orelse is_list(V)) of
        true -> al_f64(V);
        false -> xae_raise("Expected integer")
    end.

%% Validates that a builtin argument is a persistent vector (pvec), raising a nonl error matching AOT.
xae_expect_pvec(V, Name) ->
    case al_truthy(al_vecp(V)) of
        true -> V;
        false -> xae_raise_nonl((Name ++ ": expected pvec"))
    end.

%% Private stdlib twin of `pvecp` (reserved by the compiler; lib/result.aln calls it so user overrides cannot hijack it).
xae_b_xa_pvec_ok_p(Args, Genv) ->
    xae_b_pvecp(Args, Genv).

%% Private stdlib twin of `pvec-len` used by lib/result.aln (same checks and messages as the public builtin).
xae_b_xa_pvec_len(Args, Genv) ->
    xae_b_pvec_len(Args, Genv).

%% Private stdlib twin of `pvec-ref` used by lib/result.aln (same checks and messages as the public builtin).
xae_b_xa_pvec_ref(Args, Genv) ->
    xae_b_pvec_ref(Args, Genv).

%% Builds a persistent map from flat alternating key/value arguments, raising on odd argument counts.
% -spec xae_map_kv_loop(any(), any(), boolean()) -> any().
xae_map_kv_loop(Xs, Acc, Plain) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case al_null(al_cdr(Xs)) of
            true -> xae_raise("map expects even number of key/value arguments");
            false -> xae_map_kv_loop(
                al_cdr(al_cdr(Xs)),
                xae_map_put_eq(Acc, al_car(Xs), al_car(al_cdr(Xs)), Plain),
                Plain
            )
        end
    end.

%% Builtin handler for variadic (map k1 v1 ...) map construction.
xae_b_map(Args, Genv) ->
    xae_map_kv_loop(Args, #{}, xae_genv_plain_maps_p(Genv)).

%% Builtin handler for polymorphic len across nil, strings, vecs, packed vecs, maps, slices, pvecs, and lists.
xae_b_len(Args, Genv) ->
    X = xae_arity1(Args, "len"),
    case (X =:= nil orelse X =:= []) of
        true -> 0;
        false -> case is_list(X) of
            true -> al_len(X);
            false -> case al_truthy(xae_mapp(X)) of
                true -> xae_map_len_val(X);
                false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                    true -> al_len(xae_vec_unwrap(X));
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> al_len(X);
                        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                            true -> al_len(X);
                            false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                                true -> al_len(X);
                                false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                                    true -> al_len(X);
                                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                                        true -> al_len(X);
                                        false -> case al_truthy(slicep(X)) of
                                            true -> al_len(X);
                                            false -> case al_truthy(al_vecp(X)) of
                                                true -> al_len(X);
                                                false -> case (is_list(X) andalso X =/= []) of
                                                    true -> al_len(X);
                                                    false -> xae_raise(("len expects str, vec, map, slice, or list, got " ++ xae_type_name(X)))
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

%% Builtin handler for polymorphic at dispatching indexed access across vecs, packed vecs, pvecs, slices, strings, and lists.
xae_b_at(Args, Genv) ->
    xae_arity2(Args, "at"),
    Seq = al_car(Args),
    case al_truthy(xae_vecp(Seq)) of
        true -> xae_b_vec_ref(Args, Genv);
        false -> case (is_tuple(Seq) andalso element(1, Seq) =:= al_vec) of
            true -> xae_b_i64_vec_ref(Args, Genv);
            false -> case (is_tuple(Seq) andalso element(1, Seq) =:= al_vec) of
                true -> xae_b_f64_vec_ref(Args, Genv);
                false -> case (is_tuple(Seq) andalso element(1, Seq) =:= al_vec) of
                    true -> xae_b_f32_vec_ref(Args, Genv);
                    false -> case (is_tuple(Seq) andalso element(1, Seq) =:= al_vec) of
                        true -> xae_b_i32_vec_ref(Args, Genv);
                        false -> case (is_tuple(Seq) andalso element(1, Seq) =:= al_vec) of
                            true -> xae_b_u8_vec_ref(Args, Genv);
                            false -> case al_truthy(al_vecp(Seq)) of
                                true -> xae_b_pvec_ref(Args, Genv);
                                false -> case al_truthy(slicep(Seq)) of
                                    true -> xae_b_slice_ref(Args, Genv);
                                    false -> case is_list(Seq) of
                                        true -> xae_b_char_code_at(Args, Genv);
                                        false -> case ((is_list(Seq) andalso Seq =/= []) orelse (Seq =:= nil orelse Seq =:= [])) of
                                            true -> Idx = xae_expect_idx(al_car(al_cdr(Args)), "at"),
                                            case (Idx < 0) of
                                                true -> nil;
                                                false -> xae_nth_walk(Idx, Seq)
                                            end;
                                            false -> xae_raise(("at expects str, list, vec, typed vec, or slice, got " ++ xae_type_name(Seq)))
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

%% Builtin handler for polymorphic put dispatching functional update across maps, vecs, packed vecs, and pvecs.
xae_b_put(Args, Genv) ->
    xae_arity3(Args, "put"),
    Col = al_car(Args),
    case al_truthy(xae_mapp(Col)) of
        true -> xae_map_put_eq(Col, al_car(al_cdr(Args)), al_nth(2, Args), xae_genv_plain_maps_p(Genv));
        false -> case (is_tuple(Col) andalso element(1, Col) =:= al_vec) of
            true -> xae_b_vec_set(Args, Genv);
            false -> case (is_tuple(Col) andalso element(1, Col) =:= al_vec) of
                true -> xae_b_i64_vec_set(Args, Genv);
                false -> case (is_tuple(Col) andalso element(1, Col) =:= al_vec) of
                    true -> xae_b_f32_vec_set(Args, Genv);
                    false -> case (is_tuple(Col) andalso element(1, Col) =:= al_vec) of
                        true -> xae_b_i32_vec_set(Args, Genv);
                        false -> case (is_tuple(Col) andalso element(1, Col) =:= al_vec) of
                            true -> xae_b_u8_vec_set(Args, Genv);
                            false -> case al_truthy(al_vecp(Col)) of
                                true -> xae_b_pvec_set(Args, Genv);
                                false -> case (is_tuple(Col) andalso element(1, Col) =:= al_vec) of
                                    true -> xae_b_f64_vec_set(Args, Genv);
                                    false -> xae_raise(("put expects vec, typed vec, f64-vec, or map, got " ++ xae_type_name(Col)))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Builtin handler for polymorphic str converting atoms directly and falling back to xae-format-sexp for containers.
xae_b_str(Args, Genv) ->
    X = xae_arity1(Args, "str"),
    case is_list(X) of
        true -> X;
        false -> case (X =:= nil orelse X =:= []) of
            true -> "nil";
            false -> case (X =:= true) of
                true -> "t";
                false -> case is_atom(X) of
                    true -> al_str(X);
                    false -> case is_number(X) of
                        true -> al_str(X);
                        false -> case is_float(X) of
                            true -> al_str(X);
                            false -> case al_truthy(slicep(X)) of
                                true -> al_str(X);
                                false -> xae_format_sexp(X)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Builtin handler for sym interning a symbol from a symbol, string, or byte slice.
xae_b_sym(Args, Genv) ->
    X = xae_arity1(Args, "sym"),
    case is_atom(X) of
        true -> X;
        false -> case is_list(X) of
            true -> al_sym(X);
            false -> case al_truthy(slicep(X)) of
                true -> al_sym(X);
                false -> xae_raise(("sym expects str, sym, or slice, got " ++ xae_type_name(X)))
            end
        end
    end.

%% Builtin handler for int converting integers, f64s, or lenient decimal strings into integers.
xae_b_int(Args, Genv) ->
    X = xae_arity1(Args, "int"),
    case is_number(X) of
        true -> X;
        false -> case is_float(X) of
            true -> al_int(X);
            false -> case is_list(X) of
                true -> al_int(X);
                false -> xae_raise(("int expects integer, str, or f64, got " ++ xae_type_name(X)))
            end
        end
    end.

%% Builtin handler for byte aliasing 2-arg char-code-at string byte indexing.
xae_b_byte(Args, Genv) ->
    xae_arity2(Args, "byte"),
    xae_b_char_code_at(Args, Genv).

%% Builtin handler for 3-arg map-get-or / get-or returning the stored value (including nil) when present or default otherwise.
xae_b_map_get_or(Args, Genv) ->
    xae_arity3(Args, "map-get-or"),
    M = al_car(Args),
    K = al_car(al_cdr(Args)),
    Default = al_nth(2, Args),
    case (not al_truthy(xae_mapp(M))) of
        true -> xae_raise_nonl("map-get-or: expected map");
        false -> xae_map_get_eq(M, K, Default, xae_genv_plain_maps_p(Genv))
    end.

%% Builtin handler for 3-arg vec-get-or supporting negative indices and returning default when out of bounds.
xae_b_vec_get_or(Args, Genv) ->
    xae_arity3(Args, "vec-get-or"),
    V = al_car(Args),
    I = al_car(al_cdr(Args)),
    Default = al_nth(2, Args),
    case (not al_truthy(xae_vecp(V))) of
        true -> xae_raise_nonl("vec-get-or: expected vec");
        false -> case (not is_number(I)) of
            true -> xae_raise_nonl("vec-get-or: expected integer index");
            false -> al_vec_get_or(xae_vec_unwrap(V), I, Default)
        end
    end.

%% Builtin handler for 3-arg pvec-get-or supporting negative indices and returning default when out of bounds.
xae_b_pvec_get_or(Args, Genv) ->
    xae_arity3(Args, "pvec-get-or"),
    V = al_car(Args),
    I = al_car(al_cdr(Args)),
    Default = al_nth(2, Args),
    case (not al_truthy(al_vecp(V))) of
        true -> xae_raise_nonl("pvec-get-or: expected pvec");
        false -> case (not is_number(I)) of
            true -> xae_raise_nonl("pvec-get-or: expected integer index");
            false -> al_vec_get_or(V, I, Default)
        end
    end.

%% Builtin handler for 2-arg list-head-or returning car on pairs, default on nil, or raising on non-lists.
xae_b_list_head_or(Args, Genv) ->
    xae_arity2(Args, "list-head-or"),
    Xs = al_car(Args),
    Default = al_car(al_cdr(Args)),
    case (is_list(Xs) andalso Xs =/= []) of
        true -> al_car(Xs);
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> Default;
            false -> xae_raise_nonl("list-head-or: expected list")
        end
    end.

%% Probes once whether the host compiled runtime supports native nested xa-try (1 yes, -1 no).
% !caps: !try
xae_probe_native_nest_try() ->
    P = al_try(fun() -> al_try(fun() -> true end) end),
    case ((is_tuple(P) andalso element(1, P) =:= al_vec) andalso
        (al_at(P, 0) =:= ok) andalso
        al_vecp(al_at(P, 1)) andalso
        (al_at(al_at(P, 1), 0) =:= ok)) of
        true -> 1;
        false -> -1
    end.

%% (xa-try thunk) -> #(ok v) | #(err msg); catches evaluator errors and native
%% runtime errors alike (used for batch differential testing). Nestable both
%% before and after native nestable xa-try lands.
%% Translates native xa-try + catch-return envelopes into #(ok v) or #(err msg) with AOT newline parity and state restoration.
xae_try_unwrap(R, Genv) ->
    D0 = xae_genv_depth(Genv),
    C0 = xae_genv_chk(Genv),
    B0 = xae_genv_barrier(Genv),
    Td0 = xae_genv_try_depth(Genv),
    case (al_at(R, 0) =:= ok) of
        true ->
            Res = al_at(R, 1),
            case ((is_tuple(Res) andalso element(1, Res) =:= al_vec) andalso
                (al_len(Res) =:= 3) andalso
                (al_at(Res, 0) =:= 'xae-ok-sentinel')) of
                true -> {values, al_vec([ok, al_at(Res, 1)]), xae_genv_with_try_depth(
    xae_genv_with_barrier(xae_genv_with_chk(xae_genv_with_depth(al_at(Res, 2), D0), C0), B0),
    Td0
)};
                false -> case ((is_list(Res) andalso Res =/= []) andalso (al_car(Res) =:= 'xae-err-sentinel')) of
                    true -> {values, al_vec([
    err,
    case al_vecp(al_cdr(Res)) of
        true -> al_at(al_cdr(Res), 1);
        false -> (al_cdr(Res) ++ "\n")
    end
]), Genv};
                    false -> case ((is_tuple(Res) andalso element(1, Res) =:= al_vec) andalso
                        (al_len(Res) =:= 3) andalso
                        (al_at(Res, 0) =:= 'xae-ret-sentinel')) of
                        true -> {values, al_vec([err, "return-val outside catch-return\n"]), Genv};
                        false -> throw({al_return, Res})
                    end
                end
            end;
        false -> {values, R, Genv}
    end.

%% Builtin handler for nestable xa-try catching both evaluator-raised and native runtime errors into #(ok v) or #(err msg).
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_b_xa_try(Args, Genv) ->
    F = xae_arity1(Args, "xa-try"),
    case ((not al_truthy(functionp(F))) orelse al_truthy(xae_futurep(F))) of
        true -> xae_raise("xa-try expects a 0-arg function");
        false ->
            Td = xae_genv_try_depth(Genv),
            Nc0 = xae_genv_nest_try(Genv),
            Nc = case ((Td =:= 0) andalso (Nc0 =:= 0)) of
                true -> xae_probe_native_nest_try();
                false -> Nc0
            end,
            G0 = case (Nc =:= Nc0) of
                true -> Genv;
                false -> xae_genv_with_nest_try(Genv, Nc)
            end,
            Igenv = xae_genv_with_try_depth(xae_genv_with_barrier(G0, nil), al_wrap((Td + 1))),
            case ((Td > 0) andalso (not (Nc =:= 1))) of
                true ->
                    xae_try_unwrap(
                        al_vec([
                            ok,
                            try
                                {values, V, Ng} = xae_apply_nt(F, nil, Igenv),
                                al_vec(['xae-ok-sentinel', V, Ng])
                            catch
                                throw:{al_return, AlRv_1} -> AlRv_1
                            end
                        ]),
                        G0
                    );
                false ->
                    xae_try_unwrap(
                        al_try(fun() -> try
                                {values, V_1, Ng_1} = xae_apply_nt(F, nil, Igenv),
                                al_vec(['xae-ok-sentinel', V_1, Ng_1])
                            catch
                                throw:{al_return, AlRv_2} -> AlRv_2
                            end end),
                        G0
                    )
            end
    end.

al_toplevel() ->
    xae_def_b_cap('xae-b-sys-argv', "sys-argv", '!io', 'sys-argv'),
    xae_def_b_cap('xae-b-sys-stat', "sys-stat", '!fs-ro', 'sys-stat', str),
    xae_def_b_cap('xae-b-sys-lstat', "sys-lstat", '!fs-ro', 'sys-lstat', str),
    xae_def_b_cap('xae-b-sys-readlink', "sys-readlink", '!fs-ro', 'sys-readlink', str),
    xae_def_b_cap('xae-b-sys-getcwd', "sys-getcwd", '!fs-ro', 'sys-getcwd'),
    xae_def_b_cap('xae-b-sys-mkdir', "sys-mkdir", '!fs', 'sys-mkdir', str),
    xae_def_b_cap('xae-b-sys-rename', "sys-rename", '!fs', 'sys-rename', str, str),
    xae_def_b_cap('xae-b-sys-unlink', "sys-unlink", '!fs', 'sys-unlink', str),
    xae_def_b_cap('xae-b-sys-time-ns', "sys-time-ns", '!io', 'sys-time-ns'),
    xae_def_b_cap('xae-b-sys-wall-seconds', "sys-wall-seconds", '!io', 'sys-wall-seconds'),
    xae_def_b_cap('xae-b-sys-readdir', "sys-readdir", '!fs-ro', 'sys-readdir', str),
    xae_def_b('xae-b-futurep', "futurep", 'xae-futurep', any),
    xae_def_b_bytes_at('xae-b-bytes-i64-at', "bytes-i64-at", 8, 'bytes-i64-at'),
    xae_def_b('xae-b-slicep', "slicep", slicep, any),
    xae_def_b('xae-b-slice-len', "slice-len", len, slice),
    xae_def_b_ref('xae-b-slice-ref', "slice-ref", slice, cidx, len, at),
    xae_def_b('xae-b-slice-to-string', "slice-to-string", str, slice),
    xae_def_b('xae-b-slice-to-symbol', "slice-to-symbol", sym, slice),
    xae_def_b('xae-b-f64-vecp', "f64-vecp", 'f64-vecp', any),
    xae_def_b('xae-b-f64-vec-len', "f64-vec-len", 'f64-vec-len', f64vec),
    xae_def_b_ref('xae-b-f64-vec-ref', "f64-vec-ref", f64vec, cidx, 'f64-vec-len', 'f64-vec-ref'),
    xae_def_b_set(
        'xae-b-f64-vec-set',
        "f64-vec-set",
        f64vec,
        'f64num-f64',
        'f64-vec-len',
        'f64-vec-set'
    ),
    xae_def_b_veclen2('xae-b-f64-vec-dot', "f64-vec-dot", f64vec, 'f64-vec-len', 'f64-vec-dot'),
    xae_def_b_veclen2('xae-b-f64-vec-add', "f64-vec-add", f64vec, 'f64-vec-len', 'f64-vec-add'),
    xae_def_b_veclen2('xae-b-f64-vec-mul', "f64-vec-mul", f64vec, 'f64-vec-len', 'f64-vec-mul'),
    xae_def_b('xae-b-f64-vec-scale', "f64-vec-scale", 'f64-vec-scale', f64vec, f64),
    xae_def_b('xae-b-f64-vec-sum', "f64-vec-sum", 'f64-vec-sum', f64vec),
    xae_def_b('xae-b-i64-vecp', "i64-vecp", 'i64-vecp', any),
    xae_def_b('xae-b-i64-vec-len', "i64-vec-len", 'i64-vec-len', i64vec),
    xae_def_b_ref('xae-b-i64-vec-ref', "i64-vec-ref", i64vec, cidx, 'i64-vec-len', 'i64-vec-ref'),
    xae_def_b('xae-b-i64-vec-sum', "i64-vec-sum", 'i64-vec-sum', i64vec),
    xae_def_b('xae-b-f32-vecp', "f32-vecp", 'f32-vecp', any),
    xae_def_b('xae-b-f32-vec-len', "f32-vec-len", 'f32-vec-len', f32vec),
    xae_def_b_ref('xae-b-f32-vec-ref', "f32-vec-ref", f32vec, cidx, 'f32-vec-len', 'f32-vec-ref'),
    xae_def_b_set('xae-b-f32-vec-set', "f32-vec-set", f32vec, f64num, 'f32-vec-len', 'f32-vec-set'),
    xae_def_b_veclen2('xae-b-f32-vec-dot', "f32-vec-dot", f32vec, 'f32-vec-len', 'f32-vec-dot'),
    xae_def_b_veclen2('xae-b-f32-vec-add', "f32-vec-add", f32vec, 'f32-vec-len', 'f32-vec-add'),
    xae_def_b('xae-b-f32-vec-scale', "f32-vec-scale", 'f32-vec-scale', f32vec, f64num),
    xae_def_b('xae-b-f32-vec-sum', "f32-vec-sum", 'f32-vec-sum', f32vec),
    xae_def_b('xae-b-i32-vecp', "i32-vecp", 'i32-vecp', any),
    xae_def_b('xae-b-i32-vec-len', "i32-vec-len", 'i32-vec-len', i32vec),
    xae_def_b_ref('xae-b-i32-vec-ref', "i32-vec-ref", i32vec, cidx, 'i32-vec-len', 'i32-vec-ref'),
    xae_def_b_set('xae-b-i32-vec-set', "i32-vec-set", i32vec, i32, 'i32-vec-len', 'i32-vec-set'),
    xae_def_b_veclen2('xae-b-i32-vec-add', "i32-vec-add", i32vec, 'i32-vec-len', 'i32-vec-add'),
    xae_def_b('xae-b-i32-vec-sum', "i32-vec-sum", 'i32-vec-sum', i32vec),
    xae_def_b('xae-b-u8-vecp', "u8-vecp", 'u8-vecp', any),
    xae_def_b('xae-b-u8-vec-len', "u8-vec-len", 'u8-vec-len', u8vec),
    xae_def_b_ref('xae-b-u8-vec-ref', "u8-vec-ref", u8vec, cidx, 'u8-vec-len', 'u8-vec-ref'),
    xae_def_b_set('xae-b-u8-vec-set', "u8-vec-set", u8vec, u8, 'u8-vec-len', 'u8-vec-set'),
    xae_def_b('xae-b-u8-vec-sum', "u8-vec-sum", 'u8-vec-sum', u8vec),
    xae_def_b('xae-b-f64-to-int', "f64->int", 'f64->int', f64num),
    xae_def_b('xae-b-f64-to-str', "f64->str", 'f64->str', f64num),
    xae_def_b('xae-b-f64p', "f64p", f64p, any),
    xae_def_b('xae-b-f64-add', "f64+", 'f64+', f64num, f64num),
    xae_def_b('xae-b-f64-sub', "f64-", 'f64-', f64num, f64num),
    xae_def_b('xae-b-f64-mul', "f64*", 'f64*', f64num, f64num),
    xae_def_b('xae-b-f64-div', "f64/", 'f64/', f64num, f64num),
    xae_def_b('xae-b-f64sqrt', "f64sqrt", f64sqrt, f64num),
    xae_def_b('xae-b-f64-lt', "f64<", 'f64<', f64num, f64num),
    xae_def_b('xae-b-f64-gt', "f64>", 'f64>', f64num, f64num),
    xae_def_b('xae-b-f64-eq', "f64=", 'f64=', f64num, f64num),
    xae_def_b('xae-b-pvec-empty', "pvec-empty", 'pvec-empty'),
    xae_def_b('xae-b-pvecp', "pvecp", pvecp, any),
    xae_def_b('xae-b-pvec-len', "pvec-len", 'pvec-len', pvec),
    xae_def_b_ref('xae-b-pvec-ref', "pvec-ref", pvec, idx, 'pvec-len', 'pvec-ref'),
    xae_def_b_set('xae-b-pvec-set', "pvec-set", pvec, any, 'pvec-len', 'pvec-set'),
    xae_def_b('xae-b-pvec-push', "pvec-push", 'pvec-push', pvec, any).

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

al_int(X) when is_integer(X) -> X;
al_int(X) when is_float(X) -> trunc(X);
al_int(S) when is_list(S) ->
    case string:to_integer(string:trim(S, leading)) of
        {N, _} when is_integer(N) -> N;
        _ -> 0
    end.

al_f64(X) when is_float(X) -> X;
al_f64(X) when is_integer(X) ->
    try float(X)
    catch
        error:badarg -> case X < 0 of true -> al_neg_inf; false -> al_inf end;
        error:badarith -> case X < 0 of true -> al_neg_inf; false -> al_inf end
    end;
al_f64(S) when is_list(S) ->
    case string:to_float(S) of
        {F, _} when is_float(F) -> F;
        _ -> al_f64(al_int(S))
    end.

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

