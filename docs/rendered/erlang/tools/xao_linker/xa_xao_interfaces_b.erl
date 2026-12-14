% [Alien pure view (erlang) | 126 fns, 0 structs | 8 effectful]
-module(alien_mod).
-export([xal_xif_rec_seen_p/2, xal_xif_rec_items_ok_p/2, xal_xif_rec_push_types/2, xal_xif_valid_stub_p/2, xal_xif_parse_sig/1, xal_xif_parse_loop/7, xal_xif_parse/1, xal_xif_path/3, xal_prescan_delim_p/1, xal_prescan_atom_end/3, xal_iface_head_kw_p/1, xal_unit_may_have_iface_loop/5, xal_unit_may_have_iface_p/1, xal_xif_push_tok/2, xal_iface_hdr_loop/8, xal_iface_header_key/2, xal_xif_collect_loop_with/12, xal_xif_load_all/4, xal_xif_str_in_list/2, xal_xif_has_sib_idx/2, xal_xif_syms_hit_sib/4, xal_xif_last_slash/4, xal_xif_struct_ctor_name/1, xal_xif_find_ctor2_stub/2, xal_xif_one_field_hit_sib/5, xal_xif_sd_meta_needs_p/4, xal_xif_sd_needs_refine_loop/4, xal_xif_sd_needs_refine_p/3, xal_dbase_hash/4, xal_dbase_alloc/3, xal_dbase_meta_nb/1, xal_dbase_unit/4, xal_dbase_pins_loop/5, xal_dbase_pins/2, xal_xif_items_with_pins/2, xal_xif_with_pins/2, xal_xif_pin_for/2, xal_xif_refine_plan/18, xal_xif_tgen_retry_p/1, xal_xif_refine_load/4, xal_xif_refine_round/16, xal_xif_refine_fp/17, xal_xif_refine/13, xal_xif_meta_name_loop/5, xal_xif_meta_name/1, xal_xif_meta_dup_key/1, xal_xif_meta_dup_key_1/1, xal_xif_dup_kind_msg/1, xal_xif_dup_metas/4, xal_xif_trait_methods_of/2, xal_top_ord_names/4, xal_xif_add_owners/3, xal_xif_sig_names/2, xal_xif_owner_map/5, xal_xif_other_owner/2, xal_xif_trait_collide_unit/7, xal_xif_trait_collide_check_with/7, xal_xif_trait_collide_check/5, xal_xif_trait_collide_loop/8, xal_xif_any_trait_p/3, xal_macro_names_loop/2, xal_src_macro_names/1, xal_merge_owner_map/2, xal_parse_xme_meta/1, xal_prelude_macro_owners_loop/3, xal_prelude_macro_owners/3, xal_macro_owner_map/3, xal_xif_mod_exps_of/2, xal_imap_mod_exports/4, xal_pre_mod_entries/2, xal_prelude_mod_exports_loop/2, xal_prelude_mod_exports/2, xal_sym_names_lower/2, xal_str_prepend/2, xal_import_opts/4, xal_mod_import_names/3, xal_imported_descs/3, xal_xif_dup_check/5, xal_xif_index_trigs/3, xal_xif_index_sigs/4, xal_xif_index_loop/6, xal_xif_context/3, xal_stdlib_overrides/3, xal_stdlib_overrides_bin/5, xal_xif_seed_gmap/3, xal_xif_self_names/2, xal_xif_add_idxs/3, xal_xif_add_sig/4, xal_xif_add_sig_names/4, xal_xif_trig_idxs/2, xal_xif_scan_cands/7, xal_xif_scan_meta_trigs/6, xal_xif_scan_imports/7, xal_xif_meta_items/3, xal_xif_meta_items_one/2, xal_xif_sig_items/3, xal_xif_pairs/2, xal_xif_cars/2, xal_xif_sort_fx/1, xal_xif_syms_loop/2, xal_xif_syms_str_loop/2, xal_xif_meta_trig_syms/1, xal_xif_closure_seed/5, xal_xif_closure_idxs/5, xal_xif_closure_add/5, xal_xif_meta_closure/4, xal_xif_ustd_scan/5, xal_xif_ustd_items/2, xal_xif_mods_metas/3, xal_xif_impl_names_of/3, xal_xif_impl_names_loop/3, xal_xif_impl_names/3, xal_xif_names_bin/2, xal_xif_mods_for/5, xal_xif_mark_sig_names/3, xal_xif_union_keys/2, xal_xif_meta_text_for/5, xal_xif_meta_text_refine/5, xal_xif_text_for/5, xal_xif_text_of/3, xal_xif_drop_self/3, xal_collect_global_decls_h16/3]).

%% True when string `s` is in list `xs`.
% -spec xal_xif_rec_seen_p(string(), any()) -> boolean().
xal_xif_rec_seen_p(S, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= S) of
            true -> true;
            false -> xal_xif_rec_seen_p(S, al_cdr(Xs))
        end
    end.

%% Validates the items of one record form: fields, then an optional `&open [row]` tail, with no duplicate key.
% -spec xal_xif_rec_items_ok_p(any(), any()) -> boolean().
xal_xif_rec_items_ok_p(Items, Seen) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> true;
        false -> case (not (is_list(Items) andalso Items =/= [])) of
            true -> nil;
            false -> case (is_atom(al_car(Items)) andalso
                (not al_null(al_car(Items))) andalso
                (string:lowercase(al_str(al_car(Items))) =:= "&open")) of
                true -> (al_null(al_cdr(Items)) orelse
                    (al_pairp(al_cdr(Items)) andalso
                        al_null(al_cdr(al_cdr(Items))) andalso
                        is_atom(al_car(al_cdr(Items))) andalso
                        (not al_null(al_car(al_cdr(Items)))) andalso
                        (not (al_car(al_cdr(Items)) =:= true)) andalso
                        (not (al_at(al_str(al_car(al_cdr(Items))), 0) =:= 33)) andalso
                        (not al_truthy(xal_xif_rec_kw_p(al_car(al_cdr(Items)))))));
                false -> It = al_car(Items),
                case (is_list(It) andalso It =/= []) of
                    true ->
                        case al_truthy(xal_xif_proper_list_p(It)) of
                            true ->
                                case al_truthy(xal_xif_rec_kw_p(al_car(It))) of
                                    true ->
                                        case ((xal_list_len(It) =:= 2) orelse
                                            ((xal_list_len(It) =:= 3) andalso
                                                is_atom(al_nth(1, It)) andalso
                                                (not al_null(al_nth(1, It))) andalso
                                                (string:lowercase(al_str(al_nth(1, It))) =:= ":opt"))) of
                                            true ->
                                                case (not al_truthy(xal_xif_rec_seen_p(al_str(al_car(It)), Seen))) of
                                                    true ->
                                                        xal_xif_rec_items_ok_p(al_cdr(Items), al_cons(al_str(al_car(It)), Seen));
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
        end
    end.

%% Pushes the field types of a (validated) record form's items onto the walk stack, so nested records are checked.
xal_xif_rec_push_types(Items, Rem) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> Rem;
        false -> case (al_pairp(al_car(Items)) andalso al_pairp(al_cdr(al_car(Items)))) of
            true -> xal_xif_rec_push_types(
                al_cdr(Items),
                al_cons(case al_pairp(al_cdr(al_cdr(al_car(Items)))) of
                    true -> al_nth(2, al_car(Items));
                    false -> al_nth(1, al_car(Items))
                end, Rem)
            );
            false -> xal_xif_rec_push_types(al_cdr(Items), Rem)
        end
    end.

%% Validate that an unescaped XIF1 'S' stub parses as one plain or generic/effect-poly def/defun matching the declared name with proper parameter list.
% -spec xal_xif_valid_stub_p(string(), string()) -> boolean().
xal_xif_valid_stub_p(Name, Stub) ->
    xal_xif_valid_stub_ar_p(Name, -1, Stub).

%% S line body "name arity stub": returns (vec name arity stub-text) or nil
% -spec xal_xif_parse_sig(string()) -> any().
xal_xif_parse_sig(Body) ->
    N = al_len(Body),
    S1 = string_find(Body, " ", 0),
    case (S1 =< 0) of
        true -> nil;
        false ->
            S2 = string_find(Body, " ", al_wrap((S1 + 1))),
            case (S2 =< al_wrap((S1 + 1))) of
                true -> nil;
                false -> case (not al_truthy(xal_is_int_slice(Body, al_wrap((S1 + 1)), S2))) of
                    true -> nil;
                    false -> Nm = xal_unesc_slice(Body, 0, S1),
                    Stub = xal_xif_unesc_line(Body, al_wrap((S2 + 1)), N),
                    case ((Nm =:= nil orelse Nm =:= []) orelse (Stub =:= nil orelse Stub =:= [])) of
                        true -> nil;
                        false ->
                            {values, Ar, Ok} = xal_parse_int_slice(Body, al_wrap((S1 + 1)), S2),
                            case (al_truthy(Ok) andalso (Ar >= 0) andalso al_truthy(xal_xif_valid_stub_ar_p(Nm, Ar, Stub))) of
                                true -> al_vec([Nm, Ar, Stub]);
                                false -> nil
                            end
                    end
                end
            end
    end.

%% Parses interface text -> (values (vec trigs metas sigs) err). metas: sexp texts, sigs: (vec name ar stub) in order.
% -spec xal_xif_parse_loop(string(), integer(), integer(), boolean(), xal_strlist(), xal_strlist(), xal_veclist()) -> any().
xal_xif_parse_loop(Text, Pos, N, SeenT, Trigs, Metas, Sigs) ->
    case (Pos >= N) of
        true ->
            case (not al_truthy(xal_t18_iface_meta_ok_p(Metas))) of
                true -> {values, nil, "Malformed interface metadata line"};
                false -> case (not al_truthy(xal_t21_iface_ok_p(Metas, Sigs))) of
                    true -> {values, nil, "cross-unit interface of unit uses Wave-T21 records without the t21 marker"};
                    false -> {values, al_vec([Trigs, lists:reverse(Metas), lists:reverse(Sigs)]), nil}
                end
            end;
        false ->
            E = xal_xif_line_end(Text, Pos, N),
            Nxt = al_wrap((E + 1)),
            case (E =:= Pos) of
                true -> xal_xif_parse_loop(Text, Nxt, N, SeenT, Trigs, Metas, Sigs);
                false ->
                    C = al_at(Text, Pos),
                    case ((al_wrap((E - Pos)) > 1) andalso (al_at(Text, al_wrap((Pos + 1))) =:= 32)) of
                        true -> case (C =:= 84) of
                            true -> case al_truthy(SeenT) of
                                true -> {values, nil, "Duplicate interface trigger line"};
                                false ->
                                    {values, Ts, Terr} = xal_xif_split_sp(Text, al_wrap((Pos + 2)), E, al_wrap((Pos + 2)), nil),
                                    case al_truthy(Terr) of
                                        true -> {values, nil, Terr};
                                        false -> xal_xif_parse_loop(Text, Nxt, N, true, Ts, Metas, Sigs)
                                    end
                            end;
                            false -> case (C =:= 77) of
                                true -> M = xal_xif_unesc_line(Text, al_wrap((Pos + 2)), E),
                                case (al_truthy(M) andalso al_truthy(xal_xif_valid_meta_p(M))) of
                                    true -> xal_xif_parse_loop(Text, Nxt, N, SeenT, Trigs, al_cons(M, Metas), Sigs);
                                    false -> {values, nil, "Malformed interface metadata line"}
                                end;
                                false -> case (C =:= 83) of
                                    true -> Sg = xal_xif_parse_sig(al_sub(Text, al_wrap((Pos + 2)), E)),
                                    case al_truthy(Sg) of
                                        true -> xal_xif_parse_loop(Text, Nxt, N, SeenT, Trigs, Metas, al_cons(Sg, Sigs));
                                        false -> {values, nil, "Malformed interface signature line"}
                                    end;
                                    false -> {values, nil, "Unknown interface line"}
                                end
                            end
                        end;
                        false -> case ((C =:= 84) andalso (al_wrap((E - Pos)) =:= 1)) of
                            true -> case al_truthy(SeenT) of
                                true -> {values, nil, "Duplicate interface trigger line"};
                                false -> xal_xif_parse_loop(Text, Nxt, N, true, nil, Metas, Sigs)
                            end;
                            false -> {values, nil, "Unknown interface line"}
                        end
                    end
            end
    end.

%% Validate the 'XIF1\n' header and parse a cached module interface into triggers, metas, and typed signatures; the
%% W13-C shard (xa-xao-abi-entry-check) vets the interface's `abi-entry` records first.
% -spec xal_xif_parse(string()) -> any().
xal_xif_parse(Text) ->
    case (not al_truthy(string_eq_at(Text, 0, "XIF1\n"))) of
        true -> {values, nil, "Invalid interface header"};
        false -> case (not al_truthy(xa_xao_abi_entry_check(Text))) of
            true -> {values, nil, "Invalid interface abi-entry record"};
            false -> xal_xif_parse_loop(Text, 5, al_len(Text), nil, nil, nil, nil)
        end
    end.

%% Compute the content-addressed cache filename ('xif_<hash>.xif') for a unit's interface file.
% -spec xal_xif_path(string(), string(), string()) -> string().
xal_xif_path(CacheDir, CompKey, H16) ->
    xal_path_join(CacheDir, ("xif_" ++ xal_hash16_multi([CompKey, "xif5", H16]) ++ ".xif")).

%% Check whether a byte is a true parse-lisp delimiter (whitespace 9/10/13/32 or syntax delimiters).
% -spec xal_prescan_delim_p(integer()) -> boolean().
xal_prescan_delim_p(C) ->
    ((C =:= 32) orelse
        (C =:= 10) orelse
        (C =:= 9) orelse
        (C =:= 13) orelse
        (C =:= 40) orelse
        (C =:= 41) orelse
        (C =:= 59) orelse
        (C =:= 34) orelse
        (C =:= 39) orelse
        (C =:= 44) orelse
        (C =:= 96)).

%% Scan end index of an unescaped Lisp atom token starting at i, stopping on true parse-lisp delimiters, escapes, or non-WS control bytes.
% -spec xal_prescan_atom_end(string(), integer(), integer()) -> integer().
xal_prescan_atom_end(S, I, N) ->
    case (I >= N) of
        true -> I;
        false ->
            C = al_at(S, I),
            case (al_truthy(xal_prescan_delim_p(C)) orelse (C < 32) orelse (C =:= 124) orelse (C =:= 92)) of
                true -> I;
                false -> xal_prescan_atom_end(S, al_wrap((I + 1)), N)
            end
    end.

%% Test whether a top-level form head keyword requires XIF1 interface extraction.
% -spec xal_iface_head_kw_p(string()) -> boolean().
xal_iface_head_kw_p(Tok) ->
    ((Tok =:= "defmacro") orelse
        (Tok =:= "module") orelse
        (Tok =:= "struct") orelse
        (Tok =:= "defstruct") orelse
        (Tok =:= "newtype") orelse
        (Tok =:= "data") orelse
        (Tok =:= "trait") orelse
        (Tok =:= "impl") orelse
        (Tok =:= "type") orelse
        (Tok =:= "extern-c") orelse
        (Tok =:= "export-c")).

