% [Alien pure view (erlang) | 36 fns, 0 structs | 4 effectful]
-module(alien_mod).
-export([xaf_t18_rec_pat_p/1, xaf_t18_ty_pat_p/1, xaf_t18_pun_low/1, xaf_t18_bind_rec_pat_vars/2, xaf_t18_del_rec_pat_vars/2, xaf_t18_bind_pat_pun_specials/2, xaf_t18_xform_pat/3, xaf_t18_xform_form/5, xaf_t18_emit_ty_pat/6, xaf_t18_emit_bind_form/7, xaf_t18_disc_alpha_pat/4, xaf_t18_pat_dflt_items/2, xaf_t18_disc_extract_pat/5, xaf_t18_disc_alpha_form/5, xaf_t18_disc_push_form/5, xaf_t18_disc_extract_form/6, xaf_run_wave_t18_self_tests/0]).

%% True when CST node `nd` is a `(record ...)` pattern list.
% -spec xaf_t18_rec_pat_p(any()) -> boolean().
xaf_t18_rec_pat_p(Nd) ->
    ((al_at(Nd, 0) =:= list) andalso
        al_pairp(al_at(Nd, 1)) andalso
        (xaf_sym_low(xaf_item_node(al_car(al_at(Nd, 1)))) =:= "record")).

%% True when CST node `nd` is a `(: ...)` type pattern list.
% -spec xaf_t18_ty_pat_p(any()) -> boolean().
xaf_t18_ty_pat_p(Nd) ->
    ((al_at(Nd, 0) =:= list) andalso
        al_pairp(al_at(Nd, 1)) andalso
        (xaf_sym_low(xaf_item_node(al_car(al_at(Nd, 1)))) =:= ":")).

%% True when CST node `nd` is the keyword symbol `:opt`.
% local
% -spec xaf_t18_opt_kw_p(any()) -> boolean().
xaf_t18_opt_kw_p(Nd) ->
    (xaf_sym_low(Nd) =:= ":opt").

%% Lowercase variable name bound by a record pun key `:host` -> `"host"`, or nil for `:_`/`:t`/`:nil`.
xaf_t18_pun_low(Nd) ->
    K = xaf_sym_low(Nd),
    case (not al_truthy(xaf_t15_kw_sym_p(K))) of
        true -> nil;
        false ->
            B = al_sub(K, 1, al_len(K)),
            case ((B =:= "_") orelse (B =:= "t") orelse (B =:= "nil")) of
                true -> nil;
                false -> B
            end
    end.

%% True when `s` is a valid non-nil, non-t, non-keyword binder name.
% local
% -spec xaf_t18_valid_binder_p(any()) -> boolean().
xaf_t18_valid_binder_p(S) ->
    (is_list(S) andalso
        (al_len(S) > 0) andalso
        (not (S =:= "_")) andalso
        (not (S =:= "nil")) andalso
        (not (S =:= "t")) andalso
        (not al_truthy(xaf_t15_kw_sym_p(S)))).

%% Adds all variables bound by a `(record ...)` pattern's field items into `bound` (puns, subpats, default binders).
xaf_t18_bind_rec_pat_vars(Args, Bound) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Bound;
        false ->
            Nd = xaf_item_node(al_car(Args)),
            xaf_t18_bind_rec_pat_vars(
                al_cdr(Args),
                case (not (al_at(Nd, 0) =:= list)) of
                    true -> Bound;
                    false ->
                        Xs = al_at(Nd, 1),
                        N = xaf_list_len(Xs),
                        case (N =:= 1) of
                            true -> P = xaf_t18_pun_low(xaf_item_node(al_car(Xs))),
                            case (P =:= nil orelse P =:= []) of
                                true -> Bound;
                                false -> al_put(Bound, P, true)
                            end;
                            false -> case ((N =:= 2) andalso (not al_truthy(xaf_t18_opt_kw_p(xaf_item_node(al_car(al_cdr(Xs))))))) of
                                true -> xaf_bind_pat_vars(xaf_item_node(al_car(al_cdr(Xs))), Bound);
                                false -> case ((N =:= 3) andalso al_truthy(xaf_t18_opt_kw_p(xaf_item_node(al_car(al_cdr(Xs)))))) of
                                    true -> xaf_bind_pat_vars(xaf_item_node(al_nth(2, Xs)), Bound);
                                    false -> case ((N =:= 4) andalso al_truthy(xaf_t18_opt_kw_p(xaf_item_node(al_car(al_cdr(Xs)))))) of
                                        true -> B = xaf_sym_low(xaf_item_node(al_nth(2, Xs))),
                                        case al_truthy(xaf_t18_valid_binder_p(B)) of
                                            true -> al_put(Bound, B, true);
                                            false -> Bound
                                        end;
                                        false -> Bound
                                    end
                                end
                            end
                        end
                end
            )
    end.

%% Removes all variables bound by a `(record ...)` pattern's field items from alpha-renaming map `rmap`.
xaf_t18_del_rec_pat_vars(Args, Rmap) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Rmap;
        false ->
            Nd = xaf_item_node(al_car(Args)),
            xaf_t18_del_rec_pat_vars(
                al_cdr(Args),
                case (not (al_at(Nd, 0) =:= list)) of
                    true -> Rmap;
                    false ->
                        Xs = al_at(Nd, 1),
                        N = xaf_list_len(Xs),
                        case (N =:= 1) of
                            true -> P = xaf_t18_pun_low(xaf_item_node(al_car(Xs))),
                            case (P =:= nil orelse P =:= []) of
                                true -> Rmap;
                                false -> xaf_disc_del_if_has(Rmap, P)
                            end;
                            false -> case ((N =:= 2) andalso (not al_truthy(xaf_t18_opt_kw_p(xaf_item_node(al_car(al_cdr(Xs))))))) of
                                true -> xaf_disc_del_pat_vars(xaf_item_node(al_car(al_cdr(Xs))), Rmap);
                                false -> case ((N =:= 3) andalso al_truthy(xaf_t18_opt_kw_p(xaf_item_node(al_car(al_cdr(Xs)))))) of
                                    true -> xaf_disc_del_pat_vars(xaf_item_node(al_nth(2, Xs)), Rmap);
                                    false -> case ((N =:= 4) andalso al_truthy(xaf_t18_opt_kw_p(xaf_item_node(al_car(al_cdr(Xs)))))) of
                                        true -> B = xaf_sym_low(xaf_item_node(al_nth(2, Xs))),
                                        case al_truthy(xaf_t18_valid_binder_p(B)) of
                                            true -> xaf_disc_del_if_has(Rmap, B);
                                            false -> Rmap
                                        end;
                                        false -> Rmap
                                    end
                                end
                            end
                        end
                end
            )
    end.

