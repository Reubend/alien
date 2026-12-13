% [Alien pure view (erlang) | 6 fns, 0 structs | 1 effectful]
-module(alien_mod).
-export([xaf_t21a_add_newtype_defs/3, xaf_t21a_emit_newtype/6, xaf_t21a_xform_newtype/4, xaf_run_wave_t21a_self_tests/0]).

%% Construct a rebuilt newtype CST list node tagged `'t21a-newtype` for custom layout emission.
% local
xaf_t21a_mk_node(Items, Trail) ->
    al_vec([list, Items, Trail, -1, -1, -1, 't21a-newtype']).

%% Register a newtype's type name and generated helper names (`make-<n>`, `<n>-p`, `<n>-<field>`, `<n>-with-<field>`) in topdefs.
% -spec xaf_t21a_add_newtype_defs(string(), any(), xaf_strset()) -> xaf_strset().
xaf_t21a_add_newtype_defs(Sn, R2, Topdefs) ->
    FStr = case ((is_list(R2) andalso R2 =/= []) andalso al_pairp(al_cdr(R2))) of
        true ->
            Fn = xaf_sym_low(xaf_item_node(al_car(al_cdr(R2)))),
            case (Fn =:= nil orelse Fn =:= []) of
                true -> "val";
                false -> Fn
            end;
        false -> "val"
    end,
    T1 = al_put(al_put(al_put(Topdefs, Sn, true), ("make-" ++ Sn), true), (Sn ++ "-p"), true),
    al_put(al_put(T1, (Sn ++ "-" ++ FStr), true), (Sn ++ "-with-" ++ FStr), true).

%% Render a comment-free item inline at `col` within bounded single-line budget, or nil when multiline or over budget.
% local
% -spec xaf_t21a_inline_item(string(), list(), integer()) -> any().
xaf_t21a_inline_item(Src, It, Col) ->
    case ((not al_null(xaf_item_triv(It))) orelse (al_len(xaf_item_eol(It)) > 0)) of
        true -> nil;
        false -> xaf_try_emit_single(Src, xaf_item_node(It), Col, -1)
    end.