%% Conservatively scan source text to test whether xa-xao-iface could emit any non-empty triggers, metas, or sigs.
% -spec xal_unit_may_have_iface_loop(string(), integer(), integer(), integer(), integer()) -> boolean().
xal_unit_may_have_iface_loop(S, I, N, Depth, Hst) ->
    case (I >= N) of
        true -> (not (Depth =:= 0));
        false ->
            C = al_at(S, I),
            case ((C =:= 32) orelse (C =:= 10) orelse (C =:= 9) orelse (C =:= 13)) of
                true -> xal_unit_may_have_iface_loop(S, bytes_skip_ws(S, al_wrap((I + 1))), N, Depth, Hst);
                false -> case (C < 32) of
                    true -> true;
                    false -> case (C =:= 59) of
                        true -> Nl = bytes_find_byte(S, al_wrap((I + 1)), 10),
                        xal_unit_may_have_iface_loop(
                            S,
                            case (Nl < 0) of
                                true -> N;
                                false -> al_wrap((Nl + 1))
                            end,
                            N,
                            Depth,
                            Hst
                        );
                        false -> case (C =:= 34) of
                            true -> case ((Hst >= 1) andalso (Hst =< 4)) of
                                true -> true;
                                false ->
                                    xal_unit_may_have_iface_loop(
                                        S,
                                        xal_mac_skip_str(S, al_wrap((I + 1)), N),
                                        N,
                                        Depth,
                                        case ((Hst =:= 5) orelse (Hst =:= 6)) of
                                            true -> 0;
                                            false -> Hst
                                        end
                                    )
                            end;
                            false -> case (C =:= 124) of
                                true -> case ((Hst >= 1) andalso (Hst =< 6)) of
                                    true -> true;
                                    false ->
                                        Res = xal_mac_scan_bar(S, al_wrap((I + 1)), N, 0, true),
                                        case al_truthy(al_car(Res)) of
                                            true -> true;
                                            false -> xal_unit_may_have_iface_loop(S, al_cdr(Res), N, Depth, 0)
                                        end
                                end;
                                false -> case (C =:= 92) of
                                    true -> case ((Hst >= 1) andalso (Hst =< 6)) of
                                        true -> true;
                                        false -> xal_unit_may_have_iface_loop(S, bytes_scan_atom(S, al_wrap((I + 1))), N, Depth, 0)
                                    end;
                                    false -> case ((C =:= 39) orelse (C =:= 96) orelse (C =:= 44)) of
                                        true -> case ((Hst >= 1) andalso (Hst =< 4)) of
                                            true -> true;
                                            false -> xal_unit_may_have_iface_loop(S, al_wrap((I + 1)), N, Depth, 0)
                                        end;
                                        false -> case ((C =:= 35) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 40)) of
                                            true -> case ((Hst >= 1) andalso (Hst =< 4)) of
                                                true -> true;
                                                false -> xal_unit_may_have_iface_loop(S, al_wrap((I + 1)), N, Depth, 0)
                                            end;
                                            false -> case (C =:= 40) of
                                                true -> case (Depth =:= 0) of
                                                    true -> xal_unit_may_have_iface_loop(S, al_wrap((I + 1)), N, 1, 1);
                                                    false -> case (Hst =:= 1) of
                                                        true -> true;
                                                        false -> case (Hst =:= 2) of
                                                            true -> true;
                                                            false -> case (Hst =:= 3) of
                                                                true -> xal_unit_may_have_iface_loop(S, al_wrap((I + 1)), N, al_wrap((Depth + 1)), 4);
                                                                false -> case (Hst =:= 4) of
                                                                    true -> true;
                                                                    false -> case (Hst =:= 5) of
                                                                        true -> xal_unit_may_have_iface_loop(S, al_wrap((I + 1)), N, al_wrap((Depth + 1)), 6);
                                                                        false -> xal_unit_may_have_iface_loop(S, al_wrap((I + 1)), N, al_wrap((Depth + 1)), 0)
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end;
                                                false -> case (C =:= 41) of
                                                    true -> case (Depth =< 0) of
                                                        true -> true;
                                                        false -> case ((Depth =:= 2) andalso (Hst =:= 4)) of
                                                            true -> xal_unit_may_have_iface_loop(S, al_wrap((I + 1)), N, 1, 5);
                                                            false -> case (Depth =:= 1) of
                                                                true -> xal_unit_may_have_iface_loop(S, al_wrap((I + 1)), N, 0, 0);
                                                                false -> xal_unit_may_have_iface_loop(S, al_wrap((I + 1)), N, al_wrap((Depth - 1)), 0)
                                                            end
                                                        end
                                                    end;
                                                    false -> E = bytes_scan_atom(S, al_wrap((I + 1))),
                                                    case (((C =:= 100) orelse (C =:= 68)) andalso al_truthy(xal_mac_match_at_p(S, I, N))) of
                                                        true -> true;
                                                        false -> case ((al_wrap((E - I)) =:= 6) andalso
                                                            ((C =:= 118) orelse (C =:= 86)) andalso
                                                            (string:lowercase(al_sub(S, I, E)) =:= "values")) of
                                                            true -> true;
                                                            false -> case (Hst =:= 1) of
                                                                true -> Tok = string:lowercase(al_sub(S, I, E)),
                                                                case al_truthy(xal_iface_head_kw_p(Tok)) of
                                                                    true -> true;
                                                                    false -> case ((Tok =:= "def") orelse (Tok =:= "defun")) of
                                                                        true -> xal_unit_may_have_iface_loop(S, E, N, Depth, 2);
                                                                        false -> xal_unit_may_have_iface_loop(S, E, N, Depth, 0)
                                                                    end
                                                                end;
                                                                false -> case (Hst =:= 2) of
                                                                    true -> xal_unit_may_have_iface_loop(S, E, N, Depth, 3);
                                                                    false -> case (Hst =:= 3) of
                                                                        true -> case (string:lowercase(al_sub(S, I, E)) =:= "nil") of
                                                                            true -> xal_unit_may_have_iface_loop(S, E, N, Depth, 5);
                                                                            false -> true
                                                                        end;
                                                                        false -> case (Hst =:= 4) of
                                                                            true -> case (C =:= 33) of
                                                                                true -> true;
                                                                                false -> xal_unit_may_have_iface_loop(S, E, N, Depth, 4)
                                                                            end;
                                                                            false -> case (Hst =:= 5) of
                                                                                true -> case (((al_wrap((E - I)) =:= 2) andalso (C =:= 45) andalso (al_at(S, al_wrap((I + 1))) =:= 62)) orelse
                                                                                    ((C =:= 33) andalso (al_wrap((E - I)) >= 2))) of
                                                                                    true -> true;
                                                                                    false -> xal_unit_may_have_iface_loop(S, E, N, Depth, 0)
                                                                                end;
                                                                                false -> case (Hst =:= 6) of
                                                                                    true -> case ((C =:= 33) andalso (al_wrap((E - I)) >= 2)) of
                                                                                        true -> true;
                                                                                        false -> xal_unit_may_have_iface_loop(S, E, N, Depth, 0)
                                                                                    end;
                                                                                    false -> xal_unit_may_have_iface_loop(S, E, N, Depth, 0)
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

%% Conservative fast check deciding whether a unit's source may have a non-empty XIF1 interface.
% -spec xal_unit_may_have_iface_p(any()) -> boolean().
xal_unit_may_have_iface_p(Src) ->
    case (Src =:= nil orelse Src =:= []) of
        true -> true;
        false ->
            N = al_len(Src),
            xal_unit_may_have_iface_loop(Src, xal_skip_shebang(Src, N), N, 0, 0)
    end.

%% Append a length-prefixed token onto the XIF header fingerprint accumulator.
xal_xif_push_tok(Acc, Tok) ->
    [Tok | al_cons(bytes_u32(al_len(Tok)), Acc)].

%% Advance the interface header state at a list opener.
% local
% -spec xal_iface_hdr_open(string(), integer(), integer(), integer(), integer(), integer(), boolean(), list(string())) -> any().
xal_iface_hdr_open(S, I, N, Depth, Bdepth, Mode, MayIf, Acc) ->
    case (Depth =:= Bdepth) of
        true -> xal_iface_hdr_loop(S, al_wrap((I + 1)), N, al_wrap((Depth + 1)), Bdepth, 1, MayIf, Acc);
        false -> case ((Mode =:= 1) orelse (Mode =:= 3) orelse (Mode =:= 12) orelse (Mode =:= 13)) of
            true -> {values, nil, true};
            false -> case (Mode =:= 4) of
                true -> xal_iface_hdr_loop(
                    S,
                    al_wrap((I + 1)),
                    N,
                    al_wrap((Depth + 1)),
                    Bdepth,
                    12,
                    true,
                    xal_xif_push_tok(Acc, "(")
                );
                false -> case (Mode =:= 2) of
                    true -> xal_iface_hdr_loop(
                        S,
                        al_wrap((I + 1)),
                        N,
                        al_wrap((Depth + 1)),
                        Bdepth,
                        2,
                        MayIf,
                        xal_xif_push_tok(Acc, "(")
                    );
                    false -> case (Mode =:= 5) of
                        true -> xal_iface_hdr_loop(
                            S,
                            al_wrap((I + 1)),
                            N,
                            al_wrap((Depth + 1)),
                            Bdepth,
                            6,
                            MayIf,
                            xal_xif_push_tok(Acc, "(")
                        );
                        false -> case (Mode =:= 6) of
                            true -> xal_iface_hdr_loop(
                                S,
                                al_wrap((I + 1)),
                                N,
                                al_wrap((Depth + 1)),
                                Bdepth,
                                6,
                                true,
                                xal_xif_push_tok(Acc, "(")
                            );
                            false -> case ((Mode =:= 7) orelse (Mode =:= 10)) of
                                true -> xal_iface_hdr_loop(S, al_wrap((I + 1)), N, al_wrap((Depth + 1)), Bdepth, 11, MayIf, Acc);
                                false -> case ((Mode =:= 8) orelse (Mode =:= 9)) of
                                    true -> xal_iface_hdr_loop(
                                        S,
                                        al_wrap((I + 1)),
                                        N,
                                        al_wrap((Depth + 1)),
                                        Bdepth,
                                        9,
                                        true,
                                        xal_xif_push_tok(Acc, "(")
                                    );
                                    false -> xal_iface_hdr_loop(S, al_wrap((I + 1)), N, al_wrap((Depth + 1)), Bdepth, 0, MayIf, Acc)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Close a list and finalize completed module, type or capability header tokens.
% local
% -spec xal_iface_hdr_close(string(), integer(), integer(), integer(), integer(), integer(), boolean(), list(string())) -> any().
xal_iface_hdr_close(S, I, N, Depth, Bdepth, Mode, MayIf, Acc) ->
    case (Depth =< 0) of
        true -> {values, nil, true};
        false -> case ((Depth =:= 1) andalso (Bdepth =:= 1)) of
            true -> xal_iface_hdr_loop(S, al_wrap((I + 1)), N, 0, 0, 0, MayIf, xal_xif_push_tok(Acc, ")mod"));
            false -> case ((Mode =:= 1) orelse (Mode =:= 3) orelse (Mode =:= 4) orelse (Mode =:= 5) orelse (Mode =:= 8)) of
                true -> {values, nil, true};
                false -> case (Mode =:= 12) of
                    true -> Nd = al_wrap((Depth - 1)),
                    case (Nd =:= al_wrap((Bdepth + 1))) of
                        true -> xal_iface_hdr_loop(S, al_wrap((I + 1)), N, Nd, Bdepth, 5, true, xal_xif_push_tok(Acc, ")"));
                        false -> {values, nil, true}
                    end;
                    false -> case (Mode =:= 13) of
                        true -> Nd_1 = al_wrap((Depth - 1)),
                        case (Nd_1 =:= al_wrap((Bdepth + 1))) of
                            true -> xal_iface_hdr_loop(S, al_wrap((I + 1)), N, Nd_1, Bdepth, 0, true, xal_xif_push_tok(Acc, ")!cap"));
                            false -> {values, nil, true}
                        end;
                        false -> case (Mode =:= 2) of
                            true -> Nd_2 = al_wrap((Depth - 1)),
                            xal_iface_hdr_loop(
                                S,
                                al_wrap((I + 1)),
                                N,
                                Nd_2,
                                Bdepth,
                                case (Nd_2 =:= Bdepth) of
                                    true -> 0;
                                    false -> 2
                                end,
                                MayIf,
                                xal_xif_push_tok(Acc, ")")
                            );
                            false -> case (Mode =:= 6) of
                                true -> Nd_3 = al_wrap((Depth - 1)),
                                case (Nd_3 =:= al_wrap((Bdepth + 1))) of
                                    true -> xal_iface_hdr_loop(S, al_wrap((I + 1)), N, Nd_3, Bdepth, 7, MayIf, xal_xif_push_tok(Acc, ")"));
                                    false -> xal_iface_hdr_loop(S, al_wrap((I + 1)), N, Nd_3, Bdepth, 6, MayIf, xal_xif_push_tok(Acc, ")"))
                                end;
                                false -> case (Mode =:= 9) of
                                    true -> Nd_4 = al_wrap((Depth - 1)),
                                    case (Nd_4 =:= al_wrap((Bdepth + 1))) of
                                        true -> xal_iface_hdr_loop(S, al_wrap((I + 1)), N, Nd_4, Bdepth, 10, MayIf, xal_xif_push_tok(Acc, ")"));
                                        false -> xal_iface_hdr_loop(S, al_wrap((I + 1)), N, Nd_4, Bdepth, 9, MayIf, xal_xif_push_tok(Acc, ")"))
                                    end;
                                    false -> xal_iface_hdr_loop(S, al_wrap((I + 1)), N, al_wrap((Depth - 1)), Bdepth, 0, MayIf, Acc)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Record interface-relevant atoms, or give up the fast key when a token needs the full reader.
% local
% -spec xal_iface_hdr_atom(string(), integer(), integer(), integer(), integer(), integer(), boolean(), list(string()), integer()) -> any().
xal_iface_hdr_atom(S, I, N, Depth, Bdepth, Mode, MayIf, Acc, C) ->
    E = xal_prescan_atom_end(S, I, N),
    case ((E < N) andalso
        ((al_at(S, E) =:= 124) orelse
            (al_at(S, E) =:= 92) orelse
            ((al_at(S, E) < 32) andalso
                (not ((al_at(S, E) =:= 9) orelse (al_at(S, E) =:= 10) orelse (al_at(S, E) =:= 13)))))) of
        true -> {values, nil, true};
        false -> case (((C =:= 100) orelse (C =:= 68)) andalso al_truthy(xal_mac_match_at_p(S, I, N))) of
            true -> {values, nil, true};
            false -> case ((al_wrap((E - I)) =:= 6) andalso
                ((C =:= 118) orelse (C =:= 86)) andalso
                (string:lowercase(al_sub(S, I, E)) =:= "values")) of
                true -> {values, nil, true};
                false -> case (Depth =:= Bdepth) of
                    true -> xal_iface_hdr_loop(S, E, N, Depth, Bdepth, 0, MayIf, Acc);
                    false -> case (Mode =:= 1) of
                        true -> Tok = string:lowercase(al_sub(S, I, E)),
                        case (Tok =:= "defmacro") of
                            true -> {values, nil, true};
                            false -> case ((Tok =:= "struct") orelse
                                (Tok =:= "defstruct") orelse
                                (Tok =:= "newtype") orelse
                                (Tok =:= "data") orelse
                                (Tok =:= "type") orelse
                                (Tok =:= "export") orelse
                                (Tok =:= "import") orelse
                                (Tok =:= "extern-c") orelse
                                (Tok =:= "export-c") orelse
                                (Tok =:= "trait") orelse
                                (Tok =:= "impl")) of
                                true -> xal_iface_hdr_loop(
                                    S,
                                    E,
                                    N,
                                    Depth,
                                    Bdepth,
                                    2,
                                    true,
                                    xal_xif_push_tok(xal_xif_push_tok(Acc, "("), Tok)
                                );
                                false -> case (Tok =:= "module") of
                                    true -> case (Bdepth > 0) of
                                        true -> {values, nil, true};
                                        false ->
                                            xal_iface_hdr_loop(
                                                S,
                                                E,
                                                N,
                                                Depth,
                                                Bdepth,
                                                3,
                                                true,
                                                xal_xif_push_tok(xal_xif_push_tok(Acc, "("), Tok)
                                            )
                                    end;
                                    false -> case ((Tok =:= "def") orelse (Tok =:= "defun")) of
                                        true -> xal_iface_hdr_loop(
                                            S,
                                            E,
                                            N,
                                            Depth,
                                            Bdepth,
                                            4,
                                            MayIf,
                                            xal_xif_push_tok(xal_xif_push_tok(Acc, "("), "def")
                                        );
                                        false -> xal_iface_hdr_loop(S, E, N, Depth, Bdepth, 0, MayIf, Acc)
                                    end
                                end
                            end
                        end;
                        false -> case (Mode =:= 2) of
                            true -> xal_iface_hdr_loop(
                                S,
                                E,
                                N,
                                Depth,
                                Bdepth,
                                2,
                                MayIf,
                                xal_xif_push_tok(Acc, string:lowercase(al_sub(S, I, E)))
                            );
                            false -> case (Mode =:= 3) of
                                true -> xal_iface_hdr_loop(
                                    S,
                                    E,
                                    N,
                                    Depth,
                                    1,
                                    0,
                                    true,
                                    xal_xif_push_tok(Acc, string:lowercase(al_sub(S, I, E)))
                                );
                                false -> case (Mode =:= 4) of
                                    true -> xal_iface_hdr_loop(
                                        S,
                                        E,
                                        N,
                                        Depth,
                                        Bdepth,
                                        5,
                                        MayIf,
                                        xal_xif_push_tok(Acc, string:lowercase(al_sub(S, I, E)))
                                    );
                                    false -> case (Mode =:= 5) of
                                        true -> Tok_1 = string:lowercase(al_sub(S, I, E)),
                                        case (Tok_1 =:= "nil") of
                                            true -> xal_iface_hdr_loop(S, E, N, Depth, Bdepth, 7, MayIf, xal_xif_push_tok(Acc, "nil"));
                                            false -> {values, nil, true}
                                        end;
                                        false -> case (Mode =:= 6) of
                                            true -> Ptok = string:lowercase(al_sub(S, I, E)),
                                            xal_iface_hdr_loop(
                                                S,
                                                E,
                                                N,
                                                Depth,
                                                Bdepth,
                                                6,
                                                case MayIf of
                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                    _ ->
                                                        ((C =:= 33) orelse (Ptok =:= "&rest"))
                                                end,
                                                xal_xif_push_tok(Acc, Ptok)
                                            );
                                            false -> case (Mode =:= 7) of
                                                true -> case ((al_wrap((E - I)) =:= 2) andalso (C =:= 45) andalso (al_at(S, al_wrap((I + 1))) =:= 62)) of
                                                    true -> xal_iface_hdr_loop(S, E, N, Depth, Bdepth, 8, true, xal_xif_push_tok(Acc, "->"));
                                                    false -> case ((C =:= 33) andalso (al_wrap((E - I)) >= 2)) of
                                                        true -> xal_iface_hdr_loop(
                                                            S,
                                                            E,
                                                            N,
                                                            Depth,
                                                            Bdepth,
                                                            0,
                                                            true,
                                                            xal_xif_push_tok(Acc, ("!cap:" ++ string:lowercase(al_sub(S, I, E))))
                                                        );
                                                        false -> xal_iface_hdr_loop(S, E, N, Depth, Bdepth, 0, MayIf, Acc)
                                                    end
                                                end;
                                                false -> case (Mode =:= 8) of
                                                    true -> xal_iface_hdr_loop(
                                                        S,
                                                        E,
                                                        N,
                                                        Depth,
                                                        Bdepth,
                                                        10,
                                                        true,
                                                        xal_xif_push_tok(Acc, string:lowercase(al_sub(S, I, E)))
                                                    );
                                                    false -> case (Mode =:= 9) of
                                                        true -> xal_iface_hdr_loop(
                                                            S,
                                                            E,
                                                            N,
                                                            Depth,
                                                            Bdepth,
                                                            9,
                                                            true,
                                                            xal_xif_push_tok(Acc, string:lowercase(al_sub(S, I, E)))
                                                        );
                                                        false -> case (Mode =:= 10) of
                                                            true -> case ((C =:= 33) andalso (al_wrap((E - I)) >= 2)) of
                                                                true ->
                                                                    xal_iface_hdr_loop(
                                                                        S,
                                                                        E,
                                                                        N,
                                                                        Depth,
                                                                        Bdepth,
                                                                        0,
                                                                        true,
                                                                        xal_xif_push_tok(Acc, ("!cap:" ++ string:lowercase(al_sub(S, I, E))))
                                                                    );
                                                                false -> xal_iface_hdr_loop(S, E, N, Depth, Bdepth, 0, MayIf, Acc)
                                                            end;
                                                            false -> case (Mode =:= 11) of
                                                                true -> case ((C =:= 33) andalso (al_wrap((E - I)) >= 2)) of
                                                                    true ->
                                                                        xal_iface_hdr_loop(
                                                                            S,
                                                                            E,
                                                                            N,
                                                                            Depth,
                                                                            Bdepth,
                                                                            13,
                                                                            true,
                                                                            xal_xif_push_tok(xal_xif_push_tok(Acc, "(!cap"), string:lowercase(al_sub(S, I, E)))
                                                                        );
                                                                    false -> xal_iface_hdr_loop(S, E, N, Depth, Bdepth, 0, MayIf, Acc)
                                                                end;
                                                                false -> case (Mode =:= 12) of
                                                                    true -> xal_iface_hdr_loop(
                                                                        S,
                                                                        E,
                                                                        N,
                                                                        Depth,
                                                                        Bdepth,
                                                                        12,
                                                                        true,
                                                                        xal_xif_push_tok(Acc, string:lowercase(al_sub(S, I, E)))
                                                                    );
                                                                    false -> case (Mode =:= 13) of
                                                                        true -> xal_iface_hdr_loop(
                                                                            S,
                                                                            E,
                                                                            N,
                                                                            Depth,
                                                                            Bdepth,
                                                                            13,
                                                                            true,
                                                                            xal_xif_push_tok(Acc, string:lowercase(al_sub(S, I, E)))
                                                                        );
                                                                        false -> xal_iface_hdr_loop(S, E, N, Depth, Bdepth, 0, MayIf, Acc)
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

