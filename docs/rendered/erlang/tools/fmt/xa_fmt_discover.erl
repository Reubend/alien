% [Alien pure view (erlang) | 120 fns, 0 structs | 2 effectful]
-module(alien_mod).
-export([xaf_disc_str_cmp_loop/5, xaf_disc_str_cmp/2, xaf_disc_all_digits_p/3, xaf_disc_parse_nonneg_int/1, xaf_disc_valid_prefix_chars_p/3, xaf_disc_valid_prefix_p/1, xaf_disc_node_count_loop/3, xaf_disc_node_count_capped/2, xaf_disc_strip_spans_items/2, xaf_disc_strip_spans/1, xaf_disc_canon_items/2, xaf_disc_canon_str/1, xaf_disc_del_if_has/2, xaf_disc_fresh_binder_p/2, xaf_disc_alpha_params/5, xaf_disc_del_pat_vars_items/2, xaf_disc_del_pat_vars/2, xaf_disc_alpha_let_bnds/7, xaf_disc_alpha_items/5, xaf_disc_alpha_case_cls/5, xaf_disc_alpha_match_cls/5, xaf_disc_alpha_node/4, xaf_disc_alpha_norm/2, xaf_disc_push_rev_frames/4, xaf_disc_push_items/4, xaf_disc_prep_let_bnds/5, xaf_disc_push_pairs_rev/3, xaf_disc_push_case_cls/4, xaf_disc_push_match_cls/4, xaf_disc_push_cond_cls/4, xaf_disc_push_thread_steps/4, xaf_disc_skip_form_p/2, xaf_disc_walk_loop/7, xaf_disc_finalize_sites/3, xaf_disc_collect_syms_loop/2, xaf_disc_collect_top_forms/10, xaf_disc_parse_all_files/4, xaf_disc_skel_atom/2, xaf_disc_skel_let_bnds/5, xaf_disc_skel_cond_cls/4, xaf_disc_skel_items/4, xaf_disc_skel/3, xaf_disc_skel_coarse/1, xaf_disc_skel_extra/1, xaf_disc_find_eq_arg/3, xaf_disc_rep_classes/5, xaf_disc_skel_rep/1, xaf_disc_add_bucket/4, xaf_disc_head_arity_key/1, xaf_disc_finalize_site_idx/2, xaf_disc_site_subkey/2, xaf_disc_index_sites/5, xaf_disc_exact_eq_list/2, xaf_disc_exact_eq/2, xaf_disc_is_hole_p/1, xaf_disc_non_tmpl_node_p/1, xaf_disc_sanitize_items/3, xaf_disc_sanitize_let_bnds/3, xaf_disc_sanitize_init/2, xaf_disc_lgg_items/4, xaf_disc_lgg_let_bnds/4, xaf_disc_lgg_cond_cls/4, xaf_disc_lgg_case_cls/4, xaf_disc_lgg_pair/3, xaf_disc_reindex_holes_items/3, xaf_disc_reindex_holes/2, xaf_disc_lgg_fold/3, xaf_disc_lgg_bucket/1, xaf_disc_extract_let_bnds/8, xaf_disc_extract_items/5, xaf_disc_param_gensyms/2, xaf_disc_note_captures/3, xaf_disc_extract_match_cls/5, xaf_disc_extract_holes/5, xaf_disc_update_purity/5, xaf_disc_init_pure_map/3, xaf_disc_init_pairs_inner/6, xaf_disc_init_pairs_outer/5, xaf_disc_filter_pairs/4, xaf_disc_check_bucket_loop/8, xaf_disc_find_merge_parent/2, xaf_disc_assign_params_loop/6, xaf_disc_binder_params/4, xaf_disc_unquote_param/1, xaf_disc_fill_holes_items/4, xaf_disc_fill_holes/3, xaf_disc_renum_let_bnds/6, xaf_disc_renum_items/4, xaf_disc_renum_params/4, xaf_disc_renum_gs/3, xaf_disc_make_pset/2, xaf_disc_validate_cand/2, xaf_disc_tmpl_free_let_bnds/5, xaf_disc_tmpl_free_items/3, xaf_disc_tmpl_free_syms/3, xaf_disc_captures_bound_p/2, xaf_disc_child_flt/1, xaf_disc_child_match_p/2, xaf_disc_node_flt_ok/3, xaf_disc_count_matches_loop/11, xaf_disc_tmpl_subkey/2, xaf_disc_count_matches/4, xaf_disc_score_template/7, xaf_disc_eval_family/6, xaf_disc_sample_seeds/5, xaf_disc_eval_seed_pairs/6, xaf_disc_eval_seeds/5, xaf_disc_eval_buckets/7, xaf_disc_cand_better_p/2, xaf_disc_split_loop/4, xaf_disc_merge_loop/4, xaf_disc_merge_sort/2, xaf_disc_sort_cands/1, xaf_disc_take_loop/3, xaf_disc_join_params/2, xaf_disc_next_free_name/3, xaf_disc_format_cands/6, xaf_discover_sources/2, xaf_disc_read_files/2, xaf_discover_files/2]).

%% Lexicographically compare two strings byte-by-byte for deterministic candidate tie-breaking.
% -spec xaf_disc_str_cmp_loop(string(), string(), integer(), integer(), integer()) -> integer().
xaf_disc_str_cmp_loop(A, B, I, Na, Nb) ->
    case ((I >= Na) andalso (I >= Nb)) of
        true -> 0;
        false -> case (I >= Na) of
            true -> -1;
            false -> case (I >= Nb) of
                true -> 1;
                false -> Ca = al_at(A, I),
                Cb = al_at(B, I),
                case (Ca < Cb) of
                    true -> -1;
                    false -> case (Ca > Cb) of
                        true -> 1;
                        false -> xaf_disc_str_cmp_loop(A, B, al_wrap((I + 1)), Na, Nb)
                    end
                end
            end
        end
    end.

%% Compare two canonical template strings to guarantee deterministic MDL ranking order.
% -spec xaf_disc_str_cmp(string(), string()) -> integer().
xaf_disc_str_cmp(A, B) ->
    xaf_disc_str_cmp_loop(A, B, 0, al_len(A), al_len(B)).