%% Marks rewrite targets (`t`, `cond`, `and`, `or`, `->>`, `let*`) shadowed by record puns inside `pat-nd`.
xaf_t18_bind_pat_pun_specials(PatNd, Bound) ->
    Pv = xaf_bind_pat_vars(PatNd, #{}),
    xaf_t18_copy_specials(["t", "cond", "and", "or", "->>", "let*"], Pv, Bound).

%% Helper copying shadowed rewrite-target names from `pv` into `bound`.
% local
% -spec xaf_t18_copy_specials(xaf_strlist(), any(), any()) -> any().
xaf_t18_copy_specials(Names, Pv, Bound) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Bound;
        false ->
            xaf_t18_copy_specials(
                al_cdr(Names),
                Pv,
                case maps:is_key(al_car(Names), Pv) of
                    true -> al_put(Bound, al_car(Names), true);
                    false -> Bound
                end
            )
    end.

%% Construct a rebuilt record pattern CST node tagged `'type-rec` (reuses the 88-col inline/per-field emitter).
% local
xaf_t18_mk_rec_pat_node(Items, Trail) ->
    al_vec([list, Items, Trail, -1, -1, -1, 'type-rec']).

%% Construct a rebuilt type pattern CST node tagged `'t18-ty-pat` so the emitter keeps `(: p T)` on one line.
% local
xaf_t18_mk_ty_pat_node(Items, Trail) ->
    al_vec([list, Items, Trail, -1, -1, -1, 't18-ty-pat']).

%% Construct a rebuilt binding-form CST node tagged `'t18-bind-form`.
% local
xaf_t18_mk_bind_form_node(Items, Trail) ->
    al_vec([list, Items, Trail, -1, -1, -1, 't18-bind-form']).

%% True when untouched CST list `nd` spans multiple lines and carries no comments or trailing trivia.
% local
% -spec xaf_t18_multiline_no_cmt_p(any(), any()) -> boolean().
xaf_t18_multiline_no_cmt_p(Nd, Src) ->
    St = xaf_node_start(Nd),
    case (St >= 0) of
        true ->
            case (not (Src =:= nil orelse Src =:= [])) of
                true ->
                    begin
                        Nl = bytes_find_byte(Src, St, 10),
                        ((Nl >= 0) andalso
                            (Nl < xaf_node_end(Nd)) andalso
                            al_null(al_at(Nd, 2)) andalso
                            (not al_truthy(xaf_any_p(al_at(Nd, 1), fun(It) -> xaf_item_has_cmts_p(It) end))))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Transform one field pattern item inside `(record ...)`: recurse into `(:k p)`/`(:k :opt p)` sub-patterns
%% and transform `(:k :opt x dflt)` defaults as expressions in enclosing `bound`.
% local
xaf_t18_xform_rec_fpat(It, Bound, Flags) ->
    Nd = xaf_item_node(It),
    case (not (al_at(Nd, 0) =:= list)) of
        true -> {values, nil, It};
        false ->
            Xs = al_at(Nd, 1),
            N = xaf_list_len(Xs),
            case ((N =:= 2) andalso (not al_truthy(xaf_t18_opt_kw_p(xaf_item_node(al_car(al_cdr(Xs))))))) of
                true -> {values, Chg, P2} = xaf_t18_xform_pat(xaf_item_node(al_car(al_cdr(Xs))), Bound, Flags),
                case al_truthy(Chg) of
                    true ->
                        {values, true, xaf_item_with_node(
    It,
    xaf_mk_list_node([al_car(Xs), xaf_item_with_node(al_car(al_cdr(Xs)), P2)], al_at(Nd, 2))
)};
                    false -> {values, nil, It}
                end;
                false -> case ((N =:= 3) andalso al_truthy(xaf_t18_opt_kw_p(xaf_item_node(al_car(al_cdr(Xs)))))) of
                    true -> {values, Chg_1, P2_1} = xaf_t18_xform_pat(xaf_item_node(al_nth(2, Xs)), Bound, Flags),
                    case al_truthy(Chg_1) of
                        true ->
                            {values, true, xaf_item_with_node(
    It,
    xaf_mk_list_node(
        [al_car(Xs), al_car(al_cdr(Xs)), xaf_item_with_node(al_nth(2, Xs), P2_1)],
        al_at(Nd, 2)
    )
)};
                        false -> {values, nil, It}
                    end;
                    false -> case ((N =:= 4) andalso al_truthy(xaf_t18_opt_kw_p(xaf_item_node(al_car(al_cdr(Xs)))))) of
                        true -> {values, Chg_2, D2} = xaf_xform_node(xaf_item_node(al_nth(3, Xs)), Bound, Flags),
                        case al_truthy(Chg_2) of
                            true ->
                                {values, true, xaf_item_with_node(
    It,
    xaf_mk_list_node(
        [al_car(Xs), al_car(al_cdr(Xs)), al_nth(2, Xs), xaf_item_with_node(al_nth(3, Xs), D2)],
        al_at(Nd, 2)
    )
)};
                            false -> {values, nil, It}
                        end;
                        false -> {values, nil, It}
                    end
                end
            end
    end.

%% Transform every field pattern of a `(record ...)` pattern argument list.
% local
xaf_t18_xform_rec_fpats(Args, Bound, Flags, Acc, AnyChg) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> {values, AnyChg, lists:reverse(Acc)};
        false ->
            {values, Chg, It2} = xaf_t18_xform_rec_fpat(al_car(Args), Bound, Flags),
            xaf_t18_xform_rec_fpats(
                al_cdr(Args),
                Bound,
                Flags,
                al_cons(It2, Acc),
                case AnyChg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg end
            )
    end.

%% Transform a sub-pattern list (for `cons`, `list`, `vec`, `or`, struct, and variant patterns).
% local
xaf_t18_xform_pat_items(Xs, Bound, Flags, Acc, AnyChg) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, AnyChg, lists:reverse(Acc)};
        false ->
            It = al_car(Xs),
            {values, Chg, Nd2} = xaf_t18_xform_pat(xaf_item_node(It), Bound, Flags),
            xaf_t18_xform_pat_items(
                al_cdr(Xs),
                Bound,
                Flags,
                al_cons(case al_truthy(Chg) of
                    true -> xaf_item_with_node(It, Nd2);
                    false -> It
                end, Acc),
                case AnyChg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg end
            )
    end.

%% Transform a match pattern CST node: wrap long `(record ...)` patterns, keep `(: p T)` on one line,
%% format types inside `(: p T)` via `xaf-xform-type-node`, and format defaults as expressions in enclosing `bound`.
xaf_t18_xform_pat(PatNd, Bound, Flags) ->
    case (not (al_at(PatNd, 0) =:= list)) of
        true -> {values, nil, PatNd};
        false ->
            Items = al_at(PatNd, 1),
            case (Items =:= nil orelse Items =:= []) of
                true -> {values, nil, PatNd};
                false ->
                    Hn = xaf_sym_low(xaf_item_node(al_car(Items))),
                    Src = maps:get("__xaf_src__", Bound, nil),
                    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> {values, nil, PatNd};
                        false -> case (Hn =:= "record") of
                            true -> Args = al_cdr(Items),
                            {values, Chg, Args2} = xaf_t18_xform_rec_fpats(Args, Bound, Flags, nil, nil),
                            WrapP = case (not al_truthy(Chg)) of
                                true ->
                                    case (is_list(Args) andalso Args =/= []) of
                                        true ->
                                            case al_pairp(al_cdr(Args)) of true -> xaf_node_over_col_p(PatNd, Src, 88); false -> nil end;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            case (al_truthy(Chg) orelse al_truthy(WrapP)) of
                                true ->
                                    {values, true, xaf_t18_mk_rec_pat_node(
    al_cons(al_car(Items), case al_truthy(Chg) of
        true -> Args2;
        false -> Args
    end),
    al_at(PatNd, 2)
)};
                                false -> {values, nil, PatNd}
                            end;
                            false -> case ((Hn =:= ":") andalso (xaf_list_len(Items) =:= 3)) of
                                true -> {values, Chg1, P2} = xaf_t18_xform_pat(xaf_item_node(al_car(al_cdr(Items))), Bound, Flags),
                                {values, Chg2, T2} = xaf_xform_type_node(xaf_item_node(al_nth(2, Items)), Bound, Flags),
                                JoinP = xaf_t18_multiline_no_cmt_p(PatNd, Src),
                                case (al_truthy(Chg1) orelse al_truthy(Chg2) orelse al_truthy(JoinP)) of
                                    true ->
                                        {values, true, xaf_t18_mk_ty_pat_node(
    [
        al_car(Items),
        case al_truthy(Chg1) of
            true -> xaf_item_with_node(al_car(al_cdr(Items)), P2);
            false -> al_car(al_cdr(Items))
        end,
        case al_truthy(Chg2) of
            true -> xaf_item_with_node(al_nth(2, Items), T2);
            false -> al_nth(2, Items)
        end
    ],
    al_at(PatNd, 2)
)};
                                    false -> {values, nil, PatNd}
                                end;
                                false -> {values, Chg_1, Subs2} = xaf_t18_xform_pat_items(al_cdr(Items), Bound, Flags, nil, nil),
                                case al_truthy(Chg_1) of
                                    true -> {values, true, xaf_mk_list_node(al_cons(al_car(Items), Subs2), al_at(PatNd, 2))};
                                    false -> {values, nil, PatNd}
                                end
                            end
                        end
                    end
            end
    end.

