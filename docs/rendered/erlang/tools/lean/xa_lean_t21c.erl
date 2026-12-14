% [Alien pure view (erlang) | 66 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xal_t21c_max_nodes/0, xal_t21c_max_depth/0, xal_t21c_max_vars/0, xal_t21c_max_lit/0, xal_t21c_max_work/0, xal_t21c_lin_shape_p/1, xal_t21c_c10/2, xal_t21c_parse_lin/2, xal_t21c_lin_slot_ok_p/2, xal_t21c_type_has_lin_p/1, xal_t21c_len_slot_k_p/1, xal_t21c_sig_has_compound_p/2, xal_t21c_vlen_sig_facts/5, xal_emit_prelude_t21c/0, xal_emit_prelude_t21c_exports/0, xal_t21c_checked_body_p/1, xal_t21c_vecx_op_p/1, xal_t21c_typed_expr/7, xal_t21c_audit_vecx_expr/4, xal_t21c_exact_vec_len/4, xal_t21c_vec_known_len_range/3]).

%% Surface parse node cap per linear length expression (Wave-T21 Section 4.2).
% -spec xal_t21c_max_nodes() -> integer().
xal_t21c_max_nodes() ->
    32.

%% Surface parse nesting depth cap per linear length expression.
% -spec xal_t21c_max_depth() -> integer().
xal_t21c_max_depth() ->
    8.

%% Distinct length variable cap per linear length expression.
% -spec xal_t21c_max_vars() -> integer().
xal_t21c_max_vars() ->
    8.

%% Surface literal and final canonical coefficient bound ([-1048576, 1048576]).
% -spec xal_t21c_max_lit() -> integer().
xal_t21c_max_lit() ->
    1048576.

%% Intermediate exact arithmetic work bound ([-2^30, 2^30]).
% -spec xal_t21c_max_work() -> integer().
xal_t21c_max_work() ->
    1073741824.