%% Check that a CLI argument consists solely of ASCII decimal digits.
% -spec xaf_disc_all_digits_p(string(), integer(), integer()) -> boolean().
xaf_disc_all_digits_p(S, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true -> xaf_disc_all_digits_p(S, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% Parse a bounded non-negative CLI integer (<= 9 digits, rejecting BigInt overflow).
xaf_disc_parse_nonneg_int(S) ->
    N = al_len(S),
    case ((N > 0) andalso (N =< 9) andalso al_truthy(xaf_disc_all_digits_p(S, 0, N))) of
        true -> {values, true, al_int(S)};
        false -> {values, nil, 0}
    end.

%% Verify that a `--discover-prefix` string contains only printable non-delimiter, non-slash ASCII bytes.
xaf_disc_valid_prefix_chars_p(S, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            C = al_at(S, I),
            case ((C > 32) andalso (C < 127) andalso (not al_truthy(xaf_delim_p(C))) andalso (not (C =:= 47))) of
                true -> xaf_disc_valid_prefix_chars_p(S, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% Validate `--discover-prefix` so generated macro names are legal, non-reserved, non-gensym identifiers.
xaf_disc_valid_prefix_p(Pfx) ->
    N = al_len(Pfx),
    case ((N =:= 0) orelse (not al_truthy(xaf_disc_valid_prefix_chars_p(Pfx, 0, N)))) of
        true -> nil;
        false ->
            Sample = (Pfx ++ "1"),
            Low = string:lowercase(Sample),
            case (not al_truthy(xaf_atom_is_num_p(Sample))) of
                true ->
                    case al_truthy(xaf_valid_macro_binder_p(Low)) of
                        true ->
                            ((not al_truthy(xaf_t2_reserved_name_p(Low))) andalso (not al_truthy(xaf_is_gs_sym_p(Low))));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Explicit-stack node counter that stops early once a subtree exceeds the size cap.
xaf_disc_node_count_loop(Stk, Acc, Cap) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case (Acc > Cap) of
            true -> Acc;
            false -> Nd = al_car(Stk),
            Rem = al_cdr(Stk),
            K = al_at(Nd, 0),
            Acc1 = al_wrap((Acc + 1)),
            case (K =:= atom) of
                true -> xaf_disc_node_count_loop(Rem, Acc1, Cap);
                false -> case (K =:= quote) of
                    true -> xaf_disc_node_count_loop(al_cons(xaf_item_node(al_at(Nd, 2)), Rem), Acc1, Cap);
                    false -> case ((K =:= list) orelse (K =:= vec)) of
                        true -> xaf_disc_node_count_loop(xaf_push_item_nodes(al_at(Nd, 1), Rem), Acc1, Cap);
                        false -> case (K =:= dot) of
                            true -> xaf_disc_node_count_loop(
                                al_cons(xaf_item_node(al_at(Nd, 2)), xaf_push_item_nodes(al_at(Nd, 1), Rem)),
                                Acc1,
                                Cap
                            );
                            false -> xaf_disc_node_count_loop(Rem, Acc1, Cap)
                        end
                    end
                end
            end
        end
    end.

%% Measure AST node count up to a cap to filter out tiny or oversized discovery sites quickly.
xaf_disc_node_count_capped(Nd, Cap) ->
    xaf_disc_node_count_loop([Nd], 0, Cap).

%% Strip source spans and trivia from a list of CST items.
xaf_disc_strip_spans_items(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nd2 = xaf_disc_strip_spans(xaf_item_node(al_car(Items))),
            xaf_disc_strip_spans_items(al_cdr(Items), al_cons(xaf_mk_item(nil, Nd2, ""), Acc))
    end.

%% Remove original source spans and comments from a CST node to produce a clean synthetic template.
xaf_disc_strip_spans(Nd) ->
    K = al_at(Nd, 0),
    case (K =:= atom) of
        true -> al_vec([atom, al_at(Nd, 1), al_at(Nd, 2), -1, -1, -1, al_at(Nd, 6)]);
        false -> case (K =:= quote) of
            true -> al_vec([
                quote,
                al_at(Nd, 1),
                xaf_mk_item(nil, xaf_disc_strip_spans(xaf_item_node(al_at(Nd, 2))), ""),
                -1,
                -1,
                -1
            ]);
            false -> case (K =:= list) of
                true -> xaf_mk_list_node(xaf_disc_strip_spans_items(al_at(Nd, 1), nil), nil);
                false -> case (K =:= vec) of
                    true -> al_vec([vec, xaf_disc_strip_spans_items(al_at(Nd, 1), nil), nil, -1, -1, -1]);
                    false -> case (K =:= dot) of
                        true -> al_vec([
                            dot,
                            xaf_disc_strip_spans_items(al_at(Nd, 1), nil),
                            xaf_mk_item(nil, xaf_disc_strip_spans(xaf_item_node(al_at(Nd, 2))), ""),
                            nil,
                            -1,
                            -1,
                            -1
                        ]);
                        false -> Nd
                    end
                end
            end
        end
    end.

%% Render list items into a canonical single-spaced string for template deduplication.
xaf_disc_canon_items(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            S = xaf_disc_canon_str(xaf_item_node(al_car(Items))),
            Acc2 = case (Acc =:= nil orelse Acc =:= []) of
                true -> [S];
                false -> [S | al_cons(" ", Acc)]
            end,
            xaf_disc_canon_items(al_cdr(Items), Acc2)
    end.

%% Serialize a normalized AST/template into a canonical string key for dedup and tie-breaking.
xaf_disc_canon_str(Nd) ->
    K = al_at(Nd, 0),
    case (K =:= atom) of
        true -> al_at(Nd, 1);
        false -> case (K =:= quote) of
            true -> (al_at(Nd, 1) ++ xaf_disc_canon_str(xaf_item_node(al_at(Nd, 2))));
            false -> case (K =:= list) of
                true -> ("(" ++ xaf_disc_canon_items(al_at(Nd, 1), nil) ++ ")");
                false -> case (K =:= vec) of
                    true -> ("#(" ++ xaf_disc_canon_items(al_at(Nd, 1), nil) ++ ")");
                    false -> case (K =:= dot) of
                        true -> ("(" ++ xaf_disc_canon_items(al_at(Nd, 1), nil) ++ " . " ++ xaf_disc_canon_str(xaf_item_node(al_at(Nd, 2))) ++ ")");
                        false -> ""
                    end
                end
            end
        end
    end.

%% Remove a shadowed symbol from an alpha-renaming map if present.
xaf_disc_del_if_has(M, K) ->
    case ((not (K =:= nil orelse K =:= [])) andalso maps:is_key(K, M)) of
        true -> maps:remove(K, M);
        false -> M
    end.

%% Check whether a local binder node can be safely alpha-renamed to a fresh `vN#` auto-gensym.
xaf_disc_fresh_binder_p(Nd, Used) ->
    case al_truthy(xaf_is_sym_node(Nd)) of
        true ->
            case al_truthy(xaf_valid_macro_binder_p(al_at(Nd, 2))) of
                true ->
                    ((not al_truthy(xaf_is_core_sym_p(al_at(Nd, 2)))) andalso
                        (not al_truthy(xaf_is_gs_node_p(Nd))) andalso
                        (not maps:is_key(al_at(Nd, 2), Used)));
                false -> nil
            end;
        false -> nil
    end.

%% Alpha-normalize `lambda`/`bind` parameter lists (renaming binders when scoped discovery is active).
xaf_disc_alpha_params(Pitems, Rmap, Used, Gcnt, Acc) ->
    case (Pitems =:= nil orelse Pitems =:= []) of
        true -> {values, xaf_mk_list_node(lists:reverse(Acc), nil), Rmap, Used, Gcnt};
        false ->
            Pn = xaf_item_node(al_car(Pitems)),
            Nm = xaf_param_lhs_sym(Pn),
            case (maps:is_key('scoped-binders', Rmap) andalso al_truthy(xaf_disc_fresh_binder_p(Pn, Used))) of
                true ->
                    Gs = ("v" ++ al_str(Gcnt) ++ "#"),
                    xaf_disc_alpha_params(
                        al_cdr(Pitems),
                        al_put(Rmap, Nm, Gs),
                        al_put(Used, Nm, true),
                        al_wrap((Gcnt + 1)),
                        al_cons(xaf_mk_sym_item(Gs), Acc)
                    );
                false ->
                    xaf_disc_alpha_params(
                        al_cdr(Pitems),
                        xaf_disc_del_if_has(Rmap, Nm),
                        Used,
                        Gcnt,
                        al_cons(xaf_mk_item(nil, xaf_disc_strip_spans(Pn), ""), Acc)
                    )
            end
    end.

%% Drop pattern-bound symbols across a list of sub-patterns from the alpha-renaming map.
xaf_disc_del_pat_vars_items(Items, Rmap) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Rmap;
        false ->
            xaf_disc_del_pat_vars_items(
                al_cdr(Items),
                xaf_disc_del_pat_vars(xaf_item_node(al_car(Items)), Rmap)
            )
    end.

%% Remove `match` pattern binders from the alpha-renaming map so inner references stay unrenamed.
xaf_disc_del_pat_vars(PatNd, Rmap) ->
    K = al_at(PatNd, 0),
    case (K =:= atom) of
        true -> case al_truthy(xaf_is_sym_node(PatNd)) of
            true ->
                Low = al_at(PatNd, 2),
                case ((Low =:= "_") orelse (Low =:= "nil") orelse ((al_len(Low) > 0) andalso (al_at(Low, 0) =:= 58))) of
                    true -> Rmap;
                    false -> xaf_disc_del_if_has(Rmap, Low)
                end;
            false -> Rmap
        end;
        false -> case (K =:= quote) of
            true -> Rmap;
            false -> case (K =:= vec) of
                true -> xaf_disc_del_pat_vars_items(al_at(PatNd, 1), Rmap);
                false -> case (K =:= dot) of
                    true -> xaf_disc_del_pat_vars(
                        xaf_item_node(al_at(PatNd, 2)),
                        xaf_disc_del_pat_vars_items(al_at(PatNd, 1), Rmap)
                    );
                    false -> case (K =:= list) of
                        true -> Items = al_at(PatNd, 1),
                        case (Items =:= nil orelse Items =:= []) of
                            true -> Rmap;
                            false ->
                                Hn = xaf_sym_low(xaf_item_node(al_car(Items))),
                                case (Hn =:= "quote") of
                                    true -> Rmap;
                                    false -> case ((Hn =:= ":") andalso al_pairp(al_cdr(Items))) of
                                        true -> xaf_disc_del_pat_vars(xaf_item_node(al_car(al_cdr(Items))), Rmap);
                                        false -> case (Hn =:= "record") of
                                            true -> xaf_t18_del_rec_pat_vars(al_cdr(Items), Rmap);
                                            false -> xaf_disc_del_pat_vars_items(al_cdr(Items), Rmap)
                                        end
                                    end
                                end
                        end;
                        false -> Rmap
                    end
                end
            end
        end
    end.

%% Alpha-rename fresh `let`/`let*` binders to canonical `v0#`, `v1#`, ... auto-gensyms.
xaf_disc_alpha_let_bnds(Bitems, OuterRmap, CurRmap, UsedOrig, Gcnt, SeqP, Acc) ->
    case (Bitems =:= nil orelse Bitems =:= []) of
        true -> {values, lists:reverse(Acc), CurRmap, UsedOrig, Gcnt};
        false ->
            Bi = al_car(Bitems),
            Bnd = xaf_item_node(Bi),
            case ((al_at(Bnd, 0) =:= list) andalso (xaf_list_len(al_at(Bnd, 1)) =:= 2)) of
                true ->
                    Lhs = xaf_item_node(al_car(al_at(Bnd, 1))),
                    Rhs = xaf_item_node(al_car(al_cdr(al_at(Bnd, 1)))),
                    EvalRmap = case al_truthy(SeqP) of
                        true -> CurRmap;
                        false -> OuterRmap
                    end,
                    {values, Rhs2, U1, G1} = xaf_disc_alpha_node(Rhs, EvalRmap, UsedOrig, Gcnt),
                    case al_truthy(xaf_disc_fresh_binder_p(Lhs, U1)) of
                        true ->
                            Sym = al_at(Lhs, 2),
                            Gs = ("v" ++ al_str(G1) ++ "#"),
                            Lhs2 = al_vec([atom, Gs, Gs, -1, -1, -1, true]),
                            Nbnd = xaf_mk_list_node([xaf_mk_item(nil, Lhs2, ""), xaf_mk_item(nil, Rhs2, "")], nil),
                            xaf_disc_alpha_let_bnds(
                                al_cdr(Bitems),
                                OuterRmap,
                                al_put(CurRmap, Sym, Gs),
                                al_put(U1, Sym, true),
                                al_wrap((G1 + 1)),
                                SeqP,
                                al_cons(xaf_mk_item(nil, Nbnd, ""), Acc)
                            );
                        false ->
                            Nm = xaf_bnd_lhs_sym(Bnd),
                            Lhs2_1 = xaf_disc_strip_spans(Lhs),
                            Nbnd_1 = xaf_mk_list_node([xaf_mk_item(nil, Lhs2_1, ""), xaf_mk_item(nil, Rhs2, "")], nil),
                            xaf_disc_alpha_let_bnds(
                                al_cdr(Bitems),
                                OuterRmap,
                                xaf_disc_del_if_has(CurRmap, Nm),
                                U1,
                                G1,
                                SeqP,
                                al_cons(xaf_mk_item(nil, Nbnd_1, ""), Acc)
                            )
                    end;
                false ->
                    xaf_disc_alpha_let_bnds(
                        al_cdr(Bitems),
                        OuterRmap,
                        CurRmap,
                        UsedOrig,
                        Gcnt,
                        SeqP,
                        al_cons(xaf_mk_item(nil, xaf_disc_strip_spans(Bnd), ""), Acc)
                    )
            end
    end.

%% Alpha-normalize every item in a list, threading the fresh-gensym counter.
xaf_disc_alpha_items(Items, Rmap, UsedOrig, Gcnt, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, lists:reverse(Acc), UsedOrig, Gcnt};
        false ->
            {values, Nd2, U1, G1} = xaf_disc_alpha_node(xaf_item_node(al_car(Items)), Rmap, UsedOrig, Gcnt),
            xaf_disc_alpha_items(al_cdr(Items), Rmap, U1, G1, al_cons(xaf_mk_item(nil, Nd2, ""), Acc))
    end.

%% Alpha-normalize `case` clause bodies while preserving literal datum keys verbatim.
xaf_disc_alpha_case_cls(Cls, Rmap, UsedOrig, Gcnt, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> {values, lists:reverse(Acc), UsedOrig, Gcnt};
        false ->
            Cnd = xaf_item_node(al_car(Cls)),
            case ((al_at(Cnd, 0) =:= list) andalso al_pairp(al_at(Cnd, 1))) of
                true ->
                    K2 = xaf_disc_strip_spans(xaf_item_node(al_car(al_at(Cnd, 1)))),
                    {values, B2, U1, G1} = xaf_disc_alpha_items(al_cdr(al_at(Cnd, 1)), Rmap, UsedOrig, Gcnt, nil),
                    Nc = xaf_mk_list_node(al_cons(xaf_mk_item(nil, K2, ""), B2), nil),
                    xaf_disc_alpha_case_cls(al_cdr(Cls), Rmap, U1, G1, al_cons(xaf_mk_item(nil, Nc, ""), Acc));
                false ->
                    xaf_disc_alpha_case_cls(
                        al_cdr(Cls),
                        Rmap,
                        UsedOrig,
                        Gcnt,
                        al_cons(xaf_mk_item(nil, xaf_disc_strip_spans(Cnd), ""), Acc)
                    )
            end
    end.

%% Alpha-normalize `match`/`recv-match` clause guards and bodies while respecting pattern shadowing.
xaf_disc_alpha_match_cls(Cls, Rmap, UsedOrig, Gcnt, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> {values, lists:reverse(Acc), UsedOrig, Gcnt};
        false ->
            Cnd = xaf_item_node(al_car(Cls)),
            case ((al_at(Cnd, 0) =:= list) andalso
                al_pairp(al_at(Cnd, 1)) andalso
                al_pairp(al_cdr(al_at(Cnd, 1)))) of
                true ->
                    Pat = xaf_item_node(al_car(al_at(Cnd, 1))),
                    Rmap2 = xaf_disc_del_pat_vars(Pat, Rmap),
                    Rest = al_cdr(al_at(Cnd, 1)),
                    {values, Pat2, U0, Gc0} = xaf_t18_disc_alpha_pat(Pat, Rmap, UsedOrig, Gcnt),
                    case ((xaf_sym_low(xaf_item_node(al_car(Rest))) =:= ":when") andalso
                        al_pairp(al_cdr(Rest)) andalso
                        al_pairp(al_cdr(al_cdr(Rest)))) of
                        true ->
                            {values, G2, U1, Gc1} = xaf_disc_alpha_node(xaf_item_node(al_car(al_cdr(Rest))), Rmap2, U0, Gc0),
                            {values, Bd2, U2, Gc2} = xaf_disc_alpha_items(al_cdr(al_cdr(Rest)), Rmap2, U1, Gc1, nil),
                            Nc = xaf_mk_list_node(
                                [xaf_mk_item(nil, Pat2, "") | [xaf_mk_sym_item(":when") | al_cons(xaf_mk_item(nil, G2, ""), Bd2)]],
                                nil
                            ),
                            xaf_disc_alpha_match_cls(al_cdr(Cls), Rmap, U2, Gc2, al_cons(xaf_mk_item(nil, Nc, ""), Acc));
                        false ->
                            {values, Bd2_1, U1_1, Gc1_1} = xaf_disc_alpha_items(Rest, Rmap2, U0, Gc0, nil),
                            Nc_1 = xaf_mk_list_node(al_cons(xaf_mk_item(nil, Pat2, ""), Bd2_1), nil),
                            xaf_disc_alpha_match_cls(al_cdr(Cls), Rmap, U1_1, Gc1_1, al_cons(xaf_mk_item(nil, Nc_1, ""), Acc))
                    end;
                false ->
                    xaf_disc_alpha_match_cls(
                        al_cdr(Cls),
                        Rmap,
                        UsedOrig,
                        Gcnt,
                        al_cons(xaf_mk_item(nil, xaf_disc_strip_spans(Cnd), ""), Acc)
                    )
            end
    end.

%% Normalize local binders to canonical `vN#` names so structurally identical expressions cluster together.
xaf_disc_alpha_node(Nd, Rmap, UsedOrig, Gcnt) ->
    K = al_at(Nd, 0),
    case (K =:= atom) of
        true -> case (al_truthy(xaf_is_sym_node(Nd)) andalso maps:is_key(al_at(Nd, 2), Rmap)) of
            true ->
                Gs = maps:get(al_at(Nd, 2), Rmap, nil),
                {values, al_vec([atom, Gs, Gs, -1, -1, -1, true]), UsedOrig, Gcnt};
            false -> {values, al_vec([atom, al_at(Nd, 1), al_at(Nd, 2), -1, -1, -1, al_at(Nd, 6)]), UsedOrig, Gcnt}
        end;
        false -> case (K =:= quote) of
            true -> {values, xaf_disc_strip_spans(Nd), UsedOrig, Gcnt};
            false -> case (K =:= list) of
                true -> Items = al_at(Nd, 1),
                case (Items =:= nil orelse Items =:= []) of
                    true -> {values, xaf_mk_list_node(nil, nil), UsedOrig, Gcnt};
                    false ->
                        Hn = xaf_sym_low(xaf_item_node(al_car(Items))),
                        case (Hn =:= "quote") of
                            true -> {values, xaf_disc_strip_spans(Nd), UsedOrig, Gcnt};
                            false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
                                (xaf_list_len(Items) >= 3) andalso
                                (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
                                true -> {values, B2, R2, U1, G1} = xaf_disc_alpha_let_bnds(
                                    al_at(xaf_item_node(al_car(al_cdr(Items))), 1),
                                    Rmap,
                                    Rmap,
                                    UsedOrig,
                                    Gcnt,
                                    (Hn =:= "let*"),
                                    nil
                                ),
                                {values, Bd2, U2, G2} = xaf_disc_alpha_items(al_cdr(al_cdr(Items)), R2, U1, G1, nil),
                                {values, xaf_mk_list_node(
    [xaf_mk_item(nil, xaf_disc_strip_spans(xaf_item_node(al_car(Items))), "") | al_cons(xaf_mk_item(nil, xaf_mk_list_node(B2, nil), ""), Bd2)],
    nil
), U2, G2};
                                false -> case ((Hn =:= "lambda") andalso
                                    (xaf_list_len(Items) >= 3) andalso
                                    (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
                                    true -> {values, Ps2, Rmap2, U1_1, G1_1} = xaf_disc_alpha_params(al_at(xaf_item_node(al_car(al_cdr(Items))), 1), Rmap, UsedOrig, Gcnt, nil),
                                    {values, Lhdr, Lbody} = xaf_skip_lambda_header(al_cdr(al_cdr(Items))),
                                    Lhdr2 = xaf_disc_strip_spans_items(Lhdr, nil),
                                    {values, Bd2_1, U2_1, G2_1} = xaf_disc_alpha_items(Lbody, Rmap2, U1_1, G1_1, nil),
                                    {values, xaf_mk_list_node(
    [xaf_mk_item(nil, xaf_disc_strip_spans(xaf_item_node(al_car(Items))), "") | al_cons(xaf_mk_item(nil, Ps2, ""), xaf_append(Lhdr2, Bd2_1))],
    nil
), U2_1, G2_1};
                                    false -> case (((Hn =:= "mv-let") orelse (Hn =:= "bind")) andalso
                                        (xaf_list_len(Items) >= 4) andalso
                                        (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
                                        true -> {values, P2, U1_2, G1_2} = xaf_disc_alpha_node(xaf_item_node(al_nth(2, Items)), Rmap, UsedOrig, Gcnt),
                                        {values, Vs2, Rmap2_1, U2_2, G2_2} = xaf_disc_alpha_params(al_at(xaf_item_node(al_car(al_cdr(Items))), 1), Rmap, U1_2, G1_2, nil),
                                        {values, Bd2_2, U3, G3} = xaf_disc_alpha_items(al_cdr(al_cdr(al_cdr(Items))), Rmap2_1, U2_2, G2_2, nil),
                                        {values, xaf_mk_list_node(
    [xaf_mk_item(nil, xaf_disc_strip_spans(xaf_item_node(al_car(Items))), "") | [xaf_mk_item(nil, Vs2, "") | al_cons(xaf_mk_item(nil, P2, ""), Bd2_2)]],
    nil
), U3, G3};
                                        false -> case ((Hn =:= "case") andalso (xaf_list_len(Items) >= 2)) of
                                            true -> {values, K2, U1_3, G1_3} = xaf_disc_alpha_node(xaf_item_node(al_car(al_cdr(Items))), Rmap, UsedOrig, Gcnt),
                                            {values, C2, U2_3, G2_3} = xaf_disc_alpha_case_cls(al_cdr(al_cdr(Items)), Rmap, U1_3, G1_3, nil),
                                            {values, xaf_mk_list_node(
    [xaf_mk_item(nil, xaf_disc_strip_spans(xaf_item_node(al_car(Items))), "") | al_cons(xaf_mk_item(nil, K2, ""), C2)],
    nil
), U2_3, G2_3};
                                            false -> case ((Hn =:= "match") andalso (xaf_list_len(Items) >= 2)) of
                                                true -> {values, S2, U1_4, G1_4} = xaf_disc_alpha_node(xaf_item_node(al_car(al_cdr(Items))), Rmap, UsedOrig, Gcnt),
                                                {values, C2_1, U2_4, G2_4} = xaf_disc_alpha_match_cls(al_cdr(al_cdr(Items)), Rmap, U1_4, G1_4, nil),
                                                {values, xaf_mk_list_node(
    [xaf_mk_item(nil, xaf_disc_strip_spans(xaf_item_node(al_car(Items))), "") | al_cons(xaf_mk_item(nil, S2, ""), C2_1)],
    nil
), U2_4, G2_4};
                                                false -> case (Hn =:= "recv-match") of
                                                    true -> {values, C2_2, U1_5, G1_5} = xaf_disc_alpha_match_cls(al_cdr(Items), Rmap, UsedOrig, Gcnt, nil),
                                                    {values, xaf_mk_list_node(
    al_cons(xaf_mk_item(nil, xaf_disc_strip_spans(xaf_item_node(al_car(Items))), ""), C2_2),
    nil
), U1_5, G1_5};
                                                    false -> case ((Hn =:= "if-some") orelse
                                                        (Hn =:= "when-some") orelse
                                                        (Hn =:= "if-match") orelse
                                                        (Hn =:= "when-match")) of
                                                        true -> xaf_t18_disc_alpha_form(Hn, Items, Rmap, UsedOrig, Gcnt);
                                                        false -> {values, Xs2, U1_6, G1_6} = xaf_disc_alpha_items(Items, Rmap, UsedOrig, Gcnt, nil),
                                                        {values, xaf_mk_list_node(Xs2, nil), U1_6, G1_6}
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                end;
                false -> {values, xaf_disc_strip_spans(Nd), UsedOrig, Gcnt}
            end
        end
    end.

%% Entry point for alpha-normalizing a candidate site (optionally renaming lambda/bind parameters in scoped mode).
xaf_disc_alpha_norm(Nd, ScopedP) ->
    {values, Nd2, U, G} = xaf_disc_alpha_node(
        Nd,
        case al_truthy(ScopedP) of
            true -> al_put(#{}, 'scoped-binders', true);
            false -> #{}
        end,
        #{},
        0
    ),
    Nd2.

%% Push reversed items as `'enter` frames onto the discovery DFS stack in source order.
xaf_disc_push_rev_frames(Ritems, Bound, Fctx, Stk) ->
    case (Ritems =:= nil orelse Ritems =:= []) of
        true -> Stk;
        false ->
            xaf_disc_push_rev_frames(
                al_cdr(Ritems),
                Bound,
                Fctx,
                al_cons(al_vec([enter, xaf_item_node(al_car(Ritems)), Bound, Fctx]), Stk)
            )
    end.

%% Schedule a list of expression items for left-to-right preorder DFS site extraction.
xaf_disc_push_items(Items, Bound, Fctx, Stk) ->
    xaf_disc_push_rev_frames(lists:reverse(Items), Bound, Fctx, Stk).

%% Collect `(rhs . eval-bound)` pairs and the body scope for `let`/`let*`/`par-let` during site extraction.
xaf_disc_prep_let_bnds(Bitems, EvalBound, CurBound, SeqP, Acc) ->
    case (Bitems =:= nil orelse Bitems =:= []) of
        true -> {values, lists:reverse(Acc), CurBound};
        false ->
            Bnd = xaf_item_node(al_car(Bitems)),
            case ((al_at(Bnd, 0) =:= list) andalso (xaf_list_len(al_at(Bnd, 1)) =:= 2)) of
                true ->
                    LhsIt = al_car(al_at(Bnd, 1)),
                    RhsNd = xaf_item_node(al_car(al_cdr(al_at(Bnd, 1)))),
                    Nm = xaf_bnd_lhs_sym(Bnd),
                    Tag = case al_truthy(xaf_lhs_is_uniq_p(xaf_item_node(LhsIt), CurBound)) of
                        true -> uniq;
                        false -> true
                    end,
                    Eb = case al_truthy(SeqP) of
                        true -> CurBound;
                        false -> EvalBound
                    end,
                    Nb = case (Nm =:= nil orelse Nm =:= []) of
                        true -> CurBound;
                        false -> al_put(CurBound, Nm, Tag)
                    end,
                    xaf_disc_prep_let_bnds(al_cdr(Bitems), EvalBound, Nb, SeqP, al_cons(al_cons(RhsNd, Eb), Acc));
                false -> xaf_disc_prep_let_bnds(al_cdr(Bitems), EvalBound, CurBound, SeqP, Acc)
            end
    end.

%% Push reversed `(node . bound)` pairs onto the discovery DFS stack.
xaf_disc_push_pairs_rev(Rpairs, Fctx, Stk) ->
    case (Rpairs =:= nil orelse Rpairs =:= []) of
        true -> Stk;
        false ->
            P = al_car(Rpairs),
            xaf_disc_push_pairs_rev(
                al_cdr(Rpairs),
                Fctx,
                al_cons(al_vec([enter, al_car(P), al_cdr(P), Fctx]), Stk)
            )
    end.

%% Schedule `case` clause body expressions onto the discovery DFS stack.
xaf_disc_push_case_cls(Rcls, Bound, Fctx, Stk) ->
    case (Rcls =:= nil orelse Rcls =:= []) of
        true -> Stk;
        false ->
            Cnd = xaf_item_node(al_car(Rcls)),
            case ((al_at(Cnd, 0) =:= list) andalso al_pairp(al_at(Cnd, 1))) of
                true ->
                    xaf_disc_push_case_cls(
                        al_cdr(Rcls),
                        Bound,
                        Fctx,
                        xaf_disc_push_items(al_cdr(al_at(Cnd, 1)), Bound, Fctx, Stk)
                    );
                false -> xaf_disc_push_case_cls(al_cdr(Rcls), Bound, Fctx, Stk)
            end
    end.

%% Schedule `match`/`recv-match` clause guards and bodies with pattern variables bound.
xaf_disc_push_match_cls(Rcls, Bound, Fctx, Stk) ->
    case (Rcls =:= nil orelse Rcls =:= []) of
        true -> Stk;
        false ->
            Cnd = xaf_item_node(al_car(Rcls)),
            case ((al_at(Cnd, 0) =:= list) andalso
                al_pairp(al_at(Cnd, 1)) andalso
                al_pairp(al_cdr(al_at(Cnd, 1)))) of
                true ->
                    PatNd = xaf_item_node(al_car(al_at(Cnd, 1))),
                    B1 = xaf_bind_pat_specials(PatNd, Bound),
                    B2 = xaf_bind_pat_vars(PatNd, B1),
                    Dflts = lists:reverse(xaf_t18_pat_dflt_items(PatNd, nil)),
                    Rest = al_cdr(al_at(Cnd, 1)),
                    case ((xaf_sym_low(xaf_item_node(al_car(Rest))) =:= ":when") andalso
                        al_pairp(al_cdr(Rest)) andalso
                        al_pairp(al_cdr(al_cdr(Rest)))) of
                        true ->
                            _Th1 = Stk,
                            _Th2 = xaf_disc_push_items(al_cdr(al_cdr(Rest)), B2, Fctx, _Th1),
                            _Th3 = al_cons(al_vec([enter, xaf_item_node(al_car(al_cdr(Rest))), B2, Fctx]), _Th2),
                            _Th4 = xaf_disc_push_items(Dflts, Bound, Fctx, _Th3),
                            xaf_disc_push_match_cls(al_cdr(Rcls), Bound, Fctx, _Th4);
                        false ->
                            xaf_disc_push_match_cls(
                                al_cdr(Rcls),
                                Bound,
                                Fctx,
                                xaf_disc_push_items(Dflts, Bound, Fctx, xaf_disc_push_items(Rest, B2, Fctx, Stk))
                            )
                    end;
                false -> xaf_disc_push_match_cls(al_cdr(Rcls), Bound, Fctx, Stk)
            end
    end.

%% Schedule all test and body expressions of `cond` clauses onto the discovery DFS stack.
xaf_disc_push_cond_cls(Rcls, Bound, Fctx, Stk) ->
    case (Rcls =:= nil orelse Rcls =:= []) of
        true -> Stk;
        false ->
            Cnd = xaf_item_node(al_car(Rcls)),
            case (al_at(Cnd, 0) =:= list) of
                true ->
                    xaf_disc_push_cond_cls(
                        al_cdr(Rcls),
                        Bound,
                        Fctx,
                        xaf_disc_push_items(al_at(Cnd, 1), Bound, Fctx, Stk)
                    );
                false -> xaf_disc_push_cond_cls(al_cdr(Rcls), Bound, Fctx, Stk)
            end
    end.

%% ->> steps: the expander never macro-expands a symbol step head, so never record
%% the step node itself as a fold site; only its argument subtrees.
xaf_disc_push_thread_steps(Rsteps, Bound, Fctx, Stk) ->
    case (Rsteps =:= nil orelse Rsteps =:= []) of
        true -> Stk;
        false ->
            Snd = xaf_item_node(al_car(Rsteps)),
            case ((al_at(Snd, 0) =:= list) andalso
                al_pairp(al_at(Snd, 1)) andalso
                al_truthy(xaf_is_sym_node(xaf_item_node(al_car(al_at(Snd, 1)))))) of
                true -> xaf_disc_push_thread_steps(
                    al_cdr(Rsteps),
                    Bound,
                    Fctx,
                    xaf_disc_push_items(al_cdr(al_at(Snd, 1)), Bound, Fctx, Stk)
                );
                false -> case (al_at(Snd, 0) =:= list) of
                    true -> xaf_disc_push_thread_steps(
                        al_cdr(Rsteps),
                        Bound,
                        Fctx,
                        al_cons(al_vec([enter, Snd, Bound, Fctx]), Stk)
                    );
                    false -> xaf_disc_push_thread_steps(al_cdr(Rsteps), Bound, Fctx, Stk)
                end
            end
    end.

%% Skip non-expression forms, quotes, contracts, defs, trait/impl declarations, and user/Tier-1 macros during discovery site extraction.
xaf_disc_skip_form_p(Hn, Bound) ->
    case (Hn =:= "quote") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Hn =:= "quasiquote") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Hn =:= "unquote") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Hn =:= "unquote-splicing") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Hn =:= "defmacro") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (Hn =:= "__xa_vec_lit") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (Hn =:= "struct") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (Hn =:= "defstruct") of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (Hn =:= "data") of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (Hn =:= "export") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (Hn =:= "import") of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case (Hn =:= "extern-c") of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case (Hn =:= "export-c") of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case (Hn =:= "law") of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case (Hn =:= "bidi-law") of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            case (Hn =:= "verify-theorem") of
                                                                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                _ ->
                                                                                                                                    case (Hn =:= "requires") of
                                                                                                                                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                                                                                        _ ->
                                                                                                                                            case (Hn =:= "ensures") of
                                                                                                                                                AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                                                                                                                                _ ->
                                                                                                                                                    case (Hn =:= "decreases") of
                                                                                                                                                        AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                                                                                                                                        _ ->
                                                                                                                                                            case (Hn =:= "invariant") of
                                                                                                                                                                AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                                                                                                                                                _ ->
                                                                                                                                                                    case (Hn =:= "def") of
                                                                                                                                                                        AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                                                                                                                                                        _ ->
                                                                                                                                                                            case (Hn =:= "defun") of
                                                                                                                                                                                AlOr_22 when AlOr_22 =/= nil, AlOr_22 =/= false -> AlOr_22;
                                                                                                                                                                                _ ->
                                                                                                                                                                                    case (Hn =:= "def-") of
                                                                                                                                                                                        AlOr_23 when AlOr_23 =/= nil, AlOr_23 =/= false -> AlOr_23;
                                                                                                                                                                                        _ ->
                                                                                                                                                                                            case (Hn =:= "defun-local") of
                                                                                                                                                                                                AlOr_24 when AlOr_24 =/= nil, AlOr_24 =/= false -> AlOr_24;
                                                                                                                                                                                                _ ->
                                                                                                                                                                                                    case case al_truthy(xaf_trait_impl_head_p(Hn)) of
                                                                                                                                                                                                        true ->
                                                                                                                                                                                                            al_null(maps:get(Hn, Bound, nil));
                                                                                                                                                                                                        false -> nil
                                                                                                                                                                                                    end of
                                                                                                                                                                                                        AlOr_25 when AlOr_25 =/= nil, AlOr_25 =/= false -> AlOr_25;
                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                            case xaf_is_user_mac_p(Hn, Bound) of
                                                                                                                                                                                                                AlOr_26 when AlOr_26 =/= nil, AlOr_26 =/= false -> AlOr_26;
                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                    xaf_is_t1_active_head_p(Hn, Bound)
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
                    end
            end
    end.

%% Explicit-stack DFS over expressions inside a file.
%% Records raw sites #(file-idx in-id nd bound fctx fn-has-cmts file-has-int) in sites-rev and out-id in out-map[in-id].
xaf_disc_walk_loop(Stk, FileIdx, FnHasCmts, FileHasInt, Seq, SitesRev, OutMap) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> {values, Seq, SitesRev, OutMap};
        false ->
            Fr = al_car(Stk),
            Rem = al_cdr(Stk),
            Tag = al_at(Fr, 0),
            case (Tag =:= exit) of
                true ->
                    xaf_disc_walk_loop(
                        Rem,
                        FileIdx,
                        FnHasCmts,
                        FileHasInt,
                        Seq,
                        SitesRev,
                        al_put(OutMap, al_at(Fr, 1), Seq)
                    );
                false ->
                    Nd = al_at(Fr, 1),
                    Bound = al_at(Fr, 2),
                    Fctx = al_at(Fr, 3),
                    K = al_at(Nd, 0),
                    case (not (K =:= list)) of
                        true -> xaf_disc_walk_loop(Rem, FileIdx, FnHasCmts, FileHasInt, Seq, SitesRev, OutMap);
                        false ->
                            Items = al_at(Nd, 1),
                            case (Items =:= nil orelse Items =:= []) of
                                true -> xaf_disc_walk_loop(Rem, FileIdx, FnHasCmts, FileHasInt, Seq, SitesRev, OutMap);
                                false ->
                                    Hd = xaf_item_node(al_car(Items)),
                                    Hn = xaf_sym_low(Hd),
                                    case al_truthy(xaf_disc_skip_form_p(Hn, Bound)) of
                                        true -> xaf_disc_walk_loop(Rem, FileIdx, FnHasCmts, FileHasInt, Seq, SitesRev, OutMap);
                                        false ->
                                            InId = al_wrap((Seq + 1)),
                                            RecOk = ((not (Hn =:= nil orelse Hn =:= [])) andalso (not al_truthy(xaf_t2_bad_tmpl_head_p(Hd)))),
                                            Sites2 = case al_truthy(RecOk) of
                                                true -> al_cons(al_vec([FileIdx, InId, Nd, Bound, Fctx, FnHasCmts, FileHasInt]), SitesRev);
                                                false -> SitesRev
                                            end,
                                            Rem1 = al_cons(al_vec([exit, InId]), Rem),
                                            Stk2 = case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
                                                (xaf_list_len(Items) >= 3) andalso
                                                (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
                                                true -> {values, RhsPairs, Nb} = xaf_disc_prep_let_bnds(
                                                    al_at(xaf_item_node(al_car(al_cdr(Items))), 1),
                                                    Bound,
                                                    Bound,
                                                    (Hn =:= "let*"),
                                                    nil
                                                ),
                                                S1 = xaf_disc_push_items(al_cdr(al_cdr(Items)), Nb, Fctx, Rem1),
                                                xaf_disc_push_pairs_rev(lists:reverse(RhsPairs), Fctx, S1);
                                                false -> case (((Hn =:= "mv-let") orelse (Hn =:= "bind")) andalso
                                                    (xaf_list_len(Items) >= 4) andalso
                                                    (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
                                                    true -> B2 = xaf_bind_params_map(al_at(xaf_item_node(al_car(al_cdr(Items))), 1), Bound),
                                                    S1_1 = xaf_disc_push_items(al_cdr(al_cdr(al_cdr(Items))), B2, Fctx, Rem1),
                                                    al_cons(al_vec([enter, xaf_item_node(al_nth(2, Items)), Bound, Fctx]), S1_1);
                                                    false -> case ((Hn =:= "lambda") andalso
                                                        (xaf_list_len(Items) >= 3) andalso
                                                        al_truthy(xaf_param_spec_node_p(xaf_item_node(al_car(al_cdr(Items)))))) of
                                                        true -> B2_1 = xaf_bind_param_spec(xaf_item_node(al_car(al_cdr(Items))), Bound),
                                                        {values, _Lhdr, Lbody} = xaf_skip_lambda_header(al_cdr(al_cdr(Items))),
                                                        xaf_disc_push_items(Lbody, B2_1, Fctx, Rem1);
                                                        false -> case ((Hn =:= "case") andalso (xaf_list_len(Items) >= 2)) of
                                                            true -> S1_2 = xaf_disc_push_case_cls(lists:reverse(al_cdr(al_cdr(Items))), Bound, Fctx, Rem1),
                                                            al_cons(al_vec([enter, xaf_item_node(al_car(al_cdr(Items))), Bound, Fctx]), S1_2);
                                                            false -> case ((Hn =:= "match") andalso (xaf_list_len(Items) >= 2)) of
                                                                true -> S1_3 = xaf_disc_push_match_cls(lists:reverse(al_cdr(al_cdr(Items))), Bound, Fctx, Rem1),
                                                                al_cons(al_vec([enter, xaf_item_node(al_car(al_cdr(Items))), Bound, Fctx]), S1_3);
                                                                false -> case (Hn =:= "recv-match") of
                                                                    true -> xaf_disc_push_match_cls(lists:reverse(al_cdr(Items)), Bound, Fctx, Rem1);
                                                                    false -> case ((Hn =:= "if-some") orelse
                                                                        (Hn =:= "when-some") orelse
                                                                        (Hn =:= "if-match") orelse
                                                                        (Hn =:= "when-match")) of
                                                                        true -> xaf_t18_disc_push_form(Hn, Items, Bound, Fctx, Rem1);
                                                                        false -> case (Hn =:= "cond") of
                                                                            true -> xaf_disc_push_cond_cls(lists:reverse(al_cdr(Items)), Bound, Fctx, Rem1);
                                                                            false -> case ((Hn =:= "->>") andalso al_pairp(al_cdr(Items))) of
                                                                                true -> S1_4 = xaf_disc_push_thread_steps(lists:reverse(al_cdr(al_cdr(Items))), Bound, Fctx, Rem1),
                                                                                al_cons(al_vec([enter, xaf_item_node(al_car(al_cdr(Items))), Bound, Fctx]), S1_4);
                                                                                false -> xaf_disc_push_items(
                                                                                    case (Hn =:= nil orelse Hn =:= []) of
                                                                                        true -> Items;
                                                                                        false -> al_cdr(Items)
                                                                                    end,
                                                                                    Bound,
                                                                                    Fctx,
                                                                                    Rem1
                                                                                )
                                                                            end
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end,
                                            xaf_disc_walk_loop(Stk2, FileIdx, FnHasCmts, FileHasInt, InId, Sites2, OutMap)
                                    end
                            end
                    end
            end
    end.

%% Attach each site's DFS exit timestamp (`out-id`) for O(1) non-overlapping match skipping.
xaf_disc_finalize_sites(RawSites, OutMap, Acc) ->
    case (RawSites =:= nil orelse RawSites =:= []) of
        true -> Acc;
        false ->
            S = al_car(RawSites),
            InId = al_at(S, 1),
            OutId = maps:get(InId, OutMap, nil),
            xaf_disc_finalize_sites(
                al_cdr(RawSites),
                OutMap,
                al_cons(al_vec([
                    al_at(S, 0),
                    InId,
                    case (OutId =:= nil orelse OutId =:= []) of
                        true -> InId;
                        false -> OutId
                    end,
                    al_at(S, 2),
                    al_at(S, 3),
                    al_at(S, 4),
                    al_at(S, 5),
                    al_at(S, 6),
                    0
                ]), Acc)
            )
    end.

%% Collect every symbol occurring anywhere in a file so generated macro names never collide.
xaf_disc_collect_syms_loop(Stk, Used) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Used;
        false ->
            Nd = al_car(Stk),
            Rem = al_cdr(Stk),
            K = al_at(Nd, 0),
            case (K =:= atom) of
                true -> case al_truthy(xaf_is_sym_node(Nd)) of
                    true -> xaf_disc_collect_syms_loop(Rem, al_put(Used, al_at(Nd, 2), true));
                    false -> xaf_disc_collect_syms_loop(Rem, Used)
                end;
                false -> case (K =:= quote) of
                    true -> xaf_disc_collect_syms_loop(al_cons(xaf_item_node(al_at(Nd, 2)), Rem), Used);
                    false -> case ((K =:= list) orelse (K =:= vec)) of
                        true -> xaf_disc_collect_syms_loop(xaf_push_item_nodes(al_at(Nd, 1), Rem), Used);
                        false -> case (K =:= dot) of
                            true -> xaf_disc_collect_syms_loop(
                                xaf_push_item_nodes(al_at(Nd, 1), al_cons(xaf_item_node(al_at(Nd, 2)), Rem)),
                                Used
                            );
                            false -> xaf_disc_collect_syms_loop(Rem, Used)
                        end
                    end
                end
            end
    end.

%% Walk top-level definitions in a file, updating import fold contexts and extracting expression sites from function bodies.
xaf_disc_collect_top_forms(Items, Bound, Fctx, Mmods, Mexports, Aconf, FileIdx, Seq, SitesRev, OutMap) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, Seq, SitesRev, OutMap};
        false ->
            Nd = xaf_item_node(al_car(Items)),
            case ((al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1))) of
                true ->
                    Xs = al_at(Nd, 1),
                    Hn = xaf_sym_low(xaf_item_node(al_car(Xs))),
                    case (Hn =:= "import") of
                        true -> Fctx2 = xaf_apply_import_to_fctx(Nd, Fctx, Mmods, Mexports, Aconf),
                        B2 = al_put(Bound, "__xaf_fold_ctx__", Fctx2),
                        xaf_disc_collect_top_forms(
                            al_cdr(Items),
                            B2,
                            Fctx2,
                            Mmods,
                            Mexports,
                            Aconf,
                            FileIdx,
                            Seq,
                            SitesRev,
                            OutMap
                        );
                        false -> case (al_truthy(xaf_defun_head_p(Hn)) andalso
                            (xaf_list_len(Xs) >= 4) andalso
                            al_truthy(xaf_param_spec_node_p(xaf_item_node(al_nth(2, Xs))))) of
                            true -> HdrNd = xaf_item_node(al_car(al_cdr(Xs))),
                            PNd = xaf_item_node(al_nth(2, Xs)),
                            B1 = case (al_at(HdrNd, 0) =:= list) of
                                true -> al_put(Bound, "__xaf_fn_tparams__", xaf_type_hdr_tparams(HdrNd));
                                false -> Bound
                            end,
                            B2_1 = xaf_bind_param_spec(PNd, B1),
                            FnHasCmts = xaf_cst_has_cmts_p(Nd),
                            FnHasInt = xaf_has_internal_sym_loop([Nd]),
                            {values, Hdr, Rest1} = xaf_skip_defun_header(al_cdr(al_cdr(al_cdr(Xs)))),
                            {values, Ctrs, Body} = xaf_skip_defun_contracts(Rest1, nil),
                            Stk0 = xaf_disc_push_items(Body, B2_1, Fctx, nil),
                            {values, Seq2, Sites2, Om2} = xaf_disc_walk_loop(Stk0, FileIdx, FnHasCmts, FnHasInt, Seq, SitesRev, OutMap),
                            xaf_disc_collect_top_forms(
                                al_cdr(Items),
                                Bound,
                                Fctx,
                                Mmods,
                                Mexports,
                                Aconf,
                                FileIdx,
                                Seq2,
                                Sites2,
                                Om2
                            );
                            false -> xaf_disc_collect_top_forms(
                                al_cdr(Items),
                                Bound,
                                Fctx,
                                Mmods,
                                Mexports,
                                Aconf,
                                FileIdx,
                                Seq,
                                SitesRev,
                                OutMap
                            )
                        end
                    end;
                false ->
                    xaf_disc_collect_top_forms(
                        al_cdr(Items),
                        Bound,
                        Fctx,
                        Mmods,
                        Mexports,
                        Aconf,
                        FileIdx,
                        Seq,
                        SitesRev,
                        OutMap
                    )
            end
    end.

%% Parse all input files, extract expression sites with lexical contexts, and collect all used symbol names.
xaf_disc_parse_all_files(SrcPairs, FileIdx, AccSites, Used) ->
    case (SrcPairs =:= nil orelse SrcPairs =:= []) of
        true -> {values, true, lists:reverse(AccSites), Used};
        false ->
            Pair = al_car(SrcPairs),
            Path = al_car(Pair),
            Src = al_cdr(Pair),
            {values, Ok, Items, Trail} = xaf_parse_cst(Src),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, ("alien-fmt parse error in " ++ Path ++ ": " ++ Items), Used};
                false ->
                    HasUq = xaf_items_have_uq_or_imp_loop(Items, nil),
                    InitB = case al_truthy(HasUq) of
                        true -> al_put(#{}, "__xaf_uq_file__", true);
                        false -> #{}
                    end,
                    {values, B0, Mmods, Mexports} = xaf_collect_macros_with_mods(Items, InitB),
                    Fctx0 = xaf_build_fold_ctx_init(Items, nil, nil),
                    Aconf = xaf_collect_alias_conflicts(Items, Mmods, #{}),
                    B1 = al_put(al_put(al_put(al_put(B0, "__xaf_mmods__", Mmods), "__xaf_mexports__", Mexports), "__xaf_file_topdefs__", al_at(Fctx0, 2)), "__xaf_fold_ctx__", Fctx0),
                    U1 = xaf_put_str_list(
                        maps:keys(al_at(Fctx0, 2)),
                        xaf_put_str_list(maps:keys(al_at(Fctx0, 3)), xaf_put_str_list(maps:keys(Mmods), Used))
                    ),
                    U2 = xaf_disc_collect_syms_loop(xaf_push_item_nodes(Items, nil), U1),
                    {values, Seq, SitesRev, OutMap} = xaf_disc_collect_top_forms(Items, B1, Fctx0, Mmods, Mexports, Aconf, FileIdx, 0, nil, #{}),
                    Fsites = xaf_disc_finalize_sites(SitesRev, OutMap, nil),
                    Acc2 = xaf_rev_append(Fsites, AccSites),
                    xaf_disc_parse_all_files(al_cdr(SrcPairs), al_wrap((FileIdx + 1)), Acc2, U2)
            end
    end.

%% Produce the skeleton token for an atom (preserving gensyms, booleans, keywords, and optionally short literals).
xaf_disc_skel_atom(Nd, ExactLitP) ->
    Raw = al_at(Nd, 1),
    Low = al_at(Nd, 2),
    case al_truthy(xaf_is_gs_node_p(Nd)) of
        true -> Low;
        false -> case ((Low =:= "nil") orelse (Low =:= "t")) of
            true -> Low;
            false -> case ((al_len(Raw) > 0) andalso (al_at(Raw, 0) =:= 58)) of
                true -> Low;
                false -> case ((al_len(Raw) > 0) andalso (al_at(Raw, 0) =:= 34)) of
                    true -> case (al_truthy(ExactLitP) andalso (al_len(Raw) =< 18)) of
                        true -> Raw;
                        false -> "$S"
                    end;
                    false -> case al_truthy(xaf_atom_is_num_p(Raw)) of
                        true -> case al_truthy(ExactLitP) of
                            true -> Raw;
                            false -> "$N"
                        end;
                        false -> "_"
                    end
                end
            end
        end
    end.

%% Build the skeleton string for a `let`/`let*` binding header.
xaf_disc_skel_let_bnds(Bitems, D, ExactLitP, MaskRhsP, Acc) ->
    case (Bitems =:= nil orelse Bitems =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Bnd = xaf_item_node(al_car(Bitems)),
            S = case ((al_at(Bnd, 0) =:= list) andalso (xaf_list_len(al_at(Bnd, 1)) =:= 2)) of
                true ->
                    Lhs = xaf_item_node(al_car(al_at(Bnd, 1))),
                    Rhs = xaf_item_node(al_car(al_cdr(al_at(Bnd, 1)))),
                    Ls = case al_truthy(xaf_is_gs_node_p(Lhs)) of
                        true -> al_at(Lhs, 2);
                        false -> "_"
                    end,
                    Rs = case al_truthy(MaskRhsP) of
                        true -> "_";
                        false -> xaf_disc_skel(Rhs, al_wrap((D - 1)), ExactLitP)
                    end,
                    ("(" ++ Ls ++ " " ++ Rs ++ ")");
                false -> "_"
            end,
            Acc2 = case (Acc =:= nil orelse Acc =:= []) of
                true -> [S];
                false -> [S | al_cons(" ", Acc)]
            end,
            xaf_disc_skel_let_bnds(al_cdr(Bitems), D, ExactLitP, MaskRhsP, Acc2)
    end.

%% Build the skeleton string for `cond` clauses at a bounded depth.
xaf_disc_skel_cond_cls(Cls, D, ExactLitP, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Cnd = xaf_item_node(al_car(Cls)),
            S = case (al_at(Cnd, 0) =:= list) of
                true -> ("(" ++ xaf_disc_skel_items(al_at(Cnd, 1), al_wrap((D - 1)), ExactLitP, nil) ++ ")");
                false -> "_"
            end,
            Acc2 = case (Acc =:= nil orelse Acc =:= []) of
                true -> [S];
                false -> [S | al_cons(" ", Acc)]
            end,
            xaf_disc_skel_cond_cls(al_cdr(Cls), D, ExactLitP, Acc2)
    end.

%% Build the space-separated skeleton string for a sequence of CST items.
xaf_disc_skel_items(Items, D, ExactLitP, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            S = xaf_disc_skel(xaf_item_node(al_car(Items)), D, ExactLitP),
            Acc2 = case (Acc =:= nil orelse Acc =:= []) of
                true -> [S];
                false -> [S | al_cons(" ", Acc)]
            end,
            xaf_disc_skel_items(al_cdr(Items), D, ExactLitP, Acc2)
    end.

%% Compute a depth-bounded structural skeleton key to bucket potentially anti-unifiable sites.
xaf_disc_skel(Nd, D, ExactLitP) ->
    K = al_at(Nd, 0),
    case (D =< 0) of
        true -> case (K =:= atom) of
            true -> Low = al_at(Nd, 2),
            case (al_truthy(xaf_is_gs_node_p(Nd)) orelse (Low =:= "nil") orelse (Low =:= "t")) of
                true -> Low;
                false -> "_"
            end;
            false -> case ((K =:= quote) andalso (al_at(Nd, 1) =:= "'")) of
                true -> "'_";
                false -> "_"
            end
        end;
        false -> case (K =:= atom) of
            true -> xaf_disc_skel_atom(Nd, ExactLitP);
            false -> case (K =:= quote) of
                true -> case (al_at(Nd, 1) =:= "'") of
                    true ->
                        In = xaf_item_node(al_at(Nd, 2)),
                        case ((al_at(In, 0) =:= atom) andalso (al_truthy(ExactLitP) orelse (D >= 2))) of
                            true -> ("'" ++ al_at(In, 1));
                            false -> "'_"
                        end;
                    false -> "_"
                end;
                false -> case (K =:= list) of
                    true -> Items = al_at(Nd, 1),
                    case (Items =:= nil orelse Items =:= []) of
                        true -> "()";
                        false ->
                            Hd = xaf_item_node(al_car(Items)),
                            Hn = xaf_sym_low(Hd),
                            case (Hn =:= "quote") of
                                true -> case ((xaf_list_len(Items) =:= 2) andalso (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= atom)) of
                                    true -> ("'" ++ al_at(xaf_item_node(al_car(al_cdr(Items))), 1));
                                    false -> "'_"
                                end;
                                false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
                                    (xaf_list_len(Items) >= 3) andalso
                                    (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
                                    true -> Bs = xaf_disc_skel_let_bnds(al_at(xaf_item_node(al_car(al_cdr(Items))), 1), D, ExactLitP, nil, nil),
                                    Bds = xaf_disc_skel_items(al_cdr(al_cdr(Items)), al_wrap((D - 1)), ExactLitP, nil),
                                    ("(" ++ Hn ++ " (" ++ Bs ++ ") " ++ Bds ++ ")");
                                    false -> case ((Hn =:= "cond") andalso al_pairp(al_cdr(Items))) of
                                        true -> ("(cond " ++ xaf_disc_skel_cond_cls(al_cdr(Items), D, ExactLitP, nil) ++ ")");
                                        false -> Hs = case (Hn =:= nil orelse Hn =:= []) of
                                            true -> xaf_disc_skel(Hd, al_wrap((D - 1)), ExactLitP);
                                            false -> al_at(Hd, 1)
                                        end,
                                        As = case al_null(al_cdr(Items)) of
                                            true -> "";
                                            false -> (" " ++ xaf_disc_skel_items(al_cdr(Items), al_wrap((D - 1)), ExactLitP, nil))
                                        end,
                                        ("(" ++ Hs ++ As ++ ")")
                                    end
                                end
                            end
                    end;
                    false -> "_"
                end
            end
        end
    end.

%% Coarse skeleton focusing on let-body or first-child/if-guard shape.
xaf_disc_skel_coarse(Nd) ->
    Items = al_at(Nd, 1),
    Hd = xaf_item_node(al_car(Items)),
    Hn = xaf_sym_low(Hd),
    N = xaf_list_len(Items),
    case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
        (N >= 3) andalso
        (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
        true -> Bs = xaf_disc_skel_let_bnds(al_at(xaf_item_node(al_car(al_cdr(Items))), 1), 1, nil, true, nil),
        Bds = xaf_disc_skel_items(al_cdr(al_cdr(Items)), 2, nil, nil),
        ("1:(" ++ Hn ++ " (" ++ Bs ++ ") " ++ Bds ++ ")");
        false -> case ((Hn =:= "if") andalso (N =:= 4)) of
            true -> Ts = xaf_disc_skel(xaf_item_node(al_car(al_cdr(Items))), 1, nil),
            S1 = xaf_disc_skel(xaf_item_node(al_nth(2, Items)), 0, nil),
            S2 = xaf_disc_skel(xaf_item_node(al_nth(3, Items)), 0, nil),
            ("1:(if " ++ Ts ++ " " ++ S1 ++ " " ++ S2 ++ ")");
            false -> case (N >= 2) of
                true -> A0 = xaf_disc_skel(xaf_item_node(al_car(al_cdr(Items))), 1, nil),
                ("1:(" ++ al_at(Hd, 1) ++ "/" ++ al_str(N) ++ " " ++ A0 ++ ")");
                false -> nil
            end
        end
    end.

%% Compute an extra shallow skeleton key capturing `let`/`let*` shape and `if`-with-nil/t idioms.
xaf_disc_skel_extra(Nd) ->
    Items = al_at(Nd, 1),
    Hd = xaf_item_node(al_car(Items)),
    Hn = xaf_sym_low(Hd),
    N = xaf_list_len(Items),
    case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
        (N >= 3) andalso
        (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
        true -> Bs = xaf_disc_skel_let_bnds(al_at(xaf_item_node(al_car(al_cdr(Items))), 1), 1, nil, true, nil),
        Bds = xaf_disc_skel_items(al_cdr(al_cdr(Items)), 1, nil, nil),
        ("4:(" ++ Hn ++ " (" ++ Bs ++ ") " ++ Bds ++ ")");
        false -> case ((Hn =:= "if") andalso (N =:= 4)) of
            true -> S1 = xaf_disc_skel(xaf_item_node(al_nth(2, Items)), 0, nil),
            S2 = xaf_disc_skel(xaf_item_node(al_nth(3, Items)), 0, nil),
            case ((S1 =:= "nil") orelse (S2 =:= "nil") orelse (S1 =:= "t") orelse (S2 =:= "t")) of
                true -> ("4:(if _ " ++ S1 ++ " " ++ S2 ++ ")");
                false -> nil
            end;
            false -> nil
        end
    end.

%% Repeated-arg equality-class key for lists with 2..6 args (catches (* e e) etc.).
%% Find the earliest index of a structurally equal argument to assign repetition equivalence classes.
xaf_disc_find_eq_arg(Nd, Seen, Idx) ->
    case (Seen =:= nil orelse Seen =:= []) of
        true -> -1;
        false -> case al_truthy(xaf_node_struct_eq(Nd, al_car(Seen))) of
            true -> Idx;
            false -> xaf_disc_find_eq_arg(Nd, al_cdr(Seen), al_wrap((Idx + 1)))
        end
    end.

%% Encode repeated-argument positions (e.g., `0,0`) for calls with 2-6 arguments, or nil if none repeat.
xaf_disc_rep_classes(Args, Seen, NextC, HasDup, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true ->
            case al_truthy(HasDup) of
                true -> bytes_concat(lists:reverse(Acc));
                false -> nil
            end;
        false ->
            Nd = xaf_item_node(al_car(Args)),
            Found = xaf_disc_find_eq_arg(Nd, Seen, 0),
            Sep = case (Acc =:= nil orelse Acc =:= []) of
                true -> "";
                false -> ","
            end,
            case (Found >= 0) of
                true -> xaf_disc_rep_classes(al_cdr(Args), Seen, NextC, true, al_cons((Sep ++ al_str(Found)), Acc));
                false ->
                    xaf_disc_rep_classes(
                        al_cdr(Args),
                        xaf_append(Seen, [Nd]),
                        al_wrap((NextC + 1)),
                        HasDup,
                        al_cons((Sep ++ al_str(NextC)), Acc)
                    )
            end
    end.

%% Build a repeated-argument bucket key (catching patterns like `(* e e)` across distinct subtrees).
xaf_disc_skel_rep(Nd) ->
    Items = al_at(Nd, 1),
    N = xaf_list_len(Items),
    case ((N >= 3) andalso (N =< 7)) of
        true ->
            Cls = xaf_disc_rep_classes(al_cdr(Items), nil, 0, nil, nil),
            case (Cls =:= nil orelse Cls =:= []) of
                true -> nil;
                false -> ("R:" ++ al_at(xaf_item_node(al_car(Items)), 1) ++ "/" ++ al_str(N) ++ ":" ++ Cls)
            end;
        false -> nil
    end.

%% Insert an expression instance into a skeleton bucket while preserving first-seen key order.
xaf_disc_add_bucket(Bmap, Bkeys, Key, Inst) ->
    case (Key =:= nil orelse Key =:= []) of
        true -> {values, Bmap, Bkeys};
        false -> case maps:is_key(Key, Bmap) of
            true -> {values, al_put(Bmap, Key, al_cons(Inst, maps:get(Key, Bmap, nil))), Bkeys};
            false -> {values, al_put(Bmap, Key, [Inst]), al_cons(Key, Bkeys)}
        end
    end.

%% Build a `head#arity` index key to narrow whole-program match counting to compatible sites.
xaf_disc_head_arity_key(Nd) ->
    Items = al_at(Nd, 1),
    Hn = xaf_sym_low(xaf_item_node(al_car(Items))),
    (Hn ++ "#" ++ al_str(xaf_list_len(Items))).

%% Reverse each accumulated candidate-site list into source order and prepend its count for O(1) bucket pruning during discovery.
xaf_disc_finalize_site_idx(Ks, SiteIdx) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> SiteIdx;
        false ->
            K = al_car(Ks),
            Rs = maps:get(K, SiteIdx, nil),
            Fs = lists:reverse(Rs),
            xaf_disc_finalize_site_idx(al_cdr(Ks), al_put(SiteIdx, K, al_cons(xaf_list_len(Fs), Fs)))
    end.

%% Secondary exact index key for sites whose child-1 is a non-empty list with symbol head or an atom.
xaf_disc_site_subkey(Hak, Nd) ->
    Its = al_at(Nd, 1),
    case (not al_pairp(al_cdr(Its))) of
        true -> nil;
        false ->
            C1 = xaf_item_node(al_car(al_cdr(Its))),
            K = al_at(C1, 0),
            case (K =:= atom) of
                true -> (Hak ++ ":A:" ++ al_at(C1, 2));
                false -> case ((K =:= list) andalso al_pairp(al_at(C1, 1))) of
                    true -> Hd = xaf_item_node(al_car(al_at(C1, 1))),
                    case al_truthy(xaf_is_sym_node(Hd)) of
                        true -> (Hak ++ ":L:" ++ al_str(xaf_list_len(al_at(C1, 1))) ++ ":" ++ al_at(Hd, 2));
                        false -> nil
                    end;
                    false -> nil
                end
            end
    end.

%% Index extracted sites by `head#arity` and assign medium-sized sites to multi-depth skeleton buckets.
xaf_disc_index_sites(Sites, ScopedP, SiteIdx, Bmap, Bkeys) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> {values, xaf_disc_finalize_site_idx(maps:keys(SiteIdx), SiteIdx), Bmap, lists:reverse(Bkeys)};
        false ->
            S = al_car(Sites),
            Nd = al_at(S, 3),
            Bound = al_at(S, 4),
            Fctx = al_at(S, 5),
            Sz = xaf_disc_node_count_capped(Nd, 81),
            S2 = case (Sz =< 80) of
                true -> al_vec([al_at(S, 0), al_at(S, 1), al_at(S, 2), Nd, Bound, Fctx, al_at(S, 6), al_at(S, 7), Sz]);
                false -> S
            end,
            Hak = xaf_disc_head_arity_key(Nd),
            SiteIdx1 = al_put(SiteIdx, Hak, al_cons(S2, al_map_get_or(SiteIdx, Hak, nil))),
            Subk = xaf_disc_site_subkey(Hak, Nd),
            SiteIdx2 = case (Subk =:= nil orelse Subk =:= []) of
                true -> SiteIdx1;
                false -> al_put(SiteIdx1, Subk, al_cons(S2, al_map_get_or(SiteIdx1, Subk, nil)))
            end,
            case ((Sz < 5) orelse (Sz > 80)) of
                true -> xaf_disc_index_sites(al_cdr(Sites), ScopedP, SiteIdx2, Bmap, Bkeys);
                false ->
                    Anorm = xaf_disc_alpha_norm(Nd, ScopedP),
                    Inst = al_vec([Anorm, Bound, Fctx]),
                    K1 = xaf_disc_skel_coarse(Anorm),
                    K2 = ("2:" ++ xaf_disc_skel(Anorm, 2, nil)),
                    K3 = ("3:" ++ xaf_disc_skel(Anorm, 3, true)),
                    K4 = xaf_disc_skel_extra(Anorm),
                    Kr = xaf_disc_skel_rep(Anorm),
                    {values, Bm1, Bk1} = xaf_disc_add_bucket(Bmap, Bkeys, K1, Inst),
                    {values, Bm2, Bk2} = xaf_disc_add_bucket(Bm1, Bk1, K2, Inst),
                    {values, Bm3, Bk3} = xaf_disc_add_bucket(Bm2, Bk2, K3, Inst),
                    {values, Bm4, Bk4} = xaf_disc_add_bucket(Bm3, Bk3, K4, Inst),
                    {values, Bm5, Bk5} = xaf_disc_add_bucket(Bm4, Bk4, Kr, Inst),
                    xaf_disc_index_sites(al_cdr(Sites), ScopedP, SiteIdx2, Bm5, Bk5)
            end
    end.

%% Compare two item lists for exact raw-text and structure equality during LGG computation.
xaf_disc_exact_eq_list(Xs, Ys) ->
    case ((Xs =:= nil orelse Xs =:= []) andalso (Ys =:= nil orelse Ys =:= [])) of
        true -> true;
        false -> case ((Xs =:= nil orelse Xs =:= []) orelse (Ys =:= nil orelse Ys =:= [])) of
            true -> nil;
            false -> case al_truthy(xaf_disc_exact_eq(xaf_item_node(al_car(Xs)), xaf_item_node(al_car(Ys)))) of
                true -> xaf_disc_exact_eq_list(al_cdr(Xs), al_cdr(Ys));
                false -> nil
            end
        end
    end.

%% Compare two CST nodes for exact raw-text and tag equality (stricter than case-insensitive structural equality).
xaf_disc_exact_eq(A, B) ->
    Ka = al_at(A, 0),
    Kb = al_at(B, 0),
    case (not (Ka =:= Kb)) of
        true -> nil;
        false -> case (Ka =:= atom) of
            true -> ((xaf_is_sym_node(A) =:= xaf_is_sym_node(B)) andalso (al_at(A, 1) =:= al_at(B, 1)));
            false -> case (Ka =:= quote) of
                true -> case (al_at(A, 1) =:= al_at(B, 1)) of
                    true ->
                        xaf_disc_exact_eq(xaf_item_node(al_at(A, 2)), xaf_item_node(al_at(B, 2)));
                    false -> nil
                end;
                false -> case ((Ka =:= list) orelse (Ka =:= vec)) of
                    true -> xaf_disc_exact_eq_list(al_at(A, 1), al_at(B, 1));
                    false -> case (Ka =:= dot) of
                        true -> case al_truthy(xaf_disc_exact_eq_list(al_at(A, 1), al_at(B, 1))) of
                            true ->
                                xaf_disc_exact_eq(xaf_item_node(al_at(A, 2)), xaf_item_node(al_at(B, 2)));
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Check whether a generalized LGG node is a placeholder `hole`.
xaf_disc_is_hole_p(Nd) ->
    (al_at(Nd, 0) =:= hole).

%% Identify AST nodes (vectors, dotted pairs, quotes/unquotes) that cannot appear literally inside a template.
xaf_disc_non_tmpl_node_p(Nd) ->
    K = al_at(Nd, 0),
    case (K =:= vec) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (K =:= dot) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xaf_is_any_qq_p(Nd) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xaf_is_unq_splice_p(Nd) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    ((not al_null(xaf_unq_inner(Nd))) orelse
                                        ((K =:= quote) andalso
                                            (not ((al_at(Nd, 1) =:= "'") andalso al_truthy(xaf_t2_quote_literal_ok_p(Nd))))))
                            end
                    end
            end
    end.

%% Sanitize a list of CST items by replacing non-template nodes with holes.
xaf_disc_sanitize_items(Items, Hcnt, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, lists:reverse(Acc), Hcnt};
        false ->
            {values, Nd2, Hc2} = xaf_disc_sanitize_init(xaf_item_node(al_car(Items)), Hcnt),
            xaf_disc_sanitize_items(al_cdr(Items), Hc2, al_cons(xaf_mk_item(nil, Nd2, ""), Acc))
    end.

%% Sanitize `let`/`let*` bindings before starting LGG folding, failing on non-template LHS nodes.
xaf_disc_sanitize_let_bnds(Bitems, Hcnt, Acc) ->
    case (Bitems =:= nil orelse Bitems =:= []) of
        true -> {values, true, lists:reverse(Acc), Hcnt};
        false ->
            Bnd = xaf_item_node(al_car(Bitems)),
            case ((al_at(Bnd, 0) =:= list) andalso (xaf_list_len(al_at(Bnd, 1)) =:= 2)) of
                true ->
                    Lhs = xaf_item_node(al_car(al_at(Bnd, 1))),
                    Rhs = xaf_item_node(al_car(al_cdr(al_at(Bnd, 1)))),
                    case al_truthy(xaf_disc_non_tmpl_node_p(Lhs)) of
                        true -> {values, nil, nil, Hcnt};
                        false ->
                            {values, Rhs2, Hc2} = xaf_disc_sanitize_init(Rhs, Hcnt),
                            Nb = xaf_mk_list_node([xaf_mk_item(nil, xaf_disc_strip_spans(Lhs), ""), xaf_mk_item(nil, Rhs2, "")], nil),
                            xaf_disc_sanitize_let_bnds(al_cdr(Bitems), Hc2, al_cons(xaf_mk_item(nil, Nb, ""), Acc))
                    end;
                false -> {values, nil, nil, Hcnt}
            end
    end.

%% Convert a bucket's first instance into an initial LGG template with non-template subtrees replaced by holes.
xaf_disc_sanitize_init(Nd, Hcnt) ->
    case al_truthy(xaf_disc_non_tmpl_node_p(Nd)) of
        true -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))};
        false -> case (al_at(Nd, 0) =:= atom) of
            true -> {values, al_vec([atom, al_at(Nd, 1), al_at(Nd, 2), -1, -1, -1, al_at(Nd, 6)]), Hcnt};
            false -> case (al_at(Nd, 0) =:= quote) of
                true -> {values, xaf_disc_strip_spans(Nd), Hcnt};
                false -> case (al_at(Nd, 0) =:= list) of
                    true -> Items = al_at(Nd, 1),
                    case (Items =:= nil orelse Items =:= []) of
                        true -> {values, xaf_mk_list_node(nil, nil), Hcnt};
                        false ->
                            Hn = xaf_sym_low(xaf_item_node(al_car(Items))),
                            case (Hn =:= "quote") of
                                true -> case ((xaf_list_len(Items) =:= 2) andalso
                                    al_truthy(xaf_t2_quote_literal_ok_p(xaf_item_node(al_car(al_cdr(Items)))))) of
                                    true -> {values, xaf_disc_strip_spans(Nd), Hcnt};
                                    false -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))}
                                end;
                                false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
                                    (xaf_list_len(Items) >= 3) andalso
                                    (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
                                    true -> {values, Okb, B2, Hc1} = xaf_disc_sanitize_let_bnds(al_at(xaf_item_node(al_car(al_cdr(Items))), 1), Hcnt, nil),
                                    case (Okb =:= nil orelse Okb =:= []) of
                                        true -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))};
                                        false ->
                                            {values, Bd2, Hc2} = xaf_disc_sanitize_items(al_cdr(al_cdr(Items)), Hc1, nil),
                                            {values, xaf_mk_list_node(
    [xaf_mk_item(nil, xaf_disc_strip_spans(xaf_item_node(al_car(Items))), "") | al_cons(xaf_mk_item(nil, xaf_mk_list_node(B2, nil), ""), Bd2)],
    nil
), Hc2}
                                    end;
                                    false -> {values, Xs2, Hc1_1} = xaf_disc_sanitize_items(Items, Hcnt, nil),
                                    {values, xaf_mk_list_node(Xs2, nil), Hc1_1}
                                end
                            end
                    end;
                    false -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))}
                end
            end
        end
    end.

%% Compute pairwise LGG across two equal-length item lists, aborting if holes exceed 16.
xaf_disc_lgg_items(Aitems, Bitems, Hcnt, Acc) ->
    case (Hcnt > 16) of
        true -> {values, nil, nil, Hcnt};
        false -> case ((Aitems =:= nil orelse Aitems =:= []) andalso (Bitems =:= nil orelse Bitems =:= [])) of
            true -> {values, true, lists:reverse(Acc), Hcnt};
            false -> case ((Aitems =:= nil orelse Aitems =:= []) orelse (Bitems =:= nil orelse Bitems =:= [])) of
                true -> {values, nil, nil, Hcnt};
                false -> {values, N2, Hc2} = xaf_disc_lgg_pair(xaf_item_node(al_car(Aitems)), xaf_item_node(al_car(Bitems)), Hcnt),
                case (Hc2 > 16) of
                    true -> {values, nil, nil, Hc2};
                    false -> xaf_disc_lgg_items(al_cdr(Aitems), al_cdr(Bitems), Hc2, al_cons(xaf_mk_item(nil, N2, ""), Acc))
                end
            end
        end
    end.

%% Compute pairwise LGG across `let`/`let*` bindings, requiring identical binder symbols on the LHS.
xaf_disc_lgg_let_bnds(Aitems, Bitems, Hcnt, Acc) ->
    case (Hcnt > 16) of
        true -> {values, nil, nil, Hcnt};
        false -> case ((Aitems =:= nil orelse Aitems =:= []) andalso (Bitems =:= nil orelse Bitems =:= [])) of
            true -> {values, true, lists:reverse(Acc), Hcnt};
            false -> case ((Aitems =:= nil orelse Aitems =:= []) orelse (Bitems =:= nil orelse Bitems =:= [])) of
                true -> {values, nil, nil, Hcnt};
                false -> Ab = xaf_item_node(al_car(Aitems)),
                Bb = xaf_item_node(al_car(Bitems)),
                case ((not (al_at(Ab, 0) =:= list)) orelse
                    (not (al_at(Bb, 0) =:= list)) orelse
                    (not (xaf_list_len(al_at(Ab, 1)) =:= 2)) orelse
                    (not (xaf_list_len(al_at(Bb, 1)) =:= 2))) of
                    true -> {values, nil, nil, Hcnt};
                    false ->
                        Alhs = xaf_item_node(al_car(al_at(Ab, 1))),
                        Arhs = xaf_item_node(al_car(al_cdr(al_at(Ab, 1)))),
                        Blhs = xaf_item_node(al_car(al_at(Bb, 1))),
                        Brhs = xaf_item_node(al_car(al_cdr(al_at(Bb, 1)))),
                        case (not ((al_at(Alhs, 0) =:= atom) andalso
                            (al_at(Blhs, 0) =:= atom) andalso
                            (xaf_is_sym_node(Alhs) =:= xaf_is_sym_node(Blhs)) andalso
                            (al_at(Alhs, 1) =:= al_at(Blhs, 1)))) of
                            true -> {values, nil, nil, Hcnt};
                            false ->
                                {values, Rhs2, Hc2} = xaf_disc_lgg_pair(Arhs, Brhs, Hcnt),
                                case (Hc2 > 16) of
                                    true -> {values, nil, nil, Hc2};
                                    false ->
                                        Nb = xaf_mk_list_node(
                                            [
                                                xaf_mk_item(nil, al_vec([atom, al_at(Alhs, 1), al_at(Alhs, 2), -1, -1, -1, al_at(Alhs, 6)]), ""),
                                                xaf_mk_item(nil, Rhs2, "")
                                            ],
                                            nil
                                        ),
                                        xaf_disc_lgg_let_bnds(al_cdr(Aitems), al_cdr(Bitems), Hc2, al_cons(xaf_mk_item(nil, Nb, ""), Acc))
                                end
                        end
                end
            end
        end
    end.

%% Compute pairwise LGG across `cond` clauses of matching length.
xaf_disc_lgg_cond_cls(Acls, Bcls, Hcnt, Acc) ->
    case (Hcnt > 16) of
        true -> {values, nil, nil, Hcnt};
        false -> case ((Acls =:= nil orelse Acls =:= []) andalso (Bcls =:= nil orelse Bcls =:= [])) of
            true -> {values, true, lists:reverse(Acc), Hcnt};
            false -> case ((Acls =:= nil orelse Acls =:= []) orelse (Bcls =:= nil orelse Bcls =:= [])) of
                true -> {values, nil, nil, Hcnt};
                false -> Ac = xaf_item_node(al_car(Acls)),
                Bc = xaf_item_node(al_car(Bcls)),
                case ((not (al_at(Ac, 0) =:= list)) orelse
                    (not (al_at(Bc, 0) =:= list)) orelse
                    (not (xaf_list_len(al_at(Ac, 1)) =:= xaf_list_len(al_at(Bc, 1))))) of
                    true -> {values, nil, nil, Hcnt};
                    false ->
                        {values, Okc, Xs2, Hc2} = xaf_disc_lgg_items(al_at(Ac, 1), al_at(Bc, 1), Hcnt, nil),
                        case (Okc =:= nil orelse Okc =:= []) of
                            true -> {values, nil, nil, Hc2};
                            false ->
                                xaf_disc_lgg_cond_cls(
                                    al_cdr(Acls),
                                    al_cdr(Bcls),
                                    Hc2,
                                    al_cons(xaf_mk_item(nil, xaf_mk_list_node(Xs2, nil), ""), Acc)
                                )
                        end
                end
            end
        end
    end.

%% Compute pairwise LGG across `case` clauses, requiring identical datum keys.
xaf_disc_lgg_case_cls(Acls, Bcls, Hcnt, Acc) ->
    case (Hcnt > 16) of
        true -> {values, nil, nil, Hcnt};
        false -> case ((Acls =:= nil orelse Acls =:= []) andalso (Bcls =:= nil orelse Bcls =:= [])) of
            true -> {values, true, lists:reverse(Acc), Hcnt};
            false -> case ((Acls =:= nil orelse Acls =:= []) orelse (Bcls =:= nil orelse Bcls =:= [])) of
                true -> {values, nil, nil, Hcnt};
                false -> Ac = xaf_item_node(al_car(Acls)),
                Bc = xaf_item_node(al_car(Bcls)),
                case ((not (al_at(Ac, 0) =:= list)) orelse
                    (not (al_at(Bc, 0) =:= list)) orelse
                    (not (xaf_list_len(al_at(Ac, 1)) =:= xaf_list_len(al_at(Bc, 1)))) orelse
                    al_null(al_at(Ac, 1)) orelse
                    (not al_truthy(xaf_disc_exact_eq(xaf_item_node(al_car(al_at(Ac, 1))), xaf_item_node(al_car(al_at(Bc, 1))))))) of
                    true -> {values, nil, nil, Hcnt};
                    false ->
                        {values, Okb, B2, Hc2} = xaf_disc_lgg_items(al_cdr(al_at(Ac, 1)), al_cdr(al_at(Bc, 1)), Hcnt, nil),
                        case (Okb =:= nil orelse Okb =:= []) of
                            true -> {values, nil, nil, Hc2};
                            false ->
                                Nc = xaf_mk_list_node(al_cons(al_car(al_at(Ac, 1)), B2), nil),
                                xaf_disc_lgg_case_cls(al_cdr(Acls), al_cdr(Bcls), Hc2, al_cons(xaf_mk_item(nil, Nc, ""), Acc))
                        end
                end
            end
        end
    end.

%% Compute Plotkin's least general generalization (anti-unification) of two AST nodes with a 16-hole cap.
xaf_disc_lgg_pair(A, B, Hcnt) ->
    case al_truthy(xaf_disc_is_hole_p(A)) of
        true -> {values, A, Hcnt};
        false -> case (al_truthy(xaf_disc_non_tmpl_node_p(A)) orelse al_truthy(xaf_disc_non_tmpl_node_p(B))) of
            true -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))};
            false -> case (not (al_at(A, 0) =:= al_at(B, 0))) of
                true -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))};
                false -> case (al_at(A, 0) =:= atom) of
                    true -> case ((xaf_is_sym_node(A) =:= xaf_is_sym_node(B)) andalso (al_at(A, 1) =:= al_at(B, 1))) of
                        true -> {values, al_vec([atom, al_at(A, 1), al_at(A, 2), -1, -1, -1, al_at(A, 6)]), Hcnt};
                        false -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))}
                    end;
                    false -> case (al_at(A, 0) =:= quote) of
                        true -> case ((al_at(A, 1) =:= "'") andalso
                            (al_at(B, 1) =:= "'") andalso
                            al_truthy(xaf_t2_quote_literal_ok_p(A)) andalso
                            al_truthy(xaf_disc_exact_eq(A, B))) of
                            true -> {values, xaf_disc_strip_spans(A), Hcnt};
                            false -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))}
                        end;
                        false -> case (al_at(A, 0) =:= list) of
                            true -> Aitems = al_at(A, 1),
                            Bitems = al_at(B, 1),
                            case ((Aitems =:= nil orelse Aitems =:= []) andalso (Bitems =:= nil orelse Bitems =:= [])) of
                                true -> {values, xaf_mk_list_node(nil, nil), Hcnt};
                                false -> case ((Aitems =:= nil orelse Aitems =:= []) orelse
                                    (Bitems =:= nil orelse Bitems =:= []) orelse
                                    (not (xaf_list_len(Aitems) =:= xaf_list_len(Bitems)))) of
                                    true -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))};
                                    false -> Ahd = xaf_item_node(al_car(Aitems)),
                                    Bhd = xaf_item_node(al_car(Bitems)),
                                    Ahn = xaf_sym_low(Ahd),
                                    Bhn = xaf_sym_low(Bhd),
                                    case ((Ahn =:= nil orelse Ahn =:= []) orelse
                                        (Bhn =:= nil orelse Bhn =:= []) orelse
                                        (not (al_at(Ahd, 1) =:= al_at(Bhd, 1)))) of
                                        true -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))};
                                        false -> case (Ahn =:= "quote") of
                                            true -> case ((xaf_list_len(Aitems) =:= 2) andalso
                                                al_truthy(xaf_t2_quote_literal_ok_p(xaf_item_node(al_car(al_cdr(Aitems))))) andalso
                                                al_truthy(xaf_disc_exact_eq(A, B))) of
                                                true -> {values, xaf_disc_strip_spans(A), Hcnt};
                                                false -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))}
                                            end;
                                            false -> case (((Ahn =:= "let") orelse (Ahn =:= "let*") orelse (Ahn =:= "par-let")) andalso
                                                (xaf_list_len(Aitems) >= 3) andalso
                                                (al_at(xaf_item_node(al_car(al_cdr(Aitems))), 0) =:= list) andalso
                                                (al_at(xaf_item_node(al_car(al_cdr(Bitems))), 0) =:= list)) of
                                                true -> {values, Okb, B2, Hc1} = xaf_disc_lgg_let_bnds(
                                                    al_at(xaf_item_node(al_car(al_cdr(Aitems))), 1),
                                                    al_at(xaf_item_node(al_car(al_cdr(Bitems))), 1),
                                                    Hcnt,
                                                    nil
                                                ),
                                                case (Okb =:= nil orelse Okb =:= []) of
                                                    true -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))};
                                                    false ->
                                                        {values, Okbd, Bd2, Hc2} = xaf_disc_lgg_items(al_cdr(al_cdr(Aitems)), al_cdr(al_cdr(Bitems)), Hc1, nil),
                                                        case (Okbd =:= nil orelse Okbd =:= []) of
                                                            true -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))};
                                                            false ->
                                                                {values, xaf_mk_list_node(
    [xaf_mk_item(nil, al_vec([atom, al_at(Ahd, 1), Ahn, -1, -1, -1, true]), "") | al_cons(xaf_mk_item(nil, xaf_mk_list_node(B2, nil), ""), Bd2)],
    nil
), Hc2}
                                                        end
                                                end;
                                                false -> case ((Ahn =:= "cond") andalso al_pairp(al_cdr(Aitems))) of
                                                    true -> {values, Okc, C2, Hc1_1} = xaf_disc_lgg_cond_cls(al_cdr(Aitems), al_cdr(Bitems), Hcnt, nil),
                                                    case (Okc =:= nil orelse Okc =:= []) of
                                                        true -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))};
                                                        false ->
                                                            {values, xaf_mk_list_node(
    al_cons(xaf_mk_item(nil, al_vec([atom, al_at(Ahd, 1), Ahn, -1, -1, -1, true]), ""), C2),
    nil
), Hc1_1}
                                                    end;
                                                    false -> case ((Ahn =:= "lambda") andalso
                                                        (xaf_list_len(Aitems) >= 3) andalso
                                                        al_truthy(xaf_disc_exact_eq(xaf_item_node(al_car(al_cdr(Aitems))), xaf_item_node(al_car(al_cdr(Bitems)))))) of
                                                        true -> {values, LhdrA, LbodyA} = xaf_skip_lambda_header(al_cdr(al_cdr(Aitems))),
                                                        {values, LhdrB, LbodyB} = xaf_skip_lambda_header(al_cdr(al_cdr(Bitems))),
                                                        case (not al_truthy(xaf_disc_exact_eq_list(LhdrA, LhdrB))) of
                                                            true -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))};
                                                            false ->
                                                                {values, Okbd_1, Bd2_1, Hc1_2} = xaf_disc_lgg_items(LbodyA, LbodyB, Hcnt, nil),
                                                                case (Okbd_1 =:= nil orelse Okbd_1 =:= []) of
                                                                    true -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))};
                                                                    false ->
                                                                        {values, xaf_mk_list_node(
    [xaf_mk_item(nil, al_vec([atom, al_at(Ahd, 1), Ahn, -1, -1, -1, true]), "") | al_cons(al_car(al_cdr(Aitems)), xaf_append(LhdrA, Bd2_1))],
    nil
), Hc1_2}
                                                                end
                                                        end;
                                                        false -> case (((Ahn =:= "mv-let") orelse (Ahn =:= "bind")) andalso
                                                            (xaf_list_len(Aitems) >= 4) andalso
                                                            al_truthy(xaf_disc_exact_eq(xaf_item_node(al_car(al_cdr(Aitems))), xaf_item_node(al_car(al_cdr(Bitems)))))) of
                                                            true -> {values, P2, Hc1_3} = xaf_disc_lgg_pair(xaf_item_node(al_nth(2, Aitems)), xaf_item_node(al_nth(2, Bitems)), Hcnt),
                                                            case (Hc1_3 > 16) of
                                                                true -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))};
                                                                false ->
                                                                    {values, Okbd_2, Bd2_2, Hc2_1} = xaf_disc_lgg_items(al_cdr(al_cdr(al_cdr(Aitems))), al_cdr(al_cdr(al_cdr(Bitems))), Hc1_3, nil),
                                                                    case (Okbd_2 =:= nil orelse Okbd_2 =:= []) of
                                                                        true -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))};
                                                                        false ->
                                                                            {values, xaf_mk_list_node(
    [xaf_mk_item(nil, al_vec([atom, al_at(Ahd, 1), Ahn, -1, -1, -1, true]), "") | [al_car(al_cdr(Aitems)) | al_cons(xaf_mk_item(nil, P2, ""), Bd2_2)]],
    nil
), Hc2_1}
                                                                    end
                                                            end;
                                                            false -> case (((Ahn =:= "case") orelse (Ahn =:= "match")) andalso (xaf_list_len(Aitems) >= 2)) of
                                                                true -> {values, K2, Hc1_4} = xaf_disc_lgg_pair(
                                                                    xaf_item_node(al_car(al_cdr(Aitems))),
                                                                    xaf_item_node(al_car(al_cdr(Bitems))),
                                                                    Hcnt
                                                                ),
                                                                case (Hc1_4 > 16) of
                                                                    true -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))};
                                                                    false ->
                                                                        {values, Okc_1, C2_1, Hc2_2} = xaf_disc_lgg_case_cls(al_cdr(al_cdr(Aitems)), al_cdr(al_cdr(Bitems)), Hc1_4, nil),
                                                                        case (Okc_1 =:= nil orelse Okc_1 =:= []) of
                                                                            true -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))};
                                                                            false ->
                                                                                {values, xaf_mk_list_node(
    [xaf_mk_item(nil, al_vec([atom, al_at(Ahd, 1), Ahn, -1, -1, -1, true]), "") | al_cons(xaf_mk_item(nil, K2, ""), C2_1)],
    nil
), Hc2_2}
                                                                        end
                                                                end;
                                                                false -> case ((Ahn =:= "lambda") orelse
                                                                    (Ahn =:= "mv-let") orelse
                                                                    (Ahn =:= "bind") orelse
                                                                    (Ahn =:= "case") orelse
                                                                    (Ahn =:= "match") orelse
                                                                    (Ahn =:= "recv-match")) of
                                                                    true -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))};
                                                                    false -> {values, Oka, As2, Hc1_5} = xaf_disc_lgg_items(al_cdr(Aitems), al_cdr(Bitems), Hcnt, nil),
                                                                    case (Oka =:= nil orelse Oka =:= []) of
                                                                        true -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))};
                                                                        false ->
                                                                            {values, xaf_mk_list_node(
    al_cons(xaf_mk_item(nil, al_vec([atom, al_at(Ahd, 1), Ahn, -1, -1, -1, true]), ""), As2),
    nil
), Hc1_5}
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
                            false -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))}
                        end
                    end
                end
            end
        end
    end.