%% Transform `if-some`/`when-some` bindings sequentially, returning `(values chg new-bnds-nd final-bound)`.
% local
xaf_t18_xform_some_bnds(BndsNd, Bound, Flags) ->
    case (not ((al_at(BndsNd, 0) =:= list) andalso al_pairp(al_at(BndsNd, 1)))) of
        true -> {values, nil, BndsNd, Bound};
        false ->
            Xs = al_at(BndsNd, 1),
            FirstNd = xaf_item_node(al_car(Xs)),
            case al_truthy(xaf_is_sym_node(FirstNd)) of
                true ->
                    case (xaf_list_len(Xs) =:= 2) of
                        true ->
                            {values, Chg, E2} = xaf_xform_node(xaf_item_node(al_car(al_cdr(Xs))), Bound, Flags),
                            B2 = al_put(Bound, al_at(FirstNd, 2), true),
                            case al_truthy(Chg) of
                                true -> {values, true, xaf_mk_list_node([al_car(Xs), xaf_item_with_node(al_car(al_cdr(Xs)), E2)], al_at(BndsNd, 2)), B2};
                                false -> {values, nil, BndsNd, B2}
                            end;
                        false -> {values, nil, BndsNd, Bound}
                    end;
                false ->
                    {values, Chg_1, Xs2, B2_1} = xaf_t18_xform_some_bnds_loop(Xs, Bound, Flags, nil, nil),
                    case al_truthy(Chg_1) of
                        true -> {values, true, xaf_mk_list_node(Xs2, al_at(BndsNd, 2)), B2_1};
                        false -> {values, nil, BndsNd, B2_1}
                    end
            end
    end.

%% Helper transforming multi-binding `((x e) ((y T) e2) ...)` sequentially.
% local
xaf_t18_xform_some_bnds_loop(Xs, Bound, Flags, Acc, AnyChg) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, AnyChg, lists:reverse(Acc), Bound};
        false ->
            Bi = al_car(Xs),
            Bnd = xaf_item_node(Bi),
            case ((al_at(Bnd, 0) =:= list) andalso (xaf_list_len(al_at(Bnd, 1)) =:= 2)) of
                true ->
                    LhsIt = al_car(al_at(Bnd, 1)),
                    RhsIt = al_car(al_cdr(al_at(Bnd, 1))),
                    LhsNd = xaf_item_node(LhsIt),
                    Vname = case al_truthy(xaf_is_sym_node(LhsNd)) of
                        true -> al_at(LhsNd, 2);
                        false -> case ((al_at(LhsNd, 0) =:= list) andalso (xaf_list_len(al_at(LhsNd, 1)) =:= 2)) of
                            true -> xaf_sym_low(xaf_item_node(al_car(al_at(LhsNd, 1))));
                            false -> nil
                        end
                    end,
                    {values, Tchg, Lhs2} = case ((al_at(LhsNd, 0) =:= list) andalso (xaf_list_len(al_at(LhsNd, 1)) =:= 2)) of
                        true ->
                            {values, Tc, Ty2} = xaf_xform_type_node(xaf_item_node(al_car(al_cdr(al_at(LhsNd, 1)))), Bound, Flags),
                            case al_truthy(Tc) of
                                true ->
                                    {values, true, xaf_mk_list_node(
    [al_car(al_at(LhsNd, 1)), xaf_item_with_node(al_car(al_cdr(al_at(LhsNd, 1))), Ty2)],
    al_at(LhsNd, 2)
)};
                                false -> {values, nil, LhsNd}
                            end;
                        false -> {values, nil, LhsNd}
                    end,
                    {values, Echg, Rhs2} = xaf_xform_node(xaf_item_node(RhsIt), Bound, Flags),
                    Chg = case Tchg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Echg end,
                    Bi2 = case al_truthy(Chg) of
                        true ->
                            xaf_item_with_node(
                                Bi,
                                xaf_mk_list_node(
                                    [
                                        case al_truthy(Tchg) of
                                            true -> xaf_item_with_node(LhsIt, Lhs2);
                                            false -> LhsIt
                                        end,
                                        case al_truthy(Echg) of
                                            true -> xaf_item_with_node(RhsIt, Rhs2);
                                            false -> RhsIt
                                        end
                                    ],
                                    al_at(Bnd, 2)
                                )
                            );
                        false -> Bi
                    end,
                    B2 = case al_truthy(xaf_t18_valid_binder_p(Vname)) of
                        true -> al_put(Bound, Vname, true);
                        false -> Bound
                    end,
                    xaf_t18_xform_some_bnds_loop(
                        al_cdr(Xs),
                        B2,
                        Flags,
                        al_cons(Bi2, Acc),
                        case AnyChg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Chg end
                    );
                false -> xaf_t18_xform_some_bnds_loop(al_cdr(Xs), Bound, Flags, al_cons(Bi, Acc), AnyChg)
            end
    end.