%% Emit a `(newtype Hdr Base [field])` node: one line when it fits (<= 88 cols), else header + base then field.
% -spec xaf_t21a_emit_newtype(string(), list(), string(), list(list()), any(), integer()) -> string().
xaf_t21a_emit_newtype(Src, Nd, HdS, Args, Trail, Col) ->
    N = xaf_list_len(Args),
    case ((N < 2) orelse (N > 3)) of
        true ->
            xaf_emit_close(
                ("(" ++ HdS ++ case (Args =:= nil orelse Args =:= []) of
                    true -> "";
                    false -> ("\n" ++ xaf_emit_lines_loop(Src, Args, al_wrap((Col + 2)), nil))
                end),
                Trail,
                al_wrap((Col + 2))
            );
        false ->
            HdrIt = al_car(Args),
            BaseIt = al_car(al_cdr(Args)),
            HasF = (N =:= 3),
            FIt = case al_truthy(HasF) of
                true -> al_nth(2, Args);
                false -> nil
            end,
            Hcol = al_wrap((Col + al_wrap((al_len(HdS) + 2)))),
            HdrInl = xaf_t21a_inline_item(Src, HdrIt, Hcol),
            Bcol = case (HdrInl =:= nil orelse HdrInl =:= []) of
                true -> al_wrap((Col + 2));
                false -> al_wrap((Hcol + al_wrap((al_len(HdrInl) + 1))))
            end,
            BaseInl = case (HdrInl =:= nil orelse HdrInl =:= []) of
                true -> nil;
                false -> xaf_t21a_inline_item(Src, BaseIt, Bcol)
            end,
            Fcol = case (BaseInl =:= nil orelse BaseInl =:= []) of
                true -> al_wrap((Col + 2));
                false -> al_wrap((Bcol + al_wrap((al_len(BaseInl) + 1))))
            end,
            FInl = case (al_truthy(HasF) andalso (not (BaseInl =:= nil orelse BaseInl =:= []))) of
                true -> xaf_t21a_inline_item(Src, FIt, Fcol);
                false -> nil
            end,
            OneLine = case (not (Trail =:= nil orelse Trail =:= [])) of
                true -> nil;
                false -> case ((HdrInl =:= nil orelse HdrInl =:= []) orelse (BaseInl =:= nil orelse BaseInl =:= [])) of
                    true -> nil;
                    false -> case (al_truthy(HasF) andalso (FInl =:= nil orelse FInl =:= [])) of
                        true -> nil;
                        false -> S = case al_truthy(HasF) of
                            true -> ("(" ++ HdS ++ " " ++ HdrInl ++ " " ++ BaseInl ++ " " ++ FInl ++ ")");
                            false -> ("(" ++ HdS ++ " " ++ HdrInl ++ " " ++ BaseInl ++ ")")
                        end,
                        case (al_wrap((Col + al_len(S))) =< 88) of
                            true -> S;
                            false -> nil
                        end
                    end
                end
            end,
            case (not (OneLine =:= nil orelse OneLine =:= [])) of
                true -> OneLine;
                false -> case (al_truthy(HasF) andalso
                    (not (HdrInl =:= nil orelse HdrInl =:= [])) andalso
                    (not (BaseInl =:= nil orelse BaseInl =:= [])) andalso
                    (al_wrap((Col + al_wrap((al_len(HdS) + al_wrap((al_len(HdrInl) + al_wrap((al_len(BaseInl) + 4)))))))) =< 88)) of
                    true -> xaf_emit_close(
                        ("(" ++ HdS ++ " " ++ HdrInl ++ " " ++ BaseInl ++ "\n" ++ xaf_emit_lines_loop(Src, [FIt], al_wrap((Col + 2)), nil)),
                        Trail,
                        al_wrap((Col + 2))
                    );
                    false -> case (not (HdrInl =:= nil orelse HdrInl =:= [])) of
                        true -> xaf_emit_close(
                            ("(" ++ HdS ++ " " ++ HdrInl ++ "\n" ++ xaf_emit_lines_loop(Src, al_cdr(Args), al_wrap((Col + 2)), nil)),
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

%% Transform a `(newtype Hdr Base [field])` declaration: transform its base type and canonicalize layout when needed.
% -spec xaf_t21a_xform_newtype(list(), list(list()), map(), list()) -> any().
xaf_t21a_xform_newtype(Nd, Items, Bound, Flags) ->
    N = xaf_list_len(Items),
    case ((N < 3) orelse (N > 4)) of
        true -> {values, nil, Nd};
        false ->
            HdIt = al_car(Items),
            HdrIt = al_car(al_cdr(Items)),
            BaseIt = al_nth(2, Items),
            HdrNd = xaf_item_node(HdrIt),
            B1 = case ((al_at(HdrNd, 0) =:= list) andalso
                al_pairp(al_at(HdrNd, 1)) andalso
                al_pairp(al_cdr(al_at(HdrNd, 1)))) of
                true -> al_put(Bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(al_cdr(al_at(HdrNd, 1)), al_map_get_or(Bound, "__xaf_fn_tparams__", #{})));
                false -> Bound
            end,
            {values, Bchg, Bnd2} = xaf_xform_type_node(xaf_item_node(BaseIt), B1, Flags),
            BaseIt2 = case al_truthy(Bchg) of
                true -> xaf_item_with_node(BaseIt, Bnd2);
                false -> BaseIt
            end,
            Items2 = case (N =:= 4) of
                true -> [HdIt, HdrIt, BaseIt2, al_nth(3, Items)];
                false -> [HdIt, HdrIt, BaseIt2]
            end,
            Cand = xaf_t21a_mk_node(Items2, al_at(Nd, 2)),
            Src = al_map_get_or(Bound, "__xaf_src__", ""),
            St = xaf_node_start(Nd),
            En = xaf_node_end(Nd),
            case (al_truthy(Bchg) orelse (St < 0) orelse (al_len(Src) =:= 0)) of
                true -> {values, true, Cand};
                false ->
                    Col = xaf_node_col(Nd),
                    HdS = xaf_emit_node(Src, xaf_item_node(HdIt), al_wrap((Col + 1))),
                    Emitted = xaf_t21a_emit_newtype(Src, Cand, HdS, al_cdr(Items2), al_at(Nd, 2), Col),
                    case (Emitted =:= al_sub(Src, St, En)) of
                        true -> {values, nil, Nd};
                        false -> {values, true, Cand}
                    end
            end
    end.

%% Exercise one-line fitting, header+base then field wrapping, module nesting, `->>` guard, and idempotence for newtype.
% !caps: (!io !fs !exec)
xaf_run_wave_t21a_self_tests() ->
    Flags = al_vec([true, true, true, true, nil, nil]),
    xaf_all_pass(
        xaf_st_case(
            "t21a-newtype-collapse-short",
            ("(newtype UserId\n" ++ "  i64)\n" ++ "(newtype Price\n" ++ "  f64\n" ++ "  amount)\n"),
            ("(newtype UserId i64)\n" ++ "(newtype Price f64 amount)\n"),
            Flags
        ),
        xaf_st_unchanged(
            "t21a-newtype-one-line-and-module",
            ("(newtype UserId i64)\n" ++ "(newtype (Id a) i64)\n" ++ "(newtype (Cb !e) (fn (i64) i64 !e))\n" ++ "(newtype Port (i64 p (and (>= p 1) (<= p 65535))))\n" ++ "(newtype Buf (!vec i64))\n" ++ "(module acct\n" ++ "  (export UserId make-userid userid-val)\n" ++ "  (newtype UserId i64))\n"),
            Flags
        ),
        xaf_st_case(
            "t21a-newtype-wrap-field-over-88",
            "(newtype AccountTransactionIdentifier (i64 p (and (>= p 1) (<= p 999999999))) transaction-id)\n",
            ("(newtype AccountTransactionIdentifier (i64 p (and (>= p 1) (<= p 999999999)))\n" ++ "  transaction-id)\n"),
            Flags
        ),
        xaf_st_case(
            "t21a-newtype-wrap-base-and-field-over-88",
            "(newtype VeryLongAccountTransactionIdentifier (i64 p (and (>= p 1) (<= p 999999999999))) transaction-id)\n",
            ("(newtype VeryLongAccountTransactionIdentifier\n" ++ "  (i64 p (and (>= p 1) (<= p 999999999999)))\n" ++ "  transaction-id)\n"),
            Flags
        ),
        begin
            S1 = ("(newtype AccountTransactionIdentifier (i64 p (and (>= p 1) (<= p 999999999)))\n" ++ "  transaction-id)\n"),
            OkIdem = xaf_st_unchanged("t21a-newtype-wrap-idempotent", S1, Flags),
            OkBad = xaf_thread_bad_head_p("newtype"),
            print(
                (case al_truthy(OkBad) of
                    true -> "  [PASS] ";
                    false -> "[FAIL] "
                end ++ "t21a-newtype-thread-bad-head")
            ),
            case al_truthy(OkIdem) of true -> OkBad; false -> nil end
        end
    ).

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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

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

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