%% Re-index holes in deterministic left-to-right DFS order so hole IDs are contiguous 0..H-1.
xaf_disc_reindex_holes_items(Items, Hcnt, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, lists:reverse(Acc), Hcnt};
        false ->
            {values, Nd2, Hc2} = xaf_disc_reindex_holes(xaf_item_node(al_car(Items)), Hcnt),
            xaf_disc_reindex_holes_items(al_cdr(Items), Hc2, al_cons(xaf_mk_item(nil, Nd2, ""), Acc))
    end.

%% Relabel LGG holes sequentially (0..H-1) in deterministic left-to-right DFS order.
xaf_disc_reindex_holes(Nd, Hcnt) ->
    case al_truthy(xaf_disc_is_hole_p(Nd)) of
        true -> {values, al_vec([hole, Hcnt]), al_wrap((Hcnt + 1))};
        false -> case (al_at(Nd, 0) =:= list) of
            true -> {values, Xs2, Hc2} = xaf_disc_reindex_holes_items(al_at(Nd, 1), Hcnt, nil),
            {values, xaf_mk_list_node(Xs2, nil), Hc2};
            false -> {values, Nd, Hcnt}
        end
    end.

%% Fold pairwise LGG over all instances in a bucket and reindex the resulting holes.
xaf_disc_lgg_fold(Cur, Rest, Hcnt) ->
    case (al_truthy(xaf_disc_is_hole_p(Cur)) orelse (Hcnt > 16)) of
        true -> {values, nil, nil, 0};
        false -> case (Rest =:= nil orelse Rest =:= []) of
            true -> {values, Cur2, Hc2} = xaf_disc_reindex_holes(Cur, 0),
            case ((Hc2 >= 1) andalso
                (Hc2 =< 16) andalso
                (al_at(Cur2, 0) =:= list) andalso
                al_pairp(al_at(Cur2, 1))) of
                true -> {values, true, Cur2, Hc2};
                false -> {values, nil, nil, 0}
            end;
            false -> {values, Nxt, Hc2_1} = xaf_disc_lgg_pair(Cur, al_at(al_car(Rest), 0), Hcnt),
            xaf_disc_lgg_fold(Nxt, al_cdr(Rest), Hc2_1)
        end
    end.