%% Transform `if-some`, `when-some`, `if-match`, or `when-match` with exact binder scoping.
% -spec xaf_t18_xform_form(any(), string(), any(), any(), any()) -> any().
xaf_t18_xform_form(Nd, Hn, Items, Bound, Flags) ->
    N = xaf_list_len(Items),
    Src = maps:get("__xaf_src__", Bound, nil),
    case (((Hn =:= "if-some") orelse (Hn =:= "when-some")) andalso (N >= 3)) of
        true -> IsIf = (Hn =:= "if-some"),
        {values, Chg1, Bnds2, B2} = xaf_t18_xform_some_bnds(xaf_item_node(al_car(al_cdr(Items))), Bound, Flags),
        case (al_truthy(IsIf) andalso (N =:= 4)) of
            true ->
                {values, Chg2, T2} = xaf_xform_node(xaf_item_node(al_nth(2, Items)), B2, Flags),
                {values, Chg3, E2} = xaf_xform_node(xaf_item_node(al_nth(3, Items)), Bound, Flags),
                Any = case Chg1 of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case Chg2 of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case Chg3 of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        xaf_node_over_col_p(Nd, Src, 80)
                                end
                        end
                end,
                case al_truthy(Any) of
                    true ->
                        {values, true, xaf_t18_mk_bind_form_node(
    [
        al_car(Items),
        case al_truthy(Chg1) of
            true -> xaf_item_with_node(al_car(al_cdr(Items)), Bnds2);
            false -> al_car(al_cdr(Items))
        end,
        case al_truthy(Chg2) of
            true -> xaf_item_with_node(al_nth(2, Items), T2);
            false -> al_nth(2, Items)
        end,
        case al_truthy(Chg3) of
            true -> xaf_item_with_node(al_nth(3, Items), E2);
            false -> al_nth(3, Items)
        end
    ],
    al_at(Nd, 2)
)};
                    false -> {values, nil, Nd}
                end;
            false ->
                {values, Chg2_1, Bd2} = xaf_xform_items(al_cdr(al_cdr(Items)), B2, Flags),
                Any_1 = case Chg1 of
                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                    _ ->
                        case Chg2_1 of
                            AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                            _ ->
                                xaf_node_over_col_p(Nd, Src, 80)
                        end
                end,
                case al_truthy(Any_1) of
                    true ->
                        {values, true, xaf_t18_mk_bind_form_node(
    [al_car(Items) | al_cons(case al_truthy(Chg1) of
        true -> xaf_item_with_node(al_car(al_cdr(Items)), Bnds2);
        false -> al_car(al_cdr(Items))
    end, Bd2)],
    al_at(Nd, 2)
)};
                    false -> {values, nil, Nd}
                end
        end;
        false -> case (((Hn =:= "if-match") orelse (Hn =:= "when-match")) andalso (N >= 4)) of
            true -> IsIf_1 = (Hn =:= "if-match"),
            PatIt = al_car(al_cdr(Items)),
            PatNd = xaf_item_node(PatIt),
            B1 = xaf_bind_pat_specials(PatNd, Bound),
            B2_1 = xaf_bind_pat_vars(PatNd, B1),
            {values, Chg1_1, P2} = xaf_t18_xform_pat(PatNd, Bound, Flags),
            {values, Chg2_2, E2_1} = xaf_xform_node(xaf_item_node(al_nth(2, Items)), Bound, Flags),
            case (al_truthy(IsIf_1) andalso (N =:= 5)) of
                true ->
                    {values, Chg3_1, T2_1} = xaf_xform_node(xaf_item_node(al_nth(3, Items)), B2_1, Flags),
                    {values, Chg4, El2} = xaf_xform_node(xaf_item_node(al_nth(4, Items)), Bound, Flags),
                    Any_2 = case Chg1_1 of
                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                        _ ->
                            case Chg2_2 of
                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                _ ->
                                    case Chg3_1 of
                                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                        _ ->
                                            case Chg4 of
                                                AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                _ ->
                                                    xaf_node_over_col_p(Nd, Src, 80)
                                            end
                                    end
                            end
                    end,
                    case al_truthy(Any_2) of
                        true ->
                            {values, true, xaf_t18_mk_bind_form_node(
    [
        al_car(Items),
        case al_truthy(Chg1_1) of
            true -> xaf_item_with_node(PatIt, P2);
            false -> PatIt
        end,
        case al_truthy(Chg2_2) of
            true -> xaf_item_with_node(al_nth(2, Items), E2_1);
            false -> al_nth(2, Items)
        end,
        case al_truthy(Chg3_1) of
            true -> xaf_item_with_node(al_nth(3, Items), T2_1);
            false -> al_nth(3, Items)
        end,
        case al_truthy(Chg4) of
            true -> xaf_item_with_node(al_nth(4, Items), El2);
            false -> al_nth(4, Items)
        end
    ],
    al_at(Nd, 2)
)};
                        false -> {values, nil, Nd}
                    end;
                false ->
                    {values, Chg3_2, Bd2_1} = xaf_xform_items(al_cdr(al_cdr(al_cdr(Items))), B2_1, Flags),
                    Any_3 = case Chg1_1 of
                        AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                        _ ->
                            case Chg2_2 of
                                AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                _ ->
                                    case Chg3_2 of
                                        AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                        _ ->
                                            xaf_node_over_col_p(Nd, Src, 80)
                                    end
                            end
                    end,
                    case al_truthy(Any_3) of
                        true ->
                            {values, true, xaf_t18_mk_bind_form_node(
    [al_car(Items) | [case al_truthy(Chg1_1) of
        true -> xaf_item_with_node(PatIt, P2);
        false -> PatIt
    end | al_cons(case al_truthy(Chg2_2) of
        true -> xaf_item_with_node(al_nth(2, Items), E2_1);
        false -> al_nth(2, Items)
    end, Bd2_1)]],
    al_at(Nd, 2)
)};
                        false -> {values, nil, Nd}
                    end
            end;
            false -> xaf_xform_call_default(Nd, Items, Bound, Flags)
        end
    end.

%% Pretty-print a `(: p T)` type pattern on one line whenever comments permit.
xaf_t18_emit_ty_pat(Src, Nd, HdS, Args, Trail, Col) ->
    Inl = case ((Trail =:= nil orelse Trail =:= []) andalso (not al_truthy(xaf_has_nl(HdS)))) of
        true -> xaf_try_emit_inline_args(Src, Args, ((Col + 1) + al_len(HdS)), -1, nil);
        false -> nil
    end,
    case (not (Inl =:= nil orelse Inl =:= [])) of
        true -> ("(" ++ HdS ++ Inl ++ ")");
        false -> xaf_emit_list_default(Src, Nd, HdS, Args, Trail, Col)
    end.

%% Pretty-print `if-some`/`when-some`/`if-match`/`when-match`: inline if <= 80 cols, else header + indented body.
% -spec xaf_t18_emit_bind_form(any(), any(), any(), string(), any(), any(), any()) -> any().
xaf_t18_emit_bind_form(Src, Nd, HdS, Hn, Args, Trail, Col) ->
    Inl = case ((Trail =:= nil orelse Trail =:= []) andalso (not al_truthy(xaf_has_nl(HdS)))) of
        true -> xaf_try_emit_inline_args(Src, Args, ((Col + 1) + al_len(HdS)), 79, nil);
        false -> nil
    end,
    case ((not (Inl =:= nil orelse Inl =:= [])) andalso
        ((((Col + 2) + al_len(HdS)) + al_len(Inl)) =< 80)) of
        true -> ("(" ++ HdS ++ Inl ++ ")");
        false -> case ((Hn =:= "if-some") orelse (Hn =:= "when-some")) of
            true -> A0It = al_car(Args),
            A0S = case al_null(xaf_item_triv(A0It)) of
                true -> xaf_try_emit_item_single(Src, A0It, ((Col + 2) + al_len(HdS)), 75, true);
                false -> nil
            end,
            case ((not (A0S =:= nil orelse A0S =:= [])) andalso
                ((((Col + 3) + al_len(HdS)) + al_len(A0S)) =< 76)) of
                true ->
                    RestS = xaf_emit_lines_loop(Src, al_cdr(Args), al_wrap((Col + 2)), nil),
                    xaf_emit_close(("(" ++ HdS ++ " " ++ A0S ++ "\n" ++ RestS), Trail, al_wrap((Col + 2)));
                false ->
                    xaf_emit_close(
                        ("(" ++ HdS ++ "\n" ++ xaf_emit_lines_loop(Src, Args, al_wrap((Col + 2)), nil)),
                        Trail,
                        al_wrap((Col + 2))
                    )
            end;
            false -> PIt = al_car(Args),
            EIt = al_car(al_cdr(Args)),
            PCol = ((Col + 2) + al_len(HdS)),
            PS = case al_null(xaf_item_triv(PIt)) of
                true -> xaf_try_emit_item_single(Src, PIt, PCol, 80, true);
                false -> nil
            end,
            ECol = case (PS =:= nil orelse PS =:= []) of
                true -> 0;
                false -> (((Col + 3) + al_len(HdS)) + al_len(PS))
            end,
            ES = case ((not (PS =:= nil orelse PS =:= [])) andalso
                al_null(xaf_item_triv(EIt)) andalso
                (al_len(xaf_item_eol(PIt)) =:= 0) andalso
                (not al_truthy(xaf_has_trailing_line_cmt(PS)))) of
                true -> xaf_try_emit_item_single(Src, EIt, ECol, 80, true);
                false -> nil
            end,
            case ((not (ES =:= nil orelse ES =:= [])) andalso (al_wrap((ECol + al_len(ES))) =< 80)) of
                true -> RestS_1 = xaf_emit_lines_loop(Src, al_cdr(al_cdr(Args)), al_wrap((Col + 2)), nil),
                xaf_emit_close(("(" ++ HdS ++ " " ++ PS ++ " " ++ ES ++ "\n" ++ RestS_1), Trail, al_wrap((Col + 2)));
                false -> case ((not (PS =:= nil orelse PS =:= [])) andalso ((((Col + 3) + al_len(HdS)) + al_len(PS)) =< 76)) of
                    true -> xaf_emit_close(
                        ("(" ++ HdS ++ " " ++ PS ++ "\n" ++ xaf_emit_lines_loop(Src, al_cdr(Args), al_wrap((Col + 2)), nil)),
                        Trail,
                        al_wrap((Col + 2))
                    );
                    false -> xaf_emit_close(
                        ("(" ++ HdS ++ "\n" ++ xaf_emit_lines_loop(Src, Args, al_wrap((Col + 2)), nil)),
                        Trail,
                        al_wrap((Col + 2))
                    )
                end
            end
        end
    end.

