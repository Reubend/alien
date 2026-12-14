% [Alien pure view (erlang) | 196 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xav_t2_find_ev_sec/2, xav_t2_find_section/1, xav_t2_find_air_fn_tag/1, xav_t2_conv_has_p/2, xav_t2_recompute_layout/3, xav_t2_bytes/1, xav_t2_lmod_funcs/1, xav_t2_find_air_fn/2, xav_t2_air_fn_parts/1, xav_t2_check_air_abi_mod/1, xav_t2_scan_air_calls/5, xav_t2_seed_raw_mv_mvmin/4, xav_tier2_verify_mod/4, xav_t2_raw_mv_set/2, xav_x64_tier2_verify_mod/3, xav_a64_tier2_verify_mod/3]).

%% Extract the first section tagged `tag` from an `(ev 1 ...)` evidence element, or nil.
% -spec xav_t2_find_ev_sec(any(), string()) -> any().
xav_t2_find_ev_sec(Ev, Tag) ->
    case (not ((is_list(Ev) andalso Ev =/= []) andalso
        (xav_list_len(Ev) >= 2) andalso
        (xav_air_id(al_car(Ev)) =:= "ev"))) of
        true -> nil;
        false -> xav_t2_find_sec_loop(al_cdr(al_cdr(Ev)), Tag)
    end.

%% Tail loop finding a section tagged `tag` in evidence sections `xs`.
% local
% -spec xav_t2_find_sec_loop(any(), string()) -> any().
xav_t2_find_sec_loop(Xs, Tag) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Xs)) andalso (xav_air_id(al_car(al_car(Xs))) =:= Tag)) of
            true -> al_car(Xs);
            false -> xav_t2_find_sec_loop(al_cdr(Xs), Tag)
        end
    end.

%% Extract the `(tier2-v1 ...)` section from an `(ev 1 ...)` evidence element, or nil.
xav_t2_find_section(Ev) ->
    xav_t2_find_ev_sec(Ev, "tier2-v1").

%% Extract the AIR function name from an `(ev 1 ... (air-fn NAME) ...)` evidence element, or nil.
xav_t2_find_air_fn_tag(Ev) ->
    S = xav_t2_find_ev_sec(Ev, "air-fn"),
    case ((is_list(S) andalso S =/= []) andalso (xav_list_len(S) =:= 2)) of
        true -> xav_air_id(al_nth(1, S));
        false -> nil
    end.

%% True when convention descriptor `conv` contains `tag`.
% -spec xav_t2_conv_has_p(any(), string()) -> boolean().
xav_t2_conv_has_p(Conv, Tag) ->
    case (Conv =:= nil orelse Conv =:= []) of
        true -> nil;
        false -> case (is_list(Conv) andalso Conv =/= []) of
            true -> case xav_t2_conv_has_p(al_car(Conv), Tag) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xav_t2_conv_has_p(al_cdr(Conv), Tag)
            end;
            false -> (xav_air_id(Conv) =:= Tag)
        end
    end.

%% True when representation `r` is SIMD (list `(vec ...)` or `"simd"`).
% local
% -spec xav_t2_rep_simd_p(any()) -> boolean().
xav_t2_rep_simd_p(R) ->
    (((is_list(R) andalso R =/= []) andalso (xav_air_id(al_car(R)) =:= "vec")) orelse
        (xav_air_id(R) =:= "simd")).

%% True when representation `r` is scalar FP (`f64` or `f32`).
% local
% -spec xav_t2_rep_fp_p(any()) -> boolean().
xav_t2_rep_fp_p(R) ->
    Id = xav_air_id(R),
    ((Id =:= "f64") orelse (Id =:= "f32")).

%% True when any representation in `reps` is SIMD.
% local
% -spec xav_t2_any_simd_p(any()) -> boolean().
xav_t2_any_simd_p(Reps) ->
    case (not (is_list(Reps) andalso Reps =/= [])) of
        true -> nil;
        false -> case al_truthy(xav_t2_rep_simd_p(al_car(Reps))) of
            true -> true;
            false -> xav_t2_any_simd_p(al_cdr(Reps))
        end
    end.

%% FP register name at index `fidx` for `arch` ("x64" or "a64").
% local
% -spec xav_t2_fp_reg_name(string(), integer()) -> string().
xav_t2_fp_reg_name(Arch, Fidx) ->
    case (Arch =:= "a64") of
        true ->
            ("d" ++ al_str(case (Fidx < 8) of
    true -> Fidx;
    false -> al_wrap((Fidx + 8))
end));
        false -> ("xmm" ++ al_str(Fidx))
    end.

%% Independently recompute `(layout-rows . m-tier2)` for `arch`, convention `conv`, and parameter reps `preps`.
% -spec xav_t2_recompute_layout(string(), any(), any()) -> any().
xav_t2_recompute_layout(Arch, Conv, Preps) ->
    V2P = case al_truthy(xav_t2_conv_has_p(Conv, "raw-f64-v2")) of
        true ->
            (not al_truthy(xav_t2_any_simd_p(Preps)));
        false -> nil
    end,
    A64P = (Arch =:= "a64"),
    Gcap = case al_truthy(A64P) of
        true -> 8;
        false -> 6
    end,
    Fcap = case (not al_truthy(V2P)) of
        true -> 8;
        false -> case al_truthy(A64P) of
            true -> 16;
            false -> 15
        end
    end,
    xav_t2_recompute_loop(Arch, V2P, Gcap, Fcap, Preps, 0, 0, 0, 0, 0, nil).

%% Tail loop for xav-t2-recompute-layout building `(POS REP CLASS LOC)` entries.
% local
% -spec xav_t2_recompute_loop(string(), boolean(), integer(), integer(), any(), integer(), integer(), integer(), integer(), integer(), any()) -> any().
xav_t2_recompute_loop(Arch, V2P, Gcap, Fcap, Reps, Pos, Gi, Fi, T2, Ei, Acc) ->
    case (not (is_list(Reps) andalso Reps =/= [])) of
        true -> al_cons(lists:reverse(Acc), T2);
        false ->
            R = al_car(Reps),
            SimdP = xav_t2_rep_simd_p(R),
            FpP = xav_t2_rep_fp_p(R),
            case (al_truthy(V2P) andalso al_truthy(FpP) andalso (Fi < Fcap)) of
                true -> xav_t2_recompute_loop(
                    Arch,
                    V2P,
                    Gcap,
                    Fcap,
                    al_cdr(Reps),
                    al_wrap((Pos + 1)),
                    Gi,
                    al_wrap((Fi + 1)),
                    T2,
                    Ei,
                    al_cons([Pos, R, "fp", xav_t2_fp_reg_name(Arch, Fi)], Acc)
                );
                false -> case (al_truthy(V2P) andalso al_truthy(FpP) andalso (Fi < 32)) of
                    true -> xav_t2_recompute_loop(
                        Arch,
                        V2P,
                        Gcap,
                        Fcap,
                        al_cdr(Reps),
                        al_wrap((Pos + 1)),
                        Gi,
                        al_wrap((Fi + 1)),
                        al_wrap((T2 + 1)),
                        Ei,
                        al_cons([Pos, R, "tier2", T2], Acc)
                    );
                    false -> case (al_truthy(V2P) andalso al_truthy(FpP)) of
                        true -> xav_t2_recompute_loop(
                            Arch,
                            V2P,
                            Gcap,
                            Fcap,
                            al_cdr(Reps),
                            al_wrap((Pos + 1)),
                            Gi,
                            al_wrap((Fi + 1)),
                            T2,
                            Ei,
                            al_cons([Pos, R, "boxed", nil], Acc)
                        );
                        false -> case ((not al_truthy(V2P)) andalso (al_truthy(FpP) orelse al_truthy(SimdP)) andalso (Fi < Fcap)) of
                            true -> xav_t2_recompute_loop(
                                Arch,
                                V2P,
                                Gcap,
                                Fcap,
                                al_cdr(Reps),
                                al_wrap((Pos + 1)),
                                Gi,
                                al_wrap((Fi + 1)),
                                T2,
                                Ei,
                                al_cons([Pos, R, "fp", xav_t2_fp_reg_name(Arch, Fi)], Acc)
                            );
                            false -> case ((not al_truthy(V2P)) andalso (al_truthy(FpP) orelse al_truthy(SimdP))) of
                                true -> xav_t2_recompute_loop(
                                    Arch,
                                    V2P,
                                    Gcap,
                                    Fcap,
                                    al_cdr(Reps),
                                    al_wrap((Pos + 1)),
                                    Gi,
                                    al_wrap((Fi + 1)),
                                    T2,
                                    al_wrap((Ei + case al_truthy(SimdP) of
                                        true -> 2;
                                        false -> 1
                                    end)),
                                    al_cons([
                                        Pos,
                                        R,
                                        "extra",
                                        [
                                            Ei,
                                            case al_truthy(SimdP) of
                                                true -> "simd";
                                                false -> "fp"
                                            end
                                        ]
                                    ], Acc)
                                );
                                false -> case (Gi < Gcap) of
                                    true -> xav_t2_recompute_loop(
                                        Arch,
                                        V2P,
                                        Gcap,
                                        Fcap,
                                        al_cdr(Reps),
                                        al_wrap((Pos + 1)),
                                        al_wrap((Gi + 1)),
                                        Fi,
                                        T2,
                                        Ei,
                                        al_cons([Pos, R, "gpr", Gi], Acc)
                                    );
                                    false -> xav_t2_recompute_loop(
                                        Arch,
                                        V2P,
                                        Gcap,
                                        Fcap,
                                        al_cdr(Reps),
                                        al_wrap((Pos + 1)),
                                        al_wrap((Gi + 1)),
                                        Fi,
                                        T2,
                                        al_wrap((Ei + 1)),
                                        al_cons([Pos, R, "extra", [Ei, "gpr"]], Acc)
                                    )
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Compare two representation S-expressions (handles atoms and `(vec ...)` lists).
% local
% -spec xav_t2_rep_eq_p(any(), any()) -> boolean().
xav_t2_rep_eq_p(A, B) ->
    case ((is_list(A) andalso A =/= []) andalso (is_list(B) andalso B =/= [])) of
        true -> case al_truthy(xav_t2_rep_eq_p(al_car(A), al_car(B))) of
            true ->
                xav_t2_rep_eq_p(al_cdr(A), al_cdr(B));
            false -> nil
        end;
        false -> case ((is_list(A) andalso A =/= []) orelse (is_list(B) andalso B =/= [])) of
            true -> nil;
            false -> (xav_air_id(A) =:= xav_air_id(B))
        end
    end.

%% Compare two representation lists element-by-element.
% local
% -spec xav_t2_reps_eq_p(any(), any()) -> boolean().
xav_t2_reps_eq_p(Xs, Ys) ->
    case ((Xs =:= nil orelse Xs =:= []) andalso (Ys =:= nil orelse Ys =:= [])) of
        true -> true;
        false -> case ((not (is_list(Xs) andalso Xs =/= [])) orelse (not (is_list(Ys) andalso Ys =/= []))) of
            true -> nil;
            false -> case al_truthy(xav_t2_rep_eq_p(al_car(Xs), al_car(Ys))) of
                true -> xav_t2_reps_eq_p(al_cdr(Xs), al_cdr(Ys));
                false -> nil
            end
        end
    end.

%% Compare one dumped layout row `(POS REP CLASS LOC)` against an expected recomputed row.
% local
% -spec xav_t2_row_eq_p(any(), any()) -> boolean().
xav_t2_row_eq_p(Got, Exp) ->
    case (is_list(Got) andalso Got =/= []) of
        true ->
            case (xav_list_len(Got) =:= 4) of
                true ->
                    case (al_nth(0, Got) =:= al_nth(0, Exp)) of
                        true ->
                            case al_truthy(xav_t2_rep_eq_p(al_nth(1, Got), al_nth(1, Exp))) of
                                true ->
                                    case (xav_air_id(al_nth(2, Got)) =:= al_nth(2, Exp)) of
                                        true ->
                                            begin
                                                Gl = al_nth(3, Got),
                                                El = al_nth(3, Exp),
                                                case (is_list(El) andalso (xav_air_id(Gl) =:= El)) of
                                                    true -> true;
                                                    false -> case (al_truthy(fixnump(El)) andalso (Gl =:= El)) of
                                                        true -> true;
                                                        false -> case ((El =:= nil orelse El =:= []) andalso (Gl =:= nil orelse Gl =:= [])) of
                                                            true -> true;
                                                            false -> case ((is_list(El) andalso El =/= []) andalso
                                                                (is_list(Gl) andalso Gl =/= []) andalso
                                                                (xav_list_len(Gl) =:= 2) andalso
                                                                (al_nth(0, Gl) =:= al_nth(0, El)) andalso
                                                                (xav_air_id(al_nth(1, Gl)) =:= al_nth(1, El))) of
                                                                true -> true;
                                                                false -> nil
                                                            end
                                                        end
                                                    end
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
    end.

%% True when dumped layout row list `gots` matches recomputed rows `exps` entry for entry.
% local
% -spec xav_t2_layout_eq_p(any(), any()) -> boolean().
xav_t2_layout_eq_p(Gots, Exps) ->
    case ((Gots =:= nil orelse Gots =:= []) andalso (Exps =:= nil orelse Exps =:= [])) of
        true -> true;
        false -> case ((not (is_list(Gots) andalso Gots =/= [])) orelse (not (is_list(Exps) andalso Exps =/= []))) of
            true -> nil;
            false -> case al_truthy(xav_t2_row_eq_p(al_car(Gots), al_car(Exps))) of
                true -> xav_t2_layout_eq_p(al_cdr(Gots), al_cdr(Exps));
                false -> nil
            end
        end
    end.

%% 16-byte aligned Tier-2 stack reservation in bytes for `m` slots.
% -spec xav_t2_bytes(integer()) -> integer().
xav_t2_bytes(M) ->
    case (M =< 0) of
        true -> 0;
        false -> al_wrap((al_wrap(al_div(al_wrap((al_wrap((M * 8)) + 15)), 16)) * 16))
    end.

%% Extract `(attr abi VAL)` payload from an AIR-L S-expr instruction/terminator's trailing clauses, or nil.
% local
xav_t2_clauses_abi(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Xs)) andalso
            (xav_list_len(al_car(Xs)) >= 3) andalso
            (xav_air_id(al_car(al_car(Xs))) =:= "attr") andalso
            (xav_air_id(al_nth(1, al_car(Xs))) =:= "abi")) of
            true -> al_nth(2, al_car(Xs));
            false -> xav_t2_clauses_abi(al_cdr(Xs))
        end
    end.

%% Collect all `(func ...)` forms from AIR-L module `lmod` in order.
xav_t2_lmod_funcs(Lmod) ->
    case (not ((is_list(Lmod) andalso Lmod =/= []) andalso (xav_air_id(al_car(Lmod)) =:= "air-module"))) of
        true -> nil;
        false -> xav_t2_lmod_funcs_loop(al_cdr(al_cdr(Lmod)), nil)
    end.

%% Tail loop collecting `(func ...)` items from `items`.
% local
xav_t2_lmod_funcs_loop(Items, Acc) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Items),
            xav_t2_lmod_funcs_loop(
                al_cdr(Items),
                case ((is_list(It) andalso It =/= []) andalso
                    (xav_air_id(al_car(It)) =:= "func") andalso
                    al_pairp(al_cdr(It))) of
                    true -> al_cons(It, Acc);
                    false -> Acc
                end
            )
    end.

%% Build map `air-fn-name -> (func ...)` from list of AIR-L functions `afns`.
% local
xav_t2_air_fn_map(Afns, Acc) ->
    case (not (is_list(Afns) andalso Afns =/= [])) of
        true -> Acc;
        false ->
            It = al_car(Afns),
            xav_t2_air_fn_map(al_cdr(Afns), al_put(Acc, xav_air_id(al_nth(1, It)), It))
    end.

%% Find matching `(func NAME ...)` form in AIR-L module `lmod` for MIR label `fn-name` (exact or `fn_` prefixed).
% -spec xav_t2_find_air_fn(any(), string()) -> any().
xav_t2_find_air_fn(Lmod, FnName) ->
    Afns = xav_t2_lmod_funcs(Lmod),
    xav_t2_find_fn_loop(Afns, FnName).

%% Tail loop scanning `afns` for a `(func NAME ...)` matching `fn-name`.
% local
% -spec xav_t2_find_fn_loop(any(), string()) -> any().
xav_t2_find_fn_loop(Afns, FnName) ->
    case (not (is_list(Afns) andalso Afns =/= [])) of
        true -> nil;
        false ->
            It = al_car(Afns),
            Nm = xav_air_id(al_nth(1, It)),
            case ((Nm =:= FnName) orelse (("fn_" ++ Nm) =:= FnName)) of
                true -> It;
                false -> xav_t2_find_fn_loop(al_cdr(Afns), FnName)
            end
    end.

%% Bind one MIR entry `fe` to its AIR-L function from `lmod` (using `(air-fn NAME)`, exact name, or positional `pos-afn`).
%% Returns `(values ok msg afn)`.
% local
% -spec xav_t2_bind_one_air_fn(list(), string(), any(), any(), boolean()) -> any().
xav_t2_bind_one_air_fn(Fe, FnName, AfnMap, PosAfn, HasLmod) ->
    case (not al_truthy(HasLmod)) of
        true -> {values, true, "OK", nil};
        false ->
            Ev = case (xav_list_len(Fe) =:= 7) of
                true -> al_nth(6, Fe);
                false -> nil
            end,
            Tag = case (Ev =:= nil orelse Ev =:= []) of
                true -> nil;
                false -> xav_t2_find_air_fn_tag(Ev)
            end,
            ByTag = case (is_list(Tag) andalso maps:is_key(Tag, AfnMap)) of
                true -> maps:get(Tag, AfnMap, nil);
                false -> nil
            end,
            ByNm = case maps:is_key(FnName, AfnMap) of
                true -> maps:get(FnName, AfnMap, nil);
                false -> case ((al_len(FnName) > 3) andalso
                    al_truthy(string_eq_at(FnName, 0, "fn_")) andalso
                    maps:is_key(al_sub(FnName, 3, al_len(FnName)), AfnMap)) of
                    true -> maps:get(al_sub(FnName, 3, al_len(FnName)), AfnMap, nil);
                    false -> nil
                end
            end,
            case (is_list(Tag) andalso (ByTag =:= nil orelse ByTag =:= [])) of
                true -> {values, nil, (FnName ++ ": (air-fn " ++ Tag ++ ") names unknown AIR-L function"), nil};
                false -> case ((not (ByTag =:= nil orelse ByTag =:= [])) andalso
                    (not (PosAfn =:= nil orelse PosAfn =:= [])) andalso
                    (not (xav_air_id(al_nth(1, ByTag)) =:= xav_air_id(al_nth(1, PosAfn))))) of
                    true -> {values, nil, (FnName ++ ": (air-fn " ++ Tag ++ ") disagrees with positional AIR-L binding " ++ xav_air_id(al_nth(1, PosAfn))), nil};
                    false -> case (not (ByTag =:= nil orelse ByTag =:= [])) of
                        true -> {values, true, "OK", ByTag};
                        false -> case (not (ByNm =:= nil orelse ByNm =:= [])) of
                            true -> {values, true, "OK", ByNm};
                            false -> case (not (PosAfn =:= nil orelse PosAfn =:= [])) of
                                true -> {values, true, "OK", PosAfn};
                                false -> {values, nil, (FnName ++ ": no AIR-L function binding for MIR entry"), nil}
                            end
                        end
                    end
                end
            end
    end.

%% Extract `(params-reps rets-reps fn-attrs blocks)` from a parsed AIR-L `(func NAME PARAMS -> RETS [ATTRS] BLOCKS...)`.
xav_t2_air_fn_parts(Afn) ->
    case (not ((is_list(Afn) andalso Afn =/= []) andalso (xav_list_len(Afn) >= 5))) of
        true -> nil;
        false ->
            Params = al_nth(2, Afn),
            Preps = xav_t2_param_reps(Params, nil),
            Rreps = al_nth(4, Afn),
            Rest = al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(Afn))))),
            HasA = ((is_list(Rest) andalso Rest =/= []) andalso
                al_pairp(al_car(Rest)) andalso
                (xav_air_id(al_car(al_car(Rest))) =:= "attrs")),
            Attrs = case al_truthy(HasA) of
                true -> al_cdr(al_car(Rest));
                false -> nil
            end,
            Blks = case al_truthy(HasA) of
                true -> al_cdr(Rest);
                false -> Rest
            end,
            [Preps, Rreps, Attrs, Blks]
    end.