%% Single-pass conservative scanner hashing only XIF-relevant forms (struct/defstruct/data/type/module/export/import + def/defun headers & caps),
%% skipping function bodies and comments while failing closed to full-h16 on defmacro, |...|, escapes, control bytes, or unusual syntax.
%% A bare `&rest` parameter marker counts as interface, even with no typed parameter and no return type: the
%% marker is what tells a dependent unit to pack its call sites, so a unit that gains or loses one must
%% produce a different header key instead of being written off as interface-free.
%% Modes: 0=skip body, 1=form head at bdepth+1, 2=record full decl form, 3=module name, 4=def header start, 5=def params start,
%% 6=def params body, 7=after def params (expect -> or !cap or skip), 8=return-type start, 9=return-type list body,
%% 10=after return-type (expect !cap or skip), 11=tentative cap list start, 12=generic def header body, 13=cap list body.
xal_iface_hdr_loop(S, I, N, Depth, Bdepth, Mode, MayIf, Acc) ->
    case (I >= N) of
        true ->
            case ((Depth =:= 0) andalso (Bdepth =:= 0)) of
                true ->
                    {values, case al_truthy(MayIf) of
    true -> xal_hash16(bytes_concat(lists:reverse(Acc)));
    false -> ""
end, MayIf};
                false -> {values, nil, true}
            end;
        false ->
            C = al_at(S, I),
            case ((C =:= 32) orelse (C =:= 10) orelse (C =:= 9) orelse (C =:= 13)) of
                true -> xal_iface_hdr_loop(S, bytes_skip_ws(S, al_wrap((I + 1))), N, Depth, Bdepth, Mode, MayIf, Acc);
                false -> case (C < 32) of
                    true -> {values, nil, true};
                    false -> case (C =:= 59) of
                        true -> Nl = bytes_find_byte(S, al_wrap((I + 1)), 10),
                        xal_iface_hdr_loop(
                            S,
                            case (Nl < 0) of
                                true -> N;
                                false -> al_wrap((Nl + 1))
                            end,
                            N,
                            Depth,
                            Bdepth,
                            Mode,
                            MayIf,
                            Acc
                        );
                        false -> case ((C =:= 124) orelse (C =:= 92)) of
                            true -> {values, nil, true};
                            false -> case (C =:= 34) of
                                true -> Ni = xal_mac_skip_str(S, al_wrap((I + 1)), N),
                                case (Depth =:= Bdepth) of
                                    true -> {values, nil, true};
                                    false -> case ((Mode =:= 1) orelse
                                        (Mode =:= 3) orelse
                                        (Mode =:= 4) orelse
                                        (Mode =:= 5) orelse
                                        (Mode =:= 12) orelse
                                        (Mode =:= 13)) of
                                        true -> {values, nil, true};
                                        false -> case ((Mode =:= 2) orelse (Mode =:= 6) orelse (Mode =:= 9)) of
                                            true -> xal_iface_hdr_loop(S, Ni, N, Depth, Bdepth, Mode, MayIf, xal_xif_push_tok(Acc, al_sub(S, I, Ni)));
                                            false -> case (Mode =:= 8) of
                                                true -> xal_iface_hdr_loop(S, Ni, N, Depth, Bdepth, 10, true, xal_xif_push_tok(Acc, al_sub(S, I, Ni)));
                                                false -> xal_iface_hdr_loop(S, Ni, N, Depth, Bdepth, 0, MayIf, Acc)
                                            end
                                        end
                                    end
                                end;
                                false -> case ((C =:= 39) orelse (C =:= 96) orelse (C =:= 44)) of
                                    true -> case (Depth =:= Bdepth) of
                                        true -> {values, nil, true};
                                        false -> case ((Mode =:= 1) orelse
                                            (Mode =:= 3) orelse
                                            (Mode =:= 4) orelse
                                            (Mode =:= 5) orelse
                                            (Mode =:= 8) orelse
                                            (Mode =:= 12) orelse
                                            (Mode =:= 13)) of
                                            true -> {values, nil, true};
                                            false -> case ((Mode =:= 2) orelse (Mode =:= 6) orelse (Mode =:= 9)) of
                                                true -> Ni_1 = case ((C =:= 44) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 64)) of
                                                    true -> al_wrap((I + 2));
                                                    false -> al_wrap((I + 1))
                                                end,
                                                xal_iface_hdr_loop(
                                                    S,
                                                    Ni_1,
                                                    N,
                                                    Depth,
                                                    Bdepth,
                                                    Mode,
                                                    MayIf,
                                                    xal_xif_push_tok(Acc, al_sub(S, I, Ni_1))
                                                );
                                                false -> xal_iface_hdr_loop(S, al_wrap((I + 1)), N, Depth, Bdepth, 0, MayIf, Acc)
                                            end
                                        end
                                    end;
                                    false -> case ((C =:= 35) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 40)) of
                                        true -> case ((Depth =:= Bdepth) orelse
                                            (Mode =:= 1) orelse
                                            (Mode =:= 2) orelse
                                            (Mode =:= 3) orelse
                                            (Mode =:= 4) orelse
                                            (Mode =:= 5) orelse
                                            (Mode =:= 6) orelse
                                            (Mode =:= 8) orelse
                                            (Mode =:= 9) orelse
                                            (Mode =:= 12) orelse
                                            (Mode =:= 13)) of
                                            true -> {values, nil, true};
                                            false -> xal_iface_hdr_loop(S, al_wrap((I + 1)), N, Depth, Bdepth, 0, MayIf, Acc)
                                        end;
                                        false -> case (C =:= 40) of
                                            true -> xal_iface_hdr_open(S, I, N, Depth, Bdepth, Mode, MayIf, Acc);
                                            false -> case (C =:= 41) of
                                                true -> xal_iface_hdr_close(S, I, N, Depth, Bdepth, Mode, MayIf, Acc);
                                                false -> xal_iface_hdr_atom(S, I, N, Depth, Bdepth, Mode, MayIf, Acc, C)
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

%% Compute a conservative XIF1 header cache key (falling back to full-h16 on defmacro/escapes) plus may-have-iface flag.
xal_iface_header_key(Src, FullH16) ->
    case (Src =:= nil orelse Src =:= []) of
        true -> {values, FullH16, true};
        false ->
            N = al_len(Src),
            {values, HdrH16, MayIf} = xal_iface_hdr_loop(Src, xal_skip_shebang(Src, N), N, 0, 0, 0, nil, nil),
            case (not al_truthy(MayIf)) of
                true -> {values, "", nil};
                false -> case (HdrH16 =:= nil orelse HdrH16 =:= []) of
                    true -> {values, FullH16, true};
                    false -> {values, HdrH16, true}
                end
            end
    end.

%% Probe HMAC-authenticated .xif interface files (using header-key to skip body-only edits and keeping hit bytes) and enqueue 'iface' jobs for misses.
% !caps: (!fs-ro !try)
xal_xif_collect_loop_with(OrigPaths, Paths, Hashes, Sizes, Idx, CompKey, CacheDir, CompilerBin, Secret, SrcMap, JobsRev, OutRev) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> {values, lists:reverse(JobsRev), lists:reverse(OutRev)};
        false ->
            P = al_car(Paths),
            H16 = al_car(Hashes),
            CachedSrc = case al_truthy(SrcMap) of
                true -> maps:get(Idx, SrcMap, nil);
                false -> nil
            end,
            Src = case CachedSrc of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xal_read_matching_source(P, H16)
            end,
            {values, XifKey, MayIf} = xal_iface_header_key(Src, H16),
            case ((not (Src =:= nil orelse Src =:= [])) andalso (not al_truthy(MayIf))) of
                true ->
                    xal_xif_collect_loop_with(
                        al_cdr(OrigPaths),
                        al_cdr(Paths),
                        al_cdr(Hashes),
                        al_cdr(Sizes),
                        al_wrap((Idx + 1)),
                        CompKey,
                        CacheDir,
                        CompilerBin,
                        Secret,
                        SrcMap,
                        JobsRev,
                        al_cons(nil, OutRev)
                    );
                false ->
                    Xp = xal_xif_path(CacheDir, CompKey, XifKey),
                    Txt = xal_read_authentic(Secret, Xp),
                    case al_truthy(Txt) of
                        true ->
                            xal_xif_collect_loop_with(
                                al_cdr(OrigPaths),
                                al_cdr(Paths),
                                al_cdr(Hashes),
                                al_cdr(Sizes),
                                al_wrap((Idx + 1)),
                                CompKey,
                                CacheDir,
                                CompilerBin,
                                Secret,
                                SrcMap,
                                JobsRev,
                                al_cons(al_cons(hit, Txt), OutRev)
                            );
                        false ->
                            Job = al_vec([
                                iface,
                                CompilerBin,
                                P,
                                nil,
                                al_vec([CacheDir, Idx, H16, al_car(OrigPaths)]),
                                Xp,
                                al_car(Sizes),
                                Secret
                            ]),
                            xal_xif_collect_loop_with(
                                al_cdr(OrigPaths),
                                al_cdr(Paths),
                                al_cdr(Hashes),
                                al_cdr(Sizes),
                                al_wrap((Idx + 1)),
                                CompKey,
                                CacheDir,
                                CompilerBin,
                                Secret,
                                SrcMap,
                                al_cons(Job, JobsRev),
                                al_cons(al_cons(miss, Xp), OutRev)
                            )
                    end
            end
    end.

%% Authenticate and parse every unit's .xif interface file (reusing already-authenticated hit bytes) into an index->interface map.
% !caps: (!fs-ro !try)
xal_xif_load_all(Xps, Secret, Idx, Acc) ->
    case (Xps =:= nil orelse Xps =:= []) of
        true -> {values, Acc, nil};
        false ->
            Xp = al_car(Xps),
            case (Xp =:= nil orelse Xp =:= []) of
                true -> xal_xif_load_all(al_cdr(Xps), Secret, al_wrap((Idx + 1)), al_put(Acc, Idx, al_vec([nil, nil, nil])));
                false -> case ((is_list(Xp) andalso Xp =/= []) andalso (al_car(Xp) =:= hit)) of
                    true -> {values, Rec, Perr} = xal_xif_parse(al_cdr(Xp)),
                    case al_truthy(Perr) of
                        true -> {values, nil, (Perr ++ ": cached interface")};
                        false -> xal_xif_load_all(al_cdr(Xps), Secret, al_wrap((Idx + 1)), al_put(Acc, Idx, Rec))
                    end;
                    false -> Path = case (is_list(Xp) andalso Xp =/= []) of
                        true -> al_cdr(Xp);
                        false -> Xp
                    end,
                    Txt = xal_read_authentic(Secret, Path),
                    case (Txt =:= nil orelse Txt =:= []) of
                        true -> {values, nil, ("Cannot read module interface: " ++ Path)};
                        false ->
                            {values, Rec_1, Perr_1} = xal_xif_parse(Txt),
                            case al_truthy(Perr_1) of
                                true -> {values, nil, (Perr_1 ++ ": " ++ Path)};
                                false -> xal_xif_load_all(al_cdr(Xps), Secret, al_wrap((Idx + 1)), al_put(Acc, Idx, Rec_1))
                            end
                    end
                end
            end
    end.

