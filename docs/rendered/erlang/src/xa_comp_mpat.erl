% [Alien pure view (erlang) | 164 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_mpat_hn/1, xa_mpat_rec_p/1, xa_mpat_ty_p/1, xa_mpat_many/1, xa_mpat_mark/2, xa_mpat_rec_items/2, xa_mpat_bad_field/1, xa_mpat_tnil_p/1, xa_mpat_tnil_err/3, xa_mpat_parse_dflt/2, xa_mpat_parse_field/1, xa_mpat_parse_fields/3, xa_mpat_parse_rec/1, xa_mpat_parse_ty/1, xa_mpat_field_subs/2, xa_mpat_has_dflt_p/1, xa_mpat_kids/1, xa_mpat_validate_loop/2, xa_mpat_chk_var_binders/2, xa_mpat_has_loop/2, xa_mpat_rich_p/1, xa_mpat_has_rec_p/1, xa_mpat_view_eval/3, xa_mpat_view_list/4, xa_mpat_view_cont/3, xa_mpat_view_scls/3, xa_mpat_binders/3, xa_mpat_field_item/2, xa_mpat_field_items/3, xa_mpat_decompose/1, xa_mpat_recompose/2, xa_mpat_cross_one/3, xa_mpat_cross/3, xa_mpat_recompose_all/3, xa_mpat_alts_eval/2, xa_mpat_alts_cont/2, xa_mpat_untestable/1, xa_mpat_fix_test/1, xa_mpat_tt_prim/2, xa_mpat_tt_variants/5, xa_mpat_tt_nominal/4, xa_mpat_tt_name/4, xa_mpat_refine_form_p/1, xa_mpat_tt_rec_start/5, xa_mpat_tt_rec_next/4, xa_mpat_tt_rec_done/1, xa_mpat_count_expr/2, xa_mpat_tt_eval/5, xa_mpat_tt_cont/4, xa_mpat_type_test/4, xa_mpat_wild_p/1, xa_mpat_fsdx/5, xa_mpat_pc_slots/9, xa_mpat_vref_reads/4, xa_mpat_var_sds/7, xa_mpat_pc_nominal/8, xa_mpat_nom_in_stbl_p/2, xa_mpat_rawt_nonnil_loop/3, xa_mpat_rawt_nonnil_p/2, xa_mpat_rejects_nil_p/3, xa_mpat_srt_fields_loop/2, xa_mpat_srt_rec/1, xa_mpat_field_hkind/4, xa_mpat_pc_fields/11, xa_mpat_pc_record/8, xa_mpat_pc_field/6, xa_mpat_pc_pat/6, xa_mpat_pc_loop/6, xa_mpat_pc_dflts/5, xa_mpat_probe/4, xa_mpat_fold/3, xa_mpat_out_of/2, xa_mpat_outs_for/4, xa_mpat_succ/2, xa_mpat_fail/1, xa_mpat_alt_codes/7, xa_mpat_gensyms/3, xa_mpat_chain_alts/4, xa_mpat_msrc/3, xa_mpat_site_binds/5, xa_mpat_pk_slots/4, xa_mpat_syms_in/2, xa_mpat_needed_binds/3, xa_mpat_let_star_/2, xa_mpat_simple_arm/8, xa_mpat_trivial_fail_p/1, xa_mpat_count_tests/2, xa_mpat_small_expr_loop/3, xa_mpat_small_expr_p/2, xa_mpat_direct_rec_arm/6, xa_mpat_mv_wrap/9, xa_mpat_rich_arm/7, xa_mpat_mv_arm/9, xa_mpat_irref_p/3, xa_mpat_all_irref_p/3, xa_mpat_sum_atom/1, xa_mpat_sum_nominal/4, xa_mpat_sum_eval/4, xa_mpat_sum_cont/4, xa_mpat_summary/3, xa_mpat_sum_data/1, xa_mpat_sum_data_loop/2, xa_mpat_sum_datas/2, xa_mpat_data_scls/4, xa_mpat_missing_vars/5, xa_mpat_adt_info/5, xa_mpat_syn_p/1, xa_mpat_top_data/2, xa_mpat_top_alts/3, xa_mpat_scan_scls/6, xa_mpat_scan_alts/7, xa_mpat_match_kind/2, xa_mpat_desyn_clauses/2, xa_mpat_rich_loop/9, xa_mpat_priors/4, xa_mpat_typed_arm/11, xa_mpat_typed_loop/11, xa_mpat_count_rec_fields/5, xa_mpat_run_key_stats/5, xa_mpat_select_hoist/5, xa_mpat_alloc_fcache/6, xa_mpat_chunk_arms/7, xa_mpat_flush_run/4, xa_mpat_compile_rec_run/8, xa_mpat_compile_chunks/8, xa_mpat_summaries/4, xa_mpat_mexh_arms/5, xa_mpat_syn_split/1, xa_mpat_expand_match/5, xa_mpat_validate_all/2, xa_mpat_bform_name_p/1, xa_mpat_var_ok_p/1, xa_mpat_bnd_ok_p/1, xa_mpat_bnds_ok_p/1, xa_mpat_some_bnds/2, xa_mpat_bnd_as/2, xa_mpat_some_binds/3, xa_mpat_some_chain/5, xa_mpat_if_some/5, xa_mpat_binding_form/3, xa_mpat_pslots_p/1, xa_mpat_push_items/2, xa_mpat_pslot_item/3, xa_mpat_pslots_loop/3, xa_mpat_pslots/1, xa_mpat_pslots_full/1, xa_mpat_pfill_item/3, xa_mpat_pfill_items/4, xa_mpat_pfill_eval/4, xa_mpat_pfill_cont/4, xa_mpat_pfill/2, xa_mpat_pfill_full/2, xa_mpat_dflt_exprs/1, xa_mpat_dflt_exprs_loop/2, xa_mpat_ref_mark_slots/3, xa_mpat_names_refined_p/2, xa_mpat_ref_mark_eval/3, xa_mpat_ref_mark_cont/3, xa_mpat_ref_unsentinel/1, xa_mpat_ref_mark_cls/3, xa_mpat_ref_mark/2, xa_mpat_alias_defs/3, xa_mpat_ref_closure/3, xa_mpat_ref_closure_step/3]).

%% Lowercased head name of a compound pattern, or "" for an atom or a non-symbol head.
xa_mpat_hn(P) ->
    case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
        true -> string:lowercase(al_str(al_car(P)));
        false -> ""
    end.

%% True for a `(record ...)` pattern.
xa_mpat_rec_p(P) ->
    (xa_mpat_hn(P) =:= "record").

%% True for a `(: p T)` type pattern.
xa_mpat_ty_p(P) ->
    (xa_mpat_hn(P) =:= ":").

%% Wraps a compiler-generated pure read so the generic checker types it `any` without typing the read itself:
%% probe reads may touch keys or slots a member of the scrutinee type lacks, and binder types come from markers.
xa_mpat_many(E) ->
    ['__xa_uniq', nil, E, nil, [quote, ['__xa_many']]].

%% Builds a 4-slot typing marker `(__xa_uniq nil e nil (quote spec))`.
xa_mpat_mark(E, Spec) ->
    ['__xa_uniq', nil, E, nil, [quote, Spec]].