%% Alpha-normalizes record default expressions inside `pat` under enclosing `rmap`, stripping non-default spans.
xaf_t18_disc_alpha_pat(Pat, Rmap, UsedOrig, Gcnt) ->
    case (not (al_at(Pat, 0) =:= list)) of
        true -> {values, xaf_disc_strip_spans(Pat), UsedOrig, Gcnt};
        false ->
            Items = al_at(Pat, 1),
            case (Items =:= nil orelse Items =:= []) of
                true -> {values, xaf_disc_strip_spans(Pat), UsedOrig, Gcnt};
                false ->
                    Hn = xaf_sym_low(xaf_item_node(al_car(Items))),
                    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> {values, xaf_disc_strip_spans(Pat), UsedOrig, Gcnt};
                        false -> case ((Hn =:= ":") andalso (xaf_list_len(Items) =:= 3)) of
                            true -> {values, P2, U1, G1} = xaf_t18_disc_alpha_pat(xaf_item_node(al_car(al_cdr(Items))), Rmap, UsedOrig, Gcnt),
                            {values, xaf_mk_list_node(
    [
        xaf_mk_item(nil, xaf_disc_strip_spans(xaf_item_node(al_car(Items))), ""),
        xaf_mk_item(nil, P2, ""),
        xaf_mk_item(nil, xaf_disc_strip_spans(xaf_item_node(al_nth(2, Items))), "")
    ],
    nil
), U1, G1};
                            false -> case (Hn =:= "record") of
                                true -> {values, Fs2, U1_1, G1_1} = xaf_t18_disc_alpha_rec_fpats(al_cdr(Items), Rmap, UsedOrig, Gcnt, nil),
                                {values, xaf_mk_list_node(
    al_cons(xaf_mk_item(nil, xaf_disc_strip_spans(xaf_item_node(al_car(Items))), ""), Fs2),
    nil
), U1_1, G1_1};
                                false -> {values, Ss2, U1_2, G1_2} = xaf_t18_disc_alpha_pat_list(al_cdr(Items), Rmap, UsedOrig, Gcnt, nil),
                                {values, xaf_mk_list_node(
    al_cons(xaf_mk_item(nil, xaf_disc_strip_spans(xaf_item_node(al_car(Items))), ""), Ss2),
    nil
), U1_2, G1_2}
                            end
                        end
                    end
            end
    end.