%% Generalize a bucket of alpha-normalized instances into a single hole-bearing template.
xaf_disc_lgg_bucket(Insts) ->
    {values, T0, Hc0} = xaf_disc_sanitize_init(al_at(al_car(Insts), 0), 0),
    xaf_disc_lgg_fold(T0, al_cdr(Insts), Hc0).

%% Track enclosing binding dependencies and exact lexical scope for purity checks.
%% Extract hole values and track enclosing gensym/lexical scopes across `let`/`let*` bindings.
xaf_disc_extract_let_bnds(Titems, Nitems, GsMap, OuterB, CurB, SeqP, NewGs, Hmap) ->
    case ((Titems =:= nil orelse Titems =:= []) andalso (Nitems =:= nil orelse Nitems =:= [])) of
        true -> {values, true, Hmap, case al_truthy(SeqP) of
    true -> GsMap;
    false -> NewGs
end, CurB};
        false -> case ((Titems =:= nil orelse Titems =:= []) orelse (Nitems =:= nil orelse Nitems =:= [])) of
            true -> {values, nil, nil, nil, nil};
            false -> Tb = xaf_item_node(al_car(Titems)),
            Nb = xaf_item_node(al_car(Nitems)),
            case ((not (al_at(Tb, 0) =:= list)) orelse
                (not (al_at(Nb, 0) =:= list)) orelse
                (not (xaf_list_len(al_at(Tb, 1)) =:= 2)) orelse
                (not (xaf_list_len(al_at(Nb, 1)) =:= 2))) of
                true -> {values, nil, nil, nil, nil};
                false ->
                    Tlhs = xaf_item_node(al_car(al_at(Tb, 1))),
                    Trhs = xaf_item_node(al_car(al_cdr(al_at(Tb, 1)))),
                    Nrhs = xaf_item_node(al_car(al_cdr(al_at(Nb, 1)))),
                    EvalB = case al_truthy(SeqP) of
                        true -> CurB;
                        false -> OuterB
                    end,
                    Bnm = xaf_bnd_lhs_sym(Nb),
                    CurB2 = case (Bnm =:= nil orelse Bnm =:= []) of
                        true -> CurB;
                        false -> al_put(CurB, Bnm, true)
                    end,
                    {values, Ok1, Hm1} = xaf_disc_extract_holes(Trhs, Nrhs, GsMap, EvalB, Hmap),
                    case (Ok1 =:= nil orelse Ok1 =:= []) of
                        true -> {values, nil, nil, nil, nil};
                        false -> case al_truthy(xaf_is_gs_node_p(Tlhs)) of
                            true -> Gs = al_at(Tlhs, 2),
                            xaf_disc_extract_let_bnds(
                                al_cdr(Titems),
                                al_cdr(Nitems),
                                case al_truthy(SeqP) of
                                    true -> al_put(GsMap, Gs, true);
                                    false -> GsMap
                                end,
                                OuterB,
                                CurB2,
                                SeqP,
                                al_put(NewGs, Gs, true),
                                Hm1
                            );
                            false -> xaf_disc_extract_let_bnds(al_cdr(Titems), al_cdr(Nitems), GsMap, OuterB, CurB2, SeqP, NewGs, Hm1)
                        end
                    end
            end
        end
    end.