%% Extract parameter rep types from AIR-L parameter list `((name type) ...)`.
% local
xav_t2_param_reps(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xav_t2_param_reps(
                al_cdr(Ps),
                al_cons(case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                    true -> al_nth(1, P);
                    false -> "val"
                end, Acc)
            )
    end.

%% Derive convention list (`(raw-f64-v2 raw-mv)` / `(raw-f64-v2)` / `(raw-mv)` / `'legacy`) from AIR-L function attrs.
% local
xav_t2_air_conv(Attrs) ->
    C0 = case al_truthy(xav_t2_conv_has_p(Attrs, "raw-mv")) of
        true -> ["raw-mv"];
        false -> nil
    end,
    C1 = case al_truthy(xav_t2_conv_has_p(Attrs, "raw-f64-v2")) of
        true -> al_cons("raw-f64-v2", C0);
        false -> C0
    end,
    case (C1 =:= nil orelse C1 =:= []) of
        true -> "legacy";
        false -> C1
    end.

%% True when two convention descriptors represent the exact same subset of `{raw-f64-v2, raw-mv}`.
% local
% -spec xav_t2_conv_eq_p(any(), any()) -> boolean().
xav_t2_conv_eq_p(A, B) ->
    ((xav_t2_conv_has_p(A, "raw-f64-v2") =:= xav_t2_conv_has_p(B, "raw-f64-v2")) andalso
        (xav_t2_conv_has_p(A, "raw-mv") =:= xav_t2_conv_has_p(B, "raw-mv"))).

%% Extract destination binding rep types from an AIR-L `=` LHS: either `(v ty)` or `((v1 t1) (v2 t2) ...)`.
% local
xav_t2_lhs_reps(Lhs) ->
    case (not (is_list(Lhs) andalso Lhs =/= [])) of
        true -> nil;
        false -> case al_pairp(al_car(Lhs)) of
            true -> xav_t2_param_reps(Lhs, nil);
            false -> case al_pairp(al_cdr(Lhs)) of
                true -> [al_nth(1, Lhs)];
                false -> nil
            end
        end
    end.

%% Extract callee symbol name from an AIR-L call RHS `(call (sym NAME) ...)`, or nil.
% local
xav_t2_call_callee(Rhs) ->
    case ((is_list(Rhs) andalso Rhs =/= []) andalso
        al_pairp(al_cdr(Rhs)) andalso
        al_pairp(al_nth(1, Rhs)) andalso
        (xav_air_id(al_car(al_nth(1, Rhs))) =:= "sym") andalso
        al_pairp(al_cdr(al_nth(1, Rhs)))) of
        true -> xav_air_id(al_nth(1, al_nth(1, Rhs)));
        false -> nil
    end.

%% Verify AIR-L call-vs-callee `(abi ...)` agreement across every function in `lmod` (Sections 6.1 & 6.2).
% -spec xav_t2_check_air_abi_mod(any()) -> {boolean(), string()}.
xav_t2_check_air_abi_mod(Lmod) ->
    Afns = xav_t2_lmod_funcs(Lmod),
    case (Afns =:= nil orelse Afns =:= []) of
        true -> {values, true, "OK"};
        false ->
            Fmap = xav_t2_air_fn_map(Afns, #{}),
            xav_t2_check_air_abi_fns(Afns, Fmap)
    end.

%% Check all AIR-L functions in `afns` against callee map `fmap`.
% local
% -spec xav_t2_check_air_abi_fns(any(), any()) -> {boolean(), string()}.
xav_t2_check_air_abi_fns(Afns, Fmap) ->
    case (not (is_list(Afns) andalso Afns =/= [])) of
        true -> {values, true, "OK"};
        false ->
            Afn = al_car(Afns),
            Fnm = xav_air_id(al_nth(1, Afn)),
            Parts = xav_t2_air_fn_parts(Afn),
            case (Parts =:= nil orelse Parts =:= []) of
                true -> xav_t2_check_air_abi_fns(al_cdr(Afns), Fmap);
                false ->
                    {values, Ok, Msg} = xav_t2_check_air_abi_blks(Fnm, al_nth(3, Parts), Fmap),
                    case (not al_truthy(Ok)) of
                        true -> {values, nil, Msg};
                        false -> xav_t2_check_air_abi_fns(al_cdr(Afns), Fmap)
                    end
            end
    end.

%% Check all blocks of `fnm` for AIR-L call-vs-callee `(abi ...)` agreement.
% local
% -spec xav_t2_check_air_abi_blks(string(), any(), any()) -> {boolean(), string()}.
xav_t2_check_air_abi_blks(Fnm, Blks, Fmap) ->
    case (not (is_list(Blks) andalso Blks =/= [])) of
        true -> {values, true, "OK"};
        false ->
            Blk = al_car(Blks),
            case (not ((is_list(Blk) andalso Blk =/= []) andalso (xav_air_id(al_car(Blk)) =:= "block"))) of
                true -> xav_t2_check_air_abi_blks(Fnm, al_cdr(Blks), Fmap);
                false ->
                    B0 = al_cdr(al_cdr(al_cdr(Blk))),
                    Body = case ((is_list(B0) andalso B0 =/= []) andalso
                        al_pairp(al_car(B0)) andalso
                        (xav_air_id(al_car(al_car(B0))) =:= "attrs")) of
                        true -> al_cdr(B0);
                        false -> B0
                    end,
                    {values, Ok, Msg} = xav_t2_check_air_abi_body(Fnm, Body, Fmap),
                    case (not al_truthy(Ok)) of
                        true -> {values, nil, Msg};
                        false -> xav_t2_check_air_abi_blks(Fnm, al_cdr(Blks), Fmap)
                    end
            end
    end.

%% Check every call/tailcall form in one AIR-L block body against `fmap` (fast symbol identity check before string alloc).
% local
% -spec xav_t2_check_air_abi_body(string(), any(), any()) -> {boolean(), string()}.
xav_t2_check_air_abi_body(Fnm, Forms, Fmap) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> {values, true, "OK"};
        false ->
            F = al_car(Forms),
            Fh = case (is_list(F) andalso F =/= []) of
                true -> al_car(F);
                false -> nil
            end,
            IsEq = ((is_list(F) andalso F =/= []) andalso
                ((Fh =:= '=') orelse (is_list(Fh) andalso (Fh =:= "="))) andalso
                al_pairp(al_cdr(F)) andalso
                al_pairp(al_cdr(al_cdr(F)))),
            Rhs = case al_truthy(IsEq) of
                true -> al_nth(2, F);
                false -> F
            end,
            Rh = case (is_list(Rhs) andalso Rhs =/= []) of
                true -> al_car(Rhs);
                false -> nil
            end,
            IsDir = case (Rh =:= call) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (Rh =:= 'call.u') of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (Rh =:= tailcall) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (Rh =:= 'tailcall.u') of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case case is_list(Rh) of
                                                true ->
                                                    begin
                                                        Op = string:lowercase(Rh),
                                                        ((Op =:= "call") orelse
                                                            (Op =:= "call.u") orelse
                                                            (Op =:= "tailcall") orelse
                                                            (Op =:= "tailcall.u"))
                                                    end;
                                                false -> nil
                                            end of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    case is_atom(Rh) of
                                                        true ->
                                                            case (not (Rh =:= nil orelse Rh =:= [])) of
                                                                true ->
                                                                    begin
                                                                        S = al_str(Rh),
                                                                        case (al_len(S) > 0) of
                                                                            true ->
                                                                                case (al_at(S, 0) =< 90) of
                                                                                    true ->
                                                                                        begin
                                                                                            Op_1 = string:lowercase(S),
                                                                                            ((Op_1 =:= "call") orelse
                                                                                                (Op_1 =:= "call.u") orelse
                                                                                                (Op_1 =:= "tailcall") orelse
                                                                                                (Op_1 =:= "tailcall.u"))
                                                                                        end;
                                                                                    false -> nil
                                                                                end;
                                                                            false -> nil
                                                                        end
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end
                                            end
                                    end
                            end
                    end
            end,
            Cname = case al_truthy(IsDir) of
                true -> xav_t2_call_callee(Rhs);
                false -> nil
            end,
            case ((Cname =:= nil orelse Cname =:= []) orelse (not maps:is_key(Cname, Fmap))) of
                true -> xav_t2_check_air_abi_body(Fnm, al_cdr(Forms), Fmap);
                false ->
                    Lhs = case al_truthy(IsEq) of
                        true -> al_nth(1, F);
                        false -> nil
                    end,
                    Cls = case al_truthy(IsEq) of
                        true -> al_cdr(al_cdr(al_cdr(F)));
                        false -> case (is_list(F) andalso F =/= []) of
                            true -> al_cdr(F);
                            false -> nil
                        end
                    end,
                    Callee = maps:get(Cname, Fmap, nil),
                    Cp = xav_t2_air_fn_parts(Callee),
                    Fconv = xav_t2_air_conv(al_nth(2, Cp)),
                    NeedP = (not (Fconv =:= "legacy")),
                    Abi = xav_t2_clauses_abi(Cls),
                    case (al_truthy(NeedP) andalso (Abi =:= nil orelse Abi =:= [])) of
                        true -> {values, nil, (Fnm ++ ": call to " ++ Cname ++ " missing required (abi ...) clause")};
                        false -> case ((not al_truthy(NeedP)) andalso (not (Abi =:= nil orelse Abi =:= []))) of
                            true -> {values, nil, (Fnm ++ ": unexpected (abi ...) clause on call to legacy callee " ++ Cname)};
                            false -> case (Abi =:= nil orelse Abi =:= []) of
                                true -> xav_t2_check_air_abi_body(Fnm, al_cdr(Forms), Fmap);
                                false -> case (not ((is_list(Abi) andalso Abi =/= []) andalso
                                    (xav_list_len(Abi) =:= 3) andalso
                                    al_pairp(al_nth(1, Abi)) andalso
                                    (xav_air_id(al_car(al_nth(1, Abi))) =:= "params") andalso
                                    al_pairp(al_nth(2, Abi)) andalso
                                    (xav_air_id(al_car(al_nth(2, Abi))) =:= "rets"))) of
                                    true -> {values, nil, (Fnm ++ ": malformed (abi ...) clause on call to " ++ Cname)};
                                    false -> case (not al_truthy(xav_t2_conv_eq_p(al_nth(0, Abi), Fconv))) of
                                        true -> {values, nil, (Fnm ++ ": (abi ...) CONVS disagrees with callee " ++ Cname ++ " header")};
                                        false -> case (not al_truthy(xav_t2_reps_eq_p(al_cdr(al_nth(1, Abi)), al_nth(0, Cp)))) of
                                            true -> {values, nil, (Fnm ++ ": (abi ...) param reps disagree with callee " ++ Cname ++ " header")};
                                            false -> case (not al_truthy(xav_t2_reps_eq_p(al_cdr(al_nth(2, Abi)), al_nth(1, Cp)))) of
                                                true -> {values, nil, (Fnm ++ ": (abi ...) ret reps disagree with callee " ++ Cname ++ " header")};
                                                false -> case (al_truthy(IsEq) andalso
                                                    al_truthy(xav_t2_conv_has_p(Fconv, "raw-mv")) andalso
                                                    (not al_truthy(xav_t2_reps_eq_p(xav_t2_lhs_reps(Lhs), al_nth(1, Cp))))) of
                                                    true -> {values, nil, (Fnm ++ ": raw-mv call destination reps disagree with callee " ++ Cname ++ " return reps")};
                                                    false -> xav_t2_check_air_abi_body(Fnm, al_cdr(Forms), Fmap)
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

%% Extract AIR-L operand identifier string (`var` symbol name or `"_imm"` for immediate forms).
% local
% -spec xav_t2_sexp_op_vid(any()) -> string().
xav_t2_sexp_op_vid(Op) ->
    case (is_list(Op) andalso Op =/= []) of
        true -> "_imm";
        false -> xav_air_id(Op)
    end.

%% Map Tier-2 slot index `J -> AIR-VID` for a call's argument list `cargs` under recomputed layout `rows`.
% local
xav_t2_call_slot_vids(Cargs, Rows, Acc) ->
    case ((not (is_list(Cargs) andalso Cargs =/= [])) orelse (not (is_list(Rows) andalso Rows =/= []))) of
        true -> Acc;
        false -> case (al_nth(2, al_car(Rows)) =:= "tier2") of
            true -> xav_t2_call_slot_vids(
                al_cdr(Cargs),
                al_cdr(Rows),
                al_put(Acc, al_nth(3, al_car(Rows)), xav_t2_sexp_op_vid(al_car(Cargs)))
            );
            false -> xav_t2_call_slot_vids(al_cdr(Cargs), al_cdr(Rows), Acc)
        end
    end.

%% Scan AIR-L blocks for Tier-2 calls and forbidden Tier-2 tailcalls: `(call-specs max-m bad-tc-p)`, where each
%% call-spec is `(callee-name m-call slot-vid-map)`.
% -spec xav_t2_scan_air_calls(string(), any(), any(), integer(), boolean()) -> any().
xav_t2_scan_air_calls(Arch, Blks, Acc, Maxm, BadTc) ->
    case (not (is_list(Blks) andalso Blks =/= [])) of
        true -> [lists:reverse(Acc), Maxm, BadTc];
        false ->
            Blk = al_car(Blks),
            case (not ((is_list(Blk) andalso Blk =/= []) andalso (xav_air_id(al_car(Blk)) =:= "block"))) of
                true -> xav_t2_scan_air_calls(Arch, al_cdr(Blks), Acc, Maxm, BadTc);
                false ->
                    B0 = al_cdr(al_cdr(al_cdr(Blk))),
                    Body = case ((is_list(B0) andalso B0 =/= []) andalso
                        al_pairp(al_car(B0)) andalso
                        (xav_air_id(al_car(al_car(B0))) =:= "attrs")) of
                        true -> al_cdr(B0);
                        false -> B0
                    end,
                    R = xav_t2_scan_air_body(Arch, Body, Acc, Maxm, BadTc),
                    xav_t2_scan_air_calls(Arch, al_cdr(Blks), al_nth(0, R), al_nth(1, R), al_nth(2, R))
            end
    end.

%% Scan one AIR-L block's instructions and terminator for `(attr abi ...)` Tier-2 calls/tailcalls.
% local
% -spec xav_t2_scan_air_body(string(), any(), any(), integer(), boolean()) -> any().
xav_t2_scan_air_body(Arch, Forms, Acc, Maxm, BadTc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> [Acc, Maxm, BadTc];
        false ->
            F = al_car(Forms),
            IsEq = ((is_list(F) andalso F =/= []) andalso
                (xav_air_id(al_car(F)) =:= "=") andalso
                (xav_list_len(F) >= 3)),
            Rhs = case al_truthy(IsEq) of
                true -> al_nth(2, F);
                false -> F
            end,
            Cls = case al_truthy(IsEq) of
                true -> al_cdr(al_cdr(al_cdr(F)));
                false -> case (is_list(F) andalso F =/= []) of
                    true -> al_cdr(F);
                    false -> nil
                end
            end,
            Op = case (is_list(Rhs) andalso Rhs =/= []) of
                true -> xav_air_id(al_car(Rhs));
                false -> ""
            end,
            Abi = xav_t2_clauses_abi(Cls),
            case (Abi =:= nil orelse Abi =:= []) of
                true -> xav_t2_scan_air_body(Arch, al_cdr(Forms), Acc, Maxm, BadTc);
                false ->
                    Convs = case (is_list(Abi) andalso Abi =/= []) of
                        true -> al_nth(0, Abi);
                        false -> nil
                    end,
                    Preps = case ((is_list(Abi) andalso Abi =/= []) andalso
                        al_pairp(al_cdr(Abi)) andalso
                        al_pairp(al_nth(1, Abi)) andalso
                        (xav_air_id(al_car(al_nth(1, Abi))) =:= "params")) of
                        true -> al_cdr(al_nth(1, Abi));
                        false -> nil
                    end,
                    Rc = xav_t2_recompute_layout(Arch, Convs, Preps),
                    Rows = al_car(Rc),
                    M = al_cdr(Rc),
                    case (((Op =:= "call") orelse (Op =:= "call.u")) andalso (M > 0)) of
                        true -> Cname = xav_t2_call_callee(Rhs),
                        Cargs = case ((is_list(Rhs) andalso Rhs =/= []) andalso al_pairp(al_cdr(Rhs))) of
                            true -> al_cdr(al_cdr(Rhs));
                            false -> nil
                        end,
                        Svmap = xav_t2_call_slot_vids(Cargs, Rows, #{}),
                        xav_t2_scan_air_body(
                            Arch,
                            al_cdr(Forms),
                            al_cons([
                                case (Cname =:= nil orelse Cname =:= []) of
                                    true -> "";
                                    false -> Cname
                                end,
                                M,
                                Svmap
                            ], Acc),
                            case (M > Maxm) of
                                true -> M;
                                false -> Maxm
                            end,
                            BadTc
                        );
                        false -> case (((Op =:= "tailcall") orelse (Op =:= "tailcall.u")) andalso (M > 0)) of
                            true -> xav_t2_scan_air_body(Arch, al_cdr(Forms), Acc, Maxm, true);
                            false -> xav_t2_scan_air_body(Arch, al_cdr(Forms), Acc, Maxm, BadTc)
                        end
                    end
            end
    end.

%% True when AIR-L instruction stream contains any use of parameter name `pnm`.
% local
% -spec xav_t2_sexp_has_id_p(any(), string()) -> boolean().
xav_t2_sexp_has_id_p(X, Pnm) ->
    case (is_list(X) andalso X =/= []) of
        true -> case xav_t2_sexp_has_id_p(al_car(X), Pnm) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                xav_t2_sexp_has_id_p(al_cdr(X), Pnm)
        end;
        false -> (xav_air_id(X) =:= Pnm)
    end.

%% Build map `slot-j -> param-name` for all Tier-2 incoming params, and count live ones in `blks`.
% local
% -spec xav_t2_in_param_info(any(), any(), any(), any(), any(), integer()) -> any().
xav_t2_in_param_info(Params, Rows, Blks, SlotM, Pset, Live) ->
    case ((not (is_list(Params) andalso Params =/= [])) orelse (not (is_list(Rows) andalso Rows =/= []))) of
        true -> [SlotM, Pset, Live];
        false -> Pnm = case al_pairp(al_car(Params)) of
            true -> xav_air_id(al_car(al_car(Params)));
            false -> ""
        end,
        Row = al_car(Rows),
        Pset1 = case (al_len(Pnm) > 0) of
            true -> al_put(Pset, Pnm, true);
            false -> Pset
        end,
        case (al_nth(2, Row) =:= "tier2") of
            true ->
                xav_t2_in_param_info(
                    al_cdr(Params),
                    al_cdr(Rows),
                    Blks,
                    al_put(SlotM, al_nth(3, Row), Pnm),
                    Pset1,
                    case al_truthy(xav_t2_blks_use_p(Blks, Pnm)) of
                        true -> al_wrap((Live + 1));
                        false -> Live
                    end
                );
            false -> xav_t2_in_param_info(al_cdr(Params), al_cdr(Rows), Blks, SlotM, Pset1, Live)
        end
    end.

%% True when any block body in `blks` references `pnm`.
% local
% -spec xav_t2_blks_use_p(any(), string()) -> boolean().
xav_t2_blks_use_p(Blks, Pnm) ->
    case (not (is_list(Blks) andalso Blks =/= [])) of
        true -> nil;
        false ->
            Blk = al_car(Blks),
            B0 = case ((is_list(Blk) andalso Blk =/= []) andalso (xav_list_len(Blk) >= 4)) of
                true -> al_cdr(al_cdr(al_cdr(Blk)));
                false -> nil
            end,
            Body = case ((is_list(B0) andalso B0 =/= []) andalso
                al_pairp(al_car(B0)) andalso
                (xav_air_id(al_car(al_car(B0))) =:= "attrs")) of
                true -> al_cdr(B0);
                false -> B0
            end,
            case al_truthy(xav_t2_sexp_has_id_p(Body, Pnm)) of
                true -> true;
                false -> xav_t2_blks_use_p(al_cdr(Blks), Pnm)
            end
    end.

%% Index of first call instruction (`bl`/`blr` on a64, op `9`/`59` on x64) in `imap`, or `n`.
% local
% -spec xav_t2_first_call_idx(string(), any(), integer(), integer()) -> integer().
xav_t2_first_call_idx(Arch, Imap, I, N) ->
    case (I >= N) of
        true -> N;
        false ->
            Ins = al_at(Imap, I),
            case al_truthy(case (Arch =:= "a64") of
                true -> ((is_list(Ins) andalso Ins =/= []) andalso ((al_car(Ins) =:= bl) orelse (al_car(Ins) =:= blr)));
                false -> ((is_list(Ins) andalso Ins =/= []) andalso ((al_car(Ins) =:= 9) orelse (al_car(Ins) =:= 59)))
            end) of
                true -> I;
                false -> xav_t2_first_call_idx(Arch, Imap, al_wrap((I + 1)), N)
            end
    end.

%% Destination register written by Tier-2 incoming load instruction `ins` for slot `j`, or -1 if `ins` is not a valid
%% load from `[fp + 16 + 8*j]`.
% local
% -spec xav_t2_in_load_dst(string(), any(), integer()) -> integer().
xav_t2_in_load_dst(Arch, Ins, J) ->
    Want = al_wrap((16 + al_wrap((8 * J)))),
    case (Arch =:= "a64") of
        true -> case ((is_list(Ins) andalso Ins =/= []) andalso
            ((al_car(Ins) =:= 'ldr-d') orelse (al_car(Ins) =:= 'ldr-x')) andalso
            (xav_list_len(Ins) >= 4) andalso
            (al_nth(2, Ins) =:= 29) andalso
            (al_nth(3, Ins) =:= Want) andalso
            al_truthy(fixnump(al_nth(1, Ins)))) of
            true -> al_nth(1, Ins);
            false -> case ((is_list(Ins) andalso Ins =/= []) andalso
                ((al_car(Ins) =:= 'ldp-d-off') orelse (al_car(Ins) =:= 'ldp-off')) andalso
                (xav_list_len(Ins) >= 5) andalso
                (al_nth(3, Ins) =:= 29) andalso
                al_truthy(fixnump(al_nth(4, Ins)))) of
                true -> case ((al_nth(4, Ins) =:= al_wrap((J + 2))) andalso al_truthy(fixnump(al_nth(1, Ins)))) of
                    true -> al_nth(1, Ins);
                    false -> case ((al_wrap((al_nth(4, Ins) + 1)) =:= al_wrap((J + 2))) andalso
                        al_truthy(fixnump(al_nth(2, Ins)))) of
                        true -> al_nth(2, Ins);
                        false -> -1
                    end
                end;
                false -> -1
            end
        end;
        false -> case ((is_list(Ins) andalso Ins =/= []) andalso
            ((al_car(Ins) =:= 2) orelse (al_car(Ins) =:= 95)) andalso
            (xav_list_len(Ins) >= 4) andalso
            (al_nth(2, Ins) =:= 5) andalso
            (al_nth(3, Ins) =:= Want) andalso
            al_truthy(fixnump(al_nth(1, Ins)))) of
            true -> al_nth(1, Ins);
            false -> -1
        end
    end.

%% Return true when `xs` has at least `n` cons cells (O(n) without walking the entire tail).
% local
% -spec xav_t2_at_least_p(any(), integer()) -> boolean().
xav_t2_at_least_p(Xs, N) ->
    case (N =< 0) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> xav_t2_at_least_p(al_cdr(Xs), al_wrap((N - 1)))
        end
    end.

%% Validate `(entry-copy START END (J AIR-VID MACH-IDX LOC) ...)` against `imap` and bound `slot-m`.
%% Returns `(values ok msg cdef-map)` where `cdef-map` maps `MACH-IDX -> (list (cons dst-reg air-vid) ...)`.
% local
% -spec xav_t2_check_entry(string(), string(), any(), integer(), integer(), any(), any()) -> any().
xav_t2_check_entry(Arch, FnName, Ec, MIn, LiveIn, SlotM, Imap) ->
    case (not ((is_list(Ec) andalso Ec =/= []) andalso
        (xav_list_len(Ec) >= 3) andalso
        (xav_air_id(al_car(Ec)) =:= "entry-copy") andalso
        al_truthy(fixnump(al_nth(1, Ec))) andalso
        al_truthy(fixnump(al_nth(2, Ec))))) of
        true -> {values, nil, (FnName ++ ": malformed tier2-v1 entry-copy clause"), #{}};
        false ->
            S0 = al_nth(1, Ec),
            E0 = al_nth(2, Ec),
            Rows = al_cdr(al_cdr(al_cdr(Ec))),
            case ((MIn =:= 0) andalso (not (Rows =:= nil orelse Rows =:= []))) of
                true -> {values, nil, (FnName ++ ": non-empty entry-copy for M-IN=0"), #{}};
                false -> case ((LiveIn > 0) andalso (xav_list_len(Rows) < LiveIn)) of
                    true -> {values, nil, (FnName ++ ": missing Tier-2 entry-copy row for live incoming parameter"), #{}};
                    false -> case ((MIn =:= 0) andalso (Rows =:= nil orelse Rows =:= [])) of
                        true -> {values, true, "OK", #{}};
                        false -> N = al_len(Imap),
                        FirstCall = case (Rows =:= nil orelse Rows =:= []) of
                            true -> N;
                            false -> xav_t2_first_call_idx(Arch, Imap, 0, N)
                        end,
                        case ((not (Rows =:= nil orelse Rows =:= [])) andalso
                            ((S0 < 0) orelse (E0 > N) orelse (S0 > E0) orelse (E0 > FirstCall))) of
                            true -> {values, nil, (FnName ++ ": Tier-2 entry-copy range lies after first call or out of bounds"), #{}};
                            false ->
                                {values, Ok, Msg, Seen, Cdefs} = xav_t2_check_entry_rows(Arch, FnName, Rows, S0, E0, MIn, SlotM, Imap, #{}, #{}),
                                case (not al_truthy(Ok)) of
                                    true -> {values, nil, Msg, Cdefs};
                                    false ->
                                        {values, Ok2, Msg2} = xav_t2_check_no_stray_in_loads(Arch, FnName, Imap, 0, N, S0, E0, MIn),
                                        {values, Ok2, Msg2, Cdefs}
                                end
                        end
                    end
                end
            end
    end.

%% Check every `(J AIR-VID MACH-IDX LOC)` row in `entry-copy`: in-range `J`, unique `J`, `AIR-VID` & `LOC` match.
% local
% -spec xav_t2_check_entry_rows(string(), string(), any(), integer(), integer(), integer(), any(), any(), any(), any()) -> any().
xav_t2_check_entry_rows(Arch, FnName, Rows, S0, E0, MIn, SlotM, Imap, Seen, Cdefs) ->
    case (not (is_list(Rows) andalso Rows =/= [])) of
        true -> {values, true, "OK", Seen, Cdefs};
        false ->
            R = al_car(Rows),
            case (not ((is_list(R) andalso R =/= []) andalso
                (xav_list_len(R) =:= 4) andalso
                al_truthy(fixnump(al_nth(0, R))) andalso
                al_truthy(fixnump(al_nth(2, R))) andalso
                al_truthy(fixnump(al_nth(3, R))))) of
                true -> {values, nil, (FnName ++ ": malformed entry-copy row (expected (J AIR-VID MACH-IDX LOC))"), Seen, Cdefs};
                false ->
                    J = al_nth(0, R),
                    Vid = xav_air_id(al_nth(1, R)),
                    Idx = al_nth(2, R),
                    Loc = al_nth(3, R),
                    Dst = case ((Idx >= 0) andalso (Idx < al_len(Imap))) of
                        true -> xav_t2_in_load_dst(Arch, al_at(Imap, Idx), J);
                        false -> -1
                    end,
                    ExpVid = case maps:is_key(J, SlotM) of
                        true -> maps:get(J, SlotM, nil);
                        false -> nil
                    end,
                    case ((J < 0) orelse (J >= MIn)) of
                        true -> {values, nil, (FnName ++ ": entry-copy slot out of range: " ++ al_str(J)), Seen, Cdefs};
                        false -> case maps:is_key(J, Seen) of
                            true -> {values, nil, (FnName ++ ": duplicate entry-copy row for slot " ++ al_str(J)), Seen, Cdefs};
                            false -> case (is_list(ExpVid) andalso (not (Vid =:= ExpVid))) of
                                true -> {values, nil, (FnName ++ ": entry-copy AIR-VID '" ++ Vid ++ "' disagrees with layout param '" ++ ExpVid ++ "'"), Seen, Cdefs};
                                false -> case ((Idx < S0) orelse (Idx >= E0)) of
                                    true -> {values, nil, (FnName ++ ": entry-copy load outside [START, END)"), Seen, Cdefs};
                                    false -> case (Dst < 0) of
                                        true -> {values, nil, (FnName ++ ": entry-copy instruction does not load [fp + 16 + 8*J] for slot " ++ al_str(J)), Seen, Cdefs};
                                        false -> case (not (Dst =:= Loc)) of
                                            true -> {values, nil, (FnName ++ ": entry-copy LOC (" ++ al_str(Loc) ++ ") disagrees with load destination (" ++ al_str(Dst) ++ ")"), Seen, Cdefs};
                                            false -> _Th1 = case maps:is_key(Idx, Cdefs) of
                                                true -> maps:get(Idx, Cdefs, nil);
                                                false -> nil
                                            end,
                                            _Th2 = al_cons(al_cons(Dst, Vid), _Th1),
                                            _Th3 = al_put(Cdefs, Idx, _Th2),
                                            xav_t2_check_entry_rows(
                                                Arch,
                                                FnName,
                                                al_cdr(Rows),
                                                S0,
                                                E0,
                                                MIn,
                                                SlotM,
                                                Imap,
                                                al_put(Seen, J, true),
                                                _Th3
                                            )
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Reject any load from `[fp + 16, fp + 16 + 8*m-in)` outside `[s0, e0)`.
% local
% -spec xav_t2_check_no_stray_in_loads(string(), string(), any(), integer(), integer(), integer(), integer(), integer()) -> any().
xav_t2_check_no_stray_in_loads(Arch, FnName, Imap, I, N, S0, E0, MIn) ->
    case ((MIn =< 0) orelse (I >= N)) of
        true -> {values, true, "OK"};
        false -> case ((I >= S0) andalso (I < E0)) of
            true -> xav_t2_check_no_stray_in_loads(Arch, FnName, Imap, al_wrap((I + 1)), N, S0, E0, MIn);
            false -> Ins = al_at(Imap, I),
            Hi = al_wrap((16 + al_wrap((8 * MIn)))),
            Hit = case (not (is_list(Ins) andalso Ins =/= [])) of
                true -> nil;
                false -> case (Arch =:= "a64") of
                    true -> Op = al_car(Ins),
                    W = xav_a64_load_width(Op),
                    Di = xav_a64_dyn_index(Ins),
                    case ((W > 0) andalso (Di < 0)) of
                        true ->
                            B = case ((Op =:= 'ldp-off') orelse
                                (Op =:= 'ldp-post') orelse
                                (Op =:= 'ldp-d-off') orelse
                                (Op =:= 'ldp-q-off')) of
                                true -> xav_i3(Ins);
                                false -> xav_i2(Ins)
                            end,
                            Lo = xav_a64_load_off(Ins),
                            ((B =:= 29) andalso (Lo < Hi) andalso (al_wrap((Lo + W)) > 16));
                        false -> nil
                    end;
                    false -> {values, Mk, Base, Disp, W_1} = xav_amir_mem_info(Ins),
                    (((Mk =:= 1) orelse (Mk =:= 2)) andalso
                        (Base =:= 5) andalso
                        (Disp < Hi) andalso
                        (al_wrap((Disp + W_1)) > 16))
                end
            end,
            case al_truthy(Hit) of
                true -> {values, nil, (FnName ++ "@" ++ al_str(I) ++ ": Tier-2 incoming slot read outside entry-copy window")};
                false -> xav_t2_check_no_stray_in_loads(Arch, FnName, Imap, al_wrap((I + 1)), N, S0, E0, MIn)
            end
        end
    end.

%% Source register + class (`"fp"` or `"gpr"`) stored to outgoing Tier-2 slot `j` by `ins`, or nil if `ins` does not
%% store `[sp + 8*j]`.
% local
% -spec xav_t2_out_store_src(string(), any(), integer()) -> any().
xav_t2_out_store_src(Arch, Ins, J) ->
    Want = al_wrap((8 * J)),
    case (Arch =:= "a64") of
        true -> case ((is_list(Ins) andalso Ins =/= []) andalso
            (al_car(Ins) =:= 'str-d') andalso
            (xav_list_len(Ins) >= 4) andalso
            (al_nth(2, Ins) =:= 31) andalso
            (al_nth(3, Ins) =:= Want) andalso
            al_truthy(fixnump(al_nth(1, Ins)))) of
            true -> al_cons("fp", al_nth(1, Ins));
            false -> case ((is_list(Ins) andalso Ins =/= []) andalso
                (al_car(Ins) =:= 'str-x') andalso
                (xav_list_len(Ins) >= 4) andalso
                (al_nth(2, Ins) =:= 31) andalso
                (al_nth(3, Ins) =:= Want) andalso
                al_truthy(fixnump(al_nth(1, Ins)))) of
                true -> al_cons("gpr", al_nth(1, Ins));
                false -> case ((is_list(Ins) andalso Ins =/= []) andalso
                    ((al_car(Ins) =:= 'stp-d-off') orelse (al_car(Ins) =:= 'stp-off')) andalso
                    (xav_list_len(Ins) >= 5) andalso
                    (al_nth(3, Ins) =:= 31) andalso
                    al_truthy(fixnump(al_nth(4, Ins)))) of
                    true -> Cls = case (al_car(Ins) =:= 'stp-d-off') of
                        true -> "fp";
                        false -> "gpr"
                    end,
                    case ((al_nth(4, Ins) =:= J) andalso al_truthy(fixnump(al_nth(1, Ins)))) of
                        true -> al_cons(Cls, al_nth(1, Ins));
                        false -> case ((al_wrap((al_nth(4, Ins) + 1)) =:= J) andalso al_truthy(fixnump(al_nth(2, Ins)))) of
                            true -> al_cons(Cls, al_nth(2, Ins));
                            false -> nil
                        end
                    end;
                    false -> nil
                end
            end
        end;
        false -> case ((is_list(Ins) andalso Ins =/= []) andalso
            (al_car(Ins) =:= 96) andalso
            (xav_list_len(Ins) >= 4) andalso
            (al_nth(1, Ins) =:= 4) andalso
            (al_nth(2, Ins) =:= Want) andalso
            al_truthy(fixnump(al_nth(3, Ins)))) of
            true -> al_cons("fp", al_nth(3, Ins));
            false -> case ((is_list(Ins) andalso Ins =/= []) andalso
                (al_car(Ins) =:= 3) andalso
                (xav_list_len(Ins) >= 4) andalso
                (al_nth(1, Ins) =:= 4) andalso
                (al_nth(2, Ins) =:= Want) andalso
                al_truthy(fixnump(al_nth(3, Ins)))) of
                true -> al_cons("gpr", al_nth(3, Ins));
                false -> nil
            end
        end
    end.

%% True when machine instruction `ins` changes `sp` or transfers control between a Tier-2 store and its call.
% local
% -spec xav_t2_bar_inst_p(string(), any()) -> boolean().
xav_t2_bar_inst_p(Arch, Ins) ->
    case (not (is_list(Ins) andalso Ins =/= [])) of
        true -> nil;
        false -> case (Arch =:= "a64") of
            true -> Op = al_car(Ins),
            ((Op =:= lbl) orelse
                (Op =:= b) orelse
                (Op =:= bcond) orelse
                (Op =:= cbz) orelse
                (Op =:= cbnz) orelse
                (Op =:= tbz) orelse
                (Op =:= tbnz) orelse
                (Op =:= bl) orelse
                (Op =:= blr) orelse
                (Op =:= br) orelse
                (Op =:= ret) orelse
                (Op =:= brk) orelse
                (Op =:= 'stp-pre') orelse
                (Op =:= 'ldp-post') orelse
                (((Op =:= 'sub-i') orelse
                        (Op =:= 'add-i') orelse
                        (Op =:= 'sub-i12') orelse
                        (Op =:= 'add-i12') orelse
                        (Op =:= 'sub-r') orelse
                        (Op =:= 'add-r') orelse
                        (Op =:= 'sub-ext') orelse
                        (Op =:= 'add-ext') orelse
                        (Op =:= 'mov-rr')) andalso
                    al_pairp(al_cdr(Ins)) andalso
                    (al_nth(1, Ins) =:= 31)));
            false -> Op_1 = al_car(Ins),
            case (Op_1 =:= 0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (Op_1 =:= 5) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (Op_1 =:= 6) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (Op_1 =:= 7) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case (Op_1 =:= 8) of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    case (Op_1 =:= 9) of
                                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                        _ ->
                                                            case (Op_1 =:= 18) of
                                                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                _ ->
                                                                    case (Op_1 =:= 19) of
                                                                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                        _ ->
                                                                            case (Op_1 =:= 20) of
                                                                                AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                                _ ->
                                                                                    case (Op_1 =:= 21) of
                                                                                        AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                        _ ->
                                                                                            case (Op_1 =:= 59) of
                                                                                                AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                                _ ->
                                                                                                    case (Op_1 =:= 60) of
                                                                                                        AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                        _ ->
                                                                                                            begin
                                                                                                                {values, _Rm, Wm, _Xr, _Xw} = xav_amir_rw_masks(Ins),
                                                                                                                (not ((Wm band 16) =:= 0))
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

%% Check that no control-flow or `sp`-modifying instruction appears in `[lo, hi)` of `imap`.
% local
% -spec xav_t2_no_bar_p(string(), any(), integer(), integer()) -> boolean().
xav_t2_no_bar_p(Arch, Imap, Lo, Hi) ->
    case (Lo >= Hi) of
        true -> true;
        false -> case al_truthy(xav_t2_bar_inst_p(Arch, al_at(Imap, Lo))) of
            true -> nil;
            false -> xav_t2_no_bar_p(Arch, Imap, al_wrap((Lo + 1)), Hi)
        end
    end.

%% Map x86-64 SysV ABI argument index `0..5` to physical register number (`rdi=7, rsi=6, rdx=2, rcx=1, r8=8, r9=9`).
% local
% -spec xav_t2_x64_gpr_arg(integer()) -> integer().
xav_t2_x64_gpr_arg(I) ->
    case (I =:= 0) of
        true -> 7;
        false -> case (I =:= 1) of
            true -> 6;
            false -> case (I =:= 2) of
                true -> 2;
                false -> case (I =:= 3) of
                    true -> 1;
                    false -> case (I =:= 4) of
                        true -> 8;
                        false -> 9
                    end
                end
            end
        end
    end.

%% Parse FP register number from `"xmmN"` or `"dN"`.
% local
% -spec xav_t2_fp_reg_num(string()) -> integer().
xav_t2_fp_reg_num(Nm) ->
    N = al_len(Nm),
    case ((N > 3) andalso al_truthy(string_eq_at(Nm, 0, "xmm"))) of
        true -> al_int(al_sub(Nm, 3, N));
        false -> case ((N > 1) andalso al_truthy(string_eq_at(Nm, 0, "d"))) of
            true -> al_int(al_sub(Nm, 1, N));
            false -> -1
        end
    end.

%% Seed initial value-token map (`"g:R"` / `"f:R"` / `"m:DISP" -> token`) from entry register parameters and closure-self.
% local
% -spec xav_t2_seed_entry_tokens(string(), any(), any(), any()) -> any().
xav_t2_seed_entry_tokens(Arch, Params, Rows, Acc) ->
    case ((not (is_list(Params) andalso Params =/= [])) orelse (not (is_list(Rows) andalso Rows =/= []))) of
        true -> Ck = case (Arch =:= "a64") of
            true -> "g:9";
            false -> "g:10"
        end,
        case maps:is_key(Ck, Acc) of
            true -> Acc;
            false -> al_put(Acc, Ck, "clo:self")
        end;
        false -> Pnm = case al_pairp(al_car(Params)) of
            true -> xav_air_id(al_car(al_car(Params)));
            false -> ""
        end,
        Row = al_car(Rows),
        Cls = al_nth(2, Row),
        Loc = al_nth(3, Row),
        Tok = ("param:" ++ Pnm),
        case ((Cls =:= "gpr") andalso al_truthy(fixnump(Loc))) of
            true -> R = case (Arch =:= "a64") of
                true -> Loc;
                false -> xav_t2_x64_gpr_arg(Loc)
            end,
            xav_t2_seed_entry_tokens(Arch, al_cdr(Params), al_cdr(Rows), al_put(Acc, ("g:" ++ al_str(R)), Tok));
            false -> case ((Cls =:= "fp") andalso is_list(Loc)) of
                true -> R_1 = xav_t2_fp_reg_num(Loc),
                xav_t2_seed_entry_tokens(
                    Arch,
                    al_cdr(Params),
                    al_cdr(Rows),
                    case (R_1 >= 0) of
                        true -> al_put(Acc, ("f:" ++ al_str(R_1)), Tok);
                        false -> Acc
                    end
                );
                false -> case ((Cls =:= "extra") andalso
                    (is_list(Loc) andalso Loc =/= []) andalso
                    al_truthy(fixnump(al_car(Loc)))) of
                    true -> Off = al_wrap((512 + al_wrap((8 * al_car(Loc))))),
                    xav_t2_seed_entry_tokens(
                        Arch,
                        al_cdr(Params),
                        al_cdr(Rows),
                        al_put(Acc, ("tc:" ++ al_str(Off)), Tok)
                    );
                    false -> xav_t2_seed_entry_tokens(Arch, al_cdr(Params), al_cdr(Rows), Acc)
                end
            end
        end
    end.

%% Apply `cdefs` bindings at `idx` (list of `(dst-reg . vid)`) onto token map `tmap` for `ins`.
% local
% -spec xav_t2_apply_cdefs(string(), any(), any(), any()) -> any().
xav_t2_apply_cdefs(Arch, Ins, Binds, Tmap) ->
    case (not (is_list(Binds) andalso Binds =/= [])) of
        true -> Tmap;
        false ->
            B = al_car(Binds),
            R = al_car(B),
            Vid = al_cdr(B),
            FpP = case (Arch =:= "a64") of
                true ->
                    ((is_list(Ins) andalso Ins =/= []) andalso
                        ((al_car(Ins) =:= 'ldr-d') orelse (al_car(Ins) =:= 'ldp-d-off')));
                false -> ((is_list(Ins) andalso Ins =/= []) andalso (al_car(Ins) =:= 95))
            end,
            K = (case al_truthy(FpP) of
    true -> "f:";
    false -> "g:"
end ++ al_str(R)),
            xav_t2_apply_cdefs(Arch, Ins, al_cdr(Binds), al_put(Tmap, K, ("param:" ++ Vid)))
    end.

%% True when token key `k` names an ABI callee-saved register on `arch` (x64: rbx/rbp/r12..r15; a64: x19..x29/d8..d15).
% local
% -spec xav_t2_callee_saved_key_p(string(), string()) -> boolean().
xav_t2_callee_saved_key_p(Arch, K) ->
    case (Arch =:= "a64") of
        true -> case ((al_len(K) > 2) andalso al_truthy(string_eq_at(K, 0, "g:"))) of
            true -> R = al_int(al_sub(K, 2, al_len(K))),
            ((R >= 19) andalso (R =< 29));
            false -> case ((al_len(K) > 2) andalso al_truthy(string_eq_at(K, 0, "f:"))) of
                true -> R_1 = al_int(al_sub(K, 2, al_len(K))),
                ((R_1 >= 8) andalso (R_1 =< 15));
                false -> nil
            end
        end;
        false -> case ((al_len(K) > 2) andalso al_truthy(string_eq_at(K, 0, "g:"))) of
            true -> R_2 = al_int(al_sub(K, 2, al_len(K))),
            ((R_2 =:= 3) orelse (R_2 =:= 5) orelse ((R_2 >= 12) andalso (R_2 =< 15)));
            false -> nil
        end
    end.

%% Clear volatile register keys and all `"tc:*"` keys across a call, keeping frame spill slots (`"m:*"`),
%% call counters (`"cc:*"`/`"rcc:*"`), `"sp"`, `"f64clean"`, and ABI callee-saved registers.
% local
% -spec xav_t2_keep_call_tokens(string(), any(), any(), any()) -> any().
xav_t2_keep_call_tokens(Arch, Ks, Tmap, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xav_t2_keep_call_tokens(
                Arch,
                al_cdr(Ks),
                Tmap,
                case (is_list(K) andalso
                    (((al_len(K) >= 2) andalso al_truthy(string_eq_at(K, 0, "m:"))) orelse
                        al_truthy(xav_t2_cc_key_p(K)) orelse
                        al_truthy(xav_t2_us_key_p(K)) orelse
                        (K =:= "sp") orelse
                        (K =:= "f64clean") orelse
                        al_truthy(xav_t2_callee_saved_key_p(Arch, K)))) of
                    true -> al_put(Acc, K, maps:get(K, Tmap, nil));
                    false -> Acc
                end
            )
    end.

%% Remove every `<pfx><DISP>` key in `tmap` whose 8-byte interval `[DISP, DISP+8)` overlaps `[lo, hi)`.
% local
% -spec xav_t2_drop_pfx_overlap(any(), string(), integer(), integer(), integer(), any()) -> any().
xav_t2_drop_pfx_overlap(Ks, Pfx, Plen, Lo, Hi, Tmap) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> Tmap;
        false ->
            K = al_car(Ks),
            case (is_list(K) andalso (al_len(K) > Plen) andalso al_truthy(string_eq_at(K, 0, Pfx))) of
                true ->
                    D = al_int(al_sub(K, Plen, al_len(K))),
                    case ((D < Hi) andalso (Lo < al_wrap((D + 8)))) of
                        true -> xav_t2_drop_pfx_overlap(al_cdr(Ks), Pfx, Plen, Lo, Hi, maps:remove(K, Tmap));
                        false -> xav_t2_drop_pfx_overlap(al_cdr(Ks), Pfx, Plen, Lo, Hi, Tmap)
                    end;
                false -> xav_t2_drop_pfx_overlap(al_cdr(Ks), Pfx, Plen, Lo, Hi, Tmap)
            end
    end.

%% Remove every `"m:DISP"` key in `tmap` whose 8-byte interval `[DISP, DISP+8)` overlaps `[lo, hi)`.
% local
% -spec xav_t2_drop_mem_overlap(any(), integer(), integer(), any()) -> any().
xav_t2_drop_mem_overlap(Ks, Lo, Hi, Tmap) ->
    xav_t2_drop_pfx_overlap(Ks, "m:", 2, Lo, Hi, Tmap).

%% Remove every `"tc:OFF"` key in `tmap` whose 8-byte interval `[OFF, OFF+8)` overlaps `[lo, hi)`.
% local
% -spec xav_t2_drop_tc_overlap(any(), integer(), integer(), any()) -> any().
xav_t2_drop_tc_overlap(Ks, Lo, Hi, Tmap) ->
    xav_t2_drop_pfx_overlap(Ks, "tc:", 3, Lo, Hi, Tmap).

%% Remove all `"m:*"` keys from `tmap` when an aliased or unknown-base store may clobber frame spill slots.
% local
xav_t2_drop_all_mem(Ks, Tmap) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> Tmap;
        false ->
            K = al_car(Ks),
            case (is_list(K) andalso (al_len(K) > 2) andalso al_truthy(string_eq_at(K, 0, "m:"))) of
                true -> xav_t2_drop_all_mem(al_cdr(Ks), maps:remove(K, Tmap));
                false -> xav_t2_drop_all_mem(al_cdr(Ks), Tmap)
            end
    end.

%% Remove all `"tc:*"` keys from `tmap` when a TC-derived store may clobber TC extra-arg slots.
% local
xav_t2_drop_all_tc(Ks, Tmap) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> Tmap;
        false ->
            K = al_car(Ks),
            case (is_list(K) andalso (al_len(K) > 3) andalso al_truthy(string_eq_at(K, 0, "tc:"))) of
                true -> xav_t2_drop_all_tc(al_cdr(Ks), maps:remove(K, Tmap));
                false -> xav_t2_drop_all_tc(al_cdr(Ks), Tmap)
            end
    end.

%% Filter `tmap` across a catch-unwind edge: keep only frame spills (`"m:*"`), `"sp"`, `"f64clean"`, and call counters
%% (`"cc:*"`/`"rcc:*"`); drop all registers, `"tc:*"`, and `"hclean"` (callee may have mutated the heap before unwinding).
% local
xav_t2_catch_keep_tokens(Ks, Tmap, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xav_t2_catch_keep_tokens(
                al_cdr(Ks),
                Tmap,
                case (is_list(K) andalso
                    (((al_len(K) >= 2) andalso al_truthy(string_eq_at(K, 0, "m:"))) orelse
                        al_truthy(xav_t2_cc_key_p(K)) orelse
                        al_truthy(xav_t2_us_key_p(K)) orelse
                        (K =:= "sp") orelse
                        (K =:= "f64clean"))) of
                    true -> al_put(Acc, K, maps:get(K, Tmap, nil));
                    false -> Acc
                end
            )
    end.

%% Stringify a label operand safely (handles symbols, strings, and numeric local labels without crashing `cat`).
% local
% -spec xav_t2_lbl_str(any()) -> string().
xav_t2_lbl_str(X) ->
    Id = xav_air_id(X),
    case is_list(Id) of
        true -> Id;
        false -> al_str(X)
    end.

%% Parse `"fp:DISP"` token into integer `DISP`, or return `nil`.
% local
xav_t2_parse_fp_off(Tok) ->
    case (is_list(Tok) andalso (al_len(Tok) > 3) andalso al_truthy(string_eq_at(Tok, 0, "fp:"))) of
        true -> al_int(al_sub(Tok, 3, al_len(Tok)));
        false -> nil
    end.

%% True when `imap` at index `i` is an x86-64 epilogue `mov rsp, rbp; pop rbp; ret/jmp`.
% local
% -spec xav_t2_x64_epi_p(any(), integer(), integer()) -> boolean().
xav_t2_x64_epi_p(Imap, I, N) ->
    case (al_wrap((I + 2)) < N) of
        true ->
            case (al_at(Imap, I) =:= [1, 4, 5]) of
                true ->
                    case (al_at(Imap, al_wrap((I + 1))) =:= [19, 5]) of
                        true ->
                            begin
                                T2 = al_at(Imap, al_wrap((I + 2))),
                                ((is_list(T2) andalso T2 =/= []) andalso
                                    ((al_car(T2) =:= 21) orelse (al_car(T2) =:= 7) orelse (al_car(T2) =:= 60)))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Prove constant `sp = fp + pro-sp` at every label/branch/call across `imap[0..n)` (allowing balanced intra-block
%% AArch64 scratch-spill `sub-i/add-i 31 31 K` pairs), or return `nil` on any unbalanced or unknown `sp`/`fp` write.
% local
% -spec xav_t2_prove_frame_sp(string(), any(), integer(), integer(), any(), any(), boolean(), boolean()) -> any().
xav_t2_prove_frame_sp(Arch, Imap, I, N, ProSp, CurSp, InPro, SeenBp) ->
    case (I >= N) of
        true ->
            case (al_truthy(SeenBp) andalso al_truthy(fixnump(ProSp)) andalso (CurSp =:= ProSp)) of
                true -> ProSp;
                false -> nil
            end;
        false ->
            Ins = al_at(Imap, I),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case (Arch =:= "a64") of
                true -> case (Ins =:= ['mov-rr', 29, 31]) of
                    true -> case (al_truthy(InPro) andalso (not al_truthy(SeenBp))) of
                        true -> xav_t2_prove_frame_sp(Arch, Imap, al_wrap((I + 1)), N, 0, 0, true, true);
                        false -> nil
                    end;
                    false -> case ((Op =:= 'sub-i') andalso
                        (xav_list_len(Ins) >= 4) andalso
                        (al_nth(1, Ins) =:= 31) andalso
                        (al_nth(2, Ins) =:= 31) andalso
                        al_truthy(fixnump(al_nth(3, Ins)))) of
                        true -> case (not (al_truthy(SeenBp) andalso al_truthy(fixnump(ProSp)))) of
                            true -> nil;
                            false -> case al_truthy(InPro) of
                                true -> Ns = al_wrap((ProSp - al_nth(3, Ins))),
                                xav_t2_prove_frame_sp(Arch, Imap, al_wrap((I + 1)), N, Ns, Ns, true, true);
                                false -> xav_t2_prove_frame_sp(
                                    Arch,
                                    Imap,
                                    al_wrap((I + 1)),
                                    N,
                                    ProSp,
                                    al_wrap((CurSp - al_nth(3, Ins))),
                                    nil,
                                    true
                                )
                            end
                        end;
                        false -> case ((Op =:= 'add-i') andalso
                            (xav_list_len(Ins) >= 4) andalso
                            (al_nth(1, Ins) =:= 31) andalso
                            (al_nth(2, Ins) =:= 31) andalso
                            al_truthy(fixnump(al_nth(3, Ins)))) of
                            true -> case (al_truthy(SeenBp) andalso al_truthy(fixnump(ProSp)) andalso (not al_truthy(InPro))) of
                                true ->
                                    xav_t2_prove_frame_sp(
                                        Arch,
                                        Imap,
                                        al_wrap((I + 1)),
                                        N,
                                        ProSp,
                                        al_wrap((CurSp + al_nth(3, Ins))),
                                        nil,
                                        true
                                    );
                                false -> nil
                            end;
                            false -> case ((Ins =:= ['mov-rr', 31, 29]) andalso
                                (al_wrap((I + 1)) < N) andalso
                                (al_at(Imap, al_wrap((I + 1))) =:= ['ldp-post', 29, 30, 31, 2])) of
                                true -> xav_t2_prove_frame_sp(Arch, Imap, al_wrap((I + 2)), N, ProSp, ProSp, nil, SeenBp);
                                false -> case (al_truthy(SeenBp) andalso
                                    ((((Op =:= 'sub-i') orelse
                                                (Op =:= 'add-i') orelse
                                                (Op =:= 'sub-r') orelse
                                                (Op =:= 'add-r') orelse
                                                (Op =:= 'mov-rr')) andalso
                                            al_pairp(al_cdr(Ins)) andalso
                                            ((al_nth(1, Ins) =:= 31) orelse (al_nth(1, Ins) =:= 29))) orelse
                                        (Op =:= 'stp-pre') orelse
                                        (Op =:= 'ldp-post'))) of
                                    true -> nil;
                                    false -> Cf = ((I > 0) andalso
                                        ((Op =:= lbl) orelse
                                            (Op =:= b) orelse
                                            (Op =:= bcond) orelse
                                            (Op =:= cbz) orelse
                                            (Op =:= cbnz) orelse
                                            (Op =:= tbz) orelse
                                            (Op =:= tbnz) orelse
                                            (Op =:= bl) orelse
                                            (Op =:= blr))),
                                    case (al_truthy(SeenBp) andalso
                                        al_truthy(Cf) andalso
                                        al_truthy(fixnump(ProSp)) andalso
                                        (not (CurSp =:= ProSp))) of
                                        true -> nil;
                                        false ->
                                            xav_t2_prove_frame_sp(
                                                Arch,
                                                Imap,
                                                al_wrap((I + 1)),
                                                N,
                                                ProSp,
                                                CurSp,
                                                case al_truthy(InPro) of
                                                    true ->
                                                        ((not al_truthy(SeenBp)) orelse (not al_truthy(Cf)));
                                                    false -> nil
                                                end,
                                                SeenBp
                                            )
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> case (Ins =:= [1, 5, 4]) of
                    true -> case (al_truthy(InPro) andalso (not al_truthy(SeenBp))) of
                        true -> xav_t2_prove_frame_sp(Arch, Imap, al_wrap((I + 1)), N, 0, 0, true, true);
                        false -> nil
                    end;
                    false -> case (((Op =:= 20) orelse (Op =:= 18)) andalso
                        al_truthy(InPro) andalso
                        al_truthy(SeenBp) andalso
                        al_truthy(fixnump(ProSp))) of
                        true -> Ns_1 = al_wrap((ProSp - 8)),
                        xav_t2_prove_frame_sp(Arch, Imap, al_wrap((I + 1)), N, Ns_1, Ns_1, true, true);
                        false -> case ((Op =:= 12) andalso
                            (xav_list_len(Ins) >= 3) andalso
                            (al_nth(1, Ins) =:= 4) andalso
                            al_truthy(fixnump(al_nth(2, Ins)))) of
                            true -> case (al_truthy(InPro) andalso al_truthy(SeenBp) andalso al_truthy(fixnump(ProSp))) of
                                true ->
                                    Ns_2 = al_wrap((ProSp - al_nth(2, Ins))),
                                    xav_t2_prove_frame_sp(Arch, Imap, al_wrap((I + 1)), N, Ns_2, Ns_2, true, true);
                                false -> nil
                            end;
                            false -> case al_truthy(xav_t2_x64_epi_p(Imap, I, N)) of
                                true -> xav_t2_prove_frame_sp(Arch, Imap, al_wrap((I + 2)), N, ProSp, ProSp, nil, SeenBp);
                                false -> case (al_truthy(SeenBp) andalso
                                    ((Op =:= 18) orelse
                                        (Op =:= 19) orelse
                                        (Op =:= 20) orelse
                                        al_truthy(begin
                                            {values, _Rm, Wm, _Xr, _Xw} = xav_amir_rw_masks(Ins),
                                            (not ((Wm band 48) =:= 0))
                                        end))) of
                                    true -> nil;
                                    false -> Pro1 = case al_truthy(InPro) of
                                        true ->
                                            ((not al_truthy(SeenBp)) orelse
                                                (not ((I > 0) andalso
                                                    ((Op =:= 0) orelse (Op =:= 5) orelse (Op =:= 7) orelse (Op =:= 9) orelse (Op =:= 59)))));
                                        false -> nil
                                    end,
                                    xav_t2_prove_frame_sp(Arch, Imap, al_wrap((I + 1)), N, ProSp, CurSp, Pro1, SeenBp)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Build `MIR-label -> AIR-fn-name` map across `fents` from each entry's `(ev 1 (air-fn ...) ...)` tag.
% local
xav_t2_lbl_to_air_map(Fents, Acc) ->
    case (not (is_list(Fents) andalso Fents =/= [])) of
        true -> Acc;
        false ->
            Fe = al_car(Fents),
            Lbl = case ((is_list(Fe) andalso Fe =/= []) andalso is_list(al_nth(0, Fe))) of
                true -> al_nth(0, Fe);
                false -> nil
            end,
            Anm = case ((is_list(Fe) andalso Fe =/= []) andalso (xav_list_len(Fe) >= 7)) of
                true -> xav_t2_find_air_fn_tag(al_nth(6, Fe));
                false -> nil
            end,
            xav_t2_lbl_to_air_map(
                al_cdr(Fents),
                case (is_list(Lbl) andalso is_list(Anm)) of
                    true -> al_put(Acc, Lbl, Anm);
                    false -> Acc
                end
            )
    end.

%% Update token map across a direct or indirect call: drop volatile regs, `tc:*`, and `hclean` (except for pure
%% runtime `rt_f64_unbox`), keep `m:*`/`cc:*`/`rcc:*`/`sp`/callee-saved, model runtime `rt_f64_unbox(arg0)` as
%% `(load <arg0> 3)`, bind `f:0`/`g:0` to `"call:C#K"` for user AIR calls resolved via `lbl-to-air` (`"cc:C"`), and
%% isolate runtime symbols in `"rtcall:T#K"` / `"rcc:T"` so they never collide with user AIR call ordinals.
% local
% -spec xav_t2_step_call_tok(string(), any(), any(), integer(), any()) -> any().
xav_t2_step_call_tok(Arch, Tgt, LblToAir, Idx, Tmap) ->
    case ((Arch =:= "x64") andalso
        is_list(Tgt) andalso
        (not maps:is_key(Tgt, LblToAir)) andalso
        (Tgt =:= "rt_x64_wr_slow")) of
        true -> al_put(maps:remove("g:11", Tmap), "g:10", ("inst:" ++ al_str(Idx)));
        false ->
            T1 = xav_t2_keep_call_tokens(Arch, maps:keys(Tmap), Tmap, #{}),
            case (not is_list(Tgt)) of
                true -> T1;
                false -> case ((not maps:is_key(Tgt, LblToAir)) andalso (Tgt =:= "rt_f64_unbox")) of
                    true -> T1c = case maps:is_key("hclean", Tmap) of
                        true -> al_put(T1, "hclean", "1");
                        false -> T1
                    end,
                    A0k = case (Arch =:= "a64") of
                        true -> "g:0";
                        false -> "g:7"
                    end,
                    A0t = case maps:is_key(A0k, Tmap) of
                        true -> maps:get(A0k, Tmap, nil);
                        false -> nil
                    end,
                    case is_list(A0t) of
                        true -> al_put(T1c, "f:0", ("(load " ++ A0t ++ " 3)"));
                        false ->
                            Ck = "rcc:rt_f64_unbox",
                            K = case maps:is_key(Ck, T1c) of
                                true -> maps:get(Ck, T1c, nil);
                                false -> 0
                            end,
                            case al_truthy(fixnump(K)) of
                                true ->
                                    Ctok = ("rtcall:rt_f64_unbox#" ++ al_str(K)),
                                    al_put(al_put(al_put(T1c, Ck, al_wrap((K + 1))), "f:0", Ctok), "g:0", Ctok);
                                false ->
                                    Itok = ("inst:" ++ al_str(Idx)),
                                    al_put(al_put(al_put(T1c, Ck, "?"), "f:0", Itok), "g:0", Itok)
                            end
                    end;
                    false -> IsAir = maps:is_key(Tgt, LblToAir),
                    T1a = case ((not al_truthy(IsAir)) andalso
                        (Tgt =:= "rt_w1d_vec_writable") andalso
                        maps:is_key("hclean", Tmap)) of
                        true -> al_put(T1, "hclean", "1");
                        false -> T1
                    end,
                    Cname = case al_truthy(IsAir) of
                        true -> maps:get(Tgt, LblToAir, nil);
                        false -> Tgt
                    end,
                    Ck_1 = (case al_truthy(IsAir) of
    true -> "cc:";
    false -> "rcc:"
end ++ Cname),
                    Pfx = case al_truthy(IsAir) of
                        true -> "call:";
                        false -> "rtcall:"
                    end,
                    K_1 = case maps:is_key(Ck_1, T1a) of
                        true -> maps:get(Ck_1, T1a, nil);
                        false -> 0
                    end,
                    Uk = ("us:" ++ Cname),
                    Me = al_str(Idx),
                    PvU = al_map_get_or(T1a, Uk, nil),
                    Nu = case (PvU =:= nil orelse PvU =:= []) of
                        true -> Me;
                        false -> case (PvU =:= Me) of
                            true -> Me;
                            false -> "!"
                        end
                    end,
                    T1u = case al_truthy(IsAir) of
                        true -> al_put(T1a, Uk, Nu);
                        false -> T1a
                    end,
                    case al_truthy(fixnump(K_1)) of
                        true -> Ctok_1 = (Pfx ++ Cname ++ "#" ++ al_str(K_1)),
                        al_put(al_put(al_put(T1u, Ck_1, al_wrap((K_1 + 1))), "f:0", Ctok_1), "g:0", Ctok_1);
                        false -> case (al_truthy(IsAir) andalso (Nu =:= Me)) of
                            true -> Ctok_2 = ("call:" ++ Cname ++ "#0"),
                            T1b = xav_t2_drop_tok_sub(maps:keys(T1u), Ctok_2, T1u),
                            al_put(al_put(al_put(T1b, Ck_1, "?"), "f:0", Ctok_2), "g:0", Ctok_2);
                            false -> Itok_1 = ("inst:" ++ al_str(Idx)),
                            al_put(al_put(al_put(T1u, Ck_1, "?"), "f:0", Itok_1), "g:0", Itok_1)
                        end
                    end
                end
            end
    end.

%% Decode ARM64 8-bit VFP `fmov` immediate `imm8` into its exact 64-bit IEEE-754 decimal bit string.
% local
% -spec xav_t2_a64_fmov_imm8_str(integer()) -> string().
xav_t2_a64_fmov_imm8_str(Imm8) ->
    Sgn = ((Imm8 bsr 7) band 1),
    B6 = ((Imm8 bsr 6) band 1),
    Nb6 = al_wrap((1 - B6)),
    E10 = ((Imm8 bsr 4) band 3),
    Exp11 = (al_wrap((Nb6 bsl 10)) bor (al_wrap((case (B6 =:= 1) of
    true -> 255;
    false -> 0
end bsl 2)) bor E10)),
    Mant = (Imm8 band 15),
    P48 = 281474976710656,
    P52 = 4503599627370496,
    Mag = ((Exp11 * P52) + (Mant * P48)),
    al_str(case (Sgn =:= 0) of
    true -> Mag;
    false -> (Mag - 18446744073709551616)
end).

%% Lexicographical `<` on two strings (for canonical commutative expression tokens).
% local
% -spec xav_t2_str_lt_p(string(), string()) -> boolean().
xav_t2_str_lt_p(A, B) ->
    xav_t2_str_lt_loop(A, B, 0, al_len(A), al_len(B)).

%% Tail loop for xav-t2-str-lt-p.
% local
% -spec xav_t2_str_lt_loop(string(), string(), integer(), integer(), integer()) -> boolean().
xav_t2_str_lt_loop(A, B, I, Na, Nb) ->
    case (I >= Na) of
        true -> (Na < Nb);
        false -> case (I >= Nb) of
            true -> nil;
            false -> Ca = al_at(A, I),
            Cb = al_at(B, I),
            case (Ca < Cb) of
                true -> true;
                false -> case (Ca > Cb) of
                    true -> nil;
                    false -> xav_t2_str_lt_loop(A, B, al_wrap((I + 1)), Na, Nb)
                end
            end
        end
    end.

%% Canonical structural expression token for binary FP op `op` (`"fadd"`, `"fsub"`, `"fmul"`, `"fdiv"`).
% local
% -spec xav_t2_bin_tok(string(), string(), string()) -> string().
xav_t2_bin_tok(Op, Ta, Tb) ->
    case (((Op =:= "fadd") orelse (Op =:= "fmul")) andalso al_truthy(xav_t2_str_lt_p(Tb, Ta))) of
        true -> ("(" ++ Op ++ " " ++ Tb ++ " " ++ Ta ++ ")");
        false -> ("(" ++ Op ++ " " ++ Ta ++ " " ++ Tb ++ ")")
    end.

%% Look up expected token for AIR-L operand `op` in `air-toks` (variable name or inline `(i N)` immediate), or nil.
% local
xav_t2_air_op_tok(Op, AirToks) ->
    case ((is_list(Op) andalso Op =/= []) andalso
        (xav_list_len(Op) =:= 2) andalso
        (xav_air_id(al_car(Op)) =:= "i") andalso
        is_number(al_nth(1, Op))) of
        true -> ("imm:" ++ al_str(al_nth(1, Op)));
        false -> case (not (is_list(Op) andalso Op =/= [])) of
            true -> Id = xav_air_id(Op),
            case maps:is_key(Id, AirToks) of
                true -> maps:get(Id, AirToks, nil);
                false -> nil
            end;
            false -> nil
        end
    end.

%% Extract parameter name list from an AIR-L block's param list `((p0 t0) ...)`.
% local
xav_t2_air_blk_pnames(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xav_t2_air_blk_pnames(
                al_cdr(Ps),
                al_cons(case (is_list(P) andalso P =/= []) of
                    true -> xav_air_id(al_car(P));
                    false -> ""
                end, Acc)
            )
    end.

%% Target block name of a bare label `lbl` or parameterized branch target `(lbl a0 ...)`.
% local
% -spec xav_t2_air_arm_tgt(any()) -> string().
xav_t2_air_arm_tgt(Arm) ->
    xav_air_id(
        case (is_list(Arm) andalso Arm =/= []) of
            true -> al_car(Arm);
            false -> Arm
        end
    ).

%% Record incoming edge arguments of branch target `arm` (`lbl` or `(lbl a0 ...)`) into `jmap`.
% local
xav_t2_air_add_arm(Arm, Jmap) ->
    Tgt = xav_t2_air_arm_tgt(Arm),
    case (al_len(Tgt) > 0) of
        true ->
            al_put(Jmap, Tgt, al_cons(case (is_list(Arm) andalso Arm =/= []) of
    true -> al_cdr(Arm);
    false -> nil
end, al_map_get_or(Jmap, Tgt, nil)));
        false -> Jmap
    end.

%% Record incoming edge arguments of `switch` case pairs `((k arm) ...)` into `jmap`.
% local
xav_t2_air_add_sw_arms(Cases, Jmap) ->
    case (not (is_list(Cases) andalso Cases =/= [])) of
        true -> Jmap;
        false ->
            C = al_car(Cases),
            xav_t2_air_add_sw_arms(
                al_cdr(Cases),
                case ((is_list(C) andalso C =/= []) andalso (xav_list_len(C) >= 2)) of
                    true -> xav_t2_air_add_arm(al_nth(1, C), Jmap);
                    false -> Jmap
                end
            )
    end.

%% Record incoming edge arguments from an AIR-L terminator (`jump`, `br`, `switch`) into `jmap`.
% local
xav_t2_air_add_term_jumps(Term, Jmap) ->
    case (not (is_list(Term) andalso Term =/= [])) of
        true -> Jmap;
        false ->
            Op = xav_air_id(al_car(Term)),
            N = xav_list_len(Term),
            case ((Op =:= "jump") andalso (N >= 2)) of
                true -> case al_pairp(al_nth(1, Term)) of
                    true -> xav_t2_air_add_arm(al_nth(1, Term), Jmap);
                    false ->
                        Tgt = xav_air_id(al_nth(1, Term)),
                        case (al_len(Tgt) > 0) of
                            true -> al_put(Jmap, Tgt, al_cons(al_cdr(al_cdr(Term)), al_map_get_or(Jmap, Tgt, nil)));
                            false -> Jmap
                        end
                end;
                false -> case ((Op =:= "br") andalso (N >= 4)) of
                    true -> xav_t2_air_add_arm(al_nth(3, Term), xav_t2_air_add_arm(al_nth(2, Term), Jmap));
                    false -> case ((Op =:= "switch") andalso (N >= 3)) of
                        true -> xav_t2_air_add_sw_arms(al_cdr(al_cdr(al_cdr(Term))), xav_t2_air_add_arm(al_nth(2, Term), Jmap));
                        false -> Jmap
                    end
                end
            end
    end.

%% Collect `(bname -> param-names)` and `(bname -> list-of-incoming-arg-lists)` across AIR-L blocks `blks`.
% local
xav_t2_air_collect_jumps(Blks, Bparams, Jmap) ->
    case (not (is_list(Blks) andalso Blks =/= [])) of
        true -> {values, Bparams, Jmap};
        false ->
            Blk = al_car(Blks),
            case (not ((is_list(Blk) andalso Blk =/= []) andalso
                (xav_air_id(al_car(Blk)) =:= "block") andalso
                (xav_list_len(Blk) >= 4))) of
                true -> xav_t2_air_collect_jumps(al_cdr(Blks), Bparams, Jmap);
                false ->
                    Bnm = xav_air_id(al_nth(1, Blk)),
                    Bps = xav_t2_air_blk_pnames(al_nth(2, Blk), nil),
                    Bp1 = case (is_list(Bps) andalso Bps =/= []) of
                        true -> al_put(Bparams, Bnm, Bps);
                        false -> Bparams
                    end,
                    B0 = al_cdr(al_cdr(al_cdr(Blk))),
                    Body = case ((is_list(B0) andalso B0 =/= []) andalso
                        al_pairp(al_car(B0)) andalso
                        (xav_air_id(al_car(al_car(B0))) =:= "attrs")) of
                        true -> al_cdr(B0);
                        false -> B0
                    end,
                    Term = case (is_list(Body) andalso Body =/= []) of
                        true -> al_car(lists:reverse(Body));
                        false -> nil
                    end,
                    Jm1 = xav_t2_air_add_term_jumps(Term, Jmap),
                    xav_t2_air_collect_jumps(al_cdr(Blks), Bp1, Jm1)
            end
    end.

%% Return the joined expected token (unanimous or 2-way `(phi A B)`) for block param `k` across all incoming edges, or nil.
% local
% -spec xav_t2_air_jump_param_tok(any(), integer(), any(), any()) -> any().
xav_t2_air_jump_param_tok(Jlists, K, AirToks, Cur) ->
    case (not (is_list(Jlists) andalso Jlists =/= [])) of
        true -> Cur;
        false ->
            Args = al_car(Jlists),
            Tok = case (K < xav_list_len(Args)) of
                true -> xav_t2_air_op_tok(al_nth(K, Args), AirToks);
                false -> nil
            end,
            case (not is_list(Tok)) of
                true -> nil;
                false -> case (Cur =:= nil orelse Cur =:= []) of
                    true -> xav_t2_air_jump_param_tok(al_cdr(Jlists), K, AirToks, Tok);
                    false -> M = xav_t2_phi_meet(Cur, Tok),
                    case is_list(M) of
                        true -> xav_t2_air_jump_param_tok(al_cdr(Jlists), K, AirToks, M);
                        false -> nil
                    end
                end
            end
    end.

%% Bind block parameters `pnames` of one block whose incoming `(jump ...)` arguments all agree on one expected token.
% local
% -spec xav_t2_air_bind_bparams(any(), integer(), any(), any()) -> any().
xav_t2_air_bind_bparams(Pnames, K, Jlists, AirToks) ->
    case (not (is_list(Pnames) andalso Pnames =/= [])) of
        true -> AirToks;
        false ->
            Pn = al_car(Pnames),
            Tok = case ((al_len(Pn) > 0) andalso (not maps:is_key(Pn, AirToks))) of
                true -> xav_t2_air_jump_param_tok(Jlists, K, AirToks, nil);
                false -> nil
            end,
            xav_t2_air_bind_bparams(
                al_cdr(Pnames),
                al_wrap((K + 1)),
                Jlists,
                case is_list(Tok) of
                    true -> al_put(AirToks, Pn, Tok);
                    false -> AirToks
                end
            )
    end.

%% Propagate unanimous incoming `(jump ...)` tokens into all AIR-L block parameters.
% local
xav_t2_air_prop_bparams(Bks, Bparams, Jmap, AirToks) ->
    case (not (is_list(Bks) andalso Bks =/= [])) of
        true -> AirToks;
        false ->
            B = al_car(Bks),
            Jlists = al_map_get_or(Jmap, B, nil),
            xav_t2_air_prop_bparams(
                al_cdr(Bks),
                Bparams,
                Jmap,
                case (is_list(Jlists) andalso Jlists =/= []) of
                    true -> xav_t2_air_bind_bparams(maps:get(B, Bparams, nil), 0, Jlists, AirToks);
                    false -> AirToks
                end
            )
    end.

%% Extract successor block names from an AIR-L block terminator (`jump`, `br`, `switch`).
% local
xav_t2_air_term_succs(Term) ->
    case (not (is_list(Term) andalso Term =/= [])) of
        true -> nil;
        false ->
            Op = xav_air_id(al_car(Term)),
            N = xav_list_len(Term),
            case ((Op =:= "jump") andalso (N >= 2)) of
                true -> [xav_t2_air_arm_tgt(al_nth(1, Term))];
                false -> case ((Op =:= "br") andalso (N >= 4)) of
                    true -> [xav_t2_air_arm_tgt(al_nth(2, Term)), xav_t2_air_arm_tgt(al_nth(3, Term))];
                    false -> case ((Op =:= "switch") andalso (N >= 3)) of
                        true -> xav_t2_air_switch_succs(al_cdr(al_cdr(al_cdr(Term))), [xav_t2_air_arm_tgt(al_nth(2, Term))]);
                        false -> nil
                    end
                end
            end
    end.

%% Collect target block names from AIR-L `switch` case pairs `((k lbl) ...)`.
% local
xav_t2_air_switch_succs(Cases, Acc) ->
    case (not (is_list(Cases) andalso Cases =/= [])) of
        true -> Acc;
        false ->
            C = al_car(Cases),
            xav_t2_air_switch_succs(
                al_cdr(Cases),
                case ((is_list(C) andalso C =/= []) andalso (xav_list_len(C) >= 2)) of
                    true -> al_cons(xav_t2_air_arm_tgt(al_nth(1, C)), Acc);
                    false -> Acc
                end
            )
    end.

%% True when any statement in AIR-L block body `forms` may write mutable heap memory.
% local
% -spec xav_t2_air_blk_writes_p(any()) -> boolean().
xav_t2_air_blk_writes_p(Forms) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false ->
            F = al_car(Forms),
            IsEq = ((is_list(F) andalso F =/= []) andalso
                (xav_air_id(al_car(F)) =:= "=") andalso
                (xav_list_len(F) >= 3)),
            Rhs = case al_truthy(IsEq) of
                true -> al_nth(2, F);
                false -> F
            end,
            Op = case (is_list(Rhs) andalso Rhs =/= []) of
                true -> xav_air_id(al_car(Rhs));
                false -> ""
            end,
            case (is_list(Op) andalso al_truthy(xav_t2_air_heap_write_p(Op, Rhs))) of
                true -> true;
                false -> xav_t2_air_blk_writes_p(al_cdr(Forms))
            end
    end.

%% Mark all block names in `succs` as heap-dirty in `hdirty`, returning `(values hdirty chg)`.
% local
% -spec xav_t2_air_mark_dirty(any(), any(), boolean()) -> any().
xav_t2_air_mark_dirty(Succs, Hdirty, Chg) ->
    case (not (is_list(Succs) andalso Succs =/= [])) of
        true -> {values, Hdirty, Chg};
        false ->
            S = al_car(Succs),
            case (is_list(S) andalso (not maps:is_key(S, Hdirty))) of
                true -> xav_t2_air_mark_dirty(al_cdr(Succs), al_put(Hdirty, S, true), true);
                false -> xav_t2_air_mark_dirty(al_cdr(Succs), Hdirty, Chg)
            end
    end.

%% One pass propagating AIR-L heap-dirty status across block terminators.
% local
% -spec xav_t2_air_dirty_pass(any(), any(), boolean()) -> any().
xav_t2_air_dirty_pass(Blks, Hdirty, Chg) ->
    case (not (is_list(Blks) andalso Blks =/= [])) of
        true -> {values, Hdirty, Chg};
        false ->
            Blk = al_car(Blks),
            case (not ((is_list(Blk) andalso Blk =/= []) andalso
                (xav_air_id(al_car(Blk)) =:= "block") andalso
                (xav_list_len(Blk) >= 4))) of
                true -> xav_t2_air_dirty_pass(al_cdr(Blks), Hdirty, Chg);
                false ->
                    Bnm = xav_air_id(al_nth(1, Blk)),
                    B0 = al_cdr(al_cdr(al_cdr(Blk))),
                    Body = case ((is_list(B0) andalso B0 =/= []) andalso
                        al_pairp(al_car(B0)) andalso
                        (xav_air_id(al_car(al_car(B0))) =:= "attrs")) of
                        true -> al_cdr(B0);
                        false -> B0
                    end,
                    case (maps:is_key(Bnm, Hdirty) orelse al_truthy(xav_t2_air_blk_writes_p(Body))) of
                        true ->
                            Term = case (is_list(Body) andalso Body =/= []) of
                                true -> al_car(lists:reverse(Body));
                                false -> nil
                            end,
                            {values, Hd1, Chg1} = xav_t2_air_mark_dirty(xav_t2_air_term_succs(Term), Hdirty, Chg),
                            xav_t2_air_dirty_pass(al_cdr(Blks), Hd1, Chg1);
                        false -> xav_t2_air_dirty_pass(al_cdr(Blks), Hdirty, Chg)
                    end
            end
    end.

%% Compute the fixed-point set of AIR-L block names whose entry is reachable after any heap store or call.
% local
% -spec xav_t2_air_dirty_fix(any(), any(), integer()) -> any().
xav_t2_air_dirty_fix(Blks, Hdirty, Steps) ->
    case (Steps =< 0) of
        true -> Hdirty;
        false ->
            {values, Hd1, Chg} = xav_t2_air_dirty_pass(Blks, Hdirty, nil),
            case al_truthy(Chg) of
                true -> xav_t2_air_dirty_fix(Blks, Hd1, al_wrap((Steps - 1)));
                false -> Hd1
            end
    end.

%% True when s-expr `x` contains `(kind f64)` (boxed f64 fact on an AIR-L parameter or `=` statement).
% local
% -spec xav_t2_has_f64_kind_p(any()) -> boolean().
xav_t2_has_f64_kind_p(X) ->
    case (not (is_list(X) andalso X =/= [])) of
        true -> nil;
        false -> case ((xav_list_len(X) =:= 2) andalso
            (xav_air_id(al_car(X)) =:= "kind") andalso
            (xav_air_id(al_nth(1, X)) =:= "f64")) of
            true -> true;
            false -> case xav_t2_has_f64_kind_p(al_car(X)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xav_t2_has_f64_kind_p(al_cdr(X))
            end
        end
    end.

%% Record any parameter in `ps` carrying `(kind f64)` into boxed-f64 set `f64v`.
% local
xav_t2_air_f64_params(Ps, F64v) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> F64v;
        false ->
            P = al_car(Ps),
            Pnm = case (is_list(P) andalso P =/= []) of
                true -> xav_air_id(al_car(P));
                false -> ""
            end,
            xav_t2_air_f64_params(
                al_cdr(Ps),
                case ((al_len(Pnm) > 0) andalso al_truthy(xav_t2_has_f64_kind_p(P))) of
                    true -> al_put(F64v, Pnm, true);
                    false -> F64v
                end
            )
    end.

%% Poison any callee key in `m2` that is absent from `m1`.
% local
xav_t2_air_ccnt_meet2(Ks, M1, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xav_t2_air_ccnt_meet2(
                al_cdr(Ks),
                M1,
                case maps:is_key(K, M1) of
                    true -> Acc;
                    false -> al_put(Acc, K, "?")
                end
            )
    end.

%% Meet two AIR per-callee call-ordinal maps: keep equal counters, poison any disagreeing or one-sided callee to `"?"`.
% local
xav_t2_air_ccnt_meet(Ks, M1, M2, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> xav_t2_air_ccnt_meet2(maps:keys(M2), M1, Acc);
        false ->
            K = al_car(Ks),
            xav_t2_air_ccnt_meet(
                al_cdr(Ks),
                M1,
                M2,
                case (maps:is_key(K, M2) andalso (maps:get(K, M1, nil) =:= maps:get(K, M2, nil))) of
                    true -> al_put(Acc, K, maps:get(K, M1, nil));
                    false -> al_put(Acc, K, "?")
                end
            )
    end.

%% Extract the body statement list from an AIR-L `(block BNM PARAMS [(attrs ...)] ...)` form.
% local
xav_t2_air_blk_body(Blk) ->
    B0 = al_cdr(al_cdr(al_cdr(Blk))),
    case ((is_list(B0) andalso B0 =/= []) andalso
        al_pairp(al_car(B0)) andalso
        (xav_air_id(al_car(al_car(B0))) =:= "attrs")) of
        true -> al_cdr(B0);
        false -> B0
    end.

%% Build `(values entry-bnm bmap)` mapping AIR-L block names to body statement lists.
% local
xav_t2_air_bmap(Blks, Acc, Entry) ->
    case (not (is_list(Blks) andalso Blks =/= [])) of
        true -> {values, Entry, Acc};
        false ->
            Blk = al_car(Blks),
            case ((is_list(Blk) andalso Blk =/= []) andalso
                (xav_air_id(al_car(Blk)) =:= "block") andalso
                (xav_list_len(Blk) >= 4)) of
                true ->
                    Bnm = xav_air_id(al_nth(1, Blk)),
                    xav_t2_air_bmap(
                        al_cdr(Blks),
                        al_put(Acc, Bnm, xav_t2_air_blk_body(Blk)),
                        case (Entry =:= nil orelse Entry =:= []) of
                            true -> Bnm;
                            false -> Entry
                        end
                    );
                false -> xav_t2_air_bmap(al_cdr(Blks), Acc, Entry)
            end
    end.

%% Step per-callee call counters `cc` and active catch handlers `act` across one AIR-L block body `forms`,
%% recording `(handler-bnm cc outer-act)` catch-unwind edges in `cedges`.
% local
xav_t2_air_ccnt_step_body(Forms, Cc, Act, Cedges) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> {values, Cc, Act, Cedges};
        false ->
            F = al_car(Forms),
            IsEq = ((is_list(F) andalso F =/= []) andalso
                (xav_air_id(al_car(F)) =:= "=") andalso
                (xav_list_len(F) >= 3)),
            Rhs = case al_truthy(IsEq) of
                true -> al_nth(2, F);
                false -> F
            end,
            Op = case (is_list(Rhs) andalso Rhs =/= []) of
                true -> xav_air_id(al_car(Rhs));
                false -> ""
            end,
            N = case (is_list(Rhs) andalso Rhs =/= []) of
                true -> xav_list_len(Rhs);
                false -> 0
            end,
            case ((Op =:= "h.catch.enter") andalso
                (N >= 2) andalso
                al_pairp(al_nth(1, Rhs)) andalso
                (xav_air_id(al_car(al_nth(1, Rhs))) =:= "blk") andalso
                (xav_list_len(al_nth(1, Rhs)) >= 2)) of
                true -> Hb = xav_air_id(al_nth(1, al_nth(1, Rhs))),
                Act1 = al_put(Act, Hb, true),
                xav_t2_air_ccnt_step_body(al_cdr(Forms), Cc, Act1, al_cons([Hb, Cc, maps:remove(Hb, Act1)], Cedges));
                false -> case ((Op =:= "call") orelse
                    (Op =:= "call.dir") orelse
                    (Op =:= "l.call.dir") orelse
                    (Op =:= "call.clo") orelse
                    (Op =:= "call.ind") orelse
                    (Op =:= "call.rt")) of
                    true -> Ce1 = case (al_len(Act) > 0) of
                        true -> xav_t2_push_catch_edges(maps:keys(Act), Cc, Act, Cedges);
                        false -> Cedges
                    end,
                    Cname = case (((Op =:= "call") orelse (Op =:= "call.dir") orelse (Op =:= "l.call.dir")) andalso (N >= 2)) of
                        true -> xav_t2_air_call_name(al_nth(1, Rhs));
                        false -> nil
                    end,
                    Cc1 = case (is_list(Cname) andalso (al_len(Cname) > 0)) of
                        true ->
                            K = case maps:is_key(Cname, Cc) of
                                true -> maps:get(Cname, Cc, nil);
                                false -> 0
                            end,
                            al_put(Cc, Cname, case al_truthy(fixnump(K)) of
    true -> al_wrap((K + 1));
    false -> "?"
end);
                        false -> Cc
                    end,
                    xav_t2_air_ccnt_step_body(al_cdr(Forms), Cc1, Act, Ce1);
                    false -> xav_t2_air_ccnt_step_body(al_cdr(Forms), Cc, Act, Cedges)
                end
            end
    end.

%% Propagate `(out-cc, out-act)` into AIR successor block names `succs`, meeting `ccnt` and enqueueing changed blocks.
% local
xav_t2_air_ccnt_meet_succs(Succs, OutCc, OutAct, InM, ActM, Wl) ->
    case (not (is_list(Succs) andalso Succs =/= [])) of
        true -> {values, InM, ActM, Wl};
        false ->
            S = al_car(Succs),
            OldA = al_map_get_or(ActM, S, #{}),
            NewA = case (al_len(OutAct) =:= 0) of
                true -> OldA;
                false -> xav_t2_set_union(maps:keys(OutAct), OutAct, OldA)
            end,
            AChg = (not (al_len(NewA) =:= al_len(OldA))),
            ActM1 = case al_truthy(AChg) of
                true -> al_put(ActM, S, NewA);
                false -> ActM
            end,
            case (not maps:is_key(S, InM)) of
                true ->
                    xav_t2_air_ccnt_meet_succs(
                        al_cdr(Succs),
                        OutCc,
                        OutAct,
                        al_put(InM, S, OutCc),
                        ActM1,
                        al_cons(S, Wl)
                    );
                false ->
                    Old = maps:get(S, InM, nil),
                    M = xav_t2_air_ccnt_meet(maps:keys(Old), Old, OutCc, #{}),
                    Chg = case AChg of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            ((not (al_len(M) =:= al_len(Old))) orelse
                                (not al_truthy(xav_t2_tmap_eq_p(maps:keys(M), M, Old))))
                    end,
                    xav_t2_air_ccnt_meet_succs(
                        al_cdr(Succs),
                        OutCc,
                        OutAct,
                        case al_truthy(Chg) of
                            true -> al_put(InM, S, M);
                            false -> InM
                        end,
                        ActM1,
                        case al_truthy(Chg) of
                            true -> al_cons(S, Wl);
                            false -> Wl
                        end
                    )
            end
    end.

%% Propagate collected AIR catch-unwind edges `((hb cc outer-act) ...)` into handler entry maps.
% local
xav_t2_air_ccnt_meet_cedges(Cedges, InM, ActM, Wl) ->
    case (not (is_list(Cedges) andalso Cedges =/= [])) of
        true -> {values, InM, ActM, Wl};
        false ->
            E = al_car(Cedges),
            {values, In1, Am1, Wl1} = xav_t2_air_ccnt_meet_succs([al_nth(0, E)], al_nth(1, E), al_nth(2, E), InM, ActM, Wl),
            xav_t2_air_ccnt_meet_cedges(al_cdr(Cedges), In1, Am1, Wl1)
    end.

%% CFG worklist computing path-sensitive per-block entry call-ordinal maps (`bnm -> ccnt`), failing closed on timeout.
% local
% -spec xav_t2_air_ccnt_wl(any(), any(), any(), any(), integer()) -> any().
xav_t2_air_ccnt_wl(Bmap, InM, ActM, Wl, Steps) ->
    case (not (is_list(Wl) andalso Wl =/= [])) of
        true -> InM;
        false -> case (Steps =< 0) of
            true -> #{};
            false -> B = al_car(Wl),
            Body = al_map_get_or(Bmap, B, nil),
            Cc0 = al_map_get_or(InM, B, #{}),
            Act0 = al_map_get_or(ActM, B, #{}),
            case (not (is_list(Body) andalso Body =/= [])) of
                true -> xav_t2_air_ccnt_wl(Bmap, InM, ActM, al_cdr(Wl), al_wrap((Steps - 1)));
                false ->
                    {values, OutCc, OutAct, Cedges} = xav_t2_air_ccnt_step_body(Body, Cc0, Act0, nil),
                    Succs = xav_t2_air_term_succs(al_car(lists:reverse(Body))),
                    {values, In1, Am1, Wl1} = xav_t2_air_ccnt_meet_succs(Succs, OutCc, OutAct, InM, ActM, al_cdr(Wl)),
                    {values, In2, Am2, Wl2} = xav_t2_air_ccnt_meet_cedges(Cedges, In1, Am1, Wl1),
                    xav_t2_air_ccnt_wl(Bmap, In2, Am2, Wl2, al_wrap((Steps - 1)))
            end
        end
    end.

%% Compute path-sensitive per-block entry call-ordinal map (`bnm -> ccnt`) over AIR-L blocks `blks`.
% local
xav_t2_air_ccnt_fix(Blks) ->
    {values, Entry, Bmap} = xav_t2_air_bmap(Blks, #{}, nil),
    case (Entry =:= nil orelse Entry =:= []) of
        true -> #{};
        false ->
            xav_t2_air_ccnt_wl(
                Bmap,
                al_put(#{}, Entry, #{}),
                #{},
                [Entry],
                al_wrap((32 * al_wrap((2 + xav_list_len(Blks)))))
            )
    end.

%% Fixed-point iteration of AIR-L expected-token discovery across block bodies and `(jump ...)` block params.
% local
% -spec xav_t2_air_tok_fix(any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xav_t2_air_tok_fix(Blks, Entry, Bmap, Bparams, Jmap, Hdirty, InCcnt, InUs, Acc, F64v, Steps) ->
    InPc = xav_t2_air_pc_fix(
        Entry,
        Bmap,
        Bparams,
        Acc,
        fun xav_t2_air_blk_writes_p/1,
        fun xav_t2_air_term_succs/1
    ),
    R = xav_t2_air_tok_blks(Blks, Hdirty, InCcnt, InPc, InUs, Acc, F64v),
    Acc1 = al_nth(0, R),
    F64v1 = al_nth(1, R),
    Acc2 = xav_t2_air_prop_bparams(maps:keys(Bparams), Bparams, Jmap, Acc1),
    case ((Steps =< 1) orelse ((al_len(Acc2) =:= al_len(Acc)) andalso (al_len(F64v1) =:= al_len(F64v)))) of
        true -> Acc2;
        false ->
            xav_t2_air_tok_fix(
                Blks,
                Entry,
                Bmap,
                Bparams,
                Jmap,
                Hdirty,
                InCcnt,
                InUs,
                Acc2,
                F64v1,
                al_wrap((Steps - 1))
            )
    end.

%% Build expected value-token map (`AIR-VID -> expected-token`) across all parameters and AIR-L blocks `blks`.
% local
xav_t2_build_air_tokens(Params, Blks) ->
    {values, Bparams, Jmap} = xav_t2_air_collect_jumps(Blks, #{}, #{}),
    {values, Entry, Bmap} = xav_t2_air_bmap(Blks, #{}, nil),
    Hdirty = xav_t2_air_dirty_fix(Blks, #{}, al_wrap((2 + xav_list_len(Blks)))),
    InCcnt = xav_t2_air_ccnt_fix(Blks),
    InUs = xav_t2_air_us_fix(Entry, Bmap, fun xav_t2_air_term_succs/1),
    F64v0 = xav_t2_air_f64_params(Params, #{}),
    xav_t2_air_tok_fix(
        Blks,
        Entry,
        Bmap,
        Bparams,
        Jmap,
        Hdirty,
        InCcnt,
        InUs,
        xav_t2_air_tok_params(Params, #{}),
        F64v0,
        6
    ).

%% Seed expected token map with `"param:<pnm>"` for every function parameter.
% local
xav_t2_air_tok_params(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false ->
            P = al_car(Ps),
            Pnm = case (is_list(P) andalso P =/= []) of
                true -> xav_air_id(al_car(P));
                false -> ""
            end,
            xav_t2_air_tok_params(
                al_cdr(Ps),
                case (al_len(Pnm) > 0) of
                    true -> al_put(Acc, Pnm, ("param:" ++ Pnm));
                    false -> Acc
                end
            )
    end.

%% True when AIR-L operation `op` / `rhs` may write mutable heap memory (invalidating subsequent `l.load` tokens).
% local
% -spec xav_t2_air_heap_write_p(string(), any()) -> boolean().
xav_t2_air_heap_write_p(Op, Rhs) ->
    case (al_truthy(xav_str_starts_with_p(Op, "l.store")) orelse
        al_truthy(xav_str_starts_with_p(Op, "l.atomic")) orelse
        (Op =:= "call") orelse
        (Op =:= "call.dir") orelse
        (Op =:= "l.call.dir") orelse
        (Op =:= "call.clo") orelse
        (Op =:= "call.ind")) of
        true -> true;
        false -> case ((Op =:= "call.rt") andalso (is_list(Rhs) andalso Rhs =/= []) andalso (xav_list_len(Rhs) >= 2)) of
            true -> Cn = xav_t2_air_call_name(al_nth(1, Rhs)),
            (not ((Cn =:= "rt_f64_unbox") orelse (Cn =:= "rt_w1d_vec_writable")));
            false -> nil
        end
    end.

%% Walk AIR-L blocks `blks` recording expected tokens for constants, copies, refinements, FP ops, conversions & calls
%% using each block's CFG-computed entry call-ordinal map (`in-ccnt`), clean phi-epoch (`in-pc`), and single-site (`in-us`).
% local
xav_t2_air_tok_blks(Blks, Hdirty, InCcnt, InPc, InUs, Acc, F64v) ->
    case (not (is_list(Blks) andalso Blks =/= [])) of
        true -> [Acc, F64v];
        false ->
            Blk = al_car(Blks),
            case (not ((is_list(Blk) andalso Blk =/= []) andalso
                (xav_air_id(al_car(Blk)) =:= "block") andalso
                (xav_list_len(Blk) >= 4))) of
                true -> xav_t2_air_tok_blks(al_cdr(Blks), Hdirty, InCcnt, InPc, InUs, Acc, F64v);
                false ->
                    Bnm = xav_air_id(al_nth(1, Blk)),
                    F64v0 = xav_t2_air_f64_params(al_nth(2, Blk), F64v),
                    Body = xav_t2_air_blk_body(Blk),
                    Cc0 = al_map_get_or(InCcnt, Bnm, nil),
                    Pc0 = al_map_get_or(InPc, Bnm, #{}),
                    Us0 = al_map_get_or(InUs, Bnm, #{}),
                    R = xav_t2_air_tok_body(Body, Bnm, 0, Acc, Cc0, F64v0, (not maps:is_key(Bnm, Hdirty)), Pc0, Us0),
                    xav_t2_air_tok_blks(al_cdr(Blks), Hdirty, InCcnt, InPc, InUs, al_nth(0, R), al_nth(2, R))
            end
    end.

%% Extract callee name string from AIR-L direct call operand `(sym NAME)` or bare symbol/string, or nil.
% local
xav_t2_air_call_name(Op) ->
    case ((is_list(Op) andalso Op =/= []) andalso
        (xav_list_len(Op) >= 2) andalso
        (xav_air_id(al_car(Op)) =:= "sym")) of
        true -> xav_air_id(al_nth(1, Op));
        false -> case (not (is_list(Op) andalso Op =/= [])) of
            true -> xav_air_id(Op);
            false -> nil
        end
    end.

%% True when `l.load` form `rhs` is an immutable boxed-f64 payload load `(l.load (type f64) X (i 3))` with `X` in `f64v`.
% local
% -spec xav_t2_air_f64_unbox_load_p(any(), any()) -> boolean().
xav_t2_air_f64_unbox_load_p(Rhs, F64v) ->
    ((xav_list_len(Rhs) >= 4) andalso
        al_pairp(al_nth(3, Rhs)) andalso
        (xav_air_id(al_car(al_nth(3, Rhs))) =:= "i") andalso
        (al_nth(1, al_nth(3, Rhs)) =:= 3) andalso
        al_pairp(al_nth(1, Rhs)) andalso
        (xav_list_len(al_nth(1, Rhs)) >= 2) andalso
        (xav_air_id(al_car(al_nth(1, Rhs))) =:= "type") andalso
        (xav_air_id(al_nth(1, al_nth(1, Rhs))) =:= "f64") andalso
        (not al_pairp(al_nth(2, Rhs))) andalso
        maps:is_key(xav_air_id(al_nth(2, Rhs)), F64v)).

%% Record expected tokens for one AIR-L block body `forms`, tracking path-sensitive per-callee call ordinals in `ccnt`
%% (or `nil` if unreachable), boxed-f64 value IDs in `f64v`, `hclean`, per-phi clean epoch `pc`, and single-site map `us`.
% local
% -spec xav_t2_air_tok_body(any(), string(), integer(), any(), any(), any(), boolean(), any(), any()) -> any().
xav_t2_air_tok_body(Forms, Bnm, Si, Acc, Ccnt, F64v, Hclean, Pc, Us) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> [Acc, Ccnt, F64v, Hclean];
        false ->
            F = al_car(Forms),
            IsEq = ((is_list(F) andalso F =/= []) andalso
                (xav_air_id(al_car(F)) =:= "=") andalso
                (xav_list_len(F) >= 3) andalso
                al_pairp(al_nth(1, F)) andalso
                (not al_pairp(al_car(al_nth(1, F))))),
            case (not al_truthy(IsEq)) of
                true ->
                    Fop = case (is_list(F) andalso F =/= []) of
                        true -> xav_air_id(al_car(F));
                        false -> ""
                    end,
                    Hw = case is_list(Fop) of true -> xav_t2_air_heap_write_p(Fop, F); false -> nil end,
                    Hc1 = case al_truthy(Hw) of
                        true -> nil;
                        false -> Hclean
                    end,
                    Pc1 = case al_truthy(Hw) of
                        true -> #{};
                        false -> Pc
                    end,
                    Cn0 = case (((Fop =:= "call") orelse (Fop =:= "call.dir") orelse (Fop =:= "l.call.dir")) andalso
                        (xav_list_len(F) >= 2)) of
                        true -> xav_t2_air_call_name(al_nth(1, F));
                        false -> nil
                    end,
                    Cc1 = case ((not (Ccnt =:= nil orelse Ccnt =:= [])) andalso is_list(Cn0) andalso (al_len(Cn0) > 0)) of
                        true ->
                            K = case maps:is_key(Cn0, Ccnt) of
                                true -> maps:get(Cn0, Ccnt, nil);
                                false -> 0
                            end,
                            al_put(Ccnt, Cn0, case al_truthy(fixnump(K)) of
    true -> al_wrap((K + 1));
    false -> "?"
end);
                        false -> Ccnt
                    end,
                    Us1 = case (is_list(Cn0) andalso (al_len(Cn0) > 0)) of
                        true ->
                            Sid = (Bnm ++ ":" ++ al_str(Si)),
                            Pv = al_map_get_or(Us, Cn0, nil),
                            al_put(Us, Cn0, case (Pv =:= nil orelse Pv =:= []) of
    true -> Sid;
    false -> case (Pv =:= Sid) of
        true -> Sid;
        false -> "!"
    end
end);
                        false -> Us
                    end,
                    xav_t2_air_tok_body(al_cdr(Forms), Bnm, al_wrap((Si + 1)), Acc, Cc1, F64v, Hc1, Pc1, Us1);
                false ->
                    Vid = xav_air_id(al_car(al_nth(1, F))),
                    Rhs = al_nth(2, F),
                    Op = case (is_list(Rhs) andalso Rhs =/= []) of
                        true -> xav_air_id(al_car(Rhs));
                        false -> ""
                    end,
                    N = case (is_list(Rhs) andalso Rhs =/= []) of
                        true -> xav_list_len(Rhs);
                        false -> 0
                    end,
                    Hw_1 = case is_list(Op) of true -> xav_t2_air_heap_write_p(Op, Rhs); false -> nil end,
                    Hc1_1 = case al_truthy(Hw_1) of
                        true -> nil;
                        false -> Hclean
                    end,
                    Pc1_1 = case al_truthy(Hw_1) of
                        true -> #{};
                        false -> Pc
                    end,
                    IsF64b = case (Op =:= "h.f64.box") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case xav_t2_has_f64_kind_p(al_cdr(al_cdr(F))) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    (((Op =:= "l.copy") orelse (Op =:= "h.refine")) andalso
                                        (N >= 2) andalso
                                        (not al_pairp(al_nth(1, Rhs))) andalso
                                        maps:is_key(xav_air_id(al_nth(1, Rhs)), F64v))
                            end
                    end,
                    F64v1 = case al_truthy(IsF64b) of
                        true -> al_put(F64v, Vid, true);
                        false -> F64v
                    end,
                    case (((Op =:= "call") orelse (Op =:= "call.dir") orelse (Op =:= "l.call.dir")) andalso (N >= 2)) of
                        true ->
                            Cname = xav_t2_air_call_name(al_nth(1, Rhs)),
                            Sid_1 = (Bnm ++ ":" ++ al_str(Si)),
                            Pv_1 = case (is_list(Cname) andalso (al_len(Cname) > 0)) of
                                true -> al_map_get_or(Us, Cname, nil);
                                false -> nil
                            end,
                            Nu = case (Pv_1 =:= nil orelse Pv_1 =:= []) of
                                true -> Sid_1;
                                false -> case (Pv_1 =:= Sid_1) of
                                    true -> Sid_1;
                                    false -> "!"
                                end
                            end,
                            Us1_1 = case (is_list(Cname) andalso (al_len(Cname) > 0)) of
                                true -> al_put(Us, Cname, Nu);
                                false -> Us
                            end,
                            case (is_list(Cname) andalso (al_len(Cname) > 0) andalso (not (Ccnt =:= nil orelse Ccnt =:= []))) of
                                true ->
                                    K_1 = case maps:is_key(Cname, Ccnt) of
                                        true -> maps:get(Cname, Ccnt, nil);
                                        false -> 0
                                    end,
                                    case al_truthy(fixnump(K_1)) of
                                        true ->
                                            Tok = ("call:" ++ Cname ++ "#" ++ al_str(K_1)),
                                            xav_t2_air_tok_body(
                                                al_cdr(Forms),
                                                Bnm,
                                                al_wrap((Si + 1)),
                                                al_put(Acc, Vid, Tok),
                                                al_put(Ccnt, Cname, al_wrap((K_1 + 1))),
                                                F64v1,
                                                nil,
                                                #{},
                                                Us1_1
                                            );
                                        false ->
                                            Acc1 = case (Nu =:= Sid_1) of
                                                true -> al_put(Acc, Vid, ("call:" ++ Cname ++ "#0"));
                                                false -> Acc
                                            end,
                                            xav_t2_air_tok_body(
                                                al_cdr(Forms),
                                                Bnm,
                                                al_wrap((Si + 1)),
                                                Acc1,
                                                al_put(Ccnt, Cname, "?"),
                                                F64v1,
                                                nil,
                                                #{},
                                                Us1_1
                                            )
                                    end;
                                false -> xav_t2_air_tok_body(al_cdr(Forms), Bnm, al_wrap((Si + 1)), Acc, Ccnt, F64v1, nil, #{}, Us1_1)
                            end;
                        false ->
                            Tok_1 = case ((Op =:= "l.bitcast") andalso (N >= 3)) of
                                true -> xav_t2_air_op_tok(al_nth(2, Rhs), Acc);
                                false -> case (((Op =:= "l.const.i64") orelse (Op =:= "l.const") orelse (Op =:= "l.const.f64")) andalso
                                    (N >= 2) andalso
                                    al_pairp(al_nth(1, Rhs)) andalso
                                    (xav_air_id(al_car(al_nth(1, Rhs))) =:= "i") andalso
                                    is_number(al_nth(1, al_nth(1, Rhs)))) of
                                    true -> ("imm:" ++ al_str(al_nth(1, al_nth(1, Rhs))));
                                    false -> case ((Op =:= "h.const") andalso
                                        (N >= 2) andalso
                                        al_pairp(al_nth(1, Rhs)) andalso
                                        (xav_air_id(al_car(al_nth(1, Rhs))) =:= "i") andalso
                                        al_truthy(fixnump(al_nth(1, al_nth(1, Rhs))))) of
                                        true -> ("imm:" ++ al_str(al_wrap((al_nth(1, al_nth(1, Rhs)) bsl 3))));
                                        false -> case (((Op =:= "l.copy") orelse
                                                (Op =:= "h.refine") orelse
                                                (Op =:= "l.bits.f64") orelse
                                                (Op =:= "l.f64.bits")) andalso
                                            (N >= 2)) of
                                            true -> xav_t2_air_op_tok(al_nth(1, Rhs), Acc);
                                            false -> case (((Op =:= "l.fadd") orelse
                                                    (Op =:= "l.fsub") orelse
                                                    (Op =:= "l.fmul") orelse
                                                    (Op =:= "l.fdiv") orelse
                                                    (Op =:= "l.fmin") orelse
                                                    (Op =:= "l.fmax")) andalso
                                                (N >= 3)) of
                                                true -> Ta = xav_t2_air_op_tok(al_nth(1, Rhs), Acc),
                                                Tb = xav_t2_air_op_tok(al_nth(2, Rhs), Acc),
                                                case (is_list(Ta) andalso is_list(Tb)) of
                                                    true -> xav_t2_bin_tok(al_sub(Op, 2, al_len(Op)), Ta, Tb);
                                                    false -> nil
                                                end;
                                                false -> case ((Op =:= "l.fneg") andalso (N >= 2)) of
                                                    true -> Ta_1 = xav_t2_air_op_tok(al_nth(1, Rhs), Acc),
                                                    case is_list(Ta_1) of
                                                        true -> ("(fneg " ++ Ta_1 ++ ")");
                                                        false -> nil
                                                    end;
                                                    false -> case (((Op =:= "l.fsqrt") orelse
                                                            (Op =:= "l.ffloor") orelse
                                                            (Op =:= "l.fceil") orelse
                                                            (Op =:= "l.ftrunc")) andalso
                                                        (N >= 2)) of
                                                        true -> Ta_2 = xav_t2_air_op_tok(al_nth(1, Rhs), Acc),
                                                        Tag = case (Op =:= "l.fsqrt") of
                                                            true -> "(fsqrt ";
                                                            false -> case (Op =:= "l.ffloor") of
                                                                true -> "(ffloor ";
                                                                false -> case (Op =:= "l.fceil") of
                                                                    true -> "(fceil ";
                                                                    false -> "(ftrunc "
                                                                end
                                                            end
                                                        end,
                                                        case is_list(Ta_2) of
                                                            true -> (Tag ++ Ta_2 ++ ")");
                                                            false -> nil
                                                        end;
                                                        false -> case (((Op =:= "l.cvt.f64.i64") orelse (Op =:= "l.i64.to.f64")) andalso (N >= 2)) of
                                                            true -> Ta_3 = xav_t2_air_op_tok(al_nth(1, Rhs), Acc),
                                                            case is_list(Ta_3) of
                                                                true -> ("(i2f " ++ Ta_3 ++ ")");
                                                                false -> nil
                                                            end;
                                                            false -> case (Op =:= "l.clo.self") of
                                                                true -> "clo:self";
                                                                false -> case ((Op =:= "h.f64.unbox") andalso (N >= 2)) of
                                                                    true -> Ta_4 = xav_t2_air_op_tok(al_nth(1, Rhs), Acc),
                                                                    case is_list(Ta_4) of
                                                                        true -> ("(load " ++ Ta_4 ++ " 3)");
                                                                        false -> nil
                                                                    end;
                                                                    false -> case ((Op =:= "call.rt") andalso
                                                                        (N >= 3) andalso
                                                                        (xav_t2_air_call_name(al_nth(1, Rhs)) =:= "rt_f64_unbox")) of
                                                                        true -> Ta_5 = xav_t2_air_op_tok(al_nth(2, Rhs), Acc),
                                                                        case is_list(Ta_5) of
                                                                            true -> ("(load " ++ Ta_5 ++ " 3)");
                                                                            false -> nil
                                                                        end;
                                                                        false -> case ((Op =:= "l.load") andalso
                                                                            (N >= 4) andalso
                                                                            al_pairp(al_nth(3, Rhs)) andalso
                                                                            (xav_air_id(al_car(al_nth(3, Rhs))) =:= "i") andalso
                                                                            al_truthy(fixnump(al_nth(1, al_nth(3, Rhs))))) of
                                                                            true -> Ta_6 = xav_t2_air_op_tok(al_nth(2, Rhs), Acc),
                                                                            case (is_list(Ta_6) andalso
                                                                                (al_truthy(Hclean) orelse
                                                                                    al_truthy(xav_t2_air_f64_unbox_load_p(Rhs, F64v1)) orelse
                                                                                    maps:is_key(Ta_6, Pc))) of
                                                                                true -> ("(load " ++ Ta_6 ++ " " ++ al_str(al_nth(1, al_nth(3, Rhs))) ++ ")");
                                                                                false -> nil
                                                                            end;
                                                                            false -> case (((Op =:= "l.cvt.f64.f32") orelse (Op =:= "l.f32.to.f64")) andalso (N >= 2)) of
                                                                                true -> Ta_7 = xav_t2_air_op_tok(al_nth(1, Rhs), Acc),
                                                                                case is_list(Ta_7) of
                                                                                    true -> ("(f32tof64 " ++ Ta_7 ++ ")");
                                                                                    false -> nil
                                                                                end;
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
                            end,
                            xav_t2_air_tok_body(
                                al_cdr(Forms),
                                Bnm,
                                al_wrap((Si + 1)),
                                case is_list(Tok_1) of
                                    true -> al_put(Acc, Vid, Tok_1);
                                    false -> Acc
                                end,
                                Ccnt,
                                F64v1,
                                Hc1_1,
                                Pc1_1,
                                Us
                            )
                    end
            end
    end.

%% Parse `(rodata (LBL BITS) ...)` rows into a `lbl -> str(bits)` map.
% local
xav_t2_parse_rodata_rows(Rows, Acc) ->
    case (not (is_list(Rows) andalso Rows =/= [])) of
        true -> Acc;
        false ->
            R = al_car(Rows),
            xav_t2_parse_rodata_rows(
                al_cdr(Rows),
                case ((is_list(R) andalso R =/= []) andalso
                    (xav_list_len(R) =:= 2) andalso
                    is_list(al_nth(0, R)) andalso
                    is_number(al_nth(1, R))) of
                    true -> al_put(Acc, al_nth(0, R), al_str(al_nth(1, R)));
                    false -> Acc
                end
            )
    end.

%% Extract optional `lbl -> str(bits)` rodata constant pool map from `(ev 1 ... (rodata ...) ...)`.
% local
xav_t2_rodata_map(Ev) ->
    Ro = xav_t2_find_ev_sec(Ev, "rodata"),
    case (is_list(Ro) andalso Ro =/= []) of
        true -> xav_t2_parse_rodata_rows(al_cdr(Ro), #{});
        false -> #{}
    end.

%% True when observed MIR token `tok` exactly equals expected AIR-L token `exp-tok` (fail-closed, no wildcards).
% local
% -spec xav_t2_tok_match_p(any(), string()) -> boolean().
xav_t2_tok_match_p(Tok, ExpTok) ->
    (is_list(Tok) andalso (Tok =:= ExpTok)).

%% Invalidate every register in `[0, nreg)` whose bit is set in `mask` to fresh token `tok` under prefix `pfx`.
% local
% -spec xav_t2_inval_mask(integer(), integer(), integer(), string(), string(), any()) -> any().
xav_t2_inval_mask(Mask, R, Nreg, Pfx, Tok, Tmap) ->
    case ((Mask =:= 0) orelse (R >= Nreg)) of
        true -> Tmap;
        false -> case (not ((Mask band 1) =:= 0)) of
            true -> xav_t2_inval_mask(
                (Mask bsr 1),
                al_wrap((R + 1)),
                Nreg,
                Pfx,
                Tok,
                al_put(Tmap, (Pfx ++ al_str(R)), Tok)
            );
            false -> xav_t2_inval_mask((Mask bsr 1), al_wrap((R + 1)), Nreg, Pfx, Tok, Tmap)
        end
    end.

%% True when x86-64 MIR opcode `op` writes neither GPRs nor XMMs (stores, branches, compares, fences, nops).
% local
% -spec xav_t2_x64_nowrite_op_p(any()) -> boolean().
xav_t2_x64_nowrite_op_p(Op) ->
    case al_truthy(fixnump(Op)) of
        true ->
            case Op of
                AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 3; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 9; AlCase_1 =:= 10; AlCase_1 =:= 13; AlCase_1 =:= 17; AlCase_1 =:= 18; AlCase_1 =:= 20; AlCase_1 =:= 21; AlCase_1 =:= 22; AlCase_1 =:= 28; AlCase_1 =:= 39; AlCase_1 =:= 41; AlCase_1 =:= 43; AlCase_1 =:= 45; AlCase_1 =:= 46; AlCase_1 =:= 47; AlCase_1 =:= 48; AlCase_1 =:= 49; AlCase_1 =:= 50; AlCase_1 =:= 51; AlCase_1 =:= 59; AlCase_1 =:= 60; AlCase_1 =:= 71; AlCase_1 =:= 75; AlCase_1 =:= 91; AlCase_1 =:= 96; AlCase_1 =:= 98; AlCase_1 =:= 105; AlCase_1 =:= 107; AlCase_1 =:= 115; AlCase_1 =:= 122; AlCase_1 =:= 128; AlCase_1 =:= 136; AlCase_1 =:= 142; AlCase_1 =:= 144; AlCase_1 =:= 150; AlCase_1 =:= 151; AlCase_1 =:= 178; AlCase_1 =:= 186; AlCase_1 =:= 188; AlCase_1 =:= 190; AlCase_1 =:= 191; AlCase_1 =:= 211; AlCase_1 =:= 248; AlCase_1 =:= 267 -> true;
                _ -> nil
            end;
        false -> nil
    end.

%% Fallback x86-64 token invalidation using exact `xav-amir-rw-masks` (fails closed on unknown opcodes by invalidating
%% both `g:dst` and `f:dst`).
% local
% -spec xav_t2_step_tok_x64_default(any(), integer(), any()) -> any().
xav_t2_step_tok_x64_default(Ins, Idx, Tmap) ->
    {values, _Rm, Wm, _Xr, Xw} = xav_amir_rw_masks(Ins),
    Tok = ("inst:" ++ al_str(Idx)),
    case ((not (Wm =:= 0)) orelse (not (Xw =:= 0))) of
        true -> xav_t2_inval_mask(Xw, 0, 16, "f:", Tok, xav_t2_inval_mask(Wm, 0, 16, "g:", Tok, Tmap));
        false -> case ((not al_truthy(xav_t2_x64_nowrite_op_p(al_car(Ins)))) andalso
            (xav_list_len(Ins) >= 2) andalso
            al_truthy(fixnump(al_nth(1, Ins)))) of
            true -> D = al_str(al_nth(1, Ins)),
            al_put(al_put(Tmap, ("g:" ++ D), Tok), ("f:" ++ D), Tok);
            false -> Tmap
        end
    end.

%% Resolve x86-64 base register `base` (`5`=rbp, `4`=rsp via `"sp"`, or `g:base` `"fp:D"`) to its fp-relative offset,
%% or `nil` when unknown.
% local
% -spec xav_t2_x64_base_fp_off(integer(), any()) -> any().
xav_t2_x64_base_fp_off(Base, Tmap) ->
    case (Base =:= 5) of
        true -> 0;
        false -> case (Base =:= 4) of
            true -> case maps:is_key("sp", Tmap) of
                true -> xav_t2_parse_fp_off(maps:get("sp", Tmap, nil));
                false -> nil
            end;
            false -> Bk = ("g:" ++ al_str(Base)),
            case maps:is_key(Bk, Tmap) of
                true -> xav_t2_parse_fp_off(maps:get(Bk, Tmap, nil));
                false -> nil
            end
        end
    end.

%% True when `tok` provably names a heap/rodata object disjoint from the current stack frame (`param:*`, `call:*`,
%% `rtcall:*`, `(load ...)`, `rodata:*`, or `clo:self`).
% local
% -spec xav_t2_heap_base_tok_p(any()) -> boolean().
xav_t2_heap_base_tok_p(Tok) ->
    case is_list(Tok) of
        true ->
            case xav_str_starts_with_p(Tok, "param:") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xav_str_starts_with_p(Tok, "call:") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xav_str_starts_with_p(Tok, "rtcall:") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case xav_str_starts_with_p(Tok, "(load ") of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case xav_str_starts_with_p(Tok, "(phi ") of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    case xav_str_starts_with_p(Tok, "rodata:") of
                                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                        _ ->
                                                            (Tok =:= "clo:self")
                                                    end
                                            end
                                    end
                            end
                    end
            end;
        false -> nil
    end.

%% True when `tok` is a fresh in-function runtime `rtcall:rt_alloc*#k` box-initialization base token.
% local
% -spec xav_t2_fresh_alloc_tok_p(any()) -> boolean().
xav_t2_fresh_alloc_tok_p(Tok) ->
    case is_list(Tok) of true -> xav_str_starts_with_p(Tok, "rtcall:rt_alloc"); false -> nil end.

%% Parse `"tc:off:DISP"` token into integer `DISP`, or return `nil`.
% local
xav_t2_parse_tc_off(Tok) ->
    case (is_list(Tok) andalso (al_len(Tok) > 7) andalso al_truthy(string_eq_at(Tok, 0, "tc:off:"))) of
        true -> al_int(al_sub(Tok, 7, al_len(Tok)));
        false -> nil
    end.

%% Parse `"imm:N"` token into bounded fixnum `N` (`|N| <= 1<<30`) for pointer arithmetic, or return `nil`.
% local
xav_t2_parse_imm_fx(Tok) ->
    case (is_list(Tok) andalso (al_len(Tok) > 4) andalso al_truthy(string_eq_at(Tok, 0, "imm:"))) of
        true ->
            V = al_int(al_sub(Tok, 4, al_len(Tok))),
            case (al_truthy(fixnump(V)) andalso (V >= -1073741824) andalso (V =< 1073741824)) of
                true -> V;
                false -> nil
            end;
        false -> nil
    end.

%% Advance a TC catch-stack (`"tc:catch"`) or TC offset (`"tc:off:D"`) token by `delta`, promoting offsets `>= 8704`
%% into `"tc:catch"`, or return `nil`.
% local
% -spec xav_t2_tc_add(any(), integer()) -> any().
xav_t2_tc_add(Tok, Delta) ->
    case ((Tok =:= "tc:catch") andalso (Delta >= 0)) of
        true -> "tc:catch";
        false -> D = xav_t2_parse_tc_off(Tok),
        case (not al_truthy(fixnump(D))) of
            true -> nil;
            false ->
                No = al_wrap((D + Delta)),
                case (No >= 8704) of
                    true -> "tc:catch";
                    false -> case (No >= 0) of
                        true -> ("tc:off:" ++ al_str(No));
                        false -> nil
                    end
                end
        end
    end.

%% Step x86-64 `add`/`sub reg, imm` (`11`/`12`): track `rsp` fp-offset, carry `fp:D±imm` on frame-derived GPRs,
%% advance `tc:off:D`/`tc:catch`, and drop frame spills on `rbp` writes.
% local
% -spec xav_t2_x64_step_addsub(integer(), integer(), integer(), integer(), any()) -> any().
xav_t2_x64_step_addsub(Op, Dst, Imm, Idx, Tmap) ->
    Delta = case (Op =:= 12) of
        true -> al_wrap((0 - Imm));
        false -> Imm
    end,
    case (Dst =:= 4) of
        true -> So = case maps:is_key("sp", Tmap) of
            true -> xav_t2_parse_fp_off(maps:get("sp", Tmap, nil));
            false -> nil
        end,
        case al_truthy(fixnump(So)) of
            true -> al_put(Tmap, "sp", ("fp:" ++ al_str(al_wrap((So + Delta)))));
            false -> Tmap
        end;
        false -> case (Dst =:= 5) of
            true -> xav_t2_drop_all_mem(
                maps:keys(Tmap),
                maps:remove("sp", al_put(Tmap, "g:5", ("inst:" ++ al_str(Idx))))
            );
            false -> Dk = ("g:" ++ al_str(Dst)),
            Cur = al_map_get_or(Tmap, Dk, nil),
            Boff = xav_t2_parse_fp_off(Cur),
            Tc1 = xav_t2_tc_add(Cur, Delta),
            case al_truthy(fixnump(Boff)) of
                true -> al_put(Tmap, Dk, ("fp:" ++ al_str(al_wrap((Boff + Delta)))));
                false -> case is_list(Tc1) of
                    true -> al_put(Tmap, Dk, Tc1);
                    false -> al_put(Tmap, Dk, ("inst:" ++ al_str(Idx)))
                end
            end
        end
    end.

%% Step x86-64 memory store `ins` classified by `xav-amir-mem-info`: preserve `m:*` ONLY on proven frame offsets
%% (invalidating overlaps & recording 8-byte `mov`/`movsd`), proven TC catch-stack slots (`"tc:catch"`), or provably
%% heap bases (`xav-t2-heap-base-tok-p`, clearing `"hclean"`); any unknown/SIB/non-heap base drops ALL `m:*` & `hclean`.
% local
% -spec xav_t2_step_store_x64(any(), integer(), integer(), integer(), integer(), integer(), any()) -> any().
xav_t2_step_store_x64(Ins, Idx, Mkind, Base, Disp, Width, Tmap) ->
    Op = al_car(Ins),
    Boff = case (Mkind =:= 7) of
        true -> nil;
        false -> xav_t2_x64_base_fp_off(Base, Tmap)
    end,
    Bt = case (Mkind =:= 7) of
        true -> nil;
        false -> al_map_get_or(Tmap, ("g:" ++ al_str(Base)), nil)
    end,
    T1 = case (Bt =:= "tc:catch") of
        true -> xav_t2_drop_all_tc(maps:keys(Tmap), Tmap);
        false -> case al_truthy(fixnump(Boff)) of
            true -> Lo = al_wrap((Boff + Disp)),
            Hi = al_wrap((Lo + case (Width > 0) of
    true -> Width;
    false -> 8
end)),
            Td = xav_t2_drop_mem_overlap(maps:keys(Tmap), Lo, Hi, Tmap),
            case ((Op =:= 3) andalso
                (Width =:= 8) andalso
                (xav_list_len(Ins) >= 4) andalso
                al_truthy(fixnump(al_nth(3, Ins)))) of
                true -> Sk = ("g:" ++ al_str(al_nth(3, Ins))),
                al_put(Td, ("m:" ++ al_str(Lo)), case maps:is_key(Sk, Tmap) of
    true -> maps:get(Sk, Tmap, nil);
    false -> ("inst:" ++ al_str(Idx))
end);
                false -> case ((Op =:= 96) andalso
                    (Width =:= 8) andalso
                    (xav_list_len(Ins) >= 4) andalso
                    al_truthy(fixnump(al_nth(3, Ins)))) of
                    true -> Sk_1 = ("f:" ++ al_str(al_nth(3, Ins))),
                    al_put(Td, ("m:" ++ al_str(Lo)), case maps:is_key(Sk_1, Tmap) of
    true -> maps:get(Sk_1, Tmap, nil);
    false -> ("inst:" ++ al_str(Idx))
end);
                    false -> case ((Op =:= 142) andalso
                        (Width =:= 8) andalso
                        (xav_list_len(Ins) >= 4) andalso
                        al_truthy(fixnump(al_nth(3, Ins))) andalso
                        (al_nth(3, Ins) >= -2147483648) andalso
                        (al_nth(3, Ins) =< 2147483647)) of
                        true -> al_put(Td, ("m:" ++ al_str(Lo)), ("imm:" ++ al_str(al_nth(3, Ins))));
                        false -> Td
                    end
                end
            end;
            false -> case ((not (Mkind =:= 7)) andalso ((Base =:= 4) orelse (Base =:= 5))) of
                true -> xav_t2_drop_all_mem(maps:keys(Tmap), Tmap);
                false -> case ((not (Mkind =:= 7)) andalso al_truthy(xav_t2_heap_base_tok_p(Bt))) of
                    true -> T0 = xav_t2_drop_hclean(Tmap),
                    Ov = ((Width =< 0) orelse ((Disp < 11) andalso (3 < al_wrap((Disp + Width))))),
                    case (al_truthy(Ov) andalso (not al_truthy(xav_t2_fresh_alloc_tok_p(Bt)))) of
                        true -> maps:remove("f64clean", T0);
                        false -> T0
                    end;
                    false -> xav_t2_drop_all_mem(maps:keys(Tmap), maps:remove("f64clean", xav_t2_drop_hclean(Tmap)))
                end
            end
        end
    end,
    case (Mkind =:= 4) of
        true -> xav_t2_step_tok_x64_default(Ins, Idx, T1);
        false -> T1
    end.

%% Advance value-token map `tmap` across one x86-64 MIR instruction `ins` at `idx` using exact opcode semantics from
%% `xa_irv_mir.aln` / `xa_irv_dataflow.aln`, rodata map `rmap`, proven frame `pro-sp`, and `lbl-to-air`.
% local
% -spec xav_t2_step_tok_x64(any(), integer(), any(), any(), any(), any()) -> any().
xav_t2_step_tok_x64(Ins, Idx, Rmap, ProSp, LblToAir, Tmap) ->
    case (not (is_list(Ins) andalso Ins =/= [])) of
        true -> Tmap;
        false ->
            Op = al_car(Ins),
            case (Op =:= 0) of
                true -> Tmap;
                false -> case ((Op =:= 9) orelse (Op =:= 59)) of
                    true -> Tgt = case ((Op =:= 9) andalso al_pairp(al_cdr(Ins)) andalso is_list(al_nth(1, Ins))) of
                        true -> al_nth(1, Ins);
                        false -> nil
                    end,
                    xav_t2_step_call_tok("x64", Tgt, LblToAir, Idx, Tmap);
                    false -> case (((Op =:= 71) orelse (Op =:= 150)) andalso
                        (xav_list_len(Ins) >= 3) andalso
                        al_truthy(fixnump(al_nth(1, Ins)))) of
                        true -> xav_t2_drop_tc_overlap(maps:keys(Tmap), al_nth(1, Ins), al_wrap((al_nth(1, Ins) + 8)), Tmap);
                        false -> case (Ins =:= [1, 5, 4]) of
                            true -> al_put(al_put(Tmap, "sp", "fp:0"), "g:5", "fp:0");
                            false -> case ((Op =:= 1) andalso
                                (xav_list_len(Ins) >= 3) andalso
                                (al_nth(1, Ins) =:= 4) andalso
                                al_truthy(fixnump(al_nth(2, Ins)))) of
                                true -> Boff = xav_t2_x64_base_fp_off(al_nth(2, Ins), Tmap),
                                case al_truthy(fixnump(Boff)) of
                                    true -> al_put(Tmap, "sp", ("fp:" ++ al_str(Boff)));
                                    false -> maps:remove("sp", Tmap)
                                end;
                                false -> case ((Op =:= 1) andalso (xav_list_len(Ins) >= 3) andalso (al_nth(1, Ins) =:= 5)) of
                                    true -> xav_t2_drop_all_mem(
                                        maps:keys(Tmap),
                                        maps:remove("sp", al_put(Tmap, "g:5", ("inst:" ++ al_str(Idx))))
                                    );
                                    false -> case (((Op =:= 12) orelse (Op =:= 11)) andalso
                                        (xav_list_len(Ins) >= 3) andalso
                                        al_truthy(fixnump(al_nth(1, Ins))) andalso
                                        al_truthy(fixnump(al_nth(2, Ins)))) of
                                        true -> xav_t2_x64_step_addsub(Op, al_nth(1, Ins), al_nth(2, Ins), Idx, Tmap);
                                        false -> case ((Op =:= 18) orelse (Op =:= 20)) of
                                            true -> So = case maps:is_key("sp", Tmap) of
                                                true -> xav_t2_parse_fp_off(maps:get("sp", Tmap, nil));
                                                false -> nil
                                            end,
                                            case al_truthy(fixnump(So)) of
                                                true ->
                                                    Ns = al_wrap((So - 8)),
                                                    al_put(xav_t2_drop_mem_overlap(maps:keys(Tmap), Ns, So, Tmap), "sp", ("fp:" ++ al_str(Ns)));
                                                false -> xav_t2_drop_all_mem(maps:keys(Tmap), Tmap)
                                            end;
                                            false -> case ((Op =:= 19) andalso (xav_list_len(Ins) >= 2) andalso al_truthy(fixnump(al_nth(1, Ins)))) of
                                                true -> Dst = al_nth(1, Ins),
                                                So_1 = case maps:is_key("sp", Tmap) of
                                                    true -> xav_t2_parse_fp_off(maps:get("sp", Tmap, nil));
                                                    false -> nil
                                                end,
                                                T1 = case (Dst =:= 5) of
                                                    true -> xav_t2_drop_all_mem(maps:keys(Tmap), maps:remove("sp", Tmap));
                                                    false -> case al_truthy(fixnump(So_1)) of
                                                        true -> al_put(Tmap, "sp", ("fp:" ++ al_str(al_wrap((So_1 + 8)))));
                                                        false -> Tmap
                                                    end
                                                end,
                                                al_put(T1, ("g:" ++ al_str(Dst)), ("inst:" ++ al_str(Idx)));
                                                false -> case ((Op =:= 54) orelse (Op =:= 55) orelse (Op =:= 243) orelse (Op =:= 244)) of
                                                    true -> xav_t2_step_tok_x64_default(
                                                        Ins,
                                                        Idx,
                                                        xav_t2_drop_all_mem(maps:keys(Tmap), maps:remove("f64clean", xav_t2_drop_hclean(Tmap)))
                                                    );
                                                    false -> case ((Op =:= 4) andalso
                                                        (xav_list_len(Ins) >= 3) andalso
                                                        al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                        is_number(al_nth(2, Ins))) of
                                                        true -> al_put(Tmap, ("g:" ++ al_str(al_nth(1, Ins))), ("imm:" ++ al_str(al_nth(2, Ins))));
                                                        false -> case (((Op =:= 24) orelse (Op =:= 27) orelse (Op =:= 163)) andalso
                                                            (xav_list_len(Ins) >= 3) andalso
                                                            al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                            (al_nth(1, Ins) =:= al_nth(2, Ins))) of
                                                            true -> al_put(Tmap, ("g:" ++ al_str(al_nth(1, Ins))), "imm:0");
                                                            false -> case ((Op =:= 168) andalso
                                                                (xav_list_len(Ins) >= 3) andalso
                                                                al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                                (al_nth(1, Ins) =:= al_nth(2, Ins))) of
                                                                true -> al_put(Tmap, ("f:" ++ al_str(al_nth(1, Ins))), "imm:0");
                                                                false -> case ((Op =:= 113) andalso
                                                                    (xav_list_len(Ins) >= 4) andalso
                                                                    al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                                    (al_nth(2, Ins) =:= al_nth(3, Ins))) of
                                                                    true -> al_put(Tmap, ("f:" ++ al_str(al_nth(1, Ins))), "imm:0");
                                                                    false -> case ((Op =:= 180) andalso (xav_list_len(Ins) >= 3) andalso al_truthy(fixnump(al_nth(1, Ins)))) of
                                                                        true -> Lbl = xav_t2_lbl_str(al_nth(2, Ins)),
                                                                        al_put(Tmap, ("f:" ++ al_str(al_nth(1, Ins))), case maps:is_key(Lbl, Rmap) of
    true -> ("imm:" ++ maps:get(Lbl, Rmap, nil));
    false -> ("rodata:" ++ Lbl)
end);
                                                                        false -> case ((Op =:= 14) andalso
                                                                            (xav_list_len(Ins) >= 4) andalso
                                                                            al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                                            al_truthy(fixnump(al_nth(2, Ins))) andalso
                                                                            al_truthy(fixnump(al_nth(3, Ins)))) of
                                                                            true -> Boff_1 = xav_t2_x64_base_fp_off(al_nth(2, Ins), Tmap),
                                                                            Tc1 = xav_t2_tc_add(al_map_get_or(Tmap, ("g:" ++ al_str(al_nth(2, Ins))), nil), al_nth(3, Ins)),
                                                                            al_put(Tmap, ("g:" ++ al_str(al_nth(1, Ins))), case al_truthy(fixnump(Boff_1)) of
    true -> ("fp:" ++ al_str(al_wrap((Boff_1 + al_nth(3, Ins)))));
    false -> case is_list(Tc1) of
        true -> Tc1;
        false -> ("inst:" ++ al_str(Idx))
    end
end);
                                                                            false -> case ((Op =:= 1) andalso
                                                                                (xav_list_len(Ins) >= 3) andalso
                                                                                al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                                                al_truthy(fixnump(al_nth(2, Ins)))) of
                                                                                true -> Sr = al_nth(2, Ins),
                                                                                Dk = ("g:" ++ al_str(al_nth(1, Ins))),
                                                                                case (Sr =:= 5) of
                                                                                    true -> al_put(Tmap, Dk, "fp:0");
                                                                                    false -> case (Sr =:= 4) of
                                                                                        true -> al_put(Tmap, Dk, case maps:is_key("sp", Tmap) of
    true -> maps:get("sp", Tmap, nil);
    false -> ("inst:" ++ al_str(Idx))
end);
                                                                                        false -> Sk = ("g:" ++ al_str(Sr)),
                                                                                        al_put(Tmap, Dk, case maps:is_key(Sk, Tmap) of
    true -> maps:get(Sk, Tmap, nil);
    false -> ("inst:" ++ al_str(Idx))
end)
                                                                                    end
                                                                                end;
                                                                                false -> case (((Op =:= 94) orelse (Op =:= 152)) andalso
                                                                                    (xav_list_len(Ins) >= 3) andalso
                                                                                    al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                                                    al_truthy(fixnump(al_nth(2, Ins)))) of
                                                                                    true -> Sk_1 = ("f:" ++ al_str(al_nth(2, Ins))),
                                                                                    Dk_1 = ("f:" ++ al_str(al_nth(1, Ins))),
                                                                                    al_put(Tmap, Dk_1, case maps:is_key(Sk_1, Tmap) of
    true -> maps:get(Sk_1, Tmap, nil);
    false -> ("inst:" ++ al_str(Idx))
end);
                                                                                    false -> case (al_truthy(fixnump(Op)) andalso
                                                                                        (((Op >= 86) andalso (Op =< 89)) orelse (Op =:= 184) orelse (Op =:= 185)) andalso
                                                                                        (xav_list_len(Ins) >= 3) andalso
                                                                                        al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                                                        al_truthy(fixnump(al_nth(2, Ins)))) of
                                                                                        true -> Dk_2 = ("f:" ++ al_str(al_nth(1, Ins))),
                                                                                        Sk_2 = ("f:" ++ al_str(al_nth(2, Ins))),
                                                                                        Ta = case maps:is_key(Dk_2, Tmap) of
                                                                                            true -> maps:get(Dk_2, Tmap, nil);
                                                                                            false -> nil
                                                                                        end,
                                                                                        Tb = case maps:is_key(Sk_2, Tmap) of
                                                                                            true -> maps:get(Sk_2, Tmap, nil);
                                                                                            false -> nil
                                                                                        end,
                                                                                        Bop = case (Op =:= 86) of
                                                                                            true -> "fadd";
                                                                                            false -> case (Op =:= 87) of
                                                                                                true -> "fsub";
                                                                                                false -> case (Op =:= 88) of
                                                                                                    true -> "fmul";
                                                                                                    false -> case (Op =:= 89) of
                                                                                                        true -> "fdiv";
                                                                                                        false -> case (Op =:= 184) of
                                                                                                            true -> "fmin";
                                                                                                            false -> "fmax"
                                                                                                        end
                                                                                                    end
                                                                                                end
                                                                                            end
                                                                                        end,
                                                                                        al_put(Tmap, Dk_2, case (is_list(Ta) andalso is_list(Tb)) of
    true -> xav_t2_bin_tok(Bop, Ta, Tb);
    false -> ("inst:" ++ al_str(Idx))
end);
                                                                                        false -> case (((Op =:= 90) orelse
                                                                                                ((Op =:= 262) andalso
                                                                                                    (xav_list_len(Ins) >= 4) andalso
                                                                                                    al_truthy(fixnump(al_nth(3, Ins))) andalso
                                                                                                    (al_nth(3, Ins) >= 9) andalso
                                                                                                    (al_nth(3, Ins) =< 11))) andalso
                                                                                            (xav_list_len(Ins) >= 3) andalso
                                                                                            al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                                                            al_truthy(fixnump(al_nth(2, Ins)))) of
                                                                                            true -> Dk_3 = ("f:" ++ al_str(al_nth(1, Ins))),
                                                                                            Sk_3 = ("f:" ++ al_str(al_nth(2, Ins))),
                                                                                            Ta_1 = case maps:is_key(Sk_3, Tmap) of
                                                                                                true -> maps:get(Sk_3, Tmap, nil);
                                                                                                false -> nil
                                                                                            end,
                                                                                            Tag = case (Op =:= 90) of
                                                                                                true -> "(fsqrt ";
                                                                                                false -> case (al_nth(3, Ins) =:= 9) of
                                                                                                    true -> "(ffloor ";
                                                                                                    false -> case (al_nth(3, Ins) =:= 10) of
                                                                                                        true -> "(fceil ";
                                                                                                        false -> "(ftrunc "
                                                                                                    end
                                                                                                end
                                                                                            end,
                                                                                            al_put(Tmap, Dk_3, case is_list(Ta_1) of
    true -> (Tag ++ Ta_1 ++ ")");
    false -> ("inst:" ++ al_str(Idx))
end);
                                                                                            false -> case (((Op =:= 92) orelse (Op =:= 116)) andalso
                                                                                                (xav_list_len(Ins) >= 3) andalso
                                                                                                al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                                                                al_truthy(fixnump(al_nth(2, Ins)))) of
                                                                                                true -> Dk_4 = ("f:" ++ al_str(al_nth(1, Ins))),
                                                                                                Sk_4 = (case (Op =:= 92) of
    true -> "g:";
    false -> "f:"
end ++ al_str(al_nth(2, Ins))),
                                                                                                Ta_2 = case maps:is_key(Sk_4, Tmap) of
                                                                                                    true -> maps:get(Sk_4, Tmap, nil);
                                                                                                    false -> nil
                                                                                                end,
                                                                                                Tag_1 = case (Op =:= 92) of
                                                                                                    true -> "(i2f ";
                                                                                                    false -> "(f32tof64 "
                                                                                                end,
                                                                                                al_put(Tmap, Dk_4, case is_list(Ta_2) of
    true -> (Tag_1 ++ Ta_2 ++ ")");
    false -> ("inst:" ++ al_str(Idx))
end);
                                                                                                false -> case (((Op =:= 79) orelse (Op =:= 259)) andalso
                                                                                                    (xav_list_len(Ins) >= 3) andalso
                                                                                                    al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                                                                    al_truthy(fixnump(al_nth(2, Ins)))) of
                                                                                                    true -> Sk_5 = ("g:" ++ al_str(al_nth(2, Ins))),
                                                                                                    Dk_5 = ("f:" ++ al_str(al_nth(1, Ins))),
                                                                                                    al_put(Tmap, Dk_5, case maps:is_key(Sk_5, Tmap) of
    true -> maps:get(Sk_5, Tmap, nil);
    false -> ("inst:" ++ al_str(Idx))
end);
                                                                                                    false -> case (((Op =:= 80) orelse (Op =:= 260)) andalso
                                                                                                        (xav_list_len(Ins) >= 3) andalso
                                                                                                        al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                                                                        al_truthy(fixnump(al_nth(2, Ins)))) of
                                                                                                        true -> Sk_6 = ("f:" ++ al_str(al_nth(2, Ins))),
                                                                                                        Dk_6 = ("g:" ++ al_str(al_nth(1, Ins))),
                                                                                                        al_put(Tmap, Dk_6, case maps:is_key(Sk_6, Tmap) of
    true -> maps:get(Sk_6, Tmap, nil);
    false -> ("inst:" ++ al_str(Idx))
end);
                                                                                                        false -> case ((Op =:= 70) andalso
                                                                                                            (xav_list_len(Ins) >= 3) andalso
                                                                                                            al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                                                                            al_truthy(fixnump(al_nth(2, Ins)))) of
                                                                                                            true -> Off = al_nth(2, Ins),
                                                                                                            Tk = ("tc:" ++ al_str(al_nth(2, Ins))),
                                                                                                            Dk_7 = ("g:" ++ al_str(al_nth(1, Ins))),
                                                                                                            al_put(Tmap, Dk_7, case maps:is_key(Tk, Tmap) of
    true -> maps:get(Tk, Tmap, nil);
    false -> case (Off =:= 208) of
        true -> "tc:catch";
        false -> case (Off =:= 0) of
            true -> "tc:off:0";
            false -> ("inst:" ++ al_str(Idx))
        end
    end
end);
                                                                                                            false -> case (((Op =:= 2) orelse (Op =:= 95)) andalso
                                                                                                                (xav_list_len(Ins) >= 4) andalso
                                                                                                                al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                                                                                al_truthy(fixnump(al_nth(2, Ins))) andalso
                                                                                                                al_truthy(fixnump(al_nth(3, Ins)))) of
                                                                                                                true -> Boff_2 = xav_t2_x64_base_fp_off(al_nth(2, Ins), Tmap),
                                                                                                                Bk = ("g:" ++ al_str(al_nth(2, Ins))),
                                                                                                                Bt = case maps:is_key(Bk, Tmap) of
                                                                                                                    true -> maps:get(Bk, Tmap, nil);
                                                                                                                    false -> nil
                                                                                                                end,
                                                                                                                Dk_8 = (case (Op =:= 95) of
    true -> "f:";
    false -> "g:"
end ++ al_str(al_nth(1, Ins))),
                                                                                                                case al_truthy(fixnump(Boff_2)) of
                                                                                                                    true -> Mk = ("m:" ++ al_str(al_wrap((Boff_2 + al_nth(3, Ins))))),
                                                                                                                    al_put(Tmap, Dk_8, case maps:is_key(Mk, Tmap) of
    true -> maps:get(Mk, Tmap, nil);
    false -> ("inst:" ++ al_str(Idx))
end);
                                                                                                                    false -> case (al_truthy(xav_t2_heap_base_tok_p(Bt)) andalso
                                                                                                                        (maps:is_key("hclean", Tmap) orelse
                                                                                                                            ((al_nth(3, Ins) =:= 3) andalso maps:is_key("f64clean", Tmap)) orelse
                                                                                                                            maps:is_key(("pc:" ++ Bt), Tmap))) of
                                                                                                                        true -> al_put(Tmap, Dk_8, ("(load " ++ Bt ++ " " ++ al_str(al_nth(3, Ins)) ++ ")"));
                                                                                                                        false -> al_put(Tmap, Dk_8, ("inst:" ++ al_str(Idx)))
                                                                                                                    end
                                                                                                                end;
                                                                                                                false -> {values, Mkind, Base, Disp, Width} = xav_amir_mem_info(Ins),
                                                                                                                case ((Mkind =:= 3) orelse (Mkind =:= 4) orelse (Mkind =:= 5) orelse (Mkind =:= 7)) of
                                                                                                                    true -> xav_t2_step_store_x64(Ins, Idx, Mkind, Base, Disp, Width, Tmap);
                                                                                                                    false -> xav_t2_step_tok_x64_default(Ins, Idx, Tmap)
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
            end
    end.

%% Power-of-two multiplier for AArch64 16-bit lane shift `sh` (`0..3` or `0/16/32/48`), or `0` if invalid.
% local
% -spec xav_t2_u16_mult(integer()) -> any().
xav_t2_u16_mult(Sh) ->
    case (Sh =:= 0) of
        true -> 1;
        false -> case ((Sh =:= 1) orelse (Sh =:= 16)) of
            true -> 65536;
            false -> case ((Sh =:= 2) orelse (Sh =:= 32)) of
                true -> 4294967296;
                false -> case ((Sh =:= 3) orelse (Sh =:= 48)) of
                    true -> 281474976710656;
                    false -> 0
                end
            end
        end
    end.

%% Shift unsigned 16-bit immediate `imm` left by `sh` (AArch64 hw `0..3` or bit-shift `0/16/32/48`) as full 64-bit integer.
% local
% -spec xav_t2_u16_shift(integer(), integer()) -> any().
xav_t2_u16_shift(Imm, Sh) ->
    ((Imm band 65535) * xav_t2_u16_mult(Sh)).

%% Replace the 16-bit lane at shift `sh` of unsigned 64-bit integer `ov` with `(imm & 0xffff)` (AArch64 `movk`).
% local
% -spec xav_t2_u16_insert(any(), integer(), integer()) -> any().
xav_t2_u16_insert(Ov, Imm, Sh) ->
    M = xav_t2_u16_mult(Sh),
    case (M =:= 0) of
        true -> nil;
        false ->
            OldLane = al_mod(al_div(Ov, M), 65536),
            ((Ov - (OldLane * M)) + ((Imm band 65535) * M))
    end.

%% Format unsigned 64-bit integer `u` as signed two's-complement decimal string matching AIR-L `(i N)`.
% local
% -spec xav_t2_u64_sstr(any()) -> string().
xav_t2_u64_sstr(U) ->
    al_str(case (U >= 9223372036854775808) of
    true -> (U - 18446744073709551616);
    false -> U
end).

%% True when AArch64 MIR opcode `op` writes no GPR/FP destination register (stores, branches, compares, barriers).
% local
% -spec xav_t2_a64_nowrite_op_p(any()) -> boolean().
xav_t2_a64_nowrite_op_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'str-x'; AlCase_1 =:= 'str-d'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'str-q'; AlCase_1 =:= 'stur-q'; AlCase_1 =:= 'stp-off'; AlCase_1 =:= 'stp-d-off'; AlCase_1 =:= 'stp-pre'; AlCase_1 =:= 'stp-q-off'; AlCase_1 =:= 'cmp-r'; AlCase_1 =:= 'cmp-i'; AlCase_1 =:= 'cmn-i'; AlCase_1 =:= 'tst-i'; AlCase_1 =:= 'tst-r'; AlCase_1 =:= 'fcmp-d'; AlCase_1 =:= 'fcmp-s'; AlCase_1 =:= b; AlCase_1 =:= bcond; AlCase_1 =:= cbz; AlCase_1 =:= cbnz; AlCase_1 =:= tbz; AlCase_1 =:= tbnz; AlCase_1 =:= ret; AlCase_1 =:= br; AlCase_1 =:= nop; AlCase_1 =:= dmb; AlCase_1 =:= dsb; AlCase_1 =:= isb; AlCase_1 =:= svc -> true;
        _ -> nil
    end.

%% Fallback AArch64 token invalidation: uses exact `xav-a64-fp-dest-mask` for all FP/SIMD ops (including `fsqrt-d`)
%% and invalidates `g:dst` for GPR-writing ops.
% local
% -spec xav_t2_step_tok_a64_default(any(), integer(), any()) -> any().
xav_t2_step_tok_a64_default(Ins, Idx, Tmap) ->
    Fm = xav_a64_fp_dest_mask(Ins),
    Tok = ("inst:" ++ al_str(Idx)),
    case (not (Fm =:= 0)) of
        true -> xav_t2_inval_mask(Fm, 0, 32, "f:", Tok, Tmap);
        false -> case ((not al_truthy(xav_t2_a64_nowrite_op_p(al_car(Ins)))) andalso
            (xav_list_len(Ins) >= 2) andalso
            al_truthy(fixnump(al_nth(1, Ins)))) of
            true -> al_put(Tmap, ("g:" ++ al_str(al_nth(1, Ins))), Tok);
            false -> Tmap
        end
    end.

%% Classify AArch64 fixed-offset store byte span `[lo, hi)` relative to `base`, returning `(values is-store base lo hi)`.
% local
% -spec xav_t2_a64_store_span(list()) -> {boolean(), integer(), integer(), integer()}.
xav_t2_a64_store_span(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'str-d' -> O = xav_i3(Ins),
        {values, true, xav_i2(Ins), O, al_wrap((O + 8))};
        AlCase_2 when AlCase_2 =:= 'stur-w'; AlCase_2 =:= 'str-w'; AlCase_2 =:= 'stur-s'; AlCase_2 =:= 'str-s' -> O_1 = xav_i3(Ins),
        {values, true, xav_i2(Ins), O_1, al_wrap((O_1 + 4))};
        AlCase_3 when AlCase_3 =:= 'stur-h'; AlCase_3 =:= 'str-h' -> O_2 = xav_i3(Ins),
        {values, true, xav_i2(Ins), O_2, al_wrap((O_2 + 2))};
        AlCase_4 when AlCase_4 =:= 'stur-b'; AlCase_4 =:= 'str-b' -> O_3 = xav_i3(Ins),
        {values, true, xav_i2(Ins), O_3, al_wrap((O_3 + 1))};
        AlCase_5 when AlCase_5 =:= 'stur-q'; AlCase_5 =:= 'str-q' -> O_4 = xav_i3(Ins),
        {values, true, xav_i2(Ins), O_4, al_wrap((O_4 + 16))};
        AlCase_6 when AlCase_6 =:= 'stp-off'; AlCase_6 =:= 'stp-d-off'; AlCase_6 =:= 'stp-pre' -> O_5 = al_wrap((8 * xav_i4(Ins))),
        {values, true, xav_i3(Ins), O_5, al_wrap((O_5 + 16))};
        'stp-q-off' -> O_6 = al_wrap((16 * xav_i4(Ins))),
        {values, true, xav_i3(Ins), O_6, al_wrap((O_6 + 32))};
        _ -> {values, nil, -1, 0, 0}
    end.

%% True when AArch64 instruction `ins` is a register-indexed or atomic store (unknown byte offset -> drop all `m:*`).
% local
% -spec xav_t2_a64_dyn_store_p(list()) -> boolean().
xav_t2_a64_dyn_store_p(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 'str-rx'; AlCase_1 =:= 'str-rw'; AlCase_1 =:= 'str-rh'; AlCase_1 =:= 'str-rb'; AlCase_1 =:= 'str-rd'; AlCase_1 =:= 'str-rs'; AlCase_1 =:= 'str-rq'; AlCase_1 =:= 'stlr-x'; AlCase_1 =:= 'stlr-w'; AlCase_1 =:= 'stlr-h'; AlCase_1 =:= 'stlr-b'; AlCase_1 =:= 'stlxr-x'; AlCase_1 =:= 'stlxr-w'; AlCase_1 =:= 'stlxr-h'; AlCase_1 =:= 'stlxr-b'; AlCase_1 =:= 'casal-x'; AlCase_1 =:= 'casal-w'; AlCase_1 =:= 'casal-h'; AlCase_1 =:= 'casal-b'; AlCase_1 =:= 'ldaddal-x'; AlCase_1 =:= 'ldaddal-w'; AlCase_1 =:= 'ldaddal-h'; AlCase_1 =:= 'ldaddal-b'; AlCase_1 =:= 'swpal-x'; AlCase_1 =:= 'swpal-w'; AlCase_1 =:= 'swpal-h'; AlCase_1 =:= 'swpal-b'; AlCase_1 =:= 'ldsetal-x'; AlCase_1 =:= 'ldsetal-w'; AlCase_1 =:= 'ldclral-x'; AlCase_1 =:= 'ldclral-w' -> true;
        _ -> nil
    end.

%% Resolve AArch64 base register `base` (`29`=x29, `31`=sp via `"sp"`, `28`=TC `'tc`, or `g:base` `"fp:D"`).
% local
% -spec xav_t2_a64_base_fp_off(integer(), any()) -> any().
xav_t2_a64_base_fp_off(Base, Tmap) ->
    case (Base =:= 29) of
        true -> 0;
        false -> case (Base =:= 28) of
            true -> tc;
            false -> case (Base =:= 31) of
                true -> case maps:is_key("sp", Tmap) of
                    true -> xav_t2_parse_fp_off(maps:get("sp", Tmap, nil));
                    false -> nil
                end;
                false -> Bk = ("g:" ++ al_str(Base)),
                case maps:is_key(Bk, Tmap) of
                    true -> xav_t2_parse_fp_off(maps:get(Bk, Tmap, nil));
                    false -> nil
                end
            end
        end
    end.

%% Look up AArch64 stored source value token (`fp-p` for `dN`, else `xN` with `31` = `xzr` -> `"imm:0"`).
% local
% -spec xav_t2_a64_src_tok(integer(), boolean(), integer(), any()) -> string().
xav_t2_a64_src_tok(R, FpP, Idx, Tmap) ->
    case ((not al_truthy(FpP)) andalso (R =:= 31)) of
        true -> "imm:0";
        false ->
            Sk = (case al_truthy(FpP) of
    true -> "f:";
    false -> "g:"
end ++ al_str(R)),
            case maps:is_key(Sk, Tmap) of
                true -> maps:get(Sk, Tmap, nil);
                false -> ("inst:" ++ al_str(Idx))
            end
    end.

%% Step AArch64 fixed-offset store `ins` spanning `[lo, hi)` relative to `base`: preserve `m:*` ONLY on `x28` TC
%% stores, proven TC catch-stack slots (`"tc:catch"`), proven frame offsets (invalidating overlaps & recording 8-byte
%% `str`/`stur`/`stp`), or provably heap bases (`xav-t2-heap-base-tok-p`, clearing `"hclean"`); any unknown/non-heap
%% base drops ALL `m:*` & `hclean`.
% local
% -spec xav_t2_step_store_a64(any(), integer(), integer(), integer(), integer(), any()) -> any().
xav_t2_step_store_a64(Ins, Idx, Base, Lo, Hi, Tmap) ->
    Op = al_car(Ins),
    Boff = xav_t2_a64_base_fp_off(Base, Tmap),
    Bt = al_map_get_or(Tmap, ("g:" ++ al_str(Base)), nil),
    case (Boff =:= tc) of
        true -> xav_t2_drop_tc_overlap(maps:keys(Tmap), Lo, Hi, Tmap);
        false -> case (Bt =:= "tc:catch") of
            true -> xav_t2_drop_all_tc(maps:keys(Tmap), Tmap);
            false -> case al_truthy(fixnump(Boff)) of
                true -> Elo = al_wrap((Boff + Lo)),
                Ehi = al_wrap((Boff + Hi)),
                Td = xav_t2_drop_mem_overlap(maps:keys(Tmap), Elo, Ehi, Tmap),
                case (((Op =:= 'str-x') orelse (Op =:= 'str-d') orelse (Op =:= 'stur-x') orelse (Op =:= 'stur-d')) andalso
                    (xav_list_len(Ins) >= 4) andalso
                    al_truthy(fixnump(al_nth(1, Ins)))) of
                    true -> al_put(Td, ("m:" ++ al_str(Elo)), xav_t2_a64_src_tok(al_nth(1, Ins), ((Op =:= 'str-d') orelse (Op =:= 'stur-d')), Idx, Tmap));
                    false -> case (((Op =:= 'stp-off') orelse (Op =:= 'stp-d-off')) andalso
                        (xav_list_len(Ins) >= 5) andalso
                        al_truthy(fixnump(al_nth(1, Ins))) andalso
                        al_truthy(fixnump(al_nth(2, Ins)))) of
                        true -> FpP = (Op =:= 'stp-d-off'),
                        T1 = al_put(Td, ("m:" ++ al_str(Elo)), xav_t2_a64_src_tok(al_nth(1, Ins), FpP, Idx, Tmap)),
                        al_put(T1, ("m:" ++ al_str(al_wrap((Elo + 8)))), xav_t2_a64_src_tok(al_nth(2, Ins), FpP, Idx, Tmap));
                        false -> case ((Op =:= 'stp-pre') andalso (Base =:= 31)) of
                            true -> al_put(Td, "sp", ("fp:" ++ al_str(Elo)));
                            false -> Td
                        end
                    end
                end;
                false -> case ((Base =:= 29) orelse (Base =:= 31)) of
                    true -> xav_t2_drop_all_mem(maps:keys(Tmap), Tmap);
                    false -> case ((not (Base =:= 28)) andalso al_truthy(xav_t2_heap_base_tok_p(Bt))) of
                        true -> T0 = xav_t2_drop_hclean(Tmap),
                        case ((Lo < 11) andalso (3 < Hi) andalso (not al_truthy(xav_t2_fresh_alloc_tok_p(Bt)))) of
                            true -> maps:remove("f64clean", T0);
                            false -> T0
                        end;
                        false -> xav_t2_drop_all_mem(maps:keys(Tmap), maps:remove("f64clean", xav_t2_drop_hclean(Tmap)))
                    end
                end
            end
        end
    end.

%% Step AArch64 `sub-i`/`add-i`/`add-i12`: propagate `fp:D±imm` (including `sp` updates) and exact TC catch-stack
%% offsets (`tc:off:D` -> `tc:catch` at `>= 8704`).
% local
% -spec xav_t2_a64_step_addsub_i(any(), integer(), integer(), integer(), integer(), any()) -> any().
xav_t2_a64_step_addsub_i(Op, Dst, Src, Imm, Idx, Tmap) ->
    Delta = case (Op =:= 'sub-i') of
        true -> al_wrap((0 - Imm));
        false -> Imm
    end,
    Boff = xav_t2_a64_base_fp_off(Src, Tmap),
    case (Dst =:= 29) of
        true -> xav_t2_drop_all_mem(
            maps:keys(Tmap),
            maps:remove("sp", al_put(Tmap, "g:29", ("inst:" ++ al_str(Idx))))
        );
        false -> case al_truthy(fixnump(Boff)) of
            true -> Tok = ("fp:" ++ al_str(al_wrap((Boff + Delta)))),
            case (Dst =:= 31) of
                true -> al_put(Tmap, "sp", Tok);
                false -> al_put(Tmap, ("g:" ++ al_str(Dst)), Tok)
            end;
            false -> case (Boff =:= tc) of
                true -> Tc1 = xav_t2_tc_add("tc:off:0", Delta),
                al_put(Tmap, ("g:" ++ al_str(Dst)), case is_list(Tc1) of
    true -> Tc1;
    false -> ("inst:" ++ al_str(Idx))
end);
                false -> Tc1_1 = xav_t2_tc_add(al_map_get_or(Tmap, ("g:" ++ al_str(Src)), nil), Delta),
                al_put(Tmap, ("g:" ++ al_str(Dst)), case is_list(Tc1_1) of
    true -> Tc1_1;
    false -> ("inst:" ++ al_str(Idx))
end)
            end
        end
    end.

%% Step AArch64 `add-r`/`sub-r`: carry `fp:D±K` forward when one operand is `fp:D` and the offset is `imm:K`.
% local
% -spec xav_t2_a64_step_addsub_r(any(), integer(), integer(), integer(), integer(), any()) -> any().
xav_t2_a64_step_addsub_r(Op, Dst, S1, S2, Idx, Tmap) ->
    case (Dst =:= 29) of
        true -> xav_t2_drop_all_mem(
            maps:keys(Tmap),
            maps:remove("sp", al_put(Tmap, "g:29", ("inst:" ++ al_str(Idx))))
        );
        false -> case (Dst =:= 31) of
            true -> Tmap;
            false -> B1 = case (S1 =:= 31) of
                true -> nil;
                false -> xav_t2_a64_base_fp_off(S1, Tmap)
            end,
            K2 = xav_t2_parse_imm_fx(
                case (S2 =:= 31) of
                    true -> "imm:0";
                    false -> al_map_get_or(Tmap, ("g:" ++ al_str(S2)), nil)
                end
            ),
            B2 = case ((Op =:= 'add-r') andalso (not (S2 =:= 31))) of
                true -> xav_t2_a64_base_fp_off(S2, Tmap);
                false -> nil
            end,
            K1 = case (Op =:= 'add-r') of
                true ->
                    xav_t2_parse_imm_fx(
                        case (S1 =:= 31) of
                            true -> "imm:0";
                            false -> al_map_get_or(Tmap, ("g:" ++ al_str(S1)), nil)
                        end
                    );
                false -> nil
            end,
            Dk = ("g:" ++ al_str(Dst)),
            case (al_truthy(fixnump(B1)) andalso al_truthy(fixnump(K2))) of
                true -> al_put(Tmap, Dk, ("fp:" ++ al_str(case (Op =:= 'sub-r') of
    true -> al_wrap((B1 - K2));
    false -> al_wrap((B1 + K2))
end)));
                false -> case (al_truthy(fixnump(B2)) andalso al_truthy(fixnump(K1))) of
                    true -> al_put(Tmap, Dk, ("fp:" ++ al_str(al_wrap((B2 + K1)))));
                    false -> al_put(Tmap, Dk, ("inst:" ++ al_str(Idx)))
                end
            end
        end
    end.

%% Advance value-token map `tmap` across one AArch64 MIR instruction `ins` at `idx` using rodata map `rmap`, proven
%% frame `pro-sp`, and `lbl-to-air`.
% local
% -spec xav_t2_step_tok_a64(any(), integer(), any(), any(), any(), any()) -> any().
xav_t2_step_tok_a64(Ins, Idx, Rmap, ProSp, LblToAir, Tmap) ->
    case (not (is_list(Ins) andalso Ins =/= [])) of
        true -> Tmap;
        false ->
            Op = al_car(Ins),
            case (Op =:= lbl) of
                true -> Tmap;
                false -> case ((Op =:= bl) orelse (Op =:= blr)) of
                    true -> Tgt = case ((Op =:= bl) andalso al_pairp(al_cdr(Ins)) andalso is_list(al_nth(1, Ins))) of
                        true -> al_nth(1, Ins);
                        false -> nil
                    end,
                    xav_t2_step_call_tok("a64", Tgt, LblToAir, Idx, Tmap);
                    false -> case (Ins =:= ['mov-rr', 29, 31]) of
                        true -> al_put(al_put(Tmap, "sp", "fp:0"), "g:29", "fp:0");
                        false -> case (Ins =:= ['mov-rr', 31, 29]) of
                            true -> al_put(Tmap, "sp", "fp:0");
                            false -> case ((Op =:= 'fmov-di') andalso
                                (xav_list_len(Ins) >= 3) andalso
                                al_truthy(fixnump(al_nth(1, Ins))) andalso
                                al_truthy(fixnump(al_nth(2, Ins)))) of
                                true -> al_put(Tmap, ("f:" ++ al_str(al_nth(1, Ins))), ("imm:" ++ xav_t2_a64_fmov_imm8_str(al_nth(2, Ins))));
                                false -> case ((Op =:= 'v-movi0') andalso (xav_list_len(Ins) >= 2) andalso al_truthy(fixnump(al_nth(1, Ins)))) of
                                    true -> al_put(Tmap, ("f:" ++ al_str(al_nth(1, Ins))), "imm:0");
                                    false -> case ((Op =:= movz) andalso
                                        (xav_list_len(Ins) >= 4) andalso
                                        al_truthy(fixnump(al_nth(1, Ins))) andalso
                                        al_truthy(fixnump(al_nth(2, Ins))) andalso
                                        al_truthy(fixnump(al_nth(3, Ins)))) of
                                        true -> al_put(Tmap, ("g:" ++ al_str(al_nth(1, Ins))), ("imm:" ++ xav_t2_u64_sstr(xav_t2_u16_shift(al_nth(2, Ins), al_nth(3, Ins)))));
                                        false -> case ((Op =:= movn) andalso
                                            (xav_list_len(Ins) >= 4) andalso
                                            al_truthy(fixnump(al_nth(1, Ins))) andalso
                                            al_truthy(fixnump(al_nth(2, Ins))) andalso
                                            al_truthy(fixnump(al_nth(3, Ins)))) of
                                            true -> al_put(Tmap, ("g:" ++ al_str(al_nth(1, Ins))), ("imm:" ++ xav_t2_u64_sstr((18446744073709551615 - xav_t2_u16_shift(al_nth(2, Ins), al_nth(3, Ins))))));
                                            false -> case ((Op =:= movk) andalso
                                                (xav_list_len(Ins) >= 4) andalso
                                                al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                al_truthy(fixnump(al_nth(2, Ins))) andalso
                                                al_truthy(fixnump(al_nth(3, Ins)))) of
                                                true -> Dk = ("g:" ++ al_str(al_nth(1, Ins))),
                                                Old = case maps:is_key(Dk, Tmap) of
                                                    true -> maps:get(Dk, Tmap, nil);
                                                    false -> nil
                                                end,
                                                case (is_list(Old) andalso (al_len(Old) > 4) andalso al_truthy(string_eq_at(Old, 0, "imm:"))) of
                                                    true ->
                                                        Ov0 = al_int(al_sub(Old, 4, al_len(Old))),
                                                        Ov = case (Ov0 < 0) of
                                                            true -> (Ov0 + 18446744073709551616);
                                                            false -> Ov0
                                                        end,
                                                        Nv = xav_t2_u16_insert(Ov, al_nth(2, Ins), al_nth(3, Ins)),
                                                        al_put(Tmap, Dk, case (Nv =:= nil orelse Nv =:= []) of
    true -> ("inst:" ++ al_str(Idx));
    false -> ("imm:" ++ xav_t2_u64_sstr(Nv))
end);
                                                    false -> al_put(Tmap, Dk, ("inst:" ++ al_str(Idx)))
                                                end;
                                                false -> case (((Op =:= adrp) orelse (Op =:= 'adr-lbl')) andalso
                                                    (xav_list_len(Ins) >= 3) andalso
                                                    al_truthy(fixnump(al_nth(1, Ins)))) of
                                                    true -> al_put(Tmap, ("g:" ++ al_str(al_nth(1, Ins))), ("rodata:" ++ xav_t2_lbl_str(al_nth(2, Ins))));
                                                    false -> case ((Op =:= 'add-lo12') andalso
                                                        (xav_list_len(Ins) >= 4) andalso
                                                        al_truthy(fixnump(al_nth(1, Ins)))) of
                                                        true -> al_put(Tmap, ("g:" ++ al_str(al_nth(1, Ins))), ("rodata:" ++ xav_t2_lbl_str(al_nth(3, Ins))));
                                                        false -> case ((Op =:= 'mov-rr') andalso
                                                            (xav_list_len(Ins) >= 3) andalso
                                                            al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                            al_truthy(fixnump(al_nth(2, Ins)))) of
                                                            true -> Sr = al_nth(2, Ins),
                                                            Dk_1 = ("g:" ++ al_str(al_nth(1, Ins))),
                                                            case (Sr =:= 29) of
                                                                true -> al_put(Tmap, Dk_1, "fp:0");
                                                                false -> case (Sr =:= 31) of
                                                                    true -> al_put(Tmap, Dk_1, al_map_get_or(Tmap, "sp", ("inst:" ++ al_str(Idx))));
                                                                    false -> Sk = ("g:" ++ al_str(Sr)),
                                                                    al_put(Tmap, Dk_1, case maps:is_key(Sk, Tmap) of
    true -> maps:get(Sk, Tmap, nil);
    false -> ("inst:" ++ al_str(Idx))
end)
                                                                end
                                                            end;
                                                            false -> case (((Op =:= 'fmov-dd') orelse (Op =:= 'v-mov')) andalso
                                                                (xav_list_len(Ins) >= 3) andalso
                                                                al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                                al_truthy(fixnump(al_nth(2, Ins)))) of
                                                                true -> Sk_1 = ("f:" ++ al_str(al_nth(2, Ins))),
                                                                Dk_2 = ("f:" ++ al_str(al_nth(1, Ins))),
                                                                al_put(Tmap, Dk_2, case maps:is_key(Sk_1, Tmap) of
    true -> maps:get(Sk_1, Tmap, nil);
    false -> ("inst:" ++ al_str(Idx))
end);
                                                                false -> case ((Op =:= 'fmov-dx') andalso
                                                                    (xav_list_len(Ins) >= 3) andalso
                                                                    al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                                    al_truthy(fixnump(al_nth(2, Ins)))) of
                                                                    true -> Dk_3 = ("f:" ++ al_str(al_nth(1, Ins))),
                                                                    Sk_2 = ("g:" ++ al_str(al_nth(2, Ins))),
                                                                    al_put(Tmap, Dk_3, case (al_nth(2, Ins) =:= 31) of
    true -> "imm:0";
    false -> case maps:is_key(Sk_2, Tmap) of
        true -> maps:get(Sk_2, Tmap, nil);
        false -> ("inst:" ++ al_str(Idx))
    end
end);
                                                                    false -> case ((Op =:= 'fmov-xd') andalso
                                                                        (xav_list_len(Ins) >= 3) andalso
                                                                        al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                                        al_truthy(fixnump(al_nth(2, Ins)))) of
                                                                        true -> Sk_3 = ("f:" ++ al_str(al_nth(2, Ins))),
                                                                        Dk_4 = ("g:" ++ al_str(al_nth(1, Ins))),
                                                                        al_put(Tmap, Dk_4, case maps:is_key(Sk_3, Tmap) of
    true -> maps:get(Sk_3, Tmap, nil);
    false -> ("inst:" ++ al_str(Idx))
end);
                                                                        false -> case (((Op =:= 'fadd-d') orelse
                                                                                (Op =:= 'fsub-d') orelse
                                                                                (Op =:= 'fmul-d') orelse
                                                                                (Op =:= 'fdiv-d') orelse
                                                                                (Op =:= 'fmin-d') orelse
                                                                                (Op =:= 'fmax-d')) andalso
                                                                            (xav_list_len(Ins) >= 4) andalso
                                                                            al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                                            al_truthy(fixnump(al_nth(2, Ins))) andalso
                                                                            al_truthy(fixnump(al_nth(3, Ins)))) of
                                                                            true -> Dk_5 = ("f:" ++ al_str(al_nth(1, Ins))),
                                                                            Ta = case maps:is_key(("f:" ++ al_str(al_nth(2, Ins))), Tmap) of
                                                                                true -> maps:get(("f:" ++ al_str(al_nth(2, Ins))), Tmap, nil);
                                                                                false -> nil
                                                                            end,
                                                                            Tb = case maps:is_key(("f:" ++ al_str(al_nth(3, Ins))), Tmap) of
                                                                                true -> maps:get(("f:" ++ al_str(al_nth(3, Ins))), Tmap, nil);
                                                                                false -> nil
                                                                            end,
                                                                            Bop = case (Op =:= 'fadd-d') of
                                                                                true -> "fadd";
                                                                                false -> case (Op =:= 'fsub-d') of
                                                                                    true -> "fsub";
                                                                                    false -> case (Op =:= 'fmul-d') of
                                                                                        true -> "fmul";
                                                                                        false -> case (Op =:= 'fdiv-d') of
                                                                                            true -> "fdiv";
                                                                                            false -> case (Op =:= 'fmin-d') of
                                                                                                true -> "fmin";
                                                                                                false -> "fmax"
                                                                                            end
                                                                                        end
                                                                                    end
                                                                                end
                                                                            end,
                                                                            al_put(Tmap, Dk_5, case (is_list(Ta) andalso is_list(Tb)) of
    true -> xav_t2_bin_tok(Bop, Ta, Tb);
    false -> ("inst:" ++ al_str(Idx))
end);
                                                                            false -> case (((Op =:= 'fneg-d') orelse
                                                                                    (Op =:= 'fsqrt-d') orelse
                                                                                    (Op =:= 'frintm-d') orelse
                                                                                    (Op =:= 'frintp-d') orelse
                                                                                    (Op =:= 'frintz-d') orelse
                                                                                    (Op =:= 'fcvt-ds') orelse
                                                                                    (Op =:= 'scvtf-dx')) andalso
                                                                                (xav_list_len(Ins) >= 3) andalso
                                                                                al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                                                al_truthy(fixnump(al_nth(2, Ins)))) of
                                                                                true -> Dk_6 = ("f:" ++ al_str(al_nth(1, Ins))),
                                                                                Sk_4 = (case (Op =:= 'scvtf-dx') of
    true -> "g:";
    false -> "f:"
end ++ al_str(al_nth(2, Ins))),
                                                                                Ta_1 = case ((Op =:= 'scvtf-dx') andalso (al_nth(2, Ins) =:= 31)) of
                                                                                    true -> "imm:0";
                                                                                    false -> case maps:is_key(Sk_4, Tmap) of
                                                                                        true -> maps:get(Sk_4, Tmap, nil);
                                                                                        false -> nil
                                                                                    end
                                                                                end,
                                                                                Tag = case (Op =:= 'fneg-d') of
                                                                                    true -> "(fneg ";
                                                                                    false -> case (Op =:= 'fsqrt-d') of
                                                                                        true -> "(fsqrt ";
                                                                                        false -> case (Op =:= 'frintm-d') of
                                                                                            true -> "(ffloor ";
                                                                                            false -> case (Op =:= 'frintp-d') of
                                                                                                true -> "(fceil ";
                                                                                                false -> case (Op =:= 'frintz-d') of
                                                                                                    true -> "(ftrunc ";
                                                                                                    false -> case (Op =:= 'scvtf-dx') of
                                                                                                        true -> "(i2f ";
                                                                                                        false -> "(f32tof64 "
                                                                                                    end
                                                                                                end
                                                                                            end
                                                                                        end
                                                                                    end
                                                                                end,
                                                                                al_put(Tmap, Dk_6, case is_list(Ta_1) of
    true -> (Tag ++ Ta_1 ++ ")");
    false -> ("inst:" ++ al_str(Idx))
end);
                                                                                false -> case (((Op =:= 'sub-i') orelse (Op =:= 'add-i') orelse (Op =:= 'add-i12')) andalso
                                                                                    (xav_list_len(Ins) >= 4) andalso
                                                                                    al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                                                    al_truthy(fixnump(al_nth(2, Ins))) andalso
                                                                                    al_truthy(fixnump(al_nth(3, Ins)))) of
                                                                                    true -> Imm = case (Op =:= 'add-i12') of
                                                                                        true -> al_wrap((al_nth(3, Ins) bsl 12));
                                                                                        false -> al_nth(3, Ins)
                                                                                    end,
                                                                                    xav_t2_a64_step_addsub_i(Op, al_nth(1, Ins), al_nth(2, Ins), Imm, Idx, Tmap);
                                                                                    false -> case (((Op =:= 'add-r') orelse (Op =:= 'sub-r')) andalso
                                                                                        (xav_list_len(Ins) >= 4) andalso
                                                                                        al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                                                        al_truthy(fixnump(al_nth(2, Ins))) andalso
                                                                                        al_truthy(fixnump(al_nth(3, Ins)))) of
                                                                                        true -> xav_t2_a64_step_addsub_r(Op, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Idx, Tmap);
                                                                                        false -> case (((Op =:= 'ldr-x') orelse (Op =:= 'ldr-d') orelse (Op =:= 'ldur-x') orelse (Op =:= 'ldur-d')) andalso
                                                                                            (xav_list_len(Ins) >= 4) andalso
                                                                                            al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                                                            al_truthy(fixnump(al_nth(2, Ins))) andalso
                                                                                            al_truthy(fixnump(al_nth(3, Ins)))) of
                                                                                            true -> Boff = xav_t2_a64_base_fp_off(al_nth(2, Ins), Tmap),
                                                                                            Bk = ("g:" ++ al_str(al_nth(2, Ins))),
                                                                                            Bt = case maps:is_key(Bk, Tmap) of
                                                                                                true -> maps:get(Bk, Tmap, nil);
                                                                                                false -> nil
                                                                                            end,
                                                                                            Dk_7 = (case ((Op =:= 'ldr-d') orelse (Op =:= 'ldur-d')) of
    true -> "f:";
    false -> "g:"
end ++ al_str(al_nth(1, Ins))),
                                                                                            case al_truthy(fixnump(Boff)) of
                                                                                                true -> Mk = ("m:" ++ al_str(al_wrap((Boff + al_nth(3, Ins))))),
                                                                                                al_put(Tmap, Dk_7, case maps:is_key(Mk, Tmap) of
    true -> maps:get(Mk, Tmap, nil);
    false -> ("inst:" ++ al_str(Idx))
end);
                                                                                                false -> case ((Boff =:= tc) andalso ((Op =:= 'ldr-x') orelse (Op =:= 'ldur-x'))) of
                                                                                                    true -> Off = al_nth(3, Ins),
                                                                                                    Tk = ("tc:" ++ al_str(al_nth(3, Ins))),
                                                                                                    al_put(Tmap, Dk_7, case maps:is_key(Tk, Tmap) of
    true -> maps:get(Tk, Tmap, nil);
    false -> case (Off =:= 208) of
        true -> "tc:catch";
        false -> ("inst:" ++ al_str(Idx))
    end
end);
                                                                                                    false -> case ((al_nth(3, Ins) =:= 0) andalso
                                                                                                        is_list(Bt) andalso
                                                                                                        (al_len(Bt) > 7) andalso
                                                                                                        al_truthy(string_eq_at(Bt, 0, "rodata:"))) of
                                                                                                        true -> Lbl = al_sub(Bt, 7, al_len(Bt)),
                                                                                                        al_put(Tmap, Dk_7, case maps:is_key(Lbl, Rmap) of
    true -> ("imm:" ++ maps:get(Lbl, Rmap, nil));
    false -> Bt
end);
                                                                                                        false -> case (al_truthy(xav_t2_heap_base_tok_p(Bt)) andalso
                                                                                                            (maps:is_key("hclean", Tmap) orelse
                                                                                                                ((al_nth(3, Ins) =:= 3) andalso maps:is_key("f64clean", Tmap)) orelse
                                                                                                                maps:is_key(("pc:" ++ Bt), Tmap))) of
                                                                                                            true -> al_put(Tmap, Dk_7, ("(load " ++ Bt ++ " " ++ al_str(al_nth(3, Ins)) ++ ")"));
                                                                                                            false -> al_put(Tmap, Dk_7, ("inst:" ++ al_str(Idx)))
                                                                                                        end
                                                                                                    end
                                                                                                end
                                                                                            end;
                                                                                            false -> case (((Op =:= 'ldp-off') orelse (Op =:= 'ldp-d-off')) andalso
                                                                                                (xav_list_len(Ins) >= 5) andalso
                                                                                                al_truthy(fixnump(al_nth(3, Ins))) andalso
                                                                                                al_truthy(fixnump(al_nth(1, Ins))) andalso
                                                                                                al_truthy(fixnump(al_nth(2, Ins))) andalso
                                                                                                al_truthy(fixnump(al_nth(4, Ins)))) of
                                                                                                true -> Boff_1 = xav_t2_a64_base_fp_off(al_nth(3, Ins), Tmap),
                                                                                                Pfx = case (Op =:= 'ldp-d-off') of
                                                                                                    true -> "f:";
                                                                                                    false -> "g:"
                                                                                                end,
                                                                                                case al_truthy(fixnump(Boff_1)) of
                                                                                                    true ->
                                                                                                        D0 = al_wrap((Boff_1 + al_wrap((al_nth(4, Ins) * 8)))),
                                                                                                        M1 = ("m:" ++ al_str(D0)),
                                                                                                        M2 = ("m:" ++ al_str(al_wrap((D0 + 8)))),
                                                                                                        T1 = al_put(Tmap, (Pfx ++ al_str(al_nth(1, Ins))), case maps:is_key(M1, Tmap) of
    true -> maps:get(M1, Tmap, nil);
    false -> ("inst:" ++ al_str(Idx))
end),
                                                                                                        al_put(T1, (Pfx ++ al_str(al_nth(2, Ins))), case maps:is_key(M2, Tmap) of
    true -> maps:get(M2, Tmap, nil);
    false -> ("inst:" ++ al_str(Idx))
end);
                                                                                                    false -> al_put(al_put(Tmap, (Pfx ++ al_str(al_nth(1, Ins))), ("inst:" ++ al_str(Idx))), (Pfx ++ al_str(al_nth(2, Ins))), ("inst:" ++ al_str(Idx)))
                                                                                                end;
                                                                                                false -> case al_truthy(xav_t2_a64_dyn_store_p(Ins)) of
                                                                                                    true -> B = case (xav_list_len(Ins) >= 3) of
                                                                                                        true -> al_nth(2, Ins);
                                                                                                        false -> -1
                                                                                                    end,
                                                                                                    Bt_1 = case al_truthy(fixnump(B)) of
                                                                                                        true -> al_map_get_or(Tmap, ("g:" ++ al_str(B)), nil);
                                                                                                        false -> nil
                                                                                                    end,
                                                                                                    T1_1 = case (al_truthy(fixnump(B)) andalso
                                                                                                        (not (B =:= 29)) andalso
                                                                                                        (not (B =:= 31)) andalso
                                                                                                        (not (B =:= 28)) andalso
                                                                                                        al_truthy(xav_t2_heap_base_tok_p(Bt_1))) of
                                                                                                        true -> maps:remove("f64clean", xav_t2_drop_hclean(Tmap));
                                                                                                        false -> xav_t2_drop_all_mem(maps:keys(Tmap), maps:remove("f64clean", xav_t2_drop_hclean(Tmap)))
                                                                                                    end,
                                                                                                    xav_t2_step_tok_a64_default(Ins, Idx, T1_1);
                                                                                                    false -> {values, IsSt, Base, Lo, Hi} = xav_t2_a64_store_span(Ins),
                                                                                                    case al_truthy(IsSt) of
                                                                                                        true -> xav_t2_step_store_a64(Ins, Idx, Base, Lo, Hi, Tmap);
                                                                                                        false -> xav_t2_step_tok_a64_default(Ins, Idx, Tmap)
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

%% True when token map key `k` is a per-callee call ordinal (`"cc:C"` or `"rcc:T"`).
% local
% -spec xav_t2_cc_key_p(any()) -> boolean().
xav_t2_cc_key_p(K) ->
    case is_list(K) of
        true ->
            case case (al_len(K) >= 3) of true -> string_eq_at(K, 0, "cc:"); false -> nil end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (al_len(K) >= 4) of true -> string_eq_at(K, 0, "rcc:"); false -> nil end
            end;
        false -> nil
    end.

%% Poison any `"cc:C"` key present in `m2` that is absent from `m1`.
% local
xav_t2_tmap_meet_cc2(Ks, M1, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xav_t2_tmap_meet_cc2(
                al_cdr(Ks),
                M1,
                case (al_truthy(xav_t2_cc_key_p(K)) andalso (not maps:is_key(K, M1))) of
                    true -> al_put(Acc, K, "?");
                    false -> Acc
                end
            )
    end.

%% Meet two token maps `m1` and `m2`: keep equal `(k . v)`, join 2-way `(phi A B)` base tokens on value keys (minting
%% `"pc:<phi>"` when neither side carried `phi` dirty), join `"us:*"` single-site call maps, and poison `"cc:C"` to `"?"`.
% local
xav_t2_tmap_meet(Ks, M1, M2, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> xav_t2_tmap_meet_us2(maps:keys(M2), M1, M2, xav_t2_tmap_meet_cc2(maps:keys(M2), M1, Acc));
        false ->
            K = al_car(Ks),
            xav_t2_tmap_meet(
                al_cdr(Ks),
                M1,
                M2,
                case (maps:is_key(K, M2) andalso (maps:get(K, M1, nil) =:= maps:get(K, M2, nil))) of
                    true -> al_put(Acc, K, maps:get(K, M1, nil));
                    false -> case al_truthy(xav_t2_us_key_p(K)) of
                        true -> al_put(Acc, K, case maps:is_key(K, M2) of
                    true -> "!";
                    false -> maps:get(K, M1, nil)
                end);
                        false -> case (maps:is_key(K, M2) andalso al_truthy(xav_t2_val_key_p(K))) of
                            true -> J = xav_t2_phi_meet(maps:get(K, M1, nil), maps:get(K, M2, nil)),
                            case is_list(J) of
                                true ->
                                    A1 = al_put(Acc, K, J),
                                    case (al_truthy(xav_str_starts_with_p(J, "(phi ")) andalso
                                        al_truthy(xav_t2_phi_can_mint_p(M1, M2, J))) of
                                        true -> al_put(A1, ("pc:" ++ J), "1");
                                        false -> A1
                                    end;
                                false -> Acc
                            end;
                            false -> case al_truthy(xav_t2_cc_key_p(K)) of
                                true -> al_put(Acc, K, "?");
                                false -> Acc
                            end
                        end
                    end
                end
            )
    end.

%% True when token maps `m1` and `m2` have identical keys and equal values.
% local
% -spec xav_t2_tmap_eq_p(any(), any(), any()) -> boolean().
xav_t2_tmap_eq_p(Ks, M1, M2) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> true;
        false -> case (maps:is_key(al_car(Ks), M2) andalso
            (maps:get(al_car(Ks), M1, nil) =:= maps:get(al_car(Ks), M2, nil))) of
            true -> xav_t2_tmap_eq_p(al_cdr(Ks), M1, M2);
            false -> nil
        end
    end.

%% True when AArch64 opcode `op` terminates a basic block.
% local
% -spec xav_t2_a64_term_p(any()) -> boolean().
xav_t2_a64_term_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= br; AlCase_1 =:= ret; AlCase_1 =:= bcond; AlCase_1 =:= cbz; AlCase_1 =:= cbnz; AlCase_1 =:= tbz; AlCase_1 =:= tbnz; AlCase_1 =:= brk -> true;
        _ -> nil
    end.

%% Build `(bmap l2b)` for an AArch64 instruction vector `imap[0..n)`.
% local
% -spec xav_t2_a64_index_loop(any(), integer(), integer(), integer(), integer(), boolean(), any(), any()) -> any().
xav_t2_a64_index_loop(Imap, Idx, N, CurS, Nb, PrevTerm, BlksRev, L2b) ->
    case (Idx >= N) of
        true ->
            B2 = case (Idx > CurS) of
                true -> al_cons(al_cons(CurS, Idx), BlksRev);
                false -> BlksRev
            end,
            {values, xav_t2_list_to_vec(lists:reverse(B2)), L2b};
        false ->
            Ins = al_at(Imap, Idx),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            IsLbl = (Op =:= lbl),
            Split = case (Idx > CurS) of
                true ->
                    case IsLbl of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> PrevTerm end;
                false -> nil
            end,
            Blks1 = case al_truthy(Split) of
                true -> al_cons(al_cons(CurS, Idx), BlksRev);
                false -> BlksRev
            end,
            Ns = case al_truthy(Split) of
                true -> Idx;
                false -> CurS
            end,
            Nb1 = case al_truthy(Split) of
                true -> al_wrap((Nb + 1));
                false -> Nb
            end,
            L2b1 = case (al_truthy(IsLbl) andalso al_pairp(al_cdr(Ins))) of
                true -> al_put(L2b, xav_lbl_key(al_nth(1, Ins)), Nb1);
                false -> L2b
            end,
            xav_t2_a64_index_loop(Imap, al_wrap((Idx + 1)), N, Ns, Nb1, xav_t2_a64_term_p(Op), Blks1, L2b1)
    end.

%% Build `tbl-lbl -> target-lbls` map from AArch64 jump-table metadata `jtbls`.
% local
xav_t2_a64_jtbl_map(Jtbls, Acc) ->
    case (not (is_list(Jtbls) andalso Jtbls =/= [])) of
        true -> Acc;
        false ->
            Jt = al_car(Jtbls),
            xav_t2_a64_jtbl_map(
                al_cdr(Jtbls),
                case ((is_list(Jt) andalso Jt =/= []) andalso is_list(al_car(Jt))) of
                    true -> al_put(Acc, al_car(Jt), al_cdr(Jt));
                    false -> Acc
                end
            )
    end.

%% Scan AArch64 block `[i, e)` backwards for a jump-table label reference in `jtbl-m`, returning its slot list or nil.
% local
% -spec xav_t2_a64_find_jtbl(any(), integer(), integer(), any()) -> any().
xav_t2_a64_find_jtbl(Imap, S, I, JtblM) ->
    case (I < S) of
        true -> nil;
        false ->
            Ins = al_at(Imap, I),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            Lbl = case (((Op =:= adrp) orelse (Op =:= 'adr-lbl')) andalso (xav_list_len(Ins) >= 3)) of
                true -> xav_air_id(al_nth(2, Ins));
                false -> case ((Op =:= 'add-lo12') andalso (xav_list_len(Ins) >= 4)) of
                    true -> xav_air_id(al_nth(3, Ins));
                    false -> nil
                end
            end,
            case (is_list(Lbl) andalso maps:is_key(Lbl, JtblM)) of
                true -> maps:get(Lbl, JtblM, nil);
                false -> xav_t2_a64_find_jtbl(Imap, S, al_wrap((I - 1)), JtblM)
            end
    end.

%% Resolve AArch64 jump-table label list `slots` into intra-function block IDs via `l2b`.
% local
xav_t2_a64_jtbl_succs(Slots, L2b, Acc) ->
    case (not (is_list(Slots) andalso Slots =/= [])) of
        true -> Acc;
        false ->
            Tk = xav_lbl_key(al_car(Slots)),
            xav_t2_a64_jtbl_succs(
                al_cdr(Slots),
                L2b,
                case maps:is_key(Tk, L2b) of
                    true -> al_cons(maps:get(Tk, L2b, nil), Acc);
                    false -> Acc
                end
            )
    end.

%% Compute intra-function CFG successor block IDs for AArch64 block `b` in `[0, nb)`.
% local
% -spec xav_t2_a64_blk_succs(integer(), integer(), any(), any(), any(), any()) -> any().
xav_t2_a64_blk_succs(B, Nb, Bmap, Imap, L2b, JtblM) ->
    Rng = al_at(Bmap, B),
    S = al_car(Rng),
    E = al_cdr(Rng),
    Ins0 = al_at(Imap, al_wrap((E - 1))),
    Op0 = case (is_list(Ins0) andalso Ins0 =/= []) of
        true -> al_car(Ins0);
        false -> nil
    end,
    Fall = case (al_wrap((B + 1)) < Nb) of
        true -> [al_wrap((B + 1))];
        false -> nil
    end,
    case Op0 of
        AlCase_1 when AlCase_1 =:= ret; AlCase_1 =:= brk -> nil;
        b -> Tk = case al_pairp(al_cdr(Ins0)) of
            true -> xav_lbl_key(al_nth(1, Ins0));
            false -> nil
        end,
        case ((not (Tk =:= nil orelse Tk =:= [])) andalso maps:is_key(Tk, L2b)) of
            true -> [maps:get(Tk, L2b, nil)];
            false -> nil
        end;
        AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= cbz; AlCase_2 =:= cbnz; AlCase_2 =:= tbz; AlCase_2 =:= tbnz -> Tgt = case (((Op0 =:= tbz) orelse (Op0 =:= tbnz)) andalso (xav_list_len(Ins0) >= 4)) of
            true -> al_nth(3, Ins0);
            false -> case (xav_list_len(Ins0) >= 3) of
                true -> al_nth(2, Ins0);
                false -> nil
            end
        end,
        Tk_1 = case (Tgt =:= nil orelse Tgt =:= []) of
            true -> nil;
            false -> xav_lbl_key(Tgt)
        end,
        case ((not (Tk_1 =:= nil orelse Tk_1 =:= [])) andalso maps:is_key(Tk_1, L2b)) of
            true -> al_cons(maps:get(Tk_1, L2b, nil), Fall);
            false -> Fall
        end;
        br -> case (al_len(JtblM) > 0) of
            true ->
                Slots = xav_t2_a64_find_jtbl(Imap, S, al_wrap((E - 2)), JtblM),
                case (is_list(Slots) andalso Slots =/= []) of
                    true -> xav_t2_a64_jtbl_succs(Slots, L2b, nil);
                    false -> nil
                end;
            false -> nil
        end;
        _ -> Fall
    end.

%% Return target local block ID when `ins` takes the address of a local label (`(15 dst lbl)` on x64,
%% `(adr-lbl dst lbl)` / `(adr-lbl-add dst lbl ...)` on AArch64), or `-1` otherwise.
% local
% -spec xav_t2_inst_addr_blk(string(), any(), any()) -> integer().
xav_t2_inst_addr_blk(Arch, Ins, L2b) ->
    case (not ((is_list(Ins) andalso Ins =/= []) andalso (xav_list_len(Ins) >= 3))) of
        true -> -1;
        false -> case (Arch =:= "a64") of
            true -> case ((al_car(Ins) =:= 'adr-lbl') orelse (al_car(Ins) =:= 'adr-lbl-add')) of
                true ->
                    K = xav_lbl_key(al_nth(2, Ins)),
                    case maps:is_key(K, L2b) of
                        true -> maps:get(K, L2b, nil);
                        false -> -1
                    end;
                false -> -1
            end;
            false -> case (al_car(Ins) =:= 15) of
                true -> K_1 = xav_lbl_key(al_nth(2, Ins)),
                case maps:is_key(K_1, L2b) of
                    true -> maps:get(K_1, L2b, nil);
                    false -> -1
                end;
                false -> -1
            end
        end
    end.

%% True when `ins` is a direct or indirect call instruction on `arch`.
% local
% -spec xav_t2_inst_call_p(string(), any()) -> boolean().
xav_t2_inst_call_p(Arch, Ins) ->
    case (is_list(Ins) andalso Ins =/= []) of
        true ->
            case (Arch =:= "a64") of
                true -> ((al_car(Ins) =:= bl) orelse (al_car(Ins) =:= blr));
                false -> ((al_car(Ins) =:= 9) orelse (al_car(Ins) =:= 59))
            end;
        false -> nil
    end.

%% Append `(hb ct outer-act)` catch-unwind edges for every active handler block `hb` in `hks`.
% local
xav_t2_push_catch_edges(Hks, Ct, Act1, Acc) ->
    case (not (is_list(Hks) andalso Hks =/= [])) of
        true -> Acc;
        false ->
            Hb = al_car(Hks),
            xav_t2_push_catch_edges(al_cdr(Hks), Ct, Act1, al_cons([Hb, Ct, maps:remove(Hb, Act1)], Acc))
    end.

%% Union keys of `m1` into `m2`.
% local
xav_t2_set_union(Ks, M1, M2) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> M2;
        false ->
            K = al_car(Ks),
            xav_t2_set_union(
                al_cdr(Ks),
                M1,
                case maps:is_key(K, M2) of
                    true -> M2;
                    false -> al_put(M2, K, true)
                end
            )
    end.

%% Step value tokens through one basic block `[i, end)`, tracking active catch handlers `act`, collecting catch-unwind
%% edges `cedges`, and optionally recording pre-instruction snapshots for `want-idxs`.
% local
% -spec xav_t2_step_blk(string(), any(), integer(), integer(), any(), any(), any(), any(), any(), any(), boolean(), any(), any(), any(), any()) -> any().
xav_t2_step_blk(Arch, Imap, I, End, L2b, Cdefs, Rmap, ProSp, LblToAir, WantIdxs, SnapP, Tmap, Snaps, Act, Cedges) ->
    case (I >= End) of
        true -> {values, Tmap, Snaps, Act, Cedges};
        false ->
            Snaps1 = case (al_truthy(SnapP) andalso maps:is_key(I, WantIdxs)) of
                true -> al_put(Snaps, I, Tmap);
                false -> Snaps
            end,
            Ins = al_at(Imap, I),
            Hb = case al_truthy(SnapP) of
                true -> -1;
                false -> xav_t2_inst_addr_blk(Arch, Ins, L2b)
            end,
            Act1 = case (Hb >= 0) of
                true -> al_put(Act, Hb, true);
                false -> Act
            end,
            Cedges1 = case al_truthy(SnapP) of
                true -> Cedges;
                false -> case (Hb >= 0) of
                    true -> al_cons([Hb, xav_t2_catch_keep_tokens(maps:keys(Tmap), Tmap, #{}), maps:remove(Hb, Act1)], Cedges);
                    false -> case ((al_len(Act1) > 0) andalso al_truthy(xav_t2_inst_call_p(Arch, Ins))) of
                        true -> xav_t2_push_catch_edges(
                            maps:keys(Act1),
                            xav_t2_catch_keep_tokens(maps:keys(Tmap), Tmap, #{}),
                            Act1,
                            Cedges
                        );
                        false -> Cedges
                    end
                end
            end,
            T1 = case maps:is_key(I, Cdefs) of
                true -> xav_t2_apply_cdefs(Arch, Ins, maps:get(I, Cdefs, nil), Tmap);
                false -> case (Arch =:= "a64") of
                    true -> xav_t2_step_tok_a64(Ins, I, Rmap, ProSp, LblToAir, Tmap);
                    false -> xav_t2_step_tok_x64(Ins, I, Rmap, ProSp, LblToAir, Tmap)
                end
            end,
            xav_t2_step_blk(
                Arch,
                Imap,
                al_wrap((I + 1)),
                End,
                L2b,
                Cdefs,
                Rmap,
                ProSp,
                LblToAir,
                WantIdxs,
                SnapP,
                T1,
                Snaps1,
                Act1,
                Cedges1
            )
    end.

%% Propagate exit token map `out-t` and active handler set `out-act` to every CFG successor in `succs`, returning
%% `(values in-m act-m wl)`.
% local
xav_t2_tok_meet_succs(Succs, OutT, OutAct, InM, ActM, Wl) ->
    case (not (is_list(Succs) andalso Succs =/= [])) of
        true -> {values, InM, ActM, Wl};
        false ->
            S = al_car(Succs),
            OldA = al_map_get_or(ActM, S, #{}),
            NewA = case (al_len(OutAct) =:= 0) of
                true -> OldA;
                false -> xav_t2_set_union(maps:keys(OutAct), OutAct, OldA)
            end,
            AChg = (not (al_len(NewA) =:= al_len(OldA))),
            ActM1 = case al_truthy(AChg) of
                true -> al_put(ActM, S, NewA);
                false -> ActM
            end,
            case (not maps:is_key(S, InM)) of
                true -> xav_t2_tok_meet_succs(al_cdr(Succs), OutT, OutAct, al_put(InM, S, OutT), ActM1, al_cons(S, Wl));
                false ->
                    Old = maps:get(S, InM, nil),
                    J = xav_t2_tmap_meet(maps:keys(Old), Old, OutT, #{}),
                    TChg = (not ((al_len(J) =:= al_len(Old)) andalso al_truthy(xav_t2_tmap_eq_p(maps:keys(J), J, Old)))),
                    case (al_truthy(TChg) orelse al_truthy(AChg)) of
                        true ->
                            xav_t2_tok_meet_succs(
                                al_cdr(Succs),
                                OutT,
                                OutAct,
                                case al_truthy(TChg) of
                                    true -> al_put(InM, S, J);
                                    false -> InM
                                end,
                                ActM1,
                                al_cons(S, Wl)
                            );
                        false -> xav_t2_tok_meet_succs(al_cdr(Succs), OutT, OutAct, InM, ActM1, Wl)
                    end
            end
    end.

%% Propagate catch-unwind `(hb ct outer-act)` edges into `in-m` / `act-m` / `wl`, returning `(values in-m act-m wl)`.
% local
xav_t2_tok_meet_cedges(Cedges, InM, ActM, Wl) ->
    case (not (is_list(Cedges) andalso Cedges =/= [])) of
        true -> {values, InM, ActM, Wl};
        false ->
            Ce = al_car(Cedges),
            {values, InM1, ActM1, Wl1} = xav_t2_tok_meet_succs([al_nth(0, Ce)], al_nth(1, Ce), al_nth(2, Ce), InM, ActM, Wl),
            xav_t2_tok_meet_cedges(al_cdr(Cedges), InM1, ActM1, Wl1)
    end.

%% CFG worklist solver computing converged block-entry token maps `in-m` for x86-64 or AArch64 (including catch edges).
% local
% -spec xav_t2_tok_wl(string(), any(), any(), any(), integer(), any(), any(), any(), any(), string(), boolean(), any(), any(), any(), any(), any(), integer()) -> {boolean(), string(), map()}.
xav_t2_tok_wl(Arch, Wl, InM, ActM, Nb, Bmap, Imap, Llist, L2b, FnName, HasJtbl, Jmap, Cdefs, Rmap, ProSp, LblToAir, Fuel) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> {values, true, "OK", InM};
        false -> case (Fuel =< 0) of
            true -> {values, nil, (FnName ++ ": Tier-2 token CFG dataflow exceeded step budget"), InM};
            false -> B = al_car(Wl),
            Br = al_at(Bmap, B),
            T0 = maps:get(B, InM, nil),
            A0 = al_map_get_or(ActM, B, #{}),
            {values, OutT, _Sn, OutA, Cedges} = xav_t2_step_blk(
                Arch,
                Imap,
                al_car(Br),
                al_cdr(Br),
                L2b,
                Cdefs,
                Rmap,
                ProSp,
                LblToAir,
                nil,
                nil,
                T0,
                nil,
                A0,
                nil
            ),
            {values, InMc, ActMc, Wlc} = xav_t2_tok_meet_cedges(Cedges, InM, ActM, al_cdr(Wl)),
            case (Arch =:= "a64") of
                true ->
                    Succs = xav_t2_a64_blk_succs(B, Nb, Bmap, Imap, L2b, Jmap),
                    {values, InM1, ActM1, Wl1} = xav_t2_tok_meet_succs(Succs, OutT, OutA, InMc, ActMc, Wlc),
                    xav_t2_tok_wl(
                        Arch,
                        Wl1,
                        InM1,
                        ActM1,
                        Nb,
                        Bmap,
                        Imap,
                        Llist,
                        L2b,
                        FnName,
                        HasJtbl,
                        Jmap,
                        Cdefs,
                        Rmap,
                        ProSp,
                        LblToAir,
                        al_wrap((Fuel - 1))
                    );
                false ->
                    {values, Succs_1, _Ij, Err, _Dt} = xav_amir_block_succs(B, Nb, Bmap, Imap, Llist, L2b, FnName, HasJtbl, Jmap),
                    case (not (Err =:= nil orelse Err =:= [])) of
                        true -> {values, nil, (FnName ++ ": Tier-2 token CFG error: " ++ Err), InM};
                        false ->
                            {values, InM1_1, ActM1_1, Wl1_1} = xav_t2_tok_meet_succs(Succs_1, OutT, OutA, InMc, ActMc, Wlc),
                            xav_t2_tok_wl(
                                Arch,
                                Wl1_1,
                                InM1_1,
                                ActM1_1,
                                Nb,
                                Bmap,
                                Imap,
                                Llist,
                                L2b,
                                FnName,
                                HasJtbl,
                                Jmap,
                                Cdefs,
                                Rmap,
                                ProSp,
                                LblToAir,
                                al_wrap((Fuel - 1))
                            )
                    end
            end
        end
    end.

%% Snapshot pre-instruction token maps for every index in `want-idxs` from converged block-entry maps `in-m`.
% local
% -spec xav_t2_snap_blocks(string(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xav_t2_snap_blocks(Arch, B, Nb, Bmap, Imap, L2b, InM, Cdefs, Rmap, ProSp, LblToAir, WantIdxs, Snaps) ->
    case (B >= Nb) of
        true -> Snaps;
        false -> case (not maps:is_key(B, InM)) of
            true -> xav_t2_snap_blocks(
                Arch,
                al_wrap((B + 1)),
                Nb,
                Bmap,
                Imap,
                L2b,
                InM,
                Cdefs,
                Rmap,
                ProSp,
                LblToAir,
                WantIdxs,
                Snaps
            );
            false -> Br = al_at(Bmap, B),
            {values, _Out, Snaps1, _Oa, _Ce} = xav_t2_step_blk(
                Arch,
                Imap,
                al_car(Br),
                al_cdr(Br),
                L2b,
                Cdefs,
                Rmap,
                ProSp,
                LblToAir,
                WantIdxs,
                true,
                maps:get(B, InM, nil),
                Snaps,
                #{},
                nil
            ),
            xav_t2_snap_blocks(
                Arch,
                al_wrap((B + 1)),
                Nb,
                Bmap,
                Imap,
                L2b,
                InM,
                Cdefs,
                Rmap,
                ProSp,
                LblToAir,
                WantIdxs,
                Snaps1
            )
        end
    end.

%% Run CFG worklist value-token dataflow over `fent`/`imap` and snapshot converged store-time token maps for `want-idxs`.
% local
% -spec xav_t2_run_tokens_cfg(string(), string(), any(), any(), any(), any(), any(), any(), any(), any()) -> {boolean(), string(), map()}.
xav_t2_run_tokens_cfg(Arch, FnName, Fent, Imap, Cdefs, Rmap, ProSp, LblToAir, WantIdxs, Tmap0) ->
    N = al_len(Imap),
    case (N =< 0) of
        true -> {values, true, "OK", #{}};
        false -> case (Arch =:= "a64") of
            true -> {values, Bmap, L2b} = xav_t2_a64_index_loop(Imap, 0, N, 0, 0, nil, nil, #{}),
            Nb = al_len(Bmap),
            Jtbls = case (xav_list_len(Fent) >= 6) of
                true -> al_nth(5, Fent);
                false -> nil
            end,
            Jmap = xav_t2_a64_jtbl_map(Jtbls, #{}),
            {values, Ok, Msg, InM} = xav_t2_tok_wl(
                "a64",
                [0],
                al_put(#{}, 0, Tmap0),
                #{},
                Nb,
                Bmap,
                Imap,
                nil,
                L2b,
                FnName,
                nil,
                Jmap,
                Cdefs,
                Rmap,
                ProSp,
                LblToAir,
                al_wrap((128 + al_wrap((Nb * 32))))
            ),
            case (not al_truthy(Ok)) of
                true -> {values, nil, Msg, #{}};
                false -> {values, true, "OK", xav_t2_snap_blocks("a64", 0, Nb, Bmap, Imap, L2b, InM, Cdefs, Rmap, ProSp, LblToAir, WantIdxs, #{})}
            end;
            false -> Ix = xav_index_fn(al_nth(4, Fent)),
            Bmap_1 = al_nth(2, Ix),
            Nb_1 = al_nth(3, Ix),
            L2b_1 = al_nth(4, Ix),
            Llist = al_nth(5, Ix),
            HasJtbl = ((xav_list_len(Fent) >= 6) andalso al_pairp(al_nth(5, Fent))),
            Jmap_1 = case al_truthy(HasJtbl) of
                true ->
                    {values, Jok, _Je, Jm, _Cl} = xav_amir_build_jtbl_map(al_nth(5, Fent), L2b_1, FnName, #{}, #{}),
                    case al_truthy(Jok) of
                        true -> Jm;
                        false -> #{}
                    end;
                false -> #{}
            end,
            {values, Ok_1, Msg_1, InM_1} = xav_t2_tok_wl(
                "x64",
                [0],
                al_put(#{}, 0, Tmap0),
                #{},
                Nb_1,
                Bmap_1,
                Imap,
                Llist,
                L2b_1,
                FnName,
                HasJtbl,
                Jmap_1,
                Cdefs,
                Rmap,
                ProSp,
                LblToAir,
                al_wrap((128 + al_wrap((Nb_1 * 32))))
            ),
            case (not al_truthy(Ok_1)) of
                true -> {values, nil, Msg_1, #{}};
                false ->
                    {values, true, "OK", xav_t2_snap_blocks(
    "x64",
    0,
    Nb_1,
    Bmap_1,
    Imap,
    L2b_1,
    InM_1,
    Cdefs,
    Rmap,
    ProSp,
    LblToAir,
    WantIdxs,
    #{}
)}
            end
        end
    end.

%% Collect all store instruction indices from `(calls ...)` records into a set for token snapshotting.
% local
xav_t2_collect_store_idxs(Recs, Acc) ->
    case (not (is_list(Recs) andalso Recs =/= [])) of
        true -> Acc;
        false ->
            Rec = al_car(Recs),
            xav_t2_collect_store_idxs(
                al_cdr(Recs),
                case ((is_list(Rec) andalso Rec =/= []) andalso (xav_list_len(Rec) >= 3)) of
                    true -> xav_t2_collect_slot_idxs(al_cdr(al_cdr(al_cdr(Rec))), Acc);
                    false -> Acc
                end
            )
    end.

%% Helper for xav-t2-collect-store-idxs over one call's slot list `(J AIR-VID MACH-IDX)`.
% local
xav_t2_collect_slot_idxs(Slots, Acc) ->
    case (not (is_list(Slots) andalso Slots =/= [])) of
        true -> Acc;
        false ->
            S = al_car(Slots),
            xav_t2_collect_slot_idxs(
                al_cdr(Slots),
                case ((is_list(S) andalso S =/= []) andalso
                    (xav_list_len(S) =:= 3) andalso
                    al_truthy(fixnump(al_nth(2, S)))) of
                    true -> al_put(Acc, al_nth(2, S), true);
                    false -> Acc
                end
            )
    end.

%% Verify one `(CALL-IDX CALLEE M-CALL (J AIR-VID MACH-IDX) ...)` record against `imap`, matched AIR call `ac`, and
%% value-token snapshots `snaps`.
% local
% -spec xav_t2_check_one_call(string(), string(), any(), any(), any(), integer(), integer(), any(), any(), any(), any()) -> any().
xav_t2_check_one_call(Arch, FnName, Rec, Ac, Imap, N, OutBytes, Pset, Snaps, UsedC, UsedS) ->
    case (not ((is_list(Rec) andalso Rec =/= []) andalso
        (xav_list_len(Rec) >= 3) andalso
        al_truthy(fixnump(al_nth(0, Rec))) andalso
        al_truthy(fixnump(al_nth(2, Rec))))) of
        true -> {values, nil, (FnName ++ ": malformed tier2-v1 call record"), UsedC, UsedS};
        false ->
            Cidx = al_nth(0, Rec),
            Clbl = xav_air_id(al_nth(1, Rec)),
            Mc = al_nth(2, Rec),
            Slots = al_cdr(al_cdr(al_cdr(Rec))),
            Cins = case ((Cidx >= 0) andalso (Cidx < N)) of
                true -> al_at(Imap, Cidx);
                false -> nil
            end,
            MirTgt = case ((Arch =:= "a64") andalso
                (is_list(Cins) andalso Cins =/= []) andalso
                (al_car(Cins) =:= bl) andalso
                al_pairp(al_cdr(Cins))) of
                true -> xav_air_id(al_nth(1, Cins));
                false -> case ((not (Arch =:= "a64")) andalso
                    (is_list(Cins) andalso Cins =/= []) andalso
                    (al_car(Cins) =:= 9) andalso
                    al_pairp(al_cdr(Cins))) of
                    true -> xav_air_id(al_nth(1, Cins));
                    false -> nil
                end
            end,
            case ((Cidx < 0) orelse (Cidx >= N)) of
                true -> {values, nil, (FnName ++ ": tier2-v1 call index out of bounds"), UsedC, UsedS};
                false -> case maps:is_key(Cidx, UsedC) of
                    true -> {values, nil, (FnName ++ "@" ++ al_str(Cidx) ++ ": duplicate tier2-v1 call record"), UsedC, UsedS};
                    false -> case (MirTgt =:= nil orelse MirTgt =:= []) of
                        true -> {values, nil, (FnName ++ "@" ++ al_str(Cidx) ++ ": tier2-v1 call index is not a direct call"), UsedC, UsedS};
                        false -> case (not (Clbl =:= MirTgt)) of
                            true -> {values, nil, (FnName ++ "@" ++ al_str(Cidx) ++ ": tier2-v1 callee '" ++ Clbl ++ "' disagrees with MIR target '" ++ MirTgt ++ "'"), UsedC, UsedS};
                            false -> case ((not (Ac =:= nil orelse Ac =:= [])) andalso (not (Mc =:= al_nth(1, Ac)))) of
                                true -> {values, nil, (FnName ++ "@" ++ al_str(Cidx) ++ ": tier2-v1 M-CALL (" ++ al_str(Mc) ++ ") disagrees with AIR-L layout (" ++ al_str(al_nth(1, Ac)) ++ ")"), UsedC, UsedS};
                                false -> case ((Mc =< 0) orelse (al_wrap((Mc * 8)) > OutBytes) orelse (not (xav_list_len(Slots) =:= Mc))) of
                                    true -> {values, nil, (FnName ++ "@" ++ al_str(Cidx) ++ ": tier2-v1 call slot count mismatch or exceeds OUT-BYTES"), UsedC, UsedS};
                                    false -> {values, Ok, Msg, UsedS1} = xav_t2_check_call_slots(
                                        Arch,
                                        FnName,
                                        Slots,
                                        Cidx,
                                        Mc,
                                        case (Ac =:= nil orelse Ac =:= []) of
                                            true -> nil;
                                            false -> al_nth(2, Ac)
                                        end,
                                        Imap,
                                        Pset,
                                        Snaps,
                                        #{},
                                        #{},
                                        UsedS
                                    ),
                                    {values, Ok, Msg, al_put(UsedC, Cidx, true), UsedS1}
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Verify every `(J AIR-VID MACH-IDX)` slot of a Tier-2 call record, including full AIR-VID value-token checks.
% local
% -spec xav_t2_check_call_slots(string(), string(), any(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xav_t2_check_call_slots(Arch, FnName, Slots, Cidx, Mc, Svmap, Imap, AirToks, Snaps, Seen, TokVids, Used) ->
    case (not (is_list(Slots) andalso Slots =/= [])) of
        true -> {values, true, "OK", Used};
        false ->
            S = al_car(Slots),
            case (not ((is_list(S) andalso S =/= []) andalso
                (xav_list_len(S) =:= 3) andalso
                al_truthy(fixnump(al_nth(0, S))) andalso
                al_truthy(fixnump(al_nth(2, S))))) of
                true -> {values, nil, (FnName ++ ": malformed tier2-v1 call slot entry (expected (J AIR-VID MACH-IDX))"), Used};
                false ->
                    J = al_nth(0, S),
                    Vid = xav_air_id(al_nth(1, S)),
                    Sidx = al_nth(2, S),
                    ExpVid = case ((not (Svmap =:= nil orelse Svmap =:= [])) andalso maps:is_key(J, Svmap)) of
                        true -> maps:get(J, Svmap, nil);
                        false -> nil
                    end,
                    SrcP = case ((Sidx >= 0) andalso (Sidx < Cidx)) of
                        true -> xav_t2_out_store_src(Arch, al_at(Imap, Sidx), J);
                        false -> nil
                    end,
                    Tmap = case maps:is_key(Sidx, Snaps) of
                        true -> maps:get(Sidx, Snaps, nil);
                        false -> #{}
                    end,
                    Sk = case (SrcP =:= nil orelse SrcP =:= []) of
                        true -> "";
                        false ->
                            (case (al_car(SrcP) =:= "fp") of
    true -> "f:";
    false -> "g:"
end ++ al_str(al_cdr(SrcP)))
                    end,
                    Tok = case ((al_len(Sk) > 0) andalso maps:is_key(Sk, Tmap)) of
                        true -> maps:get(Sk, Tmap, nil);
                        false -> nil
                    end,
                    ExpTok = case maps:is_key(Vid, AirToks) of
                        true -> maps:get(Vid, AirToks, nil);
                        false -> nil
                    end,
                    case ((J < 0) orelse (J >= Mc)) of
                        true -> {values, nil, (FnName ++ ": tier2-v1 call slot index out of range: " ++ al_str(J)), Used};
                        false -> case maps:is_key(J, Seen) of
                            true -> {values, nil, (FnName ++ ": duplicate Tier-2 store to out slot " ++ al_str(J)), Used};
                            false -> case (is_list(ExpVid) andalso (not (Vid =:= ExpVid))) of
                                true -> {values, nil, (FnName ++ "@" ++ al_str(Cidx) ++ ": slot " ++ al_str(J) ++ " AIR-VID '" ++ Vid ++ "' disagrees with AIR-L arg '" ++ ExpVid ++ "'"), Used};
                                false -> case ((Sidx < 0) orelse (Sidx >= Cidx)) of
                                    true -> {values, nil, (FnName ++ ": Tier-2 store not before its call"), Used};
                                    false -> case (SrcP =:= nil orelse SrcP =:= []) of
                                        true -> {values, nil, (FnName ++ "@" ++ al_str(Sidx) ++ ": instruction is not a Tier-2 store to [sp + 8*J]"), Used};
                                        false -> case (not al_truthy(xav_t2_no_bar_p(Arch, Imap, al_wrap((Sidx + 1)), Cidx))) of
                                            true -> {values, nil, (FnName ++ "@" ++ al_str(Sidx) ++ ": sp change or control transfer between Tier-2 store and call"), Used};
                                            false -> case (not is_list(ExpTok)) of
                                                true -> {values, nil, (FnName ++ "@" ++ al_str(Sidx) ++ ": Tier-2 out slot " ++ al_str(J) ++ " has unmodeled AIR value '" ++ Vid ++ "'"), Used};
                                                false -> case (not al_truthy(xav_t2_tok_match_p(Tok, ExpTok))) of
                                                    true -> {values, nil, (FnName ++ "@" ++ al_str(Sidx) ++ ": Tier-2 out slot " ++ al_str(J) ++ " stores token '" ++ case is_list(Tok) of
    true -> Tok;
    false -> "<undef>"
end ++ "', expected '" ++ ExpTok ++ "' for '" ++ Vid ++ "'"), Used};
                                                    false -> xav_t2_check_call_slots(
                                                        Arch,
                                                        FnName,
                                                        al_cdr(Slots),
                                                        Cidx,
                                                        Mc,
                                                        Svmap,
                                                        Imap,
                                                        AirToks,
                                                        Snaps,
                                                        al_put(Seen, J, true),
                                                        TokVids,
                                                        al_put(Used, Sidx, true)
                                                    )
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

%% Verify all `(calls ...)` records against derived `air-calls` (1-to-1) and reject any stray `[sp + 8*J]` store.
% local
% -spec xav_t2_check_calls(string(), string(), any(), any(), integer(), integer(), any(), any(), any()) -> any().
xav_t2_check_calls(Arch, FnName, Cs, AirCalls, OutBytes, TotBytes, Imap, Pset, Snaps) ->
    case (not ((is_list(Cs) andalso Cs =/= []) andalso (xav_air_id(al_car(Cs)) =:= "calls"))) of
        true -> {values, nil, (FnName ++ ": malformed tier2-v1 calls clause")};
        false ->
            Recs = al_cdr(Cs),
            N = al_len(Imap),
            ExpCnt = xav_list_len(AirCalls),
            case ((OutBytes > 0) andalso (TotBytes < OutBytes)) of
                true -> {values, nil, (FnName ++ ": frame tot-bytes smaller than Tier-2 OUT-BYTES")};
                false -> case (not (xav_list_len(Recs) =:= ExpCnt)) of
                    true -> {values, nil, (FnName ++ ": tier2-v1 calls count (" ++ al_str(xav_list_len(Recs)) ++ ") disagrees with derived AIR-L Tier-2 call count (" ++ al_str(ExpCnt) ++ ")")};
                    false -> {values, Ok, Msg, _Uc, Used} = xav_t2_check_calls_loop(Arch, FnName, Recs, AirCalls, Imap, N, OutBytes, Pset, Snaps, #{}, #{}),
                    case (not al_truthy(Ok)) of
                        true -> {values, nil, Msg};
                        false -> xav_t2_check_no_stray_out_stores(Arch, FnName, Imap, 0, N, OutBytes, Used)
                    end
                end
            end
    end.

%% Tail loop checking each `(calls ...)` record in `recs` paired with its derived AIR-L call spec `acs`.
% local
% -spec xav_t2_check_calls_loop(string(), string(), any(), any(), any(), integer(), integer(), any(), any(), any(), any()) -> any().
xav_t2_check_calls_loop(Arch, FnName, Recs, Acs, Imap, N, OutBytes, Pset, Snaps, Uc, Us) ->
    case (not (is_list(Recs) andalso Recs =/= [])) of
        true -> {values, true, "OK", Uc, Us};
        false ->
            Ac = case (is_list(Acs) andalso Acs =/= []) of
                true -> al_car(Acs);
                false -> nil
            end,
            {values, Ok, Msg, Uc1, Us1} = xav_t2_check_one_call(Arch, FnName, al_car(Recs), Ac, Imap, N, OutBytes, Pset, Snaps, Uc, Us),
            case (not al_truthy(Ok)) of
                true -> {values, nil, Msg, Uc1, Us1};
                false ->
                    xav_t2_check_calls_loop(
                        Arch,
                        FnName,
                        al_cdr(Recs),
                        case (is_list(Acs) andalso Acs =/= []) of
                            true -> al_cdr(Acs);
                            false -> nil
                        end,
                        Imap,
                        N,
                        OutBytes,
                        Pset,
                        Snaps,
                        Uc1,
                        Us1
                    )
            end
    end.

%% Reject any `[sp + disp]` overlapping `[0, out-bytes)` store at base `sp` depth not covered by `used` (ignoring
%% AArch64 temporary `(sub-i 31 31 16) (str-x 16 31 0)` scratch spills).
% local
% -spec xav_t2_check_no_stray_out_stores(string(), string(), any(), integer(), integer(), integer(), any()) -> any().
xav_t2_check_no_stray_out_stores(Arch, FnName, Imap, I, N, OutBytes, Used) ->
    case ((OutBytes =< 0) orelse (I >= N)) of
        true -> {values, true, "OK"};
        false -> case maps:is_key(I, Used) of
            true -> xav_t2_check_no_stray_out_stores(Arch, FnName, Imap, al_wrap((I + 1)), N, OutBytes, Used);
            false -> Ins = al_at(Imap, I),
            Prev = case (I > 0) of
                true -> al_at(Imap, al_wrap((I - 1)));
                false -> nil
            end,
            A64TmpSpill = ((Arch =:= "a64") andalso
                (Ins =:= ['str-x', 16, 31, 0]) andalso
                (Prev =:= ['sub-i', 31, 31, 16])),
            Hit = case (al_truthy(A64TmpSpill) orelse (not (is_list(Ins) andalso Ins =/= []))) of
                true -> nil;
                false -> case (Arch =:= "a64") of
                    true -> {values, IsSt, Base, Lo, Hi} = xav_t2_a64_store_span(Ins),
                    case al_truthy(IsSt) of
                        true ->
                            ((Base =:= 31) andalso (Lo < OutBytes) andalso (Hi > 0));
                        false -> nil
                    end;
                    false -> {values, Mk, Base_1, Disp, W} = xav_amir_mem_info(Ins),
                    (((Mk =:= 3) orelse (Mk =:= 4) orelse (Mk =:= 5)) andalso
                        (Base_1 =:= 4) andalso
                        (Disp < OutBytes) andalso
                        (al_wrap((Disp + W)) > 0))
                end
            end,
            case al_truthy(Hit) of
                true -> {values, nil, (FnName ++ "@" ++ al_str(I) ++ ": stray store into Tier-2 outgoing stack area")};
                false -> xav_t2_check_no_stray_out_stores(Arch, FnName, Imap, al_wrap((I + 1)), N, OutBytes, Used)
            end
        end
    end.

%% True when `imap` contains at least one call instruction (`bl`/`blr` on a64, op `9`/`59` on x64).
% local
% -spec xav_t2_has_any_call_p(string(), any(), integer(), integer()) -> boolean().
xav_t2_has_any_call_p(Arch, Imap, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Imap, I),
            case al_truthy(case (Arch =:= "a64") of
                true -> ((is_list(Ins) andalso Ins =/= []) andalso ((al_car(Ins) =:= bl) orelse (al_car(Ins) =:= blr)));
                false -> ((is_list(Ins) andalso Ins =/= []) andalso ((al_car(Ins) =:= 9) orelse (al_car(Ins) =:= 59)))
            end) of
                true -> true;
                false -> xav_t2_has_any_call_p(Arch, Imap, al_wrap((I + 1)), N)
            end
    end.

%% Reject any TC `mv-count` (216), `mv-roots` (232..263), non-zero `mv-marker` (224), or zero `mv-marker` clear in a
%% call-free `raw-mv` function (where no dynamic MV call exists).
% local
% -spec xav_t2_check_raw_mv_no_tc(string(), string(), any(), integer(), integer()) -> any().
xav_t2_check_raw_mv_no_tc(Arch, FnName, Imap, I, N) ->
    HasCall = xav_t2_has_any_call_p(Arch, Imap, 0, N),
    xav_t2_check_raw_mv_no_tc_loop(Arch, FnName, Imap, I, N, HasCall).

%% Tail loop of xav-t2-check-raw-mv-no-tc.
% local
% -spec xav_t2_check_raw_mv_no_tc_loop(string(), string(), any(), integer(), integer(), boolean()) -> any().
xav_t2_check_raw_mv_no_tc_loop(Arch, FnName, Imap, I, N, HasCall) ->
    case (I >= N) of
        true -> {values, true, "OK"};
        false ->
            Ins = al_at(Imap, I),
            Hit = case (not (is_list(Ins) andalso Ins =/= [])) of
                true -> nil;
                false -> case (Arch =:= "a64") of
                    true -> {values, IsSt, Base, Lo, Hi} = xav_t2_a64_store_span(Ins),
                    case (al_truthy(IsSt) andalso (Base =:= 28) andalso (Lo < 264) andalso (Hi > 216)) of
                        true ->
                            (not (al_truthy(HasCall) andalso
    ((al_car(Ins) =:= 'str-x') orelse (al_car(Ins) =:= 'stur-x')) andalso
    (al_nth(1, Ins) =:= 31) andalso
    (Lo =:= 224)));
                        false -> nil
                    end;
                    false -> case ((al_car(Ins) =:= 71) andalso
                        (xav_list_len(Ins) >= 3) andalso
                        al_truthy(fixnump(al_nth(1, Ins))) andalso
                        (al_nth(1, Ins) < 264) andalso
                        (al_wrap((al_nth(1, Ins) + 8)) > 216)) of
                        true -> Off = al_nth(1, Ins),
                        Reg = al_nth(2, Ins),
                        Prev = case (I > 0) of
                            true -> al_at(Imap, al_wrap((I - 1)));
                            false -> nil
                        end,
                        ZeroClr = case al_truthy(HasCall) of
                            true ->
                                ((Off =:= 224) andalso (Prev =:= [163, Reg, Reg]));
                            false -> nil
                        end,
                        (not al_truthy(ZeroClr));
                        false -> case ((al_car(Ins) =:= 150) andalso
                            (xav_list_len(Ins) >= 3) andalso
                            al_truthy(fixnump(al_nth(1, Ins))) andalso
                            (al_nth(1, Ins) < 264) andalso
                            (al_wrap((al_nth(1, Ins) + 8)) > 216)) of
                            true -> (not (al_truthy(HasCall) andalso (al_nth(1, Ins) =:= 224) andalso (al_nth(2, Ins) =:= 0)));
                            false -> nil
                        end
                    end
                end
            end,
            case al_truthy(Hit) of
                true -> {values, nil, (FnName ++ "@" ++ al_str(I) ++ ": raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263)")};
                false -> xav_t2_check_raw_mv_no_tc_loop(Arch, FnName, Imap, al_wrap((I + 1)), N, HasCall)
            end
    end.

%% True when AIR-L function `afn` requires Tier-2 or `raw-mv` evidence.
% local
% -spec xav_t2_air_fn_needs_ev_p(string(), any()) -> boolean().
xav_t2_air_fn_needs_ev_p(Arch, Afn) ->
    case (Afn =:= nil orelse Afn =:= []) of
        true -> nil;
        false ->
            Parts = xav_t2_air_fn_parts(Afn),
            case (Parts =:= nil orelse Parts =:= []) of
                true -> nil;
                false ->
                    Attrs = al_nth(2, Parts),
                    Acalls = xav_t2_scan_air_calls(Arch, al_nth(3, Parts), nil, 0, nil),
                    case xav_t2_conv_has_p(Attrs, "raw-f64-v2") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case xav_t2_conv_has_p(Attrs, "raw-mv") of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case al_pairp(al_nth(0, Acalls)) of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            al_nth(2, Acalls)
                                    end
                            end
                    end
            end
    end.

%% Core Tier-2 + raw-mv verifier for one bound MIR entry `fent` against its bound AIR-L function `afn`.
% local
% -spec xav_tier2_verify_bound(string(), list(), any(), any(), boolean(), boolean(), any()) -> {boolean(), string()}.
xav_tier2_verify_bound(Arch, Fent, Imap, Afn, V2P, HasLmod, LblToAir) ->
    Flen = xav_list_len(Fent),
    FnName = case ((is_list(Fent) andalso Fent =/= []) andalso is_list(al_nth(0, Fent))) of
        true -> al_nth(0, Fent);
        false -> "?"
    end,
    TotBytes = case ((is_list(Fent) andalso Fent =/= []) andalso
        (Flen >= 3) andalso
        al_truthy(fixnump(al_nth(2, Fent)))) of
        true -> al_nth(2, Fent);
        false -> 0
    end,
    NeedT2 = case case al_truthy(V2P) of true -> HasLmod; false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xav_t2_air_fn_needs_ev_p(Arch, Afn)
    end,
    case ((Flen < 7) andalso al_truthy(NeedT2)) of
        true -> {values, nil, (FnName ++ ": missing required (ev 1 (tier2-v1 ...)) evidence")};
        false -> case (Flen < 7) of
            true -> {values, true, "OK"};
            false -> T2 = xav_t2_find_section(al_nth(6, Fent)),
            case ((T2 =:= nil orelse T2 =:= []) andalso (not al_truthy(NeedT2))) of
                true -> {values, true, "OK"};
                false -> case (T2 =:= nil orelse T2 =:= []) of
                    true -> {values, nil, (FnName ++ ": (ev 1 ...) evidence missing required (tier2-v1 ...) section")};
                    false -> case (not (xav_list_len(T2) =:= 7)) of
                        true -> {values, nil, (FnName ++ ": malformed (tier2-v1 ...) section (expected 7 elements)")};
                        false -> Sig = al_nth(1, T2),
                        LayCl = al_nth(2, T2),
                        MIn = al_nth(3, T2),
                        OutB = al_nth(4, T2),
                        Ec = al_nth(5, T2),
                        Cs = al_nth(6, T2),
                        SigOk = ((is_list(Sig) andalso Sig =/= []) andalso
                            (xav_list_len(Sig) =:= 4) andalso
                            (xav_air_id(al_car(Sig)) =:= "sig") andalso
                            al_pairp(al_nth(1, Sig)) andalso
                            (xav_air_id(al_car(al_nth(1, Sig))) =:= "params") andalso
                            al_pairp(al_nth(2, Sig)) andalso
                            (xav_air_id(al_car(al_nth(2, Sig))) =:= "rets")),
                        LayOk = case (is_list(LayCl) andalso LayCl =/= []) of
                            true ->
                                case (xav_air_id(al_car(LayCl)) =:= "layout") of
                                    true ->
                                        case al_truthy(fixnump(MIn)) of true -> fixnump(OutB); false -> nil end;
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        case (not (al_truthy(SigOk) andalso al_truthy(LayOk))) of
                            true -> {values, nil, (FnName ++ ": malformed tier2-v1 sig/layout header")};
                            false -> case (Afn =:= nil orelse Afn =:= []) of
                                true -> SigConv = al_nth(3, Sig),
                                case ((not al_truthy(HasLmod)) andalso
                                    (xav_air_id(SigConv) =:= "legacy") andalso
                                    (MIn =:= 0) andalso
                                    (OutB =:= 0)) of
                                    true ->
                                        Recomp = xav_t2_recompute_layout(Arch, SigConv, al_cdr(al_nth(1, Sig))),
                                        case al_truthy(xav_t2_layout_eq_p(al_cdr(LayCl), al_car(Recomp))) of
                                            true -> {values, true, "OK"};
                                            false -> {values, nil, (FnName ++ ": tier2-v1 layout disagrees with recomputed signature layout")}
                                        end;
                                    false -> {values, nil, (FnName ++ ": tier2-v1 evidence requires a bound AIR-L function")}
                                end;
                                false -> Parts = xav_t2_air_fn_parts(Afn),
                                AirPreps = al_nth(0, Parts),
                                AirRreps = al_nth(1, Parts),
                                AirConv = xav_t2_air_conv(al_nth(2, Parts)),
                                AirBlks = al_nth(3, Parts),
                                SigPreps = al_cdr(al_nth(1, Sig)),
                                SigRreps = al_cdr(al_nth(2, Sig)),
                                SigConv_1 = al_nth(3, Sig),
                                Recomp_1 = xav_t2_recompute_layout(Arch, AirConv, AirPreps),
                                ExpRows = al_car(Recomp_1),
                                ExpMin = al_cdr(Recomp_1),
                                Acalls = xav_t2_scan_air_calls(Arch, AirBlks, nil, 0, nil),
                                AirCallList = al_nth(0, Acalls),
                                ExpOb = xav_t2_bytes(al_nth(1, Acalls)),
                                Pinfo = case (ExpMin =:= 0) of
                                    true -> nil;
                                    false -> xav_t2_in_param_info(al_nth(2, Afn), ExpRows, AirBlks, #{}, #{}, 0)
                                end,
                                SlotM = case (Pinfo =:= nil orelse Pinfo =:= []) of
                                    true -> #{};
                                    false -> al_nth(0, Pinfo)
                                end,
                                LiveIn = case (Pinfo =:= nil orelse Pinfo =:= []) of
                                    true -> 0;
                                    false -> al_nth(2, Pinfo)
                                end,
                                case (not (al_truthy(xav_t2_reps_eq_p(SigPreps, AirPreps)) andalso
                                    al_truthy(xav_t2_reps_eq_p(SigRreps, AirRreps)) andalso
                                    al_truthy(xav_t2_conv_eq_p(SigConv_1, AirConv)))) of
                                    true -> {values, nil, (FnName ++ ": tier2-v1 sig disagrees with bound AIR-L function header")};
                                    false -> case (not al_truthy(xav_t2_layout_eq_p(al_cdr(LayCl), ExpRows))) of
                                        true -> {values, nil, (FnName ++ ": tier2-v1 layout disagrees with recomputed signature layout")};
                                        false -> case (not (MIn =:= ExpMin)) of
                                            true -> {values, nil, (FnName ++ ": tier2-v1 M-IN disagrees with recomputed layout")};
                                            false -> case al_truthy(al_nth(2, Acalls)) of
                                                true -> {values, nil, (FnName ++ ": forbidden Tier-2 tailcall in AIR-L")};
                                                false -> case (not (OutB =:= ExpOb)) of
                                                    true -> {values, nil, (FnName ++ ": tier2-v1 OUT-BYTES disagrees with derived AIR-L Tier-2 calls")};
                                                    false -> RawMvP = xav_t2_conv_has_p(AirConv, "raw-mv"),
                                                    NeedImap = case (MIn > 0) of
                                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                        _ ->
                                                            case (OutB > 0) of
                                                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                                _ ->
                                                                    case (is_list(AirCallList) andalso AirCallList =/= []) of
                                                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                                        _ ->
                                                                            case RawMvP of
                                                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                                                _ ->
                                                                                    case ((is_list(Cs) andalso Cs =/= []) andalso al_pairp(al_cdr(Cs))) of
                                                                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                                                        _ ->
                                                                                            case (is_list(Ec) andalso Ec =/= []) of true -> xav_t2_at_least_p(Ec, 4); false -> nil end
                                                                                    end
                                                                            end
                                                                    end
                                                            end
                                                    end,
                                                    Imap1 = case (not al_truthy(NeedImap)) of
                                                        true -> al_vec([]);
                                                        false -> case (is_tuple(Imap) andalso element(1, Imap) =:= al_vec) of
                                                            true -> Imap;
                                                            false -> Ins = case ((is_list(Fent) andalso Fent =/= []) andalso (Flen >= 5)) of
                                                                true -> al_nth(4, Fent);
                                                                false -> nil
                                                            end,
                                                            case (is_list(Ins) andalso Ins =/= []) of
                                                                true -> xav_t2_list_to_vec(Ins);
                                                                false -> al_vec([])
                                                            end
                                                        end
                                                    end,
                                                    {values, Ok1, Msg1, Cdefs} = xav_t2_check_entry(Arch, FnName, Ec, MIn, LiveIn, SlotM, Imap1),
                                                    case (not al_truthy(Ok1)) of
                                                        true -> {values, nil, Msg1};
                                                        false ->
                                                            WantS = case ((is_list(Cs) andalso Cs =/= []) andalso
                                                                al_pairp(al_cdr(Cs)) andalso
                                                                (xav_air_id(al_car(Cs)) =:= "calls")) of
                                                                true -> xav_t2_collect_store_idxs(al_cdr(Cs), #{});
                                                                false -> #{}
                                                            end,
                                                            HasWs = (al_len(WantS) > 0),
                                                            Rmap = case al_truthy(HasWs) of
                                                                true -> xav_t2_rodata_map(al_nth(6, Fent));
                                                                false -> #{}
                                                            end,
                                                            ProSp = case (not al_truthy(HasWs)) of
                                                                true -> nil;
                                                                false -> xav_t2_prove_frame_sp(Arch, Imap1, 0, al_len(Imap1), nil, nil, true, nil)
                                                            end,
                                                            Tmap0 = case (not al_truthy(HasWs)) of
                                                                true -> #{};
                                                                false ->
                                                                    xav_t2_seed_entry_tokens(
                                                                        Arch,
                                                                        al_nth(2, Afn),
                                                                        ExpRows,
                                                                        al_put(al_put(#{}, "hclean", "1"), "f64clean", "1")
                                                                    )
                                                            end,
                                                            {values, OkS, MsgS, Snaps} = case (not al_truthy(HasWs)) of
                                                                true -> {values, true, "OK", #{}};
                                                                false -> xav_t2_run_tokens_cfg(Arch, FnName, Fent, Imap1, Cdefs, Rmap, ProSp, LblToAir, WantS, Tmap0)
                                                            end,
                                                            case (not al_truthy(OkS)) of
                                                                true -> {values, nil, MsgS};
                                                                false ->
                                                                    AirToks = case (is_list(AirCallList) andalso AirCallList =/= []) of
                                                                        true -> xav_t2_build_air_tokens(al_nth(2, Afn), AirBlks);
                                                                        false -> #{}
                                                                    end,
                                                                    {values, Ok2, Msg2} = xav_t2_check_calls(Arch, FnName, Cs, AirCallList, OutB, TotBytes, Imap1, AirToks, Snaps),
                                                                    case (not al_truthy(Ok2)) of
                                                                        true -> {values, nil, Msg2};
                                                                        false -> case al_truthy(RawMvP) of
                                                                            true -> xav_t2_check_raw_mv_no_tc(Arch, FnName, Imap1, 0, al_len(Imap1));
                                                                            false -> {values, true, "OK"}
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

%% Fill mutable `!vec` `v` from index `i` with elements of list `xs` in O(N) in place.
% local
% !unique: V: (!vec any)
% -spec xav_t2_fill_vec(any(), list(any()), integer()) -> list().
xav_t2_fill_vec(Xs, V, I) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> V;
        false -> xav_t2_fill_vec(al_cdr(Xs), al_put(V, I, al_car(Xs)), al_wrap((I + 1)))
    end.

%% Convert proper list `xs` into a vector of the same elements in O(N).
% local
% -spec xav_t2_list_to_vec(any()) -> list().
xav_t2_list_to_vec(Xs) ->
    N = xav_list_len(Xs),
    case (N =< 0) of
        true -> al_vec([]);
        false -> xav_t2_fill_vec(Xs, al_vec(lists:duplicate(N, nil)), 0)
    end.

%% Count leading GPR `val` return lanes in `rreps` (ignoring `f64` lanes, stopping at any non-`val` GPR like `i64`).
% local
% -spec xav_t2_raw_mv_val_prefix(any(), integer()) -> integer().
xav_t2_raw_mv_val_prefix(Rreps, Acc) ->
    case (not (is_list(Rreps) andalso Rreps =/= [])) of
        true -> Acc;
        false ->
            Id = xav_air_id(al_car(Rreps)),
            case ((Id =:= "f64") orelse (Id =:= "f32")) of
                true -> xav_t2_raw_mv_val_prefix(al_cdr(Rreps), Acc);
                false -> case (Id =:= "val") of
                    true -> xav_t2_raw_mv_val_prefix(al_cdr(Rreps), al_wrap((Acc + 1)));
                    false -> Acc
                end
            end
    end.

%% Bitmask of the first `nv` x86-64 GPR return registers (`rax=0, rdx=2, rcx=1, r8=8`).
% local
% -spec xav_t2_x64_ret_mask(integer()) -> integer().
xav_t2_x64_ret_mask(Nv) ->
    case (Nv =< 0) of
        true -> 0;
        false -> case (Nv =:= 1) of
            true -> 1;
            false -> case (Nv =:= 2) of
                true -> 5;
                false -> case (Nv =:= 3) of
                    true -> 7;
                    false -> 263
                end
            end
        end
    end.

%% Bitmask of incoming x86-64 GPR argument registers for `ng` GPR parameters (`rdi=7, rsi=6, rdx=2, rcx=1, r8=8, r9=9`).
% local
% -spec xav_t2_x64_entry_gpr_mask(any(), integer(), integer()) -> integer().
xav_t2_x64_entry_gpr_mask(Preps, Gi, Acc) ->
    case ((not (is_list(Preps) andalso Preps =/= [])) orelse (Gi >= 6)) of
        true -> Acc;
        false -> case (al_truthy(xav_t2_rep_fp_p(al_car(Preps))) orelse al_truthy(xav_t2_rep_simd_p(al_car(Preps)))) of
            true -> xav_t2_x64_entry_gpr_mask(al_cdr(Preps), Gi, Acc);
            false -> xav_t2_x64_entry_gpr_mask(
                al_cdr(Preps),
                al_wrap((Gi + 1)),
                (Acc bor al_wrap((1 bsl (xav_t2_x64_gpr_arg(Gi) band 63))))
            )
        end
    end.

%% Intersect two frame-slot sets (`disp -> t`).
% local
xav_t2_set_inter(Ks, A, B, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xav_t2_set_inter(
                al_cdr(Ks),
                A,
                B,
                case maps:is_key(K, B) of
                    true -> al_put(Acc, K, true);
                    false -> Acc
                end
            )
    end.

%% Update must-defined GPR bitmask `defs` across x86-64 direct call `(9 tgt)` using `cand`, `mvmin`, and `(rax-only . cca-set)`.
% local
% -spec xav_t2_x64_call_defs(any(), integer(), any(), any(), any()) -> integer().
xav_t2_x64_call_defs(Tgt, Defs, Cand, Mvmin, RtP) ->
    case (Tgt =:= "rt_x64_wr_slow") of
        true -> (Defs band 63487);
        false -> case (is_list(Tgt) andalso maps:is_key(Tgt, al_car(RtP))) of
            true -> (Defs bor 1);
            false -> case (is_list(Tgt) andalso maps:is_key(Tgt, al_cdr(RtP))) of
                true -> ((Defs band 65465) bor 1);
                false -> case (is_list(Tgt) andalso al_truthy(xav_str_ends_with_p(Tgt, "$f64"))) of
                    true -> (Defs band 61480);
                    false -> Ntgt = case is_list(Tgt) of
                        true -> xav_norm_callee_fn(Tgt);
                        false -> nil
                    end,
                    C1 = case (is_list(Ntgt) andalso maps:is_key(Ntgt, Cand)) of
                        true -> maps:get(Ntgt, Cand, nil);
                        false -> 1
                    end,
                    C2 = case (is_list(Ntgt) andalso maps:is_key(Ntgt, Mvmin)) of
                        true -> maps:get(Ntgt, Mvmin, nil);
                        false -> 1
                    end,
                    Cnv = case (C1 > C2) of
                        true -> C1;
                        false -> C2
                    end,
                    ((Defs band 61480) bor xav_t2_x64_ret_mask(Cnv))
                end
            end
        end
    end.

%% Step must-defined GPR bitmask `defs` and must-written `[rbp+disp]` frame-slot set `slots` through x86-64 basic
%% block `[i, end)` under candidate `raw-mv` map `cand` and already-verified `mvmin`. Returns `(values ok out-defs out-slots)`.
% local
% -spec xav_t2_cfg_blk_step(any(), integer(), integer(), integer(), integer(), any(), any(), any(), any()) -> {boolean(), integer(), map()}.
xav_t2_cfg_blk_step(Imap, I, End, Need, Defs, Slots, Cand, Mvmin, RtP) ->
    case (I >= End) of
        true -> {values, true, Defs, Slots};
        false ->
            Ins = al_at(Imap, I),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> -1
            end,
            case (Op =:= 21) of
                true -> case ((Defs band Need) =:= Need) of
                    true -> xav_t2_cfg_blk_step(Imap, al_wrap((I + 1)), End, Need, Defs, Slots, Cand, Mvmin, RtP);
                    false -> {values, nil, Defs, Slots}
                end;
                false -> case (Op =:= 9) of
                    true -> Tgt = case (al_pairp(al_cdr(Ins)) andalso is_list(al_nth(1, Ins))) of
                        true -> al_nth(1, Ins);
                        false -> nil
                    end,
                    D1 = xav_t2_x64_call_defs(Tgt, Defs, Cand, Mvmin, RtP),
                    xav_t2_cfg_blk_step(Imap, al_wrap((I + 1)), End, Need, D1, Slots, Cand, Mvmin, RtP);
                    false -> case (Op =:= 59) of
                        true -> xav_t2_cfg_blk_step(
                            Imap,
                            al_wrap((I + 1)),
                            End,
                            Need,
                            ((Defs band 61480) bor 1),
                            Slots,
                            Cand,
                            Mvmin,
                            RtP
                        );
                        false -> case ((Op =:= 141) andalso
                            (xav_list_len(Ins) >= 2) andalso
                            al_truthy(fixnump(al_nth(1, Ins))) andalso
                            (I > 0) andalso
                            al_truthy(begin
                                Prev = al_at(Imap, al_wrap((I - 1))),
                                ((is_list(Prev) andalso Prev =/= []) andalso
                                    (al_car(Prev) =:= 140) andalso
                                    (xav_list_len(Prev) >= 3) andalso
                                    (al_nth(2, Prev) =:= al_nth(1, Ins)))
                            end)) of
                            true -> Dst = al_nth(1, Ins),
                            D1_1 = (Defs bor al_wrap((1 bsl (Dst band 63)))),
                            xav_t2_cfg_blk_step(
                                Imap,
                                al_wrap((I + 1)),
                                End,
                                Need,
                                D1_1,
                                case (Dst =:= 5) of
                                    true -> #{};
                                    false -> Slots
                                end,
                                Cand,
                                Mvmin,
                                RtP
                            );
                            false -> case ((Op =:= 76) andalso
                                (xav_list_len(Ins) >= 4) andalso
                                (al_nth(1, Ins) =:= "le") andalso
                                al_truthy(fixnump(al_nth(2, Ins))) andalso
                                al_truthy(fixnump(al_nth(3, Ins))) andalso
                                (I > 0)) of
                                true -> Dst_1 = al_nth(2, Ins),
                                Src = al_nth(3, Ins),
                                Prev_1 = al_at(Imap, al_wrap((I - 1))),
                                MvK = case (Dst_1 =:= 2) of
                                    true -> 1;
                                    false -> case (Dst_1 =:= 1) of
                                        true -> 2;
                                        false -> case (Dst_1 =:= 8) of
                                            true -> 3;
                                            false -> -1
                                        end
                                    end
                                end,
                                MvCmov = ((MvK > 0) andalso
                                    (Prev_1 =:= [10, 11, MvK]) andalso
                                    (not ((Defs band al_wrap((1 bsl (Src band 63)))) =:= 0))),
                                D1_2 = case al_truthy(MvCmov) of
                                    true -> (Defs bor al_wrap((1 bsl (Dst_1 band 63))));
                                    false -> Defs
                                end,
                                xav_t2_cfg_blk_step(Imap, al_wrap((I + 1)), End, Need, D1_2, Slots, Cand, Mvmin, RtP);
                                false -> case ((Op =:= 3) andalso
                                    (xav_list_len(Ins) >= 4) andalso
                                    (al_nth(1, Ins) =:= 5) andalso
                                    al_truthy(fixnump(al_nth(2, Ins))) andalso
                                    al_truthy(fixnump(al_nth(3, Ins)))) of
                                    true -> Disp = al_nth(2, Ins),
                                    Src_1 = al_nth(3, Ins),
                                    Known = ((Defs bor 12304) band 65535),
                                    SrcOk = (not ((Known band al_wrap((1 bsl (Src_1 band 63)))) =:= 0)),
                                    S1 = case al_truthy(SrcOk) of
                                        true -> al_put(Slots, Disp, true);
                                        false -> maps:remove(Disp, Slots)
                                    end,
                                    xav_t2_cfg_blk_step(Imap, al_wrap((I + 1)), End, Need, Defs, S1, Cand, Mvmin, RtP);
                                    false -> case ((Op =:= 142) andalso
                                        (xav_list_len(Ins) >= 4) andalso
                                        (al_nth(1, Ins) =:= 5) andalso
                                        al_truthy(fixnump(al_nth(2, Ins)))) of
                                        true -> xav_t2_cfg_blk_step(
                                            Imap,
                                            al_wrap((I + 1)),
                                            End,
                                            Need,
                                            Defs,
                                            al_put(Slots, al_nth(2, Ins), true),
                                            Cand,
                                            Mvmin,
                                            RtP
                                        );
                                        false -> case ((Op =:= 2) andalso
                                            (xav_list_len(Ins) >= 4) andalso
                                            al_truthy(fixnump(al_nth(1, Ins))) andalso
                                            (al_nth(2, Ins) =:= 5) andalso
                                            al_truthy(fixnump(al_nth(3, Ins)))) of
                                            true -> Dst_2 = al_nth(1, Ins),
                                            Disp_1 = al_nth(3, Ins),
                                            Bit = al_wrap((1 bsl (Dst_2 band 63))),
                                            D1_3 = case maps:is_key(Disp_1, Slots) of
                                                true -> (Defs bor Bit);
                                                false -> (Defs band (Bit bxor 65535))
                                            end,
                                            xav_t2_cfg_blk_step(
                                                Imap,
                                                al_wrap((I + 1)),
                                                End,
                                                Need,
                                                D1_3,
                                                case (Dst_2 =:= 5) of
                                                    true -> #{};
                                                    false -> Slots
                                                end,
                                                Cand,
                                                Mvmin,
                                                RtP
                                            );
                                            false -> {values, Rm, Wm, _Xr, _Xw} = xav_amir_rw_masks(Ins),
                                            FullW = (not ((Op =:= 76) orelse (Op =:= 140) orelse (Op =:= 78) orelse (Op =:= 139) orelse (Op =:= 53))),
                                            Rm16 = (Rm band 65535),
                                            Wm16 = (Wm band 65535),
                                            Known_1 = ((Defs bor 12304) band 65535),
                                            UndefR = (Rm16 band (Known_1 bxor 65535)),
                                            D1_4 = case (al_truthy(FullW) andalso (UndefR =:= 0)) of
                                                true -> (Defs bor Wm16);
                                                false -> case (not (UndefR =:= 0)) of
                                                    true -> (Defs band (Wm16 bxor 65535));
                                                    false -> Defs
                                                end
                                            end,
                                            S1_1 = case (not ((Wm band 32) =:= 0)) of
                                                true -> #{};
                                                false -> Slots
                                            end,
                                            xav_t2_cfg_blk_step(Imap, al_wrap((I + 1)), End, Need, D1_4, S1_1, Cand, Mvmin, RtP)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Propagate `(out-defs . out-slots)` to every CFG successor in `succs` using must-def meet, returning `(values in-m wl)`.
% local
% -spec xav_t2_cfg_meet_succs(any(), integer(), any(), any(), any()) -> any().
xav_t2_cfg_meet_succs(Succs, OutDefs, OutSlots, InM, Wl) ->
    case (not (is_list(Succs) andalso Succs =/= [])) of
        true -> {values, InM, Wl};
        false ->
            S = al_car(Succs),
            case (not maps:is_key(S, InM)) of
                true ->
                    xav_t2_cfg_meet_succs(
                        al_cdr(Succs),
                        OutDefs,
                        OutSlots,
                        al_put(InM, S, al_cons(OutDefs, OutSlots)),
                        al_cons(S, Wl)
                    );
                false ->
                    Old = maps:get(S, InM, nil),
                    Od = al_car(Old),
                    Os = al_cdr(Old),
                    Nd = (Od band OutDefs),
                    Ns = xav_t2_set_inter(maps:keys(Os), Os, OutSlots, #{}),
                    case ((Nd =:= Od) andalso (al_len(Ns) =:= al_len(Os))) of
                        true -> xav_t2_cfg_meet_succs(al_cdr(Succs), OutDefs, OutSlots, InM, Wl);
                        false ->
                            xav_t2_cfg_meet_succs(
                                al_cdr(Succs),
                                OutDefs,
                                OutSlots,
                                al_put(InM, S, al_cons(Nd, Ns)),
                                al_cons(S, Wl)
                            )
                    end
            end
    end.

%% Forward must-def CFG worklist checking that every reachable `ret` defines all bits in `need`.
% local
% -spec xav_t2_cfg_wl(any(), any(), integer(), integer(), any(), any(), any(), any(), string(), boolean(), any(), any(), any(), any(), integer()) -> boolean().
xav_t2_cfg_wl(Wl, InM, Need, Nb, Bmap, Imap, Llist, L2b, FnName, HasJtbl, Jmap, Cand, Mvmin, RtP, Fuel) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false -> case (Fuel =< 0) of
            true -> nil;
            false -> B = al_car(Wl),
            Br = al_at(Bmap, B),
            St0 = maps:get(B, InM, nil),
            {values, Ok, OutD, OutS} = xav_t2_cfg_blk_step(Imap, al_car(Br), al_cdr(Br), Need, al_car(St0), al_cdr(St0), Cand, Mvmin, RtP),
            case (not al_truthy(Ok)) of
                true -> nil;
                false ->
                    {values, Succs, _Ij, Err, _Dt} = xav_amir_block_succs(B, Nb, Bmap, Imap, Llist, L2b, FnName, HasJtbl, Jmap),
                    case (not (Err =:= nil orelse Err =:= [])) of
                        true -> nil;
                        false ->
                            {values, InM1, Wl1} = xav_t2_cfg_meet_succs(Succs, OutD, OutS, InM, al_cdr(Wl)),
                            xav_t2_cfg_wl(
                                Wl1,
                                InM1,
                                Need,
                                Nb,
                                Bmap,
                                Imap,
                                Llist,
                                L2b,
                                FnName,
                                HasJtbl,
                                Jmap,
                                Cand,
                                Mvmin,
                                RtP,
                                al_wrap((Fuel - 1))
                            )
                    end
            end
        end
    end.

%% Seed every address-taken local label block `(15 dst lbl)` in `imap[i..n)` with zero must-def state `(0 . {})`
%% into `(values in-m wl)` so catch handlers and their post-join successors are checked by `xav-t2-cfg-wl`.
% local
% -spec xav_t2_seed_x64_addr_blks(any(), integer(), integer(), any(), any(), any()) -> any().
xav_t2_seed_x64_addr_blks(Imap, I, N, L2b, InM, Wl) ->
    case (I >= N) of
        true -> {values, InM, Wl};
        false ->
            Ins = al_at(Imap, I),
            Hb = xav_t2_inst_addr_blk("x64", Ins, L2b),
            case ((Hb >= 0) andalso (not maps:is_key(Hb, InM))) of
                true ->
                    xav_t2_seed_x64_addr_blks(
                        Imap,
                        al_wrap((I + 1)),
                        N,
                        L2b,
                        al_put(InM, Hb, al_cons(0, #{})),
                        al_cons(Hb, Wl)
                    );
                false -> xav_t2_seed_x64_addr_blks(Imap, al_wrap((I + 1)), N, L2b, InM, Wl)
            end
    end.

%% Path-sensitive CFG must-def check for x86-64 MIR entry `fe`: every path to every `ret` must define all `nv` GPR
%% return registers (`rax`, `rdx`, `rcx`, `r8`). Fails closed on missing `icache`, unresolved CFG edges, or fuel limit.
% local
% -spec xav_t2_x64_ret_paths_ok_p(string(), any(), integer(), integer(), any(), any(), any(), any()) -> boolean().
xav_t2_x64_ret_paths_ok_p(FnName, Fe, Nv, EntryM, Icache, Cand, Mvmin, RtP) ->
    IdxRes = case ((not (Icache =:= nil orelse Icache =:= [])) andalso maps:is_key(FnName, Icache)) of
        true -> maps:get(FnName, Icache, nil);
        false -> nil
    end,
    case (IdxRes =:= nil orelse IdxRes =:= []) of
        true -> nil;
        false ->
            Imap = al_nth(1, IdxRes),
            Bmap = al_nth(2, IdxRes),
            Nb = al_nth(3, IdxRes),
            L2b = al_nth(4, IdxRes),
            Llist = al_nth(5, IdxRes),
            HasJtbl = ((xav_list_len(Fe) >= 6) andalso al_pairp(al_nth(5, Fe))),
            Jmap = case al_truthy(HasJtbl) of
                true ->
                    {values, Jok, _Je, Jm, _Cl} = xav_amir_build_jtbl_map(al_nth(5, Fe), L2b, FnName, #{}, #{}),
                    case al_truthy(Jok) of
                        true -> Jm;
                        false -> #{}
                    end;
                false -> #{}
            end,
            Need = xav_t2_x64_ret_mask(Nv),
            case (Nb =< 0) of
                true -> nil;
                false ->
                    {values, InM0, Wl0} = xav_t2_seed_x64_addr_blks(Imap, 0, al_len(Imap), L2b, al_put(#{}, 0, al_cons(EntryM, #{})), [0]),
                    xav_t2_cfg_wl(
                        Wl0,
                        InM0,
                        Need,
                        Nb,
                        Bmap,
                        Imap,
                        Llist,
                        L2b,
                        FnName,
                        HasJtbl,
                        Jmap,
                        Cand,
                        Mvmin,
                        RtP,
                        al_wrap((64 + al_wrap((Nb * 16))))
                    )
            end
    end.

%% Collect candidate `raw-mv` entries from `fents` + bound `lmod` AIR-L headers: `(values cand meta)`.
% local
xav_t2_seed_mvmin_cands(Fents, PosAfns, Fmap, Cand, Meta) ->
    case (not (is_list(Fents) andalso Fents =/= [])) of
        true -> {values, Cand, Meta};
        false ->
            Fe = al_car(Fents),
            PosAfn = case (is_list(PosAfns) andalso PosAfns =/= []) of
                true -> al_car(PosAfns);
                false -> nil
            end,
            FnName = case ((is_list(Fe) andalso Fe =/= []) andalso is_list(al_nth(0, Fe))) of
                true -> al_nth(0, Fe);
                false -> nil
            end,
            case (not is_list(FnName)) of
                true ->
                    xav_t2_seed_mvmin_cands(
                        al_cdr(Fents),
                        case (is_list(PosAfns) andalso PosAfns =/= []) of
                            true -> al_cdr(PosAfns);
                            false -> nil
                        end,
                        Fmap,
                        Cand,
                        Meta
                    );
                false ->
                    {values, Ok, _Msg, Afn} = xav_t2_bind_one_air_fn(Fe, FnName, Fmap, PosAfn, true),
                    Parts = case (al_truthy(Ok) andalso (not (Afn =:= nil orelse Afn =:= []))) of
                        true -> xav_t2_air_fn_parts(Afn);
                        false -> nil
                    end,
                    AirConv = case (Parts =:= nil orelse Parts =:= []) of
                        true -> "legacy";
                        false -> xav_t2_air_conv(al_nth(2, Parts))
                    end,
                    Nv = case ((not (Parts =:= nil orelse Parts =:= [])) andalso
                        al_truthy(xav_t2_conv_has_p(AirConv, "raw-mv"))) of
                        true -> xav_t2_raw_mv_val_prefix(al_nth(1, Parts), 0);
                        false -> 0
                    end,
                    EntryM = case (Parts =:= nil orelse Parts =:= []) of
                        true -> 12304;
                        false -> (12304 bor xav_t2_x64_entry_gpr_mask(al_nth(0, Parts), 0, 0))
                    end,
                    xav_t2_seed_mvmin_cands(
                        al_cdr(Fents),
                        case (is_list(PosAfns) andalso PosAfns =/= []) of
                            true -> al_cdr(PosAfns);
                            false -> nil
                        end,
                        Fmap,
                        case (Nv >= 2) of
                            true -> al_put(Cand, FnName, Nv);
                            false -> Cand
                        end,
                        case (Nv >= 2) of
                            true -> al_cons([FnName, Nv, EntryM, Fe], Meta);
                            false -> Meta
                        end
                    )
            end
    end.

%% One greatest-fixpoint pruning pass of candidate `raw-mv` map `cand` via path-sensitive CFG must-def checks.
% local
% -spec xav_t2_mvmin_cfg_pass(any(), any(), any(), any(), any(), boolean()) -> any().
xav_t2_mvmin_cfg_pass(Meta, Cand, Mvmin, Icache, RtP, Chg) ->
    case (not (is_list(Meta) andalso Meta =/= [])) of
        true -> {values, Cand, Chg};
        false ->
            M = al_car(Meta),
            FnName = al_nth(0, M),
            case (not maps:is_key(FnName, Cand)) of
                true -> xav_t2_mvmin_cfg_pass(al_cdr(Meta), Cand, Mvmin, Icache, RtP, Chg);
                false -> case al_truthy(xav_t2_x64_ret_paths_ok_p(
                    FnName,
                    al_nth(3, M),
                    al_nth(1, M),
                    al_nth(2, M),
                    Icache,
                    Cand,
                    Mvmin,
                    RtP
                )) of
                    true -> xav_t2_mvmin_cfg_pass(al_cdr(Meta), Cand, Mvmin, Icache, RtP, Chg);
                    false -> xav_t2_mvmin_cfg_pass(al_cdr(Meta), maps:remove(FnName, Cand), Mvmin, Icache, RtP, true)
                end
            end
    end.

%% Iterate path-sensitive CFG must-def pruning to its greatest fixpoint (fails closed to empty map on fuel exhaustion).
% local
% -spec xav_t2_mvmin_cfg_fix(any(), any(), any(), any(), any(), integer()) -> any().
xav_t2_mvmin_cfg_fix(Meta, Cand, Mvmin, Icache, RtP, Steps) ->
    case (Steps =< 0) of
        true -> #{};
        false ->
            {values, C2, Chg} = xav_t2_mvmin_cfg_pass(Meta, Cand, Mvmin, Icache, RtP, nil),
            case al_truthy(Chg) of
                true -> xav_t2_mvmin_cfg_fix(Meta, C2, Mvmin, Icache, RtP, al_wrap((Steps - 1)));
                false -> C2
            end
    end.

%% Merge verified `raw-mv` counts from `cand` into `mvmin` (taking max per function).
% local
xav_t2_merge_mvmin(Ks, Cand, Mvmin) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> Mvmin;
        false ->
            K = al_car(Ks),
            Nv = maps:get(K, Cand, nil),
            Cur = al_map_get_or(Mvmin, K, 0),
            xav_t2_merge_mvmin(
                al_cdr(Ks),
                Cand,
                case (Nv > Cur) of
                    true -> al_put(Mvmin, K, Nv);
                    false -> Mvmin
                end
            )
    end.

%% Collect direct/indirect/conditional tailcall targets of x86-64 MIR `imap` (`op 5/6/7/8` to any non-local non-trap
%% target, or non-jump-table `op 60` as `'indirect`); targets outside `fset` (such as `rt_*` helpers) record `'indirect`.
% local
% -spec xav_t2_x64_tail_edges(any(), integer(), integer(), any(), any(), any()) -> any().
xav_t2_x64_tail_edges(Imap, I, N, L2b, Fset, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Imap, I),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> -1
            end,
            case ((Op =:= 5) orelse (Op =:= 6) orelse (Op =:= 7) orelse (Op =:= 8)) of
                true -> Tgt = case ((Op =:= 5) orelse (Op =:= 6)) of
                    true -> case (xav_list_len(Ins) >= 3) of
                        true -> al_nth(2, Ins);
                        false -> nil
                    end;
                    false -> case al_pairp(al_cdr(Ins)) of
                        true -> al_nth(1, Ins);
                        false -> nil
                    end
                end,
                case ((Tgt =:= nil orelse Tgt =:= []) orelse
                    maps:is_key(xav_lbl_key(Tgt), L2b) orelse
                    al_truthy(xav_trap_label_p(Tgt))) of
                    true -> xav_t2_x64_tail_edges(Imap, al_wrap((I + 1)), N, L2b, Fset, Acc);
                    false -> case (is_list(Tgt) andalso maps:is_key(Tgt, Fset)) of
                        true -> xav_t2_x64_tail_edges(Imap, al_wrap((I + 1)), N, L2b, Fset, al_cons(Tgt, Acc));
                        false -> xav_t2_x64_tail_edges(Imap, al_wrap((I + 1)), N, L2b, Fset, al_cons(indirect, Acc))
                    end
                end;
                false -> case (Op =:= 60) of
                    true -> {values, _Jl, Tlbl} = xav_amir_jtbl_load_site(Imap, 0, al_wrap((I - 1)), xav_i1(Ins), 3),
                    case (Tlbl =:= nil orelse Tlbl =:= []) of
                        true -> xav_t2_x64_tail_edges(Imap, al_wrap((I + 1)), N, L2b, Fset, al_cons(indirect, Acc));
                        false -> xav_t2_x64_tail_edges(Imap, al_wrap((I + 1)), N, L2b, Fset, Acc)
                    end;
                    false -> xav_t2_x64_tail_edges(Imap, al_wrap((I + 1)), N, L2b, Fset, Acc)
                end
            end
    end.

%% Collect `(fn-name . targets)` tail-edge list across `fents` using indexed `(imap, l2b)` from `icache`.
% local
xav_t2_collect_tail_edges(Fents, Fset, Icache, Acc) ->
    case (not (is_list(Fents) andalso Fents =/= [])) of
        true -> Acc;
        false ->
            Fe = al_car(Fents),
            FnName = case ((is_list(Fe) andalso Fe =/= []) andalso is_list(al_nth(0, Fe))) of
                true -> al_nth(0, Fe);
                false -> nil
            end,
            IdxRes = case (is_list(FnName) andalso
                (not (Icache =:= nil orelse Icache =:= [])) andalso
                maps:is_key(FnName, Icache)) of
                true -> maps:get(FnName, Icache, nil);
                false -> nil
            end,
            Ts = case (IdxRes =:= nil orelse IdxRes =:= []) of
                true ->
                    case is_list(FnName) of
                        true -> [indirect];
                        false -> nil
                    end;
                false -> xav_t2_x64_tail_edges(al_nth(1, IdxRes), 0, al_nth(0, IdxRes), al_nth(4, IdxRes), Fset, nil)
            end,
            xav_t2_collect_tail_edges(
                al_cdr(Fents),
                Fset,
                Icache,
                case (Ts =:= nil orelse Ts =:= []) of
                    true -> Acc;
                    false -> al_cons(al_cons(FnName, Ts), Acc)
                end
            )
    end.

%% Minimum `mvmin` count across tailcall targets `ts` (indirect or unknown -> 1).
% local
% -spec xav_t2_mvmin_tcs(any(), any(), integer()) -> integer().
xav_t2_mvmin_tcs(Ts, Mvmin, Acc) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> Acc;
        false ->
            T0 = al_car(Ts),
            Ck = case is_list(T0) of
                true -> al_map_get_or(Mvmin, T0, 1);
                false -> 1
            end,
            xav_t2_mvmin_tcs(
                al_cdr(Ts),
                Mvmin,
                case (Ck < Acc) of
                    true -> Ck;
                    false -> Acc
                end
            )
    end.

%% One greatest-fixpoint pruning pass of `mvmin` over tail-call edges `edges`.
% local
% -spec xav_t2_mvmin_pass(any(), any(), boolean()) -> any().
xav_t2_mvmin_pass(Edges, Mvmin, Chg) ->
    case (not (is_list(Edges) andalso Edges =/= [])) of
        true -> {values, Mvmin, Chg};
        false ->
            E = al_car(Edges),
            Fn = al_car(E),
            Ov = al_map_get_or(Mvmin, Fn, 1),
            Nv = xav_t2_mvmin_tcs(al_cdr(E), Mvmin, Ov),
            case (Nv =:= Ov) of
                true -> xav_t2_mvmin_pass(al_cdr(Edges), Mvmin, Chg);
                false ->
                    xav_t2_mvmin_pass(
                        al_cdr(Edges),
                        case (Nv =< 1) of
                            true -> maps:remove(Fn, Mvmin);
                            false -> al_put(Mvmin, Fn, Nv)
                        end,
                        true
                    )
            end
    end.

%% Iterate `mvmin` tail-edge fixpoint to convergence (fails closed to empty map on fuel exhaustion).
% local
% -spec xav_t2_mvmin_fix(any(), any(), integer()) -> any().
xav_t2_mvmin_fix(Edges, Mvmin, Steps) ->
    case (Steps =< 0) of
        true -> #{};
        false ->
            {values, M2, Chg} = xav_t2_mvmin_pass(Edges, Mvmin, nil),
            case al_truthy(Chg) of
                true -> xav_t2_mvmin_fix(Edges, M2, al_wrap((Steps - 1)));
                false -> M2
            end
    end.

%% Build set of all MIR function names in `fents`.
% local
xav_t2_fn_name_set(Fents, Acc) ->
    case (not (is_list(Fents) andalso Fents =/= [])) of
        true -> Acc;
        false ->
            Fe = al_car(Fents),
            xav_t2_fn_name_set(
                al_cdr(Fents),
                case ((is_list(Fe) andalso Fe =/= []) andalso is_list(al_nth(0, Fe))) of
                    true -> al_put(Acc, al_nth(0, Fe), true);
                    false -> Acc
                end
            )
    end.

%% Augment `mvmin` map ONLY from bound AIR-L `raw-mv` headers whose CFG passes path-sensitive must-def checks along
%% every path to every `ret`, then re-run the tail-edge greatest fixpoint (never trusts dumped `tier2-v1` `sig`).
xav_t2_seed_raw_mv_mvmin(Fents, Lmod, Mvmin, Icache) ->
    Afns = xav_t2_lmod_funcs(Lmod),
    case ((Afns =:= nil orelse Afns =:= []) orelse (not (is_list(Fents) andalso Fents =/= []))) of
        true -> Mvmin;
        false ->
            Fmap = xav_t2_air_fn_map(Afns, #{}),
            PosOk = (xav_list_len(Fents) =:= xav_list_len(Afns)),
            {values, Cand0, Meta} = xav_t2_seed_mvmin_cands(
                Fents,
                case al_truthy(PosOk) of
                    true -> Afns;
                    false -> nil
                end,
                Fmap,
                #{},
                nil
            ),
            case (al_len(Cand0) =:= 0) of
                true -> Mvmin;
                false ->
                    RtP = al_cons(xav_rt_rax_only_set(), xav_rt_cca_preserve_set()),
                    Cand1 = xav_t2_mvmin_cfg_fix(Meta, Cand0, Mvmin, Icache, RtP, al_wrap((2 + al_len(Cand0)))),
                    M1 = xav_t2_merge_mvmin(maps:keys(Cand1), Cand1, Mvmin),
                    Fset = xav_t2_fn_name_set(Fents, #{}),
                    Edges = xav_t2_collect_tail_edges(Fents, Fset, Icache, nil),
                    case (Edges =:= nil orelse Edges =:= []) of
                        true -> M1;
                        false -> xav_t2_mvmin_fix(Edges, M1, al_wrap((2 + al_wrap((3 * xav_list_len(Fents))))))
                    end
            end
    end.

%% Verify Tier-2, raw-mv, AIR call-vs-callee `(abi ...)`, and fail-closed 1-to-1 MIR<->AIR binding for `arch`.
% -spec xav_tier2_verify_mod(string(), any(), any(), boolean()) -> {boolean(), string()}.
xav_tier2_verify_mod(Arch, Fents, Lmod, V2P) ->
    Afns = xav_t2_lmod_funcs(Lmod),
    HasLmod = (is_list(Afns) andalso Afns =/= []),
    LblToAir = xav_t2_lbl_to_air_map(Fents, #{}),
    case (not al_truthy(HasLmod)) of
        true -> xav_tier2_verify_loop(Arch, Fents, nil, #{}, #{}, V2P, nil, LblToAir);
        false ->
            {values, OkA, MsgA} = xav_t2_check_air_abi_mod(Lmod),
            case (not al_truthy(OkA)) of
                true -> {values, nil, MsgA};
                false ->
                    Fmap = xav_t2_air_fn_map(Afns, #{}),
                    Nf = xav_list_len(Fents),
                    Na = xav_list_len(Afns),
                    case ((Nf > 0) andalso (not (Nf =:= Na))) of
                        true -> {values, nil, ("MIR entry count (" ++ al_str(Nf) ++ ") disagrees with AIR-L function count (" ++ al_str(Na) ++ ")")};
                        false -> xav_tier2_verify_loop(Arch, Fents, Afns, Fmap, #{}, V2P, true, LblToAir)
                    end
            end
    end.

%% Tail loop verifying each MIR entry paired 1-to-1 with its bound AIR-L function (positional + tag + no duplicates).
% local
% -spec xav_tier2_verify_loop(string(), any(), any(), any(), any(), boolean(), boolean(), any()) -> {boolean(), string()}.
xav_tier2_verify_loop(Arch, Fents, PosAfns, Fmap, SeenAfns, V2P, HasLmod, LblToAir) ->
    case (not (is_list(Fents) andalso Fents =/= [])) of
        true -> {values, true, "OK"};
        false ->
            Fe = al_car(Fents),
            PosAfn = case (is_list(PosAfns) andalso PosAfns =/= []) of
                true -> al_car(PosAfns);
                false -> nil
            end,
            FnName = case ((is_list(Fe) andalso Fe =/= []) andalso is_list(al_nth(0, Fe))) of
                true -> al_nth(0, Fe);
                false -> "?"
            end,
            {values, OkB, MsgB, Afn} = xav_t2_bind_one_air_fn(Fe, FnName, Fmap, PosAfn, HasLmod),
            case (not al_truthy(OkB)) of
                true -> {values, nil, MsgB};
                false ->
                    Anm = case (al_truthy(HasLmod) andalso (not (Afn =:= nil orelse Afn =:= []))) of
                        true -> xav_air_id(al_nth(1, Afn));
                        false -> nil
                    end,
                    case (is_list(Anm) andalso maps:is_key(Anm, SeenAfns)) of
                        true -> {values, nil, (FnName ++ ": AIR-L function '" ++ Anm ++ "' already bound to MIR entry '" ++ maps:get(Anm, SeenAfns, nil) ++ "'")};
                        false ->
                            {values, Ok, Msg} = xav_tier2_verify_bound(Arch, Fe, nil, Afn, V2P, HasLmod, LblToAir),
                            case (not al_truthy(Ok)) of
                                true -> {values, nil, Msg};
                                false ->
                                    xav_tier2_verify_loop(
                                        Arch,
                                        al_cdr(Fents),
                                        case (is_list(PosAfns) andalso PosAfns =/= []) of
                                            true -> al_cdr(PosAfns);
                                            false -> nil
                                        end,
                                        Fmap,
                                        case is_list(Anm) of
                                            true -> al_put(SeenAfns, Anm, FnName);
                                            false -> SeenAfns
                                        end,
                                        V2P,
                                        HasLmod,
                                        LblToAir
                                    )
                            end
                    end
            end
    end.

%% Collect set of bound AIR-L `raw-mv` function names across MIR entries `fents` (empty map when `lmod` is absent).
% local
% -spec xav_t2_raw_mv_set_loop(any(), any(), any(), xai_str_set()) -> xai_str_set().
xav_t2_raw_mv_set_loop(Fents, PosAfns, Fmap, Acc) ->
    case (not (is_list(Fents) andalso Fents =/= [])) of
        true -> Acc;
        false ->
            Fe = al_car(Fents),
            Pafn = case (is_list(PosAfns) andalso PosAfns =/= []) of
                true -> al_car(PosAfns);
                false -> nil
            end,
            NextP = case (is_list(PosAfns) andalso PosAfns =/= []) of
                true -> al_cdr(PosAfns);
                false -> nil
            end,
            FnName = case ((is_list(Fe) andalso Fe =/= []) andalso is_list(al_nth(0, Fe))) of
                true -> al_nth(0, Fe);
                false -> nil
            end,
            case (not is_list(FnName)) of
                true -> xav_t2_raw_mv_set_loop(al_cdr(Fents), NextP, Fmap, Acc);
                false ->
                    {values, Ok, _Msg, Afn} = xav_t2_bind_one_air_fn(Fe, FnName, Fmap, Pafn, true),
                    Parts = case (al_truthy(Ok) andalso (not (Afn =:= nil orelse Afn =:= []))) of
                        true -> xav_t2_air_fn_parts(Afn);
                        false -> nil
                    end,
                    Conv = case (Parts =:= nil orelse Parts =:= []) of
                        true -> "legacy";
                        false -> xav_t2_air_conv(al_nth(2, Parts))
                    end,
                    xav_t2_raw_mv_set_loop(
                        al_cdr(Fents),
                        NextP,
                        Fmap,
                        case al_truthy(xav_t2_conv_has_p(Conv, "raw-mv")) of
                            true -> al_put(Acc, FnName, true);
                            false -> Acc
                        end
                    )
            end
    end.

%% Map each bound AIR-L `raw-mv` MIR function name in `fents` to `t` (empty map when `lmod` is absent).
% -spec xav_t2_raw_mv_set(any(), any()) -> xai_str_set().
xav_t2_raw_mv_set(Fents, Lmod) ->
    Afns = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xav_t2_lmod_funcs(Lmod)
    end,
    case ((Afns =:= nil orelse Afns =:= []) orelse (not (is_list(Fents) andalso Fents =/= []))) of
        true -> #{};
        false ->
            xav_t2_raw_mv_set_loop(
                Fents,
                case (xav_list_len(Fents) =:= xav_list_len(Afns)) of
                    true -> Afns;
                    false -> nil
                end,
                xav_t2_air_fn_map(Afns, #{}),
                #{}
            )
    end.

%% Verify Tier-2, raw-mv, AIR call-vs-callee `(abi ...)`, and fail-closed MIR<->AIR binding across all x86-64 entries.
% -spec xav_x64_tier2_verify_mod(any(), any(), boolean()) -> {boolean(), string()}.
xav_x64_tier2_verify_mod(Fents, Lmod, V2P) ->
    xav_tier2_verify_mod("x64", Fents, Lmod, V2P).

%% Verify Tier-2, raw-mv, AIR call-vs-callee `(abi ...)`, and fail-closed MIR<->AIR binding across all AArch64 entries.
% -spec xav_a64_tier2_verify_mod(any(), any(), boolean()) -> {boolean(), string()}.
xav_a64_tier2_verify_mod(Fents, Lmod, V2P) ->
    xav_tier2_verify_mod("a64", Fents, Lmod, V2P).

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

