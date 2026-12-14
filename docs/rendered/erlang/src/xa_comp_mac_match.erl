% [Alien pure view (erlang) | 162 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_mac_mk_progn/1, xa_mac_mk_and_loop/2, xa_mac_mk_and/1, xa_mac_has_true_p/1, xa_mac_mk_or_loop/2, xa_mac_mk_or/1, xa_mac_desugar_list_loop/2, xa_mac_desugar_list/1, xa_mac_pat_is_var_p/1, xa_mac_pat_has_vars_loop/1, xa_mac_pat_has_vars_p/1, xa_mac_pt_vec_items/4, xa_mac_pt_or_items/3, xa_mac_pt_quote/3, xa_mac_pt_eval/6, xa_mac_pt_compound/7, xa_mac_pt_compound_sym/7, xa_mac_pt_cont/5, xa_mac_pb_push_vec/4, xa_mac_adt_fld_proj/4, xa_mac_mfld_hint/5, xa_mac_ty_opaque_p/2, xa_mac_ty_subst_eval/4, xa_mac_ty_subst_cont/4, xa_mac_mvty_note/3, xa_mac_pb_push_adt/6, xa_mac_pb_loop/5, xa_mac_pb_compound/8, xa_mac_pb_compound_sym/8, xa_mac_bind_simple/6, xa_mac_norm_top_else/1, xa_mac_split_match_clause/1, xa_mac_avl_subset_p/2, xa_mac_avl_set_eq_p/2, xa_mac_pat_var_sym_p/3, xa_mac_pat_flat_vars_loop/4, xa_mac_avl_vals_collect/3, xa_mac_avl_vals_stk/2, xa_mac_collect_ors_loop/2, xa_mac_check_or_alts_loop/4, xa_mac_check_one_or/3, xa_mac_check_or_list_loop/3, xa_mac_check_or_vars_pat/3, xa_mac_pat_has_or_vars_loop/3, xa_mac_pat_has_or_vars_p/3, xa_mac_pat_plug_or_alts/3, xa_mac_pat_plug_ctx/2, xa_mac_pat_find_or/3, xa_mac_pat_find_or_cont/3, xa_mac_pat_dist_ors/3, xa_mac_strs_to_syms/2, xa_mac_mk_nils/2, xa_mac_vec_pack_bnds/4, xa_mac_or_vals_loop/7, xa_mac_adt_or_tests/5, xa_mac_or_mv_slots/4, xa_mac_or_selected_arm/6, xa_mac_or_bind_once/11, xa_mac_pat_bind/6, xa_mac_match_clause_one/9, xa_mac_match_scls_loop/6, xa_mac_split_all_clauses/2, xa_mac_proper_list_p/1, xa_mac_adt_detect_pat/2, xa_mac_adt_detect/2, xa_mac_has_any_adt_pat/2, xa_mac_has_any_adt_p/2, xa_mac_has_any_adt_recv/2, xa_mac_adt_pat_in_list_p/2, xa_mac_adt_simple_fields_p/2, xa_mac_adt_norm_scls/2, xa_mac_adt_build_bnds/6, xa_mac_mat_is_wild_p/2, xa_mac_mat_row_wild_p/2, xa_mac_mat_any_wild_row_p/2, xa_mac_mat_mk_wilds/2, xa_mac_mat_replace_col/4, xa_mac_mat_flat_ors/2, xa_mac_mat_expand_col_alts/4, xa_mac_mat_expand_col_rows/3, xa_mac_mat_col_has_nonwild_p/3, xa_mac_mat_find_col/4, xa_mac_fn_tparam_p/2, xa_mac_mat_resolve/2, xa_mac_mat_targ_for/4, xa_mac_mat_subst_eval/4, xa_mac_mat_subst_cont/4, xa_mac_mat_field_domains/5, xa_mac_mat_spec_rows/6, xa_mac_mat_push_vmeta/8, xa_mac_mat_exhaust_loop/2, xa_mac_adt_ung_vrows/3, xa_mac_adt_ung_subs_rows/2, xa_mac_scrut_rawt/2, xa_mac_scrut_targs/3, xa_mac_adt_check_exhaust/6, xa_mac_adt_or_check2/9, xa_mac_adt_validate_scls/8, xa_mac_adt_pat_has_wild_loop/2, xa_mac_adt_split_wilds/3, xa_mac_adt_collect_sub_or/6, xa_mac_adt_collect_subs/3, xa_mac_adt_fields_eval/6, xa_mac_adt_fields_push/6, xa_mac_adt_fields_bnds/4, xa_mac_adt_fields_has_or_vars_p/2, xa_mac_adt_sub_one_flat/8, xa_mac_adt_sub_or_vals/6, xa_mac_adt_sub_disj_args/2, xa_mac_adt_sub_one/8, xa_mac_count_nodes_spine/4, xa_mac_count_nodes_lim/3, xa_mac_sbx_chk/2, xa_mac_adt_subchain_loop/5, xa_mac_adt_build_arms/7, xa_mac_pat_dup_push_or/5, xa_mac_pat_dup_loop/8, xa_mac_check_clause_dups/3, xa_mac_adt_or_multi_p/2, xa_mac_adt_needs_sequential_or_p/2, xa_mac_count_sym_loop/3, xa_mac_subst_sym_eval/4, xa_mac_subst_sym_cont/4, xa_mac_expand_match/4, xa_mac_expand_match_base/4, xa_mac_rw_list/4, xa_mac_rw_clauses/4, xa_mac_rw_bnd_type_in/2, xa_mac_rw_bnd_unique_in/2, xa_mac_rw_let/5, xa_mac_rw_cond/5, xa_mac_parse_recv_raw/4, xa_mac_recv_to_clauses_loop/2, xa_mac_recv_to_clauses/1, xa_mac_adt_detect_recv/2, xa_mac_recv_split_after/2, xa_mac_recv_stash_expr/2, xa_mac_recv_guard_wrap/3, xa_mac_recv_has_guard_p/1, xa_mac_recv_pvars/3, xa_mac_recv_gen_caps/3, xa_mac_recv_cap_setqs/3, xa_mac_recv_acc_capbnds/2, xa_mac_recv_zip_bnds/3, xa_mac_recv_rebind_body/3, xa_mac_recv_build_dispatch_loop/3, xa_mac_recv_build_dispatch/4, xa_mac_recv_clauses_loop/10, xa_mac_recv_drain_exprs/8, xa_mac_expand_recv_match/3, xa_mac_par_validate_bnds/2, xa_mac_par_build_thunks/4, xa_mac_par_build_extracts/5, xa_mac_rw_par_let/4, xa_mac_rw_future/4, xa_mac_thread_bad_head_p/1, xa_chk_shape_thread_steps/1, xa_mac_thread_apply/2, xa_mac_thread_build/3, xa_mac_rw_thread/4, xa_mac_rw_clauses_mode/5]).

%% Wraps multiple forms in `progn`, returning `nil` or the single form directly when no wrapper is needed.
xa_mac_mk_progn(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Xs)) of
            true -> al_car(Xs);
            false -> al_cons(progn, Xs)
        end
    end.

%% Right-folds a reversed list of test expressions into nested binary `(and ...)` forms.
xa_mac_mk_and_loop(Rxs, Acc) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Acc;
        false -> xa_mac_mk_and_loop(al_cdr(Rxs), ['and', al_car(Rxs), Acc])
    end.

%% Conjoins pattern test expressions into nested `and` forms (`t` when empty).
xa_mac_mk_and(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_null(al_cdr(Xs)) of
            true -> al_car(Xs);
            false -> Rxs = lists:reverse(Xs),
            xa_mac_mk_and_loop(al_cdr(Rxs), al_car(Rxs))
        end
    end.

%% Checks whether any disjunct is constant `t` so `xa-mac-mk-or` can collapse the whole disjunction to `t`.
xa_mac_has_true_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= true) of
            true -> true;
            false -> xa_mac_has_true_p(al_cdr(Xs))
        end
    end.

%% Right-folds a reversed list of test expressions into nested binary `(or ...)` forms.
xa_mac_mk_or_loop(Rxs, Acc) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Acc;
        false -> xa_mac_mk_or_loop(al_cdr(Rxs), ['or', al_car(Rxs), Acc])
    end.

%% Disjoins pattern test expressions into nested `or` forms, collapsing to `t` if any branch is trivially true.
xa_mac_mk_or(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_mac_has_true_p(Xs)) of
            true -> true;
            false -> case al_null(al_cdr(Xs)) of
                true -> al_car(Xs);
                false -> Rxs = lists:reverse(Xs),
                xa_mac_mk_or_loop(al_cdr(Rxs), al_car(Rxs))
            end
        end
    end.

%% Right-folds reversed `(list ...)` pattern elements into nested `(cons ... nil)` patterns.
xa_mac_desugar_list_loop(Rpats, Acc) ->
    case (Rpats =:= nil orelse Rpats =:= []) of
        true -> Acc;
        false -> xa_mac_desugar_list_loop(al_cdr(Rpats), [cons, al_car(Rpats), Acc])
    end.

%% Lowers a `(list p1 ... pn)` match pattern into nested `cons` patterns.
xa_mac_desugar_list(Pats) ->
    xa_mac_desugar_list_loop(lists:reverse(Pats), nil).

%% Tests whether a pattern atom is a binding variable (excluding wildcard `_` and literals `nil`, `t`); `else`
%% binds like any name, only a bare top-level `else` clause head is a catch-all (`xa-mac-norm-top-else`).
xa_mac_pat_is_var_p(Pat) ->
    case al_null(is_atom(Pat)) of
        true -> nil;
        false ->
            Nm = string:lowercase(al_str(Pat)),
            ((not (Nm =:= "_")) andalso (not (Nm =:= "nil")) andalso (not (Nm =:= "t")))
    end.

%% Explicit-stack walk testing whether a pattern contains any binding variables outside quoted literals.
xa_mac_pat_has_vars_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            P = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_truthy(xa_mac_pat_is_var_p(P)) of
                true -> true;
                false -> case al_null((is_list(P) andalso P =/= [])) of
                    true -> xa_mac_pat_has_vars_loop(Rem);
                    false -> Hd = al_car(P),
                    case (is_atom(Hd) andalso
                        ((string:lowercase(al_str(Hd)) =:= "quote") orelse (al_str(Hd) =:= "__xa_vec_lit"))) of
                        true -> xa_mac_pat_has_vars_loop(Rem);
                        false -> xa_mac_pat_has_vars_loop(xa_rev_prepend(al_cdr(P), Rem))
                    end
                end
            end
    end.

%% Predicate reporting whether a match pattern binds at least one variable.
xa_mac_pat_has_vars_p(Pat) ->
    xa_mac_pat_has_vars_loop([Pat]).