%% Recursively extract concrete hole expressions across parallel template and instance item lists.
xaf_disc_extract_items(Titems, Nitems, GsMap, CurB, Hmap) ->
    case ((Titems =:= nil orelse Titems =:= []) andalso (Nitems =:= nil orelse Nitems =:= [])) of
        true -> {values, true, Hmap};
        false -> case ((Titems =:= nil orelse Titems =:= []) orelse (Nitems =:= nil orelse Nitems =:= [])) of
            true -> {values, nil, nil};
            false -> {values, Ok1, Hm1} = xaf_disc_extract_holes(
                xaf_item_node(al_car(Titems)),
                xaf_item_node(al_car(Nitems)),
                GsMap,
                CurB,
                Hmap
            ),
            case (Ok1 =:= nil orelse Ok1 =:= []) of
                true -> {values, nil, nil};
                false -> xaf_disc_extract_items(al_cdr(Titems), al_cdr(Nitems), GsMap, CurB, Hm1)
            end
        end
    end.

%% Record auto-gensym parameter names from a template `lambda`/`bind` header into the active gensym map.
xaf_disc_param_gensyms(Items, GsMap) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> GsMap;
        false ->
            Param = xaf_item_node(al_car(Items)),
            xaf_disc_param_gensyms(
                al_cdr(Items),
                case al_truthy(xaf_is_gs_node_p(Param)) of
                    true -> al_put(GsMap, al_at(Param, 2), true);
                    false -> GsMap
                end
            )
    end.