%% Splits record pattern items into `(items . open-p)`, rejecting an `&open` that is not the last item.
xa_mpat_rec_items(Args, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> [lists:reverse(Acc)];
        false -> case al_null((is_list(Args) andalso Args =/= [])) of
            true -> error("Match error: &open must end a record pattern");
            false -> case al_truthy(xa_rec_sym_is_p(al_car(Args), "&open")) of
                true -> case al_null(al_cdr(Args)) of
                    true -> al_cons(lists:reverse(Acc), true);
                    false -> error("Match error: &open must end a record pattern")
                end;
                false -> xa_mpat_rec_items(al_cdr(Args), al_cons(al_car(Args), Acc))
            end
        end
    end.

%% Raises the malformed record field diagnostic for field item `it`.
xa_mpat_bad_field(It) ->
    error(("Match error: malformed record field pattern " ++ (format_sexp(It) ++ ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"))).

%% True for `t` and `nil`, the literal patterns that may never bind.
xa_mpat_tnil_p(X) ->
    case (X =:= nil orelse X =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (X =:= true) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case is_atom(X) of true -> xa_str_in(string:lowercase(al_str(X)), "t", "nil"); false -> nil end
            end
    end.

%% Rejects a pun or a defaulted binder that would bind `t` or `nil`.
xa_mpat_tnil_err(It, Kstr, Nm) ->
    error(("Match error: record pattern pun " ++ (format_sexp(It) ++ (" cannot bind " ++ (Nm ++ ("; write (" ++ (Kstr ++ " name)"))))))).

%% Parses the defaulted field `(:k :opt x dflt)`, whose binder slot must be a variable symbol or `_`.
xa_mpat_parse_dflt(It, Kstr) ->
    X = al_nth(2, It),
    case al_truthy(xa_mpat_tnil_p(X)) of
        true -> xa_mpat_tnil_err(
            It,
            Kstr,
            case (X =:= nil orelse X =:= []) of
                true -> "nil";
                false -> string:lowercase(al_str(X))
            end
        );
        false -> case is_atom(X) of
            true -> [Kstr, "dflt", X, al_nth(3, It)];
            false -> error(("Match error: record pattern default for " ++ (Kstr ++ " needs a binder or _ (a refutable pattern cannot follow a default)")))
        end
    end.

%% Parses one record pattern field into `(key mode sub dflt [pun])` with mode "req", "opt" or "dflt"; a pun's
%% sub-pattern is the binder named after the key, flagged so validation can reject a pun naming a variant.
xa_mpat_parse_field(It) ->
    case (al_null((is_list(It) andalso It =/= [])) orelse al_null(xa_asm_proper_list_p(It))) of
        true -> xa_mpat_bad_field(It);
        false ->
            K = al_car(It),
            Kstr = xa_rec_kw_name(K),
            N = xa_list_len(It),
            case (Kstr =:= nil orelse Kstr =:= []) of
                true -> error(("Match error: record pattern key must be a keyword symbol, got " ++ format_sexp(K)));
                false -> case (N =:= 1) of
                    true -> Nm = string:lowercase(al_sub(Kstr, 1, al_len(Kstr))),
                    case (al_truthy(xa_str_in(Nm, "t", "nil")) orelse al_truthy(xa_chk_bad_local_bind_p(Nm, nil))) of
                        true -> xa_mpat_tnil_err(It, Kstr, Nm);
                        false -> [Kstr, "req", al_sym(Nm), nil, true]
                    end;
                    false -> case ((N =:= 2) andalso al_null(xa_rec_sym_is_p(al_nth(1, It), ":opt"))) of
                        true -> [Kstr, "req", al_nth(1, It), nil];
                        false -> case ((N =:= 3) andalso al_truthy(xa_rec_sym_is_p(al_nth(1, It), ":opt"))) of
                            true -> [Kstr, "opt", al_nth(2, It), nil];
                            false -> case ((N =:= 4) andalso al_truthy(xa_rec_sym_is_p(al_nth(1, It), ":opt"))) of
                                true -> xa_mpat_parse_dflt(It, Kstr);
                                false -> xa_mpat_bad_field(It)
                            end
                        end
                    end
                end
            end
    end.

%% Parses field items in written order, rejecting a repeated key.
xa_mpat_parse_fields(Items, Seen, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = xa_mpat_parse_field(al_car(Items)),
            K = al_car(F),
            case (not al_null(xa_sb_has_p(K, Seen))) of
                true -> error(("Match error: duplicate record pattern key " ++ K));
                false -> xa_mpat_parse_fields(al_cdr(Items), xa_avl_put(K, true, Seen), al_cons(F, Acc))
            end
    end.

%% Parses a record pattern into `(fields open-p)`; fields keep their written order.
xa_mpat_parse_rec(P) ->
    Ir = xa_mpat_rec_items(al_cdr(P), nil),
    [xa_mpat_parse_fields(al_car(Ir), nil, nil), al_cdr(Ir)].

%% Validates a type pattern `(: p T)` and returns `(p . T)`.
xa_mpat_parse_ty(P) ->
    case (al_truthy(xa_asm_proper_list_p(P)) andalso (xa_list_len(P) =:= 3)) of
        true -> al_cons(al_nth(1, P), al_nth(2, P));
        false -> error(("Match error: type pattern expects (: pattern type), got " ++ format_sexp(P)))
    end.

%% Sub-patterns of parsed record fields in written order.
xa_mpat_field_subs(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_mpat_field_subs(al_cdr(Fs), al_cons(al_nth(2, al_car(Fs)), Acc))
    end.

%% True when a parsed field list holds a defaulted field.
xa_mpat_has_dflt_p(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_nth(1, al_car(Fs)) =:= "dflt") of
            true -> true;
            false -> xa_mpat_has_dflt_p(al_cdr(Fs))
        end
    end.

%% Sub-patterns of a pattern: a record's field patterns (never keys or defaults), a type pattern's inner pattern
%% (never its type), every argument of another compound pattern, and none for literals.
xa_mpat_kids(P) ->
    Hn = xa_mpat_hn(P),
    case ((Hn =:= "") orelse (Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
        true -> nil;
        false -> case (Hn =:= "record") of
            true -> xa_mpat_field_subs(al_car(xa_mpat_parse_rec(P)), nil);
            false -> case (Hn =:= ":") of
                true -> [al_car(xa_mpat_parse_ty(P))];
                false -> case al_truthy(xa_asm_proper_list_p(al_cdr(P))) of
                    true -> al_cdr(P);
                    false -> nil
                end
            end
        end
    end.

%% Validates every record and type pattern inside a pattern: shapes, keys, defaults only on binders and never
%% under an `or`, and no pun or defaulted binder naming a variant. Frames are `(pattern . under-or-p)`.
xa_mpat_validate_loop(Stk, Stbl) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            P = al_car(al_car(Stk)),
            Inor = al_cdr(al_car(Stk)),
            Rem = al_cdr(Stk),
            Hn = xa_mpat_hn(P),
            case (Hn =:= "record") of
                true -> Fs = al_car(xa_mpat_parse_rec(P)),
                _Vb = xa_mpat_chk_var_binders(Fs, Stbl),
                case (al_truthy(Inor) andalso al_truthy(xa_mpat_has_dflt_p(Fs))) of
                    true -> error("Match error: record pattern defaults are not allowed inside an or pattern");
                    false ->
                        xa_mpat_validate_loop(
                            xa_air_opt_kd_add_ref_aliases(lists:reverse(xa_mpat_field_subs(Fs, nil)), Inor, Rem),
                            Stbl
                        )
                end;
                false -> case (Hn =:= "or") of
                    true -> xa_mpat_validate_loop(
                        xa_air_opt_kd_add_ref_aliases(lists:reverse(xa_mpat_kids(P)), true, Rem),
                        Stbl
                    );
                    false -> xa_mpat_validate_loop(
                        xa_air_opt_kd_add_ref_aliases(lists:reverse(xa_mpat_kids(P)), Inor, Rem),
                        Stbl
                    )
                end
            end
    end.

%% Rejects a pun or a defaulted binder whose name is a variant: as a pattern symbol it would test the variant
%% instead of binding the field.
xa_mpat_chk_var_binders(Fs, Stbl) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false -> case al_truthy(begin
            F = al_car(Fs),
            case (al_truthy(al_nth(4, F)) orelse (al_nth(1, F) =:= "dflt")) of
                true ->
                    (is_atom(al_nth(2, F)) andalso
                        (not al_null(al_nth(2, F))) andalso
                        al_pairp(xa_sb_get_val(("__data_var:" ++ string:lowercase(al_str(al_nth(2, F)))), Stbl)));
                false -> nil
            end
        end) of
            true -> F_1 = al_car(Fs),
            case al_truthy(al_nth(4, F_1)) of
                true -> error(("Match error: record pattern pun (" ++ (al_car(F_1) ++ (") names a variant; write (" ++ (al_car(F_1) ++ " name)")))));
                false -> error(("Match error: record pattern default for " ++ (al_car(F_1) ++ " needs a binder or _ (a variant is not a binder)")))
            end;
            false -> xa_mpat_chk_var_binders(al_cdr(Fs), Stbl)
        end
    end.

%% Explicit-stack scan for a record pattern (`want-rec`) or for any record or type pattern; never parses, so it
%% is safe on malformed input.
xa_mpat_has_loop(Stk, WantRec) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            P = al_car(Stk),
            Rem = al_cdr(Stk),
            Hn = xa_mpat_hn(P),
            case (Hn =:= "record") of
                true -> true;
                false -> case (Hn =:= ":") of
                    true -> case al_truthy(WantRec) of
                        true ->
                            xa_mpat_has_loop(
                                case al_pairp(al_cdr(P)) of
                                    true -> al_cons(al_nth(1, P), Rem);
                                    false -> Rem
                                end,
                                WantRec
                            );
                        false -> true
                    end;
                    false -> case ((Hn =:= "") orelse (Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> xa_mpat_has_loop(Rem, WantRec);
                        false -> case al_truthy(xa_asm_proper_list_p(al_cdr(P))) of
                            true -> xa_mpat_has_loop(xa_rev_prepend(al_cdr(P), Rem), WantRec);
                            false -> xa_mpat_has_loop(Rem, WantRec)
                        end
                    end
                end
            end
    end.

%% True when a pattern contains a record or type pattern at any depth.
xa_mpat_rich_p(P) ->
    xa_mpat_has_loop([P], nil).

%% True when a pattern contains a record pattern at any depth.
xa_mpat_has_rec_p(P) ->
    xa_mpat_has_loop([P], true).

%% Explicit-stack rewrite of a pattern for the existing scanners. Mode "dup" keeps binders (a record becomes a
%% `vec` pattern over its field sub-patterns, a type pattern its inner pattern); mode "mat" replaces every record
%% and type pattern with a refutable literal, so the ADT matrix never counts them as covering.
xa_mpat_view_eval(P, Mode, Kstk) ->
    Hn = xa_mpat_hn(P),
    case ((Hn =:= "") orelse
        (Hn =:= "quote") orelse
        (Hn =:= "__xa_vec_lit") orelse
        al_null(xa_asm_proper_list_p(P))) of
        true -> xa_mpat_view_cont(P, Mode, Kstk);
        false -> case ((Mode =:= "mat") andalso ((Hn =:= "record") orelse (Hn =:= ":"))) of
            true -> xa_mpat_view_cont([quote, '__xa_rich'], Mode, Kstk);
            false -> case (Hn =:= ":") of
                true -> xa_mpat_view_eval(al_car(xa_mpat_parse_ty(P)), Mode, Kstk);
                false -> case (Hn =:= "record") of
                    true -> xa_mpat_view_list(vec, xa_mpat_field_subs(al_car(xa_mpat_parse_rec(P)), nil), Mode, Kstk);
                    false -> xa_mpat_view_list(al_car(P), al_cdr(P), Mode, Kstk)
                end
            end
        end
    end.

%% Starts the rewrite of the items of a compound pattern headed by `hd`.
xa_mpat_view_list(Hd, Items, Mode, Kstk) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> xa_mpat_view_cont([Hd], Mode, Kstk);
        false -> xa_mpat_view_eval(al_car(Items), Mode, al_cons([[Hd], al_cdr(Items)], Kstk))
    end.

%% Continuation of `xa-mpat-view-eval`, rebuilding each compound pattern once its items are rewritten.
xa_mpat_view_cont(Val, Mode, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Ndone = al_cons(Val, al_nth(0, Fr)),
            Todo = al_nth(1, Fr),
            case (is_list(Todo) andalso Todo =/= []) of
                true -> xa_mpat_view_eval(al_car(Todo), Mode, al_cons([Ndone, al_cdr(Todo)], al_cdr(Kstk)));
                false -> xa_mpat_view_cont(lists:reverse(Ndone), Mode, al_cdr(Kstk))
            end
    end.

%% Rewrites the pattern of every split clause `(pat hasg guard body)` into its legacy view.
xa_mpat_view_scls(Scls, Mode, Acc) ->
    case (Scls =:= nil orelse Scls =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Cl = al_car(Scls),
            xa_mpat_view_scls(
                al_cdr(Scls),
                Mode,
                al_cons(al_cons(xa_mpat_view_eval(al_car(Cl), Mode, nil), al_cdr(Cl)), Acc)
            )
    end.

%% Binder symbols of a pattern in a stable order (first `or` alternative), read from its binder-preserving view.
xa_mpat_binders(P, AllowAdt, Stbl) ->
    Vw = xa_mpat_view_eval(P, "dup", nil),
    xa_mac_strs_to_syms(
        lists:reverse(xa_mac_avl_vals_stk([xa_mac_pat_flat_vars_loop([Vw], AllowAdt, Stbl, nil)], nil)),
        nil
    ).

%% Rebuilds a record field item around a rewritten sub-pattern `s`.
xa_mpat_field_item(F, S) ->
    K = al_sym(al_car(F)),
    Mode = al_nth(1, F),
    case (Mode =:= "req") of
        true -> [K, S];
        false -> case (Mode =:= "opt") of
            true -> [K, ':opt', S];
            false -> [K, ':opt', S, al_nth(3, F)]
        end
    end.

%% Rebuilds record field items from parsed fields and rewritten sub-patterns (same order).
xa_mpat_field_items(Fs, Subs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_mpat_field_items(
                al_cdr(Fs),
                al_cdr(Subs),
                al_cons(xa_mpat_field_item(al_car(Fs), al_car(Subs)), Acc)
            )
    end.

%% Splits a compound pattern into `(data . kids)`: data is `("gen" hd)`, `(":" hd T)` or `("rec" hd fields open)`.
xa_mpat_decompose(P) ->
    Hn = xa_mpat_hn(P),
    case (Hn =:= ":") of
        true -> Pt = xa_mpat_parse_ty(P),
        [[":", al_car(P), al_cdr(Pt)] | [al_car(Pt)]];
        false -> case (Hn =:= "record") of
            true -> Pr = xa_mpat_parse_rec(P),
            al_cons(["rec", al_car(P), al_car(Pr), al_nth(1, Pr)], xa_mpat_field_subs(al_car(Pr), nil));
            false -> al_cons(["gen", al_car(P)], al_cdr(P))
        end
    end.

%% Inverse of `xa-mpat-decompose` over rewritten kids.
xa_mpat_recompose(Data, Kids) ->
    Kind = al_car(Data),
    case (Kind =:= ":") of
        true -> [al_nth(1, Data), al_car(Kids), al_nth(2, Data)];
        false -> case (Kind =:= "rec") of
            true -> Items = xa_mpat_field_items(al_nth(2, Data), Kids, nil),
            al_cons(al_nth(1, Data), case al_truthy(al_nth(3, Data)) of
    true -> xa_append_fast(Items, ['&open']);
    false -> Items
end);
            false -> al_cons(al_nth(1, Data), Kids)
        end
    end.

%% Prepends every alternative of one child to one partial reversed kid list.
xa_mpat_cross_one(Part, Alts, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> Acc;
        false -> xa_mpat_cross_one(Part, al_cdr(Alts), al_cons(al_cons(al_car(Alts), Part), Acc))
    end.

%% Cartesian step: extends every partial kid list with every alternative of the next child (capped at 128).
xa_mpat_cross(Parts, Alts, Acc) ->
    case (xa_list_len(Acc) > 128) of
        true -> error("Match error: or-pattern expansion exceeds 128 branches");
        false -> case (Parts =:= nil orelse Parts =:= []) of
            true -> lists:reverse(Acc);
            false -> xa_mpat_cross(al_cdr(Parts), Alts, xa_mpat_cross_one(al_car(Parts), Alts, Acc))
        end
    end.

%% Recomposes every partial kid list into a full pattern.
xa_mpat_recompose_all(Data, Parts, Acc) ->
    case (Parts =:= nil orelse Parts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_mpat_recompose_all(
                Data,
                al_cdr(Parts),
                al_cons(xa_mpat_recompose(Data, lists:reverse(al_car(Parts))), Acc)
            )
    end.

%% Explicit-stack expansion of a pattern into its `or`-free alternatives, descending only into sub-pattern
%% positions (never types, keys or defaults).
xa_mpat_alts_eval(P, Kstk) ->
    Hn = xa_mpat_hn(P),
    case ((Hn =:= "") orelse
        (Hn =:= "quote") orelse
        (Hn =:= "__xa_vec_lit") orelse
        al_null(xa_asm_proper_list_p(P))) of
        true -> xa_mpat_alts_cont([P], Kstk);
        false -> case (Hn =:= "or") of
            true -> case al_null(al_cdr(P)) of
                true -> xa_mpat_alts_cont(nil, Kstk);
                false -> xa_mpat_alts_eval(al_nth(1, P), al_cons(["or", nil, al_cdr(al_cdr(P))], Kstk))
            end;
            false -> Dk = xa_mpat_decompose(P),
            case al_null(al_cdr(Dk)) of
                true -> xa_mpat_alts_cont([P], Kstk);
                false -> xa_mpat_alts_eval(al_car(al_cdr(Dk)), al_cons(["cmp", al_car(Dk), [nil], al_cdr(al_cdr(Dk))], Kstk))
            end
        end
    end.

%% Continuation of `xa-mpat-alts-eval` combining child alternatives.
xa_mpat_alts_cont(Val, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            case (al_car(Fr) =:= "or") of
                true ->
                    Acc = xa_append_fast(al_nth(1, Fr), Val),
                    Todo = al_nth(2, Fr),
                    case (xa_list_len(Acc) > 128) of
                        true -> error("Match error: or-pattern expansion exceeds 128 branches");
                        false -> case (Todo =:= nil orelse Todo =:= []) of
                            true -> xa_mpat_alts_cont(Acc, Rem);
                            false -> xa_mpat_alts_eval(al_car(Todo), al_cons(["or", Acc, al_cdr(Todo)], Rem))
                        end
                    end;
                false ->
                    Parts = xa_mpat_cross(al_nth(2, Fr), Val, nil),
                    Todo_1 = al_nth(3, Fr),
                    case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                        true -> xa_mpat_alts_cont(xa_mpat_recompose_all(al_nth(1, Fr), Parts, nil), Rem);
                        false -> xa_mpat_alts_eval(al_car(Todo_1), al_cons(["cmp", al_nth(1, Fr), Parts, al_cdr(Todo_1)], Rem))
                    end
            end
    end.

%% Raises the no-runtime-test diagnostic for a raw type (a type parameter, an unknown name, `values`, ...).
xa_mpat_untestable(Rt) ->
    error(("Match error: type pattern cannot test " ++ format_sexp(Rt))).

%% Shadow-proof 61-bit fixnum test, the `i64` spelling of `xa-inline-type-guard-base`.
xa_mpat_fix_test(V) ->
    [
        'and',
        ['__xa_b_numberp', V],
        ['__xa_b_not', ['__xa_b_f64p', V]],
        ['__xa_b_>=', V, -1152921504606846976],
        ['__xa_b_<=', V, 1152921504606846975]
    ].

%% Test for a builtin type name (bare containers test their kind only); nil when `nm` is not a builtin. `bool` is
%% strict everywhere: exactly `t` or `nil`.
xa_mpat_tt_prim(Nm, V) ->
    case (Nm =:= "any") of
        true -> true;
        false -> case al_truthy(xa_str_in(Nm, "i64", "fixnum")) of
            true -> xa_mpat_fix_test(V);
            false -> case al_truthy(xa_str_in(Nm, "int", "integer")) of
                true -> ['and', ['__xa_b_numberp', V], ['__xa_b_not', ['__xa_b_f64p', V]]];
                false -> case al_truthy(xa_str_in(Nm, "num", "number")) of
                    true -> ['or', ['__xa_b_numberp', V], ['__xa_b_f64p', V]];
                    false -> case al_truthy(xa_str_in(Nm, "f64", "float")) of
                        true -> ['__xa_b_f64p', V];
                        false -> case al_truthy(xa_str_in(Nm, "str", "string")) of
                            true -> ['__xa_b_stringp', V];
                            false -> case al_truthy(xa_str_in(Nm, "sym", "symbol")) of
                                true -> ['__xa_b_symbolp', V];
                                false -> case al_truthy(xa_str_in(Nm, "bool", "boolean")) of
                                    true -> ['or', ['__xa_b_eq', V, [quote, true]], ['__xa_b_null', V]];
                                    false -> case (Nm =:= "nil") of
                                        true -> ['__xa_b_null', V];
                                        false -> case (Nm =:= "list") of
                                            true -> ['or', ['__xa_b_null', V], ['__xa_b_pairp', V]];
                                            false -> case (Nm =:= "pair") of
                                                true -> ['__xa_b_pairp', V];
                                                false -> case al_truthy(xa_str_in(Nm, "vec", "vector", "tuple")) of
                                                    true -> ['__xa_b_vecp', V];
                                                    false -> case (Nm =:= "map") of
                                                        true -> ['__xa_b_mapp', V];
                                                        false -> case al_truthy(xa_str_in(Nm, "fn", "function")) of
                                                            true -> ['__xa_b_functionp', V];
                                                            false -> case al_truthy(xa_str_in(
                                                                Nm,
                                                                "slice",
                                                                "strbuf",
                                                                "ext-bytes",
                                                                "mut-bytes",
                                                                "pid",
                                                                "future",
                                                                "pvec",
                                                                "i64-vec",
                                                                "f64-vec",
                                                                "f32-vec",
                                                                "i32-vec",
                                                                "u8-vec"
                                                            )) of
                                                                true -> xa_inline_type_guard_base(V, Nm, nil);
                                                                false -> nil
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

%% Disjunction of the header tests of every variant of a data type record `drec` over symbol `v`.
xa_mpat_tt_variants(Vmeta, V, Stbl, Gid, Acc) ->
    case (Vmeta =:= nil orelse Vmeta =:= []) of
        true -> al_cons(xa_mac_mk_or(lists:reverse(Acc)), Gid);
        false ->
            Ent = al_car(Vmeta),
            Vs = al_sym(al_car(Ent)),
            Nf = xa_list_len(al_nth(2, Ent)),
            Tr = xa_mac_pt_eval(
                case (Nf =:= 0) of
                    true -> Vs;
                    false -> al_cons(Vs, xa_mac_mat_mk_wilds(Nf, nil))
                end,
                V,
                true,
                nil,
                Stbl,
                Gid
            ),
            xa_mpat_tt_variants(al_cdr(Vmeta), V, Stbl, al_cdr(Tr), al_cons(al_car(Tr), Acc))
    end.

%% Header test of a nominal named `nm` (data type: any variant; struct: its header, including raw unboxed
%% structs), or nil when `nm` names neither.
xa_mpat_tt_nominal(Nm, V, Stbl, Gid) ->
    Drec = xa_sb_get_val(("__data_type:" ++ Nm), Stbl),
    Shit = xa_avl_get(Nm, Stbl),
    case (is_list(Drec) andalso Drec =/= []) of
        true -> xa_mpat_tt_variants(al_nth(2, Drec), V, Stbl, Gid, nil);
        false -> case ((not (Shit =:= nil orelse Shit =:= [])) andalso
            al_pairp(al_cdr(Shit)) andalso
            is_atom(al_car(al_cdr(Shit))) andalso
            is_number(al_cdr(al_cdr(Shit)))) of
            true -> xa_mac_pt_eval(
                al_cons(al_sym(Nm), xa_mac_mat_mk_wilds(al_cdr(al_cdr(Shit)), nil)),
                V,
                nil,
                nil,
                Stbl,
                Gid
            );
            false -> nil
        end
    end.

%% Test of a type name: a declared nominal shadows only `num` / `number`; otherwise builtins first.
xa_mpat_tt_name(Rt, V, Stbl, Gid) ->
    Nm = string:lowercase(al_str(Rt)),
    Nom = case (al_null(xa_builtin_type_name_p(Nm)) orelse al_truthy(xa_num_prim_name_p(Nm))) of
        true -> xa_mpat_tt_nominal(Nm, V, Stbl, Gid);
        false -> nil
    end,
    case (not (Nom =:= nil orelse Nom =:= [])) of
        true -> Nom;
        false ->
            Pt = xa_mpat_tt_prim(Nm, V),
            case (Pt =:= nil orelse Pt =:= []) of
                true -> xa_mpat_untestable(Rt);
                false -> al_cons(Pt, Gid)
            end
    end.

%% True for an inline refinement spec `(Base binder pred ...)` over a builtin base.
xa_mpat_refine_form_p(Rt) ->
    case al_truthy(xa_asm_proper_list_p(Rt)) of
        true ->
            case (xa_list_len(Rt) >= 3) of
                true ->
                    case is_atom(al_car(Rt)) of
                        true ->
                            case is_atom(al_nth(1, Rt)) of
                                true ->
                                    case (not al_null(al_nth(1, Rt))) of
                                        true ->
                                            case al_pairp(al_nth(2, Rt)) of
                                                true ->
                                                    begin
                                                        S = string:lowercase(al_str(al_car(Rt))),
                                                        case al_null(xa_ref_param_head_p(S)) of
                                                            true ->
                                                                case xa_builtin_type_name_p(S) of
                                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                    _ ->
                                                                        xa_num_prim_name_p(S)
                                                                end;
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
    end.

%% Starts the record type test over symbol `v`: `(and (mapp v) (let* (probes) (and field-tests... count)))`.
xa_mpat_tt_rec_start(Rt, V, Stbl, Gid, Kstk) ->
    Pr = xa_rec_parse(Rt),
    Fr = ["rec", V, al_nth(0, Pr), nil, nil, 0, nil, (not al_truthy(al_nth(1, Pr))), nil],
    xa_mpat_tt_rec_next(Fr, Stbl, Gid, Kstk).

%% Emits the probes of the next record field and evaluates its type test, or finishes the record test.
xa_mpat_tt_rec_next(Fr, Stbl, Gid, Kstk) ->
    V = al_nth(1, Fr),
    Fields = al_nth(2, Fr),
    case (Fields =:= nil orelse Fields =:= []) of
        true -> xa_mpat_tt_cont(xa_mpat_tt_rec_done(Fr), Stbl, Gid, Kstk);
        false ->
            F = al_car(Fields),
            Qk = [quote, al_sym(al_car(F))],
            G1 = xa_mac_gensym(Gid),
            G2 = xa_mac_gensym(al_cdr(G1)),
            R = al_car(G1),
            H = al_car(G2),
            Bnds = [[H, ['if', R, true, xa_mpat_many(['__xa_b_map-has', V, Qk])]] | al_cons([R, xa_mpat_many(['__xa_b_map-get', V, Qk])], al_nth(4, Fr))],
            Nfr = [
                "rec",
                V,
                al_cdr(Fields),
                al_nth(3, Fr),
                Bnds,
                al_nth(5, Fr),
                al_nth(6, Fr),
                al_nth(7, Fr),
                [R, H, al_nth(1, F)]
            ],
            xa_mpat_tt_eval(al_nth(2, F), R, Stbl, al_cdr(G2), al_cons(Nfr, Kstk))
    end.

%% Closes a record test frame into its final expression.
xa_mpat_tt_rec_done(Fr) ->
    V = al_nth(1, Fr),
    Conj = al_nth(3, Fr),
    Cnt = xa_mpat_count_expr(al_nth(5, Fr), al_nth(6, Fr)),
    Conj2 = case al_truthy(al_nth(7, Fr)) of
        true -> al_cons(['__xa_b_fx=', xa_mpat_many(['__xa_b_map-len', V]), Cnt], Conj);
        false -> Conj
    end,
    Body = xa_mac_mk_and(lists:reverse(Conj2)),
    case (al_null(al_nth(4, Fr)) andalso (Body =:= true)) of
        true -> ['__xa_b_mapp', V];
        false -> ['and', ['__xa_b_mapp', V], ['let*', lists:reverse(al_nth(4, Fr)), Body]]
    end.

%% Expected `map-len` of a closed record: `nreq` plus one for each presence flag in `hs` that holds.
xa_mpat_count_expr(Nreq, Hs) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> Nreq;
        false -> xa_mpat_count_expr(['__xa_b_fx+', Nreq, ['if', al_car(Hs), 1, 0]], al_cdr(Hs))
    end.

%% Explicit-stack builder of the runtime test of raw type `rt` over symbol `v`; returns `(expr . gid)`.
xa_mpat_tt_eval(Rt, V, Stbl, Gid, Kstk) ->
    case (Rt =:= nil orelse Rt =:= []) of
        true -> xa_mpat_tt_cont(['__xa_b_null', V], Stbl, Gid, Kstk);
        false -> case (is_atom(Rt) andalso al_truthy(xa_trdyn_name_p(string:lowercase(al_str(Rt))))) of
            true -> xa_trdyn_pat_untestable(string:lowercase(al_str(Rt)));
            false -> case ((is_list(Rt) andalso Rt =/= []) andalso
                is_atom(al_car(Rt)) andalso
                al_truthy(xa_trdyn_name_p(string:lowercase(al_str(al_car(Rt)))))) of
                true -> xa_trdyn_pat_untestable(string:lowercase(al_str(al_car(Rt))));
                false -> case (not al_null(xa_nt_step_name(Rt, Stbl))) of
                    true -> xa_mpat_tt_cont(
                        xa_nt_rep_test(V, al_car(xa_nt_rep(xa_nt_step_name(Rt, Stbl), Stbl)), Stbl),
                        Stbl,
                        Gid,
                        Kstk
                    );
                    false -> case is_atom(Rt) of
                        true -> R = xa_mpat_tt_name(Rt, V, Stbl, Gid),
                        xa_mpat_tt_cont(al_car(R), Stbl, al_cdr(R), Kstk);
                        false -> case ((is_list(Rt) andalso Rt =/= []) andalso is_atom(al_car(Rt)) andalso (not al_null(al_car(Rt)))) of
                            true -> Hs = string:lowercase(al_str(al_car(Rt))),
                            case (Hs =:= "quote") of
                                true -> xa_mpat_tt_cont(xa_sym_guard_ast(V, xa_sym_type_quote_name(Rt)), Stbl, Gid, Kstk);
                                false -> case (Hs =:= "or") of
                                    true -> case al_null(al_cdr(Rt)) of
                                        true -> xa_mpat_tt_cont(nil, Stbl, Gid, Kstk);
                                        false -> xa_mpat_tt_eval(al_nth(1, Rt), V, Stbl, Gid, al_cons(["or", nil, al_cdr(al_cdr(Rt)), V], Kstk))
                                    end;
                                    false -> case (Hs =:= "?") of
                                        true -> case al_pairp(al_cdr(Rt)) of
                                            true -> xa_mpat_tt_eval(al_nth(1, Rt), V, Stbl, Gid, al_cons(["opt", V], Kstk));
                                            false -> xa_mpat_untestable(Rt)
                                        end;
                                        false -> case al_truthy(xa_rec_type_p(Rt)) of
                                            true -> xa_mpat_tt_rec_start(Rt, V, Stbl, Gid, Kstk);
                                            false -> case (Hs =:= "__xa_refined") of
                                                true -> xa_mpat_tt_eval(al_nth(1, Rt), V, Stbl, Gid, Kstk);
                                                false -> case ((Hs =:= "struct") andalso
                                                    al_pairp(al_cdr(Rt)) andalso
                                                    is_atom(al_nth(1, Rt)) andalso
                                                    al_null(al_cdr(al_cdr(Rt)))) of
                                                    true -> xa_mpat_tt_eval(al_nth(1, Rt), V, Stbl, Gid, Kstk);
                                                    false -> case (not al_null(xa_vecn_parse(Rt))) of
                                                        true -> Vk = al_nth(0, xa_vecn_parse(Rt)),
                                                        xa_mpat_tt_cont(
                                                            case (Vk =:= "vec") of
                                                                true -> ['__xa_b_vecp', V];
                                                                false -> xa_mpat_tt_prim(Vk, V)
                                                            end,
                                                            Stbl,
                                                            Gid,
                                                            Kstk
                                                        );
                                                        false -> case al_truthy(xa_type_is_unique_p(Rt)) of
                                                            true -> xa_mpat_tt_eval(al_sym(xa_type_unique_base(Rt)), V, Stbl, Gid, Kstk);
                                                            false -> case al_truthy(xa_mpat_refine_form_p(Rt)) of
                                                                true -> xa_mpat_tt_eval(al_car(Rt), V, Stbl, Gid, Kstk);
                                                                false -> case al_truthy(xa_str_in(
                                                                    Hs,
                                                                    "vec",
                                                                    "vector",
                                                                    "list",
                                                                    "map",
                                                                    "pvec",
                                                                    "pair",
                                                                    "tuple",
                                                                    "pid",
                                                                    "future",
                                                                    "fn",
                                                                    "function"
                                                                )) of
                                                                    true -> xa_mpat_tt_cont(xa_mpat_tt_prim(Hs, V), Stbl, Gid, Kstk);
                                                                    false -> Nom = xa_mpat_tt_nominal(Hs, V, Stbl, Gid),
                                                                    case (Nom =:= nil orelse Nom =:= []) of
                                                                        true -> xa_mpat_untestable(Rt);
                                                                        false -> xa_mpat_tt_cont(al_car(Nom), Stbl, al_cdr(Nom), Kstk)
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
                            end;
                            false -> xa_mpat_untestable(Rt)
                        end
                    end
                end
            end
        end
    end.

%% Continuation of `xa-mpat-tt-eval`: `or` disjunctions, `?` wrappers and record field conjuncts.
xa_mpat_tt_cont(Val, Stbl, Gid, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> al_cons(Val, Gid);
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= "or") of
                true -> Done = al_cons(Val, al_nth(1, Fr)),
                Todo = al_nth(2, Fr),
                case (Todo =:= nil orelse Todo =:= []) of
                    true -> xa_mpat_tt_cont(xa_mac_mk_or(lists:reverse(Done)), Stbl, Gid, Rem);
                    false ->
                        xa_mpat_tt_eval(
                            al_car(Todo),
                            al_nth(3, Fr),
                            Stbl,
                            Gid,
                            al_cons(["or", Done, al_cdr(Todo), al_nth(3, Fr)], Rem)
                        )
                end;
                false -> case (Kind =:= "opt") of
                    true -> xa_mpat_tt_cont(
                        case (Val =:= true) of
                            true -> true;
                            false -> ['or', ['__xa_b_null', al_nth(1, Fr)], Val]
                        end,
                        Stbl,
                        Gid,
                        Rem
                    );
                    false -> Cur = al_nth(8, Fr),
                    H = al_nth(1, Cur),
                    Req = al_nth(2, Cur),
                    Conj = case al_truthy(Req) of
                        true -> al_cons(case (Val =:= true) of
    true -> H;
    false -> ['and', H, Val]
end, al_nth(3, Fr));
                        false -> case (Val =:= true) of
                            true -> al_nth(3, Fr);
                            false -> al_cons(['if', H, Val, true], al_nth(3, Fr))
                        end
                    end,
                    Nreq = case al_truthy(Req) of
                        true -> (al_nth(5, Fr) + 1);
                        false -> al_nth(5, Fr)
                    end,
                    Hs = case al_truthy(Req) of
                        true -> al_nth(6, Fr);
                        false -> al_cons(H, al_nth(6, Fr))
                    end,
                    Nfr = ["rec", al_nth(1, Fr), al_nth(2, Fr), Conj, al_nth(4, Fr), Nreq, Hs, al_nth(7, Fr), nil],
                    xa_mpat_tt_rec_next(Nfr, Stbl, Gid, Rem)
                end
            end
    end.

%% Runtime test of raw type `rt` over symbol `v`; returns `(expr . gid)`.
xa_mpat_type_test(Rt, V, Stbl, Gid) ->
    xa_mpat_tt_eval(Rt, V, Stbl, Gid, nil).

%% True for the wildcard symbol `_`.
xa_mpat_wild_p(P) ->
    (is_atom(P) andalso (not (P =:= nil orelse P =:= [])) andalso (al_str(P) =:= "_")).

%% Field descriptor marker: the static type of field `kstr` of the map described by `msdx` in `mode`, narrowed by `rsum`.
xa_mpat_fsdx(Msdx, Kstr, Mode, Pri, Rsum) ->
    xa_mpat_mark(nil, ['__xa_mfld', Msdx, al_sym(Kstr), Mode, Pri, Rsum]).

%% Pushes `(0 kid v sdx nil)` items for slot reads of kids (skipping wildcards), binding each read to a temporary;
%% `rd` builds the runtime read of slot `i` and `sd` its descriptor. Returns `(stk steps gid)`.
xa_mpat_pc_slots(Kids, I, V, Sdx, Rds, Sds, Stk, Steps, Gid) ->
    case (Kids =:= nil orelse Kids =:= []) of
        true -> [Stk, Steps, Gid];
        false ->
            K = al_car(Kids),
            case al_truthy(xa_mpat_wild_p(K)) of
                true -> xa_mpat_pc_slots(al_cdr(Kids), (I + 1), V, Sdx, al_cdr(Rds), al_cdr(Sds), Stk, Steps, Gid);
                false ->
                    Gp = xa_mac_gensym(Gid),
                    Tmp = al_car(Gp),
                    xa_mpat_pc_slots(
                        al_cdr(Kids),
                        (I + 1),
                        V,
                        Sdx,
                        al_cdr(Rds),
                        al_cdr(Sds),
                        al_cons([0, K, Tmp, al_car(Sds), nil], Stk),
                        al_cons([b, Tmp, xa_mpat_many(al_car(Rds))], Steps),
                        al_cdr(Gp)
                    )
            end
    end.

%% Slot reads `(vec-ref v i)` for i from `i0` over `n` kids, plus their descriptors over `sdx`.
xa_mpat_vref_reads(N, I, V, Acc) ->
    case (N =< 0) of
        true -> lists:reverse(Acc);
        false -> xa_mpat_vref_reads((N - 1), (I + 1), V, al_cons(['__xa_b_vec-ref', V, I], Acc))
    end.

%% Descriptors of variant field reads: `(let ((vs <sdx narrowed to D>)) <typed field read>)` per field.
xa_mpat_var_sds(N, I, Vs, Nsdx, Vname, Stbl, Acc) ->
    case (N =< 0) of
        true -> lists:reverse(Acc);
        false ->
            xa_mpat_var_sds(
                (N - 1),
                (I + 1),
                Vs,
                Nsdx,
                Vname,
                Stbl,
                al_cons(['let', [[Vs, Nsdx]], xa_mac_adt_fld_proj(Vs, I, Vname, Stbl)], Acc)
            )
    end.

%% Compiles a struct or variant pattern: header test, then one temporary per non-wildcard field. The fields read a
%% value narrowed by a marker naming the variant (or the struct) and the priors `apri` of a top-level position, so the
%% checker decides its admissibility as it does a typed match's variant or struct arm (a vector forging the header, a
%% newtype over the nominal); a struct's fields then read that narrowed value.
xa_mpat_pc_nominal(P, V, Sdx, Apri, Rem, Steps, Gid, Ctx) ->
    Stbl = al_nth(3, Ctx),
    Hn = xa_mpat_hn(P),
    Args = al_cdr(P),
    Shit = xa_avl_get(Hn, Stbl),
    Vrec = case (Shit =:= nil orelse Shit =:= []) of
        true -> xa_sb_get_val(("__data_var:" ++ Hn), Stbl);
        false -> nil
    end,
    Nf = case (not (Shit =:= nil orelse Shit =:= [])) of
        true -> al_cdr(al_cdr(Shit));
        false -> case (is_list(Vrec) andalso Vrec =/= []) of
            true -> xa_list_len(al_nth(3, Vrec));
            false -> -1
        end
    end,
    case ((Nf < 0) orelse (not (Nf =:= xa_list_len(Args)))) of
        true ->
            _E = xa_mac_pt_eval(P, V, true, nil, Stbl, Gid),
            [Rem, Steps, Gid];
        false ->
            Hr = xa_mac_pt_eval(al_cons(al_car(P), xa_mac_mat_mk_wilds(Nf, nil)), V, true, nil, Stbl, Gid),
            Steps1 = case (al_car(Hr) =:= true) of
                true -> Steps;
                false -> al_cons([true, al_car(Hr)], Steps)
            end,
            Gp = xa_mac_gensym(al_cdr(Hr)),
            Rds = xa_mpat_vref_reads(Nf, 1, V, nil),
            Sds = case (Shit =:= nil orelse Shit =:= []) of
                true ->
                    xa_mpat_var_sds(
                        Nf,
                        1,
                        al_car(Gp),
                        xa_mpat_mark(Sdx, ['__xa_mty', al_sym(al_nth(0, Vrec)), nil, variant, al_sym(Hn), Apri]),
                        Hn,
                        Stbl,
                        nil
                    );
                false ->
                    xa_mpat_vref_reads(
                        Nf,
                        1,
                        xa_mpat_mark(Sdx, ['__xa_mty', al_sym(Hn), nil, struct, al_sym(Hn), Apri]),
                        nil
                    )
            end,
            R = xa_mpat_pc_slots(Args, 1, V, Sdx, Rds, Sds, nil, Steps1, al_cdr(Gp)),
            [xa_obj_wasm_bs(al_nth(0, R), Rem), al_nth(1, R), al_nth(2, R)]
    end.

%% True when `nm` (lowercased) names a declared struct or ADT nominal in `stbl`.
xa_mpat_nom_in_stbl_p(Nm, Stbl) ->
    Shit = xa_avl_get(Nm, Stbl),
    (al_pairp(xa_sb_get_val(("__data_type:" ++ Nm), Stbl)) orelse
        ((not (Shit =:= nil orelse Shit =:= [])) andalso
            al_pairp(al_cdr(Shit)) andalso
            is_atom(al_car(al_cdr(Shit))) andalso
            is_number(al_cdr(al_cdr(Shit))))).

%% Explicit-stack check: true when every raw type on `stk` has a runtime guard that provably rejects `nil`
%% (excludes `any`, `nil`, `bool`, `sym`, `list`, `?`, enclosing function type parameters and unknown names).
xa_mpat_rawt_nonnil_loop(Stk, Stbl, Tps) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            Rt = al_car(Stk),
            Rem = al_cdr(Stk),
            case (Rt =:= nil orelse Rt =:= []) of
                true -> nil;
                false -> case is_atom(Rt) of
                    true -> Nm = string:lowercase(al_str(Rt)),
                    case (((Tps =:= nil orelse Tps =:= []) orelse al_null(xa_sb_has_p(Nm, Tps))) andalso
                        (al_truthy(xa_str_in(
                                Nm,
                                "i64",
                                "fixnum",
                                "int",
                                "integer",
                                "num",
                                "number",
                                "f64",
                                "float",
                                "str",
                                "string",
                                "pair",
                                "vec",
                                "vector",
                                "tuple",
                                "pvec",
                                "map",
                                "fn",
                                "function",
                                "slice",
                                "strbuf",
                                "ext-bytes",
                                "mut-bytes",
                                "pid",
                                "future",
                                "i64-vec",
                                "f64-vec",
                                "f32-vec",
                                "i32-vec",
                                "u8-vec"
                            )) orelse
                            al_truthy(xa_mpat_nom_in_stbl_p(Nm, Stbl)))) of
                        true -> xa_mpat_rawt_nonnil_loop(Rem, Stbl, Tps);
                        false -> nil
                    end;
                    false -> case ((is_list(Rt) andalso Rt =/= []) andalso
                        al_truthy(xa_asm_proper_list_p(Rt)) andalso
                        is_atom(al_car(Rt)) andalso
                        (not al_null(al_car(Rt)))) of
                        true -> Hs = string:lowercase(al_str(al_car(Rt))),
                        case ((not (Tps =:= nil orelse Tps =:= [])) andalso (not al_null(xa_sb_has_p(Hs, Tps)))) of
                            true -> nil;
                            false -> case al_truthy(xa_rec_type_p(Rt)) of
                                true -> xa_mpat_rawt_nonnil_loop(Rem, Stbl, Tps);
                                false -> case (Hs =:= "__xa_refined") of
                                    true -> case al_pairp(al_cdr(Rt)) of
                                        true -> xa_mpat_rawt_nonnil_loop(al_cons(al_nth(1, Rt), Rem), Stbl, Tps);
                                        false -> nil
                                    end;
                                    false -> case (Hs =:= "struct") of
                                        true -> case (al_pairp(al_cdr(Rt)) andalso is_atom(al_nth(1, Rt))) of
                                            true -> xa_mpat_rawt_nonnil_loop(al_cons(al_nth(1, Rt), Rem), Stbl, Tps);
                                            false -> nil
                                        end;
                                        false -> case (Hs =:= "or") of
                                            true -> case al_pairp(al_cdr(Rt)) of
                                                true -> xa_mpat_rawt_nonnil_loop(xa_append_fast(al_cdr(Rt), Rem), Stbl, Tps);
                                                false -> nil
                                            end;
                                            false -> case al_truthy(xa_str_in(
                                                Hs,
                                                "vec",
                                                "vector",
                                                "map",
                                                "pvec",
                                                "pair",
                                                "tuple",
                                                "pid",
                                                "future",
                                                "fn",
                                                "function",
                                                "i64-vec",
                                                "f64-vec",
                                                "f32-vec",
                                                "i32-vec",
                                                "u8-vec",
                                                "!vec",
                                                "!map",
                                                "!i64-vec",
                                                "!f64-vec",
                                                "!f32-vec",
                                                "!i32-vec",
                                                "!u8-vec",
                                                "&vec",
                                                "&map",
                                                "&i64-vec",
                                                "&f64-vec",
                                                "&f32-vec",
                                                "&i32-vec",
                                                "&u8-vec"
                                            )) of
                                                true -> xa_mpat_rawt_nonnil_loop(Rem, Stbl, Tps);
                                                false -> case al_truthy(xa_mpat_refine_form_p(Rt)) of
                                                    true -> xa_mpat_rawt_nonnil_loop(al_cons(al_car(Rt), Rem), Stbl, Tps);
                                                    false -> case al_truthy(xa_mpat_nom_in_stbl_p(Hs, Stbl)) of
                                                        true -> xa_mpat_rawt_nonnil_loop(Rem, Stbl, Tps);
                                                        false -> nil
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
                end
            end
    end.

%% True when every runtime value passing raw type `rt`'s guard is provably non-`nil`.
xa_mpat_rawt_nonnil_p(Rt, Stbl) ->
    xa_mpat_rawt_nonnil_loop([Rt], Stbl, xa_sb_get_val("__fn_tparams", Stbl)).

%% True when `or`-free pattern `p` can never match runtime value `nil`, allowing a `"req"` record field to skip its
%% `map-has` presence test without changing absent vs present-`nil` behavior.
xa_mpat_rejects_nil_p(P, AllowAdt, Stbl) ->
    case (P =:= nil orelse P =:= []) of
        true -> nil;
        false -> case ((P =:= true) orelse is_list(P) orelse is_number(P) orelse is_float(P)) of
            true -> true;
            false -> case is_atom(P) of
                true -> S = string:lowercase(al_str(P)),
                case (S =:= "t") of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case al_truthy(AllowAdt) of
                            true ->
                                ((not al_truthy(xa_str_in(S, "nil", "_"))) andalso
                                    al_pairp(xa_sb_get_val(("__data_var:" ++ S), Stbl)));
                            false -> nil
                        end
                end;
                false -> case (is_list(P) andalso P =/= []) of
                    true -> Hn = xa_mpat_hn(P),
                    case (Hn =:= "quote") of
                        true -> (al_pairp(al_cdr(P)) andalso (not al_null(al_nth(1, P))));
                        false -> case ((Hn =:= "__xa_vec_lit") orelse al_truthy(xa_str_in(Hn, "cons", "vec", "record"))) of
                            true -> true;
                            false -> case (Hn =:= "list") of
                                true -> al_pairp(al_cdr(P));
                                false -> case (Hn =:= ":") of
                                    true -> case (al_truthy(xa_asm_proper_list_p(P)) andalso (xa_list_len(P) =:= 3)) of
                                        true ->
                                            case al_truthy(xa_mpat_rawt_nonnil_p(al_nth(2, P), Stbl)) of
                                                true -> true;
                                                false -> xa_mpat_rejects_nil_p(al_nth(1, P), AllowAdt, Stbl)
                                            end;
                                        false -> nil
                                    end;
                                    false -> xa_mpat_nom_in_stbl_p(Hn, Stbl)
                                end
                            end
                        end
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Safe non-throwing parser of a `(record ...)` parameter raw type into `((kstr req rawT) ...)` for static field
%% non-nil and presence proofs, returning `nil` on any non-record or malformed shape.
xa_mpat_srt_fields_loop(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Items) andalso Items =/= [])) of
            true -> nil;
            false -> case al_truthy(xa_rec_sym_is_p(al_car(Items), "&open")) of
                true -> case (al_null(al_cdr(Items)) orelse
                    (al_null(al_cdr(al_cdr(Items))) andalso is_atom(al_nth(1, Items)))) of
                    true -> lists:reverse(Acc);
                    false -> nil
                end;
                false -> It = al_car(Items),
                case ((is_list(It) andalso It =/= []) andalso al_truthy(xa_asm_proper_list_p(It))) of
                    true ->
                        Kstr = xa_rec_kw_name(al_car(It)),
                        N = xa_list_len(It),
                        case (Kstr =:= nil orelse Kstr =:= []) of
                            true -> nil;
                            false -> case (N =:= 2) of
                                true -> xa_mpat_srt_fields_loop(al_cdr(Items), al_cons([Kstr, true, al_nth(1, It)], Acc));
                                false -> case ((N =:= 3) andalso al_truthy(xa_rec_sym_is_p(al_nth(1, It), ":opt"))) of
                                    true -> xa_mpat_srt_fields_loop(al_cdr(Items), al_cons([Kstr, nil, al_nth(2, It)], Acc));
                                    false -> nil
                                end
                            end
                        end;
                    false -> nil
                end
            end
        end
    end.

%% Parses `srt` when it is a `(record ...)` / `(!record ...)` / `(&record ...)` type into `(ok . fields)`, else nil.
xa_mpat_srt_rec(Srt) ->
    case (al_truthy(xa_rec_type_p(Srt)) andalso al_truthy(xa_asm_proper_list_p(Srt))) of
        true ->
            Fs = xa_mpat_srt_fields_loop(al_cdr(Srt), nil),
            case ((not (Fs =:= nil orelse Fs =:= [])) orelse
                al_null(al_cdr(Srt)) orelse
                al_truthy(xa_rec_sym_is_p(al_car(al_cdr(Srt)), "&open"))) of
                true -> al_cons(true, Fs);
                false -> nil
            end;
        false -> nil
    end.

%% Decides presence-check kind for one record field: `'always` (statically present), `'skip` (sub-pattern rejects nil),
%% `'rk` (`rk` itself is non-nil iff present), `'none` (unneeded), or `'has` (needs `map-has` when `rk` is nil).
xa_mpat_field_hkind(F, Closed, Top, Ctx) ->
    Kstr = al_car(F),
    Mode = al_nth(1, F),
    Rinfo = case al_truthy(Top) of
        true -> al_nth(4, Ctx);
        false -> nil
    end,
    Rf = case ((is_list(Rinfo) andalso Rinfo =/= []) andalso (not al_null(al_cdr(Rinfo)))) of
        true -> xa_air_opt_bw_head_group(al_cdr(Rinfo), Kstr);
        false -> nil
    end,
    Fnn = case (not (Rf =:= nil orelse Rf =:= [])) of
        true ->
            xa_mpat_rawt_nonnil_p(al_nth(2, Rf), al_nth(3, Ctx));
        false -> nil
    end,
    Freq = case al_truthy(Fnn) of true -> al_nth(1, Rf); false -> nil end,
    case (Mode =:= "req") of
        true -> case al_truthy(Freq) of
            true -> always;
            false -> case al_truthy(xa_mpat_rejects_nil_p(al_nth(2, F), al_nth(2, Ctx), al_nth(3, Ctx))) of
                true -> skip;
                false -> case al_truthy(Fnn) of
                    true -> rk;
                    false -> has
                end
            end
        end;
        false -> case (Mode =:= "opt") of
            true -> case (not al_truthy(Closed)) of
                true -> none;
                false -> case al_truthy(Freq) of
                    true -> always;
                    false -> case al_truthy(Fnn) of
                        true -> rk;
                        false -> has
                    end
                end
            end;
            false -> case al_truthy(Fnn) of
                true -> rk;
                false -> has
            end
        end
    end.

%% Allocates presence-flag work for a record pattern's fields; returns `(items hks nreq gid)` with items in order.
xa_mpat_pc_fields(Fs, M, Msdx, Top, Closed, Rsum, Ctx, Items, Hks, Nreq, Gid) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> [lists:reverse(Items), Hks, Nreq, Gid];
        false ->
            F = al_car(Fs),
            Kstr = al_car(F),
            Mode = al_nth(1, F),
            Fcache = case al_truthy(Top) of
                true -> al_nth(5, Ctx);
                false -> nil
            end,
            Cached = case (Fcache =:= nil orelse Fcache =:= []) of
                true -> nil;
                false -> xa_sb_get_val(Kstr, Fcache)
            end,
            G1 = case (Cached =:= nil orelse Cached =:= []) of
                true -> xa_mac_gensym(Gid);
                false -> al_cons(Cached, Gid)
            end,
            Rk = al_car(G1),
            Hkd = xa_mpat_field_hkind(F, Closed, Top, Ctx),
            G2 = case (Hkd =:= has) of
                true -> xa_mac_gensym(al_cdr(G1));
                false -> al_cons(nil, al_cdr(G1))
            end,
            H = al_car(G2),
            DeferP = ((not al_truthy(Closed)) andalso
                (Mode =:= "dflt") andalso
                (Cached =:= nil orelse Cached =:= [])),
            Hks1 = case (al_truthy(Closed) andalso (not (Mode =:= "req"))) of
                true ->
                    case (Hkd =:= has) of
                        true -> al_cons(H, Hks);
                        false -> case (Hkd =:= rk) of
                            true -> al_cons(Rk, Hks);
                            false -> Hks
                        end
                    end;
                false -> Hks
            end,
            Nreq1 = case ((Mode =:= "req") orelse (al_truthy(Closed) andalso (Hkd =:= always))) of
                true -> (Nreq + 1);
                false -> Nreq
            end,
            xa_mpat_pc_fields(
                al_cdr(Fs),
                M,
                Msdx,
                Top,
                Closed,
                Rsum,
                Ctx,
                al_cons([1, F, M, Msdx, Rk, H, Top, Cached, Hkd, DeferP, Rsum], Items),
                Hks1,
                Nreq1,
                al_cdr(G2)
            )
    end.

%% Compiles a record pattern over temporary `v`: optional `mapp` (elided when statically or previously proven), then
%% per-field probe items and the closed count test.
xa_mpat_pc_record(P, V, Sdx, Top, Rem, Steps, Gid, Ctx) ->
    Pr = xa_mpat_parse_rec(P),
    Closed = (not al_truthy(al_nth(1, Pr))),
    Rsum = xa_mpat_summary(P, al_nth(2, Ctx), al_nth(3, Ctx)),
    Sm = case al_truthy(Top) of
        true -> al_nth(6, Ctx);
        false -> nil
    end,
    Steps1 = case (Sm =:= true) of
        true -> Steps;
        false -> case (is_atom(Sm) andalso (not (Sm =:= nil orelse Sm =:= []))) of
            true -> al_cons([true, Sm], Steps);
            false -> al_cons([true, ['__xa_b_mapp', V]], Steps)
        end
    end,
    Fr = xa_mpat_pc_fields(al_nth(0, Pr), V, Sdx, Top, Closed, Rsum, Ctx, nil, nil, 0, Gid),
    Tail = case al_truthy(Closed) of
        true -> al_cons([2, V, al_nth(2, Fr), lists:reverse(al_nth(1, Fr))], Rem);
        false -> Rem
    end,
    [xa_obj_wasm_bs(lists:reverse(al_nth(0, Fr)), Tail), Steps1, al_nth(3, Fr)].

%% Compiles one record field probe: reuses cached reads, skips redundant `map-has` when sound, and defers `&open`
%% defaulted field probes to Phase 2 so failing arms never touch them.
xa_mpat_pc_field(It, Rem, Steps, Dflts, Gid, Ctx) ->
    F = al_nth(1, It),
    M = al_nth(2, It),
    Msdx = al_nth(3, It),
    Rk = al_nth(4, It),
    Hk = al_nth(5, It),
    Pri = case al_truthy(al_nth(6, It)) of
        true -> al_nth(1, Ctx);
        false -> nil
    end,
    Cached = al_nth(7, It),
    Hkd = al_nth(8, It),
    DeferP = al_nth(9, It),
    Rsum = al_nth(10, It),
    Kstr = al_car(F),
    Mode = al_nth(1, F),
    Qk = [quote, al_sym(Kstr)],
    case al_truthy(DeferP) of
        true ->
            [
                Rem,
                Steps,
                al_cons([
                    al_nth(2, F),
                    Rk,
                    Hk,
                    al_nth(3, F),
                    xa_mpat_fsdx(Msdx, Kstr, dflt, Pri, Rsum),
                    Msdx,
                    Kstr,
                    Pri,
                    M,
                    Qk,
                    Hkd,
                    Rsum
                ], Dflts),
                Gid
            ];
        false ->
            S1 = case (not (Cached =:= nil orelse Cached =:= [])) of
                true -> Steps;
                false -> al_cons([b, Rk, xa_mpat_many(['__xa_b_map-get', M, Qk])], Steps)
            end,
            S2 = case (Hkd =:= has) of
                true -> al_cons([b, Hk, ['if', Rk, true, xa_mpat_many(['__xa_b_map-has', M, Qk])]], S1);
                false -> S1
            end,
            Pres = case (Hkd =:= has) of
                true -> Hk;
                false -> case (Hkd =:= rk) of
                    true -> Rk;
                    false -> nil
                end
            end,
            case (Mode =:= "req") of
                true -> [
                    al_cons([0, al_nth(2, F), Rk, xa_mpat_fsdx(Msdx, Kstr, req, Pri, Rsum), nil], Rem),
                    case (Pres =:= nil orelse Pres =:= []) of
                        true -> S2;
                        false -> al_cons([true, Pres], S2)
                    end,
                    Dflts,
                    Gid
                ];
                false -> case (Mode =:= "opt") of
                    true -> [al_cons([0, al_nth(2, F), Rk, xa_mpat_fsdx(Msdx, Kstr, opt, Pri, Rsum), nil], Rem), S2, Dflts, Gid];
                    false -> [
                        Rem,
                        S2,
                        al_cons([
                            al_nth(2, F),
                            Rk,
                            Pres,
                            al_nth(3, F),
                            xa_mpat_fsdx(Msdx, Kstr, dflt, Pri, Rsum),
                            Msdx,
                            Kstr,
                            Pri,
                            nil,
                            nil,
                            nil,
                            Rsum
                        ], Dflts),
                        Gid
                    ]
                end
            end
    end.

%% Compiles one pattern item; returns `(stk steps outs gid)`.
xa_mpat_pc_pat(It, Rem, Steps, Outs, Gid, Ctx) ->
    P = al_nth(1, It),
    V = al_nth(2, It),
    Sdx = al_nth(3, It),
    Top = al_nth(4, It),
    AllowAdt = al_nth(2, Ctx),
    Stbl = al_nth(3, Ctx),
    Hn = xa_mpat_hn(P),
    case al_truthy(xa_mac_pat_var_sym_p(P, AllowAdt, Stbl)) of
        true -> [Rem, Steps, al_cons([P, V, Sdx], Outs), Gid];
        false -> case al_truthy(xa_mpat_wild_p(P)) of
            true -> [Rem, Steps, Outs, Gid];
            false -> case ((Hn =:= "") orelse (Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                true -> Tr = xa_mac_pt_eval(P, V, AllowAdt, nil, Stbl, Gid),
                [
                    Rem,
                    case (al_car(Tr) =:= true) of
                        true -> Steps;
                        false -> al_cons([true, al_car(Tr)], Steps)
                    end,
                    Outs,
                    al_cdr(Tr)
                ];
                false -> case (Hn =:= "list") of
                    true -> [al_cons([0, xa_mac_desugar_list(al_cdr(P)), V, Sdx, Top], Rem), Steps, Outs, Gid];
                    false -> case (Hn =:= "cons") of
                        true -> case (not (xa_list_len(al_cdr(P)) =:= 2)) of
                            true -> error("match: cons pattern expects 2 args");
                            false ->
                                R = xa_mpat_pc_slots(
                                    al_cdr(P),
                                    0,
                                    V,
                                    Sdx,
                                    [['__xa_b_car', V], ['__xa_b_cdr', V]],
                                    [['__xa_b_car', Sdx], ['__xa_b_cdr', Sdx]],
                                    nil,
                                    al_cons([true, ['__xa_b_pairp', V]], Steps),
                                    Gid
                                ),
                                [xa_obj_wasm_bs(al_nth(0, R), Rem), al_nth(1, R), Outs, al_nth(2, R)]
                        end;
                        false -> case (Hn =:= "vec") of
                            true -> K = xa_list_len(al_cdr(P)),
                            Tst = ['and', ['__xa_b_vecp', V], ['__xa_b_fx=', xa_mpat_many(['__xa_b_vec-len', V]), K]],
                            R_1 = xa_mpat_pc_slots(
                                al_cdr(P),
                                0,
                                V,
                                Sdx,
                                xa_mpat_vref_reads(K, 0, V, nil),
                                xa_mpat_vref_reads(K, 0, Sdx, nil),
                                nil,
                                al_cons([true, Tst], Steps),
                                Gid
                            ),
                            [xa_obj_wasm_bs(al_nth(0, R_1), Rem), al_nth(1, R_1), Outs, al_nth(2, R_1)];
                            false -> case (Hn =:= "record") of
                                true -> R_2 = xa_mpat_pc_record(P, V, Sdx, Top, Rem, Steps, Gid, Ctx),
                                [al_nth(0, R_2), al_nth(1, R_2), Outs, al_nth(2, R_2)];
                                false -> case (Hn =:= ":") of
                                    true -> Pt = xa_mpat_parse_ty(P),
                                    Pri = case al_truthy(Top) of
                                        true -> al_nth(1, Ctx);
                                        false -> nil
                                    end,
                                    Tsdx = xa_mpat_mark(Sdx, ['__xa_mty', al_cdr(Pt), Pri]),
                                    Tr_1 = xa_mpat_type_test(al_cdr(Pt), V, Stbl, Gid),
                                    Chk = [true, xa_mpat_mark(true, ['__xa_mchk', Tsdx])],
                                    [
                                        al_cons([0, al_car(Pt), V, Tsdx, nil], Rem),
                                        case (al_car(Tr_1) =:= true) of
                                            true -> al_cons(Chk, Steps);
                                            false -> [[true, al_car(Tr_1)] | al_cons(Chk, Steps)]
                                        end,
                                        Outs,
                                        al_cdr(Tr_1)
                                    ];
                                    false -> case (Hn =:= "or") of
                                        true -> error("Match error: internal: or pattern reached the probe compiler");
                                        false -> R_3 = xa_mpat_pc_nominal(
                                            P,
                                            V,
                                            Sdx,
                                            case al_truthy(Top) of
                                                true -> al_nth(1, Ctx);
                                                false -> nil
                                            end,
                                            Rem,
                                            Steps,
                                            Gid,
                                            Ctx
                                        ),
                                        [al_nth(0, R_3), al_nth(1, R_3), Outs, al_nth(2, R_3)]
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Explicit-stack probe compiler over work items; returns `(steps dflts outs gid)` (steps and dflts newest first).
xa_mpat_pc_loop(Stk, Steps, Dflts, Outs, Gid, Ctx) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> [Steps, Dflts, Outs, Gid];
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            Kind = al_car(It),
            case (Kind =:= 0) of
                true -> R = xa_mpat_pc_pat(It, Rem, Steps, Outs, Gid, Ctx),
                xa_mpat_pc_loop(al_nth(0, R), al_nth(1, R), Dflts, al_nth(2, R), al_nth(3, R), Ctx);
                false -> case (Kind =:= 1) of
                    true -> R_1 = xa_mpat_pc_field(It, Rem, Steps, Dflts, Gid, Ctx),
                    xa_mpat_pc_loop(al_nth(0, R_1), al_nth(1, R_1), al_nth(2, R_1), Outs, al_nth(3, R_1), Ctx);
                    false -> Tst = [
                        '__xa_b_fx=',
                        xa_mpat_many(['__xa_b_map-len', al_nth(1, It)]),
                        xa_mpat_count_expr(al_nth(2, It), al_nth(3, It))
                    ],
                    xa_mpat_pc_loop(Rem, al_cons([true, Tst], Steps), Dflts, Outs, Gid, Ctx)
                end
            end
    end.

%% Phase 2: binds every defaulted field in written order (emitting deferred `&open` probes first, then
%% `(if present value default)` with the default expanded and wrapped for the checker); returns `(binds outs gid)`.
xa_mpat_pc_dflts(Ds, Binds, Outs, Gid, Stbl) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> [lists:reverse(Binds), Outs, Gid];
        false ->
            D = al_car(Ds),
            X = al_nth(0, D),
            Rk = al_nth(1, D),
            Pres0 = al_nth(2, D),
            Dm = al_nth(8, D),
            Dqk = al_nth(9, D),
            Dhkd = al_nth(10, D),
            B1 = case (Dm =:= nil orelse Dm =:= []) of
                true -> Binds;
                false -> al_cons([Rk, xa_mpat_many(['__xa_b_map-get', Dm, Dqk])], Binds)
            end,
            B2 = case ((not (Dm =:= nil orelse Dm =:= [])) andalso (Dhkd =:= has)) of
                true -> al_cons([Pres0, ['if', Rk, true, xa_mpat_many(['__xa_b_map-has', Dm, Dqk])]], B1);
                false -> B1
            end,
            Ptest = case ((not (Dm =:= nil orelse Dm =:= [])) andalso (Dhkd =:= rk)) of
                true -> Rk;
                false -> Pres0
            end,
            Rw = xa_mac_rw_eval(al_nth(3, D), nil, Stbl, Gid),
            Wrapped = xa_mpat_mark(
                al_car(Rw),
                ['__xa_mdflt', al_nth(5, D), al_sym(al_nth(6, D)), al_nth(7, D), al_nth(11, D)]
            ),
            Gp = xa_mac_gensym(al_cdr(Rw)),
            Tmp = al_car(Gp),
            xa_mpat_pc_dflts(
                al_cdr(Ds),
                al_cons([Tmp, ['if', Ptest, Rk, Wrapped]], B2),
                case al_truthy(xa_mpat_wild_p(X)) of
                    true -> Outs;
                    false -> al_cons([X, Tmp, al_nth(4, D)], Outs)
                end,
                al_cdr(Gp),
                Stbl
            )
    end.

%% Compiles an `or`-free pattern against root `g`; returns `(steps p2binds outs gid)`.
xa_mpat_probe(Pat, G, Ctx, Gid) ->
    R = xa_mpat_pc_loop([[0, Pat, G, G, true]], nil, nil, nil, Gid, Ctx),
    D = xa_mpat_pc_dflts(lists:reverse(al_nth(1, R)), nil, al_nth(2, R), al_nth(3, R), al_nth(3, Ctx)),
    [al_nth(0, R), al_nth(0, D), al_nth(1, D), al_nth(2, D)].

%% Folds newest-first steps around `acc`: temporaries become `let`s, tests `(and e acc)` when `fail` is `nil`
%% (avoiding `t`/`nil` materialization in truthiness probes) or `(if e acc fail)` otherwise.
xa_mpat_fold(Steps, Acc, Fail) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> Acc;
        false -> case (al_car(al_car(Steps)) =:= b) of
            true -> xa_mpat_fold(
                al_cdr(Steps),
                ['let', [[al_nth(1, al_car(Steps)), al_nth(2, al_car(Steps))]], Acc],
                Fail
            );
            false -> E = al_nth(1, al_car(Steps)),
            xa_mpat_fold(
                al_cdr(Steps),
                case (E =:= true) of
                    true -> Acc;
                    false -> case ((Fail =:= nil orelse Fail =:= []) andalso (Acc =:= true)) of
                        true -> E;
                        false -> case (Fail =:= nil orelse Fail =:= []) of
                            true -> ['and', E, Acc];
                            false -> ['if', E, Acc, Fail]
                        end
                    end
                end,
                Fail
            )
        end
    end.

%% `(tmp sdx)` an alternative recorded for binder `x`, matched case-insensitively.
xa_mpat_out_of(X, Outs) ->
    case (Outs =:= nil orelse Outs =:= []) of
        true -> error(("Match error: or-pattern alternatives must bind identical variables, missing " ++ al_str(X)));
        false -> case (string:lowercase(al_str(al_car(al_car(Outs)))) =:= string:lowercase(al_str(X))) of
            true -> al_cdr(al_car(Outs));
            false -> xa_mpat_out_of(X, al_cdr(Outs))
        end
    end.

%% Temporaries (and descriptors) of every binder in `vnames` order: returns `(tmps . sdxs)`.
xa_mpat_outs_for(Vnames, Outs, Tmps, Sdxs) ->
    case (Vnames =:= nil orelse Vnames =:= []) of
        true -> al_cons(lists:reverse(Tmps), lists:reverse(Sdxs));
        false ->
            O = xa_mpat_out_of(al_car(Vnames), Outs),
            xa_mpat_outs_for(al_cdr(Vnames), Outs, al_cons(al_car(O), Tmps), al_cons(al_nth(1, O), Sdxs))
    end.

%% Success and failure results of an alternative's probe for `nv` binders.
xa_mpat_succ(Nv, Tmps) ->
    case (Nv =:= 0) of
        true -> true;
        false -> case (Nv =< 7) of
            true -> [values | al_cons([quote, true], Tmps)];
            false -> ['__xa_b_vec' | al_cons([quote, true], Tmps)]
        end
    end.

%% Failure result matching `xa-mpat-succ`.
xa_mpat_fail(Nv) ->
    case ((Nv > 0) andalso (Nv =< 7)) of
        true -> al_cons(values, xa_mac_mk_nils((Nv + 1), nil));
        false -> nil
    end.

%% Compiles every alternative into its probe expression; returns `(codes sdx-lists gid)` in order.
xa_mpat_alt_codes(Alts, Vnames, Nv, Ctx, Gid, Codes, Sdxl) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> [lists:reverse(Codes), lists:reverse(Sdxl), Gid];
        false ->
            Pr = xa_mpat_probe(al_car(Alts), al_nth(0, Ctx), Ctx, Gid),
            Ts = xa_mpat_outs_for(Vnames, al_nth(2, Pr), nil, nil),
            Succ = xa_mpat_succ(Nv, al_car(Ts)),
            Body = case al_null(al_nth(1, Pr)) of
                true -> Succ;
                false -> ['let*', al_nth(1, Pr), Succ]
            end,
            Code = xa_mpat_fold(al_nth(0, Pr), Body, xa_mpat_fail(Nv)),
            xa_mpat_alt_codes(
                al_cdr(Alts),
                Vnames,
                Nv,
                Ctx,
                al_nth(3, Pr),
                al_cons(Code, Codes),
                al_cons(al_cdr(Ts), Sdxl)
            )
    end.

%% Fresh gensyms, `n` of them; returns `(syms . gid)`.
xa_mpat_gensyms(N, Gid, Acc) ->
    case (N =< 0) of
        true -> al_cons(lists:reverse(Acc), Gid);
        false ->
            Gp = xa_mac_gensym(Gid),
            xa_mpat_gensyms((N - 1), al_cdr(Gp), al_cons(al_car(Gp), Acc))
    end.

%% Chains alternative probes (reversed list) so the first that matches supplies the binder values.
xa_mpat_chain_alts(Rcodes, Nv, Acc, Gid) ->
    case (Rcodes =:= nil orelse Rcodes =:= []) of
        true -> al_cons(Acc, Gid);
        false ->
            C = al_car(Rcodes),
            case (Nv =:= 0) of
                true -> xa_mpat_chain_alts(al_cdr(Rcodes), Nv, ['if', C, true, Acc], Gid);
                false -> case (Nv =< 7) of
                    true -> Gs = xa_mpat_gensyms((Nv + 1), Gid, nil),
                    Ok = al_car(al_car(Gs)),
                    Ss = al_cdr(al_car(Gs)),
                    xa_mpat_chain_alts(
                        al_cdr(Rcodes),
                        Nv,
                        ['mv-let', al_car(Gs), C, ['if', Ok, [values | al_cons([quote, true], Ss)], Acc]],
                        al_cdr(Gs)
                    );
                    false -> Gp = xa_mac_gensym(Gid),
                    xa_mpat_chain_alts(
                        al_cdr(Rcodes),
                        Nv,
                        ['let', [[al_car(Gp), C]], ['if', al_car(Gp), al_car(Gp), Acc]],
                        al_cdr(Gp)
                    )
                end
            end
    end.

%% The i-th descriptor of every alternative, de-duplicated, as an `__xa_msrc` spec.
xa_mpat_msrc(Sdxl, I, Acc) ->
    case (Sdxl =:= nil orelse Sdxl =:= []) of
        true -> al_cons('__xa_msrc', lists:reverse(Acc));
        false ->
            D = al_nth(I, al_car(Sdxl)),
            xa_mpat_msrc(
                al_cdr(Sdxl),
                I,
                case al_truthy(xa_air_dual_str_mem_p(D, Acc)) of
                    true -> Acc;
                    false -> al_cons(D, Acc)
                end
            )
    end.

%% Binder bindings at the arm site: each binder reads its slot through an `__xa_msrc` typing marker.
xa_mpat_site_binds(Vnames, Slots, Sdxl, I, Acc) ->
    case (Vnames =:= nil orelse Vnames =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_mpat_site_binds(
                al_cdr(Vnames),
                al_cdr(Slots),
                Sdxl,
                (I + 1),
                al_cons([al_car(Vnames), xa_mpat_mark(al_car(Slots), xa_mpat_msrc(Sdxl, I, nil))], Acc)
            )
    end.

%% Slot reads of a packed binder vector `pk` (slot 0 is the success flag).
xa_mpat_pk_slots(N, Pk, I, Acc) ->
    case (I > N) of
        true -> lists:reverse(Acc);
        false -> xa_mpat_pk_slots(N, Pk, (I + 1), al_cons(['__xa_b_vec-ref', Pk, I], Acc))
    end.

%% Symbols occurring in an expression (explicit stack), added to an AVL set.
xa_mpat_syms_in(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case al_pairp(al_car(Stk)) of
            true -> xa_mpat_syms_in([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Acc);
            false -> case (is_atom(al_car(Stk)) andalso (not al_null(al_car(Stk)))) of
                true -> xa_mpat_syms_in(al_cdr(Stk), xa_avl_put(al_str(al_car(Stk)), true, Acc));
                false -> xa_mpat_syms_in(al_cdr(Stk), Acc)
            end
        end
    end.

%% Keeps the temporaries (newest-first steps) that binders need, transitively; returns binds in order.
xa_mpat_needed_binds(Steps, Need, Acc) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> Acc;
        false -> case ((al_car(al_car(Steps)) =:= b) andalso
            al_truthy(xa_sb_has_p(al_str(al_nth(1, al_car(Steps))), Need))) of
            true -> xa_mpat_needed_binds(
                al_cdr(Steps),
                xa_mpat_syms_in([al_nth(2, al_car(Steps))], Need),
                al_cons([al_nth(1, al_car(Steps)), al_nth(2, al_car(Steps))], Acc)
            );
            false -> xa_mpat_needed_binds(al_cdr(Steps), Need, Acc)
        end
    end.

%% Wraps `e` in `let*` over `bnds` when there are any.
xa_mpat_let_star_(Bnds, E) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> E;
        false -> ['let*', Bnds, E]
    end.

%% Record-free single-alternative arm: a pure test, then the binders re-read their positions (pure projections)
%% inside the accepted branch, exactly like an ordinary pattern arm.
xa_mpat_simple_arm(Alt, Vnames, Hasg, Guard, Body, Next, Ctx, Gid) ->
    Pr = xa_mpat_probe(Alt, al_nth(0, Ctx), Ctx, Gid),
    Ts = xa_mpat_outs_for(Vnames, al_nth(2, Pr), nil, nil),
    Tst = xa_mpat_fold(al_nth(0, Pr), true, nil),
    Need = xa_mpat_syms_in(al_car(Ts), nil),
    Pb = xa_mpat_needed_binds(al_nth(0, Pr), Need, nil),
    Sb = xa_mpat_site_binds(Vnames, al_car(Ts), [al_cdr(Ts)], 0, nil),
    Bnds = xa_append_fast(Pb, Sb),
    Gb = xa_mpat_let_star_(Bnds, Guard),
    Tb = xa_mpat_let_star_(Bnds, Body),
    al_cons(case ((Tst =:= true) andalso (Hasg =:= nil orelse Hasg =:= [])) of
    true -> Tb;
    false -> case (Tst =:= true) of
        true -> ['if', Gb, Tb, Next];
        false -> case (Hasg =:= nil orelse Hasg =:= []) of
            true -> ['if', Tst, Tb, Next];
            false -> ['if', ['if', Tst, Gb, nil], Tb, Next]
        end
    end
end, al_nth(3, Pr)).

%% True when `e` is a tiny fallback expression safe to repeat across up to 4 test arms without code bloat.
xa_mpat_trivial_fail_p(E) ->
    ((not (is_list(E) andalso E =/= [])) orelse (E =:= ['__xa_b_error', "Match failure"])).

%% Number of non-trivial `'t` test steps in `steps`.
xa_mpat_count_tests(Steps, Acc) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> Acc;
        false -> case ((al_car(al_car(Steps)) =:= true) andalso (not (al_nth(1, al_car(Steps)) =:= true))) of
            true -> xa_mpat_count_tests(al_cdr(Steps), (Acc + 1));
            false -> xa_mpat_count_tests(al_cdr(Steps), Acc)
        end
    end.

%% True when AST `e` has at most `lim` cons/atom nodes (explicit-stack bounded counter for avoiding fallback bloat).
xa_mpat_small_expr_loop(Stk, N, Lim) ->
    case (N > Lim) of
        true -> nil;
        false -> case (Stk =:= nil orelse Stk =:= []) of
            true -> true;
            false -> case al_pairp(al_car(Stk)) of
                true -> xa_mpat_small_expr_loop(
                    [al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))],
                    (N + 1),
                    Lim
                );
                false -> xa_mpat_small_expr_loop(al_cdr(Stk), (N + 1), Lim)
            end
        end
    end.

%% True when `e` fits within `lim` AST nodes.
xa_mpat_small_expr_p(E, Lim) ->
    xa_mpat_small_expr_loop([E], 0, Lim).

%% Single-alternative record arm with no guard and a trivial fallback: folds probe tests directly around Phase-2
%% defaults and binder bindings without `mv-let` / `values` scaffolding.
xa_mpat_direct_rec_arm(Alt, Vnames, Body, Next, Ctx, Gid) ->
    Pr = xa_mpat_probe(Alt, al_nth(0, Ctx), Ctx, Gid),
    Ts = xa_mpat_outs_for(Vnames, al_nth(2, Pr), nil, nil),
    case (xa_mpat_count_tests(al_nth(0, Pr), 0) =< 4) of
        true ->
            Sb = xa_mpat_site_binds(Vnames, al_car(Ts), [al_cdr(Ts)], 0, nil),
            ArmBody = xa_mpat_let_star_(xa_append_fast(al_nth(1, Pr), Sb), Body),
            al_cons(xa_mpat_fold(al_nth(0, Pr), ArmBody, Next), al_nth(3, Pr));
        false ->
            Nv = xa_list_len(Vnames),
            Succ = xa_mpat_succ(Nv, al_car(Ts)),
            Pbody = case al_null(al_nth(1, Pr)) of
                true -> Succ;
                false -> ['let*', al_nth(1, Pr), Succ]
            end,
            Code = xa_mpat_fold(al_nth(0, Pr), Pbody, xa_mpat_fail(Nv)),
            Sdxl = [al_cdr(Ts)],
            xa_mpat_mv_wrap(Code, Sdxl, Vnames, Nv, nil, nil, Body, Next, al_nth(3, Pr))
    end.

%% Wraps a compiled multi-value or packed-vector probe `code` into the arm dispatch expression.
xa_mpat_mv_wrap(Code, Sdxl, Vnames, Nv, Hasg, Guard, Body, Next, Gid) ->
    case (Nv =:= 0) of
        true -> al_cons([
    'if',
    case al_truthy(Hasg) of
        true -> ['if', Code, Guard, nil];
        false -> Code
    end,
    Body,
    Next
], Gid);
        false -> case (Nv =< 7) of
            true -> Gs = xa_mpat_gensyms((Nv + 1), Gid, nil),
            Ok = al_car(al_car(Gs)),
            Binds = xa_mpat_site_binds(Vnames, al_cdr(al_car(Gs)), Sdxl, 0, nil),
            al_cons(['mv-let', al_car(Gs), Code, xa_mac_or_selected_arm(Ok, Binds, Hasg, Guard, Body, Next)], al_cdr(Gs));
            false -> Gp = xa_mac_gensym(Gid),
            Pk = al_car(Gp),
            Binds_1 = xa_mpat_site_binds(Vnames, xa_mpat_pk_slots(Nv, Pk, 1, nil), Sdxl, 0, nil),
            al_cons(['let', [[Pk, Code]], xa_mac_or_selected_arm(Pk, Binds_1, Hasg, Guard, Body, Next)], al_cdr(Gp))
        end
    end.

%% Compiles one arm whose pattern holds record or type patterns. `ctx` is `(g priors allow-adt stbl rinfo fcache sm)`.
xa_mpat_rich_arm(Pat, Hasg, Guard, Body, Next, Ctx, Gid) ->
    AllowAdt = al_nth(2, Ctx),
    Stbl = al_nth(3, Ctx),
    _V = xa_mpat_validate_loop([[Pat]], Stbl),
    Vnames = xa_mpat_binders(Pat, AllowAdt, Stbl),
    Nv = xa_list_len(Vnames),
    Alts = xa_mpat_alts_eval(Pat, nil),
    case (Alts =:= nil orelse Alts =:= []) of
        true -> al_cons(Next, Gid);
        false -> case (al_null(al_cdr(Alts)) andalso al_null(xa_mpat_has_rec_p(Pat))) of
            true -> xa_mpat_simple_arm(al_car(Alts), Vnames, Hasg, Guard, Body, Next, Ctx, Gid);
            false -> case (al_null(al_cdr(Alts)) andalso
                (Hasg =:= nil orelse Hasg =:= []) andalso
                (Nv > 0) andalso
                al_truthy(xa_mpat_trivial_fail_p(Next))) of
                true -> xa_mpat_direct_rec_arm(al_car(Alts), Vnames, Body, Next, Ctx, Gid);
                false -> xa_mpat_mv_arm(Alts, Vnames, Nv, Hasg, Guard, Body, Next, Ctx, Gid)
            end
        end
    end.

%% Arm with records or several alternatives: one probe expression yields the success flag and binder values
%% (`mv-let` up to 7 binders, a packed vector beyond), so nothing is re-probed and no default runs twice.
xa_mpat_mv_arm(Alts, Vnames, Nv, Hasg, Guard, Body, Next, Ctx, Gid) ->
    Ac = xa_mpat_alt_codes(Alts, Vnames, Nv, Ctx, Gid, nil, nil),
    Rc = lists:reverse(al_nth(0, Ac)),
    Ch = xa_mpat_chain_alts(al_cdr(Rc), Nv, al_car(Rc), al_nth(2, Ac)),
    xa_mpat_mv_wrap(al_car(Ch), al_nth(1, Ac), Vnames, Nv, Hasg, Guard, Body, Next, al_cdr(Ch)).

%% True for an irrefutable sub-pattern: a binder or `_`.
xa_mpat_irref_p(P, AllowAdt, Stbl) ->
    case xa_mpat_wild_p(P) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_mac_pat_var_sym_p(P, AllowAdt, Stbl)
    end.

%% True when every pattern of `ps` is irrefutable.
xa_mpat_all_irref_p(Ps, AllowAdt, Stbl) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_truthy(xa_mpat_irref_p(al_car(Ps), AllowAdt, Stbl)) of
            true -> xa_mpat_all_irref_p(al_cdr(Ps), AllowAdt, Stbl);
            false -> nil
        end
    end.

%% Summary of a literal or quoted atom pattern.
xa_mpat_sum_atom(P) ->
    case (P =:= nil orelse P =:= []) of
        true -> ["nil"];
        false -> case (P =:= true) of
            true -> ["t"];
            false -> case is_list(P) of
                true -> ["lit", "str"];
                false -> case is_float(P) of
                    true -> ["lit", "f64"];
                    false -> case is_number(P) of
                        true -> [
                            "lit",
                            case al_truthy(xa_fixnum_fits(P)) of
                                true -> "fix";
                                false -> "big"
                            end
                        ];
                        false -> case (is_atom(P) andalso al_truthy(xa_str_in(string:lowercase(al_str(P)), "nil"))) of
                            true -> ["nil"];
                            false -> case (is_atom(P) andalso al_truthy(xa_str_in(string:lowercase(al_str(P)), "t"))) of
                                true -> ["t"];
                                false -> case (xa_mpat_hn(P) =:= "quote") of
                                    true -> Qv = al_nth(1, P),
                                    case (Qv =:= nil orelse Qv =:= []) of
                                        true -> ["nil"];
                                        false -> case (Qv =:= true) of
                                            true -> ["t"];
                                            false -> case is_atom(Qv) of
                                                true -> ["sym", al_str(Qv)];
                                                false -> case is_list(Qv) of
                                                    true -> ["lit", "str"];
                                                    false -> case is_float(Qv) of
                                                        true -> ["lit", "f64"];
                                                        false -> case is_number(Qv) of
                                                            true -> [
                                                                "lit",
                                                                case al_truthy(xa_fixnum_fits(Qv)) of
                                                                    true -> "fix";
                                                                    false -> "big"
                                                                end
                                                            ];
                                                            false -> ["lit", "other"]
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end;
                                    false -> ["lit", "other"]
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Summary of a struct or variant pattern (`args` nil for a nullary variant symbol).
xa_mpat_sum_nominal(Hn, Args, AllowAdt, Stbl) ->
    Shit = xa_avl_get(Hn, Stbl),
    Vrec = xa_sb_get_val(("__data_var:" ++ Hn), Stbl),
    case (not (Shit =:= nil orelse Shit =:= [])) of
        true -> ["struct", Hn, xa_mpat_all_irref_p(Args, AllowAdt, Stbl)];
        false -> case (is_list(Vrec) andalso Vrec =/= []) of
            true -> ["var", al_nth(0, Vrec), Hn, xa_mpat_all_irref_p(Args, AllowAdt, Stbl)];
            false -> ["other"]
        end
    end.

%% Explicit-stack summary builder (records and `or` recurse through frames).
xa_mpat_sum_eval(P, AllowAdt, Stbl, Kstk) ->
    Hn = xa_mpat_hn(P),
    case al_truthy(xa_mpat_irref_p(P, AllowAdt, Stbl)) of
        true -> xa_mpat_sum_cont(["w"], AllowAdt, Stbl, Kstk);
        false -> case (is_atom(P) andalso
            (not (P =:= nil orelse P =:= [])) andalso
            (not (P =:= true)) andalso
            al_pairp(xa_sb_get_val(("__data_var:" ++ string:lowercase(al_str(P))), Stbl)) andalso
            al_null(xa_str_in(string:lowercase(al_str(P)), "t", "nil"))) of
            true -> xa_mpat_sum_cont(
                xa_mpat_sum_nominal(string:lowercase(al_str(P)), nil, AllowAdt, Stbl),
                AllowAdt,
                Stbl,
                Kstk
            );
            false -> case ((Hn =:= "") orelse (Hn =:= "quote")) of
                true -> xa_mpat_sum_cont(xa_mpat_sum_atom(P), AllowAdt, Stbl, Kstk);
                false -> case (Hn =:= "__xa_vec_lit") of
                    true -> xa_mpat_sum_cont(["lit", "vec"], AllowAdt, Stbl, Kstk);
                    false -> case al_null(xa_asm_proper_list_p(P)) of
                        true -> xa_mpat_sum_cont(["other"], AllowAdt, Stbl, Kstk);
                        false -> case (Hn =:= "list") of
                            true -> xa_mpat_sum_cont(
                                case al_null(al_cdr(P)) of
                                    true -> ["nil"];
                                    false -> ["pair", nil]
                                end,
                                AllowAdt,
                                Stbl,
                                Kstk
                            );
                            false -> case (Hn =:= "cons") of
                                true -> xa_mpat_sum_cont(["pair", xa_mpat_all_irref_p(al_cdr(P), AllowAdt, Stbl)], AllowAdt, Stbl, Kstk);
                                false -> case (Hn =:= "vec") of
                                    true -> xa_mpat_sum_cont(["vec"], AllowAdt, Stbl, Kstk);
                                    false -> case (Hn =:= ":") of
                                        true -> Pt = xa_mpat_parse_ty(P),
                                        xa_mpat_sum_cont(
                                            ["ty", al_cdr(Pt), xa_mpat_irref_p(al_car(Pt), AllowAdt, Stbl)],
                                            AllowAdt,
                                            Stbl,
                                            Kstk
                                        );
                                        false -> case (Hn =:= "record") of
                                            true -> Pr = xa_mpat_parse_rec(P),
                                            case al_null(al_car(Pr)) of
                                                true -> xa_mpat_sum_cont(["rec", (not al_truthy(al_nth(1, Pr))), nil], AllowAdt, Stbl, Kstk);
                                                false ->
                                                    xa_mpat_sum_eval(
                                                        al_nth(2, al_car(al_car(Pr))),
                                                        AllowAdt,
                                                        Stbl,
                                                        al_cons(["rec", (not al_truthy(al_nth(1, Pr))), nil, al_car(Pr)], Kstk)
                                                    )
                                            end;
                                            false -> case (Hn =:= "or") of
                                                true -> case al_null(al_cdr(P)) of
                                                    true -> xa_mpat_sum_cont(["or", nil], AllowAdt, Stbl, Kstk);
                                                    false -> xa_mpat_sum_eval(al_nth(1, P), AllowAdt, Stbl, al_cons(["or", nil, al_cdr(al_cdr(P))], Kstk))
                                                end;
                                                false -> xa_mpat_sum_cont(xa_mpat_sum_nominal(Hn, al_cdr(P), AllowAdt, Stbl), AllowAdt, Stbl, Kstk)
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

%% Continuation of `xa-mpat-sum-eval`.
xa_mpat_sum_cont(Val, AllowAdt, Stbl, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            case (al_car(Fr) =:= "or") of
                true ->
                    Done = al_cons(Val, al_nth(1, Fr)),
                    Todo = al_nth(2, Fr),
                    case (Todo =:= nil orelse Todo =:= []) of
                        true -> xa_mpat_sum_cont(["or", lists:reverse(Done)], AllowAdt, Stbl, Rem);
                        false -> xa_mpat_sum_eval(al_car(Todo), AllowAdt, Stbl, al_cons(["or", Done, al_cdr(Todo)], Rem))
                    end;
                false ->
                    F = al_car(al_nth(3, Fr)),
                    Done_1 = al_cons([al_car(F), al_nth(1, F), Val], al_nth(2, Fr)),
                    Todo_1 = al_cdr(al_nth(3, Fr)),
                    case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                        true -> xa_mpat_sum_cont(["rec", al_nth(1, Fr), lists:reverse(Done_1)], AllowAdt, Stbl, Rem);
                        false ->
                            xa_mpat_sum_eval(
                                al_nth(2, al_car(Todo_1)),
                                AllowAdt,
                                Stbl,
                                al_cons(["rec", al_nth(1, Fr), Done_1, Todo_1], Rem)
                            )
                    end
            end
    end.

%% Summary of a top-level arm pattern.
xa_mpat_summary(P, AllowAdt, Stbl) ->
    xa_mpat_sum_eval(P, AllowAdt, Stbl, nil).

%% Data type of a top-level variant summary (a variant, or an `or` of variants of one data type), else nil.
xa_mpat_sum_data(S) ->
    xa_mpat_sum_data_loop([S], nil).

%% Worklist of `xa-mpat-sum-data`: every leaf must be a variant summary of the same data type.
xa_mpat_sum_data_loop(Stk, D) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> D;
        false -> case (al_car(al_car(Stk)) =:= "var") of
            true -> case ((D =:= nil orelse D =:= []) orelse (D =:= al_nth(1, al_car(Stk)))) of
                true -> xa_mpat_sum_data_loop(al_cdr(Stk), al_nth(1, al_car(Stk)));
                false -> nil
            end;
            false -> case ((al_car(al_car(Stk)) =:= "or") andalso al_pairp(al_nth(1, al_car(Stk)))) of
                true -> xa_mpat_sum_data_loop(xa_append_fast(al_nth(1, al_car(Stk)), al_cdr(Stk)), D);
                false -> nil
            end
        end
    end.

%% Distinct data types of top-level variant summaries.
xa_mpat_sum_datas(Sums, Acc) ->
    case (Sums =:= nil orelse Sums =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = xa_mpat_sum_data(al_car(Sums)),
            xa_mpat_sum_datas(
                al_cdr(Sums),
                case ((D =:= nil orelse D =:= []) orelse al_truthy(xa_air_dual_str_mem_p(D, Acc))) of
                    true -> Acc;
                    false -> al_cons(D, Acc)
                end
            )
    end.

%% Matrix-view clauses whose top-level summary is a variant arm of data type `d`.
xa_mpat_data_scls(Mscls, Sums, D, Acc) ->
    case (Mscls =:= nil orelse Mscls =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_mpat_data_scls(
                al_cdr(Mscls),
                al_cdr(Sums),
                D,
                case (xa_mpat_sum_data(al_car(Sums)) =:= D) of
                    true -> al_cons(al_car(Mscls), Acc);
                    false -> Acc
                end
            )
    end.

%% Variants of `vmeta` that the unguarded variant arms `dscls` do not cover (Maranget matrix per variant).
xa_mpat_missing_vars(Vmeta, Drec, Dscls, Stbl, Acc) ->
    case (Vmeta =:= nil orelse Vmeta =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Vent = al_car(Vmeta),
            Vn = al_car(Vent),
            Rows = xa_mac_adt_ung_vrows(Dscls, Vn, nil),
            Raw = al_cdr(assoc(Vn, al_nth(5, Drec))),
            Types = xa_mac_mat_field_domains(al_nth(3, Vent), Raw, al_nth(4, Drec), nil, nil),
            Ok = case (not (Rows =:= nil orelse Rows =:= [])) of
                true ->
                    xa_mac_mat_exhaust_loop([al_cons(Rows, Types)], Stbl);
                false -> nil
            end,
            xa_mpat_missing_vars(
                al_cdr(Vmeta),
                Drec,
                Dscls,
                Stbl,
                case al_truthy(Ok) of
                    true -> Acc;
                    false -> al_cons(Vn, Acc)
                end
            )
    end.

%% Per data type of the arms: `(data (variants ...) (uncovered-by-variant-arms ...))`.
xa_mpat_adt_info(Datas, Mscls, Sums, Stbl, Acc) ->
    case (Datas =:= nil orelse Datas =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Datas),
            Drec = xa_sb_get_val(("__data_type:" ++ D), Stbl),
            Vmeta = case (is_list(Drec) andalso Drec =/= []) of
                true -> al_nth(2, Drec);
                false -> nil
            end,
            Dscls = xa_mpat_data_scls(Mscls, Sums, D, nil),
            xa_mpat_adt_info(
                al_cdr(Datas),
                Mscls,
                Sums,
                Stbl,
                al_cons([D, xa_air_wproof_term_idxs(Vmeta, nil), xa_mpat_missing_vars(Vmeta, Drec, Dscls, Stbl, nil)], Acc)
            )
    end.

%% True for the synthetic wildcard `__xa_msyn` that `if-match` / `when-match` place in their fallback arm.
xa_mpat_syn_p(P) ->
    (is_atom(P) andalso (not (P =:= nil orelse P =:= [])) andalso (al_str(P) =:= "__xa_msyn")).

%% Data type of a top-level variant pattern (a variant, a nullary variant symbol or an `or` of them), else nil.
xa_mpat_top_data(P, Stbl) ->
    Hn = case (is_atom(P) andalso (not (P =:= nil orelse P =:= [])) andalso (not (P =:= true))) of
        true -> string:lowercase(al_str(P));
        false -> case al_truthy(xa_mpat_rec_p(P)) of
            true -> "";
            false -> xa_mpat_hn(P)
        end
    end,
    case (Hn =:= "or") of
        true -> case al_pairp(al_cdr(P)) of
            true -> xa_mpat_top_data(al_nth(1, P), Stbl);
            false -> nil
        end;
        false -> case (Hn =:= "") of
            true -> nil;
            false -> Vrec = xa_sb_get_val(("__data_var:" ++ Hn), Stbl),
            case (is_list(Vrec) andalso Vrec =/= []) of
                true -> al_nth(0, Vrec);
                false -> nil
            end
        end
    end.

%% Top-level alternatives of a clause pattern: the leaves of nested top-level `or` patterns, else the pattern.
xa_mpat_top_alts(Stk, Acc, N) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (N > 4096)) of
        true -> lists:reverse(Acc);
        false -> case ((xa_mpat_hn(al_car(Stk)) =:= "or") andalso
            al_truthy(xa_asm_proper_list_p(al_cdr(al_car(Stk))))) of
            true -> xa_mpat_top_alts(xa_append_fast(al_cdr(al_car(Stk)), al_cdr(Stk)), Acc, (N + 1));
            false -> xa_mpat_top_alts(al_cdr(Stk), al_cons(al_car(Stk), Acc), (N + 1))
        end
    end.

%% Scans split clauses for the typed-match triggers; returns `(rich-any rich-top nil-arm datas)`.
xa_mpat_scan_scls(Scls, Stbl, Rich, Top, Nilp, Datas) ->
    case (Scls =:= nil orelse Scls =:= []) of
        true -> [Rich, Top, Nilp, Datas];
        false ->
            P = al_car(al_car(Scls)),
            xa_mpat_scan_alts(
                al_cdr(Scls),
                Stbl,
                case Rich of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> xa_mpat_rich_p(P) end,
                Top,
                Nilp,
                Datas,
                xa_mpat_top_alts([P], nil, 0)
            )
    end.

%% Folds the top-level alternatives of one clause into the scan state, then continues with the next clause.
xa_mpat_scan_alts(Scls, Stbl, Rich, Top, Nilp, Datas, Alts) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> xa_mpat_scan_scls(Scls, Stbl, Rich, Top, Nilp, Datas);
        false ->
            P = al_car(Alts),
            D = xa_mpat_top_data(P, Stbl),
            xa_mpat_scan_alts(
                Scls,
                Stbl,
                Rich,
                case Top of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case xa_mpat_rec_p(P) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                xa_mpat_ty_p(P)
                        end
                end,
                case Nilp of
                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                    _ ->
                        ((P =:= nil orelse P =:= []) orelse
                            (is_atom(P) andalso (string:lowercase(al_str(P)) =:= "nil")))
                end,
                case ((D =:= nil orelse D =:= []) orelse al_truthy(xa_air_dual_str_mem_p(D, Datas))) of
                    true -> Datas;
                    false -> al_cons(D, Datas)
                end,
                al_cdr(Alts)
            )
    end.

%% Classifies a match: "typed" (a top-level record or type arm, a `nil` arm beside variants, variants of two
%% data types, or variants plus a nested record or type pattern), "rich" (only nested ones), or nil (unchanged).
xa_mpat_match_kind(Scls, Stbl) ->
    Sc = xa_mpat_scan_scls(Scls, Stbl, nil, nil, nil, nil),
    Rich = al_nth(0, Sc),
    Datas = al_nth(3, Sc),
    case al_truthy(al_nth(1, Sc)) of
        true -> "typed";
        false -> case (al_truthy(al_nth(2, Sc)) andalso (not (Datas =:= nil orelse Datas =:= []))) of
            true -> "typed";
            false -> case ((is_list(Datas) andalso Datas =/= []) andalso al_pairp(al_cdr(Datas))) of
                true -> "typed";
                false -> case (al_truthy(Rich) andalso (not (Datas =:= nil orelse Datas =:= []))) of
                    true -> "typed";
                    false -> case al_truthy(Rich) of
                        true -> "rich";
                        false -> nil
                    end
                end
            end
        end
    end.

%% Replaces a final synthetic `__xa_msyn` clause head with `_` in raw clauses (for the unchanged expansion).
xa_mpat_desyn_clauses(Clauses, Acc) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_null(al_cdr(Clauses)) andalso
            al_pairp(al_car(Clauses)) andalso
            al_truthy(xa_mpat_syn_p(al_car(al_car(Clauses))))) of
            true -> lists:reverse(al_cons(al_cons('_', al_cdr(al_car(Clauses))), Acc));
            false -> xa_mpat_desyn_clauses(al_cdr(Clauses), al_cons(al_car(Clauses), Acc))
        end
    end.

%% Untyped chain over reversed split clauses: rich arms through the probe compiler, others as before.
xa_mpat_rich_loop(Rscls, G, AllowAdt, Stbl, Rinfo, Fcache, Sm, Gid, Acc) ->
    case (Rscls =:= nil orelse Rscls =:= []) of
        true -> al_cons(Acc, Gid);
        false ->
            Scl = al_car(Rscls),
            Pat = al_nth(0, Scl),
            Body = xa_mac_mk_progn(al_nth(3, Scl)),
            Mr = case al_truthy(xa_mpat_rich_p(Pat)) of
                true ->
                    xa_mpat_rich_arm(
                        Pat,
                        al_nth(1, Scl),
                        al_nth(2, Scl),
                        Body,
                        Acc,
                        [G, nil, AllowAdt, Stbl, Rinfo, Fcache, Sm],
                        Gid
                    );
                false -> xa_mac_match_clause_one(Pat, al_nth(1, Scl), al_nth(2, Scl), Body, G, AllowAdt, Stbl, Gid, Acc)
            end,
            _Chk = xa_mac_sbx_chk(al_car(Mr), Stbl),
            xa_mpat_rich_loop(al_cdr(Rscls), G, AllowAdt, Stbl, Rinfo, Fcache, Sm, al_cdr(Mr), al_car(Mr))
    end.

%% Summaries of the unguarded arms before each arm (priors), per arm in order (order-independent shared-tail list).
xa_mpat_priors(Scls, Sums, Acc, Out) ->
    case (Scls =:= nil orelse Scls =:= []) of
        true -> lists:reverse(Out);
        false ->
            xa_mpat_priors(
                al_cdr(Scls),
                al_cdr(Sums),
                case al_truthy(al_nth(1, al_car(Scls))) of
                    true -> Acc;
                    false -> al_cons(al_car(Sums), Acc)
                end,
                al_cons(Acc, Out)
            )
    end.

%% One arm of a typed match. Variant arms read their fields from a gensym narrowed to their data type; a final
%% binder arm binds the residual; record and type arms go through the probe compiler.
xa_mpat_typed_arm(Scl, Sum, Pri, G, AllowAdt, Stbl, Rinfo, Fcache, Sm, Gid, Next) ->
    Pat = al_nth(0, Scl),
    Hasg = al_nth(1, Scl),
    Guard = al_nth(2, Scl),
    Body = xa_mac_mk_progn(al_nth(3, Scl)),
    D = xa_mpat_sum_data(Sum),
    case al_truthy(xa_mpat_rich_p(Pat)) of
        true -> xa_mpat_rich_arm(Pat, Hasg, Guard, Body, Next, [G, Pri, AllowAdt, Stbl, Rinfo, Fcache, Sm], Gid);
        false -> case (not (D =:= nil orelse D =:= [])) of
            true -> Gp = xa_mac_gensym(Gid),
            Vn = al_car(Gp),
            Mr = xa_mac_match_clause_one(Pat, Hasg, Guard, Body, Vn, true, Stbl, al_cdr(Gp), Next),
            al_cons(['let', [[Vn, xa_mpat_mark(G, ['__xa_mty', al_sym(D), nil, variant])]], al_car(Mr)], al_cdr(Mr));
            false -> case al_truthy(xa_mac_pat_var_sym_p(Pat, AllowAdt, Stbl)) of
                true -> B = [[Pat, xa_mpat_mark(G, ['__xa_mty', any, Pri])]],
                al_cons(case al_truthy(Hasg) of
    true -> ['if', ['let', B, Guard], ['let', B, Body], Next];
    false -> ['let', B, Body]
end, Gid);
                false -> xa_mac_match_clause_one(Pat, Hasg, Guard, Body, G, AllowAdt, Stbl, Gid, Next)
            end
        end
    end.

%% Typed chain over reversed clauses with their summaries and priors (all reversed).
xa_mpat_typed_loop(Rscls, Rsums, Rpris, G, AllowAdt, Stbl, Rinfo, Fcache, Sm, Gid, Acc) ->
    case (Rscls =:= nil orelse Rscls =:= []) of
        true -> al_cons(Acc, Gid);
        false ->
            Mr = xa_mpat_typed_arm(
                al_car(Rscls),
                al_car(Rsums),
                al_car(Rpris),
                G,
                AllowAdt,
                Stbl,
                Rinfo,
                Fcache,
                Sm,
                Gid,
                Acc
            ),
            _Chk = xa_mac_sbx_chk(al_car(Mr), Stbl),
            xa_mpat_typed_loop(
                al_cdr(Rscls),
                al_cdr(Rsums),
                al_cdr(Rpris),
                G,
                AllowAdt,
                Stbl,
                Rinfo,
                Fcache,
                Sm,
                al_cdr(Mr),
                al_car(Mr)
            )
    end.

%% Records the field keys of one record pattern into `(fset cnts order)` for multi-arm hoisting.
xa_mpat_count_rec_fields(Fs, FirstP, Fset, Cnts, Order) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> [Fset, Cnts, Order];
        false ->
            K = al_car(al_car(Fs)),
            Prev = xa_sb_get_val(K, Cnts),
            Nc = case (Prev =:= nil orelse Prev =:= []) of
                true -> 1;
                false -> (Prev + 1)
            end,
            Norder = case (Prev =:= nil orelse Prev =:= []) of
                true -> al_cons(K, Order);
                false -> Order
            end,
            Nfset = case al_truthy(FirstP) of
                true -> xa_avl_put(K, true, Fset);
                false -> Fset
            end,
            xa_mpat_count_rec_fields(al_cdr(Fs), FirstP, Nfset, xa_avl_put(K, Nc, Cnts), Norder)
    end.

%% Counts top-level field-key occurrences across a consecutive run of `(record ...)` clauses (forward order).
xa_mpat_run_key_stats(Scls, FirstP, Fset, Cnts, Order) ->
    case (Scls =:= nil orelse Scls =:= []) of
        true -> [Fset, Cnts, lists:reverse(Order)];
        false ->
            Fs = al_car(xa_mpat_parse_rec(al_nth(0, al_car(Scls)))),
            St = xa_mpat_count_rec_fields(Fs, FirstP, Fset, Cnts, Order),
            xa_mpat_run_key_stats(al_cdr(Scls), nil, al_nth(0, St), al_nth(1, St), al_nth(2, St))
    end.

%% Picks up to `lim` repeated keys to hoist: any key probed in >= 2 arms and in the first arm (or >= 3 arms).
xa_mpat_select_hoist(Order, Fset, Cnts, Lim, Acc) ->
    case ((Order =:= nil orelse Order =:= []) orelse (Lim =< 0)) of
        true -> lists:reverse(Acc);
        false -> K = al_car(Order),
        C = xa_sb_get_val(K, Cnts),
        case ((C >= 2) andalso (al_truthy(xa_sb_has_p(K, Fset)) orelse (C >= 3))) of
            true -> xa_mpat_select_hoist(al_cdr(Order), Fset, Cnts, (Lim - 1), al_cons(K, Acc));
            false -> xa_mpat_select_hoist(al_cdr(Order), Fset, Cnts, Lim, Acc)
        end
    end.

%% Allocates hoisted `map-get` temporaries for `keys`; returns `(fcache binds gid)` with binds in forward order.
xa_mpat_alloc_fcache(Keys, G, Mok, Gid, Fcache, Binds) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> [Fcache, lists:reverse(Binds), Gid];
        false ->
            K = al_car(Keys),
            Gp = xa_mac_gensym(Gid),
            Ck = al_car(Gp),
            Rd = xa_mpat_many(['__xa_b_map-get', G, [quote, al_sym(K)]]),
            Rhs = case (Mok =:= nil orelse Mok =:= []) of
                true -> Rd;
                false -> ['if', Mok, Rd, nil]
            end,
            xa_mpat_alloc_fcache(
                al_cdr(Keys),
                G,
                Mok,
                al_cdr(Gp),
                xa_avl_put(K, Ck, Fcache),
                al_cons([Ck, Rhs], Binds)
            )
    end.

%% Splits forward clauses/summaries/priors into chunks: `('rec-run rscls rsums rpris fwd-scls)` for >= 2 consecutive
%% top-level `(record ...)` arms, or `('one scl sum pri)` otherwise; returns chunks in reversed order.
xa_mpat_chunk_arms(Scls, Sums, Pris, RScls, RSums, RPris, Acc) ->
    case (Scls =:= nil orelse Scls =:= []) of
        true -> xa_mpat_flush_run(RScls, RSums, RPris, Acc);
        false -> case al_truthy(xa_mpat_rec_p(al_nth(0, al_car(Scls)))) of
            true -> xa_mpat_chunk_arms(
                al_cdr(Scls),
                case (Sums =:= nil orelse Sums =:= []) of
                    true -> nil;
                    false -> al_cdr(Sums)
                end,
                case (Pris =:= nil orelse Pris =:= []) of
                    true -> nil;
                    false -> al_cdr(Pris)
                end,
                al_cons(al_car(Scls), RScls),
                case (Sums =:= nil orelse Sums =:= []) of
                    true -> nil;
                    false -> al_cons(al_car(Sums), RSums)
                end,
                case (Pris =:= nil orelse Pris =:= []) of
                    true -> nil;
                    false -> al_cons(al_car(Pris), RPris)
                end,
                Acc
            );
            false -> Acc1 = xa_mpat_flush_run(RScls, RSums, RPris, Acc),
            xa_mpat_chunk_arms(
                al_cdr(Scls),
                case (Sums =:= nil orelse Sums =:= []) of
                    true -> nil;
                    false -> al_cdr(Sums)
                end,
                case (Pris =:= nil orelse Pris =:= []) of
                    true -> nil;
                    false -> al_cdr(Pris)
                end,
                nil,
                nil,
                nil,
                al_cons([
                    one,
                    al_car(Scls),
                    case (Sums =:= nil orelse Sums =:= []) of
                        true -> nil;
                        false -> al_car(Sums)
                    end,
                    case (Pris =:= nil orelse Pris =:= []) of
                        true -> nil;
                        false -> al_car(Pris)
                    end
                ], Acc1)
            )
        end
    end.

%% Flushes an accumulated reversed record run onto `acc` (a 1-arm run stays `'one`, >= 2 becomes `'rec-run`).
xa_mpat_flush_run(RScls, RSums, RPris, Acc) ->
    case (RScls =:= nil orelse RScls =:= []) of
        true -> Acc;
        false -> case al_null(al_cdr(RScls)) of
            true -> al_cons([
    one,
    al_car(RScls),
    case (RSums =:= nil orelse RSums =:= []) of
        true -> nil;
        false -> al_car(RSums)
    end,
    case (RPris =:= nil orelse RPris =:= []) of
        true -> nil;
        false -> al_car(RPris)
    end
], Acc);
            false -> al_cons(['rec-run', RScls, RSums, RPris, lists:reverse(RScls)], Acc)
        end
    end.

%% Compiles one consecutive record-arm run with one hoisted `mapp` test and one hoisted `map-get` per repeated key.
xa_mpat_compile_rec_run(Ch, G, AllowAdt, Stbl, Rinfo, TypedP, Gid, Acc) ->
    Rscls = al_nth(1, Ch),
    Rsums = al_nth(2, Ch),
    Rpris = al_nth(3, Ch),
    St = xa_mpat_run_key_stats(al_nth(4, Ch), true, nil, nil, nil),
    Hkeys = xa_mpat_select_hoist(al_nth(2, St), al_nth(0, St), al_nth(1, St), 8, nil),
    KnownRec = (not (Rinfo =:= nil orelse Rinfo =:= [])),
    SmallAcc = case (not al_truthy(KnownRec)) of true -> xa_mpat_small_expr_p(Acc, 24); false -> nil end,
    Mgp = case (al_truthy(KnownRec) orelse al_truthy(SmallAcc)) of
        true -> al_cons(nil, Gid);
        false -> xa_mac_gensym(Gid)
    end,
    Mok = al_car(Mgp),
    Fc = xa_mpat_alloc_fcache(Hkeys, G, Mok, al_cdr(Mgp), nil, nil),
    Sm = case (Mok =:= nil orelse Mok =:= []) of
        true -> true;
        false -> Mok
    end,
    Inner = case al_truthy(TypedP) of
        true ->
            xa_mpat_typed_loop(
                Rscls,
                Rsums,
                Rpris,
                G,
                AllowAdt,
                Stbl,
                Rinfo,
                al_nth(0, Fc),
                Sm,
                al_nth(2, Fc),
                Acc
            );
        false -> xa_mpat_rich_loop(Rscls, G, AllowAdt, Stbl, Rinfo, al_nth(0, Fc), Sm, al_nth(2, Fc), Acc)
    end,
    Wrapped = case al_truthy(KnownRec) of
        true -> xa_mpat_let_star_(al_nth(1, Fc), al_car(Inner));
        false -> case al_truthy(SmallAcc) of
            true -> ['if', ['__xa_b_mapp', G], xa_mpat_let_star_(al_nth(1, Fc), al_car(Inner)), Acc];
            false -> ['let*', al_cons([Mok, ['__xa_b_mapp', G]], al_nth(1, Fc)), al_car(Inner)]
        end
    end,
    _Chk = xa_mac_sbx_chk(Wrapped, Stbl),
    al_cons(Wrapped, al_cdr(Inner)).

%% Compiles reversed arm chunks bottom-up, sharing `mapp` and repeated field probes across consecutive record arms.
xa_mpat_compile_chunks(Rchunks, G, AllowAdt, Stbl, Rinfo, TypedP, Gid, Acc) ->
    case (Rchunks =:= nil orelse Rchunks =:= []) of
        true -> al_cons(Acc, Gid);
        false ->
            Ch = al_car(Rchunks),
            Sm = case (not (Rinfo =:= nil orelse Rinfo =:= [])) of
                true -> true;
                false -> nil
            end,
            Mr = case (al_car(Ch) =:= 'rec-run') of
                true -> xa_mpat_compile_rec_run(Ch, G, AllowAdt, Stbl, Rinfo, TypedP, Gid, Acc);
                false ->
                    R1 = case al_truthy(TypedP) of
                        true ->
                            xa_mpat_typed_arm(
                                al_nth(1, Ch),
                                al_nth(2, Ch),
                                al_nth(3, Ch),
                                G,
                                AllowAdt,
                                Stbl,
                                Rinfo,
                                nil,
                                Sm,
                                Gid,
                                Acc
                            );
                        false ->
                            Scl = al_nth(1, Ch),
                            Pat = al_nth(0, Scl),
                            Body = xa_mac_mk_progn(al_nth(3, Scl)),
                            case al_truthy(xa_mpat_rich_p(Pat)) of
                                true ->
                                    xa_mpat_rich_arm(
                                        Pat,
                                        al_nth(1, Scl),
                                        al_nth(2, Scl),
                                        Body,
                                        Acc,
                                        [G, nil, AllowAdt, Stbl, Rinfo, nil, Sm],
                                        Gid
                                    );
                                false -> xa_mac_match_clause_one(Pat, al_nth(1, Scl), al_nth(2, Scl), Body, G, AllowAdt, Stbl, Gid, Acc)
                            end
                    end,
                    _Chk = xa_mac_sbx_chk(al_car(R1), Stbl),
                    R1
            end,
            xa_mpat_compile_chunks(al_cdr(Rchunks), G, AllowAdt, Stbl, Rinfo, TypedP, al_cdr(Mr), al_car(Mr))
    end.

%% Summaries of every clause.
xa_mpat_summaries(Scls, AllowAdt, Stbl, Acc) ->
    case (Scls =:= nil orelse Scls =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_mpat_summaries(
                al_cdr(Scls),
                AllowAdt,
                Stbl,
                al_cons(xa_mpat_summary(al_car(al_car(Scls)), AllowAdt, Stbl), Acc)
            )
    end.

%% `(pat summary guarded-p synthetic-p)` per arm for the `__xa_mexh` marker.
xa_mpat_mexh_arms(Scls, Sums, Synidx, I, Acc) ->
    case (Scls =:= nil orelse Scls =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_mpat_mexh_arms(
                al_cdr(Scls),
                al_cdr(Sums),
                Synidx,
                (I + 1),
                al_cons([al_car(al_car(Scls)), al_car(Sums), al_nth(1, al_car(Scls)), (I =:= Synidx)], Acc)
            )
    end.

%% Index of a final synthetic arm, or -1; and the clauses with its head replaced by `_`.
xa_mpat_syn_split(Scls) ->
    N = xa_list_len(Scls),
    case ((N > 0) andalso al_truthy(xa_mpat_syn_p(al_car(al_nth((N - 1), Scls))))) of
        true -> al_cons((N - 1), xa_mpat_desyn_clauses(Scls, nil));
        false -> al_cons(-1, Scls)
    end.

%% Expands a typed or rich match (`kind` from `xa-mpat-match-kind`) over split clauses.
xa_mpat_expand_match(Scrut, Scls0, Stbl0, Gid0, Kind) ->
    Ss = xa_mpat_syn_split(Scls0),
    Scls = al_cdr(Ss),
    _V = xa_mpat_validate_all(Scls, Stbl0),
    View = xa_mpat_view_scls(Scls, "dup", nil),
    Adt = xa_mac_adt_detect(View, Stbl0),
    AllowAdt = case (not (Adt =:= nil orelse Adt =:= [])) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_mac_has_any_adt_p(View, Stbl0)
    end,
    _Dup = xa_mac_check_clause_dups(View, AllowAdt, Stbl0),
    Gp = xa_mac_gensym(Gid0),
    G = al_car(Gp),
    Srt = xa_mac_scrut_rawt(Scrut, Stbl0),
    Rinfo = xa_mpat_srt_rec(Srt),
    Stbl = case (Srt =:= nil orelse Srt =:= []) of
        true -> Stbl0;
        false -> xa_avl_put((" ?mvty:" ++ al_str(G)), Srt, Stbl0)
    end,
    case (Kind =:= "rich") of
        true ->
            Rchunks = xa_mpat_chunk_arms(Scls, nil, nil, nil, nil, nil, nil),
            Cr = xa_mpat_compile_chunks(Rchunks, G, AllowAdt, Stbl, Rinfo, nil, al_cdr(Gp), nil),
            al_cons(['let', [[G, Scrut]], al_car(Cr)], al_cdr(Cr));
        false ->
            Sums = xa_mpat_summaries(Scls, AllowAdt, Stbl, nil),
            Pris = xa_mpat_priors(Scls, Sums, nil, nil),
            Rchunks_1 = xa_mpat_chunk_arms(Scls, Sums, Pris, nil, nil, nil, nil),
            Cr_1 = xa_mpat_compile_chunks(
                Rchunks_1,
                G,
                AllowAdt,
                Stbl,
                Rinfo,
                true,
                al_cdr(Gp),
                ['__xa_b_error', "Match failure"]
            ),
            Mscls = xa_mpat_view_scls(Scls, "mat", nil),
            Info = xa_mpat_adt_info(xa_mpat_sum_datas(Sums, nil), Mscls, Sums, Stbl, nil),
            Spec = ['__xa_mexh', G, xa_mpat_mexh_arms(Scls, Sums, al_car(Ss), 0, nil), Info],
            al_cons(['let', [[G, Scrut]], xa_mpat_mark(al_car(Cr_1), Spec)], al_cdr(Cr_1))
    end.

%% Validates the record and type patterns of every clause.
xa_mpat_validate_all(Scls, Stbl) ->
    case (Scls =:= nil orelse Scls =:= []) of
        true -> true;
        false ->
            _V = xa_mpat_validate_loop([[al_car(al_car(Scls))]], Stbl),
            xa_mpat_validate_all(al_cdr(Scls), Stbl)
    end.

%% True for the name of one of the four binding forms (the frontend scan sets its macro-expansion flag for them).
xa_mpat_bform_name_p(S) ->
    xa_str_in(S, "if-some", "when-some", "if-match", "when-match").

%% True for a symbol usable as a binder: not `nil`, `t`, `_`, a keyword, reserved internal name, or empty.
xa_mpat_var_ok_p(X) ->
    case is_atom(X) of
        true ->
            case (not (X =:= nil orelse X =:= [])) of
                true ->
                    case (not (X =:= true)) of
                        true ->
                            begin
                                S = al_str(X),
                                ((al_len(S) > 0) andalso
                                    (not (al_at(S, 0) =:= 58)) andalso
                                    al_null(xa_str_in(string:lowercase(S), "nil", "t", "_")) andalso
                                    al_null(xa_chk_bad_local_bind_p(S, nil)))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True for a binding entry `(x e)` or `((x T) e)`.
xa_mpat_bnd_ok_p(B) ->
    case (is_list(B) andalso B =/= []) of
        true ->
            case al_truthy(xa_asm_proper_list_p(B)) of
                true ->
                    case (xa_list_len(B) =:= 2) of
                        true ->
                            case xa_mpat_var_ok_p(al_car(B)) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_pairp(al_car(B)) of
                                        true ->
                                            case al_truthy(xa_asm_proper_list_p(al_car(B))) of
                                                true ->
                                                    case (xa_list_len(al_car(B)) =:= 2) of
                                                        true ->
                                                            xa_mpat_var_ok_p(al_car(al_car(B)));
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

%% True when every entry of a binding list is well formed.
xa_mpat_bnds_ok_p(Bs) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> true;
        false -> case al_null((is_list(Bs) andalso Bs =/= [])) of
            true -> nil;
            false -> case al_truthy(xa_mpat_bnd_ok_p(al_car(Bs))) of
                true -> xa_mpat_bnds_ok_p(al_cdr(Bs));
                false -> nil
            end
        end
    end.

%% Normalizes the binding spec of `if-some` / `when-some` into a binding list, or raises the shape diagnostic.
xa_mpat_some_bnds(Nm, Spec) ->
    case ((is_list(Spec) andalso Spec =/= []) andalso
        is_atom(al_car(Spec)) andalso
        al_truthy(xa_mpat_bnd_ok_p(Spec))) of
        true -> [Spec];
        false -> case ((is_list(Spec) andalso Spec =/= []) andalso
            al_pairp(al_car(Spec)) andalso
            al_truthy(xa_mpat_bnds_ok_p(Spec))) of
            true -> Spec;
            false -> error((Nm ++ ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
        end
    end.

%% Binder of entry `b` as written (`x` or `(x T)`) bound to `e` in a `let` binding.
xa_mpat_bnd_as(B, E) ->
    [al_car(B), E].

%% `let` bindings of entries `bs` to gensyms `gs`: every binder reads its gensym through an `__xa_nn` (non-nil)
%% marker, which both the generic checker and Pass B's local inferencer type as the non-`nil` part.
xa_mpat_some_binds(Bs, Gs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_mpat_some_binds(
            al_cdr(Bs),
            al_cdr(Gs),
            al_cons(xa_mpat_bnd_as(al_car(Bs), xa_mpat_mark(al_car(Gs), ['__xa_nn'])), Acc)
        )
    end.

%% The `let*` chain of gensyms: g1 = e1, gi = (if (null g{i-1}) nil (let (<b1..b{i-1}>) ei)).
xa_mpat_some_chain(Bs, Gs, Done, Dgs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Bs),
            G = al_car(Gs),
            Init = case (Done =:= nil orelse Done =:= []) of
                true -> al_nth(1, B);
                false ->
                    [
                        'if',
                        ['__xa_b_null', al_car(Dgs)],
                        nil,
                        ['let*', xa_mpat_some_binds(lists:reverse(Done), lists:reverse(Dgs), nil), al_nth(1, B)]
                    ]
            end,
            xa_mpat_some_chain(
                al_cdr(Bs),
                al_cdr(Gs),
                al_cons(B, Done),
                al_cons(G, Dgs),
                al_cons([G, Init], Acc)
            )
    end.

%% Expands `if-some` (and `when-some` via `then`): one `else`, typed binders at every placement.
xa_mpat_if_some(Nm, Spec, Then, Else, Gid) ->
    Bs = xa_mpat_some_bnds(Nm, Spec),
    Gsr = xa_mpat_gensyms(xa_list_len(Bs), Gid, nil),
    Gs = al_car(Gsr),
    Chain = xa_mpat_some_chain(Bs, Gs, nil, nil, nil),
    Last = al_nth((xa_list_len(Gs) - 1), Gs),
    al_cons([
    'let*',
    Chain,
    ['if', ['__xa_b_null', Last], Else, ['let*', xa_mpat_some_binds(Bs, Gs, nil), Then]]
], al_cdr(Gsr)).

%% Rewrites one of the four binding forms into core forms (`let*` / `if` / `match`); returns `(form . gid)`.
xa_mpat_binding_form(Hn, Args, Gid) ->
    N = xa_chk_plen(Args, 0),
    case (Hn =:= "if-some") of
        true -> case (N < 2) of
            true -> error("if-some: expected (var expr) or ((var expr) ...) with valid variable symbols");
            false -> case (N > 3) of
                true -> error("if-some: expected at most 1 else expression");
                false -> xa_mpat_if_some(
                    "if-some",
                    al_car(Args),
                    al_nth(1, Args),
                    case (N =:= 3) of
                        true -> al_nth(2, Args);
                        false -> nil
                    end,
                    Gid
                )
            end
        end;
        false -> case (Hn =:= "when-some") of
            true -> case (N < 2) of
                true -> error("when-some: expected (var expr) or ((var expr) ...) with valid variable symbols");
                false -> xa_mpat_if_some("when-some", al_car(Args), xa_mac_mk_progn(al_cdr(Args)), nil, Gid)
            end;
            false -> case (Hn =:= "if-match") of
                true -> case ((N < 3) orelse (N > 4)) of
                    true -> error("if-match: expected (if-match pattern expr then [else])");
                    false ->
                        al_cons([
    match,
    al_nth(1, Args),
    [al_car(Args), al_nth(2, Args)],
    [
        '__xa_msyn',
        case (N =:= 4) of
            true -> al_nth(3, Args);
            false -> nil
        end
    ]
], Gid)
                end;
                false -> case (N < 3) of
                    true -> error("when-match: expected (when-match pattern expr body ...)");
                    false -> al_cons([match, al_nth(1, Args), [al_car(Args), xa_mac_mk_progn(al_cdr(al_cdr(Args)))], ['__xa_msyn', nil]], Gid)
                end
            end
        end
    end.

%% True when a pattern holds a type or a record pattern (so it may carry slots).
xa_mpat_pslots_p(P) ->
    xa_mpat_rich_p(P).

%% Pushes record field items as `(item . "f")` frames, first item on top.
xa_mpat_push_items(Ritems, Rem) ->
    case (Ritems =:= nil orelse Ritems =:= []) of
        true -> Rem;
        false -> xa_mpat_push_items(al_cdr(Ritems), al_cons(al_cons(al_car(Ritems), "f"), Rem))
    end.

%% Slot of one record field item: a default `("D" e)` (also pushing its binder sub-pattern in full mode), a pun
%% `("B" sym)` in full mode, or nil after pushing the field's sub-pattern; returns `(slot . stk)`.
xa_mpat_pslot_item(It, Rem, Full) ->
    case al_null(xa_asm_proper_list_p(It)) of
        true -> al_cons(nil, Rem);
        false -> case (xa_list_len(It) =:= 4) of
            true -> al_cons(["D", al_nth(3, It)], case al_truthy(Full) of
    true -> al_cons(al_cons(al_nth(2, It), "p"), Rem);
    false -> Rem
end);
            false -> case (xa_list_len(It) =:= 3) of
                true -> [nil | al_cons(al_cons(al_nth(2, It), "p"), Rem)];
                false -> case (xa_list_len(It) =:= 2) of
                    true -> [nil | al_cons(al_cons(al_nth(1, It), "p"), Rem)];
                    false -> case (al_truthy(Full) andalso (xa_list_len(It) =:= 1) andalso al_truthy(xa_rec_kw_name(al_car(It)))) of
                        true -> al_cons(["B", al_sym(al_sub(xa_rec_kw_name(al_car(It)), 1, al_len(xa_rec_kw_name(al_car(It)))))], Rem);
                        false -> al_cons(nil, Rem)
                    end
                end
            end
        end
    end.

%% Explicit-stack pre-order collection of the type and default slots of a pattern; in `full` mode every maximal
%% record-and-type-free sub-pattern is a `("P" p)` slot (not descended) and every pun a `("B" sym)` slot.
xa_mpat_pslots_loop(Stk, Acc, Full) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            case (al_cdr(Top) =:= "f") of
                true ->
                    R = xa_mpat_pslot_item(al_car(Top), Rem, Full),
                    xa_mpat_pslots_loop(
                        al_cdr(R),
                        case al_null(al_car(R)) of
                            true -> Acc;
                            false -> al_cons(al_car(R), Acc)
                        end,
                        Full
                    );
                false ->
                    P = al_car(Top),
                    Hn = xa_mpat_hn(P),
                    case (al_truthy(Full) andalso al_null(xa_mpat_rich_p(P))) of
                        true -> xa_mpat_pslots_loop(Rem, al_cons(["P", P], Acc), Full);
                        false -> case ((Hn =:= "") orelse
                            (Hn =:= "quote") orelse
                            (Hn =:= "__xa_vec_lit") orelse
                            al_null(xa_asm_proper_list_p(P))) of
                            true -> xa_mpat_pslots_loop(Rem, Acc, Full);
                            false -> case (Hn =:= ":") of
                                true -> case (xa_list_len(P) =:= 3) of
                                    true ->
                                        xa_mpat_pslots_loop(
                                            al_cons(al_cons(al_nth(1, P), "p"), Rem),
                                            al_cons(["T", al_nth(2, P)], Acc),
                                            Full
                                        );
                                    false -> xa_mpat_pslots_loop(Rem, Acc, Full)
                                end;
                                false -> case (Hn =:= "record") of
                                    true -> xa_mpat_pslots_loop(xa_mpat_push_items(lists:reverse(al_cdr(P)), Rem), Acc, Full);
                                    false -> Acc1 = case (al_truthy(Full) andalso (not al_truthy(xa_str_in(Hn, "cons", "vec", "list", "or")))) of
                                        true -> al_cons(["H", al_car(P)], Acc);
                                        false -> Acc
                                    end,
                                    xa_mpat_pslots_loop(xa_air_opt_kd_add_ref_aliases(lists:reverse(al_cdr(P)), "p", Rem), Acc1, Full)
                                end
                            end
                        end
                    end
            end
    end.

%% Type and default slots of a pattern, pre-order.
xa_mpat_pslots(P) ->
    xa_mpat_pslots_loop([al_cons(P, "p")], nil, nil).

%% Full slots of a pattern (types, defaults, puns and maximal plain sub-patterns), pre-order.
xa_mpat_pslots_full(P) ->
    xa_mpat_pslots_loop([al_cons(P, "p")], nil, true).

%% Rebuilds a record field item, taking a new default (and its binder sub-pattern in full mode) or a pun slot in full
%% mode from `vals`, or rebuilding its sub-pattern; returns `(item . vals)`.
xa_mpat_pfill_item(It, Vals, Full) ->
    case al_null(xa_asm_proper_list_p(It)) of
        true -> al_cons(It, Vals);
        false -> case (xa_list_len(It) =:= 4) of
            true -> case al_truthy(Full) of
                true ->
                    R = xa_mpat_pfill_eval(al_nth(2, It), al_cdr(Vals), nil, Full),
                    al_cons([al_nth(0, It), al_nth(1, It), al_car(R), al_car(Vals)], al_cdr(R));
                false -> al_cons([al_nth(0, It), al_nth(1, It), al_nth(2, It), al_car(Vals)], al_cdr(Vals))
            end;
            false -> case (xa_list_len(It) =:= 3) of
                true -> R_1 = xa_mpat_pfill_eval(al_nth(2, It), Vals, nil, Full),
                al_cons([al_nth(0, It), al_nth(1, It), al_car(R_1)], al_cdr(R_1));
                false -> case (xa_list_len(It) =:= 2) of
                    true -> R_2 = xa_mpat_pfill_eval(al_nth(1, It), Vals, nil, Full),
                    al_cons([al_nth(0, It), al_car(R_2)], al_cdr(R_2));
                    false -> case (al_truthy(Full) andalso (xa_list_len(It) =:= 1) andalso al_truthy(xa_rec_kw_name(al_car(It)))) of
                        true -> al_cons(It, al_cdr(Vals));
                        false -> al_cons(It, Vals)
                    end
                end
            end
        end
    end.

%% Rebuilds record items in order; returns `(items . vals)`.
xa_mpat_pfill_items(Items, Vals, Acc, Full) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> al_cons(lists:reverse(Acc), Vals);
        false ->
            R = xa_mpat_pfill_item(al_car(Items), Vals, Full),
            xa_mpat_pfill_items(al_cdr(Items), al_cdr(R), al_cons(al_car(R), Acc), Full)
    end.

%% Explicit-stack pattern rebuild consuming new slot values in pre-order; returns `(pattern . vals)`.
xa_mpat_pfill_eval(P, Vals, Kstk, Full) ->
    Hn = xa_mpat_hn(P),
    case (al_truthy(Full) andalso al_null(xa_mpat_rich_p(P))) of
        true -> xa_mpat_pfill_cont(al_car(Vals), al_cdr(Vals), Kstk, Full);
        false -> case ((Hn =:= "") orelse
            (Hn =:= "quote") orelse
            (Hn =:= "__xa_vec_lit") orelse
            al_null(xa_asm_proper_list_p(P))) of
            true -> xa_mpat_pfill_cont(P, Vals, Kstk, Full);
            false -> case (Hn =:= ":") of
                true -> case (xa_list_len(P) =:= 3) of
                    true -> xa_mpat_pfill_eval(al_nth(1, P), al_cdr(Vals), al_cons([":", al_car(P), al_car(Vals)], Kstk), Full);
                    false -> xa_mpat_pfill_cont(P, Vals, Kstk, Full)
                end;
                false -> case (Hn =:= "record") of
                    true -> R = xa_mpat_pfill_items(al_cdr(P), Vals, nil, Full),
                    xa_mpat_pfill_cont(al_cons(al_car(P), al_car(R)), al_cdr(R), Kstk, Full);
                    false -> case al_null(al_cdr(P)) of
                        true -> xa_mpat_pfill_cont(P, Vals, Kstk, Full);
                        false -> NeedH = case al_truthy(Full) of
                            true ->
                                (not al_truthy(xa_str_in(Hn, "cons", "vec", "list", "or")));
                            false -> nil
                        end,
                        xa_mpat_pfill_eval(
                            al_nth(1, P),
                            case al_truthy(NeedH) of
                                true -> al_cdr(Vals);
                                false -> Vals
                            end,
                            al_cons([
                                "l",
                                [
                                    case al_truthy(NeedH) of
                                        true -> al_car(Vals);
                                        false -> al_car(P)
                                    end
                                ],
                                al_cdr(al_cdr(P))
                            ], Kstk),
                            Full
                        )
                    end
                end
            end
        end
    end.

%% Continuation of `xa-mpat-pfill-eval`.
xa_mpat_pfill_cont(Val, Vals, Kstk, Full) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> al_cons(Val, Vals);
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            case (al_car(Fr) =:= ":") of
                true -> xa_mpat_pfill_cont([al_nth(1, Fr), Val, al_nth(2, Fr)], Vals, Rem, Full);
                false ->
                    Ndone = al_cons(Val, al_nth(1, Fr)),
                    Todo = al_nth(2, Fr),
                    case (is_list(Todo) andalso Todo =/= []) of
                        true -> xa_mpat_pfill_eval(al_car(Todo), Vals, al_cons(["l", Ndone, al_cdr(Todo)], Rem), Full);
                        false -> xa_mpat_pfill_cont(lists:reverse(Ndone), Vals, Rem, Full)
                    end
            end
    end.

%% Rebuilds pattern `p` with new slot values `vals` (same order as `xa-mpat-pslots`).
xa_mpat_pfill(P, Vals) ->
    al_car(xa_mpat_pfill_eval(P, Vals, nil, nil)).

%% Rebuilds pattern `p` with new full-slot values (same order as `xa-mpat-pslots-full`).
xa_mpat_pfill_full(P, Vals) ->
    al_car(xa_mpat_pfill_eval(P, Vals, nil, true)).

%% Default expressions of a pattern's record fields (pre-order), for walkers that only need the expressions.
xa_mpat_dflt_exprs(P) ->
    case al_null(xa_mpat_pslots_p(P)) of
        true -> nil;
        false -> xa_mpat_dflt_exprs_loop(xa_mpat_pslots(P), nil)
    end.

%% Keeps the values of `("D" e)` slots.
xa_mpat_dflt_exprs_loop(Slots, Acc) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(al_car(Slots)) =:= "D") of
            true -> xa_mpat_dflt_exprs_loop(al_cdr(Slots), al_cons(al_nth(1, al_car(Slots)), Acc));
            false -> xa_mpat_dflt_exprs_loop(al_cdr(Slots), Acc)
        end
    end.

%% Refined-alias marking for `xa-ref-desugar`: wraps the type of every type pattern that names a refined alias in
%% `(__xa_refined T)`, since refined aliases are erased to their base type before the checker sees the pattern.
xa_mpat_ref_mark_slots(Slots, Rtab, Acc) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> lists:reverse(Acc);
        false ->
            S = al_car(Slots),
            V = al_nth(1, S),
            xa_mpat_ref_mark_slots(
                al_cdr(Slots),
                Rtab,
                al_cons(case ((al_car(S) =:= "T") andalso al_truthy(xa_mpat_names_refined_p([V], Rtab))) of
                    true -> ['__xa_refined', V, format_sexp(V)];
                    false -> V
                end, Acc)
            )
    end.

%% True when a raw type mentions a refined alias name of `rtab` (outside quotes).
xa_mpat_names_refined_p(Stk, Rtab) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (is_atom(al_car(Stk)) andalso
            (not al_null(al_car(Stk))) andalso
            (not al_null(xa_avl_get(string:lowercase(al_str(al_car(Stk))), Rtab)))) of
            true -> true;
            false -> case (al_pairp(al_car(Stk)) andalso (xa_mpat_hn(al_car(Stk)) =:= "quote")) of
                true -> xa_mpat_names_refined_p(al_cdr(Stk), Rtab);
                false -> case al_pairp(al_car(Stk)) of
                    true -> xa_mpat_names_refined_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Rtab);
                    false -> xa_mpat_names_refined_p(al_cdr(Stk), Rtab)
                end
            end
        end
    end.

%% Marks refined-alias pattern types in the clauses of every `match` in `forms` (explicit-stack tree rebuild).
xa_mpat_ref_mark_eval(E, Rtab, Kstk) ->
    case al_null((is_list(E) andalso E =/= [])) of
        true -> xa_mpat_ref_mark_cont(E, Rtab, Kstk);
        false -> case (xa_mpat_hn(E) =:= "quote") of
            true -> xa_mpat_ref_mark_cont(E, Rtab, Kstk);
            false -> case ((xa_mpat_hn(E) =:= "match") andalso
                al_pairp(al_cdr(E)) andalso
                al_truthy(xa_asm_proper_list_p(E))) of
                true -> xa_mpat_ref_mark_eval(
                    ['__xa_mrm_match' | al_cons(al_nth(1, E), xa_mpat_ref_mark_cls(al_cdr(al_cdr(E)), Rtab, nil))],
                    Rtab,
                    Kstk
                );
                false -> case (al_truthy(xa_str_in(xa_mpat_hn(E), "if-match", "when-match")) andalso
                    al_pairp(al_cdr(E)) andalso
                    al_truthy(xa_asm_proper_list_p(E))) of
                    true -> P = al_nth(1, E),
                    xa_mpat_ref_mark_eval(
                        [case (xa_mpat_hn(E) =:= "if-match") of
                            true -> '__xa_mrm_if_match';
                            false -> '__xa_mrm_when_match'
                        end | al_cons(case al_truthy(xa_mpat_pslots_p(P)) of
                            true -> xa_mpat_pfill(P, xa_mpat_ref_mark_slots(xa_mpat_pslots(P), Rtab, nil));
                            false -> P
                        end, al_cdr(al_cdr(E)))],
                        Rtab,
                        Kstk
                    );
                    false -> xa_mpat_ref_mark_eval(al_car(E), Rtab, al_cons([nil, al_cdr(E)], Kstk))
                end
            end
        end
    end.

%% Continuation of `xa-mpat-ref-mark-eval`; restores the `match` head after its clauses were marked.
xa_mpat_ref_mark_cont(Val, Rtab, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Ndone = al_cons(Val, al_nth(0, Fr)),
            Todo = al_nth(1, Fr),
            case (is_list(Todo) andalso Todo =/= []) of
                true -> xa_mpat_ref_mark_eval(al_car(Todo), Rtab, al_cons([Ndone, al_cdr(Todo)], al_cdr(Kstk)));
                false -> R = xa_rev_prepend(Ndone, Todo),
                xa_mpat_ref_mark_cont(xa_mpat_ref_unsentinel(R), Rtab, al_cdr(Kstk))
            end
    end.

%% Restores the head a marking sentinel stands for.
xa_mpat_ref_unsentinel(R) ->
    case (al_car(R) =:= '__xa_mrm_match') of
        true -> al_cons(match, al_cdr(R));
        false -> case (al_car(R) =:= '__xa_mrm_if_match') of
            true -> al_cons('if-match', al_cdr(R));
            false -> case (al_car(R) =:= '__xa_mrm_when_match') of
                true -> al_cons('when-match', al_cdr(R));
                false -> R
            end
        end
    end.

%% Marks the patterns of match clauses.
xa_mpat_ref_mark_cls(Cls, Rtab, Acc) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> xa_rev_prepend(Acc, Cls);
        false -> case (al_pairp(al_car(Cls)) andalso al_truthy(xa_mpat_pslots_p(al_car(al_car(Cls))))) of
            true -> P = al_car(al_car(Cls)),
            xa_mpat_ref_mark_cls(
                al_cdr(Cls),
                Rtab,
                al_cons(al_cons(xa_mpat_pfill(P, xa_mpat_ref_mark_slots(xa_mpat_pslots(P), Rtab, nil)), al_cdr(al_car(Cls))), Acc)
            );
            false -> xa_mpat_ref_mark_cls(al_cdr(Cls), Rtab, al_cons(al_car(Cls), Acc))
        end
    end.

%% Entry point used by `xa-ref-desugar` when the unit declares refined aliases; aliases whose bodies mention a
%% refined alias (`(type PosRec (record (:x Pos)))`) count as refined too.
xa_mpat_ref_mark(Forms, Rtab) ->
    case (Rtab =:= nil orelse Rtab =:= []) of
        true -> Forms;
        false -> xa_mpat_ref_mark_eval(Forms, xa_mpat_ref_closure(xa_mpat_alias_defs(Forms, nil, 0), Rtab, 0), nil)
    end.

%% `(name . target)` of every plain or generic `(type Name Target)` / `(type (Name a ...) Target)` alias at top level
%% or in a module body.
xa_mpat_alias_defs(Stk, Acc, N) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (N > 1000000)) of
        true -> Acc;
        false ->
            F = al_car(Stk),
            case ((is_list(F) andalso F =/= []) andalso
                (xa_mpat_hn(F) =:= "type") andalso
                al_pairp(al_cdr(F)) andalso
                al_pairp(al_cdr(al_cdr(F))) andalso
                al_truthy(begin
                    Nm = xa_def_hdr_name(al_nth(1, F)),
                    (is_atom(Nm) andalso (not (Nm =:= nil orelse Nm =:= [])))
                end)) of
                true -> xa_mpat_alias_defs(
                    al_cdr(Stk),
                    al_cons(al_cons(string:lowercase(al_str(xa_def_hdr_name(al_nth(1, F)))), al_nth(2, F)), Acc),
                    (N + 1)
                );
                false -> case ((is_list(F) andalso F =/= []) andalso
                    (xa_mpat_hn(F) =:= "module") andalso
                    al_truthy(xa_asm_proper_list_p(F))) of
                    true -> xa_mpat_alias_defs(xa_append_fast(al_cdr(F), al_cdr(Stk)), Acc, (N + 1));
                    false -> xa_mpat_alias_defs(al_cdr(Stk), Acc, (N + 1))
                end
            end
    end.

%% Fixpoint: adds every alias whose target mentions a refined name until nothing changes.
xa_mpat_ref_closure(Defs, Rtab, N) ->
    R = xa_mpat_ref_closure_step(Defs, Rtab, nil),
    case (al_null(al_cdr(R)) orelse (N > 256)) of
        true -> al_car(R);
        false -> xa_mpat_ref_closure(Defs, al_car(R), (N + 1))
    end.

%% One closure pass; returns `(rtab . changed-p)`.
xa_mpat_ref_closure_step(Defs, Rtab, Changed) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_cons(Rtab, Changed);
        false -> case (al_null(xa_avl_get(al_car(al_car(Defs)), Rtab)) andalso
            al_truthy(xa_mpat_names_refined_p([al_cdr(al_car(Defs))], Rtab))) of
            true -> xa_mpat_ref_closure_step(al_cdr(Defs), xa_avl_put(al_car(al_car(Defs)), true, Rtab), true);
            false -> xa_mpat_ref_closure_step(al_cdr(Defs), Rtab, Changed)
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