%% Test whether `s` occurs in a list of strings (used to skip a generic struct/data's own type parameters).
% -spec xal_xif_str_in_list(string(), any()) -> boolean().
xal_xif_str_in_list(S, Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (is_list(al_car(Xs)) andalso (S =:= al_car(Xs))) of
            true -> true;
            false -> xal_xif_str_in_list(S, al_cdr(Xs))
        end
    end.

%% Test whether trigger owner list `idxs` includes any sibling unit index other than `self`.
% -spec xal_xif_has_sib_idx(xal_intlist(), integer()) -> boolean().
xal_xif_has_sib_idx(Idxs, Self) ->
    case (Idxs =:= nil orelse Idxs =:= []) of
        true -> nil;
        false -> case (not (al_car(Idxs) =:= Self)) of
            true -> true;
            false -> xal_xif_has_sib_idx(al_cdr(Idxs), Self)
        end
    end.

%% Test whether any non-type-parameter symbol in `syms` triggers a sibling unit's metas in `tmap`.
% -spec xal_xif_syms_hit_sib(xal_strlist(), any(), integer(), #{string() => xal_intlist()}) -> boolean().
xal_xif_syms_hit_sib(Syms, Tparams, Self, Tmap) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> nil;
        false ->
            Tok = al_car(Syms),
            case ((not al_truthy(xal_xif_str_in_list(Tok, Tparams))) andalso
                al_truthy(xal_xif_has_sib_idx(xal_xif_trig_idxs(Tok, Tmap), Self))) of
                true -> true;
                false -> xal_xif_syms_hit_sib(al_cdr(Syms), Tparams, Self, Tmap)
            end
    end.

%% Find the byte index of the last `/` in `s` (or -1 when absent) to derive generated constructor names.
% -spec xal_xif_last_slash(string(), integer(), integer(), integer()) -> integer().
xal_xif_last_slash(S, I, N, Last) ->
    case (I >= N) of
        true -> Last;
        false ->
            xal_xif_last_slash(
                S,
                al_wrap((I + 1)),
                N,
                case (al_at(S, I) =:= 47) of
                    true -> I;
                    false -> Last
                end
            )
    end.

%% Derive the generated constructor name (`make-<s>` or `<mod>/make-<s>`) for struct name `nstr`.
% -spec xal_xif_struct_ctor_name(string()) -> string().
xal_xif_struct_ctor_name(Nstr) ->
    Sl = xal_xif_last_slash(Nstr, 0, al_len(Nstr), -1),
    case (Sl < 0) of
        true -> ("make-" ++ Nstr);
        false -> (al_sub(Nstr, 0, al_wrap((Sl + 1))) ++ "make-" ++ al_sub(Nstr, al_wrap((Sl + 1)), al_len(Nstr)))
    end.

%% Find the 2-arity constructor stub text for `ctor` in a unit's parsed XIF1 `S` records, or nil.
% -spec xal_xif_find_ctor2_stub(xal_veclist(), string()) -> any().
xal_xif_find_ctor2_stub(Sigs, Ctor) ->
    case (Sigs =:= nil orelse Sigs =:= []) of
        true -> nil;
        false ->
            Sg = al_car(Sigs),
            case ((al_at(Sg, 0) =:= Ctor) andalso (al_at(Sg, 1) =:= 2)) of
                true -> al_at(Sg, 2);
                false -> xal_xif_find_ctor2_stub(al_cdr(Sigs), Ctor)
            end
    end.

%% Detect a 1-field struct `(struct S (x T))` that phase 1 misparsed as 2 untyped fields because `T` is a sibling type:
%% its generated 2-arg constructor stub `(def make-s (x t) ...)` carries the candidate type name `t` as its 2nd param.
% -spec xal_xif_one_field_hit_sib(string(), xal_veclist(), any(), integer(), #{string() => xal_intlist()}) -> boolean().
xal_xif_one_field_hit_sib(Nstr, Sigs, Tparams, Self, Tmap) ->
    Stub = xal_xif_find_ctor2_stub(Sigs, xal_xif_struct_ctor_name(Nstr)),
    case (Stub =:= nil orelse Stub =:= []) of
        true -> nil;
        false ->
            R = al_try_parse_lisp(Stub),
            case (not (al_at(R, 0) =:= ok)) of
                true -> nil;
                false ->
                    Fs = al_at(R, 1),
                    F = case (is_list(Fs) andalso Fs =/= []) of
                        true -> al_car(Fs);
                        false -> nil
                    end,
                    Ps = case ((is_list(F) andalso F =/= []) andalso al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
                        true -> al_nth(2, F);
                        false -> nil
                    end,
                    P2 = case ((is_list(Ps) andalso Ps =/= []) andalso al_pairp(al_cdr(Ps))) of
                        true -> al_car(al_cdr(Ps));
                        false -> nil
                    end,
                    case (is_atom(P2) andalso (not (P2 =:= nil orelse P2 =:= []))) of
                        true ->
                            Tok = string:lowercase(al_str(P2)),
                            case (not al_truthy(xal_xif_str_in_list(Tok, Tparams))) of
                                true ->
                                    xal_xif_has_sib_idx(xal_xif_trig_idxs(Tok, Tmap), Self);
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Test whether one `__xa_struct_meta` or `__xa_data_meta` string references any sibling meta trigger in `tmap`.
% -spec xal_xif_sd_meta_needs_p(string(), xal_veclist(), integer(), #{string() => xal_intlist()}) -> boolean().
xal_xif_sd_meta_needs_p(M, Sigs, Self, Tmap) ->
    case al_truthy(string_eq_at(M, 0, "(__xa_struct_meta")) of
        true -> R = al_try_parse_lisp(M),
        case (not (al_at(R, 0) =:= ok)) of
            true -> true;
            false ->
                Fs = al_at(R, 1),
                F = case (is_list(Fs) andalso Fs =/= []) of
                    true -> al_car(Fs);
                    false -> nil
                end,
                Nstr = case ((is_list(F) andalso F =/= []) andalso al_pairp(al_cdr(F)) andalso is_list(al_nth(1, F))) of
                    true -> al_nth(1, F);
                    false -> ""
                end,
                Nf = case ((is_list(F) andalso F =/= []) andalso
                    al_pairp(al_cdr(al_cdr(F))) andalso
                    is_number(al_nth(2, F))) of
                    true -> al_nth(2, F);
                    false -> 0
                end,
                Ftypes = case ((is_list(F) andalso F =/= []) andalso al_pairp(al_cdr(al_cdr(al_cdr(F))))) of
                    true -> al_nth(3, F);
                    false -> nil
                end,
                Rawftypes = case ((is_list(F) andalso F =/= []) andalso al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F))))))) of
                    true -> al_nth(5, F);
                    false -> nil
                end,
                Tparams = case ((is_list(F) andalso F =/= []) andalso
                    al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F)))))))) of
                    true -> al_nth(6, F);
                    false -> nil
                end,
                case al_truthy(xal_xif_syms_hit_sib(xal_xif_syms_loop([Rawftypes], nil), Tparams, Self, Tmap)) of
                    true -> true;
                    false ->
                        case (Nf =:= 2) of
                            true ->
                                case (Ftypes =:= [0, 0]) of
                                    true ->
                                        case (Rawftypes =:= [0, 0]) of
                                            true ->
                                                xal_xif_one_field_hit_sib(Nstr, Sigs, Tparams, Self, Tmap);
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end
                end
        end;
        false -> case al_truthy(string_eq_at(M, 0, "(__xa_data_meta")) of
            true -> R_1 = al_try_parse_lisp(M),
            case (not (al_at(R_1, 0) =:= ok)) of
                true -> true;
                false ->
                    Fs_1 = al_at(R_1, 1),
                    F_1 = case (is_list(Fs_1) andalso Fs_1 =/= []) of
                        true -> al_car(Fs_1);
                        false -> nil
                    end,
                    Tparams_1 = case ((is_list(F_1) andalso F_1 =/= []) andalso
                        al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F_1))))))) of
                        true -> al_nth(5, F_1);
                        false -> nil
                    end,
                    Rawvars = case ((is_list(F_1) andalso F_1 =/= []) andalso
                        al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F_1)))))))) of
                        true -> al_nth(6, F_1);
                        false -> nil
                    end,
                    xal_xif_syms_hit_sib(xal_xif_syms_loop([Rawvars], nil), Tparams_1, Self, Tmap)
            end;
            false -> nil
        end
    end.