%% Record any enclosing template gensym symbols referenced inside a hole's concrete expression.
xaf_disc_note_captures(Names, Nd, Captures) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Captures;
        false ->
            Name = al_car(Names),
            xaf_disc_note_captures(
                al_cdr(Names),
                Nd,
                case (maps:is_key(Name, Captures) orelse (not al_truthy(xaf_mentions_sym(Nd, Name)))) of
                    true -> Captures;
                    false -> al_put(Captures, Name, true)
                end
            )
    end.

%% Extract concrete hole expressions across `match` clauses while extending lexical scope with pattern variables.
xaf_disc_extract_match_cls(Tcls, Ncls, GsMap, CurB, Hmap) ->
    case ((Tcls =:= nil orelse Tcls =:= []) andalso (Ncls =:= nil orelse Ncls =:= [])) of
        true -> {values, true, Hmap};
        false -> case ((Tcls =:= nil orelse Tcls =:= []) orelse (Ncls =:= nil orelse Ncls =:= [])) of
            true -> {values, nil, nil};
            false -> Tc = xaf_item_node(al_car(Tcls)),
            Nc = xaf_item_node(al_car(Ncls)),
            case ((not (al_at(Tc, 0) =:= list)) orelse
                (not (al_at(Nc, 0) =:= list)) orelse
                al_null(al_at(Tc, 1)) orelse
                al_null(al_at(Nc, 1)) orelse
                (not (xaf_list_len(al_at(Tc, 1)) =:= xaf_list_len(al_at(Nc, 1))))) of
                true -> {values, nil, nil};
                false ->
                    Tpat = xaf_item_node(al_car(al_at(Tc, 1))),
                    Npat = xaf_item_node(al_car(al_at(Nc, 1))),
                    B2 = xaf_bind_pat_vars(Npat, CurB),
                    {values, Ok0, Hm0} = xaf_t18_disc_extract_pat(Tpat, Npat, GsMap, CurB, Hmap),
                    case (Ok0 =:= nil orelse Ok0 =:= []) of
                        true -> {values, nil, nil};
                        false ->
                            {values, Ok1, Hm1} = xaf_disc_extract_items(al_cdr(al_at(Tc, 1)), al_cdr(al_at(Nc, 1)), GsMap, B2, Hm0),
                            case (Ok1 =:= nil orelse Ok1 =:= []) of
                                true -> {values, nil, nil};
                                false -> xaf_disc_extract_match_cls(al_cdr(Tcls), al_cdr(Ncls), GsMap, CurB, Hm1)
                            end
                    end
            end
        end
    end.

%% Map each template hole ID to its concrete subtree and lexical bound map, recording any captured template gensyms.
xaf_disc_extract_holes(Tnd, Nd, GsMap, CurB, Hmap) ->
    case al_truthy(xaf_disc_is_hole_p(Tnd)) of
        true -> Next = al_put(Hmap, al_at(Tnd, 1), al_cons(Nd, CurB)),
        Captures = maps:get(captures, Hmap, nil),
        {values, true, case al_truthy(xaf_mentions_any(Nd, GsMap)) of
    true -> al_put(Next, captures, xaf_disc_note_captures(maps:keys(GsMap), Nd, Captures));
    false -> Next
end};
        false -> case ((al_at(Tnd, 0) =:= list) andalso (al_at(Nd, 0) =:= list)) of
            true -> Tits = al_at(Tnd, 1),
            Nits = al_at(Nd, 1),
            case ((Tits =:= nil orelse Tits =:= []) orelse (not (xaf_list_len(Tits) =:= xaf_list_len(Nits)))) of
                true ->
                    case ((Tits =:= nil orelse Tits =:= []) andalso (Nits =:= nil orelse Nits =:= [])) of
                        true -> {values, true, Hmap};
                        false -> {values, nil, nil}
                    end;
                false ->
                    Thn = xaf_sym_low(xaf_item_node(al_car(Tits))),
                    case (Thn =:= "quote") of
                        true -> {values, true, Hmap};
                        false -> case (((Thn =:= "let") orelse (Thn =:= "let*") orelse (Thn =:= "par-let")) andalso
                            (xaf_list_len(Tits) >= 3) andalso
                            (al_at(xaf_item_node(al_car(al_cdr(Tits))), 0) =:= list) andalso
                            (al_at(xaf_item_node(al_car(al_cdr(Nits))), 0) =:= list)) of
                            true -> {values, Okb, Hm1, Gs2, B2} = xaf_disc_extract_let_bnds(
                                al_at(xaf_item_node(al_car(al_cdr(Tits))), 1),
                                al_at(xaf_item_node(al_car(al_cdr(Nits))), 1),
                                GsMap,
                                CurB,
                                CurB,
                                (Thn =:= "let*"),
                                GsMap,
                                Hmap
                            ),
                            case (Okb =:= nil orelse Okb =:= []) of
                                true -> {values, nil, nil};
                                false -> xaf_disc_extract_items(al_cdr(al_cdr(Tits)), al_cdr(al_cdr(Nits)), Gs2, B2, Hm1)
                            end;
                            false -> case ((Thn =:= "lambda") andalso
                                (xaf_list_len(Tits) >= 3) andalso
                                (al_at(xaf_item_node(al_car(al_cdr(Nits))), 0) =:= list)) of
                                true -> B2_1 = xaf_bind_params_map(al_at(xaf_item_node(al_car(al_cdr(Nits))), 1), CurB),
                                Gs2_1 = xaf_disc_param_gensyms(al_at(xaf_item_node(al_car(al_cdr(Tits))), 1), GsMap),
                                {values, _LhdrT, LbodyT} = xaf_skip_lambda_header(al_cdr(al_cdr(Tits))),
                                {values, _LhdrN, LbodyN} = xaf_skip_lambda_header(al_cdr(al_cdr(Nits))),
                                xaf_disc_extract_items(LbodyT, LbodyN, Gs2_1, B2_1, Hmap);
                                false -> case (((Thn =:= "mv-let") orelse (Thn =:= "bind")) andalso
                                    (xaf_list_len(Tits) >= 4) andalso
                                    (al_at(xaf_item_node(al_car(al_cdr(Nits))), 0) =:= list)) of
                                    true -> {values, Okp, Hm1_1} = xaf_disc_extract_holes(
                                        xaf_item_node(al_nth(2, Tits)),
                                        xaf_item_node(al_nth(2, Nits)),
                                        GsMap,
                                        CurB,
                                        Hmap
                                    ),
                                    case (Okp =:= nil orelse Okp =:= []) of
                                        true -> {values, nil, nil};
                                        false ->
                                            B2_2 = xaf_bind_params_map(al_at(xaf_item_node(al_car(al_cdr(Nits))), 1), CurB),
                                            Gs2_2 = xaf_disc_param_gensyms(al_at(xaf_item_node(al_car(al_cdr(Tits))), 1), GsMap),
                                            xaf_disc_extract_items(
                                                al_cdr(al_cdr(al_cdr(Tits))),
                                                al_cdr(al_cdr(al_cdr(Nits))),
                                                Gs2_2,
                                                B2_2,
                                                Hm1_1
                                            )
                                    end;
                                    false -> case ((Thn =:= "match") andalso (xaf_list_len(Tits) >= 2)) of
                                        true -> {values, Ok1, Hm1_2} = xaf_disc_extract_holes(
                                            xaf_item_node(al_car(al_cdr(Tits))),
                                            xaf_item_node(al_car(al_cdr(Nits))),
                                            GsMap,
                                            CurB,
                                            Hmap
                                        ),
                                        case (Ok1 =:= nil orelse Ok1 =:= []) of
                                            true -> {values, nil, nil};
                                            false -> xaf_disc_extract_match_cls(al_cdr(al_cdr(Tits)), al_cdr(al_cdr(Nits)), GsMap, CurB, Hm1_2)
                                        end;
                                        false -> case ((Thn =:= "if-some") orelse
                                            (Thn =:= "when-some") orelse
                                            (Thn =:= "if-match") orelse
                                            (Thn =:= "when-match")) of
                                            true -> xaf_t18_disc_extract_form(Thn, Tits, Nits, GsMap, CurB, Hmap);
                                            false -> xaf_disc_extract_items(Tits, Nits, GsMap, CurB, Hmap)
                                        end
                                    end
                                end
                            end
                        end
                    end
            end;
            false -> {values, true, Hmap}
        end
    end.

%% Purity-safe repeated-param collapsing across all instances in the bucket.
%% Intersect hole purity flags across instances so only holes pure at every site can be merged.
xaf_disc_update_purity(I, Hcnt, Hmap, Fctx, Pmap) ->
    case (I >= Hcnt) of
        true -> Pmap;
        false ->
            Prev = maps:get(I, Pmap, nil),
            Ent = maps:get(I, Hmap, nil),
            Keep = case al_truthy(Prev) of
                true ->
                    xaf_expr_pure_p(al_car(Ent), al_cdr(Ent), Fctx);
                false -> nil
            end,
            xaf_disc_update_purity(al_wrap((I + 1)), Hcnt, Hmap, Fctx, al_put(Pmap, I, Keep))
    end.