%% The user-form preflight reserves __xa_ binders before match expansion.
%% Generated tests and projections can therefore call __xa_b_ aliases directly.
%% Pairs each vector, struct, or ADT subpattern with its `__xa_b_vec-ref` projection expression.
xa_mac_pt_vec_items(Args, Vs, Idx, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_mac_pt_vec_items(
                al_cdr(Args),
                Vs,
                (Idx + 1),
                al_cons([al_car(Args) | ['__xa_b_vec-ref', Vs, Idx]], Acc)
            )
    end.

%% Pairs every alternative of an `or`-pattern with the same scrutinee symbol for test compilation.
xa_mac_pt_or_items(Args, Vs, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_mac_pt_or_items(al_cdr(Args), Vs, al_cons(al_cons(al_car(Args), Vs), Acc))
    end.

%% Emits the tightest equality test (`__xa_b_null`, `__xa_b_eq` for symbols/fixnums, else `__xa_b_equal`)
%% for a quote pattern.
xa_mac_pt_quote(Pat, Qv, Vexpr) ->
    case (Qv =:= nil orelse Qv =:= []) of
        true -> ['__xa_b_null', Vexpr];
        false -> case (is_atom(Qv) orelse (is_number(Qv) andalso al_truthy(xa_fixnum_fits(Qv)))) of
            true -> ['__xa_b_eq', Vexpr, Pat];
            false -> ['__xa_b_equal', Vexpr, Pat]
        end
    end.

%% Explicit-stack continuation compiler lowering a `match` pattern to a boolean predicate over a scrutinee.
xa_mac_pt_eval(Pat, Vexpr, AllowAdt, Kstk, Stbl, Gid) ->
    case (Pat =:= nil orelse Pat =:= []) of
        true -> xa_mac_pt_cont(['__xa_b_null', Vexpr], AllowAdt, Kstk, Stbl, Gid);
        false -> case (Pat =:= true) of
            true -> xa_mac_pt_cont(['__xa_b_eq', Vexpr, [quote, true]], AllowAdt, Kstk, Stbl, Gid);
            false -> case is_number(Pat) of
                true -> case al_truthy(xa_fixnum_fits(Pat)) of
                    true -> xa_mac_pt_cont(['__xa_b_eq', Vexpr, Pat], AllowAdt, Kstk, Stbl, Gid);
                    false -> xa_mac_pt_cont(['__xa_b_equal', Vexpr, Pat], AllowAdt, Kstk, Stbl, Gid)
                end;
                false -> case is_list(Pat) of
                    true -> xa_mac_pt_cont(['__xa_b_equal', Vexpr, Pat], AllowAdt, Kstk, Stbl, Gid);
                    false -> case is_atom(Pat) of
                        true -> Nm = string:lowercase(al_str(Pat)),
                        case (Nm =:= "nil") of
                            true -> xa_mac_pt_cont(['__xa_b_null', Vexpr], AllowAdt, Kstk, Stbl, Gid);
                            false -> case (Nm =:= "t") of
                                true -> xa_mac_pt_cont(['__xa_b_eq', Vexpr, [quote, true]], AllowAdt, Kstk, Stbl, Gid);
                                false -> Vhit = case al_truthy(AllowAdt) of
                                    true -> xa_avl_get(("__data_var:" ++ Nm), Stbl);
                                    false -> nil
                                end,
                                case (Vhit =:= nil orelse Vhit =:= []) of
                                    true -> xa_mac_pt_cont(true, AllowAdt, Kstk, Stbl, Gid);
                                    false ->
                                        Vrec = al_cdr(Vhit),
                                        Nf = xa_list_len(al_nth(3, Vrec)),
                                        case (not (Nf =:= 0)) of
                                            true -> error(("Match error: variant " ++ (Nm ++ (" expects " ++ (al_str(Nf) ++ " fields, got 0")))));
                                            false ->
                                                Tagk = al_nth(2, Vrec),
                                                case is_atom(Vexpr) of
                                                    true ->
                                                        xa_mac_pt_cont(
                                                            [
                                                                'and',
                                                                ['__xa_b_vecp', Vexpr],
                                                                [
                                                                    'and',
                                                                    ['__xa_b_fx=', ['__xa_b_vec-len', Vexpr], 1],
                                                                    ['__xa_b_eq', ['__xa_b_vec-ref', Vexpr, 0], Tagk]
                                                                ]
                                                            ],
                                                            AllowAdt,
                                                            Kstk,
                                                            Stbl,
                                                            Gid
                                                        );
                                                    false ->
                                                        Gp = xa_mac_gensym(Gid),
                                                        Vs = al_car(Gp),
                                                        Gid1 = al_cdr(Gp),
                                                        Hdr = [
                                                            'and',
                                                            ['__xa_b_vecp', Vs],
                                                            ['and', ['__xa_b_fx=', ['__xa_b_vec-len', Vs], 1], ['__xa_b_eq', ['__xa_b_vec-ref', Vs, 0], Tagk]]
                                                        ],
                                                        xa_mac_pt_cont(Hdr, AllowAdt, al_cons([2, Vs, Vexpr], Kstk), Stbl, Gid1)
                                                end
                                        end
                                end
                            end
                        end;
                        false -> case al_null((is_list(Pat) andalso Pat =/= [])) of
                            true -> xa_mac_pt_cont(['__xa_b_equal', Vexpr, Pat], AllowAdt, Kstk, Stbl, Gid);
                            false -> Hd = al_car(Pat),
                            Args = al_cdr(Pat),
                            case al_null(is_atom(Hd)) of
                                true -> error("match: invalid pattern");
                                false ->
                                    Hn = string:lowercase(al_str(Hd)),
                                    case (Hn =:= "quote") of
                                        true -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                                            true -> xa_mac_pt_cont(xa_mac_pt_quote(Pat, al_car(Args), Vexpr), AllowAdt, Kstk, Stbl, Gid);
                                            false -> error("Match error: quote pattern expects 1 argument")
                                        end;
                                        false -> case (Hn =:= "__xa_vec_lit") of
                                            true -> xa_mac_pt_cont(['__xa_b_equal', Vexpr, Pat], AllowAdt, Kstk, Stbl, Gid);
                                            false -> case (Hn =:= "list") of
                                                true -> xa_mac_pt_eval(xa_mac_desugar_list(Args), Vexpr, AllowAdt, Kstk, Stbl, Gid);
                                                false -> xa_mac_pt_compound(Hn, Args, Vexpr, AllowAdt, Kstk, Stbl, Gid)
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

%% Hoists a non-symbol scrutinee into a fresh gensym before compiling compound pattern tests so it evaluates once.
xa_mac_pt_compound(Hn, Args, Vexpr, AllowAdt, Kstk, Stbl, Gid) ->
    case is_atom(Vexpr) of
        true -> xa_mac_pt_compound_sym(Hn, Args, Vexpr, AllowAdt, Kstk, Stbl, Gid);
        false ->
            Gp = xa_mac_gensym(Gid),
            Vs = al_car(Gp),
            Gid1 = al_cdr(Gp),
            xa_mac_pt_compound_sym(Hn, Args, Vs, AllowAdt, al_cons([2, Vs, Vexpr], Kstk), Stbl, Gid1)
    end.

%% Compiles structural predicates for `cons`, `vec`, `or`, struct, and ADT variant patterns with arity checking.
xa_mac_pt_compound_sym(Hn, Args, Vs, AllowAdt, Kstk, Stbl, Gid) ->
    case (Hn =:= "cons") of
        true -> case (not (xa_list_len(Args) =:= 2)) of
            true -> error("match: cons pattern expects 2 args");
            false ->
                P1 = al_car(Args),
                P2 = al_nth(1, Args),
                Fr = [0, [['__xa_b_pairp', Vs]], [[P2 | ['__xa_b_cdr', Vs]]]],
                xa_mac_pt_eval(P1, ['__xa_b_car', Vs], AllowAdt, al_cons(Fr, Kstk), Stbl, Gid)
        end;
        false -> case (Hn =:= "vec") of
            true -> K = xa_list_len(Args),
            Hdr = ['and', ['__xa_b_vecp', Vs], ['__xa_b_fx=', ['__xa_b_vec-len', Vs], K]],
            case (Args =:= nil orelse Args =:= []) of
                true -> xa_mac_pt_cont(Hdr, AllowAdt, Kstk, Stbl, Gid);
                false ->
                    Items = xa_mac_pt_vec_items(Args, Vs, 0, nil),
                    Fr_1 = [0, [Hdr], al_cdr(Items)],
                    xa_mac_pt_eval(
                        al_car(al_car(Items)),
                        al_cdr(al_car(Items)),
                        AllowAdt,
                        al_cons(Fr_1, Kstk),
                        Stbl,
                        Gid
                    )
            end;
            false -> case (Hn =:= "or") of
                true -> case (Args =:= nil orelse Args =:= []) of
                    true -> xa_mac_pt_cont(nil, AllowAdt, Kstk, Stbl, Gid);
                    false ->
                        Items_1 = xa_mac_pt_or_items(Args, Vs, nil),
                        Fr_2 = [1, nil, al_cdr(Items_1)],
                        xa_mac_pt_eval(
                            al_car(al_car(Items_1)),
                            al_cdr(al_car(Items_1)),
                            AllowAdt,
                            al_cons(Fr_2, Kstk),
                            Stbl,
                            Gid
                        )
                end;
                false -> Shit = xa_avl_get(string:lowercase(Hn), Stbl),
                case (Shit =:= nil orelse Shit =:= []) of
                    true ->
                        Vhit = xa_avl_get(("__data_var:" ++ string:lowercase(Hn)), Stbl),
                        case (Vhit =:= nil orelse Vhit =:= []) of
                            true -> error(("match: unknown pattern head: " ++ Hn));
                            false ->
                                Vrec = al_cdr(Vhit),
                                Tagk = al_nth(2, Vrec),
                                Nf = xa_list_len(al_nth(3, Vrec)),
                                case (not (xa_list_len(Args) =:= Nf)) of
                                    true -> error(("Match error: variant " ++ (string:lowercase(Hn) ++ (" expects " ++ (al_str(Nf) ++ (" fields, got " ++ al_str(xa_list_len(Args))))))));
                                    false ->
                                        Hdr_1 = [
                                            'and',
                                            ['__xa_plain_vec_p', Vs],
                                            [
                                                'and',
                                                ['__xa_b_fx=', ['__xa_b_vec-len', Vs], (Nf + 1)],
                                                ['__xa_b_eq', ['__xa_b_vec-ref', Vs, 0], Tagk]
                                            ]
                                        ],
                                        case (Args =:= nil orelse Args =:= []) of
                                            true -> xa_mac_pt_cont(Hdr_1, AllowAdt, Kstk, Stbl, Gid);
                                            false ->
                                                Items_2 = xa_mac_pt_vec_items(Args, Vs, 1, nil),
                                                Fr_3 = [0, [Hdr_1], al_cdr(Items_2)],
                                                xa_mac_pt_eval(
                                                    al_car(al_car(Items_2)),
                                                    al_cdr(al_car(Items_2)),
                                                    AllowAdt,
                                                    al_cons(Fr_3, Kstk),
                                                    Stbl,
                                                    Gid
                                                )
                                        end
                                end
                        end;
                    false ->
                        Tag = al_car(al_cdr(Shit)),
                        Nf_1 = al_cdr(al_cdr(Shit)),
                        Rhit = xa_avl_get(("__struct_raw:" ++ string:lowercase(Hn)), Stbl),
                        Rk = case (Rhit =:= nil orelse Rhit =:= []) of
                            true -> nil;
                            false -> al_cdr(Rhit)
                        end,
                        case (not (xa_list_len(Args) =:= Nf_1)) of
                            true -> error(("match: wrong arity for struct " ++ Hn));
                            false ->
                                Hdr_2 = case (Rk =:= f64) of
                                    true -> ['__xa_raw_f64_struct_p', Vs, Nf_1, [quote, Tag]];
                                    false -> case (Rk =:= i64) of
                                        true -> ['__xa_raw_i64_struct_p', Vs, Nf_1, [quote, Tag]];
                                        false -> [
                                            'and',
                                            ['__xa_plain_vec_p', Vs],
                                            [
                                                'and',
                                                ['__xa_b_fx=', ['__xa_b_vec-len', Vs], (Nf_1 + 1)],
                                                ['__xa_b_eq', ['__xa_b_vec-ref', Vs, 0], [quote, Tag]]
                                            ]
                                        ]
                                    end
                                end,
                                case (Args =:= nil orelse Args =:= []) of
                                    true -> xa_mac_pt_cont(Hdr_2, AllowAdt, Kstk, Stbl, Gid);
                                    false ->
                                        Items_3 = xa_mac_pt_vec_items(Args, Vs, 1, nil),
                                        Fr_4 = [0, [Hdr_2], al_cdr(Items_3)],
                                        xa_mac_pt_eval(
                                            al_car(al_car(Items_3)),
                                            al_cdr(al_car(Items_3)),
                                            AllowAdt,
                                            al_cons(Fr_4, Kstk),
                                            Stbl,
                                            Gid
                                        )
                                end
                        end
                end
            end
        end
    end.

%% Continuation handler for `xa-mac-pt-eval` combining tests with `and`, `or`, or hoisted scrutinee `let` bindings.
xa_mac_pt_cont(Val, AllowAdt, Kstk, Stbl, Gid) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> al_cons(Val, Gid);
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> Done = al_nth(1, Fr),
                Todo = al_nth(2, Fr),
                Ndone = case (Val =:= true) of
                    true -> Done;
                    false -> al_cons(Val, Done)
                end,
                case (Todo =:= nil orelse Todo =:= []) of
                    true -> xa_mac_pt_cont(xa_mac_mk_and(lists:reverse(Ndone)), AllowAdt, Rem, Stbl, Gid);
                    false ->
                        Nxt = al_car(Todo),
                        xa_mac_pt_eval(
                            al_car(Nxt),
                            al_cdr(Nxt),
                            AllowAdt,
                            al_cons([0, Ndone, al_cdr(Todo)], Rem),
                            Stbl,
                            Gid
                        )
                end;
                false -> case (Kind =:= 1) of
                    true -> Done_1 = al_nth(1, Fr),
                    Todo_1 = al_nth(2, Fr),
                    Ndone_1 = al_cons(Val, Done_1),
                    case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                        true -> xa_mac_pt_cont(xa_mac_mk_or(lists:reverse(Ndone_1)), AllowAdt, Rem, Stbl, Gid);
                        false ->
                            Nxt_1 = al_car(Todo_1),
                            xa_mac_pt_eval(
                                al_car(Nxt_1),
                                al_cdr(Nxt_1),
                                AllowAdt,
                                al_cons([1, Ndone_1, al_cdr(Todo_1)], Rem),
                                Stbl,
                                Gid
                            )
                    end;
                    false -> Vs = al_nth(1, Fr),
                    Vexpr = al_nth(2, Fr),
                    Wrapped = case (Val =:= true) of
                        true -> true;
                        false -> ['let', [[Vs, Vexpr]], Val]
                    end,
                    xa_mac_pt_cont(Wrapped, AllowAdt, Rem, Stbl, Gid)
                end
            end
    end.

%% Pushes variable-bearing vector/struct/variant subpatterns onto the binding worklist with `__xa_b_vec-ref`
%% projections.
xa_mac_pb_push_vec(Pats, Vs, Idx, Stk) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> Stk;
        false ->
            P = al_car(Pats),
            Nstk = case al_truthy(xa_mac_pat_has_vars_p(P)) of
                true -> al_cons([P | ['__xa_b_vec-ref', Vs, Idx]], Stk);
                false -> Stk
            end,
            xa_mac_pb_push_vec(al_cdr(Pats), Vs, (Idx - 1), Nstk)
    end.

%% Field read of slot `idx` (1-based) of a matched ADT variant `vname` held in `vs`. A field with a declared type
%% reads through a 4-slot `(__xa_uniq nil read nil (quote (accessor type)))` marker: `xa-gtyp-eval-uniq` types the
%% binder exactly like the accessor call `(<variant>-<field> vs)`, and the annotation strip drops it before codegen.
xa_mac_adt_fld_proj(Vs, Idx, Vname, Stbl) ->
    Proj = ['__xa_b_vec-ref', Vs, Idx],
    Vrec = case ((Vname =:= nil orelse Vname =:= []) orelse al_null(is_atom(Vs))) of
        true -> nil;
        false -> xa_sb_get_val(("__data_var:" ++ Vname), Stbl)
    end,
    Fnm = case (Vrec =:= nil orelse Vrec =:= []) of
        true -> nil;
        false -> xa_nth_safe((Idx - 1), al_nth(3, Vrec))
    end,
    Drec = case (Fnm =:= nil orelse Fnm =:= []) of
        true -> nil;
        false -> xa_sb_get_val(("__data_type:" ++ al_nth(0, Vrec)), Stbl)
    end,
    Raws = case (Drec =:= nil orelse Drec =:= []) of
        true -> nil;
        false -> al_cdr(assoc(Vname, al_nth(5, Drec)))
    end,
    Rawt = case (is_list(Raws) andalso Raws =/= []) of
        true -> xa_nth_safe((Idx - 1), Raws);
        false -> 0
    end,
    case ((Fnm =:= nil orelse Fnm =:= []) orelse (Rawt =:= nil orelse Rawt =:= []) orelse (Rawt =:= 0)) of
        true -> Proj;
        false ->
            Acc = al_sym((Vname ++ ("-" ++ string:lowercase(al_str(Fnm))))),
            Hint = case al_null(al_nth(4, Drec)) of
                true -> nil;
                false -> xa_mac_mfld_hint(Rawt, al_nth(0, Vrec), al_nth(4, Drec), Vs, Stbl)
            end,
            [
                '__xa_uniq',
                nil,
                Proj,
                nil,
                [
                    quote,
                    case (Hint =:= nil orelse Hint =:= []) of
                        true -> [Acc, al_nth(0, Vrec)];
                        false -> [Acc, al_nth(0, Vrec), Hint]
                    end
                ]
            ]
    end.

%% Instantiated raw field type of a generic ADT's field for the legacy mono pass, which cannot instantiate generic
%% accessors: the ADT parameters are replaced by the matched value's declared type arguments (` ?mvty:<v>`); nil when
%% any parameter stays unknown or the type mentions an effect token (only the generic checker models effects).
xa_mac_mfld_hint(Rawt, Tname, Tps, Vs, Stbl) ->
    Srt = xa_sb_get_val((" ?mvty:" ++ al_str(Vs)), Stbl),
    Targs = case ((is_list(Srt) andalso Srt =/= []) andalso
        is_atom(al_car(Srt)) andalso
        (not al_null(al_car(Srt))) andalso
        (string:lowercase(al_str(al_car(Srt))) =:= Tname)) of
        true -> al_cdr(Srt);
        false -> nil
    end,
    H = xa_mac_ty_subst_eval(Rawt, Tps, Targs, nil),
    case al_truthy(xa_mac_ty_opaque_p([H], Stbl)) of
        true -> nil;
        false -> H
    end.

%% True when a raw type worklist holds an unknown (0) slot, an effect token, or a type parameter of the enclosing
%% definition (a trait specialization rewrites those only inside type annotations) outside a quoted symbol.
xa_mac_ty_opaque_p(Stk, Stbl) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (al_car(Stk) =:= 0) of
            true -> true;
            false -> case (is_atom(al_car(Stk)) andalso
                (not al_null(al_car(Stk))) andalso
                ((al_at(al_str(al_car(Stk)), 0) =:= 33) orelse
                    al_truthy(xa_mac_fn_tparam_p(string:lowercase(al_str(al_car(Stk))), Stbl)))) of
                true -> true;
                false -> case (al_pairp(al_car(Stk)) andalso (al_car(al_car(Stk)) =:= quote)) of
                    true -> xa_mac_ty_opaque_p(al_cdr(Stk), Stbl);
                    false -> case al_pairp(al_car(Stk)) of
                        true -> xa_mac_ty_opaque_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Stbl);
                        false -> xa_mac_ty_opaque_p(al_cdr(Stk), Stbl)
                    end
                end
            end
        end
    end.

%% Explicit-stack substitution of ADT type parameters `tps` by `targs` at every position of a raw type (an
%% unbound parameter becomes 0); quoted symbols are left alone.
xa_mac_ty_subst_eval(Rt, Tps, Targs, Kstk) ->
    case (is_atom(Rt) andalso (not (Rt =:= nil orelse Rt =:= []))) of
        true -> xa_mac_ty_subst_cont(
            xa_mac_mat_targ_for(string:lowercase(al_str(Rt)), Rt, Tps, Targs),
            Tps,
            Targs,
            Kstk
        );
        false -> case ((is_list(Rt) andalso Rt =/= []) andalso (al_car(Rt) =:= quote)) of
            true -> xa_mac_ty_subst_cont(Rt, Tps, Targs, Kstk);
            false -> case (is_list(Rt) andalso Rt =/= []) of
                true -> xa_mac_ty_subst_eval(al_car(Rt), Tps, Targs, al_cons([nil, al_cdr(Rt)], Kstk));
                false -> xa_mac_ty_subst_cont(Rt, Tps, Targs, Kstk)
            end
        end
    end.

%% Continuation step of `xa-mac-ty-subst-eval` rebuilding each list once its elements are substituted.
xa_mac_ty_subst_cont(Val, Tps, Targs, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Ndone = al_cons(Val, al_nth(0, Fr)),
            Todo = al_nth(1, Fr),
            case (is_list(Todo) andalso Todo =/= []) of
                true -> xa_mac_ty_subst_eval(al_car(Todo), Tps, Targs, al_cons([Ndone, al_cdr(Todo)], al_cdr(Kstk)));
                false -> xa_mac_ty_subst_cont(xa_rev_prepend(Ndone, Todo), Tps, Targs, al_cdr(Kstk))
            end
    end.

%% Records the declared raw type of a bound match value `vs` as ` ?mvty:<vs>` (from a typed scrutinee parameter or
%% from a field-read marker's instantiated hint), so nested field reads can instantiate generic field types.
xa_mac_mvty_note(Vs, Ve, Stbl) ->
    Spec = case ((is_list(Ve) andalso Ve =/= []) andalso (al_car(Ve) =:= '__xa_uniq')) of
        true -> xa_gtyp_mfld_spec(al_cdr(Ve));
        false -> nil
    end,
    case ((is_list(Spec) andalso Spec =/= []) andalso al_pairp(al_cdr(al_cdr(Spec)))) of
        true -> xa_avl_put((" ?mvty:" ++ al_str(Vs)), al_nth(2, Spec), Stbl);
        false -> Stbl
    end.

%% Pushes variable-bearing ADT variant field subpatterns (last field first) paired with typed field reads.
xa_mac_pb_push_adt(Pats, Vs, Idx, Vname, Stbl, Stk) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> Stk;
        false ->
            P = al_car(Pats),
            Nstk = case al_truthy(xa_mac_pat_has_vars_p(P)) of
                true -> al_cons(al_cons(P, xa_mac_adt_fld_proj(Vs, Idx, Vname, Stbl)), Stk);
                false -> Stk
            end,
            xa_mac_pb_push_adt(al_cdr(Pats), Vs, (Idx - 1), Vname, Stbl, Nstk)
    end.

%% Explicit-stack extractor producing `let*` variable bindings from a matched pattern without re-testing structure.
xa_mac_pb_loop(Stk, AllowAdt, Bnds, Stbl, Gid) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(lists:reverse(Bnds), Gid);
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            P = al_car(Top),
            Ve = al_cdr(Top),
            case al_truthy(case al_truthy(xa_mac_pat_is_var_p(P)) of
                true ->
                    ((AllowAdt =:= nil orelse AllowAdt =:= []) orelse
                        al_null(xa_sb_has_p(("__data_var:" ++ string:lowercase(al_str(P))), Stbl)));
                false -> nil
            end) of
                true -> xa_mac_pb_loop(Rem, AllowAdt, al_cons([P, Ve], Bnds), Stbl, Gid);
                false -> case al_null((is_list(P) andalso P =/= [])) of
                    true -> xa_mac_pb_loop(Rem, AllowAdt, Bnds, Stbl, Gid);
                    false -> Hd = al_car(P),
                    Args = al_cdr(P),
                    case al_null(is_atom(Hd)) of
                        true -> xa_mac_pb_loop(Rem, AllowAdt, Bnds, Stbl, Gid);
                        false ->
                            Hn = string:lowercase(al_str(Hd)),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit") orelse (Hn =:= "or")) of
                                true -> xa_mac_pb_loop(Rem, AllowAdt, Bnds, Stbl, Gid);
                                false -> case (Hn =:= "list") of
                                    true -> xa_mac_pb_loop(al_cons(al_cons(xa_mac_desugar_list(Args), Ve), Rem), AllowAdt, Bnds, Stbl, Gid);
                                    false -> case al_null(xa_mac_pat_has_vars_p(P)) of
                                        true -> xa_mac_pb_loop(Rem, AllowAdt, Bnds, Stbl, Gid);
                                        false -> xa_mac_pb_compound(Hn, Args, Ve, Rem, AllowAdt, Bnds, Stbl, Gid)
                                    end
                                end
                            end
                    end
                end
            end
    end.

%% Binds a non-symbol projection expression to a gensym before destructuring its subpatterns.
xa_mac_pb_compound(Hn, Args, Ve, Rem, AllowAdt, Bnds, Stbl, Gid) ->
    case is_atom(Ve) of
        true -> xa_mac_pb_compound_sym(Hn, Args, Ve, Rem, AllowAdt, Bnds, Stbl, Gid);
        false ->
            Gp = xa_mac_gensym(Gid),
            Vs = al_car(Gp),
            Gid1 = al_cdr(Gp),
            xa_mac_pb_compound_sym(
                Hn,
                Args,
                Vs,
                Rem,
                AllowAdt,
                al_cons([Vs, Ve], Bnds),
                xa_mac_mvty_note(Vs, Ve, Stbl),
                Gid1
            )
    end.

%% Dispatches subpattern binding extraction for `cons`, `vec`, struct, and ADT variant patterns.
xa_mac_pb_compound_sym(Hn, Args, Vs, Rem, AllowAdt, Bnds, Stbl, Gid) ->
    case (Hn =:= "cons") of
        true -> P1 = al_car(Args),
        P2 = al_nth(1, Args),
        S1 = case al_truthy(xa_mac_pat_has_vars_p(P2)) of
            true -> al_cons([P2 | ['__xa_b_cdr', Vs]], Rem);
            false -> Rem
        end,
        S2 = case al_truthy(xa_mac_pat_has_vars_p(P1)) of
            true -> al_cons([P1 | ['__xa_b_car', Vs]], S1);
            false -> S1
        end,
        xa_mac_pb_loop(S2, AllowAdt, Bnds, Stbl, Gid);
        false -> case (Hn =:= "vec") of
            true -> K = xa_list_len(Args),
            S1_1 = xa_mac_pb_push_vec(lists:reverse(Args), Vs, (K - 1), Rem),
            xa_mac_pb_loop(S1_1, AllowAdt, Bnds, Stbl, Gid);
            false -> Shit = xa_avl_get(string:lowercase(Hn), Stbl),
            case (Shit =:= nil orelse Shit =:= []) of
                true ->
                    Vhit = xa_avl_get(("__data_var:" ++ string:lowercase(Hn)), Stbl),
                    case (Vhit =:= nil orelse Vhit =:= []) of
                        true -> xa_mac_pb_loop(Rem, AllowAdt, Bnds, Stbl, Gid);
                        false ->
                            Nf = xa_list_len(al_nth(3, al_cdr(Vhit))),
                            S1_2 = xa_mac_pb_push_adt(lists:reverse(Args), Vs, Nf, string:lowercase(Hn), Stbl, Rem),
                            xa_mac_pb_loop(S1_2, AllowAdt, Bnds, Stbl, Gid)
                    end;
                false ->
                    Nf_1 = al_cdr(al_cdr(Shit)),
                    S1_3 = xa_mac_pb_push_vec(lists:reverse(Args), Vs, Nf_1, Rem),
                    xa_mac_pb_loop(S1_3, AllowAdt, Bnds, Stbl, Gid)
            end
        end
    end.

%% Wraps a match arm body in a `let*` for all bindings of an `or`-free pattern (no-op when no variables are bound).
xa_mac_bind_simple(Pat, Vsym, AllowAdt, Body, Stbl, Gid) ->
    case al_null(xa_mac_pat_has_vars_p(Pat)) of
        true -> al_cons(Body, Gid);
        false ->
            Res = xa_mac_pb_loop([al_cons(Pat, Vsym)], AllowAdt, nil, Stbl, Gid),
            Bnds = al_car(Res),
            Gid1 = al_cdr(Res),
            case (Bnds =:= nil orelse Bnds =:= []) of
                true -> al_cons(Body, Gid1);
                false -> al_cons(['let*', Bnds, Body], Gid1)
            end
    end.

%% Rewrites a bare top-level `else` clause head to the non-binding wildcard `_` (in every `match` and
%% `recv-match`); an `else` nested inside a pattern stays an ordinary binding variable.
xa_mac_norm_top_else(Pat) ->
    case (is_atom(Pat) andalso
        (not (Pat =:= nil orelse Pat =:= [])) andalso
        (string:lowercase(al_str(Pat)) =:= "else")) of
        true -> '_';
        false -> Pat
    end.

%% Splits a `match` clause `(pat [:when guard] body...)` into `(pat has-guard guard body)` and validates its shape.
xa_mac_split_match_clause(Cl) ->
    case (al_null((is_list(Cl) andalso Cl =/= [])) orelse al_null(xa_mac_proper_list_p(Cl))) of
        true -> error("Match error: invalid match clause");
        false ->
            Pat = xa_mac_norm_top_else(al_car(Cl)),
            Crest = al_cdr(Cl),
            case ((is_list(Crest) andalso Crest =/= []) andalso
                is_atom(al_car(Crest)) andalso
                (string:lowercase(al_str(al_car(Crest))) =:= ":when")) of
                true ->
                    case al_null(al_pairp(al_cdr(Crest))) of
                        true -> error("Match error: :when expects guard expression");
                        false -> case al_null(al_pairp(al_cdr(al_cdr(Crest)))) of
                            true -> error("Match error: missing body after :when guard");
                            false -> [Pat, true, al_nth(1, Crest), al_cdr(al_cdr(Crest))]
                        end
                    end;
                false -> [Pat, nil, true, Crest]
            end
    end.

%% Checks whether every key in a list is present in an AVL set for `or`-pattern binder equality verification.
xa_mac_avl_subset_p(Ks, B) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case al_null(xa_sb_has_p(al_car(Ks), B)) of
            true -> nil;
            false -> xa_mac_avl_subset_p(al_cdr(Ks), B)
        end
    end.

%% Tests whether two AVL variable sets contain identical keys.
xa_mac_avl_set_eq_p(A, B) ->
    La = case (A =:= nil orelse A =:= []) of
        true -> 0;
        false -> al_len(A)
    end,
    Lb = case (B =:= nil orelse B =:= []) of
        true -> 0;
        false -> al_len(B)
    end,
    case (not (La =:= Lb)) of
        true -> nil;
        false -> case (La =:= 0) of
            true -> true;
            false -> xa_mac_avl_subset_p(maps:keys(A), B)
        end
    end.

%% Distinguishes a pattern binding variable from a nullary ADT variant constructor name.
xa_mac_pat_var_sym_p(P, AllowAdt, Stbl) ->
    case al_truthy(xa_mac_pat_is_var_p(P)) of
        true ->
            case al_truthy(AllowAdt) of
                true -> al_null(xa_sb_has_p(("__data_var:" ++ string:lowercase(al_str(P))), Stbl));
                false -> true
            end;
        false -> nil
    end.

%% Collects the AVL set of variables bound by a pattern (sampling the first alternative of each `or`-pattern).
xa_mac_pat_flat_vars_loop(Stk, AllowAdt, Stbl, Vset) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Vset;
        false ->
            P = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_truthy(xa_mac_pat_var_sym_p(P, AllowAdt, Stbl)) of
                true -> xa_mac_pat_flat_vars_loop(
                    Rem,
                    AllowAdt,
                    Stbl,
                    xa_avl_put(string:lowercase(al_str(P)), al_str(P), Vset)
                );
                false -> case al_null((is_list(P) andalso P =/= [])) of
                    true -> xa_mac_pat_flat_vars_loop(Rem, AllowAdt, Stbl, Vset);
                    false -> Hd = al_car(P),
                    case al_null(is_atom(Hd)) of
                        true -> xa_mac_pat_flat_vars_loop(Rem, AllowAdt, Stbl, Vset);
                        false ->
                            Hn = string:lowercase(al_str(Hd)),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xa_mac_pat_flat_vars_loop(Rem, AllowAdt, Stbl, Vset);
                                false -> case (Hn =:= "or") of
                                    true -> case al_pairp(al_cdr(P)) of
                                        true -> xa_mac_pat_flat_vars_loop(al_cons(al_car(al_cdr(P)), Rem), AllowAdt, Stbl, Vset);
                                        false -> xa_mac_pat_flat_vars_loop(Rem, AllowAdt, Stbl, Vset)
                                    end;
                                    false -> xa_mac_pat_flat_vars_loop(xa_rev_prepend(al_cdr(P), Rem), AllowAdt, Stbl, Vset)
                                end
                            end
                    end
                end
            end
    end.

%% Prepends all values for the given key list from a map/tree onto the accumulator for `xa-mac-avl-vals-stk`.
xa_mac_avl_vals_collect(Ks, Tr, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> xa_mac_avl_vals_collect(al_cdr(Ks), Tr, al_cons(maps:get(al_car(Ks), Tr, nil), Acc))
    end.

%% Explicit-stack traversal returning all values stored in an AVL tree.
xa_mac_avl_vals_stk(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            Tr = al_car(Stk),
            Rem = al_cdr(Stk),
            case (Tr =:= nil orelse Tr =:= []) of
                true -> xa_mac_avl_vals_stk(Rem, Acc);
                false -> xa_mac_avl_vals_stk(Rem, xa_mac_avl_vals_collect(maps:keys(Tr), Tr, Acc))
            end
    end.

%% Explicit-stack scan collecting the alternative lists of every `or`-subpattern for binder consistency checks.
xa_mac_collect_ors_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            P = al_car(Stk),
            Rem = al_cdr(Stk),
            case (al_null((is_list(P) andalso P =/= [])) orelse al_null(is_atom(al_car(P)))) of
                true -> xa_mac_collect_ors_loop(Rem, Acc);
                false ->
                    Hn = string:lowercase(al_str(al_car(P))),
                    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> xa_mac_collect_ors_loop(Rem, Acc);
                        false ->
                            Nacc = case (Hn =:= "or") of
                                true -> al_cons(al_cdr(P), Acc);
                                false -> Acc
                            end,
                            xa_mac_collect_ors_loop(xa_rev_prepend(al_cdr(P), Rem), Nacc)
                    end
            end
    end.

%% Verifies every remaining alternative of an `or`-pattern binds the exact same variable set as the first.
xa_mac_check_or_alts_loop(Alts, Ref, AllowAdt, Stbl) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> true;
        false ->
            Vi = xa_mac_pat_flat_vars_loop([al_car(Alts)], AllowAdt, Stbl, nil),
            case al_truthy(xa_mac_avl_set_eq_p(Ref, Vi)) of
                true -> xa_mac_check_or_alts_loop(al_cdr(Alts), Ref, AllowAdt, Stbl);
                false -> error("Match error: or-pattern alternatives must bind identical variables")
            end
    end.

%% Validates one `or`-pattern is a non-empty proper list whose alternatives all bind identical variables.
xa_mac_check_one_or(Args, AllowAdt, Stbl) ->
    case (al_null(xa_mac_proper_list_p(Args)) orelse (Args =:= nil orelse Args =:= [])) of
        true -> error("Match error: invalid or-pattern");
        false ->
            Ref = xa_mac_pat_flat_vars_loop([al_car(Args)], AllowAdt, Stbl, nil),
            xa_mac_check_or_alts_loop(al_cdr(Args), Ref, AllowAdt, Stbl)
    end.

%% Iteratively validates all `or`-subpatterns collected from a match arm.
xa_mac_check_or_list_loop(Ors, AllowAdt, Stbl) ->
    case (Ors =:= nil orelse Ors =:= []) of
        true -> true;
        false ->
            _Ok = xa_mac_check_one_or(al_car(Ors), AllowAdt, Stbl),
            xa_mac_check_or_list_loop(al_cdr(Ors), AllowAdt, Stbl)
    end.

%% Enforces the invariant that all alternatives of every `or`-pattern in a clause bind the same variables.
xa_mac_check_or_vars_pat(Pat, AllowAdt, Stbl) ->
    xa_mac_check_or_list_loop(xa_mac_collect_ors_loop([Pat], nil), AllowAdt, Stbl).

%% Explicit-stack scan detecting whether any `or`-subpattern binds variables.
xa_mac_pat_has_or_vars_loop(Stk, AllowAdt, Stbl) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            P = al_car(Stk),
            Rem = al_cdr(Stk),
            case (al_null((is_list(P) andalso P =/= [])) orelse al_null(is_atom(al_car(P)))) of
                true -> xa_mac_pat_has_or_vars_loop(Rem, AllowAdt, Stbl);
                false ->
                    Hn = string:lowercase(al_str(al_car(P))),
                    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> xa_mac_pat_has_or_vars_loop(Rem, AllowAdt, Stbl);
                        false -> case (Hn =:= "or") of
                            true -> case (not al_null(xa_mac_pat_flat_vars_loop([P], AllowAdt, Stbl, nil))) of
                                true -> true;
                                false -> xa_mac_pat_has_or_vars_loop(Rem, AllowAdt, Stbl)
                            end;
                            false -> xa_mac_pat_has_or_vars_loop(xa_rev_prepend(al_cdr(P), Rem), AllowAdt, Stbl)
                        end
                    end
            end
    end.

%% Predicate deciding whether a pattern needs `or`-pattern binding distribution.
xa_mac_pat_has_or_vars_p(Pat, AllowAdt, Stbl) ->
    xa_mac_pat_has_or_vars_loop([Pat], AllowAdt, Stbl).

%% Substitutes each alternative of a located `or`-subpattern back into its surrounding zipper context.
xa_mac_pat_plug_or_alts(Alts, Ctx, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_mac_pat_plug_or_alts(al_cdr(Alts), Ctx, al_cons(xa_mac_pat_plug_ctx(al_car(Alts), Ctx), Acc))
    end.

%% Rebuilds a pattern by zipping a replacement subpattern back through its enclosing list frames.
xa_mac_pat_plug_ctx(Val, Ctx) ->
    case (Ctx =:= nil orelse Ctx =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Ctx),
            Done = al_nth(0, Fr),
            Todo = al_nth(1, Fr),
            xa_mac_pat_plug_ctx(xa_rev_prepend(Done, al_cons(Val, Todo)), al_cdr(Ctx))
    end.

%% Explicit-zipper search finding the leftmost `or`-subpattern and returning its one-step distributed expansion.
xa_mac_pat_find_or(Cur, Ctx, Stk) ->
    case (is_list(Cur) andalso Cur =/= []) of
        true ->
            Hd = al_car(Cur),
            case (is_atom(Hd) andalso
                ((string:lowercase(al_str(Hd)) =:= "quote") orelse (al_str(Hd) =:= "__xa_vec_lit"))) of
                true -> xa_mac_pat_find_or_cont(Cur, Ctx, Stk);
                false -> case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "or")) of
                    true -> xa_mac_pat_plug_or_alts(al_cdr(Cur), Ctx, nil);
                    false -> xa_mac_pat_find_or(al_car(Cur), al_cons([nil, al_cdr(Cur)], Ctx), Stk)
                end
            end;
        false -> xa_mac_pat_find_or_cont(Cur, Ctx, Stk)
    end.

%% Continuation step of `xa-mac-pat-find-or` moving across sibling pattern elements and ascending zipper frames.
xa_mac_pat_find_or_cont(Val, Ctx, Stk) ->
    case (Ctx =:= nil orelse Ctx =:= []) of
        true -> nil;
        false ->
            Fr = al_car(Ctx),
            Ndone = al_cons(Val, al_nth(0, Fr)),
            Todo = al_nth(1, Fr),
            case (is_list(Todo) andalso Todo =/= []) of
                true -> xa_mac_pat_find_or(al_car(Todo), al_cons([Ndone, al_cdr(Todo)], al_cdr(Ctx)), Stk);
                false -> xa_mac_pat_find_or_cont(lists:reverse(Ndone), al_cdr(Ctx), Stk)
            end
    end.

%% Distributes nested `or`-patterns into a flat disjunct list, rejecting expansions exceeding 128 branches.
xa_mac_pat_dist_ors(Todo, Done, Cnt) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true -> lists:reverse(Done);
        false ->
            P = al_car(Todo),
            Expanded = xa_mac_pat_find_or(P, nil, nil),
            case (Expanded =:= nil orelse Expanded =:= []) of
                true -> xa_mac_pat_dist_ors(al_cdr(Todo), al_cons(P, Done), Cnt);
                false ->
                    Nc = (Cnt + xa_list_len(Expanded)),
                    case (Nc > 128) of
                        true -> error("Match error: or-pattern expansion exceeds 128 branches");
                        false -> xa_mac_pat_dist_ors(xa_append_fast(Expanded, al_cdr(Todo)), Done, Nc)
                    end
            end
    end.

%% Converts a list of variable-name strings into symbols for multi-value `or`-pattern bindings.
xa_mac_strs_to_syms(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_mac_strs_to_syms(al_cdr(Xs), al_cons(al_sym(al_car(Xs)), Acc))
    end.

%% Constructs a list of `n` `nil` values used as failure defaults in `mv-let` `or`-pattern matching.
xa_mac_mk_nils(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_mac_mk_nils((N - 1), al_cons(nil, Acc))
    end.

%% Builds `let` bindings unpacking matched `or`-pattern variables from a boxed vector when > 7 variables are bound.
xa_mac_vec_pack_bnds(Vsyms, Pkgsym, Idx, Acc) ->
    case (Vsyms =:= nil orelse Vsyms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_mac_vec_pack_bnds(
                al_cdr(Vsyms),
                Pkgsym,
                (Idx + 1),
                al_cons([al_car(Vsyms), ['__xa_b_vec-ref', Pkgsym, Idx]], Acc)
            )
    end.

%% Generates an `if` cascade testing each `or` disjunct and returning bound variables on the first match.
xa_mac_or_vals_loop(Rdisjs, Vsym, AllowAdt, SuccVals, Stbl, Gid, Acc) ->
    case (Rdisjs =:= nil orelse Rdisjs =:= []) of
        true -> al_cons(Acc, Gid);
        false ->
            Dj = al_car(Rdisjs),
            Tr = xa_mac_pt_eval(Dj, Vsym, AllowAdt, nil, Stbl, Gid),
            Tst = al_car(Tr),
            Gid1 = al_cdr(Tr),
            Br = xa_mac_bind_simple(Dj, Vsym, AllowAdt, SuccVals, Stbl, Gid1),
            Bexpr = al_car(Br),
            Gid2 = al_cdr(Br),
            Nacc = case (Tst =:= true) of
                true -> Bexpr;
                false -> ['if', Tst, Bexpr, Acc]
            end,
            xa_mac_or_vals_loop(al_cdr(Rdisjs), Vsym, AllowAdt, SuccVals, Stbl, Gid2, Nacc)
    end.

%% Compiles a disjunction of variable-free ADT variant field tests into a single boolean predicate.
xa_mac_adt_or_tests(Disjs, Vsym, Stbl, Gid, Acc) ->
    case (Disjs =:= nil orelse Disjs =:= []) of
        true -> al_cons(xa_mac_mk_or(lists:reverse(Acc)), Gid);
        false ->
            Fr = xa_mac_adt_fields_eval(al_car(Disjs), Vsym, 1, Stbl, Gid, nil),
            xa_mac_adt_or_tests(al_cdr(Disjs), Vsym, Stbl, al_cdr(Fr), al_cons(al_car(Fr), Acc))
    end.

%% Gives each selected pattern value a hidden slot so fallthrough retains the enclosing lexical scope.
xa_mac_or_mv_slots(Vars, Gid, Slots, Bnds) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> [lists:reverse(Slots), lists:reverse(Bnds), Gid];
        false ->
            Gp = xa_mac_gensym(Gid),
            xa_mac_or_mv_slots(
                al_cdr(Vars),
                al_cdr(Gp),
                al_cons(al_car(Gp), Slots),
                al_cons([al_car(Vars), al_car(Gp)], Bnds)
            )
    end.

%% Projects the immutable bindings for the guard and accepted body while keeping both continuations in tail position.
xa_mac_or_selected_arm(Ok, Bnds, Hasg, Guard, Body, Fallback) ->
    Test = case al_truthy(Hasg) of
        true -> ['if', Ok, ['let', Bnds, Guard], nil];
        false -> Ok
    end,
    ['if', Test, ['let', Bnds, Body], Fallback].

%% Compiles a variable-bearing `or`-pattern without duplicating the arm body (`mv-let` for <= 7 vars, packed vec above).
xa_mac_or_bind_once(Disjs, Vsym, AllowAdt, Vnames, Hasg, Guard, Body, NextAcc, Stbl, Gid, Isadt) ->
    Vsyms = xa_mac_strs_to_syms(Vnames, nil),
    case (Vsyms =:= nil orelse Vsyms =:= []) of
        true -> Tr = case al_truthy(Isadt) of
            true -> xa_mac_adt_or_tests(Disjs, Vsym, Stbl, Gid, nil);
            false ->
                xa_mac_pt_eval(
                    case al_null(al_cdr(Disjs)) of
                        true -> al_car(Disjs);
                        false -> al_cons('or', Disjs)
                    end,
                    Vsym,
                    AllowAdt,
                    nil,
                    Stbl,
                    Gid
                )
        end,
        Tst = al_car(Tr),
        Gid1 = al_cdr(Tr),
        Ft = case al_truthy(Hasg) of
            true ->
                case (Tst =:= true) of
                    true -> Guard;
                    false -> ['and', Tst, Guard]
                end;
            false -> Tst
        end,
        al_cons(case (Ft =:= true) of
    true -> Body;
    false -> ['if', Ft, Body, NextAcc]
end, Gid1);
        false -> case (xa_list_len(Vsyms) =< 7) of
            true -> Gp = xa_mac_gensym(Gid),
            Oksym = al_car(Gp),
            Gid1_1 = al_cdr(Gp),
            Defvals = al_cons(values, xa_mac_mk_nils((xa_list_len(Vsyms) + 1), nil)),
            Succvals = [values | al_cons([quote, true], Vsyms)],
            Mr = case al_truthy(Isadt) of
                true -> xa_mac_adt_sub_or_vals(lists:reverse(Disjs), Vsym, Succvals, Stbl, Gid1_1, Defvals);
                false -> xa_mac_or_vals_loop(lists:reverse(Disjs), Vsym, AllowAdt, Succvals, Stbl, Gid1_1, Defvals)
            end,
            Slots = xa_mac_or_mv_slots(Vsyms, al_cdr(Mr), nil, nil),
            Arm = xa_mac_or_selected_arm(Oksym, al_nth(1, Slots), Hasg, Guard, Body, NextAcc),
            al_cons(['mv-let', al_cons(Oksym, al_car(Slots)), al_car(Mr), Arm], al_nth(2, Slots));
            false -> Gp_1 = xa_mac_gensym(Gid),
            Pkgsym = al_car(Gp_1),
            Gid1_2 = al_cdr(Gp_1),
            Succpkg = ['__xa_b_vec' | al_cons([quote, true], Vsyms)],
            Mr_1 = case al_truthy(Isadt) of
                true -> xa_mac_adt_sub_or_vals(lists:reverse(Disjs), Vsym, Succpkg, Stbl, Gid1_2, nil);
                false -> xa_mac_or_vals_loop(lists:reverse(Disjs), Vsym, AllowAdt, Succpkg, Stbl, Gid1_2, nil)
            end,
            Bnds = xa_mac_vec_pack_bnds(Vsyms, Pkgsym, 1, nil),
            al_cons(['let', [[Pkgsym, al_car(Mr_1)]], xa_mac_or_selected_arm(Pkgsym, Bnds, Hasg, Guard, Body, NextAcc)], al_cdr(Mr_1))
        end
    end.

%% Top-level pattern binder for `bind` and match arms, routing variable-bearing `or`-patterns through
%% `xa-mac-or-bind-once`.
xa_mac_pat_bind(Pat, Vsym, AllowAdt, Body, Stbl, Gid) ->
    case al_null(xa_mac_pat_has_vars_p(Pat)) of
        true -> al_cons(Body, Gid);
        false -> case al_truthy(xa_mac_pat_has_or_vars_p(Pat, AllowAdt, Stbl)) of
            true -> Disjs = xa_mac_pat_dist_ors([Pat], nil, 0),
            Vnames = lists:reverse(xa_mac_avl_vals_stk([xa_mac_pat_flat_vars_loop([Pat], AllowAdt, Stbl, nil)], nil)),
            xa_mac_or_bind_once(Disjs, Vsym, AllowAdt, Vnames, nil, true, Body, nil, Stbl, Gid, nil);
            false -> xa_mac_bind_simple(Pat, Vsym, AllowAdt, Body, Stbl, Gid)
        end
    end.

%% Compiles one `match` arm (plain, `:when`-guarded, or variable-bearing `or`-pattern) into an `if`/`let*` branch.
xa_mac_match_clause_one(Pat, Hasg, Guard, Body, Vsym, AllowAdt, Stbl, Gid, NextAcc) ->
    case al_null(xa_mac_pat_has_or_vars_p(Pat, AllowAdt, Stbl)) of
        true ->
            Tr = xa_mac_pt_eval(Pat, Vsym, AllowAdt, nil, Stbl, Gid),
            Tst = al_car(Tr),
            Gid1 = al_cdr(Tr),
            case (Hasg =:= nil orelse Hasg =:= []) of
                true ->
                    Br = xa_mac_pat_bind(Pat, Vsym, AllowAdt, Body, Stbl, Gid1),
                    Bexpr = al_car(Br),
                    Gid2 = al_cdr(Br),
                    al_cons(case (Tst =:= true) of
    true -> Bexpr;
    false -> ['if', Tst, Bexpr, NextAcc]
end, Gid2);
                false ->
                    Res = xa_mac_pb_loop([al_cons(Pat, Vsym)], AllowAdt, nil, Stbl, Gid1),
                    Bnds = al_car(Res),
                    Gid2_1 = al_cdr(Res),
                    case (Bnds =:= nil orelse Bnds =:= []) of
                        true ->
                            Ft = case (Tst =:= true) of
                                true -> Guard;
                                false -> ['and', Tst, Guard]
                            end,
                            al_cons(['if', Ft, Body, NextAcc], Gid2_1);
                        false ->
                            Gc = ['let*', Bnds, ['if', Guard, true, nil]],
                            Ft_1 = case (Tst =:= true) of
                                true -> Gc;
                                false -> ['if', Tst, Gc, nil]
                            end,
                            Tb = ['let*', Bnds, Body],
                            al_cons(['if', Ft_1, Tb, NextAcc], Gid2_1)
                    end
            end;
        false ->
            Disjs = xa_mac_pat_dist_ors([Pat], nil, 0),
            Vnames = lists:reverse(xa_mac_avl_vals_stk([xa_mac_pat_flat_vars_loop([Pat], AllowAdt, Stbl, nil)], nil)),
            xa_mac_or_bind_once(Disjs, Vsym, AllowAdt, Vnames, Hasg, Guard, Body, NextAcc, Stbl, Gid, nil)
    end.

%% Right-folds reversed split `match` clauses into an `if` chain while enforcing sandbox AST size caps per arm.
xa_mac_match_scls_loop(Rscls, Vsym, AllowAdt, Stbl, Gid, Acc) ->
    case (Rscls =:= nil orelse Rscls =:= []) of
        true -> al_cons(Acc, Gid);
        false ->
            Scl = al_car(Rscls),
            Pat = al_nth(0, Scl),
            Hasg = al_nth(1, Scl),
            Guard = al_nth(2, Scl),
            Body = xa_mac_mk_progn(al_nth(3, Scl)),
            Mr = xa_mac_match_clause_one(Pat, Hasg, Guard, Body, Vsym, AllowAdt, Stbl, Gid, Acc),
            _Chk = xa_mac_sbx_chk(al_car(Mr), Stbl),
            xa_mac_match_scls_loop(al_cdr(Rscls), Vsym, AllowAdt, Stbl, al_cdr(Mr), al_car(Mr))
    end.

%% Pre-parses all raw `match` clauses into `(pat has-guard guard body)` tuples.
xa_mac_split_all_clauses(Clauses, Acc) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_mac_split_all_clauses(al_cdr(Clauses), al_cons(xa_mac_split_match_clause(al_car(Clauses)), Acc))
    end.

%% Tail-recursive proper-list predicate used across `match` and ADT pattern validation.
xa_mac_proper_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xa_mac_proper_list_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Explicit-stack scan finding whether a top-level pattern (including `or` branches) names an ADT variant.
xa_mac_adt_detect_pat(Stk, Stbl) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Pat = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((is_list(Pat) andalso Pat =/= []) andalso is_atom(al_car(Pat))) of
                true -> Hn = string:lowercase(al_str(al_car(Pat))),
                case (Hn =:= "or") of
                    true ->
                        xa_mac_adt_detect_pat(
                            xa_append_fast(
                                case al_truthy(xa_mac_proper_list_p(al_cdr(Pat))) of
                                    true -> al_cdr(Pat);
                                    false -> nil
                                end,
                                Rem
                            ),
                            Stbl
                        );
                    false ->
                        Vhit = xa_avl_get(("__data_var:" ++ Hn), Stbl),
                        case (Vhit =:= nil orelse Vhit =:= []) of
                            true -> xa_mac_adt_detect_pat(Rem, Stbl);
                            false ->
                                Vrec = al_cdr(Vhit),
                                [al_car(Vrec), al_nth(5, Vrec)]
                        end
                end;
                false -> case is_atom(Pat) of
                    true -> Sn = string:lowercase(al_str(Pat)),
                    case ((Sn =:= "_") orelse (Sn =:= "else") orelse (Sn =:= "t") orelse (Sn =:= "nil")) of
                        true -> xa_mac_adt_detect_pat(Rem, Stbl);
                        false ->
                            Vhit_1 = xa_avl_get(("__data_var:" ++ Sn), Stbl),
                            case (Vhit_1 =:= nil orelse Vhit_1 =:= []) of
                                true -> xa_mac_adt_detect_pat(Rem, Stbl);
                                false ->
                                    Vrec_1 = al_cdr(Vhit_1),
                                    [al_car(Vrec_1), al_nth(5, Vrec_1)]
                            end
                    end;
                    false -> xa_mac_adt_detect_pat(Rem, Stbl)
                end
            end
    end.

%% Detects whether a `match` targets an ADT so exhaustiveness checking and `case` jump-table lowering can run.
xa_mac_adt_detect(Clauses, Stbl) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> nil;
        false ->
            Cl = al_car(Clauses),
            Hit = case (is_list(Cl) andalso Cl =/= []) of
                true -> xa_mac_adt_detect_pat([al_car(Cl)], Stbl);
                false -> nil
            end,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_mac_adt_detect(al_cdr(Clauses), Stbl);
                false -> Hit
            end
    end.

%% Explicit-stack scan checking whether an ADT variant appears at any depth inside a pattern.
xa_mac_has_any_adt_pat(Stk, Stbl) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Pat = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((is_list(Pat) andalso Pat =/= []) andalso is_atom(al_car(Pat))) of
                true -> Hn = string:lowercase(al_str(al_car(Pat))),
                case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                    true -> xa_mac_has_any_adt_pat(Rem, Stbl);
                    false -> case (not al_null(xa_sb_has_p(("__data_var:" ++ Hn), Stbl))) of
                        true -> true;
                        false -> xa_mac_has_any_adt_pat(
                            xa_append_fast(
                                case al_truthy(xa_mac_proper_list_p(al_cdr(Pat))) of
                                    true -> al_cdr(Pat);
                                    false -> nil
                                end,
                                Rem
                            ),
                            Stbl
                        )
                    end
                end;
                false -> case is_atom(Pat) of
                    true -> Sn = string:lowercase(al_str(Pat)),
                    case ((Sn =:= "_") orelse (Sn =:= "else") orelse (Sn =:= "t") orelse (Sn =:= "nil")) of
                        true -> xa_mac_has_any_adt_pat(Rem, Stbl);
                        false -> case (not al_null(xa_sb_has_p(("__data_var:" ++ Sn), Stbl))) of
                            true -> true;
                            false -> xa_mac_has_any_adt_pat(Rem, Stbl)
                        end
                    end;
                    false -> xa_mac_has_any_adt_pat(Rem, Stbl)
                end
            end
    end.

%% Reports whether any clause in a `match` mentions an ADT variant anywhere inside its pattern.
xa_mac_has_any_adt_p(Clauses, Stbl) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> nil;
        false ->
            Cl = al_car(Clauses),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xa_mac_has_any_adt_pat([al_car(Cl)], Stbl))) of
                true -> true;
                false -> xa_mac_has_any_adt_p(al_cdr(Clauses), Stbl)
            end
    end.

%% Reports whether any parsed `recv-match` clause mentions an ADT variant anywhere inside its pattern.
xa_mac_has_any_adt_recv(Pcls, Stbl) ->
    case (Pcls =:= nil orelse Pcls =:= []) of
        true -> nil;
        false ->
            Cl = al_car(Pcls),
            case ((is_list(Cl) andalso Cl =/= []) andalso
                al_pairp(al_car(Cl)) andalso
                al_truthy(xa_mac_has_any_adt_pat([al_car(al_car(Cl))], Stbl))) of
                true -> true;
                false -> xa_mac_has_any_adt_recv(al_cdr(Pcls), Stbl)
            end
    end.

%% Structural equality check detecting duplicate unguarded ADT variant patterns in earlier match arms.
xa_mac_adt_pat_in_list_p(P, Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (P =:= al_car(Ps)) of
            true -> true;
            false -> xa_mac_adt_pat_in_list_p(P, al_cdr(Ps))
        end
    end.

%% Checks whether an ADT variant pattern's fields are all plain variables/wildcards (no literals or nested
%% constructors).
xa_mac_adt_simple_fields_p(Pats, Stbl) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> true;
        false ->
            P = al_car(Pats),
            case is_atom(P) of
                true ->
                    Nm = string:lowercase(al_str(P)),
                    case ((Nm =:= "nil") orelse (Nm =:= "t")) of
                        true -> nil;
                        false -> case (not al_null(xa_sb_has_p(("__data_var:" ++ Nm), Stbl))) of
                            true -> nil;
                            false -> xa_mac_adt_simple_fields_p(al_cdr(Pats), Stbl)
                        end
                    end;
                false -> nil
            end
    end.

%% Normalizes top-level `t`/`else` catch-all patterns in an ADT `match` to `_` before validation and
%% exhaustiveness checks.
xa_mac_adt_norm_scls(Scls, Acc) ->
    case (Scls =:= nil orelse Scls =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Scl = al_car(Scls),
            Pat = al_nth(0, Scl),
            Npat = case (is_atom(Pat) andalso
                ((string:lowercase(al_str(Pat)) =:= "t") orelse (string:lowercase(al_str(Pat)) =:= "else"))) of
                true -> '_';
                false -> Pat
            end,
            xa_mac_adt_norm_scls(
                al_cdr(Scls),
                al_cons([Npat, al_nth(1, Scl), al_nth(2, Scl), al_nth(3, Scl)], Acc)
            )
    end.

%% Generates `let` bindings projecting each non-wildcard field of a simple ADT variant pattern via typed field reads.
xa_mac_adt_build_bnds(Pats, Vsym, Idx, Vname, Stbl, Acc) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Pats),
            Nacc = case (al_str(P) =:= "_") of
                true -> Acc;
                false -> al_cons([P, xa_mac_adt_fld_proj(Vsym, Idx, Vname, Stbl)], Acc)
            end,
            xa_mac_adt_build_bnds(al_cdr(Pats), Vsym, (Idx + 1), Vname, Stbl, Nacc)
    end.

%% Tests whether a Maranget pattern-matrix cell is a wildcard/binding variable rather than a literal or nullary variant.
xa_mac_mat_is_wild_p(P, Stbl) ->
    case is_atom(P) of
        true ->
            Sn = string:lowercase(al_str(P)),
            case (Sn =:= "_") of
                true -> true;
                false -> case ((Sn =:= "nil") orelse (Sn =:= "t")) of
                    true -> nil;
                    false -> al_null(xa_sb_has_p(("__data_var:" ++ Sn), Stbl))
                end
            end;
        false -> nil
    end.

%% Checks whether every cell in a pattern-matrix row is a wildcard, making that row unconditionally matching.
xa_mac_mat_row_wild_p(Row, Stbl) ->
    case (Row =:= nil orelse Row =:= []) of
        true -> true;
        false -> case al_truthy(xa_mac_mat_is_wild_p(al_car(Row), Stbl)) of
            true -> xa_mac_mat_row_wild_p(al_cdr(Row), Stbl);
            false -> nil
        end
    end.

%% Reports whether a pattern matrix contains an all-wildcard row that satisfies exhaustiveness.
xa_mac_mat_any_wild_row_p(Rows, Stbl) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> nil;
        false -> case al_truthy(xa_mac_mat_row_wild_p(al_car(Rows), Stbl)) of
            true -> true;
            false -> xa_mac_mat_any_wild_row_p(al_cdr(Rows), Stbl)
        end
    end.

%% Builds `n` `_` wildcards used when specializing a wildcard cell for an `n`-ary ADT constructor.
xa_mac_mat_mk_wilds(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_mac_mat_mk_wilds((N - 1), al_cons('_', Acc))
    end.

%% Replaces column `c` in a pattern-matrix row with a subpattern list during specialization or `or` expansion.
xa_mac_mat_replace_col(Row, C, Sub, Acc) ->
    case (Row =:= nil orelse Row =:= []) of
        true -> lists:reverse(Acc);
        false -> case (C =:= 0) of
            true -> xa_mac_mat_replace_col(al_cdr(Row), (C - 1), Sub, xa_rev_prepend(Sub, Acc));
            false -> xa_mac_mat_replace_col(al_cdr(Row), (C - 1), Sub, al_cons(al_car(Row), Acc))
        end
    end.

%% Flattens nested `(or ...)` patterns in a matrix cell into a flat list of alternatives.
xa_mac_mat_flat_ors(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((is_list(P) andalso P =/= []) andalso
                is_atom(al_car(P)) andalso
                (string:lowercase(al_str(al_car(P))) =:= "or")) of
                true -> xa_mac_mat_flat_ors(xa_append_fast(al_cdr(P), Rem), Acc);
                false -> xa_mac_mat_flat_ors(Rem, al_cons(P, Acc))
            end
    end.

%% Duplicates a pattern-matrix row once per flattened `or`-alternative at column `c`.
xa_mac_mat_expand_col_alts(Row, C, Alts, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> Acc;
        false ->
            xa_mac_mat_expand_col_alts(
                Row,
                C,
                al_cdr(Alts),
                al_cons(xa_mac_mat_replace_col(Row, C, [al_car(Alts)], nil), Acc)
            )
    end.

%% Expands all `or`-patterns in column `c` across a pattern matrix prior to constructor specialization.
xa_mac_mat_expand_col_rows(Rows, C, Acc) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Row = al_car(Rows),
            Pc = al_nth(C, Row),
            case ((is_list(Pc) andalso Pc =/= []) andalso
                is_atom(al_car(Pc)) andalso
                (string:lowercase(al_str(al_car(Pc))) =:= "or")) of
                true ->
                    Alts = xa_mac_mat_flat_ors(al_cdr(Pc), nil),
                    xa_mac_mat_expand_col_rows(
                        al_cdr(Rows),
                        C,
                        xa_mac_mat_expand_col_alts(Row, C, lists:reverse(Alts), Acc)
                    );
                false -> xa_mac_mat_expand_col_rows(al_cdr(Rows), C, al_cons(Row, Acc))
            end
    end.

%% Checks whether column `c` of a pattern matrix contains at least one non-wildcard constructor.
xa_mac_mat_col_has_nonwild_p(Rows, C, Stbl) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> nil;
        false -> case al_truthy(xa_mac_mat_is_wild_p(al_nth(C, al_car(Rows)), Stbl)) of
            true -> xa_mac_mat_col_has_nonwild_p(al_cdr(Rows), C, Stbl);
            false -> true
        end
    end.

%% Picks the leftmost column with a non-wildcard pattern for Maranget matrix splitting (or `-1` if all wild).
xa_mac_mat_find_col(Rows, C, Ncols, Stbl) ->
    case (C >= Ncols) of
        true -> -1;
        false -> case al_truthy(xa_mac_mat_col_has_nonwild_p(Rows, C, Stbl)) of
            true -> C;
            false -> xa_mac_mat_find_col(Rows, (C + 1), Ncols, Stbl)
        end
    end.

%% Tests whether a name is an explicit type parameter of the enclosing function (`(def (name tp ...) ...)`), recorded
%% under "__fn_tparams" in the definition-scoped macro table.
xa_mac_fn_tparam_p(S, Stbl) ->
    H = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> xa_avl_get("__fn_tparams", Stbl)
    end,
    case (H =:= nil orelse H =:= []) of
        true -> nil;
        false -> (not al_null(xa_sb_has_p(S, al_cdr(H))))
    end.

%% Resolves an instantiated raw (or normalized "struct:") column type to `(data-record . type-args)` for a declared
%% ADT; type variables, builtins, structs and unknown instantiations (0) yield nil, an open domain.
xa_mac_mat_resolve(Rt, Stbl) ->
    case (Rt =:= nil orelse Rt =:= []) of
        true -> nil;
        false -> case is_atom(Rt) of
            true -> S = string:lowercase(al_str(Rt)),
            case (al_truthy(xa_all_tparams_type_p(S, Stbl, nil)) orelse al_truthy(xa_mac_fn_tparam_p(S, Stbl))) of
                true -> nil;
                false ->
                    D = xa_sb_get_val(("__data_type:" ++ S), Stbl),
                    case (D =:= nil orelse D =:= []) of
                        true -> nil;
                        false -> [D]
                    end
            end;
            false -> case ((is_list(Rt) andalso Rt =/= []) andalso
                is_atom(al_car(Rt)) andalso
                (not al_null(al_car(Rt))) andalso
                al_truthy(xa_proper_list_p(Rt))) of
                true -> D_1 = xa_sb_get_val(("__data_type:" ++ string:lowercase(al_str(al_car(Rt)))), Stbl),
                case (D_1 =:= nil orelse D_1 =:= []) of
                    true -> nil;
                    false -> al_cons(D_1, al_cdr(Rt))
                end;
                false -> case al_truthy(xa_typ_is_struct_p(Rt)) of
                    true -> D_2 = xa_sb_get_val(("__data_type:" ++ al_sub(Rt, 7, al_len(Rt))), Stbl),
                    case (D_2 =:= nil orelse D_2 =:= []) of
                        true -> nil;
                        false -> [D_2]
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Returns the type argument bound to the ADT type parameter `s` (0 when the instantiation is unknown), or
%% `rt` unchanged when `s` is not one of the ADT's parameters.
xa_mac_mat_targ_for(S, Rt, Tps, Targs) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> Rt;
        false -> case (S =:= al_car(Tps)) of
            true -> case (is_list(Targs) andalso Targs =/= []) of
                true -> al_car(Targs);
                false -> 0
            end;
            false -> xa_mac_mat_targ_for(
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

%% Explicit-stack substitution of an ADT's type parameters inside a raw field type, so nested generic fields
%% carry the scrutinee's instantiation (an unknown parameter becomes 0, an open domain).
xa_mac_mat_subst_eval(Rt, Tps, Targs, Kstk) ->
    case (is_atom(Rt) andalso (not (Rt =:= nil orelse Rt =:= []))) of
        true -> xa_mac_mat_subst_cont(
            xa_mac_mat_targ_for(string:lowercase(al_str(Rt)), Rt, Tps, Targs),
            Tps,
            Targs,
            Kstk
        );
        false -> case ((is_list(Rt) andalso Rt =/= []) andalso
            al_pairp(al_cdr(Rt)) andalso
            al_truthy(xa_proper_list_p(Rt))) of
            true -> xa_mac_mat_subst_eval(
                al_car(al_cdr(Rt)),
                Tps,
                Targs,
                al_cons([al_car(Rt), nil, al_cdr(al_cdr(Rt))], Kstk)
            );
            false -> xa_mac_mat_subst_cont(Rt, Tps, Targs, Kstk)
        end
    end.

%% Continuation step of `xa-mac-mat-subst-eval` rebuilding substituted `(Head arg...)` type applications.
xa_mac_mat_subst_cont(Val, Tps, Targs, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Ndone = al_cons(Val, al_nth(1, Fr)),
            Todo = al_nth(2, Fr),
            case (Todo =:= nil orelse Todo =:= []) of
                true -> xa_mac_mat_subst_cont(al_cons(al_nth(0, Fr), lists:reverse(Ndone)), Tps, Targs, al_cdr(Kstk));
                false ->
                    xa_mac_mat_subst_eval(
                        al_car(Todo),
                        Tps,
                        Targs,
                        al_cons([al_nth(0, Fr), Ndone, al_cdr(Todo)], al_cdr(Kstk))
                    )
            end
    end.

%% Instantiates a variant's field domains for the exhaustiveness matrix from its raw field types under the
%% column's type arguments, falling back to the normalized field type when no raw type was recorded.
xa_mac_mat_field_domains(Types, Raw, Tps, Targs, Acc) ->
    case (Types =:= nil orelse Types =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_mac_mat_field_domains(
                al_cdr(Types),
                case (is_list(Raw) andalso Raw =/= []) of
                    true -> al_cdr(Raw);
                    false -> nil
                end,
                Tps,
                Targs,
                al_cons(case (is_list(Raw) andalso Raw =/= []) of
                    true -> xa_mac_mat_subst_eval(al_car(Raw), Tps, Targs, nil);
                    false -> al_car(Types)
                end, Acc)
            )
    end.

%% Specializes a pattern matrix on column `c` for one ADT variant, keeping matching rows and expanding wildcards.
xa_mac_mat_spec_rows(Rows, C, Vname, Varity, Stbl, Acc) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Row = al_car(Rows),
            Pc = al_nth(C, Row),
            case al_truthy(xa_mac_mat_is_wild_p(Pc, Stbl)) of
                true -> Nr = xa_mac_mat_replace_col(Row, C, xa_mac_mat_mk_wilds(Varity, nil), nil),
                xa_mac_mat_spec_rows(al_cdr(Rows), C, Vname, Varity, Stbl, al_cons(Nr, Acc));
                false -> case (al_truthy(Vname) andalso
                    (is_list(Pc) andalso Pc =/= []) andalso
                    is_atom(al_car(Pc)) andalso
                    (string:lowercase(al_str(al_car(Pc))) =:= Vname) andalso
                    (xa_list_len(al_cdr(Pc)) =:= Varity)) of
                    true -> Nr_1 = xa_mac_mat_replace_col(Row, C, al_cdr(Pc), nil),
                    xa_mac_mat_spec_rows(al_cdr(Rows), C, Vname, Varity, Stbl, al_cons(Nr_1, Acc));
                    false -> case (al_truthy(Vname) andalso
                        is_atom(Pc) andalso
                        (string:lowercase(al_str(Pc)) =:= Vname) andalso
                        (Varity =:= 0)) of
                        true -> Nr_2 = xa_mac_mat_replace_col(Row, C, nil, nil),
                        xa_mac_mat_spec_rows(al_cdr(Rows), C, Vname, Varity, Stbl, al_cons(Nr_2, Acc));
                        false -> xa_mac_mat_spec_rows(al_cdr(Rows), C, Vname, Varity, Stbl, Acc)
                    end
                end
            end
    end.

%% Pushes each constructor's specialized rows with the corresponding field types.
xa_mac_mat_push_vmeta(Vmeta, Drec, Targs, Rows, Types, C, Stbl, Work) ->
    case (Vmeta =:= nil orelse Vmeta =:= []) of
        true -> Work;
        false ->
            Vent = al_car(Vmeta),
            Raw = al_cdr(assoc(al_car(Vent), al_nth(5, Drec))),
            Fields = xa_mac_mat_field_domains(al_nth(3, Vent), Raw, al_nth(4, Drec), Targs, nil),
            Srows = xa_mac_mat_spec_rows(Rows, C, al_car(Vent), xa_list_len(Fields), Stbl, nil),
            Stypes = xa_mac_mat_replace_col(Types, C, Fields, nil),
            xa_mac_mat_push_vmeta(
                al_cdr(Vmeta),
                Drec,
                Targs,
                Rows,
                Types,
                C,
                Stbl,
                al_cons(al_cons(Srows, Stypes), Work)
            )
    end.

%% Proves nested ADT coverage over declared field domains using a pattern-matrix worklist.
xa_mac_mat_exhaust_loop(Work, Stbl) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> true;
        false ->
            Rows = al_car(al_car(Work)),
            Types = al_cdr(al_car(Work)),
            Rem = al_cdr(Work),
            case (Rows =:= nil orelse Rows =:= []) of
                true -> nil;
                false -> case al_truthy(xa_mac_mat_any_wild_row_p(Rows, Stbl)) of
                    true -> xa_mac_mat_exhaust_loop(Rem, Stbl);
                    false -> C = xa_mac_mat_find_col(Rows, 0, xa_list_len(Types), Stbl),
                    Erows = xa_mac_mat_expand_col_rows(Rows, C, nil),
                    Dr = xa_mac_mat_resolve(al_nth(C, Types), Stbl),
                    case al_truthy(Dr) of
                        true ->
                            xa_mac_mat_exhaust_loop(
                                xa_mac_mat_push_vmeta(al_nth(2, al_car(Dr)), al_car(Dr), al_cdr(Dr), Erows, Types, C, Stbl, Rem),
                                Stbl
                            );
                        false ->
                            Defaults = xa_mac_mat_spec_rows(Erows, C, nil, 0, Stbl, nil),
                            Stypes = xa_mac_mat_replace_col(Types, C, nil, nil),
                            xa_mac_mat_exhaust_loop(al_cons(al_cons(Defaults, Stypes), Rem), Stbl)
                    end
                end
            end
    end.

%% Gathers unguarded field-pattern rows for one ADT variant to prove exhaustiveness of nested subpatterns.
xa_mac_adt_ung_vrows(Scls, Vn, Acc) ->
    case (Scls =:= nil orelse Scls =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Scl = al_car(Scls),
            case al_truthy(al_nth(1, Scl)) of
                true -> xa_mac_adt_ung_vrows(al_cdr(Scls), Vn, Acc);
                false ->
                    Subs = xa_mac_adt_collect_subs([Scl], Vn, nil),
                    xa_mac_adt_ung_vrows(al_cdr(Scls), Vn, xa_mac_adt_ung_subs_rows(Subs, Acc))
            end
    end.

%% Extracts field-pattern lists from collected unguarded variant sub-clauses into pattern-matrix rows.
xa_mac_adt_ung_subs_rows(Subs, Acc) ->
    case (Subs =:= nil orelse Subs =:= []) of
        true -> Acc;
        false -> xa_mac_adt_ung_subs_rows(al_cdr(Subs), al_cons(al_nth(0, al_car(Subs)), Acc))
    end.

%% Declared raw type of a scrutinee naming a typed, never-rebound parameter of the enclosing definition (see
%% `xa-mac-def-scope-stbl`), or nil.
xa_mac_scrut_rawt(Scrut, Stbl) ->
    Pm = case (is_atom(Scrut) andalso (not (Scrut =:= nil orelse Scrut =:= []))) of
        true -> xa_sb_get_val(" ?mtparams", Stbl);
        false -> nil
    end,
    case (Pm =:= nil orelse Pm =:= []) of
        true -> nil;
        false -> xa_sb_get_val(string:lowercase(al_str(Scrut)), Pm)
    end.

%% Finds the declared type arguments of a scrutinee naming a typed, never-rebound parameter of the enclosing
%% definition (see `xa-mac-def-scope-stbl`) whose type is the matched ADT; nil leaves type parameters open.
xa_mac_scrut_targs(Scrut, Tname, Stbl) ->
    Pm = case (is_atom(Scrut) andalso (not (Scrut =:= nil orelse Scrut =:= []))) of
        true -> xa_sb_get_val(" ?mtparams", Stbl);
        false -> nil
    end,
    case (Pm =:= nil orelse Pm =:= []) of
        true -> nil;
        false ->
            Rt = xa_sb_get_val(string:lowercase(al_str(Scrut)), Pm),
            case ((is_list(Rt) andalso Rt =/= []) andalso
                is_atom(al_car(Rt)) andalso
                (not al_null(al_car(Rt))) andalso
                (string:lowercase(al_str(al_car(Rt))) =:= Tname)) of
                true -> al_cdr(Rt);
                false -> nil
            end
    end.

%% Enforces ADT match exhaustiveness across all declared variants via direct hits or Maranget matrix solving.
%% `targs` are the scrutinee's declared type arguments (nil when unknown, leaving type-parameter fields open).
xa_mac_adt_check_exhaust(Vmeta, Seen, Tname, Scls, Targs, Stbl) ->
    case (Vmeta =:= nil orelse Vmeta =:= []) of
        true -> true;
        false ->
            Vn = al_car(al_car(Vmeta)),
            case (not al_null(xa_sb_has_p(Vn, Seen))) of
                true -> xa_mac_adt_check_exhaust(al_cdr(Vmeta), Seen, Tname, Scls, Targs, Stbl);
                false ->
                    Rows = xa_mac_adt_ung_vrows(Scls, Vn, nil),
                    Drec = xa_sb_get_val(("__data_type:" ++ Tname), Stbl),
                    Raw = al_cdr(assoc(Vn, al_nth(5, Drec))),
                    Types = xa_mac_mat_field_domains(al_nth(3, al_car(Vmeta)), Raw, al_nth(4, Drec), Targs, nil),
                    case ((not (Rows =:= nil orelse Rows =:= [])) andalso
                        al_truthy(xa_mac_mat_exhaust_loop([al_cons(Rows, Types)], Stbl))) of
                        true -> xa_mac_adt_check_exhaust(al_cdr(Vmeta), Seen, Tname, Scls, Targs, Stbl);
                        false -> error(("Non-exhaustive match on " ++ (Tname ++ (": missing variant " ++ Vn))))
                    end
            end
    end.

%% Validates ADT `or`-pattern branches for variant membership, field arity, duplicates, and wildcard mixing.
xa_mac_adt_or_check2(Stk, Tname, Stbl, Hasg, Preseen, Seen, Seenpats, Owild, Ohasvar) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> [Seen, Seenpats, Owild, Ohasvar];
        false ->
            P = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((P =:= nil orelse P =:= []) orelse
                (is_atom(P) andalso (string:lowercase(al_str(P)) =:= "nil"))) of
                true -> error("Match error: invalid nil pattern in data match");
                false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P))) of
                    true -> Hn = string:lowercase(al_str(al_car(P))),
                    Fargs = al_cdr(P),
                    case al_null(xa_mac_proper_list_p(Fargs)) of
                        true -> error("Match error: invalid pattern list in data match");
                        false -> case (Hn =:= "or") of
                            true -> case (Fargs =:= nil orelse Fargs =:= []) of
                                true -> error("Match error: empty or-pattern in data match");
                                false ->
                                    xa_mac_adt_or_check2(
                                        xa_append_fast(Fargs, Rem),
                                        Tname,
                                        Stbl,
                                        Hasg,
                                        Preseen,
                                        Seen,
                                        Seenpats,
                                        Owild,
                                        Ohasvar
                                    )
                            end;
                            false -> Vhit = xa_avl_get(("__data_var:" ++ Hn), Stbl),
                            case (Vhit =:= nil orelse Vhit =:= []) of
                                true -> error(("Match error: unknown variant " ++ Hn));
                                false ->
                                    Vrec = al_cdr(Vhit),
                                    Vtname = al_car(Vrec),
                                    case (not (Vtname =:= Tname)) of
                                        true -> error(("Match error: variant " ++ (Hn ++ (" does not belong to data type " ++ Tname))));
                                        false ->
                                            Exp = xa_list_len(al_nth(3, Vrec)),
                                            Got = xa_list_len(Fargs),
                                            case (not (Got =:= Exp)) of
                                                true -> error(("Match error: variant " ++ (Hn ++ (" expects " ++ (al_str(Exp) ++ (" fields, got " ++ al_str(Got)))))));
                                                false -> case (not al_null(xa_sb_has_p(Hn, Preseen))) of
                                                    true -> error(("Match error: duplicate pattern for variant " ++ Hn));
                                                    false -> case ((Hasg =:= nil orelse Hasg =:= []) andalso al_truthy(xa_mac_adt_pat_in_list_p(P, Seenpats))) of
                                                        true -> error(("Match error: duplicate pattern for variant " ++ Hn));
                                                        false -> Nseen = case ((Hasg =:= nil orelse Hasg =:= []) andalso al_truthy(xa_mac_adt_simple_fields_p(Fargs, Stbl))) of
                                                            true -> xa_avl_put(Hn, true, Seen);
                                                            false -> Seen
                                                        end,
                                                        Nspats = case al_truthy(Hasg) of
                                                            true -> Seenpats;
                                                            false -> al_cons(P, Seenpats)
                                                        end,
                                                        xa_mac_adt_or_check2(Rem, Tname, Stbl, Hasg, Preseen, Nseen, Nspats, Owild, true)
                                                    end
                                                end
                                            end
                                    end
                            end
                        end
                    end;
                    false -> case is_atom(P) of
                        true -> Sn = string:lowercase(al_str(P)),
                        case (Sn =:= "t") of
                            true -> xa_mac_adt_or_check2(Rem, Tname, Stbl, Hasg, Preseen, Seen, Seenpats, Owild, Ohasvar);
                            false ->
                                Vhit_1 = xa_avl_get(("__data_var:" ++ Sn), Stbl),
                                case (Vhit_1 =:= nil orelse Vhit_1 =:= []) of
                                    true -> xa_mac_adt_or_check2(Rem, Tname, Stbl, Hasg, Preseen, Seen, Seenpats, true, Ohasvar);
                                    false ->
                                        Vrec_1 = al_cdr(Vhit_1),
                                        Vtname_1 = al_car(Vrec_1),
                                        case (not (Vtname_1 =:= Tname)) of
                                            true -> error(("Match error: variant " ++ (Sn ++ (" does not belong to data type " ++ Tname))));
                                            false ->
                                                Exp_1 = xa_list_len(al_nth(3, Vrec_1)),
                                                case (not (Exp_1 =:= 0)) of
                                                    true -> error(("Match error: variant " ++ (Sn ++ (" expects " ++ (al_str(Exp_1) ++ " fields, got 0")))));
                                                    false -> case (not al_null(xa_sb_has_p(Sn, Preseen))) of
                                                        true -> error(("Match error: duplicate pattern for variant " ++ Sn));
                                                        false -> case ((Hasg =:= nil orelse Hasg =:= []) andalso al_truthy(xa_mac_adt_pat_in_list_p(P, Seenpats))) of
                                                            true -> error(("Match error: duplicate pattern for variant " ++ Sn));
                                                            false -> Nseen_1 = case al_truthy(Hasg) of
                                                                true -> Seen;
                                                                false -> xa_avl_put(Sn, true, Seen)
                                                            end,
                                                            Nspats_1 = case al_truthy(Hasg) of
                                                                true -> Seenpats;
                                                                false -> al_cons(P, Seenpats)
                                                            end,
                                                            xa_mac_adt_or_check2(Rem, Tname, Stbl, Hasg, Preseen, Nseen_1, Nspats_1, Owild, true)
                                                        end
                                                    end
                                                end
                                        end
                                end
                        end;
                        false -> error("Match error: invalid pattern in data match")
                    end
                end
            end
    end.

%% Validates ADT `match` clauses (forbidding `nil`, foreign variants, duplicates, unreachable arms) and
%% jump-table eligibility.
xa_mac_adt_validate_scls(Scls, Tname, Stbl, Seen, Seenpats, Haswild, Sawgwild, Canjtbl) ->
    case (Scls =:= nil orelse Scls =:= []) of
        true -> [Seen, Haswild, Canjtbl];
        false -> case al_truthy(Haswild) of
            true -> error("Match error: unreachable arm after wildcard");
            false -> Scl = al_car(Scls),
            Pat = al_nth(0, Scl),
            Hasg = al_nth(1, Scl),
            case ((Pat =:= nil orelse Pat =:= []) orelse
                (is_atom(Pat) andalso (string:lowercase(al_str(Pat)) =:= "nil"))) of
                true -> error("Match error: invalid nil pattern in data match");
                false -> case ((is_list(Pat) andalso Pat =/= []) andalso is_atom(al_car(Pat))) of
                    true -> Hn = string:lowercase(al_str(al_car(Pat))),
                    Fargs = al_cdr(Pat),
                    case al_null(xa_mac_proper_list_p(Fargs)) of
                        true -> error("Match error: invalid pattern list in data match");
                        false -> case (Hn =:= "or") of
                            true -> case (Fargs =:= nil orelse Fargs =:= []) of
                                true -> error("Match error: empty or-pattern in data match");
                                false ->
                                    Ores = xa_mac_adt_or_check2(Fargs, Tname, Stbl, Hasg, Seen, Seen, Seenpats, nil, nil),
                                    Nseen = al_nth(0, Ores),
                                    Nseenpats = al_nth(1, Ores),
                                    Owild = al_nth(2, Ores),
                                    Ohasvar = al_nth(3, Ores),
                                    Nj = case (al_truthy(Sawgwild) orelse (al_truthy(Owild) andalso al_truthy(Ohasvar))) of
                                        true -> nil;
                                        false -> Canjtbl
                                    end,
                                    Nsgw = case Sawgwild of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case al_truthy(Hasg) of true -> Owild; false -> nil end
                                    end,
                                    Nhw = case ((Hasg =:= nil orelse Hasg =:= []) andalso al_truthy(Owild)) of
                                        true -> true;
                                        false -> Haswild
                                    end,
                                    xa_mac_adt_validate_scls(al_cdr(Scls), Tname, Stbl, Nseen, Nseenpats, Nhw, Nsgw, Nj)
                            end;
                            false -> Vhit = xa_avl_get(("__data_var:" ++ Hn), Stbl),
                            case (Vhit =:= nil orelse Vhit =:= []) of
                                true -> error(("Match error: unknown variant " ++ Hn));
                                false ->
                                    Vrec = al_cdr(Vhit),
                                    Vtname = al_car(Vrec),
                                    case (not (Vtname =:= Tname)) of
                                        true -> error(("Match error: variant " ++ (Hn ++ (" does not belong to data type " ++ Tname))));
                                        false ->
                                            Exp = xa_list_len(al_nth(3, Vrec)),
                                            Got = xa_list_len(Fargs),
                                            case (not (Got =:= Exp)) of
                                                true -> error(("Match error: variant " ++ (Hn ++ (" expects " ++ (al_str(Exp) ++ (" fields, got " ++ al_str(Got)))))));
                                                false -> case (not al_null(xa_sb_has_p(Hn, Seen))) of
                                                    true -> error(("Match error: duplicate pattern for variant " ++ Hn));
                                                    false -> case ((Hasg =:= nil orelse Hasg =:= []) andalso al_truthy(xa_mac_adt_pat_in_list_p(Pat, Seenpats))) of
                                                        true -> error(("Match error: duplicate pattern for variant " ++ Hn));
                                                        false -> Nj_1 = case al_truthy(Sawgwild) of
                                                            true -> nil;
                                                            false -> Canjtbl
                                                        end,
                                                        Nseen_1 = case ((Hasg =:= nil orelse Hasg =:= []) andalso al_truthy(xa_mac_adt_simple_fields_p(Fargs, Stbl))) of
                                                            true -> xa_avl_put(Hn, true, Seen);
                                                            false -> Seen
                                                        end,
                                                        Nspats = case al_truthy(Hasg) of
                                                            true -> Seenpats;
                                                            false -> al_cons(Pat, Seenpats)
                                                        end,
                                                        xa_mac_adt_validate_scls(al_cdr(Scls), Tname, Stbl, Nseen_1, Nspats, Haswild, Sawgwild, Nj_1)
                                                    end
                                                end
                                            end
                                    end
                            end
                        end
                    end;
                    false -> case is_atom(Pat) of
                        true -> Sn = string:lowercase(al_str(Pat)),
                        case ((Sn =:= "_") orelse (Sn =:= "else") orelse (Sn =:= "t")) of
                            true ->
                                case al_truthy(Hasg) of
                                    true -> xa_mac_adt_validate_scls(al_cdr(Scls), Tname, Stbl, Seen, Seenpats, Haswild, true, Canjtbl);
                                    false -> xa_mac_adt_validate_scls(al_cdr(Scls), Tname, Stbl, Seen, Seenpats, true, Sawgwild, Canjtbl)
                                end;
                            false ->
                                Vhit_1 = xa_avl_get(("__data_var:" ++ Sn), Stbl),
                                case (Vhit_1 =:= nil orelse Vhit_1 =:= []) of
                                    true ->
                                        case al_truthy(Hasg) of
                                            true -> xa_mac_adt_validate_scls(al_cdr(Scls), Tname, Stbl, Seen, Seenpats, Haswild, true, Canjtbl);
                                            false -> xa_mac_adt_validate_scls(al_cdr(Scls), Tname, Stbl, Seen, Seenpats, true, Sawgwild, Canjtbl)
                                        end;
                                    false ->
                                        Vrec_1 = al_cdr(Vhit_1),
                                        Vtname_1 = al_car(Vrec_1),
                                        case (not (Vtname_1 =:= Tname)) of
                                            true -> error(("Match error: variant " ++ (Sn ++ (" does not belong to data type " ++ Tname))));
                                            false ->
                                                Exp_1 = xa_list_len(al_nth(3, Vrec_1)),
                                                case (not (Exp_1 =:= 0)) of
                                                    true -> error(("Match error: variant " ++ (Sn ++ (" expects " ++ (al_str(Exp_1) ++ " fields, got 0")))));
                                                    false -> case (not al_null(xa_sb_has_p(Sn, Seen))) of
                                                        true -> error(("Match error: duplicate pattern for variant " ++ Sn));
                                                        false -> case ((Hasg =:= nil orelse Hasg =:= []) andalso al_truthy(xa_mac_adt_pat_in_list_p(Pat, Seenpats))) of
                                                            true -> error(("Match error: duplicate pattern for variant " ++ Sn));
                                                            false -> Nj_2 = case al_truthy(Sawgwild) of
                                                                true -> nil;
                                                                false -> Canjtbl
                                                            end,
                                                            Nseen_2 = case al_truthy(Hasg) of
                                                                true -> Seen;
                                                                false -> xa_avl_put(Sn, true, Seen)
                                                            end,
                                                            Nspats_1 = case al_truthy(Hasg) of
                                                                true -> Seenpats;
                                                                false -> al_cons(Pat, Seenpats)
                                                            end,
                                                            xa_mac_adt_validate_scls(al_cdr(Scls), Tname, Stbl, Nseen_2, Nspats_1, Haswild, Sawgwild, Nj_2)
                                                        end
                                                    end
                                                end
                                        end
                                end
                        end;
                        false -> error("Match error: invalid pattern in data match")
                    end
                end
            end
        end
    end.

%% Checks whether a top-level ADT pattern (or any `or` branch inside it) acts as a wildcard catch-all.
xa_mac_adt_pat_has_wild_loop(Stk, Stbl) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            P = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(P) of
                true -> Sn = string:lowercase(al_str(P)),
                case ((Sn =:= "_") orelse
                    (Sn =:= "else") orelse
                    (Sn =:= "t") orelse
                    al_null(xa_sb_has_p(("__data_var:" ++ Sn), Stbl))) of
                    true -> true;
                    false -> xa_mac_adt_pat_has_wild_loop(Rem, Stbl)
                end;
                false -> case ((is_list(P) andalso P =/= []) andalso
                    is_atom(al_car(P)) andalso
                    (string:lowercase(al_str(al_car(P))) =:= "or")) of
                    true -> xa_mac_adt_pat_has_wild_loop(xa_append_fast(al_cdr(P), Rem), Stbl);
                    false -> xa_mac_adt_pat_has_wild_loop(Rem, Stbl)
                end
            end
    end.

%% Splits ADT `match` clauses at the first wildcard into leading variant arms (for `case`) and trailing fallbacks.
xa_mac_adt_split_wilds(Scls, Stbl, Vacc) ->
    case (Scls =:= nil orelse Scls =:= []) of
        true -> [lists:reverse(Vacc)];
        false ->
            Scl = al_car(Scls),
            case al_truthy(xa_mac_adt_pat_has_wild_loop([al_nth(0, Scl)], Stbl)) of
                true -> al_cons(lists:reverse(Vacc), Scls);
                false -> xa_mac_adt_split_wilds(al_cdr(Scls), Stbl, al_cons(Scl, Vacc))
            end
    end.

%% Flattens an `or`-pattern in an ADT arm and extracts field sub-clauses belonging to one variant.
xa_mac_adt_collect_sub_or(Alts, Vname, Hasg, Guard, Body, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> Acc;
        false ->
            P = al_car(Alts),
            case ((is_list(P) andalso P =/= []) andalso
                is_atom(al_car(P)) andalso
                (string:lowercase(al_str(al_car(P))) =:= "or")) of
                true -> xa_mac_adt_collect_sub_or(xa_append_fast(al_cdr(P), al_cdr(Alts)), Vname, Hasg, Guard, Body, Acc);
                false -> case ((is_list(P) andalso P =/= []) andalso
                    is_atom(al_car(P)) andalso
                    (string:lowercase(al_str(al_car(P))) =:= Vname)) of
                    true -> xa_mac_adt_collect_sub_or(
                        al_cdr(Alts),
                        Vname,
                        Hasg,
                        Guard,
                        Body,
                        al_cons([al_cdr(P), Hasg, Guard, Body], Acc)
                    );
                    false -> case (is_atom(P) andalso (string:lowercase(al_str(P)) =:= Vname)) of
                        true -> xa_mac_adt_collect_sub_or(
                            al_cdr(Alts),
                            Vname,
                            Hasg,
                            Guard,
                            Body,
                            al_cons([nil, Hasg, Guard, Body], Acc)
                        );
                        false -> xa_mac_adt_collect_sub_or(al_cdr(Alts), Vname, Hasg, Guard, Body, Acc)
                    end
                end
            end
    end.

%% Collects all variant-prefix sub-clauses matching a specific ADT variant name.
xa_mac_adt_collect_subs(Vcls, Vname, Acc) ->
    case (Vcls =:= nil orelse Vcls =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Scl = al_car(Vcls),
            Pat = al_nth(0, Scl),
            Hasg = al_nth(1, Scl),
            Guard = al_nth(2, Scl),
            Body = al_nth(3, Scl),
            case ((is_list(Pat) andalso Pat =/= []) andalso is_atom(al_car(Pat))) of
                true -> Hn = string:lowercase(al_str(al_car(Pat))),
                case (Hn =:= "or") of
                    true -> xa_mac_adt_collect_subs(
                        al_cdr(Vcls),
                        Vname,
                        xa_mac_adt_collect_sub_or(al_cdr(Pat), Vname, Hasg, Guard, Body, Acc)
                    );
                    false -> case (Hn =:= Vname) of
                        true -> xa_mac_adt_collect_subs(al_cdr(Vcls), Vname, al_cons([al_cdr(Pat), Hasg, Guard, Body], Acc));
                        false -> xa_mac_adt_collect_subs(al_cdr(Vcls), Vname, Acc)
                    end
                end;
                false -> case (is_atom(Pat) andalso (string:lowercase(al_str(Pat)) =:= Vname)) of
                    true -> xa_mac_adt_collect_subs(al_cdr(Vcls), Vname, al_cons([nil, Hasg, Guard, Body], Acc));
                    false -> xa_mac_adt_collect_subs(al_cdr(Vcls), Vname, Acc)
                end
            end
    end.

%% Compiles conjunctive field-pattern predicates for an ADT variant arm over `__xa_b_vec-ref` slots starting at 1.
xa_mac_adt_fields_eval(Fargs, Vsym, Idx, Stbl, Gid, Tests) ->
    case (Fargs =:= nil orelse Fargs =:= []) of
        true -> al_cons(xa_mac_mk_and(lists:reverse(Tests)), Gid);
        false ->
            Tr = xa_mac_pt_eval(al_car(Fargs), ['__xa_b_vec-ref', Vsym, Idx], true, nil, Stbl, Gid),
            Ntests = case (al_car(Tr) =:= true) of
                true -> Tests;
                false -> al_cons(al_car(Tr), Tests)
            end,
            xa_mac_adt_fields_eval(al_cdr(Fargs), Vsym, (Idx + 1), Stbl, al_cdr(Tr), Ntests)
    end.

%% Pushes variable-bearing ADT field subpatterns onto the binding worklist paired with typed field reads.
xa_mac_adt_fields_push(Fargs, Vsym, Idx, Vname, Stbl, Stk) ->
    case (Fargs =:= nil orelse Fargs =:= []) of
        true -> Stk;
        false ->
            Fa = al_car(Fargs),
            Nstk = case al_truthy(xa_mac_pat_has_vars_p(Fa)) of
                true -> al_cons(al_cons(Fa, xa_mac_adt_fld_proj(Vsym, Idx, Vname, Stbl)), Stk);
                false -> Stk
            end,
            xa_mac_adt_fields_push(al_cdr(Fargs), Vsym, (Idx + 1), Vname, Stbl, Nstk)
    end.

%% Extracts `let*` variable bindings for all fields of the matched ADT variant that `xa-mac-adt-build-arms`
%% records under `" ?mvar"`.
xa_mac_adt_fields_bnds(Fargs, Vsym, Stbl, Gid) ->
    Stk = lists:reverse(xa_mac_adt_fields_push(Fargs, Vsym, 1, xa_sb_get_val(" ?mvar", Stbl), Stbl, nil)),
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(nil, Gid);
        false -> xa_mac_pb_loop(Stk, true, nil, Stbl, Gid)
    end.

%% Checks whether any field pattern of an ADT variant arm contains a variable-bearing `or`-pattern.
xa_mac_adt_fields_has_or_vars_p(Fargs, Stbl) ->
    case (Fargs =:= nil orelse Fargs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_mac_pat_has_or_vars_p(al_car(Fargs), true, Stbl)) of
            true -> true;
            false -> xa_mac_adt_fields_has_or_vars_p(al_cdr(Fargs), Stbl)
        end
    end.

%% Compiles one `or`-free ADT variant sub-clause (with optional `:when` guard) into a conditional branch.
xa_mac_adt_sub_one_flat(Fargs, Hasg, Guard, Body, Vsym, Stbl, Gid, NextAcc) ->
    Fr = xa_mac_adt_fields_eval(Fargs, Vsym, 1, Stbl, Gid, nil),
    Tst = al_car(Fr),
    Gid1 = al_cdr(Fr),
    Br = xa_mac_adt_fields_bnds(Fargs, Vsym, Stbl, Gid1),
    Bnds = al_car(Br),
    Gid2 = al_cdr(Br),
    case (Hasg =:= nil orelse Hasg =:= []) of
        true -> Bexpr = case (Bnds =:= nil orelse Bnds =:= []) of
            true -> Body;
            false -> ['let*', Bnds, Body]
        end,
        al_cons(case (Tst =:= true) of
    true -> Bexpr;
    false -> ['if', Tst, Bexpr, NextAcc]
end, Gid2);
        false -> case (Bnds =:= nil orelse Bnds =:= []) of
            true -> Ft = case (Tst =:= true) of
                true -> Guard;
                false -> ['and', Tst, Guard]
            end,
            al_cons(['if', Ft, Body, NextAcc], Gid2);
            false -> Gc = ['let*', Bnds, ['if', Guard, true, nil]],
            Ft_1 = case (Tst =:= true) of
                true -> Gc;
                false -> ['if', Tst, Gc, nil]
            end,
            Tb = ['let*', Bnds, Body],
            al_cons(['if', Ft_1, Tb, NextAcc], Gid2)
        end
    end.

%% Builds an `if` cascade over distributed ADT field-pattern disjuncts returning matched bindings on first hit.
xa_mac_adt_sub_or_vals(Rfpats, Vsym, SuccVals, Stbl, Gid, Acc) ->
    case (Rfpats =:= nil orelse Rfpats =:= []) of
        true -> al_cons(Acc, Gid);
        false ->
            Fa = al_car(Rfpats),
            Fr = xa_mac_adt_fields_eval(Fa, Vsym, 1, Stbl, Gid, nil),
            Tst = al_car(Fr),
            Gid1 = al_cdr(Fr),
            Br = xa_mac_adt_fields_bnds(Fa, Vsym, Stbl, Gid1),
            Bnds = al_car(Br),
            Gid2 = al_cdr(Br),
            Bexpr = case (Bnds =:= nil orelse Bnds =:= []) of
                true -> SuccVals;
                false -> ['let*', Bnds, SuccVals]
            end,
            Nacc = case (Tst =:= true) of
                true -> Bexpr;
                false -> ['if', Tst, Bexpr, Acc]
            end,
            xa_mac_adt_sub_or_vals(al_cdr(Rfpats), Vsym, SuccVals, Stbl, Gid2, Nacc)
    end.

%% Strips the temporary `__xa_flds` wrapper symbol from distributed ADT field-list disjuncts.
xa_mac_adt_sub_disj_args(Fdisjs, Acc) ->
    case (Fdisjs =:= nil orelse Fdisjs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_mac_adt_sub_disj_args(al_cdr(Fdisjs), al_cons(al_cdr(al_car(Fdisjs)), Acc))
    end.

%% Lowers one ADT variant sub-clause, routing variable-bearing field `or`-patterns through `xa-mac-or-bind-once`.
xa_mac_adt_sub_one(Fargs, Hasg, Guard, Body, Vsym, Stbl, Gid, NextAcc) ->
    case al_null(xa_mac_adt_fields_has_or_vars_p(Fargs, Stbl)) of
        true -> xa_mac_adt_sub_one_flat(Fargs, Hasg, Guard, Body, Vsym, Stbl, Gid, NextAcc);
        false ->
            Fpat = al_cons('__xa_flds', Fargs),
            Fdisjs = xa_mac_adt_sub_disj_args(xa_mac_pat_dist_ors([Fpat], nil, 0), nil),
            Vnames = lists:reverse(xa_mac_avl_vals_stk([xa_mac_pat_flat_vars_loop(Fargs, true, Stbl, nil)], nil)),
            xa_mac_or_bind_once(Fdisjs, Vsym, true, Vnames, Hasg, Guard, Body, NextAcc, Stbl, Gid, true)
    end.

%% Bounded AST node counter. Walk each cdr spine directly and queue only nested pair heads.
xa_mac_count_nodes_spine(E, Stk, Cnt, Maxcnt) ->
    case (Cnt > Maxcnt) of
        true -> Cnt;
        false -> case (not (is_list(E) andalso E =/= [])) of
            true -> xa_mac_count_nodes_lim(Stk, (Cnt + 1), Maxcnt);
            false -> case al_pairp(al_car(E)) of
                true -> xa_mac_count_nodes_spine(al_cdr(E), al_cons(al_car(E), Stk), (Cnt + 1), Maxcnt);
                false -> xa_mac_count_nodes_spine(al_cdr(E), Stk, (Cnt + 2), Maxcnt)
            end
        end
    end.

%% Bounded explicit-stack AST node counter used to short-circuit sandbox size checks.
xa_mac_count_nodes_lim(Stk, Cnt, Maxcnt) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Cnt;
        false -> case (Cnt > Maxcnt) of
            true -> Cnt;
            false -> xa_mac_count_nodes_spine(al_car(Stk), al_cdr(Stk), Cnt, Maxcnt)
        end
    end.

%% Enforces the sandbox expansion size limit (`__sbx_nodelim`) to block exponential macro-expansion bombs.
xa_mac_sbx_chk(Expr, Stbl) ->
    Hit = xa_avl_get("__sbx_nodelim", Stbl),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> true;
        false ->
            Lim = al_cdr(Hit),
            case (xa_mac_count_nodes_lim([Expr], 0, Lim) > Lim) of
                true -> error("Sandbox error: expanded expression too large");
                false -> true
            end
    end.

%% Right-folds multiple sub-clauses for the same ADT variant into a fallback chain ending at `elsebody`.
xa_mac_adt_subchain_loop(Rsubs, Vsym, Stbl, Gid, Acc) ->
    case (Rsubs =:= nil orelse Rsubs =:= []) of
        true -> al_cons(Acc, Gid);
        false ->
            Sc = al_car(Rsubs),
            Fargs = al_nth(0, Sc),
            Hasg = al_nth(1, Sc),
            Guard = al_nth(2, Sc),
            Body = xa_mac_mk_progn(al_nth(3, Sc)),
            Sr = xa_mac_adt_sub_one(Fargs, Hasg, Guard, Body, Vsym, Stbl, Gid, Acc),
            _Chk = xa_mac_sbx_chk(al_car(Sr), Stbl),
            xa_mac_adt_subchain_loop(al_cdr(Rsubs), Vsym, Stbl, al_cdr(Sr), al_car(Sr))
    end.

%% Emits `case` jump-table arms per ADT variant with runtime arity-corruption guards and fast direct `let` bindings.
xa_mac_adt_build_arms(Vmeta, Vcls, Vsym, Stbl, Elsebody, Gid, Arms) ->
    case (Vmeta =:= nil orelse Vmeta =:= []) of
        true -> al_cons(lists:reverse(Arms), Gid);
        false ->
            Vent = al_car(Vmeta),
            Vname = al_nth(0, Vent),
            Tagk = al_nth(1, Vent),
            Exp = xa_list_len(al_nth(2, Vent)),
            Subs = xa_mac_adt_collect_subs(Vcls, Vname, nil),
            case (Subs =:= nil orelse Subs =:= []) of
                true -> xa_mac_adt_build_arms(al_cdr(Vmeta), Vcls, Vsym, Stbl, Elsebody, Gid, Arms);
                false ->
                    S0 = al_car(Subs),
                    case (al_null(al_cdr(Subs)) andalso
                        al_null(al_nth(1, S0)) andalso
                        al_truthy(xa_mac_adt_simple_fields_p(al_nth(0, S0), Stbl))) of
                        true ->
                            Bnds = xa_mac_adt_build_bnds(al_nth(0, S0), Vsym, 1, Vname, Stbl, nil),
                            Bexpr = xa_mac_mk_progn(al_nth(3, S0)),
                            Armbody0 = case (Bnds =:= nil orelse Bnds =:= []) of
                                true -> Bexpr;
                                false -> ['let', Bnds, Bexpr]
                            end,
                            Armbody = [
                                'if',
                                ['__xa_b_fx=', ['__xa_b_vec-len', Vsym], (Exp + 1)],
                                Armbody0,
                                ['__xa_b_error', "Match error: corrupted ADT arity"]
                            ],
                            Arm = [[Tagk], Armbody],
                            xa_mac_adt_build_arms(al_cdr(Vmeta), Vcls, Vsym, Stbl, Elsebody, Gid, al_cons(Arm, Arms));
                        false ->
                            Cr = xa_mac_adt_subchain_loop(
                                lists:reverse(Subs),
                                Vsym,
                                xa_avl_put(" ?mvar", Vname, Stbl),
                                Gid,
                                Elsebody
                            ),
                            Armbody_1 = [
                                'if',
                                ['__xa_b_fx=', ['__xa_b_vec-len', Vsym], (Exp + 1)],
                                al_car(Cr),
                                ['__xa_b_error', "Match error: corrupted ADT arity"]
                            ],
                            Arm_1 = [[Tagk], Armbody_1],
                            xa_mac_adt_build_arms(al_cdr(Vmeta), Vcls, Vsym, Stbl, Elsebody, al_cdr(Cr), al_cons(Arm_1, Arms))
                    end
            end
    end.

%% Pushes `or`-pattern alternatives onto the duplicate-variable checker worklist, capping expansion at 64 branches.
xa_mac_pat_dup_push_or(Args, Rem, Seen, Alts, Brcnt) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(Alts, Brcnt);
        false ->
            Nb = (Brcnt + 1),
            case (Nb > 64) of
                true -> error("Match error: pattern or-expansion limit exceeded");
                false ->
                    xa_mac_pat_dup_push_or(
                        al_cdr(Args),
                        Rem,
                        Seen,
                        al_cons(al_cons(al_cons(al_car(Args), Rem), Seen), Alts),
                        Nb
                    )
            end
    end.

%% Explicit-stack checker verifying no match pattern binds the same variable twice along any `or` path.
xa_mac_pat_dup_loop(Stk, Seen, Alts, AllowAdt, Stbl, Brcnt, Orsteps, Steps) ->
    case (Steps > 65536) of
        true -> error("Match pattern complexity limit exceeded");
        false ->
            Nsteps = (Steps + 1),
            case (Stk =:= nil orelse Stk =:= []) of
                true ->
                    case (Alts =:= nil orelse Alts =:= []) of
                        true -> true;
                        false ->
                            Nx = al_car(Alts),
                            xa_mac_pat_dup_loop(al_car(Nx), al_cdr(Nx), al_cdr(Alts), AllowAdt, Stbl, Brcnt, Orsteps, Nsteps)
                    end;
                false ->
                    P = al_car(Stk),
                    Rem = al_cdr(Stk),
                    case al_truthy(case al_truthy(xa_mac_pat_is_var_p(P)) of
                        true ->
                            case al_truthy(AllowAdt) of
                                true -> al_null(xa_sb_has_p(("__data_var:" ++ string:lowercase(al_str(P))), Stbl));
                                false -> true
                            end;
                        false -> nil
                    end) of
                        true -> Nm = al_str(P),
                        Low = string:lowercase(Nm),
                        case (not al_null(xa_sb_has_p(Low, Seen))) of
                            true -> error(("Match error: duplicate pattern variable " ++ Nm));
                            false -> xa_mac_pat_dup_loop(Rem, xa_avl_put(Low, true, Seen), Alts, AllowAdt, Stbl, Brcnt, Orsteps, Nsteps)
                        end;
                        false -> case al_null((is_list(P) andalso P =/= [])) of
                            true -> xa_mac_pat_dup_loop(Rem, Seen, Alts, AllowAdt, Stbl, Brcnt, Orsteps, Nsteps);
                            false -> Hd = al_car(P),
                            case al_null(is_atom(Hd)) of
                                true -> xa_mac_pat_dup_loop(Rem, Seen, Alts, AllowAdt, Stbl, Brcnt, Orsteps, Nsteps);
                                false ->
                                    Hn = string:lowercase(al_str(Hd)),
                                    case al_null(xa_proper_list_p(al_cdr(P))) of
                                        true -> error(case (Hn =:= "or") of
    true -> "match: invalid or pattern";
    false -> "match: invalid pattern list"
end);
                                        false -> case (Hn =:= "quote") of
                                            true -> case (al_pairp(al_cdr(P)) andalso al_null(al_cdr(al_cdr(P)))) of
                                                true -> xa_mac_pat_dup_loop(Rem, Seen, Alts, AllowAdt, Stbl, Brcnt, Orsteps, Nsteps);
                                                false -> error("Match error: quote pattern expects 1 argument")
                                            end;
                                            false -> case (Hn =:= "__xa_vec_lit") of
                                                true -> xa_mac_pat_dup_loop(Rem, Seen, Alts, AllowAdt, Stbl, Brcnt, Orsteps, Nsteps);
                                                false -> case (Hn =:= "or") of
                                                    true -> Nos = (Orsteps + 1),
                                                    case (Nos > 512) of
                                                        true -> error("Match error: pattern or-expansion limit exceeded");
                                                        false -> case al_null(al_cdr(P)) of
                                                            true -> xa_mac_pat_dup_loop(Rem, Seen, Alts, AllowAdt, Stbl, Brcnt, Nos, Nsteps);
                                                            false -> Pr = xa_mac_pat_dup_push_or(al_cdr(al_cdr(P)), Rem, Seen, Alts, Brcnt),
                                                            xa_mac_pat_dup_loop(
                                                                al_cons(al_car(al_cdr(P)), Rem),
                                                                Seen,
                                                                al_car(Pr),
                                                                AllowAdt,
                                                                Stbl,
                                                                al_cdr(Pr),
                                                                Nos,
                                                                Nsteps
                                                            )
                                                        end
                                                    end;
                                                    false -> xa_mac_pat_dup_loop(
                                                        xa_rev_prepend(al_cdr(P), Rem),
                                                        Seen,
                                                        Alts,
                                                        AllowAdt,
                                                        Stbl,
                                                        Brcnt,
                                                        Orsteps,
                                                        Nsteps
                                                    )
                                                end
                                            end
                                        end
                                    end
                            end
                        end
                    end
            end
    end.

%% Enforces duplicate-variable and `or`-variable-consistency invariants across every clause of a `match`.
xa_mac_check_clause_dups(Scls, AllowAdt, Stbl) ->
    case (Scls =:= nil orelse Scls =:= []) of
        true -> true;
        false ->
            Cl = al_car(Scls),
            _Ok = case (is_list(Cl) andalso Cl =/= []) of
                true -> xa_mac_pat_dup_loop([al_car(Cl)], nil, nil, AllowAdt, Stbl, 1, 0, 0);
                false -> true
            end,
            _Orok = case (is_list(Cl) andalso Cl =/= []) of
                true -> xa_mac_check_or_vars_pat(al_car(Cl), AllowAdt, Stbl);
                false -> true
            end,
            xa_mac_check_clause_dups(al_cdr(Scls), AllowAdt, Stbl)
    end.

%% Tests whether an ADT `or`-pattern spans more than one variant, disabling single-variant `case` grouping.
xa_mac_adt_or_multi_p(Alts, Seen) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> nil;
        false ->
            P = al_car(Alts),
            case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P))) of
                true -> Hn = string:lowercase(al_str(al_car(P))),
                case (Hn =:= "or") of
                    true -> xa_mac_adt_or_multi_p(xa_append_fast(al_cdr(P), al_cdr(Alts)), Seen);
                    false -> case (Seen =:= nil orelse Seen =:= []) of
                        true -> xa_mac_adt_or_multi_p(al_cdr(Alts), Hn);
                        false -> case (Hn =:= Seen) of
                            true -> xa_mac_adt_or_multi_p(al_cdr(Alts), Seen);
                            false -> true
                        end
                    end
                end;
                false -> case is_atom(P) of
                    true -> Sn = string:lowercase(al_str(P)),
                    case (Seen =:= nil orelse Seen =:= []) of
                        true -> xa_mac_adt_or_multi_p(al_cdr(Alts), Sn);
                        false -> case (Sn =:= Seen) of
                            true -> xa_mac_adt_or_multi_p(al_cdr(Alts), Seen);
                            false -> true
                        end
                    end;
                    false -> true
                end
            end
    end.

%% Forces sequential lowering when grouping an OR arm by tag could change its guard or alternative order.
xa_mac_adt_needs_sequential_or_p(Vcls, Stbl) ->
    case (Vcls =:= nil orelse Vcls =:= []) of
        true -> nil;
        false ->
            Pat = al_nth(0, al_car(Vcls)),
            case ((is_list(Pat) andalso Pat =/= []) andalso
                is_atom(al_car(Pat)) andalso
                (string:lowercase(al_str(al_car(Pat))) =:= "or")) of
                true ->
                    case (al_truthy(al_nth(1, al_car(Vcls))) orelse al_truthy(xa_mac_adt_or_multi_p(al_cdr(Pat), nil))) of
                        true -> true;
                        false -> xa_mac_adt_needs_sequential_or_p(al_cdr(Vcls), Stbl)
                    end;
                false -> xa_mac_adt_needs_sequential_or_p(al_cdr(Vcls), Stbl)
            end
    end.

%% Counts unquoted occurrences of a placeholder symbol to check whether `case` arms fall back to the `else` expression.
xa_mac_count_sym_loop(Stk, Target, Cnt) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Cnt;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case (E =:= Target) of
                true -> xa_mac_count_sym_loop(Rem, Target, (Cnt + 1));
                false -> case (is_list(E) andalso E =/= []) of
                    true -> Hd = al_car(E),
                    case (is_atom(Hd) andalso
                        ((string:lowercase(al_str(Hd)) =:= "quote") orelse (al_str(Hd) =:= "__xa_vec_lit"))) of
                        true -> xa_mac_count_sym_loop(Rem, Target, Cnt);
                        false -> xa_mac_count_sym_loop([al_car(E) | al_cons(al_cdr(E), Rem)], Target, Cnt)
                    end;
                    false -> xa_mac_count_sym_loop(Rem, Target, Cnt)
                end
            end
    end.

%% Explicit-stack rewriter substituting the `else` placeholder symbol inside generated ADT `case` arms.
xa_mac_subst_sym_eval(Expr, Target, Rep, Kstk) ->
    case (Expr =:= Target) of
        true -> xa_mac_subst_sym_cont(Rep, Target, Rep, Kstk);
        false -> case (is_list(Expr) andalso Expr =/= []) of
            true -> Hd = al_car(Expr),
            case (is_atom(Hd) andalso
                ((string:lowercase(al_str(Hd)) =:= "quote") orelse (al_str(Hd) =:= "__xa_vec_lit"))) of
                true -> xa_mac_subst_sym_cont(Expr, Target, Rep, Kstk);
                false -> xa_mac_subst_sym_eval(Hd, Target, Rep, al_cons([0, al_cdr(Expr)], Kstk))
            end;
            false -> xa_mac_subst_sym_cont(Expr, Target, Rep, Kstk)
        end
    end.

%% Continuation step of `xa-mac-subst-sym-eval` rebuilding cons cells bottom-up.
xa_mac_subst_sym_cont(Val, Target, Rep, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            case (al_car(Fr) =:= 0) of
                true -> xa_mac_subst_sym_eval(al_nth(1, Fr), Target, Rep, al_cons([1, Val], Rem));
                false -> xa_mac_subst_sym_cont(al_cons(al_nth(1, Fr), Val), Target, Rep, Rem)
            end
    end.

%% Main `match` macro expander: typed matches and arms with record or type patterns go to `xa-mpat-expand-match`;
%% every other match expands exactly as before through `xa-mac-expand-match-base`.
xa_mac_expand_match(Scrut, Clauses, Stbl, Gid) ->
    Scls = xa_mac_split_all_clauses(Clauses, nil),
    Kind = xa_mpat_match_kind(Scls, Stbl),
    case (Kind =:= nil orelse Kind =:= []) of
        true -> xa_mac_expand_match_base(Scrut, xa_mpat_desyn_clauses(Clauses, nil), Stbl, Gid);
        false -> xa_mpat_expand_match(Scrut, Scls, Stbl, Gid, Kind)
    end.

%% Untyped `match` expander: validates patterns, checks ADT exhaustiveness, and emits a tag `case` table
%% or `if` chain.
xa_mac_expand_match_base(Scrut, Clauses, Stbl0, Gid0) ->
    Scls0 = xa_mac_split_all_clauses(Clauses, nil),
    Adt = xa_mac_adt_detect(Clauses, Stbl0),
    AllowAdt = case (not (Adt =:= nil orelse Adt =:= [])) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_mac_has_any_adt_p(Clauses, Stbl0)
    end,
    _Dup = xa_mac_check_clause_dups(Scls0, AllowAdt, Stbl0),
    Gp = xa_mac_gensym(Gid0),
    Vsym = al_car(Gp),
    Gid1 = al_cdr(Gp),
    Srt = xa_mac_scrut_rawt(Scrut, Stbl0),
    Stbl = case (Srt =:= nil orelse Srt =:= []) of
        true -> Stbl0;
        false -> xa_avl_put((" ?mvty:" ++ al_str(Vsym)), Srt, Stbl0)
    end,
    Res = case (Adt =:= nil orelse Adt =:= []) of
        true ->
            Cr = xa_mac_match_scls_loop(lists:reverse(Scls0), Vsym, AllowAdt, Stbl, Gid1, nil),
            al_cons(['let', [[Vsym, Scrut]], al_car(Cr)], al_cdr(Cr));
        false ->
            Tname = al_car(Adt),
            Vmeta = al_nth(1, Adt),
            Scls = xa_mac_adt_norm_scls(Scls0, nil),
            Vres = xa_mac_adt_validate_scls(Scls, Tname, Stbl, nil, nil, nil, nil, true),
            Seen = al_nth(0, Vres),
            Haswild = al_nth(1, Vres),
            Canjtbl = al_nth(2, Vres),
            Targs = xa_mac_scrut_targs(Scrut, Tname, Stbl),
            _Ok = case (Haswild =:= nil orelse Haswild =:= []) of
                true -> xa_mac_adt_check_exhaust(Vmeta, Seen, Tname, Scls, Targs, Stbl);
                false -> true
            end,
            Sp = case al_truthy(Canjtbl) of
                true -> xa_mac_adt_split_wilds(Scls, Stbl, nil);
                false -> nil
            end,
            case ((Canjtbl =:= nil orelse Canjtbl =:= []) orelse
                al_truthy(xa_mac_adt_needs_sequential_or_p(al_car(Sp), Stbl))) of
                true ->
                    Cr_1 = xa_mac_match_scls_loop(
                        lists:reverse(Scls),
                        Vsym,
                        true,
                        Stbl,
                        Gid1,
                        case al_truthy(Haswild) of
                            true -> nil;
                            false -> ['__xa_b_error', "Match failure"]
                        end
                    ),
                    al_cons(['let', [[Vsym, Scrut]], al_car(Cr_1)], al_cdr(Cr_1));
                false ->
                    Vcls = al_car(Sp),
                    Wcls = al_cdr(Sp),
                    Egp = xa_mac_gensym(Gid1),
                    Esym = al_car(Egp),
                    Ar = xa_mac_adt_build_arms(Vmeta, Vcls, Vsym, Stbl, Esym, al_cdr(Egp), nil),
                    Scnt = xa_mac_count_sym_loop([al_car(Ar)], Esym, 0),
                    case ((Scnt > 0) andalso (not (Wcls =:= nil orelse Wcls =:= []))) of
                        true ->
                            Cr_2 = xa_mac_match_scls_loop(
                                lists:reverse(Scls),
                                Vsym,
                                true,
                                Stbl,
                                al_cdr(Egp),
                                case al_truthy(Haswild) of
                                    true -> nil;
                                    false -> ['__xa_b_error', "Match failure"]
                                end
                            ),
                            al_cons(['let', [[Vsym, Scrut]], al_car(Cr_2)], al_cdr(Cr_2));
                        false ->
                            Er = case (Wcls =:= nil orelse Wcls =:= []) of
                                true -> al_cons(['__xa_b_error', "Match failure"], al_cdr(Ar));
                                false ->
                                    xa_mac_match_scls_loop(
                                        lists:reverse(Wcls),
                                        Vsym,
                                        true,
                                        Stbl,
                                        al_cdr(Ar),
                                        case al_truthy(Haswild) of
                                            true -> nil;
                                            false -> ['__xa_b_error', "Match failure"]
                                        end
                                    )
                            end,
                            Elsebody = al_car(Er),
                            Arms2 = case (Scnt =:= 0) of
                                true -> al_car(Ar);
                                false -> xa_mac_subst_sym_eval(al_car(Ar), Esym, Elsebody, nil)
                            end,
                            Tagexpr = [
                                'if',
                                ['and', ['__xa_b_vecp', Vsym], ['__xa_b_fx>=', ['__xa_b_vec-len', Vsym], 1]],
                                ['__xa_b_vec-ref', Vsym, 0],
                                -1
                            ],
                            Caseexpr = ['case' | al_cons(Tagexpr, xa_append_fast(Arms2, [['else', Elsebody]]))],
                            al_cons(['let', [[Vsym, Scrut]], Caseexpr], al_cdr(Er))
                    end
            end
    end,
    _Chk = xa_mac_sbx_chk(al_car(Res), Stbl),
    Res.

%% Explicit-stack continuation helper recursively macro-expanding every element of a list.
xa_mac_rw_list(Xs, Kstk, Stbl, Gid) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_mac_rw_cont(nil, Kstk, Stbl, Gid);
        false -> xa_mac_rw_eval(al_car(Xs), al_cons([0, nil, al_cdr(Xs)], Kstk), Stbl, Gid)
    end.

%% Explicit-stack continuation helper macro-expanding `case` clause bodies while leaving key datums intact.
%% Delegates to `xa-mac-rw-clauses-mode` with `pat-p` nil so literal `case` datum keys never shadow `map`.
xa_mac_rw_clauses(Cls, Kstk, Stbl, Gid) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_mac_rw_cont(nil, Kstk, Stbl, Gid);
        false -> xa_mac_rw_clauses_mode(Cls, nil, Kstk, Stbl, Gid)
    end.

%% Validates a typed `let`/`let*` binder `((x T) init)` and returns `(unique-base . raw-type)` so macro
%% expansion preserves the declared type for `xa-gtyp-*` checking.
%% Strips a leading `!` from a unique container type symbol or parameterized form (for `(? !T)` binders).
% local
xa_strip_uniq_type(Typ) ->
    case is_atom(Typ) of
        true -> al_sym(al_sub(al_str(Typ), 1, al_len(al_str(Typ))));
        false -> case ((is_list(Typ) andalso Typ =/= []) andalso is_atom(al_car(Typ))) of
            true -> al_cons(al_sym(al_sub(al_str(al_car(Typ)), 1, al_len(al_str(al_car(Typ))))), al_cdr(Typ));
            false -> Typ
        end
    end.

%% Validates a typed `let`/`let*` binder `((x T) init)` and returns `(cons utyp stripped-type)` (`utyp` is the
%% base container name for `!T` and `(? !T)`, else nil).
xa_mac_rw_bnd_type_in(B, Stbl) ->
    case ((is_list(B) andalso B =/= []) andalso al_pairp(al_car(B))) of
        true ->
            Lhs = al_car(B),
            case (al_null(is_atom(al_car(Lhs))) orelse
                al_null(al_pairp(al_cdr(Lhs))) orelse
                (not al_null(al_cdr(al_cdr(Lhs))))) of
                true -> error("Invalid typed binding in let/let*");
                false ->
                    Rawt = al_nth(1, Lhs),
                    _Vchk = xa_chk_not_values_type(Rawt),
                    Fntp = case (Stbl =:= nil orelse Stbl =:= []) of
                        true -> nil;
                        false ->
                            H = xa_avl_get("__fn_tparams", Stbl),
                            case (H =:= nil orelse H =:= []) of
                                true -> nil;
                                false -> al_cdr(H)
                            end
                    end,
                    OptU = case (is_list(Rawt) andalso Rawt =/= []) of
                        true ->
                            case is_atom(al_car(Rawt)) of
                                true ->
                                    case (al_str(al_car(Rawt)) =:= "?") of
                                        true ->
                                            case al_pairp(al_cdr(Rawt)) of
                                                true ->
                                                    case al_null(al_cdr(al_cdr(Rawt))) of
                                                        true ->
                                                            xa_type_is_unique_p(al_nth(1, Rawt));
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
                    ChkT = case al_truthy(OptU) of
                        true -> ['?', xa_strip_uniq_type(al_nth(1, Rawt))];
                        false -> Rawt
                    end,
                    _Chk = xa_norm_type_val_in(ChkT, Stbl, nil, Fntp, true),
                    _Bchk = xa_bor_chk_not_here(Rawt),
                    Utyp = case al_truthy(OptU) of
                        true -> xa_type_unique_base(al_nth(1, Rawt));
                        false -> case al_truthy(xa_type_is_unique_p(Rawt)) of
                            true -> xa_type_unique_base(Rawt);
                            false -> nil
                        end
                    end,
                    al_cons(Utyp, ChkT)
            end;
        false -> nil
    end.

%% Validates a typed `let`/`let*` binder `((x T) init)` and returns the base container name when `T` is `!T`.
xa_mac_rw_bnd_unique_in(B, Stbl) ->
    Ti = xa_mac_rw_bnd_type_in(B, Stbl),
    case (Ti =:= nil orelse Ti =:= []) of
        true -> nil;
        false -> al_car(Ti)
    end.

%% Explicit-stack macro rewriter for `let`/`let*` that strips/checks binder types and tags `!T` bindings
%% with `__xa_uniq`.
xa_mac_rw_let(Hd, Args, Kstk, Stbl, Gid) ->
    Bnds = al_car(Args),
    Body = al_cdr(Args),
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> xa_mac_rw_list(Body, al_cons([1, [Hd, nil]], Kstk), Stbl, Gid);
        false ->
            B0 = al_car(Bnds),
            xa_mac_rw_eval(
                al_nth(1, B0),
                al_cons([2, Hd, nil, al_cdr(Bnds), Body, xa_mac_bnd_var(B0), xa_mac_rw_bnd_type_in(B0, Stbl)], Kstk),
                Stbl,
                Gid
            )
    end.

%% Explicit-stack macro rewriter expanding all test and body expressions of a `cond` form.
xa_mac_rw_cond(Hd, Args, Kstk, Stbl, Gid) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> xa_mac_rw_cont([Hd], Kstk, Stbl, Gid);
        false ->
            K1 = al_cons([1, [Hd]], Kstk),
            xa_mac_rw_list(al_car(Args), al_cons([3, nil, al_cdr(Args)], K1), Stbl, Gid)
    end.

%% Parses `recv-match` clauses (patterns, `:when` guards, and final `((:after ms) ...)` timeout) with syntax checks.
xa_mac_parse_recv_raw(Clauses, SeenAfter, Pcls, AfterSpec) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> case ((Pcls =:= nil orelse Pcls =:= []) andalso (SeenAfter =:= nil orelse SeenAfter =:= [])) of
            true -> error("recv-match: expected at least one clause");
            false -> [lists:reverse(Pcls), SeenAfter, AfterSpec]
        end;
        false -> case al_null((is_list(Clauses) andalso Clauses =/= [])) of
            true -> error("Malformed recv-match: improper argument list");
            false -> Cl = al_car(Clauses),
            case (al_null((is_list(Cl) andalso Cl =/= [])) orelse al_null(xa_proper_list_p(Cl))) of
                true -> error("recv-match: invalid clause");
                false -> case al_truthy(SeenAfter) of
                    true -> error("recv-match: :after clause must be last");
                    false -> C0 = al_car(Cl),
                    case (is_atom(C0) andalso (string:lowercase(al_str(C0)) =:= ":after")) of
                        true -> error("recv-match: :after clause must be ((:after timeout-ms) body...)");
                        false -> case ((is_list(C0) andalso C0 =/= []) andalso
                            is_atom(al_car(C0)) andalso
                            (string:lowercase(al_str(al_car(C0))) =:= ":after")) of
                            true -> case (al_null(al_pairp(al_cdr(C0))) orelse (not al_null(al_cdr(al_cdr(C0))))) of
                                true -> error("recv-match: :after expects 1 timeout expression");
                                false -> xa_mac_parse_recv_raw(al_cdr(Clauses), true, Pcls, al_cons(al_nth(1, C0), al_cdr(Cl)))
                            end;
                            false -> Crest = al_cdr(Cl),
                            case ((is_list(Crest) andalso Crest =/= []) andalso
                                is_atom(al_car(Crest)) andalso
                                (string:lowercase(al_str(al_car(Crest))) =:= ":when")) of
                                true ->
                                    case al_null(al_pairp(al_cdr(Crest))) of
                                        true -> error("recv-match: :when expects guard expression");
                                        false ->
                                            Item = [xa_mac_norm_top_else(C0), true, al_nth(1, Crest), al_cdr(al_cdr(Crest))],
                                            xa_mac_parse_recv_raw(al_cdr(Clauses), nil, al_cons(Item, Pcls), AfterSpec)
                                    end;
                                false ->
                                    Item_1 = [xa_mac_norm_top_else(C0), nil, true, Crest],
                                    xa_mac_parse_recv_raw(al_cdr(Clauses), nil, al_cons(Item_1, Pcls), AfterSpec)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Encodes parsed `recv-match` clauses as pseudo-clauses so `xa-mac-rw-clauses` expands guards and bodies uniformly.
xa_mac_recv_to_clauses_loop(Pcls, Acc) ->
    case (Pcls =:= nil orelse Pcls =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Cl = al_car(Pcls),
            Enc = [[al_car(Cl), al_nth(1, Cl)] | al_cons(al_nth(2, Cl), al_nth(3, Cl))],
            xa_mac_recv_to_clauses_loop(al_cdr(Pcls), al_cons(Enc, Acc))
    end.

%% Appends any `:after` timeout arm under `__xa_after_tag` onto the encoded `recv-match` clause list.
xa_mac_recv_to_clauses(Parsed) ->
    Base = xa_mac_recv_to_clauses_loop(al_car(Parsed), nil),
    case al_truthy(al_nth(1, Parsed)) of
        true -> xa_append_fast(Base, [al_cons(['__xa_after_tag'], al_nth(2, Parsed))]);
        false -> Base
    end.

%% Scans `recv-match` pattern heads for ADT variants to enable ADT pattern matching on mailbox messages.
xa_mac_adt_detect_recv(Pcls, Stbl) ->
    case (Pcls =:= nil orelse Pcls =:= []) of
        true -> nil;
        false ->
            Cl = al_car(Pcls),
            Hit = xa_mac_adt_detect_pat([al_car(al_car(Cl))], Stbl),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_mac_adt_detect_recv(al_cdr(Pcls), Stbl);
                false -> Hit
            end
    end.

%% Separates expanded `recv-match` pattern clauses from the optional `__xa_after_tag` timeout arm.
xa_mac_recv_split_after(Rws, Pacc) ->
    case (Rws =:= nil orelse Rws =:= []) of
        true -> [lists:reverse(Pacc), nil, nil];
        false ->
            Cl = al_car(Rws),
            case (al_car(al_car(Cl)) =:= '__xa_after_tag') of
                true -> [lists:reverse(Pacc), true, al_cdr(Cl)];
                false -> xa_mac_recv_split_after(al_cdr(Rws), al_cons(Cl, Pacc))
            end
    end.

%% Emits the AST loop restoring skipped message envelopes to the actor stash in original arrival order.
xa_mac_recv_stash_expr(Qsym, Sksym) ->
    [
        progn,
        [
            '__xa_while',
            ['__xa_b_pairp', Sksym],
            [
                progn,
                ['__xa_setq', Qsym, ['__xa_b_cons', ['__xa_b_car', Sksym], Qsym]],
                ['__xa_setq', Sksym, ['__xa_b_cdr', Sksym]]
            ]
        ],
        ['__xa_recv_stash_put', Qsym]
    ].

%% Wraps a `recv-match` `:when` guard: installs the skipped, peeked and remaining stash envelopes in `TLS[65480]` FIFO
%% order (enveloping an MPSC message once), then reconciles the post-guard stash purely by envelope identity. The
%% installed view is cached in the view symbol (rsyms 10) and reused while it stays exact (skipping a message keeps
%% its content), so a scan of N messages whose guards all run builds the view once instead of N times.
xa_mac_recv_guard_wrap(Rguard, Rsyms, Gid) ->
    Mgsym = al_nth(0, Rsyms),
    Qsym = al_nth(1, Rsyms),
    Sksym = al_nth(2, Rsyms),
    Stlsym = al_nth(5, Rsyms),
    Q0oksym = al_nth(7, Rsyms),
    Mesym = al_nth(9, Rsyms),
    Vwsym = al_nth(10, Rsyms),
    G0 = xa_mac_gensym(Gid),
    Accsym = al_car(G0),
    G1 = xa_mac_gensym(al_cdr(G0)),
    Tmpsym = al_car(G1),
    G2 = xa_mac_gensym(al_cdr(G1)),
    Savedsym = al_car(G2),
    G3 = xa_mac_gensym(al_cdr(G2)),
    Gvsym = al_car(G3),
    G4 = xa_mac_gensym(al_cdr(G3)),
    Postsym = al_car(G4),
    G5 = xa_mac_gensym(al_cdr(G4)),
    Sfsym = al_car(G5),
    G6 = xa_mac_gensym(al_cdr(G5)),
    Cursym = al_car(G6),
    G7 = xa_mac_gensym(al_cdr(G6)),
    Nsksym = al_car(G7),
    BuildSaved = [
        'let',
        [[Accsym, ['__xa_b_cons', Mesym, Qsym]], [Tmpsym, Sksym]],
        [
            '__xa_while',
            ['__xa_b_pairp', Tmpsym],
            [
                progn,
                ['__xa_setq', Accsym, ['__xa_b_cons', ['__xa_b_car', Tmpsym], Accsym]],
                ['__xa_setq', Tmpsym, ['__xa_b_cdr', Tmpsym]]
            ]
        ],
        Accsym
    ],
    Reconcile = [
        'let',
        [[Sfsym, Savedsym], [Cursym, Postsym], [Nsksym, nil]],
        ['__xa_setq', Q0oksym, nil],
        ['__xa_setq', Vwsym, nil],
        [
            '__xa_while',
            ['and', ['__xa_b_pairp', Cursym], ['__xa_b_not', ['__xa_b_eq', ['__xa_b_car', Sfsym], Mesym]]],
            [
                'if',
                ['__xa_b_eq', ['__xa_b_car', Cursym], ['__xa_b_car', Sfsym]],
                [
                    progn,
                    ['__xa_setq', Nsksym, ['__xa_b_cons', ['__xa_b_car', Cursym], Nsksym]],
                    ['__xa_setq', Cursym, ['__xa_b_cdr', Cursym]],
                    ['__xa_setq', Sfsym, ['__xa_b_cdr', Sfsym]]
                ],
                ['__xa_setq', Sfsym, ['__xa_b_cdr', Sfsym]]
            ]
        ],
        ['__xa_setq', Sksym, Nsksym],
        [
            'if',
            ['and', ['__xa_b_pairp', Cursym], ['__xa_b_eq', ['__xa_b_car', Cursym], Mesym]],
            ['__xa_setq', Qsym, ['__xa_b_cdr', Cursym]],
            [progn, ['__xa_setq', Stlsym, true], ['__xa_setq', Qsym, Cursym]]
        ]
    ],
    Wrapped = [
        progn,
        ['if', Mesym, nil, ['__xa_setq', Mesym, ['__xa_b_cons', Mgsym, nil]]],
        [
            'let',
            [[Savedsym, [progn, ['if', Vwsym, nil, ['__xa_setq', Vwsym, BuildSaved]], Vwsym]]],
            ['__xa_recv_stash_put', Savedsym],
            [
                'let',
                [[Gvsym, Rguard]],
                [
                    'let',
                    [[Postsym, ['__xa_recv_stash_take']]],
                    ['if', ['__xa_b_eq', Postsym, Savedsym], nil, Reconcile]
                ],
                Gvsym
            ]
        ]
    ],
    al_cons(Wrapped, al_cdr(G7)).

%% Checks whether any parsed `recv-match` pattern clause carries a `:when` guard.
xa_mac_recv_has_guard_p(Pcls) ->
    case (Pcls =:= nil orelse Pcls =:= []) of
        true -> nil;
        false -> case al_truthy(al_nth(1, al_car(al_car(Pcls)))) of
            true -> true;
            false -> xa_mac_recv_has_guard_p(al_cdr(Pcls))
        end
    end.

%% Returns list of pattern variable symbols for a `recv-match` pattern.
xa_mac_recv_pvars(Pat, AllowAdt, Stbl) ->
    xa_mac_strs_to_syms(
        lists:reverse(xa_mac_avl_vals_stk([xa_mac_pat_flat_vars_loop([Pat], AllowAdt, Stbl, nil)], nil)),
        nil
    ).

%% Generates gensym capture temporaries for each pattern variable.
xa_mac_recv_gen_caps(Pvars, Gid, Acc) ->
    case (Pvars =:= nil orelse Pvars =:= []) of
        true -> al_cons(lists:reverse(Acc), Gid);
        false ->
            G = xa_mac_gensym(Gid),
            xa_mac_recv_gen_caps(al_cdr(Pvars), al_cdr(G), al_cons(al_car(G), Acc))
    end.

%% Builds `__xa_setq` capture chain copying pattern variables into their capture temps.
xa_mac_recv_cap_setqs(Pvars, Caps, Acc) ->
    case (Pvars =:= nil orelse Pvars =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_mac_recv_cap_setqs(
                al_cdr(Pvars),
                al_cdr(Caps),
                al_cons(['__xa_setq', al_car(Caps), al_car(Pvars)], Acc)
            )
    end.

%% Accumulates `(cap nil)` let-bindings for capture temporaries.
xa_mac_recv_acc_capbnds(Caps, Acc) ->
    case (Caps =:= nil orelse Caps =:= []) of
        true -> Acc;
        false -> xa_mac_recv_acc_capbnds(al_cdr(Caps), al_cons([al_car(Caps), nil], Acc))
    end.

%% Zips pattern variable symbols and capture temps into `((v1 cap1) ...)` let-bindings.
xa_mac_recv_zip_bnds(Pvars, Caps, Acc) ->
    case (Pvars =:= nil orelse Pvars =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_mac_recv_zip_bnds(al_cdr(Pvars), al_cdr(Caps), al_cons([al_car(Pvars), al_car(Caps)], Acc))
    end.

%% Wraps a clause body in a `let` rebinding pattern variables from their capture temporaries.
xa_mac_recv_rebind_body(Pvars, Caps, Bexpr) ->
    case (Pvars =:= nil orelse Pvars =:= []) of
        true -> Bexpr;
        false -> ['let', xa_mac_recv_zip_bnds(Pvars, Caps, nil), Bexpr]
    end.

%% Tail-recursively folds reversed dispatch entries into an `if`-chain dispatching on `armsym`.
xa_mac_recv_build_dispatch_loop(Rdinfo, Armsym, Acc) ->
    case (Rdinfo =:= nil orelse Rdinfo =:= []) of
        true -> Acc;
        false ->
            Entry = al_car(Rdinfo),
            Aidx = al_car(Entry),
            Pvars = al_nth(1, Entry),
            Caps = al_nth(2, Entry),
            Bexpr = al_nth(3, Entry),
            Rbody = xa_mac_recv_rebind_body(Pvars, Caps, Bexpr),
            xa_mac_recv_build_dispatch_loop(
                al_cdr(Rdinfo),
                Armsym,
                ['if', ['__xa_b_eq', Armsym, Aidx], Rbody, Acc]
            )
    end.

%% Builds an `if`-chain dispatching on `armsym` to evaluate each clause body in tail position.
%% When `has-fb` is nil, the last arm becomes the unconditional else branch (no dead-nil residual).
xa_mac_recv_build_dispatch(Dinfo, Armsym, HasFb, Fallback) ->
    case (Dinfo =:= nil orelse Dinfo =:= []) of
        true -> Fallback;
        false ->
            Rd = lists:reverse(Dinfo),
            case al_truthy(HasFb) of
                true -> xa_mac_recv_build_dispatch_loop(Rd, Armsym, Fallback);
                false ->
                    LastE = al_car(Rd),
                    LastBody = xa_mac_recv_rebind_body(al_nth(1, LastE), al_nth(2, LastE), al_nth(3, LastE)),
                    xa_mac_recv_build_dispatch_loop(al_cdr(Rd), Armsym, LastBody)
            end
    end.

%% Compiles `recv-match` arms with TCO: pattern tests capture variables and set an arm index inside the loop,
%% then clause bodies execute in tail position after the loop via dispatch on the arm index.
xa_mac_recv_clauses_loop(Rcls, Rsyms, AnyG, AllowAdt, Stbl, Gid, Acc, Aidx, Dacc, Capbnds) ->
    case (Rcls =:= nil orelse Rcls =:= []) of
        true ->
            Mexpr = case (Acc =:= nil orelse Acc =:= []) of
                true -> nil;
                false -> case al_null(al_cdr(Acc)) of
                    true -> al_car(Acc);
                    false -> al_cons('or', Acc)
                end
            end,
            [Mexpr, Gid, lists:reverse(Dacc), lists:reverse(Capbnds)];
        false ->
            Mgsym = al_nth(0, Rsyms),
            Qsym = al_nth(1, Rsyms),
            Sksym = al_nth(2, Rsyms),
            Rssym = al_nth(3, Rsyms),
            Dnsym = al_nth(4, Rsyms),
            Stlsym = al_nth(5, Rsyms),
            Q0sym = al_nth(6, Rsyms),
            Q0oksym = al_nth(7, Rsyms),
            Fromqsym = al_nth(8, Rsyms),
            Cl = al_car(Rcls),
            Hdr = al_car(Cl),
            Pat = al_car(Hdr),
            Hasg = al_nth(1, Hdr),
            Rguard0 = al_car(al_cdr(Cl)),
            Rbody = al_cdr(al_cdr(Cl)),
            _Dup = xa_mac_pat_dup_loop([Pat], nil, nil, AllowAdt, Stbl, 1, 0, 0),
            _Orok = xa_mac_check_or_vars_pat(Pat, AllowAdt, Stbl),
            Bexpr0 = xa_mac_mk_progn(Rbody),
            Pvars = xa_mac_recv_pvars(Pat, AllowAdt, Stbl),
            Gc = xa_mac_recv_gen_caps(Pvars, Gid, nil),
            Caps = al_car(Gc),
            Gid1 = al_cdr(Gc),
            CapSetqs = xa_mac_recv_cap_setqs(Pvars, Caps, nil),
            Act = [progn | al_cons([
    'if',
    ['and', ['__xa_b_not', Fromqsym], Q0oksym],
    ['__xa_recv_stash_put', Q0sym],
    xa_mac_recv_stash_expr(Qsym, Sksym)
], xa_append_fast(CapSetqs, [['__xa_setq', Rssym, Aidx], ['__xa_setq', Dnsym, true], true]))],
            Gw = case al_truthy(Hasg) of
                true -> xa_mac_recv_guard_wrap(Rguard0, Rsyms, Gid1);
                false -> al_cons(Rguard0, Gid1)
            end,
            Mr = xa_mac_match_clause_one(Pat, Hasg, al_car(Gw), Act, Mgsym, AllowAdt, Stbl, al_cdr(Gw), nil),
            ClExpr = case al_truthy(AnyG) of
                true -> ['if', Stlsym, nil, al_car(Mr)];
                false -> al_car(Mr)
            end,
            Dentry = [Aidx, Pvars, Caps, Bexpr0],
            NewCapbnds = xa_mac_recv_acc_capbnds(Caps, Capbnds),
            xa_mac_recv_clauses_loop(
                al_cdr(Rcls),
                Rsyms,
                AnyG,
                AllowAdt,
                Stbl,
                al_cdr(Mr),
                al_cons(ClExpr, Acc),
                (Aidx + 1),
                al_cons(Dentry, Dacc),
                NewCapbnds
            )
    end.

%% Emits the guarded `recv-match` mailbox drain run after each blocking pull: it invalidates the cached guard view and
%% moves up to 64 + (messages drained so far) further already-queued messages into the scan queue as envelopes, so the
%% view is rebuilt once per batch rather than once per message. Draining stops at an empty mailbox (never blocks).
xa_mac_recv_drain_exprs(Qsym, Q0oksym, Vwsym, Dtsym, Dasym, Dcsym, Dmsym, Dgsym) ->
    [
        ['__xa_setq', Vwsym, nil],
        [
            'let',
            [[Dasym, nil], [Dcsym, 0], [Dmsym, true]],
            [
                '__xa_while',
                Dmsym,
                [
                    'if',
                    ['__xa_b_fx<', Dcsym, ['__xa_b_fx+', Dtsym, 64]],
                    [
                        'let',
                        [[Dgsym, ['__xa_recv_mbox_raw', 0]]],
                        [
                            'if',
                            ['__xa_b_null', Dgsym],
                            ['__xa_setq', Dmsym, nil],
                            [
                                progn,
                                ['__xa_setq', Dasym, ['__xa_b_cons', ['__xa_b_cons', ['__xa_b_cdr', Dgsym], nil], Dasym]],
                                ['__xa_setq', Dcsym, ['__xa_b_fx+', Dcsym, 1]]
                            ]
                        ]
                    ],
                    ['__xa_setq', Dmsym, nil]
                ]
            ],
            [
                'if',
                ['__xa_b_null', Dasym],
                nil,
                [
                    progn,
                    ['__xa_setq', Qsym, ['__xa_b_reverse', Dasym]],
                    ['__xa_setq', Q0oksym, nil],
                    ['__xa_setq', Dtsym, ['__xa_b_fx+', Dtsym, Dcsym]]
                ]
            ]
        ]
    ].

%% Lowers `recv-match` into an actor mailbox-scanning `__xa_while` loop with TCO: clause bodies execute in tail
%% position after the loop via arm-index dispatch, enabling self-recursive actor loops without stack overflow.
xa_mac_expand_recv_match(Rws, Stbl, Gid) ->
    Sp = xa_mac_recv_split_after(Rws, nil),
    Pcls = al_car(Sp),
    Hasafter = al_nth(1, Sp),
    Aspec = al_nth(2, Sp),
    AnyG = xa_mac_recv_has_guard_p(Pcls),
    AllowAdt = case (not al_null(xa_mac_adt_detect_recv(Pcls, Stbl))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_mac_has_any_adt_recv(Pcls, Stbl)
    end,
    G0 = xa_mac_gensym(Gid),
    Dlsym = al_car(G0),
    G1 = xa_mac_gensym(al_cdr(G0)),
    Q0sym = al_car(G1),
    G2 = xa_mac_gensym(al_cdr(G1)),
    Qsym = al_car(G2),
    G3 = xa_mac_gensym(al_cdr(G2)),
    Q0oksym = al_car(G3),
    G4 = xa_mac_gensym(al_cdr(G3)),
    Fromqsym = al_car(G4),
    G5 = xa_mac_gensym(al_cdr(G4)),
    Sksym = al_car(G5),
    G6 = xa_mac_gensym(al_cdr(G5)),
    Rssym = al_car(G6),
    G7 = xa_mac_gensym(al_cdr(G6)),
    Dnsym = al_car(G7),
    G8 = xa_mac_gensym(al_cdr(G7)),
    Hvsym = al_car(G8),
    G9 = xa_mac_gensym(al_cdr(G8)),
    Mgsym = al_car(G9),
    G10 = xa_mac_gensym(al_cdr(G9)),
    Gotsym = al_car(G10),
    G11 = xa_mac_gensym(al_cdr(G10)),
    Stlsym = al_car(G11),
    G12 = xa_mac_gensym(al_cdr(G11)),
    Mesym = al_car(G12),
    G13 = case al_truthy(AnyG) of
        true -> xa_mac_gensym(al_cdr(G12));
        false -> G12
    end,
    Vwsym = case al_truthy(AnyG) of
        true -> al_car(G13);
        false -> nil
    end,
    Rsyms = [Mgsym, Qsym, Sksym, Rssym, Dnsym, Stlsym, Q0sym, Q0oksym, Fromqsym, Mesym, Vwsym],
    Cr = xa_mac_recv_clauses_loop(
        lists:reverse(Pcls),
        Rsyms,
        AnyG,
        AllowAdt,
        Stbl,
        al_cdr(G13),
        nil,
        1,
        nil,
        nil
    ),
    MatchExpr = al_car(Cr),
    Gd0 = case al_truthy(AnyG) of
        true -> xa_mac_gensym(al_nth(1, Cr));
        false -> nil
    end,
    Dtsym = case al_truthy(AnyG) of
        true -> al_car(Gd0);
        false -> nil
    end,
    Gd1 = case al_truthy(AnyG) of
        true -> xa_mac_gensym(al_cdr(Gd0));
        false -> nil
    end,
    Dasym = case al_truthy(AnyG) of
        true -> al_car(Gd1);
        false -> nil
    end,
    Gd2 = case al_truthy(AnyG) of
        true -> xa_mac_gensym(al_cdr(Gd1));
        false -> nil
    end,
    Dcsym = case al_truthy(AnyG) of
        true -> al_car(Gd2);
        false -> nil
    end,
    Gd3 = case al_truthy(AnyG) of
        true -> xa_mac_gensym(al_cdr(Gd2));
        false -> nil
    end,
    Dmsym = case al_truthy(AnyG) of
        true -> al_car(Gd3);
        false -> nil
    end,
    Gd4 = case al_truthy(AnyG) of
        true -> xa_mac_gensym(al_cdr(Gd3));
        false -> nil
    end,
    Dgsym = case al_truthy(AnyG) of
        true -> al_car(Gd4);
        false -> nil
    end,
    GidF = case al_truthy(AnyG) of
        true -> al_cdr(Gd4);
        false -> al_nth(1, Cr)
    end,
    DispatchInfo = al_nth(2, Cr),
    CaptureBnds = al_nth(3, Cr),
    Ams = case al_truthy(Hasafter) of
        true -> al_car(Aspec);
        false -> nil
    end,
    Abody = case al_truthy(Hasafter) of
        true -> xa_mac_mk_progn(al_cdr(Aspec));
        false -> nil
    end,
    AfterFallback = case al_truthy(Hasafter) of
        true -> Abody;
        false -> nil
    end,
    Dispatch = xa_mac_recv_build_dispatch(DispatchInfo, Rssym, Hasafter, AfterFallback),
    ToAct = [
        progn,
        [
            '__xa_recv_stash_put',
            ['if', Q0oksym, Q0sym, ['if', ['__xa_b_null', Sksym], nil, ['__xa_b_reverse', Sksym]]]
        ],
        ['__xa_setq', Rssym, 0],
        ['__xa_setq', Hvsym, nil],
        ['__xa_setq', Dnsym, true]
    ],
    PopOrWait = [
        'if',
        ['__xa_b_pairp', Qsym],
        [
            progn,
            ['__xa_setq', Mesym, ['__xa_b_car', Qsym]],
            ['__xa_setq', Mgsym, ['__xa_b_car', Mesym]],
            ['__xa_setq', Qsym, ['__xa_b_cdr', Qsym]],
            ['__xa_setq', Fromqsym, true],
            ['__xa_setq', Stlsym, nil],
            ['__xa_setq', Hvsym, true]
        ],
        [
            'let',
            [[Gotsym, ['__xa_recv_mbox_raw', Dlsym]]],
            [
                'if',
                ['__xa_b_null', Gotsym],
                ToAct,
                xa_append_fast(
                    [
                        progn,
                        ['__xa_setq', Mgsym, ['__xa_b_cdr', Gotsym]],
                        ['__xa_setq', Mesym, nil],
                        ['__xa_setq', Fromqsym, nil],
                        ['__xa_setq', Stlsym, nil],
                        ['__xa_setq', Hvsym, true]
                    ],
                    case al_truthy(AnyG) of
                        true -> xa_mac_recv_drain_exprs(Qsym, Q0oksym, Vwsym, Dtsym, Dasym, Dcsym, Dmsym, Dgsym);
                        false -> nil
                    end
                )
            ]
        ]
    ],
    SkipAct = [
        progn,
        ['if', Fromqsym, nil, ['__xa_setq', Q0oksym, nil]],
        ['__xa_setq', Sksym, ['__xa_b_cons', ['if', Mesym, Mesym, ['__xa_b_cons', Mgsym, nil]], Sksym]]
    ],
    Disp = case (MatchExpr =:= nil orelse MatchExpr =:= []) of
        true -> SkipAct;
        false ->
            [
                'if',
                MatchExpr,
                nil,
                case al_truthy(AnyG) of
                    true -> ['if', Stlsym, nil, SkipAct];
                    false -> SkipAct
                end
            ]
    end,
    Wloop = ['__xa_while', ['__xa_b_not', Dnsym], [progn, PopOrWait, ['if', Hvsym, Disp, nil]]],
    Form = [
        'let',
        [[Dlsym, ['__xa_recv_deadline', Ams]], [Q0sym, ['__xa_recv_stash_take']]],
        [
            'let',
            xa_append_fast(
                [
                    [Qsym, Q0sym],
                    [Q0oksym, true],
                    [Fromqsym, nil],
                    [Sksym, nil],
                    [Dnsym, nil],
                    [Rssym, nil],
                    [Hvsym, nil],
                    [Mgsym, nil],
                    [Mesym, nil],
                    [Stlsym, nil]
                ],
                xa_append_fast(
                    case al_truthy(AnyG) of
                        true -> [[Vwsym, Q0sym], [Dtsym, 0]];
                        false -> nil
                    end,
                    CaptureBnds
                )
            ),
            Wloop,
            Dispatch
        ]
    ],
    _Chk = xa_mac_sbx_chk(Form, Stbl),
    al_cons(Form, GidF).

%% Validates `par-let` binding list shapes and any typed/`!T` binder annotations before thunk generation.
xa_mac_par_validate_bnds(Bnds, Stbl) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> true;
        false ->
            B = al_car(Bnds),
            case (al_null((is_list(B) andalso B =/= [])) orelse
                al_null(xa_proper_list_p(B)) orelse
                al_null(al_pairp(al_cdr(B))) orelse
                (not al_null(al_cdr(al_cdr(B))))) of
                true -> error("par-let: expected bindings and body");
                false ->
                    Lhs = al_car(B),
                    case is_atom(Lhs) of
                        true -> xa_mac_par_validate_bnds(al_cdr(Bnds), Stbl);
                        false -> case (is_list(Lhs) andalso Lhs =/= []) of
                            true -> _Chk = xa_mac_rw_bnd_unique_in(B, Stbl),
                            xa_mac_par_validate_bnds(al_cdr(Bnds), Stbl);
                            false -> error("par-let: expected bindings and body")
                        end
                    end
            end
    end.

%% Wraps each `par-let` initializer in a zero-arg lambda thunk (preserving `__xa_uniq` wrappers) for `__xa_par_run`.
xa_mac_par_build_thunks(Lhss, Vals, Stbl, Acc) ->
    case (Lhss =:= nil orelse Lhss =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Lhs = al_car(Lhss),
            Val0 = al_car(Vals),
            Tinfo = xa_mac_rw_bnd_type_in([Lhs, nil], Stbl),
            Tbody = case (Tinfo =:= nil orelse Tinfo =:= []) of
                true -> Val0;
                false -> ['__xa_uniq', al_car(Tinfo), Val0, [quote, al_cdr(Tinfo)]]
            end,
            xa_mac_par_build_thunks(al_cdr(Lhss), al_cdr(Vals), Stbl, al_cons([lambda, nil, Tbody], Acc))
    end.

%% Builds `let` bindings extracting each `par-let` result via `__xa_par_ref` and re-applying `__xa_uniq` tags.
xa_mac_par_build_extracts(Lhss, Gsym, Idx, Stbl, Acc) ->
    case (Lhss =:= nil orelse Lhss =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Lhs = al_car(Lhss),
            Rawrhs = ['__xa_par_ref', Gsym, Idx],
            Tinfo = xa_mac_rw_bnd_type_in([Lhs, nil], Stbl),
            Bvar = xa_mac_bnd_var([Lhs, nil]),
            Vrhs = case (Tinfo =:= nil orelse Tinfo =:= []) of
                true -> Rawrhs;
                false -> ['__xa_uniq', al_car(Tinfo), Rawrhs, [quote, al_cdr(Tinfo)]]
            end,
            xa_mac_par_build_extracts(al_cdr(Lhss), Gsym, (Idx + 1), Stbl, al_cons([Bvar, Vrhs], Acc))
    end.

%% Explicit-stack macro rewriter lowering `par-let` into parallel thunk execution via `__xa_par_run`.
xa_mac_rw_par_let(Args, Kstk, Stbl, Gid) ->
    case (al_null((is_list(Args) andalso Args =/= [])) orelse
        al_null(xa_proper_list_p(Args)) orelse
        al_null(al_pairp(al_cdr(Args))) orelse
        al_null(xa_proper_list_p(al_car(Args)))) of
        true -> error("par-let: expected bindings and body");
        false ->
            Bnds = al_car(Args),
            Body = al_cdr(Args),
            _Ok = xa_mac_par_validate_bnds(Bnds, Stbl),
            case (Bnds =:= nil orelse Bnds =:= []) of
                true -> xa_mac_rw_list(Body, al_cons([12, nil, nil], Kstk), Stbl, Gid);
                false ->
                    B0 = al_car(Bnds),
                    xa_mac_rw_eval(al_nth(1, B0), al_cons([11, nil, al_cdr(Bnds), [al_car(B0)], Body], Kstk), Stbl, Gid)
            end
    end.

%% Explicit-stack macro rewriter validating 1-arg `(future e)` and lowering it to `(__xa_future (lambda () e))`.
xa_mac_rw_future(Args, Kstk, Stbl, Gid) ->
    case (al_null((is_list(Args) andalso Args =/= [])) orelse
        al_null(xa_proper_list_p(Args)) orelse
        (not al_null(al_cdr(Args)))) of
        true -> error("future expects 1 argument");
        false -> xa_mac_rw_eval(al_car(Args), al_cons([10], Kstk), Stbl, Gid)
    end.

%% Rejects special forms and macro/definition heads as `->>` pipeline steps (preserving One Reader parity).
xa_mac_thread_bad_head_p(Hn) ->
    xa_str_in(
        Hn,
        "quote",
        "__xa_vec_lit",
        "if",
        "cond",
        "case",
        "match",
        "recv-match",
        "let",
        "let*",
        "par-let",
        "mv-let",
        "bind",
        "lambda",
        "progn",
        "and",
        "or",
        "def",
        "defun",
        "def-",
        "defun-local",
        "struct",
        "defstruct",
        "data",
        "module",
        "import",
        "export",
        "setq",
        "defvar",
        "while",
        "with-arena",
        "catch-return",
        "return-val",
        "values",
        "future",
        "map",
        "->>",
        "quasiquote",
        "unquote",
        "unquote-splicing",
        "defmacro",
        "if-some",
        "when-some",
        "if-match",
        "when-match",
        "pack-dyn",
        "newtype"
    ).

%% Validates every `->>` pipeline step is a callable symbol or proper list with a non-special-form head.
xa_chk_shape_thread_steps(Steps) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> true;
        false ->
            St = al_car(Steps),
            case is_atom(St) of
                true -> case ((St =:= nil orelse St =:= []) orelse
                    al_truthy(xa_mac_thread_bad_head_p(string:lowercase(al_str(St))))) of
                    true -> error(("Invalid ->> step: " ++ format_sexp(St)));
                    false -> xa_chk_shape_thread_steps(al_cdr(Steps))
                end;
                false -> case ((is_list(St) andalso St =/= []) andalso (xa_chk_plen(St, 0) > 0)) of
                    true -> Shd = al_car(St),
                    case ((is_list(Shd) andalso Shd =/= []) orelse
                        (is_atom(Shd) andalso al_null(xa_mac_thread_bad_head_p(string:lowercase(al_str(Shd)))))) of
                        true -> xa_chk_shape_thread_steps(al_cdr(Steps));
                        false -> error(("Invalid ->> step: " ++ format_sexp(St)))
                    end;
                    false -> error(("Invalid ->> step: " ++ format_sexp(St)))
                end
            end
    end.

%% Appends the threaded temp after the shape pass has validated every pipeline step.
xa_mac_thread_apply(Step, Tsym) ->
    case is_atom(Step) of
        true -> [Step, Tsym];
        false -> xa_append_fast(Step, [Tsym])
    end.

%% Builds the `let*` chain threading a single hygienic `__th_` variable left-to-right through `->>` steps.
xa_mac_thread_build(Steps, Tsym, Acc) ->
    case al_null(al_cdr(Steps)) of
        true -> ['let*', lists:reverse(Acc), xa_mac_thread_apply(al_car(Steps), Tsym)];
        false ->
            xa_mac_thread_build(
                al_cdr(Steps),
                Tsym,
                al_cons([Tsym, xa_mac_thread_apply(al_car(Steps), Tsym)], Acc)
            )
    end.

%% Expands `->>` thread-last pipelines with sandbox size checks and recursively expands the result.
xa_mac_rw_thread(Args, Kstk, Stbl, Gid) ->
    case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(xa_proper_list_p(Args))) of
        true -> error("Syntax error: ->> requires at least 1 argument");
        false ->
            _Chk = xa_chk_shape_thread_steps(al_cdr(Args)),
            case al_null(al_cdr(Args)) of
                true -> xa_mac_rw_eval(al_car(Args), Kstk, Stbl, Gid);
                false ->
                    Gs = xa_mac_gensym_pfx("__th_", Gid),
                    Tsym = al_car(Gs),
                    Gid1 = al_cdr(Gs),
                    Form = xa_mac_thread_build(al_cdr(Args), Tsym, [[Tsym, al_car(Args)]]),
                    _Sbx = xa_mac_sbx_chk(Form, Stbl),
                    xa_mac_rw_eval(Form, Kstk, Stbl, Gid1)
            end
    end.

%% Continuation helper for `case` (`pat-p` nil) and `match`/`recv-match` (`pat-p` t) clauses; when a pattern
%% binds `map`, shadows `map` for that clause's guard and body while restoring the outer `stbl` before the next clause.
xa_mac_rw_clauses_mode(Cls, PatP, Kstk, Stbl, Gid) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_mac_rw_cont(nil, Kstk, Stbl, Gid);
        false ->
            Cl0 = al_car(Cls),
            K1 = al_cons([4, nil, al_cdr(Cls), al_car(Cl0), PatP], Kstk),
            Sc = xa_mac_with_map_shad(
                case al_truthy(PatP) of true -> xa_mac_pat_binds_map_p(al_car(Cl0)); false -> nil end,
                Stbl,
                K1
            ),
            xa_mac_rw_list(al_cdr(Cl0), al_cdr(Sc), al_car(Sc), Gid)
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