%% Scan a unit's phase-1 metas to decide whether any own struct/data meta depends on a sibling meta trigger.
% -spec xal_xif_sd_needs_refine_loop(xal_strlist(), xal_veclist(), integer(), #{string() => xal_intlist()}) -> boolean().
xal_xif_sd_needs_refine_loop(Metas, Sigs, Self, Tmap) ->
    case (Metas =:= nil orelse Metas =:= []) of
        true -> nil;
        false -> case al_truthy(xal_xif_sd_meta_needs_p(al_car(Metas), Sigs, Self, Tmap)) of
            true -> true;
            false -> xal_xif_sd_needs_refine_loop(al_cdr(Metas), Sigs, Self, Tmap)
        end
    end.

%% Gate interface phase 2: true only when unit `self` defines a struct/data whose field types mention a sibling trigger.
% -spec xal_xif_sd_needs_refine_p(integer(), list(), list()) -> boolean().
xal_xif_sd_needs_refine_p(Self, Rec, Ictx) ->
    xal_xif_sd_needs_refine_loop(al_at(Rec, 1), al_at(Rec, 2), Self, al_at(Ictx, 1)).

%% Polynomial ADT name hash mod 100000 seeded with 7, mirroring the compiler's xa-data-str-hash over the name bytes.
% -spec xal_dbase_hash(string(), integer(), integer(), integer()) -> integer().
xal_dbase_hash(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> xal_dbase_hash(S, al_wrap((I + 1)), N, al_mod(al_wrap((al_wrap((Acc * 31)) + al_at(S, I))), 100000))
    end.

%% First free 64-tag slot base at or after hash slot `h` (wrapping), mirroring xa-data-alloc-base-loop; -1 if exhausted.
% -spec xal_dbase_alloc(integer(), integer(), xal_idxset()) -> integer().
xal_dbase_alloc(H, Cnt, Taken) ->
    case (Cnt >= 100000) of
        true -> -1;
        false ->
            Base = al_wrap((1000 + al_wrap((H * 64)))),
            case maps:is_key(Base, Taken) of
                true -> xal_dbase_alloc(al_mod(al_wrap((H + 1)), 100000), al_wrap((Cnt + 1)), Taken);
                false -> Base
            end
    end.

%% (name . base) of an XIF1 `__xa_data_meta` or private `__xa_data_base` metadata text, or nil for any other meta.
% -spec xal_dbase_meta_nb(string()) -> any().
xal_dbase_meta_nb(M) ->
    case (not (al_truthy(string_eq_at(M, 0, "(__xa_data_meta")) orelse
        al_truthy(string_eq_at(M, 0, "(__xa_data_base")))) of
        true -> nil;
        false ->
            R = al_try_parse_lisp(M),
            case (not (al_at(R, 0) =:= ok)) of
                true -> nil;
                false ->
                    Fs = al_at(R, 1),
                    F = case (is_list(Fs) andalso Fs =/= []) of
                        true -> al_car(Fs);
                        false -> nil
                    end,
                    case ((is_list(F) andalso F =/= []) andalso
                        al_pairp(al_cdr(F)) andalso
                        al_pairp(al_cdr(al_cdr(F))) andalso
                        is_list(al_nth(1, F)) andalso
                        is_number(al_nth(2, F))) of
                        true -> al_cons(al_nth(1, F), al_nth(2, F));
                        false -> nil
                    end
            end
    end.

%% Allocate one unit's data metas (declaration order) against the bases already taken; returns
%% (vec taken pin-items-rev mismatch) where mismatch is true when any allocated base differs from the interface's.
% -spec xal_dbase_unit(xal_strlist(), xal_idxset(), xal_strlist(), boolean()) -> list().
xal_dbase_unit(Metas, Taken, Items, Mismatch) ->
    case (Metas =:= nil orelse Metas =:= []) of
        true -> al_vec([Taken, Items, Mismatch]);
        false ->
            Nb = xal_dbase_meta_nb(al_car(Metas)),
            case (Nb =:= nil orelse Nb =:= []) of
                true -> xal_dbase_unit(al_cdr(Metas), Taken, Items, Mismatch);
                false ->
                    Nm = string:lowercase(al_car(Nb)),
                    Cb = xal_dbase_alloc(xal_dbase_hash(Nm, 0, al_len(Nm), 7), 0, Taken),
                    xal_dbase_unit(
                        al_cdr(Metas),
                        al_put(Taken, Cb, true),
                        al_cons(("(xif-meta (__xa_data_base " ++ format_sexp(Nm) ++ " " ++ al_str(Cb) ++ "))"), Items),
                        case Mismatch of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                (not (Cb =:= al_cdr(Nb)))
                        end
                    )
            end
    end.

%% Replay the whole-program tag-base allocation over units 0..n-1 in manifest order; a unit whose isolated interface
%% bases differ gets pins for ALL its data types.
% -spec xal_dbase_pins_loop(integer(), integer(), xal_idxvecmap(), xal_idxset(), xal_idxstrmap()) -> xal_idxstrmap().
xal_dbase_pins_loop(I, N, Imap, Taken, Pins) ->
    case (I >= N) of
        true -> Pins;
        false ->
            Rec = maps:get(I, Imap, nil),
            R = xal_dbase_unit(
                case (Rec =:= nil orelse Rec =:= []) of
                    true -> nil;
                    false -> al_at(Rec, 1)
                end,
                Taken,
                nil,
                nil
            ),
            xal_dbase_pins_loop(
                al_wrap((I + 1)),
                N,
                Imap,
                al_at(R, 0),
                case al_truthy(al_at(R, 2)) of
                    true -> al_put(Pins, I, string_join(lists:reverse(al_at(R, 1)), " "));
                    false -> Pins
                end
            )
    end.

%% Unit index -> space-joined `(xif-meta (__xa_data_base ...))` pin items for every unit whose phase-1 interface bases
%% are not the whole-program ones (empty map in the common no-collision case).
% -spec xal_dbase_pins(xal_idxvecmap(), integer()) -> xal_idxstrmap().
xal_dbase_pins(Imap, N) ->
    xal_dbase_pins_loop(0, N, Imap, #{}, #{}).

%% Splice pin items into a "(item ...)\n" interface item list (creating the list when it is empty).
% -spec xal_xif_items_with_pins(string(), string()) -> string().
xal_xif_items_with_pins(Txt, Pin) ->
    case (al_len(Pin) =:= 0) of
        true -> Txt;
        false -> case (al_len(Txt) =:= 0) of
            true -> ("(" ++ Pin ++ ")\n");
            false -> (al_sub(Txt, 0, al_wrap((al_len(Txt) - 2))) ++ " " ++ Pin ++ ")\n")
        end
    end.

%% Interface context extended with the unit index -> pin items map (slot 5) for object compiles.
% -spec xal_xif_with_pins(list(), xal_idxstrmap()) -> list().
xal_xif_with_pins(Ictx, Pins) ->
    al_vec([
        al_at(Ictx, 0),
        al_at(Ictx, 1),
        al_at(Ictx, 2),
        al_at(Ictx, 3),
        al_at(Ictx, 4),
        Pins,
        al_vec_get_or(Ictx, 6, nil)
    ]).

%% Pin items of unit `idx` from an interface context ("" when the context carries none).
% -spec xal_xif_pin_for(list(), integer()) -> string().
xal_xif_pin_for(Ictx, Idx) ->
    Pm = al_vec_get_or(Ictx, 5, nil),
    case (Pm =:= nil orelse Pm =:= []) of
        true -> "";
        false -> al_map_get_or(Pm, Idx, "")
    end.

%% Plan one interface re-derivation round. Mode 'pin re-derives every pinned unit from its pins alone (its isolated
%% phase-1 interface with whole-program ADT tag bases, never sibling metas); mode 'rest re-derives every unit whose
%% struct/data metas reference a sibling trigger or that imports sibling modules and publishes an interface, skipping
%% units whose effective item string is unchanged from `prev-items`. Returns (values jobs plan next-prev-items).
% !caps: (!fs-ro !try)
xal_xif_refine_plan(Idx, Mode, Pins, Imap, Ictx, Sums, OrigPaths, Paths, Hashes, Sizes, CompKey, CacheDir, CompilerBin, Secret, SrcMap, PrevItems, Jobs, Plan) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> {values, lists:reverse(Jobs), lists:reverse(Plan), PrevItems};
        false ->
            Rec = maps:get(Idx, Imap, nil),
            Sum = al_car(Sums),
            Pin = al_map_get_or(Pins, Idx, ""),
            HasIface = case al_truthy(Rec) of
                true ->
                    ((not al_null(al_at(Rec, 1))) orelse (not al_null(al_at(Rec, 2))));
                false -> nil
            end,
            NeedsSib = case (not (Mode =:= pin)) of
                true ->
                    case al_truthy(Rec) of
                        true ->
                            case xal_xif_sd_needs_refine_p(Idx, Rec, Ictx) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case xal_t21a_needs_refine_p(Idx, Rec, Ictx) of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            case case al_truthy(HasIface) of true -> (al_len(al_at(Sum, 6)) > 0); false -> nil end of
                                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                _ ->
                                                    xal_xif_tgen_retry_p(al_at(Rec, 1))
                                            end
                                    end
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Sib = case al_truthy(NeedsSib) of
                true -> xal_xif_meta_text_refine(Idx, al_at(Sum, 5), al_at(Sum, 10), al_at(Sum, 6), Ictx);
                false -> ""
            end,
            Items = case (Mode =:= pin) of
                true -> xal_xif_items_with_pins("", Pin);
                false -> case (al_len(Sib) =:= 0) of
                    true -> "";
                    false -> xal_xif_items_with_pins(Sib, Pin)
                end
            end,
            Unchanged = ((not (Mode =:= pin)) andalso
                (al_len(Items) > 0) andalso
                (al_map_get_or(PrevItems, Idx, "") =:= Items)),
            case ((al_len(Items) =:= 0) orelse al_truthy(Unchanged)) of
                true ->
                    xal_xif_refine_plan(
                        al_wrap((Idx + 1)),
                        Mode,
                        Pins,
                        Imap,
                        Ictx,
                        al_cdr(Sums),
                        al_cdr(OrigPaths),
                        al_cdr(Paths),
                        al_cdr(Hashes),
                        al_cdr(Sizes),
                        CompKey,
                        CacheDir,
                        CompilerBin,
                        Secret,
                        SrcMap,
                        PrevItems,
                        Jobs,
                        Plan
                    );
                false ->
                    P = al_car(Paths),
                    H16 = al_car(Hashes),
                    CachedSrc = case al_truthy(SrcMap) of
                        true -> maps:get(Idx, SrcMap, nil);
                        false -> nil
                    end,
                    Src = case CachedSrc of
                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                        _ ->
                            xal_read_matching_source(P, H16)
                    end,
                    Nprev = case (Mode =:= pin) of
                        true -> PrevItems;
                        false -> al_put(PrevItems, Idx, Items)
                    end,
                    {values, Hkey, _May} = xal_iface_header_key(Src, H16),
                    Xp = xal_xif_path(CacheDir, CompKey, xal_hash16_multi(["xifr3", Hkey, Items])),
                    Txt = xal_read_authentic(Secret, Xp),
                    case al_truthy(Txt) of
                        true ->
                            xal_xif_refine_plan(
                                al_wrap((Idx + 1)),
                                Mode,
                                Pins,
                                Imap,
                                Ictx,
                                al_cdr(Sums),
                                al_cdr(OrigPaths),
                                al_cdr(Paths),
                                al_cdr(Hashes),
                                al_cdr(Sizes),
                                CompKey,
                                CacheDir,
                                CompilerBin,
                                Secret,
                                SrcMap,
                                Nprev,
                                Jobs,
                                al_cons([Idx | al_cons(hit, Txt)], Plan)
                            );
                        false ->
                            xal_xif_refine_plan(
                                al_wrap((Idx + 1)),
                                Mode,
                                Pins,
                                Imap,
                                Ictx,
                                al_cdr(Sums),
                                al_cdr(OrigPaths),
                                al_cdr(Paths),
                                al_cdr(Hashes),
                                al_cdr(Sizes),
                                CompKey,
                                CacheDir,
                                CompilerBin,
                                Secret,
                                SrcMap,
                                Nprev,
                                al_cons(al_vec([
                                    iface,
                                    CompilerBin,
                                    P,
                                    Items,
                                    al_vec([CacheDir, Idx, H16, al_car(OrigPaths)]),
                                    Xp,
                                    al_car(Sizes),
                                    Secret
                                ]), Jobs),
                                al_cons([Idx | al_cons(miss, Xp)], Plan)
                            )
                    end
            end
    end.

%% Whether a unit's interface carries the Wave-T14 `(__xa_tgen_retry)` marker: its templates could not expand without
%% sibling metas, so its interface is re-derived with them like any other sibling-dependent unit.
% -spec xal_xif_tgen_retry_p(xal_strlist()) -> boolean().
xal_xif_tgen_retry_p(Metas) ->
    case (Metas =:= nil orelse Metas =:= []) of
        true -> nil;
        false -> case al_truthy(string_eq_at(al_car(Metas), 0, "(__xa_tgen_retry")) of
            true -> true;
            false -> xal_xif_tgen_retry_p(al_cdr(Metas))
        end
    end.

%% Parse every planned refined interface (authenticating misses just written) into the index->interface map,
%% tracking whether any unit's parsed interface changed.
% !caps: (!fs-ro !try)
xal_xif_refine_load(Plan, Imap, Secret, Changed) ->
    case (Plan =:= nil orelse Plan =:= []) of
        true -> {values, Imap, nil, Changed};
        false ->
            Idx = al_car(al_car(Plan)),
            Ent = al_cdr(al_car(Plan)),
            Txt = case (al_car(Ent) =:= hit) of
                true -> al_cdr(Ent);
                false -> xal_read_authentic(Secret, al_cdr(Ent))
            end,
            case (Txt =:= nil orelse Txt =:= []) of
                true -> {values, nil, ("Cannot read refined module interface: " ++ al_cdr(Ent)), nil};
                false ->
                    {values, Rec, Perr} = xal_xif_parse(Txt),
                    case al_truthy(Perr) of
                        true -> {values, nil, (Perr ++ ": refined interface"), nil};
                        false ->
                            Old = maps:get(Idx, Imap, nil),
                            xal_xif_refine_load(
                                al_cdr(Plan),
                                al_put(Imap, Idx, Rec),
                                Secret,
                                case Changed of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        (not (Old =:= Rec))
                                end
                            )
                    end
            end
    end.

%% Run one planned interface re-derivation round (`mode` 'pin or 'rest) and load its interfaces into `imap`.
% !caps: (!io !fs !exec !actors !try)
xal_xif_refine_round(Mode, Pins, Imap, Ictx, Sums, OrigPaths, Paths, Hashes, Sizes, CompKey, CacheDir, CompilerBin, Secret, SrcMap, PrevItems, Nw) ->
    {values, Jobs, Plan, Nprev} = xal_xif_refine_plan(
        0,
        Mode,
        Pins,
        Imap,
        Ictx,
        Sums,
        OrigPaths,
        Paths,
        Hashes,
        Sizes,
        CompKey,
        CacheDir,
        CompilerBin,
        Secret,
        SrcMap,
        PrevItems,
        nil,
        nil
    ),
    case (Plan =:= nil orelse Plan =:= []) of
        true -> {values, Imap, nil, nil, Nprev};
        false ->
            Jerr = xal_run_compile_jobs(Jobs, Nw),
            case al_truthy(Jerr) of
                true -> {values, nil, Jerr, nil, Nprev};
                false ->
                    {values, Imap2, Lerr, Changed} = xal_xif_refine_load(Plan, Imap, Secret, nil),
                    {values, Imap2, Lerr, Changed, Nprev}
            end
    end.

%% Fixed-point sibling-interface refinement loop converging multi-hop cross-unit imports and alias chains; fails closed if max-rounds is reached while still changing.
% !caps: (!io !fs !exec !actors !try)
xal_xif_refine_fp(Round, MaxRounds, Pins, Imap, Ictx, Sums, OrigPaths, Paths, Hashes, Sizes, CompKey, CacheDir, CompilerBin, Secret, SrcMap, PrevItems, Nw) ->
    case (Round >= MaxRounds) of
        true -> {values, nil, ("Link error: XIF1 interface refinement did not converge within " ++ al_str(MaxRounds) ++ " rounds")};
        false ->
            {values, Imap1, Err, Changed, Nprev} = xal_xif_refine_round(
                rest,
                Pins,
                Imap,
                Ictx,
                Sums,
                OrigPaths,
                Paths,
                Hashes,
                Sizes,
                CompKey,
                CacheDir,
                CompilerBin,
                Secret,
                SrcMap,
                PrevItems,
                Nw
            ),
            case al_truthy(Err) of
                true -> {values, nil, Err};
                false -> case (not al_truthy(Changed)) of
                    true -> {values, Imap1, nil};
                    false -> xal_xif_refine_fp(
                        al_wrap((Round + 1)),
                        MaxRounds,
                        Pins,
                        Imap1,
                        xal_xif_context(Imap1, xal_list_len(Paths), #{}),
                        Sums,
                        OrigPaths,
                        Paths,
                        Hashes,
                        Sizes,
                        CompKey,
                        CacheDir,
                        CompilerBin,
                        Secret,
                        SrcMap,
                        Nprev,
                        Nw
                    )
                end
            end
    end.

%% Interface phase 2 (N-01/N-02): a unit's isolated interface parses its struct/data fields and sibling imports without
%% sibling `type` aliases, struct names, or module interfaces, while its compile sees them; re-derive such interfaces to
%% a fixed point with exactly the sibling metas the unit's compile receives so dependents get the same raw-f64/raw-i64
%% layout, single-field arity, and qualified imported types. When some unit's isolated ADT tag bases are not the
%% whole-program ones, a pins-only round first gives every unit its whole-program bases, so refinement never collides.
% !caps: (!io !fs !exec !actors !try)
xal_xif_refine(Imap, Ictx, Sums, OrigPaths, Paths, Hashes, Sizes, CompKey, CacheDir, CompilerBin, Secret, SrcMap, Nw) ->
    N = xal_list_len(Paths),
    MaxRounds = case (N < 8) of
        true -> 12;
        false -> al_wrap((N + 4))
    end,
    Pins = xal_dbase_pins(Imap, N),
    case (al_len(Pins) =:= 0) of
        true ->
            xal_xif_refine_fp(
                0,
                MaxRounds,
                Pins,
                Imap,
                Ictx,
                Sums,
                OrigPaths,
                Paths,
                Hashes,
                Sizes,
                CompKey,
                CacheDir,
                CompilerBin,
                Secret,
                SrcMap,
                #{},
                Nw
            );
        false ->
            {values, Imap1, Perr, _Ch, _Np} = xal_xif_refine_round(
                pin,
                Pins,
                Imap,
                Ictx,
                Sums,
                OrigPaths,
                Paths,
                Hashes,
                Sizes,
                CompKey,
                CacheDir,
                CompilerBin,
                Secret,
                SrcMap,
                #{},
                Nw
            ),
            case al_truthy(Perr) of
                true -> {values, nil, Perr};
                false ->
                    xal_xif_refine_fp(
                        0,
                        MaxRounds,
                        Pins,
                        Imap1,
                        xal_xif_context(Imap1, N, #{}),
                        Sums,
                        OrigPaths,
                        Paths,
                        Hashes,
                        Sizes,
                        CompKey,
                        CacheDir,
                        CompilerBin,
                        Secret,
                        SrcMap,
                        #{},
                        Nw
                    )
            end
    end.

%% A struct/data type name may be defined by exactly one module: two modules
%% defining the same name with different layouts would silently share the type
%% tag and confuse every cross-module accessor. Modules that only USE a type
%% carry no meta for it, so they are unaffected.
%% Unescape the first double-quoted string literal in an XIF1 'M' metadata S-expression.
% -spec xal_xif_meta_name_loop(string(), integer(), integer(), integer(), xal_strlist()) -> any().
xal_xif_meta_name_loop(M, I, N, Start, Acc) ->
    case (I >= N) of
        true -> nil;
        false -> case (al_at(M, I) =:= 34) of
            true -> bytes_concat(lists:reverse(al_cons(al_sub(M, Start, I), Acc)));
            false -> case (al_at(M, I) =:= 92) of
                true -> case (al_wrap((I + 1)) >= N) of
                    true -> nil;
                    false ->
                        C = al_at(M, al_wrap((I + 1))),
                        Rep = case (C =:= 110) of
                            true -> "\n";
                            false -> case (C =:= 116) of
                                true -> "\t";
                                false -> case (C =:= 114) of
                                    true -> "\r";
                                    false -> case (C =:= 34) of
                                        true -> "\"";
                                        false -> case (C =:= 92) of
                                            true -> "\\";
                                            false -> al_sub(M, al_wrap((I + 1)), al_wrap((I + 2)))
                                        end
                                    end
                                end
                            end
                        end,
                        xal_xif_meta_name_loop(
                            M,
                            al_wrap((I + 2)),
                            N,
                            al_wrap((I + 2)),
                            [Rep | al_cons(al_sub(M, Start, I), Acc)]
                        )
                end;
                false -> xal_xif_meta_name_loop(M, al_wrap((I + 1)), N, Start, Acc)
            end
        end
    end.

%% Extract the double-quoted struct/data type name from an XIF1 'M' metadata S-expression.
% -spec xal_xif_meta_name(string()) -> any().
xal_xif_meta_name(M) ->
    Q1 = string_find(M, "\"", 0),
    case (Q1 >= 0) of
        true -> xal_xif_meta_name_loop(M, al_wrap((Q1 + 1)), al_len(M), al_wrap((Q1 + 1)), nil);
        false -> nil
    end.

%% Duplicate-detection kind and display name of one XIF1 'M' metadata record: a module, a struct/data/trait type
%% name, or a (trait, type) impl pair, which two units must never both provide.
% -spec xal_xif_meta_dup_key(string()) -> any().
xal_xif_meta_dup_key(M) ->
    case al_truthy(xal_t15_member_p(xal_t15_meta_head(M), ["__xa_impl_meta2", "__xa_xif_feat"])) of
        true -> nil;
        false -> case (xal_t15_meta_head(M) =:= "__xa_newtype_meta") of
            true -> xal_t21a_dup_key(M);
            false -> case al_truthy(xal_xu_head_p(xal_t15_meta_head(M))) of
                true -> xal_xu_dup_key(M);
                false -> xal_xif_meta_dup_key_1(M)
            end
        end
    end.

%% Duplicate key of a Wave-T11 record (`xal-xif-meta-dup-key`; a meta2 impl is covered by the overlap pass).
% -spec xal_xif_meta_dup_key_1(string()) -> any().
xal_xif_meta_dup_key_1(M) ->
    case (xal_t15_meta_head(M) =:= "__xa_impl_meta") of
        true ->
            R = al_try_parse_lisp(M),
            case (not (al_at(R, 0) =:= ok)) of
                true -> nil;
                false ->
                    Fs = al_at(R, 1),
                    case (not (is_list(Fs) andalso Fs =/= [])) of
                        true -> nil;
                        false ->
                            F = al_car(Fs),
                            case ((is_list(F) andalso F =/= []) andalso
                                (xal_list_len(F) >= 3) andalso
                                is_list(al_nth(1, F)) andalso
                                is_list(al_nth(2, F))) of
                                true -> al_cons("impl", (al_nth(1, F) ++ " for " ++ al_nth(2, F)));
                                false -> nil
                            end
                    end
            end;
        false ->
            Nm = xal_xif_meta_name(M),
            case (Nm =:= nil orelse Nm =:= []) of
                true -> nil;
                false -> case (al_truthy(string_eq_at(M, 0, "(__xa_tgen_meta")) orelse
                    al_truthy(string_eq_at(M, 0, "(__xa_tgen_none"))) of
                    true -> al_cons("tgen", Nm);
                    false -> al_cons(case al_truthy(string_eq_at(M, 0, "(__xa_mod_meta")) of
    true -> "mod";
    false -> "typ"
end, Nm)
                end
            end
    end.

%% Message prefix naming what a cross-unit metadata collision duplicates.
% -spec xal_xif_dup_kind_msg(string()) -> string().
xal_xif_dup_kind_msg(Kind) ->
    case (Kind =:= "mod") of
        true -> "Link error: duplicate module ";
        false -> case (Kind =:= "impl") of
            true -> "Link error: duplicate impl of trait ";
            false -> case (Kind =:= "tgen") of
                true -> "Link error: duplicate constrained generic template ";
                false -> case (Kind =:= "pimpl") of
                    true -> "Link error: duplicate parameterized impl template transport of trait ";
                    false -> case (Kind =:= "tdef") of
                        true -> "Link error: duplicate default method template of trait ";
                        false -> "Link error: duplicate struct/data type "
                    end
                end
            end
        end
    end.

%% Check one unit's module, struct/data/trait type, and impl metadata entries against previously seen owners to
%% reject cross-file module, type, or (trait, type) impl collisions.
% -spec xal_xif_dup_metas(xal_strlist(), integer(), xal_strlist(), #{string() => any()}) -> {any(), #{string() => any()}}.
xal_xif_dup_metas(Ms, Idx, Paths, Seen) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> al_cons(nil, Seen);
        false ->
            M = al_car(Ms),
            Kn = xal_xif_meta_dup_key(M),
            case (Kn =:= nil orelse Kn =:= []) of
                true -> xal_xif_dup_metas(al_cdr(Ms), Idx, Paths, Seen);
                false ->
                    R = xal_t21a_dup_step(M, Kn, Idx, Paths, Seen),
                    case al_truthy(al_car(R)) of
                        true -> R;
                        false -> xal_xif_dup_metas(al_cdr(Ms), Idx, Paths, al_cdr(R))
                    end
            end
    end.

%% `((method . trait) ...)` of every method the `__xa_trait_meta` records of one unit declare.
% -spec xal_xif_trait_methods_of(xal_strlist(), list(any())) -> list(any()).
xal_xif_trait_methods_of(Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Acc;
        false ->
            M = al_car(Ms),
            H = xal_t15_meta_head(M),
            R = case al_truthy(xal_t15_member_p(H, ["__xa_trait_meta", "__xa_trait_meta2"])) of
                true -> al_try_parse_lisp(M);
                false -> nil
            end,
            F = case ((not (R =:= nil orelse R =:= [])) andalso (al_at(R, 0) =:= ok) andalso al_pairp(al_at(R, 1))) of
                true -> al_car(al_at(R, 1));
                false -> nil
            end,
            xal_xif_trait_methods_of(
                al_cdr(Ms),
                case (H =:= "__xa_trait_meta2") of
                    true -> xal_t15_trait2_members(F, Acc);
                    false -> case ((is_list(F) andalso F =/= []) andalso (xal_list_len(F) =:= 5) andalso is_list(al_nth(1, F))) of
                        true -> xal_t15_assoc_names(al_nth(4, F), al_nth(1, F), Acc);
                        false -> Acc
                    end
                end
            )
    end.

%% Names of a unit's packed public top-level definitions (an XSG8 summary's u32-length-prefixed name and u32 arity
%% pairs), untyped functions included.
% -spec xal_top_ord_names(string(), integer(), integer(), xal_strlist()) -> xal_strlist().
xal_top_ord_names(Tbin, Pos, N, Acc) ->
    case (Pos >= N) of
        true -> Acc;
        false ->
            {values, Nm, P1} = xal_read_str_at(Tbin, Pos),
            xal_top_ord_names(Tbin, al_wrap((P1 + 4)), N, al_cons(Nm, Acc))
    end.

%% Records unit `idx` as an owner of every name in `names`.
% -spec xal_xif_add_owners(xal_strlist(), integer(), #{string() => xal_intlist()}) -> #{string() => xal_intlist()}.
xal_xif_add_owners(Names, Idx, Owners) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Owners;
        false ->
            xal_xif_add_owners(
                al_cdr(Names),
                Idx,
                al_put(Owners, al_car(Names), al_cons(Idx, al_map_get_or(Owners, al_car(Names), nil)))
            )
    end.

%% Names of the XIF1 `S` signatures of one unit: its typed functions and the generated struct / ADT helpers
%% (`make-foo`, `foo-p`, `foo-x`, `foo-with-x`, constructors and accessors).
% -spec xal_xif_sig_names(xal_veclist(), xal_strlist()) -> xal_strlist().
xal_xif_sig_names(Sigs, Acc) ->
    case (Sigs =:= nil orelse Sigs =:= []) of
        true -> Acc;
        false -> xal_xif_sig_names(al_cdr(Sigs), al_cons(al_at(al_car(Sigs), 0), Acc))
    end.

%% Owner map of every name some unit defines for its siblings: XIF1 `S` signatures and, from the XSG8 summaries,
%% every public top-level definition.
% -spec xal_xif_owner_map(integer(), integer(), xal_idxvecmap(), xal_veclist(), #{string() => xal_intlist()}) -> any().
xal_xif_owner_map(I, N, Imap, Sums, Owners) ->
    case (I >= N) of
        true -> Owners;
        false ->
            O1 = xal_xif_add_owners(xal_xif_sig_names(al_at(maps:get(I, Imap, nil), 2), nil), I, Owners),
            Tbin = case (is_list(Sums) andalso Sums =/= []) of
                true -> al_at(al_car(Sums), 4);
                false -> ""
            end,
            O2 = case (al_len(Tbin) =:= 0) of
                true -> O1;
                false -> xal_xif_add_owners(xal_top_ord_names(Tbin, 0, al_len(Tbin), nil), I, O1)
            end,
            xal_xif_owner_map(
                al_wrap((I + 1)),
                N,
                Imap,
                case (is_list(Sums) andalso Sums =/= []) of
                    true -> al_cdr(Sums);
                    false -> nil
                end,
                O2
            )
    end.

%% First owner of `nm` other than unit `self`, or -1.
% -spec xal_xif_other_owner(xal_intlist(), integer()) -> integer().
xal_xif_other_owner(Ixs, Self) ->
    case (Ixs =:= nil orelse Ixs =:= []) of
        true -> -1;
        false -> case (not (al_car(Ixs) =:= Self)) of
            true -> al_car(Ixs);
            false -> xal_xif_other_owner(al_cdr(Ixs), Self)
        end
    end.

%% Checks the trait methods of unit `i` against every definition of the other units, every user macro (macros
%% expand across all units through the shared macro prelude and per-unit wave expansion), every unqualified
%% top-level import (`iowners`, which binds a module member in unqualified call position and captures the method),
%% and every binding a module body takes and calls (`sowners`, `xal-scope-owner-map`).
% -spec xal_xif_trait_collide_unit(list(any()), integer(), #{string() => xal_intlist()}, #{string() => integer()}, #{string() => integer()}, #{string() => any()}, xal_strlist()) -> any().
xal_xif_trait_collide_unit(Ms, I, Owners, Mowners, Iowners, Sowners, Paths) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false ->
            M = al_car(al_car(Ms)),
            K = al_map_get_or(Mowners, M, -1),
            Q = al_map_get_or(Iowners, M, -1),
            S = al_map_get_or(Sowners, M, nil),
            J = xal_xif_other_owner(al_map_get_or(Owners, M, nil), I),
            case (K >= 0) of
                true -> ("Link error: trait method " ++ M ++ " of trait " ++ al_cdr(al_car(Ms)) ++ " (in " ++ al_nth(I, Paths) ++ ") collides with the definition of macro " ++ M ++ " in " ++ al_nth(K, Paths));
                false -> case (Q >= 0) of
                    true -> ("Link error: trait method " ++ M ++ " of trait " ++ al_cdr(al_car(Ms)) ++ " (in " ++ al_nth(I, Paths) ++ ") collides with imported name " ++ M ++ " in " ++ al_nth(Q, Paths));
                    false -> case (is_list(S) andalso S =/= []) of
                        true -> ("Link error: trait method " ++ M ++ " of trait " ++ al_cdr(al_car(Ms)) ++ " (in " ++ al_nth(I, Paths) ++ ") collides with " ++ al_cdr(S) ++ " in " ++ al_nth(al_car(S), Paths));
                        false -> case (J >= 0) of
                            true -> ("Link error: trait method " ++ M ++ " of trait " ++ al_cdr(al_car(Ms)) ++ " (in " ++ al_nth(I, Paths) ++ ") collides with the definition of " ++ M ++ " in " ++ al_nth(J, Paths));
                            false -> xal_xif_trait_collide_unit(al_cdr(Ms), I, Owners, Mowners, Iowners, Sowners, Paths)
                        end
                    end
                end
            end
    end.

%% Trait methods resolve by head name in every unit that sees the trait, so a method named like a function another
%% unit defines (a struct or ADT helper, a typed or untyped public function), like a user macro of any wave in any
%% unit (`mowners`), like an unqualified top-level import (`iowners`) or like a module-scope binding a module body
%% calls (`sowners`) would capture calls. Rejects every such pair across the whole manifest, independent of which
%% interfaces each unit pulls.
% -spec xal_xif_trait_collide_check_with(xal_idxvecmap(), xal_veclist(), integer(), xal_strlist(), #{string() => integer()}, #{string() => integer()}, #{string() => any()}) -> any().
xal_xif_trait_collide_check_with(Imap, Sums, N, Paths, Mowners, Iowners, Sowners) ->
    Owners = xal_xif_owner_map(0, N, Imap, Sums, #{}),
    xal_xif_trait_collide_loop(0, N, Imap, Owners, Mowners, Iowners, Sowners, Paths).

%% Wrapper for `xal-xif-trait-collide-check-with` with no unqualified import or module-scope owners.
% -spec xal_xif_trait_collide_check(xal_idxvecmap(), xal_veclist(), integer(), xal_strlist(), #{string() => integer()}) -> any().
xal_xif_trait_collide_check(Imap, Sums, N, Paths, Mowners) ->
    xal_xif_trait_collide_check_with(Imap, Sums, N, Paths, Mowners, #{}, #{}).

%% Walks every unit's trait records for `xal-xif-trait-collide-check-with`.
% -spec xal_xif_trait_collide_loop(integer(), integer(), xal_idxvecmap(), #{string() => xal_intlist()}, #{string() => integer()}, #{string() => integer()}, #{string() => any()}, xal_strlist()) -> any().
xal_xif_trait_collide_loop(I, N, Imap, Owners, Mowners, Iowners, Sowners, Paths) ->
    case (I >= N) of
        true -> nil;
        false ->
            E = xal_xif_trait_collide_unit(
                xal_xif_trait_methods_of(al_at(maps:get(I, Imap, nil), 1), nil),
                I,
                Owners,
                Mowners,
                Iowners,
                Sowners,
                Paths
            ),
            case al_truthy(E) of
                true -> E;
                false -> xal_xif_trait_collide_loop(al_wrap((I + 1)), N, Imap, Owners, Mowners, Iowners, Sowners, Paths)
            end
    end.

%% Tests whether any unit's interface declares a trait.
% -spec xal_xif_any_trait_p(integer(), integer(), xal_idxvecmap()) -> boolean().
xal_xif_any_trait_p(I, N, Imap) ->
    case (I >= N) of
        true -> nil;
        false -> case (not al_null(xal_xif_trait_methods_of(al_at(maps:get(I, Imap, nil), 1), nil))) of
            true -> true;
            false -> xal_xif_any_trait_p(al_wrap((I + 1)), N, Imap)
        end
    end.

%% Lowercase names of the top-level `defmacro` forms of parsed source forms.
% -spec xal_macro_names_loop(list(any()), xal_strlist()) -> xal_strlist().
xal_macro_names_loop(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false -> case (al_pairp(al_car(Forms)) andalso
            is_atom(al_car(al_car(Forms))) andalso
            (not al_null(al_car(al_car(Forms)))) andalso
            (string:lowercase(al_str(al_car(al_car(Forms)))) =:= "defmacro") andalso
            al_pairp(al_cdr(al_car(Forms))) andalso
            is_atom(al_car(al_cdr(al_car(Forms)))) andalso
            (not al_null(al_car(al_cdr(al_car(Forms)))))) of
            true -> xal_macro_names_loop(
                al_cdr(Forms),
                al_cons(string:lowercase(al_str(al_car(al_cdr(al_car(Forms))))), Acc)
            );
            false -> xal_macro_names_loop(al_cdr(Forms), Acc)
        end
    end.

%% Top-level `defmacro` names of one unit source (nil when it mentions none or does not parse: its compile reports
%% that), after any `#!` line; uses `xal-may-have-defmacro-p` so uppercase and `|...|`-escaped spellings are caught.
% -spec xal_src_macro_names(string()) -> xal_strlist().
xal_src_macro_names(Src) ->
    case (not al_truthy(xal_may_have_defmacro_p(Src))) of
        true -> nil;
        false ->
            N = al_len(Src),
            R = al_try_parse_lisp(al_sub(Src, xal_skip_shebang(Src, N), N)),
            case (al_at(R, 0) =:= ok) of
                true -> xal_macro_names_loop(al_at(R, 1), nil);
                false -> nil
            end
    end.

%% Merges all `(name -> unit-idx)` entries from `src` into `dst`.
% -spec xal_merge_owner_map(#{string() => integer()}, #{string() => integer()}) -> #{string() => integer()}.
xal_merge_owner_map(Src, Dst) ->
    case (al_len(Src) =:= 0) of
        true -> Dst;
        false -> xal_merge_owner_keys(maps:keys(Src), Src, Dst)
    end.

%% Parses the authenticated leading `;; xao-xme-meta: ((macs...) (imps...))` line of an `.xme` file, returning
%% `(macs . imps)` or `nil` when missing or malformed.
% -spec xal_parse_xme_meta(string()) -> any().
xal_parse_xme_meta(Txt) ->
    case (not al_truthy(string_eq_at(Txt, 0, ";; xao-xme-meta: "))) of
        true -> nil;
        false ->
            Nl = bytes_find_byte(Txt, 17, 10),
            case (Nl < 0) of
                true -> nil;
                false ->
                    R = al_try_parse_lisp(al_sub(Txt, 17, Nl)),
                    case ((al_at(R, 0) =:= ok) andalso al_pairp(al_at(R, 1)) andalso al_null(al_cdr(al_at(R, 1)))) of
                        true ->
                            Hdr = al_car(al_at(R, 1)),
                            case ((is_list(Hdr) andalso Hdr =/= []) andalso
                                al_pairp(al_cdr(Hdr)) andalso
                                al_null(al_cdr(al_cdr(Hdr))) andalso
                                al_truthy(xal_xif_str_list_p(al_car(Hdr))) andalso
                                al_truthy(xal_xif_str_list_p(al_car(al_cdr(Hdr))))) of
                                true -> al_cons(al_car(Hdr), al_car(al_cdr(Hdr)));
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Records each `(xao-pre-item <uid> (defmacro <name> ...))` of a parsed macro prelude into `acc`.
% -spec xal_prelude_macro_owners_loop(list(any()), integer(), #{string() => integer()}) -> #{string() => integer()}.
xal_prelude_macro_owners_loop(Items, NUnits, Acc) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> Acc;
        false ->
            It = al_car(Items),
            case ((is_list(It) andalso It =/= []) andalso
                is_atom(al_car(It)) andalso
                (not al_null(al_car(It))) andalso
                (string:lowercase(al_str(al_car(It))) =:= "xao-pre-item") andalso
                al_pairp(al_cdr(It)) andalso
                is_number(al_car(al_cdr(It))) andalso
                (al_car(al_cdr(It)) >= 0) andalso
                (al_car(al_cdr(It)) < NUnits) andalso
                al_pairp(al_cdr(al_cdr(It))) andalso
                al_null(al_cdr(al_cdr(al_cdr(It))))) of
                true ->
                    Form = al_nth(2, It),
                    case ((is_list(Form) andalso Form =/= []) andalso
                        is_atom(al_car(Form)) andalso
                        (not al_null(al_car(Form))) andalso
                        (string:lowercase(al_str(al_car(Form))) =:= "defmacro") andalso
                        al_pairp(al_cdr(Form)) andalso
                        is_atom(al_nth(1, Form)) andalso
                        (not al_null(al_nth(1, Form)))) of
                        true ->
                            xal_prelude_macro_owners_loop(
                                al_cdr(Items),
                                NUnits,
                                al_put(Acc, string:lowercase(al_str(al_nth(1, Form))), al_car(al_cdr(It)))
                            );
                        false -> xal_prelude_macro_owners_loop(al_cdr(Items), NUnits, Acc)
                    end;
                false -> xal_prelude_macro_owners_loop(al_cdr(Items), NUnits, Acc)
            end
    end.

%% Adds every macro from the extracted manifest prelude `pre-txt` (wave-generated macros included) to `acc`.
% -spec xal_prelude_macro_owners(string(), integer(), #{string() => integer()}) -> #{string() => integer()}.
xal_prelude_macro_owners(PreTxt, NUnits, Acc) ->
    case (al_len(PreTxt) =:= 0) of
        true -> Acc;
        false ->
            R = al_try_parse_lisp(PreTxt),
            case (al_at(R, 0) =:= ok) of
                true -> xal_prelude_macro_owners_loop(al_at(R, 1), NUnits, Acc);
                false -> Acc
            end
    end.

%% Macro owner map of the unit sources: each top-level `defmacro` name to the index of a unit defining it. Read only
%% when some unit declares a trait.
% !caps: (!fs-ro !try)
% -spec xal_macro_owner_map(xal_strlist(), integer(), #{string() => integer()}) -> any().
xal_macro_owner_map(Paths, I, Acc) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> Acc;
        false ->
            Src = xal_read_input(al_car(Paths)),
            xal_macro_owner_map(
                al_cdr(Paths),
                al_wrap((I + 1)),
                case is_list(Src) of
                    true -> xal_put_owner(xal_src_macro_names(Src), I, Acc);
                    false -> Acc
                end
            )
    end.

%% Records every `(__xa_mod_meta mname exps ...)` export list from one unit's XIF1 metas into `acc`.
% -spec xal_xif_mod_exps_of(xal_strlist(), #{string() => xal_strlist()}) -> #{string() => xal_strlist()}.
xal_xif_mod_exps_of(Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Acc;
        false ->
            M = al_car(Ms),
            R = case al_truthy(string_eq_at(M, 0, "(__xa_mod_meta")) of
                true -> al_try_parse_lisp(M);
                false -> nil
            end,
            F = case ((not (R =:= nil orelse R =:= [])) andalso (al_at(R, 0) =:= ok) andalso al_pairp(al_at(R, 1))) of
                true -> al_car(al_at(R, 1));
                false -> nil
            end,
            xal_xif_mod_exps_of(
                al_cdr(Ms),
                case ((is_list(F) andalso F =/= []) andalso
                    (xal_list_len(F) =:= 6) andalso
                    is_list(al_nth(1, F)) andalso
                    al_truthy(xal_xif_str_list_p(al_nth(2, F)))) of
                    true -> al_put(Acc, string:lowercase(al_nth(1, F)), al_nth(2, F));
                    false -> Acc
                end
            )
    end.

%% Collects `module-name -> exported-names` from all units' XIF1 metas in `imap`.
% -spec xal_imap_mod_exports(integer(), integer(), xal_idxvecmap(), #{string() => xal_strlist()}) -> #{string() => xal_strlist()}.
xal_imap_mod_exports(I, N, Imap, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xal_imap_mod_exports(
                al_wrap((I + 1)),
                N,
                Imap,
                xal_xif_mod_exps_of(al_at(maps:get(I, Imap, nil), 1), Acc)
            )
    end.

%% Records every `(mname exps ...)` entry of `(xao-pre-mods (...))` into `acc`.
% -spec xal_pre_mod_entries(list(any()), #{string() => xal_strlist()}) -> #{string() => xal_strlist()}.
xal_pre_mod_entries(Ents, Acc) ->
    case (not (is_list(Ents) andalso Ents =/= [])) of
        true -> Acc;
        false ->
            E = al_car(Ents),
            xal_pre_mod_entries(
                al_cdr(Ents),
                case ((is_list(E) andalso E =/= []) andalso
                    (xal_list_len(E) =:= 5) andalso
                    is_list(al_nth(0, E)) andalso
                    al_truthy(xal_xif_str_list_p(al_nth(1, E)))) of
                    true -> al_put(Acc, string:lowercase(al_nth(0, E)), al_nth(1, E));
                    false -> Acc
                end
            )
    end.

%% Adds module export lists carried in `(xao-pre-mods ...)` of a parsed macro prelude into `acc`.
% -spec xal_prelude_mod_exports_loop(list(any()), #{string() => xal_strlist()}) -> #{string() => xal_strlist()}.
xal_prelude_mod_exports_loop(Items, Acc) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> Acc;
        false ->
            It = al_car(Items),
            case ((is_list(It) andalso It =/= []) andalso
                is_atom(al_car(It)) andalso
                (not al_null(al_car(It))) andalso
                (string:lowercase(al_str(al_car(It))) =:= "xao-pre-mods") andalso
                al_pairp(al_cdr(It)) andalso
                al_null(al_cdr(al_cdr(It))) andalso
                al_pairp(al_car(al_cdr(It)))) of
                true -> xal_prelude_mod_exports_loop(al_cdr(Items), xal_pre_mod_entries(al_car(al_cdr(It)), Acc));
                false -> xal_prelude_mod_exports_loop(al_cdr(Items), Acc)
            end
    end.

%% Collects module export lists from `pre-txt` (covering macro-only modules omitted from `.xme` XIFs).
% -spec xal_prelude_mod_exports(string(), #{string() => xal_strlist()}) -> #{string() => xal_strlist()}.
xal_prelude_mod_exports(PreTxt, Acc) ->
    case (al_len(PreTxt) =:= 0) of
        true -> Acc;
        false ->
            R = al_try_parse_lisp(PreTxt),
            case (al_at(R, 0) =:= ok) of
                true -> xal_prelude_mod_exports_loop(al_at(R, 1), Acc);
                false -> Acc
            end
    end.

%% Lowercases symbol elements of an `(import m :only (...))` list onto `acc`.
% -spec xal_sym_names_lower(list(any()), xal_strlist()) -> xal_strlist().
xal_sym_names_lower(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> case (is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs)))) of
            true -> xal_sym_names_lower(al_cdr(Xs), al_cons(string:lowercase(al_str(al_car(Xs))), Acc));
            false -> xal_sym_names_lower(al_cdr(Xs), Acc)
        end
    end.

%% Prepends all elements of `xs` onto `acc`.
% -spec xal_str_prepend(xal_strlist(), xal_strlist()) -> xal_strlist().
xal_str_prepend(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xal_str_prepend(al_cdr(Xs), al_cons(al_car(Xs), Acc))
    end.

%% Scans `(import <mod> ...)` options, returning `(has-as has-only . only-syms)`.
% -spec xal_import_opts(list(any()), boolean(), boolean(), list(any())) -> any().
xal_import_opts(Opts, HasAs, HasOnly, OnlySyms) ->
    case (not (is_list(Opts) andalso Opts =/= [])) of
        true -> [HasAs | al_cons(HasOnly, OnlySyms)];
        false -> case (is_atom(al_car(Opts)) andalso (not al_null(al_car(Opts))) andalso al_pairp(al_cdr(Opts))) of
            true -> K = string:lowercase(al_str(al_car(Opts))),
            case (K =:= ":as") of
                true -> xal_import_opts(al_cdr(al_cdr(Opts)), true, HasOnly, OnlySyms);
                false -> case (K =:= ":only") of
                    true -> xal_import_opts(al_cdr(al_cdr(Opts)), HasAs, true, al_car(al_cdr(Opts)));
                    false -> xal_import_opts(al_cdr(Opts), HasAs, HasOnly, OnlySyms)
                end
            end;
            false -> xal_import_opts(al_cdr(Opts), HasAs, HasOnly, OnlySyms)
        end
    end.

%% `(name . "imported <mod>/<name>")` of each name the unqualified `(import ...)` clauses of a module body bind.
% -spec xal_mod_import_names(list(any()), #{string() => xal_strlist()}, list(any())) -> list(any()).
xal_mod_import_names(Body, ModExps, Acc) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Body),
            xal_mod_import_names(
                al_cdr(Body),
                ModExps,
                case ((xal_form_head(F) =:= "import") andalso
                    al_pairp(al_cdr(F)) andalso
                    is_atom(al_car(al_cdr(F))) andalso
                    (not al_null(al_car(al_cdr(F))))) of
                    true ->
                        Tname = string:lowercase(al_str(al_car(al_cdr(F)))),
                        Op = xal_import_opts(al_cdr(al_cdr(F)), nil, nil, nil),
                        Names = case al_truthy(al_car(Op)) of
                            true -> nil;
                            false -> case al_truthy(al_car(al_cdr(Op))) of
                                true -> xal_sym_names_lower(al_cdr(al_cdr(Op)), nil);
                                false -> al_map_get_or(ModExps, Tname, nil)
                            end
                        end,
                        xal_imported_descs(Names, Tname, Acc);
                    false -> Acc
                end
            )
    end.

%% Pairs each name of `names` with its `imported <mod>/<name>` description.
% -spec xal_imported_descs(xal_strlist(), string(), list(any())) -> list(any()).
xal_imported_descs(Names, Tname, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            xal_imported_descs(
                al_cdr(Names),
                Tname,
                al_cons(al_cons(al_car(Names), ("imported " ++ Tname ++ "/" ++ al_car(Names))), Acc)
            )
    end.

%% Enforce that every module and struct/data/type name across the manifest is defined by at most one unit.
% -spec xal_xif_dup_check(integer(), integer(), xal_idxvecmap(), xal_strlist(), #{string() => any()}) -> any().
xal_xif_dup_check(I, N, Imap, Paths, Seen) ->
    case (I >= N) of
        true -> xal_xu_coherence(N, Imap, Paths);
        false ->
            R = xal_xif_dup_metas(al_at(maps:get(I, Imap, nil), 1), I, Paths, Seen),
            case al_truthy(al_car(R)) of
                true -> al_car(R);
                false -> xal_xif_dup_check(al_wrap((I + 1)), N, Imap, Paths, al_cdr(R))
            end
    end.

%% Index XIF1 trigger tokens to the list of unit indices that provide matching struct/data metadata.
% -spec xal_xif_index_trigs(xal_strlist(), integer(), #{string() => xal_intlist()}) -> #{string() => xal_intlist()}.
xal_xif_index_trigs(Trigs, Idx, Tmap) ->
    case (Trigs =:= nil orelse Trigs =:= []) of
        true -> Tmap;
        false ->
            xal_xif_index_trigs(
                al_cdr(Trigs),
                Idx,
                al_put(Tmap, al_car(Trigs), al_cons(Idx, al_map_get_or(Tmap, al_car(Trigs), nil)))
            )
    end.

%% Index XIF1 typed/unique function signatures by full name and by module prefix (supporting hierarchical modules a/b/fn).
% -spec xal_xif_index_sigs(xal_veclist(), integer(), xal_vecmap(), #{string() => xal_strlist()}) -> list().
xal_xif_index_sigs(Sigs, Idx, Smap, Msmap) ->
    case (Sigs =:= nil orelse Sigs =:= []) of
        true -> al_vec([Smap, Msmap]);
        false ->
            Sg = al_car(Sigs),
            Nm = al_at(Sg, 0),
            Sl = xal_xif_last_slash(Nm, 0, al_len(Nm), -1),
            Nms = case (Sl > 0) of
                true -> al_put(Msmap, al_sub(Nm, 0, Sl), al_cons(Nm, al_map_get_or(Msmap, al_sub(Nm, 0, Sl), nil)));
                false -> Msmap
            end,
            xal_xif_index_sigs(
                al_cdr(Sigs),
                Idx,
                al_put(Smap, Nm, al_vec([Idx, al_at(Sg, 1), al_at(Sg, 2)])),
                Nms
            )
    end.

%% Build the cross-module trigger, signature, and module-prefix maps across all loaded XIF1 interfaces.
% -spec xal_xif_index_loop(integer(), integer(), xal_idxvecmap(), #{string() => xal_intlist()}, xal_vecmap(), #{string() => xal_strlist()}) -> list().
xal_xif_index_loop(I, N, Imap, Tmap, Smap, Msmap) ->
    case (I >= N) of
        true -> al_vec([Tmap, Smap, Msmap]);
        false ->
            Rec = maps:get(I, Imap, nil),
            Tm2 = xal_xif_index_trigs(al_at(Rec, 0), I, Tmap),
            Sm = xal_xif_index_sigs(al_at(Rec, 2), I, Smap, Msmap),
            xal_xif_index_loop(al_wrap((I + 1)), N, Imap, Tm2, al_at(Sm, 0), al_at(Sm, 1))
    end.

%% Interface context vec: 0:imap 1:trig-map 2:sig-map 3:module-prefix sig-name map 4:stdlib-override set 5:pins 6:t21-info
% -spec xal_xif_context(xal_idxvecmap(), integer(), xal_strset()) -> list().
xal_xif_context(Imap, N, Ovr) ->
    Ix = xal_xif_index_loop(0, N, Imap, #{}, #{}, #{}),
    al_vec([Imap, al_at(Ix, 0), al_at(Ix, 1), al_at(Ix, 2), Ovr, nil, xal_t21a_build_info(Imap)]).

%% Lowercased user top-level definition names that shadow a stdlib export (`std` = gmap0 keys), so callers in
%% other units stop treating them as the read-only builtin borrows (`xif-ustd` items, U4).
% -spec xal_stdlib_overrides(xal_veclist(), xal_intmap(), xal_strset()) -> xal_strset().
xal_stdlib_overrides(Sums, Std, Acc) ->
    case (Sums =:= nil orelse Sums =:= []) of
        true -> Acc;
        false ->
            Tbin = al_at(al_car(Sums), 4),
            xal_stdlib_overrides(al_cdr(Sums), Std, xal_stdlib_overrides_bin(Tbin, 0, al_len(Tbin), Std, Acc))
    end.

%% Add every name of one packed `top-ord` table (u32-length name + u32 arity) that is also a stdlib export.
% -spec xal_stdlib_overrides_bin(string(), integer(), integer(), xal_intmap(), xal_strset()) -> xal_strset().
xal_stdlib_overrides_bin(Tbin, Pos, N, Std, Acc) ->
    case (Pos >= N) of
        true -> Acc;
        false ->
            {values, Nm, P1} = xal_read_str_at(Tbin, Pos),
            Low = string:lowercase(Nm),
            xal_stdlib_overrides_bin(
                Tbin,
                al_wrap((P1 + 4)),
                N,
                Std,
                case maps:is_key(Low, Std) of
                    true -> al_put(Acc, Low, true);
                    false -> Acc
                end
            )
    end.

%% Arity map of generated/typed names so unqualified siblings resolve as externs
% -spec xal_xif_seed_gmap(xal_strlist(), xal_vecmap(), xal_intmap()) -> xal_intmap().
xal_xif_seed_gmap(Names, Smap, Gmap) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Gmap;
        false ->
            Nm = al_car(Names),
            xal_xif_seed_gmap(
                al_cdr(Names),
                Smap,
                case maps:is_key(Nm, Gmap) of
                    true -> Gmap;
                    false -> al_put(Gmap, Nm, al_at(maps:get(Nm, Smap, nil), 1))
                end
            )
    end.

%% Collect the set of signature names defined by the current unit so it never imports its own XIF stubs.
% -spec xal_xif_self_names(xal_veclist(), xal_strset()) -> xal_strset().
xal_xif_self_names(Sigs, Acc) ->
    case (Sigs =:= nil orelse Sigs =:= []) of
        true -> Acc;
        false -> xal_xif_self_names(al_cdr(Sigs), al_put(Acc, al_at(al_car(Sigs), 0), true))
    end.

%% Record all sibling unit indices (excluding self) triggered by a referenced symbol.
% -spec xal_xif_add_idxs(xal_intlist(), integer(), xal_idxset()) -> xal_idxset().
xal_xif_add_idxs(Idxs, Self, Mods) ->
    case (Idxs =:= nil orelse Idxs =:= []) of
        true -> Mods;
        false ->
            xal_xif_add_idxs(
                al_cdr(Idxs),
                Self,
                case (al_car(Idxs) =:= Self) of
                    true -> Mods;
                    false -> al_put(Mods, al_car(Idxs), true)
                end
            )
    end.

%% Record a referenced sibling XIF1 signature name when owned by a different unit, validating its producer's t21 marker.
% -spec xal_xif_add_sig(string(), integer(), list(), xal_strset()) -> xal_strset().
xal_xif_add_sig(Nm, Self, Ictx, Sigs) ->
    Rec = maps:get(Nm, al_at(Ictx, 2), nil),
    case (al_truthy(Rec) andalso (not (al_at(Rec, 0) =:= Self))) of
        true ->
            xal_t21a_chk_producer(al_at(Rec, 0), Ictx),
            al_put(Sigs, Nm, true);
        false -> Sigs
    end.

%% Record all sibling XIF1 signature names exported by an imported module.
% -spec xal_xif_add_sig_names(xal_strlist(), integer(), list(), xal_strset()) -> xal_strset().
xal_xif_add_sig_names(Names, Self, Ictx, Sigs) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Sigs;
        false -> xal_xif_add_sig_names(al_cdr(Names), Self, Ictx, xal_xif_add_sig(al_car(Names), Self, Ictx, Sigs))
    end.

%% Look up unit indices triggered by `tok` (also matching the base type name when `tok` carries a `!` or `&` prefix).
% -spec xal_xif_trig_idxs(string(), #{string() => xal_intlist()}) -> xal_intlist().
xal_xif_trig_idxs(Tok, Tmap) ->
    Hit = al_map_get_or(Tmap, Tok, nil),
    case ((Hit =:= nil orelse Hit =:= []) andalso
        (al_len(Tok) > 1) andalso
        ((al_at(Tok, 0) =:= 33) orelse (al_at(Tok, 0) =:= 38))) of
        true -> al_map_get_or(Tmap, al_sub(Tok, 1, al_len(Tok)), nil);
        false -> Hit
    end.

%% Scan a unit's external candidate tokens to find which sibling XIF1 metas and typed signatures it depends on.
% -spec xal_xif_scan_cands(string(), integer(), integer(), integer(), list(), xal_idxset(), xal_strset()) -> list().
xal_xif_scan_cands(Cbin, Pos, N, Self, Ictx, Mods, Sigs) ->
    case (Pos >= N) of
        true -> al_vec([Mods, Sigs]);
        false ->
            {values, Tok, Np} = xal_read_str_at(Cbin, Pos),
            xal_xif_scan_cands(
                Cbin,
                Np,
                N,
                Self,
                Ictx,
                xal_xif_add_idxs(xal_xif_trig_idxs(Tok, al_at(Ictx, 1)), Self, Mods),
                xal_xif_add_sig(Tok, Self, Ictx, Sigs)
            )
    end.

%% Scan locally-defined symbol tokens against the XIF1 trigger map only so sibling type/struct/data metas stay visible.
% -spec xal_xif_scan_meta_trigs(string(), integer(), integer(), integer(), #{string() => xal_intlist()}, xal_idxset()) -> xal_idxset().
xal_xif_scan_meta_trigs(Pbin, Pos, N, Self, Tmap, Mods) ->
    case (Pos >= N) of
        true -> Mods;
        false ->
            {values, Tok, Np} = xal_read_str_at(Pbin, Pos),
            xal_xif_scan_meta_trigs(
                Pbin,
                Np,
                N,
                Self,
                Tmap,
                xal_xif_add_idxs(xal_xif_trig_idxs(Tok, Tmap), Self, Mods)
            )
    end.

%% Scan a unit's imported module names to include their 'mod:<m>' metadata triggers and exported XIF1 signatures.
% -spec xal_xif_scan_imports(string(), integer(), integer(), integer(), list(), xal_idxset(), xal_strset()) -> list().
xal_xif_scan_imports(Ibin, Pos, N, Self, Ictx, Mods, Sigs) ->
    case (Pos >= N) of
        true -> al_vec([Mods, Sigs]);
        false ->
            {values, M, Np} = xal_read_str_at(Ibin, Pos),
            xal_xif_scan_imports(
                Ibin,
                Np,
                N,
                Self,
                Ictx,
                xal_xif_add_idxs(al_map_get_or(al_at(Ictx, 1), ("mod:" ++ M), nil), Self, Mods),
                xal_xif_add_sig_names(al_map_get_or(al_at(Ictx, 3), M, nil), Self, Ictx, Sigs)
            )
    end.

%% Format all referenced sibling units' metadata S-expressions into (xif-meta ...) entries, validating each producer.
% -spec xal_xif_meta_items(xal_intlist(), list(), xal_strlist()) -> xal_strlist().
xal_xif_meta_items(Idxs, Ictx, Acc) ->
    case (Idxs =:= nil orelse Idxs =:= []) of
        true -> Acc;
        false ->
            xal_t21a_chk_producer(al_car(Idxs), Ictx),
            xal_xif_meta_items(
                al_cdr(Idxs),
                Ictx,
                xal_xif_meta_items_one(al_at(maps:get(al_car(Idxs), al_at(Ictx, 0), nil), 1), Acc)
            )
    end.

%% Wrap each public raw metadata S-expression from one sibling unit in an '(xif-meta ...)' form, skipping linker-only private __xa_data_base
%% reservations and the Wave-T14 __xa_tgen_retry marker.
% -spec xal_xif_meta_items_one(xal_strlist(), xal_strlist()) -> xal_strlist().
xal_xif_meta_items_one(Metas, Acc) ->
    case (Metas =:= nil orelse Metas =:= []) of
        true -> Acc;
        false -> case (al_truthy(string_eq_at(al_car(Metas), 0, "(__xa_data_base")) orelse
            al_truthy(string_eq_at(al_car(Metas), 0, "(__xa_tgen_retry"))) of
            true -> xal_xif_meta_items_one(al_cdr(Metas), Acc);
            false -> xal_xif_meta_items_one(al_cdr(Metas), al_cons(("(xif-meta " ++ al_car(Metas) ++ ")\n"), Acc))
        end
    end.

%% Format sorted referenced sibling signatures into '(xif-sig "<name>" <arity> <stub>)' entries with escaped string literals.
% -spec xal_xif_sig_items(xal_strlist(), xal_vecmap(), xal_strlist()) -> xal_strlist().
xal_xif_sig_items(Names, Smap, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            R = maps:get(al_car(Names), Smap, nil),
            xal_xif_sig_items(
                al_cdr(Names),
                Smap,
                al_cons(bytes_concat(["(xif-sig ", format_sexp(al_car(Names)), " ", al_str(al_at(R, 1)), " ", al_at(R, 2), ")\n"]), Acc)
            )
    end.

%% Pair each fixnum unit index with a dummy value so xal-sort-by-car-fx can sort indices.
% -spec xal_xif_pairs(xal_intlist(), list(xal_intpair())) -> list(xal_intpair()).
xal_xif_pairs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xal_xif_pairs(al_cdr(Xs), al_cons(al_cons(al_car(Xs), 0), Acc))
    end.

%% Extract the sorted fixnum unit indices back out of dummy-paired tuples.
% -spec xal_xif_cars(list({A, B}), list(A)) -> list(A).
xal_xif_cars(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_xif_cars(al_cdr(Xs), al_cons(al_car(al_car(Xs)), Acc))
    end.

%% Sort a list of unit indices ascending for deterministic XIF1 metadata ordering and cache keys.
% -spec xal_xif_sort_fx(xal_intlist()) -> xal_intlist().
xal_xif_sort_fx(Xs) ->
    xal_xif_cars(xal_sort_by_car_fx(xal_xif_pairs(Xs, nil)), nil).

%% Explicit-stack walk collecting the lowercased names of every non-nil symbol in a parsed S-expression.
% -spec xal_xif_syms_loop(any(), xal_strlist()) -> xal_strlist().
xal_xif_syms_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            case (is_list(X) andalso X =/= []) of
                true -> xal_xif_syms_loop([al_car(X) | al_cons(al_cdr(X), al_cdr(Stk))], Acc);
                false -> case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
                    true -> xal_xif_syms_loop(al_cdr(Stk), al_cons(string:lowercase(al_str(X)), Acc));
                    false -> xal_xif_syms_loop(al_cdr(Stk), Acc)
                end
            end
    end.

%% The same walk, also taking string atoms as names. A Wave-T9C trait or impl record spells its trait, its
%% target type and its methods as strings, and they are exactly the triggers of every unit that declares or
%% implements that trait, so pulling one of those records must pull all of them: a unit that sees only some
%% of the program's impls would dispatch differently depending on manifest order.
% -spec xal_xif_syms_str_loop(any(), xal_strlist()) -> xal_strlist().
xal_xif_syms_str_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            case (is_list(X) andalso X =/= []) of
                true -> xal_xif_syms_str_loop([al_car(X) | al_cons(al_cdr(X), al_cdr(Stk))], Acc);
                false -> case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
                    true -> xal_xif_syms_str_loop(al_cdr(Stk), al_cons(string:lowercase(al_str(X)), Acc));
                    false -> case (is_list(X) andalso (al_len(X) > 0)) of
                        true -> xal_xif_syms_str_loop(al_cdr(Stk), al_cons(string:lowercase(X), Acc));
                        false -> xal_xif_syms_str_loop(al_cdr(Stk), Acc)
                    end
                end
            end
    end.

%% Trigger tokens of one pulled metadata or stub text: symbols everywhere, and the string-spelled names of a
%% Wave-T9C trait or impl record as well.
% -spec xal_xif_meta_trig_syms(string()) -> xal_strlist().
xal_xif_meta_trig_syms(Txt) ->
    R = al_try_parse_lisp(Txt),
    case (not (al_at(R, 0) =:= ok)) of
        true -> nil;
        false -> case (al_truthy(string_eq_at(Txt, 0, "(__xa_trait_meta")) orelse
            al_truthy(string_eq_at(Txt, 0, "(__xa_impl_meta"))) of
            true -> xal_xif_syms_str_loop([al_at(R, 1)], nil);
            false -> xal_xif_syms_loop([al_at(R, 1)], nil)
        end
    end.

%% Seed the transitive meta closure with the stub text of every pulled sibling signature and the metas of
%% every sibling unit a direct trigger already pulled.
% -spec xal_xif_closure_seed(xal_strlist(), xal_vecmap(), xal_intlist(), xal_idxvecmap(), xal_strlist()) -> xal_strlist().
xal_xif_closure_seed(Snames, Smap, Idxs, Imap, Acc) ->
    case (not (Snames =:= nil orelse Snames =:= [])) of
        true -> xal_xif_closure_seed(
            al_cdr(Snames),
            Smap,
            Idxs,
            Imap,
            al_cons(al_at(maps:get(al_car(Snames), Smap, nil), 2), Acc)
        );
        false -> case (not (Idxs =:= nil orelse Idxs =:= [])) of
            true -> xal_xif_closure_seed(
                nil,
                Smap,
                al_cdr(Idxs),
                Imap,
                (al_at(maps:get(al_car(Idxs), Imap, nil), 1) ++ Acc)
            );
            false -> Acc
        end
    end.

%% Pull each not-yet-pulled sibling unit (never self) providing a trigger, queueing its metas; returns (mods . texts).
% -spec xal_xif_closure_idxs(xal_intlist(), integer(), xal_idxvecmap(), xal_idxset(), xal_strlist()) -> any().
xal_xif_closure_idxs(Idxs, Self, Imap, Mods, Texts) ->
    case (Idxs =:= nil orelse Idxs =:= []) of
        true -> al_cons(Mods, Texts);
        false -> case ((al_car(Idxs) =:= Self) orelse maps:is_key(al_car(Idxs), Mods)) of
            true -> xal_xif_closure_idxs(al_cdr(Idxs), Self, Imap, Mods, Texts);
            false -> xal_xif_closure_idxs(
                al_cdr(Idxs),
                Self,
                Imap,
                al_put(Mods, al_car(Idxs), true),
                (al_at(maps:get(al_car(Idxs), Imap, nil), 1) ++ Texts)
            )
        end
    end.

%% Resolve every symbol token against the trigger map, pulling the units that define them; returns (mods . texts).
% -spec xal_xif_closure_add(xal_strlist(), integer(), list(), xal_idxset(), xal_strlist()) -> any().
xal_xif_closure_add(Toks, Self, Ictx, Mods, Texts) ->
    case (Toks =:= nil orelse Toks =:= []) of
        true -> al_cons(Mods, Texts);
        false ->
            R = xal_xif_closure_idxs(
                xal_xif_trig_idxs(al_car(Toks), al_at(Ictx, 1)),
                Self,
                al_at(Ictx, 0),
                Mods,
                Texts
            ),
            xal_xif_closure_add(al_cdr(Toks), Self, Ictx, al_car(R), al_cdr(R))
    end.

%% Worklist closure: a type alias, struct, or data name mentioned by a pulled stub or meta pulls its defining
%% unit's metas too, so a `!T` alias defined in a third unit still expands in the caller's stubs (U7).
% -spec xal_xif_meta_closure(xal_strlist(), integer(), list(), xal_idxset()) -> xal_idxset().
xal_xif_meta_closure(Texts, Self, Ictx, Mods) ->
    case (Texts =:= nil orelse Texts =:= []) of
        true -> Mods;
        false ->
            R = xal_xif_closure_add(xal_xif_meta_trig_syms(al_car(Texts)), Self, Ictx, Mods, al_cdr(Texts)),
            xal_xif_meta_closure(al_cdr(R), Self, Ictx, al_car(R))
    end.

%% Collect the caller's external references that some user unit defines over a stdlib export (U4).
% -spec xal_xif_ustd_scan(string(), integer(), integer(), xal_strset(), xal_strset()) -> xal_strset().
xal_xif_ustd_scan(Cbin, Pos, N, Ovr, Acc) ->
    case (Pos >= N) of
        true -> Acc;
        false ->
            {values, Tok, Np} = xal_read_str_at(Cbin, Pos),
            xal_xif_ustd_scan(
                Cbin,
                Np,
                N,
                Ovr,
                case maps:is_key(string:lowercase(Tok), Ovr) of
                    true -> al_put(Acc, Tok, true);
                    false -> Acc
                end
            )
    end.

%% Format `(xif-ustd "<name>")` items: the named stdlib function is a sibling unit's user definition.
% -spec xal_xif_ustd_items(xal_strlist(), xal_strlist()) -> xal_strlist().
xal_xif_ustd_items(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            xal_xif_ustd_items(
                al_cdr(Names),
                al_cons(bytes_concat(["(xif-ustd ", format_sexp(al_car(Names)), ")\n"]), Acc)
            )
    end.

%% Metadata texts of a set of pulled sibling units, in index order.
% -spec xal_xif_mods_metas(xal_intlist(), xal_idxvecmap(), xal_strlist()) -> xal_strlist().
xal_xif_mods_metas(Idxs, Imap, Acc) ->
    case (Idxs =:= nil orelse Idxs =:= []) of
        true -> Acc;
        false -> xal_xif_mods_metas(al_cdr(Idxs), Imap, (al_at(maps:get(al_car(Idxs), Imap, nil), 1) ++ Acc))
    end.

%% Add the mangled impl-helper names of one `__xa_impl_meta` text that some sibling unit actually defines.
% -spec xal_xif_impl_names_of(string(), xal_vecmap(), xal_strset()) -> xal_strset().
xal_xif_impl_names_of(M, Smap, Acc) ->
    R = al_try_parse_lisp(M),
    case (not (al_at(R, 0) =:= ok)) of
        true -> Acc;
        false ->
            Fs = al_at(R, 1),
            F = case (is_list(Fs) andalso Fs =/= []) of
                true -> al_car(Fs);
                false -> nil
            end,
            case ((is_list(F) andalso F =/= []) andalso (xal_list_len(F) >= 4)) of
                true -> xal_xif_impl_names_loop(al_nth(3, F), Smap, Acc);
                false -> Acc
            end
    end.

%% Collect each `("<method>" "<mangled>")` pair's mangled name that the manifest's signature map knows.
% -spec xal_xif_impl_names_loop(any(), xal_vecmap(), xal_strset()) -> xal_strset().
xal_xif_impl_names_loop(Ps, Smap, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false ->
            P = al_car(Ps),
            Nm = case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P)) andalso is_list(al_nth(1, P))) of
                true -> al_nth(1, P);
                false -> nil
            end,
            xal_xif_impl_names_loop(
                al_cdr(Ps),
                Smap,
                case (al_truthy(Nm) andalso maps:is_key(Nm, Smap)) of
                    true -> al_put(Acc, Nm, true);
                    false -> Acc
                end
            )
    end.

%% Fold every `__xa_impl_meta` of the pulled sibling units into the set of mangled impl-helper names.
% -spec xal_xif_impl_names(xal_strlist(), xal_vecmap(), xal_strset()) -> xal_strset().
xal_xif_impl_names(Metas, Smap, Acc) ->
    case (Metas =:= nil orelse Metas =:= []) of
        true -> Acc;
        false ->
            xal_xif_impl_names(
                al_cdr(Metas),
                Smap,
                case al_truthy(string_eq_at(al_car(Metas), 0, "(__xa_impl_meta")) of
                    true -> xal_xif_impl_names_of(al_car(Metas), Smap, Acc);
                    false -> Acc
                end
            )
    end.

%% Encode a sorted name list the way a unit's candidate-reference binary does (u32 length, then bytes).
% -spec xal_xif_names_bin(xal_strlist(), xal_strlist()) -> string().
xal_xif_names_bin(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xal_xif_names_bin(al_cdr(Names), al_cons((bytes_u32(al_len(al_car(Names))) ++ al_car(Names)), Acc))
    end.

%% Sibling units whose metas module `self` pulls (direct triggers from external and locally-pruned tokens, imports, and
%% the transitive meta closure), the sorted sibling signature names it references, the mangled Wave-T9C impl-helper
%% names those units publish plus every name a pulled Wave-T14 template mentions or a pulled refinement mark calls
%% (Wave-T18D), and the externs its link lists declare: `(vec mods snames extra-ref-bin link-map)`. A unit that calls a trait method never spells an impl
%% helper, because Pass B rewrites the call to one only after the linker has fixed the unit's externs and stubs, so
%% those names are added here or the direct dispatch would reach an undeclared symbol.
% -spec xal_xif_mods_for(integer(), string(), string(), string(), list()) -> list().
xal_xif_mods_for(Self, Cbin, Pbin, Ibin, Ictx) ->
    R1 = xal_xif_scan_cands(Cbin, 0, al_len(Cbin), Self, Ictx, #{}, #{}),
    M1 = case (al_len(Pbin) =:= 0) of
        true -> al_at(R1, 0);
        false -> xal_xif_scan_meta_trigs(Pbin, 0, al_len(Pbin), Self, al_at(Ictx, 1), al_at(R1, 0))
    end,
    R2 = case (al_len(Ibin) =:= 0) of
        true -> al_vec([M1, al_at(R1, 1)]);
        false -> xal_xif_scan_imports(Ibin, 0, al_len(Ibin), Self, Ictx, M1, al_at(R1, 1))
    end,
    Snames = xal_sort_str_list(maps:keys(al_at(R2, 1))),
    Seed = xal_xif_closure_seed(Snames, al_at(Ictx, 2), maps:keys(al_at(R2, 0)), al_at(Ictx, 0), nil),
    Tg = xal_tgen_extend(
        Self,
        Ictx,
        xal_xif_meta_closure(Seed, Self, Ictx, al_at(R2, 0)),
        al_at(R2, 1),
        #{},
        0,
        xal_tgen_bin_names(Pbin, 0, al_len(Pbin), #{})
    ),
    Mods = al_at(Tg, 0),
    Mk = xal_xif_mark_sig_names(
        xal_xif_mods_metas(xal_xif_sort_fx(maps:keys(Mods)), al_at(Ictx, 0), nil),
        al_at(Ictx, 2),
        #{}
    ),
    Snames2 = xal_sort_str_list(maps:keys(xal_xif_union_keys(maps:keys(Mk), al_at(Tg, 1)))),
    Impls = xal_sort_str_list(
        maps:keys(xal_xif_impl_names(
            xal_xif_mods_metas(xal_xif_sort_fx(maps:keys(Mods)), al_at(Ictx, 0), nil),
            al_at(Ictx, 2),
            #{}
        ))
    ),
    Xnames = xal_sort_str_list(maps:keys(xal_xif_union_keys(Impls, xal_xif_union_keys(maps:keys(Mk), al_at(Tg, 2))))),
    al_vec([
        Mods,
        case (Impls =:= nil orelse Impls =:= []) of
            true -> Snames2;
            false -> xal_sort_str_list((Impls ++ Snames2))
        end,
        case (Xnames =:= nil orelse Xnames =:= []) of
            true -> "";
            false -> xal_xif_names_bin(Xnames, nil)
        end,
        xal_tgen_link_map(al_at(Tg, 3), #{})
    ]).

%% Adds to `acc` every sibling signature name (a key of `smap`) that the slot-5 refinement predicate of a pulled
%% `__xa_type_meta` calls, so a unit importing a refined alias whose predicate calls a helper of the declaring
%% unit also receives that helper's stub.
% -spec xal_xif_mark_sig_names(xal_strlist(), xal_vecmap(), xal_strset()) -> xal_strset().
xal_xif_mark_sig_names(Metas, Smap, Acc) ->
    case (Metas =:= nil orelse Metas =:= []) of
        true -> Acc;
        false ->
            xal_xif_mark_sig_names(
                al_cdr(Metas),
                Smap,
                case al_truthy(string_eq_at(al_car(Metas), 0, "(__xa_type_meta")) of
                    true ->
                        R = al_try_parse_lisp(al_car(Metas)),
                        case ((al_at(R, 0) =:= ok) andalso
                            al_pairp(al_at(R, 1)) andalso
                            al_pairp(al_car(al_at(R, 1))) andalso
                            (xal_list_len(al_car(al_at(R, 1))) =:= 6) andalso
                            al_pairp(al_nth(5, al_car(al_at(R, 1))))) of
                            true -> xal_xif_mark_syms([al_nth(5, al_car(al_at(R, 1)))], Smap, Acc, 0);
                            false -> Acc
                        end;
                    false -> Acc
                end
            )
    end.

%% Worklist worker of `xal-xif-mark-sig-names` over one mark's nodes (bounded by the mark node budget).
% local
% -spec xal_xif_mark_syms(list(), xal_vecmap(), xal_strset(), integer()) -> xal_strset().
xal_xif_mark_syms(Stk, Smap, Acc, N) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (N > 4096)) of
        true -> Acc;
        false -> case al_pairp(al_car(Stk)) of
            true -> xal_xif_mark_syms(
                [al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))],
                Smap,
                Acc,
                al_wrap((N + 1))
            );
            false -> case (is_atom(al_car(Stk)) andalso
                (not al_null(al_car(Stk))) andalso
                maps:is_key(al_str(al_car(Stk)), Smap)) of
                true -> xal_xif_mark_syms(al_cdr(Stk), Smap, al_put(Acc, al_str(al_car(Stk)), true), al_wrap((N + 1)));
                false -> xal_xif_mark_syms(al_cdr(Stk), Smap, Acc, al_wrap((N + 1)))
            end
        end
    end.

%% A name set holding a list's names and a set's keys.
% -spec xal_xif_union_keys(xal_strlist(), xal_strset()) -> xal_strset().
xal_xif_union_keys(Xs, Set) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Set;
        false -> xal_xif_union_keys(al_cdr(Xs), al_put(Set, al_car(Xs), true))
    end.

%% Only the `(xif-meta ...)` items module `self`'s compile receives grouped by producer (or "" when none), the input of interface phase 2.
% -spec xal_xif_meta_text_for(integer(), string(), string(), string(), list()) -> string().
xal_xif_meta_text_for(Self, Cbin, Pbin, Ibin, Ictx) ->
    xal_t21a_meta_text_for(al_at(xal_xif_mods_for(Self, Cbin, Pbin, Ibin, Ictx), 0), Ictx).

%% Phase-2 sibling items for module `self`. While some unit's isolated interface still names a sibling newtype without
%% the t21 marker only its own phase-2 re-derivation adds (`xal-t21a-any-pending-p`), those producers' groups are
%% marked as this build's own (`xal-t21a-relax-pending`), so mutually dependent units refine in the same round; the
%% strict producer check still runs on the final interfaces every object compile reads (fail closed).
% -spec xal_xif_meta_text_refine(integer(), string(), string(), string(), list()) -> string().
xal_xif_meta_text_refine(Self, Cbin, Pbin, Ibin, Ictx) ->
    xal_xif_meta_text_for(
        Self,
        Cbin,
        Pbin,
        Ibin,
        case al_truthy(xal_t21a_any_pending_p(Ictx)) of
            true -> xal_t21a_relax_pending(Ictx);
            false -> Ictx
        end
    ).

%% Interface item text for module `self` (or "" when it references no sibling interface names)
% -spec xal_xif_text_for(integer(), string(), string(), string(), list()) -> string().
xal_xif_text_for(Self, Cbin, Pbin, Ibin, Ictx) ->
    xal_xif_text_of(xal_xif_mods_for(Self, Cbin, Pbin, Ibin, Ictx), Cbin, Ictx).

%% Interface item text grouped by producer with `(xif-unit ...)` boundaries, from an already computed `xal-xif-mods-for` result.
% -spec xal_xif_text_of(list(), string(), list()) -> string().
xal_xif_text_of(Ms, Cbin, Ictx) ->
    Mods = al_at(Ms, 0),
    Snames = al_at(Ms, 1),
    Ustd = xal_xif_ustd_scan(Cbin, 0, al_len(Cbin), al_at(Ictx, 4), #{}),
    case ((xal_list_len(maps:keys(Mods)) =:= 0) andalso
        (Snames =:= nil orelse Snames =:= []) andalso
        (xal_list_len(maps:keys(Ustd)) =:= 0)) of
        true -> "";
        false -> xal_t21a_text_of(Mods, Snames, Ustd, Ictx)
    end.

%% Drop extern entries shadowed by a unit's own XIF1-declared generated or typed definitions.
% -spec xal_xif_drop_self(list({string(), V}), xal_strset(), list({string(), V})) -> list({string(), V}).
xal_xif_drop_self(Exts, SelfNames, Acc) ->
    case (Exts =:= nil orelse Exts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xal_xif_drop_self(
                al_cdr(Exts),
                SelfNames,
                case maps:is_key(al_car(al_car(Exts)), SelfNames) of
                    true -> Acc;
                    false -> al_cons(al_car(Exts), Acc)
                end
            )
    end.

%% Combine per-unit structural declaration hashes into one manifest-wide hash for cache coherence.
% -spec xal_collect_global_decls_h16(xal_veclist(), boolean(), xal_strlist()) -> string().
xal_collect_global_decls_h16(Sums, HasAny, Acc) ->
    case (Sums =:= nil orelse Sums =:= []) of
        true ->
            case al_truthy(HasAny) of
                true -> xal_hash16_multi(lists:reverse(Acc));
                false -> ""
            end;
        false ->
            Dbin = al_at(al_car(Sums), 7),
            xal_collect_global_decls_h16(
                al_cdr(Sums),
                case HasAny of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (al_len(Dbin) > 0)
                end,
                al_cons(Dbin, Acc)
            )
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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