%% Initialize all hole purity flags to `t` before intersecting across bucket instances.
% !unique: Pmap: (!map i64 bool), -> (!map i64 bool)
% -spec xaf_disc_init_pure_map(integer(), integer(), #{integer() => boolean()}) -> #{integer() => boolean()}.
xaf_disc_init_pure_map(I, Hcnt, Pmap) ->
    case (I >= Hcnt) of
        true -> Pmap;
        false -> xaf_disc_init_pure_map(al_wrap((I + 1)), Hcnt, al_put(Pmap, I, true))
    end.

%% Seed candidate mergeable hole pairs `(i . j)` from the first instance where both holes are pure and identical.
xaf_disc_init_pairs_inner(I, J, Hcnt, Hmap, Pmap, Acc) ->
    case (J >= Hcnt) of
        true -> Acc;
        false ->
            Ok = case al_truthy(maps:get(I, Pmap, nil)) of
                true ->
                    case al_truthy(maps:get(J, Pmap, nil)) of
                        true ->
                            xaf_disc_exact_eq(al_car(maps:get(I, Hmap, nil)), al_car(maps:get(J, Hmap, nil)));
                        false -> nil
                    end;
                false -> nil
            end,
            xaf_disc_init_pairs_inner(
                I,
                al_wrap((J + 1)),
                Hcnt,
                Hmap,
                Pmap,
                case al_truthy(Ok) of
                    true -> al_cons(al_cons(I, J), Acc);
                    false -> Acc
                end
            )
    end.

%% Collect all initial pure identical hole pairs `(i . j)` across `0 <= i < j < hcnt`.
xaf_disc_init_pairs_outer(I, Hcnt, Hmap, Pmap, Acc) ->
    case (I >= Hcnt) of
        true -> lists:reverse(Acc);
        false ->
            xaf_disc_init_pairs_outer(
                al_wrap((I + 1)),
                Hcnt,
                Hmap,
                Pmap,
                xaf_disc_init_pairs_inner(I, al_wrap((I + 1)), Hcnt, Hmap, Pmap, Acc)
            )
    end.

%% Retain only hole pairs that remain pure and structurally identical in the current instance.
xaf_disc_filter_pairs(Pairs, Hmap, Pmap, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Pr = al_car(Pairs),
            H1 = al_car(Pr),
            H2 = al_cdr(Pr),
            Keep = case al_truthy(maps:get(H1, Pmap, nil)) of
                true ->
                    case al_truthy(maps:get(H2, Pmap, nil)) of
                        true ->
                            xaf_disc_exact_eq(al_car(maps:get(H1, Hmap, nil)), al_car(maps:get(H2, Hmap, nil)));
                        false -> nil
                    end;
                false -> nil
            end,
            xaf_disc_filter_pairs(
                al_cdr(Pairs),
                Hmap,
                Pmap,
                case al_truthy(Keep) of
                    true -> al_cons(Pr, Acc);
                    false -> Acc
                end
            )
    end.

%% Extract holes across every bucket instance to compute mergeable pure pairs and captured binders.
xaf_disc_check_bucket_loop(Tnd, Insts, Hcnt, FirstP, Pmap, Pairs, Captures, ScopedP) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> {values, true, Pairs, Captures};
        false ->
            Inst = al_car(Insts),
            Nd = al_at(Inst, 0),
            Bound = al_at(Inst, 1),
            Fctx = al_at(Inst, 2),
            {values, Ok, Hmap} = xaf_disc_extract_holes(Tnd, Nd, #{}, Bound, al_put(#{}, captures, Captures)),
            case ((Ok =:= nil orelse Ok =:= []) orelse
                ((not al_truthy(ScopedP)) andalso (not al_null(maps:keys(maps:get(captures, Hmap, nil)))))) of
                true -> {values, nil, nil, nil};
                false ->
                    Pmap2 = xaf_disc_update_purity(0, Hcnt, Hmap, Fctx, Pmap),
                    Pairs2 = case al_truthy(FirstP) of
                        true -> xaf_disc_init_pairs_outer(0, Hcnt, Hmap, Pmap2, nil);
                        false -> xaf_disc_filter_pairs(Pairs, Hmap, Pmap2, nil)
                    end,
                    xaf_disc_check_bucket_loop(
                        Tnd,
                        al_cdr(Insts),
                        Hcnt,
                        nil,
                        Pmap2,
                        Pairs2,
                        maps:get(captures, Hmap, nil),
                        ScopedP
                    )
            end
    end.

%% Find the earliest canonical hole ID that a repeated pure hole merges into, or -1 if distinct.
xaf_disc_find_merge_parent(H, Pairs) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> -1;
        false -> case (al_cdr(al_car(Pairs)) =:= H) of
            true -> al_car(al_car(Pairs));
            false -> xaf_disc_find_merge_parent(H, al_cdr(Pairs))
        end
    end.

%% Assign parameter names `p0..p5` to unique/merged holes, rejecting templates outside 1..6 parameters.
xaf_disc_assign_params_loop(H, Hcnt, Pairs, HToP, Pcnt, ParamsRev) ->
    case (H >= Hcnt) of
        true ->
            case ((Pcnt >= 1) andalso (Pcnt =< 6)) of
                true -> {values, true, HToP, lists:reverse(ParamsRev)};
                false -> {values, nil, nil, nil}
            end;
        false ->
            Par = xaf_disc_find_merge_parent(H, Pairs),
            case (Par >= 0) of
                true -> xaf_disc_assign_params_loop(
                    al_wrap((H + 1)),
                    Hcnt,
                    Pairs,
                    al_put(HToP, H, maps:get(Par, HToP, nil)),
                    Pcnt,
                    ParamsRev
                );
                false -> case (Pcnt >= 6) of
                    true -> {values, nil, nil, nil};
                    false -> Pname = ("p" ++ al_str(Pcnt)),
                    xaf_disc_assign_params_loop(
                        al_wrap((H + 1)),
                        Hcnt,
                        Pairs,
                        al_put(HToP, H, Pname),
                        al_wrap((Pcnt + 1)),
                        al_cons(Pname, ParamsRev)
                    )
                end
            end
    end.

%% Expose a binder as a syntax argument only when a hole uses it. The macro
%% reuses the caller's binder and splices its dependent fragment verbatim.
xaf_disc_binder_params(Names, Idx, Lifted, Params) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> {values, Lifted, Params};
        false ->
            Pname = ("b" ++ al_str(Idx)),
            xaf_disc_binder_params(
                al_cdr(Names),
                al_wrap((Idx + 1)),
                al_put(Lifted, al_car(Names), Pname),
                al_cons(Pname, Params)
            )
    end.

%% Build a synthetic `,param` unquote node for inserting a macro parameter into a quasiquote template.
xaf_disc_unquote_param(Name) ->
    al_vec([quote, ",", xaf_mk_sym_item(Name), -1, -1, -1]).

%% Replace holes and lifted binders with unquoted parameters across a list of template items.
xaf_disc_fill_holes_items(Items, HToP, Lifted, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nd2 = xaf_disc_fill_holes(xaf_item_node(al_car(Items)), HToP, Lifted),
            xaf_disc_fill_holes_items(al_cdr(Items), HToP, Lifted, al_cons(xaf_mk_item(nil, Nd2, ""), Acc))
    end.

%% Substitute LGG holes and captured scoped binders with `,pN` / `,bN` unquotes to form a macro template.
xaf_disc_fill_holes(Nd, HToP, Lifted) ->
    case al_truthy(xaf_disc_is_hole_p(Nd)) of
        true -> xaf_disc_unquote_param(maps:get(al_at(Nd, 1), HToP, nil));
        false -> case (al_truthy(xaf_is_gs_node_p(Nd)) andalso maps:is_key(al_at(Nd, 2), Lifted)) of
            true -> xaf_disc_unquote_param(maps:get(al_at(Nd, 2), Lifted, nil));
            false -> case ((al_at(Nd, 0) =:= list) andalso (not (xaf_list_head_low(Nd) =:= "quote"))) of
                true -> xaf_mk_list_node(xaf_disc_fill_holes_items(al_at(Nd, 1), HToP, Lifted, nil), nil);
                false -> Nd
            end
        end
    end.

%% Canonical renumbering of surviving auto-gensyms to v0#, v1#, ...
%% Renumber surviving auto-gensym binders inside `let`/`let*` headers to canonical `v0#`, `v1#`, ... order.
xaf_disc_renum_let_bnds(Bitems, OuterRen, CurRen, Gcnt, SeqP, Acc) ->
    case (Bitems =:= nil orelse Bitems =:= []) of
        true -> {values, lists:reverse(Acc), CurRen, Gcnt};
        false ->
            Bnd = xaf_item_node(al_car(Bitems)),
            case ((al_at(Bnd, 0) =:= list) andalso (xaf_list_len(al_at(Bnd, 1)) =:= 2)) of
                true ->
                    Lhs = xaf_item_node(al_car(al_at(Bnd, 1))),
                    Rhs = xaf_item_node(al_car(al_cdr(al_at(Bnd, 1)))),
                    EvalRen = case al_truthy(SeqP) of
                        true -> CurRen;
                        false -> OuterRen
                    end,
                    {values, Rhs2, G1} = xaf_disc_renum_gs(Rhs, EvalRen, Gcnt),
                    case al_truthy(xaf_is_gs_node_p(Lhs)) of
                        true ->
                            Old = al_at(Lhs, 2),
                            Ngs = ("v" ++ al_str(G1) ++ "#"),
                            Lhs2 = al_vec([atom, Ngs, Ngs, -1, -1, -1, true]),
                            Nb = xaf_mk_list_node([xaf_mk_item(nil, Lhs2, ""), xaf_mk_item(nil, Rhs2, "")], nil),
                            xaf_disc_renum_let_bnds(
                                al_cdr(Bitems),
                                OuterRen,
                                al_put(CurRen, Old, Ngs),
                                al_wrap((G1 + 1)),
                                SeqP,
                                al_cons(xaf_mk_item(nil, Nb, ""), Acc)
                            );
                        false ->
                            Nb_1 = xaf_mk_list_node([xaf_mk_item(nil, Lhs, ""), xaf_mk_item(nil, Rhs2, "")], nil),
                            xaf_disc_renum_let_bnds(
                                al_cdr(Bitems),
                                OuterRen,
                                CurRen,
                                G1,
                                SeqP,
                                al_cons(xaf_mk_item(nil, Nb_1, ""), Acc)
                            )
                    end;
                false -> xaf_disc_renum_let_bnds(al_cdr(Bitems), OuterRen, CurRen, Gcnt, SeqP, al_cons(al_car(Bitems), Acc))
            end
    end.

%% Apply canonical auto-gensym renumbering across a list of template items.
xaf_disc_renum_items(Items, Ren, Gcnt, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, lists:reverse(Acc), Gcnt};
        false ->
            {values, Nd2, G1} = xaf_disc_renum_gs(xaf_item_node(al_car(Items)), Ren, Gcnt),
            xaf_disc_renum_items(al_cdr(Items), Ren, G1, al_cons(xaf_mk_item(nil, Nd2, ""), Acc))
    end.

%% Renumber surviving auto-gensym parameters in `lambda`/`bind` headers to canonical `vN#` names.
xaf_disc_renum_params(Items, Ren, Gcnt, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, xaf_mk_list_node(lists:reverse(Acc), nil), Ren, Gcnt};
        false ->
            Param = xaf_item_node(al_car(Items)),
            case al_truthy(xaf_is_gs_node_p(Param)) of
                true ->
                    Gs = ("v" ++ al_str(Gcnt) ++ "#"),
                    xaf_disc_renum_params(
                        al_cdr(Items),
                        al_put(Ren, al_at(Param, 2), Gs),
                        al_wrap((Gcnt + 1)),
                        al_cons(xaf_mk_sym_item(Gs), Acc)
                    );
                false -> xaf_disc_renum_params(al_cdr(Items), Ren, Gcnt, al_cons(al_car(Items), Acc))
            end
    end.

%% Walk a template to canonically renumber remaining auto-gensyms in deterministic DFS order.
xaf_disc_renum_gs(Nd, Ren, Gcnt) ->
    case (not al_null(xaf_unq_inner(Nd))) of
        true -> {values, Nd, Gcnt};
        false -> case (al_at(Nd, 0) =:= atom) of
            true -> case (al_truthy(xaf_is_gs_node_p(Nd)) andalso maps:is_key(al_at(Nd, 2), Ren)) of
                true ->
                    Ngs = maps:get(al_at(Nd, 2), Ren, nil),
                    {values, al_vec([atom, Ngs, Ngs, -1, -1, -1, true]), Gcnt};
                false -> {values, Nd, Gcnt}
            end;
            false -> case (al_at(Nd, 0) =:= quote) of
                true -> {values, Nd, Gcnt};
                false -> case (al_at(Nd, 0) =:= list) of
                    true -> Items = al_at(Nd, 1),
                    case (Items =:= nil orelse Items =:= []) of
                        true -> {values, Nd, Gcnt};
                        false ->
                            Hn = xaf_sym_low(xaf_item_node(al_car(Items))),
                            case (Hn =:= "quote") of
                                true -> {values, Nd, Gcnt};
                                false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
                                    (xaf_list_len(Items) >= 3) andalso
                                    (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
                                    true -> {values, B2, Ren2, G1} = xaf_disc_renum_let_bnds(
                                        al_at(xaf_item_node(al_car(al_cdr(Items))), 1),
                                        Ren,
                                        Ren,
                                        Gcnt,
                                        (Hn =:= "let*"),
                                        nil
                                    ),
                                    {values, Bd2, G2} = xaf_disc_renum_items(al_cdr(al_cdr(Items)), Ren2, G1, nil),
                                    {values, xaf_mk_list_node(
    [al_car(Items) | al_cons(xaf_mk_item(nil, xaf_mk_list_node(B2, nil), ""), Bd2)],
    nil
), G2};
                                    false -> case ((Hn =:= "lambda") andalso
                                        (xaf_list_len(Items) >= 3) andalso
                                        (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
                                        true -> {values, Params, Ren2_1, G1_1} = xaf_disc_renum_params(al_at(xaf_item_node(al_car(al_cdr(Items))), 1), Ren, Gcnt, nil),
                                        {values, Lhdr, Lbody} = xaf_skip_lambda_header(al_cdr(al_cdr(Items))),
                                        {values, Body, G2_1} = xaf_disc_renum_items(Lbody, Ren2_1, G1_1, nil),
                                        {values, xaf_mk_list_node(
    [al_car(Items) | al_cons(xaf_mk_item(nil, Params, ""), xaf_append(Lhdr, Body))],
    nil
), G2_1};
                                        false -> case (((Hn =:= "mv-let") orelse (Hn =:= "bind")) andalso
                                            (xaf_list_len(Items) >= 4) andalso
                                            (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
                                            true -> {values, Producer, G1_2} = xaf_disc_renum_gs(xaf_item_node(al_nth(2, Items)), Ren, Gcnt),
                                            {values, Params_1, Ren2_2, G2_2} = xaf_disc_renum_params(al_at(xaf_item_node(al_car(al_cdr(Items))), 1), Ren, G1_2, nil),
                                            {values, Body_1, G3} = xaf_disc_renum_items(al_cdr(al_cdr(al_cdr(Items))), Ren2_2, G2_2, nil),
                                            {values, xaf_mk_list_node(
    [al_car(Items) | [xaf_mk_item(nil, Params_1, "") | al_cons(xaf_mk_item(nil, Producer, ""), Body_1)]],
    nil
), G3};
                                            false -> {values, Xs2, G1_3} = xaf_disc_renum_items(Items, Ren, Gcnt, nil),
                                            {values, xaf_mk_list_node(Xs2, nil), G1_3}
                                        end
                                    end
                                end
                            end
                    end;
                    false -> {values, Nd, Gcnt}
                end
            end
        end
    end.

%% Build a lookup map of a candidate template's declared parameter names.
xaf_disc_make_pset(Params, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false -> xaf_disc_make_pset(al_cdr(Params), al_put(Acc, al_car(Params), true))
    end.

%% Certify a discovered `(params, tmpl)` pair using the same Tier 2 validator used by `--fold-macros`.
xaf_disc_validate_cand(Params, Tmpl) ->
    K = xaf_list_len(Params),
    case ((K < 1) orelse
        (K > 6) orelse
        (not (al_at(Tmpl, 0) =:= list)) orelse
        al_null(al_at(Tmpl, 1)) orelse
        al_truthy(xaf_t2_bad_tmpl_head_p(xaf_item_node(al_car(al_at(Tmpl, 1)))))) of
        true -> nil;
        false ->
            Pset = xaf_disc_make_pset(Params, #{}),
            Fctx0 = al_vec([#{}, nil, #{}, #{}, nil, #{}, #{}, nil, #{}]),
            {values, Okt, Used} = xaf_t2_validate_tmpl(Tmpl, Pset, nil, #{}, Fctx0),
            case al_truthy(Okt) of true -> xaf_t2_all_params_used_p(Params, Used); false -> nil end
    end.

%% Collect free literal symbols in a candidate template (for non-anaphoric check)
%% Collect free literal symbols from `let`/`let*` binding RHSs while adding LHS binders to template-local scope.
xaf_disc_tmpl_free_let_bnds(Bitems, OuterL, CurL, SeqP, Acc) ->
    case (Bitems =:= nil orelse Bitems =:= []) of
        true -> {values, CurL, Acc};
        false ->
            Bnd = xaf_item_node(al_car(Bitems)),
            case ((al_at(Bnd, 0) =:= list) andalso (xaf_list_len(al_at(Bnd, 1)) =:= 2)) of
                true ->
                    Lhs = xaf_item_node(al_car(al_at(Bnd, 1))),
                    Rhs = xaf_item_node(al_car(al_cdr(al_at(Bnd, 1)))),
                    Acc1 = xaf_disc_tmpl_free_syms(
                        Rhs,
                        case al_truthy(SeqP) of
                            true -> CurL;
                            false -> OuterL
                        end,
                        Acc
                    ),
                    Bnm = xaf_bnd_lhs_sym(Bnd),
                    CurL2 = case (Bnm =:= nil orelse Bnm =:= []) of
                        true -> CurL;
                        false -> al_put(CurL, Bnm, true)
                    end,
                    xaf_disc_tmpl_free_let_bnds(al_cdr(Bitems), OuterL, CurL2, SeqP, Acc1);
                false -> xaf_disc_tmpl_free_let_bnds(al_cdr(Bitems), OuterL, CurL, SeqP, Acc)
            end
    end.

%% Accumulate free literal symbols across a list of template items.
xaf_disc_tmpl_free_items(Items, Tloc, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            xaf_disc_tmpl_free_items(
                al_cdr(Items),
                Tloc,
                xaf_disc_tmpl_free_syms(xaf_item_node(al_car(Items)), Tloc, Acc)
            )
    end.

%% Collect all free literal symbols in a candidate template to filter out anaphoric captures.
xaf_disc_tmpl_free_syms(Nd, Tloc, Acc) ->
    case (not al_null(xaf_unq_inner(Nd))) of
        true -> Acc;
        false -> case (al_at(Nd, 0) =:= quote) of
            true -> Acc;
            false -> case (al_at(Nd, 0) =:= atom) of
                true -> case (al_truthy(xaf_is_sym_node(Nd)) andalso (not al_truthy(xaf_is_gs_node_p(Nd)))) of
                    true ->
                        Low = al_at(Nd, 2),
                        case ((Low =:= "nil") orelse
                            (Low =:= "t") orelse
                            (al_at(Low, 0) =:= 58) orelse
                            (al_at(Low, 0) =:= 33) orelse
                            maps:is_key(Low, Tloc)) of
                            true -> Acc;
                            false -> al_cons(Low, Acc)
                        end;
                    false -> Acc
                end;
                false -> case (al_at(Nd, 0) =:= list) of
                    true -> Items = al_at(Nd, 1),
                    case (Items =:= nil orelse Items =:= []) of
                        true -> Acc;
                        false ->
                            Hn = xaf_sym_low(xaf_item_node(al_car(Items))),
                            case (Hn =:= "quote") of
                                true -> Acc;
                                false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
                                    (xaf_list_len(Items) >= 3) andalso
                                    (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
                                    true -> {values, Tloc2, Acc1} = xaf_disc_tmpl_free_let_bnds(
                                        al_at(xaf_item_node(al_car(al_cdr(Items))), 1),
                                        Tloc,
                                        Tloc,
                                        (Hn =:= "let*"),
                                        Acc
                                    ),
                                    xaf_disc_tmpl_free_items(al_cdr(al_cdr(Items)), Tloc2, Acc1);
                                    false -> case ((Hn =:= "lambda") andalso
                                        (xaf_list_len(Items) >= 3) andalso
                                        (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
                                        true -> {values, _Lhdr, Lbody} = xaf_skip_lambda_header(al_cdr(al_cdr(Items))),
                                        xaf_disc_tmpl_free_items(
                                            Lbody,
                                            xaf_bind_params_map(al_at(xaf_item_node(al_car(al_cdr(Items))), 1), Tloc),
                                            Acc
                                        );
                                        false -> case (((Hn =:= "mv-let") orelse (Hn =:= "bind")) andalso
                                            (xaf_list_len(Items) >= 4) andalso
                                            (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
                                            true -> Acc1_1 = xaf_disc_tmpl_free_syms(xaf_item_node(al_nth(2, Items)), Tloc, Acc),
                                            xaf_disc_tmpl_free_items(
                                                al_cdr(al_cdr(al_cdr(Items))),
                                                xaf_bind_params_map(al_at(xaf_item_node(al_car(al_cdr(Items))), 1), Tloc),
                                                Acc1_1
                                            );
                                            false -> xaf_disc_tmpl_free_items(Items, Tloc, Acc)
                                        end
                                    end
                                end
                            end
                    end;
                    false -> Acc
                end
            end
        end
    end.

%% Test whether any free literal symbol in a template is shadowed by a site's lexical bindings.
xaf_disc_captures_bound_p(Fsyms, Bound) ->
    case (Fsyms =:= nil orelse Fsyms =:= []) of
        true -> nil;
        false -> case maps:is_key(al_car(Fsyms), Bound) of
            true -> true;
            false -> xaf_disc_captures_bound_p(al_cdr(Fsyms), Bound)
        end
    end.

%% Exact O(1) structural pre-filter on child 1 & child 2 of a template list.
%% Returns nil (wildcard) or #(list len head-low) / #(list-len len) / #(atom low).
xaf_disc_child_flt(Tc) ->
    case (not al_null(xaf_unq_inner(Tc))) of
        true -> nil;
        false -> case (al_at(Tc, 0) =:= atom) of
            true -> case al_truthy(xaf_is_gs_node_p(Tc)) of
                true -> nil;
                false -> al_vec([atom, al_at(Tc, 2)])
            end;
            false -> case (al_at(Tc, 0) =:= list) of
                true -> Its = al_at(Tc, 1),
                case (Its =:= nil orelse Its =:= []) of
                    true -> al_vec(['list-len', 0]);
                    false ->
                        Hd = xaf_item_node(al_car(Its)),
                        case (al_null(xaf_unq_inner(Hd)) andalso
                            al_truthy(xaf_is_sym_node(Hd)) andalso
                            (not al_truthy(xaf_is_gs_node_p(Hd)))) of
                            true -> al_vec([list, xaf_list_len(Its), al_at(Hd, 2)]);
                            false -> al_vec(['list-len', xaf_list_len(Its)])
                        end
                end;
                false -> nil
            end
        end
    end.

%% Evaluate a precomputed O(1) structural child filter (`'atom`, `'list`, or `'list-len`) against a candidate CST child node.
xaf_disc_child_match_p(Flt, Nc) ->
    case (Flt =:= nil orelse Flt =:= []) of
        true -> true;
        false ->
            Fk = al_at(Flt, 0),
            case (Fk =:= atom) of
                true -> ((al_at(Nc, 0) =:= atom) andalso (al_at(Nc, 2) =:= al_at(Flt, 1)));
                false -> case (Fk =:= list) of
                    true -> case (al_at(Nc, 0) =:= list) of
                        true ->
                            begin
                                Its = al_at(Nc, 1),
                                case (is_list(Its) andalso Its =/= []) of
                                    true ->
                                        begin
                                            Hd = xaf_item_node(al_car(Its)),
                                            case al_truthy(xaf_is_sym_node(Hd)) of
                                                true ->
                                                    ((al_at(Hd, 2) =:= al_at(Flt, 2)) andalso (xaf_list_len(Its) =:= al_at(Flt, 1)));
                                                false -> nil
                                            end
                                        end;
                                    false -> nil
                                end
                            end;
                        false -> nil
                    end;
                    false -> ((al_at(Nc, 0) =:= list) andalso (xaf_list_len(al_at(Nc, 1)) =:= al_at(Flt, 1)))
                end
            end
    end.

%% Apply child-1 and child-2 structural pre-filters to reject non-matching macro sites before running the full Tier 2 matcher.
xaf_disc_node_flt_ok(F1, F2, Nd) ->
    Its = al_at(Nd, 1),
    case ((F1 =:= nil orelse F1 =:= []) orelse
        al_truthy(xaf_disc_child_match_p(F1, xaf_item_node(al_car(al_cdr(Its)))))) of
        true ->
            case (F2 =:= nil orelse F2 =:= []) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xaf_disc_child_match_p(F2, xaf_item_node(al_nth(2, Its)))
            end;
        false -> nil
    end.

%% Count non-overlapping Tier 2 foldable matches and exact AST node savings across candidate sites.
xaf_disc_count_matches_loop(Spec, Fsyms, F1, F2, Sites, RemCnt, MinNeed, CurFile, SkipUntil, Cnt, Savings) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> {values, Cnt, Savings};
        false -> case (al_wrap((Cnt + RemCnt)) < MinNeed) of
            true -> {values, 0, 0};
            false -> S = al_car(Sites),
            Fidx = al_at(S, 0),
            InId = al_at(S, 1),
            OutId = al_at(S, 2),
            Nd = al_at(S, 3),
            Bound = al_at(S, 4),
            Fctx = al_at(S, 5),
            Sk = case (Fidx =:= CurFile) of
                true -> SkipUntil;
                false -> -1
            end,
            case ((InId =< Sk) orelse
                (not al_truthy(xaf_disc_node_flt_ok(F1, F2, Nd))) orelse
                al_truthy(xaf_disc_captures_bound_p(Fsyms, Bound))) of
                true ->
                    xaf_disc_count_matches_loop(
                        Spec,
                        Fsyms,
                        F1,
                        F2,
                        al_cdr(Sites),
                        al_wrap((RemCnt - 1)),
                        MinNeed,
                        Fidx,
                        Sk,
                        Cnt,
                        Savings
                    );
                false ->
                    {values, Ok, CallNd, Ncnt} = xaf_try_one_t2_core(Spec, Nd, Bound, Fctx, true, al_at(S, 7), al_at(S, 6), al_at(S, 8)),
                    case al_truthy(Ok) of
                        true ->
                            OldSz = case (al_at(S, 8) > 0) of
                                true -> al_at(S, 8);
                                false -> xaf_ast_node_count(Nd)
                            end,
                            xaf_disc_count_matches_loop(
                                Spec,
                                Fsyms,
                                F1,
                                F2,
                                al_cdr(Sites),
                                al_wrap((RemCnt - 1)),
                                MinNeed,
                                Fidx,
                                OutId,
                                al_wrap((Cnt + 1)),
                                al_wrap((Savings + al_wrap((OldSz - Ncnt))))
                            );
                        false ->
                            xaf_disc_count_matches_loop(
                                Spec,
                                Fsyms,
                                F1,
                                F2,
                                al_cdr(Sites),
                                al_wrap((RemCnt - 1)),
                                MinNeed,
                                Fidx,
                                Sk,
                                Cnt,
                                Savings
                            )
                    end
            end
        end
    end.

%% Build the secondary site-index key (`:A:<atom>` or `:L:<len>:<head>`) from a template's child-1 filter to narrow candidate site lookups.
xaf_disc_tmpl_subkey(Hak, F1) ->
    case (F1 =:= nil orelse F1 =:= []) of
        true -> nil;
        false -> case (al_at(F1, 0) =:= atom) of
            true -> (Hak ++ ":A:" ++ al_at(F1, 1));
            false -> case (al_at(F1, 0) =:= list) of
                true -> (Hak ++ ":L:" ++ al_str(al_at(F1, 1)) ++ ":" ++ al_at(F1, 2));
                false -> nil
            end
        end
    end.

%% Measure true non-overlapping match count and AST savings for a candidate template using the Tier 2 matcher.
xaf_disc_count_matches(Params, Tmpl, SiteIdx, MinNeed) ->
    Hak = xaf_disc_head_arity_key(Tmpl),
    Tits = al_at(Tmpl, 1),
    F1 = case al_pairp(al_cdr(Tits)) of
        true -> xaf_disc_child_flt(xaf_item_node(al_car(al_cdr(Tits))));
        false -> nil
    end,
    Subk = xaf_disc_tmpl_subkey(Hak, F1),
    Ent = maps:get(case (Subk =:= nil orelse Subk =:= []) of
    true -> Hak;
    false -> Subk
end, SiteIdx, nil),
    case ((Ent =:= nil orelse Ent =:= []) orelse
        (al_car(Ent) < MinNeed) orelse
        al_truthy(xaf_has_internal_sym_loop([Tmpl]))) of
        true -> {values, 0, 0};
        false ->
            Tot = al_car(Ent),
            Sites = al_cdr(Ent),
            F1Chk = case (Subk =:= nil orelse Subk =:= []) of
                true -> F1;
                false -> nil
            end,
            F2 = case (al_pairp(al_cdr(Tits)) andalso al_pairp(al_cdr(al_cdr(Tits)))) of
                true -> xaf_disc_child_flt(xaf_item_node(al_nth(2, Tits)));
                false -> nil
            end,
            Fsyms = xaf_disc_tmpl_free_syms(Tmpl, #{}, nil),
            Spec = al_vec(["__xaf_disc_cand__", "__xaf_disc_cand__", Params, Tmpl]),
            xaf_disc_count_matches_loop(Spec, Fsyms, F1Chk, F2, Sites, Tot, MinNeed, -1, -1, 0, 0)
    end.

%% Validate, deduplicate, and score a candidate template by MDL net node gain (`savings - def_overhead`).
xaf_disc_score_template(Params, Tmpl, SiteIdx, MinGain, ScopedP, Seen, Cands) ->
    case (not al_truthy(xaf_disc_validate_cand(Params, Tmpl))) of
        true -> {values, Seen, Cands};
        false ->
            Canon = xaf_disc_canon_str(Tmpl),
            case maps:is_key(Canon, Seen) of
                true -> {values, Seen, Cands};
                false ->
                    Seen2 = al_put(Seen, Canon, true),
                    Arity = xaf_list_len(Params),
                    TmplSz = xaf_ast_node_count(Tmpl),
                    UnitSavings = al_wrap((TmplSz - al_wrap((1 + Arity)))),
                    DefOv = al_wrap((case al_truthy(ScopedP) of
    true -> 5;
    false -> 4
end + al_wrap((Arity + TmplSz)))),
                    case ((not al_truthy(ScopedP)) andalso (UnitSavings =< 0)) of
                        true -> {values, Seen2, Cands};
                        false ->
                            NeedGain = al_wrap((MinGain + DefOv)),
                            MinNeed = case (al_truthy(ScopedP) orelse (NeedGain =< 0)) of
                                true -> 3;
                                false ->
                                    CeilM = al_wrap(al_div(al_wrap((NeedGain + al_wrap((UnitSavings - 1)))), UnitSavings)),
                                    case (CeilM > 3) of
                                        true -> CeilM;
                                        false -> 3
                                    end
                            end,
                            {values, Matches, Savings} = xaf_disc_count_matches(Params, Tmpl, SiteIdx, MinNeed),
                            Gain = al_wrap((case al_truthy(ScopedP) of
    true -> Savings;
    false -> al_wrap((Matches * UnitSavings))
end - DefOv)),
                            case ((Matches >= 3) andalso (Gain >= MinGain)) of
                                true -> {values, Seen2, al_cons(al_vec([Gain, Matches, Arity, TmplSz, Canon, Params, Tmpl]), Cands)};
                                false -> {values, Seen2, Cands}
                            end
                    end
            end
    end.

%% Generalize a family of instances via LGG, collapse pure repeated holes, renumber gensyms, and score the candidate.
xaf_disc_eval_family(Insts, SiteIdx, MinGain, ScopedP, Seen, Cands) ->
    {values, Okl, Tnd, Hcnt} = xaf_disc_lgg_bucket(Insts),
    case (Okl =:= nil orelse Okl =:= []) of
        true -> {values, Seen, Cands};
        false ->
            {values, Okp, Pairs, Captures} = xaf_disc_check_bucket_loop(
                Tnd,
                Insts,
                Hcnt,
                true,
                xaf_disc_init_pure_map(0, Hcnt, #{}),
                nil,
                #{},
                ScopedP
            ),
            case (Okp =:= nil orelse Okp =:= []) of
                true -> {values, Seen, Cands};
                false ->
                    {values, Oka, HToP, Params} = xaf_disc_assign_params_loop(0, Hcnt, Pairs, #{}, 0, nil),
                    case (Oka =:= nil orelse Oka =:= []) of
                        true -> {values, Seen, Cands};
                        false ->
                            {values, Lifted, Binders} = xaf_disc_binder_params(maps:keys(Captures), 0, #{}, nil),
                            Tmpl0 = xaf_disc_fill_holes(Tnd, HToP, Lifted),
                            AllParams = xaf_rev_append(Binders, Params),
                            {values, Tmpl, Gfin} = xaf_disc_renum_gs(Tmpl0, #{}, 0),
                            xaf_disc_score_template(AllParams, Tmpl, SiteIdx, MinGain, ScopedP, Seen, Cands)
                    end
            end
    end.

%% Use at most five evenly spaced seeds, including the endpoints. Each pair
%% proposes a template whose support is checked against all eligible sites.
xaf_disc_sample_seeds(Insts, Last, Pos, Picked, Acc) ->
    case (Picked =:= 5) of
        true -> lists:reverse(Acc);
        false -> case (Pos =:= al_wrap(al_div(al_wrap((Last * Picked)), 4))) of
            true -> xaf_disc_sample_seeds(
                al_cdr(Insts),
                Last,
                al_wrap((Pos + 1)),
                al_wrap((Picked + 1)),
                al_cons(al_car(Insts), Acc)
            );
            false -> xaf_disc_sample_seeds(al_cdr(Insts), Last, al_wrap((Pos + 1)), Picked, Acc)
        end
    end.

%% Propose pairwise higher-order templates between one seed and remaining seeds to overcome noisy buckets.
xaf_disc_eval_seed_pairs(Seed, Rest, SiteIdx, MinGain, Seen, Cands) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> {values, Seen, Cands};
        false ->
            {values, Seen2, Cands2} = xaf_disc_eval_family([Seed, al_car(Rest)], SiteIdx, MinGain, true, Seen, Cands),
            xaf_disc_eval_seed_pairs(Seed, al_cdr(Rest), SiteIdx, MinGain, Seen2, Cands2)
    end.

%% Evaluate all unordered pairs of sampled bucket seeds in higher-order discovery mode.
xaf_disc_eval_seeds(Seeds, SiteIdx, MinGain, Seen, Cands) ->
    case al_null(al_cdr(Seeds)) of
        true -> {values, Seen, Cands};
        false ->
            {values, Seen2, Cands2} = xaf_disc_eval_seed_pairs(al_car(Seeds), al_cdr(Seeds), SiteIdx, MinGain, Seen, Cands),
            xaf_disc_eval_seeds(al_cdr(Seeds), SiteIdx, MinGain, Seen2, Cands2)
    end.

%% Run template generalization and scoring over every skeleton bucket with at least 3 instances.
xaf_disc_eval_buckets(Bkeys, Bmap, SiteIdx, MinGain, ScopedP, Seen, Cands) ->
    case (Bkeys =:= nil orelse Bkeys =:= []) of
        true -> Cands;
        false ->
            Rinsts = maps:get(al_car(Bkeys), Bmap, nil),
            case ((Rinsts =:= nil orelse Rinsts =:= []) orelse
                al_null(al_cdr(Rinsts)) orelse
                al_null(al_cdr(al_cdr(Rinsts)))) of
                true -> xaf_disc_eval_buckets(al_cdr(Bkeys), Bmap, SiteIdx, MinGain, ScopedP, Seen, Cands);
                false ->
                    Insts = lists:reverse(Rinsts),
                    {values, Seen2, Cands2} = xaf_disc_eval_family(Insts, SiteIdx, MinGain, ScopedP, Seen, Cands),
                    case (al_truthy(ScopedP) andalso al_pairp(al_cdr(al_cdr(al_cdr(Insts))))) of
                        true ->
                            Size = xaf_list_len(Insts),
                            Seeds = case (Size =< 5) of
                                true -> Insts;
                                false -> xaf_disc_sample_seeds(Insts, al_wrap((Size - 1)), 0, 0, nil)
                            end,
                            {values, Seen3, Cands3} = xaf_disc_eval_seeds(Seeds, SiteIdx, MinGain, Seen2, Cands2),
                            xaf_disc_eval_buckets(al_cdr(Bkeys), Bmap, SiteIdx, MinGain, ScopedP, Seen3, Cands3);
                        false -> xaf_disc_eval_buckets(al_cdr(Bkeys), Bmap, SiteIdx, MinGain, ScopedP, Seen2, Cands2)
                    end
            end
    end.

%% Total order comparator ranking candidates by MDL gain DESC, match count DESC, then canonical string ASC.
% -spec xaf_disc_cand_better_p(list(), list()) -> boolean().
xaf_disc_cand_better_p(A, B) ->
    Ga = al_at(A, 0),
    Gb = al_at(B, 0),
    case (Ga > Gb) of
        true -> true;
        false -> case (Ga < Gb) of
            true -> nil;
            false -> Ma = al_at(A, 1),
            Mb = al_at(B, 1),
            case (Ma > Mb) of
                true -> true;
                false -> case (Ma < Mb) of
                    true -> nil;
                    false -> (xaf_disc_str_cmp(al_at(A, 4), al_at(B, 4)) < 0)
                end
            end
        end
    end.

%% Split a list into two alternating halves for deterministic merge sort.
% -spec xaf_disc_split_loop(list(A), list(A), list(A), boolean()) -> any().
xaf_disc_split_loop(Xs, Left, Right, Toggle) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, Left, Right};
        false -> case al_truthy(Toggle) of
            true -> xaf_disc_split_loop(al_cdr(Xs), al_cons(al_car(Xs), Left), Right, nil);
            false -> xaf_disc_split_loop(al_cdr(Xs), Left, al_cons(al_car(Xs), Right), true)
        end
    end.

%% Merge two sorted lists under a checked binary comparator.
% -spec xaf_disc_merge_loop(list(A), list(A), xaf_cmp(A), list(A)) -> list(A).
xaf_disc_merge_loop(Xs, Ys, Cmp, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xaf_rev_append(Acc, Ys);
        false -> case (Ys =:= nil orelse Ys =:= []) of
            true -> xaf_rev_append(Acc, Xs);
            false -> case al_truthy(Cmp(al_car(Xs), al_car(Ys))) of
                true -> xaf_disc_merge_loop(al_cdr(Xs), Ys, Cmp, al_cons(al_car(Xs), Acc));
                false -> xaf_disc_merge_loop(Xs, al_cdr(Ys), Cmp, al_cons(al_car(Ys), Acc))
            end
        end
    end.

%% Generic deterministic merge sort parameterized by a checked binary comparator.
% -spec xaf_disc_merge_sort(list(A), xaf_cmp(A)) -> list(A).
xaf_disc_merge_sort(Xs, Cmp) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> Xs;
        false ->
            {values, L, R} = xaf_disc_split_loop(Xs, nil, nil, true),
            xaf_disc_merge_loop(xaf_disc_merge_sort(L, Cmp), xaf_disc_merge_sort(R, Cmp), Cmp, nil)
    end.

%% Deterministically merge-sort discovered macro candidates.
% -spec xaf_disc_sort_cands(list(list())) -> list(list()).
xaf_disc_sort_cands(Xs) ->
    xaf_disc_merge_sort(Xs, fun xaf_disc_cand_better_p/2).

%% Take the top-N highest-ranked items from a list.
% -spec xaf_disc_take_loop(list(A), integer(), list(A)) -> list(A).
xaf_disc_take_loop(Xs, N, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (N =< 0)) of
        true -> lists:reverse(Acc);
        false -> xaf_disc_take_loop(al_cdr(Xs), al_wrap((N - 1)), al_cons(al_car(Xs), Acc))
    end.

%% Format a macro parameter list as space-separated names.
% -spec xaf_disc_join_params(xaf_strlist(), xaf_strlist()) -> string().
xaf_disc_join_params(Params, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Acc2 = case (Acc =:= nil orelse Acc =:= []) of
                true -> [al_car(Params)];
                false -> [al_car(Params) | al_cons(" ", Acc)]
            end,
            xaf_disc_join_params(al_cdr(Params), Acc2)
    end.

%% Allocate the next `<prefix><idx>` macro name unused anywhere in the input files.
% -spec xaf_disc_next_free_name(string(), integer(), xaf_strset()) -> any().
xaf_disc_next_free_name(Prefix, Idx, Used) ->
    Cand = (Prefix ++ al_str(Idx)),
    Low = string:lowercase(Cand),
    case maps:is_key(Low, Used) of
        true -> xaf_disc_next_free_name(Prefix, al_wrap((Idx + 1)), Used);
        false -> {values, Cand, al_wrap((Idx + 1)), al_put(Used, Low, true)}
    end.

%% Pretty-print ranked macro candidates as ready-to-paste `(defmacro ...)` blocks with MDL stats.
xaf_disc_format_cands(Cands, Prefix, Rank, NameIdx, Used, Acc) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            C = al_car(Cands),
            Gain = al_at(C, 0),
            Matches = al_at(C, 1),
            Arity = al_at(C, 2),
            TmplSz = al_at(C, 3),
            Params = al_at(C, 5),
            Tmpl = al_at(C, 6),
            {values, Mname, NextIdx, Used2} = xaf_disc_next_free_name(Prefix, NameIdx, Used),
            Pstr = xaf_disc_join_params(Params, nil),
            QqNd = al_vec([quote, "`", xaf_mk_item(nil, Tmpl, ""), -1, -1, -1]),
            BodyS = xaf_emit_node("", QqNd, 2),
            Block = ("\n\n;; [" ++ al_str(Rank) ++ "] gain=" ++ al_str(Gain) ++ " matches=" ++ al_str(Matches) ++ " arity=" ++ al_str(Arity) ++ " tmpl_nodes=" ++ al_str(TmplSz) ++ "\n(defmacro " ++ Mname ++ " (" ++ Pstr ++ ")\n  " ++ BodyS ++ ")"),
            xaf_disc_format_cands(
                al_cdr(Cands),
                Prefix,
                al_wrap((Rank + 1)),
                NextIdx,
                Used2,
                al_cons(Block, Acc)
            )
    end.

%% End-to-end macro discovery pipeline over `(path . src)` pairs returning formatted `defmacro` suggestions.
% -spec xaf_discover_sources(list({string(), string()}), list()) -> any().
xaf_discover_sources(SrcPairs, Dcfg) ->
    Prefix = al_vec_get_or(Dcfg, 1, "auto-mac-"),
    MinGain = al_vec_get_or(Dcfg, 2, 25),
    MaxCnt = al_vec_get_or(Dcfg, 3, 15),
    ScopedP = al_vec_get_or(Dcfg, 4, nil),
    case (not al_truthy(xaf_disc_valid_prefix_p(Prefix))) of
        true -> {values, nil, ("alien-fmt: invalid --discover-prefix: " ++ Prefix), nil};
        false ->
            {values, Ok, Sites, Used} = xaf_disc_parse_all_files(SrcPairs, 0, nil, #{}),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, Sites, nil};
                false ->
                    {values, SiteIdx, Bmap, Bkeys} = xaf_disc_index_sites(Sites, ScopedP, #{}, #{}, nil),
                    RawCands = xaf_disc_eval_buckets(Bkeys, Bmap, SiteIdx, MinGain, ScopedP, #{}, nil),
                    Sorted = xaf_disc_sort_cands(RawCands),
                    Top = xaf_disc_take_loop(Sorted, MaxCnt, nil),
                    Mode = case al_truthy(ScopedP) of
                        true -> "--discover-higher-order";
                        false -> "--discover-macros"
                    end,
                    Hdr = (";; alien-fmt " ++ Mode ++ ": " ++ al_str(xaf_list_len(Top)) ++ " candidate(s) (files=" ++ al_str(xaf_list_len(SrcPairs)) ++ " min_gain=" ++ al_str(MinGain) ++ " max=" ++ al_str(MaxCnt) ++ ")"),
                    Out = (Hdr ++ xaf_disc_format_cands(Top, Prefix, 1, 1, Used, nil)),
                    {values, true, Out, Top}
            end
    end.

%% Read all input file paths into `(path . content)` pairs for multi-file macro discovery, failing cleanly on I/O errors.
% !caps: (!fs-ro !try)
% -spec xaf_disc_read_files(xaf_strlist(), list({string(), string()})) -> any().
xaf_disc_read_files(Files, Acc) ->
    case (Files =:= nil orelse Files =:= []) of
        true -> {values, true, lists:reverse(Acc)};
        false ->
            Path = al_car(Files),
            {values, Rok, Src} = xaf_read_source_safe(Path),
            case (Rok =:= nil orelse Rok =:= []) of
                true -> {values, nil, Src};
                false -> xaf_disc_read_files(al_cdr(Files), al_cons(al_cons(Path, Src), Acc))
            end
    end.

%% CLI runner for `--discover-macros` / `--discover-higher-order` that reads files and prints candidates.
% !caps: (!io !fs-ro !try)
% -spec xaf_discover_files(xaf_strlist(), list()) -> integer().
xaf_discover_files(Files, Dcfg) ->
    {values, Rok, SrcPairs} = xaf_disc_read_files(Files, nil),
    case (Rok =:= nil orelse Rok =:= []) of
        true ->
            print_err(("alien-fmt: " ++ SrcPairs)),
            1;
        false ->
            {values, Ok, Out, Top} = xaf_discover_sources(SrcPairs, Dcfg),
            case (Ok =:= nil orelse Ok =:= []) of
                true ->
                    print_err(Out),
                    1;
                false ->
                    print(Out),
                    0
            end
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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