%% Helper alpha-normalizing `(record ...)` field sub-patterns and default expressions.
% local
xaf_t18_disc_alpha_rec_fpats(Args, Rmap, UsedOrig, Gcnt, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> {values, lists:reverse(Acc), UsedOrig, Gcnt};
        false ->
            Nd = xaf_item_node(al_car(Args)),
            case (not (al_at(Nd, 0) =:= list)) of
                true ->
                    xaf_t18_disc_alpha_rec_fpats(
                        al_cdr(Args),
                        Rmap,
                        UsedOrig,
                        Gcnt,
                        al_cons(xaf_mk_item(nil, xaf_disc_strip_spans(Nd), ""), Acc)
                    );
                false ->
                    Xs = al_at(Nd, 1),
                    N = xaf_list_len(Xs),
                    case ((N =:= 2) andalso (not al_truthy(xaf_t18_opt_kw_p(xaf_item_node(al_car(al_cdr(Xs))))))) of
                        true -> {values, P2, U1, G1} = xaf_t18_disc_alpha_pat(xaf_item_node(al_car(al_cdr(Xs))), Rmap, UsedOrig, Gcnt),
                        xaf_t18_disc_alpha_rec_fpats(
                            al_cdr(Args),
                            Rmap,
                            U1,
                            G1,
                            al_cons(xaf_mk_item(
                                nil,
                                xaf_mk_list_node(
                                    [xaf_mk_item(nil, xaf_disc_strip_spans(xaf_item_node(al_car(Xs))), ""), xaf_mk_item(nil, P2, "")],
                                    nil
                                ),
                                ""
                            ), Acc)
                        );
                        false -> case ((N =:= 3) andalso al_truthy(xaf_t18_opt_kw_p(xaf_item_node(al_car(al_cdr(Xs)))))) of
                            true -> {values, P2_1, U1_1, G1_1} = xaf_t18_disc_alpha_pat(xaf_item_node(al_nth(2, Xs)), Rmap, UsedOrig, Gcnt),
                            xaf_t18_disc_alpha_rec_fpats(
                                al_cdr(Args),
                                Rmap,
                                U1_1,
                                G1_1,
                                al_cons(xaf_mk_item(
                                    nil,
                                    xaf_mk_list_node(
                                        [
                                            xaf_mk_item(nil, xaf_disc_strip_spans(xaf_item_node(al_car(Xs))), ""),
                                            xaf_mk_item(nil, xaf_disc_strip_spans(xaf_item_node(al_car(al_cdr(Xs)))), ""),
                                            xaf_mk_item(nil, P2_1, "")
                                        ],
                                        nil
                                    ),
                                    ""
                                ), Acc)
                            );
                            false -> case ((N =:= 4) andalso al_truthy(xaf_t18_opt_kw_p(xaf_item_node(al_car(al_cdr(Xs)))))) of
                                true -> {values, D2, U1_2, G1_2} = xaf_disc_alpha_node(xaf_item_node(al_nth(3, Xs)), Rmap, UsedOrig, Gcnt),
                                xaf_t18_disc_alpha_rec_fpats(
                                    al_cdr(Args),
                                    Rmap,
                                    U1_2,
                                    G1_2,
                                    al_cons(xaf_mk_item(
                                        nil,
                                        xaf_mk_list_node(
                                            [
                                                xaf_mk_item(nil, xaf_disc_strip_spans(xaf_item_node(al_car(Xs))), ""),
                                                xaf_mk_item(nil, xaf_disc_strip_spans(xaf_item_node(al_car(al_cdr(Xs)))), ""),
                                                xaf_mk_item(nil, xaf_disc_strip_spans(xaf_item_node(al_nth(2, Xs))), ""),
                                                xaf_mk_item(nil, D2, "")
                                            ],
                                            nil
                                        ),
                                        ""
                                    ), Acc)
                                );
                                false -> xaf_t18_disc_alpha_rec_fpats(
                                    al_cdr(Args),
                                    Rmap,
                                    UsedOrig,
                                    Gcnt,
                                    al_cons(xaf_mk_item(nil, xaf_disc_strip_spans(Nd), ""), Acc)
                                )
                            end
                        end
                    end
            end
    end.

%% Helper mapping `xaf-t18-disc-alpha-pat` over a sub-pattern item list.
% local
xaf_t18_disc_alpha_pat_list(Xs, Rmap, UsedOrig, Gcnt, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, lists:reverse(Acc), UsedOrig, Gcnt};
        false ->
            {values, P2, U1, G1} = xaf_t18_disc_alpha_pat(xaf_item_node(al_car(Xs)), Rmap, UsedOrig, Gcnt),
            xaf_t18_disc_alpha_pat_list(al_cdr(Xs), Rmap, U1, G1, al_cons(xaf_mk_item(nil, P2, ""), Acc))
    end.

%% Collects default-expression CST items inside `pat-nd` for discovery DFS pushing under enclosing `bound`.
xaf_t18_pat_dflt_items(PatNd, Acc) ->
    case (not (al_at(PatNd, 0) =:= list)) of
        true -> Acc;
        false ->
            Items = al_at(PatNd, 1),
            case (Items =:= nil orelse Items =:= []) of
                true -> Acc;
                false ->
                    Hn = xaf_sym_low(xaf_item_node(al_car(Items))),
                    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> Acc;
                        false -> case ((Hn =:= ":") andalso (xaf_list_len(Items) =:= 3)) of
                            true -> xaf_t18_pat_dflt_items(xaf_item_node(al_car(al_cdr(Items))), Acc);
                            false -> case (Hn =:= "record") of
                                true -> xaf_t18_rec_dflt_items(al_cdr(Items), Acc);
                                false -> xaf_t18_pat_list_dflt_items(al_cdr(Items), Acc)
                            end
                        end
                    end
            end
    end.

%% Helper collecting default-expression items from `(record ...)` fields.
% local
xaf_t18_rec_dflt_items(Args, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false ->
            Nd = xaf_item_node(al_car(Args)),
            xaf_t18_rec_dflt_items(
                al_cdr(Args),
                case (not (al_at(Nd, 0) =:= list)) of
                    true -> Acc;
                    false ->
                        Xs = al_at(Nd, 1),
                        N = xaf_list_len(Xs),
                        case ((N =:= 2) andalso (not al_truthy(xaf_t18_opt_kw_p(xaf_item_node(al_car(al_cdr(Xs))))))) of
                            true -> xaf_t18_pat_dflt_items(xaf_item_node(al_car(al_cdr(Xs))), Acc);
                            false -> case ((N =:= 3) andalso al_truthy(xaf_t18_opt_kw_p(xaf_item_node(al_car(al_cdr(Xs)))))) of
                                true -> xaf_t18_pat_dflt_items(xaf_item_node(al_nth(2, Xs)), Acc);
                                false -> case ((N =:= 4) andalso al_truthy(xaf_t18_opt_kw_p(xaf_item_node(al_car(al_cdr(Xs)))))) of
                                    true -> al_cons(al_nth(3, Xs), Acc);
                                    false -> Acc
                                end
                            end
                        end
                end
            )
    end.

%% Helper collecting default-expression items across sub-patterns.
% local
xaf_t18_pat_list_dflt_items(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xaf_t18_pat_list_dflt_items(al_cdr(Xs), xaf_t18_pat_dflt_items(xaf_item_node(al_car(Xs)), Acc))
    end.

%% Extracts template holes from record default expressions inside `tpat`/`npat` under enclosing `cur-b`.
xaf_t18_disc_extract_pat(Tpat, Npat, GsMap, CurB, Hmap) ->
    Tds = lists:reverse(xaf_t18_pat_dflt_items(Tpat, nil)),
    Nds = lists:reverse(xaf_t18_pat_dflt_items(Npat, nil)),
    case (not (xaf_list_len(Tds) =:= xaf_list_len(Nds))) of
        true -> {values, nil, nil};
        false -> xaf_disc_extract_items(Tds, Nds, GsMap, CurB, Hmap)
    end.

%% Alpha-normalizes `if-some`/`when-some`/`if-match`/`when-match` in `xaf-disc-alpha-node`.
% -spec xaf_t18_disc_alpha_form(string(), any(), any(), any(), any()) -> any().
xaf_t18_disc_alpha_form(Hn, Items, Rmap, UsedOrig, Gcnt) ->
    N = xaf_list_len(Items),
    HdIt = xaf_mk_item(nil, xaf_disc_strip_spans(xaf_item_node(al_car(Items))), ""),
    case (((Hn =:= "if-some") orelse (Hn =:= "when-some")) andalso
        (N >= 3) andalso
        (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
        true -> IsIf = (Hn =:= "if-some"),
        Bxs = al_at(xaf_item_node(al_car(al_cdr(Items))), 1),
        IsSingle = case (is_list(Bxs) andalso Bxs =/= []) of
            true ->
                case al_truthy(xaf_is_sym_node(xaf_item_node(al_car(Bxs)))) of
                    true ->
                        (xaf_list_len(Bxs) =:= 2);
                    false -> nil
                end;
            false -> nil
        end,
        NormBxs = case al_truthy(IsSingle) of
            true -> [al_car(al_cdr(Items))];
            false -> Bxs
        end,
        {values, B2, R2, U1, G1} = xaf_disc_alpha_let_bnds(NormBxs, Rmap, Rmap, UsedOrig, Gcnt, true, nil),
        BItem = case al_truthy(IsSingle) of
            true -> al_car(B2);
            false -> xaf_mk_item(nil, xaf_mk_list_node(B2, nil), "")
        end,
        case (al_truthy(IsIf) andalso (N =:= 4)) of
            true ->
                {values, T2, U2, G2} = xaf_disc_alpha_node(xaf_item_node(al_nth(2, Items)), R2, U1, G1),
                {values, E2, U3, G3} = xaf_disc_alpha_node(xaf_item_node(al_nth(3, Items)), Rmap, U2, G2),
                {values, xaf_mk_list_node([HdIt, BItem, xaf_mk_item(nil, T2, ""), xaf_mk_item(nil, E2, "")], nil), U3, G3};
            false ->
                {values, Bd2, U2_1, G2_1} = xaf_disc_alpha_items(al_cdr(al_cdr(Items)), R2, U1, G1, nil),
                {values, xaf_mk_list_node([HdIt | al_cons(BItem, Bd2)], nil), U2_1, G2_1}
        end;
        false -> case (((Hn =:= "if-match") orelse (Hn =:= "when-match")) andalso (N >= 4)) of
            true -> IsIf_1 = (Hn =:= "if-match"),
            Pat = xaf_item_node(al_car(al_cdr(Items))),
            Rmap2 = xaf_disc_del_pat_vars(Pat, Rmap),
            {values, P2, U0, G0} = xaf_t18_disc_alpha_pat(Pat, Rmap, UsedOrig, Gcnt),
            {values, S2, U1_1, G1_1} = xaf_disc_alpha_node(xaf_item_node(al_nth(2, Items)), Rmap, U0, G0),
            case (al_truthy(IsIf_1) andalso (N =:= 5)) of
                true ->
                    {values, T2_1, U2_2, G2_2} = xaf_disc_alpha_node(xaf_item_node(al_nth(3, Items)), Rmap2, U1_1, G1_1),
                    {values, El2, U3_1, G3_1} = xaf_disc_alpha_node(xaf_item_node(al_nth(4, Items)), Rmap, U2_2, G2_2),
                    {values, xaf_mk_list_node(
    [
        HdIt,
        xaf_mk_item(nil, P2, ""),
        xaf_mk_item(nil, S2, ""),
        xaf_mk_item(nil, T2_1, ""),
        xaf_mk_item(nil, El2, "")
    ],
    nil
), U3_1, G3_1};
                false ->
                    {values, Bd2_1, U2_3, G2_3} = xaf_disc_alpha_items(al_cdr(al_cdr(al_cdr(Items))), Rmap2, U1_1, G1_1, nil),
                    {values, xaf_mk_list_node(
    [HdIt | [xaf_mk_item(nil, P2, "") | al_cons(xaf_mk_item(nil, S2, ""), Bd2_1)]],
    nil
), U2_3, G2_3}
            end;
            false -> {values, Xs2, U1_2, G1_2} = xaf_disc_alpha_items(Items, Rmap, UsedOrig, Gcnt, nil),
            {values, xaf_mk_list_node(Xs2, nil), U1_2, G1_2}
        end
    end.

%% Pushes discovery DFS frames for `if-some`/`when-some`/`if-match`/`when-match` with exact binder scoping.
% -spec xaf_t18_disc_push_form(string(), any(), any(), any(), any()) -> any().
xaf_t18_disc_push_form(Hn, Items, Bound, Fctx, Rem1) ->
    N = xaf_list_len(Items),
    case (((Hn =:= "if-some") orelse (Hn =:= "when-some")) andalso
        (N >= 3) andalso
        (al_at(xaf_item_node(al_car(al_cdr(Items))), 0) =:= list)) of
        true -> IsIf = (Hn =:= "if-some"),
        Bxs = al_at(xaf_item_node(al_car(al_cdr(Items))), 1),
        IsSingle = case (is_list(Bxs) andalso Bxs =/= []) of
            true ->
                case al_truthy(xaf_is_sym_node(xaf_item_node(al_car(Bxs)))) of
                    true ->
                        (xaf_list_len(Bxs) =:= 2);
                    false -> nil
                end;
            false -> nil
        end,
        NormBxs = case al_truthy(IsSingle) of
            true -> [al_car(al_cdr(Items))];
            false -> Bxs
        end,
        {values, RhsPairs, Nb} = xaf_disc_prep_let_bnds(NormBxs, Bound, Bound, true, nil),
        S0 = case (al_truthy(IsIf) andalso (N =:= 4)) of
            true -> al_cons(al_vec([enter, xaf_item_node(al_nth(3, Items)), Bound, Fctx]), Rem1);
            false -> Rem1
        end,
        S1 = case (al_truthy(IsIf) andalso (N =:= 4)) of
            true -> al_cons(al_vec([enter, xaf_item_node(al_nth(2, Items)), Nb, Fctx]), S0);
            false -> xaf_disc_push_items(al_cdr(al_cdr(Items)), Nb, Fctx, S0)
        end,
        xaf_disc_push_pairs_rev(lists:reverse(RhsPairs), Fctx, S1);
        false -> case (((Hn =:= "if-match") orelse (Hn =:= "when-match")) andalso (N >= 4)) of
            true -> IsIf_1 = (Hn =:= "if-match"),
            PatNd = xaf_item_node(al_car(al_cdr(Items))),
            B1 = xaf_bind_pat_specials(PatNd, Bound),
            B2 = xaf_bind_pat_vars(PatNd, B1),
            Dflts = lists:reverse(xaf_t18_pat_dflt_items(PatNd, nil)),
            S0_1 = case (al_truthy(IsIf_1) andalso (N =:= 5)) of
                true -> al_cons(al_vec([enter, xaf_item_node(al_nth(4, Items)), Bound, Fctx]), Rem1);
                false -> Rem1
            end,
            _Th1 = case (al_truthy(IsIf_1) andalso (N =:= 5)) of
                true -> al_cons(al_vec([enter, xaf_item_node(al_nth(3, Items)), B2, Fctx]), S0_1);
                false -> xaf_disc_push_items(al_cdr(al_cdr(al_cdr(Items))), B2, Fctx, S0_1)
            end,
            _Th2 = xaf_disc_push_items(Dflts, Bound, Fctx, _Th1),
            al_cons(al_vec([enter, xaf_item_node(al_nth(2, Items)), Bound, Fctx]), _Th2);
            false -> xaf_disc_push_items(al_cdr(Items), Bound, Fctx, Rem1)
        end
    end.

%% Extracts template holes for `if-some`/`when-some`/`if-match`/`when-match` in `xaf-disc-extract-holes`.
% -spec xaf_t18_disc_extract_form(string(), any(), any(), any(), any(), any()) -> any().
xaf_t18_disc_extract_form(Thn, Tits, Nits, GsMap, CurB, Hmap) ->
    N = xaf_list_len(Tits),
    case (((Thn =:= "if-some") orelse (Thn =:= "when-some")) andalso
        (N >= 3) andalso
        (al_at(xaf_item_node(al_car(al_cdr(Tits))), 0) =:= list) andalso
        (al_at(xaf_item_node(al_car(al_cdr(Nits))), 0) =:= list)) of
        true -> IsIf = (Thn =:= "if-some"),
        Tbxs = al_at(xaf_item_node(al_car(al_cdr(Tits))), 1),
        Nbxs = al_at(xaf_item_node(al_car(al_cdr(Nits))), 1),
        IsSingle = case (is_list(Nbxs) andalso Nbxs =/= []) of
            true ->
                case al_truthy(xaf_is_sym_node(xaf_item_node(al_car(Nbxs)))) of
                    true ->
                        (xaf_list_len(Nbxs) =:= 2);
                    false -> nil
                end;
            false -> nil
        end,
        Tn = case al_truthy(IsSingle) of
            true -> [al_car(al_cdr(Tits))];
            false -> Tbxs
        end,
        Nn = case al_truthy(IsSingle) of
            true -> [al_car(al_cdr(Nits))];
            false -> Nbxs
        end,
        {values, Okb, Hm1, Gs2, B2} = xaf_disc_extract_let_bnds(Tn, Nn, GsMap, CurB, CurB, true, GsMap, Hmap),
        case (Okb =:= nil orelse Okb =:= []) of
            true -> {values, nil, nil};
            false -> case (al_truthy(IsIf) andalso (N =:= 4)) of
                true -> {values, Okt, Hm2} = xaf_disc_extract_holes(xaf_item_node(al_nth(2, Tits)), xaf_item_node(al_nth(2, Nits)), Gs2, B2, Hm1),
                case (Okt =:= nil orelse Okt =:= []) of
                    true -> {values, nil, nil};
                    false ->
                        xaf_disc_extract_holes(
                            xaf_item_node(al_nth(3, Tits)),
                            xaf_item_node(al_nth(3, Nits)),
                            GsMap,
                            CurB,
                            Hm2
                        )
                end;
                false -> xaf_disc_extract_items(al_cdr(al_cdr(Tits)), al_cdr(al_cdr(Nits)), Gs2, B2, Hm1)
            end
        end;
        false -> case (((Thn =:= "if-match") orelse (Thn =:= "when-match")) andalso (N >= 4)) of
            true -> IsIf_1 = (Thn =:= "if-match"),
            Tpat = xaf_item_node(al_car(al_cdr(Tits))),
            Npat = xaf_item_node(al_car(al_cdr(Nits))),
            B2_1 = xaf_bind_pat_vars(Npat, CurB),
            {values, Okp, Hm0} = xaf_t18_disc_extract_pat(Tpat, Npat, GsMap, CurB, Hmap),
            case (Okp =:= nil orelse Okp =:= []) of
                true -> {values, nil, nil};
                false ->
                    {values, Oks, Hm1_1} = xaf_disc_extract_holes(
                        xaf_item_node(al_nth(2, Tits)),
                        xaf_item_node(al_nth(2, Nits)),
                        GsMap,
                        CurB,
                        Hm0
                    ),
                    case (Oks =:= nil orelse Oks =:= []) of
                        true -> {values, nil, nil};
                        false -> case (al_truthy(IsIf_1) andalso (N =:= 5)) of
                            true -> {values, Okt_1, Hm2_1} = xaf_disc_extract_holes(
                                xaf_item_node(al_nth(3, Tits)),
                                xaf_item_node(al_nth(3, Nits)),
                                GsMap,
                                B2_1,
                                Hm1_1
                            ),
                            case (Okt_1 =:= nil orelse Okt_1 =:= []) of
                                true -> {values, nil, nil};
                                false ->
                                    xaf_disc_extract_holes(
                                        xaf_item_node(al_nth(4, Tits)),
                                        xaf_item_node(al_nth(4, Nits)),
                                        GsMap,
                                        CurB,
                                        Hm2_1
                                    )
                            end;
                            false -> xaf_disc_extract_items(
                                al_cdr(al_cdr(al_cdr(Tits))),
                                al_cdr(al_cdr(al_cdr(Nits))),
                                GsMap,
                                B2_1,
                                Hm1_1
                            )
                        end
                    end
            end;
            false -> xaf_disc_extract_items(Tits, Nits, GsMap, CurB, Hmap)
        end
    end.

%% Self-test part 1: record patterns (inline when <= 88 cols, wrapped one field per line when long),
%% `(: p T)` kept on one line, and idempotence on Contract Section 7 examples.
% local
% !caps: (!io !fs !exec)
xaf_st_t18_patterns() ->
    All = al_vec([true, true, true, true, nil, nil]),
    xaf_all_pass(
        xaf_st_unchanged(
            "t18-contract-examples-idempotent",
            ("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n" ++ "(def route ((q Req)) -> i64\n" ++ "  (match q\n" ++ "    ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) tmo))\n" ++ "    ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n" ++ "(def describe (v)\n" ++ "  (match v\n" ++ "    (nil 0)\n" ++ "    ((: n i64) n)\n" ++ "    ((: s str) (len s))\n" ++ "    ((record (:path p) &open) (len p))))\n"),
            All
        ),
        xaf_st_case(
            "t18-long-record-pattern-wraps-one-per-line",
            ("(def handle (req)\n" ++ "  (match req\n" ++ "    ((record (:method \"POST\") (:path p) (:host) (:timeout :opt tmo 5000) (:retries :opt r 3) &open)\n" ++ "     (list p host tmo r))))\n"),
            ("(def handle (req)\n" ++ "  (match req\n" ++ "    ((record\n" ++ "       (:method \"POST\")\n" ++ "       (:path p)\n" ++ "       (:host)\n" ++ "       (:timeout :opt tmo 5000)\n" ++ "       (:retries :opt r 3)\n" ++ "       &open)\n" ++ "      (list p host tmo r))))\n"),
            All
        ),
        xaf_st_case(
            "t18-type-pattern-joins-one-line",
            ("(def classify (v)\n" ++ "  (match v\n" ++ "    ((:\n" ++ "       n\n" ++ "       i64)\n" ++ "     n)))\n"),
            ("(def classify (v)\n" ++ "  (match v\n" ++ "    ((: n i64) n)))\n"),
            All
        ),
        xaf_st_case(
            "t18-record-default-formatted-as-expr",
            ("(def dflt-fmt (v a b c)\n" ++ "  (match v\n" ++ "    ((record (:a x) (:b :opt y (and (and a b) c))) (list x y))))\n"),
            ("(def dflt-fmt (v a b c)\n" ++ "  (match v\n" ++ "    ((record (:a x) (:b :opt y (and a b c))) (list x y))))\n"),
            All
        ),
        xaf_st_case(
            "t18-long-if-some-and-if-match-wrap",
            ("(def long-forms (v a b)\n" ++ "  (if-some ((first-val (compute-first a)) (second-val (compute-second first-val b))) (combine first-val second-val) (fallback-value a b))\n" ++ "  (if-match (record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) v (+ (len p) tmo) -1))\n"),
            ("(def long-forms (v a b)\n" ++ "  (if-some\n" ++ "    ((first-val (compute-first a)) (second-val (compute-second first-val b)))\n" ++ "    (combine first-val second-val)\n" ++ "    (fallback-value a b))\n" ++ "  (if-match (record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) v\n" ++ "    (+ (len p) tmo)\n" ++ "    -1))\n"),
            All
        )
    ).

%% Boolean self-test assertion printing PASS/FAIL like `xaf-st-case`.
% local
% !caps: !io
% -spec xaf_st_t18_bool(string(), boolean(), string()) -> boolean().
xaf_st_t18_bool(Name, Ok, Msg) ->
    case al_truthy(Ok) of
        true ->
            print(("  [PASS] " ++ Name)),
            true;
        false ->
            print(("  [FAIL] " ++ Name ++ ": " ++ Msg)),
            nil
    end.

%% Self-test part 2: if-some, when-some, if-match, when-match formatting, ->> bad heads, and discovery binders.
% local
% !caps: (!io !fs !exec)
xaf_st_t18_forms_and_discovery() ->
    All = al_vec([true, true, true, true, nil, nil]),
    xaf_all_pass(
        xaf_st_unchanged(
            "t18-binding-forms-inline-and-multiline",
            ("(def g (v)\n" ++ "  (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n" ++ "(def h (a b)\n" ++ "  (if-some ((x a) (y (+ x b))) (list x y) 'none))\n" ++ "(def w1 (a)\n" ++ "  (when-some (x a)\n" ++ "    (print x)\n" ++ "    (+ x 1)))\n" ++ "(def w2 (v)\n" ++ "  (when-match (record (:host) &open) v\n" ++ "    (print host)\n" ++ "    (len host)))\n"),
            All
        ),
        xaf_st_t18_bool(
            "t18-thread-bad-heads-include-four-forms",
            case al_truthy(xaf_thread_bad_head_p("if-some")) of
                true ->
                    case al_truthy(xaf_thread_bad_head_p("when-some")) of
                        true ->
                            case al_truthy(xaf_thread_bad_head_p("if-match")) of
                                true ->
                                    xaf_thread_bad_head_p("when-match");
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            "if-some/when-some/if-match/when-match rejected as ->> heads"
        ),
        xaf_st_t18_bool(
            "t18-binder-discovery-puns-types-defaults",
            begin
                {values, _Ok1, Its1, _Tr1} = xaf_parse_cst("(record (:host) (:port p) (:tmo :opt tmo (+ z 1)) &open)"),
                {values, _Ok2, Its2, _Tr2} = xaf_parse_cst("(: x (or i64 str))"),
                Pnd = xaf_item_node(al_car(Its1)),
                B = xaf_bind_pat_vars(Pnd, #{}),
                Pnd2 = xaf_item_node(al_car(Its2)),
                B2 = xaf_bind_pat_vars(Pnd2, #{}),
                Dflts = xaf_t18_pat_dflt_items(Pnd, nil),
                (maps:is_key("host", B) andalso
                    maps:is_key("p", B) andalso
                    maps:is_key("tmo", B) andalso
                    (not maps:is_key(":host", B)) andalso
                    (not maps:is_key("z", B)) andalso
                    (not maps:is_key("&open", B)) andalso
                    maps:is_key("x", B2) andalso
                    (not maps:is_key("i64", B2)) andalso
                    (not maps:is_key("str", B2)) andalso
                    (not maps:is_key("or", B2)) andalso
                    (xaf_list_len(Dflts) =:= 1))
            end,
            "record puns/binders discovered, types/keys/defaults excluded, default item found"
        ),
        xaf_st_unchanged(
            "t18-pun-shadows-and-or-no-bogus-flatten",
            ("(def f (v)\n" ++ "  (match v\n" ++ "    ((record (:and)) (and (and 1 2) 3))))\n"),
            All
        ),
        xaf_st_unchanged(
            "t18-fold-record-pun-shadows-import-blocked",
            ("(module foo (export bar) (def bar () -> i64 999))\n" ++ "(import foo)\n" ++ "(defmacro match-bar (x b)\n" ++ "  `(match ,x\n" ++ "     ((record (:bar)) ,b)))\n" ++ "(def main (r)\n" ++ "  (match r\n" ++ "    ((record (:bar)) (+ bar 1))))\n"),
            al_vec([true, true, true, true, true, nil])
        ),
        xaf_st_cmt_ok(
            "t18-if-when-match-pattern-eol-comment-preserved",
            ("(def f1 ((v any)) -> i64\n" ++ "  (if-match (Some x) ; pattern comment\n" ++ "    v\n" ++ "    (let ((a 1)) (let ((b 2)) (+ x a b)))\n" ++ "    0))\n" ++ "(def f2 ((v any)) -> i64\n" ++ "  (when-match (Some x) ; pattern comment\n" ++ "    v\n" ++ "    (let ((a 1)) (let ((b 2)) (+ x a b)))\n" ++ "    99))\n"),
            All
        ),
        xaf_st_t18_bool(
            "t18-disc-alpha-default-uses-outer-binder",
            begin
                {values, _Ok, Its, _Tr} = xaf_parse_cst("(let ((a 1)) (match v ((record (:a) (:b :opt b (+ a 1))) (+ a b))))"),
                Nd = xaf_item_node(al_car(Its)),
                An = xaf_disc_alpha_norm(Nd, nil),
                Out = xaf_emit_node("", An, 0),
                ((not (Out =:= "")) andalso
                    (string_find(Out, "(:b :opt b (+ v0# 1))", 0) >= 0) andalso
                    (string_find(Out, "(+ a b)", 0) >= 0))
            end,
            "default (+ a 1) renames outer a -> v0# while body (+ a b) keeps pun-shadowed a"
        )
    ).

%% Master Wave-T18 self-test entry point called from `xaf-run-self-test`.
% !caps: (!io !fs !exec)
xaf_run_wave_t18_self_tests() ->
    xaf_all_pass(xaf_st_t18_patterns(), xaf_st_t18_forms_and_discovery()).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