%% True when a type-position length expression is a compound list rather than an atom.
% -spec xal_t21c_lin_shape_p(any()) -> boolean().
xal_t21c_lin_shape_p(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case al_truthy(xal_proper_list_p(X)) of
                true ->
                    (is_atom(al_car(X)) andalso (not al_null(al_car(X))) andalso (not (al_car(X) =:= true)));
                false -> nil
            end;
        false -> nil
    end.

%% Build a C10 fail-closed diagnostic for an unmodelled linear-length obligation.
% -spec xal_t21c_c10(string(), string()) -> {boolean(), any()}.
xal_t21c_c10(Ctx, Reason) ->
    al_cons(nil, ("Unmodelled length obligation in " ++ Ctx ++ ": " ++ Reason)).

%% Test whether an exact integer lies within [-lim, lim].
% local
% -spec xal_t21c_in_bound_p(any(), integer()) -> boolean().
xal_t21c_in_bound_p(V, Lim) ->
    ((V >= (0 - Lim)) andalso (V =< Lim)).

%% Compare two symbols by lowercased string name.
% local
% -spec xal_t21c_sym_lt_p(atom(), atom()) -> boolean().
xal_t21c_sym_lt_p(A, B) ->
    Sa = string:lowercase(al_str(A)),
    Sb = string:lowercase(al_str(B)),
    xal_t12_str_lt_loop(Sa, Sb, 0, al_len(Sa), al_len(Sb)).

%% Merge two sorted (sym . coeff) lists with exact addition, checking intermediate bounds.
% local
% -spec xal_t21c_merge_terms(any(), any(), list(any())) -> {boolean(), any()}.
xal_t21c_merge_terms(As, Bs, Acc) ->
    case ((As =:= nil orelse As =:= []) andalso (Bs =:= nil orelse Bs =:= [])) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (As =:= nil orelse As =:= []) of
            true -> al_cons(true, xal_rev_append(Acc, Bs));
            false -> case (Bs =:= nil orelse Bs =:= []) of
                true -> al_cons(true, xal_rev_append(Acc, As));
                false -> A = al_car(As),
                B = al_car(Bs),
                Va = al_car(A),
                Vb = al_car(B),
                case (Va =:= Vb) of
                    true -> C = (al_cdr(A) + al_cdr(B)),
                    case (not al_truthy(xal_t21c_in_bound_p(C, xal_t21c_max_work()))) of
                        true -> al_cons(nil, "budget");
                        false ->
                            xal_t21c_merge_terms(
                                al_cdr(As),
                                al_cdr(Bs),
                                case (C == 0) of
                                    true -> Acc;
                                    false -> al_cons(al_cons(Va, C), Acc)
                                end
                            )
                    end;
                    false -> case al_truthy(xal_t21c_sym_lt_p(Va, Vb)) of
                        true -> xal_t21c_merge_terms(al_cdr(As), Bs, al_cons(A, Acc));
                        false -> xal_t21c_merge_terms(As, al_cdr(Bs), al_cons(B, Acc))
                    end
                end
            end
        end
    end.

%% Scale every coefficient in a term list by non-negative integer k.
% local
% -spec xal_t21c_scale_terms(any(), any(), list(any())) -> {boolean(), any()}.
xal_t21c_scale_terms(Ts, K, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (K == 0) of
            true -> [true];
            false -> C = (al_cdr(al_car(Ts)) * K),
            case (not al_truthy(xal_t21c_in_bound_p(C, xal_t21c_max_work()))) of
                true -> al_cons(nil, "budget");
                false -> xal_t21c_scale_terms(al_cdr(Ts), K, al_cons(al_cons(al_car(al_car(Ts)), C), Acc))
            end
        end
    end.

%% Negate every coefficient in a term list, checking intermediate bounds.
% local
% -spec xal_t21c_neg_terms(any(), list(any())) -> {boolean(), any()}.
xal_t21c_neg_terms(Ts, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            C = (0 - al_cdr(al_car(Ts))),
            case (not al_truthy(xal_t21c_in_bound_p(C, xal_t21c_max_work()))) of
                true -> al_cons(nil, "budget");
                false -> xal_t21c_neg_terms(al_cdr(Ts), al_cons(al_cons(al_car(al_car(Ts)), C), Acc))
            end
    end.

%% Add two canonical linear forms (c0 . terms) within intermediate work and variable caps.
% local
% -spec xal_t21c_lin_add(any(), any()) -> {boolean(), any()}.
xal_t21c_lin_add(L1, L2) ->
    C0 = (al_car(L1) + al_car(L2)),
    case (not al_truthy(xal_t21c_in_bound_p(C0, xal_t21c_max_work()))) of
        true -> al_cons(nil, "budget");
        false ->
            xal_let_ok(
                (ts(xal_t21c_merge_terms(al_cdr(L1), al_cdr(L2), nil)))(),
                case (xal_proper_list_len(ts) > xal_t21c_max_vars()) of
                    true -> al_cons(nil, "budget");
                    false -> [true | al_cons(C0, ts)]
                end
            )
    end.

%% Subtract canonical linear form l2 from l1.
% local
% -spec xal_t21c_lin_sub(any(), any()) -> {boolean(), any()}.
xal_t21c_lin_sub(L1, L2) ->
    C0 = (0 - al_car(L2)),
    case (not al_truthy(xal_t21c_in_bound_p(C0, xal_t21c_max_work()))) of
        true -> al_cons(nil, "budget");
        false -> xal_let_ok((nts(xal_t21c_neg_terms(al_cdr(L2), nil)))(), xal_t21c_lin_add(L1, al_cons(C0, nts)))
    end.

%% Scale canonical linear form l by non-negative integer k.
% local
% -spec xal_t21c_lin_scale(any(), any()) -> {boolean(), any()}.
xal_t21c_lin_scale(L, K) ->
    C0 = (al_car(L) * K),
    case (not al_truthy(xal_t21c_in_bound_p(C0, xal_t21c_max_work()))) of
        true -> al_cons(nil, "budget");
        false -> xal_let_ok((ts(xal_t21c_scale_terms(al_cdr(L), K, nil)))(), [true | al_cons(C0, ts)])
    end.

%% Check that every final canonical coefficient lies within [-1048576, 1048576].
% local
% -spec xal_t21c_canon_bounds_ok_p(any()) -> boolean().
xal_t21c_canon_bounds_ok_p(Ts) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> true;
        false -> case (not al_truthy(xal_t21c_in_bound_p(al_cdr(al_car(Ts)), xal_t21c_max_lit()))) of
            true -> nil;
            false -> xal_t21c_canon_bounds_ok_p(al_cdr(Ts))
        end
    end.

%% Parse + operands and accumulate their canonical sum and AST node count.
% local
% -spec xal_t21c_parse_sum(any(), any(), integer(), integer(), any(), any()) -> {boolean(), any()}.
xal_t21c_parse_sum(Args, Tparams, Depth, Nodes, Acc, Root) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> [true | al_cons(Acc, Nodes)];
        false ->
            xal_let_ok(
                (r(xal_t21c_parse_rec(al_car(Args), Tparams, Depth, Nodes, Root)))(),
                begin
                    Sr = xal_t21c_lin_add(Acc, al_car(r)),
                    case al_null(al_car(Sr)) of
                        true -> al_cons(nil, ("Type error: length " ++ format_sexp(Root) ++ " exceeds the length budget"));
                        false -> xal_t21c_parse_sum(al_cdr(Args), Tparams, Depth, al_cdr(r), al_cdr(Sr), Root)
                    end
                end
            )
    end.

%% Parse (* a b): at least one operand must be a non-negative integer literal within budget.
% local
% -spec xal_t21c_parse_mul(any(), any(), any(), integer(), integer(), any()) -> {boolean(), any()}.
xal_t21c_parse_mul(A, B, Tparams, Depth, Nodes, Root) ->
    ALit = (is_number(A) andalso (not is_float(A))),
    BLit = (is_number(B) andalso (not is_float(B))),
    case ((not al_truthy(ALit)) andalso (not al_truthy(BLit))) of
        true -> al_cons(nil, ("Type error: nonlinear length " ++ format_sexp(Root) ++ ": a length may multiply a variable only by a non-negative integer literal"));
        false -> case ((al_truthy(ALit) andalso (A < 0)) orelse (al_truthy(BLit) andalso (B < 0))) of
            true -> al_cons(nil, ("Type error: nonlinear length " ++ format_sexp(Root) ++ ": a length may multiply a variable only by a non-negative integer literal"));
            false -> case ((al_truthy(ALit) andalso (A > xal_t21c_max_lit())) orelse
                (al_truthy(BLit) andalso (B > xal_t21c_max_lit()))) of
                true -> al_cons(nil, ("Type error: length " ++ format_sexp(Root) ++ " exceeds the length budget"));
                false -> case al_truthy(ALit) of
                    true -> xal_let_ok(
                        (r(xal_t21c_parse_rec(B, Tparams, Depth, al_wrap((Nodes + 1)), Root)))(),
                        begin
                            Sr = xal_t21c_lin_scale(al_car(r), A),
                            case al_null(al_car(Sr)) of
                                true -> al_cons(nil, ("Type error: length " ++ format_sexp(Root) ++ " exceeds the length budget"));
                                false -> [true | al_cons(al_cdr(Sr), al_cdr(r))]
                            end
                        end
                    );
                    false -> xal_let_ok(
                        (r(xal_t21c_parse_rec(A, Tparams, Depth, al_wrap((Nodes + 1)), Root)))(),
                        begin
                            Sr_1 = xal_t21c_lin_scale(al_car(r), B),
                            case al_null(al_car(Sr_1)) of
                                true -> al_cons(nil, ("Type error: length " ++ format_sexp(Root) ++ " exceeds the length budget"));
                                false -> [true | al_cons(al_cdr(Sr_1), al_cdr(r))]
                            end
                        end
                    )
                end
            end
        end
    end.

%% Recursively parse and fold one length expression under node and depth caps.
% local
% -spec xal_t21c_parse_rec(any(), any(), integer(), integer(), any()) -> {boolean(), any()}.
xal_t21c_parse_rec(E, Tparams, Depth, Nodes, Root) ->
    N1 = al_wrap((Nodes + 1)),
    case ((Depth > xal_t21c_max_depth()) orelse (N1 > xal_t21c_max_nodes())) of
        true -> al_cons(nil, ("Type error: length " ++ format_sexp(Root) ++ " exceeds the length budget"));
        false -> case is_float(E) of
            true -> al_cons(nil, ("Type error: length " ++ format_sexp(Root) ++ " exceeds the length budget"));
            false -> case is_number(E) of
                true -> case (E < 0) of
                    true -> al_cons(nil, ("Type error: length " ++ format_sexp(E) ++ " is negative"));
                    false -> case (E > xal_t21c_max_lit()) of
                        true -> al_cons(nil, ("Type error: length " ++ format_sexp(Root) ++ " exceeds the length budget"));
                        false -> [true | al_cons([E], N1)]
                    end
                end;
                false -> case (is_atom(E) andalso
                    (not (E =:= nil orelse E =:= [])) andalso
                    (not (E =:= true)) andalso
                    (not (E =:= '_'))) of
                    true -> case (not al_null(member(E, Tparams))) of
                        true -> [true | al_cons([0 | [al_cons(E, 1)]], N1)];
                        false -> al_cons(nil, ("Type error: undeclared length parameter " ++ al_str(E)))
                    end;
                    false -> case (not al_truthy(xal_t21c_lin_shape_p(E))) of
                        true -> al_cons(nil, ("Type error: invalid length expression " ++ format_sexp(E)));
                        false -> Op = al_car(E),
                        Args = al_cdr(E),
                        Argc = xal_proper_list_len(Args),
                        D1 = al_wrap((Depth + 1)),
                        case (Op =:= '+') of
                            true -> case ((Argc < 2) orelse (Argc > 8)) of
                                true -> al_cons(nil, ("Type error: length " ++ format_sexp(Root) ++ " exceeds the length budget"));
                                false -> xal_t21c_parse_sum(Args, Tparams, D1, N1, [0], Root)
                            end;
                            false -> case (Op =:= '-') of
                                true -> case (not (Argc =:= 2)) of
                                    true -> al_cons(nil, ("Type error: length " ++ format_sexp(Root) ++ " exceeds the length budget"));
                                    false ->
                                        xal_let_ok(
                                            (r1(xal_t21c_parse_rec(al_nth(0, Args), Tparams, D1, N1, Root)))(r2(xal_t21c_parse_rec(al_nth(1, Args), Tparams, D1, al_cdr(r1), Root))),
                                            begin
                                                Sr = xal_t21c_lin_sub(al_car(r1), al_car(r2)),
                                                case al_null(al_car(Sr)) of
                                                    true -> al_cons(nil, ("Type error: length " ++ format_sexp(Root) ++ " exceeds the length budget"));
                                                    false -> [true | al_cons(al_cdr(Sr), al_cdr(r2))]
                                                end
                                            end
                                        )
                                end;
                                false -> case (Op =:= '*') of
                                    true -> case (not (Argc =:= 2)) of
                                        true -> al_cons(nil, ("Type error: length " ++ format_sexp(Root) ++ " exceeds the length budget"));
                                        false -> xal_t21c_parse_mul(al_nth(0, Args), al_nth(1, Args), Tparams, D1, N1, Root)
                                    end;
                                    false -> al_cons(nil, ("Type error: " ++ al_str(Op) ++ " is not a length operator; lengths use +, - and * by an integer literal"))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Parse and canonicalize a surface length expression, enforcing final bounds and non-negative constants.
% -spec xal_t21c_parse_lin(any(), any()) -> {boolean(), any()}.
xal_t21c_parse_lin(Expr, Tparams) ->
    xal_let_ok(
        (r(xal_t21c_parse_rec(Expr, Tparams, 0, 0, Expr)))(),
        begin
            Lin = al_car(r),
            C0 = al_car(Lin),
            Ts = al_cdr(Lin),
            case ((not al_truthy(xal_t21c_in_bound_p(C0, xal_t21c_max_lit()))) orelse
                (not al_truthy(xal_t21c_canon_bounds_ok_p(Ts))) orelse
                (xal_proper_list_len(Ts) > xal_t21c_max_vars())) of
                true -> al_cons(nil, ("Type error: length " ++ format_sexp(Expr) ++ " exceeds the length budget"));
                false -> case ((Ts =:= nil orelse Ts =:= []) andalso (C0 < 0)) of
                    true -> al_cons(nil, ("Type error: length " ++ format_sexp(Expr) ++ " is negative"));
                    false -> al_cons(true, Lin)
                end
            end
        end
    ).

%% Collect all 0-arity type-parameter symbols from tmap for type-expression validation.
% local
% -spec xal_t21c_tmap_zero_syms(any(), any(), list(any())) -> list(any()).
xal_t21c_tmap_zero_syms(Ks, Tmap, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> Acc;
        false ->
            xal_t21c_tmap_zero_syms(
                al_cdr(Ks),
                Tmap,
                case al_truthy(xal_tmap_entry_is_zero_p(maps:get(al_car(Ks), Tmap, nil))) of
                    true -> al_cons(al_car(Ks), Acc);
                    false -> Acc
                end
            )
    end.

%% True when x is a valid compound linear length slot under tmap (admitted by xal-t12-vlen-slot-ok-p).
% -spec xal_t21c_lin_slot_ok_p(any(), any()) -> boolean().
xal_t21c_lin_slot_ok_p(X, Tmap) ->
    case (not al_truthy(xal_t21c_lin_shape_p(X))) of
        true -> nil;
        false ->
            Tps = case (Tmap =:= nil orelse Tmap =:= []) of
                true -> nil;
                false -> xal_t21c_tmap_zero_syms(maps:keys(Tmap), Tmap, nil)
            end,
            (not al_null(al_car(xal_t21c_parse_lin(X, Tps))))
    end.

%% True when a type expression contains a compound linear vector length anywhere (used to fail closed on let/mv-let).
% -spec xal_t21c_type_has_lin_p(any()) -> boolean().
xal_t21c_type_has_lin_p(Ty) ->
    case (not (is_list(Ty) andalso Ty =/= [])) of
        true -> nil;
        false -> case (not al_truthy(xal_proper_list_p(Ty))) of
            true -> nil;
            false -> case al_truthy(begin
                P = xal_t12_vec_type_parts(Ty),
                case (not (P =:= nil orelse P =:= [])) of
                    true ->
                        xal_t21c_lin_shape_p(al_cdr(P));
                    false -> nil
                end
            end) of
                true -> true;
                false -> xal_t21c_list_has_lin_p(al_cdr(Ty))
            end
        end
    end.

%% True when any element of a type-argument list contains a compound linear vector length.
% local
% -spec xal_t21c_list_has_lin_p(any()) -> boolean().
xal_t21c_list_has_lin_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xal_t21c_type_has_lin_p(al_car(Xs))) of
            true -> true;
            false -> xal_t21c_list_has_lin_p(al_cdr(Xs))
        end
    end.

%% True when a length slot is a literal, symbolic variable, or compound linear expression.
% -spec xal_t21c_len_slot_k_p(any()) -> boolean().
xal_t21c_len_slot_k_p(X) ->
    case (not al_null(xal_vec_len_lit_p(X))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xal_t12_len_sym_p(X) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xal_t21c_lin_shape_p(X)
            end
    end.

%% True when any parameter or return type has a compound length slot.
% -spec xal_t21c_sig_has_compound_p(any(), any()) -> boolean().
xal_t21c_sig_has_compound_p(Types, Rawret) ->
    case (is_list(Types) andalso Types =/= []) of
        true -> P = xal_t12_vec_type_parts(al_car(Types)),
        case ((not (P =:= nil orelse P =:= [])) andalso al_truthy(xal_t21c_lin_shape_p(al_cdr(P)))) of
            true -> true;
            false -> xal_t21c_sig_has_compound_p(al_cdr(Types), Rawret)
        end;
        false -> P_1 = xal_t12_vec_type_parts(Rawret),
        case (not (P_1 =:= nil orelse P_1 =:= [])) of
            true ->
                xal_t21c_lin_shape_p(al_cdr(P_1));
            false -> nil
        end
    end.

%% True when canonical form c0 + sum(ci * vi) is syntactically non-negative.
% local
% -spec xal_t21c_nonneg_syn_p(any()) -> boolean().
xal_t21c_nonneg_syn_p(Lin) ->
    case (al_car(Lin) >= 0) of true -> xal_t21c_coeffs_nonneg_p(al_cdr(Lin)); false -> nil end.

%% True when every coefficient in a canonical term list is non-negative.
% local
% -spec xal_t21c_coeffs_nonneg_p(any()) -> boolean().
xal_t21c_coeffs_nonneg_p(Ts) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> true;
        false -> case (al_cdr(al_car(Ts)) < 0) of
            true -> nil;
            false -> xal_t21c_coeffs_nonneg_p(al_cdr(Ts))
        end
    end.

%% Build a positive Alien arithmetic term for (v . c) with c > 0 using anchor-expr.
% local
% -spec xal_t21c_pos_term_expr(any(), any()) -> any().
xal_t21c_pos_term_expr(C, Aexpr) ->
    case (C == 1) of
        true -> Aexpr;
        false -> ['*', C, Aexpr]
    end.

%% Partition canonical terms into positive and negated-negative Alien arithmetic operand lists.
% local
% -spec xal_t21c_split_expr_terms(any(), #{any() => any()}, list(any()), list(any())) -> {any(), any()}.
xal_t21c_split_expr_terms(Ts, Amap, Pos, Neg) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> al_cons(lists:reverse(Pos), lists:reverse(Neg));
        false ->
            V = al_car(al_car(Ts)),
            C = al_cdr(al_car(Ts)),
            Ae = al_at(maps:get(V, Amap, nil), 2),
            case (C > 0) of
                true -> xal_t21c_split_expr_terms(al_cdr(Ts), Amap, al_cons(xal_t21c_pos_term_expr(C, Ae), Pos), Neg);
                false -> xal_t21c_split_expr_terms(al_cdr(Ts), Amap, Pos, al_cons(xal_t21c_pos_term_expr((0 - C), Ae), Neg))
            end
    end.

%% Fold a non-empty list of Alien terms into binary + expressions.
% local
% -spec xal_t21c_fold_plus(any()) -> any().
xal_t21c_fold_plus(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> 0;
        false -> case al_null(al_cdr(Xs)) of
            true -> al_car(Xs);
            false -> ['+', al_car(Xs), xal_t21c_fold_plus(al_cdr(Xs))]
        end
    end.

%% Instantiate a canonical linear form over the anchor map as an Alien arithmetic expression.
% local
% -spec xal_t21c_subst_lin(any(), #{any() => any()}) -> any().
xal_t21c_subst_lin(Lin, Amap) ->
    C0 = al_car(Lin),
    Sp = xal_t21c_split_expr_terms(al_cdr(Lin), Amap, nil, nil),
    Pos0 = al_car(Sp),
    Neg0 = al_cdr(Sp),
    Pos = case (C0 > 0) of
        true -> al_cons(C0, Pos0);
        false -> Pos0
    end,
    Neg = case (C0 < 0) of
        true -> al_cons((0 - C0), Neg0);
        false -> Neg0
    end,
    case ((Pos =:= nil orelse Pos =:= []) andalso (Neg =:= nil orelse Neg =:= [])) of
        true -> 0;
        false -> case (Neg =:= nil orelse Neg =:= []) of
            true -> xal_t21c_fold_plus(Pos);
            false -> case (Pos =:= nil orelse Pos =:= []) of
                true -> ['-', 0, xal_t21c_fold_plus(Neg)];
                false -> ['-', xal_t21c_fold_plus(Pos), xal_t21c_fold_plus(Neg)]
            end
        end
    end.

%% True when any nested (non-top-level) position carries a vector length slot (atomic or compound).
% local
% -spec xal_t21c_nested_len_p(any(), boolean(), any()) -> boolean().
xal_t21c_nested_len_p(Ty, TopP, Tparams) ->
    case (not (is_list(Ty) andalso Ty =/= [])) of
        true -> nil;
        false -> case (not al_truthy(xal_proper_list_p(Ty))) of
            true -> nil;
            false -> Parts = xal_t12_vec_type_parts(Ty),
            case ((not (Parts =:= nil orelse Parts =:= [])) andalso
                (not al_truthy(TopP)) andalso
                ((not al_null(xal_vec_len_lit_p(al_cdr(Parts)))) orelse
                    al_truthy(xal_t21c_lin_shape_p(al_cdr(Parts))) orelse
                    (is_atom(al_cdr(Parts)) andalso (not al_null(member(al_cdr(Parts), Tparams)))))) of
                true -> true;
                false -> case ((not (Parts =:= nil orelse Parts =:= [])) andalso al_truthy(TopP)) of
                    true -> case (al_car(Parts) =:= "vec") of
                        true -> xal_t21c_nested_len_p(al_car(al_cdr(Ty)), nil, Tparams);
                        false -> nil
                    end;
                    false -> xal_t21c_nested_len_list(al_cdr(Ty), Tparams)
                end
            end
        end
    end.

%% Scan a type-argument list for nested vector length indices.
% local
% -spec xal_t21c_nested_len_list(any(), any()) -> boolean().
xal_t21c_nested_len_list(Xs, Tparams) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xal_t21c_nested_len_p(al_car(Xs), nil, Tparams)) of
            true -> true;
            false -> xal_t21c_nested_len_list(al_cdr(Xs), Tparams)
        end
    end.

%% Check that no parameter or return type carries a nested length index.
% local
% -spec xal_t21c_check_no_nested(any(), any(), any()) -> string() | nil.
xal_t21c_check_no_nested(Types, Rawret, Tparams) ->
    case (is_list(Types) andalso Types =/= []) of
        true -> case al_truthy(xal_t21c_nested_len_p(al_car(Types), true, Tparams)) of
            true -> "Type error: a length index is only allowed at the top level of a parameter or return type";
            false -> xal_t21c_check_no_nested(al_cdr(Types), Rawret, Tparams)
        end;
        false -> case al_truthy(xal_t21c_nested_len_p(Rawret, true, Tparams)) of
            true -> "Type error: a length index is only allowed at the top level of a parameter or return type";
            false -> nil
        end
    end.

%% Parse every parameter's length slot into entries (vec pname fam op lin is-compound).
% local
% -spec xal_t21c_collect_param_lens(any(), any(), any(), list(any())) -> {boolean(), any()}.
xal_t21c_collect_param_lens(Names, Types, Tparams, Acc) ->
    case ((not (is_list(Names) andalso Names =/= [])) orelse (not (is_list(Types) andalso Types =/= []))) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Ty = al_car(Types),
            Parts = xal_t12_vec_type_parts(Ty),
            case (Parts =:= nil orelse Parts =:= []) of
                true -> xal_t21c_collect_param_lens(al_cdr(Names), al_cdr(Types), Tparams, Acc);
                false ->
                    xal_let_ok(
                        (lin(xal_t21c_parse_lin(al_cdr(Parts), Tparams)))(),
                        begin
                            Fam = al_car(Parts),
                            Op = xal_t12_family_lenop(al_car(Parts)),
                            xal_t21c_collect_param_lens(
                                al_cdr(Names),
                                al_cdr(Types),
                                Tparams,
                                al_cons(al_vec([al_car(Names), Fam, Op, lin, xal_t21c_lin_shape_p(al_cdr(Parts))]), Acc)
                            )
                        end
                    )
            end
    end.

%% Collect distinct length variables from all parsed parameter entries and an optional return lin.
% local
% -spec xal_t21c_collect_all_lvs(any(), any(), list(any())) -> list(any()).
xal_t21c_collect_all_lvs(Pents, RetLin, Acc) ->
    case (is_list(Pents) andalso Pents =/= []) of
        true -> xal_t21c_collect_all_lvs(
            al_cdr(Pents),
            RetLin,
            xal_t21c_add_term_vars(al_cdr(al_at(al_car(Pents), 3)), Acc)
        );
        false -> case (not (RetLin =:= nil orelse RetLin =:= [])) of
            true -> xal_t21c_add_term_vars(al_cdr(RetLin), Acc);
            false -> lists:reverse(Acc)
        end
    end.

%% Push variable names from a canonical term list onto acc without duplicates.
% local
% -spec xal_t21c_add_term_vars(any(), list(any())) -> list(any()).
xal_t21c_add_term_vars(Ts, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Acc;
        false ->
            V = al_car(al_car(Ts)),
            xal_t21c_add_term_vars(
                al_cdr(Ts),
                case (not al_null(member(V, Acc))) of
                    true -> Acc;
                    false -> al_cons(V, Acc)
                end
            )
    end.

%% Check whether any collected length variable clashes with an ordinary element/type variable position.
% local
% -spec xal_t21c_check_lv_clashes(any(), any(), any()) -> string() | nil.
xal_t21c_check_lv_clashes(Lvs, Types, Rawret) ->
    case (Lvs =:= nil orelse Lvs =:= []) of
        true -> nil;
        false -> case al_truthy(xal_t12_lenvar_elem_clash(Types, al_car(Lvs), Rawret)) of
            true -> ("Type error: header parameter " ++ al_str(al_car(Lvs)) ++ " is used as both a length variable and an element type variable");
            false -> xal_t21c_check_lv_clashes(al_cdr(Lvs), Types, Rawret)
        end
    end.

%% Count how many parameter length entries mention variable v.
% local
% -spec xal_t21c_count_var_params(any(), any(), integer()) -> integer().
xal_t21c_count_var_params(Pents, V, N) ->
    case (Pents =:= nil orelse Pents =:= []) of
        true -> N;
        false ->
            HasV = (not al_null(assoc(V, al_cdr(al_at(al_car(Pents), 3))))),
            xal_t21c_count_var_params(
                al_cdr(Pents),
                V,
                case al_truthy(HasV) of
                    true -> al_wrap((N + 1));
                    false -> N
                end
            )
    end.

%% Find leftmost atomic parameter (c0=0, terms=((v . 1))) for v, preferring modelled families.
% local
% -spec xal_t21c_find_atomic_anchor(any(), any(), boolean()) -> any().
xal_t21c_find_atomic_anchor(Pents, V, WantModelled) ->
    case (Pents =:= nil orelse Pents =:= []) of
        true -> nil;
        false ->
            E = al_car(Pents),
            Op = al_at(E, 2),
            Lin = al_at(E, 3),
            Ts = al_cdr(Lin),
            IsAtom = ((al_car(Lin) == 0) andalso
                (is_list(Ts) andalso Ts =/= []) andalso
                al_null(al_cdr(Ts)) andalso
                (al_car(al_car(Ts)) =:= V) andalso
                (al_cdr(al_car(Ts)) == 1)),
            case (al_truthy(IsAtom) andalso
                ((not al_truthy(WantModelled)) orelse (not (Op =:= nil orelse Op =:= [])))) of
                true -> E;
                false -> xal_t21c_find_atomic_anchor(al_cdr(Pents), V, WantModelled)
            end
    end.

%% Find a unique self-anchor parameter for v: terms=((v . k)) with k >= 1 and v in no other param.
% local
% -spec xal_t21c_find_self_anchor(any(), any()) -> any().
xal_t21c_find_self_anchor(Pents, V) ->
    case (not (xal_t21c_count_var_params(Pents, V, 0) =:= 1)) of
        true -> nil;
        false -> xal_t21c_find_self_anchor_loop(Pents, V)
    end.

%% Scan parameter entries for the unique single-variable linear entry mentioning v with k > 0.
% local
% -spec xal_t21c_find_self_anchor_loop(any(), any()) -> any().
xal_t21c_find_self_anchor_loop(Pents, V) ->
    case (Pents =:= nil orelse Pents =:= []) of
        true -> nil;
        false ->
            E = al_car(Pents),
            Ts = al_cdr(al_at(E, 3)),
            case ((is_list(Ts) andalso Ts =/= []) andalso
                al_null(al_cdr(Ts)) andalso
                (al_car(al_car(Ts)) =:= V) andalso
                (al_cdr(al_car(Ts)) > 0)) of
                true -> E;
                false -> xal_t21c_find_self_anchor_loop(al_cdr(Pents), V)
            end
    end.

%% Resolve the anchor for one length variable v, failing closed with C10 when unmodelled.
% local
% -spec xal_t21c_resolve_one_anchor(any(), any(), string()) -> {boolean(), any()}.
xal_t21c_resolve_one_anchor(V, Pents, Ctx) ->
    ModAt = xal_t21c_find_atomic_anchor(Pents, V, true),
    case (not (ModAt =:= nil orelse ModAt =:= [])) of
        true -> [true | [al_vec([atomic, al_at(ModAt, 0), [al_at(ModAt, 2), al_at(ModAt, 0)]])]];
        false ->
            FltAt = xal_t21c_find_atomic_anchor(Pents, V, nil),
            case (not (FltAt =:= nil orelse FltAt =:= [])) of
                true -> [true | [al_vec([float, al_at(FltAt, 0), nil])]];
                false ->
                    Sa = xal_t21c_find_self_anchor(Pents, V),
                    case (Sa =:= nil orelse Sa =:= []) of
                        true -> xal_t21c_c10(Ctx, ("length variable " ++ al_str(V) ++ " has no modelled anchor parameter"));
                        false ->
                            Pname = al_at(Sa, 0),
                            Op = al_at(Sa, 2),
                            Lin = al_at(Sa, 3),
                            C0 = al_car(Lin),
                            K = al_cdr(al_car(al_cdr(Lin))),
                            case (K > 1) of
                                true -> xal_t21c_c10(Ctx, ("self-anchor for " ++ al_str(V) ++ " requires divisibility by " ++ al_str(K)));
                                false -> case (Op =:= nil orelse Op =:= []) of
                                    true -> xal_t21c_c10(Ctx, ("self-anchor for " ++ al_str(V) ++ " depends on an unmodelled float lane"));
                                    false -> Lt = [Op, Pname],
                                    Aexpr = case (C0 == 0) of
                                        true -> Lt;
                                        false -> case (C0 > 0) of
                                            true -> ['-', Lt, C0];
                                            false -> ['+', Lt, (0 - C0)]
                                        end
                                    end,
                                    Req = case (C0 > 0) of
                                        true -> [['>=', Lt, C0]];
                                        false -> nil
                                    end,
                                    [true | al_cons(al_vec([self, Pname, Aexpr]), Req)]
                                end
                            end
                    end
            end
    end.

%% Resolve anchors for all length variables in a signature.
% local
% -spec xal_t21c_build_anchors(any(), any(), string(), #{any() => any()}, list(any())) -> {boolean(), any()}.
xal_t21c_build_anchors(Lvs, Pents, Ctx, Amap, Reqs) ->
    case (Lvs =:= nil orelse Lvs =:= []) of
        true -> [true | al_cons(Amap, lists:reverse(Reqs))];
        false ->
            xal_let_ok(
                (r(xal_t21c_resolve_one_anchor(al_car(Lvs), Pents, Ctx)))(),
                xal_t21c_build_anchors(
                    al_cdr(Lvs),
                    Pents,
                    Ctx,
                    al_put(Amap, al_car(Lvs), al_car(r)),
                    xal_rev_append(al_cdr(r), Reqs)
                )
            )
    end.

%% Verify no variable in a canonical term list depends on a float-lane anchor.
% local
% -spec xal_t21c_check_no_float_anchor(any(), #{any() => any()}, string()) -> {boolean(), any()}.
xal_t21c_check_no_float_anchor(Ts, Amap, Ctx) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> [true];
        false ->
            V = al_car(al_car(Ts)),
            A = maps:get(V, Amap, nil),
            case ((A =:= nil orelse A =:= []) orelse (al_at(A, 0) =:= float)) of
                true ->
                    xal_t21c_c10(
                        Ctx,
                        ("length variable " ++ al_str(V) ++ " depends on an unmodelled float-lane anchor")
                    );
                false -> xal_t21c_check_no_float_anchor(al_cdr(Ts), Amap, Ctx)
            end
    end.

%% True when parameter entry e is the atomic or self anchor for its sole variable.
% local
% -spec xal_t21c_is_anchor_param_p(any(), #{any() => any()}) -> boolean().
xal_t21c_is_anchor_param_p(E, Amap) ->
    Ts = al_cdr(al_at(E, 3)),
    V = case ((is_list(Ts) andalso Ts =/= []) andalso al_null(al_cdr(Ts))) of
        true -> al_car(al_car(Ts));
        false -> nil
    end,
    A = case (V =:= nil orelse V =:= []) of
        true -> nil;
        false -> maps:get(V, Amap, nil)
    end,
    ((not (A =:= nil orelse A =:= [])) andalso (al_at(A, 1) =:= al_at(E, 0))).

%% Emit implicit linear entry preconditions for each parameter length entry.
% local
% -spec xal_t21c_emit_param_facts(any(), #{any() => any()}, string(), list(any())) -> {boolean(), any()}.
xal_t21c_emit_param_facts(Pents, Amap, Ctx, Acc) ->
    case (Pents =:= nil orelse Pents =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            E = al_car(Pents),
            Pname = al_at(E, 0),
            Fam = al_at(E, 1),
            Op = al_at(E, 2),
            Lin = al_at(E, 3),
            IsCmp = al_at(E, 4),
            case (Op =:= nil orelse Op =:= []) of
                true -> case al_truthy(IsCmp) of
                    true -> xal_t21c_c10(Ctx, ("compound length on unmodelled float lane " ++ Fam));
                    false -> xal_t21c_emit_param_facts(al_cdr(Pents), Amap, Ctx, Acc)
                end;
                false -> case (al_null(al_cdr(Lin)) andalso (not al_truthy(IsCmp))) of
                    true -> xal_t21c_emit_param_facts(al_cdr(Pents), Amap, Ctx, Acc);
                    false -> xal_let_ok(
                        (a__f(xal_t21c_check_no_float_anchor(al_cdr(Lin), Amap, Ctx)))(),
                        begin
                            Expr = xal_t21c_subst_lin(Lin, Amap),
                            Acc1 = case al_truthy(xal_t21c_is_anchor_param_p(E, Amap)) of
                                true -> Acc;
                                false -> al_cons(['=', [Op, Pname], Expr], Acc)
                            end,
                            Acc2 = case (al_truthy(xal_t21c_nonneg_syn_p(Lin)) orelse al_truthy(xal_t21c_is_anchor_param_p(E, Amap))) of
                                true -> Acc1;
                                false -> al_cons(['>=', Expr, 0], Acc1)
                            end,
                            xal_t21c_emit_param_facts(al_cdr(Pents), Amap, Ctx, Acc2)
                        end
                    )
                end
            end
    end.

%% Emit implicit return length obligation and any return-only L >= 0 entry guard.
% local
% -spec xal_t21c_emit_ret_facts(any(), any(), #{any() => any()}, string()) -> {boolean(), any()}.
xal_t21c_emit_ret_facts(Rawret, RetLin, Amap, Ctx) ->
    case (RetLin =:= nil orelse RetLin =:= []) of
        true -> [true | [nil]];
        false ->
            Parts = xal_t12_vec_type_parts(Rawret),
            Fam = al_car(Parts),
            Op = xal_t12_family_lenop(Fam),
            IsCmp = xal_t21c_lin_shape_p(al_cdr(Parts)),
            case (Op =:= nil orelse Op =:= []) of
                true -> xal_t21c_c10(Ctx, ("return length on unmodelled float lane " ++ Fam));
                false -> case (al_null(al_cdr(RetLin)) andalso (not al_truthy(IsCmp))) of
                    true -> [true | [nil]];
                    false -> xal_let_ok(
                        (a__f(xal_t21c_check_no_float_anchor(al_cdr(RetLin), Amap, Ctx)))(),
                        begin
                            Expr = xal_t21c_subst_lin(RetLin, Amap),
                            Req = case al_truthy(xal_t21c_nonneg_syn_p(RetLin)) of
                                true -> nil;
                                false -> [['>=', Expr, 0]]
                            end,
                            Ens = [['=', [Op, result], Expr]],
                            [true | al_cons(Req, Ens)]
                        end
                    )
                end
            end
    end.

%% Whole-signature Pillar C length-fact builder called from xal-t12-pass when a compound length appears.
% -spec xal_t21c_vlen_sig_facts(any(), any(), any(), any(), string()) -> {boolean(), any()}.
xal_t21c_vlen_sig_facts(Names, Types, Rawret, Tparams, Ctx) ->
    NestMsg = xal_t21c_check_no_nested(Types, Rawret, Tparams),
    case (not (NestMsg =:= nil orelse NestMsg =:= [])) of
        true -> al_cons(nil, NestMsg);
        false ->
            xal_let_ok(
                (pents(xal_t21c_collect_param_lens(Names, Types, Tparams, nil)))(ret_lin(
                    begin
                        Rp = xal_t12_vec_type_parts(Rawret),
                        case (Rp =:= nil orelse Rp =:= []) of
                            true -> [true];
                            false -> xal_t21c_parse_lin(al_cdr(Rp), Tparams)
                        end
                    end
                )),
                begin
                    Lvs = xal_t21c_collect_all_lvs(pents, 'ret-lin', nil),
                    Clash = xal_t21c_check_lv_clashes(Lvs, Types, Rawret),
                    case (not (Clash =:= nil orelse Clash =:= [])) of
                        true -> al_cons(nil, Clash);
                        false ->
                            xal_let_ok(
                                (ar(xal_t21c_build_anchors(Lvs, pents, Ctx, #{}, nil)))(preqs(xal_t21c_emit_param_facts(pents, al_car(ar), Ctx, nil)), rres(xal_t21c_emit_ret_facts(Rawret, 'ret-lin', al_car(ar), Ctx))),
                                [true | al_cons(xal_append_fast(al_cdr(ar), xal_append_fast(preqs, al_car(rres))), al_cdr(rres))]
                            )
                    end
                end
            )
    end.

%% Emit AVal definitions for vec-append, vec-push, vec-sub, vec-take, vec-drop and vec-tail.
% local
% -spec xal_emit_prelude_t21c_aval() -> string().
xal_emit_prelude_t21c_aval() ->
    bytes_concat(
        [
            "@[simp] def aVecAppend : AVal -> AVal -> AVal\n",
            "  | AVal.vec xs, AVal.vec ys => if xs.length + ys.length ≤ 33554432 then AVal.vec (xs ++ ys) else AVal.err \"oob\"\n",
            "  | AVal.i64vec xs, AVal.i64vec ys => if xs.length + ys.length ≤ 33554432 then AVal.i64vec (xs ++ ys) else AVal.err \"oob\"\n",
            "  | AVal.i32vec xs, AVal.i32vec ys => if xs.length + ys.length ≤ 134217724 then AVal.i32vec (xs ++ ys) else AVal.err \"oob\"\n",
            "  | AVal.u8vec xs, AVal.u8vec ys => if xs.length + ys.length ≤ 268435456 then AVal.u8vec (xs ++ ys) else AVal.err \"oob\"\n",
            "  | AVal.f32vec xs, AVal.f32vec ys => if xs.length + ys.length ≤ 134217724 then AVal.f32vec (xs ++ ys) else AVal.err \"oob\"\n",
            "  | AVal.f64vec xs, AVal.f64vec ys => if xs.length + ys.length ≤ 33554432 then AVal.f64vec (xs ++ ys) else AVal.err \"oob\"\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aVecPush : AVal -> AVal -> AVal\n",
            "  | AVal.vec xs, x => if xs.length + 1 ≤ 33554432 then AVal.vec (xs ++ [x]) else AVal.err \"oob\"\n",
            "  | AVal.i64vec xs, AVal.int n =>\n",
            "    if -9223372036854775808 ≤ n ∧ n ≤ 9223372036854775807 then\n",
            "      if xs.length + 1 ≤ 33554432 then AVal.i64vec (xs ++ [n]) else AVal.err \"oob\"\n",
            "    else AVal.err \"type\"\n",
            "  | AVal.i32vec xs, AVal.int n =>\n",
            "    if -2147483648 ≤ n ∧ n ≤ 2147483647 then\n",
            "      if xs.length + 1 ≤ 134217724 then AVal.i32vec (xs ++ [n]) else AVal.err \"oob\"\n",
            "    else AVal.err \"i32-range\"\n",
            "  | AVal.u8vec xs, AVal.int n =>\n",
            "    if 0 ≤ n ∧ n ≤ 255 then\n",
            "      if xs.length + 1 ≤ 268435456 then AVal.u8vec (xs ++ [n]) else AVal.err \"oob\"\n",
            "    else AVal.err \"u8-range\"\n",
            "  | AVal.f32vec xs, x =>\n",
            "    if aIsNum x then\n",
            "      if xs.length + 1 ≤ 134217724 then AVal.f32vec (xs ++ [aValToF32Bits x]) else AVal.err \"oob\"\n",
            "    else AVal.err \"type\"\n",
            "  | AVal.f64vec xs, x =>\n",
            "    if aIsNum x then\n",
            "      if xs.length + 1 ≤ 33554432 then AVal.f64vec (xs ++ [aValToF64Bits x]) else AVal.err \"oob\"\n",
            "    else AVal.err \"type\"\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aVecSub : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.vec xs, AVal.int lo, AVal.int hi =>\n",
            "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
            "  | AVal.i64vec xs, AVal.int lo, AVal.int hi =>\n",
            "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.i64vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
            "  | AVal.i32vec xs, AVal.int lo, AVal.int hi =>\n",
            "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.i32vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
            "  | AVal.u8vec xs, AVal.int lo, AVal.int hi =>\n",
            "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.u8vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
            "  | AVal.f32vec xs, AVal.int lo, AVal.int hi =>\n",
            "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.f32vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
            "  | AVal.f64vec xs, AVal.int lo, AVal.int hi =>\n",
            "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.f64vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
            "  | _, _, _ => AVal.err \"type\"\n",
            "@[simp] def aVecTake (v k : AVal) : AVal := aVecSub v (AVal.int 0) k\n",
            "@[simp] def aVecDrop (v k : AVal) : AVal := aVecSub v k (aLen v)\n",
            "@[simp] def aVecTail (v : AVal) : AVal := aVecSub v (AVal.int 1) (aLen v)\n"
        ]
    ).

%% Emit proved 0-sorry AVal length lemmas for aVecAppend, aVecPush and aVecSub.
% local
% -spec xal_emit_prelude_t21c_aval_lemmas() -> string().
xal_emit_prelude_t21c_aval_lemmas() ->
    bytes_concat(
        [
            "theorem aVecAppend_vec_len (xs ys : List AVal) (h : xs.length + ys.length ≤ 33554432) :\n",
            "    aLen (aVecAppend (AVal.vec xs) (AVal.vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
            "  simp [aVecAppend, h, aLen]\n",
            "theorem aVecAppend_i64_len (xs ys : List Int) (h : xs.length + ys.length ≤ 33554432) :\n",
            "    aLen (aVecAppend (AVal.i64vec xs) (AVal.i64vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
            "  simp [aVecAppend, h, aLen]\n",
            "theorem aVecAppend_i32_len (xs ys : List Int) (h : xs.length + ys.length ≤ 134217724) :\n",
            "    aLen (aVecAppend (AVal.i32vec xs) (AVal.i32vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
            "  simp [aVecAppend, h, aLen]\n",
            "theorem aVecAppend_u8_len (xs ys : List Int) (h : xs.length + ys.length ≤ 268435456) :\n",
            "    aLen (aVecAppend (AVal.u8vec xs) (AVal.u8vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
            "  simp [aVecAppend, h, aLen]\n",
            "theorem aVecPush_vec_len (xs : List AVal) (x : AVal) (h : xs.length + 1 ≤ 33554432) :\n",
            "    aLen (aVecPush (AVal.vec xs) x) = AVal.int (Int.ofNat xs.length + 1) := by\n",
            "  simp [aVecPush, h, aLen]\n",
            "theorem aVecPush_i64_len (xs : List Int) (n : Int)\n",
            "    (hr : -9223372036854775808 ≤ n ∧ n ≤ 9223372036854775807) (h : xs.length + 1 ≤ 33554432) :\n",
            "    aLen (aVecPush (AVal.i64vec xs) (AVal.int n)) = AVal.int (Int.ofNat xs.length + 1) := by\n",
            "  simp [aVecPush, hr, h, aLen]\n",
            "theorem aVecPush_i32_len (xs : List Int) (n : Int)\n",
            "    (hr : -2147483648 ≤ n ∧ n ≤ 2147483647) (h : xs.length + 1 ≤ 134217724) :\n",
            "    aLen (aVecPush (AVal.i32vec xs) (AVal.int n)) = AVal.int (Int.ofNat xs.length + 1) := by\n",
            "  simp [aVecPush, hr, h, aLen]\n",
            "theorem aVecPush_u8_len (xs : List Int) (n : Int)\n",
            "    (hr : 0 ≤ n ∧ n ≤ 255) (h : xs.length + 1 ≤ 268435456) :\n",
            "    aLen (aVecPush (AVal.u8vec xs) (AVal.int n)) = AVal.int (Int.ofNat xs.length + 1) := by\n",
            "  simp [aVecPush, hr, h, aLen]\n",
            "theorem aVecSub_vec_len (xs : List AVal) (lo hi : Int)\n",
            "    (h : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length) :\n",
            "    aLen (aVecSub (AVal.vec xs) (AVal.int lo) (AVal.int hi)) = AVal.int (hi - lo) := by\n",
            "  simp only [Int.ofNat_eq_natCast] at h; simp [aVecSub, h, aLen]; omega\n",
            "theorem aVecSub_i64_len (xs : List Int) (lo hi : Int)\n",
            "    (h : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length) :\n",
            "    aLen (aVecSub (AVal.i64vec xs) (AVal.int lo) (AVal.int hi)) = AVal.int (hi - lo) := by\n",
            "  simp only [Int.ofNat_eq_natCast] at h; simp [aVecSub, h, aLen]; omega\n"
        ]
    ).

%% Emit proof-carrying checked typed vector operations and @[simp] .length lemmas discharged by omega.
% local
% -spec xal_emit_prelude_t21c_checked() -> string().
xal_emit_prelude_t21c_checked() ->
    bytes_concat(
        [
            "def aVecAppendChecked {α : Type} (cap : Int) (xs ys : List α)\n",
            "    (_h_size : Int.ofNat xs.length + Int.ofNat ys.length ≤ cap := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
            "  xs ++ ys\n",
            "@[simp] theorem aVecAppendChecked_length {α : Type} (cap : Int) (xs ys : List α)\n",
            "    (h : Int.ofNat xs.length + Int.ofNat ys.length ≤ cap) :\n",
            "    (aVecAppendChecked cap xs ys h).length = xs.length + ys.length := by\n",
            "  simp [aVecAppendChecked]\n",
            "def aVecPushChecked {α : Type} (cap : Int) (xs : List α) (x : α)\n",
            "    (_h_size : Int.ofNat xs.length + 1 ≤ cap := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
            "  xs ++ [x]\n",
            "@[simp] theorem aVecPushChecked_length {α : Type} (cap : Int) (xs : List α) (x : α)\n",
            "    (h : Int.ofNat xs.length + 1 ≤ cap) :\n",
            "    (aVecPushChecked cap xs x h).length = xs.length + 1 := by\n",
            "  simp [aVecPushChecked]\n",
            "def aVecPushIntChecked (cap lo hi : Int) (xs : List Int) (x : Int)\n",
            "    (_h_size : Int.ofNat xs.length + 1 ≤ cap := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega))\n",
            "    (_h_elem : lo ≤ x ∧ x ≤ hi := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List Int :=\n",
            "  xs ++ [x]\n",
            "@[simp] theorem aVecPushIntChecked_length (cap lo hi : Int) (xs : List Int) (x : Int)\n",
            "    (hs : Int.ofNat xs.length + 1 ≤ cap) (he : lo ≤ x ∧ x ≤ hi) :\n",
            "    (aVecPushIntChecked cap lo hi xs x hs he).length = xs.length + 1 := by\n",
            "  simp [aVecPushIntChecked]\n",
            "def aVecSubChecked {α : Type} (xs : List α) (lo hi : Int)\n",
            "    (_h_bounds : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
            "  (xs.drop lo.toNat).take (hi - lo).toNat\n",
            "@[simp] theorem aVecSubChecked_length {α : Type} (xs : List α) (lo hi : Int)\n",
            "    (h : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length) :\n",
            "    (aVecSubChecked xs lo hi h).length = (hi - lo).toNat := by\n",
            "  simp only [aVecSubChecked, List.length_take, List.length_drop]; simp only [Int.ofNat_eq_natCast] at *; omega\n",
            "def aVecTakeChecked {α : Type} (xs : List α) (k : Int)\n",
            "    (_h_bounds : 0 ≤ k ∧ k ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
            "  xs.take k.toNat\n",
            "@[simp] theorem aVecTakeChecked_length {α : Type} (xs : List α) (k : Int)\n",
            "    (h : 0 ≤ k ∧ k ≤ Int.ofNat xs.length) :\n",
            "    (aVecTakeChecked xs k h).length = k.toNat := by\n",
            "  simp only [aVecTakeChecked, List.length_take]; simp only [Int.ofNat_eq_natCast] at *; omega\n",
            "def aVecDropChecked {α : Type} (xs : List α) (k : Int)\n",
            "    (_h_bounds : 0 ≤ k ∧ k ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
            "  xs.drop k.toNat\n",
            "@[simp] theorem aVecDropChecked_length {α : Type} (xs : List α) (k : Int)\n",
            "    (h : 0 ≤ k ∧ k ≤ Int.ofNat xs.length) :\n",
            "    (aVecDropChecked xs k h).length = xs.length - k.toNat := by\n",
            "  simp only [aVecDropChecked, List.length_drop]\n",
            "def aVecTailChecked {α : Type} (xs : List α)\n",
            "    (_h_nonempty : 1 ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
            "  xs.drop 1\n",
            "@[simp] theorem aVecTailChecked_length {α : Type} (xs : List α)\n",
            "    (h : 1 ≤ Int.ofNat xs.length) :\n",
            "    (aVecTailChecked xs h).length = xs.length - 1 := by\n",
            "  simp only [aVecTailChecked, List.length_drop]\n"
        ]
    ).

%% Concatenates all Pillar C prelude definitions and proved 0-sorry lemmas.
% -spec xal_emit_prelude_t21c() -> string().
xal_emit_prelude_t21c() ->
    bytes_concat([xal_emit_prelude_t21c_aval(), xal_emit_prelude_t21c_aval_lemmas(), xal_emit_prelude_t21c_checked()]).

%% Export list of all Pillar C prelude declarations re-exported into each self-test namespace.
% -spec xal_emit_prelude_t21c_exports() -> string().
xal_emit_prelude_t21c_exports() ->
    bytes_concat(
        [
            " aVecAppend aVecPush aVecSub aVecTake aVecDrop aVecTail ",
            "aVecAppend_vec_len aVecAppend_i64_len aVecAppend_i32_len aVecAppend_u8_len ",
            "aVecPush_vec_len aVecPush_i64_len aVecPush_i32_len aVecPush_u8_len ",
            "aVecSub_vec_len aVecSub_i64_len ",
            "aVecAppendChecked aVecAppendChecked_length aVecPushChecked aVecPushChecked_length ",
            "aVecPushIntChecked aVecPushIntChecked_length aVecSubChecked aVecSubChecked_length ",
            "aVecTakeChecked aVecTakeChecked_length aVecDropChecked aVecDropChecked_length ",
            "aVecTailChecked aVecTailChecked_length"
        ]
    ).

%% True when a typed function body contains a proof-carrying Pillar C checked vector call.
% -spec xal_t21c_checked_body_p(string()) -> boolean().
xal_t21c_checked_body_p(S) ->
    case xal_str_contains_p(S, "aVecAppendChecked") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xal_str_contains_p(S, "aVecPushChecked") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xal_str_contains_p(S, "aVecPushIntChecked") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xal_str_contains_p(S, "aVecSubChecked") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xal_str_contains_p(S, "aVecTakeChecked") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xal_str_contains_p(S, "aVecDropChecked") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    xal_str_contains_p(S, "aVecTailChecked")
                                            end
                                    end
                            end
                    end
            end
    end.

%% True when op is one of the six Wave-T21 Pillar C vector builtins.
% -spec xal_t21c_vecx_op_p(any()) -> boolean().
xal_t21c_vecx_op_p(Op) ->
    ((Op =:= 'vec-append') orelse
        (Op =:= 'vec-push') orelse
        (Op =:= 'vec-sub') orelse
        (Op =:= 'vec-take') orelse
        (Op =:= 'vec-drop') orelse
        (Op =:= 'vec-tail')).

%% Maximum runtime vector length cap for a typed vector kind, or 0 for unmodelled/non-vector kinds.
% local
% -spec xal_t21c_kind_cap(any()) -> integer().
xal_t21c_kind_cap(K) ->
    case ((K =:= i64vec) orelse (K =:= bvec)) of
        true -> xal_i64vec_max_len();
        false -> case ((K =:= i32vec) orelse (K =:= f32vec)) of
            true -> xal_i32vec_max_len();
            false -> case (K =:= u8vec) of
                true -> xal_u8vec_max_len();
                false -> 0
            end
        end
    end.

%% True when k is one of the five modelled typed-vector kinds (f64vec fails closed with C10).
% local
% -spec xal_t21c_modelled_vec_kind_p(any()) -> boolean().
xal_t21c_modelled_vec_kind_p(K) ->
    ((K =:= i64vec) orelse
        (K =:= i32vec) orelse
        (K =:= u8vec) orelse
        (K =:= f32vec) orelse
        (K =:= bvec)).

%% Translate a subexpression in either contract mode (in-c = t) or typed-body mode (in-c = nil).
% local
% -spec xal_t21c_sub(any(), any(), any(), any(), any(), boolean()) -> any().
xal_t21c_sub(E, Vt, Tsigs, Tenv, ExpK, InC) ->
    case al_truthy(InC) of
        true -> xal_contract_term(E, Vt, Tsigs, Tenv, ExpK);
        false -> xal_typed_expr(E, Vt, Tsigs, Tenv, nil, ExpK)
    end.

%% Lower (vec-push v x) onto the exact checked helper for each vector family.
% local
% -spec xal_t21c_lower_push(any(), any(), any(), any(), any(), any(), boolean()) -> any().
xal_t21c_lower_push(VExpr, XExpr, Rv, Vt, Tsigs, Tenv, InC) ->
    Vk = al_car(Rv),
    Vs = al_cdr(Rv),
    case (Vk =:= i64vec) of
        true -> Rx = xal_t21c_sub(XExpr, Vt, Tsigs, Tenv, int, InC),
        case ((Rx =:= nil orelse Rx =:= []) orelse (not al_truthy(xaln_tag_p(Rx, int)))) of
            true -> nil;
            false -> case al_truthy(xal_fix61_expr_p(XExpr, Vt)) of
                true -> al_cons(i64vec, ("(aVecPushChecked 33554432 " ++ Vs ++ " " ++ al_cdr(Rx) ++ ")"));
                false -> al_cons(i64vec, ("(aVecPushIntChecked 33554432 (-9223372036854775808) 9223372036854775807 " ++ Vs ++ " " ++ al_cdr(Rx) ++ ")"))
            end
        end;
        false -> case (Vk =:= i32vec) of
            true -> Rx_1 = xal_t21c_sub(XExpr, Vt, Tsigs, Tenv, int, InC),
            case ((Rx_1 =:= nil orelse Rx_1 =:= []) orelse (not al_truthy(xaln_tag_p(Rx_1, int)))) of
                true -> nil;
                false -> al_cons(i32vec, ("(aVecPushIntChecked 134217724 (-2147483648) 2147483647 " ++ Vs ++ " " ++ al_cdr(Rx_1) ++ ")"))
            end;
            false -> case (Vk =:= u8vec) of
                true -> Rx_2 = xal_t21c_sub(XExpr, Vt, Tsigs, Tenv, int, InC),
                case ((Rx_2 =:= nil orelse Rx_2 =:= []) orelse (not al_truthy(xaln_tag_p(Rx_2, int)))) of
                    true -> nil;
                    false -> al_cons(u8vec, ("(aVecPushIntChecked 268435456 0 255 " ++ Vs ++ " " ++ al_cdr(Rx_2) ++ ")"))
                end;
                false -> case (Vk =:= f32vec) of
                    true -> Fx = case al_truthy(InC) of
                        true -> xal_contract_as_float(XExpr, Vt, Tsigs, Tenv);
                        false -> xal_typed_as_float(XExpr, Vt, Tsigs, Tenv)
                    end,
                    case (Fx =:= nil orelse Fx =:= []) of
                        true -> nil;
                        false -> al_cons(f32vec, ("(aVecPushChecked 134217724 " ++ Vs ++ " (aF32Cast " ++ Fx ++ "))"))
                    end;
                    false -> case (Vk =:= bvec) of
                        true -> Rx_3 = xal_t21c_sub(XExpr, Vt, Tsigs, Tenv, nil, InC),
                        case (Rx_3 =:= nil orelse Rx_3 =:= []) of
                            true -> nil;
                            false ->
                                Bx = xal_t18_box(al_car(Rx_3), al_cdr(Rx_3)),
                                case (Bx =:= nil orelse Bx =:= []) of
                                    true -> nil;
                                    false -> al_cons(bvec, ("(aVecPushChecked 33554432 " ++ Vs ++ " " ++ Bx ++ ")"))
                                end
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Lower any of the six Pillar C vector builtins in typed expressions or contract terms.
% -spec xal_t21c_typed_expr(atom(), any(), integer(), any(), any(), any(), boolean()) -> any().
xal_t21c_typed_expr(Hd, Args, Alen, Vt, Tsigs, Tenv, InC) ->
    case ((Hd =:= 'vec-append') andalso (Alen =:= 2)) of
        true -> Ra = xal_t21c_sub(al_nth(0, Args), Vt, Tsigs, Tenv, nil, InC),
        Rb = xal_t21c_sub(al_nth(1, Args), Vt, Tsigs, Tenv, nil, InC),
        case ((not (Ra =:= nil orelse Ra =:= [])) andalso
            (not (Rb =:= nil orelse Rb =:= [])) andalso
            (al_car(Ra) =:= al_car(Rb)) andalso
            al_truthy(xal_t21c_modelled_vec_kind_p(al_car(Ra)))) of
            true -> al_cons(al_car(Ra), ("(aVecAppendChecked " ++ al_str(xal_t21c_kind_cap(al_car(Ra))) ++ " " ++ al_cdr(Ra) ++ " " ++ al_cdr(Rb) ++ ")"));
            false -> nil
        end;
        false -> case ((Hd =:= 'vec-push') andalso (Alen =:= 2)) of
            true -> Rv = xal_t21c_sub(al_nth(0, Args), Vt, Tsigs, Tenv, nil, InC),
            case (Rv =:= nil orelse Rv =:= []) of
                true -> nil;
                false -> xal_t21c_lower_push(al_nth(0, Args), al_nth(1, Args), Rv, Vt, Tsigs, Tenv, InC)
            end;
            false -> case ((Hd =:= 'vec-sub') andalso (Alen =:= 3)) of
                true -> Rv_1 = xal_t21c_sub(al_nth(0, Args), Vt, Tsigs, Tenv, nil, InC),
                Rlo = xal_t21c_sub(al_nth(1, Args), Vt, Tsigs, Tenv, int, InC),
                Rhi = xal_t21c_sub(al_nth(2, Args), Vt, Tsigs, Tenv, int, InC),
                case ((not (Rv_1 =:= nil orelse Rv_1 =:= [])) andalso
                    al_truthy(xal_t21c_modelled_vec_kind_p(al_car(Rv_1))) andalso
                    (not (Rlo =:= nil orelse Rlo =:= [])) andalso
                    al_truthy(xaln_tag_p(Rlo, int)) andalso
                    (not (Rhi =:= nil orelse Rhi =:= [])) andalso
                    al_truthy(xaln_tag_p(Rhi, int))) of
                    true -> al_cons(al_car(Rv_1), ("(aVecSubChecked " ++ al_cdr(Rv_1) ++ " " ++ al_cdr(Rlo) ++ " " ++ al_cdr(Rhi) ++ ")"));
                    false -> nil
                end;
                false -> case (((Hd =:= 'vec-take') orelse (Hd =:= 'vec-drop')) andalso (Alen =:= 2)) of
                    true -> Rv_2 = xal_t21c_sub(al_nth(0, Args), Vt, Tsigs, Tenv, nil, InC),
                    Rk = xal_t21c_sub(al_nth(1, Args), Vt, Tsigs, Tenv, int, InC),
                    case ((not (Rv_2 =:= nil orelse Rv_2 =:= [])) andalso
                        al_truthy(xal_t21c_modelled_vec_kind_p(al_car(Rv_2))) andalso
                        (not (Rk =:= nil orelse Rk =:= [])) andalso
                        al_truthy(xaln_tag_p(Rk, int))) of
                        true ->
                            al_cons(al_car(Rv_2), ("(" ++ case (Hd =:= 'vec-take') of
    true -> "aVecTakeChecked";
    false -> "aVecDropChecked"
end ++ " " ++ al_cdr(Rv_2) ++ " " ++ al_cdr(Rk) ++ ")"));
                        false -> nil
                    end;
                    false -> case ((Hd =:= 'vec-tail') andalso (Alen =:= 1)) of
                        true -> Rv_3 = xal_t21c_sub(al_nth(0, Args), Vt, Tsigs, Tenv, nil, InC),
                        case ((not (Rv_3 =:= nil orelse Rv_3 =:= [])) andalso
                            al_truthy(xal_t21c_modelled_vec_kind_p(al_car(Rv_3)))) of
                            true -> al_cons(al_car(Rv_3), ("(aVecTailChecked " ++ al_cdr(Rv_3) ++ ")"));
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Infer the vector kind of a simple expression during the standalone safety audit.
% local
% -spec xal_t21c_audit_vec_kind(any(), any()) -> any().
xal_t21c_audit_vec_kind(E, Vt) ->
    case is_atom(E) of
        true -> maps:get(E, Vt, nil);
        false -> case ((is_list(E) andalso E =/= []) andalso
            al_truthy(xal_proper_list_p(E)) andalso
            is_atom(al_car(E))) of
            true -> H = al_car(E),
            case ((H =:= 'i64-vec-make') orelse (H =:= 'i64-vec-from-list') orelse (H =:= 'i64-vec-set')) of
                true -> i64vec;
                false -> case ((H =:= 'i32-vec-make') orelse
                    (H =:= 'i32-vec-from-list') orelse
                    (H =:= 'i32-vec-set') orelse
                    (H =:= 'i32-vec-add')) of
                    true -> i32vec;
                    false -> case ((H =:= 'u8-vec-make') orelse
                        (H =:= 'u8-vec-from-list') orelse
                        (H =:= 'u8-vec-set') orelse
                        (H =:= 'u8-vec-set-u16') orelse
                        (H =:= 'u8-vec-set-u32') orelse
                        (H =:= 'u8-vec-set-u56') orelse
                        (H =:= 'u8-vec-copy') orelse
                        (H =:= 'u8-vec-fill')) of
                        true -> u8vec;
                        false -> case ((H =:= 'f32-vec-make') orelse
                            (H =:= 'f32-vec-from-list') orelse
                            (H =:= 'f32-vec-set') orelse
                            (H =:= 'f32-vec-add') orelse
                            (H =:= 'f32-vec-scale')) of
                            true -> f32vec;
                            false -> case ((H =:= 'f64-vec-make') orelse (H =:= 'f64-vec-from-list') orelse (H =:= 'f64-vec-set')) of
                                true -> f64vec;
                                false -> case (al_truthy(xal_t21c_vecx_op_p(H)) andalso al_pairp(al_cdr(E))) of
                                    true -> xal_t21c_audit_vec_kind(al_car(al_cdr(E)), Vt);
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end;
            false -> nil
        end
    end.

%% Standalone safety audit for Pillar C vector builtins: fail closed C10 on f64-vec and obvious mismatches.
% -spec xal_t21c_audit_vecx_expr(atom(), any(), any(), string()) -> {boolean(), any()}.
xal_t21c_audit_vecx_expr(Hd, Args, Vt, FnName) ->
    K0 = case (is_list(Args) andalso Args =/= []) of
        true -> xal_t21c_audit_vec_kind(al_nth(0, Args), Vt);
        false -> nil
    end,
    K1 = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
        true -> xal_t21c_audit_vec_kind(al_nth(1, Args), Vt);
        false -> nil
    end,
    case ((K0 =:= f64vec) orelse ((Hd =:= 'vec-append') andalso (K1 =:= f64vec))) of
        true -> xal_t21c_c10(FnName, "f64-vec is an unmodelled float lane");
        false -> case ((Hd =:= 'vec-append') andalso
            (not (K0 =:= nil orelse K0 =:= [])) andalso
            (not (K1 =:= nil orelse K1 =:= [])) andalso
            (not (K0 =:= K1))) of
            true -> al_cons(nil, ("Lean verify error: vec-append family mismatch in " ++ FnName ++ ": " ++ al_str(K0) ++ " vs " ++ al_str(K1)));
            false -> case ((Hd =:= 'vec-push') andalso
                al_pairp(al_cdr(Args)) andalso
                ((K0 =:= i64vec) orelse (K0 =:= i32vec) orelse (K0 =:= u8vec) orelse (K0 =:= f32vec)) andalso
                (is_list(al_nth(1, Args)) orelse al_null(al_nth(1, Args)) orelse (al_nth(1, Args) =:= true))) of
                true -> al_cons(nil, ("Lean verify error: vec-push element type mismatch in " ++ FnName ++ " for " ++ al_str(K0)));
                false -> [true]
            end
        end
    end.

%% Propagate exact constant length for literal-length return checks (xal-expr-exact-vec-len).
% -spec xal_t21c_exact_vec_len(atom(), any(), any(), any()) -> any().
xal_t21c_exact_vec_len(Hd, Args, Vt, Tsigs) ->
    Alen = xal_proper_list_len(Args),
    case ((Hd =:= 'vec-append') andalso (Alen =:= 2)) of
        true -> La = xal_expr_exact_vec_len(al_nth(0, Args), Vt, Tsigs),
        Lb = xal_expr_exact_vec_len(al_nth(1, Args), Vt, Tsigs),
        case ((not (La =:= nil orelse La =:= [])) andalso (not (Lb =:= nil orelse Lb =:= []))) of
            true -> (La + Lb);
            false -> nil
        end;
        false -> case ((Hd =:= 'vec-push') andalso (Alen =:= 2)) of
            true -> Lv = xal_expr_exact_vec_len(al_nth(0, Args), Vt, Tsigs),
            case (not (Lv =:= nil orelse Lv =:= [])) of
                true -> (Lv + 1);
                false -> nil
            end;
            false -> case ((Hd =:= 'vec-sub') andalso (Alen =:= 3)) of
                true -> Lv_1 = xal_expr_exact_vec_len(al_nth(0, Args), Vt, Tsigs),
                Lo = xal_expr_ibound(al_nth(1, Args), Vt),
                Hi = xal_expr_ibound(al_nth(2, Args), Vt),
                case ((not (Lv_1 =:= nil orelse Lv_1 =:= [])) andalso
                    (not al_null(al_car(Lo))) andalso
                    (al_car(Lo) =:= al_cdr(Lo)) andalso
                    (not al_null(al_car(Hi))) andalso
                    (al_car(Hi) =:= al_cdr(Hi)) andalso
                    (al_car(Lo) >= 0) andalso
                    (al_car(Lo) =< al_car(Hi)) andalso
                    (al_car(Hi) =< Lv_1)) of
                    true -> (al_car(Hi) - al_car(Lo));
                    false -> nil
                end;
                false -> case ((Hd =:= 'vec-take') andalso (Alen =:= 2)) of
                    true -> Lv_2 = xal_expr_exact_vec_len(al_nth(0, Args), Vt, Tsigs),
                    Kb = xal_expr_ibound(al_nth(1, Args), Vt),
                    case ((not (Lv_2 =:= nil orelse Lv_2 =:= [])) andalso
                        (not al_null(al_car(Kb))) andalso
                        (al_car(Kb) =:= al_cdr(Kb)) andalso
                        (al_car(Kb) >= 0) andalso
                        (al_car(Kb) =< Lv_2)) of
                        true -> al_car(Kb);
                        false -> nil
                    end;
                    false -> case ((Hd =:= 'vec-drop') andalso (Alen =:= 2)) of
                        true -> Lv_3 = xal_expr_exact_vec_len(al_nth(0, Args), Vt, Tsigs),
                        Kb_1 = xal_expr_ibound(al_nth(1, Args), Vt),
                        case ((not (Lv_3 =:= nil orelse Lv_3 =:= [])) andalso
                            (not al_null(al_car(Kb_1))) andalso
                            (al_car(Kb_1) =:= al_cdr(Kb_1)) andalso
                            (al_car(Kb_1) >= 0) andalso
                            (al_car(Kb_1) =< Lv_3)) of
                            true -> (Lv_3 - al_car(Kb_1));
                            false -> nil
                        end;
                        false -> case ((Hd =:= 'vec-tail') andalso (Alen =:= 1)) of
                            true -> Lv_4 = xal_expr_exact_vec_len(al_nth(0, Args), Vt, Tsigs),
                            case ((not (Lv_4 =:= nil orelse Lv_4 =:= [])) andalso (Lv_4 >= 1)) of
                                true -> (Lv_4 - 1);
                                false -> nil
                            end;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Compute (min-len . exact-len) for Pillar C vector builtins in xal-vec-known-len-range.
% -spec xal_t21c_vec_known_len_range(atom(), any(), any()) -> {any(), any()}.
xal_t21c_vec_known_len_range(Hd, Args, Vt) ->
    Alen = xal_proper_list_len(Args),
    case ((Hd =:= 'vec-append') andalso (Alen =:= 2)) of
        true -> Ra = xal_vec_known_len_range(al_nth(0, Args), Vt),
        Rb = xal_vec_known_len_range(al_nth(1, Args), Vt),
        al_cons((al_car(Ra) + al_car(Rb)), case ((not al_null(al_cdr(Ra))) andalso (not al_null(al_cdr(Rb)))) of
    true -> (al_cdr(Ra) + al_cdr(Rb));
    false -> nil
end);
        false -> case ((Hd =:= 'vec-push') andalso (Alen =:= 2)) of
            true -> Rv = xal_vec_known_len_range(al_nth(0, Args), Vt),
            al_cons((al_car(Rv) + 1), case (not al_null(al_cdr(Rv))) of
    true -> (al_cdr(Rv) + 1);
    false -> nil
end);
            false -> case ((Hd =:= 'vec-tail') andalso (Alen =:= 1)) of
                true -> Rv_1 = xal_vec_known_len_range(al_nth(0, Args), Vt),
                al_cons(case (al_car(Rv_1) >= 1) of
    true -> (al_car(Rv_1) - 1);
    false -> 0
end, case ((not al_null(al_cdr(Rv_1))) andalso (al_cdr(Rv_1) >= 1)) of
    true -> (al_cdr(Rv_1) - 1);
    false -> nil
end);
                false -> [0]
            end
        end
    end.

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

